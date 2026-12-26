// WRTC_800F7FCC: .text 0x800F7FCC-0x800FD438 (actor WRTC/BWRT)
// Function bodies adapted from EverydaySimpleDev/FSA-Decomp (CC0).
#include "types.h"
#include "Game/ItemBase.h"
#include "Game/RegionalOffsets.h"
extern "C" void* fn_804032E8(u32 fourcc, u32 id);
extern "C" void Actor_DrawTexture(void*, void*, f32, f32, f32, void*, s32);
extern const f32 lbl_8053C038;
extern const f32 lbl_8053C03C;
extern const f32 lbl_8053C040;
extern const u32 lbl_8049C5D0[];
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JGeometry/Box.h"
#include "Game/BossWart.h"

extern const f32 lbl_8053BFA0;
extern const f32 lbl_8053BFA4;
extern f32 lbl_8053BFA8;
extern f32 lbl_8053BFB8;
extern "C" u8 Player_IsEnabled(s32 idx);
extern "C" u32 fn_8022EA0C(s32 idx);
extern "C" s32 GetPlayerRoom(s32 idx);
extern "C" f32* GetPlayerPosition(s32 idx);
extern "C" const f32 sincosTable___5JMath[];
extern const f32 lbl_8053BFF4;
extern f32 lbl_8053BFF8;
extern const f32 lbl_8053BFFC;
extern const f32 lbl_8053C00C;
extern f32 lbl_8053C074;
extern f32 lbl_8053C0A8;
extern "C" s32 Actor_FindNearestPlayer(void* a, void* h, s16* p5, s32* p6, f32* p7, s32* p8, s32 p9, s32 p10);
extern "C" s32 fn_801F68E0(void* p);
extern "C" void HitPlayerGroup(s32 idx, s32 a, f32* pos, s32 b);
extern "C" void* GetAreaManager(void);
extern "C" void fn_802D7440(void* p, s32 x);
extern "C" void Actor_PlaySound(void* p, u32 a, s32 b);
extern f32 lbl_8053C080;
extern f32 lbl_8053C050;
extern const f32 lbl_8053BFF0;
extern const f32 lbl_8053BFC0;
extern const f32 lbl_8053BFC4;
extern "C" s32 Actor_FindOverlappingPlayer(void* p, s32 a, s32 b, s32 c, s32 d);
extern "C" void fn_801F2B7C(void* this_, s32 a, s32 b, s32 c);
extern f32 lbl_8053BFC8;
extern "C" void fn_800FA1A4(void* this_);
extern "C" u8 fn_801F2618(void* this_, void* out, s32 flag);
extern "C" void BossWart_Hop(void* p, s32 x);
extern f32 lbl_8053C084;
extern const f32 lbl_8053C088;
extern const f32 lbl_8053C08C;
extern const f32 lbl_8053BFE8;
extern "C" void AreaManager_ShakeRoom(void* mgr, s32 room, s32 a, f32 x, f32 y);
extern "C" void fn_80134DE4(void* a, s32 b, s32 c);
extern f32 lbl_8053C02C;
extern f32 lbl_8053C030;
extern f32 lbl_8053C034;
extern const f32 lbl_8053BFAC;
extern "C" void* lbl_8053AAF8;
extern "C" const s16 gWartPartFormationOffsets[48 * 2];
extern "C" const s16 gWartArmOffsets[];
extern "C" s32 Game_CountActivePlayers(void* game);
extern "C" void fn_800FA6B0(void* p);
extern "C" void Sound_StopBgm(void* p, s32 x);
extern "C" void* GetActorPool(void);
extern "C" s32 Actor_CreateByID(void* mgr, u32 name, u32 id, f32* pos, u32 arg5, s32 arg6, s32 arg7);
extern void* gSoundMgr;
extern const f32 lbl_8053BFCC;
extern const f32 lbl_8053C054;
extern const f32 lbl_8053C058;
extern const f32 lbl_8053C05C;
extern "C" const f32 lbl_8049C634[];
extern f32 lbl_8053C014;
extern f32 lbl_8053C01C;
extern f32 lbl_8053C020;
extern f32 lbl_8053BFC8;
extern f32 lbl_8053C048;
extern f32 lbl_8053BFB0;
extern f32 lbl_8053C044;
extern f32 lbl_8053C04C;
extern f32 lbl_8053C078;
extern f32 lbl_8053C098;
extern f32 lbl_8053C09C;
extern f32 lbl_8053C0A0;
extern f32 lbl_8053C0A4;
extern const f32 lbl_8049C5FC[][2];
extern "C" void* fn_801F1184(void* this_);
extern "C" u8 fn_801F305C(void* this_);
extern "C" s32 fn_801F3D94(void* this_, s32 a);

static inline f32 WRTC_sinShort(s16 v) {
    return JMath::sincosTable_.mTable[(u32)(u16)v >> 5].first;
}
static inline f32 WRTC_cosShort(s16 v) {
    return JMath::sincosTable_.mTable[(u32)(u16)v >> 5].second;
}

static inline void WRTC_scaleMtx(f32 m[3][4], f32 x, f32 y, f32 z) {
    m[0][0] = x;
    m[0][1] = 0.0f;
    m[0][2] = 0.0f;
    m[1][0] = 0.0f;
    m[1][1] = y;
    m[1][2] = 0.0f;
    m[2][0] = 0.0f;
    m[2][1] = 0.0f;
    m[2][2] = z;
}

static inline f32 WRTC_random() {
    f32 one;
    f32 result;
    one = lbl_8053BFCC;
    u32* rng = (u32*)((u8*)lbl_8053AAF8 + GAME_RNG_SEED);
    *rng = *rng * 0x19660d + 0x3c6ef35f;
    union { u32 u; f32 f; } value;
    value.u = (*rng >> 9) | 0x3f800000;
    result = value.f - one;
    return result;
}

static inline f32 WRTC_randomUnit() {
    u32* rng = (u32*)((u8*)lbl_8053AAF8 + GAME_RNG_SEED);
    *rng = *rng * 0x19660d + 0x3c6ef35f;
    union { u32 u; f32 f; } value;
    value.u = (*rng >> 9) | 0x3f800000;
    return value.f - 1.0f;
}

static inline u32 WRTC_randomBits(void* game, int multiplier) {
    u32* rng = (u32*)((u8*)game + GAME_RNG_SEED);
    *rng = *rng * multiplier + 0x3c6ef35f;
    return (*rng >> 9) | 0x3f800000;
}

static inline bool wrtcStartIdle(void* this_) {
    u8* p = (u8*)this_;
    if (p[0x2AC] == 0) {
        *(s32*)(p + 0xB0) = 4;
        *(s32*)(p + 0x27C) = 1;
        *(s32*)(p + 0x234) = 0;
        *(s32*)(p + 0x230) = 8;
        Actor_PlaySound(this_, 0x40005, 0);
        p[0x2AD] = 1;
        return true;
    }
    return false;
}

static inline bool wrtcStepFlash(void* this_) {
    u8* p = (u8*)this_;
    if (*(u32*)(p + 0x268) != 0) {
        *(u32*)(p + 0x268) += 0x2000;
        if (*(u32*)(p + 0x268) > 0x20000) {
            *(u32*)(p + 0x268) = 0;
        }
        return true;
    }
    return false;
}

// ---- from Game/fn_800F7FCC_dtor.cpp

extern "C" void __dt__5ActorFv(void* this_, int flag);
#ifndef dtor_80084580
#define dtor_80084580(p) (::operator delete(p))
#endif
extern void* lbl_8049C678[];

extern "C" void* fn_800F7FCC(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        *(void**)this_ = lbl_8049C678;
        __dt__5ActorFv(this_, 0);
        if (freeFlag > 0) {
            dtor_80084580(this_);
        }
    }
    return this_;
}

extern "C" void fn_800F802C(void* this_) {
    u8* self = (u8*)this_;
    if (self[0xc] != 0) {
        f32 scale;
        s32 limit;
        switch (self[0xd]) {
        case 0:
            scale = lbl_8053BFA0;
            limit = 0x28;
            break;
        case 1:
            scale = lbl_8053BFA4;
            limit = 0x28;
            break;
        case 2:
            scale = lbl_8053BFA8;
            limit = 0x14;
            break;
        default:
            scale = lbl_8053BFA0;
            limit = 0x28;
            break;
        }
        *(f32*)(self + 0x10) = (f32)*(u16*)(self + 0x14) * scale;
        *(u16*)(self + 0x14) += 1;
        if (*(u16*)(self + 0x14) > limit) {
            self[0xc] = 0;
        }
        for (s32 i = 0; i < 4; i++) {
            if (Player_IsEnabled(i) && (s32)fn_8022EA0C(i) == i && !(self[0x16] & (1 << i)) && GetPlayerRoom(i) == 0) {
                JGeometry::TVec2<f32> d;
                d.x = GetPlayerPosition(i)[0] - *(f32*)self;
                d.y = GetPlayerPosition(i)[1] - *(f32*)(self + 4);
                if (d.length() < *(f32*)(self + 0x10)) {
                    d.x = *(f32*)self;
                    d.y = *(f32*)(self + 4);
                    HitPlayerGroup(i, 0, (f32*)&d, 0xb);
                    self[0x16] |= (1 << i);
                }
            }
        }
    }
}

// ---- from Game/fn_800F89FC.cpp

extern "C" void Actor_PlaySound(void* target, u32 effectId, s32 flag);
struct WrtcVec { f32 x, y, z; WrtcVec() {} WrtcVec(f32 a, f32 b, f32 c) { x = a; y = b; z = c; } };
struct WrtcVT24 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); };

extern "C" void fn_800F89FC(void* this_) {
    *(s32*)((char*)this_ + 0x234) = 2;
    Actor_PlaySound(this_, 0x50084, 0);
}

// ---- from Game/RupeeContainerUpdate_800F8A30.cpp

// fn_800F8A30: the "rupee container" class's main per-frame update
// dispatcher. On the first call (this->0x230==0), looks up an owner
// registry entry via SpatialRegistry_GetBase + ActorPool_GetByHandle (ID = low
// 16 bits of this->0x90) and caches the pointer in this->0x240.
// If this->0x248==1, dispatches on the phase field this->0x234:
// phase 1 -> fn_800F953C; phase 2 -> fn_800F9170; phase 0 -> waits
// for the cached owner's own phase field (+0x230) to reach 1, via a
// 2-stage counter/threshold wait (this->0x238 against this->0x24c,
// gated by the this->0x246 stage flag) before setting its own phase
// to 1, stashing this->0xb0=0x80004, and playing effect 0x40029.
// If this->0x248!=1, instead calls fn_800F8BAC. Regardless of mode,
// afterward checks the cached owner's +0x2ad byte flag (1 in the
// phase-dispatch path, 2 in the fn_800F8BAC path) and conditionally
// invokes own vtable slot 9 (byte offset 0x24). See
// [[reference_fsa_virtual_dispatch_codegen_trick]] for why this calls
// through a real `virtual` member rather than a manual cast.
extern "C" void* SpatialRegistry_GetBase(void);
extern "C" void* ActorPool_GetByHandle(void* base, u32 id);
extern "C" void fn_800F953C(void* this_);
extern "C" void fn_800F9170(void* this_);
extern "C" void fn_800F8BAC(void* this_);
// Actor_PlaySound declared above

struct ActorVT {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void slot9();
};

extern "C" void fn_800F8A30(void* this_) {
    if (*(s32*)((char*)this_ + 0x230) == 0) {
        void* base = SpatialRegistry_GetBase();
        u32 id = *(u32*)((char*)this_ + 0x90) & 0xFFFF;
        void* target = ActorPool_GetByHandle(base, id);
        *(void**)((char*)this_ + 0x240) = target;
    }
    *(s32*)((char*)this_ + 0x230) = *(s32*)((char*)this_ + 0x230) + 1;

    if (*(u8*)((char*)this_ + 0x248) == 1) {
        switch (*(s32*)((char*)this_ + 0x234)) {
        case 0:
            switch ((s32)*(u8*)((char*)this_ + 0x246)) {
            case 0: {
                void* owner = *(void**)((char*)this_ + 0x240);
                if (*(s32*)((char*)owner + 0x230) == 1) {
                    *(s32*)((char*)this_ + 0x238) = 0;
                    *(u8*)((char*)this_ + 0x246) = *(u8*)((char*)this_ + 0x246) + 1;
                }
                break;
            }
            case 1: {
                *(s32*)((char*)this_ + 0x238) = *(s32*)((char*)this_ + 0x238) + 1;
                s32 counter = *(s32*)((char*)this_ + 0x238);
                s32 threshold = *(u16*)((char*)this_ + 0x24c);
                if (counter > threshold) {
                    *(s32*)((char*)this_ + 0x234) = 1;
                    *(u32*)((char*)this_ + 0xb0) = 0x80004;
                    Actor_PlaySound(this_, 0x40029, 0);
                }
                break;
            }
            }
            break;
        case 1:
            fn_800F953C(this_);
            break;
        case 2:
            fn_800F9170(this_);
            break;
        }
        void* owner = *(void**)((char*)this_ + 0x240);
        if (*(u8*)((char*)owner + 0x2ad) == 1) {
            ((ActorVT*)this_)->slot9();
        }
    } else {
        fn_800F8BAC(this_);
        void* owner = *(void**)((char*)this_ + 0x240);
        if (*(u8*)((char*)owner + 0x2ad) == 2) {
            ((ActorVT*)this_)->slot9();
        }
    }
}

extern "C" void fn_800F8BAC(void* this_) {
    void fn_80239914(void* box, u32 room, u32 handle);
    u8 fn_801F2740(void* this_, s32 a);
    void fn_801F2B7C(void* this_, s32 a, s32 b, s32 c);
    s32 Actor_FindOverlappingPlayer(void* this_, s32 a, s32 b, s32 c, s32 d);
    struct WrtcOwner {
        u8 pad0[0xc];
        f32 x, y, z;
        u8 pad18[0x284 - 0x18];
        s16 m284[2];
        u8 pad288[0x2ac - 0x288];
        u8 m2ac;
        u8 pad2ad[0x2b2 - 0x2ad];
        u16 m2b2;
        u16 m2b4;

        s32 getLevel() const { return (m2ac >> 1) + 1; }
        JGeometry::TVec3<f32> getHandPos(s8 idx) const {
            f32 k;
            s16 ang;
            if ((u8)idx == 0) {
                k = 20.0f + (f32)(getLevel() * 20);
                ang = m2b2;
            } else {
                k = (f32)(getLevel() * -20) - 20.0f;
                ang = m2b4;
            }
            JGeometry::TVec3<f32> res;
            res.x = k * WRTC_sinShort(ang) + x;
            res.y = k * WRTC_cosShort(ang) + y;
            res.z = 10.0f + z;
            return res;
        }
    };
    struct WrtcSub {
        u8 pad0[4];
        u32 mRoomId;
        u8 pad8[4];
        JGeometry::TVec3<f32> mPos;
        u8 pad18[0x3c - 0x18];
        JGeometry::TVec3<f32> mVel;
        u8 pad48[0x198 - 0x48];
        u32 mRoomHandle;
        u8 pad19c[0x240 - 0x19c];
        WrtcOwner* mOwner;
        u8 pad244[3];
        s8 mIdx;
        u8 pad248;
        bool m249;
        u8 m24a;
    };
    struct H {
        static inline f32 quantize(f32 v) {
            return 0.0001f * (f32)(s32)(10000.0f * v);
        }
        static inline void lerpVec(f32* p1, const f32* p2, f32 scl) {
            f32 dx = quantize(p2[0] - p1[0]);
            p1[0] += dx * scl;
            f32 dy = quantize(p2[1] - p1[1]);
            p1[1] += dy * scl;
            f32 dz = quantize(p2[2] - p1[2]);
            p1[2] += dz * scl;
        }
        static inline f32 dot(WrtcSub* self, const JGeometry::TVec3<f32>& b) {
            f32 d = self->mVel.x * b.x + self->mVel.y * b.y;
            return d + self->mVel.z * b.z;
        }
    };
    WrtcSub* self = (WrtcSub*)this_;
    WrtcOwner* owner = self->mOwner;
    if (owner->m284[(u8)self->mIdx] != 0) {
        JGeometry::TVec3<f32> targetPos;
        targetPos.set(owner->getHandPos(self->mIdx));
        f32 scl = 0.36f - 0.032f * (f32)owner->getLevel();
        self->m249 = true;
        self->mVel.set(self->mPos);
        H::lerpVec((f32*)&self->mPos, (const f32*)&targetPos, scl);
        self->mVel.sub(self->mPos);
        self->mVel.scale(-0.5f);
    } else {
        self->mVel.z -= 0.2f;
        self->mPos.add(self->mVel);
        if (self->mPos.z <= 0.0f) {
            self->mPos.z = 0.0f;
            self->mVel.z = 0.0f;
            self->mVel.x *= 0.99f;
            self->mVel.y *= 0.99f;
        }
        JGeometry::TVec3<f32> n;
        if (fn_801F2618(this_, &n, 0)) {
            f32 k = 2.0f * H::dot(self, n);
            self->mVel.x -= k * n.x;
            self->mVel.y -= k * n.y;
            self->mVel.z -= k * n.z;
            if (self->m24a == 0) {
                Actor_PlaySound(this_, 0x4002d, 0);
                self->m24a = 1;
            }
        }
    }
    if (self->m24a != 0) {
        self->m24a++;
        if (self->m24a >= 30) {
            self->m24a = 0;
        }
    }
    if (__fabsf(self->mVel.x) < 1.0f && __fabsf(self->mVel.y) < 1.0f) {
        JGeometry::TBox2<f32> box(self->mPos.x - 10.0f, self->mPos.y - 10.0f, self->mPos.x + 10.0f, self->mPos.y + 10.0f);
        fn_80239914(&box, self->mRoomId, self->mRoomHandle);
        if (fn_801F2740(this_, -1)) {
            self->mVel.x = 0.0f;
            self->mVel.y = 0.0f;
        }
    } else {
        fn_801F2B7C(this_, 2, -1, 1);
    }
    if (__fabsf(self->mVel.x) < 1.0f && __fabsf(self->mVel.y) < 1.0f) {
        s32 hit = Actor_FindOverlappingPlayer(this_, 0, 0, 1, -1);
        if (hit >= 0) {
            JGeometry::TVec3<f32> dir(0.0f, 0.0f, 0.0f);
            dir.x = GetPlayerPosition(hit)[0] - self->mPos.x;
            dir.y = GetPlayerPosition(hit)[1] - self->mPos.y;
            dir.normalize();
            dir.scale(-1.0f);
            self->mVel.x = 1.5f * dir.x;
            self->mVel.y = 1.5f * dir.y;
            JGeometry::TVec2<f32> p2(self->mPos.x, self->mPos.y);
            HitPlayerGroup(hit, 0, (f32*)&p2, 0x10);
        }
    }
}

static inline JGeometry::TVec3f WRTC_circlePosition(u8* p) {
    u32 n=p[0x2ac];
    s32 kind,step;
    if(n<8){kind=0;step=0x2000;}
    else if(n<16){kind=1;step=0x2000;}
    else if(n<21){kind=2;step=0x3332;}
    else if(n<24){kind=3;step=0x5554;}
    else if(n<26){kind=4;step=0x8000;}
    else {kind=5;step=0x2000;}
    u16 angle=*(u16*)(p+0x2ae)+n*step+kind*0x1000;
    f32 radius=lbl_8049C634[kind];
    f32 sn=WRTC_sinShort(angle);
    f32 cs=WRTC_cosShort(angle);
    f32 x=*(f32*)(p+0x2a8)*(radius*sn)+*(f32*)(p+0xc);
    f32 y=*(f32*)(p+0x2a8)*(radius*cs)+*(f32*)(p+0x10);
    f32 z=(f32)(kind*13)+(lbl_8053BFFC+*(f32*)(p+0x14));
    JGeometry::TVec3f result(x,y,z);
    p[0x2ac]++;
    return result;
}

// Bounce toward Wart and rejoin the formation once the part is close enough.
extern "C" void fn_800F9170(void* part) {
    BossWartPart* wartPart = (BossWartPart*)part;
    wartPart->mDrawDepthOverride = 1;
    JGeometry::TVec3f direction;
    const JGeometry::TVec3f& orbitPosition = WRTC_circlePosition((u8*)wartPart->mOwner);
    s32 attachedHandle = *(s32*)((u8*)part + 0xa0);
    if (attachedHandle != -1) {
        void* attachedActor = ActorPool_GetByHandle(GetActorPool(), attachedHandle);
        if (attachedActor != 0 && *(u32*)((u8*)attachedActor + 0x1a0) == 'BOME') {
            wartPart->mBounceAngle = 0x4000;
            wartPart->mBounceFrames = 0;
            return;
        }
    }
    if (fn_801F3D94(part, 1) != 0 || fn_801F305C(part)) {
        return;
    }
    *(u32*)((u8*)part + 0xb0) = 0x80002;
    wartPart->mBounceFrames += 1;
    direction = *(JGeometry::TVec3f*)&wartPart->mOwner->mPosition;
    direction -= *(JGeometry::TVec3f*)&wartPart->mPosition;
    if (direction.length() < 40.0f && wartPart->mBounceFrames > WART_PART_BOUNCE_DELAY) {
        wartPart->mPhase = WART_PART_FORMATION;
    }
    direction.normalize();
    direction.scale(0.8f);
    direction.z = 0.0f;
    if (wartPart->mPosition.z < 10.0f || wartPart->mBounceFrames < WART_PART_BOUNCE_DELAY) {
        direction.zero();
    }
    ((JGeometry::TVec3f*)&wartPart->mVelocity)->set(direction);
    *(JGeometry::TVec3f*)&wartPart->mPosition += *(JGeometry::TVec3f*)&wartPart->mVelocity;
    wartPart->mBounceAngle += 0x480;
    f32 bounceHeight = __fabsf(WRTC_sinShort(wartPart->mBounceAngle));
    wartPart->mPosition.z = 25.0f * bounceHeight;
    if (wartPart->mPosition.z <= 1.5f) {
        Actor_PlaySound(part, WART_PART_BOUNCE_SOUND, 0);
    }
}

extern const f32 lbl_8053BFD0;
extern const f32 lbl_8053BFD4;
extern const f32 lbl_8053C028;
extern const f32 lbl_8053C024;
extern const f32 lbl_8053C004;
extern const f32 lbl_8053C000;
extern "C" s16 lbl_8049C3B8[];
static inline void WRTC_approachTo(f32& cur,f32 target,f32 k) {
    f32 d=(f32)(s32)(10000.0f*(target-cur))*0.0001f;
    cur=d*k+cur;
}
static inline void WRTC_moveTowards(u8* self,const JGeometry::TVec3f& out,f32 k) {
    if(fn_801F3D94(self,1)==0){
        s32 idx=Actor_FindOverlappingPlayer(self,0,0,1,-1);
        if(idx>=0){
            JGeometry::TVec2f pos(*(f32*)(self+0xc),*(f32*)(self+0x10));
            HitPlayerGroup(idx,0,(f32*)&pos,0x10);
        }
        WRTC_approachTo(*(f32*)(self+0xc),out.x,k);
        WRTC_approachTo(*(f32*)(self+0x10),out.y,k);
        WRTC_approachTo(*(f32*)(self+0x14),out.z,k);
        fn_801F2B7C(self,2,-1,1);
    }
}

static inline JGeometry::TVec3f WRTC_linePosition(u8* p,s32 n) {
    s16 angle;
    register f32 radius;
    if(n&1){radius=20.0f+(f32)(((n>>1)+1)*20);angle=(s16)*(u16*)(p+0x2b2);}
    else {radius=(f32)(((n>>1)+1)*-20)-20.0f;angle=(s16)*(u16*)(p+0x2b4);}
    s32 index=(u16)angle;
    index >>= 5;
    f32 sn=JMath::sincosTable_.mTable[index].first;
    f32 cs=JMath::sincosTable_.mTable[index].second;
    f32 x=sn*radius+*(f32*)(p+0xc);
    f32 y=cs*radius+*(f32*)(p+0x10);
    f32 z=lbl_8053BFFC+*(f32*)(p+0x14);
    p[0x2ac]++;
    JGeometry::TVec3f result(x,y,z);
    return result;
}

#pragma opt_lifetimes off
extern "C" void fn_800F953C(void* this_) {
    u8* self=(u8*)this_;
    Vec out;
    f32 k;
    *(s32*)(self+0xb0)=0x80004;
    self[0x1a8]=1;
    u8* p=*(u8**)(self+0x240);
    int state=*(s32*)(p+0x230);
    if(state==3){
        const JGeometry::TVec3f& v=WRTC_circlePosition(p);
        k=lbl_8053BFC0;
        out=v;
        *(u8*)(self+0x249)=1;
    }else if(state==4){
        s32 n=p[0x2ac];
        const JGeometry::TVec3f& v=WRTC_linePosition(p,n);
        out=v;
        int half=(n>>1)+1;
        k=(0.001f*(f32)lbl_8049C3B8[8]+0.36f)-(0.001f*(f32)lbl_8049C3B8[9]+0.032f)*(f32)half;
        *(u8*)(self+0x249)=1;
    }else if(state==1){
        const JGeometry::TVec3f& v=WRTC_circlePosition(p);
        k=lbl_8053C028;
        out=v;
        *(u8*)(self+0x249)=1;
    }else{
        const JGeometry::TVec3f& v=WRTC_circlePosition(p);
        k=lbl_8053C00C;
        out=v;
        *(u8*)(self+0x249)=0;
    }
    WRTC_moveTowards(self,*(const JGeometry::TVec3f*)&out,k);
}
#pragma opt_lifetimes reset
// Sets up a WRTC part of the Wart boss from its spawn parameter: an arm sits at its
// gWartArmOffsets slot; a small part takes its formation slot, a start delay that grows
// with the index, and (half the time) a random player's colour.
extern "C" void WartPart_Init(void* this_) {
    char* game;
    unsigned int multiplier;
    BossWartPart* part = (BossWartPart*)this_;
    ((JGeometry::TBox2<f32>*)part->mBox70)->set(-13.0f, -14.0f, 13.0f, 8.0f);
    part->mPriority = 4;
    part->mFrame = 0;
    part->mPhase = 0;
    part->mWaitStage = 0;
    part->mBounceAngle = 0;
    part->mDrawDepthOverride = 0;
    part->mIndex = (part->mSpawnParam >> 16) & 0xff;
    part->mKind = part->mSpawnParam >> 24;
    if (part->mKind == WART_PART_ARM) {
        ((JGeometry::TBox2<f32>*)part->mBox80)->set(-13.0f, -14.0f, 13.0f, 8.0f);
        ((JGeometry::TBox2<f32>*)part->mBox60)->set(-13.0f, -14.0f, 13.0f, 8.0f);
        part->mPosition.x += (f32)gWartArmOffsets[part->mIndex * 2];
        part->mPosition.y += (f32)gWartArmOffsets[part->mIndex * 2 + 1];
        part->field_B0 = 0x40004;
    } else {
        if (part->mIndex < WART_PART_FORMATION_SIZE) {
            part->mPosition.x += (f32)gWartPartFormationOffsets[part->mIndex * 2];
            part->mPosition.y += (f32)gWartPartFormationOffsets[part->mIndex * 2 + 1];
        } else {
            part->mPosition.x += (f32)gWartPartFormationOffsets[0];
            part->mPosition.y += (f32)gWartPartFormationOffsets[1];
        }
        part->mPosition.z = lbl_8053BFAC;
        part->mStartDelay = 0;
        s32 step;
        int i;
        for (i = 0; i < part->mIndex; i++) {
            step = 10;
            if (part->mIndex < 30) {
                step = 40 - part->mIndex;
            }
            part->mStartDelay = part->mStartDelay + step;
        }
        f32 playerCount = Game_CountActivePlayers(lbl_8053AAF8);
        if (lbl_8053BFCC == playerCount) {
            part->mPlayer = -1;
            part->mPlayerTag = 0;
        } else {
            multiplier = 0x19660d;
            union { u32 u; f32 f; } first;
            f32 one = lbl_8053BFCC;
            game = (char*)lbl_8053AAF8;
            *(u32*)(game + GAME_RNG_SEED) = *(u32*)(game + GAME_RNG_SEED) * multiplier + 0x3c6ef35f;
            first.u = (*(u32*)(game + GAME_RNG_SEED) >> 9) | 0x3f800000;
            part->mPlayer = (s32)(playerCount * (first.f - one));
            part->mPlayerTag = part->mPlayer + 1;
            union { u32 u; f32 f; } second;
            game = (char*)lbl_8053AAF8;
            *(u32*)(game + GAME_RNG_SEED) = *(u32*)(game + GAME_RNG_SEED) * multiplier + 0x3c6ef35f;
            second.u = (*(u32*)(game + GAME_RNG_SEED) >> 9) | 0x3f800000;
            if ((s32)(lbl_8053BFA0 * (second.f - one)) < 1) {
                part->mPlayer = -1;
                part->mPlayerTag = 0;
            }
        }
    }
}

#pragma opt_propagation off
extern "C" void fn_800F9F54(u8* self) {
    f32 xs;
    f32 zero;
    f32 zs;
    f32 scale;
    f32 x;
    f32 sin = sincosTable___5JMath[((u16)*(u32*)(self + 0x268) >> 5) * 2];
    x = lbl_8053BFC4 * sin;
    f32 z = lbl_8053C038 * sin;
    DrawRec r;
    f32 m[3][4];
    zero = 0.0f;
    m[0][3] = zero;
    m[1][3] = zero;
    m[2][3] = zero;
    scale = *(f32*)(self + 0x26c);
    zs = scale + z;
    xs = scale + x;
    WRTC_scaleMtx(m, xs, scale, zs);
    r.w18 = m;
    ((u8*)&r.w14)[0] = (u8)(s32)(lbl_8053C03C * *(f32*)(self + 0x274));
    ((u8*)&r.w14)[1] = (u8)(s32)(lbl_8053C03C * *(f32*)(self + 0x274));
    ((u8*)&r.w14)[2] = (u8)(s32)(lbl_8053C03C * *(f32*)(self + 0x274));
    ((u8*)&r.w10)[3] = (u8)(s32)(lbl_8053C03C * *(f32*)(self + 0x270));
    if (*(u32*)(self + 0x238) & 2) r.w30 = 13;
    else if (*(u32*)(self + 0x238) & 4) r.w30 = 17;
    void* res = fn_804032E8(0x57415254, lbl_8049C5D0[self[0x278]]);
    Actor_DrawTexture(self, res, 0.0f, lbl_8053C040 * (*(f32*)(self + 0x26c) + z), 0.0f, &r, 5);
}
#pragma opt_propagation reset
// Keeps the boss's two arm parts apart: if they touch they swap velocities and
// are placed either side of their midpoint. Once the boss has no small parts
// left, an arm that gets close to its body is also pushed away.
extern "C" void fn_800FA1A4(void* this_) {
    BossWart* boss = (BossWart*)this_;
    if (boss->mFlags & BOSS_WART_HAS_ARMS) {
        BossWartPart* armA = (BossWartPart*)ActorPool_GetByHandle(GetActorPool(), boss->mArmHandles[0]);
        BossWartPart* armB = (BossWartPart*)ActorPool_GetByHandle(GetActorPool(), boss->mArmHandles[1]);
        JGeometry::TVec3<f32> posA(armA->mPosition);
        JGeometry::TVec3<f32> posB(armB->mPosition);
        JGeometry::TVec3<f32> delta(posA);
        delta -= posB;
        if (delta.length() < 20.0f) {
            JGeometry::TVec3<f32> velA(armA->mVelocity);
            JGeometry::TVec3<f32> velB(armB->mVelocity);
            *(JGeometry::TVec3<f32>*)&armA->mVelocity = velB;
            *(JGeometry::TVec3<f32>*)&armB->mVelocity = velA;
            JGeometry::TVec3<f32> newPos;
            JGeometry::TVec3<f32> middle(posA);
            middle.add(posB);
            middle.scale(0.5f);
            delta.normalize();
            newPos.set(delta.x, delta.y, delta.z);
            newPos.scale(10.0f);
            newPos += middle;
            *(JGeometry::TVec3<f32>*)&armA->mPosition = newPos;
            newPos.set(delta.x, delta.y, delta.z);
            newPos.scale(-10.0f);
            newPos += middle;
            *(JGeometry::TVec3<f32>*)&armB->mPosition = newPos;
        }
        if (boss->mPartCount == 0) {
            delta.set(boss->mPosition.x, boss->mPosition.y - 20.0f, boss->mPosition.z);
            delta -= posA;
            if (delta.length() < 50.0f) {
                delta.normalize();
                delta.scale(-5.0f);
                *(JGeometry::TVec3<f32>*)&armA->mVelocity = delta;
            }
            delta.set(boss->mPosition.x, boss->mPosition.y - 20.0f, boss->mPosition.z);
            delta -= posB;
            if (delta.length() < 50.0f) {
                delta.normalize();
                delta.scale(-5.0f);
                *(JGeometry::TVec3<f32>*)&armB->mVelocity = delta;
            }
        }
    }
}

extern "C" u8 lbl_8049C61C[];
extern "C" u8 lbl_8049C628[];
extern "C" u8 lbl_80539E80[8];
extern "C" u8 lbl_80539E88[8];
extern "C" u8 lbl_80539E90[4];
extern "C" u8 lbl_80539E94[4];
extern "C" u8 lbl_80539E98[8];
extern "C" u8 lbl_80539EA0[8];
extern "C" void Actor_PlaySound(void*, u32, s32);
#pragma opt_propagation off
extern "C" void fn_800FA6B0(void* p)
{
    u8* self = (u8*)p;

    s32 previous = *(s32*)(self + 0x280);
    if (previous != *(s32*)(self + 0x27c)) {
        *(s32*)(self + 0x280) = *(s32*)(self + 0x27c);
        self[0x27a] = 0;
        self[0x279] = 0;
    }
    switch (*(u32*)(self + 0x27c)) {
    case 0:
        self[0x278] = lbl_8049C61C[self[0x279]];
        if (self[0x278] == 0xff) {
            self[0x278] = 3;
            self[0x27a] = 0;
        } else if (self[0x27a] == lbl_8049C628[self[0x279]]) {
            self[0x27a] = 0;
            self[0x279]++;
        }
        if (self[0x27a] == 0 && (self[0x279] == 0 || self[0x279] == 6)) {
            Actor_PlaySound(self, 0x40026, 0);
        }
        break;
    case 1:
        self[0x278] = lbl_80539E80[self[0x279]];
        if (self[0x278] == 0xff) {
            self[0x278] = 0;
            self[0x27a] = 0;
        } else if (self[0x27a] == lbl_80539E88[self[0x279]]) {
            self[0x27a] = 0;
            self[0x279]++;
        }
        if (self[0x27a] == 0 && self[0x279] == 0) {
            Actor_PlaySound(self, 0x40027, 0);
        }
        break;
    case 2:
        self[0x278] = lbl_80539E90[self[0x279]];
        if (self[0x278] == 0xff) {
            self[0x278] = 6;
            self[0x27a] = 0;
        } else if (self[0x27a] == lbl_80539E94[self[0x279]]) {
            self[0x27a] = 0;
            self[0x279]++;
        }
        break;
    case 3:
        self[0x278] = 0;
        break;
    case 4:
        self[0x278] = 7;
        break;
    case 5:
        self[0x278] = 8;
        break;
    case 6:
        self[0x278] = 9;
        break;
    case 7:
        self[0x278] = 0xa;
        break;
    case 8:
        self[0x278] = lbl_80539E98[self[0x279]];
        if (self[0x278] == 0xff) {
            self[0x278] = 3;
            self[0x27a] = 0;
        } else if (self[0x27a] == lbl_80539EA0[self[0x279]]) {
            self[0x27a] = 0;
            self[0x279]++;
        }
        break;
    }
    self[0x27a]++;
}
#pragma opt_propagation reset
extern "C" void Actor_ApplyHit(void*, s32, void*, s32, s32, s32);
extern "C" void fn_800FA944(char* this_) {
    u32 st = *(u32*)(this_ + 0xb0);
    if (st == 4 || st == 0x12 || *(u8*)(this_ + 0x256) != 0) {
        return;
    }
    if (*(s32*)(this_ + 0xd8) == 0) {
        this_[0x255]++;
        this_[0x256] = 0x32;
        if (*(u32*)(this_ + 0x268) == 0) {
            *(u32*)(this_ + 0x268) = 1;
        }
        Actor_ApplyHit(this_, 0, this_ + 0xc, 3, 0, -1);
        Actor_PlaySound(this_, 0x40005, 0);
        JGeometry::TVec3<f32> v(0.0f, 0.0f, 0.0f);
        *(JGeometry::TVec3<f32>*)(this_ + 0x3c) = v;
    }
    if (*(u8*)(this_ + 0x2ad) != 0) {
        if (*(s32*)(this_ + 0x230) != 9) {
            *(s32*)(this_ + 0x230) = 9;
            *(u32*)(this_ + 0x238) |= 1;
            *(u32*)(this_ + 0x238) &= ~4;
            *(f32*)(this_ + 0x3c) = lbl_8053BFAC;
            *(f32*)(this_ + 0x40) = lbl_8053BFAC;
            *(f32*)(this_ + 0x44) = 5.0f;
            *(u32*)(this_ + 0x268) = 0;
            *(u32*)(this_ + 0x264) = 0;
            f32 s = *(f32*)(this_ + 0x26c);
            *(f32*)(this_ + 0x60) = -26.0f * s;
            *(f32*)(this_ + 0x64) = -50.0f * s;
            *(f32*)(this_ + 0x68) = 26.0f * s;
            *(f32*)(this_ + 0x6c) = lbl_8053BFAC;
            Actor_PlaySound(this_, 0x40005, 0);
            if (*(s32*)(this_ + 0x108) <= 10) {
                ((WrtcVT24*)this_)->v7();
            }
        }
    } else if (*(u8*)(this_ + 0x255) == 3) {
        this_[0x2ad] = 1;
    }
}

// ---- from Game/fn_800FD1B4_dtor.cpp

extern "C" void __dt__5ActorFv(void* this_, int flag);
#ifndef dtor_80084580
#define dtor_80084580(p) (::operator delete(p))
#endif
extern void* lbl_8049C718[];

extern "C" void* fn_800FD1B4(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        *(void**)this_ = lbl_8049C718;
        __dt__5ActorFv(this_, 0);
        if (freeFlag > 0) {
            dtor_80084580(this_);
        }
    }
    return this_;
}

struct ActorVT10 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(s32 a, f32 x, f32 y);
};
struct ActorVT11 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual bool v11(f32 a, f32 b, f32 c);
};
extern "C" void* GetAreaManager(void);
extern "C" void fn_802D7440(void* mgr, s32 a);
extern "C" u16 getMapCellType(void*);
extern "C" s32 Tile_IsBlockedAt(void*, void*, s32);
extern "C" void fn_802F601C(void*, void*, s32, s32, f32, f32);
extern char* lbl_8053AB10;

extern "C" void fn_800FAAE0(char* this_) {
    fn_802D7440(GetAreaManager(), 0);
    Actor_PlaySound(this_, 0x40006, 0);
    this_[0x2ad] = 2;
    ((ActorVT10*)this_)->v8(0, 0.0f, 1.0f);
}

extern "C" s32 fn_800FAB50(void* this_, s32 a, void* b) {
    struct H {
        static inline s32 check(u32 r, void* p) {
            s32 kind = ((u16 (*)(void*, u32))getMapCellType)(p, r);
            if (kind == 3 || kind == 14 || kind == 2) {
                return 0;
            }
            return Tile_IsBlockedAt(p, (void*)r, 0);
        }
    };
    return H::check(a, b);
}

extern "C" void fn_801F2B7C(void* this_, s32 a, s32 b, s32 c);
extern "C" void BossWart_UpdateIntro(void* this_);
extern "C" void fn_800FC984(void* this_);
extern "C" void fn_800FC4A8(void* this_);
extern "C" void fn_800FC128(void* this_);
extern "C" void fn_800FBD90(void* this_);
extern "C" void fn_800FBA14(char* this_);
extern "C" void fn_800FB32C(void* this_);
extern "C" void WrtcUpdateState9(u8* this_);
extern "C" void fn_801F6884(void* mgr);
extern "C" void Sound_StartBgm(void* p, u32 a, s32 b, s32 c);
extern "C" void fn_8030C210(void* cam, void* pos);
// Updates WRTC's encounter state, camera, and animation each frame.
extern "C" void fn_800FABC0(char* wrtc) {
    ((JGeometry::TBox2<f32>*)(wrtc + 0x70))->set(-21.0f, -35.0f + *(f32*)(wrtc + 0x14), 22.0f, -2.0f + *(f32*)(wrtc + 0x14));
    if (((ActorVT11*)wrtc)->v11(0.0f, -20.0f, 50.0f)) {
        return;
    }
    if (!(*(u32*)(wrtc + 0x238) & 1)) {
        if (*(u32*)(wrtc + 0x238) & 0x10) {
            fn_801F2B7C(wrtc, 4, -1, 6);
        } else {
            fn_801F2B7C(wrtc, 1, -1, 6);
        }
    }
    switch (*(u32*)(wrtc + 0x230)) {
    case 0:
        BossWart_UpdateIntro(wrtc);
        break;
    case 1:
        *(u16*)(wrtc + 0x2b0) = 0;
        *(u16*)(wrtc + 0x2ae) += *(u16*)(wrtc + 0x2b0);
        *(f32*)(wrtc + 0x2a8) = 1.0f;
        *(u16*)(wrtc + 0x260) += 0x200;
        *(f32*)(wrtc + 0x14) = 5.0f * sincosTable___5JMath[(((u32)*(u16*)(wrtc + 0x260) & 0xffff) >> 5) * 2] + *(f32*)(wrtc + 0x25c);
        switch (*(u8*)(wrtc + 0x254)) {
        case 0: {
            char* cameraTransition = *(char**)(lbl_8053AB10 + 0x30);
            if (*(u8*)(cameraTransition + 0x284) == 0) {
                *(u8*)(cameraTransition + 0x284) = 1;
                *(f32*)(cameraTransition + 0x28c) = 0.05f;
            }
            char* camera = *(char**)(lbl_8053AB10 + 0x24);
            f32 focusX;
            f32 focusY;
            focusY = *(f32*)(wrtc + 0x10) - 20.0f;
            focusX = *(f32*)(wrtc + 0xc);
            if (*(u8*)(camera + 0x7f5) == 0) {
                *(u8*)(camera + 0x7f4) = 1;
                *(s32*)(camera + 0x7f8) = 4;
                *(f32*)(camera + 0x7fc) = focusX;
                *(f32*)(camera + 0x800) = focusY;
                *(f32*)(camera + 0x804) = 0.0f;
                *(u8*)(camera + 0x7f6) = 0;
            }
            if (*(u8*)(wrtc + 0x2ac) >= 0x18) {
                fn_801F6884(GetActorPool());
                Sound_StartBgm(gSoundMgr, 0x1000004, 0, 0);
                *(s32*)(wrtc + 0x234) = 0;
                *(u8*)(wrtc + 0x254) += 1;
            }
            break;
        }
        case 1:
            *(s32*)(wrtc + 0x234) += 1;
            if (*(s32*)(wrtc + 0x234) > 100) {
                *(s32*)(wrtc + 0x27c) = 1;
                *(s32*)(wrtc + 0x230) = 2;
                u32* randomSeed = (u32*)((char*)lbl_8053AAF8 + GAME_RNG_SEED);
                *randomSeed = *randomSeed * 0x19660d + 0x3c6ef35f;
                u32 sampleBits = (*randomSeed >> 9) | 0x3f800000;
                *(s32*)(wrtc + 0x234) = (s32)(100.0f * (*(f32*)&sampleBits - 1.0f)) + 200;
            }
            break;
        }
        break;
    case 2:
        fn_800FC984(wrtc);
        break;
    case 3:
        fn_800FC4A8(wrtc);
        break;
    case 4:
        fn_800FC128(wrtc);
        break;
    case 5:
        fn_800FBD90(wrtc);
        break;
    case 6:
        fn_800FBA14(wrtc);
        break;
    case 7:
        fn_800FB32C(wrtc);
        break;
    case 8:
        fn_801F3D94(wrtc, 1);
        if (*(u32*)(wrtc + 0x268) != 0) {
            *(u32*)(wrtc + 0x268) += 0x2000;
            if (*(u32*)(wrtc + 0x268) > 0x20000) {
                *(u32*)(wrtc + 0x268) = 0;
            }
        }
        if (*(s32*)(wrtc + 0x234) == 0x3c) {
            *(s32*)(wrtc + 0x27c) = 0;
        }
        if (*(s32*)(wrtc + 0x234) == 100) {
            *(s32*)(wrtc + 0x27c) = 2;
            Actor_PlaySound(wrtc, 0x4002a, 0);
        }
        if (*(s32*)(wrtc + 0x234) > 0x96) {
            *(f32*)(wrtc + 0x14) = 0.0f;
            *(u32*)(wrtc + 0x238) |= 1;
            *(u32*)(wrtc + 0x238) |= 4;
            *(s32*)(wrtc + 0xb0) = 4;
            *(f32*)(wrtc + 0x3c) = 0.0f;
            *(f32*)(wrtc + 0x40) = 0.0f;
            *(f32*)(wrtc + 0x44) = 10.0f;
            *(s32*)(wrtc + 0x230) = 6;
            *(s32*)(wrtc + 0x268) = 1;
            *(s32*)(wrtc + 0x264) = 0;
            if (!(*(u32*)(wrtc + 0x238) & 8)) {
                f32 healthFraction = (f32)*(s32*)(wrtc + 0x108) / 480.0f;
                if (healthFraction < 0.4f) {
                    *(u8*)(wrtc + 0x257) = 3;
                } else {
                    *(u8*)(wrtc + 0x257) = 2;
                }
            }
            Actor_PlaySound(wrtc, 0x4002b, 0);
        } else {
            *(f32*)(wrtc + 0x44) -= 0.2f;
            *(f32*)(wrtc + 0x14) += *(f32*)(wrtc + 0x44);
            if (*(f32*)(wrtc + 0x14) <= 0.0f) {
                *(f32*)(wrtc + 0x14) = 0.0f;
                *(f32*)(wrtc + 0x44) = 0.0f;
            }
            *(s32*)(wrtc + 0x234) += 1;
        }
        break;
    case 9:
        WrtcUpdateState9((u8*)wrtc);
        break;
    }
    *(s32*)(wrtc + 0x258) += 1;
    *(u8*)(wrtc + 0x2ac) = 0;
    fn_8030C210(*(void**)(lbl_8053AB10 + 0x24), wrtc + 0xc);
    char* camera = *(char**)(lbl_8053AB10 + 0x24);
    if (*(u8*)(camera + 0x179) == 0) {
        *(u8*)(camera + 0x178) = 1;
    }
    fn_800F802C(wrtc + 0x290);
    fn_800FA6B0(wrtc);
}

extern "C" s32 fn_801F3D94(void* this_, s32 a);
extern "C" u8 fn_801F2FAC(void* this_);
extern "C" void SpawnParticleEffect(s32 id, void* p, f32 f, s32 a, s32 b, s32 c, s32 d, s32 e, s32 g);
extern "C" void WrtcUpdateState9(u8* wrtc) {
    // Update motion and hit bounds until WRTC jumps back to state 6 after 280 frames.
    *(f32*)(wrtc + 0x44) -= 0.3f;
    *(JGeometry::TVec3<f32>*)(wrtc + 0xc) += *(JGeometry::TVec3<f32>*)(wrtc + 0x3c);
    if (*(f32*)(wrtc + 0x14) <= 0.0f) {
        *(f32*)(wrtc + 0x14) = 0.0f;
        *(f32*)(wrtc + 0x44) = 0.0f;
    }
    if (*(u8*)(wrtc + 0x256) != 0) {
        *(u8*)(wrtc + 0x256) -= 1;
    }
    if (*(u8*)(wrtc + 0x278) == 3 || *(u8*)(wrtc + 0x278) == 6) {
        *(s32*)(wrtc + 0xb0) = 0x10;
    } else {
        *(s32*)(wrtc + 0xb0) = 4;
    }
    f32 scale = *(f32*)(wrtc + 0x26c);
    f32 minX = -26.0f * scale;
    f32 minY = -50.0f * scale;
    f32 maxX = 26.0f * scale;
    *(f32*)(wrtc + 0x60) = minX;
    *(f32*)(wrtc + 0x64) = minY;
    *(f32*)(wrtc + 0x68) = maxX;
    *(f32*)(wrtc + 0x6c) = 0.0f;
    *(f32*)(wrtc + 0x80) = minX;
    *(f32*)(wrtc + 0x84) = minY;
    *(f32*)(wrtc + 0x88) = maxX;
    *(f32*)(wrtc + 0x8c) = 0.0f;
    if ((u32)*(s32*)(wrtc + 0x268) != 0) {
        *(s32*)(wrtc + 0x268) += 0x2000;
        if ((u32)*(s32*)(wrtc + 0x268) > 0x10000) {
            *(s32*)(wrtc + 0x268) = 0;
        }
    }
    *(s32*)(wrtc + 0x264) += 1;
    if (fn_801F3D94(wrtc, 1) == 1) {
        return;
    }
    if (*(s32*)(wrtc + 0x264) >= 0x118) {
        *(s32*)(wrtc + 0x264) = 0;
        *(s32*)(wrtc + 0x238) |= 1;
        *(s32*)(wrtc + 0x238) |= 4;
        *(s32*)(wrtc + 0xb0) = 4;
        *(f32*)(wrtc + 0x3c) = 0.0f;
        *(f32*)(wrtc + 0x40) = 0.0f;
        *(f32*)(wrtc + 0x44) = 10.0f;
        *(s32*)(wrtc + 0x230) = 6;
        *(s32*)(wrtc + 0x268) = 1;
        *(s32*)(wrtc + 0x264) = 0;
        if (!(*(s32*)(wrtc + 0x238) & 8)) {
            f32 healthRatio = (f32)*(s32*)(wrtc + 0x108) / 480.0f;
            if (healthRatio < 0.4f) {
                *(u8*)(wrtc + 0x257) = 3;
            } else {
                *(u8*)(wrtc + 0x257) = 2;
            }
        }
        Actor_PlaySound(wrtc, 0x4002b, 0);
        return;
    }
    if (fn_801F2FAC(wrtc) != 0) {
        *(s32*)(wrtc + 0xd8) = 0x14;
        *(s32*)(wrtc + 0xdc) = 0x14;
        *(f32*)(wrtc + 0x3c) = 0.0f;
        *(f32*)(wrtc + 0x40) = 0.0f;
        *(f32*)(wrtc + 0x44) = 0.0f;
        *(s32*)(wrtc + 0x268) = 1;
        Actor_PlaySound(wrtc, 0x40005, 0);
        SpawnParticleEffect(*(s32*)(wrtc + 4), wrtc + 0xc, 1.0f, 0x4eb, 0, 0, 0, 0, 1);
        SpawnParticleEffect(*(s32*)(wrtc + 4), wrtc + 0xc, 1.0f, 0x4ec, 0, 0, 0, 0, 1);
        if (*(s32*)(wrtc + 0x108) <= 10) {
            ((ActorVT*)wrtc)->slot9();
        }
    }
}

static inline f32 WRTC_velocityDot(WrtcVec* v, const JGeometry::TVec3<f32>& n) {
    f32 d = v->x * n.x + v->y * n.y;
    return d + v->z * n.z;
}

// Apply gravity to the Wart part, trigger landing effects, and reflect its velocity off walls.
extern "C" void fn_800FB32C(void* part) {
    u8* partBytes = (u8*)part;
    BossWartPart* wartPart = (BossWartPart*)part;
    JGeometry::TVec3f* position = (JGeometry::TVec3f*)&wartPart->mPosition;
    JGeometry::TVec3f* velocity = (JGeometry::TVec3f*)&wartPart->mVelocity;
    JGeometry::TVec3f wallNormal;

    fn_800FA1A4(part);
    if (partBytes[0x256] != 0) {
        partBytes[0x256] = partBytes[0x256] - 1;
    }
    if (partBytes[0x278] == 3 || partBytes[0x278] == 6) {
        *(s32*)(partBytes + 0xb0) = 0x10;
    } else {
        *(s32*)(partBytes + 0xb0) = 4;
    }
    if (fn_801F3D94(part, 1) == 1) {
        return;
    }
    if (*(u32*)(partBytes + 0x268) != 0) {
        *(u32*)(partBytes + 0x268) += 0x800;
        if (*(u32*)(partBytes + 0x268) < 0x8000) {
            return;
        }
        if (*(u32*)(partBytes + 0x268) > 0x10000) {
            *(u32*)(partBytes + 0x268) = 0;
        }
    }

    velocity->z = velocity->z - lbl_8053C080;
    position->add(*(JGeometry::TVec3f*)velocity);

    if (position->z <= lbl_8053BFAC) {
        if (partBytes[0x257] == 0) {
            BossWart_Hop(part, 0);
            Actor_PlaySound(part, 0x4002C, 0);
            JGeometry::TVec3f impactPosition;
            impactPosition = *position;
            s32 roomIndex = *(s32*)(partBytes + 4);
            *(f32*)(partBytes + 0x290) = impactPosition.x;
            *(f32*)(partBytes + 0x294) = impactPosition.y;
            *(f32*)(partBytes + 0x298) = impactPosition.z;
            *(u8*)(partBytes + 0x29c) = 1;
            *(f32*)(partBytes + 0x2a0) = lbl_8053BFAC;
            *(s16*)(partBytes + 0x2a4) = 0;
            partBytes[0x2a6] = 0;
            partBytes[0x29d] = 0;

            f32 impactScale;
            switch (partBytes[0x29d]) {
            case 0:
                impactScale = lbl_8053BFC0;
                break;
            case 1:
                impactScale = lbl_8053BFC4;
                break;
            case 2:
                impactScale = lbl_8053BFC8;
                break;
            default:
                impactScale = lbl_8053BFC0;
                break;
            }
            if (roomIndex < 8) {
                fn_802F601C(*(void**)(lbl_8053AB10 + 0x20), partBytes + 0x290, 2, 0, impactScale, lbl_8053BFCC);
            }
            AreaManager_ShakeRoom(GetAreaManager(), *(s32*)(partBytes + 4), 0, lbl_8053BFF4, lbl_8053BFAC);
            fn_80134DE4(lbl_8053AAF8, 2, 0);
            SpawnParticleEffect(*(s32*)(partBytes + 4), partBytes + 0xc, lbl_8053BFCC, 0x4e6, 0, 0, 0, 0, 1);
            SpawnParticleEffect(*(s32*)(partBytes + 4), partBytes + 0xc, lbl_8053BFCC, 0x4e7, 0, 0, 0, 0, 1);
            SpawnParticleEffect(*(s32*)(partBytes + 4), partBytes + 0xc, lbl_8053BFCC, 0x4e8, 0, 0, 0, 0, 1);
            SpawnParticleEffect(*(s32*)(partBytes + 4), partBytes + 0xc, lbl_8053BFCC, 0x4e9, 0, 0, 0, 0, 1);
        } else {
            if (partBytes[0x257] == 4) {
                BossWart_Hop(part, 1);
            } else {
                BossWart_Hop(part, 0);
            }
            SpawnParticleEffect(*(s32*)(partBytes + 4), partBytes + 0xc, lbl_8053BFCC, 0x4ed, 0, 0, 0, 0, 1);
        }
        position->z = lbl_8053BFAC;
    }

    if (fn_801F2618(part, &wallNormal, 0)) {
        WrtcVec* reflected = (WrtcVec*)(partBytes + 0x3c);
        f32 normalSpeed = WRTC_velocityDot(reflected, wallNormal);
        f32 reflectionScale = lbl_8053BFF0 * normalSpeed;
        reflected->x -= reflectionScale * wallNormal.x;
        reflected->y -= reflectionScale * wallNormal.y;
        reflected->z -= reflectionScale * wallNormal.z;
        f32 heading = JMath::atanTable_.atan2_(reflected->x, reflected->y);
        heading *= lbl_8053C050;
        *(s16*)(partBytes + 0x262) = (s16)heading;
    }
    if (velocity->z > lbl_8053BFAC) {
        *(u32*)(partBytes + (s32)0x238) |= 1;
    } else {
        *(u32*)(partBytes + 0x238) &= ~1;
    }
}

#pragma opt_propagation off
// Starts one of the boss's hops: it faces a player within 50 units, otherwise (with arms,
// and a player within 70) its nearer arm, otherwise turns by a random amount; then it
// takes off along that heading and its hit box is resized to its scale.
extern "C" void BossWart_Hop(void* this_, s32 hop) {
    BossWart* boss = (BossWart*)this_;
    u16 angle = 0;
    f32 distance = lbl_8053BFAC;
    s32 quadrant = 0;
    s32 player = 0;
    Actor_FindNearestPlayer(this_, boss->mRoomHandle, (s16*)&angle, &quadrant, &distance, &player, 0, 0);
    if (player != -1 && distance < lbl_8053C048) {
        boss->mHeading = angle;
    } else {
        if ((boss->mFlags & BOSS_WART_HAS_ARMS) == 0) {
            distance = lbl_8053BFD4;
        } else {
            u8* armA = (u8*)ActorPool_GetByHandle(GetActorPool(), boss->mArmHandles[0]);
            u8* armB = (u8*)ActorPool_GetByHandle(GetActorPool(), boss->mArmHandles[1]);
            JGeometry::TVec3f toB;
            JGeometry::TVec3f toA;
            toA = *(JGeometry::TVec3f*)&boss->mPosition;
            toB = *(JGeometry::TVec3f*)&boss->mPosition;
            toA -= *(JGeometry::TVec3f*)(armA + 0xc);
            toB -= *(JGeometry::TVec3f*)(armB + 0xc);
            f32 lenA = toA.length();
            if (lenA < toB.length()) {
                f32 radians = JMath::atanTable_.atan2_(-toA.x, -toA.y);
                radians *= lbl_8053C050;
                angle = (s32)radians;
            } else {
                f32 radians = JMath::atanTable_.atan2_(-toB.x, -toB.y);
                radians *= lbl_8053C050;
                angle = (s32)radians;
            }
        }
        if (distance < lbl_8053C084) {
            boss->mHeading = angle;
        } else {
            f32 one;
            f32 random;
            f32 range;
            u32* rng = (u32*)((u8*)lbl_8053AAF8 + GAME_RNG_SEED);
            one = lbl_8053BFCC;
            range = lbl_8053C088;
            *rng = *rng * 0x19660d + 0x3c6ef35f;
            union { u32 u; f32 f; } value;
            value.u = (*rng >> 9) | 0x3f800000;
            random = value.f;
            one = random - one;
            boss->mHeading += (s16)(0x2000 - (s32)(range * one));
        }
    }
    boss->mVelocity.x = lbl_8053BFE8 * sincosTable___5JMath[((boss->mHeading >> 5) & 0x7ff) * 2];
    boss->mVelocity.y = lbl_8053BFE8 * sincosTable___5JMath[((boss->mHeading >> 5) & 0x7ff) * 2 + 1];
    if (hop == BOSS_WART_BIG_HOP) {
        boss->mVelocity.z = lbl_8053BFA8;
        boss->mHopCount = 0;
        Actor_PlaySound(this_, 0x4002b, 0);
    } else {
        boss->mVelocity.z = lbl_8053BFF4;
        boss->mHopCount++;
        Actor_PlaySound(this_, 0x400ca, 0);
    }
    boss->mFlags |= BOSS_WART_HOPPING;
    boss->mFlags &= ~BOSS_WART_FLAG_10;
    f32 scale = 1.4f * boss->mScale;
    f32 left = -26.0f * scale;
    f32 top = -50.0f * scale;
    f32 right = 26.0f * scale;
    boss->mHitBox[0] = left;
    boss->mHitBox[1] = top;
    boss->mHitBox[2] = right;
    boss->mHitBox[3] = 0.0f;
    boss->mState = BOSS_WART_STATE_HOP;
    boss->mFlashTimer = 1;
    boss->field_264 = 0;
}
#pragma opt_propagation reset
extern "C" s32 fn_801F3D94(void* p, s32 x);
extern "C" void BossWart_Hop(void* p, s32 x);
extern f32 lbl_8053BFE0;
extern f32 lbl_8053C008;
extern f32 lbl_8053C018;
extern "C" void fn_800FBA14(char* this_) {
    u8* p = (u8*)this_;
    JGeometry::TVec3f* pos = (JGeometry::TVec3f*)(p + 0xc);
    JGeometry::TVec3f* vel = (JGeometry::TVec3f*)(p + 0x3c);
    u16 ang;
    f32 f;
    s32 n2;
    s32 n1;

    if (fn_801F3D94(this_, 1) == 1) {
        f32 z = lbl_8053BFAC;
        vel->set(z, z, lbl_8053BFFC);
        return;
    }
    if (*(u32*)(p + 0x268) != 0) {
        *(u32*)(p + 0x268) += 0x800;
        if (*(u32*)(p + 0x268) < 0x8000) {
            return;
        }
        if (*(u32*)(p + 0x268) > 0x10000) {
            *(u32*)(p + 0x268) = 0;
        }
    }
    ang = 0;
    f = lbl_8053BFAC;
    n2 = 0;
    n1 = 0;
    Actor_FindNearestPlayer(this_, *(void**)(p + 0x198), (s16*)&ang, &n2, &f, &n1, 0, 0);
    if (vel->z > lbl_8053C008) {
        if (n1 >= 0) {
            pos->x += *(f32*)((u8*)sincosTable___5JMath + ((ang >> 2) & 0x3ff8));
            pos->y += *(f32*)((u8*)sincosTable___5JMath + ((ang >> 2) & 0x3ff8) + 4);
        }
    } else {
        *(u32*)(p + 0x238) &= ~1;
        *(u32*)(p + 0x238) |= 0x10;
    }

    f32 zero = lbl_8053BFAC;
    vel->z = vel->z - lbl_8053BFE0;
    pos->add(*vel);

    if (pos->z <= zero) {
        if (*(u32*)(p + 0x238) & 8) {
            p[0x257] = 0;
            BossWart_Hop(this_, 0);
        } else {
            u8 k = p[0x257];
            vel->set((f32)k, lbl_8053C018 * (f32)k, zero);
            pos->z = zero;
            *(s32*)(p + 0x230) = 5;
            *(s32*)(p + 0x234) = 0x19;
        }
        JGeometry::TVec3f tmp = *pos;
        s32 room = *(s32*)(p + 4);
        ((JGeometry::TVec3f*)(p + 0x290))->set(tmp.x, tmp.y, tmp.z);
        *(u8*)(p + 0x29c) = 1;
        *(f32*)(p + 0x2a0) = lbl_8053BFAC;
        *(s16*)(p + 0x2a4) = 0;
        p[0x2a6] = 0;
        p[0x29d] = 1;

        f32 scale;
        switch (p[0x29d]) {
        case 0:
            scale = lbl_8053BFC0;
            break;
        case 1:
            scale = lbl_8053BFC4;
            break;
        case 2:
            scale = lbl_8053BFC8;
            break;
        default:
            scale = lbl_8053BFC0;
            break;
        }
        if (room < 8) {
            fn_802F601C(*(void**)(lbl_8053AB10 + 0x20), p + 0x290, 2, 0, scale, lbl_8053BFCC);
        }
        AreaManager_ShakeRoom(GetAreaManager(), *(s32*)(p + 4), 0, lbl_8053BFA8, lbl_8053BFAC);
        Actor_PlaySound(this_, 0x4002C, 0);
        fn_80134DE4(lbl_8053AAF8, 2, 0);
        SpawnParticleEffect(*(s32*)(p + 4), p + 0xc, lbl_8053BFCC, 0x4e6, 0, 0, 0, 0, 1);
        SpawnParticleEffect(*(s32*)(p + 4), p + 0xc, lbl_8053BFCC, 0x4e7, 0, 0, 0, 0, 1);
        SpawnParticleEffect(*(s32*)(p + 4), p + 0xc, lbl_8053BFCC, 0x4e8, 0, 0, 0, 0, 1);
        SpawnParticleEffect(*(s32*)(p + 4), p + 0xc, lbl_8053BFCC, 0x4e9, 0, 0, 0, 0, 1);
    }
}

extern const f32 lbl_8053C07C;
// Updates Wart's bounce, reflecting its velocity off walls and advancing to the next phase after a hit or timeout.
extern "C" void fn_800FBD90(void* actor) {
    BossWart* boss = (BossWart*)actor;
    char* bossBytes = (char*)actor;
    if (*(u8*)(bossBytes + 0x256) != 0) --*(u8*)(bossBytes + 0x256);
    if (*(u8*)(bossBytes + 0x278) == 3 || *(u8*)(bossBytes + 0x278) == 6) {
        *(s32*)(bossBytes + 0xb0) = 0x10;
    } else {
        *(s32*)(bossBytes + 0xb0) = 4;
    }
    fn_800FA1A4(bossBytes);
    --boss->mTimer;
    if (boss->mTimer >= 0) {
        f32 scale = lbl_8053C08C * *(f32*)(bossBytes + 0x26c);
        *(f32*)(bossBytes + 0x60) = lbl_8053C054 * scale;
        *(f32*)(bossBytes + 0x64) = lbl_8053C058 * scale;
        *(f32*)(bossBytes + 0x68) = lbl_8053C05C * scale;
        *(f32*)(bossBytes + 0x6c) = lbl_8053BFAC;
        return;
    }
    boss->mFlags &= ~0x10;
    f32 scale = *(f32*)(bossBytes + 0x26c);
    f32 boxLeft = lbl_8053C054 * scale;
    f32 boxTop = lbl_8053C058 * scale;
    f32 boxRight = lbl_8053C05C * scale;
    *(f32*)(bossBytes + 0x60) = boxLeft;
    *(f32*)(bossBytes + 0x64) = boxTop;
    *(f32*)(bossBytes + 0x68) = boxRight;
    *(f32*)(bossBytes + 0x6c) = lbl_8053BFAC;
    *(f32*)(bossBytes + 0x80) = boxLeft;
    *(f32*)(bossBytes + 0x84) = boxTop;
    *(f32*)(bossBytes + 0x88) = boxRight;
    *(f32*)(bossBytes + 0x8c) = lbl_8053BFAC;
    if (fn_801F2FAC(bossBytes)) {
        *(s32*)(bossBytes + 0xd8) = 10;
        *(s32*)(bossBytes + 0xdc) = 10;
        boss->mState = 9;
        boss->mFlags |= 1;
        boss->mFlags &= ~4;
        boss->mVelocity.x = lbl_8053BFAC;
        boss->mVelocity.y = lbl_8053BFAC;
        boss->mVelocity.z = lbl_8053BFF4;
        *(s32*)(bossBytes + 0x268) = 0;
        *(s32*)(bossBytes + 0x264) = 0;
        f32 scale = *(f32*)(bossBytes + 0x26c);
        *(f32*)(bossBytes + 0x60) = lbl_8053C054 * scale;
        *(f32*)(bossBytes + 0x64) = lbl_8053C058 * scale;
        *(f32*)(bossBytes + 0x68) = lbl_8053C05C * scale;
        *(f32*)(bossBytes + 0x6c) = lbl_8053BFAC;
        Actor_PlaySound(bossBytes, 0x40005, 0);
        if (*(s32*)(bossBytes + 0x108) <= 10) ((ActorVT*)bossBytes)->slot9();
        return;
    }
    fn_801F3D94(bossBytes, 1);
    if (*(s32*)(bossBytes + 0x264) != 0) {
        if (*(u32*)(bossBytes + 0x268) != 0) {
            *(u32*)(bossBytes + 0x268) += 0x2000;
            if (*(u32*)(bossBytes + 0x268) > 0x10000) *(u32*)(bossBytes + 0x268) = 0;
        }
        ++*(s32*)(bossBytes + 0x264);
        if (*(s32*)(bossBytes + 0x264) == 0x118) {
            *(s32*)(bossBytes + 0x264) = 0;
            boss->mFlags |= 1;
            boss->mFlags |= 4;
            *(s32*)(bossBytes + 0xb0) = 4;
            boss->mVelocity.x = lbl_8053BFAC;
            boss->mVelocity.y = lbl_8053BFAC;
            boss->mVelocity.z = 10.0f;
            boss->mState = 6;
            *(s32*)(bossBytes + 0x268) = 1;
            *(s32*)(bossBytes + 0x264) = 0;
            if (!(boss->mFlags & BOSS_WART_HAS_ARMS)) {
                f32 healthFraction = (f32)*(s32*)(bossBytes + 0x108) / lbl_8053C07C;
                if (healthFraction < lbl_8053BFC4) *(u8*)(bossBytes + 0x257) = 3;
                else *(u8*)(bossBytes + 0x257) = 2;
            }
            Actor_PlaySound(bossBytes, 0x4002b, 0);
        }
    } else {
        *(JGeometry::TVec3<f32>*)(bossBytes + 0xc) += *(JGeometry::TVec3<f32>*)(bossBytes + 0x3c);
        Actor_PlaySound(bossBytes, 0x4002e, 0);
        JGeometry::TVec3<f32> normal;
        if (fn_801F2618(bossBytes, &normal, 0)) {
            WrtcVec* vel = (WrtcVec*)(bossBytes + 0x3c);
            f32 dot = WRTC_velocityDot(vel, normal);
            f32 reflectionScale = lbl_8053BFF0 * dot;
            vel->x -= reflectionScale * normal.x;
            vel->y -= reflectionScale * normal.y;
            vel->z -= reflectionScale * normal.z;
            Actor_PlaySound(bossBytes, 0x4002d, 0);
        }
    }
}

extern "C" void fn_800FC128(void* this_) {
    char* self = (char*)this_;
    if (wrtcStartIdle(this_)) {
        *(s16*)(self + 0x284) = 0;
        *(s16*)(self + 0x286) = 0;
        JGeometry::TVec3<f32> zero(0.0f, 0.0f, 0.0f);
        char* a = (char*)ActorPool_GetByHandle(GetActorPool(), *(u32*)(self + 0x288));
        char* b = (char*)ActorPool_GetByHandle(GetActorPool(), *(u32*)(self + 0x28c));
        *(JGeometry::TVec3<f32>*)(a + 0x3c) = zero;
        *(JGeometry::TVec3<f32>*)(b + 0x3c) = zero;
        return;
    }
    if (*(u8*)(self + 0x256) != 0) {
        --*(u8*)(self + 0x256);
    }
    if (*(u8*)(self + 0x278) == 3 || *(u8*)(self + 0x278) == 6) {
        *(s32*)(self + 0xb0) = 0x10;
    } else {
        *(s32*)(self + 0xb0) = 4;
    }
    if (wrtcStepFlash(this_) == 1) {
        fn_801F3D94(this_, 1);
        return;
    }
    if (*(s32*)(self + 0x234) >= 100) {
        *(u16*)(self + 0x2b2) += 0x400;
        *(u16*)(self + 0x2b4) -= 0x400;
    }
    if (*(s32*)(self + 0x234) == 20) {
        *(s32*)(self + 0x27c) = 0;
    }
    if (*(u16*)(self + 0x2b2) == 0x4000 || *(u16*)(self + 0x2b2) == 0xc000) {
        Actor_PlaySound(this_, 0x400cb, 0);
    }
    if (*(s16*)(self + 0x284) > 0) {
        --*(s16*)(self + 0x284);
    }
    if (*(s16*)(self + 0x286) > 0) {
        --*(s16*)(self + 0x286);
    }
    if (*(s16*)(self + 0x284) < 50 && *(u16*)(self + 0x2b2) > 0x3000 && *(u16*)(self + 0x2b2) < 0x5000) {
        *(s16*)(self + 0x284) = 0;
    }
    if (*(s16*)(self + 0x286) < 50 && *(u16*)(self + 0x2b4) > 0x3000 && *(u16*)(self + 0x2b4) < 0x5000) {
        *(s16*)(self + 0x286) = 0;
    }
    ++*(s32*)(self + 0x234);
    if (*(s16*)(self + 0x284) == 0 && *(s16*)(self + 0x286) == 0) {
        *(s32*)(self + 0x27c) = 1;
        *(s32*)(self + 0x230) = 2;
        *(s32*)(self + 0x234) = (s32)(300.0f + (f32)(s32)(100.0f * WRTC_randomUnit()));
    }
    *(u16*)(self + 0x260) += 0x200;
    *(f32*)(self + 0x14) = 5.0f * sincosTable___5JMath[(((u32)*(u16*)(self + 0x260) >> 5) & 0x7ff) * 2] + *(f32*)(self + 0x25c);
    *(u16*)(self + 0x262) += 0xb0;
    *(f32*)(self + 0xc) = 100.0f * sincosTable___5JMath[(((u32)*(u16*)(self + 0x262) >> 5) & 0x7ff) * 2] + *(f32*)(self + 0x23c);
    *(f32*)(self + 0x10) = 50.0f * sincosTable___5JMath[(((u32)*(u16*)(self + 0x262) >> 5) & 0x7ff) * 2 + 1] + *(f32*)(self + 0x240) - 50.0f;
    fn_801F3D94(this_, 1);
}

// Updates the WRTC's spinning flight pattern, including its bobbing height and timed return to state 2.
extern "C" void fn_800FC4A8(void* wrtc) {
    u8* wrtcBytes = (u8*)wrtc;
    if (wrtcStartIdle(wrtc)) {
        return;
    }
    if (wrtcBytes[0x256] != 0) {
        wrtcBytes[0x256]--;
    }
    if (wrtcBytes[0x278] == 3 || wrtcBytes[0x278] == 6) {
        *(s32*)(wrtcBytes + 0xB0) = 0x10;
    } else {
        *(s32*)(wrtcBytes + 0xB0) = 4;
    }
    if (wrtcStepFlash(wrtc) == 1) {
        fn_801F3D94(wrtc, 1);
        return;
    }
    if (*(s32*)(wrtcBytes + 0x234) > 0x12C) {
        *(u16*)(wrtcBytes + 0x2B0) += 4;
        if (*(u16*)(wrtcBytes + 0x2B0) > 0x400) {
            *(u16*)(wrtcBytes + 0x2B0) = 0x400;
        }
        *(f32*)(wrtcBytes + 0x2A8) += 0.01f;
        if (*(f32*)(wrtcBytes + 0x2A8) > 2.0f) {
            *(f32*)(wrtcBytes + 0x2A8) = 2.0f;
        }
    } else if (*(s32*)(wrtcBytes + 0x234) < 0x64) {
        *(u16*)(wrtcBytes + 0x2B0) -= 0x10;
        if (*(u16*)(wrtcBytes + 0x2B0) < 0x40) {
            *(u16*)(wrtcBytes + 0x2B0) = 0x40;
        }
        *(f32*)(wrtcBytes + 0x2A8) = *(f32*)(wrtcBytes + 0x2A8) - 0.03f;
        if (*(f32*)(wrtcBytes + 0x2A8) < 1.0f) {
            *(f32*)(wrtcBytes + 0x2A8) = 1.0f;
        }
    }
    *(u16*)(wrtcBytes + 0x2AE) += *(u16*)(wrtcBytes + 0x2B0);
    f32 spinFraction = (f32)(*(u16*)(wrtcBytes + 0x2B0) - 0x40) / 960.0f;
    *(f32*)((u8*)fn_801F1184(wrtc) + 0x48) = spinFraction;
    Actor_PlaySound(wrtc, 0x4002F, 0);
    *(s32*)(wrtcBytes + 0x234) -= 1;
    if (*(s32*)(wrtcBytes + 0x234) <= 0) {
        *(s32*)(wrtcBytes + 0x230) = 2;
        *(s32*)(wrtcBytes + 0x234) = (s32)(200.0f + (f32)(s32)(100.0f * WRTC_randomUnit()));
    }
    *(u16*)(wrtcBytes + 0x260) = *(u16*)(wrtcBytes + 0x260) + 0x200;
    *(f32*)(wrtcBytes + 0x14) = 5.0f * *(f32*)((u8*)sincosTable___5JMath + ((*(u16*)(wrtcBytes + 0x260) >> 2) & 0x3ff8)) + *(f32*)(wrtcBytes + 0x25C);
    if (*(s32*)(wrtcBytes + 0x234) == 0x15E) {
        *(s32*)(wrtcBytes + 0x264) = (s32)(3.0f * WRTC_randomUnit());
        switch (*(s32*)(wrtcBytes + 0x264)) {
        case 0:
            *(s32*)(wrtcBytes + 0x27C) = 5;
            break;
        case 1:
            *(s32*)(wrtcBytes + 0x27C) = 6;
            break;
        case 2:
            *(s32*)(wrtcBytes + 0x27C) = 4;
            break;
        case 3:
            *(s32*)(wrtcBytes + 0x27C) = 5;
            break;
        }
    }
    if (*(s32*)(wrtcBytes + 0x234) <= 0x12C && *(s32*)(wrtcBytes + 0x234) > 0xC8) {
        *(f32*)(wrtcBytes + 0x23C) = *(f32*)(wrtcBytes + 0x23C) + lbl_8049C5FC[*(s32*)(wrtcBytes + 0x264)][0];
        *(f32*)(wrtcBytes + 0x240) = *(f32*)(wrtcBytes + 0x240) + lbl_8049C5FC[*(s32*)(wrtcBytes + 0x264)][1];
    } else if (*(s32*)(wrtcBytes + 0x234) <= 0xC8 && *(s32*)(wrtcBytes + 0x234) > 0x64) {
        *(f32*)(wrtcBytes + 0x23C) = *(f32*)(wrtcBytes + 0x23C) - lbl_8049C5FC[*(s32*)(wrtcBytes + 0x264)][0];
        *(f32*)(wrtcBytes + 0x240) = *(f32*)(wrtcBytes + 0x240) - lbl_8049C5FC[*(s32*)(wrtcBytes + 0x264)][1];
        *(u16*)(wrtcBytes + 0x262) += 0xB0;
    } else {
        *(u16*)(wrtcBytes + 0x262) += 0xB0;
    }
    *(f32*)(wrtcBytes + 0xC) = 100.0f * *(f32*)((u8*)sincosTable___5JMath + ((*(u16*)(wrtcBytes + 0x262) >> 2) & 0x3ff8)) + *(f32*)(wrtcBytes + 0x23C);
    *(f32*)(wrtcBytes + 0x10) = 50.0f * *(f32*)((u8*)sincosTable___5JMath + ((*(u16*)(wrtcBytes + 0x262) >> 2) & 0x3ff8) + 4) + *(f32*)(wrtcBytes + 0x240) - 50.0f;
    fn_801F3D94(wrtc, 1);
    if (*(s32*)(wrtcBytes + 0x234) == 0x244) {
        *(s32*)(wrtcBytes + 0x27C) = 0;
    } else if (*(s32*)(wrtcBytes + 0x234) == 0x32) {
        *(s32*)(wrtcBytes + 0x27C) = 1;
    }
}

extern f32 lbl_8053C094;
#pragma opt_propagation reset
/* WRTC circling state: counts down the hurt timer, spins and bobs along an ellipse
 * (100 x 50 px) around its anchor, and when the state timer runs out either starts the
 * attack (state 4, with random 400..499 frame timers) or rests (state 3 for 600 frames). */
extern "C" void fn_800FC984(void* this_) {
    u8* self = (u8*)this_;
    if (wrtcStartIdle(this_)) {
        return;
    }
    if (self[0x256] != 0) {
        self[0x256]--;
    }
    if (self[0x278] == 3 || self[0x278] == 6) {
        *(s32*)(self + 0xb0) = 0x10;
    } else {
        *(s32*)(self + 0xb0) = 4;
    }
    fn_800FA1A4(this_);
    if (wrtcStepFlash(this_) == 1) {
        fn_801F3D94(this_, 1);
        return;
    }
    *(u16*)(self + 0x2b0) = 0x40;
    *(u16*)(self + 0x2ae) += *(u16*)(self + 0x2b0);
    *(f32*)(self + 0x2a8) = 1.0f;
    void* model = fn_801F1184(this_);
    *(f32*)((u8*)model + 0x48) = lbl_8053BFAC;
    Actor_PlaySound(this_, 0x4002f, 0);
    *(s32*)(self + 0x234) -= 1;
    if (*(s32*)(self + 0x234) <= 0) {
        if ((*(u32*)(self + 0x238) & 8) && self[0x2ac] <= 0xc) {
            *(s32*)(self + 0x230) = 4;
            *(s32*)(self + 0x234) = 0;
            *(s16*)(self + 0x284) = (s16)(400.0f + (f32)(s32)(100.0f * WRTC_randomUnit()));
            *(s16*)(self + 0x286) = (s16)(400.0f + (f32)(s32)(100.0f * WRTC_randomUnit()));
            *(s16*)(self + 0x2b2) = 0x3000;
            *(s16*)(self + 0x2b4) = 0x5000;
        } else {
            *(s32*)(self + 0x230) = 3;
            *(s32*)(self + 0x234) = 600;
        }
    }
    /* centre of the ellipse = anchor */
    *(f32*)(self + 0x23c) = *(f32*)(self + 0x248);
    *(f32*)(self + 0x240) = *(f32*)(self + 0x24c);
    *(f32*)(self + 0x244) = *(f32*)(self + 0x250);
    /* bob height (z), then x = sin, y = cos around the centre */
    *(u16*)(self + 0x260) += 0x200;
    *(f32*)(self + 0x14) = 5.0f * sincosTable___5JMath[(((u32)*(u16*)(self + 0x260) >> 5) & 0x7ff) * 2] + *(f32*)(self + 0x25c);
    *(u16*)(self + 0x262) += 0xb0;
    *(f32*)(self + 0xc) = 100.0f * sincosTable___5JMath[(((u32)*(u16*)(self + 0x262) >> 5) & 0x7ff) * 2] + *(f32*)(self + 0x23c);
    *(f32*)(self + 0x10) = 50.0f * sincosTable___5JMath[(((u32)*(u16*)(self + 0x262) >> 5) & 0x7ff) * 2 + 1] + *(f32*)(self + 0x240) - 50.0f;
    fn_801F3D94(this_, 1);
}
#pragma opt_propagation reset
extern "C" void BossWart_UpdateIntro(void* actor) {
    // Wait for the players, then raise Wart into his hovering fight position.
    BossWart* wart = (BossWart*)actor;
    s16 angle = 0;
    f32 distance = 0.0f;
    s32 quadrant = 0;
    s32 playerIndex = 0;
    wart->mTimer = wart->mTimer + 1;
    switch (wart->mStep) {
    case 0:
        wart->field_27C = 3;
        wart->mBaseY = 0.0f;
        Actor_FindNearestPlayer(actor, wart->mRoomHandle, &angle, &quadrant, &distance, &playerIndex, 0, 0);
        if (playerIndex >= 0) {
            f32* playerPos = GetPlayerPosition(playerIndex);
            if (playerPos[1] - wart->mPosition.y < lbl_8053C0A8) {
                wart->mStep++;
                wart->mTimer = 0;
            }
        }
        break;
    case 1:
        if (fn_801F68E0(GetActorPool()) == 1) {
            wart->mStep++;
            wart->mTimer = 0;
        }
        break;
    case 2: {
        u8* fade = *(u8**)((u8*)lbl_8053AB10 + 0x30);
        if (fade[0x284] == 0) {
            fade[0x284] = 1;
            *(f32*)(fade + 0x28c) = 0.05f;
        }
        u8* camera = *(u8**)((u8*)lbl_8053AB10 + 0x24);
        f32 focusX = wart->mPosition.x;
        f32 focusY = wart->mPosition.y - lbl_8053BFF8;
        if (camera[0x7f5] == 0) {
            camera[0x7f4] = 1;
            *(s32*)(camera + 0x7f8) = 4;
            *(f32*)(camera + 0x7fc) = focusX;
            *(f32*)(camera + 0x800) = focusY;
            *(f32*)(camera + 0x804) = 0.0f;
            camera[0x7f6] = 0;
        }
        if (wart->mTimer > 200) {
            wart->field_27C = 0;
        }
        if (wart->mTimer > 350) {
            wart->mStep++;
            wart->mTimer = 0;
            Actor_PlaySound(actor, 0x40028, 0);
        }
        break;
    }
    case 3: {
        u8* fade = *(u8**)((u8*)lbl_8053AB10 + 0x30);
        if (fade[0x284] == 0) {
            fade[0x284] = 1;
            *(f32*)(fade + 0x28c) = 0.05f;
        }
        u8* camera = *(u8**)((u8*)lbl_8053AB10 + 0x24);
        f32 focusX = wart->mPosition.x;
        f32 focusY = wart->mPosition.y - lbl_8053BFF8;
        if (camera[0x7f5] == 0) {
            camera[0x7f4] = 1;
            *(s32*)(camera + 0x7f8) = 4;
            *(f32*)(camera + 0x7fc) = focusX;
            *(f32*)(camera + 0x800) = focusY;
            *(f32*)(camera + 0x804) = 0.0f;
            camera[0x7f6] = 0;
        }
        f32 height = wart->mBaseY + lbl_8053C00C;
        wart->mBaseY = height;
        if (wart->mBaseY >= 10.0f) {
            wart->mBaseY = 10.0f;
        }
        wart->mBobAngle = wart->mBobAngle + 0x200;
        wart->mPosition.z = lbl_8053BFF4 * *(f32*)((u8*)sincosTable___5JMath + ((wart->mBobAngle >> 2) & 0x3ff8)) + wart->mBaseY;
        if (wart->mTimer > 150) {
            wart->mState = BOSS_WART_STATE_FIGHT;
            wart->mStep = 0;
            wart->mTimer = 1000;
        }
        break;
    }
    }
}

#pragma opt_propagation off
extern "C" void fn_800FCF80(u8* this_) {
    f32 fVar2;
    f32 fVar1;
    f32 copy;
    f32 c;
    f32 d;
    f32 k2;
    f32 a;
    f32 b;
    copy = *(f32*)(this_ + 0xc);
    *(f32*)(this_ + 0x23c) = copy;
    copy = *(f32*)(this_ + 0x10);
    *(f32*)(this_ + 0x240) = copy;
    copy = *(f32*)(this_ + 0x14);
    *(f32*)(this_ + 0x244) = copy;
    copy = *(f32*)(this_ + 0xc);
    *(f32*)(this_ + 0x248) = copy;
    copy = *(f32*)(this_ + 0x10);
    *(f32*)(this_ + 0x24c) = copy;
    copy = *(f32*)(this_ + 0x14);
    *(f32*)(this_ + 0x250) = copy;
    *(s32*)(this_ + 0x258) = 0;
    *(s32*)(this_ + 0x230) = 0;
    *(s32*)(this_ + 0x234) = 500;
    *(u8*)(this_ + 0x254) = 0;
    *(s32*)(this_ + 0x264) = 0;
    *(u8*)(this_ + 0x255) = 0;
    *(u8*)(this_ + 0x256) = 0;
    *(u8*)(this_ + 0x2ad) = 0;
    *(s32*)(this_ + 0x268) = 0;
    *(s16*)(this_ + 0x262) = 0;
    *(f32*)(this_ + 0x270) = lbl_8053BFCC;
    *(f32*)(this_ + 0x274) = lbl_8053BFAC;
    *(f32*)(this_ + 0x26c) = lbl_8053BFCC;
    *(s16*)(this_ + 0x260) = 0;
    *(f32*)(this_ + 0x25c) = lbl_8053BFAC;
    *(s32*)(this_ + 0x238) = 0;
    *(u8*)(this_ + 0x257) = 0;
    *(s16*)(this_ + 0x284) = 0;
    *(s16*)(this_ + 0x286) = 0;
    *(s32*)(this_ + 0x98) = 2;
    fn_802D7440(GetAreaManager(), 0);
    *(u8*)(this_ + 0x196) = 1;
    if (*(u32*)(this_ + 0x90) == 1) {
        *(u32*)(this_ + 0x238) |= 8;
    }
    if (*(u32*)(this_ + 0x238) & 8) {
        *(s32*)(this_ + 0x108) = 0xf0;
    } else {
        *(s32*)(this_ + 0x108) = 0x1e0;
    }
    *(s32*)(this_ + 0xbc) = 3;
    c = lbl_8053C054;
    k2 = *(f32*)(this_ + 0x26c);
    a = c * k2;
    b = lbl_8053C058 * k2;
    c = lbl_8053C05C * k2;
    *(f32*)(this_ + 0x60) = a;
    *(f32*)(this_ + 0x64) = b;
    *(f32*)(this_ + 0x68) = c;
    *(f32*)(this_ + 0x6c) = lbl_8053BFAC;
    *(f32*)(this_ + 0x80) = a;
    *(f32*)(this_ + 0x84) = b;
    *(f32*)(this_ + 0x88) = c;
    *(f32*)(this_ + 0x8c) = lbl_8053BFAC;
    *(s32*)(this_ + 0x27c) = 0;
    Actor_PlaySound(this_, 0x40026, 0);
    *(s32*)(this_ + 0x280) = 9;
    fn_800FA6B0(this_);
    Sound_StopBgm(gSoundMgr, 0x3c);
    s32 off;
    s32 n;
    n = 0;
    off = 0;
    u32 base = *(u32*)(this_ + 0x198) & 0xffff;
    do {
        void* mgr = GetActorPool();
        Actor_CreateByID(mgr, 0x57525443, *(u32*)(this_ + 4), (f32*)(this_ + 0xc), base + off + 0x1000000, -1, -1);
        n++;
        off += 0x10000;
        *(u8*)(this_ + 0x2ac) += 1;
    } while (n < 0x18);
    if (*(u32*)(this_ + 0x238) & 8) {
        s32* slot = (s32*)this_;
        s32 cnt = 0;
        off = 0;
        do {
            void* mgr = GetActorPool();
            s32 id = Actor_CreateByID(mgr, 0x57525443, *(u32*)(this_ + 4), (f32*)(this_ + 0xc), base + off + 0x2000000, -1, -1);
            cnt++;
            slot[0x288 / 4] = id;
            off += 0x10000;
            slot++;
        } while (cnt < 2);
    }
}
#pragma opt_propagation reset
struct WRTCEff { f32 x, y, z; u8 m0C, m0D; u8 pad[2]; f32 m10; u16 m14; u8 m16; };

static inline f32 WRTC_quantize(f32 v) {
    return 0.0001f * (f32)(s32)(10000.0f * v);
}

static inline s32 WRTC_stepToward(f32* v, f32 target, f32 step) {
    *v = WRTC_quantize(*v);
    target = WRTC_quantize(target);
    if (*v > target) {
        *v -= step;
        if (*v <= target) {
            *v = target;
            return 1;
        }
    } else {
        *v += step;
        if (*v >= target) {
            *v = target;
            return 1;
        }
    }
    return 0;
}

extern "C" void fn_800F8210(WRTCEff* e, s32 n, const f32* pos, u8 kind) {
    e->x = pos[0];
    e->y = pos[1];
    e->z = pos[2];
    e->m0C = 1;
    e->m10 = 0.0f;
    e->m14 = 0;
    e->m16 = 0;
    e->m0D = kind;
    f32 s;
    switch (e->m0D) {
    case 0: s = 1.0f; break;
    case 1: s = 2.0f; break;
    case 2: s = 3.0f; break;
    default: s = 1.0f; break;
    }
    if (n < 8) {
        fn_802F601C(*(void**)(lbl_8053AB10 + 0x20), e, 2, 0, s, 4.0f);
    }
}

extern "C" s8 fn_800F82CC(f32* p1, const f32* p2, f32 step) {
    u8 n = WRTC_stepToward(&p1[0], p2[0], step);
    n += WRTC_stepToward(&p1[1], p2[1], step);
    n += WRTC_stepToward(&p1[2], p2[2], step);
    return n == 3;
}

extern "C" const f32 sincosTable___5JMath[];
extern "C" const u32 lbl_8049C648[];
extern "C" u8 lbl_80463A58[];
extern "C" void Actor_DrawSobSprite(void* a, void* p2, void* p3, void* p4, void* p5, s32 p6, u8 p7, f32 f6, f32 f7);
extern "C" void Actor_DrawTexture(void* a, void* res, f32 x, f32 y, f32 z, void* rec, s32 n);
extern "C" void* fn_804032E8(u32 fourcc, u32 id);
extern "C" void fn_800F8548(void* this_) {
    char* p = (char*)this_;
    f32 lo = 0.0f;
    f32 hi = lo;
    if (*(s32*)(p + 0x234) == 2) {
        f32 s = __fabsf(*(f32*)((u8*)sincosTable___5JMath + (((u32)(*(u16*)(p + 0x244) + 0x4000) >> 2) & 0x3ff8)));
        lo = 0.1f * s;
        hi = -0.1f * s;
    }
    u8 rec[0x3C];
    u8* idx = rec;
    *(s32*)(rec + 0x10) = -1;
    *(s32*)(rec + 0x14) = -1;
    for (u32 i = 0; (u8)i < 0x10; i += 8) {
        idx[(u8)i] = i;
        idx[(u8)(i + 1)] = i + 1;
        idx[(u8)(i + 2)] = i + 2;
        idx[(u8)(i + 3)] = i + 3;
        idx[(u8)(i + 4)] = i + 4;
        idx[(u8)(i + 5)] = i + 5;
        idx[(u8)(i + 6)] = i + 6;
        idx[(u8)(i + 7)] = i + 7;
    }
    *(s32*)(rec + 0x10) = -1;
    *(s32*)(rec + 0x14) = 0;
    *(s32*)(rec + 0x18) = 0;
    rec[0x1C] = 0;
    rec[0x1D] = 0;
    rec[0x1E] = 0;
    rec[0x1F] = 1;
    rec[0x20] = 1;
    rec[0x21] = 0;
    rec[0x22] = 0;
    rec[0x23] = 0;
    rec[0x24] = 0;
    rec[0x25] = 0;
    rec[0x26] = 1;
    *(s32*)(rec + 0x28) = 3;
    rec[0x2C] = 1;
    rec[0x2D] = 0;
    rec[0x2E] = 0;
    *(s32*)(rec + 0x30) = -1;
    *(s32*)(rec + 0x34) = 0;
    *(s32*)(rec + 0x38) = 2;
    f32 m[3][4];
    m[0][3] = 0.0f;
    m[1][3] = 0.0f;
    m[2][3] = 0.0f;
    if (*(u8*)(p + 0x248) == 2) {
        m[0][0] = 1.5f;
        m[0][1] = 0.0f;
        m[0][2] = 0.0f;
        m[1][0] = 0.0f;
        m[1][1] = 1.5f;
        m[1][2] = 0.0f;
        m[2][0] = 0.0f;
        m[2][1] = 0.0f;
        m[2][2] = 1.5f;
        *(u32*)(rec + 0x18) = (u32)m;
        Actor_DrawSobSprite(this_, lbl_80463A58, (void*)0x25, rec, 0, 0, 0, 1.0f, 1.0f);
    } else {
        m[0][1] = 0.0f;
        m[0][2] = 0.0f;
        m[0][0] = 1.0f + lo;
        m[1][0] = 0.0f;
        m[1][1] = 1.0f;
        m[1][2] = 0.0f;
        m[2][0] = 0.0f;
        m[2][1] = 0.0f;
        m[2][2] = 1.0f + hi;
        *(u32*)(rec + 0x18) = (u32)m;
        if (*(u8*)(p + 0x249) != 0) {
            *(s32*)(rec + 0x30) = 15;
        }
        void* res;
        if (*(s32*)(p + 0x234) == 2) {
            s32 n = *(s32*)(p + 0x23c);
            res = fn_804032E8(0x57415254, lbl_8049C648[(n + 1) * 2 + 1]);
        } else {
            s32 n = *(s32*)(p + 0x23c);
            res = fn_804032E8(0x57415254, lbl_8049C648[(n + 1) * 2]);
        }
        Actor_DrawTexture(this_, res, 0.0f, 0.0f, 0.0f, rec, 0);
    }
}

extern "C" s32 Actor_Spawn(void*, u32, u32, f32*, u32);
extern "C" void v07__5ActorFv(void*);
extern const f32 lbl_8053BFEC;
#pragma opt_propagation off
extern "C" void fn_800F87E4(void* this_) {
    u8* self = (u8*)this_;
    s32 id;
    if (self[0x247] == 0x14) id = 4;
    else {
        f32 one;
        f32 random;
        f32 scale;
        u32* rng = (u32*)((u8*)lbl_8053AAF8 + GAME_RNG_SEED);
        one = lbl_8053BFCC;
        scale = lbl_8053BFEC;
        *rng = *rng * 0x19660d + 0x3c6ef35f;
        union { u32 u; f32 f; } value;
        value.u = (*rng >> 9) | 0x3f800000;
        random = value.f;
        one = random - one;
        id = (u32)(scale * one) + 1;
    }
    id = Actor_Spawn(GetActorPool(), 0x52555059, *(u32*)(self + 4), (f32*)(self + 0xc), id);
    union { u32 u; f32 f; } last;
    if (id >= 0) {
        u8* actor = (u8*)ActorPool_GetByHandle(GetActorPool(), id);
        f32 z;
        f32 random;
        f32 base;
        f32 amplitude;
        f32 one;
        union { u32 u; f32 f; } rz, ry, rx;
        JGeometry::TVec3<f32> vel;
        one = lbl_8053BFCC;
        amplitude = lbl_8053BFA4;
        base = lbl_8053BFF0;
        z = lbl_8053BFA0;
        rz.u = WRTC_randomBits(lbl_8053AAF8, 0x19660d);
        ry.u = WRTC_randomBits(lbl_8053AAF8, 0x19660d);
        rx.u = WRTC_randomBits(lbl_8053AAF8, 0x19660d);
        random = rz.f;
        random = random - one;
        vel.set(base - amplitude * (rx.f - one),
                base - amplitude * (ry.f - one),
                z + z * random);
        *(JGeometry::TVec3<f32>*)(actor + 0x3c) = vel;
    }
    f32 one;
    f32 random;
    f32 scale;
    u32* rng = (u32*)((u8*)lbl_8053AAF8 + GAME_RNG_SEED);
    one = lbl_8053BFCC;
    scale = lbl_8053BFF4;
    *rng = *rng * 0x19660d + 0x3c6ef35f;
    last.u = (*rng >> 9) | 0x3f800000;
    random = last.f;
    one = random - one;
    if ((s32)(scale * one) == 3)
        Actor_CreateByID(GetActorPool(), 0x48415254, *(u32*)(self + 4), (f32*)(self + 0xc), 0, -1, -1);
    *(s32*)(self + 0x18c) = 0;
    v07__5ActorFv(self);
}
#pragma opt_propagation reset

#include "JSystem/JAudio/JASFakeMatchFSA.h"
#include "JSystem/JMath/Inline.h"

