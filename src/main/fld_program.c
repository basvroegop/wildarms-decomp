// fld_program.c -- Fld_ResetMapProgram alone: the reset of the map programs' records, which
// fld_player.c's map program group calls; probably fld_player.c's first function (boundary evidence
// in reports/units.md section 9)
// Starts at file offset 0x1EE88 of WILDARMS.EXE, formerly 1EE88.c; the file name is invented (R7).

#include "common.h"
#include "main/main.h"

progRec_t *progRecs;          /* .sbss common: this unit reaches it through $gp */

/*
================
Fld_ResetMapProgram

Resets the map program's side of mapIface: clears its flags, points it at the two layer
records again and, with a map exec loaded, clears the 32 records it runs
================
*/
void Fld_ResetMapProgram( void )
{
    progRec_t   *rec;
    s32             i;

    mapIface.requests = 0;
    for ( i = 1; i >= 0; i-- ) {
        mapIface.layers[i] = &fldLayers[i];
    }
    if ( fldMap.exec != NULL ) {
        for ( rec = progRecs, i = 0; i < 32; i++, rec++ ) {
            rec->id = 0;
            rec->anim = NULL;
        }
    }
}
