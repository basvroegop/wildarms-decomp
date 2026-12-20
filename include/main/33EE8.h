// 33EE8.h -- what 33EE8.c defines: the character, entry and list helpers (signatures from the
// call sites)

#ifndef MAIN_33EE8_H
#define MAIN_33EE8_H

#include "common.h"
#include "main/menu_window.h"
#include "main/game_state.h"
#include "main/281D4.h"
#include "main/btl_local.h"
#include "main/game_tables.h"

extern s8               D_800C7F6C[3][16];  // .data (still asm): func_800465D8's unk_1C steps,
                                            // by row (unk_1C at 4, at 0, else)
extern s16              D_800C8554[20];     // .data (still asm): x and z offsets of the 20
extern s16              D_800C857C[20];     // effects func_8004AB98 starts around the leader
extern RECT             D_800C85A4[];       // .data: the text box panel rects (41554); [3] the
                                            // choice panel's, [4]..[6] D_80117A18's ([4] and [5]
                                            // the timer without and with tenths)
extern s32              D_800D2620;
extern s32              D_800D2624;
extern s16              D_800D2628;
extern s16              D_800D262A;
extern s16              D_800D262C;
extern s32              D_800D2630;         // returned by func_8004CF6C, -1 for none
extern s32              D_800D2634;
extern s32              D_800D2638;
extern s32              D_800D263C;         // set by func_8003B11C (281D4)
extern s32              D_800D2640;
extern s16              D_800D2E54;         // .sbss common
extern s32              D_800D2E24;         // .sbss common: a sound id (func_8004FBC4)
// .sbss commons this unit reaches through $gp (2D704 reaches some of them absolutely); cleared
// together by func_8004A9F8. The counters of func_8004AB98's actions: D_800D2F1A the actor the
// leader touched (kind 3), D_800D2F1C and D_800D2F36 frames left (kinds 9 and 8)
extern s16              D_800D2F1A;         // also 281D4
extern s16              D_800D2F1C;
extern s16              D_800D2F1E;
extern s16              D_800D2F24;
extern s16              D_800D2F26;
extern s16              D_800D2F2C;
extern s16              D_800D2F2E;
extern s16              D_800D2F34;
extern s16              D_800D2F36;
extern s16              D_800D2F38;
extern s16              D_800D2F6C;
extern s16              D_800D2F6E;
extern s32              D_800D2C8C;         // the current area's tile rectangle: left, top
extern s32              D_800D2C90;         // (func_8004CBFC; also 13CAC)
extern s32              D_800D3054;         // columns
extern s32              D_800D3040;         // rows
extern s32              D_800D2CC0;         // where it is placed
extern s32              D_800D2CC8;
extern RECT             *D_800D2F90;        // the text box's panel rects (func_8004BF6C)
extern s32              D_800D2F9C;         // the text box's colour flags
extern s32              D_800D2FB8;
// read only by this unit's C so far (owners open: .sbss commons)
extern s16              D_800D2C4C;         // set to 1 by Fld_SetViewSize
extern s16              D_800D2C6A;         // the screen's columns + 1 (Fld_SetViewSize)
extern s16              D_800D2C72;         // its rows + 1
extern s16              D_800D3052;         // its columns
extern s16              D_800D2E5C;         // the menu func_8004EAF0 opens
extern s16              D_800D2E40;         // .sbss common defined here (func_8004D5FC)
extern s32              D_800D2E2C;         // indexes D_800C75E8 (func_8004BD4C)
extern u8               D_800D2DE0;         // .sbss common: nonzero clears the flags and script
                                            // variables when a map starts (func_8004BD4C)
extern s32              D_8010E158;         // in the range of D_8010DFB8, like 2D704's
extern s32              D_8010E15C;         // D_8010E160
// D_800D3048: 33EE8 was compiled against another declaration, a larger object (decision R in
// AGENTS.md): 33EE8.c defines D_800D3048_AS_ARRAY and declares it itself
#ifndef D_800D3048_AS_ARRAY
extern u16              D_800D3048;         // the ground func_80043024 found (2D704 reaches
                                            // it through $gp)
#endif
extern s16              D_800D2F80;         // .sbss common defined here: how many script
                                            // starts wait (at most 4, func_800500F4)
extern s32              D_801176E8[4];      // the waiting starts: actor kind,
extern s32              D_801176D8[4];      // flag to set,
extern UnkActor_8003ADE8 *D_8011FB18[4];    // and actor
extern u8               *D_800D2C80;        // .sbss commons defined here: parts of the map data
extern u8               *D_800D2C74;        // (func_8004BBE4); func_80025208's -9 and -16

// an entry handler (the table D_800C7F9C, indexed by entry id): uses entry id in mode on the
// character target (-1 for none); placeholder names, R7
typedef s32 (*unkEntryHandler_t)( s32 id, s32 mode, s32 target );

extern unkEntryHandler_t D_800C7F9C[];      // .data (still asm): the entry handlers

// a battle entry handler (the table D_800C839C, indexed by entry id): uses entry id on unit
// (NULL from the menus, func_8004A3B4); arg2, arg3 are mode and target, or group and slot;
// placeholder names, R7
typedef s32 (*unkBtlEntryHandler_t)( UnkUnit_80071C48 *unit, s32 id, s32 arg2, s32 arg3 );

extern unkBtlEntryHandler_t D_800C839C[];   // .data (still asm)

// a script operator (the table D_800C8680, indexed by the opcode byte): reads its operands at
// *cursor; set > 0 makes a variable take the value of the expression after it
typedef s32 (*unkScriptOp_t)( u8 **cursor, s32 set );

extern unkScriptOp_t    D_800C8680[];       // .data (still asm): the script operators

// a script command (the table D_800C85DC, indexed by the opcode byte; 41 of them): returns -2 to
// go on with the next opcode, -1 to stop for this frame, or an opcode to run again next frame.
// RULE-EXCEPTION: R25, no parameter list: the commands take ( void ) or ( s32 op ), and
// func_80050464 calls every one with the opcode and its pad word
typedef s32 (*unkScriptCmd_t)();

extern unkScriptCmd_t   D_800C85DC[41];     // .data (still asm): the script commands

//
// 33EE8.c
//
void func_80044B08( unkActorBody_t *body, s32 *dx, s32 *dz );
s32  func_80044BF4( unkActorBody_t *body, s32 mask, s32 *dx, s32 *dz );   // 1 + the actor hit
void func_80044F64( void );
void func_80044F78( void );
void func_80044F88( unkActorBody_t *body );
s32  func_800452BC( unkGame_t *game, s32 dir, s32 dx, s32 dz, s32 push );
s32  func_800457C8( unkActorBody_t *body );     // 1 + the actor at body's place, or 0
void func_800458BC( s32 slot );
void func_800458D0( s32 slot );
s32  func_80045954( menuWindow_t *win, s32 slot );    // implicit int (no return value)
void func_80045B58( menuWindow_t *win );        // the callee does not read win
void func_80045BC0( menuWindow_t *win, s32 ch, s32 slot );
void func_80045D3C( void );
void func_80045DC8( void );
void func_80045E74( void );
s32  func_80045F84( s32 n );
s32  func_80045FB0( s32 value, s32 max, s32 status );   // 2 when value <= max / 10 or status
s32  func_80045FEC( unkCharacter_t *ch );       // text colour flags for ch
s32  func_8004600C( s32 value, s32 max );       // text colour of value out of max: 6 at 0, 5 at
                                                // max, 2 at or below a tenth, else D_800D2558
s32  func_80046058( s32 id );       // slot of id in D_80133DD8.unk_174, or a free one
s32  func_800460CC( s32 id );          // how many of entry id the list holds
s32  func_80046124( s32 id );       // equipment slots holding entry id
s32  func_80046178( s32 ch, s32 slot, s32 i );
s32  func_800461DC( UnkStruct_800A8950 *rec, s32 i, s32 id );
void func_80046274( unkCharacter_t *ch, s32 slot, s32 list );   // fills D_801064C0 from ch
void func_800465D8( s32 id, s32 level );
s32  func_800467C4( s32 id, s32 exp );    // levels gained
void func_800468F8( void );
void func_80046908( void );
void func_80046BFC( unkCharacter_t *ch, s32 id );
void func_80046CE8( unkCharacter_t *ch, s32 id, s32 clamp );
void func_80046E1C( unkCharacter_t *ch );
void func_80046EE0( unkCharacter_t *ch, s32 slot, s32 list );
UnkStruct_800139CC *func_8004702C( s32 id );
s32  func_80047048( s32 id );
s32  func_80047090( s32 id );
s32  func_800470BC( UnkStruct_800139CC *rec );
s32  func_80047114( s32 id, s32 mode, s32 target );    // a D_800C7F9C handler; reads no mode
s32  func_800475B8( s32 id, s32 mode, s32 target );
s32  func_80047718( s32 id, s32 mode, s32 target );
s32  func_800477B4( s32 id, s32 mode, s32 target );
s32  func_80047874( s32 arg0, s32 arg1, s32 arg2 );    // a D_800C7F9C handler; reads no argument
s32  func_800478AC( void );         // a D_800C7F9C handler
s32  func_80047928( void );         // a D_800C7F9C handler
s32  func_80047C88( s32 id );       // a D_800C7F9C handler; no return value
s32  func_80047B24( s32 id, s32 arg1, s32 arg2 );
s32  func_80047D0C( s32 id, s32 mode, s32 target );
s32  func_80047D58( void );         // uses the entry of the current list slot
s32  func_80047E08( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );     // the callee does not
                                                                        // read ctx
UnkEntry_800173E4 *func_80047EE4( s32 id );
s32  func_80047F00( s32 id );
s32  func_80047F48( s32 id );
s32  func_80047F74( s32 id );
s32  func_80047FC4( UnkEntry_800173E4 *e );
s32  func_80047FFC( UnkUnit_80071C48 *unit, s32 n );
s32  func_800483A0( UnkUnit_80071C48 *unit, s32 id );
s32  func_800483F4( UnkUnit_80071C48 *unit, s32 id );
s32  func_80048444( UnkUnit_80071C48 *unit, s32 id );
s32  func_80048494( UnkUnit_80071C48 *unit, s32 id, s32 arg2, s32 arg3 );
s32  func_8004854C( UnkUnit_80071C48 *unit, s32 id, s32 arg2, s32 arg3 );
s32  func_80048604( UnkUnit_80071C48 *unit, s32 id );
s32  func_80048660( UnkUnit_80071C48 *unit );
s32  func_8004874C( UnkUnit_80071C48 *unit, s32 id );
s32  func_800487F0( UnkUnit_80071C48 *unit, s32 id, s32 arg2, s32 arg3 );
s32  func_800489BC( UnkUnit_80071C48 *unit, s32 id, s32 arg2, s32 arg3 );
s32  func_80048A40( UnkUnit_80071C48 *unit, s32 id, s32 arg2, s32 arg3 );
s32  func_80048AC4( UnkUnit_80071C48 *unit, s32 id, s32 arg2, s32 arg3 );
s32  func_80048B7C( UnkUnit_80071C48 *unit, s32 id );
s32  func_80048BD8( UnkUnit_80071C48 *unit, s32 id, s32 arg2, s32 arg3 );
s32  func_80048C90( UnkUnit_80071C48 *unit, s32 id, s32 arg2, s32 arg3 );
s32  func_80048D48( UnkUnit_80071C48 *unit, s32 id, s32 arg2, s32 arg3 );
s32  func_80048E14( UnkUnit_80071C48 *unit, s32 id, s32 arg2, s32 arg3 );
s32  func_80048EE0( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot );
s32  func_80048FF0( void );
void func_80048FF8( UnkUnit_80071C48 *unit );     // clears a fixed set of the unit's state bits
s32  func_800493C4( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot );
s32  func_8004946C( UnkUnit_80071C48 *unit, s32 id );
s32  func_80049508( UnkUnit_80071C48 *unit, s32 id, s32 arg2, s32 arg3 );
s32  func_800495E0( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot );
s32  func_80049704( UnkUnit_80071C48 *unit, s32 id, s32 arg2, s32 arg3 );
s32  func_800497C8( UnkUnit_80071C48 *unit );
s32  func_800497EC( UnkUnit_80071C48 *unit, s32 id, s32 arg2, s32 arg3 );
s32  func_800498CC( UnkUnit_80071C48 *unit, s32 id, s32 arg2, s32 arg3 );
s32  func_80049984( UnkUnit_80071C48 *unit, s32 id );
s32  func_800499E8( UnkUnit_80071C48 *unit );
s32  func_80049A0C( UnkUnit_80071C48 *unit, s32 id );
s32  func_80049A68( UnkUnit_80071C48 *unit, s32 id );
s32  func_80049AC4( UnkUnit_80071C48 *unit );
s32  func_80049B00( UnkUnit_80071C48 *unit, s32 id, s32 arg2, s32 arg3 );
s32  func_80049B70( UnkUnit_80071C48 *unit, s32 id, s32 group );
s32  func_80049C64( UnkUnit_80071C48 *unit, s32 id );
s32  func_80049D50( UnkUnit_80071C48 *unit, s32 id, s32 group );
s32  func_80049EBC( UnkUnit_80071C48 *unit );
s32  func_80049EFC( UnkUnit_80071C48 *unit, s32 id, s32 mode );
s32  func_8004A0F4( UnkUnit_80071C48 *unit, s32 id );
s32  func_8004A150( UnkUnit_80071C48 *unit, s32 id );
s32  func_8004A170( UnkUnit_80071C48 *unit, s32 id );
s32  func_8004A190( UnkUnit_80071C48 *unit, s32 id );
s32  func_8004A1B0( UnkUnit_80071C48 *unit, s32 id );
s32  func_8004A1D0( UnkUnit_80071C48 *unit, s32 id );
s32  func_8004A22C( UnkUnit_80071C48 *unit, s32 id );
s32  func_8004A24C( UnkUnit_80071C48 *unit, s32 id );
s32  func_8004A26C( UnkUnit_80071C48 *unit, s32 id, s32 arg2, s32 arg3 );
void func_8004A338( UnkUnit_80071C48 *unit, s32 id, s32 group, s32 slot );
s32  func_8004A3B4( void );          // func_80047D58 for the battle handlers
s32  func_8004A45C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
s32  func_8004A4E4( UnkCtx_80071C48 *ctx );     // the last handler's result (the callers drop it)
s32  func_8004A964( UnkUnit_80071C48 *unit, s32 id, s32 arg2, s32 arg3 );
void func_8004A9F8( void );
s32  func_8004AA24( unk80133EBC_t *rec );
void func_8004AA90( unkGame_t *game, s32 kind );
s32  func_8004AB98( unkGame_t *game, s32 v, s32 *p ); // a step of Fld_RunPlayer's chain
void Fld_SetViewSize( s32 flags );
void func_8004BBC4( void );
void func_8004BBE4( void );
void func_8004BD4C( void );
void func_8004BF6C( void );
s32  func_8004BFCC( void );
void func_8004C0BC( void );
s32  func_8004C140( void );     // an actor id for Fld_GetActor (the callers do not sign-extend)
s32  func_8004C34C( void );
s32  func_8004C41C( void );
s32  func_8004C660( s32 op );
s32  func_8004C9E0( void );
s32  func_8004CA10( void );
s32  func_8004CA4C( void );
s32  func_8004CAA4( void );
s32  func_8004CAEC( void );
void func_8004CBFC( s32 area );
void func_8004CC68( s32 n );
void func_8004CD30( s32 area );
void func_8004CDD0( s32 n );
void func_8004CE8C( void );
void func_8004CEF8( void );
s32  func_8004CF6C( void );
void func_8004CF78( s32 x, s32 z, s32 dir );
void func_8004D000( s32 op );
s32  func_8004D5E0( s32 arg0 );
s32  func_8004D968( s32 op );
s32  func_8004E264( void );
s32  func_8004E418( void );
s32  func_8004E9F0( void );
s32  func_8004ECB0( void );
s32  func_8004ED94( s32 op );
s32  func_8004F394( void );
s32  func_8004F458( void );
s32  func_8004FBC4( void );
s32  func_8004FC5C( void );
void func_8004FFDC( void );
s32  func_80050014( void );
void func_8005008C( void );
s32  func_800500AC( void );
void func_800500F4( s32 kind, s32 flag, UnkActor_8003ADE8 *actor );
void func_800502E0( s32 i );
void func_80050354( s32 i );
void func_800503F0( void );
s32  func_80050464( s32 pad );
u8   *func_80050BD4( u8 *p );
u8   *func_80050C14( u8 *p );
u8   *func_80050C4C( u8 *p, s32 cond );
s32  func_80050C78( u8 **cursor );      // runs the script opcode at *cursor (D_800C8680)
s32  func_80050CC4( u8 **cursor, s32 set );
s32  func_80050CF0( u8 **cursor, s32 set );
s32  func_80050D24( u8 **cursor, s32 set );
s32  func_80050D44( u8 **cursor, s32 set );
void func_80050DC0( s32 i );
void func_80050E04( s32 i );
s32  func_80050E4C( s32 i );                    // flag i of D_80104570: -1 when set
s32  func_80050E90( u8 **cursor, s32 set );
s32  func_80050F88( u8 **cursor, s32 set );
s16  func_80050FD0( void );
s32  func_80050FDC( u8 **cursor, s32 set );
s32  func_80051010( u8 **cursor, s32 set );
s32  func_800513C4( u8 **cursor, s32 set );
s32  func_80051450( u8 **cursor, s32 set );
s32  func_800514DC( u8 **cursor, s32 set );
s32  func_80051568( s32 id, s32 n );
s32  func_80051714( u8 **cursor, s32 set );
s32  func_80051780( u8 **cursor, s32 set );
s32  func_800518B8( u8 **cursor, s32 set );
s32  func_80051A20( u8 **cursor, s32 set );
s32  func_80051D7C( u8 **cursor, s32 set );
s32  func_80051DBC( u8 **cursor, s32 set );
s32  func_80051DFC( u8 **cursor, s32 set );
s32  func_80051E38( u8 **cursor, s32 set );
s32  func_80051E78( u8 **cursor, s32 set );
s32  func_80051EB4( u8 **cursor, s32 set );
s32  func_80051EF4( u8 **cursor, s32 set );
s32  func_80051F2C( u8 **cursor, s32 set );
s32  func_80051F64( u8 **cursor, s32 set );
s32  func_80051F9C( u8 **cursor, s32 set );
s32  func_80051FBC( u8 **cursor, s32 set );
s32  func_80051FF4( u8 **cursor, s32 set );
s32  func_8005202C( u8 **cursor, s32 set );
s32  func_80052068( u8 **cursor, s32 set );
s32  func_800520C8( u8 **cursor, s32 set );
s32  func_80052128( u8 **cursor, s32 set );

#endif /* MAIN_33EE8_H */
