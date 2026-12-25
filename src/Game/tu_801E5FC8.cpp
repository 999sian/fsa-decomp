#include "types.h"
#define GAME_ACTOR_USE_SDK_VEC
#include "Game/Actor.h"
#include "Game/SinitPoolChain.h"
#include "JSystem/JGeometry/Vec.h"

struct ActorE62 { u8 pad0[4]; u32 f4; u8 fC[4]; };
extern "C" void ReleaseEmitter(void* handle);
extern "C" void* SpawnParticleEffect(s32 id, void* pos, f32 scale, u16 kind, s32 a, s32 b, void* c, void* d, u8 e);
extern "C" void fn_801CB71C(void* a, void* b, u32 c, u32 d);
extern "C" const f32 lbl_8053F5AC;
extern "C" u32 fn_801DA938(void* p);
extern "C" void* fn_804032E8(u32 id, u32 v);
extern "C" u8 fn_801DA904(void* p);
extern "C" void LinkMgr_Get();
extern "C" u8 fn_801DAD2C();
extern "C" void Actor_DrawTexture(void* a, void* p, u8* buf, s32 id, f32 x, f32 y, f32 z);
extern "C" const f32 lbl_8053F5A0;
extern "C" f32 lbl_8053F5A4;
extern "C" const f32 lbl_8053F5A8;

struct LimtDrawParam {
    LimtDrawParam() : m40(-1), m44(-1) {
        for (u8 i = 0; i < 16; i++) {
            mIdx[i] = i;
        }
    }
    void reset() {
        m40 = -1;
        m44 = 0;
        mMtx = 0;
        m4C = 0;
        m4D = 0;
        m4E = 0;
        m4F = 1;
        m50 = 1;
        m51 = 0;
        m52 = 0;
        m53 = 0;
        m54 = 0;
        m55 = 0;
        m56 = 1;
        m58 = 3;
        m5C = 1;
        m5D = 0;
        m5E = 0;
        m60 = -1;
        m64 = 0;
        m68 = 2;
    }
    u8 mIdx[16];
    s32 m40;
    s32 m44;
    f32 (*mMtx)[4];
    u8 m4C, m4D, m4E, m4F, m50, m51, m52, m53, m54, m55, m56;
    s32 m58;
    u8 m5C, m5D, m5E;
    s32 m60;
    s32 m64;
    s32 m68;
};
extern "C" void fn_801E5FC8(u8* this_) {
    void* p = fn_804032E8(0x49434542, fn_801DA938(this_ + 0x2a8));
    if (p != 0) {
        LimtDrawParam prm;
        prm.reset();
        if ((*(u32*)(this_ + 0x230) & 0x2000) != 0 && fn_801DA904(this_ + 0x2a8)) {
            f32 mtx[3][4];
            f32 zero = lbl_8053F5A0;
            mtx[0][3] = zero;
            mtx[1][3] = zero;
            mtx[2][3] = zero;
            f32 vy = *(f32*)&lbl_8053F5A8;
            f32 vz = *(f32*)&lbl_8053F5A8;
            f32 vx = *(f32*)&lbl_8053F5A4;
            mtx[0][0] = vx;
            mtx[0][1] = zero;
            mtx[0][2] = zero;
            mtx[1][0] = zero;
            mtx[1][1] = vy;
            mtx[1][2] = zero;
            mtx[2][0] = zero;
            mtx[2][1] = zero;
            mtx[2][2] = vz;
            prm.mMtx = mtx;
        }
        LinkMgr_Get();
        u8 r = fn_801DAD2C();
        ((u8*)&prm.m44)[0] += r;
        ((u8*)&prm.m44)[1] += r;
        ((u8*)&prm.m44)[2] += r;
        f32 x = lbl_8053F5A0;
        f32 y = *(s32*)(this_ + 0x248) < 8 ? x : lbl_8053F5AC;
        Actor_DrawTexture(this_, p, prm.mIdx, -1, x, y, *(f32*)&lbl_8053F5A0);
    }
}

extern "C" void fn_801E61C4(char* this_) {
    f32 v[3];
    f32 y = lbl_8053F5AC + *(f32*)(this_ + 0x10);
    f32 z = *(f32*)(this_ + 0x14);
    v[0] = *(f32*)(this_ + 0xc);
    v[1] = y;
    v[2] = z;
    fn_801CB71C(this_ + 0x2c8, v, 0, 0);
    fn_801CB71C(this_ + 0x2cc, v, 0, 0);
}

extern "C" void fn_801E6234(char* this_) {
    f32 v[3];
    f32 k = lbl_8053F5AC;
    f32 w = *(f32*)(this_ + 0x10);
    f32 y = k + w;
    f32 z = *(f32*)(this_ + 0x14);
    f32 x = *(f32*)(this_ + 0xc);
    v[0] = x;
    v[1] = y;
    v[2] = z;
    *(void**)(this_ + 0x2c8) = SpawnParticleEffect(*(u32*)(this_ + 4), v, 1.0f, 0x25c, 0, 0, 0, 0, 1);
    *(void**)(this_ + 0x2cc) = SpawnParticleEffect(*(u32*)(this_ + 4), v, 1.0f, 0x25d, 0, 0, 0, 0, 1);
}

extern "C" void fn_801E62D4(const Actor* this_) {
    SpawnParticleEffect(this_->field_04, (void*)&this_->field_0C, lbl_8053F5A8, 0x259, 0, 0, 0, 0, 1);
}
extern "C" void fn_801E631C(const Actor* this_) {
    SpawnParticleEffect(this_->field_04, (void*)&this_->field_0C, lbl_8053F5A8, 0x25a, 0, 0, 0, 0, 1);
    SpawnParticleEffect(this_->field_04, (void*)&this_->field_0C, lbl_8053F5A8, 0x25b, 0, 0, 0, 0, 1);
}

extern "C" void fn_801E6394(char* this_) {
    ReleaseEmitter(*(void**)(this_ + 0x2c0));
    ReleaseEmitter(*(void**)(this_ + 0x2c4));
    *(u32*)(this_ + 0x2c0) = 0;
    *(u32*)(this_ + 0x2c4) = 0;
}

extern "C" void fn_801E63D8(char* this_) {
    *(void**)(this_ + 0x2c0) = SpawnParticleEffect(*(u32*)(this_ + 4), this_ + 0xc, 1.0f, 0x25e, 0, 0, 0, 0, 1);
    *(void**)(this_ + 0x2c4) = SpawnParticleEffect(*(u32*)(this_ + 4), this_ + 0xc, 1.0f, 0x25f, 0, 0, 0, 0, 1);
}

void __sinit_tu_801E5FC8_cpp(void) {
}

