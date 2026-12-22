// fld_encounter.h -- what fld_encounter.c defines: the random encounters of the field and the wipe
// that opens a battle (invented names, R7)

#ifndef MAIN_FLD_ENCOUNTER_H
#define MAIN_FLD_ENCOUNTER_H

#include "common.h"

/* ===== The encounter ===== */

#define ENCF_SET                0x1     // about to start
#define ENCF_RANDOM             0x2     // waits a frame first (Fld_RunEncounter)
#define ENCF_WAITED             0x4     // has waited: starts unless a script runs

typedef struct {
    u8  flags;                  // ENCF_*, 0 for none
    u8  refresh;                // look fldMap.encounterSet up again
    s16 backdrop;
    s16 id;                     // the battle (btlEncounter)
    s16 count;                  // the battles of fldMap.encounterSet
    s32 walkedX;                // the distance walked since the last battle
    s32 walkedZ;
    u8  wipe;                   // the mode of Btl_StartWipe
} fldEncounter_t;

// read only by this unit's C so far (owners open; fldEncounter is rest_bss, the others are .sbss
// commons)
extern fldEncounter_t fldEncounter;
extern s16  placeActor;         // 1 + the actor whose place name shows, 0 for none, negative once
                                // it is drawn (fld_contact sets it, gfx_fade's Fld_DrawPlaceName)
extern u8   encounterDelay;     // frames without encounters after a map change (fld_script sets it
                                // to 2)

// .sbss common this unit reaches through $gp
extern u8   encountersOn;       // encounters of the current rectangle's record (sys_main, each
                                // frame); Fld_DoMapRequests can clear it (fld_program)

void Fld_ResetEncounter( void );
s32  Fld_IsEncounterPending( void );
void Fld_RunEncounter( void );
void Fld_RefreshEncounters( void );
void Fld_FindEncounters( void );
void Fld_SetEncounter( s16 backdrop, s16 id, u8 wipe, s32 music, s32 random );
s32  Fld_GetEncounterKind( void );
void Fld_StepEncounters( void );

/* ===== The wipe ===== */

// .sbss common this unit reaches through $gp: the wipe's mode (the rest of its state is static in
// fld_encounter.c). The empty panel list noPanels (menu_window.h) shares its address
extern s32      wipeMode;
extern MATRIX   wipeMatrix;     // a tile's rotation (.bss)

void Btl_StartWipe( s32 mode );
void Btl_DrawWipe( u_long *ot, s32 buf );    // main passes ot[4] and the buffer

#endif /* MAIN_FLD_ENCOUNTER_H */
