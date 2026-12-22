// CA10.c -- BIN\CDSTG.BIN entry 36, the program of map 36; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg036/CA10.h"

// the map data (main reads it through the descriptor at its start); the literals of the C
// functions follow it in .rodata
INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_8014F040);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_8014F088);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_8014F08C);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_8014F22C);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_8014F230);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_8014F248);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_8014F24C);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_8014F418);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_8014F41C);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_8014F550);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_8014F554);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_8014FBE0);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_8014FBE4);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_8014FC9C);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_801545F8);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_80154C94);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_80154C98);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_80154C9C);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_80154CA0);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_80154D34);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_80154D38);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_80154D74);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_80154D80);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_80154D9C);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_80154DB0);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_80154DBC);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_80154DD0);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_80154DD8);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_80154E10);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_80154E1C);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_80154E20);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_80154E38);

INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_80154E3C);

/*
================
func_8015BA10

Init handler: records that run handler 1 switch to handler n; else takes the first free record
for handler n, with its counters cleared and a random start line (0..236, a multiple of 4), and
sets up both buffers' 120 textured strips and their texture windows (cdstg059's
func_80154DC0 with handler 1, opaque)
================
*/
void func_8015BA10( s32 n )
{
    RECT            tw[2] = { { 0, 0, 128, 128 }, { 0, 0, 256, 256 } };
    progRec_t   *rec;
    POLY_FT4        *poly;
    s32             count;
    s32             i;
    s32             buf;

    count = 0;
    for ( i = 0; i < 32; i++ ) {
        if ( D_80160018[i].id == 1 ) {
            D_80160018[i].id = n;
            count++;
        }
    }
    if ( count != 0 ) {
        return;
    }
    rec = D_80160018;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = NULL;
            rec->unk_1A = 0;
            rec->unk_1C = 0;
            rec->unk_18 = 0;
            rec->unk_1E = ABS( mainIface->rand() ) % 240 & ~3;
            // RULE-EXCEPTION: R31, setPolyFT4 and setShadeTex store the length alone (sb) and the
            // code twice; retail writes the whole tag word, length 9 and no link, and code 0x2D
            // once
            for ( buf = 0; buf < 2; buf++ ) {
                // RULE-EXCEPTION: R30, count is the strips' counter as well: retail keeps both in
                // one register, as cdstg035's func_8015A884
                for ( count = 0; count < 120; count++ ) {
                    poly = &D_8015DA50[buf][count];
                    poly->tag = 9 << 24;
                    setcode( poly, 0x2D );
                    poly->tpage = getTPage( 0, 1, 512, 0 );
                    poly->clut = getClut( 0, 483 );
                }
                setStgTexWindow( &D_8015FFD0[buf][0], &tw[0] );
                setStgTexWindow( &D_8015FFD0[buf][1], &tw[1] );
            }
            return;
        }
    }
}

// the word D_8015D81C points at ("Emiko"); its .data is still asm
INCLUDE_RODATA("asm/cdstg036/nonmatchings/CA10", D_8015BA08);

INCLUDE_ASM("asm/cdstg036/nonmatchings/CA10", func_8015BD1C);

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
func_8015C1D0
================
*/
s32 func_8015C1D0( void )
{
    gameState_t *game;
    s32 result;

    game = mainIface->gameState;
    result = 0;
    if ( ( game->leader->body.flags & ( BODYF_IN_VIEW | BODYF_FALLING ) ) == BODYF_IN_VIEW ) {
        result = game->player->unk_7C == 0;
    }
    return result;
}

/*
================
func_8015C21C

Behaviour of an actor: cdstg050's func_8015B0C4, waiting for the party leader within its half
width only (any z), with main's flags 0x1040004
================
*/
void func_8015C21C( s32 n, fldActor_t *actor )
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
        if ( ( actor->body.flags & BODYF_IN_VIEW ) && func_8015C1D0() ) {
            x = leader->body.x + leader->body.centreX;
            dx = ABS( x - ( actor->body.x + actor->body.centreX ) );
            if ( dx <= actor->body.width / 2 ) {
                mainIface->requests = MAPREQ_SOUND | SND_MAP | 0x4;
                actor->timer = 12;
                actor->unk_9C = 0;
                actor->stage++;
                actor->body.fracZ = actor->body.z;
            }
        }
        break;
    case 1:
        actor->unk_9C += 6;
        actor->body.z = actor->body.fracZ + actor->unk_9C;
        if ( --actor->timer == 0 ) {
            actor->timer = 30;
            actor->stage++;
        }
        break;
    case 2:
        actor->body.z = actor->body.fracZ + actor->unk_9C;
        if ( --actor->timer == 0 ) {
            actor->timer = 24;
            actor->stage++;
        }
        break;
    case 3:
        actor->unk_9C -= 3;
        actor->body.z = actor->body.fracZ + actor->unk_9C;
        if ( --actor->timer == 0 ) {
            actor->stage = 0;
        }
        break;
    }
    if ( ( actor->body.flags & BODYF_IN_VIEW ) && func_8015C1D0() ) {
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
func_8015C4DC

Behaviour of an actor: cdstg050's func_8015ABA0 with main's flags 0x1040011 and entry 21 of
resource 402 in state 3. argv is the actor (main's Fld_UpdateActors runs the program with it);
retail keeps both the argument and the typed local in registers (a copy at the start), which
the cast to a local gives
================
*/
void func_8015C4DC( s32 n, char **argv )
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
        if ( !( actor->body.flags & BODYF_IN_VIEW ) || !func_8015C1D0() ) {
            return;
        }
        x = leader->body.x + leader->body.centreX;
        z = leader->body.z + leader->body.centreZ;
        dx = ABS( x - ( actor->body.x + actor->body.centreX ) );
        dz = ABS( z - ( actor->body.z + actor->body.centreZ ) );
        if ( dx <= actor->body.width / 2 && dz <= actor->body.depth / 2 ) {
            actor->timer = 30;
            actor->unk_9C = 0;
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
                if ( func_8015C1D0() ) {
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
func_8015CA00

Behaviour of an actor (main's Fld_UpdateActors runs the program with it): state 0 waits for the
party leader (func_8015C1D0) inside its extent; state 1 waits 32 frames; state 2 shakes it
about its place for 32 frames (D_8015D7CC), then makes it fall (state 8, scale 1, grey 128,
animation resource 400 + unk_6 / 100) and sets main's flags 0x104000E
================
*/
void func_8015CA00( s32 n, fldActor_t *actor )
{
    fldPlace_t      *leader;
    s32             x;
    s32             z;
    s32             dx;
    s32             dz;

    leader = mainIface->gameState->leader;
    switch ( actor->stage ) {
    case 0:
        if ( !( actor->body.flags & BODYF_IN_VIEW ) || !func_8015C1D0() ) {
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
            actor->unk_84 = 0;
            actor->body.flags |= BODYF_FADE_OUT_BLEND | BODYF_FALLING;
            actor->anim.flags |= 0x1000;
            actor->anim.resId = actor->def->altAnim / 100 + 400;
            actor->anim.entry = actor->def->altAnim % 100;
            mainIface->requests = MAPREQ_SOUND | SND_MAP | 0xE;
            return;
        }
        actor->body.x = actor->body.fracX + D_8015D7CC[32 - actor->timer];
        break;
    }
}

/*
================
func_8015CCA4

Init handler: takes the first free record for handler n, with unk_0, its three colour levels
unk_14..unk_18 and unk_10 cleared, and sets up both buffers' semi-transparent quad and its draw
mode (as cdstg002's func_8015DB10)
================
*/
void func_8015CCA4( s32 n )
{
    progRec_t *rec;
    POLY_G4 *poly;
    s32 i;
    s32 buf;

    rec = D_80160018;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = NULL;
            rec->unk_14 = 0;
            rec->unk_16 = 0;
            rec->unk_18 = 0;
            rec->unk_10 = 0;
            // RULE-EXCEPTION: R31, setPolyG4 and setSemiTrans( poly, 1 ) store the length alone
            // (sb) and the code twice; retail writes the whole tag word, length 8 and no link,
            // and code 0x3A once
            for ( buf = 0; buf < 2; buf++ ) {
                poly = &D_80160A20[buf];
                poly->tag = 8 << 24;
                setcode( poly, 0x3A );
                setStgDrawMode( &D_80160000[buf], 0, 1, getTPage( 0, 2, 0, 0 ) );
            }
            return;
        }
    }
}

/*
================
func_8015CD54

Update handler of func_8015CCA4's record: draws its quad over the whole screen, the top corners
at the colour (unk_14, unk_16, unk_18) / 16 and the bottom ones black, into entry 1 of the
fourth ordering table; for 64 frames the three levels go up by 22 a frame (as cdstg002's
func_8015DBB8)
================
*/
void func_8015CD54( progRec_t *rec, unkStageArg_t *arg, s32 buf )
{
    u_long  *ot;
    POLY_G4 *poly;
    s32     x;
    s32     y;
    s32     time;
    s32     r;
    s32     g;
    s32     b;

    poly = &D_80160A20[buf];
    ot = &arg->unk_0[3][1];
    x = mainIface->settings->screenX;
    y = mainIface->settings->screenY;
    time = rec->unk_10;
    r = rec->unk_14 / 16;
    g = rec->unk_16 / 16;
    b = rec->unk_18 / 16;
    setRGB0( poly, r, g, b );
    setRGB1( poly, r, g, b );
    setRGB2( poly, 0, 0, 0 );
    setRGB3( poly, 0, 0, 0 );
    setXY4( poly, x, y, x + 320, y, x, y + 240, x + 320, y + 240 );
    addPrim( ot, poly );
    addPrim( ot, &D_80160000[buf] );
    if ( time < 64 ) {
        rec->unk_10++;
        rec->unk_14 += 22;
        rec->unk_16 += 22;
        rec->unk_18 += 22;
    }
}

/*
================
func_8015CEDC

Init handler: takes the first free record for handler n, without an animation and with unk_10
cleared
================
*/
void func_8015CEDC( s32 n )
{
    progRec_t   *rec;
    s32             i;

    rec = D_80160018;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->unk_10 = 0;
            rec->anim = NULL;
            return;
        }
    }
}

/*
================
func_8015CF28

Fades the map's colour tables toward grey and back: the record's unk_10 counts 0..60 (back to
0 and the record off when its unk_4 is negative); the colours move a quarter of it per step
================
*/
void func_8015CF28( progRec_t *rec )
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
        if ( rec->unk_10 > 0 ) {
            rec->unk_10--;
        }
        if ( rec->unk_10 == 0 ) {
            done = 1;
            rec->id = 0;
        }
    } else {
        if ( rec->unk_10 < 60 ) {
            rec->unk_10++;
        }
        if ( rec->unk_10 == 60 ) {
            done = 1;
        }
    }
    step = rec->unk_10 >> 2;
    if ( done ) {
        return;
    }
    loaded = 0;
    for ( i = 0; i < 18; i++ ) {
        if ( mainIface->map->images->recs[i].clut.x < 0 ) {
            continue;
        }
        n = mainIface->map->images->recs[i].clut.w * mainIface->map->images->recs[i].clut.h;
        dst = D_8015D850;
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
        mainIface->LoadImage( &mainIface->map->images->recs[i].clut, (u_long *)D_8015D850 );
        mainIface->DrawSync( 0 );
        loaded++;
    }
}

// the handlers main runs, by script argument
unkStageHandler_t D_8015D7EC[6] = {
    { func_8015BA10, func_8015BD1C },
    { NULL, func_8015C21C },
    { NULL, func_8015C4DC },
    { NULL, func_8015CA00 },
    { func_8015CCA4, func_8015CD54 },
    { func_8015CEDC, func_8015CF28 },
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
        D_8015D7EC[-argc - 1].unk_4( -argc, argv );
    } else if ( argc != 0 ) {
        D_8015D7EC[argc - 1].unk_0( argc );
    } else {
        rec = mainIface->rec;
        if ( rec->id != 0 ) {
            D_8015D7EC[ABS( rec->id ) - 1].unk_4( rec, argv, mainIface->buf );
        }
    }
}

/*
================
func_8015D2A0

1 when the string of script variable 0 is the one D_8015D81C points at ("Emiko"), else 0
================
*/
s32 func_8015D2A0( void )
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
    b = D_8015D81C;
    len = 0;
    while ( *b++ != '\0' ) {
        len++;
    }
    if ( i != len ) {
        return 0;
    }
    a = mainIface->script->vars[0].str;
    b = D_8015D81C;
    for ( i = 0; i < len; i++ ) {
        if ( *b++ != *a++ ) {
            break;
        }
    }
    return i >= len;
}

/*
================
func_8015D360

1 when the string of script variable 9 is the one D_8015D81C points at ("Emiko"), else 0 (as
func_8015D2A0)
================
*/
s32 func_8015D360( void )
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
    b = D_8015D81C;
    len = 0;
    while ( *b++ != '\0' ) {
        len++;
    }
    if ( i != len ) {
        return 0;
    }
    a = mainIface->script->vars[9].str;
    b = D_8015D81C;
    for ( i = 0; i < len; i++ ) {
        if ( *b++ != *a++ ) {
            break;
        }
    }
    return i >= len;
}

/*
================
func_8015D420

The actor the party leader touched: its timer to -1, flag 0x40000000 on, and the player's
direction
================
*/
void func_8015D420( void )
{
    fldActor_t *actor;

    actor = &mainIface->actors[mainIface->gameState->leader->touched - 1];
    actor->timer = -1;
    actor->flags |= ACTF_PUSHED;
    actor->body.dir = mainIface->gameState->player->dir;
}

/*
================
func_8015D48C
================
*/
void func_8015D48C( void )
{
    mainIface->gameState->charMaps[1] = 0;
    mainIface->gameState->places[1].body.x = 0x318;
    mainIface->gameState->places[1].body.z = 0x320;
    mainIface->gameState->places[1].body.dir = 0xC;
}

/*
================
func_8015D4CC
================
*/
void func_8015D4CC( void )
{
    mainIface->requests = MAPREQ_TOGGLE_RUNF | RUNF_ACTORS_HELD;
}

/*
================
func_8015D4E4

Per party character: unk_4 from unk_6 (unless flag 0x40 is set) and unk_8 from unk_A
================
*/
void func_8015D4E4( void )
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
