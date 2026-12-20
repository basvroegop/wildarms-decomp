// 98B4.c -- BIN\CDSTG.BIN entry 106, the program of map 106; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include <inline_c.h>
#include <gtemac.h>
#include "cdstg106/98B4.h"

// the map data (main reads it through the descriptor at its start); the literals of the C
// functions follow it in .rodata
INCLUDE_RODATA("asm/cdstg106/nonmatchings/98B4", D_8014F040);

INCLUDE_RODATA("asm/cdstg106/nonmatchings/98B4", D_8014F088);

INCLUDE_RODATA("asm/cdstg106/nonmatchings/98B4", D_8014F08C);

INCLUDE_RODATA("asm/cdstg106/nonmatchings/98B4", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg106/nonmatchings/98B4", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg106/nonmatchings/98B4", D_8014F0D8);

INCLUDE_RODATA("asm/cdstg106/nonmatchings/98B4", D_8014F0DC);

INCLUDE_RODATA("asm/cdstg106/nonmatchings/98B4", D_8014F0E0);

INCLUDE_RODATA("asm/cdstg106/nonmatchings/98B4", D_8014F0E4);

INCLUDE_RODATA("asm/cdstg106/nonmatchings/98B4", D_8014F0E8);

INCLUDE_RODATA("asm/cdstg106/nonmatchings/98B4", D_8014F21C);

INCLUDE_RODATA("asm/cdstg106/nonmatchings/98B4", D_8014F220);

INCLUDE_RODATA("asm/cdstg106/nonmatchings/98B4", D_8014F634);

INCLUDE_RODATA("asm/cdstg106/nonmatchings/98B4", D_8014F638);

INCLUDE_RODATA("asm/cdstg106/nonmatchings/98B4", D_8014F6AC);

INCLUDE_RODATA("asm/cdstg106/nonmatchings/98B4", D_8015190C);

INCLUDE_RODATA("asm/cdstg106/nonmatchings/98B4", D_80151910);

INCLUDE_RODATA("asm/cdstg106/nonmatchings/98B4", D_80151914);

INCLUDE_RODATA("asm/cdstg106/nonmatchings/98B4", D_80151918);

INCLUDE_RODATA("asm/cdstg106/nonmatchings/98B4", D_8015196C);

INCLUDE_RODATA("asm/cdstg106/nonmatchings/98B4", D_80151970);

INCLUDE_RODATA("asm/cdstg106/nonmatchings/98B4", D_80151974);

INCLUDE_RODATA("asm/cdstg106/nonmatchings/98B4", D_80151990);

INCLUDE_RODATA("asm/cdstg106/nonmatchings/98B4", D_80151994);

/*
================
func_801588B4

Init handler: unless a record of handler 1 runs already, takes the first free record for
handler n with unk_10 (the brightness) at 0x80, and sets up both buffers' two sprites (160 x 240
each, colour tables 484 and 485) with their draw modes
================
*/
void func_801588B4( s32 n )
{
    unk800D2D38_t   *rec;
    SPRT            *sprt;
    s32             i;
    s32             buf;

    rec = D_8015A108;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 1 ) {
            return;
        }
    }
    rec = D_8015A108;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            rec->unk_10 = 0x80;
            // RULE-EXCEPTION: R31, setSprt stores the length alone (sb); retail writes the
            // whole tag word, length 4 and no link, then code 0x64
            for ( buf = 0; buf < 2; buf++ ) {
                sprt = &D_8015ADC8[buf][0];
                sprt->tag = 4 << 24;
                setcode( sprt, 0x64 );
                sprt->clut = getClut( 0, 484 );
                setUV0( sprt, 0, 0 );
                setWH( sprt, 160, 240 );
                setRGB0( sprt, 0x80, 0x80, 0x80 );
                setStgDrawMode( &D_8015AD98[buf][0], 0, 1, getTPage( 0, 1, 576, 0 ) );
                sprt = &D_8015ADC8[buf][1];
                sprt->tag = 4 << 24;
                setcode( sprt, 0x64 );
                sprt->clut = getClut( 0, 485 );
                setUV0( sprt, 0, 0 );
                setWH( sprt, 160, 240 );
                setRGB0( sprt, 0x80, 0x80, 0x80 );
                setStgDrawMode( &D_8015AD98[buf][1], 0, 1, getTPage( 0, 1, 640, 0 ) );
            }
            return;
        }
    }
}

/*
================
func_80158A1C

Update handler of func_801588B4's record: unless main's flags 0x40000000, adds both sprites of
the buffer (the second one at the screen offset, the first 160 to its right) with their draw
modes to ordering table 0 (entry 511), at the record's brightness; while script variable 9 is 1,
the brightness goes down by 1 a frame to 0
================
*/
void func_80158A1C( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf )
{
    SPRT        *sprt;
    u_long      *ot;
    s32         x;
    s32         y;

    ot = arg->unk_0[0] + 511;
    x = D_8015F634->unk_3C->screenX;
    y = D_8015F634->unk_3C->screenY;
    if ( ( D_8015F634->unk_10 & 0x40000000 ) == 0 ) {
        if ( D_8015F634->unk_44->unk_0[9].n == 1 && rec->unk_10 != 0 ) {
            rec->unk_10--;
        }
        sprt = &D_8015ADC8[buf][0];
        setXY0( sprt, x + 160, y );
        addPrim( ot, sprt );
        setRGB0( sprt, rec->unk_10, rec->unk_10, rec->unk_10 );
        addPrim( ot, &D_8015AD98[buf][0] );
        sprt = &D_8015ADC8[buf][1];
        setXY0( sprt, x, y );
        addPrim( ot, sprt );
        setRGB0( sprt, rec->unk_10, rec->unk_10, rec->unk_10 );
        addPrim( ot, &D_8015AD98[buf][1] );
    }
}

/*
================
func_80158BC8

Init handler: takes the first free record for handler n with unk_C and unk_1C at -0x800, and
sets up both buffers' two sprites (320 x 384, each with a texture window of its 128 x 128
tile), their draw mode, and a texture window of the whole page after them
================
*/
void func_80158BC8( s32 n )
{
    RECT            tw[3] = { { 0, 0, 128, 128 }, { 0, 128, 128, 128 }, { 0, 0, 256, 256 } };
    unk800D2D38_t   *rec;
    SPRT            *sprt;
    s32             i;
    s32             buf;
    s32             j;
    s32             row;

    rec = D_8015A108;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            rec->unk_C = -0x800;
            rec->unk_1C = -0x800;
            // RULE-EXCEPTION: R31, setSprt stores the length alone (sb); retail writes the
            // whole tag word, length 4 and no link, then code 0x64
            for ( buf = 0; buf < 2; buf++ ) {
                for ( j = 0; j < 2; j++ ) {
                    sprt = &D_8015AB28[buf][j];
                    sprt->tag = 4 << 24;
                    setcode( sprt, 0x64 );
                    sprt->clut = getClut( 0, 488 );
                    // BUG: row is never set (retail reads a saved register that nothing writes);
                    // the texture windows say j was meant
                    setUV0( sprt, 0, row * 128 );
                    setWH( sprt, 320, 384 );
                    setStgTexWindow( &D_8015AB78[buf][j], &tw[j] );
                }
                setStgDrawMode( &D_8015AB10[buf], 0, 1, getTPage( 0, 1, 832, 0 ) );
                setStgTexWindow( &D_8015AC80[buf], &tw[2] );
            }
            return;
        }
    }
}

/*
================
func_80158E48

Update handler of func_80158BC8's record: adds the buffer's page window, both sprites with
their texture windows and the draw mode to ordering table 0 (entry 511), the sprites at
unk_C / 16 and unk_1C / 16 below the screen offset. While script variable 4 is 0, variable 3
(their brightness) goes up by 1 a frame to 0x80. Both offsets scroll against the player's z
step, the second at half the speed, and wrap in -0x800..0
================
*/
void func_80158E48( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf )
{
    SPRT        *sprt;
    u_long      *ot;
    s32         x;
    s32         y;
    s32         step;
    s32         dy;
    s32         bright;
    s32         j;

    ot = arg->unk_0[0] + 511;
    x = D_8015F634->unk_3C->screenX;
    y = D_8015F634->unk_3C->screenY;
    step = D_8015F634->unk_18->unk_410->unk_8;
    if ( rec->unk_4 < 0 ) {
        rec->unk_4 = 0;
        return;
    }
    addPrim( ot, &D_8015AC80[buf] );
    for ( j = 0; j < 2; j++ ) {
        sprt = &D_8015AB28[buf][j];
        if ( j == 0 ) {
            dy = rec->unk_C / 16;
        } else {
            dy = rec->unk_1C / 16;
        }
        setXY0( sprt, x, dy + y );
        if ( D_8015F634->unk_44->unk_0[4].n == 0 && D_8015F634->unk_44->unk_0[3].n != 0x80 ) {
            D_8015F634->unk_44->unk_0[3].n++;
        }
        bright = D_8015F634->unk_44->unk_0[3].n;
        setRGB0( sprt, bright, bright, bright );
        addPrim( ot, sprt );
        addPrim( ot, &D_8015AB78[buf][j] );
    }
    addPrim( ot, &D_8015AB10[buf] );
    rec->unk_C -= ( step << 4 ) >> 1;
    rec->unk_1C -= ( step << 4 ) >> 2;
    if ( rec->unk_C < -0x800 ) {
        rec->unk_C += 0x800;
    }
    if ( rec->unk_1C < -0x800 ) {
        rec->unk_1C += 0x800;
    }
    if ( rec->unk_C > 0 ) {
        rec->unk_C -= 0x800;
    }
    if ( rec->unk_1C > 0 ) {
        rec->unk_1C -= 0x800;
    }
}

/*
================
func_8015911C

Init handler: clears the turns of the whole and of the row and the row's translation, takes
the first free record for handler n with unk_10 cleared, and sets up the 11 quads of the row:
each at z -850 + 170 i, unturned, its point at 0, -64, 512 and at scale 1 x 1, and both
buffers' textured quads
================
*/
void func_8015911C( s32 n )
{
    unk800D2D38_t   *rec;
    POLY_FT4        *poly;
    s32             i;
    s32             buf;
    s32             j;

    D_8015AD60.vz = 0;
    D_8015AD60.vy = 0;
    D_8015AD60.vx = 0;
    D_8015ABA8.vz = 0;
    D_8015ABA8.vy = 0;
    D_8015ABA8.vx = 0;
    D_8015ACF8.vz = 0;
    D_8015ACF8.vy = 0;
    D_8015ACF8.vx = 0;
    rec = D_8015A108;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            rec->unk_10 = 0;
            // RULE-EXCEPTION: R31, setPolyFT4 stores the length alone (sb); retail writes the
            // whole tag word, length 9 and no link, then code 0x2D
            for ( buf = 0; buf < 2; buf++ ) {
                for ( j = 0; j < 11; j++ ) {
                    D_8015AC98[j].vz = -850 + j * 170;
                    D_8015AC08[j].vx = 0;
                    D_8015AC08[j].vy = -64;
                    D_8015AC08[j].vz = 512;
                    D_8015ABB0[j].vx = 0x1000;
                    D_8015ABB0[j].vy = 0x1000;
                    D_8015ABB0[j].vz = 0;
                    D_8015AC98[j].vx = 0;
                    D_8015AC98[j].vy = 0;
                    poly = &D_8015AE18[buf][j];
                    poly->tag = 9 << 24;
                    setcode( poly, 0x2D );
                    poly->tpage = getTPage( 0, 1, 960, 0 );
                    poly->clut = getClut( 0, 490 );
                    setUV4( poly, 0, 0, 16, 0, 0, 160, 16, 160 );
                }
            }
            return;
        }
    }
}

INCLUDE_ASM("asm/cdstg106/nonmatchings/98B4", func_801592C0);

#ifdef NON_MATCHING
/*
================
func_801592C0

Update handler of func_8015911C's record: the 11 quads of the row. Each one is placed in the
view: its point turned by D_8015AD60, then the row's turn D_8015ABA8 and its scale about it,
then its own turn D_8015AC98; its quad (shape D_8015A088) goes into entry 1 of ordering table
0. For the first 97 frames each quad's scale grows by 0x80 in z a frame

Parked, 3 words off: the shape pointer set after i (in the for's init) shortens its life by one
insn, which puts it ahead of ot in global-alloc (s5 / s6 as retail). Left: the loop pass hoists
addPrim's 0xFF000000 (-dL: life 6, moved last), so reload rebuilds it in the spill register a3;
retail builds it in the loop (a1), i.e. retail's loop has a few more insns or one more movable
ahead of it. Declaration orders, m[0][1] for the +2 rows, other poly / scale spellings: no change.
Lane 105: retail's a1 is not a reload (reload avoids a1, which the calls' arguments use explicitly,
and picks a3 as here), so retail never hoisted the constant. -dL: life 6 (savings 1) is moved and
life 2 (savings 2) is not, so 20 <= threshold <= 29 against 117 insns; retail's loop had more than
6 x threshold insns, or its two masks were still separate pseudos before the loop pass. The GTE
macros are inline_c.h's (inline_o.h would add moves to $12, not in retail). Permuter (default, 20
minutes): 2215 -> 2200 only
================
*/
void func_801592C0( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf )
{
    SVECTOR     *shape;
    u_long      *ot;
    POLY_FT4    *poly;
    s32         i;

    ot = &arg->unk_0[0][1];
    if ( rec->unk_4 < 0 ) {
        rec->unk_4 = 0;
        return;
    }
    D_8015F634->RotMatrix( &D_8015AD60, &D_8015AD78 );
    for ( i = 0, shape = D_8015A088; i < 11; i++ ) {
        gte_SetRotMatrix( &D_8015AD78 );
        gte_SetTransMatrix( &D_8015AD78 );
        gte_ApplyRotMatrix( &D_8015AC08[i], &D_8015AD68 );
        D_8015F634->TransMatrix( &D_8015AC60, &D_8015AD68 );
        D_8015F634->RotMatrix( &D_8015ABA8, &D_8015AC60 );
        gte_ldclmv( &D_8015AC60 );
        gte_rtir();
        gte_stclmv( &D_8015AC60 );
        gte_ldclmv( (char *)&D_8015AC60 + 2 );
        gte_rtir();
        gte_stclmv( (char *)&D_8015AC60 + 2 );
        gte_ldclmv( (char *)&D_8015AC60 + 4 );
        gte_rtir();
        gte_stclmv( (char *)&D_8015AC60 + 4 );
        // BUG: ScaleMatrix and TransMatrix take a VECTOR (longs); the scale and D_8015ACF8 are
        // SVECTORs
        D_8015F634->ScaleMatrix( &D_8015AC60, &D_8015ABB0[i] );
        D_8015F634->RotMatrix( &D_8015AC98[i], &D_8015AD00 );
        D_8015F634->TransMatrix( &D_8015AD00, &D_8015ACF8 );
        gte_SetRotMatrix( &D_8015AD00 );
        gte_SetTransMatrix( &D_8015AD00 );
        gte_ldclmv( &D_8015AC60 );
        gte_rtir();
        gte_stclmv( &D_8015AC60 );
        gte_ldclmv( (char *)&D_8015AC60 + 2 );
        gte_rtir();
        gte_stclmv( (char *)&D_8015AC60 + 2 );
        gte_ldclmv( (char *)&D_8015AC60 + 4 );
        gte_rtir();
        gte_stclmv( (char *)&D_8015AC60 + 4 );
        gte_SetRotMatrix( &D_8015AC60 );
        gte_SetTransMatrix( &D_8015AC60 );
        poly = &D_8015AE18[buf][i];
        gte_ldv0( &shape[0] );
        gte_rtps();
        gte_stsxy( &poly->x0 );
        gte_ldv0( &shape[1] );
        gte_rtps();
        gte_stsxy( &poly->x1 );
        gte_ldv0( &shape[2] );
        gte_rtps();
        gte_stsxy( &poly->x2 );
        gte_ldv0( &shape[3] );
        gte_rtps();
        gte_stsxy( &poly->x3 );
        addPrim( ot, poly );
        if ( rec->unk_10 <= 96 ) {
            D_8015ABB0[i].vz += 0x80;
        }
    }
    rec->unk_10++;
}
#endif

/*
================
func_80159804

The first actor of the map whose definition has the given kind, or the number of actors
================
*/
s32 func_80159804( s32 kind )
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
func_80159860

Takes the first free one of the 32 actor slots D_8015AD20: its index, or -1 when all are taken
================
*/
s32 func_80159860( void )
{
    s32 i;

    for ( i = 0; i < 32; i++ ) {
        if ( D_8015AD20[i] == 0 ) {
            D_8015AD20[i] = 1;
            return i;
        }
    }
    return -1;
}

/*
================
func_801598A4

Init handler: frees all 32 actor slots, then takes the first free record for handler n with
unk_10 cleared
================
*/
void func_801598A4( s32 n )
{
    unk800D2D38_t   *rec;
    s32             slot;
    s32             i;

    for ( slot = 31; slot >= 0; slot-- ) {
        D_8015AD20[slot] = 0;
    }
    rec = D_8015A108;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            rec->unk_10 = 0;
            return;
        }
    }
}

/*
================
func_8015990C

Update handler of func_801598A4's record: every script variable 2 frames, a record of handler 5
for a free actor slot, at script variables 3 / 4 (in tiles) and with a step of length variable 5
in a random direction; the actor of kind variable 0 + its slot is shown at scale 0
================
*/
void func_8015990C( unk800D2D38_t *rec )
{
    unk800D2D38_t   *spawn;
    s32             i;
    s32             slot;
    s32             angle;

    if ( rec->unk_4 < 0 ) {
        rec->unk_4 = 0;
        return;
    }
    if ( rec->unk_10 % D_8015F634->unk_44->unk_0[2].n == 0 ) {
        spawn = D_8015A108;
        for ( i = 0; i < 32; i++, spawn++ ) {
            if ( spawn->unk_4 == 0 ) {
                slot = spawn->unk_10 = func_80159860();
                if ( slot == -1 ) {
                    break;
                }
                spawn->unk_4 = 5;
                spawn->unk_8 = D_8015F634->unk_44->unk_0[3].n * 16;
                spawn->unk_C = D_8015F634->unk_44->unk_0[4].n * 16;
                spawn->unk_18 = 0;
                angle = D_8015F634->rand() & 0xFFF;
                spawn->unk_14 = D_8015F634->unk_44->unk_0[5].n * D_8015F634->rsin( angle ) / 4096;
                spawn->unk_16 = D_8015F634->unk_44->unk_0[5].n * D_8015F634->rcos( angle ) / 4096;
                spawn->unk_0 = NULL;
                i = func_80159804( spawn->unk_10 + D_8015F634->unk_44->unk_0[0].n );
                D_8015F634->unk_2C[i].unk_3C.unk_0 |= 0x40;
                D_8015F634->unk_2C[i].unk_7C = 0;
                D_8015F634->unk_2C[i].unk_80 = 0;
                break;
            }
        }
    }
    rec->unk_10++;
}

/*
================
func_80159B5C

Update handler of func_8015990C's records: moves the actor of kind script variable 0 + the slot
by the record's step, grows it by variable 1 a frame, and frees the slot and the record after
variable 6 frames
================
*/
void func_80159B5C( unk800D2D38_t *rec )
{
    s32 i;

    i = func_80159804( rec->unk_10 + D_8015F634->unk_44->unk_0[0].n );
    rec->unk_8 += rec->unk_14;
    rec->unk_C += rec->unk_16;
    D_8015F634->unk_2C[i].unk_3C.unk_4 = rec->unk_8 / 16;
    D_8015F634->unk_2C[i].unk_3C.unk_8 = rec->unk_C / 16;
    D_8015F634->unk_2C[i].unk_7C += D_8015F634->unk_44->unk_0[1].n;
    D_8015F634->unk_2C[i].unk_80 += D_8015F634->unk_44->unk_0[1].n;
    if ( ++rec->unk_18 >= D_8015F634->unk_44->unk_0[6].n ) {
        D_8015AD20[rec->unk_10] = 0;
        rec->unk_4 = 0;
    }
}

/*
================
func_80159C94

Puts id into the first free record of the map's 32 (unk_4 0), without an animation and with
unk_10 cleared
================
*/
void func_80159C94( s32 id )
{
    unk800D2D38_t *rec;
    s32 i;

    rec = D_8015A108;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = id;
            rec->unk_0 = NULL;
            rec->unk_10 = 0;
            return;
        }
    }
}

/*
================
func_80159CE0

Update handler of func_80159C94's record: puts the actor of kind 10 just above the one of kind
9, by that one's height (unk_80 scaled to 255)
================
*/
void func_80159CE0( void )
{
    s32 below;
    s32 above;
    s32 height;

    below = func_80159804( 9 );
    above = func_80159804( 10 );
    height = D_8015F634->unk_2C[below].unk_80 * 255 / 4096;
    D_8015F634->unk_2C[above].unk_3C.unk_8 = D_8015F634->unk_2C[below].unk_3C.unk_8 - height - 2;
}

// the handlers main runs, by script argument
unkStageHandler_t D_8015A0A8[6] = {
    { func_801588B4, func_80158A1C },
    { func_80158BC8, func_80158E48 },
    { func_8015911C, func_801592C0 },
    { func_801598A4, func_8015990C },
    { NULL, func_80159B5C },
    { func_80159C94, func_80159CE0 },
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
        D_8015A0A8[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_8015A0A8[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}
