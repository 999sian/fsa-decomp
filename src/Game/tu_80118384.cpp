#include "Game/RegionalOffsets.h"
#include "types.h"

static inline u8** copyActorPointers(u8** first, u8** last, u8** result) {
    for (; first < last;) {
        *result++ = *first++;
    }
    return result;
}
#include "JSystem/J2D/J2DPicture.h"
#include "JSystem/JUtility/JUTVideo.h"
#include "JSystem/JKernel/JKRFileLoader.h"


extern "C" void* __dt__10ScreenFadeFv(u8* self, s16 size);
extern "C" void* SpawnParticleEffect(s32 room, void* pos, s32 id, s32 a, s32 b, s32 c, s32 d, s32 e, f32 scale);
extern "C" void GetActorPool(void);
extern "C" void fn_801F6884(void);
extern "C" void __register_global_object(void* obj, void (*dtor)(void*), void* handle);

extern "C" void* __nw__FUl(u32 size);
extern "C" void __ct__10J2DPictureFPC7ResTIMG(void* self, const void* res);
extern u8* gGameContext;
extern u32 lbl_80539F10;

namespace JGadget {
namespace vector {
u32 extend_default(u32, u32, u32);
}
}

// The demo (cutscene) state singleton returned by GetDemoState().
struct StaticVec {
    u8 mActive;         // 0x00 a demo is running
    u8 mPaused;         // 0x01
    u8 mForceFadeFlag;  // 0x02 set the camera fade flag while running
    s32 mDemoId;        // 0x04 0x13 = none
    s32 mFrame;         // 0x08
    u8 mActorsAlloc;    // 0x0c vector of the demo's actors
    s32 mActorsBegin;   // 0x10
    s32 mActorsEnd;     // 0x14
    s32 mActorsCapacity; // 0x18
    void* mActorsExtend; // 0x1c
};

struct StaticVecAlloc {
    u8 m_00;
};

static inline void StaticVec_initVec(StaticVec* v, StaticVecAlloc alloc) {
    v->mActorsAlloc = alloc.m_00;
    v->mActorsBegin = 0;
    v->mActorsEnd = 0;
    v->mActorsCapacity = 0;
    v->mActorsExtend = (void*)JGadget::vector::extend_default;
}

static inline void StaticVec_init2(StaticVec* v, const StaticVecAlloc& alloc) {
    v->mActive = 0;
    v->mPaused = 0;
    v->mForceFadeFlag = 0;
    v->mDemoId = 0x13;
    v->mFrame = 0;
    StaticVec_initVec(v, alloc);
}


extern "C" StaticVec lbl_804BC540;
extern "C" char lbl_804BC534[];
extern "C" s8 lbl_8053AA92;
extern "C" u8 lbl_8053AA90;
extern "C" void __register_global_object(void* obj, void (*dtor)(void*), void* handle);

extern "C" void fn_80118384(u8* self)
{
    void GetActorPool(void);
    void fn_801F6884(void);
    GetActorPool();
    fn_801F6884();
    self[0] = 0;
}

#include "Game/ScreenFade.h"

ScreenFade* ScreenFade::getInstance() {
    static ScreenFade sInstance;
    return &sInstance;
}

extern "C" void DemoState_ResumeClock(u8* self)
{
    self[1] = 0;
    ScreenFade::getInstance()->mPaused = 0;
}

extern "C" void DemoState_PauseClock(u8* self)
{
    self[1] = 1;
    ScreenFade::getInstance()->mPaused = 1;
}

extern "C" BOOL DemoState_End(u8* self, u8 arg)
{
    u8** dst;
    u8** it;

    GetActorPool();
    fn_801F6884();
    self[0] = 0;
    if (arg != 0) {
        ScreenFade::getInstance()->reset();
    }
    dst = copyActorPointers(*(u8***)(self + 0x14), *(u8***)(self + 0x14), *(u8***)(self + 0x10));
    for (it = dst; it != *(u8***)(self + 0x14); it++) {
    }
    *(u8***)(self + 0x14) = dst;
    self[0] = 0;
    self[1] = 0;
    self[2] = 0;
    *(u32*)(self + 0x4) = 0x13;
    *(u32*)(self + 0x8) = 0;
    return 1;
}

extern "C" BOOL DemoState_TryStart(u8* self, u32 param)
{
    void GetActorPool(void);
    int fn_801F68E0(void);
    GetActorPool();
    if (fn_801F68E0() != 0) {
        self[0] = 1;
        self[1] = 0;
        self[2] = 0;
        *(u32*)(self + 0x4) = param;
        *(u32*)(self + 0x8) = 0;
        return 1;
    }
    return 0;
}

extern "C" u8** DemoState_FindActor(u8* self, u8** param_2, u32 param_3)
{
    u8** begin = *(u8***)(self + 0x10);
    u8** end;
    u32 count;
    u8** it;
    if (begin == 0) count = 0;
    else count = ((int)*(u8***)(self + 0x14) - (int)begin) / 4;
    if (count == 0) return *(u8***)(self + 0x14);
    end = *(u8***)(self + 0x14);
    if (param_2 == end) return end;
    volatile u32 values[2];
    values[0] = param_3;
    values[1] = param_3;
    it = param_2;
    goto cond;
inc:
    it++;
cond:
    if (it == end) goto done;
    if (param_3 == *(u32*)(*it + 0x1a0)) goto done;
    goto inc;
done:
    return it;
}

extern "C" void fn_80118798(u8* self, u8* param_2)
{
    s32 key = *(s32*)(param_2 + 0x198);
    volatile s32 v[2];
    u8** it;
    u8** end = *(u8***)(self + 0x14);

    v[0] = key;
    it = *(u8***)(self + 0x10);
    v[1] = key;
    while (it != end && key != *(s32*)(*it + 0x198)) {
        it++;
    }
    if (it == end) {
        return;
    }
    for (u8** src = it + 1; src < end; src++) {
        *it++ = *src;
    }
    for (u8** p = it; p != *(u8***)(self + 0x14); p++) {
    }
    *(u8***)(self + 0x14) = it;
}

extern "C" void fn_8011888C(u8* self, u32 val)
{
    u32 local = val;
    void fn_801188B8(u8* self, u32* ptr);
    fn_801188B8(self + 0xc, &local);
}

extern "C" void fn_801188B8(u8* self, void* ptr)
{
    u32* fn_801188E0(u8* self, u32 p, void* q);
    fn_801188E0(self, *(u32*)(self + 8), ptr);
}

extern "C" u32* fn_801188E0(u8* self, u32 p, void* q)
{
    void fn_80118938(u8* self, u32 unused, u32 count, void* src);
    s32 idx = ((s32)p - *(s32*)(self + 4)) / 4;
    fn_80118938(self, p, 1, q);
    return *(u32**)(self + 4) + idx;
}

extern "C" void fn_80118938(u8* self, u32 unused, u32 count, void* src)
{
    u32* fn_801189B0(void);
    if (count != 0) {
        u32* dst = fn_801189B0();
        if (dst != *(u32**)(self + 8)) {
            u32 val = *(u32*)src;
            while (count != 0) {
                if (dst != 0) {
                    *dst = val;
                }
                dst++;
                count--;
            }
        }
    }
}

extern "C" void __dl__FPv(void*);

// The pointer array at StaticVec + 0xc.
struct PtrVector {
    /* 0x00 */ u8 mAllocator;
    /* 0x04 */ u32* mBegin;
    /* 0x08 */ u32* mEnd;
    /* 0x0C */ u32 mCapacity;
    /* 0x10 */ u32 (*mExtend)(u32 capacity, u32 size, u32 count);

    // Frees the buffer it holds when it goes out of scope.
    struct BufferGuard {
        BufferGuard(PtrVector* owner, u32* buffer) {
            mOwner = owner;
            mBuffer = buffer;
        }
        ~BufferGuard() { __dl__FPv(mBuffer); }
        void set(u32* buffer) { mBuffer = buffer; }

        /* 0x00 */ PtrVector* mOwner;
        /* 0x04 */ u32* mBuffer;
    };

    u32 size() const { return mBegin == 0 ? 0 : ((s32)mEnd - (s32)mBegin) / 4; }

    u32 extendedSize(u32 count) const {
        u32 oldSize = size();
        u32 needed = oldSize + count;
        u32 extended = mExtend(mCapacity, oldSize, count);
        return needed > extended ? needed : extended;
    }

    static u32* copyWords(u32* first, u32* last, u32* dst) {
        while (first < last) {
            *dst++ = *first++;
        }
        return dst;
    }

    static u32* copy(u32* first, u32* last, u32* dst) { return copyWords(first, last, dst); }

    static u32* copyBackward(u32* first, u32* last, u32* dstEnd) {
        while (last > first) {
            *--dstEnd = *--last;
        }
        return dstEnd;
    }

    // The elements are plain pointers, so there is nothing to destroy.
    static void destroy(u32* first, u32* last) {
        for (; first != last; ++first) {
        }
    }
};

// Make room for count elements and return the start of the gap, or the end on allocation failure.
extern "C" void* fn_801189B0(PtrVector* vector, void* position, u32 count) {
    u32* insertAt = (u32*)position;
    if (count == 0) {
        return position;
    }
    if (count + vector->size() <= vector->mCapacity) {
        u32* gapEnd = insertAt + count;
        if (gapEnd < vector->mEnd) {
            u32* tailStart = vector->mEnd - count;
            PtrVector::copy(tailStart, vector->mEnd, vector->mEnd);
            PtrVector::copyBackward(insertAt, tailStart, vector->mEnd);
            PtrVector::destroy(insertAt, gapEnd);
            vector->mEnd += count;
            return position;
        } else {
            PtrVector::copy(insertAt, vector->mEnd, gapEnd);
            PtrVector::destroy(insertAt, vector->mEnd);
            vector->mEnd += count;
            return position;
        }
    }
    u32 newCapacity = vector->extendedSize(count);
    u32* newBuffer = (u32*)__nw__FUl(newCapacity * 4);
    if (newBuffer == 0) {
        return vector->mEnd;
    }
    PtrVector::BufferGuard guard(vector, newBuffer);
    u32* gapStart = PtrVector::copy(vector->mBegin, insertAt, newBuffer);
    void* result = gapStart;
    PtrVector::copy(insertAt, vector->mEnd, gapStart + count);
    PtrVector::destroy(vector->mBegin, vector->mEnd);
    guard.set(vector->mBegin);
    vector->mEnd = newBuffer + (count + ((s32)vector->mEnd - (s32)vector->mBegin) / 4);
    vector->mBegin = newBuffer;
    vector->mCapacity = newCapacity;
    return result;
}

// Per-frame demo update: while a demo runs (and isn't paused), updates its actors;
// once all report finished, ends the demo and clears the actor list.
extern "C" void DemoState_Update(u8* self)
{
    extern u8* gHud;
    extern u32 gGraphicsMgr;
    extern f32 lbl_8053C79C;
    extern const f32 lbl_8053C798;
    extern u8 lbl_804BC504[];
    extern u8 lbl_804BC4F8[];
    extern s8 lbl_8053AA91;
    struct DemoActor {
        virtual void v00(void);
        virtual void v01(void);
        virtual void v02(void);
        virtual void v03(void);
        virtual void v04(void);
        virtual void v05(void);
        virtual void v06(void);
        virtual void v07(void);
        virtual void v08(void);
        virtual void v09(void);
        virtual void v10(void);
        virtual void v11(void);
        virtual void v12(void);
        virtual void v13(void);
        virtual void v14(void);
        virtual void v15(void);
        virtual void v16(void);
        virtual void v17(void);
        virtual void v18(void);
        virtual void demoUpdate(void);
        virtual void v20(void);
        virtual u8 isDemoDone(void);
    };
    StaticVec* demo = (StaticVec*)self;
    u8 allDone;
    u8** it;
    DemoActor* actor;
    u8 done;
    u8** dst;
    u8** src;
    u8** end;
    u32 count;
    u32 n;

    if (demo->mActive != 0) {
        gHud[0xdd] &= 0xfe;
        gHud[0xdd] &= ~0x02;
        gHud[0xdd] &= ~0x04;
        gHud[0xdd] &= ~0x08;
        if (demo->mForceFadeFlag != 0) {
            u8* camera = *(u8**)(gGraphicsMgr + 0x30);
            if (camera[0x284] == 0) {
                camera[0x284] = 1;
                *(f32*)(camera + 0x28c) = 0.05f;
            }
        }
        if (demo->mPaused == 0) {
            allDone = 1;
            for (it = (u8**)demo->mActorsBegin; it != (u8**)demo->mActorsEnd; it++) {
                actor = (DemoActor*)*it;
                if (actor != 0) {
                    actor->demoUpdate();
                    done = actor->isDemoDone();
                    if (done == 0) {
                        allDone = 0;
                    }
                }
            }
            if (allDone && demo->mDemoId < 0xe) {
                GetActorPool();
                fn_801F6884();
                demo->mActive = 0;
                ScreenFade::getInstance()->reset();

                // clear the actor list
                end = (u8**)demo->mActorsEnd;
                src = (u8**)demo->mActorsEnd;
                dst = (u8**)demo->mActorsBegin;
                dst = copyActorPointers(src, end, dst);
                for (it = dst; it != (u8**)demo->mActorsEnd; it++) {
                }
                demo->mActorsEnd = (s32)dst;
                demo->mActive = 0;
                demo->mPaused = 0;
                demo->mForceFadeFlag = 0;
                demo->mDemoId = 0x13;
                demo->mFrame = 0;
            }
            demo->mFrame = demo->mFrame + 1;
        }
    }
}

extern "C" void fn_801190E4(u8* self)
{
    void __dl__FPv(void* p);
    u8** volatile b;
    u8* volatile a;
    u8** begin;
    u8** end;
    u8** src;
    u8** buf;
    u8** dst;
    u8** it;

    if (*(u32*)(self + 0x18) >= 0x14) {
        return;
    }
    buf = (u8**)__nw__FUl(0x50);
    if (buf == 0) {
        return;
    }
    end = *(u8***)(self + 0x14);
    a = self + 0xc;
    src = *(u8***)(self + 0x10);
    dst = buf;
    b = buf;
    for (; src < end; src++) {
        *dst++ = *src;
    }
    begin = *(u8***)(self + 0x10);
    for (it = begin; it != *(u8***)(self + 0x14); it++) {
    }
    *(u8***)&b = begin;
    *(u8***)(self + 0x14) = buf + (*(u8***)(self + 0x14) - *(u8***)(self + 0x10));
    *(u8***)(self + 0x10) = buf;
    *(u32*)(self + 0x18) = 0x14;
    __dl__FPv(begin);
}

extern "C" void* fn_801192AC(u8* self, s16 param_2);
extern "C" void* GetDemoState(void)
{
    static char sDtorRecord[0xc];
    static StaticVec sInstance;
    if (lbl_8053AA92 == 0) {
        StaticVec_init2(&sInstance, *(StaticVecAlloc*)&lbl_8053AA90);
        __register_global_object(&sInstance, (void (*)(void*))fn_801192AC, sDtorRecord);
        lbl_8053AA92 = 1;
    }
    return &sInstance;
}

extern "C" void* fn_801192AC(u8* self, s16 param_2)
{
    u8** it;
    u8** dst;

    if (self != 0) {
        dst = copyActorPointers(*(u8***)(self + 0x14), *(u8***)(self + 0x14), *(u8***)(self + 0x10));
        for (it = dst; it != *(u8***)(self + 0x14); it++) {
        }
        *(u8***)(self + 0x14) = dst;
        if (self + 0xc != 0) {
            dst = copyActorPointers(*(u8***)(self + 0x14), *(u8***)(self + 0x14), *(u8***)(self + 0x10));
            for (it = dst; it != *(u8***)(self + 0x14); it++) {
            }
            *(u8***)(self + 0x14) = dst;
            __dl__FPv(*(void**)(self + 0x10));
        }
        if (param_2 > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

struct VObj {
    virtual void v00(int);
    virtual void v04(void);
    virtual void v08(int);
};

extern "C" void __dl__FPv(void* p);

extern "C" void fn_80119468(u32 a, u32 b, s32 c)
{
    void fn_80119998(u32 a, u32 b, u32 c, s32 d, u32 e, u32 f, u32 g, u32 h);
    u32 v;
    switch (c) {
    case 0:
    case 1:
        v = 0x23;
        break;
    case 2:
    default:
        v = 0x46;
        break;
    }
    fn_80119998(a, v, 0, c, 0, 2, 0, b);
}

extern "C" void Graphics_SetOrthoPort(u32 a);
extern u32 gGraphicsMgr;
extern const f32 lbl_8053C798;
extern u8* sManager__8JUTVideo;
extern "C" void ScreenFade_Draw(u8* self) {
    if (self[0] != 0 && *(s32*)(self + 0x24) != 2 && lbl_8053C798 != *(f32*)(self + 0x14)) {
        Graphics_SetOrthoPort(gGraphicsMgr);
        switch (*(s32*)(self + 0x24)) {
        case 1:
            (*(J2DPicture**)(self + 0x2c))->setBlackWhite(JUtility::TColor(0xffffffff), JUtility::TColor(0));
            break;
        case 0:
        default:
            (*(J2DPicture**)(self + 0x2c))->setBlackWhite(JUtility::TColor(0xff), JUtility::TColor(0));
            break;
        }
        (*(J2DPicture**)(self + 0x2c))->setAlpha(*(f32*)(self + 0x14));
        (*(J2DPicture**)(self + 0x2c))->draw(0.0f, 0.0f, (int)JUTVideo::getManager()->getFbWidth(), (int)JUTVideo::getManager()->getEfbHeight(), false, false, false);
    }
}

// Steps the full-screen fade one frame: holds while paused (counting down the hold time),
// otherwise moves the alpha towards the mode's target, spawns the "uncover" particles halfway
// through a particle out-in fade, and resets the fade once its duration (and hold) has run out.
// Nothing happens in game states 9 and 0x16.
extern "C" void ScreenFade_Update(u8* self)
{
    extern const f32 lbl_8053C798; // 0.0f
    extern const f32 lbl_8053C7A0; // 1.0f
    extern const f32 lbl_8053C7B0; // 255.0f
    ScreenFade* fade = (ScreenFade*)self;
    f32 pos[3];
    s32 gameState;

    gameState = *(s32*)(gGameContext + 0x4c);
    switch (gameState) {
    case 0x16:
    case 9:
        break;
    default:
        goto process;
    }
    return;
process:
        if (fade->mActive != 0) {
            if (fade->mPaused != 0) {
                if (fade->mHasHold != 0) {
                    fade->mHoldFrames = fade->mHoldFrames - 1;
                    if (fade->mHoldFrames <= 0) {
                        fade->mPaused = 0;
                    }
                }
            } else {
                fade->mFrame = fade->mFrame + 1;
                switch (fade->mMode) {
                case SCREEN_FADE_IN:
                    if (fade->mHasHold != 0 && fade->mHoldFrames > 0) {
                        fade->mPaused = 1;
                    }
                    fade->mAlpha = fade->mAlpha - fade->mAlphaStep;
                    break;
                case SCREEN_FADE_OUT:
                    fade->mAlpha = fade->mAlpha + fade->mAlphaStep;
                    break;
                case SCREEN_FADE_OUT_IN:
                    if (fade->mStyle == SCREEN_FADE_PARTICLES && fade->mFrame == fade->mDuration / 2) {
                        pos[0] = lbl_8053C798;
                        pos[1] = lbl_8053C798;
                        pos[2] = lbl_8053C798;
                        SpawnParticleEffect(0, pos, SCREEN_FADE_PARTICLES_IN, 0, 0, 0, 0, 1, lbl_8053C7A0);
                        SpawnParticleEffect(0, pos, SCREEN_FADE_PARTICLES_IN + 1, 0, 0, 0, 0, 1, lbl_8053C7A0);
                        SpawnParticleEffect(0, pos, SCREEN_FADE_PARTICLES_IN + 2, 0, 0, 0, 0, 1, lbl_8053C7A0);
                        SpawnParticleEffect(0, pos, SCREEN_FADE_PARTICLES_IN + 3, 0, 0, 0, 0, 1, lbl_8053C7A0);
                    }
                    if (fade->mFrame >= fade->mDuration / 2 + 1) {
                        if (fade->mHasHold != 0 && fade->mHoldFrames > 0) {
                            fade->mPaused = 1;
                        } else {
                            fade->mAlpha = fade->mAlpha - fade->mAlphaStep;
                        }
                    } else {
                        fade->mAlpha = fade->mAlpha + fade->mAlphaStep;
                    }
                    break;
                }
                if (fade->mAlpha >= lbl_8053C7B0) {
                    fade->mAlpha = lbl_8053C7B0;
                } else if (fade->mAlpha <= lbl_8053C798) {
                    fade->mAlpha = lbl_8053C798;
                }
                if (fade->mFrame > fade->mDuration) {
                    if (fade->mHasHold != 0) {
                        if (fade->mHoldFrames <= 0) {
                            fade->mActive = 0;
                            fade->mPaused = 0;
                            fade->mHasHold = 0;
                            fade->mFrame = 0;
                            fade->mDuration = 0;
                            fade->m_0c = 0;
                            fade->mAlpha = lbl_8053C798;
                            fade->mAlphaStep = lbl_8053C798;
                            fade->mMode = 0;
                            fade->m_20 = 0;
                            fade->mStyle = 0;
                            fade->m_28 = 0;
                            fade->mHoldFrames = 0;
                        } else {
                            fade->mPaused = 1;
                        }
                    } else {
                        fade->mActive = 0;
                        fade->mPaused = 0;
                        fade->mHasHold = 0;
                        fade->mFrame = 0;
                        fade->mDuration = 0;
                        fade->m_0c = 0;
                        fade->mAlpha = lbl_8053C798;
                        fade->mAlphaStep = lbl_8053C798;
                        fade->mMode = 0;
                        fade->m_20 = 0;
                        fade->mStyle = 0;
                        fade->m_28 = 0;
                        fade->mHoldFrames = 0;
                    }
                }
            }
        }
}

extern "C" void fn_80119958(u8* self)
{
    self[0] = 0;
    self[1] = 0;
    self[2] = 0;
    *(u32*)(self + 0x4) = 0;
    *(u32*)(self + 0x8) = 0;
    *(u32*)(self + 0xc) = 0;
    *(f32*)(self + 0x14) = 0.0f;
    *(f32*)(self + 0x18) = 0.0f;
    *(u32*)(self + 0x1c) = 0;
    *(u32*)(self + 0x20) = 0;
    *(u32*)(self + 0x24) = 0;
    *(u32*)(self + 0x28) = 0;
    *(u32*)(self + 0x10) = 0;
}

// Starts a full-screen fade of `frames` frames. holdFrames is how long the screen stays covered: before a fade
// in, after a fade out, or in the middle of a fade out and in. The particle style has its own fixed length.
extern "C" void fn_80119998(u8* self, u32 frames, u32 param_3, s32 mode, u32 param_5, u32 style, s32 holdFrames, u32 param_8)
{
    extern const f32 lbl_8053C798; // 0.0f
    extern const f32 lbl_8053C7A0; // 1.0f
    extern const f32 lbl_8053C7B0; // 255.0f
    extern const f32 lbl_8053C7B4; // 510.0f
    ScreenFade* fade = (ScreenFade*)self;

    fade->mActive = 1;
    fade->mPaused = 0;
    fade->mHasHold = 0;
    fade->mFrame = 0;
    fade->mDuration = frames;
    fade->m_0c = param_3;
    fade->mMode = mode;
    fade->m_20 = param_5;
    fade->mStyle = style;
    fade->m_28 = param_8;
    fade->mHoldFrames = holdFrames;
    if (fade->mHoldFrames > 0) {
        fade->mHasHold = 1;
    } else {
        fade->mHasHold = 0;
    }
    if (fade->mStyle == SCREEN_FADE_PARTICLES) {
        u32 duration;
        switch (mode) {
        case SCREEN_FADE_IN: case SCREEN_FADE_OUT: duration = SCREEN_FADE_PARTICLE_FRAMES; break;
        case SCREEN_FADE_OUT_IN: default: duration = SCREEN_FADE_PARTICLE_FRAMES * 2; break;
        }
        fade->mDuration = duration;
    }
    switch (fade->mMode) {
    case SCREEN_FADE_IN:
        if (fade->mStyle == SCREEN_FADE_PARTICLES) {
            f32 pos[3];
            pos[0] = lbl_8053C798;
            pos[1] = lbl_8053C798;
            pos[2] = lbl_8053C798;
            SpawnParticleEffect(0, pos, SCREEN_FADE_PARTICLES_IN, 0, 0, 0, 0, 1, lbl_8053C7A0);
            SpawnParticleEffect(0, pos, SCREEN_FADE_PARTICLES_IN + 1, 0, 0, 0, 0, 1, lbl_8053C7A0);
            SpawnParticleEffect(0, pos, SCREEN_FADE_PARTICLES_IN + 2, 0, 0, 0, 0, 1, lbl_8053C7A0);
            SpawnParticleEffect(0, pos, SCREEN_FADE_PARTICLES_IN + 3, 0, 0, 0, 0, 1, lbl_8053C7A0);
        }
        fade->mAlpha = lbl_8053C7B0;
        fade->mAlphaStep = lbl_8053C7B0 / (f32)(fade->mDuration - 1);
        break;
    case SCREEN_FADE_OUT:
        if (fade->mStyle == SCREEN_FADE_PARTICLES) {
            f32 pos[3];
            pos[0] = lbl_8053C798;
            pos[1] = lbl_8053C798;
            pos[2] = lbl_8053C798;
            SpawnParticleEffect(0, pos, SCREEN_FADE_PARTICLES_OUT, 0, 0, 0, 0, 1, lbl_8053C7A0);
            SpawnParticleEffect(0, pos, SCREEN_FADE_PARTICLES_OUT + 1, 0, 0, 0, 0, 1, lbl_8053C7A0);
            SpawnParticleEffect(0, pos, SCREEN_FADE_PARTICLES_OUT + 2, 0, 0, 0, 0, 1, lbl_8053C7A0);
            SpawnParticleEffect(0, pos, SCREEN_FADE_PARTICLES_OUT + 3, 0, 0, 0, 0, 1, lbl_8053C7A0);
        }
        fade->mAlpha = lbl_8053C798;
        fade->mAlphaStep = lbl_8053C7B0 / (f32)(fade->mDuration - 1);
        break;
    case SCREEN_FADE_OUT_IN:
        // the second half's effects are started by ScreenFade_Update
        if (fade->mStyle == SCREEN_FADE_PARTICLES) {
            f32 pos[3];
            pos[0] = lbl_8053C798;
            pos[1] = lbl_8053C798;
            pos[2] = lbl_8053C798;
            SpawnParticleEffect(0, pos, SCREEN_FADE_PARTICLES_OUT, 0, 0, 0, 0, 1, lbl_8053C7A0);
            SpawnParticleEffect(0, pos, SCREEN_FADE_PARTICLES_OUT + 1, 0, 0, 0, 0, 1, lbl_8053C7A0);
            SpawnParticleEffect(0, pos, SCREEN_FADE_PARTICLES_OUT + 2, 0, 0, 0, 0, 1, lbl_8053C7A0);
            SpawnParticleEffect(0, pos, SCREEN_FADE_PARTICLES_OUT + 3, 0, 0, 0, 0, 1, lbl_8053C7A0);
        }
        fade->mAlpha = lbl_8053C798;
        fade->mAlphaStep = lbl_8053C7B4 / (f32)(fade->mDuration - 1);
        break;
    }
}

static inline J2DPicture* newFadePicture(const ResTIMG* image) {
    return new J2DPicture(image);
}

#pragma opt_propagation on
extern "C" void fn_80119D48(u8* self) {
    if (*(J2DPicture**)(self + 0x2c) == NULL) {
        *(J2DPicture**)(self + 0x2c) = newFadePicture((const ResTIMG*)(*(JKRFileLoader**)(gGameContext + GAME_UI_ARCHIVE))->getResource(0x3f3f3f3f, (const char*)lbl_80539F10));
    }
}
#pragma opt_propagation reset
#include "JSystem/JAudio/JASFakeMatchFSA.h"


