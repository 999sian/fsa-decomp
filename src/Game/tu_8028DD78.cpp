#define GAME_ACTOR_USE_SDK_VEC
#include "types.h"
#include "Game/Actor.h"
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JGeometry/Box.h"


extern "C" char __vt__4RASN[];
extern "C" void __dt__5ActorFv(void* this_, int flag);
extern "C" void __dl__FPv(void* p);
extern "C" void* fn_8028DD78(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        *(void**)this_ = __vt__4RASN;
        __dt__5ActorFv(this_, 0);
        if (freeFlag > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

extern "C" f32* GetPlayerPosition(s32 index);
extern "C" s32 Game_CountActivePlayers(s32 value);
extern "C" s32 fn_8022E970(s32 value);
extern "C" u8 IsPlayerLinked(s32 index);
extern "C" s32 GetLinkedOrOwnPlayerIndex(s32 index);
extern "C" s32 GetPlayerLinkTargetIndex(s32 value);
extern "C" s32 gGameContext;
// Orders players along the formation axis and places linked players beside their targets.
extern "C" void fn_8028DDD8(u8* formationActor, s32* playerOrder) {
    f32 axisPositions[4];
    f32* axisPosition;
    s32 index;
    s32 orderIndex;
    s32 writeIndex;
    s32 playerIndex;

    axisPosition = axisPositions;
    for (index = 0; index < 4; index++, axisPosition++) {
        s32 formationKind = *(s32*)(formationActor + 0x90) & 0xf;
        if (formationKind == 6 || formationKind == 7) {
            *axisPosition = GetPlayerPosition(index)[1];
        } else {
            *axisPosition = GetPlayerPosition(index)[0];
        }
    }

    switch (Game_CountActivePlayers(gGameContext)) {
    case 2:
        writeIndex = 1;
        if (axisPositions[0] <= axisPositions[1]) {
            playerOrder[0] = 0;
            if (fn_8022E970(0) > 1) {
                for (index = 0; index < 4; index++) {
                    if (IsPlayerLinked(index) && GetLinkedOrOwnPlayerIndex(index) == 0) {
                        playerOrder[writeIndex++] = index;
                    }
                }
            }
            playerOrder[writeIndex++] = 1;
            if (fn_8022E970(1) > 1) {
                for (index = 0; index < 4; index++) {
                    if (IsPlayerLinked(index) && GetLinkedOrOwnPlayerIndex(index) == 1) {
                        playerOrder[writeIndex++] = index;
                    }
                }
            }
        } else {
            playerOrder[0] = 1;
            if (fn_8022E970(1) > 1) {
                for (index = 0; index < 4; index++) {
                    if (IsPlayerLinked(index) && GetLinkedOrOwnPlayerIndex(index) == 1) {
                        playerOrder[writeIndex++] = index;
                    }
                }
            }
            playerOrder[writeIndex++] = 0;
            if (fn_8022E970(0) > 1) {
                for (index = 0; index < 4; index++) {
                    if (IsPlayerLinked(index) && GetLinkedOrOwnPlayerIndex(index) == 0) {
                        playerOrder[writeIndex++] = index;
                    }
                }
            }
        }
        break;
    case 3:
        playerOrder[0] = 0;
        playerOrder[1] = 1;
        playerOrder[2] = 2;
        playerOrder[3] = 3;
        for (index = 0; index < 2; index++) {
            if (axisPositions[playerOrder[index]] > axisPositions[playerOrder[index + 1]]) {
                playerIndex = playerOrder[index];
                playerOrder[index] = playerOrder[index + 1];
                playerOrder[index + 1] = playerIndex;
                index = -1;
            }
        }
        playerIndex = GetPlayerLinkTargetIndex(3);
        for (orderIndex = 0; orderIndex < 3; orderIndex++) {
            if (playerIndex == playerOrder[orderIndex]) {
                if (orderIndex == 2) {
                    playerOrder[3] = 3;
                } else {
                    for (writeIndex = 3; writeIndex > orderIndex + 1; writeIndex--) {
                        playerOrder[writeIndex] = playerOrder[writeIndex - 1];
                    }
                    playerOrder[orderIndex + 1] = 3;
                }
            }
        }
        break;
    case 4:
        playerOrder[0] = 0;
        playerOrder[1] = 1;
        playerOrder[2] = 2;
        playerOrder[3] = 3;
        for (index = 0; index < 3; index++) {
            if (axisPositions[playerOrder[index]] > axisPositions[playerOrder[index + 1]]) {
                playerIndex = playerOrder[index];
                playerOrder[index] = playerOrder[index + 1];
                playerOrder[index + 1] = playerIndex;
                index = -1;
            }
        }
        break;
    case 1:
    default:
        playerOrder[0] = 0;
        playerOrder[1] = 1;
        playerOrder[2] = 2;
        playerOrder[3] = 3;
        break;
    }
}

extern "C" void fn_8028E1E8(void) {
}

extern "C" u8* GetAreaManager(void);
extern "C" void AreaManager_SetDestination(u8*, s32, s32);
extern "C" u8 Player_IsBeingCarried(s32);
extern "C" s32 GetPlayerRoom(s32);
extern "C" void fn_802381B8(s32);
extern "C" u8 Player_IsEnabled(s32);
extern "C" u8 fn_802300EC(s32);
extern "C" u8 Players_GetField_0x454(s32);
extern "C" u8 fn_80236B50(s32);
extern "C" u8 fn_8022F478(s32);
extern "C" u8 fn_8023ED8C(s32);
extern "C" void fn_80230C6C(s32);
extern "C" void fn_8037AE00(void*);
extern "C" void fn_8037AE30(void*);
extern "C" void fn_80230AD4(s32);
extern "C" void fn_80230BF4(s32, s32);
extern "C" void PlayPlayerSoundByIndex(s32, s32);
extern "C" void fn_802303FC(s32, JGeometry::TVec3<f32>*, u8);
extern "C" void Players_GetCollisionProbePosition(s32, s32, JGeometry::TVec3<f32>*);
extern "C" u8 Tile_IsBlockedAt(JGeometry::TVec3<f32>*, s32, s32);
extern "C" u16 fn_8023CBC0(s32);
extern "C" void SetPlayerPoseAtPosition(s32, JGeometry::TVec3<f32>*, s32, s32, s32, s32, s32);
extern "C" void fn_8043A608(void*);
extern "C" void fn_8043ABCC(void*, s32, s32);
extern "C" void GameContext_RequestStateChange(s32, s32, s32);
extern "C" void fn_80231368(void);
extern "C" void SetPlayerFormation(s32, s32, s32);
extern "C" void fn_80230224(s32, s32);
extern "C" void* lbl_8053AD70;
extern "C" void* gHud;

struct RasnRoomModes {
    u8 pad_0x0[0x131df];
    u8 mode[16];
};

inline u8 rasnRoomMode(u32 room) {
    RasnRoomModes* g = (RasnRoomModes*)GetAreaManager();
    return g->mode[room];
}

struct Rasn {
    u8 pad_0x0[0x238];
    JGeometry::TVec3<f32> target[4]; // 0x238
    s32 alpha;                       // 0x268
};

inline JGeometry::TVec3<f32>& rasnTarget(u8* self, s32 index) {
    return ((Rasn*)self)->target[index];
}

struct RasnRect {
    f32 v[4];
};

inline bool rasnSameRoom(s32 a, s32 b) {
    return a == b;
}

inline bool rasnPosInBox(const JGeometry::TVec3<f32>& pos, const JGeometry::TBox2f& box) {
    bool inside = false;
    f32 x = pos.x;
    if (x >= box.i.x) {
        f32 y = pos.y;
        if (y >= box.i.y && x < box.f.x && y < box.f.y) {
            inside = true;
        }
    }
    return inside;
}

inline s32 rasnKind(u8* self) {
    return *(s32*)(self + 0x90) & 0xf;
}

#define RASN_OFFSET_X(self) \
    ((*(u32*)((self) + 0x90) & 0x800000) ? -(s32)((*(u32*)((self) + 0x90) >> 16) & 0x7f) \
                                         : (s32)((*(u32*)((self) + 0x90) >> 16) & 0x7f))

inline s32 rasnShiftX(u8* self) {
    if (*(u32*)(self + 0x90) & 0x800000) {
        return -(s32)((*(u32*)(self + 0x90) >> 16) & 0x7f);
    }
    return (*(u32*)(self + 0x90) >> 16) & 0x7f;
}

inline JGeometry::TVec2<f32> rasnAbove(const JGeometry::TVec3<f32>& pos) {
    return JGeometry::TVec2<f32>(pos.x, pos.y - 384.0f);
}

inline JGeometry::TVec2<f32> rasnBelow(const JGeometry::TVec3<f32>& pos) {
    return JGeometry::TVec2<f32>(pos.x, 384.0f + pos.y);
}

#define RASN_PW(self) (*(u32*)((self) + 0x90))

inline s32 rasnD16(u16 raw) {
    if (raw & 0x8000) {
        return -((raw >> 8) & 0x7f);
    }
    return (raw >> 8) & 0x7f;
}

inline s32 rasnD4(u8* self) {
    if ((u16)RASN_PW(self) & 0x8000) {
        return -(s32)((RASN_PW(self) >> 8) & 0x7f);
    }
    return (RASN_PW(self) >> 8) & 0x7f;
}

struct RasnWord {
    u32 hi : 8;
    u32 lo : 24;
};

inline s32 rasnF7(u8* self) {
    RasnWord* w = (RasnWord*)(self + 0x90);
    s32 v = (w->lo >> 16) & 0x7f;
    if (w->lo & 0x800000) {
        v = -v;
    }
    return v;
}

inline s32 rasnSound(u8* self) {
    if (*(u32*)(self + 0x90) & 0x80) {
        return ((*(u32*)(self + 0x90) >> 4) & 7) - 8;
    }
    return (*(u32*)(self + 0x90) >> 4) & 7;
}

inline void rasnScroll(JGeometry::TVec2<f32> pt) {
    s32 y;
    s32 x;
    x = *(s32*)(GetAreaManager() + 0x14);
    y = *(s32*)(GetAreaManager() + 0x18);
    RasnRect rect = *(RasnRect*)(GetAreaManager() + 0xcc);
    if (pt.x < rect.v[0]) {
        x--;
    } else if (pt.x >= rect.v[2]) {
        x++;
    }
    if (pt.y < rect.v[1]) {
        y--;
    } else if (pt.y >= rect.v[3]) {
        y++;
    }
    AreaManager_SetDestination(GetAreaManager(), x, y);
}

extern "C" void fn_8028E1EC(u8* this_) {
    s32 i;
    s32 count;
    s32 order[4];
    JGeometry::TVec3<f32> pos;

    switch (*(s32*)(this_ + 0x230)) {
    case 0: {
        if (((Actor*)this_)->v13() != 0 && !(u8)((Actor*)this_)->v11()) {
            break;
        }
        JGeometry::TBox2f box;
        box.set(*(JGeometry::TBox2f*)(this_ + 0x60));
        box.addPos(*(f32*)(this_ + 0xc), *(f32*)(this_ + 0x10));
        for (i = 0; i < 4; i++) {
            if (GetPlayerPosition(i)[2] > 0.0f && !Player_IsBeingCarried(i)) {
                return;
            }
            if (!rasnSameRoom(GetPlayerRoom(i), *(s32*)(this_ + 4))) {
                return;
            }
            if (rasnPosInBox(*(JGeometry::TVec3<f32>*)GetPlayerPosition(i), box)) {
                fn_802381B8(i);
            }
        }
        count = 0;
        for (i = 0; i < 4; i++) {
            if (Player_IsEnabled(i)) {
                if (!fn_802300EC(i)) {
                    return;
                }
                if (Players_GetField_0x454(i)) {
                    return;
                }
                if (fn_80236B50(i)) {
                    return;
                }
                if (GetPlayerPosition(i)[2] > 0.0f && !Player_IsBeingCarried(i)) {
                    return;
                }
                if (!rasnSameRoom(GetPlayerRoom(i), *(s32*)(this_ + 4))) {
                    return;
                }
                if (rasnPosInBox(*(JGeometry::TVec3<f32>*)GetPlayerPosition(i), box) && !fn_8022F478(i)) {
                    count++;
                }
            }
        }
        if (Game_CountActivePlayers(gGameContext) > count) {
            return;
        }
        for (i = 0; i < 4; i++) {
            if (fn_8023ED8C(i)) {
                fn_80230C6C(i);
            }
        }
        fn_8028DDD8(this_, order);
        for (i = 0; i < 4; i++) {
            if (Player_IsEnabled(order[i])) {
                fn_8037AE00(lbl_8053AD70);
                fn_80230AD4(order[i]);
                switch (rasnKind(this_)) {
                case 0:
                case 1:
                case 4:
                    fn_80230BF4(order[i], 3);
                    PlayPlayerSoundByIndex(i, 0x20018);
                    pos.set(*(JGeometry::TVec3<f32>*)(this_ + 0xc));
                    pos.x += 16.0f * (f32)i - 24.0f;
                    fn_802303FC(order[i], &pos, *(s32*)(this_ + 0x268));
                    rasnTarget(this_, order[i]).set(pos);
                    break;
                case 5:
                    fn_80230BF4(order[i], 2);
                    PlayPlayerSoundByIndex(i, 0x2001a);
                    pos.set(*(JGeometry::TVec3<f32>*)(this_ + 0xc));
                    pos.x += 16.0f * (f32)i - 24.0f;
                    fn_802303FC(order[i], &pos, *(s32*)(this_ + 0x268));
                    rasnTarget(this_, order[i]).set(pos);
                    break;
                case 6:
                    fn_80230BF4(order[i], 0);
                    PlayPlayerSoundByIndex(i, 0x2001a);
                    pos.set(*(JGeometry::TVec3<f32>*)(this_ + 0xc));
                    pos.y += 16.0f * (f32)i - 24.0f;
                    fn_802303FC(order[i], &pos, *(s32*)(this_ + 0x268));
                    rasnTarget(this_, order[i]).set(pos);
                    break;
                case 7:
                    fn_80230BF4(order[i], 1);
                    PlayPlayerSoundByIndex(i, 0x2001a);
                    pos.set(*(JGeometry::TVec3<f32>*)(this_ + 0xc));
                    pos.y += 16.0f * (f32)i - 24.0f;
                    fn_802303FC(order[i], &pos, *(s32*)(this_ + 0x268));
                    rasnTarget(this_, order[i]).set(pos);
                    break;
                }
            }
        }
        *(s32*)(this_ + 0x230) = 1;
        break;
    }
    case 1:
        if (!(*(u32*)(this_ + 0x90) & 0x1000000)) {
            *(s32*)(this_ + 0x268) -= 7;
            if (*(s32*)(this_ + 0x268) < 0) {
                *(s32*)(this_ + 0x268) = 0;
            }
        }
        for (i = 0; i < 4; i++) {
            if (Player_IsEnabled(i)) {
                JGeometry::TVec3<f32>* src = (JGeometry::TVec3<f32>*)GetPlayerPosition(i);
                JGeometry::TVec3<f32> cur(*src);
                JGeometry::TVec3<f32> old(*src);
                JGeometry::TVec3<f32> dir;
                switch (rasnKind(this_)) {
                case 0:
                case 1:
                    cur.y -= 0.5f;
                    break;
                case 4:
                    if (rasnRoomMode(*(s32*)(this_ + 4)) == 0) {
                        cur.y -= 0.5f;
                    }
                    Players_GetCollisionProbePosition(i, 3, &dir);
                    break;
                case 5:
                    if (rasnRoomMode(*(s32*)(this_ + 4)) == 0) {
                        cur.y += 0.5f;
                    }
                    Players_GetCollisionProbePosition(i, 2, &dir);
                    break;
                case 6:
                    cur.x += 0.5f;
                    Players_GetCollisionProbePosition(i, 0, &dir);
                    break;
                case 7:
                    cur.x -= 0.5f;
                    Players_GetCollisionProbePosition(i, 1, &dir);
                    break;
                }
                if (rasnKind(this_) >= 4 && Tile_IsBlockedAt(&dir, GetPlayerRoom(i), 1)) {
                    cur.set(old.x, old.y, old.z);
                }
                fn_802303FC(i, &cur, *(s32*)(this_ + 0x268));
            }
        }
        ++*(s32*)(this_ + 0x234);
        if (rasnKind(this_) >= 4) {
            if (*(s32*)(this_ + 0x234) >= 40) {
                *(s32*)(this_ + 0x234) = 0;
                *(s32*)(this_ + 0x230) = 2;
            }
        } else {
            if (*(s32*)(this_ + 0x234) >= 64) {
                *(s32*)(this_ + 0x234) = 0;
                *(s32*)(this_ + 0x230) = 2;
            }
        }
        break;
    case 2:
        switch (rasnKind(this_)) {
        case 0:
            for (i = 0; i < 4; i++) {
                if (Players_GetField_0x454(i)) {
                    JGeometry::TVec3<f32> p(*(JGeometry::TVec3<f32>*)GetPlayerPosition(i));
                    p.y -= 384.0f;
                    SetPlayerPoseAtPosition(i, &p, fn_8023CBC0(i), 255, -128, -128, 1);
                    fn_80230BF4(i, 2);
                }
            }
            rasnScroll(rasnAbove(rasnTarget(this_, 0)));
            break;
        case 1:
            for (i = 0; i < 4; i++) {
                if (Players_GetField_0x454(i)) {
                    JGeometry::TVec3<f32> p(*(JGeometry::TVec3<f32>*)GetPlayerPosition(i));
                    p.y += 384.0f;
                    SetPlayerPoseAtPosition(i, &p, fn_8023CBC0(i), 255, -128, -128, 1);
                    fn_80230BF4(i, 2);
                }
            }
            rasnScroll(rasnBelow(rasnTarget(this_, 0)));
            break;
        case 4:
            for (i = 0; i < 4; i++) {
                if (Players_GetField_0x454(i)) {
                    JGeometry::TVec3<f32> p(*(JGeometry::TVec3<f32>*)GetPlayerPosition(i));
                    p.x = 16.0f * (f32)rasnF7(this_) + rasnTarget(this_, i).x;
                    p.y = 16.0f + (16.0f * (f32)rasnD4(this_) + rasnTarget(this_, i).y);
                    SetPlayerPoseAtPosition(i, &p, fn_8023CBC0(i), 0, -128, -128, 1);
                    fn_80230BF4(i, 3);
                }
            }
            rasnScroll(JGeometry::TVec2<f32>(16.0f * (f32)RASN_OFFSET_X(this_) + rasnTarget(this_, 0).x,
                16.0f * (f32)rasnD16(*(u32*)(this_ + 0x90)) + rasnTarget(this_, 0).y));
            break;
        case 5:
            for (i = 0; i < 4; i++) {
                if (Players_GetField_0x454(i)) {
                    JGeometry::TVec3<f32> p(*(JGeometry::TVec3<f32>*)GetPlayerPosition(i));
                    p.x = 16.0f * (f32)rasnF7(this_) + rasnTarget(this_, i).x;
                    p.y = (16.0f * (f32)rasnD4(this_) + rasnTarget(this_, i).y) - 16.0f;
                    SetPlayerPoseAtPosition(i, &p, fn_8023CBC0(i), 0, -128, -128, 1);
                    fn_80230BF4(i, 2);
                }
            }
            rasnScroll(JGeometry::TVec2<f32>(16.0f * (f32)RASN_OFFSET_X(this_) + rasnTarget(this_, 0).x,
                16.0f * (f32)rasnD4(this_) + rasnTarget(this_, 0).y));
            break;
        case 6:
            for (i = 0; i < 4; i++) {
                if (Players_GetField_0x454(i)) {
                    JGeometry::TVec3<f32> p(*(JGeometry::TVec3<f32>*)GetPlayerPosition(i));
                    p.x = (16.0f * (f32)rasnF7(this_) + rasnTarget(this_, i).x) - 16.0f;
                    p.y = 16.0f * (f32)rasnD16(*(u32*)(this_ + 0x90)) + rasnTarget(this_, i).y;
                    SetPlayerPoseAtPosition(i, &p, fn_8023CBC0(i), 0, -128, -128, 1);
                    fn_80230BF4(i, 0);
                }
            }
            rasnScroll(JGeometry::TVec2<f32>(16.0f * (f32)rasnShiftX(this_) + rasnTarget(this_, 0).x,
                16.0f * (f32)rasnD16(*(u32*)(this_ + 0x90)) + rasnTarget(this_, 0).y));
            break;
        case 7:
            for (i = 0; i < 4; i++) {
                if (Players_GetField_0x454(i)) {
                    JGeometry::TVec3<f32> p(*(JGeometry::TVec3<f32>*)GetPlayerPosition(i));
                    p.x = 16.0f + (16.0f * (f32)rasnF7(this_) + rasnTarget(this_, i).x);
                    p.y = 16.0f * (f32)rasnD16(*(u32*)(this_ + 0x90)) + rasnTarget(this_, i).y;
                    SetPlayerPoseAtPosition(i, &p, fn_8023CBC0(i), 0, -128, -128, 1);
                    fn_80230BF4(i, 1);
                }
            }
            rasnScroll(JGeometry::TVec2<f32>(16.0f * (f32)rasnShiftX(this_) + rasnTarget(this_, 0).x,
                16.0f * (f32)rasnD4(this_) + rasnTarget(this_, 0).y));
            break;
        }
        if (rasnSound(this_) == -8) {
            fn_8043A608(gHud);
        } else if (rasnSound(this_) != 0) {
            fn_8043ABCC(gHud, rasnSound(this_), 0);
        }
        GameContext_RequestStateChange(gGameContext, 0x13, 0);
        *(s32*)(this_ + 0x230) = 3;
        break;
    case 3:
        if (!(*(u32*)(this_ + 0x90) & 0x1000000)) {
            *(s32*)(this_ + 0x268) += 7;
            if (*(s32*)(this_ + 0x268) > 255) {
                *(s32*)(this_ + 0x268) = 255;
            }
        }
        for (i = 0; i < 4; i++) {
            if (Player_IsEnabled(i)) {
                JGeometry::TVec3<f32> p(*(JGeometry::TVec3<f32>*)GetPlayerPosition(i));
                switch (rasnKind(this_)) {
                case 0:
                case 1:
                    if (rasnRoomMode(*(s32*)(this_ + 4)) != 0) {
                        if (*(s32*)(this_ + 0x234) == 0) {
                            p.y += 8.0f;
                        }
                    } else {
                        p.y += 0.5f;
                    }
                    break;
                case 4:
                    if (rasnRoomMode(*(s32*)(this_ + 4)) != 0) {
                        if (*(s32*)(this_ + 0x234) == 0) {
                            p.y -= 8.0f;
                        }
                    } else {
                        p.y -= 0.5f;
                    }
                    break;
                case 5:
                    if (rasnRoomMode(*(s32*)(this_ + 4)) != 0) {
                        if (*(s32*)(this_ + 0x234) == 0) {
                            p.y += 8.0f;
                        }
                    } else {
                        p.y += 0.5f;
                    }
                    break;
                case 6:
                    p.x += 0.5f;
                    break;
                case 7:
                    p.x -= 0.5f;
                    break;
                }
                fn_802303FC(i, &p, *(s32*)(this_ + 0x268));
            }
        }
        ++*(s32*)(this_ + 0x234);
        if (rasnKind(this_) >= 4) {
            if (*(s32*)(this_ + 0x234) >= 40) {
                *(s32*)(this_ + 0x234) = 0;
                *(s32*)(this_ + 0x230) = 4;
            }
        } else {
            if (*(s32*)(this_ + 0x234) >= 98) {
                *(s32*)(this_ + 0x234) = 0;
                *(s32*)(this_ + 0x230) = 4;
            }
        }
        break;
    case 4:
        fn_80231368();
        for (i = 0; i < 4; i++) {
            if (Player_IsEnabled(i)) {
                switch (rasnKind(this_)) {
                case 0:
                case 1:
                case 4:
                case 5:
                    SetPlayerFormation(i, 5, 0);
                    break;
                case 6:
                case 7:
                    SetPlayerFormation(i, 5, 0);
                    break;
                }
                fn_80230224(i, 0);
            }
        }
        *(u8*)(this_ + 0x11c) = 0;
        fn_8037AE30(lbl_8053AD70);
        break;
    }
}

extern "C" void fn_8028F890(u8* param_1) {
    s32 kind = *(s32*)(param_1 + 0x90) & 0xf;
    switch (kind) {
    case 0:
    case 1:
    case 4:
        *(f32*)(param_1 + 0x60) = -40.0f;
        *(f32*)(param_1 + 0x64) = -10.0f;
        *(f32*)(param_1 + 0x68) = 40.0f;
        *(f32*)(param_1 + 0x6c) = 8.0f;
        break;
    case 5:
        *(f32*)(param_1 + 0x60) = -40.0f;
        *(f32*)(param_1 + 0x64) = -8.0f;
        *(f32*)(param_1 + 0x68) = 40.0f;
        *(f32*)(param_1 + 0x6c) = 10.0f;
        break;
    case 6:
        *(f32*)(param_1 + 0x60) = -8.0f;
        *(f32*)(param_1 + 0x64) = -40.0f;
        *(f32*)(param_1 + 0x68) = 10.0f;
        *(f32*)(param_1 + 0x6c) = 40.0f;
        break;
    case 7:
        *(f32*)(param_1 + 0x60) = -10.0f;
        *(f32*)(param_1 + 0x64) = -40.0f;
        *(f32*)(param_1 + 0x68) = 8.0f;
        *(f32*)(param_1 + 0x6c) = 40.0f;
        break;
    }
    *(s32*)(param_1 + 0x108) = 0;
    *(s32*)(param_1 + 0x230) = 0;
    *(s32*)(param_1 + 0x234) = 0;
    *(s32*)(param_1 + 0x268) = 0xff;
}
#include "JSystem/JAudio/JASFakeMatchFSA.h"
