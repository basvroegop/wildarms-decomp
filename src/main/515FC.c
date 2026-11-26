// 515FC.c -- the Tools window (handlers D_800C8B14) and the sound driver: VABs, sequences, XA
// tracks and sound effects; placeholder unit name (R7; boundary evidence in reports/units.md)

#include "common.h"
#include <libsnd.h>
#include <libspu.h>
#include <libcd.h>
#include "main/main.h"

s16 D_800D2728 = 0;
s16 D_800D272A = 0;
s16 D_800D272C = 0;
s16 D_800D272E = 0;
s16 D_800D2730 = 0;
s16 D_800D2732 = -1;
s16 D_800D2734 = -1;

s16 D_800D2E30[2];                  /* .sbss commons: this unit reaches them through $gp */
s16 D_800D2E90;

/*
================
func_8006210C

First callback of this unit's menu table (D_800C8B14).
================
*/
void func_8006210C( unkWindow_t *win, s32 arg1, s32 arg2, unkPanel_t *panels, RECT *rects,
                    s32 numRects, s32 arg6, s32 page )
{
    char *str;

    win->unk_20 = page;
    win->unk_24[0] = D_80133DD8.unk_14[win->unk_20].unk_0;
    win->unk_24[1] = -1;
    func_80057DEC( win, D_800D29E0_panels, 0 );

    func_80050E4C( win->unk_20 + 500 );
    if ( func_80050E4C( win->unk_20 + 500 ) ) {
        str = D_80017FAC[1];
    } else {
        str = D_80018198[D_80133DD8.unk_434[win->unk_20]];
    }
    func_800540F4( str, 320, win->unk_20 * 16 + 288, 15, 0, 0x303 );
}

/*
================
func_800621F4
================
*/
void func_800621F4( unkWindow_t *win )
{
    func_80057E68( win, D_800D29E0_panels, 0 );
}

/*
================
func_8006221C

Tools window input: with tools and func_8003050C, moves the cursor over the character's
(win->unk_20) four tools; picking one selects it (func_80030964) and shows its description
(D_80018054), keys 9..11 only select it. Without a picked tool the message closes
================
*/
s32 func_8006221C( unkWindow_t *win )
{
    unkCharacter_t  *ch;
    s32             n;
    s32             i;
    s32             tool;
    s32             show;

    tool = -1;
    show = 0;
    n = 0;
    ch = &D_80133DD8.unk_14[win->unk_20];
    for ( i = 0; i < 4; i++ ) {
        if ( ch->unk_2F[i] != 0xFF ) {
            n++;
        }
    }
    if ( n != 0 && func_8003050C( win->unk_20 ) ) {
        switch ( func_80057FF0( win, n, 1, n, 0 ) ) {
        case -1:
            func_80030964( win->unk_20, win->unk_24[0] );
            tool = ch->unk_2F[win->unk_24[0]];
            if ( win->unk_24[0] != win->unk_24[1] || func_80057238() ) {
                win->unk_24[1] = win->unk_24[0];
                show = 1;
            }
            break;
        case 9:
        case 10:
        case 11:
            func_80030964( win->unk_20, win->unk_24[0] );
            break;
        }
    }
    if ( tool >= 0 && !( win->unk_1C & 0x20000000 ) ) {
        func_8005715C( D_80018054[tool], show, 24, 190, 0x110, 0x20, 8 );
        return 0;
    }
    func_80057208();
    return 0;
}

/*
================
func_800623DC

Draws the window of page win->unk_20 (a character id): with func_8003050C set, the selected
tool's name (D_80017FD0) and the character's four tools with the cursor, else a bar; then the
portrait, dimmed to a quarter by the func_80050E4C / func_8003050C tests.
================
*/
#ifdef NON_MATCHING
void func_800623DC( unkWindow_t *win, u_long *ot )
{
    unkPanel_t *panel;
    unkCharacter_t *chr;
    s32 count;
    s32 shade;
    s32 face;
    s32 i;

    panel = &win->unk_0;
    if ( panel->unk_0 == 3 ) {
        func_80057ADC( ot, panel );
        count = 0;
        chr = &D_80133DD8.unk_14[win->unk_20];
        for ( i = 0; i < 4; i++ ) {
            if ( chr->unk_2F[i] != 0xFF ) {
                count++;
            }
        }
        shade = panel->unk_6;
        if ( func_8003050C( win->unk_20 ) ) {
            func_80057310( 36, 12, 32, 8, 112, 0, 0x3C0, 0x107 );
            func_80057424( 0x380, 0x100 );
            if ( count ) {
                D_800D2554 = -8;
                func_80057704( 68, 9, D_800D2558, 0, D_80017FD0[chr->unk_2F[win->unk_24[0]]] );
                func_80057424( 0x3C0, 0x100 );
            }
            for ( i = 0; i < 4; i++ ) {
                if ( chr->unk_2F[i] != 0xFF ) {
                    func_80057310( i * 24 + 40, 23, 16, 16, chr->unk_2F[i] * 16, 104, 0x3F0,
                                   chr->unk_2F[i] + 0x100 );
                }
            }
            func_80057424( 0x380, 0x100 );
            if ( count ) {
                if ( win->unk_1C & 0x40000000 ) {
                    func_800574CC( win->unk_24[0] * 24 + 36, 21, 23, 19, 2 );
                } else {
                    func_800574CC( win->unk_24[0] * 24 + 37, 22, 22, 18, 1 );
                }
            }
        } else {
            func_80057310( 12, 28, 120, 12, 0, win->unk_20 * 16 + 32, 0x3C0, 0x10F );
            func_80057424( 0x140, 0x100 );
            if ( win->unk_1C & 0x40000000 ) {
                func_800574CC( 8, 27, 128, 14, 2 );
            } else {
                func_800574CC( 8, 28, 128, 12, 1 );
            }
        }
        face = func_80045F84( win->unk_20 );
        if ( D_800D2E12 || func_80050E4C( 0x1F7 ) ) {
            if ( func_80050E4C( win->unk_20 + 500 ) ) {
                panel->unk_6 = shade / 4;
            } else {
                panel->unk_6 = shade;
            }
        } else if ( !func_8003050C( win->unk_20 ) ) {
            panel->unk_6 = shade / 4;
        } else {
            panel->unk_6 = shade;
        }
        func_80057310( 12, 8, 24, 32, face % 2 * 72, face / 2 * 32 + 192, face * 16, 0x1EC );
        func_80057424( 0x3C0, 0x1C0 );
        panel->unk_6 = shade;
    }
}
#else
// Not matched (frame/schedule): call set and CFG match. Left: retail's frame is 8 bytes larger
// (one dead pseudo); the store D_800D2554 = -8 is not moved below the load of win->unk_24[0]
// (as if D_800D2554 were an array or struct member, which 10770.h does not say); and the two
// dimming paths join in one store of shade / 4 or shade (srl), where here each path stores.
INCLUDE_ASM("asm/main/nonmatchings/515FC", func_800623DC);
#endif

RECT D_800C8B14_rects[] = {};
unkWindowHandler_t D_800C8B14[6] = {
    func_800584F8, func_8006210C, func_800621F4, func_8006221C, func_800623DC, func_8005852C,
};

/*
================
func_800627A0

Window message dispatcher: runs handler msg of D_800C8B14 (no panels, no rects)
================
*/
void func_800627A0( s32 msg, unkWindow_t *win, s32 arg2, s32 arg3, s32 page )
{
    D_800C8B14[msg]( win, arg2, arg3, D_800D29E0_panels, D_800C8B14_rects, 0, 2, page );
}

/*
================
func_80062804

Starts the sound library: both tracks idle, master volume full, CD audio mixed in, reverb on.
================
*/
void func_80062804( void )
{
    D_800D2E30[1] = 127;
    D_800D2E30[0] = 127;
    D_8012CBA8[0].unk_0 = -1;
    D_8012CBA8[0].unk_6 = 0;
    D_8012CBA8[0].unk_4 = 0;
    D_8012CBA8[1].unk_0 = -1;
    D_8012CBA8[1].unk_6 = 127;
    D_8012CBA8[1].unk_4 = 127;
    SsInit();
    SsSetTableSize( D_8011FEB8, 5, 1 );
    SsSetMVol( 127, 127 );
    SsSetSerialVol( SS_SERIAL_A, 0, 0 );
    SsSetSerialAttr( SS_SERIAL_A, SS_MIX, SS_SON );
    SsSetTickMode( SS_TICK60 );
    SsStart();
    SsUtSetReverbType( SS_REV_TYPE_STUDIO_C );
    SsUtReverbOn();
}

/*
================
func_800628C8
================
*/
void func_800628C8( void )
{
    SsEnd();
    SsQuit();
}

/*
================
func_800628F0
================
*/
void func_800628F0( s32 mono )
{
    if ( mono ) {
        SsSetMono();
    } else {
        SsSetStereo();
    }
}

/*
================
func_80062924

Opens the sound banks: one VAB (header from file -8, body from file -10) when D_800D2C4F is set,
else two; the other slots of D_80120218 are marked unused.
================
*/
void func_80062924( void )
{
    s32 *head;
    s32 *body;
    s32 count;
    s32 i;

    head = func_80025208( -8 );
    body = func_80025208( -10 );
    count = 2;
    D_800D2728 = 0;
    if ( D_800D2C4F ) {
        count = 1;
    }
    for ( i = 0; i < count; i++ ) {
        D_80120218[i] = SsVabOpenHead( (u8 *)head + head[i] + 0x30, -1 );
        D_80120218[i] = SsVabTransBody( (u8 *)body + body[i] + 0x100, D_80120218[i] );
        SsVabTransCompleted( SS_WAIT_COMPLETED );
        D_800D2728++;
    }
    for ( ; i < 10; i++ ) {
        D_80120218[i] = -1;
    }
}

/*
================
func_80062A50

Reads the VAG attributes of one sound's tone back into the sound record, and sets the tone's
play mode (4 when the record's mask bits meet mask) when it has a mask.
================
*/
#ifdef NON_MATCHING
void func_80062A50( s16 vabId, UnkSfx_8001E2E4 *sfx, s32 mask, s32 setVol )
{
    VagAtr attr;
    s8 vol;

    SsUtGetVagAtr( vabId, sfx->unk_1, sfx->unk_2, &attr );
    sfx->unk_3 = attr.min;
    sfx->unk_4 = attr.shift;
    if ( setVol ) {
        vol = sfx->unk_5;
        if ( vol >= 0 ) {
            sfx->unk_5 = attr.vol;
        } else {
            sfx->unk_5 = vol + attr.vol;
        }
    }
    if ( sfx->unk_7 != 0 ) {
        attr.mode = ( mask & sfx->unk_7 ) ? 4 : 0;
        if ( ( mask & 0xFF ) == 0 || attr.mode != 0 ) {
            SsUtSetVagAtr( vabId, sfx->unk_1, sfx->unk_2, &attr );
        }
    }
}
#else
// Not matched (instruction selection): frame, call set and CFG match. Retail loads unk_5 with lbu
// and sign-extends it with sll/sra, testing the shifted value (bltz); every spelling tried (s8, u8
// and s32 locals, (s8) casts, bit-7 tests) combines the load into one lb. The prologue moves are
// also scheduled differently.
INCLUDE_ASM("asm/main/nonmatchings/515FC", func_80062A50);
#endif

/*
================
func_80062B40

func_80062A50 over the sound tables: flags bit 0 the common table (VAB 0), bit 1 the map's
(VAB 2, when its flags have bit 0); bit 2 also takes the volumes.
================
*/
void func_80062B40( s32 flags, s32 mask )
{
    UnkSfx_8001E2E4 *sfx;

    if ( flags & 1 ) {
        for ( sfx = D_8001E2E4; sfx->unk_0 != 0xFF; sfx++ ) {
            func_80062A50( D_80120218[0], sfx, mask & 0xFF, flags & 4 );
        }
    }
    if ( ( flags & 2 ) && ( *D_8012D108.unk_6C & 1 ) ) {
        for ( sfx = D_8012D108.unk_68; sfx->unk_0 != 0xFF; sfx++ ) {
            func_80062A50( D_80120218[2], sfx, mask & 0xFF, flags & 4 );
        }
    }
}

/*
================
func_80062C44

Opens the map's sound banks after the common ones: the VABs its flags (D_8012D108.unk_6C) name
in bits 0-1 (headers in file -16 by the table of file -9, bodies in file -11), and with bit 7
counts its sequences. Without map flags, D_800D2C4F makes VAB 2 an alias of VAB 0.
================
*/
void func_80062C44( void )
{
    s32 *head;
    s32 *body;
    s32 *seqs;
    u8 *data;
    s32 i;

    head = func_80025208( -9 );
    body = func_80025208( -11 );
    seqs = func_80025208( -9 );
    data = func_80025208( -16 );
    D_800D272A = 0;
    D_800D272E = 0;
    if ( D_8012D108.unk_6C == NULL ) {
        if ( D_800D2C4F ) {
            D_800D272A = 1;
            D_80120218[2] = D_80120218[0];
        }
    } else if ( *D_8012D108.unk_6C != 0 ) {
        if ( *D_8012D108.unk_6C & 3 ) {
            for ( i = 0; i < 2; i++ ) {
                if ( ( *D_8012D108.unk_6C >> i ) & 1 ) {
                    D_80120218[D_800D2728 + i] = SsVabOpenHead( data + head[D_800D272A], -1 );
                    D_80120218[D_800D2728 + i] = SsVabTransBody(
                        (u8 *)body + body[D_800D272A] + 0x100, D_80120218[D_800D2728 + i] );
                    SsVabTransCompleted( SS_WAIT_COMPLETED );
                    D_800D272A++;
                }
            }
        }
        if ( *D_8012D108.unk_6C & 0x80 ) {
            for ( i = 0; i < 25 - D_800D272C; i++ ) {
                if ( seqs[D_800D272A + i] == -1 ) {
                    break;
                }
                D_800D272E++;
            }
        }
    }
}

/*
================
func_80062E5C

Silences every voice and closes the two VABs after the ones func_80062924 opened.
================
*/
void func_80062E5C( void )
{
    s32 i;

    SsUtAllKeyOff( 0 );
    for ( i = 0; i < 2; i++ ) {
        if ( D_80120218[D_800D2728 + i] >= 0 ) {
            SsVabClose( D_80120218[D_800D2728 + i] );
            D_80120218[D_800D2728 + i] = -1;
        }
    }
}

/*
================
func_80062EF8

Counts the sequences of file -8 (after the VAB headers, up to 25) and the common sounds (up to
256), and clears the 24 sound slots.
================
*/
void func_80062EF8( void )
{
    s32 *offsets;
    UnkSfx_8001E2E4 *sfx;
    s32 i;

    offsets = func_80025208( -8 );
    D_800D272C = 0;
    for ( i = 0; i < 25; i++ ) {
        if ( offsets[D_800D2728 + i] == -1 ) {
            break;
        }
        D_800D272C++;
    }
    D_800D2730 = 0;
    for ( sfx = D_8001E2E4, i = 0; i < 256; i++, sfx++ ) {
        if ( sfx->unk_0 == 0xFF ) {
            break;
        }
        D_800D2730++;
    }
    for ( i = 0; i < 24; i++ ) {
        D_80104A70[i] = 0xFF;
        D_800F7EB8[i] = 0;
        D_80104F10[i] = NULL;
    }
}

/*
================
func_80062FE4

Silences every voice and closes the VABs func_80062924 opened.
================
*/
void func_80062FE4( void )
{
    s32 i;

    SsUtAllKeyOff( 0 );
    for ( i = 0; i < D_800D2728; i++ ) {
        if ( D_80120218[i] >= 0 ) {
            SsVabClose( D_80120218[i] );
        }
    }
}

/*
================
func_80063058
================
*/
void func_80063058( void )
{
    SpuClearReverbWorkArea( SPU_REV_MODE_STUDIO_C );
}

/*
================
func_80063078

Sets the track from a sound id: the low 12 bits are the track, the high half the flags.
================
*/
void func_80063078( UnkStruct_8012CBA8 *track, s32 id )
{
    track->unk_0 = id & 0xFFF;
    track->unk_2 = id >> 16;
    track->unk_8 = 0;
}

/*
================
func_80063090

The sound id of track 0, the inverse of func_80063078.
================
*/
s32 func_80063090( void )
{
    return ( D_8012CBA8[0].unk_0 & 0xFFF ) | ( D_8012CBA8[0].unk_2 << 16 );
}

/*
================
func_800630B0

Starts a track. A CD track (flag 0x8) only takes its XA file, channel and position (from
D_8001DC4C, or D_8001DCD4 when alt is set; func_80063590 plays it). Otherwise, unless flag 0x40
says the data is already there, the sequence is unpacked from file -9 (flag 0x4) or from file -8
after the VAB headers, and played with the matching VAB.
================
*/
void func_800630B0( UnkStruct_8012CBA8 *track, s32 alt )
{
    s32 *offsets;
    u8 *data;
    s32 depth;

    depth = 0x30;
    if ( track->unk_2 & 8 ) {
        if ( D_800D2C7B & 1 ) {
            if ( alt ) {
                track->unk_C = D_8001DCD4[track->unk_0];
            } else {
                track->unk_C = D_8001DC4C[track->unk_0];
            }
        } else {
            track->unk_0 = -1;
        }
        return;
    }
    if ( D_800D2C7A & 2 ) {
        if ( track->unk_2 & 4 ) {
            if ( !( track->unk_2 & 0x40 ) ) {
                offsets = func_80025208( -9 );
                data = func_80025208( -16 );
                func_80064DA8( (s32 *)( data + offsets[D_800D272A + track->unk_0] ),
                               func_80025208( -12 ), 0 );
                if ( func_8004CF6C() >= 0 ) {
                    func_800248B8();
                    func_800248CC();
                }
            }
            D_8012CEE8[track->unk_0] = SsSeqOpen( func_80025208( -12 ), D_80120218[3] );
        } else {
            if ( !( track->unk_2 & 0x40 ) ) {
                offsets = func_80025208( -8 );
                func_80064DA8( (s32 *)( (u8 *)offsets + offsets[D_800D2728 + track->unk_0] + 0x30 ),
                               func_80025208( -12 ), 0 );
                if ( track->unk_0 == 0 ) {
                    depth = 0x20;
                }
                if ( func_8004CF6C() >= 0 ) {
                    func_800248B8();
                    func_800248CC();
                }
            }
            D_8012CEE8[track->unk_0] = SsSeqOpen( func_80025208( -12 ), D_80120218[1] );
        }
        SsUtSetReverbDepth( depth, depth );
        SsSeqPlay( D_8012CEE8[track->unk_0], SSPLAY_PLAY, 0 );
    }
}

/*
================
func_80063314
================
*/
void func_80063314( UnkStruct_8012CBA8 *track, s32 id )
{
    if ( D_800D2C7A & 2 ) {
        if ( id & 0x80000 ) {
            track->unk_8 = 8;
        } else if ( track->unk_0 >= 0 ) {
            SsSeqStop( D_8012CEE8[track->unk_0] );
            SsSeqClose( D_8012CEE8[track->unk_0] );
            track->unk_0 = -1;
        }
    }
}

/*
================
func_800633AC
================
*/
void func_800633AC( UnkStruct_8012CBA8 *track, s32 vol, s32 arg2 )
{
    D_800D2E30[1] = 127;
    D_800D2E30[0] = 127;
    SsSetMVol( 127, 127 );
    if ( vol >= 0 ) {
        track->unk_4 = vol;
        if ( track->unk_2 & 8 ) {
            SsSetSerialVol( SS_SERIAL_A, vol, vol );
        } else {
            SsSeqSetVol( D_8012CEE8[track->unk_0], vol, vol );
        }
    }
    if ( arg2 >= 0 ) {
        track->unk_6 = arg2;
    }
}

/*
================
func_8006346C
================
*/
void func_8006346C( UnkStruct_8012CBA8 *track )
{
    D_800D2E30[1] = 0;
    track->unk_6 = 0;
}

/*
================
func_8006347C
================
*/
void func_8006347C( UnkStruct_8012CBA8 *track )
{
    D_800D2E30[0] = 0;
    D_800D2E30[1] = 127;
    track->unk_4 = 0;
    if ( track->unk_2 & 8 ) {
        track->unk_6 = 116;
    } else {
        track->unk_6 = 127;
    }
}

/*
================
func_800634B8

Stops the CD tracks (flag 0x8) when CD audio is on (D_800D2C7B bit 0).
================
*/
void func_800634B8( void )
{
    if ( D_800D2C7B & 1 ) {
        if ( D_8012CBA8[0].unk_0 >= 0 && ( D_8012CBA8[0].unk_2 & 8 ) ) {
            D_8012CBA8[0].unk_0 = -1;
            CdFlush();
        }
        if ( D_8012CBA8[1].unk_0 >= 0 && ( D_8012CBA8[1].unk_2 & 8 ) ) {
            D_8012CBA8[1].unk_0 = -1;
            CdFlush();
        }
    }
}

/*
================
func_80063550
================
*/
s32 func_80063550( void )
{
    if ( ( D_800D2C7B & 1 ) && ( D_8012CBA8[1].unk_2 & 8 ) ) {
        return D_8012CBA8[1].unk_8;
    }
    return 8;
}

/*
================
func_80063590

Steps a CD track's XA playback, one CD command per call: seek to its start (0), set the
channel filter (2), read with ADPCM on (4), then poll the position (5, 6) until it passes the end:
loop (7, back to 0) or seek away and free the track (8). -1 waits while flag 0x10 is set. A
failed command or a disk error starts over. Returns the new state.
================
*/
s32 func_80063590( UnkStruct_8012CBA8 *track )
{
    u_char result[8];
    CdlFILTER filter;
    CdlLOC pos;
    CdlLOC *start;
    s32 end;
    s32 status;

    start = &D_800D2D88[track->unk_C.unk_0];
    end = CdPosToInt( start ) + track->unk_C.unk_4;
    switch ( track->unk_8 ) {
    case 0:
        if ( CdSeekL( start ) != 1 ) {
            track->unk_8 = 0;
        } else {
            track->unk_8++;
        }
        break;
    case 1:
        status = CdSync( 1, result ) & 0xFF;
        if ( status == CdlDiskError ) {
            track->unk_8 = 0;
        }
        if ( status == CdlComplete ) {
            if ( track->unk_2 & 0x10 ) {
                track->unk_8 = -1;
            } else {
                track->unk_8++;
            }
        }
        break;
    case -1:
        if ( !( track->unk_2 & 0x10 ) ) {
            track->unk_8 = 2;
        }
        break;
    case 2:
        filter.file = 1;
        filter.chan = track->unk_C.unk_1;
        if ( CdControl( CdlSetfilter, (u_char *)&filter, NULL ) != 1 ) {
            track->unk_8 = 0;
        } else {
            track->unk_8++;
        }
        break;
    case 3:
        status = CdSync( 1, result ) & 0xFF;
        if ( status == CdlDiskError ) {
            track->unk_8 = 0;
        }
        if ( status == CdlComplete ) {
            track->unk_8++;
        }
        break;
    case 4:
        if ( CdRead2( CdlModeSpeed | CdlModeRT | CdlModeSF ) != 1 ) {
            track->unk_8 = 0;
        } else {
            track->unk_8++;
        }
        break;
    case 5:
        CdControlF( CdlGetlocP, NULL );
        track->unk_8++;
        break;
    case 6:
        status = CdSync( 1, result ) & 0xFF;
        if ( status == CdlDiskError ) {
            track->unk_8 = 0;
        }
        if ( status == CdlComplete ) {
            pos.minute = result[2];
            pos.second = result[3];
            pos.sector = result[4];
            if ( end < CdPosToInt( &pos ) ) {
                if ( track->unk_C.unk_2 ) {
                    track->unk_8++;
                } else {
                    track->unk_8 += 2;
                }
            } else {
                CdControlF( CdlGetlocP, NULL );
            }
        }
        break;
    case 8:
        if ( CdSeekL( start ) == 1 ) {
            track->unk_0 = -1;
            track->unk_8 = 0;
        }
        break;
    case 7:
        track->unk_8 = 0;
        break;
    }
    return track->unk_8;
}

/*
================
func_800637F4
================
*/
void func_800637F4( void )
{
    D_8012CBA8[1].unk_6 = 0;
}

/*
================
func_80063804

Per frame (the VSync callback): moves the master volume and each track's volume one step
(D_800D2E90) toward its target, and keys off the voices whose time (D_800F7EB8) runs out.
================
*/
#ifdef NON_MATCHING
void func_80063804( void )
{
    s32 changed;
    s32 i;
    UnkStruct_8012CBA8 *track;

    changed = 0;
    if ( D_800D2E30[0] < D_800D2E30[1] ) {
        D_800D2E30[0] += D_800D2E90;
        changed = 1;
        if ( D_800D2E30[1] < D_800D2E30[0] ) {
            D_800D2E30[0] = D_800D2E30[1];
        }
    }
    if ( D_800D2E30[1] < D_800D2E30[0] ) {
        D_800D2E30[0] -= D_800D2E90;
        changed = 1;
        if ( D_800D2E30[0] < D_800D2E30[1] ) {
            D_800D2E30[0] = D_800D2E30[1];
        }
    }
    if ( changed ) {
        SsSetMVol( D_800D2E30[0], D_800D2E30[0] );
    }

    for ( i = 0; i < 2; i++ ) {
        track = &D_8012CBA8[i];
        changed = 0;
        if ( track->unk_4 < track->unk_6 ) {
            track->unk_4 += D_800D2E90;
            changed = 1;
            if ( track->unk_6 < track->unk_4 ) {
                track->unk_4 = track->unk_6;
            }
        }
        if ( track->unk_6 < track->unk_4 ) {
            changed = 1;
            track->unk_4 -= D_800D2E90;
            if ( track->unk_4 < track->unk_6 ) {
                track->unk_4 = track->unk_6;
            }
        }
        if ( changed ) {
            if ( track->unk_2 & 8 ) {
                SsSetSerialVol( SS_SERIAL_A, track->unk_4, track->unk_4 );
            } else {
                SsSeqSetVol( D_8012CEE8[track->unk_0], track->unk_4, track->unk_4 );
            }
        }
    }

    for ( i = 0; i < 24; i++ ) {
        if ( D_80104A70[i] != 0xFF && D_800F7EB8[i] != 0 ) {
            if ( --D_800F7EB8[i] == 0 ) {
                SsUtKeyOff( i, D_80120218[D_800E0578[i]], D_80104F10[i]->unk_1,
                            D_80104F10[i]->unk_2, D_80104F10[i]->unk_3 );
                D_80104A70[i] = 0xFF;
                D_800F7EB8[i] = 0;
            }
        }
    }
}
#else
// Not matched (register/frame): call set and CFG match. Retail reloads the target volume
// D_800D2E30[1] before the step down (as if the first step had stored through a pointer) and has
// 8 more bytes of frame; inline helpers StepVolume( s16 *vol, s16 target ) in several shapes give
// the reload but not the rest. Open: the helper's exact shape.
INCLUDE_ASM("asm/main/nonmatchings/515FC", func_80063804);
#endif

/*
================
func_80063A84

Steps the CD tracks (func_80063590); returns the state of the last one stepped.
================
*/
s32 func_80063A84( void )
{
    s32 state;
    s32 i;
    UnkStruct_8012CBA8 *track;

    state = 0;
    for ( i = 0, track = D_8012CBA8; i < 2; i++, track++ ) {
        if ( track->unk_0 >= 0 && ( track->unk_2 & 8 ) ) {
            state = func_80063590( track );
        }
    }
    return state;
}

/*
================
func_80063B00

Music control on track 0, by sound id: 0x2000 sets the master volume, 0x4000 and the plain ids
set D_800D2E90, 0x10000 and 0x200000 call func_8006346C and func_8006347C, 0x20000 stops the
track; any other id plays (switching from a sequence to a CD track or back stops the old one).
0x40FFF does nothing.
================
*/
void func_80063B00( s32 id )
{
    s32 vol;

    if ( id == 0x40FFF ) {
        return;
    }
    if ( id & 0x2000 ) {
        D_800D2E30[0] = 126;
        D_800D2E30[1] = 127;
    } else if ( id & 0x4000 ) {
        D_800D2E90 = 2;
    } else if ( id & 0x10000 ) {
        if ( id & 0x8000 ) {
            // MATCH-PENDING: retail reloads and stores unk_2 unchanged here (lhu, sh); the
            // statement that compiled to it is unknown
            D_8012CBA8[0].unk_2 = D_8012CBA8[0].unk_2;
        }
        func_8006346C( &D_8012CBA8[0] );
    } else if ( id & 0x200000 ) {
        func_8006347C( &D_8012CBA8[0] );
    } else if ( id & 0x20000 ) {
        func_80063314( &D_8012CBA8[0], D_8012CBA8[0].unk_0 | ( D_8012CBA8[0].unk_2 << 16 ) );
    } else {
        D_800D2E90 = 1;
        if ( D_8012CBA8[0].unk_0 >= 0
             && ( D_8012CBA8[0].unk_2 & 8 ) == ( ( id & 0x80000 ) >> 16 ) ) {
            func_80063314( &D_8012CBA8[0], D_8012CBA8[0].unk_0 );
        }
        func_80063078( &D_8012CBA8[0], id );
        vol = 127;
        if ( D_8012CBA8[0].unk_2 & 8 ) {
            vol = 116;
        }
        func_800633AC( &D_8012CBA8[0], vol, vol );
        func_800630B0( &D_8012CBA8[0], 0 );
    }
}

/*
================
func_80063C94

Plays the tones of a sound (sfx->unk_0 records from sfx) on VAB bank at volumes left, right,
cutting the voices still playing the same slots; the voice tables remember each new voice.
================
*/
#ifdef NON_MATCHING
void func_80063C94( UnkSfx_8001E2E4 *sfx, s32 bank, s32 slot, s32 left, s32 right )
{
    s32 n;
    s32 i;      // RULE-EXCEPTION: R30, the voice loop and then the voice SsUtKeyOn returns;
                // retail keeps both in $s0
    u8 *voiceBank;
    u8 *voiceSlot;

    if ( D_800D2C7A & 1 ) {
        for ( n = sfx->unk_0; n > 0; n--, sfx++, slot++ ) {
            voiceBank = D_800E0578;
            voiceSlot = D_80104A70;
            for ( i = 0; i < 24; i++, voiceBank++, voiceSlot++ ) {
                if ( slot == *voiceSlot && bank == *voiceBank ) {
                    SsUtKeyOff( i, D_80120218[bank], sfx->unk_1, sfx->unk_2, sfx->unk_3 );
                    *voiceSlot = 0xFF;
                }
            }
            i = SsUtKeyOn( D_80120218[bank], sfx->unk_1, sfx->unk_2, sfx->unk_3, sfx->unk_4,
                               left, right );
            if ( i >= 0 ) {
                D_800E0578[i] = bank;
                D_80104A70[i] = slot;
                D_800F7EB8[i] = sfx->unk_6;
                D_80104F10[i] = sfx;
            }
        }
    }
}
#else
// Not matched (frame): everything but the frame size matches. Retail's frame is 0x20 bytes larger,
// an area between the outgoing arguments and the spill of left that no instruction touches (the
// size of a VagAtr). Tried: s16 left/right, s16 slot/bank. Open: what the original had there
// (AGENTS.md "Uitgestelde besluiten", unused stack areas).
INCLUDE_ASM("asm/main/nonmatchings/515FC", func_80063C94);
#endif

/*
================
func_80063E38

Cuts the voices playing the tones of a sound (see func_80063C94).
================
*/
void func_80063E38( UnkSfx_8001E2E4 *sfx, s32 bank, s32 slot )
{
    s32 n;
    s32 i;
    u8 *voiceBank;
    u8 *voiceSlot;

    if ( D_800D2C7A & 1 ) {
        for ( n = sfx->unk_0; n > 0; n--, sfx++, slot++ ) {
            voiceBank = D_800E0578;
            voiceSlot = D_80104A70;
            for ( i = 0; i < 24; i++, voiceBank++, voiceSlot++ ) {
                if ( slot == *voiceSlot && bank == *voiceBank ) {
                    SsUtKeyOff( i, D_80120218[bank], sfx->unk_1, sfx->unk_2, sfx->unk_3 );
                    *voiceSlot = 0xFF;
                }
            }
        }
    }
}

/*
================
func_80063F48

Splits a sound's volume into left and right by pan (a third of pan each way), clamped to 0..127.
================
*/
void func_80063F48( UnkSfx_8001E2E4 *sfx, s32 pan, s32 *left, s32 *right )
{
    s32 d;

    if ( pan < 0 || pan > 0 ) {
        d = pan / 3;
        *left = sfx->unk_5 - d;
        *right = sfx->unk_5 + d;
    } else {
        *left = *right = sfx->unk_5;
    }
    if ( *left >= 128 ) {
        *left = 127;
    }
    if ( *left < 0 ) {
        *left = 0;
    }
    if ( *right >= 128 ) {
        *right = 127;
    }
    if ( *right < 0 ) {
        *right = 0;
    }
}

/*
================
func_80063FFC

Plays or stops a sound by id: the low 12 bits index the common sounds (through D_8001E298) or,
with 0x40000, the map's; 0x20000 stops; 0x80000 is music on track 1 (0x100000 toggles its flag
0x10). pan is passed to func_80063F48.
================
*/
void func_80063FFC( s32 id, s32 pan )
{
    s32 index;
    s32 bank;
    UnkSfx_8001E2E4 *sfx;
    s32 left;
    s32 right;

    index = id & 0xFFF;
    if ( id & 0x20000 ) {
        if ( id & 0x80000 ) {
            func_80063314( &D_8012CBA8[1], D_8012CBA8[1].unk_0 );
        } else if ( id & 0x40000 ) {
            func_80063E38( &D_8012D108.unk_68[index], 2, index );
        } else {
            index = D_8001E298[index];
            func_80063E38( &D_8001E2E4[index], 0, index );
        }
    } else if ( id & 0x80000 ) {
        if ( id & 0x100000 ) {
            D_8012CBA8[1].unk_2 ^= 0x10;
        } else {
            func_80063078( &D_8012CBA8[1], id );
            // BUG: tests the whole id, which has 0x80000 set, so the volume is always 84
            if ( id < 0x2F ) {
                func_800633AC( &D_8012CBA8[1], 64, 64 );
            } else {
                func_800633AC( &D_8012CBA8[1], 84, 84 );
            }
            func_800630B0( &D_8012CBA8[1], 1 );
        }
    } else {
        bank = 2;
        if ( id & 0x40000 ) {
            sfx = &D_8012D108.unk_68[index];
        } else {
            index = D_8001E298[index];
            bank = 0;
            sfx = &D_8001E2E4[index];
        }
        func_80063F48( sfx, pan, &left, &right );
        func_80063C94( sfx, bank, index, left, right );
    }
}

/*
================
func_800641C0
================
*/
void func_800641C0( s32 id, s32 arg1 )
{
    func_80063FFC( id, arg1 );
}

/*
================
func_800641E0
================
*/
void func_800641E0( s32 id )
{
    func_80063FFC( id, 0 );
}

/*
================
func_80064200

Steps a sound test: with music set, to the step-th next of the 29 tunes on track 1; else to the
step-th next common sound, cutting the current one.
================
*/
void func_80064200( s32 music, s32 step )
{
    if ( music ) {
        D_800D2734 = ( D_800D2734 + step ) % 29;
        func_80063078( &D_8012CBA8[1], D_800D2734 | 0x80000 );
        func_800633AC( &D_8012CBA8[1], 64, 64 );
        func_800630B0( &D_8012CBA8[1], 1 );
    } else {
        func_80063E38( &D_8001E2E4[D_800D2732], 0, D_800D2732 );
        D_800D2732 = ( D_800D2732 + step ) % D_800D2730;
        func_80063C94( &D_8001E2E4[D_800D2732], 0, D_800D2732, 127, 127 );
    }
}
