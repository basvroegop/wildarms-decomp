// sys_print.h -- what sys_print.c defines: the printer (number and format conversion, the debug
// text)

#ifndef MAIN_SYS_PRINT_H
#define MAIN_SYS_PRINT_H

#include "common.h"

#include <stdarg.h>

// this unit's .bss: the font's texture page that Sys_SetFontPage sets up (invented names, R7)
typedef struct {
    s16 x;                      /* VRAM x */
    s16 y;                      /* VRAM y */
    s32 tpage;                  /* GetTPage of x, y */
    s32 u;                      /* u within the page */
    s32 v;                      /* v within the page */
    s32 unk_10;
} fontPage_t;

// this unit's .sdata
extern char *hexDigits;         // the digits of Sys_IntToStr and Sys_UIntToStr

// this unit's .bss
extern fontPage_t fontPage;

// read only by this unit's C so far (owners open)
extern char charStr[];          // Sys_VSprintf's one-character string (%c and unknown
                                // conversions)
extern char numBufEnd[];        // the last digit of the number buffer: Sys_IntToStr and
                                // Sys_UIntToStr write the digits backwards from here

//
// sys_print.c
//
char *Sys_IntToStr( s32 value, s16 base );
char *Sys_UIntToStr( u32 n, s16 base );
char *Sys_VSprintf( char *dst, char *fmt, va_list ap );
void Sys_SetFontPage( s16 x, s16 y );
// sys_meter calls it with no prototype in scope (its Fld_DrawModeChars passes x and y as ints,
// unnarrowed): that unit sees the old-style declaration
#ifdef FUNC_800647A0_UNPROTOTYPED
void *Sys_Print();
#else
void *Sys_Print( u16 x, s16 y, u_long *ot, void *prim, char *fmt, ... );
#endif

#endif /* MAIN_SYS_PRINT_H */
