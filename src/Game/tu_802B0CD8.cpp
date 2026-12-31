#include "Game/esd/types.h"
#include "dolphin/mtx.h"
#include "dolphin/gx/GXStruct.h"
#include "Game/SinitPoolChain.h"
#include "JSystem/JUtility/TColor.h"

extern "C" void __dt__5ActorFv(void* this_, int flag);
extern "C" void __dl__FPv(void* this_);
extern "C" void ReleaseEmitter(void* handle);
extern void* lbl_804A8520[];
extern "C" void* GetAreaManager(void);
extern "C" u8 isRoomSwitchSet(void* mgr, u32 idx);
extern "C" void* SpawnParticleEffect(u32 a, void* b, f32 c, s32 d, s32 e, s32 f, s32 g, s32 h, s32 i);
extern "C" void Actor_PlaySound(void* this_, u32 a, s32 b);

extern "C" void* gGraphicsMgr;
extern "C" void LightRenderer_DrawShadow(void* mgr, u32 room, Vec* pos, GXColor col, f32 t);

struct ShadowPosition : Vec {
    ShadowPosition(f32 px, f32 py, f32 pz) {
        x = px;
        y = py;
        z = pz;
    }
};

static inline void drawShadow802B(u32 room, Vec* pos, f32 size, u8 alpha) {
    LightRenderer_DrawShadow(*(void**)((u8*)gGraphicsMgr + 0x2c), room, pos, JUtility::TColor(0, 0, 0, alpha), size);
}
// Draws the actor's shadow: its size (0x250) shrinks while the area's dark flag is set or the
// actor is off (0x24c == 0), and grows back to full size (0x254) when on. Modes 0/2 draw a faint
// shadow offset by (8, 8) only while 0x248 is set; modes 1/3 always draw one under the actor.
// Modes 2/3 also mark the light renderer as used this frame.
extern "C" void Actor802B_DrawShadow(void* this_) {
    char* p = (char*)this_;
    if (*((u8*)GetAreaManager() + 0x131f5) != 0) {
        if (*(f32*)(p + 0x250) > 0.0f) {
            *(f32*)(p + 0x250) -= 8.0f;
            if (*(f32*)(p + 0x250) <= 0.0f) {
                *(f32*)(p + 0x250) = 0.0f;
            }
        }
    } else if (*(s32*)(p + 0x24c) == 0) {
        if (*(f32*)(p + 0x250) > 0.0f) {
            *(f32*)(p + 0x250) -= 4.0f;
            if (*(f32*)(p + 0x250) <= 0.0f) {
                *(f32*)(p + 0x250) = 0.0f;
            }
        } else {
            *(f32*)(p + 0x250) = 0.0f;
        }
    } else {
        if (*(f32*)(p + 0x250) < *(f32*)(p + 0x254)) {
            *(f32*)(p + 0x250) += 4.0f;
        } else {
            *(f32*)(p + 0x250) = *(f32*)(p + 0x254);
        }
    }

    s32 mode = *(s32*)(p + 0x23c);
    switch (mode) {
    case 0: {
        if (*(u8*)(p + 0x248) == 1) {
            f32 size = *(f32*)(p + 0x250);
            ShadowPosition pos(8.0f + *(f32*)(p + 0xc), 8.0f + *(f32*)(p + 0x10), 0.0f);
            drawShadow802B(*(u32*)(p + 4), &pos, size, 0x80);
        }
        break;
    }
    case 1: {
        f32 size = *(f32*)(p + 0x250);
        ShadowPosition pos(*(f32*)(p + 0xc), *(f32*)(p + 0x10) - 4.0f, *(f32*)(p + 0x14));
        drawShadow802B(*(u32*)(p + 4), &pos, size, 0xc8);
        break;
    }
    case 2: {
        if (*(u8*)(p + 0x248) == 1) {
            u8* mgr = (u8*)*(void**)((u8*)gGraphicsMgr + 0x2c);
            mgr[0xd] = 1;
            f32 size = *(f32*)(p + 0x250);
            ShadowPosition pos(8.0f + *(f32*)(p + 0xc), 8.0f + *(f32*)(p + 0x10), 0.0f);
            drawShadow802B(*(u32*)(p + 4), &pos, size, 0x80);
        }
        break;
    }
    case 3: {
        u8* mgr = (u8*)*(void**)((u8*)gGraphicsMgr + 0x2c);
        mgr[0xd] = 1;
        f32 size = *(f32*)(p + 0x250);
        ShadowPosition pos(*(f32*)(p + 0xc), *(f32*)(p + 0x10) - 4.0f, *(f32*)(p + 0x14));
        drawShadow802B(*(u32*)(p + 4), &pos, size, 0xc8);
        break;
    }
    default:
        break;
    }
}

extern "C" void fn_802B0F9C(void* this_) {
    char* p = (char*)this_;
    s32 state = *(s32*)(p + 0x238);
    switch (state) {
    case 0: {
        void* mgr = GetAreaManager();
        u8 r = isRoomSwitchSet(mgr, *(u32*)(p + 0x244));
        if (r != 0 || *(u16*)(p + 0x94) != 0) {
            *(u8*)(p + 0x248) = 1;
            s32 mode = *(s32*)(p + 0x23c);
            if (mode == 0 || mode == 2 || mode == 4) {
                *(u32*)(p + 0x230) = (u32)SpawnParticleEffect(*(u32*)(p + 4), p + 0xc, 1.0f, 0xbd, 0, 0, 0, 0, 1);
                if (*(s32*)(p + 0x23c) != 4) {
                    *(u32*)(p + 0x234) = (u32)SpawnParticleEffect(*(u32*)(p + 4), p + 0xc, 1.0f, 0x54a, 0, 0, 0, 0, 1);
                }
            }
            Actor_PlaySound(this_, 0x30005, 0);
            *(u32*)(p + 0xb0) = 0xc;
            *(u32*)(p + 0x238) = 1;
            *(u32*)(p + 0x24c) = 1;
            *(u16*)(p + 0x94) = 0;
        }
        break;
    }
    case 1: {
        s32 idx = *(s32*)(p + 0x244);
        if (idx != 0) {
            void* mgr = GetAreaManager();
            u8 r = isRoomSwitchSet(mgr, idx);
            if (r == 0) {
                char* h1 = *(char**)(p + 0x230);
                if (h1 != 0) {
                    *(u32*)(h1 + 0xf4) |= 1;
                    *(u32*)(h1 + 0x24) = 1;
                    *(char**)(p + 0x230) = 0;
                }
                char* h2 = *(char**)(p + 0x234);
                if (h2 != 0) {
                    *(u32*)(h2 + 0xf4) |= 1;
                    *(u32*)(h2 + 0x24) = 1;
                    *(char**)(p + 0x234) = 0;
                }
                *(u32*)(p + 0xb0) = 0xd;
                *(u8*)(p + 0x248) = 0;
                *(u32*)(p + 0x238) = 0;
                *(u32*)(p + 0x24c) = 0;
            }
        }
        break;
    }
    }
}

extern "C" void* fn_802B114C(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        *(void**)this_ = lbl_804A8520;
        char* p = (char*)this_;
        void* h1 = *(void**)(p + 0x230);
        if (h1 != 0) {
            ReleaseEmitter(h1);
        }
        void* h2 = *(void**)(p + 0x234);
        if (h2 != 0) {
            ReleaseEmitter(h2);
        }
        __dt__5ActorFv(this_, 0);
        if (freeFlag > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

extern "C" void fn_802B11D0(void* this_) {
    char* p = (char*)this_;
    *(u32*)(p + 0x23c) = *(u32*)(p + 0x90) & 0x7f;
    *(u32*)(p + 0x244) = *(u32*)(p + 0x90) >> 27;
    *(u32*)(p + 0x24c) = 0;
    *(f32*)(p + 0x250) = 0.0f;
    if (*(s32*)(p + 0x23c) == 0 || *(s32*)(p + 0x23c) == 2) {
        *(f32*)(p + 0x254) = 70.0f;
    } else {
        *(f32*)(p + 0x254) = 20.0f;
    }
    *(u16*)(p + 0x94) = 0;
    *(u32*)(p + 0x230) = 0;
    *(u32*)(p + 0x234) = 0;
    s32 idx = *(s32*)(p + 0x244);
    if (idx == 0 || isRoomSwitchSet(GetAreaManager(), idx)) {
        *(u8*)(p + 0x248) = 1;
        s32 state = *(s32*)(p + 0x23c);
        if (state == 0 || state == 2 || state == 4) {
            *(u32*)(p + 0x230) = (u32)SpawnParticleEffect(*(u32*)(p + 4), p + 0xc, 1.0f, 0xbd, 0, 0, 0, 0, 1);
            if (*(s32*)(p + 0x23c) != 4) {
                *(u32*)(p + 0x234) = (u32)SpawnParticleEffect(*(u32*)(p + 4), p + 0xc, 1.0f, 0x54a, 0, 0, 0, 0, 1);
            }
        }
        *(u32*)(p + 0xb0) = 0xc;
        *(u32*)(p + 0x238) = 1;
        *(u32*)(p + 0x24c) = 1;
    } else {
        *(u32*)(p + 0xb0) = 0xd;
        *(u32*)(p + 0x238) = 0;
        *(u8*)(p + 0x248) = 0;
    }
}

extern "C" {
void v02__5ActorFv();
void v04__5ActorFv();
void v05__5ActorFv();
void v07__5ActorFv();
void v08__5ActorFv();
void v09__5ActorFv();
void v10__5ActorFUlUl();
void v11__5ActorFv();
void v12__5ActorFv();
void v13__5ActorFv();
void v14__5ActorFv();
void v15__5ActorFv();
void v16__5ActorFv();
void v17__5ActorFiPf();
void v18__5ActorFiPf();
}

void* lbl_804A8520[] = {
    0,
    0,
    (void*)fn_802B114C,
    (void*)fn_802B11D0,
    (void*)v02__5ActorFv,
    (void*)fn_802B0F9C,
    (void*)v04__5ActorFv,
    (void*)v05__5ActorFv,
    (void*)Actor802B_DrawShadow,
    (void*)v07__5ActorFv,
    (void*)v08__5ActorFv,
    (void*)v09__5ActorFv,
    (void*)v10__5ActorFUlUl,
    (void*)v11__5ActorFv,
    (void*)v12__5ActorFv,
    (void*)v13__5ActorFv,
    (void*)v14__5ActorFv,
    (void*)v15__5ActorFv,
    (void*)v16__5ActorFv,
    (void*)v17__5ActorFiPf,
    (void*)v18__5ActorFiPf,
};

