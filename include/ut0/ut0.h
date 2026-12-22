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

// Invented names (R7) in this header, unless a line says otherwise

/* ===== The memory card ===== */

// the state of a card (cardStatus[card], Card_CheckCard)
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

/* ===== The memory card screens ===== */

// cardScreenState: what the screen does. The file screen has the first two, the save screen all,
// and CARD_STEP_DONE when it is to close
#define CARDSTATE_READ          0           // reads the cards, a step of cardStep each frame
#define CARDSTATE_MENU          1           // its menu (the file screen: all its input)
#define CARDSTATE_PICK          2           // a save is picked
#define CARDSTATE_ASK           3           // "OK to Save?", "Load OK?"
#define CARDSTATE_RUN           4           // saves or loads (Card_Save, Card_Load)
#define CARDSTATE_START_CHAR    5           // "Please select a character."

// cardMode: what the file screen is asked to do. The save screen has only CARDMODE_FORMAT and
// CARDMODE_FORMATTING
#define CARDMODE_MENU           0           // nothing: the cursor is in the menu or on a card
#define CARDMODE_FORMAT         1           // asks to format card curCard
#define CARDMODE_COPY           2           // asks, then copies (Card_CopyFiles)
#define CARDMODE_COPY_ALL       3
#define CARDMODE_DELETE         4           // asks, then deletes (Card_EraseFiles)
#define CARDMODE_DELETE_ALL     5
#define CARDMODE_PICK           8           // plus one of the four: its file (or card) is picked
#define CARDMODE_PICK_COPY      10
#define CARDMODE_PICK_COPY_ALL  11
#define CARDMODE_PICK_DELETE    12
#define CARDMODE_PICK_DELETE_ALL 13
#define CARDMODE_FORMATTING     2           // the save screen: "Formatting slot"

// the file screen's menu (cardCursor in row 0), after its messages, which have the same numbers
#define CARDMENU_COPY           0
#define CARDMENU_COPY_ALL       1
#define CARDMENU_DELETE         2
#define CARDMENU_DELETE_ALL     3
#define CARDMENU_UNDELETE       4
#define CARDMENU_EXIT           5

// the messages of the file screen (cardMessages, Card_ShowMessage), after their texts
#define CARDMSG_COPY            0           // "Copy save data to another Memory card."
#define CARDMSG_COPY_ALL        1           // "Copy all save data to another Memory card."
#define CARDMSG_DELETE          2           // "Delete save data."
#define CARDMSG_DELETE_ALL      3           // "Delete all save data."
#define CARDMSG_UNDELETE        4           // "Undelete recently deleted data."
#define CARDMSG_EXIT            5           // "Exit Memory card management screen."
#define CARDMSG_TITLE           6           // two blank lines: a file's title is put there
#define CARDMSG_FORMATTING      7           // "Formatting slot .."
#define CARDMSG_NO_SECOND_CARD  8           // "No Memory card to copy to!"
#define CARDMSG_NO_DATA_TO_COPY 9           // "No data to copy!"
#define CARDMSG_NO_ROOM         10          // "Not enough free blocks on destination Memory card!"
#define CARDMSG_COPYING         11          // "Copying save data."
#define CARDMSG_NO_CARD         12          // "No Memory card inserted!"
#define CARDMSG_NO_DATA_TO_DELETE 13        // "No data to delete!"
#define CARDMSG_NO_DATA_TO_UNDELETE 14      // "No data to recover!"
#define CARDMSG_PICK_COPY       15          // "Select save data to copy."
#define CARDMSG_DELETING        16          // "Deleting save data."
#define CARDMSG_PICK_DELETE     17          // "Select save data to delete."
#define CARDMSG_READING         18          // "Reading data from Memory card."
#define CARDMSG_NOT_FORMATTED   19          // "Slot .. is not formatted."

// the other texts of the card screens (cardTexts), after their texts; [9] and [10] are empty
#define CARDTEXT_CHECKING       0           // "Checking Memory card."
#define CARDTEXT_NOT_FORMATTED  1           // "Slot .. not formatted."
#define CARDTEXT_NO_DATA        2           // " Other Data", "No Data "
#define CARDTEXT_BUSY           3           // "Now Saving", "Now Loading"
#define CARDTEXT_CONFIRM        4           // "OK to Save?", "Load OK?"
#define CARDTEXT_YOUTH          5           // "A wandering youth.": Rudy
#define CARDTEXT_HUNTER         6           // "A treasure hunter.": Jack
#define CARDTEXT_GIRL           7           // "A girl from an abbey.": Cecilia
#define CARDTEXT_PICK_CHAR      8           // "Please select a character."
#define CARDTEXT_FORMATTING     11          // "Formatting slot .."
#define CARDTEXT_SAVING         12          // "Now saving."
#define CARDTEXT_LOADING        13          // "Now loading."
#define CARDTEXT_SAVE_FAILED    14          // "Save failed!"
#define CARDTEXT_LOAD_FAILED    15          // "Load failed!"
#define CARDTEXT_COPY_FAILED    16          // "Copy failed!"
#define CARDTEXT_DELETE_FAILED  17          // "Delete failed!"
#define CARDTEXT_UNDELETE       18          // "Undelete"
#define CARDTEXT_FAILED         19          // "Failed!"

/* ===== The editors ===== */

// editorTool: the tool at work on the image, 1 + its button in editorToolHover (named after what
// Menu_EditorInput does with the pixels)
#define EDTOOL_FILL             1           // fills it with the picked colour
#define EDTOOL_FLIP_X           2           // left and right change places
#define EDTOOL_FLIP_Y           3           // top and bottom
#define EDTOOL_TURN             4           // a quarter turn
#define EDTOOL_UP               5           // a pixel up, round to the other side
#define EDTOOL_DOWN             6
#define EDTOOL_LEFT             7
#define EDTOOL_RIGHT            8

/* ===== Types ===== */

// One file of a memory card's directory (0x5C bytes)
typedef struct {
    char                name[0x16];         // the file name (Card_EraseFiles)
    u16                 blocks;             // its size in blocks (Card_FindBlockFile)
    char                title[0x20];        // the title's two lines (Card_ShowMessage)
    char                title2[0x20];
    u16                 iconFrames;         // its icon's frames, 1..3 (the header's type & 0xF)
    u16                 slot;               // its slot in cardSlotsUsed: its icon's place in VRAM
} cardFile_t;

// One save of a memory card (0x30 bytes)
typedef struct {
    s16                 state;              // 1: in use, 0 empty, -1 unreadable, -2 not looked at
    u8                  minutes;            // the play time: minutes
    u8                  hours;              // and hours (Card_DrawSaveScreen)
    char                name[0x12];         // the leader's name (printed with "%8s")
    s16                 place;              // the location's name, in placeNames (Card_ShowSave)
    s32                 party[3];           // the party: a character per place, -1 for none
    u16                 levels[3];          // their levels, less one
    u8                  unk_2A[0x2];
    u32                 ceciliaLook;        // scriptBlock.vars[19].n: 0 for Cecilia's other face,
                                            // as Game_GetCharLook (Card_DrawSaveScreen)
} cardSave_t;

// A 4-bit 16 x 16 icon in the editors' buffers: as words for Gfx_LoadImage/Gfx_StoreImage, and
// as bytes, 8 a row, two pixels each (the low nibble is the left pixel), for Menu_EditorInput's
// edits
typedef union {
    u_long              w[0x20];
    u8                  px[0x80];
} editorIcon_t;

// The primitives of the editors, per frame buffer, and their image buffers, in the data block
// workBuffer (Menu_SetupEditorPrims sets them up)
typedef struct {
    POLY_FT4            canvas[2];          // the icon being edited, eight times its size
    POLY_FT4            canvasCopy[2];      // and the one behind it, while a tool moves it round
    TILE                backdropButton[2];  // the button that steps editorBackdrop, in its colour
    TILE                swatches[2][15];    // the icon's colours 1..15
    DR_AREA             areas[2][2];        // the drawing areas: the screen, the canvas
    lineF5_t            frames[2][6];       // the pulsing frames, two lines each (Card_DrawFrame)
    TILE                partsBackdrop[2];   // behind the window's parts, in editorBackdrop's colour
    TILE                barR[2];            // the bars of the picked colour's red,
    TILE                barG[2];            // green
    TILE                barB[2];            // and blue
    s16                 fade[15][3];        // EDTOOL_FILL: colours 1..15, r, g, b times 32
    s16                 fadeStep[15][3];    // and their steps
    editorIcon_t        icon;               // the icon being edited
    editorIcon_t        work;               // the tools' result, and what is copied in VRAM
    u_short             clut[16];           // the icon's colours
    u_short             workClut[16];       // the colours while they fade, or are copied
} editorPrims_t;

// The header of a memory card file, its first CARD_HEADER_SIZE bytes (the layout of the card
// samples' header, bytes only: retail copies the magic byte by byte; member names after the
// samples' _CARD).
// guess: the member layout follows the SDK card samples' header from memory, not a header file
// (decision D)
typedef struct {
    char                magic[2];           // "SC"
    u8                  type;               // the icon: 0x11..0x13 for 1..3 frames
    u8                  blocks;             // the size in blocks
    char                title[0x40];        // the title, Shift-JIS (Card_TextToSjis)
    u8                  reserve[0x1C];      // cleared
    u8                  clut[0x20];         // the icon's 16 x 1 CLUT
    u8                  icon[3][0x80];      // and its 4 x 0x30 image, three frames
} cardHeader_t;

// The save data in the block workBuffer: the save file after its header, 0x1E00 bytes
// (CARD_BLOCK_SIZE - CARD_HEADER_SIZE)
// (Card_Save writes it; main's Game_RestoreSave reads it back with the same offsets)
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
    s32                 flags[40];          // gameFlags
    u_long              script[0x80];       // scriptBlock
    s32                 padMasks[20][2];    // padActionMasks
    u8                  runnerNames[0x5A];  // runnerNames
    u8                  rest[0x12C];        // cleared
} saveData_t;

// The save data block saveBlock (= workBuffer) as save data
#define SAVE_DATA       ( (saveData_t *)saveBlock )

// A sprite: its screen rectangle and its texture position
typedef struct {
    s16                 x;
    s16                 y;
    s16                 w;
    s16                 h;
    s16                 u;
    s16                 v;
} editorSprite_t;

/* ===== Data ===== */

// .rodata (still assembly): strings of card_files's that card_savescreen reads too
extern char             cardDeviceFormat[];     // "bu%02X:"
extern char             cardPatternFormat[];    // "bu%02X:*.*"
extern char             cardFileFormat[];       // "bu%02X:%s"

// .data, in address order. It is still one assembly block, whose owners are open: card_savescreen
// and card_files share the card's state, and the editors use card_save's code
extern char             *defaultSpellNames[64]; // the names a new game starts with
extern char             *defaultCharNames[4];   // (Card_CopyNames)
extern RECT             cardAskTitles[6];   // the titles of the questions as sprites, u, v, w, h:
                                            // [cardMode / 2 - 1] for CARDMODE_COPY and _DELETE,
                                            // [2] and [3] _COPY_ALL, [4] _DELETE_ALL, [5] _FORMAT
extern char             *demoSaveName;      // "bu%02X:BASCUS-94609WILDARM%X" (demoMode set)
extern char             *saveName;          // "bu%02X:BASCUS-94608WILDARM%X"
extern char             *tmpFileName;       // "bu%02X:__tmp_file"
extern RECT             cardMessageRect;    // the message box of the file screen
extern u_short          asciiTable[3][2];   // the sample's ascii_table: the Shift-JIS code of
                                            // '0', 'A' and 'a', and that ASCII code
extern u_short          asciiKTable[33];    // the sample's ascii_k_table: the Shift-JIS codes
                                            // of the ASCII symbols
extern s16              startCharOrder[3][3];   // the order the three characters are drawn in, per
                                            // startChar: the picked one first
extern s16              editorBackdrops[8][3];  // the colours behind the edited image: r, g, b
extern editorSprite_t   windowParts[9];     // the nine parts of a window, as the window editor
                                            // shows them (windowEditorTexts)
extern u32              cardEvent;          // the last memory card event, a bit (Card_PollEvents)
extern s16              cardEventsOpen;     // 1 while the memory card events are open

// the file screen's colours: the angles of the pulsing frame's r, g, b, and of the backdrop's
// blue, of its red on one diagonal, and on the other
extern s16              framePulseR;
extern s16              framePulseG;
extern s16              framePulseB;
extern s16              backdropPulseB;
extern s16              backdropPulseR;
extern s16              backdropPulseR2;

extern s16              cardMode;           // CARDMODE_*
extern s16              cardPick;           // the answer to a question: 0 yes, 1 no; also a wait in
                                            // frames (formatting), and the number of the save
                                            // that is written or read (Card_Save, Card_Load)
extern s16              cardsToCheck;       // the cards still to check, a bit each: 1, 2
extern s16              cardAnswered;       // 1 once the question is answered
extern cardHeader_t     saveHeader;         // the header of the save written (Card_Save); its
                                            // CLUT and icon also hold a file's over a copy
                                            // (Card_CopyFiles)
extern cardFile_t       cardDirs[2][CARD_FILES]; // the directory of each card
extern char             erasedNames[15][0x16]; // the names of the files erased (Card_EraseFiles)
extern s16              erasedCount;        // files in erasedNames
extern s16              erasedCard;         // their card; the new file's slot over a copy
extern s16              cardFilesFound[2];  // files found on each card (Card_FileScreenFrame)
extern s16              cardFileCounts[2];  // files in each card's cardDirs; the save screen: the
                                            // blocks each card has in use
extern s16              cardSlotsUsed[2][15];   // 1 for a slot with a file's icon (cardFile_t.slot)
extern struct DIRENTRY  cardDirEntry;       // firstfile's answer (Card_CopyFiles)
extern char             cardPath[0x10];     // the copy's temporary file name (Card_CopyFiles)
extern char             savePath[0x28];     // a file name (Card_Load)
extern char             copyPath[0x28];     // the copy's file name (Card_CopyFiles)
extern s16              curFile;            // the file or save the steps are at; also a wait in
                                            // frames (Card_EraseFiles)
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
extern s32              cardCounter;        // the file screen: frames, for the icons' animation;
                                            // the save screen: the blocks still free
extern s16              cardCursor;         // the cursor: the menu's item, or a card's file
extern s16              cardCursorRow;      // its row: 0 the menu, 1 and 2 the cards
extern s16              chosenFile;         // the file picked to copy or delete
extern s16              chosenCard;         // and its card
extern s16              D_801BF3F8;         // set to 5 as cardCursor and never read
extern s16              D_801BF3FC;         // cleared and never read, as the next two
extern s16              D_801BF400;
extern s16              D_801BF404;
extern cardSave_t       cardSaves[2][CARD_FILES];

// the editors
extern editorPrims_t    *editorPrims;
extern s16              editorPulseR;       // the angles of the frames' pulsing r, g, b
extern s16              editorPulseG;
extern s16              editorPulseB;
extern s16              editorToolTime;     // the tool's angle or frame
extern s16              editorTool;         // EDTOOL_*, 0 for none
extern s16              editorBackdrop;     // the colour behind the image, in editorBackdrops
extern s16              editorColour;       // the picked colour of the icon, 0..14 for its 1..15
extern s16              editorMixing;       // 1 while its r, g, b are shown and changed
extern s16              editorToolHover[8]; // 1 for the tool button under the mouse
extern s16              editorPick;         // the icon picked (iconEditorTexts), or the part of the
                                            // window (windowParts)
extern s16              editorButtonHover[6];   // 1 for the other button under the mouse: [0] takes
                                            // the picked image, [1] puts it back, [2]..[5] the
                                            // buttons below
extern s16              editorMouseX;       // the mouse position on the screen
extern s16              editorMouseY;
extern s16              windowPreset;       // the ready-made window style last fetched, 0..3
extern s16              editorRepeatPhase;  // when the button went down, frames & 7: a held one
                                            // changes the colour every 8 frames

// the card screens' steps
extern s16              undeleteFailed;     // 1 when a file could not be restored
extern s16              cardScreenState;    // CARDSTATE_*
extern s16              cardStatus[4];      // [0], [1] per card, the state of Card_CheckCard:
                                            // CARD_* or its step; [2] the first file chosen, [3]
                                            // the count after it (while the cards are read: -1 once
                                            // the card has no more files). One object: EU's
                                            // Card_CopyFiles reads [2] and [3] at +4/+6 from one
                                            // base (lane 26); the US bytes are the same either way
                                            // (guess: an array, not a struct)
extern s16              eraseTries;         // tries: of an erase (Card_Erase), a read, a write, a
                                            // rename
extern s16              infoWaits;          // frames waited for the card's info (Card_WatchCards)
extern s16              pulseFrame;         // a frame counter: the cursor's pulse
                                            // (Card_PulseBright)
extern s16              fileOpStep;         // the step of the question and of Card_CopyFiles and
                                            // Card_EraseFiles
extern s32              lastCardEvent;      // the last event there was (Card_GetEvent); never read
extern s16              watchStep;          // Card_WatchCards' step
extern s16              cardStep;           // the step within cardScreenState: reading the cards,
                                            // Card_Save, Card_Load

/* ===== Functions ===== */

//
// card_events.c
//
s32  Card_Erase( char *path, s32 retry );
void Card_ClearEvents( void );
s32  Card_PulseBright( void );
void Card_ForgetEvents( void );
void Card_DrawFileScreen( u_long *ot, s32 buf );
void Card_OpenEvents( void );
void Card_CloseEvents( void );

//
// card_files.c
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
// card_savescreen.c
//
void Card_DrawSaveScreen( u_long *ot, s32 buf );
void Card_OpenSaveScreen( u8 mode );
void Card_CloseSaveScreen( void );
void Card_SaveScreenFrame( s32 pad );
void Card_ShowSave( void );
s32  Card_PickFirstSave( void );
void Card_PutSjisNumber( u_char *p, s16 n, s16 oneBased );

//
// card_save.c
//
void Card_Save( void );
void Card_Load( void );
void Menu_SetupEditorPrims( void );
void Card_DrawFrame( lineF5_t *line, u_long *ot, menuPanel_t *panel, s32 x, s32 y, s32 w, s32 h,
                    s16 r, s16 g, s16 b );

//
// menu_editor.c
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
