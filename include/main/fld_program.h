// fld_program.h -- what fld_program.c defines: running the map programs (BIN\CDSTG.BIN)

#ifndef MAIN_FLD_PROGRAM_H
#define MAIN_FLD_PROGRAM_H

#include "common.h"

//
// fld_program.c
//
void Fld_ResetMapProgram( void );
void Fld_CallMapProgram( s32 n );
void Fld_DoMapRequests( s32 flags );    // flag bits 24.. pick what it sets up
void Fld_RunMapProgram( u_long **ot, s32 buf );

#endif /* MAIN_FLD_PROGRAM_H */
