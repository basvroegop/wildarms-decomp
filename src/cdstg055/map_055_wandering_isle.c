// map_055_wandering_isle.c -- the program of map 55, Wandering Isle; BIN\CDSTG.BIN entry 55.
// Boundaries and evidence: reports/overlays.md.
// Text at offset 0x76AC of the program, formerly 76AC.c; the file name is invented (R7).

#include "common.h"
#include <abs.h>
#include "cdstg055/map_055_wandering_isle.h"

/*
================
Map_GetJumpState

For a script: the player's jump (fldPlayer_t.jump), 0 while there is none
================
*/
s32 Map_GetJumpState( void )
{
    return mainIface->gameState->player->jump;
}

/*
================
Map_StartAmbientSound

Start handler: unless a record already runs handler 1, takes the first free record for handler n,
with workC cleared and no animation
================
*/
void Map_StartAmbientSound( s32 n )
{
    progRec_t   *rec;
    s32             i;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 1 ) {
            return;
        }
    }
    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->workC = 0;
            rec->anim = NULL;
            return;
        }
    }
}

/*
================
Map_StepAmbientSound

Plays the looping sound 0 of the map now and then: one chance in 256 a frame starts it, for 128 to
255 frames (the length workE against the count workD, workC while it plays), then it is stopped
(0x20000). It also stops while the debug view, a battle, a screen or the menu is on, and when the
effect is turned off (id < 0)
================
*/
void Map_StepAmbientSound( progRec_t *rec )
{
    if ( mainIface->runFlags & ( RUNF_DEBUG_VIEW | RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) ) {
        if ( rec->workC != 0 ) {
            mainIface->requests = MAPREQ_SOUND | SND_MAP | SND_STOP;
            rec->workC = 0;
        }
        return;
    }
    if ( rec->id < 0 ) {
        rec->id = 0;
        if ( rec->workC != 0 ) {
            mainIface->requests = MAPREQ_SOUND | SND_MAP | SND_STOP;
            rec->workC = 0;
        }
        return;
    }
    if ( rec->workC != 0 ) {
        if ( ++rec->workD > rec->workE + 128 ) {
            mainIface->requests = MAPREQ_SOUND | SND_MAP | SND_STOP;
            rec->workC = 0;
        }
        return;
    }
    if ( ( mainIface->rand() & 0xFF ) == 0 ) {
        mainIface->requests = MAPREQ_SOUND | SND_MAP;
        rec->workC = 1;
        rec->workD = 0;
        rec->workE = mainIface->rand() & 0x7F;
    }
}

// the program's effects, by number (cdstg.h)
mapHandler_t mapHandlers[1] = {
    { Map_StartAmbientSound, Map_StepAmbientSound },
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
            mapHandlers[ABS( rec->id ) - 1].step( rec );
        }
    }
}

INCLUDE_RODATA("asm/cdstg055/nonmatchings/map_055_wandering_isle", D_8014F040);

INCLUDE_RODATA("asm/cdstg055/nonmatchings/map_055_wandering_isle", D_8014F088);

INCLUDE_RODATA("asm/cdstg055/nonmatchings/map_055_wandering_isle", D_8014F08C);

INCLUDE_RODATA("asm/cdstg055/nonmatchings/map_055_wandering_isle", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg055/nonmatchings/map_055_wandering_isle", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg055/nonmatchings/map_055_wandering_isle", D_8014F128);

INCLUDE_RODATA("asm/cdstg055/nonmatchings/map_055_wandering_isle", D_8014F12C);

INCLUDE_RODATA("asm/cdstg055/nonmatchings/map_055_wandering_isle", D_8014F130);

INCLUDE_RODATA("asm/cdstg055/nonmatchings/map_055_wandering_isle", D_8014F134);

INCLUDE_RODATA("asm/cdstg055/nonmatchings/map_055_wandering_isle", D_8014F138);

INCLUDE_RODATA("asm/cdstg055/nonmatchings/map_055_wandering_isle", D_8014F264);

INCLUDE_RODATA("asm/cdstg055/nonmatchings/map_055_wandering_isle", D_8014F268);

INCLUDE_RODATA("asm/cdstg055/nonmatchings/map_055_wandering_isle", D_8014F504);

INCLUDE_RODATA("asm/cdstg055/nonmatchings/map_055_wandering_isle", D_8014F508);

INCLUDE_RODATA("asm/cdstg055/nonmatchings/map_055_wandering_isle", D_80150450);

INCLUDE_RODATA("asm/cdstg055/nonmatchings/map_055_wandering_isle", D_80150454);

INCLUDE_RODATA("asm/cdstg055/nonmatchings/map_055_wandering_isle", D_80150458);

INCLUDE_RODATA("asm/cdstg055/nonmatchings/map_055_wandering_isle", D_8015045C);

INCLUDE_RODATA("asm/cdstg055/nonmatchings/map_055_wandering_isle", D_80150470);

INCLUDE_RODATA("asm/cdstg055/nonmatchings/map_055_wandering_isle", D_80150474);

INCLUDE_RODATA("asm/cdstg055/nonmatchings/map_055_wandering_isle", D_80150488);

INCLUDE_RODATA("asm/cdstg055/nonmatchings/map_055_wandering_isle", D_8015049C);

INCLUDE_RODATA("asm/cdstg055/nonmatchings/map_055_wandering_isle", D_801504A8);

INCLUDE_RODATA("asm/cdstg055/nonmatchings/map_055_wandering_isle", D_801504B4);

INCLUDE_RODATA("asm/cdstg055/nonmatchings/map_055_wandering_isle", D_801504C0);

INCLUDE_RODATA("asm/cdstg055/nonmatchings/map_055_wandering_isle", D_801504C4);

INCLUDE_RODATA("asm/cdstg055/nonmatchings/map_055_wandering_isle", D_801504DC);

INCLUDE_RODATA("asm/cdstg055/nonmatchings/map_055_wandering_isle", D_801504E0);
