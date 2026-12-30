extern struct SequenceSlot gSequenceSlots[];

/* Consume the mask one track at a time, skipping empty slots. */
void G4SE01_ApplyTrackCommand(struct TrackCommand *cmd)
{
    u32 arg = cmd->argument;
    struct SequenceSlot *sequence = &gSequenceSlots[arg >> 16];
    int i = 0;
    u8 value, bend;

    switch (cmd->opcode) {
    case TRACK_SET_MUTE:
        value = arg;
        while (cmd->trackMask && i < SEQUENCE_TRACK_COUNT) {
            if ((cmd->trackMask & 1) && sequence->tracks[i]) {
                sequence->tracks[i]->muted = value;
            }
            i++;
            cmd->trackMask >>= 1;
        }
        break;
    case TRACK_SET_PARAM_4E:
        value = arg;
        while (cmd->trackMask && i < SEQUENCE_TRACK_COUNT) {
            if ((cmd->trackMask & 1) && sequence->tracks[i]) {
                sequence->tracks[i]->param4E = value;
            }
            i++;
            cmd->trackMask >>= 1;
        }
        break;
    case TRACK_SET_BEND:
        value = (arg & 0xff00) >> 8;
        bend = arg;
        while (cmd->trackMask && i < SEQUENCE_TRACK_COUNT) {
            if ((cmd->trackMask & 1) && sequence->tracks[i]) {
                sequence->tracks[i]->bendRange = value;
                sequence->tracks[i]->bend = bend;
            }
            i++;
            cmd->trackMask >>= 1;
        }
        break;
    case TRACK_SET_PAN:
        value = arg;
        while (cmd->trackMask && i < SEQUENCE_TRACK_COUNT) {
            if ((cmd->trackMask & 1) && sequence->tracks[i]) {
                sequence->tracks[i]->pan = value;
            }
            i++;
            cmd->trackMask >>= 1;
        }
        break;
    }
}
