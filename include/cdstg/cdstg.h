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
// deferred list), so its type lives here for now
typedef struct {
    u32                 unk_0;
    int                 (*unk_4)( int a );                  // rsin
    int                 (*unk_8)( int a );                  // rcos
    int                 (*unk_C)( void );                   // rand
    u32                 unk_10;                             // D_800D2C50 (func_8002FD50)
    u32                 unk_14;                             // func_8002FD50's second argument;
                                                            // main passes it to the handler
    unkGame_t           *unk_18;                            // D_80133DD8
    u32                 unk_1C;
    u32                 unk_20;
    unk800D2D38_t       *unk_24;                            // the record main runs the program for
                                                            // (func_8002FD50)
    s32                 unk_28;                             // D_800D2D1C: actors in unk_2C
    UnkActor_8003ADE8   *unk_2C;                            // D_80120350
    u32                 unk_30;
    unk8011FB28_t       *unk_34;                            // D_8011FB28
    unk80120340_t       *unk_38;                            // D_80120340
    UnkStruct_80134268  *unk_3C;                            // D_80134268
    s32                 *unk_40;                            // D_80104570
    unk8010DFB8_t       *unk_44;                            // D_8010DFB8
    unk8012D108_t       *unk_48;                            // D_8012D108
    unk8012D0B0_t       *unk_4C;                            // D_8012D0B0
    MATRIX              *(*unk_50)( SVECTOR *r, MATRIX *m );  // RotMatrix
    MATRIX              *(*unk_54)( MATRIX *m, VECTOR *v );   // TransMatrix
    MATRIX              *(*unk_58)( MATRIX *m, VECTOR *v );   // ScaleMatrix
    unk80120240_t       *unk_5C;                            // D_80120240
    u32                 unk_60;                             // 0 in retail; main writes it
    s32                 *unk_64;                            // D_800D2EE8
    u32                 unk_68;
    int                 (*unk_6C)( RECT *rect, u_long *p ); // LoadImage
    int                 (*unk_70)( int mode );              // DrawSync
    u8                  *unk_74;                            // D_80019A98
} unk80011420_t;

// One entry of a map program's handler table (the map unit's .data), by script argument: main
// runs unk_0 with argc n > 0 (func_8002FB14: Exec( header, n, NULL )), and with argc 0 unk_4 of
// the entry the record unk_24 of the table names (its unk_4, < 0 while off)
typedef struct {
    void                (*unk_0)( s32 n );
    // RULE-EXCEPTION: R25, the programs call unk_4 with different arguments: (record, argv, the
    // table's unk_14) in most, also (-argc, argv) in cdstg005's main, (record) in cdstg055's
    void                (*unk_4)();
} unkStageHandler_t;

// The pointer to it, 0x80011420: the first datum of the map unit. It is in .data and every access is
// lui/lw: no map program has a $gp-relative access, and their exec headers have gp0 0
extern unk80011420_t    *D_8015F634;

#endif /* CDSTG_CDSTG_H */
