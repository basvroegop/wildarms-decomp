// fld_program.c -- the map programs (BIN\CDSTG.BIN) main runs: resetting and calling a program,
// doing what it asks for, running its records each frame
// Starts at file offset 0x1EE88 of WILDARMS.EXE, formerly 1EE88.c; the group after
// Fld_ResetMapProgram came from fld_player.c (1EEF4.c) in lane 135. Its start is proven, the cut
// behind it is a group boundary: see reports/units.md, section 11. The file name is invented (R7).

#include "common.h"
#include <abs.h>
#include <libapi.h>
#include "main/main.h"

progRec_t *progRecs;                /* .sbss commons: this unit reaches them through $gp */
s16 currentRect;

/* ===== The map programs ===== */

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

/*
================
Fld_CallMapProgram

Runs the map's exec (fldMap.exec) with n: 0 resets (Fld_ResetMapProgram), n < 0 turns the
records with id -n off, n > 0 runs it and sets up again the animations it flagged
================
*/
void Fld_CallMapProgram( s32 n )
{
    progRec_t   *rec;
    s32             i;

    if ( fldMap.exec != NULL ) {
        if ( n == 0 ) {
            Fld_ResetMapProgram();
        } else if ( n < 0 ) {
            for ( i = 0, rec = progRecs; i < 32; i++, rec++ ) {
                if ( rec->id == ABS( n ) ) {
                    rec->id = -rec->id;
                }
            }
        } else {
            Exec( fldMap.exec, n, NULL );
            for ( rec = progRecs, i = 0; i < 32; i++, rec++ ) {
                if ( rec->anim != NULL && ( rec->anim->flags & 0x1000 ) ) {
                    rec->anim->flags &= ~0x1000;
                    Fld_InitAnim( rec->anim, rec->anim->resId, rec->anim->entry,
                                   rec->anim->flags & 1, rec->anim->flags, 0 );
                }
            }
        }
    }
}

/*
================
Fld_DoMapRequests

Does what a map program asked for in mapIface.requests (flags, MAPREQ_*), then clears it: each of
the top 8 bits picks a setting, and the low 24 bits are its value (a sound id, or the system flags
to toggle)
================
*/
void Fld_DoMapRequests( s32 flags )
{
    if ( flags & MAPREQ_SOUND ) {
        Snd_Play( flags & MAPREQ_VALUE );
    }
    if ( flags & MAPREQ_KNOCK_BACK ) {
        Fld_KnockBack( &gameState, 0, 0, -1 );
    }
    if ( flags & MAPREQ_TOGGLE_RUNF ) {
        runFlags ^= flags & MAPREQ_VALUE;
    }
    if ( flags & MAPREQ_NO_ENCOUNTERS ) {
        encountersOn = 0;
    }
    if ( flags & MAPREQ_STEP_SOUND ) {
        stepSound = flags & MAPREQ_VALUE;
        stepCount = 0;
    }
    if ( flags & MAPREQ_FOOTPRINT_SOUND ) {
        footprintStepSound = flags & MAPREQ_VALUE;
    }
    if ( flags & MAPREQ_PUSH_SOUND ) {
        pushFloorSound = flags & MAPREQ_VALUE;
        pushFloorPlaying = 0;
    }
    if ( flags & MAPREQ_HURT_SOUND ) {
        hurtSound = flags & MAPREQ_VALUE;
    }
    mapIface.requests = 0;
}

/*
================
Fld_RunMapProgram

Runs the map's exec (fldMap.exec) with argc 0 and main()'s OTs as argv, on the
scratchpad stack, for each progRecs record in use, after filling in mapIface (the system
flags, buf, the actors, the rectangle the view is in, the pad's actions); then the setup the
program asked for (Fld_DoMapRequests) and the record's animation. Not while runFlags has
RUNF_FIELD_HELD or RUNF_BATTLE
================
*/
void Fld_RunMapProgram( u_long **ot, s32 buf )
{
    progRec_t   *rec;
    s32             i;

    if ( !( runFlags & ( RUNF_BATTLE | RUNF_FIELD_HELD ) ) ) {
        savedSp = SetSp( 0x1F8003C0 );
        mapIface.runFlags = runFlags;
        mapIface.buf = buf;
        mapIface.actorCount = actorCount;
        mapIface.currentRect = currentRect;
        mapIface.padActions = Sys_GetPadActionsCopy();
        Gfx_SetView( gameState.player->layer->view );
        if ( fldMap.exec != NULL ) {
            for ( rec = progRecs, i = 0; i < 32; i++, rec++ ) {
                if ( rec->id == 0 ) {
                    continue;
                }
                mapIface.rec = rec;
                Exec( fldMap.exec, 0, (char **)ot );
                if ( mapIface.requests != 0 ) {
                    Fld_DoMapRequests( mapIface.requests );
                }
                if ( rec->anim == NULL ) {
                    continue;
                }
                if ( rec->anim->flags & 0x1000 ) {
                    rec->anim->flags &= ~0x1000;
                    Fld_InitAnim( rec->anim, rec->anim->resId, rec->anim->entry,
                                   rec->anim->flags & 1, rec->anim->flags, 0 );
                }
                if ( runFlags & ( RUNF_SCREEN | RUNF_MENU ) ) {
                    rec->anim->hold++;
                }
                Fld_RunAnim( rec->anim, 0, -1, NULL );
            }
        }
        SetSp( savedSp );
    }
}
