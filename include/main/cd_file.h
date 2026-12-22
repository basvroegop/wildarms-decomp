// cd_file.h -- what cd_file.c defines: the file layer (CD and PCsim host)

#ifndef MAIN_CD_FILE_H
#define MAIN_CD_FILE_H

#include "common.h"
#include <libcd.h>

// sysFlags (game_state.h; boot writes 0xD8 into the setting byte it is copied from): where the
// files come from. Under SYSF_FILES they are read by file id (Cd_Seek, Cd_Read): from the CD
// under SYSF_CD, else from the PCsim host's copy of the disc (sim:\AF_E.CD). Without it, the
// callers read them by name from the host (Cd_ReadHost) or copy them from memory a development
// kit loaded (btl_main's battle loader). The others are main's own (invented names, R7)
#define SYSF_METER              0x4         // the debug meter (Sys_DrawMeter)
#define SYSF_CARD_SCREEN        0x10        // main opens the memory card's screen as it starts
                                            // (Game_Restart), as with a button held
#define SYSF_DEBUG_KEY          0x20        // debugging, toggled by the pad (Sys_DebugKeys)
#define SYSF_DEBUG              0x22        // debugging: this bit or 0x2, set by no one found
#define SYSF_CD                 0x40
#define SYSF_FILES              0x80

// The file ids: the order of boot's file list (boot_main's bootFiles), by which boot fills fileLocs
// at 0x80011020 for the next program; the id lists start at the first file of a directory
// (Cd_InitFiles). The names are the disc's files (invented names for the constants, R7)
#define FILE_COUNT              256     // fileLocs and fileIds; the list has 51 files
#define FILE_EXE                0       // \EXE\: OPENING.EXE, WILDARMS.EXE
#define FILE_SYS                2       // \SYS\: SY0.BIN ... CH_H.BIN
#define FILE_STG                16      // \BIN\CDSTG.BIN, the map programs
#define FILE_BIN                17      // \BIN\: CDFLR.BIN ... CDEF.BIN
#define FILE_STREAM             23      // \STR\ (WAOP, WAPROMO, WAEND) and \IXA\ (M00 ... E90)

// in exeFileIds
#define EXE_OPENING             0       // OPENING.EXE
#define EXE_WILDARMS            1       // WILDARMS.EXE (opening loads it to 0x80011420)

// in sysFileIds (the ones the C names)
#define SYS_SY0                 0       // SY0.BIN
#define SYS_SY1                 1       // SY1.BIN
#define SYS_PC0                 2       // PC0.BIN
#define SYS_PC1                 3       // PC1.BIN
#define SYS_UT0_OVR             4       // UT0.OVR, the memory card overlay (module ut0)
#define SYS_UT0                 5       // UT0.BIN; UT1.BIN, UT2.BIN after it
#define SYS_OP0                 8       // OP0.BIN, the title's images (opening)
#define SYS_CH                  9       // CH_R, CH_Z, CH_T, CH_S, CH_H.BIN, one per character

// in binFileIds (btl_main's battle loader)
#define BIN_CDFLR               0       // CDFLR.BIN, the battle fields (0x3A000 each)
#define BIN_CDPL00              1       // CDPL00.BIN, the party's models
#define BIN_CDPL01              2       // CDPL01.BIN, the same for the other party
#define BIN_CDEN                3       // CDEN.BIN, the enemies (0x47800 each)
#define BIN_CDGD                4       // CDGD.BIN, the Guardians (0x2D000 each)
#define BIN_CDEF                5       // CDEF.BIN, the battle overlays at 0x8017C000 (0x7000 each)

// The header of the PCsim host's name tables at hostNames (0x807F0000, in a development kit's
// memory): byte offsets from the header (invented names, R7)
typedef struct {
    s32     dirs;                   // the directory name offsets (s32 each)
    s32     exts;                   // the extension name offsets (s32 each)
    s32     files;                  // the file entries (hostFile_t), per file id
} hostNameTable_t;

// one file of the PCsim host's name tables, per file id (invented names, R7)
typedef struct {
    s8      dir;                    // directory; 0: the file is not there
    s8      ext;                    // extension
    u8      unk_2[0x2];
    s32     name;                   // byte offset of the name
} hostFile_t;

extern CdlLOC           *fileLocs;          // .sdata: the CD position per file id (0x80011020,
                                            // filled by boot)
extern hostNameTable_t  *hostNames;         // .sdata: the PCsim host's name tables

// .sbss commons defined here: the file id lists, pointers into fileIds (fld_layer reads exeFileIds
// and streamFileIds, btl_main binFileIds)
extern u16              *exeFileIds;        // from FILE_EXE
extern u16              *sysFileIds;        // from FILE_SYS
extern u16              *stgFileIds;        // FILE_STG
extern u16              *binFileIds;        // from FILE_BIN
extern u16              *streamFileIds;     // from FILE_STREAM
extern CdlLOC           *streamLocs;        // fileLocs from FILE_STREAM: the XA tracks' files
                                            // (snd_driver's Snd_StepXa)

// read only by this unit's C so far (owners open: .bss commons)
extern u_char           cdResult[8];        // CdSync result
extern u16              fileIds[FILE_COUNT];    // file ids 0..255, for the file id lists

//
// cd_file.c
//
void    Cd_GetRootDir( char *path );
char    *Cd_MakePath( char *path, char *dir, char *name, char *ext );
CdlLOC  *Cd_FindFile( char *name, CdlLOC *loc );
void    Cd_ReadyCallback( u_char intr, u_char *result );
void    Cd_SyncCallback( u_char intr, u_char *result );
void    Cd_InitFiles( void );
s32     Cd_Poll( void );
s32     Cd_SectorsLeft( void );
s32     Cd_Wait( s32 read );
s32     Cd_Seek( u16 *id );
s32     Cd_SeekAt( u16 *id, s32 offset );
void    Cd_Read( u16 *id, u_long *buf, s32 size );
void    Cd_ReadHost( char *dir, char *name, void *buf, s32 size );

#endif /* MAIN_CD_FILE_H */
