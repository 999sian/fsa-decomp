// ANHO_80102278: .text 0x80102278-0x8010307C (actor ANHO)
// Function bodies adapted from EverydaySimpleDev/FSA-Decomp (CC0).
#include "Game/RegionalOffsets.h"
#include "types.h"
#define GAME_ACTOR_USE_SDK_VEC
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JMath/JMath.h"
#include "Game/Actor.h"

// ---- from Game/fn_80102278_dtor.cpp

extern "C" void __dt__5ActorFv(void* this_, int flag);
#ifndef dtor_80084580
#define dtor_80084580(p) (::operator delete(p))
#endif
extern void* lbl_8049C970[];

extern "C" void* fn_80102278(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        *(void**)this_ = lbl_8049C970;
        __dt__5ActorFv(this_, 0);
        if (freeFlag > 0) {
            dtor_80084580(this_);
        }
    }
    return this_;
}

extern "C" void Actor_DrawSobSprite(void* this_, const char* name, s32 idx, s32, s32, s32, s32, f32, f32);
extern "C" void QueueMenuNumber(void* mgr, s32 t, s32 a, s32 b, s32 c, s32 d, f32, f32, f32);
extern char lbl_80463BB8[];
extern void* gHud;
extern const f32 lbl_8053C1A8;
extern const f32 lbl_8053C1AC;
extern const f32 lbl_8053C1B0;
extern const f32 lbl_8053C1B4;

extern "C" void fn_801022D8(char* p) {
    Actor_DrawSobSprite(p, lbl_80463BB8, 0x311 + ((u8*)p)[0x235] * 2 + *(s32*)(p + 0x238), 0, 0, 0, 0, lbl_8053C1A8, lbl_8053C1A8);
    if (*(s32*)(p + 0x230) == 4 || *(s32*)(p + 0x230) == 5 || *(s32*)(p + 0x230) == 6) {
        QueueMenuNumber(gHud, *(s32*)(p + 0x240) / 60, 0xff, 0, 2, 1, lbl_8053C1AC, lbl_8053C1B0, lbl_8053C1B4);
    }
}

extern const f32 lbl_8053C1B8;
extern const f32 lbl_8053C1BC;
extern const f32 lbl_8053C1C0;
extern const u8 lbl_80539EB8[2];
extern char* gGraphicsMgr;
extern char* gSoundMgr;
extern "C" void Players_RegisterArea(void*,int,int);
extern "C" void Players_OfferInteractionInArea(void*,int,int,int,int);
extern "C" int Talk_GetRequestingPlayer(int);
extern "C" u8 fn_802300EC(int);
extern "C" u8 Msg_OpenMessage(int,int,int,int,const JGeometry::TVec3<f32>&,int);
extern "C" void fn_802308E0(int);
extern "C" void Actor_GetNearestTargetablePlayerDir(void*,void*,f32*,int);
extern "C" u8 Talk_PollMessageDone(int);
extern "C" int fn_8037EFB4(int);
extern "C" int Players_GetForceGems(int);
extern "C" void fn_8038470C(int,int);
extern "C" int fn_802373EC(int);
extern "C" int fn_8023725C(int);
extern "C" void fn_802372F8(int,int,int);
extern "C" u8 IsPlayerLinked(int);
extern "C" void fn_8023619C(int,int);
extern "C" int fn_80236100(int);
extern "C" u8 Talk_IsFinished(int,int);
extern "C" void Players_SetAllHoldMode(int);
extern "C" int GetPlayerRoom(int);
extern "C" void PlayerMgr_OfferInteraction(int,int,int,int,int);
extern "C" void fn_8022B148();
extern "C" void Actor_PlayJingle(void*,int);
extern "C" void Sound_StartBgm(void*,int,int,int);
extern "C" void* GetAreaManager();
extern "C" void setRoomSwitch(void*,int,int,int);
extern "C" void Sound_SetBgmTempoMode(void*,int);
extern "C" u8 Players_TryHoldAll();
extern "C" void Camera_AddFocusPoint(void*,void*);
extern "C" void fn_8022B130();
extern "C" u8 Talk_TryEndInteraction(int,int);
extern const u8 lbl_80539EB8[2];
static inline u8 anhoStartMessage(const int player, const int message, const int handle, const int room, JGeometry::TVec3<f32>& copy, const JGeometry::TVec3<f32>& pos, int mode) {
    copy = pos;
    return Msg_OpenMessage(player, message, handle, room, copy, mode);
}

#pragma push
#pragma opt_lifetimes off
extern "C" void fn_80102398(char* p) {
    int best;
    char* q;
    int* delta;
    char* scoreActor;
    int* deltaBase;
    int iA;
    JGeometry::TVec3<f32> pos(*(Vec*)(p + 0xC));
    pos.y -= lbl_8053C1B8;
    JGeometry::TVec3<f32> cam(*(Vec*)(p + 0xC));
    f32 box[4];
    JGeometry::TVec3<f32> temp0, temp1, temp2;
    JGeometry::TVec3<f32> dir;
    int diffs[4];
    JGeometry::TVec3<f32> dir2;
    f32 dist;
    f32 dist2;
    box[0] = *(f32*)(p + 0x60);
    box[1] = *(f32*)(p + 0x64);
    box[2] = *(f32*)(p + 0x68);
    box[3] = *(f32*)(p + 0x6C);
    box[0] += *(f32*)(p + 0xC);
    box[1] += *(f32*)(p + 0x10);
    box[2] += *(f32*)(p + 0xC);
    box[3] += *(f32*)(p + 0x10);
    Players_RegisterArea(box, *(s32*)(p + 0x4), *(s32*)(p + 0x198));
    ++((u8*)p)[0x234];
    if (((u8*)p)[0x234] == lbl_80539EB8[*(s32*)(p + 0x238)]) {
        ++*(s32*)(p + 0x238);
        if (*(s32*)(p + 0x238) == 2) *(s32*)(p + 0x238) = 0;
        ((u8*)p)[0x234] = 0;
    }
    switch (*(s32*)(p + 0x230)) {
    case 0:
        Players_OfferInteractionInArea(box, *(s32*)(p + 0x4), *(s32*)(p + 0x198), 1, 0);
        *(s32*)(p + 0x23c) = Talk_GetRequestingPlayer(*(s32*)(p + 0x198));
        if (*(s32*)(p + 0x23c) >= 0 && fn_802300EC(*(s32*)(p + 0x23c))) {
            s32 message = ((u8*)p)[0x236] == 1 ? 0x32E : 0x32E;
            s32 handle0 = *(s32*)(p+0x198);
            s32 room0 = *(s32*)(p+4);
            if (Msg_OpenMessage(*(s32*)(p + 0x23c), message, handle0, room0, (temp0 = pos, temp0), 0)) {
                for (iA = 0; iA < 4; iA++) fn_802308E0(iA);
                *(s32*)(p + 0x230) = 1;
                *(s32*)(p + 0x244) = 0;
                Actor_GetNearestTargetablePlayerDir(p, &dir, &dist, *(s32*)(p + 0x23c) + 1);
                if (dist < lbl_8053C1BC) {
                    f32 radians = JMath::atanTable_.atan2_(-dir.x, -dir.y);
                    u32 angle = (u16)(radians * lbl_8053C1C0);
                    if (angle < 0x2000 || angle >= 0xE000) ((u8*)p)[0x235] = 3;
                    else if (angle >= 0x2000 && angle < 0x6000) ((u8*)p)[0x235] = 1;
                    else if (angle >= 0x6000 && angle <= 0xA000) ((u8*)p)[0x235] = 2;
                    else ((u8*)p)[0x235] = 0;
                }
            }
        }
        break;
    case 1:
        { char* c = *(char**)(gGraphicsMgr + 0x24);
        if (((u8*)c)[0x7F5] == 0) {
            ((u8*)c)[0x7F4] = 1;
            *(s32*)(c + 0x7F8) = 4;
            *(f32*)(c + 0x7FC) = cam.x;
            *(f32*)(c + 0x800) = cam.y;
            *(f32*)(c + 0x804) = cam.z;
            ((u8*)c)[0x7F6] = 0;
        } }
        Players_OfferInteractionInArea(box, *(s32*)(p + 0x4), *(s32*)(p + 0x198), 1, 0);
        if (Talk_PollMessageDone(*(s32*)(p + 0x23c))) {
            switch (fn_8037EFB4(*(s32*)(p + 0x23c))) {
            case 0:
                if (((u8*)p)[0x236] == 1 && Players_GetForceGems(*(s32*)(p + 0x23c)) < 0) {
                    fn_8038470C(*(s32*)(p + 0x23c), 0x333);
                    *(s32*)(p + 0x230) = 2; *(s32*)(p + 0x244) = 0;
                } else {
                    fn_8038470C(*(s32*)(p + 0x23c), ((u8*)p)[0x236] == 1 ? 0x32F : 0x32F);
                    struct S { static inline void save(char* p, char*& q) {
                        int i;
                        for (i = 0, q = p; i < 4; i++, q += 4) {
                            *(s32*)(q+0x254) = fn_802373EC(i);
                            *(s32*)(q+0x264) = fn_8023725C(i);
                            fn_802372F8(i,9,2);
                        }
                    } };
                    *(s32*)(p + 0x230) = 3; *(s32*)(p + 0x244) = 0;
                    S::save(p, q);
                    iA=0;
                    q=p;
                    for (;iA<4;iA++,q+=4) {
                        if (!IsPlayerLinked(iA)) {
                            fn_8023619C(iA,-100);
                            *(s32*)(q+0x274) = fn_80236100(iA);
                        }
                    }
                }
                break;
            case 1:
                fn_8038470C(*(s32*)(p + 0x23c),0x330);
                *(s32*)(p + 0x230) = 2; *(s32*)(p + 0x244) = 0;
                break;
            }
        }
        break;
    case 2:
        { char* c = *(char**)(gGraphicsMgr + 0x24);
        if (((u8*)c)[0x7F5] == 0) {
            ((u8*)c)[0x7F4] = 1;
            *(s32*)(c + 0x7F8) = 4;
            *(f32*)(c + 0x7FC) = cam.x;
            *(f32*)(c + 0x800) = cam.y;
            *(f32*)(c + 0x804) = cam.z;
            ((u8*)c)[0x7F6] = 0;
        } }
        Players_OfferInteractionInArea(box, *(s32*)(p + 0x4), *(s32*)(p + 0x198), 1, 0);
        if (Talk_IsFinished(*(s32*)(p + 0x23c), *(s32*)(p + 0x198))) {
            *(s32*)(p + 0x230) = 0; *(s32*)(p + 0x244) = 0; Players_SetAllHoldMode(0);
        }
        break;
    case 3:
        { char* c = *(char**)(gGraphicsMgr + 0x24);
        if (((u8*)c)[0x7F5] == 0) {
            ((u8*)c)[0x7F4] = 1;
            *(s32*)(c + 0x7F8) = 4;
            *(f32*)(c + 0x7FC) = cam.x;
            *(f32*)(c + 0x800) = cam.y;
            *(f32*)(c + 0x804) = cam.z;
            ((u8*)c)[0x7F6] = 0;
        } }
        PlayerMgr_OfferInteraction(*(s32*)(p + 0x23c), GetPlayerRoom(0), *(s32*)(p + 0x198),0,0);
        if (Talk_IsFinished(*(s32*)(p + 0x23c), *(s32*)(p + 0x198))) {
            *(s32*)(p + 0x230) = 4; *(s32*)(p + 0x244) = 0; *(s32*)(p + 0x240) = 3600;
            Players_SetAllHoldMode(0); fn_8022B148(); Actor_PlayJingle(p,0x3A);
            *(s32*)(p + 0x248) = *(s32*)(gSoundMgr + SOUND_CURRENT_BGM);
            Sound_StartBgm(gSoundMgr,0x1000007,1,0);
            setRoomSwitch(GetAreaManager(),*(s32*)(p + 0x24c),1,255);
        }
        break;
    case 4:
        --*(s32*)(p + 0x240);
        if (*(s32*)(p + 0x240) / 60 <= 10 && *(s32*)(p + 0x240) % 60 == 59) {
            Actor_PlayJingle(p,0x3F);
            Sound_SetBgmTempoMode(gSoundMgr,1);
        }
        if (*(s32*)(p + 0x240) == 0) {
            ((u8*)p)[0x250] = Players_TryHoldAll();
            *(s32*)(p + 0x230)=5; *(s32*)(p + 0x244)=0;
            Actor_PlayJingle(p,0x3B); ((u8*)p)[0x235]=2;
            setRoomSwitch(GetAreaManager(),*(s32*)(p + 0x24c),0,255);
            Sound_SetBgmTempoMode(gSoundMgr,0);
        }
        break;
    case 5:
        Camera_AddFocusPoint(*(void**)(gGraphicsMgr+0x24),p+0xC);
        ++*(s32*)(p + 0x244);
        if (((u8*)p)[0x250] == 0) ((u8*)p)[0x250] = Players_TryHoldAll();
        if (*(s32*)(p + 0x244) > 50 && ((u8*)p)[0x250] == 1) {
            PlayerMgr_OfferInteraction(0,GetPlayerRoom(0),*(s32*)(p + 0x198),0,0);
            if (Talk_GetRequestingPlayer(*(s32*)(p + 0x198)) == 0) {
                s32 handle1 = *(s32*)(p+0x198);
                s32 room1 = *(s32*)(p+4);
                Msg_OpenMessage(0,0x331,handle1,room1,(temp1 = pos, temp1),2);
                *(s32*)(p + 0x230)=6; *(s32*)(p + 0x244)=0; fn_8022B130();
            }
        }
        break;
    case 6:
        Camera_AddFocusPoint(*(void**)(gGraphicsMgr+0x24),p+0xC);
        PlayerMgr_OfferInteraction(0,GetPlayerRoom(0),*(s32*)(p + 0x198),0,0);
        if (Talk_PollMessageDone(0) && Talk_TryEndInteraction(0,*(s32*)(p + 0x198))) {
            ((Actor*)p)->v10(255,1);
            *(s32*)(p + 0x230)=7; *(s32*)(p + 0x244)=0; Players_SetAllHoldMode(0);
            struct L { static inline void best(char* p, int* deltas, char*& q, int*& d, int& best) {
                best = -10000;
                int i;
                for (i = 0, d = deltas, q = p; i < 4; i++, d++, q += 4) {
                    *d = 0;
                    if (!IsPlayerLinked(i)) {
                        *d = fn_80236100(i) - *(s32*)(q + 0x274);
                        if (*d > best) best = *d;
                    }
                }
            }
            static inline void restore(char* p, int*& deltas, char*& q, int*& d, int& bestDelta) {
                int i;
                best(p, deltas, q, d, bestDelta);
                q = p;
                for (i = 0; i < 4; i++, deltas++, q += 4) {
                    if (!IsPlayerLinked(i) && bestDelta != *deltas)
                        fn_802372F8(i, *(s32*)(q + 0x254), *(s32*)(q + 0x264));
                }
            } };
            deltaBase = diffs;
            L::restore(p, deltaBase, scoreActor, delta, best);
            Sound_StartBgm(gSoundMgr,*(s32*)(p+0x248),1,0);
        }
        break;
    case 7:
        Players_OfferInteractionInArea(box, *(s32*)(p+4), *(s32*)(p+0x198), 1, 0);
        *(s32*)(p+0x23C)=Talk_GetRequestingPlayer(*(s32*)(p+0x198));
        if (*(s32*)(p+0x23C)>=0) {
            s32 handle2=*(s32*)(p+0x198);
            s32 room2=*(s32*)(p+4);
            if (Msg_OpenMessage(*(s32*)(p+0x23C),0x332,handle2,room2,(temp2 = pos, temp2),0)) {
            *(s32*)(p+0x230)=8; *(s32*)(p+0x244)=0;
                Actor_GetNearestTargetablePlayerDir(p, &dir2, &dist2, *(s32*)(p + 0x23c) + 1);
                if (dist2 < lbl_8053C1BC) {
                    f32 radians = JMath::atanTable_.atan2_(-dir2.x, -dir2.y);
                    u32 angle = (u16)(radians * lbl_8053C1C0);
                    if (angle < 0x2000 || angle >= 0xE000) ((u8*)p)[0x235] = 3;
                    else if (angle >= 0x2000 && angle < 0x6000) ((u8*)p)[0x235] = 1;
                    else if (angle >= 0x6000 && angle <= 0xA000) ((u8*)p)[0x235] = 2;
                    else ((u8*)p)[0x235] = 0;
                }
        }
        }
        break;
    case 8:
        Players_OfferInteractionInArea(box, *(s32*)(p+4), *(s32*)(p+0x198), 1, 0);
        if (Talk_IsFinished(*(s32*)(p+0x23C),*(s32*)(p+0x198))) {
            *(s32*)(p+0x230)=7; *(s32*)(p+0x244)=0;
        }
        break;
    }
}
#pragma pop
struct AnhoRandom {
    u32 seed;
    u32 get() {
        seed = seed * 0x19660d + 0x3c6ef35f;
        return seed;
    }
    f32 get_ufloat_1() {
        union { f32 f; u32 s; } out;
        out.s = (get() >> 9) | 0x3f800000;
        return out.f - lbl_8053C1A8;
    }
};
struct AnhoGame { u8 pad[GAME_RNG_SEED]; AnhoRandom rnd; };
class AnhoVBase {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10();
    virtual bool isFlag();
};
extern AnhoGame* gGameContext;
extern "C" u8 Game_CountActivePlayers(AnhoGame* game);
extern const f32 lbl_8053C1C4;
extern const f32 lbl_8053C1C8;
extern const f32 lbl_8053C1CC;

extern "C" void fn_80102D34(char* p) {
    *(f32*)(p + 0x60) = lbl_8053C1C4;
    *(f32*)(p + 0x64) = lbl_8053C1C4;
    *(f32*)(p + 0x68) = lbl_8053C1C8;
    *(f32*)(p + 0x6c) = lbl_8053C1C8;
    p[0x235] = 1;
    *(s32*)(p + 0x238) = 0;
    p[0x234] = 0;
    *(s32*)(p + 0x23c) = -1;
    p[0x236] = Game_CountActivePlayers(gGameContext);
    *(s32*)(p + 0x24c) = (s32)(lbl_8053C1CC * gGameContext->rnd.get_ufloat_1()) + 0x10;
    if (*(s32*)(p + 0x24c) == 0x14) {
        *(s32*)(p + 0x24c) = 0x13;
    }
    *(s32*)(p + 0x274) = 0;
    *(s32*)(p + 0x278) = 0;
    *(s32*)(p + 0x27c) = 0;
    *(s32*)(p + 0x280) = 0;
    if (((AnhoVBase*)p)->isFlag()) {
        *(s32*)(p + 0x230) = 7;
        *(s32*)(p + 0x244) = 0;
    } else {
        *(s32*)(p + 0x230) = 0;
        *(s32*)(p + 0x244) = 0;
    }
}

// This include generates ANHO's startup routine, which initializes the nine shared JAS pools
// and registers their destructors only if another translation unit hasn't already done so.
#include "JSystem/JAudio/JASFakeMatchFSA.h"
