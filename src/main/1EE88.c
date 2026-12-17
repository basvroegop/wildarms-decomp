// 1EE88.c -- purpose open (placeholder unit name, R7; boundary evidence in reports/units.md)

#include "common.h"
#include "main/main.h"

unk800D2D38_t *D_800D2D38;          /* .sbss common: this unit reaches it through $gp */

/*
================
func_8002FAA8

Resets the map program's side of the lead block: clears its flags, points it at the two layer
records again and, with a map exec loaded, clears the 32 records it runs
================
*/
void func_8002FAA8( void )
{
    unk800D2D38_t   *rec;
    s32             i;

    D_80011420.unk_60 = 0;
    for ( i = 1; i >= 0; i-- ) {
        D_80011420.unk_1C[i] = &D_80120280[i];
    }
    if ( D_8012D108.unk_4C != NULL ) {
        for ( rec = D_800D2D38, i = 0; i < 32; i++, rec++ ) {
            rec->unk_4 = 0;
            rec->unk_0 = NULL;
        }
    }
}
