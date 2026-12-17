// 1EEF4.h -- what 1EEF4.c defines

#ifndef MAIN_1EEF4_H
#define MAIN_1EEF4_H

#include "common.h"
#include "main/281D4.h"

// .data
extern u8               D_800C7724[8];      // a direction per func_8003C320 sector

// .sdata
extern u8               D_800D25EC;         // also 281D4, 33EE8
extern u8               D_800D25F0[4][2];   // shuffled by func_80031338
extern s16              D_800D25F8;
extern s16              D_800D25FA;         // also 48D0C, 53710
extern s16              D_800D25FC;

// .sbss commons this unit reaches through $gp (defined here)
extern s32              D_800D2D08;         // also 33EE8
extern s16              D_800D2D0C;
extern s16              D_800D2D16;         // also 281D4
extern s16              D_800D2D4E;         // also 33EE8; the leader's speed unk_24 (0x200,
                                            // 0x400: func_80030A14), compared signed
                                            // (func_800374A0)
extern s32              D_800D2FA0;         // frame counter of func_80031E64
extern s32              D_800D2F3C;         // the player's unk_F0, kept while func_80035238
                                            // flashes
extern s16              D_800D2D4C;         // cleared by func_80030A14
extern s32              D_800D3038;         // the party leader (func_80030568); passed to
                                            // func_80045F84 by 12B34's func_80024024

// read only by this unit's C so far (owners open: .sbss, .bss)
extern s32              D_800D2F58;
extern s16              D_800D2F18;         // also 281D4, 2D704, 33EE8
extern s32              D_800D2FD8;
extern u16              D_800D304E;
extern s32              D_8012CCD8[24];
extern s16              D_800D2DFC;         // read with D_800D2E0A as a place (func_80036AFC)
extern s32              D_80117A34;         // ground attribute 0x40000 under the leader this
// D_80117A38: 1EEF4.c was compiled against another declaration, a larger object (decision R in
// AGENTS.md): it defines D_80117A38_AS_ARRAY and declares it itself
#ifndef D_80117A38_AS_ARRAY
extern s32              D_80117A38;         // frame and the one before (func_800329B8)
#endif
extern unkActorAnim_t   D_800E05C0;         // set up like D_800E1110 (func_80030A14)
extern s32              D_80104CC0[24];     // also 13CAC
extern s32              D_80106460[24];     // also 13CAC
extern s32              D_8010E150;         // set to -1 by func_80030568 (also 33EE8)

// read only by this unit's C so far (owner open: the game tables, rodata)
// The three 8-byte records at D_80011A94: where each character starts a new game
// (func_80030058; placeholder names, R7)
typedef struct {
    s16 unk_0;                      // to D_80133DD8.unk_434
    u16 unk_2;                      // x
    u16 unk_4;                      // z
    s16 unk_6;                      // direction
} unk80011A94_t;

extern unk80011A94_t    D_80011A94[3];

//
// 1EEF4.c
//
void func_8002FB14( s32 n );
void func_8002FC1C( s32 flags );    // flag bits 24.. pick what it sets up
void func_8002FD50( u_long **ot, s32 buf );
s32  func_8002FF34( void );
void func_8002FF70( s16 layer );
s32  func_8002FFBC( s32 dir );      // dir turned by the view, 0..23
void func_8003000C( void );
void func_80030058( void );
s32  func_8003050C( s32 id );
void func_80030568( s32 id );       // makes id the current D_800D3038
void func_80030964( s32 ch, s32 tool );     // sets D_80133DD8.unk_14[ch].unk_0
void func_800309A0( s32 n );
void func_80030A14( s32 mode );
s32  func_80030ED8( void );
void func_80030F18( void );
void func_80030F3C( s32 skip, s32 n );
s32  func_80030F84( s32 skip );
s32  func_80030FE0( void );
s32  func_80031010( unkGame_t *game, s32 v );   // v unread (func_800374A0 passes it)
s32  func_80031188( unkGame_t *game, s32 dir );   // turns the leader to D_8011FB08
s32  func_8003126C( void );        // 1 while the player is busy
void func_80031338( void );
s32  func_80031E64( unkGame_t *game, s32 v, s32 *p );
s32  func_8003214C( unkGame_t *game, s32 v, s32 *p );
s32  func_8003203C( void );
void func_8003205C( unkGame_t *game );
void func_800320D4( unkGame_t *game );
void func_8003296C( unkGame_t *game );
s32  func_800329B8( unkGame_t *game, s32 v, s32 *p );
void func_8003301C( unkGame_t *game, s32 amount, s32 time );
void func_80033134( unkGame_t *game, s32 shakeX, s32 shakeY, s32 n );
void func_80033300( unkGame_t *game );
s32  func_80033358( unkGame_t *game );
s32  func_800333DC( unkGame_t *game, s32 v, s32 *p );
void func_80033518( unkGame_t *game, s32 arg1, s32 arg2, s32 n );
void func_800335C4( unkGame_t *game );
s32  func_80033600( unkGame_t *game, s32 v, s32 *p );
void func_80033808( unkGame_t *game );
void func_800338AC( unkGame_t *game );
s32  func_800338E8( unkGame_t *game, s32 v, s32 *p );
void func_80033AF4( unkGame_t *game );
void func_80033BB0( unkGame_t *game );
s32  func_80033BEC( unkGame_t *game, s32 v, s32 *p );
void func_80033C94( unkGame_t *game );
void func_80033CD4( unkGame_t *game );
s32  func_80033D0C( unkGame_t *game, s32 v, s32 *p );
void func_80033E4C( unk801341E8Entry_t *e, s32 i );
void func_80033FA0( unkGame_t *game, s16 mode );
void func_80034048( unkGame_t *game );
s32  func_8003406C( unkGame_t *game, s32 v, s32 *p );
void func_80034074( unkGame_t *game, s16 mode, s16 x, s16 z, s16 vx, s16 vz );
s32  func_80034104( unkGame_t *game, s32 v, s32 *p );
void func_80034194( unkActorBody_t *body, unkActorAnim_t *anim, s32 flag );
void func_80034214( unkActorBody_t *body, unkActorAnim_t *anim, s32 mode, s32 flag, u8 r, u8 g,
                    u8 b );
s32  func_80034330( unkActorBody_t *body, unkActorAnim_t *anim );
void func_800343C8( unkActorBody_t *body, unkActorAnim_t *anim );
void func_80034530( unkGame_t *game, s32 mode, s32 flag, u8 r, u8 g, u8 b );
s32  func_80034584( unkGame_t *game );
s32  func_800345AC( unkGame_t *game, s32 v, s32 *p );
s32  func_800345E4( unkGame_t *game, s32 v, s32 *p );
s32  func_800346DC( unkGame_t *game, s32 v, s32 *p );
void func_80034898( unkGame_t *game );
void func_80034914( unkGame_t *game );
void func_80034DAC( unkGame_t *game );
s32  func_80034E3C( unkGame_t *game, s32 v, s32 *p );   // p unread (func_800374A0 passes it)
void func_800350A8( unkGame_t *game, s32 n );
void func_80035120( unkGame_t *game );
s32  func_80035150( unkGame_t *game, s32 v, s32 *p );   // p unread (func_800374A0 passes it)
void func_800351B0( unkGame_t *game, s32 n );
s32  func_80035238( unkGame_t *game, s32 v, s32 *p );   // p unread (func_800374A0 passes it)
void func_800356FC( unkGame_t *game, s32 v, s32 dir, s32 *dx, s32 *dz, s32 walk );
void func_800356FC( unkGame_t *game, s32 v, s32 dir, s32 *dx, s32 *dz, s32 walk );
void func_800365D8( unkGame_t *game, s32 *dx, s32 *dz );
s32  func_80036AFC( unkGame_t *game, s32 v, s32 walk );
s32  func_800374A0( s32 v );
s32  func_80038778( s32 v );
// guess: ot and buf unused: the body reads neither, and func_80038D70 passes them
void func_800387CC( u_long **ot, s32 buf );
void func_80038D70( u_long **ot, s32 buf );     // main()'s OTs (10770.h)

#endif /* MAIN_1EEF4_H */
