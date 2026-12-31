

#include "types.h"

extern "C" void* GetParticleSystem(void);
extern "C" void forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(void* mgr, void* em);
extern "C" void __dt__5ActorFv(void* this_, int how);
extern "C" void __dl__FPv(void* this_);
extern "C" char lbl_804AE338[];

extern "C" void fn_8036E544(void* this_) {
    char* p = (char*)this_;
    int i = 0;
    do {
        if (*(void**)(p + 0x258)) {
            void* base = GetParticleSystem();
            void* mgr = *(void**)((char*)base + 0xc);
            forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(mgr, *(void**)(p + 0x258));
            *(void**)(p + 0x258) = 0;
        }
        i++;
        p += 4;
    } while (i < 0x14);
    if (*(void**)((char*)this_ + 0x2a8)) {
        void* base = GetParticleSystem();
        void* mgr = *(void**)((char*)base + 0xc);
        forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(mgr, *(void**)((char*)this_ + 0x2a8));
        *(void**)((char*)this_ + 0x2a8) = 0;
    }
}

extern "C" void fn_8036E5E4(void) {
}

#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JGeometry/Box.h"
#include "JSystem/JUtility/JUTVideo.h"
extern "C" void* SpawnParticleEffect(s32 room, void* p, f32 scale, s32 id, s32 a, s32 b, s32 c, s32 d, s32 e);
extern "C" s32 RandomInt(s32 n);
extern "C" void* GetActorPool(void);
struct EndActorList {
    u32 field_00[2];
    char* actors[1024];
    s32 count;
};
static inline s32 endActorCount() {
    EndActorList* pool = (EndActorList*)GetActorPool();
    return pool->count;
}
extern "C" void SetPlayerPoseAtPosition(s32 i, void* pos, s32 a, s32 b, s32 c, s32 d, s32 e);
extern "C" u8* sManager__8JUTVideo;
extern "C" const u16 lbl_80474EC0[];
extern "C" const f32 lbl_80542D58;
extern u8 lbl_8050C700[0x40];

static inline void spawnBubble(char* p, const s32& slot, JGeometry::TVec3f& pos, s32 id) {
    void* em = SpawnParticleEffect(0, &pos, lbl_80542D58, id, 0, 0, 0, 0, 1);
    char* e = p + slot * 4;
    *(void**)(e + 0x258) = em;
    if (*(void**)(e + 0x258)) {
        *(u32*)(*(char**)(e + 0x258) + 0xf4) |= 0x40;
    }
}

static inline bool canDeleteEmitter(char* em) {
    bool del = false;
    if (*(u32*)(em + 0xf4) & 8) {
        if (*(s32*)(em + 0xd0) + *(s32*)(em + 0xdc) == 0) del = true;
    }
    return del;
}

static inline void killEmitter(void** slot) {
    forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(*(void**)((char*)GetParticleSystem() + 0xc), *slot);
    *slot = 0;
}

struct BubbleArea {
    f32 x0, y0, x1, y1;
};

static inline bool inArea(const BubbleArea& area, const JGeometry::TVec3f& v) {
    bool inside = false;
    if (v.x >= area.x0 && v.y >= area.y0 && v.x < area.x1 && v.y < area.y1) inside = true;
    return inside;
}

static inline bool inArea(const BubbleArea& area, f32 x, f32 y) {
    bool inside = false;
    if (x >= area.x0 && y >= area.y0 && x < area.x1 && y < area.y1) inside = true;
    return inside;
}

static inline bool inArea(const JGeometry::TBox2f& area, const JGeometry::TVec3f& v) {
    bool inside = false;
    if (v.x >= area.i.x && v.y >= area.i.y && v.x < area.f.x && v.y < area.f.y) inside = true;
    return inside;
}

static inline bool spawnTriple(char* p, JGeometry::TVec3f pos) {
    s32* out;
    char* q;
    s32 slots[3];
    s32 i;
    s32 n;
    slots[0] = slots[1] = slots[2] = 0;
    n = 0;
    out = slots;
    for (i = 0, q = p; i < 20; q += 4, i++) {
        if (*(void**)(q + 0x258) == 0) {
            n++;
            *out++ = i;
            if (n == 3) break;
        }
    }
    if (n != 3) return false;
    spawnBubble(p, slots[0], pos, 0x569);
    spawnBubble(p, slots[1], pos, 0x56a);
    spawnBubble(p, slots[2], pos, 0x56b);
    return true;
}

static inline bool spawnPair(char* p, JGeometry::TVec3f pos, s32 kind) {
    s32* out;
    char* q;
    s32 slots[2];
    s32 i;
    s32 n;
    slots[0] = slots[1] = 0;
    n = 0;
    out = slots;
    for (i = 0, q = p; i < 20; q += 4, i++) {
        if (*(void**)(q + 0x258) == 0) {
            n++;
            *out++ = i;
            if (n == 2) break;
        }
    }
    if (n != 2) return false;
    spawnBubble(p, slots[0], pos, 0x56c);
    spawnBubble(p, slots[1], pos, lbl_80474EC0[kind]);
    return true;
}

extern "C" const f32 lbl_80542D5C;
extern "C" const f32 lbl_80542D60;
extern "C" const f32 lbl_80542D64;
extern "C" const f32 lbl_80542D68;
extern "C" const f32 lbl_80542D6C;
extern "C" const f32 lbl_80542D70;
extern "C" const f32 lbl_80542D74;
extern "C" const f32 lbl_80542D78;
extern "C" const f32 lbl_80542D7C;
extern "C" const f32 lbl_80542D80;
extern "C" const f32 lbl_80542D84;
extern "C" const f32 lbl_80542D88;
extern "C" const f32 lbl_80542D8C;
extern "C" const f32 lbl_80542D90;
extern "C" const f32 lbl_80542D94;
extern "C" const f32 lbl_80542D98;
#pragma opt_common_subs off
extern "C" void fn_8036E5E8(void* this_) {
    char* q;
    s32 i;
    s32 count;
    char* p = (char*)this_;
    JGeometry::TVec3f pos;
    if (*(s32*)(p + 0x234)) {
        *(s32*)(p + 0x234) = *(s32*)(p + 0x234) - 1;
    }
    if (*(s32*)(p + 0x23c)) {
        *(s32*)(p + 0x23c) = *(s32*)(p + 0x23c) - 1;
    }
    if (*(s32*)(p + 0x2b0)) {
        *(s32*)(p + 0x2b0) = *(s32*)(p + 0x2b0) - 1;
    }
    *(JGeometry::TVec3f*)(*(char**)(p + 0x250) + 0xc) = *(JGeometry::TVec3f*)(p + 0xc);
    JGeometry::TVec3f center;
    int width = JUTVideo::getManager()->getFbWidth();
    center.z = lbl_80542D60;
    center.x = (f32)width * lbl_80542D5C;
    int height = JUTVideo::getManager()->getEfbHeight();
    center.y = (f32)height * lbl_80542D5C;
    count = 0;
    q = p;
    for (i = 0; i < 20; i++, q += 4) {
        char* em = *(char**)(q + 0x258);
        if (em) {
            count++;
            if (canDeleteEmitter(em)) {
                killEmitter((void**)(q + 0x258));
            }
        }
    }
    if (count >= *(s32*)(p + 0x2b4)) {
        *(s32*)(p + 0x2b4) = count;
    }
    switch (*(s32*)(p + 0x230)) {
    case 0: {
        ((JGeometry::TVec3f*)(p + 0xc))->add(*(JGeometry::TVec3f*)(p + 0x3c));
        if (*(s32*)(p + 0x23c) == 0) {
            *(s32*)(p + 0x23c) = *(s32*)(p + 0x240);
            *(s32*)(p + 0x244) = *(s32*)(p + 0x244) + 1;
            if (*(s32*)(p + 0x244) >= 8) {
                *(s32*)(p + 0x244) = 0;
            }
        }
        if (*(s32*)(p + 0x238) < 0) {
            s32 n = endActorCount();
            for (i = 0; i < n; i++) {
                char* a = ((EndActorList*)GetActorPool())->actors[i];
                if (a && *(s32*)(a + 0x1a0) == 'EETC' && *(s32*)(a + 0x234) == 4) {
                    s32 s = *(s32*)(a + 0x238);
                    if (s == 0x26 || (u32)(s - 0x27) <= 1 || s == 0x29) {
                        *(s32*)(p + 0x238) = i;
                        break;
                    }
                }
            }
        }
        s32 idx = *(s32*)(p + 0x238);
        if (idx >= 0) {
            char* a = ((char**)((char*)GetActorPool() + 8))[idx];
            if (*(f32*)(p + 0x10) - *(f32*)(a + 0x10) < lbl_80542D64) {
                *(s32*)(p + 0x230) = *(s32*)(p + 0x230) + 1;
                *(s32*)(p + 0x234) = 0x32;
                *(s32*)(p + 0x244) = 0;
            }
        }
        break;
    }
    case 1:
        if (*(s32*)(p + 0x234) == 0) {
            *(s32*)(p + 0x24c) = 0x10;
            *(s32*)(p + 0x244) = 0;
            *(s32*)(p + 0x230) = *(s32*)(p + 0x230) + 1;
            *(s32*)(p + 0x234) = 0x41;
            pos = center + JGeometry::TVec3f(lbl_80542D68, lbl_80542D6C, lbl_80542D60);
            spawnTriple(p, pos);
        }
        break;
    case 2:
    case 3:
        if (*(s32*)(p + 0x234) != 0) return;
        if (*(s32*)(p + 0x230) == 2) {
            *(s32*)(p + 0x234) = 0x41;
            pos = center + JGeometry::TVec3f(lbl_80542D70, lbl_80542D60, lbl_80542D60);
            spawnPair(p, pos, 1);
        } else {
            *(s32*)(p + 0x234) = 0x5a;
            pos = center + JGeometry::TVec3f(lbl_80542D74, lbl_80542D78, lbl_80542D60);
            spawnTriple(p, pos);
        }
        *(s32*)(p + 0x230) = *(s32*)(p + 0x230) + 1;
        break;
    case 4:
        if (*(s32*)(p + 0x234) != 0) return;
        *(s32*)(p + 0x230) = *(s32*)(p + 0x230) + 1;
        *(s32*)(p + 0x234) = 0x91;
        *(s32*)(p + 0x2b0) = 0;
    case 5: {
        char* e = *(char**)(p + 0x254);
        if (*(s32*)(e + 0x234) >= 0x4a49) {
            *(s32*)(*(char**)(p + 0x250) + 0x230) = 3;
            *(u8*)(e + 0x231) = 1;
            *(s32*)(p + 0x230) = *(s32*)(p + 0x230) + 1;
        }
    }
    case 6:
        if (*(s32*)(p + 0x2b0) == 0) {
            s32 r;
            do {
                r = RandomInt(4);
            } while (r == *(s32*)(p + 0x2ac));
            static s8 sAreasInit;
            if (!sAreasInit) {
                BubbleArea* areas = (BubbleArea*)lbl_8050C700;
                areas[0].x0 = lbl_80542D7C; areas[0].y0 = lbl_80542D7C; areas[0].x1 = lbl_80542D80; areas[0].y1 = lbl_80542D84;
                areas[1].x0 = lbl_80542D88; areas[1].y0 = lbl_80542D7C; areas[1].x1 = lbl_80542D8C; areas[1].y1 = lbl_80542D84;
                areas[2].x0 = lbl_80542D7C; areas[2].y0 = lbl_80542D90; areas[2].x1 = lbl_80542D80; areas[2].y1 = lbl_80542D94;
                areas[3].x0 = lbl_80542D98; areas[3].y0 = lbl_80542D90; areas[3].x1 = lbl_80542D8C; areas[3].y1 = lbl_80542D94;
                sAreasInit = 1;
            }
            JGeometry::TVec3f pt;
            BubbleArea area = ((BubbleArea*)lbl_8050C700)[r];
            struct Point {
                static inline bool pick(const BubbleArea& area, JGeometry::TVec3f& out) {
                    f32 y = (f32)RandomInt(0x1a2);
                    f32 x = (f32)RandomInt(0x242);
                    out.set(x, y, lbl_80542D60);
                    return out.x >= area.x0 && out.y >= area.y0 && out.x < area.x1 && out.y < area.y1;
                }
            };
            do {
            } while (!Point::pick(area, pt));
            s32 kind = RandomInt(8);
            bool ok;
            if (kind >= 5) {
                ok = spawnTriple(p, pt);
            } else {
                ok = spawnPair(p, pt, kind);
            }
            if (ok == true) {
                *(s32*)(p + 0x2b0) = RandomInt(6) + 30;
                *(s32*)(p + 0x2ac) = r;
            } else {
                *(s32*)(p + 0x2b0) = 0;
            }
        }
        break;
    }
    SetPlayerPoseAtPosition(0, p + 0xc, *(s32*)(p + 0x24c) + *(s32*)(p + 0x244), 0xff, -0x80, -0x80, 1);
}
#pragma opt_common_subs reset
extern "C" void SetPlayerPoseAtPosition(s32 i, void* pos, s32 a, s32 b, s32 c, s32 d, s32 e);
extern "C" void Players_TryHoldAll(void);
extern "C" void* GetActorPool(void);
extern "C" void* SpawnParticleEffect(s32 room, void* p, f32 scale, s32 id, s32 a, s32 b, s32 c, s32 d, s32 e);
#pragma opt_loop_invariants off
#pragma opt_common_subs off
#pragma opt_propagation on
static inline void getScreenCenter(JGeometry::TVec3f& out, const JGeometry::TVec3f& pos) {
    s32 col = pos.x / 512.0f;
    s32 row = pos.y / 384.0f;
    out.set(512.0f * col + 256.0f, 384.0f * row + 192.0f, 0.0f);
}
static inline void findActiveActor(void** slot, s32 id) {
    s32 n = *(s32*)((char*)GetActorPool() + 0x1008);
    for (s32 i = 0; i < n; i++) {
        char* a = *(char**)((char*)GetActorPool() + i * 4 + 8);
        if (a && *(s32*)(a + 0x1a0) == id && *(u8*)(a + 0x11c) == 1) {
            *slot = a;
            break;
        }
    }
}
static inline void findEndm(void** slot) {
    s32 i;
    s32 n = *(s32*)((char*)GetActorPool() + 0x1008);
    for (i = 0; i < n; i++) {
        char* a = *(char**)((char*)GetActorPool() + i * 4 + 8);
        if (a && *(s32*)(a + 0x1a0) == 'ENDM' && *(u8*)(a + 0x11c) == 1) {
            *slot = a;
            break;
        }
    }
}
extern "C" const f32 lbl_80542DBC;
// Init: clear the state, timers and the 20 bubble emitter slots, drift upward, pose player 0
// (others hidden), start the screen-centred effect, and find the 'EOWL' and 'ENDM' actors.
extern "C" void EndBubbles_Init(void* this_) {
    *(s32*)((char*)this_ + 0x230) = 0;  // state
    *(s32*)((char*)this_ + 0x234) = 0;  // timer
    *(s32*)((char*)this_ + 0x238) = -1;
    *(s32*)((char*)this_ + 0x23c) = 0;  // timer
    *(s32*)((char*)this_ + 0x240) = 0;
    *(s32*)((char*)this_ + 0x244) = 0;  // player animation frame
    *(s32*)((char*)this_ + 0x248) = 0;
    *(s32*)((char*)this_ + 0x24c) = 0;  // player animation base
    *(s32*)((char*)this_ + 0x2a8) = 0;  // screen effect emitter
    *(s32*)((char*)this_ + 0x2ac) = 0;
    *(s32*)((char*)this_ + 0x2b0) = 0;  // timer
    // bubble emitters [20]
    *(s32*)((char*)this_ + 0x258) = 0;
    *(s32*)((char*)this_ + 0x25c) = 0;
    *(s32*)((char*)this_ + 0x260) = 0;
    *(s32*)((char*)this_ + 0x264) = 0;
    *(s32*)((char*)this_ + 0x268) = 0;
    *(s32*)((char*)this_ + 0x26c) = 0;
    *(s32*)((char*)this_ + 0x270) = 0;
    *(s32*)((char*)this_ + 0x274) = 0;
    *(s32*)((char*)this_ + 0x278) = 0;
    *(s32*)((char*)this_ + 0x27c) = 0;
    *(s32*)((char*)this_ + 0x280) = 0;
    *(s32*)((char*)this_ + 0x284) = 0;
    *(s32*)((char*)this_ + 0x288) = 0;
    *(s32*)((char*)this_ + 0x28c) = 0;
    *(s32*)((char*)this_ + 0x290) = 0;
    *(s32*)((char*)this_ + 0x294) = 0;
    *(s32*)((char*)this_ + 0x298) = 0;
    *(s32*)((char*)this_ + 0x29c) = 0;
    *(s32*)((char*)this_ + 0x2a0) = 0;
    *(s32*)((char*)this_ + 0x2a4) = 0;
    *(s32*)((char*)this_ + 0x2b4) = 0;
    *(s32*)((char*)this_ + 0x254) = 0;  // 'ENDM' actor
    *(s32*)((char*)this_ + 0x250) = 0;  // 'EOWL' actor
    *(s32*)((char*)this_ + 0x230) = 0;
    // velocity
    *(f32*)((char*)this_ + 0x3c) = 0.0f;
    *(f32*)((char*)this_ + 0x40) = -0.35f;
    *(f32*)((char*)this_ + 0x44) = 0.0f;
    *(s32*)((char*)this_ + 0x24c) = 0x18;
    *(s32*)((char*)this_ + 0x240) = 10;
    *(s32*)((char*)this_ + 0x23c) = 10;
    *(s32*)((char*)this_ + 0x244) = 0;

    Players_TryHoldAll();
    SetPlayerPoseAtPosition(0, (char*)this_ + 0xc, *(s32*)((char*)this_ + 0x24c) + *(s32*)((char*)this_ + 0x244), 0xff, -0x80, -0x80, 1);
    for (s32 player = 1; player < 4; player++) {
        SetPlayerPoseAtPosition(player, (char*)this_ + 0xc, 0, 0, -0x80, -0x80, 1);
    }

    JGeometry::TVec3f screenCenter;
    getScreenCenter(screenCenter, *(JGeometry::TVec3f*)((char*)this_ + 0xc));
    *(void**)((char*)this_ + 0x2a8) = SpawnParticleEffect(*(s32*)((char*)this_ + 4), &screenCenter, 1.0f, 0x274, 0, 0, 0, 0, 1);

    findActiveActor((void**)((char*)this_ + 0x250), 'EOWL');
    findEndm((void**)((char*)this_ + 0x254));
}
#pragma opt_propagation reset
#pragma opt_common_subs reset
#pragma opt_loop_invariants reset
extern "C" void* fn_8036F880(void* this_, short how) {
    if (this_) {
        *(void**)this_ = lbl_804AE338;
        char* p = (char*)this_;
        int i = 0;
        do {
            if (*(void**)(p + 0x258)) {
                void* base = GetParticleSystem();
                void* mgr = *(void**)((char*)base + 0xc);
                forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(mgr, *(void**)(p + 0x258));
                *(void**)(p + 0x258) = 0;
            }
            i++;
            p += 4;
        } while (i < 0x14);
        if (*(void**)((char*)this_ + 0x2a8)) {
            void* base = GetParticleSystem();
            void* mgr = *(void**)((char*)base + 0xc);
            forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(mgr, *(void**)((char*)this_ + 0x2a8));
            *(void**)((char*)this_ + 0x2a8) = 0;
        }
        __dt__5ActorFv(this_, 0);
        if (how > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

static u8 lbl_8050C700[0x40];
#include "JSystem/JAudio/JASFakeMatchFSA.h"


