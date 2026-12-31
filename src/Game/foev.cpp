// TU 0x802ef76c-0x802f032c — Actor 'LTEV' (Light / Fog Color Transition Controller, misdecoded as FOEV).
#include "Game/esd/types.h"
#include "Game/Ltev.h"

extern "C" void fn_80128C58(u8 a);
extern "C" void fn_8013A884(u32* color);
extern "C" void* GetAreaManager(void);
extern "C" u8 isRoomSwitchSet(void* mgr, s32 a);
extern "C" void Sound_StartBgm(void* mgr, s32 a, s32 b, s32 c);
extern void* gSoundMgr;

class FoevVis {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10();
    virtual u8 isVisible();
};

struct FoevRGBA { u8 r, g, b, a; };

struct Foev {
    /* 0x000 */ void* mVtable;
    /* 0x004 */ u32 mRoomId;
    /* 0x008 */ u32 mField08;
    /* 0x00C */ f32 mPos[3];
    /* 0x018 */ u8 _pad18[0x90 - 0x18];
    /* 0x090 */ u32 m90;
    /* 0x094 */ u8 _pad94[0x11F - 0x94];
    /* 0x11F */ u8 mFlag11F;
    /* 0x120 */ u8 _pad120[0x230 - 0x120];
    /* 0x230 */ s32 state;
    /* 0x234 */ f32 m234;
    /* 0x238 */ f32 m238;
    /* 0x23C */ f32 m23c;
    /* 0x240 */ s32 m240;
    /* 0x244 */ s32 m244;
    /* 0x248 */ FoevRGBA col;
    /* 0x24C */ s32 r, g, b, a;
    /* 0x25C */ s32 tr, tg, tb;
    /* 0x268 */ s32 level;
    /* 0x26C */ s32 target;
    /* 0x270 */ s32 dr, dg, db;
    /* 0x27C */ s32 m27c;

    void apply() {
        fn_80128C58(level);
        u32 c = (r << 24) | (g << 16) | (b << 8) | a;
        fn_8013A884(&c);
    }
    void stepColor() {
        if (r > tr) {
            r += dr;
        } else {
            r = tr;
        }
        if (g > tg) {
            g += dg;
        } else {
            g = tg;
        }
        if (b > tb) {
            b += db;
        } else {
            b = tb;
        }
    }
    void finish() {
        level = target;
        r = tr;
        g = tg;
        b = tb;
        state = 4;
    }
};

extern "C" {

void Ltev_SetupLightTransition(Foev* p, s32 p1, s32 p2, s32 p3, s32 p4, s32 p5, s32 mode) {
    p->state = mode;
    if (mode == 0) {
        p->tr = p1;
        p->tg = p2;
        p->tb = p3;
        p->a = p4;
        p->target = p5;
        p->dr = (p->tr - p->r) / 4;
        p->dg = (p->tg - p->g) / 4;
        p->db = (p->tb - p->b) / 4;
        if (p->level < p->target) {
            p->state = 1;
        }
        return;
    }
    p->r = p1;
    p->g = p2;
    p->b = p3;
    p->a = p4;
    p->level = p5;
}

void Ltev_EmptyHook(void) {}

}

// Advances the light and fog transition and applies the current level and color.
extern "C" void fn_802EF80C(Foev* controller) {
    switch (controller->state) {
    case LTEV_LOWER_LEVEL:
        controller->level -= 4;
        controller->stepColor();
        if (controller->level <= controller->target) {
            controller->finish();
        }
        controller->apply();
        return;
    case LTEV_RAISE_LEVEL:
        controller->level += 4;
        controller->stepColor();
        if (controller->level >= controller->target) {
            controller->finish();
        }
        controller->apply();
        return;
    case LTEV_RAISE_LEVEL_ONLY:
        controller->level += 4;
        if (controller->level >= controller->target) {
            controller->level = controller->target;
            controller->state = LTEV_HOLD_LIGHT;
            if (controller->m244 == LTEV_VISIBILITY_PRESET && !isRoomSwitchSet(GetAreaManager(), controller->m240)) {
                Sound_StartBgm(gSoundMgr, 0x1000021, 0, 0);
            }
        }
        controller->apply();
        return;
    case 3:
    default:
        controller->apply();
        return;
    case LTEV_WAIT_FOR_VISIBILITY:
        if ((controller->m90 >> 27) == 0 || ((FoevVis*)controller)->isVisible()) {
            controller->state = LTEV_RAISE_LEVEL_ONLY;
        }
        controller->apply();
        return;
    }
}

extern "C" {
void __dt__5ActorFv(void* this_, int how);
void __dl__FPv(void* this_);
void* fn_802EFB9C(Foev* this_, short how);
void fn_802EFBFC(Foev* controller);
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

void* lbl_804AA4F0[] = {
    0,
    0,
    (void*)fn_802EFB9C,
    (void*)fn_802EFBFC,
    (void*)v02__5ActorFv,
    (void*)fn_802EF80C,
    (void*)v04__5ActorFv,
    (void*)v05__5ActorFv,
    (void*)Ltev_EmptyHook,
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
    (void*)Ltev_SetupLightTransition,
};

extern "C" void* fn_802EFB9C(Foev* this_, short how) {
    if (this_) {
        this_->mVtable = lbl_804AA4F0;
        __dt__5ActorFv(this_, 0);
        if (how > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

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
#include "JSystem/JGeometry/Vec.h"

class FoevV {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18();
    virtual void setup(s32 r, s32 g, s32 b, s32 a, s32 lv, s32 mode);
};

extern "C" u8 fn_802DEBA0(void* p);
extern "C" void Graphics_GetPackedColor(FoevRGBA* out);
extern "C" u8 fn_801B7550(void);
extern char* gGraphicsMgr;
extern const f32 lbl_80541430;

// Load the room lighting preset and refresh visibility while preserving the actor position.
extern "C" void fn_802EFBFC(Foev* controller) {
    if (!fn_802DEBA0(controller)) {
        controller->m244 = controller->m90 & LTEV_PRESET_MASK;
    } else {
        controller->m244 = LTEV_PRESET_DISABLED;
    }
    controller->m240 = (controller->m90 >> LTEV_ROOM_FLAG_SHIFT) & LTEV_ROOM_FLAG_MASK;
    controller->state = LTEV_LOWER_LEVEL;
    FoevRGBA initialColor;
    Graphics_GetPackedColor(&initialColor);
    controller->col = initialColor;
    controller->r = *(u32*)&controller->col >> 24;
    controller->g = (*(u32*)&controller->col >> 16) & 0xff;
    controller->b = (*(u32*)&controller->col >> 8) & 0xff;
    controller->a = *(u32*)&controller->col & 0xff;
    controller->level = fn_801B7550();
    char* view = *(char**)(gGraphicsMgr + 0x24);
    controller->m234 = -*(f32*)(view + 0x10);
    controller->m238 = -*(f32*)(view + 0x20);
    controller->m23c = lbl_80541430;
    switch ((u32)controller->m244) {
    case 0:
        ((FoevV*)controller)->setup(0xd2, 0xc8, 0xaa, 0x0, 0xa, LTEV_HOLD_LIGHT);
        break;
    case 1:
        ((FoevV*)controller)->setup(0x96, 0xc8, 0xff, 0x0, 0xa, LTEV_HOLD_LIGHT);
        break;
    case 2:
        ((FoevV*)controller)->setup(0xff, 0xc8, 0xa0, 0x0, 0x82, LTEV_LOWER_LEVEL);
        break;
    case 3:
        ((FoevV*)controller)->setup(0xff, 0xc8, 0xa0, 0x0, 0xa, LTEV_HOLD_LIGHT);
        break;
    case 4:
        ((FoevV*)controller)->setup(0xff, 0xc8, 0xa0, 0x0, 0xc8, LTEV_HOLD_LIGHT);
        break;
    case 5:
        ((FoevV*)controller)->setup(0xff, 0xc8, 0xa0, 0x0, 0xc8, LTEV_LOWER_LEVEL);
        break;
    case 6:
        ((FoevV*)controller)->setup(0xc8, 0xd2, 0xff, 0x0, 0xa, LTEV_HOLD_LIGHT);
        break;
    case 7:
        ((FoevV*)controller)->setup(0xc8, 0xd2, 0xff, 0x0, 0xc8, LTEV_HOLD_LIGHT);
        break;
    case 8:
        ((FoevV*)controller)->setup(0xc8, 0xd2, 0xff, 0x0, 0xc8, LTEV_LOWER_LEVEL);
        break;
    case 9:
        ((FoevV*)controller)->setup(0x96, 0xc8, 0xff, 0x0, 0xa, LTEV_HOLD_LIGHT);
        break;
    case 10:
        ((FoevV*)controller)->setup(0x96, 0xc8, 0xff, 0x0, 0x82, LTEV_HOLD_LIGHT);
        break;
    case 11:
        ((FoevV*)controller)->setup(0x96, 0xc8, 0xff, 0x0, 0x82, LTEV_LOWER_LEVEL);
        break;
    case 12:
        ((FoevV*)controller)->setup(0xd2, 0xff, 0xff, 0x19, 0xdc, LTEV_HOLD_LIGHT);
        break;
    case 13:
        ((FoevV*)controller)->setup(0xff, 0x80, 0xff, 0x0, 0xa, LTEV_HOLD_LIGHT);
        break;
    case 14:
        ((FoevV*)controller)->setup(0xff, 0x80, 0xff, 0x0, 0xc8, LTEV_HOLD_LIGHT);
        break;
    case 15:
        ((FoevV*)controller)->setup(0xff, 0x80, 0xff, 0x0, 0x82, LTEV_LOWER_LEVEL);
        controller->state = LTEV_HOLD_LIGHT;
        break;
    case LTEV_VISIBILITY_PRESET:
        ((FoevV*)controller)->setup(0xff, 0xc8, 0xa0, 0x0, 0xa, LTEV_HOLD_LIGHT);
        controller->target = LTEV_VISIBLE_LEVEL;
        controller->state = LTEV_WAIT_FOR_VISIBILITY;
        break;
    case 17:
        ((FoevV*)controller)->setup(0xff, 0xff, 0xff, 0x0, 0x80, LTEV_HOLD_LIGHT);
        break;
    default:
        controller->state = LTEV_HOLD_LIGHT;
        break;
    }
    controller->apply();
    JGeometry::TVec3<f32> spawnPosition(*(JGeometry::TVec3<f32>*)controller->mPos);
    ((FoevVis*)controller)->v03();
    *(JGeometry::TVec3<f32>*)controller->mPos = spawnPosition;
    controller->mFlag11F = 1;
}
