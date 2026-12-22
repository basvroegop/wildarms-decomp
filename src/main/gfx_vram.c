// gfx_vram.c -- the VRAM transfer queue, the animated tiles of the map, the pattern of the cursor
// and the animated colours
// Also linked into OPENING.EXE (reports/units.md, section 9).
// Starts at file offset 0x1E30C of WILDARMS.EXE (its place in the other programs: their
// config/*.yaml), formerly 1E30C.c; the file name is invented (R7).

#include "common.h"
#include "main/main.h"

// .sdata
s32     cursorPatternStep = 0;

// .sbss commons: defined here, so this unit reaches them through $gp
s16 tileAnimCount;
s32 vramQueueCount;

/* ===== The VRAM queue ===== */

/*
================
Gfx_ClearVramQueue

Empties the queue Gfx_RunVramQueue runs
================
*/
void Gfx_ClearVramQueue( void )
{
    s32 i;

    for ( i = VRAMQ_SIZE - 1; i >= 0; i-- ) {
        vramQueueData[i] = NULL;
    }
    vramQueueCount = 0;
}

/*
================
Gfx_QueueVram

Queues one entry for Gfx_RunVramQueue: its kind and flags, its rect and its data. Returns the new
entry count; no caller reads it, but retail leaves it in $v0 at the exit (US and EU), and only
the return ties the count to $v0 (a void function gives the count $v1)
================
*/
s32 Gfx_QueueVram( s32 flags, s32 x, s32 y, s32 w, s32 h, char *data )
{
    vramQueueRects[vramQueueCount].x = x;
    vramQueueRects[vramQueueCount].y = y;
    vramQueueRects[vramQueueCount].w = w;
    vramQueueRects[vramQueueCount].h = h;
    vramQueueKinds[vramQueueCount] = flags;
    vramQueueData[vramQueueCount] = data;
    return ++vramQueueCount;
}

/*
================
Gfx_RunVramQueue

Runs the queued entries (Gfx_QueueVram) by kind (VRAMQ_*): LoadImage, Sys_LzLoadSmallImage,
MoveImage to the packed position in data, Menu_LoadText with the text in data; each entry run
is emptied
================
*/
void Gfx_RunVramQueue( void )
{
    s32 i;

    for ( i = 0; i < vramQueueCount; i++ ) {
        if ( vramQueueData[i] == NULL ) {
            continue;
        }
        switch ( vramQueueKinds[i] & VRAMQ_KIND ) {
        case VRAMQ_LOAD:
            LoadImage( &vramQueueRects[i], vramQueueData[i] );
            vramQueueData[i] = NULL;
            break;
        case VRAMQ_LZ:
            Sys_LzLoadSmallImage( &vramQueueRects[i], vramQueueData[i] );
            vramQueueData[i] = NULL;
            break;
        case VRAMQ_MOVE:
            MoveImage( &vramQueueRects[i], (s32)vramQueueData[i] & 0xFFFF,
                       (s32)vramQueueData[i] >> 16 );
            vramQueueData[i] = NULL;
            break;
        case VRAMQ_TEXT:
            Menu_LoadText( vramQueueData[i], vramQueueRects[i].x, vramQueueRects[i].y,
                           vramQueueRects[i].w, vramQueueRects[i].h, vramQueueKinds[i] >> 4 );
            vramQueueData[i] = NULL;
            break;
        }
    }
}

/* ===== The animated tiles and the cursor's pattern ===== */

/*
================
Fld_CopyTile

Copies tile src of layer rec over tile dst: the tile record, and its word in each of the
fldMap.header->attrRows height levels of attrs
================
*/
// RULE-EXCEPTION: R25, a K&R definition of the declaration without a parameter list (gfx_vram.h)
void Fld_CopyTile( rec, dst, src )
    fldLayer_t *rec;
    s16 dst;
    s16 src;
{
    fldTile_t   *tiles;
    u32         *words;
    fldTile_t   *from;
    fldTile_t   *to;
    u32         *row;
    u32         *srcRow;
    s32         j;

    tiles = rec->tiles;
    words = rec->attrs;
    to = &tiles[dst];
    from = &tiles[src];
    to->u = from->u;
    to->v = from->v;
    to->clut = from->clut;
    to->tpage = from->tpage;
    to->upper = from->upper;
    row = &words[dst];
    srcRow = &words[src];
    for ( j = 0; j < fldMap.header->attrRows; j++ ) {
        row[rec->tileCount * j] = srcRow[rec->tileCount * j];
    }
}

/*
================
Fld_ShowTileFrame

Copies the tile of animated tile i's current frame over the tile it animates, on layer rec
================
*/
void Fld_ShowTileFrame( fldLayer_t *rec, s32 i )
{
    s32 frame;

    frame = tileAnimFrames[i];
    Fld_CopyTile( rec, tileAnims[i]->tile, ( tileAnims[i]->frames + frame )->tile );
}

/*
================
Fld_InitTileAnims

Finds the map's animated tiles (fldMap.tileAnims, up to 64, ended by 0xFFFF) and puts each in its
starting state, before its first frame
================
*/
void Fld_InitTileAnims( void )
{
    s32 i;

    tileAnimCount = 0;
    for ( i = 0; i < MAX_TILEANIMS; i++ ) {
        if ( fldMap.tileAnims[i] == 0xFFFF ) {
            break;
        }
        // the offsets are bytes from the start of the map data
        tileAnims[i] = (tileAnim_t *)( (u8 *)fldMap.base + fldMap.tileAnims[i] );
        tileAnimStates[i] = tileAnims[i]->state;
        tileAnimFrames[i] = -1;
        tileAnimTimes[i] = 0;
        tileAnimCount++;
    }
}

/*
================
Fld_SetTileAnim

Puts animated tile i in a state (TILEANIM_*), before its first frame (Fld_ScrTiles)
================
*/
void Fld_SetTileAnim( s32 i, s32 state )
{
    tileAnimStates[i] = state;
    tileAnimFrames[i] = -1;
    tileAnimTimes[i] = 0;
}

/*
================
Fld_IsTileAnimRunning

Returns 1 while an animated tile plays once (Fld_ScrWait's -8 waits for it to end)
================
*/
s32 Fld_IsTileAnimRunning( void )
{
    s32 i;
    s32 found = 0;

    for ( i = 0; i < tileAnimCount; i++ ) {
        if ( tileAnimStates[i] == TILEANIM_ONCE ) {
            found = 1;
            break;
        }
    }
    return found;
}

/*
================
Menu_StepCursorPattern

While windows are in use (runFlags: a text box, a script or a menu): queues a move of the
pattern's next cell (16 of 32x16 at 4 bits, eight to a row from (0x340, 0x1E0)) to (0x340, 0x1D0),
the texture window that the cursor's bar repeats (menuCursorPrims_t), a new cell every two frames
================
*/
void Menu_StepCursorPattern( void )
{
    s32 cell;

    if ( runFlags & ( RUNF_SCREEN | RUNF_MENU | RUNF_SCRIPT ) ) {
        cell = ( cursorPatternStep & 0x1F ) >> 1;
        Gfx_QueueVram( VRAMQ_MOVE, ( cell % 8 ) * 8 + 0x340, ( cell / 8 ) * 16 + 0x1E0, 8, 16,
                       (char *)( ( 0x1D0 << 16 ) | 0x340 ) );
        cursorPatternStep = ( cursorPatternStep + frameStep ) & 0x1F;
    }
}

/*
================
Fld_StepTileAnims

Steps the animated tiles on the player's layer, but not while a menu is open or in a battle: a
tile whose frame time runs out shows its next frame (TILEANIM_ONCE: goes off after the last).
Redraws the layers if any changed
================
*/
void Fld_StepTileAnims( void )
{
    // EU (cdk) keeps the same 8 bytes (make eucheck: source); one RECT, a type the tile and
    // colour animations of this unit use. R36: declared, unused
    RECT            rect;
    fldLayer_t      *layer;
    s32             i;
    s32             shown;

    if ( runFlags & ( RUNF_BATTLE | RUNF_MENU ) ) {
        return;
    }
    shown = 0;
    layer = gameState.player->layer;
    for ( i = 0; i < tileAnimCount; i++ ) {
        if ( tileAnimStates[i] == TILEANIM_OFF ) {
            continue;
        }
        if ( tileAnimTimes[i] == 0 ) {
            tileAnimFrames[i]++;
            if ( tileAnimFrames[i] == tileAnims[i]->count ) {
                tileAnimFrames[i] = 0;
                if ( tileAnimStates[i] == TILEANIM_ONCE ) {
                    tileAnimStates[i] = TILEANIM_OFF;
                }
            }
            if ( tileAnimStates[i] != TILEANIM_OFF ) {
                shown++;
                tileAnimTimes[i] = ( tileAnims[i]->frames + tileAnimFrames[i] )->time;
                Fld_ShowTileFrame( layer, i );
            }
        }
        if ( tileAnimTimes[i] != 0 ) {
            tileAnimTimes[i]--;
        }
    }
    if ( shown ) {
        Fld_RedrawLayers( 3 );
    }
}

/* ===== The animated colours ===== */

/*
================
Gfx_EnableClutAnim

Lets animated colour table i run (set nonzero) or stand still (Fld_ScrAnimTile)
================
*/
void Gfx_EnableClutAnim( s32 i, s32 set )
{
    if ( set ) {
        clutAnims[i].flags &= ~CLUTF_HELD;
    } else {
        clutAnims[i].flags |= CLUTF_HELD;
    }
}

/*
================
Gfx_StepColourAnim

Counts the animated colour's timer down by the frame step; at its end steps to the next frame.
Returns 1 when the frames wrapped
================
*/
s32 Gfx_StepColourAnim( colourAnim_t *e )
{
    s32 wrapped;

    e->time -= frameStep;
    wrapped = 0;
    if ( e->time <= 0 || e->frame < 0 ) {
        e->frame++;
        if ( e->frame == e->count ) {
            e->frame = 0;
            wrapped = 1;
        }
        e->at = e->data[0];
        e->count = e->data[1];
        e->time = e->data[2 + e->frame * 3];
    }
    return wrapped;
}

/*
================
Gfx_StartClutAnim

Takes the first free clutAnims record for the colour table at (x, y, w, h) in VRAM and the
animated colours in data (a count, then each one's frames); reads the table in and returns the
record, or -1
================
*/
s32 Gfx_StartClutAnim( u8 *data, s16 x, s16 y, s16 w, s16 h )
{
    clutAnim_t       *rec;
    colourAnim_t  *e;
    s32                 i;
    s32                 j;
    s32                 n;
    s32                 ret;
    RECT                *rect;

    ret = -1;
    rec = clutAnims;
    for ( i = 0; i < MAX_CLUTANIMS; i++, rec++ ) {
        if ( rec->flags & CLUTF_USED ) {
            continue;
        }
        rec->flags = ( runFlags & RUNF_BATTLE ) ? CLUTF_USED | CLUTF_BATTLE
                                                : CLUTF_USED | CLUTF_FIELD;
        e = rec->colours;
        rect = &rec->rect;
        setRECT( rect, x, y, w, h );
        n = *data++;
        for ( j = 0; j < n; j++, e++ ) {
            if ( j >= MAX_COLOURANIMS ) {
                break;
            }
            e->data = data;
            e->time = 1;
            e->frame = -1;
            Gfx_StepColourAnim( e );
            data += e->count * 3 + 2;
        }
        StoreImage( rect, (u_long *)rec->clut );
        DrawSync( 0 );
        ret = i;
        break;
    }
    return ret;
}

/*
================
Gfx_StopClutAnim

Frees animated colour table i, unless it is -1
================
*/
void Gfx_StopClutAnim( s32 i )
{
    if ( i >= 0 ) {
        clutAnims[i].flags = 0;
    }
}

/*
================
Fld_StartClutAnims

Starts the map's colour animations (resources 300..303, when present) on the colours at
fldMap.images->animRects
================
*/
void Fld_StartClutAnims( void )
{
    RECT    *rect;
    s32     i;
    u8      *data;

    for ( i = 0; i < 4; i++ ) {
        data = Sys_GetResource( i + 300 );
        if ( data != NULL ) {
            rect = &fldMap.images->animRects[i];
            Gfx_StartClutAnim( data, rect->x, rect->y, rect->w, rect->h );
        }
    }
}

/*
================
Gfx_ClearClutAnims

Frees all animated colour tables
================
*/
void Gfx_ClearClutAnims( void )
{
    clutAnim_t       *rec;
    colourAnim_t  *e;
    s32                 i;
    s32                 j;

    rec = clutAnims;
    for ( i = 0; i < MAX_CLUTANIMS; i++, rec++ ) {
        rec->flags = 0;
        e = rec->colours;
        for ( j = 0; j < MAX_COLOURANIMS; j++, e++ ) {
            e->data = NULL;
        }
    }
}

/*
================
Gfx_StepClutAnims

Steps the animated colours of every record of the field (in a battle: of the battle) that is not
held, writes each one's colour of the frame into the table and queues the table for VRAM
================
*/
void Gfx_StepClutAnims( void )
{
    clutAnim_t       *rec;
    colourAnim_t  *e;
    RECT                *rect;
    u8                  *frame;
    u8                  *col;
    s32                 run;
    s32                 i;
    s32                 j;

    run = CLUTF_FIELD;
    if ( runFlags & RUNF_BATTLE ) {
        run = CLUTF_BATTLE;
    }
    rec = clutAnims;
    for ( i = 0; i < MAX_CLUTANIMS; i++, rec++ ) {
        if ( rec->flags == 0 || !( rec->flags & run ) || ( rec->flags & CLUTF_HELD ) ) {
            continue;
        }
        rect = &rec->rect;
        e = rec->colours;
        for ( j = 0; j < MAX_COLOURANIMS; j++, e++ ) {
            if ( e->data == NULL ) {
                break;
            }
            frame = &e->data[3 + e->frame * 3];
            col = rec->clut[e->at % rect->w];
            col[0] = frame[0];
            col[1] = frame[1];
            Gfx_StepColourAnim( e );
        }
        if ( j != 0 ) {
            Gfx_QueueVram( VRAMQ_LOAD, rect->x, rect->y, rect->w, rect->h, (char *)rec->clut );
        }
    }
}
