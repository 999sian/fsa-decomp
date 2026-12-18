

#include "JSystem/JGeometry/Vec.h"

extern "C" const float lbl_8053FDD8;
extern "C" const float lbl_8053FDDC;
extern "C" void* GetParticleSystem();
extern "C" void forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(void*, void*);
extern int __float_epsilon[];
extern "C" void UpdateEmitterPosition(void*, void*, void*, void*, int);

static inline void approachTimed(float* value, float target, float frames) {
    if (frames < *(float*)__float_epsilon) {
        *value = target;
    } else {
        *value += (lbl_8053FDD8 / frames) * (target - *value);
    }
}

static inline void updateEmitters(char* self) {
    int i = 0;
    void** p = (void**)self;
    do {
        if (p[13]) UpdateEmitterPosition(p[13], self + 8, 0, 0, 1);
        i++;
        p++;
    } while (i < 3);
}

static inline void setEmitterScale(void* emitter, float scale) {
    if (emitter) {
        char* p = (char*)emitter;
        *(float*)(p + 0x98) = scale;
        *(float*)(p + 0x9c) = scale;
        *(float*)(p + 0xa0) = scale;
        *(float*)(p + 0xb0) = scale;
        *(float*)(p + 0xb4) = scale;
    }
}


struct EmitterTrio {
    inline void setPositions() {
        for (int i = 0; i < 3; i++) {
            if (mEmitters[i]) UpdateEmitterPosition(mEmitters[i], &mPos, 0, 0, 1);
        }
    }
    inline void setScales(float scale) {
        for (int i = 0; i < 3; i++) setEmitterScale(mEmitters[i], scale);
    }
    inline void clear() {
        for (int i = 0; i < 3; i++) {
            if (mEmitters[i]) {
                void* mgr = *(void**)((char*)GetParticleSystem() + 0xc);
                forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(mgr, mEmitters[i]);
                mEmitters[i] = 0;
            }
        }
        mTimer = 0;
        mState = 0;
    }
    inline void changeState(int state) {
        mTimer = 0;
        mState = state;
    }

    /* 0x00 */ int mState;
    /* 0x04 */ int mTimer;
    /* 0x08 */ Vec mPos;
    /* 0x14 */ Vec mTarget1;
    /* 0x20 */ Vec mTarget2;
    /* 0x2C */ float mTargetZ;
    /* 0x30 */ float mScale;
    /* 0x34 */ void* mEmitters[3];
};

#pragma optimization_level 4
extern "C" int fn_8021F4B0(EmitterTrio* trio) {
    /* Move the emitters through two waypoints, report arrival, and shrink them before clearing. */
    enum {
        TRIO_MOVE_TO_FIRST = 1,
        TRIO_WAIT = 2,
        TRIO_MOVE_TO_SECOND = 3,
        TRIO_HOLD = 4,
        TRIO_SHRINK = 5,
    };

    int hasArrived = 0;
    trio->mTimer++;
    if (trio->mTimer < 0) trio->mTimer = 0;
    switch (trio->mState) {
    case TRIO_MOVE_TO_FIRST:
        if (trio->mTimer >= 240) {
            trio->changeState(TRIO_WAIT);
        } else {
            float framesLeft = 240 - trio->mTimer;
            approachTimed(&trio->mPos.x, trio->mTarget1.x, framesLeft);
            approachTimed(&trio->mPos.y, trio->mTarget1.y, framesLeft);
            approachTimed(&trio->mPos.z, trio->mTarget1.z, framesLeft);
            trio->setPositions();
        }
        break;
    case TRIO_WAIT:
        if (trio->mTimer >= 60) {
            trio->changeState(TRIO_MOVE_TO_SECOND);
        }
        break;
    case TRIO_MOVE_TO_SECOND:
        if (trio->mTimer >= 120) {
            trio->changeState(TRIO_HOLD);
            hasArrived = 1;
        } else {
            float framesLeft = 120 - trio->mTimer;
            approachTimed(&trio->mPos.x, trio->mTarget2.x, framesLeft);
            approachTimed(&trio->mPos.y, trio->mTarget2.y, framesLeft);
            approachTimed(&trio->mPos.z, trio->mTarget2.z, framesLeft);
            trio->setPositions();
        }
        break;
    case TRIO_HOLD:
        hasArrived = 1;
        break;
    case TRIO_SHRINK:
        hasArrived = 1;
        if (trio->mTimer >= 60) {
            trio->clear();
        } else {
            float framesLeft = 60 - trio->mTimer;
            approachTimed(&trio->mPos.z, trio->mTargetZ, framesLeft);
            approachTimed(&trio->mScale, lbl_8053FDDC, framesLeft);
            trio->setPositions();
            trio->setScales(trio->mScale);
        }
        break;
    }
    return hasArrived;
}
#pragma optimization_level 4
extern "C" void fn_8021F914(int* p, int v) {
    p[1] = 0;
    p[0] = v;
}

extern "C" void* GetParticleSystem();
extern "C" void forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(void*, void*);
extern "C" void fn_8021F924(int* this_) {
    void** p = (void**)this_;
    for (int i = 0; i < 3; i++) {
        if (p[0xd]) {
            void* mgr = *(void**)((char*)GetParticleSystem() + 0xc);
            forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(mgr, p[0xd]);
            p[0xd] = 0;
        }
        p++;
    }
    this_[1] = 0;
    this_[0] = 0;
}

extern "C" const float lbl_8053FDE8;
extern "C" const float lbl_8053FDEC;
extern "C" const float lbl_8053FDF0;
extern "C" const float lbl_8053FDF4;
extern "C" void* SpawnParticleEffect(int room, void* pos, int id, int a, int b, int c, int d, int e, float scale);
extern "C" unsigned short lbl_8053FDD0[3];
extern "C" void fn_8021F9AC(char* this_, const volatile float* src) {
    void** p;
    int i;
    float x = src[0];
    float y = src[1];
    *(float*)(this_ + 0x8) = x;
    *(float*)(this_ + 0xc) = y;
    *(float*)(this_ + 0x10) = *(const float*)(src + 2);
    ((JGeometry::TVec3<float>*)(this_ + 0x14))->set(
        *(float*)(this_ + 8), *(float*)(this_ + 0xc), lbl_8053FDE8 + *(float*)(this_ + 0x10));
    ((JGeometry::TVec3<float>*)(this_ + 0x20))->set(
        *(float*)(this_ + 8), lbl_8053FDF0 + *(float*)(this_ + 0xc), lbl_8053FDEC + *(float*)(this_ + 0x10));
    *(float*)(this_ + 0x2c) = lbl_8053FDF4 + *(float*)(this_ + 0x10);
    *(int*)(this_ + 0x4) = 0;
    *(int*)(this_ + 0x0) = 1;
    p = (void**)this_;
    for (i = 0; i < 3; i++, p++) {
        unsigned short kind = lbl_8053FDD0[i];
        p[0xd] = SpawnParticleEffect(0, this_ + 0x8, kind, 0, 0, 0, 0, 1, *(float*)(this_ + 0x30));
    }
}

#pragma optimization_level 3
extern "C" int* fn_8021FAB8(int* this_, short n) {
if (this_) {
fn_8021F924(this_);
if(n>0) operator delete(this_);
}
return this_;
}
#pragma optimization_level 4
extern "C" const float lbl_8053FDD8;
extern "C" const float lbl_8053FDDC;
extern "C" void fn_8021FB44(char* p) {
    *(int*)(p + 0x0) = 0;
    *(int*)(p + 0x4) = 0;
    *(float*)(p + 0x8) = lbl_8053FDDC;
    *(float*)(p + 0xc) = lbl_8053FDDC;
    *(float*)(p + 0x10) = lbl_8053FDDC;
    *(float*)(p + 0x14) = lbl_8053FDDC;
    *(float*)(p + 0x18) = lbl_8053FDDC;
    *(float*)(p + 0x1c) = lbl_8053FDDC;
    *(float*)(p + 0x20) = lbl_8053FDDC;
    *(float*)(p + 0x24) = lbl_8053FDDC;
    *(float*)(p + 0x28) = lbl_8053FDDC;
    *(float*)(p + 0x2c) = lbl_8053FDDC;
    *(float*)(p + 0x30) = lbl_8053FDD8;
    *(int*)(p + 0x34) = 0;
    *(int*)(p + 0x38) = 0;
    *(int*)(p + 0x3c) = 0;
}

void __sinit_tu_8021F4B0_cpp(void) {}
#include "JSystem/JAudio/JASFakeMatchFSA.h"
