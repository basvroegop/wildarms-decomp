// sys_meter.h -- what sys_meter.c defines: the debug meter and keys, the player's mode characters

#ifndef MAIN_SYS_METER_H
#define MAIN_SYS_METER_H

#include "common.h"

// the debug meter's table meterBars: BAR_SIZE numbers for each of its METER_BARS time bars
// (invented names, R7)
#define METER_BARS  8
#define BAR_FIRST   0           /* first row */
#define BAR_LAST    1           /* last row */
#define BAR_R       2           /* the colour */
#define BAR_G       3
#define BAR_B       4
#define BAR_SIZE    5

// .data
extern s16      meterBars[METER_BARS * BAR_SIZE];   // the debug meter's bars (Sys_InitMeter)

// .sdata
extern s32      viewTurnSteps;      // the debug view's turn, frames left (Sys_DebugKeys)

// read only by this unit's C so far (owners open)
extern s16      meterHolds[2];      // .sbss common: frames meterPeaks[i] is held
                                    // (Sys_HoldMeterPeak)
extern s16      meterPeaks[2];      // .sbss common: peak levels (Sys_HoldMeterPeak)
extern POLY_F4  meterPrims[2][8];   // .bss common: the debug meter's bars, per buffer
extern u8       meterTextPrims[2][0x50];    // .bss common: the debug meter's text primitives,
                                            // per buffer
extern u8       modeCharPrims[2][0x140];    // .bss common: Fld_DrawModeChars's text primitives,
                                            // per buffer

//
// sys_meter.c
//

// the debug meter and keys
void Sys_InitMeter( void );
void Sys_HoldMeterPeak( s32 value, s32 i, s32 div );
void Sys_DrawMeter( u_long *ot, s32 buf );
void Sys_ResetMeter( void );
u32  Sys_DebugKeys( u32 pad );                  // returns pad, 0 once used
void func_80066BB4( u_long *ot, s32 buf );      // empty; main passes ot[4] + 1 and the buffer

// the player's mode characters
void Fld_DrawModeChars( u_long **ot, s32 buf ); // draws into ot[4] (main()'s OTs, sys_main.h)

#endif /* MAIN_SYS_METER_H */
