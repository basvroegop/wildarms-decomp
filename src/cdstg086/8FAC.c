// 8FAC.c -- BIN\CDSTG.BIN entry 86, the program of map 86; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg086/8FAC.h"

/*
================
func_80157FAC
================
*/
void func_80157FAC( void )
{
    D_8015F634->unk_60 = 0x04000400;
}

INCLUDE_ASM("asm/cdstg086/nonmatchings/8FAC", func_80157FC4);

INCLUDE_ASM("asm/cdstg086/nonmatchings/8FAC", func_8015807C);

INCLUDE_ASM("asm/cdstg086/nonmatchings/8FAC", func_8015817C);

INCLUDE_ASM("asm/cdstg086/nonmatchings/8FAC", func_80158238);

#ifdef NON_MATCHING
/*
================
func_80158338

Puts id into the first free record of the map's 32 (unk_4 0), without an animation and with
unk_10 cleared
================
*/
void func_80158338( s32 id )
{
    unk800D2D38_t *rec;
    s32 i;

    rec = D_80158B50;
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
INCLUDE_ASM("asm/cdstg086/nonmatchings/8FAC", func_80158338);
#endif

INCLUDE_ASM("asm/cdstg086/nonmatchings/8FAC", func_80158384);

INCLUDE_ASM("asm/cdstg086/nonmatchings/8FAC", func_80158550);

#ifdef NON_MATCHING
/*
================
func_801585C8

Puts id into the first free record of the map's 32 (unk_4 0), without an animation and with
unk_10 cleared
================
*/
void func_801585C8( s32 id )
{
    unk800D2D38_t *rec;
    s32 i;

    rec = D_80158B50;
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
INCLUDE_ASM("asm/cdstg086/nonmatchings/8FAC", func_801585C8);
#endif

INCLUDE_ASM("asm/cdstg086/nonmatchings/8FAC", func_80158614);

INCLUDE_ASM("asm/cdstg086/nonmatchings/8FAC", func_801587AC);

// the handlers main runs, by script argument
unkStageHandler_t D_80158AEC[6] = {
    { func_80157FC4, func_8015807C },
    { func_8015817C, func_80158238 },
    { func_80158338, func_80158384 },
    { NULL, func_80158550 },
    { func_801585C8, func_80158614 },
    { NULL, func_801587AC },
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
        D_80158AEC[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_80158AEC[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

INCLUDE_RODATA("asm/cdstg086/nonmatchings/8FAC", D_8014F040);

INCLUDE_RODATA("asm/cdstg086/nonmatchings/8FAC", D_8014F088);

INCLUDE_RODATA("asm/cdstg086/nonmatchings/8FAC", D_8014F08C);

INCLUDE_RODATA("asm/cdstg086/nonmatchings/8FAC", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg086/nonmatchings/8FAC", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg086/nonmatchings/8FAC", D_8014F0C0);

INCLUDE_RODATA("asm/cdstg086/nonmatchings/8FAC", D_8014F0C4);

INCLUDE_RODATA("asm/cdstg086/nonmatchings/8FAC", D_8014F0C8);

INCLUDE_RODATA("asm/cdstg086/nonmatchings/8FAC", D_8014F0CC);

INCLUDE_RODATA("asm/cdstg086/nonmatchings/8FAC", D_8014F0D0);

INCLUDE_RODATA("asm/cdstg086/nonmatchings/8FAC", D_8014F1FC);

INCLUDE_RODATA("asm/cdstg086/nonmatchings/8FAC", D_8014F200);

INCLUDE_RODATA("asm/cdstg086/nonmatchings/8FAC", D_8014F38C);

INCLUDE_RODATA("asm/cdstg086/nonmatchings/8FAC", D_8014F390);

INCLUDE_RODATA("asm/cdstg086/nonmatchings/8FAC", D_8014F3BC);

INCLUDE_RODATA("asm/cdstg086/nonmatchings/8FAC", D_80150D70);

INCLUDE_RODATA("asm/cdstg086/nonmatchings/8FAC", D_80150D74);

INCLUDE_RODATA("asm/cdstg086/nonmatchings/8FAC", D_80150D78);

INCLUDE_RODATA("asm/cdstg086/nonmatchings/8FAC", D_80150D7C);

INCLUDE_RODATA("asm/cdstg086/nonmatchings/8FAC", D_80150E00);

INCLUDE_RODATA("asm/cdstg086/nonmatchings/8FAC", D_80150E04);

INCLUDE_RODATA("asm/cdstg086/nonmatchings/8FAC", D_80150E08);

INCLUDE_RODATA("asm/cdstg086/nonmatchings/8FAC", D_80150E20);

INCLUDE_RODATA("asm/cdstg086/nonmatchings/8FAC", D_80150E24);
