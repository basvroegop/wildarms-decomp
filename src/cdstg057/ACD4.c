// ACD4.c -- BIN\CDSTG.BIN entry 57, the program of map 57; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg057/ACD4.h"

/*
================
func_80159CD4

1 when the string of script variable 0 is the one D_8015A334 points at ("Demon Gate"), else 0
================
*/
s32 func_80159CD4( void )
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
    b = D_8015A334;
    len = 0;
    while ( *b++ != '\0' ) {
        len++;
    }
    if ( i != len ) {
        return 0;
    }
    a = mainIface->script->vars[0].str;
    b = D_8015A334;
    for ( i = 0; i < len; i++ ) {
        if ( *b++ != *a++ ) {
            break;
        }
    }
    return i >= len;
}

/*
================
func_80159D94

Init handler: takes the first free record for handler n and gives it its own animation record
(resource 400, entry 30) at the party leader's place on the screen (layer record 0's offsets,
160 and 104 off)
================
*/
void func_80159D94( s32 n )
{
    progRec_t   *rec;
    fldPlace_t      *leader;
    fldLayer_t      *layer;
    s32             i;

    leader = mainIface->gameState->leader;
    layer = mainIface->layers[0];
    rec = D_8015A378;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = &D_8015A778[i];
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
func_80159E74

1 once the animation of the record has played its entry to the end, or is stopped; else 0
================
*/
s32 func_80159E74( progRec_t *rec )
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
func_80159EC4

Unless main's flags 0xE0000004 are set: turns the record off (unk_4 0) once its animation is
done
================
*/
void func_80159EC4( progRec_t *rec )
{
    if ( !( mainIface->runFlags & ( RUNF_DEBUG_VIEW | RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) )
         && func_80159E74( rec ) ) {
        rec->id = 0;
    }
}

/*
================
func_80159F18

Puts id into the first free record of the map's 32 (unk_4 0), without an animation
================
*/
void func_80159F18( s32 id )
{
    progRec_t *rec;
    s32 i;

    rec = D_8015A378;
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
func_80159F60
================
*/
void func_80159F60( progRec_t *rec )
{
    mainIface->requests = MAPREQ_KNOCK_BACK;
    rec->id = 0;
}

/*
================
func_80159F78

Every party character's unk_4 down by 42, to 1 at the least
================
*/
void func_80159F78( void )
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

// the handlers main runs, by script argument
unkStageHandler_t D_8015A338[2] = {
    { func_80159D94, func_80159EC4 },
    { func_80159F18, func_80159F60 },
};

/*
================
main

The program's entry, run with argc n: n < 0 runs the update handler of entry -n - 1 with -n;
n > 0 the init handler of entry n - 1; n = 0 the update handler of the entry the record
WILDARMS.EXE runs the program for names
================
*/
int main( int argc, char **argv )
{
    progRec_t *rec;

    if ( argc < 0 ) {
        D_8015A338[-argc - 1].unk_4( -argc, argv );
    } else if ( argc != 0 ) {
        D_8015A338[argc - 1].unk_0( argc );
    } else {
        rec = mainIface->rec;
        if ( rec->id != 0 ) {
            D_8015A338[ABS( rec->id ) - 1].unk_4( rec, argv, mainIface->buf );
        }
    }
}

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_8014F040);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_8014F088);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_8014F08C);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_8014F2FC);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_8014F300);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_8014F304);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_8014F488);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_8014F48C);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_8014F5D0);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_8014F5D4);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_8014FEC4);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_8014FEC8);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_80151234);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_80152B5C);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_80152B60);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_80152B64);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_80152B68);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_80152BB4);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_80152BB8);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_80152C20);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_80152C2C);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_80152C38);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_80152C44);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_80152C54);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_80152C64);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_80152C70);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_80152C7C);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_80152C8C);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_80152C9C);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_80152CA8);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_80152CB4);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_80152CC0);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_80152CCC);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_80152CDC);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_80152CEC);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_80152CFC);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_80152D0C);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_80152D1C);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_80152D2C);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_80152D3C);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_80152D4C);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_80152D5C);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_80152D6C);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_80152D7C);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_80152D8C);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_80152D9C);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_80152DA0);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_80152DBC);

INCLUDE_RODATA("asm/cdstg057/nonmatchings/ACD4", D_80152DC0);
