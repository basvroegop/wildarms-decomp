// btl_draw.h -- what btl_draw.c defines

#ifndef MAIN_BTL_DRAW_H
#define MAIN_BTL_DRAW_H

#include "common.h"
#include "main/btl_local.h"

// this unit's .data (still asm): per background of fieldDefs, whether models draw into the
// first OT (Btl_DrawFieldMesh)
extern u8 fieldInBack[67];

//
// btl_draw.c
//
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

#endif /* MAIN_BTL_DRAW_H */
