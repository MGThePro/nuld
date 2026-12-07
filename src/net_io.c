// The network module's I/O hooks, apart from net.c's logic: the link wraps open/read (Makefile -Wl,--wrap);
// __wrap_open is variadic and __wrap_read reads COP0.Count with inline asm.
//
// wolfSSL seeds its RNG from /dev/urandom, which the PS2 lacks; this serves that one path from COP0.Count jitter.
// ponytail: weak entropy, fine for public cover images over TLS; real entropy (pad and network timings) if TLS ever
// carries anything private.
#include <stdarg.h>
#include <string.h>
#include <time.h>
#include <fcntl.h>
#include <unistd.h>

#define URANDOM_FD 4093
int __real_open(const char *path, int flags, ...);
int __real_read(int fd, void *buf, size_t n);
int __wrap_open(const char *path, int flags, ...)
{
	if (!strcmp(path, "/dev/urandom") || !strcmp(path, "/dev/random")) return URANDOM_FD;
	va_list ap;
	va_start(ap, flags);
	int mode = va_arg(ap, int);
	va_end(ap);
	return __real_open(path, flags, mode);
}
int __wrap_read(int fd, void *buf, size_t n)
{
	if (fd != URANDOM_FD) return __real_read(fd, buf, n);
	static unsigned x = 0x9E3779B9;
	x ^= (unsigned)time(NULL) ^ (unsigned)clock();
	for (size_t i = 0; i < n; i++) {
		unsigned c;
		for (int k = 0; k < 8; k++) { // the count's low bits after uneven work: cache, interrupts, other threads
			__asm__ volatile("mfc0 %0, $9" : "=r"(c));
			x = (x ^ c) * 0x01000193;
			for (volatile unsigned j = c & 31; j; j--) {}
		}
		((unsigned char *)buf)[i] = x >> 24;
	}
	return n;
}
