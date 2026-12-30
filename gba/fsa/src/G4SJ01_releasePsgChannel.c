/* Start PSG release and detach the voice unless the track is reusing it. */
void G4SJ01_releasePsgChannel(struct PsgVoice *voice)
{
    u16 frequency;
    u8 envelope;

    if (voice->state != SOUND_PLAYING)
        return;
    if (((struct NoteTrack *)voice->track)->reuseVoice)
        return;

    frequency = voice->frequency;
    envelope = voice->decay;
    if (voice->id == SOUND_WAVE) {
        voice->state = PSG_WAVE_RELEASING;
    } else {
        u8 period = envelope >> 5;
        if (!period)
            envelope = 0;
        else
            envelope = period | (voice->volume << 4);

        switch (voice->id) {
        case SOUND_SQUARE1:
            SOUND_REG8(PSG_SQUARE1_ENVELOPE) = envelope;
            SOUND_REG16(PSG_SQUARE1_FREQ) = frequency | SOUND_TRIGGER;
            SOUND_REG8(PSG_SQUARE1_LENGTH_DUTY) &= SOUND_DUTY_MASK;
            break;
        case SOUND_SQUARE2:
            SOUND_REG8(PSG_SQUARE2_ENVELOPE) = envelope;
            SOUND_REG16(PSG_SQUARE2_FREQ) = frequency | SOUND_TRIGGER;
            SOUND_REG8(PSG_SQUARE2_LENGTH_DUTY) &= SOUND_DUTY_MASK;
            break;
        case SOUND_NOISE:
            SOUND_REG8(PSG_NOISE_ENVELOPE) = envelope;
            SOUND_REG8(PSG_NOISE_CONTROL) = PSG_NOISE_TRIGGER;
            break;
        }
        voice->state = PSG_IDLE;
    }
    if (!voice->overridePan)
        voice->pan = ((struct NoteTrack *)voice->track)->pan;
    G4SJ01_unlinkTrackVoice(voice->track, voice);
}
