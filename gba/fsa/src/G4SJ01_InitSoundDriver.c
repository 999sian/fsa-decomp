extern struct InstrumentBanks *gInstrumentBanks;

/* Select the instrument banks, reset the sound hardware and clear playback state. */
void G4SJ01_InitSoundDriver(struct InstrumentBanks *banks)
{
    gInstrumentBanks = banks;
    SOUND_REG8(SOUND_MASTER) = 0;
    SOUND_REG8(SOUND_MASTER) = SOUND_MASTER_ENABLE;
    SOUND_REG16(SOUND_MIX_L) = 0xFF77;
    SOUND_REG8(SOUND_MIX_H) = 0x0E;
    SOUND_REG16(SOUND_BIAS) = (SOUND_REG16(SOUND_BIAS) & 0x3FFF) | SOUND_BIAS_65KHZ;
    SOUND_REG16(PSG_SWEEP) = 8;
    SOUND_REG16(PSG_DUTY_ENVELOPE) = 0xF000;

    G4SJ01_InitSequenceCommandQueue();
    G4SJ01_InitFixedKeyInstrument();
    G4SJ01_InitPsgChannels();
    G4SJ01_ClearTrackTempoAndVoicePointers();
    G4SJ01_InitSequenceSlots();
}
