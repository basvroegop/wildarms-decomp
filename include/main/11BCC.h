// 11BCC.h -- what 11BCC.c defines: the system start-up and shut-down (also linked into
// SCUS_946.08 and OPENING.EXE)

#ifndef MAIN_11BCC_H
#define MAIN_11BCC_H

#include "common.h"

extern void             (*D_800C7650)( void ); // .data: the BIOS reset vector

//
// 11BCC.c
//
void func_800227EC( s32 arg0, s32 arg1 );
void func_80022878( s32 arg0, s32 arg1 );
void func_800228D4( void );
void func_80022920( void );

#endif /* MAIN_11BCC_H */
