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
    unk80120280_t       *unk_1C;                            // D_80120280 and D_801202E0, the two
    unk80120280_t       *unk_20;                            // layer records (func_8002FAA8)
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
    s32                 *unk_64;                            // D_800D2EE8
    u32                 unk_68;                             // func_8002652C's result
                                                            // (func_8002FD50)
    int                 (*LoadImage)( RECT *rect, u_long *p );
    int                 (*DrawSync)( int mode );
    u8                  *unk_74;                            // D_80019A98
} unk80011420_t;

// What main runs a map program with as argv (func_8002FD50's first argument: the struct in main()'s
// frame, whose type main has not settled yet, AGENTS.md deferred list). The map programs read two
// ordering tables from it, to add their primitives to
typedef struct {
    u_long              *unk_0;                             // entry 511 (cdstg074)
    u8                  unk_4[0x8];
    u_long              *unk_C;                             // entry 1 (cdstg027)
} unkStageArg_t;

// A place in a map program's table of record places (cdstg074, cdstg078, cdstg100, cdstg127: x,
// y and four zero bytes; placeholder names, R7)
typedef struct {
    s16                 unk_0;
    s16                 unk_2;
    u8                  unk_4[0x4];
} unkStagePlace_t;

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

// The colour tables in the map data (block -5 + 0x100): 256 colours per image record of the map's
// D_8012D108.unk_38 (cdstg002's func_8015DD48 and its copies)
#define CDSTG_MAP_CLUTS     ( (u16 *)0x80164100 )

// The pointer to it, 0x80011420: the first datum of the map unit. It is in .data and every access
// is lui/lw: the map programs are built with -G0 (no $gp-relative access, gp0 0 in the headers)
extern unk80011420_t    *D_8015F634;

#endif /* CDSTG_CDSTG_H */
