extern u8 G4SE01_sChannelByInstrumentType[];
extern struct NoteVoice *G4SE01_acquirePsgChannel(u8, u8);
extern u32 G4SE01___udivsi3(u32, u32);
extern int G4SE01_SignedDiv(int, int);

/* Start or reuse a track voice and configure its pitch slide and waveform. */
void G4SE01_startPsgNote(struct T *trackData, u8 key, u8 velocity, u32 length)
{
#define track ((struct NoteTrack *)trackData)
    struct ResolvedNote note;
    u16 *tempo = track->tempo;
    u8 originalKey = key;
    struct NoteInstrument *instrument;
    struct NoteVoice *voice;
    u32 slidePitch;

    if (track->muted)
        return;

    key += track->transpose;
    G4SE01_resolveInstrument((struct In *)track, key, (struct Out *)&note);
    instrument = note.instrument;
    if (instrument->flags & INSTR_BASE_TEMPO)
        length = G4SE01___udivsi3(length, tempo[24]);
    else
        length = G4SE01___udivsi3(length, tempo[24] + (s16)tempo[25]);

    if (track->reuseVoice && track->head) {
        voice = track->head;
    } else {
        voice = G4SE01_acquirePsgChannel(G4SE01_sChannelByInstrumentType[instrument->type], track->priority);
        if (!voice)
            return;

        G4SE01_linkTrackVoice(track, voice);
        voice->key = originalKey;
        voice->position = 0;
        voice->params = &track->delay;
        voice->phase = 0;
        voice->delay = track->delay;
        voice->instrumentData = note.data;
        voice->unk40 = 0;
        voice->unk44 = 0;
        voice->unk48 = 0;
        voice->unk50 = 255;
        voice->decay = instrument->decay;
        voice->instrument = instrument;
    }

    voice->overridePan = note.overridePan;
    if (voice->overridePan) {
        key = NOTE_CENTER_KEY;
        voice->pan = note.pan;
    } else if (note.fixedKey) {
        key = NOTE_CENTER_KEY;
    }

    voice->velocity = velocity;
    voice->volume = 0;
    voice->ticksLeft = length;
    voice->unk1A = track->unk4C;
    voice->baseFrequency = G4SE01_getVoicePitch((u8 *)voice, key, instrument->rootKey);
    if (!track->slideEnabled) {
        G4SE01_bzero(&voice->slide, sizeof(voice->slide));
    } else {
        slidePitch = G4SE01_getVoicePitch((u8 *)voice, track->slideKey, instrument->rootKey);
        voice->slide.start = track->slideStart;
        voice->slide.duration = length * track->slideTime >> 8;
        if (track->slideFlags & SLIDE_FROM_NOTE) {
            voice->slide.delta = slidePitch - voice->baseFrequency;
        } else {
            voice->slide.delta = voice->baseFrequency - slidePitch;
            voice->baseFrequency = slidePitch;
        }
        voice->slide.step = voice->slide.delta;
        voice->slide.step = G4SE01_SignedDiv(voice->slide.step, voice->slide.duration);
        if (track->slideFlags & SLIDE_CHAIN)
            track->slideKey = key;
        else
            track->slideEnabled = 0;
        voice->slide.elapsed = 0;
    }

    if (voice->channel == VOICE_PCM) {
        voice->sample = (u8 *)track->sampleOffsets + track->sampleOffsets[instrument->index];
    } else if (voice->channel != VOICE_WAVE) {
        if (instrument->flags & INSTR_SEQUENCE)
            voice->waveform.data = note.sequence;
        else
            voice->waveform.duty = instrument->index;
    } else {
        voice->waveform.data = note.wave;
    }

    if (!length)
        G4SE01_releasePsgChannel(voice);
#undef track
}
