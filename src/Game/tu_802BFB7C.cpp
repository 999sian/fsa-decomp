// LSTI (lost item): a sub-weapon lying on the ground.
#include "types.h"
#define GAME_ACTOR_USE_SDK_VEC
#include "Game/Lsti.h"
#include "Game/ItemBase.h"
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JAudio/JASFakeMatchFSA.h"
#include "Game/PlayerWarp.h"


extern "C" char lbl_804A8C80[];
extern "C" void __dt__5ActorFv(void*, int);
void operator delete(void*);
extern "C" f32 lbl_80540C40;
extern "C" const f32 lbl_80540C38;
extern "C" f32 lbl_80540C44;
extern "C" char lbl_8046D54C[];
extern "C" u8* gGraphicsMgr;
extern "C" void Actor_DrawSprite(void* a, const char* name, s32 id, void* rec, s32 p5, f32 f6, f32 f7);
extern "C" void Actor_SyncSpriteToGba(void*, s32, void*, s32, s32, s32, s32, s32, s32, s32);
struct Col4;
extern "C" void LightRenderer_DrawShadow(void*, s32, void*, Col4, f32);
extern "C" u8* fn_8020D58C(void);
extern "C" u8 fn_8020D6AC(u8* a, s32 b, s32 c, s32 d, s32 e);
extern "C" s32 getMapCellType(s32 a, s32 b);
extern "C" s32 getMapTileId(s32 a, s32 b);
extern "C" u8* GetAreaManager(void);

extern "C" f32 lbl_80540C48;
extern "C" f32 lbl_80540C4C;
extern "C" f32 lbl_80540C50;
extern "C" f32 lbl_80540C54;
extern "C" f32 lbl_80540C64;
extern "C" f32 lbl_80540C6C;
extern "C" u8* gGameContext;
extern "C" s32 RandomInt(s32 a);
extern "C" u8 Actor_ResolveTerrainCollision(char* a, void* b, s32 c);

struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
};

struct Vec2f {
    f32 x;
    f32 y;
};

struct Rec {
    u32 w00;
    u32 w04;
    u32 w08;
    u32 w0c;
    u32 w10;
    u32 w14;
    u32 w18;
    u8 b1c;
    u8 b1d;
    u8 b1e;
    u8 b1f;
    u8 b20;
    u8 b21;
    u8 b22;
    u8 b23;
    u8 b24;
    u8 b25;
    u8 b26;
    u32 w28;
    u8 b2c;
    u8 b2d;
    u8 b2e;
    u32 w30;
    u32 w34;
    u32 w38;
};

struct Col4 {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
    Col4() {}
    Col4(u8 r_, u8 g_, u8 b_, u8 a_) { r = r_; g = g_; b = b_; a = a_; }
};
extern "C" void* fn_802BFB7C(void* p, s16 flags) {
    if (p != 0) {
        *(char**)p = lbl_804A8C80;
        __dt__5ActorFv(p, 0);
        if (flags > 0) {
            operator delete(p);
        }
    }
    return p;
}

/* Movement check: returns 1 if the map cell at `pos` on `layer` blocks this
 * actor (another actor's hit box, a wall/obstacle tile kind or a blocking
 * cell type), 0 if it can move there. Touching a type 0x10-0x13 cell starts a
 * 120-frame cooldown (0x258) during which nothing blocks. */
extern "C" s32 fn_802BFBDC(char* p, s32 layer, s32 pos) {
    u8* hitWorld;
    u8* mgr;
    s32 handle;
    s32 type;
    s32 kind;

    if (*(s32*)(p + 0x258) == 0) {
        handle = *(s32*)(p + 0x198);
        hitWorld = fn_8020D58C();
        if (fn_8020D6AC(hitWorld + hitWorld[1] * 0x784 + 4, layer, pos, handle, 0)) {
            return 1;
        }
        type = (u16)getMapCellType(pos, layer);
        kind = (u16)getMapTileId(pos, layer);
        if (kind == 0x230 || kind == 0x231) {
            return 0;
        }
        if ((u32)(kind - 0x19e) <= 1 || (u32)(kind - 0x350) <= 1 || (u32)(kind - 0x342) <= 1 || (u32)(kind - 0x345) <= 1 || (u32)(kind - 0x355) <= 1 || (u32)(kind - 0x2ee) <= 1 || (u32)(kind - 0x2fe) <= 1 || (u32)(kind - 0x338) <= 1 || (u32)(kind - 0x32a) <= 1 || (u32)(kind - 0x32d) <= 1 || (u32)(kind - 0x33d) <= 1 || (u32)(kind - 0x2ce) <= 1 || (u32)(kind - 0x2de) <= 1 || (u32)(kind - 0x3b0) <= 1 || (u32)(kind - 0x3a2) <= 1 || (u32)(kind - 0x3a5) <= 1 || kind == 0x3b6 || (u32)(kind - 0x398) <= 1 || (u32)(kind - 0x38a) <= 1 || kind == 0x39d || (u32)(kind - 0x38d) <= 1 || kind == 0x39e) {
            return 1;
        }
        if (type != 0 && type != 4 && type != 5 && type != 6 && type != 7 && type != 2 && type != 3 && type != 0x50 && type != 0xe && type != 0xc && type != 0x2c && type != 0x2d && type != 0x2e && type != 0x2f && type != 0x20 && type != 0xd && type != 0x39 && type != 0x3a && type != 0x3b && type != 0x4c && type != 0x4d && type != 0x4e && type != 0x4f && type != 0x24) {
            if ((u32)(type - 0x10) <= 2 || type == 0x13) {
                *(s32*)(p + 0x258) = 0x78;
                return 0;
            }
            if ((u16)getMapTileId(pos, layer) == 0x3a || (u16)getMapTileId(pos, layer) == 0x3d) {
                return 0;
            }
            if (type == 0x25) {
                mgr = GetAreaManager();
                return mgr[0x171] == 0;
            }
            if (type == 0x26) {
                mgr = GetAreaManager();
                return mgr[0x171] == 1;
            }
            if (type != 0x22 || GetAreaManager()[0x170] == 1) {
                return 1;
            }
        }
    } else {
        *(s32*)(p + 0x258) = *(s32*)(p + 0x258) - 1;
    }
    return 0;
}

extern "C" u32 IsPlayerLinked(s32 a);
extern "C" s32 GetPlayerLinkTargetIndex(s32 a);
extern "C" BOOL fn_802308E0(s32 a);
extern "C" u8 Players_TryHoldAll(void);
extern "C" void* lbl_8053AD70;
extern "C" const u32 gLstiPickupItemIds[];
extern "C" const f32 lbl_80540C3C;
extern "C" void fn_8037AE30(void* a);
extern "C" void* GetPlayerPosition(s32 a);
extern "C" s32 GetPlayerRoom(s32 a);
extern "C" void* GetActorPool(void);
extern "C" void Actor_CreateByID(void* a, u32 id, void* rec, void* d, s32 e, s32 f, s32 g);
extern "C" u8* GetAreaManager(void);
extern "C" void fn_802D6F38(void* a, void* b, void* c, s32 d, s32 e);

#pragma opt_strength_reduction off
#pragma opt_propagation off
#pragma opt_lifetimes off
// Player `picker` picks up this lost item: if the item may be taken, spawn an IMUP pickup message
// above every player who shares it (the picker's group in link mode), then drop the room manager's
// record of the item. Returns 0 if the pickup isn't allowed.
extern "C" BOOL Lsti_GivePickup(u8* self, s32 picker) {
    u32 tableOffset;
    u32 recipientBits;
    u32 pickerBits;
    s32 i;
    s32 leader;
    s32 ownRoom;
    s32 param;
    const u8* table;
    s32 item;
    Lsti* lsti = (Lsti*)self;
    param = picker;
    leader = param;
    if ((u8)IsPlayerLinked(param)) leader = GetPlayerLinkTargetIndex(param);
    if (gGameContext[0x7e] == 1) {
        if (!(u8)fn_802308E0(leader)) return 0;
    } else {
        if (!(u8)Players_TryHoldAll()) return 0;
        fn_8037AE30(lbl_8053AD70);
    }
    item = lsti->mItem;
    if (lsti->mItemLevel == 2) item += 11;
    f32 yOffset;
    f32 xOffset;
    xOffset = lbl_80540C38;
    yOffset = lbl_80540C3C;
    tableOffset = item * 4;
    table = (const u8*)gLstiPickupItemIds;
    pickerBits = (u32)picker << 26;
    i = 0;
    recipientBits = 0;
    for (; i < 4; i++, recipientBits += 0x1000000) {
        JGeometry::TVec3<f32> playerPos(*(Vec*)GetPlayerPosition(i));
        Vec pos;
        pos.x = xOffset + playerPos.x;
        pos.y = playerPos.y - yOffset;
        pos.z = playerPos.z;
        if (gGameContext[0x7e] == 1) {
            if ((u8)IsPlayerLinked(i) == 1) {
                if (leader == GetPlayerLinkTargetIndex(i)) {
                    if (i == picker) {
                        u32 itemId = *(const u32*)(table + tableOffset);
                        param = itemId + pickerBits;
                        param = recipientBits + param;
                        ownRoom = GetPlayerRoom(i);
                        void* pool = GetActorPool();
                        Actor_CreateByID(pool, 'IMUP', (void*)ownRoom, &pos, param, -1, -1);
                    } else {
                        u32 itemId = *(const u32*)(table + tableOffset);
                        s32 room;
                        u32 sum = itemId + pickerBits;
                        u32 otherParam = sum + 0x30000000;
                        otherParam = recipientBits + otherParam;
                        room = GetPlayerRoom(i);
                        void* pool = GetActorPool();
                        Actor_CreateByID(pool, 'IMUP', (void*)room, &pos, otherParam, -1, -1);
                    }
                }
            } else if (i == leader) {
                if (i == picker) {
                    u32 itemId = *(const u32*)(table + tableOffset);
                    s32 room;
                    u32 ownParam = itemId + pickerBits;
                    ownParam = recipientBits + ownParam;
                    room = GetPlayerRoom(i);
                    void* pool = GetActorPool();
                    Actor_CreateByID(pool, 'IMUP', (void*)room, &pos, ownParam, -1, -1);
                } else {
                    u32 itemId = *(const u32*)(table + tableOffset);
                    s32 room;
                    u32 sum = itemId + pickerBits;
                    u32 otherParam = sum + 0x30000000;
                    otherParam = recipientBits + otherParam;
                    room = GetPlayerRoom(i);
                    void* pool = GetActorPool();
                    Actor_CreateByID(pool, 'IMUP', (void*)room, &pos, otherParam, -1, -1);
                }
            }
        } else {
            if (i == picker) {
                u32 itemId = *(const u32*)(table + tableOffset);
                s32 room;
                u32 ownParam = itemId + pickerBits;
                ownParam = recipientBits + ownParam;
                room = GetPlayerRoom(i);
                void* pool = GetActorPool();
                Actor_CreateByID(pool, 'IMUP', (void*)room, &pos, ownParam, -1, -1);
            } else {
                u32 itemId = *(const u32*)(table + tableOffset);
                s32 room;
                u32 sum = itemId + pickerBits;
                u32 otherParam = sum + 0x30000000;
                otherParam = recipientBits + otherParam;
                room = GetPlayerRoom(i);
                void* pool = GetActorPool();
                Actor_CreateByID(pool, 'IMUP', (void*)room, &pos, otherParam, -1, -1);
            }
        }
    }
    if (lsti->mOwner >= 0) {
        void* dropKey;
        s32 dropPlace;
        dropPlace = (s32)lsti->mDropPlace;
        dropKey = (void*)lsti->mDropKey;
        Vec2f dropPos = *(Vec2f*)&lsti->mDropX;
        fn_802D6F38(GetAreaManager(), dropKey, &dropPos, dropPlace, 0);
    }
    return 1;
}
#pragma opt_lifetimes reset
#pragma opt_propagation reset
#pragma opt_strength_reduction reset
// Draw: unless hidden (+0x230 == 1), draws the sprite (frame base + 0x40 while off the ground, else
// 0x20c or 0x182 by variant) on the TV, or syncs it to the GBA screen, blinking while +0x248 / +0x254
// count down; then draws its shadow.
extern "C" void fn_802C0278(char* p) {
    s32 screen;
    u8* recBytes;
    u32 unused;

    if (*(s32*)(p + 0x230) == 1) {
        return;
    }
    screen = *(s32*)(p + 4);
    if (screen == 0) {
        DrawRec rec;
        recBytes = (u8*)&rec;
        recBytes[0x13] = (u8)*(s32*)(p + 0x24c); // low byte of rec.w10
        if (*(f32*)(p + 0x14) != lbl_80540C40) {
            Actor_DrawSprite(p, lbl_8046D54C, *(s32*)(p + 0x238) + 0x40, &rec, 0, lbl_80540C38, lbl_80540C38);
        } else if (*(s32*)(p + 0x23c) == 2) {
            Actor_DrawSprite(p, lbl_8046D54C, *(s32*)(p + 0x238) + 0x20c, &rec, 0, lbl_80540C38, lbl_80540C38);
        } else {
            Actor_DrawSprite(p, lbl_8046D54C, *(s32*)(p + 0x238) + 0x182, &rec, 0, lbl_80540C38, lbl_80540C38);
        }
    } else if ((*(s32*)(p + 0x248) == 0 || (*(s32*)(p + 0x248) != 0 && (*(s32*)(p + 0x248) & 3) == 0)) &&
               (*(s32*)(p + 0x254) >= 0x78 || (*(s32*)(p + 0x254) != 0 && (*(s32*)(p + 0x254) & 3) == 0))) {
        if (*(f32*)(p + 0x14) != lbl_80540C40) {
            Actor_SyncSpriteToGba(*(void**)(p + 0x198), screen, p + 0xc, *(s32*)(p + 0x238) + 0x40, 0, 2, -1, 0, 0, 0);
        } else if (*(s32*)(p + 0x23c) == 2) {
            Actor_SyncSpriteToGba(*(void**)(p + 0x198), screen, p + 0xc, *(s32*)(p + 0x238) + 0x20c, 0, 2, -1, 0, 0, 0);
        } else {
            Actor_SyncSpriteToGba(*(void**)(p + 0x198), screen, p + 0xc, *(s32*)(p + 0x238) + 0x182, 0, 2, -1, 0, 0, 0);
        }
    }
    s32 room = *(s32*)(p + 4);
    Col4 shadowColor(0, 0, 0, 0x80);
    LightRenderer_DrawShadow(*(void**)(gGraphicsMgr + 0x2c), room, p + 0xc, shadowColor, lbl_80540C44);
}

extern "C" u8 Actor_GetOverlappingPlayerMask(void* a, s32 b);
extern "C" s32 Player_GetFacingByIndex(s32 a);
// Pushes the item away from every player standing on it, along the axis the player is facing: half of what is
// missing to 15 units, each call. In rooms seen from the side it's only pushed left and right. If that puts it
// into a wall, it goes back to where it was. The hit box is a little smaller while this is checked.
extern "C" void Lsti_PushOutOfPlayers(char* self) {
    s32 room;
    ((Lsti*)self)->mHitBoxMinX = -6.0f;
    ((Lsti*)self)->mHitBoxMinY = -6.0f;
    ((Lsti*)self)->mHitBoxMaxX = 6.0f;
    ((Lsti*)self)->mHitBoxMaxY = 6.0f;
    JGeometry::TVec3<f32> oldPos(*(JGeometry::TVec3<f32>*)&((Lsti*)self)->mPos);
    u8 playerMask = Actor_GetOverlappingPlayerMask(self, -1);
    if (playerMask) {
        u8 playerBit = 1;
        for (s32 player = 0; player < 4; player++, playerBit <<= 1) {
            if (playerMask & playerBit) {
                JGeometry::TVec3<f32> playerPos(*(JGeometry::TVec3<f32>*)GetPlayerPosition(player));
                s32 distX = (f32)__fabs(((Lsti*)self)->mPos.x - playerPos.x);
                s32 distY = (f32)__fabs(((Lsti*)self)->mPos.y - playerPos.y);
                s32 facing = Player_GetFacingByIndex(player);
                // The distance is only checked for one facing of each axis (here and below).
                if ((distX >= 0 && distX <= 15 && facing == PLAYER_FACING_RIGHT) || facing == PLAYER_FACING_LEFT) {
                    if (((Lsti*)self)->mPos.x > playerPos.x) {
                        ((Lsti*)self)->mPos.x += (f32)((15 - distX) >> 1);
                    } else {
                        ((Lsti*)self)->mPos.x -= (f32)((15 - distX) >> 1);
                    }
                }
                room = ((Lsti*)self)->mRoom;
                u8* roomManager = GetAreaManager();
                // Byte 0x131df + room: the room is seen from the side.
                if (roomManager[room + 0x131df] == 0) {
                    if ((distY >= 0 && distY <= 15 && facing == PLAYER_FACING_UP) || facing == PLAYER_FACING_DOWN) {
                        if (((Lsti*)self)->mPos.y > playerPos.y) {
                            ((Lsti*)self)->mPos.y += (f32)((15 - distY) >> 1);
                        } else {
                            ((Lsti*)self)->mPos.y -= (f32)((15 - distY) >> 1);
                        }
                    }
                }
            }
        }
    }
    if (playerMask) {
        if (Actor_ResolveTerrainCollision(self, 0, 0) == 1) {
            *(JGeometry::TVec3<f32>*)&((Lsti*)self)->mPos = oldPos;
        }
    }
    ((Lsti*)self)->mHitBoxMinX = -8.0f;
    ((Lsti*)self)->mHitBoxMinY = -8.0f;
    ((Lsti*)self)->mHitBoxMaxX = 8.0f;
    ((Lsti*)self)->mHitBoxMaxY = 8.0f;
}

extern "C" f32 lbl_80540C60;
extern "C" f32 lbl_80540C68;
extern "C" s32 FindPlayerInBox(f32* box, s32 room, s32 zero, f32 z = lbl_80540C40);
extern "C" void PlayerMgr_OfferInteraction(s32 a, s32 room, s32 handle, s32 d, s32 e);
extern "C" BOOL Talk_IsFinished(s32 a, s32 b);
extern "C" BOOL Players_SetGroupHoldMode(s32 a, s32 b);
extern "C" BOOL Players_SetAllHoldMode(s32 a);
extern "C" void Actor_Deactivate(char* p);
extern "C" void Msg_OpenMessage(s32 a, s32 b, s32 c, s32 d, void* e, s32 f);
extern "C" void SpawnParticleEffect(s32 room, void* pos, f32 f, s32 id, s32 a, s32 b, s32 c, s32 d, s32 e);
extern "C" void Actor_PlaySound(char* p, s32 id, s32 zero);
extern "C" BOOL fn_802DE9A0(void);
extern "C" BOOL fn_802DEB58(void);
extern "C" BOOL fn_802DE7CC(void);
extern "C" BOOL fn_802D46D8(u8* mgr, s32 a, s32 b, s32 c);
extern "C" s32 GetPlayerFormation(s32 a);
extern "C" BOOL fn_8022F478(s32 a);
extern "C" BOOL fn_8022C0A0(s32 a);
extern "C" BOOL fn_8023E8F0(s32 a);
extern "C" void Lsti_PushOutOfPlayers(char* p);
extern "C" BOOL Lsti_GivePickup(u8* this_, s32 room);
extern "C" void fn_802C07DC(char* p) {
    f32 box[4];
    Vec3f zero;
    Vec3f v2;
    JGeometry::TVec3<f32> position;
    u32 tmp[2];
    s32 hit;
    s32 room;
    u8* mgr;
    s32 state;

    f32 b3, b2, b1, b0, raw;
    f32 y = *(f32*)(p + 0x10);
    f32 x = *(f32*)(p + 0xc);
    box[0] = *(f32*)(p + 0x60); b0 = box[0] + x;
    box[1] = *(f32*)(p + 0x64); b1 = box[1] + y;
    box[2] = *(f32*)(p + 0x68); b2 = box[2] + x;
    raw = *(f32*)(p + 0x6c); b3 = raw + y; box[3] = raw;
    box[0] = b0; box[1] = b1; box[2] = b2; box[3] = b3;
    hit = FindPlayerInBox(box, *(s32*)(p + 4), 0, 0.0f);
    if (*(s32*)(p + 0x248) != 0) {
        if (*(s32*)(p + 0x250) != 0) {
            *(s32*)(p + 0x24c) -= 8;
            if (*(s32*)(p + 0x24c) < 0x3c) {
                *(s32*)(p + 0x250) = 0;
            }
        } else {
            *(s32*)(p + 0x24c) += 8;
            if (*(s32*)(p + 0x24c) >= 0xff) {
                *(s32*)(p + 0x24c) = 0xff;
                *(s32*)(p + 0x250) = 1;
            }
        }
        *(s32*)(p + 0x248) -= 1;
        if (*(s32*)(p + 0x248) == 0) {
            *(s32*)(p + 0x24c) = 0xff;
            *(s32*)(p + 0x250) = 1;
        }
    }
    state = *(s32*)(p + 0x230);
    switch (state) {
    case 0:
        *(JGeometry::TVec3<f32>*)(p + 0xc) += *(JGeometry::TVec3<f32>*)(p + 0x3c);
        room = *(s32*)(p + 4);
        mgr = GetAreaManager();
        if (mgr[0x131df + room] == 0) {
            if (*(f32*)(p + 0x14) > 0.0f) {
                *(f32*)(p + 0x44) = *(f32*)(p + 0x44) - lbl_80540C60;
                zero.x = 0.0f;
                zero.y = 0.0f;
                zero.z = 0.0f;
                if (Actor_ResolveTerrainCollision(p, &zero, 0)) {
                    if (zero.x != lbl_80540C40) {
                        *(f32*)(p + 0x3c) = *(f32*)(p + 0x3c) * lbl_80540C64;
                    }
                    if (zero.y != lbl_80540C40) {
                        *(f32*)(p + 0x40) = *(f32*)(p + 0x40) * lbl_80540C64;
                    }
                }
            } else if (*(f32*)(p + 0x14) <= 0.0f) {
                *(f32*)(p + 0x14) = 0.0f;
                *(f32*)(p + 0x44) = 0.0f;
                *(f32*)(p + 0x40) = 0.0f;
                *(f32*)(p + 0x3c) = 0.0f;
            }
        } else {
                if (Actor_ResolveTerrainCollision(p, &v2, 0) == 1 && 0.0f != v2.y) {
                    *(f32*)(p + 0x44) = 0.0f;
                *(f32*)(p + 0x40) = 0.0f;
                *(f32*)(p + 0x3c) = 0.0f;
                }
                *(f32*)(p + 0x40) = *(f32*)(p + 0x40) + lbl_80540C68;
        }
        Lsti_PushOutOfPlayers(p);
        if (hit >= 0) {
            if ((u8)fn_8022C0A0(hit)) {
                if ((u8)fn_8023E8F0(hit) && (u8)Lsti_GivePickup((u8*)p, hit) == 1) {
                *(s32*)(p + 0xb0) = 0;
                *(s32*)(p + 0x230) = 1;
                return;
                }
            } else {                if (*(u8*)(gGameContext + 0x7f) == 1 && (GetPlayerFormation(hit) != 4 || !(u8)fn_8022F478(hit))) {
                    *(s32*)(p + 0x260) = hit;
                    if ((u8)IsPlayerLinked(hit)) {
                        *(s32*)(p + 0x260) = GetPlayerLinkTargetIndex(hit);
                    }
                    if (!(u8)fn_802D46D8(GetAreaManager(), *(s32*)(p + 0x260), 0x151, 0) && (u8)fn_802DE7CC()) {
                        *(s32*)(p + 0x25c) = hit;
                        if (GetPlayerFormation(hit) != 4) {
                            *(s32*)(p + 0x25c) = *(s32*)(p + 0x260);
                        }
                        if (*(u8*)(gGameContext + 0x7e) == 1) {
                            if ((u8)fn_802308E0(*(s32*)(p + 0x260)) == 1) {
                                PlayerMgr_OfferInteraction(*(s32*)(p + 0x25c), *(s32*)(p + 4), *(s32*)(p + 0x198), 0, 0);
                                *(s32*)(p + 0x230) = 2;
                                return;
                            }
                        } else if (Players_TryHoldAll() == 1) {
                            PlayerMgr_OfferInteraction(*(s32*)(p + 0x25c), *(s32*)(p + 4), *(s32*)(p + 0x198), 0, 0);
                            *(s32*)(p + 0x230) = 2;
                            return;
                        }
                    }
                }
            }
        }

        {
            s32 type = getMapCellType((s32)(p + 0xc), *(s32*)(p + 4));
            if ((u16)type == 3 || (u16)type == 14 || (u16)type == 13) {
                if ((u16)type == 14) {
                    if ((u8)fn_802DE9A0()) {
                        SpawnParticleEffect(*(s32*)(p + 4), p + 0xc, lbl_80540C38, 0x2a9, -1, 1, 0, 0, 1);
                        SpawnParticleEffect(*(s32*)(p + 4), p + 0xc, lbl_80540C38, 0x2aa, 0, 0, 0, 0, 1);
                        Actor_PlaySound(p, 0x5005f, 0);
                    } else if ((u8)fn_802DEB58()) {
                        SpawnParticleEffect(*(s32*)(p + 4), p + 0xc, lbl_80540C38, 0x45e, -1, 1, 0, 0, 1);
                        SpawnParticleEffect(*(s32*)(p + 4), p + 0xc, lbl_80540C38, 0x45f, 0, 0, 0, 0, 1);
                        Actor_PlaySound(p, 0x5003f, 0);
                    }
                } else if ((u16)type == 13) {
                    SpawnParticleEffect(*(s32*)(p + 4), p + 0xc, lbl_80540C38, 0x3d0, 0, 1, 0, 0, 1);
                    Actor_PlaySound(p, 0x30022, 0);
                }
                *(u8*)(p + 0x11c) = 0;
            } else {
        if (*(u8*)(gGameContext + 0x7f) == 0) {
            *(s32*)(p + 0x254) -= 1;
            if (*(s32*)(p + 0x254) <= 0x78) {
                if (*(s32*)(p + 0x250) != 0) {
                    *(s32*)(p + 0x24c) -= 8;
                    if (*(s32*)(p + 0x24c) < 0x3c) {
                        *(s32*)(p + 0x250) = 0;
                    }
                } else {
                    *(s32*)(p + 0x24c) += 8;
                    if (*(s32*)(p + 0x24c) >= 0xff) {
                        *(s32*)(p + 0x24c) = 0xff;
                        *(s32*)(p + 0x250) = 1;
                    }
                }
                if (*(s32*)(p + 0x254) == 0) {
                    *(u8*)(p + 0x11c) = 0;
                }
            }
        }

            }
        }
        break;
    default:
        *(u8*)(p + 0x11c) = 0;
        if (*(s32*)(p + 0x234) == 1) {
            Actor_Deactivate(p);
        } else {
            void* owner;
            s32 item;
            item = *(s32*)(p + 0x270);
            owner = *(void**)(p + 0x264);
            const u32* words = (u32*)(p + 0x268);
            u32 t1, t0;
            t0 = *words++;
            t1 = *words;
            tmp[0] = t0;
            tmp[1] = t1;
            fn_802D6F38(GetAreaManager(), owner, tmp, item, 0);
        }
        break;
    case 2:
        PlayerMgr_OfferInteraction(*(s32*)(p + 0x25c), *(s32*)(p + 4), *(s32*)(p + 0x198), 0, 0);
        {
            s32 handle = *(s32*)(p + 0x198);
            s32 area = *(s32*)(p + 4);
            position = *(JGeometry::TVec3<f32>*)(p + 0xc);
            Msg_OpenMessage(*(s32*)(p + 0x25c), 0x151, handle, area, &position, 4);
        }
        *(s32*)(p + 0x230) = 3;
        break;
    case 3:
        PlayerMgr_OfferInteraction(*(s32*)(p + 0x25c), *(s32*)(p + 4), *(s32*)(p + 0x198), 0, 0);
        if (!(u8)Talk_IsFinished(*(s32*)(p + 0x25c), *(s32*)(p + 0x198))) {
            return;
        }
        if (*(u8*)(gGameContext + 0x7e) == 1) {
            if ((u8)Players_SetGroupHoldMode(*(s32*)(p + 0x260), 0) == 1) {
                *(s32*)(p + 0x230) = 0;
            }
        } else {
            if ((u8)Players_SetAllHoldMode(0) == 1) {
                *(s32*)(p + 0x230) = 0;
            }
        }
        break;

    }
}

extern "C" void fn_802C0EE0(char* p) {
    f32 z = lbl_80540C40;
    *(f32*)(p + 0x44) = z;
    *(f32*)(p + 0x40) = z;
    *(f32*)(p + 0x3c) = z;
    *(s32*)(p + 0x248) = 0;
    if (*(s32*)(p + 0x254) < 0xb4) {
        *(s32*)(p + 0x254) = 0xb4;
    }
    *(s32*)(p + 0x24c) = 0xff;
    *(s32*)(p + 0x250) = 1;
}

// LSTI init (vtable slot 1): decodes the spawn parameter, then makes the item pop out of
// the ground unless it was placed in the room. Items dropped by a player are added to the
// room manager's list, so that they're still there when the room is entered again.
extern "C" void fn_802C0F20(Lsti* item) {
    s32 value;
    s32 random;
    s32 temp;
    u32 screenY;

    item->mItem = (s32)item->field_90 & 0x7f;
    value = item->mItem;
    if (value == 0xb || value == 0x16) {
        item->mItemLevel = (item->field_90 >> 22) & 0x1f;
        item->mOrigin = (item->field_90 >> 7) & 0x1f;
        item->field_240 = (item->field_90 >> 12) & 0x1f;
        item->mOwner = (item->field_90 >> 17) & 0x1f;
    } else {
        item->mItemLevel = (item->field_90 >> 22) & 0x1f;
        item->mOrigin = (item->field_90 >> 7) & 0x1f;
        item->field_240 = (item->field_90 >> 12) & 0x1f;
        item->mOwner = (item->field_90 >> 17) & 0x1f;
        if (item->mOwner >= 4) {
            item->mOwner = -1;
        }
    }
    item->mFlagsB0 = 0x20000;
    item->mDropKey = item->field_90;
    {
        f32 x = item->mPos.x;
        f32 y = item->mPos.y;
        item->mDropX = x;
        item->mDropY = y;
    }
    // The room manager has the current screen's x at 0x14 and its y at 0x18.
    random = *(u32*)(GetAreaManager() + 0x18);
    {
        u8* roomManager = GetAreaManager();
        item->mDropPlace = ((u32)item->mOwner << 24) | ((*(u32*)(roomManager + 0x14) & 0xff) << 16) | ((random & 0xff) << 8) | (item->mRoom & 0xff);
    }
    item->field_60 = -8.0f;
    item->field_64 = -8.0f;
    item->field_68 = 8.0f;
    item->field_6C = 8.0f;
    *(f32*)((char*)item + 0x80) = -6.0f;
    *(f32*)((char*)item + 0x84) = -6.0f;
    item->field_88 = 6.0f;
    item->field_8C = 6.0f;
    value = item->mOrigin;
    if (value == LSTI_DROPPED || value == LSTI_DROPPED_ALT || value == LSTI_POPPED_OUT) {
        Vec3f wallNormal;
        item->mState = LSTI_WAIT;
        if (item->mOrigin == LSTI_DROPPED_ALT) {
            item->mOrigin = LSTI_DROPPED;
        }
        // Byte 0x131df + room: the room is seen from the side.
        if (item->mOrigin == LSTI_POPPED_OUT) {
            temp = item->mRoom;
            if (*(u8*)((u32)GetAreaManager() + 0x131df + temp) != 0) {
                temp = RandomInt(2) + 1;
                JGeometry::TVec3<f32> velocity(0.0f, -(f32)temp, 0.0f);
                *(JGeometry::TVec3<f32>*)&item->mVel = velocity;
            } else {
                temp = RandomInt(3) + 1;
                JGeometry::TVec3<f32> velocity(0.0f, 0.0f, (f32)temp);
                *(JGeometry::TVec3<f32>*)&item->mVel = velocity;
            }
        } else {
            temp = item->mRoom;
            if (*(u8*)((u32)GetAreaManager() + 0x131df + temp) != 0) {
                temp = RandomInt(3) + 1;
                random = RandomInt(5) - 2;
                JGeometry::TVec3<f32> velocity(lbl_80540C6C * (f32)random, 0.0f, (f32)temp);
                *(JGeometry::TVec3<f32>*)&item->mVel = velocity;
            } else {
                temp = RandomInt(3) + 2;
                random = RandomInt(5) - 2;
                s32 randomX = RandomInt(5) - 2;
                JGeometry::TVec3<f32> velocity(lbl_80540C6C * (f32)randomX, lbl_80540C6C * (f32)random, (f32)temp);
                *(JGeometry::TVec3<f32>*)&item->mVel = velocity;
            }
        }
        // Started inside a wall: move away from it instead.
        if (Actor_ResolveTerrainCollision((char*)item, &wallNormal, 0)) {
            if (wallNormal.x != lbl_80540C40) {
                item->mVel.x = item->mVel.x * lbl_80540C64;
            }
            if (wallNormal.y != lbl_80540C40) {
                item->mVel.y = item->mVel.y * lbl_80540C64;
            }
        }
        if (item->mOrigin == LSTI_DROPPED) {
            Vec2f pos;
            screenY = *(u32*)(GetAreaManager() + 0x18);
            u8* roomManager = GetAreaManager();
            pos.x = item->mPos.x;
            pos.y = item->mPos.y;
            temp = ((u32)item->mOwner << 24) | ((*(u32*)(roomManager + 0x14) & 0xff) << 16) | ((screenY & 0xff) << 8) | (item->mRoom & 0xff);
            random = item->field_90;
            Vec2f dropPos = pos;
            fn_802D6F38(GetAreaManager(), (void*)random, &dropPos, temp, 1);
        }
        item->mBlinkTimer = LSTI_BLINK_FRAMES;
    } else {
        item->mState = LSTI_WAIT;
        item->mBlinkTimer = 0;
    }
    item->mAlpha = 0xff;
    item->mFadingOut = 1;
    item->mIgnoreWallTimer = 0;
    item->mLifetime = LSTI_LIFETIME;
    if (*(u8*)(gGameContext + 0x7f) == 0) {
        if (item->mOrigin == LSTI_DROPPED) {
            item->mLifetime = LSTI_LIFETIME;
        } else {
            item->mLifetime = LSTI_LONG_LIFETIME;
        }
    }
    // Seen from the side, height is part of y.
    screenY = item->mRoom;
    if (*(u8*)((u32)GetAreaManager() + 0x131df + screenY) == 1) {
        item->mPos.y = item->mPos.y - item->mPos.z;
        item->mPos.z = 0.0f;
        item->mVel.y = item->mVel.y - item->mVel.z;
        item->mVel.z = 0.0f;
    }
}

static void __sinit_tu_802BFB7C_cpp(void) {}

