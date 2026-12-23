// fld_encounter.c -- the random encounters of the field, and the wipe from the field to a battle
// (boundary evidence in reports/units.md)
// Starts at file offset 0x546B4 of WILDARMS.EXE, formerly 546B4.c; the file name is invented (R7).

#include "common.h"
#include "main/main.h"

#include <abs.h>
#include <rand.h>
#include <inline_c.h>

// .sbss commons this unit reaches through $gp (tentative definition): the wipe's mode. The empty
// panel list noPanels (menu_window.h) shares its address
s32 wipeMode;

// .sbss, in retail order: the state of the wipe (Btl_StartWipe, Btl_DrawWipe). The ones that keep
// their placeholder names are set and never read
// (Btl_DrawWipe reaches wipeRot's members as $gp + 2 and + 4, which aspsx does only in the
// unit's own section, never in a common)
static s32 wipeFrames;      // the buffers whose tiles are set up, 0..2
static s32 wipeHalfW;       // half the rectangle: mode 0 draws the tiles in it, mode 1 the ones
static s32 wipeHalfH;       // outside the cross of its width and height
static s32 wipeJitter;      // mode 0: the range of the tiles' offsets
static s32 wipeBright;      // fades out at the end
static s32 D_800D29F8;      // random phase, 0..127
static s32 D_800D29FC;      // random direction, 1 or -1
static s32 D_800D2A00;
static s32 D_800D2A04;
static s32 D_800D2A08;
static s32 D_800D2A0C;
static s32 wipeAngle;       // mode 1: the tiles' angle, odd columns the other way round
static s32 D_800D2A14;
static s32 wipeSpin;        // its step (times 16), growing
static SVECTOR wipeRot;  // the tiles' rotation (mode 1)

// .bss
MATRIX wipeMatrix;

// .sbss commons this unit reaches through $gp (tentative definitions; AGENTS.md section 2)
u8 encountersOn;
s16 worldRegion;
s16 currentRect;

/* ===== The encounter ===== */

// fldEncounter: a battle that is about to start, and the steps to the next random one. The map
// gives the sets of battles (fldMap.encounterTables), one per rectangle of the map or region of the
// world map

/*
================
Fld_ResetEncounter

No encounter pending and no steps walked (a new map, and each battle)
================
*/
void Fld_ResetEncounter( void )
{
    fldEncounter.walkedZ = 0;
    fldEncounter.walkedX = 0;
    fldEncounter.id = 0;
    fldEncounter.backdrop = 0;
    fldEncounter.refresh = 0;
    fldEncounter.flags = 0;
    encountersOn = 0;
}

/* ===== Starting the wipe ===== */

/*
================
Btl_StartWipe

Starts the wipe in mode (mode 1 starts at a half width of 0x6A and a half height of 0x50), and sets
RUNF_WIPE
================
*/
void Btl_StartWipe( s32 mode )
{
    wipeJitter = 2;
    wipeBright = 0x80;
    wipeMode = mode;
    wipeHalfH = 0;
    wipeHalfW = 0;
    wipeFrames = 0;
    runFlags |= RUNF_WIPE;
    D_800D29F8 = rand() & 0x7F;
    D_800D29FC = ( rand() & 1 ) ? 1 : -1;
    D_800D2A00 = 0x200;
    D_800D2A08 = 0x400;
    wipeSpin = 0x100;
    D_800D2A04 = 0;
    D_800D2A0C = 0;
    wipeAngle = 0;
    D_800D2A14 = 0;
    if ( wipeMode == 1 ) {
        wipeHalfW = 0x6A;
        wipeHalfH = 0x50;
    }
}

#ifdef PORT
/*
================
Btl_IsWipeRunning

PORT: whether the wipe has not faded out yet (Btl_Enter waits for it)
================
*/
s32 Btl_IsWipeRunning( void )
{
    return ( runFlags & RUNF_WIPE ) && ( wipeMode == 0 || wipeMode == 1 ) && wipeBright != 0;
}
#endif

/* ===== Finding, setting and starting an encounter ===== */

/*
================
Fld_IsEncounterPending

Returns whether an encounter is about to start (its ENCF_* flags)
================
*/
s32 Fld_IsEncounterPending( void )
{
    return fldEncounter.flags;
}

/*
================
Fld_RunEncounter

Starts the battle of a pending encounter: stops the dash, plays its sound (encounterSound, or 0x30)
and starts the wipe. A random one waits a frame, and is dropped when a script runs by then
(runFlags bit 0x2)
================
*/
void Fld_RunEncounter( void )
{
    fldEncounter_t *p;

    p = &fldEncounter;
    if ( p->flags == 0 ) {
        return;
    }
    if ( ( p->flags & ( ENCF_RANDOM | ENCF_WAITED ) ) && ( runFlags & RUNF_SCRIPT ) ) {
        p->flags = 0;
    } else if ( p->flags & ENCF_RANDOM ) {
        p->flags = ENCF_SET | ENCF_WAITED;
    } else {
        Fld_StopDash( &gameState );
        if ( encounterSound != 0 ) {
            Snd_Play( encounterSound | 0x40000 );
        } else {
            Snd_Play( 0x30 );
        }
        Btl_SetEncounter( p->backdrop, p->id );
        Btl_Start( 0 );
        Fld_ResetEncounter();
        reloadMap = 0;
        Btl_StartWipe( p->wipe );
    }
}

/*
================
Fld_RefreshEncounters

Lets the next Fld_FindEncounters look up the encounters again
================
*/
void Fld_RefreshEncounters( void )
{
    fldEncounter.refresh = 1;
}

/*
================
Fld_FindEncounters

While fldEncounter.refresh is set and the map has encounter tables: takes the set of the party
leader's place into fldMap.encounterSet (on the world map that of the first region of
fldMap.regions they stand in, worldRegion; elsewhere that of rectangle currentRect), and counts its
battles
================
*/
void Fld_FindEncounters( void )
{
    fldEncounter_t  *p;
    mapRegion_t  *region;
    s32                 x;
    s32                 z;

    p = &fldEncounter;
    if ( p->refresh == 0 ) {
        return;
    }
    if ( fldMap.encounterTables.byRect != NULL ) {
        if ( worldMode ) {
            region = fldMap.regions[gameState.player->vehicle != 0];
            worldRegion = 0;
            x = gameState.leader->body.x >> 4;
            z = gameState.leader->body.z >> 4;
            while ( x < region->x0 || region->x1 < x || z < region->z0
                    || region->z1 < z ) {
                worldRegion++;
                region++;
            }
            fldMap.encounterSet =
                fldMap.encounterTables.byRegion[gameState.player->vehicle != 0][worldRegion];
            for ( p->count = 0; fldMap.encounterSet->ids[p->count] != -1; p->count++ ) {
            }
        } else {
            fldMap.encounterSet = fldMap.encounterTables.byRect[currentRect];
            for ( p->count = 0; fldMap.encounterSet->ids[p->count] != -1; p->count++ ) {
            }
        }
    }
    p->refresh = 0;
}

/*
================
Fld_SetEncounter

Sets an encounter to start: battle id, or a random one of the current set when negative, on backdrop
(negative: the set's), with the wipe's mode and the battle's music. random: it can still be dropped
(Fld_RunEncounter)
================
*/
void Fld_SetEncounter( s16 backdrop, s16 id, u8 wipe, s32 music, s32 random )
{
    fldEncounter_t *p;

    p = &fldEncounter;
    p->flags = ( random << 1 ) | ENCF_SET;
    p->backdrop = ( backdrop < 0 ) ? fldMap.encounterSet->backdrop : backdrop;
    if ( id >= 0 ) {
        p->id = id;
    } else {
        p->id = fldMap.encounterSet->ids[rand() % p->count];
    }
    p->wipe = wipe;
    btlMusic = music;
}

/*
================
Fld_GetEncounterKind

Whether a random encounter can start now: the encounters member of rectangle currentRect's record
(2: the Guitar starts map script 2 instead), or 0 while anything else runs: a battle, a menu, a
message, a fade, a script, a pending encounter, a move of the player other than walking or dashing,
or a vehicle of a kind above 0
================
*/
s32 Fld_GetEncounterKind( void )
{
    fldPlayer_t *p;

    if ( runFlags & ( RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU | RUNF_SCRIPT ) ) {
        return 0;
    }
    if ( mapChange != 0 || startState != 0 || areaGlow != 0 || Fld_GetArea() >= 0
         || scriptBlock.walkOnly != 0 || encountersOn == 0 || placeActor != 0
         || ( pushX | pushZ ) != 0 || encounterDelay != 0 || pushFrames != 0
         || fldEncounter.flags != 0 || ( gameState.leader->body.flags & BODYF_FALLING ) ) {
        return 0;
    }
    p = gameState.player;
    if ( p->knock.state != 0 || p->drop != 0 || p->mode.state != 0 || p->jump != 0 ) {
        return 0;
    }
    if ( p->act.state != 0 && ( p->act.kind == 2 || p->act.kind == 6 ) ) {
        return 0;
    }
    if ( p->vehicle != 0 && p->vehicleKind > 0 ) {
        return 0;
    }
    return Fld_GetRect( currentRect )->encounters;
}

/*
================
Fld_StepEncounters

One frame of the random encounters: adds up the distance walked and, once distance / 16 times the
set's rate passes 1000 (8 times as fast under a curse, a quarter as fast with Invisible), starts one
at 1 chance in 128 a frame. Never with SYSF_DEBUG (debug)
================
*/
void Fld_StepEncounters( void )
{
    fldEncounter_t  *p;
    fldPlayer_t         *pl;
    s32                 dx;
    s32                 dy;
    s32                 steps;

    if ( worldMode ) {
        fldEncounter.refresh = 1;
    }
    Fld_FindEncounters();
    if ( encounterDelay != 0 ) {
        encounterDelay--;
    }
    if ( Fld_GetEncounterKind() == 0 || ( sysFlags & SYSF_DEBUG ) ) {
        return;
    }
    pl = gameState.player;
    p = &fldEncounter;
    dx = abs( pl->stepX );
    dy = abs( pl->stepZ );
    if ( ( dx | dy ) == 0 ) {
        return;
    }
    p->walkedX += dx;
    p->walkedZ += dy;
    steps = ( p->walkedX + p->walkedZ ) / 16 * fldMap.encounterSet->rate;
    if ( pl->curse != 0 ) {
        steps *= 8;
    }
    if ( pl->invisible != 0 ) {
        steps /= 4;
    }
    if ( steps >= 1000 && ( rand() & 0x7F ) == 0 ) {
        Fld_SetEncounter( -1, -1, 0, 0, 1 );
    }
}

/* ===== Drawing the wipe ===== */

/*
================
Btl_DrawWipe

Draws the wipe of Btl_StartWipe while RUNF_BATTLE is set: the screen copy at y 240 as
20 x 15 tiles of 16 x 16 (POLY_FT4s at the start of the buffer's layerTilePrims pool, set up on the
first two calls) into ot[3]. Mode 0 gathers them from random offsets into a growing rectangle;
mode 1 turns each tile about its centre and lets them fly apart outside a shrinking cross. Once
btlLoadState is -1, clears bit 0x4000000 and the screen copy instead
================
*/
void Btl_DrawWipe( u_long *ot, s32 buf )
{
    RECT        rect;
    SVECTOR     v[4];
    POLY_FT4    *p;
    s32         i;
    s32         j;
    s32         x;
    s32         y;
    s32         rx;
    s32         ry;
    s32         left;       // mode 1: the tile's left edge, before the row's jitter

    if ( !( runFlags & RUNF_BATTLE ) ) {
        return;
    }
    if ( btlLoadState == -1 ) {
        runFlags &= ~RUNF_WIPE;
        setRECT( &rect, 0, 0, 320, 480 );
        ClearImage( &rect, 0, 0, 0 );
        return;
    }
    if ( wipeFrames < 2 ) {
        wipeFrames++;
        p = &layerTilePrims[0][0][buf * 300];
        for ( j = 0; j < 15; j++ ) {
            for ( i = 0; i < 20; i++ ) {
                SetPolyFT4( p );
                SetSemiTrans( p, 0 );
                SetShadeTex( p, 0 );
                p->tpage = GetTPage( 2, 1, ( i * 16 ) & 0xF00, ( j * 16 + 240 ) & 0xF00 );
                p++;
            }
        }
    }
    p = &layerTilePrims[0][0][buf * 300];
    switch ( wipeMode ) {
    case 0:
        for ( j = 0; j < 15; j++ ) {
            for ( i = 0; i < 20; i++, p++ ) {
                p->r0 = p->g0 = p->b0 = wipeBright;
                p->u0 = p->u2 = i * 16;
                p->u1 = p->u3 = i * 16 + 16;
                p->v0 = p->v1 = j * 16 - 16;
                p->v2 = p->v3 = j * 16;
                if ( p->u1 == 0 ) {
                    p->u1--;
                    p->u3--;
                }
                if ( p->v2 == 0 ) {
                    p->v2--;
                    p->v3--;
                }
                x = i * 16 + ( rand() % ( wipeJitter / 2 ) - wipeJitter / 4 );
                y = j * 16 + 8 + ( rand() % ( wipeJitter / 2 ) - wipeJitter / 4 );
                p->x0 = p->x2 = x;
                p->x1 = p->x3 = x + 16;
                p->y0 = p->y1 = y;
                p->y2 = p->y3 = y + 16;
                if ( x >= 160 - wipeHalfW && x <= 160 + wipeHalfW && y >= 120 - wipeHalfH
                     && y <= 120 + wipeHalfH ) {
                    addPrim( ot + 3, p );
                }
            }
        }
        if ( wipeHalfW < 176 ) {
            wipeHalfW += 12;
        }
        if ( wipeHalfH < 120 ) {
            wipeHalfH += 8;
        }
        if ( wipeJitter < 18 ) {
            wipeJitter++;
        } else if ( wipeBright != 0 ) {
            wipeBright -= 4;
            if ( wipeBright < 0 ) {
                wipeBright = 0;
            }
        }
        break;
    case 1:
        v[0].vz = v[1].vz = v[2].vz = v[3].vz = 0;
        wipeRot.vx = wipeRot.vy = 0;
        for ( j = 0; j < 15; j++ ) {
            rx = rand();
            ry = rand();
            for ( i = 0; i < 20; i++, p++ ) {
                left = i * 16 - 4;
                p->r0 = p->g0 = p->b0 = wipeBright;
                p->u0 = p->u2 = i * 16;
                p->u1 = p->u3 = i * 16 + 16;
                p->v0 = p->v1 = j * 16 - 16;
                p->v2 = p->v3 = j * 16;
                if ( p->u1 == 0 ) {
                    p->u1--;
                    p->u3--;
                }
                if ( p->v2 == 0 ) {
                    p->v2--;
                    p->v3--;
                }
                // the tile's corner about the screen centre
                x = left + ( rx % 18 ) / 2 - 160;
                y = j * 16 + 4 + ( ry % 18 ) / 2 - 120;
                v[0].vx = v[2].vx = x;
                v[1].vx = v[3].vx = x + 16;
                v[0].vy = v[1].vy = y;
                v[2].vy = v[3].vy = y + 16;
                if ( !( -wipeHalfW < x && x < wipeHalfW )
                     && !( -wipeHalfH < y && y < wipeHalfH ) ) {
                    wipeRot.vz = wipeBright ? ( ( i & 1 ) ? wipeAngle : -wipeAngle ) : 0;
                    RotMatrix( &wipeRot, &wipeMatrix );
                    gte_SetRotMatrix( &wipeMatrix );
                    gte_ldv3( &v[0], &v[1], &v[2] );
                    gte_rtpt();
                    gte_stsxy3_ft4( p );
                    gte_ldv0( &v[3] );
                    gte_rtps();
                    gte_stsxy( &p->x3 );
                    addPrim( ot + 3, p );
                }
            }
        }
        if ( wipeHalfW > 0 ) {
            wipeHalfW -= 4;
        }
        if ( wipeHalfH > 0 ) {
            wipeHalfH -= 2;
        }
        if ( wipeJitter < 18 ) {
            wipeJitter++;
        } else if ( wipeBright != 0 ) {
            wipeBright -= 4;
            if ( wipeBright < 0 ) {
                wipeBright = 0;
            }
        }
        D_800D2A14 += wipeSpin;
        wipeAngle += wipeSpin >> 4;
        if ( wipeSpin < 0x800 ) {
            wipeSpin += 0x80;
        }
        D_800D2A14 &= 0xF;
        break;
    }
}
