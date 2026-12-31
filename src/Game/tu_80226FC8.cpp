#include "types.h"
#include "sdk/stl/float.h"
#include "JSystem/JGeometry/Box.h"
#define GAME_ACTOR_USE_SDK_VEC
#include "Game/Actor.h"
#include "Game/ItemBase.h"
#include "Game/RegionalOffsets.h"
static inline void projectGateBox(JGeometry::TBox2f* box, u8* actor) {
    JGeometry::TVec3f pos = *(JGeometry::TVec3f*)(actor + 0xc);
    *box = *(JGeometry::TBox2f*)(actor + 0x60);
    box->addPos(pos.x, pos.y);
    box->i.y -= pos.z;
    pos.z *= 0.5f;
    box->f.y -= pos.z;
}

static inline bool gateVelocitySame(u8* actor) {
    f32 eps = 32.0f * FLT_EPSILON;
    bool equal = false, xy = false, x = false;
    f32 dx = *(f32*)(actor+0x3c) - *(f32*)(actor+0x364);
    if (-eps <= dx && dx <= eps) x = true;
    if (x) {
        bool y = false;
        f32 dy = *(f32*)(actor+0x40) - *(f32*)(actor+0x368);
        if (-eps <= dy && dy <= eps) y = true;
        if (y) xy = true;
    }
    if (xy) {
        bool z = false;
        f32 dz = *(f32*)(actor+0x44) - *(f32*)(actor+0x36c);
        if (-eps <= dz && dz <= eps) z = true;
        if (z) equal = true;
    }
    return equal;
}
struct GateBox {
    GateBox() {}
    GateBox(f32 a, f32 b, f32 c, f32 d) { x0 = a; y0 = b; x1 = c; y1 = d; }
    f32 x0, y0, x1, y1;
    void translate(f32 x, f32 y) { x0 += x; y0 += y; x1 += x; y1 += y; }
    void expand(f32 v) { f32 a=x0-v, b=y0-v, c=x1+v, d=y1+v; x0=a; y0=b; x1=c; y1=d; }
};
static inline int gateRoom(const u32 param) { u32 n=(param>>24)&7; int r=n+7; if (!n) r=n; return r; }
static inline int gateDestRoom(const u32 param) { u32 n=(param>>24)&7; return !n ? (int)n : (int)(n+7); }
struct GateRoomFlags { u8 pad[0x131df]; u8 flags[1]; u8 flag(s32 room) { return flags[room]; } };

// Low 7 bits of a gate's spawn parameter.
enum { GATE_TYPE_MASK = 0x7f, GATE_TYPE_BURIED = 0x20 /* a hole hidden under sand until something opens it */ };

// The gate actor, which takes players and objects to another room.
struct GateActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 room;               // 0-7 on the TV, 8 and up on a GBA
    /* 0x008 */ u8 unk_0x008[0xc - 0x8];
    /* 0x00C */ JGeometry::TVec3f position;
    /* 0x018 */ u8 unk_0x018[0x90 - 0x18];
    /* 0x090 */ s32 spawnParam;         // & GATE_TYPE_MASK: type; bits 24-26: destination room
    /* 0x094 */ u8 unk_0x094[0x234 - 0x94];
    /* 0x234 */ u8 playerInside[4];
    /* 0x238 */ JGeometry::TVec3f destination;
    /* 0x244 */ u8 unk_0x244[0x255 - 0x244];
    /* 0x255 */ u8 opened;
    /* 0x256 */ u8 playerNear;
    /* 0x257 */ u8 unk_0x257[0x278 - 0x257];
    /* 0x278 */ s32 shakeFrame;         // of the sand; negative: frames left before it shakes again
    /* 0x27C */ void* carriedNuts[4];   // the palm nut each player carries
};


extern "C" void ReleaseEmitter(void* p);
extern "C" void __dt__5ActorFv(void* p, int how);
extern void operator delete(void* p);
extern void* lbl_804A6DC8[];
typedef struct FsaVec3 {
    f32 x;
    f32 y;
    f32 z;
} FsaVec3;
extern void* gGameContext;
extern void* gGraphicsMgr;
extern f32 sGateSandShakeOffsets[];
extern void* sGateSandResName[];
extern const f32 lbl_8053FF74;
extern const f32 lbl_8053FF84;
extern const f32 lbl_8053FF88;
extern void* lbl_8053AC98;
extern const f32 lbl_8053FF60;
extern const f32 lbl_8053FF64;
extern const f32 lbl_8053FF68;
extern const f32 lbl_8053FF6C;
extern const f32 lbl_8053FF70;
extern const f32 lbl_8053FF78;
extern const f32 lbl_8053FF94;
extern const f32 lbl_8053FF98;
extern const f32 lbl_8053FF9C;
extern const f32 lbl_8053FFA0;
extern const f32 lbl_8053FFA4;
extern const f32 lbl_8053FFA8;
extern const f32 lbl_8053FFAC;
extern const f32 lbl_8053FFB0;
extern const f32 lbl_8053FFB4;
extern const f32 lbl_8053FFB8;
extern const f32 lbl_8053FFBC;
extern const f32 lbl_8053FFC0;
extern const f32 lbl_8053FFC4;
extern "C" s32 Actor_CreateByID(void* mgr, u32 type, s32 room, void* pos, u32 param, s32 a, s32 b);
extern "C" u8 IsPlayerCarrying(s32 idx);
extern "C" u32 GetPlayerCarriedType(s32 idx);
extern "C" s32 GetPlayerCarriedHandle(s32 idx);
extern "C" char* ActorPool_GetByHandle(void* mgr, s32 id);
extern "C" void Map_SetTileAndSetFlagAtPosition(void* mgr, f32* pos, s32 idx, u32 room, s32 n);
static inline void gateEffect(const JGeometry::TVec3f& pos, s32 idx, u32 room) {
    Map_SetTileAndSetFlagAtPosition(lbl_8053AC98, (f32*)&pos, idx, room, 0xc);
}
extern "C" void* SpawnParticleEffect(u32 room, void* pos, f32 scale, s32 id, s32 a, s32 b, s32 c, s32 d, s32 e);
extern "C" s32 RandomInt(s32 arg);
extern "C" void SpriteMgr_DrawTileMap(void* obj, void* pos, void* res, void* rec);
extern "C" void* GetAreaManager(void);
extern "C" void* GetActorPool(void);
#pragma opt_common_subs off
// Tracks the 'YASI' (palm nut) actor a player carries; once it is thrown, falling low enough and
// landing within 20 units of the gate (x and y), it is consumed with sparkles at the four corners and the gate opens.
extern "C" void Gate_CheckThrownPalmNut(void* this_, s32 playerIndex) {
    u8* gate = (u8*)this_;
    if (*(gate + 0x255) != 1) {
        u8* slot = gate + playerIndex * 4;
        void* nut = *(void**)(slot + 0x27c);
        if (nut == 0) {
            if (IsPlayerCarrying(playerIndex) && GetPlayerCarriedType(playerIndex) == 'YASI') {
                s32 handle = GetPlayerCarriedHandle(playerIndex);
                void* pool = GetActorPool();
                *(void**)(slot + 0x27c) = ActorPool_GetByHandle(pool, handle);
            }
        } else if (*((u8*)nut + 0x11c) == 0) {
            *(void**)(slot + 0x27c) = 0;
        } else {
            JGeometry::TVec3f* nutVel = (JGeometry::TVec3f*)((u8*)nut + 0x3c);
            JGeometry::TVec3f* nutPos = (JGeometry::TVec3f*)((u8*)nut + 0xc);

            
            if (!(nutVel->squared() <= lbl_8053FF60 * FLT_EPSILON) && *(volatile f32*)((u8*)nut + 0x14) < lbl_8053FF64) {
                JGeometry::TVec3f offset;
                offset = *nutPos - *(JGeometry::TVec3f*)(gate + 0xc);
                bool inside = false;
                if (offset.x >= lbl_8053FF68 && offset.y >= lbl_8053FF68 && offset.x < lbl_8053FF6C && offset.y < lbl_8053FF6C) {
                    inside = 1;
                }
                if (inside) {
                    void* consumed = *(void**)(slot + 0x27c);
                    ((Actor*)consumed)->v16();
                    *(void**)(slot + 0x27c) = 0;
                    gateEffect(JGeometry::TVec3f(*(f32*)(gate + 0xc) - lbl_8053FF70, *(f32*)(gate + 0x10) - lbl_8053FF70, lbl_8053FF74), playerIndex, *(u32*)(gate + 4));
                    gateEffect(JGeometry::TVec3f(lbl_8053FF70 + *(f32*)(gate + 0xc), *(f32*)(gate + 0x10) - lbl_8053FF70, lbl_8053FF74), playerIndex, *(u32*)(gate + 4));
                    gateEffect(JGeometry::TVec3f(*(f32*)(gate + 0xc) - lbl_8053FF70, lbl_8053FF70 + *(f32*)(gate + 0x10), lbl_8053FF74), playerIndex, *(u32*)(gate + 4));
                    gateEffect(JGeometry::TVec3f(lbl_8053FF70 + *(f32*)(gate + 0xc), lbl_8053FF70 + *(f32*)(gate + 0x10), lbl_8053FF74), playerIndex, *(u32*)(gate + 4));
                    if (*(gate + 0x255) == 0) {
                        SpawnParticleEffect(*(u32*)(gate + 4), gate + 0xc, lbl_8053FF78, 0x3e3, 0, -2, 0, 0, 1);
                        *(gate + 0x255) = 1;
                    }
                }
            }
        }
    }
}
#pragma opt_common_subs reset
// Finds the first active actor in the gate's room whose type is in `types` ('NULL'-terminated), other than
// `excludeHandle`, whose hit box (shifted up by its height z) overlaps the gate's, and whose height is
// within `maxHeightDiff` of the gate's (unless the room's flag at area manager +0x131DF is set).
// Returns that actor's handle, or -1.
extern "C" s32 Gate_FindOverlappingActor(void* gate, f32 maxHeightDiff, const u32* types, s32 excludeHandle) {
    u8 roomFlag;
    s32 actorCount;
    s32 slotOffset;
    s32 foundHandle;
    s32 i;
    s32 room = *(s32*)((u8*)gate + 4);
    foundHandle = -1;
    roomFlag = ((GateRoomFlags*)GetAreaManager())->flag(room);
    actorCount = *(s32*)((u8*)GetActorPool() + 0x1008);
    for (i = 0, slotOffset = 0; i < actorCount; slotOffset += 4, i++) {
        u8* actor = *(u8**)((u8*)GetActorPool() + slotOffset + 8);
        if (actor == 0 || actor[0x11c] == 0 || *(s32*)(actor + 4) != *(s32*)((u8*)gate + 4) || excludeHandle == *(s32*)(actor + 0x198)) continue;
        if (roomFlag == 0 && __fabs(*(f32*)((u8*)gate + 0x14) - *(f32*)(actor + 0x14)) > maxHeightDiff) continue;
        for (const u32* type = types; *type != 'NULL'; type++) {
            if (*type == *(u32*)(actor + 0x1a0)) {
                JGeometry::TBox2f gateBox;
                JGeometry::TVec3f gatePos;
                JGeometry::TVec3f actorPos;
                JGeometry::TBox2f actorBox;
                gatePos = *(JGeometry::TVec3f*)((u8*)gate + 0xc);
                gateBox = *(JGeometry::TBox2f*)((u8*)gate + 0x60);
                gateBox.i.x += gatePos.x;
                gateBox.i.y += gatePos.y;
                gateBox.f.x += gatePos.x;
                gateBox.f.y += gatePos.y;
                gateBox.i.y -= gatePos.z;
                gatePos.z *= 0.5f;
                gateBox.f.y -= gatePos.z;
                actorPos = *(JGeometry::TVec3f*)(actor + 0xc);
                actorBox = *(JGeometry::TBox2f*)(actor + 0x60);
                actorBox.i.x += actorPos.x;
                actorBox.i.y += actorPos.y;
                actorBox.f.x += actorPos.x;
                actorBox.f.y += actorPos.y;
                actorBox.i.y -= actorPos.z;
                actorPos.z *= 0.5f;
                actorBox.f.y -= actorPos.z;
                JGeometry::TBox2f overlap(gateBox);
                if (overlap.intersect(actorBox)) {
                    foundHandle = *(s32*)(actor + 0x198);
                    break;
                }
            }
        }
        if (foundHandle >= 0) break;
    }
    return foundHandle;
}
#pragma opt_propagation reset
extern "C" u8 Player_CheckAreaByIndex(s32, f32*, u32, s32, f32);
extern "C" u8 fn_8022C8EC(s32);
extern "C" s32 GetPlayerRoom(s32);
extern "C" s32 fn_802373EC(s32);
extern "C" s32 fn_8023725C(s32);
extern "C" u8 Player_IsInState39ByIndex(s32);
extern "C" u8 fn_802317F0(s32,s32,void*,void*,u32);
extern "C" u8 IsPlayerLinked(s32);
extern "C" s32 GetPlayerFormation(s32);
extern "C" s32 GetPlayerLinkTargetIndex(s32);
static inline u8 gateTransition(s32 idx, u32 param, void* from, void* to) {
    s32 kind = param & 0x7f;
    s32 room = (param >> 24) & 7;
    s32 target = room + 7;
    return fn_802317F0(idx, room == 0 ? room : target, from, to, kind);
}
// For each player standing in the gate's trigger box, fires the gate transition once (with sparkle
// effects at the four corners); a player must step clear of the slightly enlarged box to re-arm it.
extern "C" void fn_80227530(u8* gate, GateBox triggerBox) {
    s32 playerIndex;
    for (playerIndex = 0; playerIndex < 4; playerIndex++) {
        Gate_CheckThrownPalmNut(gate, playerIndex);
        triggerBox = *(GateBox*)(gate + 0x60);
        triggerBox.translate(*(f32*)(gate + 0xc), *(f32*)(gate + 0x10));
        if (*((u8*)gGameContext + 0x7e) && !fn_8022C8EC(playerIndex)) {
            s32 targetRoom = gateRoom(*(u32*)(gate + 0x90));
            s32 playerRoom = GetPlayerRoom(playerIndex);
            if (playerRoom != targetRoom) continue;
        }
        if (Player_CheckAreaByIndex(playerIndex, (f32*)&triggerBox, *(u32*)(gate + 4), 0, 8.0f)) {
            if (gate[playerIndex + 0x234] == 1) continue;
            gate[playerIndex + 0x234] = 1;
            if (fn_802373EC(playerIndex) == 1 && fn_8023725C(playerIndex) >= 2 && Player_IsInState39ByIndex(playerIndex)) continue;
            if (IsPlayerLinked(playerIndex) && GetPlayerFormation(playerIndex) != 4) {
                s32 linkedPlayer = GetPlayerLinkTargetIndex(playerIndex);
                if (fn_802373EC(linkedPlayer) == 1 && fn_8023725C(linkedPlayer) >= 2 && Player_IsInState39ByIndex(linkedPlayer)) continue;
            }
            if (gateTransition(playerIndex, *(u32*)(gate + 0x90), gate + 0xc, gate + 0x238) && gate[0x254] == 1) {
                gateEffect(JGeometry::TVec3f(*(f32*)(gate + 0xc) - 8.0f, *(f32*)(gate + 0x10) - 8.0f, lbl_8053FF74), playerIndex, *(u32*)(gate + 4));
                gateEffect(JGeometry::TVec3f(8.0f + *(f32*)(gate + 0xc), *(f32*)(gate + 0x10) - 8.0f, lbl_8053FF74), playerIndex, *(u32*)(gate + 4));
                gateEffect(JGeometry::TVec3f(*(f32*)(gate + 0xc) - 8.0f, 8.0f + *(f32*)(gate + 0x10), lbl_8053FF74), playerIndex, *(u32*)(gate + 4));
                gateEffect(JGeometry::TVec3f(8.0f + *(f32*)(gate + 0xc), 8.0f + *(f32*)(gate + 0x10), lbl_8053FF74), playerIndex, *(u32*)(gate + 4));
                if (gate[0x255] == 0) {
                    SpawnParticleEffect(*(u32*)(gate + 4), gate + 0xc, lbl_8053FF78, 0x3e3, 0, -2, 0, 0, 1);
                    gate[0x255] = 1;
                }
            }
        } else {
            triggerBox.x0 -= 1.0f;
            triggerBox.y0 -= 1.0f;
            triggerBox.x1 += 1.0f;
            triggerBox.y1 += 1.0f;
            if (!Player_CheckAreaByIndex(playerIndex, (f32*)&triggerBox, *(u32*)(gate + 4), 0, 0.0f)) gate[playerIndex + 0x234] = 0;
        }
    }
}
#pragma opt_propagation reset
extern "C" u8 fn_8022D75C(s32);
extern "C" u8 Players_GetResolvedField_0xce8(s32);
extern "C" u8 IsPlayerLinked(s32);
extern "C" u8 Player_CheckAreaByIndex(s32, f32*, u32, s32, f32);
extern "C" void fn_802381B8(s32);
extern "C" u8 fn_80234E30(s32);
extern "C" u8 fn_8022C8EC(s32);
extern "C" s32 GetPlayerRoom(s32);
extern "C" u32 fn_8022C5EC(s32,s32);
extern "C" u32 fn_8022C46C(s32,s32);
extern "C" u8 fn_8022DBA0(s32);
extern "C" u8 fn_8022F478(s32);
extern "C" s32 fn_802373EC(s32);
extern "C" s32 fn_8023725C(s32);
extern "C" u8 Player_IsInState39ByIndex(s32);
extern "C" u8 fn_802317F0(s32,s32,void*,void*,u32);
extern "C" s32 GetPlayerFormation(s32);
extern "C" s32 GetPlayerPosition(s32);
extern "C" s32 GetPlayerLinkTargetIndex(s32);
extern "C" u8 fn_8022BC38(s32,s32,s32);
extern "C" void fn_802348C4(s32,s32,s32);
// Checks each player's overlap and eligibility before triggering a gate transition.
extern "C" void fn_802278A8(u8* gate, GateBox triggerBox) {
    for (s32 playerIndex = 0; playerIndex < 4; playerIndex++) {
        triggerBox = *(GateBox*)(gate + 0x60);
        triggerBox.translate(*(f32*)(gate + 0xc), *(f32*)(gate + 0x10));
        if (!fn_8022D75C(playerIndex) && Players_GetResolvedField_0xce8(playerIndex)) {
            gate[playerIndex + 0x234] = 1;
            continue;
        }
        if ((*(s32*)(gate + 0x90) & 0x7f) == 0x10) return;
        if (IsPlayerLinked(playerIndex)) {
            s32 gateType = *(s32*)(gate + 0x90) & 0x7f;
            if ((gateType == 0 || (u32)(gateType - 1) <= 2 || gateType == 0x17 || gateType == 0x18) &&
                Player_CheckAreaByIndex(playerIndex, (f32*)&triggerBox, *(u32*)(gate + 4), 0, 8.0f)) {
                fn_802381B8(playerIndex);
            }
        }
        if ((*(s32*)(gate + 0x90) & 0x7f) == 0x13 && !fn_80234E30(playerIndex)) continue;
        if (*((u8*)gGameContext + 0x7e) && !fn_8022C8EC(playerIndex)) {
            s32 targetRoom = gateRoom(*(u32*)(gate + 0x90));
            s32 playerRoom = GetPlayerRoom(playerIndex);
            if (playerRoom != targetRoom) continue;
        }
        if (Player_CheckAreaByIndex(playerIndex, (f32*)&triggerBox, *(u32*)(gate + 4), 0, 8.0f)) {
            s32 mapRoom;
            if (((*(s32*)(gate + 0x90) & 0x7f) == 0x15 || (*(s32*)(gate + 0x90) & 0x7f) == 0x23) &&
                (mapRoom = *(s32*)(gate + 4), ((GateRoomFlags*)GetAreaManager())->flag(mapRoom))) {
                if (!fn_8022C5EC(playerIndex, 8) && !fn_8022C5EC(playerIndex, 4) && !fn_8022C46C(playerIndex, 8) && !fn_8022C46C(playerIndex, 4)) continue;
                if (fn_8022DBA0(playerIndex)) continue;
            } else {
                if (gate[playerIndex + 0x234] == 1) continue;
                if (fn_8022D75C(playerIndex)) {
                    gate[playerIndex + 0x234] = 1;
                    continue;
                }
            }
            if (fn_8022F478(playerIndex) && (*(s32*)(gate + 0x90) & 0x7f) != 4) continue;
            if (((*(s32*)(gate + 0x90) & 0x7f) == 4 || (*(s32*)(gate + 0x90) & 0x7f) == 0x20 || (*(s32*)(gate + 0x90) & 0x7f) == 0x24) &&
                fn_802373EC(playerIndex) == 1 && fn_8023725C(playerIndex) >= 2 && Player_IsInState39ByIndex(playerIndex)) continue;
            if (gateTransition(playerIndex, *(u32*)(gate + 0x90), gate + 0xc, gate + 0x238) &&
                (*(s32*)(gate + 0x90) & 0x7f) == 4 && IsPlayerLinked(playerIndex)) {
                s32 linkedRoom = GetPlayerRoom(playerIndex);
                if (((GateRoomFlags*)GetAreaManager())->flag(linkedRoom) || GetPlayerFormation(playerIndex) == 4 || GetPlayerFormation(playerIndex) == 5) continue;
                if (fn_8022BC38(GetPlayerLinkTargetIndex(playerIndex), GetPlayerRoom(playerIndex), GetPlayerPosition(playerIndex))) {
                    fn_802381B8(GetPlayerLinkTargetIndex(playerIndex));
                    fn_802348C4(GetPlayerLinkTargetIndex(playerIndex), GetPlayerRoom(playerIndex), GetPlayerPosition(playerIndex));
                }
            }
        } else {
            triggerBox.x0 -= 1.0f;
            triggerBox.y0 -= 1.0f;
            triggerBox.x1 += 1.0f;
            triggerBox.y1 += 1.0f;
            if (!Player_CheckAreaByIndex(playerIndex, (f32*)&triggerBox, *(u32*)(gate + 4), 0, 0.0f)) gate[playerIndex + 0x234] = 0;
        }
    }
}
#pragma opt_propagation reset
// Draws the sand over a buried gate that hasn't been opened yet, on the TV only. While a player is near, the
// sand shakes sideways for 24 frames, then rests for 96 to 105. Other gates draw nothing.
extern "C" void Gate_DrawSandCover(void* this_) {
    struct ResMgr {
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void* getRes(u32 type, const void* name);
    };
    GateActor* gate = (GateActor*)this_;
    if ((gate->spawnParam & GATE_TYPE_MASK) == GATE_TYPE_BURIED && gate->opened == 0) {
        DrawRec draw;
        JGeometry::TVec3f savedPos(gate->position);
        gate->position += JGeometry::TVec3f(-16.0f, -16.0f, 0.0f);
        if (gate->playerNear == 1 && gate->shakeFrame >= 0) {
            gate->position.x += sGateSandShakeOffsets[gate->shakeFrame];
            gate->shakeFrame += 1;
            if (gate->shakeFrame >= 0x18) {
                gate->shakeFrame = RandomInt(10) - 0x69;
            }
        }
        draw.b24 = 1;
        draw.mSubLayer = -2;
        ((u8*)&draw.w10)[3] = 0xa0; // alpha
        draw.b2c = 0;
        if (gate->room < 8) {
            SpriteMgr_DrawTileMap(((void**)gGraphicsMgr)[8], &gate->position, (*(ResMgr**)((u8*)gGameContext + GAME_UI_ARCHIVE))->getRes('SMP ', sGateSandResName), &draw);
        }
        gate->position = savedPos;
    } else {
        // No effect: moves the gate and puts it back.
        gate->position.y += lbl_8053FF88;
        gate->position.y -= lbl_8053FF88;
    }
}

extern "C" f32 Player_GetStickYByIndex(s32);
extern const f32 lbl_8053FF80,lbl_8053FF8C,lbl_8053FF90;
#pragma pool_data on
const u32 lbl_8046ABE8[] = {
    'ARRW','FIRE','HBMB','BOME','STON','GRAS','TUBO','YASI','HNRY','ESRY','PCDM','SWBM','SBAL','NULL'
};
const u32 gateCarryTypes[] = { 'HNRY','ESRY','NULL' };
const u32 gateHeavyTypes[] = { 'HBMB','BOME','STON','GRAS','TUBO','YASI','RUPY','HNRY','ESRY','SBAL','NULL' };
extern "C" u8 PlayerMgr_HasAnyStatusFlagSet(s32);
extern "C" void* fn_8023A478(s32);
extern "C" u16 Map_GetTerrainAtPosition(void*,u32);
extern "C" u16 getMapTileId(void*,s32);
extern "C" void* fn_801902C0();
extern "C" s32 fn_801F26CC(void*,const u32*);
extern "C" void fn_801F349C(void*,s32,void*);
static inline GateBox makeGateBox(f32 x0, f32 y0, f32 x1, f32 y1) {
    GateBox b;
    b.x0 = x0; b.y0 = y0; b.x1 = x1; b.y1 = y1;
    return b;
}
extern "C" void fn_80227F50(u8* p) {
    s32 i;
    u8* cursor=p;
    JGeometry::TVec3f delta;
    JGeometry::TVec3f dest;
    GateBox boxA;
    GateBox boxB;
    JGeometry::TVec3f push0,push1,push2,push3;
    JGeometry::TVec3f nearPos;
    JGeometry::TVec3f e3,e2,e1,e0;
    JGeometry::TVec3f attackPos;
    GateBox playerBox;
    JGeometry::TVec2f xy;
    for(i=0;i<4;i++) {
        *(f32*)(cursor+0x258)=Player_GetStickYByIndex(i);
        *(f32*)(cursor+0x268)=*(f32*)(cursor+0x258);
        cursor+=4;
    }
    p[0x256]=0;
    for(i=0;i<4;i++) {
        nearPos=*(JGeometry::TVec3f*)GetPlayerPosition(i);
        if(__fabsf((*(f32*)(p+0xc))-nearPos.x)<lbl_8053FF60 && __fabsf((*(f32*)(p+0x10))-nearPos.y)<lbl_8053FF60) {
            p[0x256]=1; break;
        }
    }
    if(p[0x256]==1) {
        if((*(s32*)(p+0x278))<0) {
            if((*(s32*)(p+0x278))==-1) (*(s32*)(p+0x278))=0;
            else (*(s32*)(p+0x278))++;
        }
    } else (*(s32*)(p+0x278))=-1;
    if(((*(s32*)(p+0x90))&0x7f)==0x20) {
        for(i=0;i<4;i++) {
            if(fn_802373EC(i)==1 && PlayerMgr_HasAnyStatusFlagSet(i)) {
                attackPos=*(JGeometry::TVec3f*)fn_8023A478(i);
                if(__fabsf((*(f32*)(p+0xc))-attackPos.x)<64.0f && __fabsf((*(f32*)(p+0x10))-attackPos.y)<64.0f) {
                    { u32 room=(*(u32*)(p+0x4)); e0.set((*(f32*)(p+0xc))-8.0f,(*(f32*)(p+0x10))-8.0f,0.0f); gateEffect(e0,i,room); }
{ u32 room=(*(u32*)(p+0x4)); e1.set(8.0f+(*(f32*)(p+0xc)),(*(f32*)(p+0x10))-8.0f,0.0f); gateEffect(e1,i,room); }
{ u32 room=(*(u32*)(p+0x4)); e2.set((*(f32*)(p+0xc))-8.0f,8.0f+(*(f32*)(p+0x10)),0.0f); gateEffect(e2,i,room); }
{ u32 room=(*(u32*)(p+0x4)); e3.set(8.0f+(*(f32*)(p+0xc)),8.0f+(*(f32*)(p+0x10)),0.0f); gateEffect(e3,i,room); }
                    if(p[0x255]==0) {
                        SpawnParticleEffect((*(u32*)(p+0x4)),p+0xc,lbl_8053FF78,0x3e3,0,-2,0,0,1);
                        p[0x255]=1;
                    }
                    break;
                }
            }
        }
    }
    if((*(u32*)(p+0x90))>>27) { if(!(u8)((Actor*)p)->v11()) return; }
    f32 x0=(*(f32*)(p+0x60)), y0=(*(f32*)(p+0x64)), x1=(*(f32*)(p+0x68)), y1=(*(f32*)(p+0x6c));
    xy.set((*(f32*)(p+0xc)),(*(f32*)(p+0x10)));
    u16 tile=Map_GetTerrainAtPosition(&xy,(*(u32*)(p+0x4)));
    if(tile==1 || tile==0x21) return;
    if(p[0x255]==1) {
        u8* mgr=(u8*)fn_801902C0();
        if(*(s32*)(mgr+0x79c)<16) {
            u8* slot=mgr+0x61c+*(s32*)(mgr+0x79c)*24;
            *(f32*)(slot)=(*(f32*)(p+0xc)); *(f32*)(slot+4)=(*(f32*)(p+0x10)); *(f32*)(slot+8)=(*(f32*)(p+0x14));
            mgr[*(s32*)(mgr+0x79c)*24+0x628]=1;
            (*(s32*)(mgr+0x79c))++;
        }
    }
    x0+=xy.x; y0+=xy.y; x1+=xy.x; y1+=xy.y;
    if(((*(s32*)(p+0x90))&0x7f)==0x20) {
        boxA.x0=x0; boxA.y0=y0; boxA.x1=x1; boxA.y1=y1; ((void(*)(u8*,GateBox*))fn_80227530)(p,&boxA);
    } else if(((*(s32*)(p+0x90))&0x7f)==0x24) {
        for(s32 j=0;j<4;j++) {
            if(*((u8*)gGameContext+0x7e) && !fn_8022C8EC(j)) {
                if(GetPlayerRoom(j)!=gateRoom((*(u32*)(p+0x90)))) continue;
            }
            playerBox.x0=x0; playerBox.y0=y0; playerBox.x1=x1; playerBox.y1=y1;
            if(((f32*)GetPlayerPosition(j))[1]>(*(f32*)(p+0x10))) {
                f32 dy=((f32*)GetPlayerPosition(j))[1]-(*(f32*)(p+0x10));
                playerBox.translate(0.0f,dy);
            }
            if(Player_CheckAreaByIndex(j,(f32*)&playerBox,(*(u32*)(p+0x4)),0,8.0f))
                {
                    u32 param=(*(u32*)(p+0x90));
                    u32 kind=param&0x7f;
                    fn_802317F0(j,gateDestRoom(param),p+0xc,p+0x238,kind);
                }
        }
    } else {
        boxB.x0=x0; boxB.y0=y0; boxB.x1=x1; boxB.y1=y1; ((void(*)(u8*,GateBox*))fn_802278A8)(p,&boxB);
    }
    s32 t=(u16)getMapTileId(p+0x238,gateDestRoom(*(u32*)(p+0x90)));
    if(t==0x19c || t==0x19d) return;
    s32 id;
    s32 kind=(*(u32*)(p+0x90))&0x7f;
    if(kind==4 || kind==0x20 || kind==0x24) id=fn_801F26CC(p,gateHeavyTypes);
    else if(kind==6 || kind==11 || kind==20) id=fn_801F26CC(p,gateCarryTypes);
    else id=Gate_FindOverlappingActor(p,lbl_8053FF60,lbl_8046ABE8,-1);
    if(id<0) return;
    u8* actor=(u8*)ActorPool_GetByHandle(GetActorPool(),id);
    if(!actor) return;
    kind=(*(u32*)(p+0x90))&0x7f;
    if(((kind==0 || kind==3 || kind==0x15 || kind==0x23) && (*(f32*)(actor+0x40))>=0.0f) ||
       ((kind==1 || kind==2) && (*(f32*)(actor+0x40))<=0.0f) ||
       (kind==0x17 && (*(f32*)(actor+0x3c))<=0.0f) ||
       (kind==0x18 && (*(f32*)(actor+0x3c))>=0.0f)) return;

    if((*(u32*)(actor+0x1a0))==0x424f4d45) {
        GetPlayerRoom((*(u32*)(actor+0x90))&15);
        u8 same;
        if((*(s32*)(actor+0x230))==1 || gateVelocitySame(actor)) same=1; else same=0;
        if(same==1) return;
        kind=(*(u32*)(p+0x90))&0x7f;
        if(kind==4 || kind==0x20 || kind==0x24) {
            if((*(s32*)(actor+0x230))==1 || gateVelocitySame(actor)) same=1; else same=0;
            if(!same) return;
        }
    }
    if((*(u32*)(actor+0x1a0))==0x48424d42 || (*(u32*)(actor+0x1a0))==0x53544f4e || (*(u32*)(actor+0x1a0))==0x47524153 ||
       (*(u32*)(actor+0x1a0))==0x5455424f || (*(u32*)(actor+0x1a0))==0x59415349) {
        if(((JGeometry::TVec3f*)(actor+0x3c))->length()<=lbl_8053FF78) return;
        kind=(*(u32*)(p+0x90))&0x7f;
        if(kind==4 || (u32)(kind-7)<=2 || kind==0x12 || kind==0x20 || kind==0x24)
            if((*(f32*)(actor+0x14))>lbl_8053FF64) return;
    }
    if((*(u32*)(actor+0x1a0))==0x484e5259 || (*(u32*)(actor+0x1a0))==0x424f4d45 || (*(u32*)(actor+0x1a0))==0x5043444d ||
       (*(u32*)(actor+0x1a0))==0x5357424d || ((*(u32*)(actor+0x1a0))==0x46495245 && (((*(u32*)(actor+0x90))>>6)&7)!=1)) {
        kind=(*(u32*)(p+0x90))&0x7f;
        if((kind==4 || kind==0x20 || kind==0x24) && (*(f32*)(actor+0x14))>0.0f) return;
        delta=*(JGeometry::TVec3f*)(actor+0xc);
        dest=*(JGeometry::TVec3f*)(p+0x238);
        delta.x-=(*(f32*)(p+0xc)); delta.y-=(*(f32*)(p+0x10));
        dest.add(delta);
        fn_801F349C(actor,gateDestRoom((*(u32*)(p+0x90))),&dest);
    } else {
        if((*(u32*)(actor+0x1a0))==0x45535259) {
            kind=(*(u32*)(p+0x90))&0x7f;
            if(kind==0 || kind==3 || kind==0x15 || kind==0x23) {
                push0.set(0.0f,lbl_8053FF8C,0.0f);
                *(JGeometry::TVec3f*)(actor+0x3c)=push0;
            } else if(kind==1 || kind==2) {
                push1.set(0.0f,lbl_8053FF90,0.0f);
                *(JGeometry::TVec3f*)(actor+0x3c)=push1;
            } else if(kind==0x17) {
                push2.set(lbl_8053FF90,0.0f,0.0f);
                *(JGeometry::TVec3f*)(actor+0x3c)=push2;
            } else if(kind==0x18) {
                push3.set(lbl_8053FF8C,0.0f,0.0f);
                *(JGeometry::TVec3f*)(actor+0x3c)=push3;
            }
        }
        if((*(u32*)(actor+0x1a0))==0x46495245 && (((*(u32*)(actor+0x90))>>6)&3)==1) return;
        if(actor[0xc4]==0) fn_801F349C(actor,gateDestRoom((*(u32*)(p+0x90))),p+0x238);
    }
}
extern "C" void* fn_80228AEC(void* this_, s16 freeFlag) {
    if (this_) {
        *(void**)this_ = lbl_804A6DC8;
        ReleaseEmitter(*(void**)((u8*)this_ + 0x24c));
        ReleaseEmitter(*(void**)((u8*)this_ + 0x250));
        __dt__5ActorFv(this_, 0);
        s32 f = freeFlag;
        if (f > 0) {
            operator delete(this_);
        }
    }
    return this_;
}

extern "C" s32 Actor_CreateByID(void* mgr, u32 type, s32 room, void* pos, u32 param, s32 a, s32 b);
extern const f32 lbl_8053FF94;
extern const f32 lbl_8053FF98;
extern const f32 lbl_8053FF9C;
extern const f32 lbl_8053FFA0;
extern const f32 lbl_8053FFA4;
extern const f32 lbl_8053FFA8;
extern const f32 lbl_8053FFAC;
extern const f32 lbl_8053FFB0;
extern const f32 lbl_8053FFB4;
extern const f32 lbl_8053FFB8;
extern "C" void fn_80228B60(void* this_) {
    u8* p = (u8*)this_;
    p[0x256] = 0;
    *(s32*)(p + 0x278) = 0;
    p[0x255] = 0;
    *(s32*)(p + 0x27c) = 0;
    *(s32*)(p + 0x280) = 0;
    *(s32*)(p + 0x284) = 0;
    *(s32*)(p + 0x288) = 0;
    if ((*(s32*)(p + 0x90) & 0x7f) == 0x20) {
        p[0x254] = 1;
    } else {
        p[0x254] = 0;
    }

    s32 dstRoom = gateRoom(*(s32*)(p + 0x90));
    u8* m1 = (u8*)GetAreaManager();
    f32* dstOff = (f32*)(dstRoom < 8 ? m1 + 0xcc : m1 + 0xdc);
    f32 dstX = dstOff[0];
    f32 dstY = dstOff[1];

    s32 srcRoom = *(s32*)(p + 4);
    u8* m2 = (u8*)GetAreaManager();
    f32* srcOff = (f32*)(srcRoom < 8 ? m2 + 0xcc : m2 + 0xdc);
    f32 srcX = srcOff[0];
    f32 srcY = srcOff[1];

    u32 param = *(u32*)(p + 0x90);
    s32 kind = (s32)(param & 0x7f);
    if ((kind == 6 || kind == 4 || kind == 0x20 || kind == 0x24) &&
        (((param >> 16) & 0x3f) * 8) == 0 && (((param >> 8) & 0x3f) * 8) == 0) {
        *(f32*)(p + 0x238) = dstX + (*(f32*)(p + 0xc) - srcX);
        *(f32*)(p + 0x23c) = dstY + (*(f32*)(p + 0x10) - srcY);
        *(f32*)(p + 0x240) = lbl_8053FF74;
    } else {
        f32 ox = (f32)(((param >> 16) & 0x3f) * 8);
        f32 oy = (f32)(((param >> 8) & 0x3f) * 8);
        *(f32*)(p + 0x238) = ox + dstX;
        *(f32*)(p + 0x23c) = oy + dstY;
        *(f32*)(p + 0x240) = lbl_8053FF74;
    }

    s32 room = *(s32*)(p + 4);
    s32 r = (room >= 8) ? room - 7 : 0;
    s32 prm = *(s32*)(p + 0x90);
    s32 tp = prm & 0x7f;
    s32 w;
    if (tp == 0x19) {
        s32 tx = (s32)(*(f32*)(p + 0xc) - srcX) / 8;
        s32 ty = (s32)(*(f32*)(p + 0x10) - srcY) / 8;
        w = ((r & 7) << 24) | (prm & ~0x07ffffff) | ((tx & 0xff) << 16) | ((ty & 0xff) << 8) | (((prm >> 7) & 1) << 7) | 1;
        s32 rm = gateRoom(prm);
        Actor_CreateByID(GetActorPool(), 0x57415250, rm, p + 0x238, w, -1, -1);
        *(s32*)(p + 0x90) &= ~0xff;
    } else if (tp == 0x1a) {
        s32 tx = (s32)(*(f32*)(p + 0xc) - srcX) / 8;
        s32 ty = (s32)(*(f32*)(p + 0x10) - srcY) / 8;
        w = ((r & 7) << 24) | (prm & ~0x07ffffff) | ((tx & 0xff) << 16) | ((ty & 0xff) << 8) | (((prm >> 7) & 1) << 7) | 3;
        s32 rm = gateRoom(prm);
        Actor_CreateByID(GetActorPool(), 0x57415250, rm, p + 0x238, w, -1, -1);
        *(s32*)(p + 0x90) = (*(s32*)(p + 0x90) & ~0xff) | 2;
    } else if (tp == 0x1b) {
        s32 tx = (s32)(*(f32*)(p + 0xc) - srcX) / 8;
        s32 ty = (s32)(*(f32*)(p + 0x10) - srcY) / 8;
        w = ((r & 7) << 24) | (prm & ~0x07ffffff) | ((tx & 0xff) << 16) | ((ty & 0xff) << 8) | (((prm >> 7) & 1) << 7) | 0x18;
        s32 rm = gateRoom(prm);
        Actor_CreateByID(GetActorPool(), 0x57415250, rm, p + 0x238, w, -1, -1);
        *(s32*)(p + 0x90) = (*(s32*)(p + 0x90) & ~0xff) | 0x17;
    } else if (tp == 0x1c) {
        s32 tx = (s32)(*(f32*)(p + 0xc) - srcX) / 8;
        s32 ty = (s32)(*(f32*)(p + 0x10) - srcY) / 8;
        w = ((r & 7) << 24) | (prm & ~0x07ffffff) | ((tx & 0xff) << 16) | ((ty & 0xff) << 8) | (((prm >> 7) & 1) << 7) | 0x17;
        s32 rm = gateRoom(prm);
        Actor_CreateByID(GetActorPool(), 0x57415250, rm, p + 0x238, w, -1, -1);
        *(s32*)(p + 0x90) = (*(s32*)(p + 0x90) & ~0xff) | 0x18;
    }

    if (((*(u32*)(p + 0x90) >> 7) & 1) == 0 && (*(s32*)(p + 0x90) & 0x7f) != 0x20) {
        *(f32*)(p + 0x238) += lbl_8053FF70;
        *(f32*)(p + 0x23c) += lbl_8053FF70;
    }

    if (((*(u32*)(p + 0x90) >> 7) & 1) == 0 &&
        (*(s32*)(p + 0x90) & 0x7f) != 0xb &&
        (*(s32*)(p + 0x90) & 0x7f) != 0x1e &&
        (*(s32*)(p + 0x90) & 0x7f) != 0x1f &&
        (*(s32*)(p + 0x90) & 0x7f) != 0x20) {
        *(f32*)(p + 0xc) += (f32)(s32)(lbl_8053FF70 - (f32)(((s32)*(f32*)(p + 0xc)) % 8));
        *(f32*)(p + 0x10) += (f32)(s32)(lbl_8053FF70 - (f32)(((s32)*(f32*)(p + 0x10)) % 8));
    }

    s32 t2 = *(s32*)(p + 0x90) & 0x7f;
    if (t2 == 6) {
        *(f32*)(p + 0x60) = lbl_8053FF94;
        *(f32*)(p + 0x64) = lbl_8053FF94;
        *(f32*)(p + 0x68) = lbl_8053FF98;
        *(f32*)(p + 0x6c) = lbl_8053FF98;
    } else if (t2 == 0xb) {
        *(f32*)(p + 0x60) = lbl_8053FF9C;
        *(f32*)(p + 0x64) = lbl_8053FF9C;
        *(f32*)(p + 0x68) = lbl_8053FF70;
        *(f32*)(p + 0x6c) = lbl_8053FF70;
    } else if (t2 == 0x20) {
        *(f32*)(p + 0x60) = lbl_8053FFA0;
        *(f32*)(p + 0x64) = lbl_8053FFA0;
        *(f32*)(p + 0x68) = lbl_8053FFA4;
        *(f32*)(p + 0x6c) = lbl_8053FFA4;
    } else if (t2 == 0) {
        *(f32*)(p + 0x60) = lbl_8053FFA8;
        *(f32*)(p + 0x64) = lbl_8053FF68;
        *(f32*)(p + 0x68) = lbl_8053FF64;
        *(f32*)(p + 0x6c) = lbl_8053FF64;
    } else if (t2 == 1) {
        *(f32*)(p + 0x60) = lbl_8053FFA8;
        *(f32*)(p + 0x64) = lbl_8053FFA8;
        *(f32*)(p + 0x68) = lbl_8053FF64;
        *(f32*)(p + 0x6c) = lbl_8053FF6C;
    } else if (t2 == 2) {
        *(f32*)(p + 0x60) = lbl_8053FFA8;
        *(f32*)(p + 0x64) = lbl_8053FFA8;
        *(f32*)(p + 0x68) = lbl_8053FF64;
        *(f32*)(p + 0x6c) = lbl_8053FF64;
    } else if (t2 == 3) {
        *(f32*)(p + 0x60) = lbl_8053FFA8;
        *(f32*)(p + 0x64) = lbl_8053FF68;
        *(f32*)(p + 0x68) = lbl_8053FF64;
        *(f32*)(p + 0x6c) = lbl_8053FF64;
    } else if (t2 == 0xf) {
        *(f32*)(p + 0x60) = lbl_8053FFAC;
        *(f32*)(p + 0x64) = lbl_8053FF9C;
        *(f32*)(p + 0x68) = lbl_8053FFB0;
        *(f32*)(p + 0x6c) = lbl_8053FF70;
    } else if (t2 == 0x13) {
        *(f32*)(p + 0x60) = lbl_8053FFB4;
        *(f32*)(p + 0x64) = lbl_8053FF9C;
        *(f32*)(p + 0x68) = lbl_8053FFB8;
        *(f32*)(p + 0x6c) = lbl_8053FF70;
    } else if (t2 == 0x16) {
        *(f32*)(p + 0x60) = lbl_8053FFAC;
        *(f32*)(p + 0x64) = lbl_8053FF9C;
        *(f32*)(p + 0x68) = lbl_8053FFB0;
        *(f32*)(p + 0x6c) = lbl_8053FF70;
    } else if (t2 == 0x15) {
        s32 r15 = *(s32*)(p + 4);
        u8* m15 = (u8*)GetAreaManager();
        if (m15[r15 + 0x131df]) {
            *(f32*)(p + 0x60) = lbl_8053FFA8;
            *(f32*)(p + 0x64) = lbl_8053FFA8;
            *(f32*)(p + 0x68) = lbl_8053FF64;
            *(f32*)(p + 0x6c) = lbl_8053FF64;
        } else if (*(s32*)(p + 4) >= 8) {
            *(f32*)(p + 0x60) = lbl_8053FFA8;
            *(f32*)(p + 0x64) = lbl_8053FFA8;
            *(f32*)(p + 0x68) = lbl_8053FF64;
            *(f32*)(p + 0x6c) = lbl_8053FF6C;
        } else {
            *(f32*)(p + 0x60) = lbl_8053FFA8;
            *(f32*)(p + 0x64) = lbl_8053FF68;
            *(f32*)(p + 0x68) = lbl_8053FF64;
            *(f32*)(p + 0x6c) = lbl_8053FF64;
        }
    } else if (t2 == 0x23) {
        s32 r23 = *(s32*)(p + 4);
        u8* m23 = (u8*)GetAreaManager();
        if (m23[r23 + 0x131df]) {
            *(f32*)(p + 0x60) = lbl_8053FFA8;
            *(f32*)(p + 0x64) = lbl_8053FFA8;
            *(f32*)(p + 0x68) = lbl_8053FF64;
            *(f32*)(p + 0x6c) = lbl_8053FF64;
        } else if (*(s32*)(p + 4) >= 8) {
            *(f32*)(p + 0x60) = lbl_8053FFA8;
            *(f32*)(p + 0x64) = lbl_8053FF68;
            *(f32*)(p + 0x68) = lbl_8053FF64;
            *(f32*)(p + 0x6c) = lbl_8053FF64;
        } else {
            *(f32*)(p + 0x60) = lbl_8053FFA8;
            *(f32*)(p + 0x64) = lbl_8053FFA8;
            *(f32*)(p + 0x68) = lbl_8053FF64;
            *(f32*)(p + 0x6c) = lbl_8053FF6C;
        }
    } else if (t2 == 0x17) {
        *(f32*)(p + 0x60) = lbl_8053FFA8;
        *(f32*)(p + 0x64) = lbl_8053FFA8;
        *(f32*)(p + 0x68) = lbl_8053FF64;
        *(f32*)(p + 0x6c) = lbl_8053FF64;
    } else if (t2 == 0x18) {
        *(f32*)(p + 0x60) = lbl_8053FFA8;
        *(f32*)(p + 0x64) = lbl_8053FFA8;
        *(f32*)(p + 0x68) = lbl_8053FF64;
        *(f32*)(p + 0x6c) = lbl_8053FF64;
    } else if (t2 == 4) {
        *(f32*)(p + 0x60) = lbl_8053FFBC;
        *(f32*)(p + 0x64) = lbl_8053FFBC;
        *(f32*)(p + 0x68) = lbl_8053FF78;
        *(f32*)(p + 0x6c) = lbl_8053FF78;
    } else if (t2 == 0x28) {
        *(f32*)(p + 0x60) = lbl_8053FFC0;
        *(f32*)(p + 0x64) = lbl_8053FFC0;
        *(f32*)(p + 0x68) = lbl_8053FFC4;
        *(f32*)(p + 0x6c) = lbl_8053FFC4;
    } else {
        *(f32*)(p + 0x60) = lbl_8053FFA8;
        *(f32*)(p + 0x64) = lbl_8053FFA8;
        *(f32*)(p + 0x68) = lbl_8053FF64;
        *(f32*)(p + 0x6c) = lbl_8053FF64;
    }

    if ((*(s32*)(p + 0x90) & 0x7f) == 0x28) {
        *(s32*)(p + 0x90) = (*(s32*)(p + 0x90) & ~0x7f) | 4;
    }

    *(s32*)(p + 0x108) = 0;
    *(s32*)(p + 0xb0) = 3;
    p[0x234] = 0;
    p[0x235] = 0;
    p[0x236] = 0;
    p[0x237] = 0;
    *(s32*)(p + 0x24c) = 0;
    *(s32*)(p + 0x250) = 0;

    if ((*(s32*)(p + 0x90) & 0x7f) == 0xe) {
        *(void**)(p + 0x24c) = SpawnParticleEffect(*(u32*)(p + 4), p + 0xc, lbl_8053FF78, 0x553, 0, -1, 0, 0, 1);
        *(void**)(p + 0x250) = SpawnParticleEffect(*(u32*)(p + 4), p + 0xc, lbl_8053FF78, 0x4ee, 0, 0, 0, 0, 1);
    }
    if ((*(s32*)(p + 0x90) & 0x7f) == 0x25) {
        *(void**)(p + 0x24c) = SpawnParticleEffect(*(u32*)(p + 4), p + 0xc, lbl_8053FF78, 0x553, -1, -1, 0, 0, 1);
        *(void**)(p + 0x250) = SpawnParticleEffect(*(u32*)(p + 4), p + 0xc, lbl_8053FF78, 0x4ee, 0, 0, 0, 0, 1);
    }

    *(s32*)(p + 0x244) = *(s32*)((u8*)GetAreaManager() + 0x14);
    *(s32*)(p + 0x248) = *(s32*)((u8*)GetAreaManager() + 0x18);
    *(f32*)(p + 0x258) = lbl_8053FF74;
    *(f32*)(p + 0x268) = lbl_8053FF74;
    *(f32*)(p + 0x25c) = lbl_8053FF74;
    *(f32*)(p + 0x26c) = lbl_8053FF74;
    *(f32*)(p + 0x260) = lbl_8053FF74;
    *(f32*)(p + 0x270) = lbl_8053FF74;
    *(f32*)(p + 0x264) = lbl_8053FF74;
    *(f32*)(p + 0x274) = lbl_8053FF74;
}

#include "JSystem/JAudio/JASFakeMatchFSA.h"
