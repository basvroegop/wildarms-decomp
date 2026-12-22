// 1EE88.c -- Fld_ResetMapProgram alone: the reset of the map programs' records, which 1EEF4.c's
// map program group calls; probably 1EEF4.c's first function (unit name a placeholder, R7;
// boundary evidence in reports/units.md section 9)

#include "common.h"
#include "main/main.h"

unk800D2D38_t *D_800D2D38;          /* .sbss common: this unit reaches it through $gp */

/*
================
Fld_ResetMapProgram

Resets the map program's side of the lead block: clears its flags, points it at the two layer
records again and, with a map exec loaded, clears the 32 records it runs
================
*/
void Fld_ResetMapProgram( void )
{
    unk800D2D38_t   *rec;
    s32             i;

    D_80011420.unk_60 = 0;
    for ( i = 1; i >= 0; i-- ) {
        D_80011420.unk_1C[i] = &fldLayers[i];
    }
    if ( fldMap.exec != NULL ) {
        for ( rec = D_800D2D38, i = 0; i < 32; i++, rec++ ) {
            rec->unk_4 = 0;
            rec->unk_0 = NULL;
        }
    }
}
