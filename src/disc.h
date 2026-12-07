#pragma once
// the disc drive (phase 11): its thread stages a change, the render thread copies it into cv[0]
#include "launcher.h"

extern volatile int disc_new, disc_tid; // new: disc thread sets, render thread clears; tid: the loader starts it
extern entry disc_stage;
extern u8 disc_stack[0x8000];
void disc_thread(void *arg);
