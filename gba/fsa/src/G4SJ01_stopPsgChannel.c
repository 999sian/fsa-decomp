void G4SJ01_unlinkTrackVoice(u8 *track, struct PsgVoice *voice);

/* Silence the hardware channel and detach the voice from its track. */
void G4SJ01_stopPsgChannel(struct PsgVoice *voice)
{
    if (voice->state) {
        switch (voice->id) {
        case PSG_SQUARE1:
            SOUND_REG8(PSG_SQUARE1_ENVELOPE) = PSG_ENV_INCREASE;
            SOUND_REG8(PSG_SQUARE1_CONTROL) = PSG_TRIGGER_WITH_LENGTH;
            break;
        case PSG_SQUARE2:
            SOUND_REG8(PSG_SQUARE2_ENVELOPE) = PSG_ENV_INCREASE;
            SOUND_REG8(PSG_SQUARE2_CONTROL) = PSG_TRIGGER_WITH_LENGTH;
            break;
        case PSG_WAVE:
            SOUND_REG8(PSG_WAVE_CONTROL) = 0;
            break;
        case PSG_NOISE:
            SOUND_REG8(PSG_NOISE_ENVELOPE) = PSG_ENV_INCREASE;
            SOUND_REG8(PSG_NOISE_CONTROL) = PSG_TRIGGER_WITH_LENGTH;
            break;
        }
        G4SJ01_unlinkTrackVoice(voice->track, voice);
        voice->state = PSG_IDLE;
    }
}
