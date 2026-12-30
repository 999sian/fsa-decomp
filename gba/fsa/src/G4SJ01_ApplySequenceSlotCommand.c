void G4SJ01_FadeOutSequenceSlot(int slot, int ticks);
void G4SJ01_SetSequenceSlotFlag0(int slot, u8 value);

/* Consume one mask bit per slot to start a fade or update flag bit 0. */
void G4SJ01_ApplySequenceSlotCommand(struct SequenceSlotCommand *command)
{
    int slot = 0;

    switch (command->opcode) {
    case SEQUENCE_FADE_OUT:
        while (command->slotMask && slot < SEQUENCE_SLOT_COUNT) {
            if (command->slotMask & 1)
                G4SJ01_FadeOutSequenceSlot(slot, command->argument);
            slot++;
            command->slotMask >>= 1;
        }
        break;
    case SEQUENCE_SET_FLAG0:
        while (command->slotMask && slot < SEQUENCE_SLOT_COUNT) {
            if (command->slotMask & 1)
                G4SJ01_SetSequenceSlotFlag0(slot, command->argument);
            slot++;
            command->slotMask >>= 1;
        }
        break;
    }
}
