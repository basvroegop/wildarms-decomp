// 30AC.h -- what cdef08's 30AC.c defines: its last effect handlers (BIN\CDEF.BIN entry 8). Names
// invented (R7); the unit name is a placeholder

#ifndef CDEF08_30AC_H
#define CDEF08_30AC_H

#define BTL_OVERLAY             // this overlay declares its own functions (btl_local.h)

#include "common.h"
#include "main/main.h"

// .data (still assembly: asm/cdef08/data/3974.data.s)
extern CVECTOR     lightBackColor;          // the back colour the handlers set

#endif /* CDEF08_30AC_H */
