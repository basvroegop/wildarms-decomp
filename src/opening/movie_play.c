// movie_play.c -- the movies: the PsyQ movie sample's player (TUTO0.C) and the functions that main
// (title_main.c) runs it with
// Main's sys_init (the system start-up and shut-down) is linked right after it.
// Starts at file offset 0x5C98 of OPENING.EXE; split from title_main.c (formerly 3B9C.c) in lane
// 140; the cut is shown by EU's object layout (Rewind_Switch and vlcbuf0, statics of this part,
// follow title_main's commons), see reports/units.md, section 11; the file name is invented (R7).

#include "common.h"
#include <libsnd.h>
#include "opening/movie_play.h"

s32             StrWidth = 0;
s32             StrHeight = 0;

s32                 Rewind_Switch;  // this unit's own .sbss, still asm: a tentative definition so
                                    // far
u32                 movieEnd;       // .sbss common: this unit reaches it through $gp

/* ===== The movie player: the SDK sample's ===== */

/*
================
strSetDefDecEnv

Sets up dec to decode into the frames at x0,y0 and x1,y1 
================
*/
void strSetDefDecEnv( decEnv_t *dec, s32 x0, s32 y0, s32 x1, s32 y1 )
{
    dec->vlcbuf[0] = vlcbuf0;
    dec->vlcbuf[1] = vlcbuf1;
    dec->vlcid = 0;

    dec->imgbuf[0] = imgbuf0;
    dec->imgbuf[1] = imgbuf1;
    dec->imgid = 0;

    dec->rect[0].x = x0;
    dec->rect[0].y = y0;
    dec->rect[1].x = x1;
    dec->rect[1].y = y1;
    dec->rectid = 0;

    dec->slice.x = x0;
    dec->slice.y = y0;
    dec->slice.w = 16 * PPW;

    dec->isdone = 0;
}

/*
================
strKickCD

Seeks to loc and starts the stream 
================
*/
void strKickCD( CdlLOC *loc )
{
loop:
    while ( CdControl( CdlSetloc, (u_char *)loc, 0 ) == 0 ) {
    }
    if ( CdRead2( CdlModeStream | CdlModeSpeed | CdlModeRT ) == 0 ) {
        goto loop;
    }
}

/*
================
strInit

Sets up the MDEC and the stream and starts the CD at loc. The sample has no endframe: it gives
StSetStream the constant 0xffffffff
================
*/
void strInit( CdlLOC *loc, u_long endframe, void (*callback)() )
{
    DecDCTReset( 0 );
    DecDCToutCallback( callback );
    StSetRing( Ring_Buff, RING_SIZE );
    StSetStream( 1, 1, endframe, 0, 0 );
    strKickCD( loc );
}

/*
================
strCallback

The MDEC callback: takes the next slice, and moves the decoded one to VRAM
================
*/
void strCallback( void )
{
    RECT    snap_rect;
    int     id;

    if ( StCdIntrFlag ) {
        StCdInterrupt();
        StCdIntrFlag = 0;
    }

    id = dec.imgid;
    snap_rect = dec.slice;

    dec.imgid = dec.imgid ? 0 : 1;

    dec.slice.x += dec.slice.w;

    if ( dec.slice.x < dec.rect[dec.rectid].x
                              + dec.rect[dec.rectid].w ) {
        DecDCTout( (u_long *)dec.imgbuf[dec.imgid],
                   dec.slice.w * dec.slice.h / 2 );
    } else {
        dec.isdone = 1;

        dec.rectid = dec.rectid ? 0 : 1;
        dec.slice.x = dec.rect[dec.rectid].x;
        dec.slice.y = dec.rect[dec.rectid].y;
    }

    LoadImage( &snap_rect, (u_long *)dec.imgbuf[id] );
}

/*
================
strNextVlc

VLC-decodes the next frame of the stream
================
*/
void strNextVlc( decEnv_t *dec )
{
    int     cnt;
    u_long  *next;

    cnt = WAIT_TIME;
    while ( ( next = strNext( dec ) ) == 0 ) {
        if ( --cnt == 0 ) {
            return;
        }
    }

    dec->vlcid = dec->vlcid ? 0 : 1;

    DecDCTvlc( next, dec->vlcbuf[dec->vlcid] );

    StFreeRing( next );
}

/*
================
strNext

Takes the next frame of the stream from the ring buffer; NULL after the time-out
================
*/
u_long *strNext( decEnv_t *dec )
{
    u_long      *addr;
    StHEADER    *sector;
    int         cnt;

    cnt = WAIT_TIME;
    while ( StGetNext( (u_long **)&addr, (u_long **)&sector ) ) {
        if ( --cnt == 0 ) {
            return 0;
        }
    }

    if ( sector->frameCount >= movieEnd ) {
        Rewind_Switch = 1;
    }

    if ( StrWidth != sector->width || StrHeight != sector->height ) {
        RECT    rect;

        setRECT( &rect, 0, 0, 320 * PPW, 240 * 2 );
        ClearImage( &rect, 0, 0, 0 );

        StrWidth = sector->width;
        StrHeight = sector->height;
    }

    dec->rect[0].w = dec->rect[1].w = StrWidth * PPW;
    dec->rect[0].h = dec->rect[1].h = StrHeight;
    dec->slice.h = StrHeight;

    return addr;
}

/*
================
strSync

Waits for the frame to be decoded; after the time-out it moves on to the other frame
================
*/
void strSync( decEnv_t *dec, s32 mode )
{
    // volatile: the sample's delay loop, word for word (psyq/addons/cd/MOVIE/TUTO0.C:439)
    volatile u_long cnt;

    cnt = WAIT_TIME;
    while ( dec->isdone == 0 ) {
        if ( --cnt == 0 ) {
            dec->isdone = 1;
            dec->rectid = dec->rectid ? 0 : 1;
            dec->slice.x = dec->rect[dec->rectid].x;
            dec->slice.y = dec->rect[dec->rectid].y;
        }
    }
    dec->isdone = 0;
}

/*
================
func_8014596C

Empty; nothing calls it
================
*/
void func_8014596C( void )
{
}

/* ===== The movies ===== */

/*
================
Movie_Open

Starts movie id, which is at loc and ends at endframe; id picks its volume and its place on the
screen
================
*/
void Movie_Open( CdlLOC *loc, u32 endframe, s32 id )
{
    switch ( id ) {
    case MOVIE_DEMO:
        SsSetSerialVol( SS_SERIAL_A, 100, 100 );
        strSetDefDecEnv( &dec, 36, 32, 36, 272 );
        break;
    case MOVIE_OPENING:
        SsSetSerialVol( SS_SERIAL_A, 110, 110 );
        strSetDefDecEnv( &dec, 0, 24, 0, 264 );
        break;
    case MOVIE_ENDING:
        SsSetSerialVol( SS_SERIAL_A, 100, 100 );
        strSetDefDecEnv( &dec, 0, 0, 0, 240 );
        break;
    }
    strInit( loc, 0x0FFFFFFF, strCallback );
    Rewind_Switch = 0;
    movieEnd = endframe;
}

/*
================
Movie_DecodeNext

VLC-decodes the next frame of the movie
================
*/
void Movie_DecodeNext( void )
{
    strNextVlc( &dec );
}

/*
================
Movie_Close

Stops the movie: normal speed, no callbacks, the CD paused
================
*/
void Movie_Close( void )
{
    u_char  param;

    param = CdlModeSpeed;
    CdControlB( CdlSetmode, &param, 0 );
    DecDCToutCallback( 0 );
    CdDataCallback( 0 );
    CdReadyCallback( 0 );
    CdControlB( CdlPause, 0, 0 );
}

/*
================
Movie_StepFrame

Decodes one frame of the movie; returns 1 once its last frame is reached
================
*/
s32 Movie_StepFrame( void )
{
    s32     done;

    done = 0;
    if ( Rewind_Switch == 1 ) {
        done = 1;
    } else {
        DecDCTin( dec.vlcbuf[dec.vlcid], DCT_MODE );
        DecDCTout( (u_long *)dec.imgbuf[dec.imgid],
                   dec.slice.w * dec.slice.h / 2 );
        Movie_DecodeNext();
        strSync( &dec, 0 );
    }
    return done;
}

/*
================
Movie_SetDispEnv

Sets up disp to show the frame the movie does not decode into, in 24-bit colour; the movie
needs no draw environment (main passes its own)
================
*/
void Movie_SetDispEnv( DISPENV *disp, DRAWENV *draw )
{
    int     id;

    id = dec.rectid ? 0 : 1;
    SetDefDispEnv( disp, 0, id * 240, 320 * PPW, 240 );
    disp->isrgb24 = 1;
    disp->disp.w = disp->disp.w * 2 / 3;
}
