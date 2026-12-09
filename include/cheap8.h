#ifndef CHEAP8_H
#define CHEAP8_H

/*
    Macro definition
*/

#define CPU_HZ 700.0
#define TIMER_HZ 60.0
#define AUDIO_RATE 44100
#define BEEP_FREQ 440.0
#define BEEP_VOLUME 3000

/*
    Header files needed by cheap8.c
*/

#include "interpreter.h"
#include <SDL2/SDL.h>
#include <stdio.h>

/*
    Structure needed by cheap8.c
*/

static const SDL_Scancode KEYMAP[16] = {
    SDL_SCANCODE_X, SDL_SCANCODE_1, SDL_SCANCODE_2, SDL_SCANCODE_3,
    SDL_SCANCODE_Q, SDL_SCANCODE_W, SDL_SCANCODE_E, SDL_SCANCODE_A,
    SDL_SCANCODE_S, SDL_SCANCODE_D, SDL_SCANCODE_Z, SDL_SCANCODE_C,
    SDL_SCANCODE_4, SDL_SCANCODE_R, SDL_SCANCODE_F, SDL_SCANCODE_V};

typedef struct {
  double phase;
} BeepState;

/*
    All function implemented by cheap8.c
*/

int main(int argc, char *argv[]);

#endif /* CHEAP8_H */