// 97C70.h -- what 97C70.c defines: the sell and ARM upgrade menus

#ifndef MAIN_97C70_H
#define MAIN_97C70_H

#include "common.h"
#include "main/menu_window.h"
#include "main/game_state.h"

typedef struct {
    s16 unk_0[8];
    s16 unk_10[8];
} UnkStruct_800DD56C;

/* 97C70 .sdata and .data */
extern RECT D_800D2954;
extern RECT D_800D295C;
extern RECT D_800D2964;
extern RECT D_800D296C;
extern RECT D_800D2974;
extern RECT D_800D297C;
extern RECT D_800D29AC;
extern s16  D_800CAD08[6];

/* 97C70 .sbss */
extern s16  D_800D2B58;
extern s16  D_800D2B5C;
extern s16  D_800D2B60;
extern s16  D_800D2B64;
extern s16  D_800D2B68;
extern s16  D_800D2B6C;
extern s16  D_800D2B70;
extern s16  D_800D2B74;
extern s16  D_800D2B76;
extern s16  D_800D2B78;
extern s32  D_800D2B7C;

extern s16  D_800D2B50[3];

/* 97C70 .bss */
extern menuWindow_t D_800DD4C8;
extern menuPanel_t D_800DD4F4;
extern menuPanel_t D_800DD50C;
extern menuPanel_t D_800DD524;
extern menuPanel_t D_800DD53C;
extern menuPanel_t D_800DD554;

extern UnkStruct_800DD56C D_800DD56C[3];

// read only by this unit's C so far (owners open)
extern s32  scriptResult;

//
// 97C70.c
//
void func_800A8890( void );
void func_800A8950( UnkStruct_800A8950 *rec, s32 slot, s32 idx, s32 part );
void Menu_DrawShopBuy( u_long *ot, s32 buf );
void func_800A9D50( s16 i );
void func_800A9D98( void );
void func_800A9E4C( void );
void func_800A9ED4( void );
void func_800A9F74( void );
void Menu_ShopBuyInput( s32 pad );
void Menu_DrawShopSell( u_long *ot, s32 arg1 );
void func_800AB368( void );
void Menu_ShopSellInput( s32 pad );
// RULE-EXCEPTION: R25, Game_GetArmAttack and Game_GetArmHit (s16 here) have no declaration: 858BC's
// Btl_ListAutoArms and 8CCB8's Btl_RollArmShot use their results without sign-extending them, as
// undeclared (int) calls
// 4A38C calls it without this prototype: its Menu_SkillWinDraw stores the result unextended
#ifndef FUNC_800AB9D0_UNPROTOTYPED
s16  Game_GetArmBullets( s32 i );
#endif
void func_800AB288( void );
s32  Game_UpdateArmBullets( s32 i );
void Menu_DrawArmUpgrade( u_long *ot, s32 arg1 );
void func_800AC0B8( void );
void func_800AC268( void );
void Menu_ArmUpgradeInput( s32 pad );
s32  Game_KnowsSpell( s32 id );
void func_800AC9D4( u_long *ot, s32 arg1 );
void func_800AD114( u_long *ot, s32 arg1 );
void func_800AD4A4( u_long *ot, s32 arg1 );
void func_800AD6F8( u8 n );
void func_800AD900( void );
void func_800AD978( void );
void func_800ADA68( s32 pad );
void func_800ADF9C( s32 pad );
void func_800AE180( s32 pad );
void func_800AE594( u_long *ot, s32 arg1 );
void func_800AE788( void );
void func_800AE92C( void );
void func_800AE974( s32 pad );
void func_800AEC44( void );

#endif /* MAIN_97C70_H */
