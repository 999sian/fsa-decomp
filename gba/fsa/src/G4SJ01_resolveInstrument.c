extern struct InstrumentBanks *gInstrumentBanks;
extern struct NoteInstrument gFixedKeyInstrument;
extern u8 D_02030534[];
#define G4SJ01_sFixedKeyData D_02030534

// Resolve a program and key to an instrument and its playback data.
void G4SJ01_resolveInstrument(struct In *track, u8 key, struct Out *result)
{
#define selection ((struct InstrumentSelection *)track)
#define note ((struct ResolvedNote *)result)
    struct InstrumentBanks *banks = gInstrumentBanks;
    u16 bankId = (*selection->bankMap)[selection->bank];
    u32 *offsets = banks->offsets;
    u8 *bank = (u8 *)offsets + offsets[bankId];
    struct NoteInstrument *program = (struct NoteInstrument *)
        (bank + *(u16 *)(bank + ((unsigned)selection->program << 1)));

    note->overridePan = 0;
    note->fixedKey = 0;
    if (program->type & INSTR_MAP_MASK) {
        if (program->type == INSTR_KEY_MAP) {
            struct InstrumentKeyEntry *keys = (struct InstrumentKeyEntry *)(bank + program->index);

            key -= *(u8 *)&program->dataOffset;
            note->overridePan = 1;
            note->pan = keys[key].pan;
            note->instrument = (struct NoteInstrument *)(bank + keys[key].offset);
            note->data = (u32)(bank + note->instrument->dataOffset);
        } else if (program->type == INSTR_FIXED_KEY) {
            u16 *indices = (u16 *)(bank + program->index);

            gFixedKeyInstrument.index = indices[key];
            note->instrument = &gFixedKeyInstrument;
            note->data = (u32)G4SJ01_sFixedKeyData;
            note->fixedKey = 1;
        } else if (program->type == INSTR_RANGE_MAP) {
            struct InstrumentRange *range = (struct InstrumentRange *)(bank + program->index);

            while (key > range->maxKey)
                range++;
            note->instrument = (struct NoteInstrument *)(bank + range->offset);
            note->data = (u32)(bank + note->instrument->dataOffset);
        }
    } else {
        note->instrument = program;
        note->data = (u32)(bank + program->dataOffset);
    }

    if (note->instrument->type == VOICE_WAVE)
        note->wave = (u32)(bank + program->index);
    if (note->instrument->flags & INSTR_SEQUENCE)
        note->sequence = (u32)(bank + note->instrument->index);
#undef note
#undef selection
}

#undef G4SJ01_sFixedKeyData
