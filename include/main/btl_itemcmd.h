// btl_itemcmd.h -- what btl_itemcmd.c defines: the battle's item and Guardian commands

#ifndef MAIN_BTL_ITEMCMD_H
#define MAIN_BTL_ITEMCMD_H

#include "common.h"
#include "main/btl_local.h"
#include "main/game_tables.h"

/* ===== The items' and the Guardians' commands ===== */

// Invented names (R7) in this header, unless marked. The commands of the items, by itemNames id
// (btlCmd_t action): all = 1 runs it on the whole party (Cecilia's Force "Mystic"). Those of the
// Guardians, by rune (action modulo RUNE_COUNT): the entry functions of the overlays cdgd00..20,
// Btl_RunGurdijeffCmd .. Btl_RunZephyrCmd (reports/overlays.md, section 5), all at 0x8017C01C or
// 0x8017C020. Both still asm data
extern s32 (*itemCmds[])( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj, s32 all );
extern s32 (*guardianCmds[RUNE_COUNT])( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );

s32  Btl_RunItemCmd( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );
s32  Btl_RunGuardianCmd( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj );

/* ===== The items' commands ===== */

// itemCmds' handlers, named for the items at their entries; all = 1: on the whole party
s32  Btl_ItemCmdHealBerry( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj, s32 all );
s32  Btl_ItemCmdPotionBerry( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj, s32 all );
s32  Btl_ItemCmdMegaBerry( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj, s32 all );
s32  Btl_ItemCmdMagicCarrot( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj, s32 all );
s32  Btl_ItemCmdReviveFruit( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj, s32 all );
s32  Btl_ItemCmdFullRevive( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj, s32 all );
s32  Btl_ItemCmdCure( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj, s32 all );
s32  Btl_ItemCmdNectar( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj, s32 all );
s32  Btl_ItemCmdSheriffWhop( btlCtx_t *ctx, btlUnit_t *unit, btlObj_t *obj, s32 all );

#endif /* MAIN_BTL_ITEMCMD_H */
