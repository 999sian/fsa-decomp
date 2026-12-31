#include "types.h"
#include "sdk/stl/float.h"
#include "Game/SinitPoolChain.h"
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JMath/JMath.h"
#include "Game/ItemBase.h"
#include "JSystem/JGeometry/Box.h"

extern "C" const f32 lbl_8053F0BC;
extern "C" const f32 lbl_8053F510;
extern "C" const f32 lbl_8053F554;
extern "C" const f32 lbl_8053F558;
extern "C" const f32 lbl_8053F55C;
extern "C" f32 lbl_8053F560;

extern "C" f32 lbl_8053F530;
extern "C" f32 lbl_8053F514;
extern "C" f32 lbl_8053F518;
extern "C" f32 lbl_8053F51C;
extern "C" f32 lbl_8053F520;
extern "C" f32 lbl_8053F524;
extern "C" f64 lbl_8053F528;
extern "C" char* GetAreaManager();
extern "C" u8 IsGbaRoom(void* obj);
extern "C" s32 Box2_GetPushInside(const f32* a, const f32* b, f32* out);
extern "C" s32 Actor_HitOverlappingPlayers(u8* p, s32 a, s32 b, s32 c);
extern "C" void Actor_PlaySound(char* this_, s32 a, s32 b);
extern "C" void fn_801D5D84(char* this_, s32 a);
extern "C" void* GetActorPool(void);
extern "C" s32 fn_801F82CC(void* mgr, void* self, u8 room, f32 r);
extern "C" char* ActorPool_GetByHandle(void* mgr, s32 id);
extern "C" u8 Actor_ApplyHit(void* p, s32 a, JGeometry::TVec3f* d, s32 b, s32 c, s32 e);
extern "C" void fn_801D63D0(char* p);
extern "C" void fn_801E4D54(char* p);
extern "C" void fn_80217A74(char* p);
extern "C" void Actor_GetHitBoxCenter(char* p, f32* out);
extern "C" void fn_801D6D38(char* p, f32* d);
extern "C" s32 GetPlayerRoom(s32 i);
extern "C" f32 lbl_8053F54C;
extern "C" f32 lbl_8053F550;
extern "C" f32 lbl_8053F534;
extern "C" f32 lbl_8053F538;
extern "C" f32 lbl_8053F53C;

static inline f32 tu801E3618_invSqrt(f32 x) {
    if (x <= lbl_8053F530) {
        return x;
    }
    f32 y = __frsqrte(x);
    y = lbl_8053F538 * y * (lbl_8053F53C - x * (y * y));
    return y;
}

extern "C" u8 fn_801E3618(u8* p, void* obj, f32* pos) {
    u8 flag;
    s32 idx;
    int ret = 0;
    JGeometry::TBox2f screen;

    u8 inRoom = IsGbaRoom(obj);
    flag = 1;
    if (inRoom) {
        screen.set(*(f32*)(p + 0x5e0), *(f32*)(p + 0x5e4),
                   *(f32*)(p + 0x5e0) + lbl_8053F510 * *(u8*)(p + 0x5e8),
                   *(f32*)(p + 0x5e4) + lbl_8053F510 * *(u8*)(p + 0x5e9));
    } else {
        idx = *(s32*)(p + 0x5d8);
        u8* base = (u8*)GetAreaManager();
        f32* q;
        if (idx < 8) {
            q = (f32*)(base + 0xcc);
        } else {
            q = (f32*)(base + 0xdc);
        }
        if (*(u32*)(p + 0x230) & 0x2000) {
            screen.set(lbl_8053F514 + q[0], lbl_8053F518 + q[1], q[2] - lbl_8053F514, q[3] - lbl_8053F51C);
        } else {
            screen.set(lbl_8053F518 + q[0], lbl_8053F520 + q[1], q[2] - lbl_8053F518, q[3] - lbl_8053F524);
        }
    }
    f32 px = pos[0];
    f32 py;
    if (px < screen.i.x || (py = pos[1]) < screen.i.y || px >= screen.f.x || py >= screen.f.y) {
        flag = 0;
    }
    if (!flag) {
        ret = 1;
    }
    return ret;
}

// Keeps the object's hit box (+0x80) inside the visible screen area: the GBA room's bounds, or the
// TV camera view minus a margin. Moves the object back by the overlap, stores the push direction
// (normalized) at +0x264 and returns whether it had to be pushed. Skipped in states 0-4, 6-8 and
// 0x15-0x1a, and while flags 0x1000/0x2000 are set.
extern "C" u8 PushInsideScreenBounds(char* this_) {
    u8 pushed = 0;
    s32 state = *(s32*)(this_ + 0x248);
    u8 canPush = 1;
    switch (state) {
    case 0: case 1: case 2: case 3: case 4:
    case 6: case 7: case 8:
    case 0x15: case 0x16: case 0x17: case 0x18: case 0x19: case 0x1a:
        canPush = 0;
        break;
    }
    if (canPush && !(*(u32*)(this_ + 0x230) & 0x1000) && !(*(u32*)(this_ + 0x230) & 0x2000)) {
        if (*(f32*)(this_ + 0x88) - *(f32*)(this_ + 0x80) > lbl_8053F530 &&
            *(f32*)(this_ + 0x8c) - *(f32*)(this_ + 0x84) > lbl_8053F530) {
            JGeometry::TBox2f screen;
            JGeometry::TBox2f box;
            f32 push[2];
            if (IsGbaRoom(*(void**)(this_ + 4))) {
                screen.set(*(f32*)(this_ + 0x5e0), *(f32*)(this_ + 0x5e4),
                    16.0f * (f32)*(u8*)(this_ + 0x5e8) + *(f32*)(this_ + 0x5e0),
                    16.0f * (f32)*(u8*)(this_ + 0x5e9) + *(f32*)(this_ + 0x5e4));
            } else {
                s32 room = *(s32*)(this_ + 0x5d8);
                u8* area = (u8*)GetAreaManager();
                f32* view;
                if (room < 8) {
                    view = (f32*)(area + 0xcc);
                } else {
                    view = (f32*)(area + 0xdc);
                }
                if (*(u32*)(this_ + 0x230) & 0x2000) {
                    screen.set(160.0f + view[0], 80.0f + view[1], view[2] - 160.0f, view[3] - 112.0f);
                } else {
                    screen.set(80.0f + view[0], 128.0f + view[1], view[2] - 80.0f, view[3] - 96.0f);
                }
            }
            box.set(*(JGeometry::TBox2f*)(this_ + 0x80));
            box.addPos(*(JGeometry::TVec2<f32>*)(this_ + 0xc));
            int result = Box2_GetPushInside((f32*)&screen, (f32*)&box, push);
            *(f32*)(this_ + 0xc) += push[0];
            *(f32*)(this_ + 0x10) += push[1];
            if (this_ + 0x264 != NULL) {
                ((JGeometry::TVec2<f32>*)push)->normalize();
                ((JGeometry::TVec3f*)(this_ + 0x264))->set(push[0], push[1], 0.0f);
            }
            pushed = result;
        }
    }
    return pushed;
}
#pragma opt_propagation reset
extern "C" s32 fn_801E3A4C(u8* p) {
    s32 ret = 0;
    s32 state = *(s32*)(p + 0x248);
    u8 ok = 1;
    switch (state) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 6:
    case 7:
    case 8:
    case 0x15:
    case 0x16:
    case 0x17:
    case 0x18:
    case 0x19:
    case 0x1a:
        ok = 0;
        break;
    }
    if (ok && (*(u32*)(p + 0x230) & 0x2000) && IsGbaRoom(*(void**)(p + 4))) {
        if (*(f32*)(p + 0x68) - *(f32*)(p + 0x60) > lbl_8053F530 &&
            *(f32*)(p + 0x6c) - *(f32*)(p + 0x64) > lbl_8053F530) {
            ret = Actor_HitOverlappingPlayers(p, *(s32*)(p + 0x114), -1, 1);
        }
    }
    return ret;
}

extern "C" void* gGameContext;
extern "C" f32 lbl_8053F540;
extern "C" f32 lbl_8053F544;
extern "C" f32 lbl_8053F548;
extern "C" u8 lbl_8053F0C4;
extern "C" s32 lbl_8053F0C0;
extern "C" void Actor_GetHitBox(char* p, f32* out);
extern "C" u8 Player_IsEnabled(s32 i);
extern "C" u8 fn_80236B50(s32 i);
extern "C" u8 Players_GetField_0x454(s32 i);
extern "C" u8 fn_8022D75C(s32 i);
extern "C" s32 GetPlayerRoom(s32 i);
extern "C" u8 fn_80235448(s32 i);
extern "C" JGeometry::TVec3f* GetPlayerPosition(s32 i);
extern "C" JGeometry::TVec3f* fn_8023E578(s32 i);
extern "C" s32 Actor_FindOverlappingPlayer(char* p, s32 a, s32* out, s32 b, s32 i);
extern "C" s32 fn_8023B6CC(s32 i);
extern "C" void fn_801D7638(void* p);
extern "C" void fn_801D76B4(void* p);
extern "C" void fn_801D6D08(void* p);
extern "C" u8 fn_801E3B2C(char* item) {
    // Check nearby players and apply damage from all GBA hits or the first qualifying TV hit.
    s32 nearbyPlayer;
    s32 room;
    s32 gbaPlayer;
    s32 tvPlayer;
    u8 tookDamage = 0;
    s32 state = *(s32*)(item + 0x248);
    u8 canTakeHit = 1;
    s32 hitType;
    f32 proximityBox[4];

    switch (state) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 6:
    case 7:
    case 8:
    case 0x15:
    case 0x16:
    case 0x17:
    case 0x18:
    case 0x19:
    case 0x1a:
        canTakeHit = 0;
        break;
    }
    if (canTakeHit && state != 0x13 && (*(u32*)(item + 0x230) & 0x2000) &&
        *(f32*)(item + 0x68) - *(f32*)(item + 0x60) > lbl_8053F530 &&
        *(f32*)(item + 0x6c) - *(f32*)(item + 0x64) > lbl_8053F530) {
        if (*((u8*)gGameContext + 0x7e) != 0 && !IsGbaRoom(*(void**)(item + 4)) &&
            *(s32*)(item + 0x248) != 0xb && *(u8*)(item + 0x5d1) == 0) {
            Actor_GetHitBox(item, proximityBox);
            proximityBox[0] -= lbl_8053F540;
            proximityBox[1] -= lbl_8053F540;
            proximityBox[2] += lbl_8053F540;
            proximityBox[3] += lbl_8053F540;
            for (nearbyPlayer = 0; nearbyPlayer < 4; nearbyPlayer++) {
                if (Player_IsEnabled(nearbyPlayer) && !fn_80236B50(nearbyPlayer) && !Players_GetField_0x454(nearbyPlayer) && !fn_8022D75C(nearbyPlayer)) {
                    room = *(s32*)(item + 4);
                    s32 playerRoom = GetPlayerRoom(nearbyPlayer);
                    if (playerRoom == room && fn_80235448(nearbyPlayer) &&
                        GetPlayerPosition(nearbyPlayer)->z <= lbl_8053F544 && GetPlayerPosition(nearbyPlayer)->z < fn_8023E578(nearbyPlayer)->z &&
                        ItemBase_inArea(proximityBox, &GetPlayerPosition(nearbyPlayer)->x)) {
                        JGeometry::TVec3f* playerPos = GetPlayerPosition(nearbyPlayer);
                        f32 dy = *(f32*)(item + 0x10) - playerPos->y;
                        f32 dx = *(f32*)(item + 0xc) - playerPos->x;
                        *(u8*)(item + 0x5d1) = lbl_8053F0C4;
                        f32 angle = JMath::atanTable_.atan2_(dx, dy);
                        *(s16*)(item + 0x5d2) = (s16)(angle * lbl_8053F548);
                        fn_80217A74(item + 0x448);
                        Actor_PlaySound(item, 0x40062, 0);
                        break;
                    }
                }
            }
        }
        if (IsGbaRoom(*(void**)(item + 4))) {
            for (gbaPlayer = 0; gbaPlayer < 4; gbaPlayer++) {
                if (Actor_FindOverlappingPlayer(item, 0, &hitType, 1, gbaPlayer) == gbaPlayer) {
                    if (Actor_ApplyHit(item, fn_8023B6CC(gbaPlayer), GetPlayerPosition(gbaPlayer), 2, hitType, gbaPlayer)) {
                        tookDamage = 1;
                        if (fn_80235448(gbaPlayer)) {
                            *(u32*)(item + 0x230) |= 0x10000;
                            fn_801D63D0(item);
                        }
                    }
                }
            }
            if (tookDamage) {
                *(s32*)(item + 0xf8) = 0;
                Actor_PlaySound(item, 0x40005, 0);
                if (*(s32*)(item + 0x508) != 4) {
                    fn_801D7638(item + 0x4c4);
                    fn_801D76B4(item + 0x4c4);
                }
                if (*(s32*)(item + 0x108) <= lbl_8053F0C0) {
                    *(u32*)(item + 0x230) |= 0x8000;
                    *(s32*)(item + 0x108) = 10;
                }
            }
        } else {
            if (*((u8*)gGameContext + 0x7e) != 0 && *(s32*)(item + 0x248) != 0xb) {
                return 0;
            }
            if (*(s32*)(item + 0x248) != 9) {
                for (tvPlayer = 0; tvPlayer < 4; tvPlayer++) {
                    if (Actor_FindOverlappingPlayer(item, 0, &hitType, 1, tvPlayer) == tvPlayer && fn_80235448(tvPlayer)) {
                        if (Actor_ApplyHit(item, fn_8023B6CC(tvPlayer), GetPlayerPosition(tvPlayer), 2, hitType, tvPlayer)) {
                            f32 zero = lbl_8053F530;
                            *(u32*)(item + 0x230) |= 0x10000;
                            *(s32*)(item + 0xf8) = 0;
                            *(f32*)(item + 0x3c) = zero;
                            *(f32*)(item + 0x40) = zero;
                            *(f32*)(item + 0x44) = zero;
                            *(f32*)(item + 0x254) = zero;
                            fn_801D6D08(item + 0x52c);
                            fn_80217A74(item + 0x448);
                            Actor_PlaySound(item, 0x40005, 0);
                            if (*(s32*)(item + 0x108) <= 0) {
                                *(s32*)(item + 0xd8) = 0x10;
                                *(s32*)(item + 0xdc) = 0x10;
                                fn_801D5D84(item, 0x18);
                                fn_801D7638(item + 0x4c4);
                                fn_801D76B4(item + 0x4c4);
                            } else {
                                *(s32*)(item + 0xd8) = 0xb4;
                                *(s32*)(item + 0xdc) = 0xb4;
                                fn_801D63D0(item);
                                if (*(s32*)(item + 0x508) != 4) {
                                    fn_801D7638(item + 0x4c4);
                                    fn_801D76B4(item + 0x4c4);
                                }
                                if (*(s32*)(item + 0x108) <= lbl_8053F0C0) {
                                    fn_801D5D84(item, 10);
                                } else {
                                    *(u32*)(item + 0x230) |= 0x8000;
                                }
                            }
                            tookDamage = 1;
                            break;
                        }
                    }
                }
            }
        }
    }
    return tookDamage;
}

#pragma opt_propagation off
#pragma opt_common_subs on
extern "C" u8 fn_801E4094(char* bogf) {
    // Check an enlarged box for a bomb, then count accepted hits toward state 6.
    ItemHitBounds& bounds = *(ItemHitBounds*)(bogf + 0x60);
    u8& bombHits = *(u8*)(bogf + 0x5cd);
    u8 hitApplied = 0;
    s32 state = (s32)((ItemBase*)bogf)->m248;
    u8 canCheckBomb = 1;
    switch (state) {
    case 0: case 1: case 2: case 3: case 4:
    case 6: case 7: case 8:
    case 21: case 22: case 23: case 24: case 25: case 26:
        canCheckBomb = 0;
        break;
    }
    if (canCheckBomb && !(((ItemBase*)bogf)->m230 & ITEMBASE_FLAG_SKIP_BOMB_CHECK)) {
        f32 minX, minY, maxX, maxY;
        maxX = bounds.maxX;
        minX = bounds.minX;
        if (maxX - minX > lbl_8053F530) {
            maxY = bounds.maxY;
            minY = bounds.minY;
            if (maxY - minY > lbl_8053F530) {
                f32 scaledMinX = *(volatile f32*)&bounds.minX;
                scaledMinX *= 1.5f;
                bounds.minX = scaledMinX;
                bounds.minY *= 1.5f;
                bounds.maxX *= 1.5f;
                bounds.maxY *= 1.5f;
                s32 hitHandle = fn_801F82CC(GetActorPool(), bogf, *(u8*)(bogf + 0x195), lbl_8053F550);
                bounds.minX = minX;
                bounds.minY = minY;
                bounds.maxX = maxX;
                bounds.maxY = maxY;
                if (hitHandle >= 0 && hitHandle != *(s32*)(bogf + 0x198)) {
                    char* bomb = ActorPool_GetByHandle(GetActorPool(), hitHandle);
                    if (bomb != 0 && *(u32*)(bomb + 0x1a0) == ITEM_BOMB_ACTOR_ID && *(u16*)(bomb + 0x94) == 1) {
                        JGeometry::TVec3f sourcePos(*(JGeometry::TVec3f*)(bogf + 0xc));
                        sourcePos.sub(*(JGeometry::TVec3f*)(bomb + 0x3c));
                        hitApplied = Actor_ApplyHit(bogf, 0, &sourcePos, 2, *(s32*)(bomb + 0x168), *(s32*)(bomb + 0x110));
                        if (hitApplied) {
                            *(u8*)(bomb + 0x164) = 1;
                            f32 zero = 0.0f;
                            *(s32*)(bogf + 0xf8) = 0;
                            *(f32*)(bogf + 0x3c) = zero;
                            *(f32*)(bogf + 0x40) = zero;
                            *(f32*)(bogf + 0x44) = zero;
                            *(s32*)(bogf + 0xd8) = ITEM_BOMB_HIT_FRAMES;
                            *(s32*)(bogf + 0xdc) = ITEM_BOMB_HIT_FRAMES;
                            ((ItemBase*)bogf)->m254 = zero;
                            fn_801D63D0(bogf);
                            Actor_PlaySound(bogf, ITEM_BOMB_HIT_SOUND, 0);
                            fn_801E4D54(bogf);
                            fn_80217A74(bogf + 0x448);
                            f32 center[2];
                            JGeometry::TVec2f offsetFromBomb;
                            Actor_GetHitBoxCenter(bogf, center);
                            offsetFromBomb.set(center[0] - *(f32*)(bomb + 0xc), center[1] - (*(f32*)(bomb + 0x10) - *(f32*)(bomb + 0x14)));
                            fn_801D6D38(bogf + 0x52c, (f32*)&offsetFromBomb);
                            bombHits += 1;
                            if ((s32)bombHits >= (s32)*(u8*)(bogf + 0x5cc)) {
                                fn_801D5D84(bogf, 6);
                            }
                        }
                    }
                }
            }
        }
    }
    return hitApplied;
}
#pragma opt_common_subs reset
#pragma opt_propagation reset
extern "C" void Actor_GetProjectedBox70(char* this_, void* out);
extern "C" s32 FindPlayerArrowTouchingBox(void* a, s32 b, void* c);
extern "C" u8 fn_801CC730(s32 a, s32 b, s32 c);
extern "C" u8 Slk2_GetArrowVelocity(s32 a, s32 b);
extern "C" void SpawnHitParticles24A24B(s32 a, void* b, s32 c, s32 d);
extern "C" void Actor_PlaySound(char* this_, s32 a, s32 b);
extern "C" void fn_801D5D84(char* this_, s32 a);
extern "C" s32 fn_801E4348(char* this_) {
    s32 state = *(s32*)(this_ + 0x248);
    s32 ret = 0;
    u8 ok = 1;
    f32 pos[2];
    f32 vec[3];
    u8 buf[0x1c];
    s32 r;
    u8 cv;

    switch (state) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 6:
    case 7:
    case 8:
    case 0x15:
    case 0x16:
    case 0x17:
    case 0x18:
    case 0x19:
    case 0x1a:
        ok = 0;
        break;
    }
    if (ok) {
        if (*(u32*)(this_ + 0x230) & 0x2000) {
            Actor_GetProjectedBox70(this_, buf);
            r = FindPlayerArrowTouchingBox(buf, *(s32*)(this_ + 4), pos);
            if (r >= 0) {
                state = *(s32*)(this_ + 0x248);
                switch (state) {
                case 0xc:
                case 0xd:
                case 0x13:
                    cv = fn_801CC730(r, 0, 0);
                    if (cv) {
                        ret = 1;
                    }
                    break;
                default:
                    cv = Slk2_GetArrowVelocity(r, 0);
                    if (cv) {
                        vec[2] = *(f32*)(this_ + 0x14);
                        vec[0] = pos[0];
                        vec[1] = pos[1] + *(f32*)(this_ + 0x14);
                        SpawnHitParticles24A24B(*(s32*)(this_ + 4), vec, 1, 1);
                        Actor_PlaySound(this_, 0x5003c, 0);
                        state = *(s32*)(this_ + 0x248);
                        switch (state) {
                        case 10:
                        case 0xe:
                        case 0xf:
                        case 0x10:
                        case 0x11:
                        case 0x12:
                        case 0x14:
                            fn_801D5D84(this_, 0xb);
                            break;
                        }
                        ret = 1;
                    }
                    break;
                }
            }
        }
    }
    return ret;
}

extern "C" f32 lbl_8053F534;
extern "C" f32 lbl_8053F538;
extern "C" f32 lbl_8053F53C;
extern "C" s32 Box2_GetPushInside(const f32* a, const f32* b, f32* out);
extern "C" u8 fn_801E44CC(const f32* p, const f32* a, f32* b, f32* n) {
    JGeometry::TBox2<f32> box;
    JGeometry::TVec2<f32> d;
    box.set(*(const JGeometry::TBox2<f32>*)(p + 0x20));
    box.addPos(*(JGeometry::TVec2<f32>*)b);
    s32 ret = Box2_GetPushInside(a, (f32*)&box, (f32*)&d);
    b[0] += d.x;
    b[1] += d.y;
    if (n != NULL) {
        d.normalize();
        ((JGeometry::TVec3<f32>*)n)->set(d.x, d.y, 0.0f);
    }
    return ret;
}
extern "C" void fn_801E4618(const char* param_1, f32* param_2, u8 param_3) {
    JGeometry::TBox2<f32>* box = (JGeometry::TBox2<f32>*)param_2;
    if (param_3 != 0) {
        f32 y = *(const f32*)(param_1 + 0x5e4);
        f32 x = *(const f32*)(param_1 + 0x5e0);
        box->set(x, y, x + 16.0f * *(const u8*)(param_1 + 0x5e8), y + 16.0f * *(const u8*)(param_1 + 0x5e9));
    } else {
        f32* p;
        s32 idx = *(const s32*)(param_1 + 0x5d8);
        char* base = GetAreaManager();
        if (idx < 8) {
            p = (f32*)(base + 0xcc);
        } else {
            p = (f32*)(base + 0xdc);
        }
        if (*(const u32*)(param_1 + 0x230) & 0x2000) {
            box->set(160.0f + p[0], 80.0f + p[1], p[2] - 160.0f, p[3] - 112.0f);
        } else {
            box->set(80.0f + p[0], 128.0f + p[1], p[2] - 80.0f, p[3] - 96.0f);
        }
    }
}

extern "C" void fn_801E4758(u8* p) {
    *(f32*)(p + 0x80) = lbl_8053F554 * lbl_8053F0BC;
    *(f32*)(p + 0x84) = lbl_8053F558 * lbl_8053F0BC;
    *(f32*)(p + 0x88) = lbl_8053F510 * lbl_8053F0BC;
    *(f32*)(p + 0x8c) = lbl_8053F55C * lbl_8053F0BC;
}

extern "C" void fn_801E4790(u8* p, u8 flag) {
    f32 scale = lbl_8053F0BC;
    if (flag) scale = lbl_8053F560;
    *(f32*)(p + 0x60) = lbl_8053F554 * scale;
    *(f32*)(p + 0x64) = lbl_8053F558 * scale;
    *(f32*)(p + 0x68) = lbl_8053F510 * scale;
    *(f32*)(p + 0x6c) = lbl_8053F55C * scale;
    *(f32*)(p + 0x70) = *(f32*)(p + 0x60);
    *(f32*)(p + 0x74) = *(f32*)(p + 0x64);
    *(f32*)(p + 0x78) = *(f32*)(p + 0x68);
    *(f32*)(p + 0x7c) = *(f32*)(p + 0x6c);
}

// SinitPoolChain.h generates the code that constructs the nine shared JAS pools once and registers their destructors.
void __sinit_tu_801E3618_cpp(void) {}

