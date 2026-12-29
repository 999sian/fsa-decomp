#include "Game/RegionalOffsets.h"
#include "types.h"
#include "JSystem/JAudio/Interface/JAISound.h"
#include "JSystem/JAudio/Interface/JAISoundParams.h"
#include "JSystem/JAudio/JAUSoundObject.h"
#include "JSystem/JKernel/JKRDisposer.h"

class WaveController {
public:
    WaveController(s32 pos, s32 heap, s32 handles);
    JAUSoundObject mSound;
    JKRDisposer mDisposer;
    u8 m30;
    u8 m31;
    JGeometry::TVec3f* mPos;
    JGeometry::TVec3f mPosCopy;
    u8 m44;
    u8 m45;
    f32 m48;
    f32 m4C;
    u8 m50;
    u8 m51;
    u8 m52;
    JAISoundID m54;
    JAISoundID m58;
};


extern u8* gSoundMgr;
typedef void (*VFn)(void*);
typedef u32 (*VFnArg)(void*, void*);
#include "JSystem/JAudio/Interface/JAISeMgr.h"
#include "JSystem/JAudio/Interface/JAIAudible.h"
#include "JSystem/JMath/JMath.h"
extern "C" int __float_epsilon[];
extern "C" void fn_8045BA84(JGeometry::TVec3f v, JGeometry::TVec3f* out);
struct WaveSoundInfo {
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
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual bool v19(JAISoundID);
};
static inline f32 waveRandomPitch(JMath::TRandom_fast_* random, f32 half, f32 width) {
    f32 epsilon = ((f32*)&__float_epsilon)[0];
    f32 value = random->get_ufloat_1();
    value = width * value;
    return 1.0f + (value - half * (1.0f - epsilon));
}
extern "C" void writePort__8JASTrackFUlUs(void* a, u32 b, u16 c);
// Pans a started sound by its source's screen position (0..1 on each axis): off screen it is
// quiet (0.4), near an edge it fades from 0.4 up to full volume, and inside it plays at full
// volume (0.35 in the quieter sound mode) unless it is one of the sounds that keep their own.
extern "C" void WaveController_ApplyScreenPan(WaveController* ctrl, void** handle, const f32* __restrict screenPos, u32* soundId) {
    if (screenPos[0] < 0.0f) {
        ((JAISoundParamsMove*)((u8*)*handle + 0x48))->movePan(0.0f, 0);
        ((JAISoundParamsMove*)((u8*)*handle + 0x48))->moveVolume(0.4f, 0);
        return;
    }
    if (screenPos[0] > 1.0f) {
        ((JAISoundParamsMove*)((u8*)*handle + 0x48))->movePan(1.0f, 0);
        ((JAISoundParamsMove*)((u8*)*handle + 0x48))->moveVolume(0.4f, 0);
        return;
    }
    if (screenPos[1] < 0.0f) {
        ((JAISoundParamsMove*)((u8*)*handle + 0x48))->movePan(screenPos[0], 0);
        ((JAISoundParamsMove*)((u8*)*handle + 0x48))->moveVolume(0.4f, 0);
        return;
    }
    if (screenPos[1] > 1.0f) {
        ((JAISoundParamsMove*)((u8*)*handle + 0x48))->movePan(screenPos[0], 0);
        ((JAISoundParamsMove*)((u8*)*handle + 0x48))->moveVolume(0.4f, 0);
        return;
    }
    if (screenPos[0] < 0.1f || screenPos[1] < 0.1f) {
        f32 edge = (screenPos[0] <= screenPos[1]) ? screenPos[0] : screenPos[1];
        f32 volume = 0.4f + 10.0f * edge;
        if (volume > 1.0f) {
            volume = 1.0f;
        }
        ((JAISoundParamsMove*)((u8*)*handle + 0x48))->moveVolume(volume, 0);
        ((JAISoundParamsMove*)((u8*)*handle + 0x48))->movePan(screenPos[0], 0);
        return;
    }
    if (screenPos[0] > 0.9f || screenPos[1] > 0.9f) {
        f32 edge = (screenPos[0] >= screenPos[1]) ? screenPos[0] : screenPos[1];
        f32 volume = 0.4f + 10.0f * (1.0f - edge);
        if (volume > 1.0f) {
            volume = 1.0f;
        }
        ((JAISoundParamsMove*)((u8*)*handle + 0x48))->moveVolume(volume, 0);
        ((JAISoundParamsMove*)((u8*)*handle + 0x48))->movePan(screenPos[0], 0);
        return;
    }
    ((JAISoundParamsMove*)((u8*)*handle + 0x48))->movePan(screenPos[0], 0);
    if (((u8*)soundId)[1] != 0) {
        if (*soundId != 0x30009 && *soundId != 0x30051 && *soundId != 0x3004b && *soundId != 0x5006d && ctrl->m44 != 1) {
            if (gSoundMgr[6] == 1) {
                ((JAISoundParamsMove*)((u8*)*handle + 0x48))->moveVolume(0.35f, 0);
            } else {
                ((JAISoundParamsMove*)((u8*)*handle + 0x48))->moveVolume(1.0f, 0);
            }
        }
    }
}
#pragma exceptions reset
extern "C" void fn_80455F40(u8* param_1, void** param_2) {
    struct SndVT {
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual void v5();
        virtual void* v6();
    };
    void* track;

    if (param_2 != NULL && *param_2 != NULL) {
        track = ((SndVT*)*param_2)->v6();
        if (param_1[0x44] == 1) {
            writePort__8JASTrackFUlUs(track, 10, 1);
            switch (param_1[0x45]) {
            case 2:
                writePort__8JASTrackFUlUs(track, 9, 0x78);
                writePort__8JASTrackFUlUs(track, 0xb, 0);
                break;
            case 3:
                writePort__8JASTrackFUlUs(track, 0xb, 1);
                writePort__8JASTrackFUlUs(track, 9, 0x3c);
                break;
            case 1:
            default:
                writePort__8JASTrackFUlUs(track, 9, 0);
                writePort__8JASTrackFUlUs(track, 0xb, 0);
                break;
            }
        } else {
            writePort__8JASTrackFUlUs(track, 10, 0);
            switch (param_1[0x45]) {
            case 2:
                writePort__8JASTrackFUlUs(track, 9, 0x78);
                writePort__8JASTrackFUlUs(track, 0xb, 0);
                break;
            case 3:
                writePort__8JASTrackFUlUs(track, 0xb, 1);
                writePort__8JASTrackFUlUs(track, 9, 0x3c);
                break;
            case 1:
            default:
                writePort__8JASTrackFUlUs(track, 9, 0);
                writePort__8JASTrackFUlUs(track, 0xb, 0);
                break;
            }
        }
    }
}

extern "C" int fn_804560D0(void* unused, u8** p) {
    struct VObj {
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
        virtual void v10();
        virtual void v11();
        virtual void v12();
        virtual void v13();
        virtual void v14();
        virtual void v15();
        virtual void v16();
        virtual void v17();
        virtual u32 v18(u32*);
    };
    u32 v;
    VObj* obj = *(VObj**)(gSoundMgr + 0x40);
    v = *(u32*)(*p + 0x18);
    if (obj->v18(&v) & 0x8000) {
        return 0;
    }
    return 1;
}

extern "C" void fn_80456120(u8* p) {
    struct VObj {
        u32 a;
        u32 b;
        virtual void v0();
        virtual void v1();
    };
    p[0x31] = 0;
    ((VObj*)p)->v1();
}

extern "C" void SoundSource_UpdatePositionAndTimers(u8* p) {
    f32* src = *(f32**)(p + 0x34);
    if (src != NULL) {
        *(f32*)(p + 0x38) = src[0];
        *(f32*)(p + 0x3c) = src[1];
        *(f32*)(p + 0x40) = src[2];
        *(f32**)(p + 0x14) = (f32*)(p + 0x38);
    } else {
        *(f32**)(p + 0x14) = NULL;
    }
    f32* v = *(f32**)(p + 0x14);
    if (v != NULL) {
        f32 t = v[1];
        v[1] = v[2];
        (*(f32**)(p + 0x14))[2] = t;
    }
    if (p[0x50] != 0) {
        p[0x50]--;
    }
    if (p[0x51] != 0) {
        p[0x51]--;
    }
}

extern "C" void* fn_80456334(WaveController* w, JAISoundID id, u32 x);
extern "C" void fn_804561D8(u8* p, JAISoundID id, u8 mode, u32 x, u8 y) {
    f32 pan;
    f32 vol;
    void** snd;

    p[0x44] = y;
    snd = (void**)fn_80456334((WaveController*)p, id, x);
    if (*snd == NULL) {
        return;
    }
    switch (mode) {
    case 0:
    case 1:
        pan = 0.5f;
        vol = 0.4f;
        break;
    case 2:
        pan = 1.0f;
        vol = 0.4f;
        break;
    case 3:
        pan = 0.0f;
        vol = 0.4f;
        break;
    case 4:
    default:
        pan = 0.5f;
        vol = 0.0f;
        break;
    }
    ((JAISoundParamsMove*)((u8*)*snd + 0x48))->movePan(pan, 0);
    if (y != 0) {
        ((JAISoundParamsMove*)((u8*)*snd + 0x48))->moveVolume(1.0f, 0);
    } else {
        ((JAISoundParamsMove*)((u8*)*snd + 0x48))->moveVolume(vol, 0);
    }
    if (p[0x44] != 1) {
        if (gSoundMgr[6] == 1) {
            ((JAISoundParamsMove*)((u8*)*snd + 0x48))->moveVolume(0.35f, 0);
        } else {
            ((JAISoundParamsMove*)((u8*)*snd + 0x48))->moveVolume(vol, 0);
        }
    }
}

extern "C" void* fn_80456334(WaveController* w, JAISoundID id, u32 x) {
    if (w->m31 == 0) {
        return NULL;
    }
    if (gSoundMgr[SOUND_OFFSET(0x89)] != 0) {
        return NULL;
    }
    WaveSoundInfo* info = *(WaveSoundInfo**)(gSoundMgr + 0x40);
    JAISeMgr* seMgr;
    u8 cat = id.mId.mBytes.mGroupId;
    seMgr = *(JAISeMgr**)(gSoundMgr + 0x34);
    f32 count;
    JAISoundHandle* h;
    JGeometry::TVec3f out;

    switch (id) {
    case 0x4003e:
    case 0x40070:
    case 0x50018:
    case 0x50019:
    case 0x5001a:
    case 0x5001b:
    case 0x5001c:
    case 0x5001d:
    case 0x50050:
    case 0x50051:
    case 0x50052:
    case 0x50053:
    case 0x50054:
    case 0x50057:
        seMgr->stopSoundID(JAISoundID(0x4003e));
        seMgr->stopSoundID(JAISoundID(0x40070));
        seMgr->stopSoundID(JAISoundID(0x50018));
        seMgr->stopSoundID(JAISoundID(0x50019));
        seMgr->stopSoundID(JAISoundID(0x5001a));
        seMgr->stopSoundID(JAISoundID(0x5001b));
        seMgr->stopSoundID(JAISoundID(0x5001c));
        seMgr->stopSoundID(JAISoundID(0x5001d));
        seMgr->stopSoundID(JAISoundID(0x50050));
        seMgr->stopSoundID(JAISoundID(0x50051));
        seMgr->stopSoundID(JAISoundID(0x50052));
        seMgr->stopSoundID(JAISoundID(0x50053));
        seMgr->stopSoundID(JAISoundID(0x50054));
        seMgr->stopSoundID(JAISoundID(0x50057));
        break;
    }

    count = 0.0f;
    switch (id) {
    case 4:
    case 7:
    case 0x2000b:
    case 0x2000d:
    case 0x2000e:
    case 0x20011:
    case 0x20028:
    case 0x30003:
    case 0x30006:
    case 0x30007:
    case 0x30008:
    case 0x3000a:
    case 0x30010:
    case 0x30015:
    case 0x30016:
    case 0x30026:
    case 0x30034:
    case 0x40002:
    case 0x40003:
    case 0x40009:
    case 0x4000a:
    case 0x40010:
    case 0x400d4:
    case 0x5002f:
    case 0x50036:
    case 0x50037:
    case 0x50038:
    case 0x50039:
    case 0x5004f: {
        JAISeCategoryMgr* catMgr = seMgr->getCategory(cat);
        for (JSULink<JAISe>* link = catMgr->getSeList()->getFirst(); link != NULL; link = link->getNext()) {
            JAISe* se = link->getObject();
            if (se->getID() == id && (u32)se->getCount() == 0) {
                count += 1.0f;
                if ((s32)count > catMgr->getMaxActiveSe()) {
                    return NULL;
                }
            }
        }
        if (0.0f != count) {
            f32 scale = count / (1.0f + count);
            for (JSULink<JAISe>* link = seMgr->getCategory(cat)->getSeList()->getFirst(); link != NULL; link = link->getNext()) {
                JAISe* se = link->getObject();
                if (se->getID() == id && (u32)se->getCount() == 0) {
                    se->params_.mProperty._0 *= scale;
                }
            }
        }
        break;
    }
    case 0x30001:
        if (gSoundMgr[SOUND_OFFSET(0x6b)] != 0) {
            return NULL;
        }
        gSoundMgr[SOUND_OFFSET(0x6b)] = 3;
        break;
    case 0x3002f:
        if (w->mPos != NULL) {
            w->mPosCopy.set(*w->mPos);
            w->mSound.mSoundPos = &w->mPosCopy;
        } else {
            w->mSound.mSoundPos = NULL;
        }
        (*(JAISoundHandles**)(gSoundMgr + 0x28))->setPos(*w->mSound.mSoundPos);
        gSoundMgr[SOUND_OFFSET(0x75)] = 1;
        break;
    case 0x30025:
        seMgr->stopSoundID(JAISoundID(0x30025));
        w->mSound.mSoundPos = NULL;
        break;
    case 0x20023:
        seMgr->stopSoundID(JAISoundID(0x20023));
        w->mSound.mSoundPos = NULL;
        break;
    case 0x30021:
        if (w->m50 != 0) {
            return NULL;
        }
        w->m50 = 8;
        break;
    case 0x4003c:
        if (w->m51 != 0) {
            return NULL;
        }
        w->m51 = 8;
        break;
    case 0x50006:
        if (w->m52 == 1) {
            w->m52 = 0;
            return NULL;
        }
        w->m52 = 1;
        break;
    case 0x40046:
        seMgr->stopSoundID(JAISoundID(0x40045));
        break;
    case 0x40062:
        seMgr->stopSoundID(JAISoundID(0x40061));
        break;
    case 0x20038:
        seMgr->stopSoundID(JAISoundID(0x3002b));
        break;
    case 0x3002b:
        seMgr->stopSoundID(JAISoundID(0x20038));
        break;
    case 0x40079:
        seMgr->stopSoundID(JAISoundID(0x40078));
        break;
    case 0x400a4:
        if (w->m54 == 0x400a4) {
            w->m54 = JAISoundID(0x400a5);
            id = w->m54;
        } else {
            w->m54 = JAISoundID(0x400a4);
            id = w->m54;
        }
        break;
    case 0x400d9: {
        switch (*(s32*)(gSoundMgr + SOUND_OFFSET(0x70))) {
        case 0:
            id = JAISoundID(0x400d9);
            break;
        case 1:
            id = JAISoundID(0x400da);
            break;
        case 2:
            id = JAISoundID(0x400db);
            break;
        case 3:
            id = JAISoundID(0x400dc);
            break;
        case 4:
            id = JAISoundID(0x400dd);
            break;
        case 5:
            id = JAISoundID(0x400de);
            break;
        default:
            id = JAISoundID(0x400d9);
            break;
        }
        u32* cycle = (u32*)(gSoundMgr + SOUND_OFFSET(0x70));
        (*cycle)++;
        if (*cycle > 5) {
            *cycle = 0;
        }
        break;
    }
    case 0x3005a: {
        static JMath::TRandom_fast_ random(0);
        if (0.01f * random.get_ufloat_1() < 0.005f) {
            w->mSound.startSound(JAISoundID(0x30028));
            return NULL;
        }
        break;
    }
    case 0x50055: {
        static JMath::TRandom_fast_ random(0);
        if (0.01f * random.get_ufloat_1() < 0.005f) {
            w->mSound.startSound(JAISoundID(0x50056));
            return NULL;
        }
        break;
    }
    case 0x3006a:
        switch (w->m58) {
        case 0x3006d:
            w->m58 = JAISoundID(0x3006a);
            break;
        case 0x3006a:
            w->mSound.startSound(JAISoundID(0x3006b));
            w->m58 = JAISoundID(0x3006b);
            return NULL;
        case 0x3006b:
            w->mSound.startSound(JAISoundID(0x3006c));
            w->m58 = JAISoundID(0x3006c);
            return NULL;
        case 0x3006c:
            w->mSound.startSound(JAISoundID(0x3006d));
            w->m58 = JAISoundID(0x3006d);
            return NULL;
        }
        break;
    case 0x400d0:
        w->mSound.startSound(JAISoundID(0x400ce));
        break;
    case 0x5001f:
        w->mSound.startSound(JAISoundID(0x50020));
        break;
    }

    if (w->mPos != NULL) {
        w->mPosCopy.set(*w->mPos);
        w->mSound.mSoundPos = &w->mPosCopy;
    } else {
        w->mSound.mSoundPos = NULL;
    }
    fn_8045BA84(w->mPosCopy, &out);
    if (w->mSound.mSoundPos != NULL) {
        f32 t = w->mSound.mSoundPos->y;
        w->mSound.mSoundPos->y = w->mSound.mSoundPos->z;
        w->mSound.mSoundPos->z = t;
    }
    if (JASPoolAllocObject<JAISe>::getFreeMemCount() == 0) {
        return NULL;
    }

    typedef void (*PanFn)(u8*, void**, JGeometry::TVec3f, JAISoundID);
    if (info->v19(id)) {
        h = w->mSound.getHandleSoundID(id);
        if (h == NULL) {
            if ((h = w->mSound.getFreeHandle()) == NULL) {
                h = w->mSound.getLowPrioSound(id);
            }
            if (h != NULL) {
                seMgr->startSound(id, h, w->mSound.mSoundPos);
                if (h->sound_ != NULL) {
                    if (w->mSound.mSoundPos != NULL) {
                        if (id == 0x3001e || id == 0x3003c || id == 0x3001f || id == 0x30030 || id == 0x50027 ||
                            id == 0x50078 || id == 0x50079 || id == 0x4f || id == 0x50 || id == 0x30074 ||
                            id == 0x5003b || id == 0x30032 || cat == 6) {
                            ((JAISoundParamsMove*)((u8*)h->sound_ + 0x48))->movePan(0.5f, 0);
                        } else {
                            ((PanFn)WaveController_ApplyScreenPan)((u8*)w, (void**)h, out, id);
                        }
                    } else {
                        ((JAISoundParamsMove*)((u8*)h->sound_ + 0x48))->movePan(0.5f, 0);
                    }
                    if (0.0f != count) {
                        h->sound_->params_.mProperty._0 /= 1.0f + count;
                    }
                    switch (id) {
                    case 0x400a3:
                        ((JAISoundParamsMove*)((u8*)h->sound_ + 0x48))->moveVolume(w->m4C, 0);
                        break;
                    case 0x3002d:
                    case 0x3003e:
                    case 0x30073:
                    case 0x400c1:
                    case 0x5000b:
                    case 0x50010: {
                        static JMath::TRandom_fast_ random(0);
                        ((JAISoundParamsMove*)((u8*)h->sound_ + 0x48))->movePitch(waveRandomPitch(&random, 0.04f, 0.08f), 0);
                        break;
                    }
                    case 0x4002f:
                        ((JAISoundParamsMove*)((u8*)h->sound_ + 0x48))->movePitch(1.0f + w->m48, 0);
                        break;
                    }
                    h->sound_->setLifeTime(1, false);
                    if (h->sound_ != NULL && x != 0) {
                        JAISound* s = h->sound_;
                        s->fader_.mIntensity = 0.0f;
                        if (x != 0) {
                            s->fader_.mTransition.set(1.0f, s->fader_.mIntensity, x);
                        } else {
                            s->fader_.forceIn();
                        }
                    }
                }
                {
                    void (*update)(u8*, void**) = fn_80455F40;
                    update((u8*)w, (void**)h);
                }
                return h;
            }
            return NULL;
        }
        h->sound_->updateLifeTime(1);
        if (w->mSound.mSoundPos != NULL) {
            h->sound_->setPos(*w->mSound.mSoundPos);
        }
        if (h->sound_ != NULL) {
            if (w->mSound.mSoundPos != NULL) {
                if (id == 0x3001e || id == 0x3003c || id == 0x3001f || id == 0x30030 || id == 0x50027 ||
                    id == 0x50078 || id == 0x50079 || id == 0x4f || id == 0x50 || id == 0x30074 ||
                    id == 0x5003b || id == 0x30032 || cat == 6) {
                    ((JAISoundParamsMove*)((u8*)h->sound_ + 0x48))->movePan(0.5f, 0);
                } else {
                    ((PanFn)WaveController_ApplyScreenPan)((u8*)w, (void**)h, out, id);
                }
            } else {
                ((JAISoundParamsMove*)((u8*)h->sound_ + 0x48))->movePan(0.5f, 0);
            }
            if (0.0f != count) {
                h->sound_->params_.mProperty._0 /= 1.0f + count;
            }
            switch (id) {
            case 0x400a3:
                ((JAISoundParamsMove*)((u8*)h->sound_ + 0x48))->moveVolume(w->m4C, 0);
                break;
            case 0x4002f:
                ((JAISoundParamsMove*)((u8*)h->sound_ + 0x48))->movePitch(1.0f + w->m48, 0);
                break;
            }
        }
        {
            void (*update)(u8*, void**) = fn_80455F40;
            update((u8*)w, (void**)h);
        }
        return h;
    }

    h = w->mSound.getHandleSoundID(id);
    if (h == NULL) {
        h = w->mSound.getFreeHandle();
    }
    if (h == NULL) {
        h = w->mSound.getLowPrioSound(id);
    }
    if (h != NULL) {
        seMgr->startSound(id, h, w->mSound.mSoundPos);
        if (h->sound_ != NULL) {
            if (w->mSound.mSoundPos != NULL) {
                if (id == 0x30036 || id == 0x3003d || id == 0x30090 || id == 0x3005c || id == 0x30031 ||
                    id == 0x30079 || id == 0x50057 || id == 0x30086 || id == 0x50076 || id == 0x30070 || cat == 6) {
                    ((JAISoundParamsMove*)((u8*)h->sound_ + 0x48))->movePan(0.5f, 0);
                } else if (id == 0x40057 || id == 0x30003 || id == 0x30015 || id == 0x30016 || id == 0x30061 ||
                           id == 0x40030 || id == 0x3008f || id == 0x30007 || id == 0x30008 || id == 0x30009 ||
                           id == 0x40063 || id == 0x40064 || id == 0x40088 || id == 0x5001b || id == 0x50050) {
                    if (out.x < 0.0f) {
                        ((JAISoundParamsMove*)((u8*)h->sound_ + 0x48))->movePan(0.0f, 0);
                    } else if (out.x > 1.0f) {
                        ((JAISoundParamsMove*)((u8*)h->sound_ + 0x48))->movePan(1.0f, 0);
                    } else {
                        ((JAISoundParamsMove*)((u8*)h->sound_ + 0x48))->movePan(out.x, 0);
                    }
                } else {
                    ((PanFn)WaveController_ApplyScreenPan)((u8*)w, (void**)h, out, id);
                }
            } else {
                ((JAISoundParamsMove*)((u8*)h->sound_ + 0x48))->movePan(0.5f, 0);
            }
            if (0.0f != count) {
                if (count > 20.0f) {
                    h->sound_->params_.mProperty._0 /= 20.0f;
                } else {
                    h->sound_->params_.mProperty._0 /= 1.0f + count;
                }
            }
            switch (id) {
            case 0x30037:
            case 0x40007:
            case 0x4004e:
            case 0x400d8:
            case 0x5000c:
            case 0x50011:
            case 0x5002c:
            case 0x50046:
            case 0x50047:
            case 0x50070: {
                static JMath::TRandom_fast_ random(0);
                ((JAISoundParamsMove*)((u8*)h->sound_ + 0x48))->movePitch(waveRandomPitch(&random, 0.04f, 0.08f), 0);
                break;
            }
            case 0x4009d:
            case 0x4009e:
                ((JAISoundParamsMove*)((u8*)h->sound_ + 0x48))->movePitch(1.1f, 0);
                break;
            case 0x4009a:
            case 0x4009b:
                ((JAISoundParamsMove*)((u8*)h->sound_ + 0x48))->movePitch(1.2f, 0);
                break;
            }
            if (x != 0) {
                JAISound* s = h->sound_;
                s->fader_.mIntensity = 0.0f;
                if (x != 0) {
                    s->fader_.mTransition.set(1.0f, s->fader_.mIntensity, x);
                } else {
                    s->fader_.forceIn();
                }
            }
        }
        if (id != 0x30003 && id != 0x30007 && id != 0x30015 && id != 0x30008 && id != 0x30016 && id != 0x3008f &&
            id != 0x30009) {
            void (*update)(u8*, void**) = fn_80455F40;
            update((u8*)w, (void**)h);
        }
        return h;
    }
    return NULL;
}
extern "C" void fn_80457840(u8* p, f32* src) {
    *(f32**)(p + 0x34) = src;
    if (src != NULL) {
        *(f32*)(p + 0x38) = src[0];
        *(f32*)(p + 0x3c) = src[1];
        *(f32*)(p + 0x40) = src[2];
        *(f32**)(p + 0x14) = (f32*)(p + 0x38);
    } else {
        *(f32**)(p + 0x14) = NULL;
    }
}

extern "C" char lbl_804B1E28[];
extern "C" void __dt__11JKRDisposerFv(void*, s16);
extern "C" void __dt__14JAUSoundObjectFv(void*, s16);
extern "C" void* fn_8045787C(char* param_1, s16 param_2)
{
    if (param_1 != 0) {
        *(char**)(param_1 + 8) = lbl_804B1E28;
        *(char**)(param_1 + 0x18) = lbl_804B1E28 + 0x24;
        __dt__11JKRDisposerFv(param_1 + 0x18, 0);
        __dt__14JAUSoundObjectFv(param_1, 0);
        if (param_2 > 0) {
            operator delete(param_1);
        }
    }
    return param_1;
}

#pragma optimization_level 3
extern "C" void __ct__14JAUSoundObjectFPQ29JGeometry8TVec3_f_UcP7JKRHeap(void* obj, JGeometry::TVec3f* pos, u8 handles, JKRHeap* heap);
extern "C" void __ct__11JKRDisposerFv(void* obj);
extern "C" WaveController* __ct__14WaveControllerFlll(WaveController* w, JGeometry::TVec3f* pos, JKRHeap* heap, u8 handles) {
    __ct__14JAUSoundObjectFPQ29JGeometry8TVec3_f_UcP7JKRHeap(w, pos, handles, heap);
    __ct__11JKRDisposerFv(&w->mDisposer);
    ((char**)w)[2] = lbl_804B1E28;
    ((char**)w)[6] = lbl_804B1E28 + 0x24;
    w->m31 = 1;
    w->mPos = pos;
    if (pos != NULL) {
        w->mPosCopy.x = pos->x;
        w->mPosCopy.y = pos->y;
        w->mPosCopy.z = pos->z;
        w->mSound.mSoundPos = &w->mPosCopy;
    } else {
        w->mSound.mSoundPos = NULL;
    }
    w->m44 = 0;
    w->m45 = 0;
    w->m50 = 0;
    w->m51 = 0;
    w->m52 = 0;
    w->m4C = 1.0f;
    w->m48 = 0.0f;
    w->m54 = JAISoundID(0x400a5);
    w->m58 = JAISoundID(0x3006d);
    w->m30 = 0;
    return w;
}
#pragma optimization_level reset
#include "JSystem/JAudio/JASFakeMatchFSA.h"

