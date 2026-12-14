#include "customization.h"
#include "render.h"
#include <math.h>

// =========================
// BACKGROUND STYLES
// =========================

const char *GetBackgroundStyleName(BackgroundStyle style)
{
    switch (style)
    {
        case BACKGROUND_STYLE_DARK_GRID:      return "DARK GRID";
        case BACKGROUND_STYLE_DEEP_SPACE:     return "DEEP SPACE";
        case BACKGROUND_STYLE_SYNTHWAVE:      return "SYNTHWAVE";
        case BACKGROUND_STYLE_FOOTBALL_PITCH: return "FOOTBALL PITCH";
        case BACKGROUND_STYLE_CLASSIC:
        default:                              return "CLASSIC";
    }
}

const char *GetBackgroundStyleShortName(BackgroundStyle style)
{
    switch (style)
    {
        case BACKGROUND_STYLE_DARK_GRID:      return "GRID";
        case BACKGROUND_STYLE_DEEP_SPACE:     return "SPACE";
        case BACKGROUND_STYLE_SYNTHWAVE:      return "SYNTH";
        case BACKGROUND_STYLE_FOOTBALL_PITCH: return "PITCH";
        case BACKGROUND_STYLE_CLASSIC:
        default:                              return "CLASSIC";
    }
}

static const char *GetBackgroundStyleDescription(BackgroundStyle style)
{
    switch (style)
    {
        case BACKGROUND_STYLE_DARK_GRID:      return "Minimal monochrome technical grid";
        case BACKGROUND_STYLE_DEEP_SPACE:     return "Quiet starfield with gentle twinkle";
        case BACKGROUND_STYLE_SYNTHWAVE:      return "Dark monochrome perspective horizon";
        case BACKGROUND_STYLE_FOOTBALL_PITCH: return "Night-match stadium turf with pitch markings";
        case BACKGROUND_STYLE_CLASSIC:
        default:                              return "Pure minimalist black backdrop";
    }
}

static unsigned int HashIndex(unsigned int value)
{
    value ^= value >> 16;
    value *= 0x7feb352du;
    value ^= value >> 15;
    value *= 0x846ca68bu;
    value ^= value >> 16;
    return value;
}

void DrawBackgroundInBounds(Rectangle bounds, BackgroundStyle style, const VisualConfig *visuals, float time)
{
    int bx = (int)bounds.x;
    int by = (int)bounds.y;
    int bw = (int)bounds.width;
    int bh = (int)bounds.height;

    if (bw <= 0 || bh <= 0)
        return;

    BeginScissorMode(bx, by, bw, bh);

    switch (style)
    {
        case BACKGROUND_STYLE_DARK_GRID:
        {
            DrawRectangleGradientV(bx, by, bw, bh, (Color){ 9, 9, 11, 255 }, (Color){ 4, 4, 5, 255 });

            float cell = bounds.width / 16.0f;
            if (cell < 12.0f) cell = 12.0f;

            Color lineColor = (Color){ 19, 19, 22, 255 };
            Color crossColor = (Color){ 42, 42, 48, 255 };

            float centerX = bounds.x + bounds.width * 0.5f;
            float centerY = bounds.y + bounds.height * 0.5f;

            // Anchor grid cleanly to the center of the bounds
            float startX = centerX;
            while (startX - cell > bounds.x) startX -= cell;
            float startY = centerY;
            while (startY - cell > bounds.y) startY -= cell;

            for (float x = startX; x < bounds.x + bounds.width; x += cell)
            {
                DrawLine((int)x, by, (int)x, by + bh, lineColor);
            }

            for (float y = startY; y < bounds.y + bounds.height; y += cell)
            {
                DrawLine(bx, (int)y, bx + bw, (int)y, lineColor);
            }

            // Subtle '+' crosshairs at grid intersections
            float arm = cell * 0.08f;
            if (arm < 2.0f) arm = 2.0f;
            if (arm > 4.0f) arm = 4.0f;

            for (float x = startX; x < bounds.x + bounds.width; x += cell)
            {
                for (float y = startY; y < bounds.y + bounds.height; y += cell)
                {
                    DrawLine((int)(x - arm), (int)y, (int)(x + arm), (int)y, crossColor);
                    DrawLine((int)x, (int)(y - arm), (int)x, (int)(y + arm), crossColor);
                }
            }
            break;
        }

        case BACKGROUND_STYLE_DEEP_SPACE:
        {
            DrawRectangleGradientV(bx, by, bw, bh, (Color){ 4, 4, 7, 255 }, (Color){ 9, 9, 13, 255 });

            // Ultra-subtle monochrome dust clouds for depth without distracting from gameplay
            DrawCircleV(
                (Vector2){ bounds.x + bounds.width * 0.26f, bounds.y + bounds.height * 0.34f },
                bounds.width * 0.24f,
                Fade((Color){ 150, 155, 165, 255 }, 0.025f)
            );
            DrawCircleV(
                (Vector2){ bounds.x + bounds.width * 0.74f, bounds.y + bounds.height * 0.66f },
                bounds.width * 0.28f,
                Fade((Color){ 140, 145, 155, 255 }, 0.022f)
            );

            // Deterministic layered starfield with very gentle opacity breathing
            float scale = bounds.width / (float)SCREEN_WIDTH;
            const int starCount = 58;

            for (int i = 0; i < starCount; i++)
            {
                unsigned int hx = HashIndex((unsigned int)(i * 3 + 11));
                unsigned int hy = HashIndex((unsigned int)(i * 3 + 29));
                unsigned int hp = HashIndex((unsigned int)(i * 3 + 47));

                float sx = bounds.x + ((float)(hx % 1000u) / 1000.0f) * bounds.width;
                float sy = bounds.y + ((float)(hy % 1000u) / 1000.0f) * bounds.height;
                float phase = ((float)(hp % 628u)) / 100.0f;
                float speed = 0.75f + ((float)((hp >> 8) % 100u) / 100.0f) * 0.65f;
                float breath = 0.72f + 0.28f * (0.5f + 0.5f * sinf(time * speed + phase));

                int tier = i % 10;
                if (tier == 0)
                {
                    // Tiny 4-point star highlight
                    float arm = 4.5f * scale;
                    if (arm < 2.0f) arm = 2.0f;
                    float alpha = 0.42f * breath;
                    Color starColor = Fade((Color){ 225, 228, 235, 255 }, alpha);

                    DrawLine((int)(sx - arm), (int)sy, (int)(sx + arm), (int)sy, Fade(starColor, 0.55f));
                    DrawLine((int)sx, (int)(sy - arm), (int)sx, (int)(sy + arm), Fade(starColor, 0.55f));
                    DrawCircleV((Vector2){ sx, sy }, scale < 0.45f ? 1.0f : 1.4f, starColor);
                }
                else if (tier <= 3)
                {
                    // Mid-layer star
                    float size = scale < 0.45f ? 1.2f : 1.8f;
                    float alpha = 0.34f * breath;
                    DrawRectangleV((Vector2){ sx, sy }, (Vector2){ size, size }, Fade((Color){ 210, 212, 220, 255 }, alpha));
                }
                else
                {
                    // Distant faint star
                    float size = scale < 0.45f ? 1.0f : 1.2f;
                    float alpha = 0.20f * breath;
                    DrawRectangleV((Vector2){ sx, sy }, (Vector2){ size, size }, Fade((Color){ 175, 178, 185, 255 }, alpha));
                }
            }
            break;
        }

        case BACKGROUND_STYLE_SYNTHWAVE:
        {
            float horizonY = bounds.y + bounds.height * 0.58f;
            int hy = (int)horizonY;
            int skyH = hy - by;
            int floorH = (by + bh) - hy;
            float centerX = bounds.x + bounds.width * 0.5f;

            // Dark monochrome upper sky
            if (skyH > 0)
            {
                DrawRectangleGradientV(bx, by, bw, skyH, (Color){ 4, 4, 6, 255 }, (Color){ 16, 17, 21, 255 });
            }

            // Subtle monochrome horizon sun silhouette sliced with dark scanlines
            float sunRadius = bounds.height * 0.21f;
            if (sunRadius > 8.0f)
            {
                DrawCircleV(
                    (Vector2){ centerX, horizonY + sunRadius * 0.08f },
                    sunRadius,
                    Fade((Color){ 175, 180, 190, 255 }, 0.085f)
                );

                // Slice subtle horizontal scanlines across the lower portion of the sun
                int stripeCount = 5;
                for (int s = 0; s < stripeCount; s++)
                {
                    float frac = 0.22f + 0.16f * (float)s;
                    float stripeY = horizonY - sunRadius * (1.0f - frac);
                    float stripeH = (1.0f + 0.45f * (float)s) * (bounds.height / (float)SCREEN_HEIGHT);
                    if (stripeH < 1.0f) stripeH = 1.0f;
                    DrawRectangleRec(
                        (Rectangle){ centerX - sunRadius, stripeY, sunRadius * 2.0f, stripeH },
                        (Color){ 11, 12, 15, 255 }
                    );
                }
            }

            // Dark floor base below the horizon
            if (floorH > 0)
            {
                DrawRectangleGradientV(bx, hy, bw, floorH, (Color){ 12, 13, 16, 255 }, (Color){ 5, 5, 7, 255 });
            }

            // Soft monochrome horizon glow band
            int glowH = (int)(bounds.height * 0.07f);
            if (glowH < 4) glowH = 4;
            DrawRectangleGradientV(bx, hy - glowH, bw, glowH, Fade((Color){ 180, 185, 195, 255 }, 0.0f), Fade((Color){ 180, 185, 195, 255 }, 0.12f));
            DrawRectangleGradientV(bx, hy, bw, glowH, Fade((Color){ 180, 185, 195, 255 }, 0.11f), Fade((Color){ 180, 185, 195, 255 }, 0.0f));

            // Perspective horizontal grid lines receding toward the horizon
            const int hLines = 8;
            for (int i = 1; i <= hLines; i++)
            {
                float t = (float)i / (float)hLines;
                float y = horizonY + (t * t) * (bounds.y + bounds.height - horizonY);
                unsigned char lum = (unsigned char)(24.0f + t * 24.0f);
                DrawLine(bx, (int)y, bx + bw, (int)y, (Color){ lum, lum, (unsigned char)(lum + 4), 255 });
            }

            // Perspective radial rails fanning from the horizon vanishing point
            const int vCount = 12;
            float spread = bounds.width * 1.45f;
            for (int i = -vCount; i <= vCount; i++)
            {
                float bottomX = centerX + ((float)i / (float)vCount) * spread;
                DrawLineEx(
                    (Vector2){ centerX, horizonY },
                    (Vector2){ bottomX, bounds.y + bounds.height },
                    1.0f,
                    (Color){ 32, 34, 39, 255 }
                );
            }

            // Crisp muted horizon line
            DrawLine(bx, hy, bx + bw, hy, (Color){ 76, 78, 86, 255 });
            break;
        }

        case BACKGROUND_STYLE_FOOTBALL_PITCH:
        {
            // Mowed alternating night-match stadium turf stripes
            const int stripeCount = 12;
            float stripeW = bounds.width / (float)stripeCount;
            Color turfDark = (Color){ 14, 34, 18, 255 };
            Color turfLight = (Color){ 18, 42, 22, 255 };

            for (int i = 0; i < stripeCount; i++)
            {
                float sx = bounds.x + (float)i * stripeW;
                DrawRectangleRec(
                    (Rectangle){ sx, bounds.y, stripeW + 0.5f, bounds.height },
                    (i % 2 == 0) ? turfDark : turfLight
                );
            }

            // Subtle stadium dark vignette around edges for high gameplay contrast
            int vigV = (int)(bounds.height * 0.14f);
            int vigH = (int)(bounds.width * 0.08f);
            if (vigV > 0)
            {
                DrawRectangleGradientV(bx, by, bw, vigV, Fade(BLACK, 0.36f), Fade(BLACK, 0.0f));
                DrawRectangleGradientV(bx, by + bh - vigV, bw, vigV, Fade(BLACK, 0.0f), Fade(BLACK, 0.36f));
            }
            if (vigH > 0)
            {
                DrawRectangleGradientH(bx, by, vigH, bh, Fade(BLACK, 0.32f), Fade(BLACK, 0.0f));
                DrawRectangleGradientH(bx + bw - vigH, by, vigH, bh, Fade(BLACK, 0.0f), Fade(BLACK, 0.32f));
            }

            // Proportional pitch geometry: tight symmetric vertical margin clears the top HUD
            float marginX = bounds.width * 0.025f;
            float marginY = bounds.height * (6.0f / (float)SCREEN_HEIGHT);
            if (marginY < 2.0f) marginY = 2.0f;
            float pitchX = bounds.x + marginX;
            float pitchY = bounds.y + marginY;
            float pitchW = bounds.width - marginX * 2.0f;
            float pitchH = bounds.height - marginY * 2.0f;
            float pitchRight = pitchX + pitchW;
            float pitchBottom = pitchY + pitchH;
            float centerX = bounds.x + bounds.width * 0.5f;
            float centerY = bounds.y + bounds.height * 0.5f;

            float lineThick = (bounds.width < 320.0f) ? 1.0f : 1.5f;
            Color chalk = Fade(WHITE, 0.32f);

            // Outer pitch perimeter & vertical halfway line
            DrawRectangleLinesEx((Rectangle){ pitchX, pitchY, pitchW, pitchH }, lineThick, chalk);
            DrawLineEx((Vector2){ centerX, pitchY }, (Vector2){ centerX, pitchBottom }, lineThick, chalk);

            // Center circle (aligns with the court's 42px center circle at 800x450) & center spot
            float centerCircleR = bounds.height * (42.0f / (float)SCREEN_HEIGHT);
            DrawCircleLinesEx((Vector2){ centerX, centerY }, centerCircleR, lineThick, chalk);
            DrawCircleV((Vector2){ centerX, centerY }, (bounds.width < 320.0f) ? 1.2f : 2.5f, chalk);

            // 18-yard penalty boxes & 6-yard goal areas (left and right)
            float penBoxW = pitchW * 0.165f;
            float penBoxH = pitchH * 0.56f;
            float sixBoxW = pitchW * 0.062f;
            float sixBoxH = pitchH * 0.27f;

            DrawRectangleLinesEx(
                (Rectangle){ pitchX, centerY - penBoxH * 0.5f, penBoxW, penBoxH },
                lineThick,
                chalk
            );
            DrawRectangleLinesEx(
                (Rectangle){ pitchRight - penBoxW, centerY - penBoxH * 0.5f, penBoxW, penBoxH },
                lineThick,
                chalk
            );

            DrawRectangleLinesEx(
                (Rectangle){ pitchX, centerY - sixBoxH * 0.5f, sixBoxW, sixBoxH },
                lineThick,
                chalk
            );
            DrawRectangleLinesEx(
                (Rectangle){ pitchRight - sixBoxW, centerY - sixBoxH * 0.5f, sixBoxW, sixBoxH },
                lineThick,
                chalk
            );

            // Penalty spots & flush penalty arcs ("D") outside each 18-yard box
            float penSpotOffset = pitchW * 0.115f;
            float spotR = (bounds.width < 320.0f) ? 1.1f : 2.2f;
            Vector2 leftSpot = { pitchX + penSpotOffset, centerY };
            Vector2 rightSpot = { pitchRight - penSpotOffset, centerY };
            DrawCircleV(leftSpot, spotR, chalk);
            DrawCircleV(rightSpot, spotR, chalk);

            float penArcR = bounds.height * 0.125f;
            float distToFront = penBoxW - penSpotOffset;
            if (penArcR > distToFront + 1.0f && penArcR > lineThick)
            {
                float halfDeg = acosf(distToFront / penArcR) * (180.0f / PI);
                DrawRing(leftSpot, penArcR - lineThick, penArcR, -halfDeg, halfDeg, 18, chalk);
                DrawRing(rightSpot, penArcR - lineThick, penArcR, 180.0f - halfDeg, 180.0f + halfDeg, 18, chalk);
            }

            // Quarter-circle corner arcs & subtle corner flag markers at all 4 corners
            float cornerR = bounds.height * (9.0f / (float)SCREEN_HEIGHT);
            if (cornerR > lineThick + 0.5f)
            {
                DrawRing((Vector2){ pitchX, pitchY }, cornerR - lineThick, cornerR, 0.0f, 90.0f, 10, chalk);
                DrawRing((Vector2){ pitchRight, pitchY }, cornerR - lineThick, cornerR, 90.0f, 180.0f, 10, chalk);
                DrawRing((Vector2){ pitchRight, pitchBottom }, cornerR - lineThick, cornerR, 180.0f, 270.0f, 10, chalk);
                DrawRing((Vector2){ pitchX, pitchBottom }, cornerR - lineThick, cornerR, 270.0f, 360.0f, 10, chalk);
            }

            if (bounds.width >= 200.0f)
            {
                float flagDotR = (bounds.width < 320.0f) ? 1.4f : 2.0f;
                float flagLen = (bounds.width < 320.0f) ? 3.0f : 4.5f;
                Color flagColor = Fade(WHITE, 0.45f);

                // Top-left, top-right, bottom-left, bottom-right subtle corner flags
                DrawCircleV((Vector2){ pitchX, pitchY }, flagDotR, flagColor);
                DrawLineEx((Vector2){ pitchX, pitchY }, (Vector2){ pitchX - flagLen, pitchY - flagLen * 0.6f }, 1.0f, flagColor);

                DrawCircleV((Vector2){ pitchRight, pitchY }, flagDotR, flagColor);
                DrawLineEx((Vector2){ pitchRight, pitchY }, (Vector2){ pitchRight + flagLen, pitchY - flagLen * 0.6f }, 1.0f, flagColor);

                DrawCircleV((Vector2){ pitchX, pitchBottom }, flagDotR, flagColor);
                DrawLineEx((Vector2){ pitchX, pitchBottom }, (Vector2){ pitchX - flagLen, pitchBottom + flagLen * 0.6f }, 1.0f, flagColor);

                DrawCircleV((Vector2){ pitchRight, pitchBottom }, flagDotR, flagColor);
                DrawLineEx((Vector2){ pitchRight, pitchBottom }, (Vector2){ pitchRight + flagLen, pitchBottom + flagLen * 0.6f }, 1.0f, flagColor);
            }

            // Recessed goal frames, subtle cross-hatched nets, and bright white goal posts
            float goalH = pitchH * 0.20f;
            float goalY = centerY - goalH * 0.5f;
            float goalDepth = marginX * 0.78f;
            if (goalDepth < 3.0f) goalDepth = 3.0f;

            Rectangle leftGoal = { pitchX - goalDepth, goalY, goalDepth, goalH };
            Rectangle rightGoal = { pitchRight, goalY, goalDepth, goalH };

            Color netFill = Fade(BLACK, 0.34f);
            Color netMesh = Fade(WHITE, 0.14f);
            Color goalFrame = Fade(WHITE, 0.52f);
            Color postDot = Fade(WHITE, 0.80f);

            DrawRectangleRec(leftGoal, netFill);
            DrawRectangleRec(rightGoal, netFill);

            // Subtle cross-hatched net lines inside both goals
            float netStep = (bounds.width < 320.0f) ? 4.0f : 7.0f;
            for (float ny = goalY + netStep; ny < goalY + goalH - 1.0f; ny += netStep)
            {
                DrawLine((int)leftGoal.x, (int)ny, (int)(leftGoal.x + leftGoal.width), (int)ny, netMesh);
                DrawLine((int)rightGoal.x, (int)ny, (int)(rightGoal.x + rightGoal.width), (int)ny, netMesh);
            }
            for (float nx = netStep; nx < goalDepth - 1.0f; nx += netStep)
            {
                DrawLine((int)(leftGoal.x + nx), (int)goalY, (int)(leftGoal.x + nx), (int)(goalY + goalH), netMesh);
                DrawLine((int)(rightGoal.x + nx), (int)goalY, (int)(rightGoal.x + nx), (int)(goalY + goalH), netMesh);
            }

            // Crisp goal frames & bright goal post markers on the goal lines
            DrawRectangleLinesEx(leftGoal, lineThick, goalFrame);
            DrawRectangleLinesEx(rightGoal, lineThick, goalFrame);

            float postR = (bounds.width < 320.0f) ? 1.5f : 2.8f;
            DrawCircleV((Vector2){ pitchX, goalY }, postR, postDot);
            DrawCircleV((Vector2){ pitchX, goalY + goalH }, postR, postDot);
            DrawCircleV((Vector2){ pitchRight, goalY }, postR, postDot);
            DrawCircleV((Vector2){ pitchRight, goalY + goalH }, postR, postDot);
            break;
        }

        case BACKGROUND_STYLE_CLASSIC:
        default:
            DrawRectangleRec(bounds, visuals->backgroundColor);
            break;
    }

    EndScissorMode();
}

// =========================
// PADDLE STYLES
// =========================

const char *GetPaddleStyleName(PaddleStyle style)
{
    switch (style)
    {
        case PADDLE_STYLE_NEON:          return "NEON";
        case PADDLE_STYLE_METALLIC:      return "METALLIC";
        case PADDLE_STYLE_ENERGY_SHIELD: return "ENERGY SHIELD";
        case PADDLE_STYLE_CLASSIC:
        default:                         return "CLASSIC";
    }
}

const char *GetPaddleStyleShortName(PaddleStyle style)
{
    switch (style)
    {
        case PADDLE_STYLE_NEON:          return "NEON";
        case PADDLE_STYLE_METALLIC:      return "METALLIC";
        case PADDLE_STYLE_ENERGY_SHIELD: return "SHIELD";
        case PADDLE_STYLE_CLASSIC:
        default:                         return "CLASSIC";
    }
}

static const char *GetPaddleStyleDescription(PaddleStyle style)
{
    switch (style)
    {
        case PADDLE_STYLE_NEON:          return "Electric cyan glow with bright core";
        case PADDLE_STYLE_METALLIC:      return "Polished mirror-chrome steel finish";
        case PADDLE_STYLE_ENERGY_SHIELD: return "Layered white energy-field barrier";
        case PADDLE_STYLE_CLASSIC:
        default:                         return "Original solid arcade paddle";
    }
}

void DrawPaddle(Rectangle paddle, PaddleStyle style, Color color)
{
    switch (style)
    {
        case PADDLE_STYLE_NEON:
        {
            // Electric cyan / turquoise glow matching the Neon ball identity
            Color neonTurquoise = (Color){ 0, 210, 225, 255 };
            Color neonCyan = (Color){ 40, 248, 255, 255 };
            Color neonCore = (Color){ 215, 255, 255, 255 };

            Rectangle outerGlow = { paddle.x - 7.0f, paddle.y - 7.0f, paddle.width + 14.0f, paddle.height + 14.0f };
            Rectangle midGlow = { paddle.x - 4.5f, paddle.y - 4.5f, paddle.width + 9.0f, paddle.height + 9.0f };
            Rectangle innerGlow = { paddle.x - 2.0f, paddle.y - 2.0f, paddle.width + 4.0f, paddle.height + 4.0f };

            DrawRectangleRounded(outerGlow, 0.45f, 6, Fade(neonTurquoise, 0.08f));
            DrawRectangleRounded(midGlow, 0.40f, 6, Fade(neonTurquoise, 0.17f));
            DrawRectangleRounded(innerGlow, 0.35f, 6, Fade(neonCyan, 0.32f));

            DrawRectangleRounded(paddle, 0.25f, 4, neonCyan);

            float insetX = paddle.width * 0.28f;
            float insetY = 4.0f;
            Rectangle core = {
                paddle.x + insetX,
                paddle.y + insetY,
                paddle.width - insetX * 2.0f,
                paddle.height - insetY * 2.0f
            };
            DrawRectangleRounded(core, 0.45f, 4, neonCore);
            DrawRectangleRoundedLinesEx(paddle, 0.25f, 4, 1.25f, Fade(neonCore, 0.90f));
            break;
        }

        case PADDLE_STYLE_METALLIC:
        {
            // High-contrast mirror-chrome stainless steel (pure monochrome silver/charcoal)
            // Vertical reflection bands alternating near-black charcoal with blazing silver-white
            static const float bandEdges[9] = { 0.00f, 0.10f, 0.20f, 0.34f, 0.50f, 0.60f, 0.76f, 0.88f, 1.00f };
            static const unsigned char bandLum[8] = { 34, 224, 18, 255, 194, 26, 236, 42 };

            for (int i = 0; i < 8; i++)
            {
                float x0 = paddle.x + paddle.width * bandEdges[i];
                float x1 = paddle.x + paddle.width * bandEdges[i + 1];
                unsigned char v = bandLum[i];
                DrawRectangleRec(
                    (Rectangle){ x0, paddle.y, (x1 - x0) + 0.5f, paddle.height },
                    (Color){ v, v, v, 255 }
                );
            }

            // Vertical studio-light reflections and dark horizon break along paddle height
            int px = (int)paddle.x;
            int py = (int)paddle.y;
            int pw = (int)paddle.width;
            int ph = (int)paddle.height;

            // Upper studio sheen
            DrawRectangleGradientV(
                px,
                py + 2,
                pw,
                (int)(paddle.height * 0.30f),
                Fade(WHITE, 0.28f),
                Fade(WHITE, 0.0f)
            );

            // Sharp dark horizon reflection band directly above a bright specular flash
            int horizonY = py + (int)(paddle.height * 0.55f);
            int horizonH = (int)(paddle.height * 0.10f);
            if (horizonH < 4) horizonH = 4;

            DrawRectangle(px + 1, horizonY, pw - 2, horizonH, Fade(BLACK, 0.58f));
            DrawRectangle(px + 1, horizonY + horizonH, pw - 2, 3, Fade(WHITE, 0.78f));

            // Lower metallic depth falloff
            int lowerY = horizonY + horizonH + 3;
            int lowerH = (py + ph - 2) - lowerY;
            if (lowerH > 0)
            {
                DrawRectangleGradientV(px, lowerY, pw, lowerH, Fade(WHITE, 0.18f), Fade(BLACK, 0.42f));
            }

            // Razor-sharp vertical studio specular highlight strip
            float specX = paddle.x + paddle.width * 0.37f;
            float specW = paddle.width * 0.12f;
            if (specW < 2.0f) specW = 2.0f;
            DrawRectangleRec(
                (Rectangle){ specX, paddle.y + 3.0f, specW, paddle.height - 6.0f },
                Fade(WHITE, 0.85f)
            );

            // Machined bright top bevel, dark underside crease, and bottom depth bevel
            DrawRectangle(px, py, pw, 2, (Color){ 245, 245, 245, 255 });
            DrawRectangle(px + 1, py + 2, pw - 2, 1, (Color){ 42, 42, 42, 255 });
            DrawRectangle(px, py + ph - 2, pw, 2, (Color){ 24, 24, 24, 255 });
            DrawRectangle(px + 1, py + ph - 3, pw - 2, 1, (Color){ 165, 165, 165, 255 });

            // Bright left catch-edge and subtle dark right-edge shading for 3D depth
            DrawRectangle(px, py, 1, ph, (Color){ 235, 235, 235, 255 });
            DrawRectangle(px + pw - 1, py, 1, ph, (Color){ 58, 58, 58, 255 });
            DrawRectangleLinesEx(paddle, 1.0f, Fade((Color){ 210, 210, 210, 255 }, 0.65f));
            break;
        }

        case PADDLE_STYLE_ENERGY_SHIELD:
        {
            // Layered pure-white concentric energy barrier distinct from Neon
            Rectangle outerShield = { paddle.x - 5.0f, paddle.y - 4.0f, paddle.width + 10.0f, paddle.height + 8.0f };
            Rectangle innerShield = { paddle.x - 2.5f, paddle.y - 2.0f, paddle.width + 5.0f, paddle.height + 4.0f };

            DrawRectangleRounded(outerShield, 0.45f, 6, Fade(color, 0.06f));
            DrawRectangleRoundedLinesEx(outerShield, 0.45f, 6, 1.0f, Fade(color, 0.28f));

            DrawRectangleRounded(innerShield, 0.35f, 6, Fade(color, 0.14f));
            DrawRectangleRoundedLinesEx(innerShield, 0.35f, 6, 1.25f, Fade(color, 0.60f));

            // Core barrier body with bright emitter frame and central energy conduit
            DrawRectangleRec(paddle, Fade(color, 0.82f));
            DrawRectangleLinesEx(paddle, 1.5f, color);

            float conduitW = paddle.width * 0.26f;
            if (conduitW < 3.0f) conduitW = 3.0f;
            DrawRectangleRec(
                (Rectangle){
                    paddle.x + (paddle.width - conduitW) / 2.0f,
                    paddle.y + 4.0f,
                    conduitW,
                    paddle.height - 8.0f
                },
                color
            );

            // Subtle field segmentation ribs and bright top/bottom emitter caps
            for (int seg = 1; seg <= 3; seg++)
            {
                float ribY = paddle.y + paddle.height * (0.25f * seg);
                DrawRectangleRec(
                    (Rectangle){ paddle.x + 2.0f, ribY - 1.0f, paddle.width - 4.0f, 2.0f },
                    Fade(BLACK, 0.28f)
                );
            }

            DrawRectangleRec((Rectangle){ paddle.x - 1.0f, paddle.y, paddle.width + 2.0f, 3.0f }, color);
            DrawRectangleRec((Rectangle){ paddle.x - 1.0f, paddle.y + paddle.height - 3.0f, paddle.width + 2.0f, 3.0f }, color);
            break;
        }

        case PADDLE_STYLE_CLASSIC:
        default:
            DrawRectangleRec(paddle, color);
            break;
    }
}

// =========================
// BALL STYLES
// =========================

const char *GetBallStyleName(BallStyle style)
{
    switch (style)
    {
        case BALL_STYLE_NEON:   return "NEON";
        case BALL_STYLE_PIXEL:  return "PIXEL";
        case BALL_STYLE_CHROME: return "CHROME";
        case BALL_STYLE_CLASSIC:
        default:                return "CLASSIC";
    }
}

static const char *GetBallStyleDescription(BallStyle style)
{
    switch (style)
    {
        case BALL_STYLE_NEON:   return "Electric cyan glow with bright core";
        case BALL_STYLE_PIXEL:  return "Retro crisp block-grid ball";
        case BALL_STYLE_CHROME: return "Shaded metallic reflective sphere";
        case BALL_STYLE_CLASSIC:
        default:                return "Original solid arcade ball";
    }
}

Color GetBallTrailColor(const VisualConfig *visuals)
{
    if (visuals->ballStyle == BALL_STYLE_NEON)
    {
        return (Color){ 20, 232, 245, 255 };
    }

    return visuals->ballColor;
}

void DrawBall(Vector2 position, float radius, BallStyle style, Color color)
{
    switch (style)
    {
        case BALL_STYLE_NEON:
        {
            // Vivid electric cyan / turquoise multi-layer neon glow with crisp core
            Color neonTurquoise = (Color){ 0, 210, 225, 255 };
            Color neonCyan = (Color){ 40, 248, 255, 255 };
            Color neonCore = (Color){ 215, 255, 255, 255 };

            DrawCircleV(position, radius * 2.45f, Fade(neonTurquoise, 0.08f));
            DrawCircleV(position, radius * 1.95f, Fade(neonTurquoise, 0.16f));
            DrawCircleV(position, radius * 1.50f, Fade(neonCyan, 0.28f));
            DrawCircleV(position, radius * 1.18f, Fade(neonCyan, 0.48f));
            DrawCircleV(position, radius * 0.98f, neonCyan);
            DrawCircleV(position, radius * 0.62f, neonCore);
            DrawCircleLinesEx(position, radius * 1.02f, 1.25f, Fade(neonCore, 0.85f));
            break;
        }

        case BALL_STYLE_PIXEL:
        {
            // Classic 5x5 stepped pixel-art silhouette matching overall ball size
            float cell = (radius * 2.0f) / 5.0f;
            float left = (float)(int)(position.x - radius);
            float top = (float)(int)(position.y - radius);

            // Stepped pixel circle body
            DrawRectangleV((Vector2){ left + cell, top }, (Vector2){ cell * 3.0f, cell * 5.0f }, color);
            DrawRectangleV((Vector2){ left, top + cell }, (Vector2){ cell * 5.0f, cell * 3.0f }, color);

            // Subtle monochrome bottom-right shading blocks for pixel definition
            Color shade = (Color){ 175, 175, 175, 255 };
            DrawRectangleV((Vector2){ left + cell * 3.0f, top + cell * 3.0f }, (Vector2){ cell, cell }, shade);
            DrawRectangleV((Vector2){ left + cell * 2.0f, top + cell * 4.0f }, (Vector2){ cell * 2.0f, cell }, shade);
            DrawRectangleV((Vector2){ left + cell * 4.0f, top + cell * 2.0f }, (Vector2){ cell, cell * 2.0f }, shade);
            break;
        }

        case BALL_STYLE_CHROME:
            // Layered monochrome shading and specular highlight for a metallic surface
            DrawCircleV(position, radius, (Color){ 115, 115, 115, 255 });
            DrawCircleV(
                (Vector2){ position.x + radius * 0.08f, position.y + radius * 0.08f },
                radius * 0.88f,
                (Color){ 64, 64, 64, 255 }
            );
            DrawCircleV(
                (Vector2){ position.x - radius * 0.10f, position.y - radius * 0.10f },
                radius * 0.78f,
                (Color){ 178, 178, 178, 255 }
            );
            DrawCircleV(
                (Vector2){ position.x - radius * 0.22f, position.y - radius * 0.22f },
                radius * 0.50f,
                (Color){ 232, 232, 232, 255 }
            );
            DrawCircleV(
                (Vector2){ position.x - radius * 0.30f, position.y - radius * 0.30f },
                radius * 0.24f,
                color
            );
            DrawCircleLinesEx(position, radius, 1.0f, (Color){ 210, 210, 210, 255 });
            break;

        case BALL_STYLE_CLASSIC:
        default:
            DrawCircleV(position, radius, color);
            break;
    }
}

// =========================
// CUSTOMIZE PANELS
// =========================

static void DrawBallCustomizationPanel(const Game *game)
{
    const VisualConfig *visuals = &game->visuals;
    const float centerX = SCREEN_WIDTH / 2.0f;

    BallStyle highlightedStyle = (BallStyle)game->customize.highlightedBallStyle;
    BallStyle appliedStyle = visuals->ballStyle;
    bool isHighlightingApplied = (highlightedStyle == appliedStyle);

    DrawTextCentered(visuals->fontBold, "BALL STYLE", centerX, 124.0f, 13.0f, 2.0f, visuals->mutedTextColor);

    // Left column: selectable ball styles list
    const float listX = 70.0f;
    const float listW = 320.0f;
    const float rowH = 38.0f;
    const float rowGap = 8.0f;
    const float listStartY = 148.0f;
    const float rowStride = rowH + rowGap;

    for (int i = 0; i < BALL_STYLE_COUNT; i++)
    {
        Rectangle rowRect = { listX, listStartY + i * rowStride, listW, rowH };
        DrawRectangleRoundedLinesEx(rowRect, 0.16f, 6, 1.0f, (Color){ 34, 34, 34, 255 });
    }

    // Smoothly sliding highlight matching the Main Menu and Category list
    float highlightY = listStartY + game->ui.ballStyleSelectionPos * rowStride;
    Rectangle highlightRect = { listX, highlightY, listW, rowH };
    DrawRectangleRounded(highlightRect, 0.16f, 6, Fade(visuals->primaryTextColor, 0.08f));
    DrawRectangleRoundedLinesEx(highlightRect, 0.16f, 6, 1.25f, Fade(visuals->primaryTextColor, 0.45f));
    DrawRectangle((int)listX, (int)(highlightY + 6.0f), 3, (int)(rowH - 12.0f), visuals->primaryTextColor);

    for (int i = 0; i < BALL_STYLE_COUNT; i++)
    {
        float activeWeight = 1.0f - fabsf(game->ui.ballStyleSelectionPos - (float)i);
        if (activeWeight < 0.0f) activeWeight = 0.0f;
        if (activeWeight > 1.0f) activeWeight = 1.0f;

        float rowCenterY = listStartY + i * rowStride + rowH / 2.0f;
        Color nameColor = LerpColor(visuals->mutedTextColor, visuals->primaryTextColor, activeWeight);

        DrawTextLeftVCentered(
            visuals->fontBold,
            GetBallStyleName((BallStyle)i),
            listX + 20.0f,
            rowCenterY,
            17.0f,
            1.2f,
            nameColor
        );

        // Clearly distinguish the currently applied style from the highlighted preview
        if ((BallStyle)i == appliedStyle)
        {
            Rectangle badge = { listX + listW - 76.0f, rowCenterY - 9.0f, 62.0f, 18.0f };
            DrawRectangleRounded(badge, 0.25f, 4, visuals->primaryTextColor);
            DrawTextCentered(
                visuals->fontBold,
                "APPLIED",
                badge.x + badge.width / 2.0f,
                badge.y + badge.height / 2.0f,
                10.0f,
                0.6f,
                visuals->backgroundColor
            );
        }
    }

    // Right column: live ball preview card (reuses DrawBall directly)
    const float cardX = 414.0f;
    const float cardY = listStartY;
    const float cardW = 316.0f;
    const float cardH = BALL_STYLE_COUNT * rowH + (BALL_STYLE_COUNT - 1) * rowGap;
    Rectangle previewCard = { cardX, cardY, cardW, cardH };

    DrawRectangleRounded(previewCard, 0.08f, 8, visuals->surfaceColor);
    DrawRectangleRoundedLinesEx(previewCard, 0.08f, 8, 1.25f, visuals->subtleBorderColor);

    // Subtle court crosshair backdrop inside the preview area
    float previewMidX = cardX + cardW / 2.0f;
    float previewBallY = cardY + 80.0f;
    DrawLine((int)(cardX + 20.0f), (int)previewBallY, (int)(cardX + cardW - 20.0f), (int)previewBallY, (Color){ 22, 22, 22, 255 });
    DrawLine((int)previewMidX, (int)(cardY + 34.0f), (int)previewMidX, (int)(cardY + 124.0f), (Color){ 22, 22, 22, 255 });

    // Card header status tag
    DrawTextLeftVCentered(visuals->fontBold, "LIVE PREVIEW", cardX + 16.0f, cardY + 18.0f, 11.0f, 1.2f, visuals->mutedTextColor);

    if (game->customize.applyConfirmTimer > 0.0f)
    {
        float confirmAlpha = game->customize.applyConfirmTimer / 0.9f;
        if (confirmAlpha > 1.0f) confirmAlpha = 1.0f;
        DrawTextRightVCentered(
            visuals->fontBold,
            "STYLE APPLIED",
            cardX + cardW - 16.0f,
            cardY + 18.0f,
            11.0f,
            1.0f,
            Fade(visuals->primaryTextColor, 0.55f + 0.45f * confirmAlpha)
        );
    }
    else
    {
        DrawTextRightVCentered(
            visuals->fontBold,
            isHighlightingApplied ? "ACTIVE" : "PREVIEW",
            cardX + cardW - 16.0f,
            cardY + 18.0f,
            11.0f,
            1.0f,
            isHighlightingApplied ? visuals->secondaryTextColor : (Color){ 84, 84, 84, 255 }
        );
    }

    // Magnified preview (for clear detail inspection) + 1:1 gameplay-size sample
    Vector2 zoomedPos = { cardX + 128.0f, previewBallY };
    Vector2 actualPos = { cardX + 228.0f, previewBallY };

    DrawBall(zoomedPos, 22.0f, highlightedStyle, visuals->ballColor);
    DrawBall(actualPos, game->match.ballRadius, highlightedStyle, visuals->ballColor);

    DrawTextCentered(visuals->fontRegular, "DETAIL", zoomedPos.x, previewBallY + 36.0f, 10.0f, 1.0f, (Color){ 78, 78, 78, 255 });
    DrawTextCentered(visuals->fontRegular, "IN-GAME", actualPos.x, previewBallY + 36.0f, 10.0f, 1.0f, (Color){ 78, 78, 78, 255 });

    // Highlighted style title and description
    DrawRectangle((int)(cardX + 18.0f), (int)(cardY + 132.0f), (int)(cardW - 36.0f), 1, (Color){ 32, 32, 32, 255 });
    DrawTextCentered(
        visuals->fontRegular,
        GetBallStyleDescription(highlightedStyle),
        previewMidX,
        cardY + 154.0f,
        12.0f,
        0.5f,
        visuals->secondaryTextColor
    );

    // Bottom prompt & controls footer
    float promptAlpha = 0.68f + 0.32f * (0.5f + 0.5f * sinf(game->ui.promptTimer * 2.8f));
    const char *promptText = isHighlightingApplied
        ? "STYLE APPLIED  -  PRESS ESC TO GO BACK"
        : "PRESS ENTER TO APPLY STYLE";

    DrawTextCentered(
        visuals->fontBold,
        promptText,
        centerX,
        354.0f,
        15.0f,
        1.5f,
        Fade(isHighlightingApplied ? visuals->secondaryTextColor : visuals->primaryTextColor, promptAlpha)
    );

    DrawRectangle(140, 388, SCREEN_WIDTH - 280, 1, (Color){ 30, 30, 30, 255 });
    DrawTextCentered(
        visuals->fontRegular,
        "[W / S] OR [UP / DOWN] PREVIEW   |   [ENTER] APPLY   |   [ESC] BACK",
        centerX,
        412.0f,
        12.0f,
        0.8f,
        visuals->mutedTextColor
    );
}

static void DrawPaddleTargetMenu(const Game *game)
{
    const VisualConfig *visuals = &game->visuals;
    const float centerX = SCREEN_WIDTH / 2.0f;

    DrawTextCentered(visuals->fontBold, "SELECT PADDLE", centerX, 124.0f, 13.0f, 2.0f, visuals->mutedTextColor);

    const char *targetTitles[PADDLE_TARGET_COUNT] = { "PLAYER PADDLE", "OPPONENT PADDLE" };
    const char *targetMeta[PADDLE_TARGET_COUNT] = {
        GetPaddleStyleName(visuals->playerPaddleStyle),
        GetPaddleStyleName(visuals->opponentPaddleStyle)
    };

    DrawSelectableMenuList(
        visuals,
        targetTitles,
        targetMeta,
        PADDLE_TARGET_COUNT,
        144.0f,
        46.0f,
        10.0f,
        game->ui.paddleTargetSelectionPos
    );

    // Compact live side-by-side preview of both currently applied paddles
    const float stripW = 410.0f;
    const float stripH = 68.0f;
    Rectangle strip = { centerX - stripW / 2.0f, 260.0f, stripW, stripH };
    DrawRectangleRounded(strip, 0.10f, 6, visuals->surfaceColor);
    DrawRectangleRoundedLinesEx(strip, 0.10f, 6, 1.0f, visuals->subtleBorderColor);

    DrawLine((int)centerX, (int)(strip.y + 10.0f), (int)centerX, (int)(strip.y + strip.height - 10.0f), (Color){ 32, 32, 32, 255 });

    Rectangle playerSample = { strip.x + 28.0f, strip.y + 11.0f, 12.0f, 46.0f };
    Rectangle opponentSample = { strip.x + strip.width - 40.0f, strip.y + 11.0f, 12.0f, 46.0f };
    DrawPaddle(playerSample, visuals->playerPaddleStyle, visuals->playerPaddleColor);
    DrawPaddle(opponentSample, visuals->opponentPaddleStyle, visuals->opponentPaddleColor);

    DrawTextLeftVCentered(visuals->fontBold, "YOU", strip.x + 56.0f, strip.y + 24.0f, 11.0f, 1.2f, visuals->mutedTextColor);
    DrawTextLeftVCentered(visuals->fontRegular, GetPaddleStyleName(visuals->playerPaddleStyle), strip.x + 56.0f, strip.y + 44.0f, 12.0f, 0.8f, visuals->secondaryTextColor);

    DrawTextRightVCentered(visuals->fontBold, "CPU", strip.x + strip.width - 56.0f, strip.y + 24.0f, 11.0f, 1.2f, visuals->mutedTextColor);
    DrawTextRightVCentered(visuals->fontRegular, GetPaddleStyleName(visuals->opponentPaddleStyle), strip.x + strip.width - 56.0f, strip.y + 44.0f, 12.0f, 0.8f, visuals->secondaryTextColor);

    float promptAlpha = 0.68f + 0.32f * (0.5f + 0.5f * sinf(game->ui.promptTimer * 2.8f));
    DrawTextCentered(
        visuals->fontBold,
        "PRESS ENTER TO CUSTOMIZE PADDLE",
        centerX,
        354.0f,
        15.0f,
        1.5f,
        Fade(visuals->primaryTextColor, promptAlpha)
    );

    DrawRectangle(140, 388, SCREEN_WIDTH - 280, 1, (Color){ 30, 30, 30, 255 });
    DrawTextCentered(
        visuals->fontRegular,
        "[W / S] OR [UP / DOWN] SELECT   |   [ENTER] OPEN   |   [ESC] BACK",
        centerX,
        412.0f,
        12.0f,
        0.8f,
        visuals->mutedTextColor
    );
}

static void DrawPaddleCustomizationPanel(const Game *game)
{
    const VisualConfig *visuals = &game->visuals;
    const float centerX = SCREEN_WIDTH / 2.0f;

    bool editingPlayer = (game->customize.selectedPaddleTarget == PADDLE_TARGET_PLAYER);
    PaddleStyle highlightedStyle = (PaddleStyle)game->customize.highlightedPaddleStyle;
    PaddleStyle appliedStyle = GetTargetPaddleStyle(game, game->customize.selectedPaddleTarget);
    Color paddleColor = editingPlayer ? visuals->playerPaddleColor : visuals->opponentPaddleColor;
    bool isHighlightingApplied = (highlightedStyle == appliedStyle);

    DrawTextCentered(
        visuals->fontBold,
        editingPlayer ? "PLAYER PADDLE STYLE" : "OPPONENT PADDLE STYLE",
        centerX,
        124.0f,
        13.0f,
        2.0f,
        visuals->mutedTextColor
    );

    // Left column: selectable paddle styles list
    const float listX = 70.0f;
    const float listW = 320.0f;
    const float rowH = 38.0f;
    const float rowGap = 8.0f;
    const float listStartY = 148.0f;
    const float rowStride = rowH + rowGap;

    for (int i = 0; i < PADDLE_STYLE_COUNT; i++)
    {
        Rectangle rowRect = { listX, listStartY + i * rowStride, listW, rowH };
        DrawRectangleRoundedLinesEx(rowRect, 0.16f, 6, 1.0f, (Color){ 34, 34, 34, 255 });
    }

    float highlightY = listStartY + game->ui.paddleStyleSelectionPos * rowStride;
    Rectangle highlightRect = { listX, highlightY, listW, rowH };
    DrawRectangleRounded(highlightRect, 0.16f, 6, Fade(visuals->primaryTextColor, 0.08f));
    DrawRectangleRoundedLinesEx(highlightRect, 0.16f, 6, 1.25f, Fade(visuals->primaryTextColor, 0.45f));
    DrawRectangle((int)listX, (int)(highlightY + 6.0f), 3, (int)(rowH - 12.0f), visuals->primaryTextColor);

    for (int i = 0; i < PADDLE_STYLE_COUNT; i++)
    {
        float activeWeight = 1.0f - fabsf(game->ui.paddleStyleSelectionPos - (float)i);
        if (activeWeight < 0.0f) activeWeight = 0.0f;
        if (activeWeight > 1.0f) activeWeight = 1.0f;

        float rowCenterY = listStartY + i * rowStride + rowH / 2.0f;
        Color nameColor = LerpColor(visuals->mutedTextColor, visuals->primaryTextColor, activeWeight);

        DrawTextLeftVCentered(
            visuals->fontBold,
            GetPaddleStyleName((PaddleStyle)i),
            listX + 20.0f,
            rowCenterY,
            16.0f,
            1.0f,
            nameColor
        );

        if ((PaddleStyle)i == appliedStyle)
        {
            Rectangle badge = { listX + listW - 74.0f, rowCenterY - 9.0f, 60.0f, 18.0f };
            DrawRectangleRounded(badge, 0.25f, 4, visuals->primaryTextColor);
            DrawTextCentered(
                visuals->fontBold,
                "APPLIED",
                badge.x + badge.width / 2.0f,
                badge.y + badge.height / 2.0f,
                10.0f,
                0.5f,
                visuals->backgroundColor
            );
        }
    }

    // Right column: live paddle preview card (reuses DrawPaddle directly)
    const float cardX = 414.0f;
    const float cardY = listStartY;
    const float cardW = 316.0f;
    const float cardH = PADDLE_STYLE_COUNT * rowH + (PADDLE_STYLE_COUNT - 1) * rowGap;
    Rectangle previewCard = { cardX, cardY, cardW, cardH };

    DrawRectangleRounded(previewCard, 0.08f, 8, visuals->surfaceColor);
    DrawRectangleRoundedLinesEx(previewCard, 0.08f, 8, 1.25f, visuals->subtleBorderColor);

    float previewMidX = cardX + cardW / 2.0f;
    float previewMidY = cardY + 76.0f;
    DrawLine((int)(cardX + 20.0f), (int)previewMidY, (int)(cardX + cardW - 20.0f), (int)previewMidY, (Color){ 20, 20, 20, 255 });
    DrawLine((int)previewMidX, (int)(cardY + 30.0f), (int)previewMidX, (int)(cardY + 124.0f), (Color){ 20, 20, 20, 255 });

    // Card header status tag
    DrawTextLeftVCentered(visuals->fontBold, "LIVE PREVIEW", cardX + 16.0f, cardY + 18.0f, 11.0f, 1.2f, visuals->mutedTextColor);

    if (game->customize.applyConfirmTimer > 0.0f)
    {
        float confirmAlpha = game->customize.applyConfirmTimer / 0.9f;
        if (confirmAlpha > 1.0f) confirmAlpha = 1.0f;
        DrawTextRightVCentered(
            visuals->fontBold,
            "STYLE APPLIED",
            cardX + cardW - 16.0f,
            cardY + 18.0f,
            11.0f,
            1.0f,
            Fade(visuals->primaryTextColor, 0.55f + 0.45f * confirmAlpha)
        );
    }
    else
    {
        DrawTextRightVCentered(
            visuals->fontBold,
            isHighlightingApplied ? "ACTIVE" : "PREVIEW",
            cardX + cardW - 16.0f,
            cardY + 18.0f,
            11.0f,
            1.0f,
            isHighlightingApplied ? visuals->secondaryTextColor : (Color){ 84, 84, 84, 255 }
        );
    }

    // Actual 15x90 in-game size preview + enlarged detail preview, both via DrawPaddle()
    const float detailW = 24.0f;
    const float detailH = 92.0f;
    const float inGameW = game->match.player.width;
    const float inGameH = game->match.player.height;

    Rectangle detailPaddle = { cardX + 106.0f - detailW / 2.0f, cardY + 31.0f, detailW, detailH };
    Rectangle inGamePaddle = { cardX + 216.0f - inGameW / 2.0f, cardY + 32.0f, inGameW, inGameH };

    DrawPaddle(detailPaddle, highlightedStyle, paddleColor);
    DrawPaddle(inGamePaddle, highlightedStyle, paddleColor);

    DrawTextCentered(visuals->fontRegular, "DETAIL", detailPaddle.x + detailW / 2.0f, cardY + 131.0f, 10.0f, 1.0f, (Color){ 78, 78, 78, 255 });
    DrawTextCentered(visuals->fontRegular, "IN-GAME", inGamePaddle.x + inGameW / 2.0f, cardY + 131.0f, 10.0f, 1.0f, (Color){ 78, 78, 78, 255 });

    // Description footer inside card
    DrawRectangle((int)(cardX + 18.0f), (int)(cardY + 141.0f), (int)(cardW - 36.0f), 1, (Color){ 32, 32, 32, 255 });
    DrawTextCentered(
        visuals->fontRegular,
        GetPaddleStyleDescription(highlightedStyle),
        previewMidX,
        cardY + 158.0f,
        12.0f,
        0.5f,
        visuals->secondaryTextColor
    );

    float promptAlpha = 0.68f + 0.32f * (0.5f + 0.5f * sinf(game->ui.promptTimer * 2.8f));
    const char *promptText = isHighlightingApplied
        ? "STYLE APPLIED  -  PRESS ESC TO GO BACK"
        : "PRESS ENTER TO APPLY STYLE";

    DrawTextCentered(
        visuals->fontBold,
        promptText,
        centerX,
        354.0f,
        15.0f,
        1.5f,
        Fade(isHighlightingApplied ? visuals->secondaryTextColor : visuals->primaryTextColor, promptAlpha)
    );

    DrawRectangle(140, 388, SCREEN_WIDTH - 280, 1, (Color){ 30, 30, 30, 255 });
    DrawTextCentered(
        visuals->fontRegular,
        "[W / S] OR [UP / DOWN] PREVIEW   |   [ENTER] APPLY   |   [ESC] BACK",
        centerX,
        412.0f,
        12.0f,
        0.8f,
        visuals->mutedTextColor
    );
}

static void DrawBackgroundTargetMenu(const Game *game)
{
    const VisualConfig *visuals = &game->visuals;
    const float centerX = SCREEN_WIDTH / 2.0f;

    DrawTextCentered(visuals->fontBold, "SELECT BACKGROUND", centerX, 124.0f, 13.0f, 2.0f, visuals->mutedTextColor);

    const char *targetTitles[BACKGROUND_TARGET_COUNT] = { "MENU BACKGROUND", "GAMEPLAY BACKGROUND" };
    const char *targetMeta[BACKGROUND_TARGET_COUNT] = {
        GetBackgroundStyleName(visuals->menuBackgroundStyle),
        GetBackgroundStyleName(visuals->gameplayBackgroundStyle)
    };

    DrawSelectableMenuList(
        visuals,
        targetTitles,
        targetMeta,
        BACKGROUND_TARGET_COUNT,
        144.0f,
        46.0f,
        10.0f,
        game->ui.backgroundTargetSelectionPos
    );

    // Compact live side-by-side preview of both currently applied backgrounds
    const float stripW = 410.0f;
    const float stripH = 68.0f;
    Rectangle strip = { centerX - stripW / 2.0f, 260.0f, stripW, stripH };
    DrawRectangleRounded(strip, 0.10f, 6, visuals->surfaceColor);
    DrawRectangleRoundedLinesEx(strip, 0.10f, 6, 1.0f, visuals->subtleBorderColor);

    DrawLine((int)centerX, (int)(strip.y + 10.0f), (int)centerX, (int)(strip.y + strip.height - 10.0f), (Color){ 32, 32, 32, 255 });

    // Left mini-preview: Menu background
    Rectangle menuSample = { strip.x + 12.0f, strip.y + 11.0f, 78.0f, 46.0f };
    DrawBackgroundInBounds(menuSample, visuals->menuBackgroundStyle, visuals, game->ui.promptTimer);
    DrawRectangleLinesEx(menuSample, 1.0f, visuals->subtleBorderColor);
    DrawTextLeftVCentered(visuals->fontBold, "MENU", strip.x + 100.0f, strip.y + 24.0f, 11.0f, 1.2f, visuals->mutedTextColor);
    DrawTextLeftVCentered(visuals->fontRegular, GetBackgroundStyleName(visuals->menuBackgroundStyle), strip.x + 100.0f, strip.y + 44.0f, 11.0f, 0.6f, visuals->secondaryTextColor);

    // Right mini-preview: Gameplay background
    Rectangle playSample = { strip.x + strip.width - 90.0f, strip.y + 11.0f, 78.0f, 46.0f };
    DrawBackgroundInBounds(playSample, visuals->gameplayBackgroundStyle, visuals, game->ui.promptTimer);
    DrawRectangleLinesEx(playSample, 1.0f, visuals->subtleBorderColor);
    DrawTextRightVCentered(visuals->fontBold, "GAMEPLAY", strip.x + strip.width - 100.0f, strip.y + 24.0f, 11.0f, 1.2f, visuals->mutedTextColor);
    DrawTextRightVCentered(visuals->fontRegular, GetBackgroundStyleName(visuals->gameplayBackgroundStyle), strip.x + strip.width - 100.0f, strip.y + 44.0f, 11.0f, 0.6f, visuals->secondaryTextColor);

    float promptAlpha = 0.68f + 0.32f * (0.5f + 0.5f * sinf(game->ui.promptTimer * 2.8f));
    DrawTextCentered(
        visuals->fontBold,
        "PRESS ENTER TO CUSTOMIZE BACKGROUND",
        centerX,
        354.0f,
        15.0f,
        1.5f,
        Fade(visuals->primaryTextColor, promptAlpha)
    );

    DrawRectangle(140, 388, SCREEN_WIDTH - 280, 1, (Color){ 30, 30, 30, 255 });
    DrawTextCentered(
        visuals->fontRegular,
        "[W / S] OR [UP / DOWN] SELECT   |   [ENTER] OPEN   |   [ESC] BACK",
        centerX,
        412.0f,
        12.0f,
        0.8f,
        visuals->mutedTextColor
    );
}

static void DrawBackgroundCustomizationPanel(const Game *game)
{
    const VisualConfig *visuals = &game->visuals;
    const float centerX = SCREEN_WIDTH / 2.0f;

    bool editingMenu = (game->customize.selectedBackgroundTarget == BACKGROUND_TARGET_MENU);
    BackgroundStyle highlightedStyle = (BackgroundStyle)game->customize.highlightedBackgroundStyle;
    BackgroundStyle appliedStyle = GetTargetBackgroundStyle(game, game->customize.selectedBackgroundTarget);
    bool isHighlightingApplied = (highlightedStyle == appliedStyle);

    DrawTextCentered(
        visuals->fontBold,
        editingMenu ? "MENU BACKGROUND STYLE" : "GAMEPLAY BACKGROUND STYLE",
        centerX,
        124.0f,
        13.0f,
        2.0f,
        visuals->mutedTextColor
    );

    // Left column: selectable background styles list (5 rows fitted cleanly above prompt)
    const float listX = 70.0f;
    const float listW = 320.0f;
    const float rowH = 31.0f;
    const float rowGap = 6.0f;
    const float listStartY = 148.0f;
    const float rowStride = rowH + rowGap;

    for (int i = 0; i < BACKGROUND_STYLE_COUNT; i++)
    {
        Rectangle rowRect = { listX, listStartY + i * rowStride, listW, rowH };
        DrawRectangleRoundedLinesEx(rowRect, 0.16f, 6, 1.0f, (Color){ 34, 34, 34, 255 });
    }

    float highlightY = listStartY + game->ui.backgroundStyleSelectionPos * rowStride;
    Rectangle highlightRect = { listX, highlightY, listW, rowH };
    DrawRectangleRounded(highlightRect, 0.16f, 6, Fade(visuals->primaryTextColor, 0.08f));
    DrawRectangleRoundedLinesEx(highlightRect, 0.16f, 6, 1.25f, Fade(visuals->primaryTextColor, 0.45f));
    DrawRectangle((int)listX, (int)(highlightY + 5.0f), 3, (int)(rowH - 10.0f), visuals->primaryTextColor);

    for (int i = 0; i < BACKGROUND_STYLE_COUNT; i++)
    {
        float activeWeight = 1.0f - fabsf(game->ui.backgroundStyleSelectionPos - (float)i);
        if (activeWeight < 0.0f) activeWeight = 0.0f;
        if (activeWeight > 1.0f) activeWeight = 1.0f;

        float rowCenterY = listStartY + i * rowStride + rowH / 2.0f;
        Color nameColor = LerpColor(visuals->mutedTextColor, visuals->primaryTextColor, activeWeight);

        DrawTextLeftVCentered(
            visuals->fontBold,
            GetBackgroundStyleName((BackgroundStyle)i),
            listX + 20.0f,
            rowCenterY,
            15.0f,
            1.0f,
            nameColor
        );

        if ((BackgroundStyle)i == appliedStyle)
        {
            Rectangle badge = { listX + listW - 72.0f, rowCenterY - 8.0f, 58.0f, 16.0f };
            DrawRectangleRounded(badge, 0.25f, 4, visuals->primaryTextColor);
            DrawTextCentered(
                visuals->fontBold,
                "APPLIED",
                badge.x + badge.width / 2.0f,
                badge.y + badge.height / 2.0f,
                10.0f,
                0.5f,
                visuals->backgroundColor
            );
        }
    }

    // Right column: live background preview card (reuses DrawBackgroundInBounds directly)
    const float cardX = 414.0f;
    const float cardY = listStartY;
    const float cardW = 316.0f;
    const float cardH = BACKGROUND_STYLE_COUNT * rowH + (BACKGROUND_STYLE_COUNT - 1) * rowGap;
    Rectangle previewCard = { cardX, cardY, cardW, cardH };

    DrawRectangleRounded(previewCard, 0.08f, 8, visuals->surfaceColor);
    DrawRectangleRoundedLinesEx(previewCard, 0.08f, 8, 1.25f, visuals->subtleBorderColor);

    float previewMidX = cardX + cardW / 2.0f;

    // Card header status tag
    DrawTextLeftVCentered(visuals->fontBold, "LIVE PREVIEW", cardX + 16.0f, cardY + 18.0f, 11.0f, 1.2f, visuals->mutedTextColor);

    if (game->customize.applyConfirmTimer > 0.0f)
    {
        float confirmAlpha = game->customize.applyConfirmTimer / 0.9f;
        if (confirmAlpha > 1.0f) confirmAlpha = 1.0f;
        DrawTextRightVCentered(
            visuals->fontBold,
            "STYLE APPLIED",
            cardX + cardW - 16.0f,
            cardY + 18.0f,
            11.0f,
            1.0f,
            Fade(visuals->primaryTextColor, 0.55f + 0.45f * confirmAlpha)
        );
    }
    else
    {
        DrawTextRightVCentered(
            visuals->fontBold,
            isHighlightingApplied ? "ACTIVE" : "PREVIEW",
            cardX + cardW - 16.0f,
            cardY + 18.0f,
            11.0f,
            1.0f,
            isHighlightingApplied ? visuals->secondaryTextColor : (Color){ 84, 84, 84, 255 }
        );
    }

    // Live scissored preview viewport
    Rectangle viewport = { cardX + 16.0f, cardY + 32.0f, cardW - 32.0f, 102.0f };
    DrawBackgroundInBounds(viewport, highlightedStyle, visuals, game->ui.promptTimer);

    // Subtle contextual mini-overlay so readability is clear for Menu vs Gameplay
    float vpMidX = viewport.x + viewport.width * 0.5f;
    float vpMidY = viewport.y + viewport.height * 0.5f;

    if (editingMenu)
    {
        DrawTextCentered(visuals->fontBold, "P O N G", vpMidX, viewport.y + 24.0f, 15.0f, 2.0f, visuals->primaryTextColor);
        DrawRectangle((int)(vpMidX - 32.0f), (int)(viewport.y + 36.0f), 64, 1, (Color){ 64, 64, 64, 255 });

        Rectangle miniRow0 = { vpMidX - 58.0f, viewport.y + 46.0f, 116.0f, 14.0f };
        Rectangle miniRow1 = { vpMidX - 58.0f, viewport.y + 66.0f, 116.0f, 14.0f };
        DrawRectangleRounded(miniRow0, 0.2f, 4, Fade(visuals->primaryTextColor, 0.12f));
        DrawRectangleRoundedLinesEx(miniRow0, 0.2f, 4, 1.0f, Fade(visuals->primaryTextColor, 0.45f));
        DrawRectangle((int)miniRow0.x, (int)(miniRow0.y + 2.0f), 2, (int)(miniRow0.height - 4.0f), visuals->primaryTextColor);
        DrawRectangleRoundedLinesEx(miniRow1, 0.2f, 4, 1.0f, (Color){ 52, 52, 52, 255 });
    }
    else
    {
        // Mini court overlay with dashed divider, two mini paddles, and centered ball
        DrawRectangle((int)viewport.x, (int)viewport.y, (int)viewport.width, 1, (Color){ 52, 52, 52, 255 });
        DrawRectangle((int)viewport.x, (int)(viewport.y + viewport.height - 1.0f), (int)viewport.width, 1, (Color){ 52, 52, 52, 255 });
        for (int y = (int)viewport.y + 6; y < (int)(viewport.y + viewport.height - 6.0f); y += 10)
        {
            DrawRectangle((int)vpMidX, y, 1, 5, (Color){ 64, 64, 64, 255 });
        }
        DrawRectangleRec((Rectangle){ viewport.x + 8.0f, vpMidY - 12.0f, 4.0f, 24.0f }, visuals->playerPaddleColor);
        DrawRectangleRec((Rectangle){ viewport.x + viewport.width - 12.0f, vpMidY - 12.0f, 4.0f, 24.0f }, visuals->opponentPaddleColor);
        DrawCircleV((Vector2){ vpMidX + 18.0f, vpMidY - 8.0f }, 3.0f, visuals->ballColor);
    }

    DrawRectangleLinesEx(viewport, 1.0f, visuals->subtleBorderColor);

    // Description footer inside card
    DrawTextCentered(
        visuals->fontRegular,
        GetBackgroundStyleDescription(highlightedStyle),
        previewMidX,
        cardY + 154.0f,
        12.0f,
        0.5f,
        visuals->secondaryTextColor
    );

    float promptAlpha = 0.68f + 0.32f * (0.5f + 0.5f * sinf(game->ui.promptTimer * 2.8f));
    const char *promptText = isHighlightingApplied
        ? "STYLE APPLIED  -  PRESS ESC TO GO BACK"
        : "PRESS ENTER TO APPLY STYLE";

    DrawTextCentered(
        visuals->fontBold,
        promptText,
        centerX,
        354.0f,
        15.0f,
        1.5f,
        Fade(isHighlightingApplied ? visuals->secondaryTextColor : visuals->primaryTextColor, promptAlpha)
    );

    DrawRectangle(140, 388, SCREEN_WIDTH - 280, 1, (Color){ 30, 30, 30, 255 });
    DrawTextCentered(
        visuals->fontRegular,
        "[W / S] OR [UP / DOWN] PREVIEW   |   [ENTER] APPLY   |   [ESC] BACK",
        centerX,
        412.0f,
        12.0f,
        0.8f,
        visuals->mutedTextColor
    );
}

void DrawCustomizeScreen(const Game *game)
{
    const VisualConfig *visuals = &game->visuals;
    const float centerX = SCREEN_WIDTH / 2.0f;

    DrawMenuBackgroundMotif(visuals);

    // Top-right ESC back hint matching Gameplay HUD style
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
    DrawTextLeftVCentered(
        visuals->fontBold,
        game->customize.inCategory ? "BACK" : "MENU",
        SCREEN_WIDTH - 64.0f,
        22.0f,
        11.0f,
        1.0f,
        visuals->mutedTextColor
    );

    // Subtle top-left MUTED pill in Customize when audio is muted
    if (game->audio.muted)
    {
        Rectangle mutePill = { 22.0f, 13.0f, 52.0f, 18.0f };
        DrawRectangleRounded(mutePill, 0.25f, 4, visuals->surfaceColor);
        DrawRectangleRoundedLinesEx(mutePill, 0.25f, 4, 1.0f, (Color){ 58, 58, 58, 255 });
        DrawTextCentered(
            visuals->fontBold,
            "MUTED",
            mutePill.x + mutePill.width / 2.0f,
            mutePill.y + mutePill.height / 2.0f,
            10.0f,
            0.6f,
            (Color){ 155, 155, 155, 255 }
        );
    }

    // Header block
    DrawTextCentered(visuals->fontBold, "CUSTOMIZE", centerX, 66.0f, 40.0f, 3.0f, visuals->primaryTextColor);
    DrawRectangle((int)(centerX - 110.0f), 104, 220, 1, (Color){ 51, 51, 51, 255 });

    const char *paddlesSummary = TextFormat(
        "%s / %s",
        GetPaddleStyleShortName(visuals->playerPaddleStyle),
        GetPaddleStyleShortName(visuals->opponentPaddleStyle)
    );
    const char *backgroundsSummary = TextFormat(
        "%s / %s",
        GetBackgroundStyleShortName(visuals->menuBackgroundStyle),
        GetBackgroundStyleShortName(visuals->gameplayBackgroundStyle)
    );
    const char *categoryTitles[CUSTOMIZE_CATEGORY_COUNT] = { "BALL", "PADDLES", "BACKGROUND" };
    const char *categoryMeta[CUSTOMIZE_CATEGORY_COUNT] = {
        GetBallStyleName(visuals->ballStyle),
        paddlesSummary,
        backgroundsSummary
    };

    float promptAlpha = 0.68f + 0.32f * (0.5f + 0.5f * sinf(game->ui.promptTimer * 2.8f));

    if (!game->customize.inCategory)
    {
        DrawTextCentered(visuals->fontBold, "SELECT A CATEGORY", centerX, 124.0f, 13.0f, 2.0f, visuals->mutedTextColor);

        DrawSelectableMenuList(
            visuals,
            categoryTitles,
            categoryMeta,
            CUSTOMIZE_CATEGORY_COUNT,
            148.0f,
            48.0f,
            12.0f,
            game->ui.customizeSelectionPos
        );

        DrawTextCentered(
            visuals->fontBold,
            "PRESS ENTER TO SELECT",
            centerX,
            354.0f,
            15.0f,
            1.5f,
            Fade(visuals->primaryTextColor, promptAlpha)
        );

        DrawRectangle(140, 388, SCREEN_WIDTH - 280, 1, (Color){ 30, 30, 30, 255 });
        DrawTextCentered(
            visuals->fontRegular,
            game->audio.muted
                ? "[W / S] NAVIGATE   |   [ENTER] OPEN   |   [ESC] MENU   |   [M] SOUND: OFF"
                : "[W / S] NAVIGATE   |   [ENTER] OPEN   |   [ESC] MENU   |   [M] MUTE",
            centerX,
            412.0f,
            12.0f,
            0.8f,
            visuals->mutedTextColor
        );
    }
    else if (game->customize.selectedCategory == CUSTOMIZE_BALL)
    {
        DrawBallCustomizationPanel(game);
    }
    else if (game->customize.selectedCategory == CUSTOMIZE_PADDLES)
    {
        if (game->customize.inPaddleStylePicker)
        {
            DrawPaddleCustomizationPanel(game);
        }
        else
        {
            DrawPaddleTargetMenu(game);
        }
    }
    else
    {
        if (game->customize.inBackgroundStylePicker)
        {
            DrawBackgroundCustomizationPanel(game);
        }
        else
        {
            DrawBackgroundTargetMenu(game);
        }
    }
}
