extern u8 gClientState[];
extern u8 gSoundIdByCommand[];
void G4SE01_StartSlot4SequenceIfChanged(u16 sequenceIndex);
void G4SE01_FadeOutSlot4Sequence(u16 ticks);
void G4SE01_RequestSound(int soundId, int unused);

#define PENDING_SOUND_COMMAND gClientState[0x39]

/* Handle one pending sound command and clear it even if it was unknown. */
void G4SE01_DispatchSoundCommand(void)
{
    switch (PENDING_SOUND_COMMAND) {
    case SOUND_CMD_NONE:
        break;
    case SOUND_CMD_START_SLOT4:
        G4SE01_StartSlot4SequenceIfChanged(0);
        break;
    case SOUND_CMD_FADE_SLOT4:
        G4SE01_FadeOutSlot4Sequence(SOUND_CMD_FADE_TICKS);
        break;
    default:
        if (PENDING_SOUND_COMMAND <= SOUND_CMD_LAST_EFFECT)
            G4SE01_RequestSound(gSoundIdByCommand[PENDING_SOUND_COMMAND], 0);
    }
    PENDING_SOUND_COMMAND = SOUND_CMD_NONE;
}
