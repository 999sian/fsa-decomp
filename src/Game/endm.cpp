// TU 0x802e9428-0x802eb21c (actor ENDM).
// Function bodies from EverydaySimpleDev/FSA-Decomp (CC0), commit 09725c3.
#include "Game/esd/types.h"
#include "Game/RegionalOffsets.h"
#include "JSystem/JGeometry/Box.h"
#include "JSystem/JMath/JMath.h"
#include "JSystem/JGeometry/Util.h"

extern char* gGraphicsMgr;
extern "C" void Camera_SetOverrideView(void* mgr, f32* pos, f32 f);

// ---- Endm_dtor_802E9428.cpp ----
extern "C" void __dt__5ActorFv(void* this_, int how);
extern "C" void __dl__FPv(void* this_);
extern void* lbl_804AA0FC[];

extern "C" void* fn_802E9428(void* this_, short how) {
    if (this_) {
        *(void**)this_ = lbl_804AA0FC;
        __dt__5ActorFv(this_, 0);
        if (how > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

// ---- Endm_EmptyHook.cpp ----
// Endm_EmptyHook - ENDM: empty no-op override (0x4, leaf, no extab needed)
extern "C" {

void Endm_EmptyHook(void) {}

}

// fn_802E948C - ENDM: start a move towards target over n frames; returns 0
// (int->float constant 0x805412F0 is compiler-generated: the TU must own its
// .sdata2 before it can link.)
// when already there.
extern "C" u8 fn_802E948C(char* p, f32 target, s32 frames) {
    f32 cur = *(f32*)(p + 0x270);
    if (cur == target) {
        return 0;
    }
    f32 step = __fabsf(cur - target) / (f32)frames;
    if (cur < target) {
        *(f32*)(p + 0x278) = step;
    } else {
        *(f32*)(p + 0x278) = -step;
    }
    *(f32*)(p + 0x274) = target;
    return 1;
}

#include "Game/Endm.h"

// Follows the target, clamps the camera to its bounds, and advances the zoom.
extern "C" void fn_802E94F4(char* actor) {
    EndmCamera* camera = (EndmCamera*)actor;
    JGeometry::TVec3<f32> followVelocity;
    JGeometry::TBox2<f32> viewBounds;
    JGeometry::TVec2<f32> viewCenter;
    JGeometry::TVec2<f32> centerCopy;
    f32 targetX;
    f32 targetY;
    targetY = camera->targetY;
    targetX = camera->targetX;
    if (camera->followTargetLocked) {
        camera->followX = targetX;
        camera->followY = targetY;
    } else {
        followVelocity = *(JGeometry::TVec3<f32>*)(camera->followActor + 0x3c);
        f32 deltaX = camera->followX - targetX;
        f32 deltaY = camera->followY - targetY;
        f32 deltaXSquared = deltaX * deltaX;
        f32 deltaYSquared = deltaY * deltaY;
        f32 distance = JGeometry::TUtil<f32>::sqrt(deltaXSquared + deltaYSquared);
        f32 speed = PSVECMag((Vec*)&followVelocity);
        if (distance <= 1.5f * speed) {
            camera->followX = targetX;
            camera->followY = targetY;
            camera->followTargetLocked = 1;
        } else if (distance <= 2.0f * speed) {
            camera->followX += (camera->targetX - camera->followX) * 0.5f;
            camera->followY += (camera->targetY - camera->followY) * 0.5f;
        } else if (0.1f * distance < 2.5f) {
            f32 previousX, previousY;
            camera->followX = (camera->targetX - (previousX = camera->followX)) * 0.1f + previousX;
            camera->followY = (camera->targetY - (previousY = camera->followY)) * 0.1f + previousY;
        } else {
            f32 angleRadians = JMath::atanTable_.atan2_(camera->targetY - camera->followY, camera->targetX - camera->followX);
            f32 angleScale = 10430.378f;
            s16 heading = (s16)(angleRadians * angleScale);
            camera->followX = 2.5f * JMACosShort(heading) + camera->followX;
            camera->followY = 2.5f * JMASinShort(heading) + camera->followY;
        }
    }
    {
        f32* centerCopyX = &centerCopy.x;
        f32 followY;
        f32 followX;
        followX = camera->followX;
        followY = camera->followY;
        JGeometry::TVec2<f32> centerOffset(0.0f, -30.0f);
        centerCopy.x = followX;
        centerCopy.y = followY;
        viewCenter.x = followX + centerOffset.x;
        f64 centerXDouble = viewCenter.x;
        f32 centerX = (f32)centerXDouble;
        viewCenter.y = followY + centerOffset.y;
        viewBounds = *(JGeometry::TBox2<f32>*)(*(char**)(gGraphicsMgr + 0x24) + 0x164);
        centerCopy.x = viewCenter.x;
        centerCopy.y = viewCenter.y;
        f32 half = 0.5f;
        f32 viewWidth = viewBounds.f.x - viewBounds.i.x;
        f32 halfWidth = viewWidth * half;
        f32 viewHeight = viewBounds.f.y - viewBounds.i.y;
        f32 halfHeight = viewHeight * half;
        f32 maxYHalfHeight = viewHeight * half;
        if (centerX + halfWidth >= camera->maxX) {
            viewCenter.x = camera->maxX - halfWidth;
        } else if (centerX - halfWidth <= camera->minX) {
            viewCenter.x = camera->minX + halfWidth;
        }
        if (viewCenter.y + halfHeight >= camera->maxY) {
            viewCenter.y = camera->maxY - maxYHalfHeight;
        } else if (viewCenter.y - viewHeight * half <= camera->minY) {
            viewCenter.y = camera->minY + viewHeight * half;
        }
    }
    if (camera->viewWidth != camera->targetViewWidth) {
        camera->viewWidth = camera->viewWidth + camera->viewWidthStep;
        if (camera->viewWidthStep < 0.0f) {
            if (camera->viewWidth < camera->targetViewWidth) {
                camera->viewWidth = camera->targetViewWidth;
            }
        } else {
            if (camera->viewWidth > camera->targetViewWidth) {
                camera->viewWidth = camera->targetViewWidth;
            }
        }
    }
    Camera_SetOverrideView(*(void**)(gGraphicsMgr + 0x24), &viewCenter.x, (f32)(s32)camera->viewWidth);
}

extern "C" void* GetAreaManager(void);
// Endm_checkScreenEdge - ENDM: screen-edge check of the scroll position.
extern "C" void fn_802D9CB0(void* rec);
// ENDM (ending): checks the followed position against the 512x384 screen it is in.
// While walking, returns 1 once it reaches the edge in the route's current direction
// (0 up, 1 down, 2 left, 3 right; 0xff ends the route). While still entering a screen
// (0x297), waits until it is fully inside from the entry side, then clears the flag.
extern "C" u8 Endm_checkScreenEdge(char* p, const f32* __restrict pos) {
    s32 screenX = (s32)pos[0] % 512;
    s32 screenY = (s32)pos[1] % 384 - 30;
    if (*(u8*)(p + 0x297) == 0) {
        u8 dir = **(u8**)(p + 0x290);
        if (dir == 0xff) {
            *(s32*)(p + 0x23c) = 7;
            return 0;
        }
        switch (dir) {
        case 0:
            if (screenY - ((s32)*(f32*)(p + 0x270) * 3 / 4) / 2 < 0x10) {
                return 1;
            }
            break;
        case 1:
            if (screenY + ((s32)*(f32*)(p + 0x270) * 3 / 4) / 2 > 0x170) {
                return 1;
            }
            break;
        case 2:
            if (screenX - (s32)*(f32*)(p + 0x270) / 2 < 0x10) {
                return 1;
            }
            break;
        case 3:
            if (screenX + (s32)*(f32*)(p + 0x270) / 2 > 0x1f0) {
                return 1;
            }
            break;
        }
    } else {
        s32 edge;
        switch (*(u8*)(p + 0x28d)) {
        case 0:
            edge = screenY + ((s32)*(f32*)(p + 0x270) * 3 / 4) / 2;
            if (edge < 0x170 && edge > 0x160) {
                *(u8*)(p + 0x297) = 0;
            }
            break;
        case 1:
            edge = screenY - ((s32)*(f32*)(p + 0x270) * 3 / 4) / 2;
            if (edge > 0x20 && edge < 0x30) {
                *(u8*)(p + 0x297) = 0;
            }
            break;
        case 2:
            edge = screenX + (s32)*(f32*)(p + 0x270) / 2;
            if (edge < 0x1f0 && edge > 0x1e0) {
                *(u8*)(p + 0x297) = 0;
            }
            break;
        case 3:
            edge = screenX - (s32)*(f32*)(p + 0x270) / 2;
            if (edge > 0x10 && edge < 0x20) {
                *(u8*)(p + 0x297) = 0;
            }
            break;
        }
        if (*(u8*)(p + 0x297) == 0) {
            fn_802D9CB0(GetAreaManager());
        }
    }
    return 0;
}

extern void* lbl_8053AF30;
extern void* lbl_8053AEF0;
extern void* gHud;
#pragma pool_data on
const u8 lbl_8046F280[] = {0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,1,0,0,0,2,0,0,0,2,0,0,0,2,0,0,0,3,0,0,0,3,0,0,0,0,0,0,0,0,0,0,0,4,0,0,0,5,0,0,0,5,0,0,0,6,0,0,0,7,0,0,0,7};
const u32 Endm_layers[] = {0,0,0,1,1,1,1,0,1,3,3,0,0,0,0,3,3};
const s16 Endm_times[] = {180,180,180,180,180,180,180,180,180,180,180,180,180,180,180,180,180};
const u16 Endm_paths[] = {13,0,13,1,13,2,13,3,14,0,14,1,14,2,14,3,15,0,15,1,16,3,15,2,15,3,17,0,16,0,16,1,16,2};
const u8 Endm_fades[] = {0,0,1,1,2,2,2,3,3,3,3,4,5,5,6,7,7,0,0,0};
const u8 Endm_effects[] = {1,0,1,1,1,0,0,1,1,1,0,1,1,0,1,0,0,0,0,0};
#pragma pool_data reset
// Camera movement parameters for each shot in the ending sequence.
static JGeometry::TVec2<f32> lbl_804D56A8[17] = {
    JGeometry::TVec2<f32>(50.0f, 40.0f), JGeometry::TVec2<f32>(50.0f, 40.0f), JGeometry::TVec2<f32>(50.0f, 40.0f),
    JGeometry::TVec2<f32>(50.0f, 40.0f), JGeometry::TVec2<f32>(50.0f, 40.0f), JGeometry::TVec2<f32>(50.0f, 40.0f),
    JGeometry::TVec2<f32>(50.0f, 40.0f), JGeometry::TVec2<f32>(50.0f, 40.0f), JGeometry::TVec2<f32>(50.0f, 40.0f),
    JGeometry::TVec2<f32>(50.0f, 40.0f), JGeometry::TVec2<f32>(50.0f, 40.0f), JGeometry::TVec2<f32>(50.0f, 40.0f),
    JGeometry::TVec2<f32>(50.0f, 40.0f), JGeometry::TVec2<f32>(50.0f, 40.0f), JGeometry::TVec2<f32>(50.0f, 40.0f),
    JGeometry::TVec2<f32>(50.0f, 40.0f), JGeometry::TVec2<f32>(50.0f, 40.0f),
};
static JGeometry::TVec2<f32> lbl_804D5730[17] = {
    JGeometry::TVec2<f32>(2740.0f, 1726.0f), JGeometry::TVec2<f32>(2000.0f, 100.0f), JGeometry::TVec2<f32>(250.0f, 100.0f),
    JGeometry::TVec2<f32>(612.0f, 520.0f), JGeometry::TVec2<f32>(330.0f, 3286.0f), JGeometry::TVec2<f32>(1170.0f, 1728.0f),
    JGeometry::TVec2<f32>(1890.0f, 310.0f), JGeometry::TVec2<f32>(768.0f, 3250.0f), JGeometry::TVec2<f32>(1744.0f, 2520.0f),
    JGeometry::TVec2<f32>(768.0f, 2850.0f), JGeometry::TVec2<f32>(768.0f, 690.0f), JGeometry::TVec2<f32>(768.0f, 1710.0f),
    JGeometry::TVec2<f32>(768.0f, 2200.0f), JGeometry::TVec2<f32>(1600.0f, 1344.0f), JGeometry::TVec2<f32>(1280.0f, 3215.0f),
    JGeometry::TVec2<f32>(768.0f, 3700.0f), JGeometry::TVec2<f32>(664.0f, 3704.0f),
};
extern u8* lbl_804AA0B8[];
extern const f32 lbl_80541318;
extern const f32 lbl_805412EC;
extern "C" void* getInstance__10ScreenFadeFv();
extern "C" void fn_80119958(void*);
extern "C" void fn_80119998(void*, int, int, int, int, int, int, int);
extern "C" char* fn_8016A3AC();
extern "C" void fn_8016A2B4(void*);
extern "C" u8 StaffRoll_RequestPage(void*, u8);
extern "C" void fn_804432DC(void*, u8, int, int);
extern "C" void fn_8043A268(void*, int, int, s16, f32, f32);
extern "C" void AreaManager_InitFloor(void*);
extern "C" char* GetActorPool();
extern "C" void fn_802DCD1C(void*, s32*);
extern "C" void fn_803613D0(void*);
extern "C" void fn_80362634(void*);
extern "C" void fn_8036E544(void*);
// The view's centre (the shot's point, 30 units up) and the current view box.
static inline void Endm_getView(char* p, JGeometry::TVec2<f32>& pos, JGeometry::TBox2<f32>& bounds) {
    JGeometry::TVec2<f32> tmp;
    f32* dummy = &tmp.x;
    f32 x0;
    f32 y0;
    x0 = *(f32*)(p + 0x250);
    y0 = *(f32*)(p + 0x254);
    JGeometry::TVec2<f32> off(0.0f, -30.0f);
    tmp.x = x0;
    tmp.y = y0;
    pos.x = x0 + off.x;
    pos.y = y0 + off.y;
    bounds = *(JGeometry::TBox2<f32>*)(*(char**)(gGraphicsMgr + 0x24) + 0x164);
    tmp.x = pos.x;
    tmp.y = pos.y;
}
// Points the area manager at the shot's floor.
static inline void Endm_setPath(char* p) {
    u32 b;
    u32 a;
    a = Endm_paths[*(u8*)(p+0x28c)];
    b = Endm_paths[*(u8*)(p+0x28c)+1];
    char* rec = (char*)GetAreaManager();
    *(u32*)(rec+4)=a; *(u32*)(rec+8)=b;
}
// Points the area manager back at the floor saved at 0x280.
static inline void Endm_restorePath(char* p) {
    u32 oldA;
    u32 oldB;
    oldA=*(u32*)(p+0x280); oldB=*(u32*)(p+0x284);
    char* rec=(char*)GetAreaManager();
    *(u32*)(rec+4)=oldB; *(u32*)(rec+8)=oldA;
}
static inline u8 Endm_isInside(const JGeometry::TBox2<f32>& box, const JGeometry::TVec3<f32>& pos) {
    f32 x=pos.x;
    f32 y;
    u8 inside=0;
    if(x>=box.i.x && (y=pos.y)>=box.i.y && x<box.f.x && y<box.f.y) inside=1;
    return inside;
}
// Centres the view on the shot's point inside the camera's limits, and moves its width one step.
static inline void Endm_updateView(char* p) {
    JGeometry::TBox2<f32> bounds;
    JGeometry::TVec2<f32> pos;
    {
        Endm_getView(p, pos, bounds);
        f64 d = pos.x;
        f32 px = (f32)d;
        f32 half = 0.5f;
        f32 w = bounds.f.x - bounds.i.x;
        f32 hw = w * half;
        f32 h = bounds.f.y - bounds.i.y;
        f32 hh = h * half;
        f32 hh2 = h * half;
        f32 maxX = *(f32*)(p + 0x268);
        if (px + hw >= maxX) {
            pos.x = maxX - hw;
        } else if (px - hw <= *(f32*)(p + 0x260)) {
            pos.x = *(f32*)(p + 0x260) + hw;
        }
        if (pos.y + hh >= *(f32*)(p + 0x26c)) {
            pos.y = *(f32*)(p + 0x26c) - hh2;
        } else if (pos.y - h * half <= *(f32*)(p + 0x264)) {
            pos.y = *(f32*)(p + 0x264) + h * half;
        }
    }
    if (*(f32*)(p + 0x270) != *(f32*)(p + 0x274)) {
        *(f32*)(p + 0x270) = *(f32*)(p + 0x270) + *(f32*)(p + 0x278);
        if (*(f32*)(p + 0x278) < 0.0f) {
            if (*(f32*)(p + 0x270) < *(f32*)(p + 0x274)) {
                *(f32*)(p + 0x270) = *(f32*)(p + 0x274);
            }
        } else {
            if (*(f32*)(p + 0x270) > *(f32*)(p + 0x274)) {
                *(f32*)(p + 0x270) = *(f32*)(p + 0x274);
            }
        }
    }
    Camera_SetOverrideView(*(void**)(gGraphicsMgr + 0x24), &pos.x, (f32)(s32)*(f32*)(p + 0x270));
}
static inline u8 Endm_tick(s32* timer) {
    if (*timer) --*timer;
    return (u32)__cntlzw(*timer) >> 5;
}

#pragma inline_max_size(4000)
#pragma inline_max_total_size(20000)

extern "C" void fn_802E9B6C(char* p) {
    s32 i;
    s32 offset;
    JGeometry::TVec3<f32> actorPos;
    JGeometry::TBox2<f32> box;
    struct Cast {
        static inline void initFloor(char* p) {
            u32 a = Endm_paths[*(u8*)(p+0x28c)];
            u32 b = Endm_paths[*(u8*)(p+0x28c)+1];
            char* rec = (char*)GetAreaManager();
            *(u32*)(rec+4)=a; *(u32*)(rec+8)=b;
            AreaManager_InitFloor(GetAreaManager());
            u32 oldB;
            u32 oldA;
            oldA=*(u32*)(p+0x280); oldB=*(u32*)(p+0x284);
            rec=(char*)GetAreaManager();
            *(u32*)(rec+4)=oldB; *(u32*)(rec+8)=oldA;
        }
        static inline void clear() {
        s32 offset;
        char* a;
        s32 count=*(s32*)(GetActorPool()+0x1008);
        s32 i;
        for(i=0,offset=0;i<count;offset+=4,++i) {
            a=*(char**)(GetActorPool()+8+offset);
            if(!a || *(u8*)(a+0x11c)!=1) continue;
            u32 id=*(u32*)(a+0x1a0);
            if(id==0x454f574c) { fn_803613D0(a); *(u8*)(a+0x11c)=0; }
            else if(id==0x45455443) { fn_80362634(a); *(u8*)(a+0x11c)=0; }
            else if(id==0x454c4b32) { fn_8036E544(a); *(u8*)(a+0x11c)=0; }
            else if(id==0x52555059) *(u8*)(a+0x11c)=0;
        }
    } };
    ++*(s32*)(p + 0x234);
    switch (*(s32*)(p + 0x23c)) {
    case 0:
    again:
        if (*(u8*)(p + 0x29a)) {
    begin:
        *(u8*)(p + 0x29a) = 0;
        if (*(u8*)(p + 0x294) == 0) *(s32*)(p + 0x27c) = 300;
        else if (*(u8*)(p + 0x294) == 7) *(s32*)(p + 0x27c) = 480;
        else *(s32*)(p + 0x27c) = 420;
        *((u8*)lbl_8053AF30 + STAFF_ROLL_DRAW_REQUEST) = 1;
        ++*(u8*)(p + 0x294);
        if (*(u8*)(p + 0x294) > 7) *(u8*)(p + 0x294) = 7;
        *(s32*)(p + 0x23c) = 1;
        if (*(u8*)(p + 0x299) == 1) {
            fn_80119958(getInstance__10ScreenFadeFv());
            fn_80119998(getInstance__10ScreenFadeFv(), 50, 0, 0, 0, 0, 0, 0);
            *(u8*)(p + 0x299) = 0;
        }
        char* mgr = fn_8016A3AC();
        *(s32*)(mgr + 0x1d8) = -1;
        fn_8016A2B4(fn_8016A3AC());
        } else {
            *(u8*)(p+0x29a)=StaffRoll_RequestPage(lbl_8053AF30, *(u8*)(p+0x294));
            if (*(u8*)(p+0x29a)==1) goto begin;
        }
        break;
    case 1:
        *((u8*)lbl_8053AF30 + STAFF_ROLL_DRAW_REQUEST) = 1;
        if (Endm_tick((s32*)(p + 0x27c))) {
            fn_80119998(getInstance__10ScreenFadeFv(), 100, 0, 2, 0, 0, 20, 0);
            *(s32*)(p + 0x27c) = 60;
            *(s32*)(p + 0x23c) = 2;
        }
        break;
    case 2:
        if (Endm_tick((s32*)(p + 0x27c))) {
            if (*(u8*)(p + 0x230) == 15) *(s32*)(p + 0x23c) = 4;
            else *(s32*)(p + 0x23c) = 3;
        } else *((u8*)lbl_8053AF30 + STAFF_ROLL_DRAW_REQUEST) = 1;
        break;
    case 3:
        if (Endm_fades[*(u8*)(p+0x230)] == 0) {
            fn_804432DC(lbl_8053AEF0, Endm_fades[*(u8*)(p+0x230)], 200, 200);
            *(s32*)(p + 0x27c) = 430;
        } else {
            fn_804432DC(lbl_8053AEF0, Endm_fades[*(u8*)(p+0x230)], 0, 200);
            *(s32*)(p + 0x27c) = 200;
        }
        *(s32*)(p + 0x23c) = 4;
        *(u8*)(p + 0x28c) = *(u8*)(p + 0x230) * 2;
        break;
    case 4:
        if (Endm_tick((s32*)(p + 0x27c))) {
            u32 n = *(u8*)(p + 0x230);
            if (Endm_effects[n]) {
                f32* tbl = (f32*)lbl_804D56A8;
                fn_8043A268(gHud, ((u32*)lbl_8046F280)[n], Endm_layers[n],
                    Endm_times[n], tbl[n*2], (&tbl[n*2])[1]);
            }
            *(f32*)(p + 0x274) = 300.0f;
            fn_802E948C(p, 300.0f, 1);
            Cast::initFloor(p);
            s32 count;
            
            count=*(s32*)(GetActorPool()+0x1008);
            for (i=0,offset=0;i<count;offset+=4,++i) {
                *(char**)(p+0x240)=*(char**)(GetActorPool()+8+offset);
                char* actor=*(char**)(p+0x240);
                if (!actor || *(u32*)(actor+0x1a0)!=0x454f574c || *(u8*)(actor+0x11c)!=1 || (*(u32*)(actor+0x90)&0x100)) continue;
                if (*(u8*)(p+0x230)>=4 && *(u8*)(p+0x230)<=6 && !(*(u32*)(actor+0x90)&7)) continue;
                *(s32*)(p+0x23c)=5;
                *(JGeometry::TVec3<f32>*)(p+0x244)=*(JGeometry::TVec3<f32>*)(*(char**)(p+0x240)+0xc);
                const f32* point=(f32*)lbl_804D5730 + *(u8*)(p+0x230)*2;
                *(f32*)(p+0x250)=point[0];
                *(f32*)(p+0x254)=point[1];
                f32 zoom = (f32)(s32)*(f32*)(p+0x270);
                JGeometry::TVec2<f32> pos(*(f32*)(p+0x250), *(f32*)(p+0x254)+-30.0f);
                Camera_SetOverrideView(*(void**)(gGraphicsMgr+0x24), &pos.x, zoom);
                *(u8**)(p+0x290)=lbl_804AA0B8[*(u8*)(p+0x230)];
                *(f32*)(p+0x260)=512.0f*(int)(*(f32*)(p+0x250)/512.0f);
                *(f32*)(p+0x264)=384.0f*(int)(*(f32*)(p+0x254)/384.0f);
                if (*(u8*)(p+0x230)==5) *(f32*)(p+0x26c)-=30.0f;
                else if (*(u8*)(p+0x230)==16) *(f32*)(p+0x260)+=75.0f;
                *(f32*)(p+0x268)=512.0f+*(f32*)(p+0x260);
                *(f32*)(p+0x26c)=384.0f+*(f32*)(p+0x264);
                u8 d=**(u8**)(p+0x290);
                if(d==0xff) return;
                if(d==0) *(f32*)(p+0x264)-=384.0f;
                else if(d==1) *(f32*)(p+0x26c)+=384.0f;
                else if(d==2) *(f32*)(p+0x260)-=512.0f;
                else if(d==3) *(f32*)(p+0x268)+=512.0f;
                return;
            }
            *(u8*)(p+0x11c)=0;
        } else if (*(s32*)(p+0x27c)==60) fn_80119998(getInstance__10ScreenFadeFv(),100,0,2,0,0,20,0);
        break;
    case 5: {
        *(JGeometry::TVec3<f32>*)(p+0x244)=*(JGeometry::TVec3<f32>*)(*(char**)(p+0x240)+0xc);
        if (*(s32*)(*(char**)(p+0x240)+0x230)==1) {
            fn_802E94F4(p);
            *(u8*)(p+0x297)=1;
        } else {
            *(u8*)(p+0x298)=0;
            Endm_updateView(p);
            break;
        }
        *(u8*)(p+0x28d)=**(u8**)(p+0x290);
        if (*(u8*)(p+0x28d)==0xff) { *(s32*)(p+0x23c)=7; break; }
        Endm_setPath(p);
        if (*(u8*)(p+0x28d)==0) { s32 v[2]; v[0]=0; v[1]=-1; fn_802DCD1C(GetAreaManager(),v); }
        else if (*(u8*)(p+0x28d)==1) { s32 v[2]; v[0]=0; v[1]=1; fn_802DCD1C(GetAreaManager(),v); }
        else if (*(u8*)(p+0x28d)==2) { s32 v[2]; v[0]=-1; v[1]=0; fn_802DCD1C(GetAreaManager(),v); }
        else if (*(u8*)(p+0x28d)==3) { s32 v[2]; v[0]=1; v[1]=0; fn_802DCD1C(GetAreaManager(),v); }
        Endm_restorePath(p);
        *(s32*)(p+0x23c)=6;
        *(u16*)(p+0x288)=(s32)(*(f32*)(p+0x244)/512.0f);
        *(u16*)(p+0x28a)=(s32)(*(f32*)(p+0x248)/384.0f);
        if (**(u8**)(p+0x290)!=0xff) {
            *(f32*)(p+0x260)=512.0f*(int)(*(f32*)(p+0x250)/512.0f);
            *(f32*)(p+0x264)=384.0f*(int)(*(f32*)(p+0x254)/384.0f);
            *(f32*)(p+0x268)=512.0f+*(f32*)(p+0x260);
            *(f32*)(p+0x26c)=384.0f+*(f32*)(p+0x264);
            if (*(u8*)(p+0x230)==5) *(f32*)(p+0x26c)-=30.0f;
            else if (*(u8*)(p+0x230)==16) *(f32*)(p+0x260)+=75.0f;
            u8 d=**(u8**)(p+0x290);
            if(d==0) *(f32*)(p+0x264)-=384.0f;
            else if(d==1) *(f32*)(p+0x26c)+=384.0f;
            else if(d==2) *(f32*)(p+0x260)-=512.0f;
            else if(d==3) *(f32*)(p+0x268)+=512.0f;
        }
        ++*(u8**)(p+0x290);
        break;
    }
    case 6: {
        *(JGeometry::TVec3<f32>*)(p+0x244)=*(JGeometry::TVec3<f32>*)(*(char**)(p+0x240)+0xc);
        fn_802E94F4(p);
        if (*(u16*)(p+0x288)!=(u16)(s32)(*(f32*)(p+0x244)/512.0f) ||
            *(u16*)(p+0x28a)!=(u16)(s32)(*(f32*)(p+0x248)/384.0f)) {
            JGeometry::TVec3<f32> pos=*(JGeometry::TVec3<f32>*)(p+0x244);
            if(Endm_checkScreenEdge(p,&pos.x)) {
                *(s32*)(p+0x23c)=5; *(u8*)(p+0x297)=1;
            }
        }
        break;
    }
    case 7:
        if(!*(u8*)(p+0x29a)) *(u8*)(p+0x29a)=StaffRoll_RequestPage(lbl_8053AF30,*(u8*)(p+0x294));
        if(!*(s32*)(p+0x27c)) {
            *(JGeometry::TVec3<f32>*)(p+0x244)=*(JGeometry::TVec3<f32>*)(*(char**)(p+0x240)+0xc);
            fn_802E94F4(p);
            s32 state=*(s32*)(*(char**)(p+0x240)+0x230);
            if(state==2 || state==3) { *(u8*)(p+0x295)=state; *(s32*)(p+0x27c)=200; }
        } else {
            Endm_updateView(p);
            --*(s32*)(p+0x27c);
            if(!*(s32*)(p+0x27c)) {
            finish:
                *(s32*)(p+0x27c)=60;
                fn_80119998(getInstance__10ScreenFadeFv(),100,0,2,0,0,20,0);
                *(s32*)(p+0x23c)=8;
                break;
            }
            actorPos=*(JGeometry::TVec3<f32>*)(*(char**)(p+0x240)+0xc);
            box=*(JGeometry::TBox2<f32>*)(*(char**)(gGraphicsMgr+0x24)+0x164);
            if(!(*(u32*)(*(char**)(p+0x240)+0x90)&7)) {
                box.f.x+=16.0f; box.i.x-=16.0f;
                box.f.y+=16.0f; box.i.y-=16.0f;
            }
            if(!Endm_isInside(box,actorPos)) goto finish;
            if(*(u8*)(*(char**)(p+0x240)+0x11c)) break;
            goto finish;
        }
        break;
    case 8:
        if(Endm_tick((s32*)(p+0x27c))) {
            if(*(u8*)(p+0x295)==2) *(s32*)(p+0x23c)=0;
            else { *(s32*)(p+0x23c)=4; *(s32*)(p+0x27c)=10; }
            ++*(u8*)(p+0x230);
            *(u8*)(p+0x28c)=*(u8*)(p+0x230)*2;
            const f32* point=(f32*)lbl_804D5730 + *(u8*)(p+0x230)*2;
            *(f32*)(p+0x258)=point[0];
            *(f32*)(p+0x25c)=point[1];
            *(f32*)(p+0xc)=*(f32*)(p+0x258);
            *(f32*)(p+0x10)=*(f32*)(p+0x25c);
            *(char**)(p+0x240)=0;
            Cast::clear();
            *(u8*)(p+0x231)=0;
        } else {
            Endm_updateView(p);
        }
        break;
    }
    if(*(char**)(p+0x240) && *(s32*)(p+0x23c)<7)
        *(JGeometry::TVec3<f32>*)(p+0xc)=*(JGeometry::TVec3<f32>*)(p+0x244);
}

// fn_802EACC8 - ENDM: setParams().
extern "C" void* GetAreaManager(void);
extern const f32 lbl_80541318;
extern const f32 lbl_805412EC;
extern void* gSoundMgr;
extern void* lbl_8053AF30;
extern "C" void Sound_StartBgm(void* obj, u32 id, s32 a, s32 b);
extern "C" u8 StaffRoll_RequestPage(void* obj, u8 v);
extern "C" void fn_802EACC8(char* p) {
    *(s32*)(p + 0x284) = *(s32*)((char*)GetAreaManager() + 0x4);
    *(s32*)(p + 0x280) = *(s32*)((char*)GetAreaManager() + 0x8);
    *(s32*)(p + 0x23c) = 0;
    *(u8*)(p + 0x230) = 0;
    *(u8*)(p + 0x28d) = 0;
    *(u8*)(p + 0x298) = 0;
    *(s32*)(p + 0x240) = 0;
    *(u8*)(p + 0x294) = 0;
    *(u8*)(p + 0x295) = 0;
    *(u8*)(p + 0x299) = 1;
    *(f32*)(p + 0x270) = lbl_80541318;
    *(f32*)(p + 0x274) = lbl_80541318;
    *(f32*)(p + 0x278) = lbl_805412EC;
    Sound_StartBgm(gSoundMgr, 0x1000028, 1, 0);
    *(s32*)(p + 0x234) = 0;
    *(u8*)(p + 0x231) = 0;
    *(u8*)(p + 0x29a) = StaffRoll_RequestPage(lbl_8053AF30, *(u8*)(p + 0x294));
}

// Shared JAudio pool __sinit (docs/game/sinit_pools.md). Drop the ESD
// macros/typedefs that clash with the JSystem headers first.
#undef ALIGN_NEXT
#undef ALIGN_PREV
#undef ARRAY_SIZE
#undef ASM
#undef ATTRIBUTE_ALIGN
#undef IS_ALIGNED
#undef IS_NOT_ALIGNED
#undef MACROS_H
#undef MAX
#undef MIN
#undef NULL
#define NULL 0
#define unknown jsys_unknown
#include "JSystem/JAudio/JASFakeMatchFSA.h"
