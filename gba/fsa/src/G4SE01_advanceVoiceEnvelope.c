/* Advance the envelope one tick, repeating the last step at a negative duration. */
int G4SE01_advanceVoiceEnvelope(int *voice)
{
    struct VoiceEnvelope *env = (struct VoiceEnvelope *)(voice + VOICE_ENVELOPE_WORD);

    if (!env->remaining) {
        voice[VOICE_ENVELOPE_WORD] = env->target;
        env->index++;
        if (env->steps[env->index].duration < 0)
            env->index--;

        env->target = env->steps[env->index].value;
        env->remaining = env->steps[env->index].duration;
        env->delta = env->target;
        env->delta -= voice[VOICE_ENVELOPE_WORD];
        env->delta = G4SE01_SignedDiv(env->delta, env->remaining);
    }

    env->current += env->delta;
    env->remaining--;
    return env->current;
}
