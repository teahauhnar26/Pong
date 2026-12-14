#ifndef AUDIO_H
#define AUDIO_H

#include "raylib.h"
#include <stdbool.h>

// =========================
// TYPES AND STRUCTS
// =========================

typedef struct
{
    bool ready;
    bool muted;
    Sound menuMove;
    Sound menuConfirm;
    Sound menuBack;
    Sound styleApply;
    Sound paddleHit;
    Sound wallBounce;
    Sound playerScore;
    Sound opponentScore;
    Sound speedBoost;
    Sound suddenDeath;
    Sound victory;
    Sound defeat;
} AudioSystem;

// =========================
// PUBLIC AUDIO FUNCTIONS
// =========================

void InitializeAudioSystem(AudioSystem *audio);
void UnloadAudioSystem(AudioSystem *audio);
void PlaySfx(const AudioSystem *audio, Sound sound, float pitch);

#endif // AUDIO_H
