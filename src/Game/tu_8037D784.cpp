#include "types.h"
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JGeometry/Box.h"
#define GAME_ACTOR_USE_SDK_VEC
#include "Game/Actor.h"
#include "Game/MagicJar.h"

void operator delete(void* p);
extern "C" void __dt__5ActorFv(void* this_, int how);
extern void* lbl_804AF018[];
extern f32 lbl_80543090;
extern const f32 lbl_80543094;
extern const char lbl_80475588[];
extern "C" void fn_801F06F0(void* this_, const char* name, s32 id, s32 a, s32 b, f32 s0, f32 s1);
extern "C" void fn_803075AC(u32 callerID, u32 ownerID, void* posPtr, s32 effectRef, s32 flag,
                            s32 mode, s32 targetPlayerIdx, s32 kind, s32 stackArg9, s32 stackArg10);
extern "C" void* fn_8037D784(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        *(void**)this_ = lbl_804AF018;
        __dt__5ActorFv(this_, 0);
        if (freeFlag > 0) {
            operator delete(this_);
        }
    }
    return this_;
}

extern "C" void fn_8037D7E4(void* this_) {
    f32 val = lbl_80543090;
    *(f32*)((u8*)this_ + 0x44) = val;
    *(f32*)((u8*)this_ + 0x40) = val;
    *(f32*)((u8*)this_ + 0x3c) = val;
    *(u32*)((u8*)this_ + 0x230) = 2;
}

extern "C" void fn_8037D800(u8* this_) {
    s32 st = *(s32*)(this_ + 0x234);
    if (st >= 0x100 || (st & 2) == 0) {
        if (*(u32*)(this_ + 0x90) == 0) {
            fn_801F06F0(this_, lbl_80475588, 0x5c, 0, 2, lbl_80543094, lbl_80543094);
            fn_803075AC(*(u32*)(this_ + 0x198), *(u32*)(this_ + 0x4), this_ + 0xc, 0x5c, 0, 2, -1, 0, 0, 0);
        } else {
            fn_801F06F0(this_, lbl_80475588, 0x5d, 0, 1, lbl_80543094, lbl_80543094);
            fn_803075AC(*(u32*)(this_ + 0x198), *(u32*)(this_ + 0x4), this_ + 0xc, 0x5d, 0, 2, -1, 0, 0, 0);
        }
    }
}

extern "C" u8* fn_802D6A9C(void);
extern "C" s32 fn_8023B8E4(f32* box, s32 room, f32* pt, s32 flag);
extern "C" s32 fn_8023AF14(f32* box, s32 room, f32 r, s32 flag);
extern "C" s32 fn_80236B50(s32 x);
extern "C" s32 fn_802375B0(s32 x);
extern "C" void fn_80230EB8(s32 x, s32 y);
extern "C" void fn_80237524(s32 x, s32 y);
extern "C" void fn_8030C210(void* mgr, f32* vec);
extern void* lbl_8053AAF8;
extern void* lbl_8053AB10;
extern f32 lbl_80543098;
extern f32 lbl_8054309C;
extern f32 lbl_805430A0;
extern f32 lbl_805430A4;
extern f32 lbl_805430A8;
extern f64 lbl_805430B0;

// In side-view rooms, up is -y; elsewhere height is z.
static inline u8 isSideViewRoom(s32 room) {
    u8 (*areaManager)[0x10000] = (u8 (*)[0x10000])fn_802D6A9C();
    return areaManager[1][room + 0x31df];
}

// MagicJar_Update: bounces the jar until it comes to rest, refills the magic of a player who takes it,
// and removes it when its time is up.
extern "C" void fn_8037D8F4(MagicJar* jar) {
    JGeometry::TVec2<f32> previousPos;
    JGeometry::TBox2<f32> pickupBox;
    JGeometry::TVec3<f32> groundProbe;
    JGeometry::TVec3<f32> screenPos;
    s32 touchingPlayer;
    s32 reachingPlayer;
    s32 bouncesLeft;
    previousPos.set(jar->mPos.x, jar->mPos.y);
    jar->mPos += jar->mVelocity;
    jar->mLifetime -= 1;
    if (jar->mLifetime <= 0) {
        jar->mActive = 0;
        return;
    }
    switch (jar->mState) {
    default: break;
    case MAGIC_JAR_REST: break;
    case MAGIC_JAR_RISE:
        if (isSideViewRoom(jar->mRoom) != 0) {
            jar->mVelocity.y += 0.1f;
            if (jar->mVelocity.y > 0.0f) {
                jar->mState = MAGIC_JAR_FALL;
            }
        } else {
            jar->mVelocity.z -= 0.1f;
            if (jar->mVelocity.z < 0.0f) {
                jar->mState = MAGIC_JAR_FALL;
            }
        }
        break;
    case MAGIC_JAR_FALL:
        if (isSideViewRoom(jar->mRoom) != 0) {
            jar->mVelocity.y += 0.1f;
            f32 bottom = jar->mSize == MAGIC_JAR_LARGE ? 8.0f : 4.0f;
            groundProbe.set(jar->mPos.x, jar->mPos.y + bottom, jar->mPos.z);
            if ((u8)((Actor*)jar)->v17(jar->mRoom, (f32*)&groundProbe) == 1) {
                jar->mBouncesLeft -= 1;
                bouncesLeft = jar->mBouncesLeft;
                if (bouncesLeft <= 0) {
                    jar->mVelocity.y = 0.0f;
                    jar->mState = MAGIC_JAR_REST;
                } else {
                    jar->mVelocity.y = -0.5f * (f32)bouncesLeft;
                    jar->mState = MAGIC_JAR_RISE;
                }
            }
        } else {
            jar->mVelocity.z -= 0.1f;
            if (jar->mPos.z <= 0.0f) {
                jar->mBouncesLeft -= 1;
                jar->mPos.z = 0.0f;
                bouncesLeft = jar->mBouncesLeft;
                if (bouncesLeft <= 0) {
                    jar->mVelocity.z = 0.0f;
                    jar->mState = MAGIC_JAR_REST;
                } else {
                    jar->mVelocity.z = 0.5f * (f32)bouncesLeft;
                    jar->mState = MAGIC_JAR_RISE;
                }
            }
        }
        break;
    }
    pickupBox.set(jar->mPickupBox);
    pickupBox.addPos(previousPos);
    reachingPlayer = fn_8023B8E4((f32*)&pickupBox, jar->mRoom, (f32*)&previousPos, 1);
    if (((u8*)lbl_8053AAF8)[0x7f] != 0) {
        touchingPlayer = fn_8023AF14((f32*)&pickupBox, jar->mRoom, 0.0f, 0);
        if (touchingPlayer >= 0 && (u8)fn_80236B50(touchingPlayer) != 0) {
            touchingPlayer = -1;
        }
        if (reachingPlayer >= 0 && (u8)fn_80236B50(reachingPlayer) != 0) {
            reachingPlayer = -1;
        }
    } else {
        touchingPlayer = fn_8023AF14((f32*)&pickupBox, jar->mRoom, 0.0f, 1);
    }
    if (touchingPlayer >= 0) {
        if (fn_802375B0(touchingPlayer) == MAGIC_METER_MAX) {
            fn_80230EB8(touchingPlayer, MAGIC_JAR_SOUND_METER_FULL);
        }
        if (jar->mSize == MAGIC_JAR_LARGE) fn_80237524(touchingPlayer, MAGIC_JAR_LARGE_REFILL);
        else fn_80237524(touchingPlayer, MAGIC_JAR_SMALL_REFILL);
        jar->mActive = 0;
    }
    else if (reachingPlayer >= 0) {
        if (fn_802375B0(reachingPlayer) == MAGIC_METER_MAX) {
            fn_80230EB8(reachingPlayer, MAGIC_JAR_SOUND_METER_FULL);
        }
        if (jar->mSize == MAGIC_JAR_LARGE) fn_80237524(reachingPlayer, MAGIC_JAR_LARGE_REFILL);
        else fn_80237524(reachingPlayer, MAGIC_JAR_SMALL_REFILL);
        jar->mActive = 0;
    }
    if (jar->mRoom < 8) {
        screenPos.set(jar->mPos.x, jar->mPos.y - jar->mPos.z, 0.0f);
        fn_8030C210(*(void**)((u8*)lbl_8053AB10 + 0x24), (f32*)&screenPos);
    }
}

extern "C" void fn_8037DD38(u8* this_) {
    this_[0x11c] = 0;
}

#include "types.h"
#include "Game/SinitPoolChain.h"

void operator delete(void* p);
extern "C" void __dt__5ActorFv(void* this_, int how);

extern void* lbl_804AF018[];
extern f32 lbl_80543090;
