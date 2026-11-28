// 5F98.c -- BIN\CDSTG.BIN entry 89, the program of map 89; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg089/5F98.h"

INCLUDE_ASM("asm/cdstg089/nonmatchings/5F98", func_80154F98);

INCLUDE_ASM("asm/cdstg089/nonmatchings/5F98", func_801551C8);

#ifdef NON_MATCHING
/*
================
func_801553DC

Puts id into the first free record of the map's 32 (unk_4 0), without an animation and with
unk_10 cleared
================
*/
void func_801553DC( s32 id )
{
    unk800D2D38_t *rec;
    s32 i;

    rec = D_80155F10;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = id;
            rec->unk_0 = NULL;
            rec->unk_10 = 0;
            return;
        }
    }
}
#else
// Exact once unk800D2D38_t has members past unk_4 (header request of the cdstg lane: s32
// unk_8, unk_C, unk_10; s16 unk_14 .. unk_1E); in game_state.h they are still u8 unk_8[0x18]
INCLUDE_ASM("asm/cdstg089/nonmatchings/5F98", func_801553DC);
#endif

INCLUDE_ASM("asm/cdstg089/nonmatchings/5F98", func_80155428);

INCLUDE_ASM("asm/cdstg089/nonmatchings/5F98", func_801554D0);

/*
================
func_8015563C

1 once the animation of the record has played its entry to the end, or is stopped; else 0
================
*/
s32 func_8015563C( unk800D2D38_t *rec )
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

INCLUDE_ASM("asm/cdstg089/nonmatchings/5F98", func_8015568C);

/*
================
func_8015570C

The first actor of the map whose definition has the given kind, or the number of actors
================
*/
s32 func_8015570C( s32 kind )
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

INCLUDE_ASM("asm/cdstg089/nonmatchings/5F98", func_80155768);

INCLUDE_ASM("asm/cdstg089/nonmatchings/5F98", func_80155820);

INCLUDE_ASM("asm/cdstg089/nonmatchings/5F98", func_80155988);

#ifdef NON_MATCHING
/*
================
func_80155A18

Puts id into the first free record of the map's 32 (unk_4 0), without an animation and with
unk_14 cleared
================
*/
void func_80155A18( s32 id )
{
    unk800D2D38_t *rec;
    s32 i;

    rec = D_80155F10;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = id;
            rec->unk_14 = 0;
            rec->unk_0 = NULL;
            return;
        }
    }
}
#else
// Exact once unk800D2D38_t has members past unk_4 (header request of the cdstg lane: s32
// unk_8, unk_C, unk_10; s16 unk_14 .. unk_1E); in game_state.h they are still u8 unk_8[0x18]
INCLUDE_ASM("asm/cdstg089/nonmatchings/5F98", func_80155A18);
#endif

/*
================
func_80155A64
================
*/
void func_80155A64( unk800D2D38_t *rec )
{
    if ( rec->unk_4 < 0 ) {
        rec->unk_4 = 0;
        return;
    }
    if ( !( D_8015F634->rand() & 0xFF ) ) {
        D_8015F634->unk_60 = 0x01040005;
    }
}

#ifdef NON_MATCHING
/*
================
func_80155ACC

Puts id into the first free record of the map's 32 (unk_4 0), without an animation and with
unk_10 cleared
================
*/
void func_80155ACC( s32 id )
{
    unk800D2D38_t *rec;
    s32 i;

    rec = D_80155F10;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = id;
            rec->unk_0 = NULL;
            rec->unk_10 = 0;
            return;
        }
    }
}
#else
// Exact once unk800D2D38_t has members past unk_4 (header request of the cdstg lane: s32
// unk_8, unk_C, unk_10; s16 unk_14 .. unk_1E); in game_state.h they are still u8 unk_8[0x18]
INCLUDE_ASM("asm/cdstg089/nonmatchings/5F98", func_80155ACC);
#endif

#ifdef NON_MATCHING
/*
================
func_80155B18
================
*/
void func_80155B18( unk800D2D38_t *rec )
{
    if ( rec->unk_4 < 0 ) {
        rec->unk_4 = 0;
    } else if ( rec->unk_10 == ( ( rec->unk_10 / 60 ) * 0x3C ) ) {
        D_8015F634->unk_60 = 0x01000009;
    }
    rec->unk_10 += 1;
}
#else
// Exact once unk800D2D38_t has members past unk_4 (header request of the cdstg lane: s32
// unk_8, unk_C, unk_10; s16 unk_14 .. unk_1E); in game_state.h they are still u8 unk_8[0x18]
INCLUDE_ASM("asm/cdstg089/nonmatchings/5F98", func_80155B18);
#endif

// the handlers main runs, by script argument
unkStageHandler_t D_80155EA4[7] = {
    { func_80154F98, func_801551C8 },
    { func_801553DC, func_801554D0 },
    { NULL, func_8015568C },
    { func_80155768, func_80155820 },
    { NULL, func_80155988 },
    { func_80155A18, func_80155A64 },
    { func_80155ACC, func_80155B18 },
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
        D_80155EA4[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_80155EA4[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

INCLUDE_RODATA("asm/cdstg089/nonmatchings/5F98", D_8014F040);

INCLUDE_RODATA("asm/cdstg089/nonmatchings/5F98", D_8014F088);

INCLUDE_RODATA("asm/cdstg089/nonmatchings/5F98", D_8014F08C);

INCLUDE_RODATA("asm/cdstg089/nonmatchings/5F98", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg089/nonmatchings/5F98", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg089/nonmatchings/5F98", D_8014F0D8);

INCLUDE_RODATA("asm/cdstg089/nonmatchings/5F98", D_8014F0DC);

INCLUDE_RODATA("asm/cdstg089/nonmatchings/5F98", D_8014F0E0);

INCLUDE_RODATA("asm/cdstg089/nonmatchings/5F98", D_8014F1D4);

INCLUDE_RODATA("asm/cdstg089/nonmatchings/5F98", D_8014F1D8);

INCLUDE_RODATA("asm/cdstg089/nonmatchings/5F98", D_8014F2FC);

INCLUDE_RODATA("asm/cdstg089/nonmatchings/5F98", D_8014F300);

INCLUDE_RODATA("asm/cdstg089/nonmatchings/5F98", D_8014F4C4);

INCLUDE_RODATA("asm/cdstg089/nonmatchings/5F98", D_8014F4C8);

INCLUDE_RODATA("asm/cdstg089/nonmatchings/5F98", D_80150B28);

INCLUDE_RODATA("asm/cdstg089/nonmatchings/5F98", D_80150B2C);

INCLUDE_RODATA("asm/cdstg089/nonmatchings/5F98", D_80150B30);

INCLUDE_RODATA("asm/cdstg089/nonmatchings/5F98", D_80150B34);

INCLUDE_RODATA("asm/cdstg089/nonmatchings/5F98", D_80150B78);

INCLUDE_RODATA("asm/cdstg089/nonmatchings/5F98", D_80150B7C);

INCLUDE_RODATA("asm/cdstg089/nonmatchings/5F98", D_80150B80);

INCLUDE_RODATA("asm/cdstg089/nonmatchings/5F98", D_80150B94);

INCLUDE_RODATA("asm/cdstg089/nonmatchings/5F98", D_80150B98);

INCLUDE_RODATA("asm/cdstg089/nonmatchings/5F98", D_80154F88);
