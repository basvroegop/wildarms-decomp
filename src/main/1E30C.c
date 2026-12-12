// 1E30C.c -- the VRAM transfer queue and the animated map tiles and colours; placeholder unit
// name (R7; boundary evidence in reports/units.md)
// Also linked into OPENING.EXE (reports/units.md, section 9).

#include "common.h"
#include "main/main.h"

// .sdata
s32     D_800D25E8 = 0;

// .sbss commons: defined here, so this unit reaches them through $gp
s16 D_800D2D58;
s32 D_800D2E58;

/*
================
func_8002EF2C

Empties the queue func_8002EFC0 runs
================
*/
void func_8002EF2C( void )
{
    s32 i;

    for ( i = 31; i >= 0; i-- ) {
        D_8011FE38[i] = NULL;
    }
    D_800D2E58 = 0;
}

#ifdef NON_MATCHING
/*
================
func_8002EF54

Queues one entry for func_8002EFC0: its kind and flags, its rect and its data. Register wall:
retail keeps the count in $v0 and the offsets in $v1, this keeps them the other way round
Sweep 2 (2026-12-02): the count increment in the last index (D_8011FE38[D_800D2E58++]) and setRECT
for the rectangle: worse (965..2605 against 70)
Lane 78: a local index (flat, 11 words); flags and data stored first 20; D_8011FE38[D_800D2E58++] 21
================
*/
void func_8002EF54( s32 flags, s32 x, s32 y, s32 w, s32 h, char *data )
{
    D_8012CDD0[D_800D2E58].x = x;
    D_8012CDD0[D_800D2E58].y = y;
    D_8012CDD0[D_800D2E58].w = w;
    D_8012CDD0[D_800D2E58].h = h;
    D_8011FDA0[D_800D2E58] = flags;
    D_8011FE38[D_800D2E58] = data;
    D_800D2E58++;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/1E30C", func_8002EF54);
#endif

/*
================
func_8002EFC0

Runs the queued entries (func_8002EF54) by kind: 0 LoadImage, 1 func_80064C44, 2 MoveImage from
the packed position in data, 3 func_800542C0 with the text in data; each entry run is emptied
================
*/
void func_8002EFC0( void )
{
    s32 i;

    for ( i = 0; i < D_800D2E58; i++ ) {
        if ( D_8011FE38[i] == NULL ) {
            continue;
        }
        switch ( D_8011FDA0[i] & 0xF ) {
        case 0:
            LoadImage( &D_8012CDD0[i], D_8011FE38[i] );
            D_8011FE38[i] = NULL;
            break;
        case 1:
            func_80064C44( &D_8012CDD0[i], D_8011FE38[i] );
            D_8011FE38[i] = NULL;
            break;
        case 2:
            MoveImage( &D_8012CDD0[i], (s32)D_8011FE38[i] & 0xFFFF, (s32)D_8011FE38[i] >> 16 );
            D_8011FE38[i] = NULL;
            break;
        case 3:
            func_800542C0( D_8011FE38[i], D_8012CDD0[i].x, D_8012CDD0[i].y, D_8012CDD0[i].w,
                           D_8012CDD0[i].h, D_8011FDA0[i] >> 4 );
            D_8011FE38[i] = NULL;
            break;
        }
    }
}

/*
================
func_8002F130

Copies tile src of layer rec over tile dst: the tile record, and its word in each of the
D_8012D108.unk_28->unk_1 rows of unk_28
================
*/
// RULE-EXCEPTION: R25, a K&R definition of the declaration without a parameter list (1E30C.h)
void func_8002F130( rec, dst, src )
    unk80120280_t *rec;
    s16 dst;
    s16 src;
{
    unkTile_t   *tiles;
    u32         *words;
    unkTile_t   *from;
    unkTile_t   *to;
    u32         *row;
    u32         *srcRow;
    s32         j;

    tiles = rec->unk_24;
    words = rec->unk_28;
    to = &tiles[dst];
    from = &tiles[src];
    to->unk_0 = from->unk_0;
    to->unk_1 = from->unk_1;
    to->unk_2 = from->unk_2;
    to->unk_4 = from->unk_4;
    to->unk_6 = from->unk_6;
    row = &words[dst];
    srcRow = &words[src];
    for ( j = 0; j < D_8012D108.unk_28->unk_1; j++ ) {
        row[rec->unk_1C * j] = srcRow[rec->unk_1C * j];
    }
}

/*
================
func_8002F200

Shows the current frame of animated tile i on layer rec
================
*/
void func_8002F200( unk80120280_t *rec, s32 i )
{
    s32 frame;

    frame = D_80104B08[i];
    func_8002F130( rec, D_80104648[i]->unk_2, ( D_80104648[i]->unk_6 + frame )->unk_0 );
}

/*
================
func_8002F250

Finds the map's animated tiles (D_8012D108.unk_34, up to 64, ended by 0xFFFF) and resets them
================
*/
void func_8002F250( void )
{
    s32 i;

    D_800D2D58 = 0;
    for ( i = 0; i < 64; i++ ) {
        if ( D_8012D108.unk_34[i] == 0xFFFF ) {
            break;
        }
        // the offsets are bytes from the start of the map data
        D_80104648[i] = (unkTileAnim_t *)( (u8 *)D_8012D108.unk_24 + D_8012D108.unk_34[i] );
        D_800F7EE8[i] = D_80104648[i]->unk_0;
        D_80104B08[i] = -1;
        D_80104A88[i] = 0;
        D_800D2D58++;
    }
}

/*
================
func_8002F2F4
================
*/
void func_8002F2F4( s32 i, s32 state )
{
    D_800F7EE8[i] = state;
    D_80104B08[i] = -1;
    D_80104A88[i] = 0;
}

/*
================
func_8002F328

Returns 1 if any of the first D_800D2D58 entries of D_800F7EE8 equals 2
================
*/
s32 func_8002F328( void )
{
    s32 i;
    s32 found = 0;

    for ( i = 0; i < D_800D2D58; i++ ) {
        if ( D_800F7EE8[i] == 2 ) {
            found = 1;
            break;
        }
    }
    return found;
}

/*
================
func_8002F388

While D_800D2C50 has bit 1, 2 or 29 set: queues a MoveImage of the 8x16 cell D_800D25E8 / 2
(eight to a row from VRAM (0x340, 0x1E0)) to (0x340, 0x1D0), then steps D_800D25E8 by the frame
step, modulo 32
================
*/
void func_8002F388( void )
{
    s32 cell;

    if ( D_800D2C50 & 0x20000006 ) {
        cell = ( D_800D25E8 & 0x1F ) >> 1;
        func_8002EF54( 2, ( cell % 8 ) * 8 + 0x340, ( cell / 8 ) * 16 + 0x1E0, 8, 16,
                       (char *)( ( 0x1D0 << 16 ) | 0x340 ) );
        D_800D25E8 = ( D_800D25E8 + D_800D300C ) & 0x1F;
    }
}

/*
================
func_8002F42C

Steps the animated tiles of the view's layer, unless D_800D2C50 has bit 2 or 30 set: a tile
whose frame time runs out shows its next frame (state 2 plays once); redraws if any changed
================
*/
void func_8002F42C( void )
{
    // EU (cdk) keeps the same 8 bytes (make eucheck: source); one RECT, a type the tile and
    // colour animations of this unit use. R36: declared, unused
    RECT            rect;
    unk80120280_t   *layer;
    s32             i;
    s32             shown;

    if ( D_800D2C50 & 0x40000004 ) {
        return;
    }
    shown = 0;
    layer = D_80133DD8.unk_410->unk_24;
    for ( i = 0; i < D_800D2D58; i++ ) {
        if ( D_800F7EE8[i] == 0 ) {
            continue;
        }
        if ( D_80104A88[i] == 0 ) {
            D_80104B08[i]++;
            if ( D_80104B08[i] == D_80104648[i]->unk_4 ) {
                D_80104B08[i] = 0;
                if ( D_800F7EE8[i] == 2 ) {
                    D_800F7EE8[i] = 0;
                }
            }
            if ( D_800F7EE8[i] != 0 ) {
                shown++;
                D_80104A88[i] = ( D_80104648[i]->unk_6 + D_80104B08[i] )->unk_2;
                func_8002F200( layer, i );
            }
        }
        if ( D_80104A88[i] != 0 ) {
            D_80104A88[i]--;
        }
    }
    if ( shown ) {
        func_80026980( 3 );
    }
}

/*
================
func_8002F5D0

Clears bit 0x80 of record i's flags when set is nonzero, sets it otherwise
================
*/
void func_8002F5D0( s32 i, s32 set )
{
    if ( set ) {
        D_8012FA58[i].unk_0 &= 0x7F;
    } else {
        D_8012FA58[i].unk_0 |= 0x80;
    }
}

/*
================
func_8002F644

Counts the entry's timer down by the frame step; at its end steps to the next frame. Returns 1
when the frames wrapped
================
*/
s32 func_8002F644( unk8012FA58Entry_t *e )
{
    s32 wrapped;

    e->unk_6 -= D_800D300C;
    wrapped = 0;
    if ( e->unk_6 <= 0 || e->unk_8 < 0 ) {
        e->unk_8++;
        if ( e->unk_8 == e->unk_5 ) {
            e->unk_8 = 0;
            wrapped = 1;
        }
        e->unk_4 = e->unk_0[0];
        e->unk_5 = e->unk_0[1];
        e->unk_6 = e->unk_0[2 + e->unk_8 * 3];
    }
    return wrapped;
}

/*
================
func_8002F6E8

Takes the first free D_8012FA58 record for the colours at (x, y, w, h) in VRAM and the frame
lists in data (a count, then each list); reads the colours in and returns the record, or -1
================
*/
s32 func_8002F6E8( u8 *data, s16 x, s16 y, s16 w, s16 h )
{
    unk8012FA58_t       *rec;
    unk8012FA58Entry_t  *e;
    s32                 i;
    s32                 j;
    s32                 n;
    s32                 ret;
    RECT                *rect;

    ret = -1;
    rec = D_8012FA58;
    for ( i = 0; i < 8; i++, rec++ ) {
        if ( rec->unk_0 & 0x1 ) {
            continue;
        }
        rec->unk_0 = ( D_800D2C50 & 0x40000000 ) ? 5 : 3;
        e = rec->unk_20C;
        rect = &rec->unk_4;
        setRECT( rect, x, y, w, h );
        n = *data++;
        for ( j = 0; j < n; j++, e++ ) {
            if ( j >= 64 ) {
                break;
            }
            e->unk_0 = data;
            e->unk_6 = 1;
            e->unk_8 = -1;
            func_8002F644( e );
            data += e->unk_5 * 3 + 2;
        }
        StoreImage( rect, (u_long *)rec->unk_C );
        DrawSync( 0 );
        ret = i;
        break;
    }
    return ret;
}

/*
================
func_8002F844
================
*/
void func_8002F844( s32 i )
{
    if ( i >= 0 ) {
        D_8012FA58[i].unk_0 = 0;
    }
}

/*
================
func_8002F878

Loads the map's four extra images (resources 300..303, when present) to their VRAM rects
D_8012D108.unk_38->unk_124
================
*/
void func_8002F878( void )
{
    RECT    *rect;
    s32     i;
    u8      *data;

    for ( i = 0; i < 4; i++ ) {
        data = func_80025208( i + 300 );
        if ( data != NULL ) {
            rect = &D_8012D108.unk_38->unk_124[i];
            func_8002F6E8( data, rect->x, rect->y, rect->w, rect->h );
        }
    }
}

/*
================
func_8002F8F4
================
*/
void func_8002F8F4( void )
{
    unk8012FA58_t       *rec;
    unk8012FA58Entry_t  *e;
    s32                 i;
    s32                 j;

    rec = D_8012FA58;
    for ( i = 0; i < 8; i++, rec++ ) {
        rec->unk_0 = 0;
        e = rec->unk_20C;
        for ( j = 0; j < 64; j++, e++ ) {
            e->unk_0 = NULL;
        }
    }
}

/*
================
func_8002F934

Steps the frame lists of every running D_8012FA58 record that is not held, writes each list's
colour of the frame into the record's colours and queues them for VRAM (func_8002EF54)
================
*/
void func_8002F934( void )
{
    unk8012FA58_t       *rec;
    unk8012FA58Entry_t  *e;
    RECT                *rect;
    u8                  *frame;
    u8                  *col;
    s32                 run;
    s32                 i;
    s32                 j;

    run = 2;
    if ( D_800D2C50 & 0x40000000 ) {
        run = 4;
    }
    rec = D_8012FA58;
    for ( i = 0; i < 8; i++, rec++ ) {
        if ( rec->unk_0 == 0 || !( rec->unk_0 & run ) || ( rec->unk_0 & 0x80 ) ) {
            continue;
        }
        rect = &rec->unk_4;
        e = rec->unk_20C;
        for ( j = 0; j < 64; j++, e++ ) {
            if ( e->unk_0 == NULL ) {
                break;
            }
            frame = &e->unk_0[3 + e->unk_8 * 3];
            col = rec->unk_C[e->unk_4 % rect->w];
            col[0] = frame[0];
            col[1] = frame[1];
            func_8002F644( e );
        }
        if ( j != 0 ) {
            func_8002EF54( 0, rect->x, rect->y, rect->w, rect->h, (char *)rec->unk_C );
        }
    }
}
