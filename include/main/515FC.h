// 515FC.h -- what 515FC.c defines

#ifndef MAIN_515FC_H
#define MAIN_515FC_H

#include "common.h"
#include <libcd.h>
#include "main/menu_window.h"

// An XA track on the CD (8 bytes; the tables D_8001DC4C, D_8001DCD4, by track; placeholder
// names, R7)
typedef struct {
    u8          unk_0;      // indexes the CdlLOC list D_800D2D88: the start
    u8          unk_1;      // XA channel
    u8          unk_2;      // nonzero: loop at the end
    u8          unk_3;
    s32         unk_4;      // the end, in sectors after the start (func_80063590)
} UnkXa_8001DC4C;

// A music track (0x14 bytes; the two at D_8012CBA8). func_80063078 sets it from a sound id:
// the low 12 bits are the track, the high half the flags (placeholder names, R7)
typedef struct {
    s16         unk_0;      // the track; -1 for none
    s16         unk_2;      // flags: 0x8 a CD (XA) track, 0x4 and 0x40 pick the sequence data,
                            // 0x10 (func_80063590)
    s16         unk_4;      // volume (func_800633AC)
    s16         unk_6;
    s16         unk_8;      // the CD state, -1..9 (func_80063590)
    u8          unk_A[0x2];
    UnkXa_8001DC4C unk_C;   // the CD track's XA file, channel and position (func_800630B0)
} UnkStruct_8012CBA8;

// An 8-byte sound record (the common table D_8001E2E4, the map's at D_8012D108.unk_68), ended by
// unk_0 0xFF; func_80062A50 reads a tone's VAG attributes back into it (placeholder names, R7)
typedef struct {
    u8          unk_0;
    s8          unk_1;      // VAG program
    u8          unk_2;      // tone
    u8          unk_3;      // the tone's min note
    u8          unk_4;      // the tone's fine tune
    u8          unk_5;      // volume; with bit 7 set, an offset to the tone's volume
    u8          unk_6;
    u8          unk_7;      // mask bits (func_80062A50)
} UnkSfx_8001E2E4;

/* 515FC .data and .sdata */
extern RECT D_800C8B14_rects[];             // the empty rect list (func_800627A0)
extern unkWindowHandler_t D_800C8B14[6];    // window message handlers (func_800627A0)
extern s16  D_800D2728;     // VABs opened by func_80062924
extern s16  D_800D272A;
extern s16  D_800D272C;
extern s16  D_800D272E;
extern s16  D_800D2730;
extern s16  D_800D2732;
extern s16  D_800D2734;

// .sbss commons this unit reaches through $gp (defined here). D_800D2E30 is the master volume
// pair; a common, so [1] is absolute (aspsx 2.6x: no $gp+offset for commons)
extern s16  D_800D2E30[2];
extern s16  D_800D2E90;

// read only by this unit's C so far (owners open: .sbss/.bss commons)
extern CdlLOC *D_800D2D88;          // CD positions (func_80063590; 11D28)
extern u8   D_800D2C7B;             // bit 0: CD audio (func_800634B8)
extern s16  D_80120218[10];         // VAB ids, -1 for none (func_80062924)
extern UnkStruct_8012CBA8 D_8012CBA8[2];
extern s16  D_8012CEE8[];           // SEQ access numbers, by track (SsSeqOpen)
// unattributed game tables (0x80011A90-0x8001E50C)
extern char *D_80017FD0[12];            // the tool names ("Bombs", "Radar", ... "Wand")
extern char *D_80018054[12];            // the tool descriptions ("Blow obstacles away.", ...)
extern UnkXa_8001DC4C D_8001DC4C[];     // per CD track (func_800630B0)
extern UnkXa_8001DC4C D_8001DCD4[];     // per CD track, the alternative (func_800630B0)
extern u8   D_8001E298[];               // the first record in D_8001E2E4, per sound id
extern UnkSfx_8001E2E4 D_8001E2E4[];    // the common sounds
// per voice (func_80063C94): the slot (0xFF for none), the bank, the sound record and its unk_6
extern u8   D_80104A70[24];
extern u8   D_800E0578[24];
extern UnkSfx_8001E2E4 *D_80104F10[24];
extern u16  D_800F7EB8[24];         // frames left, 0 for no limit (func_80063804)
extern char D_8011FEB8[];           // the SEQ attribute table (SsSetTableSize: 5 SEQs, 1 each)

//
// 515FC.c
//
void func_8006221C( unkWindow_t *win );
void func_800623DC( unkWindow_t *win, u_long *ot );
void func_800627A0( s32 msg, unkWindow_t *win, s32 arg2, s32 arg3, s32 page );
void func_80062804( void );
void func_800628C8( void );
void func_800628F0( s32 mono );      // SsSetMono or SsSetStereo
void func_80062924( void );
void func_80062A50( s16 vabId, UnkSfx_8001E2E4 *sfx, s32 mask, s32 setVol );
void func_80062B40( s32 flags, s32 mask );
void func_80062C44( void );
void func_80062EF8( void );
void func_80062FE4( void );
void func_80063058( void );
void func_80063078( UnkStruct_8012CBA8 *track, s32 id );
s32  func_80063090( void );
void func_800630B0( UnkStruct_8012CBA8 *track, s32 alt );
void func_80063314( UnkStruct_8012CBA8 *track, s32 id );
void func_800633AC( UnkStruct_8012CBA8 *track, s32 vol, s32 arg2 );
void func_8006346C( UnkStruct_8012CBA8 *track );
void func_8006347C( UnkStruct_8012CBA8 *track );
void func_800634B8( void );
s32  func_80063550( void );
s32  func_80063590( UnkStruct_8012CBA8 *track );
void func_800637F4( void );
void func_80063804( void );
s32  func_80063A84( void );
void func_80063B00( s32 id );
void func_80063C94( UnkSfx_8001E2E4 *sfx, s32 bank, s32 slot, s32 left, s32 right );
void func_80063E38( UnkSfx_8001E2E4 *sfx, s32 bank, s32 slot );
void func_80063F48( UnkSfx_8001E2E4 *sfx, s32 pan, s32 *left, s32 *right );
void func_80063FFC( s32 id, s32 arg1 );
void func_800641C0( s32 id, s32 arg1 );
void func_800641E0( s32 id );
void func_80064200( s32 music, s32 step );

#endif /* MAIN_515FC_H */
