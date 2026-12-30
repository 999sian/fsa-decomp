extern u32 G4SP01___udivsi3(u32, u32);
extern u32 G4SP01_gPitchBendFactors[];
extern s8 G4SP01_gVibratoSamples[];
// Advance the pitch slide and vibrato, then return the bent PCM frequency or PSG register offset.
u32 G4SP01_calculateVoiceFrequency(struct PitchVoice *voice)
{
    u32 frequency = voice->baseFrequency;
    struct PitchTrack *track = voice->track;
    struct VoiceSlide *slide = &voice->slide;
    struct VoiceVibrato *vibrato;
    u32 amount;
    struct VoiceSlide *activeSlide;
    s8 sample;
    if ((&voice->slide)->delay)
    {
        slide->delay--;
    }
    else if (slide->ticksLeft)
    {
        slide->offset += slide->step;
        activeSlide = &voice->slide;
        if (!(--slide->ticksLeft))
        {
            activeSlide->offset = slide->target;
        }
    }
    frequency += slide->offset;
    if (track->bend)
    {
        if (track->bend > 0)
        {
            amount = track->bend;
            amount *= G4SP01_gPitchBendFactors[track->bendRange + 48];
            amount += BEND_UNITY;
            if (voice->channel == VOICE_PCM)
            {
                amount >>= 7;
                frequency *= amount;
                frequency >>= 15;
            }
            else
            {
                frequency = PSG_PERIOD_BASE - frequency;
                frequency <<= 22;
                frequency = G4SP01___udivsi3(frequency, amount);
                frequency = PSG_PERIOD_BASE - frequency;
            }
        }
        else
        {
            amount = -track->bend;
            amount *= G4SP01_gPitchBendFactors[track->bendRange + 48];
            amount += BEND_UNITY;
            if (voice->channel == VOICE_PCM)
            {
                frequency <<= 15;
                amount >>= 7;
                frequency = G4SP01___udivsi3(frequency, amount);
            }
            else
            {
                frequency = PSG_PERIOD_BASE - frequency;
                {
                    amount >>= 7;
                    frequency *= amount;
                    frequency >>= 15;
                }
                if (frequency < PSG_PERIOD_BASE)
                {
                    frequency = PSG_PERIOD_BASE - frequency;
                }
                else
                {
                    frequency = 0;
                }
            }
        }
    }
    vibrato = &voice->vibrato;
    amount = vibrato->params[2];
    if (amount)
    {
        if (!vibrato->delay)
        {
            sample = G4SP01_gVibratoSamples[vibrato->phase >> 1];
            if (voice->channel == VOICE_PCM)
            {
                if (sample >= 0)
                {
                    frequency += ((sample * frequency) * amount) >> 19;
                }
                else
                {
                    frequency <<= 12;
                    frequency = G4SP01___udivsi3(frequency, 65536 + (((-sample) * amount) >> 3));
                    frequency <<= 4;
                }
            }
            else
            {
                u32 factor, base;
                u32 period;
                if (sample >= 0)
                {
                    factor = sample;
                    base = (PSG_PERIOD_BASE - frequency) << 19;
                    factor *= amount;
                    factor += VIBRATO_UNITY;
                    period = G4SP01___udivsi3(base, factor);
                }
                else
                {
                    base = PSG_PERIOD_BASE;
                    factor = -sample;
                    base -= frequency;
                    factor *= amount;
                    factor += VIBRATO_UNITY;
                    base *= factor;
                    period = base >> 19;
                }
                frequency = PSG_PERIOD_BASE;
                frequency -= period;
            }
            vibrato->phase += vibrato->params[1];
            if ((vibrato->phase >> 1) > 255)
            {
                vibrato->phase -= VIBRATO_CYCLE;
            }
        }
        else
        {
            vibrato->delay--;
        }
    }
    return frequency;
}
