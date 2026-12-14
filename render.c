#include "render.h"
#include "customization.h"
#include <math.h>
#include <stdbool.h>
#include <stddef.h>

// =========================
// VISUAL RESOURCES
// =========================

Image CreatePongWindowIcon(void)
{
    const int size = 64;
    const Color bgColor = (Color){ 18, 18, 24, 255 };            // #121218
    const Color borderColor = (Color){ 40, 40, 52, 255 };
    const Color netColor = (Color){ 70, 72, 84, 255 };

    // Pre-blended glow layers + core colors matching the Main Menu dual-tone theme
    const Color cyanOuterGlow = (Color){ 20, 54, 66, 255 };
    const Color cyanMidGlow = (Color){ 22, 104, 126, 255 };
    const Color cyanCore = (Color){ 24, 224, 255, 255 };

    const Color terraOuterGlow = (Color){ 61, 30, 22, 255 };
    const Color terraMidGlow = (Color){ 125, 52, 28, 255 };
    const Color terraCore = (Color){ 255, 112, 52, 255 };
    const Color terraHighlight = (Color){ 255, 228, 210, 255 };

    const Color trailDim = (Color){ 24, 106, 124, 255 };
    const Color trailMid = (Color){ 24, 180, 204, 255 };
    const Color ballOuterGlow = (Color){ 22, 76, 92, 255 };
    const Color ballMidGlow = (Color){ 24, 212, 244, 255 };

    Image icon = GenImageColor(size, size, bgColor);

    // Subtle dark 2px frame + dual-tone corner accents
    ImageDrawRectangleLines(&icon, 1, 1, 62, 62, borderColor);
    ImageDrawRectangleLines(&icon, 2, 2, 60, 60, borderColor);
    ImageDrawRectangle(&icon, 1, 1, 8, 2, (Color){ 24, 168, 200, 255 });
    ImageDrawRectangle(&icon, 1, 1, 2, 8, (Color){ 24, 168, 200, 255 });
    ImageDrawRectangle(&icon, 1, 61, 8, 2, (Color){ 24, 168, 200, 255 });
    ImageDrawRectangle(&icon, 1, 55, 2, 8, (Color){ 24, 168, 200, 255 });
    ImageDrawRectangle(&icon, 55, 1, 8, 2, (Color){ 208, 90, 46, 255 });
    ImageDrawRectangle(&icon, 61, 1, 2, 8, (Color){ 208, 90, 46, 255 });
    ImageDrawRectangle(&icon, 55, 61, 8, 2, (Color){ 208, 90, 46, 255 });
    ImageDrawRectangle(&icon, 61, 55, 2, 8, (Color){ 208, 90, 46, 255 });

    // Vertical dashed center net line
    for (int y = 6; y <= 50; y += 11)
    {
        ImageDrawRectangle(&icon, 31, y, 2, 7, netColor);
    }

    // Left paddle (Player 1 - electric cyan with glow and highlight)
    ImageDrawRectangle(&icon, 6, 11, 14, 34, cyanOuterGlow);
    ImageDrawRectangle(&icon, 7, 12, 12, 32, cyanMidGlow);
    ImageDrawRectangle(&icon, 9, 14, 8, 28, cyanCore);
    ImageDrawRectangle(&icon, 11, 17, 2, 22, WHITE);

    // Right paddle (Player 2 - warm terracotta/orange with glow and highlight)
    ImageDrawRectangle(&icon, 44, 19, 14, 34, terraOuterGlow);
    ImageDrawRectangle(&icon, 45, 20, 12, 32, terraMidGlow);
    ImageDrawRectangle(&icon, 47, 22, 8, 28, terraCore);
    ImageDrawRectangle(&icon, 51, 25, 2, 22, terraHighlight);

    // Subtle square ball motion trail dots
    ImageDrawRectangle(&icon, 19, 25, 4, 4, trailDim);
    ImageDrawRectangle(&icon, 23, 22, 6, 6, trailMid);

    // Glowing white/cyan square ball near center-top
    ImageDrawRectangle(&icon, 26, 15, 14, 14, ballOuterGlow);
    ImageDrawRectangle(&icon, 28, 17, 10, 10, ballMidGlow);
    ImageDrawRectangle(&icon, 29, 18, 8, 8, WHITE);

    return icon;
}

static Font LoadFontWithFallback(const char *path, int baseSize, bool *ownsFont)
{
    *ownsFont = false;

    if (FileExists(path))
    {
        Font loaded = LoadFontEx(path, baseSize, NULL, 0);
        if (IsFontValid(loaded))
        {
            GenTextureMipmaps(&loaded.texture);
            SetTextureFilter(loaded.texture, TEXTURE_FILTER_TRILINEAR);
            *ownsFont = true;
            return loaded;
        }
    }

    return GetFontDefault();
}

VisualConfig CreateDefaultVisualConfig(void)
{
    VisualConfig config;
    config.ballStyle = BALL_STYLE_CLASSIC;
    config.playerPaddleStyle = PADDLE_STYLE_CLASSIC;
    config.opponentPaddleStyle = PADDLE_STYLE_CLASSIC;
    config.menuBackgroundStyle = BACKGROUND_STYLE_CLASSIC;
    config.gameplayBackgroundStyle = BACKGROUND_STYLE_CLASSIC;

    // Minimalist monochrome arcade palette
    config.backgroundColor = BLACK;
    config.surfaceColor = (Color){ 10, 10, 10, 255 };
    config.primaryTextColor = WHITE;
    config.secondaryTextColor = (Color){ 200, 200, 200, 255 };
    config.mutedTextColor = (Color){ 110, 110, 110, 255 };
    config.subtleBorderColor = (Color){ 46, 46, 46, 255 };
    config.courtLineColor = (Color){ 54, 54, 54, 255 };
    config.courtAccentColor = (Color){ 82, 82, 82, 255 };

    config.ballColor = WHITE;
    config.playerPaddleColor = WHITE;
    config.opponentPaddleColor = WHITE;

    // Load Consolas (regular + bold) with fallback to Raylib's default font
    config.fontRegular = LoadFontWithFallback("C:/Windows/Fonts/consola.ttf", 64, &config.ownsRegularFont);
    config.fontBold = LoadFontWithFallback("C:/Windows/Fonts/consolab.ttf", 64, &config.ownsBoldFont);

    // If only regular Consolas loaded, use it for bold text as well
    if (!config.ownsBoldFont && config.ownsRegularFont)
    {
        config.fontBold = config.fontRegular;
    }

    return config;
}

void UnloadVisualResources(VisualConfig *visuals)
{
    if (visuals->ownsBoldFont)
    {
        UnloadFont(visuals->fontBold);
        visuals->ownsBoldFont = false;
    }

    if (visuals->ownsRegularFont)
    {
        UnloadFont(visuals->fontRegular);
        visuals->ownsRegularFont = false;
    }
}

// =========================
// DRAWING
// =========================

void DrawTextCentered(Font font, const char *text, float centerX, float centerY,
                      float fontSize, float spacing, Color color)
{
    Vector2 size = MeasureTextEx(font, text, fontSize, spacing);
    Vector2 position = {
        (float)(int)(centerX - size.x / 2.0f),
        (float)(int)(centerY - size.y / 2.0f)
    };
    DrawTextEx(font, text, position, fontSize, spacing, color);
}

void DrawTextLeftVCentered(Font font, const char *text, float x, float centerY,
                           float fontSize, float spacing, Color color)
{
    Vector2 size = MeasureTextEx(font, text, fontSize, spacing);
    Vector2 position = {
        (float)(int)x,
        (float)(int)(centerY - size.y / 2.0f)
    };
    DrawTextEx(font, text, position, fontSize, spacing, color);
}

void DrawTextRightVCentered(Font font, const char *text, float rightX, float centerY,
                            float fontSize, float spacing, Color color)
{
    Vector2 size = MeasureTextEx(font, text, fontSize, spacing);
    Vector2 position = {
        (float)(int)(rightX - size.x),
        (float)(int)(centerY - size.y / 2.0f)
    };
    DrawTextEx(font, text, position, fontSize, spacing, color);
}

static void DrawDashedCenterLine(Color color)
{
    const int centerX = SCREEN_WIDTH / 2 - 1;
    for (int y = 14; y < SCREEN_HEIGHT - 14; y += 22)
    {
        DrawRectangle(centerX, y, 2, 12, color);
    }
}

static void DrawCourtFrame(const VisualConfig *visuals)
{
    // Subtle top and bottom rails flush with real collision boundaries
    DrawRectangle(0, 0, SCREEN_WIDTH, 2, (Color){ 42, 42, 42, 255 });
    DrawRectangle(0, SCREEN_HEIGHT - 2, SCREEN_WIDTH, 2, (Color){ 42, 42, 42, 255 });

    // Football Pitch already provides its own halfway line, center circle, and corner arcs
    if (visuals->gameplayBackgroundStyle == BACKGROUND_STYLE_FOOTBALL_PITCH)
        return;

    // Subtle corner brackets
    const int cornerLen = 18;
    DrawRectangle(0, 0, cornerLen, 2, visuals->courtAccentColor);
    DrawRectangle(0, 0, 2, cornerLen, visuals->courtAccentColor);

    DrawRectangle(SCREEN_WIDTH - cornerLen, 0, cornerLen, 2, visuals->courtAccentColor);
    DrawRectangle(SCREEN_WIDTH - 2, 0, 2, cornerLen, visuals->courtAccentColor);

    DrawRectangle(0, SCREEN_HEIGHT - 2, cornerLen, 2, visuals->courtAccentColor);
    DrawRectangle(0, SCREEN_HEIGHT - cornerLen, 2, cornerLen, visuals->courtAccentColor);

    DrawRectangle(SCREEN_WIDTH - cornerLen, SCREEN_HEIGHT - 2, cornerLen, 2, visuals->courtAccentColor);
    DrawRectangle(SCREEN_WIDTH - 2, SCREEN_HEIGHT - cornerLen, 2, cornerLen, visuals->courtAccentColor);

    // Faint center circle and dashed divider
    DrawCircleLinesEx(
        (Vector2){ SCREEN_WIDTH / 2.0f, SCREEN_HEIGHT / 2.0f },
        42.0f,
        1.5f,
        Fade(visuals->primaryTextColor, 0.08f)
    );
    DrawDashedCenterLine(visuals->courtLineColor);
}

static void DrawBackground(const Game *game)
{
    const VisualConfig *visuals = &game->visuals;
    BackgroundStyle activeStyle = (game->state == PLAYING)
        ? visuals->gameplayBackgroundStyle
        : visuals->menuBackgroundStyle;

    ClearBackground(visuals->backgroundColor);
    DrawBackgroundInBounds(
        (Rectangle){ 0.0f, 0.0f, (float)SCREEN_WIDTH, (float)SCREEN_HEIGHT },
        activeStyle,
        visuals,
        game->ui.promptTimer
    );
}

void DrawMenuBackgroundMotif(const VisualConfig *visuals)
{
    const float centerX = SCREEN_WIDTH / 2.0f;

    DrawDashedCenterLine(Fade(visuals->primaryTextColor, 0.06f));
    DrawCircleLinesEx(
        (Vector2){ centerX, SCREEN_HEIGHT / 2.0f },
        54.0f,
        1.5f,
        Fade(visuals->primaryTextColor, 0.04f)
    );
    DrawRectangle(0, 0, SCREEN_WIDTH, 2, (Color){ 30, 30, 30, 255 });
    DrawRectangle(0, SCREEN_HEIGHT - 2, SCREEN_WIDTH, 2, (Color){ 30, 30, 30, 255 });
}

void DrawSelectableMenuList(const VisualConfig *visuals,
                            const char *const *titles,
                            const char *const *meta,
                            int count,
                            float startY,
                            float rowHeight,
                            float rowGap,
                            float selectionPos)
{
    const float rowW = 410.0f;
    const float rowX = SCREEN_WIDTH / 2.0f - rowW / 2.0f;
    const float rowStride = rowHeight + rowGap;

    // Base outlines for all rows
    for (int i = 0; i < count; i++)
    {
        Rectangle rowRect = { rowX, startY + i * rowStride, rowW, rowHeight };
        DrawRectangleRoundedLinesEx(rowRect, 0.14f, 6, 1.0f, (Color){ 34, 34, 34, 255 });
    }

    // Smoothly interpolated selection highlight and left indicator bar
    float highlightY = startY + selectionPos * rowStride;
    Rectangle highlightRect = { rowX, highlightY, rowW, rowHeight };
    DrawRectangleRounded(highlightRect, 0.14f, 6, Fade(visuals->primaryTextColor, 0.08f));
    DrawRectangleRoundedLinesEx(highlightRect, 0.14f, 6, 1.25f, Fade(visuals->primaryTextColor, 0.45f));
    DrawRectangle((int)rowX, (int)(highlightY + 8.0f), 3, (int)(rowHeight - 16.0f), visuals->primaryTextColor);

    // Row labels with smooth brightness crossfade
    const Color dimMetaColor = (Color){ 74, 74, 74, 255 };
    for (int i = 0; i < count; i++)
    {
        float activeWeight = 1.0f - fabsf(selectionPos - (float)i);
        if (activeWeight < 0.0f) activeWeight = 0.0f;
        if (activeWeight > 1.0f) activeWeight = 1.0f;

        float rowCenterY = startY + i * rowStride + rowHeight / 2.0f;
        Color titleColor = LerpColor(visuals->mutedTextColor, visuals->primaryTextColor, activeWeight);
        Color metaColor = LerpColor(dimMetaColor, visuals->secondaryTextColor, activeWeight);

        DrawTextLeftVCentered(visuals->fontBold, titles[i], rowX + 24.0f, rowCenterY, 19.0f, 1.2f, titleColor);
        DrawTextRightVCentered(visuals->fontRegular, meta[i], rowX + rowW - 22.0f, rowCenterY, 13.0f, 1.0f, metaColor);
    }
}

static void DrawArcadeLetter(int letterIndex, float x, float y, float expand, Color color)
{
    const float t = 11.0f;
    const float e = expand;

    switch (letterIndex)
    {
        case 0: // P
            DrawRectangleRec((Rectangle){ x - e, y - e, t + e * 2.0f, 56.0f + e * 2.0f }, color);
            DrawRectangleRec((Rectangle){ x - e, y - e, 43.0f + e * 2.0f, t + e * 2.0f }, color);
            DrawRectangleRec((Rectangle){ x + 37.0f - e, y + 5.0f - e, t + e * 2.0f, 25.0f + e * 2.0f }, color);
            DrawRectangleRec((Rectangle){ x - e, y + 24.0f - e, 43.0f + e * 2.0f, t + e * 2.0f }, color);
            break;

        case 1: // O
            DrawRectangleRec((Rectangle){ x + 5.0f - e, y - e, 38.0f + e * 2.0f, t + e * 2.0f }, color);
            DrawRectangleRec((Rectangle){ x + 5.0f - e, y + 45.0f - e, 38.0f + e * 2.0f, t + e * 2.0f }, color);
            DrawRectangleRec((Rectangle){ x - e, y + 5.0f - e, t + e * 2.0f, 46.0f + e * 2.0f }, color);
            DrawRectangleRec((Rectangle){ x + 37.0f - e, y + 5.0f - e, t + e * 2.0f, 46.0f + e * 2.0f }, color);
            break;

        case 2: // N
        {
            DrawRectangleRec((Rectangle){ x - e, y - e, t + e * 2.0f, 56.0f + e * 2.0f }, color);
            DrawRectangleRec((Rectangle){ x + 37.0f - e, y - e, t + e * 2.0f, 56.0f + e * 2.0f }, color);

            Vector2 p1 = { x + 7.5f, y + 7.0f };
            Vector2 p2 = { x + 40.5f, y + 49.0f };
            float dx = p2.x - p1.x;
            float dy = p2.y - p1.y;
            float length = sqrtf(dx * dx + dy * dy);
            float angleDeg = atan2f(dy, dx) * (180.0f / PI);
            float diagThickness = t + e * 2.0f;

            DrawRectanglePro(
                (Rectangle){ p1.x, p1.y, length, diagThickness },
                (Vector2){ 0.0f, diagThickness * 0.5f },
                angleDeg,
                color
            );
            break;
        }

        case 3: // G
            DrawRectangleRec((Rectangle){ x + 5.0f - e, y - e, 42.0f + e * 2.0f, t + e * 2.0f }, color);
            DrawRectangleRec((Rectangle){ x - e, y + 5.0f - e, t + e * 2.0f, 46.0f + e * 2.0f }, color);
            DrawRectangleRec((Rectangle){ x + 5.0f - e, y + 45.0f - e, 38.0f + e * 2.0f, t + e * 2.0f }, color);
            DrawRectangleRec((Rectangle){ x + 37.0f - e, y + 26.0f - e, t + e * 2.0f, 25.0f + e * 2.0f }, color);
            DrawRectangleRec((Rectangle){ x + 23.0f - e, y + 25.0f - e, 25.0f + e * 2.0f, 10.0f + e * 2.0f }, color);
            DrawRectangleRec((Rectangle){ x + 37.0f - e, y + 5.0f - e, t + e * 2.0f, 8.0f + e * 2.0f }, color);
            break;

        default:
            break;
    }
}

static void DrawMainMenuLogo(const Game *game, int centerX, int centerY)
{
    const VisualConfig *visuals = &game->visuals;
    const float cx = (float)centerX;
    const float baseY = (float)centerY;
    const float t = (float)GetTime();

    // Subtle dynamic motion and neon glow breathing
    const float floatY = sinf(t * 2.0f) * 2.0f;
    const float glowPulse = 0.80f + 0.20f * sinf(t * 3.2f);

    // Dual-tone retro arcade palette (P1 cyan vs P2 warm terracotta)
    const Color shadowCharcoal = (Color){ 28, 25, 23, 255 };    // #1c1917
    const Color shadowTerracotta = (Color){ 59, 20, 4, 255 };   // #3b1404
    const Color neonCyan = (Color){ 24, 224, 255, 255 };
    const Color deepCyan = (Color){ 16, 138, 235, 255 };
    const Color neonTerra = (Color){ 255, 112, 52, 255 };
    const Color deepTerra = (Color){ 196, 66, 26, 255 };
    const Color coreSilver = (Color){ 214, 222, 232, 255 };
    const Color innerSep = (Color){ 16, 14, 14, 255 };

    // -----------------------------------------
    // 1. TOP RIBBON BANNER ("RETRO ARCADE")
    // -----------------------------------------
    const float ribbonY = baseY - 96.0f;
    const float badgeW = 144.0f;
    const float badgeH = 19.0f;
    Rectangle badge = { cx - badgeW * 0.5f, ribbonY - badgeH * 0.5f, badgeW, badgeH };

    // Vintage stepped bracket wings flanking the ribbon
    DrawLineEx((Vector2){ cx - 166.0f, ribbonY }, (Vector2){ badge.x - 10.0f, ribbonY }, 1.5f, Fade(neonCyan, 0.45f));
    DrawLineEx((Vector2){ cx - 166.0f, ribbonY }, (Vector2){ cx - 174.0f, ribbonY + 8.0f }, 1.5f, Fade(neonCyan, 0.35f));
    DrawRectangle((int)(cx - 170.0f), (int)(ribbonY - 2.0f), 4, 4, Fade(neonCyan, 0.70f));

    DrawLineEx((Vector2){ badge.x + badge.width + 10.0f, ribbonY }, (Vector2){ cx + 166.0f, ribbonY }, 1.5f, Fade(neonTerra, 0.45f));
    DrawLineEx((Vector2){ cx + 166.0f, ribbonY }, (Vector2){ cx + 174.0f, ribbonY + 8.0f }, 1.5f, Fade(neonTerra, 0.35f));
    DrawRectangle((int)(cx + 166.0f), (int)(ribbonY - 2.0f), 4, 4, Fade(neonTerra, 0.70f));

    // Framed ribbon badge with dual-tone edge caps
    DrawRectangleRounded(badge, 0.28f, 6, (Color){ 18, 16, 16, 235 });
    DrawRectangleRoundedLinesEx(badge, 0.28f, 6, 1.0f, (Color){ 68, 66, 64, 255 });
    DrawRectangle((int)(badge.x + 2.0f), (int)(badge.y + 4.0f), 2, (int)(badge.height - 8.0f), neonCyan);
    DrawRectangle((int)(badge.x + badge.width - 4.0f), (int)(badge.y + 4.0f), 2, (int)(badge.height - 8.0f), neonTerra);

    DrawTextCentered(
        visuals->fontBold,
        "RETRO ARCADE",
        cx,
        ribbonY,
        10.0f,
        2.4f,
        (Color){ 216, 214, 210, 255 }
    );

    // -----------------------------------------
    // 2. BOUNCING RETRO SQUARE BALL & SPARKS
    // -----------------------------------------
    const float ballPhase = t * 2.1f;
    const float ballX = cx + sinf(ballPhase) * 64.0f;
    const float ballBounce = fabsf(sinf(ballPhase * 2.0f));
    const float ballY = baseY - 66.0f - ballBounce * 9.0f;
    const Color ballTint = (ballX < cx) ? neonCyan : neonTerra;

    // Subtle fading square trail behind the bouncing ball
    for (int step = 3; step >= 1; step--)
    {
        float prevPhase = ballPhase - (float)step * 0.14f;
        float prevX = cx + sinf(prevPhase) * 64.0f;
        float prevY = baseY - 66.0f - fabsf(sinf(prevPhase * 2.0f)) * 9.0f;
        float trailSize = 6.0f - (float)step * 1.1f;
        float trailAlpha = (0.36f - (float)step * 0.09f) * glowPulse;

        DrawRectangle(
            (int)(prevX - trailSize * 0.5f),
            (int)(prevY - trailSize * 0.5f),
            (int)trailSize,
            (int)trailSize,
            Fade(ballTint, trailAlpha)
        );
    }

    // Soft glow and crisp square ball core
    DrawRectangle((int)(ballX - 6.0f), (int)(ballY - 6.0f), 12, 12, Fade(ballTint, 0.20f * glowPulse));
    DrawRectangle((int)(ballX - 4.0f), (int)(ballY - 4.0f), 8, 8, Fade(ballTint, 0.45f * glowPulse));
    DrawRectangle((int)(ballX - 3.0f), (int)(ballY - 3.0f), 6, 6, WHITE);

    // Subtle spark particles peaking near the bottom of each bounce
    float sparkIntensity = 1.0f - ballBounce;
    if (sparkIntensity > 0.35f)
    {
        float sAlpha = ((sparkIntensity - 0.35f) / 0.65f) * 0.85f;
        float spread = (1.0f - sparkIntensity) * 14.0f + 5.0f;
        DrawRectangle((int)(ballX - spread), (int)(ballY - 3.0f), 2, 2, Fade(ballTint, sAlpha));
        DrawRectangle((int)(ballX + spread - 2.0f), (int)(ballY - 2.0f), 2, 2, Fade(WHITE, sAlpha));
        DrawRectangle((int)(ballX - spread * 0.6f), (int)(ballY + 4.0f), 2, 2, Fade(WHITE, sAlpha * 0.8f));
        DrawRectangle((int)(ballX + spread * 0.6f), (int)(ballY + 3.0f), 2, 2, Fade(ballTint, sAlpha * 0.8f));
    }

    // -----------------------------------------
    // 3. MINI DECORATIVE SIDE PADDLES & TRAILS
    // -----------------------------------------
    const float paddleW = 8.0f;
    const float paddleH = 44.0f;
    const float letterTopY = baseY - 58.0f + floatY;
    const float leftPaddleX = cx - 166.0f;
    const float rightPaddleX = cx + 158.0f;

    float leftOffset = sinf(t * 2.4f) * 7.0f;
    float rightOffset = sinf(t * 2.4f + 2.5f) * 7.0f;
    float leftVel = cosf(t * 2.4f);
    float rightVel = cosf(t * 2.4f + 2.5f);

    float leftPaddleY = letterTopY + 6.0f + leftOffset;
    float rightPaddleY = letterTopY + 6.0f + rightOffset;

    // Glowing speed trails (vertical motion afterimages + horizontal energy streaks)
    for (int i = 3; i >= 1; i--)
    {
        float trailAlpha = (0.24f - (float)i * 0.06f) * glowPulse;
        float shiftY = -leftVel * (float)i * 4.0f;
        float shiftX = -(float)i * 5.0f;
        DrawRectangleRounded(
            (Rectangle){ leftPaddleX + shiftX, leftPaddleY + shiftY, paddleW, paddleH },
            0.35f,
            4,
            Fade(neonCyan, trailAlpha)
        );

        float rShiftY = -rightVel * (float)i * 4.0f;
        float rShiftX = (float)i * 5.0f;
        DrawRectangleRounded(
            (Rectangle){ rightPaddleX + rShiftX, rightPaddleY + rShiftY, paddleW, paddleH },
            0.35f,
            4,
            Fade(neonTerra, trailAlpha)
        );
    }

    // Left cyan paddle (halo + body + sharp specular strip)
    DrawRectangleRounded((Rectangle){ leftPaddleX - 3.0f, leftPaddleY - 3.0f, paddleW + 6.0f, paddleH + 6.0f }, 0.35f, 4, Fade(neonCyan, 0.22f * glowPulse));
    DrawRectangleRounded((Rectangle){ leftPaddleX, leftPaddleY, paddleW, paddleH }, 0.35f, 4, neonCyan);
    DrawRectangle((int)(leftPaddleX + 2.0f), (int)(leftPaddleY + 4.0f), 2, (int)(paddleH - 8.0f), WHITE);

    // Right terracotta paddle (halo + body + sharp specular strip)
    DrawRectangleRounded((Rectangle){ rightPaddleX - 3.0f, rightPaddleY - 3.0f, paddleW + 6.0f, paddleH + 6.0f }, 0.35f, 4, Fade(neonTerra, 0.22f * glowPulse));
    DrawRectangleRounded((Rectangle){ rightPaddleX, rightPaddleY, paddleW, paddleH }, 0.35f, 4, neonTerra);
    DrawRectangle((int)(rightPaddleX + paddleW - 4.0f), (int)(rightPaddleY + 4.0f), 2, (int)(paddleH - 8.0f), (Color){ 255, 224, 200, 255 });

    // -----------------------------------------
    // 4. BOLD 3D BLOCK "P O N G" LETTERFORMS
    // -----------------------------------------
    const float letterW = 48.0f;
    const float letterH = 56.0f;
    const float letterGap = 16.0f;
    const float wordW = letterW * 4.0f + letterGap * 3.0f;
    const float startX = cx - wordW * 0.5f;

    // Pass A: Soft ambient dual neon halo
    for (int i = 0; i < 4; i++)
    {
        float lx = startX + (float)i * (letterW + letterGap);
        Color glowColor = (i < 2) ? neonCyan : neonTerra;
        DrawArcadeLetter(i, lx, letterTopY, 7.0f, Fade(glowColor, 0.08f * glowPulse));
        DrawArcadeLetter(i, lx, letterTopY, 4.2f, Fade(glowColor, 0.16f * glowPulse));
    }

    // Pass B: Deep 3D extrusion / drop shadow (#1c1917 -> #3b1404)
    for (int depth = 7; depth >= 1; depth--)
    {
        float d = (float)depth;
        Color layerColor = (depth >= 4) ? shadowCharcoal : shadowTerracotta;
        for (int i = 0; i < 4; i++)
        {
            float lx = startX + (float)i * (letterW + letterGap);
            DrawArcadeLetter(i, lx + d, letterTopY + d, 1.5f, layerColor);
        }
    }

    // Pass C: Double neon outline (cyan on left P/O, terracotta on right N/G) + dark inner separator
    for (int i = 0; i < 4; i++)
    {
        float lx = startX + (float)i * (letterW + letterGap);
        Color outerAccent = (i < 2) ? deepCyan : deepTerra;
        Color mainOutline = (i < 2) ? neonCyan : neonTerra;
        float rimShiftX = (i < 2) ? -1.5f : 1.5f;

        DrawArcadeLetter(i, lx + rimShiftX, letterTopY, 3.2f, Fade(outerAccent, 0.90f));
        DrawArcadeLetter(i, lx, letterTopY, 2.6f, mainOutline);
        DrawArcadeLetter(i, lx, letterTopY, 1.1f, innerSep);
    }

    // Pass D: Bold block letter core with upper chrome sheen and lower dual-tone reflection
    for (int i = 0; i < 4; i++)
    {
        float lx = startX + (float)i * (letterW + letterGap);
        DrawArcadeLetter(i, lx, letterTopY, 0.0f, coreSilver);
    }

    // Upper bright highlight band (horizon reflection across top 45% of letterforms)
    BeginScissorMode((int)(startX - 4.0f), (int)(letterTopY - 2.0f), (int)(wordW + 8.0f), (int)(letterH * 0.46f));
    for (int i = 0; i < 4; i++)
    {
        float lx = startX + (float)i * (letterW + letterGap);
        DrawArcadeLetter(i, lx, letterTopY, 0.0f, WHITE);
    }
    EndScissorMode();

    // Lower dual-tone sheen band (subtle cyan bounce on P/O, warm terracotta bounce on N/G)
    BeginScissorMode(
        (int)(startX - 4.0f),
        (int)(letterTopY + letterH * 0.70f),
        (int)(wordW + 8.0f),
        (int)(letterH * 0.34f)
    );
    for (int i = 0; i < 4; i++)
    {
        float lx = startX + (float)i * (letterW + letterGap);
        Color bounceTint = (i < 2) ? neonCyan : neonTerra;
        DrawArcadeLetter(i, lx, letterTopY, 0.0f, Fade(bounceTint, 0.24f));
    }
    EndScissorMode();

    // Subtle inner retro scanline texture localized to each letterform
    for (int i = 0; i < 4; i++)
    {
        float lx = startX + (float)i * (letterW + letterGap);
        for (int sy = (int)letterTopY + 3; sy < (int)(letterTopY + letterH); sy += 4)
        {
            DrawRectangle((int)lx, sy, (int)letterW, 1, Fade(BLACK, 0.14f));
        }
    }

    // -----------------------------------------
    // 5. BOTTOM NEON CIRCUIT UNDERLINE & TAGLINE
    // -----------------------------------------
    const float lineY = baseY + 14.0f;

    // Soft neon glow behind underline
    DrawLineEx((Vector2){ cx - 170.0f, lineY }, (Vector2){ cx, lineY }, 5.0f, Fade(neonCyan, 0.16f * glowPulse));
    DrawLineEx((Vector2){ cx, lineY }, (Vector2){ cx + 170.0f, lineY }, 5.0f, Fade(neonTerra, 0.16f * glowPulse));

    // Crisp dual-tone neon line with stepped circuit/tech notches
    DrawLineEx((Vector2){ cx - 170.0f, lineY }, (Vector2){ cx - 122.0f, lineY }, 2.0f, neonCyan);
    DrawLineEx((Vector2){ cx - 122.0f, lineY }, (Vector2){ cx - 115.0f, lineY + 4.0f }, 2.0f, neonCyan);
    DrawLineEx((Vector2){ cx - 115.0f, lineY + 4.0f }, (Vector2){ cx - 82.0f, lineY + 4.0f }, 2.0f, neonCyan);
    DrawLineEx((Vector2){ cx - 82.0f, lineY + 4.0f }, (Vector2){ cx - 75.0f, lineY }, 2.0f, neonCyan);
    DrawLineEx((Vector2){ cx - 75.0f, lineY }, (Vector2){ cx - 4.0f, lineY }, 2.0f, neonCyan);

    DrawLineEx((Vector2){ cx + 4.0f, lineY }, (Vector2){ cx + 75.0f, lineY }, 2.0f, neonTerra);
    DrawLineEx((Vector2){ cx + 75.0f, lineY }, (Vector2){ cx + 82.0f, lineY + 4.0f }, 2.0f, neonTerra);
    DrawLineEx((Vector2){ cx + 82.0f, lineY + 4.0f }, (Vector2){ cx + 115.0f, lineY + 4.0f }, 2.0f, neonTerra);
    DrawLineEx((Vector2){ cx + 115.0f, lineY + 4.0f }, (Vector2){ cx + 122.0f, lineY }, 2.0f, neonTerra);
    DrawLineEx((Vector2){ cx + 122.0f, lineY }, (Vector2){ cx + 170.0f, lineY }, 2.0f, neonTerra);

    // Terminal circuit pads and center node
    DrawRectangle((int)(cx - 174.0f), (int)(lineY - 2.0f), 4, 4, neonCyan);
    DrawRectangle((int)(cx + 170.0f), (int)(lineY - 2.0f), 4, 4, neonTerra);
    DrawRectanglePro((Rectangle){ cx, lineY, 6.0f, 6.0f }, (Vector2){ 3.0f, 3.0f }, 45.0f, WHITE);

    // Subtitle below underline ("LOCAL 2-PLAYER  ▪  SYNTH AUDIO")
    const float subY = baseY + 32.0f;
    DrawTextRightVCentered(visuals->fontBold, "LOCAL 2-PLAYER", cx - 10.0f, subY, 11.0f, 1.6f, Fade(neonCyan, 0.85f));
    DrawRectanglePro((Rectangle){ cx, subY, 4.0f, 4.0f }, (Vector2){ 2.0f, 2.0f }, 45.0f, (Color){ 175, 175, 175, 255 });
    DrawTextLeftVCentered(visuals->fontBold, "SYNTH AUDIO", cx + 10.0f, subY, 11.0f, 1.6f, Fade(neonTerra, 0.85f));
}

static void DrawMainMenu(const Game *game)
{
    const VisualConfig *visuals = &game->visuals;
    const float centerX = SCREEN_WIDTH / 2.0f;

    DrawMenuBackgroundMotif(visuals);

    // Stylized procedural retro arcade PONG logo
    DrawMainMenuLogo(game, SCREEN_WIDTH / 2, 130);

    // Main menu options with shared smooth sliding highlight
    const char *playersMeta = (game->opponentMode == OPPONENT_LOCAL_2P)
        ? "< 2P LOCAL >"
        : "< 1P VS AI >";
    const char *menuTitles[MAIN_MENU_OPTION_COUNT] = {
        "CLASSIC",
        "TIME ATTACK",
        "PLAYERS",
        "CUSTOMIZE"
    };
    const char *menuMeta[MAIN_MENU_OPTION_COUNT] = {
        "FIRST TO 10",
        "2:00 MATCH",
        playersMeta,
        "VISUAL STYLES"
    };

    DrawSelectableMenuList(
        visuals,
        menuTitles,
        menuMeta,
        MAIN_MENU_OPTION_COUNT,
        186.0f,
        38.0f,
        8.0f,
        game->ui.menuSelectionPos
    );

    // Start / toggle / open prompt with gentle breathing effect (68%-100% opacity)
    float promptAlpha = 0.68f + 0.32f * (0.5f + 0.5f * sinf(game->ui.promptTimer * 2.8f));
    const char *promptText = "PRESS ENTER TO START";
    if (game->selectedMode == MENU_OPTION_PLAYERS)
    {
        promptText = "PRESS LEFT / RIGHT OR ENTER TO TOGGLE";
    }
    else if (game->selectedMode == MENU_OPTION_CUSTOMIZE)
    {
        promptText = "PRESS ENTER TO CUSTOMIZE";
    }

    DrawTextCentered(
        visuals->fontBold,
        promptText,
        centerX,
        388.0f,
        14.0f,
        1.5f,
        Fade(visuals->primaryTextColor, promptAlpha)
    );

    DrawRectangle(140, 408, SCREEN_WIDTH - 280, 1, (Color){ 30, 30, 30, 255 });
    DrawTextCentered(
        visuals->fontRegular,
        game->audio.muted
            ? "[W / S] OR [UP / DOWN] NAVIGATE   |   [ENTER] CONFIRM   |   [M] SOUND: OFF"
            : "[W / S] OR [UP / DOWN] NAVIGATE   |   [ENTER] CONFIRM   |   [M] MUTE",
        centerX,
        426.0f,
        12.0f,
        0.8f,
        visuals->mutedTextColor
    );
}

static void DrawScoreEdgeFlashes(const VisualEffects *effects, Color color)
{
    const float duration = 0.35f;

    if (effects->leftEdgeFlash > 0.0f)
    {
        float t = effects->leftEdgeFlash / duration;
        DrawRectangle(0, 0, 3, SCREEN_HEIGHT, Fade(color, t * 0.55f));
        DrawRectangleGradientH(3, 0, 24, SCREEN_HEIGHT, Fade(color, t * 0.14f), Fade(color, 0.0f));
    }

    if (effects->rightEdgeFlash > 0.0f)
    {
        float t = effects->rightEdgeFlash / duration;
        DrawRectangle(SCREEN_WIDTH - 3, 0, 3, SCREEN_HEIGHT, Fade(color, t * 0.55f));
        DrawRectangleGradientH(SCREEN_WIDTH - 27, 0, 24, SCREEN_HEIGHT, Fade(color, 0.0f), Fade(color, t * 0.14f));
    }
}

static void DrawPaddleImpactFlash(Rectangle paddle, float flashTimer, Color color)
{
    if (flashTimer <= 0.0f)
        return;

    float t = flashTimer / 0.15f;
    float expand = 3.0f + (1.0f - t) * 2.0f;

    Rectangle halo = {
        paddle.x - expand,
        paddle.y - expand,
        paddle.width + expand * 2.0f,
        paddle.height + expand * 2.0f
    };
    DrawRectangleRounded(halo, 0.25f, 4, Fade(color, t * 0.20f));

    Rectangle rim = {
        paddle.x - 1.5f,
        paddle.y - 1.5f,
        paddle.width + 3.0f,
        paddle.height + 3.0f
    };
    DrawRectangleLinesEx(rim, 1.5f, Fade(color, t * 0.55f));
}

static void DrawBallTrail(const VisualEffects *effects, float ballRadius, Color color)
{
    if (effects->trailCount <= 0)
        return;

    int oldestIndex = (effects->trailHead - effects->trailCount + BALL_TRAIL_LENGTH) % BALL_TRAIL_LENGTH;

    for (int i = 0; i < effects->trailCount; i++)
    {
        int index = (oldestIndex + i) % BALL_TRAIL_LENGTH;
        float ratio = (float)(i + 1) / (float)(effects->trailCount + 1);
        float radius = ballRadius * (0.35f + 0.48f * ratio);
        float alpha = ratio * ratio * 0.22f;

        DrawCircleV(effects->ballTrail[index], radius, Fade(color, alpha));
    }
}

static void DrawCollisionSparks(const VisualEffects *effects, Color color)
{
    for (int i = 0; i < MAX_SPARKS; i++)
    {
        const ImpactSpark *spark = &effects->sparks[i];
        if (!spark->active || spark->maxLife <= 0.0f)
            continue;

        float alpha = (spark->life / spark->maxLife) * 0.80f;
        float half = spark->size / 2.0f;
        DrawRectangleV(
            (Vector2){ spark->position.x - half, spark->position.y - half },
            (Vector2){ spark->size, spark->size },
            Fade(color, alpha)
        );
    }
}

static void DrawServeFeedback(const MatchState *match, const VisualConfig *visuals)
{
    if (match->resetTimer <= 0.0f)
        return;

    float progress = match->resetTimer;
    if (progress > 1.0f) progress = 1.0f;

    float ringRadius = match->ballRadius + 2.0f + progress * 30.0f;
    float alpha = 0.15f + 0.55f * (1.0f - progress);

    DrawCircleLinesEx(match->ball, ringRadius, 1.5f, Fade(visuals->primaryTextColor, alpha));
}

static void DrawGameplay(const Game *game)
{
    const MatchState *match = &game->match;
    const VisualConfig *visuals = &game->visuals;
    const VisualEffects *effects = &game->effects;
    const float centerX = SCREEN_WIDTH / 2.0f;

    // Court framing, center divider, and subtle goal-edge score flashes
    DrawCourtFrame(visuals);
    DrawScoreEdgeFlashes(effects, visuals->primaryTextColor);

    // Top-left mode indicator + subtle speed multiplier pill once speed scales up
    const char *modeLabel = (game->mode == CLASSIC) ? "CLASSIC" : "TIME ATTACK";
    DrawTextLeftVCentered(visuals->fontBold, modeLabel, 22.0f, 22.0f, 13.0f, 1.2f, visuals->mutedTextColor);

    if (match->ballSpeedScale > 1.0f)
    {
        Vector2 modeSize = MeasureTextEx(visuals->fontBold, modeLabel, 13.0f, 1.2f);
        Rectangle speedPill = { 22.0f + modeSize.x + 12.0f, 13.0f, 48.0f, 18.0f };
        DrawRectangleRounded(speedPill, 0.25f, 4, visuals->surfaceColor);
        DrawRectangleRoundedLinesEx(speedPill, 0.25f, 4, 1.0f, visuals->subtleBorderColor);
        DrawTextCentered(
            visuals->fontBold,
            TextFormat("%.2fx", match->ballSpeedScale),
            speedPill.x + speedPill.width / 2.0f,
            speedPill.y + speedPill.height / 2.0f,
            11.0f,
            0.5f,
            visuals->secondaryTextColor
        );
    }

    // Subtle MUTED indicator next to ESC MENU only when muted
    if (game->audio.muted)
    {
        Rectangle mutePill = { SCREEN_WIDTH - 160.0f, 13.0f, 48.0f, 18.0f };
        DrawRectangleRounded(mutePill, 0.25f, 4, visuals->surfaceColor);
        DrawRectangleRoundedLinesEx(mutePill, 0.25f, 4, 1.0f, (Color){ 58, 58, 58, 255 });
        DrawTextCentered(
            visuals->fontBold,
            "MUTED",
            mutePill.x + mutePill.width / 2.0f,
            mutePill.y + mutePill.height / 2.0f,
            10.0f,
            0.5f,
            (Color){ 155, 155, 155, 255 }
        );
    }

    // Top-right ESC: MENU hint
    Rectangle escKeycap = { SCREEN_WIDTH - 102.0f, 13.0f, 32.0f, 18.0f };
    DrawRectangleRounded(escKeycap, 0.25f, 4, visuals->surfaceColor);
    DrawRectangleRoundedLinesEx(escKeycap, 0.25f, 4, 1.0f, (Color){ 58, 58, 58, 255 });
    DrawTextCentered(
        visuals->fontBold,
        "ESC",
        escKeycap.x + escKeycap.width / 2.0f,
        escKeycap.y + escKeycap.height / 2.0f,
        11.0f,
        0.5f,
        (Color){ 155, 155, 155, 255 }
    );
    DrawTextLeftVCentered(visuals->fontBold, "MENU", SCREEN_WIDTH - 64.0f, 22.0f, 11.0f, 1.0f, visuals->mutedTextColor);

    // Centered scores (locked to fixed anchor centers so 2-digit scores never shift)
    const float leftScoreX = centerX - 90.0f;
    const float rightScoreX = centerX + 90.0f;
    const Color playerTagColor = (Color){ 86, 86, 86, 255 };

    float leftScorePulse = effects->playerScoreFlash / 0.35f;
    float rightScorePulse = effects->opponentScoreFlash / 0.35f;

    const char *leftTag = (game->opponentMode == OPPONENT_LOCAL_2P) ? "P1" : "YOU";
    const char *rightTag = (game->opponentMode == OPPONENT_LOCAL_2P) ? "P2" : "CPU";

    DrawTextCentered(visuals->fontBold, leftTag, leftScoreX, 26.0f, 12.0f, 1.5f, playerTagColor);
    DrawTextCentered(visuals->fontBold, rightTag, rightScoreX, 26.0f, 12.0f, 1.5f, playerTagColor);

    DrawTextCentered(
        visuals->fontBold,
        TextFormat("%i", match->playerScore),
        leftScoreX,
        62.0f,
        48.0f + 7.0f * leftScorePulse,
        0.0f,
        visuals->primaryTextColor
    );
    if (leftScorePulse > 0.0f)
    {
        DrawRectangle((int)(leftScoreX - 18.0f), 90, 36, 2, Fade(visuals->primaryTextColor, leftScorePulse * 0.45f));
    }

    DrawTextCentered(
        visuals->fontBold,
        TextFormat("%i", match->opponentScore),
        rightScoreX,
        62.0f,
        48.0f + 7.0f * rightScorePulse,
        0.0f,
        visuals->primaryTextColor
    );
    if (rightScorePulse > 0.0f)
    {
        DrawRectangle((int)(rightScoreX - 18.0f), 90, 36, 2, Fade(visuals->primaryTextColor, rightScorePulse * 0.45f));
    }

    // Time Attack timer pill / Sudden Death badge
    if (game->mode == TIME_ATTACK)
    {
        if (match->suddenDeath)
        {
            Rectangle badge = { centerX - 68.0f, 14.0f, 136.0f, 24.0f };
            DrawRectangleRounded(badge, 0.25f, 6, visuals->primaryTextColor);
            DrawTextCentered(
                visuals->fontBold,
                "SUDDEN DEATH",
                centerX,
                badge.y + badge.height / 2.0f,
                13.0f,
                1.0f,
                visuals->backgroundColor
            );
        }
        else
        {
            int minutes = (int)match->matchTime / 60;
            int seconds = (int)match->matchTime % 60;

            Rectangle timerPill = { centerX - 44.0f, 13.0f, 88.0f, 26.0f };
            DrawRectangleRounded(timerPill, 0.25f, 6, visuals->surfaceColor);
            DrawRectangleRoundedLinesEx(timerPill, 0.25f, 6, 1.0f, (Color){ 56, 56, 56, 255 });
            DrawTextCentered(
                visuals->fontBold,
                TextFormat("%02i:%02i", minutes, seconds),
                centerX,
                timerPill.y + timerPill.height / 2.0f,
                17.0f,
                1.0f,
                visuals->primaryTextColor
            );
        }
    }

    // Subtle local 2P control hints along the bottom edges (kept clear of paddles and court HUD)
    if (game->opponentMode == OPPONENT_LOCAL_2P)
    {
        Color hintColor = Fade(visuals->mutedTextColor, 0.85f);
        DrawTextLeftVCentered(visuals->fontRegular, "P1 (W/S)", 36.0f, SCREEN_HEIGHT - 18.0f, 11.0f, 0.8f, hintColor);
        DrawTextRightVCentered(visuals->fontRegular, "P2 (UP/DOWN)", SCREEN_WIDTH - 36.0f, SCREEN_HEIGHT - 18.0f, 11.0f, 0.8f, hintColor);
    }

    // Gameplay visual feedback behind entities
    DrawBallTrail(effects, match->ballRadius, GetBallTrailColor(visuals));
    DrawCollisionSparks(effects, visuals->primaryTextColor);
    DrawServeFeedback(match, visuals);

    // Paddles (with subtle impact glow) and ball drawn on top
    DrawPaddleImpactFlash(match->player, effects->playerPaddleFlash, visuals->playerPaddleColor);
    DrawPaddle(match->player, visuals->playerPaddleStyle, visuals->playerPaddleColor);

    DrawPaddleImpactFlash(match->opponent, effects->opponentPaddleFlash, visuals->opponentPaddleColor);
    DrawPaddle(match->opponent, visuals->opponentPaddleStyle, visuals->opponentPaddleColor);

    DrawBall(match->ball, match->ballRadius, visuals->ballStyle, visuals->ballColor);
}

static void DrawConfetti(const VisualEffects *effects)
{
    const float fadeDuration = 1.2f;

    for (int i = 0; i < MAX_CONFETTI; i++)
    {
        const ConfettiPiece *piece = &effects->confetti[i];
        if (!piece->active)
            continue;

        float fade = (piece->life < fadeDuration) ? (piece->life / fadeDuration) : 1.0f;
        if (fade < 0.0f) fade = 0.0f;
        float alpha = fade * 0.90f;

        DrawRectanglePro(
            (Rectangle){ piece->position.x, piece->position.y, piece->width, piece->height },
            (Vector2){ piece->width * 0.5f, piece->height * 0.5f },
            piece->rotation,
            Fade(piece->color, alpha)
        );
    }
}

static void DrawResults(const Game *game)
{
    const MatchState *match = &game->match;
    const VisualConfig *visuals = &game->visuals;
    const float centerX = SCREEN_WIDTH / 2.0f;

    // Smooth quadratic ease-out for the Results entrance
    float t = game->ui.resultsEntrance;
    float easeOut = 1.0f - (1.0f - t) * (1.0f - t);
    float headlineOffsetY = (1.0f - easeOut) * 10.0f;
    float cardOffsetY = (1.0f - easeOut) * 4.0f;
    float scoreAlpha = 0.35f + 0.65f * easeOut;

    // Subtle background motif matching Main Menu
    DrawDashedCenterLine(Fade(visuals->primaryTextColor, 0.05f));
    DrawRectangle(0, 0, SCREEN_WIDTH, 2, (Color){ 30, 30, 30, 255 });
    DrawRectangle(0, SCREEN_HEIGHT - 2, SCREEN_WIDTH, 2, (Color){ 30, 30, 30, 255 });

    // Victory confetti drawn behind Results text & scoreboard so UI stays crisp
    DrawConfetti(&game->effects);

    // Match context header
    bool isLocal2P = (game->opponentMode == OPPONENT_LOCAL_2P);
    const char *contextLabel = isLocal2P ? "CLASSIC 2P  -  FINAL RESULT"
                                         : "CLASSIC MATCH  -  FINAL RESULT";
    if (game->mode == TIME_ATTACK)
    {
        if (isLocal2P)
        {
            contextLabel = match->suddenDeath ? "TIME ATTACK 2P  -  SUDDEN DEATH"
                                              : "TIME ATTACK 2P  -  FINAL RESULT";
        }
        else
        {
            contextLabel = match->suddenDeath ? "TIME ATTACK  -  SUDDEN DEATH"
                                              : "TIME ATTACK  -  FINAL RESULT";
        }
    }
    DrawTextCentered(visuals->fontBold, contextLabel, centerX, 74.0f + headlineOffsetY * 0.5f, 13.0f, 1.5f, Fade(visuals->mutedTextColor, easeOut));

    // Winner headline settles gently into position
    bool playerWon = (match->playerScore > match->opponentScore);
    const char *winnerText;
    if (isLocal2P)
    {
        winnerText = playerWon ? "PLAYER 1 WINS!" : "PLAYER 2 WINS!";
    }
    else
    {
        winnerText = playerWon ? "PLAYER WINS" : "COMPUTER WINS";
    }
    DrawTextCentered(visuals->fontBold, winnerText, centerX, 124.0f + headlineOffsetY, 44.0f, 2.0f, Fade(visuals->primaryTextColor, easeOut));

    // Symmetrical divider
    DrawRectangle((int)(centerX - 120.0f), 162, 240, 1, Fade((Color){ 51, 51, 51, 255 }, easeOut));

    // Centered scoreboard card (remains readable throughout the entrance)
    const float cardW = 300.0f;
    const float cardH = 112.0f;
    Rectangle card = { centerX - cardW / 2.0f, 192.0f + cardOffsetY, cardW, cardH };
    DrawRectangleRounded(card, 0.12f, 8, Fade(visuals->surfaceColor, scoreAlpha));
    DrawRectangleRoundedLinesEx(card, 0.12f, 8, 1.25f, Fade(visuals->subtleBorderColor, scoreAlpha));

    const float leftColX = centerX - 74.0f;
    const float rightColX = centerX + 74.0f;

    Color playerLabelColor = playerWon ? visuals->secondaryTextColor : visuals->mutedTextColor;
    Color playerScoreColor = playerWon ? visuals->primaryTextColor : (Color){ 138, 138, 138, 255 };
    Color cpuLabelColor = !playerWon ? visuals->secondaryTextColor : visuals->mutedTextColor;
    Color cpuScoreColor = !playerWon ? visuals->primaryTextColor : (Color){ 138, 138, 138, 255 };

    const char *leftCardLabel = isLocal2P ? "P1" : "YOU";
    const char *rightCardLabel = isLocal2P ? "P2" : "CPU";

    DrawTextCentered(visuals->fontBold, leftCardLabel, leftColX, card.y + 28.0f, 13.0f, 1.5f, Fade(playerLabelColor, scoreAlpha));
    DrawTextCentered(visuals->fontBold, TextFormat("%i", match->playerScore), leftColX, card.y + 72.0f, 46.0f, 0.0f, Fade(playerScoreColor, scoreAlpha));

    DrawTextCentered(visuals->fontRegular, "-", centerX, card.y + 70.0f, 30.0f, 0.0f, Fade((Color){ 68, 68, 68, 255 }, scoreAlpha));

    DrawTextCentered(visuals->fontBold, rightCardLabel, rightColX, card.y + 28.0f, 13.0f, 1.5f, Fade(cpuLabelColor, scoreAlpha));
    DrawTextCentered(visuals->fontBold, TextFormat("%i", match->opponentScore), rightColX, card.y + 72.0f, 46.0f, 0.0f, Fade(cpuScoreColor, scoreAlpha));

    // Return to menu instruction with subtle breathing
    float promptBreath = 0.68f + 0.32f * (0.5f + 0.5f * sinf(game->ui.promptTimer * 2.8f));
    DrawTextCentered(
        visuals->fontBold,
        "PRESS ENTER TO RETURN TO MENU",
        centerX,
        368.0f,
        15.0f,
        1.5f,
        Fade(visuals->secondaryTextColor, easeOut * promptBreath)
    );
}

void DrawGame(const Game *game)
{
    BeginDrawing();
    DrawBackground(game);

    switch (game->state)
    {
        case MENU:
            DrawMainMenu(game);
            break;

        case CUSTOMIZE:
            DrawCustomizeScreen(game);
            break;

        case PLAYING:
            DrawGameplay(game);
            break;

        case GAME_OVER:
            DrawResults(game);
            break;
    }

    // Lightweight non-blocking fade-in overlay on screen transitions
    if (game->ui.screenFadeAlpha > 0.001f)
    {
        DrawRectangle(
            0,
            0,
            SCREEN_WIDTH,
            SCREEN_HEIGHT,
            Fade(game->visuals.backgroundColor, game->ui.screenFadeAlpha)
        );
    }

    EndDrawing();
}
