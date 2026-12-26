/* A slider that gets the mouse capture together with the focus, as Lightroom Classic's sliders do (patch 0341).
 * Its subclass calls SetCapture after every WM_SETFOCUS. The slider must let go of it: before the next click, so that the
 * click reaches the control under the pointer, and at the latest when the button goes up. A drag must keep it.
 * Prints FAIL lines and a count.
 * x86_64-w64-mingw32-gcc -O2 -o slidercap.exe slidercap.c -lcomctl32 -luser32 */
#define _WIN32_WINNT 0x0601
#include <windows.h>
#include <commctrl.h>
#include <stdio.h>

static WNDPROC old_proc;
static int failures;

static LRESULT CALLBACK slider_proc( HWND hwnd, UINT msg, WPARAM wp, LPARAM lp )
{
    LRESULT ret = CallWindowProcW( old_proc, hwnd, msg, wp, lp );

    if (msg == WM_SETFOCUS) SetCapture( hwnd );
    return ret;
}

static void check( const char *what, HWND got, HWND expect )
{
    printf( "%s: capture %s%s\n", what, got ? "held" : "free", got == expect ? "" : "  FAIL" );
    if (got != expect) failures++;
}

static void pump(void)
{
    DWORD end = GetTickCount() + 200;
    MSG msg;

    while (GetTickCount() < end)
    {
        while (PeekMessageW( &msg, 0, 0, 0, PM_REMOVE )) DispatchMessageW( &msg );
        Sleep( 10 );
    }
}

int main(void)
{
    INITCOMMONCONTROLSEX icc = { sizeof(icc), ICC_BAR_CLASSES };
    HWND win, slider, button;
    RECT thumb;
    LPARAM pos;

    InitCommonControlsEx( &icc );
    win = CreateWindowW( L"Static", L"slidercap", WS_OVERLAPPEDWINDOW | WS_VISIBLE, 40, 40, 400, 200, 0, 0, 0, 0 );
    slider = CreateWindowW( TRACKBAR_CLASSW, L"", WS_CHILD | WS_VISIBLE, 10, 10, 200, 40, win, 0, 0, 0 );
    button = CreateWindowW( L"Button", L"Button", WS_CHILD | WS_VISIBLE, 10, 80, 100, 30, win, 0, 0, 0 );
    old_proc = (WNDPROC)SetWindowLongPtrW( slider, GWLP_WNDPROC, (LONG_PTR)slider_proc );
    SetFocus( button );
    pump();

    SetFocus( slider );
    pump();
    check( "focus without a click", GetCapture(), 0 );

    /* a click outside of the slider with its value at the minimum: no drag and no page step */
    SetCapture( slider );
    pos = MAKELPARAM( (WORD)-50, (WORD)-20 );
    SendMessageW( slider, WM_LBUTTONDOWN, MK_LBUTTON, pos );
    SendMessageW( slider, WM_LBUTTONUP, 0, pos );
    check( "click outside", GetCapture(), 0 );

    SendMessageW( slider, TBM_GETTHUMBRECT, 0, (LPARAM)&thumb );
    pos = MAKELPARAM( (thumb.left + thumb.right) / 2, (thumb.top + thumb.bottom) / 2 );
    SetFocus( button );
    pump();
    SendMessageW( slider, WM_LBUTTONDOWN, MK_LBUTTON, pos );
    pump();
    check( "button down on the thumb", GetCapture(), slider );
    SendMessageW( slider, WM_LBUTTONUP, 0, pos );
    check( "button up", GetCapture(), 0 );

    printf( "%d failures\n", failures );
    return failures;
}
