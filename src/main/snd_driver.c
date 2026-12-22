// snd_driver.c -- the sound driver: VABs, sequences, XA tracks and sound effects
// Also linked into SCUS_946.08 and OPENING.EXE (reports/units.md, section 9).
// Starts at file offset 0x51BE4 of WILDARMS.EXE (its place in the other programs: their
// config/*.yaml), formerly 51BE4.c; the file name is invented (R7).

#include "common.h"
#include <libsnd.h>
#include <libspu.h>
#include <libcd.h>
#include "main/main.h"

s16 vabCount = 0;
s16 mapVabCount = 0;
s16 seqCount = 0;
s16 mapSeqCount = 0;
s16 sfxCount = 0;
s16 testSfx = -1;
s16 testTune = -1;

s16 masterVol[2];                  /* .sbss commons: this unit reaches them through $gp */
s16 volStep;

/*
================
Snd_Init

Starts the sound library: both tracks idle, master volume full, CD audio mixed in, reverb on.
================
*/
void Snd_Init( void )
{
    masterVol[1] = SND_VOL_MAX;
    masterVol[0] = SND_VOL_MAX;
    sndTracks[0].tune = -1;
    sndTracks[0].volTarget = 0;
    sndTracks[0].vol = 0;
    sndTracks[1].tune = -1;
    sndTracks[1].volTarget = SND_VOL_MAX;
    sndTracks[1].vol = SND_VOL_MAX;
    SsInit();
    SsSetTableSize( seqAttrTable, 5, 1 );
    SsSetMVol( SND_VOL_MAX, SND_VOL_MAX );
    SsSetSerialVol( SS_SERIAL_A, 0, 0 );
    SsSetSerialAttr( SS_SERIAL_A, SS_MIX, SS_SON );
    SsSetTickMode( SS_TICK60 );
    SsStart();
    SsUtSetReverbType( SS_REV_TYPE_STUDIO_C );
    SsUtReverbOn();
}

/*
================
Snd_Quit
================
*/
void Snd_Quit( void )
{
    SsEnd();
    SsQuit();
}

/*
================
Snd_SetMono
================
*/
void Snd_SetMono( s32 mono )
{
    if ( mono ) {
        SsSetMono();
    } else {
        SsSetStereo();
    }
}

/*
================
Snd_OpenVabs

Opens the sound banks: one VAB (header from file -8, body from file -10) when attractMode is set,
else two; the other slots of vabIds are marked unused.
================
*/
void Snd_OpenVabs( void )
{
    s32 *head;
    s32 *body;
    s32 count;
    s32 i;

    head = Sys_GetResource( -8 );
    body = Sys_GetResource( -10 );
    count = 2;
    vabCount = 0;
    if ( attractMode ) {
        count = 1;
    }
    for ( i = 0; i < count; i++ ) {
        vabIds[i] = SsVabOpenHead( (u8 *)head + head[i] + 0x30, -1 );
        vabIds[i] = SsVabTransBody( (u8 *)body + body[i] + 0x100, vabIds[i] );
        SsVabTransCompleted( SS_WAIT_COMPLETED );
        vabCount++;
    }
    for ( ; i < SND_VABS; i++ ) {
        vabIds[i] = -1;
    }
}

/*
================
Snd_SetupSfx

Reads the VAG attributes of one sound's tone back into the sound record, and sets the tone's
play mode (4 when the record's mask bits meet mask) when it has a mask.
================
*/
void Snd_SetupSfx( s16 vabId, sndSfx_t *sfx, u8 mask, s32 setVol )
{
    VagAtr attr;
    s16 vol;

    SsUtGetVagAtr( vabId, sfx->prog, sfx->tone, &attr );
    sfx->note = attr.min;
    sfx->fine = attr.shift;
    if ( setVol ) {
        // the record's volume is signed: negative is relative to the tone's (retail: lbu, then
        // sll/sra; an s8 local gives lb)
        vol = (s8)sfx->vol;
        if ( vol >= 0 ) {
            sfx->vol = attr.vol;
        } else {
            sfx->vol = vol + attr.vol;
        }
    }
    if ( sfx->mask != 0 ) {
        attr.mode = ( sfx->mask & mask ) ? 4 : 0;
        if ( mask == 0 || attr.mode != 0 ) {
            SsUtSetVagAtr( vabId, sfx->prog, sfx->tone, &attr );
        }
    }
}

/*
================
Snd_SetupSfxTables

Snd_SetupSfx over the sound tables: flags bit 0 the common table (VAB 0), bit 1 the map's
(VAB 2, when its flags have bit 0); bit 2 also takes the volumes.
================
*/
void Snd_SetupSfxTables( s32 flags, s32 mask )
{
    sndSfx_t *sfx;

    if ( flags & 1 ) {
        for ( sfx = sfxTable; sfx->tones != 0xFF; sfx++ ) {
            Snd_SetupSfx( vabIds[0], sfx, mask, flags & 4 );
        }
    }
    if ( ( flags & 2 ) && ( *fldMap.soundBanks & 1 ) ) {
        for ( sfx = fldMap.sounds; sfx->tones != 0xFF; sfx++ ) {
            Snd_SetupSfx( vabIds[2], sfx, mask, flags & 4 );
        }
    }
}

/*
================
Snd_OpenMapVabs

Opens the map's sound banks after the common ones: the VABs its flags (fldMap.soundBanks) name
in bits 0-1 (headers in file -16 by the table of file -9, bodies in file -11), and with bit 7
counts its sequences. Without map flags, attractMode makes VAB 2 an alias of VAB 0.
================
*/
void Snd_OpenMapVabs( void )
{
    s32 *head;
    s32 *body;
    s32 *seqs;
    u8 *data;
    s32 i;

    head = Sys_GetResource( -9 );
    body = Sys_GetResource( -11 );
    seqs = Sys_GetResource( -9 );
    data = Sys_GetResource( -16 );
    mapVabCount = 0;
    mapSeqCount = 0;
    if ( fldMap.soundBanks == NULL ) {
        if ( attractMode ) {
            mapVabCount = 1;
            vabIds[2] = vabIds[0];
        }
    } else if ( *fldMap.soundBanks != 0 ) {
        if ( *fldMap.soundBanks & 3 ) {
            for ( i = 0; i < 2; i++ ) {
                if ( ( *fldMap.soundBanks >> i ) & 1 ) {
                    vabIds[vabCount + i] = SsVabOpenHead( data + head[mapVabCount], -1 );
                    vabIds[vabCount + i] = SsVabTransBody(
                        (u8 *)body + body[mapVabCount] + 0x100, vabIds[vabCount + i] );
                    SsVabTransCompleted( SS_WAIT_COMPLETED );
                    mapVabCount++;
                }
            }
        }
        if ( *fldMap.soundBanks & 0x80 ) {
            for ( i = 0; i < SND_SEQS - seqCount; i++ ) {
                if ( seqs[mapVabCount + i] == -1 ) {
                    break;
                }
                mapSeqCount++;
            }
        }
    }
}

/*
================
Snd_CloseMapVabs

Silences every voice and closes the two VABs after the ones Snd_OpenVabs opened.
================
*/
void Snd_CloseMapVabs( void )
{
    s32 i;

    SsUtAllKeyOff( 0 );
    for ( i = 0; i < 2; i++ ) {
        if ( vabIds[vabCount + i] >= 0 ) {
            SsVabClose( vabIds[vabCount + i] );
            vabIds[vabCount + i] = -1;
        }
    }
}

/*
================
Snd_InitTables

Counts the sequences of file -8 (after the VAB headers, up to 25) and the common sounds (up to
256), and clears the SND_VOICES voice slots.
================
*/
void Snd_InitTables( void )
{
    s32 *offsets;
    sndSfx_t *sfx;
    s32 i;

    offsets = Sys_GetResource( -8 );
    seqCount = 0;
    for ( i = 0; i < SND_SEQS; i++ ) {
        if ( offsets[vabCount + i] == -1 ) {
            break;
        }
        seqCount++;
    }
    sfxCount = 0;
    for ( sfx = sfxTable, i = 0; i < 256; i++, sfx++ ) {
        if ( sfx->tones == 0xFF ) {
            break;
        }
        sfxCount++;
    }
    for ( i = 0; i < SND_VOICES; i++ ) {
        voiceSlots[i] = 0xFF;
        voiceFrames[i] = 0;
        voiceSfx[i] = NULL;
    }
}

/*
================
Snd_CloseVabs

Silences every voice and closes the VABs Snd_OpenVabs opened.
================
*/
void Snd_CloseVabs( void )
{
    s32 i;

    SsUtAllKeyOff( 0 );
    for ( i = 0; i < vabCount; i++ ) {
        if ( vabIds[i] >= 0 ) {
            SsVabClose( vabIds[i] );
        }
    }
}

/*
================
Snd_ClearReverb
================
*/
void Snd_ClearReverb( void )
{
    SpuClearReverbWorkArea( SPU_REV_MODE_STUDIO_C );
}

/*
================
Snd_SetTrack

Sets the track from a sound id: the low 12 bits are the track, the high half the flags.
================
*/
void Snd_SetTrack( sndTrack_t *track, s32 id )
{
    track->tune = id & SND_INDEX;
    track->flags = id >> 16;
    track->xaState = 0;
}

/*
================
Snd_GetMusic

The sound id of track 0, the inverse of Snd_SetTrack.
================
*/
s32 Snd_GetMusic( void )
{
    return ( sndTracks[0].tune & SND_INDEX ) | ( sndTracks[0].flags << 16 );
}

/*
================
Snd_StartTrack

Starts a track. An XA track (TRACKF_XA) only takes its file, channel and length (from xaTracks,
or xaTracksAlt when alt is set; Snd_StepXa plays it). Otherwise, unless TRACKF_LOADED says the
data is already there, the sequence is unpacked from the map's file -9 (TRACKF_MAP) or from file
-8 after the VAB headers, and played with the matching VAB. (The files are Sys_GetResource's
resources.)
================
*/
void Snd_StartTrack( sndTrack_t *track, s32 alt )
{
    s32 *offsets;
    u8 *data;
    s32 depth;

    depth = 0x30;
    if ( track->flags & TRACKF_XA ) {
        if ( cdAudio & 1 ) {
            if ( alt ) {
                track->xa = xaTracksAlt[track->tune];
            } else {
                track->xa = xaTracks[track->tune];
            }
        } else {
            track->tune = -1;
        }
        return;
    }
    if ( sndFlags & SNDF_BGM ) {
        if ( track->flags & TRACKF_MAP ) {
            if ( !( track->flags & TRACKF_LOADED ) ) {
                offsets = Sys_GetResource( -9 );
                data = Sys_GetResource( -16 );
                Sys_LzExpand( (s32 *)( data + offsets[mapVabCount + track->tune] ),
                               Sys_GetResource( -12 ), 0 );
                if ( Fld_GetArea() >= 0 ) {
                    Fld_RequestReload();
                    Fld_ReloadMap();
                }
            }
            seqIds[track->tune] = SsSeqOpen( Sys_GetResource( -12 ), vabIds[3] );
        } else {
            if ( !( track->flags & TRACKF_LOADED ) ) {
                offsets = Sys_GetResource( -8 );
                Sys_LzExpand( (s32 *)( (u8 *)offsets + offsets[vabCount + track->tune] + 0x30 ),
                               Sys_GetResource( -12 ), 0 );
                if ( track->tune == 0 ) {
                    depth = 0x20;
                }
                if ( Fld_GetArea() >= 0 ) {
                    Fld_RequestReload();
                    Fld_ReloadMap();
                }
            }
            seqIds[track->tune] = SsSeqOpen( Sys_GetResource( -12 ), vabIds[1] );
        }
        SsUtSetReverbDepth( depth, depth );
        SsSeqPlay( seqIds[track->tune], SSPLAY_PLAY, 0 );
    }
}

/*
================
Snd_StopTrack
================
*/
void Snd_StopTrack( sndTrack_t *track, s32 id )
{
    if ( sndFlags & SNDF_BGM ) {
        if ( id & SND_XA ) {
            track->xaState = 8;
        } else if ( track->tune >= 0 ) {
            SsSeqStop( seqIds[track->tune] );
            SsSeqClose( seqIds[track->tune] );
            track->tune = -1;
        }
    }
}

/*
================
Snd_SetTrackVolume
================
*/
void Snd_SetTrackVolume( sndTrack_t *track, s32 vol, s32 target )
{
    masterVol[1] = SND_VOL_MAX;
    masterVol[0] = SND_VOL_MAX;
    SsSetMVol( SND_VOL_MAX, SND_VOL_MAX );
    if ( vol >= 0 ) {
        track->vol = vol;
        if ( track->flags & TRACKF_XA ) {
            SsSetSerialVol( SS_SERIAL_A, vol, vol );
        } else {
            SsSeqSetVol( seqIds[track->tune], vol, vol );
        }
    }
    if ( target >= 0 ) {
        track->volTarget = target;
    }
}

/*
================
Snd_FadeOutTrack
================
*/
void Snd_FadeOutTrack( sndTrack_t *track )
{
    masterVol[1] = 0;
    track->volTarget = 0;
}

/*
================
Snd_FadeInTrack
================
*/
void Snd_FadeInTrack( sndTrack_t *track )
{
    masterVol[0] = 0;
    masterVol[1] = SND_VOL_MAX;
    track->vol = 0;
    if ( track->flags & TRACKF_XA ) {
        track->volTarget = SND_VOL_XA;
    } else {
        track->volTarget = SND_VOL_MAX;
    }
}

/*
================
Snd_StopXaTracks

Stops the XA tracks (TRACKF_XA) when CD audio is on (cdAudio bit 0), before the file layer
seeks (Cd_Seek).
================
*/
void Snd_StopXaTracks( void )
{
    if ( cdAudio & 1 ) {
        if ( sndTracks[0].tune >= 0 && ( sndTracks[0].flags & TRACKF_XA ) ) {
            sndTracks[0].tune = -1;
            CdFlush();
        }
        if ( sndTracks[1].tune >= 0 && ( sndTracks[1].flags & TRACKF_XA ) ) {
            sndTracks[1].tune = -1;
            CdFlush();
        }
    }
}

/*
================
Snd_GetXaState
================
*/
s32 Snd_GetXaState( void )
{
    if ( ( cdAudio & 1 ) && ( sndTracks[1].flags & TRACKF_XA ) ) {
        return sndTracks[1].xaState;
    }
    return 8;
}

/*
================
Snd_StepXa

Steps a CD track's XA playback, one CD command per call: seek to its start (0), set the
channel filter (2), read with ADPCM on (4), then poll the position (5, 6) until it passes the end:
loop (7, back to 0) or seek away and free the track (8). -1 waits while TRACKF_HOLD is set. A
failed command or a disk error starts over. Returns the new state.
================
*/
s32 Snd_StepXa( sndTrack_t *track )
{
    u_char result[8];
    CdlFILTER filter;
    CdlLOC pos;
    CdlLOC *start;
    s32 end;
    s32 status;

    start = &streamLocs[track->xa.file];
    end = CdPosToInt( start ) + track->xa.length;
    switch ( track->xaState ) {
    case 0:
        if ( CdSeekL( start ) != 1 ) {
            track->xaState = 0;
        } else {
            track->xaState++;
        }
        break;
    case 1:
        status = CdSync( 1, result ) & 0xFF;
        if ( status == CdlDiskError ) {
            track->xaState = 0;
        }
        if ( status == CdlComplete ) {
            if ( track->flags & TRACKF_HOLD ) {
                track->xaState = -1;
            } else {
                track->xaState++;
            }
        }
        break;
    case -1:
        if ( !( track->flags & TRACKF_HOLD ) ) {
            track->xaState = 2;
        }
        break;
    case 2:
        filter.file = 1;
        filter.chan = track->xa.chan;
        if ( CdControl( CdlSetfilter, (u_char *)&filter, NULL ) != 1 ) {
            track->xaState = 0;
        } else {
            track->xaState++;
        }
        break;
    case 3:
        status = CdSync( 1, result ) & 0xFF;
        if ( status == CdlDiskError ) {
            track->xaState = 0;
        }
        if ( status == CdlComplete ) {
            track->xaState++;
        }
        break;
    case 4:
        if ( CdRead2( CdlModeSpeed | CdlModeRT | CdlModeSF ) != 1 ) {
            track->xaState = 0;
        } else {
            track->xaState++;
        }
        break;
    case 5:
        CdControlF( CdlGetlocP, NULL );
        track->xaState++;
        break;
    case 6:
        status = CdSync( 1, result ) & 0xFF;
        if ( status == CdlDiskError ) {
            track->xaState = 0;
        }
        if ( status == CdlComplete ) {
            pos.minute = result[2];
            pos.second = result[3];
            pos.sector = result[4];
            if ( end < CdPosToInt( &pos ) ) {
                if ( track->xa.loop ) {
                    track->xaState++;
                } else {
                    track->xaState += 2;
                }
            } else {
                CdControlF( CdlGetlocP, NULL );
            }
        }
        break;
    case 8:
        if ( CdSeekL( start ) == 1 ) {
            track->tune = -1;
            track->xaState = 0;
        }
        break;
    case 7:
        track->xaState = 0;
        break;
    }
    return track->xaState;
}

/*
================
Snd_FadeOutXaTrack
================
*/
void Snd_FadeOutXaTrack( void )
{
    sndTracks[1].volTarget = 0;
}

/*
================
Snd_Tick

Per frame (the VSync callback): moves the master volume and each track's volume one step
(volStep) toward its target, and keys off the voices whose time (voiceFrames) runs out.
================
*/
#ifdef NON_MATCHING
void Snd_Tick( void )
{
    s32 changed;
    s32 i;
    sndTrack_t *track;

    changed = 0;
    if ( masterVol[0] < masterVol[1] ) {
        masterVol[0] += volStep;
        changed = 1;
        if ( masterVol[1] < masterVol[0] ) {
            masterVol[0] = masterVol[1];
        }
    }
    if ( masterVol[1] < masterVol[0] ) {
        masterVol[0] -= volStep;
        changed = 1;
        if ( masterVol[0] < masterVol[1] ) {
            masterVol[0] = masterVol[1];
        }
    }
    if ( changed ) {
        SsSetMVol( masterVol[0], masterVol[0] );
    }

    for ( i = 0; i < 2; i++ ) {
        track = &sndTracks[i];
        changed = 0;
        if ( track->vol < track->volTarget ) {
            track->vol += volStep;
            changed = 1;
            if ( track->volTarget < track->vol ) {
                track->vol = track->volTarget;
            }
        }
        if ( track->volTarget < track->vol ) {
            changed = 1;
            track->vol -= volStep;
            if ( track->vol < track->volTarget ) {
                track->vol = track->volTarget;
            }
        }
        if ( changed ) {
            if ( track->flags & TRACKF_XA ) {
                SsSetSerialVol( SS_SERIAL_A, track->vol, track->vol );
            } else {
                SsSeqSetVol( seqIds[track->tune], track->vol, track->vol );
            }
        }
    }

    for ( i = 0; i < SND_VOICES; i++ ) {
        if ( voiceSlots[i] != 0xFF && voiceFrames[i] != 0 ) {
            if ( --voiceFrames[i] == 0 ) {
                SsUtKeyOff( i, vabIds[voiceBanks[i]], voiceSfx[i]->prog,
                            voiceSfx[i]->tone, voiceSfx[i]->note );
                voiceSlots[i] = 0xFF;
                voiceFrames[i] = 0;
            }
        }
    }
}
#else
// Not matched (register/frame): call set and CFG match. Retail reloads the target volume
// masterVol[1] before the step down (as if the first step had stored through a pointer) and has
// 8 more bytes of frame; inline helpers StepVolume( s16 *vol, s16 target ) in several shapes give
// the reload but not the rest. Open: the helper's exact shape.
// Lane 100: a helper StepVolume( s16 *vol, s16 *target ) doing both steps (target by pointer)
// gives no reload at all: inlined, both pointers are constants and cse sees no alias between
// masterVol[0] and [1]. The US frame has 68 unread bytes (EU 4; eucheck: artefact), so the
// original leaves many dead pseudos: a helper with more parameters or locals is still likely.
INCLUDE_ASM("asm/main/nonmatchings/snd_driver", Snd_Tick);
#endif

/*
================
Snd_StepXaTracks

Steps the CD tracks (Snd_StepXa); returns the state of the last one stepped.
================
*/
s32 Snd_StepXaTracks( void )
{
    s32 state;
    s32 i;
    sndTrack_t *track;

    state = 0;
    for ( i = 0, track = sndTracks; i < 2; i++, track++ ) {
        if ( track->tune >= 0 && ( track->flags & TRACKF_XA ) ) {
            state = Snd_StepXa( track );
        }
    }
    return state;
}

/*
================
Snd_PlayMusic

Music control on track 0, by sound id: SND_FULL_VOL sets the master volume, SND_FAST_FADE and
the plain ids set volStep, SND_FADE_OUT and SND_FADE_IN call Snd_FadeOutTrack and
Snd_FadeInTrack, SND_STOP stops the track; any other id plays (switching from a sequence to an XA
track or back stops the old one). SND_NONE does nothing.
================
*/
void Snd_PlayMusic( s32 id )
{
    s32 vol;

    if ( id == SND_NONE ) {
        return;
    }
    if ( id & SND_FULL_VOL ) {
        masterVol[0] = 126;
        masterVol[1] = SND_VOL_MAX;
    } else if ( id & SND_FAST_FADE ) {
        volStep = 2;
    } else if ( id & SND_FADE_OUT ) {
        if ( id & 0x8000 ) {
            // BUG (decision V): retail reloads and stores flags unchanged here (lhu, sh); the
            // statement that compiled to it is unknown. No SDK macro writes one s16 flags
            // field. Any |= of a constant 0 gives the bytes (|= 0x8000 >> 16 is exact);
            // |= ( id & 0x8000 ) >> 16 (a typo of the 0x80000 >> 16 below?) gives the same
            // instructions but keeps the mask in a0 (6 words, registers only), and is 22 words
            // off in EU. EU retail keeps a dead lhu of flags here, which cdk leaves when it
            // deletes a no-op store; this line is exact in EU (lane 77). So the original had a
            // statement that stores flags unchanged; its spelling is open
            // RULE-EXCEPTION: R17, decision V: EU proves a statement here; its spelling is open
            sndTracks[0].flags = sndTracks[0].flags;
        }
        Snd_FadeOutTrack( &sndTracks[0] );
    } else if ( id & SND_FADE_IN ) {
        Snd_FadeInTrack( &sndTracks[0] );
    } else if ( id & SND_STOP ) {
        Snd_StopTrack( &sndTracks[0], sndTracks[0].tune | ( sndTracks[0].flags << 16 ) );
    } else {
        volStep = 1;
        if ( sndTracks[0].tune >= 0
             && ( sndTracks[0].flags & TRACKF_XA ) == ( ( id & SND_XA ) >> 16 ) ) {
            Snd_StopTrack( &sndTracks[0], sndTracks[0].tune );
        }
        Snd_SetTrack( &sndTracks[0], id );
        vol = SND_VOL_MAX;
        if ( sndTracks[0].flags & TRACKF_XA ) {
            vol = SND_VOL_XA;
        }
        Snd_SetTrackVolume( &sndTracks[0], vol, vol );
        Snd_StartTrack( &sndTracks[0], 0 );
    }
}

/*
================
Snd_KeyOnSfx

Plays the tones of a sound (sfx->tones records from sfx) on VAB bank at volumes left, right,
cutting the voices still playing the same slots; the voice tables remember each new voice.
================
*/
void Snd_KeyOnSfx( sndSfx_t *sfx, s32 bank, s32 slot, s32 left, s32 right )
{
    // R36: declared, unused; Snd_SetupSfx uses it at sp+0x10, the same slot among its locals
    VagAtr attr;
    s32 n;
    s32 i;      // RULE-EXCEPTION: R30, the voice loop and then the voice SsUtKeyOn returns;
                // retail keeps both in $s0
    u8 *voiceBank;
    u8 *voiceSlot;

    if ( sndFlags & SNDF_SE ) {
        for ( n = sfx->tones; n > 0; n--, sfx++, slot++ ) {
            voiceBank = voiceBanks;
            voiceSlot = voiceSlots;
            for ( i = 0; i < SND_VOICES; i++, voiceBank++, voiceSlot++ ) {
                if ( slot == *voiceSlot && bank == *voiceBank ) {
                    SsUtKeyOff( i, vabIds[bank], sfx->prog, sfx->tone, sfx->note );
                    *voiceSlot = 0xFF;
                }
            }
            i = SsUtKeyOn( vabIds[bank], sfx->prog, sfx->tone, sfx->note, sfx->fine,
                               left, right );
            if ( i >= 0 ) {
                voiceBanks[i] = bank;
                voiceSlots[i] = slot;
                voiceFrames[i] = sfx->frames;
                voiceSfx[i] = sfx;
            }
        }
    }
}

/*
================
Snd_KeyOffSfx

Cuts the voices playing the tones of a sound (see Snd_KeyOnSfx).
================
*/
void Snd_KeyOffSfx( sndSfx_t *sfx, s32 bank, s32 slot )
{
    s32 n;
    s32 i;
    u8 *voiceBank;
    u8 *voiceSlot;

    if ( sndFlags & SNDF_SE ) {
        for ( n = sfx->tones; n > 0; n--, sfx++, slot++ ) {
            voiceBank = voiceBanks;
            voiceSlot = voiceSlots;
            for ( i = 0; i < SND_VOICES; i++, voiceBank++, voiceSlot++ ) {
                if ( slot == *voiceSlot && bank == *voiceBank ) {
                    SsUtKeyOff( i, vabIds[bank], sfx->prog, sfx->tone, sfx->note );
                    *voiceSlot = 0xFF;
                }
            }
        }
    }
}

/*
================
Snd_PanSfx

Splits a sound's volume into left and right by pan (a third of pan each way), clamped to 0..127.
================
*/
void Snd_PanSfx( sndSfx_t *sfx, s32 pan, s32 *left, s32 *right )
{
    s32 d;

    if ( pan < 0 || pan > 0 ) {
        d = pan / 3;
        *left = sfx->vol - d;
        *right = sfx->vol + d;
    } else {
        *left = *right = sfx->vol;
    }
    if ( *left >= 128 ) {
        *left = 127;
    }
    if ( *left < 0 ) {
        *left = 0;
    }
    if ( *right >= 128 ) {
        *right = 127;
    }
    if ( *right < 0 ) {
        *right = 0;
    }
}

/*
================
Snd_Request

Plays or stops a sound by id: the low 12 bits index the common sounds (through sfxIndex) or,
with SND_MAP, the map's; SND_STOP stops; SND_XA is a tune on track 1 (SND_HOLD toggles its
TRACKF_HOLD). pan is passed to Snd_PanSfx.
================
*/
void Snd_Request( s32 id, s32 pan )
{
    s32 index;
    s32 bank;
    sndSfx_t *sfx;
    s32 left;
    s32 right;

    index = id & SND_INDEX;
    if ( id & SND_STOP ) {
        if ( id & SND_XA ) {
            Snd_StopTrack( &sndTracks[1], sndTracks[1].tune );
        } else if ( id & SND_MAP ) {
            Snd_KeyOffSfx( &fldMap.sounds[index], 2, index );
        } else {
            index = sfxIndex[index];
            Snd_KeyOffSfx( &sfxTable[index], 0, index );
        }
    } else if ( id & SND_XA ) {
        if ( id & SND_HOLD ) {
            sndTracks[1].flags ^= TRACKF_HOLD;
        } else {
            Snd_SetTrack( &sndTracks[1], id );
            // BUG: tests the whole id, which has SND_XA set, so the volume is always 84
            if ( id < 0x2F ) {
                Snd_SetTrackVolume( &sndTracks[1], 64, 64 );
            } else {
                Snd_SetTrackVolume( &sndTracks[1], 84, 84 );
            }
            Snd_StartTrack( &sndTracks[1], 1 );
        }
    } else {
        bank = 2;
        if ( id & SND_MAP ) {
            sfx = &fldMap.sounds[index];
        } else {
            index = sfxIndex[index];
            bank = 0;
            sfx = &sfxTable[index];
        }
        Snd_PanSfx( sfx, pan, &left, &right );
        Snd_KeyOnSfx( sfx, bank, index, left, right );
    }
}

/*
================
Snd_PlayPanned
================
*/
void Snd_PlayPanned( s32 id, s32 pan )
{
    Snd_Request( id, pan );
}

/*
================
Snd_Play
================
*/
void Snd_Play( s32 id )
{
    Snd_Request( id, 0 );
}

/*
================
Snd_StepSoundTest

Steps a sound test: with music set, to the step-th next of the 29 tunes on track 1; else to the
step-th next common sound, cutting the current one.
================
*/
void Snd_StepSoundTest( s32 music, s32 step )
{
    if ( music ) {
        testTune = ( testTune + step ) % SND_TEST_TUNES;
        Snd_SetTrack( &sndTracks[1], testTune | SND_XA );
        Snd_SetTrackVolume( &sndTracks[1], 64, 64 );
        Snd_StartTrack( &sndTracks[1], 1 );
    } else {
        Snd_KeyOffSfx( &sfxTable[testSfx], 0, testSfx );
        testSfx = ( testSfx + step ) % sfxCount;
        Snd_KeyOnSfx( &sfxTable[testSfx], 0, testSfx, SND_VOL_MAX, SND_VOL_MAX );
    }
}
