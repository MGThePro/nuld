#pragma once
// self-update (#15): checked by the loader thread, installed by the icon thread from the wizard
#include "launcher.h"

extern upd_manifest upd;
extern volatile int upd_avail; // 1 a newer signed release (toast pending), 2 told
void update_check(void);
extern volatile int upd_k, upd_phase, upd_done;
void update_install(void);
