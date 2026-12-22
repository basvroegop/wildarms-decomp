// sys_init.h -- what sys_init.c defines: the system start-up and shut-down (also linked into
// SCUS_946.08 and OPENING.EXE)

#ifndef MAIN_SYS_INIT_H
#define MAIN_SYS_INIT_H

#include "common.h"

extern void             (*biosReset)( void );  // .data: the BIOS reset vector

//
// sys_init.c
//
void Sys_Init( s32 padOnly, s32 noCard );
void Sys_Quit( s32 padOnly, s32 noCard );
void Sys_ClearVram( void );
void Sys_Reset( void );

#endif /* MAIN_SYS_INIT_H */
