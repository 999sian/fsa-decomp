extern u32 G4SP01_gPitchBendFactors[];
extern u16 D_0202F61C[];
#define G4SP01_gPsgFrequencies D_0202F61C

/* Transpose from the instrument root key to a PCM ratio, noise index or PSG frequency value. */
u32 G4SP01_getVoicePitch(u8 *voiceType, u8 key, u8 rootKey)
{
    s16 index = key + NOTE_CENTER_KEY - rootKey;

    if (index < 0)
        index = 0;
    else if (index >= VOICE_PITCH_INDEX_LIMIT)
        index = VOICE_PITCH_INDEX_LIMIT;

    if (*voiceType == VOICE_PCM)
        return G4SP01_gPitchBendFactors[index];
    else if (*voiceType == PSG_NOISE)
        return index;
    else
        return G4SP01_gPsgFrequencies[index];
}

#undef G4SP01_gPsgFrequencies
