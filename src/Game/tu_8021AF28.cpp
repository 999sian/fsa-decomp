#include "types.h"
#include "Game/ItemBase.h"
#include "Game/Actor.h"
#include "JSystem/JAudio/JASFakeMatchFSA.h"


extern "C" void* GetParticleSystem(void);
extern "C" void* SpawnParticleEffect(void* a, void* pos, u32 id, u32 b, s32 c, u32 d, u32 e, u32 f, f32 scale);
extern "C" void fn_801CB71C(void** pe, void* pos, u32 a, u32 b);
extern "C" void fn_801CB7A0(void* obj);
extern "C" bool fn_80219E04(void* thisObj);
extern "C" void forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(void* mgr, void* emitter);
extern const f32 lbl_8053FCD4;
extern "C" const f32 lbl_8053FCC8;
struct Tu8021AF28Actor : public Actor {
    /* 0x230 */ u32 flags;
    u8 pad234[0x280 - 0x234];
    /* 0x280 */ u32 frame;
};
static inline s32 getDrawLayer(void* obj, s32 layer) {
    if (fn_80219E04(obj)) {
        layer = -6;
    }
    return layer;
}
extern "C" void fn_8021B1AC(void* this_);
extern "C" void fn_8021AFB8(const Tu8021AF28Actor* this_);
extern "C" void Actor_DrawSprite(void* this_, void* table, u32 id, void* data, f32 f1, f32 f2, s32 mode);
extern "C" void Actor_DrawShadow(void* obj, void* pos, void* rec, u32 mask, void* tbl, u32 c, u32 d);
extern u8 lbl_8046A660[];
extern "C" void fn_8021AF28(void* this_) {
    char* p = (char*)this_;
    *(f32*)(p + 0x10) += lbl_8053FCC8;
    if (fn_80219E04(this_)) {
        fn_8021B1AC(this_);
    } else {
        s32 s = *(s32*)(p + 0x248);
        switch (s) {
        case 4:
        case 5:
        case 11:
        case 12:
            fn_8021AFB8((const Tu8021AF28Actor*)this_);
            break;
        }
    }
    *(f32*)(p + 0x10) -= lbl_8053FCC8;
}

extern "C" f32 lbl_8053FCCC;
extern "C" f32 lbl_8053FCD0;
extern "C" void fn_8021AFB8(const Tu8021AF28Actor* this_) {
    DrawRec rec;
    f32 m[3][4];
    rec.b1f = 0;
    rec.b1d = getDrawLayer((void*)this_, 0);
    if (this_->flags & 0x2000) {
        m[0][3] = 0.0f;
        m[1][3] = 0.0f;
        m[2][3] = 0.0f;
        m[0][0] = -1.0f;
        m[0][1] = 0.0f;
        m[0][2] = 0.0f;
        m[1][0] = 0.0f;
        m[1][1] = 1.0f;
        m[1][2] = 0.0f;
        m[2][0] = 0.0f;
        m[2][1] = 0.0f;
        m[2][2] = 1.0f;
        rec.w18 = m;
    }
    Actor_DrawSprite((void*)this_, lbl_8046A660, this_->frame + 0x25c, &rec, 1.0f, 1.0f, -1);
    ((u8*)&rec)[0x13] = 200;
    rec.b1d = 0;
    u32 id = this_->frame + 0x25c;
    if (this_->field_138 == 0) {
        Actor_DrawShadow((void*)this_->field_04, (void*)&this_->field_0C, &rec, 0x407, lbl_8046A660, id, 0);
    }
}

extern "C" f32 lbl_8053FCD8;
extern "C" f32 lbl_8053FCDC;
struct JMathSinCos { f32 sin; f32 cos; };
extern "C" const JMathSinCos sincosTable___5JMath[];
extern "C" void fn_8021B1AC(void* actor) { // Draw the two enemy sprite layers and their shadows, rotating the upper layer around Y.
    char* enemy = (char*)actor;
    DrawRec draw;
    f32 rotation[3][4];
    draw.b1f = 0;
    draw.mSubLayer = getDrawLayer(actor, 0);
    Actor_DrawSprite(actor, lbl_8046A660, 0x279, &draw, 1.0f, 1.0f, -1);
    ((u8*)&draw)[0x13] = 200;
    draw.mSubLayer = 0;
    if (*(u32*)(enemy + 0x138) == 0) {
        Actor_DrawShadow(*(void**)(enemy + 4), enemy + 0xc, &draw, 0x407, lbl_8046A660, 0x279, 0);
    }
    draw.reset();
    draw.b1f = 0;
    draw.mSubLayer = getDrawLayer(actor, 0) + 1;
    rotation[0][3] = 0.0f;
    rotation[1][3] = 0.0f;
    rotation[2][3] = 0.0f;
    f32 cosine;
    f32 sine = sincosTable___5JMath[(*(s16*)(enemy + 0x2cc) >> 5) & 0x7ff].sin;
    cosine = sincosTable___5JMath[(*(s16*)(enemy + 0x2cc) >> 5) & 0x7ff].cos;
    rotation[1][1] = 1.0f;
    rotation[0][2] = sine;
    rotation[0][0] = cosine;
    rotation[2][0] = -sine;
    rotation[2][2] = cosine;
    rotation[2][1] = 0.0f;
    rotation[1][2] = 0.0f;
    rotation[1][0] = 0.0f;
    rotation[0][1] = 0.0f;
    draw.mMatrix = rotation;
    *(f32*)(enemy + 0x10) += -21.0f;
    Actor_DrawSprite(actor, lbl_8046A660, 0x27a, &draw, 1.0f, 1.0f, -1);
    *(f32*)(enemy + 0x10) -= -21.0f;
    ((u8*)&draw)[0x13] = 200;
    draw.mSubLayer = 0;
    *(f32*)(enemy + 0x10) += -10.5f;
    if (*(u32*)(enemy + 0x138) == 0) {
        Actor_DrawShadow(*(void**)(enemy + 4), enemy + 0xc, &draw, 0x407, lbl_8046A660, 0x27a, 0);
    }
    *(f32*)(enemy + 0x10) -= -10.5f;
}
extern "C" void fn_8021B548(void* this_) {
    char* p = (char*)this_;
    char cVar2 = 0;
    if (fn_80219E04(this_)) {
        cVar2 = -6;
    }
    fn_801CB71C((void**)(p + 0x2c4), p + 0xc, 0, cVar2);
}

extern "C" void fn_8021B5A0(void* this_) {
    fn_801CB7A0(*(void**)((char*)this_ + 0x2c4));
}

extern "C" void fn_8021B5C4(void* this_) {
    char* p = (char*)this_;
    if (*(void**)(p + 0x2c4) != 0) {
        void* mgr = GetParticleSystem();
        forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(*(void**)((char*)mgr + 0xc), *(void**)(p + 0x2c4));
        *(void**)(p + 0x2c4) = 0;
    }
    void* uVar2 = *(void**)(p + 0x4);
    char cVar4 = 0;
    if (fn_80219E04(this_)) {
        cVar4 = -6;
    }
    *(void**)(p + 0x2c4) = SpawnParticleEffect(uVar2, p + 0xc, 0x344, 0, cVar4, 0, 0, 1, lbl_8053FCD4);
}

extern "C" void fn_8021B668(const Actor* this_) {
    const Actor* actor = this_;
    u32 room = actor->field_04;
    char layer = 0;
    if (fn_80219E04((void*)actor)) layer = -6;
    SpawnParticleEffect((void*)room, (void*)&actor->field_0C, 0x343, 0, layer, 0, 0, 1, lbl_8053FCD4);
}



