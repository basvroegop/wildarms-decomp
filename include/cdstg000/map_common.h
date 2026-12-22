// map_common.h -- what the common unit of the map programs defines (src/cdstg000/map_common.c;
// invented names, R7). Every map program links the same file last. The scripts of the maps call the
// functions by address (opcode 24, CallCode), at each program's own address
// (config/symbols.cdstg<nnn>.txt); a result goes to scriptResult

#ifndef CDSTG000_MAP_COMMON_H
#define CDSTG000_MAP_COMMON_H

#include "cdstg/cdstg.h"

s32  Map_GetLeaderDir( void );  // the party leader's direction
s32  Map_GetDashState( void );  // the dash's state, fldDash_t.state
u32  Map_IsActorChest( void );  // ACTF_CHEST of the script's actor
void Map_RestParty( void );     // an inn: HP and MP full, the luck moves by chance
void Map_CureParty( void );     // clears the party's states

extern s8   restLuckSteps[3][16];  // Map_RestParty: the step of the luck, by row, random column

#endif /* CDSTG000_MAP_COMMON_H */
