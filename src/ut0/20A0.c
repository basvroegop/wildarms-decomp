// 20A0.c -- UT0.OVR, the memory-card file layer (strings "bu%02X:*.*", "bu%02X:%s", "bad ASCII code
// 0x%x"); placeholder unit name (R7)
// Unit boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "ut0/ut0.h"

/*
================
func_801B20A0

Opens the memory card events and the panels, and resets the state
================
*/
void func_801B20A0( void )
{
    func_801B1DB4();
    D_801BE49C = 0x555;
    D_801BE4A0 = 0xAAA;
    D_801BE4AC = 0x400;
    D_801BF3E8 = D_801BF3F8 = 5;
    D_801BE498 = 0;
    D_801BE4A4 = 0;
    D_801BE4A8 = 0;
    D_801BFA02 = 0;
    D_801BFA1C = 0;
    D_801BFA1E = 0;
    D_801BF3E4 = 0;
    D_801BFA14 = 0;
    D_801BF3FC = 0;
    D_801BF3EC = 0;
    D_801BE4B0 = 0;
    D_801BFA16 = 0;
    D_801BE4B8 = 3;
    func_8005530C( &D_8012CC18.unk_8, &D_801BE388, 10 );
    func_800525DC( &D_8012CC18, "\x81\x40", NULL, D_800D2558 | 0x300 );
    func_8005530C( &D_800E0560, &D_800D28F4, 8 );
    func_8005530C( &D_80104420, &D_800D28FC, 10 );
    func_8005530C( &D_80104440, &D_800D2904, 10 );
    func_8005530C( &D_8012F2A8, &D_800D290C, 1 );
}

/*
================
func_801B2204

Closes the memory card events and the panels
================
*/
void func_801B2204( void )
{
    func_801B1F68();
    func_8005537C( &D_8012CC18.unk_8 );
    func_80052684( &D_8012CC18 );
    func_8005537C( &D_800E0560 );
    func_8005537C( &D_80104420 );
    func_8005537C( &D_80104440 );
    func_8005537C( &D_8012F2A8 );
}

/*
================
func_801B2280
================
*/
void func_801B2280( void )
{
    D_801BF400 = 0;
    D_801BF3F0 = 0;
    D_801BF404 = 0;
    D_801BF3F4 = 0;
    if ( D_801BFA08[0] != 100 || D_801BF2E0[0] == 0 ) {
        D_801BF3F4 = 1;
    }
    func_801B2300( 6, D_801BF3F0, D_801BF3F4 );
}

/*
================
func_801B2300

Shows message id in the text box; message 6 gets the title of the card's file first
================
*/
void func_801B2300( s16 id, s16 file, s16 card )
{
    if ( *D_80019128[id] == 1 ) {
        func_800641E0( 3 );
    }
    if ( id == 6 ) {
        memcpy( D_80019128[6] + 1, D_801BE6C0[card][file].unk_18, sizeof( D_801BE6C0[0][0].unk_18 ) );
        memcpy( D_80019128[6] + 0x22, D_801BE6C0[card][file].unk_38, sizeof( D_801BE6C0[0][0].unk_38 ) );
        func_800525DC( &D_8012CC18, D_80019128[6] + 1, NULL, D_800D2558 | 0x380 );
    } else {
        func_800525DC( &D_8012CC18, D_80019128[id] + 1, NULL, D_800D2558 | 0x300 );
    }
}

/*
================
func_801B252C

The first free slot of the card's D_801BF2E4, -1 when all 15 are used
================
*/
s32 func_801B252C( s32 card )
{
    s32 i;

    for ( i = 0; i < 15; i++ ) {
        if ( D_801BF2E4[card][i] == 0 ) {
            return i;
        }
    }
    return -1;
}

/*
================
func_801B2574

The file of the card's directory that holds block, -1 past the last
================
*/
s32 func_801B2574( s32 card, s32 block )
{
    s32 i;
    s32 end;

    end = 0;
    for ( i = 0; i < D_801BF2E0[card]; i++ ) {
        end += D_801BE6C0[card][i].unk_16;
        if ( block < end ) {
            return i;
        }
    }
    return -1;
}

/*
================
func_801B260C

The Shift-JIS code of an ASCII character: the kanji sample's ascii2sjis
(psyq/psx/sample/kanji/ASC2SJIS/ASC2SJIS.C, the version that returns an int), statement for
statement
================
*/
int func_801B260C( u_char ascii_code )
{
    int     sjis_code = 0;
    u_char  stmp;
    u_char  stmp2 = 0;

    if ( ascii_code >= 0x20 && ascii_code <= 0x2f ) {
        stmp2 = 1;
    } else if ( ascii_code >= 0x30 && ascii_code <= 0x39 ) {
        stmp = 0;
    } else if ( ascii_code >= 0x3a && ascii_code <= 0x40 ) {
        stmp2 = 11;
    } else if ( ascii_code >= 0x41 && ascii_code <= 0x5a ) {
        stmp = 1;
    } else if ( ascii_code >= 0x5b && ascii_code <= 0x60 ) {
        stmp2 = 37;
    } else if ( ascii_code >= 0x61 && ascii_code <= 0x7a ) {
        stmp = 2;
    } else if ( ascii_code >= 0x7b && ascii_code <= 0x7e ) {
        stmp2 = 63;
    } else {
        printf( "bad ASCII code 0x%x\n", ascii_code );
        return 0;
    }

    if ( stmp2 ) {
        sjis_code = D_801BE39C[ascii_code - 0x20 - ( stmp2 - 1 )];
    } else {
        sjis_code = D_801BE390[stmp][0] + ascii_code - D_801BE390[stmp][1];
    }

    return sjis_code;
}

/*
================
func_801B2740

Converts the text src (at most 64 bytes) to Shift-JIS in the 64 bytes at dst: Shift-JIS
characters are copied, ASCII ones converted (func_801B260C); the rest of dst is cleared
================
*/
void func_801B2740( u_char *dst, u_char *src )
{
    s32 i;
    s32 n;
    int code;

    n = 0;
    i = 0;
    for ( ;; ) {
        if ( src[i] == 0 || i >= 64 ) {
            break;
        }
        if ( ( src[i] >= 0x81 && src[i] <= 0x9F ) || ( src[i] >= 0xE0 && src[i] <= 0xFC ) ) {
            dst[n] = src[i];
            dst[n + 1] = src[i + 1];
            i += 2;
            n += 2;
        } else {
            code = func_801B260C( src[i++] );
            dst[n] = code >> 8;
            dst[n + 1] = code;
            n += 2;
        }
    }
    for ( ; n < 64; n++ ) {
        dst[n] = 0;
    }
}

/*
================
func_801B2830

Watches both cards for a change, one step per call (D_801BFA1C, from 0x3C): the card info of
card D_801BF3B0, then its event. A new card restarts the screen at it; a card that was ready
and is gone is emptied (inMenu: and the empty icon shown instead of the message)
================
*/
void func_801B2830( s32 inMenu )
{
    u32 ev;
    s32 i;

    switch ( D_801BFA1C ) {
    case 0x3C:
        D_801BF3B0 = 0;
        D_801BFA1C++;
        break;
    case 0x3D:
        while ( _card_info( D_801BF3B0 * 16 ) != 1 ) {
        }
        D_801BFA12 = 0;
        D_801BFA1C++;
        break;
    case 0x3E:
        ev = func_801B5818();
        if ( ev ) {
            if ( ev & 4 ) {
                D_801BFA02 = 0;
                D_801BFA1E = 0;
                D_801BFA1C = 0;
                D_801BFA14 = 0;
                D_801BE4B8 = D_801BF3B0 + 1;
                if ( !inMenu ) {
                    D_801BF3E4 = 0;
                    D_801BF3E8 = 5;
                    D_801BF3EC = 0;
                    D_801BE4B0 = 0;
                } else {
                    // RULE-EXCEPTION: R25, no prototype in scope (966F8.h); the arguments are
                    // constants, so the bytes are the same either way
                    func_800A735C( D_800D3000, 0x382, 0x108, 8, 32 );
                    func_800A7318( D_800D3000, 0x182, 0x108, 8, 32 );
                    D_800C87BC[1].unk_2 = getClut( 0x3D0, 0x100 );
                }
                break;
            }
            if ( ( ev & 2 ) && D_801BFA08[D_801BF3B0] == 100 ) {
                D_801BFA08[D_801BF3B0] = -1;
                D_801BF2E0[D_801BF3B0] = 0;
                D_801BFA14 = 0;
                if ( !inMenu ) {
                    for ( i = 14; i >= 0; i-- ) {
                        D_801BF2E4[D_801BF3B0][i] = 0;
                    }
                    D_801BF3E8 = 5;
                    D_801BF3EC = 0;
                    D_801BE4B0 = 0;
                    D_801BF2D4 = 0;
                    func_801B2300( 5, 0, 0 );
                } else {
                    D_801BFA02 = 1;
                    // RULE-EXCEPTION: R25, no prototype in scope (966F8.h); the arguments are
                    // constants, so the bytes are the same either way
                    func_800A735C( D_800D3000, 0x382, 0x108, 8, 32 );
                    func_800A7318( D_800D3000, 0x182, 0x108, 8, 32 );
                    D_800C87BC[1].unk_2 = getClut( 0x3D0, 0x100 );
                }
            }
            D_801BFA1C++;
        } else if ( ++D_801BFA12 >= 181 ) {
            D_801BFA1C++;
        }
        break;
    case 0x3F:
        D_801BFA1C = 0x3D;
        if ( ++D_801BF3B0 >= 2 ) {
            D_801BFA1C = 0;
        }
        break;
    default:
        D_801BFA1C++;
        break;
    }
}

INCLUDE_RODATA("asm/ut0/nonmatchings/20A0", D_801B0354);

INCLUDE_RODATA("asm/ut0/nonmatchings/20A0", D_801B035C);

INCLUDE_RODATA("asm/ut0/nonmatchings/20A0", D_801B0368);

INCLUDE_ASM("asm/ut0/nonmatchings/20A0", func_801B2B50);

#ifdef NON_MATCHING
// NON_MATCHING: 39 of 643 words differ, all in case 21: retail copies func_801B252C's result
// out of $v0 into $a3 (the other card in $a2), where this keeps it in $v0. Reusing ev for the
// slot closes case 21 but moves ev from $v1 to $a3 in cases 15 and 17, so retail's slot is a
// local of its own that lives in more than one block. Tried: the four stores in other orders,
// chained assignments (D_801BF2D8 = slot = ..., D_801BF2D8 = unk_5A = slot), u32/s32 slot,
// declaration order; permuter (default, 15 min) best 120. Wall: register (allocation), open.
/*
================
func_801B4738

Copies the D_801BFA0E files after D_801BFA0C of card D_801BF3F4 to the other card, one step per
call (D_801BFA16, from 10): per file, unless the other card has it already, create the
temporary file there, copy 0x1000 bytes at a time (30 retries), rename it, add it to the other
card's directory and copy its icon and CLUT in VRAM to its new slot; 0x63 when done, 100 on an
error
================
*/
void func_801B4738( void )
{
    u32 ev;
    s32 slot;

    switch ( D_801BFA16 ) {
    case 10:
        func_801B0A1C();
        D_801BF3BC = D_80110630;
        D_801BF3AC = D_801BFA0C;
        D_801BFA16++;
        break;
    case 11:
        sprintf( D_801BF34C, D_801BE384, ( ( D_801BF3F4 + 1 ) & 1 ) * 16 );
        sprintf( D_801BF384, D_801B0368, ( ( D_801BF3F4 + 1 ) & 1 ) * 16,
                 D_801BE6C0[D_801BF3F4][D_801BF3AC].unk_0 );
        if ( firstfile( D_801BF384, &D_801BF324 ) != NULL ) {
            D_801BFA16 = 27;
        } else {
            D_801BF3B8 = open( D_801BF34C,
                               ( D_801BE6C0[D_801BF3F4][D_801BF3AC].unk_16 << 16 ) | O_CREAT );
            if ( D_801BF3B8 != -1 ) {
                close( D_801BF3B8 );
                D_801BFA16++;
            } else {
                D_801BFA16 = 100;
            }
        }
        break;
    case 12:
        sprintf( D_801BF35C, D_801B0368, D_801BF3F4 * 16,
                 D_801BE6C0[D_801BF3F4][D_801BF3AC].unk_0 );
        D_801BF3B4 = open( D_801BF35C, O_RDONLY | O_NOWAIT );
        if ( D_801BF3B4 != -1 ) {
            D_801BFA16++;
        } else {
            D_801BFA16 = 26;
        }
        break;
    case 13:
        D_801BF3B8 = open( D_801BF34C, O_WRONLY | O_NOWAIT );
        if ( D_801BF3B8 != -1 ) {
            D_801BF3C0 = 0;
            D_801BFA10 = 0;
            D_801BFA16++;
        } else {
            D_801BFA16 = 26;
        }
        break;
    case 14:
        lseek( D_801BF3B4, D_801BF3C0, SEEK_SET );
        while ( read( D_801BF3B4, D_801BF3BC, 0x1000 ) != 0 ) {
        }
        D_801BFA16++;
        break;
    case 15:
        ev = func_801B5818();
        if ( ev ) {
            if ( ev & 1 ) {
                D_801BFA10 = 0;
                D_801BFA16++;
            } else if ( ( ev & 8 ) && ++D_801BFA10 < 30 ) {
                D_801BFA16 = 14;
            } else {
                close( D_801BF3B4 );
                close( D_801BF3B8 );
                D_801BFA16 = 100;
            }
        }
        break;
    case 16:
        lseek( D_801BF3B8, D_801BF3C0, SEEK_SET );
        while ( write( D_801BF3B8, D_801BF3BC, 0x1000 ) != 0 ) {
        }
        D_801BFA16++;
        break;
    case 17:
        ev = func_801B5818();
        if ( ev ) {
            if ( ev & 1 ) {
                D_801BFA16++;
                D_801BF3C0 += 0x1000;
            } else if ( ( ev & 8 ) && ++D_801BFA10 < 30 ) {
                D_801BFA16 = 16;
            } else {
                close( D_801BF3B4 );
                close( D_801BF3B8 );
                D_801BFA16 = 100;
            }
        }
        break;
    case 18:
        D_801BFA16 = 14;
        if ( D_801BF3C0 >= D_801BE6C0[D_801BF3F4][D_801BF3AC].unk_16 * 0x2000 ) {
            D_801BFA16 = 19;
        }
        break;
    case 19:
        close( D_801BF3B4 );
        close( D_801BF3B8 );
        D_801BFA10 = 0;
        D_801BFA16++;
        break;
    case 20:
        if ( rename( D_801BF34C, D_801BF384 ) == 1 ) {
            D_801BFA16++;
        } else if ( ++D_801BFA10 > 30 ) {
            D_801BFA16 = 100;
        }
        break;
    case 21:
        D_801BE6C0[( D_801BF3F4 + 1 ) & 1][D_801BF2E0[( D_801BF3F4 + 1 ) & 1]]
            = D_801BE6C0[D_801BF3F4][D_801BF3AC];
        slot = func_801B252C( ( D_801BF3F4 + 1 ) & 1 );
        D_801BF2D8 = slot;
        D_801BFA16++;
        D_801BF2E4[( D_801BF3F4 + 1 ) & 1][slot] = 1;
        D_801BE6C0[( D_801BF3F4 + 1 ) & 1][D_801BF2E0[( D_801BF3F4 + 1 ) & 1]].unk_5A = slot;
        break;
    case 22:
        func_800A735C( D_801BE520, D_801BF3F4 * 16 + 0x180,
                       D_801BE6C0[D_801BF3F4][D_801BF3AC].unk_5A + 0x1F0, 16, 1 );
        D_801BFA16++;
        break;
    case 23:
        func_800A735C( D_801BE540, D_801BE6C0[D_801BF3F4][D_801BF3AC].unk_5A * 4 + 0x180,
                       D_801BF3F4 * 0x30 + 0x100, 4, 0x30 );
        D_801BFA16++;
        break;
    case 24:
        func_800A7318( D_801BE520, ( ( D_801BF3F4 + 1 ) & 1 ) * 16 + 0x180, D_801BF2D8 + 0x1F0,
                       16, 1 );
        D_801BFA16++;
        break;
    case 25:
        func_800A7318( D_801BE540, D_801BF2D8 * 4 + 0x180, ( ( D_801BF3F4 + 1 ) & 1 ) * 0x30 + 0x100,
                       4, 0x30 );
        D_801BFA16++;
        break;
    case 26:
        D_801BF2E0[( D_801BF3F4 + 1 ) & 1]++;
        D_801BFA16++;
        break;
    case 27:
        D_801BFA16 = 11;
        if ( ++D_801BF3AC >= D_801BFA0C + D_801BFA0E ) {
            D_801BFA16 = 0x63;
        }
        break;
    }
}
#else
INCLUDE_ASM("asm/ut0/nonmatchings/20A0", func_801B4738);
#endif

/*
================
func_801B5144

Erases the D_801BFA0E files after D_801BFA0C of card D_801BF3F4, last first, one step per call
(D_801BFA16, from 10): a wait of 20 frames, then per file erase it (func_801B09AC), note its name
in D_801BF188, free its slot and close up the directory; 0x63 when done, 100 on an error
================
*/
void func_801B5144( void )
{
    // RULE-EXCEPTION: R30, i is erase's result, the file's slot and the loop's file in turn:
    // retail keeps all three in one register ($t1, a pseudo that lives across the cases); a
    // result local of its own goes to $v1 (3 words), a slot local of its own moves the loads
    // of case 15 (36 words)
    s32 i;

    switch ( D_801BFA16 ) {
    case 10:
        D_801BF3AC = 20;
        D_801BFA16++;
        break;
    case 11:
        if ( --D_801BF3AC <= 0 ) {
            D_801BFA16++;
        }
        break;
    case 12:
        D_801BF2D4 = 0;
        D_801BF2D8 = D_801BF3F4;
        D_801BF3AC = D_801BFA0C + D_801BFA0E;
        D_801BFA16++;
        break;
    case 13:
        sprintf( D_801BF35C, D_801B0368, D_801BF3F4 * 16,
                 D_801BE6C0[D_801BF3F4][--D_801BF3AC].unk_0 );
        func_801B09AC( D_801BF35C, 0 );
        D_801BFA16++;
        break;
    case 14:
        i = func_801B09AC( D_801BF35C, 1 );
        if ( i == 1 ) {
            D_801BFA16++;
        } else if ( i == 2 ) {
            D_801BFA16 = 100;
        }
        break;
    case 15:
        strcpy( D_801BF188[D_801BF2D4], D_801BE6C0[D_801BF3F4][D_801BF3AC].unk_0 );
        i = D_801BE6C0[D_801BF3F4][D_801BF3AC].unk_5A;
        D_801BF2D4++;
        D_801BF2E4[D_801BF3F4][i] = 0;
        for ( i = D_801BF3AC; i < D_801BF2E0[D_801BF3F4] - 1; i++ ) {
            D_801BE6C0[D_801BF3F4][i] = D_801BE6C0[D_801BF3F4][i + 1];
        }
        D_801BF2E0[D_801BF3F4]--;
        D_801BFA16++;
        break;
    case 16:
        D_801BFA16 = 13;
        if ( D_801BF3AC <= D_801BFA0C ) {
            D_801BFA16 = 0x63;
        }
        break;
    }
}

/*
================
func_801B55E0

Checks the card in port card, one step per call (D_801BFA08[card]): its info (a new card is
cleared), then its file system. Returns 1 once the state is final: 100 ready, 50 unformatted,
-1 no card or too many errors (30)
================
*/
s32 func_801B55E0( s32 card )
{
    s32 done;
    u32 ev;

    done = 0;
    switch ( D_801BFA08[card] ) {
    case 0:
        D_801BFA10 = 0;
        D_801BFA08[card]++;
        break;
    case 1:
        while ( _card_info( card * 16 ) != 1 ) {
        }
        D_801BFA08[card]++;
        break;
    case 2:
        ev = func_801B5818();
        if ( ev ) {
            if ( ev & 1 ) {
                D_801BFA08[card] = 10;
            } else if ( ev & 4 ) {
                D_801BFA08[card]++;
            } else if ( ev & 2 ) {
                D_801BFA08[card] = -1;
                done = 1;
            } else if ( ++D_801BFA10 < 30 ) {
                D_801BFA08[card] = 1;
            } else {
                D_801BFA08[card] = -1;
                done = 1;
            }
        }
        break;
    case 3:
        _new_card();
        while ( _card_write( card * 16, 0x3F, NULL ) != 1 ) {
        }
        ev = func_801B5924();
        if ( ev ) {
            if ( ev & 1 ) {
                D_801BFA08[card] = 10;
            } else if ( ++D_801BFA10 < 30 ) {
                D_801BFA08[card] = 1;
            } else {
                D_801BFA08[card] = -1;
                done = 1;
            }
        }
        break;
    case 10:
        while ( _card_load( card * 16 ) != 1 ) {
        }
        D_801BFA08[card]++;
        break;
    case 11:
        ev = func_801B5818();
        if ( ev ) {
            if ( ev & 1 ) {
                D_801BFA08[card] = 100;
                done = 1;
            } else if ( ev & 4 ) {
                D_801BFA08[card] = 50;
                done = 1;
            } else if ( ++D_801BFA10 < 30 ) {
                D_801BFA08[card] = 1;
            } else {
                D_801BFA08[card] = -1;
                done = 1;
            }
        }
        break;
    }
    return done;
}

/*
================
func_801B5818

The last memory card event (func_801B583C), kept in D_801BFA18 when there is one
================
*/
u32 func_801B5818( void )
{
    if ( D_801BE490 ) {
        D_801BFA18 = D_801BE490;
    }
    return D_801BE490;
}

/*
================
func_801B583C

Polls the SwCARD events: D_801BE490 gets 1 (end of i/o), 4 (new card), 2 (time out) or 8
(error); returns 1 on a time out
================
*/
s32 func_801B583C( void )
{
    D_801BE490 = 0;
    if ( !D_801BE494 ) {
        return 0;
    }
    if ( TestEvent( D_801BF3C4 ) ) {
        func_801B0A1C();
        D_801BE490 = 1;
    } else if ( TestEvent( D_801BF3D0 ) ) {
        func_801B0A1C();
        D_801BE490 = 4;
    } else if ( TestEvent( D_801BF3CC ) ) {
        func_801B0A1C();
        D_801BE490 = 2;
    } else if ( TestEvent( D_801BF3C8 ) ) {
        func_801B0A1C();
        D_801BE490 = 8;
    }
    return ( D_801BE490 >> 1 ) & 1;
}

/*
================
func_801B5924

Waits for an HwCARD event: 1 end of i/o, 2 time out, 4 new card, 8 error (the sample's
_card_event_x)
================
*/
s32 func_801B5924( void )
{
    while ( 1 ) {
        if ( TestEvent( D_801BF3D4 ) ) {
            return 1;
        }
        if ( TestEvent( D_801BF3DC ) ) {
            return 2;
        }
        if ( TestEvent( D_801BF3E0 ) ) {
            return 4;
        }
        if ( TestEvent( D_801BF3D8 ) ) {
            return 8;
        }
    }
}

/*
================
func_801B599C

Copies the overlay's character and item names over the game's
================
*/
void func_801B599C( void )
{
    s32 i;

    for ( i = 0; i < 4; i++ ) {
        strcpy( D_80011ABC[i], D_801BE33C[i] );
    }
    for ( i = 0; i < 64; i++ ) {
        strcpy( D_80016524[i] + 1, D_801BE23C[i] );
    }
}

void func_801B5A40(void) {
}
