#include "types.h"
#include "JSystem/J3D/J3DModel.h"
#include "JSystem/J3D/J3DMaterialAnm.h"
#include "JSystem/J3D/J3DModelLoader.h"
#include "JSystem/J3D/J3DSys.h"
#include "JSystem/JKernel/JKRArchive.h"
#include "JSystem/JKernel/JKRHeap.h"
extern "C" void* fn_800CECCC(const void*, u32);
#include "Game/SinitPoolChain.h"
#include "dolphin/mtx.h"
#include "JSystem/JGeometry/Vec.h"
#include "dolphin/gx.h"
#include "JSystem/JUtility/JUTTexture.h"

struct ActorVObj8016B0B0 {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
};

// Object owned by each particle slot (+0x158); only its deleting destructor is called here.
struct SlotObj8016EE84 {
    u32 unk_0x0;
    u32 unk_0x4;
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual ~SlotObj8016EE84();
};

#pragma auto_inline off

extern u8* lbl_8053AAF8;
extern const f32 lbl_8053D93C;
extern const f32 lbl_8053D940;
extern const f32 lbl_8053D944;
extern const f32 lbl_8053D950;
extern const f32 lbl_8053D958;
extern const f32 lbl_8053D95C;
extern const f32 lbl_8053D960;
extern const f32 lbl_8053D988;
extern const f32 lbl_8053D964;
extern const f32 lbl_8053D938;
extern const f32 lbl_8053D93C;
extern const f32 lbl_8053D940;
extern const f32 lbl_8053D944;
extern const u32 lbl_80543F38;
extern u8* lbl_8053AB10;
extern u8* sManager__8JUTVideo;
extern "C" void fn_8013B460(void*);
extern "C" void fn_8013B1E8(void*);
extern "C" void load__10JUTTextureF11_GXTexMapID(void*, s32);

// Full-screen quad with texture window centre pos, half extent size.
static inline void tu16B_drawQuad(f32 w, f32 h, const JGeometry::TVec3<f32>& pos, const JGeometry::TVec3<f32>& size) {
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(0.0f, 0.0f, 0.0f);
    GXTexCoord2f32(pos.x - size.x, pos.y - size.y);
    GXPosition3f32(w, 0.0f, 0.0f);
    GXTexCoord2f32(pos.x + size.x, pos.y - size.y);
    GXPosition3f32(w, h, 0.0f);
    GXTexCoord2f32(pos.x + size.x, pos.y + size.y);
    GXPosition3f32(0.0f, h, 0.0f);
    GXTexCoord2f32(pos.x - size.x, pos.y + size.y);
}

// Screen-space texture window from the current screen/camera/video mode.
static inline void tu16B_calcView(JGeometry::TVec3<f32>& pos, JGeometry::TVec3<f32>& size) {
    u8* screen = *(u8**)(lbl_8053AB10 + 0x20);
    u8* camera = *(u8**)(lbl_8053AB10 + 0x24);
    u8* mode = *(u8**)(sManager__8JUTVideo + 4);
    f32 sw = (f32)*(s32*)(screen + 0x2380);
    f32 sh = (f32)*(s32*)(screen + 0x2384);
    f32 sx = lbl_8053D938 / sw;
    f32 sy = lbl_8053D938 / sh;
    f32 k = 1.0f / *(f32*)(camera + 0x858);
    pos.set(-*(f32*)(camera + 0x10) * sx, -*(f32*)(camera + 0x20) * sy, 0.0f);
    size.set(k * (0.5f * (sx * (f32)(int)*(u16*)(mode + 4))), k * (0.5f * (sy * (f32)(int)*(u16*)(mode + 6))), 0.0f);
}

extern "C" void* GetParticleSystem();
extern "C" void forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(void*, void*);
extern "C" void fn_8016A7DC(void*, void*, const Vec*, s32, u8, u8, f32, f32);
extern "C" void fn_8016ADE0(void*);
extern "C" void* SpawnParticleEffect(s32, void*, s32, s32, s32, s32, s32, s32, f32);
extern "C" void UpdateEmitterPosition(void*, void*, s32, s32, s32);
extern "C" void GetAreaManager();
extern "C" u8 fn_802DCD0C();
extern "C" u8 fn_80239D38();
extern "C" u8 Player_IsEnabled(s32);
extern "C" void* GetPlayerPosition(s32);
extern const f32 lbl_8053D9FC;
extern u8 lbl_80529DEC[];
extern u8* lbl_8053AEC8;
extern const f32 lbl_8053D970;
extern const f32 lbl_8053D9BC;
extern const f32 lbl_8053D9C0;
extern const f32 lbl_8053D9C4;
extern const f32 lbl_8053D9C8;
extern const f32 lbl_8053D9CC;
extern const f32 lbl_8053D9D0;
extern const f32 lbl_8053D9D4;
extern const f32 lbl_8053D9D8;
extern const f32 lbl_8053D9DC;
extern const f32 lbl_8053D9E0;
extern const f32 lbl_8053D9E4;
extern const f32 lbl_8053D9E8;
extern const f32 lbl_8053D9EC;
extern const f32 lbl_8053D9F0;
extern const f32 lbl_8053D9F4;
extern const f32 lbl_8053D9F8;

extern "C" void fn_8016A2B4(u8* self) {
    if (*(void**)(self + 0x124) != 0) {
        void* manager = *(void**)((u8*)GetParticleSystem() + 0xC);
        forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(manager, *(void**)(self + 0x124));
    }
    if (*(void**)(self + 0x128) != 0) {
        void* manager = *(void**)((u8*)GetParticleSystem() + 0xC);
        forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(manager, *(void**)(self + 0x128));
    }
    if (*(void**)(self + 0x12C) != 0) {
        void* manager = *(void**)((u8*)GetParticleSystem() + 0xC);
        forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(manager, *(void**)(self + 0x12C));
    }
}

extern "C" void fn_8016A330(u8* self) {
    self[0x1EC] = 0;
    self[0x1ED] = 0;
    self[0x1EE] = 0;
    self[0x1EF] = 0;
    self[0x1F0] = 0;
    self[0x1F1] = 0;
    self[0x1F2] = 0;
    self[0x1F3] = 0;
    self[0x1F4] = 0;
    self[0x1F5] = 0;
    self[0x1C4] = 0;
    self[0x1C5] = 0;
    self[0x1C6] = 0;
    self[0x1C7] = 0;
    self[0x1C8] = 0;
    self[0x1C9] = 0;
    self[0x1CA] = 0;
    self[0x1CB] = 0;
    self[0x1CC] = 0;
    self[0x1CD] = 0;
    self[0x1CE] = 0;
    self[0x1CF] = 0;
    self[0x1D1] = 0;
    self[0x1D2] = 0;
    self[0x1D3] = 0;
    *(s32*)(self + 0x1D8) = -1;
    self[0x1DC] = 0;
    self[0x1DD] = 0;
}

extern "C" void* fn_8016A3AC() {
    return *(void**)(*(u8**)(lbl_8053AAF8 + 4) + 0x24);
}

// Load a J3D model and attach its optional texture-matrix and TEV register animations.
extern "C" void fn_8016A3BC(JKRArchive* archive, const char* modelName, const char* textureAnimName1, const char* textureAnimName2, const char* tevAnimName1, const char* tevAnimName2, u32 flags, JKRHeap* heap, J3DModel** outModel, J3DAnmTextureSRTKey** outTextureAnim1, J3DAnmTextureSRTKey** outTextureAnim2, J3DAnmTevRegKey** outTevAnim1, J3DAnmTevRegKey** outTevAnim2)
{
    void* resource = 0;
    if (archive) resource = archive->getResource('J3D ', modelName);
    if (resource) {
        J3DModelData* modelData = J3DModelLoaderDataBase::load(resource, flags);
        if (textureAnimName1) {
            *outTextureAnim1 = (J3DAnmTextureSRTKey*)fn_800CECCC(archive->getResource('J3D ', textureAnimName1), 0);
            (*outTextureAnim1)->searchUpdateMaterialID(modelData);
        } else if (outTextureAnim1) {
            *outTextureAnim1 = 0;
        }
        if (textureAnimName2) {
            *outTextureAnim2 = (J3DAnmTextureSRTKey*)fn_800CECCC(archive->getResource('J3D ', textureAnimName2), 0);
            (*outTextureAnim2)->searchUpdateMaterialID(modelData);
        } else if (outTextureAnim2) {
            *outTextureAnim2 = 0;
        }
        if (tevAnimName1) {
            *outTevAnim1 = (J3DAnmTevRegKey*)fn_800CECCC(archive->getResource('J3D ', tevAnimName1), 0);
            (*outTevAnim1)->searchUpdateMaterialID(modelData);
        } else if (outTevAnim1) {
            *outTevAnim1 = 0;
        }
        if (tevAnimName2) {
            *outTevAnim2 = (J3DAnmTevRegKey*)fn_800CECCC(archive->getResource('J3D ', tevAnimName2), 0);
            (*outTevAnim2)->searchUpdateMaterialID(modelData);
        } else if (outTevAnim2) {
            *outTevAnim2 = 0;
        }
        for (u16 materialIndex = 0; materialIndex < modelData->getMaterialNum(); materialIndex++) {
            J3DMaterialAnm* materialAnim = new (heap, 0) J3DMaterialAnm;
            modelData->getMaterialNodePointer(materialIndex)->change();
            modelData->getMaterialNodePointer(materialIndex)->setMaterialAnm(materialAnim);
        }
        if (textureAnimName1) {
            J3DErrType attachError = (J3DErrType)modelData->mMaterialTable.entryTexMtxAnimator(*outTextureAnim1);
            j3dSys.ErrorReport(attachError);
        }
        if (textureAnimName2) {
            J3DErrType attachError = (J3DErrType)modelData->mMaterialTable.entryTexMtxAnimator(*outTextureAnim2);
            j3dSys.ErrorReport(attachError);
        }
        if (tevAnimName1) {
            J3DErrType attachError = (J3DErrType)modelData->mMaterialTable.entryTevRegAnimator(*outTevAnim1);
            j3dSys.ErrorReport(attachError);
        }
        if (tevAnimName2) {
            J3DErrType attachError = (J3DErrType)modelData->mMaterialTable.entryTevRegAnimator(*outTevAnim2);
            j3dSys.ErrorReport(attachError);
        }
        *outModel = new (heap, 0) J3DModel(modelData, 0, 1);
    } else {
        if (outTextureAnim1) *outTextureAnim1 = 0;
        if (outTextureAnim2) *outTextureAnim2 = 0;
        if (outTevAnim1) *outTevAnim1 = 0;
        if (outTevAnim2) *outTevAnim2 = 0;
        *outModel = 0;
    }
}

extern const f32 lbl_8053D954;
#pragma opt_propagation reset
extern "C" void fn_8016A7DC(void* self, void* obj, const Vec* offset, s32 idx, u8 flagA, u8 flagB, f32 scaleA, f32 scaleB) {
    if (idx == 1) {
        u8* p = lbl_8053AAF8;
        bool bVar1;
        if (*(s32*)(p + 0x4c) == 0xb) {
            bVar1 = 1;
        } else {
            bVar1 = p[0x88] == 2;
        }
        if (bVar1) {
            return;
        }
    }
    u8* q = *(u8**)(lbl_8053AB10 + 0x24);
    f32 z = 1.5f * (f32)(idx << 10);
    JGeometry::TVec3<f32> v;
    if (flagA) {
        f32 a = -*(f32*)(q + 0x10);
        f32 b = a * scaleA;
        v.x = (a - b) + (f32)((s32)(b * lbl_8053D954) << 9);
    } else {
        v.x = 0.0f;
    }
    if (flagB) {
        f32 a = -*(f32*)(q + 0x20);
        f32 b = a * scaleA;
        v.y = (a - b) + (f32)((s32)(b * lbl_8053D954) << 9);
    } else {
        v.y = 0.0f;
    }
    v.y += z;
    v.z = z;
    JMathInlineVEC::PSVECAdd(&v, offset, &v);
    Mtx m;
    m[0][0] = 1.0f;
    m[0][1] = 0.0f;
    m[0][2] = 0.0f;
    m[0][3] = v.x;
    m[1][0] = 0.0f;
    m[1][1] = 0.0f;
    m[1][2] = 1.0f;
    m[1][3] = v.y;
    m[2][0] = 0.0f;
    m[2][1] = 1.0f;
    m[2][2] = 0.0f;
    m[2][3] = v.z;
    *(f32*)((u8*)obj + 0x18) = scaleB;
    *(f32*)((u8*)obj + 0x1c) = 1.0f;
    *(f32*)((u8*)obj + 0x20) = scaleB;
    PSMTXCopy(m, (MtxPtr)((u8*)obj + 0x24));
    ((ActorVObj8016B0B0*)obj)->v02();
    ((ActorVObj8016B0B0*)obj)->v01();
    ((ActorVObj8016B0B0*)obj)->v05();
}
extern "C" void fn_8016A9EC(u8* self) {
    if (self[0x1DD]) {
        Vec offset;
        offset.x = lbl_8053D958;
        offset.y = lbl_8053D958;
        offset.z = lbl_8053D944;
        fn_8016A7DC(self, *(void**)(self + 0xEC), &offset, -1, 1, 1, lbl_8053D940, lbl_8053D95C);
    }
}

extern "C" void fn_8016AA48(u8* self) {
    if (self[0x1F5]) {
        Vec offset;
        offset.x = lbl_8053D958;
        offset.y = lbl_8053D958;
        offset.z = lbl_8053D944;
        fn_8016A7DC(self, *(void**)(self + 0xE0), &offset, 1, 1, 1, lbl_8053D950, lbl_8053D960);
    }
}

extern "C" void fn_8016AAA4(u8* self) {
    if (self[0x1DC]) {
        Vec offset;
        offset.x = lbl_8053D958;
        offset.y = lbl_8053D958;
        offset.z = lbl_8053D944;
        fn_8016A7DC(self, *(void**)(self + 0xCC), &offset, 1, 1, 1, lbl_8053D950, lbl_8053D93C);
    }
}

extern "C" void fn_8016AB00(u8* self) {
    if (self[0x1F4]) {
        Vec offset;
        offset.x = lbl_8053D958;
        offset.y = lbl_8053D958;
        offset.z = lbl_8053D944;
        fn_8016A7DC(self, *(void**)(self + 0xD4), &offset, 1, 1, 1, lbl_8053D93C, lbl_8053D95C);
    }
}

extern "C" void fn_8016AB5C(u8* self) {
    if (*(s32*)(self + 0x1D8) > 0) {
        Vec offset;
        offset.x = lbl_8053D958;
        offset.y = lbl_8053D958;
        offset.z = lbl_8053D944;
        fn_8016A7DC(self, *(void**)(self + 0xC0), &offset, 1, 1, 1, lbl_8053D93C, lbl_8053D95C);
    }
}

extern "C" void fn_8016ABB8(u8* self) {
    if (self[0x1F3]) {
        Vec offset;
        offset.x = lbl_8053D958;
        offset.y = lbl_8053D958;
        offset.z = lbl_8053D944;
        fn_8016A7DC(self, *(void**)(self + 0xB4), &offset, 1, 1, 1, lbl_8053D93C, lbl_8053D95C);
    }
}

extern "C" void fn_8016AC14(u8* self) {
    if (self[0x1F2]) {
        Vec offset;
        offset.x = lbl_8053D958;
        offset.y = lbl_8053D958;
        offset.z = lbl_8053D944;
        fn_8016A7DC(self, *(void**)(self + 0x9C), &offset, 1, 1, 1, lbl_8053D93C, lbl_8053D95C);
    }
}

extern "C" void fn_8016AC70(u8* self) {
    if (self[0x1F1]) {
        Vec offset;
        offset.x = lbl_8053D958;
        offset.y = lbl_8053D958;
        offset.z = lbl_8053D944;
        fn_8016A7DC(self, *(void**)(self + 0x90), &offset, 1, 1, 1, lbl_8053D950, lbl_8053D95C);
    }
}

extern "C" void fn_8016ACCC(u8* self) {
    if (self[0x1F0]) {
        Vec offset;
        offset.x = lbl_8053D958;
        offset.y = lbl_8053D958;
        offset.z = lbl_8053D944;
        fn_8016A7DC(self, *(void**)(self + 0x84), &offset, 1, 1, 1, lbl_8053D93C, lbl_8053D95C);
    }
}

extern "C" void fn_8016AD28(u8* self) {
    if (self[0x1EF]) {
        Vec offset;
        offset.x = lbl_8053D958;
        offset.y = lbl_8053D958;
        offset.z = lbl_8053D944;
        fn_8016A7DC(self, *(void**)(self + 0x28), &offset, 1, 1, 1, lbl_8053D93C, lbl_8053D95C);
    }
}

extern "C" void fn_8016AD84(u8* self) {
    if (self[0x1ED]) {
        Vec offset;
        offset.x = lbl_8053D958;
        offset.y = lbl_8053D958;
        offset.z = lbl_8053D944;
        fn_8016A7DC(self, *(void**)(self + 0x1C), &offset, 1, 1, 1, lbl_8053D950, lbl_8053D960);
    }
}

extern "C" void fn_8016ADE0(void* param_1) {
    struct ColorHelper {
        static inline GXColor make(u8 a) {
            GXColor c = *(GXColor*)&lbl_80543F38;
            c.a = a;
            return c;
        }
    };
    u8* p = (u8*)param_1;
    if (p[0x1ec] != 0) {
        f32 f31, f30, f29, f28, fw, fh;
        f32 k, sy, sx;
        u8* r7_20 = *(u8**)(lbl_8053AB10 + 0x20);
        u8* r7 = *(u8**)(sManager__8JUTVideo + 0x4);
        fw = (f32)(int)*(u16*)(r7 + 0x4);
        fh = (f32)(int)*(u16*)(r7 + 0x6);
        f32 f4 = (f32)(*(s32*)(p + 0x1c0) & 0x7ff) * lbl_8053D964;
        sx = lbl_8053D938 / (f32)*(s32*)(r7_20 + 0x2380);
        sy = lbl_8053D938 / (f32)*(s32*)(r7_20 + 0x2384);
        u8* r8 = *(u8**)(lbl_8053AB10 + 0x24);
        k = lbl_8053D93C / *(f32*)(r8 + 0x858);
        f31 = k * (lbl_8053D940 * (sx * (f32)(int)*(u16*)(r7 + 0x4)));
        f30 = k * (lbl_8053D940 * (sy * (f32)(int)*(u16*)(r7 + 0x6)));
        f29 = -*(f32*)(r8 + 0x10) * sx;
        f28 = -*(f32*)(r8 + 0x20) * sy;
        f29 -= f4;
        f28 -= f4;
        fn_8013B460(lbl_8053AB10);
        fn_8013B1E8(lbl_8053AB10);
        load__10JUTTextureF11_GXTexMapID(*(void**)(p + 0xf4), 0);
        GXSetTevColor((GXTevRegID)1, ColorHelper::make(p[0x1ec]));
        GXSetZMode(GX_FALSE, GX_LEQUAL, GX_FALSE);
        GXSetZCompLoc(GX_FALSE);
        GXBegin(GX_QUADS, GX_VTXFMT0, 4);
        GXPosition3f32(lbl_8053D944, lbl_8053D944, lbl_8053D944);
        GXTexCoord2f32(f29 - f31, f28 - f30);
        GXPosition3f32(fw, lbl_8053D944, lbl_8053D944);
        GXTexCoord2f32(f29 + f31, f28 - f30);
        GXPosition3f32(fw, fh, lbl_8053D944);
        GXTexCoord2f32(f29 + f31, f28 + f30);
        GXPosition3f32(lbl_8053D944, fh, lbl_8053D944);
        GXTexCoord2f32(f29 - f31, f28 + f30);
    }
}

extern "C" void fn_8016B054(u8* self) {
    if (self[0x1D3]) {
        Vec offset;
        offset.x = lbl_8053D958;
        offset.y = lbl_8053D958;
        offset.z = lbl_8053D944;
        fn_8016A7DC(self, *(void**)(self + 0xA8), &offset, -1, 1, 1, lbl_8053D93C, lbl_8053D95C);
    }
}

extern "C" void fn_8016B0B0(u8* self) {
    extern u8* lbl_8053AB10;
    extern f32 lbl_8053D968;
    extern const f32 lbl_8053D96C;
    extern const f32 lbl_8053D970;
    extern const f32 lbl_8053D974;
    if (self[0x1CF]) {
        u8* p = *(u8**)(lbl_8053AB10 + 0x24);
        f32 scale = lbl_8053D968 / *(f32*)(p + 0x858);
        for (s32 i = 0; i < 6; i++) {
            if (*(u8**)(self + 0x3C + i * 4) == NULL) continue;
            if (i == 3 && self[0x1D0] == 0) continue;
            if ((i == 1 || i == 2) && self[0x1D0] != 0) continue;
            Mtx m;
            f32 x = -*(f32*)(p + 0x10);
            f32 z = lbl_8053D96C - lbl_8053D970 * (f32)i;
            f32 y = lbl_8053D974 + (z - *(f32*)(p + 0x20));
            m[0][0] = lbl_8053D93C;
            m[0][1] = lbl_8053D944;
            m[0][2] = lbl_8053D944;
            m[0][3] = x;
            m[1][0] = lbl_8053D944;
            m[1][1] = lbl_8053D944;
            m[1][2] = lbl_8053D93C;
            m[1][3] = y;
            m[2][0] = lbl_8053D944;
            m[2][1] = lbl_8053D93C;
            m[2][2] = lbl_8053D944;
            m[2][3] = z;
            u8* obj = *(u8**)(self + 0x3C + i * 4);
            *(f32*)(obj + 0x18) = scale;
            *(f32*)(obj + 0x1C) = scale;
            *(f32*)(obj + 0x20) = scale;
            PSMTXCopy(m, (MtxPtr)(*(u8**)(self + 0x3C + i * 4) + 0x24));
            ((ActorVObj8016B0B0*)*(void**)(self + 0x3C + i * 4))->v02();
            ((ActorVObj8016B0B0*)*(void**)(self + 0x3C + i * 4))->v01();
            ((ActorVObj8016B0B0*)*(void**)(self + 0x3C + i * 4))->v05();
        }
    }
}

// Texture-space centre and half size of the visible screen area.
static inline void screenTexRect(JGeometry::TVec3<f32>& pos, JGeometry::TVec3<f32>& size) {
    const u8* __restrict screen = *(u8**)(lbl_8053AB10 + 0x20);
    const u8* __restrict camera = *(u8**)(lbl_8053AB10 + 0x24);
    const u8* __restrict mode = *(u8**)(sManager__8JUTVideo + 4);
    f32 sx = lbl_8053D938 / (f32)*(s32*)(screen + 0x2380);
    f32 sy = lbl_8053D938 / (f32)*(s32*)(screen + 0x2384);
    f32 k = 1.0f / *(f32*)(camera + 0x858);
    pos.x = -*(f32*)(camera + 0x10) * sx;
    pos.y = -*(f32*)(camera + 0x20) * sy;
    pos.z = 0.0f;
    size.x = k * (0.5f * (sx * (f32)(int)*(u16*)(mode + 4)));
    size.y = k * (0.5f * (sy * (f32)(int)*(u16*)(mode + 6)));
    size.z = 0.0f;
}

static inline void screenTexRectB(JGeometry::TVec3<f32>& pos, JGeometry::TVec3<f32>& size) {
    const u8* __restrict screen = *(u8**)(lbl_8053AB10 + 0x20);
    const u8* __restrict camera = *(u8**)(lbl_8053AB10 + 0x24);
    const u8* __restrict mode = *(u8**)(sManager__8JUTVideo + 4);
    f32 sx = lbl_8053D938 / (f32)*(s32*)(screen + 0x2380);
    f32 sy = lbl_8053D938 / (f32)*(s32*)(screen + 0x2384);
    f32 k = lbl_8053D93C / *(f32*)(camera + 0x858);
    f32 w = (f32)(int)*(u16*)(mode + 4);
    f32 h = (f32)(int)*(u16*)(mode + 6);
    f32 camY = *(f32*)(camera + 0x20);
    f32 camX = *(f32*)(camera + 0x10);
    pos.x = -camX * sx;
    pos.y = -camY * sy;
    size.x = k * (lbl_8053D940 * (sx * w));
    size.y = k * (lbl_8053D940 * (sy * h));
    size.z = lbl_8053D944;
}

static inline void screenTexRectC(JGeometry::TVec3<f32>& pos, JGeometry::TVec3<f32>& size) {
    const u8* __restrict mode;
    const u8* __restrict camera;
    const u8* __restrict screen;
    f32 camX, camY, h, w, k, sy, sx;
    screen = *(u8**)(lbl_8053AB10 + 0x20);
    camera = *(u8**)(lbl_8053AB10 + 0x24);
    mode = *(u8**)(sManager__8JUTVideo + 4);
    sx = lbl_8053D938 / (f32)*(s32*)(screen + 0x2380);
    sy = lbl_8053D938 / (f32)*(s32*)(screen + 0x2384);
    k = lbl_8053D93C / *(f32*)(camera + 0x858);
    w = (f32)(int)*(u16*)(mode + 4);
    h = (f32)(int)*(u16*)(mode + 6);
    camY = *(f32*)(camera + 0x20);
    camX = *(f32*)(camera + 0x10);
    pos.x = -camX * sx;
    pos.y = -camY * sy;
    size.x = k * (lbl_8053D940 * (sx * w));
    size.y = k * (lbl_8053D940 * (sy * h));
    size.z = lbl_8053D944;
}

static inline void screenTexRectE(JGeometry::TVec3<f32>& pos, JGeometry::TVec3<f32>& size) {
    const u8* __restrict camera;
    const u8* __restrict screen;
    const u8* __restrict mode;
    f32 sx, sy, k, w, h, camX, camY;
    screen = *(u8**)(lbl_8053AB10 + 0x20);
    camera = *(u8**)(lbl_8053AB10 + 0x24);
    mode = *(u8**)(sManager__8JUTVideo + 4);
    sx = lbl_8053D938 / (f32)*(s32*)(screen + 0x2380);
    sy = lbl_8053D938 / (f32)*(s32*)(screen + 0x2384);
    k = lbl_8053D93C / *(f32*)(camera + 0x858);
    camY = *(f32*)(camera + 0x20);
    camX = *(f32*)(camera + 0x10);
    w = (f32)(int)*(u16*)(mode + 4);
    h = (f32)(int)*(u16*)(mode + 6);
    pos.x = -camX * sx;
    pos.y = -camY * sy;
    size.x = k * (lbl_8053D940 * (sx * w));
    size.y = k * (lbl_8053D940 * (sy * h));
    size.z = lbl_8053D944;
}

static inline void screenTexRectF(JGeometry::TVec3<f32>& pos, JGeometry::TVec3<f32>& size) {
    const u8* __restrict mode;
    const u8* __restrict camera;
    const u8* __restrict screen;
    f32 camX, camY, h, w, k, sy, sx;
    screen = *(u8**)(lbl_8053AB10 + 0x20);
    camera = *(u8**)(lbl_8053AB10 + 0x24);
    mode = *(u8**)(sManager__8JUTVideo + 4);
    sx = lbl_8053D938 / (f32)*(s32*)(screen + 0x2380);
    sy = lbl_8053D938 / (f32)*(s32*)(screen + 0x2384);
    k = 1.0f / *(f32*)(camera + 0x858);
    w = (f32)(int)*(u16*)(mode + 4);
    h = (f32)(int)*(u16*)(mode + 6);
    camY = *(f32*)(camera + 0x20);
    camX = *(f32*)(camera + 0x10);
    pos.x = -camX * sx;
    pos.y = -camY * sy;
    size.x = k * (0.5f * (sx * w));
    size.y = k * (0.5f * (sy * h));
    size.z = 0.0f;
}

static inline void screenTexRectG(JGeometry::TVec3<f32>& pos, JGeometry::TVec3<f32>& size) {
    const u8* __restrict mode;
    const u8* __restrict camera;
    const u8* __restrict screen;
    screen = *(u8**)(lbl_8053AB10 + 0x20);
    camera = *(u8**)(lbl_8053AB10 + 0x24);
    mode = *(u8**)(sManager__8JUTVideo + 4);
    f32 sx = lbl_8053D938 / (f32)*(s32*)(screen + 0x2380);
    f32 sy = lbl_8053D938 / (f32)*(s32*)(screen + 0x2384);
    f32 camX = *(f32*)(camera + 0x10);
    f32 camY = *(f32*)(camera + 0x20);
    f32 k = 1.0f / *(f32*)(camera + 0x858);
    f32 w = (f32)(int)*(u16*)(mode + 4);
    f32 h = (f32)(int)*(u16*)(mode + 6);
    pos.x = -camX * sx;
    pos.y = -camY * sy;
    size.x = k * (0.5f * (sx * w));
    size.y = k * (0.5f * (sy * h));
    size.z = 0.0f;
}

static inline void screenTexRectH(JGeometry::TVec3<f32>& pos, JGeometry::TVec3<f32>& size) {
    const u8* __restrict mode;
    const u8* __restrict camera;
    const u8* __restrict screen;
    screen = *(u8**)(lbl_8053AB10 + 0x20);
    camera = *(u8**)(lbl_8053AB10 + 0x24);
    mode = *(u8**)(sManager__8JUTVideo + 4);
    f32 sx = lbl_8053D938 / (f32)*(s32*)(screen + 0x2380);
    f32 sy = lbl_8053D938 / (f32)*(s32*)(screen + 0x2384);
    f32 w = sx * (f32)(int)*(u16*)(mode + 4);
    f32 h = sy * (f32)(int)*(u16*)(mode + 6);
    f32 k = 1.0f / *(f32*)(camera + 0x858);
    f32 camY = -*(f32*)(camera + 0x20);
    f32 camX = -*(f32*)(camera + 0x10);
    pos.x = camX * sx;
    pos.y = camY * sy;
    size.x = k * (0.5f * w);
    size.y = k * (0.5f * h);
    size.z = 0.0f;
}

static inline void screenTexRectI(JGeometry::TVec3<f32>& pos, JGeometry::TVec3<f32>& size) {
    const u8* __restrict mode;
    const u8* __restrict camera;
    const u8* __restrict screen;
    screen = *(u8**)(lbl_8053AB10 + 0x20);
    camera = *(u8**)(lbl_8053AB10 + 0x24);
    mode = *(u8**)(sManager__8JUTVideo + 4);
    f32 sx = lbl_8053D938 / (f32)*(s32*)(screen + 0x2380);
    f32 sy = lbl_8053D938 / (f32)*(s32*)(screen + 0x2384);
    f32 camX = *(f32*)(camera + 0x10);
    f32 camY = *(f32*)(camera + 0x20);
    f32 k = lbl_8053D93C / *(f32*)(camera + 0x858);
    f32 w = (f32)(int)*(u16*)(mode + 4);
    f32 h = (f32)(int)*(u16*)(mode + 6);
    pos.x = -camX * sx;
    pos.y = -camY * sy;
    size.x = k * (lbl_8053D940 * (sx * w));
    size.y = k * (lbl_8053D940 * (sy * h));
    size.z = lbl_8053D944;
}

// Full-screen quad with the texture window centred on pos.
static inline void drawScreenQuad(f32 w, f32 h, const JGeometry::TVec3<f32>& pos, const JGeometry::TVec3<f32>& size) {
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(lbl_8053D944, lbl_8053D944, lbl_8053D944);
    GXTexCoord2f32(pos.x - size.x, pos.y - size.y);
    GXPosition3f32(w, lbl_8053D944, lbl_8053D944);
    GXTexCoord2f32(pos.x + size.x, pos.y - size.y);
    GXPosition3f32(w, h, lbl_8053D944);
    GXTexCoord2f32(pos.x + size.x, pos.y + size.y);
    GXPosition3f32(lbl_8053D944, h, lbl_8053D944);
    GXTexCoord2f32(pos.x - size.x, pos.y + size.y);
}

static inline void screenTexRectD(f32& x, f32& y, JGeometry::TVec3<f32>& size) {
    const u8* __restrict screen = *(u8**)(lbl_8053AB10 + 0x20);
    const u8* __restrict camera = *(u8**)(lbl_8053AB10 + 0x24);
    const u8* __restrict mode = *(u8**)(sManager__8JUTVideo + 4);
    f32 sx = lbl_8053D938 / (f32)*(s32*)(screen + 0x2380);
    f32 sy = lbl_8053D938 / (f32)*(s32*)(screen + 0x2384);
    f32 camX = *(f32*)(camera + 0x10);
    f32 camY = *(f32*)(camera + 0x20);
    f32 k = lbl_8053D93C / *(f32*)(camera + 0x858);
    f32 w = (f32)(int)*(u16*)(mode + 4);
    f32 h = (f32)(int)*(u16*)(mode + 6);
    x = -camX * sx;
    y = -camY * sy;
    size.x = k * (lbl_8053D940 * (sx * w));
    size.y = k * (lbl_8053D940 * (sy * h));
    size.z = lbl_8053D944;
}

#pragma opt_propagation off
extern "C" void fn_8016B248(u8* self) {
    if (*(void**)(self + 0x120) != 0 && self[0x1ce] != 0) {
        extern const f32 lbl_8053D978;
        extern const f32 lbl_8053D97C;
        JGeometry::TVec3<f32> pos;
        JGeometry::TVec3<f32> size;
        JGeometry::TVec3<f32> posScale(lbl_8053D940, lbl_8053D940, lbl_8053D93C);
        JGeometry::TVec3<f32> sizeScale(lbl_8053D93C, lbl_8053D97C, lbl_8053D93C);
        f32 sx;
        f32 fw, fh;
        u8* screen = *(u8**)(lbl_8053AB10 + 0x20);
        u8* camera = *(u8**)(lbl_8053AB10 + 0x24);
        u8* mode = *(u8**)(sManager__8JUTVideo + 4);
        sx = lbl_8053D938 / (f32)*(s32*)(screen + 0x2380);
        pos.x = -*(f32*)(camera + 0x10) * sx;
        pos.z = lbl_8053D944;
        {
            f32 sy = lbl_8053D938 / (f32)*(s32*)(screen + 0x2384);
            size.x = (lbl_8053D93C / *(f32*)(camera + 0x858)) * (lbl_8053D940 * (sx * (f32)(s32)*(u16*)(mode + 4)));
            pos.y = -*(f32*)(camera + 0x20) * sy;
            size.y = (lbl_8053D93C / *(f32*)(camera + 0x858)) * (lbl_8053D940 * (sy * (f32)(s32)*(u16*)(mode + 6)));
        }
        size.z = lbl_8053D944;
        pos.x -= lbl_8053D950;
        pos.y -= lbl_8053D940;
        pos.mul(posScale);
        pos.x += lbl_8053D940;
        pos.y += lbl_8053D978;
        size.mul(sizeScale);
        fw = (f32)(s32)*(u16*)(mode + 4);
        fh = (f32)(s32)*(u16*)(mode + 6);
        fn_8013B460(lbl_8053AB10);
        fn_8013B1E8(lbl_8053AB10);
        load__10JUTTextureF11_GXTexMapID(*(void**)(self + 0x120), 0);
        GXSetZMode(GX_FALSE, GX_LEQUAL, GX_FALSE);
        GXBegin(GX_QUADS, GX_VTXFMT0, 4);
        GXPosition3f32(lbl_8053D944, lbl_8053D944, lbl_8053D944);
        GXTexCoord2f32(pos.x - size.x, pos.y - size.y);
        GXPosition3f32(fw, lbl_8053D944, lbl_8053D944);
        GXTexCoord2f32(pos.x + size.x, pos.y - size.y);
        GXPosition3f32(fw, fh, lbl_8053D944);
        GXTexCoord2f32(pos.x + size.x, pos.y + size.y);
        GXPosition3f32(lbl_8053D944, fh, lbl_8053D944);
        GXTexCoord2f32(pos.x - size.x, pos.y + size.y);
    }
}
#pragma opt_propagation reset
extern "C" void fn_8016B4D4(u8* self) {
    extern f32 lbl_8053D980;
    if (self[0x1cc] == 0 || *(void**)(self+0x110)==0) {
        if (self[0x1cd]==0) return;
        if (*(void**)(self+0x118)==0) return;
    }
    JGeometry::TVec3f posA, posB, sizeA, sizeB;
    JGeometry::TVec3f scalePA;
    JGeometry::TVec3f scaleSA;
    JGeometry::TVec3f scalePB;
    JGeometry::TVec3f scaleSB;
    f32 fw,fh;
    const u8* __restrict screen = *(u8**)(lbl_8053AB10+0x20);
    const u8* __restrict camera = *(u8**)(lbl_8053AB10+0x24);
    const u8* __restrict mode = *(u8**)(sManager__8JUTVideo+4);
    fw=(f32)(int)*(u16*)(mode+4);
    fh=(f32)(int)*(u16*)(mode+6);
    f32 offset = lbl_8053D980*(f32)(int)(*(u32*)(self+0x1c0)&0xfff);
    f32 sx = lbl_8053D938/(f32)*(s32*)(screen+0x2380);
    f32 sy = lbl_8053D938/(f32)*(s32*)(screen+0x2384);
    f32 k = 1.0f / *(f32*)(camera+0x858);
    posA.x = -*(f32*)(camera+0x10)*sx;
    posA.y = -*(f32*)(camera+0x20)*sy;
    posA.z = *(f32*)&lbl_8053D944;
    sizeA.x = k * (0.5f*(sx*(f32)(int)*(u16*)(mode+4)));
    sizeA.y = k * (0.5f*(sy*(f32)(int)*(u16*)(mode+6)));
    sizeA.z = *(f32*)&lbl_8053D944;
    sizeB.set(sizeA.x,sizeA.y,sizeA.z);
    posB.set(posA.x,posA.y,posA.z);
    scalePA.set(1.0f,3.0f,1.0f);
    posA.mul(scalePA);
    scaleSA.set(1.0f,3.0f,1.0f);
    sizeA.mul(scaleSA);
    posA.x -= offset;
    scalePB.set(1.0f,0.75f,1.0f);
    posB.mul(scalePB);
    scaleSB.set(1.0f,1.5f,1.0f);
    sizeB.mul(scaleSB);
    fn_8013B460(lbl_8053AB10);
    fn_8013B1E8(lbl_8053AB10);
    GXSetZMode(GX_FALSE,GX_LEQUAL,GX_FALSE);
    if (self[0x1cc]) load__10JUTTextureF11_GXTexMapID(*(void**)(self+0x114),0);
    else load__10JUTTextureF11_GXTexMapID(*(void**)(self+0x11c),0);
    GXBegin(GX_QUADS,GX_VTXFMT0,4);
    GXPosition3f32(0.0f,0.0f,0.0f);
    GXTexCoord2f32(posA.x-sizeA.x,posA.y-sizeA.y);
    GXPosition3f32(fw,0.0f,0.0f);
    GXTexCoord2f32(posA.x+sizeA.x,posA.y-sizeA.y);
    GXPosition3f32(fw,fh,0.0f);
    GXTexCoord2f32(posA.x+sizeA.x,posA.y+sizeA.y);
    GXPosition3f32(0.0f,fh,0.0f);
    GXTexCoord2f32(posA.x-sizeA.x,posA.y+sizeA.y);
    if(self[0x1cc]) load__10JUTTextureF11_GXTexMapID(*(void**)(self+0x110),0);
    else load__10JUTTextureF11_GXTexMapID(*(void**)(self+0x118),0);
    GXBegin(GX_QUADS,GX_VTXFMT0,4);
    GXPosition3f32(0.0f,0.0f,0.0f);
    GXTexCoord2f32(posB.x-sizeB.x,posB.y-sizeB.y);
    GXPosition3f32(fw,0.0f,0.0f);
    GXTexCoord2f32(posB.x+sizeB.x,posB.y-sizeB.y);
    GXPosition3f32(fw,fh,0.0f);
    GXTexCoord2f32(posB.x+sizeB.x,posB.y+sizeB.y);
    GXPosition3f32(0.0f,fh,0.0f);
    GXTexCoord2f32(posB.x-sizeB.x,posB.y+sizeB.y);
}
#pragma opt_propagation reset
extern "C" void fn_8016B8AC(u8* self) {
    if (self[0x1CB]) {
        JGeometry::TVec3<f32> offset(lbl_8053D958, lbl_8053D958 + *(f32*)(self + 0x1E4), lbl_8053D944);
        fn_8016A7DC(self, *(void**)(self + 0x34), &offset, 1, 1, 0, lbl_8053D93C, lbl_8053D988);
    }
}

#pragma opt_propagation off
extern "C" void fn_8016B910(u8* self) {
    extern f32 lbl_8053D980;
    extern const f32 lbl_8053D984;
    extern const f32 lbl_8053D98C;
    extern const f32 lbl_8053D990;
    extern const f32 lbl_8053D994;
    extern const f32 lbl_8053D998;
    extern const f32 lbl_8053D99C;
    extern const f32 lbl_8053D9A0;
    extern const f32 lbl_8053D9A4;
    extern const f32 lbl_8053D9A8;
    extern const f32 lbl_8053D9AC;
    extern const u32 lbl_8053D924;
    extern const u32 lbl_8053D928;
    extern const u32 lbl_8053D92C;
    extern const u32 lbl_8053D930;
    extern const u32 lbl_8053D934;
    if (self[0x1c9] == 0 || *(void**)(self + 0x108) == 0) {
        if (self[0x1ca] == 0) return;
        if (*(void**)(self + 0x10c) == 0) return;
    }
    JGeometry::TVec3<f32> pos;
    JGeometry::TVec3<f32> size;
    f32 offX, offY;

    tu16B_calcView(pos, size);
    pos.mul(JGeometry::TVec3<f32>(lbl_8053D98C, lbl_8053D98C, 1.0f));
    pos.add(JGeometry::TVec3<f32>(lbl_8053D990, lbl_8053D990, 0.0f));
    u8* mode = *(u8**)(sManager__8JUTVideo + 4);
    f32 fw = (f32)(int)*(u16*)(mode + 4);
    f32 fh = (f32)(int)*(u16*)(mode + 6);
    size.mul(JGeometry::TVec3<f32>(lbl_8053D994, lbl_8053D998, 1.0f));
    fn_8013B460(lbl_8053AB10);
    fn_8013B1E8(lbl_8053AB10);
    if (self[0x1ca]) {
        load__10JUTTextureF11_GXTexMapID(*(void**)(self + 0x10c), 0);
    } else {
        load__10JUTTextureF11_GXTexMapID(*(void**)(self + 0x108), 0);
    }
    GXSetZMode(GX_FALSE, GX_LEQUAL, GX_FALSE);
    tu16B_drawQuad(fw, fh, pos, size);

    tu16B_calcView(pos, size);
    offX = lbl_8053D980 * (f32)(*(s32*)(self + 0x1c0) & 0xfff);
    pos.mul(JGeometry::TVec3<f32>(lbl_8053D98C, lbl_8053D98C, 1.0f));
    pos.x -= offX;
    pos.y -= offX;
    size.mul(JGeometry::TVec3<f32>(lbl_8053D984, lbl_8053D99C, lbl_8053D984));
    fn_8013B460(lbl_8053AB10);
    fn_8013B1E8(lbl_8053AB10);
    load__10JUTTextureF11_GXTexMapID(*(void**)(self + 0xf4), 0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C0);
    GXSetTevColor(GX_TEVREG0, *(GXColor*)&lbl_8053D924);
    GXSetZMode(GX_FALSE, GX_LEQUAL, GX_FALSE);
    GXSetZCompLoc(GX_FALSE);
    tu16B_drawQuad(fw, fh, pos, size);

    tu16B_calcView(pos, size);
    offX = lbl_8053D980 * (f32)(*(s32*)(self + 0x1c0) & 0xfff);
    offY = lbl_8053D980 * (f32)((*(s32*)(self + 0x1c0) + 0x514) & 0xfff);
    pos.mul(JGeometry::TVec3<f32>(lbl_8053D990, lbl_8053D990, 1.0f));
    pos.x -= offX;
    pos.y -= offY;
    size.mul(JGeometry::TVec3<f32>(lbl_8053D9A0, lbl_8053D9A4, lbl_8053D9A0));
    if (self[0x1ca]) {
        GXSetTevColor(GX_TEVREG0, *(GXColor*)&lbl_8053D928);
    } else {
        GXSetTevColor(GX_TEVREG0, *(GXColor*)&lbl_8053D92C);
    }
    tu16B_drawQuad(fw, fh, pos, size);

    tu16B_calcView(pos, size);
    offX = lbl_8053D980 * (f32)((*(s32*)(self + 0x1c0) + 0xc1c) & 0xfff);
    offY = lbl_8053D980 * (f32)((*(s32*)(self + 0x1c0) + 0x514) & 0xfff);
    pos.mul(JGeometry::TVec3<f32>(lbl_8053D9A8, lbl_8053D9A8, 1.0f));
    pos.x -= offX;
    pos.y -= offY;
    size.mul(JGeometry::TVec3<f32>(lbl_8053D9AC, lbl_8053D950, lbl_8053D9AC));
    if (self[0x1ca]) {
        GXSetTevColor(GX_TEVREG0, *(GXColor*)&lbl_8053D930);
    } else {
        GXSetTevColor(GX_TEVREG0, *(GXColor*)&lbl_8053D934);
    }
    tu16B_drawQuad(fw, fh, pos, size);
}
#pragma opt_propagation off
extern "C" void fn_8016C2FC(u8* self) {
    extern const f32 lbl_8053D980;
    extern const f32 lbl_8053D984;
    extern const f32 lbl_8053D99C;
    extern const f32 lbl_8053D9A0;
    extern const f32 lbl_8053D9A4;
    extern const f32 lbl_8053D9AC;
    extern const u32 lbl_8053D918;
    extern const u32 lbl_8053D91C;
    extern const u32 lbl_8053D920;
    if (self[0x1C8] == 0) return;
    if (*(void**)(self + 0x104) == 0) return;
    JGeometry::TVec3<f32> pos;
    JGeometry::TVec3<f32> size;
    u8* mode = *(u8**)(sManager__8JUTVideo + 4);
    f32 fw = (f32)(int)*(u16*)(mode + 4);
    f32 fh = (f32)(int)*(u16*)(mode + 6);

    screenTexRectC(pos, size);
    size.mul(JGeometry::TVec3<f32>(lbl_8053D9AC, 1.5f, lbl_8053D9AC));
    fn_8013B460(lbl_8053AB10);
    fn_8013B1E8(lbl_8053AB10);
    load__10JUTTextureF11_GXTexMapID(*(void**)(self + 0x104), 0);
    GXSetZMode(GX_FALSE, GX_LEQUAL, GX_FALSE);
    tu16B_drawQuad(fw, fh, pos, size);

    {
        f32 offset = lbl_8053D980 * (f32)(*(s32*)(self + 0x1c0) & 0xfff);
        screenTexRectC(pos, size);
        pos.x -= offset;
        pos.y -= offset;
        size.mul(JGeometry::TVec3<f32>(lbl_8053D984, lbl_8053D99C, lbl_8053D984));
    }
    fn_8013B460(lbl_8053AB10);
    fn_8013B1E8(lbl_8053AB10);
    load__10JUTTextureF11_GXTexMapID(*(void**)(self + 0xF4), 0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C0);
    GXSetTevColor(GX_TEVREG0, *(GXColor*)&lbl_8053D918);
    GXSetZMode(GX_FALSE, GX_LEQUAL, GX_FALSE);
    GXSetZCompLoc(GX_FALSE);
    tu16B_drawQuad(fw, fh, pos, size);

    {
        f32 offX = lbl_8053D980 * (f32)(*(s32*)(self + 0x1c0) & 0xfff);
        f32 offY = lbl_8053D980 * (f32)((*(s32*)(self + 0x1c0) + 0x514) & 0xfff);
        screenTexRectC(pos, size);
        pos.x -= offX;
        pos.y -= offY;
        size.mul(JGeometry::TVec3<f32>(lbl_8053D9A0, lbl_8053D9A4, lbl_8053D9A0));
    }
    GXSetTevColor(GX_TEVREG0, *(GXColor*)&lbl_8053D91C);
    tu16B_drawQuad(fw, fh, pos, size);

    {
        f32 offX = lbl_8053D980 * (f32)((*(s32*)(self + 0x1c0) + 0xc1c) & 0xfff);
        screenTexRectC(pos, size);
        f32 offY = lbl_8053D980 * (f32)((*(s32*)(self + 0x1c0) + 0x514) & 0xfff);
        pos.x -= offX;
        pos.y -= offY;
        size.mul(JGeometry::TVec3<f32>(lbl_8053D9AC, 1.5f, lbl_8053D9AC));
    }
    GXSetTevColor(GX_TEVREG0, *(GXColor*)&lbl_8053D920);
    tu16B_drawQuad(fw, fh, pos, size);
}
#pragma opt_propagation reset
extern const f32 lbl_8053D9AC;
extern const f32 lbl_8053D9B0;
extern const f32 lbl_8053D9B4;
extern const f32 lbl_8053D9B8;
extern const u32 lbl_8053D910;
extern const u32 lbl_8053D914;
extern "C" void fn_8016CB14(void* param_1) {
    extern f32 lbl_8053D980;
    extern f32 lbl_8053D984;
    u8* self = (u8*)param_1;
    if (self[0x1c7] == 0) {
        return;
    }
    f32 indMtx[2][3];
    JGeometry::TVec3f posA, posB, posC, sizeA, sizeB, sizeC;
    JGeometry::TVec3f scalePA;
    JGeometry::TVec3f scaleSA;
    JGeometry::TVec3f scalePC;
    JGeometry::TVec3f scaleSC;
    f32 fw, fh;
    const u8* mode = *(u8**)(sManager__8JUTVideo + 4);
    const u8* screen = *(u8**)(lbl_8053AB10 + 0x20);
    const u8* camera = *(u8**)(lbl_8053AB10 + 0x24);
    fw = (f32)(int)*(u16*)(mode + 4);
    fh = (f32)(int)*(u16*)(mode + 6);
    f32 offset = lbl_8053D980 * (f32)(*(s32*)(self + 0x1c0) & 0xfff);
    f32 sx = lbl_8053D938 / (f32)*(s32*)(screen + 0x2380);
    f32 sy = lbl_8053D938 / (f32)*(s32*)(screen + 0x2384);
    f32 k = lbl_8053D93C / *(f32*)(camera + 0x858);
    sizeA.set(k * (lbl_8053D940 * (sx * (f32)(int)*(u16*)(mode + 4))), k * (lbl_8053D940 * (sy * (f32)(int)*(u16*)(mode + 6))), lbl_8053D944);
    posA.x = -*(f32*)(camera + 0x10) * sx;
    posA.y = -*(f32*)(camera + 0x20) * sy;
    posB.x = posA.x;
    posB.y = posA.y;
    posC.x = posA.x;
    posC.y = posA.y;
    sizeB.x = sizeA.x;
    sizeB.y = sizeA.y;
    sizeC.x = sizeA.x;
    sizeC.y = sizeA.y;
    posA.z = sizeA.z;
    posB.z = posA.z;
    posC.z = posA.z;
    sizeB.z = sizeA.z;
    sizeC.z = sizeB.z;
    scalePA.set(lbl_8053D9B0, lbl_8053D984, lbl_8053D93C);
    posA.mul(scalePA);
    scaleSA.set(lbl_8053D9B0, lbl_8053D984, lbl_8053D93C);
    sizeA.mul(scaleSA);
    posB.scale(lbl_8053D940);
    posB.x -= offset;
    posB.y -= offset;
    sizeB.scale(lbl_8053D9AC);
    scalePC.set(lbl_8053D9AC, lbl_8053D950, lbl_8053D93C);
    posC.mul(scalePC);
    posC.x -= lbl_8053D9B4 * (f32)(*(s32*)(self + 0x1c0) & 0x3ff);
    scaleSC.set(lbl_8053D9AC, lbl_8053D950, lbl_8053D93C);
    sizeC.mul(scaleSC);
    fn_8013B460(lbl_8053AB10);
    fn_8013B1E8(lbl_8053AB10);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX1, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX2, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX1, GX_TEX_ST, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX2, GX_TEX_ST, GX_F32, 0);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetTexCoordGen2(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX1, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetTexCoordGen2(GX_TEXCOORD2, GX_TG_MTX2x4, GX_TG_TEX2, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetNumTexGens(3);
    load__10JUTTextureF11_GXTexMapID(*(void**)(self + 0xfc), 0);
    load__10JUTTextureF11_GXTexMapID(*(void**)(self + 0xf4), 1);
    load__10JUTTextureF11_GXTexMapID(*(void**)(self + 0x100), 2);
    GXSetNumIndStages(2);
    GXSetIndTexOrder(GX_INDTEXSTAGE0, GX_TEXCOORD2, GX_TEXMAP2);
    GXSetIndTexOrder(GX_INDTEXSTAGE1, GX_TEXCOORD2, GX_TEXMAP2);
    GXSetTevIndWarp(GX_TEVSTAGE0, GX_INDTEXSTAGE0, GX_TRUE, GX_FALSE, GX_ITM_0);
    GXSetTevIndWarp(GX_TEVSTAGE1, GX_INDTEXSTAGE1, GX_TRUE, GX_FALSE, GX_ITM_0);
    indMtx[0][0] = lbl_8053D9B8;
    indMtx[0][1] = lbl_8053D944;
    indMtx[0][2] = lbl_8053D944;
    indMtx[1][0] = lbl_8053D944;
    indMtx[1][1] = lbl_8053D9B8;
    indMtx[1][2] = lbl_8053D944;
    GXSetIndTexMtx(GX_ITM_0, indMtx, 0);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_C0, GX_CC_C1, GX_CC_TEXC, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD1, GX_TEXMAP1, GX_COLOR_NULL);
    GXSetTevColorIn(GX_TEVSTAGE1, GX_CC_ZERO, GX_CC_A0, GX_CC_TEXC, GX_CC_CPREV);
    GXSetTevColorOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE1, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
    GXSetTevAlphaOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevSwapMode(GX_TEVSTAGE1, GX_TEV_SWAP0, GX_TEV_SWAP0);
    GXSetNumTevStages(2);
    GXColor color = *(GXColor*)&lbl_8053D910;
    u8 alpha = self[0x1ec] * 120 / 47;
    color.a = alpha > 120 ? 120 : alpha;
    GXSetTevColor(GX_TEVREG0, color);
    GXSetTevColor(GX_TEVREG1, *(GXColor*)&lbl_8053D914);
    GXSetZMode(GX_FALSE, GX_LEQUAL, GX_FALSE);
    GXSetZCompLoc(GX_FALSE);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(lbl_8053D944, lbl_8053D944, lbl_8053D944);
    GXTexCoord2f32(posA.x - sizeA.x, posA.y - sizeA.y);
    GXTexCoord2f32(posB.x - sizeB.x, posB.y - sizeB.y);
    GXTexCoord2f32(posC.x - sizeC.x, posC.y - sizeC.y);
    GXPosition3f32(fw, lbl_8053D944, lbl_8053D944);
    GXTexCoord2f32(posA.x + sizeA.x, posA.y - sizeA.y);
    GXTexCoord2f32(posB.x + sizeB.x, posB.y - sizeB.y);
    GXTexCoord2f32(posC.x + sizeC.x, posC.y - sizeC.y);
    GXPosition3f32(fw, fh, lbl_8053D944);
    GXTexCoord2f32(posA.x + sizeA.x, posA.y + sizeA.y);
    GXTexCoord2f32(posB.x + sizeB.x, posB.y + sizeB.y);
    GXTexCoord2f32(posC.x + sizeC.x, posC.y + sizeC.y);
    GXPosition3f32(lbl_8053D944, fh, lbl_8053D944);
    GXTexCoord2f32(posA.x - sizeA.x, posA.y + sizeA.y);
    GXTexCoord2f32(posB.x - sizeB.x, posB.y + sizeB.y);
    GXTexCoord2f32(posC.x - sizeC.x, posC.y + sizeC.y);
}

extern "C" void fn_8016D284(u8* self) {
    if (self[0x1C6]) {
        Vec offset;
        offset.x = lbl_8053D958;
        offset.y = lbl_8053D958;
        offset.z = lbl_8053D944;
        fn_8016A7DC(self, *(void**)(self + 0x14), &offset, -1, 1, 1, lbl_8053D940, lbl_8053D960);
    }
}

extern "C" void fn_8016D2E0(u8* self) {
    if (self[0x1C5]) {
        Vec offset;
        offset.x = lbl_8053D958;
        offset.y = lbl_8053D958;
        offset.z = lbl_8053D944;
        fn_8016A7DC(self, *(void**)(self + 0xC), &offset, -1, 1, 1, lbl_8053D940, lbl_8053D960);
    }
}

extern "C" void fn_8016D33C(u8* self) {
    if (self[0x1C4]) {
        Vec offset;
        offset.x = lbl_8053D958;
        offset.y = lbl_8053D958;
        offset.z = lbl_8053D944;
        fn_8016A7DC(self, *(void**)(self + 4), &offset, -1, 1, 1, lbl_8053D940, lbl_8053D960);
    }
}

#include "JSystem/JParticle/JPAEmitter.h"
#include "JSystem/JAudio/JAUSoundObject.h"

struct EffectGame {
    u8 pad[0xb4];
    u32 seed;
};
static inline f32 effectRandomFrom(EffectGame* game,int multiplier) {
    union { f32 f; u32 s; } out;
    game->seed=game->seed*multiplier+0x3c6ef35f;
    out.s=(game->seed>>9)|0x3f800000;
    return out.f-lbl_8053D93C;
}
static inline f32 effectRandom8016D398() {
    return effectRandomFrom((EffectGame*)lbl_8053AAF8,0x19660d);
}

static inline void positionEffectA8016D398(u8* p) {
    f32 ry=effectRandom8016D398();
    f32 rx=effectRandom8016D398();
    *(f32*)(p+4)=lbl_8053D9C0*rx-lbl_8053D9C4;
    *(f32*)(p+8)=lbl_8053D9C8*ry+lbl_8053D970;
    *(f32*)(p+0xc)=lbl_8053D944;
}

static inline void playEffectSound8016D398(u8* p,u32 id) {
    (*(JAUSoundObject**)(p+0x18))->startSound(JAISoundID(id));
}

static inline void spawnEffectA8016D398(void* a5,s32 a3,void* a8) {
    u8* p;
    s32 i;
            for(i=0,p=(u8*)a5;i<4;++i,p+=0x1c){
                if(*(s32*)(p+0x14)==0){
                    Vec zero;
                    *(s32*)(p+0x14)=60;
                    *(u16*)(p+0x10)=0x288;
                    positionEffectA8016D398(p);
                    zero.x=lbl_8053D944;zero.y=lbl_8053D944;zero.z=lbl_8053D944;
                    *(void**)p=SpawnParticleEffect(0,&zero,*(u16*)(p+0x10),0,0,0,0,1,lbl_8053D9CC);
                    if(*(JPABaseEmitter**)p){(*(JPABaseEmitter**)p)->setFlag(0x40);}
                    if(*(JAUSoundObject**)(p+0x18)){
                        if(*(u8*)a8){
                            if((u8)a3){playEffectSound8016D398(p,0x30078);}
                            else {playEffectSound8016D398(p,0x30031);}
                            *(u8*)a8=0;
                        }else {*(u8*)a8=1;}
                    }
                    break;
                }
            }
}

static inline f32 effectFrame8016D398(s32 timer,s32 maxFrame) {
    timer*=maxFrame;
    return timer/60;
}

static inline f32 signEffect8016D398() {
    f32 sign=lbl_8053D93C;
    if(effectRandom8016D398()>lbl_8053D940)sign=lbl_8053D9D8;
    return sign;
}

static inline f32 signedRandom8016D398(f32 range,f32 base) {
    f32 sign=signEffect8016D398();
    f32 value=range*effectRandom8016D398()+base;
    value*=sign;
    return value;
}

static inline void spawnEffectB8016D398(void* a5) {
    u8* p;
    s32 i;
        for(i=0,p=(u8*)a5;i<4;++i,p+=0x1c){
            if(*(s32*)(p+0x14)==0){
                Vec zero;
                *(s32*)(p+0x14)=60;
                *(u16*)(p+0x10)=0x287;
                ((JGeometry::TVec3<f32>*)(p+4))->set(
                    signedRandom8016D398(lbl_8053D9DC,lbl_8053D9C8),
                    lbl_8053D9D4*effectRandom8016D398()-lbl_8053D9D4,
                    lbl_8053D944);
                zero.x=lbl_8053D944;zero.y=lbl_8053D944;zero.z=lbl_8053D944;
                *(void**)p=SpawnParticleEffect(0,&zero,*(u16*)(p+0x10),0,0,0,0,1,lbl_8053D9CC);
                if(*(JPABaseEmitter**)p){(*(JPABaseEmitter**)p)->setFlag(0x40);}
                break;
            }
        }
}

#pragma opt_propagation off
static inline bool deleteEffect8016D398(const JPABaseEmitter* e) {
    return e->checkStatus(8)!=0 && e->mAlivePtclChld.getNum()+e->mAlivePtclBase.getNum()==0;
}

static inline f32 scaleRandom8016D398(const f32 scale) {
    return scale*effectRandom8016D398();
}

#pragma opt_propagation on
#pragma opt_lifetimes on
extern "C" void fn_8016D398(void* a1, void* a2, s32 a3, s32 a4, void* a5, void* a6, void* a7, void* a8, void* a9, void* a10, f32 scale) {
    u8* p;
    s32 maxA,maxB;
    s32 i;
    JGeometry::TVec3f neg(-*(f32*)((u8*)a1+0xc),-*(f32*)((u8*)a1+0x1c),lbl_8053D944);
    Vec pos;
    if((u8)a4){
        if(*(s32*)a6>0){--*(s32*)a6;}
        else {
            *(s32*)a6=(s32)scaleRandom8016D398(lbl_8053D9BC);
            spawnEffectA8016D398(a5,a3,a8);
        }
    }
    if(*(s32*)a7>0){--*(s32*)a7;}
    else {
        *(s32*)a7=(s32)scaleRandom8016D398(lbl_8053D9D0);
        spawnEffectB8016D398(a5);
    }
    maxA=0;maxB=0;
    for(i=0,p=(u8*)a5;i<4;++i,p+=0x1c){
        if(*(u16*)(p+0x10)==0x287){
            s32 timer=*(s32*)(p+0x14);
            if(maxB<timer)goto setB;
            timer=maxB;
        setB:
            maxB=timer;
        }else{
            s32 timer=*(s32*)(p+0x14);
            if(maxA<timer)goto setA;
            timer=maxA;
        setA:
            maxA=timer;
        }
        if(*(s32*)(p+0x14)>0)--*(s32*)(p+0x14);
        JPABaseEmitter* e=*(JPABaseEmitter**)p;
        if(e){
            if(e->isEnableDeleteEmitter()){
                void* mgr=*(void**)((u8*)GetParticleSystem()+0xc);
                forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(mgr,*(void**)p);
                *(void**)p=0;
            }else{
                e->setScale(scale);
                JMathInlineVEC::PSVECAdd((Vec*)(p+4),&neg,&pos);
                if(*(u16*)(p+0x10)==0x287){
                    if(!(u8)a3){pos.y+=lbl_8053D9E0;pos.z+=lbl_8053D9E4;}
                    pos.z+=lbl_8053D9E8;
                }else{
                    if(!(u8)a3){pos.y+=lbl_8053D9EC;pos.z+=lbl_8053D9E4;}
                    pos.z+=lbl_8053D9F0;
                }
                if((u8)a3){pos.x+=lbl_8053D9F4;pos.y+=lbl_8053D9F8;}
                (*(JPABaseEmitter**)p)->setGlobalTranslation(*(JGeometry::TVec3f*)&pos);
            }
        }
    }
    if(maxB<maxA)maxB=maxA;
    J3DAnmBase** ap=(J3DAnmBase**)a9;
    J3DAnmBase** bp=(J3DAnmBase**)a10;
    for(s32 j=0;j<6;++ap,++bp,++j){
        J3DAnmBase* a=*ap;
        J3DAnmBase* b=*bp;
        if(a)a->mCurrentFrame=(f32)((s32)a2%a->mMaxFrame);
        if(b){
            b->mCurrentFrame=effectFrame8016D398(j<4?maxA:maxB,b->mMaxFrame);
        }
    }
}
// Retail keeps individual comparisons rather than folding consecutive modes.
#pragma optimization_level 3
extern "C" void fn_8016DA6C(u8* self) {
    bool enabled;
    if (lbl_8053AAF8[0x7F]) {
        u8 selected = 0;
        s32 mode = *(s32*)(lbl_8053AAF8 + 0x4C);
        if (mode == 7) goto set;
        if (mode == 8) goto set;
        if (mode == 9) goto set;
        if (mode == 22) goto set;
        if (mode == 10) goto set;
        if (mode == 11) goto set;
        goto done;
    set:
        selected = 1;
    done:
        enabled = selected;
    } else {
        u8 selected = 0;
        s32 mode = *(s32*)(lbl_8053AAF8 + 0x4C);
        if (mode == 7) goto set2;
        if (mode == 8) goto set2;
        if (mode == 9) goto set2;
        if (mode == 22) goto set2;
        if (mode == 10) goto set2;
        if (mode == 11) goto set2;
        if (mode == 12) goto set2;
        goto done2;
    set2:
        selected = 1;
    done2:
        enabled = selected;
    }
    if (enabled) {
        fn_8016ADE0(self);
        fn_8016AD84(self);
    }
}

#pragma optimization_level 3
extern "C" void fn_8016DB60(u8* self) {
    extern void fn_8016D33C(u8*);
    extern void fn_8016D2E0(u8*);
    extern void fn_8016D284(u8*);
    extern void fn_8016CB14(u8*);
    extern void fn_8016C2FC(u8*);
    extern void fn_8016B910(u8*);
    extern void fn_8016B8AC(u8*);
    extern void fn_8016B4D4(u8*);
    extern void fn_8016B248(u8*);
    extern void fn_8016B0B0(u8*);
    extern void fn_8016ACCC(u8*);
    extern void fn_8016AD28(u8*);
    extern void fn_8016AC70(u8*);
    extern void fn_8016AC14(u8*);
    extern void fn_8016B054(u8*);
    extern void fn_8016ABB8(u8*);
    extern void fn_8016AB5C(u8*);
    extern void fn_8016AAA4(u8*);
    extern void fn_8016A9EC(u8*);
    extern void fn_8016AB00(u8*);
    extern void fn_8016AA48(u8*);
    bool enabled;
    if (lbl_8053AAF8[0x7F]) {
        u8 selected = 0;
        s32 mode = *(s32*)(lbl_8053AAF8 + 0x4C);
        if (mode == 7) goto yes;
        if (mode == 8) goto yes;
        if (mode == 9) goto yes;
        if (mode == 22) goto yes;
        if (mode == 10) goto yes;
        if (mode == 11) goto yes;
        goto no;
    yes:
        selected = 1;
    no:
        enabled = selected;
    } else {
        u8 selected = 0;
        s32 mode = *(s32*)(lbl_8053AAF8 + 0x4C);
        if (mode == 7) goto yes2;
        if (mode == 8) goto yes2;
        if (mode == 9) goto yes2;
        if (mode == 22) goto yes2;
        if (mode == 10) goto yes2;
        if (mode == 11) goto yes2;
        if (mode == 12) goto yes2;
        goto no2;
    yes2:
        selected = 1;
    no2:
        enabled = selected;
    }
    if (enabled) {
        fn_8016D33C(self);
        fn_8016D2E0(self);
        fn_8016D284(self);
        fn_8016CB14(self);
        fn_8016C2FC(self);
        fn_8016B910(self);
        fn_8016B8AC(self);
        fn_8016B4D4(self);
        fn_8016B248(self);
        fn_8016B0B0(self);
        fn_8016ACCC(self);
        fn_8016AD28(self);
        fn_8016AC70(self);
        fn_8016AC14(self);
        fn_8016B054(self);
        fn_8016ABB8(self);
        fn_8016AB5C(self);
        fn_8016AAA4(self);
        fn_8016A9EC(self);
        fn_8016AB00(self);
        fn_8016AA48(self);
    }
}
#pragma optimization_level 4

#pragma optimization_level 3
extern "C" void fn_8016DCEC(u8* self) {
    extern u8* lbl_8053AB10;
    extern void fn_8016D398(void*, void*, s32, s32, void*, void*, void*, void*, void*, void*, f32);
    bool enabled;
    u8* mgr;
    if (lbl_8053AAF8[0x7F]) {
        u8 selected = 0;
        s32 mode = *(s32*)(lbl_8053AAF8 + 0x4C);
        if (mode == 7) goto set;
        if (mode == 8) goto set;
        if (mode == 9) goto set;
        if (mode == 22) goto set;
        if (mode == 10) goto set;
        if (mode == 11) goto set;
        goto done;
    set:
        selected = 1;
    done:
        enabled = selected;
    } else {
        u8 selected = 0;
        s32 mode = *(s32*)(lbl_8053AAF8 + 0x4C);
        if (mode == 7) goto set2;
        if (mode == 8) goto set2;
        if (mode == 9) goto set2;
        if (mode == 22) goto set2;
        if (mode == 10) goto set2;
        if (mode == 11) goto set2;
        if (mode == 12) goto set2;
        goto done2;
    set2:
        selected = 1;
    done2:
        enabled = selected;
    }
    if (enabled && self[0x1CF] != 0 && *(s32*)(lbl_8053AAF8 + 0x4C) != 11) {
        mgr = *(u8**)(lbl_8053AB10 + 0x24);
        fn_8016D398(mgr + 4, *(void**)(self + 0x1C0), 0, self[0x1D0] ? 0 : 1, self + 0x140, self + 0x1B0, self + 0x1B8, self + 0x1B4, self + 0x54, self + 0x6C, 1.0f / *(f32*)(mgr + 0x858));
    }
}

#pragma optimization_level 4
extern "C" void fn_8016DE30(u8* self) {
    Vec v2,v1;
    bool sel;
    if (lbl_8053AAF8[0x7f] != 0) {
        u8 flag = *(s32*)(lbl_8053AAF8 + 0x4c) == 7 || *(s32*)(lbl_8053AAF8 + 0x4c) == 8 || *(s32*)(lbl_8053AAF8 + 0x4c) == 9 || *(s32*)(lbl_8053AAF8 + 0x4c) == 0x16 || *(s32*)(lbl_8053AAF8 + 0x4c) == 0xa || *(s32*)(lbl_8053AAF8 + 0x4c) == 0xb;
        sel = flag != 0;
    } else {
        u8 flag = *(s32*)(lbl_8053AAF8 + 0x4c) == 7 || *(s32*)(lbl_8053AAF8 + 0x4c) == 8 || *(s32*)(lbl_8053AAF8 + 0x4c) == 9 || *(s32*)(lbl_8053AAF8 + 0x4c) == 0x16 || *(s32*)(lbl_8053AAF8 + 0x4c) == 0xa || *(s32*)(lbl_8053AAF8 + 0x4c) == 0xb || *(s32*)(lbl_8053AAF8 + 0x4c) == 0xc;
        sel = flag != 0;
    }
    if (sel) {
        if (self[0x1d2] != 0) {
            if (*(void**)(self + 0x128) == 0) {
                                v1.x = lbl_8053D944;
                v1.y = lbl_8053D944;
                v1.z = lbl_8053D944;
                *(void**)(self + 0x128) = SpawnParticleEffect(0, &v1, 0x543, 0, 0, 0, 0, 1, lbl_8053D93C);
            }
            if (*(void**)(self + 0x12C) == 0) {
                                v2.x = lbl_8053D944;
                v2.y = lbl_8053D944;
                v2.z = lbl_8053D944;
                *(void**)(self + 0x12C) = SpawnParticleEffect(0, &v2, 0x544, 0, 0, 0, 0, 1, lbl_8053D93C);
            }
        } else {
            if (*(void**)(self + 0x128) != 0) {
                void* mgr = *(void**)((u8*)GetParticleSystem() + 0xC);
                forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(mgr, *(void**)(self + 0x128));
                *(void**)(self + 0x128) = 0;
            }
            if (*(void**)(self + 0x12C) != 0) {
                void* mgr = *(void**)((u8*)GetParticleSystem() + 0xC);
                forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(mgr, *(void**)(self + 0x12C));
                *(void**)(self + 0x12C) = 0;
            }
        }
        if (self[0x1d1] != 0) {
            u8* obj = *(u8**)(lbl_8053AB10 + 0x20);
            Vec pos;
            JGeometry::setTVec3f((f32*)(obj+0x2368), (f32*)&pos);
            pos.x = pos.x + lbl_8053D940 * (lbl_8053D9FC * (f32)*(s32*)(obj + 0x2380));
            pos.y = pos.y + lbl_8053D940 * (lbl_8053D9FC * (f32)*(s32*)(obj + 0x2384));
            if (*(void**)(self + 0x130) != 0) {
                u8* e = *(u8**)(self + 0x130);
                *(f32*)(e + 0xA4) = pos.x;
                *(f32*)(e + 0xA8) = pos.y;
                *(f32*)(e + 0xAC) = pos.z;
                e = *(u8**)(self + 0x134);
                *(f32*)(e + 0xA4) = pos.x;
                *(f32*)(e + 0xA8) = pos.y;
                *(f32*)(e + 0xAC) = pos.z;
            } else {
                *(void**)(self + 0x130) = SpawnParticleEffect(0, &pos, 0x222, 0, 0, 0, 0, 1, lbl_8053D93C);
                *(void**)(self + 0x134) = SpawnParticleEffect(0, &pos, 0x223, 0, 0, 0, 0, 1, lbl_8053D93C);
            }
        } else {
            if (*(void**)(self + 0x130) != 0) {
                u8* e = *(u8**)(self + 0x130);
                *(u32*)(e + 0xF4) |= 1;
                *(s32*)(e + 0x24) = 1;
                *(void**)(self + 0x130) = 0;
            }
            if (*(void**)(self + 0x134) != 0) {
                u8* e = *(u8**)(self + 0x134);
                *(u32*)(e + 0xF4) |= 1;
                *(s32*)(e + 0x24) = 1;
                *(void**)(self + 0x134) = 0;
            }
        }
        if (self[0x1c4] == 0) {
            goto delete138;
        }
        GetAreaManager();
        if (fn_802DCD0C() == 0 && self[0x1bc] != 0) {
            goto delete138;
        }
        {
            u8* o2;
            u8* obj;
            f32 dy,dx,y7,ya,x9,xa;
            obj = *(u8**)(lbl_8053AB10 + 0x20);
            o2 = *(u8**)(lbl_8053AB10 + 0x24);
            xa = -*(f32*)(o2 + 0x10);
            ya = -*(f32*)(o2 + 0x20);
            x9 = lbl_8053D940 * xa;
            y7 = lbl_8053D940 * ya;
            dx = lbl_8053D9FC * (f32)*(s32*)(obj + 0x2380);
            dy = lbl_8053D9FC * (f32)*(s32*)(obj + 0x2384);
            f32 px = (xa - x9) + dx * (f32)(s32)(x9 / dx);
            f32 py = (ya - y7) + dy * (f32)(s32)(y7 / dy);
            Vec p2;
            p2.x = px;
            p2.y = py;
            p2.z = lbl_8053D944;
            if (*(void**)(self + 0x138) != 0) {
                UpdateEmitterPosition(*(void**)(self + 0x138), &p2, -1, 0, 1);
            } else {
                *(void**)(self + 0x138) = SpawnParticleEffect(0, &p2, 0x2A8, -1, 0, 0, 0, 1, lbl_8053D93C);
            }
        }
        goto after138;
    delete138:
        if (*(void**)(self + 0x138) != 0) {
            u8* e = *(u8**)(self + 0x138);
            *(u32*)(e + 0xF4) |= 1;
            *(s32*)(e + 0x24) = 1;
            *(void**)(self + 0x138) = 0;
        }
    after138:
        if (self[0x1d3] != 0) {
            u8* obj = *(u8**)(lbl_8053AB10 + 0x20);
            Vec pos;
            JGeometry::setTVec3f((f32*)(obj+0x2368), (f32*)&pos);
            pos.x = pos.x + lbl_8053D940 * (lbl_8053D9FC * (f32)*(s32*)(obj + 0x2380));
            pos.y = pos.y + lbl_8053D940 * (lbl_8053D9FC * (f32)*(s32*)(obj + 0x2384));
            if (*(void**)(self + 0x13C) != 0) {
                UpdateEmitterPosition(*(void**)(self + 0x13C), &pos, -1, 0, 1);
            } else {
                *(void**)(self + 0x13C) = SpawnParticleEffect(0, &pos, 0x385, -1, 0, 0, 0, 1, lbl_8053D93C);
            }
        } else {
            if (*(void**)(self + 0x13C) != 0) {
                u8* e = *(u8**)(self + 0x13C);
                *(u32*)(e + 0xF4) |= 1;
                *(s32*)(e + 0x24) = 1;
                *(void**)(self + 0x13C) = 0;
            }
        }
        *(s32*)(self + 0x1C0) = *(s32*)(self + 0x1C0) + 1;
    }

    if (lbl_8053AAF8[0x7f] != 0) {
        u8 flag = *(s32*)(lbl_8053AAF8 + 0x4c) == 7 || *(s32*)(lbl_8053AAF8 + 0x4c) == 8 || *(s32*)(lbl_8053AAF8 + 0x4c) == 9 || *(s32*)(lbl_8053AAF8 + 0x4c) == 0x16 || *(s32*)(lbl_8053AAF8 + 0x4c) == 0xa || *(s32*)(lbl_8053AAF8 + 0x4c) == 0xb;
        sel = flag != 0;
    } else {
        u8 flag = *(s32*)(lbl_8053AAF8 + 0x4c) == 7 || *(s32*)(lbl_8053AAF8 + 0x4c) == 8 || *(s32*)(lbl_8053AAF8 + 0x4c) == 9 || *(s32*)(lbl_8053AAF8 + 0x4c) == 0x16 || *(s32*)(lbl_8053AAF8 + 0x4c) == 0xa || *(s32*)(lbl_8053AAF8 + 0x4c) == 0xb || *(s32*)(lbl_8053AAF8 + 0x4c) == 0xc;
        sel = flag != 0;
    }
    if (sel) {
        GetAreaManager();
        if (fn_802DCD0C() != 0) goto LAB;
    }
    if (lbl_8053AAF8[0x94] != 0 || lbl_8053AAF8[0x96] != 0) goto LAB;
    if (lbl_8053AAF8[0x7f] != 0) {
        bool q;
        if (fn_80239D38() != 0) goto LAB;
        if (*(s32*)(lbl_8053AAF8 + 0x4c) == 0xb) {
            q = true;
        } else {
            q = lbl_8053AAF8[0x88] == 2;
        }
        if (q) goto LAB;
    }
    if (lbl_80529DEC[0x240] == 0 && lbl_8053AEC8[0x5d] == 0) {
        self[0x1C4] = 0;
        self[0x1C5] = 0;
        self[0x1C6] = 0;
        self[0x1C7] = 0;
        self[0x1C8] = 0;
        self[0x1C9] = 0;
        self[0x1CA] = 0;
        self[0x1CB] = 0;
        self[0x1CC] = 0;
        self[0x1CD] = 0;
        self[0x1CE] = 0;
        self[0x1CF] = 0;
        self[0x1D1] = 0;
        self[0x1D2] = 0;
        self[0x1D3] = 0;
        self[0x1DC] = 0;
        self[0x1DD] = 0;
    }
LAB:
    GetAreaManager();
    self[0x1BC] = fn_802DCD0C();

    if (lbl_8053AAF8[0x7f] != 0) {
        u8 flag = *(s32*)(lbl_8053AAF8 + 0x4c) == 7 || *(s32*)(lbl_8053AAF8 + 0x4c) == 8 || *(s32*)(lbl_8053AAF8 + 0x4c) == 9 || *(s32*)(lbl_8053AAF8 + 0x4c) == 0x16 || *(s32*)(lbl_8053AAF8 + 0x4c) == 0xa || *(s32*)(lbl_8053AAF8 + 0x4c) == 0xb;
        sel = flag != 0;
    } else {
        u8 flag = *(s32*)(lbl_8053AAF8 + 0x4c) == 7 || *(s32*)(lbl_8053AAF8 + 0x4c) == 8 || *(s32*)(lbl_8053AAF8 + 0x4c) == 9 || *(s32*)(lbl_8053AAF8 + 0x4c) == 0x16 || *(s32*)(lbl_8053AAF8 + 0x4c) == 0xa || *(s32*)(lbl_8053AAF8 + 0x4c) == 0xb || *(s32*)(lbl_8053AAF8 + 0x4c) == 0xc;
        sel = flag != 0;
    }
    if (sel) {
        s32 n = *(s32*)(self + 0x1C0);
        u8* q;
        if (self[0x1EE] == 0) {
            if (*(void**)(self + 0x124) != 0) {
                u8* e = *(u8**)(self + 0x124);
                *(u32*)(e + 0xF4) |= 1;
                *(s32*)(e + 0x24) = 1;
                *(void**)(self + 0x124) = 0;
            }
        } else if (*(void**)(self + 0x124) == 0) {
            Vec v;
            v.x = lbl_8053D944;
            v.y = lbl_8053D944;
            v.z = lbl_8053D944;
            *(void**)(self + 0x124) = SpawnParticleEffect(0, &v, 0x54B, 0, 0, 0, 0, 1, lbl_8053D93C);
        }
        q = *(u8**)(self + 0x8);
        if (q != 0) *(f32*)(q + 8) = (f32)(n % *(s16*)(q + 6));
        q = *(u8**)(self + 0x10);
        if (q != 0) *(f32*)(q + 8) = (f32)(n % *(s16*)(q + 6));
        q = *(u8**)(self + 0x18);
        if (q != 0) *(f32*)(q + 8) = (f32)(n % *(s16*)(q + 6));
        q = *(u8**)(self + 0x20);
        if (q != 0) {
            *(f32*)(q + 8) = (f32)(n % *(s16*)(q + 6));
            *(f32*)(*(u8**)(self + 0x24) + 8) = (f32)(((s32)self[0x1ED] * 0x78) / 0xFF + 1);
        }
        q = *(u8**)(self + 0x2C);
        if (q != 0) {
            *(f32*)(q + 8) = (f32)(n % *(s16*)(q + 6));
            *(f32*)(*(u8**)(self + 0x30) + 8) = (f32)(((s32)self[0x1EF] * 100) / 0xFF);
        }
        q = *(u8**)(self + 0x38);
        if (q != 0) *(f32*)(q + 8) = (f32)(n % *(s16*)(q + 6));
        q = *(u8**)(self + 0x88);
        if (q != 0) {
            *(f32*)(q + 8) = (f32)(n % *(s16*)(q + 6));
            *(f32*)(*(u8**)(self + 0x8C) + 8) = lbl_8053D944;
        }
        q = *(u8**)(self + 0x94);
        if (q != 0) {
            *(f32*)(q + 8) = (f32)(n % *(s16*)(q + 6));
            *(f32*)(*(u8**)(self + 0x98) + 8) = (f32)(((s32)self[0x1F1] * 100) / 0xFF);
        }
        q = *(u8**)(self + 0xA0);
        if (q != 0) {
            *(f32*)(q + 8) = (f32)(n % *(s16*)(q + 6));
            *(f32*)(*(u8**)(self + 0xA4) + 8) = (f32)(((s32)self[0x1F2] * 100) / 0xFF);
        }
        q = *(u8**)(self + 0xAC);
        if (q != 0) {
            *(f32*)(q + 8) = (f32)(n % *(s16*)(q + 6));
            *(f32*)(*(u8**)(self + 0xB0) + 8) = (f32)(n % *(s16*)(*(u8**)(self + 0xB0) + 6));
        }
        q = *(u8**)(self + 0xB8);
        if (q != 0) {
            *(f32*)(q + 8) = (f32)(n % *(s16*)(q + 6));
            *(f32*)(*(u8**)(self + 0xBC) + 8) = (f32)(((s32)self[0x1F3] * 100) / 0xFF);
        }
        if (*(void**)(self + 0xC4) != 0) {
            s32 uVar15 = 0x200;
            s32 uVar18;
            s32 i = 0;
            uVar18 = 100 - ((s32) * (u8*)(*(u8**)(lbl_8053AAF8 + 0x2C) + 0xC) * 100) / 0xFF;
            do {
                if (Player_IsEnabled(i) != 0) {
                    f32* pf = (f32*)GetPlayerPosition(i);
                    s32 u14 = (s32)*pf & 0x1FF;
                    if (uVar15 > u14) uVar15 = u14;
                }
                i++;
            } while (i < 4);
            if (*(s32*)(self + 0x1D8) > uVar15) {
                s32 u14 = *(s32*)(self + 0x1D8) - 4;
                *(s32*)(self + 0x1D8) = u14 >= uVar15 ? u14 : uVar15;
            }
            if (*(s32*)(self + 0x1D8) > 0) {
                s32 percent = ((0x100 - *(s32*)(self + 0x1D8)) * 100) / 256;
                uVar18 = percent >= uVar18 ? percent : uVar18;
            }
            *(f32*)(*(u8**)(self + 0xC4) + 8) = (f32)(n % *(s16*)(*(u8**)(self + 0xC4) + 6));
            *(f32*)(*(u8**)(self + 0xC8) + 8) = (f32)uVar18;
        }
        q = *(u8**)(self + 0xD0);
        if (q != 0) *(f32*)(q + 8) = (f32)(n % *(s16*)(q + 6));
        q = *(u8**)(self + 0xD8);
        if (q != 0) {
            *(f32*)(q + 8) = (f32)(n % *(s16*)(q + 6));
            *(f32*)(*(u8**)(self + 0xDC) + 8) = (f32)(((s32)self[0x1F4] * 100) / 0xFF);
        }
        q = *(u8**)(self + 0xE4);
        if (q != 0) {
            *(f32*)(q + 8) = (f32)(n % *(s16*)(q + 6));
            *(f32*)(*(u8**)(self + 0xE8) + 8) = (f32)(((s32)self[0x1F5] * 100) / 0xFF);
        }
        q = *(u8**)(self + 0xF0);
        if (q != 0) *(f32*)(q + 8) = (f32)(n % *(s16*)(q + 6));
    }
    return;
}

extern "C" void fn_8016ED88(u8* self) {
    *(void**)(self + 0x00) = 0;
    *(void**)(self + 0x14) = 0;
    *(void**)(self + 0x1C) = 0;
    *(void**)(self + 0x30) = 0;
    *(void**)(self + 0x38) = 0;
    *(void**)(self + 0x4C) = 0;
    *(void**)(self + 0x54) = 0;
    *(void**)(self + 0x68) = 0;
}

extern "C" void fn_8016EDB0(u8* self) {
    self[0x1EC] = 0;
    self[0x1ED] = 0;
    self[0x1EE] = 0;
    self[0x1EF] = 0;
    self[0x1F0] = 0;
    self[0x1F1] = 0;
    self[0x1F2] = 0;
    self[0x1F3] = 0;
    self[0x1F4] = 0;
    self[0x1F5] = 0;
    self[0x1C4] = 0;
    self[0x1C5] = 0;
    self[0x1C6] = 0;
    self[0x1C7] = 0;
    self[0x1C8] = 0;
    self[0x1C9] = 0;
    self[0x1CA] = 0;
    self[0x1CB] = 0;
    self[0x1CC] = 0;
    self[0x1CD] = 0;
    self[0x1CE] = 0;
    self[0x1CF] = 0;
    self[0x1D1] = 0;
    self[0x1D2] = 0;
    self[0x1D3] = 0;
    *(s32*)(self + 0x1D8) = -1;
    self[0x1DC] = 0;
    self[0x1DD] = 0;
    *(void**)(self + 0x130) = 0;
    *(void**)(self + 0x134) = 0;
    *(void**)(self + 0x124) = 0;
    *(void**)(self + 0x128) = 0;
    *(void**)(self + 0x12C) = 0;
    *(void**)(self + 0x13C) = 0;
    *(void**)(self + 0x138) = 0;
    *(s32*)(self + 0x1B0) = 120;
    *(s32*)(self + 0x1B8) = 60;
    self[0x1B4] = 0;
    *(void**)(self + 0x140) = 0;
    *(void**)(self + 0x154) = 0;
    *(void**)(self + 0x15C) = 0;
    *(void**)(self + 0x170) = 0;
    *(void**)(self + 0x178) = 0;
    *(void**)(self + 0x18C) = 0;
    *(void**)(self + 0x194) = 0;
    *(void**)(self + 0x1A8) = 0;
    self[0x1BC] = 0;
    *(s32*)(self + 0x1C0) = 0;
}

extern "C" void* GetParticleSystem(void);
extern "C" void __dt__10JUTTextureFv(void*, s32);
extern "C" void destroy__7JKRHeapFv(void*);
extern "C" void __dl__FPv(void*);
extern "C" void* fn_8016EE84(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        u8* p;
        s32 i = 0;
        p = (u8*)this_;
        for (; i < 4; i++) {
            void* emitter = *(void**)(p + 0x140);
            if (emitter != 0) {
                forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(*(void**)((u8*)GetParticleSystem() + 0xc), emitter);
            }
            if (*(SlotObj8016EE84**)(p + 0x158) != 0) {
                delete *(SlotObj8016EE84**)(p + 0x158);
            }
            p += 0x1c;
        }
        if (*(u32*)((u8*)this_ + 0x138) != 0) {
            forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(*(void**)((u8*)GetParticleSystem() + 0xc), *(void**)((u8*)this_ + 0x138));
        }
        if (*(u32*)((u8*)this_ + 0x13c) != 0) {
            forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(*(void**)((u8*)GetParticleSystem() + 0xc), *(void**)((u8*)this_ + 0x13c));
        }
        if (*(u32*)((u8*)this_ + 0x130) != 0) {
            forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(*(void**)((u8*)GetParticleSystem() + 0xc), *(void**)((u8*)this_ + 0x130));
        }
        if (*(u32*)((u8*)this_ + 0x134) != 0) {
            forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(*(void**)((u8*)GetParticleSystem() + 0xc), *(void**)((u8*)this_ + 0x134));
        }
        if (*(u32*)((u8*)this_ + 0x124) != 0) {
            forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(*(void**)((u8*)GetParticleSystem() + 0xc), *(void**)((u8*)this_ + 0x124));
        }
        if (*(u32*)((u8*)this_ + 0x128) != 0) {
            forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(*(void**)((u8*)GetParticleSystem() + 0xc), *(void**)((u8*)this_ + 0x128));
        }
        if (*(u32*)((u8*)this_ + 0x12c) != 0) {
            forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(*(void**)((u8*)GetParticleSystem() + 0xc), *(void**)((u8*)this_ + 0x12c));
        }
        if (*(void**)((u8*)this_ + 0x120) != 0) {
            __dt__10JUTTextureFv(*(void**)((u8*)this_ + 0x120), 1);
        }
        if (*(void**)((u8*)this_ + 0x11c) != 0) {
            __dt__10JUTTextureFv(*(void**)((u8*)this_ + 0x11c), 1);
        }
        if (*(void**)((u8*)this_ + 0x118) != 0) {
            __dt__10JUTTextureFv(*(void**)((u8*)this_ + 0x118), 1);
        }
        if (*(void**)((u8*)this_ + 0x114) != 0) {
            __dt__10JUTTextureFv(*(void**)((u8*)this_ + 0x114), 1);
        }
        if (*(void**)((u8*)this_ + 0x110) != 0) {
            __dt__10JUTTextureFv(*(void**)((u8*)this_ + 0x110), 1);
        }
        if (*(void**)((u8*)this_ + 0x10c) != 0) {
            __dt__10JUTTextureFv(*(void**)((u8*)this_ + 0x10c), 1);
        }
        if (*(void**)((u8*)this_ + 0x108) != 0) {
            __dt__10JUTTextureFv(*(void**)((u8*)this_ + 0x108), 1);
        }
        if (*(void**)((u8*)this_ + 0x104) != 0) {
            __dt__10JUTTextureFv(*(void**)((u8*)this_ + 0x104), 1);
        }
        __dt__10JUTTextureFv(*(void**)((u8*)this_ + 0x100), 1);
        __dt__10JUTTextureFv(*(void**)((u8*)this_ + 0xfc), 1);
        __dt__10JUTTextureFv(*(void**)((u8*)this_ + 0xf8), 1);
        __dt__10JUTTextureFv(*(void**)((u8*)this_ + 0xf4), 1);
        destroy__7JKRHeapFv(*(void**)this_);
        if (freeFlag > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

extern u8 lbl_80529DEC[];
extern u8 lbl_80466368[];
extern const char* lbl_804A0790[6][3];
extern "C" void fn_8016FDE0(void);
extern "C" void __construct_array(void*, void*, void*, u32, u32);
extern "C" void* __nw__FUlP7JKRHeapi(u32, JKRHeap*, s32);
extern "C" void* __nw__FUl(u32);
extern "C" void __ct__14WaveControllerFlll(void*, s32, s32, s32);
extern "C" void storeTIMG__10JUTTextureFPC7ResTIMGUc(char* self, const void* timg, u8 palette);

#pragma push
#pragma opt_propagation off
extern const char lbl_8053DA04[8];
extern "C" void* fn_8016F0BC(u8* self, JKRHeap* heap) {
    JKRArchive* arc;
    u8* tex;
    JUTTexture* optionalTex;
    void* res;
    u32 strs = (u32)lbl_80466368;
    __construct_array(self + 0x140, (void*)fn_8016FDE0, 0, 0x1c, 4);
    *(JKRSolidHeap**)self = JKRSolidHeap::create(0xffffffff, heap, false);
    (*(JKRHeap**)self)->becomeCurrentHeap();
    u8* tbl = lbl_80529DEC;
    J3DModel** model=(J3DModel**)(self+4);
    J3DAnmTextureSRTKey** animation=(J3DAnmTextureSRTKey**)(self+8);
    JKRArchive* first=*(JKRArchive**)(tbl+0x14);
    fn_8016A3BC(first, (const char*)(strs + 0xb4), (const char*)(strs + 0xc0), 0, 0, 0, 0x240000, *(JKRHeap**)self, model, animation, 0, 0, 0);
    fn_8016A3BC(*(JKRArchive**)(tbl + 0x14), (const char*)(strs + 0xcc), (const char*)(strs + 0xdc), 0, 0, 0, 0x240000, *(JKRHeap**)self, (J3DModel**)(self + 0xc), (J3DAnmTextureSRTKey**)(self + 0x10), 0, 0, 0);
    fn_8016A3BC(*(JKRArchive**)(tbl + 0x14), (const char*)(strs + 0xec), (const char*)(strs + 0xfc), 0, 0, 0, 0x240000, *(JKRHeap**)self, (J3DModel**)(self + 0x14), (J3DAnmTextureSRTKey**)(self + 0x18), 0, 0, 0);
    fn_8016A3BC(*(JKRArchive**)(tbl + 0x14), (const char*)(strs + 0x10c), (const char*)(strs + 0x118), 0, (const char*)(strs + 0x124), 0, 0x240000, *(JKRHeap**)self, (J3DModel**)(self + 0x1c), (J3DAnmTextureSRTKey**)(self + 0x20), 0, (J3DAnmTevRegKey**)(self + 0x24), 0);
    fn_8016A3BC(*(JKRArchive**)(tbl + 0x14), (const char*)(strs + 0x130), (const char*)(strs + 0x144), 0, (const char*)(strs + 0x158), 0, 0x11240000, *(JKRHeap**)self, (J3DModel**)(self + 0x28), (J3DAnmTextureSRTKey**)(self + 0x2c), 0, (J3DAnmTevRegKey**)(self + 0x30), 0);
    fn_8016A3BC(*(JKRArchive**)(tbl + 0x14), (const char*)(strs + 0x16c), (const char*)(strs + 0x17c), 0, (const char*)(strs + 0x18c), 0, 0x11240000, *(JKRHeap**)self, (J3DModel**)(self + 0x90), (J3DAnmTextureSRTKey**)(self + 0x94), 0, (J3DAnmTevRegKey**)(self + 0x98), 0);
    fn_8016A3BC(*(JKRArchive**)(tbl + 0x14), (const char*)(strs + 0x19c), (const char*)(strs + 0x1b4), 0, (const char*)(strs + 0x1cc), 0, 0x11240000, *(JKRHeap**)self, (J3DModel**)(self + 0x9c), (J3DAnmTextureSRTKey**)(self + 0xa0), 0, (J3DAnmTevRegKey**)(self + 0xa4), 0);
    fn_8016A3BC(*(JKRArchive**)(tbl + 0x14), (const char*)(strs + 0x1e4), (const char*)(strs + 0x1f8), 0, (const char*)(strs + 0x20c), 0, 0x11240000, *(JKRHeap**)self, (J3DModel**)(self + 0xa8), (J3DAnmTextureSRTKey**)(self + 0xac), 0, (J3DAnmTevRegKey**)(self + 0xb0), 0);
    fn_8016A3BC(*(JKRArchive**)(tbl + 0x14), (const char*)(strs + 0x220), (const char*)(strs + 0x238), 0, (const char*)(strs + 0x250), 0, 0x11240000, *(JKRHeap**)self, (J3DModel**)(self + 0xb4), (J3DAnmTextureSRTKey**)(self + 0xb8), 0, (J3DAnmTevRegKey**)(self + 0xbc), 0);
    fn_8016A3BC(*(JKRArchive**)(tbl + 0x14), (const char*)(strs + 0x268), (const char*)(strs + 0x278), 0, 0, 0, 0x1240000, *(JKRHeap**)self, (J3DModel**)(self + 0x34), (J3DAnmTextureSRTKey**)(self + 0x38), 0, 0, 0);
    u8* tbl2 = lbl_80529DEC;
    model=(J3DModel**)(self+0xec);
    first=*(JKRArchive**)(tbl2+0x10);
    fn_8016A3BC(first, (const char*)(strs + 0x288), 0, 0, 0, 0, 0x220000, *(JKRHeap**)self, model, 0, 0, 0, 0);
    *(void**)(self + 0xf0) = 0;
    if (*(void**)(self + 0xec) == 0) {
        fn_8016A3BC(*(JKRArchive**)(tbl2 + 0x10), (const char*)(strs + 0x294), 0, 0, 0, 0, 0x220000, *(JKRHeap**)self, (J3DModel**)(self + 0xec), 0, 0, 0, 0);
    }
    if (*(void**)(self + 0xec) == 0) {
        fn_8016A3BC(*(JKRArchive**)(tbl2 + 0x10), (const char*)(strs + 0x2a0), (const char*)(strs + 0x2ac), 0, 0, 0, 0x220000, *(JKRHeap**)self, (J3DModel**)(self + 0xec), (J3DAnmTextureSRTKey**)(self + 0xf0), 0, 0, 0);
    }
    if (*(void**)(self + 0xec) == 0) {
        fn_8016A3BC(*(JKRArchive**)(tbl2 + 0x10), (const char*)(strs + 0x2b8), 0, 0, 0, 0, 0x220000, *(JKRHeap**)self, (J3DModel**)(self + 0xec), 0, 0, 0, 0);
    }
    if (*(void**)(self + 0xec) == 0) {
        fn_8016A3BC(*(JKRArchive**)(tbl2 + 0x10), (const char*)(strs + 0x2c4), 0, 0, 0, 0, 0x220000, *(JKRHeap**)self, (J3DModel**)(self + 0xec), 0, 0, 0, 0);
    }
    {
        u8* p = self;
        const char* (*ent)[3]=lbl_804A0790;
        for (s32 i = 0; i < 6; i++) {
            fn_8016A3BC(*(JKRArchive**)(tbl2 + 0x10), (*ent)[0], (*ent)[1], 0, (*ent)[2], 0, 0x10240000, *(JKRHeap**)self, (J3DModel**)(p + 0x3c), (J3DAnmTextureSRTKey**)(p + 0x54), 0, (J3DAnmTevRegKey**)(p + 0x6c), 0);
            p += 4;
            ++ent;
        }
    }
    fn_8016A3BC(*(JKRArchive**)(tbl2 + 0x10), (const char*)(strs + 0x2d0), (const char*)(strs + 0x2e4), 0, (const char*)(strs + 0x2f8), 0, 0x11240000, *(JKRHeap**)self, (J3DModel**)(self + 0x84), (J3DAnmTextureSRTKey**)(self + 0x88), 0, (J3DAnmTevRegKey**)(self + 0x8c), 0);
    fn_8016A3BC(*(JKRArchive**)(tbl2 + 0x10), (const char*)(strs + 0x30c), (const char*)(strs + 0x320), 0, (const char*)(strs + 0x334), 0, 0x240000, *(JKRHeap**)self, (J3DModel**)(self + 0xc0), (J3DAnmTextureSRTKey**)(self + 0xc4), 0, (J3DAnmTevRegKey**)(self + 0xc8), 0);
    fn_8016A3BC(*(JKRArchive**)(tbl2 + 0x10), (const char*)(strs + 0x348), (const char*)(strs + 0x358), 0, 0, 0, 0x240000, *(JKRHeap**)self, (J3DModel**)(self + 0xcc), (J3DAnmTextureSRTKey**)(self + 0xd0), 0, 0, 0);
    fn_8016A3BC(*(JKRArchive**)(tbl2 + 0x10), (const char*)(strs + 0x368), (const char*)(strs + 0x378), 0, (const char*)(strs + 0x388), 0, 0x11240000, *(JKRHeap**)self, (J3DModel**)(self + 0xd4), (J3DAnmTextureSRTKey**)(self + 0xd8), 0, (J3DAnmTevRegKey**)(self + 0xdc), 0);
    fn_8016A3BC(*(JKRArchive**)(tbl + 0x14), (const char*)(strs + 0x398), (const char*)(strs + 0x3a8), 0, (const char*)(strs + 0x3b8), 0, 0x240000, *(JKRHeap**)self, (J3DModel**)(self + 0xe0), (J3DAnmTextureSRTKey**)(self + 0xe4), 0, (J3DAnmTevRegKey**)(self + 0xe8), 0);
    ((JKRSolidHeap*)*(void**)self)->adjustSize();
    heap->becomeCurrentHeap();
    {
        tex = (u8*)__nw__FUlP7JKRHeapi(0x40, heap, 0);
        if (tex) {
            res = ((JKRArchive*)*(void**)(lbl_8053AAF8 + 0xa4))->getResource(0x3f3f3f3f, (const char*)(strs + 0x3c8));
            *(void**)(tex + 0x28) = 0;
            storeTIMG__10JUTTextureFPC7ResTIMGUc((char*)tex, res, 0);
            tex[0x3b] &= 2;
        }
        *(u8**)(self + 0xf4) = tex;
    }
    {
        tex = (u8*)__nw__FUlP7JKRHeapi(0x40, heap, 0);
        if (tex) {
            res = ((JKRArchive*)*(void**)(lbl_8053AAF8 + 0xa4))->getResource(0x3f3f3f3f, (const char*)(strs + 0x3d8));
            *(void**)(tex + 0x28) = 0;
            storeTIMG__10JUTTextureFPC7ResTIMGUc((char*)tex, res, 0);
            tex[0x3b] &= 2;
        }
        *(u8**)(self + 0xf8) = tex;
    }
    {
        tex = (u8*)__nw__FUlP7JKRHeapi(0x40, heap, 0);
        if (tex) {
            res = ((JKRArchive*)*(void**)(lbl_8053AAF8 + 0xa4))->getResource(0x3f3f3f3f, (const char*)(strs + 0x3e4));
            *(void**)(tex + 0x28) = 0;
            storeTIMG__10JUTTextureFPC7ResTIMGUc((char*)tex, res, 0);
            tex[0x3b] &= 2;
        }
        *(u8**)(self + 0xfc) = tex;
    }
    {
        tex = (u8*)__nw__FUlP7JKRHeapi(0x40, heap, 0);
        if (tex) {
            res = ((JKRArchive*)*(void**)(lbl_8053AAF8 + 0xa4))->getResource(0x3f3f3f3f, (const char*)(strs + 0x3f4));
            *(void**)(tex + 0x28) = 0;
            storeTIMG__10JUTTextureFPC7ResTIMGUc((char*)tex, res, 0);
            tex[0x3b] &= 2;
        }
        *(u8**)(self + 0x100) = tex;
    }
    {
        arc = *(JKRArchive**)(tbl2 + 0x10);
        optionalTex = 0;
        if (arc && arc->getResource(0x54494d47, (const char*)(strs + 0x40c))) {
            optionalTex = (JUTTexture*)__nw__FUlP7JKRHeapi(0x40, heap, 0);
            if (optionalTex) {
                res = arc->getResource(0x54494d47, (const char*)(strs + 0x40c));
                optionalTex->mEmbPalette = 0;
                storeTIMG__10JUTTextureFPC7ResTIMGUc((char*)optionalTex, res, 0);
                optionalTex->mFlags &= 2;
            }
        }
        *(JUTTexture**)(self+0x104) = optionalTex;
    }
    {
        arc = *(JKRArchive**)(tbl2 + 0x10);
        optionalTex = 0;
        if (arc && arc->getResource(0x54494d47, (const char*)(strs + 0x418))) {
            optionalTex = (JUTTexture*)__nw__FUlP7JKRHeapi(0x40, heap, 0);
            if (optionalTex) {
                res = arc->getResource(0x54494d47, (const char*)(strs + 0x418));
                optionalTex->mEmbPalette = 0;
                storeTIMG__10JUTTextureFPC7ResTIMGUc((char*)optionalTex, res, 0);
                optionalTex->mFlags &= 2;
            }
        }
        *(JUTTexture**)(self+0x108) = optionalTex;
    }
    {
        arc = *(JKRArchive**)(tbl2 + 0x10);
        optionalTex = 0;
        if (arc && arc->getResource(0x54494d47, (const char*)(strs + 0x424))) {
            optionalTex = (JUTTexture*)__nw__FUlP7JKRHeapi(0x40, heap, 0);
            if (optionalTex) {
                res = arc->getResource(0x54494d47, (const char*)(strs + 0x424));
                optionalTex->mEmbPalette = 0;
                storeTIMG__10JUTTextureFPC7ResTIMGUc((char*)optionalTex, res, 0);
                optionalTex->mFlags &= 2;
            }
        }
        *(JUTTexture**)(self+0x10c) = optionalTex;
    }
    {
        arc = *(JKRArchive**)(tbl2 + 0x10);
        optionalTex = 0;
        if (arc && arc->getResource(0x54494d47, (const char*)(strs + 0x434))) {
            optionalTex = (JUTTexture*)__nw__FUlP7JKRHeapi(0x40, heap, 0);
            if (optionalTex) {
                res = arc->getResource(0x54494d47, (const char*)(strs + 0x434));
                optionalTex->mEmbPalette = 0;
                storeTIMG__10JUTTextureFPC7ResTIMGUc((char*)optionalTex, res, 0);
                optionalTex->mFlags &= 2;
            }
        }
        *(JUTTexture**)(self+0x110) = optionalTex;
    }
    {
        arc = *(JKRArchive**)(tbl2 + 0x10);
        optionalTex = 0;
        if (arc && arc->getResource(0x54494d47, lbl_8053DA04)) {
            optionalTex = (JUTTexture*)__nw__FUlP7JKRHeapi(0x40, heap, 0);
            if (optionalTex) {
                res = arc->getResource(0x54494d47, lbl_8053DA04);
                optionalTex->mEmbPalette = 0;
                storeTIMG__10JUTTextureFPC7ResTIMGUc((char*)optionalTex, res, 0);
                optionalTex->mFlags &= 2;
            }
        }
        *(JUTTexture**)(self+0x114) = optionalTex;
    }
    {
        arc = *(JKRArchive**)(tbl2 + 0x10);
        optionalTex = 0;
        if (arc && arc->getResource(0x54494d47, (const char*)(strs + 0x440))) {
            optionalTex = (JUTTexture*)__nw__FUlP7JKRHeapi(0x40, heap, 0);
            if (optionalTex) {
                res = arc->getResource(0x54494d47, (const char*)(strs + 0x440));
                optionalTex->mEmbPalette = 0;
                storeTIMG__10JUTTextureFPC7ResTIMGUc((char*)optionalTex, res, 0);
                optionalTex->mFlags &= 2;
            }
        }
        *(JUTTexture**)(self+0x118) = optionalTex;
    }
    {
        arc = *(JKRArchive**)(tbl2 + 0x10);
        optionalTex = 0;
        if (arc && arc->getResource(0x54494d47, (const char*)(strs + 0x450))) {
            optionalTex = (JUTTexture*)__nw__FUlP7JKRHeapi(0x40, heap, 0);
            if (optionalTex) {
                res = arc->getResource(0x54494d47, (const char*)(strs + 0x450));
                optionalTex->mEmbPalette = 0;
                storeTIMG__10JUTTextureFPC7ResTIMGUc((char*)optionalTex, res, 0);
                optionalTex->mFlags &= 2;
            }
        }
        *(JUTTexture**)(self+0x11c) = optionalTex;
    }
    {
        arc = *(JKRArchive**)(tbl2 + 0x10);
        optionalTex = 0;
        if (arc && arc->getResource(0x54494d47, (const char*)(strs + 0x460))) {
            optionalTex = (JUTTexture*)__nw__FUlP7JKRHeapi(0x40, heap, 0);
            if (optionalTex) {
                res = arc->getResource(0x54494d47, (const char*)(strs + 0x460));
                optionalTex->mEmbPalette = 0;
                storeTIMG__10JUTTextureFPC7ResTIMGUc((char*)optionalTex, res, 0);
                optionalTex->mFlags &= 2;
            }
        }
        *(JUTTexture**)(self+0x120) = optionalTex;
    }
    {
        s32 i = 0;
        u8* p = self;
        do {
            void* const w = __nw__FUl(0x5c);
            if (w) {
                __ct__14WaveControllerFlll(w, 0, 0, 8);
            }
            i++;
            *(void**)(p + 0x158) = w;
            p += 0x1c;
        } while (i < 4);
    }
    return self;
}
#pragma pop

extern "C" void fn_8016FDE0(void) {
}

void __sinit_tu_8016A2B4_cpp(void) {}

