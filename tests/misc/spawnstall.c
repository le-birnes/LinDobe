/* spawnstall.c: does starting a program hold up the other threads of a large process? (patch 0379)
 * x86_64-w64-mingw32-gcc -O2 -o spawnstall.exe spawnstall.c;  spawnstall.exe [GB of memory, default 4]
 * One thread touches memory and looks at the clock all the time, as a sound thread would, while "cmd /c exit" is started ten
 * times. Prints its longest pause and how long CreateProcess took. */
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
static volatile LONG stop, go; static double worst; static char *mem; static size_t size;
static double now(void) { LARGE_INTEGER c, f; QueryPerformanceCounter(&c); QueryPerformanceFrequency(&f); return c.QuadPart * 1000.0 / f.QuadPart; }
static DWORD WINAPI player(void *arg)
{
    double last = now(), t; size_t i = 0;
    while (!stop) { mem[i % size] ^= 1; i += 4096 * 7; t = now(); if (go && t - last > worst) worst = t - last; last = t; }
    return 0;
}
int main(int argc, char **argv)
{
    HANDLE h; int i, ok = 0; double t, slow = 0, idle; DWORD code; char cmd[] = "cmd.exe /c exit 7";
    size = (size_t)(argc > 1 ? atoi(argv[1]) : 4) << 30;
    if (!(mem = VirtualAlloc(NULL, size, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE))) { printf("no memory\n"); return 2; }
    for (size_t k = 0; k < size; k += 4096) mem[k] = 1;
    h = CreateThread(NULL, 0, player, NULL, 0, NULL); SetThreadPriority(h, THREAD_PRIORITY_TIME_CRITICAL);
    Sleep(200); go = 1; Sleep(1500); idle = worst; worst = 0;
    for (i = 0; i < 10; i++)
    {
        STARTUPINFOA si = { sizeof(si) }; PROCESS_INFORMATION pi;
        t = now();
        if (!CreateProcessA(NULL, cmd, NULL, NULL, FALSE, CREATE_NO_WINDOW, NULL, NULL, &si, &pi)) { printf("CreateProcess failed %lu\n", GetLastError()); continue; }
        t = now() - t; if (t > slow) slow = t;
        WaitForSingleObject(pi.hProcess, 20000); GetExitCodeProcess(pi.hProcess, &code); ok += code == 7; CloseHandle(pi.hProcess); CloseHandle(pi.hThread);
    }
    stop = 1; WaitForSingleObject(h, 5000);
    printf("%d of 10 ran; longest pause of the other thread: %.1f ms (without starting anything %.1f ms); slowest CreateProcess %.1f ms\n", ok, worst, idle, slow);
    return !(ok == 10 && worst < 20);
}
