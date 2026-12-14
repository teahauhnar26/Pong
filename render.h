#ifndef RENDER_H
#define RENDER_H

#include "game.h"

// =========================
// VISUAL RESOURCES
// =========================

Image CreatePongWindowIcon(void);
void UnloadVisualResources(VisualConfig *visuals);

// =========================
// DRAWING
// =========================

void DrawGame(const Game *game);

// =========================
// SHARED UI DRAWING HELPERS
// =========================

void DrawTextCentered(Font font, const char *text, float centerX, float centerY,
                      float fontSize, float spacing, Color color);
void DrawTextLeftVCentered(Font font, const char *text, float x, float centerY,
                           float fontSize, float spacing, Color color);
void DrawTextRightVCentered(Font font, const char *text, float rightX, float centerY,
                            float fontSize, float spacing, Color color);
void DrawMenuBackgroundMotif(const VisualConfig *visuals);
void DrawSelectableMenuList(const VisualConfig *visuals,
                            const char *const *titles,
                            const char *const *meta,
                            int count,
                            float startY,
                            float rowHeight,
                            float rowGap,
                            float selectionPos);

#endif // RENDER_H
