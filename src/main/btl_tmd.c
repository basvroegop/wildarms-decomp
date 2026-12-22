// btl_tmd.c -- the TMD converter: battle models out of TMDs (Btl_ConvertTmd, which nothing calls)
// Starts at file offset 0x86024 of WILDARMS.EXE; split from btl_auto.c (formerly 858BC.c) in lane
// 138. The cut is a group boundary, see reports/units.md, section 11; the file name is invented
// (R7).

#include "common.h"
#include "main/main.h"
#include <libgs.h>

tmdConv_t *tmdConv;                 /* a .sbss common: this unit reaches it through $gp */

/* ===== The TMD converter ===== */

/*
================
Btl_TmdConvBegin

Starts the conversion: the TMD's header and first object, the model data's header and block
table
================
*/
void Btl_TmdConvBegin( void )
{
    tmdConv_t *conv = tmdConv;

    conv->hdr = conv->tmd;
    conv->obj = (struct TMD_STRUCT *)( conv->tmd + 3 );
    conv->meshHdr = (btlMeshHeader_t *)conv->out;
    conv->blockCursor = (u_long *)( conv->out + 12 );
}

/*
================
Btl_TmdConvCount

Counts the TMD's primitives, vertices and normals, and sizes the block table: per object a
block count, one block per run of a primitive mode. R36: primHdr is set once per object here,
so the runs follow the mode of the object's first primitive (Btl_TmdConvPrims sets it per
primitive)
================
*/
void Btl_TmdConvCount( void )
{
    u_long  i;
    u_long  j;
    u_long  *count;
    u8      mode;

    tmdConv->primCount = 0;
    tmdConv->vertCount = 0;
    tmdConv->normCount = 0;
    for ( i = 0; i < tmdConv->hdr[2]; i++ ) {
        tmdConv->primCount += tmdConv->obj->primn;
        tmdConv->vertCount += tmdConv->obj->vern;
        tmdConv->normCount += tmdConv->obj->norn;
        tmdConv->obj++;
    }

    tmdConv->prim = (u8 *)tmdConv->obj;
    tmdConv->obj = (struct TMD_STRUCT *)( tmdConv->tmd + 3 );
    *tmdConv->blockCursor = tmdConv->hdr[2];
    tmdConv->blockCursor++;
    for ( i = 0; i < tmdConv->hdr[2]; i++ ) {
        tmdConv->primHdr = tmdConv->prim;
        count = tmdConv->blockCursor;
        *count = 0;
        tmdConv->blockCursor++;
        mode = 0xFF;
        for ( j = 0; j < tmdConv->obj->primn; j++ ) {
            if ( tmdConv->primHdr[3] != mode ) {
                ( *count )++;
                tmdConv->blockCursor++;
                mode = tmdConv->primHdr[3];
            }
            tmdConv->prim += 4;
            switch ( mode & 0xFC ) {
            case 0x20:
                tmdConv->prim += sizeof( tmdF3_t );
                break;
            case 0x24:
                tmdConv->prim += sizeof( tmdFT3_t );
                break;
            case 0x30:
                tmdConv->prim += sizeof( tmdG3_t );
                break;
            case 0x34:
                tmdConv->prim += sizeof( tmdGT3_t );
                break;
            }
        }
        tmdConv->obj++;
    }

    tmdConv->rec = (u8 *)tmdConv->blockCursor;
    tmdConv->prim = (u8 *)tmdConv->obj;
    tmdConv->obj = (struct TMD_STRUCT *)( tmdConv->tmd + 3 );
    tmdConv->blockCursor = (u_long *)( tmdConv->out + 12 );
    tmdConv->meshHdr->id = 0x42;
    tmdConv->meshHdr->recOffset = tmdConv->rec - tmdConv->out;
}

/*
================
Btl_TmdMoveTPage

tpage with its x (x & 0x3FF) / 64 and its y bit from y, each unless -1. R36: the y bit is
or-ed in as y & 0x100, not shifted down to bit 4 as getTPage does
================
*/
u16 Btl_TmdMoveTPage( u16 tpage, s16 x, s16 y )
{
    u16 ret;

    ret = tpage;
    if ( x != -1 ) {
        ret = ( tpage & 0xFFF0 ) | ( ( x & 0x3FF ) >> 6 );
    }
    if ( y != -1 ) {
        ret = ( ret & 0xFFEF ) | ( y & 0x100 );
    }
    return ret;
}

/*
================
Btl_TmdMoveClut

clut with its x (for a CLUT texture page, bits 0x180 of tpage) and its y moved to x, y as
getClut packs them, each unless -1
================
*/
u16 Btl_TmdMoveClut( u16 tpage, u16 clut, s16 x, s16 y )
{
    u16 ret;

    ret = clut;
    if ( ( tpage & 0x180 ) && x != -1 ) {
        ret = ( clut & 0xFFC0 ) | ( ( x >> 4 ) & 0x3F );
    }
    if ( y != -1 ) {
        ret = ( ret & 0x803F ) | ( y << 6 );
    }
    return ret;
}

/*
================
Btl_TmdConvF3

Writes a TMD flat triangle (mode 0x20) as a kind 0xC record: two POLY_F3 with GPU code code
and the offsets of its vertices
================
*/
void Btl_TmdConvF3( s32 code )
{
    tmdF3_t   *src = (tmdF3_t *)tmdConv->prim;
    btlMeshF3_t         *rec = (btlMeshF3_t *)tmdConv->rec;

    rec->poly[0].tag = 4 << 24;
    rec->poly[0].code = code;
    rec->poly[1].tag = 4 << 24;
    rec->poly[1].code = code;
    setRGB0( &rec->poly[0], src->r0, src->g0, src->b0 );
    setRGB0( &rec->poly[1], src->r0, src->g0, src->b0 );
    rec->vertOffsets[0] = tmdConv->objVerts + src->v0 * 8;
    rec->vertOffsets[1] = tmdConv->objVerts + src->v1 * 8;
    rec->vertOffsets[2] = tmdConv->objVerts + src->v2 * 8;
    tmdConv->prim += sizeof( tmdF3_t );
    tmdConv->rec += sizeof( btlMeshF3_t );
}

/*
================
Btl_TmdConvFT3

Writes a TMD flat textured triangle (mode 0x24) as a kind 0x8 record: two POLY_FT3 with GPU
code code, grey, with the texture page and CLUT of Btl_TmdMoveTPage and Btl_TmdMoveClut. R36: it
leaves the record's vertex offsets unwritten
================
*/
void Btl_TmdConvFT3( s32 code )
{
    tmdFT3_t  *src = (tmdFT3_t *)tmdConv->prim;
    btlMeshFT3_t        *rec = (btlMeshFT3_t *)tmdConv->rec;
    u16                 tpage;
    u16                 clut;

    rec->poly[0].tag = 7 << 24;
    rec->poly[0].code = code;
    rec->poly[1].tag = 7 << 24;
    rec->poly[1].code = code;
    tpage = Btl_TmdMoveTPage( src->tpage, tmdConv->tpageX, tmdConv->tpageY );
    clut = Btl_TmdMoveClut( src->tpage, src->clut, tmdConv->clutX, tmdConv->clutY );
    rec->poly[0].tpage = tpage;
    rec->poly[1].tpage = tpage;
    rec->poly[0].clut = clut;
    rec->poly[1].clut = clut;
    setUV3( &rec->poly[0], src->tu0, src->tv0, src->tu1, src->tv1, src->tu2, src->tv2 );
    setUV3( &rec->poly[1], src->tu0, src->tv0, src->tu1, src->tv1, src->tu2, src->tv2 );
    setRGB0( &rec->poly[0], 0x80, 0x80, 0x80 );
    setRGB0( &rec->poly[1], 0x80, 0x80, 0x80 );
    tmdConv->prim += sizeof( tmdFT3_t );
    tmdConv->rec += sizeof( btlMeshFT3_t );
}

/*
================
Btl_TmdConvG3

Writes a TMD gouraud triangle (mode 0x30) as a kind 0xE record: two POLY_G3 with GPU code code
and the offsets of its vertices
================
*/
void Btl_TmdConvG3( s32 code )
{
    tmdG3_t   *src = (tmdG3_t *)tmdConv->prim;
    btlMeshG3_t         *rec = (btlMeshG3_t *)tmdConv->rec;

    rec->poly[0].tag = 6 << 24;
    rec->poly[0].code = code;
    rec->poly[1].tag = 6 << 24;
    rec->poly[1].code = code;
    setRGB0( &rec->poly[0], src->r0, src->g0, src->b0 );
    setRGB1( &rec->poly[0], src->r1, src->g1, src->b1 );
    setRGB2( &rec->poly[0], src->r2, src->g2, src->b2 );
    setRGB0( &rec->poly[1], src->r0, src->g0, src->b0 );
    setRGB1( &rec->poly[1], src->r1, src->g1, src->b1 );
    setRGB2( &rec->poly[1], src->r2, src->g2, src->b2 );
    rec->vertOffsets[0] = tmdConv->objVerts + src->v0 * 8;
    rec->vertOffsets[1] = tmdConv->objVerts + src->v1 * 8;
    rec->vertOffsets[2] = tmdConv->objVerts + src->v2 * 8;
    tmdConv->prim += sizeof( tmdG3_t );
    tmdConv->rec += sizeof( btlMeshG3_t );
}

/*
================
Btl_TmdConvGT3

Writes a TMD gouraud textured triangle (mode 0x34) as a kind 0xA record: two POLY_GT3 with GPU
code code, grey, with the texture page and CLUT of Btl_TmdMoveTPage and Btl_TmdMoveClut, and the
offsets of its vertices
================
*/
void Btl_TmdConvGT3( s32 code )
{
    tmdGT3_t  *src = (tmdGT3_t *)tmdConv->prim;
    btlMeshGT3_t        *rec = (btlMeshGT3_t *)tmdConv->rec;
    u16                 tpage;
    u16                 clut;

    rec->poly[0].tag = 9 << 24;
    rec->poly[0].code = code;
    rec->poly[1].tag = 9 << 24;
    rec->poly[1].code = code;
    tpage = Btl_TmdMoveTPage( src->tpage, tmdConv->tpageX, tmdConv->tpageY );
    clut = Btl_TmdMoveClut( src->tpage, src->clut, tmdConv->clutX, tmdConv->clutY );
    rec->poly[0].tpage = tpage;
    rec->poly[1].tpage = tpage;
    rec->poly[0].clut = clut;
    rec->poly[1].clut = clut;
    setUV3( &rec->poly[0], src->tu0, src->tv0, src->tu1, src->tv1, src->tu2, src->tv2 );
    setUV3( &rec->poly[1], src->tu0, src->tv0, src->tu1, src->tv1, src->tu2, src->tv2 );
    setRGB0( &rec->poly[0], 0x80, 0x80, 0x80 );
    setRGB1( &rec->poly[0], 0x80, 0x80, 0x80 );
    setRGB2( &rec->poly[0], 0x80, 0x80, 0x80 );
    setRGB0( &rec->poly[1], 0x80, 0x80, 0x80 );
    setRGB1( &rec->poly[1], 0x80, 0x80, 0x80 );
    setRGB2( &rec->poly[1], 0x80, 0x80, 0x80 );
    rec->vertOffsets[0] = tmdConv->objVerts + src->v0 * 8;
    rec->vertOffsets[1] = tmdConv->objVerts + src->v1 * 8;
    rec->vertOffsets[2] = tmdConv->objVerts + src->v2 * 8;
    tmdConv->prim += sizeof( tmdGT3_t );
    tmdConv->rec += sizeof( btlMeshGT3_t );
}

/*
================
Btl_TmdConvPrims

Writes the TMD's primitives as records: per object and per run of a primitive mode a block
(its header, then its records), with the blocks' offsets in the block table
================
*/
void Btl_TmdConvPrims( void )
{
    u_long  i;
    u_long  j;
    s32     mode;

    tmdConv->objVerts = 0;
    *tmdConv->blockCursor = tmdConv->hdr[2];
    tmdConv->blockCursor++;
    for ( i = 0; i < tmdConv->hdr[2]; i++ ) {
        mode = 0xFF;
        tmdConv->blockCursor++;
        for ( j = 0; j < tmdConv->obj->primn; j++ ) {
            tmdConv->primHdr = tmdConv->prim;
            if ( tmdConv->primHdr[3] != mode ) {
                *tmdConv->blockCursor = tmdConv->rec - tmdConv->out;
                tmdConv->blockCursor++;
                mode = tmdConv->primHdr[3];
                tmdConv->block = (btlMeshBlock_t *)tmdConv->rec;
                tmdConv->block->count = 0;
                tmdConv->rec += sizeof( btlMeshBlock_t );
            }
            tmdConv->prim += 4;
            switch ( mode & 0xFC ) {
            case 0x20:
                tmdConv->block->kind = 0xC;
                Btl_TmdConvF3( mode );
                break;
            case 0x24:
                tmdConv->block->kind = 0x8;
                Btl_TmdConvFT3( mode );
                break;
            case 0x30:
                tmdConv->block->kind = 0xE;
                Btl_TmdConvG3( mode );
                break;
            case 0x34:
                tmdConv->block->kind = 0xA;
                Btl_TmdConvGT3( mode );
                break;
            }
            tmdConv->block->count++;
        }
        tmdConv->objVerts += tmdConv->obj->vern * 8;
        tmdConv->obj++;
    }
}

/*
================
Btl_ConvertTmd

Converts the TMD tmd into model data at out, with the work area conv; the texture page and
CLUT positions override the TMD's unless -1. Sets *normals to the TMD's normals (after its
vertices), or NULL. Returns the end of the records, rounded up. R36: the rounding adds
(4 - end % 4) * 4, not 4 - end % 4
================
*/
s32 Btl_ConvertTmd( u8 **normals, u_long *tmd, u8 *out, tmdConv_t *conv, s16 tpx, s16 tpy,
                   s16 clutx, s16 cluty )
{
    s32 end;

    tmdConv = conv;
    conv->tmd = tmd;
    conv->out = out;
    conv->tpageX = tpx;
    conv->tpageY = tpy;
    conv->clutX = clutx;
    conv->clutY = cluty;
    Btl_TmdConvBegin();
    Btl_TmdConvCount();
    Btl_TmdConvPrims();
    tmdConv->meshHdr->vertOffset = tmdConv->prim - tmdConv->out;
    tmdConv->prim += tmdConv->vertCount * 8;
    if ( tmdConv->normCount == 0 ) {
        *normals = NULL;
    } else {
        *normals = tmdConv->prim;
    }
    end = (s32)tmdConv->rec;
    if ( !( end & 3 ) ) {
        return end;
    }
    return end + ( 4 - end % 4 ) * 4;
}
