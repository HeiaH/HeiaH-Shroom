/* SPDX-License-Identifier: MPL-2.0 */
/* Linux, isolated host screenshot comparison only. The Debug page includes
 * real elapsed CPU time even with LOOM_LOAD. Supply equal profiling ticks.
 * Not used by the normal suite, audio checks, or firmware. */
#define _GNU_SOURCE
#include <sys/syscall.h>
#include <time.h>
#include <unistd.h>
int clock_gettime(clockid_t id, struct timespec *ts)
{
    static unsigned long long us;
    if (id != CLOCK_MONOTONIC)
        return syscall(SYS_clock_gettime, id, ts);
    us += 10;
    ts->tv_sec = us / 1000000;
    ts->tv_nsec = us % 1000000 * 1000;
    return 0;
}
