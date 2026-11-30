// 123A8.c -- the file layer (CD and PCsim host); placeholder unit name (R7; boundary evidence
// in reports/units.md)
// Also linked into SCUS_946.08 and OPENING.EXE (reports/units.md, section 9).

#include "common.h"
#include <libapi.h>
#include <libcd.h>
#include <strings.h>
#include "main/main.h"

CdlLOC          *D_800D2580 = (CdlLOC *)0x80011020;
unk807F0000_t   *D_800D2584 = (unk807F0000_t *)0x807F0000;

s32             D_800D2CD4;         /* .sbss commons: this unit reaches them through $gp */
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
// NON_MATCHING: byte-exact draft, parked on the deferred row "CVECTOR/DVECTOR als woord
// gebruikt": it clears a missing file's CD position as a word through a cast-pun of the CdlLOC
// (R4). The table is words (boot fills it as words, with -1 at the end), but neither a union
// member nor an s32 table gives retail's reload of D_800D2580 after each store: GCC 2.7 then
// hoists the load out of the loop. Only the pun of the CdlLOC address keeps the reload.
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

    D_800D2EA4 = &D_8011FBA0[0];
    D_800D2EEC = &D_8011FBA0[2];
    D_800D2EB8 = &D_8011FBA0[16];
    D_800D2EDC = &D_8011FBA0[23];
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
    D_800D2D90 = (s32 *)( (char *)D_800D2584 + D_800D2584->unk_0 );
    D_800D2D94 = (s32 *)( (char *)D_800D2584 + D_800D2584->unk_4 );
    D_800D2D80 = (unkFileEntry_t *)( (char *)D_800D2584 + D_800D2584->unk_8 );
    entry = D_800D2D80;
    for ( i = 0; i < 256; i++, entry++ ) {
        if ( entry->unk_0 == 0 ) {
            *(u_long *)&D_800D2580[i] = 0;
        }
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/123A8", func_80023220);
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
