/* Pauses threads of a 32-bit program that make short system calls. They died when ntdll was built with the stack protector (#278,
 * by its reporter). i686-w64-mingw32-gcc -O1 -o suspend32.exe suspend32.c; takes 20 seconds, all six threads must be alive. */
#include <windows.h>
#include <stdio.h>

#define PAIRS 6
static volatile LONG count[PAIRS], pauses[PAIRS], stop;
static HANDLE t[PAIRS];
static ULONG (WINAPI *syscall_fn)(void);

static DWORD WINAPI worker(void *arg) { LONG i = (LONG)(LONG_PTR)arg; for (;;) { syscall_fn(); count[i]++; } }

static DWORD WINAPI pauser(void *arg)
{
    LONG i = (LONG)(LONG_PTR)arg;
    while (!stop) { CONTEXT c; c.ContextFlags = CONTEXT_FULL; SuspendThread(t[i]); GetThreadContext(t[i], &c); ResumeThread(t[i]); pauses[i]++; }
    return 0;
}

int main(void)
{
    int i; LONG sum = 0;
    syscall_fn = (void *)GetProcAddress(GetModuleHandleA("ntdll"), "NtYieldExecution");
    for (i = 0; i < PAIRS; i++) t[i] = CreateThread(0, 0, worker, (void *)(LONG_PTR)i, 0, 0);
    for (i = 0; i < PAIRS; i++) CreateThread(0, 0, pauser, (void *)(LONG_PTR)i, 0, 0);
    Sleep(20000);
    stop = 1;
    Sleep(500);
    for (i = 0; i < PAIRS; i++) { LONG a = count[i]; Sleep(100); printf("thread %s\n", count[i] != a ? "alive" : "DEAD"); sum += pauses[i]; }
    printf("%ld pauses\n", sum);
    fflush(stdout);
    ExitProcess(0);
}
