// fld_layerinit.h -- what fld_layerinit.c defines: the view, the layers' set-up

#ifndef MAIN_FLD_LAYERINIT_H
#define MAIN_FLD_LAYERINIT_H

#include "common.h"
#include "main/game_state.h"

// .sbss commons this unit and fld_layer reach through $gp (defined in both)
extern s16              scrollBounds[4];    // the bounds of Fld_EnterRect's
                                            // rectangle, x0, z0, x1, z1 ([1].. absolute)
extern u8               fldLayerCount;      // records used in fldLayers

extern u8               bgB;                // .sbss commons: the background colour
extern u8               bgG;                // Fld_SetBgColour keeps
extern u8               bgR;

//
// fld_layerinit.c
//

/* ===== The view ===== */
void Gfx_ResetView( view_t *view );
void Gfx_TurnView( view_t *view, s32 x, s32 y, s32 z );
void Gfx_ResetViewTurn( view_t *view );
void Gfx_MoveView( view_t *view, s32 x, s32 y, s32 z );
void Gfx_ResetViewMove( view_t *view );
s32  Gfx_IsViewMoved( view_t *view );

/* ===== The layers: colours, rectangles and set-up ===== */
void Fld_ShowLayers( s32 flags );
void Fld_SetBgColour( s32 r, s32 g, s32 b );
void Fld_ResetWindows( void );
void Fld_RedrawLayers( s32 arg0 );
s32  Fld_FindRect( s32 x, s32 z, s16 *bounds );
s32  Fld_EnterRect( s32 x, s32 z );
void Fld_SetupLayer( fldLayer_t *rec, s32 layer, s32 i );
void Fld_PlaceLayer( fldLayer_t *rec );
void Fld_InitLayerPrims( void );
void Fld_LoadLayers( void );
void Fld_InitLayers( void );
void Fld_SetLayerBorder( fldLayer_t *rec, s32 x, s32 y );

#endif /* MAIN_FLD_LAYERINIT_H */
