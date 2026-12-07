// 8CCB8.h -- what 8CCB8.c defines

#ifndef MAIN_8CCB8_H
#define MAIN_8CCB8_H

#include "common.h"
#include "main/btl_local.h"
#include "main/game_tables.h"
#include "main/menu_window.h"
#include "main/13CAC.h"          // lineF5_t, setLineF5

// the 0x14-byte records at 0x8012D3F0, one per effect record of D_800D2CDC (a .bss common,
// owner open; placeholder names, R7)
typedef struct {
    UnkUnit_80071C48    *unk_0;     /* the unit the effect comes from */
    UnkUnit_80071C48    *unk_4;     /* its target */
    s32                 unk_8;
    s32                 unk_C;      /* read as a word by the battle overlays */
    s32                 unk_10;     /* a word: every battle-overlay access is lw/sw (cdef04,
                                       cdef06, cdef08, cdef09); main does not touch it */
} UnkEffectArg_8012D3F0;

extern UnkEffectArg_8012D3F0 D_8012D3F0[32];

// the handlers of the kinds of party unit 0's command (D_800CA690): kind, its list slot i, the
// target's group and slot, n tries.
// RULE-EXCEPTION: R25, no parameter list: func_8009DD08 calls the handlers with those six
// arguments, func_8009DC80 with two (kind, target)
typedef s32 (*UnkItemFn_800CA690)();

// the handlers of the items by id (D_800CA6C4): id, arg2, the target's group and slot.
// RULE-EXCEPTION: R25, no parameter list: func_8009EBE8 calls them with five arguments,
// func_8009EB60 with two (id, target)
typedef s32 (*UnkItemFn_800CA6C4)();

// the handlers of D_800CA72C and D_800CAA84, by id: unit acts with id on the unit of group and
// slot (placeholder name, R7)
typedef s32 (*UnkUnitFn_800CA72C)( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot );

// the handlers of the effect records by kind (func_800A1F24), as 7762C's D_800C9614 below 100
typedef void (*UnkEffectFn_800A1F24)( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec );

// .data
extern s8               D_800CA688[8];      // added to a chance, by unit 0's unk_DE[8]
extern UnkItemFn_800CA690 D_800CA690[8];  // by kind (func_8009DD08)
extern s8               D_800CA6B0[8];      // the same, by unit 1's unk_DE[8]
extern s16              D_800CA6B8[6];      // func_8009E3A4's amount for id 15, by D_800D28D8
extern UnkItemFn_800CA6C4 D_800CA6C4[16]; // by id (func_8009EBE8)
extern u8               D_800CA704[16];     // the entry ids func_8009F76C can steal
extern s16              D_800CA714[8];      // the bits func_8009FDE0 tries (7 used)
extern s16              D_800CA724[4];      // the bits func_800A0674 tries
extern UnkUnitFn_800CA72C D_800CA72C[41]; // by command id (func_800A0A54)
extern UnkUnitFn_800CA72C D_800CAA84[21]; // by command id mod 21 (func_800A152C)
extern s32              D_800CAAD8[8];      // per bit of func_800A2D98's bits
extern UnkEffectFn_800A1F24 D_800CAAF8[11]; // kinds 100..110, this unit's
extern UnkEffectFn_800A1F24 D_800CAB24[82]; // kinds 1500.., the battle overlays' (0x8017C000)
extern RECT             D_800CAC6C[3];      // the rects of the panels D_80114DF0 (func_800A6548)

// .sdata
extern s16              D_800D28D8;
extern s16              D_800D28DA;         // func_8009EA30's count, up to 10
extern RECT             D_800D28DC;         // the rects of func_800A6548
extern RECT             D_800D28E4;
extern RECT             D_800D28EC;
extern RECT             D_800D28F4;
extern RECT             D_800D28FC;
extern RECT             D_800D2904;
extern RECT             D_800D290C;
extern RECT             D_800D2914;
extern RECT             D_800D291C;
extern RECT             D_800D2924;

// the battle overlays' effect handler tables, one per hundred kinds from 200 (func_800A1F24): each
// at a fixed address in the overlay that holds those kinds (config/symbols.main.txt)
extern UnkEffectFn_800A1F24 D_8017DE40[100];
extern UnkEffectFn_800A1F24 D_8017CA88[100];
extern UnkEffectFn_800A1F24 D_8017FCAC[100];
extern UnkEffectFn_800A1F24 D_8017F974[100];
extern UnkEffectFn_800A1F24 D_8017F6EC[100];
extern UnkEffectFn_800A1F24 D_8017D708[100];
extern UnkEffectFn_800A1F24 D_80181474[100];
extern UnkEffectFn_800A1F24 D_80180538[100];
extern UnkEffectFn_800A1F24 D_80180B60[100];
extern UnkEffectFn_800A1F24 D_80180B10[100];
extern UnkEffectFn_800A1F24 D_8017DCE0[100];
extern UnkEffectFn_800A1F24 D_80182440[100];
extern UnkEffectFn_800A1F24 D_80180CCC[100];

// .bss commons the menu block sets up (owners open; UT0.OVR's func_801B0AD4 draws them)
extern POLY_G4          D_8011FAA8[2];      // a colour square, per frame
extern lineF5_t         D_80113630[2][2];   // outlines, per frame

// .sbss
extern CVECTOR          D_800D2B20;         // a colour, r = g = b (func_800A4794, func_800A5AC4)
extern s16              D_800D2B28;         // set while func_800A6DE8 enters the menu below again

// .bss
extern s32              D_800DD454[5];      // the menu stack's second argument per level (the
                                            // menu ids are 11D28's D_801136AC); a byte

// Main's view of the UT0.OVR menu functions the menu stack runs (the prototypes of
// include/ut0/ut0.h, which declares them for the overlay's own units)
void func_801B0AD4( u_long *ot, s32 buf );
void func_801B20A0( void );
void func_801B2204( void );
void func_801B2B50( s32 pad );
void func_801B5A48( u_long *ot, s32 buf );
void func_801B6BCC( u8 arg0 );
void func_801B6EAC( void );
void func_801B6F28( s32 pad );
void func_801BB41C( u_long *ot, s32 buf );
void func_801BB6D8( void );
void func_801BCEAC( s32 pad );
void func_801BD438( u_long *ot, s32 buf );
void func_801BD84C( void );
void func_801BDB78( s32 pad );
void func_801BBA3C( void );
void func_801BDB18( void );

// the menu block from func_800A6548: its panels and the file and card of the load and save menus,
// which UT0.OVR uses as well (.sbss/.bss commons, owners open; func_800A6548 reaches
// D_800D2C40 and D_800D2C4A through $gp, so the unit that holds it defines them)
extern s16              D_800D2C40;         // the file of the menus (ut0's 5A48)
extern s16              D_800D2C4A;         // and the card
extern unkPanel_t       D_800DFE48;
extern unkPanel_t       D_800DFE60;
extern unkPanel_t       D_800DFE80;
extern DR_MODE          D_800DFF28[2];      // the mode of UT0.OVR's colour square, per frame
                                            // (func_801B0AD4); main has no user. It follows
                                            // 41554's glyph shadow D_800DFE98, whose 0x90
                                            // bytes (D_800D2F82 * 9) end here
extern unkPanel_t       D_800E0560;
extern unkPanel_t       D_80104420;
extern unkPanel_t       D_80104440;
extern unkPanel_t       D_80114DF0[3];
extern unkPanel_t       D_8012DB20;
extern unkPanel_t       D_8012DB78;
extern unkPanel_t       D_8012DB90;
extern unkPanel_t       D_8012F2A8;

//
// 8CCB8.c
//
// RULE-EXCEPTION: R25, func_8009D8D8 (u16) has no declaration: 6C9EC's func_8007E340 returns its
// result without masking it, as an undeclared (int) call
u16  func_8009D8F8( UnkCtx_80071C48 *ctx );     // returns the count left
s32  func_8009D99C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *target, s32 i );
// the handlers listed by D_800CA690, by kind (func_8009DD08)
s32  func_8009DA64( UnkCtx_80071C48 *ctx, s32 kind, s32 i, s32 group, s32 slot, s32 n );
s32  func_8009DB60( UnkCtx_80071C48 *ctx, s32 kind, s32 i, s32 group, s32 slot, s32 n );
s32  func_8009D960( UnkCtx_80071C48 *ctx, s32 range, s32 chance );
s32  func_8009DC80( void );         // the D_800CA690 handler of the menu's kind
s32  func_8009DD08( UnkCtx_80071C48 *ctx, s32 slot, s32 n );
UnkEntry_80016460 *func_8009DFD8( s32 id );
s32  func_8009DFF8( s32 id );       // flag 0x1 (in battle) or 0x2 of id's D_80016460 record
s32  func_8009E040( s32 id );
s32  func_8009E06C( s32 id );       // the first byte of id's D_80016460 record (func_8009DFD8)
s32  func_8009E090( s32 id );
s32  func_8009E0B4( s32 i );
void func_8009E300( UnkCtx_80071C48 *ctx, s32 arg1 );   // arg1: func_8008B468 passes 0, unread
s32  func_8009EA30( UnkCtx_80071C48 *ctx, s32 tries );
// the handlers listed by D_800CA6C4, by id (func_8009EBE8)
s32  func_8009E228( UnkCtx_80071C48 *ctx, s32 id, s32 arg2, s32 group, s32 slot );
s32  func_8009E3A4( UnkCtx_80071C48 *ctx, s32 id, s32 arg2, s32 group, s32 slot );
s32  func_8009E4E0( UnkCtx_80071C48 *ctx, s32 id, s32 arg2, s32 group, s32 slot );
s32  func_8009E814( UnkCtx_80071C48 *ctx, s32 id, s32 arg2, s32 group, s32 slot );
s32  func_8009E908( UnkCtx_80071C48 *ctx, s32 id, s32 arg2, s32 group, s32 slot );
s32  func_8009E754( UnkCtx_80071C48 *ctx, s32 id, s32 arg2, s32 group, s32 slot );
s32  func_8009EAB4( UnkCtx_80071C48 *ctx, s32 id, s32 arg2, s32 group, s32 slot );
s32  func_8009EB60( void );         // the D_800CA6C4 handler of the menu's id
s32  func_8009E0E0( UnkUnit_80071C48 *unit, s32 i );
s32  func_8009E164( UnkCtx_80071C48 *ctx, s32 range, s32 chance );
s32  func_8009E1A0( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *target, s32 percent );
s32  func_8009E1F0( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *target, s32 percent );
s32  func_8009EBE8( UnkCtx_80071C48 *ctx );     // the last handler's result
UnkEntry_8001CC84 *func_8009EEB8( s32 id );
s32  func_8009EED4( s32 id );       // flag 0x1 of id's record
s32  func_8009EEF8( s32 id );       // flag 0x2 of id's record (func_8009EEB8)
s32  func_8009EF1C( s32 id );       // bits 2..6 of id's record: the target kinds
// the handlers listed by D_800CA72C, by id: unit acts on the unit of group and slot
s32  func_8009EF48( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot, s32 bit );
s32  func_8009F188( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot );
s32  func_8009F244( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot );
s32  func_8009F2F8( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot );
s32  func_8009F398( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot );
s32  func_8009F430( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot );
s32  func_8009F454( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot );
s32  func_8009F540( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot );
s32  func_8009F564( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot );
s32  func_8009F588( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot );
s32  func_8009F5A8( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot );
s32  func_8009F5CC( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot );
s32  func_8009F62C( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot );
s32  func_8009F650( void );
s32  func_8009F660( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot );
s32  func_8009F658( void );
s32  func_8009FA58( UnkUnit_80071C48 *unit );
s32  func_8009FA90( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot );
s32  func_8009FBA0( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot );
s32  func_8009FC08( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot );
s32  func_8009FC98( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot );
s32  func_8009FD78( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot );
s32  func_8009FDE0( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot );
s32  func_8009FE80( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot );
s32  func_8009FEE8( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot );
s32  func_8009FF68( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot );
s32  func_8009FFF0( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot );
s32  func_800A00AC( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot );
s32  func_800A0168( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot );
s32  func_800A01D0( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot );
s32  func_800A02DC( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot );
s32  func_800A0318( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot );
s32  func_800A0338( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot );
s32  func_800A03A0( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot );
s32  func_800A0458( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot );
s32  func_800A0514( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot );
s32  func_800A05C8( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot );
s32  func_800A0A54( UnkCtx_80071C48 *ctx );     // the last handler's result
UnkEntry_8001DA30 *func_800A0D2C( s32 id );
s32  func_800A0674( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot );
s32  func_800A0788( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot );
s32  func_800A091C( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot );
s32  func_800A0D48( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot, s32 bit );
s32  func_800A0E40( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot );
s32  func_800A0EE8( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot );
s32  func_800A0F88( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot );
s32  func_800A10E8( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot );
s32  func_800A152C( UnkCtx_80071C48 *ctx );     // the last handler's result
s32  func_800A1778( UnkEffectEntry_80087A74 *entry, UnkModel_800789BC **model,
                    UnkObj_800A17F0 **obj );    // 1: the entry is a model, 0: an obj
UnkMove_8006C250 *func_800A1918( UnkMove_8006C250 *move, s32 angle, s32 r );
UnkMove_8006C250 *func_800A19B0( UnkMove_8006C250 *move, s32 angle, s32 r );
s32  func_800A1A50( s32 x0, s32 y0, s32 x1, s32 y1 );
s32  func_800A1B10( s32 p0, s32 p1, s32 p2, s32 t );
void func_800A189C( UnkEffect_800877E8 *effect );
// arg2 is no u8: the callers pass it untruncated (lh of an s16 in func_800A43C8 and func_800A4794,
// lbu + 1 in the battle overlays), where a u8 parameter gives an andi/lbu. guess: s32; an s16
// gives the same bytes at every call and in the body, which stores it as a byte
void func_800A1BB0( UnkCtx_80071C48 *ctx, u8 arg1, s32 arg2, VECTOR pos, s32 time );
void func_800A1C3C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *target, UnkUnit_80071C48 *unit );
s32  func_800A1C6C( UnkCtx_80071C48 *ctx, s32 kind, s32 n, UnkEffectEntry_80087A74 *entries );
void func_800A17F0( UnkEffectEntry_80087A74 *entry, UnkObj_800A17F0 *obj, s32 arg2, s32 arg3 );
s32  func_800A1F24( UnkCtx_80071C48 *ctx );      // the D_8012D7C0 records' handlers; no value
s32  func_800A2194( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 arg2, s32 count, s32 n,
                    s32 arg5, s32 arg6 );
s32  func_800A2310( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 arg2, s32 count, s32 n,
                    s32 arg5 );
s32  func_800A2470( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 arg2, s32 count, s32 n );
void func_800A287C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
void func_800A28E0( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
void func_800A2968( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
s32  func_800A29F4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
s32  func_800A2C5C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 id );   // id: not read (func_800846F4 passes the command's entry)
void func_800A2D5C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
s32  func_800A2D98( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, u8 bits );
s32  func_800A2ACC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 arg2, s32 arg3 );
void func_800A2BBC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
void func_800A2C08( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
void func_800A2E04( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
s32  func_800A2F24( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
s32  func_800A2E80( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
s32  func_800A3060( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
s32  func_800A3170( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
s32  func_800A32A4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
s32  func_800A33B0( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_800A34B0( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
void func_800A3620( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec );
s32  func_800A3514( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_800A385C( UnkEffectEntry_80087A74 *entry, VECTOR pos, s32 far, s32 spread );
// the handlers of D_800CAAF8 after func_800A3620, kinds 101..110
void func_800A39A4( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec );
void func_800A3FEC( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec );
void func_800A43C8( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec );
void func_800A4EB4( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec );
void func_800A52C4( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec );
void *func_800A6510( s32 i );
void func_800A6548( void );
void func_800A67B0( s16 arg0, u8 arg1, u8 arg2 );
void func_800A6DE8( void );
s32  func_800A6FB0( s32 pad );
void func_800A7128( u_long **ot, s32 buf );
void *func_800A72C0( u_long *ot, void *prim );    // returns the next free primitive

#endif /* MAIN_8CCB8_H */
