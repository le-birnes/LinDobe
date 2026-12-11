/* srwbench: cost of uncontended SRW lock pairs (AcquireSRWLockExclusive + Release, and shared), as After Effects'
 * Face Tracking (Detailed Features) spends about half of its main thread in them under Wine (#101).
 * argv[1]: number of idle threads parked in SleepConditionVariableSRW meanwhile (default 64): they fill Wine's
 * wait-queue buckets as an app's idle workers do. Prints ns per pair.
 * Build: x86_64-w64-mingw32-gcc -O2 -o srwbench.exe srwbench.c */
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>

static SRWLOCK park_lock = SRWLOCK_INIT;
static CONDITION_VARIABLE park_cv = CONDITION_VARIABLE_INIT;
static volatile LONG stop;

static DWORD WINAPI parked( void *arg )
{
    AcquireSRWLockExclusive( &park_lock );
    while (!stop) SleepConditionVariableSRW( &park_cv, &park_lock, INFINITE, 0 );
    ReleaseSRWLockExclusive( &park_lock );
    return 0;
}

int main( int argc, char **argv )
{
    int idle = argc > 1 ? atoi( argv[1] ) : 64, i, n = 20000000;
    static SRWLOCK locks[64];
    LARGE_INTEGER f, a, b;
    HANDLE *th = malloc( sizeof(HANDLE) * (idle + 1) );

    for (i = 0; i < 64; i++) InitializeSRWLock( &locks[i] );
    for (i = 0; i < idle; i++) th[i] = CreateThread( NULL, 0, parked, NULL, 0, NULL );
    Sleep( 300 );
    QueryPerformanceFrequency( &f );

    QueryPerformanceCounter( &a );
    for (i = 0; i < n; i++) { AcquireSRWLockExclusive( &locks[i & 63] ); ReleaseSRWLockExclusive( &locks[i & 63] ); }
    QueryPerformanceCounter( &b );
    printf( "exclusive pair: %.1f ns\n", (b.QuadPart - a.QuadPart) * 1e9 / f.QuadPart / n );

    QueryPerformanceCounter( &a );
    for (i = 0; i < n; i++) { AcquireSRWLockShared( &locks[i & 63] ); ReleaseSRWLockShared( &locks[i & 63] ); }
    QueryPerformanceCounter( &b );
    printf( "shared pair:    %.1f ns\n", (b.QuadPart - a.QuadPart) * 1e9 / f.QuadPart / n );

    stop = 1; WakeAllConditionVariable( &park_cv );
    WaitForMultipleObjects( idle < 64 ? idle : 64, th, TRUE, 5000 );
    return 0;
}
