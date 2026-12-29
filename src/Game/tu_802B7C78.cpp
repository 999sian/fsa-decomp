#include "Game/RegionalOffsets.h"
#include <math.h>
#define GAME_ACTOR_USE_SDK_VEC
#include "Game/Actor.h"
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JAudio/JASFakeMatchFSA.h"

struct SinCosEntry {
    f32 first;
    f32 second;
};
extern SinCosEntry sincosTable___5JMath[];
extern f32 lbl_80540AD8;


extern "C" char lbl_804A886C[];
extern "C" void __dt__5ActorFv(Actor*, s32);
extern "C" void GetAreaManager(void);
extern "C" void fn_802D9FBC(void);
extern "C" void* SpawnParticleEffect(u32 id, void* pos, s32 kind, s32 a, s32 b, s32 c, s32 d, s32 e, f32 scale);
extern "C" void Actor_PlaySound(void*, u32, s32);
extern "C" f64 fabs(f64 x);
extern "C" void* GetPlayerPosition(s32 id);
extern "C" s32 GetPlayerRoom(s32 id);
extern "C" s32 fn_80237774(s32 id);
extern "C" u8 Player_IsEnabled(s32 id);
extern "C" u8 fn_80236B50(s32 id);
extern "C" u8 Actor_HitOverlappingPlayers(char* this_, s32 a, s32 b, s32 c);
extern "C" void ApproachClamped(void* v, f32 x, f32 y, f32 z);
extern void* gGameContext;
extern s32 lbl_804A8858[];
extern int __float_epsilon[];
extern f32 lbl_80540AB8;
extern f32 lbl_80540ABC;
extern f32 lbl_80540AC0;
extern f32 lbl_80540AC4;
extern const f32 lbl_80540AC8;
extern f32 lbl_80540AD0;
extern const f32 lbl_80540AD4;
extern const f32 lbl_80540ACC;
extern const f32 lbl_80540ADC;
extern const f32 lbl_80540AE0;
extern const f32 lbl_80540AE4;
extern const f32 lbl_80540AE8;
extern const f32 lbl_80540AEC;
extern void* gHud;
extern "C" void* GetActorPool(void);
extern "C" void* fn_801F6058(void*, s32);
extern "C" void Hud_ShowMessage(void*, s32, s32, s32);
extern "C" void ScreenEffects_Start(void* p, s32 room, void* pos, s32 flag);
extern "C" void* Actor_CreateByID(void* mgr, u32 id, s32 room, void* pos, s32 a, s32 b, s32 c);
extern void* gGraphicsMgr;
struct ActorSlot9 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void slot9();
};

struct ChaseParams {
    /* 0x000 */ u8 pad0[0x260];
    /* 0x260 */ f32 mAccel[2];    // per chase kind (TV / GBA)
    /* 0x268 */ f32 mMaxSpeed[2];
};

static inline JGeometry::TVec2f& subtractVec(JGeometry::TVec2f& value, const JGeometry::TVec2f& pos) {
    value.x -= pos.x;
    value.y -= pos.y;
    return value;
}

static inline f32 invSqrt(f32 x) {
    if (x <= 0.0f) {
        return x;
    }
    f32 guess = __frsqrte(x);
    return 0.5f * guess * (3.0f - x * (guess * guess));
}

static inline void normalizeVec(JGeometry::TVec2f& vec) {
    f32 squared = vec.squared();
    if (squared <= JGeometry::TUtilf::epsilon()) {
        return;
    }
    vec.scale(invSqrt(squared));
}

extern "C" Actor* fn_802B7C78(Actor* p, s16 n) {
    if (p) {
        *(void**)p = lbl_804A886C;
        __dt__5ActorFv(p, 0);
        if (n > 0) operator delete(p);
    }
    return p;
}

extern "C" void fn_802B7CD8(void* this_) {
    GetAreaManager();
    fn_802D9FBC();
    ((ActorSlot9*)this_)->slot9();
}

#pragma opt_common_subs on

#pragma opt_dead_code off
#pragma opt_propagation off
#pragma opt_lifetimes off
// One chase step toward the target player (+0x298): picks the facing (1 near, 2 right, 4 left),
// and if the player is in the same room accelerates toward them with speed set `speedIdx`,
// moves, and tries to hit them; a hit (or an unhittable target) switches to `nextState`.
// A target in another room makes the chaser give up (state 3).
extern "C" void Chaser_ChaseTargetPlayer(char* chaser, s32 speedIdx, s32 nextState) {
    JGeometry::TVec3f targetPos=*(JGeometry::TVec3f*)GetPlayerPosition(*(s32*)(chaser+0x298));
    s32 distX=(s32)(f32)fabs(*(f32*)(chaser+0xc)-targetPos.x);
    if(distX<40) *(s32*)(chaser+0x250)=1;
    else if(*(f32*)(chaser+0xc)<targetPos.x) *(s32*)(chaser+0x250)=2;
    else *(s32*)(chaser+0x250)=4;
    Actor_PlaySound(chaser,0x40040,0);
    s32 room=*(s32*)(chaser+4);
    s32 targetRoom=GetPlayerRoom(*(s32*)(chaser+0x298));
    if(targetRoom==room) {
        JGeometry::TVec2f* playerPos=(JGeometry::TVec2f*)GetPlayerPosition(*(s32*)(chaser+0x298));
        JGeometry::TVec2f delta(playerPos->x,playerPos->y);
        *(JGeometry::TVec2f*)(chaser+0x284)=subtractVec(delta, *(JGeometry::TVec2f*)(chaser+0xc));
        normalizeVec(*(JGeometry::TVec2f*)(chaser+0x284));
        speedIdx<<=2;
        char* params=chaser+speedIdx;
        *(f32*)(chaser+0x254)=*(f32*)(chaser+0x284) * *(f32*)(params+0x268);
        *(f32*)(chaser+0x258)=*(f32*)(chaser+0x288) * *(f32*)(params+0x268);
        ApproachClamped(chaser+0x3c,*(f32*)(chaser+0x254),0.3f,*(f32*)(params+0x260));
        ApproachClamped(chaser+0x40,*(f32*)(chaser+0x258),0.3f,*(f32*)(params+0x260));
        char* accel=(char*)(speedIdx+0x260);
        accel=chaser+(s32)accel;
        ApproachClamped(accel,lbl_80540ACC,lbl_80540AD0,lbl_80540AD0);
        *(JGeometry::TVec3f*)(chaser+0xc)+=*(JGeometry::TVec3f*)(chaser+0x3c);
        s32 hitFlags=0x12;
        s32 hitKind=*(s32*)(chaser+0x114);
        if(((u8*)gGameContext)[0x7f]==0) {
            hitKind=fn_80237774(*(s32*)(chaser+0x298));
            if(hitKind>1) hitKind-=1;
            else hitKind=0;
            hitFlags=4;
        }
        if(Player_IsEnabled(*(s32*)(chaser+0x298))==1 && !fn_80236B50(*(s32*)(chaser+0x298))) {
            speedIdx=Actor_HitOverlappingPlayers(chaser,hitKind,-1,hitFlags);
            if(speedIdx) {
                Actor_PlaySound(chaser,0x40041,0);
                *(s32*)(chaser+0x244)=0x8c;
                *(JGeometry::TVec3f*)(chaser+0x234)=*(JGeometry::TVec3f*)(chaser+0xc);
                if(*(s32*)(chaser+0x298)==lbl_804A8858[speedIdx>>1]) {
                    *(s32*)(chaser+0x230)=nextState;
                    *(s32*)(chaser+0x250)=0;
                }
                *(s32*)(chaser+0x280)=100;
                if(((u8*)gGameContext)[0x7e]==0) {
                    *(u8*)(chaser+0x11c)=0;
                    Actor_PlaySound(chaser,0x40041,0);
                }
            }
        } else {
            *(s32*)(chaser+0x244)=0xb4;
            *(s32*)(chaser+0x230)=nextState;
            *(s32*)(chaser+0x250)=0;
        }
    } else {
        *(s32*)(chaser+0x244)=0xb4;
        *(JGeometry::TVec3f*)(chaser+0x234)=*(JGeometry::TVec3f*)(chaser+0xc);
        *(s32*)(chaser+0x230)=3;
        *(s32*)(chaser+0x250)=0;
    }
}
#pragma opt_lifetimes on
#pragma opt_propagation on
#pragma opt_dead_code reset
// Selects the actor's transition based on the target player's room and spawns effects on room changes.
extern "C" void fn_802B8078(char* actor) {
    s32 currentRoom;
    s32 playerRoom;
    *(s32*)(actor + 0x29c) = GetPlayerRoom(*(s32*)(actor + 0x298));
    playerRoom = *(s32*)(actor + 0x29c);
    if (playerRoom < 8) {
        if (*(volatile s32*)(actor + 4) >= 8) {
            *(JGeometry::TVec3f*)(actor + 0xc) = *(JGeometry::TVec3f*)(actor + 0x28c);
            *(s32*)(actor + 4) = *(s32*)(actor + 0x29c);
            JGeometry::TVec3f effectPos;
            effectPos.x = *(f32*)(actor+0xc);
            effectPos.y = *(f32*)(actor+0x10);
            effectPos.z = *(f32*)(actor+0x14);
            effectPos.y += 32.0f;
            effectPos.z += 16.0f;
            SpawnParticleEffect(*(s32*)(actor + 4), &effectPos, 0x17d, 1, 0, 0, 0, 1, lbl_80540ACC);
            ScreenEffects_Start(*(void**)((char*)gGraphicsMgr + 0x30), *(s32*)(actor + 4), actor + 0xc, 3);
            *(s32*)(actor + 0x244) = 0x32;
            *(s32*)(actor + 0x24c) = 0;
            *(s32*)(actor + 0x230) = 4;
        } else {
            *(s32*)(actor + 0x230) = 2;
            *(s32*)(actor + 0x244) = 300;
        }
    } else {
        currentRoom = *(volatile s32*)(actor + 4);
        if (currentRoom >= 8) {
            if (playerRoom == currentRoom) {
                *(s32*)(actor + 0x230) = 7;
                *(s32*)(actor + 0x244) = 300;
            } else {
                *(JGeometry::TVec3f*)(actor + 0xc) = *(JGeometry::TVec3f*)(actor + 0x28c);
                *(s32*)(actor + 4) = *(s32*)(actor + 0x29c);
                JGeometry::TVec3f effectPos;
                effectPos.x = *(f32*)(actor+0xc);
                effectPos.y = *(f32*)(actor+0x10);
                effectPos.z = *(f32*)(actor+0x14);
                effectPos.y += 32.0f;
                effectPos.z += 16.0f;
                SpawnParticleEffect(*(s32*)(actor + 4), &effectPos, 0x17d, 1, 0, 0, 0, 1, lbl_80540ACC);
                ScreenEffects_Start(*(void**)((char*)gGraphicsMgr + 0x30), *(s32*)(actor + 4), actor + 0xc, 3);
                *(s32*)(actor + 0x244) = 0x32;
                *(s32*)(actor + 0x24c) = 0;
                *(s32*)(actor + 0x230) = 4;
            }
        } else {
            JGeometry::TVec3f effectPos;
            effectPos.x = *(f32*)(actor+0xc);
            effectPos.y = *(f32*)(actor+0x10);
            effectPos.z = *(f32*)(actor+0x14);
            effectPos.y += 32.0f;
            effectPos.z += 16.0f;
            SpawnParticleEffect(*(s32*)(actor + 4), &effectPos, 0x17d, 1, 0, 0, 0, 1, lbl_80540ACC);
            ScreenEffects_Start(*(void**)((char*)gGraphicsMgr + 0x30), *(s32*)(actor + 4), actor + 0xc, 3);
            *(JGeometry::TVec3f*)(actor + 0x28c) = *(JGeometry::TVec3f*)(actor + 0xc);
            JGeometry::TVec3f* playerPos = (JGeometry::TVec3f*)GetPlayerPosition(*(s32*)(actor + 0x298));
            *(JGeometry::TVec3f*)(actor + 0xc) = *playerPos;
            *(s32*)(actor + 4) = *(s32*)(actor + 0x29c);
            *(s32*)(actor + 0x244) = 0xb4;
            *(s32*)(actor + 0x24c) = 0;
            *(s32*)(actor + 0x230) = 5;
            Vec spawnPos;
            spawnPos.x = *(f32*)(actor + 0xc) - 16.0f;
            spawnPos.y = *(f32*)(actor + 0x10) - 16.0f;
            spawnPos.z = *(f32*)(actor + 0x14);
            Actor_CreateByID(GetActorPool(), 'KMRI', *(s32*)(actor + 4), &spawnPos, 0x81, -1, -1);
            spawnPos.x = 16.0f + *(f32*)(actor + 0xc);
            spawnPos.y = *(f32*)(actor + 0x10) - 16.0f;
            spawnPos.z = *(f32*)(actor + 0x14);
            Actor_CreateByID(GetActorPool(), 'KMRI', *(s32*)(actor + 4), &spawnPos, 0x81, -1, -1);
            spawnPos.x = *(f32*)(actor + 0xc) - 16.0f;
            spawnPos.y = 16.0f + *(f32*)(actor + 0x10);
            spawnPos.z = *(f32*)(actor + 0x14);
            Actor_CreateByID(GetActorPool(), 'KMRI', *(s32*)(actor + 4), &spawnPos, 0x81, -1, -1);
            spawnPos.x = 16.0f + *(f32*)(actor + 0xc);
            spawnPos.y = 16.0f + *(f32*)(actor + 0x10);
            spawnPos.z = *(f32*)(actor + 0x14);
            Actor_CreateByID(GetActorPool(), 'KMRI', *(s32*)(actor + 4), &spawnPos, 0x81, -1, -1);
        }
    }
}

#pragma opt_propagation on
#pragma opt_common_subs on
extern "C" void fn_802B8420(char* this_) {
    SpawnParticleEffect(*(u32*)(this_ + 4), this_ + 0xc, 0x173, 1, 0, 0, 0, 1, 1.0f);
    *(u8*)(this_ + 0x11c) = 0;
    Actor_PlaySound(this_, 0x40041, 0);
}

extern "C" char lbl_8046CB70[];
extern "C" s32 lbl_8046CB60[];
extern "C" void Actor_DrawSprite(void* this_, const char* name, s32 id, void* rec, s32 p5, f32 a, f32 b);
extern "C" void fn_802B848C(char* this_) {
    if (*(s32*)(this_ + 0x230) != 0) {
        u8 rec[0x3c];
        *(s32*)(rec + 0x10) = -1;
        *(s32*)(rec + 0x14) = -1;
        for (s32 i = 0; (u8)i < 0x10; i += 8) {
            rec[(u8)i] = i;
            rec[(u8)(i + 1)] = i + 1;
            rec[(u8)(i + 2)] = i + 2;
            rec[(u8)(i + 3)] = i + 3;
            rec[(u8)(i + 4)] = i + 4;
            rec[(u8)(i + 5)] = i + 5;
            rec[(u8)(i + 6)] = i + 6;
            rec[(u8)(i + 7)] = i + 7;
        }
        *(s32*)(rec + 0x10) = -1;
        rec[0x1c] = 0;
        rec[0x1d] = 0;
        *(s32*)(rec + 0x14) = 0;
        *(s32*)(rec + 0x18) = 0;
        rec[0x1e] = 0;
        rec[0x1f] = 1;
        rec[0x20] = 1;
        rec[0x21] = 0;
        rec[0x22] = 0;
        rec[0x23] = 0;
        rec[0x24] = 0;
        rec[0x25] = 0;
        rec[0x26] = 1;
        *(s32*)(rec + 0x28) = 3;
        rec[0x2c] = 1;
        rec[0x2d] = 0;
        rec[0x2e] = 0;
        *(s32*)(rec + 0x30) = -1;
        *(s32*)(rec + 0x34) = 0;
        *(s32*)(rec + 0x38) = 2;
        rec[0x1c] = 1;
        rec[0x1d] = 1;
        rec[0x13] = *(s32*)(this_ + 0x270);
        *(s32*)(rec + 0x30) = 8;
        Actor_DrawSprite(this_, lbl_8046CB70, lbl_8046CB60[*(s32*)(this_ + 0x24c)] + 0x466, rec, 7, lbl_80540ACC, lbl_80540ACC);
    }
}

extern "C" void fn_802B8078(char* this_);
#pragma opt_dead_code off
extern "C" void fn_802B85EC(char* this_) {
    if (*(u8*)((char*)gGameContext + GAME_FLAG_FE) == 0) {
        ((ActorSlot9*)this_)->slot9();
        return;
    }
    switch (*(s32*)(this_ + 0x230)) {
    case 0:
        SpawnParticleEffect(*(s32*)(this_ + 4), this_ + 0xc, 0x54e, 1, 0, 0, 0, 1, lbl_80540ACC);
        SpawnParticleEffect(*(s32*)(this_ + 4), this_ + 0xc, 0x172, 1, 0, 0, 0, 1, lbl_80540ACC);
        SpawnParticleEffect(*(s32*)(this_ + 4), this_ + 0xc, 0x59, 1, 0, 0, 0, 1, lbl_80540ACC);
        *(s32*)(this_ + 0x230) = 1;
        break;
    case 1:
    case 8:
        if (*(s32*)(this_ + 0x280) == 0) {
            *(s32*)(this_ + 0x244) -= 1;
            if (*(s32*)(this_ + 0x244) == 0) {
                if (*(u8*)((char*)gGameContext + 0x7e) == 1) {
                    if (*(u8*)((char*)gGameContext + 0x7f) == 1) {
                        for (;;) {
                            *(s32*)(this_ + 0x298) = *(s32*)(this_ + 0x2a0 + *(s32*)(this_ + 0x27c) * 4);
                            u32 bit = (*(u8*)((char*)gGameContext + 0x82) & (u8)(1 << *(s32*)(this_ + 0x298))) != 0;
                            if (bit == 1 && Player_IsEnabled(*(s32*)(this_ + 0x298)) == 1) break;
                            *(s32*)(this_ + 0x27c) += 1;
                            if (*(s32*)(this_ + 0x27c) >= 4) {
                                *(s32*)(this_ + 0x244) = 0x78;
                                *(s32*)(this_ + 0x27c) = 0;
                            }
                        }
                        fn_802B8078(this_);
                        *(s32*)(this_ + 0x27c) += 1;
                        if (*(s32*)(this_ + 0x27c) >= 4) *(s32*)(this_ + 0x27c) = 0;
                    } else {
                        if (*(s32*)(this_ + 0x27c) < 4) {
                        do {
                            *(s32*)(this_ + 0x298) = *(s32*)(this_ + 0x2a0 + *(s32*)(this_ + 0x27c) * 4);
                            u32 bit = (*(u8*)((char*)gGameContext + 0x82) & (u8)(1 << *(s32*)(this_ + 0x298))) != 0;
                            if (bit == 1 && Player_IsEnabled(*(s32*)(this_ + 0x298)) == 1 && fn_80237774(*(s32*)(this_ + 0x298)) > 1) {
                                goto L156;
                            }
                            *(s32*)(this_ + 0x27c) += 1;
                        } while (*(s32*)(this_ + 0x27c) < 4);
                        *(u8*)(this_ + 0x11c) = 0;
                        Actor_PlaySound(this_, 0x40041, 0);
L156:
                        if (*(u8*)(this_ + 0x11c) != 0) {
                            fn_802B8078(this_);
                            *(s32*)(this_ + 0x27c) += 1;
                        }
                        } else {
                            *(u8*)(this_ + 0x11c) = 0;
                            Actor_PlaySound(this_, 0x40041, 0);
                        }
                    }
                } else {
                    *(s32*)(this_ + 0x298) -= 1;
            if (*(s32*)(this_ + 0x298) < 0) *(s32*)(this_ + 0x298) = 3;
                    fn_802B8078(this_);
                    *(s32*)(this_ + 0x27c) += 1;
                }
            } else {
                *(s32*)(this_ + 0x274) += 0xc0;
                *(f32*)(this_ + 0xc) = *(f32*)(this_ + 0x234) + lbl_80540AD4 * sincosTable___5JMath[(u16)*(s32*)(this_+0x274) >> 5].first;
                *(f32*)(this_ + 0x10) = *(f32*)(this_ + 0x238) + lbl_80540AD4 * sincosTable___5JMath[(u16)*(s32*)(this_+0x274) >> 5].second;
            }
        } else {
            JGeometry::TVec3f p = *(JGeometry::TVec3f*)GetPlayerPosition(*(s32*)(this_ + 0x298));
            p.y -= lbl_80540AD8;
            JGeometry::TVec2f delta(p.x,p.y);
            *(JGeometry::TVec2f*)(this_+0x284)=subtractVec(delta, *(JGeometry::TVec2f*)(this_+0xc));
            ((JGeometry::TVec2f*)(this_+0x284))->normalize();
            *(f32*)(this_ + 0x254) = *(f32*)(this_ + 0x284) * *(f32*)(this_ + 0x26c);
            *(f32*)(this_ + 0x258) = *(f32*)(this_ + 0x288) * *(f32*)(this_ + 0x26c);
            ApproachClamped(this_ + 0x3c, *(f32*)(this_ + 0x254), lbl_80540AC8, *(f32*)(this_ + 0x264));
            ApproachClamped(this_ + 0x40, *(f32*)(this_ + 0x258), lbl_80540AC8, *(f32*)(this_ + 0x264));
            ApproachClamped(this_ + 0x264, lbl_80540ACC, lbl_80540AD0, lbl_80540AD0);
            *(JGeometry::TVec3f*)(this_+0xc) += *(JGeometry::TVec3f*)(this_+0x3c);
            *(s32*)(this_ + 0x280) -= 1;
            if (*(s32*)(this_ + 0x280) == 0) {
                *(JGeometry::TVec3f*)(this_+0x234) = *(JGeometry::TVec3f*)(this_+0xc);
                *(s32*)(this_ + 0x274) = 0x8000;
            }
        }
        break;
    case 2:
        Chaser_ChaseTargetPlayer(this_, 0, 1);
        break;
    case 3:
        {
            *(s32*)(this_ + 0x274) += 0xc0;
            *(f32*)(this_ + 0xc) = *(f32*)(this_ + 0x234) + lbl_80540AD4 * sincosTable___5JMath[(u16)*(s32*)(this_+0x274) >> 5].first;
            *(f32*)(this_ + 0x10) = *(f32*)(this_ + 0x238) + lbl_80540AD4 * sincosTable___5JMath[(u16)*(s32*)(this_+0x274) >> 5].second;
        }
        *(s32*)(this_ + 0x244) -= 1;
            if (*(s32*)(this_ + 0x244) == 0) {
            fn_802B8078(this_);
            Actor_PlaySound(this_, 0x40041, 0);
        }
        break;
    case 4:
        *(s32*)(this_ + 0x244) -= 1;
            if (*(s32*)(this_ + 0x244) == 0) {
            *(s32*)(this_ + 0x230) = 2;
            *(s32*)(this_ + 0x244) = 0x12c;
            Actor_PlaySound(this_, 0x4003f, 0);
        }
        break;
    case 5:
        *(s32*)(this_ + 0x244) -= 1;
            if (*(s32*)(this_ + 0x244) == 0) {
            *(s32*)(this_ + 0x230) = 7;
            *(s32*)(this_ + 0x244) = 0x12c;
            Actor_PlaySound(this_, 0x4003f, 0);
        }
        break;
    case 7:
        Chaser_ChaseTargetPlayer(this_, 1, 8);
        break;
    case 6:
        break;
    }
    if (*(s32*)(this_ + 0x270) < 0xff) *(s32*)(this_ + 0x270) += 1;
    if (*(s32*)(this_ + 0x250) == 0) {
        *(s32*)(this_ + 0x248) -= 1;
            if (*(s32*)(this_ + 0x248) == 0) {
            *(s32*)(this_ + 0x24c) += 1;
            if (*(s32*)(this_ + 0x24c) >= 4) *(s32*)(this_ + 0x24c) = 0;
            *(s32*)(this_ + 0x248) = 0x14;
        }
    } else {
        *(s32*)(this_ + 0x24c) = *(s32*)(this_ + 0x250) - 1;
    }
}
#pragma opt_dead_code reset
extern "C" void fn_802B8C44(u8* this_) {
    f32 f2 = lbl_80540AE4;
    f32 f3 = lbl_80540ACC;
    f32 f0 = lbl_80540AE0;
    f32 f1 = lbl_80540ADC;
    *(f32*)(this_ + 0x60) = f1;
    *(f32*)(this_ + 0x64) = f1;
    f1 = lbl_80540AE8;
    *(f32*)(this_ + 0x68) = f0;
    *(f32*)(this_ + 0x6c) = f0;
    f0 = lbl_80540AEC;
    *(s32*)(this_ + 0x244) = 0xb4;
    *(s32*)(this_ + 0x248) = 0x14;
    *(s32*)(this_ + 0x24c) = 0;
    *(s32*)(this_ + 0x250) = 0;
    *(f32*)(this_ + 0x260) = f3;
    *(f32*)(this_ + 0x268) = f2;
    *(f32*)(this_ + 0x264) = f1;
    *(f32*)(this_ + 0x26c) = f0;
    *(JGeometry::TVec3<f32>*)(this_ + 0x234) = *(JGeometry::TVec3<f32>*)(this_ + 0xc);
    *(s32*)(this_ + 0x270) = 0;
    *(s32*)(this_ + 0x274) = 0;
    *(s32*)(this_ + 0x298) = 4;
    *(s32*)(this_ + 0x280) = 0;
    for (s32 i = 0; i < 4; i++) {
        *(void**)(this_ + 0x2a0 + i * 4) = fn_801F6058(GetActorPool(), i);
    }
    *(s32*)(this_ + 0x27c) = 0;
    this_[0x196] = 1;
    *(s32*)(this_ + 0x230) = 0;
    Actor_PlaySound(this_, 0x4003f, 0);
    Hud_ShowMessage(gHud, 0x197, 0, 0);
}


