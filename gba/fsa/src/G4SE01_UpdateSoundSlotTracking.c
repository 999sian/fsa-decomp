extern u8 gSound3RepeatTracking, gSound3RepeatTimer, gSound3RepeatCount;
extern u8 gSoundSlotSkipCleanup[], gSoundRepeatCounts[];
extern u16 gSoundIdBySlot[];

/* Expire sound 3's repeat window and clear tracking for inactive slots. */
void G4SE01_UpdateSoundSlotTracking(void)
{
    int slot;

    if (gSound3RepeatTracking == 1) {
        if (++gSound3RepeatTimer > SOUND3_REPEAT_LIMIT_TICKS) {
            gSound3RepeatTracking = 0;
            gSound3RepeatTimer = 0;
            gSound3RepeatCount = 0;
        }
    } else {
        gSound3RepeatTimer = 0;
    }

    for (slot = 0; slot < TRACKED_SOUND_SLOTS; slot++) {
        if (gSoundSlotSkipCleanup[slot]) {
            gSoundSlotSkipCleanup[slot] = 0;
        } else if (!G4SE01_IsSequenceSlotActive(slot)) {
            gSoundIdBySlot[slot] = SOUND_ID_NONE;
            gSoundRepeatCounts[slot] = 0;
        }
    }
}
