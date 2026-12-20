// 11D28.h -- what 11D28.c defines: the screen set-up

#ifndef MAIN_11D28_H
#define MAIN_11D28_H

#include "common.h"

// The draw and display environments of one frame buffer, two at D_80104D20 (placeholder names,
// R7)
typedef struct {
    DRAWENV draw;
    DISPENV disp;
} unk80104D20_t;

// read only by this unit's C so far (owners open: .bss commons)
extern unk80104D20_t    D_80104D20[2];
// One 12-byte object (user decision, 2026-12-07): main() keeps &D_80104F00.unk_8 in a register across its
// frame loop, which GCC 2.7 does only for an object larger than small data. guess: the grouping's name
typedef struct {
    s32 unk_0;      // display mask, applied by func_80022EE0
    s32 unk_4;      // the display mask last applied
    s32 unk_8;      // the frame buffer drawn into, 0 or 1
} unk80104F00_t;
extern unk80104F00_t    D_80104F00;
extern s32              D_800D3014;
extern volatile s32     D_800D3024;         // VSync mode of the main loop; volatile: see below
// volatile: re-read after its own store (func_8006C638), reloaded on each pass of a wait loop
// (func_800784E4), stored ahead of the volatile D_800D300C (func_8002298C)
extern s16              D_800D3064;         // width of ? (Fld_SetCullBounds centres on it;
extern s16              D_800D3066;         // height of ? 13CAC reads both signed)
extern s16              D_800D2FE0;         // bounds around the screen centre (Fld_SetCullBounds)
extern s16              D_800D2FE2;
extern s16              D_800D2FE4;
extern s16              D_800D2FE6;
extern s16              D_800D2FE8;
extern s16              D_800D2FF0;
extern s16              D_800D2FF2;
extern s16              D_800D2FF8;
extern s16              D_800D2FFA;
extern s16              D_800D2FFC;
extern s16              D_800D2FFE;
extern s16              D_800D3008;
extern s16              D_800D2C84;         // indexes D_801136AC
extern s32              D_801136AC[];       // 13: the geometry offset is not shaken
extern s16              D_800D3068;         // GTE projection distance

//
// 11D28.c
//
void    func_80022948( u8 r, u8 g, u8 b );
void    func_80022980( s32 arg0 );
void    func_8002298C( void );
void    Fld_SetCullBounds( void );
void    Gfx_SetScreenOffset( void );
void    func_80022E0C( s32 frame );
void    func_80022EE0( u_long *ot, s32 frame );

#endif /* MAIN_11D28_H */
