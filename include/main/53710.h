// 53710.h -- what 53710.c defines

#ifndef MAIN_53710_H
#define MAIN_53710_H

#include "common.h"

#include <stdarg.h>

// this unit's .bss: the texture page that func_800646E0 sets up
typedef struct {
    s16 unk_0;                  /* VRAM x */
    s16 unk_2;                  /* VRAM y */
    s32 unk_4;                  /* GetTPage of unk_0, unk_2 */
    s32 unk_8;                  /* u within the page */
    s32 unk_C;                  /* v within the page */
    s32 unk_10;
} UnkStruct_800DC9F8;

// this unit's .sdata
extern char *D_800D2738;        // the digits of func_80064330 and func_800643BC

// this unit's .bss
extern UnkStruct_800DC9F8 D_800DC9F8;

// read only by this unit's C so far (owners open)
extern char D_8012D730[];       // func_8006440C's one-character string (%c and unknown
                                // conversions)
extern char D_8012D744[];       // the last digit of the number buffer: func_80064330 and
                                // func_800643BC write the digits backwards from here

//
// 53710.c
//
char *func_80064330( s32 value, s16 base );
char *func_800643BC( u32 n, s16 base );
char *func_8006440C( char *dst, char *fmt, va_list ap );
void func_800646E0( s16 x, s16 y );
// 55710 calls it with no prototype in scope (its func_80066BBC passes x and y as ints, unnarrowed):
// that unit sees the old-style declaration
#ifdef FUNC_800647A0_UNPROTOTYPED
void *func_800647A0();
#else
void *func_800647A0( u16 x, s16 y, u_long *ot, void *prim, char *fmt, ... );
#endif

#endif /* MAIN_53710_H */
