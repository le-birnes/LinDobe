/* srwstress: SRW lock correctness under load, for the fast paths of the SRW patch (#101). T threads for S seconds
 * on 4 locks: exclusive writers (check no reader or other writer inside), shared readers (check no writer inside),
 * TryAcquire of both kinds, and a producer/consumer pair on a condition variable. Fails on a broken invariant or
 * if a thread makes no progress for 5 s (deadlock / lost wake-up). Build:
 * x86_64-w64-mingw32-gcc -O2 -o srwstress.exe srwstress.c */
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>

#define NLOCKS 4
static SRWLOCK locks[NLOCKS];
static volatile LONG writers[NLOCKS], readers[NLOCKS];
static volatile LONG stop, failed;
static volatile LONG64 progress[64];
static SRWLOCK q_lock = SRWLOCK_INIT;
static CONDITION_VARIABLE q_cv = CONDITION_VARIABLE_INIT;
static LONG q_items;

static void fail( const char *what ) { if (!InterlockedExchange( &failed, 1 )) printf( "FAIL: %s\n", what ); }

static DWORD WINAPI worker( void *arg )
{
    int id = (int)(INT_PTR)arg; unsigned r = id * 2654435761u + 1;
    while (!stop)
    {
        int k, l; r = r * 1103515245 + 12345; k = (r >> 16) % 100; l = (r >> 8) % NLOCKS;
        if (k < 30)
        {
            AcquireSRWLockExclusive( &locks[l] );
            if (InterlockedIncrement( &writers[l] ) != 1 || readers[l]) fail( "writer not alone" );
            if (k & 1) SwitchToThread();
            InterlockedDecrement( &writers[l] );
            ReleaseSRWLockExclusive( &locks[l] );
        }
        else if (k < 80)
        {
            AcquireSRWLockShared( &locks[l] );
            InterlockedIncrement( &readers[l] );
            if (writers[l]) fail( "reader with a writer" );
            if (k & 1) SwitchToThread();
            InterlockedDecrement( &readers[l] );
            ReleaseSRWLockShared( &locks[l] );
        }
        else if (k < 85)
        {
            if (TryAcquireSRWLockExclusive( &locks[l] ))
            {
                if (InterlockedIncrement( &writers[l] ) != 1 || readers[l]) fail( "try-writer not alone" );
                InterlockedDecrement( &writers[l] );
                ReleaseSRWLockExclusive( &locks[l] );
            }
        }
        else if (k < 90)
        {
            if (TryAcquireSRWLockShared( &locks[l] ))
            {
                InterlockedIncrement( &readers[l] );
                if (writers[l]) fail( "try-reader with a writer" );
                InterlockedDecrement( &readers[l] );
                ReleaseSRWLockShared( &locks[l] );
            }
        }
        else if (id & 1)
        {
            AcquireSRWLockExclusive( &q_lock ); q_items++; ReleaseSRWLockExclusive( &q_lock ); WakeConditionVariable( &q_cv );
        }
        else
        {
            AcquireSRWLockExclusive( &q_lock );
            while (!q_items && !stop) SleepConditionVariableSRW( &q_cv, &q_lock, 100, 0 );
            if (q_items) q_items--;
            ReleaseSRWLockExclusive( &q_lock );
        }
        progress[id]++;
    }
    return 0;
}

int main( int argc, char **argv )
{
    int t = argc > 1 ? atoi( argv[1] ) : 16, s = argc > 2 ? atoi( argv[2] ) : 20, i, sec;
    HANDLE th[64]; LONG64 last[64] = {0}, total = 0; DWORD still[64] = {0};
    for (i = 0; i < NLOCKS; i++) InitializeSRWLock( &locks[i] );
    if (t > 64) t = 64;
    for (i = 0; i < t; i++) th[i] = CreateThread( NULL, 0, worker, (void *)(INT_PTR)i, 0, NULL );
    for (sec = 0; sec < s && !failed; sec++)
    {
        Sleep( 1000 );
        for (i = 0; i < t; i++)
        {
            if (progress[i] == last[i]) { if (++still[i] >= 5) { printf( "FAIL: thread %d stuck\n", i ); failed = 1; } }
            else still[i] = 0;
            last[i] = progress[i];
        }
    }
    stop = 1; WakeAllConditionVariable( &q_cv );
    if (WaitForMultipleObjects( t, th, TRUE, 10000 ) == WAIT_TIMEOUT) { printf( "FAIL: threads did not finish\n" ); failed = 1; }
    for (i = 0; i < t; i++) total += progress[i];
    printf( "%s: %d threads, %d s, %lld operations\n", failed ? "FAILED" : "PASS", t, s, total );
    return failed;
}
