// CBAC.c -- BIN\CDSTG.BIN entry 3, the program of map 3; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg003/CBAC.h"

/*
================
func_8015BBAC

Init handler: unless a record already runs handler 1, takes the first 15 free records for
handler n, one per place of D_8015CF6C (its index in unk_10, x and y in 16ths in unk_8 and unk_C,
its kind in unk_1A), and sets up both buffers' sprite for each: a semi-transparent POLY_FT4 with
the texture area of its kind
================
*/
void func_8015BBAC( s32 n )
{
    unk800D2D38_t   *rec;
    POLY_FT4        *poly;
    s32             i;
    s32             count;
    s32             kind;
    s32             buf;

    rec = D_8015D4F0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 1 ) {
            return;
        }
    }
    rec = D_8015D4F0;
    count = 0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( count >= 15 ) {
            break;
        }
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            rec->unk_10 = count;
            rec->unk_8 = D_8015CF6C[count].unk_0 << 4;
            rec->unk_C = D_8015CF6C[count].unk_2 << 4;
            kind = D_8015CF6C[count].unk_4;
            rec->unk_1A = kind;
            // RULE-EXCEPTION: R31, setPolyFT4 stores the length alone (sb); retail writes the
            // whole tag word, length 9 and no link, then code 0x2D
            for ( buf = 0; buf < 2; buf++ ) {
                poly = &D_8015D040[buf][count];
                poly->tag = 9 << 24;
                setcode( poly, 0x2D );
                poly->tpage = getTPage( 0, 1, 896, 0 );
                poly->clut = getClut( 0, 489 );
                setUV4( poly,
                        D_8015CF54[kind].x, D_8015CF54[kind].y,
                        D_8015CF54[kind].x + D_8015CF54[kind].w, D_8015CF54[kind].y,
                        D_8015CF54[kind].x, D_8015CF54[kind].y + D_8015CF54[kind].h,
                        D_8015CF54[kind].x + D_8015CF54[kind].w,
                        D_8015CF54[kind].y + D_8015CF54[kind].h );
            }
            count++;
        }
    }
}

INCLUDE_ASM("asm/cdstg003/nonmatchings/CBAC", func_8015BDA0);

#ifdef NON_MATCHING
/*
================
func_8015BDA0

Update handler of func_8015BBAC's records: the buffer's sprite of the record's place at its
(unk_8, unk_C) / 16 less (128, 64) from the view's origin, the size of its kind's texture area,
into entry 511 of the first ordering table; unless main's flag 0x4 the place moves against the
player's step (times 16, plus 4), wrapping at 0x1C00 and 0x1400 (a record turned off is freed)

Parked: cdstg020's func_8015C240 with flag 0x4 instead of 0x404. The constant association is
solved (div - 128 + x keeps x - 128 together; unk_8 - 4 - step * 16 keeps step * 16 + 4); what is
left is one instruction: retail loads kind (unk_1A) right after unk_10 into the register it
shifts in place (t0), this source later into another (v1), which costs a delay slot. All
declaration orders, kind first, kind as s16 (loads early but sign-extends) were compiled
Lane 105: kind's register follows the evaluation order of x1, not kind's statement: retail
loads w (kind * 8) after x1's division, so the sum came first; with w first (w + ( ... )), the
draft's, GCC gives kind v1 and the load sits late. 54 term orders of x1 compiled: sum-first
spellings give kind t0 (retail's x and y registers too) but fold reassociates the sum (x - 128
no longer shared); the closest, x + ( rec->unk_8 / 16 - 128 ) + w, is one operand order off
(not adopted: not a spelling anyone writes beside x0's). setXYWH (any x0 spelling): worse.
================
*/
void func_8015BDA0( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf )
{
    u_long      *ot;
    POLY_FT4    *poly;
    s32         x;
    s32         y;
    s32         kind;

    ot = &arg->unk_0[0][511];
    x = D_8015F634->unk_3C->screenX;
    y = D_8015F634->unk_3C->screenY;
    if ( rec->unk_4 < 0 ) {
        rec->unk_4 = 0;
        return;
    }
    poly = &D_8015D040[buf][rec->unk_10];
    kind = rec->unk_1A;
    setXY4( poly,
            rec->unk_8 / 16 - 128 + x, rec->unk_C / 16 - 64 + y,
            D_8015CF54[kind].w + ( rec->unk_8 / 16 - 128 + x ), rec->unk_C / 16 - 64 + y,
            rec->unk_8 / 16 - 128 + x, D_8015CF54[kind].h + ( rec->unk_C / 16 - 64 + y ),
            D_8015CF54[kind].w + ( rec->unk_8 / 16 - 128 + x ),
            D_8015CF54[kind].h + ( rec->unk_C / 16 - 64 + y ) );
    addPrim( ot, poly );
    if ( D_8015F634->unk_10 & 0x4 ) {
        return;
    }
    rec->unk_8 = rec->unk_8 - 4 - D_8015F634->unk_18->unk_410->unk_4 * 16;
    rec->unk_C = rec->unk_C - 4 - D_8015F634->unk_18->unk_410->unk_8 * 16;
    if ( rec->unk_8 > 0x1C00 ) {
        rec->unk_8 -= 0x1C00;
    }
    if ( rec->unk_8 < 0 ) {
        rec->unk_8 += 0x1C00;
    }
    if ( rec->unk_C > 0x1400 ) {
        rec->unk_C -= 0x1400;
    }
    if ( rec->unk_C < 0 ) {
        rec->unk_C += 0x1400;
    }
}
#endif

/*
================
func_8015C038

Gives the record animation record i (resource 403, entry entry, mode unk_1D), at full colour
================
*/
void func_8015C038( unk800D2D38_t *rec, s32 i, s32 mode, s32 entry )
{
    rec->unk_0 = &D_8015D8F0[i];
    rec->unk_0->unk_16 = 0x1008;
    rec->unk_0->unk_1D = mode;
    rec->unk_0->unk_10 = 403;
    rec->unk_0->unk_14 = entry;
    rec->unk_0->unk_26.vz = 0;
    rec->unk_0->unk_1E = 0x80;
    rec->unk_0->unk_1F = 0x80;
    rec->unk_0->unk_20 = 0x80;
}

/*
================
func_8015C0B0

Every free record becomes a riser (handler 4, not running: unk_18 0) with animation record i
(entry 12) in the middle of the screen
================
*/
void func_8015C0B0( void )
{
    unk800D2D38_t   *rec;
    s32             i;

    rec = D_8015D4F0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = 4;
            rec->unk_18 = 0;
            func_8015C038( rec, i, 0, 12 );
            rec->unk_0->unk_26.vx = 320;
            rec->unk_0->unk_26.vy = 240;
        }
    }
}

/*
================
func_8015C168

Init handler: takes the first two free records for handler n at the party leader's place
(unk_14, unk_16), each with its own angle (0 and 0x800, unk_18), unk_1C 5 + its number, unk_1E
and unk_8 cleared, and animation record i (entry 6) 24 out from the place along the angle; then
the free records become risers (func_8015C0B0). The places are spelled A - B - 160 + c, which
GCC's folder turns into retail's A - B + (c - 160)
================
*/
void func_8015C168( s32 n )
{
    unk800D2D38_t   *rec;
    s32             count;
    s32             angle;
    s32             i;

    rec = D_8015D4F0;
    count = 0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( count >= 2 ) {
            break;
        }
        if ( rec->unk_4 == 0 ) {
            angle = count * 0x800;
            rec->unk_4 = n;
            rec->unk_14 = D_8015F634->unk_18->unk_408->body.x;
            rec->unk_16 = D_8015F634->unk_18->unk_408->body.z;
            rec->unk_1C = count + 5;
            rec->unk_1E = 0;
            rec->unk_18 = angle;
            rec->unk_8 = 0;
            func_8015C038( rec, i, 0, 6 );
            rec->unk_0->unk_26.vx = rec->unk_14 - D_8015F634->unk_1C[0]->scrollX - 160 +
                                 D_8015F634->rcos( angle ) * 24 / 4096;
            rec->unk_0->unk_26.vy = rec->unk_16 - D_8015F634->unk_1C[0]->scrollY - 120 +
                                 D_8015F634->rsin( angle ) * 24 / 4096;
            count++;
        }
    }
    func_8015C0B0();
}

/*
================
func_8015C318

1 once the animation of the record has played its entry to the end, or is stopped; else 0
================
*/
s32 func_8015C318( unk800D2D38_t *rec )
{
    unkActorAnim_t *anim;
    unkActorAnimEntry_t *entry;
    s32 done;

    anim = rec->unk_0;
    done = 0;
    entry = &anim->unk_0[anim->unk_14];
    if ( ( anim->unk_18 == 0 && anim->unk_1A + 1 >= entry->unk_0 ) || anim->unk_18 == 0x8000 ) {
        done = 1;
    }
    return done;
}

/*
================
func_8015C368

Starts the first record of handler 4 that is not running (unk_18 0) at the place of src's
animation, in map coordinates (layer record 0's offsets and the half screen added): its
animation from the start, unk_18 1, and unk_1E 1 when rise is set (func_8015C9B4 then moves
it down by 2 a frame)
================
*/
void func_8015C368( unk800D2D38_t *src, s16 rise )
{
    fldLayer_t      *layer;
    unk800D2D38_t   *rec;
    s32             i;

    layer = D_8015F634->unk_1C[0];
    rec = D_8015D4F0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 4 && rec->unk_18 == 0 ) {
            rec->unk_14 = src->unk_0->unk_26.vx + layer->scrollX + 160;
            rec->unk_16 = src->unk_0->unk_26.vy + layer->scrollY + 120;
            rec->unk_0->unk_1A = -1;
            rec->unk_0->unk_18 = 0;
            rec->unk_18 = 1;
            rec->unk_1E = 0;
            if ( rise ) {
                rec->unk_1E = 1;
            }
            return;
        }
    }
}

/*
================
func_8015C438

Update handler of func_8015C168's records: unless main's flags 0xE0000004, state 0 waits for
func_8015C318 and starts the animation (entry 5); state 1 circles the place (unk_14, unk_16)
24 out, the angle unk_18 going down 0x40 a frame, until unk_1C turns are done; then (states 2
and 3) it flies off in a straight line from the place, in 16ths, for 64 frames (the record is
freed then). Every 4th frame of a running record func_8015C368 starts a riser from it. State
1's places are spelled A - B - 160 + c, which GCC's folder turns into retail's A - B + (c - 160)
================
*/
void func_8015C438( unk800D2D38_t *rec )
{
    fldLayer_t      *layer;
    s32             angle;

    layer = D_8015F634->unk_1C[0];
    if ( D_8015F634->unk_10 & 0xE0000004 ) {
        return;
    }
    switch ( rec->unk_1E ) {
    case 0:
        if ( func_8015C318( rec ) ) {
            rec->unk_1E = 1;
            rec->unk_0->unk_1A = -1;
            rec->unk_0->unk_18 = 0;
            rec->unk_0->unk_14 = 5;
        }
        break;
    case 1:
        angle = rec->unk_18;
        rec->unk_0->unk_26.vx =
            rec->unk_14 - layer->scrollX - 160 + D_8015F634->rcos( angle ) * 24 / 4096;
        rec->unk_0->unk_26.vy =
            rec->unk_16 - layer->scrollY - 120 + D_8015F634->rsin( angle ) * 24 / 4096;
        rec->unk_18 = ( rec->unk_18 - 64 ) & 0xFFF;
        if ( rec->unk_18 == 0 && --rec->unk_1C == 0 ) {
            rec->unk_1E = 3;
            rec->unk_18 = 64;
            rec->unk_14 = ( rec->unk_14 + 24 ) * 16;
            rec->unk_16 *= 16;
            rec->unk_1A = ( 0x3000 - rec->unk_14 ) / 64;
            rec->unk_1C = ( 0x700 - rec->unk_16 ) / 64;
        }
        break;
    case 2:
    case 3:
        rec->unk_14 += rec->unk_1A;
        rec->unk_16 += rec->unk_1C;
        rec->unk_0->unk_26.vx = rec->unk_14 / 16 - layer->scrollX - 160;
        rec->unk_0->unk_26.vy = rec->unk_16 / 16 - layer->scrollY - 120;
        if ( --rec->unk_18 == 0 ) {
            rec->unk_4 = 0;
        }
        break;
    }
    if ( !( ++rec->unk_8 & 3 ) && rec->unk_1E != 0 ) {
        func_8015C368( rec, 0 );
    }
}

/*
================
func_8015C704

Init handler: takes the first two free records for handler n at the place in script variables 0
and 1 (unk_14, unk_16), with delays of 20 and 30 frames (unk_18) and animation record i (mode 1,
entry 7) at a random spot by the place on the screen (x 0..31, y 0..47 past it)
================
*/
void func_8015C704( s32 n )
{
    unk800D2D38_t   *rec;
    fldLayer_t      *layer;
    s32             count;
    s32             i;

    layer = D_8015F634->unk_1C[0];
    rec = D_8015D4F0;
    count = 0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( count >= 2 ) {
            break;
        }
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_14 = D_8015F634->unk_44->unk_0[0].n;
            rec->unk_16 = D_8015F634->unk_44->unk_0[1].n;
            rec->unk_18 = count * 10 + 20;
            func_8015C038( rec, i, 1, 7 );
            count++;
            rec->unk_0->unk_26.vx =
                rec->unk_14 + ( D_8015F634->rand() & 0x1F ) - layer->scrollX - 176;
            rec->unk_0->unk_26.vy = rec->unk_16 + D_8015F634->rand() % 48 - layer->scrollY - 144;
        }
    }
}

/*
================
func_8015C884

Update handler of func_8015C704's records: unless main's flags 0xE0000004, every 20 frames
(unk_18) the animation starts again at a new random spot by the record's place (as
func_8015C704 places it). A record with a negative id ends
================
*/
void func_8015C884( unk800D2D38_t *rec )
{
    fldLayer_t *layer;

    layer = D_8015F634->unk_1C[0];
    if ( D_8015F634->unk_10 & 0xE0000004 ) {
        return;
    }
    if ( rec->unk_4 < 0 ) {
        rec->unk_4 = 0;
        return;
    }
    if ( --rec->unk_18 != 0 ) {
        return;
    }
    rec->unk_18 = 20;
    rec->unk_0->unk_1A = -1;
    rec->unk_0->unk_18 = 0;
    rec->unk_0->unk_26.vx = rec->unk_14 + ( D_8015F634->rand() & 0x1F ) - layer->scrollX - 176;
    rec->unk_0->unk_26.vy = rec->unk_16 + D_8015F634->rand() % 48 - layer->scrollY - 144;
}

/*
================
func_8015C9B4

Update handler of the records func_8015C368 starts: unless main's flags 0xE0000004, while
running (unk_18) the animation is drawn at the record's place (unk_14, unk_16) less layer record
0's offsets and the half screen, moving down by 2 a frame when unk_1E is 1, until it has played
(func_8015C318). A record with a negative id ends
================
*/
void func_8015C9B4( unk800D2D38_t *rec )
{
    fldLayer_t      *layer;

    layer = D_8015F634->unk_1C[0];
    if ( D_8015F634->unk_10 & 0xE0000004 ) {
        return;
    }
    if ( rec->unk_4 < 0 ) {
        rec->unk_4 = 0;
        return;
    }
    if ( rec->unk_18 == 0 ) {
        return;
    }
    if ( func_8015C318( rec ) ) {
        rec->unk_18 = 0;
        return;
    }
    rec->unk_0->unk_26.vx = rec->unk_14 - layer->scrollX - 160;
    rec->unk_0->unk_26.vy = rec->unk_16 - layer->scrollY - 120;
    if ( rec->unk_1E == 1 ) {
        rec->unk_16 += 2;
    }
}

/*
================
func_8015CA9C

The record's step for the angle: unk_1A its cosine / 64, unk_1C its sine times 42 / 4096
================
*/
void func_8015CA9C( unk800D2D38_t *rec, s16 angle )
{
    s32 s;

    s = D_8015F634->rsin( angle );
    rec->unk_1A = D_8015F634->rcos( angle ) / 64;
    rec->unk_1C = s * 42 / 4096;
}

/*
================
func_8015CB40

Init handler: takes the first eight free records for handler n, at (0x6E00, 0x3F00) with unk_18
0x40 and unk_1E 2, each with the step of its own angle (0x200 apart, func_8015CA9C) and
animation record i (entry 5) in the middle of the screen; then the free records become risers
(func_8015C0B0)
================
*/
void func_8015CB40( s32 n )
{
    unk800D2D38_t   *rec;
    s32             count;
    s32             i;

    rec = D_8015D4F0;
    count = 0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( count >= 8 ) {
            break;
        }
        if ( rec->unk_4 == 0 ) {
            rec->unk_14 = 0x6E00;
            rec->unk_16 = 0x3F00;
            rec->unk_18 = 0x40;
            rec->unk_4 = n;
            rec->unk_8 = 0;
            rec->unk_1E = 2;
            rec->unk_1A = 0;
            rec->unk_1C = 0;
            func_8015CA9C( rec, count << 9 );
            func_8015C038( rec, i, 0, 5 );
            count++;
            rec->unk_0->unk_26.vx = 320;
            rec->unk_0->unk_26.vy = 240;
        }
    }
    func_8015C0B0();
}

// the handlers main runs, by script argument
unkStageHandler_t D_8015CFE4[5] = {
    { func_8015BBAC, func_8015BDA0 },
    { func_8015C168, func_8015C438 },
    { func_8015C704, func_8015C884 },
    // an update handler in the init slot as well: main would run it with argc as its record
    { (void (*)( s32 n ))func_8015C9B4, func_8015C9B4 },
    { func_8015CB40, func_8015C438 },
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
        D_8015CFE4[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_8015CFE4[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

INCLUDE_RODATA("asm/cdstg003/nonmatchings/CBAC", D_8014F040);

INCLUDE_RODATA("asm/cdstg003/nonmatchings/CBAC", D_8014F088);

INCLUDE_RODATA("asm/cdstg003/nonmatchings/CBAC", D_8014F08C);

INCLUDE_RODATA("asm/cdstg003/nonmatchings/CBAC", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg003/nonmatchings/CBAC", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg003/nonmatchings/CBAC", D_8014F22C);

INCLUDE_RODATA("asm/cdstg003/nonmatchings/CBAC", D_8014F230);

INCLUDE_RODATA("asm/cdstg003/nonmatchings/CBAC", D_8014F248);

INCLUDE_RODATA("asm/cdstg003/nonmatchings/CBAC", D_8014F24C);

INCLUDE_RODATA("asm/cdstg003/nonmatchings/CBAC", D_8014F580);

INCLUDE_RODATA("asm/cdstg003/nonmatchings/CBAC", D_8014F584);

INCLUDE_RODATA("asm/cdstg003/nonmatchings/CBAC", D_8014F6C0);

INCLUDE_RODATA("asm/cdstg003/nonmatchings/CBAC", D_8014F6C4);

INCLUDE_RODATA("asm/cdstg003/nonmatchings/CBAC", D_8015036C);

INCLUDE_RODATA("asm/cdstg003/nonmatchings/CBAC", D_80150370);

INCLUDE_RODATA("asm/cdstg003/nonmatchings/CBAC", D_801504D8);

INCLUDE_RODATA("asm/cdstg003/nonmatchings/CBAC", D_80157E40);

INCLUDE_RODATA("asm/cdstg003/nonmatchings/CBAC", D_80157E44);

INCLUDE_RODATA("asm/cdstg003/nonmatchings/CBAC", D_80157E48);

INCLUDE_RODATA("asm/cdstg003/nonmatchings/CBAC", D_80157E4C);

INCLUDE_RODATA("asm/cdstg003/nonmatchings/CBAC", D_80157ED0);

INCLUDE_RODATA("asm/cdstg003/nonmatchings/CBAC", D_80157ED4);

INCLUDE_RODATA("asm/cdstg003/nonmatchings/CBAC", D_80157ED8);

INCLUDE_RODATA("asm/cdstg003/nonmatchings/CBAC", D_80157EEC);

INCLUDE_RODATA("asm/cdstg003/nonmatchings/CBAC", D_80157EF0);
