// Game TU 801D8400-801DA7C0 (unnamed). Function bodies adapted from EverydaySimpleDev/FSA-Decomp (CC0).
// Only functions that re-verify byte-exact are included; the rest remain asm.
#include "types.h"

extern "C" void fn_801D9C58(char* this_, s32 newState);
extern "C" {
}
extern const f32 lbl_8053F1CC;
extern "C" void fn_801CE694(void* this_);
extern "C" void fn_801CE2BC(void* this_);
extern "C" void fn_801E61C4(void* this_);
struct ActorSlot37 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void slot37();
};
extern void* gSoundMgr;
extern "C" s32 fn_80458F9C(void* mgr, s32 handle);

extern "C" void fn_801D8400(void* this_) {
    s32 state = *(s32*)((char*)this_ + 0x248);
    if (state < 8) {
        fn_801D9C58((char*)this_, 8);
    }
}

extern "C" void fn_801D84E0(void)
{
}

extern "C" void fn_801D8980(void* this_) {
    if (*(f32*)((char*)this_ + 0x10) > *(f32*)((char*)this_ + 0x2d0)) {
        *(f32*)((char*)this_ + 0x10) = *(f32*)((char*)this_ + 0x2d0);
        *(f32*)((char*)this_ + 0x40) = lbl_8053F1CC;
    }
    fn_801CE694(this_);
}

extern "C" void fn_801D89BC(void* this_) {
    u32 flags = *(u32*)((char*)this_ + 0x230);
    if ((flags & 7) == 0) {
        fn_801CE2BC(this_);
    } else {
        s32 state = *(s32*)((char*)this_ + 0x248);
        if (state == 0xf) {
            ((ActorSlot37*)this_)->slot37();
        }
    }
    u16 timer = *(u16*)((char*)this_ + 0x336);
    if (timer != 0) {
        *(u16*)((char*)this_ + 0x336) = timer - 1;
    }
    fn_801E61C4(this_);
}

extern "C" s32 fn_801DA0FC(void) {
    return fn_80458F9C(gSoundMgr, 0x3c);
}

#include "JSystem/JGeometry/Vec.h"
extern char* lbl_8053AB10;
extern const f32 lbl_8053F1D0;
extern const f32 lbl_8053F1D4;
extern const f32 lbl_8053F1D8;
extern const f32 lbl_8053F1DC;
extern const f32 lbl_8053F1E0;
extern "C" void fn_801CDD58(void* this_);
extern "C" void fn_8030C210(void* obj, void* pos);
extern "C" void* fn_801D0F40(void* this_);
extern "C" void fn_801DAA24(void* p);
extern "C" void __construct_array(void* ptr, void* ctor, void* dtor, u32 size, u32 n);
extern "C" void __ct__Q29JGeometry8TVec2_f_Fv();
extern "C" void fn_801EE434(void* handle);
extern "C" s32* fn_801DAC6C();
extern "C" void* fn_802D6A9C();
extern "C" void fn_802D7440(void* game, s32 a);
extern "C" void __dt__5ActorFv(void* this_, int flag);
extern "C" void __dl__FPv(void* this_);
extern void* lbl_804A4C58[];
extern void* lbl_804A4808[];
extern void* lbl_8049CC34[];

struct Slot11 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void slot8(s32 a, f32 b, f32 c);
    virtual u8 slot9(f32 a, f32 b, f32 c);
    virtual void slot10(s32 a, f32 b, f32 c);
};

extern "C" void fn_801D8430(char* p) {
    if (((Slot11*)p)->slot9(lbl_8053F1CC, lbl_8053F1D0, lbl_8053F1D4)) {
        char* cam = *(char**)(lbl_8053AB10 + 0x24);
        if (*(u8*)(cam + 0x840) == 0) {
            *(u8*)(cam + 0x840) = 1;
            *(f32*)(cam + 0x844) = *(f32*)(cam + 0x84c) = *(f32*)(p + 0xc);
            *(f32*)(cam + 0x848) = *(f32*)(cam + 0x850) = *(f32*)(p + 0x10);
            *(f32*)(cam + 0x854) = lbl_8053F1D8;
            *(f32*)(cam + 0x1d4) = lbl_8053F1DC;
            *(f32*)(cam + 0x1d8) = lbl_8053F1DC;
        }
        *(u8*)(*(char**)(lbl_8053AB10 + 0x20) + 0x216) = 1;
    } else {
        fn_801CDD58(p);
    }
}

extern "C" void fn_801D84E4(char* p) {
    switch (*(s32*)(p + 0x248)) {
    case 0:
        break;
    case 1:
    case 2:
    case 3: {
        char* a = *(char**)(lbl_8053AB10 + 0x30);
        if (*(u8*)(a + 0x284) == 0) {
            *(u8*)(a + 0x284) = 1;
            *(f32*)(a + 0x28c) = lbl_8053F1E0;
        }
        char* cam = *(char**)(lbl_8053AB10 + 0x24);
        if (*(u8*)(cam + 0x7f5) == 0) {
            *(u8*)(cam + 0x7f4) = 1;
            *(s32*)(cam + 0x7f8) = 4;
            *(f32*)(cam + 0x7fc) = *(f32*)(p + 0xc);
            *(f32*)(cam + 0x800) = *(f32*)(p + 0x10);
            *(f32*)(cam + 0x804) = *(f32*)(p + 0x14);
            *(u8*)(cam + 0x7f6) = 0;
        }
        break;
    }
    default: {
        fn_8030C210(*(void**)(lbl_8053AB10 + 0x24), p + 0xc);
        char* cam = *(char**)(lbl_8053AB10 + 0x24);
        if (*(u8*)(cam + 0x179) == 0) {
            *(u8*)(cam + 0x178) = 1;
        }
        break;
    }
    }
}

extern "C" void* fn_801DA438(char* p, s16 freeFlag) {
    if (p != 0) {
        *(void**)p = lbl_804A4C58;
        for (s32 i = 0; i < 4; i++) {
            fn_801EE434(*(void**)(p + 0x2c0 + i * 4));
            *(void**)(p + 0x2c0 + i * 4) = 0;
        }
        s32* h = fn_801DAC6C();
        *h = -1;
        fn_802D7440(fn_802D6A9C(), 1);
        if (p != 0) {
            *(void**)p = lbl_804A4808;
            if (p + 0x270 != 0) {
                if (p + 0x294 != 0) {
                    *(void**)(p + 0x294) = lbl_8049CC34;
                }
            }
            __dt__5ActorFv(p, 0);
        }
        if (freeFlag > 0) {
            __dl__FPv(p);
        }
    }
    return p;
}

extern "C" void* fn_801DA504(char* p) {
    fn_801D0F40(p);
    *(void**)p = lbl_804A4C58;
    fn_801DAA24(p + 0x2a8);
    *(f32*)(p + 0x2d0) = lbl_8053F1CC;
    __construct_array(p + 0x2d4, (void*)__ct__Q29JGeometry8TVec2_f_Fv, 0, 8, 0xc);
    *(u8*)(p + 0x334) = 0;
    *(u16*)(p + 0x336) = 0;
    *(u16*)(p + 0x338) = 0;
    *(u16*)(p + 0x33a) = 0;
    *(u16*)(p + 0x33c) = 0;
    *(u8*)(p + 0x33e) = 0;
    *(u8*)(p + 0x33f) = 0;
    *(s32*)(p + 0x2c0) = 0;
    *(s32*)(p + 0x2c4) = 0;
    *(s32*)(p + 0x2c8) = 0;
    *(s32*)(p + 0x2cc) = 0;
    return p;
}

extern "C" s32 fn_801DA96C(void* p);
extern "C" void fn_801DA7C0(void* p);
extern "C" void Actor_PlaySound(void* this_, s32 id, s32 c);
extern "C" void fn_801DE12C(void* this_);
extern "C" void fn_801F71A4(f32* p, f32 a, f32 b, f32 c);
extern const f32 lbl_8053F1F0;
extern f32 lbl_8053EFB8;

extern "C" void fn_801D882C(char* p) {
    switch (*(s32*)(p + 0x248)) {
    case 0xb:
    case 0xc:
    case 0xd:
    case 0xe: {
        JGeometry::TVec2<f32>* tgt = (JGeometry::TVec2<f32>*)(p + 0x2d4) + *(u8*)(p + 0x334);
        JGeometry::TVec2<f32> dir(tgt->x - *(f32*)(p + 0xc), tgt->y - *(f32*)(p + 0x10));
        dir.normalize();
        dir.scale(*(f32*)(p + 0x254));
        fn_801F71A4((f32*)(p + 0x3c), dir.x, lbl_8053F1F0, lbl_8053F1D8);
        fn_801F71A4((f32*)(p + 0x40), dir.y, lbl_8053F1F0, lbl_8053F1D8);
        break;
    }
    default:
        *(f32*)(p + 0x3c) = lbl_8053F1CC;
        switch (*(s32*)(p + 0x248)) {
        case 8:
        case 0x10:
        {
            f32 kick = __fabsf(lbl_8053EFB8);
            f32 vy = *(f32*)(p + 0x40);
            *(f32*)(p + 0x40) = vy + kick;
        }
            break;
        default:
            *(f32*)(p + 0x40) = lbl_8053F1CC;
            break;
        }
        break;
    }
    *(f32*)(p + 0x44) = lbl_8053F1CC;
}

extern "C" void fn_801D8A30(char* p) {
    bool snd = false;
    s32 prev = fn_801DA96C(p + 0x2a8);
    fn_801DA7C0(p + 0x2a8);
    switch (*(s32*)(p + 0x2a8)) {
    case 8:
        if (prev != 0x1e && fn_801DA96C(p + 0x2a8) == 0x1e) {
            snd = true;
        }
        break;
    case 0xe:
        if (prev != 0x2c && fn_801DA96C(p + 0x2a8) == 0x2c) {
            snd = true;
        }
        break;
    case 0xf:
        if (prev != 0x2f && fn_801DA96C(p + 0x2a8) == 0x2f) {
            snd = true;
        }
        break;
    }
    if (snd) {
        Actor_PlaySound(p, 0x40058, 0);
    }
    fn_801DE12C(p);
}

extern "C" u8 fn_801CD228(void* p);
#include "JSystem/JMath/JMath.h"
#define I(p,o) (*(s32*)((char*)(p)+(o)))
#define U(p,o) (*(u32*)((char*)(p)+(o)))
#define H(p,o) (*(u16*)((char*)(p)+(o)))
#define B(p,o) (*(u8*)((char*)(p)+(o)))
#define F(p,o) (*(f32*)((char*)(p)+(o)))
extern "C" s32 fn_801CD664(s32);
extern "C" JGeometry::TVec3<f32>* GetPlayerPosition(s32);
extern "C" void* GetActorPool();
extern "C" s32 fn_801F68E0(void*);
extern "C" void fn_801F6884(void*);
extern "C" s32 Sound_StartBgm(void*,s32,s32,s32);
extern "C" s32 Actor_CreateByID(void*,u32,s32,JGeometry::TVec3<f32>*,s32,s32,s32);
extern "C" s32 fn_801D05F8(void*,void*,f32);
extern "C" void fn_802D79E8(void*,s32,s32,f32,f32);
extern "C" void fn_80134DE4(void*,s32,s32);
extern "C" void fn_801E6234(void*);
extern "C" void fn_801D9960(char*);
extern "C" BOOL fn_801D95F4(char*);
extern "C" s32 fn_801D0338(void*,JGeometry::TVec3<f32>*,s16);
extern char* lbl_8053AAF8;
extern const f32 lbl_8053F1F0;
extern const f32 lbl_8053F1F4;
extern const f32 lbl_8053F1F8;
extern const f32 lbl_8053F1FC;
extern const f32 lbl_8053F200;
extern const f32 lbl_8053F204;
extern const f32 lbl_8053F208;
extern const f32 lbl_8053F20C;
extern const f32 lbl_8053F210;
extern const f32 lbl_8053F214;
#pragma auto_inline off
inline f32 t84Random() { return ((JMARandFast*)(lbl_8053AAF8+0xb4))->get_ufloat_1(); }

static inline void t84PickTarget(char* p) {
    if (*(u8*)(p + 0x33f) == 3) {
        s32 l[12];
        s32 n = 0;
        for (s32 i = 0; i < 3; i++) {
            for (s32 j = 0; j < 2; j++) {
                l[n] = i * 4 + j + 1;
                n++;
            }
        }
        if (n > 0) {
            *(u8*)(p + 0x334) = l[fn_801CD664(n)];
        } else {
              *(u8*)(p + 0x334) = 0;
          }
    } else {
        *(u8*)(p + 0x334) = fn_801CD664(0xc);
    }
    *(u16*)(p + 0x338) = fn_801CD664(0x3d) + 0x3c;
}
static inline bool t84TargetLeft(char* p) {
    bool left = false;
    f32 x = *(f32*)(p + 0xc);
    f32 tx = ((JGeometry::TVec2<f32>*)(p + 0x2d4))[*(u8*)(p + 0x334)].x;
    if (x < tx || (x == tx && (*(u32*)(p + 0x230) & 0x2000))) {
        left = true;
    }
    return left;
}

static inline bool t84NeedTurn(char* p) {
    bool turn = false;
    if (t84TargetLeft(p)) {
        if (!(*(u32*)(p + 0x230) & 0x2000)) {
            turn = true;
        }
    } else {
        if (*(u32*)(p + 0x230) & 0x2000) {
            turn = true;
        }
    }
    return turn;
}

static inline void t84FrontPos(char* p, JGeometry::TVec3<f32>* v) {
    if (*(u32*)(p + 0x230) & 0x2000) {
        v->set(*(f32*)(p + 0xc) - lbl_8053F204, lbl_8053F200 + *(f32*)(p + 0x10), lbl_8053F1CC);
    } else {
        v->set(lbl_8053F204 + *(f32*)(p + 0xc), lbl_8053F200 + *(f32*)(p + 0x10), lbl_8053F1CC);
    }
}

static inline s16 t84FaceAngle(char* p) {
    return (*(u32*)(p + 0x230) & 0x2000) ? 0x2000 : -0x2000;
}

static inline s32 t84FindPlayer(char* p) {
    s32 pl;
    s32 found = -1;
    JGeometry::TVec3<f32> v;
    t84FrontPos(p, &v);
    s16 ang = t84FaceAngle(p);
    pl = fn_801D0338(p, &v, ang);
    if (pl >= 0) {
        f32 dy = GetPlayerPosition(pl)->y - v.y;
        f32 a = JMAAtan2Radian(GetPlayerPosition(pl)->x - v.x, dy);
        s16 d = ang - (s16)(a * lbl_8053F208);
        if (lbl_8053F20C * JGeometry::TUtilf::abs(d) <= lbl_8053F1F0) {
            found = pl;
        }
    }
    return found;
}

static inline f32 t84RotX(const f32 x, const f32 y, s16 ang) {
    return x * JMASCos(ang) - y * JMASSin(ang);
}

static inline f32 t84RotY(const f32 x, const f32 y, s16 ang) {
    return x * JMASSin(ang) + y * JMASCos(ang);
}

static inline s32 t84NearPlayer(char* p) {
    s32 i;
    for (i = 0; i < 4; i++) {
        if (JGeometry::TUtilf::abs(GetPlayerPosition(i)->x - F(p, 0xc)) <= lbl_8053F1F4) break;
        if (JGeometry::TUtilf::abs(GetPlayerPosition(i)->y - F(p, 0x10)) <= lbl_8053F1F4) break;
    }
    return i;
}

static inline bool t84CanSpawn(char* p) {
    bool can = false;
    if (fn_801D05F8(p, p + 0xc, lbl_8053F1CC) >= 0 && I(fn_801DAC6C(), 0x80) < 30 && !(H(fn_801DAC6C(), 0x84) & 1)) {
        can = true;
    }
    return can;
}

static inline void t84SpawnIchlMin(char* p) {
    if (!(U(p, 0x230) & 0x4000) && !(H(fn_801DAC6C(), 0x84) & 1)) {
        s32 remaining = 30 - I(fn_801DAC6C(), 0x80);
        s32 n = remaining < 10 ? remaining : 10;
        if (n > 0) {
            JGeometry::TVec3<f32> pos(F(p, 0xc), lbl_8053F1F8 + F(p, 0x10), F(p, 0x14));
            for (s32 i = 0; i < n; i++) {
                Actor_CreateByID(GetActorPool(), 0x4943484c, I(p, 4), &pos, 0, -1, -1);
            }
            Actor_PlaySound(p, 0x40053, 0);
        }
    }
}
#pragma opt_propagation on
#pragma opt_common_subs on
#pragma opt_lifetimes on
extern "C" void fn_801D8B28(char* p) {
    switch(I(p,0x248)) {
    case 0:
        if(fn_801CD228((void*)I(p,4))) {
            if(t84NearPlayer(p)<4 && fn_801F68E0(GetActorPool())!=0) fn_801D9C58(p,1);
        }
        break;
    case 1:
        if(I(p,0x24c)>=180) fn_801D9C58(p,2);
        break;
    case 2:
        if(U(p,0x2bc)&1) fn_801D9C58(p,3);
        break;
    case 3:
        if(U(p,0x2bc)&1) {
            fn_801F6884(GetActorPool());
            Sound_StartBgm(gSoundMgr,0x1000004,1,0);
            H(p,0x33a)=fn_801CD664(481)+600;
            fn_801D9C58(p,4);
        } else if(I(p,0x24c)==6) {
            U(p,0x230)&=~0x4000;
            t84SpawnIchlMin(p);
        }
        break;
    case 4:
        H(p,0x33a)--;
        if(H(p,0x33a)==0) {
            H(p,0x33a)=fn_801CD664(481)+600;
            if(t84CanSpawn(p)) fn_801D9C58(p,6);
        }
        break;
    case 5:case 6:
        if(U(p,0x2bc)&1) fn_801D9C58(p,7);
        break;
    case 7:
        if(U(p,0x2bc)&1) fn_801D9C58(p,4);
        else if(I(p,0x24c)==6) {
            t84SpawnIchlMin(p);
        }
        break;
    case 8:
        if(F(p,0x10)>=F(p,0x2d0)) {
            F(p,0x10)=F(p,0x2d0);
            fn_802D79E8(fn_802D6A9C(),I(p,4),0,lbl_8053F1FC,lbl_8053F1CC);
            fn_80134DE4(lbl_8053AAF8,2,0);
            fn_801D9C58(p,9);
        }
        break;
    case 9:
        if(I(p,0x24c)>=180) {
            t84PickTarget(p);
            if(t84TargetLeft(p)) U(p,0x230)|=0x2000;
            else U(p,0x230)&=~0x2000;
            fn_801D9C58(p,10);
        }
        break;
    case 10:
        if(U(p,0x2bc)&1) {fn_801E6234(p);fn_801D9C58(p,11);}
        break;
    case 11: fn_801D9960(p);break;
    case 12:
        if(U(p,0x2bc)&1) {U(p,0x230)^=0x2000;fn_801D9C58(p,11);}
        break;
    case 13:
        if(U(p,0x2bc)&1) fn_801D9C58(p,14);
        break;
    case 14:
        if(U(p,0x2bc)&1) {
            if(t84FindPlayer(p)>=0) {
                if(B(p,0x33e)<2 || (B(p,0x33e)<3 && t84Random()<lbl_8053F210)) {fn_801D9C58(p,14);break;}
            }
            t84PickTarget(p);
            if(t84NeedTurn(p)) fn_801D9C58(p,12);else fn_801D9C58(p,11);
            B(p,0x33e)=0;
        } else if(I(p,0x24c)==10) {
            u8 spawned = fn_801D95F4(p);
            if(spawned) {
                B(p,0x33e)++;
                Actor_PlaySound(p,0x30035,0);
            }
        }
        break;
    case 15:
        if(U(p,0x2bc)&1) fn_801D9C58(p,16);
        break;
    case 16:
        Actor_PlaySound(p,0x40059,0);
        if(F(p,0x10)>=F(p,0x2d0)) {
            F(p,0x10)=F(p,0x2d0);
            fn_802D79E8(fn_802D6A9C(),I(p,4),0,lbl_8053F214,lbl_8053F1CC);
            fn_80134DE4(lbl_8053AAF8,2,0);
            fn_801D9C58(p,17);
        }
        break;
    case 17:
        if(H(p,0x336)==0) fn_801D9C58(p,18);
        break;
    case 18:
        if(U(p,0x2bc)&1) {
            t84PickTarget(p);
            if(t84NeedTurn(p)) fn_801D9C58(p,12);else fn_801D9C58(p,11);
        }
        break;
    case 19:
        if(fn_801F68E0(GetActorPool())!=0) {
            fn_801EE434(*(void**)(p+0x2c8));fn_801EE434(*(void**)(p+0x2cc));
            *(void**)(p+0x2c8)=0;*(void**)(p+0x2cc)=0;
            ((Slot11*)p)->slot8(0,lbl_8053F1CC,lbl_8053F1D0);
            fn_801D9C58(p,20);
        }
        break;
    case 20:break;
    }
}
extern "C" s32 fn_801CD664(s32 n);

extern "C" void fn_801D85B0(char* p) {
    switch (*(s32*)(p + 0x248)) {
    case 0xb:
    case 0xc:
    case 0xd:
    case 0xe:
        if (*(s32*)(p + 0x248) == 0xc) {
            t84PickTarget(p);
            if (t84TargetLeft(p)) {
                *(u32*)(p + 0x230) &= ~0x2000;
            } else {
                *(u32*)(p + 0x230) |= 0x2000;
            }
        } else {
            t84PickTarget(p);
            if (t84NeedTurn(p)) {
                fn_801D9C58(p, 0xc);
            } else {
                fn_801D9C58(p, 0xb);
            }
        }
        break;
    }
}

extern "C" void fn_801D0ED0(void* this_);
extern "C" void fn_801CCCC4(JGeometry::TVec2<f32>* v);
extern "C" void fn_801DA9E8(void* p, s32 a, s32 b);
extern "C" void fn_801E63D8(void* this_);
extern "C" void fn_801DAF44(s32* mgr, u32 id);
extern const f32 lbl_8053F1E4;
extern const f32 lbl_8053F1E8;
extern const f32 lbl_8053F1F4;
extern const f32 lbl_8053F1F8;
extern const f32 lbl_8053F228;
extern const f32 lbl_8053F22C;
extern const f32 lbl_8053F230;

struct T84Slot19 {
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
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual u8 v17(u32 room, JGeometry::TVec3<f32>* pos);
};

struct T84 { u8 pad[0x2d4]; JGeometry::TVec2<f32> mTbl[12]; };

static inline void t84InitTable(char* p) {
    f32 x0 = *(f32*)(p + 0x24) - lbl_8053F22C;
    f32 y = lbl_8053F1E4 + *(f32*)(p + 0x28);
    f32 dy = lbl_8053F1E8 * ((*(f32*)(p + 0x2d0) - lbl_8053F230) - y);
    for (s32 i = 0; i < 3; i++) {
        f32 x = x0;
        JGeometry::TVec2<f32>* row = &((T84*)p)->mTbl[i * 4];
        for (s32 j = 0; j < 4; j++) {
            row[j].x = x;
            row[j].y = y;
            x += lbl_8053F1F4;
        }
        y += dy;
    }
}

#pragma opt_lifetimes off
extern "C" void fn_801DA124(void* self) {
    char* a = (char*)self;
    char* game;
    char* area;
    s32 room;
    f32 x;
    f32 y0;
    f32 x0;
    fn_801D0ED0(a);
    *(f32*)(a + 0x60) = lbl_8053F1D8;
    *(f32*)(a + 0x64) = lbl_8053F1D8;
    *(f32*)(a + 0x68) = lbl_8053F1DC;
    *(f32*)(a + 0x6c) = lbl_8053F1DC;
    *(f32*)(a + 0x70) = *(f32*)(a + 0x60);
    *(f32*)(a + 0x74) = *(f32*)(a + 0x64);
    *(f32*)(a + 0x78) = *(f32*)(a + 0x68);
    *(f32*)(a + 0x7c) = *(f32*)(a + 0x6c);
    *(f32*)(a + 0x80) = lbl_8053F1D8;
    *(f32*)(a + 0x84) = lbl_8053F1D8;
    *(f32*)(a + 0x88) = lbl_8053F1DC;
    *(f32*)(a + 0x8c) = lbl_8053F1DC;
    *(s32*)(a + 0xb0) = 0x40004;
    *(s32*)(a + 0x98) = 2;
    *(u32*)(a + 0x230) |= 0x2a0;
    *(s32*)(a + 0x108) = 0x8c;
    *(s32*)(a + 0x244) = *(s32*)(a + 0x108);
    *(s32*)(a + 0x114) = 0;
    *(u8*)(a + 0x196) = 1;
    room = *(s32*)(a + 4);
    game = (char*)fn_802D6A9C();
    if (room < 8) {
        area = game + 0xcc;
    } else {
        area = game + 0xdc;
    }
    JGeometry::TVec2<f32> v(*(f32*)(a + 0xc), *(f32*)(a + 0x10));
    while (v.y < *(f32*)(area + 0xc)) {
        JGeometry::TVec3<f32> pos(v.x, v.y, lbl_8053F1CC);
        if (((T84Slot19*)a)->v17(*(u32*)(a + 4), &pos)) {
            fn_801CCCC4(&v);
            v.y += lbl_8053F228;
            break;
        }
        v.y += lbl_8053F1F8;
    }
    *(f32*)(a + 0x2d0) = v.y;
    x0 = *(f32*)(a + 0x24) - lbl_8053F22C;
    y0 = lbl_8053F1E4 + *(f32*)(a + 0x28);
    f32 dy = lbl_8053F1E8 * ((*(f32*)(a + 0x2d0) - lbl_8053F230) - y0);
    f32 y = y0;
    for (s32 i = 0; i < 3; i++) {
        x = x0;
        for (s32 j = 0; j < 4; j++, x += lbl_8053F1F4) {
            JGeometry::TVec2<f32>* e = &((T84*)a)->mTbl[i * 4 + j];
            e->x = x;
            e->y = y;
        }
        y += dy;
    }
    *(s32*)(a + 0x248) = 0;
    *(s32*)(a + 0x24c) = 0;
    *(s32*)(a + 0x250) = -1;
    *(f32*)(a + 0x254) = lbl_8053F1CC;
    *(f32*)(a + 0x258) = lbl_8053F1CC;
    fn_801DA9E8(a + 0x2a8, 0, 2);
    fn_801E63D8(a);
    fn_801DAF44(fn_801DAC6C(), *(u32*)(a + 0x198));
    fn_802D7440(fn_802D6A9C(), 0);
}
#pragma opt_lifetimes reset
extern "C" void fn_801DA994(void* p, s32 a, s32 b);
extern "C" void fn_801E6394(void* this_);
extern "C" void fn_801E631C(void* this_);
extern "C" void fn_801DAE24(s32* mgr);
extern const f32 lbl_8053F224;

static inline void t84ResetTarget(char* p, f32 v) {
    *(s32*)(p + 0x250) = -1;
    *(f32*)(p + 0x258) = v;
}

// Enters a boss state, applying its animation, sound, effects, and timer resets.
extern "C" void fn_801D9C58(char* boss, s32 nextState) {
    *(u16*)(boss + 0x336) = 0;
    if (*(s32*)(boss + 0x248) == 0x11) {
        *(u32*)(boss + 0x230) &= ~0x80;
    }
    switch (nextState) {
    case 0:
    case 1:
        break;
    case 2:
        fn_801DA9E8(boss + 0x2a8, 3, 0);
        Actor_PlaySound(boss, 0x40052, 0);
        break;
    case 3:
        fn_801DA9E8(boss + 0x2a8, 4, 0);
        Actor_PlaySound(boss, 0x4005d, 0);
        break;
    case 4:
        t84ResetTarget(boss, lbl_8053F1CC);
        fn_801DA994(boss + 0x2a8, 0, 2);
        break;
    case 5:
        t84ResetTarget(boss, lbl_8053F1CC);
        switch (*(s32*)(boss + 0x248)) {
        case 6:
        case 7:
            fn_801DA9E8(boss + 0x2a8, 2, 0);
            break;
        default:
            fn_801DA9E8(boss + 0x2a8, 1, 0);
            break;
        }
        Actor_PlaySound(boss, 0x40052, 0);
        break;
    case 6:
        t84ResetTarget(boss, lbl_8053F1CC);
        fn_801DA9E8(boss + 0x2a8, 3, 0);
        Actor_PlaySound(boss, 0x40052, 0);
        break;
    case 7:
        t84ResetTarget(boss, lbl_8053F1CC);
        fn_801DA9E8(boss + 0x2a8, 4, 0);
        Actor_PlaySound(boss, 0x4005d, 0);
        if (*(s32*)(boss + 0x248) == 5) {
            *(u32*)(boss + 0x230) |= 0x4000;
        } else {
            *(u32*)(boss + 0x230) &= ~0x4000;
        }
        break;
    case 8:
        t84ResetTarget(boss, lbl_8053F1CC);
        fn_801DA9E8(boss + 0x2a8, 5, 0);
        Actor_PlaySound(boss, 0x40056, 0);
        fn_801E6394(boss);
        fn_801E631C(boss);
        break;
    case 9:
        *(u32*)(boss + 0x230) &= ~0x280;
        t84ResetTarget(boss, lbl_8053F1CC);
        fn_801DA9E8(boss + 0x2a8, 6, 0);
        Actor_PlaySound(boss, 0x40057, 0);
        fn_801E631C(boss);
        break;
    case 10:
        t84ResetTarget(boss, lbl_8053F1CC);
        fn_801DA9E8(boss + 0x2a8, 7, 0);
        break;
    case 11:
        t84ResetTarget(boss, lbl_8053F224);
        fn_801DA994(boss + 0x2a8, 8, 2);
        if (*(s32*)(boss + 0x248) != 0xc) {
            *(u16*)(boss + 0x33c) = fn_801CD664(0xf1) + 0x78;
        }
        break;
    case 12:
        t84ResetTarget(boss, lbl_8053F1CC);
        fn_801DA9E8(boss + 0x2a8, 9, 0);
        break;
    case 13:
        t84ResetTarget(boss, lbl_8053F1CC);
        fn_801DA9E8(boss + 0x2a8, 0xe, 0);
        break;
    case 14:
        t84ResetTarget(boss, lbl_8053F1CC);
        fn_801DA9E8(boss + 0x2a8, 0xf, 0);
        break;
    case 15:
        *(u8*)(boss + 0x33f) = 0;
        t84ResetTarget(boss, lbl_8053F1CC);
        fn_801DA9E8(boss + 0x2a8, 0xa, 0);
        break;
    case 16:
        t84ResetTarget(boss, lbl_8053F1CC);
        fn_801DA9E8(boss + 0x2a8, 0xb, 0);
        break;
    case 17:
        *(u32*)(boss + 0x230) |= 0x80;
        *(s32*)(boss + 0x250) = -1;
        *(u16*)(boss + 0x336) = fn_801CD664(1) + 0xf0;
        *(f32*)(boss + 0x258) = lbl_8053F1CC;
        fn_801DA994(boss + 0x2a8, 0xc, 2);
        Actor_PlaySound(boss, 0x40057, 0);
        fn_801E631C(boss);
        break;
    case 18:
        t84ResetTarget(boss, lbl_8053F1CC);
        fn_801DA9E8(boss + 0x2a8, 0xd, 0);
        break;
    case 19:
        *(f32*)(boss + 0x60) = lbl_8053F1D8;
        *(f32*)(boss + 0x64) = lbl_8053F1D8;
        *(f32*)(boss + 0x68) = lbl_8053F1DC;
        *(f32*)(boss + 0x6c) = lbl_8053F1DC;
        *(f32*)(boss + 0x70) = *(f32*)(boss + 0x60);
        *(f32*)(boss + 0x74) = *(f32*)(boss + 0x64);
        *(f32*)(boss + 0x78) = *(f32*)(boss + 0x68);
        *(f32*)(boss + 0x7c) = *(f32*)(boss + 0x6c);
        *(f32*)(boss + 0x258) = lbl_8053F1CC;
        *(f32*)(boss + 0x254) = lbl_8053F1CC;
        *(f32*)(boss + 0x3c) = lbl_8053F1CC;
        *(f32*)(boss + 0x40) = lbl_8053F1CC;
        *(f32*)(boss + 0x44) = lbl_8053F1CC;
        *(s32*)(boss + 0xd8) = 0x10;
        *(s32*)(boss + 0xdc) = 0x10;
        Actor_PlaySound(boss, 0x4005a, 0);
        break;
    case 20:
        fn_801DAE24(fn_801DAC6C());
        break;
    }
    *(s32*)(boss + 0x24c) = 0;
    *(s32*)(boss + 0x248) = nextState;
}

#include "JSystem/JMath/JMath.h"
extern "C" s32 fn_801D0338(void* this_, JGeometry::TVec3<f32>* pos, s16 ang);
extern "C" JGeometry::TVec3<f32>* GetPlayerPosition(s32 player);
extern "C" u8 fn_801DA894(void* p);
extern "C" void* GetActorPool();
extern "C" s32 Actor_CreateByID(void* mgr, u32 type, s32 room, JGeometry::TVec3<f32>* pos, s32 a, s32 b, s32 c);
extern "C" char* ActorPool_GetByHandle(void* mgr, s32 id);
extern const f32 lbl_8053F200;
extern const f32 lbl_8053F204;
extern const f32 lbl_8053F208;
extern const f32 lbl_8053F20C;
extern const f32 lbl_8053F220;

static inline void t84FrontPos(char*, JGeometry::TVec3<f32>*);
static inline s16 t84FaceAngle(char*);
static inline s32 t84FindPlayer(char*);

#pragma opt_common_subs on
#pragma opt_propagation on
extern "C" void fn_801D9960(char* p) {
    if (*(u16*)(p + 0x33c) != 0) {
        (*(u16*)(p + 0x33c))--;
    }
    if (*(u16*)(p + 0x33c) == 0) {
        if (t84FindPlayer(p) >= 0 && fn_801DA894(p + 0x2a8)) {
            fn_801D9C58(p, 0xd);
        }
    }
    if (*(s32*)(p + 0x248) == 0xb) {
        (*(u16*)(p + 0x338))--;
        if (*(u16*)(p + 0x338) == 0) {
            t84PickTarget(p);
            if (t84NeedTurn(p)) {
                fn_801D9C58(p, 0xc);
            }
        }
    }
}
static inline f32 t84InvSqrt(f32 x) {
    if (x <= 0.0f) {
        return x;
    }
    f32 guess = __frsqrte(x);
    return 0.5f * guess * (3.0f - x * (guess * guess));
}

static inline void t84Normalize(JGeometry::TVec2<f32>& vec) {
    f32 squared = vec.squared();
    if (squared <= JGeometry::TUtilf::epsilon()) {
        return;
    }
    vec.scale(t84InvSqrt(squared));
}

static inline s32 t84FindPlayerFrom(char* p, s32 found) {
    s32 pl;
    found = -1;
    JGeometry::TVec3<f32> v;
    t84FrontPos(p, &v);
    s16 ang = t84FaceAngle(p);
    pl = fn_801D0338(p, &v, ang);
    if (pl >= 0) {
        f32 dy = GetPlayerPosition(pl)->y - v.y;
        f32 a = JMAAtan2Radian(GetPlayerPosition(pl)->x - v.x, dy);
        s16 d = ang - (s16)(a * lbl_8053F208);
        if (lbl_8053F20C * JGeometry::TUtilf::abs(d) <= lbl_8053F1F0) {
            found = pl;
        }
    }
    return found;
}

static inline void t84FindPlayerTo(char* p, int& found) {
    s32 pl;
    found = -1;
    JGeometry::TVec3<f32> v;
    t84FrontPos(p, &v);
    s16 ang = t84FaceAngle(p);
    pl = fn_801D0338(p, &v, ang);
    if (pl >= 0) {
        f32 dy = GetPlayerPosition(pl)->y - v.y;
        f32 a = JMAAtan2Radian(GetPlayerPosition(pl)->x - v.x, dy);
        s16 d = ang - (s16)(a * lbl_8053F208);
        if (lbl_8053F20C * JGeometry::TUtilf::abs(d) <= lbl_8053F1F0) {
            found = pl;
        }
    }
}

// Aims at the nearest player, or straight ahead when there is none.
static inline void t84AimDir(char* p, const JGeometry::TVec3<f32>& pos, JGeometry::TVec2<f32>& dir) {
    s32 pl = t84FindPlayer(p);
    if (pl >= 0) {
        dir.set(GetPlayerPosition(pl)->x - pos.x, GetPlayerPosition(pl)->y - pos.y);
        if (dir.squared() <= JGeometry::TUtilf::epsilon()) {
            dir.set(1.0f, 0.0f);
        } else {
            t84Normalize(dir);
        }
    } else {
        s32 angle = (*(u32*)(p + 0x230) & 0x2000) ? 0x2000 : -0x2000;
        s16 ang = -angle;
        f32 rx = t84RotX(0.0f, 1.0f, ang);
        f32 ry = t84RotY(0.0f, 1.0f, ang);
        dir.set(rx, ry);
    }
}

static inline void t84ThrowBomb(char* p, s32 handle, const JGeometry::TVec3<f32>& pos, BOOL& ok) {
    char* a;
    if (handle >= 0 && (a = ActorPool_GetByHandle(GetActorPool(), handle)) != NULL) {
        JGeometry::TVec2<f32> dir;
        t84AimDir(p, pos, dir);
        s16 r = -(s16)(fn_801CD664(0xe39) - 0x71c);
        f32 rx = dir.x * JMASCos(r) - dir.y * JMASSin(r);
        f32 ry = dir.x * JMASSin(r) + dir.y * JMASCos(r);
        rx *= 2.4f;
        ry *= 2.4f;
        JGeometry::TVec3<f32> vel(rx, ry, 0.0f);
        *(JGeometry::TVec3<f32>*)(a + 0x3c) = vel;
        ok = TRUE;
    }
}

#pragma opt_propagation off
#pragma opt_lifetimes off
extern "C" BOOL fn_801D95F4(char* p) {
    JGeometry::TVec3<f32> pos;
    JGeometry::TVec2<f32> dir;
    f32 rx, ry;
    BOOL ok = FALSE;
    char* a;
    t84FrontPos(p, &pos);
    int id = Actor_CreateByID(GetActorPool(), 0x424f4942, *(s32*)(p + 4), &pos, 0, -1, -1);
    if (id >= 0 && (a = ActorPool_GetByHandle(GetActorPool(), id)) != NULL) {
        id = t84FindPlayer(p);
        if (id >= 0) {
            dir.set(GetPlayerPosition(id)->x - pos.x, GetPlayerPosition(id)->y - pos.y);
            if (dir.squared() <= JGeometry::TUtilf::epsilon()) {
                dir.set(1.0f, 0.0f);
            } else {
                t84Normalize(dir);
            }
        } else {
            s32 angle = (*(u32*)(p + 0x230) & 0x2000) ? 0x2000 : -0x2000;
            s16 ang = -angle;
            rx = t84RotX(0.0f, 1.0f, ang);
            ry = t84RotY(0.0f, 1.0f, ang);
            dir.set(rx, ry);
        }
        s16 r = -(s16)(fn_801CD664(0xe39) - 0x71c);
        rx = dir.x * JMASCos(r) - dir.y * JMASSin(r);
        ry = dir.x * JMASSin(r) + dir.y * JMASCos(r);
        rx *= 2.4f;
        ry *= 2.4f;
        JGeometry::TVec3<f32> vel(rx, ry, 0.0f);
        *(JGeometry::TVec3<f32>*)(a + 0x3c) = vel;
        ok = TRUE;
    }
    return ok;
}
#pragma opt_lifetimes reset
#pragma opt_propagation reset
#include "JSystem/JAudio/JASFakeMatchFSA.h"
