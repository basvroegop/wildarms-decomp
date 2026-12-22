// fld_anim.h -- what fld_anim.c defines: the quad lists and the animations

#ifndef MAIN_FLD_ANIM_H
#define MAIN_FLD_ANIM_H

#include "common.h"
#include "main/game_state.h"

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
   animations (Fld_RunAnim, Fld_QueueItemIcon; the battle's animated sprites, btl_anim and btl_draw,
   use list 0, btl_main list 1), linked into main()'s OTs by Fld_AddQuadLists */
typedef struct {
    u16         count;              // quads used (Fld_AddQuadLists reads it unsigned)
    s16         used;               // Fld_InitQuadLists sets 1
    quadPair_t  quads[256];
    s32         depths[256];        // each quad's depth (Fld_QueueItemIcon); signed (Fld_RunAnim)
} quadList_t;

extern DVECTOR          iconCorners[4];     // .data: the corners of an item icon
                                            // (Fld_QueueItemIcon)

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

//
// fld_anim.c
//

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

#endif /* MAIN_FLD_ANIM_H */
