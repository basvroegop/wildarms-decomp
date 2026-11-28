// 98B4.c -- BIN\CDSTG.BIN entry 106, the program of map 106; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg106/98B4.h"

INCLUDE_ASM("asm/cdstg106/nonmatchings/98B4", func_801588B4);

INCLUDE_ASM("asm/cdstg106/nonmatchings/98B4", func_80158A1C);

INCLUDE_ASM("asm/cdstg106/nonmatchings/98B4", func_80158BC8);

INCLUDE_ASM("asm/cdstg106/nonmatchings/98B4", func_80158E48);

INCLUDE_ASM("asm/cdstg106/nonmatchings/98B4", func_8015911C);

INCLUDE_ASM("asm/cdstg106/nonmatchings/98B4", func_801592C0);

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

INCLUDE_ASM("asm/cdstg106/nonmatchings/98B4", func_80159860);

INCLUDE_ASM("asm/cdstg106/nonmatchings/98B4", func_801598A4);

INCLUDE_ASM("asm/cdstg106/nonmatchings/98B4", func_8015990C);

INCLUDE_ASM("asm/cdstg106/nonmatchings/98B4", func_80159B5C);

#ifdef NON_MATCHING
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
#else
// Exact once unk800D2D38_t has members past unk_4 (header request of the cdstg lane: s32
// unk_8, unk_C, unk_10; s16 unk_14 .. unk_1E); in game_state.h they are still u8 unk_8[0x18]
INCLUDE_ASM("asm/cdstg106/nonmatchings/98B4", func_80159C94);
#endif

INCLUDE_ASM("asm/cdstg106/nonmatchings/98B4", func_80159CE0);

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

INCLUDE_RODATA("asm/cdstg106/nonmatchings/98B4", D_8015889C);
