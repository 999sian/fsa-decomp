/* Stop any previous voices and initialize the track at stream zero. */
void G4SP01_InitSequenceTrack(struct NoteTrack *track, u8 *sequence, u32 initialValue)
{
    if (!track)
        return;
    if (track->tempo)
        G4SP01_StopSequenceTrack(track);

    track->unk34 = 0;
    track->reuseVoice = 0;
    track->muted = 0;
    track->unk00 = initialValue;
    track->tempo = (u16 *)sequence;
    track->head = NULL;
    G4SP01_SelectTrackStream(track, 0);

    track->pan = SOUND_CENTER;
    track->delay = 0;
    track->unk14 = 34;
    track->unk18 = 0;
    track->slideEnabled = 0;
    track->slideFlags = 0;
    track->slideKey = 0;
    track->slideStart = 0;
    track->slideTime = 0;
    track->unk4D = 128;
    track->param4E = 128;
    track->bend = 0;
    track->bendRange = 2;
    track->transpose = 0;

    if (((struct SequenceSlot *)sequence)->unk43 == 1) {
        track->priority = TRACK_PRIORITY_ALT;
        track->unk4C = 127;
        track->flag53 = 1;
    } else {
        track->priority = TRACK_PRIORITY_DEFAULT;
        track->unk4C = 0;
        track->flag53 = 0;
    }
    track->unk44 = 127;
    track->unk48 = 127;
    track->unk46 = 0;
    track->cursor = track->storage;
}
