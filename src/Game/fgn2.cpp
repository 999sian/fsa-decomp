// Functions imported from EverydaySimpleDev/FSA-Decomp (CC0).
// TU 80187144-8018A8D8 (FGN2). Remaining functions are not yet decompiled.
#include "Game/RegionalOffsets.h"
#include "types.h"
#include "Game/ItemBase.h"
#include "JSystem/JGeometry/Vec.h"

// from src/Game/stub_8018a6a0.cpp
extern void* gSoundMgr[2];

// fn_8018A6A0(this, a, b) - trivial 2-float pair setter.
extern "C" void fn_8018A6A0(void* thisObj, f32 a, f32 b) {
	char* p = (char*)thisObj;
	*(f32*)(p + 0x0) = a;
	*(f32*)(p + 0x4) = b;
}

// fn_8018A6AC() - returns the global sound-bank pointer.
extern "C" void* fn_8018A6AC(void) {
	return gSoundMgr[0];
}

// Small (inline-style) accessors.
extern char* gGameContext;
extern "C" void* GetParticleSystem(void* a);
extern "C" void* GetActorPool(void);
extern "C" void* fn_801F6884(void* mgr);
extern "C" void* fn_801F68E0(void* mgr);

extern "C" void Actor_SetPriority(char* p, s32 v) { *(s32*)(p + 0x108) = v; }
extern "C" u16 fn_8018A590(char* p) { return *(u16*)(p + 0x94); }
extern "C" void fn_8018A598(char* p, u8 v) { *(u8*)(p + 0x11c) = v; }
extern "C" void fn_8018A5A0(char* p, s32 v) { *(s32*)(p + 0x98) = v; }
extern "C" void fn_8018A5A8(char* p, u16 v) { *(u16*)(p + 0x94) = v; }
extern "C" u8 fn_8018A5B0(char* p) { return *(u8*)(p + 0x11c); }
extern "C" f32* Vec3_Set(f32* v, f32 x, f32 y, f32 z) { v[0] = x; v[1] = y; v[2] = z; return v; }
extern "C" void fn_8018A5C8(char* p, u8 v) { *(u8*)(p + 0xbb) = v; }
extern "C" void fn_8018A5D0(char* p) { *(u32*)(p + 0xf4) &= ~4; }
extern "C" void fn_8018A5E0(char* p) { *(u32*)(p + 0xf4) |= 4; }
extern "C" void* fn_8018A5F0(void* a) { return *(void**)((char*)GetParticleSystem(a) + 0xc); }
extern "C" BOOL fn_8018A614(s32 bit) { return (*(u8*)(gGameContext + 0x82) & (u8)(1 << bit)) != 0; }
extern "C" void* fn_8018A63C(void) { return fn_801F6884(GetActorPool()); }
extern "C" void* fn_8018A660(void) { return fn_801F68E0(GetActorPool()); }
extern "C" void Vec3_Copy(f32* dst, const f32* src) { dst[0] = src[0]; dst[1] = src[1]; dst[2] = src[2]; }

struct ActorVt_fgn2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void setShadow(s32 type, f32 x, f32 y);
    virtual u8 v9(f32 x, f32 y, f32 z);
};
extern "C" void Actor_PlaySound(void* this_, s32 p1, s32 p2);

extern "C" void fn_80187144(ActorVt_fgn2* this_) {
    Actor_PlaySound(this_, 0x40047, 0);
    this_->setShadow(*(s8*)((char*)this_ + 0x2ee), 8.0f, -16.0f);
}

extern "C" void* Archive10_GetResource(u32, const char*);
extern "C" void Actor_DrawTexture(void*, void*, DrawRec*, s32, f32, f32, f32);
extern const char lbl_804A1960[];
extern const f32 lbl_8053DFE8, lbl_8053DFEC, lbl_8053DFF0, lbl_8053DFF4, lbl_8053DFF8;
#pragma opt_propagation off
extern "C" void fn_801871A0(char* actor) {
    // Draw the selected FGN2 texture in a black pass and a scaled white pass.
    const char* effectData = lbl_804A1960;
    DrawRec draw;
    f32 offsetY = lbl_8053DFE8;
    f32 offsetX = offsetY;
    JGeometry::TVec3<f32> originalPosition(*(Vec*)(actor + 0xc));
    f32 matrix[3][4];
    void* texture;
    u8* tint = (u8*)&draw.w10;
    matrix[0][3] = offsetY;
    matrix[1][3] = offsetY;
    matrix[2][3] = offsetY;
    draw.b1f = 0;
    if (*(u32*)(actor + 0x90) != 0 && *(u32*)(actor + 0x90) != 1) {
        return;
    }
    *(f32*)(actor + 0x14) = lbl_8053DFE8;
    switch (*(s32*)(actor + 0x278)) {
    case 0: {
        const char* const* textureNames = (const char* const*)(effectData + 0xb0);
        texture = Archive10_GetResource('FGAN', textureNames[*(s32*)(actor + 0x26c)]);
        break;
    }
    case 1: {
        const char* const* textureNames = (const char* const*)(effectData + 0xf0);
        texture = Archive10_GetResource('FGAN', textureNames[*(s32*)(actor + 0x26c)]);
        const f32 (*textureOffsets)[2] = (const f32 (*)[2])(effectData + 0xc8);
        offsetX = textureOffsets[*(s32*)(actor + 0x26c)][0];
        offsetY = textureOffsets[*(s32*)(actor + 0x26c)][1];
        break;
    }
    case 2: {
        const char* const* textureNames = (const char* const*)(effectData + 0x104);
        texture = Archive10_GetResource('FGAN', textureNames[*(s32*)(actor + 0x26c)]);
        offsetY = lbl_8053DFEC;
        break;
    }
    case 3: {
        const char* const* textureNames = (const char* const*)(effectData + 0x124);
        texture = Archive10_GetResource('FGAN', textureNames[*(s32*)(actor + 0x26c)]);
        break;
    }
    }
    draw.mSubLayer = -2;
    draw.mLayer = 0;
    tint[0] = 0;
    tint[1] = 0;
    tint[2] = 0;
    tint[3] = (u8)(lbl_8053DFF0 * *(f32*)(actor + 0x290));
    matrix[0][0] = lbl_8053DFF4;
    matrix[0][1] = lbl_8053DFE8;
    matrix[0][2] = lbl_8053DFE8;
    matrix[1][0] = lbl_8053DFE8;
    matrix[1][1] = lbl_8053DFF8;
    matrix[1][2] = lbl_8053DFE8;
    matrix[2][0] = lbl_8053DFE8;
    matrix[2][1] = lbl_8053DFE8;
    matrix[2][2] = matrix[1][1];
    draw.mMatrix = matrix;
    Actor_DrawTexture(actor, texture, &draw, -1, offsetX, offsetY, lbl_8053DFE8);
    *(Vec*)(actor + 0xc) = originalPosition;
    draw.mSubLayer = *(u8*)(actor + 0x2ee);
    draw.w30 = 14;
    f32 verticalScale = *(f32*)(actor + 0x2cc);
    matrix[0][0] = *(f32*)(actor + 0x2c8);
    matrix[0][1] = lbl_8053DFE8;
    matrix[0][2] = lbl_8053DFE8;
    matrix[1][0] = lbl_8053DFE8;
    matrix[1][1] = verticalScale;
    matrix[1][2] = lbl_8053DFE8;
    matrix[2][0] = lbl_8053DFE8;
    matrix[2][1] = lbl_8053DFE8;
    matrix[2][2] = verticalScale;
    draw.mMatrix = matrix;
    tint[0] = 0xff;
    tint[1] = 0xff;
    tint[2] = 0xff;
    tint[3] = (u8)*(f32*)(actor + 0x290);
    Actor_DrawTexture(actor, texture, &draw, -1, offsetX, offsetY, lbl_8053DFE8);
}
#pragma opt_propagation reset
static u8 lbl_804C17A8[0x10];
extern s32 lbl_80539FB8;
extern s32 lbl_8053AB78;
extern s32 lbl_8053AB7C;
extern s32 lbl_8053AB80;
extern u8 lbl_80539FBC;
extern u8 lbl_8053AB84;
extern u16 lbl_80539FC0[4];
// Layout of lbl_804A1960 (timer and effect-id tables).
struct Fgn2Tbl {
    u8 pad00[0x30];
    s32 t30[6];
    s32 t48[5];
    s32 t5c[8];
    s32 t7c[5];
    u16 t90[4][2];
    u16 ta0[4][2];
};
extern const f32 lbl_8053DFE0, lbl_8053DFE4, lbl_8053DFFC, lbl_8053E000, lbl_8053E004, lbl_8053E008, lbl_8053E00C;
extern const f32 lbl_8053E010, lbl_8053E014, lbl_8053E018, lbl_8053E01C, lbl_8053E020, lbl_8053E024, lbl_8053E028;
extern const f32 lbl_8053E02C, lbl_8053E030, lbl_8053E034, lbl_8053E038, lbl_8053E03C, lbl_8053E040, lbl_8053E044;
extern const f32 lbl_8053E048, lbl_8053E04C, lbl_8053E050, lbl_8053E054, lbl_8053E058, lbl_8053E05C, lbl_8053E060;
extern const f32 lbl_8053E064, lbl_8053E068, lbl_8053E06C, lbl_8053E070, lbl_8053E074, lbl_8053E078, lbl_8053E07C;
extern const f32 lbl_8053E080, lbl_8053E084, lbl_8053E088, lbl_8053E08C, lbl_8053E090, lbl_8053E094, lbl_8053E098;
extern const f32 lbl_8053E09C, lbl_8053E0A0, lbl_8053E0A4;
extern "C" s32 SpawnParticleEffect(void* room, void* pos, u16 id, f32 f, s32 a, s32 b, s32 c, s32 d, s32 e);
extern "C" u16 fn_80189DEC(char* this_);
extern "C" void forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(void* mgr, void* emitter);
extern "C" void fn_801546F4(void*, void*);
extern "C" void fn_8017ECC0(void);
extern "C" void fn_8017EC70(void*, f32);
extern "C" void fn_8017ED08(void);
extern "C" void fn_80154718(void*);
extern "C" void fn_801F3D94(void*, s32);
extern "C" u8 fn_801F2FAC(void*);
extern "C" void fn_801546BC(void*);
extern "C" void ApproachClamped(f32*, f32, f32, f32);
extern "C" void fn_801545F0(void*, void*);
extern "C" void UpdateEmitterPosition(void*, void*, s32, s32, s32);
extern "C" void* fn_8017EC5C(void*, f32, f32, f32, f32);
extern "C" void fn_8017EC38(void*, void*);
extern "C" void fn_80154558(void*, void*);
extern "C" u8 fn_8017EB94(void*);
extern "C" void Sound_StopBgm(void*, s32);
extern "C" void fn_8022ADE4(void);
extern "C" void fn_8017EB44(void*);
extern "C" void fn_8017EB1C(f32);
extern "C" void Sound_StartBgm(void*, s32, s32, s32);
extern "C" void fn_8017EACC(void*, s32, s32, s32);
extern "C" f32 fn_80154744(void);
extern "C" s32 fn_8015465C(f32, f32);
extern "C" f32 fn_801544FC(s16);
extern "C" f32 fn_801544E4(s16);
extern "C" f32 fn_80154378(f32);
extern "C" s32 fn_801545E8(void*);
extern "C" void Actor_FindNearestPlayer(void*, s32, u16*, s32*, f32*, s32*, s32, s32);
extern "C" f32 fn_8015436C(f32);
extern "C" s32 fn_8015461C(void*);
extern "C" s32 fn_80154310(u32, s32, void*, s32, s32, s32);
extern "C" char* fn_8015445C(s32);
extern "C" void fn_801546D0(void*, void*);
extern "C" f32* fn_801544DC(char*);
extern "C" s32 GetPlayerLinkTargetIndex(s32);
extern "C" void fn_8017EAF8(char*, void*);
extern "C" s32 ClassifyBamAngleToQuadrant(u16);
extern "C" void fn_8017EAB4(void*);
extern "C" u8 IsOutsideAreaBounds(void*, s32, f32);
extern "C" void fn_80154590(void*, f32, f32, f32, f32);
extern "C" s32 fn_80154510(void*);
extern "C" u8 Actor_HitOverlappingPlayers(void*, s32, s32, s32);
extern "C" s32 Actor_FindOverlappingPlayer(void*, s32, s32, s32, s32);
extern "C" void fn_8023B6CC(s32);
extern "C" void PlayPlayerSoundByIndex(s32, s32);
extern "C" s32 fn_801F2718(void*, u32);
extern "C" u32 fn_801544C8(char*);
// FGN2's effect handles: one glow and one trail emitter per player.
struct Fgn2Emitters {
    /* 0x000 */ u8 pad0[0x2f4];
    /* 0x2F4 */ void* glow[4];
    /* 0x304 */ void* trail[4];
};
// Deletes one effect and clears the handle that held it.
static inline void fgn2DeleteEmitter(void** slot) {
    void* e = *slot;
    if (e != 0) {
        forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(((void* (*)(void))fn_8018A5F0)(), e);
        *slot = 0;
    }
}
// Deletes the glow and trail effects of every player.
static inline void fgn2DeleteAllEmitters(char* this_) {
    s32 i;
    void* e;
    for (i = 0; i < 4; i++, this_ += 4) {
        e = *(void**)(this_ + 0x2f4);
        if (e != 0) {
            forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(((void* (*)(void))fn_8018A5F0)(), e);
            *(void**)(this_ + 0x2f4) = 0;
        }
        e = *(void**)(this_ + 0x304);
        if (e != 0) {
            forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(((void* (*)(void))fn_8018A5F0)(), e);
            *(void**)(this_ + 0x304) = 0;
        }
    }
}
// How long each animation frame lasts, per animation, and the effects of each player's orb.
f32 fgn2Colors[4][3] = {{0.0f, 255.0f, 0.0f}, {255.0f, 0.0f, 0.0f}, {0.0f, 128.0f, 255.0f}, {200.0f, 0.0f, 200.0f}};
s32 fgn2HurtFrameTimes[6] = {4, 4, 4, 4, 2, 4};
s32 fgn2TurnFrameTimes[5] = {2, 2, 2, 2, 5};
s32 fgn2FloatFrameTimes[8] = {4, 4, 4, 4, 4, 4, 4, 4};
s32 fgn2FallFrameTimes[5] = {4, 4, 4, 8, 4};
u16 fgn2OrbEffects[4][2] = {{0x374, 0x375}, {0x378, 0x379}, {0x372, 0x373}, {0x376, 0x377}};
u16 fgn2BurstEffects[4][2] = {{0x368, 0x369}, {0x36c, 0x36d}, {0x366, 0x367}, {0x36a, 0x36b}};
#pragma push
#pragma opt_dead_assignments off
extern "C" void fn_80187530(char* this_) {
    JGeometry::TVec3f pos;
    JGeometry::TVec3f v54;
    f32 box[4];
    Vec save;
    f32 tmpbox[4];
    Vec one;
    f32 off[2];
    f32 dist;
    f32 z;
    s32 quad;
    u16 ang;
    s32 i;
    s32 hit;
    char* o;
    s32 k;
    char* other;
    fn_801546F4(box, this_ + 0x60);
    fn_8018A6A0(off, *(f32*)(this_ + 0x2bc), *(f32*)(this_ + 0x2c0));
    quad = -1;
    ang = 0;
    k = -1;
    Vec3_Copy(&pos.x, (f32*)(this_ + 0xc));
    pos.y -= lbl_8053DFFC;
    if (*(u32*)(this_ + 0x90) == 0) {
        *(s32*)(this_ + 0x108) = 10000;
        fn_8017ECC0();
    }
    if (((ActorVt_fgn2*)this_)->v9(lbl_8053DFE0, lbl_8053DFE4, lbl_8053E000)) {
        fn_8017EC70(this_ + 0xc, lbl_8053DFF4);
        fn_8017ED08();
        return;
    }
    fn_80154718(&pos);
    if (*(s32*)(this_ + 0x234) > 0) (*(s32*)(this_ + 0x234))--;
    if (*(s32*)(this_ + 0x238) > 0) (*(s32*)(this_ + 0x238))--;
    if (*(s32*)(this_ + 0x23c) > 0) (*(s32*)(this_ + 0x23c))--;
    if (*(s32*)(this_ + 0x240) > 0) (*(s32*)(this_ + 0x240))--;
    if (*(s32*)(this_ + 0x244) > 0) (*(s32*)(this_ + 0x244))--;
    if (*(s32*)(this_ + 0x248) > 0) (*(s32*)(this_ + 0x248))--;
    fn_801F3D94(this_, 0);
    if (*(s32*)(this_ + 0x230) == 0x16) {
        if (*(u32*)(this_ + 0x90) == 0 || *(u32*)(this_ + 0x90) == 1) {
            (*(s32*)(this_ + 0x250))++;
            if (*(s32*)(this_ + 0x250) > 250) {
                *(s32*)(this_ + 0x26c) = 5;
                *(f32*)(this_ + 0x280) = lbl_8053DFE8;
                *(s32*)(this_ + 0x234) = fgn2HurtFrameTimes[*(s32*)(this_ + 0x26c)];
                *(s32*)(this_ + 0x230) = 0x17;
                return;
            }
            if (fn_801F2FAC(this_)) {
                if (*(f32*)(this_ + 0x14) == lbl_8053DFE8 && *(s32*)(this_ + 0x254) != 0) {
                    *(s32*)(this_ + 0x26c) = 0;
                    *(s32*)(this_ + 0x254) = 0;
                    *(s32*)(this_ + 0x270) -= 10000 - *(s32*)(this_ + 0x108);
                    lbl_80539FB8 = *(s32*)(this_ + 0x270);
                    Actor_PlaySound(this_, 0x40046, 0);
                    if (*(s32*)(this_ + 0x270) <= 0 && *(u32*)(this_ + 0x90) == 0) {
                        *(s32*)(this_ + 0x230) = 0x19;
                    }
                }
                fn_801546BC(this_ + 0x3c);
            }
        }
    }
    if (*(u32*)(this_ + 0x90) == 0 || *(u32*)(this_ + 0x90) == 1) {
        ApproachClamped((f32*)(this_ + 0x3c), *(f32*)(this_ + 0x2b0), lbl_8053E004, lbl_8053DFF4);
        ApproachClamped((f32*)(this_ + 0x40), *(f32*)(this_ + 0x2b4), lbl_8053E004, lbl_8053DFF4);
        ApproachClamped((f32*)(this_ + 0x14), *(f32*)(this_ + 0x288), lbl_8053E004, *(f32*)(this_ + 0x280));
    }
    fn_801545F0(this_ + 0xc, this_ + 0x3c);
    if (*(void**)(this_ + 0x314) != 0) {
        UpdateEmitterPosition(*(void**)(this_ + 0x314), this_ + 0xc, 0, 1, 1);
    }

    switch (*(s32*)(this_ + 0x230)) {
    case 0:
        if (!lbl_80539FBC) {
            f32 left = lbl_8053E008;
            f32 right = lbl_8053E00C;
            fn_8017EC38(box, fn_8017EC5C(tmpbox, left, left, right, right));
            fn_80154558(box, off);
            fn_80154558(box + 2, off);
            if (!fn_8017EB94(box)) break;
        }
        if ((s32)fn_8018A660() == 0) break;
        if (!lbl_80539FBC) Sound_StopBgm(fn_8018A6AC(), 0x3c);
        fn_8022ADE4();
        *(f32*)(this_ + 0x280) = lbl_8053E010;
        *(s32*)(this_ + 0x26c) = 0;
        *(s32*)(this_ + 0x234) = 0;
        *(s32*)(this_ + 0x250) = 0;
        lbl_8053AB80 = 0;
        *(f32*)(this_ + 0x28c) = lbl_8053DFE8;
        *(s32*)(this_ + 0x278) = 2;
        *(s32*)(this_ + 0x230) = 1;
    case 1:
        Vec3_Copy(&pos.x, (f32*)(this_ + 0xc));
        pos.y -= lbl_8053DFFC;
        if (!lbl_80539FBC) {
            fn_8017EB44(&pos);
            fn_8017EB1C(lbl_8053E014);
            (*(s32*)(this_ + 0x250))++;
            if (*(s32*)(this_ + 0x250) < 100) break;
            if (*(s32*)(this_ + 0x250) == 100) {
                Actor_PlaySound(this_, 0x40074, 0);
                SpawnParticleEffect(*(void**)(this_ + 4), this_ + 0xc, 0x362, lbl_8053DFF4, 0, 4, 0, 0, 1);
                SpawnParticleEffect(*(void**)(this_ + 4), this_ + 0xc, 0x363, lbl_8053DFF4, 0, 4, 0, 0, 1);
                SpawnParticleEffect(*(void**)(this_ + 4), this_ + 0xc, 0x364, lbl_8053DFF4, 0, 4, 0, 0, 1);
                SpawnParticleEffect(*(void**)(this_ + 4), this_ + 0xc, 0x365, lbl_8053DFF4, 0, 4, 0, 0, 1);
            }
        } else {
            fn_8017EC70(&pos, lbl_8053DFF4);
        }
        *(s32*)(this_ + 0x250) = 0;
        *(s32*)(this_ + 0x230) = 2;
    case 2:
        if (!lbl_80539FBC) {
            Vec3_Copy(&pos.x, (f32*)(this_ + 0xc));
            pos.y -= lbl_8053DFFC;
            fn_8017EB44(&pos);
            fn_8017EB1C(lbl_8053E014);
            (*(s32*)(this_ + 0x250))++;
            if (*(s32*)(this_ + 0x250) < 300) break;
        } else {
            Vec3_Copy(&pos.x, (f32*)(this_ + 0xc));
            pos.y -= lbl_8053DFFC;
            fn_8017EC70(&pos, lbl_8053DFF4);
        }
        *(f32*)(this_ + 0x2cc) = lbl_8053E018;
        *(f32*)(this_ + 0x2c8) = lbl_8053DFE8;
        *(s32*)(this_ + 0x250) = 0;
        *(s32*)(this_ + 0x230) = 3;
    case 3:
        Vec3_Copy(&pos.x, (f32*)(this_ + 0xc));
        pos.y -= lbl_8053DFFC;
        fn_8017EB44(&pos);
        fn_8017EB1C(lbl_8053E014);
        ApproachClamped((f32*)(this_ + 0x290), lbl_8053E01C, lbl_8053E020, lbl_8053E018);
        ApproachClamped((f32*)(this_ + 0x2cc), lbl_8053DFF4, lbl_8053E004, lbl_8053E024);
        ApproachClamped((f32*)(this_ + 0x2c8), lbl_8053DFF4, lbl_8053E004, lbl_8053E028);
        if (*(f32*)(this_ + 0x2c8) >= lbl_8053E02C && *(f32*)(this_ + 0x290) >= lbl_8053E030) {
            Vec3_Copy((f32*)(this_ + 0x2c8), Vec3_Set(&one.x, lbl_8053DFF4, lbl_8053DFF4, lbl_8053DFF4));
            *(f32*)(this_ + 0x290) = lbl_8053E01C;
            *(s32*)(this_ + 0x250) = 0;
            *(s32*)(this_ + 0x238) = 1;
            if (!lbl_80539FBC) *(s32*)(this_ + 0x238) = 50;
            *(s32*)(this_ + 0x264) = 0;
            lbl_8053AB84 = 0;
            lbl_8053AB7C = 0;
            lbl_8053AB78 = 1;
            *(s32*)(this_ + 0x230) = 4;
        }
        break;
    case 4:
        Vec3_Copy(&pos.x, (f32*)(this_ + 0xc));
        pos.y -= lbl_8053DFFC;
        fn_8017EB44(&pos);
        fn_8017EB1C(lbl_8053E014);
        if (*(s32*)(this_ + 0x238) != 0) break;
        i = 1;
        while (i < 4) {
            s32 h = fn_80154310('FGN2', fn_8015461C(this_), this_ + 0xc, (i << 4) | 1, -1, -1);
            if (h < 0) continue;
            char* o = fn_8015445C(h);
            if (o == 0) continue;
            if (fn_8018A5B0(o) != 1) continue;
            lbl_8053AB7C++;
            Vec3_Copy((f32*)(o + 0x2e0), (f32*)(this_ + 0x2e0));
            Vec3_Copy((f32*)(o + 0x2bc), (f32*)(this_ + 0x2bc));
            *(s32*)(o + 0x260) = *(s32*)(this_ + 0x260);
            if ((u8)fn_8018A614(i)) {
                lbl_8053AB78++;
            } else {
                *(s32*)(o + 0x264) = 1;
            }
            i++;
        }
        *(s32*)(this_ + 0x23c) = 0;
        if (!lbl_80539FBC) {
            Actor_PlaySound(this_, 0x40042, 0);
            *(s32*)(this_ + 0x23c) = 100;
        }
        *(s32*)(this_ + 0x230) = 5;
        break;
    case 5:
        *(f32*)(this_ + 0x280) = lbl_8053E010;
        *(s32*)(this_ + 0x26c) = 0;
        *(s32*)(this_ + 0x234) = 0;
        *(s32*)(this_ + 0x238) = 0;
        *(f32*)(this_ + 0x28c) = lbl_8053DFE8;
        *(f32*)(this_ + 0x2ac) = lbl_8053DFE8;
        *(s32*)(this_ + 0x278) = 2;
        *(s32*)(this_ + 0x230) = 6;
    case 6:
        if (*(u32*)(this_ + 0x90) == 0) {
            Vec3_Copy(&pos.x, (f32*)(this_ + 0xc));
            pos.x = *(f32*)(this_ + 0x2bc);
            pos.x -= lbl_8053DFE0;
            pos.y -= lbl_8053DFFC;
            fn_8017EB44(&pos);
            fn_8017EB1C(lbl_8053E014);
            if (*(s32*)(this_ + 0x23c) == 0 && lbl_8053AB80 == 0) {
                lbl_8053AB80 = 1;
                break;
            }
            if (*(f32*)(this_ + 0x2ac) > lbl_8053E034 && lbl_8053AB80 == 1) {
                if (!lbl_80539FBC) Actor_PlaySound(this_, 0x40043, 0);
                lbl_8053AB80 = 2;
                break;
            }
        }
        ApproachClamped((f32*)(this_ + 0x290), lbl_8053E01C, lbl_8053E020, lbl_8053E018);
        ApproachClamped((f32*)(this_ + 0xc), *(f32*)(this_ + 0x2d4), lbl_8053E020, lbl_8053E018);
        ApproachClamped((f32*)(this_ + 0x2ac), lbl_8053DFF4, lbl_8053E028, lbl_8053E028);
        if (lbl_8053AB80 != 2) break;
        if (*(s32*)(this_ + 0x238) == 0) {
            if (!lbl_80539FBC) {
                if (*(s32*)(this_ + 0x234) != 0) break;
                *(s32*)(this_ + 0x234) = fgn2TurnFrameTimes[*(s32*)(this_ + 0x26c)];
                *(s32*)(this_ + 0x278) = 1;
                (*(s32*)(this_ + 0x26c))++;
                if (*(s32*)(this_ + 0x26c) == 4) *(s32*)(this_ + 0x238) = 40;
            } else {
                *(s32*)(this_ + 0x238) = 2;
            }
        } else if (*(s32*)(this_ + 0x238) == 1) {
            if (!lbl_80539FBC) Sound_StartBgm(fn_8018A6AC(), 0x1000004, 0, 0);
            lbl_80539FBC = 1;
            *(s32*)(this_ + 0x230) = 7;
        }
        break;
    case 7:
        if (*(s32*)(this_ + 0x234) != 0) break;
        (*(s32*)(this_ + 0x26c))--;
        *(s32*)(this_ + 0x234) = fgn2TurnFrameTimes[*(s32*)(this_ + 0x26c)];
        if (*(s32*)(this_ + 0x26c) >= 0) break;
        if (*(u32*)(this_ + 0x90) == 0) fn_8018A63C();
        *(s32*)(this_ + 0x26c) = 0;
        *(s32*)(this_ + 0x278) = 2;
        *(s32*)(this_ + 0x230) = 8;
    case 8:
        *(s32*)(this_ + 0x248) = 120;
        if (*(void**)(this_ + 0x314) == 0) {
            *(s32*)(this_ + 0x314) = SpawnParticleEffect(*(void**)(this_ + 4), this_ + 0xc, 0x380, lbl_8053DFF4, 0, 0, 0, 0, 1);
            if (*(void**)(this_ + 0x314) != 0) {
                fn_8017EACC(*(void**)(this_ + 0x314), (s32)*(f32*)(this_ + 0x294), (s32)*(f32*)(this_ + 0x298), (s32)*(f32*)(this_ + 0x29c));
            }
        }
        *(s32*)(this_ + 0x238) = (s32)(lbl_8053E03C * fn_80154744() + lbl_8053E038);
        if (*(s32*)(this_ + 0x268) >= 0) {
            ((s32*)lbl_804C17A8)[*(s32*)(this_ + 0x268)] = 0;
            *(s32*)(this_ + 0x23c) = 0;
        }
        *(s32*)(this_ + 0x268) = -1;
        *(f32*)(this_ + 0x280) = lbl_8053E010;
        *(s32*)(this_ + 0x26c) = 0;
        *(s32*)(this_ + 0x234) = fgn2FloatFrameTimes[*(s32*)(this_ + 0x26c)];
        if (*(f32*)(this_ + 0x28c) == lbl_8053DFE8) *(f32*)(this_ + 0x28c) = lbl_8053E024;
        *(s32*)(this_ + 0x278) = 2;
        *(s32*)(this_ + 0x230) = 9;
    case 9: {
        s16 a;
    f32 dy;
        f32 dx;
        ApproachClamped((f32*)(this_ + 0x290), lbl_8053E01C, lbl_8053DFF4, lbl_8053E040);
        if (*(s32*)(this_ + 0x234) == 0) {
            (*(s32*)(this_ + 0x26c))++;
            if (*(s32*)(this_ + 0x26c) > 7) *(s32*)(this_ + 0x26c) = 0;
            *(s32*)(this_ + 0x234) = fgn2FloatFrameTimes[*(s32*)(this_ + 0x26c)];
        }
        dx = *(f32*)(this_ + 0x2bc) - *(f32*)(this_ + 0xc);
        dy = *(f32*)(this_ + 0x2c0) - *(f32*)(this_ + 0x10);
        if (*(f32*)(this_ + 0x14) >= lbl_8053DFFC) {
            a = fn_8015465C(dx, dy) + (s32)(lbl_8053E044 - lbl_8053E048 * fn_80154744());
#if defined(__MWERKS__)
            // Retail reads the low 16 bits of the angle directly from the return register.
            if (*(s32*)(this_ + 0x250) != 0) a = ((s16 (*)(f32, f32))fn_8015465C)(dx, dy);
#else
            if (*(s32*)(this_ + 0x250) != 0) a = (s16)fn_8015465C(dx, dy);
#endif
            if (*(s32*)(this_ + 0x23c) == 0) {
                f32 r;
                *(f32*)(this_ + 0x2b0) = lbl_8053E010 * fn_801544FC(a);
                *(f32*)(this_ + 0x2b4) = lbl_8053E010 * fn_801544E4(a);
                r = fn_80154744();
                *(s32*)(this_ + 0x23c) = (s32)(lbl_8053E000 * r + lbl_8053E000);
            }
        }
        if (fn_80154378(dx * dx + dy * dy) > lbl_8053E04C) {
            if (*(s32*)(this_ + 0x250) == 0) {
                fn_801546BC(this_ + 0x2b0);
                *(s32*)(this_ + 0x250) = 1;
            }
        } else {
            *(s32*)(this_ + 0x250) = 0;
        }
        if (*(s32*)(this_ + 0x248) == 0) {
            Actor_FindNearestPlayer(this_, fn_801545E8(this_), &ang, &quad, &dist, 0, 0, 0);
            if (quad >= 0 && dist < lbl_8053E000) *(s32*)(this_ + 0x230) = 0x11;
        }
        if (*(s32*)(this_ + 0x238) != 0) break;
        *(s32*)(this_ + 0x268) = (s32)(lbl_8053E050 * fn_80154744());
        switch (lbl_8053AB7C) {
        case 3:
            for (i = 0; i < 4; i++) {
                if (((s32*)lbl_804C17A8)[*(s32*)(this_ + 0x268)] == 0) {
                    *(f32*)(this_ + 0x2d4) = *(f32*)(this_ + 0x2bc);
                    *(f32*)(this_ + 0x2d4) += lbl_8053E054 - lbl_8053E058 * (f32)*(s32*)(this_ + 0x268);
                    *(f32*)(this_ + 0x2d8) = *(f32*)(this_ + 0x2c0) - lbl_8053E05C;
                    ((s32*)lbl_804C17A8)[*(s32*)(this_ + 0x268)] = 1;
                    *(s32*)(this_ + 0x230) = 10;
                    break;
                }
                (*(s32*)(this_ + 0x268))++;
                *(s32*)(this_ + 0x268) &= 3;
            }
            break;
        case 2:
            if (*(s32*)(this_ + 0x268) > 2) *(s32*)(this_ + 0x268) = (s32)(lbl_8053E060 * fn_80154744());
            for (i = 0; i < 3; i++) {
                if (((s32*)lbl_804C17A8)[*(s32*)(this_ + 0x268)] == 0) {
                    *(f32*)(this_ + 0x2d4) = *(f32*)(this_ + 0x2bc);
                    *(f32*)(this_ + 0x2d4) += lbl_8053E064 - lbl_8053E068 * (f32)*(s32*)(this_ + 0x268);
                    *(f32*)(this_ + 0x2d8) = *(f32*)(this_ + 0x2c0) - lbl_8053E05C;
                    ((s32*)lbl_804C17A8)[*(s32*)(this_ + 0x268)] = 1;
                    *(s32*)(this_ + 0x230) = 10;
                    break;
                }
                (*(s32*)(this_ + 0x268))++;
                if (*(s32*)(this_ + 0x268) > 2) *(s32*)(this_ + 0x268) = 0;
            }
            break;
        case 1:
            if (*(s32*)(this_ + 0x268) > 1) *(s32*)(this_ + 0x268) = (s32)(lbl_8053E06C * fn_80154744());
            for (i = 0; i < 2; i++) {
                if (((s32*)lbl_804C17A8)[*(s32*)(this_ + 0x268)] == 0) {
                    if (*(s32*)(this_ + 0x268) == 0) {
                        *(f32*)(this_ + 0x2d4) = lbl_8053E070 + *(f32*)(this_ + 0x2bc);
                    } else {
                        *(f32*)(this_ + 0x2d4) = lbl_8053E074 + *(f32*)(this_ + 0x2bc);
                    }
                    *(f32*)(this_ + 0x2d8) = *(f32*)(this_ + 0x2c0) - lbl_8053E05C;
                    ((s32*)lbl_804C17A8)[*(s32*)(this_ + 0x268)] = 1;
                    *(s32*)(this_ + 0x230) = 10;
                    break;
                }
                (*(s32*)(this_ + 0x268))++;
                if (*(s32*)(this_ + 0x268) > 1) *(s32*)(this_ + 0x268) = 0;
            }
            break;
        default:
            *(f32*)(this_ + 0x2d4) = *(f32*)(this_ + 0x2bc);
            *(f32*)(this_ + 0x2d8) = *(f32*)(this_ + 0x2c0) - lbl_8053E05C;
            *(s32*)(this_ + 0x230) = 10;
            break;
        }
        break;
    }
    case 10:
        *(f32*)(this_ + 0x2b0) = lbl_8053DFE8;
        *(f32*)(this_ + 0x2b4) = lbl_8053DFE8;
        fn_801546BC(this_ + 0x3c);
        *(s32*)(this_ + 0x230) = 11;
    case 11:
        ApproachClamped((f32*)(this_ + 0xc), *(f32*)(this_ + 0x2d4), lbl_8053E020, lbl_8053E078 * fn_8015436C(*(f32*)(this_ + 0xc) - *(f32*)(this_ + 0x2d4)));
        ApproachClamped((f32*)(this_ + 0x10), *(f32*)(this_ + 0x2d8), lbl_8053E020, lbl_8053E078 * fn_8015436C(*(f32*)(this_ + 0x10) - *(f32*)(this_ + 0x2d8)));
        if (fn_8015436C(*(f32*)(this_ + 0xc) - *(f32*)(this_ + 0x2d4)) > lbl_8053E010) break;
        if (fn_8015436C(*(f32*)(this_ + 0x10) - *(f32*)(this_ + 0x2d8)) > lbl_8053E010) break;
        *(s32*)(this_ + 0x26c) = 0;
        *(u16*)(this_ + 0x2ec) = 0;
        *(s32*)(this_ + 0x230) = 12;
    case 12: {
        s32 kind;
        s32 sel;
        char* o;
        Vec3_Copy(&pos.x, (f32*)(this_ + 0xc));
        pos.x -= lbl_8053E07C;
        pos.y -= lbl_8053E080;
        pos.z = lbl_8053DFE8;
        kind = 10;
        if (*(s32*)(this_ + 0x264) != 0) kind = 11;
        sel = ((s32 (*)(char*))fn_80189DEC)(this_);
        *(s32*)(this_ + 0x274) = fn_80154310('FGN2', fn_8015461C(this_), &pos, (sel << 4) | kind, -1, -1);
        if (*(s32*)(this_ + 0x274) < 0) break;
        *(s32*)(this_ + 0x278) = 2;
        *(s32*)(this_ + 0x238) = 40;
        o = fn_8015445C(*(s32*)(this_ + 0x274));
        if (o == 0) break;
        *(s32*)(this_ + 0x258) = -1;
        Actor_PlaySound(this_, 0x3002c, 0);
        *(s32*)(o + 0x274) = fn_801545E8(this_);
        *(s32*)(this_ + 0x230) = 13;
        break;
    }
    case 13:
        if (*(s32*)(this_ + 0x238) != 0) break;
        *(s32*)(this_ + 0x250) = 0;
        *(s32*)(this_ + 0x26c) = 0;
        *(s32*)(this_ + 0x234) = fgn2TurnFrameTimes[*(s32*)(this_ + 0x26c)];
        if (*(s32*)(this_ + 0x274) >= 0) {
            o = fn_8015445C(*(s32*)(this_ + 0x274));
            *(s32*)(this_ + 0x278) = 1;
            if (o != 0) {
                fn_801546D0(&save, this_ + 0xc);
                Actor_PlaySound(this_, 0x40043, 0);
                fn_801546BC(&v54);
                Vec3_Copy((f32*)(this_ + 0xc), fn_801544DC(o));
                if (*(s32*)(this_ + 0x27c) != *(u16*)(this_ + 0x94) &&
                    *(s32*)(this_ + 0x27c) != GetPlayerLinkTargetIndex(*(u16*)(this_ + 0x94)) &&
                    *(u16*)(this_ + 0x94) != GetPlayerLinkTargetIndex(*(s32*)(this_ + 0x27c))) {
                    *(u16*)(this_ + 0x94) = *(s32*)(this_ + 0x27c);
                }
                if (*(s32*)(this_ + 0x258) >= 0) {
                    fn_80189DEC(this_);
                    SpawnParticleEffect(*(void**)(this_ + 4), fn_801544DC(o), lbl_80539FC0[*(u16*)(this_ + 0x94)], lbl_8053DFF4, 1, 2, 0, 0, 1);
                } else {
                    *(s32*)(this_ + 0x258) = (s32)(lbl_8053E06C * fn_80154744());
                }
                Actor_FindNearestPlayer(this_, fn_801545E8(this_), &ang, &quad, 0, 0, *(u16*)(this_ + 0x94), 2);
                Vec3_Copy((f32*)(this_ + 0xc), &save.x);
                if (*(s32*)(this_ + 0x258) != 0) {
                    ang -= *(u16*)(this_ + 0x2ec);
                } else {
                    ang += *(u16*)(this_ + 0x2ec);
                }
                (*(s32*)(this_ + 0x258))++;
                *(s32*)(this_ + 0x258) &= 1;
                *(u16*)(this_ + 0x2ec) = 0x800;
                fn_801546BC(&v54);
                v54.x = *(f32*)(this_ + 0x28c) * fn_801544FC(ang);
                v54.y = *(f32*)(this_ + 0x28c) * fn_801544E4(ang);
                *(u8*)(o + 0x2ef) = 0;
                fn_8018A5A8(o, *(u16*)(this_ + 0x94));
                fn_8017EAF8(o, &v54);
                fn_8018A5A0(o, ClassifyBamAngleToQuadrant(ang));
            } else {
                *(s32*)(this_ + 0x274) = -1;
            }
            *(s32*)(this_ + 0x230) = 14;
        } else {
            *(s32*)(this_ + 0x230) = 8;
        }
        break;
    case 14:
        if (*(s32*)(this_ + 0x26c) >= 4) break;
        if (*(s32*)(this_ + 0x234) != 0) break;
        *(s32*)(this_ + 0x234) = fgn2TurnFrameTimes[*(s32*)(this_ + 0x26c)];
        (*(s32*)(this_ + 0x26c))++;
        if (*(s32*)(this_ + 0x26c) == 4) {
            *(s32*)(this_ + 0x234) = 20;
            *(s32*)(this_ + 0x230) = 15;
        }
        break;
    case 15:
        if (*(s32*)(this_ + 0x234) != 0) break;
        *(s32*)(this_ + 0x230) = 16;
    case 16:
        Actor_FindNearestPlayer(this_, fn_801545E8(this_), &ang, &quad, &dist, 0, 0, 0);
        if (quad >= 0 && dist < lbl_8053E000) {
            *(s32*)(this_ + 0x230) = 0x11;
            break;
        }
        if (*(s32*)(this_ + 0x274) >= 0) {
            if (fn_8015445C(*(s32*)(this_ + 0x274)) == 0) {
                *(s32*)(this_ + 0x274) = -1;
                *(s32*)(this_ + 0x230) = 8;
                break;
            }
        } else {
            *(s32*)(this_ + 0x230) = 8;
            break;
        }
        if (*(s32*)(this_ + 0x234) != 0) break;
        if (*(s32*)(this_ + 0x278) == 1) {
            (*(s32*)(this_ + 0x26c))--;
            if (*(s32*)(this_ + 0x26c) < 0) {
                *(s32*)(this_ + 0x26c) = 0;
                *(s32*)(this_ + 0x278) = 2;
            }
            *(s32*)(this_ + 0x234) = fgn2TurnFrameTimes[*(s32*)(this_ + 0x26c)];
        } else {
            (*(s32*)(this_ + 0x26c))++;
            if (*(s32*)(this_ + 0x26c) > 7) *(s32*)(this_ + 0x26c) = 0;
            *(s32*)(this_ + 0x234) = fgn2FloatFrameTimes[*(s32*)(this_ + 0x26c)];
        }
        break;
    case 20:
        *(s32*)(this_ + 0x26c) = 0;
        *(s32*)(this_ + 0x234) = fgn2FallFrameTimes[*(s32*)(this_ + 0x26c)];
        ((s32*)lbl_804C17A8)[0] = 0;
        ((s32*)lbl_804C17A8)[1] = 0;
        ((s32*)lbl_804C17A8)[2] = 0;
        ((s32*)lbl_804C17A8)[3] = 0;
        Vec3_Copy(&pos.x, (f32*)(this_ + 0xc));
        if (*(void**)(this_ + 0x314) != 0) {
            fn_8017EAB4(*(void**)(this_ + 0x314));
            *(void**)(this_ + 0x314) = 0;
        }
        if ((s32)fn_8018A660() == 0) break;
        if (*(s32*)(this_ + 0x260) < 2) {
            fn_80154310('GOLD', fn_8015461C(this_), this_ + 0xc, 0x63, -1, -1);
            (*(s32*)(this_ + 0x260))++;
        }
        SpawnParticleEffect(*(void**)(this_ + 4), &pos, 0x370, lbl_8053DFF4, 0, 1, 0, 0, 1);
        SpawnParticleEffect(*(void**)(this_ + 4), &pos, 0x371, lbl_8053DFF4, 0, 1, 0, 0, 1);
        *(s32*)(this_ + 0x234) = 10;
        *(s32*)(this_ + 0x278) = 3;
        *(s32*)(this_ + 0x230) = 0x15;
    case 21:
        Vec3_Copy(&pos.x, (f32*)(this_ + 0xc));
        pos.y -= lbl_8053E084;
        fn_8017EC70(&pos, lbl_8053DFF4);
        if (*(s32*)(this_ + 0x234) != 0) break;
        if (*(s32*)(this_ + 0x26c) < 4) {
            (*(s32*)(this_ + 0x26c))++;
            *(s32*)(this_ + 0x234) = fgn2FallFrameTimes[*(s32*)(this_ + 0x26c)];
            break;
        }
        *(f32*)(this_ + 0x288) = lbl_8053DFE8;
        *(s32*)(this_ + 0x26c) = 0;
        *(s32*)(this_ + 0x278) = 0;
        *(s32*)(this_ + 0x234) = fgn2HurtFrameTimes[*(s32*)(this_ + 0x26c)];
        *(f32*)(this_ + 0x280) = lbl_8053E024;
        *(s32*)(this_ + 0x250) = 0;
        *(s32*)(this_ + 0x254) = 0;
        fn_8018A63C();
        *(s32*)(this_ + 0x230) = 0x16;
        break;
    case 17:
        fn_801546BC(this_ + 0x2b0);
        fn_801546BC(this_ + 0x3c);
        *(s32*)(this_ + 0x26c) = 0;
        *(s32*)(this_ + 0x234) += 30;
        Vec3_Copy(&pos.x, (f32*)(this_ + 0xc));
        pos.x -= lbl_8053E07C;
        pos.y -= lbl_8053E088;
        SpawnParticleEffect(*(void**)(this_ + 4), &pos, 0xcb, lbl_8053E010, 1, 5, 0, 0, 1);
        SpawnParticleEffect(*(void**)(this_ + 4), &pos, 0xcc, lbl_8053E010, 1, 5, 0, 0, 1);
        *(s32*)(this_ + 0x25c) = 0;
        *(s32*)(this_ + 0x230) = 0x12;
    case 18:
        if (*(s32*)(this_ + 0x234) == 0) {
            *(s32*)(this_ + 0x278) = 1;
            fn_80154590(this_ + 0x60, lbl_8053DFE4, lbl_8053E08C, lbl_8053E04C, lbl_8053E090);
            if (*(s32*)(this_ + 0x26c) == 0) {
                Actor_PlaySound(this_, 0x40043, 0);
                Actor_FindNearestPlayer(this_, fn_801545E8(this_), &ang, &quad, 0, 0, 0, 0);
                if (quad < 0) {
                    *(s32*)(this_ + 0x230) = 8;
                    break;
                }
                *(f32*)(this_ + 0x3c) = lbl_8053E094 * fn_801544FC(ang);
                *(f32*)(this_ + 0x40) = lbl_8053E094 * fn_801544E4(ang);
            }
            (*(s32*)(this_ + 0x26c))++;
            *(s32*)(this_ + 0x234) = fgn2TurnFrameTimes[*(s32*)(this_ + 0x26c)];
            if (*(s32*)(this_ + 0x26c) == 4) {
                *(s32*)(this_ + 0x234) = 50;
                *(s32*)(this_ + 0x230) = 0x13;
            }
        }
        if (*(s32*)(this_ + 0x278) == 1) {
            Vec3_Copy(&pos.x, (f32*)(this_ + 0xc));
            *(f32*)(this_ + 0x10) -= *(f32*)(this_ + 0x14);
            *(f32*)(this_ + 0x14) = lbl_8053DFE8;
            Actor_HitOverlappingPlayers(this_, fn_80154510(this_), -1, 6);
            Vec3_Copy((f32*)(this_ + 0xc), &pos.x);
        }
        break;
    case 19:
        if (*(s32*)(this_ + 0x234) != 0) {
            if (((u8 (*)(void*, f32, s32))IsOutsideAreaBounds)(this_ + 0xc, lbl_8053E098, *(s32*)(this_ + 4))) {
                fn_801546BC(this_ + 0x2b0);
                fn_801546BC(this_ + 0x3c);
            }
            break;
        }
        if (fn_8015436C(*(f32*)(this_ + 0x3c) - *(f32*)(this_ + 0x2b0)) > lbl_8053E028) break;
        if (fn_8015436C(*(f32*)(this_ + 0x40) - *(f32*)(this_ + 0x2b4)) > lbl_8053E028) break;
        (*(s32*)(this_ + 0x26c))--;
        if (*(s32*)(this_ + 0x26c) >= 0) {
            *(s32*)(this_ + 0x234) = fgn2TurnFrameTimes[*(s32*)(this_ + 0x26c)];
            break;
        }
        *(s32*)(this_ + 0x26c) = 0;
        fn_80154590(this_ + 0x60, lbl_8053DFE4, lbl_8053E08C, lbl_8053E084, lbl_8053DFFC);
        *(s32*)(this_ + 0x26c) = 0;
        *(s32*)(this_ + 0x234) = fgn2FloatFrameTimes[*(s32*)(this_ + 0x26c)];
        *(f32*)(this_ + 0x28c) = lbl_8053E024;
        *(s32*)(this_ + 0x278) = 2;
        *(s32*)(this_ + 0x230) = 8;
        break;
    case 22:
        if (*(f32*)(this_ + 0x14) < lbl_8053E028) *(f32*)(this_ + 0x14) = lbl_8053DFE8;
        if (*(s32*)(this_ + 0x254) == 0) {
            if (*(s32*)(this_ + 0x26c) < 5) {
                if (*(s32*)(this_ + 0x234) != 0) break;
                (*(s32*)(this_ + 0x26c))++;
                *(s32*)(this_ + 0x234) = fgn2HurtFrameTimes[*(s32*)(this_ + 0x26c)];
                break;
            }
            *(s32*)(this_ + 0x254) = 1;
            break;
        }
        if ((*(s32*)(this_ + 0x250) & 0x1f) == 0) Actor_PlaySound(this_, 0x40045, 0);
        if (*(s32*)(this_ + 0x234) != 0) break;
        *(s32*)(this_ + 0x26c) ^= 1;
        if (*(s32*)(this_ + 0x26c) == 4) {
            *(s32*)(this_ + 0x234) = 4;
        } else {
            *(s32*)(this_ + 0x234) = 8;
        }
        break;
    case 23:
        if (*(s32*)(this_ + 0x234) == 0) {
            (*(s32*)(this_ + 0x26c))--;
            *(s32*)(this_ + 0x234) = fgn2HurtFrameTimes[*(s32*)(this_ + 0x26c)];
            *(f32*)(this_ + 0x280) = lbl_8053DFF4;
        }
        if (*(s32*)(this_ + 0x26c) > 0) break;
        *(f32*)(this_ + 0x28c) = lbl_8053DFE8;
        *(s32*)(this_ + 0x250) = 0;
        *(s32*)(this_ + 0x230) = 0x18;
        break;
    case 24:
        ApproachClamped((f32*)(this_ + 0x2cc), lbl_8053E018, lbl_8053E004, lbl_8053E024);
        ApproachClamped((f32*)(this_ + 0x2c8), lbl_8053DFE8, lbl_8053E004, lbl_8053E028);
        if (*(f32*)(this_ + 0x2c8) < lbl_8053E028) {
            Vec3_Copy((f32*)(this_ + 0xc), (f32*)(this_ + 0x2e0));
            Vec3_Copy((f32*)(this_ + 0x2d4), (f32*)(this_ + 0xc));
            *(f32*)(this_ + 0x290) = lbl_8053DFE8;
            *(s32*)(this_ + 0x230) = 0;
        }
        break;
    case 29: {
        s32 h;
        char* spawned;
        s16 shotAngle;
        char* owner;
        if (*(u32*)(this_ + 0x90) != 11) {
            for (i = 0; i < 4; i++) {
                if (i != *(u16*)(this_ + 0x94)) {
                    if (((Fgn2Emitters*)this_)->glow[i] != 0) fn_8018A5E0((char*)((Fgn2Emitters*)this_)->glow[i]);
                    if (((Fgn2Emitters*)this_)->trail[i] != 0) fn_8018A5E0((char*)((Fgn2Emitters*)this_)->trail[i]);
                } else {
                    if (((Fgn2Emitters*)this_)->glow[i] != 0) fn_8018A5D0((char*)((Fgn2Emitters*)this_)->glow[i]);
                    if (((Fgn2Emitters*)this_)->trail[i] != 0) fn_8018A5D0((char*)((Fgn2Emitters*)this_)->trail[i]);
                }
            }
        }
        if (*(f32*)(this_ + 0x3c) == lbl_8053DFE8 && *(f32*)(this_ + 0x40) == lbl_8053DFE8) break;
        for (i = 0; i < 4; i++) {
            if (((Fgn2Emitters*)this_)->glow[i] != 0) UpdateEmitterPosition(((Fgn2Emitters*)this_)->glow[i], this_ + 0xc, 1, 2, 1);
            if (((Fgn2Emitters*)this_)->trail[i] != 0) UpdateEmitterPosition(((Fgn2Emitters*)this_)->trail[i], this_ + 0xc, 1, 2, 1);
        }
        if (*(s32*)(this_ + 0x238) != 0) break;
        hit = 0;
        if (*(s32*)(this_ + 0x254) <= 50) {
            if (*(s32*)(this_ + 0x254) == 0) Actor_PlaySound(this_, 0x3002b, 0);
            (*(s32*)(this_ + 0x254))++;
        }
        if (*(s32*)(this_ + 0x254) > 50 && IsOutsideAreaBounds(this_ + 0xc, fn_8015461C(this_), lbl_8053DFE4)) {
            hit = 1;
            if (*(u32*)(this_ + 0x90) == 10 && *(u8*)(this_ + 0x2f0) != 0) {
                for (i = 0; i < 4; i++) {
                    char* q = this_ + i * 4;
                    if (*(void**)(q + 0x2f4) != 0) {
                        forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(((void* (*)(void))fn_8018A5F0)(), *(void**)(q + 0x2f4));
                        *(void**)(q + 0x2f4) = 0;
                    }
                    if (*(void**)(q + 0x304) != 0) {
                        forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(((void* (*)(void))fn_8018A5F0)(), *(void**)(q + 0x304));
                        *(void**)(q + 0x304) = 0;
                    }
                }
                SpawnParticleEffect(*(void**)(this_ + 4), this_ + 0xc, fgn2BurstEffects[*(u16*)(this_ + 0x94)][0], lbl_8053DFF4, 1, 2, 0, 0, 1);
                SpawnParticleEffect(*(void**)(this_ + 4), this_ + 0xc, fgn2BurstEffects[*(u16*)(this_ + 0x94)][1], lbl_8053DFF4, 1, 2, 0, 0, 1);
#if defined(__MWERKS__)
                // Retail reads the low 16 bits of the angle directly from the return register.
                s32 a2 = ((u16 (*)(f32, f32))fn_8015465C)(lbl_8053E09C - *(f32*)(this_ + 0xc), lbl_8053E038 - *(f32*)(this_ + 0x10));
#else
                s32 a2 = (u16)fn_8015465C(lbl_8053E09C - *(f32*)(this_ + 0xc), lbl_8053E038 - *(f32*)(this_ + 0x10));
#endif
                a2 += 0xd000;
                fn_801546BC(&v54);
                for (i = 0; i < 7; i++, a2 += 0x1000) {
                    h = fn_80154310('FGN2', fn_8015461C(this_), this_ + 0xc, 0xc, -1, -1);
                    if (h >= 0) {
                        Actor_PlaySound(this_, 0x30037, 0);
                        spawned = fn_8015445C(h);
                        if (spawned != 0) {
                            fn_8018A5A8(spawned, *(u16*)(this_ + 0x94));
                            shotAngle = a2;
                            v54.x = lbl_8053E018 * fn_801544FC(shotAngle);
                            v54.y = lbl_8053E018 * fn_801544E4(shotAngle);
                            fn_8017EAF8(spawned, &v54);
                        }
                    }
                }
                char* o = fn_8015445C(*(s32*)(this_ + 0x274));
                if (o != 0 && fn_8018A5B0(o) == 1) *(s32*)(o + 0x274) = -1;
                fn_8018A598(this_, 0);
                return;
            }
        }
        if (!hit) {
            k = Actor_FindOverlappingPlayer(this_, 0, 0, 1, -1);
            if (k >= 0 &&
                (*(u16*)(this_ + 0x94) == k || *(u16*)(this_ + 0x94) == GetPlayerLinkTargetIndex(k) || k == GetPlayerLinkTargetIndex(*(u16*)(this_ + 0x94))) &&
                *(u32*)(this_ + 0x90) == 10) {
                char* shooter = fn_8015445C(*(s32*)(this_ + 0x274));
                if (shooter != 0) {
                    f32 dx;
                    f32 dz;
                    *(u16*)(this_ + 0x94) = k;
                    (*(s32*)(this_ + 0x250))++;
                    *(f32*)(shooter + 0x28c) += lbl_8053E0A0 * (f32)*(s32*)(this_ + 0x250);
                    if (*(f32*)(shooter + 0x28c) > 5.0f) *(f32*)(shooter + 0x28c) = 5.0f;
                    *(s32*)(this_ + 0xd8) = 0;
                    fn_8023B6CC(k);
                    dx = fn_801544DC(shooter)[0] - *(f32*)(this_ + 0xc);
                    dz = lbl_8053DFE0 + fn_801544DC(shooter)[2];
                    ang = fn_8015465C(dx, fn_801544DC(shooter)[1] - dz - *(f32*)(this_ + 0x10));
                    PlayPlayerSoundByIndex(k, 0x20038);
                    SpawnParticleEffect(*(void**)(this_ + 4), this_ + 0xc, lbl_80539FC0[*(u16*)(this_ + 0x94)], lbl_8053DFF4, 1, 2, 0, 0, 1);
                    *(f32*)(this_ + 0x3c) = *(f32*)(shooter + 0x28c) * fn_801544FC(ang);
                    *(f32*)(this_ + 0x40) = *(f32*)(shooter + 0x28c) * fn_801544E4(ang);
                    *(u8*)(this_ + 0x2ef) = 1;
                    *(s32*)(this_ + 0x238) = 30;
                    *(s32*)(this_ + 0x23c) = 100;
                    return;
                }
            }
        }
        if (!hit) {
            if (*(s32*)(this_ + 0x23c) == 0 && Actor_HitOverlappingPlayers(this_, -100, -1, 1)) {
                Actor_PlaySound(this_, 0x40042, 0);
                Actor_PlaySound(this_, 0x30037, 0);
                hit = 1;
            }
            if ((k >= 0 && *(u32*)(this_ + 0x90) == 11) || lbl_8053AB84 == 1) {
                if (k >= 0) fn_8023B6CC(k);
                if (fn_80154744() < lbl_8053E004) {
                    fn_80154310('HART', fn_8015461C(this_), this_ + 0xc, 0, -1, -1);
                }
                hit = 1;
            }
        }
        if (hit || *(s32*)(this_ + 0x108) == 0) {
            owner = fn_8015445C(*(s32*)(this_ + 0x274));
            for (i = 0; i < 4; i++) {
                char* spawned = this_ + i * 4;
                if (*(void**)(spawned + 0x2f4) != 0) {
                    forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(((void* (*)(void))fn_8018A5F0)(), *(void**)(spawned + 0x2f4));
                    *(void**)(spawned + 0x2f4) = 0;
                }
                if (*(void**)(spawned + 0x304) != 0) {
                    forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(((void* (*)(void))fn_8018A5F0)(), *(void**)(spawned + 0x304));
                    *(void**)(spawned + 0x304) = 0;
                }
            }
            if (*(u32*)(this_ + 0x90) == 10) {
                SpawnParticleEffect(*(void**)(this_ + 4), this_ + 0xc, fgn2BurstEffects[*(u16*)(this_ + 0x94)][0], lbl_8053DFF4, 1, 2, 0, 0, 1);
                SpawnParticleEffect(*(void**)(this_ + 4), this_ + 0xc, fgn2BurstEffects[*(u16*)(this_ + 0x94)][1], lbl_8053DFF4, 1, 2, 0, 0, 1);
            } else {
                SpawnParticleEffect(*(void**)(this_ + 4), this_ + 0xc, 0x36e, lbl_8053DFF4, 1, 2, 0, 0, 1);
                SpawnParticleEffect(*(void**)(this_ + 4), this_ + 0xc, 0x36f, lbl_8053DFF4, 1, 2, 0, 0, 1);
            }
            if (owner != 0) {
                *(f32*)(owner + 0x28c) = lbl_8053E024;
                *(s32*)(owner + 0x274) = -1;
                *(s32*)(this_ + 0x274) = -1;
            }
            fn_8018A598(this_, 0);
        }
        break;
    }
    case 30:
        *(u16*)(this_ + 0x94) &= 3;
        *(s32*)(this_ + 0x2f4) = SpawnParticleEffect(*(void**)(this_ + 4), this_ + 0xc, fgn2OrbEffects[*(u16*)(this_ + 0x94)][0], lbl_8053E020, 1, 2, 0, 0, 1);
        *(s32*)(this_ + 0x304) = SpawnParticleEffect(*(void**)(this_ + 4), this_ + 0xc, fgn2OrbEffects[*(u16*)(this_ + 0x94)][1], lbl_8053E020, 1, 2, 0, 0, 1);
        *(s32*)(this_ + 0x230) = 0x1f;
    case 31:
        if (*(char**)(this_ + 0x2f4) != 0) {
            UpdateEmitterPosition(*(char**)(this_ + 0x2f4), this_ + 0xc, 1, 2, 1);
            fn_8018A5C8(*(char**)(this_ + 0x2f4), *(f32*)(this_ + 0x290));
        }
        if (*(char**)(this_ + 0x304) != 0) {
            UpdateEmitterPosition(*(char**)(this_ + 0x304), this_ + 0xc, 1, 2, 1);
            fn_8018A5C8(*(char**)(this_ + 0x304), *(f32*)(this_ + 0x290));
        }
        if (Actor_HitOverlappingPlayers(this_, -100, -1, 1)) {
            if (*(void**)(this_ + 0x2f4) != 0) {
                forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(((void* (*)(void))fn_8018A5F0)(), *(void**)(this_ + 0x2f4));
                *(void**)(this_ + 0x2f4) = 0;
            }
            if (*(void**)(this_ + 0x304) != 0) {
                forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(((void* (*)(void))fn_8018A5F0)(), *(void**)(this_ + 0x304));
                *(void**)(this_ + 0x304) = 0;
            }
            SpawnParticleEffect(*(void**)(this_ + 4), this_ + 0xc, 0x36e, lbl_8053E020, 1, 2, 0, 0, 1);
            SpawnParticleEffect(*(void**)(this_ + 4), this_ + 0xc, 0x36f, lbl_8053E020, 1, 2, 0, 0, 1);
            Actor_PlaySound(this_, 0x30037, 0);
            fn_8018A598(this_, 0);
            break;
        }
        if (*(s32*)(this_ + 0x234) != 0 && lbl_8053AB84 != 1) break;
        ApproachClamped((f32*)(this_ + 0x290), lbl_8053DFE8, lbl_8053E020, lbl_8053E018);
        if (*(f32*)(this_ + 0x290) < lbl_8053E040) fn_8018A598(this_, 0);
        break;
    case 25:
        if ((s32)fn_8018A660() == 0) break;
        *(s32*)(this_ + 0x26c) = 0;
        *(s32*)(this_ + 0x24c) = 0;
        *(s32*)(this_ + 0x250) = 0;
        *(s32*)(this_ + 0x234) = 0;
        *(s32*)(this_ + 0x278) = 3;
        *(s32*)(this_ + 0x26c) = 4;
        *(f32*)(this_ + 0x280) = lbl_8053E040;
        *(f32*)(this_ + 0x288) = lbl_8053DFFC;
        *(u8*)(this_ + 0x2ee) = 0;
        *(s32*)(this_ + 0x230) = 0x1a;
    case 26:
        if (fn_8015436C(*(f32*)(this_ + 0x14) - *(f32*)(this_ + 0x288)) <= lbl_8053DFF4) {
            if (*(void**)(this_ + 0x314) != 0) {
                fn_8017EAB4(*(void**)(this_ + 0x314));
                *(void**)(this_ + 0x314) = 0;
            }
            fn_8018A63C();
            ((ActorVt_fgn2*)this_)->v7();
        }
        break;
    case 28:
        ApproachClamped((f32*)(this_ + 0x2cc), lbl_8053E018, lbl_8053E004, lbl_8053E024);
        ApproachClamped((f32*)(this_ + 0x2c8), lbl_8053DFE8, lbl_8053E004, lbl_8053E028);
        if (*(f32*)(this_ + 0x2c8) < lbl_8053E028) {
            if (*(void**)(this_ + 0x314) != 0) {
                fn_8017EAB4(*(void**)(this_ + 0x314));
                *(void**)(this_ + 0x314) = 0;
            }
            fn_8018A598(this_, 0);
        }
        break;
    }

    if (*(s32*)(this_ + 0x230) == 9 || *(s32*)(this_ + 0x230) == 16 || *(s32*)(this_ + 0x230) == 23) {
        *(f32*)(this_ + 0x288) = lbl_8053E0A4 * fn_801544E4((s16)*(s32*)(this_ + 0x24c)) + lbl_8053DFFC;
        *(s32*)(this_ + 0x24c) += 0x300;
    }
    if (*(s32*)(this_ + 0x264) != 0) {
        if (lbl_8053AB84 == 1) {
            Actor_PlaySound(this_, 0x40047, 0);
            if (*(s32*)(this_ + 0x268) >= 0) ((s32*)lbl_804C17A8)[*(s32*)(this_ + 0x268)] = 0;
            *(s32*)(this_ + 0x268) = -1;
            if (*(s32*)(this_ + 0x274) >= 0) {
                char* o = fn_8015445C(*(s32*)(this_ + 0x274));
                if (o != 0) fn_8018A598(o, 0);
            }
            *(s32*)(this_ + 0x230) = 0x1c;
        }
        return;
    }
    if (*(s32*)(this_ + 0x230) == 15 || *(s32*)(this_ + 0x230) == 16 || *(s32*)(this_ + 0x230) == 18 || *(s32*)(this_ + 0x230) == 19) {
        z = *(f32*)(this_ + 0x14);
        s32 h;
        *(f32*)(this_ + 0x10) -= z;
        *(f32*)(this_ + 0x14) = lbl_8053DFE8;
        h = fn_801F2718(this_, 'FGN2');
        *(f32*)(this_ + 0x14) = z;
        *(f32*)(this_ + 0x10) += *(f32*)(this_ + 0x14);
        if (h < 0) return;
        other = fn_8015445C(h);
        if (other == 0) return;
        o = other;
        if ((*(u16*)(this_ + 0x94) != fn_8018A590(o) &&
             *(u16*)(this_ + 0x94) != GetPlayerLinkTargetIndex(fn_8018A590(o)) &&
             fn_8018A590(o) != GetPlayerLinkTargetIndex(*(u16*)(this_ + 0x94))) ||
            fn_801544C8(o) != 10) {
            return;
        }
        Fgn2Emitters* partner = (Fgn2Emitters*)o;
        if (*(s32*)(this_ + 0x230) == 0x12 || *(s32*)(this_ + 0x230) == 0x13) return;
        if (*(u8*)(o + 0x2ef) == 1) {
            f32 lim = lbl_8053E018;
            if (lbl_8053AB78 > 1) lim = lbl_8053E0A4;
            *(s32*)((char*)partner + 0x238) = 0;
            *(s32*)((char*)partner + 0x23c) = 0;
            if (*(f32*)(this_ + 0x28c) >= lim) {
                fn_8018A598((char*)partner, 0);
                if (*(s32*)(this_ + 0x268) >= 0) ((s32*)lbl_804C17A8)[*(s32*)(this_ + 0x268)] = 0;
                *(s32*)(this_ + 0x268) = -1;
                s32 left = lbl_8053AB78 - 1;
                lbl_8053AB7C--;
                lbl_8053AB78 = left;
                if (left <= 0) {
                    Actor_SetPriority(o, 0);
                    lbl_8053AB78 = 0;
                    lbl_8053AB7C = 0;
                    lbl_8053AB84 = 1;
                    *(u32*)(this_ + 0x90) = 0;
                    *(u16*)(this_ + 0x94) = 0;
                    *(s32*)(this_ + 0x27c) = *(u16*)(this_ + 0x94);
                    *(s32*)(this_ + 0x270) = lbl_80539FB8;
                    Vec3_Copy((f32*)(this_ + 0x2d4), (f32*)(this_ + 0xc));
                    Actor_PlaySound(this_, 0x40044, 0);
                    *(s32*)(this_ + 0x230) = 0x14;
                } else {
                    SpawnParticleEffect(*(void**)(this_ + 4), fn_801544DC(o), 0x556, lbl_8053E028, 0, 1, 0, 0, 1);
                    Actor_PlaySound(this_, 0x40047, 0);
                    *(s32*)(this_ + 0x230) = 0x1c;
                }
            } else {
                *(u8*)((char*)partner + 0x2ef) = 0;
                *(s32*)((char*)partner + 0x254) = 1;
                Actor_PlaySound(this_, 0x3002b, 0);
                *(s32*)(this_ + 0x230) = 13;
            }
        }
    }
}
#pragma pop
extern "C" s32 ResolveLinkedPlayerIndex(s32 idx);
extern "C" u8 Player_IsEnabled(s32 idx);
extern "C" s32 GetPlayerRoom(s32 idx);
extern "C" u8 fn_80230188(s32 idx);
extern "C" u8 fn_80236B50(s32 idx);
extern "C" u8 Player_IsGrabbed(s32 idx);
extern s32 lbl_8053AB78;
extern const f32 lbl_8053DFF4;
extern const f32 lbl_8053E050;
#pragma opt_propagation off
extern "C" u16 fn_80189DEC(char* this_) {
    s32 cur = ResolveLinkedPlayerIndex(*(u16*)(this_ + 0x94));
    char* p = this_;
    s32 h;
    s32 i;
    s32 cand;
    u32 bits;
    char* rng;
    f32 f;
    if (cur < 0) {
        cur = 0;
    }
    if (Player_IsEnabled(cur) == 0) {
        goto retry;
    }
    h = *(s32*)(p + 0x4);
    if (h != GetPlayerRoom(cur)) {
        goto retry;
    }
    if (fn_80230188(cur) != 0 || fn_80236B50(cur) != 0 || lbl_8053AB78 == 1) {
    retry:
        rng = gGameContext;
        *(u32*)(rng + GAME_RNG_SEED) = *(u32*)(rng + GAME_RNG_SEED) * 0x19660d + 0x3c6ef35f;
        bits = (*(u32*)(rng + GAME_RNG_SEED) >> 9) | 0x3f800000;
        cand = (s32)(lbl_8053E050 * (*(f32*)&bits - lbl_8053DFF4));
        for (i = 0; i < 4; i++) {
            if (cand != cur && Player_IsEnabled(cand) != 0) {
                h = *(s32*)(p + 0x4);
                if (h == GetPlayerRoom(cand) && ResolveLinkedPlayerIndex(cand) == cand && fn_80230188(cand) == 0 && fn_80236B50(cand) == 0 && Player_IsGrabbed(cand) == 0) {
                    *(s16*)(p + 0x94) = cand;
                    if (lbl_8053AB78 == 1) {
                        *(s32*)(p + 0x27c) = *(u16*)(p + 0x94);
                    }
                    return *(u16*)(p + 0x94);
                }
            }
            cand++;
            cand &= 3;
        }
    }
    *(s16*)(p + 0x94) = cur;
    return *(u16*)(p + 0x94);
}
#pragma opt_propagation reset
extern "C" void __dt__5ActorFv(void* this_, int flag);
extern "C" void __dl__FPv(void* this_);
extern "C" void ReleaseEmitter(void* handle);
extern "C" void* GetAreaManager(void);
extern "C" void fn_802D7440(void* mgr, s32 a);
extern "C" void fn_8022ADCC(void);
extern "C" char* ActorPool_GetByHandle(void* mgr, s32 handle);
extern void* lbl_804A1A98[];
struct Handles_fgn2 { u8 pad[0x2f4]; void* a[4]; void* b[4]; void* c; };

// FGN2 destructor
extern "C" void* fn_80189F74(char* this_, s16 freeFlag) {
    if (this_ != 0) {
        *(void**)this_ = lbl_804A1A98;
        s32 h;
        for (int i = 0; i < 4; i++) {
            ReleaseEmitter(((Handles_fgn2*)this_)->a[i]);
            ReleaseEmitter(((Handles_fgn2*)this_)->b[i]);
        }
        ReleaseEmitter(((Handles_fgn2*)this_)->c);
        if (*(u32*)(this_ + 0x90) == 0) {
            fn_802D7440(GetAreaManager(), 1);
            fn_8022ADCC();
        }
        if (*(u32*)(this_ + 0x90) == 10) {
            h = *(s32*)(this_ + 0x274);
            if (h >= 0) {
                char* c = ActorPool_GetByHandle(GetActorPool(), h);
                if (c != 0) {
                    *(f32*)(c + 0x28c) = 3.0f;
                    *(s32*)(this_ + 0x274) = -1;
                }
            }
        }
        __dt__5ActorFv(this_, 0);
        if (freeFlag > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

extern const f32 lbl_8053DFE0;
extern const f32 lbl_8053DFE4;
extern const f32 lbl_8053DFFC;
extern const f32 lbl_8053E00C;
extern const f32 lbl_8053E010;
extern const f32 lbl_8053E01C;
extern const f32 lbl_8053E084;
extern const f32 lbl_8053E08C;
extern const f32 lbl_8053E098;
extern const f32 lbl_8053E0B0;
extern const f32 lbl_8053E0B4;
extern const f32 lbl_8053E0B8;
extern const f64 lbl_8053E0C0;
extern s32 lbl_80539FB8;
extern s32 lbl_8053AB7C;
extern s32 lbl_8053AB80;
extern u8 lbl_80539FBC;
extern u8 lbl_8053AB84;
extern char lbl_804A19F0[];
extern "C" s32 SpawnParticleEffect(void* room, void* pos, u16 id, f32 f, s32 a, s32 b, s32 c, s32 d, s32 e);
// The part of FGN2 that fades its colour: each channel moves from color to colorTo.
struct Fgn2Color {
    /* 0x000 */ u8 pad0[0x94];
    /* 0x094 */ u16 player;
    /* 0x096 */ u8 pad96[0x294 - 0x96];
    /* 0x294 */ f32 color[3];
    /* 0x2A0 */ f32 colorTo[3];
};
static inline void fgn2InitColor(Fgn2Color* c) {
    for (s32 j = 0; j < 3; j++) {
        c->color[j] = 255.0f;
        c->colorTo[j] = ((const f32(*)[3])lbl_804A1960)[c->player][j];
    }
}
#pragma opt_propagation on
#pragma opt_strength_reduction off
// FGN2 init: splits the spawn parameter into variant (low nibble) and player (next nibble),
// clears the state, then sets up the hit boxes, state and effects of the variant
// (0: the main one, which also resets the shared minigame counters; 1; 10/11: the glowing
// orb, 10 with one effect pair per player; 12: a tiny one).
extern "C" void Fgn2_Init(char* fgn2) {
    *(u16*)(fgn2 + 0x94) = (*(u32*)(fgn2 + 0x90) >> 4) & 0xf;
    *(u32*)(fgn2 + 0x90) &= 0xf;
    *(u32*)(fgn2 + 0x24c) = 0;
    *(u32*)(fgn2 + 0x250) = 0;
    *(u32*)(fgn2 + 0x254) = 0;
    *(u32*)(fgn2 + 0x258) = 0;
    *(u32*)(fgn2 + 0x25c) = 0;
    *(u32*)(fgn2 + 0x260) = 0;
    *(u32*)(fgn2 + 0x264) = 0;
    *(u32*)(fgn2 + 0x268) = 0;
    *(u32*)(fgn2 + 0x234) = 0;
    *(u32*)(fgn2 + 0x238) = 0;
    *(u32*)(fgn2 + 0x23c) = 0;
    *(u32*)(fgn2 + 0x240) = 0;
    *(u32*)(fgn2 + 0x244) = 0;
    *(u32*)(fgn2 + 0x248) = 0;
    *(u8*)(fgn2 + 0x196) = 1;
    *(u32*)(fgn2 + 0x26c) = 0;
    *(f32*)(fgn2 + 0x2ac) = 0.0f;
    *(f32*)(fgn2 + 0x2b0) = *(f32*)(fgn2 + 0x2b4) = *(f32*)(fgn2 + 0x2b8) = 0.0f;
    *(f32*)(fgn2 + 0x3c) = *(f32*)(fgn2 + 0x40) = *(f32*)(fgn2 + 0x44) = 0.0f;
    for (s32 n = 0; n < 4; n++) {
        ((Handles_fgn2*)fgn2)->a[n] = 0;
        ((Handles_fgn2*)fgn2)->b[n] = 0;
    }
    ((Handles_fgn2*)fgn2)->c = 0;
    *(f32*)(fgn2 + 0x14) = 1.0f;
    *(f32*)(fgn2 + 0x280) = 2.0f;
    *(f32*)(fgn2 + 0x28c) = 0.0f;
    *(u8*)(fgn2 + 0x2ef) = 0;
    *(s32*)(fgn2 + 0x274) = -1;
    *(s32*)(fgn2 + 0x278) = 2;
    *(u16*)(fgn2 + 0x2ec) = 0;
    fgn2InitColor((Fgn2Color*)fgn2);
    Actor_SetPriority(fgn2, 10000);
    *(u8*)(fgn2 + 0x2f0) = 0;
    *(f32*)(fgn2 + 0x290) = 255.0f;
    *(f32*)(fgn2 + 0x284) = 0.0f;
    *(f32*)(fgn2 + 0x288) = 0.0f;
    Vec3_Set((f32*)(fgn2 + 0x2c8), 1.0f, 1.0f, 1.0f);
    Vec3_Copy((f32*)(fgn2 + 0x2bc), (f32*)(fgn2 + 0xc));
    *(f32*)(fgn2 + 0x2c0) += 8.0f;
    Vec3_Copy((f32*)(fgn2 + 0x2d4), (f32*)(fgn2 + 0xc));

    switch (*(s32*)(fgn2 + 0x90)) {
    case 0:
    default:
        *(f32*)(fgn2 + 0x60) = -16.0f;
        *(f32*)(fgn2 + 0x64) = -8.0f;
        *(f32*)(fgn2 + 0x68) = 16.0f;
        *(f32*)(fgn2 + 0x6c) = 40.0f;
        *(f32*)(fgn2 + 0x80) = -8.0f;
        *(f32*)(fgn2 + 0x84) = -8.0f;
        *(f32*)(fgn2 + 0x88) = 8.0f;
        *(f32*)(fgn2 + 0x8c) = 8.0f;
        *(f32*)(fgn2 + 0x290) = 0.0f;
        *(f32*)(fgn2 + 0xc) = *(f32*)(fgn2 + 0xc) - 80.0f;
        Vec3_Copy((f32*)(fgn2 + 0x2e0), (f32*)(fgn2 + 0xc));
        Vec3_Copy((f32*)(fgn2 + 0x2d4), (f32*)(fgn2 + 0xc));
        fn_802D7440(GetAreaManager(), 0);
        lbl_80539FB8 = 100;
        lbl_8053AB78 = 0;
        lbl_8053AB7C = 0;
        lbl_8053AB80 = 0;
        lbl_80539FBC = 0;
        lbl_8053AB84 = 0;
        *(u32*)(lbl_804C17A8 + 0) = 0;
        *(u32*)(lbl_804C17A8 + 4) = 0;
        *(u32*)(lbl_804C17A8 + 8) = 0;
        *(u32*)(lbl_804C17A8 + 12) = 0;
        *(s32*)(fgn2 + 0x114) = 2;
        *(f32*)(fgn2 + 0x288) = 40.0f;
        *(u8*)(fgn2 + 0x2ee) = 1;
        *(u32*)(fgn2 + 0x230) = 0;
        break;
    case 1:
        *(f32*)(fgn2 + 0x60) = -16.0f;
        *(f32*)(fgn2 + 0x64) = -8.0f;
        *(f32*)(fgn2 + 0x68) = 16.0f;
        *(f32*)(fgn2 + 0x6c) = 40.0f;
        *(f32*)(fgn2 + 0x80) = -8.0f;
        *(f32*)(fgn2 + 0x84) = -8.0f;
        *(f32*)(fgn2 + 0x88) = 8.0f;
        *(f32*)(fgn2 + 0x8c) = 8.0f;
        *(f32*)(fgn2 + 0x290) = 0.0f;
        *(f32*)(fgn2 + 0x2d4) += 48.0f * (f32)*(u16*)(fgn2 + 0x94);
        *(s32*)(fgn2 + 0x114) = 2;
        *(f32*)(fgn2 + 0x288) = 40.0f;
        *(u8*)(fgn2 + 0x2ee) = 1;
        *(s32*)(fgn2 + 0x230) = 5;
        break;
    case 10: {
        // One effect pair per player; only the owner's pair is shown.
        char* slot = fgn2;
        u16* effectIds;
        s32 player;
        for (player = 0; player < 4; player++, slot += 4) {
            effectIds = ((u16(*)[2])lbl_804A19F0)[player];
            *(s32*)(slot + 0x2f4) = SpawnParticleEffect(*(void**)(fgn2 + 4), fgn2 + 0xc, effectIds[0], 1.0f, 1, 2, 0, 0, 1);
            *(s32*)(slot + 0x304) = SpawnParticleEffect(*(void**)(fgn2 + 4), fgn2 + 0xc, effectIds[1], 1.0f, 1, 2, 0, 0, 1);
            if (player != *(u16*)(fgn2 + 0x94)) {
                if (*(char**)(slot + 0x2f4) != 0) {
                    *(u32*)(*(char**)(slot + 0x2f4) + 0xf4) |= 4;
                }
                if (*(char**)(slot + 0x304) != 0) {
                    *(u32*)(*(char**)(slot + 0x304) + 0xf4) |= 4;
                }
            }
        }
        *(u8*)(fgn2 + 0x2f0) = 0xb;
        if (lbl_8053AB78 == 1) {
            *(u8*)(fgn2 + 0x2f0) = 6;
        }
    }
        // fallthrough
    case 11:
        *(f32*)(fgn2 + 0x2d0) = 0.0f;
        *(f32*)(fgn2 + 0x2cc) = 0.0f;
        *(f32*)(fgn2 + 0x2c8) = 0.0f;
        *(u8*)(fgn2 + 0x2ee) = 2;
        *(f32*)(fgn2 + 0x60) = -7.0f;
        *(f32*)(fgn2 + 0x64) = -7.0f;
        *(f32*)(fgn2 + 0x68) = 7.0f;
        *(f32*)(fgn2 + 0x6c) = 7.0f;
        *(f32*)(fgn2 + 0x80) = -2.0f;
        *(f32*)(fgn2 + 0x84) = -2.0f;
        *(f32*)(fgn2 + 0x88) = 2.0f;
        *(f32*)(fgn2 + 0x8c) = 2.0f;
        if (*(u32*)(fgn2 + 0x90) == 11) {
            *(s32*)(fgn2 + 0x2f4) = SpawnParticleEffect(*(void**)(fgn2 + 4), fgn2 + 0xc, 0x37a, 1.0f, 1, 2, 0, 0, 1);
            *(s32*)(fgn2 + 0x304) = SpawnParticleEffect(*(void**)(fgn2 + 4), fgn2 + 0xc, 0x37b, 1.0f, 1, 2, 0, 0, 1);
        }
        *(s32*)(fgn2 + 0x118) = 4;
        *(s32*)(fgn2 + 0x230) = 0x1d;
        break;
    case 12:
        *(s32*)(fgn2 + 0x234) = 0x1e;
        *(u8*)(fgn2 + 0x2ee) = 2;
        *(f32*)(fgn2 + 0x60) = -2.0f;
        *(f32*)(fgn2 + 0x64) = -2.0f;
        *(f32*)(fgn2 + 0x68) = 2.0f;
        *(f32*)(fgn2 + 0x6c) = 2.0f;
        *(f32*)(fgn2 + 0x80) = -2.0f;
        *(f32*)(fgn2 + 0x84) = -2.0f;
        *(f32*)(fgn2 + 0x88) = 2.0f;
        *(f32*)(fgn2 + 0x8c) = 2.0f;
        *(s32*)(fgn2 + 0x118) = 2;
        *(s32*)(fgn2 + 0x230) = 0x1e;
        break;
    }
    *(s32*)(fgn2 + 0x27c) = *(u16*)(fgn2 + 0x94);
    *(s32*)(fgn2 + 0x270) = lbl_80539FB8 << 2;
}
#pragma opt_propagation reset


#include "JSystem/JAudio/JASFakeMatchFSA.h"
