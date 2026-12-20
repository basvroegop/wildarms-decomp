// 11BCC.h -- what 11BCC.c defines: the system start-up and shut-down (also linked into
// SCUS_946.08 and OPENING.EXE)

#ifndef MAIN_11BCC_H
#define MAIN_11BCC_H

#include "common.h"

extern void             (*biosReset)( void );  // .data: the BIOS reset vector

//
// 11BCC.c
//
void Sys_Init( s32 padOnly, s32 noCard );
void Sys_Quit( s32 padOnly, s32 noCard );
void Sys_ClearVram( void );
void Sys_Reset( void );

#endif /* MAIN_11BCC_H */
