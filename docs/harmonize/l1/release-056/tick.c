/* SPDX-License-Identifier: MPL-2.0 */
/* Host-only diagnostic clock for the second process in melody-6.
 * LD_PRELOAD in a test directory only. Never linked into the device. */
#define _GNU_SOURCE
#include <sys/syscall.h>
#include <time.h>
#include <unistd.h>
#include <stdlib.h>
int clock_gettime(clockid_t id, struct timespec *ts)
{
    static unsigned i, gap, step, event;
    if (id != CLOCK_MONOTONIC)
        return syscall(SYS_clock_gettime, id, ts);
    if (!step) {
        step = atoi(getenv("TICK_NS"));
        event = atoi(getenv("EVENT"));
        gap = atoi(getenv("GAP_NS"));
    }
    unsigned long long now = (unsigned long long)i * step + (i >= event ? gap : 0u);
    i++;
    ts->tv_sec = now / 1000000000;
    ts->tv_nsec = now % 1000000000;
    return 0;
}
