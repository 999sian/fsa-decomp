extern u32 G4SE01_sPitchRatios[];
extern u16 G4SE01_sPsgFrequencyValues[];

/* Transpose from the instrument root key to a PCM ratio, noise index or PSG frequency value. */
u32 G4SE01_getVoicePitch(u8 *voiceType, u8 key, u8 rootKey)
{
    s16 index = key + NOTE_CENTER_KEY - rootKey;

    if (index < 0)
        index = 0;
    else if (index >= VOICE_PITCH_INDEX_LIMIT)
        index = VOICE_PITCH_INDEX_LIMIT;

    if (*voiceType == VOICE_PCM)
        return G4SE01_sPitchRatios[index];
    else if (*voiceType == PSG_NOISE)
        return index;
    else
        return G4SE01_sPsgFrequencyValues[index];
}
