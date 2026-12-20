// 8CCB8.h -- what 8CCB8.c defines

#ifndef MAIN_8CCB8_H
#define MAIN_8CCB8_H

#include "common.h"
#include "main/btl_local.h"
#include "main/game_tables.h"
#include "main/menu_window.h"
#include "main/13CAC.h"          // lineF5_t, setLineF5

// An effect's arguments (0x14 bytes; invented names, R7): btlEffectArgs[i] belongs to effect
// record i of btlEffects (a .bss common, owner open). The spawners fill it (8CCB8, the overlays'
// func_8017C070), the effect handlers read it
typedef struct {
    btlUnit_t           *unit;      /* the unit the effect comes from */
    btlUnit_t           *target;    /* its target */
    s32                 flags;      /* the spawn flags (btlSpawn_t.flags in the overlays) */
    s32                 arg;        /* read as a word by the battle overlays */
    s32                 arg2;       /* a word: every battle-overlay access is lw/sw (cdef04,
                                       cdef06, cdef08, cdef09); main does not touch it */
} btlEffectArg_t;

extern btlEffectArg_t btlEffectArgs[32];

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
typedef s32 (*UnkUnitFn_800CA72C)( btlUnit_t *unit, s32 id, s32 group, s32 slot );

// the handlers of the effect records by kind (func_800A1F24), as 7762C's btlEffectFns below 100
typedef void (*UnkEffectFn_800A1F24)( btlCtx_t *ctx, btlEffect_t *rec );

// .data
extern s8               D_800CA688[8];      // added to a chance, by unit 0's stats[STAT_LUCK]
extern UnkItemFn_800CA690 D_800CA690[8];  // by kind (func_8009DD08)
extern s8               D_800CA6B0[8];      // the same, by unit 1's stats[STAT_LUCK]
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

// .bss commons the menu block sets up (owners open; UT0.OVR's Card_DrawFileScreen draws them)
extern POLY_G4          D_8011FAA8[2];      // a colour square, per frame
extern lineF5_t         D_80113630[2][2];   // outlines, per frame

// .bss
extern s32              D_800DD454[5];      // the menu stack's second argument per level (the
                                            // menu ids are 11D28's D_801136AC); a byte

// Main's view of the UT0.OVR menu functions the menu stack runs (the prototypes of
// include/ut0/ut0.h, which declares them for the overlay's own units)
void Card_DrawFileScreen( u_long *ot, s32 buf );
void Card_OpenFileScreen( void );
void Card_CloseFileScreen( void );
void Card_FileScreenFrame( s32 pad );
void Card_DrawSaveScreen( u_long *ot, s32 buf );
void Card_OpenSaveScreen( u8 mode );
void Card_CloseSaveScreen( void );
void Card_SaveScreenFrame( s32 pad );
void Menu_DrawIconEditor( u_long *ot, s32 buf );
void Menu_OpenIconEditor( void );
void Menu_IconEditorFrame( s32 pad );
void Menu_DrawWindowEditor( u_long *ot, s32 buf );
void Menu_OpenWindowEditor( void );
void Menu_WindowEditorFrame( s32 pad );
void Menu_CloseIconEditor( void );
void Menu_CloseWindowEditor( void );

// the menu block from func_800A6548: its panels and the file and card of the load and save menus,
// which UT0.OVR uses as well (.sbss/.bss commons, owners open; func_800A6548 reaches
// saveSlot and saveCard through $gp, so the unit that holds it defines them)
extern s16              saveSlot;           // the file of the menus (ut0's 5A48)
extern s16              saveCard;           // and the card
extern menuPanel_t       D_800DFE48;
extern menuPanel_t       D_800DFE60;
extern menuPanel_t       D_800DFE80;
extern DR_MODE          D_800DFF28[2];      // the mode of UT0.OVR's colour square, per frame
                                            // (Card_DrawFileScreen); main has no user. It follows
                                            // 41554's glyph shadow D_800DFE98, whose 0x90
                                            // bytes (glyphH * 9) end here
extern menuPanel_t       D_800E0560;
extern menuPanel_t       D_80104420;
extern menuPanel_t       D_80104440;
extern menuPanel_t       D_80114DF0[3];
extern menuPanel_t       D_8012DB20;
extern menuPanel_t       D_8012DB78;
extern menuPanel_t       D_8012DB90;
extern menuPanel_t       D_8012F2A8;

//
// 8CCB8.c
//
// RULE-EXCEPTION: R25, Btl_GetArmBulletsLeft (u16) has no declaration: 6C9EC's func_8007E340
// returns its result without masking it, as an undeclared (int) call
u16  Btl_UseArmBullet( btlCtx_t *ctx );            // returns the count left
s32  func_8009D99C( btlCtx_t *ctx, btlUnit_t *target, s32 i );
// the handlers listed by D_800CA690, by kind (func_8009DD08)
s32  func_8009DA64( btlCtx_t *ctx, s32 kind, s32 i, s32 group, s32 slot, s32 n );
s32  func_8009DB60( btlCtx_t *ctx, s32 kind, s32 i, s32 group, s32 slot, s32 n );
s32  func_8009D960( btlCtx_t *ctx, s32 range, s32 chance );
s32  func_8009DC80( void );         // the D_800CA690 handler of the menu's kind
s32  func_8009DD08( btlCtx_t *ctx, s32 slot, s32 n );
fastDrawDef_t *Btl_GetFastDrawDef( s32 id );
s32  func_8009DFF8( s32 id );       // flag 0x1 (in battle) or 0x2 of id's fastDrawDefs record
s32  func_8009E040( s32 id );
s32  func_8009E06C( s32 id );       // the first byte of id's fastDrawDefs record
                                    // (Btl_GetFastDrawDef)
s32  func_8009E090( s32 id );
s32  Btl_CanPayFastDraw( s32 i );
void func_8009E300( btlCtx_t *ctx, s32 arg1 );          // arg1: Btl_FastDrawTrickster passes 0, unread
s32  func_8009EA30( btlCtx_t *ctx, s32 tries );
// the handlers listed by D_800CA6C4, by id (func_8009EBE8)
s32  func_8009E228( btlCtx_t *ctx, s32 id, s32 arg2, s32 group, s32 slot );
s32  func_8009E3A4( btlCtx_t *ctx, s32 id, s32 arg2, s32 group, s32 slot );
s32  func_8009E4E0( btlCtx_t *ctx, s32 id, s32 arg2, s32 group, s32 slot );
s32  func_8009E814( btlCtx_t *ctx, s32 id, s32 arg2, s32 group, s32 slot );
s32  func_8009E908( btlCtx_t *ctx, s32 id, s32 arg2, s32 group, s32 slot );
s32  func_8009E754( btlCtx_t *ctx, s32 id, s32 arg2, s32 group, s32 slot );
s32  func_8009EAB4( btlCtx_t *ctx, s32 id, s32 arg2, s32 group, s32 slot );
s32  func_8009EB60( void );         // the D_800CA6C4 handler of the menu's id
s32  Btl_PayFastDraw( btlUnit_t *unit, s32 i );
s32  func_8009E164( btlCtx_t *ctx, s32 range, s32 chance );
s32  func_8009E1A0( btlCtx_t *ctx, btlUnit_t *target, s32 percent );
s32  func_8009E1F0( btlCtx_t *ctx, btlUnit_t *target, s32 percent );
s32  func_8009EBE8( btlCtx_t *ctx );            // the last handler's result
enemySkillDef_t *Btl_GetEnemySkillDef( s32 id );
s32  func_8009EED4( s32 id );       // flag 0x1 of id's record
s32  func_8009EEF8( s32 id );       // flag 0x2 of id's record (Btl_GetEnemySkillDef)
s32  func_8009EF1C( s32 id );       // bits 2..6 of id's record: the target kinds
// the handlers listed by D_800CA72C, by id: unit acts on the unit of group and slot
s32  func_8009EF48( btlUnit_t *unit, s32 id, s32 group, s32 slot, s32 bit );
s32  func_8009F188( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  func_8009F244( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  func_8009F2F8( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  func_8009F398( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  func_8009F430( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  func_8009F454( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  func_8009F540( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  func_8009F564( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  func_8009F588( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  func_8009F5A8( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  func_8009F5CC( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  func_8009F62C( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  func_8009F650( void );
s32  func_8009F660( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  func_8009F658( void );
s32  func_8009FA58( btlUnit_t *unit );
s32  func_8009FA90( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  func_8009FBA0( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  func_8009FC08( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  func_8009FC98( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  func_8009FD78( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  func_8009FDE0( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  func_8009FE80( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  func_8009FEE8( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  func_8009FF68( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  func_8009FFF0( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  func_800A00AC( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  func_800A0168( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  func_800A01D0( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  func_800A02DC( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  func_800A0318( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  func_800A0338( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  func_800A03A0( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  func_800A0458( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  func_800A0514( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  func_800A05C8( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  func_800A0A54( btlCtx_t *ctx );            // the last handler's result
guardianDef_t *Btl_GetGuardianDef( s32 id );
s32  func_800A0674( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  func_800A0788( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  func_800A091C( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  func_800A0D48( btlUnit_t *unit, s32 id, s32 group, s32 slot, s32 bit );
s32  func_800A0E40( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  func_800A0EE8( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  func_800A0F88( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  func_800A10E8( btlUnit_t *unit, s32 id, s32 group, s32 slot );
s32  func_800A152C( btlCtx_t *ctx );            // the last handler's result
s32  func_800A1778( btlEffectEntry_t *entry, btlModel_t **model,
                    btlAnimObj_t **obj );       // 1: the entry is a model, 0: an obj
btlMove_t *Btl_CircleMoveXZ( btlMove_t *move, s32 angle, s32 r );
btlMove_t *Btl_CircleMoveXY( btlMove_t *move, s32 angle, s32 r );
s32  func_800A1A50( s32 x0, s32 y0, s32 x1, s32 y1 );
s32  func_800A1B10( s32 p0, s32 p1, s32 p2, s32 t );
void func_800A189C( btlEffect_t *effect );
// arg2 is no u8: the callers pass it untruncated (lh of an s16 in func_800A43C8 and func_800A4794,
// lbu + 1 in the battle overlays), where a u8 parameter gives an andi/lbu. guess: s32; an s16
// gives the same bytes at every call and in the body, which stores it as a byte
void func_800A1BB0( btlCtx_t *ctx, u8 arg1, s32 arg2, VECTOR pos, s32 time );
void func_800A1C3C( btlCtx_t *ctx, btlUnit_t *target, btlUnit_t *unit );
s32  func_800A1C6C( btlCtx_t *ctx, s32 kind, s32 n, btlEffectEntry_t *entries );
void func_800A17F0( btlEffectEntry_t *entry, btlAnimObj_t *obj, s32 arg2, s32 arg3 );
s32  func_800A1F24( btlCtx_t *ctx );             // the btlEffectList records' handlers; no value
s32  func_800A2194( btlCtx_t *ctx, btlUnit_t *unit, s32 arg2, s32 count, s32 n,
                    s32 arg5, s32 arg6 );
s32  func_800A2310( btlCtx_t *ctx, btlUnit_t *unit, s32 arg2, s32 count, s32 n,
                    s32 arg5 );
s32  func_800A2470( btlCtx_t *ctx, btlUnit_t *unit, s32 arg2, s32 count, s32 n );
void func_800A287C( btlCtx_t *ctx, btlUnit_t *unit );
void func_800A28E0( btlCtx_t *ctx, btlUnit_t *unit );
void func_800A2968( btlCtx_t *ctx, btlUnit_t *unit );
s32  func_800A29F4( btlCtx_t *ctx, btlUnit_t *unit );
s32  func_800A2C5C( btlCtx_t *ctx, btlUnit_t *unit, s32 id );                 // id: not read (func_800846F4 passes the command's entry)
void func_800A2D5C( btlCtx_t *ctx, btlUnit_t *unit );
s32  func_800A2D98( btlCtx_t *ctx, btlUnit_t *unit, u8 bits );
s32  func_800A2ACC( btlCtx_t *ctx, btlUnit_t *unit, s32 arg2, s32 arg3 );
void func_800A2BBC( btlCtx_t *ctx, btlUnit_t *unit );
void func_800A2C08( btlCtx_t *ctx, btlUnit_t *unit );
void func_800A2E04( btlCtx_t *ctx, btlUnit_t *unit );
s32  func_800A2F24( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
s32  func_800A2E80( btlCtx_t *ctx, btlUnit_t *unit );
s32  func_800A3060( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
s32  func_800A3170( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
s32  func_800A32A4( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
s32  func_800A33B0( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void func_800A34B0( btlCtx_t *ctx, btlUnit_t *unit );
void func_800A3620( btlCtx_t *ctx, btlEffect_t *rec );
s32  func_800A3514( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void func_800A385C( btlEffectEntry_t *entry, VECTOR pos, s32 far, s32 spread );
// the handlers of D_800CAAF8 after func_800A3620, kinds 101..110
void func_800A39A4( btlCtx_t *ctx, btlEffect_t *rec );
void func_800A3FEC( btlCtx_t *ctx, btlEffect_t *rec );
void func_800A43C8( btlCtx_t *ctx, btlEffect_t *rec );
void func_800A4EB4( btlCtx_t *ctx, btlEffect_t *rec );
void func_800A52C4( btlCtx_t *ctx, btlEffect_t *rec );
void *func_800A6510( s32 i );
void func_800A6548( void );
void func_800A67B0( s16 arg0, u8 arg1, u8 arg2 );
void func_800A6DE8( void );
s32  func_800A6FB0( s32 pad );
void func_800A7128( u_long **ot, s32 buf );
void *func_800A72C0( u_long *ot, void *prim );    // returns the next free primitive

#endif /* MAIN_8CCB8_H */
