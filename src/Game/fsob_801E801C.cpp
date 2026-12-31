// Game TU 801E801C-801E9AFC (FSOB). Function bodies adapted from EverydaySimpleDev/FSA-Decomp (CC0).
// Only functions that re-verify byte-exact are included; the rest remain asm.
#include "types.h"
#include <dolphin/gx.h>
#include "JSystem/JMath/JMath.h"
#include "JSystem/JGeometry/Util.h"
#include "JSystem/JGeometry/Vec.h"

extern "C" void __dt__5ActorFv(void* this_, int flag);
extern "C" void __dl__FPv(void* this_);
extern "C" void ReleaseEmitter(void* handle);
extern void* lbl_804A5568[];
extern void* lbl_804A4808[];
extern void* lbl_8049CC34[];
extern "C" void* fn_801E9AFC();
extern "C" void fn_801EA344(void*);
extern "C" void fn_801EA304(void*);
extern "C" f32 fn_801CD6D8(f32, f32, f32, f32, f32);
extern "C" void fn_801E8B1C(void*, f32*, s32, s32, f32, f32);
extern "C" void fn_801EA108(void* mgr, void* pos, s32 a, f32 r);
extern "C" void Camera_AddFocusPoint(void* mgr, void* pos);
extern "C" u8 Actor_HitOverlappingPlayers(void* this_, s32 a, s32 b, s32 c);
extern "C" s32 Actor_FindTouchingFire(void* this_);
extern "C" void* GetParticleSystem();
extern "C" void forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(void* mgr, void* emitter);
extern "C" void* SpawnParticleEffect(u32 id, void* pos, s32 type, s32 p4, s32 p5, u32 p6, u32 p7, u32 p8, f32 f);
extern "C" void ItemBase_Init(void* this_);
extern "C" void fn_801D0F40(char* p);
extern "C" void __construct_array(void* ptr, void* ctor, void* dtor, u32 size, u32 n);
extern "C" void __ct__Q29JGeometry8TVec2_f_Fv();
extern f32 lbl_8053F5FC;
extern f32 lbl_8053F600;
extern f32 lbl_8053F604;
extern f32 lbl_8053F608;
extern f32 lbl_8053F60C;
extern f32 lbl_8053F610;
extern f64 lbl_8053F618;
struct Fsob8B10 { u8 pad[0x24]; void* m24; };
extern Fsob8B10* gGraphicsMgr;

#include "Game/FsobPath.h"

#pragma opt_propagation off
#pragma opt_common_subs off
static inline void fsobSample(char* p, u8 seg, u8 step, f32& outX, f32& outY) {
char* q=p+seg*8;
f32 x,y;
switch (step) {
case 0: x=*(f32*)(q+0x2b0); y=*(f32*)(q+0x2b4); break;
case 16: x=*(f32*)(q+0x2b8); y=*(f32*)(q+0x2bc); break;
default: {
 f32 t, x2, x0, x3, x1;
 f32 y0,y1,y2,y3;
 if (seg==0) { x0=*(f32*)(p+0x2b0); y0=*(f32*)(p+0x2b4); }
 else { x0=*(f32*)(q+0x2a8); y0=*(f32*)(q+0x2ac); }
 u8 n=*(u8*)(p+0x2ad);
 x2=*(f32*)(q+0x2b8); y2=*(f32*)(q+0x2bc);
 x1=*(f32*)(q+0x2b0); y1=*(f32*)(q+0x2b4);
 if(seg==n-2) { x3=x2; y3=y2; } else { x3=*(f32*)(q+0x2c0); y3=*(f32*)(q+0x2c4); }
 t=0.0625f*(f32)step;
 y=fn_801CD6D8(y0,y1,y2,y3,t);
 x=fn_801CD6D8(x0,x1,x2,x3,t);
 break;
}}
outX=x;outY=y;
}
static inline void fsobSampleP(char* p, u8 seg, u8 step, f32& outX, f32& outY) {
char* q=p+seg*8;
const f32* px1=(const f32*)(q+0x2b0); const f32* py1=(const f32*)(q+0x2b4);
const f32* px2=(const f32*)(q+0x2b8); const f32* py2=(const f32*)(q+0x2bc);
const f32* px0=(const f32*)(q+0x2a8); const f32* py0=(const f32*)(q+0x2ac);
const f32* px3=(const f32*)(q+0x2c0); const f32* py3=(const f32*)(q+0x2c4);
f32 x,y;
switch (step) {
case 0: x=*px1; y=*py1; break;
case 16: x=*px2; y=*py2; break;
default: {
 f32 t, x2, x0, x3, x1;
 f32 y0,y1,y2,y3;
 if (seg==0) { x0=*(f32*)(p+0x2b0); y0=*(f32*)(p+0x2b4); }
 else { x0=*px0; y0=*py0; }
 u8 n=*(u8*)(p+0x2ad);
 x2=*px2; y2=*py2;
 x1=*px1; y1=*py1;
 if(seg==n-2) { x3=x2; y3=y2; } else { x3=*px3; y3=*py3; }
 t=0.0625f*(f32)step;
 y=fn_801CD6D8(y0,y1,y2,y3,t);
 x=fn_801CD6D8(x0,x1,x2,x3,t);
 break;
}}
outX=x;outY=y;
}
#pragma opt_common_subs reset
#pragma opt_propagation reset

#define FSOB_C(i, o) (*(f32*)(p + ((i) * 8 + (o))))
static inline void fsobSampleC(char* p, u8 seg, u8 step, f32& outX, f32& outY) {
f32 x,y;
switch (step) {
case 0: x=FSOB_C(seg,0x2b0); y=FSOB_C(seg,0x2b4); break;
case 16: x=FSOB_C(seg,0x2b8); y=FSOB_C(seg,0x2bc); break;
default: {
 f32 t, x2, x0, x3, x1;
 f32 y0,y1,y2,y3;
 if (seg==0) { x0=*(f32*)(p+0x2b0); y0=*(f32*)(p+0x2b4); }
 else { x0=FSOB_C(seg,0x2a8); y0=FSOB_C(seg,0x2ac); }
 u8 n=*(u8*)(p+0x2ad);
 x2=FSOB_C(seg,0x2b8); y2=FSOB_C(seg,0x2bc);
 x1=FSOB_C(seg,0x2b0); y1=FSOB_C(seg,0x2b4);
 if(seg==n-2) { x3=x2; y3=y2; } else { x3=FSOB_C(seg,0x2c0); y3=FSOB_C(seg,0x2c4); }
 t=0.0625f*(f32)step;
 y=fn_801CD6D8(y0,y1,y2,y3,t);
 x=fn_801CD6D8(x0,x1,x2,x3,t);
 break;
}}
outX=x;outY=y;
}

static inline void fsobSampleQ(char* p, u8 seg, u8 step, const f32* px1, const f32* py1, const f32* px2, const f32* py2,
                               const f32* px0, const f32* py0, const f32* px3, const f32* py3, f32& outX, f32& outY) {
f32 x,y;
switch (step) {
case 0: x=*px1; y=*py1; break;
case 16: x=*px2; y=*py2; break;
default: {
 f32 t, x2, x0, x3, x1;
 f32 y0,y1,y2,y3;
 if (seg==0) { x0=*(f32*)(p+0x2b0); y0=*(f32*)(p+0x2b4); }
 else { x0=*px0; y0=*py0; }
 u8 n=*(u8*)(p+0x2ad);
 x2=*px2; y2=*py2;
 x1=*px1; y1=*py1;
 if(seg==n-2) { x3=x2; y3=y2; } else { x3=*px3; y3=*py3; }
 t=0.0625f*(f32)step;
 y=fn_801CD6D8(y0,y1,y2,y3,t);
 x=fn_801CD6D8(x0,x1,x2,x3,t);
 break;
}}
outX=x;outY=y;
}

static inline s32 fsobAngle(f32 x, f32 y) {
    return (s32)(JMath::atanTable_.atan2Radian(x, y) * 10430.378f);
}

// Point of the path at 1/16 steps inside a segment (Catmull-Rom through the neighbours).
static inline void fsobCalcPoint(FsobPath* path, u8 seg, u8 step, JGeometry::TVec2<f32>* out) {
    f32 x3, y3;
    f32 x1, y1;
    f32 x0, y0;
    f32 x, y;
    switch (step) {
    case 0:
        x = path->points[seg].x;
        y = path->points[seg].y;
        break;
    case 16:
        x = path->points[seg + 1].x;
        y = path->points[seg + 1].y;
        break;
    default: {
        if (seg == 0) {
            x0 = path->points[0].x;
            y0 = path->points[0].y;
        } else {
            x0 = path->points[seg - 1].x;
            y0 = path->points[seg - 1].y;
        }
        x1 = path->points[seg].x;
        y1 = path->points[seg].y;
        f32 x2 = path->points[seg + 1].x;
        f32 y2 = path->points[seg + 1].y;
        if (seg == path->pointCount - 2) {
            x3 = path->points[seg + 1].x;
            y3 = path->points[seg + 1].y;
        } else {
            x3 = path->points[seg + 2].x;
            y3 = path->points[seg + 2].y;
        }
        f32 t = 0.0625f * (f32)step;
        y = fn_801CD6D8(y0, y1, y2, y3, t);
        x = fn_801CD6D8(x0, x1, x2, x3, t);
        break;
    }
    }
         out->set(x, y);
 }

 static inline void fsobCalcPointP(FsobPath* path, u8 seg, u8 step, JGeometry::TVec2<f32>* out) {
    char* q = (char*)path + (s32)seg * 8;
    const f32* px1 = (const f32*)(q + 0x2b0);
    const f32* py1 = (const f32*)(q + 0x2b4);
    const f32* px2 = (const f32*)(q + 0x2b8);
    const f32* py2 = (const f32*)(q + 0x2bc);
    const f32* px0 = (const f32*)(q + 0x2a8);
    const f32* py0 = (const f32*)(q + 0x2ac);
    const f32* px3 = (const f32*)(q + 0x2c0);
    const f32* py3 = (const f32*)(q + 0x2c4);
    f32 x, y;
    switch (step) {
    case 0: x = *px1; y = *py1; break;
    case 16: x = *px2; y = *py2; break;
    default: {
        f32 x0, y0, x1, y1, x2, y2, x3, y3;
        if (seg == 0) { x0 = *(const f32*)((const char*)path + 0x2b0); y0 = *(const f32*)((const char*)path + 0x2b4); }
        else { x0 = *px0; y0 = *py0; }
        x1 = *px1; y1 = *py1;
        x2 = *px2; y2 = *py2;
        if (seg == path->pointCount - 2) { x3 = x2; y3 = y2; }
        else { x3 = *px3; y3 = *py3; }
        f32 t = 0.0625f * (f32)step;
        y = fn_801CD6D8(y0, y1, y2, y3, t);
        x = fn_801CD6D8(x0, x1, x2, x3, t);
        break;
    }
    }
    out->set(x, y);
}
static inline void fsobCalcPointQ(FsobPath* path, u8 seg, u8 step, JGeometry::TVec2<f32>* out) {
    u8* q = (u8*)path + (s32)seg * 8;
    const f32* px1 = (const f32*)(q + 0x2b0);
    const f32* py1 = (const f32*)(q + 0x2b4);
    const f32* px2 = (const f32*)(q + 0x2b8);
    const f32* py2 = (const f32*)(q + 0x2bc);
    const f32* px0 = (const f32*)(q + 0x2a8);
    const f32* py0 = (const f32*)(q + 0x2ac);
    const f32* px3 = (const f32*)(q + 0x2c0);
    const f32* py3 = (const f32*)(q + 0x2c4);
    f32 x, y;
    switch (step) {
    case 0: x = *px1; y = *py1; break;
    case 16: x = *px2; y = *py2; break;
    default: {
        f32 x0, y0, x1, y1, x2, y2, x3, y3;
        if (seg == 0) { x0 = *(const f32*)((const char*)path + 0x2b0); y0 = *(const f32*)((const char*)path + 0x2b4); }
        else { x0 = *px0; y0 = *py0; }
        x1 = *px1; y1 = *py1;
        x2 = *px2; y2 = *py2;
        if (seg == path->pointCount - 2) { x3 = x2; y3 = y2; }
        else { x3 = *px3; y3 = *py3; }
        f32 t = 0.0625f * (f32)step;
        y = fn_801CD6D8(y0, y1, y2, y3, t);
        x = fn_801CD6D8(x0, x1, x2, x3, t);
        break;
    }
    }
    out->set(x, y);
}
static inline void fsobCalcPointR(FsobPath* path, u8 seg, u8 step, JGeometry::TVec2<f32>* out) {
    FsobPath* q = (FsobPath*)((char*)path + (s32)seg * 8);
    const f32* px1 = &q->points[0].x;
    const f32* py1 = &q->points[0].y;
    const f32* px2 = &q->points[1].x;
    const f32* py2 = &q->points[1].y;
    const f32* px0 = &q->points[-1].x;
    const f32* py0 = &q->points[-1].y;
    const f32* px3 = &q->points[2].x;
    const f32* py3 = &q->points[2].y;
    f32 x, y;
    switch (step) {
    case 0: x = *px1; y = *py1; break;
    case 16: x = *px2; y = *py2; break;
    default: {
        f32 x0, y0, x1, y1, x2, y2, x3, y3;
        if (seg == 0) { x0 = *(const f32*)((const char*)path + 0x2b0); y0 = *(const f32*)((const char*)path + 0x2b4); }
        else { x0 = *px0; y0 = *py0; }
        x1 = *px1; y1 = *py1;
        x2 = *px2; y2 = *py2;
        if (seg == path->pointCount - 2) { x3 = x2; y3 = y2; }
        else { x3 = *px3; y3 = *py3; }
        f32 t = 0.0625f * (f32)step;
        y = fn_801CD6D8(y0, y1, y2, y3, t);
        x = fn_801CD6D8(x0, x1, x2, x3, t);
        break;
    }
    }
    out->set(x, y);
}
static inline void fsobCalcPointS(FsobPath* path, u8 seg, u8 step, JGeometry::TVec2<f32>* out) {
    FsobPath* q = (FsobPath*)((char*)path + (s32)seg * 8);
    f32 x, y;
    switch (step) {
    case 0: x = q->points[0].x; y = q->points[0].y; break;
    case 16: x = q->points[1].x; y = q->points[1].y; break;
    default: {
        f32 x0, y0, x1, y1, x2, y2, x3, y3;
        if (seg == 0) { x0 = *(const f32*)((const char*)path + 0x2b0); y0 = *(const f32*)((const char*)path + 0x2b4); }
        else { x0 = q->points[-1].x; y0 = q->points[-1].y; }
        x1 = q->points[0].x; y1 = q->points[0].y;
        x2 = q->points[1].x; y2 = q->points[1].y;
        if (seg == path->pointCount - 2) { x3 = x2; y3 = y2; }
        else { x3 = q->points[2].x; y3 = q->points[2].y; }
        f32 t = 0.0625f * (f32)step;
        y = fn_801CD6D8(y0, y1, y2, y3, t);
        x = fn_801CD6D8(x0, x1, x2, x3, t);
        break;
    }
    }
    out->set(x, y);
}
static inline void fsobCalcPointT(FsobPath* path, u8 seg, u8 step, JGeometry::TVec2<f32>* out) {
    u32 q = (u32)path + (s32)seg * 8;
    const f32* px1 = (const f32*)(q + 0x2b0);
    const f32* py1 = (const f32*)(q + 0x2b4);
    const f32* px2 = (const f32*)(q + 0x2b8);
    const f32* py2 = (const f32*)(q + 0x2bc);
    const f32* px0 = (const f32*)(q + 0x2a8);
    const f32* py0 = (const f32*)(q + 0x2ac);
    const f32* px3 = (const f32*)(q + 0x2c0);
    const f32* py3 = (const f32*)(q + 0x2c4);
    f32 x, y;
    switch (step) {
    case 0: x = *px1; y = *py1; break;
    case 16: x = *px2; y = *py2; break;
    default: {
        f32 x0, y0, x1, y1, x2, y2, x3, y3;
        if (seg == 0) { x0 = *(const f32*)((const char*)path + 0x2b0); y0 = *(const f32*)((const char*)path + 0x2b4); }
        else { x0 = *px0; y0 = *py0; }
        x1 = *px1; y1 = *py1;
        x2 = *px2; y2 = *py2;
        if (seg == path->pointCount - 2) { x3 = x2; y3 = y2; }
        else { x3 = *px3; y3 = *py3; }
        f32 t = 0.0625f * (f32)step;
        y = fn_801CD6D8(y0, y1, y2, y3, t);
        x = fn_801CD6D8(x0, x1, x2, x3, t);
        break;
    }
    }
    out->set(x, y);
}
static inline void fsobCalcPointRaw(FsobPath* path, u8 seg, u8 step, JGeometry::TVec2<f32>* out) {
    char* q = (char*)path + (s32)seg * 8;
    f32 x, y;
    switch (step) {
    case 0: x = *(f32*)(q + 0x2b0); y = *(f32*)(q + 0x2b4); break;
    case 16: x = *(f32*)(q + 0x2b8); y = *(f32*)(q + 0x2bc); break;
    default: {
        f32 x0, y0, x1, y1, x2, y2, x3, y3;
        if (seg == 0) { x0 = *(f32*)((char*)path + 0x2b0); y0 = *(f32*)((char*)path + 0x2b4); }
        else { x0 = *(f32*)(q + 0x2a8); y0 = *(f32*)(q + 0x2ac); }
        x1 = *(f32*)(q + 0x2b0); y1 = *(f32*)(q + 0x2b4);
        x2 = *(f32*)(q + 0x2b8); y2 = *(f32*)(q + 0x2bc);
        if (seg == path->pointCount - 2) { x3 = x2; y3 = y2; }
        else { x3 = *(f32*)(q + 0x2c0); y3 = *(f32*)(q + 0x2c4); }
        f32 t = 0.0625f * (f32)step;
        y = fn_801CD6D8(y0, y1, y2, y3, t);
        x = fn_801CD6D8(x0, x1, x2, x3, t);
        break;
    }
    }
    out->set(x, y);
}
static inline void fsobCalcPointRaw2(FsobPath* path, u8 seg, u8 step, JGeometry::TVec2<f32>* out) {
    f32 x, y;
    switch (step) {
    case 0: x = *(f32*)((char*)path + (s32)seg * 8 + 0x2b0); y = *(f32*)((char*)path + (s32)seg * 8 + 0x2b4); break;
    case 16: x = *(f32*)((char*)path + (s32)seg * 8 + 0x2b8); y = *(f32*)((char*)path + (s32)seg * 8 + 0x2bc); break;
    default: {
        f32 x0, y0, x1, y1, x2, y2, x3, y3;
        if (seg == 0) { x0 = *(f32*)((char*)path + 0x2b0); y0 = *(f32*)((char*)path + 0x2b4); }
        else { x0 = *(f32*)((char*)path + (s32)seg * 8 + 0x2a8); y0 = *(f32*)((char*)path + (s32)seg * 8 + 0x2ac); }
        x1 = *(f32*)((char*)path + (s32)seg * 8 + 0x2b0); y1 = *(f32*)((char*)path + (s32)seg * 8 + 0x2b4);
        x2 = *(f32*)((char*)path + (s32)seg * 8 + 0x2b8); y2 = *(f32*)((char*)path + (s32)seg * 8 + 0x2bc);
        if (seg == path->pointCount - 2) { x3 = x2; y3 = y2; }
        else { x3 = *(f32*)((char*)path + (s32)seg * 8 + 0x2c0); y3 = *(f32*)((char*)path + (s32)seg * 8 + 0x2c4); }
        f32 t = 0.0625f * (f32)step;
        y = fn_801CD6D8(y0, y1, y2, y3, t);
        x = fn_801CD6D8(x0, x1, x2, x3, t);
        break;
    }
    }
    out->set(x, y);
}
static inline void fsobCalcPointRaw3(FsobPath* path, u8 seg, u8 step, JGeometry::TVec2<f32>* out) {
    char* q = (char*)path + seg * 8 + 0x2b0;
    f32 x, y;
    switch (step) {
    case 0: x = *(f32*)(q + 0); y = *(f32*)(q + 4); break;
    case 16: x = *(f32*)(q + 8); y = *(f32*)(q + 12); break;
    default: {
        f32 x0, y0, x1, y1, x2, y2, x3, y3;
        if (seg == 0) { x0 = *(f32*)((char*)path + 0x2b0); y0 = *(f32*)((char*)path + 0x2b4); }
        else { x0 = *(f32*)(q - 8); y0 = *(f32*)(q - 4); }
        x1 = *(f32*)(q + 0); y1 = *(f32*)(q + 4);
        x2 = *(f32*)(q + 8); y2 = *(f32*)(q + 12);
        if (seg == path->pointCount - 2) { x3 = x2; y3 = y2; }
        else { x3 = *(f32*)(q + 16); y3 = *(f32*)(q + 20); }
        f32 t = 0.0625f * (f32)step;
        y = fn_801CD6D8(y0, y1, y2, y3, t);
        x = fn_801CD6D8(x0, x1, x2, x3, t);
        break;
    }
    }
          out->set(x, y);
  }
 static inline void fsobSampleLbl(FsobPath* path, u8 seg, u8 step, f32& outX, f32& outY) {
     f32 x3, y3;
     f32 x1, y1;
     f32 x0, y0;
     f32 x, y;
     switch (step) {
     case 0:
         x = path->points[seg].x;
         y = path->points[seg].y;
         break;
     case 16:
         x = path->points[seg + 1].x;
         y = path->points[seg + 1].y;
         break;
     default: {
         if (seg == 0) {
             x0 = path->points[0].x;
             y0 = path->points[0].y;
         } else {
             x0 = path->points[seg - 1].x;
             y0 = path->points[seg - 1].y;
         }
         x1 = path->points[seg].x;
         y1 = path->points[seg].y;
         f32 x2 = path->points[seg + 1].x;
         f32 y2 = path->points[seg + 1].y;
         if (seg == path->pointCount - 2) {
             x3 = path->points[seg + 1].x;
             y3 = path->points[seg + 1].y;
         } else {
             x3 = path->points[seg + 2].x;
             y3 = path->points[seg + 2].y;
         }
         f32 t = lbl_8053F604 * (f32)step;
         y = fn_801CD6D8(y0, y1, y2, y3, t);
         x = fn_801CD6D8(x0, x1, x2, x3, t);
         break;
     }
     }
     outX = x;
     outY = y;
 }

 static inline void fsobSampleAddr(FsobPath* path, u8 seg, u8 step, f32& outX, f32& outY) {
     const f32* px1 = &path->points[seg].x;
     const f32* py1 = &path->points[seg].y;
     const f32* px2 = &path->points[seg + 1].x;
     const f32* py2 = &path->points[seg + 1].y;
     const f32* px0 = &path->points[seg - 1].x;
     const f32* py0 = &path->points[seg - 1].y;
     const f32* px3 = &path->points[seg + 2].x;
     const f32* py3 = &path->points[seg + 2].y;
     f32 x, y;
     switch (step) {
     case 0:
         x = *px1;
         y = *py1;
         break;
     case 16:
         x = *px2;
         y = *py2;
         break;
     default: {
         f32 x0, y0, x1, y1, x2, y2, x3, y3;
         if (seg == 0) {
             x0 = path->points[0].x;
             y0 = path->points[0].y;
         } else {
             x0 = *px0;
             y0 = *py0;
         }
         u8 n = path->pointCount;
         x2 = *px2;
         y2 = *py2;
         x1 = *px1;
         y1 = *py1;
         if (seg == n - 2) {
             x3 = x2;
             y3 = y2;
         } else {
             x3 = *px3;
             y3 = *py3;
         }
         f32 t = 0.0625f * (f32)step;
         y = fn_801CD6D8(y0, y1, y2, y3, t);
         x = fn_801CD6D8(x0, x1, x2, x3, t);
         break;
     }
     }
     outX = x;
     outY = y;
 }

 static inline f32 fsobSqrtLbl(f32 x) {
     if (x <= lbl_8053F5FC)
         return x;
     f32 y = __frsqrte(x);
     y = lbl_8053F60C * y * (lbl_8053F610 - x * (y * y));
     return x * y;
 }

 extern "C" void Fsob_DrawTexturedQuad(char* p) {
    static f32 radius = -256.0f;
    if (*(s32*)(p + 0x248) == 0) {
        fn_801EA108(fn_801E9AFC(), p + 0xc, *(s16*)(p + 0x3bc), radius);
    }
}

#pragma opt_propagation off
static inline void fsobCalcPointQ2(FsobPath* path, u8 seg, u8 step, const f32* px1, const f32* py1, const f32* px2, const f32* py2,
                                   const f32* px0, const f32* py0, const f32* px3, const f32* py3, JGeometry::TVec2<f32>* out) {
    f32 x, y;
    switch (step) {
    case 0: x = *px1; y = *py1; break;
    case 16: x = *px2; y = *py2; break;
    default: {
        f32 x0, y0, x1, y1, x2, y2, x3, y3;
        if (seg == 0) { x0 = *(const f32*)((const char*)path + 0x2b0); y0 = *(const f32*)((const char*)path + 0x2b4); }
        else { x0 = *px0; y0 = *py0; }
        x1 = *px1; y1 = *py1;
        x2 = *px2; y2 = *py2;
        if (seg == path->pointCount - 2) { x3 = x2; y3 = y2; }
        else { x3 = *px3; y3 = *py3; }
        f32 t = 0.0625f * (f32)step;
        y = fn_801CD6D8(y0, y1, y2, y3, t);
        x = fn_801CD6D8(x0, x1, x2, x3, t);
        break;
    }
    }
    out->set(x, y);
}
#pragma opt_common_subs off
extern "C" void Fsob_DrawBasePass(FsobPath* path) {
    FsobPath* self = path;
    char* p = (char*)self;
    f32 length = 0.0f;
    f32 lastX, lastY;
    s32 steps;
    s32 count = (*(u8*)(p + 0x2ad) - 1) * 32 + 2;
    JGeometry::TVec2<f32> pos;
    u8 split = 0;
    f32 normal = *(f32*)((char*)fn_801E9AFC() + 0x178);
    f32 special = *(f32*)((char*)fn_801E9AFC() + 0x17c);
    f32 tilt = normal;
    if (*(u8*)(p + 0x3b0) == 0 && *(f32*)(p + 0x3b4) == 0.0f) {
        fn_801EA344(fn_801E9AFC());
    } else {
        fn_801EA304(fn_801E9AFC());
        tilt = special;
        if (!(*(u32*)(p + 0x230) & 0x4000)) split = 1;
    }
    if (split) {
        steps = (s32)(u8)(1.0f + *(f32*)(p + 0x3b4));
        s32 first = *(u8*)(p + 0x3b0) * 32 + steps * 2 + 2;
        GXBegin((GXPrimitive)0x98, GX_VTXFMT0, first);
        f32 startX = *(f32*)(p + 0x2b0);
        pos.set(startX, *(f32*)(p + 0x2b4));
        s32 emitted = 0;
        u8 end = *(u8*)(p + 0x3b0);
        for (u8 seg = 0; seg <= end; seg++) {
            for (u8 step = 1; step <= 16; step++) {
                JGeometry::TVec2<f32> pt;
                fsobCalcPointRaw2(self, seg, step, &pt);
                f32 x = pt.x;
                f32 y = pt.y;
                f32 dx = x - pos.x;
                f32 dy = y - pos.y;
                if (seg == 0 && step == 1) { lastX = dx; lastY = dy; }
                f32 ang = JMath::atanTable_.atan2Radian(dx, dy);
                ang *= 10430.378f;
                s32 b = (s32)ang;
                ang = JMath::atanTable_.atan2Radian(lastX, lastY);
                ang *= 10430.378f;
                s32 a = (s32)ang;
                fn_801E8B1C(p, &pos.x, a, b, length, special);
                pos.set(x, y);
                lastX = dx;
                lastY = dy;
                length += JGeometry::TUtilf::sqrt(dx * dx + dy * dy);
                emitted += 2;
                if (emitted >= first - 2) goto first_done;
            }
        }
    first_done:;
        f32 d = JGeometry::TUtilf::sqrt(lastX * lastX + lastY * lastY);
        f32 partial = length - d;
        partial += d * (*(f32*)(p + 0x3b4) - (u8)*(f32*)(p + 0x3b4));
        {
            f32 ang = JMath::atanTable_.atan2Radian(lastX, lastY);
            ang *= 10430.378f;
            s32 b = (s32)ang;
            ang = JMath::atanTable_.atan2Radian(lastX, lastY);
            ang *= 10430.378f;
            s32 a = (s32)ang;
            fn_801E8B1C(p, (f32*)(p + 0xc), a, b, partial, special);
        }
        fn_801EA344(fn_801E9AFC());
        GXBegin((GXPrimitive)0x98, GX_VTXFMT0, count - first + 4);
        {
            f32 ang = JMath::atanTable_.atan2Radian(lastX, lastY);
            ang *= 10430.378f;
            s32 b = (s32)ang;
            ang = JMath::atanTable_.atan2Radian(lastX, lastY);
            ang *= 10430.378f;
            s32 a = (s32)ang;
            fn_801E8B1C(p, (f32*)(p + 0xc), a, b, partial, normal);
        }
        u8 start = *(u8*)(p + 0x3b0);
        s32 begin = steps + 1;
        s32 finish = *(u8*)(p + 0x2ad) - 1;
        for (u8 seg = start; seg < finish; seg++) {
            for (u8 step = 1; step <= 16; step++) {
                if (seg <= start && step < begin) continue;
                JGeometry::TVec2<f32> pt;
                fsobCalcPointRaw2(self, seg, step, &pt);
                f32 x = pt.x;
                f32 y = pt.y;
                f32 dx = x - pos.x;
                f32 dy = y - pos.y;
                f32 ang = JMath::atanTable_.atan2Radian(dx, dy);
                ang *= 10430.378f;
                s32 b = (s32)ang;
                ang = JMath::atanTable_.atan2Radian(lastX, lastY);
                ang *= 10430.378f;
                s32 a = (s32)ang;
                fn_801E8B1C(p, &pos.x, a, b, length, normal);
                pos.set(x, y);
                lastX = dx;
                lastY = dy;
                length += JGeometry::TUtilf::sqrt(dx * dx + dy * dy);
            }
        }
        {
            f32 ang = JMath::atanTable_.atan2Radian(lastX, lastY);
            ang *= 10430.378f;
            s32 b = (s32)ang;
            ang = JMath::atanTable_.atan2Radian(lastX, lastY);
            ang *= 10430.378f;
            s32 a = (s32)ang;
            fn_801E8B1C(p, &pos.x, a, b, length, normal);
        }
    } else {
        GXBegin((GXPrimitive)0x98, GX_VTXFMT0, count);
        f32 startX = *(f32*)(p + 0x2b0);
        pos.set(startX, *(f32*)(p + 0x2b4));
        s32 end = *(u8*)(p + 0x2ad) - 1;
        for (u8 seg = 0; seg < end; seg++) {
            for (u8 step = 1; step <= 16; step++) {
                JGeometry::TVec2<f32> pt;
                fsobCalcPointRaw2(self, seg, step, &pt);
                f32 x = pt.x;
                f32 y = pt.y;
                f32 dx = x - pos.x;
                f32 dy = y - pos.y;
                if (seg == 0 && step == 1) { lastX = dx; lastY = dy; }
                f32 ang = JMath::atanTable_.atan2Radian(dx, dy);
                ang *= 10430.378f;
                s32 b = (s32)ang;
                ang = JMath::atanTable_.atan2Radian(lastX, lastY);
                ang *= 10430.378f;
                s32 a = (s32)ang;
                fn_801E8B1C(p, &pos.x, a, b, length, tilt);
                pos.set(x, y);
                lastX = dx;
                lastY = dy;
                length += JGeometry::TUtilf::sqrt(dx * dx + dy * dy);
            }
        }
        {
            f32 ang = JMath::atanTable_.atan2Radian(lastX, lastY);
            ang *= 10430.378f;
            s32 b = (s32)ang;
            ang = JMath::atanTable_.atan2Radian(lastX, lastY);
            ang *= 10430.378f;
            s32 a = (s32)ang;
            fn_801E8B1C(p, &pos.x, a, b, length, tilt);
        }
    }
}
#pragma opt_common_subs reset
#pragma opt_propagation reset
extern f32 lbl_8053F5F8;
extern f32 lbl_8053F600;
extern f32 lbl_8053F60C;
extern f32 lbl_8053F620;
extern f32 lbl_8053F624;
extern f32 lbl_8053F628;
static inline void fsobPosition3f32(const f32 x, const f32 y, const f32 z) {
    volatile PPCWGPipe* fifo = (volatile PPCWGPipe*)GXFIFO_ADDR;
    fifo->f32 = x;
    fifo->f32 = y;
    fifo->f32 = z;
}
static inline void fsobTexCoord2f32(const f32 u, const f32 v) {
    volatile PPCWGPipe* fifo = (volatile PPCWGPipe*)GXFIFO_ADDR;
    fifo->f32 = u;
    fifo->f32 = v;
}
static inline f32 fsobMiterScale(f32 one, s16 d) {
    f32 inv = one / JMath::sincosTable_.mTable[(u16)d >> 5].second;
    return 2.0f * inv;
}
static inline void fsobRotScale(f32 sA, f32 cA, f32 cq, f32 sq, f32 scl, f32& outX, f32& outY) {
    outX = (sA * sq + cA * cq) * scl;
    outY = (sA * cq - cA * sq) * scl;
}
static inline void fsobEmitVert(f32 px, f32 py, f32 base, f32 dx, f32 dy, f32 u, f32 v) {
    volatile PPCWGPipe* fifo = (volatile PPCWGPipe*)GXFIFO_ADDR;
    fifo->f32 = px + dx;
    fifo->f32 = base + (py + dy);
    fifo->f32 = base;
    fifo->f32 = u;
    fifo->f32 = v;
}
static s8 lbl_8053AC44;
static f32 lbl_8053AC40;
#pragma push
#pragma opt_lifetimes off
#pragma opt_propagation off
extern "C" void fn_801E8B1C(void* p0, f32* pos, s32 a, s32 b, f32 scale, f32 tilt) {
    if (!lbl_8053AC44) {
        lbl_8053AC44 = 1;
        lbl_8053AC40 = -256.0f;
    }
    f32 u1, r1, r2, px, py, u0, sA, f, cA, cq, sq, base, sk;
    s16 d;
    const int ua = (u16)a;
    f32 t = 0.5f * (f32)(ua + (u16)b);
    u0 = (t > lbl_8053F5FC ? 0.5f : -0.5f);
    const char* sine = (const char*)&JMath::sincosTable_.mTable[0].first;
    const char* cosine = (const char*)&JMath::sincosTable_.mTable[0].second;
    int mid = (ua >> 5) * 8;
    sA = *(const f32*)(sine + mid);
    cA = *(const f32*)(cosine + mid);
    mid = (int)(t + u0);
    u0 = 1.0f;
    sk = scale * (u0 / (4.0f * tilt));
    py = pos[1];
    px = pos[0];
    d = (s16)mid - a;
    r2 = lbl_8053F624;
    base = lbl_8053AC40;
    u1 = 0.0f;
    r1 = JMath::sincosTable_.mTable[(u16)d >> 5].second;
    r1 = u0 / r1;
    const s16 idx = (s16)(d - 0x4000);
    cq = JMath::sincosTable_.mTable[(u16)(s16)-idx >> 5].second;
    sq = JMath::sincosTable_.mTable[(u16)(s16)-idx >> 5].first;
    f = r2 * r1;
    r1 = cA * cq;
    r2 = cA * sq;
    cA = sA * sq + r1;
    sA = sA * cq - r2;
    cA *= f;
    sA *= f;
    volatile PPCWGPipe* fifo = (volatile PPCWGPipe*)GXFIFO_ADDR;
    r2 = py + cA;
    r1 = px + sA;
    f = -sA;
    sA = base + r2;
    fifo->f32 = r1;
    cA = -cA;
    r1 = px + f;
    fifo->f32 = sA;
    r2 = py + cA;
    fifo->f32 = base;
    fifo->f32 = u0;
    r2 = base + r2;
    fifo->f32 = sk;
    fifo->f32 = r1;
    fifo->f32 = r2;
    fifo->f32 = base;
    fifo->f32 = u1;
    fifo->f32 = sk;
}
#pragma pop
extern "C" f32 fn_801CD6D8(f32 p0, f32 p1, f32 p2, f32 p3, f32 t);
extern "C" void Fsob_GetBoundsOffset(s16 angle, f32* out);
extern f32 lbl_8053F604;
extern f32 lbl_8053F608;
extern f32 lbl_8053F60C;
extern f32 lbl_8053F640;
extern f32 lbl_8053F644;
// Place the actor at the path start and offset its bounds using the initial heading.
extern "C" void Fsob_InitPath(FsobPath* path, s32 actorHandle) {
    u8 countingPoints = 1;
    s32 i;
    path->actorHandle = actorHandle;
    path->pointCount = 0;
    for (i = 0; i < FSOB_MAX_POINTS; i++) {
        if (path->flags & (1u << i)) {
            if (countingPoints) {
                path->pointCount++;
            }
        } else {
            countingPoints = 0;
        }
    }
    ((JGeometry::TVec3<f32>*)&path->position)->set(path->points[0].x, path->points[0].y, 0.0f);

    f32 sampleX;
    f32 sampleY;
    fsobSample((char*)path, 0, 1, sampleX, sampleY);
    f32 dx = path->position.x;
    f32 dy = path->position.y;
    dx -= sampleX;
    dy -= sampleY;
    f32 angle = JMAAtan2Radian(dx, dy);
    angle *= 10430.378f;
    path->startAngle = (s16)angle;

    f32 offset[2];
    Fsob_GetBoundsOffset(path->startAngle, offset);
    path->bounds[0] += offset[0];
    path->bounds[1] += offset[1];
    path->bounds[2] += offset[0];
    path->bounds[3] += offset[1];
}

struct FsobVec2 {
    f32 x, y;
};



extern "C" void fn_801E8EB4(FsobPath* p, u8 idx, s32 unused, const FsobVec2* v) {
    f32 y = v->y;
    f32 x = v->x;
    p->flags |= 1 << idx;
    p->points[idx].set(x, y);
}

extern "C" void fn_801E8EE8(char* p) {
    if (*(u32*)(p + 0x230) & 0x2000) {
        Camera_AddFocusPoint(gGraphicsMgr->m24, p + 0xc);
    }
}

extern "C" u8 fn_801E8F20(char* p) {
    u8 ret = 0;
    if (*(u32*)(p + 0x230) & 0x2000) {
        f32 x0 = *(f32*)(p + 0x60);
        f32 y0 = *(f32*)(p + 0x64);
        f32 x1 = *(f32*)(p + 0x68);
        f32 y1 = *(f32*)(p + 0x6c);
        *(f32*)(p + 0x60) = -8.0f;
        *(f32*)(p + 0x64) = -8.0f;
        *(f32*)(p + 0x68) = 8.0f;
        *(f32*)(p + 0x6c) = 8.0f;
        ret = Actor_HitOverlappingPlayers(p, 0, -1, 0x16);
        *(f32*)(p + 0x60) = x0;
        *(f32*)(p + 0x64) = y0;
        *(f32*)(p + 0x68) = x1;
        *(f32*)(p + 0x6c) = y1;
    }
    return ret;
}

extern "C" s32 fn_801E8FE8(char* p) {
    if (*(s32*)(p + 0x248) == 0 && *(f32*)(p + 0x68) - *(f32*)(p + 0x60) > 0.0f &&
        *(f32*)(p + 0x6c) - *(f32*)(p + 0x64) > 0.0f && Actor_FindTouchingFire(p) >= 0) {
        *(u32*)(p + 0x230) |= 0x2000;
        if (*(void**)(p + 0x3c0) != 0) {
            void* mgr = *(void**)((char*)GetParticleSystem() + 0xc);
            forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(mgr, *(void**)(p + 0x3c0));
        }
        *(void**)(p + 0x3c0) = SpawnParticleEffect(*(u32*)(p + 0x4), p + 0xc, 0x260, 0, -2, 0, 0, 1, 1.0f);
        *(s32*)(p + 0x24c) = 0;
        *(s32*)(p + 0x248) = 1;
    }
    return 0;
}

struct FsobBox {
    f32 x0, y0, x1, y1;
};
static inline void setBox(FsobBox* b, f32 r) {
    b->x0 = -r;
    b->y0 = -r;
    b->x1 = r;
    b->y1 = r;
}

extern "C" void fn_801E96F8(char* p) {
    ItemBase_Init(p);
    *(u8*)(p + 0x2ac) = *(u32*)(p + 0x90);
    f32 r = 6.0f;
    *(f32*)(p + 0x64) = *(f32*)(p + 0x60) = -r;
    *(f32*)(p + 0x6c) = *(f32*)(p + 0x68) = r;
    *(f32*)(p + 0x70) = 1.0f;
    *(f32*)(p + 0x74) = 1.0f;
    *(f32*)(p + 0x78) = -1.0f;
    *(f32*)(p + 0x7c) = -1.0f;
    *(f32*)(p + 0x80) = 1.0f;
    *(f32*)(p + 0x84) = 1.0f;
    *(f32*)(p + 0x88) = -1.0f;
    *(f32*)(p + 0x8c) = -1.0f;
    *(u32*)(p + 0xb0) = 0;
    *(u32*)(p + 0x98) = 2;
    *(u32*)(p + 0x230) |= 0x280;
    *(s32*)(p + 0x108) = 1000;
    *(s32*)(p + 0x244) = *(s32*)(p + 0x108);
    *(s32*)(p + 0x248) = 0;
    *(s32*)(p + 0x24c) = 0;
    *(s32*)(p + 0x250) = -1;
    *(f32*)(p + 0x254) = 0.0f;
    *(f32*)(p + 0x258) = 0.0f;
}

extern "C" int fn_801E90BC(void) { return 0; }

extern f32 lbl_8053F600;
extern "C" void fn_801E9224(char* p);
extern "C" void fn_801E6EAC(void);
extern "C" void UpdateEmitterPosition(void* a, void* b, s32 c, s32 d, s32 e);
extern "C" void Actor_PlaySound(void* this_, s32 a, s32 b);
extern "C" void* GetAreaManager(void);
extern "C" u8 isRoomSwitchSet(void* a, u16 b);
extern "C" void* GetActorPool(void);
extern "C" s32 ActorPool_GetByHandle(void* a, s32 b);
extern "C" void fn_801E90C4(char* p) {
    switch (*(s32*)(p + 0x248)) {
    case 0: {
        u16 sVar = *(u16*)(p + 0x94);
        if (sVar != 0) {
            void* a = GetAreaManager();
            if (isRoomSwitchSet(a, sVar) != 0) {
                *(u32*)(p + 0x230) |= 0x2000;
                if (*(void**)(p + 0x3c0) != 0) {
                    void* mgr = *(void**)((char*)GetParticleSystem() + 0xc);
                    forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(mgr, *(void**)(p + 0x3c0));
                }
                *(void**)(p + 0x3c0) = SpawnParticleEffect(*(u32*)(p + 0x4), p + 0xc, 0x260, 0, -2, 0, 0, 1, lbl_8053F600);
                *(s32*)(p + 0x24c) = 0;
                *(s32*)(p + 0x248) = 1;
            }
        }
        break;
    }
    case 1:
        fn_801E9224(p);
        UpdateEmitterPosition(*(void**)(p + 0x3c0), p + 0xc, 0, -2, 1);
        Actor_PlaySound(p, 0x3003e, 0);
        if (*(u32*)(p + 0x230) & 0x4000) {
            s32 idx = *(s32*)(p + 0x3b8);
            if (idx >= 0) {
                void* a = GetActorPool();
                if ((u32)ActorPool_GetByHandle(a, idx) != 0) {
                    fn_801E6EAC();
                }
            }
            *(u32*)(p + 0x230) &= ~0x2000;
            ReleaseEmitter(*(void**)(p + 0x3c0));
            *(void**)(p + 0x3c0) = 0;
            *(s32*)(p + 0x24c) = 0;
            *(s32*)(p + 0x248) = 2;
        }
        break;
    case 2:
        break;
    }
}

#pragma gen_fsel on
static inline f32 fsobClampPositive(f32 value) {
    value = value >= 0.0f ? value : 0.0f;
    return value;
}
#pragma gen_fsel off

#pragma opt_propagation off
#pragma gen_fsel on
// Advances the actor along its sampled spline by one frame's travel distance.
extern "C" void fn_801E9224(char* pathObject) {
    FsobPath* path = (FsobPath*)pathObject;
    if (path->movementFlags & FSOB_PATH_COMPLETE) {
        return;
    }
    u8 reachesEnd = 0;
    f32 remainingDistance = fsobClampPositive(0.5f);
    while (remainingDistance > 0.0f) {
        JGeometry::TVec2<f32> currentSample;
        fsobCalcPoint(path, path->segment, path->step, &currentSample);

        u8 segment = path->segment;
        u8 nextStep = (u8)((s32)path->step + 1);
        if (nextStep >= FSOB_PATH_STEPS_PER_SEGMENT) {
            if (segment >= path->pointCount - 2) {
                reachesEnd = 1;
            } else {
                segment++;
                nextStep -= FSOB_PATH_STEPS_PER_SEGMENT;
            }
        }

        JGeometry::TVec2<f32> nextSample;
        fsobCalcPoint(path, segment, nextStep, &nextSample);

        JGeometry::TVec2<f32> toNextSample;
        JGeometry::TVec2<f32> sampleDelta;
        toNextSample.x = nextSample.x - path->position.x;
        toNextSample.y = nextSample.y - path->position.y;
        sampleDelta.x = nextSample.x - currentSample.x;
        sampleDelta.y = nextSample.y - currentSample.y;
        f32 distanceToSample = toNextSample.length();
        if (remainingDistance >= distanceToSample) {
            path->position.x = nextSample.x;
            path->position.y = nextSample.y;
            path->position.z = 0.0f;
            if (reachesEnd) {
                path->movementFlags |= FSOB_PATH_COMPLETE;
                path->segment = path->pointCount - 2;
                path->step = (f32)FSOB_PATH_STEPS_PER_SEGMENT;
                return;
            } else {
                remainingDistance -= distanceToSample;
                path->step = (f32)nextStep;
                path->segment = segment;
            }
        } else {
            toNextSample.normalize();
            toNextSample.scale(remainingDistance);
            path->position.x += toNextSample.x;
            path->position.y += toNextSample.y;
            f32 sampleDistance = sampleDelta.length();
            path->step += remainingDistance * (1.0f / sampleDistance);
            return;
        }
    }
}
#pragma gen_fsel off
#pragma opt_propagation reset
extern "C" void* fn_801E97B4(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        char* p = (char*)this_;
        *(void**)p = lbl_804A5568;
        ReleaseEmitter(*(void**)(p + 0x3c0));
        if (this_ != 0) {
            *(void**)p = lbl_804A4808;
            if (p + 0x270 != 0) {
                if (p + 0x294 != 0) {
                    *(void**)(p + 0x294) = lbl_8049CC34;
                }
            }
            __dt__5ActorFv(this_, 0);
        }
        if (freeFlag > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

extern "C" char* fn_801E9850(char* p) {
    fn_801D0F40(p);
    *(void***)p = lbl_804A5568;
    *(u32*)(p + 0x2a8) = 0;
    *(u8*)(p + 0x2ac) = 0;
    *(u8*)(p + 0x2ad) = 0;
    __construct_array(p + 0x2b0, (void*)__ct__Q29JGeometry8TVec2_f_Fv, 0, 8, 0x20);
    *(u8*)(p + 0x3b0) = 0;
    *(f32*)(p + 0x3b4) = 0.0f;
    *(s32*)(p + 0x3b8) = -1;
    *(s16*)(p + 0x3bc) = 0;
    *(u32*)(p + 0x3c0) = 0;
    return p;
}

// Initialize the nine shared JAS memory pools once and register their destructors.
#include "JSystem/JAudio/JASFakeMatchFSA.h"
#include "dolphin/gx.h"
