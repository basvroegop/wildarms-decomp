// fld_layer.h -- what fld_layer.c defines, and the records only it is known to own: the field's
// windows, the screen fade, the quad lists and the mouse cursor

#ifndef MAIN_FLD_LAYER_H
#define MAIN_FLD_LAYER_H

#include "common.h"
#include "main/game_state.h"
#include "main/btl_local.h"

/* Whether bits has either button of action i of padActionMasks (invented name, R7) */
#define PAD_IN( bits, i )   ( ( bits ) & padActionMasks[i][0] || ( bits ) & padActionMasks[i][1] )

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

/* The screen fade at screenFade (Gfx_StartFade, Gfx_SetFade; used by sys_main, fld_player,
   fld_script and the map programs; invented names, R7) */
struct screenFade_t {
    s16     mode;                   // 0: off; 1 up, 2 down, 0x101/0x201 either way; + 0x80
                                    // once held at the target (Gfx_RunFades, Gfx_IsFading)
    s16     abr;                    // the blend mode of its tpage
    s16     speed;                  // the step per frame
    s16     r;                      // the colour and its target
    s16     rTo;
    s16     g;
    s16     gTo;
    s16     b;
    s16     bTo;
    u8      unk_12[0x2];
    TILE    tiles[2];               // per frame buffer (Gfx_InitFade)
    DR_MODE modes[2];               // its blend mode abr, per frame buffer (Gfx_RunFades)
};

/* A resource of four sections (Fld_InitAnim): their offsets from data, then the data (invented
   names, R7) */
typedef struct {
    s32 offsets[4];
    u8  data[1];
} animRes_t;

/* A quadLists entry: one textured quad per frame buffer (invented names, R7) */
typedef struct {
    POLY_FT4    poly[2];
} quadPair_t;

/* The two 0x5404-byte quad lists at quadLists (invented names, R7): the quads of the frame's
   animations (Fld_RunAnim, Fld_QueueItemIcon; btl_draw's battle models use list 0, btl_main list
   1), linked into main()'s OTs by Fld_AddQuadLists */
typedef struct {
    u16         count;              // quads used (Fld_AddQuadLists reads it unsigned)
    s16         used;               // Fld_InitQuadLists sets 1
    quadPair_t  quads[256];
    s32         depths[256];        // each quad's depth (Fld_QueueItemIcon); signed (Fld_RunAnim)
} quadList_t;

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
// 0x48 and the end word. An invented name (R7) after the SDK's (Fld_InitLayers, btl_uppereffect's
// Menu_InitScreens)
#define setLineF5( p )  ( ( p )->tag = 0x07000000, ( p )->code = 0x48, ( p )->end = 0x50005000 )

/* The mouse cursor's primitives at mouseCursor, one set per frame buffer (invented names, R7) */
typedef struct {
    SPRT                sprt;       // the cursor (Gfx_AddMouseCursor)
    u8                  unk_14[0x17C];
    DR_MODE             mode;       // the cursor's draw mode (Sys_InitMouse)
    u8                  unk_19C[0xC];
} mouseCursor_t;

extern s32              padActionMasks[20][2];  // .data: two button masks per action
                                                // (menu_controller); the mouse's at [16], [17] set
                                                // [18][0], [19][0]
extern u8               repeatActions[6];   // .data: the padActionMasks entries that repeat
                                            // (Sys_PressedButtons)
extern s16              repeatCounts[10];   // .data: their hold counters
extern DVECTOR          iconCorners[4];     // .data: the corners of an item icon
                                            // (Fld_QueueItemIcon)
extern char             ut0FileName[];      // .sdata: "UT0", Menu_EnterOverlayScreen's directory
extern void             **syBuffer;         // .sdata: the fixed buffers of Sys_GetResource
                                            // (named after what it puts in them, R7)
extern u8               *vabBodyBuffer;
extern void             **pcBuffer;
extern u8               *newGameBuffer;
extern u8               *vabHeadBuffer;
extern u8               *seqBuffer;
extern u8               *mapDataBuffer;
extern void             **mapImagesBuffer;
extern u8               *mapSoundsBuffer;
extern u8               *mapCellsBuffer;
extern void             **chBuffer;
extern u8               *utBuffer;
extern s32              resetHeld[2];       // .sdata: frames the reset buttons are held (only
                                            // [0] is used)
extern s16              scrollBounds[4];    // .sbss common: the bounds of Fld_EnterRect's
                                            // rectangle, x0, z0, x1, z1 ([1].. absolute)
extern void             *lastResource;      // .sbss commons: the last result of Sys_GetResource,
extern s32              mapImagesEnd;       // the entry of mapImagesBuffer after the map's images
                                            // (Fld_LoadMapImages: the images loaded + 6),
extern s32              lastMapResource;    // and the last 400..499 resource and its entry
extern s32              lastMapResourceEntry;
extern u8               fldLayerCount;      // .sbss common: records used in fldLayers
extern s32              padActions;         // .sbss common: the game's action bits of the frame
                                            // (Sys_ReadPads; -1: reset)
extern s32              padActionsCopy;     // .sbss common: Sys_ReadPads copies padActions
extern u8               bgB;                // .sbss commons: the background colour
extern u8               layerTileSize;      // Fld_SetBgColour keeps; layerTileSize: 15 while the
extern u8               bgG;                // view moves, else 16 (Fld_UpdateLayers)
extern u8               bgR;
extern u8               placeNameRise;      // .sbss common: the rise of the place name
                                            // (Fld_DrawPlaceName)
// grappleRope: fld_effect was compiled against another declaration, a larger object (decision R in
// AGENTS.md): that unit defines GRAPPLE_ROPE_AS_ARRAY and declares it itself
#ifndef GRAPPLE_ROPE_AS_ARRAY
extern RECT             grappleRope;        // .sbss common: the Grapple's rope, from (x, y) to
                                            // (w, h): Fld_EffectGrapple (fld_effect) sets 0, 0,
                                            // grappleReachX, grappleReachZ; Fld_RunAnim draws it
#endif
extern quadList_t       quadLists[2];
extern LINE_F2          ropeLines[2][2];    // per quad list and frame buffer: the rope
                                            // (Fld_InitQuadLists, Fld_RunAnim)
extern DR_AREA          quadAreas[2][256];  // per frame buffer (Fld_AddQuadLists); guess: 256
extern POLY_F4          fldWindowBoxes[2][2];  // per fldWindows window, per frame buffer
extern lineF5_t         fldWindowLines[2][2];  // the outline of each fldWindows window, per frame
                                            // buffer
extern DR_AREA          screenAreaPrims[2];  // Gfx_AddScreenArea
extern screenFade_t     screenFade;
extern fldLayer_t       fldLayers[2];       // the .bss of the records is not split yet
extern DR_AREA          drawAreaPrims[2];   // the draw areas of Gfx_AddDrawArea, per frame buffer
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

// read only by this unit's C so far (owners open)
extern u32              padHeld;            // the buttons held (Sys_ReadPads)
extern u32              padHeldLast;        // last frame's padHeld
extern s32              padReleased;        // Sys_ReleasedButtons of them
extern s32              padHookResult;      // Sys_PadHook of the buttons pressed
extern s32              padHookHeld;
extern s16              placeNameW;         // the place name's width (Fld_DrawPlaceName)
extern SPRT             placeNameSprts[2];  // the place name, per frame buffer
extern DR_MODE          placeNameModes[2];
// the layers' primitive pools, per frame buffer and layer, and their flags (also btl_main,
// btl_camera). guess: [buf][layer][n]. Fld_InitLayerPrims sets them up per layer, but the draws
// index a layer from its start in the buffer (layerTileStarts, layerGlowStarts, layerUpperStarts;
// layer 1 starts where layer 0 ends), as [buf][0][start + k]; [2][630] is byte-identical for every
// user (lane main-11)
extern POLY_FT4         layerTilePrims[2][2][315];
extern u8               layerTileFlags[2][2][315];
extern POLY_FT4         layerGlowPrims[2][2][315];  // semi-transparent
extern u8               layerGlowFlags[2][2][315];
extern POLY_FT4         layerUpperPrims[2][2][196];
extern u8               layerUpperFlags[2][2][196];
extern fldLayerGrid_t   layerGrids[2];      // the layers' grid points (fldLayer_t.unk_38)
extern DVECTOR          layerPoints[2][353];    // their screen points (fldLayer_t.unk_3C)
extern mouseCursor_t    mouseCursor[2];     // .bss: per frame buffer
extern view_t           fldView;            // the view main hands to Gfx_SetView (sys_main)
extern s16              gridCols;           // .sbss commons: the layer grid's columns,
extern s16              gridRows;           // its rows - 1
extern s16              viewRows;           // and the period of Fld_ProjectLayer's wave

//
// fld_layer.c
//

/* ===== Resuming the field, another program and the resources ===== */
void  Fld_ReloadMap( void );
void  Sys_LoadUtBin( s32 flag, s32 which );
void  Fld_Resume( s32 flag );               // flag: RUNF_BATTLE or RUNF_SCREEN
void  Sys_SeekStream( void );
void  Sys_ExecOpening( void );              // starts with ResetGraph and StopRCnt (main,
                                            // fld_script, menu_party)
void  Menu_EnterOverlayScreen( s32 arg0, s32 arg1, s32 arg2 );
void *Sys_GetResource( s32 id );
void *Sys_GetDevBuffer( s32 id );

/* ===== The controllers and the mouse ===== */
void Sys_InitPads( void );
void Sys_StopPads( void );
void Sys_InitMouse( void );
s32  Sys_ReleasedButtons( s32 a, s32 b );
s32  Sys_PressedButtons( s32 cur, s32 prev );
s32  Sys_PadHook( u32 pressed );
s32  Sys_ReadPads( void );                  // reads the controllers; returns padActions (-1:
                                            // reset), falling off the end (main tests it)
s32  Sys_GetPadActions( void );
s32  Sys_GetPadActionsCopy( void );                 // padActionsCopy
void Gfx_AddMouseCursor( u_long *ot, s32 i );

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

/* ===== The quad lists and the animations ===== */
void Fld_InitQuadLists( void );
void Fld_ResetLayerCounts( void );
void Fld_ResetAnim( fldAnim_t *rec );
void Fld_InitAnim( fldAnim_t *rec, s32 id, s32 arg2, s32 arg3, s32 flags, s32 arg5 );
void Fld_ClearQuadLists( void );
s32  Fld_PlaceQuad( POLY_FT4 *p, DVECTOR *xy, s32 x, s32 y, s32 z, s32 dy, s32 project,
                    view_t *view );
s32  Fld_PlaceLine( LINE_F2 *p, DVECTOR *xy, s32 x, s32 y, s32 z, s32 dy, s32 project,
                    view_t *view );
void Fld_QueueItemIcon( fldAnim_t *anim, s32 n, s32 dy, s32 project, view_t *view );
s32  Fld_RunAnim( fldAnim_t *anim, s32 y, s32 fixedDepth, view_t *view );  // 1 when loops runs out
                                                                    // (or the hold is 0x8000)
void Fld_AddQuadLists( u_long **ot, s32 buf );  // main()'s OTs (sys_main.h)

/* ===== The fades ===== */
void Gfx_InitFade( void );
void Gfx_StartFade( s32 mode );
void Gfx_SetFade( s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6,
                  s32 arg7 );
s32  Gfx_IsFading( void );
void Gfx_RunFades( u_long *ot, s32 buf );

/* ===== The draw areas ===== */
void Gfx_ClipToScreen( RECT *r );
void Gfx_AddDrawArea( u_long *ot, s32 i );
void Gfx_AddScreenArea( u_long *ot, s32 i );

/* ===== The place name ===== */
void Fld_DrawPlaceName( u_long *ot, s32 buf );

#endif /* MAIN_FLD_LAYER_H */
