// 6491C.h -- what 6491C.c defines

#ifndef MAIN_6491C_H
#define MAIN_6491C_H

#include "common.h"
#include "main/btl_local.h"

// this unit's .data (still asm): the battle state handlers, by ctx->state (62670's, and 5BA18's
// Btl_StateStart first)
extern s32 (*btlStateHandlers[BTL_STATE_COUNT])( btlCtx_t *ctx );  // by BTL_STATE_*

// the bodies of the TMD packets Btl_DrawTmd draws, after their header word
// (UnkTmdHdr_8006C864); the member names are those of the PsyQ libgs TMD_P_TNF3 and TMD_P_NF3
typedef struct {
    u_char  tu0, tv0;
    u_short clut;
    u_char  tu1, tv1;
    u_short tpage;
    u_char  tu2, tv2;
    u_short p;
    u_char  r0, g0, b0, p0;
    u_short v0, v1;
    u_short v2, p1;
} UnkTmdTNF3_80077180;                  /* mode 0x25: textured, flat, not lit */

typedef struct {
    u_char  r0, g0, b0, code;
    u_short v0, v1;
    u_short v2, p;
} UnkTmdNF3_80077180;                   /* mode 0x21: flat, not lit */

//
// 6491C.c
//
// the battle states
s32  Btl_RunState( s32 state, btlCtx_t *ctx );
// the models' animation scripts
void Btl_AnimateObj( s32 id, btlCtx_t *ctx );
void Btl_PosePartAt( btlObj_t *obj, s32 idx, s32 flags, btlObjAnim_t *anim );
void Btl_PosePart( btlObj_t *obj, s32 idx, s32 flags, s16 *data );
void func_80076104( btlObj_t *obj, s32 idx, s32 flags );          // empty: command 9
void Btl_ComposePart( btlObj_t *obj, s32 idx );
// the animated sprites: a btlAnimObjs record's model (its unk_50), its quads, in two passes
// (Btl_DrawAnimObjs)
void Btl_StepQuadAnim( btlQuadAnim_t *mdl, s32 buf, s32 pass, s32 flags );
void Btl_DrawQuadAnim( unk800E1140_t *dst, btlQuadAnim_t *mdl, u_long *ot, s32 buf, s32 layer );
// the meshes: model, shadow and field
void Btl_DrawMesh( btlMesh_t *tex, s32 id, u_long *ot, s32 flag, u8 *normals, MATRIX *work,
                    MATRIX *base, s32 flags );
void Btl_DrawShadow( btlMesh_t *tex, s32 id, u_long *ot, s32 flag, VECTOR *out,
                    view_t *view );
void Btl_MarkGroundFaces( btlMesh_t *tex );
void Btl_DrawFieldMesh( btlCtx_t *ctx, btlMesh_t *tex, u_long **ot, s32 buf, VECTOR *pos );
// the TMD models and the lines
void Btl_DrawTmd( btlModel_t *rec, POLY_FT3 **ft3, POLY_F3 **f3, u_long *ot, s32 layer );
void Btl_DrawLines( btlLineSet_t *part, LINE_G2 **cursor, btlLine_t *data,
                    u_long *ot, MATRIX *m );     // draws part's lines
// the camera, the frame's animation and the draw passes (Btl_Draw): main()'s OTs, the buffer
// and the camera of Btl_SetCamera
void Btl_SetCamera( btlCtx_t *ctx, SVECTOR *v, VECTOR *out, SVECTOR *rot );
s32  Btl_AnimateObjs( btlCtx_t *ctx );          // runs the models' animations
void Btl_DrawObjs( u_long **ot, s32 buf, SVECTOR *v, VECTOR *out );
void Btl_DrawField( u_long **ot, s32 buf, SVECTOR *v, VECTOR *out );
void Btl_DrawAnimObjs( u_long **ot, s32 buf, SVECTOR *v, VECTOR *out );
void Btl_DrawModels( u_long **ot, s32 buf, SVECTOR *v, VECTOR *out );
// the models and the line sets
void Btl_OpenModel( btlModel_t *rec, s32 id );
void Btl_SetModel( s32 idx, s32 id );
void Btl_SetModelFlags( s32 idx, s32 id, s32 flags );
void Btl_DrawLineSets( u_long **ot, s32 buf, SVECTOR *v, VECTOR *out );
void Btl_FreeLineSets( void );
btlLineSet_t *Btl_NewLineSet( s32 idx, s16 count, u8 flags, s16 arg3 );

// this unit's .data (still asm): the argument sizes of the model script's commands 1 and 10, in
// halfwords, by bits 5-7 of their second byte (Btl_AnimateObj)
extern u32 poseCmdSizes[8];
extern u32 poseAtCmdSizes[8];
// this unit's .data (still asm): per background of fieldDefs, whether models draw into the
// first OT (Btl_DrawFieldMesh)
extern u8 fieldInBack[67];

// read only by this unit's C so far (owners open: .sbss commons)
extern s32 btlLinesUsed;            // btlLines records the parts use

#endif /* MAIN_6491C_H */
