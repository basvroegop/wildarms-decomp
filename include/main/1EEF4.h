// 1EEF4.h -- what 1EEF4.c defines

#ifndef MAIN_1EEF4_H
#define MAIN_1EEF4_H

#include "common.h"
#include "main/281D4.h"

// .sdata
extern u8               D_800D25EC;         // also 281D4, 33EE8
extern u8               D_800D25F0[4][2];   // shuffled by func_80031338
extern s16              D_800D25F8;
extern s16              D_800D25FA;         // also 48D0C, 53710
extern s16              D_800D25FC;

// .sbss commons this unit reaches through $gp (defined here)
extern s16              D_800D2D0C;

// read only by this unit's C so far (owners open: .sbss, .bss)
extern s32              D_800D2F58;
extern s32              D_800D2FD8;
extern u16              D_800D304E;
extern s32              D_8012CCD8[24];

//
// 1EEF4.c
//
void func_8002FB14( s32 n );
s32  func_8002FFBC( s32 dir );      // dir turned by the view, 0..23
void func_80030058( void );
s32  func_8002FF34( void );
void func_8003000C( void );
s32  func_8003050C( s32 id );
void func_80030964( s32 ch, s32 tool );     // sets D_80133DD8.unk_14[ch].unk_0
void func_800309A0( s32 n );
void func_80030F18( void );
void func_80031338( void );
s32  func_8003203C( void );
void func_8003205C( unkGame_t *game );
void func_800320D4( unkGame_t *game );
void func_8003296C( void );
void func_80033300( unkGame_t *game );
void func_800335C4( unkGame_t *game );
void func_80033BB0( unkGame_t *game );
void func_80033CD4( unkGame_t *game );
void func_80034048( unkGame_t *game );
s32  func_8003406C( unkGame_t *game, s32 v, s32 *p );
void func_80030F3C( s32 skip, s32 n );
s32  func_80030F84( s32 skip );
s32  func_80030FE0( void );
void func_80034194( unkActorBody_t *body, unkActorAnim_t *anim, s32 flag );
void func_80034214( unkActorBody_t *body, unkActorAnim_t *anim, s32 mode, s32 flag, u8 r, u8 g,
                    u8 b );
s32  func_80034330( unkActorBody_t *body, unkActorAnim_t *anim );
void func_80034898( unkGame_t *game );
void func_800343C8( unkActorBody_t *body, unkActorAnim_t *anim );
void func_800365D8( unkGame_t *game, s32 *dx, s32 *dz );
s32  func_800374A0( s32 v );
s32  func_80038778( s32 v );

#endif /* MAIN_1EEF4_H */
