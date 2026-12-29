#include "types.h"
#include <dolphin/mtx.h>
#include <dolphin/gx/GXLighting.h>
#include "Navi/f_op_view.h"
#include "Navi/d_camera.h"

extern GXColor g_NaviLight_color;
extern const GXColor NaviLight_matColor, NaviLight_ambColor;
extern "C" f32* NaviLight_getPosition(f32*);
extern "C" f32* NaviLight_getTarget(f32*);
extern "C" void mDoMtx_inverseTranspose(Mtx, Mtx);
extern "C" void fn_801C68EC(const Vec*, const Vec*, Vec*);
extern "C" void fn_801C692C(const Vec*, Vec*);
extern "C" void fn_801DCA0C(GXLightObj*, f32, f32, f32);
extern "C" void fn_801DCA1C(GXLightObj*, f32, f32, f32);
extern "C" void fn_801DCA38(GXLightObj*, GXColor);
extern "C" void fn_801DC93C(GXLightObj*, f32, f32, GXDistAttnFn);
extern "C" void fn_801DC7AC(GXLightObj*, f32, GXSpotFn);
extern "C" void fn_801DCA44(GXLightObj*, GXLightID);

// Debug settings of the camera and its light (the object at lbl_802C5BFC).
struct NaviCameraHIO {
    /* 0x00 */ void* vtable;
    /* 0x04 */ s8 childNo;
    /* 0x08 */ s32 unk_0x08;
    /* 0x0C */ Vec eye;
    /* 0x18 */ Vec center;
    /* 0x24 */ f32 near;
    /* 0x28 */ f32 far;
    /* 0x2C */ f32 fovy;
    /* 0x30 */ f32 unk_0x30;
    /* 0x34 */ f32 unk_0x34;
    /* 0x38 */ f32 unk_0x38;
    /* 0x3C */ Vec lightPos;
    /* 0x48 */ Vec lightTarget;
    /* 0x54 */ f32 unk_0x54;
    /* 0x58 */ f32 unk_0x58;
    /* 0x5C */ f32 unk_0x5C;
    /* 0x60 */ f32 unk_0x60;
    /* 0x64 */ f32 unk_0x64;
    /* 0x68 */ f32 unk_0x68;
    /* 0x6C */ s16 bank;
    /* 0x6E */ s16 preset;
    /* 0x70 */ s16 unk_0x70;
    /* 0x72 */ s16 unk_0x72;
    /* 0x74 */ u8 useView;
    /* 0x75 */ u8 unk_0x75;
    /* 0x76 */ u8 useLight;
    /* 0x77 */ u8 unk_0x77;
    /* 0x78 */ u8 unk_0x78;
    /* 0x79 */ u8 unk_0x79;
};

struct NaviCameraPreset {
    Vec eye;
    Vec center;
};

// Bits of NaviDemoCamera::flags: which of its values the cutscene has set.
#define NAVI_DEMO_CAMERA_FOVY 0x04
#define NAVI_DEMO_CAMERA_EYE 0x10
#define NAVI_DEMO_CAMERA_UP 0x20
#define NAVI_DEMO_CAMERA_CENTER 0x40
#define NAVI_DEMO_CAMERA_ROLL 0x80

// The camera of a cutscene (The Wind Waker's dDemo_camera_c).
struct NaviDemoCamera {
    /* 0x00 */ void* vtable;
    /* 0x04 */ u8 flags;
    /* 0x08 */ f32 near;
    /* 0x0C */ f32 far;
    /* 0x10 */ f32 fovy;
    /* 0x14 */ f32 aspect;
    /* 0x18 */ Vec eye;
    /* 0x24 */ Vec up;
    /* 0x30 */ Vec center;
    /* 0x3C */ f32 roll; // in degrees
}; // size 0x40

// Bit of NaviDemoLight::flags: the cutscene has set its position.
#define NAVI_DEMO_LIGHT_POSITION 0x02

// A light of a cutscene, as far as it is known.
struct NaviDemoLight {
    /* 0x00 */ void* vtable;
    /* 0x04 */ u8 flags;
    /* 0x08 */ u8 unk_0x08[0xC];
    /* 0x14 */ Vec position;
};

// The cutscene manager, as far as it is known.
struct NaviDemoManager {
    /* 0x00 */ u8 unk_0x00[0x10];
    /* 0x10 */ u8 objects[0x30]; // its camera and lights
    /* 0x40 */ s32 mode;         // 2: the cutscene is over
};

extern NaviDemoManager* lbl_802FEC58;
extern "C" NaviDemoCamera* fn_8001F818(void* objects);
extern "C" NaviDemoLight* fn_8001F82C(void* objects, u8 no);
extern "C" void fn_8001FFB8(NaviDemoManager* demo);
extern "C" void fn_801168BC(s16* angle, s16 value); // cSAngle's constructor

// cSAngle: an angle, 0x10000 for a full turn.
struct NaviAngle {
    s16 value;
};

extern u8 lbl_802B7CA0[];
extern u8 lbl_8028F1E0[];
extern void* lbl_8028F648[];
extern u8 lbl_802C5BFC[];
extern u8 lbl_802C5B90[];
extern void* lbl_8028F39C[];
extern void* lbl_8028F4EC[];
extern u8 g_NaviCameraStatus;
extern u8 lbl_802FF20D;
extern u8 lbl_802FF20E;
extern s32 g_NaviCameraOrder;
extern "C" f32 lbl_803013C0;
extern "C" s32 fn_800137B8(void*, s32, s32);
extern u8 lbl_802BB0FC[];
extern "C" void NaviCamera_viewSetup(u8* p);
// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x80111cdc-0x80114664 (28 functions). split_file divides it into the game's real files.

extern void* lbl_8028F648[];
extern "C" void fn_8015AB1C(void* ptr);
extern "C" void fn_80111CDC(NaviCameraHIO* self) {
    self->vtable = lbl_8028F648;
    self->childNo = -1;
    self->unk_0x08 = 0;
    self->preset = 0;
    self->eye.x = ((NaviCameraPreset*)lbl_8028F1E0)[self->preset].eye.x;
    self->eye.y = ((NaviCameraPreset*)lbl_8028F1E0)[self->preset].eye.y;
    self->eye.z = ((NaviCameraPreset*)lbl_8028F1E0)[self->preset].eye.z;
    self->center.x = ((NaviCameraPreset*)lbl_8028F1E0)[self->preset].center.x;
    self->center.y = ((NaviCameraPreset*)lbl_8028F1E0)[self->preset].center.y;
    self->center.z = ((NaviCameraPreset*)lbl_8028F1E0)[self->preset].center.z;
    self->near = 5.0f;
    self->far = 160000.0f;
    self->fovy = 35.0f;
    self->unk_0x30 = 10000.0f;
    self->unk_0x34 = 10.0f;
    self->unk_0x38 = 0.1f;
    self->bank = 0;
    self->useView = 0;
    self->unk_0x75 = 0;
    self->unk_0x70 = 120;
    self->lightPos.x = -22000.0f;
    self->lightPos.y = 13000.0f;
    self->lightPos.z = 25000.0f;
    self->lightTarget.x = 0.0f;
    self->lightTarget.y = 0.0f;
    self->lightTarget.z = 0.0f;
    self->useLight = 0;
    self->unk_0x77 = 0;
    self->unk_0x78 = 0;
    self->unk_0x54 = 100.0f;
    self->unk_0x58 = 435.0f;
    self->unk_0x5C = 485.0f;
    self->unk_0x60 = 120.0f;
    self->unk_0x64 = 430.0f;
    self->unk_0x68 = -55.0f;
    self->unk_0x79 = 0;
    self->unk_0x72 = 120;
}

extern "C" void* fn_80111E64(void* ptr, s16 param_2) {
    if (ptr != nullptr && param_2 > 0) {
        fn_8015AB1C(ptr);
    }
    return ptr;
}

extern "C" s32 fn_80111EE0(u8* p);
extern "C" void fn_80111EA0(u8* p) {
    fn_80111EE0(p);
}

// A DVD thread command that loads a file into memory (mDoDvdThd_toMainRam_c).
struct NaviLoadRequest {
    /* 0x00 */ u8 unk_0x00[0xc];
    /* 0x0C */ u8 ready;
    /* 0x10 */ virtual ~NaviLoadRequest();
    /* 0x14 */ u8 mountDirection;
    /* 0x18 */ s32 entryNumber;
    /* 0x1C */ void* data;
    /* 0x20 */ u32 size;
    /* 0x24 */ u32 heap;

    s32 sync() { return ready; }
};

// View of the camera while its files are being loaded.
struct NaviCameraFiles {
    /* 0x000 */ u8 unk_0x000[0x240];
    /* 0x240 */ NaviLoadRequest* request;
    /* 0x244 */ NaviLoadRequest* viewRequests[8];
    /* 0x264 */ u8 unk_0x264[0x6C];
    /* 0x2D0 */ void* data;
    /* 0x2D4 */ u32 size;
    /* 0x2D8 */ void* viewData[8];
};

extern "C" s32 fn_80111FE0(NaviCameraFiles* self);
extern "C" void fn_80111EC0(NaviCameraFiles* self) {
    fn_80111FE0(self);
}

extern "C" s32 fn_80111EE0(u8* p) {
    s32 i;
    f32 zero = lbl_803013C0;
    u8* base = lbl_802C5B90;
    u8* a = base;
    u8* b = base + 0x24;
    u8* c = base + 0x3c;
    u8* d = base + 0x54;
    *(f32*)(base + 0x0) = zero;
    *(f32*)(a + 0x4) = zero;
    *(f32*)(a + 0x8) = zero;
    *(f32*)(a + 0xc) = zero;
    *(f32*)(a + 0x10) = zero;
    *(f32*)(a + 0x14) = zero;
    *(f32*)(base + 0x24) = zero;
    *(f32*)(b + 0x4) = zero;
    *(f32*)(b + 0x8) = zero;
    g_NaviCameraOrder = 0;
    g_NaviCameraStatus = 0;
    lbl_802FF20E = 0;
    *(f32*)(base + 0x3c) = zero;
    *(f32*)(c + 0x4) = zero;
    *(f32*)(c + 0x8) = zero;
    *(f32*)(base + 0x54) = zero;
    *(f32*)(d + 0x4) = zero;
    *(f32*)(d + 0x8) = zero;
    *(s32*)(p + 0x240) = fn_800137B8(lbl_8028F39C[lbl_802FF20D], 0, 0);
    for (i = 0; i < 8; i++) {
        *(s32*)(p + 0x244 + i * 4) = fn_800137B8(lbl_8028F4EC[i], 0, 0);
    }
    return 2;
}

extern "C" s32 fn_80111FE0(NaviCameraFiles* self) {
    s32 i;
    if (self->request->sync() == 0) {
        return 0;
    }
    for (i = 0; i < 8; i++) {
        if (self->viewRequests[i]->sync() == 0) {
            return 0;
        }
    }
    self->data = self->request->data;
    self->size = self->request->size;
    delete self->request;
    self->request = NULL;
    for (i = 0; i < 8; i++) {
        self->viewData[i] = self->viewRequests[i]->data;
        delete self->viewRequests[i];
        self->viewRequests[i] = NULL;
    }
    return 4;
}

#pragma dont_inline on
extern "C" BOOL fn_801123B4(u8* p) {
    if (lbl_802C5BFC[0x74] != 0) {
        *(f32*)(p + 0xc8) = *(f32*)(lbl_802C5BFC + 0x24);
        *(f32*)(p + 0xcc) = *(f32*)(lbl_802C5BFC + 0x28);
        *(f32*)(p + 0xd0) = *(f32*)(lbl_802C5BFC + 0x2c);
        *(f32*)(p + 0xd8) = *(f32*)(lbl_802C5BFC + 0xc);
        *(f32*)(p + 0xdc) = *(f32*)(lbl_802C5BFC + 0x10);
        *(f32*)(p + 0xe0) = *(f32*)(lbl_802C5BFC + 0x14);
        *(f32*)(p + 0xe4) = *(f32*)(lbl_802C5BFC + 0x18);
        *(f32*)(p + 0xe8) = *(f32*)(lbl_802C5BFC + 0x1c);
        *(f32*)(p + 0xec) = *(f32*)(lbl_802C5BFC + 0x20);
        *(s16*)(p + 0xfc) = *(s16*)(lbl_802C5BFC + 0x6c);
    }
    if (lbl_802C5BFC[0x76] != 0) {
        *(f32*)(lbl_802BB0FC + 0x408) = *(f32*)(lbl_802C5BFC + 0x3c);
        *(f32*)(lbl_802BB0FC + 0x40c) = *(f32*)(lbl_802C5BFC + 0x40);
        *(f32*)(lbl_802BB0FC + 0x410) = *(f32*)(lbl_802C5BFC + 0x44);
        *(f32*)(lbl_802BB0FC + 0x414) = *(f32*)(lbl_802C5BFC + 0x48);
        *(f32*)(lbl_802BB0FC + 0x418) = *(f32*)(lbl_802C5BFC + 0x4c);
        *(f32*)(lbl_802BB0FC + 0x41c) = *(f32*)(lbl_802C5BFC + 0x50);
    }
    NaviCamera_viewSetup(p);
    return 1;
}
#pragma dont_inline reset

extern NaviCameraStateFunc NaviCamera_stateNormalFunc;
extern "C" s32 fn_801E10A0(void*, void*); // __ptmf_cmpr: whether two member function pointers differ
extern "C" s32 fn_801E1070(void*);        // __ptmf_test: whether a member function pointer is set
// Switches the camera to another state function, unless it is already the current one. The old one is
// called a last time to clean up, then the new one for the first time.
extern "C" BOOL NaviCamera_setState(NaviCamera* self, NaviCameraStateFunc* newState, int arg) {
    if (fn_801E10A0(&self->stateFunc, newState) != 0) { // __ptmf_cmpr
        if (fn_801E1070(&self->stateFunc) != 0) { // __ptmf_test
            self->step = NAVI_CAMERA_STEP_LEAVE;
            (self->*self->stateFunc)(arg);
        }
        self->stateFunc = *newState;
        self->step = NAVI_CAMERA_STEP_ENTER;
        self->timers[0] = 0;
        self->timers[1] = 0;
        self->timers[2] = 0;
        self->timers[3] = 0;
        self->values[0] = 0.0f;
        self->values[1] = 0.0f;
        (self->*self->stateFunc)(arg);
    }
    return TRUE;
}

// State function: leaves the camera's view alone while it is ordered to hold, then goes back to the normal state.
extern "C" BOOL NaviCamera_stateHold(NaviCamera* self) {
    if (self->step == NAVI_CAMERA_STEP_ENTER) {
        g_NaviCameraStatus = NAVI_CAMERA_STATUS_ORDER;
        self->step++;
    } else if (self->step != NAVI_CAMERA_STEP_LEAVE && !(g_NaviCameraOrder & NAVI_CAMERA_ORDER_HOLD)) {
        NaviCameraStateFunc next = NaviCamera_stateNormalFunc;
        NaviCamera_setState(self, &next, 0);
    }
    return TRUE;
}

extern "C" BOOL fn_80113E74(void) {
    NaviView* view = *(NaviView**)(lbl_802B7CA0 + 0x13e4);
    NaviAngle bank;
    fn_801168BC(&bank.value, view->bank);
    f32 fovy = view->fovy;
    NaviDemoCamera* camera = fn_8001F818(lbl_802FEC58->objects);
    u8* play = lbl_802BB0FC;
    NaviDemoLight* light = fn_8001F82C(lbl_802FEC58->objects, 1);
    if (light != NULL && (light->flags & NAVI_DEMO_LIGHT_POSITION)) {
        *(f32*)(play + 0x408) = light->position.x;
        *(f32*)(play + 0x40c) = light->position.y;
        *(f32*)(play + 0x410) = light->position.z;
    }
    if (camera != NULL) {
        if (camera->flags & NAVI_DEMO_CAMERA_CENTER) {
            view->center.x = camera->center.x;
            view->center.y = camera->center.y;
            view->center.z = camera->center.z;
        }
        if (camera->flags & NAVI_DEMO_CAMERA_EYE) {
            view->eye.x = camera->eye.x;
            view->eye.y = camera->eye.y;
            view->eye.z = camera->eye.z;
        }
        if (camera->flags & NAVI_DEMO_CAMERA_UP) {
            view->up.x = camera->up.x;
            view->up.y = camera->up.y;
            view->up.z = camera->up.z;
        }
        if (camera->flags & NAVI_DEMO_CAMERA_ROLL) {
            NaviAngle roll;
            fn_801168BC(&roll.value, 182.04445f * -camera->roll);
            bank.value = roll.value;
        }
        if (camera->flags & NAVI_DEMO_CAMERA_FOVY) {
            fovy = camera->fovy;
        }
        view->bank = bank.value;
        view->fovy = fovy;
    }
    if (lbl_802FEC58->mode == 2) {
        fn_8001FFB8(lbl_802FEC58);
        return TRUE;
    }
    return FALSE;
}

extern f32 g_dCamera_eyeOffset[];
extern f32 g_dCamera_centerOffset[];
extern u8 g_j3dSys[];
extern "C" void fn_801C6760(void* projMtx, f32 fovy, f32 aspect, f32 near, f32 far);
extern "C" void mDoMtx_lookAt(void* viewMtx, void* eye, void* center, s16 bank);
extern "C" void fn_801C5E74(void* src, void* inv);
extern "C" void fn_801C5D74(void* src, void* dst);
extern "C" void mDoMtx_concatProjView(void* projMtx, void* viewMtx, void* projViewMtx);
// Makes the camera's matrices from its view settings: the projection, the view (with the eye and center moved by
// their offsets), its inverse, its rotation alone, and projection and view combined. J3D gets the view matrix too.
extern "C" void NaviCamera_viewSetup(u8* camera) {
    NaviView* view = (NaviView*)camera;
    fn_801C6760(view->projMtx, view->fovy, view->aspect, view->near, view->far); // C_MTXPerspective
    Vec eye, center;
    eye.x = view->eye.x + g_dCamera_eyeOffset[0];
    eye.y = view->eye.y + g_dCamera_eyeOffset[1];
    eye.z = view->eye.z + g_dCamera_eyeOffset[2];
    center.x = view->center.x + g_dCamera_centerOffset[0];
    center.y = view->center.y + g_dCamera_centerOffset[1];
    center.z = view->center.z + g_dCamera_centerOffset[2];
    mDoMtx_lookAt(view->viewMtx, &eye, &center, view->bank);
    fn_801C5E74(view->viewMtx, view->invViewMtx); // PSMTXInverse
    fn_801C5D74(view->viewMtx, view->viewMtxNoTrans); // PSMTXCopy
    f32 zero = lbl_803013C0;
    view->viewMtxNoTrans[0][3] = zero;
    view->viewMtxNoTrans[1][3] = zero;
    view->viewMtxNoTrans[2][3] = zero;
    fn_801C5D74(view->viewMtx, g_j3dSys); // j3dSys.setViewMtx
    mDoMtx_concatProjView(view->projMtx, view->viewMtx, view->projViewMtx);
}

extern "C" void fn_8011217C(void);
extern "C" void fn_80114118(void) {
    fn_8011217C();
}

extern u8 lbl_802B7CA0[];
extern u8 lbl_802C5BFC[];
extern u8 g_mDoHIO_root[];
extern "C" void JKRHeap_free(void*, s32);
extern "C" void mDoHIO_deleteChild(void*);
extern "C" s32 fn_80114138(u8* p) {
    s32 i;
    *(s32*)(lbl_802B7CA0 + 0x13e4) = 0;
    JKRHeap_free(*(void**)(p + 0x2d0), 0);
    *(void**)(p + 0x2d0) = 0;
    *(void**)(p + 0x2d4) = 0;
    for (i = 0; i < 8; i++) {
        JKRHeap_free(*(void**)(p + 0x2d8), 0);
        *(void**)(p + 0x2d8) = 0;
        p += 4;
    }
    u8* s = lbl_802C5BFC;
    s8 b = *(s8*)(s + 4);
    if (b >= 0) {
        if (--*(s32*)(s + 8) == 0) {
            mDoHIO_deleteChild(g_mDoHIO_root + 4);
            *(s8*)(s + 4) = -1;
        }
    }
    return 1;
}

extern NaviCameraStateFunc lbl_8028F518;
extern "C" void fn_8000CF00(void* viewMtx, Vec* eye, Vec* center, Vec* up, s16 bank);
extern "C" void fn_800123C8(f32 fovy, f32 aspect, f32 near, f32 far);
extern "C" BOOL fn_801141FC(NaviCamera* self) {
    if (*(s32*)(lbl_802BB0FC + 0x44) == 0x11) {
        g_NaviCameraOrder |= 8;
    }

    NaviCameraStateFunc* stateFunc = &self->stateFunc;
    if (!*stateFunc) {
        NaviCameraStateFunc newFunc = lbl_8028F518;
        if (*stateFunc != newFunc) {
            if (*stateFunc) {
                self->step = NAVI_CAMERA_STEP_LEAVE;
                (self->**stateFunc)(0);
            }
            *stateFunc = newFunc;
            self->step = NAVI_CAMERA_STEP_ENTER;
            self->timers[0] = 0;
            self->timers[1] = 0;
            self->timers[2] = 0;
            self->timers[3] = 0;
            self->values[0] = 0.0f;
            self->values[1] = 0.0f;
            (self->**stateFunc)(0);
        }
    }
    (self->**stateFunc)(0);

    u8* win = lbl_802B7CA0 + 0x1398;
    Vec center, eye;
    eye.x = self->eye.x + g_dCamera_eyeOffset[0];
    eye.y = self->eye.y + g_dCamera_eyeOffset[1];
    eye.z = self->eye.z + g_dCamera_eyeOffset[2];
    center.x = self->center.x + g_dCamera_centerOffset[0];
    center.y = self->center.y + g_dCamera_centerOffset[1];
    center.z = self->center.z + g_dCamera_centerOffset[2];
    fn_8000CF00(self->viewMtx, &eye, &center, &self->up, self->bank);
    fn_801C5D74(self->viewMtx, self->viewMtxNoTrans);
    self->viewMtxNoTrans[0][3] = 0.0f;
    self->viewMtxNoTrans[1][3] = 0.0f;
    self->viewMtxNoTrans[2][3] = 0.0f;
    *(void**)(lbl_802B7CA0 + 0x16b8) = win;
    *(void**)(lbl_802B7CA0 + 0x16bc) = win;
    *(void**)(lbl_802B7CA0 + 0x16c0) = self;
    fn_800123C8(self->fovy, self->aspect, self->near, self->far);
    return TRUE;
}

extern "C" BOOL fn_801123B4(u8* p);
extern "C" void fn_801143FC(u8* p) {
    fn_801123B4(p);
}

extern "C" BOOL fn_8011441C(void);
extern "C" BOOL fn_8011441C(void)
{
    return TRUE;
}

// Loads the scene's light into GX_LIGHT0, with its position and direction in view space, and sets up one color
// channel lit by it: a white material, no ambient light. The light neither fades with distance nor narrows to a spot.
// The GX and matrix functions that still have placeholder names have their SDK names next to them.
extern "C" void NaviLight_load(void) {
    GXLightObj light;
    Mtx normalMtx;
    Vec viewVec, direction, position, target;
    Vec positionTmp, targetTmp;
    MtxPtr viewMtx = (MtxPtr)g_j3dSys;
    NaviLight_getPosition(&positionTmp.x);
    position.x = positionTmp.x;
    position.y = positionTmp.y;
    position.z = positionTmp.z;
    NaviLight_getTarget(&targetTmp.x);
    target.x = targetTmp.x;
    target.y = targetTmp.y;
    target.z = targetTmp.z;
    mDoMtx_inverseTranspose(viewMtx, normalMtx);
    PSMTXMultVec(viewMtx, &position, &viewVec);
    fn_801DCA0C(&light, viewVec.x, viewVec.y, viewVec.z); // GXInitLightPos
    fn_801C68EC(&target, &position, &direction); // PSVECSubtract
    fn_801C692C(&direction, &direction); // PSVECNormalize
    PSMTXMultVec(normalMtx, &direction, &viewVec);
    fn_801DCA1C(&light, viewVec.x, viewVec.y, viewVec.z); // GXInitLightDir
    fn_801DCA38(&light, g_NaviLight_color); // GXInitLightColor
    fn_801DC93C(&light, 0.0f, 0.0f, GX_DA_GENTLE); // GXInitLightDistAttn
    fn_801DC7AC(&light, 0.0f, GX_SP_FLAT); // GXInitLightSpot
    fn_801DCA44(&light, GX_LIGHT0); // GXLoadLightObjImm
    GXSetChanAmbColor(GX_COLOR0A0, NaviLight_ambColor);
    GXSetChanMatColor(GX_COLOR0A0, NaviLight_matColor);
    GXSetChanCtrl(GX_COLOR0, TRUE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT0, GX_DF_CLAMP, GX_AF_NONE);
    GXSetNumChans(1);
}

extern "C" void fn_801145CC(f32* out, u8* obj) {
    out[0] = *(f32*)(obj + 0x414);
    out[1] = *(f32*)(obj + 0x418);
    out[2] = *(f32*)(obj + 0x41c);
}

extern u8 lbl_8028F1E0[];
extern u8 lbl_80301398;
extern "C" void fn_801145E8(void* out, s32 idx) {
    u8* tbl = &lbl_80301398;
    s32 off = tbl[idx] * 0x18;
    u32* src = (u32*)(lbl_8028F1E0 + off);
    u32 a = src[0];
    u32 b = src[1];
    ((u32*)out)[0] = a;
    ((u32*)out)[1] = b;
    ((u32*)out)[2] = src[2];
}

extern "C" void* fn_8011461C(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8028F648;
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}
