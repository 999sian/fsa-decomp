// Code of main that had no source file yet.
// split_file divides it into the game's real files (file_status shows its range).
#include "types.h"
#include "JSystem/JAudio/System/JASHeapCtrl.h"
#include "JSystem/JAudio/System/JASSoundParams.h"

extern "C" const f32 lbl_8053B2B0;
extern "C" const f32 lbl_8053B2B4;
extern "C" const f32 lbl_8053B2B8;
extern "C" const f32 lbl_8053B2BC;
extern "C" const f32 lbl_8053B2C0;
extern "C" const f32 lbl_8053B2C4;
extern "C" const f32 lbl_8053B2C8;
extern "C" const f32 lbl_8053B2CC;
extern "C" const f32 lbl_8053B2D0;
extern "C" const f32 lbl_8053B2D4;
extern "C" const f32 lbl_8053B2D8;
extern "C" const f32 lbl_8053B2DC;
extern "C" void* __vt__11JAIAudience[];
extern "C" const f64 lbl_8053B2E0;
extern "C" void* lbl_8049552C[];
extern "C" void* lbl_80495518[];
extern "C" void __dt__10JAIAudibleFv(void*, short);

extern "C" void* __vt__12FsaAudience1[];
extern "C" void* __vt__14FsaAudienceMtx[];
extern "C" void* __vt__15FsaAudienceBase[];
extern "C" void* lbl_80495450[];
extern "C" void __dt__11JAIAudienceFv(void*, short);

class JAIAudience {
public:
    JAIAudience() {}
    virtual ~JAIAudience();
};

// Distance, pan and effect ranges of an audience, and the slopes worked out from them.
struct FsaAudienceSetting {
    FsaAudienceSetting();

    /* 0x00 */ JAIAudience mAudience; // its vtable is replaced by lbl_80495450
    /* 0x04 */ f32 mMaxDistance;
    /* 0x08 */ f32 mMinDistance;
    /* 0x0C */ f32 mMinVolume;
    /* 0x10 */ f32 field_0x10;
    /* 0x14 */ f32 field_0x14;
    /* 0x18 */ f32 field_0x18;
    /* 0x1C */ f32 mCenterDolby;
    /* 0x20 */ f32 field_0x20;
    /* 0x24 */ f32 mMinFxMix;
    /* 0x28 */ f32 mMaxFxMix;
    /* 0x2C */ f32 field_0x2C;
    /* 0x30 */ f32 field_0x30;
    /* 0x34 */ f32 field_0x34;
    /* 0x38 */ u32 mMaxPriority;
    /* 0x3C */ f32 mSlopes[5];
};

extern "C" void fn_8003C8D8(char* p) {
    *(f32*)(p + 0x3c) = (*(f32*)(p + 0x20) - *(f32*)(p + 0x1c)) / *(f32*)(p + 0x10);
    *(f32*)(p + 0x40) = (*(f32*)(p + 0x18) - *(f32*)(p + 0x1c)) / *(f32*)(p + 0x14);
    *(f32*)(p + 0x44) = (*(f32*)(p + 0xc) - lbl_8053B2CC) / (*(f32*)(p + 0x4) - *(f32*)(p + 0x8));
    *(f32*)(p + 0x48) = (f32)*(u32*)(p + 0x38) / (*(f32*)(p + 0x4) - *(f32*)(p + 0x8));
    *(f32*)(p + 0x4c) = (*(f32*)(p + 0x28) - *(f32*)(p + 0x24)) / (*(f32*)(p + 0x4) - *(f32*)(p + 0x8));
}

FsaAudienceSetting::FsaAudienceSetting() {
    *(void**)this = lbl_80495450;
    mMaxDistance = lbl_8053B2B0;
    mMinDistance = lbl_8053B2B4;
    mMinVolume = lbl_8053B2B8;
    field_0x14 = lbl_8053B2BC;
    field_0x10 = lbl_8053B2C0;
    mMaxFxMix = lbl_8053B2C4;
    mMinFxMix = lbl_8053B2C8;
    field_0x18 = lbl_8053B2CC;
    mCenterDolby = lbl_8053B2D0;
    field_0x20 = lbl_8053B2C8;
    field_0x2C = lbl_8053B2D4;
    mMaxPriority = 0xff;
    field_0x30 = lbl_8053B2D8;
    field_0x34 = lbl_8053B2DC;
    fn_8003C8D8((char*)this);
}

extern "C" void** fn_8003CAB0(void** p, short del) {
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
        if (del > 0) {
            operator delete(p);
        }
    }
    return p;
}

extern "C" void** fn_8003CB40(void** p, short del) {
    if (p != 0) {
        *p = __vt__14FsaAudienceMtx;
        if (p != 0) {
            *p = __vt__15FsaAudienceBase;
            if (p != 0) {
                *p = lbl_80495450;
                __dt__11JAIAudienceFv(p, 0);
            }
        }
        if (del > 0) {
            operator delete(p);
        }
    }
    return p;
}

extern "C" void* fn_8003CBC0(char* p) {
    return *(void**)(p + 0x50);
}

extern "C" const f32 lbl_8053B2C8;
extern "C" const f32 lbl_8053B2D4;
extern "C" const f32 lbl_8053B2E8;
extern "C" int __float_epsilon[];
// JGeometry::TUtilf::clamp and JAUAudience_::calcVolume_ (JAUAudience.h's headers redeclare
// the mtx functions this file uses with untyped pointers, so they can't be included here)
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

extern "C" void fn_8003CBC8(char* p, JASSoundParams* out, char* obj, int index) {
    struct VObj {
        virtual void v00();
        virtual JASSoundParams* v01(int);
    };
    char* item = ((char**)(obj + 0x18))[index];
    if (item == 0) {
        return;
    }

    JASSoundParams params;
    if ((obj[0x10] >> 2) & 1) {
        params.mVolume = calcVolume(p, *(f32*)(item + 0x20));
    } else {
        params.mVolume = 1.0f;
    }

    if ((obj[0x11] >> 6) & 1) {
        f32 dolby;
        if (*(f32*)(item + 0x1c) > *(f32*)(p + 0x14)) {
            dolby = *(f32*)(p + 0x18);
        } else if (*(f32*)(item + 0x1c) < *(f32*)(p + 0x10)) {
            dolby = *(f32*)(p + 0x20);
        } else if (*(f32*)(item + 0x1c) < 0.0f) {
            dolby = *(f32*)(p + 0x3c) * *(f32*)(item + 0x1c) + *(f32*)(p + 0x1c);
        } else {
            dolby = *(f32*)(p + 0x40) * *(f32*)(item + 0x1c) + *(f32*)(p + 0x1c);
        }
        params.mDolby = dolby;
    } else {
        params.mDolby = *(f32*)(p + 0x1c);
    }

    if ((obj[0x11] >> 7) & 1) {
        if (*(int*)(p + 0x50) > 2) {
            params.mPan = (index & 1) ? 1.0f : 0.0f;
        } else {
            f32 pan = *(f32*)(item + 0x20) <= 32.0f * *(f32*)__float_epsilon ? 0.0f : *(f32*)(item + 0x14) / *(f32*)(item + 0x20);
            params.mPan = pan * *(f32*)(p + 0x2c) + 0.5f;
        }
    } else {
        params.mPan = 0.5f;
    }

    params.mPitch = 1.0f;

    f32 fxMix;
    if ((obj[0x10] >> 1) & 1) {
        if (*(f32*)(item + 0x20) > *(f32*)(p + 0x4)) {
            fxMix = *(f32*)(p + 0x28);
        } else if (*(f32*)(item + 0x20) < *(f32*)(p + 0x8)) {
            fxMix = *(f32*)(p + 0x24);
        } else {
            fxMix = *(f32*)(p + 0x4c) * (*(f32*)(item + 0x20) - *(f32*)(p + 0x8)) + *(f32*)(p + 0x24);
        }
    } else {
        fxMix = 0.0f;
    }
    params.mFxMix = fxMix;
    ((VObj*)obj)->v01(index)->combine(*out, params);
}
#pragma opt_common_subs reset
extern "C" void* fn_8003CE04(char* p, int i) {
    void* r = ((void**)(p + 0x18))[i];
    if (r != 0) {
        return r;
    }
    return 0;
}

extern "C" void PSMTXMultVec(void*, void*, void*);
extern "C" f32 PSVECMag(void*);
extern "C" u32 __cvt_fp2unsigned(f64);

struct fn_8003CE20_Flags {
    u8 b7 : 1;
    u8 b6 : 1;
    u8 b5 : 1;
    u8 b4 : 1;
    u8 b3 : 1;
    u8 b2 : 1;
    u8 b1 : 1;
    u8 b0 : 1;
};

static inline u32 fn_8003CE20_level(char* self, f32 dist, bool loud) {
    if (dist > *(f32*)(self + 4)) {
        if (loud) {
            return 0xffffffff;
        }
        return *(u32*)(self + 0x38);
    }
    if (dist < *(f32*)(self + 8)) {
        return 0;
    }
    return __cvt_fp2unsigned(*(f32*)(self + 0x48) * (dist - *(f32*)(self + 8)));
}
#pragma opt_propagation off
extern "C" u32 fn_8003CE20(char* param_1, char* param_2) {
    char* obj;
    char* self;
    self = param_1;
    obj = param_2;
    if (((fn_8003CE20_Flags*)(param_2 + 0x10))->b3 == 0) {
        char* item;
        char* p = obj;
        char* m = self;
        for (int i = 0; i < *(int*)(self + 0x50); i++) {
            item = *(char**)(p + 0x18);
            if (item != 0) {
                PSMTXMultVec(m + 0x54, obj + 4, item + 0x14);
                *(f32*)(item + 0x20) = PSVECMag(item + 0x14);
            }
            p += 4;
            m += 0x30;
        }
        return 0;
    }
    u32 local[2];
    u32* out = local;
    char* p = obj;
    char* m = self;
    char* item;
    u32 min = 0xffffffff;
    for (int i = 0; i < *(int*)(self + 0x50); i++) {
        item = *(char**)(p + 0x18);
        if (item != 0) {
            PSMTXMultVec(m + 0x54, obj + 4, item + 0x14);
            *(f32*)(item + 0x20) = PSVECMag(item + 0x14);
            *out = fn_8003CE20_level(self, *(f32*)(item + 0x20), ((fn_8003CE20_Flags*)(obj + 0x10))->b0);
            if (*out < min) {
                min = *out;
            }
        }
        p += 4;
        m += 0x30;
        out++;
    }
    return min;
}
#pragma opt_propagation reset
extern "C" void fn_8003CF84(void* param_1, void** param_2) {
    struct VObj {
        virtual void v00(int);
    };
    if (param_2 != 0) {
        ((VObj*)param_2)->v00(1);
    }
}

class JASPoolObj3_FSA;
extern "C" void** fn_8003CFC0(void** p, short del) {
    if (p != 0) {
        *p = lbl_8049552C;
        if (p != 0) {
            *p = lbl_80495518;
            __dt__10JAIAudibleFv(p, 0);
        }
        if (del > 0) {
            JASPoolAllocObject<JASPoolObj3_FSA>::operator delete(p, 0x40);
        }
    }
    return p;
}

extern "C" void* sInstance__33JASGlobalInstance__12JAUSoundInfo;
extern "C" void* __vt__10JAIAudible[];
extern "C" void fn_8003B0B0(float* v);
extern "C" void __construct_array(void* ptr, void* ctor, void* dtor, unsigned long size, unsigned long n);

// JAUAudibleParam and JAUGenericAudible_ of JAUAudience.h, as this file's audibles have them
struct FsaAudibleParam {
    union {
        struct {
            u16 f0;
            u16 f1;
        } half;
        u32 raw;
    } _00;
};

struct FsaAudibleChannel {
    void init() {
        mParams[0] = 1.0f;
        mParams[2] = 1.0f;
        mParams[1] = 0.0f;
        mParams[3] = 0.5f;
        mParams[4] = 0.0f;
    }

    /* 0x00 */ f32 mParams[5]; // JASSoundParams
    /* 0x14 */ f32 mRelPos[3];
    /* 0x20 */ f32 mDistance;
}; // Size: 0x24

struct FsaVec3 {
    void set(const FsaVec3& other) {
        x = other.x;
        y = other.y;
        z = other.z;
    }

    f32 x;
    f32 y;
    f32 z;
};

class JAIAudible {
public:
    JAIAudible() {}
    virtual ~JAIAudible();

    /* 0x04 */ FsaVec3 mPos;
};

// The audible fn_8003D03C allocates: JAUGenericAudible_<1, ...>, then the class over it
struct FsaAudibleBase {
    FsaAudibleBase(const FsaVec3& pos, u32 channels) {
        *(void**)this = lbl_80495518;
        __construct_array(mChannels, fn_8003B0B0, 0, sizeof(FsaAudibleChannel), 1);
        mParam._00.raw = 0xffffffff;
        mAudible.mPos.set(pos);
        int ch = 0;
        if ((channels & (1 << ch)) == 0) {
            mChannels[0].init();
            mChannel[0] = &mChannels[0];
        } else {
            mChannel[0] = (FsaAudibleChannel*)ch;
        }
    }
    void setAudibleParam(FsaAudibleParam param) { mParam = param; }

    /* 0x00 */ JAIAudible mAudible; // its vtable is replaced by lbl_80495518
    /* 0x10 */ FsaAudibleParam mParam;
    /* 0x14 */ u32 field_0x14;
    /* 0x18 */ FsaAudibleChannel* mChannel[1];
    /* 0x1C */ FsaAudibleChannel mChannels[1];
}; // Size: 0x40

struct FsaPoolAudible : public FsaAudibleBase, public JASPoolAllocObject<JASPoolObj3_FSA> {
    FsaPoolAudible(const FsaVec3& pos, u32 channels) : FsaAudibleBase(pos, channels) {
        *(void**)this = lbl_8049552C;
    }
};

struct FsaAudible {
    void init(const f32* pos, u32 channels) {
        __construct_array(mChannels, fn_8003B0B0, 0, sizeof(FsaAudibleChannel), 1);
        mParam._00.raw = 0xffffffff;
        mPos[0] = pos[0];
        mPos[1] = pos[1];
        mPos[2] = pos[2];
        for (int i = 0; i < 1; i++) {
            if ((channels & (1 << i)) == 0) {
                mChannels[i].init();
                mChannel[i] = &mChannels[i];
            } else {
                mChannel[i] = 0;
            }
        }
    }
    FsaAudibleChannel* getChannel(int index) { return mChannel[index]; }
    void setAudibleParam(FsaAudibleParam param) { mParam = param; }

    /* 0x00 */ void** mVtable;
    /* 0x04 */ f32 mPos[3];
    /* 0x10 */ FsaAudibleParam mParam;
    /* 0x14 */ u32 field_0x14;
    /* 0x18 */ FsaAudibleChannel* mChannel[1];
    /* 0x1C */ FsaAudibleChannel mChannels[1];
}; // Size: 0x40

#pragma opt_propagation off
extern "C" void** fn_8003D03C(char* param_1, f32* param_2, u32* param_3, s32 param_4, u32 param_5) {
    struct SoundInfo {
        virtual u16 getAudibleSw(u32*);
    };
    struct Vec3 {
        f32 x;
        f32 y;
        f32 z;
    };
    FsaAudible* audible;
    u32 channels;
    FsaAudible* p;
    char* m;
    int i;
    FsaAudible* self;
    int ch;
    channels = param_5 | ~((1 << *(s32*)(param_1 + 0x50)) - 1);
    if (channels == 0xffffffff) {
        return 0;
    }
    audible = (FsaAudible*)JASPoolAllocObject<JASPoolObj3_FSA>::operator new(0x40);
    if (audible != 0) {
        self = audible;
        audible->mVtable = __vt__10JAIAudible;
        audible->mVtable = lbl_80495518;
        __construct_array(self->mChannels, fn_8003B0B0, 0, sizeof(FsaAudibleChannel), 1);
        self->mParam._00.raw = 0xffffffff;
        *(Vec3*)self->mPos = *(Vec3*)param_2;
        ch = 0;
        if ((channels & (1 << ch)) == 0) {
            self->mChannels[0].init();
            self->mChannel[0] = &self->mChannels[0];
        } else {
            self->mChannel[0] = (FsaAudibleChannel*)ch;
        }
        audible->mVtable = lbl_8049552C;
    }
    if (audible == 0) {
        return 0;
    }
    p = audible;
    m = param_1;
    for (i = 0; i < *(s32*)(param_1 + 0x50); i++) {
        FsaAudibleChannel* channel = p->mChannel[0];
        if (channel != 0) {
            PSMTXMultVec(m + 0x54, audible->mPos, channel->mRelPos);
            channel->mDistance = PSVECMag(channel->mRelPos);
        }
        p = (FsaAudible*)((char*)p + 4);
        m += 0x30;
    }
    if (sInstance__33JASGlobalInstance__12JAUSoundInfo != 0) {
        FsaAudibleParam param;
        u32 soundID = *param_3;
        param._00.half.f0 = ((SoundInfo*)sInstance__33JASGlobalInstance__12JAUSoundInfo)->getAudibleSw(&soundID);
        param._00.half.f1 = 0xffff;
        audible->setAudibleParam(param);
    }
    return (void**)audible;
}
#pragma opt_propagation reset
extern "C" void* lbl_80495518[];
extern "C" void __dt__10JAIAudibleFv(void*, short);
extern "C" void** fn_8003D200(void** p, short del) {
    if (p != 0) {
        *p = lbl_80495518;
        __dt__10JAIAudibleFv(p, 0);
        if (del > 0) {
            operator delete(p);
        }
    }
    return p;
}

extern "C" void fn_8003D260(void) {
}
