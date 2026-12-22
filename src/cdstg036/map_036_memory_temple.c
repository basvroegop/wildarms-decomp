// map_036_memory_temple.c -- the program of map 36, Memory Temple; BIN\CDSTG.BIN entry 36.
// Boundaries and evidence: reports/overlays.md.
// Text at offset 0xCA10 of the program, formerly CA10.c; the file name is invented (R7).

#include "common.h"
#include <abs.h>
#include "cdstg036/map_036_memory_temple.h"

// the map data (main reads it through the descriptor at its start); the literals of the C
// functions follow it in .rodata
INCLUDE_RODATA("asm/cdstg036/nonmatchings/map_036_memory_temple", D_8014F040);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/map_036_memory_temple", D_8014F088);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/map_036_memory_temple", D_8014F08C);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/map_036_memory_temple", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/map_036_memory_temple", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/map_036_memory_temple", D_8014F22C);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/map_036_memory_temple", D_8014F230);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/map_036_memory_temple", D_8014F248);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/map_036_memory_temple", D_8014F24C);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/map_036_memory_temple", D_8014F418);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/map_036_memory_temple", D_8014F41C);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/map_036_memory_temple", D_8014F550);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/map_036_memory_temple", D_8014F554);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/map_036_memory_temple", D_8014FBE0);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/map_036_memory_temple", D_8014FBE4);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/map_036_memory_temple", D_8014FC9C);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/map_036_memory_temple", D_801545F8);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/map_036_memory_temple", D_80154C94);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/map_036_memory_temple", D_80154C98);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/map_036_memory_temple", D_80154C9C);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/map_036_memory_temple", D_80154CA0);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/map_036_memory_temple", D_80154D34);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/map_036_memory_temple", D_80154D38);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/map_036_memory_temple", D_80154D74);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/map_036_memory_temple", D_80154D80);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/map_036_memory_temple", D_80154D9C);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/map_036_memory_temple", D_80154DB0);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/map_036_memory_temple", D_80154DBC);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/map_036_memory_temple", D_80154DD0);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/map_036_memory_temple", D_80154DD8);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/map_036_memory_temple", D_80154E10);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/map_036_memory_temple", D_80154E1C);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/map_036_memory_temple", D_80154E20);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/map_036_memory_temple", D_80154E38);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/map_036_memory_temple", D_80154E3C);

/*
================
Map_StartWaveStrips

Start handler: records that run handler 1 switch to handler n; else takes the first free record
for handler n, with its counters cleared and a random start line (0..236, a multiple of 4), and
sets up both buffers' 120 textured strips and their texture windows (cdstg059's
Map_StartWaveStrips with handler 1, opaque). The record counts the frames in workE, the phases in
workF / workG; the start line is workH
================
*/
void Map_StartWaveStrips( s32 n )
{
    RECT            tw[2] = { { 0, 0, 128, 128 }, { 0, 0, 256, 256 } };
    progRec_t   *rec;
    POLY_FT4        *poly;
    s32             count;
    s32             i;
    s32             buf;

    count = 0;
    for ( i = 0; i < 32; i++ ) {
        if ( mapRecs[i].id == 1 ) {
            mapRecs[i].id = n;
            count++;
        }
    }
    if ( count != 0 ) {
        return;
    }
    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = NULL;
            rec->workF = 0;
            rec->workG = 0;
            rec->workE = 0;
            rec->workH = ABS( mainIface->rand() ) % 240 & ~3;
            // RULE-EXCEPTION: R31, setPolyFT4 and setShadeTex store the length alone (sb) and the
            // code twice; retail writes the whole tag word, length 9 and no link, and code 0x2D
            // once
            for ( buf = 0; buf < 2; buf++ ) {
                // RULE-EXCEPTION: R30, count is the strips' counter as well: retail keeps both in
                // one register, as cdstg035's Map_StartWaveStrips
                for ( count = 0; count < 120; count++ ) {
                    poly = &waveStrips[buf][count];
                    poly->tag = 9 << 24;
                    setcode( poly, 0x2D );
                    poly->tpage = getTPage( 0, 1, 512, 0 );
                    poly->clut = getClut( 0, 483 );
                }
                setStgTexWindow( &waveStripWindows[buf][0], &tw[0] );
                setStgTexWindow( &waveStripWindows[buf][1], &tw[1] );
            }
            return;
        }
    }
}

// the word rightName points at ("Emiko"); its .data is still asm
INCLUDE_RODATA("asm/cdstg036/nonmatchings/map_036_memory_temple", D_8015BA08);

INCLUDE_ASM("asm/cdstg036/nonmatchings/map_036_memory_temple", Map_StepWaveStrips);

#ifdef NON_MATCHING
/*
================
Map_StepWaveStrips

Step handler of Map_StartWaveStrips' record: the wave. Unless a battle, a screen, the menu or a
fade is on (a record turned off is freed), adds the 120 strips to entry 511 of the first ordering
table, inside their texture window. While neither the debug view nor the menu is on it moves the
phases workF, workG on (mod 256) and the start line workH by 4 every 16 frames, and bends each
strip by the sine of its line: the odd ones over the whole screen, the even ones on the start
line's band (cdstg035's Map_StepWaveStrips, which skips every other strip and wraps the lower line
by itself). The record counts the frames in workE
NON_MATCHING: 34 words, all registers: rec and odd swap $s1 and $s2 (priorities 4675 and 4444), and
the wall of cdstg035's draft: retail's v2 is rec->workG / 2 + ( i + 1 ), but spelled so GCC reduces
i + 1 to a register of its own (302 words instead of 299)
================
*/
void Map_StepWaveStrips( progRec_t *rec, mapOts_t *arg, s32 buf )
{
    u_long      *ot;
    POLY_FT4    *poly;
    s32         step;
    s32         i;
    s32         odd;
    s32         x;
    s32         y;
    s32         y2;

    ot = &arg->ot[0][511];
    if ( mainIface->runFlags & ( RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) ) {
        return;
    }
    if ( mainIface->fade->mode != 0 ) {
        return;
    }
    if ( rec->id < 0 ) {
        rec->id = 0;
        return;
    }
    addPrim( ot, &waveStripWindows[buf][1] );
    if ( !( mainIface->runFlags & ( RUNF_DEBUG_VIEW | RUNF_MENU ) ) ) {
        if ( !( ++rec->workE & 0xF ) ) {
            rec->workH = ( rec->workH + 4 ) % 240;
        }
        rec->workF++;
        rec->workF %= 256;
        rec->workG++;
        rec->workG %= 256;
    }
    step = 1;
    for ( i = 0; i < 120; i += step ) {
        odd = i & 1;
        x = mainIface->rsin( ( ( rec->workF + i ) << 5 ) + ( odd << 11 ) ) / 64;
        poly = &waveStrips[buf][i];
        if ( !( mainIface->runFlags & RUNF_MENU ) ) {
            y = i * 2;
            y2 = y + 2;
            if ( odd ) {
                poly->x0 = poly->x2 = x - 64;
                poly->y0 = poly->y1 = y;
                poly->x1 = poly->x3 = x + 384;
                poly->y2 = poly->y3 = y2;
            } else if ( ( y + rec->workH ) % 240 < ( ( i + 1 ) * 2 + rec->workH ) % 240 ) {
                poly->x0 = poly->x2 = x - 64;
                poly->x1 = poly->x3 = x + 384;
                poly->y0 = poly->y1 = ( y + rec->workH ) % 240;
                poly->y2 = poly->y3 = poly->y0 + 2;
            }
            poly->u0 = poly->u2 = rec->workF / 2;
            poly->u1 = poly->u3 = rec->workF / 2 + 127;
            poly->v0 = poly->v1 = rec->workG / 2 + i;
            poly->v2 = poly->v3 = rec->workG / 2 + ( i + 1 );
        }
        addPrim( ot, poly );
    }
    addPrim( ot, &waveStripWindows[buf][0] );
}
#endif

/*
================
func_8015C1C8

Empty (splat wrote it; its parameters are not known)
================
*/
void func_8015C1C8( void )
{
}

/*
================
Map_IsLeaderStanding

1 while the party leader is on the screen and neither falls nor drops, else 0
================
*/
s32 Map_IsLeaderStanding( void )
{
    gameState_t *game;
    s32 result;

    game = mainIface->gameState;
    result = 0;
    if ( ( game->leader->body.flags & ( BODYF_IN_VIEW | BODYF_FALLING ) ) == BODYF_IN_VIEW ) {
        result = game->player->drop == 0;
    }
    return result;
}

/*
================
Map_ActorLungeDown

Behaviour of an actor: cdstg050's Map_ActorLungeDown, waiting for the party leader within its half
width only (any z), with the map's sound 4
================
*/
void Map_ActorLungeDown( s32 n, fldActor_t *actor )
{
    fldPlace_t      *leader;
    fldBody_t       *body;
    s32             x;
    s32             z;
    s32             dx;
    s32             dz;

    leader = mainIface->gameState->leader;
    body = &actor->body;
    switch ( actor->stage ) {
    case 0:
        if ( ( actor->body.flags & BODYF_IN_VIEW ) && Map_IsLeaderStanding() ) {
            x = leader->body.x + leader->body.centreX;
            dx = ABS( x - ( actor->body.x + actor->body.centreX ) );
            if ( dx <= actor->body.width / 2 ) {
                mainIface->requests = MAPREQ_SOUND | SND_MAP | 0x4;
                actor->timer = 12;
                actor->workA = 0;
                actor->stage++;
                actor->body.fracZ = actor->body.z;
            }
        }
        break;
    case 1:
        actor->workA += 6;
        actor->body.z = actor->body.fracZ + actor->workA;
        if ( --actor->timer == 0 ) {
            actor->timer = 30;
            actor->stage++;
        }
        break;
    case 2:
        actor->body.z = actor->body.fracZ + actor->workA;
        if ( --actor->timer == 0 ) {
            actor->timer = 24;
            actor->stage++;
        }
        break;
    case 3:
        actor->workA -= 3;
        actor->body.z = actor->body.fracZ + actor->workA;
        if ( --actor->timer == 0 ) {
            actor->stage = 0;
        }
        break;
    }
    if ( ( actor->body.flags & BODYF_IN_VIEW ) && Map_IsLeaderStanding() ) {
        x = leader->body.x + leader->body.centreX;
        z = leader->body.z + leader->body.centreZ;
        dx = ABS( x - ( body->x + body->centreX ) );
        dz = ABS( z - ( body->z + body->centreZ ) );
        if ( dx <= body->width / 2 && dz <= body->depth / 2 ) {
            mainIface->requests = MAPREQ_KNOCK_BACK;
        }
    }
}

/*
================
Map_ActorFloorTrap

Behaviour of an actor: cdstg050's Map_ActorFloorTrap with the map's sound 17 and entry 21 of
resource 402 in state 3. argv is the actor (main's Fld_UpdateActors runs the program with it);
retail keeps both the argument and the typed local in registers (a copy at the start), which the
cast to a local gives
================
*/
void Map_ActorFloorTrap( s32 n, char **argv )
{
    fldActor_t          *actor;
    fldPlace_t          *leader;
    s32             x;
    s32             z;
    s32             dx;
    s32             dz;
    fldAnimEntry_t *entry;

    leader = mainIface->gameState->leader;
    actor = (fldActor_t *)argv;
    switch ( actor->stage ) {
    case 0:
        if ( !( actor->body.flags & BODYF_IN_VIEW ) || !Map_IsLeaderStanding() ) {
            return;
        }
        x = leader->body.x + leader->body.centreX;
        z = leader->body.z + leader->body.centreZ;
        dx = ABS( x - ( actor->body.x + actor->body.centreX ) );
        dz = ABS( z - ( actor->body.z + actor->body.centreZ ) );
        if ( dx <= actor->body.width / 2 && dz <= actor->body.depth / 2 ) {
            actor->timer = 30;
            actor->workA = 0;
            actor->stage++;
            actor->body.fracZ = actor->body.z;
            mainIface->requests = MAPREQ_NO_ENCOUNTERS;
        }
        break;
    case 1:
        if ( actor->body.flags & BODYF_IN_VIEW ) {
            x = leader->body.x + leader->body.centreX;
            z = leader->body.z + leader->body.centreZ;
            dx = ABS( x - ( actor->body.x + actor->body.centreX ) );
            dz = ABS( z - ( actor->body.z + actor->body.centreZ ) );
            if ( dx <= actor->body.width / 2 && dz <= actor->body.depth / 2 ) {
                mainIface->requests = MAPREQ_NO_ENCOUNTERS;
            }
        }
        if ( --actor->timer == 0 ) {
            actor->stage++;
            actor->anim.flags |= 0x1000;
            actor->anim.resId = actor->def->altAnim / 100 + 400;
            actor->anim.entry = actor->def->altAnim % 100;
            actor->timer = 300;
            mainIface->requests |= MAPREQ_SOUND | SND_MAP | 0x11;
        }
        break;
    case 2:
        if ( actor->timer != 0 ) {
            actor->timer--;
        }
        if ( actor->body.flags & BODYF_IN_VIEW ) {
            x = leader->body.x + leader->body.centreX;
            z = leader->body.z + leader->body.centreZ;
            dx = ABS( x - ( actor->body.x + actor->body.centreX ) );
            dz = ABS( z - ( actor->body.z + actor->body.centreZ ) );
            if ( dx <= actor->body.width / 2 && dz <= actor->body.depth / 2 ) {
                mainIface->requests = MAPREQ_NO_ENCOUNTERS;
                if ( Map_IsLeaderStanding() ) {
                    mainIface->requests |= MAPREQ_KNOCK_BACK;
                }
                actor->timer = 300;
            } else if ( actor->timer == 0 ) {
                actor->anim.resId = 402;
                actor->anim.entry = 21;
                actor->stage++;
                actor->anim.flags |= 0x1000;
                mainIface->requests |= MAPREQ_SOUND | SND_MAP | 0x11;
            }
        } else {
            actor->stage = 0;
            actor->anim.flags |= 0x1000;
            actor->anim.resId = actor->def->anim / 100 + 400;
            actor->anim.entry = actor->def->anim % 100;
        }
        break;
    case 3:
        entry = &actor->anim.entries[actor->anim.entry];
        if ( actor->anim.hold == 1 && actor->anim.frame + 1 == entry->count ) {
            actor->stage = 0;
            actor->anim.flags |= 0x1000;
            actor->anim.resId = actor->def->anim / 100 + 400;
            actor->anim.entry = actor->def->anim % 100;
        }
        break;
    }
}

/*
================
Map_ActorCrumblingFloor

Behaviour of an actor (main's Fld_UpdateActors runs the program with it): state 0 waits for the
party leader (Map_IsLeaderStanding) inside its extent; state 1 waits 32 frames; state 2 shakes it
about its place for 32 frames (floorShakes), then makes it fall (state 8, scale 1, grey 128,
its altAnim) and requests the map's sound 14
================
*/
void Map_ActorCrumblingFloor( s32 n, fldActor_t *actor )
{
    fldPlace_t      *leader;
    s32             x;
    s32             z;
    s32             dx;
    s32             dz;

    leader = mainIface->gameState->leader;
    switch ( actor->stage ) {
    case 0:
        if ( !( actor->body.flags & BODYF_IN_VIEW ) || !Map_IsLeaderStanding() ) {
            return;
        }
        x = leader->body.x + leader->body.centreX;
        z = leader->body.z + leader->body.centreZ;
        dx = ABS( x - ( actor->body.x + actor->body.centreX ) );
        dz = ABS( z - ( actor->body.z + actor->body.centreZ ) );
        if ( dx <= actor->body.width / 2 && dz <= actor->body.depth / 2 ) {
            actor->timer = 1;
            actor->stage++;
            return;
        }
        break;
    case 1:
        if ( --actor->timer == 0 ) {
            actor->timer = 32;
            actor->stage++;
            actor->body.fracX = actor->body.x;
            actor->body.fracZ = actor->body.z;
            return;
        }
        break;
    case 2:
        if ( --actor->timer == 0 ) {
            actor->state = 8;
            actor->fallScaleX = 0x1000;
            actor->fallScaleY = 0x1000;
            actor->timer = 60;
            actor->anim.r = actor->anim.g = actor->anim.b = 0x80;
            actor->fallBehind = 0;
            actor->body.flags |= BODYF_FADE_OUT_BLEND | BODYF_FALLING;
            actor->anim.flags |= 0x1000;
            actor->anim.resId = actor->def->altAnim / 100 + 400;
            actor->anim.entry = actor->def->altAnim % 100;
            mainIface->requests = MAPREQ_SOUND | SND_MAP | 0xE;
            return;
        }
        actor->body.x = actor->body.fracX + floorShakes[32 - actor->timer];
        break;
    }
}

/*
================
Map_StartTopShade

Start handler: takes the first free record for handler n, with unk_0, its three colour levels
workC..workE and workB cleared, and sets up both buffers' semi-transparent quad and its draw
mode (as cdstg002's Map_StartTopShade)
================
*/
void Map_StartTopShade( s32 n )
{
    progRec_t *rec;
    POLY_G4 *poly;
    s32 i;
    s32 buf;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = NULL;
            rec->workC = 0;
            rec->workD = 0;
            rec->workE = 0;
            rec->workB = 0;
            // RULE-EXCEPTION: R31, setPolyG4 and setSemiTrans( poly, 1 ) store the length alone
            // (sb) and the code twice; retail writes the whole tag word, length 8 and no link,
            // and code 0x3A once
            for ( buf = 0; buf < 2; buf++ ) {
                poly = &topShades[buf];
                poly->tag = 8 << 24;
                setcode( poly, 0x3A );
                setStgDrawMode( &topShadeModes[buf], 0, 1, getTPage( 0, 2, 0, 0 ) );
            }
            return;
        }
    }
}

/*
================
Map_StepTopShade

Step handler of Map_StartTopShade's record: draws its quad over the whole screen, the top corners
at the colour (workC, workD, workE) / 16 and the bottom ones black, into entry 1 of the fourth
ordering table; for 64 frames the three levels go up by 22 a frame (as cdstg002's
Map_StepTopShade)
================
*/
void Map_StepTopShade( progRec_t *rec, mapOts_t *arg, s32 buf )
{
    u_long  *ot;
    POLY_G4 *poly;
    s32     x;
    s32     y;
    s32     time;
    s32     r;
    s32     g;
    s32     b;

    poly = &topShades[buf];
    ot = &arg->ot[3][1];
    x = mainIface->settings->screenX;
    y = mainIface->settings->screenY;
    time = rec->workB;
    r = rec->workC / 16;
    g = rec->workD / 16;
    b = rec->workE / 16;
    setRGB0( poly, r, g, b );
    setRGB1( poly, r, g, b );
    setRGB2( poly, 0, 0, 0 );
    setRGB3( poly, 0, 0, 0 );
    setXY4( poly, x, y, x + 320, y, x, y + 240, x + 320, y + 240 );
    addPrim( ot, poly );
    addPrim( ot, &topShadeModes[buf] );
    if ( time < 64 ) {
        rec->workB++;
        rec->workC += 22;
        rec->workD += 22;
        rec->workE += 22;
    }
}

/*
================
Map_StartGreyMap

Start handler: takes the first free record for handler n, without an animation and with workB
cleared
================
*/
void Map_StartGreyMap( s32 n )
{
    progRec_t   *rec;
    s32             i;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->workB = 0;
            rec->anim = NULL;
            return;
        }
    }
}

/*
================
Map_StepGreyMap

Fades the map's colour tables towards grey, a quarter of a step a frame, the record's workB
counting 0..60; once the effect is turned off (id < 0) it fades them back and ends
================
*/
void Map_StepGreyMap( progRec_t *rec )
{
    u16 *src;
    u16 *dst;
    s32 done;
    s32 step;
    s32 loaded;
    s32 i;
    s32 k;
    s32 n;
    s32 r;
    s32 g;
    s32 b;
    s32 grey;

    done = 0;
    if ( rec->id < 0 ) {
        if ( rec->workB > 0 ) {
            rec->workB--;
        }
        if ( rec->workB == 0 ) {
            done = 1;
            rec->id = 0;
        }
    } else {
        if ( rec->workB < 60 ) {
            rec->workB++;
        }
        if ( rec->workB == 60 ) {
            done = 1;
        }
    }
    step = rec->workB >> 2;
    if ( done ) {
        return;
    }
    loaded = 0;
    for ( i = 0; i < 18; i++ ) {
        if ( mainIface->map->images->recs[i].clut.x < 0 ) {
            continue;
        }
        n = mainIface->map->images->recs[i].clut.w * mainIface->map->images->recs[i].clut.h;
        dst = greyClut;
        src = &CDSTG_MAP_CLUTS[loaded * 256];
        for ( k = 0; k < n; k++ ) {
            r = *src & 0x1F;
            g = ( *src >> 5 ) & 0x1F;
            b = ( *src >> 10 ) & 0x1F;
            grey = ( r + g + b ) / 3;
            if ( r > grey ) {
                r -= step;
                if ( r < grey ) {
                    r = grey;
                }
            }
            if ( r < grey ) {
                r += step;
                if ( r > grey ) {
                    r = grey;
                }
            }
            if ( g > grey ) {
                g -= step;
                if ( g < grey ) {
                    g = grey;
                }
            }
            if ( g < grey ) {
                g += step;
                if ( g > grey ) {
                    g = grey;
                }
            }
            if ( b > grey ) {
                b -= step;
                if ( b < grey ) {
                    b = grey;
                }
            }
            if ( b < grey ) {
                b += step;
                if ( b > grey ) {
                    b = grey;
                }
            }
            *dst++ = r | g << 5 | b << 10 | ( *src++ & 0x8000 );
        }
        mainIface->LoadImage( &mainIface->map->images->recs[i].clut, (u_long *)greyClut );
        mainIface->DrawSync( 0 );
        loaded++;
    }
}

// the program's effects, by number (cdstg.h)
mapHandler_t mapHandlers[6] = {
    { Map_StartWaveStrips, Map_StepWaveStrips },
    { NULL, Map_ActorLungeDown },
    { NULL, Map_ActorFloorTrap },
    { NULL, Map_ActorCrumblingFloor },
    { Map_StartTopShade, Map_StepTopShade },
    { Map_StartGreyMap, Map_StepGreyMap },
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

/*
================
Map_IsNameRight

1 when the string of script variable 0 is the one rightName points at ("Emiko"), else 0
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
Map_IsNameRightVar9

1 when the string of script variable 9 is the one rightName points at ("Emiko"), else 0 (as
Map_IsNameRight)
================
*/
s32 Map_IsNameRightVar9( void )
{
    char    *a;
    char    *b;
    s32     len;
    s32     i;

    // RULE-EXCEPTION: R30, i is the first string's length as well: retail keeps both in one
    // register, and a length of its own moves it
    a = mainIface->script->vars[9].str;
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
    a = mainIface->script->vars[9].str;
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
Map_PushTouchedActor

For a script, when the P-Glove (TOOL_P_GLOVE) hits an actor: the actor the leader touches is
pushed off (ACTF_PUSHED) the way the player faces
================
*/
void Map_PushTouchedActor( void )
{
    fldActor_t *actor;

    actor = &mainIface->actors[mainIface->gameState->leader->touched - 1];
    actor->timer = -1;
    actor->flags |= ACTF_PUSHED;
    actor->body.dir = mainIface->gameState->player->dir;
}

/*
================
Map_PlaceJack

For a script: puts Jack (character 1) at a place on map 0, facing down
================
*/
void Map_PlaceJack( void )
{
    mainIface->gameState->charMaps[1] = 0;
    mainIface->gameState->places[1].body.x = 0x318;
    mainIface->gameState->places[1].body.z = 0x320;
    mainIface->gameState->places[1].body.dir = 0xC;
}

/*
================
Map_ToggleActorsHeld

For a script: lets the actors stand still, or move again (RUNF_ACTORS_HELD)
================
*/
void Map_ToggleActorsHeld( void )
{
    mainIface->requests = MAPREQ_TOGGLE_RUNF | RUNF_ACTORS_HELD;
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
