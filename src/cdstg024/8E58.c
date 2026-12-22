// 8E58.c -- the program of map 24, Forest Mound; BIN\CDSTG.BIN entry 24; placeholder unit name
// (R7). Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg024/8E58.h"

/*
================
Map_StartTintSway

The map's red and green sway between two tints. Start handler: takes the first free record for
handler n, without an animation, with the fade's bases 0x90 (unk_1A) and 0x70 (unk_1C), the swing
unk_14 at 0 going up (unk_16 -1, unk_18 3), and starts the map's tint (mapTint) from the bases
(the third component 0)
================
*/
void Map_StartTintSway( s32 n )
{
    progRec_t   *rec;
    s32             i;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->unk_1A = 0x90;
            rec->unk_1C = 0x70;
            rec->unk_14 = 0;
            rec->unk_16 = -1;
            rec->unk_18 = 3;
            mainIface->tint->on = 1;
            mainIface->tint->frames = 0x7FFF;
            mainIface->tint->r = mainIface->tint->rTo = rec->unk_1A;
            mainIface->tint->g = mainIface->tint->gTo = rec->unk_1C;
            mainIface->tint->b = mainIface->tint->bTo = 0;
            rec->anim = NULL;
            return;
        }
    }
}

/*
================
Map_StepTintSway

Step handler of Map_StartTintSway's record: unless the debug view, a battle, a screen or the menu is
on, the swing unk_14 moves by unk_18 within 0..96; at either end it turns (unk_16 negated) with a
new speed of 1..4. The first two components of the map's tint (mapTint) are the bases plus the
swing; layer record 0 gets flags 0x3
================
*/
void Map_StepTintSway( progRec_t *rec )
{
    s32 turn;

    turn = 0;
    if ( mainIface->runFlags & ( RUNF_DEBUG_VIEW | RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) ) {
        return;
    }
    rec->unk_14 += rec->unk_18;
    if ( rec->unk_14 > 96 ) {
        turn = 1;
        rec->unk_14 = 96;
    }
    if ( rec->unk_14 < 0 ) {
        turn = 1;
        rec->unk_14 = 0;
    }
    if ( turn ) {
        rec->unk_16 = -rec->unk_16;
        rec->unk_18 = ( ( mainIface->rand() & 3 ) + 1 ) * rec->unk_16;
    }
    mainIface->tint->frames = 0x7FFF;
    mainIface->tint->r = mainIface->tint->rTo = rec->unk_1A + rec->unk_14;
    mainIface->tint->g = mainIface->tint->gTo = rec->unk_1C + rec->unk_14;
    mainIface->layers[0]->flags |= 3;
}

// the program's effects, by number (cdstg.h)
mapHandler_t mapHandlers[1] = {
    { Map_StartTintSway, Map_StepTintSway },
};

/*
================
main

The program's entry, run by WILDARMS.EXE's Exec with argc n: n > 0 starts effect n; n = 0 steps the
effect of the record WILDARMS.EXE runs the program for
================
*/
int main( int argc, char **argv )
{
    progRec_t *rec;

    if ( argc != 0 ) {
        mapHandlers[argc - 1].start( argc );
    } else {
        rec = mainIface->rec;
        if ( rec->id != 0 ) {
            mapHandlers[ABS( rec->id ) - 1].step( rec, argv, mainIface->buf );
        }
    }
}

INCLUDE_RODATA("asm/cdstg024/nonmatchings/8E58", D_8014F040);

INCLUDE_RODATA("asm/cdstg024/nonmatchings/8E58", D_8014F088);

INCLUDE_RODATA("asm/cdstg024/nonmatchings/8E58", D_8014F08C);

INCLUDE_RODATA("asm/cdstg024/nonmatchings/8E58", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg024/nonmatchings/8E58", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg024/nonmatchings/8E58", D_8014F10C);

INCLUDE_RODATA("asm/cdstg024/nonmatchings/8E58", D_8014F110);

INCLUDE_RODATA("asm/cdstg024/nonmatchings/8E58", D_8014F114);

INCLUDE_RODATA("asm/cdstg024/nonmatchings/8E58", D_8014F2A8);

INCLUDE_RODATA("asm/cdstg024/nonmatchings/8E58", D_8014F2AC);

INCLUDE_RODATA("asm/cdstg024/nonmatchings/8E58", D_8014F3D8);

INCLUDE_RODATA("asm/cdstg024/nonmatchings/8E58", D_8014F3DC);

INCLUDE_RODATA("asm/cdstg024/nonmatchings/8E58", D_8014F5D4);

INCLUDE_RODATA("asm/cdstg024/nonmatchings/8E58", D_8014F5D8);

INCLUDE_RODATA("asm/cdstg024/nonmatchings/8E58", D_80151D84);

INCLUDE_RODATA("asm/cdstg024/nonmatchings/8E58", D_80151D88);

INCLUDE_RODATA("asm/cdstg024/nonmatchings/8E58", D_80151D8C);

INCLUDE_RODATA("asm/cdstg024/nonmatchings/8E58", D_80151D90);

INCLUDE_RODATA("asm/cdstg024/nonmatchings/8E58", D_80151DEC);

INCLUDE_RODATA("asm/cdstg024/nonmatchings/8E58", D_80151DF0);

INCLUDE_RODATA("asm/cdstg024/nonmatchings/8E58", D_80151DF4);

INCLUDE_RODATA("asm/cdstg024/nonmatchings/8E58", D_80151E0C);

INCLUDE_RODATA("asm/cdstg024/nonmatchings/8E58", D_80151E10);
