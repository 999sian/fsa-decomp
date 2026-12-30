extern struct SequenceSlotParams gSequenceSlots[];
void G4SP01_StartSequenceById(int slot, int sequenceId);
void G4SP01_StartSequenceTrackByIndex(int slot, int sequenceId, int trackIndex);
void G4SP01_SetSequenceSlotFlag0(int slot, u8 value);
void G4SP01_FadeOutSequenceSlot(int slot, int ticks);

/* Dispatch a sequence command. Starting a track packs the slot and sequence ID into one argument. */
void G4SP01_DispatchSequenceCommand(struct SequenceCommand *cmd)
{
    struct SequenceSlotParams *slot = &gSequenceSlots[cmd->argument];

    switch (cmd->opcode) {
    case SEQ_CMD_START:
        G4SP01_StartSequenceById(cmd->argument, cmd->value);
        break;
    case SEQ_CMD_START_TRACK:
        G4SP01_StartSequenceTrackByIndex(cmd->argument >> 16, cmd->argument & 0xFFFF, cmd->value);
        break;
    case SEQ_CMD_FADE_OUT:
        G4SP01_FadeOutSequenceSlot(cmd->argument, cmd->value);
        break;
    case SEQ_CMD_SET_FLAG0:
        G4SP01_SetSequenceSlotFlag0(cmd->argument, cmd->value);
        break;
    case SEQ_CMD_SET_PARAM_44:
        slot->param44 = cmd->value;
        break;
    case SEQ_CMD_SET_EXTRA_STEP:
        slot->extraStep = cmd->value;
        break;
    case SEQ_CMD_SET_PARAM_41:
        slot->param41 = cmd->value;
        break;
    }
}
