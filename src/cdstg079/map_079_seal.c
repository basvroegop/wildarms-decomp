// map_079_seal.c -- the program of map 79 (nameless: the place of the seal); BIN\CDSTG.BIN entry
// 79. Boundaries and evidence: reports/overlays.md.
// Text at offset 0x5CC4 of the program, formerly 5CC4.c; the file name is invented (R7).

#include "common.h"
#include <abs.h>
#include "cdstg079/map_079_seal.h"

/*
================
Map_StartScrollScreen

Start handler: unless a record already runs handler 1, takes the first free record for handler n,
without an animation, with its scroll workA, y cleared and workD at 0x300, and sets up both
buffers' sprite (322 x 242, semi-transparent mode 2, unshaded) and its draw mode (as cdstg017's
Map_StartScrollScreen)
================
*/
void Map_StartScrollScreen( s32 n )
{
    progRec_t   *rec;
    SPRT            *sprt;
    s32             i;
    s32             buf;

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
            rec->anim = NULL;
            rec->workA = 0;
            rec->y = 0;
            rec->workD = 0x300;
            // RULE-EXCEPTION: R31, setSprt, setSemiTrans and setShadeTex store the length alone
            // (sb) and the code more than once; retail writes the whole tag word, length 4 and
            // no link, then code 0x67
            for ( buf = 0; buf < 2; buf++ ) {
                sprt = &scrollScreens[buf];
                sprt->tag = 4 << 24;
                setcode( sprt, 0x67 );
                sprt->clut = getClut( 0, 484 );
                setWH( sprt, 322, 242 );
                setStgDrawMode( &scrollScreenModes[buf], 0, 1, getTPage( 0, 2, 576, 0 ) );
            }
            return;
        }
    }
}

/*
================
Map_StepScrollScreen

Step handler of Map_StartScrollScreen's record: unless a battle is on (a record turned off is
freed), the buffer's sprite and its draw mode into entry 1 of ordering table 3, its texture at the
scroll (workA, y) / 16 mod 256 (the even part; the odd pixel moves the sprite instead, as
cdstg017's Map_StepScrollScreen); the scroll moves with the player's step, 16 per unit, plus 8 in
x and -8 in z
================
*/
void Map_StepScrollScreen( progRec_t *rec, mapOts_t *arg, s32 buf )
{
    u_long  *ot;
    SPRT    *sprt;
    s32     x;
    s32     y;
    u_long  u;      // the texel offsets, unsigned: retail masks them with andi 0xFE
    u_long  v;

    ot = arg->ot[3];
    x = mainIface->settings->screenX;
    y = mainIface->settings->screenY;
    if ( mainIface->runFlags & RUNF_BATTLE ) {
        return;
    }
    if ( rec->id < 0 ) {
        rec->id = 0;
        return;
    }
    u = rec->workA / 16 % 256;
    v = rec->y / 16 % 256;
    sprt = &scrollScreens[buf];
    setXY0( sprt, x - ( u & 1 ), y - ( v & 1 ) );
    setUV0( sprt, u & 0xFE, v & 0xFE );
    addPrim( &ot[1], sprt );
    addPrim( &ot[1], &scrollScreenModes[buf] );
    rec->workA += mainIface->gameState->player->stepX * 16 + 8;
    rec->y += mainIface->gameState->player->stepZ * 16 - 8;
}

/*
================
Map_StartDiagonalFallers

Start handler: takes the first 24 free records for handler n, each drifting left and down by a
random multiple (1..2) of 4 sin 0x600 (in 16ths), with its own animation record (resource 400,
entry 10 or 11) at a random place along the top
================
*/
void Map_StartDiagonalFallers( s32 n )
{
    progRec_t   *rec;
    s32             count;
    s32             i;

    rec = mapRecs;
    count = 0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( count >= 24 ) {
            break;
        }
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->workC = ( mainIface->rsin( 0x600 ) << 2 )
                          * ( mainIface->rand() % 2 + 1 ) / 4096 * 16;
            rec->workD = ( mainIface->rsin( 0x600 ) << 2 )
                          * ( mainIface->rand() % 2 + 1 ) / 4096 * 16;
            rec->workF = 0;
            rec->workG = 0;
            rec->anim = &mapRecAnims[i];
            rec->anim->flags = 0x1000;
            rec->anim->depth = 1;
            rec->anim->resId = 400;
            count++;
            rec->anim->entry = mainIface->rand() % 2 + 10;
            rec->anim->pos.vx = mainIface->rand() % 480 - 160;
            rec->anim->pos.vy = -120 - ( mainIface->rand() & 0x7F );
            rec->anim->pos.vz = 0;
        }
    }
}

/*
================
Map_StepDiagonalFallers

Step handler of Map_StartDiagonalFallers' records: unless the debug view, a battle, a screen or
the menu is on, the record's animation drifts left by workC and down by workD (in 16ths; the
fractions kept in workF, workG); once it is past the bottom or the left edge, it starts again at
a random x along the top, or ends if the record is turned off
================
*/
void Map_StepDiagonalFallers( progRec_t *rec )
{
    if ( mainIface->runFlags & ( RUNF_DEBUG_VIEW | RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) ) {
        return;
    }
    rec->workF -= rec->workC;
    rec->workG += rec->workD;
    rec->anim->pos.vx += rec->workF >> 4;
    rec->anim->pos.vy += rec->workG >> 4;
    rec->workF &= 0xF;
    rec->workG &= 0xF;
    if ( rec->anim->pos.vy > 120 || rec->anim->pos.vx < -160 ) {
        if ( rec->id < 0 ) {
            rec->id = 0;
            return;
        }
        rec->anim->pos.vx = mainIface->rand() % 480 - 160;
        rec->anim->pos.vy = -136;
    }
}

/*
================
Map_StartAmbientSound

Puts id into the first free record of the map's 32 (id 0), without an animation and with workC
cleared
================
*/
void Map_StartAmbientSound( s32 id )
{
    progRec_t *rec;
    s32 i;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = id;
            rec->workC = 0;
            rec->anim = NULL;
            return;
        }
    }
}

/*
================
Map_StepAmbientSound

Plays the looping sound 4 of the map now and then: one chance in 256 a frame starts it, for 128 to
255 frames (the length workE against the count workD, workC while it plays), then it is stopped
(0x20000). It also stops while the debug view, a battle, a screen or the menu is on, and when the
effect is turned off (id < 0)
================
*/
void Map_StepAmbientSound( progRec_t *rec )
{
    if ( mainIface->runFlags & ( RUNF_DEBUG_VIEW | RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) ) {
        if ( rec->workC != 0 ) {
            mainIface->requests = MAPREQ_SOUND | SND_MAP | SND_STOP | 0x4;
            rec->workC = 0;
        }
        return;
    }
    if ( rec->id < 0 ) {
        rec->id = 0;
        if ( rec->workC != 0 ) {
            mainIface->requests = MAPREQ_SOUND | SND_MAP | SND_STOP | 0x4;
            rec->workC = 0;
        }
        return;
    }
    if ( rec->workC != 0 ) {
        if ( ++rec->workD > rec->workE + 128 ) {
            mainIface->requests = MAPREQ_SOUND | SND_MAP | SND_STOP | 0x4;
            rec->workC = 0;
        }
        return;
    }
    if ( ( mainIface->rand() & 0xFF ) == 0 ) {
        mainIface->requests = MAPREQ_SOUND | SND_MAP | 0x4;
        rec->workC = 1;
        rec->workD = 0;
        rec->workE = mainIface->rand() & 0x7F;
    }
}

// the program's effects, by number (cdstg.h)
mapHandler_t mapHandlers[3] = {
    { Map_StartScrollScreen, Map_StepScrollScreen },
    { Map_StartDiagonalFallers, Map_StepDiagonalFallers },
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
            mapHandlers[ABS( rec->id ) - 1].step( rec, argv, mainIface->buf );
        }
    }
}

/*
================
Map_HealParty

For a script: gives every character of the party its HP (unless it has Disease) and MP back
================
*/
void Map_HealParty( void )
{
    gameState_t *game;
    s32 i;
    s32 id;

    game = mainIface->gameState;
    for ( i = 0; i < 3; i++ ) {
        id = game->party.ids[i];
        if ( id >= 0 ) {
            if ( !( game->chars[id].states & 0x40 ) ) {
                game->chars[id].hp = game->chars[id].maxHp;
            }
            game->chars[id].mp = game->chars[id].maxMp;
        }
    }
}

INCLUDE_RODATA("asm/cdstg079/nonmatchings/map_079_seal", D_8014F040);

INCLUDE_RODATA("asm/cdstg079/nonmatchings/map_079_seal", D_8014F088);

INCLUDE_RODATA("asm/cdstg079/nonmatchings/map_079_seal", D_8014F08C);

INCLUDE_RODATA("asm/cdstg079/nonmatchings/map_079_seal", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg079/nonmatchings/map_079_seal", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg079/nonmatchings/map_079_seal", D_8014F0C0);

INCLUDE_RODATA("asm/cdstg079/nonmatchings/map_079_seal", D_8014F0C4);

INCLUDE_RODATA("asm/cdstg079/nonmatchings/map_079_seal", D_8014F0C8);

INCLUDE_RODATA("asm/cdstg079/nonmatchings/map_079_seal", D_8014F0CC);

INCLUDE_RODATA("asm/cdstg079/nonmatchings/map_079_seal", D_8014F0D0);

INCLUDE_RODATA("asm/cdstg079/nonmatchings/map_079_seal", D_8014F1F4);

INCLUDE_RODATA("asm/cdstg079/nonmatchings/map_079_seal", D_8014F1F8);

INCLUDE_RODATA("asm/cdstg079/nonmatchings/map_079_seal", D_8014F29C);

INCLUDE_RODATA("asm/cdstg079/nonmatchings/map_079_seal", D_8014F2A0);

INCLUDE_RODATA("asm/cdstg079/nonmatchings/map_079_seal", D_80150700);

INCLUDE_RODATA("asm/cdstg079/nonmatchings/map_079_seal", D_80150704);

INCLUDE_RODATA("asm/cdstg079/nonmatchings/map_079_seal", D_80150708);

INCLUDE_RODATA("asm/cdstg079/nonmatchings/map_079_seal", D_8015070C);

INCLUDE_RODATA("asm/cdstg079/nonmatchings/map_079_seal", D_80150760);

INCLUDE_RODATA("asm/cdstg079/nonmatchings/map_079_seal", D_80150764);

INCLUDE_RODATA("asm/cdstg079/nonmatchings/map_079_seal", D_80150768);

INCLUDE_RODATA("asm/cdstg079/nonmatchings/map_079_seal", D_8015077C);

INCLUDE_RODATA("asm/cdstg079/nonmatchings/map_079_seal", D_80150780);
