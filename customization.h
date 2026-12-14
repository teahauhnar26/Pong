#ifndef CUSTOMIZATION_H
#define CUSTOMIZATION_H

#include "game.h"

// =========================
// STYLE METADATA HELPERS
// =========================

const char *GetBallStyleName(BallStyle style);
const char *GetPaddleStyleName(PaddleStyle style);
const char *GetPaddleStyleShortName(PaddleStyle style);
const char *GetBackgroundStyleName(BackgroundStyle style);
const char *GetBackgroundStyleShortName(BackgroundStyle style);

// =========================
// PROCEDURAL STYLE RENDERERS
// =========================

Color GetBallTrailColor(const VisualConfig *visuals);
void DrawBall(Vector2 position, float radius, BallStyle style, Color color);
void DrawPaddle(Rectangle paddle, PaddleStyle style, Color color);
void DrawBackgroundInBounds(Rectangle bounds, BackgroundStyle style, const VisualConfig *visuals, float time);

// =========================
// CUSTOMIZE SCREEN
// =========================

void DrawCustomizeScreen(const Game *game);

#endif // CUSTOMIZATION_H
