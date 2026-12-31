#include "Game/RegionalOffsets.h"
#include "types.h"
// MWCC emits __sinit_tu_8015F454_cpp to initialize the nine shared JAS pools and register their destructors.
#include "Game/SinitPoolChain.h"
#include <dolphin/gx.h>
#include "JSystem/J2D/J2DGrafContext.h"
#include "JSystem/JUtility/JUTTexture.h"

extern "C" const float lbl_8053D628;
extern "C" const float lbl_8053D63C;
extern "C" void* gSoundMgr;
extern "C" void fn_80457E04(u8* this_, u8 flag);
extern "C" char lbl_804A03A8[];
extern "C" char lbl_804661B0[];
extern "C" char lbl_804661BC[];
extern "C" void* gGameContext;
extern "C" void* gGraphicsMgr;
// Makes the graphics manager's full-screen ortho graph the current one.
extern "C" void Graphics_SetOrthoPort(void* graphicsMgr);
// GX state for a quad with one texture: texture * TEVREG0 + TEVREG1, alpha blended.
extern "C" void Graphics_SetupTexturedDraw(void* graphicsMgr);
extern "C" void load__10JUTTextureF11_GXTexMapID(u8* self, s32 id);
extern "C" const float lbl_8053D638;
extern "C" const float lbl_8053D640;
extern "C" const float lbl_8053D644;
extern "C" const float lbl_8053D648;
extern "C" const float lbl_8053D64C;
extern "C" const float lbl_8053D650;
extern "C" const float lbl_8053D654;
extern "C" const float lbl_8053D658;
extern "C" const float lbl_8053D65C;
extern "C" const float lbl_8053D660;
extern "C" const float lbl_8053D664;
extern "C" const float lbl_8053D668;
extern "C" const float lbl_8053D66C;
extern "C" u8* sManager__8JUTVideo;
extern "C" void Graphics_SetViewportOrthoPort(void* this_);
extern "C" void Camera_ProjectToScreen(void* obj, f32* pos, s32 b, s32 c, f32* out);
struct FsaResMgr {
    virtual ~FsaResMgr() {}
    virtual void* slot2() { return 0; }
    virtual void* slot3() { return 0; }
    virtual void* slot4() { return 0; }
    virtual void* getRes(u32 id, const char* name) { return 0; }
};
extern "C" void __construct_array(void* ptr, void* ctor, void* dtor, u32 size, u32 n);
extern "C" void __ct__Q29JGeometry8TVec3_f_Fv();
extern "C" void getTotalFreeSize__7JKRHeapFv(void* heap);
extern "C" void* __nw__FUlP7JKRHeapi(u32 size, void* heap, s32 align);
extern "C" void storeTIMG__10JUTTextureFPC7ResTIMGUc(char* self, const void* timg, u8 palette);
extern "C" void __dt__10JUTTextureFv(void*, int);
void operator delete(void*);
// Draws a textured quad in screen space. `screenBox` is in pixels, `texelBox` in texels of `texture`.
// The result is texture * color, plus `addColor` when given. `mask` multiplies the alpha by a second
// texture stretched over the quad; with `mirrorMask` its coordinates run from -1 to 1, so that a mask
// holding one quarter of a shape covers all four. `additive` adds the quad to what's already drawn.
extern "C" void fn_8015F454(void* texture, const JGeometry::TBox2f& screenBox, const JGeometry::TBox2f& texelBox, GXColor color, GXColorS10* addColor, void* mask, u8 mirrorMask, u8 additive) {
    f32 s0 = texelBox.i.x;
    f32 t0 = texelBox.i.y;
    f32 s1 = texelBox.f.x;
    f32 t1 = texelBox.f.y;
    Graphics_SetOrthoPort(gGraphicsMgr);
    Graphics_SetupTexturedDraw(gGraphicsMgr);
    ((JUTTexture*)texture)->load(GX_TEXMAP0);
    if (mask != 0) {
        GXClearVtxDesc();
        GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
        GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
        GXSetVtxDesc(GX_VA_TEX1, GX_DIRECT);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX1, GX_TEX_ST, GX_F32, 0);
        GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
        GXSetTexCoordGen2(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX1, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
        GXSetNumTexGens(2);
        ((JUTTexture*)mask)->load(GX_TEXMAP1);
        GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD1, GX_TEXMAP1, GX_COLOR_NULL);
        GXSetTevColorIn(GX_TEVSTAGE1, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_CPREV);
        GXSetTevColorOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevAlphaIn(GX_TEVSTAGE1, GX_CA_ZERO, GX_CA_APREV, GX_CA_TEXA, GX_CA_ZERO);
        GXSetTevAlphaOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        // A CMPR mask has no smooth alpha: use its red channel.
        if ((s32)((JUTTexture*)mask)->mTexInfo->mTextureFormat == GX_TF_CMPR) {
            GXSetTevSwapMode(GX_TEVSTAGE1, GX_TEV_SWAP0, GX_TEV_SWAP1);
            GXSetTevSwapModeTable(GX_TEV_SWAP1, GX_CH_ALPHA, GX_CH_ALPHA, GX_CH_ALPHA, GX_CH_RED);
        }
        GXSetNumTevStages(2);
    }
    GXSetTevColor(GX_TEVREG0, color);
    if (addColor != 0) {
        GXSetTevColorS10(GX_TEVREG1, *addColor);
    }
    GXSetZMode(GX_FALSE, GX_LEQUAL, GX_FALSE);
    if (additive != 0) {
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_SET);
    }
    ResTIMG* image = ((JUTTexture*)texture)->mTexInfo;
    s0 = s0 / (int)image->mSizeX;
    t0 = t0 / (int)image->mSizeY;
    s1 = s1 / (int)image->mSizeX;
    t1 = t1 / (int)image->mSizeY;
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    if (mask != 0) {
        if (mirrorMask != 0) {
            GXPosition3f32(screenBox.i.x, screenBox.i.y, 0.0f);
            GXTexCoord2f32(s0, t0);
            GXTexCoord2f32(-1.0f, -1.0f);
            GXPosition3f32(screenBox.f.x, screenBox.i.y, 0.0f);
            GXTexCoord2f32(s1, t0);
            GXTexCoord2f32(1.0f, -1.0f);
            GXPosition3f32(screenBox.f.x, screenBox.f.y, 0.0f);
            GXTexCoord2f32(s1, t1);
            GXTexCoord2f32(1.0f, 1.0f);
            GXPosition3f32(screenBox.i.x, screenBox.f.y, 0.0f);
            GXTexCoord2f32(s0, t1);
            GXTexCoord2f32(-1.0f, 1.0f);
        } else {
            GXPosition3f32(screenBox.i.x, screenBox.i.y, 0.0f);
            GXTexCoord2f32(s0, t0);
            GXTexCoord2f32(0.0f, 0.0f);
            GXPosition3f32(screenBox.f.x, screenBox.i.y, 0.0f);
            GXTexCoord2f32(s1, t0);
            GXTexCoord2f32(1.0f, 0.0f);
            GXPosition3f32(screenBox.f.x, screenBox.f.y, 0.0f);
            GXTexCoord2f32(s1, t1);
            GXTexCoord2f32(1.0f, 1.0f);
            GXPosition3f32(screenBox.i.x, screenBox.f.y, 0.0f);
            GXTexCoord2f32(s0, t1);
            GXTexCoord2f32(0.0f, 1.0f);
        }
    } else {
        GXPosition3f32(screenBox.i.x, screenBox.i.y, 0.0f);
        GXTexCoord2f32(s0, t0);
        GXPosition3f32(screenBox.f.x, screenBox.i.y, 0.0f);
        GXTexCoord2f32(s1, t0);
        GXPosition3f32(screenBox.f.x, screenBox.f.y, 0.0f);
        GXTexCoord2f32(s1, t1);
        GXPosition3f32(screenBox.i.x, screenBox.f.y, 0.0f);
        GXTexCoord2f32(s0, t1);
    }
}

enum ScreenEffectType {
    SCREEN_EFFECT_ZOOM_OUT = 0, // the picture unfolds from around a point back to the full screen
    SCREEN_EFFECT_ZOOM_IN = 1,  // the picture closes in on a point
    SCREEN_EFFECT_UNK_4 = 4,    // lasts 115 frames, draws nothing
    SCREEN_EFFECT_LENS = 5      // a round lens over a point, for one frame
};

// Up to 32 timed screen effects, plus the letterbox bars.
struct ScreenEffects {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 type[32]; // ScreenEffectType
    /* 0x084 */ JGeometry::TVec3f pos[32];
    /* 0x204 */ s32 timer[32];  // frames left, 0: free slot
    /* 0x284 */ u8 letterbox;   // whoever wants the bars sets it again every frame
    /* 0x288 */ f32 letterboxRate; // 0: no bars, 1: fully in
    /* 0x28C */ f32 letterboxStep; // change of letterboxRate per frame
    /* 0x290 */ JUTTexture* lightTexture; // circle.bti
    /* 0x294 */ JUTTexture* maskTexture;  // circle2.bti
};

// Starts a screen effect at a world position, in the first free slot. Only rooms shown on the TV (0-7)
// have screen effects. Returns whether it was started.
extern "C" u8 ScreenEffects_Start(ScreenEffects* self, s32 room, const JGeometry::TVec3f& pos, s32 type) {
    BOOL started = FALSE;
    if (room < 8) {
        for (int i = 0; i < 32; i++) {
            if (self->timer[i] == 0) {
                self->type[i] = type;
                self->pos[i].set(pos);
                started = TRUE;
                // How many frames the effect lasts.
                switch (type) {
                case SCREEN_EFFECT_ZOOM_OUT:
                    self->timer[i] = 30;
                    break;
                case SCREEN_EFFECT_ZOOM_IN:
                    self->timer[i] = 30;
                    break;
                case SCREEN_EFFECT_UNK_4:
                    self->timer[i] = 115;
                    break;
                default:
                    self->timer[i] = 1;
                    break;
                }
                break;
            }
        }
    }
    return started;
}

// Draw the black bars at the top and bottom of the screen.
static inline void drawLetterbox(f32 sq, const JUtility::TColor& col) {
    Graphics_SetViewportOrthoPort(gGraphicsMgr);
    f32 bh = 48.0f * sq;
    J2DFillBox(0.0f, 0.0f, (f32)(int)*(u16*)(*(u8**)(sManager__8JUTVideo + 4) + 4), bh, col);
    J2DFillBox(0.0f, (f32)(int)*(u16*)(*(u8**)(sManager__8JUTVideo + 4) + 6) - bh,
        (f32)(int)*(u16*)(*(u8**)(sManager__8JUTVideo + 4) + 4), (f32)(int)*(u16*)(*(u8**)(sManager__8JUTVideo + 4) + 6), col);
}
// Draws the running screen effects, then the letterbox bars. The effects redraw the captured screen
// texture over the picture, stretched around the effect's position.
extern "C" void fn_8015F9C0(ScreenEffects* self) {
    JGeometry::TVec3f zoomOutPos, zoomInPos, lensPos, lensSize;
    u8 anyRunning = 0;
    for (int i = 0; i < 32; i++) {
        if (self->timer[i] > 0) anyRunning = 1;
    }
    if (anyRunning != 0) {
        u8* renderMode = *(u8**)(sManager__8JUTVideo + 4);
        f32 w = (f32)(int)*(u16*)(renderMode + 4);
        f32 h = (f32)(int)*(u16*)(renderMode + 6);
        for (int i = 0; i < 0x20; i++) {
            s32 timer = self->timer[i];
            if (timer > 0) {
                switch (self->type[i]) {
                case SCREEN_EFFECT_ZOOM_OUT: {
                    // 1: only the 40x30 pixels around the position, 0: the whole screen.
                    f32 zoom = (1.0f / 30.0f) * (f32)timer;
                    zoom *= zoom;
                    // Fades in up to the middle of the zoom, then out.
                    f32 alpha = 2.0f * zoom;
                    if (alpha > 1.0f) {
                        alpha = 2.0f - alpha;
                    }
                    alpha *= 159.0f;
                    Camera_ProjectToScreen(*(void**)((u8*)gGraphicsMgr + 0x24), (f32*)&self->pos[i], 0, 0, (f32*)&zoomOutPos);
                    fn_8015F454(*(u8**)((u8*)gGraphicsMgr + 0x34), JGeometry::TBox2f(0.0f, 0.0f, w, h),
                        JGeometry::TBox2f(zoom * (zoomOutPos.x - 20.0f), zoom * (zoomOutPos.y - 15.0f), zoom * (20.0f + zoomOutPos.x) + (1.0f - zoom) * w, zoom * (15.0f + zoomOutPos.y) + (1.0f - zoom) * h),
                        JUtility::TColor(0xff, 0xff, 0xff, (u8)alpha), 0, 0, 0, 0);
                    break;
                }
                case SCREEN_EFFECT_ZOOM_IN: {
                    f32 zoom = 1.0f - (1.0f / 30.0f) * (f32)timer;
                    zoom *= zoom;
                    f32 alpha = 2.0f * zoom;
                    if (alpha > 1.0f) {
                        alpha = 2.0f - alpha;
                    }
                    alpha *= 159.0f;
                    Camera_ProjectToScreen(*(void**)((u8*)gGraphicsMgr + 0x24), (f32*)&self->pos[i], 0, 0, (f32*)&zoomInPos);
                    fn_8015F454(*(u8**)((u8*)gGraphicsMgr + 0x34), JGeometry::TBox2f(0.0f, 0.0f, w, h),
                        JGeometry::TBox2f(zoom * (zoomInPos.x - 20.0f), zoom * (zoomInPos.y - 15.0f), zoom * (20.0f + zoomInPos.x) + (1.0f - zoom) * w, zoom * (15.0f + zoomInPos.y) + (1.0f - zoom) * h),
                        JUtility::TColor(0xff, 0xff, 0xff, (u8)alpha), 0, 0, 0, 0);
                    break;
                }
                case SCREEN_EFFECT_LENS: {
                    // The 20 world units around the position, as wide as they are on screen, fill a circle
                    // of 160 pixels with a 4 pixel rim.
                    Camera_ProjectToScreen(*(void**)((u8*)gGraphicsMgr + 0x24), (f32*)&JGeometry::TVec3f(self->pos[i].x, self->pos[i].y, 6.0f + self->pos[i].z), 1, 0, (f32*)&lensPos);
                    Camera_ProjectToScreen(*(void**)((u8*)gGraphicsMgr + 0x24), (f32*)&JGeometry::TVec3f(20.0f + self->pos[i].x, 20.0f + self->pos[i].y, 6.0f + self->pos[i].z), 1, 0, (f32*)&lensSize);
                    lensSize.sub(lensPos);
                    fn_8015F454((u8*)self->maskTexture,
                        JGeometry::TBox2f(lensPos.x - 80.0f - 4.0f, lensPos.y - 80.0f - 4.0f, 80.0f + lensPos.x + 4.0f, 80.0f + lensPos.y + 4.0f),
                        JGeometry::TBox2f(-256.0f, -256.0f, 256.0f, 256.0f), JUtility::TColor(0xffffffff), 0, 0, 0, 0);
                    fn_8015F454(*(u8**)((u8*)gGraphicsMgr + 0x34),
                        JGeometry::TBox2f(lensPos.x - 80.0f, lensPos.y - 80.0f, 80.0f + lensPos.x, 80.0f + lensPos.y),
                        JGeometry::TBox2f(lensPos.x - lensSize.x, lensPos.y - lensSize.y, lensPos.x + lensSize.x, lensPos.y + lensSize.y),
                        JUtility::TColor(0xffffffff), 0, (u8*)self->maskTexture, 1, 0);
                    break;
                }
                }
            }
        }
    }
    f32 rate = self->letterboxRate;
    if (rate > 0.0f) {
        f32 eased = rate * rate;
        drawLetterbox(eased, JUtility::TColor(0, 0, 0, (u8)(255.0f * eased)));
    }
}
// Runs the screen effects for a frame: counts the effect timers down and slides the letterbox bars in
// while they're asked for, out otherwise. The sound manager is told when the bars appear and are gone.
extern "C" void fn_8016005C(ScreenEffects* self) {
    for (int i = 0; i < 32; i++) {
        if (self->timer[i] > 0) {
            self->timer[i] -= 1;
        }
    }
    f32 oldRate = self->letterboxRate;
    if (self->letterbox != 0) {
        f32 rate = self->letterboxStep;
        rate = oldRate + rate;
        self->letterboxRate = (rate >= 1.0f) ? 1.0f : rate;
    } else {
        f32 rate = self->letterboxStep;
        rate = oldRate - rate;
        self->letterboxRate = (rate >= 0.0f) ? rate : 0.0f;
    }
    self->letterbox = 0;
    if (self->letterboxRate > 0.0f && 0.0f == oldRate) {
        fn_80457E04((u8*)gSoundMgr, 1);
    } else if (0.0f == self->letterboxRate && oldRate > 0.0f) {
        fn_80457E04((u8*)gSoundMgr, 0);
    }
}

// Stops every screen effect and takes the letterbox bars away at once.
extern "C" void fn_801601E0(ScreenEffects* self) {
    u32* timers = (u32*)self->timer;
    for (int i = 0; i < 32; i++) timers[i] = 0;
    self->letterbox = 0;
    self->letterboxRate = 0.0f;
    self->letterboxStep = 0.0f;
}

// ScreenEffects destructor: deletes the two textures, and the object itself when `flag` > 0.
extern "C" void* fn_80160278(ScreenEffects* self, s16 flag) {
    if (self != 0) {
        self->vtable = lbl_804A03A8;
        __dt__10JUTTextureFv(self->maskTexture, 1);
        __dt__10JUTTextureFv(self->lightTexture, 1);
        if (flag > 0) {
            operator delete(self);
        }
    }
    return self;
}

// ScreenEffects constructor: loads the two circle textures from the resource archive into `heap`.
extern "C" void* fn_801602E8(ScreenEffects* self, void* heap) {
    self->vtable = lbl_804A03A8;
    __construct_array(self->pos, (void*)__ct__Q29JGeometry8TVec3_f_Fv, 0, sizeof(JGeometry::TVec3f), 32);
    getTotalFreeSize__7JKRHeapFv(heap);
    JUTTexture* texture = (JUTTexture*)__nw__FUlP7JKRHeapi(sizeof(JUTTexture), heap, 0);
    if (texture != 0) {
        FsaResMgr* resources = *(FsaResMgr**)((u8*)gGameContext + GAME_UI_ARCHIVE);
        void* image = resources->getRes('????', lbl_804661B0); // "circle.bti"
        texture->mEmbPalette = 0;
        storeTIMG__10JUTTextureFPC7ResTIMGUc((char*)texture, image, 0);
        texture->mFlags &= TEXFLAG_Unk2;
    }
    self->lightTexture = texture;
    texture = (JUTTexture*)__nw__FUlP7JKRHeapi(sizeof(JUTTexture), heap, 0);
    if (texture != 0) {
        FsaResMgr* resources = *(FsaResMgr**)((u8*)gGameContext + GAME_UI_ARCHIVE);
        void* image = resources->getRes('????', lbl_804661BC); // "circle2.bti"
        texture->mEmbPalette = 0;
        storeTIMG__10JUTTextureFPC7ResTIMGUc((char*)texture, image, 0);
        texture->mFlags &= TEXFLAG_Unk2;
    }
    self->maskTexture = texture;
    return self;
}

