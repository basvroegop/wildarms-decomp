// 4C98.c -- BIN\CDSTG.BIN entry 1, the program of map 1; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include <inline_c.h>
#include "cdstg001/4C98.h"

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_8014F040);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_8014F088);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_8014F08C);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_8014F0C0);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_8014F0C4);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_8014F0C8);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_8014F0CC);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_8014F0D0);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_8014F1FC);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_8014F200);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_8014F280);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_8014F284);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_8014FEC0);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_8014FEC4);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_8014FEC8);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_8014FECC);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_8014FED0);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_8015010C);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_80150110);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_80150114);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_80150178);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_8015017C);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_80150180);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_801501E4);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_80150204);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_80150224);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_80150244);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_80150264);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_80150284);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_801502A4);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_801502C4);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_801502E4);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_80150304);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_80150324);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_80150344);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_80150364);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_80150384);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_801503A4);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_801503C4);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_801503E4);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_80150404);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_80150424);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_80150444);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_80150464);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_80150484);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_801504A4);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_801504C4);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_801504E4);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_80150504);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_80150508);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_80150514);

INCLUDE_RODATA("asm/cdstg001/nonmatchings/4C98", D_80150518);

/*
================
func_80153C98

Init handler: a record that runs handler 1 switches to handler n; else takes the first free
record for handler n with its scroll unk_8 / unk_C cleared, and sets up both buffers' 5 x 6
grid of semi-transparent textured quads (their points D_80155990: 64 apart, from -200, -160)
and two texture windows (the 128 x 128 tile and the whole page)
================
*/
void func_80153C98( s32 n )
{
    RECT            tw[2] = { { 0, 0, 128, 128 }, { 0, 0, 256, 256 } };
    unk800D2D38_t   *rec;
    POLY_FT4        *poly;
    SVECTOR         *v;
    s32             i;
    s32             j;
    s32             buf;

    j = 0;
    rec = D_80154628;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 1 ) {
            rec->unk_4 = n;
            j++;
        }
    }
    if ( j != 0 ) {
        return;
    }
    rec = D_80154628;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            rec->unk_8 = 0;
            rec->unk_C = 0;
            // RULE-EXCEPTION: R31, setPolyFT4 and setSemiTrans store the length alone (sb) and
            // the code twice; retail writes the whole tag word, length 9 and no link, then code
            // 0x2D
            for ( buf = 0; buf < 2; buf++ ) {
                // RULE-EXCEPTION: R30, the generic locals again: j (the records switched) counts
                // the rows and i (the record index) the columns; retail keeps each pair in one
                // register (a3, a1), and row and column locals of their own move them
                for ( j = 0; j < 5; j++ ) {
                    for ( i = 0; i < 6; i++ ) {
                        poly = &D_80155030[buf][j * 6 + i];
                        poly->tag = 9 << 24;
                        setcode( poly, 0x2D );
                        poly->tpage = getTPage( 0, 1, 448, 0 );
                        poly->clut = getClut( 0, 482 );
                        v = &D_80155990[j * 6 + i];
                        v->vx = i * 64 - 200;
                        v->vy = j * 64 - 160;
                        v->vz = 0;
                    }
                }
                setStgTexWindow( &D_80155A80[buf][0], &tw[0] );
                setStgTexWindow( &D_80155A80[buf][1], &tw[1] );
            }
            return;
        }
    }
}

INCLUDE_ASM("asm/cdstg001/nonmatchings/4C98", func_80153F40);

#ifdef NON_MATCHING
/*
================
func_80153F40

Update handler of func_80153C98's record: unless main's flags 0x40000000, or while the layer
record's unk_0 is set or the player record's unk_F2 is 2 or 3, projects the grid into ordering
table 0 (entry 511) inside the tile's texture window, each quad 64 x 64 with a quarter of the
tile, the texture scrolled by unk_8 / 16 and unk_C / 16; then, unless main's flags 4, the
scroll moves on by 8 plus 16 times the player record's x and z steps

Parked: exact except the frame. Retail has a 0x20-byte frame of which only the SVECTOR at sp+0
is used: 16 unused bytes at sp+8 (a VECTOR's size), as in the grid updates of cdstg073 / 125
(func_8015E8BC, func_80156C2C); no sibling has a real local in that slot (decision B2, deferred)
================
*/
void func_80153F40( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf )
{
    SVECTOR     v;
    u_long      *ot;
    POLY_FT4    *poly;
    SVECTOR     *p;
    s32         u;
    s32         w;
    s32         i;
    s32         j;

    if ( D_8015F634->unk_10 & 0x40000000 ) {
        return;
    }
    if ( D_8015F634->unk_38->unk_0 != 0 ) {
        return;
    }
    u = rec->unk_8 / 16;
    w = rec->unk_C / 16;
    if ( D_8015F634->unk_18->unk_410->unk_F2 == 2 || D_8015F634->unk_18->unk_410->unk_F2 == 3 ) {
        return;
    }
    ot = arg->unk_0[0];
    addPrim( &ot[511], &D_80155A80[buf][1] );
    for ( j = 0; j < 5; j++ ) {
        for ( i = 0; i < 6; i++ ) {
            p = &D_80155990[j * 6 + i];
            poly = &D_80155030[buf][j * 6 + i];
            v.vz = p->vz;
            v.vx = p->vx;
            v.vy = p->vy;
            gte_ldv0( &v );
            gte_rtps();
            gte_stsxy( &poly->x0 );
            v.vx = p->vx + 64;
            v.vy = p->vy;
            gte_ldv0( &v );
            gte_rtps();
            gte_stsxy( &poly->x1 );
            v.vx = p->vx;
            v.vy = p->vy + 64;
            gte_ldv0( &v );
            gte_rtps();
            gte_stsxy( &poly->x2 );
            v.vx = p->vx + 64;
            v.vy = p->vy + 64;
            gte_ldv0( &v );
            gte_rtps();
            gte_stsxy( &poly->x3 );
            poly->u0 = poly->u2 = ( u & 0x7F ) + i % 2 * 64;
            poly->u1 = poly->u3 = ( u & 0x7F ) + i % 2 * 64 + 64;
            poly->v0 = poly->v1 = ( w & 0x7F ) + j % 2 * 64;
            poly->v2 = poly->v3 = ( w & 0x7F ) + j % 2 * 64 + 64;
            addPrim( &ot[511], poly );
        }
    }
    addPrim( &ot[511], &D_80155A80[buf][0] );
    if ( !( D_8015F634->unk_10 & 4 ) ) {
        rec->unk_8 += 8 + D_8015F634->unk_18->unk_410->unk_4 * 16;
        rec->unk_C += 8 + D_8015F634->unk_18->unk_410->unk_8 * 16;
    }
}
#endif

// the handlers main runs, by script argument
unkStageHandler_t D_801545EC[1] = {
    { func_80153C98, func_80153F40 },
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
        D_801545EC[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_801545EC[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}
