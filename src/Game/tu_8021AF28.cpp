#include "types.h"
#include "Game/ItemBase.h"
#include "Game/Actor.h"
#include "JSystem/JAudio/JASFakeMatchFSA.h"


extern "C" void* fn_8013C824(void);
extern "C" void* fn_8013CC50(void* a, void* pos, u32 id, u32 b, s32 c, u32 d, u32 e, u32 f, f32 scale);
extern "C" void fn_801CB71C(void** pe, void* pos, u32 a, u32 b);
extern "C" void fn_801CB7A0(void* obj);
extern "C" bool fn_80219E04(void* thisObj);
extern "C" void forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(void* mgr, void* emitter);
extern const f32 lbl_8053FCD4;
extern "C" const f32 lbl_8053FCC8;
static inline void resetDrawRec(DrawRec& rec) {
    for (u32 i = 0; (u8)i < 0x10; i += 8) {
        rec.ids[(u8)i] = i;
        rec.ids[(u8)(i + 1)] = i + 1;
        rec.ids[(u8)(i + 2)] = i + 2;
        rec.ids[(u8)(i + 3)] = i + 3;
        rec.ids[(u8)(i + 4)] = i + 4;
        rec.ids[(u8)(i + 5)] = i + 5;
        rec.ids[(u8)(i + 6)] = i + 6;
        rec.ids[(u8)(i + 7)] = i + 7;
    }
    rec.w10 = -1; rec.w14 = 0; rec.w18 = 0;
    rec.b1c = 0; rec.b1d = 0; rec.b1e = 0; rec.b1f = 1;
    rec.b20 = 1; rec.b21 = 0; rec.b22 = 0; rec.b23 = 0;
    rec.b24 = 0; rec.b25 = 0; rec.b26 = 1; rec.w28 = 3;
    rec.b2c = 1; rec.b2d = 0; rec.b2e = 0;
    rec.w30 = -1; rec.w34 = 0; rec.w38 = 2;
}
static inline s32 getDrawLayer(void* obj, s32 layer) {
    if (fn_80219E04(obj)) {
        layer = -6;
    }
    return layer;
}
extern "C" void fn_8021B1AC(void* this_);
extern "C" void fn_8021AFB8(void* this_);
extern "C" void fn_801F06F0(void* this_, void* table, u32 id, void* data, f32 f1, f32 f2, s32 mode);
extern "C" void fn_801EF830(void* obj, void* pos, void* rec, u32 mask, void* tbl, u32 c, u32 d);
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
            fn_8021AFB8(this_);
            break;
        }
    }
    *(f32*)(p + 0x10) -= lbl_8053FCC8;
}

extern "C" f32 lbl_8053FCCC;
extern "C" f32 lbl_8053FCD0;
extern "C" void fn_8021AFB8(void* this_) {
    char* p = (char*)this_;
    DrawRec rec;
    f32 m[3][4];
    s8 v = 0;
    rec.b1f = v;
    if (fn_80219E04(this_)) {
        v = -6;
    }
    u32 flags = *(u32*)(p + 0x230);
    rec.b1d = v;
    if (flags & 0x2000) {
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
    fn_801F06F0(this_, lbl_8046A660, *(u32*)(p + 0x280) + 0x25c, &rec, 1.0f, 1.0f, -1);
    u32 skip = *(u32*)(p + 0x138);
    u32 id = *(u32*)(p + 0x280) + 0x25c;
    ((u8*)&rec.w10)[3] = 200;
    rec.b1d = 0;
    if (skip == 0) {
        fn_801EF830(*(void**)(p + 4), p + 0xc, &rec, 0x407, lbl_8046A660, id, 0);
    }
}

extern "C" f32 lbl_8053FCD8;
extern "C" f32 lbl_8053FCDC;
struct JMathSinCos { f32 sin; f32 cos; };
extern "C" u8 sincosTable___5JMath[];
static inline f32 drawSin(s16 v) { return ((const JMathSinCos*)sincosTable___5JMath)[(u16)v >> 5].sin; }
static inline f32 drawCos(s16 v) { return ((const JMathSinCos*)sincosTable___5JMath)[(u16)v >> 5].cos; }
#pragma opt_common_subs off
extern "C" void fn_8021B1AC(void* this_) {
 char* p=(char*)this_;
 u32 layer;
 DrawRec rec;
 f32 m[3][4];
 rec.b1f=layer=0;
 if(fn_80219E04(this_))layer=-6;
 rec.b1d=layer;
 fn_801F06F0(this_,lbl_8046A660,0x279,&rec,lbl_8053FCD4,lbl_8053FCD4,-1);
 ((u8*)&rec)[0x13]=200; rec.b1d=0;
 if(*(u32*)(p+0x138)==0) fn_801EF830(*(void**)(p+4),p+0xc,&rec,0x407,lbl_8046A660,0x279,0);
 resetDrawRec(rec);
 rec.b1f=layer=0;
 if(fn_80219E04(this_))layer=-6;
 rec.b1d=layer+1;
 m[0][3]=lbl_8053FCCC; m[1][3]=lbl_8053FCCC; m[2][3]=lbl_8053FCCC;
 u32 off=((u32)(s32)*(s16*)(p+0x2cc)>>2)&0x3ff8;
 f32 c;
 f32 s=*(f32*)(sincosTable___5JMath+off);
 c=*(f32*)(sincosTable___5JMath+off+4);
 m[1][1]=lbl_8053FCD4;
 m[0][2]=s; m[0][0]=c; m[2][0]=-s; m[2][2]=c;
 m[2][1]=lbl_8053FCCC; m[1][2]=lbl_8053FCCC; m[1][0]=lbl_8053FCCC; m[0][1]=lbl_8053FCCC;
 rec.w18=m;
 *(f32*)(p+0x10)+=-21.0f;
 fn_801F06F0(this_,lbl_8046A660,0x27a,&rec,lbl_8053FCD4,lbl_8053FCD4,-1);
 f32 raise=-10.5f;
 *(f32*)(p+0x10)-=-21.0f;
 ((u8*)&rec)[0x13]=200; rec.b1d=0;
 *(f32*)(p+0x10)+=raise;
 if(*(u32*)(p+0x138)==0) fn_801EF830(*(void**)(p+4),p+0xc,&rec,0x407,lbl_8046A660,0x27a,0);
 *(f32*)(p+0x10)-=-10.5f;
}
#pragma opt_common_subs reset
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
        void* mgr = fn_8013C824();
        forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(*(void**)((char*)mgr + 0xc), *(void**)(p + 0x2c4));
        *(void**)(p + 0x2c4) = 0;
    }
    void* uVar2 = *(void**)(p + 0x4);
    char cVar4 = 0;
    if (fn_80219E04(this_)) {
        cVar4 = -6;
    }
    *(void**)(p + 0x2c4) = fn_8013CC50(uVar2, p + 0xc, 0x344, 0, cVar4, 0, 0, 1, lbl_8053FCD4);
}

extern "C" void fn_8021B668(const Actor* this_) {
    const Actor* actor = this_;
    u32 room = actor->field_04;
    char layer = 0;
    if (fn_80219E04((void*)actor)) layer = -6;
    fn_8013CC50((void*)room, (void*)&actor->field_0C, 0x343, 0, layer, 0, 0, 1, lbl_8053FCD4);
}



