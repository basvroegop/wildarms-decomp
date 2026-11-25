// 11D28.h -- what 11D28.c defines: the screen set-up and the file layer (CD and PCsim host)

#ifndef MAIN_11D28_H
#define MAIN_11D28_H

#include "common.h"
#include <libcd.h>

// The draw and display environments of one frame buffer, two at D_80104D20 (placeholder names,
// R7)
typedef struct {
    DRAWENV draw;
    DISPENV disp;
} unk80104D20_t;

// The header of the PCsim host's name tables at D_800D2584: byte offsets from the header
// (placeholder names, R7)
typedef struct {
    s32     unk_0;                  // the directory name offsets (s32 each)
    s32     unk_4;                  // the extension name offsets (s32 each)
    s32     unk_8;                  // the file entries (unkFileEntry_t)
} unk807F0000_t;

// one file of the PCsim host's name tables, per file id (placeholder names, R7)
typedef struct {
    s8      unk_0;                  // directory; 0: the file is not there
    s8      unk_1;                  // extension
    u8      unk_2[0x2];
    s32     unk_4;                  // byte offset of the name
} unkFileEntry_t;

extern CdlLOC           *D_800D2580;        // .sdata: the CD position per file id
extern unk807F0000_t    *D_800D2584;        // .sdata: the PCsim host's name tables
extern u16              *D_800D2EB8;        // .sbss commons defined here: the file id lists
extern u16              *D_800D2EEC;        // (func_80023220)

// read only by this unit's C so far (owners open: .bss commons)
extern unk80104D20_t    D_80104D20[2];
extern s32              D_80104F00;         // display mask, applied by func_80022EE0
extern s32              D_80104F04;         // the display mask last applied
extern s32              D_80104F08;         // the frame buffer drawn into, 0 or 1
extern s8               *D_80120258;        // the screen shake offsets (D_800C7620)
extern s32              D_800D3014;
extern s32              D_800D3024;         // VSync mode of the main loop
extern u_char           D_800D2F78[8];      // CdSync result
extern u16              D_8011FBA0[256];    // file ids 0..255, for the file id lists
extern u16              D_800D3064;         // width of ? (func_80022BB8 centres on it)
extern u16              D_800D3066;         // height of ?
extern s16              D_800D2FE0;         // bounds around the screen centre (func_80022BB8)
extern s16              D_800D2FE2;
extern s16              D_800D2FE4;
extern s16              D_800D2FE6;
extern s16              D_800D2FE8;
extern s16              D_800D2FF0;
extern s16              D_800D2FF2;
extern s16              D_800D2FF8;
extern s16              D_800D2FFA;
extern s16              D_800D2FFC;
extern s16              D_800D2FFE;
extern s16              D_800D3008;
extern s16              D_800D2C84;         // indexes D_801136AC
extern s32              D_801136AC[];       // 13: the geometry offset is not shaken
extern s16              D_8012025C;         // indexes D_800C7620: the x shake
extern s16              D_80120260;         // indexes D_800C7620: the y shake
extern s16              D_800D3068;         // GTE projection distance

//
// 11D28.c
//
void    func_80022948( u8 r, u8 g, u8 b );
void    func_80022980( s32 arg0 );
void    func_8002298C( void );
void    func_80022BB8( void );
void    func_80022D28( void );
void    func_80022EE0( u_long *ot, s32 frame );
void    func_80022FC8( char *path );
char    *func_80023030( char *path, char *dir, char *name, char *ext );
CdlLOC  *func_80023134( char *name, CdlLOC *loc );
void    func_80023188( u_char intr, u_char *result );
void    func_800231F0( u_char intr, u_char *result );
void    func_80023220( void );
s32     func_80023314( void );
s32     func_8002338C( void );
s32     func_800233B0( s32 read );
s32     func_80023448( u16 *id );
s32     func_800234C0( u16 *id, s32 offset );
void    func_8002356C( u16 *id, u_long *buf, s32 size );
void    func_800236A0( char *dir, char *name, void *buf, s32 size );

#endif /* MAIN_11D28_H */
