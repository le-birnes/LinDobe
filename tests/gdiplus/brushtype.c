/* brushtype: calls every GDI+ function for one kind of brush with brushes of all five kinds and prints what it returns, or
 * "crash". A program that mixes them up gets an error on Windows; Wine wrote to memory that isn't there.
 * Build: x86_64-w64-mingw32-gcc -O1 -Wall -o brushtype.exe brushtype.c -lgdiplus   (and i686-w64-mingw32-gcc) */
#include <windows.h>
#include <stdio.h>
#include <string.h>
typedef struct { float X, Y, Width, Height; } RectF; typedef struct { float X, Y; } PointF;
typedef struct { UINT32 v; void *cb; BOOL a, b; } Startup;
#define API(name, args) int __stdcall name args
API( GdiplusStartup, (ULONG_PTR *, Startup *, void *) ); API( GdipCreateSolidFill, (UINT, void **) ); API( GdipCreateHatchBrush, (int, UINT, UINT, void **) );
API( GdipCreateBitmapFromScan0, (int, int, int, int, void *, void **) ); API( GdipCreateTexture, (void *, int, void **) );
API( GdipCreateLineBrushFromRect, (RectF *, UINT, UINT, int, int, void **) ); API( GdipCreatePathGradient, (PointF *, int, int, void **) );
API( GdipCreateMatrix, (void **) ); API( GdipSetMatrixElements, (void *, float, float, float, float, float, float) ); API( GdipGetMatrixElements, (void *, float *) ); API( GdipDisposeImage, (void *) );
API( GdipGetSolidFillColor, (void *, UINT *) ); API( GdipSetSolidFillColor, (void *, UINT) );
API( GdipGetHatchStyle, (void *, int *) ); API( GdipGetHatchForegroundColor, (void *, UINT *) ); API( GdipGetHatchBackgroundColor, (void *, UINT *) );
API( GdipGetTextureImage, (void *, void **) ); API( GdipGetTextureTransform, (void *, void *) ); API( GdipSetTextureTransform, (void *, void *) );
API( GdipResetTextureTransform, (void *) ); API( GdipMultiplyTextureTransform, (void *, void *, int) ); API( GdipTranslateTextureTransform, (void *, float, float, int) );
API( GdipScaleTextureTransform, (void *, float, float, int) ); API( GdipRotateTextureTransform, (void *, float, int) );
API( GdipGetTextureWrapMode, (void *, int *) ); API( GdipSetTextureWrapMode, (void *, int) );
API( GdipGetLineColors, (void *, UINT *) ); API( GdipSetLineColors, (void *, UINT, UINT) ); API( GdipGetLineRect, (void *, RectF *) );
API( GdipGetLineGammaCorrection, (void *, BOOL *) ); API( GdipSetLineGammaCorrection, (void *, BOOL) ); API( GdipGetLineBlendCount, (void *, int *) );
API( GdipGetLineBlend, (void *, float *, float *, int) ); API( GdipSetLineBlend, (void *, float *, float *, int) ); API( GdipGetLinePresetBlendCount, (void *, int *) );
API( GdipGetLinePresetBlend, (void *, UINT *, float *, int) ); API( GdipSetLinePresetBlend, (void *, UINT *, float *, int) );
API( GdipSetLineSigmaBlend, (void *, float, float) ); API( GdipSetLineLinearBlend, (void *, float, float) );
API( GdipGetLineWrapMode, (void *, int *) ); API( GdipSetLineWrapMode, (void *, int) ); API( GdipGetLineTransform, (void *, void *) ); API( GdipSetLineTransform, (void *, void *) );
API( GdipResetLineTransform, (void *) ); API( GdipMultiplyLineTransform, (void *, void *, int) ); API( GdipTranslateLineTransform, (void *, float, float, int) );
API( GdipScaleLineTransform, (void *, float, float, int) ); API( GdipRotateLineTransform, (void *, float, int) );
API( GdipGetPathGradientCenterColor, (void *, UINT *) ); API( GdipSetPathGradientCenterColor, (void *, UINT) );
API( GdipGetPathGradientSurroundColorsWithCount, (void *, UINT *, int *) ); API( GdipSetPathGradientSurroundColorsWithCount, (void *, UINT *, int *) );
API( GdipGetPathGradientCenterPoint, (void *, PointF *) ); API( GdipSetPathGradientCenterPoint, (void *, PointF *) ); API( GdipGetPathGradientRect, (void *, RectF *) );
API( GdipGetPathGradientPointCount, (void *, int *) ); API( GdipGetPathGradientSurroundColorCount, (void *, int *) );
API( GdipGetPathGradientGammaCorrection, (void *, BOOL *) ); API( GdipSetPathGradientGammaCorrection, (void *, BOOL) );
API( GdipGetPathGradientBlendCount, (void *, int *) ); API( GdipGetPathGradientBlend, (void *, float *, float *, int) ); API( GdipSetPathGradientBlend, (void *, float *, float *, int) );
API( GdipGetPathGradientPresetBlendCount, (void *, int *) ); API( GdipGetPathGradientPresetBlend, (void *, UINT *, float *, int) ); API( GdipSetPathGradientPresetBlend, (void *, UINT *, float *, int) );
API( GdipSetPathGradientSigmaBlend, (void *, float, float) ); API( GdipSetPathGradientLinearBlend, (void *, float, float) );
API( GdipGetPathGradientWrapMode, (void *, int *) ); API( GdipSetPathGradientWrapMode, (void *, int) ); API( GdipGetPathGradientTransform, (void *, void *) );
API( GdipSetPathGradientTransform, (void *, void *) ); API( GdipResetPathGradientTransform, (void *) ); API( GdipMultiplyPathGradientTransform, (void *, void *, int) );
API( GdipTranslatePathGradientTransform, (void *, float, float, int) ); API( GdipScalePathGradientTransform, (void *, float, float, int) );
API( GdipRotatePathGradientTransform, (void *, float, int) ); API( GdipGetPathGradientFocusScales, (void *, float *, float *) ); API( GdipSetPathGradientFocusScales, (void *, float, float) );

static CONTEXT saved; static volatile int crashed;
static LONG CALLBACK handler( EXCEPTION_POINTERS *p )
{
    if (p->ExceptionRecord->ExceptionCode != EXCEPTION_ACCESS_VIOLATION) return EXCEPTION_CONTINUE_SEARCH;
    crashed = 1; *p->ContextRecord = saved; return EXCEPTION_CONTINUE_EXECUTION;
}
static void *make( int kind )
{
    static RectF rect = { 0, 0, 10, 10 }; static PointF points[3] = { { 0, 0 }, { 10, 0 }, { 0, 10 } };
    void *brush = NULL, *bitmap;
    switch (kind)
    {
    case 0: GdipCreateSolidFill( 0xff102030, &brush ); break;
    case 1: GdipCreateHatchBrush( 5, 0xff102030, 0xff405060, &brush ); break;
    case 2: GdipCreateBitmapFromScan0( 4, 4, 0, 0x26200a, NULL, &bitmap ); GdipCreateTexture( bitmap, 0, &brush ); GdipDisposeImage( bitmap ); break;
    case 3: GdipCreatePathGradient( points, 3, 0, &brush ); break;
    case 4: GdipCreateLineBrushFromRect( &rect, 0xff102030, 0xff405060, 0, 0, &brush ); break;
    }
    return brush;
}
static float f1[8], f2[8]; static UINT c[8]; static int n, i1; static RectF r; static PointF p; static void *m, *img;
static const char *run( int index, int kind, void *b, int *result )
{
    const char *name = NULL; int ret = -1;
    static float zero_one[2] = { 0, 1 }, half[2] = { 1, 0 };
    n = 3; i1 = 0;
    switch (index)
    {
#include "brushcalls.h"
    }
    *result = ret;
    return name;
}
#define SET(call) do { crashed = 0; RtlCaptureContext( &saved ); if (!crashed) call; else printf( " CRASH " #call " " ); } while (0)
static void GdipGetTextureWrapMode_safe( void *b, int kind, int *w )
{
    w[0] = w[1] = w[2] = -1;
    SET( GdipGetTextureWrapMode( b, &w[0] )); SET( GdipGetLineWrapMode( b, &w[1] )); SET( GdipGetPathGradientWrapMode( b, &w[2] ));
}
static void transforms( void *b, const char *kind, const char *what )
{
    void *t[3]; float e[6]; int i, st[3] = { -1, -1, -1 };
    for (i = 0; i < 3; i++) { GdipCreateMatrix( &t[i] ); GdipSetMatrixElements( t[i], 9, 9, 9, 9, 9, 9 ); }
    SET( st[0] = GdipGetTextureTransform( b, t[0] )); SET( st[1] = GdipGetLineTransform( b, t[1] )); SET( st[2] = GdipGetPathGradientTransform( b, t[2] ));
    printf( "%-8s transform %-13s", kind, what );
    for (i = 0; i < 3; i++) { GdipGetMatrixElements( t[i], e ); printf( " %d (%g %g %g %g %g %g)", st[i], e[0], e[1], e[2], e[3], e[4], e[5] ); }
    printf( "\n" );
}
#define TRANSFORM(what) transforms( b, kinds[kind], what )
int main(void)
{
    static const char *const kinds[] = { "solid", "hatch", "texture", "path", "line" };
    ULONG_PTR token; Startup s = { 1 }; int i, kind, ret = 0;
    GdiplusStartup( &token, &s, NULL ); AddVectoredExceptionHandler( 1, handler ); GdipCreateMatrix( &m );
    printf( "%-46s %8s %8s %8s %8s %8s\n", "", kinds[0], kinds[1], kinds[2], kinds[3], kinds[4] );
    for (i = 0; ; i++)
    {
        const char *name = run( i, -1, NULL, &ret ); char text[64], *e;
        if (!name) break;
        strncpy( text, name, 63 ); text[63] = 0; if ((e = strchr( text, '(' ))) *e = 0;
        printf( "%-46s", text );
        for (kind = 0; kind < 5; kind++)
        {
            void *b = make( kind );
            crashed = 0; ret = -1;
            /* with arrays the wrong kind is deadly on Windows too */
            if ((strstr( text, "Blend" ) || strstr( text, "Surround" ) || strstr( text, "TextureImage" )) &&
                kind != (strstr( text, "Line" ) ? 4 : strstr( text, "Path" ) ? 3 : 2)) { printf( " %8s", "-" ); continue; }
            RtlCaptureContext( &saved );
            if (!crashed) { run( i, kind, b, &ret ); printf( " %8d", ret ); }
            else printf( " %8s", "crash" );
            fflush( stdout );
        }
        printf( "\n" );
    }
    /* the values: what one kind of function sets is what the others read? */
    for (kind = 0; kind < 5; kind++)
    {
        void *b = make( kind ); int w[3];
        GdipGetTextureWrapMode_safe( b, kind, w ); printf( "%-8s wrap at first %d %d %d", kinds[kind], w[0], w[1], w[2] );
        SET( GdipSetTextureWrapMode( b, 2 )); GdipGetTextureWrapMode_safe( b, kind, w ); printf( ", texture 2: %d %d %d", w[0], w[1], w[2] );
        SET( GdipSetLineWrapMode( b, 1 )); GdipGetTextureWrapMode_safe( b, kind, w ); printf( ", line 1: %d %d %d", w[0], w[1], w[2] );
        SET( GdipSetPathGradientWrapMode( b, 3 )); GdipGetTextureWrapMode_safe( b, kind, w ); printf( ", path 3: %d %d %d\n", w[0], w[1], w[2] );
        b = make( kind );
        GdipSetMatrixElements( m, 2, 0, 0, 3, 4, 5 );
        TRANSFORM( "at first" ); SET( GdipSetTextureTransform( b, m )); TRANSFORM( "texture set" ); SET( GdipTranslateLineTransform( b, 1, 1, 0 )); TRANSFORM( "line moved" );
        SET( GdipScalePathGradientTransform( b, 2, 2, 0 )); TRANSFORM( "path scaled" ); SET( GdipResetTextureTransform( b )); TRANSFORM( "texture reset" );
        SET( GdipSetLineTransform( b, m )); SET( GdipRotateLineTransform( b, 30, 0 )); TRANSFORM( "line rotated" );
        SET( GdipSetLineTransform( b, m )); SET( GdipRotateTextureTransform( b, 30, 1 )); TRANSFORM( "text. rotated" );
        SET( GdipSetTextureTransform( b, m )); SET( GdipRotateLineTransform( b, 30, 1 )); TRANSFORM( "line rotated" );
        { UINT col = 0; int style = -1; b = make( kind ); SET( GdipGetSolidFillColor( b, &col )); printf( "%-8s color %08x", kinds[kind], col );
          SET( GdipSetSolidFillColor( b, 0xff778899 )); col = 0; SET( GdipGetSolidFillColor( b, &col )); printf( " set %08x", col );
          SET( GdipGetHatchStyle( b, &style )); col = 0; SET( GdipGetHatchForegroundColor( b, &col )); printf( " hatch %d %08x", style, col );
          col = 0; SET( GdipGetHatchBackgroundColor( b, &col )); printf( " %08x", col ); i1 = -1; SET( GdipGetLineGammaCorrection( b, &i1 )); printf( " gamma %d\n", i1 ); }
    }
    return 0;
}
