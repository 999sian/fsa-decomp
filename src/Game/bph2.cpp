// Functions imported from EverydaySimpleDev/FSA-Decomp (CC0).
// TU 8018A8D8-8018EB94 (BPH2). Remaining functions are not yet decompiled.
#include "types.h"
#include "JSystem/JMath/JMath.h"
#include "JSystem/JUtility/TColor.h"
#include "JSystem/JGeometry/Vec.h"
#include "Game/ItemBase.h"
#include "Game/TlwpDrawParam.h"

extern "C" double sin(double x);
extern "C" double cos(double x);
extern "C" void* Archive10_GetResource(u32 type, const char* name);
extern "C" void Actor_DrawTexture(void* this_, void* res, DrawRec* rec, s32 n, f32 a, f32 b, f32 c);
extern "C" void Actor_DrawSobSprite(void* this_, const char* name, s32 id, DrawRec* rec, s32 a, s32 b, s32 c, f32 s0, f32 s1);
extern "C" void LightRenderer_DrawShadow(void* mgr, s32 room, f32* pos, JUtility::TColor color, f32 size);
extern "C" void fn_80158624(void* mgr, f32* pos, void* b, GXColor color, f32 scale);
extern u8* gGraphicsMgr;
extern const char lbl_804674C8[];
extern const char lbl_804674DC[];
extern const char* lbl_804A1D24[];
extern const f32 lbl_8053E0C8;
extern const f32 lbl_8053E0CC;
extern const f32 lbl_8053E0D0;
extern const f32 lbl_8053E0D4;
extern const f32 lbl_8053E0D8;
extern const f32 lbl_8053E0DC;
extern const f32 lbl_8053E0E0;
extern const f32 lbl_8053E0E4;
extern const f32 lbl_8053E0E8;
extern const f32 lbl_8053E0EC;
extern const f32 lbl_8053E0F0;
extern const f32 lbl_8053E0F4;
extern f32 lbl_8053E0F8;
extern const f32 lbl_8053E0FC;
extern const f32 lbl_8053E100;
extern const f32 lbl_8053E104;
extern s32 lbl_80539FCC;

static inline f32 bph2_sinf(f32 x) { return (f32)sin(x); }
static inline f32 bph2_cosf(f32 x) { return (f32)cos(x); }

static inline void bph2_fillMtx(f32 m[3][4], f32 s, f32 sx, f32 sy, f32 sz, f32 cx, f32 cy, f32 cz) {
    m[0][0] = s * (cy * cz);
    m[1][0] = s * (cy * sz);
    m[2][0] = s * -sy;
    m[0][1] = s * ((sx * sy) * cz - cx * sz);
    m[1][1] = s * ((sx * sy) * sz + cx * cz);
    m[2][1] = s * (sx * cy);
    m[0][2] = s * ((cx * cz) * sy + sx * sz);
    m[1][2] = s * ((cx * sz) * sy - sx * cz);
    m[2][2] = s * (cx * cy);
}

static inline void bph2_drawShadow(s32 room, f32* pos, f32 alpha, f32 size) {
    LightRenderer_DrawShadow(*(void**)(gGraphicsMgr + 0x2c), room, pos, JUtility::TColor(0, 0, 0, (s32)(lbl_8053E0E8 * alpha)), size);
}

static inline void bph2_drawLight(f32* pos, void* p, GXColor col, f32 size) {
    fn_80158624(*(void**)(gGraphicsMgr + 0x2c), pos, p, col, size);
}

static inline void bph2_rotScaleMtx(f32 m[3][4], f32 s, f32 rx, f32 ry, f32 rz) {
    f32 sz;
    f32 sy;
    f32 sx;
    f32 cy;
    f32 cx;
    f32 cz;
    sx = (f32)sin(rx);
    sy = (f32)sin(ry);
    sz = (f32)sin(rz);
    cx = (f32)cos(rx);
    cy = (f32)cos(ry);
    cz = (f32)cos(rz);
    m[0][0] = s * (cy * cz);
    m[1][0] = s * (cy * sz);
    m[2][0] = s * -sy;
    m[0][1] = s * ((sx * sy) * cz - cx * sz);
    m[1][1] = s * ((sx * sy) * sz + cx * cz);
    m[2][1] = s * (sx * cy);
    m[0][2] = s * ((cx * cz) * sy + sx * sz);
    m[1][2] = s * ((cx * sz) * sy - sx * cz);
    m[2][2] = s * (cx * cy);
}

static inline void bph2_drawMtx(f32 mtx[3][4], DrawRec& rec, f32& a, const f32 scale) {
    f32 sz, sy, sx, cz, cx, cy;
    sx = sin(lbl_8053E0C8);
    sy = sin(a);
    sz = sin(lbl_8053E0C8);
    cx = cos(lbl_8053E0C8);
    cy = cos(a);
    cz = cos(lbl_8053E0C8);
    mtx[0][0] = scale * (cy * cz);
    mtx[1][0] = scale * (cy * sz);
    mtx[2][0] = scale * -sy;
    f32 sxcz, sxsz, cxcz, cxsz, sxsy;
    sxsy = sx * sy;
    cxsz = cx * sz;
    cxcz = cx * cz;
    sxsz = sx * sz;
    sxcz = sx * cz;
    mtx[0][1] = scale * (sxsy * cz - cxsz);
    mtx[1][1] = scale * (sxsy * sz + cxcz);
    mtx[2][1] = scale * (sx * cy);
    mtx[0][2] = scale * (cxcz * sy + sxsz);
    mtx[1][2] = scale * (cxsz * sy - sxcz);
    mtx[2][2] = scale * (cx * cy);
    rec.b1d = 2; rec.b1c = 1;
}

static inline void bph2_billboardMtx(f32 mtx[3][4], f32& s) {
    f32 cx, cy, sz, sy, sx, cz;
    sx = sin(lbl_8053E0C8); sy = sin(lbl_8053E0C8); sz = sin(lbl_8053E0C8);
    cx = cos(lbl_8053E0C8); cy = cos(lbl_8053E0C8); cz = cos(lbl_8053E0C8);
    f32 cxcz = cx * cz;
    f32 cxsz = cx * sz;
    f32 sxsy = sx * sy;
    f32 sxsz = sx * sz;
    f32 sxcz = sx * cz;
    f32 cycz = cy * cz;
    f32 cysz = cy * sz;
    mtx[0][0] = s * cycz; mtx[1][0] = s * cysz; mtx[2][0] = s * -sy;
    mtx[0][1] = s * (sxsy * cz - cxsz); mtx[1][1] = s * (sxsy * sz + cxcz);
    mtx[2][1] = s * (sx * cy); mtx[0][2] = s * (cxcz * sy + sxsz);
    mtx[1][2] = s * (cxsz * sy - sxcz); mtx[2][2] = s * (cx * cy);
}

// from src/Game/Bph2_SetVec2.cpp
// BPH2 cluster, part 5 (final piece). fn_8018E964 - trivial 2-float
// setter, no extab entry (leaf).
extern "C" {

void fn_8018E964(void* thisPtr, f32 a, f32 b) { *(f32*)((char*)thisPtr + 0x0) = a; *(f32*)((char*)thisPtr + 0x4) = b; }

}

// Small (inline-style) accessors.
extern void* gGameContext;
extern "C" void* Game_CountActivePlayers(void* game);
extern "C" void* GetAreaManager(void);
extern "C" void bph2_setAnim(char* this_, s32 state);
extern "C" void Actor_PlaySound(void* this_, s32 id, s32 p);
extern "C" void setRoomSwitch(void* mgr, void* a, void* b, void* c);
extern "C" bool isRoomSwitchSet(void* mgr, void* a);

extern "C" void fn_8018E890(void) {}
extern "C" void fn_8018E894(char* this_, s32 v) { *(s32*)(this_ + 0x234) = v; }
extern "C" void* fn_8018E89C(void) { return Game_CountActivePlayers(gGameContext); }
extern "C" void fn_8018E8C0(f32* dst, const f32* src) { dst[0] = src[0]; dst[1] = src[1]; dst[2] = src[2]; }
extern "C" void fn_8018E8DC(void* a, void* b, void* c) { setRoomSwitch(GetAreaManager(), a, b, c); }
extern "C" void fn_8018E930(void* a) { isRoomSwitchSet(GetAreaManager(), a); }

struct ActorVt_bph2 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void setShadow(s32 type, f32 x, f32 y);
    virtual void v9();
};
extern "C" void Actor_PlaySound(void* this_, s32 p1, s32 p2);

extern "C" void fn_8018A8D8(ActorVt_bph2* this_) {
    Actor_PlaySound(this_, 0x40015, 0);
    this_->setShadow(2, 0.0f, 16.0f);
}

extern "C" void fn_8018A930(char* this_) {
    DrawRec rec;
    f32 mtx[3][4];
    mtx[0][3] = lbl_8053E0C8;
    mtx[1][3] = lbl_8053E0C8;
    mtx[2][3] = lbl_8053E0C8;
    if (*(s32*)(this_ + 0x26c) == 0) {
        if (*(s32*)(this_ + 0x230) == 0) {
            return;
        }
        f32 a;
        rec.b1f = 0;
        void* res = Archive10_GetResource(0x42494750, lbl_804674C8);
        a = *(f32*)(this_ + 0x28c);
        bph2_drawMtx(mtx, rec, a, 1.0f);
        ((JUtility::TColor*)&rec.w10)->a = *(f32*)(this_ + 0x288);
        rec.w18 = mtx;
        Actor_DrawTexture(this_, res, &rec, -1, lbl_8053E0D4, lbl_8053E0D8, lbl_8053E0C8);
        GXColor col2;
        f32 pos[3];
        pos[0] = *(f32*)(this_ + 0xc);
        pos[1] = *(f32*)(this_ + 0x10);
        pos[2] = *(f32*)(this_ + 0x14);
        pos[0] = pos[0] - lbl_8053E0DC;
        pos[1] = pos[1] + lbl_8053E0E0;
        f32 shadow[3];
        shadow[0] = pos[0];
        shadow[1] = pos[1];
        shadow[2] = pos[2];
        shadow[1] = shadow[1] + lbl_8053E0E4;
        bph2_drawShadow(*(s32*)(this_ + 0x4), shadow, *(f32*)(this_ + 0x288), lbl_8053E0EC);
        pos[0] = pos[0] + lbl_8053E0F0 * JMath::sincosTable_.mTable[(u16)(s32)(lbl_8053E0F4 * *(f32*)(this_ + 0x28c)) >> 5].first;
        if (*(s32*)(this_ + 0x27c) < 0) {
            *(f32*)(this_ + 0x2dc) = pos[0];
            *(f32*)(this_ + 0x2e0) = pos[1];
            *(f32*)(this_ + 0x2e4) = pos[2];
            *(f32*)(this_ + 0x2dc) = *(f32*)(this_ + 0x2dc) + lbl_8053E0F0 * JMath::sincosTable_.mTable[(u16)(s32)(lbl_8053E0F4 * *(f32*)(this_ + 0x28c)) >> 5].first;
            *(f32*)(this_ + 0x2e0) = *(f32*)(this_ + 0x2e0) + lbl_8053E0CC;
            *(f32*)(this_ + 0x2e4) = lbl_8053E0C8;
        }
        if (lbl_8053E0F8 != *(f32*)(this_ + 0x284)) {
            *(u32*)&col2 = 0x3f3f1f7f;
            bph2_drawLight(pos, this_ + 0x2d0, col2, lbl_8053E0FC);
        }
        rec.b1d = 2;
        rec.b1c = 1;
        ((u8*)&rec.w10)[3] = (s32)*(f32*)(this_ + 0x280);
        pos[0] = *(f32*)(this_ + 0xc);
        pos[1] = *(f32*)(this_ + 0x10);
        pos[2] = *(f32*)(this_ + 0x14);
        pos[0] = pos[0] - lbl_8053E0E4;
        if (((u8*)&rec.w10)[3] == 0xff) {
            rec.b26 = 1;
            rec.w30 = 0x11;
        } else {
            rec.b26 = 0;
        }
        bph2_drawShadow(*(s32*)(this_ + 0x4), pos, *(f32*)(this_ + 0x280), lbl_8053E100);
        f32 scale = *(f32*)(this_ + 0x294);
        bph2_billboardMtx(mtx, scale);
        rec.w18 = mtx;
        res = Archive10_GetResource(0x42494750, lbl_804A1D24[*(s32*)(this_ + 0x270) + *(s32*)(this_ + 0x264)]);
        Actor_DrawTexture(this_, res, &rec, -1, lbl_8053E0C8, lbl_8053E104, lbl_8053E0C8);
        if (*(s32*)(this_ + 0x268) == 2) {
            res = Archive10_GetResource(0x42494750, lbl_804A1D24[0x3a]);
            rec.b26 = 1;
            rec.b1d = 1;
            rec.b1c = 0;
            Actor_DrawTexture(this_, res, &rec, -1, lbl_8053E0C8, lbl_8053E104, lbl_8053E0C8);
        }
    } else if (*(s32*)(this_ + 0x26c) == 1) {
        if (lbl_80539FCC >= 0) {
            rec.b1d = 0;
            rec.b1c = 1;
            Actor_DrawSobSprite(this_, lbl_804674DC, *(s32*)(this_ + 0x264) + 0x1b1, 0, 0, 0, 0, lbl_8053E0D0, lbl_8053E0D0);
        }
    }
}

extern "C" void fn_8017EC5C(void* p, f32 l, f32 t, f32 r, f32 b);
extern "C" void fn_8017ECC0(void);
extern "C" void ApproachClamped(void* p, f32 a, f32 b, f32 c);
extern "C" void fn_8018E964(void* thisPtr, f32 a, f32 b);
extern "C" void fn_8017EC70(void* p, f32 a);
extern "C" void fn_8017EC38(void* dst, void* src);
extern "C" u8 fn_8017EB94(void* p);
extern "C" void fn_8017ED08(void);
extern "C" void fn_8017EAB4(void* p);
extern "C" void fn_8017EAF8(void* p, void* v);
extern "C" s32 fn_801F3D94(void* this_, u8 b);
extern "C" u8 fn_801F2FAC(void* this_);
extern "C" void Actor_HitOverlappingPlayers(void* this_, s32 a, s32 b, s32 c);
extern "C" s32 Actor_FindOverlappingPlayer(void* this_, s32 a, s32 b, s32 c, s32 d);
extern "C" void Actor_FindNearestPlayer(void* this_, s32 a, u16* ang, s32* b, f32* dist, s32 c, s32 d, s32 e);
extern "C" u8 fn_801545C0(void* this_, s32 a, s32 b);
extern "C" void fn_801545F0(void* pos, void* vel);
extern "C" s32 fn_8015461C(void* this_);
extern "C" s32 fn_801545E8(void* this_);
extern "C" s32 fn_80154510(void* this_);
extern "C" void fn_80154558(void* a, void* b);
extern "C" void fn_80154590(void* p, f32 a, f32 b, f32 c, f32 d);
extern "C" void fn_80154718(void* p);
extern "C" void fn_801546BC(void* p);
extern "C" f32 fn_80154744(void);
extern "C" f32 fn_801544E4(s32 a);
extern "C" f32 fn_801544FC(s32 a);
extern "C" f32* fn_801544DC(void* p);
extern "C" f32 fn_8015436C(f32 x);
extern "C" f32 fn_80154378(f32 x);
extern "C" s32 fn_8015465C(f32 x, f32 y);
extern "C" s32 fn_801542AC(u32 name, s32 room, void* list, s32 max);
extern "C" s32 fn_80154310(u32 name, s32 room, void* pos, s32 a, s32 b, s32 c);
extern "C" void* fn_8015445C(s32 id);
extern "C" void* fn_801826A4(s32 room);
extern "C" void UpdateEmitterPosition(void* p, f32* pos, s32 a, s32 b, s32 c);
extern "C" void* SpawnParticleEffect(s32 room, f32* pos, f32 scale, s32 kind, s32 a, s32 b, s32 c, s32 d, s32 e);
extern "C" s32 fn_8018A660(void);
extern "C" u8 fn_8018A5B0(void* p);
extern "C" void* fn_8018A6AC(void);
extern "C" void fn_8018A63C(void);
extern "C" void fn_8018A598(void* this_, s32 a);
extern "C" s32 fn_8018DA6C(char* this_);
extern "C" void fn_8018DC70(char* this_, s32 mode);
extern "C" void bph2_advanceAnim(char* this_);
extern "C" void Sound_StartBgm(void* p, s32 a, s32 b, s32 c);
extern "C" void fn_8022ADE4(void);
extern "C" bool Player_IsEnabled(s32 idx);
extern "C" s32 GetPlayerRoom(s32 idx);
extern "C" bool fn_8022F478(s32 idx);
extern "C" bool Players_GetField_0x454(s32 idx);
extern "C" void Players_SetGroupHoldMode(s32 idx, s32 p);
extern "C" f32* GetPlayerPosition(s32 idx);
extern "C" u8 IsPlayerLinked(s32 idx);
extern "C" s32 GetPlayerLinkTargetIndex(s32 idx);
extern "C" u8 fn_8022D75C(s32 idx);
extern "C" void fn_802303FC(s32 idx, f32* pos, s32 a);
extern "C" void SetPlayerPoseAtPosition(s32 idx, void* pos, s32 a, s32 b, s32 c, s32 d, s32 e);
extern "C" void SetPlayerFormation(s32 idx, s32 a, s32 b);
extern "C" u8 fn_802317F0(s32 idx, s32 room, f32* from, void* to, s32 a);
extern "C" u8 fn_802308E0(s32 idx);
extern "C" void fn_80230C6C(s32 idx);
extern "C" f32 Player_GetStickXByIndex(s32 idx);
extern "C" f32 Player_GetStickYByIndex(s32 idx);
extern const f32 lbl_8053E108;
extern const f32 lbl_8053E10C;
extern const f32 lbl_8053E110;
extern const f32 lbl_8053E114;
extern f32 lbl_8053E118;
extern const f32 lbl_8053E11C;
extern const f32 lbl_8053E120;
extern const f32 lbl_8053E124;
extern const f32 lbl_8053E128;
extern const f32 lbl_8053E12C;
extern const f32 lbl_8053E130;
extern const f32 lbl_8053E134;
extern const f32 lbl_8053E138;
extern const f32 lbl_8053E13C;
extern const f32 lbl_8053E140;
extern const f32 lbl_8053E144;
extern const f32 lbl_8053E148;
extern const f32 lbl_8053E14C;
extern const f32 lbl_8053E150;
extern f32 lbl_8053E154;
extern const f32 lbl_8053E158;
extern const f32 lbl_8053E15C;
extern const f32 lbl_8053E160;
extern f32 lbl_8053E164;
extern const f32 lbl_8053E168;
extern const f32 lbl_8053E16C;
extern const f32 lbl_8053E170;
extern const f32 lbl_8053E174;
extern const f32 lbl_8053E178;
extern const f32 lbl_8053E17C;
extern const f32 lbl_8053E180;
extern const f32 lbl_8053E184;
extern const f32 lbl_8053E188;
extern const f32 lbl_8053E18C;
extern const f32 lbl_8053E190;
extern const f32 lbl_8053E194;
extern const f32 lbl_8053E198;
extern const f32 lbl_8053E19C;
extern const f32 lbl_8053E1A0;
extern s32 bph2_gbaRoom;
extern s32 lbl_80539FD0;
extern u8 bph2_gbaPos[0xC];
extern s32 bph2_animFrameDurations[];
s32 bph2_animFrameDurations[] = {8, 8, 8, 8, 8, 8, 6, 9, 13, 17, 9, 6, 6, 8, 4, 4, 4, 4, 7, 7, 8, 11, 14, 12, 10, 20, 4, 4, 4, 4, 8, 8, 9, 10, 11, 13, 16, 26, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 8, 8, 8, 8, 8, 8, 0, 7, 7, 7, 6, 6, 6, 6, 6, 6, 6, 6, 20, 3, 3, 3, 3};
static s32 walk[] = {0, 1, 2, 1};
static s32 shakeFrames[] = {0, 1, 2, 3, 4, 0, 1, 2, 3, 4};
static s32 shakeTimes[] = {6, 6, 6, 6, 6, 6, 6, 6, 6, 40};
static s32 hurtFrames[] = {0, 5, 6, 7, 8};
static s32 hurtTimes[] = {5, 5, 5, 5, 40};
// virtual interface of the actors bph2 drives (Actor vtable slots, placeholder names)
struct Bph2Actor {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual u8 v09(f32 a, f32 b, f32 c);
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual s32 v13();
};
static inline bool bph2IsGba(const char* p) { return *(s32*)(p + 0x26c) != 0; }
extern "C" void fn_8018AFFC(char* this_) {
    f32 sp50[4];
    fn_8017EC5C(sp50, -30.0f, -30.0f, 30.0f, 30.0f);
    f32 sp14[2];
    fn_8018E964(sp14, *(f32*)(this_ + 0xc), *(f32*)(this_ + 0x10));
    JGeometry::TVec3<f32> sp44;
    JGeometry::TVec3<f32> sp38;
    f32 sp28[4];
    f32 sp10;
    u16 sp8;
    s32 spC;
    void* sp3060[0x400];
    void* sp2060[0x400];
    void* sp1060[0x400];
    void* sp60[0x400];
    u8 flag;
    u8 hit;
    BOOL gba;
    char* obj;
    f32 dx;
    f32 dy;

    spC = -1;
    flag = 0;
    ApproachClamped(this_ + 0x294, *(f32*)(this_ + 0x298), lbl_8053E110, lbl_8053E114);
    *(s32*)(this_ + 0x108) = 0x2710;
    if (*(s32*)(this_ + 0x26c) == 0) {
        fn_8017ECC0();
    }
    if (((Bph2Actor*)this_)->v09(0.0f, lbl_8053E0CC, lbl_8053E118)) {
        *(s32*)(this_ + 0x24c) = *(s32*)(this_ + 0x24c) + 1;
        *(s32*)(this_ + 0x24c) = *(s32*)(this_ + 0x24c) & 0xf;
        if (*(s32*)(this_ + 0x24c) == 0) {
            fn_8018E8C0(&sp44.x, (f32*)(this_ + 0xc));
            sp44.x += lbl_8053E11C - lbl_8053E120 * fn_80154744();
            sp44.y += lbl_8053E11C - lbl_8053E120 * fn_80154744();
            SpawnParticleEffect(*(s32*)(this_ + 0x4), &sp44.x, lbl_8053E0D0, 0x1ff, 1, 2, 0, 0, 1);
        }
        fn_8018E8C0(&sp44.x, (f32*)(this_ + 0xc));
        sp44.y -= lbl_8053E124;
        fn_8017EC70(&sp44, lbl_8053E0D0);
    }
    gba = TRUE;
    if (*(s32*)(this_ + 0x26c) == 0) {
        gba = FALSE;
    }
    if (fn_801F3D94(this_, gba) != 0) {
        if (*(s32*)(this_ + 0x26c) == 0) {
            *(f32*)(this_ + 0x2b4) = lbl_8053E128;
            *(f32*)(this_ + 0x14) = lbl_8053E128;
            *(f32*)(this_ + 0x44) = 0.0f;
        }
        if (*(s32*)(this_ + 0x26c) == 1) {
            fn_801545C0(this_, 0, 0);
            return;
        }
    }
    if (*(s32*)(this_ + 0x26c) == 1 && lbl_80539FCC >= 0 && *(s32*)(this_ + 0x230) != 0x1f &&
        *(s32*)(this_ + 0x230) != 0x20 && *(s32*)(this_ + 0x230) != 0x21 && *(s32*)(this_ + 0x240) == 0 &&
        lbl_80539FD0 > 0 && lbl_80539FCC != 0xa && fn_801F2FAC(this_)) {
        fn_801545C0(this_, 0, 0);
        Actor_PlaySound(this_, 0x40014, 0);
        *(s32*)(this_ + 0x230) = 0x1f;
        return;
    }
    ApproachClamped(this_ + 0x2d0, *(f32*)(this_ + 0x2dc), lbl_8053E12C, lbl_8053E130);
    ApproachClamped(this_ + 0x2d4, *(f32*)(this_ + 0x2e0), lbl_8053E12C, lbl_8053E130);
    ApproachClamped(this_ + 0x3c, *(f32*)(this_ + 0x2ac), lbl_8053E134, *(f32*)(this_ + 0x2b8));
    ApproachClamped(this_ + 0x40, *(f32*)(this_ + 0x2b0), lbl_8053E134, *(f32*)(this_ + 0x2bc));
    ApproachClamped(this_ + 0x2b8, lbl_8053E0D0, lbl_8053E134, lbl_8053E134);
    ApproachClamped(this_ + 0x2bc, lbl_8053E0D0, lbl_8053E134, lbl_8053E134);
    if (*(s32*)(this_ + 0x26c) == 0) {
        *(f32*)(this_ + 0x2b4) = lbl_8053E138 * fn_801544E4(*(s16*)(this_ + 0x278)) + lbl_8053E128;
        *(s16*)(this_ + 0x278) += 0x300;
        *(f32*)(this_ + 0x28c) = fn_801544FC((s16)*(s32*)(this_ + 0x250));
        *(s32*)(this_ + 0x250) += *(s32*)(this_ + 0x274);
        ApproachClamped(this_ + 0x280, *(f32*)(this_ + 0x284), lbl_8053E0E8, lbl_8053E130);
        ApproachClamped(this_ + 0x14, *(f32*)(this_ + 0x2b4), lbl_8053E12C, *(f32*)(this_ + 0x2c0));
    }
    fn_801545F0(this_ + 0xc, this_ + 0x3c);
    if (*(s32*)(this_ + 0x26c) == 0) {
        s32 state;
        f32 margin;
        ((void (*)(void*))fn_8018E890)(sp28);
        fn_8017EC38(sp28, fn_801826A4(fn_8015461C(this_)));
        if (*(void**)(this_ + 0x330) != 0) {
            fn_8018E8C0(&sp44.x, (f32*)(this_ + 0xc));
            sp44.x -= lbl_8053E0DC;
            sp44.x += lbl_8053E0F0 * fn_801544FC((s32)(lbl_8053E0F4 * *(f32*)(this_ + 0x28c)));
            sp44.y += lbl_8053E124;
            UpdateEmitterPosition(*(void**)(this_ + 0x330), &sp44.x, 1, 2, 1);
        }
        state = *(s32*)(this_ + 0x230);
        if (state != 0x14 && state != 0x15 && state != 0x13 && state != 0x16 &&
            (state != 0x17 || *(s32*)(this_ + 0x258) != 0)) {
            margin = lbl_8053E13C;
            if (state == 0xb) {
                margin = lbl_8053E120;
            }
            if (*(f32*)(this_ + 0x10) < sp28[1] + margin) {
                if (*(f32*)(this_ + 0x40) < 0.0f) {
                    *(f32*)(this_ + 0x2b0) = 0.0f;
                    *(f32*)(this_ + 0x40) = 0.0f;
                    *(f32*)(this_ + 0x10) = sp28[1] + margin;
                }
                flag = 1;
            }
            margin = lbl_8053E120;
            if (*(s32*)(this_ + 0x230) == 0xb) {
                margin = lbl_8053E140;
            }
            if (*(f32*)(this_ + 0x10) > sp28[3] - margin) {
                if (*(f32*)(this_ + 0x40) > 0.0f) {
                    *(f32*)(this_ + 0x2b0) = 0.0f;
                    *(f32*)(this_ + 0x40) = 0.0f;
                    *(f32*)(this_ + 0x10) = sp28[3] - margin;
                }
                flag = 1;
            }
            if (*(f32*)(this_ + 0xc) < lbl_8053E120 + sp28[0]) {
                if (*(f32*)(this_ + 0x3c) < 0.0f) {
                    *(f32*)(this_ + 0x2ac) = 0.0f;
                    *(f32*)(this_ + 0x3c) = 0.0f;
                    *(f32*)(this_ + 0xc) = lbl_8053E120 + sp28[0];
                }
                flag = 1;
            }
            if (*(f32*)(this_ + 0xc) > sp28[2] - lbl_8053E120) {
                if (*(f32*)(this_ + 0x3c) > 0.0f) {
                    *(f32*)(this_ + 0x2ac) = 0.0f;
                    *(f32*)(this_ + 0x3c) = 0.0f;
                    *(f32*)(this_ + 0xc) = sp28[2] - lbl_8053E120;
                }
                flag = 1;
            }
        }
        fn_8018E8C0(&sp44.x, (f32*)(this_ + 0xc));
        sp44.x -= lbl_8053E0CC;
        sp44.y -= lbl_8053E120;
        fn_80154718(&sp44);
        if (*(s32*)(this_ + 0x230) == 1 || *(s32*)(this_ + 0x230) == 2) {
            fn_8017EC70(&sp44, lbl_8053E0D0);
            fn_8017ED08();
        }
    }
    if (*(s32*)(this_ + 0x26c) == 1 && lbl_80539FCC >= 0 && *(s32*)(this_ + 0x230) != 0x1f &&
        *(s32*)(this_ + 0x230) != 0x20 && *(s32*)(this_ + 0x230) != 0x22) {
        fn_8018E8C0(&sp44.x, (f32*)(this_ + 0xc));
        *(f32*)(this_ + 0x10) -= *(f32*)(this_ + 0x14);
        *(f32*)(this_ + 0x14) = 0.0f;
        Actor_HitOverlappingPlayers(this_, fn_80154510(this_), -1, 6);
        fn_8018E8C0((f32*)(this_ + 0xc), &sp44.x);
    }
    hit = 0;
    if (*(s32*)(this_ + 0x26c) == 1) {
        hit = fn_801545C0(this_, 0, 0);
    }
    switch (*(s32*)(this_ + 0x230)) {
    case 0:
        if (!((u8 (*)(u32))fn_8018E930)((*(u32*)(this_ + 0x90) >> 12) & 0x1f)) break;
        if (!((u8 (*)(u32))fn_8018E930)((*(u32*)(this_ + 0x90) >> 17) & 0x1f)) break;
        if (!((u8 (*)(u32))fn_8018E930)((*(u32*)(this_ + 0x90) >> 22) & 0x1f)) break;
        if (!((u8 (*)(u32))fn_8018E930)(*(u32*)(this_ + 0x90) >> 27)) break;
        fn_80154558(&sp50[0], sp14);
        fn_80154558(&sp50[2], sp14);
        if (!fn_8017EB94(sp50)) break;
        if (fn_8018A660() != 1) break;
        bph2_setAnim(this_, 0);
        fn_8022ADE4();
        *(s32*)(this_ + 0x234) = 0;
        fn_8017ED08();
        *(f32*)(this_ + 0x284) = lbl_8053E144;
        Actor_PlaySound(this_, 0x4001d, 0);
        *(s32*)(this_ + 0x230) = 1;
        break;
    case 1:
        *(f32*)(this_ + 0x288) = *(f32*)(this_ + 0x280);
        if (*(void**)(this_ + 0x330) == 0) {
            fn_8018E8C0(&sp44.x, (f32*)(this_ + 0xc));
            sp44.x -= lbl_8053E0DC;
            sp44.x += lbl_8053E0F0 * fn_801544FC((s32)(lbl_8053E0F4 * *(f32*)(this_ + 0x28c)));
            sp44.y += lbl_8053E124;
            *(void**)(this_ + 0x330) = SpawnParticleEffect(*(s32*)(this_ + 4), &sp44.x, lbl_8053E0D0, 0x56, 1, 2, 0, 0, 1);
        }
        if (*(f32*)(this_ + 0x280) < lbl_8053E148) break;
        Actor_PlaySound(this_, 0x40024, 0);
        *(f32*)(this_ + 0x280) = lbl_8053E144;
        *(f32*)(this_ + 0x288) = lbl_8053E144;
        *(s32*)(this_ + 0x230) = 2;
    case 2:
        dy = *(f32*)(this_ + 0x2a4) - lbl_8053E14C;
        ApproachClamped(this_ + 0x10, dy, lbl_8053E110, lbl_8053E0D0);
        if (fn_8015436C(*(f32*)(this_ + 0x10) - dy) > lbl_8053E0D0) {
            *(s32*)(this_ + 0x238) = 0x28;
            break;
        }
        if (*(s32*)(this_ + 0x238) != 0) break;
        bph2_setAnim(this_, 0xa);
        if (*(u8*)(this_ + 0x27a) == 0) break;
        bph2_setAnim(this_, 5);
        *(s32*)(this_ + 0x274) = 0x600;
        *(s32*)(this_ + 0x230) = 3;
    case 3:
        if (*(u8*)(this_ + 0x27a) == 0) {
            *(s32*)(this_ + 0x238) = 0x46;
            break;
        }
        if (*(s32*)(this_ + 0x238) == 1) {
            fn_8018E8DC((void*)((*(u32*)(this_ + 0x90) >> 12) & 0x1f), 0, (void*)0xff);
            fn_8018E8DC((void*)((*(u32*)(this_ + 0x90) >> 17) & 0x1f), 0, (void*)0xff);
            fn_8018E8DC((void*)((*(u32*)(this_ + 0x90) >> 22) & 0x1f), 0, (void*)0xff);
            fn_8018E8DC((void*)(*(u32*)(this_ + 0x90) >> 27), 0, (void*)0xff);
            if (*(void**)(this_ + 0x328) != 0) {
                fn_8017EAB4(*(void**)(this_ + 0x328));
                *(void**)(this_ + 0x328) = 0;
            }
            if (*(void**)(this_ + 0x32c) != 0) {
                fn_8017EAB4(*(void**)(this_ + 0x32c));
                *(void**)(this_ + 0x32c) = 0;
            }
            *(f32*)(this_ + 0x284) = lbl_8053E140;
        }
        if (!(*(f32*)(this_ + 0x280) < lbl_8053E150)) break;
        fn_801542AC(0x4C575357, fn_8015461C(this_), sp3060, -1);
        for (int i = 0; i < 4; i++) {
            if (sp3060[i] && (obj = (char*)sp3060[i]) != 0) {
                if (fn_8018A5B0(obj)) {
                    *(s32*)(this_ + 0x2e8 + i * 4) = ((Bph2Actor*)obj)->v13();
                    fn_8018E8C0((f32*)(this_ + 0x2f8 + i * 0xc), fn_801544DC(obj));
                }
            }
        }
        Sound_StartBgm(fn_8018A6AC(), 0x1000004, 0, 0);
        fn_8018A63C();
        *(f32*)(this_ + 0x280) = lbl_8053E140;
        *(s32*)(this_ + 0x244) = 0x12c;
        *(s32*)(this_ + 0x230) = 4;
        break;
    case 4: {
        f32 cnt;
        *(u8*)(this_ + 0x27b) = 0;
        *(s32*)(this_ + 0x27c) = -1;
        if (*(void**)(this_ + 0x328) != 0) {
            fn_8017EAB4(*(void**)(this_ + 0x328));
            *(void**)(this_ + 0x328) = 0;
        }
        if (*(void**)(this_ + 0x32c) != 0) {
            fn_8017EAB4(*(void**)(this_ + 0x32c));
            *(void**)(this_ + 0x32c) = 0;
        }
        *(f32*)(this_ + 0x284) = lbl_8053E140;
        *(s32*)(this_ + 0x274) = 0x300;
        bph2_setAnim(this_, 0);
        cnt = ((s32 (*)(void))fn_8018E89C)();
        f32 delay = 500.0f + 500.0f * cnt;
        *(s32*)(this_ + 0x23c) = (s32)(delay * fn_80154744() + delay);
        *(s32*)(this_ + 0x258) = 0;
        *(s32*)(this_ + 0x25c) = 0;
        *(s32*)(this_ + 0x230) = 5;
        break;
    }
    case 5:
        if (*(void**)(this_ + 0x330) == 0) {
            fn_8018E8C0(&sp44.x, (f32*)(this_ + 0xc));
            sp44.x -= lbl_8053E0DC;
            sp44.x += lbl_8053E0F0 * fn_801544FC((s32)(lbl_8053E0F4 * *(f32*)(this_ + 0x28c)));
            sp44.y += lbl_8053E124;
            *(void**)(this_ + 0x330) = SpawnParticleEffect(*(s32*)(this_ + 4), &sp44.x, lbl_8053E0D0, 0x56, 1, 2, 0, 0, 1);
        }
        if (lbl_8053E0F8 != *(f32*)(this_ + 0x284) && *(s32*)(this_ + 0x244) == 0) {
            for (int i = 0; i < 4; i++) {
                if (Player_IsEnabled(i) && fn_8015461C(this_) == GetPlayerRoom(i) && !fn_8022F478(i) && !Players_GetField_0x454(i)) {
                    f32 dx = *(f32*)(this_ + 0x2d0) - GetPlayerPosition(i)[0];
                    dy = *(f32*)(this_ + 0x2d4) - GetPlayerPosition(i)[1];
                    if (fn_80154378(dx * dx + dy * dy) < lbl_8053E0FC) {
                        if (fn_802308E0(i) != 1) return;
                        *(u8*)(this_ + 0x29c) = 1;
                        Actor_PlaySound(this_, 0x40024, 0);
                        *(s32*)(this_ + 0x27c) = i;
                        fn_8018E8C0((f32*)(this_ + 0x2dc), GetPlayerPosition(i));
                        *(s32*)(this_ + 0x230) = 0xa;
                        return;
                    }
                }
            }
        }
        if (*(s32*)(this_ + 0x23c) == 0) {
            *(s32*)(this_ + 0x230) = 0xc;
            break;
        }
        if (fn_8018DA6C(this_) != 0) break;
        dx = *(f32*)(this_ + 0x2a0) - *(f32*)(this_ + 0xc);
        dy = *(f32*)(this_ + 0x2a4) - *(f32*)(this_ + 0x10);
        if (flag == 1) {
            if (*(s32*)(this_ + 0x238) < 0x1e) {
                *(s32*)(this_ + 0x238) = 0x1e;
            }
            *(f32*)(this_ + 0x2ac) = lbl_8053E158 * fn_801544FC(fn_8015465C(dx, dy));
            *(f32*)(this_ + 0x2b0) = lbl_8053E158 * fn_801544E4(fn_8015465C(dx, dy));
            break;
        }
        if (*(s32*)(this_ + 0x238) != 0) break;
        if (fn_80154744() < lbl_8053E15C ||
            (*(f32*)(this_ + 0x2ac) == lbl_8053E0C8 && *(f32*)(this_ + 0x2b0) == lbl_8053E0C8)) {
            s32 ang = (s32)(lbl_8053E160 * fn_80154744());
            f32 rnd = fn_80154744();
            *(s32*)(this_ + 0x238) = (s32)(lbl_8053E164 * rnd + lbl_8053E164);
            *(f32*)(this_ + 0x2ac) = lbl_8053E158 * fn_801544FC(ang);
            *(f32*)(this_ + 0x2b0) = lbl_8053E158 * fn_801544E4(ang);
            *(f32*)(this_ + 0x2b8) = 0.0f;
            *(f32*)(this_ + 0x2bc) = 0.0f;
        } else {
            f32 rnd = fn_80154744();
            *(s32*)(this_ + 0x238) = (s32)(lbl_8053E118 * rnd + lbl_8053E118);
            *(f32*)(this_ + 0x2ac) = 0.0f;
            *(f32*)(this_ + 0x2b0) = 0.0f;
            *(f32*)(this_ + 0x2b8) = 0.0f;
            *(f32*)(this_ + 0x2bc) = 0.0f;
        }
        break;
    case 6:
        *(u8*)(this_ + 0x27b) = 0;
        bph2_setAnim(this_, 0xc);
        *(f32*)(this_ + 0x2ac) = 0.0f;
        *(f32*)(this_ + 0x2b0) = 0.0f;
        *(f32*)(this_ + 0x3c) = 0.0f;
        *(f32*)(this_ + 0x40) = 0.0f;
        dx = *(f32*)(this_ + 0x2a0) - *(f32*)(this_ + 0xc);
        dy = *(f32*)(this_ + 0x2a4) - *(f32*)(this_ + 0x10);
        *(s32*)(this_ + 0x258) = 0;
        *(s32*)(this_ + 0x25c) = (s16)fn_8015465C(dx, dy);
        *(f32*)(this_ + 0x2b8) = 0.0f;
        *(f32*)(this_ + 0x2bc) = 0.0f;
        *(s32*)(this_ + 0x230) = 7;
    case 7:
        if (!((u8 (*)(u32))fn_8018E930)((*(u32*)(this_ + 0x90) >> 12) & 0x1f) ||
            !((u8 (*)(u32))fn_8018E930)((*(u32*)(this_ + 0x90) >> 17) & 0x1f) ||
            !((u8 (*)(u32))fn_8018E930)((*(u32*)(this_ + 0x90) >> 22) & 0x1f) ||
            !((u8 (*)(u32))fn_8018E930)(*(u32*)(this_ + 0x90) >> 27)) {
            *(s32*)(this_ + 0x230) = 4;
            break;
        }
        Actor_PlaySound(this_, 0x40020, 0);
        fn_8018E8C0(&sp44.x, (f32*)(this_ + 0xc));
        *(f32*)(this_ + 0x10) -= *(f32*)(this_ + 0x14);
        *(f32*)(this_ + 0x14) = lbl_8053E0C8;
        if (*(u8*)(this_ + 0x27a) == 1 && *(f32*)(this_ + 0x2ac) == lbl_8053E0C8 &&
            *(f32*)(this_ + 0x2b0) == lbl_8053E0C8) {
            *(f32*)(this_ + 0x2ac) = lbl_8053E158 * fn_801544FC((s16)*(s32*)(this_ + 0x25c));
            *(f32*)(this_ + 0x2b0) = lbl_8053E158 * fn_801544E4((s16)*(s32*)(this_ + 0x25c));
        }
        if (flag == 1) {
            if (fn_80154744() < lbl_8053E0E8) {
                *(s32*)(this_ + 0x25c) += 0x2000;
            } else {
                *(s32*)(this_ + 0x25c) -= 0x2000;
            }
            *(s32*)(this_ + 0x25c) &= 0xffff;
            *(f32*)(this_ + 0x2ac) = lbl_8053E158 * fn_801544FC((s16)*(s32*)(this_ + 0x25c));
            *(f32*)(this_ + 0x2b0) = lbl_8053E158 * fn_801544E4((s16)*(s32*)(this_ + 0x25c));
            *(f32*)(this_ + 0x3c) = *(f32*)(this_ + 0x2ac);
            *(f32*)(this_ + 0x40) = *(f32*)(this_ + 0x2b0);
        }
        fn_80154590(this_ + 0x60, lbl_8053E168, lbl_8053E16C, lbl_8053E170, lbl_8053E124);
        if (fn_801F2FAC(this_)) {
            for (int i = 0; i < 4; i++) {
                s32 idx = Actor_FindOverlappingPlayer(this_, 0, 0, 1, i);
                *(f32*)(this_ + 0x2ac) = 0.0f;
                *(f32*)(this_ + 0x2b0) = 0.0f;
                *(f32*)(this_ + 0x3c) = 0.0f;
                *(f32*)(this_ + 0x40) = 0.0f;
                if (idx >= 0) {
                    if (IsPlayerLinked(idx)) {
                        *(s32*)(this_ + 0x254) = GetPlayerLinkTargetIndex(idx);
                    } else {
                        *(s32*)(this_ + 0x254) = idx;
                    }
                    fn_8018E8C0((f32*)(this_ + 0xc), &sp44.x);
                    *(f32*)(this_ + 0x280) = lbl_8053E0F8;
                    *(s32*)(this_ + 0x230) = 8;
                    break;
                }
            }
        }
        fn_80154590(this_ + 0x60, lbl_8053E174, lbl_8053E178, lbl_8053E17C, lbl_8053E11C);
        Actor_HitOverlappingPlayers(this_, fn_80154510(this_), -1, 6);
        fn_8018E8C0((f32*)(this_ + 0xc), &sp44.x);
        if (lbl_80539FD0 >= 9) break;
        *(s32*)(this_ + 0x258) = *(s32*)(this_ + 0x258) + 1;
        if (*(s32*)(this_ + 0x258) <= 0x258) break;
        *(u8*)(this_ + 0x27b) = 1;
        *(s32*)(this_ + 0x230) = 0xc;
        break;
    case 8:
        if (*(void**)(this_ + 0x328) != 0) {
            fn_8017EAB4(*(void**)(this_ + 0x328));
            *(void**)(this_ + 0x328) = 0;
        }
        if (*(void**)(this_ + 0x32c) != 0) {
            fn_8017EAB4(*(void**)(this_ + 0x32c));
            *(void**)(this_ + 0x32c) = 0;
        }
        Actor_PlaySound(this_, 0x40014, 0);
        bph2_setAnim(this_, 9);
        *(f32*)(this_ + 0x2ac) = 0.0f;
        *(f32*)(this_ + 0x2b0) = 0.0f;
        *(s32*)(this_ + 0x274) = 0x600;
        *(s32*)(this_ + 0x230) = 9;
    case 9:
        if (*(u8*)(this_ + 0x27a) == 0) break;
        if (*(s32*)(this_ + 0x254) >= 0 && Player_IsEnabled(*(s32*)(this_ + 0x254)) &&
            fn_8015461C(this_) == GetPlayerRoom(*(s32*)(this_ + 0x254))) {
            *(s32*)(this_ + 0x230) = 0x12;
            break;
        }
        *(s32*)(this_ + 0x230) = 0xa;
    case 0xa:
        *(f32*)(this_ + 0x2ac) = 0.0f;
        *(f32*)(this_ + 0x2b0) = 0.0f;
        bph2_setAnim(this_, 3);
        *(s32*)(this_ + 0x258) = 0;
        *(s32*)(this_ + 0x25c) = (s32)(lbl_8053E180 * fn_80154744());
        if (fn_80154744() < lbl_8053E0E8) {
            *(s32*)(this_ + 0x260) = 0x2000;
        } else {
            *(s32*)(this_ + 0x260) = 0xe000;
        }
        *(s32*)(this_ + 0x274) = 0x600;
        *(s32*)(this_ + 0x230) = 0xb;
    case 0xb:
        if (*(s32*)(this_ + 0x27c) >= 0) {
            if (Player_IsEnabled(*(s32*)(this_ + 0x27c)) && fn_8015461C(this_) == GetPlayerRoom(*(s32*)(this_ + 0x27c))) {
                fn_8018E8C0((f32*)(this_ + 0x2dc), GetPlayerPosition(*(s32*)(this_ + 0x27c)));
            } else {
                *(s32*)(this_ + 0x27c) = -1;
            }
        }
        if (fn_8018DA6C(this_) != 0) break;
        fn_8018DC70(this_, 0);
        if (*(u8*)(this_ + 0x27a) != 1) break;
        if (*(s32*)(this_ + 0x27c) >= 0) {
            Players_SetGroupHoldMode(*(s32*)(this_ + 0x27c), 0);
            *(s32*)(this_ + 0x27c) = -1;
            *(u8*)(this_ + 0x29c) = 0;
        }
        *(s32*)(this_ + 0x258) = *(s32*)(this_ + 0x258) + 1;
        if (*(f32*)(this_ + 0x2ac) == lbl_8053E0C8 && *(f32*)(this_ + 0x2b0) == lbl_8053E0C8) {
            *(f32*)(this_ + 0x2ac) = lbl_8053E184 * fn_801544FC((s16)*(s32*)(this_ + 0x25c));
            *(f32*)(this_ + 0x2b0) = lbl_8053E184 * fn_801544E4((s16)*(s32*)(this_ + 0x25c));
        }
        if (flag == 1) {
            *(s32*)(this_ + 0x25c) += *(s32*)(this_ + 0x260);
            *(s32*)(this_ + 0x25c) &= 0xffff;
            *(f32*)(this_ + 0x2ac) = lbl_8053E184 * fn_801544FC((s16)*(s32*)(this_ + 0x25c));
            *(f32*)(this_ + 0x2b0) = lbl_8053E184 * fn_801544E4((s16)*(s32*)(this_ + 0x25c));
            *(f32*)(this_ + 0x3c) = *(f32*)(this_ + 0x2ac);
            *(f32*)(this_ + 0x40) = *(f32*)(this_ + 0x2b0);
        }
        for (int i = 0; i < 4; i++) {
            if ((*(s32*)(this_ + 0x258) & 0x1f) == 0 &&
                ((u8 (*)(s32))fn_8018E930)(*(s32*)(this_ + 0x2e8 + i * 4)) &&
                fn_8015436C(*(f32*)(this_ + 0x2f8 + i * 0xc) - *(f32*)(this_ + 0xc)) < lbl_8053E0EC &&
                *(f32*)(this_ + 0x10) - lbl_8053E0CC < *(f32*)(this_ + 0x2fc + i * 0xc) &&
                fn_8015436C(*(f32*)(this_ + 0x2fc + i * 0xc) - *(f32*)(this_ + 0x10)) < lbl_8053E100) {
                fn_8018E8DC(*(void**)(this_ + 0x2e8 + i * 4), 0, (void*)0xff);
                if (fn_801542AC(0x504F4F48, fn_8015461C(this_), sp2060, -1) < 8) {
                    fn_80154310(0x504F4F48, fn_8015461C(this_), this_ + 0x2f8 + i * 0xc, 9, -1, -1);
                }
            }
        }
        if (*(s32*)(this_ + 0x258) <= 0x258) break;
        *(s32*)(this_ + 0x258) = 0;
        *(s32*)(this_ + 0x25c) = 0;
        *(s32*)(this_ + 0x244) = 0x12c;
        *(s32*)(this_ + 0x230) = 4;
        break;
    case 0xc:
        *(f32*)(this_ + 0x2ac) = 0.0f;
        *(f32*)(this_ + 0x2b0) = 0.0f;
        Actor_PlaySound(this_, 0x40024, 0);
        *(s32*)(this_ + 0x274) = 0x600;
        *(s32*)(this_ + 0x230) = 0xd;
    case 0xd:
        if (fn_8018DA6C(this_) != 0) break;
        dy = *(f32*)(this_ + 0x2a4) - lbl_8053E14C;
        ApproachClamped(this_ + 0x10, dy, lbl_8053E110, lbl_8053E0D0);
        ApproachClamped(this_ + 0xc, *(f32*)(this_ + 0x2a0), lbl_8053E110, lbl_8053E0D0);
        if (fn_8015436C(*(f32*)(this_ + 0x10) - dy) > lbl_8053E0D0 ||
            fn_8015436C(*(f32*)(this_ + 0xc) - *(f32*)(this_ + 0x2a0)) > lbl_8053E0D0) {
            *(s32*)(this_ + 0x238) = 0x28;
            break;
        }
        if (*(s32*)(this_ + 0x238) != 0) break;
        bph2_setAnim(this_, 0xa);
        if (*(u8*)(this_ + 0x27a) == 0) break;
        bph2_setAnim(this_, 5);
        *(s32*)(this_ + 0x258) = 0;
        *(s32*)(this_ + 0x230) = 0xe;
    case 0xe:
        if (fn_8018DA6C(this_) != 0) break;
    case 0x11:
        if (*(u8*)(this_ + 0x27a) == 1) {
            fn_8018DC70(this_, 1);
            *(s32*)(this_ + 0x258) = *(s32*)(this_ + 0x258) + 1;
        }
        if (*(s32*)(this_ + 0x258) <= 0x46) break;
        for (int i = 0; i < 4; i++) {
            if (((u8 (*)(s32))fn_8018E930)(*(s32*)(this_ + 0x2e8 + i * 4))) {
                if (fn_801542AC(0x504F4F48, fn_8015461C(this_), sp1060, -1) < 8) {
                    fn_80154310(0x504F4F48, fn_8015461C(this_), this_ + 0x2f8 + i * 0xc, 9, -1, -1);
                }
                fn_8018E8DC(*(void**)(this_ + 0x2e8 + i * 4), 0, (void*)0xff);
            }
        }
        *(s32*)(this_ + 0x230) = 4;
        break;
    case 0xf:
        *(f32*)(this_ + 0x2ac) = 0.0f;
        *(f32*)(this_ + 0x2b0) = 0.0f;
        *(s32*)(this_ + 0x274) = 0x600;
        *(f32*)(this_ + 0x284) = lbl_8053E140;
        if (*(s32*)(this_ + 0x254) >= 0) {
            if (fn_8022D75C(*(s32*)(this_ + 0x254)) == 1) break;
        }
        *(s32*)(this_ + 0x254) = -1;
        *(s32*)(this_ + 0x274) = 0x600;
        bph2_setAnim(this_, 0xa);
        Actor_PlaySound(this_, 0x40024, 0);
        *(s32*)(this_ + 0x230) = 0x10;
    case 0x10:
        dy = *(f32*)(this_ + 0x2a4) - lbl_8053E14C;
        ApproachClamped(this_ + 0x10, dy, lbl_8053E0E8, lbl_8053E188);
        ApproachClamped(this_ + 0xc, *(f32*)(this_ + 0x2a0), lbl_8053E0E8, lbl_8053E188);
        if (fn_8015436C(*(f32*)(this_ + 0x10) - dy) > lbl_8053E0D0) break;
        if (fn_8015436C(*(f32*)(this_ + 0xc) - *(f32*)(this_ + 0x2a0)) > lbl_8053E0D0) break;
        bph2_setAnim(this_, 5);
        *(s32*)(this_ + 0x258) = 0;
        *(s32*)(this_ + 0x230) = 0x11;
        break;
    case 0x12:
        *(f32*)(this_ + 0x2ac) = 0.0f;
        *(f32*)(this_ + 0x2b0) = 0.0f;
        if (*(s32*)(this_ + 0x254) >= 0 && Player_IsEnabled(*(s32*)(this_ + 0x254)) &&
            fn_8015461C(this_) == GetPlayerRoom(*(s32*)(this_ + 0x254))) {
            *(s32*)(this_ + 0x230) = 0x13;
            break;
        }
        *(s32*)(this_ + 0x230) = 0xa;
        break;
    case 0x13:
        if (*(s32*)(this_ + 0x254) >= 0 && Player_IsEnabled(*(s32*)(this_ + 0x254)) &&
            fn_8015461C(this_) == GetPlayerRoom(*(s32*)(this_ + 0x254))) {
            f32 dx = GetPlayerPosition(*(s32*)(this_ + 0x254))[0] - *(f32*)(this_ + 0xc);
            dy = (GetPlayerPosition(*(s32*)(this_ + 0x254))[1] - lbl_8053E120) - *(f32*)(this_ + 0x10);
            if (fn_80154378(dx * dx + dy * dy) > lbl_8053E0CC) {
                *(f32*)(this_ + 0x2ac) = lbl_8053E18C * fn_801544FC(fn_8015465C(dx, dy));
                *(f32*)(this_ + 0x2b0) = lbl_8053E18C * fn_801544E4(fn_8015465C(dx, dy));
                break;
            }
            *(f32*)(this_ + 0x2ac) = 0.0f;
            *(f32*)(this_ + 0x2b0) = 0.0f;
            SetPlayerFormation(*(s32*)(this_ + 0x254), 5, 0);
            if (!fn_802308E0(*(s32*)(this_ + 0x254))) break;
            bph2_setAnim(this_, 1);
            for (int i = 0; i < 4; i++) {
                fn_80230C6C(i);
            }
            *(u8*)(this_ + 0x29c) = 1;
            *(s32*)(this_ + 0x230) = 0x14;
            break;
        }
        *(s32*)(this_ + 0x230) = 0xa;
        break;
    case 0x14:
        if (*(s32*)(this_ + 0x254) >= 0 && Player_IsEnabled(*(s32*)(this_ + 0x254)) &&
            fn_8015461C(this_) == GetPlayerRoom(*(s32*)(this_ + 0x254))) {
            fn_8018E8C0((f32*)(this_ + 0x2c4), GetPlayerPosition(*(s32*)(this_ + 0x254)));
        }
        *(f32*)(this_ + 0x2ac) = 0.0f;
        *(f32*)(this_ + 0x2b0) = 0.0f;
        *(s32*)(this_ + 0x258) = 1;
        *(s32*)(this_ + 0x25c) = 0;
        *(s32*)(this_ + 0x238) = 0x190;
        *(s32*)(this_ + 0x23c) = 4;
        *(f32*)(this_ + 0x290) = lbl_8053E0D0;
        *(s32*)(this_ + 0x274) = 0x600;
        *(s32*)(this_ + 0x230) = 0x15;
    case 0x15:
        if (*(s32*)(this_ + 0x25c) == 0) {
            if (*(u8*)(this_ + 0x27a) == 0) {
                fn_802303FC(*(s32*)(this_ + 0x254), GetPlayerPosition(*(s32*)(this_ + 0x254)), 0xff);
                break;
            }
            if (*(s32*)(this_ + 0x254) >= 0 && bph2_gbaRoom > -1 &&
                (((f32*)bph2_gbaPos)[0] > 0.0f || ((f32*)bph2_gbaPos)[1] > 0.0f)) {
                f32 dz;
                fn_8018E8C0(&sp44.x, (f32*)(this_ + 0xc));
                sp44.x -= lbl_8053E190;
                sp44.y -= lbl_8053E11C;
                ApproachClamped(this_ + 0x2c4, sp44.x, lbl_8053E134, *(f32*)(this_ + 0x290));
                ApproachClamped(this_ + 0x2c8, sp44.y, lbl_8053E134, *(f32*)(this_ + 0x290));
                ApproachClamped(this_ + 0x2cc, sp44.z, lbl_8053E134, *(f32*)(this_ + 0x290));
                dx = *(f32*)(this_ + 0x2c4) - sp44.x;
                dy = *(f32*)(this_ + 0x2c8) - sp44.y;
                dz = *(f32*)(this_ + 0x2cc) - sp44.z;
                if (fn_80154378(dx * dx + dy * dy + dz * dz) < lbl_8053E0EC) {
                    *(f32*)(this_ + 0x290) = lbl_8053E18C;
                }
                SetPlayerPoseAtPosition(*(s32*)(this_ + 0x254), this_ + 0x2c4, *(s32*)(this_ + 0x258) + 0xaf, 0xff, -0x80, -0x80, 1);
                for (int i = 0; i < 4; i++) {
                    if (Player_IsEnabled(i) && fn_8015461C(this_) == GetPlayerRoom(i) && IsPlayerLinked(i) &&
                        *(s32*)(this_ + 0x254) == GetPlayerLinkTargetIndex(i)) {
                        fn_8018E8C0(&sp38.x, GetPlayerPosition(i));
                        ApproachClamped(&sp38.x, sp44.x, lbl_8053E134, lbl_8053E130 * *(f32*)(this_ + 0x290));
                        ApproachClamped(&sp38.y, sp44.y, lbl_8053E134, lbl_8053E130 * *(f32*)(this_ + 0x290));
                        ApproachClamped(&sp38.z, sp44.z, lbl_8053E134, lbl_8053E130 * *(f32*)(this_ + 0x290));
                        SetPlayerPoseAtPosition(i, &sp38, *(s32*)(this_ + 0x258) + 0xaf, 0xff, -0x80, -0x80, 1);
                    }
                }
                if (*(s32*)(this_ + 0x23c) == 0) {
                    *(s32*)(this_ + 0x258) = *(s32*)(this_ + 0x258) + 1;
                    if (*(s32*)(this_ + 0x258) > 3) {
                        *(s32*)(this_ + 0x258) = 3;
                    }
                    *(s32*)(this_ + 0x23c) = 4;
                }
                dx = GetPlayerPosition(*(s32*)(this_ + 0x254))[0] - sp44.x;
                dy = GetPlayerPosition(*(s32*)(this_ + 0x254))[1] - sp44.y;
                if (fn_80154378(dx * dx + dy * dy) > lbl_8053E0E4) break;
                Actor_PlaySound(this_, 0x4005c, 0);
                bph2_setAnim(this_, 7);
                *(s32*)(this_ + 0x25c) = 1;
                Players_SetGroupHoldMode(*(s32*)(this_ + 0x254), 0);
                *(u8*)(this_ + 0x29c) = 0;
            } else {
                *(s32*)(this_ + 0x254) = -1;
                *(s32*)(this_ + 0x230) = 4;
            }
        }
        if (*(s32*)(this_ + 0x25c) == 0) break;
        fn_8018E8C0(&sp44.x, (f32*)bph2_gbaPos);
        sp44.x -= lbl_8053E120;
        SetPlayerFormation(*(s32*)(this_ + 0x254), 5, 0);
        if (!fn_802317F0(*(s32*)(this_ + 0x254), bph2_gbaRoom, GetPlayerPosition(*(s32*)(this_ + 0x254)), &sp44, 0x1d)) break;
        fn_8018E8C0(&sp44.x, (f32*)(this_ + 0xc));
        sp44.y += lbl_8053E11C;
        bph2_gbaRoom = fn_8015461C(this_);
        fn_8018E8C0((f32*)bph2_gbaPos, &sp44.x);
        *(s32*)(this_ + 0x25c) = 0;
        lbl_80539FCC = *(s32*)(this_ + 0x254);
        *(s32*)(this_ + 0x230) = 0x16;
        break;
    case 0x16:
        if (*(void**)(this_ + 0x328) != 0) {
            fn_8017EAB4(*(void**)(this_ + 0x328));
            *(void**)(this_ + 0x328) = 0;
        }
        if (*(void**)(this_ + 0x32c) != 0) {
            fn_8017EAB4(*(void**)(this_ + 0x32c));
            *(void**)(this_ + 0x32c) = 0;
        }
        for (int i = 0; i < 4; i++) {
            if (i != *(s32*)(this_ + 0x254) && Player_IsEnabled(i) && IsPlayerLinked(i) &&
                *(s32*)(this_ + 0x254) == GetPlayerLinkTargetIndex(i)) {
                fn_8018E8C0(&sp38.x, GetPlayerPosition(i));
                ApproachClamped(&sp38.x, *(f32*)(this_ + 0x2c4), lbl_8053E134, lbl_8053E130 * *(f32*)(this_ + 0x290));
                ApproachClamped(&sp38.y, *(f32*)(this_ + 0x2c8), lbl_8053E134, lbl_8053E130 * *(f32*)(this_ + 0x290));
                ApproachClamped(&sp38.z, *(f32*)(this_ + 0x2cc), lbl_8053E134, lbl_8053E130 * *(f32*)(this_ + 0x290));
                SetPlayerPoseAtPosition(i, &sp38, *(s32*)(this_ + 0x258) + 0xaf, 0xff, -0x80, -0x80, 1);
            }
        }
        if (fn_8022D75C(*(s32*)(this_ + 0x254)) == 1) break;
        Players_SetGroupHoldMode(*(s32*)(this_ + 0x254), 0);
        *(s32*)(this_ + 0x258) = 0;
        *(s32*)(this_ + 0x230) = 0x17;
    case 0x17:
        if (*(s32*)(this_ + 0x258) == 0) {
            ApproachClamped(this_ + 0x10, *(f32*)(this_ + 0x2a4), lbl_8053E12C, lbl_8053E18C);
            ApproachClamped(this_ + 0xc, *(f32*)(this_ + 0x2a0), lbl_8053E12C, lbl_8053E18C);
            if (fn_8015436C(*(f32*)(this_ + 0x10) - *(f32*)(this_ + 0x2a4)) > lbl_8053E0D0) break;
            if (fn_8015436C(*(f32*)(this_ + 0xc) - *(f32*)(this_ + 0x2a0)) > lbl_8053E0D0) break;
            *(s32*)(this_ + 0x258) = 1;
        }
        fn_8018E8C0(&sp44.x, (f32*)(this_ + 0xc));
        *(f32*)(this_ + 0x10) -= *(f32*)(this_ + 0x14);
        *(f32*)(this_ + 0x14) = 0.0f;
        Actor_HitOverlappingPlayers(this_, fn_80154510(this_), -1, 6);
        fn_8018E8C0((f32*)(this_ + 0xc), &sp44.x);
        if (*(s32*)(this_ + 0x254) >= 0 && Player_IsEnabled(*(s32*)(this_ + 0x254)) &&
            lbl_80539FCC == *(s32*)(this_ + 0x254)) {
            if (!Players_GetField_0x454(*(s32*)(this_ + 0x254))) {
                *(f32*)(this_ + 0x2ac) = lbl_8053E130 * Player_GetStickXByIndex(*(s32*)(this_ + 0x254));
                *(f32*)(this_ + 0x2b0) = lbl_8053E194 * Player_GetStickYByIndex(*(s32*)(this_ + 0x254));
                break;
            }
            *(f32*)(this_ + 0x2ac) = 0.0f;
            *(f32*)(this_ + 0x2b0) = 0.0f;
            break;
        }
        *(f32*)(this_ + 0x2ac) = 0.0f;
        *(f32*)(this_ + 0x2b0) = 0.0f;
        *(f32*)(this_ + 0x3c) = 0.0f;
        *(f32*)(this_ + 0x40) = 0.0f;
        if (lbl_80539FD0 <= 0) {
            s32 n = fn_801542AC(0x504F4F48, fn_8015461C(this_), sp60, -1);
            for (int i = 0; i < n; i++) {
                if (sp60[i] && (obj = (char*)sp60[i]) != 0) {
                    fn_8018E894(obj, 1);
                }
            }
        }
        *(s32*)(this_ + 0x230) = 0x18;
        break;
    case 0x18:
        ApproachClamped(this_ + 0x10, *(f32*)(this_ + 0x2a4) - lbl_8053E0CC, lbl_8053E12C, lbl_8053E18C);
        ApproachClamped(this_ + 0xc, *(f32*)(this_ + 0x2a0), lbl_8053E12C, lbl_8053E18C);
        if (fn_8015436C(*(f32*)(this_ + 0x10) - (*(f32*)(this_ + 0x2a4) - lbl_8053E0CC)) > lbl_8053E0D0) break;
        if (fn_8015436C(*(f32*)(this_ + 0xc) - *(f32*)(this_ + 0x2a0)) > lbl_8053E0D0) break;
        if (lbl_80539FCC == 0xa) {
            lbl_80539FCC = *(s32*)(this_ + 0x254);
            if (lbl_80539FD0 > 0) {
                bph2_setAnim(this_, 0xb);
            }
            fn_8018E8C0(&sp44.x, (f32*)(this_ + 0xc));
            sp44.y += lbl_8053E11C;
            bph2_gbaRoom = fn_8015461C(this_);
            fn_8018E8C0((f32*)bph2_gbaPos, &sp44.x);
        }
        if (lbl_80539FCC >= 0) break;
        if (lbl_80539FD0 > 0) {
            *(s32*)(this_ + 0x230) = 0xf;
            break;
        }
        ((Bph2Actor*)this_)->v07();
        *(s32*)(this_ + 0x230) = 0x19;
        break;
    case 0x1a:
        fn_8018E8C0((f32*)(this_ + 0xc), (f32*)(this_ + 0x2a0));
        if (lbl_80539FCC < 0) break;
        if (fn_8015461C(this_) != GetPlayerRoom(lbl_80539FCC)) break;
        if (fn_8022D75C(lbl_80539FCC) == 1) break;
        *(s32*)(this_ + 0x244) = 0x384;
        *(s32*)(this_ + 0x258) = 3;
        *(s32*)(this_ + 0x238) = (s32)(lbl_8053E140 * fn_80154744()) + 0x64;
    case 0x1b:
        *(s32*)(this_ + 0x234) = 8;
        *(s32*)(this_ + 0x24c) = 0;
        *(s32*)(this_ + 0x250) = 0;
        *(s32*)(this_ + 0x254) = 0;
        *(s32*)(this_ + 0x23c) = 0;
        *(s32*)(this_ + 0x240) = 0;
        *(s32*)(this_ + 0x264) = walk[*(s32*)(this_ + 0x24c)];
        if (*(s32*)(this_ + 0x238) == 0) {
            *(s32*)(this_ + 0x238) = (s32)(lbl_8053E118 * fn_80154744()) + 0x32;
        }
        *(s32*)(this_ + 0x230) = 0x1c;
    case 0x1c:
        if (*(f32*)(this_ + 0x14) > 0.0f) {
            *(f32*)(this_ + 0x44) -= lbl_8053E0D0;
        }
        if (*(f32*)(this_ + 0x14) <= 0.0f) {
            *(f32*)(this_ + 0x14) = 0.0f;
            *(f32*)(this_ + 0x44) = lbl_8053E18C;
            Actor_PlaySound(this_, 0x50086, 0);
        }
        if (lbl_80539FCC >= 0 && Player_IsEnabled(lbl_80539FCC)) {
            Actor_FindNearestPlayer(this_, fn_801545E8(this_), &sp8, &spC, &sp10, 0, lbl_80539FCC, 2);
            if (hit == 1 || sp10 > lbl_8053E0EC) {
                *(f32*)(this_ + 0x2ac) = 0.0f;
                *(f32*)(this_ + 0x2b0) = 0.0f;
                if (hit == 1) {
                    *(f32*)(this_ + 0x3c) *= lbl_8053E198;
                    *(f32*)(this_ + 0x40) *= lbl_8053E198;
                }
                if (*(s32*)(this_ + 0x238) == 0) {
                    *(s32*)(this_ + 0x230) = 0x1d;
                    break;
                }
                if (hit == 1) {
                    if (fn_80154744() < lbl_8053E0E8) {
                        *(s32*)(this_ + 0x250) = 0x4000;
                    } else {
                        *(s32*)(this_ + 0x250) -= 0x4000;
                    }
                    *(s32*)(this_ + 0x23c) = 0xa;
                } else if (*(s32*)(this_ + 0x23c) == 0) {
                    *(s32*)(this_ + 0x250) = 0;
                }
            } else if (*(s32*)(this_ + 0x23c) == 0) {
                *(s32*)(this_ + 0x254) = sp8 + 0x8000;
            }
            *(f32*)(this_ + 0x2ac) = lbl_8053E19C * fn_801544FC((s16)(*(s32*)(this_ + 0x254) + *(s32*)(this_ + 0x250)));
            *(f32*)(this_ + 0x2b0) = lbl_8053E19C * fn_801544E4((s16)(*(s32*)(this_ + 0x254) + *(s32*)(this_ + 0x250)));
        }
        if (*(s32*)(this_ + 0x234) == 0) {
            *(s32*)(this_ + 0x24c) = *(s32*)(this_ + 0x24c) + 1;
            *(s32*)(this_ + 0x24c) = *(s32*)(this_ + 0x24c) & 3;
            *(s32*)(this_ + 0x234) = 8;
            *(s32*)(this_ + 0x264) = walk[*(s32*)(this_ + 0x24c)];
        }
        if (*(s32*)(this_ + 0x244) != 0) break;
        *(s32*)(this_ + 0x254) = lbl_80539FCC;
        lbl_80539FCC = 0xa;
        *(s32*)(this_ + 0x230) = 0x21;
        break;
    case 0x1d:
        *(s32*)(this_ + 0x24c) = 0;
        *(s32*)(this_ + 0x250) = 0;
        *(s32*)(this_ + 0x234) = shakeTimes[*(s32*)(this_ + 0x24c)];
        *(s32*)(this_ + 0x264) = shakeFrames[*(s32*)(this_ + 0x24c)];
        *(f32*)(this_ + 0x2ac) = 0.0f;
        *(f32*)(this_ + 0x2b0) = 0.0f;
        *(s32*)(this_ + 0x230) = 0x1e;
    case 0x1e:
        if (*(f32*)(this_ + 0x14) > 0.0f) {
            *(f32*)(this_ + 0x44) -= lbl_8053E0D0;
        }
        if (*(f32*)(this_ + 0x14) <= 0.0f) {
            *(f32*)(this_ + 0x14) = 0.0f;
        }
        if (*(s32*)(this_ + 0x234) != 0) break;
        *(s32*)(this_ + 0x24c) = *(s32*)(this_ + 0x24c) + 1;
        if (*(s32*)(this_ + 0x24c) == 8) {
            s32 id;
            fn_8018E8C0(&sp44.x, (f32*)(this_ + 0xc));
            sp44.z = 0.0f;
            id = fn_80154310(0x4F4B544D, fn_8015461C(this_), &sp44, 3, -1, -1);
            if (id >= 0) {
                void* obj2;
                Actor_PlaySound(this_, 0x40013, 0);
                obj2 = fn_8015445C(id);
                if (obj2 != 0) {
                    JGeometry::TVec3<f32> sp1C;
                    fn_801546BC(&sp1C);
                    sp8 = 0;
                    Actor_FindNearestPlayer(this_, fn_801545E8(this_), &sp8, 0, 0, 0, 0, 0);
                    sp1C.x = lbl_8053E1A0 * fn_801544FC((s16)sp8);
                    sp1C.y = lbl_8053E1A0 * fn_801544E4((s16)sp8);
                    fn_8017EAF8(obj2, &sp1C);
                }
            }
        }
        if (*(s32*)(this_ + 0x24c) > 9) {
            *(s32*)(this_ + 0x230) = 0x1b;
            break;
        }
        *(s32*)(this_ + 0x234) = shakeTimes[*(s32*)(this_ + 0x24c)];
        *(s32*)(this_ + 0x264) = shakeFrames[*(s32*)(this_ + 0x24c)];
        break;
    case 0x1f:
        *(s32*)(this_ + 0x24c) = 0;
        *(s32*)(this_ + 0x250) = 0;
        *(s32*)(this_ + 0x234) = hurtTimes[*(s32*)(this_ + 0x24c)];
        *(s32*)(this_ + 0x264) = hurtFrames[*(s32*)(this_ + 0x24c)];
        fn_801546BC(this_ + 0x3c);
        *(f32*)(this_ + 0x2ac) = 0.0f;
        *(f32*)(this_ + 0x2b0) = 0.0f;
        lbl_80539FD0--;
        *(s32*)(this_ + 0x258) = *(s32*)(this_ + 0x258) - 1;
        *(s32*)(this_ + 0x254) = lbl_80539FCC;
        if (*(s32*)(this_ + 0x244) == 0 || *(s32*)(this_ + 0x258) == 0 || lbl_80539FD0 == 0) {
            lbl_80539FCC = 0xa;
        }
        if (lbl_80539FD0 > 0) {
            *(s32*)(this_ + 0x230) = 0x20;
            break;
        }
        lbl_80539FCC = 0xa;
        *(s32*)(this_ + 0x240) = 0xc8;
        *(s32*)(this_ + 0x23c) = 0x96;
        *(s32*)(this_ + 0x230) = 0x22;
        break;
    case 0x20:
        if (*(f32*)(this_ + 0x14) > 0.0f) {
            *(f32*)(this_ + 0x44) -= lbl_8053E0D0;
        }
        if (*(f32*)(this_ + 0x14) <= 0.0f) {
            *(f32*)(this_ + 0x14) = 0.0f;
        }
        if (*(s32*)(this_ + 0x234) != 0) break;
        *(s32*)(this_ + 0x24c) = *(s32*)(this_ + 0x24c) + 1;
        if (*(s32*)(this_ + 0x24c) > 4) {
            *(s32*)(this_ + 0x24c) = 5;
            if (*(s32*)(this_ + 0x244) != 0 && *(s32*)(this_ + 0x258) > 0 && lbl_80539FD0 > 0) {
                *(s32*)(this_ + 0x240) = 0x14;
                *(s32*)(this_ + 0x230) = 0x1d;
                break;
            }
            *(s32*)(this_ + 0x230) = 0x21;
            break;
        }
        *(s32*)(this_ + 0x234) = hurtTimes[*(s32*)(this_ + 0x24c)];
        *(s32*)(this_ + 0x264) = hurtFrames[*(s32*)(this_ + 0x24c)];
        break;
    case 0x22:
        if (*(f32*)(this_ + 0x14) > 0.0f) {
            *(f32*)(this_ + 0x44) -= lbl_8053E0D0;
        }
        if (*(f32*)(this_ + 0x14) <= 0.0f) {
            *(f32*)(this_ + 0x14) = 0.0f;
        }
        if (*(s32*)(this_ + 0x23c) != 0) {
            if ((*(s32*)(this_ + 0x23c) & 7) != 0) break;
            fn_8018E8C0(&sp44.x, (f32*)(this_ + 0xc));
            sp44.x += lbl_8053E11C - lbl_8053E120 * fn_80154744();
            sp44.y += lbl_8053E11C - lbl_8053E120 * fn_80154744();
            fn_80154310(0x48424D42, fn_8015461C(this_), &sp44, 7, -1, -1);
            break;
        }
    case 0x21:
        if (*(f32*)(this_ + 0x14) > 0.0f) {
            *(f32*)(this_ + 0x44) -= lbl_8053E0D0;
        }
        if (*(f32*)(this_ + 0x14) <= 0.0f) {
            *(f32*)(this_ + 0x14) = 0.0f;
        }
        if (lbl_80539FCC == 0xa) break;
        SetPlayerFormation(*(s32*)(this_ + 0x254), 5, 0);
        if (!fn_802317F0(*(s32*)(this_ + 0x254), bph2_gbaRoom, GetPlayerPosition(*(s32*)(this_ + 0x254)), bph2_gbaPos, 0x1e)) break;
        bph2_gbaRoom = fn_8015461C(this_);
        fn_8018E8C0((f32*)bph2_gbaPos, (f32*)(this_ + 0x2a0));
        lbl_80539FCC = -1;
        fn_801546BC(this_ + 0x2ac);
        fn_801546BC(this_ + 0x3c);
        *(f32*)(this_ + 0x14) = 0.0f;
        if (lbl_80539FD0 > 0) {
            *(s32*)(this_ + 0x230) = 0x1a;
            break;
        }
        fn_8018A598(this_, 0);
        break;
    }
    bph2_advanceAnim(this_);
    if (*(s32*)(this_ + 0x234) > 0) *(s32*)(this_ + 0x234) -= 1;
    if (*(s32*)(this_ + 0x238) > 0) *(s32*)(this_ + 0x238) -= 1;
    if (*(s32*)(this_ + 0x23c) > 0) *(s32*)(this_ + 0x23c) -= 1;
    if (*(s32*)(this_ + 0x240) > 0) *(s32*)(this_ + 0x240) -= 1;
    if (*(s32*)(this_ + 0x244) > 0) *(s32*)(this_ + 0x244) -= 1;
    if (*(s32*)(this_ + 0x248) > 0) *(s32*)(this_ + 0x248) -= 1;
}

extern "C" void __dt__5ActorFv(void* this_, int flag);
extern "C" void __dl__FPv(void* this_);
extern "C" void ReleaseEmitter(void* handle);
extern "C" void fn_802D7440(void* mgr, s32 a);
extern "C" void fn_8022ADCC(void);
extern void* lbl_804A1E50[];
extern "C" bool Player_IsEnabled(s32 idx);
extern "C" s32 GetPlayerRoom(s32 idx);
extern "C" bool fn_8022F478(s32 idx);
extern "C" bool Players_GetField_0x454(s32 idx);
extern "C" void Players_SetGroupHoldMode(s32 idx, s32 p);
extern "C" f32* GetPlayerPosition(s32 idx);
extern "C" void Player_AddDisplacement(s32 idx, f32* pos);
extern "C" bool fn_80236BEC(s32 idx);
extern "C" void* GetActorPool(void);
extern "C" s32 ActorPool_ListOfTypeInRoom(void* mgr, u32 name, u32 id, void* list, s32 max);
extern const f32 lbl_8053E0EC;
extern const f32 lbl_8053E0CC;
extern const f32 lbl_8053E100;
extern const f32 lbl_8053E11C;
extern const f32 lbl_8053E110;
extern const f32 lbl_8053E1B0;
extern const f32 lbl_8053E1B8;
extern const f32 lbl_8053E1BC;
extern const f32 lbl_8053E1C0;
extern f32 lbl_8053E0F8;
extern f32 lbl_8053E1B4;
extern const f32 lbl_8053E104;
extern const f32 lbl_8053E0E4;
extern const f32 lbl_8053E0C8;
extern const f32 lbl_8053E0D0;
extern const f32 lbl_8053E0E0;
extern const f32 lbl_8053E124;
extern const f32 lbl_8053E168;
extern const f32 lbl_8053E16C;
extern const f32 lbl_8053E170;
extern const f32 lbl_8053E18C;
extern s32 bph2_gbaRoom;
extern s32 lbl_80539FCC;
extern s32 lbl_80539FD0;
extern void* gSoundMgr;
extern "C" void Sound_StopBgm(void* a, s32 b);
extern u8 bph2_gbaPos[0xC];
extern const f32 lbl_8053E190;
extern const f32 lbl_8053E1C4;
extern const f32 lbl_8053E128;
extern s32 bph2_animFrameDurations[];
extern "C" void* SpawnParticleEffect(s32 room, f32* pos, f32 scale, s32 kind, s32 a, s32 b, s32 c, s32 d, s32 e);

// The bph2 fields its animation code uses (an Actor, 0x230 bytes, comes first).
struct Bph2 {
    /* 0x000 */ u8 pad0[4];
    /* 0x004 */ s32 mRoom;
    /* 0x008 */ u8 pad8[4];
    /* 0x00C */ f32 mPos[3];
    /* 0x018 */ u8 pad18[0x3C - 0x18];
    /* 0x03C */ JGeometry::TVec3f mVelocity;
    /* 0x048 */ u8 pad48[0x60 - 0x48];
    /* 0x060 */ f32 mBounds[4];
    /* 0x070 */ u8 pad70[0x10];
    /* 0x080 */ f32 mBounds80[4];
    /* 0x090 */ u32 mSpawnParam;
    /* 0x094 */ u8 pad94[0xB0 - 0x94];
    /* 0x0B0 */ s32 mFlagsB0;
    /* 0x0B4 */ u8 padB4[0x196 - 0xB4];
    /* 0x196 */ u8 field_196;
    /* 0x197 */ u8 pad197[0x230 - 0x197];
    /* 0x230 */ s32 mState;
    /* 0x234 */ union { s32 mFrameTimer; s32 mTimers[6]; };
    /* 0x24C */ s32 field_24C;
    /* 0x250 */ s32 field_250;
    /* 0x254 */ s32 mPlayerIndex;
    /* 0x258 */ s32 field_258;
    /* 0x25C */ s32 field_25C;
    /* 0x260 */ s32 field_260;
    /* 0x264 */ s32 mAnimFrame;     /* frame within the current animation */
    /* 0x268 */ s32 mAnim;          /* current animation */
    /* 0x26C */ s32 mOnGba;         /* nonzero: drawn on a GBA; animations aren't changed */
    /* 0x270 */ s32 mAnimBase;      /* first entry of the animation in bph2_animFrameDurations */
    /* 0x274 */ s32 field_274;
    /* 0x278 */ s16 field_278;
    /* 0x27A */ u8 mAnimDone;       /* set when a non-looping animation reaches its last frame */
    /* 0x27B */ u8 field_27B;
    /* 0x27C */ s32 field_27C;
    /* 0x280 */ Vec field_280;
    /* 0x28C */ f32 field_28C;
    /* 0x290 */ f32 field_290;
    /* 0x294 */ f32 field_294;
    /* 0x298 */ f32 field_298;
    /* 0x29C */ u8 field_29C;
    /* 0x29D */ u8 pad29D[3];
    /* 0x2A0 */ Vec mBasePos;
    /* 0x2AC */ JGeometry::TVec3f field_2AC;
    /* 0x2B8 */ Vec field_2B8;
    /* 0x2C4 */ Vec mPositions[3];
    /* 0x2E8 */ s32 mPlayerFlags[4];
    /* 0x2F8 */ Vec mPlayerPositions[4];
    /* 0x328 */ void* mEmitters[2]; /* JPABaseEmitter* of the current animation's effect */
    /* 0x330 */ s32 field_330;
};

// BPH2 destructor
extern "C" void* fn_8018D9D4(char* this_, s16 freeFlag) {
    if (this_ != 0) {
        *(void**)this_ = lbl_804A1E50;
        ReleaseEmitter(*(void**)(this_ + 0x328));
        ReleaseEmitter(*(void**)(this_ + 0x32c));
        ReleaseEmitter(*(void**)(this_ + 0x330));
        if (*(s32*)(this_ + 0x26c) == 0) {
            fn_802D7440(GetAreaManager(), 1);
            fn_8022ADCC();
        }
        __dt__5ActorFv(this_, 0);
        if (freeFlag > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

extern "C" s32 fn_8018DA6C(char* this_) {
    s32 v;
    s32 i;
    void* p;

    if (*(u8*)(this_ + 0x27b) == 1) {
        return 0;
    }
    if (isRoomSwitchSet(GetAreaManager(), (void*)((*(u32*)(this_ + 0x90) >> 12) & 0x1f)) &&
        isRoomSwitchSet(GetAreaManager(), (void*)((*(u32*)(this_ + 0x90) >> 17) & 0x1f)) &&
        isRoomSwitchSet(GetAreaManager(), (void*)((*(u32*)(this_ + 0x90) >> 22) & 0x1f)) &&
        isRoomSwitchSet(GetAreaManager(), (void*)(*(u32*)(this_ + 0x90) >> 27))) {
        for (i = 0; i < 4; i++) {
            if (Player_IsEnabled(i) && (v = *(s32*)(this_ + 0x4), v == GetPlayerRoom(i)) && !fn_8022F478(i) &&
                Players_GetField_0x454(i) && *(u8*)(this_ + 0x29c) == 1) {
                Players_SetGroupHoldMode(i, 0);
                *(u8*)(this_ + 0x29c) = 0;
            }
        }
        if (lbl_8053E0F8 != *(f32*)(this_ + 0x284)) {
            *(f32*)(this_ + 0x284) = lbl_8053E0F8;
            *(s32*)(this_ + 0x244) = 0x12c;
            Actor_PlaySound(this_, 0x4001f, 0);
        }
        if (*(f32*)(this_ + 0x280) > lbl_8053E1B4) {
            *(s32*)(this_ + 0x27c) = -1;
            p = *(void**)(this_ + 0x328);
            if (p != 0) {
                *(u32*)((char*)p + 0xf4) |= 1;
                *(s32*)((char*)p + 0x24) = 1;
                *(void**)(this_ + 0x328) = 0;
            }
            p = *(void**)(this_ + 0x32c);
            if (p != 0) {
                *(u32*)((char*)p + 0xf4) |= 1;
                *(s32*)((char*)p + 0x24) = 1;
                *(void**)(this_ + 0x32c) = 0;
            }
            p = *(void**)(this_ + 0x330);
            if (p != 0) {
                *(u32*)((char*)p + 0xf4) |= 1;
                *(s32*)((char*)p + 0x24) = 1;
                *(void**)(this_ + 0x330) = 0;
            }
            *(f32*)(this_ + 0x294) = lbl_8053E130;
            *(s32*)(this_ + 0x230) = 6;
            return 1;
        }
    } else {
        *(f32*)(this_ + 0x284) = lbl_8053E140;
    }
    return 0;
}

#pragma opt_propagation off
/* Blast push: for each active player in this actor's room (above it unless mode 3) and in front of
   it (within +-45 degrees unless mode 1), computes a knockback by mode, triggers every 'FIRE' actor
   right on top of the source (modes 0/1), weakens the push with distance (except mode 1), and
   applies it to the player along the direction from the source. */
extern "C" void fn_8018DC70(char* this_, s32 mode) {
    void* fires[1024];
    f32 push[3];
    s32 player;
    s32 room;
    void** cur;
    u16 angle16;
    s32 j;
    s32 count;
    f32 dx;
    f32 srcX;
    f32 srcY;
    char* fire;
    f32* playerPos;

    if (*(s32*)(this_ + 0x26c) == 1) {
        return;
    }
    if (*(u8*)(this_ + 0x27a) != 1) {
        return;
    }
    push[2] = lbl_8053E0C8;
    push[1] = lbl_8053E0C8;
    push[0] = lbl_8053E0C8;
    if (*(s32*)(this_ + 0x254) >= 0) {
        return;
    }
    for (player = 0; player < 4; player++) {
        if (!Player_IsEnabled(player)) {
            continue;
        }
        room = *(s32*)(this_ + 4);
        if (room != GetPlayerRoom(player)) {
            continue;
        }
        if (Players_GetField_0x454(player)) {
            continue;
        }
        if (mode != 3) {
            playerPos = GetPlayerPosition(player);
            if (!(playerPos[1] > *(f32*)(this_ + 0x10))) {
                continue;
            }
        }
        srcY = *(f32*)(this_ + 0x10);
        srcX = *(f32*)(this_ + 0xc);
        srcY = srcY - lbl_8053E11C;
        playerPos = GetPlayerPosition(player);
        dx = playerPos[0] - srcX;
        playerPos = GetPlayerPosition(player);
        f32 dy = playerPos[1] - srcY;
        f32 angle = JMath::atanTable_.atan2_(dx, dy);
        angle16 = (s32)(angle * lbl_8053E1B0);
        if (mode != 1 && angle16 >= 0x2000 && angle16 < 0xe000) {
            continue;
        }
        switch (mode) {
        case 3:
            angle16 += 0x8000;
            push[0] = lbl_8053E1B8;
            push[1] = lbl_8053E1B8;
            break;
        case 1:
            push[0] = lbl_8053E130;
            push[1] = lbl_8053E130;
            break;
        case 0:
        case 2:
        default:
            push[0] = lbl_8053E18C;
            push[1] = lbl_8053E18C;
            break;
        }
        if (mode == 0 || mode == 1) {
            count = ActorPool_ListOfTypeInRoom(GetActorPool(), 'FIRE', *(u32*)(this_ + 4), fires, -1);
            cur = fires;
            for (j = 0; j < count; cur++, j++) {
                fire = (char*)*cur;
                if (fire == 0) {
                    continue;
                }
                if (((*(u32*)(fire + 0x90)) >> 6) & 3) {
                    continue;
                }
                if (!((f32)fabs(*(f32*)(fire + 0xc) - *(f32*)(this_ + 0xc)) < lbl_8053E0EC)) {
                    continue;
                }
                f32 fireY = *(f32*)(fire + 0x10);
                f32 selfY = *(f32*)(this_ + 0x10);
                if (!(selfY - lbl_8053E0CC < fireY)) {
                    continue;
                }
                if (!((f32)fabs(fireY - selfY) < lbl_8053E100)) {
                    continue;
                }
                ((ActorVt_bph2*)fire)->v7();
            }
        }
        if (mode != 1) {
            push[0] -= 0.03f * (f32)fabs(GetPlayerPosition(player)[0] - srcX);
            if (push[0] < 0.2f) {
                push[0] = 0.2f;
            }
            push[1] -= 0.005f * (f32)fabs(GetPlayerPosition(player)[1] - srcY);
            if (push[1] < 0.2f) {
                push[1] = 0.2f;
            }
        }
        push[0] = push[0] * JMath::sincosTable_.mTable[(u16)angle16 >> 5].first;
        push[1] = push[1] * JMath::sincosTable_.mTable[(u16)angle16 >> 5].second;
        if (fn_80236BEC(player)) {
            continue;
        }
        Player_AddDisplacement(player, push);
    }
}
#pragma opt_propagation reset
// Per-frame animation step for BPH2: plays the looping state sounds, keeps the
// state's particle emitters on the actor, and when the frame timer (+0x234) runs
// out advances the frame (+0x264), chaining into the follow-up state or holding the
// last frame (and setting the anim-done flag +0x27a) at the end. Fields:
// +0x268 anim state, +0x270 table base for the state, +0x26c disabled, +0x328/+0x32c emitters.
extern "C" void bph2_advanceAnim(char* this_) {
    f32 x = *(f32*)(this_ + 0xc);
    f32 y = *(f32*)(this_ + 0x10);
    f32 z = *(f32*)(this_ + 0x14);
    void* emitter;

    x -= lbl_8053E190;
    if (*(s32*)(this_ + 0x26c) == 1) {
        return;
    }
    if (*(s32*)(this_ + 0x268) == 4 || *(s32*)(this_ + 0x268) == 6 || *(s32*)(this_ + 0x268) == 0xb) {
        Actor_PlaySound(this_, 0x40049, 0);
    }
    if (*(s32*)(this_ + 0x268) == 2) {
        Actor_PlaySound(this_, 0x4004b, 0);
    }
    if (*(s32*)(this_ + 0x234) == 0) {
        switch (*(s32*)(this_ + 0x268)) {
        case 0:
            *(s32*)(this_ + 0x264) += 1;
            if (*(s32*)(this_ + 0x264) > 5) {
                *(s32*)(this_ + 0x264) = 0;
            }
            break;
        case 3:
        case 5:
        case 11:
            *(s32*)(this_ + 0x264) += 1;
            if (*(s32*)(this_ + 0x264) > 7) {
                if (*(s32*)(this_ + 0x268) == 3) {
                    bph2_setAnim(this_, 4);
                } else if (*(s32*)(this_ + 0x268) == 5) {
                    bph2_setAnim(this_, 6);
                } else {
                    *(s32*)(this_ + 0x264) = 7;
                }
                *(u8*)(this_ + 0x27a) = 1;
            }
            break;
        case 4:
        case 6:
            y = y + lbl_8053E128;
            emitter = *(void**)(this_ + 0x328);
            if (emitter != 0) {
                *(f32*)((char*)emitter + 0xa4) = x; // JPABaseEmitter::mGlobalTrs
                *(f32*)((char*)emitter + 0xa8) = y;
                *(f32*)((char*)emitter + 0xac) = z;
            }
            emitter = *(void**)(this_ + 0x32c);
            if (emitter != 0) {
                *(f32*)((char*)emitter + 0xa4) = x;
                *(f32*)((char*)emitter + 0xa8) = y;
                *(f32*)((char*)emitter + 0xac) = z;
            }
            *(s32*)(this_ + 0x264) += 1;
            *(s32*)(this_ + 0x264) &= 3;
            break;
        case 1:
        case 10:
            *(s32*)(this_ + 0x264) += 1;
            if (*(s32*)(this_ + 0x264) > 7) {
                if (*(s32*)(this_ + 0x268) == 1) {
                    bph2_setAnim(this_, 2);
                } else {
                    *(s32*)(this_ + 0x264) = 7;
                }
                *(u8*)(this_ + 0x27a) = 1;
            }
            break;
        case 2:
            y = y + lbl_8053E1C4;
            emitter = *(void**)(this_ + 0x328);
            if (emitter != 0) {
                *(f32*)((char*)emitter + 0xa4) = x;
                *(f32*)((char*)emitter + 0xa8) = y;
                *(f32*)((char*)emitter + 0xac) = z;
            }
            emitter = *(void**)(this_ + 0x32c);
            if (emitter != 0) {
                *(f32*)((char*)emitter + 0xa4) = x;
                *(f32*)((char*)emitter + 0xa8) = y;
                *(f32*)((char*)emitter + 0xac) = z;
            }
            *(s32*)(this_ + 0x264) += 1;
            *(s32*)(this_ + 0x264) &= 3;
            break;
        case 7:
        case 9:
            *(s32*)(this_ + 0x264) += 1;
            if (*(s32*)(this_ + 0x264) > 0x15) {
                if (*(s32*)(this_ + 0x268) == 7) {
                    bph2_setAnim(this_, 8);
                } else {
                    *(s32*)(this_ + 0x264) = 0x15;
                }
                *(u8*)(this_ + 0x27a) = 1;
            }
            break;
        case 8:
            *(s32*)(this_ + 0x264) += 1;
            if (*(s32*)(this_ + 0x264) > 5) {
                *(s32*)(this_ + 0x264) = 0;
            }
            break;
        case 12:
            *(s32*)(this_ + 0x264) += 1;
            if (*(s32*)(this_ + 0x264) > 0xb) {
                bph2_setAnim(this_, 0xd);
                *(u8*)(this_ + 0x27a) = 1;
            }
            break;
        case 13:
            *(s32*)(this_ + 0x264) += 1;
            *(s32*)(this_ + 0x264) &= 3;
            break;
        }
        *(s32*)(this_ + 0x234) = bph2_animFrameDurations[*(s32*)(this_ + 0x270) + *(s32*)(this_ + 0x264)];
    }
}

// Switches bph2 to animation `anim` (unless on a GBA, or it's already playing): restarts it, stops the old
// effects, spawns the new animation's effects and sound, and loads its first frame's duration.
extern "C" void bph2_setAnim(char* this_, s32 anim) {
    Bph2* bph2 = (Bph2*)this_;
    f32 pos[3];
    void* emitter;

    pos[0] = bph2->mPos[0];
    pos[1] = bph2->mPos[1];
    pos[2] = bph2->mPos[2];
    pos[0] = pos[0] - lbl_8053E190;
    switch (bph2->mOnGba) {
    default:
        if (anim >= 0 && bph2->mAnim != anim) {
        bph2->mAnim = anim;
        bph2->mAnimDone = 0;
        bph2->mFrameTimer = 0;
        bph2->mAnimFrame = 0;
            break;
        }
    case 1:
        return;
    }
    {
        switch (bph2->mAnim) {
        case 0:
            bph2->mAnimBase = 0;
            break;
        case 1:
        case 10:
            Actor_PlaySound(this_, 0x4004C, 0);
            bph2->mAnimBase = 6;
            break;
        case 2:
            // becomeInvalidEmitter() on both old effects: stop emitting, end after 1 frame
            emitter = bph2->mEmitters[0];
            if (emitter != 0) {
                *(u32*)((char*)emitter + 0xf4) |= 1;
                *(s32*)((char*)emitter + 0x24) = 1;
            }
            emitter = bph2->mEmitters[1];
            if (emitter != 0) {
                *(u32*)((char*)emitter + 0xf4) |= 1;
                *(s32*)((char*)emitter + 0x24) = 1;
            }
            pos[1] = pos[1] + lbl_8053E1C4;
            bph2->mEmitters[0] = SpawnParticleEffect(bph2->mRoom, pos, lbl_8053E0D0, 0x54, 1, 2, 0, 0, 1);
            bph2->mEmitters[1] = SpawnParticleEffect(bph2->mRoom, pos, lbl_8053E0D0, 0x55, 1, 2, 0, 0, 1);
            bph2->mAnimBase = 0xe;
            break;
        case 3:
        case 5:
        case 11:
            bph2->mAnimBase = 0x12;
            break;
        case 4:
        case 6:
            emitter = bph2->mEmitters[0];
            if (emitter != 0) {
                *(u32*)((char*)emitter + 0xf4) |= 1;
                *(s32*)((char*)emitter + 0x24) = 1;
            }
            emitter = bph2->mEmitters[1];
            if (emitter != 0) {
                *(u32*)((char*)emitter + 0xf4) |= 1;
                *(s32*)((char*)emitter + 0x24) = 1;
            }
            pos[1] = pos[1] + lbl_8053E128;
            if (bph2->mAnim == 4) {
                bph2->mEmitters[0] = SpawnParticleEffect(bph2->mRoom, pos, lbl_8053E0D0, 0x52, 1, 2, 0, 0, 1);
                bph2->mEmitters[1] = 0;
            } else {
                bph2->mEmitters[0] = SpawnParticleEffect(bph2->mRoom, pos, lbl_8053E0D0, 0x50, 1, 2, 0, 0, 1);
                bph2->mEmitters[1] = SpawnParticleEffect(bph2->mRoom, pos, lbl_8053E0D0, 0x51, 1, 2, 0, 0, 1);
            }
            bph2->mAnimBase = 0x1a;
            break;
        case 7:
        case 9:
            bph2->mAnimBase = 0x1e;
            break;
        case 8:
            bph2->mAnimBase = 0x34;
            break;
        case 12:
            bph2->mAnimBase = 0x3b;
            break;
        case 13:
            bph2->mAnimBase = 0x47;
            break;
        }
        bph2->mFrameTimer = bph2_animFrameDurations[bph2->mAnimBase + bph2->mAnimFrame];
    }
}

// Initialize BPH2 at its spawn point and record the GBA destination or fade out the TV music.
extern "C" void Bph2_Init(Bph2* bph2) {
    bph2->mBounds80[0] = -8.0f;
    bph2->mBounds80[1] = -8.0f;
    bph2->mBounds80[2] = 8.0f;
    bph2->mBounds80[3] = 8.0f;
    bph2->mOnGba = bph2->mSpawnParam & 1;
    bph2->field_24C = 0;
    bph2->field_250 = 0;
    bph2->mPlayerIndex = 0;
    bph2->field_258 = 0;
    bph2->field_25C = 0;
    bph2->field_260 = 0;
    for (int i = 0; i < 6; i++) {
        bph2->mTimers[i] = 0;
    }
    for (int i = 0; i < 4; i++) {
        bph2->mPlayerFlags[i] = 0;
        bph2->mPlayerPositions[i].x = bph2->mPos[0];
        bph2->mPlayerPositions[i].y = bph2->mPos[1];
        bph2->mPlayerPositions[i].z = bph2->mPos[2];
    }
    ((JGeometry::TVec3f*)bph2_gbaPos)->zero();
    bph2_gbaRoom = -1;
    bph2->mAnimBase = 0;
    bph2->mAnimFrame = 0;
    bph2->field_280.x = 0.0f;
    bph2->field_280.z = 0.0f;
    bph2->mAnim = 0;
    bph2->field_27B = 0;
    bph2->field_29C = 0;
    bph2->field_2AC.zero();
    bph2->mVelocity.zero();
    bph2->mBasePos.x = bph2->mPos[0];
    bph2->mBasePos.y = bph2->mPos[1];
    bph2->mBasePos.z = bph2->mPos[2];
    bph2->mPositions[0].x = bph2->mPos[0];
    bph2->mPositions[0].y = bph2->mPos[1];
    bph2->mPositions[0].z = bph2->mPos[2];
    bph2->mPositions[1].x = bph2->mPos[0];
    bph2->mPositions[1].y = bph2->mPos[1];
    bph2->mPositions[1].z = bph2->mPos[2];
    bph2->mPositions[2].x = bph2->mPos[0];
    bph2->mPositions[2].y = bph2->mPos[1];
    bph2->mPositions[2].z = bph2->mPos[2];
    bph2->mPlayerIndex = -1;
    bph2->field_196 = 1;
    bph2->field_294 = 1.0f;
    bph2->field_298 = 1.0f;
    bph2->field_2B8.x = 1.0f;
    bph2->field_2B8.y = 1.0f;
    bph2->field_2B8.z = 3.0f;
    bph2->mAnimDone = 0;
    bph2->field_28C = 0.0f;
    bph2->field_280.y = 100.0f;
    bph2->field_290 = 0.0f;
    bph2->field_274 = 0x300;
    bph2->mEmitters[0] = nullptr;
    bph2->mEmitters[1] = nullptr;
    bph2->field_330 = 0;
    bph2->field_27C = -1;
    bph2->field_278 = 0;
    if (bph2->mOnGba == 0) {
        lbl_80539FCC = -1;
        lbl_80539FD0 = 9;
        bph2->mBasePos.y = bph2->mBasePos.y + lbl_8053E0E0;
        fn_802D7440(GetAreaManager(), 0);
        bph2->mBounds[0] = -50.0f;
        bph2->mBounds[1] = -40.0f;
        bph2->mBounds[2] = 42.0f;
        bph2->mBounds[3] = 40.0f;
        Sound_StopBgm(gSoundMgr, 60);
        bph2->mState = 0;
    } else {
        bph2->mBounds[0] = -8.0f;
        bph2->mBounds[1] = -8.0f;
        bph2->mBounds[2] = 8.0f;
        bph2->mBounds[3] = 8.0f;
        bph2->mFlagsB0 = 0x5040004;
        bph2_gbaRoom = bph2->mRoom;
        ((Vec*)bph2_gbaPos)->x = bph2->mBasePos.x;
        ((Vec*)bph2_gbaPos)->y = bph2->mBasePos.y;
        ((Vec*)bph2_gbaPos)->z = bph2->mBasePos.z;
        bph2->mState = 0x1a;
    }
}

static u8 bph2_gbaPos[0xC];

// __sinit_bph2_cpp initializes the nine shared JAudio pools and registers their destructors.
#include "JSystem/JAudio/JASFakeMatchFSA.h"
