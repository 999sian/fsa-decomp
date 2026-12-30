u8 G4SJ01_getNoiseRegisterValue(u16);
extern struct PsgVoice gPsgChannels[];
extern u8 G4SJ01_sPsgWaveVolumeRegs[];
void G4SJ01_releasePsgChannel(struct PsgVoice *);
u32 G4SJ01_calculateVoiceFrequency(struct PsgVoice *);
u8 G4SJ01_updatePsgEnvelope(struct PsgVoice *, int);
void G4SJ01_stopPsgChannel(struct PsgVoice *);

/* Advance each PSG voice one tick and apply its pan, pitch, envelope and duty to the hardware. */
void G4SJ01_updatePsgChannels(void)
{
    int i;

    for (i = 0; i < 4; i++) {
        struct PsgVoice *voice = &gPsgChannels[i];
        u32 frequency;
        u8 pan, envelope, bit, mask, duty;
        volatile u8 *routing;

        if (voice->state == SOUND_PLAYING && !voice->ticksLeft)
            G4SJ01_releasePsgChannel(voice);
        if (!voice->state)
            continue;

        if (voice->state == SOUND_PLAYING) {
            frequency = G4SJ01_calculateVoiceFrequency(voice);
            voice->frequency = frequency;
            pan = voice->overridePan ? voice->pan : voice->track[75];
        } else {
            frequency = voice->frequency;
            pan = voice->pan;
        }
        envelope = G4SJ01_updatePsgEnvelope(voice, pan != SOUND_CENTER);
        routing = &SOUND_REG8(0x81);
        bit = voice->id - 1;
        mask = ~(0x11 << bit);
        if (pan == SOUND_CENTER)
            *routing = (*routing & mask) | (0x11 << bit);
        else if (pan < SOUND_CENTER)
            *routing = (*routing & mask) | (0x10 << bit);
        else
            *routing = (*routing & mask) | (1 << bit);

        if (voice->state == SOUND_PLAYING) {
            if (!voice->position) {
                G4SJ01_triggerPsgChannel(voice, envelope);
                voice->position = 1;
                voice->ticksLeft--;
                continue;
            }
            voice->position++;
            voice->ticksLeft--;
        } else if (voice->id == SOUND_WAVE) {
            u32 volume = voice->volume = ((voice->decay + 230) * voice->volume) >> 9;
            if (pan != SOUND_CENTER)
                volume *= 2;
            volume *= 5;
            volume >>= 7;
            if (volume) {
                if (volume > 4)
                    volume = 4;
                {
                    u8 index = volume;
                    SOUND_REG8(0x73) = G4SJ01_sPsgWaveVolumeRegs[index];
                }
            } else {
                G4SJ01_stopPsgChannel(voice);
            }
            continue;
        }

        if (voice->instrument[1] & 1) {
            struct DutySequence *sequence = voice->sequence;
            if (voice->position < sequence->length)
                duty = sequence->values[voice->position];
            else
                duty = sequence->values[sequence->length - 1];
        } else {
            duty = SOUND_KEEP_DUTY;
        }

        switch (voice->id) {
        case SOUND_SQUARE1:
            if (envelope != SOUND_KEEP_VOLUME) {
                SOUND_REG8(0x63) = envelope;
                SOUND_REG16(0x64) = frequency | SOUND_TRIGGER;
            } else if (voice->instrument[8] == 8) {
                SOUND_REG16(0x64) = frequency;
            }
            SOUND_REG8(0x62) &= SOUND_DUTY_MASK;
            if (duty != SOUND_KEEP_DUTY)
                SOUND_REG8(0x62) = duty << 6;
            break;
        case SOUND_SQUARE2:
            if (envelope != SOUND_KEEP_VOLUME) {
                SOUND_REG8(0x69) = envelope;
                SOUND_REG16(0x6C) = frequency | SOUND_TRIGGER;
            } else {
                SOUND_REG16(0x6C) = frequency;
            }
            SOUND_REG8(0x68) &= SOUND_DUTY_MASK;
            if (duty != SOUND_KEEP_DUTY)
                SOUND_REG8(0x68) = duty << 6;
            break;
        case SOUND_WAVE:
            SOUND_REG16(0x74) = (SOUND_REG16(0x74) & 0x4000) | frequency;
            if (envelope != SOUND_KEEP_VOLUME)
                SOUND_REG8(0x73) = G4SJ01_sPsgWaveVolumeRegs[envelope];
            break;
        case SOUND_NOISE:
            if (envelope != SOUND_KEEP_VOLUME) {
                SOUND_REG8(0x79) = envelope;
                SOUND_REG8(0x7D) = 0x80;
            }
            if (duty != SOUND_KEEP_DUTY)
                SOUND_REG8(0x7C) = G4SJ01_getNoiseRegisterValue(frequency) | (duty ? 8 : 0);
            else
                SOUND_REG8(0x7C) = G4SJ01_getNoiseRegisterValue(frequency) | (SOUND_REG8(0x7C) & 8);
            break;
        }
    }
}
