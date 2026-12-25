#define GAME_ACTOR_USE_SDK_VEC
#include "Game/Actor.h"
#include "JSystem/JGeometry/Vec.h"
#include "Game/ItemBase.h"
#include "Game/Ry02.h"
extern "C" double sin(double);
extern "C" double cos(double);
extern "C" const f32 lbl_80541E44;
extern "C" s32 lbl_804AB810[];
extern "C" char lbl_80471A50[];
extern "C" void* lbl_8053AB10;
extern "C" void fn_802F86CC(void*, void*, void*, s32, DrawRec*, f32, f32);
extern "C" void Actor_DrawSprite(Actor*, void*, s32, DrawRec*, s32, f32, f32);
extern "C" void Actor_SyncSpriteToGba(void*, s32, void*, s32, s32, s32, s32, s32, s32, s32);
struct FsaResourceManager {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void* getResource(u32, const char*);
};


extern "C" char lbl_804AB850[];
extern "C" void ReleaseEmitter(void*);
extern "C" void __dt__5ActorFv(Actor*, s32);
extern "C" u32 getMapCellType(void*);
extern "C" float lbl_80541E40;
struct JMathSinCos { f32 sin; f32 cos; };
extern "C" const JMathSinCos sincosTable___5JMath[];
extern "C" void* lbl_8053AAF8;
extern "C" void ApproachClamped(void* v, f32 target, f32 a, f32 b);
extern "C" s32 fn_8023AF14(f32* box, u32 room, f32 z, u32 c);
extern "C" void Actor_FindNearestPlayer(Actor* p, void* h, u16* a, s32* b, f32* c, s32* d, u32 e, u32 f);
extern "C" u8 fn_801F2618(Actor* p, u32 a, u32 b);
extern "C" void* GetPlayerPosition(s32 i);
extern "C" u8 fn_80234ECC(s32 i);
extern "C" void fn_802362C4(s32 i, void* f);
extern "C" u8 Player_IsEnabled(s32 i);
extern "C" s32 SpawnParticleEffect(u32 id, void* p, f32 f, u32 a, u32 b, u32 c, u32 d, u32 e, u32 g);
extern "C" void Actor_PlaySound(Actor* a, u32 code, u32 z);
extern "C" void* lbl_804AB830[];
// RY02 draw (v06). Falling or sinking it's drawn shrunk and spun about the vertical axis, on the TV only.
// Held by the player who took it, it has no shadow; otherwise the four big kinds have a different one from
// the small ones. Except when falling or sinking, the sprite goes to the GBA screens too.
extern "C" void fn_8032DF94(Ry02* p) {
    DrawRec rec;
    f32 mtx[3][4];
    s32 sprite;
    f32 sinXsinY;
    f32 cosZ;
    f32 cosXsinZ, r00, r10, r20, r01, r11, r21, r02, r12, r22;
    f32 cosXcosZ;
    f32 sinX;
    f32 sinY;
    f32 sinZ;
    f32 cosX;
    f32 cosY;
    f32 angle;
    f32 scale;
    rec.b2d = 1;
    rec.mSubLayer = 1;
    s32 state = p->mState;
    if (state == RY02_FALLING || state == RY02_SINKING) {
        // The rotation matrix for the angles (0, mSpinAngle, 0), times the scale.
        mtx[0][3] = lbl_80541E40;
        mtx[1][3] = lbl_80541E40;
        mtx[2][3] = lbl_80541E40;
        angle = p->mSpinAngle;
        scale = p->mScale;
        sinX = sin(lbl_80541E40);
        sinY = sin(angle);
        sinZ = sin(lbl_80541E40);
        cosX = cos(lbl_80541E40);
        cosY = cos(angle);
        cosZ = cos(lbl_80541E40);
        rec.mMatrix = mtx;
        cosXcosZ = cosX * cosZ;
        sinXsinY = sinX * sinY;
        cosXsinZ = cosX * sinZ;
        r00 = cosY * cosZ;
        r10 = cosY * sinZ;
        r20 = -sinY;
        r01 = sinXsinY * cosZ - cosXsinZ;
        r11 = sinXsinY * sinZ + cosXcosZ;
        r21 = sinX * cosY;
        r02 = cosXcosZ * sinY + sinX * sinZ;
        r12 = cosXsinZ * sinY - sinX * cosZ;
        r22 = cosX * cosY;
        mtx[0][0] = scale * r00;
        mtx[1][0] = scale * r10;
        mtx[2][0] = scale * r20;
        mtx[0][1] = scale * r01;
        mtx[1][1] = scale * r11;
        mtx[2][1] = scale * r21;
        mtx[0][2] = scale * r02;
        mtx[1][2] = scale * r12;
        mtx[2][2] = scale * r22;
        sprite = p->mFrame + lbl_804AB810[p->mKind];
        if ((s32)p->mRoom < 8) {
            void* res = ((FsaResourceManager*)*(void**)((u8*)lbl_8053AAF8 + 0xa4))->getResource('SOB ', lbl_80471A50);
            fn_802F86CC(*(void**)((u8*)lbl_8053AB10 + 0x20), &p->mPos, res, sprite, &rec, lbl_80541E44, lbl_80541E44);
        }
        return;
    }
    if (state != RY02_SHOWN) {
        s32 shadow = 2;
        if (p->mKind >= 4) shadow = 0;
        rec.mSubLayer = 1;
        if (p->mPos.z != lbl_80541E40) rec.mLayer = 1;
        sprite = p->mFrame + lbl_804AB810[p->mKind];
        Actor_DrawSprite(p, lbl_80471A50, sprite, &rec, shadow, lbl_80541E44, lbl_80541E44);
    } else {
        rec.b2d = 1;
        sprite = p->mFrame + lbl_804AB810[p->mKind];
        if ((s32)p->mRoom < 8) {
            void* res = ((FsaResourceManager*)*(void**)((u8*)lbl_8053AAF8 + 0xa4))->getResource('SOB ', lbl_80471A50);
            fn_802F86CC(*(void**)((u8*)lbl_8053AB10 + 0x20), &p->mPos, res, sprite, &rec, lbl_80541E44, lbl_80541E44);
        }
    }
    Actor_SyncSpriteToGba((void*)p->field_198, p->mRoom, &p->mPos,
        p->mFrame + lbl_804AB810[p->mKind], 0, 2, -1, 0, 0, 0);
}

extern "C" const f32 lbl_80541E54;
extern "C" const f32 lbl_80541E50;
extern "C" const f32 lbl_80541E48;
static inline f32 bobSin(s32 angle) {
    return sincosTable___5JMath[(u16)angle >> 5].sin;
}
static inline void bobA(void* z, s32 angle, f32 amp, f32 base, f32 rate, f32 max) {
    ApproachClamped(z, amp * sincosTable___5JMath[(u16)angle >> 5].sin + base, rate, max);
}
static inline void bobB(void* z, s32 angle, f32 amp, f32 base, f32 rate, f32 max) {
    ApproachClamped(z, amp * bobSin(angle) + base, rate, max);
}
static inline f32 bobC(s32 angle, f32 amp, f32 base) {
    return amp * sincosTable___5JMath[(u16)angle >> 5].sin + base;
}
static inline f32 bobD(s32 angle, f32 amp, f32 base) {
    return amp * bobSin(angle) + base;
}
static inline f32 bobE(f32 base, f32 amp, s32 angle) {
    return base + bobSin(angle) * amp;
}
static inline void bobF(void* z, f32 max, f32 rate, f32 base, f32 amp, s32 angle) {
    f32 s = bobSin(angle);
    ApproachClamped(z, amp * s + base, rate, max);
}
#pragma opt_lifetimes off
extern "C" void fn_8032E3BC(Actor* p) {
    struct H {
        static inline void bob(Actor* p) {
            f32 h = 4.0f * sincosTable___5JMath[(u16)*(s32*)((char*)p + 0x250) >> 5].sin + 24.0f;
            ApproachClamped((char*)p + 0x14, h, 0.3f, 1.0f);
        }
    };
    s32 i1c = 0;
    u16 s8 = 0;
    s32 i18 = 0;
    f32 f14 = 0.0f;
    u8 flag = 0;
    f32 box[4];
    s32 r29;
    f32 x;
    f32 y;
    y = p->field_0C.y;
    x = p->field_0C.x;
    if (*(u16*)((char*)p + 0x94) != 6) {
        ApproachClamped((char*)p + 0x3c, *(f32*)((char*)p + 0x26c), 0.3f, 1.0f);
        ApproachClamped((char*)p + 0x40, *(f32*)((char*)p + 0x270), 0.3f, 1.0f);
    }
    ((JGeometry::TVec3<f32>*)&p->field_0C)->add(*(JGeometry::TVec3<f32>*)&p->field_3C);
    f32 b2, b1, b0;
    f32 b3;
    f32 raw;
    box[0] = *(f32*)((char*)p + 0x60);
    b0 = box[0] + x;
    box[1] = *(f32*)((char*)p + 0x64);
    b1 = box[1] + y;
    box[2] = *(f32*)((char*)p + 0x68);
    b2 = box[2] + x;
    raw = *(f32*)((char*)p + 0x6c);
    b3 = raw + y;
    box[3] = raw;
    box[0] = b0;
    box[1] = b1;
    box[2] = b2;
    box[3] = b3;
    if (*(s32*)((char*)p + 0x230) == 0 || *(s32*)((char*)p + 0x230) == 3 || *(s32*)((char*)p + 0x230) == 4) {
        r29 = fn_8023AF14(box, *(u32*)((char*)p + 0x4), *(f32*)((char*)p + 0x14), 0);
        if (*(s32*)((char*)p + 0x230) != 0) {
            Actor_FindNearestPlayer(p, *(void**)((char*)p + 0x198), &s8, &i18, &f14, &i1c, 0, 0);
            if (*(u16*)((char*)p + 0x94) != 6 || *(f32*)((char*)p + 0x14) == lbl_80541E40) {
                flag = fn_801F2618(p, 0, 0);
            }
        }
        if (r29 >= 0) {
            if (*(u16*)((char*)p + 0x94) == 5 || *(u16*)((char*)p + 0x94) == 6 || ((f32*)GetPlayerPosition(r29))[2] >= 20.0f || fn_80234ECC(r29)) {
                    fn_802362C4(r29, lbl_804AB830[*(s32*)((char*)p + 0x264)]);
                    *(s32*)((char*)p + 0x260) = r29;
                    *(s32*)((char*)p + 0x230) = 1;
            }
        }
    }
    switch (*(s32*)((char*)p + 0x230)) {
    case 0: {
        H::bob(p);
        {
            char* g = (char*)lbl_8053AAF8;
            u32 s = *(u32*)(g + 0xb4) * 0x19660d + 0x3c6ef35f;
            *(u32*)(g + 0xb4) = s;
            u32 b = (*(u32*)(g + 0xb4) >> 9) | 0x3f800000;
            *(s32*)((char*)p + 0x250) += (s32)(256.0f * (*(f32*)&b - 1.0f)) + 0x200;
        }
        {
            switch (*(u16*)((char*)p + 0x94)) {
            case 1:
            case 2:
                if (*(s32*)((char*)p + 0x244) == 0) {
                    switch (*(s32*)((char*)p + 0x98)) {
                    case 0:
                        *(f32*)((char*)p + 0x26c) = 0.3f;
                        *(f32*)((char*)p + 0x270) = 0.0f;
                        *(f32*)((char*)p + 0x274) = 0.0f;
                        break;
                    case 1:
                        *(f32*)((char*)p + 0x26c) = -0.3f;
                        *(f32*)((char*)p + 0x270) = 0.0f;
                        *(f32*)((char*)p + 0x274) = 0.0f;
                        break;
                    case 2:
                        *(f32*)((char*)p + 0x26c) = 0.0f;
                        *(f32*)((char*)p + 0x270) = 0.3f;
                        *(f32*)((char*)p + 0x274) = 0.0f;
                        break;
                    case 3:
                        *(f32*)((char*)p + 0x26c) = 0.0f;
                        *(f32*)((char*)p + 0x270) = -0.3f;
                        *(f32*)((char*)p + 0x274) = 0.0f;
                        break;
                    }
                    *(s32*)((char*)p + 0x244) = 500;
                    *(s32*)((char*)p + 0x98) ^= 1;
                }
                break;
            case 3:
            case 4:
                *(s32*)((char*)p + 0x254) += *(s32*)((char*)p + 0x258);
                p->field_0C.x = *(f32*)((char*)p + 0x234) * sincosTable___5JMath[(u16)*(s32*)((char*)p + 0x254) >> 5].sin + *(f32*)((char*)p + 0x278);
                p->field_0C.y = *(f32*)((char*)p + 0x234) * sincosTable___5JMath[(u16)*(s32*)((char*)p + 0x254) >> 5].cos + *(f32*)((char*)p + 0x27c);
            }
        }
        break;
    }
    case 1:
        *(f32*)((char*)p + 0x44) = 0.0f;
        *(f32*)((char*)p + 0x40) = 0.0f;
        *(f32*)((char*)p + 0x3c) = 0.0f;
        *(f32*)((char*)p + 0x14) = 0.0f;
        *(s32*)((char*)p + 0x240) = 0;
        *(s32*)((char*)p + 0x244) = 30;
        *(f32*)((char*)p + 0x44) = 3.0f;
        *(s32*)((char*)p + 0x230) = 2;
        /* fallthrough */
    case 2:
        *(f32*)((char*)p + 0x44) -= 0.5f;
        if (*(f32*)((char*)p + 0x14) <= 0.0f && *(f32*)((char*)p + 0x44) < 0.0f) {
            *(f32*)((char*)p + 0x44) = 0.0f;
            *(f32*)((char*)p + 0x40) = 0.0f;
            *(f32*)((char*)p + 0x3c) = 0.0f;
            *(f32*)((char*)p + 0x14) = 0.0f;
        }
        if (Player_IsEnabled(*(s32*)((char*)p + 0x260))) {
                p->field_0C.x = *(f32*)GetPlayerPosition(*(s32*)((char*)p + 0x260));
                p->field_0C.y = ((f32*)GetPlayerPosition(*(s32*)((char*)p + 0x260)))[1] - 24.0f;
            }
            if (*(s32*)((char*)p + 0x244) == 0) {
                p->v10(0xff, 1);
                p->detach();
            }
        break;
    case 3:
        if (f14 < 100.0f) {
            *(s32*)((char*)p + 0x244) = 0;
            *(s32*)((char*)p + 0x230) = 4;
        }
        break;
    case 4:
        if (*(f32*)((char*)p + 0x14) > 0.0f) {
            *(f32*)((char*)p + 0x44) -= 0.3f;
        } else {
            if (*(u16*)((char*)p + 0x94) == 6) *(u16*)((char*)p + 0x94) = 5;
            *(f32*)((char*)p + 0x14) = 0.0f;
            *(f32*)((char*)p + 0x44) = 0.0f;
            if (f14 < 120.0f) {
                if (*(s32*)((char*)p + 0x244) == 0) {
                    if (flag) {
                        *(u16*)((char*)p + 0x268) += 0x2000;
                        *(s32*)((char*)p + 0x244) = 2;
                    } else *(u16*)((char*)p + 0x268) = s8 + 0x8000;
                }
                *(f32*)((char*)p + 0x26c) = 2.0f * sincosTable___5JMath[((u32)*(u16*)((char*)p + 0x268) & 0xffff) >> 5].sin;
                *(f32*)((char*)p + 0x270) = 2.0f * sincosTable___5JMath[((u32)*(u16*)((char*)p + 0x268) & 0xffff) >> 5].cos;
            } else {
                *(f32*)((char*)p + 0x26c) = 0.0f;
                *(f32*)((char*)p + 0x270) = 0.0f;
                *(f32*)((char*)p + 0x274) = 0.0f;
                *(s32*)((char*)p + 0x230) = 3;
            }
        }
        break;
    case 6:
    if (*(s32*)((char*)p + 0x248) <= 0 && *(u32*)((char*)p + 0x284) == 0) {
        *(u32*)((char*)p + 0x284) = SpawnParticleEffect(*(u32*)((char*)p + 0x4), &p->field_0C, 1.0f, 0x3d0, 0, 1, 0, 0, 1);
        Actor_PlaySound(p, 0x30022, 0);
    }
    /* fallthrough */
    case 5:
    *(f32*)((char*)p + 0x23c) += 0.1f;
    *(f32*)((char*)p + 0x238) -= 0.01f;
    if (*(f32*)((char*)p + 0x238) < 0.1f) {
        if (*(s32*)((char*)p + 0x230) == 6 && *(u32*)((char*)p + 0x284) != 0) {
            u32* emitter = *(u32**)((char*)p + 0x284);
            emitter[0xf4 / 4] |= 1;
            emitter[0x24 / 4] = 1;
        }
        p->detach();
    }
        break;
    }
    --*(s32*)((char*)p + 0x240);
    if (*(s32*)((char*)p + 0x240) <= 0) {
        ++*(s32*)((char*)p + 0x24c);
        *(s32*)((char*)p + 0x24c) &= 3;
        if (*(s32*)((char*)p + 0x24c) == 0) {
            char* g = (char*)lbl_8053AAF8;
            u32 seed = *(u32*)(g + 0xb4) * 0x19660d + 0x3c6ef35f;
            *(u32*)(g + 0xb4) = seed;
            u32 bits = (*(u32*)(g + 0xb4) >> 9) | 0x3f800000;
            *(s32*)((char*)p + 0x240) = (s32)(60.0f * (*(f32*)&bits - 1.0f)) + 60;
        } else *(s32*)((char*)p + 0x240) = 2;
    }
    if (*(s32*)((char*)p + 0x240) > 0) {
        *(s32*)((char*)p + 0x240) -= 1;
    }
    if (*(s32*)((char*)p + 0x244) > 0) {
        *(s32*)((char*)p + 0x244) -= 1;
    }
    if (*(s32*)((char*)p + 0x248) > 0) {
        *(s32*)((char*)p + 0x248) -= 1;
    }
}

extern "C" u32 fn_8032EB28(char* p, void* a, void* b) {
    int t = (u16)getMapCellType(b);
    if (t == 12 || t == 3 || t == 14) {
        *(float*)(p + 0x3c) = *(float*)(p + 0x40) = *(float*)(p + 0x44) = 0.0f;
        *(s32*)(p + 0x230) = 5;
        return 0;
    }
    if (t == 13) {
        *(s32*)(p + 0x248) = 0;
        *(float*)(p + 0x3c) = *(float*)(p + 0x40) = *(float*)(p + 0x44) = 0.0f;
        *(s32*)(p + 0x230) = 6;
        return 0;
    }
    return t != 0;
}

// RY02 init: reads kind and movement from the spawn parameter, clears the timers, remembers the spawn point
// as the home position and starts the chosen movement (a random direction or circle angle). If v11 says the
// rupee shouldn't be here, it's detached at once.
extern "C" void Ry02_Init(Ry02* p) {
    p->field_94 = (p->field_90 >> 16) & 0xff;
    p->mKind = p->field_90 & 7;
    p->mSplashEmitter = 0;
    p->mFrame = 0;
    p->mBobAngle = 0;
    p->mCircleAngle = 0;
    p->mCircleSpeed = 0;
    p->mFrameTimer = 0;
    p->mStateTimer = 0;
    p->mSinkDelay = 0;
    p->mFleeAngle = 0;
    p->field_108 = 10000;
    p->_25C = 0;
    p->mPlayer = -1;
    p->field_98 = 0;
    p->mHomePos.x = p->mPos.x;
    p->mHomePos.y = p->mPos.y;
    p->mHomePos.z = p->mPos.z;
    p->mCircleSpeed = 100;
    p->mScale = 1.0f;
    p->mSpinAngle = 0.0f;
    if ((u8)p->v11()) {
        p->detach();
        return;
    }
    p->mCircleRadius = 30.0f;
    p->mState = RY02_FLOATING;
    {
        char* game = (char*)lbl_8053AAF8;
        u32 seed = *(u32*)(game + 0xb4) * 0x19660d + 0x3c6ef35f;
        *(u32*)(game + 0xb4) = seed;
        u32 bits = (*(u32*)(game + 0xb4) >> 9) | 0x3f800000;
        p->mCircleAngle = (s32)(65535.0f * (*(f32*)&bits - 1.0f));
    }
    switch (p->field_94) {
    case RY02_MOVE_BACK_FORTH_Y:
        p->mPos.z = 24.0f;
        p->field_98 = 2;
        {
            char* game = (char*)lbl_8053AAF8;
            u32 seed = *(u32*)(game + 0xb4) * 0x19660d + 0x3c6ef35f;
            *(u32*)(game + 0xb4) = seed;
            u32 bits = (*(u32*)(game + 0xb4) >> 9) | 0x3f800000;
            *(s32*)&p->field_98 |= (s32)(1.99f * (*(f32*)&bits - 1.0f));
        }
        break;
    case RY02_MOVE_BACK_FORTH_X:
        p->mPos.z = 24.0f;
        {
            char* game = (char*)lbl_8053AAF8;
            u32 seed = *(u32*)(game + 0xb4) * 0x19660d + 0x3c6ef35f;
            *(u32*)(game + 0xb4) = seed;
            u32 bits = (*(u32*)(game + 0xb4) >> 9) | 0x3f800000;
            *(s32*)&p->field_98 |= (s32)(1.99f * (*(f32*)&bits - 1.0f));
        }
        break;
    case RY02_MOVE_CIRCLE_CW:
        p->mCircleSpeed = -100;
        /* fallthrough */
    case RY02_MOVE_CIRCLE_CCW:
        p->mPos.z = 24.0f;
        p->mPos.x = p->mCircleRadius * sincosTable___5JMath[(u16)p->mCircleAngle >> 5].sin + p->mHomePos.x;
        p->mPos.y = p->mCircleRadius * sincosTable___5JMath[(u16)p->mCircleAngle >> 5].cos + p->mHomePos.y;
        break;
    case RY02_MOVE_FLEE:
        p->mState = RY02_FLEEING;
        break;
    case RY02_MOVE_WAIT_FLEE:
        p->mState = RY02_WAITING;
        break;
    }
    p->mTargetVel.x = 0.0f;
    p->mTargetVel.y = 0.0f;
    p->mTargetVel.z = 0.0f;
    p->mVel.x = 0.0f;
    p->mVel.y = 0.0f;
    p->mVel.z = 0.0f;
    // Two boxes: 16x16 at 0x80, 8x8 at 0x60.
    p->field_7C.y = -8.0f;
    p->field_7C.z = -8.0f;
    p->field_88 = 8.0f;
    p->field_8C = 8.0f;
    p->field_60 = -4.0f;
    p->field_64 = -4.0f;
    p->field_68 = 4.0f;
    p->field_6C = 4.0f;
}

extern "C" Actor* fn_8032EEB8(Actor* p, s16 n) {
    if (p != NULL) {
        *(void**)p = lbl_804AB850;
        ReleaseEmitter(*(void**)((char*)p + 0x284));
        __dt__5ActorFv(p, 0);
        if (n > 0) {
            operator delete(p);
        }
    }
    return p;
}


#include "JSystem/JAudio/JASFakeMatchFSA.h"
#include "JSystem/JMath/JMath.h"
