// 1EEF4.h -- what 1EEF4.c defines

#ifndef MAIN_1EEF4_H
#define MAIN_1EEF4_H

#include "common.h"
#include "main/281D4.h"

extern s16              D_800D25FA;         // .sdata
extern s16              D_800D25FC;         // .sdata

//
// 1EEF4.c
//
void func_8002FB14( s32 n );
s32  func_8002FFBC( s32 dir );      // dir turned by the view, 0..23
void func_80030058( void );
s32  func_8003050C( s32 arg0 );
void func_80030964( s32 ch, s32 tool );     // sets D_80133DD8.unk_14[ch].unk_0
void func_800309A0( s32 n );
void func_80034214( unkActorBody_t *body, unkActorAnim_t *anim, s32 mode, s32 flag, u8 r, u8 g,
                    u8 b );
s32  func_80034330( unkActorBody_t *body, unkActorAnim_t *anim );

#endif /* MAIN_1EEF4_H */
