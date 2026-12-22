// F068.c -- BIN\CDSTG.BIN entry 73, the program of map 73; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include <inline_c.h>
#include "cdstg073/F068.h"

// the map data (main reads it through the descriptor at its start); the literals of the C
// functions follow it in .rodata

INCLUDE_RODATA("asm/cdstg073/nonmatchings/F068", D_8014F040);

INCLUDE_RODATA("asm/cdstg073/nonmatchings/F068", D_8014F088);

INCLUDE_RODATA("asm/cdstg073/nonmatchings/F068", D_8014F08C);

INCLUDE_RODATA("asm/cdstg073/nonmatchings/F068", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg073/nonmatchings/F068", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg073/nonmatchings/F068", D_8014F0D8);

INCLUDE_RODATA("asm/cdstg073/nonmatchings/F068", D_8014F0DC);

INCLUDE_RODATA("asm/cdstg073/nonmatchings/F068", D_8014F0E0);

INCLUDE_RODATA("asm/cdstg073/nonmatchings/F068", D_8014F0E4);

INCLUDE_RODATA("asm/cdstg073/nonmatchings/F068", D_8014F0E8);

INCLUDE_RODATA("asm/cdstg073/nonmatchings/F068", D_8014F214);

INCLUDE_RODATA("asm/cdstg073/nonmatchings/F068", D_8014F218);

INCLUDE_RODATA("asm/cdstg073/nonmatchings/F068", D_8014F34C);

INCLUDE_RODATA("asm/cdstg073/nonmatchings/F068", D_8014F350);

INCLUDE_RODATA("asm/cdstg073/nonmatchings/F068", D_80151888);

INCLUDE_RODATA("asm/cdstg073/nonmatchings/F068", D_8015188C);

INCLUDE_RODATA("asm/cdstg073/nonmatchings/F068", D_80151890);

INCLUDE_RODATA("asm/cdstg073/nonmatchings/F068", D_80151894);

INCLUDE_RODATA("asm/cdstg073/nonmatchings/F068", D_80151920);

INCLUDE_RODATA("asm/cdstg073/nonmatchings/F068", D_80151924);

INCLUDE_RODATA("asm/cdstg073/nonmatchings/F068", D_80151928);

INCLUDE_RODATA("asm/cdstg073/nonmatchings/F068", D_80151948);

INCLUDE_RODATA("asm/cdstg073/nonmatchings/F068", D_8015194C);

/*
================
func_8015E068

Init handler: unless a record already runs handler 1, takes the first free record for handler n
(its scroll unk_8, unk_C at 0) and sets up both buffers' screen sprite and its draw mode
================
*/
void func_8015E068( s32 n )
{
    progRec_t   *rec;
    SPRT            *sprt;
    s32             i;
    s32             buf;

    rec = D_8015F590;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 1 ) {
            return;
        }
    }
    rec = D_8015F590;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = NULL;
            rec->unk_8 = 0;
            rec->unk_C = 0;
            // RULE-EXCEPTION: R31, setSprt and setShadeTex( sprt, 1 ) store the length alone (sb)
            // and the code twice; retail writes the whole tag word, length 4 and no link, and code
            // 0x65 once
            for ( buf = 0; buf < 2; buf++ ) {
                sprt = &D_80162C10[buf];
                sprt->tag = 4 << 24;
                setcode( sprt, 0x65 );
                sprt->clut = getClut( 0, 487 );
                setWH( sprt, 320, 240 );
                setStgDrawMode( &D_801615C8[buf], 0, 1, getTPage( 0, 1, 768, 0 ) );
            }
            return;
        }
    }
}

/*
================
func_8015E154

Update handler of func_8015E068's record: adds the screen sprite, its texture scrolled by the
record's unk_8, unk_C (in 16ths; an odd offset moves the sprite back by one instead), and its
draw mode to the ordering table
================
*/
void func_8015E154( progRec_t *rec, unkStageArg_t *arg, s32 buf )
{
    u_long  *ot;
    SPRT    *sprt;
    s32     x;
    s32     y;
    u32     u;
    u32     v;

    ot = arg->unk_0[0];
    x = mainIface->settings->screenX;
    y = mainIface->settings->screenY;
    if ( mainIface->runFlags & RUNF_BATTLE ) {
        return;
    }
    u = rec->unk_8 / 16 % 256;
    v = rec->unk_C / 16 % 256;
    sprt = &D_80162C10[buf];
    setXY0( sprt, x - ( u & 1 ), y - ( v & 1 ) );
    setUV0( sprt, u & 0xFE, v & 0xFE );
    addPrim( &ot[511], sprt );
    addPrim( &ot[511], &D_801615C8[buf] );
}

/*
================
func_8015E2A0

Init handler: takes the first free record for handler n, with its own animation record
(resource 402, entry 1) at the screen's centre
================
*/
void func_8015E2A0( s32 n )
{
    progRec_t *rec;
    s32 i;

    rec = D_8015F590;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = &D_8015F990[i];
            rec->anim->flags = 0x1002;
            rec->anim->depth = 0;
            rec->anim->resId = 402;
            rec->anim->entry = 1;
            rec->anim->pos.vx = 0;
            rec->anim->pos.vy = 0;
            rec->anim->pos.vz = 0;
            return;
        }
    }
}

/*
================
func_8015E348
================
*/
void func_8015E348( progRec_t *rec )
{
    if ( rec->id < 0 ) {
        rec->id = 0;
    }
}

/*
================
func_8015E364

Init handler: takes the first free record for handler n, with its own animation record
(resource 402, entry 2) and a timer of 3200 (unk_10); at 200, 200 unless scriptBlock.unk_54 is
set, else at the screen's centre
================
*/
void func_8015E364( s32 n )
{
    progRec_t *rec;
    s32 i;

    rec = D_8015F590;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->unk_10 = 3200;
            rec->anim = &D_8015F990[i];
            rec->anim->flags = 0x1002;
            rec->anim->depth = 1;
            rec->anim->resId = 402;
            rec->anim->entry = 2;
            if ( mainIface->script->unk_54 == 0 ) {
                rec->anim->pos.vx = 200;
                rec->anim->pos.vy = 200;
            } else {
                rec->anim->pos.vx = 0;
                rec->anim->pos.vy = 0;
            }
            rec->anim->pos.vz = 0;
            return;
        }
    }
}

/*
================
func_8015E450

Update handler of func_8015E364's record: turns it off once unk_4 < 0; unless scriptBlock.unk_54
is set, while its animation is right of the centre, moves it to the timer / 16 on both axes and
counts the timer down by 4
================
*/
void func_8015E450( progRec_t *rec )
{
    if ( rec->id < 0 ) {
        rec->id = 0;
    }
    if ( mainIface->script->unk_54 == 0 && rec->anim->pos.vx > 0 ) {
        rec->anim->pos.vx = rec->unk_10 / 16;
        rec->anim->pos.vy = rec->unk_10 / 16;
        rec->unk_10 -= 4;
    }
}

/*
================
func_8015E4F0

Init handler: a record that runs handler 4 switches to handler n; else takes the first free
record for handler n and sets up both buffers' two 8 x 8 grids of semi-transparent textured
quads (their points D_80161398 and D_801629E0: 128 apart, rising and sinking by 16 a step) and
their texture windows
================
*/
void func_8015E4F0( s32 n )
{
    RECT            tw[3] = { { 0, 0, 128, 128 }, { 0, 0, 256, 256 }, { 0, 0, 256, 256 } };
    progRec_t   *rec;
    POLY_FT4        *poly;
    SVECTOR         *v;
    s32             count;
    s32             i;
    s32             buf;
    s32             col;

    count = 0;
    for ( i = 0; i < 32; i++ ) {
        if ( D_8015F590[i].id == 4 ) {
            D_8015F590[i].id = n;
            count++;
        }
    }
    if ( count != 0 ) {
        return;
    }
    rec = D_8015F590;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = NULL;
            // RULE-EXCEPTION: R31, setPolyFT4, setSemiTrans and setShadeTex store the length
            // alone (sb) and the code three times; retail writes the whole tag word, length 9 and
            // no link, and code 0x2F once
            for ( buf = 0; buf < 2; buf++ ) {
                // RULE-EXCEPTION: R30, the record loop's i counts the grid's rows as well: retail
                // keeps both in one register (t0), and a row variable of its own moves it
                for ( i = 0; i < 8; i++ ) {
                    for ( col = 0; col < 8; col++ ) {
                        poly = &D_8015FF98[buf][i * 8 + col];
                        poly->tag = 9 << 24;
                        setcode( poly, 0x2F );
                        poly->tpage = getTPage( 0, 1, 832, 0 );
                        poly->clut = getClut( 0, 488 );
                        v = &D_80161398[i * 8 + col];
                        v->vx = i * 128;
                        v->vy = -16 * col;
                        v->vz = 0x400 - col * 128;
                        poly = &D_801615E0[buf][i * 8 + col];
                        poly->tag = 9 << 24;
                        setcode( poly, 0x2F );
                        poly->tpage = getTPage( 0, 1, 832, 0 );
                        poly->clut = getClut( 0, 488 );
                        v = &D_801629E0[i * 8 + col];
                        v->vy = col * 16;
                        v->vx = i * 128;
                        v->vz = 0x400 - col * 128;
                    }
                }
                setStgTexWindow( &D_80161598[buf][0], &tw[2] );
                setStgTexWindow( &D_80161598[buf][1], &tw[1] );
                setStgTexWindow( &D_80162BE0[buf][0], &tw[2] );
                setStgTexWindow( &D_80162BE0[buf][1], &tw[1] );
            }
            return;
        }
    }
}

INCLUDE_ASM("asm/cdstg073/nonmatchings/F068", func_8015E8BC);

#ifdef NON_MATCHING
/*
================
func_8015E8BC

Update handler of func_8015E4F0's record: unless main's flag 0x40000000 is set (a record turned
off is freed), projects both grids (each quad 128 wide and deep, the first one stepping down by
16, the second up) into entry 1 of the first ordering table, inside their texture windows; the
texture scrolls by scriptBlock.unk_50 a frame (the frame count D_8015F52C)

Parked: retail has a 0x18-byte frame of which only the SVECTOR at sp+0 is used (an unused stack
area, AGENTS.md deferred list), and loads scriptBlock.unk_50 before the ordering table
================
*/
void func_8015E8BC( progRec_t *rec, unkStageArg_t *arg, s32 buf )
{
    SVECTOR     v;
    u_long      *ot;
    POLY_FT4    *poly;
    SVECTOR     *p;
    s32         speed;
    s32         row;
    s32         col;
    s32         u;

    if ( mainIface->runFlags & RUNF_BATTLE ) {
        return;
    }
    if ( rec->id < 0 ) {
        rec->id = 0;
        return;
    }
    speed = mainIface->script->unk_50;
    ot = arg->unk_0[0];
    addPrim( &ot[1], &D_80161598[buf][1] );
    for ( row = 0; row < 8; row++ ) {
        u = row % 2 * 64;
        for ( col = 0; col < 8; col++ ) {
            p = &D_80161398[row * 8 + col];
            poly = &D_8015FF98[buf][row * 8 + col];
            setVector( &v, p->vx - 512, p->vy, p->vz );
            gte_ldv0( &v );
            gte_rtps();
            gte_stsxy( &poly->x0 );
            setVector( &v, p->vx - 384, p->vy, p->vz );
            gte_ldv0( &v );
            gte_rtps();
            gte_stsxy( &poly->x1 );
            setVector( &v, p->vx - 512, p->vy - 16, p->vz - 128 );
            gte_ldv0( &v );
            gte_rtps();
            gte_stsxy( &poly->x2 );
            setVector( &v, p->vx - 384, p->vy - 16, p->vz - 128 );
            gte_ldv0( &v );
            gte_rtps();
            gte_stsxy( &poly->x3 );
            poly->u0 = poly->u2 = u;
            poly->u1 = poly->u3 = u + 64;
            poly->v0 = poly->v1 = ( -D_8015F52C * speed & 0x7F ) + col % 2 * 64;
            poly->v2 = poly->v3 = ( -D_8015F52C * speed & 0x7F ) + col % 2 * 64 + 64;
            addPrim( &ot[1], poly );
        }
    }
    addPrim( &ot[1], &D_80161598[buf][0] );
    addPrim( &ot[1], &D_80162BE0[buf][1] );
    for ( row = 0; row < 8; row++ ) {
        u = row % 2 * 64;
        for ( col = 0; col < 8; col++ ) {
            p = &D_801629E0[row * 8 + col];
            poly = &D_801615E0[buf][row * 8 + col];
            setVector( &v, p->vx - 512, p->vy, p->vz );
            gte_ldv0( &v );
            gte_rtps();
            gte_stsxy( &poly->x0 );
            setVector( &v, p->vx - 384, p->vy, p->vz );
            gte_ldv0( &v );
            gte_rtps();
            gte_stsxy( &poly->x1 );
            setVector( &v, p->vx - 512, p->vy + 16, p->vz - 128 );
            gte_ldv0( &v );
            gte_rtps();
            gte_stsxy( &poly->x2 );
            setVector( &v, p->vx - 384, p->vy + 16, p->vz - 128 );
            gte_ldv0( &v );
            gte_rtps();
            gte_stsxy( &poly->x3 );
            poly->u0 = poly->u2 = u;
            poly->u1 = poly->u3 = u + 64;
            poly->v0 = poly->v1 = ( -D_8015F52C * speed & 0x7F ) + col % 2 * 64;
            poly->v2 = poly->v3 = ( -D_8015F52C * speed & 0x7F ) + col % 2 * 64 + 64;
            addPrim( &ot[1], poly );
        }
    }
    addPrim( &ot[1], &D_80162BE0[buf][0] );
    D_8015F52C++;
}
#endif

/*
================
func_8015EEDC

Puts id into the first free record of the map's 32 (unk_4 0), without an animation and with
unk_10 cleared
================
*/
void func_8015EEDC( s32 id )
{
    progRec_t *rec;
    s32 i;

    rec = D_8015F590;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = id;
            rec->anim = NULL;
            rec->unk_10 = 0;
            return;
        }
    }
}

/*
================
func_8015EF28

Update handler: a record turned off (unk_4 < 0) is freed; else every other frame gives the first
free record handler 6 at a random point 200 from the centre (in 16ths), moving out in 32 frames
(64 while scriptBlock.unk_58 is set), with its own animation record (resource 403, entry 20)
================
*/
void func_8015EF28( progRec_t *rec )
{
    progRec_t   *spark;
    s32             i;
    s32             angle;

    if ( rec->id < 0 ) {
        rec->id = 0;
        return;
    }
    if ( !( rec->unk_10 & 1 ) ) {
        spark = D_8015F590;
        for ( i = 0; i < 32; i++, spark++ ) {
            if ( spark->id == 0 ) {
                spark->id = 6;
                angle = mainIface->rand() & 0xFFF;
                spark->unk_8 = mainIface->rsin( angle ) * 200 / 4096 * 16;
                spark->unk_C = mainIface->rcos( angle ) * 200 / 4096 * 16;
                if ( mainIface->script->unk_58 == 0 ) {
                    spark->unk_14 = spark->unk_8 / 32;
                    spark->unk_16 = spark->unk_C / 32;
                    spark->unk_10 = 32;
                } else {
                    spark->unk_14 = spark->unk_8 / 64;
                    spark->unk_16 = spark->unk_C / 64;
                    spark->unk_10 = 64;
                }
                spark->anim = &D_8015F990[i];
                spark->anim->flags = 0x1002;
                spark->anim->depth = 3;
                spark->anim->resId = 403;
                spark->anim->entry = 20;
                spark->anim->pos.vx = spark->unk_8 / 16;
                spark->anim->pos.vy = spark->unk_C / 16;
                spark->anim->pos.vz = 0;
                break;
            }
        }
    }
    rec->unk_10++;
}

/*
================
func_8015F19C

Update handler: moves the record's point (unk_8, unk_C, in 16ths) by -unk_14 / -unk_16 and
places its animation there, for unk_10 frames; then the record ends
================
*/
void func_8015F19C( progRec_t *rec )
{
    rec->unk_8 -= rec->unk_14;
    rec->unk_C -= rec->unk_16;
    rec->anim->pos.vx = rec->unk_8 / 16;
    rec->anim->pos.vy = rec->unk_C / 16;
    if ( --rec->unk_10 <= 0 ) {
        rec->id = 0;
    }
}

// the handlers main runs, by script argument
unkStageHandler_t D_8015F530[6] = {
    { func_8015E068, func_8015E154 },
    { func_8015E2A0, func_8015E348 },
    { func_8015E364, func_8015E450 },
    { func_8015E4F0, func_8015E8BC },
    { func_8015EEDC, func_8015EF28 },
    { NULL, func_8015F19C },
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
    progRec_t *rec;

    if ( argc != 0 ) {
        D_8015F530[argc - 1].unk_0( argc );
    } else {
        rec = mainIface->rec;
        if ( rec->id != 0 ) {
            D_8015F530[ABS( rec->id ) - 1].unk_4( rec, argv, mainIface->buf );
        }
    }
}
