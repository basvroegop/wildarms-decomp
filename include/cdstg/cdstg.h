// cdstg.h -- what every map program of BIN\CDSTG.BIN shares: how WILDARMS.EXE runs it, the types of
// its tables, and the pointer to main's interface table (reports/overlays.md section 6; invented
// names, R7)
//
// The archive holds one program per map, entry n for gameState.map n. A program is linked on its
// own and has no direct call or address into WILDARMS.EXE: it reaches main only through the table
// at 0x80011420, by the pointer mainIface each map unit defines as its first datum. Main runs it
// by Exec, with argc and argv as the request (mapIface.requests is handled after each):
//   argc n > 0   mapHandlers[n - 1].start( n ): starts effect n (Fld_CallMapProgram, for the script
//                command MapProgram or a rectangle of the map)
//   argc 0       mapHandlers[id - 1].step( rec, ots, buf ): once a frame for every record of
//                mapRecs in use, mainIface->rec (Fld_RunMapProgram); an id < 0 asks the effect to
//                end. What an effect keeps in the record's work fields is in its handlers' docs
//   argc -n < 0  mapHandlers[n - 1].step( n, actor ): the behaviour of an actor whose state the
//                program owns, ACTS_PROGRAM + n (Fld_UpdateActors); only the 12 programs with a
//                0xE0-byte main
// The scripts of the map also call functions of the program by address (opcode 24, CallCode); a
// result goes to scriptResult. Names: Map_Start<Effect>, Map_Step<Effect>, Map_Actor<Behaviour>,
// and Map_<VerbNoun> for what the scripts call and for helpers. A function several programs have a
// copy of has the same name in each, as mainIface, mapHandlers, mapRecs and mapRecAnims have.

#ifndef CDSTG_CDSTG_H
#define CDSTG_CDSTG_H

#include "common.h"
#include "main/main.h"

// The table at 0x80011420 in WILDARMS.EXE, mapIface_t, is main's: include/main/game_state.h

// What main runs a map program with as argv: Fld_RunMapProgram's first argument, the object in
// main()'s frame, which is an array of ordering-table pointers (AGENTS.md, decision F: main fills
// words 0-3 with ClearOTagR, and Fld_DrawModeChars uses word 4 as an ordering table as well): the
// tables of buffer 0 and 1 are main's bigOts, smallOts and rootOts (sys_main.h). The map programs
// add their primitives to tables 0 (entry 511, cdstg074), 2 (entry 1, cdstg098), 3 (entry 1,
// cdstg027) and 4 (entry 4, cdstg035). guess: 5 entries; main's object may be larger
typedef struct {
    u_long              *ot[5];
} mapOts_t;

// A place on the screen in a table of record places (cdstg074, cdstg078, cdstg100, cdstg127)
typedef struct {
    s16                 x;
    s16                 y;
    u8                  unk_4[0x4];     // zero; not read
} mapPlace_t;

// A spot of the map that puts the party on a layer (Map_SetPartyLayer of cdstg037, cdstg067,
// cdstg071, cdstg119, cdstg120): a layer of -1 ends the list
typedef struct {
    s16                 x;
    s16                 z;
    s16                 layer;          // the bodies' layer: twice the index of the layer record
} layerSpot_t;

// A sprite's place in a map program's table (cdstg003, cdstg020: 15 places)
typedef struct {
    s16                 x;              // the records keep them in 16ths
    s16                 y;
    s16                 kind;           // the entry of the program's RECT table of texture areas
    s16                 unk_6;          // 0; not read
} mapSprite_t;

// One entry of mapHandlers, a map program's handler table (in the map unit's .data): effect n is
// entry n - 1
typedef struct {
    void                (*start)( s32 n );
    // RULE-EXCEPTION: R25, the programs call step with different arguments: (record, argv, the
    // table's buf) in most, also (-argc, argv) in cdstg005's main, (record) in cdstg055's
    void                (*step)();
} mapHandler_t;

// A DR_MODE set up in place, the way the map programs do it: the whole tag word (length 2, no
// link), the draw mode word and no texture window. libgpu.h has only the function SetDrawMode (its
// macro setDrawMode came with library 4.6, and stores the length alone). Retail evaluates the
// primitive's address afresh at each of the three stores, as a macro argument is (cdstg074's
// Map_StartLayerBackdrop and its copies; invented name, R7)
#define setStgDrawMode( p, dfe, dtd, tpage ) \
    ( (p)->tag = 2 << 24, (p)->code[0] = _get_mode( dfe, dtd, tpage ), (p)->code[1] = 0 )

// A DR_TWIN set up in place from a RECT, the way the map programs do it: the whole tag word
// (length 2, no link), the texture window word and a zero word. The window word is not libgpu's
// _get_tw (which masks with 0xFF and takes the complement of w - 1, h - 1): the programs shift x
// and y and divide w and h by 8 (cdstg098's Map_StartBand and its copies; invented name, R7)
#define setStgTexWindow( p, tw ) \
    ( (p)->tag = 2 << 24, \
      (p)->code[0] = 0xE2000000 | (tw)->y >> 3 << 15 | (tw)->x >> 3 << 10 | \
                     ( 32 - (tw)->h / 8 ) << 5 | ( 32 - (tw)->w / 8 ), \
      (p)->code[1] = 0 )

// The colour tables in the map data (block -5 + 0x100): 256 colours per image record of the map's
// fldMap.images (cdstg002's Map_StepGreyMap and its copies)
#define CDSTG_MAP_CLUTS     ( (u16 *)0x80164100 )

// The pointer to it, 0x80011420: the first datum of the map unit. It is in .data and every access
// is lui/lw: the map programs are built with -G0 (no $gp-relative access, gp0 0 in the headers)
extern mapIface_t    *mainIface;

#endif /* CDSTG_CDSTG_H */
