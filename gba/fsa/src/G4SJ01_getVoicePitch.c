extern u32 G4SJ01_gSemitoneRatios[];
extern u16 D_02030558[];

/* Transpose from the instrument root key to a PCM ratio, noise index or PSG frequency value. */
u32 G4SJ01_getVoicePitch(u8 *voiceType, u8 key, u8 rootKey)
{
    s16 index = key + NOTE_CENTER_KEY - rootKey;

    if (index < 0)
        index = 0;
    else if (index >= VOICE_PITCH_INDEX_LIMIT)
        index = VOICE_PITCH_INDEX_LIMIT;

    if (*voiceType == VOICE_PCM)
        return G4SJ01_gSemitoneRatios[index];
    else if (*voiceType == PSG_NOISE)
        return index;
    else
        return D_02030558[index];
}
