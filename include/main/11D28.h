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
// volatile: re-read after its own store (Btl_SetVSyncMode), reloaded on each pass of a wait loop
// (Btl_DrawAnimObjs), stored ahead of the volatile D_800D300C (func_8002298C)
// The field view's size in pixels (33EE8's Fld_SetViewSize: FLD_VIEW_COLS x FLD_VIEW_ROWS tiles,
// 320 x 224, or FLD_VIEW_COLS_LARGE x FLD_VIEW_ROWS_LARGE, 400 x 320). The camera keeps the party
// leader at its centre: a layer's scroll is the leader's place less half of it (Fld_PlaceLayer),
// and every place is drawn at its offset from the centre, place - scroll - viewW / 2, times
// the scale scaleX in x (10770.h) and scaleY in y (2D704's Fld_PlaceAnim). Fld_ScrollView
// (1EEF4) keeps the view inside the rectangle's bounds scrollBounds by it, and Fld_EnterRect makes
// those bounds at least this big. 13CAC reads both signed
extern s16              viewW;              // width
extern s16              viewH;              // height
// The cull bounds (Fld_SetCullBounds): the view's edges around its centre, 32 pixels out (64 at
// the bottom), and the same for the two fldWindows windows. 281D4's Fld_ActorWander stops an actor
// that would wander out of them, and its actor loop Fld_UpdateActors tests the actors against them
extern s16              cullLeft;           // the view: left
extern s16              cullRight;          // right
extern s16              cullTop;            // top
extern s16              cullBottom;         // bottom
extern s16              cullWin0Left;       // window 0: left
extern s16              cullWin0Right;      // right
extern s16              cullWin0Top;        // top
extern s16              cullWin0Bottom;     // bottom
extern s16              cullWin1Left;       // window 1: left
extern s16              cullWin1Right;      // right
extern s16              cullWin1Top;        // top
extern s16              cullWin1Bottom;     // bottom
extern s16              screenDepth;        // the menu screens open, indexes screenStack (8CCB8)
extern s32              screenStack[];      // the menu screen ids (MSCREEN_*) by depth, from 1
                                            // (Menu_EnterScreen); 13: the geometry offset is not
                                            // shaken
extern s16              projDist;           // GTE projection distance (Fld_SetViewSize: 0x200, the
                                            // large layout 0x80; Gfx_SetScreenOffset)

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
