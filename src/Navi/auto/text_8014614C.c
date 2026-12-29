// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x8014614c-0x8014637c (1 functions). split_file divides it into the game's real files.
#include "types.h"

#define MIDI_CTRL_PORTAMENTO 0x41
#define VOICE_ID_NONE 0xffffffff

#define SOUND_TYPE_MASK 0xC000
#define SOUND_TYPE_MACRO 0x0000
#define SOUND_TYPE_KEYMAP 0x4000
#define SOUND_TYPE_LAYER 0x8000

struct FX_DATA {
    u16 fxId;
    u16 id;
    u8 maxVoices;
    u8 priority;
    u8 volume;
    u8 panning;
    u8 key;
    u8 vGroup;
};

extern "C" FX_DATA* fn_80149AFC(u16 fid);
extern "C" u16 fn_80155F70(u8 controller, u8 channel, u8 set);
extern "C" u32 fn_8014408C(u8 key, u8 midi, u8 midiSet, u32 isMaster, u32* rejected);
extern "C" u32 fn_8014D4B8(u16 id, u8 prio, u8 maxVoices, u16 allocId, u32 key, u8 vol, u8 pan, u8 midi, u8 midiSet, u8 section, u16 step, u16 trackId, u32 isMaster, u8 vGroup, u8 studio, u32 itd);
extern "C" u32 fn_801446C8(u16 id, u8 prio, u8 maxVoices, u16 allocId, u32 key, u8 vol, u8 pan, u8 midi, u8 midiSet, u8 section, u16 step, u16 trackId, u32 isMaster, u8 vGroup, u8 studio, u32 itd);
extern "C" u32 fn_80144308(u16 id, u8 prio, u8 maxVoices, u16 allocId, u32 key, u8 vol, u8 pan, u8 midi, u8 midiSet, u8 section, u16 step, u16 trackId, u32 isMaster, u8 vGroup, u8 studio, u32 itd);

static inline u32 checkPortamento(u32 key, u8 midi, u8 midiSet, u32* voiceId) {
    u32 rejected;

    if (fn_80155F70(MIDI_CTRL_PORTAMENTO, midi, midiSet) > 0x1f80) {
        *voiceId = fn_8014408C(key & 0x7f, midi, midiSet, 1, &rejected);
        return rejected == 0;
    }
    *voiceId = VOICE_ID_NONE;
    return 1;
}

static inline u32 synthStartSound(u16 id, u8 prio, u8 maxVoices, u32 key, u8 vol, u8 pan, u8 midi, u8 midiSet,
                                  u8 section, u16 step, u16 trackId, u8 vGroup, s16 prioOffset, u8 studio, u32 itd) {
    u32 voiceId;
    u32 p = prio + prioOffset;
    if (p > 0xff) {
        p = 0xff;
    }
    prio = p;

    switch (id & SOUND_TYPE_MASK) {
    case SOUND_TYPE_MACRO:
        if (!checkPortamento(key, midi, midiSet, &voiceId)) {
            return VOICE_ID_NONE;
        }
        if (voiceId != VOICE_ID_NONE) {
            return voiceId;
        }
        return fn_8014D4B8(id, prio, maxVoices, id, key, vol, pan, midi, midiSet, section, step, trackId, 1, vGroup,
                           studio, itd);
    case SOUND_TYPE_KEYMAP:
        return fn_801446C8(id, prio, maxVoices, id, key, vol, pan, midi, midiSet, section, step, trackId, 1, vGroup,
                           studio, itd);
    case SOUND_TYPE_LAYER:
        return fn_80144308(id, prio, maxVoices, id, key, vol, pan, midi, midiSet, section, step, trackId, 1, vGroup,
                           studio, itd);
    }
    return VOICE_ID_NONE;
}

#pragma scheduling 603
extern "C" u32 fn_8014614C(u16 fid, u8 vol, u8 pan, u8 studio, u32 itd) {
    u32 vid = VOICE_ID_NONE;
    FX_DATA* fx = fn_80149AFC(fid);
    if (fx != NULL) {
        if (vol == 0xff) {
            vol = fx->volume;
        }
        if (pan == 0xff) {
            pan = fx->panning;
        }
        vid = synthStartSound(fx->id, fx->priority, fx->maxVoices, fx->key | 0x80, vol, pan, 0xff, 0xff, 0, 0, 0xff,
                              fx->vGroup, 0, studio, itd);
    }
    return vid;
}
#pragma scheduling reset
