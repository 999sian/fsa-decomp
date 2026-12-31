// Game TU 801B3F60-801B4D0C (ZDCO). Function bodies adapted from EverydaySimpleDev/FSA-Decomp (CC0).
// Only functions that re-verify byte-exact are included; the rest remain asm.
#include "types.h"
extern const f32 lbl_8053EA08;
extern const f32 lbl_8053E9EC;
extern const f32 lbl_8053E9C0;
#include "std/math.h"
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JGeometry/Box.h"
#define GAME_ACTOR_USE_SDK_VEC
#include "Game/Actor.h"
extern const f64 lbl_8053E9D0;
extern const f64 lbl_8053E9D8;
extern const f64 lbl_8053E9E0;

static inline f32 zdcoSqrt(f32 x)
{
    static const double _half = .5f;
    static const double _three = 3.0f;
    if (x > 0.0f) {
        double xd = (double)x;
        double guess = __frsqrte(xd);
        guess = _half * guess * (_three - guess * guess * xd);
        guess = _half * guess * (_three - guess * guess * xd);
        return (f32)(xd * (_half * guess * (_three - guess * guess * xd)));
    } else if (x < 0.0) {
        return NAN;
    } else if (isnan(x)) {
        return NAN;
    } else {
        return x;
    }
}

extern "C" void __dt__5ActorFv(void* this_, int flag);
extern "C" void __dl__FPv(void* this_);
extern void* lbl_804A375C[];
extern "C" {
}

extern "C" void* fn_801B3F60(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        *(void**)this_ = lbl_804A375C;
        __dt__5ActorFv(this_, 0);
        if (freeFlag > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

extern "C" void fn_801B3FC0(void) {}

extern const f32 lbl_8053E9C4;
extern const f32 lbl_8053E9C8;
extern const f32 lbl_8053E9E8;
extern const f32 lbl_8053E9F0;
extern const f32 lbl_8053E9F4;
extern const f32 lbl_8053E9F8;
extern const f32 lbl_8053E9FC;
extern const f32 lbl_8053EA00;
extern const f32 lbl_8053EA04;
extern const s32 lbl_804A3740[];
extern char* gGraphicsMgr;
extern void* gGameContext;
extern "C" void* GetAreaManager();
extern "C" void setRoomSwitch(void*, s32, s32, s32);
extern "C" void AreaManager_ShakeRoom(void*, s32, s32, f32, f32);
extern "C" void Players_OfferInteractionInArea(f32*, s32, s32, s32, s32);
extern "C" void PlayerMgr_OfferInteraction(s32, s32, s32, s32, s32);
extern "C" s32 Talk_GetRequestingPlayer(s32);
extern "C" u8 fn_802300EC(s32);
extern "C" u8 Msg_OpenMessage(s32, s32, s32, s32, JGeometry::TVec3<f32>, s32);
extern "C" u8 Talk_PollMessageDone(s32);
extern "C" u8 Talk_TryEndInteraction(s32, s32);
extern "C" u8 Talk_IsFinished(s32, s32);
extern "C" void Actor_FindNearestPlayer(void*, s32, u16*, s32*, f32*, s32*, s32, s32);
extern "C" u8 Player_IsEnabled(s32);
extern "C" s32 ResolveLinkedPlayerIndex(s32);
extern "C" s32 GetPlayerRoom(s32);
extern "C" u8 Players_GetField_0x454(s32);
extern "C" u8 Player_IsGrabbed(s32);
extern "C" u8 fn_80236B50(s32);
extern "C" u8 Players_GetResolvedField_0xce8(s32);
extern "C" JGeometry::TVec3<f32>* GetPlayerPosition(s32);
extern "C" s32 Game_CountActivePlayers(void*);
extern "C" void* GetActorPool();
extern "C" s32 fn_801F68E0(void*);
extern "C" void fn_801F6884(void*);
extern "C" void fn_80230C6C(s32);
extern "C" void Actor_PlayJingle(void*, s32);
extern "C" void Actor_PlaySound(void*, s32, s32);
extern "C" void* getInstance__10ScreenFadeFv();
extern "C" void fn_80119998(void*, s32, s32, s32, s32, s32, s32, s32);
extern "C" void PlayPlayerSoundByIndex(s32, s32);
extern "C" void fn_80236554(s32, s32, s32);
extern "C" void AreaManager_SetDestination(void*, s32, s32);
extern "C" void fn_802DBD60(void*);

static inline void zdcoPlaySound(u8* p) {
    int n = *(s32*)(p + 0x254);
    if (n != 0) setRoomSwitch(GetAreaManager(), n, 1, 0xff);
}
#pragma opt_lifetimes off
extern "C" void fn_801B3FC4(u8* p) {
    s32 finalIndex;
    s32 n;
    s32 quad = -1;
    f32 dist = 0.0f;
    JGeometry::TVec3<f32> v;
    switch (*(s32*)(p + 0x230)) {
    case 0:
        if (*(s32*)(p + 0x25c) == 0) break;
        if ((u8)((Actor*)p)->v11()) {
            n = *(s32*)(p + 0x254);
            if (n != 0) setRoomSwitch(GetAreaManager(), n, 1, 0xff);
            *(u16*)(p + 0x94) = 1;
            break;
        }
        *(u16*)(p + 0x94) = 0;
        {
            f32 box[4];
            box[0] = *(f32*)(p + 0x70);
            box[1] = *(f32*)(p + 0x74);
            box[2] = *(f32*)(p + 0x78);
            box[3] = *(f32*)(p + 0x7c);
            box[0] += *(f32*)(p + 0x26c);
            box[1] += *(f32*)(p + 0x270);
            box[2] += *(f32*)(p + 0x26c);
            box[3] += *(f32*)(p + 0x270);
            Players_OfferInteractionInArea(box, *(s32*)(p + 0x4), *(s32*)(p + 0x198), 0, 0);
        }
        *(s32*)(p + 0x248) = Talk_GetRequestingPlayer(*(s32*)(p + 0x198));
        if (*(s32*)(p + 0x248) >= 0 && fn_802300EC(*(s32*)(p + 0x248))) {
            JGeometry::TVec3<f32> pos = *(JGeometry::TVec3<f32>*)(p + 0xc);
            pos.y -= lbl_8053E9C4;
            s32 handle=*(s32*)(p+0x198);
            s32 room=*(s32*)(p+4);
            if (Msg_OpenMessage(*(s32*)(p + 0x248), lbl_804A3740[*(s32*)(p + 0x258)], handle, room, pos, 0)) {
                *(s32*)(p + 0x230) = 3;
            }
        }
        break;
    case 1:
        if (*(s32*)(p + 0x25c) == 0) break;
        ((Actor*)p)->v10(0xff, 1);
        *(s32*)(p + 0x230) = 10;
        break;
    case 2:
        if (*(s32*)(p + 0x25c) == 0) break;
        if (!(u8)((Actor*)p)->v11()) {
            n = *(s32*)(p + 0x254);
            if (n != 0) setRoomSwitch(GetAreaManager(), n, 1, 0xff);
            *(u16*)(p + 0x94) = 1;
            break;
        }
        *(u16*)(p + 0x94) = 0;
        break;
    case 3:
        PlayerMgr_OfferInteraction(*(s32*)(p + 0x248), *(s32*)(p + 0x4), *(s32*)(p + 0x198), 1, 0);
        if (Talk_PollMessageDone(*(s32*)(p + 0x248)) && Talk_TryEndInteraction(*(s32*)(p + 0x248), *(s32*)(p + 0x198))) {
            *(s32*)(p + 0x230) = 0;
        }
        break;
    case 4:
        if (*(s32*)(p + 0x25c) == 0) break;
        Actor_FindNearestPlayer(p, *(s32*)(p + 0x198), 0, &quad, &dist, 0, 0, 0);
        if (*(s32*)(p + 0x250) == 3) {
            if (quad < 0) break;
            if (!(dist > lbl_8053E9C8)) goto activate;
            break;
        } else {
            s32 i;
            s32 cnt;
            i = 0;
            cnt = 0;
            for (; i < 4; i++) {
                if (Player_IsEnabled(i) && i == ResolveLinkedPlayerIndex(i)) {
                    n = *(s32*)(p + 0x4);
                    if (n == GetPlayerRoom(i) && !Players_GetField_0x454(i) &&
                        !Player_IsGrabbed(i) && !fn_80236B50(i) && !Players_GetResolvedField_0xce8(i)) {
                        f32 dx = GetPlayerPosition(i)->x - *(f32*)(p + 0xc);
                        f32 dy = GetPlayerPosition(i)->y - *(f32*)(p + 0x10);
                        if (zdcoSqrt(dx * dx + dy * dy) < lbl_8053E9E8) cnt++;
                    }
                }
            }
            if (cnt < Game_CountActivePlayers(gGameContext)) break;
            if (quad < 0) break;
            if (dist > lbl_8053E9C8) break;
        }
activate:
        if (*(s32*)(p + 0x258) == 0) {
            n = *(s32*)(p + 0x254);
            if (n != 0) setRoomSwitch(GetAreaManager(), n, 1, 0xff);
            p[0x11c] = 0;
            break;
        }
        *(s32*)(p + 0x230) = 5;
    case 5: {
        s32 i;
        if (!fn_801F68E0(GetActorPool())) break;
        for (i = 0; i < 4; i++) fn_80230C6C(i);
        *(s32*)(p + 0x230) = 6;
    }
    case 6: {
        u8* c;
        f32 box[4];
        v.set(*(JGeometry::TVec3<f32>*)(p + 0xc));
        v.y -= lbl_8053E9EC;
        c = *(u8**)(gGraphicsMgr + 0x24);
        if (c[0x840] == 0) {
            c[0x840] = 1;
            *(f32*)(c + 0x84c) = v.x;
            *(f32*)(c + 0x844) = v.x;
            *(f32*)(c + 0x850) = v.y;
            *(f32*)(c + 0x848) = v.y;
            *(f32*)(c + 0x854) = lbl_8053E9F0;
            *(f32*)(c + 0x1d4) = lbl_8053E9F4;
            *(f32*)(c + 0x1d8) = lbl_8053E9F4;
        }
        c = *(u8**)(gGraphicsMgr + 0x30);
        if (c[0x284] == 0) {
            c[0x284] = 1;
            *(f32*)(c + 0x28c) = lbl_8053E9F8;
        }
        f32 height;
        f32 zero;
        box[0] = lbl_8053EA00;
        box[1] = lbl_8053EA00;
        box[2] = lbl_8053E9E8;
        box[3] = lbl_8053E9E8;
        zero = lbl_8053E9C0;
        v.y = zero;
        v.z = zero;
        v.x = zero;
        height = *(f32*)&lbl_8053E9FC;
        box[0] += *(f32*)(p + 0x26c);
        box[1] += *(f32*)(p + 0x270);
        box[2] += *(f32*)(p + 0x26c);
        box[3] += *(f32*)(p + 0x270);
        v.y = height;
        Players_OfferInteractionInArea(box, *(s32*)(p + 0x4), *(s32*)(p + 0x198), 0, 0);
        *(s32*)(p + 0x248) = Talk_GetRequestingPlayer(*(s32*)(p + 0x198));
        if (*(s32*)(p + 0x248) < 0) *(s32*)(p + 0x248) = 0;
        s32 handle=*(s32*)(p+0x198);
        s32 room=*(s32*)(p+4);
        if (Msg_OpenMessage(*(s32*)(p + 0x248), lbl_804A3740[*(s32*)(p + 0x258)], handle, room, v, 0x4102)) {
            *(s32*)(p + 0x230) = 7;
        }
        break;
    }
    case 7: {
        u8* c;
        v.set(*(JGeometry::TVec3<f32>*)(p + 0xc));
        v.y -= lbl_8053E9EC;
        c = *(u8**)(gGraphicsMgr + 0x24);
        if (c[0x840] == 0) {
            c[0x840] = 1;
            *(f32*)(c + 0x84c) = v.x;
            *(f32*)(c + 0x844) = v.x;
            *(f32*)(c + 0x850) = v.y;
            *(f32*)(c + 0x848) = v.y;
            *(f32*)(c + 0x854) = lbl_8053E9F0;
            *(f32*)(c + 0x1d4) = lbl_8053E9F4;
            *(f32*)(c + 0x1d8) = lbl_8053E9F4;
        }
        c = *(u8**)(gGraphicsMgr + 0x30);
        if (c[0x284] == 0) {
            c[0x284] = 1;
            *(f32*)(c + 0x28c) = lbl_8053E9F8;
        }
        PlayerMgr_OfferInteraction(*(s32*)(p + 0x248), *(s32*)(p + 0x4), *(s32*)(p + 0x198), 0, 0);
        if (Talk_IsFinished(*(s32*)(p + 0x248), *(s32*)(p + 0x198))) {
            if (*(s32*)(p + 0x250) == 3) {
                fn_801F6884(GetActorPool());
                n = *(s32*)(p + 0x254);
                if (n != 0) setRoomSwitch(GetAreaManager(), n, 1, 0xff);
                p[0x11c] = 0;
                break;
            }
            *(s32*)(p + 0x234) = 0x5a;
            *(s32*)(p + 0x230) = 8;
        }
        break;
    }
    case 8:
        if (*(s32*)(p + 0x234) != 0) {
            AreaManager_ShakeRoom(GetAreaManager(), *(s32*)(p + 0x4), 0, lbl_8053EA04, 0.0f);
            Actor_PlayJingle(p, 0x50);
            if (*(s32*)(p + 0x234) == 1) {
                ((Actor*)p)->v10(0xff, 1);
            }
        } else if (!(u8)((Actor*)p)->v11()) {
            s32 i;
            AreaManager_ShakeRoom(GetAreaManager(), *(s32*)(p + 0x4), 0, lbl_8053EA04, 0.0f);
            Actor_PlayJingle(p, 0x50);
            fn_801F6884(GetActorPool());
            n = *(s32*)(p + 0x254);
            if (n != 0) setRoomSwitch(GetAreaManager(), n, 1, 0xff);
            fn_80119998(getInstance__10ScreenFadeFv(), 0xc8, 0, 2, 0, 0, 0x64, 0);
            Actor_PlaySound(p, 0x400b7, 0);
            for (i = 0; i < 4; i++) PlayPlayerSoundByIndex(i, 0x10003);
            *(s32*)(p + 0x234) = 0xc8;
            *(s32*)(p + 0x230) = 9;
        }
        break;
    case 9: {
        u8* c;
        u8* c2;
        c = *(u8**)(gGraphicsMgr + 0x24);
        v.set(*(JGeometry::TVec3<f32>*)(p + 0xc));
        if (c[0x7f5] == 0) {
            c[0x7f4] = 1;
            *(s32*)(c + 0x7f8) = 4;
            *(f32*)(c + 0x7fc) = *(f32*)(p + 0xc);
            *(f32*)(c + 0x800) = *(f32*)(p + 0x10);
            *(f32*)(c + 0x804) = *(f32*)(p + 0x14);
            c[0x7f6] = 0;
        }
        c2 = *(u8**)(gGraphicsMgr + 0x30);
        if (c2[0x284] == 0) {
            c2[0x284] = 1;
            *(f32*)(c2 + 0x28c) = lbl_8053E9F8;
        }
        AreaManager_ShakeRoom(GetAreaManager(), *(s32*)(p + 0x4), 0, lbl_8053EA04, 0.0f);
        Actor_PlayJingle(p, 0x50);
        if (*(s32*)(p + 0x234) != 0) break;
        {
            
            for (finalIndex = 0; finalIndex < 4; finalIndex++) {
                if (Player_IsEnabled(finalIndex)) {
                    s32 room = *(s32*)(p + 0x4);
                    if (room == GetPlayerRoom(finalIndex)) fn_80236554(finalIndex, 0x20, 0);
                }
            }
        }
        AreaManager_SetDestination(GetAreaManager(), 0, 9);
        fn_802DBD60(GetAreaManager());
        break;
    }
    case 10:
        break;
    }
    if (*(s32*)(p + 0x234) > 0) (*(s32*)(p + 0x234))--;
    if (*(s32*)(p + 0x238) > 0) (*(s32*)(p + 0x238))--;
    if (*(s32*)(p + 0x23c) > 0) (*(s32*)(p + 0x23c))--;
}
#pragma opt_lifetimes reset

extern "C" void fn_801B49DC(u8* this_) {
    *(f32*)(this_ + 0x60) = lbl_8053EA08;
    *(f32*)(this_ + 0x64) = lbl_8053EA08;
    *(f32*)(this_ + 0x68) = lbl_8053E9EC;
    *(f32*)(this_ + 0x6c) = lbl_8053E9EC;
    *(f32*)(this_ + 0x70) = lbl_8053EA08;
    *(f32*)(this_ + 0x74) = lbl_8053EA08;
    *(f32*)(this_ + 0x78) = lbl_8053E9EC;
    *(f32*)(this_ + 0x7c) = lbl_8053E9EC;
    *(s32*)(this_ + 0x240) = 0;
    *(s32*)(this_ + 0x244) = 0;
    *(s32*)(this_ + 0x248) = 0;
    *(s32*)(this_ + 0x234) = 0;
    *(s32*)(this_ + 0x238) = 0;
    *(s32*)(this_ + 0x23c) = 0;
    *(s32*)(this_ + 0x250) = *(u32*)(this_ + 0x90) & 0xff;
    *(s32*)(this_ + 0x254) = (*(u32*)(this_ + 0x90) >> 22) & 0x1f;
    *(s32*)(this_ + 0x258) = (*(u32*)(this_ + 0x90) >> 8) & 0xf;
    *(s32*)(this_ + 0x24c) = 0;
    *(f32*)(this_ + 0x26c) = *(f32*)(this_ + 0xc);
    *(f32*)(this_ + 0x270) = *(f32*)(this_ + 0x10);
    *(f32*)(this_ + 0x274) = *(f32*)(this_ + 0x14);
    *(f32*)(this_ + 0x44) = lbl_8053E9C0;
    *(f32*)(this_ + 0x40) = lbl_8053E9C0;
    *(f32*)(this_ + 0x3c) = lbl_8053E9C0;
    *(s32*)(this_ + 0x25c) = 0;
    *(u16*)(this_ + 0x94) = 0;
    this_[0x1a8] = 0;
    switch (*(s32*)(this_ + 0x250)) {
    case 0:
        *(s32*)(this_ + 0x230) = 0;
        break;
    case 2:
        *(s32*)(this_ + 0x230) = 1;
        break;
    case 1:
        *(s32*)(this_ + 0x230) = 2;
        break;
    case 3:
    case 7:
        *(s32*)(this_ + 0x230) = 4;
        break;
    default:
        *(s32*)(this_ + 0x230) = 10;
        break;
    }
}

// Initialize each of the nine shared JAS pools once and register its destructor.
#include "JSystem/JAudio/JASFakeMatchFSA.h"
