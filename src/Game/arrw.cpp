// Functions imported from EverydaySimpleDev/FSA-Decomp (CC0).
// TU 8016545C-80166BD0 (ARRW). Remaining functions are not yet decompiled.
#include "types.h"
#include "Game/HitRect.h"
#include "JSystem/JParticle/JPAEmitter.h"
#include "JSystem/JMath/JMath.h"

// from src/Game/fn_801662D8_dtor.cpp
extern "C" void __dt__5ActorFv(void* this_, int flag);
extern "C" void __dl__FPv(void* this_);
extern "C" void ReleaseEmitter(void* handle);
extern void* lbl_804A05E0[];

extern "C" void* fn_801662D8(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        *(void**)this_ = lbl_804A05E0;
        char* p = (char*)this_;
        for (s32 i = 0; i < 2; i++) {
            ReleaseEmitter(*(void**)(p + 0x278));
            p += 4;
        }
        __dt__5ActorFv(this_, 0);
        if (freeFlag > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

extern "C" u8 fn_8022B160(void);
extern "C" s32 fn_8022F340(u32 params);
#include "Game/actors/SYKY.h"

// ARRW init (vtable slot 1)
extern "C" void fn_80166814(char* this_) {
    *(u32*)(this_ + 0x98) = (*(u32*)(this_ + 0x90) >> 4) & 3;
    *(u16*)(this_ + 0x94) = (*(u32*)(this_ + 0x90) >> 8) & 0xf;
    *(u32*)(this_ + 0x90) = *(u32*)(this_ + 0x90) & 3;
    if (fn_8022B160()) {
        gShotCounts[fn_8022F340(*(u32*)(this_ + 0x90))]++;
    }
    *(s32*)(this_ + 0x278) = 0;
    *(s32*)(this_ + 0x27c) = 0;
    *(f32*)(this_ + 0x60) = -2.0f;
    *(f32*)(this_ + 0x64) = -2.0f;
    *(f32*)(this_ + 0x68) = 2.0f;
    *(f32*)(this_ + 0x6c) = 2.0f;
    *(f32*)(this_ + 0x80) = -2.0f;
    *(f32*)(this_ + 0x84) = -2.0f;
    *(f32*)(this_ + 0x88) = 2.0f;
    *(f32*)(this_ + 0x8c) = 2.0f;
    *(s32*)(this_ + 0x258) = 0;
    *(s32*)(this_ + 0x25c) = 0;
    *(s32*)(this_ + 0x260) = 0;
    *(s32*)(this_ + 0x264) = 0;
    *(s32*)(this_ + 0x244) = 0;
    *(s32*)(this_ + 0x248) = 0;
    *(s32*)(this_ + 0x24c) = 0;
    *(s32*)(this_ + 0x250) = 0;
    *(s32*)(this_ + 0x254) = 0;
    switch (*(s32*)(this_ + 0x98)) {
    case 0:
        *(f32*)(this_ + 0x3c) = 5.0f;
        *(f32*)(this_ + 0x40) = 0.0f;
        *(f32*)(this_ + 0x44) = 0.0f;
        break;
    case 1:
        *(f32*)(this_ + 0x3c) = -5.0f;
        *(f32*)(this_ + 0x40) = 0.0f;
        *(f32*)(this_ + 0x44) = 0.0f;
        break;
    case 2:
        *(f32*)(this_ + 0x3c) = 0.0f;
        *(f32*)(this_ + 0x40) = 5.0f;
        *(f32*)(this_ + 0x44) = 0.0f;
        break;
    case 3:
        *(f32*)(this_ + 0x3c) = 0.0f;
        *(f32*)(this_ + 0x40) = -5.0f;
        *(f32*)(this_ + 0x44) = 0.0f;
        break;
    }
    *(f32*)(this_ + 0x234) = 255.0f;
    *(s32*)(this_ + 0x24c) = 500;
    *(u8*)(this_ + 0x238) = 0;
    *(s32*)(this_ + 0x23c) = 0;
    *(s32*)(this_ + 0x240) = 0;
    *(s32*)(this_ + 0x26c) = 0;
    *(s32*)(this_ + 0x270) = 0;
    *(s32*)(this_ + 0x108) = 10000;
    *(s32*)(this_ + 0x268) = *(s32*)(this_ + 0x98);
    *(s32*)(this_ + 0x230) = 0;
    *(u8*)(this_ + 0x274) = 0;
}

#include "JSystem/JUtility/TColor.h"
#include "dolphin/gx/GXStruct.h"
// Sprite draw options (same layout as SpriteDrawParam in Game/SpriteDrawParam.h).
struct ArrwDrawParam {
    ArrwDrawParam() : mColor0(-1), mColor1(-1) {
        for (u8 i = 0; i < 16; i++) {
            mPalettes[i] = i;
        }
    }
    void reset() {
        mColor0 = -1;
        mColor1 = 0;
        mMatrix = NULL;
        mLayer = 0;
        mSubLayer = 0;
        mPaletteBank = 0;
        field_1F = 1;
        field_20 = 1;
        field_21 = 0;
        field_22 = 0;
        field_23 = 0;
        field_24 = 0;
        field_25 = 0;
        mZCompare = 1;
        mZFunc = 3;
        mZUpdate = 1;
        mAlphaUpdate = 0;
        mAlphaRef = 0;
        mPlayerColor = -1;
        mBlendMode = 0;
        field_38 = 2;
    }
    /* 0x00 */ u8 mPalettes[16];
    /* 0x10 */ s32 mColor0; // RGBA: the alpha byte is at +0x13
    /* 0x14 */ s32 mColor1;
    /* 0x18 */ f32 (*mMatrix)[4];
    /* 0x1C */ u8 mLayer, mSubLayer, mPaletteBank, field_1F, field_20, field_21, field_22, field_23, field_24,
        field_25, mZCompare;
    /* 0x28 */ s32 mZFunc;
    /* 0x2C */ u8 mZUpdate, mAlphaUpdate, mAlphaRef;
    /* 0x30 */ s32 mPlayerColor; // -1: none, else a player's color (0-3)
    /* 0x34 */ s32 mBlendMode;
    /* 0x38 */ s32 field_38;
};
struct ArrwResMgr {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void* get(u32 type, const char* name);
};
extern const char sArrwSpriteFile[];
extern char* lbl_8053AAF8;
extern char* lbl_8053AB10;
extern const f32 lbl_8053D7C0;
extern const f32 lbl_8053D7C4;
extern "C" void fn_802F86CC(void* map, void* pos, void* res, f32 a, f32 b, s32 id, ArrwDrawParam* prm);
extern "C" void Actor_SyncSpriteToGba(u32 callerID, u32 ownerID, void* pos, s32 effectRef, s32 flag,
                            s32 mode, s32 targetPlayerIdx, s32 kind, s32 stackArg9, s32 stackArg10);
extern "C" void LightRenderer_DrawShadow(void* obj, u32 id, void* pos, GXColor color, f32 f);

// Draws an arrow (ARRW): its sprite from enemy_both2_sob.bin on the TV (frame +0x268, alpha
// +0x234, blinking once the +0x24c life timer is low, tinted with the owner's color in some
// modes), its copy on the GBA, and for fire arrows (kinds 2 and 4) a shadow until burnt out.
extern "C" void Arrw_Draw(char* arrow) {
    if (*(u16*)(arrow + 0x94) == 3) {
        return;
    }
    if (*(s32*)(arrow + 0x24c) >= 50 || !(*(s32*)(arrow + 0x24c) & 2)) {
        ArrwDrawParam prm;
        prm.reset();
        ((u8*)&prm.mColor0)[3] = (s32)*(f32*)(arrow + 0x234);
        prm.mSubLayer = 1;
        if (fn_8022B160() == 1) {
            switch (*(s32*)(arrow + 0x90)) {
            case 0:
                prm.mPlayerColor = 0;
                break;
            case 1:
                prm.mPlayerColor = 1;
                break;
            case 2:
                prm.mPlayerColor = 2;
                break;
            case 3:
                prm.mPlayerColor = 3;
                break;
            }
        }
        s32 frame = *(s32*)(arrow + 0x268) + 0x4c;
        if (*(s32*)(arrow + 4) < 8) {
            void* sprites = (*(ArrwResMgr**)(lbl_8053AAF8 + 0xa4))->get('SOB ', sArrwSpriteFile);
            fn_802F86CC(*(void**)(lbl_8053AB10 + 0x20), arrow + 0xc, sprites, lbl_8053D7C0, lbl_8053D7C0, frame, &prm);
        }
        s32 gbaFirstFrame = 0x4c;
        if ((*(u16*)(arrow + 0x94) == 0 || *(u16*)(arrow + 0x94) == 4) && *(s32*)(arrow + 0x230) == 0) {
            gbaFirstFrame = 0x2df;
        }
        Actor_SyncSpriteToGba(*(u32*)(arrow + 0x198), *(u32*)(arrow + 4), arrow + 0xc,
                              gbaFirstFrame + *(s32*)(arrow + 0x268), 0, 2, -1, 0, 0, 0);
    }
    if ((*(u16*)(arrow + 0x94) == 2 || *(u16*)(arrow + 0x94) == 4) && *(s32*)(arrow + 0x230) != 4) {
        u32 room = *(u32*)(arrow + 4);
        JUtility::TColor shadowColor(0, 0, 0, 0x80);
        LightRenderer_DrawShadow(*(void**)(lbl_8053AB10 + 0x2c), room, arrow + 0xc, shadowColor, lbl_8053D7C4);
    }
}

extern "C" u8 Player_IsEnabled(s32 i);
extern "C" u8 isSamePlayerGroup(s32 i, u32 a);
extern "C" u8 fn_8023B190(s32 i, u32 a, void* pos);
extern "C" void fn_8022E1A0(s32 i, u32 a);
struct ArrwTables {
    JGeometry::TVec2<f32> offsets[4];
    s32 directions[4];
    s32 frames[32];
};
struct ArrwOffset {
    f32 x;
    f32 y;
};
static ArrwOffset lbl_804A0530[4] = {
    { 12.0f, 0.0f },
    { -12.0f, 0.0f },
    { 0.5f, 12.0f },
    { 0.5f, -12.0f },
};
static s32 sArrwDirections[4] = { 0, 2, 1, 3 };
static s32 sArrwFrames[32] = {
    8, 9, 8, 9, 4, 8, 4, 0,
    10, 11, 10, 11, 5, 11, 5, 0,
    12, 13, 12, 13, 6, 12, 6, 0,
    14, 15, 14, 15, 7, 14, 7, 0,
};
extern const s32 lbl_804662FC[];
extern const f32 lbl_8053D7C8;
extern const f32 lbl_8053D7CC;
extern const f32 lbl_8053D7D0;
extern const f32 lbl_8053D7D4;
extern const f32 lbl_8053D7D8;
extern const f32 lbl_8053D7DC;
extern const f32 lbl_8053D7E0;
extern const f32 lbl_8053D7E4;
extern const f32 lbl_8053D7E8;
extern void* lbl_8053AC98;
extern "C" s32 fn_801F2718(void*,u32);
extern "C" void* GetActorPool();
extern "C" char* ActorPool_GetByHandle(void*,s32);
extern "C" void* SpawnParticleEffect(s32,void*,u32,f32,s32,s32,s32,s32,s32);
extern "C" void UpdateEmitterPosition(void*,void*,s32,s32,s32);
extern "C" void Actor_PlaySound(void*,u32,s32);
extern "C" u8 fn_801F2B7C(void*,u32,u32,s32);
extern "C" u8 fn_801F2A10(void*,u32,s32,s32,s32);
extern "C" s16 fn_801F6874(s32);
extern "C" void fn_802A20F0(void*,void*,u32,s32,s32,s32);
extern "C" void HitPlayerGroup(s32,s32,void*,s32);
extern "C" u8 fn_801F2618(void*,void*,s32);
extern "C" void Actor_CreateByID(void*,u32,s32,void*,u32,s32,s32);
extern "C" void fn_8030C210(void*,void*);
extern "C" void ApproachClamped(f32*,f32,f32,f32);
extern "C" void JPAGetXYZRotateMtx__FsssPA4_f(s16,s16,s16,void*);
extern "C" void fn_80165730(char* p) {
    JGeometry::TVec3<f32> pos;
    s32 index;
    if (*(u16*)(p + 0x94) == 3) {
        HitBox box;
        box.set(*(HitBox*)(p + 0x60));
        box.addPos(*(f32*)(p + 0xc), *(f32*)(p + 0x10));
        for (index = 0; index < 4; index++) {
            if (Player_IsEnabled(index) && !isSamePlayerGroup(index, *(s32*)(p + 0x90)) &&
                ((u8(*)(s32, void*, s32))fn_8023B190)(index, &box, *(s32*)(p + 0x4))) {
                fn_8022E1A0(index, *(s32*)(p + 0x198));
            }
        }
        return;
    }
    if (*(s32*)(p + 0x230) != 4) {
        index = fn_801F2718(p, 'FLME');
        if (index < 0) {
            index = fn_801F2718(p, 'BLZ2');
            if (index >= 0) {
                char* a = ActorPool_GetByHandle(GetActorPool(), index);
                if (!a) {
                    index = -1;
                } else if (*(u16*)(a + 0x94) == 0) {
                    index = -1;
                }
            }
        }
        if (index >= 0) {
            *(f32*)(p + 0x3c) = *(f32*)(p + 0x40) = *(f32*)(p + 0x44) = lbl_8053D7C8;
            *(void**)(p + 0x278) = SpawnParticleEffect(*(s32*)(p + 0x4), p + 0xc, 0xbd, lbl_8053D7C0, 0, 1, 0, 0, 1);
            *(s32*)(p + 0x26c) = 2;
            *(s32*)(p + 0x108) = 0;
            *(s32*)(p + 0x258) = 0;
            *(s32*)(p + 0x244) = 20;
            Actor_PlaySound(p, 0x30005, 0);
            *(s32*)(p + 0x230) = 4;
        }
    }
    ((JGeometry::TVec3<f32>*)(p + 0xc))->add(*(JGeometry::TVec3<f32>*)(p + 0x3c));
    if ((*(u16*)(p + 0x94) == 2 || *(u16*)(p + 0x94) == 4) && *(s32*)(p + 0x230) != 4) {
        if (*(s32*)(p + 0x260) == 0) {
            *(void**)(p + 0x278) = SpawnParticleEffect(*(s32*)(p + 0x4), p + 0xc, 0xbd, lbl_8053D7C0, 0, 1, 0, 0, 1);
            *(s32*)(p + 0x260) = 1;
        }
        if (*(void**)(p + 0x278)) {
            pos.set(*(JGeometry::TVec3<f32>*)(p + 0xc));
            pos.x += lbl_804A0530[*(s32*)(p + 0x98)].x;
            pos.y += lbl_804A0530[*(s32*)(p + 0x98)].y;
            UpdateEmitterPosition(*(void**)(p + 0x278), &pos, 0, 2, 1);
            s32 dir = *(s32*)(p + 0x98);
            s32 rotY = 0;
            if (dir == 2) {
                rotY = lbl_804662FC[dir];
            }
            JGeometry::TVec3s rot;
            rot.x = -1;
            rot.y = rotY;
            rot.z = lbl_804662FC[dir];
            (*(JPABaseEmitter**)(p + 0x278))->setGlobalRotation(rot);
        }
        UpdateEmitterPosition(*(void**)(p + 0x27c), p + 0xc, 0, 1, 1);
        *(f32*)(p + 0x60) = lbl_8053D7CC;
        *(f32*)(p + 0x64) = lbl_8053D7CC;
        *(f32*)(p + 0x68) = lbl_8053D7D0;
        *(f32*)(p + 0x6c) = lbl_8053D7D0;
        *(f32*)(p + 0x70) = lbl_8053D7CC;
        *(f32*)(p + 0x74) = lbl_8053D7CC;
        *(f32*)(p + 0x78) = lbl_8053D7D0;
        *(f32*)(p + 0x7c) = lbl_8053D7D0;
        fn_801F2B7C(p, *(s32*)(p + 0x114), *(s32*)(p + 0x90), 7);
    }
    switch (*(s32*)(p + 0x230)) {
    case 0:
        if (*(s32*)(p + 0x24c) == 0) {
            *(u8*)(p + 0x11c) = 0;
        }
        if ((*(u8*)(p + 0x274) == 0 && fn_801F2A10(p, *(s32*)(p + 0x90), *(s32*)(p + 0x98), 1, 1)) ||
            *(s32*)(p + 0x108) == 0) {
            if (*(s32*)(p + 0x98) == 3) {
                if (((JMath::TRandom_fast_*)(lbl_8053AAF8 + 0xb4))->get_ufloat_1() < lbl_8053D7D4) {
                    *(f32*)(p + 0x3c) = lbl_8053D7D8;
                } else {
                    *(f32*)(p + 0x3c) = lbl_8053D7DC;
                }
            }
            *(f32*)(p + 0x3c) *= lbl_8053D7E0;
            *(f32*)(p + 0x40) *= lbl_8053D7E0;
            *(f32*)(p + 0x44) = lbl_8053D7D8;
            Actor_PlaySound(p, 0x400d1, 0);
            *(s32*)(p + 0x248) = 100;
            switch (*(s32*)(p + 0x98)) {
            case 0:
                *(s32*)(p + 0x258) = 3;
                break;
            case 1:
                *(s32*)(p + 0x258) = 1;
                break;
            case 2:
                *(s32*)(p + 0x258) = 0;
                break;
            case 3:
                *(s32*)(p + 0x258) = 2;
                break;
            }
            *(s32*)(p + 0x26c) = 2;
            *(s32*)(p + 0x108) = 0;
            SpawnParticleEffect(*(s32*)(p + 0x4), p + 0xc, 0x117, lbl_8053D7C0, 0, 1, 0, 0, 1);
            SpawnParticleEffect(*(s32*)(p + 0x4), p + 0xc, 0x118, lbl_8053D7C0, 0, 1, 0, 0, 1);
            *(s32*)(p + 0x230) = 1;
        } else {
            if (*(u16*)(p + 0x94) == 0 || *(u16*)(p + 0x94) == 4) {
                if (!*(void**)(p + 0x27c)) {
                    s32 effect = 0;
                    switch (*(s32*)(p + 0x98)) {
                    case 0:
                        effect = 0x283;
                        break;
                    case 1:
                        effect = 0x282;
                        break;
                    case 2:
                        effect = 0x281;
                        break;
                    case 3:
                        effect = 0x284;
                        break;
                    }
                    *(void**)(p + 0x27c) = SpawnParticleEffect(*(s32*)(p + 0x4), p + 0xc, effect, lbl_8053D7C0, 0, 1, 0, 0, 1);
                } else {
                    UpdateEmitterPosition(*(void**)(p + 0x27c), p + 0xc, 0, 1, 1);
                }
                index = fn_801F6874(*(s32*)(p + 0x98));
                index += 0x2000;
                for (s32 i = 0; i < 2; i++, index -= 0x4000) {
                    pos.set(*(JGeometry::TVec3<f32>*)(p + 0xc));
                    pos.x += lbl_8053D7D0 * JMath::sincosTable_.mTable[(u16)index >> 5].first;
                    pos.y += lbl_8053D7D0 * JMath::sincosTable_.mTable[(u16)index >> 5].second;
                    fn_802A20F0(lbl_8053AC98, &pos, *(s32*)(p + 0x90), *(s32*)(p + 0x4), 0, 0);
                }
            }
            HitBox box;
            box.set(*(HitBox*)(p + 0x60));
            box.addPos(*(f32*)(p + 0xc), *(f32*)(p + 0x10));
            if (*(u8*)(p + 0x274) == 0) {
                for (s32 i = 0; i < 4; i++) {
                    if (Player_IsEnabled(i) && !isSamePlayerGroup(i, *(s32*)(p + 0x90)) &&
                        ((u8(*)(s32, void*, s32))fn_8023B190)(i, &box, *(s32*)(p + 0x4))) {
                        JGeometry::TVec2<f32> center;
                        f32 half = lbl_8053D7D4;
                        f32 x = box.f.x;
                        f32 y = box.f.y;
                        center.x = half * (box.i.x - x) + x;
                        center.y = half * (box.i.y - y) + y;
                        if (*(u16*)(p + 0x94) == 0 || *(u16*)(p + 0x94) == 4) {
                            if (((u8*)lbl_8053AAF8)[0x7f]) {
                                HitPlayerGroup(i, 0, &center, 0);
                            } else {
                                HitPlayerGroup(i, 2, &center, 0);
                            }
                            fn_8022E1A0(i, *(s32*)(p + 0x198));
                        } else {
                            if (((u8*)lbl_8053AAF8)[0x7f]) {
                                HitPlayerGroup(i, 0, &center, 1);
                            } else {
                                HitPlayerGroup(i, 1, &center, 1);
                            }
                            *(u8*)(p + 0x11c) = 0;
                        }
                        *(u8*)(p + 0x274) = 1;
                    }
                }
            }
            if (fn_801F2618(p, 0, 0)) {
                if (*(u16*)(p + 0x94) == 2 || *(u16*)(p + 0x94) == 4) {
                    Actor_CreateByID(GetActorPool(), 'BLZE', *(s32*)(p + 0x4), p + 0xc, *(s32*)(p + 0x90) & 3, -1, -1);
                }
                *(s32*)(p + 0x26c) = 1;
                *(s32*)(p + 0x108) = 0;
                if (*(JPABaseEmitter**)(p + 0x27c) != 0) {
                    (*(JPABaseEmitter**)(p + 0x27c))->becomeInvalidEmitter();
                    *(JPABaseEmitter**)(p + 0x27c) = 0;
                }
                *(f32*)(p + 0x44) = *(f32*)(p + 0x40) = *(f32*)(p + 0x3c) = lbl_8053D7C8;
                *(s32*)(p + 0x258) = 0;
                *(s32*)(p + 0x244) = 0;
                *(s32*)(p + 0x230) = 2;
            } else {
                if (*(s32*)(p + 0x258) != *(s32*)(p + 0x270)) {
                    *(s32*)(p + 0x258) = *(s32*)(p + 0x270);
                    Actor_PlaySound(p, 0x3001d, 0);
                }
                if (*(s32*)(p + 0x4) < 8) {
                    fn_8030C210(*(void**)(lbl_8053AB10 + 0x24), p + 0xc);
                }
            }
        }
        break;
    case 1: {
        if (!(*(s32*)(p + 0x248) & 1)) {
            (*(s32*)(p + 0x258))++;
            *(s32*)(p + 0x258) &= 3;
            *(s32*)(p + 0x98) = sArrwDirections[*(s32*)(p + 0x258)];
        }
        for (s32 k = 0; k < 2; k++) {
            JPABaseEmitter** emitters = (JPABaseEmitter**)(p + 0x278);
            if (emitters[k] != 0) {
                emitters[k]->becomeInvalidEmitter();
                emitters[k] = 0;
            }
        }
        ApproachClamped((f32*)(p + 0x234), lbl_8053D7C8, lbl_8053D7D4, lbl_8053D7E4);
        *(f32*)(p + 0x44) -= lbl_8053D7E8;
        if (*(f32*)(p + 0x14) < lbl_8053D7C8) {
            *(u8*)(p + 0x11c) = 0;
        }
        break;
    }
    case 2:
        Actor_PlaySound(p, 0x30000, 0);
        *(s32*)(p + 0x230) = 3;
    case 3:
        if (*(s32*)(p + 0x4) < 8) {
            fn_8030C210(*(void**)(lbl_8053AB10 + 0x24), p + 0xc);
        }
        if (*(s32*)(p + 0x244) == 0) {
            *(s32*)(p + 0x244) = 1;
            (*(s32*)(p + 0x258))++;
            if (*(s32*)(p + 0x258) == 6) {
                *(s32*)(p + 0x244) = 30;
            } else if (*(s32*)(p + 0x258) >= 7) {
                *(u8*)(p + 0x11c) = 0;
            }
        }
        if (*(s32*)(p + 0x258) == 6 && *(s32*)(p + 0x244) < 3) {
            *(s32*)(p + 0x26c) = 2;
        }
        break;
    case 4:
        if (*(s32*)(p + 0x244) == 0) {
            for (s32 k = 0; k < 2; k++) {
                JPABaseEmitter** emitters = (JPABaseEmitter**)(p + 0x278);
                if (emitters[k] != 0) {
                    emitters[k]->becomeInvalidEmitter();
                    emitters[k] = 0;
                }
            }
            *(u8*)(p + 0x11c) = 0;
        }
        break;
    }
    if (*(s32*)(p + 0x244) > 0) (*(s32*)(p + 0x244))--;
    if (*(s32*)(p + 0x248) > 0) (*(s32*)(p + 0x248))--;
    if (*(s32*)(p + 0x24c) > 0) (*(s32*)(p + 0x24c))--;
    if (*(s32*)(p + 0x250) > 0) (*(s32*)(p + 0x250))--;
    if (*(s32*)(p + 0x254) > 0) (*(s32*)(p + 0x254))--;
    if (*(s32*)(p + 0x230) != 4) {
        if (*(s32*)(p + 0x230) == 0 || *(s32*)(p + 0x230) == 1) {
            *(s32*)(p + 0x268) = *(s32*)(p + 0x98);
            if (*(s32*)(p + 0x4) >= 8 && (*(u16*)(p + 0x94) == 0 || *(u16*)(p + 0x94) == 4)) {
                *(s32*)(p + 0x268) = *(s32*)(p + 0x98) * 3;
                *(s32*)(p + 0x268) += *(s32*)(p + 0x264);
                if (*(s32*)(p + 0x244) == 0) {
                    *(s32*)(p + 0x244) = 2;
                    (*(s32*)(p + 0x264))++;
                    if (*(s32*)(p + 0x264) > 2) {
                        *(s32*)(p + 0x264) = 0;
                    }
                }
            }
        } else {
            *(s32*)(p + 0x268) = sArrwFrames[(*(s32*)(p + 0x98) << 3) + *(s32*)(p + 0x258)];
        }
    }
}

#pragma opt_strength_reduction reset
#pragma opt_lifetimes reset
#pragma opt_propagation reset
extern "C" u8* fn_8020D58C();
extern "C" u8 fn_8020D6AC(void* slot, s32 room, void* pos, u32 id, const char* ext);
extern "C" u16 getMapCellType(void* pos, s32 room);
extern "C" u16 getMapTileId(void* pos, s32 room);
extern "C" char* GetAreaManager();
extern const char lbl_804662E8[];

static inline BOOL arrwTick(char* p) {
    if (*(u8*)(p + 0x238) == 0) {
        (*(s32*)(p + 0x240))++;
        if (*(s32*)(p + 0x240) > 0x14) {
            return TRUE;
        }
    }
    return FALSE;
}

// Tests whether the arrow is blocked at the given point and updates its tile-blocking timers.
extern "C" BOOL fn_8016636C(char* arrow, s32 room, void* point) {
    u32 arrowHandle = *(u32*)(arrow + 0x198);
    HitRectMgr* hitRects = (HitRectMgr*)fn_8020D58C();
    int lookupRoom = room;
    if (fn_8020D6AC(&hitRects->lists[hitRects->other], room, point, arrowHandle, lbl_804662E8) == 1) {
        return TRUE;
    }
    s32 tileKind = getMapCellType(point, room);
    s32 tileId = getMapTileId(point, room);
    if ((u32)(tileKind - 0x10) <= 7 || (tileId >= 0x140 && tileId <= 0x15f)) {
        *(s32*)(arrow + 0x23c) = 0;
        *(u8*)(arrow + 0x238) = 1;
        return FALSE;
    }
    if ((*(u16*)(arrow + 0x94) == 0 || *(u16*)(arrow + 0x94) == 4) && tileId >= 0x40 && tileId <= 0x9a) {
        return FALSE;
    }
    if ((u32)(tileId - 0x230) <= 1 || tileId == 0x234) {
        *(u8*)(arrow + 0x238) = 0;
        return FALSE;
    }
    if (tileKind != 0 && tileKind != 4 && tileKind != 5 && tileKind != 6 && tileKind != 7 && tileKind != 2 && tileKind != 3 &&
        tileKind != 0x50 && tileKind != 0xe && tileKind != 0xc && tileKind != 0x27 && tileKind != 0x28 && tileKind != 0x29 &&
        tileKind != 0x2a && tileKind != 0x2b && tileKind != 0x2c && tileKind != 0x2d && tileKind != 0x2e && tileKind != 0x2f &&
        tileKind != 0x20 && tileKind != 0xd && tileKind != 0x39 && tileKind != 0x3a && tileKind != 0x3b && tileKind != 0x4c &&
        tileKind != 0x4d && tileKind != 0x4e && tileKind != 0x4f && tileKind != 0x24) {
        if ((u32)(tileKind - 7) <= 1 || tileKind == 0xa) {
            if (*(s32*)(arrow + 0x98) == 1) {
                return FALSE;
            }
            return arrwTick(arrow);
        }
        if (tileKind == 6 || tileKind == 9 || tileKind == 0xb) {
            if (*(s32*)(arrow + 0x98) == 0) {
                return FALSE;
            }
            return arrwTick(arrow);
        }
        if (tileKind == 4) {
            if (*(s32*)(arrow + 0x98) == 2) {
                return FALSE;
            }
            return arrwTick(arrow);
        }
        if (tileKind == 5) {
            if (*(s32*)(arrow + 0x98) == 3) {
                return FALSE;
            }
            return arrwTick(arrow);
        }
        if (getMapTileId(point, lookupRoom) == 0x3a || getMapTileId(point, lookupRoom) == 0x3d) {
            *(u8*)(arrow + 0x238) = 0;
            return FALSE;
        }
        if (tileId == 0x14) {
            *(u8*)(arrow + 0x238) = 0;
            return FALSE;
        }
        if (tileKind == 0x25) {
            if (*(u8*)(arrow + 0x238) == 0 && *(u8*)(GetAreaManager() + 0x171) == 0) {
                return TRUE;
            }
            *(u8*)(arrow + 0x238) = 0;
            return FALSE;
        }
        if (tileKind == 0x26) {
            if (*(u8*)(arrow + 0x238) == 0 && *(u8*)(GetAreaManager() + 0x171) == 1) {
                return TRUE;
            }
            *(u8*)(arrow + 0x238) = 0;
            return FALSE;
        }
        if (*(u8*)(arrow + 0x238) == 0 && (tileKind != 0x22 || *(u8*)(GetAreaManager() + 0x170) == 1)) {
            return TRUE;
        }
        if (*(u8*)(arrow + 0x238) == 1) {
            return FALSE;
        }
    }
    if (*(u8*)(arrow + 0x238) == 1) {
        (*(s32*)(arrow + 0x23c))++;
        if (*(s32*)(arrow + 0x23c) > 0xb) {
            *(s32*)(arrow + 0x23c) = 0;
            *(u8*)(arrow + 0x238) = 0;
        }
    }
    return FALSE;
}

#include "JSystem/JAudio/JASFakeMatchFSA.h"
