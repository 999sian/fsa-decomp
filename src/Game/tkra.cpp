// TU 0x802eb21c-0x802ec1d4 (actor TKRA).
// Function bodies from EverydaySimpleDev/FSA-Decomp (CC0), commit 09725c3.
#include "Game/esd/types.h"
#include "Game/TKRA.h"

// ---- Tkra_dtor_802EB21C.cpp ----
extern "C" void __dt__5ActorFv(void* this_, int how);
extern "C" void dtor_80084580(void* this_);
extern void* lbl_804AA178[];

extern "C" void* fn_802EB21C(void* this_, short how) {
    if (this_) {
        *(void**)this_ = lbl_804AA178;
        __dt__5ActorFv(this_, 0);
        if (how > 0) {
            dtor_80084580(this_);
        }
    }
    return this_;
}

// fn_802EB27C - TKRA: releases every linked actor that is in state 3;
// returns whether any was found.
extern "C" void* GetActorPool();
extern "C" void* ActorPool_GetByHandle(void* reg, s32 id);
extern "C" s32 fn_801597B8(void* a);
extern "C" void fn_801597C0(void* a);
#include "JSystem/JGeometry/Vec.h"
struct TkraG;
extern "C" TkraG* fn_802D6A9C(void);
extern "C" bool IsPlayerLinked(s32);
extern "C" s32 GetPlayerLinkTargetIndex(s32);
extern "C" JGeometry::TVec3f* GetPlayerPosition(s32);
extern "C" s32 fn_8023DE58(s32);
extern "C" s32 Actor_CreateByID(void*, u32, s32, JGeometry::TVec3f*, u32, s32, s32);
extern "C" u8 fn_802308E0(s32);
extern "C" u8 fn_8023077C(void);
extern "C" void fn_8037AE30(void*);
extern "C" s32 fn_80138A30(void*);
extern "C" s32 fn_801F6058(void*, s32);
extern "C" s32 fn_801CD664(s32);
extern "C" void fn_80230FD0(s32, s32);
extern "C" void fn_802A3948(void*, void*, s32, s32, s32);
extern "C" s32 fn_802D4C10(TkraG*, s32, u16);
extern "C" void fn_802D7D00(TkraG*, s32, s32, s32);
extern "C" void* SpawnParticleEffect(s32 id, void* pos, s32 kind, s32 a, s32 b, s32 c, s32 d, s32 e, f32 scale);
extern u8* lbl_8053AAF8;
extern void* lbl_8053AD70;
extern void* lbl_8053AC98;
extern u8 lbl_80529DEC[];
extern u8 lbl_8050EC80[];
extern const f32 lbl_805413B0;
extern const f32 lbl_805413B4;
extern const f32 lbl_805413B8;
extern const f32 lbl_805413BC;
extern "C" void* GetActorPool();
static inline u8 tkraCanOpen(char* p) {
    u8 ok = 0;
    if (lbl_8053AAF8[0x7e] == 1) {
        if (fn_802308E0(*(s32*)(p + 0x240)) == 1) {
            ok = 1;
        }
    } else if (fn_8023077C() == 1) {
        fn_8037AE30(lbl_8053AD70);
        ok = 1;
    }
    return ok;
}
struct TkraObj {
    u8 pad[0x24c];
    s32 ids[4];
};
extern "C" u8 fn_802EB27C(TkraObj* p) {
    u8 found = 0;
    for (s32 i = 0; i < 4; i++) {
        s32 v = p->ids[i];
        if (v >= 0) {
            void* a = ActorPool_GetByHandle(GetActorPool(), v);
            v = (s32)a;
            if (v != 0 && fn_801597B8((void*)v) == 3) {
                fn_801597C0((void*)v);
                found = 1;
            }
        }
    }
    return found;
}

// Spawn chest rewards for eligible players and record the opening for tile chests.
extern "C" u8 fn_802EB314(char* chest) {
    u32 spawnParam;
    s32 playerRoom;
    s32 tileFlagIndex;
    s32 rewardId;
    s32 openingPlayer;
    int upgradeChance;
    u8 opened;
    u8 canOpen;
    u32 recipientBits;
    int playerIndex;
    f32 spawnOffsetY;
    f32 spawnOffsetX;
    opened = 0;
    canOpen = 0;
    if (lbl_8053AAF8[0x7e] == 1) {
        if (fn_802308E0(*(s32*)(chest + TKRARewardFields::OPENING_PLAYER)) == 1) {
            canOpen = 1;
        }
    } else if (fn_8023077C() == 1) {
        fn_8037AE30(lbl_8053AD70);
        canOpen = 1;
    }
    if (canOpen == 1) {
        if (lbl_8053AAF8[0x7e] == 1) {
            s32 upgradeEnabled;
            s32 stageGroup = *(s32*)(lbl_80529DEC + 0x118);
            s32 stageIndex = *(s32*)(lbl_80529DEC + 0x11c);
            if (stageGroup < 0 || stageGroup > 7) {
                upgradeEnabled = 0;
            } else if (stageIndex < 0 || stageIndex > 3) {
                upgradeEnabled = 0;
            } else {
                u8* saves = lbl_8050EC80;
                u32 mask = 1u << (stageIndex + stageGroup * 4);
                s32 slot = *(s32*)(saves + 0x10);
                upgradeEnabled = mask & *(u32*)(saves + 0x28 + 0xc8 * slot);
                upgradeEnabled = upgradeEnabled != 0;
            }
            if (upgradeEnabled != 0) {
                rewardId = *(s32*)(chest + TKRARewardFields::REWARD_ID);
                if (rewardId <= 2 || rewardId == 0x2f) {
                    s32 playerCount = fn_80138A30(lbl_8053AAF8);
                    if (*(s32*)(chest + TKRARewardFields::OPENING_PLAYER) == fn_801F6058(GetActorPool(), playerCount - 1)) {
                        upgradeChance = 20;
                        if (fn_80138A30(lbl_8053AAF8) == 3) {
                            upgradeChance = 30;
                        } else if (fn_80138A30(lbl_8053AAF8) == 4) {
                            upgradeChance = 50;
                        }
                        if (fn_801CD664(100) <= upgradeChance) {
                            *(s32*)(chest + TKRARewardFields::REWARD_ID) = 0x20;
                        }
                    }
                }
            }
        }
        spawnOffsetX = lbl_805413B0;
        spawnOffsetY = lbl_805413B4;
        for (playerIndex = 0, recipientBits = 0; playerIndex < 4; playerIndex++, recipientBits += 0x1000000) {
            JGeometry::TVec3f playerPos;
            JGeometry::TVec3f spawnPos;
            playerPos = *GetPlayerPosition(playerIndex);
            spawnPos = playerPos;
            spawnPos.x = spawnOffsetX + playerPos.x;
            spawnPos.y = playerPos.y - spawnOffsetY;
            spawnPos.z = playerPos.z;
            rewardId = *(s32*)(chest + TKRARewardFields::REWARD_ID);
            if (rewardId >= TKRARewardFields::GROUP_REWARD_MIN) {
                if (lbl_8053AAF8[0x7e] == 1) {
                    if ((u8)IsPlayerLinked(playerIndex) == 1) {
                        if (*(s32*)(chest + TKRARewardFields::LINK_TARGET_PLAYER) == GetPlayerLinkTargetIndex(playerIndex)) {
                            if (playerIndex == *(s32*)(chest + TKRARewardFields::OPENING_PLAYER)) {
                                spawnParam = (*(u32*)(chest + TKRARewardFields::OPENING_PLAYER) << 26) + (spawnParam = *(u32*)(chest + TKRARewardFields::REWARD_ID) + recipientBits);
                                playerRoom = fn_8023DE58(playerIndex);
                                Actor_CreateByID(GetActorPool(), 'IMUP', playerRoom, &spawnPos, spawnParam, -1, -1);
                            } else {
                                spawnParam = 0x10000000 + (spawnParam = (*(u32*)(chest + TKRARewardFields::OPENING_PLAYER) << 26) + (*(u32*)(chest + TKRARewardFields::REWARD_ID) + recipientBits));
                                playerRoom = fn_8023DE58(playerIndex);
                                Actor_CreateByID(GetActorPool(), 'IMUP', playerRoom, &spawnPos, spawnParam, -1, -1);
                            }
                        }
                    } else if (playerIndex == *(s32*)(chest + TKRARewardFields::LINK_TARGET_PLAYER)) {
                        if (playerIndex == *(s32*)(chest + TKRARewardFields::OPENING_PLAYER)) {
                            spawnParam = (*(u32*)(chest + TKRARewardFields::OPENING_PLAYER) << 26) + (spawnParam = *(u32*)(chest + TKRARewardFields::REWARD_ID) + recipientBits);
                            playerRoom = fn_8023DE58(playerIndex);
                            Actor_CreateByID(GetActorPool(), 'IMUP', playerRoom, &spawnPos, spawnParam, -1, -1);
                        } else {
                            spawnParam = 0x10000000 + (spawnParam = (*(u32*)(chest + TKRARewardFields::OPENING_PLAYER) << 26) + (*(u32*)(chest + TKRARewardFields::REWARD_ID) + recipientBits));
                            playerRoom = fn_8023DE58(playerIndex);
                            Actor_CreateByID(GetActorPool(), 'IMUP', playerRoom, &spawnPos, spawnParam, -1, -1);
                        }
                    }
                } else {
                    openingPlayer = *(s32*)(chest + TKRARewardFields::OPENING_PLAYER);
                    if (playerIndex == openingPlayer) {
                        playerRoom = fn_8023DE58(playerIndex);
                        Actor_CreateByID(GetActorPool(), 'IMUP', playerRoom, &spawnPos, ((u32)openingPlayer << 26) + (rewardId + recipientBits), -1, -1);
                    } else {
                        playerRoom = fn_8023DE58(playerIndex);
                        spawnParam = 0x10000000 + (spawnParam = ((u32)openingPlayer << 26) + (rewardId + recipientBits));
                        Actor_CreateByID(GetActorPool(), 'IMUP', playerRoom, &spawnPos, spawnParam, -1, -1);
                    }
                }
            } else {
                if ((u8)IsPlayerLinked(playerIndex) == 1 && *(s32*)(chest + TKRARewardFields::LINK_TARGET_PLAYER) == GetPlayerLinkTargetIndex(playerIndex)) {
                    if (playerIndex == *(s32*)(chest + TKRARewardFields::OPENING_PLAYER)) {
                        spawnParam = 0x800000 + (spawnParam = (*(u32*)(chest + TKRARewardFields::OPENING_PLAYER) << 26) + (*(u32*)(chest + TKRARewardFields::REWARD_ID) + recipientBits));
                        playerRoom = fn_8023DE58(playerIndex);
                        Actor_CreateByID(GetActorPool(), 'IMUP', playerRoom, &spawnPos, spawnParam, -1, -1);
                    }
                } else if (playerIndex == *(s32*)(chest + TKRARewardFields::LINK_TARGET_PLAYER) && playerIndex == *(s32*)(chest + TKRARewardFields::OPENING_PLAYER)) {
                    spawnParam = 0x800000 + (spawnParam = (*(u32*)(chest + TKRARewardFields::OPENING_PLAYER) << 26) + (*(u32*)(chest + TKRARewardFields::REWARD_ID) + recipientBits));
                    playerRoom = fn_8023DE58(playerIndex);
                    Actor_CreateByID(GetActorPool(), 'IMUP', playerRoom, &spawnPos, spawnParam, -1, -1);
                }
            }
        }
        if (*(s32*)(chest + TKRARewardFields::OPEN_MODE) == TKRARewardFields::TILE_CHEST) {
            fn_80230FD0(*(s32*)(chest + TKRARewardFields::OPENING_PLAYER), 0x20013);
            fn_802A3948(lbl_8053AC98, chest + TKRARewardFields::TILE_POSITION_X, 0, *(s32*)(chest + TKRARewardFields::ROOM), 0x10);
            tileFlagIndex = fn_802D4C10(fn_802D6A9C(), *(s32*)(chest + TKRARewardFields::ROOM), *(u32*)(chest + TKRARewardFields::TILE_ID));
            if (tileFlagIndex != -1) {
                fn_802D7D00(fn_802D6A9C(), *(s32*)(chest + TKRARewardFields::ROOM), tileFlagIndex, 1);
            }
            JGeometry::TVec3f firstEffectPos(lbl_805413B8 + *(f32*)(chest + TKRARewardFields::TILE_POSITION_X), lbl_805413B8 + *(f32*)(chest + TKRARewardFields::TILE_POSITION_Y), lbl_805413BC);
            SpawnParticleEffect(*(s32*)(chest + TKRARewardFields::ROOM), &firstEffectPos, 0xd0, 0, 0, 0, 0, 1, lbl_805413B0);
            JGeometry::TVec3f secondEffectPos(lbl_805413B8 + *(f32*)(chest + TKRARewardFields::TILE_POSITION_X), lbl_805413B8 + *(f32*)(chest + TKRARewardFields::TILE_POSITION_Y), lbl_805413BC);
            SpawnParticleEffect(*(s32*)(chest + TKRARewardFields::ROOM), &secondEffectPos, 0xd1, 0, 1, 0, 0, 1, lbl_805413B0);
        }
        opened = 1;
    }
    return opened;
}

// ---- Tkra_EmptyHook.cpp ----
// Tkra_EmptyHook - TKRA: empty no-op override (0x4, leaf, no extab needed)
extern "C" {

void Tkra_EmptyHook(void) {}

}

#include "JSystem/JGeometry/Vec.h"
struct TkraG { u8 pad[0x131df]; u8 arr[4]; };
extern "C" TkraG* fn_802D6A9C(void);
extern "C" u32 fn_80226BC4(f32* pos, s32 room);
extern "C" u8 fn_802D49A8(void* g, s32 room, u16 idx);
extern const f32 lbl_805413B0;
extern const f32 lbl_805413B4;
extern const f32 lbl_805413B8;
extern const f32 lbl_805413BC;
extern const f32 lbl_805413C0;
extern const f32 lbl_805413C8;
extern const f32 lbl_805413CC;
extern const f32 lbl_805413D0;
extern const f32 lbl_805413D4;
extern const f32 lbl_805413E8;

#include "JSystem/JGeometry/Box.h"
#include "Game/ItemBase.h"
extern "C" s32 fn_8023AF14(void*, s32, s32, f32);
extern "C" u16 fn_802F9908(void*, s32, u32);
extern "C" s32 fn_80230CFC(s32);
extern "C" void fn_8022FEB8(void*, s32, s32, s32, s32);
extern "C" bool IsPlayerLinked(s32);
extern "C" s32 GetPlayerLinkTargetIndex(s32);
extern "C" bool fn_8023EFEC(s32);
extern "C" s32 fn_8022EA0C(s32);
extern "C" s32 fn_8030AAF4(s32);
extern "C" u32 fn_80309D6C(void*, s32, u32);
extern "C" JGeometry::TVec3f* GetPlayerPosition(s32);
extern "C" s32 fn_8023DE58(s32);
extern "C" s32 Actor_CreateByID(void*, u32, s32, JGeometry::TVec3f*, u32, s32, s32);
extern char* lbl_8053AB10;
extern void* lbl_8053AD30;

struct TKRA {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual u8 open();
};

inline u8 tkraRoomMode(char* p) {
    s32 room = *(s32*)(p + 4);
    TkraG* g = fn_802D6A9C();
    return g->arr[(u32)room];
}

inline s32 tkraSpawnItem(char* p, s32 player, u32 bits, JGeometry::TVec3f* pos) {
    u32 param;
    s32 room;
    param = *(u32*)(p + 0x234) + (param = (*(u32*)(p + 0x244) << 26) + 0x80000000 + bits);
    room = fn_8023DE58(player);
    return Actor_CreateByID(GetActorPool(), 'IMUP', room, pos, param, -1, -1);
}

// TKRA update (vtable slot 3). A chest opens for the player who stands at it, faces it and
// presses A; in a room seen from the side, facing left or right will do as well. The other
// open modes hand the reward to the player named in the spawn parameter.
extern "C" void fn_802EB90C(char* this_) {
    char* p = this_;
    u32 playerBits;
    char* messageSlot;
    s32 i;
    JGeometry::TBox2f box;
    f32 x, y;
    f32 offsetY;
    f32 offsetX;
    y = ((TkraChest*)p)->y;
    x = ((TkraChest*)p)->x;
    if (tkraRoomMode(p)) {
        ((TkraChest*)p)->left = -10.0f;
        ((TkraChest*)p)->top = 2.0f;
        ((TkraChest*)p)->right = 10.0f;
        ((TkraChest*)p)->bottom = 5.0f;
    } else {
        ((TkraChest*)p)->left = -6.0f;
        ((TkraChest*)p)->top = 0.0f;
        ((TkraChest*)p)->right = 6.0f;
        ((TkraChest*)p)->bottom = 5.0f;
    }
    box.set(*(JGeometry::TBox2f*)&((TkraChest*)p)->left);
    box.addPos(x, y);
    ((TkraChest*)p)->openingPlayer = fn_8023AF14(&box, ((TkraChest*)p)->room, 0, 0.0f);
    switch (((TkraChest*)p)->state) {
    case TKRA_WAIT_FOR_CHEST:
        if ((u16)fn_802F9908(*(void**)(lbl_8053AB10 + 0x20), ((TkraChest*)p)->room, ((TkraChest*)p)->tile) == TKRA_CHEST_TILE) {
            ((TkraChest*)p)->state = TKRA_CLOSED;
        }
        break;
    case TKRA_CLOSED: {
        u8 isFacing = 0;
        if (((TkraChest*)p)->openingPlayer < 0) break;
        // fn_80230CFC: the player's direction, 0 right, 1 left, 2 down, 3 up
        if (tkraRoomMode(p)) {
            if (fn_80230CFC(((TkraChest*)p)->openingPlayer) == 3 || fn_80230CFC(((TkraChest*)p)->openingPlayer) == 0 ||
                fn_80230CFC(((TkraChest*)p)->openingPlayer) == 1) {
                isFacing = 1;
            }
        } else if (fn_80230CFC(((TkraChest*)p)->openingPlayer) == 3) {
            isFacing = 1;
        }
        if (isFacing == 1) {
            ((TkraChest*)p)->left = -20.0f;
            ((TkraChest*)p)->top = -18.0f;
            ((TkraChest*)p)->right = 20.0f;
            ((TkraChest*)p)->bottom = 18.0f;
            box.set(*(JGeometry::TBox2f*)&((TkraChest*)p)->left);
            box.addPos(x, y);
            fn_8022FEB8(&box, ((TkraChest*)p)->room, ((TkraChest*)p)->handle, 1, 1);
        }
        ((TkraChest*)p)->openingLeader = ((TkraChest*)p)->openingPlayer;
        if (IsPlayerLinked(((TkraChest*)p)->openingPlayer)) {
            ((TkraChest*)p)->openingLeader = GetPlayerLinkTargetIndex(((TkraChest*)p)->openingPlayer);
        }
        // 0x100: the A button
        if (isFacing == 1 && !fn_8023EFEC(((TkraChest*)p)->openingPlayer) &&
            ((TkraChest*)p)->openingPlayer == fn_8022EA0C(((TkraChest*)p)->openingPlayer) &&
            fn_80309D6C(lbl_8053AD30, fn_8030AAF4(((TkraChest*)p)->openingLeader), 0x100) != 0 &&
            ((TKRA*)p)->open()) {
            ((TkraChest*)p)->active = 0;
        }
        break;
    }
    case TKRA_GIVE_AT_ONCE: {
        ((TkraChest*)p)->openingPlayer = ((TkraChest*)p)->recipient;
        ((TkraChest*)p)->openingLeader = ((TkraChest*)p)->openingPlayer;
        if (IsPlayerLinked(((TkraChest*)p)->openingPlayer)) {
            ((TkraChest*)p)->openingLeader = GetPlayerLinkTargetIndex(((TkraChest*)p)->openingPlayer);
        }
        offsetX = lbl_805413B0;
        offsetY = lbl_805413B4;
        for (i = 0, playerBits = 0, messageSlot = p; i < 4; i++, playerBits += 0x1000000, messageSlot += 4) {
            JGeometry::TVec3f playerPos;
            JGeometry::TVec3f messagePos;
            playerPos = *GetPlayerPosition(i);
            messagePos = playerPos;
            messagePos.x = offsetX + playerPos.x;
            messagePos.y = playerPos.y - offsetY;
            messagePos.z = playerPos.z;
            if ((u8)IsPlayerLinked(i) == 1) {
                if (i == ((TkraChest*)p)->recipient) {
                    ((TkraChest*)messageSlot)->messages[0] = tkraSpawnItem(p, i, playerBits, &messagePos);
                }
            } else if (i == ((TkraChest*)p)->recipient) {
                s32 room;
                u32 param;
                param = ((TkraChest*)p)->reward + (param = (*(u32*)&((TkraChest*)p)->recipient << 26) + 0x80000000 + playerBits);
                room = fn_8023DE58(i);
                ((TkraChest*)messageSlot)->messages[0] = Actor_CreateByID(GetActorPool(), 'IMUP', room, &messagePos, param, -1, -1);
            }
        }
        if (((TkraChest*)p)->openMode != 1) {
            ((TkraChest*)p)->active = 0;
        } else {
            ((TkraChest*)p)->state = TKRA_DONE;
        }
        break;
    }
    case TKRA_OPEN_WHEN_READY:
        ((TkraChest*)p)->openingPlayer = ((TkraChest*)p)->recipient;
        ((TkraChest*)p)->openingLeader = ((TkraChest*)p)->openingPlayer;
        if (IsPlayerLinked(((TkraChest*)p)->openingPlayer)) {
            ((TkraChest*)p)->openingLeader = GetPlayerLinkTargetIndex(((TkraChest*)p)->openingPlayer);
        }
        if (((TKRA*)p)->open()) {
            ((TkraChest*)p)->active = 0;
        }
        break;
    case TKRA_DONE:
        break;
    }
}

extern "C" void fn_802EBDCC(char* this_) {
    *(s32*)(this_ + 0x234) = *(u32*)(this_ + 0x90) & 0xff;
    *(s32*)(this_ + 0x238) = (*(u32*)(this_ + 0x90) >> 8) & 0xf;
    *(s32*)(this_ + 0x244) = (*(u32*)(this_ + 0x90) >> 12) & 0xf;
    if (*(s32*)(this_ + 0x244) >= 4) {
        *(s32*)(this_ + 0x244) = -1;
    }
    s32 k = *(s32*)(this_ + 0x234);
    if ((k >= 0x1a && k < 0x20) || (k >= 0x26 && k < 0x2a) || (k >= 0x3b && k < 0x40) || k >= 0x4b ||
        (k == 0x2e && *(s32*)(this_ + 0x4) >= 8)) {
        *(s32*)(this_ + 0x234) = 0;
    }
    *(JGeometry::TVec3<f32>*)(this_ + 0x25c) = *(JGeometry::TVec3<f32>*)(this_ + 0xc);
    *(f32*)(this_ + 0xc) += lbl_805413B8;
    *(f32*)(this_ + 0x10) += lbl_805413B4;
    s32 room = *(s32*)(this_ + 0x4);
    TkraG* g = fn_802D6A9C();
    if (g->arr[room] != 0) {
        *(f32*)(this_ + 0x60) = lbl_805413C0;
        *(f32*)(this_ + 0x64) = lbl_805413E8;
        *(f32*)(this_ + 0x68) = lbl_805413C8;
        *(f32*)(this_ + 0x6c) = lbl_805413CC;
    } else {
        *(f32*)(this_ + 0x60) = lbl_805413D0;
        *(f32*)(this_ + 0x64) = lbl_805413BC;
        *(f32*)(this_ + 0x68) = lbl_805413D4;
        *(f32*)(this_ + 0x6c) = lbl_805413CC;
    }
    JGeometry::TVec2<f32> p(*(f32*)(this_ + 0x25c), *(f32*)(this_ + 0x260));
    *(u32*)(this_ + 0x23c) = fn_80226BC4((f32*)&p, *(s32*)(this_ + 0x4));
    if (fn_802D49A8(fn_802D6A9C(), *(s32*)(this_ + 0x4), *(u32*)(this_ + 0x23c)) == 1) {
        this_[0x11c] = 0;
    }
    if (*(s32*)(this_ + 0x238) == 0) {
        *(s32*)(this_ + 0x230) = 0;
    } else if (*(s32*)(this_ + 0x238) == 2) {
        *(s32*)(this_ + 0x230) = 3;
    } else {
        *(s32*)(this_ + 0x230) = 2;
    }
    *(s32*)(this_ + 0x248) = -1;
    *(s32*)(this_ + 0x24c) = -1;
    *(s32*)(this_ + 0x250) = -1;
    *(s32*)(this_ + 0x254) = -1;
    *(s32*)(this_ + 0x258) = -1;
}

// Shared JAudio pool __sinit (docs/game/sinit_pools.md). Drop the ESD
// macros/typedefs that clash with the JSystem headers first.
#undef ALIGN_NEXT
#undef ALIGN_PREV
#undef ARRAY_SIZE
#undef ASM
#undef ATTRIBUTE_ALIGN
#undef IS_ALIGNED
#undef IS_NOT_ALIGNED
#undef MACROS_H
#undef MAX
#undef MIN
#undef NULL
#define NULL 0
#define unknown jsys_unknown
#include "JSystem/JAudio/JASFakeMatchFSA.h"
