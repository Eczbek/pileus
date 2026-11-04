#ifndef PL_TIME_H
#define PL_TIME_H

#ifdef __unix__
 #define _POSIX_C_SOURCE 199309
 #include <unistd.h>
#elifdef _WIN32
 #include <windows.h>
#endif
#include <limits.h>
#include <time.h>
#ifndef __STDC_NO_THREADS__
 #include <threads.h>
#endif

typedef typeof(((struct timespec*)0)->tv_nsec) pl_timespec_nsec_t;

static inline void pl_sleep(unsigned long long ms) {
#ifndef __STDC_NO_THREADS__
	thrd_sleep(&(struct timespec){ (time_t)(ms / 1000), (pl_timespec_nsec_t)(ms % 1000 * 1'000'000) }, nullptr);
#elifdef __unix__
	nanosleep(&(struct timespec){ (time_t)(ms / 1000), (pl_timespec_nsec_t)(ms % 1000 * 1'000'000) }, nullptr);
#elifdef _WIN32
	while (ms > ULONG_MAX) {
		Sleep(ULONG_MAX);
		ms -= ULONG_MAX;
	}
	Sleep((unsigned long)ms);
#else
 #warning platform does not provide sleep function
 #ifdef TIME_MONOTONIC
	static constexpr int base = TIME_MONOTONIC;
 #else
	static constexpr int base = TIME_UTC;
 #endif
	struct timespec start;
	timespec_get(&start, base);
	auto end_sec = start.tv_sec + (time_t)(ms / 1000);
	auto end_nsec = start.tv_nsec + (pl_timespec_nsec_t)(ms % 1000 * 1'000'000);
	while (true) {
		struct timespec now;
		timespec_get(&now, base);
		if ((now.tv_sec > end_sec) || ((now.tv_sec == end_sec) && (now.tv_nsec >= end_nsec))) {
			break;
		}
	}
#endif
}

#endif
