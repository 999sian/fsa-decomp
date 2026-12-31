// TU 0x802e7db4-0x802e8dfc (actor MJGR).
// Function bodies from EverydaySimpleDev/FSA-Decomp (CC0), commit 09725c3.
#include "Game/esd/types.h"
#include "JSystem/JGeometry/Box.h"
#include <math.h>

extern const f32 lbl_80541268;

static inline f64 sqrtStep(f64 tmpd, f32 mag) {
    return tmpd * 0.5 * (3.0 - mag * (tmpd * tmpd));
}
static inline f32 dolsqrtfull(f32 mag) {
    if (mag > lbl_80541268) {
        f64 tmpd = __frsqrte(mag);
        tmpd = sqrtStep(tmpd, mag);
        tmpd = sqrtStep(tmpd, mag);
        tmpd = sqrtStep(tmpd, mag);
        return mag * tmpd;
    } else if (mag < 0.0) {
        return NAN;
    } else if (fpclassify(mag) == 1) {
        return NAN;
    } else {
        return mag;
    }
}

// ---- EmptyHook_802E7DB4.cpp ----
// EmptyHook_802E7DB4 - actor @lbl_804A9FB0: empty no-op override (0x4, leaf, no extab needed)
extern "C" {

void EmptyHook_802E7DB4(void) {}

}

extern "C" void* GetAreaManager(void);

// ---- Mjgr_TryUnlockWithKey: look for an opened key block (KEY0) overlapping us ----
extern "C" void* GetActorPool(void);
extern "C" s32 ActorPool_FindNextOfType(void* mgr, u32 id, s32 start);
extern "C" char* ActorPool_GetByHandle(void* mgr, s32 id);
extern "C" void* ReleaseEmitter(void* handle);
extern "C" void* SpawnParticleEffect(u32 room, JGeometry::TVec3<f32>* pos, s32 kind, s32 a, s32 b, s32 c, s32 d, s32 e, f32 scale);
extern "C" void Actor_PlaySound(void* p, u32 se, s32 b);
extern "C" void Key0_RegisterUsed(char* p);
extern "C" void Actor_SetClearFlag(char* p);
extern const f32 lbl_80541260;
extern const f32 lbl_80541264;
extern const f32 lbl_8054126C;

// near-match (98.6%): search id copy and float regs in the overlap test differ
#pragma opt_propagation off
// MJGR: looks for a KEY0 actor in state 6 on the same plane whose hitbox overlaps ours.
// If one is found, kills our emitters, plays the unlock effects and sound, uses up the key
// and sets our clear flag; returns 1 then, 0 if no key overlaps.
extern "C" u8 Mjgr_TryUnlockWithKey(char* self) {
    char* key;
    s32 found;
    s32 handle = -1;
    JGeometry::TVec2<f32> origin(*(f32*)(self + 0xc), *(f32*)(self + 0x10));
    JGeometry::TBox2<f32>* hitbox = (JGeometry::TBox2<f32>*)(self + 0x60);
    hitbox->set(lbl_80541260, lbl_80541260, lbl_80541264, lbl_80541264);
    JGeometry::TBox2<f32> myBox(*hitbox);
    myBox.addPos(origin);
    JGeometry::TVec3<f32> keyPos;
    while (true) {
        found = ActorPool_FindNextOfType(GetActorPool(), 'KEY0', handle);
        handle = found;
        if (found < 0) {
            return 0;
        }
        key = ActorPool_GetByHandle(GetActorPool(), found);
        if (key == 0 || *(s32*)(key + 0x280) != 6) {
            continue;
        }
        keyPos = *(JGeometry::TVec3<f32>*)(key + 0xc);
        if (keyPos.z != lbl_80541268) {
            continue;
        }
        // Intersect the key's hitbox with ours.
        f32 x0, y0, x1, y1, px, py;
        x0 = *(f32*)(key + 0x60);
        y0 = *(f32*)(key + 0x64);
        x1 = *(f32*)(key + 0x68);
        y1 = *(f32*)(key + 0x6c);
        px = keyPos.x;
        py = keyPos.y;
        x0 += px;
        x1 += px;
        y0 += py;
        y1 += py;
        if (x0 <= myBox.i.x) x0 = myBox.i.x;
        if (y0 <= myBox.i.y) y0 = myBox.i.y;
        if (x1 >= myBox.f.x) x1 = myBox.f.x;
        if (y1 >= myBox.f.y) y1 = myBox.f.y;
        bool overlap = false;
        if (x1 >= x0 && y1 >= y0) overlap = true;
        if (overlap) break;
    }
    *(s32*)(self + 0x244) = 1;
    *(s32*)(self + 0x24c) = 20;
    JGeometry::TVec3<f32> effectPos(keyPos);
    if (*(void**)(self + 0x230) != 0) {
        ReleaseEmitter(*(void**)(self + 0x230));
    }
    if (*(void**)(self + 0x234) != 0) {
        ReleaseEmitter(*(void**)(self + 0x234));
    }
    if (*(void**)(self + 0x238) != 0) {
        ReleaseEmitter(*(void**)(self + 0x238));
    }
    if (*(void**)(self + 0x23c) != 0) {
        ReleaseEmitter(*(void**)(self + 0x23c));
    }
    if (*(void**)(self + 0x240) != 0) {
        ReleaseEmitter(*(void**)(self + 0x240));
    }
    *(s32*)(self + 0x230) = 0;
    *(s32*)(self + 0x234) = 0;
    *(s32*)(self + 0x238) = 0;
    *(s32*)(self + 0x23c) = 0;
    *(s32*)(self + 0x240) = 0;
    SpawnParticleEffect(*(u32*)(self + 0x4), &effectPos, 0x85, 0, 0, 0, 0, 1, lbl_8054126C);
    SpawnParticleEffect(*(u32*)(self + 0x4), &effectPos, 0x86, 0, 0, 0, 0, 1, lbl_8054126C);
    SpawnParticleEffect(*(u32*)(self + 0x4), &effectPos, 0x87, 0, 0, 0, 0, 1, lbl_8054126C);
    Actor_PlaySound(self, 0x30069, 0);
    Key0_RegisterUsed(key);
    *(u8*)(key + 0x11c) = 0; // deactivate the key
    Actor_SetClearFlag(self);
    return 1;
}
#pragma opt_propagation reset
// ---- Mjgr_UpdateKeySparkles: point sparkle effects at the nearest opened key block ----
extern "C" void UpdateEmitterPosition(void* h, JGeometry::TVec3<f32>* pos, s32 a, s32 b, s32 c);
extern "C" JGeometry::TVec3<f32>* GetPlayerPos(s32 holder);
extern const f32 lbl_80541288;

// Finds the nearest opened key block (KEY0) and keeps three sparkle effects running: one on
// the key (or on whoever carries it) and two on us, all fading in as the key gets closer
// (full at 0, invisible at 64 units or more).
extern "C" void Mjgr_UpdateKeySparkles(char* self) {
    s32 handle;
    s32 nearest;
    s32 nearestDist;
    nearest = -1;
    nearestDist = -1;
    handle = -1;
    JGeometry::TVec3<f32> pos;
    while (true) {
        handle = ActorPool_FindNextOfType(GetActorPool(), 'KEY0', handle);
        if (handle < 0) {
            break;
        }
        char* key = ActorPool_GetByHandle(GetActorPool(), handle);
        if (key == 0 || *(s32*)(key + 0x280) != 6 || *(s32*)(key + 0x240) == 0) {
            continue;
        }
        pos = *(JGeometry::TVec3<f32>*)(key + 0xc);
        f32 dx = pos.x - *(f32*)(self + 0xc);
        f32 dy = pos.y - *(f32*)(self + 0x10);
        s32 dist = dolsqrtfull(dx * dx + dy * dy);
        if (dist > 0x40) {
            dist = 0x40;
        }
        if (nearestDist < 0) {
            nearestDist = dist;
            nearest = handle;
        } else if (dist < nearestDist) {
            nearestDist = dist;
            nearest = handle;
        }
    }
    if (nearest < 0) {
        return;
    }
    char* key = ActorPool_GetByHandle(GetActorPool(), nearest);
    s32 alpha = (0x40 - nearestDist) * 4;
    pos = *(JGeometry::TVec3<f32>*)(key + 0xc);
    if (*(void**)(self + 0x238) == 0) {
        *(void**)(self + 0x238) = SpawnParticleEffect(*(u32*)(self + 0x4), &pos, 0x314, 0, 2, 0, 0, 1, lbl_8054126C);
    }
    if (*(void**)(self + 0x23c) == 0) {
        *(void**)(self + 0x23c) = SpawnParticleEffect(*(u32*)(self + 0x4), (JGeometry::TVec3<f32>*)(self + 0xc), 0x312, 0, 0, 0, 0, 1, lbl_8054126C);
    }
    if (*(void**)(self + 0x240) == 0) {
        *(void**)(self + 0x240) = SpawnParticleEffect(*(u32*)(self + 0x4), (JGeometry::TVec3<f32>*)(self + 0xc), 0x313, 0, 0, 0, 0, 1, lbl_8054126C);
    }
    if (*(void**)(self + 0x238) != 0) {
        if (*(u8*)(key + 0xc4) != 0) {
            // The key is being carried: follow its holder.
            JGeometry::TVec3<f32>* holderPos = GetPlayerPos(*(s32*)(key + 0xc8));
            pos.x = holderPos->x;
            pos.y = holderPos->y;
            pos.z = holderPos->z;
            UpdateEmitterPosition(*(void**)(self + 0x238), &pos, -1, 3, 1);
        } else {
            pos.z += lbl_80541288;
            UpdateEmitterPosition(*(void**)(self + 0x238), &pos, 0, 0, 1);
        }
        *(u8*)(*(char**)(self + 0x238) + 0xbb) = alpha;
    }
    if (*(void**)(self + 0x23c) != 0) {
        *(u8*)(*(char**)(self + 0x23c) + 0xbb) = alpha;
    }
    if (*(void**)(self + 0x240) != 0) {
        *(u8*)(*(char**)(self + 0x240) + 0xbb) = alpha;
    }
}

// ---- fn_802E83DC: MJGR update ----
extern "C" s32 FindPlayerInBox(JGeometry::TBox2<f32>* box, u32 room, s32 a, f32 f);
extern "C" void fn_80134DE4(void* game, s32 code, s32 param);
extern "C" u8 fn_802D46D8(void* cfg, s32 a, s32 b, s32 c);
extern "C" void Hud_ShowMessage(void* mgr, s32 a, s32 b, s32 c);
extern "C" u8 Player_CheckAreaByIndex(s32 idx, JGeometry::TBox2<f32>* box, u32 room, f32 f, s32 a);
extern "C" u32 GetPlayerCarriedType(s32 idx);
extern "C" s32 GetPlayerCarriedHandle(s32 idx);
extern "C" void fn_8023EE28(s32 idx);
extern "C" s32 Actor_CreateByID(void* mgr, u32 id, s32 room, void* pos, u32 param, s32 a, s32 b);
extern "C" void Actor_PlayJingle(void* self, u32 id);
extern void* gGameContext;
extern void* gHud;
extern const u32 lbl_8046F270[];
extern const f32 lbl_8054128C;
extern const f32 lbl_80541290;
extern const f32 lbl_80541294;
extern const f32 lbl_80541298;
extern const f32 lbl_8054129C;
extern const f32 lbl_805412A0;

struct MjV2 { u32 x, y; };

static inline void mjgrKill(char* p, s32 off) {
    char* h = *(char**)(p + off);
    if (h != 0) {
        *(u32*)(h + 0xf4) |= 1;
        *(s32*)(h + 0x24) = 1;
        *(char**)(p + off) = 0;
    }
}

// near-match (~97%): callee-saved GPR assignment and box copy scheduling differ
#pragma opt_propagation off
extern "C" void fn_802E83DC(char* p) {
    u32 param;
    s32 room;
    char* key;
    s32 i;
    switch (*(s32*)(p + 0x244)) {
    case 0: {
        ((JGeometry::TBox2<f32>*)(p + 0x80))->set(lbl_8054128C, lbl_8054128C, lbl_80541290, lbl_80541290);
        JGeometry::TBox2<f32> b;
        JGeometry::TVec3<f32> kp;
        JGeometry::TVec3<f32> pos;
        u32* bd = (u32*)&b;
        u32* sd = (u32*)(p + 0x80);
        u32 c, a;
        a = sd[0]; c = sd[1]; bd[0] = a; bd[1] = c;
        u32 e, d;
        d = sd[2]; e = sd[3]; bd[2] = d; bd[3] = e;
        f32 px = *(f32*)(p + 0xc);
        f32 py = *(f32*)(p + 0x10);
        b.addPos(px, py);
        ((JGeometry::TBox2<f32>*)(p + 0x60))->set(lbl_80541294, lbl_80541294, lbl_80541298, lbl_80541298);
        b.set(*(JGeometry::TBox2<f32>*)(p + 0x60));
        b.addPos(px, py);
        *(s32*)(p + 0x250) = FindPlayerInBox(&b, *(u32*)(p + 0x4), 0, lbl_80541268);
        if (*(s32*)(p + 0x250) >= 0) {
            if (*(void**)(p + 0x234) == 0) {
                pos.set(*(f32*)(p + 0xc), *(f32*)(p + 0x10), *(f32*)(p + 0x14));
                *(void**)(p + 0x234) = SpawnParticleEffect(*(u32*)(p + 0x4), &pos, 0x2a7, 1, 0, 0, 0, 1, lbl_8054126C);
                fn_80134DE4(gGameContext, 9, 0);
                if (*(s32*)((char*)GetAreaManager() + 0x4) == 1 && *(s32*)((char*)GetAreaManager() + 0x8) == 1
                    && !fn_802D46D8(GetAreaManager(), *(s32*)(p + 0x250), 0x24e, 0)) {
                    Hud_ShowMessage(gHud, 0x24e, *(s32*)(p + 0x250), 0);
                    fn_802D46D8(GetAreaManager(), *(s32*)(p + 0x250), 0x24e, 1);
                }
            }
            Actor_PlaySound(p, 0x30050, 0);
        } else {
            if (*(void**)(p + 0x230) != 0) {
                ReleaseEmitter(*(void**)(p + 0x230));
                *(void**)(p + 0x230) = 0;
            }
            if (*(void**)(p + 0x234) != 0) {
                ReleaseEmitter(*(void**)(p + 0x234));
                *(void**)(p + 0x234) = 0;
            }
        }
        Mjgr_TryUnlockWithKey(p);
        if (*(s32*)(p + 0x244) != 1) {
            ((JGeometry::TBox2<f32>*)(p + 0x60))->set(lbl_80541260, lbl_8054129C, lbl_80541264, lbl_805412A0);
            b.set(*(JGeometry::TBox2<f32>*)(p + 0x60));
            b.addPos(px, py);
            for (i = 0; i < 4; i++) {
                if (Player_CheckAreaByIndex(i, &b, *(u32*)(p + 0x4), lbl_80541268, 0) == 1 && GetPlayerCarriedType(i) == 'KEY0') {
                    key = ActorPool_GetByHandle(GetActorPool(), GetPlayerCarriedHandle(i));
                    if (key != 0 && *(s32*)(key + 0x280) == 6) {
                        kp = *(JGeometry::TVec3<f32>*)(key + 0xc);
                        *(s32*)(p + 0x244) = 1;
                        *(s32*)(p + 0x24c) = 20;
                        room = *(s32*)(p + 0x4);
                        if (room >= 8) {
                            Actor_CreateByID(GetActorPool(), 'KMRI', room, &kp, 0, -1, -1);
                        } else {
                            JGeometry::TVec3<f32> fx(kp);
                            if (*(void**)(p + 0x230) != 0) {
                                ReleaseEmitter(*(void**)(p + 0x230));
                            }
                            if (*(void**)(p + 0x234) != 0) {
                                ReleaseEmitter(*(void**)(p + 0x234));
                            }
                            if (*(void**)(p + 0x238) != 0) {
                                ReleaseEmitter(*(void**)(p + 0x238));
                            }
                            if (*(void**)(p + 0x23c) != 0) {
                                ReleaseEmitter(*(void**)(p + 0x23c));
                            }
                            if (*(void**)(p + 0x240) != 0) {
                                ReleaseEmitter(*(void**)(p + 0x240));
                            }
                            *(s32*)(p + 0x230) = 0;
                            *(s32*)(p + 0x234) = 0;
                            *(s32*)(p + 0x238) = 0;
                            *(s32*)(p + 0x23c) = 0;
                            *(s32*)(p + 0x240) = 0;
                            SpawnParticleEffect(*(u32*)(p + 0x4), &fx, 0x85, 0, 0, 0, 0, 1, lbl_8054126C);
                            SpawnParticleEffect(*(u32*)(p + 0x4), &fx, 0x86, 0, 0, 0, 0, 1, lbl_8054126C);
                            SpawnParticleEffect(*(u32*)(p + 0x4), &fx, 0x87, 0, 0, 0, 0, 1, lbl_8054126C);
                            Actor_PlaySound(p, 0x30069, 0);
                        }
                        Key0_RegisterUsed(key);
                        fn_8023EE28(i);
                        Actor_SetClearFlag(p);
                        break;
                    }
                }
            }
        }
        Mjgr_UpdateKeySparkles(p);
        break;
    }
    case 1:
        if (*(s32*)(p + 0x24c) == 0) {
            *(s32*)(p + 0x24c) = 2;
            Actor_PlaySound(p, 0x3004f, 0);
            *(s32*)(p + 0x244) = 2;
        } else {
            (*(s32*)(p + 0x24c))--;
        }
        break;
    case 2:
        (*(s32*)(p + 0x24c))--;
        if (*(s32*)(p + 0x24c) == 0) {
            param = (*(u32*)(p + 0x90) & ~0xff) | lbl_8046F270[*(s32*)(p + 0x248)];
            Actor_CreateByID(GetActorPool(), 'CIRC', *(s32*)(p + 0x4), p + 0xc, param, -1, -1);
            *(s32*)(p + 0x244) = 3;
            *(s32*)(p + 0x24c) = 60;
        }
        break;
    case 3:
        (*(s32*)(p + 0x24c))--;
        if (*(s32*)(p + 0x24c) == 0) {
            Actor_PlayJingle(p, 3);
            mjgrKill(p, 0x230);
            mjgrKill(p, 0x234);
            mjgrKill(p, 0x238);
            mjgrKill(p, 0x23c);
            mjgrKill(p, 0x240);
            *(u8*)(p + 0x11c) = 0;
        }
        break;
    }
}
#pragma opt_propagation reset
// ---- fn_802E8A64_dtor.cpp ----
extern "C" void __dt__5ActorFv(void* this_, int flag);
extern "C" void __dl__FPv(void* this_);
extern void* lbl_804A9FB0[];

extern "C" void* fn_802E8A64(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        char* p = (char*)this_;
        *(void**)p = lbl_804A9FB0;
        if (*(void**)(p + 0x230) != 0) {
            ReleaseEmitter(*(void**)(p + 0x230));
        }
        if (*(void**)(p + 0x234) != 0) {
            ReleaseEmitter(*(void**)(p + 0x234));
        }
        if (*(void**)(p + 0x238) != 0) {
            ReleaseEmitter(*(void**)(p + 0x238));
        }
        if (*(void**)(p + 0x23c) != 0) {
            ReleaseEmitter(*(void**)(p + 0x23c));
        }
        if (*(void**)(p + 0x240) != 0) {
            ReleaseEmitter(*(void**)(p + 0x240));
        }
        __dt__5ActorFv(this_, 0);
        if (freeFlag > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

// fn_802E8B18 - MJGR: setParams().
extern "C" u8 AreaManager_IsActorClearFlagSet(void* rec, u32 id);
extern "C" void fn_802E8B18(char* p) {
    *(u32*)(p + 0x248) = *(u32*)(p + 0x90) & 7;
    *(s32*)(p + 0x24c) = 0;
    *(s32*)(p + 0x264) = 0;
    *(s32*)(p + 0x254) = 0;
    *(s32*)(p + 0x268) = 0;
    *(s32*)(p + 0x258) = 0;
    *(s32*)(p + 0x26c) = 0;
    *(s32*)(p + 0x25c) = 0;
    *(s32*)(p + 0x270) = 0;
    *(s32*)(p + 0x260) = 0;
    *(s32*)(p + 0x230) = 0;
    *(s32*)(p + 0x234) = 0;
    *(s32*)(p + 0x238) = 0;
    *(s32*)(p + 0x23c) = 0;
    *(s32*)(p + 0x240) = 0;
    if (!AreaManager_IsActorClearFlagSet(GetAreaManager(), *(u32*)(p + 0x16c))) {
        *(s32*)(p + 0x244) = 0;
    } else if (*(s32*)(p + 0x248) == 0 || *(s32*)(p + 0x248) == 3) {
        *(s32*)(p + 0x244) = 1;
        *(s32*)(p + 0x24c) = 20;
    } else {
        *(u8*)(p + 0x11c) = 0;
    }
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
