#include "types.h"
#define GAME_ACTOR_USE_SDK_VEC
#include "Game/Actor.h"
#include "Game/SinitPoolChain.h"
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JMath/JMath.h"
#include "JSystem/JGeometry/Box.h"

extern u8 lbl_8053AA81;
extern const u16 lbl_804642B0[];
extern const f32 lbl_8053C404;
extern const f32 lbl_8053C3E8;
static inline f32 zeldaScaledSpeed(const f32 distance) {
    return distance / lbl_8053C404;
}
static inline void zeldaMotionRate(f32* rate, const f32 distance) {
    *rate = distance / lbl_8053C404;
    if (*rate >= lbl_8053C3E8) *rate = lbl_8053C3E8;
}
static inline u8 zeldaPrepareBox(u8* p, JGeometry::TBox2<f32>& rect, u8 flag) {
    p[0x339] = flag;
    rect.set(*(JGeometry::TBox2<f32>*)(p + 0x60));
    rect.addPos(*(JGeometry::TVec2<f32>*)(p + 0xc));
    if (*(s32*)(p + 0x328) >= 8 || *(s32*)(p + 0x328) <= 4) flag = 0;
    else if (p[0x2f8] != 0) flag = 0;
    return flag;
}
static inline u8 zeldaGroundTile(u16 tile) {
    for (int i = 0; i < 8; i++) {
        if (tile == lbl_804642B0[i]) return 1;
    }
    return 0;
}

extern "C" void* fn_801F856C();
extern const f32 lbl_8053C3E4;
extern "C" void fn_801D22DC(u8*, s32, s32, s32);
extern "C" void fn_801D1F14(u8*, f32);
extern "C" void* fn_802D6A9C();
extern "C" void fn_802D7704(void*, s32, u8, s32);
extern "C" s32 fn_80230CFC(s32);
extern "C" void fn_80230AD4(s32);
extern "C" void fn_80230224(s32, s32);
extern "C" void fn_8023764C(s32, s32);
extern "C" void fn_80458880(void*, s32, s8);
extern "C" void fn_80230534(s32);
extern "C" void fn_8023077C();
extern "C" void fn_800FE3EC(void*, s32, void*, s32);
extern "C" void fn_8013CC50(s32, void*, s32, s32, s32, s32, s32, s32, f32);
extern "C" void* lbl_8053AF80;
extern "C" u8* lbl_8053AAF8;
extern "C" u8 lbl_8053AA80;
extern "C" s32 fn_801F7A08(void*, u32);
extern "C" void* fn_801F666C(void*, s32);
extern "C" void fn_801F31C4(void*, f32*);
extern int __float_epsilon[];
extern const f32 lbl_8053C3E0;
extern const f32 lbl_8053C3EC;
extern const f32 lbl_8053C3F0;
extern const f32 lbl_8053C400;
extern const f32 lbl_8053C410;
extern const f32 lbl_8053C414;
extern const f32 lbl_8053C418;
extern const f32 lbl_8053C3FC;
extern const f32 lbl_8053C41C;
extern const f32 lbl_8053C420;
extern const f32 lbl_8053C424;
extern const f32 lbl_8053C3E8;
extern "C" const char lbl_804642C0[];
extern "C" void v06__5ActorFv(void* self);
extern "C" void fn_801F02BC(void* self, const char* p, s32 a, void* tbl, s32 b, s32 c, s32 d, f32 e, f32 f);
extern "C" s32 Actor_CreateByID(void* mgr, u32 name, u32 id, void* pos, u32 arg5, s32 arg6, s32 arg7);
struct ZldaDrawParam {
    ZldaDrawParam() : m40(-1), m44(-1) {
        for (u8 i = 0; i < 16; i++) {
            mIdx[i] = i;
        }
    }
    void reset() {
        m40 = -1;
        m44 = 0;
        mMtx = NULL;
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
extern "C" void fn_80109534(u8* this_) {
    if (*(s32*)(this_ + 0x310) < 0) {
        s32 id = Actor_CreateByID(fn_801F856C(), 0x4C494D54, *(u32*)(this_ + 4), this_ + 0xC, 0, -1, -1);
        *(s32*)(this_ + 0x310) = id;
        if (*(s32*)(this_ + 0x310) < 0) {
            return;
        }
    }
    u8* o = (u8*)fn_801F666C(fn_801F856C(), *(s32*)(this_ + 0x310));
    if (o == 0) {
        *(s32*)(this_ + 0x310) = -1;
    } else {
        if (*(u8*)(this_ + 0x2f8) != 0 || *(s32*)(this_ + 0x328) == 0xc) {
            *(u8*)(o + 0x11d) = 1;
        } else {
            *(u8*)(o + 0x11d) = 0;
        }
        switch (*(s32*)(this_ + 0x328)) {
        case 0xc:
            if (*(s32*)(this_ + 0x358) < 8) {
                s32 v = *(s32*)(this_ + 0x108) + 2;
                *(s32*)(o + 0x250) = *(s32*)(this_ + 0x198);
                *(f32*)(o + 0x254) = lbl_8053C3FC;
                *(s32*)(o + 0x24c) = v;
            } else if (*(s32*)(this_ + 0x358) < 0xc) {
                s32 v = *(s32*)(this_ + 0x108);
                *(s32*)(o + 0x250) = *(s32*)(this_ + 0x198);
                *(f32*)(o + 0x254) = lbl_8053C3FC;
                *(s32*)(o + 0x24c) = v;
            } else {
                *(u8*)(o + 0x11d) = 0;
            }
            break;
        default: {
            s32 v = *(s32*)(this_ + 0x108);
            if (v != 0) {
                if (v == 4) {
                    *(s32*)(o + 0x250) = *(s32*)(this_ + 0x198);
                    *(f32*)(o + 0x254) = lbl_8053C3FC;
                    *(s32*)(o + 0x24c) = v;
                } else if (*(s32*)(this_ + 0x30c) < 0x2d && *(u8*)(this_ + 0x2f8) != 0) {
                    *(s32*)(o + 0x250) = *(s32*)(this_ + 0x198);
                    *(f32*)(o + 0x254) = lbl_8053C3FC;
                    *(s32*)(o + 0x24c) = v + 2;
                } else {
                    *(s32*)(o + 0x250) = *(s32*)(this_ + 0x198);
                    *(f32*)(o + 0x254) = lbl_8053C3FC;
                    *(s32*)(o + 0x24c) = v;
                }
            }
            break;
        }
        }
    }
}

extern "C" s32 fn_801096C8(u8* self, u32 state) {
    JGeometry::TVec3<f32> posCreate;
    JGeometry::TVec3<f32> posEffect;
    JGeometry::TVec3<f32> pos7;
    JGeometry::TVec3<f32> pos8;
    s32 actorId;
    *(u32*)(self + 0x32c) = *(u32*)(self + 0x328);
    *(u32*)(self + 0x328) = state;
    self[0x338] = 0;
    switch (state) {
    case 0: return 0;
    case 1:
        self[0x338] = 1;
        fn_801D22DC(self + 0x33c, 7, 2, 0);
        break;
    case 5: {
        actorId = *(s32*)(self + 0x16c);
        if (actorId != -1) fn_802D7704(fn_802D6A9C(), actorId, self[0x1a8], *(s32*)(self + 4));
        fn_801D22DC(self + 0x33c, 2, 2, 0);
        break;
    }
    case 6:
        fn_801D22DC(self + 0x33c, 2, 2, 0);
        break;
    case 7: {
        pos7 = *(JGeometry::TVec3<f32>*)(self + 0xc);
        pos7.y += lbl_8053C3E4;
        fn_8013CC50(*(s32*)(self + 4), &pos7, 0x33a, 0, 0, 0, 0, 1, lbl_8053C3E8);
        fn_801D22DC(self + 0x33c, 9, 0, 0);
        break;
    }
    case 8: {
        pos8 = *(JGeometry::TVec3<f32>*)(self + 0xc);
        pos8.y += lbl_8053C3E4;
        fn_8013CC50(*(s32*)(self + 4), &pos8, 0x33a, 0, 0, 0, 0, 1, lbl_8053C3E8);
        fn_801D22DC(self + 0x33c, 2, 2, 0);
        break;
    }
    case 9:
        fn_801D22DC(self + 0x33c, fn_80230CFC(*(s32*)(self + 0x300)), 2, 0);
        break;
    case 10:
        fn_801D22DC(self + 0x33c, fn_80230CFC(*(s32*)(self + 0x300)), 2, 0);
        break;
    case 11:
        fn_801D22DC(self + 0x33c, *(s32*)(self + 0x98) + 10, 0, 0);
        self[0x2f8] = 1;
        break;
    case 12:
        fn_801D22DC(self + 0x33c, 4, 0, 0);
        fn_80458880(lbl_8053AF80, 10, (s8)*(s32*)(self + 0x300));
        for (s32 i = 0; i < 4; ++i) fn_80230AD4(i);
        break;
    case 13: {
        for (s32 i = 0; i < 4; ++i) {
            fn_80230224(i, 0);
            if (lbl_8053AAF8[0x82] & (u8)(1 << i)) fn_8023764C(i, 0);
        }
        actorId = *(s32*)(self + 0x310);
        if (actorId >= 0) {
            u8* obj = (u8*)fn_801F666C(fn_801F856C(), actorId);
            if (obj && *(u32*)(obj + 0x1a0) == 0x4c494d54) obj[0x11c] = 0;
        }
        *(s32*)(self + 0x308) = 0;
        *(s32*)(self + 0x310) = -1;
        return 1;
    }
    case 14:
        fn_801D22DC(self + 0x33c, 2, 2, 0);
        lbl_8053AA80 = 0;
        *(s32*)(self + 0x108) = 4;
        self[0x2f8] = 1;
        *(s32*)(self + 0x30c) = 0;
        *(s32*)(self + 0x310) = Actor_CreateByID(fn_801F856C(), 0x4c494d54, *(u32*)(self + 4), self + 0xc, 0, -1, -1);
        break;
    case 15: {
        if (*(s32*)(self + 0x2fc) > 0 && *(s32*)(self + 0x320) == 0) {
            posCreate = *(JGeometry::TVec3<f32>*)(self + 0xc);
            fn_800FE3EC(self + 0x230, *(s32*)(self + 0x2fc), &posCreate, *(s32*)(self + 4));
        }
        fn_8023077C();
        posEffect = *(JGeometry::TVec3<f32>*)(self + 0xc);
        posEffect.y += lbl_8053C3E4;
        fn_8013CC50(*(s32*)(self + 4), &posEffect, 0x33a, 0, 0, 0, 0, 1, lbl_8053C3E8);
        break;
    }
    case 16:
        fn_80230534(0);
        fn_801D22DC(self + 0x33c, 7, 2, 0);
        self[0x338] = 1;
        *(s32*)(self + 0x318) = 0;
        break;
    case 17:
        self[0x338] = 1;
        break;
    default: return 0;
    }
    fn_801D1F14(self + 0x33c, lbl_8053C3E0);
    return 1;
}

extern "C" s32 fn_80109AE0(char* self, f32* out) {
    out[2] = 0.0f;
    out[1] = 0.0f;
    out[0] = 0.0f;
    s32 id = fn_801F7A08(fn_801F856C(), 0x43495243);
    if (id < 0) return 0;
    char* o = (char*)fn_801F666C(fn_801F856C(), id);
    if (o == 0) return 0;
    if (*(u8*)(o + 0x11c) == 0) return 0;
    if (*(s32*)(self + 4) != *(s32*)(o + 4)) return 0;
    f32 a[4], b[4];
    fn_801F31C4(self, a);
    fn_801F31C4(o, b);
    f32 bx = b[0];
    f32 by = b[1];
    by += lbl_8053C410;
    bx += lbl_8053C410;
    b[0] = bx;
    b[1] = by;
    b[2] += lbl_8053C3EC;
    b[3] += lbl_8053C3EC;
    f32 a0 = a[0], a1 = a[1], a2 = a[2], a3 = a[3];
    if (a0 <= b[0]) a0 = b[0];
    if (a1 <= b[1]) a1 = b[1];
    if (a2 >= b[2]) a2 = b[2];
    if (a3 >= b[3]) a3 = b[3];
    bool hit = false;
    if (a2 >= a0 && a3 >= a1) hit = true;
    if (hit) {
        JGeometry::TVec3<f32> p;
        p = *(JGeometry::TVec3<f32>*)(o + 0xc);
        Vec* v = (Vec*)out;
        f32 dx = *(f32*)(self + 0xc) - p.x;
        f32 dy = *(f32*)(self + 0x10) - p.y;
        out[0] = dx;
        out[1] = dy;
        out[2] = 0.0f;
        ((JGeometry::TVec3<f32>*)out)->normalize();
        ((JGeometry::TVec3<f32>*)out)->scale(lbl_8053C418);
        return 1;
    }
    return 0;
}

extern "C" void fn_80109D78(u8* this_) {
    v06__5ActorFv(this_);
    struct {
        s32 a;
        s32 b;
        s32 c;
        u8 d[11];
        s32 e;
        u8 f[3];
        s32 g;
        s32 h;
        s32 i;
    } st;
    u8 tbl[16];
    st.a = -1;
    st.b = -1;
    for (u8 i = 0; i < 0x10; i += 8) {
        tbl[(u8)(i + 0)] = (u8)(i + 0);
        tbl[(u8)(i + 1)] = (u8)(i + 1);
        tbl[(u8)(i + 2)] = (u8)(i + 2);
        tbl[(u8)(i + 3)] = (u8)(i + 3);
        tbl[(u8)(i + 4)] = (u8)(i + 4);
        tbl[(u8)(i + 5)] = (u8)(i + 5);
        tbl[(u8)(i + 6)] = (u8)(i + 6);
        tbl[(u8)(i + 7)] = (u8)(i + 7);
    }
    st.a = -1;
    st.b = 0;
    st.c = 0;
    st.d[0] = 0;
    st.d[1] = 0;
    st.d[2] = 0;
    st.d[3] = 1;
    st.d[4] = 1;
    st.d[5] = 0;
    st.d[6] = 0;
    st.d[7] = 0;
    st.d[8] = 0;
    st.d[9] = 0;
    st.d[10] = 1;
    st.e = 3;
    st.f[0] = 1;
    st.f[1] = 0;
    st.f[2] = 0;
    st.g = -1;
    st.h = 0;
    st.i = 2;
    if (*(u8*)(this_ + 0x2f8) != 0) {
        f32 x = (f32)(*(s32*)(this_ + 0x30c) * 60);
        ((u8*)&st.a)[3] = (u8)(s32)(lbl_8053C41C * JMath::sincosTable_.sinLap(x));
    }
    if (*(s32*)(this_ + 0x320) == 0) {
        fn_801F02BC(this_, lbl_804642C0, *(s32*)(this_ + 0x34c) + 0x218, tbl, 0x407, 0, 0, lbl_8053C3E8, lbl_8053C3E8);
    } else {
        fn_801F02BC(this_, lbl_804642C0, *(s32*)(this_ + 0x34c) + 0x9b, tbl, 0x407, 0, 0, lbl_8053C3E8, lbl_8053C3E8);
    }
}

extern "C" void v03__5ActorFv(void* self);
extern "C" s32 fn_801F26CC(void*,const void*);
extern "C" void fn_8022FEB8(void*,s32,s32,s32,s32);
extern "C" s32 fn_8022FD8C(s32);
extern "C" u32 fn_8022C5EC(s32,u32);
extern "C" u8 fn_8038AD24(s32,s32,s32,s32,void*,s32);
extern "C" void fn_8022FE80(s32,s32,s32,s32,s32);
extern "C" void fn_801EEC98(void*,s32,void*,s32*,f32*,s32*,s32,s32);
extern "C" u8 fn_8022F514(s32);
extern "C" void fn_8022FF8C(s32,void*,s32,s32,s32,s32);
extern "C" u8 fn_80388CAC(s32,s32);
extern "C" void fn_8030C210(void*,void*);
extern "C" u8 fn_8022D75C(s32);
extern "C" s32 fn_8023E10C(s32);
extern "C" s32 fn_8023DE58(s32);
extern "C" u8 fn_802DCD0C(void*);
extern "C" void fn_801CD950(f32*,f32,f32);
extern "C" void* fn_8023E724(s32);
extern "C" u8 fn_801D208C(void*);
extern "C" void fn_801D1C18(void*);
extern "C" s32 fn_800FDEA0(void*,void*,void*,s32*,s16*,s32,f32);
extern "C" s32 ClassifyBamAngleToQuadrant(u16);
extern "C" void fn_80239914(void*,s32,s32);
extern "C" u32 fn_8022C52C(s32,u32);
extern "C" u16 fn_8022461C(void*,s32);
extern "C" void fn_801F2618(void*,void*,s32);
extern "C" u8* lbl_8053AB10;
extern const char lbl_80464204[];
extern const u16 lbl_804642B0[];
extern const f32 lbl_8053C430;
extern const f32 lbl_8053C434;
extern const f32 lbl_8053C438;
extern const f32 lbl_8053C404;
extern const f32 lbl_8053C408;
extern const f32 lbl_8053C40C;
extern const f32 lbl_8053C3F4;
extern const f32 lbl_8053C3F8;
#pragma opt_common_subs off
extern "C" void fn_80109FA4(u8* p) {
 JGeometry::TBox2<f32> rect;
 JGeometry::TVec3<f32> probe;
 JGeometry::TVec3<f32> push;
 JGeometry::TVec3<f32> create;
 JGeometry::TVec3<f32> interact;
 JGeometry::TVec3<f32> interact16;
 JGeometry::TVec3<f32> interact5;
 JGeometry::TBox2<f32> rect5;
 JGeometry::TVec3<f32> pos4;
 JGeometry::TVec3<f32> pos9;
 JGeometry::TVec3<f32> pos10;
 JGeometry::TVec3<f32> railPos;
 JGeometry::TVec3<f32> railVel;
 f32 distance1;
 s32 unk1, anim1;
 f32 distance2;
 s32 unk2, anim2, room, face;
 u16 angle2;
 s16 angle;
 s32 player;
 u8 canHit;
 v03__5ActorFv(p);
 (*(f32*)(p+0x330))=lbl_8053C3E8;
 canHit=zeldaPrepareBox(p,rect,1);
 if(canHit && fn_801F26CC(p,lbl_80464204)>=0) {
   (*(s32*)(p+0x108))-=2;
   if((*(s32*)(p+0x108))>0) fn_801096C8(p,11);
 }
 if((*(s32*)(p+0x328))>=5 && (*(s32*)(p+0x328))<=7){
   rect5.set(*(JGeometry::TBox2<f32>*)(p+0x60));rect5.addPos(*(JGeometry::TVec2<f32>*)(p+0xc));
   fn_8022FEB8(&rect5,(*(s32*)(p+4)),(*(s32*)(p+0x198)),0,0);
   player=fn_8022FD8C((*(s32*)(p+0x198)));
   if(player<0) player=-1;
   else if(!(lbl_8053AAF8[0x82]&(u8)(1<<player))) player=-1;
   else if(!fn_8022C5EC(player,0x120)) player=-1;
   else {s32 handleinteract5=*(s32*)(p+0x198); s32 roominteract5=*(s32*)(p+4);interact5=(*(JGeometry::TVec3<f32>*)(p+0xc));if(!fn_8038AD24(player,0x170,handleinteract5,roominteract5,&interact5,0x20)) player=-1;}
   if(player>=0){(*(s32*)(p+0x304))=player;fn_801096C8(p,3);}
 }
 if((*(u8*)(p+0x2f8))){
   (*(s32*)(p+0x30c))++;
   if((*(s32*)(p+0x30c))>=300){(*(u8*)(p+0x2f8))=0;(*(s32*)(p+0x30c))=0;}
 }
 switch((*(s32*)(p+0x328))){
 case 0:
   if((*(s32*)(p+0x2fc))>0 && (*(s32*)(p+0x320))==1){create=(*(JGeometry::TVec3<f32>*)(p+0xc));fn_800FE3EC(p+0x230,(*(s32*)(p+0x2fc)),&create,(*(s32*)(p+4)));}
   fn_801096C8(p,1);break;
 case 1:
   if(lbl_8053AA81){
      if((*(s32*)(p+0x328))==1){
        fn_8022FE80(0,(*(s32*)(p+4)),(*(s32*)(p+0x198)),0,0);
        if(fn_8022FD8C((*(s32*)(p+0x198)))>=0){
          s32 handlepos4=*(s32*)(p+0x198); s32 roompos4=*(s32*)(p+4);pos4=(*(JGeometry::TVec3<f32>*)(p+0xc));
          if(fn_8038AD24(0,0x170,handlepos4,roompos4,&pos4,0x28)){lbl_8053AA81=0;fn_801096C8(p,4);}
        }
      }
   }else{
     fn_801EEC98(p,(*(s32*)(p+0x198)),&face,&anim1,&distance1,&unk1,0,1);
     if(anim1>=0 && !(distance1>lbl_8053C430)){
       switch((*(s32*)(p+0x328))){case 1:
         if(anim1>=0 && anim1+5!=(*(s32*)(p+0x344))){fn_801D22DC(p+0x33c,anim1+5,2,0);fn_801D1F14(p+0x33c,lbl_8053C3E0);}
         break;default:break;
       }
     }
     switch((*(s32*)(p+0x320))){
     case 0:
       fn_8022FEB8(&rect,(*(s32*)(p+4)),(*(s32*)(p+0x198)),1,0);
       player=fn_8022FD8C((*(s32*)(p+0x198)));
       if(player>=0 && !fn_8022F514(player)){
         s32 handleinteract=*(s32*)(p+0x198); s32 roominteract=*(s32*)(p+4);interact=(*(JGeometry::TVec3<f32>*)(p+0xc));
         if(fn_8038AD24(player,0x230,handleinteract,roominteract,&interact,0x28)){(*(s32*)(p+0x300))=player;fn_801096C8(p,2);}
       }break;
     case 1:break;
     }
   }break;
 case 2:
   fn_8022FF8C((*(s32*)(p+0x300)),&rect,(*(s32*)(p+4)),(*(s32*)(p+0x198)),1,0);
   if(fn_80388CAC((*(s32*)(p+0x300)),(*(s32*)(p+0x198)))) fn_801096C8(p,5);
   break;
 case 3:
   fn_8022FF8C((*(s32*)(p+0x304)),&rect,(*(s32*)(p+4)),(*(s32*)(p+0x198)),1,0);
   if(fn_80388CAC((*(s32*)(p+0x304)),(*(s32*)(p+0x198)))) fn_801096C8(p,(*(s32*)(p+0x32c)));
   break;
 case 4:{
   fn_8030C210(*(void**)(lbl_8053AB10+0x24),p+0xc);
   u8* c=*(u8**)(lbl_8053AB10+0x24);
   if(!c[0x840]){
     c[0x840]=1;*(f32*)(c+0x844)=*(f32*)(c+0x84c)=(*(f32*)(p+0xc));*(f32*)(c+0x848)=*(f32*)(c+0x850)=(*(f32*)(p+0x10));
     *(f32*)(c+0x854)=lbl_8053C434;*(f32*)(c+0x1d4)=lbl_8053C438;*(f32*)(c+0x1d8)=lbl_8053C438;
   }
   fn_8022FE80(0,(*(s32*)(p+4)),(*(s32*)(p+0x198)),0,0);
   if(fn_80388CAC(0,(*(s32*)(p+0x198)))){lbl_8053AA81=0;fn_801096C8(p,1);}
 }break;
 case 5:{
   if((*(s32*)(p+0x300))<0){fn_801096C8(p,1);break;}
   if((u8)((Actor*)p)->v11()){fn_801096C8(p,15);break;}
   player=(*(s32*)(p+0x300));
   if(player<0) break;
   if(fn_802DCD0C(fn_802D6A9C())){fn_801096C8(p,9);break;}
   if(fn_8022D75C(player)){
      if(fn_8023E10C(player)==8){fn_801096C8(p,7);break;}
      (*(s32*)(p+4))=fn_8023DE58(player);(*(u8*)(p+0x339))=0;fn_801096C8(p,10);break;
   }
   angle2=0;anim2=0;unk2=0;distance2=lbl_8053C3E0;
   fn_801EEC98(p,(*(s32*)(p+0x198)),&angle2,&anim2,&distance2,&unk2,player,2);
   if(distance2>=lbl_8053C400) fn_801CD950((f32*)(p+0x334),lbl_8053C404,lbl_8053C408);
   else fn_801CD950((f32*)(p+0x334),lbl_8053C3E0,lbl_8053C40C);
   (*(f32*)(p+0x3c))=(*(f32*)(p+0x334))*JMath::sincosTable_.sinShort(angle2);
   (*(f32*)(p+0x40))=(*(f32*)(p+0x334))*JMath::sincosTable_.cosShort(angle2);
   (*(JGeometry::TVec3<f32>*)(p+0xc)).add((*(JGeometry::TVec3<f32>*)(p+0x3c)));
   (*(f32*)(p+0x330))=zeldaScaledSpeed(PSVECMag((Vec*)(p+0x3c)));
 if((*(f32*)(p+0x330))>=lbl_8053C3E8) (*(f32*)(p+0x330))=lbl_8053C3E8;
   if(anim2>=0 && anim2!=(*(s32*)(p+0x344))){fn_801D22DC(p+0x33c,anim2,2,0);fn_801D1F14(p+0x33c,lbl_8053C3E0);}
   break;}
 case 7:
   if((*(s32*)(p+0x300))<0) fn_801096C8(p,1);
   if(!fn_8022D75C((*(s32*)(p+0x300))) && (*(s32*)(p+4))==fn_8023DE58((*(s32*)(p+0x300)))) fn_801096C8(p,8);
   break;
 case 8:
   if((*(s32*)(p+0x300))<0) fn_801096C8(p,1);
   (*(s32*)(p+0x314))++;if((*(s32*)(p+0x314))>=15){(*(s32*)(p+0x314))=0;fn_801096C8(p,5);}break;
 case 9:
   if((*(s32*)(p+0x300))>=0){
     (*(u8*)(p+0x339))=0;pos9=*(JGeometry::TVec3<f32>*)fn_8023E724((*(s32*)(p+0x300)));(*(s32*)(p+0x98))=fn_80230CFC((*(s32*)(p+0x300)));
     switch((*(s32*)(p+0x98))){case 0:pos9.x-=lbl_8053C3EC;break;case 1:pos9.x+=lbl_8053C3EC;break;case 2:pos9.y-=lbl_8053C3EC;break;case 3:pos9.y+=lbl_8053C3EC;break;}
     (*(f32*)(p+0x330))=lbl_8053C3F0;
     fn_801CD950((f32*)(p+0xc),pos9.x,lbl_8053C3F8);fn_801CD950((f32*)(p+0x10),pos9.y,lbl_8053C3F8);
   }
   if(!fn_802DCD0C(fn_802D6A9C())) fn_801096C8(p,5);break;
 case 10:
   (*(s32*)(p+4))=fn_8023DE58((*(s32*)(p+0x300)));
   if((*(s32*)(p+0x300))>=0){
     (*(u8*)(p+0x339))=0;pos10=*(JGeometry::TVec3<f32>*)fn_8023E724((*(s32*)(p+0x300)));(*(s32*)(p+0x98))=fn_80230CFC((*(s32*)(p+0x300)));
     switch((*(s32*)(p+0x98))){case 0:pos10.x-=lbl_8053C3EC;break;case 1:pos10.x+=lbl_8053C3EC;break;case 2:pos10.y-=lbl_8053C3EC;break;case 3:pos10.y+=lbl_8053C3EC;break;}
     (*(f32*)(p+0x330))=lbl_8053C3F0;
     player=fn_8023E10C((*(s32*)(p+0x300)));
     s32 actual=fn_8023DE58((*(s32*)(p+0x300)));
     if(actual==player) (*(JGeometry::TVec3<f32>*)(p+0xc)).set(pos10);
     else{fn_801CD950((f32*)(p+0xc),pos10.x,lbl_8053C3F4);fn_801CD950((f32*)(p+0x10),pos10.y,lbl_8053C3F4);}
   }
   if(!fn_8022D75C((*(s32*)(p+0x300)))) fn_801096C8(p,5);break;
 case 11:if(fn_801D208C(p+0x33c)) fn_801096C8(p,(*(s32*)(p+0x32c)));break;
 case 12:if(fn_801D208C(p+0x33c)){(*(s32*)(p+0x308))++;if((*(s32*)(p+0x308))>=90) fn_801096C8(p,13);}break;
 case 13:fn_801D1C18(p+0x33c);if(lbl_8053AA80)fn_801096C8(p,14);break;
 case 14:if((*(s32*)(p+0x300))<0)fn_801096C8(p,1);else fn_801096C8(p,5);break;
 case 15:{
   (*(s32*)(p+0x318))++;
   if((*(s32*)(p+0x318))<15){
     u8 done;
     if((*(s32*)(p+0x2fc))<=0) done=1;
     else {
       angle=0;railVel.setAll(lbl_8053C3E0);room=(*(s32*)(p+4));railPos=(*(JGeometry::TVec3<f32>*)(p+0xc));
       if(fn_800FDEA0(p+0x230,&railPos,&railVel,&room,&angle,0x200,lbl_8053C3E8)==3) done=1;
       else{
         (*(JGeometry::TVec3<f32>*)(p+0x3c)).set(railVel);(*(JGeometry::TVec3<f32>*)(p+0xc)).add((*(JGeometry::TVec3<f32>*)(p+0x3c)));
         s32 q=ClassifyBamAngleToQuadrant((u16)angle);
         if(q>=0 && q!=(*(s32*)(p+0x344))){fn_801D22DC(p+0x33c,q,2,0);fn_801D1F14(p+0x33c,lbl_8053C3E0);}
         done=0;
       }
     }
     if(done)fn_801096C8(p,16);
   }
 }break;
 case 16:{
   fn_8022FEB8(&rect,(*(s32*)(p+4)),(*(s32*)(p+0x198)),1,0);
   (*(s32*)(p+0x31c))=fn_8022FD8C((*(s32*)(p+0x198)));
   if((*(s32*)(p+0x31c))>=0 && (lbl_8053AAF8[0x82]&(u8)(1<<(*(s32*)(p+0x31c))))){
     s32 handleinteract16=*(s32*)(p+0x198); s32 roominteract16=*(s32*)(p+4);interact16=(*(JGeometry::TVec3<f32>*)(p+0xc));
     if(fn_8038AD24((*(s32*)(p+0x31c)),0x16e,handleinteract16,roominteract16,&interact16,0x28))fn_801096C8(p,17);
   }break;}
 case 17:
   fn_8022FF8C((*(s32*)(p+0x31c)),&rect,(*(s32*)(p+4)),(*(s32*)(p+0x198)),1,0);
   if(fn_80388CAC((*(s32*)(p+0x31c)),(*(s32*)(p+0x198))))fn_801096C8(p,16);break;
 }
 if((*(u8*)(p+0x338)))fn_80239914(&rect,(*(s32*)(p+4)),(*(s32*)(p+0x198)));
 if((*(u8*)(p+0x339)) && !fn_8022C52C((*(s32*)(p+0x300)),0x400)){
   u16 tile=fn_8022461C(p+0xc,(*(s32*)(p+4)));
   u8 found=zeldaGroundTile(tile);
   if(!found)fn_801F2618(p,&probe,0);
 }
 push.setAll(lbl_8053C3E0);
 if((u8)fn_80109AE0((char*)p,(f32*)&push))(*(JGeometry::TVec3<f32>*)(p+0xc)).add(push);
 (*(f32*)(p+0x36c))=(*(f32*)(p+0x330));fn_801D1C18(p+0x33c);fn_80109534(p);
 fn_8030C210(*(void**)(lbl_8053AB10+0x24),p+0xc);
 if((*(s32*)(p+0x108))==0 && (*(s32*)(p+0x328))<12 && !(*(u8*)(p+0x2f8)))fn_801096C8(p,12);
}
#pragma opt_common_subs reset
extern "C" void v01__5ActorFv(void* this_);
extern "C" void fn_801D2608(u8* a, const char* b, s32 c);
extern "C" void fn_801D22DC(u8* a, s32 b, s32 c, s32 d);
extern "C" void fn_801D1F14(u8* a, f32 b);
extern "C" void* fn_802D6A9C(void);
extern "C" void fn_802D7440(void* a, s32 b);
extern "C" void* fn_801F856C(void);
extern "C" s32 Actor_CreateByID(void* mgr, u32 name, u32 id, void* pos, u32 arg5, s32 arg6, s32 arg7);
extern "C" const char lbl_8049CEA8[];
extern "C" const char lbl_8049CE70[];
extern "C" const f32 lbl_8053C3E0;
extern "C" const f32 lbl_8053C43C;
extern "C" const f32 lbl_8053C440;
extern "C" void fn_8010AE10(u8* this_) {
    v01__5ActorFv(this_);
    *(s32*)(this_ + 0x320) = *(s32*)(this_ + 0x90) & 0x1f;
    *(s32*)(this_ + 0x324) = (*(s32*)(this_ + 0x90) >> 4) & 0x1f;
    *(s32*)(this_ + 0x2fc) = (*(s32*)(this_ + 0x90) >> 8) & 0xff;
    *(f32*)(this_ + 0x60) = lbl_8053C43C;
    *(f32*)(this_ + 0x64) = lbl_8053C43C;
    *(f32*)(this_ + 0x68) = lbl_8053C440;
    *(f32*)(this_ + 0x6C) = lbl_8053C440;
    *(f32*)(this_ + 0x70) = lbl_8053C43C;
    *(f32*)(this_ + 0x74) = lbl_8053C43C;
    *(f32*)(this_ + 0x78) = lbl_8053C440;
    *(f32*)(this_ + 0x7C) = lbl_8053C440;
    *(f32*)(this_ + 0x80) = lbl_8053C43C;
    *(f32*)(this_ + 0x84) = lbl_8053C43C;
    *(f32*)(this_ + 0x88) = lbl_8053C440;
    *(f32*)(this_ + 0x8C) = lbl_8053C440;
    *(s32*)(this_ + 0x108) = 4;
    *(s32*)(this_ + 0xB8) = 2;
    *(u8*)(this_ + 0x11E) = 1;
    if (*(s32*)(this_ + 0x320) == 0) {
        fn_801D2608(this_ + 0x33C, lbl_8049CEA8, 0xe);
    } else {
        fn_801D2608(this_ + 0x33C, lbl_8049CE70, 0xe);
    }
    fn_801D22DC(this_ + 0x33C, 2, 2, 0);
    fn_801D1F14(this_ + 0x33C, lbl_8053C3E0);
    fn_802D7440(fn_802D6A9C(), 0);
    s32 id = Actor_CreateByID(fn_801F856C(), 0x4C494D54, *(u32*)(this_ + 4), this_ + 0xC, 0, -1, -1);
    *(s32*)(this_ + 0x310) = id;
}

extern "C" void __dt__5ActorFv(void* this_, int flag);
extern "C" void __dl__FPv(void* p);
extern "C" void __ct__5ActorFv(void* this_);
extern "C" void fn_801D267C(void* anim);
extern void* lbl_8049CEE0[];
extern void* lbl_8049CC34[];
extern u8 lbl_8053AA81;
extern const f32 lbl_8053C3E8;
extern "C" void* fn_8010AF3C(u8* self, s16 deleting) {
    if (self) {
        *(void***)(self) = lbl_8049CEE0;
        lbl_8053AA81 = 0;
        if (self + 0x33c) {
            if (self + 0x360) {
                *(void***)(self + 0x360) = lbl_8049CC34;
            }
        }
        __dt__5ActorFv(self, 0);
        if (deleting > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

extern "C" void* fn_8010AFC4(u8* self) {
    __ct__5ActorFv(self);
    *(void***)(self) = lbl_8049CEE0;
    *(u8*)(self + 0x2f8) = 0;
    *(s32*)(self + 0x2fc) = 0;
    *(s32*)(self + 0x300) = -1;
    *(s32*)(self + 0x304) = -1;
    *(s32*)(self + 0x308) = 0;
    *(s32*)(self + 0x30c) = 0;
    *(s32*)(self + 0x310) = -1;
    *(s32*)(self + 0x314) = 0;
    *(s32*)(self + 0x31c) = -1;
    *(s32*)(self + 0x320) = 0;
    *(s32*)(self + 0x324) = 0;
    *(s32*)(self + 0x328) = 0;
    *(s32*)(self + 0x32c) = 0;
    *(f32*)(self + 0x330) = lbl_8053C3E8;
    *(f32*)(self + 0x334) = lbl_8053C3E0;
    *(u8*)(self + 0x338) = 1;
    *(u8*)(self + 0x339) = 1;
    fn_801D267C(self + 0x33c);
    return self;
}

