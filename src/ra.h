#pragma once
// achievements glue (phase 16): the loader thread's worker hashes and asks; the render thread shows and launches
#include "launcher.h"

#define RA_LIST_MAX 400
extern volatile int ra_want, ra_sema, ra_down, ra_busy, ra_launching; // want: render thread; sema: loader creates
extern volatile char ra_state[MAXC];                                    // worker
extern short ra_count[MAXC];
extern ra_ach ra_list[RA_LIST_MAX];
extern volatile int ra_list_n, ra_list_for, ra_list_st, ra_list_want;
extern int ach_row; // render thread
int ra_game_ok(int i);
void ra_log(const char *fmt, ...);
int ra_game(int i);
void ra_load_list(int i);
int ra_prepare(int i, char *arg, int n);
