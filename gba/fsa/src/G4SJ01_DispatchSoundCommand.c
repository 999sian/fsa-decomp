extern u8 gClientState[];
extern u8 D_02030098[];
void G4SJ01_StartSlot4SequenceIfChanged(u16 sequenceIndex);
void G4SJ01_FadeOutSlot4Sequence(u16 ticks);
void G4SJ01_RequestSound(int soundId, int unused);

#define PENDING_SOUND_COMMAND gClientState[0x39]
#define SOUND_ID_BY_COMMAND D_02030098

/* Play an effect or control slot 4, then clear the command even if unrecognized. */
void G4SJ01_DispatchSoundCommand(void)
{
    switch (PENDING_SOUND_COMMAND) {
    case SOUND_CMD_NONE:
        break;
    case SOUND_CMD_START_SLOT4:
        G4SJ01_StartSlot4SequenceIfChanged(0);
        break;
    case SOUND_CMD_FADE_SLOT4:
        G4SJ01_FadeOutSlot4Sequence(SOUND_CMD_FADE_TICKS);
        break;
    default:
        if (PENDING_SOUND_COMMAND <= SOUND_CMD_LAST_EFFECT)
            G4SJ01_RequestSound(SOUND_ID_BY_COMMAND[PENDING_SOUND_COMMAND], 0);
    }
    PENDING_SOUND_COMMAND = SOUND_CMD_NONE;
}
