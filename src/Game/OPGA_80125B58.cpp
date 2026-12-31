#include "Game/RegionalOffsets.h"
#include "types.h"
#include "JSystem/JGeometry/Vec.h"
#include "Game/Opga.h"
struct OPGA_Vec {
    f32 x, y, z;
};

extern "C" void __dt__5ActorFv(void* this_, s16 freeFlag);
extern "C" void* SpawnParticleEffect(u32 id, void* pos, s32 kind, s32 a, s32 b, s32 c, s32 d, s32 e, f32 scale);
extern "C" void AnmSeqCtrl_SetSeq(void*, s32, s32, s32);
extern "C" void AnmSeqCtrl_SetFrame(void*, f32);
class Actor {
public:
    void v01();
    void v06();
};

extern "C" void AnmSeqCtrl_SetSequenceTable(void*, void*, s32);
extern "C" void* GetAreaManager();
extern "C" void setRoomSwitch(void*, s32, s32, s32);

struct OpgaVT {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v12(u32 a, u32 b);
    virtual u8 v13();
    virtual void v14();
    virtual int v15();
};
void operator delete(void* p);
extern "C" void* __vt__4OPGA[];
extern void* lbl_8049CC34[];
extern const f32 lbl_8053CA70;
extern const f32 lbl_8053CA78;
extern const f32 lbl_8053CA7C;
extern const f32 lbl_8053CA90;
extern const f32 lbl_8053CA94;
extern void* lbl_8049E330[];
extern void* lbl_8049E340[];
extern u8 lbl_80464EE8[];
extern u8 lbl_80464EFC[];
extern void* gGameContext;
extern void* gGraphicsMgr;
extern const f32 lbl_8053CA80;
extern const f32 lbl_8053CA84;
extern const f32 lbl_8053CA88;
extern "C" void Actor_DrawSobSprite(void*, void*, s32, void*, s32, f32, f32, s32, s32);
extern "C" void Map_DrawSpriteFrame(void*, void*, s32, void*, f32, f32, s32);
extern "C" void* fn_80125B58(u8* this_, s16 freeFlag) {
    if (this_ != 0) {
        *(void**)this_ = __vt__4OPGA;
        if (this_ + 0x27c != 0) {
            if (this_ + 0x2a0 != 0) {
                *(void**)(this_ + 0x2a0) = lbl_8049CC34;
            }
        }
        if (this_ + 0x244 != 0) {
            if (this_ + 0x268 != 0) {
                *(void**)(this_ + 0x268) = lbl_8049CC34;
            }
        }
        __dt__5ActorFv(this_, 0);
        if (freeFlag > 0) {
            operator delete(this_);
        }
    }
    return this_;
}

extern "C" void fn_80125BF4(u8* this_) {
    JGeometry::TVec3f pos(*(JGeometry::TVec3f*)(this_ + 0xc));
    pos.y += lbl_8053CA78;
    SpawnParticleEffect(*(u32*)(this_ + 4), &pos, 0x33a, 0, 0, 0, 0, 1, lbl_8053CA7C);
}

extern "C" void fn_80125C58(u8* this_, u8 flag) {
    this_[0x231] = flag;
    if (this_[0x231] != 0) {
        switch (*(s32*)(this_ + 0x238)) {
        case 1:
            AnmSeqCtrl_SetSeq(this_ + 0x27c, 0, 0, 0);
            break;
        case 0:
        default:
            AnmSeqCtrl_SetSeq(this_ + 0x27c, 1, 0, 0);
            break;
        }
        AnmSeqCtrl_SetFrame(this_ + 0x27c, lbl_8053CA70);
    }
}

extern "C" void fn_80125CDC(u8* this_) {
    struct {
        u8 idx[16];
        s32 a;
        s32 b;
        s32 c;
        u8 d[11];
        s32 e;
        u8 f[3];
        s32 g;
        s32 h;
        s32 i;
    } local;
    u32 i;
    s32 iVar1;

    ((Actor*)this_)->v06();
    local.a = -1;
    local.b = -1;
    for (i = 0; (u8)i < 0x10; i += 8) {
        local.idx[(u8)i] = i;
        local.idx[(u8)(i + 1)] = i + 1;
        local.idx[(u8)(i + 2)] = i + 2;
        local.idx[(u8)(i + 3)] = i + 3;
        local.idx[(u8)(i + 4)] = i + 4;
        local.idx[(u8)(i + 5)] = i + 5;
        local.idx[(u8)(i + 6)] = i + 6;
        local.idx[(u8)(i + 7)] = i + 7;
    }
    local.a = -1;
    local.b = 0;
    local.c = 0;
    local.d[0] = 0;
    local.d[1] = 0;
    local.d[2] = 0;
    local.d[3] = 1;
    local.d[4] = 1;
    local.d[5] = 0;
    local.d[6] = 0;
    local.d[7] = 0;
    local.d[8] = 0;
    local.d[9] = 0;
    local.d[10] = 1;
    local.e = 3;
    local.f[0] = 1;
    local.f[1] = 0;
    local.f[2] = 0;
    local.g = -1;
    local.h = 0;
    local.i = 2;

    switch (*(s32*)(this_ + 0x238)) {
    case 1:
        iVar1 = 0x2d2;
        break;
    case 0:
    default:
        iVar1 = 0x2e6;
        break;
    }
    Actor_DrawSobSprite(this_, lbl_80464EE8, iVar1 + *(s32*)(this_ + 0x254), local.idx, 0x407, lbl_8053CA7C, lbl_8053CA7C, 0, 0);

    if (this_[0x231] != 0) {
        JGeometry::TVec3f pos(*(JGeometry::TVec3f*)(this_ + 0xc));
        pos.y += lbl_8053CA80;
        if (*(s32*)(this_ + 0x238) == 1) {
            pos.x += lbl_8053CA84;
        } else {
            pos.x += lbl_8053CA88;
        }
        u8* p = *(u8**)(this_ + 0x28c) + 0x2a3;
        if (*(s32*)(this_ + 4) < 8) {
            struct Snd {
                virtual void v02();
                virtual void v03();
                virtual void v04();
                virtual void v05();
                virtual s32 v06(u32 a, void* b);
            };
            Snd* snd = *(Snd**)((u8*)gGameContext + GAME_UI_ARCHIVE);
            s32 r = snd->v06(0x534F4220, lbl_80464EFC);
            Map_DrawSpriteFrame(*(void**)((u8*)gGraphicsMgr + 0x20), &pos, r, p, lbl_8053CA7C, lbl_8053CA7C, 0);
        }
    }
}

extern const f32 lbl_8053CA74;
extern const f32 lbl_8053CA8C;
extern "C" void v03__5ActorFv(void* this_);
extern "C" s32 Talk_GetRequestingPlayer(s32 handle);
extern "C" u8 fn_802300EC(void);
extern "C" void Players_OfferInteractionInArea(f32* box, s32 room, s32 handle, s32 a, s32 b);
extern "C" void fn_8022FF8C(s32 a, f32* box, s32 room, s32 handle, s32 b, s32 c);
extern "C" u8 Talk_IsFinished(s32 a, s32 b);
extern "C" u8 Msg_OpenMessage(s32 a, u16 kind, s32 handle, s32 room, JGeometry::TVec3f p, s32 e);
extern "C" void Players_RegisterArea(f32* box, s32 room, s32 handle);
extern "C" void Camera_AddFocusPoint(void* a, void* b);
extern "C" void fn_801D1C18(void* p);
inline s32 opgaSpawn(u8* this_, u16 kind) {
    f32 b8[4];
    b8[0] = *(f32*)(this_ + 0x60);
    b8[1] = *(f32*)(this_ + 0x64);
    b8[2] = *(f32*)(this_ + 0x68);
    b8[3] = *(f32*)(this_ + 0x6c);
    b8[0] += ((OPGA_Vec*)(this_ + 0xc))->x;
    b8[1] += ((OPGA_Vec*)(this_ + 0xc))->y;
    b8[2] += ((OPGA_Vec*)(this_ + 0xc))->x;
    b8[3] += ((OPGA_Vec*)(this_ + 0xc))->y;
    Players_OfferInteractionInArea(b8, *(s32*)(this_ + 4), *(s32*)(this_ + 0x198), 1, 0);
    s32 player = Talk_GetRequestingPlayer(*(s32*)(this_ + 0x198));
    if (player < 0) return -1;
    if (!fn_802300EC()) return -1;
    JGeometry::TVec3f pos(*(JGeometry::TVec3f*)(this_ + 0xc));
    pos.y -= lbl_8053CA74;
    s32 room = *(s32*)(this_ + 0x198);
    s32 id = *(s32*)(this_ + 4);
    if (Msg_OpenMessage(player, kind, room, id, pos, 0x28)) return player;
    return -1;
}

inline void opgaChangeState(u8* p, s32 state) {
    *(s32*)(p + 0x234) = state;
    switch (*(s32*)(p + 0x234)) {
    case 0: p[0x230] = 0; break;
    case 1:
        ((OpgaVT*)p)->v12(0xff, 1);
        p[0x230] = 1;
        p[0x11d] = 1;
        *(s32*)(p + 0x23c) = -1;
        break;
    case 2: {
        s32 n = *(s32*)(p + 0x240);
        if (n > 0) setRoomSwitch(GetAreaManager(), n, 1, 0xff);
    } break;
    }
}

// Update the spawn trigger, monitor the selected player, and advance both animations.
extern "C" void fn_80125EFC(OpgaUpdateState* actor) {
    f32 worldBounds[4];
    v03__5ActorFv(actor);
    worldBounds[0] = actor->localBounds[0];
    worldBounds[1] = actor->localBounds[1];
    worldBounds[2] = actor->localBounds[2];
    worldBounds[3] = actor->localBounds[3];
    worldBounds[0] += actor->position.x;
    worldBounds[1] += actor->position.y;
    worldBounds[2] += actor->position.x;
    worldBounds[3] += actor->position.y;
    switch (actor->spawnState) {
    case OPGA_WAITING_FOR_TRIGGER:
        if (((OpgaVT*)actor)->v15() > 0 && ((OpgaVT*)actor)->v13()) {
            if (actor->spawnVariant == 0) actor->animation = 0;
            opgaChangeState((u8*)actor, OPGA_WAITING_TO_SPAWN);
        }
        break;
    case OPGA_WAITING_TO_SPAWN: {
        s32 spawnKind;
        switch (actor->spawnVariant) {
        case 1: spawnKind = 0x4c0; break;
        case 0:
        default: spawnKind = 0x4bf; break;
        }
        s32 playerIndex = opgaSpawn((u8*)actor, (u16)spawnKind);
        if (playerIndex >= 0) {
            actor->playerIndex = playerIndex;
            opgaChangeState((u8*)actor, OPGA_MONITORING_PLAYER);
        }
        break;
    }
    case OPGA_MONITORING_PLAYER:
        fn_8022FF8C(actor->playerIndex, worldBounds, actor->room, actor->roomHandle, 1, 0);
        if (Talk_IsFinished(actor->playerIndex, actor->roomHandle)) opgaChangeState((u8*)actor, OPGA_WAITING_TO_SPAWN);
        break;
    }
    if (actor->spawnState != OPGA_WAITING_FOR_TRIGGER) {
        Camera_AddFocusPoint(*(void**)((u8*)gGraphicsMgr + 0x24), &actor->position);
    }
    if (actor->checksPlayerBounds != 0) {
        Players_RegisterArea(worldBounds, actor->room, actor->roomHandle);
    }
    s32 animation = actor->animation;
    if (animation >= 0) {
        actor->animation = animation;
        if (animation != *(s32*)&actor->primaryAnimation.pad[8]) {
            AnmSeqCtrl_SetSeq(&actor->primaryAnimation, animation, 2, 0);
            AnmSeqCtrl_SetFrame(&actor->primaryAnimation, lbl_8053CA70);
        }
    }
    if (actor->fastAnimation != 0) *(f32*)(&actor->primaryAnimation.pad[0x30]) = lbl_8053CA8C;
    else *(f32*)(&actor->primaryAnimation.pad[0x30]) = lbl_8053CA7C;
    fn_801D1C18(&actor->primaryAnimation);
    fn_801D1C18(&actor->secondaryAnimation);
    Camera_AddFocusPoint(*(void**)((u8*)gGraphicsMgr + 0x24), &actor->position);
}

extern "C" void fn_8012639C(u8* this_) {
    ((Actor*)this_)->v01();
    *(s32*)(this_ + 0x238) = *(s32*)(this_ + 0x90) & 1;
    *(s32*)(this_ + 0x240) = (*(u32*)(this_ + 0x90) >> 22) & 0x1f;
    *(f32*)(this_ + 0x60) = lbl_8053CA90;
    *(f32*)(this_ + 0x64) = lbl_8053CA90;
    *(f32*)(this_ + 0x68) = lbl_8053CA94;
    *(f32*)(this_ + 0x6c) = lbl_8053CA94;
    *(f32*)(this_ + 0x70) = *(f32*)(this_ + 0x60);
    *(f32*)(this_ + 0x74) = *(f32*)(this_ + 0x64);
    *(f32*)(this_ + 0x78) = *(f32*)(this_ + 0x68);
    *(f32*)(this_ + 0x7c) = *(f32*)(this_ + 0x6c);
    *(f32*)(this_ + 0x80) = *(f32*)(this_ + 0x60);
    *(f32*)(this_ + 0x84) = *(f32*)(this_ + 0x64);
    *(f32*)(this_ + 0x88) = *(f32*)(this_ + 0x68);
    *(f32*)(this_ + 0x8c) = *(f32*)(this_ + 0x6c);
    *(s32*)(this_ + 0x98) = 2;
    AnmSeqCtrl_SetSequenceTable(this_ + 0x244, lbl_8049E330, 4);
    AnmSeqCtrl_SetSeq(this_ + 0x244, 2, 2, 0);
    AnmSeqCtrl_SetFrame(this_ + 0x244, lbl_8053CA70);
    AnmSeqCtrl_SetSequenceTable(this_ + 0x27c, lbl_8049E340, 4);
    AnmSeqCtrl_SetSeq(this_ + 0x27c, 0, 0, 0);
    AnmSeqCtrl_SetFrame(this_ + 0x27c, lbl_8053CA70);
    *(u8*)(this_ + 0x11d) = 0;
    if (((OpgaVT*)this_)->v15() == 0 || ((OpgaVT*)this_)->v13()) {
        *(s32*)(this_ + 0x234) = 1;
        switch (*(s32*)(this_ + 0x234)) {
        case 0:
            *(u8*)(this_ + 0x230) = 0;
            break;
        case 1:
            ((OpgaVT*)this_)->v12(0xff, 1);
            *(u8*)(this_ + 0x230) = 1;
            *(u8*)(this_ + 0x11d) = 1;
            *(s32*)(this_ + 0x23c) = -1;
            break;
        case 2: {
            s32 n = *(s32*)(this_ + 0x240);
            if (n > 0) {
                setRoomSwitch(GetAreaManager(), n, 1, 0xff);
            }
        } break;
        }
    }
}

// JASFakeMatchFSA.h generates the initializer that constructs the nine shared audio pools once and registers their destructors.
void __sinit_OPGA_80125B58_cpp(void) {}

#include "JSystem/JAudio/JASFakeMatchFSA.h"
