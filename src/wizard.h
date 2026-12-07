#pragma once
// setup wizard (#15): the render thread drives it, the icon thread reads and writes the cards and config.ini
#include "launcher.h"

enum { W_UPD, W_LANG, W_THEME, W_SRC, W_MC, W_VIDEO, W_NET, W_CARD, W_FMCB, W_SAVE, W_ROWS }; // W_UPD: only with an update
extern int wiz; // render thread
extern volatile int w_job, w_done;
extern char w_sum[UPD_MAXF + 2][100];
extern int w_nsum;
extern int w_restart, w_quiet;
void wiz_open(void);
void wiz_job(void);
void wiz_change(int d);
int wiz_toggle(void);
void wiz_panel(void);
