// fld_party.h -- what fld_party.c defines: the party, its leader, a new game, the map

#ifndef MAIN_FLD_PARTY_H
#define MAIN_FLD_PARTY_H

#include "common.h"

// .sbss common this unit and fld_player reach through $gp (defined in both)
extern s32              leaderId;           // the party leader (Fld_SetLeader); passed to
                                            // Game_GetCharLook by fld_load's Sys_LoadChBin

// .sbss common this unit reaches through $gp (defined here)
extern s16              forcedEnemySkill;   // a skill every monster uses while it is set (< 0 for
                                            // none; btl_ai), loaded with a new game
                                            // (Game_InitNewGame; invented name, R7)

// read by this unit's C and fld_script's (owner open: .bss)
extern s32              returnArea;         // script variable 102: the area (Fld_SelectArea) of the
                                            // leader's kept place, gameState.partyX.., -1 for
                                            // none (fld_script; invented name, R7)

// owner open (the game tables, rodata)
// The three 8-byte records at charStarts, by character id: where each character starts a new
// game (Game_InitNewGame); sys_main starts the game on the map of the character picked (invented
// names, R7)
typedef struct {
    s16 map;                        // to gameState.charMaps
    u16 x;
    u16 z;
    s16 dir;                        // direction
} charStart_t;

extern charStart_t      charStarts[3];

//
// fld_party.c
//
s32  Fld_IsDebugWalk( void );
void Fld_SetLeaderLayer( s16 layer );
s32  Fld_ViewDir( s32 dir );        // dir turned by the view, 0..23
void Sys_ResetSaver( void );
void Game_InitNewGame( void );
s32  Game_FindInParty( s32 id );    // 1 + id's party slot, 0 if not in the party
void Fld_SetLeader( s32 id );       // makes id the current leaderId
void Game_SetTool( s32 ch, s32 tool );      // sets gameState.chars[ch].tool
void Fld_SetMap( s32 n );

#endif /* MAIN_FLD_PARTY_H */
