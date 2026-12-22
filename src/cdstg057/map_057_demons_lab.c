// map_057_demons_lab.c -- the program of map 57, Demon's Lab; BIN\CDSTG.BIN entry 57. Boundaries
// and evidence: reports/overlays.md.
// Text at offset 0xACD4 of the program, formerly ACD4.c; the file name is invented (R7).

#include "common.h"
#include <abs.h>
#include "cdstg057/map_057_demons_lab.h"

/*
================
Map_IsNameRight

1 when the string of script variable 0 is the one rightName points at ("Demon Gate"), else 0
================
*/
s32 Map_IsNameRight( void )
{
    char    *a;
    char    *b;
    s32     len;
    s32     i;

    // RULE-EXCEPTION: R30, i is the first string's length as well: retail keeps both in one
    // register, and a length of its own moves it
    a = mainIface->script->vars[0].str;
    i = 0;
    while ( *a++ != '\0' ) {
        i++;
    }
    b = rightName;
    len = 0;
    while ( *b++ != '\0' ) {
        len++;
    }
    if ( i != len ) {
        return 0;
    }
    a = mainIface->script->vars[0].str;
    b = rightName;
    for ( i = 0; i < len; i++ ) {
        if ( *b++ != *a++ ) {
            break;
        }
    }
    return i >= len;
}

/*
================
Map_StartLeaderAnim

Start handler: takes the first free record for handler n and gives it its own animation record
(resource 400, entry 30) at the party leader's place on the screen (layer record 0's offsets, 160
and 104 off)
================
*/
void Map_StartLeaderAnim( s32 n )
{
    progRec_t   *rec;
    fldPlace_t      *leader;
    fldLayer_t      *layer;
    s32             i;

    leader = mainIface->gameState->leader;
    layer = mainIface->layers[0];
    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = &mapRecAnims[i];
            rec->anim->flags = 0x1000;
            rec->anim->depth = 1;
            rec->anim->resId = 400;
            rec->anim->entry = 30;
            rec->anim->pos.vx = leader->body.x - layer->scrollX - 160;
            rec->anim->pos.vy = leader->body.z - layer->scrollY - 104;
            rec->anim->pos.vz = 0;
            return;
        }
    }
}

/*
================
Map_IsAnimDone

1 once the animation of the record has played its entry to the end, or is stopped; else 0
================
*/
s32 Map_IsAnimDone( progRec_t *rec )
{
    fldAnim_t *anim;
    fldAnimEntry_t *entry;
    s32 done;

    anim = rec->anim;
    done = 0;
    entry = &anim->entries[anim->entry];
    if ( ( anim->hold == 0 && anim->frame + 1 >= entry->count ) || anim->hold == 0x8000 ) {
        done = 1;
    }
    return done;
}

/*
================
Map_StepLeaderAnim

Unless the debug view, a battle, a screen or the menu is on: turns the record off (id 0) once its
animation is done
================
*/
void Map_StepLeaderAnim( progRec_t *rec )
{
    if ( !( mainIface->runFlags & ( RUNF_DEBUG_VIEW | RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) )
         && Map_IsAnimDone( rec ) ) {
        rec->id = 0;
    }
}

/*
================
Map_StartKnockBack

Takes the first free record for effect n, without an animation (Map_StepKnockBack)
================
*/
void Map_StartKnockBack( s32 id )
{
    progRec_t *rec;
    s32 i;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = id;
            rec->anim = NULL;
            return;
        }
    }
}

/*
================
Map_StepKnockBack

Asks main to knock the leader back (MAPREQ_KNOCK_BACK) and ends at once
================
*/
void Map_StepKnockBack( progRec_t *rec )
{
    mainIface->requests = MAPREQ_KNOCK_BACK;
    rec->id = 0;
}

/*
================
Map_HurtParty

Every party character's HP down by 42, to 1 at the least
================
*/
void Map_HurtParty( void )
{
    gameState_t *game;
    s32 i;
    s32 id;

    game = mainIface->gameState;
    for ( i = 0; i < 3; i++ ) {
        id = game->party.ids[i];
        if ( id >= 0 ) {
            game->chars[id].hp -= 42;
            if ( game->chars[id].hp <= 0 ) {
                game->chars[id].hp = 1;
            }
        }
    }
}

// the program's effects, by number (cdstg.h)
mapHandler_t mapHandlers[2] = {
    { Map_StartLeaderAnim, Map_StepLeaderAnim },
    { Map_StartKnockBack, Map_StepKnockBack },
};

/*
================
main

The program's entry, run by WILDARMS.EXE's Exec with argc n: n > 0 starts effect n; n = 0 steps the
effect of the record WILDARMS.EXE runs the program for; n < 0 runs behaviour -n for the actor argv
points to
================
*/
int main( int argc, char **argv )
{
    progRec_t *rec;

    if ( argc < 0 ) {
        mapHandlers[-argc - 1].step( -argc, argv );
    } else if ( argc != 0 ) {
        mapHandlers[argc - 1].start( argc );
    } else {
        rec = mainIface->rec;
        if ( rec->id != 0 ) {
            mapHandlers[ABS( rec->id ) - 1].step( rec, argv, mainIface->buf );
        }
    }
}

INCLUDE_RODATA("asm/cdstg057/nonmatchings/map_057_demons_lab", D_8014F040);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/map_057_demons_lab", D_8014F088);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/map_057_demons_lab", D_8014F08C);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/map_057_demons_lab", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/map_057_demons_lab", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/map_057_demons_lab", D_8014F2FC);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/map_057_demons_lab", D_8014F300);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/map_057_demons_lab", D_8014F304);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/map_057_demons_lab", D_8014F488);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/map_057_demons_lab", D_8014F48C);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/map_057_demons_lab", D_8014F5D0);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/map_057_demons_lab", D_8014F5D4);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/map_057_demons_lab", D_8014FEC4);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/map_057_demons_lab", D_8014FEC8);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/map_057_demons_lab", D_80151234);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/map_057_demons_lab", D_80152B5C);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/map_057_demons_lab", D_80152B60);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/map_057_demons_lab", D_80152B64);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/map_057_demons_lab", D_80152B68);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/map_057_demons_lab", D_80152BB4);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/map_057_demons_lab", D_80152BB8);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/map_057_demons_lab", D_80152C20);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/map_057_demons_lab", D_80152C2C);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/map_057_demons_lab", D_80152C38);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/map_057_demons_lab", D_80152C44);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/map_057_demons_lab", D_80152C54);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/map_057_demons_lab", D_80152C64);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/map_057_demons_lab", D_80152C70);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/map_057_demons_lab", D_80152C7C);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/map_057_demons_lab", D_80152C8C);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/map_057_demons_lab", D_80152C9C);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/map_057_demons_lab", D_80152CA8);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/map_057_demons_lab", D_80152CB4);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/map_057_demons_lab", D_80152CC0);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/map_057_demons_lab", D_80152CCC);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/map_057_demons_lab", D_80152CDC);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/map_057_demons_lab", D_80152CEC);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/map_057_demons_lab", D_80152CFC);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/map_057_demons_lab", D_80152D0C);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/map_057_demons_lab", D_80152D1C);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/map_057_demons_lab", D_80152D2C);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/map_057_demons_lab", D_80152D3C);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/map_057_demons_lab", D_80152D4C);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/map_057_demons_lab", D_80152D5C);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/map_057_demons_lab", D_80152D6C);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/map_057_demons_lab", D_80152D7C);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/map_057_demons_lab", D_80152D8C);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/map_057_demons_lab", D_80152D9C);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/map_057_demons_lab", D_80152DA0);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/map_057_demons_lab", D_80152DBC);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/map_057_demons_lab", D_80152DC0);
