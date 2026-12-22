// cd_file.c -- the file layer (CD and PCsim host)
// Also linked into SCUS_946.08 and OPENING.EXE (reports/units.md, section 9).
// Starts at file offset 0x123A8 of WILDARMS.EXE (its place in the other programs: their
// config/*.yaml), formerly 123A8.c; the file name is invented (R7).

#include "common.h"
#include <libapi.h>
#include <libcd.h>
#include <strings.h>
#include "main/main.h"

CdlLOC          *fileLocs = (CdlLOC *)0x80011020;
hostNameTable_t *hostNames = (hostNameTable_t *)0x807F0000;

s32             hostOffset;         /* .sbss commons: this unit reaches them through $gp */
hostFile_t      *hostFiles;
s32             *hostDirs;
s32             *hostExts;
CdlLOC          *binLocs;
CdlLOC          *exeLocs;
CdlLOC          *stgLocs;
CdlLOC          *streamLocs;
CdlLOC          *sysLocs;
u16             *binFileIds;
u16             *exeFileIds;
u16             *stgFileIds;
u16             *streamFileIds;
u16             *sysFileIds;

/*
================
Cd_GetRootDir

The CD path prefix: the demo directory on a demo disc (DEMOF_DISC)
================
*/
void Cd_GetRootDir( char *path )
{
    if ( demoMode & DEMOF_DISC ) {
        strcpy( path, "\\DEMO1" );
    } else {
        strcpy( path, "" );
    }
}

/*
================
Cd_MakePath

Builds the path of a file from its directory, name and extension: on the CD under SYSF_CD, else
on the PCsim host
================
*/
char *Cd_MakePath( char *path, char *dir, char *name, char *ext )
{
    if ( sysFlags & SYSF_CD ) {
        Cd_GetRootDir( path );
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
Cd_FindFile

Finds name on the CD; returns loc with its position, or NULL
================
*/
CdlLOC *Cd_FindFile( char *name, CdlLOC *loc )
{
    CdlFILE file;

    if ( CdSearchFile( &file, name ) ) {
        *loc = file.pos;
        return loc;
    }
    return NULL;
}

u_long          *cdReadBuf = NULL;  // where Cd_ReadyCallback puts the next sector
volatile s32    cdReadLeft = 0;     // volatile: counted down by the ready callback
                                    // Cd_ReadyCallback, waited on by Cd_Wait; -1 after a disk
                                    // error
s32             cdSyncStatus = 2;   // the last status Cd_SyncCallback saw (CdlComplete at first)

/*
================
Cd_ReadyCallback

The CD ready callback of Cd_Read: takes one sector per data ready
================
*/
void Cd_ReadyCallback( u_char intr, u_char *result )
{
    if ( cdReadLeft <= 0 ) {
        return;
    }
    if ( intr == CdlDiskError ) {
        cdReadLeft = -1;
        return;
    }
    CdGetSector( cdReadBuf, 512 );
    cdReadLeft--;
    cdReadBuf += 512;
}

/*
================
Cd_SyncCallback

A CD sync callback: keeps the status of a finished command (none of the three programs installs
it)
================
*/
void Cd_SyncCallback( u_char intr, u_char *result )
{
    if ( intr == CdlDiskError || intr == CdlComplete ) {
        cdSyncStatus = intr;
    } else {
        cdSyncStatus = 0;
    }
}

/* Clears CD position loc, as one word (invented name, R7) */
// RULE-EXCEPTION: R4, decision K: the four bytes of a CdlLOC cleared as one word. Measured in
// Cd_InitFiles (retail 0xF4 bytes): four byte stores give 0x100 bytes; fileLocs as a union of
// CdlLOC and u_long (or an s32 table) gives 0xEC: GCC 2.7 then hoists the load of fileLocs out
// of the loop, where retail reloads it after each store, as only the store through the
// position's address gives
#define clearCdLoc( loc )       ( *(u_long *)( loc ) = 0 )

/*
================
Cd_InitFiles

Sets up the file tables: the file id lists, and on the PCsim host, the name tables at
hostNames (a file entry with no directory has no CD position)
================
*/
void Cd_InitFiles( void )
{
    s32             i;
    u16             *id;
    hostFile_t  *entry;

    exeFileIds = &fileIds[FILE_EXE];
    sysFileIds = &fileIds[FILE_SYS];
    stgFileIds = &fileIds[FILE_STG];
    streamFileIds = &fileIds[FILE_STREAM];
    binFileIds = &fileIds[FILE_BIN];
    sysLocs = &fileLocs[FILE_SYS];
    stgLocs = &fileLocs[FILE_STG];
    exeLocs = &fileLocs[FILE_EXE];
    streamLocs = &fileLocs[FILE_STREAM];
    binLocs = &fileLocs[FILE_BIN];
    id = fileIds;
    for ( i = 0; i < FILE_COUNT; i++ ) {
        *id++ = i;
    }
    if ( sysFlags & SYSF_CD ) {
        return;
    }
    hostDirs = (s32 *)( (char *)hostNames + hostNames->dirs );
    hostExts = (s32 *)( (char *)hostNames + hostNames->exts );
    hostFiles = (hostFile_t *)( (char *)hostNames + hostNames->files );
    entry = hostFiles;
    for ( i = 0; i < FILE_COUNT; i++, entry++ ) {
        if ( entry->dir == 0 ) {
            clearCdLoc( &fileLocs[i] );
        }
    }
}

/*
================
Cd_Poll

Polls the CD: 1 while busy, 0 when done, -1 on an error; 0 off the CD
================
*/
s32 Cd_Poll( void )
{
    s32     ret;

    ret = 0;
    if ( ( sysFlags & ( SYSF_FILES | SYSF_CD ) ) == ( SYSF_FILES | SYSF_CD ) ) {
        ret = CdSync( 1, cdResult );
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
Cd_SectorsLeft

The sectors Cd_Read still has to read from the CD
================
*/
s32 Cd_SectorsLeft( void )
{
    s32     ret;

    ret = 0;
    if ( ( sysFlags & ( SYSF_FILES | SYSF_CD ) ) == ( SYSF_FILES | SYSF_CD ) ) {
        ret = cdReadLeft;
    }
    return ret;
}

/*
================
Cd_Wait

Waits for the CD: for the read of Cd_Read, or else for the command
================
*/
s32 Cd_Wait( s32 read )
{
    s32     ret;

    ret = 0;
    if ( ( sysFlags & ( SYSF_FILES | SYSF_CD ) ) == ( SYSF_FILES | SYSF_CD ) ) {
        if ( read ) {
            while ( cdReadLeft > 0 ) {
                // the ready callback counts the sectors down
            }
            ret = cdReadLeft;
        } else {
            for ( ;; ) {
                ret = CdSync( 1, cdResult );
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
Cd_Seek

Seeks to the start of file *id
================
*/
s32 Cd_Seek( u16 *id )
{
    if ( sysFlags & SYSF_FILES ) {
        Snd_StopXaTracks();
        if ( sysFlags & SYSF_CD ) {
            CdControlF( CdlSeekL, (u_char *)&fileLocs[*id] );
            return 1;
        }
        hostOffset = 0;
    }
    return 1;
}

/*
================
Cd_SeekAt

Seeks to offset bytes into file *id
================
*/
s32 Cd_SeekAt( u16 *id, s32 offset )
{
    CdlLOC  loc;

    if ( sysFlags & SYSF_FILES ) {
        Snd_StopXaTracks();
        if ( sysFlags & SYSF_CD ) {
            CdIntToPos( CdPosToInt( &fileLocs[*id] ) + offset / 2048, &loc );
            CdControlF( CdlSeekL, (u_char *)&loc );
            return 1;
        }
        hostOffset = offset;
    }
    return 1;
}

/*
================
Cd_Read

Reads size bytes of file *id at the position of the last seek: on the CD in the background (see
Cd_ReadyCallback), on the PCsim host at once
================
*/
void Cd_Read( u16 *id, u_long *buf, s32 size )
{
    char            path[104];
    u_char          mode;
    s32             sectors;
    s32             fd;
    hostFile_t  *entry;

    if ( !( sysFlags & SYSF_FILES ) ) {
        return;
    }
    if ( sysFlags & SYSF_CD ) {
        sectors = ( size + 2047 ) / 2048;
        mode = CdlModeSpeed;
        CdControlF( CdlSetmode, &mode );
        CdReadyCallback( Cd_ReadyCallback );
        cdReadBuf = buf;
        cdReadLeft = sectors;
        CdControlF( CdlReadN, NULL );
        return;
    }
    entry = &hostFiles[*id];
    // the offsets are relocated as integers (retail adds the base second)
    Cd_MakePath( path, (char *)( hostDirs[entry->dir] + (u_long)hostNames ),
                   (char *)( entry->name + (u_long)hostNames ),
                   (char *)( hostExts[entry->ext] + (u_long)hostNames ) );
    fd = open( path, 1 );
    if ( fd == -1 ) {
        return;
    }
    lseek( fd, hostOffset, 0 );
    read( fd, buf, size );
    close( fd );
}

/*
================
Cd_ReadHost

Reads size bytes of the PCsim host file dir name into buf
================
*/
void Cd_ReadHost( char *dir, char *name, void *buf, s32 size )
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
