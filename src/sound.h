#pragma once
// menu sounds (audsrv): loaded by the loader thread, played by the render thread
#include "launcher.h"

enum { S_SPLASH, S_MOVE, S_EDGE, S_CONFIRM, S_PANEL, S_TORRES, S_N }; // S_TORRES: the Torres theme's splash
extern volatile int sound; // loader: 0 not ready yet, 1 ready, -1 unavailable
int sound_init(void);
void play(int id, int vol);
