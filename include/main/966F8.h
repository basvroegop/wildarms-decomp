// 966F8.h -- what 966F8.c defines

#ifndef MAIN_966F8_H
#define MAIN_966F8_H

#include "common.h"
#include "main/menu_window.h"

// a sprite of the name screen: its place and size and its texture offset (placeholder name, R7)
typedef struct {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
    s16 u;
    s16 v;
} UnkSprite_800A7998;

extern RECT             D_800CAC84[6];      // .data: the six buttons under the letters
extern UnkSprite_800A7998 D_800CACB4[6];    // .data (asm still): the buttons' sprites
extern s16              D_800CACFC[6];      // .data (asm still): per button, the letter column
                                            // above it (func_800A8224 uses 3..5)
extern RECT             D_800D2930;         // .sdata: the rects of the three panels
extern RECT             D_800D2938;
extern RECT             D_800D2940;         // set up by func_800A7D28
extern char             D_800D2948[];       // "%10s" and " " of the asm functions
extern char             D_800D2950[];
extern s16              D_800D2B30;         // .sbss
extern s16              D_800D2B34;         // the name's length without trailing spaces
extern s16              D_800D2B38;
extern s16              D_800D2B3C;
extern s16              D_800D2B40;         // the name's type (func_800A7D28)
extern s16              D_800D2B44;         // the name's id
extern s16              D_800D2B48;
extern s16              D_800D2B4C;
extern menuPanel_t       D_800DD468;         // .bss: three panels
extern menuPanel_t       D_800DD480;
extern menuPanel_t       D_800DD498;
extern char             D_800DD4B0[0x18];   // .bss: the name, padded with spaces

// read only by this unit's C so far (owners open: .bss commons)
extern u_long           *D_800D3000;        // image data for func_800A7318 (D_80110630)
extern u_long           D_80110630[];
extern s16              D_80111AE2;
extern s32              D_80104570[40];     // copied from D_80110630 by func_800A73A0
extern char             D_800193FC[];       // shared .rodata: the name screen's letters, 15 a row

//
// 966F8.c
//
void func_800A73A0( void );
// RULE-EXCEPTION: R25, func_800A7318 and func_800A735C (u_long *data, s16 x, s16 y, s16 w, s16 h)
// have no declaration: ut0 passes halfwords and computed ints into their s16 parameters
// unextended, in 12 functions, which is a call with no prototype in scope. 966F8's own calls
// follow the definitions. (An empty parameter list cannot stand here: it conflicts with the
// s16 parameters of the definitions.)
s32  func_800A7910( void );
void func_800A792C( void );
void func_800A7998( u_long *ot, s32 buf );
void func_800A7D28( u8 type, u8 id );
void func_800A7FA0( void );
void func_800A8224( s32 pad );

#endif /* MAIN_966F8_H */
