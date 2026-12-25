// btl_blocks.c -- the battle's six drawing functions that exist only as assembly, in C
//
// In the original they are handwritten for the geometry unit (asm/main/nonmatchings/btl_main/). Each walks the records of
// one block of a mesh: turns and projects the three corners, skips a face seen from behind, and puts the primitive of
// this frame's buffer (flag) into the ordering table, by its average depth. Names and record types are the game's.
#include "common.h"
#include "main/main.h"
#include "gte.h"
#include "../psyq/between.h"
#include "sides.h"

extern int tallBy;                      // port/sys/stage.c

#define OT_LAST         0x7FF           // the last entry of a field's ordering table

#define LoadCorners( base, ofs )                                    \
    ( Gte_LoadVector( 0, ( base ) + ( ofs )[0] ),                   \
      Gte_LoadVector( 1, ( base ) + ( ofs )[1] ),                   \
      Gte_LoadVector( 2, ( base ) + ( ofs )[2] ) )

// the three projected corners, at the places a primitive type has them
#define StoreCorners( p )                                           \
    ( Gte_StorePlace( &( p )->x0, 0 ),                              \
      Gte_StorePlace( &( p )->x1, 1 ),                              \
      Gte_StorePlace( &( p )->x2, 2 ) )

// whether the face turns its front to the camera
static int FacesCamera( void )
{
    Gte_Rtpt();
    Gte_Nclip();
    return gte.mac0 > 0;
}

static int Depth( void )
{
    Gte_Avsz3();
    return gte.otz;
}

// links p, with length words after its tag, into the entry
static void Link( u_long *entry, void *p, int length )
{
    *(u_long *)p = *entry | length << 24;
    *entry = Port_TagAddress( (u_long)p ) & 0xFFFFFF;
}

/* ===== The models ===== */

void Btl_DrawBlockGT3( btlMeshBlock_t *hdr, u8 *verts, u_long *ot, s32 depth, s32 flag )
{
    btlMeshGT3_t    *rec = (btlMeshGT3_t *)( hdr + 1 );
    int             left = hdr->count;

    do {
        POLY_GT3 *p = &rec->poly[flag != 0];

        LoadCorners( verts, rec->vertOffsets );
        if ( FacesCamera() ) {
            StoreCorners( p );
            Link( &ot[Depth() >> ( 14 - depth )], p, 9 );
        } else {
            p->tag = 9 << 24;
        }
        rec++;
    } while ( left-- >= 2 );
}

void Btl_DrawBlockGT3Lit( btlMeshBlock_t *hdr, u8 *verts, u8 *normals, CVECTOR *colour, u_long *ot, s32 depth,
                          s32 flag )
{
    btlMeshGT3_t    *rec = (btlMeshGT3_t *)( hdr + 1 );
    int             left = hdr->count;

    do {
        POLY_GT3 *p = &rec->poly[flag != 0];

        LoadCorners( verts, rec->vertOffsets );
        if ( FacesCamera() ) {
            int code = p->code;

            LoadCorners( normals, rec->vertOffsets );
            *(long *)gte.rgbc = *(long *)colour;
            Gte_Nccs( 0 );
            Gte_Nccs( 1 );
            Gte_Nccs( 2 );
            *(long *)&p->r0 = *(long *)gte.rgb[0];
            *(long *)&p->r1 = *(long *)gte.rgb[1];
            *(long *)&p->r2 = *(long *)gte.rgb[2];
            p->code = code;                     // semi-transparency stays the record's
            StoreCorners( p );
            Link( &ot[Depth() >> ( 14 - depth )], p, 9 );
        } else {
            p->tag = 9 << 24;
        }
        rec++;
    } while ( left-- >= 2 );
}

void Btl_DrawBlockG3( btlMeshBlock_t *hdr, u8 *verts, u_long *ot, s32 depth, s32 flag )
{
    btlMeshG3_t *rec = (btlMeshG3_t *)( hdr + 1 );
    int         left = hdr->count;

    do {
        POLY_G3 *p = &rec->poly[flag != 0];

        LoadCorners( verts, rec->vertOffsets );
        if ( FacesCamera() ) {
            StoreCorners( p );
            Link( &ot[Depth() >> ( 14 - depth )], p, 6 );
        }
        rec++;
    } while ( left-- >= 2 );
}

/* ===== The field ===== */

// The faces Btl_MarkGroundFaces marked (bit 15 of the first offset) are the ground: they go into ot2, behind everything.
// The others go into ot when they lie behind otz.
void Btl_DrawFieldBlock( btlMeshBlock_t *hdr, u8 *verts, u_long *ot, s32 depth, u_long *ot2, s32 depth2, s32 flag,
                         CVECTOR *colour, s32 otz )
{
    btlMeshFT3_t    *rec = (btlMeshFT3_t *)( hdr + 1 );
    int             left = hdr->count;

    do {
        POLY_FT3    *p = &rec->poly[flag != 0];
        int         front;

        Gte_LoadVector( 0, verts + ( rec->vertOffsets[0] & 0x7FFF ) );
        Gte_LoadVector( 1, verts + rec->vertOffsets[1] );
        Gte_LoadVector( 2, verts + rec->vertOffsets[2] );
        if ( tallBy && (int)rec->vertOffsets[0] >= 0x7FFF ) {
            groundFace.prim = p;
            groundFace.colour = colour;
            groundFace.table = ot2;
            groundFace.shift = 14 - depth2;
            groundFace.last = OT_LAST;
            Ground_Run();                   // it has a stack of its own, and the next call takes away the trace of this one
        }
        front = FacesCamera();
        p->r0 = colour->r;
        p->g0 = colour->g;
        p->b0 = colour->b;
        if ( front ) {
            int z;

            StoreCorners( p );
            z = Depth();
            if ( (int)rec->vertOffsets[0] >= 0x7FFF ) {
                Link( &ot2[z >> 11 ? OT_LAST : z >> ( 14 - depth2 )], p, 7 );
            } else if ( z >> 11 ) {
                Link( &ot[OT_LAST], p, 7 );
            } else if ( z >= otz ) {
                Link( &ot[z >> ( 14 - depth )], p, 7 );
            }
        }
        rec++;
    } while ( left-- >= 2 );
}

/* ===== The shadows ===== */

// Seen from low above the ground a shadow is a few dots high, and which of its faces show their front is a matter of the
// rounding to whole dots. So its corners then stay on those: with the fractions of a finer picture (corners.c) there would be
// slits where a face was left out that has now some height.
#define LOW             ( 4096 / 4 )     // of the ground's upward direction, how much points to the camera

#define StoreWhole( p )                                             \
    ( *(long *)&( p )->x0 = *(long *)gte.sxy[0],                    \
      *(long *)&( p )->x1 = *(long *)gte.sxy[1],                    \
      *(long *)&( p )->x2 = *(long *)gte.sxy[2],                    \
      Between_Store( &( p )->x0, gteNotes.corner[0] ),                   \
      Between_Store( &( p )->x1, gteNotes.corner[1] ),                   \
      Between_Store( &( p )->x2, gteNotes.corner[2] ) )

void Btl_DrawShadowBlock( btlMeshBlock_t *hdr, u8 *verts, u_long *ot, s32 depth, s32 flag )
{
    btlMeshF3_t *rec = (btlMeshF3_t *)( hdr + 1 );
    int         left = hdr->count, isLow = gte.rot[2][1] < LOW && gte.rot[2][1] > -LOW;

    do {
        POLY_F3 *p = &rec->poly[flag != 0];

        LoadCorners( verts, rec->vertOffsets );
        if ( FacesCamera() ) {
            if ( isLow ) {
                StoreWhole( p );
            } else {
                StoreCorners( p );
            }
            Link( &ot[Depth() >> ( 14 - depth )], p, 4 );
        }
        rec++;
    } while ( left-- >= 2 );
}

// Moves every corner of the block down (or up) the light onto the ground. A corner that faces share is done once: pad
// marks it.
void Btl_CastShadow( btlMesh_t *tex, VECTOR *out, view_t *view, s32 dx, s32 dz )
{
    btlMeshF3_t *rec = (btlMeshF3_t *)( tex->block + 1 );
    int         ground = *(long *)( (u8 *)view + 0x10 );    // btl_main.h: the type is open
    int         i = 0, j;

    do {
        for ( j = 0; j < 3; j++ ) {
            SVECTOR *shadow = (SVECTOR *)( tex->shadowVerts + rec->vertOffsets[j] );

            if ( shadow->pad == 0 ) {
                int height;

                Gte_LoadVector( 0, tex->verts + rec->vertOffsets[j] );
                Gte_MvmvaVector( GTE_ROT, 0, GTE_TR, 12, 0 );
                out->vx = gte.mac[0];
                out->vy = gte.mac[1];
                out->vz = gte.mac[2];
                height = -( ground + out->vy );
                shadow->vx = height * dx / 4096 + out->vx;
                shadow->vy = -ground;
                shadow->vz = height * dz / 4096 + out->vz;
                shadow->pad = 1;
            }
        }
        rec++;
        i++;
    } while ( i < tex->block->count );
}
