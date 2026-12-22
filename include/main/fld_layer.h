// fld_layer.h -- what fld_layer.c defines: the view, the layers' set-up, drawing the field's layers
// and windows, the view's motion

#ifndef MAIN_FLD_LAYER_H
#define MAIN_FLD_LAYER_H

#include "common.h"
#include "main/game_state.h"

/* The two windows of the field at fldWindows (0x14 bytes each; invented names, R7): a part of
   the map, w x h tiles from tile (tileX, tileZ), shown at (x, y) on the screen; menu_optionpage's
   OPTION_SCREEN moves the x/y of windows 1 and 2 through fldWindows[cursor[0] - 1] */
typedef struct {
    s16 tileX;                      // 0x2E, 0x19 (Fld_InitLayers); the actors' place in it
    s16 tileZ;                      // 0x17, 0x2B (Fld_PlaceActors)
    s16 w;                          // width in 16-pixel units (Fld_SetCullBounds)
    s16 h;                          // height in 16-pixel units
    s16 x;                          // 0..223 on OPTION_SCREEN
    s16 y;                          // 8..167 on OPTION_SCREEN
    s16 actorX;                     // the view's offset into it (Fld_DrawActors)
    s16 actorY;
    u8  unk_10[0x4];
} fldWindow_t;

/* A flat polyline of five points: GPU command 0x48, ended by the word 0x50005000
   (Fld_InitLayers). The SDK has no such type: its LINE_F4 has four points */
typedef struct {
    u_long  tag;
    u_char  r0, g0, b0, code;
    short   x0, y0;
    short   x1, y1;
    short   x2, y2;
    short   x3, y3;
    short   x4, y4;
    u_long  end;                    // the end word 0x50005000
} lineF5_t;

// Sets up a lineF5_t the way the SDK's setLineF4 does its type: the length word (7), command
// 0x48 and the end word. An invented name (R7) after the SDK's (Fld_InitLayers, menu_screen's
// Menu_InitScreens)
#define setLineF5( p )  ( ( p )->tag = 0x07000000, ( p )->code = 0x48, ( p )->end = 0x50005000 )

// .sbss commons this unit reaches through $gp (defined here)
extern s16              scrollBounds[4];    // the bounds of Fld_EnterRect's
                                            // rectangle, x0, z0, x1, z1 ([1].. absolute)
extern u8               fldLayerCount;      // records used in fldLayers

extern u8               bgB;                // .sbss commons: the background colour
extern u8               bgG;                // Fld_SetBgColour keeps
extern u8               bgR;

extern POLY_F4          fldWindowBoxes[2][2];  // per fldWindows window, per frame buffer
extern lineF5_t         fldWindowLines[2][2];  // the outline of each fldWindows window, per frame
                                            // buffer
extern fldLayer_t       fldLayers[2];       // the .bss of the records is not split yet
extern fldWindow_t      fldWindows[];
extern fldBorder_t      layerBorders[2];    // per fldLayers record

// per fldLayers record and frame buffer ([layer][buf]): counts of the layer drawing
// (Fld_DrawLayer, Fld_DrawLayerGlow, Fld_DrawWorldLayer); Fld_PlaceWindowGrid clears layer 1's
// (invented names, R7; owners open: rest_bss)
extern s32              layerQuadCounts[2][2];
extern s32              layerTileCounts[2][2];
// layerGlowCounts: fld_layer's layer counts. The dead battle functions btl_main Btl_InitLayerPrims
// and btl_draw Btl_AddLayer were compiled against another declaration, a pointer (decision I in
// AGENTS.md): those two units define LAYER_GLOW_COUNTS_AS_POINTER and declare it themselves
#ifndef LAYER_GLOW_COUNTS_AS_POINTER
extern s32              layerGlowCounts[2][2];
#endif
extern s32              layerUpperCounts[2][2];
// per layer and frame buffer: where the layer's primitives start in the pools; [i + 1] is
// layer i's layerTileCounts, layerUpperCounts, layerGlowCounts after its last full draw
// (Fld_UpdateLayers)
extern s32              layerTileStarts[3][2];
extern s32              layerUpperStarts[3][2];
extern s32              layerGlowStarts[3][2];

// the layers' primitive pools, per frame buffer and layer, and their flags (also fld_encounter,
// btl_main, btl_draw). guess: [buf][layer][n]. Fld_InitLayerPrims sets them up per layer, but the
// draws index a layer from its start in the buffer (layerTileStarts, layerGlowStarts,
// layerUpperStarts; layer 1 starts where layer 0 ends), as [buf][0][start + k]; [2][630] is
// byte-identical for every user (lane main-11)
extern POLY_FT4         layerTilePrims[2][2][315];
extern u8               layerTileFlags[2][2][315];
extern POLY_FT4         layerGlowPrims[2][2][315];  // semi-transparent
extern u8               layerGlowFlags[2][2][315];
extern POLY_FT4         layerUpperPrims[2][2][196];
extern u8               layerUpperFlags[2][2][196];
extern fldLayerGrid_t   layerGrids[2];      // the layers' grid points (fldLayer_t.unk_38)
extern DVECTOR          layerPoints[2][353];    // their screen points (fldLayer_t.unk_3C)

extern u8               layerTileSize;      // .sbss common: 15 while the view moves, else 16
                                            // (Fld_UpdateLayers)
extern view_t           fldView;            // the view main hands to Gfx_SetView (sys_main)
extern s16              gridCols;           // .sbss commons: the layer grid's columns,
extern s16              gridRows;           // its rows - 1
extern s16              viewRows;           // and the period of Fld_ProjectLayer's wave

//
// fld_layer.c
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

/* ===== Drawing the layer tiles ===== */
void Fld_DrawLayer( fldLayer_t *rec, s32 buf, u32 n );  // n: the layer, or 1, 2 for the
                                                        // fldWindows windows
void Fld_DrawLayerGlow( fldLayer_t *rec, s32 buf, u32 n );
void Fld_DrawWorldLayer( fldLayer_t *rec, s32 buf, s32 n );

/* ===== The layer grid, the windows and the layers' frame ===== */
void Fld_ProjectLayer( fldLayer_t *rec, s32 index );    // index: the record's index (unused)
void Fld_RedrawWindows( fldLayer_t *rec );
void Fld_PlaceWindowGrid( fldLayer_t *rec, s32 buf );
void Fld_PlaceWindows( void );
s32  Fld_UpdateLayers( s32 arg0 );
void Fld_AddWindow( u_long *ot, u_long *ots, s32 buf, s32 i );
void Fld_AddLayers( u_long **ot, s32 buf );

/* ===== The view's motion ===== */
void Fld_StepViewMotion( void );

#endif /* MAIN_FLD_LAYER_H */
