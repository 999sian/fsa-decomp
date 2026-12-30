extern u16 gSoundIdBySlot[];
void G4SE01_CpuSet(const volatile void *, void *, u32);

/* Clear repeat and cleanup state and mark every sound slot empty. */
void G4SE01_ResetSoundSlotTracking(void)
{
    int slot;
    volatile u16 emptyId;

    for (slot = 0; slot < TRACKED_SOUND_SLOTS; slot++) {
        gSoundSlotSkipCleanup[slot] = 0;
        gSoundRepeatCounts[slot] = 0;
    }
    gSound3RepeatTracking = 0;
    gSound3RepeatTimer = 0;
    gSound3RepeatCount = 0;

    emptyId = SOUND_ID_NONE;
    G4SE01_CpuSet(&emptyId, gSoundIdBySlot, CPU_FILL_HALFWORDS | TRACKED_SOUND_SLOTS);
}
