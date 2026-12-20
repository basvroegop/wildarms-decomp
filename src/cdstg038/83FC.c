// 83FC.c -- BIN\CDSTG.BIN entry 38, the program of map 38; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include <inline_c.h>
#include "cdstg038/83FC.h"

INCLUDE_RODATA("asm/cdstg038/nonmatchings/83FC", D_8014F040);
INCLUDE_RODATA("asm/cdstg038/nonmatchings/83FC", D_8014F088);
INCLUDE_RODATA("asm/cdstg038/nonmatchings/83FC", D_8014F08C);
INCLUDE_RODATA("asm/cdstg038/nonmatchings/83FC", D_8014F0A0);
INCLUDE_RODATA("asm/cdstg038/nonmatchings/83FC", D_8014F0A4);
INCLUDE_RODATA("asm/cdstg038/nonmatchings/83FC", D_8014F190);
INCLUDE_RODATA("asm/cdstg038/nonmatchings/83FC", D_8014F194);
INCLUDE_RODATA("asm/cdstg038/nonmatchings/83FC", D_8014F198);
INCLUDE_RODATA("asm/cdstg038/nonmatchings/83FC", D_8014F3CC);
INCLUDE_RODATA("asm/cdstg038/nonmatchings/83FC", D_8014F3D0);
INCLUDE_RODATA("asm/cdstg038/nonmatchings/83FC", D_8014F4FC);
INCLUDE_RODATA("asm/cdstg038/nonmatchings/83FC", D_8014F500);
INCLUDE_RODATA("asm/cdstg038/nonmatchings/83FC", D_8014FA24);
INCLUDE_RODATA("asm/cdstg038/nonmatchings/83FC", D_8014FA28);
INCLUDE_RODATA("asm/cdstg038/nonmatchings/83FC", D_80151110);
INCLUDE_RODATA("asm/cdstg038/nonmatchings/83FC", D_80151114);
INCLUDE_RODATA("asm/cdstg038/nonmatchings/83FC", D_80151118);
INCLUDE_RODATA("asm/cdstg038/nonmatchings/83FC", D_8015111C);
INCLUDE_RODATA("asm/cdstg038/nonmatchings/83FC", D_80151158);
INCLUDE_RODATA("asm/cdstg038/nonmatchings/83FC", D_8015115C);
INCLUDE_RODATA("asm/cdstg038/nonmatchings/83FC", D_80151180);
INCLUDE_RODATA("asm/cdstg038/nonmatchings/83FC", D_8015118C);
INCLUDE_RODATA("asm/cdstg038/nonmatchings/83FC", D_80151198);
INCLUDE_RODATA("asm/cdstg038/nonmatchings/83FC", D_801511A4);
INCLUDE_RODATA("asm/cdstg038/nonmatchings/83FC", D_801511B0);
INCLUDE_RODATA("asm/cdstg038/nonmatchings/83FC", D_801511F8);
INCLUDE_RODATA("asm/cdstg038/nonmatchings/83FC", D_801511FC);
INCLUDE_RODATA("asm/cdstg038/nonmatchings/83FC", D_80151214);
INCLUDE_RODATA("asm/cdstg038/nonmatchings/83FC", D_80151218);
// the texture windows of func_8015752C (its RECT tw[3]; goes once that function is C)
INCLUDE_RODATA("asm/cdstg038/nonmatchings/83FC", D_801573E4);

/*
================
func_801573FC

The first actor of the map whose definition has the given kind, or the number of actors
================
*/
s32 func_801573FC( s32 kind )
{
    s32 n;
    s32 i;

    n = D_8015F634->unk_28;
    for ( i = 0; i < n; i++ ) {
        if ( D_8015F634->unk_2C[i].unk_4->unk_A == kind ) {
            break;
        }
    }
    return i;
}

/*
================
func_80157458

Sets flag n of the game's flag words (D_80104570)
================
*/
void func_80157458( s32 n )
{
    D_8015F634->unk_40[n / 32] |= 1 << ( n % 32 );
}

/*
================
func_801574A0

Sets flag 0x1E0 if the party leader touches an actor, then the animation entry of the first
actor of kind script variable 1 to -1
================
*/
void func_801574A0( void )
{
    UnkActor_8003ADE8 *actor;

    if ( D_8015F634->unk_18->unk_408->unk_28 != 0 ) {
        func_80157458( 0x1E0 );
    }
    actor = &D_8015F634->unk_2C[func_801573FC( D_8015F634->unk_44->unk_0[1].n )];
    actor->unk_4->unk_C = -1;
}

INCLUDE_ASM("asm/cdstg038/nonmatchings/83FC", func_8015752C);

#ifdef NON_MATCHING
/*
================
func_8015752C

Init handler: turns every record of handler 1 to handler n; if there was none, takes the first
free record for handler n and sets up both buffers' four textured quads (D_80159DF0), the row of
five textured quads (D_8015A058) and their points (D_8015A1E8: x -160 + 64 k, y -48), the texture
windows from the local RECTs, two shaded bands (D_80159F30) with their points D_8015A038 and draw
modes, and a white band (D_8015A258) with its draw mode

Parked (2026-12-02): the quads' texture coordinates are chained assignments (retail stores them
in pairs: v2 = v3, u0 = u2, u1 = u3, v0 = v1); the INCLUDE_RODATA list moved to the top so the
RECT initializer can follow it. Left are registers: retail hoists the clut 0x7A0A and the -48 of
the row loop into the buffer loop (loop.c here finds -48 not desirable) and spills the row's
base, which shifts the allocation of the whole function (frame 0x48 here 0x40)
================
*/
void func_8015752C( s32 n )
{
    RECT            tw[3] = { { 0, 0, 64, 128 }, { 0, 0, 256, 256 }, { 128, 0, 128, 128 } };
    unk800D2D38_t   *rec;
    POLY_FT4        *poly;
    POLY_G4         *band;
    SVECTOR         *p;
    s32             count;
    s32             i;
    s32             buf;
    s32             k;

    count = 0;
    rec = D_801592F8;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 1 ) {
            rec->unk_4 = n;
            count++;
        }
    }
    if ( count != 0 ) {
        return;
    }
    rec = D_801592F8;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            for ( buf = 0; buf < 2; buf++ ) {
                poly = &D_80159DF0[buf][0];
                poly->tag = 9 << 24;
                setcode( poly, 0x2D );
                poly->tpage = getTPage( 0, 1, 704, 0 );
                poly->clut = getClut( 0, 486 );
                poly->u0 = poly->u2 = 0;
                poly->u1 = poly->u3 = 255;
                poly->v0 = poly->v1 = 0;
                poly->v2 = poly->v3 = 80;
                poly = &D_80159DF0[buf][1];
                poly->tag = 9 << 24;
                setcode( poly, 0x2D );
                poly->tpage = getTPage( 0, 1, 704, 0 );
                poly->clut = getClut( 0, 486 );
                poly->u0 = poly->u2 = 0;
                poly->u1 = poly->u3 = 255;
                poly->v0 = poly->v1 = 80;
                poly->v2 = poly->v3 = 144;
                poly = &D_80159DF0[buf][2];
                poly->tag = 9 << 24;
                setcode( poly, 0x2D );
                poly->tpage = getTPage( 0, 1, 704, 0 );
                poly->clut = getClut( 0, 486 );
                poly->u0 = poly->u2 = 0;
                poly->u1 = poly->u3 = 64;
                poly->v0 = poly->v1 = 144;
                poly->v2 = poly->v3 = 224;
                poly = &D_80159DF0[buf][3];
                poly->tag = 9 << 24;
                setcode( poly, 0x2D );
                poly->tpage = getTPage( 0, 1, 704, 0 );
                poly->clut = getClut( 0, 486 );
                poly->u0 = poly->u2 = 64;
                poly->u1 = poly->u3 = 128;
                poly->v0 = poly->v1 = 144;
                poly->v2 = poly->v3 = 208;
                setStgTexWindow( &D_8015A008[buf][1], &tw[1] );
                for ( k = 0; k < 5; k++ ) {
                    poly = &D_8015A058[buf][k];
                    poly->tag = 9 << 24;
                    setcode( poly, 0x2D );
                    poly->tpage = getTPage( 0, 1, 832, 0 );
                    poly->clut = getClut( 160, 488 );
                    p = &D_8015A1E8[k];
                    p->vx = k * 64 - 160;
                    p->vy = -48;
                    p->vz = 0;
                }
                setStgTexWindow( &D_8015A210[buf][0], &tw[2] );
                setStgTexWindow( &D_8015A210[buf][1], &tw[1] );
                band = &D_80159F30[buf][0];
                band->tag = 8 << 24;
                setcode( band, 0x3A );
                setRGB0( band, 232, 240, 184 );
                setRGB1( band, 232, 240, 184 );
                setRGB2( band, 0, 0, 0 );
                setRGB3( band, 0, 0, 0 );
                D_8015A038[0].vx = -160;
                D_8015A038[0].vy = -112;
                D_8015A038[0].vz = 0;
                setStgDrawMode( &D_80159DA8[buf][0], 0, 1, getTPage( 0, 1, 0, 0 ) );
                band = &D_80159F30[buf][1];
                band->tag = 8 << 24;
                setcode( band, 0x3A );
                setRGB0( band, 174, 180, 138 );
                setRGB1( band, 174, 180, 138 );
                setRGB2( band, 0, 0, 0 );
                setRGB3( band, 0, 0, 0 );
                D_8015A038[1].vx = -160;
                D_8015A038[1].vy = -48;
                D_8015A038[1].vz = 0;
                setStgDrawMode( &D_80159DA8[buf][1], 0, 1, getTPage( 0, 1, 0, 0 ) );
                band = &D_8015A258[buf];
                band->tag = 8 << 24;
                setcode( band, 0x38 );
                setRGB0( band, 255, 255, 255 );
                setRGB1( band, 255, 255, 255 );
                setRGB2( band, 255, 255, 255 );
                setRGB3( band, 255, 255, 255 );
                setStgDrawMode( &D_8015A240[buf], 0, 1, getTPage( 0, 1, 0, 0 ) );
            }
            return;
        }
    }
}
#endif

INCLUDE_ASM("asm/cdstg038/nonmatchings/83FC", func_80157B24);

#ifdef NON_MATCHING
/*
================
func_80157B24

Update handler of func_8015752C's record: unless main's flag 0x40000000, projects the two shaded
bands (points D_8015A038), the row of five textured quads (D_8015A1E8; u scrolls with the
layer's x / 4, v with the frame count D_80159218) and the four quads (corners D_8015921C) and the
white band through the GTE into entry 511 of the first ordering table, with their draw modes and
texture windows

Parked (2026-12-02): exact except 3 words and the frame. The frame: retail has 16 unread bytes
at sp+8 beside the SVECTOR at sp+0 (as cdstg000 func_8015D4B4, 001 func_80153F40, 073 / 125's
grid updates: an unused area without a B2 sibling, deferred); the draft holds them with an
unused VECTOR. The 3 words: retail loads the layer into the interface pointer's register (a2),
here v0 (layer local or not, the wrap as if or ?:, permuter: no state). The four quads read
each corner through a pointer (retail forms its address per corner)
================
*/
void func_80157B24( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf )
{
    SVECTOR         v;
    // R36: declared, unused: retail's frame has 16 unread bytes at sp+8 (a VECTOR's size); no
    // sibling with a used local there (B2 not met), so the function stays parked
    VECTOR          w;
    u_long          *ot;
    SVECTOR         *p;
    fldLayer_t   *layer;
    POLY_G4         *band;
    POLY_FT4        *poly;
    s32             scroll;
    s32             k;
    s32             i;

    if ( D_8015F634->unk_10 & 0x40000000 ) {
        return;
    }
    if ( rec->unk_4 < 0 ) {
        rec->unk_4 = 0;
        return;
    }
    layer = D_8015F634->unk_1C[0];
    scroll = layer->scrollX;
    if ( scroll < 0 ) {
        scroll = layer->cols * 16 + scroll % ( layer->cols * 16 );
    }
    ot = arg->unk_0[0];

    p = D_8015A038;
    band = &D_80159F30[buf][0];
    v.vz = 0;
    v.vx = p->vx;
    v.vy = p->vy + 80;
    gte_ldv0( &v );
    gte_rtps();
    gte_stsxy( &band->x0 );
    v.vx = p->vx + 320;
    v.vy = p->vy + 80;
    gte_ldv0( &v );
    gte_rtps();
    gte_stsxy( &band->x1 );
    v.vx = p->vx;
    v.vy = p->vy + 104;
    gte_ldv0( &v );
    gte_rtps();
    gte_stsxy( &band->x2 );
    v.vx = p->vx + 320;
    v.vy = p->vy + 104;
    gte_ldv0( &v );
    gte_rtps();
    gte_stsxy( &band->x3 );
    addPrim( &ot[511], band );
    addPrim( &ot[511], &D_80159DA8[buf][0] );

    p++;
    band = &D_80159F30[buf][1];
    v.vx = p->vx;
    v.vy = p->vy;
    v.vz = p->vz;
    gte_ldv0( &v );
    gte_rtps();
    gte_stsxy( &band->x0 );
    v.vx = p->vx + 320;
    v.vy = p->vy;
    v.vz = p->vz;
    gte_ldv0( &v );
    gte_rtps();
    gte_stsxy( &band->x1 );
    v.vx = p->vx;
    v.vy = p->vy - 32;
    v.vz = p->vz - 16;
    gte_ldv0( &v );
    gte_rtps();
    gte_stsxy( &band->x2 );
    v.vx = p->vx + 320;
    v.vy = p->vy - 32;
    v.vz = p->vz - 16;
    gte_ldv0( &v );
    gte_rtps();
    gte_stsxy( &band->x3 );
    addPrim( &ot[511], band );
    addPrim( &ot[511], &D_80159DA8[buf][1] );
    addPrim( &ot[511], &D_8015A210[buf][1] );

    for ( k = 0; k < 5; k++ ) {
        p = &D_8015A1E8[k];
        poly = &D_8015A058[buf][k];
        v.vx = p->vx;
        v.vy = p->vy;
        v.vz = p->vz;
        gte_ldv0( &v );
        gte_rtps();
        gte_stsxy( &poly->x0 );
        v.vx = p->vx + 64;
        v.vy = p->vy;
        v.vz = p->vz;
        gte_ldv0( &v );
        gte_rtps();
        gte_stsxy( &poly->x1 );
        v.vx = p->vx;
        v.vy = p->vy - 56;
        v.vz = p->vz - 64;
        gte_ldv0( &v );
        gte_rtps();
        gte_stsxy( &poly->x2 );
        v.vx = p->vx + 64;
        v.vy = p->vy - 56;
        v.vz = p->vz - 64;
        gte_ldv0( &v );
        gte_rtps();
        gte_stsxy( &poly->x3 );
        poly->u0 = poly->u2 = scroll / 4 % 128 + k % 2 * 64;
        poly->u1 = poly->u3 = scroll / 4 % 128 + k % 2 * 64 + 64;
        poly->v0 = poly->v1 = -D_80159218 / 2 % 128;
        poly->v2 = poly->v3 = -D_80159218 / 2 % 128 + 64;
        addPrim( &ot[511], poly );
    }
    addPrim( &ot[511], &D_8015A210[buf][0] );

    for ( i = 0; i < 4; i++ ) {
        poly = &D_80159DF0[buf][i];
        p = &D_8015921C[i][0];
        v.vz = p->vz;
        v.vx = p->vx - 160;
        v.vy = p->vy - 112;
        gte_ldv0( &v );
        gte_rtps();
        gte_stsxy( &poly->x0 );
        p = &D_8015921C[i][1];
        v.vx = p->vx - 160;
        v.vy = p->vy - 112;
        gte_ldv0( &v );
        gte_rtps();
        gte_stsxy( &poly->x1 );
        p = &D_8015921C[i][2];
        v.vx = p->vx - 160;
        v.vy = p->vy - 112;
        gte_ldv0( &v );
        gte_rtps();
        gte_stsxy( &poly->x2 );
        p = &D_8015921C[i][3];
        v.vx = p->vx - 160;
        v.vy = p->vy - 112;
        gte_ldv0( &v );
        gte_rtps();
        gte_stsxy( &poly->x3 );
        addPrim( &ot[511], poly );
    }
    addPrim( &ot[511], &D_8015A008[buf][1] );

    band = &D_8015A258[buf];
    v.vz = 0;
    v.vx = -160;
    v.vy = -48;
    gte_ldv0( &v );
    gte_rtps();
    gte_stsxy( &band->x0 );
    v.vx = 160;
    v.vy = -48;
    gte_ldv0( &v );
    gte_rtps();
    gte_stsxy( &band->x1 );
    v.vx = -160;
    v.vy = -32;
    gte_ldv0( &v );
    gte_rtps();
    gte_stsxy( &band->x2 );
    v.vx = 160;
    v.vy = -32;
    gte_ldv0( &v );
    gte_rtps();
    gte_stsxy( &band->x3 );
    addPrim( &ot[511], band );
    addPrim( &ot[511], &D_8015A240[buf] );
    D_80159218++;
}
#endif

/*
================
func_8015846C

Init handler: takes the first 24 free records for handler n, each drifting left and down by a
random multiple (1..4) of 4 sin 0x600 (in 16ths), with its own animation record
(resource 400, entry 10 or 11) at a random place along the top
================
*/
void func_8015846C( s32 n )
{
    unk800D2D38_t   *rec;
    s32             count;
    s32             i;

    rec = D_801592F8;
    count = 0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( count >= 24 ) {
            break;
        }
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_14 = ( D_8015F634->rsin( 0x600 ) << 2 ) * ( D_8015F634->rand() % 4 + 1 ) / 4096 * 16;
            rec->unk_16 = ( D_8015F634->rsin( 0x600 ) << 2 ) * ( D_8015F634->rand() % 4 + 1 ) / 4096 * 16;
            rec->unk_1A = 0;
            rec->unk_1C = 0;
            rec->unk_0 = &D_801596F8[i];
            rec->unk_0->unk_16 = 0x1000;
            rec->unk_0->unk_1D = 0;
            rec->unk_0->unk_10 = 400;
            count++;
            rec->unk_0->unk_14 = D_8015F634->rand() % 2 + 10;
            rec->unk_0->unk_26.vx = D_8015F634->rand() % 480 - 160;
            rec->unk_0->unk_26.vy = -120 - ( D_8015F634->rand() & 0x7F );
            rec->unk_0->unk_26.vz = 0;
        }
    }
}

/*
================
func_801586F4

Update handler of func_8015846C's records: unless main's flags 0xE0000004, the record's
animation drifts left by unk_14 and down by unk_16 (in 16ths; the fractions kept in unk_1A,
unk_1C); once it is past the bottom or the left edge, it starts again at a random x along the
top, or ends if the record is turned off
================
*/
void func_801586F4( unk800D2D38_t *rec )
{
    if ( D_8015F634->unk_10 & 0xE0000004 ) {
        return;
    }
    rec->unk_1A -= rec->unk_14;
    rec->unk_1C += rec->unk_16;
    rec->unk_0->unk_26.vx += rec->unk_1A >> 4;
    rec->unk_0->unk_26.vy += rec->unk_1C >> 4;
    rec->unk_1A &= 0xF;
    rec->unk_1C &= 0xF;
    if ( rec->unk_0->unk_26.vy > 120 || rec->unk_0->unk_26.vx < -160 ) {
        if ( rec->unk_4 < 0 ) {
            rec->unk_4 = 0;
            return;
        }
        rec->unk_0->unk_26.vx = D_8015F634->rand() % 480 - 160;
        rec->unk_0->unk_26.vy = -136;
    }
}

/*
================
func_80158844

Init handler: a record of handler -n (turned off) is turned on again as n; else takes the first
free record for handler n, and the first time also sets up both buffers' two textured quads
================
*/
void func_80158844( s32 n )
{
    unk800D2D38_t   *rec;
    POLY_FT4        *poly;
    s32             i;
    s32             buf;

    rec = D_801592F8;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == ABS( n ) ) {
            rec->unk_4 = n;
            rec->unk_8 = 0;
            return;
        }
    }
    rec = D_801592F8;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            rec->unk_8 = 0;
            if ( D_8015929C == 0 ) {
                // RULE-EXCEPTION: R31, setPolyFT4 stores the length alone (sb); retail writes
                // the whole tag word, length 9 and no link, then the code
                for ( buf = 0; buf < 2; buf++ ) {
                    poly = &D_80159D00[buf][0];
                    poly->tag = 9 << 24;
                    setcode( poly, 0x2F );
                    poly->tpage = getTPage( 0, 2, 704, 256 );
                    poly->clut = getClut( 64, 497 );
                    setUV4( poly, 0, 112, 96, 112, 0, 208, 96, 208 );
                    poly = &D_80159D00[buf][1];
                    setcode( poly, 0x2D );
                    poly->tpage = getTPage( 0, 1, 704, 256 );
                    poly->tag = 9 << 24;
                    poly->clut = getClut( 64, 497 );
                    setUV4( poly, 96, 112, 192, 112, 96, 208, 192, 208 );
                }
                D_8015929C = 1;
            }
            return;
        }
    }
}

/*
================
func_801589A8

Update handler of func_80158844's record: unless main's flags 0x40000000, and while unk_8 is
0, adds both quads of the buffer to ordering table 3 (entry 1), 96 x 96 around the party
leader on the screen

The quads' corners are locals of their own (x0, x1, y0, y1), as are x and y: retail computes
x's corners before it loads y's operands
================
*/
void func_801589A8( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf )
{
    u_long          *ot;
    unk80133EBC_t   *leader;
    s16             x;
    s16             y;
    s16             x0;
    s16             x1;
    s16             y0;
    s16             y1;

    ot = arg->unk_0[3];
    if ( D_8015F634->unk_10 & 0x40000000 ) {
        return;
    }
    if ( rec->unk_4 < 0 ) {
        rec->unk_4 = 0;
        return;
    }
    if ( rec->unk_8 == 0 ) {
        leader = D_8015F634->unk_18->unk_408;
        x = leader->unk_0.unk_4 - D_8015F634->unk_1C[0]->scrollX + D_8015F634->unk_3C->screenX;
        y = leader->unk_0.unk_8 - D_8015F634->unk_1C[0]->scrollY - 8 + D_8015F634->unk_3C->screenY;
        x0 = x - 48;
        x1 = x + 48;
        y0 = y - 48;
        y1 = y + 48;
        setXY4( &D_80159D00[buf][1], x0, y0, x1, y0, x0, y1, x1, y1 );
        addPrim( &ot[1], &D_80159D00[buf][1] );
        setXY4( &D_80159D00[buf][0], x0, y0, x1, y0, x0, y1, x1, y1 );
        addPrim( &ot[1], &D_80159D00[buf][0] );
    }
}

/*
================
func_80158B04

Init handler: a record of handler n has its counter unk_8 cleared; else the first free record
takes handler n (unk_8 cleared) and main's colour fade stops (its components at 0), layer record
0 getting flags 0x3. A record of handler 3 gets unk_8 1
================
*/
void func_80158B04( s32 n )
{
    unk800D2D38_t   *rec;
    s32             slot;
    s32             found;
    s32             other;
    s32             i;

    slot = -1;
    found = -1;
    other = -1;
    rec = D_801592F8;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 && slot == -1 ) {
            slot = i;
        }
        if ( rec->unk_4 == n ) {
            found = i;
        }
        if ( rec->unk_4 == 3 ) {
            other = i;
        }
    }
    rec = D_801592F8;
    if ( found != -1 ) {
        rec[found].unk_8 = 0;
    } else if ( slot != -1 ) {
        rec[slot].unk_4 = n;
        rec[slot].unk_0 = NULL;
        rec[slot].unk_8 = 0;
        D_8015F634->unk_34->unk_0 = 0;
        D_8015F634->unk_34->unk_6 = 0;
        D_8015F634->unk_34->unk_A = 0;
        D_8015F634->unk_34->unk_E = 0;
        D_8015F634->unk_34->unk_2 = 0;
        D_8015F634->unk_34->unk_4 = 0;
        D_8015F634->unk_1C[0]->flags |= 3;
    }
    if ( other != -1 ) {
        D_801592F8[other].unk_8 = 1;
    }
}

/*
================
func_80158C2C

Update handler of func_80158B04's record: unless main's flags 0xE0000004 (a record turned off is
freed), a timeline in frames (unk_8): at 0 main's colour fade starts towards grey 128 and the
record D_80120340 is cleared; at 1080 the fade goes towards 64, at 1400 towards black; at 1416
towards grey 128 again, D_80120340 gets 2 and 0x60, 0x60, and the record of handler 3 has its
counter cleared; at 1432 the fade stops at grey 128, layer record 0 gets flags 0x3 and the
record ends
================
*/
void func_80158C2C( unk800D2D38_t *rec )
{
    unk800D2D38_t   *other;
    s32             i;

    if ( D_8015F634->unk_10 & 0xE0000004 ) {
        return;
    }
    if ( rec->unk_4 < 0 ) {
        rec->unk_4 = 0;
        return;
    }
    switch ( rec->unk_8 ) {
    case 0:
        D_8015F634->unk_34->unk_0 = 1;
        D_8015F634->unk_34->unk_8 = 128;
        D_8015F634->unk_34->unk_C = 128;
        D_8015F634->unk_34->unk_10 = 128;
        D_8015F634->unk_34->unk_2 = 0x7D00;
        D_8015F634->unk_34->unk_4 = 8;
        D_8015F634->unk_38->unk_0 = 0;
        break;
    case 1080:
        D_8015F634->unk_34->unk_0 = 1;
        D_8015F634->unk_34->unk_8 = 64;
        D_8015F634->unk_34->unk_C = 64;
        D_8015F634->unk_34->unk_10 = 64;
        D_8015F634->unk_34->unk_2 = 0x7D00;
        D_8015F634->unk_34->unk_4 = 1;
        break;
    case 1400:
        D_8015F634->unk_34->unk_0 = 1;
        D_8015F634->unk_34->unk_8 = 0;
        D_8015F634->unk_34->unk_C = 0;
        D_8015F634->unk_34->unk_10 = 0;
        D_8015F634->unk_34->unk_2 = 32;
        D_8015F634->unk_34->unk_4 = 1;
        break;
    case 1416:
        D_8015F634->unk_34->unk_0 = 1;
        D_8015F634->unk_34->unk_8 = 128;
        D_8015F634->unk_34->unk_C = 128;
        D_8015F634->unk_34->unk_10 = 128;
        D_8015F634->unk_34->unk_2 = 0x100;
        D_8015F634->unk_34->unk_4 = 4;
        D_8015F634->unk_38->unk_0 = 2;
        D_8015F634->unk_38->unk_4 = 0x60;
        D_8015F634->unk_38->unk_8 = 0x60;
        other = D_801592F8;
        for ( i = 0; i < 32; i++, other++ ) {
            if ( other->unk_4 == 3 ) {
                other->unk_8 = 0;
                break;
            }
        }
        break;
    case 1432:
        D_8015F634->unk_34->unk_0 = 0;
        D_8015F634->unk_34->unk_6 = 128;
        D_8015F634->unk_34->unk_A = 128;
        D_8015F634->unk_34->unk_E = 128;
        D_8015F634->unk_1C[0]->flags |= 3;
        rec->unk_4 = 0;
        break;
    }
    rec->unk_8++;
}

/*
================
func_80158E88

Puts id into the first free record of the map's 32 (unk_4 0), without an animation
================
*/
void func_80158E88( s32 id )
{
    unk800D2D38_t *rec;
    s32 i;

    rec = D_801592F8;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = id;
            rec->unk_0 = NULL;
            return;
        }
    }
}

/*
================
func_80158ED0
================
*/
void func_80158ED0( unk800D2D38_t *rec )
{
    D_8015F634->unk_60 = 0x02000000;
    rec->unk_4 = 0;
}

// the handlers main runs, by script argument
unkStageHandler_t D_801592A0[5] = {
    { func_8015752C, func_80157B24 },
    { func_8015846C, func_801586F4 },
    { func_80158844, func_801589A8 },
    { func_80158B04, func_80158C2C },
    { func_80158E88, func_80158ED0 },
};

/*
================
main

The program's entry, run by main's Exec with argc n: n > 0 runs the init handler of entry n - 1;
n = 0 the update handler of the entry the record WILDARMS.EXE runs the program for names
================
*/
int main( int argc, char **argv )
{
    unk800D2D38_t *rec;

    if ( argc != 0 ) {
        D_801592A0[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_801592A0[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

/*
================
func_80158F98
================
*/
void func_80158F98( void )
{
    D_8015F634->unk_60 = 0x80040006;
}

