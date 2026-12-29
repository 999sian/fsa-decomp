#include "types.h"
#include "JSystem/JAudio/JASFakeMatchFSA.h"


#include "JSystem/JAudio/Interface/JAISound.h"

struct SoundInfo_8045A640;
extern "C" void* fn_8045A640(void*, s16);
extern "C" u16 fn_8045ABC8(const SoundInfo_8045A640*, JAISoundID);
extern "C" u16 fn_8045AD64(const SoundInfo_8045A640*, JAISoundID);
extern "C" void __ct__14WaveControllerFlll(void*, long, long, long);
extern "C" unsigned char lbl_804B20F8[];

#pragma exceptions off
extern "C" u16 fn_8045B010(void* const* base, JAISoundID id) {
    // Adjust from the secondary vtable to SoundInfo.
    const SoundInfo_8045A640* info = reinterpret_cast<const SoundInfo_8045A640*>(base - 1);
    return fn_8045AD64(info, id);
}
#pragma optimization_level 4
extern "C" u16 fn_8045B018(void* const* base, JAISoundID id) {
    const SoundInfo_8045A640* info = reinterpret_cast<const SoundInfo_8045A640*>(base - 1);
    return fn_8045ABC8(info, id);
}
#pragma optimization_level reset
extern "C" void* fn_8045B020(u8* streamMgr, s16 deleteFlag) {
    // Adjust from JAIStreamDataMgr to the owning SoundInfo before destruction.
    SoundInfo_8045A640* info = reinterpret_cast<SoundInfo_8045A640*>(streamMgr - 8);
    return fn_8045A640(info, deleteFlag);
}
extern "C" s32 fn_8045A6F4(void* p);
#pragma exceptions off
extern "C" s32 fn_8045B028(void** streamMgr) {
    return fn_8045A6F4(&streamMgr[-2]);
}
#pragma exceptions reset
extern "C" void PlayMenuSound(void* a, u32 b, s32 c);
extern "C" void fn_80458F04(void* a, u32 b);
extern "C" void Sound_StartBgm(void* a, u32 b, s32 c, s32 d);
extern "C" void* fn_80456334(void* a, u32* b, s32 c);
extern "C" void writePort__8JASTrackFUlUs(void* a, u32 b, u16 c);
extern void* gSoundMgr;
extern u32 lbl_8052DEE0[];
struct Holder8045 {
    u32 pad[2];
    void** vt;
};
struct HolderBase8045 {
    u32 pad[2];
};
struct VHolder8045 : HolderBase8045 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void** v3(u32* key);
};
struct VObj8045 {
    virtual void v0(void);
    virtual void v1(void);
    virtual void v2(void);
    virtual void v3(void);
    virtual void v4(void);
    virtual void v5(void);
    virtual u32 v8(void);
};
extern "C" void fn_8045B030(void* param_1, u8 param_2, s8 param_3) {
    u32 w;
    u8 sec;
    u32 local;
    void** piVar2 = 0;

    w = lbl_8052DEE0[param_2];
    sec = ((u8*)&w)[1];
    if (((u8*)&w)[0] == 1) {
        if (w == 0x1000002 || w == 0x1000023) {
            fn_80458F04(gSoundMgr, w);
        } else {
            Sound_StartBgm(gSoundMgr, w, 1, 0);
        }
        return;
    }
    if (sec == 2 || sec == 1) {
        local = w;
        piVar2 = ((VHolder8045*)param_1)->v3(&local);
    } else if (sec == 0) {
        PlayMenuSound(gSoundMgr, w, -1);
    } else {
        u32 tmp = w;
        piVar2 = (void**)fn_80456334(param_1, &tmp, 0);
    }
    if (param_3 != 0 && piVar2 != 0) {
        VObj8045* obj = (VObj8045*)*piVar2;
        if (obj != 0) {
            u32 r = obj->v8();
            writePort__8JASTrackFUlUs((void*)r, 9, param_3);
        }
    }
}

extern "C" void stopSoundID__8JAISeMgrF10JAISoundID(void* self, u32* id);
extern "C" s32 getHandleSoundID__15JAISoundHandlesF10JAISoundID(void* self, u32* id);
extern "C" void stop__8JAISoundFUl(void* self, u32 x);
extern "C" void movePitch__18JAISoundParamsMoveFfUl(void* self, f32 x, u32 y);
extern "C" void __ct__Q25JMath13TRandom_fast_FUl(void* self, u32 x);
extern u32 sPitchRandom;
extern s8 sPitchRandomReady;
extern f32 sPlayerVoicePitch[];
#include "JSystem/JAudio/JAUSoundObject.h"
#include "JSystem/JAudio/Interface/JAISeMgr.h"
static inline f32 randomWavePitch8045(JMath::TRandom_fast_* random, f32 half, f32 width) {
    f32 epsilon = ((f32*)&__float_epsilon)[0];
    f32 value = random->get_ufloat_1();
    value = width * value;
    return 1.0f + (value - half * (1.0f - epsilon));
}
// The group is handled as a signed byte and compared unsigned.
static inline u8 waveGroup(const s8 group) {
    return (u8)group;
}
#pragma push
#pragma opt_common_subs off
// Starts a sound on a player's sound object. Some sounds start or stop a companion
// sound first; a new voice (group 1) cuts off the player's current one; then voices
// get the player's own pitch and group-2 sounds a small random pitch variation.
extern "C" void* PlayerSound_StartSound(u8* soundObj, JAISoundID soundID) {
    u32 id;
    u8 group;
    JAISeMgr* seMgr;
    void** handle;
    JAISoundID playingID;
    seMgr = *(JAISeMgr**)((u8*)gSoundMgr + 0x34);
    group = soundID.mId.mBytes.mGroupId;
    id = soundID;

    switch (id) {
    case 0x20037:
        ((JAUSoundObject*)soundObj)->startSound(JAISoundID(0x10002));
        break;
    case 0x20036:
        break;
    case 0x2001f:
    case 0x20035:
    case 0x20054:
    case 0x20055:
    case 0x20056:
    case 0x2005f:
        seMgr->stopSoundID(JAISoundID(0x10003));
        break;
    case 0x20029:
        ((JAUSoundObject*)soundObj)->startSound(JAISoundID(0x10009));
        break;
    case 0x20032:
        seMgr->stopSoundID(JAISoundID(0x20032));
        break;
    case 0x20049:
        // Only one at a time.
        if (((JAISoundHandles*)soundObj)->getHandleSoundID(JAISoundID(id)) != 0) {
            return NULL;
        }
        break;
    }

    if (waveGroup(group) == 1) {
        // Stop the voice the player is saying now (except 0x10009 and 0x1000d).
        for (s32 i = 0; i < *(s32*)(soundObj + 4); i++) {
            JAISound* sound = (*(JAISound***)soundObj)[i];
            if (sound != NULL) {
                playingID = sound->getID();
                if (playingID.mId.mBytes.mGroupId == 1 && playingID != 0x10009 && playingID != 0x1000d) {
                    stop__8JAISoundFUl(sound, 0);
                    break;
                }
            }
        }
    }

    const JAISoundID& request = JAISoundID(soundID);
    handle = (void**)fn_80456334(soundObj, (u32*)&request, 0);
    if (handle == NULL) {
        return NULL;
    }
    if (*handle == NULL) return handle;
    if (soundID != 0x20033 && soundID != 0x20049) {
        if (sPitchRandomReady == 0) {
            __ct__Q25JMath13TRandom_fast_FUl(&sPitchRandom, 0);
            sPitchRandomReady = 1;
        }
        s32 player = *(s8*)(soundObj + 0x5c);
        if (player >= 0 && player < 4) {
            if (waveGroup(group) == 1) {
                movePitch__18JAISoundParamsMoveFfUl((u8*)*handle + 0x48, sPlayerVoicePitch[player], 0);
            } else if (waveGroup(group) == 2) {
                movePitch__18JAISoundParamsMoveFfUl((u8*)*handle + 0x48,
                    randomWavePitch8045((JMath::TRandom_fast_*)&sPitchRandom, 0.015f, 0.03f), 0);
            }
        }
    }
    return handle;
}
#pragma pop
extern "C" char* fn_8045B46C(char* p, unsigned char value, long a, long b, long c) {
    __ct__14WaveControllerFlll(p, a, b, c);
    *(void**)(p + 8) = lbl_804B20F8;
    *(void**)(p + 0x18) = lbl_804B20F8 + 0x24;
    *(unsigned char*)(p + 0x5c) = value;
    return p;
}

#include "JSystem/JAudio/JASFakeMatchFSA.h"

