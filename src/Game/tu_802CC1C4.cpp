#include "Game/RegionalOffsets.h"
#include "JSystem/JAudio/JASFakeMatchFSA.h"
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JGeometry/Box.h"
#define GAME_ACTOR_USE_SDK_VEC
#include "Game/Actor.h"
#include "JSystem/JKernel/JKRFileLoader.h"
#include "JSystem/JParticle/JPAEmitter.h"


struct GXColor_CC {
    unsigned char r, g, b, a;
    GXColor_CC(unsigned char r_, unsigned char g_, unsigned char b_, unsigned char a_) : r(r_), g(g_), b(b_), a(a_) {}
};

extern "C" char lbl_804A9020[];
extern "C" void ReleaseEmitter(void*);
extern "C" void __dt__5ActorFv(void*, int);
extern "C" char* gGraphicsMgr;
extern "C" void* lbl_8053AC98;
extern "C" void Map_SetTileAndSetFlagAtPosition(void* mgr, void* pos, int player, unsigned long room, int id);
extern "C" unsigned long SpawnParticleEffect(unsigned long id, void* pos, unsigned long seId, int a, int b, int c, int d, int e, float f);
extern "C" char* GetAreaManager(void);

struct Vec3CC {
    float x;
    float y;
    float z;
};
extern "C" void LightRenderer_DrawShadow(void*, unsigned long, void*, GXColor_CC, float);
extern "C" void fn_802CC1C4(void* this_) {
    unsigned long id = *(unsigned long*)((char*)this_ + 0x4);
    GXColor_CC c(0, 0, 0, 0x80);
    LightRenderer_DrawShadow(*(void**)(gGraphicsMgr + 0x2c), id, (char*)this_ + 0xc, c, 70.0f);
}

extern "C" unsigned long fn_8023BA68(float* box, unsigned long room, float* pos, int a);
extern "C" void Map_SetTileAndClearFlagAtPosition(void* mgr, void* pos, int player, unsigned long room, int id);
extern "C" unsigned char fn_801F2DB4(void* this_, unsigned long a, unsigned long b, int c);
extern "C" void Actor_PlaySound(void* this_, unsigned long a, int b);
extern "C" void fn_802D790C(unsigned long a, int b);
extern "C" void LoadBgCharData(void* a, unsigned long b, unsigned long c, int d, unsigned long e, int f);
extern "C" char* gGameContext;
extern "C" char lbl_8046D908[];
extern "C" const f32 lbl_80540DD4;
static inline JGeometry::TVec2<f32> ccPosition(const Actor* actor) {
    return JGeometry::TVec2<f32>(8.0f + actor->field_0C.x, 8.0f + actor->field_0C.y);
}

static inline unsigned long ccEffect(char* p, unsigned long id) {
    JGeometry::TVec3<f32> pos(8.0f + *(f32*)(p + 0xc), 8.0f + *(f32*)(p + 0x10), *(f32*)(p + 0x14));
    return SpawnParticleEffect(*(unsigned long*)(p + 4), &pos, id, 1, 0, 0, 0, 1, 1.0f);
}
static inline void ccStop(JPABaseEmitter*& emitter) {
    if (emitter) {
        emitter->becomeInvalidEmitter();
        emitter = 0;
    }
}
extern "C" void fn_802CC21C(char* p) {
    JGeometry::TVec2<f32> pos(8.0f + *(f32*)(p + 0xc), 8.0f + *(f32*)(p + 0x10));
    JGeometry::TBox2<f32> box = *(JGeometry::TBox2<f32>*)(p + 0x60);
    box.addPos(pos);
    int player = fn_8023BA68((f32*)&box, *(unsigned long*)(p + 4), (f32*)&pos, 1);
    *(unsigned long*)(p + 0xd8) = 0;
    switch (*(int*)(p + 0x240)) {
    case 0:
        if (player >= 0 || fn_801F2DB4(p, 0x48424d42, 0x4e554c4c, 0)) {
            Map_SetTileAndSetFlagAtPosition(lbl_8053AC98, p + 0xc, player, *(unsigned long*)(p + 4), 0xaf);
            {
                void* resource = (*(JKRFileLoader**)(gGameContext + GAME_UI_ARCHIVE))->getResource(0x53434820, lbl_8046D908);
                LoadBgCharData(*(void**)(gGraphicsMgr + 0x20), (unsigned long)resource, 704, 0, 0x5c0, 0x40);
            }
            {
                void* resource = (*(JKRFileLoader**)(gGameContext + GAME_UI_ARCHIVE))->getResource(0x53434820, lbl_8046D908);
                LoadBgCharData(*(void**)(gGraphicsMgr + 0x20), (unsigned long)resource, 768, 0, 0x7c0, 0x40);
            }
            *(int*)(p + 0x240) = 1;
            Actor_PlaySound(p, 0x30051, 0);
            *(int*)(p + 0x244) = 60;
            fn_802D790C((unsigned long)GetAreaManager(), 0);
            ccEffect(p, 0x42a);
            *(unsigned long*)(p + 0x230) = ccEffect(p, 0x426);
            *(unsigned long*)(p + 0x234) = ccEffect(p, 0x427);
            ccStop(*(JPABaseEmitter**)(p + 0x238));
            ccStop(*(JPABaseEmitter**)(p + 0x23c));
        } else {
            if ((u8)GetAreaManager()[0x171] != 0) break;
            Map_SetTileAndSetFlagAtPosition(lbl_8053AC98, p + 0xc, player, *(unsigned long*)(p + 4), 0xaf);
            *(unsigned long*)(p + 0x230) = ccEffect(p, 0x426);
            *(unsigned long*)(p + 0x234) = ccEffect(p, 0x427);
            ccStop(*(JPABaseEmitter**)(p + 0x238));
            ccStop(*(JPABaseEmitter**)(p + 0x23c));
            *(int*)(p + 0x240) = 2;
        }
        break;
    case 1:
        if (*(int*)(p + 0x244) == 0) *(int*)(p + 0x240) = 2;
        else *(int*)(p + 0x244) -= 1;
        break;
    case 2:
        if (player >= 0 || fn_801F2DB4(p, 0x48424d42, 0x4e554c4c, 0)) {
            Map_SetTileAndClearFlagAtPosition(lbl_8053AC98, p + 0xc, player, *(unsigned long*)(p + 4), 0xae);
            {
                void* resource = (*(JKRFileLoader**)(gGameContext + GAME_UI_ARCHIVE))->getResource(0x53434820, lbl_8046D908);
                LoadBgCharData(*(void**)(gGraphicsMgr + 0x20), (unsigned long)resource, 576, 0, 0x5c0, 0x40);
            }
            {
                void* resource = (*(JKRFileLoader**)(gGameContext + GAME_UI_ARCHIVE))->getResource(0x53434820, lbl_8046D908);
                LoadBgCharData(*(void**)(gGraphicsMgr + 0x20), (unsigned long)resource, 640, 0, 0x7c0, 0x40);
            }
            *(int*)(p + 0x240) = 3;
            Actor_PlaySound(p, 0x30051, 0);
            fn_802D790C((unsigned long)GetAreaManager(), 1);
            ccEffect(p, 0x42c);
            *(unsigned long*)(p + 0x238) = ccEffect(p, 0x42d);
            *(unsigned long*)(p + 0x23c) = ccEffect(p, 0x42e);
            ccStop(*(JPABaseEmitter**)(p + 0x230));
            ccStop(*(JPABaseEmitter**)(p + 0x234));
            *(int*)(p + 0x244) = 60;
        } else {
            if ((u8)GetAreaManager()[0x171] != 1) break;
            Map_SetTileAndClearFlagAtPosition(lbl_8053AC98, p + 0xc, player, *(unsigned long*)(p + 4), 0xae);
            *(unsigned long*)(p + 0x238) = ccEffect(p, 0x42d);
            *(unsigned long*)(p + 0x23c) = ccEffect(p, 0x42e);
            ccStop(*(JPABaseEmitter**)(p + 0x230));
            ccStop(*(JPABaseEmitter**)(p + 0x234));
            *(int*)(p + 0x240) = 0;
        }
        break;
    case 3:
        if (*(int*)(p + 0x244) == 0) *(int*)(p + 0x240) = 0;
        else *(int*)(p + 0x244) -= 1;
        break;
    default:
        *(u8*)(p + 0x11c) = 0;
        break;
    }
}

extern "C" void* fn_802CCA10(void* this_, short freeFlag) {
    if (this_ != 0) {
        char* p = (char*)this_;
        *(void**)p = lbl_804A9020;
        if (*(void**)(p + 0x230) != 0) {
            ReleaseEmitter(*(void**)(p + 0x230));
        }
        if (*(void**)(p + 0x234) != 0) {
            ReleaseEmitter(*(void**)(p + 0x234));
        }
        if (*(void**)(p + 0x238) != 0) {
            ReleaseEmitter(*(void**)(p + 0x238));
        }
        if (*(void**)(p + 0x23c) != 0) {
            ReleaseEmitter(*(void**)(p + 0x23c));
        }
        __dt__5ActorFv(this_, 0);
        if (freeFlag > 0) {
            operator delete(this_);
        }
    }
    return this_;
}

extern "C" const f32 lbl_80540DDC;
extern "C" const f32 lbl_80540DD4;
extern "C" const f32 lbl_80540DD8;
extern "C" void fn_802CCAB4(void* this_) {
    struct V : Vec3CC {
        V(f32 ax, f32 ay, f32 az) { x = ax; y = ay; z = az; }
        static unsigned long spawn(char* p, u32 kind) {
            f32 x = *(float*)(p + 0xc);
            f32 y = *(float*)(p + 0x10);
            f32 k = lbl_80540DD4;
            V v(k + x, k + y, *(float*)(p + 0x14));
            return SpawnParticleEffect(*(unsigned long*)(p + 4), &v, kind, 1, 0, 0, 0, 1, lbl_80540DD8);
        }
    };
    char* p = (char*)this_;
    *(unsigned long*)(p + 0x230) = 0;
    *(unsigned long*)(p + 0x234) = 0;
    *(unsigned long*)(p + 0x238) = 0;
    *(unsigned long*)(p + 0x23c) = 0;
    *(float*)(p + 0x60) = lbl_80540DDC;
    *(float*)(p + 0x64) = lbl_80540DDC;
    *(float*)(p + 0x68) = lbl_80540DD4;
    *(float*)(p + 0x6c) = lbl_80540DD4;
    char* iVar2 = GetAreaManager();
    if (*(unsigned char*)(iVar2 + 0x171) == 0) {
        Map_SetTileAndSetFlagAtPosition(lbl_8053AC98, p + 0xc, 0, *(unsigned long*)(p + 4), 0xaf);
        *(unsigned long*)(p + 0x240) = 2;
        *(unsigned long*)(p + 0x230) = V::spawn(p, 0x426);
        *(unsigned long*)(p + 0x234) = V::spawn(p, 0x427);
    } else {
        *(unsigned long*)(p + 0x240) = 0;
        *(unsigned long*)(p + 0x238) = V::spawn(p, 0x42d);
        *(unsigned long*)(p + 0x23c) = V::spawn(p, 0x42e);
    }
    *(unsigned long*)(p + 0x244) = 0xf;
}

void __sinit_tu_802CC1C4_cpp(void) {}

