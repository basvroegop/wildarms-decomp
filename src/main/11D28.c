// 11D28.c -- screen set-up and the file layer (CD and PCsim host); placeholder unit name (R7)

#include "common.h"
#include <libapi.h>
#include <libcd.h>
#include <strings.h>
#include "main/main.h"

CdlLOC          *D_800D2580 = (CdlLOC *)0x80011020;
unk807F0000_t   *D_800D2584 = (unk807F0000_t *)0x807F0000;

u8              D_800D2EFC;         /* .sbss commons: this unit reaches them through $gp */
s32             D_800D2CD4;
unkFileEntry_t  *D_800D2D80;
s32             *D_800D2D90;
s32             *D_800D2D94;
CdlLOC          *D_800D2CE4;
CdlLOC          *D_800D2CE8;
CdlLOC          *D_800D2D48;
CdlLOC          *D_800D2D88;
CdlLOC          *D_800D2DA8;
u16             *D_800D2EA0;
u16             *D_800D2EA4;
u16             *D_800D2EB8;
u16             *D_800D2EDC;
u16             *D_800D2EEC;

/*
================
func_80022948

Sets the background colour of both draw environments
================
*/
void func_80022948( u8 r, u8 g, u8 b )
{
    D_80104D20[0].draw.r0 = D_80104D20[1].draw.r0 = r;
    D_80104D20[0].draw.g0 = D_80104D20[1].draw.g0 = g;
    D_80104D20[0].draw.b0 = D_80104D20[1].draw.b0 = b;
}

/*
================
func_80022980
================
*/
void func_80022980( s32 arg0 )
{
    D_800D2EFC = arg0;
}

#ifdef NON_MATCHING
// NON_MATCHING: exact if D_800D3024 is volatile (retail keeps its store ahead of the volatile
// stores to D_800D300C and D_801322B8; as a plain object GCC schedules it after them). The only
// evidence for volatile is this store order, so the declaration is left plain: deferred
// (AGENTS.md, "Uitgestelde besluiten").
/*
================
func_8002298C

Sets up the screen: the settings' screen size and offset, both frame buffers, the frame counters,
and clears VRAM
================
*/
void func_8002298C( void )
{
    RECT    rect;

    D_80134268.unk_4 = 5;
    D_80134268.unk_C = 320;
    D_80134268.unk_E = 232;
    D_80120240.unk_18 = D_800C7620;
    D_80134268.unk_0 = 0;
    D_80134268.unk_1 = 0;
    D_80134268.unk_3 = 0;
    D_80134268.unk_5 = 0;
    D_80134268.unk_2 = 0;
    D_80134268.unk_6 = 0;
    D_80134268.unk_8 = 0;
    D_80134268.unk_A = 0;
    SetDefDrawEnv( &D_80104D20[0].draw, 0, 0, 320, 232 );
    SetDefDrawEnv( &D_80104D20[1].draw, 0, D_80134268.unk_E, D_80134268.unk_C, D_80134268.unk_E );
    SetDefDispEnv( &D_80104D20[0].disp, 0, D_80134268.unk_E, D_80134268.unk_C, D_80134268.unk_E );
    SetDefDispEnv( &D_80104D20[1].disp, 0, 0, D_80134268.unk_C, D_80134268.unk_E );
    D_80104D20[0].draw.isbg = D_80104D20[1].draw.isbg = 1;
    D_80104D20[0].draw.dtd = D_80104D20[1].draw.dtd = 0;
    D_80104D20[0].disp.screen.y = D_80104D20[1].disp.screen.y = 0;
    D_80104D20[0].disp.screen.x = D_80104D20[1].disp.screen.x = 0;
    D_80104D20[0].disp.screen.w = D_80104D20[1].disp.screen.w = 256;
    D_80104D20[0].disp.screen.h = D_80104D20[1].disp.screen.h = D_80134268.unk_E;
    func_80022948( 0, 0, 0 );
    D_800D3024 = 0;
    D_800D300C = 0;
    D_801322B8.unk_0 = D_801322B8.unk_8 = 0;
    D_80104F00 = 1;
    D_800D3014 = 15;
    D_80104F04 = 0;
    D_80104F08 = 0;
    setRECT( &rect, 0, 0, 1024, D_80134268.unk_E * 2 );
    ClearImage( &rect, 0, 0, 0 );
    DrawSync( 0 );
}
#else
INCLUDE_ASM("asm/main/nonmatchings/11D28", func_8002298C);
#endif

#ifdef NON_MATCHING
// NON_MATCHING: 0x14 bytes short. Retail keeps left and top apart from left - 32 and top - 32
// and adds them to each ( x - 32 ) term; GCC here reassociates left + ( x - 32 ) into
// ( left - 32 ) + x, sharing the D_800D2FE0 value. The source form that blocks it is open.
/*
================
func_80022BB8

Sets the bounds around the screen centre: the screen's, and those of the two records
D_8012D288[0] and [1]
================
*/
void func_80022BB8( void )
{
    s16     w;
    s16     h;
    s32     left;
    s32     top;

    w = D_800D3064;
    h = D_800D3066;
    left = -w / 2;
    top = -h / 2;
    D_800D2FE0 = left - 32;
    D_800D2FE2 = w / 2 + 32;
    D_800D2FE8 = h / 2 + 64;
    D_800D2FE4 = top - 32;
    D_800D2FE6 = left + ( D_8012D288[0].unk_8 - 32 );
    D_800D2FF2 = top + ( D_8012D288[0].unk_A - 32 );
    D_800D2FF0 = left + ( D_8012D288[0].unk_8 + 32 ) + D_8012D288[0].unk_4 * 16;
    D_800D2FFA = top + ( D_8012D288[0].unk_A + 64 ) + D_8012D288[0].unk_6 * 16;
    D_800D2FF8 = left + ( D_8012D288[1].unk_8 - 32 );
    D_800D2FFE = top + ( D_8012D288[1].unk_A - 32 );
    D_800D2FFC = left + ( D_8012D288[1].unk_8 + 32 ) + D_8012D288[1].unk_4 * 16;
    D_800D3008 = top + ( D_8012D288[1].unk_A + 64 ) + D_8012D288[1].unk_6 * 16;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/11D28", func_80022BB8);
#endif

/*
================
func_80022D28

Sets the GTE screen offset, shaken by the D_800C7620 offsets, and the projection distance
================
*/
void func_80022D28( void )
{
    s32     x;
    s32     y;
    s32     h;

    if ( ( D_800D2C50 & 0x40000000 )
         || ( ( D_800D2C50 & 0x20000000 ) && D_801136AC[D_800D2C84] == 13 ) ) {
        SetGeomOffset( D_80134268.unk_8 + 160, D_80134268.unk_A + 120 );
        h = 512;
    } else {
        x = D_800C7620[D_80120240.unk_1C.half.unk_0] + 160;
        y = D_800C7620[D_80120240.unk_20.half.unk_0] + 120;
        SetGeomOffset( D_80134268.unk_8 + x, D_80134268.unk_A + y );
        h = D_800D3068;
    }
    SetGeomScreen( h );
}

#ifdef NON_MATCHING
// NON_MATCHING: same stores and branches, register/schedule wall. Retail loads the four settings
// halfwords with lhu (sign-extending unk_E for the multiply with sll/sra, testing unk_8's sign
// with srl 15) and has an 0x18-byte frame; plain member reads give lh, a bgez test and 0x20, and
// s16 locals for them do not change it. The source form behind the HImode loads is open
/*
================
func_80022E0C

Sets the draw area D_80120230[0] to the settings' screen in frame buffer frame (below its 8-line
top border), clipped to the frame buffer, then the GTE screen offset
================
*/
void func_80022E0C( s32 frame )
{
    s16 top;
    s16 bottom;
    s16 y;

    top = D_80134268.unk_E * frame + 8;
    bottom = D_80134268.unk_E - 8;
    y = D_80134268.unk_A + top;
    D_80120230[0].x = D_80134268.unk_8;
    D_80120230[0].w = D_80134268.unk_C - D_80134268.unk_8;
    D_80120230[0].h = bottom - D_80134268.unk_A;
    D_80120230[0].y = y;
    if ( D_80134268.unk_8 < 0 ) {
        D_80120230[0].x = 0;
        D_80120230[0].w = D_80134268.unk_C + D_80134268.unk_8;
    }
    if ( y < top ) {
        D_80120230[0].y = top;
        D_80120230[0].h = bottom - ( top - y );
    }
    func_80022D28();
}
#else
INCLUDE_ASM("asm/main/nonmatchings/11D28", func_80022E0C);
#endif

/*
================
func_80022EE0

Puts the display and draw environments of frame buffer frame (both of frame buffer 0 and 1 while
D_800D2C50 bit 0x4000000 is set) and applies the display mask
================
*/
void func_80022EE0( u_long *ot, s32 frame )
{
    if ( D_800D2C50 & 0x4000000 ) {
        D_80104D20[0].draw.isbg = 0;
        D_80104D20[1].draw.isbg = 0;
        PutDispEnv( &D_80104D20[1].disp );
        PutDrawEnv( &D_80104D20[0].draw );
    } else {
        D_80104D20[0].draw.dtd = D_80104D20[1].draw.dtd = ( D_800D2C50 & 0x40000000 ) != 0;
        D_80104D20[0].draw.isbg = D_80104D20[1].draw.isbg = !( D_800D2C50 & 0x80000000 );
        PutDispEnv( &D_80104D20[frame].disp );
        PutDrawEnv( &D_80104D20[frame].draw );
    }
    if ( D_80104F00 != D_80104F04 ) {
        D_80104F04 = D_80104F00;
        SetDispMask( D_80104F00 );
    }
}

/*
================
func_80022FC8

The CD path prefix: the demo directory on demo builds (D_800D2C86 bit 0x2)
================
*/
void func_80022FC8( char *path )
{
    if ( D_800D2C86 & 0x2 ) {
        strcpy( path, "\\DEMO1" );
    } else {
        strcpy( path, "" );
    }
}

/*
================
func_80023030

Builds the path of a file from its directory, name and extension: on the CD while D_800D2C4E bit
0x40 is set, else on the PCsim host
================
*/
char *func_80023030( char *path, char *dir, char *name, char *ext )
{
    if ( D_800D2C4E & 0x40 ) {
        func_80022FC8( path );
        strcat( path, dir );
        strcat( path, name );
        strcat( path, ext );
        strcat( path, ";1" );
    } else {
        strcpy( path, "sim:\\AF_E.CD" );
        strcat( path, dir );
        strcat( path, name );
        strcat( path, ext );
    }
    return path;
}

/*
================
func_80023134

Finds name on the CD; returns loc with its position, or NULL
================
*/
CdlLOC *func_80023134( char *name, CdlLOC *loc )
{
    CdlFILE file;

    if ( CdSearchFile( &file, name ) ) {
        *loc = file.pos;
        return loc;
    }
    return NULL;
}

u_long          *D_800D2598 = NULL;
volatile s32    D_800D259C = 0;     // volatile: counted down by the ready callback func_80023188,
                                    // waited on by func_800233B0
s32             D_800D25A0 = 2;

/*
================
func_80023188

The CD ready callback of func_8002356C: takes one sector per data ready
================
*/
void func_80023188( u_char intr, u_char *result )
{
    if ( D_800D259C <= 0 ) {
        return;
    }
    if ( intr == CdlDiskError ) {
        D_800D259C = -1;
        return;
    }
    CdGetSector( D_800D2598, 512 );
    D_800D259C--;
    D_800D2598 += 512;
}

/*
================
func_800231F0
================
*/
void func_800231F0( u_char intr, u_char *result )
{
    if ( intr == CdlDiskError || intr == CdlComplete ) {
        D_800D25A0 = intr;
    } else {
        D_800D25A0 = 0;
    }
}

#ifdef NON_MATCHING
// NON_MATCHING: same CFG, size, calls and stores. Register wall, open: retail copies the address
// of D_8011FBA0 from $v0 into $a0 before the pointer stores (one move more), and holds
// D_800D2584 in $v0 where this holds it in $v1. Tried: id set at the top (no copy, 4 bytes
// short), the file id pointers through id (same), an indexed loop (GCC reverses it).
/*
================
func_80023220

Sets up the file tables: the file id lists, and on the PCsim host, the name tables at
D_800D2584 (a file entry with no directory has no CD position)
================
*/
void func_80023220( void )
{
    s32             i;
    u16             *id;
    unkFileEntry_t  *entry;

    D_800D2EEC = &D_8011FBA0[2];
    D_800D2EB8 = &D_8011FBA0[16];
    D_800D2EDC = &D_8011FBA0[23];
    D_800D2EA4 = &D_8011FBA0[0];
    D_800D2EA0 = &D_8011FBA0[17];
    D_800D2DA8 = &D_800D2580[2];
    D_800D2D48 = &D_800D2580[16];
    D_800D2CE8 = &D_800D2580[0];
    D_800D2D88 = &D_800D2580[23];
    D_800D2CE4 = &D_800D2580[17];
    id = D_8011FBA0;
    for ( i = 0; i < 256; i++ ) {
        *id++ = i;
    }
    if ( D_800D2C4E & 0x40 ) {
        return;
    }
    D_800D2D80 = (unkFileEntry_t *)( (char *)D_800D2584 + D_800D2584->unk_8 );
    D_800D2D90 = (s32 *)( (char *)D_800D2584 + D_800D2584->unk_0 );
    D_800D2D94 = (s32 *)( (char *)D_800D2584 + D_800D2584->unk_4 );
    entry = D_800D2D80;
    for ( i = 0; i < 256; i++, entry++ ) {
        if ( entry->unk_0 == 0 ) {
            *(u_long *)&D_800D2580[i] = 0;
        }
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/11D28", func_80023220);
#endif

/*
================
func_80023314

Polls the CD: 1 while busy, 0 when done, -1 on an error; 0 off the CD
================
*/
s32 func_80023314( void )
{
    s32     ret;

    ret = 0;
    if ( ( D_800D2C4E & 0xC0 ) == 0xC0 ) {
        ret = CdSync( 1, D_800D2F78 );
        if ( ret == CdlNoIntr ) {
            ret = 1;
        } else if ( ret == CdlComplete ) {
            ret = 0;
        } else if ( ret == CdlDiskError ) {
            ret = -1;
        }
    }
    return ret;
}

/*
================
func_8002338C

The sectors func_8002356C still has to read from the CD
================
*/
s32 func_8002338C( void )
{
    s32     ret;

    ret = 0;
    if ( ( D_800D2C4E & 0xC0 ) == 0xC0 ) {
        ret = D_800D259C;
    }
    return ret;
}

/*
================
func_800233B0

Waits for the CD: for the read of func_8002356C, or else for the command
================
*/
s32 func_800233B0( s32 read )
{
    s32     ret;

    ret = 0;
    if ( ( D_800D2C4E & 0xC0 ) == 0xC0 ) {
        if ( read ) {
            while ( D_800D259C > 0 ) {
                // the ready callback counts the sectors down
            }
            ret = D_800D259C;
        } else {
            for ( ;; ) {
                ret = CdSync( 1, D_800D2F78 );
                if ( ret == CdlComplete ) {
                    ret = 0;
                    break;
                }
                if ( ret == CdlDiskError ) {
                    ret = -1;
                    break;
                }
            }
        }
    }
    return ret;
}

/*
================
func_80023448

Seeks to the start of file *id
================
*/
s32 func_80023448( u16 *id )
{
    if ( D_800D2C4E & 0x80 ) {
        func_800634B8();
        if ( D_800D2C4E & 0x40 ) {
            CdControlF( CdlSeekL, (u_char *)&D_800D2580[*id] );
            return 1;
        }
        D_800D2CD4 = 0;
    }
    return 1;
}

/*
================
func_800234C0

Seeks to offset bytes into file *id
================
*/
s32 func_800234C0( u16 *id, s32 offset )
{
    CdlLOC  loc;

    if ( D_800D2C4E & 0x80 ) {
        func_800634B8();
        if ( D_800D2C4E & 0x40 ) {
            CdIntToPos( CdPosToInt( &D_800D2580[*id] ) + offset / 2048, &loc );
            CdControlF( CdlSeekL, (u_char *)&loc );
            return 1;
        }
        D_800D2CD4 = offset;
    }
    return 1;
}

/*
================
func_8002356C

Reads size bytes of file *id at the position of the last seek: on the CD in the background (see
func_80023188), on the PCsim host at once
================
*/
void func_8002356C( u16 *id, u_long *buf, s32 size )
{
    char            path[104];
    u_char          mode;
    s32             sectors;
    s32             fd;
    unkFileEntry_t  *entry;

    if ( !( D_800D2C4E & 0x80 ) ) {
        return;
    }
    if ( D_800D2C4E & 0x40 ) {
        sectors = ( size + 2047 ) / 2048;
        mode = CdlModeSpeed;
        CdControlF( CdlSetmode, &mode );
        CdReadyCallback( func_80023188 );
        D_800D2598 = buf;
        D_800D259C = sectors;
        CdControlF( CdlReadN, NULL );
        return;
    }
    entry = &D_800D2D80[*id];
    // the offsets are relocated as integers (retail adds the base second)
    func_80023030( path, (char *)( D_800D2D90[entry->unk_0] + (u_long)D_800D2584 ),
                   (char *)( entry->unk_4 + (u_long)D_800D2584 ),
                   (char *)( D_800D2D94[entry->unk_1] + (u_long)D_800D2584 ) );
    fd = open( path, 1 );
    if ( fd == -1 ) {
        return;
    }
    lseek( fd, D_800D2CD4, 0 );
    read( fd, buf, size );
    close( fd );
}

/*
================
func_800236A0

Reads size bytes of the PCsim host file dir name into buf
================
*/
void func_800236A0( char *dir, char *name, void *buf, s32 size )
{
    char    path[104];
    s32     fd;

    strcpy( path, "sim:" );
    strcat( path, dir );
    strcat( path, name );
    fd = open( path, 1 );
    if ( fd == -1 ) {
        return;
    }
    lseek( fd, 0, 0 );
    read( fd, buf, size );
    close( fd );
}
