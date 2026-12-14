#include "game.h"
#include <math.h>
#include <stddef.h>

// =========================
// INITIALIZATION AND STATE
// =========================

static void ResetMatch(MatchState *match)
{
    match->playerScore = 0;
    match->opponentScore = 0;

    match->matchTime = 120.0f;
    match->resetTimer = 0.0f;
    match->suddenDeath = false;

    match->ballSpeedScale = 1.0f;
    match->nextSpeedBoost = 15.0f;

    match->player = (Rectangle){ 10, 180, 15, 90 };
    match->opponent = (Rectangle){ 775, 180, 15, 90 };

    match->opponentBaseSpeed = 2.8f;
    match->opponentTargetY = SCREEN_HEIGHT / 2.0f;
    match->opponentReactionTimer = 0.0f;
    match->opponentError = 0.0f;

    match->ball = (Vector2){ SCREEN_WIDTH / 2.0f, SCREEN_HEIGHT / 2.0f };
    match->ballSpeedX = 4.0f;
    match->ballSpeedY = 4.0f;
    match->ballRadius = 8.0f;
}

static void InitializeUIAnimations(UIAnimationState *ui, GameState initialState, int initialMode)
{
    ui->menuSelectionPos = (float)initialMode;
    ui->customizeSelectionPos = 0.0f;
    ui->ballStyleSelectionPos = 0.0f;
    ui->paddleTargetSelectionPos = 0.0f;
    ui->paddleStyleSelectionPos = 0.0f;
    ui->backgroundTargetSelectionPos = 0.0f;
    ui->backgroundStyleSelectionPos = 0.0f;
    ui->promptTimer = 0.0f;
    ui->resultsEntrance = 1.0f;
    ui->screenFadeAlpha = 0.65f;
    ui->previousState = initialState;
}

static void ClearBallTrail(VisualEffects *effects)
{
    effects->trailHead = 0;
    effects->trailCount = 0;
}

static void ClearConfetti(VisualEffects *effects)
{
    for (int i = 0; i < MAX_CONFETTI; i++)
    {
        effects->confetti[i].active = false;
        effects->confetti[i].life = 0.0f;
    }
}

static void ResetVisualEffects(VisualEffects *effects)
{
    ClearBallTrail(effects);
    ClearConfetti(effects);

    effects->playerPaddleFlash = 0.0f;
    effects->opponentPaddleFlash = 0.0f;

    effects->playerScoreFlash = 0.0f;
    effects->opponentScoreFlash = 0.0f;
    effects->leftEdgeFlash = 0.0f;
    effects->rightEdgeFlash = 0.0f;

    for (int i = 0; i < MAX_SPARKS; i++)
    {
        effects->sparks[i].active = false;
        effects->sparks[i].life = 0.0f;
    }
}

static void RecordBallTrailPoint(VisualEffects *effects, Vector2 position)
{
    effects->ballTrail[effects->trailHead] = position;
    effects->trailHead = (effects->trailHead + 1) % BALL_TRAIL_LENGTH;
    if (effects->trailCount < BALL_TRAIL_LENGTH)
    {
        effects->trailCount++;
    }
}

static void SpawnCollisionSparks(VisualEffects *effects, Vector2 origin, float normalX, float normalY)
{
    const int sparkCount = 4;

    for (int n = 0; n < sparkCount; n++)
    {
        // Find a free slot, or recycle the oldest spark if the pool is full
        int slot = -1;
        float lowestLife = 999.0f;
        int oldestSlot = 0;

        for (int i = 0; i < MAX_SPARKS; i++)
        {
            if (!effects->sparks[i].active)
            {
                slot = i;
                break;
            }
            if (effects->sparks[i].life < lowestLife)
            {
                lowestLife = effects->sparks[i].life;
                oldestSlot = i;
            }
        }

        if (slot < 0)
            slot = oldestSlot;

        float speed = (float)GetRandomValue(60, 125);
        float tangent = (float)GetRandomValue(-70, 70);

        ImpactSpark *spark = &effects->sparks[slot];
        spark->position = origin;
        spark->velocity.x = normalX * speed + (-normalY) * tangent;
        spark->velocity.y = normalY * speed + normalX * tangent;
        spark->maxLife = (float)GetRandomValue(16, 22) / 100.0f;
        spark->life = spark->maxLife;
        spark->size = (float)GetRandomValue(2, 3);
        spark->active = true;
    }
}

static void TriggerPaddleImpact(VisualEffects *effects, bool isPlayerPaddle, Vector2 contactPoint)
{
    if (isPlayerPaddle)
    {
        effects->playerPaddleFlash = 0.15f;
        SpawnCollisionSparks(effects, contactPoint, 1.0f, 0.0f);
    }
    else
    {
        effects->opponentPaddleFlash = 0.15f;
        SpawnCollisionSparks(effects, contactPoint, -1.0f, 0.0f);
    }
}

static void TriggerScoreFeedback(VisualEffects *effects, bool playerScored)
{
    ClearBallTrail(effects);

    if (playerScored)
    {
        effects->playerScoreFlash = 0.35f;
        effects->rightEdgeFlash = 0.35f;
    }
    else
    {
        effects->opponentScoreFlash = 0.35f;
        effects->leftEdgeFlash = 0.35f;
    }
}

static void UpdateVisualEffects(VisualEffects *effects, float deltaTime)
{
    if (effects->playerPaddleFlash > 0.0f)
    {
        effects->playerPaddleFlash -= deltaTime;
        if (effects->playerPaddleFlash < 0.0f)
            effects->playerPaddleFlash = 0.0f;
    }

    if (effects->opponentPaddleFlash > 0.0f)
    {
        effects->opponentPaddleFlash -= deltaTime;
        if (effects->opponentPaddleFlash < 0.0f)
            effects->opponentPaddleFlash = 0.0f;
    }

    if (effects->playerScoreFlash > 0.0f)
    {
        effects->playerScoreFlash -= deltaTime;
        if (effects->playerScoreFlash < 0.0f)
            effects->playerScoreFlash = 0.0f;
    }

    if (effects->opponentScoreFlash > 0.0f)
    {
        effects->opponentScoreFlash -= deltaTime;
        if (effects->opponentScoreFlash < 0.0f)
            effects->opponentScoreFlash = 0.0f;
    }

    if (effects->leftEdgeFlash > 0.0f)
    {
        effects->leftEdgeFlash -= deltaTime;
        if (effects->leftEdgeFlash < 0.0f)
            effects->leftEdgeFlash = 0.0f;
    }

    if (effects->rightEdgeFlash > 0.0f)
    {
        effects->rightEdgeFlash -= deltaTime;
        if (effects->rightEdgeFlash < 0.0f)
            effects->rightEdgeFlash = 0.0f;
    }

    for (int i = 0; i < MAX_SPARKS; i++)
    {
        ImpactSpark *spark = &effects->sparks[i];
        if (!spark->active)
            continue;

        spark->position.x += spark->velocity.x * deltaTime;
        spark->position.y += spark->velocity.y * deltaTime;
        spark->life -= deltaTime;

        if (spark->life <= 0.0f)
        {
            spark->life = 0.0f;
            spark->active = false;
        }
    }
}

void InitializeGame(Game *game)
{
    game->state = MENU;
    game->mode = CLASSIC;
    game->opponentMode = OPPONENT_AI;
    game->selectedMode = MENU_OPTION_CLASSIC;
    game->customize.selectedCategory = CUSTOMIZE_BALL;
    game->customize.inCategory = false;
    game->customize.highlightedBallStyle = BALL_STYLE_CLASSIC;
    game->customize.selectedPaddleTarget = PADDLE_TARGET_PLAYER;
    game->customize.inPaddleStylePicker = false;
    game->customize.highlightedPaddleStyle = PADDLE_STYLE_CLASSIC;
    game->customize.selectedBackgroundTarget = BACKGROUND_TARGET_MENU;
    game->customize.inBackgroundStylePicker = false;
    game->customize.highlightedBackgroundStyle = BACKGROUND_STYLE_CLASSIC;
    game->customize.applyConfirmTimer = 0.0f;
    game->visuals = CreateDefaultVisualConfig();
    InitializeAudioSystem(&game->audio);
    ResetMatch(&game->match);
    ResetVisualEffects(&game->effects);
    InitializeUIAnimations(&game->ui, game->state, game->selectedMode);
}

// =========================
// INPUT AND GAMEPLAY
// =========================

static bool UpdateVerticalMenuSelection(int *selectedIndex, int itemCount)
{
    int previous = *selectedIndex;

    if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W))
    {
        if (*selectedIndex > 0)
            (*selectedIndex)--;
    }

    if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S))
    {
        if (*selectedIndex < itemCount - 1)
            (*selectedIndex)++;
    }

    return (*selectedIndex != previous);
}

static void HandleMenuInput(Game *game)
{
    if (UpdateVerticalMenuSelection(&game->selectedMode, MAIN_MENU_OPTION_COUNT))
    {
        PlaySfx(&game->audio, game->audio.menuMove, 1.0f);
    }

    if (game->selectedMode == MENU_OPTION_PLAYERS)
    {
        if (IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_RIGHT))
        {
            game->opponentMode = (game->opponentMode == OPPONENT_AI)
                ? OPPONENT_LOCAL_2P
                : OPPONENT_AI;
            PlaySfx(&game->audio, game->audio.menuMove, 1.0f);
            return;
        }

        if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE))
        {
            game->opponentMode = (game->opponentMode == OPPONENT_AI)
                ? OPPONENT_LOCAL_2P
                : OPPONENT_AI;
            PlaySfx(&game->audio, game->audio.menuConfirm, 1.0f);
            return;
        }
    }

    if (IsKeyPressed(KEY_ENTER))
    {
        PlaySfx(&game->audio, game->audio.menuConfirm, 1.0f);

        if (game->selectedMode == MENU_OPTION_CLASSIC)
        {
            game->mode = CLASSIC;
            ResetMatch(&game->match);
            ResetVisualEffects(&game->effects);
            game->state = PLAYING;
        }
        else if (game->selectedMode == MENU_OPTION_TIME_ATTACK)
        {
            game->mode = TIME_ATTACK;
            ResetMatch(&game->match);
            ResetVisualEffects(&game->effects);
            game->state = PLAYING;
        }
        else if (game->selectedMode == MENU_OPTION_CUSTOMIZE)
        {
            game->customize.selectedCategory = CUSTOMIZE_BALL;
            game->customize.inCategory = false;
            game->customize.highlightedBallStyle = (int)game->visuals.ballStyle;
            game->customize.selectedPaddleTarget = PADDLE_TARGET_PLAYER;
            game->customize.inPaddleStylePicker = false;
            game->customize.highlightedPaddleStyle = (int)game->visuals.playerPaddleStyle;
            game->customize.selectedBackgroundTarget = BACKGROUND_TARGET_MENU;
            game->customize.inBackgroundStylePicker = false;
            game->customize.highlightedBackgroundStyle = (int)game->visuals.menuBackgroundStyle;
            game->customize.applyConfirmTimer = 0.0f;
            game->state = CUSTOMIZE;
        }
    }
}

PaddleStyle GetTargetPaddleStyle(const Game *game, int target)
{
    return (target == PADDLE_TARGET_PLAYER)
        ? game->visuals.playerPaddleStyle
        : game->visuals.opponentPaddleStyle;
}

BackgroundStyle GetTargetBackgroundStyle(const Game *game, int target)
{
    return (target == BACKGROUND_TARGET_MENU)
        ? game->visuals.menuBackgroundStyle
        : game->visuals.gameplayBackgroundStyle;
}

static void HandleCustomizeInput(Game *game)
{
    if (game->customize.inCategory)
    {
        if (game->customize.selectedCategory == CUSTOMIZE_BALL)
        {
            if (IsKeyPressed(KEY_ESCAPE))
            {
                PlaySfx(&game->audio, game->audio.menuBack, 1.0f);
                game->customize.inCategory = false;
                game->customize.applyConfirmTimer = 0.0f;
                return;
            }

            if (UpdateVerticalMenuSelection(&game->customize.highlightedBallStyle, BALL_STYLE_COUNT))
            {
                PlaySfx(&game->audio, game->audio.menuMove, 1.0f);
            }

            if (IsKeyPressed(KEY_ENTER))
            {
                game->visuals.ballStyle = (BallStyle)game->customize.highlightedBallStyle;
                game->customize.applyConfirmTimer = 0.9f;
                PlaySfx(&game->audio, game->audio.styleApply, 1.0f);
            }
            return;
        }

        if (game->customize.selectedCategory == CUSTOMIZE_PADDLES)
        {
            if (game->customize.inPaddleStylePicker)
            {
                if (IsKeyPressed(KEY_ESCAPE))
                {
                    PlaySfx(&game->audio, game->audio.menuBack, 1.0f);
                    game->customize.inPaddleStylePicker = false;
                    game->customize.applyConfirmTimer = 0.0f;
                    return;
                }

                if (UpdateVerticalMenuSelection(&game->customize.highlightedPaddleStyle, PADDLE_STYLE_COUNT))
                {
                    PlaySfx(&game->audio, game->audio.menuMove, 1.0f);
                }

                if (IsKeyPressed(KEY_ENTER))
                {
                    PaddleStyle chosen = (PaddleStyle)game->customize.highlightedPaddleStyle;
                    if (game->customize.selectedPaddleTarget == PADDLE_TARGET_PLAYER)
                    {
                        game->visuals.playerPaddleStyle = chosen;
                    }
                    else
                    {
                        game->visuals.opponentPaddleStyle = chosen;
                    }
                    game->customize.applyConfirmTimer = 0.9f;
                    PlaySfx(&game->audio, game->audio.styleApply, 1.0f);
                }
                return;
            }

            if (IsKeyPressed(KEY_ESCAPE))
            {
                PlaySfx(&game->audio, game->audio.menuBack, 1.0f);
                game->customize.inCategory = false;
                game->customize.applyConfirmTimer = 0.0f;
                return;
            }

            if (UpdateVerticalMenuSelection(&game->customize.selectedPaddleTarget, PADDLE_TARGET_COUNT))
            {
                PlaySfx(&game->audio, game->audio.menuMove, 1.0f);
            }

            if (IsKeyPressed(KEY_ENTER))
            {
                PlaySfx(&game->audio, game->audio.menuConfirm, 1.0f);
                game->customize.inPaddleStylePicker = true;
                game->customize.applyConfirmTimer = 0.0f;
                game->customize.highlightedPaddleStyle = (int)GetTargetPaddleStyle(
                    game,
                    game->customize.selectedPaddleTarget
                );
                game->ui.paddleStyleSelectionPos = (float)game->customize.highlightedPaddleStyle;
            }
            return;
        }

        if (game->customize.selectedCategory == CUSTOMIZE_BACKGROUND)
        {
            if (game->customize.inBackgroundStylePicker)
            {
                if (IsKeyPressed(KEY_ESCAPE))
                {
                    PlaySfx(&game->audio, game->audio.menuBack, 1.0f);
                    game->customize.inBackgroundStylePicker = false;
                    game->customize.applyConfirmTimer = 0.0f;
                    return;
                }

                if (UpdateVerticalMenuSelection(&game->customize.highlightedBackgroundStyle, BACKGROUND_STYLE_COUNT))
                {
                    PlaySfx(&game->audio, game->audio.menuMove, 1.0f);
                }

                if (IsKeyPressed(KEY_ENTER))
                {
                    BackgroundStyle chosen = (BackgroundStyle)game->customize.highlightedBackgroundStyle;
                    if (game->customize.selectedBackgroundTarget == BACKGROUND_TARGET_MENU)
                    {
                        game->visuals.menuBackgroundStyle = chosen;
                    }
                    else
                    {
                        game->visuals.gameplayBackgroundStyle = chosen;
                    }
                    game->customize.applyConfirmTimer = 0.9f;
                    PlaySfx(&game->audio, game->audio.styleApply, 1.0f);
                }
                return;
            }

            if (IsKeyPressed(KEY_ESCAPE))
            {
                PlaySfx(&game->audio, game->audio.menuBack, 1.0f);
                game->customize.inCategory = false;
                game->customize.applyConfirmTimer = 0.0f;
                return;
            }

            if (UpdateVerticalMenuSelection(&game->customize.selectedBackgroundTarget, BACKGROUND_TARGET_COUNT))
            {
                PlaySfx(&game->audio, game->audio.menuMove, 1.0f);
            }

            if (IsKeyPressed(KEY_ENTER))
            {
                PlaySfx(&game->audio, game->audio.menuConfirm, 1.0f);
                game->customize.inBackgroundStylePicker = true;
                game->customize.applyConfirmTimer = 0.0f;
                game->customize.highlightedBackgroundStyle = (int)GetTargetBackgroundStyle(
                    game,
                    game->customize.selectedBackgroundTarget
                );
                game->ui.backgroundStyleSelectionPos = (float)game->customize.highlightedBackgroundStyle;
            }
            return;
        }
        return;
    }

    if (IsKeyPressed(KEY_ESCAPE))
    {
        PlaySfx(&game->audio, game->audio.menuBack, 1.0f);
        game->state = MENU;
        return;
    }

    if (UpdateVerticalMenuSelection(&game->customize.selectedCategory, CUSTOMIZE_CATEGORY_COUNT))
    {
        PlaySfx(&game->audio, game->audio.menuMove, 1.0f);
    }

    if (IsKeyPressed(KEY_ENTER))
    {
        PlaySfx(&game->audio, game->audio.menuConfirm, 1.0f);
        game->customize.inCategory = true;
        game->customize.inPaddleStylePicker = false;
        game->customize.inBackgroundStylePicker = false;
        game->customize.applyConfirmTimer = 0.0f;

        if (game->customize.selectedCategory == CUSTOMIZE_BALL)
        {
            game->customize.highlightedBallStyle = (int)game->visuals.ballStyle;
            game->ui.ballStyleSelectionPos = (float)game->customize.highlightedBallStyle;
        }
        else if (game->customize.selectedCategory == CUSTOMIZE_PADDLES)
        {
            game->customize.selectedPaddleTarget = PADDLE_TARGET_PLAYER;
            game->ui.paddleTargetSelectionPos = 0.0f;
        }
        else if (game->customize.selectedCategory == CUSTOMIZE_BACKGROUND)
        {
            game->customize.selectedBackgroundTarget = BACKGROUND_TARGET_MENU;
            game->ui.backgroundTargetSelectionPos = 0.0f;
        }
    }
}

static void HandleResultsInput(Game *game)
{
    if (IsKeyPressed(KEY_ENTER))
    {
        PlaySfx(&game->audio, game->audio.menuConfirm, 1.0f);
        game->state = MENU;
        game->selectedMode = 0;
    }
}

static void HandleGameplayInput(Game *game)
{
    if (IsKeyPressed(KEY_ESCAPE))
    {
        PlaySfx(&game->audio, game->audio.menuBack, 1.0f);
        ResetMatch(&game->match);
        ResetVisualEffects(&game->effects);
        game->state = MENU;
        return;
    }

    MatchState *match = &game->match;
    float playerSpeed = 5.0f * match->ballSpeedScale;

    if (IsKeyDown(KEY_W))
        match->player.y -= playerSpeed;

    if (IsKeyDown(KEY_S))
        match->player.y += playerSpeed;

    // Keep player inside window
    if (match->player.y < 0)
        match->player.y = 0;

    if (match->player.y + match->player.height > SCREEN_HEIGHT)
        match->player.y = SCREEN_HEIGHT - match->player.height;

    // Player 2 local keyboard controls (right paddle)
    if (game->opponentMode == OPPONENT_LOCAL_2P)
    {
        if (IsKeyDown(KEY_UP))
            match->opponent.y -= playerSpeed;

        if (IsKeyDown(KEY_DOWN))
            match->opponent.y += playerSpeed;

        // Keep Player 2 inside window
        if (match->opponent.y < 0)
            match->opponent.y = 0;

        if (match->opponent.y + match->opponent.height > SCREEN_HEIGHT)
            match->opponent.y = SCREEN_HEIGHT - match->opponent.height;
    }
}

static void UpdateMatchTimer(Game *game, float deltaTime)
{
    MatchState *match = &game->match;

    if (game->mode != TIME_ATTACK || match->suddenDeath)
        return;

    match->matchTime -= deltaTime;

    if (match->matchTime <= 0)
    {
        match->matchTime = 0;

        if (match->playerScore == match->opponentScore)
        {
            match->suddenDeath = true;
            PlaySfx(&game->audio, game->audio.suddenDeath, 1.0f);
        }
        else
        {
            game->state = GAME_OVER;
        }
    }

    // Increase ball speed every 15 seconds
    float elapsedTime = 120.0f - match->matchTime;

    if (!match->suddenDeath &&
        elapsedTime >= match->nextSpeedBoost &&
        match->ballSpeedScale < 1.8f)
    {
        match->ballSpeedScale *= 1.08f;

        if (match->ballSpeedScale > 1.8f)
            match->ballSpeedScale = 1.8f;

        match->nextSpeedBoost += 15.0f;
        PlaySfx(&game->audio, game->audio.speedBoost, 1.0f);
    }
}

static void UpdateOpponentAI(MatchState *match, float deltaTime)
{
    if (match->ballSpeedX > 0)
    {
        match->opponentReactionTimer -= deltaTime;

        if (match->opponentReactionTimer <= 0)
        {
            match->opponentError = (float)GetRandomValue(-35, 35);
            match->opponentTargetY = match->ball.y + match->opponentError;
            match->opponentReactionTimer =
                (float)GetRandomValue(25, 50) / 100.0f;
        }
    }
    else
    {
        match->opponentTargetY = SCREEN_HEIGHT / 2.0f;
    }

    float targetDifference = match->opponentTargetY -
        (match->opponent.y + match->opponent.height / 2.0f);

    float opponentSpeed = match->opponentBaseSpeed * match->ballSpeedScale;

    if (targetDifference > opponentSpeed)
        targetDifference = opponentSpeed;

    if (targetDifference < -opponentSpeed)
        targetDifference = -opponentSpeed;

    match->opponent.y += targetDifference;

    // Keep opponent inside window
    if (match->opponent.y < 0)
        match->opponent.y = 0;

    if (match->opponent.y + match->opponent.height > SCREEN_HEIGHT)
        match->opponent.y = SCREEN_HEIGHT - match->opponent.height;
}

static float CalculatePaddleHitPosition(float ballY, Rectangle paddle)
{
    float hitPosition = (ballY - (paddle.y + paddle.height / 2.0f)) /
                        (paddle.height / 2.0f);

    if (hitPosition > 1.0f) hitPosition = 1.0f;
    if (hitPosition < -1.0f) hitPosition = -1.0f;

    return hitPosition;
}

static void UpdateBall(Game *game, float deltaTime)
{
    MatchState *match = &game->match;

    // Ball reset delay after scoring
    if (match->resetTimer > 0)
    {
        match->resetTimer -= deltaTime;
        return;
    }

    // Record previous position for ball trail before moving
    RecordBallTrailPoint(&game->effects, match->ball);

    // Ball movement
    match->ball.x += match->ballSpeedX;
    match->ball.y += match->ballSpeedY;

    // Top and bottom wall collision
    if (match->ball.y - match->ballRadius <= 0)
    {
        match->ball.y = match->ballRadius;
        match->ballSpeedY *= -1;
        SpawnCollisionSparks(&game->effects, (Vector2){ match->ball.x, 2.0f }, 0.0f, 1.0f);
        PlaySfx(&game->audio, game->audio.wallBounce, 1.0f);
    }

    if (match->ball.y + match->ballRadius >= SCREEN_HEIGHT)
    {
        match->ball.y = SCREEN_HEIGHT - match->ballRadius;
        match->ballSpeedY *= -1;
        SpawnCollisionSparks(&game->effects, (Vector2){ match->ball.x, SCREEN_HEIGHT - 2.0f }, 0.0f, -1.0f);
        PlaySfx(&game->audio, game->audio.wallBounce, 1.0f);
    }

    // Player paddle collision
    if (match->ballSpeedX < 0 &&
        CheckCollisionCircleRec(match->ball, match->ballRadius, match->player))
    {
        match->ballSpeedX = 4.0f * match->ballSpeedScale;

        float hitPosition = CalculatePaddleHitPosition(match->ball.y, match->player);
        match->ballSpeedY = hitPosition * 5.0f * match->ballSpeedScale;

        match->ball.x = match->player.x + match->player.width + match->ballRadius;

        TriggerPaddleImpact(&game->effects, true, (Vector2){ match->player.x + match->player.width, match->ball.y });
        PlaySfx(&game->audio, game->audio.paddleHit, 1.0f + (match->ballSpeedScale - 1.0f) * 0.25f);
    }

    // Opponent paddle collision
    if (match->ballSpeedX > 0 &&
        CheckCollisionCircleRec(match->ball, match->ballRadius, match->opponent))
    {
        match->ballSpeedX = -4.0f * match->ballSpeedScale;

        float hitPosition = CalculatePaddleHitPosition(match->ball.y, match->opponent);
        match->ballSpeedY = hitPosition * 5.0f * match->ballSpeedScale;

        match->ball.x = match->opponent.x - match->ballRadius;

        TriggerPaddleImpact(&game->effects, false, (Vector2){ match->opponent.x, match->ball.y });
        PlaySfx(&game->audio, game->audio.paddleHit, 0.86f + (match->ballSpeedScale - 1.0f) * 0.25f);
    }

    // Player scores when ball passes opponent
    if (match->ball.x - match->ballRadius > SCREEN_WIDTH)
    {
        match->playerScore++;

        match->ball.x = SCREEN_WIDTH / 2.0f;
        match->ball.y = SCREEN_HEIGHT / 2.0f;

        match->ballSpeedX = -4.0f * match->ballSpeedScale;
        match->ballSpeedY = 4.0f * match->ballSpeedScale;

        match->resetTimer = 1.0f;

        TriggerScoreFeedback(&game->effects, true);
        PlaySfx(&game->audio, game->audio.playerScore, 1.0f);
    }

    // Opponent scores when ball passes player
    if (match->ball.x + match->ballRadius < 0)
    {
        match->opponentScore++;

        match->ball.x = SCREEN_WIDTH / 2.0f;
        match->ball.y = SCREEN_HEIGHT / 2.0f;

        match->ballSpeedX = 4.0f * match->ballSpeedScale;
        match->ballSpeedY = 4.0f * match->ballSpeedScale;

        match->resetTimer = 1.0f;

        TriggerScoreFeedback(&game->effects, false);
        PlaySfx(&game->audio, game->audio.opponentScore, 1.0f);
    }

    // Classic mode: increase ball speed at 5 points
    if (game->mode == CLASSIC)
    {
        if ((match->playerScore >= 5 || match->opponentScore >= 5) &&
            match->ballSpeedScale == 1.0f)
        {
            match->ballSpeedScale = 1.25f;

            match->ballSpeedX *= 1.25f;
            match->ballSpeedY *= 1.25f;
            PlaySfx(&game->audio, game->audio.speedBoost, 1.0f);
        }

        // First to 10 wins
        if (match->playerScore >= 10 || match->opponentScore >= 10)
        {
            game->state = GAME_OVER;
        }
    }

    // Time Attack sudden death
    if (game->mode == TIME_ATTACK && match->suddenDeath)
    {
        if (match->playerScore != match->opponentScore)
        {
            game->state = GAME_OVER;
        }
    }
}

static void UpdateGameplay(Game *game, float deltaTime)
{
    HandleGameplayInput(game);
    if (game->state != PLAYING)
        return;

    UpdateMatchTimer(game, deltaTime);
    if (game->state != PLAYING)
        return;

    if (game->opponentMode == OPPONENT_AI)
    {
        UpdateOpponentAI(&game->match, deltaTime);
    }
    UpdateBall(game, deltaTime);
    UpdateVisualEffects(&game->effects, deltaTime);
}

static float LerpFloat(float start, float end, float t)
{
    return start + (end - start) * t;
}

Color LerpColor(Color a, Color b, float t)
{
    if (t < 0.0f) t = 0.0f;
    if (t > 1.0f) t = 1.0f;

    Color result;
    result.r = (unsigned char)(a.r + (b.r - a.r) * t);
    result.g = (unsigned char)(a.g + (b.g - a.g) * t);
    result.b = (unsigned char)(a.b + (b.b - a.b) * t);
    result.a = (unsigned char)(a.a + (b.a - a.a) * t);
    return result;
}

static float SmoothApproach(float current, float target, float speed, float deltaTime)
{
    float blend = 1.0f - expf(-speed * deltaTime);
    float next = LerpFloat(current, target, blend);
    if (fabsf(target - next) < 0.001f)
        return target;

    return next;
}

static void SpawnVictoryConfetti(Game *game)
{
    VisualEffects *effects = &game->effects;
    ClearConfetti(effects);

    static const Color palette[7] = {
        { 255, 212, 64, 255 },   // Gold
        { 40, 248, 255, 255 },   // Electric Cyan
        { 255, 72, 168, 255 },   // Hot Magenta
        { 255, 96, 84, 255 },    // Coral Red
        { 72, 240, 156, 255 },   // Mint Green
        { 168, 120, 255, 255 },  // Soft Violet
        { 255, 255, 255, 255 }   // Crisp White
    };

    const int halfCount = MAX_CONFETTI / 2;
    for (int i = 0; i < MAX_CONFETTI; i++)
    {
        bool fromLeft = (i < halfCount);
        ConfettiPiece *piece = &effects->confetti[i];

        float baseX = fromLeft ? 24.0f : (float)(SCREEN_WIDTH - 24);
        piece->position.x = baseX + (float)GetRandomValue(-8, 8);
        piece->position.y = 355.0f + (float)GetRandomValue(-14, 14);

        float angleDeg = fromLeft
            ? (float)GetRandomValue(-78, -36)
            : (float)GetRandomValue(-144, -102);
        float angleRad = angleDeg * (PI / 180.0f);
        float speed = (float)GetRandomValue(290, 560);

        piece->velocity.x = cosf(angleRad) * speed;
        piece->velocity.y = sinf(angleRad) * speed;

        piece->rotation = (float)GetRandomValue(0, 359);
        piece->angularVelocity = (float)GetRandomValue(-260, 260);
        piece->width = (float)GetRandomValue(5, 9);
        piece->height = (float)GetRandomValue(3, 5);
        piece->maxLife = (float)GetRandomValue(380, 540) / 100.0f;
        piece->life = piece->maxLife;
        piece->flutterPhase = (float)GetRandomValue(0, 628) / 100.0f;
        piece->color = palette[GetRandomValue(0, 6)];
        piece->active = true;
    }
}

static void UpdateConfetti(VisualEffects *effects, float deltaTime, float elapsedTime)
{
    const float gravity = 122.0f;
    const float maxFallSpeed = 100.0f;
    float dragX = expf(-2.1f * deltaTime);
    float upwardDragY = expf(-1.8f * deltaTime);

    for (int i = 0; i < MAX_CONFETTI; i++)
    {
        ConfettiPiece *piece = &effects->confetti[i];
        if (!piece->active)
            continue;

        piece->velocity.x *= dragX;
        if (piece->velocity.y < 0.0f)
        {
            piece->velocity.y *= upwardDragY;
        }
        piece->velocity.y += gravity * deltaTime;
        if (piece->velocity.y > maxFallSpeed)
        {
            piece->velocity.y = maxFallSpeed;
        }

        float flutterX = sinf(piece->flutterPhase + elapsedTime * 4.2f) * 42.0f;
        piece->position.x += (piece->velocity.x + flutterX) * deltaTime;
        piece->position.y += piece->velocity.y * deltaTime;
        piece->rotation += piece->angularVelocity * deltaTime;
        piece->life -= deltaTime;

        if (piece->life <= 0.0f || piece->position.y > (float)SCREEN_HEIGHT + 24.0f)
        {
            piece->life = 0.0f;
            piece->active = false;
        }
    }
}

static void UpdateUIAnimations(Game *game, float deltaTime)
{
    UIAnimationState *ui = &game->ui;

    // Detect screen transitions automatically without altering gameplay logic
    if (game->state != ui->previousState)
    {
        if (ui->previousState == GAME_OVER)
        {
            ClearConfetti(&game->effects);
        }

        if (game->state == GAME_OVER)
        {
            ui->resultsEntrance = 0.0f;
            ui->screenFadeAlpha = 0.45f;
            SpawnVictoryConfetti(game);

            if (game->opponentMode == OPPONENT_LOCAL_2P ||
                game->match.playerScore > game->match.opponentScore)
                PlaySfx(&game->audio, game->audio.victory, 1.0f);
            else
                PlaySfx(&game->audio, game->audio.defeat, 1.0f);
        }
        else if (game->state == MENU)
        {
            ui->menuSelectionPos = (float)game->selectedMode;
            ui->screenFadeAlpha = 0.75f;
        }
        else if (game->state == CUSTOMIZE)
        {
            ui->customizeSelectionPos = (float)game->customize.selectedCategory;
            ui->ballStyleSelectionPos = (float)game->customize.highlightedBallStyle;
            ui->paddleTargetSelectionPos = (float)game->customize.selectedPaddleTarget;
            ui->paddleStyleSelectionPos = (float)game->customize.highlightedPaddleStyle;
            ui->backgroundTargetSelectionPos = (float)game->customize.selectedBackgroundTarget;
            ui->backgroundStyleSelectionPos = (float)game->customize.highlightedBackgroundStyle;
            ui->screenFadeAlpha = 0.75f;
        }
        else if (game->state == PLAYING)
        {
            ui->screenFadeAlpha = 0.75f;
        }

        ui->previousState = game->state;
    }

    // Continuous clock for gentle prompt breathing
    ui->promptTimer += deltaTime;

    // Smooth, frame-rate-independent menu selection glide
    ui->menuSelectionPos = SmoothApproach(ui->menuSelectionPos, (float)game->selectedMode, 18.0f, deltaTime);
    ui->customizeSelectionPos = SmoothApproach(
        ui->customizeSelectionPos,
        (float)game->customize.selectedCategory,
        18.0f,
        deltaTime
    );
    ui->ballStyleSelectionPos = SmoothApproach(
        ui->ballStyleSelectionPos,
        (float)game->customize.highlightedBallStyle,
        18.0f,
        deltaTime
    );
    ui->paddleTargetSelectionPos = SmoothApproach(
        ui->paddleTargetSelectionPos,
        (float)game->customize.selectedPaddleTarget,
        18.0f,
        deltaTime
    );
    ui->paddleStyleSelectionPos = SmoothApproach(
        ui->paddleStyleSelectionPos,
        (float)game->customize.highlightedPaddleStyle,
        18.0f,
        deltaTime
    );
    ui->backgroundTargetSelectionPos = SmoothApproach(
        ui->backgroundTargetSelectionPos,
        (float)game->customize.selectedBackgroundTarget,
        18.0f,
        deltaTime
    );
    ui->backgroundStyleSelectionPos = SmoothApproach(
        ui->backgroundStyleSelectionPos,
        (float)game->customize.highlightedBackgroundStyle,
        18.0f,
        deltaTime
    );

    if (game->customize.applyConfirmTimer > 0.0f)
    {
        game->customize.applyConfirmTimer -= deltaTime;
        if (game->customize.applyConfirmTimer < 0.0f)
            game->customize.applyConfirmTimer = 0.0f;
    }

    // Results screen entrance progress (~0.28 seconds) & victory confetti update
    if (game->state == GAME_OVER)
    {
        if (ui->resultsEntrance < 1.0f)
        {
            ui->resultsEntrance += deltaTime / 0.28f;
            if (ui->resultsEntrance > 1.0f)
                ui->resultsEntrance = 1.0f;
        }

        UpdateConfetti(&game->effects, deltaTime, ui->promptTimer);
    }

    // Non-blocking screen fade-in decay (~0.16 seconds)
    if (ui->screenFadeAlpha > 0.0f)
    {
        ui->screenFadeAlpha -= deltaTime * 4.5f;
        if (ui->screenFadeAlpha < 0.0f)
            ui->screenFadeAlpha = 0.0f;
    }
}

void UpdateGame(Game *game, float deltaTime)
{
    // Global mute toggle available on all screens
    if (IsKeyPressed(KEY_M))
    {
        game->audio.muted = !game->audio.muted;
        if (!game->audio.muted)
        {
            PlaySfx(&game->audio, game->audio.menuMove, 1.0f);
        }
    }

    switch (game->state)
    {
        case MENU:
            HandleMenuInput(game);
            break;

        case CUSTOMIZE:
            HandleCustomizeInput(game);
            break;

        case PLAYING:
            UpdateGameplay(game, deltaTime);
            break;

        case GAME_OVER:
            HandleResultsInput(game);
            break;
    }

    UpdateUIAnimations(game, deltaTime);
}
