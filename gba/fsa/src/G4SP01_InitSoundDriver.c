extern struct InstrumentBanks *gInstrumentBanks;

/* Reset the sound hardware and initialize the driver for these instrument banks. */
void G4SP01_InitSoundDriver(struct InstrumentBanks *banks)
{
    gInstrumentBanks = banks;
    SOUND_REG8(SOUND_MASTER) = 0;
    SOUND_REG8(SOUND_MASTER) = SOUND_MASTER_ENABLE;
    SOUND_REG16(SOUND_MIX_L) = 0xFF77;
    SOUND_REG8(SOUND_MIX_H) = 0x0E;
    SOUND_REG16(SOUND_BIAS) = (SOUND_REG16(SOUND_BIAS) & 0x3FFF) | SOUND_BIAS_65KHZ;
    SOUND_REG16(PSG_SWEEP) = 8;
    SOUND_REG16(PSG_DUTY_ENVELOPE) = 0xF000;

    G4SP01_InitSequenceCommandQueue();
    G4SP01_InitFixedKeyInstrument();
    G4SP01_InitPsgChannels();
    G4SP01_ClearTrackTempoAndVoicePointers();
    G4SP01_InitSequenceSlots();
}
