/* ROM-free check of the RetroAchievements exit flush (snesrecomp
 * runner/src/achievements/ra_http.c, compiled unchanged): RaHttp_ShutdownWithin
 * waits for a request that answers in time, and gives up on one that does not,
 * never waiting for the network timeout and never delivering a completion
 * after it returned. Talks only to the loopback server the .py starts. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include "ra_http.h"

static volatile LONG done_calls, done_after_return;
static volatile LONG returned;
static void done(int status, const char *body, size_t len, void *ud)
{
    (void)body; (void)len; (void)ud;
    if (returned) InterlockedIncrement(&done_after_return);
    InterlockedIncrement(&done_calls);
    printf("completion status=%d\n", status);
}

int main(int argc, char **argv)
{
    if (argc != 3) return 2;
    const char *url = argv[2];
    if (!RaHttp_Available() || !RaHttp_Init("IogExitCheck/1 (Windows)")) return 3;
    RaHttp_Request(url, "r=awardachievement", NULL, done, NULL);
    const DWORD t0 = GetTickCount();
    RaHttp_ShutdownWithin(3000);
    returned = 1;
    const DWORD ms = GetTickCount() - t0;
    Sleep(!strcmp(argv[1], "slow") ? 6000 : 200);   /* a late completion would show here */
    printf("returned_after_ms=%lu completions=%ld late=%ld\n", (unsigned long)ms, done_calls, done_after_return);
    if (!strcmp(argv[1], "fast")) return !(done_calls == 1 && ms < 3000) ? 1 : 0;
    if (!strcmp(argv[1], "slow")) return !(done_calls == 0 && done_after_return == 0 && ms >= 2900 && ms < 4500) ? 1 : 0;
    return 2;
}
