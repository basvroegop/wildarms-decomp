// cdstg.h -- what every map program of BIN\CDSTG.BIN shares: WILDARMS.EXE's interface table and
// the pointer to it (reports/overlays.md section 6; placeholder names, R7)
//
// A map program is linked on its own and has no direct call or address into WILDARMS.EXE: it
// reaches main only through the table at 0x80011420, by the pointer each map unit defines as its
// first datum. The names are those of cdstg000 in every program (config/symbols.cdstg<nnn>.txt).

#ifndef CDSTG_CDSTG_H
#define CDSTG_CDSTG_H

#include "common.h"
#include "main/main.h"

// The table at 0x80011420 in WILDARMS.EXE (its lead block): main's objects and library functions
// for the programs it runs with Exec. The u32 slots hold their own address in retail; main writes
// them at run time (func_8002FD50). Main's side of the block has no owner yet (AGENTS.md,
// deferred list), so its type lives here for now. The members named after a PsyQ function hold
// that function's address in retail (rsin, rcos, rand, RotMatrix, TransMatrix, ScaleMatrix,
// LoadImage, DrawSync)
typedef struct {
    u32                 unk_0;
    int                 (*rsin)( int a );
    int                 (*rcos)( int a );
    int                 (*rand)( void );
    u32                 unk_10;                             // D_800D2C50 (func_8002FD50)
    u32                 unk_14;                             // func_8002FD50's second argument;
                                                            // main passes it to the handler
    unkGame_t           *unk_18;                            // D_80133DD8
    unk80120280_t       *unk_1C[2];                         // D_80120280 and D_801202E0, the two
                                                            // layer records (func_8002FAA8); the
                                                            // programs index them by a direction
                                                            // / 2 (cdstg067's func_8015FFF4)
    unk800D2D38_t       *unk_24;                            // the record main runs the program for
                                                            // (func_8002FD50)
    s32                 unk_28;                             // D_800D2D1C: actors in unk_2C
    UnkActor_8003ADE8   *unk_2C;                            // D_80120350
    s32                 unk_30;                             // D_800D2FC0 (func_8002FD50)
    unk8011FB28_t       *unk_34;                            // D_8011FB28
    unk80120340_t       *unk_38;                            // D_80120340
    UnkStruct_80134268  *unk_3C;                            // D_80134268
    s32                 *unk_40;                            // D_80104570
    unk8010DFB8_t       *unk_44;                            // D_8010DFB8
    unk8012D108_t       *unk_48;                            // D_8012D108
    unk8012D0B0_t       *unk_4C;                            // D_8012D0B0
    MATRIX              *(*RotMatrix)( SVECTOR *r, MATRIX *m );
    MATRIX              *(*TransMatrix)( MATRIX *m, VECTOR *v );
    MATRIX              *(*ScaleMatrix)( MATRIX *m, VECTOR *v );
    unk80120240_t       *unk_5C;                            // D_80120240
    u32                 unk_60;                             // flags the map program sets; main
                                                            // clears them (func_8002FAA8)
    u32                 *unk_64;                            // D_800D2EE8; the map programs read
                                                            // it unsigned (cdstg000's func_8015E028
                                                            // shifts it with srl), main as s32
    u32                 unk_68;                             // func_8002652C's result
                                                            // (func_8002FD50)
    int                 (*LoadImage)( RECT *rect, u_long *p );
    int                 (*DrawSync)( int mode );
    u8                  *unk_74;                            // D_80019A98
} unk80011420_t;

// What main runs a map program with as argv: func_8002FD50's first argument, the object in main()'s
// frame, which is an array of ordering-table pointers (AGENTS.md, decision F: main fills words
// 0-3 with ClearOTagR, and func_80066BBC uses word 4 as an ordering table as well). The map
// programs add their primitives to tables 0 (entry 511, cdstg074), 2 (entry 1, cdstg098), 3
// (entry 1, cdstg027) and 4 (entry 4, cdstg035). guess: 5 entries; main's object may be larger
typedef struct {
    u_long              *unk_0[5];
} unkStageArg_t;

// A place in a map program's table of record places (cdstg074, cdstg078, cdstg100, cdstg127: x,
// y and four zero bytes; placeholder names, R7)
typedef struct {
    s16                 unk_0;
    s16                 unk_2;
    u8                  unk_4[0x4];
} unkStagePlace_t;

// One of the spots a map program lists for the party (cdstg067, cdstg071, cdstg120: x, z and the
// direction the party faces there; a direction of -1 ends the list; placeholder names, R7)
typedef struct {
    s16                 unk_0;
    s16                 unk_2;
    s16                 unk_4;
} unkStageSpot_t;

// A sprite's place in a map program's table: x and y (the records keep them in 16ths) and its
// kind, the entry of the program's RECT table of texture areas (cdstg003, cdstg020: 15 places,
// the fourth halfword 0; placeholder names, R7)
typedef struct {
    s16                 unk_0;
    s16                 unk_2;
    s16                 unk_4;
    s16                 unk_6;
} unkStageSprite_t;

// One entry of a map program's handler table (the map unit's .data), by script argument: main
// runs unk_0 with argc n > 0 (func_8002FB14: Exec( header, n, NULL )), and with argc 0 unk_4 of
// the entry the record unk_24 of the table names (its unk_4, < 0 while off)
typedef struct {
    void                (*unk_0)( s32 n );
    // RULE-EXCEPTION: R25, the programs call unk_4 with different arguments: (record, argv, the
    // table's unk_14) in most, also (-argc, argv) in cdstg005's main, (record) in cdstg055's
    void                (*unk_4)();
} unkStageHandler_t;

// A DR_MODE set up in place, the way the map programs do it: the whole tag word (length 2, no
// link), the draw mode word and no texture window. libgpu.h has only the function SetDrawMode (its
// macro setDrawMode came with library 4.6, and stores the length alone). Retail evaluates the
// primitive's address afresh at each of the three stores, as a macro argument is (cdstg074's
// func_80155D48 and its copies; invented name, R7)
#define setStgDrawMode( p, dfe, dtd, tpage ) \
    ( (p)->tag = 2 << 24, (p)->code[0] = _get_mode( dfe, dtd, tpage ), (p)->code[1] = 0 )

// A DR_TWIN set up in place from a RECT, the way the map programs do it: the whole tag word
// (length 2, no link), the texture window word and a zero word. The window word is not libgpu's
// _get_tw (which masks with 0xFF and takes the complement of w - 1, h - 1): the programs shift x
// and y and divide w and h by 8 (cdstg098's func_80158028 and its copies; invented name, R7)
#define setStgTexWindow( p, tw ) \
    ( (p)->tag = 2 << 24, \
      (p)->code[0] = 0xE2000000 | (tw)->y >> 3 << 15 | (tw)->x >> 3 << 10 | \
                     ( 32 - (tw)->h / 8 ) << 5 | ( 32 - (tw)->w / 8 ), \
      (p)->code[1] = 0 )

// The colour tables in the map data (block -5 + 0x100): 256 colours per image record of the map's
// D_8012D108.unk_38 (cdstg002's func_8015DD48 and its copies)
#define CDSTG_MAP_CLUTS     ( (u16 *)0x80164100 )

// The pointer to it, 0x80011420: the first datum of the map unit. It is in .data and every access
// is lui/lw: the map programs are built with -G0 (no $gp-relative access, gp0 0 in the headers)
extern unk80011420_t    *D_8015F634;

#endif /* CDSTG_CDSTG_H */
