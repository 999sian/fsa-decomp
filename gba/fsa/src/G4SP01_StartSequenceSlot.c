void G4SP01_StopSequenceSlot(int slotIndex);
extern struct SequenceSlot gSequenceSlots[];
void G4SP01_ResetSequenceSlotParams(struct SequenceSlot *slot);
struct NoteTrack *G4SP01_FindFreeSequenceTrack(void);
void G4SP01_InitSequenceTrack(struct NoteTrack *track, u8 *sequence, u32 arg);

/* Replace the slot's sequence and start a track for each nonzero stream offset. */
void G4SP01_StartSequenceSlot(int slotIndex, u8 *data, int arg)
{
    struct SequenceSlot *slot = &gSequenceSlots[slotIndex];
    int trackIndex, trackCount;
    s8 *header;
    u8 *active;
    u16 *offsets;

    if (slot->active)
        G4SP01_StopSequenceSlot(slotIndex);
    slot->data = data;
    slot->arg = arg;
    slot->unk43 = 0;
    G4SP01_ResetSequenceSlotParams(slot);

    header = (s8 *)slot->data;
    trackCount = *header++;
    header++;
    trackIndex = 0;
    active = &slot->active;
    for (offsets = (u16 *)header; trackIndex < trackCount; trackIndex++) {
        if (offsets[trackIndex]) {
            slot->tracks[trackIndex] = G4SP01_FindFreeSequenceTrack();
            G4SP01_InitSequenceTrack(slot->tracks[trackIndex], (u8 *)slot,
                                     (u32)(slot->data + offsets[trackIndex]));
        }
    }
    *active = SEQUENCE_PLAYING;
}
