// 10770.h -- what 10770.c defines: the system globals and the text drawing parameters

#ifndef MAIN_10770_H
#define MAIN_10770_H

#include "common.h"

extern char             **D_800C7608[];     // .data: per character id, texts per entry
extern s16              D_800D2554;         // .sdata: text spacing
extern s32              D_800D2558;         // .sdata: text colour
extern s32              D_800D255C;         // .sdata
extern s32              D_800D2C50;         // system flags
extern u8               D_800D2C7A;         // bit per option

#endif /* MAIN_10770_H */
