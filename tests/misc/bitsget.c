/* bitsget: download one URL through BITS the way Adobe's updater (AdobeARM) does: CoCreateInstance(BackgroundCopy
 * Manager), CreateJob(DOWNLOAD), AddFile, Resume, poll GetState; on ERROR print the HRESULT, context and description.
 * ARM on #116: "ARMDownloader::BITS_Error ... DownloadFiles:isComplete returns error", Error Condition 140300.
 * Usage: bitsget.exe URL C:\local\file   Build: x86_64-w64-mingw32-gcc -O2 -o bitsget.exe bitsget.c -lole32 -luuid */
#define COBJMACROS
#include <initguid.h>
#include <windows.h>
#include <bits.h>
#include <stdio.h>

static const char *state_name( BG_JOB_STATE s )
{
    static const char *n[] = { "QUEUED", "CONNECTING", "TRANSFERRING", "SUSPENDED", "ERROR", "TRANSIENT_ERROR",
                               "TRANSFERRED", "ACKNOWLEDGED", "CANCELLED" };
    return s <= BG_JOB_STATE_CANCELLED ? n[s] : "?";
}

int wmain( int argc, WCHAR **argv )
{
    IBackgroundCopyManager *mgr; IBackgroundCopyJob *job; GUID id; HRESULT hr; BG_JOB_STATE st, last = -1;
    BG_JOB_PROGRESS pr; int i;
    if (argc < 3) { printf( "usage: bitsget URL localfile\n" ); return 2; }
    CoInitializeEx( NULL, COINIT_MULTITHREADED );
    hr = CoCreateInstance( &CLSID_BackgroundCopyManager, NULL, CLSCTX_LOCAL_SERVER, &IID_IBackgroundCopyManager, (void **)&mgr );
    printf( "CoCreateInstance %#lx\n", hr ); if (FAILED(hr)) return 1;
    hr = IBackgroundCopyManager_CreateJob( mgr, L"bitsget", BG_JOB_TYPE_DOWNLOAD, &id, &job ); printf( "CreateJob %#lx\n", hr );
    if (FAILED(hr)) return 1;
    hr = IBackgroundCopyJob_AddFile( job, argv[1], argv[2] ); printf( "AddFile %#lx\n", hr );
    hr = IBackgroundCopyJob_SetPriority( job, BG_JOB_PRIORITY_FOREGROUND ); printf( "SetPriority %#lx\n", hr );
    hr = IBackgroundCopyJob_Resume( job ); printf( "Resume %#lx\n", hr );
    for (i = 0; i < 1200; i++)
    {
        IBackgroundCopyJob_GetState( job, &st );
        IBackgroundCopyJob_GetProgress( job, &pr );
        if (st != last) { printf( "%5.1f s state %s, %I64u / %I64d bytes\n", i / 10.0, state_name( st ), pr.BytesTransferred, (LONGLONG)pr.BytesTotal ); last = st; }
        if (st == BG_JOB_STATE_TRANSFERRED) { hr = IBackgroundCopyJob_Complete( job ); printf( "Complete %#lx\n", hr ); return 0; }
        if (st == BG_JOB_STATE_ERROR || st == BG_JOB_STATE_TRANSIENT_ERROR)
        {
            IBackgroundCopyError *err; BG_ERROR_CONTEXT ctx; HRESULT code; WCHAR *desc = NULL, *ctxdesc = NULL;
            if (SUCCEEDED(IBackgroundCopyJob_GetError( job, &err )))
            {
                IBackgroundCopyError_GetError( err, &ctx, &code );
                hr = IBackgroundCopyError_GetErrorDescription( err, LANG_NEUTRAL, &desc );
                printf( "error %#lx context %d; GetErrorDescription %#lx %ls\n", code, ctx, hr, desc ? desc : L"" );
                hr = IBackgroundCopyError_GetErrorContextDescription( err, LANG_NEUTRAL, &ctxdesc );
                printf( "GetErrorContextDescription %#lx %ls\n", hr, ctxdesc ? ctxdesc : L"" );
            }
            if (st == BG_JOB_STATE_ERROR) { IBackgroundCopyJob_Cancel( job ); return 1; }
        }
        Sleep( 100 );
    }
    printf( "timeout\n" ); IBackgroundCopyJob_Cancel( job ); return 1;
}
