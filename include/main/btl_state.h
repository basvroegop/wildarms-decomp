// btl_state.h -- what btl_state.c defines: the battle state handlers (btlStateHandlers,
// BTL_STATE_*)

#ifndef MAIN_BTL_STATE_H
#define MAIN_BTL_STATE_H

#include "common.h"
#include "main/btl_party.h"

extern u8   autoBattleFlags;        // .sbss common: 0x1 every unit is on Auto Battle, 0x6 the
                                    // round started that way (Btl_StateInput; any button ends it)

extern s32      encounterRead;      // .sbss: Btl_LoadFile's result for the encounter's first
                                    // part (Btl_StatePartyEnter)
extern s32      loadSlot;           // .sbss: the unit to load next (Btl_StateLoadParty,
                                    // Btl_StateLoadMonsters)
extern u_long   *D_800D2A6C;        // .sbss (asm still): 0x80176000 from Btl_StateLoadParty
extern u8       enterMarks[3];      // .sbss: per party id, the sound at frame 18 is due
                                    // (Btl_StatePartyEnter); guess: 3, the asm label has 4 bytes
extern s32      expShare;           // .sbss (asm still): each party member's experience
extern s32      levelsGained;       // .sbss (asm still): levels gained (Game_AddExp)

extern btlModelTex_t partyTexInit;  // .data (asm still): the first record's texture positions
extern btlModelTex_t partyTexNext;  // .bss (asm still): the next record's (Btl_StateLoadParty)

// read only by this unit's C so far (owners open)
extern s32  btlMusic;              // the battle's music (Fld_SetEncounter; Snd_PlayMusic)
// wonMap: sys_res was compiled against a larger scriptBlock that holds it at +0x190 (decision R
// in AGENTS.md, game_state.h's scriptBlockExt_t): sys_res.c defines WON_MAP_AS_MEMBER
#ifndef WON_MAP_AS_MEMBER
extern s32  wonMap;                 // script variable 100: the map the leader goes to when the
                                    // battle is won, 0 for none (invented name, R7)
#endif

//
// btl_state.c
//
s32  Btl_StateStart( btlCtx_t *ctx ); // handler 0 of btl_anim's btlStateHandlers

#endif /* MAIN_BTL_STATE_H */
