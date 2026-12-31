#include "Game/RegionalOffsets.h"
#include "types.h"
#include "Game/TlwpDrawParam.h"
extern const f32 lbl_8053D6E0;
extern const f32 lbl_8053D6E4;
extern const char lbl_80466274[];
extern "C" void Actor_DrawSobSprite(void*, const char*, s32, TlwpDrawParam*, s32, s32, s32, f32, f32);
#include "Game/SinitPoolChain.h"
struct BPOHV {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void setAnim(s32, float, float);
    virtual u8 v9(float, float, float);
};

#include <math.h>
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JMath/JMath.h"
#include "JSystem/JUtility/TColor.h"

struct BpohVec {
    f32 x, y, z;
};

struct BpohActor : BPOHV {
    /* 0x004 */ s32 mRoom;
    /* 0x008 */ u32 mField08;
    /* 0x00C */ BpohVec mPos;
    /* 0x018 */ u8 _pad18[0x3c - 0x18];
    /* 0x03C */ BpohVec mVel;
    /* 0x048 */ u8 _pad48[0x60 - 0x48];
    /* 0x060 */ f32 mBox[4];
    /* 0x070 */ u8 _pad70[0x90 - 0x70];
    /* 0x090 */ u32 mSpawnParam;
    /* 0x094 */ u16 mField94;
    /* 0x096 */ u8 _pad96[0x108 - 0x96];
    /* 0x108 */ s32 mPriority;
    /* 0x10C */ u8 _pad10C[0x114 - 0x10c];
    /* 0x114 */ s32 mHitType;
    /* 0x118 */ u32 mField118;
    /* 0x11C */ u8 mActiveFlag;
    /* 0x11D */ u8 _pad11D[0x188 - 0x11d];
    /* 0x188 */ s32 mField188;
    /* 0x18C */ u8 _pad18C[0x196 - 0x18c];
    /* 0x196 */ u8 mField196;
    /* 0x197 */ u8 _pad197[0x1a8 - 0x197];
    /* 0x1A8 */ u8 mField1A8;
    /* 0x1A9 */ u8 _pad1A9[0x230 - 0x1a9];
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 mTimers[4];
    /* 0x244 */ s32 mAnimIdx;
    /* 0x248 */ s32 mCount248;
    /* 0x24C */ s32 mCount24C;
    /* 0x250 */ s32 mField250;
    /* 0x254 */ s32 mPointIdx;
    /* 0x258 */ s32 mColorIdx;
    /* 0x25C */ s32 mLife;
    /* 0x260 */ s32 mField260;
    /* 0x264 */ s32 mField264;
    /* 0x268 */ s32 mType;
    /* 0x26C */ s32 mChildId;
    /* 0x270 */ s32 mSwitchId;
    /* 0x274 */ f32 mSpeed;
    /* 0x278 */ f32 mSpeedTarget;
    /* 0x27C */ f32 mScale;
    /* 0x280 */ f32 mScaleTarget;
    /* 0x284 */ f32 mScaleStep;
    /* 0x288 */ f32 mField288;
    /* 0x28C */ f32 mAngleF;
    /* 0x290 */ u16 mAngle;
    /* 0x294 */ BpohVec mTarget;
    /* 0x2A0 */ f32 mVelTargetX;
    /* 0x2A4 */ f32 mVelTargetY;
    /* 0x2A8 */ f32 mField2A8;
    /* 0x2AC */ BpohVec mHome;
    /* 0x2B8 */ BpohVec mPoints[4];
    /* 0x2E8 */ char* mEmitter;
    /* 0x2EC */ s32 mCurColor;
    /* 0x2F0 */ s32 mFadeTimer;
    /* 0x2F4 */ JUtility::TColor mColors[3];

    void setColors(GXColor c0, GXColor c1, GXColor c2) {
        mColors[0].set(c0);
        mColors[1].set(c1);
        mColors[2].set(c2);
    }
};

struct BpohColorSet {
    GXColor c[3];
};

static inline f32 bpohSin(f32 x) { return sin(x); }
static inline f32 bpohCos(f32 x) { return cos(x); }
static inline void bpohRotMtx(f32 m[3][4], f32 ax, f32& ay, f32 az, f32& s) {
    f32 cx;
    f32 sx = bpohSin(ax);
    f32 sy = bpohSin(ay);
    f32 sz = bpohSin(az);
    cx = bpohCos(ax);
    f32 cy = bpohCos(ay);
    f32 cz = bpohCos(az);
    f32 cc = cx * cz;
    f32 ss = sx * sy;
    f32 cs = cx * sz;
    m[0][0] = s * (cy * cz);
    m[1][0] = s * (cy * sz);
    m[2][0] = s * -sy;
    m[0][1] = s * (ss * cz - cs);
    m[1][1] = s * (ss * sz + cc);
    m[2][1] = s * (sx * cy);
    m[0][2] = s * (cc * sy + sx * sz);
    m[1][2] = s * (cs * sy - sx * cz);
    m[2][2] = s * (cx * cy);
}

static inline f64 sqrtStep(f64 tmpd, f32 mag) {
    return tmpd * 0.5 * (3.0 - mag * (tmpd * tmpd));
}
static inline f32 dolsqrtfull(f32 mag) {
    if (mag > 0.0f) {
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

extern char* gGraphicsMgr;
extern const float lbl_8053D6C4;
struct BpohRandom {
    u32 seed;
    f32 get_ufloat_1() {
        union { f32 f; u32 s; } out;
        seed = seed * 0x19660d + 0x3c6ef35f;
        out.s = (seed >> 9) | 0x3f800000;
        return out.f - lbl_8053D6C4;
    }
};
struct BpohGame {
    u8 pad[GAME_RNG_SEED];
    BpohRandom rnd;
    f32 randf() { return rnd.get_ufloat_1(); }
};
extern BpohGame* gGameContext;
extern "C" s32 gBpohDefeated;
extern s32 lbl_804A0430[];
static inline f32 bpohRand() {
    return gGameContext->randf();
}
extern const float lbl_8053D6C0;
extern "C" u8 Camera_IsPointInsideInsetViewport(void*, void*);
extern char* gGraphicsMgr;
static inline bool bpohInView(f32 x0, f32 y0, f32 x1, f32 y1) {
    BpohVec a;
    BpohVec b;
    bool inside = false;
    void* cam = *(void**)(gGraphicsMgr + 0x24);
    a.x = x0;
    a.y = y0;
    a.z = lbl_8053D6C0;
    if (Camera_IsPointInsideInsetViewport(cam, &a)) {
        b.x = x1;
        b.y = y1;
        b.z = lbl_8053D6C0;
        if (Camera_IsPointInsideInsetViewport(cam, &b)) {
            inside = true;
        }
    }
    return inside;
}
static inline bool bpohInView(void* cam, f32 x0, f32 y0, f32 x1, f32 y1) {
    BpohVec b;
    BpohVec a;
    bool inside = false;
    a.x = x0;
    a.y = y0;
    a.z = lbl_8053D6C0;
    if (Camera_IsPointInsideInsetViewport(cam, &a)) {
        b.x = x1;
        b.y = y1;
        b.z = lbl_8053D6C0;
        if (Camera_IsPointInsideInsetViewport(cam, &b)) {
            inside = true;
        }
    }
    return inside;
}

extern "C" void Camera_AddFocusPoint(void*, void*);
extern "C" u8 Camera_IsPointInsideInsetViewport(void*, void*);
extern "C" void* SpawnParticleEffect(s32 room, void* pos, s32 id, s32 a, s32 b, s32 c, s32 d, s32 e, f32 scale);
extern "C" void UpdateEmitterPosition(void* h, void* pos, s32 a, s32 b, s32 c);
extern "C" void* GetActorPool(void);
extern "C" s32 Actor_CreateByID(void* mgr, u32 id, s32 room, void* pos, u32 param, s32 a, s32 b);
extern "C" void ApproachClamped(f32* p, f32 a, f32 b, f32 c);
extern "C" s32 fn_801F3D94(void* a, s32 b);
extern "C" u8 isRoomSwitchSet(void* mgr, u32 id);
extern "C" void fn_802D7E34(void* mgr, u32 id);
extern "C" u8 fn_801F2FAC(void* a);
extern "C" void fn_8022ADE4(void);
extern "C" void fn_801F6204(void* mgr, s32 a);
extern "C" void* ActorPool_GetByHandle(void* mgr, s32 id);
extern "C" u8 Actor_HitOverlappingPlayers(void* this_, s32 a, s32 b, s32 c);
extern "C" s32 Game_CountActivePlayers(void* p);
extern "C" void SpriteMgr_AddWarpEffect(void* handle, void* pos, f32 a, f32 b, s32 c, s32 d);
extern "C" s32 ActorPool_ListOfTypeInRoom(void* mgr, u32 name, s32 room, void* list, s32 max);
extern "C" u8 IsOutsideAreaBounds(void*, f32, s32);
extern "C" void JPAGetXYZRotateMtx__FsssPA4_f(s16, s16, s16, void*);
extern "C" void BPOH_UpdateColorFade(char* this_, s32 arg, s32 param3);
extern const f32 lbl_8053D6E8;
extern const f32 lbl_8053D6EC;
extern const f32 lbl_8053D6F0;
extern const f32 lbl_8053D6F4;
extern const f32 lbl_8053D6F8;
extern const f32 lbl_8053D6FC;
extern const f32 lbl_8053D700;
extern const f32 lbl_8053D704;
extern const f32 lbl_8053D720;
extern const f32 lbl_8053D724;
extern const f32 lbl_8053D728;
extern const f32 lbl_8053D72C;
extern const f32 lbl_8053D730;
extern const f32 lbl_8053D734;
extern const f32 lbl_8053D738;
extern const f32 lbl_8053D73C;
extern const f32 lbl_8053D740;
extern const f32 lbl_8053D744;
extern const f32 lbl_8053D748;
extern const f32 lbl_8053D74C;
extern const f32 lbl_8053D750;
extern const f32 lbl_8053D754;
extern const f32 lbl_8053D758;
extern const f32 lbl_8053D75C;
extern const f32 lbl_8053D760;

struct BPOHVt {
    char pad[0x28];
    void (*fn28)(void*, s32, float, float);
};

extern "C" void Actor_PlaySound(void*, u32, u32);
extern "C" void* GetAreaManager(void);
extern "C" void setRoomSwitch(void*, void*, s32, s32);
extern "C" void ReleaseEmitter(void*);
extern "C" void fn_802D7440(void*, s32);
extern "C" void fn_8022ADCC(void);
extern "C" void __dt__5ActorFv(void*, s32);
extern "C" void __dl__FPv(void*);
extern "C" char __vt__4BPOH[];
extern const float lbl_8053D6C0;
extern const float lbl_8053D6D0;
extern const float lbl_8053D6BC;
extern const float lbl_8053D6C4;
extern "C" const u8 lbl_804661E0[];
extern "C" void* Archive10_GetResource(u32 type, const char* name);
extern "C" void storeTIMG__10JUTTextureFPC7ResTIMGUc(char* self, const void* timg, u8 palette);
extern "C" void load__10JUTTextureF11_GXTexMapID(char* self, s32 id);
extern "C" void __dt__10JUTTextureFv(void* self, s32 flags);
extern "C" void fn_802F5040(f32* pos, u8* ent, f32* out);
extern "C" u32 lbl_8053D6B8;
extern "C" u32 lbl_80543F30;
extern "C" void fn_801618D0(char* this_, f32* pos, u8* ent) {
    char* names = (char*)lbl_804661E0;
    char tex0[0x40];
    char tex1[0x40];
    char tex2[0x40];
    f32 out[3];
    f32 w;
    f32 h;
    void* timg;
    f32 zero, x0, one, y, z1, x1, z0;


    timg = Archive10_GetResource(0x42504F48, names + 0x60);
    *(void**)(tex0 + 0x28) = nullptr;
    storeTIMG__10JUTTextureFPC7ResTIMGUc(tex0, timg, 0);
    tex0[0x3b] &= 2;
    timg = Archive10_GetResource(0x42504F48, names + 0x74);
    *(void**)(tex1 + 0x28) = nullptr;
    storeTIMG__10JUTTextureFPC7ResTIMGUc(tex1, timg, 0);
    tex1[0x3b] &= 2;
    timg = Archive10_GetResource(0x42504F48, names + 0x84);
    *(void**)(tex2 + 0x28) = nullptr;
    storeTIMG__10JUTTextureFPC7ResTIMGUc(tex2, timg, 0);
    tex2[0x3b] &= 2;

    w = (f32)(s32) * (u16*)(*(char**)(tex0 + 0x20) + 0x2);
    h = (f32)(s32) * (u16*)(*(char**)(tex0 + 0x20) + 0x4);
    fn_802F5040(pos, ent, out);

    GXClearVtxDesc();
    GXSetVtxDesc((GXAttr)9, (GXAttrType)1);
    GXSetVtxDesc((GXAttr)0xd, (GXAttrType)1);
    GXSetVtxAttrFmt((GXVtxFmt)0, (GXAttr)9, (GXCompCnt)1, (GXCompType)4, 0);
    GXSetVtxAttrFmt((GXVtxFmt)0, (GXAttr)0xd, (GXCompCnt)1, (GXCompType)4, 0);
    GXSetChanCtrl((GXChannelID)4, (GXBool)0, (GXColorSrc)0, (GXColorSrc)0, (GXLightID)0, (GXDiffuseFn)0, (GXAttnFn)2);
    GXSetNumChans(1);
    GXSetTexCoordGen2((GXTexCoordID)0, (GXTexGenType)1, (GXTexGenSrc)4, 0x3c, (GXBool)0, 0x7d);
    GXSetNumTexGens(1);
    load__10JUTTextureF11_GXTexMapID(tex0, 0);
    load__10JUTTextureF11_GXTexMapID(tex1, 1);
    load__10JUTTextureF11_GXTexMapID(tex2, 2);

    GXSetTevOrder((GXTevStageID)0, (GXTexCoordID)0, (GXTexMapID)0, (GXChannelID)0xff);
    GXSetTevColorIn((GXTevStageID)0, (GXTevColorArg)2, (GXTevColorArg)0xe, (GXTevColorArg)8, (GXTevColorArg)0xf);
    GXSetTevColorOp((GXTevStageID)0, (GXTevOp)0, (GXTevBias)0, (GXTevScale)0, (GXBool)1, (GXTevRegID)0);
    GXSetTevAlphaIn((GXTevStageID)0, (GXTevAlphaArg)4, (GXTevAlphaArg)7, (GXTevAlphaArg)7, (GXTevAlphaArg)7);
    GXSetTevAlphaOp((GXTevStageID)0, (GXTevOp)0, (GXTevBias)0, (GXTevScale)0, (GXBool)1, (GXTevRegID)0);
    GXSetTevSwapMode((GXTevStageID)0, (GXTevSwapSel)0, (GXTevSwapSel)0);
    GXSetTevKColorSel((GXTevStageID)0, (GXTevKColorSel)0xc);
    GXSetTevKAlphaSel((GXTevStageID)0, (GXTevKAlphaSel)0x1c);
    GXSetTevOrder((GXTevStageID)1, (GXTexCoordID)0, (GXTexMapID)1, (GXChannelID)0xff);
    GXSetTevColorIn((GXTevStageID)1, (GXTevColorArg)0xf, (GXTevColorArg)0, (GXTevColorArg)8, (GXTevColorArg)0xf);
    GXSetTevColorOp((GXTevStageID)1, (GXTevOp)0, (GXTevBias)0, (GXTevScale)0, (GXBool)1, (GXTevRegID)0);
    GXSetTevAlphaIn((GXTevStageID)1, (GXTevAlphaArg)7, (GXTevAlphaArg)6, (GXTevAlphaArg)0, (GXTevAlphaArg)7);
    GXSetTevAlphaOp((GXTevStageID)1, (GXTevOp)0, (GXTevBias)0, (GXTevScale)0, (GXBool)1, (GXTevRegID)0);
    GXSetTevSwapMode((GXTevStageID)1, (GXTevSwapSel)0, (GXTevSwapSel)0);
    GXSetTevKColorSel((GXTevStageID)1, (GXTevKColorSel)0xc);
    GXSetTevKAlphaSel((GXTevStageID)1, (GXTevKAlphaSel)0x1c);
    GXSetTevOrder((GXTevStageID)2, (GXTexCoordID)0, (GXTexMapID)2, (GXChannelID)0xff);
    GXSetTevColorIn((GXTevStageID)2, (GXTevColorArg)0xf, (GXTevColorArg)4, (GXTevColorArg)8, (GXTevColorArg)0);
    GXSetTevColorOp((GXTevStageID)2, (GXTevOp)0, (GXTevBias)0, (GXTevScale)0, (GXBool)1, (GXTevRegID)0);
    GXSetTevAlphaIn((GXTevStageID)2, (GXTevAlphaArg)7, (GXTevAlphaArg)2, (GXTevAlphaArg)4, (GXTevAlphaArg)0);
    GXSetTevAlphaOp((GXTevStageID)2, (GXTevOp)0, (GXTevBias)0, (GXTevScale)0, (GXBool)1, (GXTevRegID)0);
    GXSetTevSwapMode((GXTevStageID)2, (GXTevSwapSel)0, (GXTevSwapSel)0);
    GXSetTevKColorSel((GXTevStageID)2, (GXTevKColorSel)0xc);
    GXSetTevKAlphaSel((GXTevStageID)2, (GXTevKAlphaSel)0x1c);
    GXSetTevOrder((GXTevStageID)3, (GXTexCoordID)0xff, (GXTexMapID)0xff, (GXChannelID)0xff);
    GXSetTevColorIn((GXTevStageID)3, (GXTevColorArg)0xf, (GXTevColorArg)0, (GXTevColorArg)6, (GXTevColorArg)0xe);
    GXSetTevAlphaIn((GXTevStageID)3, (GXTevAlphaArg)7, (GXTevAlphaArg)0, (GXTevAlphaArg)3, (GXTevAlphaArg)6);
    GXSetTevColorOp((GXTevStageID)3, (GXTevOp)0, (GXTevBias)0, (GXTevScale)0, (GXBool)1, (GXTevRegID)0);
    GXSetTevAlphaOp((GXTevStageID)3, (GXTevOp)0, (GXTevBias)0, (GXTevScale)0, (GXBool)1, (GXTevRegID)0);
    GXSetTevSwapMode((GXTevStageID)3, (GXTevSwapSel)0, (GXTevSwapSel)0);
    GXSetTevKColorSel((GXTevStageID)3, (GXTevKColorSel)0xd);
    GXSetTevKAlphaSel((GXTevStageID)3, (GXTevKAlphaSel)0x1d);
    GXSetTevDirect((GXTevStageID)3);
    GXSetNumTevStages(4);
    GXSetBlendMode((GXBlendMode)1, (GXBlendFactor)4, (GXBlendFactor)5, (GXLogicOp)0xf);
    GXSetZCompLoc((GXBool)0);
    GXSetAlphaCompare((GXCompare)4, 0, (GXAlphaOp)0, (GXCompare)7, 0);
    GXSetColorUpdate((GXBool)1);
    GXSetCullMode((GXCullMode)0);

    GXSetTevColor((GXTevRegID)1, *(GXColor*)(this_ + 0x2f4));
    GXSetTevKColor((GXTevKColorID)0, *(GXColor*)(this_ + 0x2f8));
    GXSetTevColor((GXTevRegID)2, *(GXColor*)(this_ + 0x2fc));
    if (ent != nullptr) {
        GXSetTevColor((GXTevRegID)3, *(GXColor*)(ent + 0x10));
        GXSetTevKColor((GXTevKColorID)1, *(GXColor*)(ent + 0x14));
    } else {
        GXSetTevColor((GXTevRegID)3, *(GXColor*)&lbl_8053D6B8);
        GXSetTevKColor((GXTevKColorID)1, *(GXColor*)&lbl_80543F30);
    }

    out[0] -= lbl_8053D6BC * w;
    out[2] -= lbl_8053D6BC * h;
    GXBegin((GXPrimitive)0x80, (GXVtxFmt)0, 4);
    zero = 0.0f;
    x0 = out[0];
    *(volatile f32*)0xCC008000 = x0;
    x1 = x0 + w;
    y = out[1];
    *(volatile f32*)0xCC008000 = y;
    z0 = out[2];
    z1 = z0 + h;
    *(volatile f32*)0xCC008000 = z1;
    *(volatile f32*)0xCC008000 = zero;
    *(volatile f32*)0xCC008000 = zero;
    one = 1.0f;
    *(volatile f32*)0xCC008000 = x1;
    *(volatile f32*)0xCC008000 = y;
    *(volatile f32*)0xCC008000 = z1;
    *(volatile f32*)0xCC008000 = one;
    *(volatile f32*)0xCC008000 = zero;
    *(volatile f32*)0xCC008000 = x1;
    *(volatile f32*)0xCC008000 = y;
    *(volatile f32*)0xCC008000 = z0;
    *(volatile f32*)0xCC008000 = one;
    *(volatile f32*)0xCC008000 = one;
    *(volatile f32*)0xCC008000 = x0;
    *(volatile f32*)0xCC008000 = y;
    *(volatile f32*)0xCC008000 = z0;
    *(volatile f32*)0xCC008000 = zero;
    *(volatile f32*)0xCC008000 = one;

    __dt__10JUTTextureFv(tex2, -1);
    __dt__10JUTTextureFv(tex1, -1);
    __dt__10JUTTextureFv(tex0, -1);
}

extern "C" void fn_80161F20(char* this_) {
    Actor_PlaySound(this_, 0x40015, 0);
    ((BPOHV*)this_)->setAnim(7, lbl_8053D6C0, lbl_8053D6D0);
    s32 p = *(s32*)(this_ + 0x270);
    if (p != 0) {
        setRoomSwitch(GetAreaManager(), (void*)p, 1, 0xff);
    }
}

// Transition the Big Poe's 3 TEV colors (mColors[0..2]) toward preset `presetIndex` in
// lbl_804661E0 (BpohColorSet[8]). On first call (mCurColor < 0) copies the preset immediately;
// on subsequent changes sets a `fadeFrames`-frame countdown and steps linearly each frame.
extern "C" void BPOH_UpdateColorFade(char* actorRaw, s32 presetIndex, s32 fadeFrames) {
    enum {
        BPOH_TEV_COLOR_COUNT = 3,
        BPOH_COLOR_SET_BYTES = 12
    };
    BpohActor* actor = (BpohActor*)actorRaw;
    if (actor->mCurColor != presetIndex) {
        if (actor->mCurColor < 0) {
            actor->mColors[0].set(*(const GXColor*)(lbl_804661E0 + presetIndex * BPOH_COLOR_SET_BYTES));
            actor->mColors[1].set(((const BpohColorSet*)lbl_804661E0)[presetIndex].c[1]);
            actor->mColors[2].set(((const BpohColorSet*)lbl_804661E0)[presetIndex].c[2]);
        }
        actor->mCurColor = presetIndex;
        if (actor->mFadeTimer < 0) {
            actor->mFadeTimer = 0;
        } else {
            actor->mFadeTimer = fadeFrames;
        }
    } else if (actor->mFadeTimer > 0) {
        f32 targetWeight = 1.0f / actor->mFadeTimer;
        f32 currentWeight = 1.0f - targetWeight;
        for (s32 colorIndex = 0; colorIndex < BPOH_TEV_COLOR_COUNT; colorIndex++) {
            actor->mColors[colorIndex].r = (f32)actor->mColors[colorIndex].r * currentWeight + targetWeight * (f32)((const BpohColorSet*)lbl_804661E0)[actor->mCurColor].c[colorIndex].r;
            actor->mColors[colorIndex].g = (f32)actor->mColors[colorIndex].g * currentWeight + targetWeight * (f32)((const BpohColorSet*)lbl_804661E0)[actor->mCurColor].c[colorIndex].g;
            actor->mColors[colorIndex].b = (f32)actor->mColors[colorIndex].b * currentWeight + targetWeight * (f32)((const BpohColorSet*)lbl_804661E0)[actor->mCurColor].c[colorIndex].b;
            actor->mColors[colorIndex].a = (f32)actor->mColors[colorIndex].a * currentWeight + targetWeight * (f32)((const BpohColorSet*)lbl_804661E0)[actor->mCurColor].c[colorIndex].a;
        }
        actor->mFadeTimer--;
    }
}

#pragma optimization_level 3
// Draws the Poe sprite or its textured ghost with the current flash and rotation.
extern "C" void fn_80162208(BpohActor* ghost) {
    TlwpDrawParam drawParam;
    f32 rotationMtx[3][4];
    rotationMtx[0][3] = lbl_8053D6C0;
    rotationMtx[1][3] = lbl_8053D6C0;
    rotationMtx[2][3] = lbl_8053D6C0;
    if (ghost->mType != 1) {
        if (ghost->mType == 2) {
            drawParam.color = 3;
            drawParam.palette = 1;
            Actor_DrawSobSprite(ghost, lbl_80466274, ghost->mColorIdx + 0x1b1, &drawParam, 0, 0, 0, lbl_8053D6C4, lbl_8053D6C4);
        } else {
            drawParam.palette = 1;
            if (ghost->mColorIdx >= 3) drawParam.color = 2;
            else *(s8*)&drawParam.color = -1;
            if (ghost->mField188 == 0) {
                s32 remaining = *(s32*)((char*)ghost + 0xd8);
                if (remaining > 0) {
                    s32 total = *(s32*)((char*)ghost + 0xdc);
                    s32 flashStart = total - 25;
                    if (remaining > flashStart || total < 25) {
                        s32 flashIntensity;
                        if (total < 25) flashIntensity = remaining * 255 / total;
                        else flashIntensity = (remaining - flashStart) * 255 / 25;
                        if (*(s32*)((char*)ghost + 0xf8) == 2) {
                            flashIntensity = (s32)((f32)flashIntensity - lbl_8053D6E0 * *(f32*)((char*)ghost + 0x14));
                            flashIntensity = flashIntensity <= 0 ? 0 : flashIntensity;
                        }
                        u8* color = (u8*)&drawParam.key.b;
                        if (*(s32*)((char*)ghost + 0xfc) == 5) {
                            color[0] += flashIntensity;
                            color[1] += flashIntensity >> 1;
                        } else {
                            color[0] += flashIntensity;
                            color[1] += flashIntensity;
                            color[2] += flashIntensity;
                        }
                    }
                }
            }
            if (ghost->mField188 > 0) {
                ((u8*)&drawParam.key.b)[0] = 200;
                ((u8*)&drawParam.key.b)[1] = 65;
            }
            f32 angle = (f32)ghost->mAngle / lbl_8053D6E4;
            f32 scale = ghost->mScale;
            bpohRotMtx(rotationMtx, lbl_8053D6C0, angle, lbl_8053D6C0, scale);
            drawParam.f2d = 1;
            drawParam.c = rotationMtx;
            fn_801618D0((char*)ghost, (f32*)&ghost->mPos, (u8*)&drawParam);
        }
    }
}
#pragma optimization_level 4
extern "C" void fn_80162628(BpohActor* this_) {
    f32 ax, ay, bx, by;
    BpohVec v;
    BpohActor* list[0x400];
    f32 px;
    f32 py;

    ay = ax = lbl_8053D6E8;
    py = this_->mPos.y;
    px = this_->mPos.x;
    by = bx = lbl_8053D6EC;

    this_->mPriority = 10000;
    if (this_->mType == 0) {
        char* cam = *(char**)(gGraphicsMgr + 0x24);
        if (*(u8*)(cam + 0x179) == 0) {
            *(u8*)(cam + 0x178) = 1;
        }
    }
    if (this_->mType == 2) {
        Camera_AddFocusPoint(*(void**)(gGraphicsMgr + 0x24), &this_->mPos);
    }
    ax += px;
    ay += py;
    bx += px;
    by += py;

    if (this_->v9(0.0f, 0.0f, 50.0f)) {
        char* cam = *(char**)(gGraphicsMgr + 0x24);
        if (*(u8*)(cam + 0x840) == 0) {
            *(u8*)(cam + 0x840) = 1;
            *(f32*)(cam + 0x844) = *(f32*)(cam + 0x84c) = this_->mPos.x;
            *(f32*)(cam + 0x848) = *(f32*)(cam + 0x850) = this_->mPos.y;
            *(f32*)(cam + 0x854) = lbl_8053D6C4;
            *(f32*)(cam + 0x1d8) = *(f32*)(cam + 0x1d4) = lbl_8053D6F4;
        }
        char* snd = *(char**)(gGraphicsMgr + 0x30);
        if (*(u8*)(snd + 0x284) == 0) {
            *(u8*)(snd + 0x284) = 1;
            *(f32*)(snd + 0x28c) = lbl_8053D6F8;
        }
        this_->mCount248++;
        this_->mCount248 &= 0xf;
        if (this_->mCount248 == 0) {
            v.x = this_->mPos.x;
            v.y = this_->mPos.y;
            v.z = this_->mPos.z;
            v.x += lbl_8053D6FC - lbl_8053D700 * bpohRand();
            v.y += lbl_8053D6FC - lbl_8053D700 * bpohRand();
            SpawnParticleEffect(this_->mRoom, &v, 0x1ff, 1, 4, 0, 0, 1, lbl_8053D6C4);
        }
        if (this_->mField188 == 1) {
            Actor_CreateByID(GetActorPool(), 'BPOH', this_->mRoom, &this_->mPos, 2, -1, -1);
        }
        return;
    }

    for (int i = 0; i < 4; i++) {
        if (this_->mTimers[i] > 0) {
            this_->mTimers[i]--;
        }
    }

    if (this_->mType == 0) {
        BPOH_UpdateColorFade((char*)this_, this_->mColorIdx, this_->mTimers[0]);
        if (this_->mState != 0 && this_->mState != 1) {
            Camera_AddFocusPoint(*(void**)(gGraphicsMgr + 0x24), &this_->mPos);
        }
        if (this_->mLife > 0 && this_->mState != 6 && this_->mState != 7) {
            ApproachClamped(&this_->mScale, this_->mScaleTarget, lbl_8053D704, this_->mScaleStep);
        }
        if (fn_801F3D94(this_, 0) != 0) {
            return;
        }
        if (this_->mState == 2 || this_->mState == 4) {
            f32 dx = this_->mTarget.x - this_->mPos.x;
            f32 dy = this_->mTarget.y - this_->mPos.y;
            if (isRoomSwitchSet(GetAreaManager(), (this_->mSpawnParam >> (27 - this_->mPointIdx * 5)) & 0x1f)) {
                if (dolsqrtfull(dx * dx + dy * dy) < lbl_8053D720 && this_->mColorIdx != 3) {
                    this_->mColorIdx = 3;
                    this_->mTimers[0] = 10;
                    Actor_PlaySound(this_, 0x4001f, 0);
                }
            }
        }
        if (this_->mState == 4) {
            f32 r = lbl_8053D724 * (f32)this_->mLife;
            this_->mBox[0] = -r;
            this_->mBox[1] = -r;
            this_->mBox[2] = r;
            this_->mBox[3] = r;
            if (fn_801F2FAC(this_)) {
                this_->mVel.x = this_->mVel.y = this_->mVel.z = lbl_8053D6C0;
                this_->mLife--;
                fn_802D7E34(GetAreaManager(), (this_->mSpawnParam >> 7) & 0x1f);
                this_->mColorIdx = 6;
                this_->mTimers[0] = 10;
                if (this_->mLife > 0) {
                    this_->mScale = lbl_8053D728 * (lbl_8053D704 * (f32)this_->mLife);
                    this_->mScaleTarget = lbl_8053D704 * (f32)this_->mLife;
                    Actor_PlaySound(this_, 0x40014, 0);
                    this_->mTimers[2] = 50;
                    this_->mColorIdx = 6;
                    this_->mTimers[0] = 10;
                    this_->mState = 5;
                } else {
                    this_->mState = 9;
                }
                this_->mScaleStep = lbl_8053D6BC * this_->mScaleTarget;
                return;
            }
        }
        if (this_->mState != 3) {
            ApproachClamped(&this_->mSpeed, this_->mSpeedTarget, lbl_8053D72C, lbl_8053D72C);
            ApproachClamped(&this_->mPos.x, this_->mTarget.x, lbl_8053D730,
                        this_->mSpeed * (f32)__fabs(this_->mPos.x - this_->mTarget.x));
            ApproachClamped(&this_->mPos.y, this_->mTarget.y, lbl_8053D730,
                        this_->mSpeed * (f32)__fabs(this_->mPos.y - this_->mTarget.y));
        }
    }

    switch (this_->mState) {
    case 0:
        if (isRoomSwitchSet(GetAreaManager(), (this_->mSpawnParam >> 7) & 0x1f)) {
            if (bpohInView(ax, ay, bx, by)) {
                fn_8022ADE4();
                this_->mState = 1;
            }
        }
        break;
    case 1: {
        char* cam = *(char**)(gGraphicsMgr + 0x24);
        if (*(u8*)(cam + 0x7f5) == 0) {
            *(u8*)(cam + 0x7f4) = 1;
            *(s32*)(cam + 0x7f8) = 4;
            *(BpohVec*)(cam + 0x7fc) = this_->mPos;
            *(u8*)(cam + 0x7f6) = 0;
        }
        if (this_->mColorIdx == 1 && this_->mTimers[0] == 1) {
            setRoomSwitch(GetAreaManager(), (void*)((this_->mSpawnParam >> 7) & 0x1f), 0, 0xff);
        }
        if (this_->mTimers[1] == 0) {
            this_->mColorIdx++;
            switch (this_->mColorIdx) {
            case 1:
                this_->mTimers[0] = 10;
                this_->mTimers[1] = 180;
                break;
            case 3:
                this_->mField1A8 = 1;
                fn_801F6204(GetActorPool(), 0);
            case 2:
                this_->mTimers[0] = 30;
                this_->mTimers[1] = 30;
                break;
            }
            if (this_->mColorIdx > 3) {
                this_->mColorIdx = 4;
                this_->mTimers[0] = 10;
                this_->mPointIdx = (s32)(lbl_8053D734 * bpohRand());
                this_->mPointIdx &= 3;
                this_->mSpeed = lbl_8053D6C0;
                this_->mTarget.x = this_->mPoints[this_->mPointIdx].x;
                this_->mTarget.y = this_->mPoints[this_->mPointIdx].y;
                this_->mState = 2;
            }
        }
        break;
    }
    case 2: {
        f32 dx = this_->mTarget.x - this_->mPos.x;
        f32 dy = this_->mTarget.y - this_->mPos.y;
        if (dolsqrtfull(dx * dx + dy * dy) < lbl_8053D738) {
            if (this_->mColorIdx == 3) {
                this_->mTimers[2] = 180;
                this_->mCount248 = 0;
                this_->mState = 4;
            } else {
                this_->mCount24C++;
                if (this_->mCount24C > 3 && bpohRand() < lbl_8053D730) {
                    this_->mSpeed = lbl_8053D6C0;
                    this_->mCount248 = 0;
                    this_->mCount24C = 0;
                    this_->mPointIdx += (s32)(lbl_8053D73C * bpohRand()) + 1;
                    this_->mPointIdx &= 3;
                    this_->mTarget.x = this_->mPoints[this_->mPointIdx].x;
                    this_->mTarget.y = this_->mPoints[this_->mPointIdx].y;
                    v.x = this_->mPos.x;
                    v.y = this_->mPos.y;
                    v.z = this_->mPos.z;
                    this_->mChildId = Actor_CreateByID(GetActorPool(), 'BPOH', this_->mRoom, &v, 1, -1, -1);
                    if (this_->mChildId >= 0) {
                        this_->mColorIdx = 5;
                        this_->mTimers[0] = 10;
                        this_->mTimers[1] = 3;
                        this_->mScaleTarget = lbl_8053D704 * (f32)this_->mLife;
                        this_->mScale = lbl_8053D740 * (lbl_8053D704 * (f32)this_->mLife);
                        this_->mAngleF = lbl_8053D6C0;
                        this_->mTimers[2] = 300;
                        this_->mState = 3;
                    }
                } else {
                    this_->mScaleStep = lbl_8053D744;
                    this_->mSpeed = lbl_8053D6C0;
                    this_->mPointIdx += (s32)(lbl_8053D73C * bpohRand()) + 1;
                    this_->mPointIdx &= 3;
                    this_->mTarget.x = this_->mPoints[this_->mPointIdx].x;
                    this_->mTarget.y = this_->mPoints[this_->mPointIdx].y;
                    this_->mState = 2;
                }
            }
        }
        break;
    }
    case 3: {
        s32 id = this_->mChildId;
        if (id >= 0) {
            BpohActor* other = (BpohActor*)ActorPool_GetByHandle(GetActorPool(), id);
            if (other != 0) {
                other->mHome = this_->mPos;
                other->mAngle = this_->mAngle + 0x8000;
                if (this_->mTimers[2] != 0) {
                    this_->mAngle += (s32)this_->mAngleF;
                    ApproachClamped(&this_->mAngleF, lbl_8053D748, lbl_8053D730, lbl_8053D724);
                }
                other->mHome.x += lbl_8053D724 * (f32)this_->mLife * JMASSin(this_->mAngle);
                other->mHome.y += lbl_8053D724 * (f32)this_->mLife * JMASCos(this_->mAngle);
            }
            Actor_HitOverlappingPlayers(this_, this_->mHitType, -1, 9);
            if (this_->mTimers[2] == 0) {
                this_->mAngleF = this_->mAngle;
                ApproachClamped(&this_->mAngleF, lbl_8053D6C0, lbl_8053D730, lbl_8053D74C);
                this_->mAngle = this_->mAngleF;
                if (this_->mAngle < 0x10) {
                    this_->mAngle = 0;
                    other->mField94 = 1;
                    this_->mColorIdx = 4;
                    this_->mTimers[0] = 10;
                    this_->mState = 2;
                }
            }
        }
        break;
    }
    case 4:
        if (this_->mColorIdx == 3) {
            Actor_PlaySound(this_, 0x40020, 0);
        }
        if (Game_CountActivePlayers(gGameContext) > 1 && this_->mColorIdx == 3 &&
            !isRoomSwitchSet(GetAreaManager(), (this_->mSpawnParam >> (27 - this_->mPointIdx * 5)) & 0x1f)) {
            this_->mTimers[2] = 0;
            this_->mCount248 = 60;
        }
        if (this_->mTimers[2] == 0) {
            this_->mScaleStep = lbl_8053D750;
            this_->mScaleTarget = lbl_8053D704 * (f32)this_->mLife;
            if (!((f32)__fabs(this_->mScale - this_->mScaleTarget) > lbl_8053D72C)) {
                this_->mCount248++;
                if (this_->mLife == 1) {
                    this_->mCount248 += 9;
                }
                if (this_->mCount248 > 60) {
                    this_->mColorIdx = 4;
                    this_->mTimers[0] = 10;
                    Actor_PlaySound(this_, 0x40022, 0);
                    this_->mScaleStep = lbl_8053D744;
                    this_->mSpeed = lbl_8053D6C0;
                    this_->mPointIdx += (s32)(lbl_8053D73C * bpohRand()) + 1;
                    this_->mPointIdx &= 3;
                    this_->mTarget.x = this_->mPoints[this_->mPointIdx].x;
                    this_->mTarget.y = this_->mPoints[this_->mPointIdx].y;
                    this_->mState = 2;
                }
            }
        }
        break;
    case 5:
        this_->mColorIdx = 5;
        this_->mTimers[0] = 10;
        this_->mScaleTarget = lbl_8053D724;
        this_->mSpeedTarget = lbl_8053D704;
        this_->mSpeed = lbl_8053D6C0;
        this_->mTarget = this_->mHome;
        this_->mState = 6;
    case 6: {
        f32 dx = this_->mTarget.x - this_->mPos.x;
        f32 dy = this_->mTarget.y - this_->mPos.y;
        ApproachClamped(&this_->mScale, this_->mScaleTarget, lbl_8053D6BC, lbl_8053D6C4);
        if (dolsqrtfull(dx * dx + dy * dy) < lbl_8053D738 &&
            (f32)__fabs(this_->mScaleTarget - this_->mScale) < lbl_8053D72C) {
            this_->mScaleTarget = lbl_8053D704 * (f32)this_->mLife;
            this_->mState = 7;
        }
        break;
    }
    case 7:
        ApproachClamped(&this_->mScale, this_->mScaleTarget, lbl_8053D6BC, lbl_8053D6C4);
        if (this_->mScale < lbl_8053D704 * (f32)this_->mLife + lbl_8053D72C) {
            if (this_->mRoom < 8) {
                SpriteMgr_AddWarpEffect(*(void**)(gGraphicsMgr + 0x20), &this_->mPos, lbl_8053D6C4, lbl_8053D6C4, 2, 0);
            }
            Actor_PlaySound(this_, 0x40021, 0);
            u32 param = 0;
            for (int i = 0; i < 6; i++, param += (0x10000 / 6) << 8) {
                v.x = this_->mPos.x;
                v.y = this_->mPos.y;
                v.z = this_->mPos.z;
                Actor_CreateByID(GetActorPool(), 'POOH', this_->mRoom, &v, param | 10, -1, -1);
            }
            this_->mScale = lbl_8053D740 * (lbl_8053D704 * (f32)this_->mLife);
            this_->mTimers[2] = 20;
            this_->mState = 8;
        }
        break;
    case 8:
        if (this_->mTimers[2] == 0) {
            this_->mColorIdx = 4;
            this_->mTimers[0] = 10;
            this_->mPointIdx += (s32)(lbl_8053D73C * bpohRand()) + 1;
            this_->mPointIdx &= 3;
            this_->mSpeed = lbl_8053D6C0;
            this_->mSpeedTarget = lbl_8053D6F8;
            if (this_->mLife == 1) {
                this_->mSpeedTarget = lbl_8053D704;
            }
            this_->mTarget.x = this_->mPoints[this_->mPointIdx].x;
            this_->mTarget.y = this_->mPoints[this_->mPointIdx].y;
            this_->mScale = lbl_8053D704 * (f32)this_->mLife;
            this_->mState = 2;
        }
        break;
    case 9:
        this_->mTarget = this_->mHome;
        gBpohDefeated = 1;
        this_->mScale = lbl_8053D704;
        this_->mScaleTarget = lbl_8053D6C4;
        this_->mScaleStep = lbl_8053D744;
        this_->mColorIdx = 6;
        this_->mTimers[0] = 10;
        this_->mTimers[1] = 100;
        this_->mAnimIdx = 0;
        this_->mState = 10;
    case 10:
        ApproachClamped(&this_->mScale, this_->mScaleTarget, lbl_8053D72C, this_->mScaleStep);
        if ((f32)__fabs(this_->mScale - this_->mScaleTarget) < lbl_8053D72C) {
            s32 count = ActorPool_ListOfTypeInRoom(GetActorPool(), 'POOH', this_->mRoom, list, -1);
            for (int i = 0; i < count; i++) {
                BpohActor* o = list[i];
                if (o != 0 && o != 0) {
                    o->mTimers[0] = 1;
                }
            }
            this_->v7();
        }
        break;
    case 12:
        if (this_->mEmitter == 0) {
            this_->mEmitter = (char*)SpawnParticleEffect(this_->mRoom, &this_->mHome, 0x53, 1, 1, 0, 0, 1, this_->mField288);
        }
        this_->mState = 13;
    case 13:
        if (this_->mTimers[0] == 0) {
            this_->mPos = this_->mHome;
            this_->mVel.x = lbl_8053D754 * JMASSin(this_->mAngle);
            this_->mVel.y = lbl_8053D758 * JMASCos(this_->mAngle);
            this_->mTimers[0] = 3;
        }
        ((JGeometry::TVec3f*)&this_->mPos)->add(*(JGeometry::TVec3f*)&this_->mVel);
        Actor_HitOverlappingPlayers(this_, this_->mHitType, -1, 9);
        if (this_->mEmitter != 0) {
            UpdateEmitterPosition(this_->mEmitter, &this_->mHome, 1, 1, 1);
            JPAGetXYZRotateMtx__FsssPA4_f(0, this_->mAngle, -0x8000, this_->mEmitter + 0x68);
        }
        Actor_PlaySound(this_, 0x30011, 0);
        if (this_->mField94 == 1) {
            char* emitter = this_->mEmitter;
            if (emitter != 0) {
                *(u32*)(emitter + 0xf4) |= 1;
                *(s32*)(emitter + 0x24) = 1;
            }
            this_->mActiveFlag = 0;
        }
        break;
    case 14:
        this_->mTimers[1] = 100;
        this_->mTimers[2] = 500;
        this_->mState = 15;
    case 15:
        Camera_AddFocusPoint(*(void**)(gGraphicsMgr + 0x24), &this_->mPos);
        if (this_->mTimers[1] == 0) {
            this_->mVelTargetY = lbl_8053D75C;
            if (this_->mPos.z > 0.0f) {
                this_->mVel.z -= lbl_8053D6C4;
            }
            if (this_->mPos.z <= 0.0f) {
                this_->mPos.z = 0.0f;
                this_->mVel.z = lbl_8053D760;
                Actor_PlaySound(this_, 0x50086, 0);
                if (bpohRand() < 0.5f) {
                    this_->mVelTargetX = 0.5f;
                } else {
                    this_->mVelTargetX = lbl_8053D75C;
                }
            }
            if (this_->mTimers[0] == 0) {
                this_->mAnimIdx++;
                this_->mAnimIdx &= 3;
                this_->mTimers[0] = 8;
                this_->mColorIdx = lbl_804A0430[this_->mAnimIdx];
            }
            if (this_->mTimers[2] == 0 || IsOutsideAreaBounds(&this_->mPos, lbl_8053D6C0, this_->mRoom)) {
                this_->mActiveFlag = 0;
            }
        }
        ApproachClamped(&this_->mVel.x, this_->mVelTargetX, lbl_8053D730, lbl_8053D6C4);
        ApproachClamped(&this_->mVel.y, this_->mVelTargetY, lbl_8053D730, lbl_8053D6C4);
        ((JGeometry::TVec3f*)&this_->mPos)->add(*(JGeometry::TVec3f*)&this_->mVel);
        break;
    }
}

extern "C" f32 sBpohPointOffsets[];
extern "C" s32 gBpohDefeated;
/* Initialise a BPOH (boss ghost) actor: hit box, timers, movement state and its four
 * patrol points around the spawn position; the spawn parameter's low two bits pick the
 * variant (0 = boss, 1 = projectile, 2 = defeat sequence), which sets the starting state. */
extern "C" void BPOH_Init(BpohActor* bpoh)
{
    bpoh->mField94 = 0;
    bpoh->mBox[0] = -60.0f;
    bpoh->mBox[1] = -60.0f;
    bpoh->mBox[2] = 60.0f;
    bpoh->mBox[3] = 60.0f;
    bpoh->mAnimIdx = 0;
    bpoh->mCount248 = 0;
    bpoh->mCount24C = 0;
    bpoh->mField250 = 0;
    bpoh->mTimers[0] = 0;
    bpoh->mTimers[1] = 0;
    bpoh->mTimers[2] = 0;
    bpoh->mTimers[3] = 0;
    bpoh->mColorIdx = 0;
    bpoh->mLife = 5;
    bpoh->mScale = 1.0f;
    bpoh->mScaleTarget = 1.0f;
    bpoh->mScaleStep = 0.4f;
    bpoh->mSpeed = 0.0f;
    bpoh->mSpeedTarget = 0.05f;
    bpoh->mPointIdx = 0;
    bpoh->mField2A8 = 0.0f;
    bpoh->mVelTargetY = 0.0f;
    bpoh->mVelTargetX = 0.0f;
    bpoh->mTarget.x = bpoh->mPos.x;
    bpoh->mTarget.y = bpoh->mPos.y;
    bpoh->mTarget.z = bpoh->mPos.z;
    bpoh->mHome.x = bpoh->mPos.x;
    bpoh->mHome.y = bpoh->mPos.y;
    bpoh->mHome.z = bpoh->mPos.z;
    bpoh->mField260 = 0;
    bpoh->mField288 = 0.0f;
    bpoh->mAngleF = 0.0f;
    gBpohDefeated = 0;
    bpoh->mEmitter = 0;
    bpoh->mPoints[0].x = bpoh->mPos.x;
    bpoh->mPoints[0].y = bpoh->mPos.y;
    bpoh->mPoints[0].z = bpoh->mPos.z;
    bpoh->mPoints[0].x = bpoh->mPoints[0].x + sBpohPointOffsets[0];
    bpoh->mPoints[0].y = bpoh->mPoints[0].y + sBpohPointOffsets[1];
    bpoh->mPoints[1].x = bpoh->mPos.x;
    bpoh->mPoints[1].y = bpoh->mPos.y;
    bpoh->mPoints[1].z = bpoh->mPos.z;
    bpoh->mPoints[1].x = bpoh->mPoints[1].x + sBpohPointOffsets[2];
    bpoh->mPoints[1].y = bpoh->mPoints[1].y + sBpohPointOffsets[3];
    bpoh->mPoints[2].x = bpoh->mPos.x;
    bpoh->mPoints[2].y = bpoh->mPos.y;
    bpoh->mPoints[2].z = bpoh->mPos.z;
    bpoh->mPoints[2].x = bpoh->mPoints[2].x + sBpohPointOffsets[4];
    bpoh->mPoints[2].y = bpoh->mPoints[2].y + sBpohPointOffsets[5];
    bpoh->mPoints[3].x = bpoh->mPos.x;
    bpoh->mPoints[3].y = bpoh->mPos.y;
    bpoh->mPoints[3].z = bpoh->mPos.z;
    bpoh->mPoints[3].x = bpoh->mPoints[3].x + sBpohPointOffsets[6];
    bpoh->mPoints[3].y = bpoh->mPoints[3].y + sBpohPointOffsets[7];
    bpoh->mCurColor = -1;
    bpoh->mFadeTimer = -1;
    *(u32*)&bpoh->mColors[0] = 0;
    *(u32*)&bpoh->mColors[1] = 0;
    *(u32*)&bpoh->mColors[2] = 0;
    bpoh->mChildId = -1;
    bpoh->mAngle = 0;
    bpoh->mSwitchId = (bpoh->mSpawnParam >> 2) & 0x1f;
    bpoh->mField196 = 1;
    bpoh->mType = bpoh->mSpawnParam & 3;
    bpoh->mPriority = 10000;
    switch (bpoh->mType) {
    case 0:
        fn_802D7440(GetAreaManager(), 0);
        bpoh->mState = 0;
        break;
    case 1:
        bpoh->mAngle = 0x8000;
        bpoh->mBox[0] = -12.0f;
        bpoh->mBox[1] = -12.0f;
        bpoh->mBox[2] = 12.0f;
        bpoh->mBox[3] = 12.0f;
        bpoh->mField288 = 1.0f;
        bpoh->mState = 12;
        break;
    case 2:
        bpoh->mState = 14;
        break;
    }
}

extern "C" void* fn_80164118(char* this_, s16 freeFlag) {
    if (this_ != 0) {
        *(void**)this_ = __vt__4BPOH;
        ReleaseEmitter(*(void**)(this_ + 0x2e8));
        if (*(s32*)(this_ + 0x268) == 2) {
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

// SinitPoolChain.h makes MWCC initialize the nine shared JAS pools once and register their destructors.
void __sinit_BPOH_801618D0_cpp(void) {}

