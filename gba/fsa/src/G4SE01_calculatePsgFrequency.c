extern u32 G4SE01___udivsi3(u32, u32);
extern u32 G4SE01_sPitchRatios[];
extern s8 G4SE01_sVibratoSine[];
/* Advance the slide and vibrato, then return the pitch adjusted for track bend and both effects. */
u32 G4SE01_calculatePsgFrequency(struct PitchVoice *voice)
{
  u32 frequency = voice->baseFrequency;
  struct PitchTrack *track = voice->track;
  struct VoiceSlide *slide = &voice->slide;
  struct VoiceVibrato *vibrato;
  u32 scale;
  struct VoiceSlide *activeSlide;
  s8 sine;

  if (slide->delay)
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
      scale = track->bend;
      scale *= G4SE01_sPitchRatios[track->bendRange + NOTE_CENTER_KEY];
      scale += BEND_UNITY;
      if (!voice->channel)
      {
        scale >>= 7;
        frequency *= scale;
        frequency >>= 15;
      }
      else
      {
        frequency = PSG_PERIOD_BASE - frequency;
        frequency <<= 22;
        frequency = G4SE01___udivsi3(frequency, scale);
        frequency = PSG_PERIOD_BASE - frequency;
      }
    }
    else
    {
      scale = -track->bend;
      scale *= G4SE01_sPitchRatios[track->bendRange + 48];
      scale += BEND_UNITY;
      if (!voice->channel)
      {
        frequency <<= 15;
        scale >>= 7;
        frequency = G4SE01___udivsi3(frequency, scale);
      }
      else
      {
        frequency = PSG_PERIOD_BASE - frequency;
        {
          scale >>= 7;
          frequency *= scale;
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
  scale = vibrato->params[2];
  if (scale)
  {
    if (!vibrato->delay)
    {
      sine = G4SE01_sVibratoSine[vibrato->phase >> 1];
      if (!voice->channel)
      {
        if (sine >= 0)
        {
          frequency += ((sine * frequency) * scale) >> 19;
        }
        else
        {
          frequency <<= 12;
          frequency = G4SE01___udivsi3(frequency, 65536 + (((-sine) * scale) >> 3));
          frequency <<= 4;
        }
      }
      else
      {

        u32 factor, base;
        u32 result;
        if (sine >= 0)
        {
          factor = sine;
          base = (PSG_PERIOD_BASE - frequency) << 19;
          factor *= scale;
          factor += VIBRATO_UNITY;
          result = G4SE01___udivsi3(base, factor);
        }
        else
        {
          base = PSG_PERIOD_BASE;
          factor = -sine;
          base -= frequency;
          factor *= scale;
          factor += VIBRATO_UNITY;
          base *= factor;
          result = base >> 19;
        }
        frequency = PSG_PERIOD_BASE;
        frequency -= result;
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
