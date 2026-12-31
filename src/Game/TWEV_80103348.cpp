// TWEV_80103348: .text 0x80103348-0x801042D0 (actor TWEV)
// Function bodies adapted from EverydaySimpleDev/FSA-Decomp (CC0).
#include "types.h"
#define GAME_ACTOR_USE_SDK_VEC
#include "Game/TWEV.h"
#include "JSystem/JGeometry/Vec.h"
extern "C" void Actor_PlaySound(void*, u32, s32);
extern "C" s32 SpawnParticleEffect(void*, void*, f32, s32, s32, s32, s32, s32, s32);
extern "C" void fn_80134DE4(void*, s32, s32);
extern "C" void* GetAreaManager(void);
extern "C" void setRoomSwitch(void*, u32, s32, s32);
extern void* gGameContext;
extern const f32 lbl_8053C1E8;

struct TWEVParam {
    u8 buf[16];
    s32 a;
    s32 b;
    void* c;
    s8 d[11];
    s32 e;
    u8 f[3];
    s32 g;
    s32 h;
    s32 i;
};

struct TWEVVec {
    f32 x;
    f32 y;
    f32 z;
};

typedef f32 TWEVMtx[3][4];

extern "C" double sin(double);
extern "C" double cos(double);

extern char lbl_80463BD0[];
extern f32 lbl_8053C1D0;
extern const f32 lbl_8053C1D4;
extern f32 lbl_8053C1D8;

static inline f32 twevSin(f32 x) { return sin(x); }
static inline f32 twevCos(f32 x) { return cos(x); }
static inline void fn_80103348_rotMtx(TWEVMtx m, f32 ax, f32 ay, f32 az, f32 s = 1.0f) {
    f32 cx;
    f32 sx = twevSin(ax);
    f32 sy = twevSin(ay);
    f32 sz = twevSin(az);
    cx = twevCos(ax);
    f32 cy = twevCos(ay);
    f32 cz = twevCos(az);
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
}

// ---- from Game/fn_80103F28_dtor.cpp

extern "C" void __dt__5ActorFv(void* this_, int flag);
#ifndef dtor_80084580
#define dtor_80084580(p) (::operator delete(p))
#endif
extern "C" void ReleaseEmitter(void* handle);
extern void* lbl_8049CA40[];

extern "C" void fn_80103348(void* this_);
extern "C" u32 Archive10_GetResource(u32 tag, void* name);
extern "C" void Actor_DrawTexture(void* this_, u32 id, void* param, s32 n, f32 a, f32 b, f32 c);
extern "C" void fn_80103348(void* floorActor) {
    // Draw the broken floor and its three rotating pieces, then restore the actor position.
    char* actor = (char*)floorActor;
    TWEVVec* position = (TWEVVec*)(actor + 0xc);
    TWEVVec* pieces = (TWEVVec*)(actor + 0x238);
    char* textureNames = lbl_80463BD0;
    TWEVParam draw;
    TWEVMtx rotation;
    JGeometry::TVec3<f32> savedPos;
    s32 index;
    f32 zero = 0.0f;

    draw.a = -1;
    draw.b = -1;
    for (index = 0; (u8)index < 16; index += 8) {
        draw.buf[(u8)index] = index;
        draw.buf[(u8)(index + 1)] = index + 1;
        draw.buf[(u8)(index + 2)] = index + 2;
        draw.buf[(u8)(index + 3)] = index + 3;
        draw.buf[(u8)(index + 4)] = index + 4;
        draw.buf[(u8)(index + 5)] = index + 5;
        draw.buf[(u8)(index + 6)] = index + 6;
        draw.buf[(u8)(index + 7)] = index + 7;
    }
    draw.a = -1;
    draw.b = 0;
    draw.c = 0;
    draw.d[0] = 0;
    draw.d[1] = 0;
    draw.d[2] = 0;
    draw.d[3] = 1;
    draw.d[4] = 1;
    draw.d[5] = 0;
    draw.d[6] = 0;
    draw.d[7] = 0;
    draw.d[8] = 0;
    draw.d[9] = 0;
    draw.d[10] = 1;
    draw.e = 3;
    draw.f[0] = 1;
    draw.f[1] = 0;
    draw.f[2] = 0;
    draw.g = -1;
    draw.h = 0;
    draw.i = 2;

    savedPos = *(JGeometry::TVec3<f32>*)(actor + 0xc);
    draw.d[1] = -3;
    u32 texture = Archive10_GetResource('TIMG', textureNames + 0xc);
    Actor_DrawTexture(floorActor, texture, &draw, -1, lbl_8053C1D0, lbl_8053C1D0, lbl_8053C1D0);

    position->x = pieces[0].x;
    position->y = pieces[0].y;
    position->z = pieces[0].z;
    rotation[0][3] = 0.0f;
    rotation[1][3] = 0.0f;
    rotation[2][3] = 0.0f;
    fn_80103348_rotMtx(rotation, zero, *(s32*)(actor + 0x264) / lbl_8053C1D4, zero, 1.0f);
    draw.c = rotation;
    draw.d[1] = 1;
    texture = Archive10_GetResource('TIMG', textureNames + 0x20);
    Actor_DrawTexture(floorActor, texture, &draw, -1, lbl_8053C1D0, lbl_8053C1D0, lbl_8053C1D0);

    position->x = pieces[1].x;
    position->y = pieces[1].y;
    position->z = pieces[1].z;
    rotation[0][3] = 0.0f;
    rotation[1][3] = 0.0f;
    rotation[2][3] = 0.0f;
    fn_80103348_rotMtx(rotation, zero, *(s32*)(actor + 0x268) / lbl_8053C1D4, zero, 1.0f);
    draw.c = rotation;
    texture = Archive10_GetResource('TIMG', textureNames + 0x34);
    Actor_DrawTexture(floorActor, texture, &draw, -1, lbl_8053C1D0, lbl_8053C1D0, lbl_8053C1D0);

    position->x = pieces[2].x;
    position->y = pieces[2].y;
    position->z = pieces[2].z;
    rotation[0][3] = 0.0f;
    rotation[1][3] = 0.0f;
    rotation[2][3] = 0.0f;
    fn_80103348_rotMtx(rotation, zero, *(s32*)(actor + 0x26c) / lbl_8053C1D4, zero, 1.0f);
    draw.c = rotation;
    texture = Archive10_GetResource('TIMG', textureNames + 0x48);
    Actor_DrawTexture(floorActor, texture, &draw, -1, lbl_8053C1D0, lbl_8053C1D0, lbl_8053C1D0);

    position->x = savedPos.x;
    position->y = savedPos.y;
    position->z = savedPos.z;
}

extern "C" void fn_80103914(void* this_) {
    char* p = (char*)this_;
    s32 mode = *(s32*)(p + 0x234);
    switch (mode) {
    case 0:
        fn_80103348(this_);
        break;
    case 1:
        if (*(s32*)(p + 0x230) == 2) {
            TWEVParam param;
            s32 i;
            param.a = -1;
            param.b = -1;
            for (i = 0; (u8)i < 16; i += 8) {
                param.buf[(u8)i] = i;
                param.buf[(u8)(i + 1)] = i + 1;
                param.buf[(u8)(i + 2)] = i + 2;
                param.buf[(u8)(i + 3)] = i + 3;
                param.buf[(u8)(i + 4)] = i + 4;
                param.buf[(u8)(i + 5)] = i + 5;
                param.buf[(u8)(i + 6)] = i + 6;
                param.buf[(u8)(i + 7)] = i + 7;
            }
            param.a = -1;
            param.b = 0;
            param.c = 0;
            param.d[0] = 0;
            param.d[1] = 0;
            param.d[2] = 0;
            param.d[3] = 1;
            param.d[4] = 1;
            param.d[5] = 0;
            param.d[6] = 0;
            param.d[7] = 0;
            param.d[8] = 0;
            param.d[9] = 0;
            param.d[10] = 1;
            param.e = 3;
            param.f[0] = 1;
            param.f[1] = 0;
            param.f[2] = 0;
            param.g = -1;
            param.h = 0;
            param.i = 2;
            u32 id = Archive10_GetResource(0x54494d47, lbl_80463BD0);
            Actor_DrawTexture(this_, id, &param, -1, lbl_8053C1D0, lbl_8053C1D0, lbl_8053C1D0);
        }
        break;
    case 2:
        break;
    }
}

inline void twevUpdateSingle(void* this_) {
    char* p = (char*)this_;
        switch (*(s32*)(p + 0x230)) {
        case 1: break;
        case 0:
            if ((u8)((Actor*)this_)->v11()) {
                *(s32*)(p + 0x230) = 2;
                SpawnParticleEffect(*(void**)(p + 4), p + 0xc, 1.0f, 0xd3, 2, 2, 0, 0, 1);
                SpawnParticleEffect(*(void**)(p + 4), p + 0xc, 1.0f, 0xd4, 2, 2, 0, 0, 1);
                fn_80134DE4(gGameContext, 1, 0);
                Actor_PlaySound(this_, 0x30001, 0);
            }
            break;
        default: break;
        }

}

// Advance the floor's timed breakup, moving each piece and setting the room flag when it completes.
extern "C" void fn_80103A90(TwevFloor* floorActor) {
    TwevFloor* floor = floorActor;
    switch (floor->mode) {
    case TWEV_BREAKABLE_FLOOR:
        switch (floor->phase) {
        case TWEV_WAITING:
            if ((u8)((Actor*)floorActor)->v11()) {
                floor->phase = TWEV_WARNING;
                floor->phaseFrame = 0;
                SpawnParticleEffect(*(void**)&floor->mRoom, &floor->mPos, 1.0f, 0x499, 2, 2, 0, 0, 1);
                SpawnParticleEffect(*(void**)&floor->mRoom, &floor->mPos, 1.0f, 0x49a, 2, 2, 0, 0, 1);
            }
            break;
        case TWEV_WARNING:
            ++floor->phaseFrame;
            Actor_PlaySound(floorActor, 0x3006f, 0);
            if (floor->phaseFrame >= 180) {
                floor->phase = TWEV_BREAKING;
                floor->phaseFrame = 0;
            }
            break;
        case TWEV_BREAKING:
            Actor_PlaySound(floorActor, 0x3006f, 0);
            ++floor->phaseFrame;
            if (floor->phaseFrame > 1) {
                floor->pieceVelocityY[1] += lbl_8053C1E8;
                floor->pieceYaw[1] += 0x20;
            }
            if (floor->phaseFrame > 30) {
                floor->pieceVelocityY[0] += lbl_8053C1E8;
                floor->pieceYaw[0] -= 0x40;
                floor->piecePosition[0][0] += 1.0f;
            }
            if (floor->phaseFrame > 60) {
                floor->pieceVelocityY[2] += lbl_8053C1E8;
                floor->pieceYaw[2] -= 0x40;
            }
            if (floor->phaseFrame == 1) {
                Actor_PlaySound(floorActor, 0x30071, 0);
                SpawnParticleEffect(*(void**)&floor->mRoom, &floor->mPos, 1.0f, 0x49d, 2, 2, 0, 0, 1);
                SpawnParticleEffect(*(void**)&floor->mRoom, &floor->mPos, 1.0f, 0x49e, 2, 2, 0, 0, 1);
                fn_80134DE4(gGameContext, 1, 0);
            } else if (floor->phaseFrame == 30) {
                Actor_PlaySound(floorActor, 0x30071, 0);
                SpawnParticleEffect(*(void**)&floor->mRoom, &floor->mPos, 1.0f, 0x49b, 2, 2, 0, 0, 1);
                SpawnParticleEffect(*(void**)&floor->mRoom, &floor->mPos, 1.0f, 0x49c, 2, 2, 0, 0, 1);
                fn_80134DE4(gGameContext, 1, 0);
            } else if (floor->phaseFrame == 60) {
                Actor_PlaySound(floorActor, 0x30070, 0);
                SpawnParticleEffect(*(void**)&floor->mRoom, &floor->mPos, 1.0f, 0x49f, 2, 2, 0, 0, 1);
                SpawnParticleEffect(*(void**)&floor->mRoom, &floor->mPos, 1.0f, 0x4a0, 2, 2, 0, 0, 1);
                fn_80134DE4(gGameContext, 3, 0);
            }
            if (floor->phaseFrame == 70) {
                u32 completionFlag = floor->completionFlag;
                if (completionFlag != 0) {
                    setRoomSwitch(GetAreaManager(), completionFlag, 1, 0xff);
                    ((Actor*)floorActor)->v10(0xff, 0);
                }
            }
            if (floor->phaseFrame > 300) floor->field_11C = 0;
            floor->piecePosition[0][1] += floor->pieceVelocityY[0];
            floor->piecePosition[1][1] += floor->pieceVelocityY[1];
            floor->piecePosition[2][1] += floor->pieceVelocityY[2];
            break;
        }
        break;
    case TWEV_SINGLE_BURST:
        switch (floor->phase) {
        case TWEV_BREAKING: default: break;
        case TWEV_WAITING:
            if ((u8)((Actor*)floorActor)->v11()) {
                floor->phase = TWEV_BREAKING;
                SpawnParticleEffect(*(void**)&floor->mRoom, &floor->mPos, 1.0f, 0xd3, 2, 2, 0, 0, 1);
                SpawnParticleEffect(*(void**)&floor->mRoom, &floor->mPos, 1.0f, 0xd4, 2, 2, 0, 0, 1);
                fn_80134DE4(gGameContext, 1, 0);
                Actor_PlaySound(floorActor, 0x30001, 0);
            }
            break;
        }
        break;
    case TWEV_CONTINUOUS_EFFECT:
    default:
        break;
    }
}

extern "C" void* fn_80103F28(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        *(void**)this_ = lbl_8049CA40;
        char* p = (char*)this_;
        void* handle = *(void**)(p + 0x260);
        if (handle != 0) {
            ReleaseEmitter(handle);
        }
        __dt__5ActorFv(this_, 0);
        if (freeFlag > 0) {
            dtor_80084580(this_);
        }
    }
    return this_;
}

extern "C" s32 SpawnParticleEffect(void* a, void* b, f32 scale, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);
extern f32 lbl_8053C1D0;
extern f32 lbl_8053C1D8;
extern char lbl_80463BD0[];
extern "C" void fn_80103F9C(void* this_) {
    char* p = (char*)this_;
    *(s32*)(p + 0x230) = 0;
    *(s32*)(p + 0x234) = 0;
    *(s32*)(p + 0x260) = 0;
    *(u32*)(p + 0x234) = *(u32*)(p + 0x90) & 0xf;
    *(u32*)(p + 0x25c) = (*(u32*)(p + 0x90) >> 22) & 0x1f;
    switch (*(s32*)(p + 0x234)) {
    case 0: {
        f32 zero;
        *(s32*)(p + 0x288) = 0;
        zero = lbl_8053C1D0;
        *(s32*)(p + 0x264) = 0;
        *(s32*)(p + 0x268) = 0;
        *(s32*)(p + 0x26c) = 0;
        *(f32*)(p + 0x28c) = zero;
        *(f32*)(p + 0x290) = zero;
        *(f32*)(p + 0x294) = zero;
        *(f32*)(p + 0x238) = *(f32*)(p + 0xc);
        *(f32*)(p + 0x23c) = *(f32*)(p + 0x10);
        *(f32*)(p + 0x240) = *(f32*)(p + 0x14);
        *(f32*)(p + 0x244) = *(f32*)(p + 0xc);
        *(f32*)(p + 0x248) = *(f32*)(p + 0x10);
        *(f32*)(p + 0x24c) = *(f32*)(p + 0x14);
        *(f32*)(p + 0x250) = *(f32*)(p + 0xc);
        *(f32*)(p + 0x254) = *(f32*)(p + 0x10);
        *(f32*)(p + 0x258) = *(f32*)(p + 0x14);
        break;
    }
    case 2:
        *(s32*)(p + 0x260) = SpawnParticleEffect(*(void**)(p + 4), p + 0xc, lbl_8053C1D8, 0x496, 1, 0, 0, 0, 1);
        break;
    }
}

// Generate __sinit_TWEV_80103348_cpp to initialize the shared audio pools and register their destructors.
#include "Game/SinitPoolChain.h"
