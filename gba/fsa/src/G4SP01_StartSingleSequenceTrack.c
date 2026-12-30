void G4SP01_StopSequenceSlot(int);
extern struct SequenceSlot gSequenceSlots[];
void G4SP01_ResetSequenceSlotParams(struct SequenceSlot *);
struct NoteTrack *G4SP01_FindFreeSequenceTrack(void);
void G4SP01_InitSequenceTrack(struct NoteTrack *, u8 *, u32);

/* Replace the slot's sequence with one track selected by its byte offset. */
void G4SP01_StartSingleSequenceTrack(int slotIndex, u16 *trackOffsets, void *data, int trackIndex)
{
    struct SequenceSlot *slot = &gSequenceSlots[slotIndex];

    if (slot->active)
        G4SP01_StopSequenceSlot(slotIndex);

    slot->data = (u8 *)trackOffsets;
    slot->arg = (int)data;
    slot->unk43 = 1;
    G4SP01_ResetSequenceSlotParams(slot);
    slot->tracks[0] = G4SP01_FindFreeSequenceTrack();
    G4SP01_InitSequenceTrack(slot->tracks[0], (u8 *)slot,
                             (u32)(slot->data + ((u16 *)slot->data)[trackIndex]));
    slot->active = SEQUENCE_PLAYING;
}
