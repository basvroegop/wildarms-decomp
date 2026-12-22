// 9E058.h -- what 9E058.c defines

#ifndef MAIN_9E058_H
#define MAIN_9E058_H

#include "common.h"

extern s16  D_800CAD14[6];          // .data: the entries shown, indexes padActionMasks
extern s32  D_800CAD20[6][2];       // .data: their default masks
extern RECT D_800CAD50[12];         // .data (asm still): per bit number - 1, the button's glyph
                                    // (texture x, y and size)
extern RECT D_800CADB0[8];          // .data (asm still): per row, the cursor box (column 0)
extern RECT screenPanelRect;             // .sdata: the panel's rect
extern s16  D_800D2B80;             // .sbss
extern s16  D_800D2B84;             // .sbss: the row, 0..7 (8 on opening)
extern s32  D_800DD5D0[6][2];       // .bss: bit numbers of the padActionMasks masks

// read only by this unit's C so far (owners open: the shared .rodata, an .sbss common)
extern char *D_80019A08[13];        // the panel's texts: the title, the six entries' names, the
                                    // two row labels, the frame's two halves, the two headings
extern u32  padPressed;             // the buttons pressed (one bit each)

//
// 9E058.c
//
void func_800AEC78( u_long *ot, s32 buf );
s32  func_800AEFA8( s32 mask );
void func_800AEFD8( void );
void func_800AF0CC( void );
void func_800AF0F4( s32 pad );
void func_800AF580( u_long *ot, s32 buf );

#endif /* MAIN_9E058_H */
