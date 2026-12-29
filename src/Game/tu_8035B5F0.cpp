#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JMath/JMath.h"
#include "Game/ItemBase.h"

class ENPC {
public:
    void state0();
    void state1();
    void state2();
    void state3();
    void state4();
    void state5();
    void state6();
    void state7();
};
typedef void (ENPC::*FsaStateFn)();
struct FsaStateEntry {
    FsaStateFn fn;
};
static FsaStateEntry lbl_804AD400[] = {
    {&ENPC::state0}, {&ENPC::state1}, {&ENPC::state2}, {&ENPC::state3},
    {&ENPC::state4}, {&ENPC::state5}, {&ENPC::state6}, {&ENPC::state7},
};
#include "JSystem/JAudio/JASFakeMatchFSA.h"
extern "C" void Actor_PlaySound(void* p, s32 a, s32 b);
extern "C" void* gGraphicsMgr;

extern "C" void* GetActorPool(void);
extern "C" void* ActorPool_GetByHandle(void* mgr, s32 idx);
extern const f32 lbl_805428D8;
extern const f32 lbl_805428DC;


extern const f32 lbl_805428E8;
extern const f32 lbl_805428EC;
extern u32 *lbl_804AD460[];
extern "C" void* GetActorPool(void);
extern "C" void* ActorPool_GetByHandle(void* mgr, s32 idx);
extern const f32 lbl_805428D8;
extern const f32 lbl_805428DC;
extern "C" void __dt__5ActorFv(void* this_, s32 flag);
extern "C" void __dl__FPv(void* p);
extern u32 lbl_804AD48C[];
extern "C" s32 SpawnParticleEffect(u32 room, void* pos, f32 scale, s32 id, s32 a, s32 b, s32 c, s32 d, s32 e);
extern const f32 lbl_805428E0;
extern const f32 lbl_805428E4;
extern const f32 lbl_805428F0;
extern "C" void* fn_8035B5F0(void* this_, s16 flag) {
    if (this_ != 0) {
        *(u32*)this_ = (u32)lbl_804AD48C;
        __dt__5ActorFv(this_, 0);
        if (flag > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

extern "C" void* getInstance__10ScreenFadeFv(void);
extern "C" void fn_80119998(void* a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);
extern "C" s32 Actor_CreateByID(void* mgr, u32 name, u32 id, void* pos, u32 arg5, s32 arg6, s32 arg7);
extern "C" void SetPlayerPoseAtPosition(s32 i, void* pos, s32 a, s32 b, s32 c, s32 d, s32 e);
extern const f32 lbl_805428D0;
extern const f32 lbl_805428D4;
extern "C" void state7__4ENPCFv(u8* p) {
    if (*(s32*)(p + 0x234) == 0) {
        fn_80119998(getInstance__10ScreenFadeFv(), 0x96, 0, 1, 0, 0, 0xfa, 0);
        *(s32*)(p + 0x234) += 1;
        *(s32*)(p + 0x260) = 0x11c;
    } else if (*(s32*)(p + 0x260) == 0) {
        u8* obj = *(u8**)(p + 0x298);
        if (obj != 0) {
            *(u32*)(obj + 0xf4) |= 0x100;
            *(u32*)(p + 0x298) = 0;
        }
        obj = *(u8**)(p + 0x29c);
        if (obj != 0) {
            *(u32*)(obj + 0xf4) |= 0x100;
            *(u32*)(p + 0x29c) = 0;
        }
        obj = *(u8**)(p + 0x2a0);
        if (obj != 0) {
            *(u32*)(obj + 0xf4) |= 0x100;
            *(u32*)(p + 0x2a0) = 0;
        }
        *(u8*)(p + 0x11c) = 0;
    } else if (*(s32*)(p + 0x260) == 1) {
        f32 pos[3];
        s32 i;
        Actor_CreateByID(GetActorPool(), 0x454e444d, *(u32*)(p + 0x4), p + 0xc, 0, -1, -1);
        pos[0] = lbl_805428D0;
        pos[1] = lbl_805428D0;
        pos[2] = lbl_805428D4;
        for (i = 0; i < 4; i++) {
            SetPlayerPoseAtPosition(i, pos, 0, 0xff, -0x80, -0x80, 1);
        }
    }
}

extern "C" void state6__4ENPCFv(u8* p) {
    if (*(s32*)(p + 0x234) != 0) {
        void* base = GetActorPool();
        void* found = ActorPool_GetByHandle(base, *(s32*)(p + 0x278));
        if (found != 0) {
            *(s32*)((u8*)found + 0x238) = 1;
        }
        base = GetActorPool();
        found = ActorPool_GetByHandle(base, *(s32*)(p + 0x294));
        if (found != 0) {
            *(s32*)((u8*)found + 0x238) = 1;
        }
        *(s32*)(p + 0x234) = 0;
    }
}

extern "C" void state5__4ENPCFv(u8* p) {
    s32 cnt = 0;
    f32 v = *(f32*)(p + 0x240);
    if (v < lbl_805428D8) {
        *(f32*)(p + 0x240) = v + *(f32*)(p + 0x258);
    } else {
        *(f32*)(p + 0x240) = lbl_805428D8;
        cnt = 1;
    }
    v = *(f32*)(p + 0x254);
    if (v > lbl_805428DC) {
        *(f32*)(p + 0x254) = v - *(f32*)(p + 0x25c);
    } else {
        *(f32*)(p + 0x254) = lbl_805428DC;
        cnt++;
    }
    if (cnt >= 2) {
        void* base = GetActorPool();
        void* found = ActorPool_GetByHandle(base, *(s32*)(p + 0x278));
        if (found != 0) {
            *(s32*)((u8*)found + 0x238) = 1;
        }
        *(s32*)(p + 0x230) = *(s32*)(p + 0x230) + 1;
    }
}

extern const f32 lbl_805428E0;
extern const f32 lbl_805428E4;
// Move and expand the scene bounds while cueing Zelda and the six maidens.
extern "C" void state4__4ENPCFv(u8* scene) {
    f32 bound = *(f32*)(scene + 0x240);
    if (bound > lbl_805428E0) {
        *(f32*)(scene + 0x240) = bound - *(f32*)(scene + 0x258);
    } else {
        *(f32*)(scene + 0x240) = lbl_805428E0;
    }
    bound = *(f32*)(scene + 0x254);
    if (bound < lbl_805428E4) {
        *(f32*)(scene + 0x254) = bound + *(f32*)(scene + 0x25c);
    } else {
        *(f32*)(scene + 0x254) = lbl_805428E4;
    }
    s32 timer = *(s32*)(scene + 0x260);
    if (timer == 0xf0) {
        void* participant = ActorPool_GetByHandle(GetActorPool(), *(s32*)(scene + 0x278));
        if (participant != 0) {
            *(s32*)((u8*)participant + 0x238) = 1;
        }
        participant = ActorPool_GetByHandle(GetActorPool(), *(s32*)(scene + 0x278));
        if (participant != 0) {
            *(s32*)((u8*)participant + 0x244) = 0;
            *(s32*)((u8*)participant + 0x248) = 0;
            *(s32*)((u8*)participant + 0x24c) = 0;
        }
        u8* slotBase;
        s32 slot = 1;
        slotBase = scene + 4;
        for (; slot <= 6; slot++) {
            if (slot == 0) {
                participant = ActorPool_GetByHandle(GetActorPool(), *(s32*)(slotBase + 0x278));
                if (participant != 0) {
                    *(s32*)((u8*)participant + 0x238) = 1;
                }
            } else {
                participant = ActorPool_GetByHandle(GetActorPool(), *(s32*)(slotBase + 0x278));
                if (participant != 0) {
                    *(s32*)((u8*)participant + 0x238) = 1;
                }
            }
            participant = ActorPool_GetByHandle(GetActorPool(), *(s32*)(slotBase + 0x278));
            if (participant != 0) {
                *(s32*)((u8*)participant + 0x244) = 0;
                *(s32*)((u8*)participant + 0x248) = 8;
                *(s32*)((u8*)participant + 0x24c) = 0;
            }
            slotBase += 4;
        }
    } else if (timer == 1) {
        void* participant = ActorPool_GetByHandle(GetActorPool(), *(s32*)(scene + 0x278));
        if (participant != 0) {
            *(s32*)((u8*)participant + 0x238) = 3;
        }
        u8* slotBase = scene + 4;
        for (s32 slot = 1; slot <= 6; slot++) {
            if (slot == 0) {
                participant = ActorPool_GetByHandle(GetActorPool(), *(s32*)(slotBase + 0x278));
                if (participant != 0) {
                    *(s32*)((u8*)participant + 0x238) = 3;
                }
            } else {
                participant = ActorPool_GetByHandle(GetActorPool(), *(s32*)(slotBase + 0x278));
                if (participant != 0) {
                    *(s32*)((u8*)participant + 0x238) = 3;
                }
            }
            slotBase += 4;
        }
    } else {
        void* participant = ActorPool_GetByHandle(GetActorPool(), *(s32*)(scene + 0x28c));
        if (participant != 0 && *(s32*)((u8*)participant + 0x230) == 2 && *(s32*)((u8*)participant + 0x234) == 0) {
            s32 slot;
            u8* slotBase = scene + 4;
            slot = 1;
            for (; slot <= 6; slot++) {
                if (slot == 0) {
                    participant = ActorPool_GetByHandle(GetActorPool(), *(s32*)(slotBase + 0x278));
                    if (participant != 0) {
                        *(s32*)((u8*)participant + 0x238) = 1;
                    }
                } else {
                    participant = ActorPool_GetByHandle(GetActorPool(), *(s32*)(slotBase + 0x278));
                    if (participant != 0) {
                        *(s32*)((u8*)participant + 0x238) = 1;
                    }
                }
                slotBase += 4;
            }
        }
    }
}

// ENPC state 3: rises (+0x254) until it reaches its height, then bursts out a ring of particle
// effects (keeping the handles of three looping ones), wakes up the seven linked actors
// (+0x278..+0x290), sets the timers and per-frame movement steps for the next state and advances.
extern "C" void state3__4ENPCFv(u8* npc) {
    if (*(f32*)(npc + 0x254) < lbl_805428E8) {
        *(f32*)(npc + 0x254) = *(f32*)(npc + 0x254) + lbl_805428EC;
    } else {
        SpawnParticleEffect(*(u32*)(npc + 4), npc + 0x248, lbl_805428EC, 0x405, 0, -1, 0, 0, 1);
        SpawnParticleEffect(*(u32*)(npc + 4), npc + 0x248, lbl_805428EC, 0x406, 0, -1, 0, 0, 1);
        SpawnParticleEffect(*(u32*)(npc + 4), npc + 0x248, lbl_805428EC, 0x407, 0, -1, 0, 0, 1);
        SpawnParticleEffect(*(u32*)(npc + 4), npc + 0x248, lbl_805428EC, 0x408, 0, -1, 0, 0, 1);
        SpawnParticleEffect(*(u32*)(npc + 4), npc + 0x248, lbl_805428EC, 0x409, 0, 0, 0, 0, 1);
        SpawnParticleEffect(*(u32*)(npc + 4), npc + 0x248, lbl_805428EC, 0x40a, 0, 0, 0, 0, 1);
        SpawnParticleEffect(*(u32*)(npc + 4), npc + 0x248, lbl_805428EC, 0x40b, 0, 0, 0, 0, 1);
        SpawnParticleEffect(*(u32*)(npc + 4), npc + 0x248, lbl_805428EC, 0x40c, 0, 0, 0, 0, 1);
        *(s32*)(npc + 0x298) = SpawnParticleEffect(*(u32*)(npc + 4), npc + 0x248, lbl_805428EC, 0x4a2, 0, 0, 0, 0, 1);
        *(s32*)(npc + 0x29c) = SpawnParticleEffect(*(u32*)(npc + 4), npc + 0x248, lbl_805428EC, 0x4a3, 0, 0, 0, 0, 1);
        *(s32*)(npc + 0x2a0) = SpawnParticleEffect(*(u32*)(npc + 4), npc + 0x248, lbl_805428EC, 0x46d, 0, 0, 0, 0, 1);
        *(s32*)(npc + 0x270) = 0x258;
        void* linked = ActorPool_GetByHandle(GetActorPool(), *(s32*)(npc + 0x278));
        if (linked != 0) {
            *(s32*)((u8*)linked + 0x238) = 1;
        }
        u8* handles = npc + 4;
        for (s32 i = 1; i <= 6; i++) {
            if (i == 0) {
                void* other = ActorPool_GetByHandle(GetActorPool(), *(s32*)(handles + 0x278));
                if (other != 0) {
                    *(s32*)((u8*)other + 0x238) = 1;
                }
            } else {
                void* other = ActorPool_GetByHandle(GetActorPool(), *(s32*)(handles + 0x278));
                if (other != 0) {
                    *(s32*)((u8*)other + 0x238) = 1;
                }
            }
            handles += 4;
        }
        *(s32*)(npc + 0x260) = 0x348;
        *(f32*)(npc + 0x258) = (*(f32*)(npc + 0x240) - lbl_805428E0) / lbl_805428F0;
        *(f32*)(npc + 0x25c) = (lbl_805428E4 - *(f32*)(npc + 0x254)) / lbl_805428F0;
        *(s32*)(npc + 0x230) = *(s32*)(npc + 0x230) + 1;
    }
}

extern "C" void state2__4ENPCFv(u8 *param_1) {
  f32 v = *(f32 *)(param_1 + 0x254);
  if (v > lbl_805428E8) {
    *(f32 *)(param_1 + 0x254) = v - lbl_805428EC;
  }
}

extern "C" void state1__4ENPCFv(void) {
}

extern const f32 lbl_805428F4;
extern const f32 lbl_805428F8;
extern const f32 lbl_805428FC;
extern const f32 lbl_80542900;
extern "C" void* gGameContext;
extern "C" void fn_801365C8(void* a, s32 b);
#pragma opt_lifetimes off
// ENPC::state0: first frame of the ending scene. Locks the camera to the scene bounds,
// spawns the ending actors (EZLD Zelda, six EMIK maidens, ELNK Link) bound to this
// actor's room handle, sets up four scene lights and advances to state 1.
extern "C" void state0__4ENPCFv(u8* p) {
    f32 halfHeight;
    f32 centerY;
    f32 bottomY;
    f32 topY;
    f32 centerX;
    u8* scene;
    s32 zeldaHandle;
    s32 newHandle;
    u8* slot;
    s32 handle;
    s32 childHandle;
    s32 i;

    fn_801365C8(gGameContext, 0);
    *(u8*)(*(u8**)((u8*)gGraphicsMgr + 0x24) + 0x179) = 1;
    centerY = *(f32*)(p + 0x240);
    halfHeight = *(f32*)(p + 0x254);
    topY = centerY + halfHeight;
    bottomY = centerY - halfHeight;
    centerX = *(f32*)(p + 0x23c);
    scene = *(u8**)((u8*)gGraphicsMgr + 0x24);
    if (scene[0x840] == 0) {
        scene[0x840] = 1;
        *(f32*)(scene + 0x844) = centerX;
        *(f32*)(scene + 0x848) = bottomY;
        *(f32*)(scene + 0x84c) = centerX;
        *(f32*)(scene + 0x850) = topY;
        *(f32*)(scene + 0x854) = lbl_805428EC;
        *(f32*)(scene + 0x1d4) = lbl_805428F4;
        *(f32*)(scene + 0x1d8) = lbl_805428F4;
    }

    const JGeometry::TVec3<f32>& zeldaPos = *(JGeometry::TVec3<f32>*)(p + 0xc) + JGeometry::TVec3<f32>(0.0f, lbl_805428F8, 0.0f);
    *(s32*)(p + 0x278) = Actor_CreateByID(GetActorPool(), 'EZLD', *(u32*)(p + 0x4), (void*)&zeldaPos, 0, -1, -1);
    handle = *(s32*)(p + 0x278);
    if (handle >= 0) {
        void* actor = ActorPool_GetByHandle(GetActorPool(), handle);
        *(s32*)((u8*)actor + 0x23c) = *(s32*)(p + 0x198);
    }

    slot = p;
    for (i = 0; i < 6; i++) {
        newHandle = Actor_CreateByID(GetActorPool(), 'EMIK', *(u32*)(p + 0x4), p + 0xc, i, -1, -1);
        *(s32*)(slot + 0x27c) = newHandle;
        childHandle = *(s32*)(slot + 0x27c);
        if (childHandle >= 0) {
            void* actor = ActorPool_GetByHandle(GetActorPool(), childHandle);
            *(s32*)((u8*)actor + 0x23c) = *(s32*)(p + 0x198);
        }
        slot += 4;
    }

    zeldaHandle = *(s32*)(p + 0x278);
    const JGeometry::TVec3<f32>& linkPos = *(JGeometry::TVec3<f32>*)(p + 0xc) + JGeometry::TVec3<f32>(lbl_805428FC, lbl_80542900, lbl_805428D4);
    *(s32*)(p + 0x294) = Actor_CreateByID(GetActorPool(), 'ELNK', *(u32*)(p + 0x4), (void*)&linkPos, zeldaHandle, -1, -1);
    childHandle = *(s32*)(p + 0x294);
    if (childHandle >= 0) {
        void* actor = ActorPool_GetByHandle(GetActorPool(), childHandle);
        *(s32*)((u8*)actor + 0x23c) = *(s32*)(p + 0x198);
    }

    const JGeometry::TVec3<f32>& lightPos = *(JGeometry::TVec3<f32>*)(p + 0xc) + JGeometry::TVec3<f32>(0.0f, lbl_80542900, 0.0f);
    SetPlayerPoseAtPosition(0, (void*)&lightPos, 0, 0xff, -0x80, -0x80, 1);
    for (i = 0; i < 3; i++) {
        const JGeometry::TVec3<f32>& pos = *(JGeometry::TVec3<f32>*)(p + 0xc) + JGeometry::TVec3<f32>(0.0f, lbl_80542900, 0.0f);
        SetPlayerPoseAtPosition(i + 1, (void*)&pos, 0, 0xff, -0x80, -0x80, 1);
    }
    *(s32*)(p + 0x230) = 1;
}
#pragma opt_lifetimes reset
extern "C" u32 AnimSeq_Advance(u8 *param_1, s32 param_2) {
  if (*(s32 *)(param_1 + 0x244) == 0) {
    s32 idx = *(s32 *)(param_1 + 0x24c);
    struct Entry {
      s32 m_0;
      u32 m_4;
    };
    Entry *base = (Entry *)lbl_804AD460[param_2];
    if (base[idx].m_0 < 0) {
      return 1;
    }
    *(u32 *)(param_1 + 0x244) = base[idx].m_4;
    *(u32 *)(param_1 + 0x248) = base[*(s32 *)(param_1 + 0x24c)].m_0;
    *(s32 *)(param_1 + 0x24c) = *(s32 *)(param_1 + 0x24c) + 1;
  }
  return 0;
}

extern "C" void AnimSeq_Start(u8 *param_1, s32 param_2, u32 param_3) {
  *(u32 *)(param_1 + 0x250) = param_3;
  *(u32 *)(param_1 + 0x244) = 0;
  *(u32 *)(param_1 + 0x24c) = 0;
  AnimSeq_Advance(param_1, param_2);
}

extern "C" void Actor_DrawSprite(void* mgr, u32* tbl, s32 id, void* buf, s32 n, f32 x, f32 y);
extern u32 lbl_80472700[];
extern "C" void fn_8035C230(u8* p) {
    if (*(s32*)(p + 0x238) != 0) {
        JGeometry::TVec3<f32> saved(*(JGeometry::TVec3<f32>*)(p + 0xc));
        *(f32*)(p + 0x10) = *(f32*)(p + 0x10) + lbl_805428EC;
        DrawRec rec;
        rec.b1d = -1;
        Actor_DrawSprite(p, lbl_80472700, 0x179, &rec, -1, lbl_805428EC, lbl_805428EC);
        *(JGeometry::TVec3<f32>*)(p + 0xc) = saved;
    }
}

static inline void enpcSetCameraView(u8* camera, s32 mode, f32 x0, f32 y0, f32 x1, f32 y1) {
    if (camera[0x7f5] == 0) {
        camera[0x7f4] = 1;
        *(s32*)(camera + 0x7f8) = mode;
        *(f32*)(camera + 0x808) = x0;
        *(f32*)(camera + 0x80c) = y0;
        *(f32*)(camera + 0x810) = x1;
        *(f32*)(camera + 0x814) = y1;
        camera[0x7f6] = 0;
    }
}

#pragma opt_lifetimes off
extern "C" void fn_8035C3A8(u8* p) {
    f32 b;
    f32 sum;
    f32 a;
    f32 diff;
    f32 c;

    a = *(f32*)(p + 0x240);
    b = *(f32*)(p + 0x254);
    sum = a + b;
    diff = a - b;
    c = *(f32*)(p + 0x23c);
    *(u8*)(*(u8**)((u8*)gGraphicsMgr + 0x24) + 0x179) = 1;
    enpcSetCameraView(*(u8**)((u8*)gGraphicsMgr + 0x24), 5, c, diff, c, sum);
    *(s32*)(p + 0x274) += 1;
    if (*(s32*)(p + 0x260) != 0) {
        *(s32*)(p + 0x260) -= 1;
    }
    if (*(s32*)(p + 0x268) != 0) {
        *(s32*)(p + 0x268) -= 1;
    }
    s32 t = *(s32*)(p + 0x270);
    if (t > 0) {
        *(s32*)(p + 0x270) = t - 1;
    } else if (t == 0) {
        *(s32*)(p + 0x270) = -1;
        Actor_PlaySound(p, 0x30086, 0);
    }
    FsaStateEntry* e = &lbl_804AD400[*(s32*)(p + 0x230)];
    (((ENPC*)p)->*e->fn)();
}
#pragma opt_lifetimes reset
extern "C" void fn_8035C4B8(void) {}

extern const f32 lbl_80542904;
extern const f32 lbl_80542908;
extern const f32 lbl_8054290C;
extern "C" void fn_8035C4BC(u8* p) {
    *(f32*)(p + 0xc) = lbl_80542904;
    *(f32*)(p + 0x10) = lbl_80542908;
    *(JGeometry::TVec3<f32>*)(p + 0x23c) = *(JGeometry::TVec3<f32>*)(p + 0xc) + JGeometry::TVec3<f32>(0.0f, 0.0f, 0.0f);
    *(f32*)(p + 0x254) = lbl_805428E8;
    *(JGeometry::TVec3<f32>*)(p + 0x248) = *(JGeometry::TVec3<f32>*)(p + 0xc) + JGeometry::TVec3<f32>(0.0f, lbl_8054290C, 0.0f);
    *(s32*)(p + 0x230) = 0;
    *(s32*)(p + 0x234) = 0;
    *(s32*)(p + 0x260) = 0;
    *(s32*)(p + 0x264) = 0;
    *(s32*)(p + 0x268) = 0;
    *(s32*)(p + 0x26c) = 0;
    *(s32*)(p + 0x238) = 0;
    for (int i = 0; i < 20; i++) {
        *(s32*)(p + 0x278 + i * 4) = -1;
    }
    *(s32*)(p + 0x298) = 0;
    *(s32*)(p + 0x29c) = 0;
    *(s32*)(p + 0x2a0) = 0;
    fn_80119998(getInstance__10ScreenFadeFv(), 0x96, 0, 0, 0, 0, 0x14, 0);
    *(s32*)(p + 0x270) = -1;
    *(s32*)(p + 0x274) = 0;
}


