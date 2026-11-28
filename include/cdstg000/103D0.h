// 103D0.h -- what the common unit of the map programs defines (src/cdstg000/103D0.c; placeholder
// names, R7). Every map program links the same file last; the names are cdstg000's in all of them

#ifndef CDSTG000_103D0_H
#define CDSTG000_103D0_H

#include "cdstg/cdstg.h"

s32  func_8015F3D0( void );     // the party leader's direction
s32  func_8015F3F8( void );     // the player record's unk_58
u32  func_8015F420( void );     // flag 0x4000 of the script's actor
void func_8015F45C( void );     // steps each party character's unk_1C by chance, within 0..4
void func_8015F5C4( void );     // clears each party character's flags

extern s8   D_8015F6DC[3][16];  // func_8015F45C: the step of unk_1C, by row and a random column

#endif /* CDSTG000_103D0_H */
