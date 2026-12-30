void G4SP01_StopSequenceSlot(int slotIndex);
extern struct SequenceSlot gSequenceSlots[];
u8 G4SP01_UpdateSequenceTrack(struct NoteTrack *track);

/* Advance fades and tracks, stopping slots that have faded out or run out of tracks. */
void G4SP01_UpdateSequenceSlots(void)
{
    int slotIndex, trackIndex, hasTracks;

    for (slotIndex = 0; slotIndex < SEQUENCE_SLOT_COUNT; slotIndex++) {
        struct SequenceSlot *slot = &gSequenceSlots[slotIndex];

        if (!slot->active)
            continue;

        if (!slot->fadeTicks) {
            if (slot->active == SEQUENCE_FADING_OUT) {
                G4SP01_StopSequenceSlot(slotIndex);
                continue;
            }
        } else {
            slot->gain += slot->gainDelta;
            if (!--slot->fadeTicks)
                slot->gain = slot->targetGain;
        }

        hasTracks = 0;
        for (trackIndex = 0; trackIndex < SEQUENCE_TRACK_COUNT; trackIndex++) {
            if (slot->tracks[trackIndex]) {
                if (!G4SP01_UpdateSequenceTrack(slot->tracks[trackIndex]))
                    hasTracks = 1;
                else
                    slot->tracks[trackIndex] = 0;
            }
        }
        if (!hasTracks)
            G4SP01_StopSequenceSlot(slotIndex);
    }
}
