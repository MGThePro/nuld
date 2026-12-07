// Self-update (#15): the release's update.txt lists NULD's own files, each a loose release asset:
//   version = v1.1
//   file = <asset> <path on the USB> <size> <sha256 hex>
// update.sig is an ECDSA P-256 signature (DER, over SHA-256) of update.txt, made with the release key on the
// game server (tools/make_release.py). The launcher's TLS checks no certificate (net.c), so nothing installs unless
// this signature verifies against the public key in update_sig.c and every file matches its size and hash.
// This file is the manifest parsing; the crypto is update_sig.c, on wolfSSL.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "update.h"

static int vnum(const char *v, int *n) // "v1.0.2" -> {1, 0, 2}; how many numbers
{
	int k = 0;
	if (*v == 'v' || *v == 'V') v++;
	while (k < 4 && *v >= '0' && *v <= '9') {
		n[k++] = (int)strtol(v, (char **)&v, 10);
		if (*v != '.') break;
		v++;
	}
	return k;
}

int upd_newer(const char *a, const char *b)
{
	int x[4] = {0}, y[4] = {0};
	if (!vnum(a, x) || !vnum(b, y)) return 0;
	for (int k = 0; k < 4; k++)
		if (x[k] != y[k]) return x[k] > y[k];
	return 0;
}

int upd_parse(const char *t, upd_manifest *m)
{
	memset(m, 0, sizeof(*m));
	while (*t) {
		const char *e = t + strcspn(t, "\r\n");
		char line[200];
		int n = e - t < (int)sizeof(line) - 1 ? (int)(e - t) : (int)sizeof(line) - 1;
		memcpy(line, t, n), line[n] = 0;
		t = *e ? e + 1 : e;
		upd_file *f = &m->f[m->n];
		if (sscanf(line, "version = %15s", m->version) == 1) continue;
		if (m->n < UPD_MAXF && sscanf(line, "file = %31s %63s %d %64s", f->asset, f->dest, &f->size, f->sha) == 4) {
			if (f->size <= 0 || strlen(f->sha) != 64 || strstr(f->dest, "..") || strchr(f->asset, '/')) return 0;
			m->n++;
		}
	}
	return m->version[0] == 'v' && m->n > 0;
}

void upd_hex(const unsigned char *h, char *out) // 32 bytes -> 64 hex digits
{
	for (int i = 0; i < 32; i++) sprintf(out + 2 * i, "%02x", h[i]);
}

#ifdef SELFTEST
#include <assert.h>
int main(void)
{
	assert(upd_newer("v1.1", "v1.0.2") && upd_newer("v1.0.10", "v1.0.9") && upd_newer("v2", "v1.9.9"));
	assert(!upd_newer("v1.0.2", "v1.0.2") && !upd_newer("v1.0", "v1.0.0") && !upd_newer("v1.0.2", "v1.1"));
	assert(!upd_newer("junk", "v1.0"));
	upd_manifest m;
	const char *ok = "version = v1.1\r\nfile = launcher.elf launcher.elf 3093364 "
	                 "88d0391f0b9e8c4edd72ff5d30630e21e8e2c86ee20578aa45323c3c0cdd07d6\r\n"
	                 "file = ee_core.elf neutrino/modules/ee_core.elf 36192 "
	                 "cdc7c1a0449b9a4a9a6a6e5dc04cd95b65d76c9822e514ed01e8e7a7b5fa9e99\n";
	assert(upd_parse(ok, &m) && m.n == 2 && !strcmp(m.version, "v1.1"));
	assert(!strcmp(m.f[1].dest, "neutrino/modules/ee_core.elf") && m.f[1].size == 36192);
	assert(!upd_parse("version = v1.1\nfile = x ../evil.elf 10 "
	                  "88d0391f0b9e8c4edd72ff5d30630e21e8e2c86ee20578aa45323c3c0cdd07d6\n", &m)); // no way out of the home
	assert(!upd_parse("version = v1.1\n", &m)); // no files
	puts("update selftest ok");
	return 0;
}
#endif
