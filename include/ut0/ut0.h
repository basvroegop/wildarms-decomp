// ut0.h -- the declarations of SYS\UT0.OVR, the memory-card and utility overlay (module ut0)
//
// The overlay links against WILDARMS.EXE: it includes main's headers for main's objects and
// functions. Its own .data is still one assembly block (asm/ut0/data/E23C.data.s), not
// attributed to the units yet, so its objects are declared here, in address order; the units'
// prototypes follow, one group per unit.

#ifndef UT0_UT0_H
#define UT0_UT0_H

#include "common.h"
#include "main/main.h"

#include <kernel.h>
#include <libapi.h>
#include <sys/file.h>
#include <stdio.h>
#include <memory.h>
#include <strings.h>

// ===== .rodata still assembly: strings whose first users are asm =====

extern char             D_801B0354[];       // "bu%02X:"
extern char             D_801B035C[];       // "bu%02X:*.*"
extern char             D_801B0368[];       // "bu%02X:%s"

// ===== the memory card (invented names, R7) =====

// the states of a card (D_801BFA08[card], Card_CheckCard)
#define CARD_NONE               -1          // no card, or too many errors
#define CARD_UNFORMATTED        50
#define CARD_READY              100

// the memory card events, as cardEvent and Card_WaitHwEvent return them (a bit each)
#define CARDEV_IOE              0x1         // end of i/o
#define CARDEV_TIMEOUT          0x2
#define CARDEV_NEW              0x4         // a new card
#define CARDEV_ERROR            0x8

#define CARD_FILES              15          // files (blocks) on a card
#define CARD_BLOCK_SIZE         0x2000      // a block: the size of a save file
#define CARD_HEADER_SIZE        0x200       // the save file's header (cardHeader_t)
#define CARD_PORT( card )       ( ( card ) * 16 )   // the port of card 0 or 1 in "bu%02X:"

// the result of the step functions (Card_CopyFiles, Card_EraseFiles, the screens' steps)
#define CARD_STEP_DONE          0x63
#define CARD_STEP_ERROR         100

// ===== .data (still assembly, owners open) =====

// One file of a memory card's directory (0x5C bytes; invented names, R7)
typedef struct {
    char                name[0x16];         // the file name (Card_EraseFiles)
    u16                 blocks;             // its size in blocks (Card_FindBlockFile)
    char                title[0x20];        // the title's two lines (Card_ShowMessage)
    char                title2[0x20];
    u16                 iconFrames;         // its icon's frames, 1..3 (the header's type & 0xF)
    u16                 slot;               // its slot in D_801BF2E4 (Card_EraseFiles)
} cardFile_t;

// One save of a memory card (0x30 bytes; invented names, R7)
typedef struct {
    s16                 state;              // 1: in use, 0 empty, -1 unreadable, -2 not looked at
    u8                  minutes;            // the play time: minutes
    u8                  hours;              // and hours (Card_DrawSaveScreen)
    char                name[0x12];         // the leader's name (printed with "%8s")
    s16                 place;              // the location's name, in placeNames (Card_ShowSave)
    s32                 party[3];           // the party: a character per place, -1 for none
    u16                 levels[3];          // their levels, less one
    u8                  unk_2A[0x2];
    u32                 unk_2C;             // D_8010DFB8.unk_0[19].n; 0: character 2 shows face 3
                                            // (Card_DrawSaveScreen)
} cardSave_t;

// A 4-bit 16 x 16 icon in the icon editor's buffers: as words for Gfx_LoadImage/Gfx_StoreImage, and
// as bytes, 8 a row, two pixels each (the low nibble is the left pixel), for Menu_EditorInput's
// edits (placeholder names, R7)
typedef union {
    u_long              w[0x20];
    u8                  px[0x80];
} cardIcon_t;

// The primitives of the memory card screens and the editors, per frame buffer, in the data
// block workBuffer (Card_SetupPrims sets them up; placeholder names, R7)
typedef struct {
    POLY_FT4            unk_0[2];
    POLY_FT4            unk_50[2];
    TILE                unk_A0[2];
    TILE                unk_C0[2][15];
    DR_AREA             unk_2A0[2][2];      // the screen's and the preview's drawing areas
    lineF5_t            unk_2D0[2][6];
    TILE                unk_450[2];
    TILE                unk_470[2];         // red
    TILE                unk_490[2];         // green
    TILE                unk_4B0[2];         // blue
    s16                 unk_4D0[15][3];     // the fade: colours 1..15, r, g, b times 32
    s16                 unk_52A[15][3];     // and their steps (Menu_EditorInput)
    cardIcon_t       unk_584;            // image buffers: a 4 x 16 icon (Menu_OpenIconEditor)
    cardIcon_t       unk_604;
    u_short             unk_684[16];        // and a 16 x 1 CLUT
    u_short             unk_6A4[16];
} cardPrims_t;

// The header of a memory card file, its first CARD_HEADER_SIZE bytes (the layout of the card
// samples' header, bytes only: retail copies the magic byte by byte; member names after the
// samples' _CARD, invented, R7).
// guess: the member layout follows the SDK card samples' header from memory, not a header file
// (decision D)
typedef struct {
    char                magic[2];           // "SC"
    u8                  type;               // the icon: 0x11..0x13 for 1..3 frames
    u8                  blocks;             // the size in blocks
    char                title[0x40];        // the title, Shift-JIS (Card_TextToSjis)
    u8                  unk_44[0x1C];
    u8                  clut[0x20];         // the icon's 16 x 1 CLUT
    u8                  icon[3][0x80];      // and its 4 x 0x30 image, three frames
} cardHeader_t;

// The save data in the block workBuffer: the save file after its header, 0x1E00 bytes
// (CARD_BLOCK_SIZE - CARD_HEADER_SIZE)
// (Card_Save writes it; main's Game_RestoreSave reads it back with the same offsets; invented
// names, R7)
typedef struct {
    u_long              image[0x80];        // the save's image, 8 x 32 (VRAM 0x382, 0x108)
    u_long              imageClut[8];       // and its CLUT (0x3D0, 0x100)
    cardSave_t          save;               // the record the file list shows (cardSaves)
    u_long              icons[20][0x20];    // the images of VRAM 0x380, 0x128 and 0x140, 4 x 16:
                                            // the icon editor's icons
    u_long              iconCluts[20][8];   // and their CLUTs
    char                charNames[4][17];   // charNames, the character names
    char                spellNames[0x580];  // spellNames
    char                armName[0x16];      // armNames[7]
    u8                  unk_14AA[0x2];
    u_long              game[0x11F];        // gameState, the game state
    u_long              settings[4];        // gameSettings, the settings
    s32                 unk_1938[40];       // gameFlags
    u_long              unk_19D8[0x80];     // D_8010DFB8
    s32                 unk_1BD8[20][2];    // padActionMasks
    u8                  runnerNames[0x5A];  // runnerNames
    u8                  unk_1CD2[0x12C];    // cleared
} saveData_t;

// The save data block saveBlock (= workBuffer) as save data
#define SAVE_DATA       ( (saveData_t *)saveBlock )

// A sprite: its screen rectangle and its texture position (invented name, R7)
typedef struct {
    s16                 x;
    s16                 y;
    s16                 w;
    s16                 h;
    s16                 u;
    s16                 v;
} cardSprite_t;

extern char             *D_801BE23C[64];    // the item names (Card_CopyNames)
extern char             *D_801BE33C[4];     // the character names
extern RECT             D_801BE34C[6];      // the title sprites of D_801BE4B0's modes: u, v, w, h
                                            // (Card_DrawFileScreen reads w and h)
extern char             *demoSaveName;      // "bu%02X:BASCUS-94609WILDARM%X" (demoMode set)
extern char             *saveName;          // "bu%02X:BASCUS-94608WILDARM%X"
extern char             *tmpFileName;       // "bu%02X:__tmp_file"
extern RECT             D_801BE388;         // the message box (Card_OpenFileScreen)
extern u_short          asciiTable[3][2];   // the sample's ascii_table: the Shift-JIS code of
                                            // '0', 'A' and 'a', and that ASCII code
extern u_short          asciiKTable[33];    // the sample's ascii_k_table: the Shift-JIS codes
                                            // of the ASCII symbols
extern s16              D_801BE3E0[3][3];   // the party order per D_800D2CA8 (Card_DrawSaveScreen)
extern s16              D_801BE3F4[8][3];   // the colours of the icon editor: r, g, b
extern cardSprite_t     D_801BE424[9];      // the buttons of the window editor: the nine
                                            // parts of a window (Menu_DrawWindowEditor)
extern u32              cardEvent;          // the last memory card event, a bit (Card_PollEvents)
extern s16              cardEventsOpen;     // 1 while the memory card events are open
extern s16              D_801BE498;
extern s16              D_801BE49C;
extern s16              D_801BE4A0;
extern s16              D_801BE4A4;
extern s16              D_801BE4A8;
extern s16              D_801BE4AC;
extern s16              D_801BE4B0;
extern s16              D_801BE4B4;         // the save being loaded (Card_Load)
extern s16              D_801BE4B8;
extern s16              D_801BE4BC;         // 1 once the yes/no question is answered
extern cardHeader_t     saveHeader;         // the header of the save written (Card_Save); its
                                            // CLUT and icon also hold a file's over a copy
                                            // (Card_CopyFiles)
extern cardFile_t       cardDirs[2][CARD_FILES]; // the directory of each card
extern char             erasedNames[15][0x16]; // the names of the files erased (Card_EraseFiles)
extern s16              erasedCount;        // files in erasedNames
extern s16              erasedCard;         // their card
extern s16              cardFilesFound[2];  // files found on each card (Card_FileScreenFrame)
extern s16              cardFileCounts[2];  // files in each card's cardDirs
extern s16              D_801BF2E4[2][15];
extern struct DIRENTRY  cardDirEntry;       // firstfile's answer (Card_CopyFiles)
extern char             cardPath[0x10];     // the copy's temporary file name (Card_CopyFiles)
extern char             savePath[0x28];     // a file name (Card_Load)
extern char             copyPath[0x28];     // the copy's file name (Card_CopyFiles)
extern s16              D_801BF3AC;         // a count down, or the file of Card_EraseFiles
extern s16              curCard;            // the card Card_WatchCards checks
extern long             cardFd;             // its descriptor
extern long             copyFd;             // the copy's descriptor (Card_CopyFiles)
extern u_long           *copyBuf;           // the copy's buffer
extern long             copyOffset;         // the copy's offset
extern u_long           swCardIoe;          // the memory card events: SwCARD (Card_OpenEvents)
extern u_long           swCardError;
extern u_long           swCardTimeout;
extern u_long           swCardNew;
extern u_long           hwCardIoe;          // and HwCARD
extern u_long           hwCardError;
extern u_long           hwCardTimeout;
extern u_long           hwCardNew;
extern s32              D_801BF3E4;
extern s16              D_801BF3E8;
extern s16              D_801BF3EC;
extern s16              D_801BF3F0;
extern s16              D_801BF3F4;
extern s16              D_801BF3F8;
extern s16              D_801BF3FC;
extern s16              D_801BF400;
extern s16              D_801BF404;
extern cardSave_t       cardSaves[2][CARD_FILES];
extern cardPrims_t      *cardPrims;
extern s16              D_801BF9AC;         // the angles of the cursor's pulsing colour
extern s16              D_801BF9B0;
extern s16              D_801BF9B4;
extern s16              D_801BF9B8;
extern s16              D_801BF9BC;
extern s16              D_801BF9C0;
extern s16              D_801BF9C4;
extern s16              D_801BF9C8;
extern s16              D_801BF9CC[8];
extern s16              D_801BF9DC;         // the colour picked in the 4 x 4 grid; the button
                                            // in D_801BE424 (Menu_DrawWindowEditor)
extern s16              D_801BF9E0[6];      // the buttons' states: 1 when clicked
                                            // (Menu_IconEditorFrame)
extern s16              D_801BF9EC;         // the mouse position on the screen
extern s16              D_801BF9F0;
extern s16              D_801BF9F4;
extern s16              D_801BF9F8;
extern s16              D_801BFA00;         // 1 when a file could not be restored
                                            // (Card_FileScreenFrame)
extern s16              D_801BFA02;
extern s16              D_801BFA08[4];      // [0], [1] per card, the state of Card_CheckCard:
                                            // 100 ready, 50 unformatted, -1 none; [2] the
                                            // first file chosen, [3] the count after it. One
                                            // object: EU's Card_CopyFiles reads [2] and [3] at
                                            // +4/+6 from one base (lane 26); the US bytes are
                                            // the same either way (guess: an array, not a
                                            // struct)
extern s16              eraseTries;         // erase retries (Card_Erase)
extern s16              infoWaits;          // frames waited for the card's info (Card_WatchCards)
extern s16              pulseFrame;         // a frame counter: the cursor's pulse
                                            // (Card_PulseBright)
extern s16              D_801BFA16;
extern s32              D_801BFA18;
extern s16              D_801BFA1C;
extern s16              D_801BFA1E;

//
// 9AC.c
//
s32  Card_Erase( char *path, s32 retry );
void Card_ClearEvents( void );
s32  Card_PulseBright( void );
void Card_ForgetEvents( void );
void Card_DrawFileScreen( u_long *ot, s32 buf );
void Card_OpenEvents( void );
void Card_CloseEvents( void );

//
// 20A0.c
//
void Card_OpenFileScreen( void );
void Card_CloseFileScreen( void );
void Card_ResetFileCursor( void );
void Card_ShowMessage( s16 id, s16 file, s16 card );
s32  Card_FindFreeSlot( s32 card );
s32  Card_FindBlockFile( s32 card, s32 block );
int  Card_AsciiToSjis( u_char ascii_code );
void Card_TextToSjis( u_char *dst, u_char *src );
void Card_WatchCards( s32 inMenu );
void Card_FileScreenFrame( s32 pad );
void Card_EraseFiles( void );
s32  Card_CheckCard( s32 card );
u32  Card_GetEvent( void );
s32  Card_PollEvents( void );
s32  Card_WaitHwEvent( void );
void Card_CopyNames( void );

//
// 5A48.c
//
void Card_DrawSaveScreen( u_long *ot, s32 buf );
void Card_OpenSaveScreen( u8 mode );
void Card_CloseSaveScreen( void );
void Card_SaveScreenFrame( s32 pad );
void Card_ShowSave( void );
s32  Card_PickFirstSave( void );
void Card_PutSjisNumber( u_char *p, s16 n, s16 oneBased );

//
// 8794.c
//
void Card_Save( void );
void Card_Load( void );
void Card_SetupPrims( void );
void Card_DrawFrame( lineF5_t *line, u_long *ot, menuPanel_t *panel, s32 x, s32 y, s32 w, s32 h,
                    s16 r, s16 g, s16 b );

//
// 9E5C.c
//
void Menu_DrawEditor( u_long *ot, s32 buf );
void Menu_DrawIconEditor( u_long *ot, s32 buf );
void Menu_OpenIconEditor( void );
void Menu_EditorInput( s32 pad );
void Menu_IconEditorFrame( s32 pad );
void Menu_DrawWindowEditor( u_long *ot, s32 buf );
void Menu_OpenWindowEditor( void );
void Menu_WindowEditorFrame( s32 pad );
void Menu_CloseIconEditor( void );
void Menu_CloseWindowEditor( void );

#endif /* UT0_UT0_H */
