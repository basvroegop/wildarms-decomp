// 966F8.h -- what 966F8.c defines

#ifndef MAIN_966F8_H
#define MAIN_966F8_H

#include "common.h"
#include "main/menu_window.h"

extern RECT             D_800D2930;         // .sdata: the rects of the three panels
extern RECT             D_800D2938;
extern RECT             D_800D2940;
extern unkPanel_t       D_800DD468;         // .bss: three panels
extern unkPanel_t       D_800DD480;
extern unkPanel_t       D_800DD498;

// read only by this unit's C so far (owners open: .bss commons)
extern u_long           *D_800D3000;        // image data for func_800A7318 (D_80110630)
extern u_long           D_80110630[];
extern s16              D_80111AE2;

//
// 966F8.c
//
void func_800A7318( u_long *data, s16 x, s16 y, s16 w, s16 h );
void func_800A735C( u_long *data, s16 x, s16 y, s16 w, s16 h );
s32  func_800A7910( void );
void func_800A792C( void );

#endif /* MAIN_966F8_H */
