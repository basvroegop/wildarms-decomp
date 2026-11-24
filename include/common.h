#ifndef COMMON_H
#define COMMON_H

#include "include_asm.h"

/* PsyQ <sys/types.h> spellings (AGENTS.md section 2: PsyQ names verbatim). */
typedef unsigned char  u_char;
typedef unsigned short u_short;
typedef unsigned int   u_int;
typedef unsigned long  u_long;

typedef signed char    s8;
typedef unsigned char  u8;
typedef signed short   s16;
typedef unsigned short u16;
typedef signed int     s32;
typedef unsigned int   u32;

#define NULL ((void *)0)

#endif /* COMMON_H */
