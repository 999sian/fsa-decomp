#include "Game/RegionalOffsets.h"
#include "JSystem/JAudio/Interface/JAISoundParams.h"
#include "JSystem/JAudio/Interface/JAISound.h"
#include "JSystem/JAudio/Interface/JAISoundHandles.h"
#include "JSystem/JAudio/System/JASDriver.h"
#include "JSystem/JAudio/System/JASAudioReseter.h"
#include "JSystem/JAudio/System/JASHeapCtrl.h"
#include "JSystem/JAudio/JASFakeMatchFSA.h"
#include "JSystem/JAudio/Interface/JAIAudience.h"
#include "JSystem/JAudio/JAUSectionHeap.h"
#include "JSystem/JAudio/JAUSoundMgr.h"
#include "JSystem/JAudio/JAUAudience.h"
#include "JSystem/JAudio/System/JASWaveArcLoader.h"
#include "JSystem/JAudio/System/JASDsp.h"
#include "JSystem/JAudio/System/JASAudioReseter.h"
#include "JSystem/JAudio/JAUSoundObject.h"
#include "Game/FsaAudio.h"

extern "C" void* __vt__11FsaAudience[];
extern "C" void* __vt__12FsaAudience1[];
extern "C" void* __vt__14FsaAudienceMtx[];
extern "C" void* __vt__15FsaAudienceBase[];
extern "C" void* lbl_80495450[];
extern "C" void __dt__11JAIAudienceFv(void*, short);
extern "C" void writePort__8JASTrackFUlUs(void* a, u32 b, u16 c);
extern "C" const f32 lbl_80543EC4;
extern "C" const f32 lbl_80543EC8;
extern "C" const f32 lbl_80543ECC;

static inline JAISoundID currentAudioID(JAISoundHandle* handle) {
    JAISoundID id=-1;
    if (*handle) id=JAISoundID(handle->getSound()->getID());
    return id;
}
struct Unk80459674MessageBase { u32 pad[2]; };
struct Unk80459674Message : Unk80459674MessageBase {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3(const JAISoundID& id);
};
struct Unk804580DCTrack {
    virtual void v0();
    virtual void v1();
    virtual Unk804580DCTrack* v2(u32 p);
    virtual void v3();
    virtual Unk804580DCTrack* v4(u32 p);
    char pad4[0x4C - 0x4];
    s32 m4C;
};

struct Unk80458408Obj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual Unk80458408Obj* v4();
    virtual void v5();
    virtual Unk80458408Obj* v6();
    virtual JASTrack* v7(s32 idx);
            virtual u32 v8();
        virtual JASTrack* v9(s32 idx);
};

static inline void updateAudioTracks(Unk80458408Obj* sound, s32 id) {
    s32 i;
    Unk80458408Obj* bank;
    if (sound) {
        switch (id) { case 0x100001a: break; default: return; }
        bank=sound->v4();
        if (bank) {
            JASThreadingModel::InterruptsDisable<Unk80458408Obj>::Lock lock(*bank);
            for (i=0;i<16;i++) {
                JASTrack* track=bank->v7(i);
                if (track) {
                    if (i==2 || i==7) track->mute(false);
                    else track->mute(true);
                }
            }
        }
    }
}
static inline void updateAudioTracksForStart(Unk80458408Obj* sound, s32 id) {
    Unk80458408Obj* bank;
    s32 i;
    if (sound) {
        switch (id) { case 0x100001a: break; default: return; }
        bank = sound->v4();
        if (bank) {
            JASThreadingModel::InterruptsDisable<Unk80458408Obj>::Lock lock(*bank);
            for (i = 0; i < 16; i++) {
                JASTrack* track = bank->v7(i);
                if (track) {
                    if (i == 2 || i == 7) track->mute(false);
                    else track->mute(true);
                }
            }
        }
    }
}
static inline void muteTracksForStart(Unk80458408Obj* bank) {
    s32 i;
    JASThreadingModel::InterruptsDisable<Unk80458408Obj>::Lock lock(*bank);
    for (i = 0; i < 16; i++) {
        JASTrack* track = bank->v7(i);
        if (track) {
            if (i == 2 || i == 7) track->mute(false);
            else track->mute(true);
        }
    }
}

struct Unk804580DCBank {
    char padEC[0xEC];
    Unk804580DCTrack** mEC;
    u32 mF0;
};

struct Unk80458F9C {
    char pad0[SOUND_CURRENT_BGM];
    u32 m58;
    u32 m5C;
    u32 m60;
    s32 m64;
    u8 m68;
    char pad69[0x80 - 0x69];
    JAISound* m80;
};

struct Unk8045815COut {
    f32 m0;
    f32 m4;
    f32 m8;
    u32 mC;
};

struct Unk80458F04Sound {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual Unk80458408Obj* v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual Unk8045815COut* v10();
    char pad[0x14];
    u32 mID;
    char pad1C[0x48 - 0x1C];
    JAISoundParamsMove mMove;
};

struct Unk8045A3D8Src {
    virtual void v0();
    virtual JASSoundParams* v1(s32 idx);
    char pad4[0x10 - 0x4];
    u8 m10;
    union {
        u8 m11;
        struct {
            u8 pan : 1;
            u8 dolby : 1;
            u8 flags : 6;
        } bits;
    };
    u8 pad12[0x18 - 0x12];
    char* channels[4];
};

// JGeometry::TUtilf::clamp and JAUAudience_::calcVolume_
static inline f32 clampf(f32 cur, f32 min, f32 max) {
    if (cur < min) {
        return min;
    }
    if (cur > max) {
        return max;
    }
    return cur;
}

static inline f32 calcVolume(const char* p, f32 dist) {
    if (dist > *(f32*)(p + 0x4)) {
        return *(f32*)(p + 0xc);
    }
    if (dist < *(f32*)(p + 0x8)) {
        return 1.0f;
    }
    return clampf(1.0f + *(f32*)(p + 0x44) * (dist - *(f32*)(p + 0x8)), 0.0f, 1.0f);
}

static inline void startAudioSpecial(u8* self, u32 id) {
    if(self[4])return;
    if(self[5]==1 && *(Unk80458F04Sound**)(self+SOUND_OFFSET(0x84)) && id==(*(Unk80458F04Sound**)(self+SOUND_OFFSET(0x84)))->mID)return;
    ((JAISoundStarter*)*(void**)(self+0x30))->startSound(JAISoundID(id),(JAISoundHandle*)(self+SOUND_OFFSET(0x84)),0);
    if(*(Unk80458F04Sound**)(self+SOUND_OFFSET(0x84)))(*(Unk80458F04Sound**)(self+SOUND_OFFSET(0x84)))->mMove.moveVolume(*(f32*)(self+SOUND_OFFSET(0x50)),0);
}
struct AudioContext { u8 pad[0x18]; JAUSoundObject* channels[4]; };

static inline f32 getPlayerAudioPan(const u8* self, s8 channel) {
    if(channel>=self[5])return 0.5f;
    f32 pan=0.5f;
    switch(self[5]){
    case 1:default:pan=0.5f;break;
    case 2:case 3:case 4:
        switch(channel){
        case 0:case 2:pan=lbl_80543EC8;break;
        case 1:case 3:pan=lbl_80543ECC;break;
        }
        break;
    }
    return pan;
}

static inline void stopAudioGroup(JAUSoundObject* obj) {
    obj->stopSound(JAISoundID(19), 0);
    obj->stopSound(JAISoundID(20), 0);
    obj->stopSound(JAISoundID(21), 0);
    obj->stopSound(JAISoundID(22), 0);
    obj->stopSound(JAISoundID(23), 0);
    obj->stopSound(JAISoundID(24), 0);
    obj->stopSound(JAISoundID(25), 0);
    obj->stopSound(JAISoundID(26), 0);
    obj->stopSound(JAISoundID(27), 0);
    obj->stopSound(JAISoundID(28), 0);
}

struct Unk80458880Mgr {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3(JAISoundID* id, Unk80458F04Sound** handle, void* pos);
};

struct Unk80458F04Starter {
    virtual void v0();
    virtual bool startSound(u32* id, Unk80458F04Sound** handle, void* pos);
};

struct Unk80458F04 {
    char pad0[4];
    u8 m4;
    u8 m5;
    char pad6[0x30 - 6];
    Unk80458F04Starter* m30;
    char pad34[SOUND_OFFSET(0x50) - 0x34];
    f32 m50;
    char pad54[0x80 - 0x54];
    Unk80458F04Sound* m80;
    Unk80458F04Sound* m84;
    char pad88[0x8B - 0x88];
    u8 m8B;
};

extern "C" const f32 lbl_80543EB0;
extern "C" const f32 lbl_80543EB4;
extern "C" const f64 lbl_80543EB8;
extern "C" s32 gMusicEffectTempoFrames;
extern "C" f32 gMusicEffectTempo;
extern "C" void fn_80458744(void*, s32);
extern "C" f32 lbl_804B1E60[];
extern "C" f32 lbl_804B1E84[];
extern "C" f32 lbl_804B1EA8[];
extern "C" f32 lbl_804B1ECC[];
extern "C" u32 lbl_8053A258;
extern "C" f32 lbl_8053A260;
extern "C" u32 lbl_8053A264;

struct Unk80457E54Obj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual f32* v10();
};

struct Unk80457E54Vt {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual f32* v8();
};
extern "C" void fn_80457DFC(u8* this_, u8 v) {
    this_[0x6] = v;
}

extern "C" void fn_80457E04(u8* this_, u8 flag) {
    if (this_[SOUND_OFFSET(0x8c)] == 0 && this_[SOUND_OFFSET(0x8b)] == 0) {
        if (flag) {
            fn_80458744(this_, 3);
        } else {
            fn_80458744(this_, 0);
        }
    }
}

extern "C" const f64 lbl_80543EB8;
extern "C" s32 gMusicEffectTempoFrames;
extern "C" f32 gMusicEffectTempo;
extern "C" void fn_80457E54(u8* this_, u8 flag) {
    this_[SOUND_OFFSET(0x8c)] = flag;
    if (flag) {
        fn_80458744(this_, 2);
        void* obj = *(void**)(this_ + SOUND_OFFSET(0x80));
        if (obj != NULL) {
            f32* p = ((Unk80457E54Vt*)obj)->v8();
            if (p != NULL) {
                f32 d;
                u32 n = gMusicEffectTempoFrames;
                f32 v = gMusicEffectTempo;
                if (n == 0) {
                    p[0] = v;
                    p[1] = lbl_80543EB0;
                    *(u32*)(p + 3) = 0;
                    p[2] = lbl_80543EB0;
                } else {
                    d = v - p[0];
                    *(u32*)(p + 3) = n;
                    f32 e = (f32)*(u32*)(p + 3);
                    p[1] = d / e;
                    p[2] = v;
                }
            }
        }
    } else {
        fn_80458744(this_, 0);
        void* obj = *(void**)(this_ + SOUND_OFFSET(0x80));
        if (obj != NULL) {
            f32* p = ((Unk80457E54Vt*)obj)->v8();
            if (p != NULL) {
                p[0] = lbl_80543EB4;
                p[1] = lbl_80543EB0;
                *(u32*)(p + 3) = 0;
                p[2] = lbl_80543EB0;
            }
        }
    }
}

extern "C" void fn_80457F60(u8* this_) {
    this_[SOUND_OFFSET(0x74)] = 1;
}

extern "C" void fn_80457F6C(u8* this_) {
    this_[SOUND_OFFSET(0x74)] = 0;
    this_[SOUND_OFFSET(0x6d)] = 0xb4;
}

extern "C" s32 fn_80457F80(u8* this_, u32* param_2, s8 param_3) {
    if (param_3 == -2) {
        JAISoundID soundID = *param_2;
        if (((JAISoundHandles*)*(void**)(this_ + 0x14))->getHandleSoundID(soundID) != NULL) {
            return 0;
        }
        for (s32 i = 0; i < 4; i++) {
            JAISoundID loopID = *param_2;
            if (((JAISoundHandles*)*(void**)(this_ + 0x18 + i * 4))->getHandleSoundID(loopID) != NULL) {
                return 0;
            }
        }
    } else if (param_3 == -1) {
        JAISoundID soundID = *param_2;
        if (((JAISoundHandles*)*(void**)(this_ + 0x14))->getHandleSoundID(soundID) != NULL) {
            return 0;
        }
    } else {
        for (s32 i = 0; i < 4; i++) {
            JAISoundID loopID = *param_2;
            if (((JAISoundHandles*)*(void**)(this_ + 0x18 + i * 4))->getHandleSoundID(loopID) != NULL) {
                return 0;
            }
        }
    }
    return 1;
}

extern "C" void Sound_LoadMenuWaveArcs(char* this_) {
    ((JAUSection*)*(void**)(this_ + 0x44))->loadWaveArc(2);
    ((JAUSection*)*(void**)(this_ + 0x44))->loadWaveArc(3);
    ((JAUSection*)*(void**)(this_ + 0x44))->loadWaveArc(4);
}

extern "C" u32 Sound_IsWaveArcLoaded(char* this_, u8 idx) {
    Unk804580DCBank* bank = *(Unk804580DCBank**)(this_ + 0x44);
    if (bank != NULL) {
        Unk804580DCTrack* track;
        u32 i = idx;
        if (i >= bank->mF0) {
            track = NULL;
        } else {
            track = bank->mEC[i];
        }
        if (track != NULL && track->v2(0)->m4C == 2) {
            return 1;
        }
    }
    return 0;
}

#pragma opt_dead_code off
// Turns the music effect on or off (slower tempo, half pitch, full reverb, port 0 of every track set to
// the mode). Some pieces (and anything while certain jingles play) are left untouched.
extern "C" void FsaAudio_SetMusicEffect(u8* this_, u8 enable) {
    Unk80458F04* audio = (Unk80458F04*)this_;
    JAITempoMgr* tempo;
    JAISound* seq;
    s32 i;

    audio->m8B = enable;
    if (audio->m80 != NULL || audio->m84 != NULL) {
        JAISoundID id(-1);
        if (audio->m80 != NULL) {
            id = JAISoundID(((JAISound*)audio->m80)->getID());
        }
        if (audio->m84 != NULL) {
            id = JAISoundID(((JAISound*)audio->m84)->getID());
        }
        if (id == 0x1000002 || id == 0x1000023 || id == 0x100002D || id == 0x1000001) {
            return;
        }
        if (audio->m80 != NULL) {
            id = audio->m80->mID;
        }
        switch ((s32)(u32)id) {
        case 0x100000d:
        case 0x1000004:
            return;
        default:
            break;
        }
        if (enable != 0) {
            if (audio->m80 != NULL) {
                tempo = ((JAISound*)audio->m80)->getTempoMgr();
                if (tempo != NULL) {
                    u32 frames = gMusicEffectTempoFrames;
                    f32 target = gMusicEffectTempo;
                    if (frames == 0) {
                        tempo->mTempo = target;
                        tempo->mTransition._0 = lbl_80543EB0;
                        tempo->mTransition.mCount = 0;
                        tempo->mTransition._4 = lbl_80543EB0;
                    } else {
                        tempo->mTransition.set(target, tempo->mTempo, frames);
                    }
                }
            }
        } else {
            if (audio->m80 != NULL) {
                tempo = ((JAISound*)audio->m80)->getTempoMgr();
                if (tempo != NULL) {
                    tempo->mTempo = lbl_80543EB4;
                    tempo->mTransition._0 = lbl_80543EB0;
                    tempo->mTransition.mCount = 0;
                    tempo->mTransition._4 = lbl_80543EB0;
                }
            }
        }
        if (enable != 0) {
            audio->m80->mMove.movePitch(lbl_80543EC4, 0);
        } else {
            audio->m80->mMove.movePitch(lbl_80543EB4, 0);
        }
        if (enable != 0) {
            audio->m80->mMove.moveFxMix(lbl_80543EB4, 0);
        } else {
            audio->m80->mMove.moveFxMix(lbl_80543EB0, 0);
        }
        if (audio->m84 != NULL) {
            seq = (JAISound*)((JAISound*)audio->m84)->asSeq();
        } else {
            seq = (JAISound*)((JAISound*)audio->m80)->asSeq();
        }
        if (seq != NULL) {
            JASThreadingModel::InterruptsDisable<JAISound>::Lock lock(*seq);
            for (i = 0; i < 16; i++) {
                JASTrack* track = seq->getChildTrack(i);
                if (track != NULL) {
                    writePort__8JASTrackFUlUs(track, 0, enable);
                }
            }
            audio->m8B = enable;
        }
    }
}
#pragma opt_dead_code reset
extern "C" void Sound_SetMenuBgmLayer(u8* this_, s32 param_2, u8 param_3) {
    Unk80458408Obj* obj = *(Unk80458408Obj**)(this_ + SOUND_OFFSET(0x80));
    if (obj != NULL) {
        switch (param_2) {
        case 0x100001a:
            {
                Unk80458408Obj* bank = obj->v4();
                if (bank != NULL) {
                    s32 i;
                    volatile BOOL enabled = OSDisableInterrupts();
                    for (i = 0; i < 0x10; i++) {
                        JASTrack* track = bank->v7(i);
                        if (track != NULL) {
                            if (param_3 != 0) {
                                if (i == 2) {
                                    track->mute(TRUE);
                                } else {
                                    track->mute(FALSE);
                                }
                            } else {
                                if (i == 2 || i == 7) {
                                    track->mute(FALSE);
                                } else {
                                    track->mute(TRUE);
                                }
                            }
                        }
                    }
                    OSRestoreInterrupts(enabled);
                }
            }
            break;
        }
    }
}

extern "C" void Sound_SetBgmTempoMode(u8* this_, u8 mode) {
    void* obj = *(void**)(this_ + SOUND_OFFSET(0x80));
    if (obj != NULL) {
        f32* p = ((Unk80457E54Vt*)obj)->v8();
        if (p != NULL) {
            switch (mode) {
            case 1: {
                f32 d;
                u32 n = lbl_8053A264;
                f32 v = lbl_8053A260;
                if (n == 0) {
                    p[0] = v;
                    p[1] = lbl_80543EB0;
                    *(u32*)(p + 3) = 0;
                    p[2] = lbl_80543EB0;
                } else {
                    d = v - p[0];
                    *(u32*)(p + 3) = n;
                    f32 e = (f32)*(u32*)(p + 3);
                    p[1] = d / e;
                    p[2] = v;
                }
                break;
            }
            case 2: {
                f32 d;
                u32 n = gMusicEffectTempoFrames;
                f32 v = gMusicEffectTempo;
                if (n == 0) {
                    p[0] = v;
                    p[1] = lbl_80543EB0;
                    *(u32*)(p + 3) = 0;
                    p[2] = lbl_80543EB0;
                } else {
                    d = v - p[0];
                    *(u32*)(p + 3) = n;
                    f32 e = (f32)*(u32*)(p + 3);
                    p[1] = d / e;
                    p[2] = v;
                }
                break;
            }
            case 0:
            default:
                p[0] = lbl_80543EB4;
                p[1] = lbl_80543EB0;
                *(u32*)(p + 3) = 0;
                p[2] = lbl_80543EB0;
                break;
            }
        }
    }
}

extern "C" void fn_80458658(u8* this_, bool flag) {
    *(bool*)(this_ + SOUND_OFFSET(0x8a)) = flag;
    ((JAISeMgr*)*(void**)(this_ + 0x34))->getCategory(3)->pause(flag);
    ((JAISeMgr*)*(void**)(this_ + 0x34))->getCategory(4)->pause(flag);
    ((JAISeMgr*)*(void**)(this_ + 0x34))->getCategory(5)->pause(flag);
    ((JAISeMgr*)*(void**)(this_ + 0x34))->getCategory(6)->pause(flag);
    f32 volume = lbl_80543EB4;
    if (flag) {
        volume = lbl_80543EB0;
    }
    ((JAISeMgr*)*(void**)(this_ + 0x34))->getCategory(3)->getParams()->moveVolume(volume, 3);
    ((JAISeMgr*)*(void**)(this_ + 0x34))->getCategory(4)->getParams()->moveVolume(volume, 3);
    ((JAISeMgr*)*(void**)(this_ + 0x34))->getCategory(5)->getParams()->moveVolume(volume, 3);
    ((JAISeMgr*)*(void**)(this_ + 0x34))->getCategory(6)->getParams()->moveVolume(volume, 3);
}

extern "C" void fn_8045873C(u8* this_, u8 v) {
    this_[SOUND_OFFSET(0x69)] = v;
}

#pragma dont_inline on
extern "C" void fn_80458744(void* this_, s32 mode) {
    f32 a;
    f32 b;
    f32 c;
    char* self = (char*)this_;

    switch (mode) {
    case 0:
        a = lbl_804B1E60[0];
        b = lbl_804B1E60[1];
        c = lbl_804B1E60[2];
        break;
    case 1:
        a = lbl_804B1E84[0];
        b = lbl_804B1E84[1];
        c = lbl_804B1E84[2];
        break;
    case 2:
        a = lbl_804B1EA8[0];
        b = lbl_804B1EA8[1];
        c = lbl_804B1EA8[2];
        break;
    case 3:
        switch (*(s32*)(self + SOUND_CURRENT_BGM)) {
        case 0x1000000:
        case 0x1000003:
        case 0x1000008:
        case 0x1000009:
        case 0x100000A:
        case 0x100000B:
        case 0x100000E:
        case 0x1000010:
        case 0x1000011:
        case 0x1000012:
        case 0x1000013:
        case 0x1000014:
        case 0x1000015:
        case 0x1000016:
            a = lbl_804B1ECC[0];
            b = lbl_804B1ECC[1];
            c = lbl_804B1ECC[2];
            goto apply;
        case 0x1000001:
        case 0x1000002:
        case 0x1000004:
        case 0x1000005:
        case 0x1000006:
        case 0x1000007:
        case 0x100000C:
        case 0x100000D:
        case 0x100000F:
        case 0x1000017:
        case 0x1000019:
        case 0x100001B:
        case 0x100001D:
        case 0x100001F:
        case 0x1000021:
        case 0x1000023:
        case 0x1000025:
        case 0x1000027:
        case 0x1000029:
        case 0x100002B:
        case 0x100002D:
        case 0x100002F:
            return;
        case 0x1000018:
        case 0x100001A:
        case 0x100001C:
        case 0x100001E:
        case 0x1000020:
        case 0x1000022:
        case 0x1000024:
        case 0x1000026:
        case 0x1000028:
        case 0x100002A:
        case 0x100002C:
        case 0x100002E:
        case 0x1000030:
            break;
        }
    default:
        return;
    }
apply:
    *(f32*)(self + SOUND_OFFSET(0x4c)) = a;
    *(f32*)(self + SOUND_OFFSET(0x50)) = b;
    if (*(char**)(self + SOUND_OFFSET(0x80)) != NULL) {
        ((JAISoundParamsMove*)(*(char**)(self + SOUND_OFFSET(0x80)) + 0x48))->moveVolume(*(f32*)(self + SOUND_OFFSET(0x4c)) * *(f32*)(self + SOUND_OFFSET(0x54)), lbl_8053A258);
    }
    if (*(char**)(self + SOUND_OFFSET(0x84)) != NULL) {
        ((JAISoundParamsMove*)(*(char**)(self + SOUND_OFFSET(0x84)) + 0x48))->moveVolume(*(f32*)(self + SOUND_OFFSET(0x50)), lbl_8053A258);
    }
    ((JAISoundParamsMove*)(*(char**)(self + 0x34) + 0x1c))->moveVolume(c, 0);
}

#pragma dont_inline reset
#pragma opt_strength_reduction off
extern "C" void PlayMenuSound(u8* this_, u32 id, s8 mode) {
    u8* self=this_;
    AudioContext* context=(AudioContext*)this_;
    if(mode>=4)return;
    if(id==0x48 && self[SOUND_OFFSET(0x6a)]==0)self[SOUND_OFFSET(0x6a)]=1;
    if(id==12)((JAISeMgr*)*(void**)(self+0x34))->stop(1);
    switch((s32)id) {
    case 0: case 1: case 2: case 3: case 8: case 11: case 12: case 13: case 14: case 15: case 16: case 17: case 29: case 31: case 32: case 33: case 34: case 35: case 36: case 37: case 40: case 41: case 42: case 43: case 44: case 46: case 47: case 48: case 49: case 50: case 51: case 52: case 53: case 54: case 55: case 57: case 58: case 59: case 60: case 61: case 62: case 63: case 64: case 65: case 66: case 67: case 68: case 69: case 70: case 71: case 72: case 73: case 74: case 75: case 76: case 77: case 79: case 80: case 82: case 83: case 84: case 85: case 86: case 87: case 88: case 89: case 90: case 91: case 92: case 93: case 94: case 95: case 96: case 97: case 98:
        mode=-1;break;
    }
    switch((s32)id) {
    case 10:
        if(self[SOUND_OFFSET(0x6c)])return;
        self[SOUND_OFFSET(0x6c)]=3;
        break;
    case 3:
        if(self[SOUND_OFFSET(0x74)])return;
        if(self[SOUND_OFFSET(0x6d)])return;
        if(((JAISoundHandles*)*(void**)(self+0x14))->getHandleSoundID(JAISoundID(3)))return;
        ((JAUSoundObject*)*(void**)(self+0x14))->stopSound(JAISoundID(0x42),0);
        ((JAUSoundObject*)*(void**)(self+0x14))->stopSound(JAISoundID(0x41),0);
        break;
    case 0x42:
        if(self[SOUND_OFFSET(0x74)])return;
        if(self[SOUND_OFFSET(0x6d)])return;
        if(((JAISoundHandles*)*(void**)(self+0x14))->getHandleSoundID(JAISoundID(3)))return;
        if(((JAISoundHandles*)*(void**)(self+0x14))->getHandleSoundID(JAISoundID(0x41)))return;
        if(((JAISoundHandles*)*(void**)(self+0x14))->getHandleSoundID(JAISoundID(0x42)))return;
        break;
    case 0x41:
        if(((JAISoundHandles*)*(void**)(self+0x14))->getHandleSoundID(JAISoundID(3)))return;
        if(((JAISoundHandles*)*(void**)(self+0x14))->getHandleSoundID(JAISoundID(0x41)))return;
        ((JAUSoundObject*)*(void**)(self+0x14))->stopSound(JAISoundID(0x42),0);
        break;
    case 0x38:case 0x57:
        startAudioSpecial(self,id);
        return;
    }
    if(mode>=0){
        if(id!=14 && id!=31 && id!=54 && id!=84 && id!=85 && id!=79 && id!=80)
            context->channels[mode]->stopSound(JAISoundID(id),0);
        stopAudioGroup(context->channels[mode]);
        JAISoundHandle* h=context->channels[mode]->startSound(JAISoundID(id));
        if(h && *h){
            JAISoundParamsMove* move=(JAISoundParamsMove*)((u8*)h->getSound()+0x48);
            move->movePan(mode<0 ? 0.5f : getPlayerAudioPan(self,mode),0);
        }
    }else{
        if(id!=14 && id!=31 && id!=54 && id!=84 && id!=85 && id!=79 && id!=80)
            (*(JAUSoundObject**)(self+0x14))->stopSound(JAISoundID(id),0);
        stopAudioGroup(*(JAUSoundObject**)(self+0x14));
        (*(JAUSoundObject**)(self+0x14))->startSound(JAISoundID(id));
    }
}
#pragma opt_strength_reduction reset

extern "C" void fn_80458F04(Unk80458F04* self, u32 id)
{
    if (self->m4 != 0) {
        return;
    }
    if (self->m5 == 1 && self->m84 != 0 && id == self->m84->mID) {
        return;
    }
    u32 soundID = id;
    self->m30->startSound(&soundID, &self->m84, 0);
    if (self->m84 != 0) {
        self->m84->mMove.moveVolume(self->m50, 0);
    }
}

extern "C" void Sound_StopBgm(Unk80458F9C* self, u32 fadeout)
{
    if (self->m80 != 0) {
        self->m80->stop(fadeout);
    }
    self->m68 = 0;
    self->m64 = -1;
    self->m58 = 0;
    self->m5C = 0;
    self->m60 = 0;
}

extern "C" void FsaAudio_SetMusicEffect(u8* this_, u8 mode);
extern "C" u32 gMusicChangeFadeFrames;
extern "C" void writePort__8JASTrackFUlUs(void* a, u32 b, u16 c);
// Starts background music musicId (or fades out the current track and queues musicId as mNextMusic
// unless forceRestart is set). If setTrackPort is nonzero, writes 1 to track port 0 on start.
extern "C" void Sound_StartBgm(u8* this_, s32 musicId, u8 forceRestart, u8 setTrackPort) {
    FsaAudio* audio = (FsaAudio*)this_;
    if (audio->mDisabled != 0) {
        return;
    }
    if ((u32)musicId == 0xffffffff) {
        return;
    }
    switch (musicId) {
    case 0x1000028:
        audio->mObjectSoundsBlocked = 1;
    case 0x1000019:
        forceRestart = 1;
        break;
    case 0x100000c:
    case 0x100001c:
        audio->mSound400D9Step = 0;
        break;
    }
    if (audio->mMusicActive == 1 && forceRestart == 0 && audio->mMusic.sound_ != NULL) {
        if ((u32)musicId == audio->mCurrentMusic && audio->mMusicChangeTimer == FSA_MUSIC_CHANGE_NONE) {
            return;
        }
        if ((u32)musicId == audio->mNextMusic) {
            return;
        }
        if (audio->mMusic.sound_ != NULL) {
            audio->mMusic.sound_->stop(gMusicChangeFadeFrames);
            audio->mMusicChangeTimer = 0;
        }
        audio->mNextMusic = musicId;
        audio->mRequestedMusic = musicId;
        audio->mMusicPortValue = setTrackPort;
    } else {
        audio->mSoundMgr->startSound(JAISoundID(musicId), &audio->mMusic, 0);
        FsaAudio_SetMusicEffect(this_, audio->mMusicEffect);
        switch ((s32)audio->mNextMusic) {
        case 0x100001a:
            updateAudioTracksForStart((Unk80458408Obj*)audio->mMusic.sound_, audio->mNextMusic);
            break;
        case 0x100000d:
        case 0x100001c:
        case 0x1000021:
        case 0x1000024:
            audio->mMusicVolume = 1.0f;
            break;
        }
        if (audio->mMusic.sound_ != NULL) {
            audio->mMusic.sound_->getAuxiliary().moveVolume(audio->mMusicVolume * audio->mMusicDuck, 0);
            if (setTrackPort != 0) {
                audio->mMusic.sound_->getTrack()->writePort(0, 1);
            }
        }
        audio->mCurrentMusic = musicId;
        audio->mRequestedMusic = musicId;
        audio->mNextMusic = 0;
        audio->mMusicChangeTimer = FSA_MUSIC_CHANGE_NONE;
    }
    audio->mMusicActive = 1;
}

extern "C" void Sound_Resume(u8* this_) {
    this_[SOUND_OFFSET(0x8e)] = 0;
    if (this_[SOUND_OFFSET(0x8c)]) {
        fn_80458744(this_, 2);
    } else {
        fn_80458744(this_, 0);
    }
    ((JAISeCategoryMgr*)(*(u8**)(this_ + 0x34) + 0x80))->pause(false);
    ((JAISeCategoryMgr*)(*(u8**)(this_ + 0x34) + 0xec))->pause(false);
    if (this_[SOUND_OFFSET(0x8a)] == 1) {
        ((JAISoundParamsMove*)(*(u8**)(this_ + 0x34) + 0x88))->moveVolume(lbl_80543EB4, 3);
        ((JAISoundParamsMove*)(*(u8**)(this_ + 0x34) + 0xf4))->moveVolume(lbl_80543EB4, 3);
    } else {
        ((JAISeCategoryMgr*)(*(u8**)(this_ + 0x34) + 0x158))->pause(false);
        ((JAISeCategoryMgr*)(*(u8**)(this_ + 0x34) + 0x1c4))->pause(false);
        ((JAISeCategoryMgr*)(*(u8**)(this_ + 0x34) + 0x230))->pause(false);
        ((JAISeCategoryMgr*)(*(u8**)(this_ + 0x34) + 0x29c))->pause(false);
        ((JAISoundParamsMove*)(*(u8**)(this_ + 0x34) + 0x88))->moveVolume(lbl_80543EB4, 3);
        ((JAISoundParamsMove*)(*(u8**)(this_ + 0x34) + 0xf4))->moveVolume(lbl_80543EB4, 3);
        ((JAISoundParamsMove*)(*(u8**)(this_ + 0x34) + 0x160))->moveVolume(lbl_80543EB4, 3);
        ((JAISoundParamsMove*)(*(u8**)(this_ + 0x34) + 0x1cc))->moveVolume(lbl_80543EB4, 3);
        ((JAISoundParamsMove*)(*(u8**)(this_ + 0x34) + 0x238))->moveVolume(lbl_80543EB4, 3);
        ((JAISoundParamsMove*)(*(u8**)(this_ + 0x34) + 0x2a4))->moveVolume(lbl_80543EB4, 3);
    }
}

extern "C" void fn_804593D4(char* this_) {
    this_[SOUND_OFFSET(0x8e)] = 1;
    fn_80458744(this_, 1);
    ((JAISeCategoryMgr*)(*(char**)(this_ + 0x34) + 0x80))->pause(true);
    ((JAISeCategoryMgr*)(*(char**)(this_ + 0x34) + 0xec))->pause(true);
    ((JAISeCategoryMgr*)(*(char**)(this_ + 0x34) + 0x158))->pause(true);
    ((JAISeCategoryMgr*)(*(char**)(this_ + 0x34) + 0x1c4))->pause(true);
    ((JAISeCategoryMgr*)(*(char**)(this_ + 0x34) + 0x230))->pause(true);
    ((JAISeCategoryMgr*)(*(char**)(this_ + 0x34) + 0x29c))->pause(true);
    ((JAISoundParamsMove*)(*(char**)(this_ + 0x34) + 0x88))->moveVolume(lbl_80543EB0, 3);
    ((JAISoundParamsMove*)(*(char**)(this_ + 0x34) + 0xf4))->moveVolume(lbl_80543EB0, 3);
    ((JAISoundParamsMove*)(*(char**)(this_ + 0x34) + 0x160))->moveVolume(lbl_80543EB0, 3);
    ((JAISoundParamsMove*)(*(char**)(this_ + 0x34) + 0x1cc))->moveVolume(lbl_80543EB0, 3);
    ((JAISoundParamsMove*)(*(char**)(this_ + 0x34) + 0x238))->moveVolume(lbl_80543EB0, 3);
    ((JAISoundParamsMove*)(*(char**)(this_ + 0x34) + 0x2a4))->moveVolume(lbl_80543EB0, 3);
}

extern "C" const f32 lbl_80543EB0;
extern "C" const f32 lbl_80543EB4;
extern "C" void* gSoundMgr;
extern "C" char* gGameContext;
extern "C" void fn_804594E4(void* self, u32 mode)
{
    JASDriver::setOutputMode(mode);
}

extern "C" void fn_80459508(char* this_) {
    ((JAUSoundMgr*)*(void**)(this_ + 0x30))->stop();
    *(f32*)(this_ + SOUND_OFFSET(0x4c)) = lbl_80543EB4;
    *(f32*)(this_ + SOUND_OFFSET(0x50)) = lbl_80543EB4;
    *(f32*)(this_ + SOUND_OFFSET(0x54)) = lbl_80543EB4;
    *(u32*)(this_ + SOUND_CURRENT_BGM) = 0;
    *(u32*)(this_ + SOUND_OFFSET(0x5c)) = 0;
    *(u32*)(this_ + SOUND_MODE) = 0;
    *(s32*)(this_ + SOUND_OFFSET(0x64)) = -1;
    *(u8*)(this_ + SOUND_OFFSET(0x68)) = 0;
    *(u8*)(this_ + SOUND_OFFSET(0x89)) = 0;
    *(u8*)(this_ + SOUND_OFFSET(0x69)) = 0;
    *(u8*)(this_ + SOUND_OFFSET(0x7c)) = 0;
    *(u8*)(this_ + SOUND_OFFSET(0x6a)) = 0;
    *(u8*)(this_ + SOUND_OFFSET(0x88)) = 0;
    *(u8*)(this_ + SOUND_OFFSET(0x8a)) = 0;
    *(u8*)(this_ + SOUND_OFFSET(0x8b)) = 0;
    *(u8*)(this_ + SOUND_OFFSET(0x8c)) = 0;
    *(u8*)(this_ + SOUND_OFFSET(0x8d)) = 0;
    *(u8*)(this_ + SOUND_OFFSET(0x8e)) = 0;
    *(u8*)(this_ + SOUND_OFFSET(0x75)) = 0;
    *(u32*)(this_ + SOUND_OFFSET(0x78)) = 0;
    ((JASAudioReseter*)*(void**)(this_ + 0x2c))->resume();
}

extern "C" s32 fn_8045959C(u8* this_) {
    if (this_[SOUND_OFFSET(0x7c)] == 0) {
        return 0;
    }
    return (((JASAudioReseter*)*(u32*)(this_ + 0x2c))->checkDone() != 0) + 1;
}

extern "C" void fn_804595E4(u8* this_, bool b) {
    ((JASAudioReseter*)*(u32*)(this_ + 0x2c))->start(5, b);
    this_[SOUND_OFFSET(0x7c)] = 1;
}

extern "C" void fn_80459624(char* self, f32* pos, Mtx mtx, int idx)
{
    *(f32*)(self + 0x8) = pos[0];
    *(f32*)(self + 0xc) = pos[2];
    *(f32*)(self + 0x10) = pos[1];
    PSMTXCopy(mtx, (f32(*)[4])(*(char**)(self + 0x3c) + idx * 0x30 + 0x54));
}

extern "C" u8 fn_8045A0D8();
extern "C" const f32 lbl_80543EC0;
extern "C" u32 lbl_8053A250;
extern "C" u32 lbl_8053A254;
// Updates the audio manager once per frame: ducks the music, starts music that waited for the
// previous piece to fade out, runs the sound manager and counts the cooldowns down.
extern "C" void fn_80459674(u8* this_) {
    FsaAudio* audio = (FsaAudio*)this_;
    JAISoundID heldSound;
    JAISoundID musicID;
    JAUSoundMgr* soundMgr;
    Unk80458408Obj* sequence;
    if (audio->mSound30001Cooldown) --audio->mSound30001Cooldown;
    if (audio->mResetting) {
        if (audio->mResetting && audio->mReseter->checkDone())
            audio->mSoundMgr->stop();
    }
    if (audio->mJingle.sound_) {
        audio->mMusicDuck = lbl_80543EB0;
        if (audio->mMusic.sound_)
            audio->mMusic.sound_->getAuxiliary().moveVolume(audio->mMusicVolume * audio->mMusicDuck, lbl_8053A250);
    } else {
        if (audio->mMusicMuted == 1) audio->mMusicDuck = lbl_80543EB0;
        else if (audio->mMusicEffect == 1) {
            JAISoundID id = -1;
            if (audio->mMusic.sound_) {
                musicID.mId.mFullId = audio->mMusic.sound_->getID();
                id = musicID;
            }
            // These pieces keep their full volume
            switch ((s32)(u32)id) {
            case 0x1000001: case 0x1000002: case 0x1000004:
            case 0x100000d: case 0x1000023: case 0x100002d:
                audio->mMusicDuck = lbl_80543EB4; break;
            default: audio->mMusicDuck = lbl_80543EC0; break;
            }
        } else audio->mMusicDuck = lbl_80543EB4;
        if (audio->mMusic.sound_)
            audio->mMusic.sound_->getAuxiliary().moveVolume(audio->mMusicVolume * audio->mMusicDuck, lbl_8053A254);
    }
    if (audio->mMusicActive && audio->mMusicChangeTimer >= 0) {
        if ((u32)audio->mMusicChangeTimer >= gMusicChangeFadeFrames) {
            if (audio->mDisabled == 0) {
                JAISoundID id = audio->mNextMusic;
                audio->mSoundMgr->startSound(id, &audio->mMusic, 0);
                FsaAudio_SetMusicEffect(this_, audio->mMusicEffect);
                switch ((s32)audio->mNextMusic) {
                case 0x100001a:
                    if (audio->mMusic.sound_) {
                        switch ((s32)audio->mNextMusic) { case 0x100001a: break; default: goto soundStarted; }
                        sequence = (Unk80458408Obj*)audio->mMusic.sound_->asSeq();
                        if (sequence) muteTracksForStart(sequence);
                    }
                    break;
                case 0x100000d: case 0x1000021: case 0x1000024:
                    audio->mMusicVolume = lbl_80543EB4; break;
                }
soundStarted:
                if (audio->mMusic.sound_) {
                    audio->mMusic.sound_->getAuxiliary().moveVolume(audio->mMusicVolume * audio->mMusicDuck, 0);
                    if (audio->mMusicPortValue) audio->mMusic.sound_->getTrack()->writePort(0, 1);
                }
            }
            audio->mCurrentMusic = audio->mNextMusic;
            audio->mNextMusic = 0;
            audio->mMusicChangeTimer = FSA_MUSIC_CHANGE_NONE;
        } else ++audio->mMusicChangeTimer;
    }
    soundMgr = audio->mSoundMgr;
    soundMgr->calc();
    soundMgr->mixOut();
    ++audio->mFrameCount;
    if (audio->mSound0ACooldown) --audio->mSound0ACooldown;
    if (audio->mDeferredSoundPending) {
        PlayMenuSound(this_, FSA_SOUND_DEFERRED, FSA_SOUND_CHANNEL_SHARED);
        audio->mDeferredSoundPending = 0;
    }
    if (audio->mSound03Cooldown && !audio->mPaused && !fn_8045A0D8()) --audio->mSound03Cooldown;
    if (audio->mObjectSoundsBlocked && !audio->mMusic.sound_) audio->mObjectSoundsBlocked = 0;
    if (!audio->mMusic.sound_) {
        audio->mCurrentMusic = 0;
        audio->mNextMusic = 0;
        audio->mRequestedMusic = 0;
    }
    if (audio->mSoundHeld) {
        ++audio->mSoundHeldFrames;
        if (audio->mSoundHeldFrames > FSA_HELD_SOUND_FRAMES) {
            heldSound.mId.mFullId = FSA_SOUND_HELD;
            ((Unk80459674Message*)audio->mHeldSound)->v3(heldSound);
        }
    } else audio->mSoundHeldFrames = 0;
    audio->mSoundHeld = 0;
}

#include "JSystem/JAudio/JAUInitializer.h"
#include "JSystem/JAudio/JAUAudioArchive.h"
struct FsaAudienceSetting {
    FsaAudienceSetting(); // __ct__18FsaAudienceSettingFv
    virtual ~FsaAudienceSetting();
    u8 pad[0x4c];
};
struct FsaAudienceBase : FsaAudienceSetting {
    FsaAudienceBase() {}
    virtual ~FsaAudienceBase(); // __dt__15FsaAudienceBaseFv
};
struct FsaAudienceState {
    void init() { PSMTXIdentity(mMtx); }
    Mtx mMtx;
};
struct FsaAudienceMtx : FsaAudienceBase {
    FsaAudienceMtx() : mNumPlayers(1) {
        for (int i = 0; i < 1; i++) {
            mState[i].init();
        }
    }
    virtual ~FsaAudienceMtx();
    int mNumPlayers;
    FsaAudienceState mState[1];
};
struct FsaAudience1 : FsaAudienceMtx {
    FsaAudience1() {}
    virtual ~FsaAudience1();
};
struct FsaAudience : FsaAudience1 {
    FsaAudience() {}
    virtual ~FsaAudience();
};
class WaveController {
public:
    WaveController(s32 a, s32 b, s32 c);
    u8 pad[0x5c];
};
#include "JSystem/JKernel/JKRArchive.h"
#include "Game/FsaAudience.h"
extern "C" u32 lbl_8053A220;
extern "C" u32 lbl_8053A224;
extern "C" int lbl_8053A228;
extern "C" f32 lbl_8053A22C;
extern "C" f32 lbl_8053A230;
extern "C" u8 lbl_8053A234;
extern "C" f32 lbl_8053A238;
extern "C" f32 lbl_8053A23C;
extern "C" f32 lbl_8053A240;
extern "C" char* lbl_8053A244;
extern "C" char* lbl_8053A248;
extern "C" char* lbl_8053A24C;
extern "C" f32 lbl_8053AF78;
extern "C" u8 lbl_80491600[];
extern "C" void* lbl_80495470[];
extern "C" char lbl_804B2098[];
extern "C" void* __vt__16JAIStreamDataMgr[];
extern "C" void fn_8003C8D8(void*);
extern "C" void fn_8045A0E4(int count);
extern "C" void __ct__12JAISoundInfoFb(void*, bool);
extern "C" void __ct__14WaveControllerFlll(void*, s32, void*, s32);
#pragma opt_lifetimes on
extern "C" void fn_80459AE4(u8* audio, s32 audioHeap, u32 audioMemSize, void* audioArchiveData, JKRArchive* sequenceArchive)
{
    // Initialize the audio engine, sound managers, effect lines, and sequence archives.
    JAUSoundInfo* soundInfo;
    JASDsp::FxlineConfig_* lineConfig;
    u8 line;
    JAU_JASInitializer jasInitializer;
    jasInitializer.mChannelPoolCount = lbl_8053A228;
    jasInitializer.mAudioMemSize = audioMemSize;
    jasInitializer.mDSPLevel = lbl_8053A240;
    jasInitializer.initJASystem((JKRSolidHeap*)audioHeap);
    JAU_JAIInitializer jaiInitializer;
    jaiInitializer.mSeCount = lbl_8053A220;
    jaiInitializer.mSeqCount = lbl_8053A224;
    jaiInitializer.initJAInterface();
    *(JASAudioReseter**)(audio + 0x2c) = new ((JKRHeap*)audioHeap, 0) JASAudioReseter();
    *(JAUSoundMgr**)(audio + 0x30) = new ((JKRHeap*)audioHeap, 0) JAUSoundMgr();
    *(u8**)(audio + 0x34) = *(u8**)(audio + 0x30) + 4;
    *(u8**)(audio + 0x38) = *(u8**)(audio + 0x30) + 0x728;
    *(FsaAudience**)(audio + 0x3c) = new ((JKRHeap*)audioHeap, 0) FsaAudience();
    *(f32*)(*(u8**)(audio + 0x3c) + 0x4) = lbl_8053A22C;
    *(f32*)(*(u8**)(audio + 0x3c) + 0x8) = lbl_8053A230;
    *(f32*)(*(u8**)(audio + 0x3c) + 0xc) = lbl_8053AF78;
    *(f32*)(*(u8**)(audio + 0x3c) + 0x10) = lbl_8053A238;
    *(f32*)(*(u8**)(audio + 0x3c) + 0x14) = lbl_8053A23C;
    *(f32*)(*(u8**)(audio + 0x3c) + 0x1c) = lbl_8053A234;
    fn_8045A0E4(jaiInitializer.mSeCount);
    fn_8003C8D8(*(void**)(audio + 0x3c));
    (*(JAISeMgr**)(audio + 0x34))->setAudience(*(JAIAudience**)(audio + 0x3c));
    JAISeCategoryArrangement categories;
    categories.mItems[0].mMaxActiveSe = 4;
    categories.mItems[0].mMaxInactiveSe = 4;
    categories.mItems[1].mMaxActiveSe = 4;
    categories.mItems[1].mMaxInactiveSe = 4;
    categories.mItems[2].mMaxActiveSe = 12;
    categories.mItems[2].mMaxInactiveSe = 12;
    categories.mItems[3].mMaxActiveSe = 12;
    categories.mItems[3].mMaxInactiveSe = 12;
    categories.mItems[4].mMaxActiveSe = 12;
    categories.mItems[4].mMaxInactiveSe = 12;
    categories.mItems[5].mMaxActiveSe = 8;
    categories.mItems[5].mMaxInactiveSe = 8;
    categories.mItems[6].mMaxActiveSe = 8;
    categories.mItems[6].mMaxInactiveSe = 8;
    (*(JAISeMgr**)(audio + 0x34))->setCategoryArrangement(categories);
    ((JAISoundParamsMove*)(*(u8**)(audio + 0x34) + 0x1c))->moveVolume(lbl_80543EB4, 0);
    ((JAISoundParamsMove*)(*(u8**)(audio + 0x34) + 0x88))->moveVolume(lbl_80543EB4, 0);
    ((JAISoundParamsMove*)(*(u8**)(audio + 0x34) + 0xf4))->moveVolume(lbl_80543EB4, 0);
    ((JAISoundParamsMove*)(*(u8**)(audio + 0x34) + 0x160))->moveVolume(lbl_80543EB4, 0);
    ((JAISoundParamsMove*)(*(u8**)(audio + 0x34) + 0x1cc))->moveVolume(lbl_80543EB4, 0);
    ((JAISoundParamsMove*)(*(u8**)(audio + 0x34) + 0x238))->moveVolume(lbl_80543EB4, 0);
    ((JAISoundParamsMove*)(*(u8**)(audio + 0x34) + 0x2a4))->moveVolume(lbl_80543EB4, 0);
    struct FxSet { JASDsp::FxlineConfig_ lines[4]; };
    FxSet effectLines = *(FxSet*)lbl_80491600;
    for (line = 0; line < 4; line++) {
        s16* delayBuffer;
        lineConfig = &effectLines.lines[line];
        delayBuffer = new ((JKRHeap*)audioHeap, 0x20) s16[(lineConfig->mBufCount * 0xa0) / sizeof(s16)];
        JASDsp::setFXLine(line, delayBuffer, lineConfig);
    }
    *(WaveController**)(audio + 0x14) = new WaveController(0, audioHeap, 4);
    for (int player = 0; player < 4; player++) {
        *(WaveController**)(audio + player * 4 + 0x18) = new WaveController(0, audioHeap, 4);
    }
    *(WaveController**)(audio + 0x28) = new WaveController(0, audioHeap, 1);
    u8* soundData = (u8*)operator new(0x10, (JKRHeap*)audioHeap, 0);
    if (soundData) {
        __ct__12JAISoundInfoFb(soundData, true);
        soundInfo = (JAUSoundInfo*)(soundData + 4);
        JASGlobalInstance<JAUSoundInfo>::sInstance = soundInfo;
        *(void**)soundInfo = lbl_80495470;
        *(void**)(soundData + 8) = __vt__16JAIStreamDataMgr;
        *(void**)soundData = lbl_804B2098;
        *(void**)(soundData + 4) = lbl_804B2098 + 0x24;
        *(void**)(soundData + 8) = lbl_804B2098 + 0x34;
        *(u32*)(soundData + 0xc) = 0;
    }
    *(u8**)(audio + 0x40) = soundData;
    if (sequenceArchive == 0) {
        sequenceArchive = JKRArchive::mount(lbl_8053A24C, JKRArchive::MOUNT_DVD, (JKRHeap*)audioHeap, JKRArchive::MOUNT_DIRECTION_HEAD);
    }
    JASWaveArcLoader::setCurrentDir(lbl_8053A248);
    *(JAUSectionHeap**)(audio + 0x44) = JAUNewSectionHeap(true);
    (*(JAUSectionHeap**)(audio + 0x44))->setSeqDataArchive(sequenceArchive);
    (*(JAUSectionHeap**)(audio + 0x44))->newDynamicSeqBlock(0x16000);
    (*(JAUSectionHeap**)(audio + 0x44))->newDynamicSeqBlock(0x16000);
    (*(JAUSectionHeap**)(audio + 0x44))->newDynamicSeqBlock(0xb000);
    JAUAudioArcLoader loader(*(JAUSectionHeap**)(audio + 0x44));
    if (audioArchiveData) {
        loader.load(audioArchiveData);
    } else {
        loader.load(lbl_8053A244);
    }
    (*(JAISeMgr**)(audio + 0x34))->setSeqDataMgr((*(JAUSectionHeap**)(audio + 0x44))->sectionHeapData_.seSeqDataMgr_);
    (*(JAISeqMgr**)(audio + 0x38))->setSeqDataMgr((JAISeqDataMgr*)*(JAUSectionHeap**)(audio + 0x44));
    *(JAUSoundTable**)(*(u8**)(audio + 0x40) + 0xc) = (*(JAUSectionHeap**)(audio + 0x44))->getSoundTable();
    *(f32*)(audio + SOUND_OFFSET(0x4c)) = lbl_80543EB4;
    *(f32*)(audio + SOUND_OFFSET(0x50)) = lbl_80543EB4;
    *(f32*)(audio + SOUND_OFFSET(0x54)) = lbl_80543EB4;
    *(u32*)(audio + SOUND_CURRENT_BGM) = 0;
    *(u32*)(audio + SOUND_OFFSET(0x5c)) = 0;
    *(u32*)(audio + SOUND_MODE) = 0;
    *(s32*)(audio + SOUND_OFFSET(0x64)) = -1;
    audio[SOUND_OFFSET(0x68)] = 0;
    audio[SOUND_OFFSET(0x89)] = 0;
    audio[SOUND_OFFSET(0x69)] = 0;
    audio[SOUND_OFFSET(0x7c)] = 0;
    audio[SOUND_OFFSET(0x6a)] = 0;
    audio[SOUND_OFFSET(0x88)] = 0;
    audio[SOUND_OFFSET(0x8a)] = 0;
    audio[SOUND_OFFSET(0x8b)] = 0;
    audio[SOUND_OFFSET(0x8c)] = 0;
    audio[SOUND_OFFSET(0x8d)] = 0;
    audio[SOUND_OFFSET(0x8e)] = 0;
    audio[SOUND_OFFSET(0x75)] = 0;
    *(u32*)(audio + SOUND_OFFSET(0x78)) = 0;
    fn_80458744(audio, 0);
}
#pragma opt_lifetimes reset
extern "C" void fn_8045A080(char* self)
{
    *(u32*)(self + SOUND_OFFSET(0x80)) = 0;
    *(u32*)(self + SOUND_OFFSET(0x84)) = 0;
    gSoundMgr = self;
    *(u32*)(self + 0x30) = 0;
    *(u32*)(self + 0x34) = 0;
    *(u32*)(self + 0x38) = 0;
    *(u32*)(self + 0x0) = 0;
    *(u8*)(self + SOUND_OFFSET(0x6b)) = 0;
    *(u32*)(self + SOUND_OFFSET(0x70)) = 0;
    *(u8*)(self + SOUND_OFFSET(0x6c)) = 0;
    *(u8*)(self + SOUND_OFFSET(0x6d)) = 0;
    *(u8*)(self + SOUND_OFFSET(0x74)) = 0;
    *(u8*)(self + 0x4) = 0;
    *(u8*)(self + 0x5) = 1;
    *(u8*)(self + 0x6) = 0;
    *(f32*)(self + 0x8) = lbl_80543EB0;
    *(f32*)(self + 0xc) = lbl_80543EB0;
    *(f32*)(self + 0x10) = lbl_80543EB0;
}

#pragma dont_inline on
extern "C" u8 fn_8045A0D8()
{
    return *(u8*)(gGameContext + 0x96);
}
#pragma dont_inline reset

extern "C" void fn_8045A0E4(int count)
{
    JASPoolAllocObject<JASPoolObj3_FSA>::memPool_.JASGenericMemPool::newMemPool(0x40, count);
}



extern "C" void** fn_8045A338(void** p, short del) {
    if (p != 0) {
        *p = __vt__11FsaAudience;
        if (p != 0) {
            *p = __vt__12FsaAudience1;
            if (p != 0) {
                *p = __vt__14FsaAudienceMtx;
                if (p != 0) {
                    *p = __vt__15FsaAudienceBase;
                    if (p != 0) {
                        *p = lbl_80495450;
                        __dt__11JAIAudienceFv(p, 0);
                    }
                }
            }
        }
        if (del > 0) {
            operator delete(p);
        }
    }
    return p;
}

extern "C" const f32 lbl_80543ED0;
extern "C" int __float_epsilon[];
// Computes 3D spatialization parameters (distance attenuation, Dolby surround Z, stereo pan,
// and distance-based FX mix) for one listener channel of an audible sound and combines them
// with the base sound parameters into the audible's outer params.
extern "C" void FsaAudience_MixChannelOut(char* audiencePtr, JASSoundParams* baseParams, Unk8045A3D8Src* audible, s32 channelIndex) {
    enum {
        AUDIBLE_FX_MIX_BIT = 1,
        AUDIBLE_VOLUME_BIT = 2,
        AUDIBLE_PAN_LOCKED = 1,
        AUDIBLE_PAN_ACTIVE = 2,
        MAX_STEREO_PLAYERS = 2
    };
    struct AudibleChannel {
        /* 0x00 */ f32 mParams[5];
        /* 0x14 */ f32 mRelX;
        /* 0x18 */ f32 mRelY;
        /* 0x1C */ f32 mRelZ;
        /* 0x20 */ f32 mDistance;
    };
    struct AudienceSettings {
        /* 0x00 */ void* vtable;
        /* 0x04 */ f32 mMaxDistance;
        /* 0x08 */ f32 mMinDistance;
        /* 0x0C */ f32 mMinVolume;
        /* 0x10 */ f32 mDolbyNearZ;
        /* 0x14 */ f32 mDolbyFarZ;
        /* 0x18 */ f32 mMaxDolby;
        /* 0x1C */ f32 mCenterDolby;
        /* 0x20 */ f32 mMinDolby;
        /* 0x24 */ f32 mMinFxMix;
        /* 0x28 */ f32 mMaxFxMix;
        /* 0x2C */ f32 mPanScale;
        /* 0x30 */ f32 mSpeedOfSound;
        /* 0x34 */ f32 mMaxDopplerRatio;
        /* 0x38 */ u32 mMaxPriority;
        /* 0x3C */ f32 mDolbyNearSlope;
        /* 0x40 */ f32 mDolbyFarSlope;
        /* 0x44 */ f32 mVolumeSlope;
        /* 0x48 */ f32 mPrioritySlope;
        /* 0x4C */ f32 mFxMixSlope;
        /* 0x50 */ s32 mNumPlayers;
    };

    AudienceSettings* audience = (AudienceSettings*)audiencePtr;
    AudibleChannel* channel = (AudibleChannel*)audible->channels[channelIndex];
    if (channel == NULL) {
        return;
    }

    JASSoundParams spatialParams;
    if ((audible->m10 >> AUDIBLE_VOLUME_BIT) & 1) {
        spatialParams.mVolume = calcVolume(audiencePtr, channel->mDistance);
    } else {
        spatialParams.mVolume = 1.0f;
    }

    if (audible->bits.dolby) {
        f32 dolby;
        if (channel->mRelZ > audience->mDolbyFarZ) {
            dolby = audience->mMaxDolby;
        } else if (channel->mRelZ < audience->mDolbyNearZ) {
            dolby = audience->mMinDolby;
        } else if (channel->mRelZ < 0.0f) {
            dolby = audience->mDolbyNearSlope * channel->mRelZ + audience->mCenterDolby;
        } else {
            dolby = audience->mDolbyFarSlope * channel->mRelZ + audience->mCenterDolby;
        }
        spatialParams.mDolby = dolby;
    } else {
        spatialParams.mDolby = audience->mCenterDolby;
    }

    if (audible->bits.pan) {
        int panLocked = audible->bits.flags & AUDIBLE_PAN_LOCKED;
        if (!panLocked || (panLocked && (audible->bits.flags & AUDIBLE_PAN_ACTIVE))) {
            if (audience->mNumPlayers > MAX_STEREO_PLAYERS) {
                spatialParams.mPan = (channelIndex & 1) ? 1.0f : 0.0f;
            } else {
                f32 pan = channel->mDistance <= 32.0f * *(f32*)__float_epsilon ? 0.0f : channel->mRelX / channel->mDistance;
                spatialParams.mPan = pan * audience->mPanScale + 0.5f;
            }
            audible->bits.flags |= AUDIBLE_PAN_ACTIVE;
        } else {
            spatialParams.mPan = 0.5f;
        }
    }

    spatialParams.mPitch = 1.0f;

    f32 fxMix;
    if ((audible->m10 >> AUDIBLE_FX_MIX_BIT) & 1) {
        if (channel->mDistance > audience->mMaxDistance) {
            fxMix = audience->mMaxFxMix;
        } else if (channel->mDistance < audience->mMinDistance) {
            fxMix = audience->mMinFxMix;
        } else {
            fxMix = audience->mFxMixSlope * (channel->mDistance - audience->mMinDistance) + audience->mMinFxMix;
        }
    } else {
        fxMix = 0.0f;
    }
    spatialParams.mFxMix = fxMix;
    audible->v1(channelIndex)->combine(*baseParams, spatialParams);
}

