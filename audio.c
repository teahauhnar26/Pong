#include "audio.h"
#include <math.h>

// =========================
// INTERNAL SYNTH TYPES
// =========================

typedef enum
{
    WAVE_SINE = 0,
    WAVE_SQUARE = 1,
    WAVE_TRIANGLE = 2
} SynthWaveform;

typedef struct
{
    float freqStart;
    float freqEnd;
    float duration;
    float volume;
    SynthWaveform wave;
} SynthNote;

// =========================
// PROCEDURAL SYNTHESIS
// =========================

static Sound CreateSynthSequenceSound(const SynthNote *notes, int noteCount)
{
    const unsigned int sampleRate = 44100;
    unsigned int totalFrames = 0;

    for (int i = 0; i < noteCount; i++)
    {
        unsigned int noteFrames = (unsigned int)(notes[i].duration * (float)sampleRate);
        if (noteFrames < 1) noteFrames = 1;
        totalFrames += noteFrames;
    }

    short *samples = (short *)MemAlloc(totalFrames * sizeof(short));
    unsigned int writePos = 0;

    for (int i = 0; i < noteCount; i++)
    {
        const SynthNote *note = &notes[i];
        unsigned int noteFrames = (unsigned int)(note->duration * (float)sampleRate);
        if (noteFrames < 1) noteFrames = 1;

        float attackSec = 0.005f;
        if (attackSec > note->duration * 0.25f)
            attackSec = note->duration * 0.25f;

        float releaseSec = 0.014f;
        if (releaseSec > note->duration * 0.35f)
            releaseSec = note->duration * 0.35f;

        float phase = 0.0f;
        const float twoPi = 2.0f * PI;

        for (unsigned int s = 0; s < noteFrames; s++)
        {
            float t = (noteFrames > 1) ? ((float)s / (float)(noteFrames - 1)) : 0.0f;
            float timeInNote = (float)s / (float)sampleRate;
            float timeRemaining = note->duration - timeInNote;

            float value = 0.0f;
            if (note->volume > 0.0f && (note->freqStart > 0.0f || note->freqEnd > 0.0f))
            {
                float freq = note->freqStart + (note->freqEnd - note->freqStart) * t;
                phase += (twoPi * freq) / (float)sampleRate;
                if (phase >= twoPi) phase -= twoPi;

                float raw = 0.0f;
                switch (note->wave)
                {
                    case WAVE_SQUARE:
                        raw = (phase < PI) ? 1.0f : -1.0f;
                        break;

                    case WAVE_TRIANGLE:
                        raw = 1.0f - 4.0f * fabsf((phase / twoPi) - 0.5f);
                        break;

                    case WAVE_SINE:
                    default:
                        raw = sinf(phase);
                        break;
                }

                // Smooth attack, natural retro decay, and click-free release
                float env = expf(-2.4f * t);
                if (attackSec > 0.0f && timeInNote < attackSec)
                {
                    env *= (timeInNote / attackSec);
                }
                if (releaseSec > 0.0f && timeRemaining < releaseSec)
                {
                    float rel = timeRemaining / releaseSec;
                    if (rel < 0.0f) rel = 0.0f;
                    env *= rel;
                }

                value = raw * env * note->volume;
                if (value > 1.0f) value = 1.0f;
                if (value < -1.0f) value = -1.0f;
            }

            samples[writePos++] = (short)(value * 32767.0f);
        }
    }

    Wave wave;
    wave.frameCount = totalFrames;
    wave.sampleRate = sampleRate;
    wave.sampleSize = 16;
    wave.channels = 1;
    wave.data = samples;

    Sound sound = LoadSoundFromWave(wave);
    UnloadWave(wave);
    return sound;
}

// =========================
// PUBLIC AUDIO FUNCTIONS
// =========================

void InitializeAudioSystem(AudioSystem *audio)
{
    audio->ready = IsAudioDeviceReady();
    audio->muted = false;

    if (!audio->ready)
        return;

    const SynthNote menuMoveNotes[] = {
        { 660.0f, 690.0f, 0.035f, 0.20f, WAVE_TRIANGLE }
    };
    const SynthNote menuConfirmNotes[] = {
        { 520.0f, 520.0f, 0.042f, 0.18f, WAVE_SQUARE },
        { 780.0f, 790.0f, 0.050f, 0.24f, WAVE_TRIANGLE }
    };
    const SynthNote menuBackNotes[] = {
        { 460.0f, 440.0f, 0.040f, 0.22f, WAVE_TRIANGLE },
        { 310.0f, 290.0f, 0.045f, 0.20f, WAVE_TRIANGLE }
    };
    const SynthNote styleApplyNotes[] = {
        { 660.0f, 660.0f, 0.058f, 0.24f, WAVE_TRIANGLE },
        { 990.0f, 1005.0f, 0.082f, 0.26f, WAVE_TRIANGLE }
    };
    const SynthNote paddleHitNotes[] = {
        { 440.0f, 420.0f, 0.065f, 0.18f, WAVE_SQUARE }
    };
    const SynthNote wallBounceNotes[] = {
        { 240.0f, 190.0f, 0.050f, 0.24f, WAVE_TRIANGLE }
    };
    const SynthNote playerScoreNotes[] = {
        { 523.25f, 523.25f, 0.095f, 0.18f, WAVE_SQUARE },
        { 783.99f, 783.99f, 0.125f, 0.20f, WAVE_SQUARE }
    };
    const SynthNote opponentScoreNotes[] = {
        { 329.63f, 320.0f, 0.110f, 0.18f, WAVE_SQUARE },
        { 220.00f, 210.0f, 0.130f, 0.18f, WAVE_SQUARE }
    };
    const SynthNote speedBoostNotes[] = {
        { 440.00f, 440.00f, 0.075f, 0.24f, WAVE_TRIANGLE },
        { 587.33f, 587.33f, 0.075f, 0.26f, WAVE_TRIANGLE },
        { 880.00f, 895.00f, 0.092f, 0.28f, WAVE_TRIANGLE }
    };
    const SynthNote suddenDeathNotes[] = {
        { 587.33f, 587.33f, 0.095f, 0.19f, WAVE_SQUARE },
        { 0.0f,    0.0f,    0.025f, 0.00f, WAVE_SINE },
        { 587.33f, 587.33f, 0.095f, 0.19f, WAVE_SQUARE },
        { 0.0f,    0.0f,    0.025f, 0.00f, WAVE_SINE },
        { 880.00f, 880.00f, 0.120f, 0.21f, WAVE_SQUARE }
    };
    const SynthNote victoryNotes[] = {
        { 523.25f, 523.25f, 0.100f, 0.18f, WAVE_SQUARE },
        { 659.25f, 659.25f, 0.100f, 0.19f, WAVE_SQUARE },
        { 783.99f, 783.99f, 0.100f, 0.20f, WAVE_SQUARE },
        { 1046.50f, 1046.50f, 0.185f, 0.26f, WAVE_TRIANGLE }
    };
    const SynthNote defeatNotes[] = {
        { 392.00f, 385.0f, 0.135f, 0.24f, WAVE_TRIANGLE },
        { 329.63f, 322.0f, 0.140f, 0.24f, WAVE_TRIANGLE },
        { 246.94f, 232.0f, 0.185f, 0.26f, WAVE_TRIANGLE }
    };

    audio->menuMove = CreateSynthSequenceSound(menuMoveNotes, 1);
    audio->menuConfirm = CreateSynthSequenceSound(menuConfirmNotes, 2);
    audio->menuBack = CreateSynthSequenceSound(menuBackNotes, 2);
    audio->styleApply = CreateSynthSequenceSound(styleApplyNotes, 2);
    audio->paddleHit = CreateSynthSequenceSound(paddleHitNotes, 1);
    audio->wallBounce = CreateSynthSequenceSound(wallBounceNotes, 1);
    audio->playerScore = CreateSynthSequenceSound(playerScoreNotes, 2);
    audio->opponentScore = CreateSynthSequenceSound(opponentScoreNotes, 2);
    audio->speedBoost = CreateSynthSequenceSound(speedBoostNotes, 3);
    audio->suddenDeath = CreateSynthSequenceSound(suddenDeathNotes, 5);
    audio->victory = CreateSynthSequenceSound(victoryNotes, 4);
    audio->defeat = CreateSynthSequenceSound(defeatNotes, 3);
}

void UnloadAudioSystem(AudioSystem *audio)
{
    if (!audio->ready)
        return;

    UnloadSound(audio->menuMove);
    UnloadSound(audio->menuConfirm);
    UnloadSound(audio->menuBack);
    UnloadSound(audio->styleApply);
    UnloadSound(audio->paddleHit);
    UnloadSound(audio->wallBounce);
    UnloadSound(audio->playerScore);
    UnloadSound(audio->opponentScore);
    UnloadSound(audio->speedBoost);
    UnloadSound(audio->suddenDeath);
    UnloadSound(audio->victory);
    UnloadSound(audio->defeat);

    audio->ready = false;
}

void PlaySfx(const AudioSystem *audio, Sound sound, float pitch)
{
    if (!audio->ready || audio->muted)
        return;

    SetSoundPitch(sound, pitch);
    PlaySound(sound);
}
