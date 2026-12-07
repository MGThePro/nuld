// Self-update (#15): update.sig against the release key, and the files' hashes, on wolfSSL. Apart from update.c's
// parsing: the crypto stays on the audited library.
#include "update.h"
#include <wolfssl/options.h>
#include <wolfssl/wolfcrypt/ecc.h>
#include <wolfssl/wolfcrypt/sha256.h>

static const unsigned char release_key[65] = { // X9.63 public key of nuld:~/.orbit/update-key.pem (2026-10-06)
	0x04, 0x10, 0xce, 0xd5, 0xa1, 0x3f, 0x5c, 0x2d, 0xaf, 0x6c, 0x14, 0x56, 0x31, 0x0e, 0x76, 0x98, 0x3e, 0x1d, 0xfd, 0xc5,
	0x53, 0xe5, 0x90, 0xb3, 0x03, 0x67, 0x2c, 0x89, 0x25, 0x46, 0xf0, 0xae, 0x04, 0x02, 0xa1, 0xe1, 0x4a, 0xdd, 0xa8, 0xf4,
	0x1f, 0xda, 0xd1, 0x36, 0x9d, 0xc1, 0x7c, 0x3a, 0x13, 0xe2, 0xf8, 0xf3, 0xfe, 0x0f, 0xb9, 0x3f, 0x85, 0x01, 0x9f, 0xd3,
	0x60, 0xc2, 0x39, 0x66, 0x41};

int upd_verify(const char *text, int len, const unsigned char *sig, int siglen)
{
	unsigned char h[32];
	ecc_key key;
	int ok = 0;
	if (wc_Sha256Hash((const unsigned char *)text, len, h) != 0 || wc_ecc_init(&key) != 0) return 0;
	if (wc_ecc_import_x963(release_key, sizeof(release_key), &key) == 0 &&
	    wc_ecc_verify_hash(sig, siglen, h, sizeof(h), &ok, &key) != 0)
		ok = 0;
	wc_ecc_free(&key);
	return ok == 1;
}

void upd_sha256(const void *data, int len, char *hex)
{
	unsigned char h[32];
	wc_Sha256Hash(data, len, h);
	upd_hex(h, hex);
}
