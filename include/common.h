#ifndef COMMON_H
#define COMMON_H

#include "include_asm.h"

/* PsyQ SDK headers (Run-time Library 4.4 in include/psyq/, installed by tools/psyq-headers; AGENTS.md section 2) */
#include <sys/types.h>
#include <libetc.h>
#include <libgte.h>
#include <libgpu.h>

typedef signed char    s8;
typedef unsigned char  u8;
typedef signed short   s16;
typedef unsigned short u16;
typedef signed int     s32;
typedef unsigned int   u32;

#ifndef NULL
#define NULL ((void *)0)
#endif

#endif /* COMMON_H */
