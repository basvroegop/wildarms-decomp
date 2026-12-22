// btl_tmd.h -- what btl_tmd.c defines: the TMD converter

#ifndef MAIN_BTL_TMD_H
#define MAIN_BTL_TMD_H

#include "common.h"
#include "main/btl_local.h"

// the header of the model data Btl_ConvertTmd writes (btlMesh_t.data; member names invented, R7:
// Btl_SetMeshTexture (btl_party) and btl_state set btlMesh_t.recs and verts from the two offsets)
typedef struct {
    u_long  id;                 /* 0x42; a TMD's own is 0x41 */
    u_long  recOffset;          /* offset of the records (after the block table) */
    u_long  vertOffset;         /* offset of the vertices */
} btlMeshHeader_t;

// The work area of Btl_ConvertTmd (type and member names invented, R7), which converts a TMD into
// the battle model data that Btl_SetMeshTexture (btl_party) reads through btlMesh_t; tmdConv points
// at it
typedef struct {
    u_long              *tmd;       /* the TMD: a 3-word header, then its object table */
    u8                  *out;       /* the model data being written */
    s16                 tpageX;     /* texture page x for Btl_TmdMoveTPage, -1 keeps the TMD's */
    s16                 tpageY;     /* texture page y */
    s16                 clutX;      /* CLUT x for Btl_TmdMoveClut, -1 keeps the TMD's */
    s16                 clutY;      /* CLUT y */
    u_long              *hdr;       /* the TMD header; word 2: the objects */
    struct TMD_STRUCT   *obj;       /* the current object (<libgs.h>) */
    u8                  *prim;      /* the current primitive's data, after its header */
    u8                  *primHdr;   /* the current primitive's header; byte 3: its mode */
    u16                 primCount;  /* primitives of all objects */
    u16                 objVerts;   /* byte offset of the current object's vertices */
    u16                 vertCount;  /* vertices of all objects */
    u16                 normCount;  /* normals of all objects */
    btlMeshHeader_t     *meshHdr;   /* the model data's header */
    u_long              *blockCursor;   /* cursor in the block table */
    btlMeshBlock_t      *block;     /* the current block */
    u8                  *rec;       /* cursor in the records */
} tmdConv_t;

extern tmdConv_t        *tmdConv;   // the work area (a .sbss common this unit reaches through $gp)

//
// btl_tmd.c (the function names are invented, R7)
//

void Btl_TmdConvBegin( void );
void Btl_TmdConvCount( void );
u16  Btl_TmdMoveTPage( u16 tpage, s16 x, s16 y );
u16  Btl_TmdMoveClut( u16 tpage, u16 clut, s16 x, s16 y );
void Btl_TmdConvF3( s32 code );
void Btl_TmdConvFT3( s32 code );
void Btl_TmdConvG3( s32 code );
void Btl_TmdConvGT3( s32 code );
void Btl_TmdConvPrims( void );
s32  Btl_ConvertTmd( u8 **normals, u_long *tmd, u8 *out, tmdConv_t *conv, s16 tpx, s16 tpy,
                     s16 clutx, s16 cluty );

#endif /* MAIN_BTL_TMD_H */
