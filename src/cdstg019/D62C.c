// D62C.c -- BIN\CDSTG.BIN entry 19, the program of map 19; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg019/D62C.h"

/*
================
func_8015C62C
================
*/
void func_8015C62C( void )
{
    if ( D_8015F634->unk_18->unk_434[0] == 3 ) {
        D_8015F634->unk_18->unk_434[0] = 20;
    }
    if ( D_8015F634->unk_18->unk_434[1] == 3 ) {
        D_8015F634->unk_18->unk_434[1] = 20;
    }
}

/*
================
func_8015C684

Every free record becomes handler 4, not running (unk_18 0), with animation record i
(resource 403, entry 12) in the middle of the screen (as cdstg003's func_8015C0B0)
================
*/
void func_8015C684( void )
{
    unk800D2D38_t   *rec;
    s32             i;

    rec = D_8015D920;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = 4;
            rec->unk_18 = 0;
            rec->unk_0 = &D_8015DD20[i];
            rec->unk_0->unk_16 = 0x1000;
            rec->unk_0->unk_1D = 0;
            rec->unk_0->unk_10 = 403;
            rec->unk_0->unk_14 = 12;
            rec->unk_0->unk_26 = 320;
            rec->unk_0->unk_28 = 240;
            rec->unk_0->unk_2A = 0;
        }
    }
}

INCLUDE_ASM("asm/cdstg019/nonmatchings/D62C", func_8015C73C);

/*
================
func_8015C938

1 once the animation of the record has played its entry to the end, or is stopped; else 0
================
*/
s32 func_8015C938( unk800D2D38_t *rec )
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
func_8015C988

Starts the first record of handler 4 that is not running (unk_18 0) at the place of src's
animation, in map coordinates (layer record 0's offsets and the half screen added): its
animation from the start, unk_18 1, and unk_1E 1 when rise is set (func_8015D000 then moves
it down by 2 a frame)
================
*/
void func_8015C988( unk800D2D38_t *src, s16 rise )
{
    unk80120280_t   *layer;
    unk800D2D38_t   *rec;
    s32             i;

    layer = D_8015F634->unk_1C[0];
    rec = D_8015D920;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 4 && rec->unk_18 == 0 ) {
            rec->unk_14 = src->unk_0->unk_26 + layer->unk_C + 160;
            rec->unk_16 = src->unk_0->unk_28 + layer->unk_10 + 120;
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

INCLUDE_ASM("asm/cdstg019/nonmatchings/D62C", func_8015CA58);

INCLUDE_ASM("asm/cdstg019/nonmatchings/D62C", func_8015CD24);

/*
================
func_8015CECC

Update handler: unless main's flags 0xE0000004, every 20 frames (unk_18) the animation starts
again at a new random spot by the record's place (unk_14, unk_16). A record with a negative id
ends (as cdstg003's func_8015C884)
================
*/
void func_8015CECC( unk800D2D38_t *rec )
{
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
    rec->unk_0->unk_26 =
        rec->unk_14 + ( D_8015F634->rand() & 0x1F ) - D_8015F634->unk_1C[0]->unk_C - 176;
    rec->unk_0->unk_28 =
        rec->unk_16 + D_8015F634->rand() % 48 - D_8015F634->unk_1C[0]->unk_10 - 144;
}

/*
================
func_8015D000

Update handler of the records func_8015C988 starts: unless main's flags 0xE0000004, while
running (unk_18) the animation is drawn at the record's place (unk_14, unk_16) less layer record
0's offsets and the half screen, moving down by 2 a frame when unk_1E is 1, until it has played
(func_8015C938). A record with a negative id ends
================
*/
void func_8015D000( unk800D2D38_t *rec )
{
    unk80120280_t   *layer;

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
    if ( func_8015C938( rec ) ) {
        rec->unk_18 = 0;
        return;
    }
    rec->unk_0->unk_26 = rec->unk_14 - layer->unk_C - 160;
    rec->unk_0->unk_28 = rec->unk_16 - layer->unk_10 - 120;
    if ( rec->unk_1E == 1 ) {
        rec->unk_16 += 2;
    }
}

/*
================
func_8015D0E8

Init handler: takes the first free record for handler n, with unk_8 and unk_10 cleared (for
handler 6 also the place unk_14, unk_16 at 0x6E40, 0x2E40 and unk_1A, unk_1C cleared), with
animation record i (resource 403, entry 5) in the middle of the screen; then the free records
become handler 4 (func_8015C684)
================
*/
void func_8015D0E8( s32 n )
{
    unk800D2D38_t   *rec;
    s32             i;

    rec = D_8015D920;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_8 = 0;
            rec->unk_10 = 0;
            if ( n == 6 ) {
                rec->unk_14 = 0x6E40;
                rec->unk_16 = 0x2E40;
                rec->unk_1A = 0;
                rec->unk_1C = 0;
            }
            rec->unk_0 = &D_8015DD20[i];
            rec->unk_0->unk_16 = 0x1000;
            rec->unk_0->unk_1D = 1;
            rec->unk_0->unk_10 = 403;
            rec->unk_0->unk_14 = 5;
            rec->unk_0->unk_26 = 320;
            rec->unk_0->unk_28 = 240;
            rec->unk_0->unk_2A = 0;
            break;
        }
    }
    func_8015C684();
}

INCLUDE_ASM("asm/cdstg019/nonmatchings/D62C", func_8015D1CC);

INCLUDE_ASM("asm/cdstg019/nonmatchings/D62C", func_8015D290);

INCLUDE_ASM("asm/cdstg019/nonmatchings/D62C", func_8015D49C);

// the handlers main runs, by script argument
unkStageHandler_t D_8015D8BC[6] = {
    { NULL, NULL },
    { func_8015C73C, func_8015CA58 },
    { func_8015CD24, func_8015CECC },
    // an update handler in the init slot as well: main would run it with argc as its record
    { (void (*)( s32 n ))func_8015D000, func_8015D000 },
    { func_8015D0E8, func_8015D290 },
    { func_8015D0E8, func_8015D49C },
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
        D_8015D8BC[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_8015D8BC[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_8014F040);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_8014F088);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_8014F08C);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_8014F22C);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_8014F230);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_8014F248);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_8014F24C);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_8014F580);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_8014F584);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_8014F6B8);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_8014F6BC);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_80150364);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_80150368);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_801504D0);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_801540C8);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_801540CC);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_801540D0);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_801540D4);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_80154128);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_8015412C);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_80154168);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_80154174);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_80154180);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_8015418C);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_8015419C);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_801541B8);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_801541C8);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_801541D4);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_801541EC);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_801541F0);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_80154208);

INCLUDE_RODATA("asm/cdstg019/nonmatchings/D62C", D_8015420C);
