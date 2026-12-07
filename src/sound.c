#include "sound.h"
#include "config.h"

// ---- sound: tools/sfx.py WAVs -> SPU2 ADPCM (adpenc, Makefile), played on free SPU2 voices by audsrv ----
#define SND(n) extern unsigned char sfx_##n[]; extern unsigned int size_sfx_##n
SND(splash); SND(move); SND(edge); SND(confirm); SND(panel); SND(torres);
static audsrv_adpcm_t snd[S_N];
volatile int sound; // loader: 0 not ready yet, 1 ready, -1 unavailable

int sound_init(void) // loader thread, right after the modules: the splash waits for it (in sync with audio)
{
	if (audsrv_init() != 0) return -1;
	audsrv_adpcm_init();
	audsrv_set_volume(MAX_VOLUME);
	struct { unsigned char *d; unsigned *n; } src[S_N] = {{sfx_splash, &size_sfx_splash}, {sfx_move, &size_sfx_move},
		{sfx_edge, &size_sfx_edge}, {sfx_confirm, &size_sfx_confirm}, {sfx_panel, &size_sfx_panel}, {sfx_torres, &size_sfx_torres}};
	for (int i = 0; i < S_N; i++) { // the IOP DMAs the sample out of EE RAM: aligned, written-back copy
		void *b = memalign(64, *src[i].n);
		if (!b) return -1;
		memcpy(b, src[i].d, *src[i].n);
		SyncDCache(b, (u8 *)b + *src[i].n);
		int r = audsrv_load_adpcm(&snd[i], b, *src[i].n);
		free(b); // uploaded to SPU2 RAM (ps2sdk playadpcm.c frees it too)
		if (r < 0) return -1;
	}
	return 1;
}

void play(int id, int vol) // render thread; vol 0-100
{
	if (sound != 1) return;
	int ch = audsrv_ch_play_adpcm(-1, &snd[id]);
	if (ch >= 0) audsrv_adpcm_set_volume_and_pan(ch, vol * cfg_volume / 100, 0);
}
