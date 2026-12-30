/* Advance the envelope each tick and return a new PSG setting at segment boundaries. */
u8 G4SE01_updatePsgEnvelope(struct EnvelopeVoice *voice, u8 doubleVelocity)
{
    u8 setting = 0;
    u32 level = voice->velocity, target;
    struct NoteTrack *track;
    struct EnvelopeGain *gain;
    u16 period;
    int distance;

    if (!voice->remaining)
        setting = 1;
    G4SE01_advanceVoiceEnvelope((int *)voice);
    if (!setting)
        return PSG_ENV_INCREASE;

    if (doubleVelocity)
        level *= 2;
    level <<= 15;
    track = voice->track;
    level *= track->unk4D;
    level >>= 14;
    level *= track->param4E;
    level >>= 7;
    gain = (struct EnvelopeGain *)track->tempo;
    level *= gain->gain40;
    level >>= 7;
    level *= gain->gain41;
    level >>= 8;
    level *= gain->gain34;

    if (voice->channel == SOUND_WAVE) {
        level >>= 15;
        level *= voice->current;
        level >>= 22;
        voice->volume = level;
        level *= 5;
        level >>= 7;
        if (level > 4)
            level = 4;
        return level;
    }

    level >>= 15;
    voice->volume = level;
    level *= voice->current;
    level >>= 25;
    if (level & ~PSG_ENV_MAX_VOLUME)
        level = PSG_ENV_MAX_VOLUME;
    voice->volume = voice->volume * voice->target >> 25;
    if (voice->volume & ~PSG_ENV_MAX_VOLUME)
        voice->volume = PSG_ENV_MAX_VOLUME;

    target = voice->volume;
    if (target != level) {
        period = voice->remaining;
        period += 15;
        distance = target - level;
        if (distance < 0)
            distance = -distance;
        period = G4SE01_SignedDiv(period, distance);
    }
    if (target == level || !period) {
        setting = (level << 4) | PSG_ENV_INCREASE;
    } else {
        if (period & 0xfff8)
            period = PSG_ENV_MAX_PERIOD;
        setting = (level << 4) | period;
        if (level < target)
            setting |= PSG_ENV_INCREASE;
    }
    return setting;
}
