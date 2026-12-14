#ifndef GAME_H
#define GAME_H

#include "raylib.h"
#include "audio.h"
#include <stdbool.h>

// =========================
// CONSTANTS
// =========================

#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 450
#define TARGET_FPS 60

#define BALL_TRAIL_LENGTH 6
#define MAX_SPARKS 24
#define MAX_CONFETTI 96
#define MAIN_MENU_OPTION_COUNT 4
#define CUSTOMIZE_CATEGORY_COUNT 3
#define BALL_STYLE_COUNT 4
#define PADDLE_STYLE_COUNT 4
#define PADDLE_TARGET_COUNT 2
#define BACKGROUND_STYLE_COUNT 5
#define BACKGROUND_TARGET_COUNT 2

// =========================
// TYPES AND STRUCTS
// =========================

typedef enum
{
    MENU,
    CUSTOMIZE,
    PLAYING,
    GAME_OVER
} GameState;

typedef enum
{
    MENU_OPTION_CLASSIC = 0,
    MENU_OPTION_TIME_ATTACK = 1,
    MENU_OPTION_PLAYERS = 2,
    MENU_OPTION_CUSTOMIZE = 3
} MainMenuOption;

typedef enum
{
    CUSTOMIZE_BALL = 0,
    CUSTOMIZE_PADDLES = 1,
    CUSTOMIZE_BACKGROUND = 2
} CustomizeCategory;

typedef enum
{
    CLASSIC,
    TIME_ATTACK
} GameMode;

typedef enum
{
    OPPONENT_AI = 0,
    OPPONENT_LOCAL_2P = 1
} OpponentMode;

typedef enum
{
    BALL_STYLE_CLASSIC = 0,
    BALL_STYLE_NEON = 1,
    BALL_STYLE_PIXEL = 2,
    BALL_STYLE_CHROME = 3
} BallStyle;

typedef enum
{
    PADDLE_STYLE_CLASSIC = 0,
    PADDLE_STYLE_NEON = 1,
    PADDLE_STYLE_METALLIC = 2,
    PADDLE_STYLE_ENERGY_SHIELD = 3
} PaddleStyle;

typedef enum
{
    PADDLE_TARGET_PLAYER = 0,
    PADDLE_TARGET_OPPONENT = 1
} PaddleTarget;

typedef enum
{
    BACKGROUND_STYLE_CLASSIC = 0,
    BACKGROUND_STYLE_DARK_GRID = 1,
    BACKGROUND_STYLE_DEEP_SPACE = 2,
    BACKGROUND_STYLE_SYNTHWAVE = 3,
    BACKGROUND_STYLE_FOOTBALL_PITCH = 4
} BackgroundStyle;

typedef enum
{
    BACKGROUND_TARGET_MENU = 0,
    BACKGROUND_TARGET_GAMEPLAY = 1
} BackgroundTarget;

typedef struct
{
    BallStyle ballStyle;
    PaddleStyle playerPaddleStyle;
    PaddleStyle opponentPaddleStyle;
    BackgroundStyle menuBackgroundStyle;
    BackgroundStyle gameplayBackgroundStyle;

    // Monochrome UI palette
    Color backgroundColor;
    Color surfaceColor;
    Color primaryTextColor;
    Color secondaryTextColor;
    Color mutedTextColor;
    Color subtleBorderColor;
    Color courtLineColor;
    Color courtAccentColor;

    // Gameplay entity colors
    Color ballColor;
    Color playerPaddleColor;
    Color opponentPaddleColor;

    // Typography
    Font fontRegular;
    Font fontBold;
    bool ownsRegularFont;
    bool ownsBoldFont;
} VisualConfig;

typedef struct
{
    // Scores
    int playerScore;
    int opponentScore;

    // Match settings
    float matchTime;
    float resetTimer;
    bool suddenDeath;

    // Ball speed progression
    float ballSpeedScale;
    float nextSpeedBoost;

    // Paddles
    Rectangle player;
    Rectangle opponent;

    // Opponent AI
    float opponentBaseSpeed;
    float opponentTargetY;
    float opponentReactionTimer;
    float opponentError;

    // Ball
    Vector2 ball;
    float ballSpeedX;
    float ballSpeedY;
    float ballRadius;
} MatchState;

typedef struct
{
    // Main menu smooth selection position (0.0 = Classic, 1.0 = Time Attack, 2.0 = Players, 3.0 = Customize)
    float menuSelectionPos;

    // Customize menu smooth selection position (0.0 = Ball, 1.0 = Paddles, 2.0 = Background)
    float customizeSelectionPos;

    // Ball style submenu smooth selection position (0.0 .. 3.0)
    float ballStyleSelectionPos;

    // Paddle target picker smooth selection position (0.0 = Player, 1.0 = Opponent)
    float paddleTargetSelectionPos;

    // Paddle style submenu smooth selection position (0.0 .. 3.0)
    float paddleStyleSelectionPos;

    // Background target picker smooth selection position (0.0 = Menu, 1.0 = Gameplay)
    float backgroundTargetSelectionPos;

    // Background style submenu smooth selection position (0.0 .. 3.0)
    float backgroundStyleSelectionPos;

    // Elapsed time for gentle breathing prompts
    float promptTimer;

    // Results screen entrance progress (0.0 -> 1.0)
    float resultsEntrance;

    // Lightweight non-blocking screen fade-in overlay (1.0 -> 0.0)
    float screenFadeAlpha;

    // Tracks state changes so transitions trigger without touching gameplay logic
    GameState previousState;
} UIAnimationState;

typedef struct
{
    Vector2 position;
    Vector2 velocity;
    float life;
    float maxLife;
    float size;
    bool active;
} ImpactSpark;

typedef struct
{
    Vector2 position;
    Vector2 velocity;
    float rotation;
    float angularVelocity;
    float width;
    float height;
    float life;
    float maxLife;
    float flutterPhase;
    Color color;
    bool active;
} ConfettiPiece;

typedef struct
{
    // Ball trail ring buffer
    Vector2 ballTrail[BALL_TRAIL_LENGTH];
    int trailHead;
    int trailCount;

    // Paddle impact flash timers (~0.15s)
    float playerPaddleFlash;
    float opponentPaddleFlash;

    // Tiny monochrome collision sparks (~0.20s)
    ImpactSpark sparks[MAX_SPARKS];

    // Celebratory single-burst victory confetti on Results screen
    ConfettiPiece confetti[MAX_CONFETTI];

    // Score feedback timers (~0.35s)
    float playerScoreFlash;
    float opponentScoreFlash;
    float leftEdgeFlash;
    float rightEdgeFlash;
} VisualEffects;

typedef struct
{
    int selectedCategory;
    bool inCategory;
    int highlightedBallStyle;
    int selectedPaddleTarget;
    bool inPaddleStylePicker;
    int highlightedPaddleStyle;
    int selectedBackgroundTarget;
    bool inBackgroundStylePicker;
    int highlightedBackgroundStyle;
    float applyConfirmTimer;
} CustomizeMenuState;

typedef struct
{
    GameState state;
    GameMode mode;
    OpponentMode opponentMode;
    int selectedMode;
    CustomizeMenuState customize;
    MatchState match;
    VisualConfig visuals;
    UIAnimationState ui;
    VisualEffects effects;
    AudioSystem audio;
} Game;

// =========================
// PUBLIC GAME FUNCTIONS
// =========================

void InitializeGame(Game *game);
void UpdateGame(Game *game, float deltaTime);

// Shared helpers used across game logic and rendering/customization
VisualConfig CreateDefaultVisualConfig(void);
PaddleStyle GetTargetPaddleStyle(const Game *game, int target);
BackgroundStyle GetTargetBackgroundStyle(const Game *game, int target);
Color LerpColor(Color a, Color b, float t);

#endif // GAME_H
