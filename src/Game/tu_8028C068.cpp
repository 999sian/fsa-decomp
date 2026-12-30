#define GAME_ACTOR_USE_SDK_VEC
#include "Game/Actor.h"
#include "JSystem/JMath/Inline.h"
#include "JSystem/JMath/JMath.h"
#include "JSystem/JGeometry/Box.h"

struct YasiDrawKey {
    s32 a, b;
    YasiDrawKey() { a = -1; b = -1; }
};
struct YasiDrawParam {
    u8 map[16];
    YasiDrawKey key;
    s32 c;
    u8 palette;
    u8 color;
    u8 f1e, f1f, f20, f21, f22, f23, f24, f25, f26;
    s32 blend;
    u8 f2c, f2d, f2e;
    s32 g;
    s32 h;
    s32 i;

    YasiDrawParam() {
        for (u8 n = 0; n < 16; n++) {
            map[n] = n;
        }
        key.a = -1;
        key.b = 0;
        c = 0;
        palette = 0;
        color = 0;
        f1e = 0;
        f1f = 1;
        f20 = 1;
        f21 = 0;
        f22 = 0;
        f23 = 0;
        f24 = 0;
        f25 = 0;
        f26 = 1;
        blend = 3;
        f2c = 1;
        f2d = 0;
        f2e = 0;
        g = -1;
        h = 0;
        i = 2;
    }
};
extern "C" const char lbl_8046C210[];
extern "C" const f32 lbl_80540500;
extern "C" void Actor_DrawSprite(void* p, const char* name, s32 id, void* param, s32 a, f32 f1, f32 f2);
extern "C" void fn_80307AC8(void* a, u32 b, void* pos, s32 id, s32 c, s32 d, s32 e);


extern "C" char lbl_804A7A10[];
extern "C" void __dt__5ActorFv(Actor*, s32);
extern "C" Actor* fn_8028C068(Actor* p, s16 n) {
    if (p != 0) {
        *(void**)p = lbl_804A7A10;
        __dt__5ActorFv(p, 0);
        if (n > 0) {
            operator delete(p);
        }
    }
    return p;
}

extern void* lbl_8053AC98;
extern "C" void fn_8029E928(void* sys, void* pos, u32 tag, s32 id);
extern "C" void fn_8028C0C8(u8* this_) {
    s32 x;

    x = (s32)*(f32*)(this_ + 0xc);
    *(f32*)(this_ + 0xc) = (f32)((x + 4) / 8 * 8);
    x = (s32)*(f32*)(this_ + 0x10);
    *(f32*)(this_ + 0x10) = (f32)((x + 4) / 8 * 8);
    if ((*(u32*)(this_ + 0x90) & 3) == 0) {
        fn_8029E928(lbl_8053AC98, this_ + 0xc, *(u32*)(this_ + 0x4), 0x20);
    }
    *(u8*)(this_ + 0x11c) = 0;
}

extern "C" void fn_8028C190(u8* this_) {
    s32 idx = 0;
    YasiDrawParam param;
    s32 n = *(u32*)(this_ + 0x90) & 3;
    if (n != 0) {
        *(s8*)&param.color = -1;
        param.palette = 0;
        Actor_DrawSprite(this_, lbl_8046C210, n + 4, &param, 0, lbl_80540500, lbl_80540500);
        fn_80307AC8(*(void**)(this_ + 0x198), *(u32*)(this_ + 0x4), this_ + 0xc, n + 4, 0, 0, -1);
    } else {
        s32 m = (*(u32*)(this_ + 0x90) >> 4) & 7;
        if (m != 0) {
            idx = m + 3;
        }
        Actor_DrawSprite(this_, lbl_8046C210, idx + 0x45, 0, 0, lbl_80540500, lbl_80540500);
        fn_80307AC8(*(void**)(this_ + 0x198), *(u32*)(this_ + 0x4), this_ + 0xc, idx + 0x45, 0, 0, -1);
    }
}

extern "C" int GetPlayerPushedActorHandle(int idx);
extern "C" void* GetPlayerPosition(int idx);
extern "C" BOOL fn_8028C364(u8* this_, u8 mode) {
    s32 n;
    int i;
    f32 f31;
    f32 f30;
    f32 v;
    f32 f29;

    if (mode <= 1) {
        f31 = *(f32*)(this_ + 0x6c) + *(f32*)(this_ + 0x10);
        f29 = *(f32*)(this_ + 0xc);
        f30 = *(f32*)(this_ + 0x64) + *(f32*)(this_ + 0x10);
    } else {
        f31 = *(f32*)(this_ + 0x68) + *(f32*)(this_ + 0xc);
        f29 = *(f32*)(this_ + 0x10);
        f30 = *(f32*)(this_ + 0x60) + *(f32*)(this_ + 0xc);
    }

    for (i = 0; i < 4; i++) {
        s32 h;
        n = *(s32*)(this_ + 0x198);
        h = GetPlayerPushedActorHandle(i);
        if (h == n) {
            if (mode <= 1) {
                v = *(f32*)((u8*)GetPlayerPosition(i) + 0x4);
                if (v < f30 && f31 < v) {
                    return FALSE;
                }
                if (!mode) {
                    v = *(f32*)((u8*)GetPlayerPosition(i) + 0x0);
                    if (v > f29) {
                        return FALSE;
                    }
                } else {
                    v = *(f32*)((u8*)GetPlayerPosition(i) + 0x0);
                    if (v < f29) {
                        return FALSE;
                    }
                }
            } else {
                v = *(f32*)((u8*)GetPlayerPosition(i) + 0x0);
                if (v < f30 && f31 < v) {
                    return FALSE;
                }
                if (mode == 2) {
                    v = *(f32*)((u8*)GetPlayerPosition(i) + 0x4);
                    if (v > f29) {
                        return FALSE;
                    }
                } else {
                    v = *(f32*)((u8*)GetPlayerPosition(i) + 0x4);
                    if (v < f29) {
                        return FALSE;
                    }
                }
            }
        }
    }
    return TRUE;
}

extern "C" const f32 sYasiStepOffsets[][3];
extern "C" const f32 sYasiProbeOffsets[][3];
extern "C" u8 Actor_ResolveTerrainCollision(void*, void*, s32);
extern "C" u8 Player_CheckAreaByIndex(int, void*, s32, s32, f32);
extern "C" int GetPlayerFormation(int);
extern "C" u8 fn_8022F478(int);
extern "C" u8 Yasi_CheckPlayerClearance(u8* yasi, u8 direction) {
    // Probe the next position for blocking players, then restore the actor's position.
    s32 actorHandle;
    int player;
    u8 clear = 0;
    Actor* actor = (Actor*)yasi;
    JGeometry::TVec3f savedPos(*(JGeometry::TVec3f*)&actor->mPos);
    JGeometry::TVec3f correction;
    JGeometry::TBox2f bounds;
    s32 kind = actor->field_90 & 3;

    if (kind == 3) return 1;
    if (kind == 0) {
        ((JGeometry::TVec3f*)&actor->mVel)->set(sYasiStepOffsets[direction][0], sYasiStepOffsets[direction][1],
                                                sYasiStepOffsets[direction][2]);
        *(JGeometry::TVec3f*)&actor->mPrevPos += *(JGeometry::TVec3f*)&actor->mVel;
    }
    ((JGeometry::TVec3f*)&actor->mVel)->set(sYasiProbeOffsets[direction][0], sYasiProbeOffsets[direction][1],
                                            sYasiProbeOffsets[direction][2]);
    *(JGeometry::TVec3f*)&actor->mPos += *(JGeometry::TVec3f*)&actor->mVel;
    correction.set(0.0f, 0.0f, 0.0f);
    if (Actor_ResolveTerrainCollision(yasi, &correction, 0)) {
        switch (direction) {
        case 0: if (correction.x >= 0.0f) clear = 1; break;
        case 1: if (correction.x <= 0.0f) clear = 1; break;
        case 2: if (correction.y >= 0.0f) clear = 1; break;
        case 3: if (correction.y <= 0.0f) clear = 1; break;
        }
    } else {
        clear = 1;
    }

    if (!clear) {
        bounds.set(*(JGeometry::TBox2f*)&actor->field_60);
        clear = 1;
        bounds.addPos(*(JGeometry::TVec2<f32>*)&actor->mPos);
        for (player = 0; player < 4; player++) {
            if (Player_CheckAreaByIndex(player, &bounds, (s32)actor->mRoom, 0, 0.0f)) {
                if (GetPlayerFormation(player) == 5 && fn_8022F478(player)) continue;
                actorHandle = actor->field_198;
                int playerHandle = GetPlayerPushedActorHandle(player);
                if (playerHandle != actorHandle) clear = 0;
            }
        }
    }
    *(JGeometry::TVec3f*)&actor->mPos = savedPos;
    ((JGeometry::TVec3f*)&actor->mVel)->set(0.0f, 0.0f, 0.0f);
    return clear;
}

extern "C" void Players_RegisterArea(f32* rect, s32 room, s32 handle);
extern "C" void fn_8020D7D0(void* list, s32 handle);
extern "C" void* fn_8020D58C(void);
extern "C" s16 getMapCellType(f32* a, s32 b);
extern "C" const f32 lbl_80540504;
extern "C" const f32 lbl_80540508;
extern "C" const f32 lbl_8054050C;
extern "C" const f32 lbl_80540510;
extern "C" const f32 lbl_80540518;
extern "C" const f32 lbl_80540520;
extern "C" const f32 lbl_80540524;
extern "C" const f32 lbl_80540528;
extern "C" const f32 lbl_8054052C;
extern "C" const f32 lbl_80540530;
extern "C" const f32 lbl_80540534;
extern "C" const f32 lbl_80540538;
extern "C" const f32 lbl_8054053C;
extern "C" const f32 lbl_80540540;
extern "C" const f32 lbl_80540544;
extern "C" const f32 lbl_80540548;
extern "C" const JGeometry::TVec3f lbl_804A79E0[];
extern "C" const f32 lbl_8046C180[][3];
extern "C" s32 fn_80239040(s32 handle);
extern "C" u8 isSamePlayerGroup(s32 n, s32 i);
extern "C" u8 fn_8023B190(s32 i, void* box, s32 room);
extern "C" void HitPlayerGroup(s32 i, s32 a, void* pos, s32 b);
extern "C" f32 fn_8033D4AC(f32 cur, f32 target, f32 step);
extern "C" void* GetAreaManager(void);
extern "C" void setRoomSwitch(void* mgr, s32 id, s32 on, s32 c);
extern "C" void AreaManager_SetActorFlag(void* mgr, void* rec, s32 id);
extern "C" s32 CountPlayersStandingOn(s32 handle);
extern "C" s32 fn_80238BC4(s32 handle);
extern "C" void fn_80238E08(s32 handle);
extern "C" void fn_80238D50(s32 handle);
extern "C" void Actor_PlaySound(void* p, u32 a, s32 b);

struct YasiRoomMgr {
    u8 cur;
    u8 pad[3];
    u8 rooms[4][0x784];
};

struct YasiFlags {
    u32 sw3 : 5;
    u32 sw2 : 5;
    u32 sw1 : 5;
    u32 sw0 : 5;
    u32 b11 : 1;
    u32 b10 : 1;
    u32 b9 : 1;
    u32 b8 : 1;
    u32 b7 : 1;
    u32 type : 3;
    u32 dir : 2;
    u32 kind : 2;
};

static inline f32 yasiReach(u32 flags) {
    return (f32)(s32)(((flags & 3) + 1) * 16);
}

// Grows the box by margin on every side (a negative margin shrinks it).
static inline void yasiExpandBox(JGeometry::TBox2f& box, f32 margin) {
    box.i.x -= margin;
    box.i.y -= margin;
    box.f.x += margin;
    box.f.y += margin;
}

static inline u8 yasiKeepMove(u8* this_, f32 thr) {
    JGeometry::TVec3f sv(*(JGeometry::TVec3f*)(this_ + 0x3c));
    if ((*(u32*)(this_ + 0x90) & 3) != 0 && 19.9f == thr &&
        PSVECDistance((Vec*)(this_ + 0xc), (Vec*)(this_ + 0x230)) >= 7.9f &&
        *(s32*)(this_ + 0x248) != 0) {
        if (!Yasi_CheckPlayerClearance(this_, *(s32*)(this_ + 0x248) - 1)) {
            return 0;
        }
    }
    *(JGeometry::TVec3f*)(this_ + 0x3c) = sv;
    return 1;
}
extern "C" void fn_8028C7D0(u8* this_) {
    JGeometry::TBox2f box;
    f32 thr;

    box.set(*(JGeometry::TBox2f*)(this_ + 0x60));
    box.addPos(*(JGeometry::TVec2<f32>*)(this_ + 0xc));
    yasiExpandBox(box, 1.0f);
    Players_RegisterArea((f32*)&box, *(s32*)(this_ + 0x4), *(s32*)(this_ + 0x198));
    yasiExpandBox(box, -1.0f);
    {
        s32 handle = *(s32*)(this_ + 0x198);
        YasiRoomMgr* mgr = (YasiRoomMgr*)fn_8020D58C();
        fn_8020D7D0(mgr->rooms[mgr->cur], handle);
    }

    if ((*(u32*)(this_ + 0x90) & 3) == 0) {
        *(JGeometry::TVec3f*)(this_ + 0xc) += *(JGeometry::TVec3f*)(this_ + 0x3c);
        JGeometry::TVec3f v(*(JGeometry::TVec3f*)(this_ + 0x3c));
        v.normalize();
        v.scale(16.0f);
        v += *(JGeometry::TVec3f*)(this_ + 0xc);
        if (PSVECDistance((Vec*)(this_ + 0xc), (Vec*)(this_ + 0x230)) >= 16.0f) {
            s16 a = getMapCellType(&v.x, *(s32*)(this_ + 0x4));
            if ((u16)getMapCellType((f32*)(this_ + 0xc), *(s32*)(this_ + 0x4)) == 0x50 && ((u16)a == 0 || (u16)a == 0x50)) {
                JGeometry::TVec3f sv(*(JGeometry::TVec3f*)(this_ + 0x3c));
                if (Yasi_CheckPlayerClearance(this_, (*(u32*)(this_ + 0x90) >> 2) & 3) == 1) {
                    s32 x;
                    *(JGeometry::TVec3f*)(this_ + 0x3c) = sv;
                    *(f32*)(this_ + 0x230) = *(f32*)(this_ + 0xc);
                    *(f32*)(this_ + 0x234) = *(f32*)(this_ + 0x10);
                    *(f32*)(this_ + 0x238) = *(f32*)(this_ + 0x14);
                    x = (s32)*(f32*)(this_ + 0x230);
                    *(f32*)(this_ + 0x230) = (f32)((x + 4) / 8 * 8);
                    x = (s32)*(f32*)(this_ + 0x234);
                    *(f32*)(this_ + 0x234) = (f32)((x + 4) / 8 * 8);
                    return;
                }
            }
            ((Actor*)this_)->v07();
        } else {
            JGeometry::TBox2f box2;
            s32 n;
            s32 i;
            box2.set(*(JGeometry::TBox2f*)(this_ + 0x60));
            box2.addPos(*(JGeometry::TVec2<f32>*)(this_ + 0xc));
            n = fn_80239040(*(s32*)(this_ + 0x198));
            for (i = 0; i < 4; i++) {
                if (n != i && !isSamePlayerGroup(n, i) && fn_8023B190(i, &box2, *(s32*)(this_ + 0x4))) {
                    const JGeometry::TVec3f& d = *(JGeometry::TVec3f*)GetPlayerPosition(i) - v;
                    if (JGeometry::TUtilf::sqrt(d.x * d.x + d.y * d.y) < 8.0f) {
                        HitPlayerGroup(i, 0, this_ + 0xc, 4);
                        return;
                    }
                }
            }
        }
        return;
    }

    if (this_[0x244] != 0) {
        return;
    }
    if (((*(u32*)(this_ + 0x90) >> 11) & 1) == 0) {
        f32 d = PSVECDistance((Vec*)(this_ + 0xc), (Vec*)(this_ + 0x24));
        if (d < 13.0f) {
            thr = 11.9f;
        } else if (d >= (f32)((s32)((*(u32*)(this_ + 0x90) & 3) + 1) * 16) - 19.9f) {
            thr = 19.9f;
        } else {
            thr = 15.9f;
        }
    } else {
        thr = 15.9f;
    }

    if (PSVECDistance((Vec*)(this_ + 0xc), (Vec*)(this_ + 0x230)) >= thr) {
        if (*(f32*)(this_ + 0xc) <= 11.5f + *(f32*)(this_ + 0x24) && *(f32*)(this_ + 0xc) >= *(f32*)(this_ + 0x24) - 11.5f) {
            *(f32*)(this_ + 0xc) = *(f32*)(this_ + 0x24);
        } else {
            *(f32*)(this_ + 0xc) = fn_8033D4AC(*(f32*)(this_ + 0xc), *(f32*)(this_ + 0x230), thr);
        }
        if (*(f32*)(this_ + 0x10) <= 11.5f + *(f32*)(this_ + 0x28) && *(f32*)(this_ + 0x10) >= *(f32*)(this_ + 0x28) - 11.5f) {
            *(f32*)(this_ + 0x10) = *(f32*)(this_ + 0x28);
        } else {
            *(f32*)(this_ + 0x10) = fn_8033D4AC(*(f32*)(this_ + 0x10), *(f32*)(this_ + 0x234), thr);
        }
        *(JGeometry::TVec3f*)(this_ + 0x230) = *(JGeometry::TVec3f*)(this_ + 0xc);
        *(f32*)(this_ + 0x3c) = 0.0f;
        *(f32*)(this_ + 0x40) = 0.0f;
        *(f32*)(this_ + 0x44) = 0.0f;
        *(JGeometry::TVec3f*)(this_ + 0x18) = *(JGeometry::TVec3f*)(this_ + 0xc);
        u32 flags = *(u32*)(this_ + 0x90);
        if (!((flags >> 7) & 1) && !((flags >> 8) & 1) &&
            PSVECDistance((Vec*)(this_ + 0xc), (Vec*)(this_ + 0x24)) >= (f32)((s32)((flags & 3) + 1) * 16) - 0.1f) {
            *(s32*)(this_ + 0x23c) = -1;
            ((Actor*)this_)->v10(0xff, 1);
            return;
        }
        *(s32*)(this_ + 0x23c) = 8;
        *(s32*)(this_ + 0x240) = 0x1e;
        return;
    }

    *(JGeometry::TVec3f*)(this_ + 0xc) += *(JGeometry::TVec3f*)(this_ + 0x3c);
    if ((*(u32*)(this_ + 0x90) >> 8) & 1) {
        if (PSVECDistance((Vec*)(this_ + 0xc), (Vec*)(this_ + 0x230)) < 4.0f && *(f32*)(this_ + 0x3c) > 0.0f) {
            setRoomSwitch(GetAreaManager(), (*(u32*)(this_ + 0x90) >> 12) & 0x1f, 1, 0xff);
        } else {
            setRoomSwitch(GetAreaManager(), (*(u32*)(this_ + 0x90) >> 12) & 0x1f, 0, 0xff);
        }
        if (PSVECDistance((Vec*)(this_ + 0xc), (Vec*)(this_ + 0x230)) < 4.0f && *(f32*)(this_ + 0x3c) < 0.0f) {
            setRoomSwitch(GetAreaManager(), (*(u32*)(this_ + 0x90) >> 17) & 0x1f, 1, 0xff);
        } else {
            setRoomSwitch(GetAreaManager(), (*(u32*)(this_ + 0x90) >> 17) & 0x1f, 0, 0xff);
        }
        if (PSVECDistance((Vec*)(this_ + 0xc), (Vec*)(this_ + 0x230)) < 4.0f && *(f32*)(this_ + 0x40) > 0.0f) {
            setRoomSwitch(GetAreaManager(), (*(u32*)(this_ + 0x90) >> 22) & 0x1f, 1, 0xff);
        } else {
            setRoomSwitch(GetAreaManager(), (*(u32*)(this_ + 0x90) >> 22) & 0x1f, 0, 0xff);
        }
        if (PSVECDistance((Vec*)(this_ + 0xc), (Vec*)(this_ + 0x230)) < 4.0f && *(f32*)(this_ + 0x40) < 0.0f) {
            setRoomSwitch(GetAreaManager(), *(u32*)(this_ + 0x90) >> 27, 1, 0xff);
        } else {
            setRoomSwitch(GetAreaManager(), *(u32*)(this_ + 0x90) >> 27, 0, 0xff);
        }
    }

    {
        s32 t = *(s32*)(this_ + 0x23c);
        if (t > 0) {
            *(s32*)(this_ + 0x23c) = t - 1;
            return;
        }
        if (t != 0) {
            return;
        }
    }

    if (((JGeometry::TVec3f*)(this_ + 0x3c))->isZero()) {
        s32 count = CountPlayersStandingOn(*(s32*)(this_ + 0x198));
        u32 flags = *(u32*)(this_ + 0x90);
        if (count >= ((s32)flags & 3) + 1) {
            if ((flags >> 8) & 1 || PSVECDistance((Vec*)(this_ + 0xc), (Vec*)(this_ + 0x24)) < (f32)((s32)((flags & 3) + 1) * 16) - 0.1f) {
                s32 dir = fn_80238BC4(*(s32*)(this_ + 0x198));
                {
                    JGeometry::TVec3f off;
                    JGeometry::TVec3f old(*(JGeometry::TVec3f*)(this_ + 0xc));
                    off.set(lbl_804A79E0[dir].x, lbl_804A79E0[dir].y, lbl_804A79E0[dir].z);
                    *(JGeometry::TVec3f*)(this_ + 0xc) += off;
                    if (Actor_ResolveTerrainCollision(this_, 0, 0)) {
                        *(JGeometry::TVec3f*)(this_ + 0xc) = old;
                        return;
                    }
                    *(JGeometry::TVec3f*)(this_ + 0xc) = old;
                }
                if (this_[0x24e] == 1) {
                    u32 f = *(u32*)(this_ + 0x90);
                    if ((s32)(f & 3) != 1) {
                        if (dir != (s32)((f >> 2) & 3)) {
                            return;
                        }
                    } else if ((u8)(dir >> 1) != (s32)((f >> 2) & 3)) {
                        return;
                    }
                }
                if (!Yasi_CheckPlayerClearance(this_, dir)) {
                    return;
                }
                if (this_[0x24c] == 1) {
                    s32 m = *(s32*)(this_ + 0x248);
                    if (m == 0) {
                        *(s32*)(this_ + 0x248) = dir + 1;
                    } else if (dir + 1 != m) {
                        return;
                    }
                }
                if (dir < 0) {
                    return;
                }
                if (dir >= 4) {
                    return;
                }
                fn_80238E08(*(s32*)(this_ + 0x198));
                if ((*(u32*)(this_ + 0x90) & 3) != 0 && !(u8)fn_8028C364(this_, dir)) {
                    *(s32*)(this_ + 0x248) = 0;
                    fn_80238D50(*(s32*)(this_ + 0x198));
                    return;
                }
                if (!((*(u32*)(this_ + 0x90) >> 9) & 1)) {
                    AreaManager_SetActorFlag(GetAreaManager(), *(void**)(this_ + 0x16c), (u8)(dir + 1));
                }
                *(f32*)(this_ + 0x3c) = lbl_8046C180[dir][0];
                *(f32*)(this_ + 0x40) = lbl_8046C180[dir][1];
                *(f32*)(this_ + 0x44) = lbl_8046C180[dir][2];
                {
                    s32 k = *(u32*)(this_ + 0x90) & 3;
                    if (k == 3) {
                        ((JGeometry::TVec3f*)(this_ + 0x3c))->scale(0.4f);
                    } else if (k != 0) {
                        ((JGeometry::TVec3f*)(this_ + 0x3c))->scale(0.7f);
                    }
                }
                if (this_[0x24d] == 1) {
                    this_[0x24d] = 0;
                } else {
                    ((JGeometry::TVec3f*)(this_ + 0x230))->set(*(JGeometry::TVec3f*)(this_ + 0xc));
                }
                Actor_PlaySound(this_, 0x30004, 0);
            }
        } else if ((flags >> 7) & 1) {
            if (PSVECDistance((Vec*)(this_ + 0xc), (Vec*)(this_ + 0x24)) > 1.0f) {
                s32 c2 = *(s32*)(this_ + 0x240);
                if (c2 == 0) {
                    *(f32*)(this_ + 0x3c) = 0.0f;
                    *(f32*)(this_ + 0x40) = 0.0f;
                    *(f32*)(this_ + 0x44) = 0.0f;
                    if (*(f32*)(this_ + 0xc) > *(f32*)(this_ + 0x24)) {
                        *(f32*)(this_ + 0x3c) = -0.5f;
                    } else if (*(f32*)(this_ + 0xc) < *(f32*)(this_ + 0x24)) {
                        *(f32*)(this_ + 0x3c) = 0.5f;
                    } else if (*(f32*)(this_ + 0x10) > *(f32*)(this_ + 0x28)) {
                        *(f32*)(this_ + 0x40) = -0.5f;
                    } else if (*(f32*)(this_ + 0x10) < *(f32*)(this_ + 0x28)) {
                        *(f32*)(this_ + 0x40) = 0.5f;
                    }
                    ((JGeometry::TVec3f*)(this_ + 0x230))->set(*(JGeometry::TVec3f*)(this_ + 0xc));
                    Actor_PlaySound(this_, 0x30004, 0);
                } else {
                    *(s32*)(this_ + 0x240) = c2 - 1;
                }
            }
        }
    } else {
        if (!yasiKeepMove(this_, thr)) {
            *(s32*)(this_ + 0x23c) = 8;
            this_[0x24d] = 1;
        }
    }
}

extern "C" s16 getMapCellType(float*, s32);
extern "C" int fn_8028D470(Actor* this_, int a, float* b) {
    if ((s32)(u16)getMapCellType(b, a) == 0xd) {
        return 0;
    }
    return this_->Actor::v17(a, b);
}

extern "C" Vec lbl_8046C150[];
extern "C" void* GetAreaManager(void);
extern "C" u8 AreaManager_GetActorFlag(void* a, void* b);
extern "C" u8 Actor_ApplySavedPush(f32* this_, int a, void* c) {
    u8 r = AreaManager_GetActorFlag(GetAreaManager(), c);
    if (r == 0) {
        return 0;
    }
    s32 off = (u8)(r - 1);
    Vec v;
    v.x = 16.0f * ((f32)(a + 1) * lbl_8046C150[off].x);
    v.y = 16.0f * ((f32)(a + 1) * lbl_8046C150[off].y);
    v.z = 0.0f;
    JMathInlineVEC::PSVECAdd((Vec*)this_, &v, (Vec*)this_);
    return 1;
}

extern "C" int __float_epsilon[];
extern "C" const f32 lbl_80540504;
extern "C" const f32 lbl_80540514;
extern "C" const f32 lbl_80540518;
extern "C" const f32 lbl_8054051C;
extern "C" const f32 lbl_80540520;
extern "C" const f32 lbl_8054054C;
extern "C" const f32 lbl_80540550;
extern "C" const f32 lbl_80540554;
extern "C" const f32 lbl_80540558;
extern "C" const f32 lbl_8054055C;
extern "C" const f32 lbl_80540560;
extern "C" const f32 lbl_80540564;
extern "C" const f32 lbl_80540568;
extern "C" const char lbl_8046C120[];

extern "C" u8 Yasi_CheckPlayerClearance(u8* p, u8 idx);
extern "C" void Wave_ReplaceTile(void* sys, const void* pos, s32 room, u32 id, s32 c, u8 idx);
extern "C" void Actor_PlaySound(void* p, u32 a, s32 b);
extern "C" void fn_8028D5D0(u8* actor) {
    // Initialize Yasi bounds and placement, snapping the moving variant to the tile center.
    JGeometry::TVec3<f32> probePos;
    JGeometry::TVec3<f32> savedVelocity;
    s32 sizeIndex;
    s32 coord;
    actor[0x244] = 0;
    sizeIndex = ((Actor*)actor)->field_90 & 3;
    if (sizeIndex == 0) {
        coord = (s32)*(f32*)(actor + 0x0C);
        *(f32*)(actor + 0x0C) = (f32)(coord / 16 * 16 + 8);
        coord = (s32)*(f32*)(actor + 0x10);
        *(f32*)(actor + 0x10) = (f32)(coord / 16 * 16 + 8);
        const f32* initialVelocity = (const f32*)(lbl_8046C120 + ((((Actor*)actor)->field_90 >> 2) & 3)*12);
        ((JGeometry::TVec3<f32>*)(actor + 0x3c))->set(*(const JGeometry::TVec3<f32>*)initialVelocity);
        probePos = *(JGeometry::TVec3<f32>*)(actor + 0x3c);
        probePos.normalize();
        probePos.scale(lbl_80540520, probePos);
        probePos += *(JGeometry::TVec3<f32>*)(actor + 0x0C);
        if ((u16)getMapCellType(&probePos.x, *(s32*)(actor + 4)) == 0x50) {
            ((JGeometry::TVec3<f32>*)(actor + 0x3c))->normalize();
            ((JGeometry::TVec3<f32>*)(actor + 0x3c))->scale(lbl_80540500, *(JGeometry::TVec3<f32>*)(actor + 0x3c));
        }
    } else {
        if (((((Actor*)actor)->field_90 >> 9) & 1)==0) {
            if ((u8)Actor_ApplySavedPush((f32*)(actor + 0x0C), sizeIndex, *(void**)(actor + 0x16c))) {
                actor[0x244] = 1;
                ((Actor*)actor)->v10(0xff, 1);
            }
        }
        *(f32*)(actor + 0x3c) = lbl_80540504;
        *(f32*)(actor + 0x40) = lbl_80540504;
        *(f32*)(actor + 0x44) = lbl_80540504;
    }
    *(JGeometry::TVec3<f32>*)(actor + 0x230) = *(JGeometry::TVec3<f32>*)(actor + 0x0C);
    *(u32*)(actor + 0x248) = 0;
    actor[0x24c] = 1;

    if (((s32)((Actor*)actor)->field_90&3) == 0) {
        f32 boundsMax;
        f32 boundsMin;
        boundsMin = lbl_8054054C;
        boundsMax = lbl_80540550;
        *(f32*)(actor + 0x60) = boundsMin;
        *(f32*)(actor + 0x64) = boundsMin;
        *(f32*)(actor + 0x68) = boundsMax;
        *(f32*)(actor + 0x6c) = boundsMax;
        *(f32*)(actor + 0x80) = boundsMin;
        *(f32*)(actor + 0x84) = boundsMin;
        *(f32*)(actor + 0x88) = boundsMax;
        *(f32*)(actor + 0x8c) = boundsMax;
        *(s32*)(actor + 0x1a4) = 1;
        actor[0x24c] = 0;
    } else if (((s32)((Actor*)actor)->field_90&3) == 1) {
        f32 boundsMax;
        f32 boundsMin;
        boundsMin = lbl_80540554;
        boundsMax = lbl_80540558;
        *(f32*)(actor + 0x60) = boundsMin;
        *(f32*)(actor + 0x64) = boundsMin;
        *(f32*)(actor + 0x68) = boundsMax;
        *(f32*)(actor + 0x6c) = boundsMax;
        *(f32*)(actor + 0x80) = boundsMin;
        *(f32*)(actor + 0x84) = boundsMin;
        *(f32*)(actor + 0x88) = boundsMax;
        *(f32*)(actor + 0x8c) = boundsMax;
        *(s32*)(actor + 0x1a4) = 2;
    } else if (((s32)((Actor*)actor)->field_90&3) == 2) {
        f32 boundsMax;
        f32 boundsMin;
        boundsMin = lbl_8054055C;
        boundsMax = lbl_80540560;
        *(f32*)(actor + 0x60) = boundsMin;
        *(f32*)(actor + 0x64) = boundsMin;
        *(f32*)(actor + 0x68) = boundsMax;
        *(f32*)(actor + 0x6c) = boundsMax;
        *(f32*)(actor + 0x80) = boundsMin;
        *(f32*)(actor + 0x84) = boundsMin;
        *(f32*)(actor + 0x88) = boundsMax;
        *(f32*)(actor + 0x8c) = boundsMax;
        *(s32*)(actor + 0x1a4) = 3;
    } else if (((s32)((Actor*)actor)->field_90&3) == 3) {
        f32 boundsMax;
        f32 boundsMin;
        boundsMin = lbl_80540564;
        boundsMax = lbl_80540568;
        *(f32*)(actor + 0x60) = boundsMin;
        *(f32*)(actor + 0x64) = boundsMin;
        *(f32*)(actor + 0x68) = boundsMax;
        *(f32*)(actor + 0x6c) = boundsMax;
        *(f32*)(actor + 0x80) = boundsMin;
        *(f32*)(actor + 0x84) = boundsMin;
        *(f32*)(actor + 0x88) = boundsMax;
        *(f32*)(actor + 0x8c) = boundsMax;
        *(s32*)(actor + 0x1a4) = 4;
    }

    *(JGeometry::TVec3<f32>*)(actor + 0x18) = *(JGeometry::TVec3<f32>*)(actor + 0x0C);
    savedVelocity = *(JGeometry::TVec3<f32>*)(actor + 0x3c);
    if (!Yasi_CheckPlayerClearance(actor, (((Actor*)actor)->field_90 >> 2) & 3)) {
        actor[0x11c] = 0;
        return;
    }
    *(JGeometry::TVec3<f32>*)(actor + 0x18) = *(JGeometry::TVec3<f32>*)(actor + 0x0C);
    if (((s32)((Actor*)actor)->field_90&3) == 0) {
        ((JGeometry::TVec3<f32>*)(actor + 0x3c))->set(savedVelocity.x, savedVelocity.y, savedVelocity.z);
        u32 effectIndex = (((Actor*)actor)->field_90  >>  4) & 7;
        u8 direction = (((Actor*)actor)->field_90  >>  2) & 3;
        Wave_ReplaceTile(lbl_8053AC98, actor + 0xc, *(u32*)(actor + 4), (u16)(effectIndex + 0x21), 0, direction);
        Actor_PlaySound(actor, 0x30004, 0);
    }
    *(s32*)(actor + 0x23c) = 0;
    *(s32*)(actor + 0x240) = 0;
    *(s32*)(actor + 0xb8) = 2;
    actor[0x24d] = 0;
    actor[0x24e] = 0;
    if ((((Actor*)actor)->field_90&3) != 0) {
        actor[0x24e] = (((Actor*)actor)->field_90  >>  10) & 1;
    }
}

extern "C" char lbl_804D0168[];
extern "C" void __ct__17JASGenericMemPoolFv(void*);
extern "C" void __register_global_object(void*, void (*)(void*), void*);
extern "C" char memPool___58JASPoolAllocObject_MultiThreaded_Q28JASTrack11TChannelMgr[];
extern "C" void __dt__50JASMemPool_MultiThreaded_Q28JASTrack11TChannelMgrFv(void*);
extern "C" char __init__memPool___58JASPoolAllocObject_MultiThreaded_Q28JASTrack11TChannelMgr;
extern "C" char memPool___43JASPoolAllocObject_MultiThreaded_8JASTrack[];
extern "C" void __dt__35JASMemPool_MultiThreaded_8JASTrackFv(void*);
extern "C" char __init__memPool___43JASPoolAllocObject_MultiThreaded_8JASTrack;
extern "C" char memPool___46JASPoolAllocObject_MultiThreaded_10JASChannel[];
extern "C" void __dt__38JASMemPool_MultiThreaded_10JASChannelFv(void*);
extern "C" char __init__memPool___46JASPoolAllocObject_MultiThreaded_10JASChannel;
extern "C" char memPool___37JASPoolAllocObject_15JASPoolObj3_FSA[];
extern "C" void __dt__29JASMemPool_15JASPoolObj3_FSAFv(void*);
extern "C" char __init__memPool___37JASPoolAllocObject_15JASPoolObj3_FSA;
extern "C" char memPool___37JASPoolAllocObject_15JASPoolObj4_FSA[];
extern "C" void __dt__29JASMemPool_15JASPoolObj4_FSAFv(void*);
extern "C" char __init__memPool___37JASPoolAllocObject_15JASPoolObj4_FSA;
extern "C" char memPool___30JASPoolAllocObject_9JAIStream[];
extern "C" void __dt__22JASMemPool_9JAIStreamFv(void*);
extern "C" char __init__memPool___30JASPoolAllocObject_9JAIStream;
extern "C" char memPool___35JASPoolAllocObject_13JAISoundChild[];
extern "C" void __dt__27JASMemPool_13JAISoundChildFv(void*);
extern "C" char __init__memPool___35JASPoolAllocObject_13JAISoundChild;
extern "C" char memPool___27JASPoolAllocObject_6JAISeq[];
extern "C" void __dt__19JASMemPool_6JAISeqFv(void*);
extern "C" char __init__memPool___27JASPoolAllocObject_6JAISeq;
extern "C" char memPool___26JASPoolAllocObject_5JAISe[];
extern "C" void __dt__18JASMemPool_5JAISeFv(void*);
extern "C" char __init__memPool___26JASPoolAllocObject_5JAISe;
#include "JSystem/JAudio/JASFakeMatchFSA.h"

