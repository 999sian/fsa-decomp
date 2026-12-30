void G4SE01_QueueSequenceStart(u16, u16, u16);
void G4SE01_QueueSequenceVolume(u16, u32, u8);
extern u32 D_020300E4[];
extern s16 gSoundIdBySlot[];
extern u8 gSoundSlotSkipCleanup[], gSoundRepeatCounts[];
extern u8 gSound3RepeatTracking, gSound3RepeatTimer, gSound3RepeatCount;

/* Queue a sound if its priority allows it, lowering the volume on repeated requests. */
void G4SE01_RequestSound(u16 soundId)
{
    u32 request;
    u16 sequenceId;
    u32 entry = D_020300E4[soundId];
    u8 slot = (entry & SOUND_SLOT_MASK) >> 16;
    int volume;

    request = entry;
    volume = SOUND_NORMAL_VOLUME;
    if (gSoundIdBySlot[slot] != -1) {
        u32 current;

        if ((request & SOUND_NO_RESTART) && soundId == gSoundIdBySlot[slot])
            return;
        current = D_020300E4[gSoundIdBySlot[slot]];
        if (SOUND_PRIORITY(request) < SOUND_PRIORITY(current))
            return;
        if (request == current) {
            if (gSoundRepeatCounts[slot] > 150)
                volume = SOUND_REPEAT_VOLUME;
            else
                gSoundRepeatCounts[slot]++;
        } else {
            gSoundRepeatCounts[slot] = 0;
        }
    }

    sequenceId = request;
    if (soundId == 3) {
        if (gSound3RepeatTracking == 1) {
            if (gSound3RepeatTimer < 70) {
                if (gSound3RepeatCount < 3)
                    gSound3RepeatCount++;
                else
                    volume = SOUND_REPEAT_VOLUME;
            } else {
                gSound3RepeatTracking = 0;
                gSound3RepeatCount = 0;
            }
            gSound3RepeatTimer = 0;
        } else {
            gSound3RepeatTracking = 1;
        }
    }

    G4SE01_QueueSequenceStart(slot, 0, sequenceId);
    gSoundIdBySlot[slot] = soundId;
    gSoundSlotSkipCleanup[slot] = 1;
    G4SE01_QueueSequenceVolume(slot, 1, volume);
}
