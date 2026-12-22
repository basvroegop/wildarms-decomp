// gfx_screen.h -- what gfx_screen.c defines: the screen's set-up, its draw and display
// environments, the cull bounds and the GTE screen offset (invented names, R7)

#ifndef MAIN_GFX_SCREEN_H
#define MAIN_GFX_SCREEN_H

#include "common.h"

/* ===== The screen's environments ===== */

// The draw and display environments of one frame buffer (Gfx_InitScreen): buffer 0 is drawn at
// y 0 while the display shows buffer 1, and the other way round
typedef struct {
    DRAWENV draw;
    DISPENV disp;
} frameEnv_t;

// read only by this unit's C so far (owners open: .bss commons)
extern frameEnv_t       frameEnvs[2];       // by frame buffer (Gfx_PutEnvs)
// One 12-byte object (user decision, 2026-12-07): main() keeps &displayState.buffer in a register
// across its frame loop, which GCC 2.7 does only for an object larger than small data. guess: the
// grouping's name
typedef struct {
    s32 mask;       // the display mask (SetDispMask), applied by Gfx_PutEnvs
    s32 shownMask;  // the display mask last applied
    s32 buffer;     // the frame buffer drawn into, 0 or 1
} displayState_t;
extern displayState_t   displayState;
extern s32              nextOtMask;         // otMask (sys_main.h) of the next frame
extern volatile s32     vsyncMode;         // VSync mode of the main loop; volatile: see below
// volatile: re-read after its own store (Btl_SetVSyncMode), reloaded on each pass of a wait loop
// (Btl_DrawAnimObjs), stored ahead of the volatile frameStep (Gfx_InitScreen)

/* ===== The view, its cull bounds, the menu screens' stack ===== */

// The field view's size in pixels (fld_script's Fld_SetViewSize: FLD_VIEW_COLS x FLD_VIEW_ROWS
// tiles, 320 x 224, or FLD_VIEW_COLS_LARGE x FLD_VIEW_ROWS_LARGE, 400 x 320). The camera keeps the
// party leader at its centre: a layer's scroll is the leader's place less half of it
// (Fld_PlaceLayer), and every place is drawn at its offset from the centre, place - scroll - viewW
// / 2, times the scale scaleX in x (sys_main.h) and scaleY in y (fld_effect's Fld_PlaceAnim).
// Fld_ScrollView (fld_player) keeps the view inside the rectangle's bounds scrollBounds by it, and
// Fld_EnterRect makes those bounds at least this big. fld_layerinit, fld_layer and gfx_fade
// read both signed
extern s16              viewW;              // width
extern s16              viewH;              // height
// The cull bounds (Fld_SetCullBounds): the view's edges around its centre, 32 pixels out (64 at the
// bottom), and the same for the two fldWindows windows. fld_actorstate's Fld_ActorWander stops one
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
extern s16              screenDepth;        // the menu screens open, indexes screenStack
                                            // (btl_uppereffect)
extern s32              screenStack[];      // the menu screen ids (MSCREEN_*) by depth, from 1
                                            // (Menu_EnterScreen); 13: the geometry offset is not
                                            // shaken
extern s16              projDist;           // GTE projection distance (Fld_SetViewSize: 0x200, the
                                            // large layout 0x80; Gfx_SetScreenOffset)

/* ===== gfx_screen.c ===== */

void    Gfx_SetClearColour( u8 r, u8 g, u8 b );
void    func_80022980( s32 arg0 );          // sets D_800D2EFC, which nothing reads
void    Gfx_InitScreen( void );
void    Fld_SetCullBounds( void );
void    Gfx_SetScreenOffset( void );
void    Gfx_UpdateDrawArea( s32 frame );    // frame: the frame buffer
void    Gfx_PutEnvs( u_long *ot, s32 frame );

#endif /* MAIN_GFX_SCREEN_H */
