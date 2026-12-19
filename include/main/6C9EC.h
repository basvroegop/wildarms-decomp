// 6C9EC.h -- what 6C9EC.c defines (signatures from the call sites)

#ifndef MAIN_6C9EC_H
#define MAIN_6C9EC_H

#include "common.h"
#include "main/menu_window.h"
#include "main/btl_local.h"

// this unit's .data (still asm)
extern u8   D_800C9420[72];         // the kind of each message id (func_8007D660's switch)
// D_800C9468: func_8007F42C was compiled against a larger object (decision R in AGENTS.md); 6C9EC.c
// defines D_800C9468_AS_ARRAY and declares it itself
#ifndef D_800C9468_AS_ARRAY
extern u8   D_800C9468[4];          // state bits 11..14 (func_8007F42C)
#endif
extern VECTOR D_800C946C[8];            // the targets func_8007F4C0 picks from
extern s16  D_800C94EC[5];          // state bits (padded to 6 entries, like the next two) whose
extern s16  D_800C94F8[5];          // values raise the unk_DE stat of this index (func_8007F710),
extern s16  D_800C9504[5];          // by this many more for character 1 with unk_F9 3
extern s16  D_800C9510[];           // state bits, -1 ends (func_800804C4)
extern s16  D_800C952C[];           // state bits, -1 ends (func_80080554)
extern s16  D_800C9530[10];         // chances in 0x200, by counter (func_80080720)
extern s32  D_800C9544[5];          // chances in 100, by a unit's unk_DE[8] (func_80081634)

// this unit's .sdata
extern s32  D_800D2870;             // set by func_800808A8 for func_800808E0
extern u8   D_800D2874;             // 1-based unit of group 4, 0 for none

// .sbss this unit reaches through $gp (defined here): what func_80080BD4 copies to a unit's
// unk_12C, unk_12E (func_80080F64 sets them)
extern s32  D_800D2A90;
extern s32  D_800D2A94;

// this unit's .bss (still asm): the message text func_8007D660 builds (the asm labels at +0xA
// and +0x11 are places in it)
extern char D_800DCA98[0x30];

//
// 6C9EC.c
//
void func_8007D60C( UnkStruct_80114CD0 *box, s32 arg1 );
// RULE-EXCEPTION: R25, no parameter list: the callee reads six arguments (arg4 a word at 0x40,
// arg5 a halfword at 0x44 of its caller's frame); 62670, 7EDCC and 8CCB8 pass six, 712B4 and
// 74684 seven, and 33EE8's func_80047B88 seven on one path and six on the other
void func_8007D660();
s32  func_8007DAF4( UnkCtx_80071C48 *ctx );
void func_8007DB28( UnkNum_8007DDBC *num, UnkObj_8008E14C *obj, s32 value );
void func_8007DDBC( s32 kind, s32 group, s32 slot );
void func_8007E064( s32 kind );
void func_8007E088( u_long *ot, menuPanel_t *panel, s32 id, s32 arg3 );
void func_8007E160( u8 *arg0, u8 *arg1, UnkCtx_80071C48 *ctx );
s32  func_8007E220( s32 id, s32 member );
s32  func_8007E2B0( s32 id, s32 member );
s32  func_8007E340( s32 index, s32 id, s32 member );
s32  func_8007E554( s32 id );
s32  func_8007E640( s32 slot );
void func_8007E7F4( void );
void func_8007E934( void );
void func_8007E964( menuWindow_t *win );
void func_8007E9F0( menuWindow_t *win );
// 858BC's func_80096504 calls it without this prototype and with two arguments (decision A)
#ifndef FUNC_8007EA84_UNPROTOTYPED
void func_8007EA84( menuWindow_t *win, s32 slot, s32 which );
#endif
void func_8007EB3C( menuWindow_t *win, s32 slot, s32 which );
// RULE-EXCEPTION: R25, no parameter list: the definition takes ( menuWindow_t *win, s32 slot,
// s32 id, s32 target, s32 kind ); its only caller, 83188's func_80095BF4, passes five arguments
// three times and four once (retail stores no fifth argument before that call)
void func_8007EBF4();
void func_8007EC70( menuWindow_t *win, s32 slot, s32 id, s32 which );
void func_8007ECD4( menuWindow_t *win, s32 slot, s32 id, s32 target, s32 which, s32 group );
void func_8007EE0C( menuWindow_t *win, s32 slot, s32 id, s32 kind );
void func_8007EF14( UnkCtx_80071C48 *ctx, s32 id );
void func_8007EFB0( menuWindow_t *win, s32 i );
void func_8007EFE8( menuWindow_t *win, u8 *groups, u8 *slots, s32 slot, s32 arg4 );
void func_8007F12C( menuWindow_t *win, s32 slot, s32 arg2 );
void func_8007F1CC( s32 slot, s32 arg1 );
s32  func_8007F298( s32 slot, s32 value, s32 dir );
s32  func_8007F378( menuWindow_t *win, s32 slot, s32 dir );
u8   func_8007F42C( UnkUnit_80071C48 *unit, u8 flags );
void func_8007F4C0( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkMove_8006C250 *move );
void func_8007F588( UnkUnit_80071C48 *unit );
void func_8007F5E0( UnkUnit_80071C48 *unit, s32 mode );
void func_8007F710( UnkUnit_80071C48 *unit );
void func_8007FA2C( s32 flag );     // updates every unit of the party and the groups with flag
void func_8007FBAC( void );
s32  func_8007FEF0( UnkUnit_80071C48 *unit, s32 mode );   // whether the unit is closed to mode
void func_80080018( UnkUnit_80071C48 *unit );
s32  func_80080168( UnkUnit_80071C48 *unit );
s32  func_80080284( UnkUnit_80071C48 *unit, s32 mode );
s32  func_80080364( UnkUnit_80071C48 *unit );
void func_8008046C( s16 *value, s16 percent, s32 max );   // a battle unit's stats (func_8007F710)
void func_800804C4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
void func_80080554( UnkState_80080554 *state );
void func_800805CC( UnkUnit_80071C48 *unit, s32 bit );
void func_80080720( UnkState_80080554 *state, s32 bit );
void func_800807C4( void );
void func_80080800( UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
void func_8008086C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
void func_800808A8( UnkUnit_80071C48 *unit, s32 arg1 );
s32  func_800808E0( UnkUnit_80071C48 *unit, s32 kind );
void func_80080B90( void );        // party slots' D_80133DD8.unk_414 from D_800D2CAC
s32  func_80080BD4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 flags );   // no value (implicit int)
void func_80080D0C( UnkCtx_80071C48 *ctx, s32 group, s32 slot, s32 kind );
void func_80080EC4( UnkCtx_80071C48 *ctx, s32 group, s32 slot );
void func_80080EE4( UnkCtx_80071C48 *ctx, s32 group, s32 slot );
void func_80080F04( UnkCtx_80071C48 *ctx, s32 group, s32 slot );
void func_80080F24( UnkCtx_80071C48 *ctx, s32 group, s32 slot );
void func_80080F44( UnkCtx_80071C48 *ctx, s32 group, s32 slot );
void func_80080F64( UnkCtx_80071C48 *ctx, s32 group, s32 slot, UnkUnit_80071C48 *other );
                                // kind 12, with other's group and slot as the unit's unk_12C/12E
s32  func_80080F94( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 group, s32 slot );
s32  func_80081074( UnkCtx_80071C48 *ctx, s32 arg1 );
void func_800817D4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
s32  func_80081634( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
s32  func_800818B8( UnkUnit_80071C48 *unit );
u8   *func_800818DC( UnkUnit_80071C48 *unit );
s32  func_800819B4( UnkUnit_80071C48 *unit );
s32  func_80081A90( UnkUnit_80071C48 *unit );
s32  func_80081BA0( UnkUnit_80071C48 *unit );
s32  func_80081C1C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
s32  func_80081D3C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *target, s32 flag );
s32  func_80081E2C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );   // 1 when it acted

#endif /* MAIN_6C9EC_H */
