#define MINIAUDIO_IMPLEMENTATION
#include "miniaudio.h"
#include "audio.h"

#define MAX_LOOP_SOUNDS 16
ma_sound loopSounds[MAX_LOOP_SOUNDS];
int loopActive[MAX_LOOP_SOUNDS] = {0};

ma_engine audioEngine;
ma_sound currentMusic;

void initAudio() {
    ma_result result = ma_engine_init(NULL, &audioEngine);
    if (result != MA_SUCCESS) {
        printf("Failed to initialize audio engine\n");
        return;
    }
}

void audioPlay(const char* path) {
    ma_engine_play_sound(&audioEngine, path, NULL);
}


void audioPlayLoop(const char* path, int index) {
    if (index < 0 || index >= MAX_LOOP_SOUNDS) return;

    if (loopActive[index]) {
        ma_sound_uninit(&loopSounds[index]);
        loopActive[index] = 0;
    }

    if (ma_sound_init_from_file(&audioEngine, path, MA_SOUND_FLAG_STREAM, NULL, NULL, &loopSounds[index]) != MA_SUCCESS) { return; }

    ma_sound_set_looping(&loopSounds[index], MA_TRUE);
    ma_sound_start(&loopSounds[index]);
    loopActive[index] = 1;
}

void audioStopLoop(int index) {
    if (index < 0 || index >= MAX_LOOP_SOUNDS) return;

    if (loopActive[index]) {
        ma_sound_uninit(&loopSounds[index]);
        loopActive[index] = 0;
    }
}

void audioShutdown() {
    for (int i = 0; i < MAX_LOOP_SOUNDS; i++) {
        audioStopLoop(i);
    }

    ma_engine_uninit(&audioEngine);
}