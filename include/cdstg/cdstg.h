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

// The table at 0x80011420 in WILDARMS.EXE, unk80011420_t, is main's: include/main/game_state.h

// What main runs a map program with as argv: Fld_RunMapProgram's first argument, the object in
// main()'s frame, which is an array of ordering-table pointers (AGENTS.md, decision F: main fills
// words 0-3 with ClearOTagR, and Fld_DrawModeChars uses word 4 as an ordering table as well). The map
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
// runs unk_0 with argc n > 0 (Fld_CallMapProgram: Exec( header, n, NULL )), and with argc 0
// unk_4 of the entry the record unk_24 of the table names (its unk_4, < 0 while off)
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
// fldMap.unk_38 (cdstg002's func_8015DD48 and its copies)
#define CDSTG_MAP_CLUTS     ( (u16 *)0x80164100 )

// The pointer to it, 0x80011420: the first datum of the map unit. It is in .data and every access
// is lui/lw: the map programs are built with -G0 (no $gp-relative access, gp0 0 in the headers)
extern unk80011420_t    *D_8015F634;

#endif /* CDSTG_CDSTG_H */
