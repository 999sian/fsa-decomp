#define GAME_ACTOR_USE_SDK_VEC
#include "Game/RegionalOffsets.h"
#include "Game/Actor.h"
#include "JSystem/JGeometry/Vec.h"
#include "Game/TlwpDrawParam.h"
#include "JSystem/JAudio/JASFakeMatchFSA.h"


extern "C" char lbl_804B16E0[];
extern "C" void __dt__5ActorFv(Actor*, s32);
extern "C" void* GetParticleSystem();
extern "C" void forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(void*, void*);
extern "C" u8 gGameSharedState[];
extern "C" u8 gMenuSettings[];
extern "C" const u16 sGbaOutMarkerEffectIds[4];
extern "C" void* gGraphicsMgr;
extern "C" void* gHud;
extern "C" void* sManager__8JUTVideo;
extern "C" void* GetPlayerPosition(s32);
extern "C" void Camera_ProjectToScreen(void*, void*, s32, s32, void*);
extern "C" void Camera_AddFocusPoint(void*, void*);
extern "C" void* SpawnParticleEffect(u32, void*, u16, s32, s32, s32, s32, s32, f32);
extern "C" void UpdateEmitterPosition(void*, void*, s32, s32, s32);
extern "C" void fn_8043E7CC(void*, JGeometry::TVec3f);
extern "C" f32 lbl_80543C0C;
extern "C" f32 lbl_80543C10;
extern "C" f32 lbl_80543C14;

extern "C" const char* sGbaOutMarkerTex01[];
extern "C" const char* sGbaOutMarkerTex02[];
extern "C" const f32 lbl_80543C08;
extern "C" void* GetSharedArchiveResource(u32, const char*);
extern "C" void Sprite_DrawTexture(void*, void*, void*, TlwpDrawParam*);
static inline f32 markerSin(f32 x) { return sin(x); }
static inline f32 markerCos(f32 x) { return cos(x); }
static inline void markerRotMtx(f32 m[3][4], f32 ax, f32 ay, f32 az, f32& s) {
    f32 cx;
    f32 sx = markerSin(ax);
    f32 sy = markerSin(ay);
    f32 sz = markerSin(az);
    cx = markerCos(ax);
    f32 cy = markerCos(ay);
    f32 cz = markerCos(az);
    f32 cc = cx * cz;
    f32 ss = sx * sy;
    f32 cs = cx * sz;
    m[0][0] = s * (cy * cz);
    m[1][0] = s * (cy * sz);
    m[2][0] = s * -sy;
    m[0][1] = s * (ss * cz - cs);
    m[1][1] = s * (ss * sz + cc);
    m[2][1] = s * (sx * cy);
    m[0][2] = s * (cc * sy + sx * sz);
    m[1][2] = s * (cs * sy - sx * cz);
    m[2][2] = s * (cx * cy);
    m[0][3] = lbl_80543C08;
    m[1][3] = lbl_80543C08;
    m[2][3] = lbl_80543C08;
}
static inline bool isMarkerOn(u8 mask) { return (gGameSharedState[SHARED_STATE_OFFSET(0x236)] & mask) != 0; }
#pragma opt_lifetimes off
#pragma opt_lifetimes on
// Draws the "kk_gbaOut" marker of each player whose marker bit is set this frame (texture _01 or _02
// by the marker's side, chosen by UpdateGbaOutMarkers), then clears the bit; players without one reset their side.
extern "C" void DrawGbaOutMarkers(u8* self) {
    for (int player = 0; player < 4; player++) {
        u8 mask = 1 << player;
        u32 active = isMarkerOn(mask);
        if (active != 0U) {
            TlwpDrawParam param;
            f32 mtx[3][4];
            param.color = 2;
            param.palette = 2;
            param.f2d = 1;
            f32 scale = *(f32*)(gMenuSettings + 0x30);
            markerRotMtx(mtx, lbl_80543C08, lbl_80543C08, lbl_80543C08, scale);
            param.c = mtx;
            if (self[0x240 + player] == 0) {
                void* tex = GetSharedArchiveResource('TIMG', sGbaOutMarkerTex01[player]);
                s32 room = *(s32*)(self + 4);
                void* pos = gGameSharedState + player * 12 + SHARED_STATE_OFFSET(0x1c4);
                if (room < 8) Sprite_DrawTexture(*(void**)((u8*)gGraphicsMgr + 0x20), pos, tex, &param);
            } else if (self[0x240 + player] == 1) {
                void* tex = GetSharedArchiveResource('TIMG', sGbaOutMarkerTex02[player]);
                s32 room = *(s32*)(self + 4);
                void* pos = gGameSharedState + player * 12 + SHARED_STATE_OFFSET(0x1c4);
                if (room < 8) Sprite_DrawTexture(*(void**)((u8*)gGraphicsMgr + 0x20), pos, tex, &param);
            }
            gGameSharedState[SHARED_STATE_OFFSET(0x236)] &= ~mask;
        } else {
            self[0x240 + player] = 0xff;
        }
    }
}
#pragma opt_lifetimes reset

static inline void setMarkerPosition(JGeometry::TVec3f* dst, const JGeometry::TVec3f& src) {
    dst->x = src.x;
    dst->y = src.y;
    dst->z = src.z;
}

// Follows player 0, and for each player whose GBA-out marker bit is set, moves the marker off the
// screen edge it's nearest to (side 0: down, 1: up, with some hysteresis), keeps it in view and
// spawns or moves its particle effect. Players without a marker lose their effect.
extern "C" void UpdateGbaOutMarkers(u8* self) {
    f32* playerPos = (f32*)GetPlayerPosition(0);
    *(f32*)(self + 0xc) = playerPos[0];
    *(f32*)(self + 0x10) = playerPos[1];
    *(f32*)(self + 0x14) = playerPos[2];
    for (int player = 0; player < 4; player++) {
        u8* marker = gGameSharedState + player * 12;
        if (gGameSharedState[SHARED_STATE_OFFSET(0x236)] & (u8)(1 << player)) {
            JGeometry::TVec3f pos;
            JGeometry::TVec3f screenPos;
            JGeometry::TVec3f copy;
            JGeometry::TVec3f effectPos;
            JGeometry::TVec3f newPos;
            pos = *(JGeometry::TVec3f*)(marker + SHARED_STATE_OFFSET(0x1c4));
            Camera_ProjectToScreen(*(void**)((u8*)gGraphicsMgr + 0x24), marker + SHARED_STATE_OFFSET(0x1c4), 0, 0, &screenPos);
            // *(u16*)(renderMode + 6): the EFB height
            if (self[0x240 + player] == 0xff) {
                if (screenPos.y > lbl_80543C0C * (f32)(s32)*(u16*)(*(u8**)((u8*)sManager__8JUTVideo + 4) + 6)) {
                    self[0x240 + player] = 0;
                    pos.y += *(f32*)(gMenuSettings + 0x34);
                } else {
                    self[0x240 + player] = 1;
                    pos.y -= *(f32*)(gMenuSettings + 0x34);
                }
            } else {
                if (screenPos.y > lbl_80543C10 * (f32)(s32)*(u16*)(*(u8**)((u8*)sManager__8JUTVideo + 4) + 6)) {
                    self[0x240 + player] = 0;
                    pos.y += *(f32*)(gMenuSettings + 0x34);
                } else if (screenPos.y < lbl_80543C14 * (f32)(s32)*(u16*)(*(u8**)((u8*)sManager__8JUTVideo + 4) + 6)) {
                    self[0x240 + player] = 1;
                    pos.y -= *(f32*)(gMenuSettings + 0x34);
                }
            }
            copy = pos;
            newPos = copy;
            setMarkerPosition((JGeometry::TVec3f*)(marker + SHARED_STATE_OFFSET(0x1c4)), newPos);
            if (*(s32*)(self + 4) < 8) {
                Camera_AddFocusPoint(*(void**)((u8*)gGraphicsMgr + 0x24), marker + SHARED_STATE_OFFSET(0x1c4));
            }
            if (*(void**)(self + 0x230 + player * 4) == 0) {
                *(void**)(self + 0x230 + player * 4) = SpawnParticleEffect(*(u32*)(self + 4), marker + SHARED_STATE_OFFSET(0x1c4), sGbaOutMarkerEffectIds[player], 1, 1, 0, 0, 1, *(f32*)(gMenuSettings + 0x30));
                *(u32*)((u8*)*(void**)(self + 0x230 + player * 4) + 0xf4) |= 0x40; // JPABaseEmitter::mFlags
            } else {
                UpdateEmitterPosition(*(void**)(self + 0x230 + player * 4), marker + SHARED_STATE_OFFSET(0x1c4), 1, 1, 1);
            }
            effectPos = *(JGeometry::TVec3f*)(marker + SHARED_STATE_OFFSET(0x1c4));
            fn_8043E7CC(gHud, effectPos);
        } else if (*(void**)(self + 0x230 + player * 4)) {
            void* emitterMgr = *(void**)((u8*)GetParticleSystem() + 0xc);
            forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(emitterMgr, *(void**)(self + 0x230 + player * 4));
            *(void**)(self + 0x230 + player * 4) = 0;
        }
    }
}

extern "C" void fn_8043824C(u8* p) {
    for (int i = 0; i < 4; i++) {
        *(void**)(p + 0x230 + i * 4) = 0;
        p[0x240 + i] = 0xff;
    }
    p[0x11e] = 1;
    p[0x11f] = 1;
}

extern "C" Actor* fn_80438284(Actor* a, s16 n) {
    if (a) {
        *(void**)a = lbl_804B16E0;
        void** p = (void**)a;
        for (int i = 0; i < 4; i++) {
            if (p[0x8c]) {
                void* mgr = *(void**)((u8*)GetParticleSystem() + 0xc);
                forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(mgr, p[0x8c]);
                p[0x8c] = 0;
            }
            p++;
        }
        __dt__5ActorFv(a, 0);
        if (n > 0) operator delete(a);
    }
    return a;
}


