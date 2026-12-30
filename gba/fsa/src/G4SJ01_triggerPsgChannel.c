extern u8 *gLoadedPsgWave;
extern u8 G4SJ01_sPsgWaveVolumeRegs[];

/* Trigger a PSG note, reloading wave RAM only when the waveform changes. */
void G4SJ01_triggerPsgChannel(struct PsgTriggerVoice *voice, u8 volume)
{
    u8 noise;

    switch (voice->channel) {
    case SOUND_SQUARE1:
        SOUND_REG8(0x60) = voice->instrument[8];
        SOUND_REG16(0x64) = voice->baseFrequency | SOUND_TRIGGER;
        SOUND_REG8(0x63) = volume;
        if (voice->instrument[1] & INSTR_SEQUENCE)
            SOUND_REG8(0x62) = voice->waveform.sequence->values[0] << 6;
        else
            SOUND_REG8(0x62) = voice->waveform.duty << 6;
        SOUND_REG16(0x64) = voice->baseFrequency | SOUND_TRIGGER;
        break;
    case SOUND_SQUARE2:
        SOUND_REG8(0x69) = volume;
        SOUND_REG16(0x6c) = voice->baseFrequency | SOUND_TRIGGER;
        SOUND_REG8(0x68) = voice->waveform.duty << 6;
        break;
    case SOUND_WAVE:
        if (voice->waveform.wave != gLoadedPsgWave) {
            SOUND_REG8(0x70) = 0;
            G4SJ01_CpuSet(voice->waveform.wave, PSG_WAVE_RAM, 8);
            gLoadedPsgWave = voice->waveform.wave;
        }
        SOUND_REG8(0x70) = PSG_WAVE_ENABLE_BANK1;
        SOUND_REG16(0x74) = voice->baseFrequency | SOUND_TRIGGER;
        SOUND_REG8(0x73) = G4SJ01_sPsgWaveVolumeRegs[volume];
        SOUND_REG8(0x72) = 0;
        break;
    case SOUND_NOISE:
        SOUND_REG8(0x79) = volume;
        if (voice->instrument[1] & INSTR_SEQUENCE) {
            noise = G4SJ01_getNoiseRegisterValue((u16)voice->baseFrequency);
            if (voice->waveform.sequence->values[0])
                noise |= PSG_NOISE_SHORT;
        } else {
            noise = G4SJ01_getNoiseRegisterValue((u16)voice->baseFrequency);
            if (voice->waveform.duty)
                noise |= PSG_NOISE_SHORT;
        }
        SOUND_REG8(0x7c) = noise;
        SOUND_REG8(0x7d) = PSG_NOISE_TRIGGER;
        SOUND_REG8(0x78) = 0;
        break;
    }
}
