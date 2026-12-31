#include "Game/RegionalOffsets.h"
#include "types.h"
#include "JSystem/JParticle/JPAEmitter.h"
// Generates __sinit_DGTL_80147B50_cpp to initialize the shared JAS pools and register their destructors.
#include "Game/SinitPoolChain.h"
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JMath/JMath.h"

struct DgtlEffMgr {
    u8 pad[0xc];
    JPAEmitterManager* mgr;
};

enum { DGTL_JOINT_NUM = 10, DGTL_HISTORY_NUM = 80, DGTL_HEALTH = 6 };

// DgtlObj::type, the low two bits of the spawn parameter. A Moldorm and its marker share their number in
// lbl_80539F58 (first pair) and lbl_80539F5C (second pair).
enum DgtlType {
    DGTL_TYPE_SECOND = 0,        // the Moldorm that appears once the first has 2 hits left
    DGTL_TYPE_FIRST = 1,
    DGTL_TYPE_FIRST_MARKER = 2,  // follows the first Moldorm's position in another room
    DGTL_TYPE_SECOND_MARKER = 3
};

// DgtlObj::state, as far as it's understood.
enum DgtlState {
    DGTL_STATE_FIND_MARKER = 0,
    DGTL_STATE_INTRO_START = 1,
    DGTL_STATE_INTRO = 2,
    DGTL_STATE_CRAWL = 3,
    DGTL_STATE_TOSSED = 4,       // thrown up after its marker was hit
    DGTL_STATE_FALLING = 5,
    DGTL_STATE_DYING = 6,
    DGTL_STATE_MARKER = 8
};

// Actor 'DGTL' (Degutail): Moldorm. Only its tail can be hurt, by the player of the tail's colour.
struct DgtlObj {
    /* 0x000 */ u8 pad[0x4];
    /* 0x004 */ s32 room;
    /* 0x008 */ u8 pad008[0x4];
    /* 0x00C */ Vec pos;
    /* 0x018 */ u8 pad018[0x3c - 0x18];
    /* 0x03C */ Vec velocity;
    /* 0x048 */ u8 pad048[0x60 - 0x48];
    /* 0x060 */ f32 hitBox[4];
    /* 0x070 */ u8 pad070[0x80 - 0x70];
    /* 0x080 */ f32 wallBox[4];
    /* 0x090 */ s32 type;            // DgtlType
    /* 0x094 */ u16 markerHit;       // set on a marker when it is hit
    /* 0x096 */ u8 pad096[0x2];
    /* 0x098 */ s32 direction;       // angle in eighths of a turn
    /* 0x09C */ u8 pad09C[0xb0 - 0x9c];
    /* 0x0B0 */ u32 hitFlags;
    /* 0x0B4 */ u8 pad0B4[0xbc - 0xb4];
    /* 0x0BC */ s32 field_0BC;
    /* 0x0C0 */ u8 pad0C0[0xd8 - 0xc0];
    /* 0x0D8 */ s32 hitTimer;
    /* 0x0DC */ s32 hitDuration;
    /* 0x0E0 */ u8 pad0E0[0x108 - 0xe0];
    /* 0x108 */ s32 actorHealth;     // Actor's own health: set to 10000 every frame, so less means it was just hurt
    /* 0x10C */ u8 pad10C[0x196 - 0x10c];
    /* 0x196 */ u8 field_196;
    /* 0x197 */ u8 pad197[0x230 - 0x197];
    /* 0x230 */ s32 state;           // DgtlState
    // Counted down to 0 every frame.
    /* 0x234 */ s32 headAnimTimer;
    /* 0x238 */ s32 timer238;
    /* 0x23C */ s32 turnTimer;       // until the next random turn
    /* 0x240 */ s32 timer240;
    /* 0x244 */ s32 bodyAnimTimer;
    /* 0x248 */ s32 stateTimer;
    /* 0x24C */ s32 tailFlickerTimer;
    /* 0x250 */ s32 tailChangeTimer; // the tail flickers through the colours until this ends
    /* 0x254 */ s32 tailColorTimer;  // until the tail changes colour again
    /* 0x258 */ s32 headAnimFrame;
    /* 0x25C */ s32 bodyAnimFrame;
    /* 0x260 */ s32 field_260;       // phase of the wriggle; while dying, the joint that bursts next
    /* 0x264 */ s32 field_264;
    /* 0x268 */ s32 field_268;
    /* 0x26C */ s32 introTimer;
    /* 0x270 */ s32 blockedCount;
    /* 0x274 */ s32 health;
    /* 0x278 */ s32 tailColor;       // 0-3: the player who can hurt it
    /* 0x27C */ s32 prevTailColor;
    /* 0x280 */ s32 targetPlayer;
    /* 0x284 */ u16 angle;
    /* 0x286 */ u16 targetAngle;
    /* 0x288 */ f32 accelRate;
    /* 0x28C */ f32 accelMax;
    /* 0x290 */ f32 speed;
    /* 0x294 */ f32 effectAlpha;
    /* 0x298 */ s32 bounceDirection;     // direction after the last bounce off a wall
    /* 0x29C */ s32 prevBounceDirection;
    /* 0x2A0 */ Vec targetVelocity;
    /* 0x2AC */ u16 headAngle;
    /* 0x2AE */ u16 angles[9];       // angles[i] is joints[i + 1]'s
    /* 0x2C0 */ Vec joints[DGTL_JOINT_NUM]; // 0 is the head, 7 the tail
    // Where the head was in the last frames, newest first; the joints follow it.
    /* 0x338 */ u16 historyAngles[DGTL_HISTORY_NUM];
    /* 0x3D8 */ Vec history[DGTL_HISTORY_NUM];
    /* 0x798 */ JPABaseEmitter* bodyEff[10];
    /* 0x7C0 */ JPABaseEmitter* eff[2];
};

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

typedef f32 TWEVMtx[3][4];

static inline f32 dgtlSin(f32 x) { return sin(x); }
static inline f32 dgtlCos(f32 x) { return cos(x); }
static inline void fn_80147B50_rotMtx(TWEVMtx m, const f32 ax, const f32 ay, const f32 az, const f32 s) {
    f32 cx;
    f32 sx = dgtlSin(ax);
    f32 sy = dgtlSin(ay);
    f32 sz = dgtlSin(az);
    cx = dgtlCos(ax);
    f32 cy = dgtlCos(ay);
    f32 cz = dgtlCos(az);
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

extern "C" char __vt__4DGTL[];
extern "C" void ReleaseEmitter(void* handle);
extern "C" void __dt__5ActorFv(void* this_, s32 p);
extern "C" void __dl__FPv(void* p);
extern s32 lbl_80539F58;
extern s32 lbl_80539F5C;
extern "C" void* GetParticleSystem(void);
extern "C" void forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(void* mgr, void* emitter);
extern "C" void* SpawnParticleEffect(s32 room, void* pos, s32 id, s32 a, s32 b, s32 c, s32 d, s32 e, f32 scale);
extern "C" void Actor_PlaySound(void* this_, s32 id, s32 flag);
extern "C" u16 gDgtlTailColorEffects[][2];
extern "C" const f32 lbl_8053D0B4;
extern "C" const f32 lbl_8053D110;
extern "C" const f32 lbl_8053D114;
extern "C" u8* gGameContext;
extern "C" const f32 lbl_8053D0B0;
extern "C" const f32 lbl_8053D0F8;
extern "C" const f32 lbl_8053D108;
extern "C" const f32 lbl_8053D10C;
extern "C" s32 Actor_FindOverlappingPlayer(void* a, f32* b, u32* c, u32 e, s32 d);
extern "C" s32 ResolveLinkedPlayerIndex(s32 a);
extern "C" u8 fn_801F2FAC(void* a);
extern "C" void* GetActorPool(void);
extern "C" void* ActorPool_GetByHandle(void* mgr, s32 idx);
extern "C" s32 Actor_CreateByID(void* mgr, u32 id, s32 room, void* pos, s32 a, s32 b, s32 c);
extern "C" void fn_80134DE4(u8* a, s32 b, s32 c);
extern "C" u32 Archive10_GetResource(u32 tag, void* name);
extern "C" void Actor_DrawTexture(void* this_, u32 id, void* param, s32 n, f32 a, f32 b, f32 c);
extern "C" void Actor_DrawSobSprite(void* this_, void* name, s32 id, f32 a, f32 b, s32 c, s32 d, s32 e, s32 f);
extern "C" char lbl_80465D30[];
extern "C" void* lbl_8049F698[];
extern "C" u8 lbl_80539F60[4];
extern "C" s32 lbl_8053AB34;
extern "C" const f32 lbl_8053D0B8;
extern "C" const f32 lbl_8053D0BC;
extern "C" void fn_80147B50(void* this_) {
    char* p = (char*)this_;
    TWEVParam param;
    TWEVMtx mtx;
    s32 i;
    u32 mode;
    f32 zero=0.0f;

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
    mtx[0][3] = 0.0f;
    mtx[1][3] = 0.0f;
    mtx[2][3] = 0.0f;
    param.d[1] = 1;

    mode = *(u32*)(p + 0x90);
    if (mode == 2 || mode == 3) {
        if (lbl_8053AB34 == 1) {
            Actor_DrawSobSprite(this_, lbl_80465D30, 0x176, lbl_8053D0B4, lbl_8053D0B4, 0, -1, 1, 0);
        }
    } else {
        f32 x0 = *(f32*)(p + 0xc);
        f32 y0 = *(f32*)(p + 0x10);
        f32 z0 = *(f32*)(p + 0x14);
        *(f32*)(p + 0xc) = *(f32*)(p + 0x314);
        *(f32*)(p + 0x10) = *(f32*)(p + 0x318);
        *(f32*)(p + 0x14) = *(f32*)(p + 0x31c);
        f32 ang = (f32)*(u16*)(p + 0x2ba) / lbl_8053D0B8;
        fn_80147B50_rotMtx(mtx, zero, ang, zero, 1.0f);
        param.c = mtx;
        u32 id = Archive10_GetResource(0x44454754, lbl_8049F698[8 + *(s32*)(p + 0x278)]);
        Actor_DrawTexture(this_, id, &param, -1, 0.0f, 0.0f, 0.0f);

        char* pa = p + 0x30;
        char* pb = p + 8;
        for (s32 r24 = 4; r24 >= 0; r24--, pa -= 12, pb -= 2) {
            param.d[1] = 6 - r24;
            *(f32*)(p + 0xc) = *(f32*)(pa + 0x2cc);
            *(f32*)(p + 0x10) = *(f32*)(pa + 0x2d0);
            *(f32*)(p + 0x14) = *(f32*)(pa + 0x2d4);
            mtx[0][3] = 0.0f;
            mtx[1][3] = 0.0f;
            mtx[2][3] = 0.0f;
            f32 a2 = (f32)*(u16*)(pb + 0x2ae) / lbl_8053D0B8;
            f32 sc = lbl_8053D0B4 - lbl_8053D0BC * (f32)r24;
            fn_80147B50_rotMtx(mtx, zero, a2, zero, sc);
            param.c = mtx;
            id = Archive10_GetResource(0x44454754, lbl_8049F698[3 + *(s32*)(p + 0x25c)]);
            Actor_DrawTexture(this_, id, &param, -1, 0.0f, 0.0f, 0.0f);
        }

        *(f32*)(p + 0xc) = x0;
        *(f32*)(p + 0x10) = y0;
        *(f32*)(p + 0x14) = z0;
        param.d[1] = 7;
        mtx[0][3] = 0.0f;
        mtx[1][3] = 0.0f;
        mtx[2][3] = 0.0f;
        f32 ang2 = (f32)*(u16*)(p + 0x284) / lbl_8053D0B8;
        fn_80147B50_rotMtx(mtx, zero, ang2, zero, 1.0f);
        param.c = mtx;
        id = Archive10_GetResource(0x44454754, lbl_8049F698[lbl_80539F60[*(s32*)(p + 0x258)]]);
        Actor_DrawTexture(this_, id, &param, -1, 0.0f, 0.0f, 0.0f);
    }
}

extern "C" s32 fn_80149AEC(char* p);
extern "C" s32 Dgtl_UpdateTailChange(char* this_);
extern "C" void Dgtl_UpdateJoints(char* p, s32 mode);
extern "C" void UpdateEmitterPosition(void*, void*, s32, s32, s32);
extern "C" void fn_802D7440(void* p, s32 x);
extern "C" void* GetAreaManager(void);
extern "C" u8 fn_80237948(s32 a, void* b);
extern "C" void fn_801EF510(void* this_);
extern "C" void Actor_HitOverlappingPlayers(void* a, s32 b, s32 c, s32 d);
extern "C" s32 fn_801F3D94(void* a, s32 b);
extern "C" u8 Actor_ResolveTerrainCollision(void* a, s32 b, s32 c);
extern "C" s32 Game_CountActivePlayers(void*);
extern "C" void ApproachClamped(f32* p, f32 a, f32 b, f32 c);
extern "C" void fn_801F714C(void* p, s32 a, s32 b, s32 c);
extern "C" s32 ActorPool_ListOfTypeInRoom(void*, u32, s32, void*, s32);
extern "C" s32 fn_801F68E0(void*);
extern "C" void fn_801F6884(void*);
extern "C" void fn_8022ADE4(void);
extern "C" void fn_8022ADCC(void);
extern "C" void Sound_StartBgm(void*, s32, s32, s32);
extern "C" void Actor_FindNearestPlayer(void* unused, s32 idx, u16* angOut, s32* quadOut, f32* distOut, s32* idxOut, s32 sel, s32 mode);
extern "C" void* GetPlayerPosition(s32 i);
extern "C" u8 Actor_SweepTerrainCollision(void* a, u32 id, void* f0C, void* f18, void* p80, f32* out1, f32* out2, u32 c);
extern "C" u8 Player_IsEnabled(s32);
extern "C" u8 IsPlayerLinked(s32);
extern "C" s32 GetPlayerRoom(s32);
extern "C" u8 Players_GetField_0x454(s32);
extern "C" u8 Player_IsGrabbed(s32);
extern "C" s32 fn_801A4F5C(s32, f32*, f32*);
extern "C" s32 Actor_Spawn(void* mgr, u32 tag, u32 id, f32* pos, s32 n);
extern "C" u8* gGraphicsMgr;
extern "C" void* gSoundMgr;
extern "C" s32 lbl_8049F678[];
extern s32 lbl_8053AB30;
extern s32 lbl_8053AB38;
extern "C" const f32 lbl_8053D0D0;
extern "C" const f32 lbl_8053D0D4;
extern "C" const f32 lbl_8053D0D8;
extern "C" const f32 lbl_8053D0DC;
extern "C" const f32 lbl_8053D0E0;
extern "C" const f32 lbl_8053D0E4;
extern "C" const f32 lbl_8053D0E8;
extern "C" const f32 lbl_8053D0EC;
extern "C" const f32 lbl_8053D0F0;
extern "C" const f32 lbl_8053D0F4;
extern "C" const f32 lbl_8053D0FC;
extern "C" const f32 lbl_8053D100;
extern "C" const f32 lbl_8053D104;

struct DgtlBox {
    JGeometry::TVec2f i;
    JGeometry::TVec2f f;
};

static inline f32 dgtlRandom() {
    u8* g = gGameContext;
    *(u32*)(g + GAME_RNG_SEED) = *(u32*)(g + GAME_RNG_SEED) * 0x19660d + 0x3c6ef35f;
    u32 bits = (*(u32*)(g + GAME_RNG_SEED) >> 9) | 0x3f800000;
    return *(f32*)&bits - lbl_8053D0B4;
}

static inline s32 dgtlIndexFromAngle(u16 angle) {
    s32 index = 0;
    if (angle > 0xf000 || angle <= 0x1000) index = 0;
    if (angle > 0x1000 && angle <= 0x3000) index = 1;
    if (angle > 0x3000 && angle <= 0x5000) index = 2;
    if (angle > 0x5000 && angle <= 0x7000) index = 3;
    if (angle > 0x7000 && angle <= 0x9000) index = 4;
    if (angle > 0x9000 && angle <= 0xb000) index = 5;
    if (angle > 0xb000 && angle <= 0xd000) index = 6;
    if (angle > 0xd000 && angle <= 0xf000) index = 7;
    return index;
}

extern "C" void fn_8014821C(char* this_) {
    char* list0[1024];
    char* list1[1024];
    JGeometry::TVec3f pos;
    JGeometry::TVec3f vel = *(JGeometry::TVec3f*)(this_ + 0x3c);
    DgtlBox rect = *(DgtlBox*)(this_ + 0x60);
    DgtlBox box;
    JGeometry::TVec2f ofs;
    JGeometry::TVec2f center;
    s32 who;
    u16 ang;
    DgtlObj* obj = (DgtlObj*)this_;
    char* q;
    char* a;
    s32 i;
    s32 n;
    s32 id;
    s32 type;
    s32 idx;

    ofs.set(*(f32*)(this_ + 0xc), *(f32*)(this_ + 0x10));
    *(s32*)(this_ + 0x108) = 0x2710;

    if (*(s32*)(this_ + 0x234) > 0) *(s32*)(this_ + 0x234) -= 1;
    if (*(s32*)(this_ + 0x238) > 0) *(s32*)(this_ + 0x238) -= 1;
    if (*(s32*)(this_ + 0x23c) > 0) *(s32*)(this_ + 0x23c) -= 1;
    if (*(s32*)(this_ + 0x240) > 0) *(s32*)(this_ + 0x240) -= 1;
    if (*(s32*)(this_ + 0x244) > 0) *(s32*)(this_ + 0x244) -= 1;
    if (*(s32*)(this_ + 0x248) > 0) *(s32*)(this_ + 0x248) -= 1;
    if (*(s32*)(this_ + 0x24c) > 0) *(s32*)(this_ + 0x24c) -= 1;
    if (*(s32*)(this_ + 0x250) > 0) *(s32*)(this_ + 0x250) -= 1;
    if (*(s32*)(this_ + 0x254) > 0) *(s32*)(this_ + 0x254) -= 1;

    if (*(s32*)(this_ + 0x90) == 1 || *(s32*)(this_ + 0x90) == 0) {
        if (*(s32*)(this_ + 0x254) == 1) {
            *(s32*)(this_ + 0x240) = 300;
            *(s32*)(this_ + 0x250) = 300;
            i = 0;
            q = this_;
            do {
                if (*(JPABaseEmitter**)(q + 0x7c0) != 0) {
                    DgtlEffMgr* m = (DgtlEffMgr*)GetParticleSystem();
                    m->mgr->forceDeleteEmitter(*(JPABaseEmitter**)(q + 0x7c0));
                    *(JPABaseEmitter**)(q + 0x7c0) = 0;
                }
                i++;
                q += 4;
            } while (i < 2);
        }
        Dgtl_UpdateTailChange(this_);
        *(f32*)(this_ + 0x60) = lbl_8053D0D0;
        *(f32*)(this_ + 0x64) = lbl_8053D0D0;
        *(f32*)(this_ + 0x68) = lbl_8053D0D4;
        *(f32*)(this_ + 0x6c) = lbl_8053D0D4;
        for (i = 0; i < 4; i++) {
            s32 player = Actor_FindOverlappingPlayer(this_, 0, 0, 0, i);
            if (player >= 0) {
                rect.i.add(ofs);
                rect.f.add(ofs);
                center.x = 0.5f * (rect.i.x - rect.f.x) + rect.f.x;
                center.y = 0.5f * (rect.i.y - rect.f.y) + rect.f.y;
                if (fn_80237948(player, &center)) {
                    SpawnParticleEffect(*(s32*)(this_ + 4), this_ + 0xc, 0x117, 0, 1, 0, 0, 1, lbl_8053D0B4);
                    SpawnParticleEffect(*(s32*)(this_ + 4), this_ + 0xc, 0x118, 0, 1, 0, 0, 1, lbl_8053D0B4);
                    Actor_PlaySound(this_, 0x400d1, 0);
                }
            }
        }
        fn_801EF510(this_);
        if (*(s32*)(this_ + 0x274) > 0) {
            Actor_HitOverlappingPlayers(this_, *(s32*)(this_ + 0x114), -1, 2);
        }
        if (fn_801F3D94(this_, 0) != 0) {
            *(s32*)(this_ + 0x25c) = 4;
            if (Game_CountActivePlayers(gGameContext) > 1) {
                *(s32*)(this_ + 0x270) += 1;
                if (*(s32*)(this_ + 0x270) == 0x14) {
                    i = 0;
                    while (*(s32*)(this_ + 0x280) == *(s32*)(this_ + 0x278) && i < 100) {
                        f32 r;
                        n = Game_CountActivePlayers(gGameContext);
                        i++;
                        r = dgtlRandom();
                        *(s32*)(this_ + 0x280) = (s32)(r * (f32)n);
                        *(s32*)(this_ + 0x280) &= 3;
                    }
                    *(s32*)(this_ + 0x270) = 0x15;
                }
            }
            for (i = 1; i <= 7; i++) {
                ApproachClamped(&obj->joints[i].x, *(f32*)(this_ + 0xc), lbl_8053D0B4, lbl_8053D0DC);
                ApproachClamped(&obj->joints[i].y, *(f32*)(this_ + 0x10), lbl_8053D0B4, lbl_8053D0DC);
            }
            *(s32*)(this_ + 0x23c) = 0;
            *(s32*)(this_ + 0x238) = 0;
            *(s32*)(this_ + 0x240) = 300;
            *(s32*)(this_ + 0x250) = 300;
            for (i = 0; i < 2; i++) {
                UpdateEmitterPosition(((DgtlObj*)this_)->eff[i], this_ + 0x314, 0, 0, 1);
            }
            *(u16*)(this_ + 0x284) += 0x1000;
            *(s32*)(this_ + 0x98) = dgtlIndexFromAngle(*(u16*)(this_ + 0x284));
            *(u16*)(this_ + 0x286) = *(u16*)(this_ + 0x284);
            Actor_ResolveTerrainCollision(this_, 0, 0);
            return;
        }
    }

    switch (*(s32*)(this_ + 0x230)) {
    case 0:
        id = lbl_8053AB38;
        n = ActorPool_ListOfTypeInRoom(GetActorPool(), 0x4447544c, id, list0, -1);
        for (i = 0; i < n; i++) {
            char* e = list0[i];
            if (e != 0) {
                char* d = e;
                if (d != 0) {
                    s32 eid = *(s32*)(d + 0x198);
                    if (lbl_80539F58 != eid && *(u32*)(d + 0x90) == 3) {
                        lbl_80539F5C = eid;
                    }
                }
            }
        }
        *(s32*)(this_ + 0x230) = 3;
        break;
    case 1:
        if (fn_801F68E0(GetActorPool()) == 0) break;
        fn_8022ADE4();
        lbl_8053AB34 = 1;
        *(s32*)(this_ + 0x26c) = 0;
        id = lbl_8053AB38;
        n = ActorPool_ListOfTypeInRoom(GetActorPool(), 0x4447544c, id, list1, -1);
        for (i = 0; i < n; i++) {
            char* e = list1[i];
            if (e != 0) {
                char* d = e;
                if (d != 0 && *(u32*)(d + 0x90) == 2) {
                    lbl_80539F58 = *(s32*)(d + 0x198);
                }
            }
        }
        *(s32*)(this_ + 0x230) = 2;
    case 2:
        a = *(char**)(gGraphicsMgr + 0x24);
        if (*(u8*)(a + 0x7f5) == 0) {
            *(u8*)(a + 0x7f4) = 1;
            *(s32*)(a + 0x7f8) = 4;
            *(f32*)(a + 0x7fc) = *(f32*)(this_ + 0xc);
            *(f32*)(a + 0x800) = *(f32*)(this_ + 0x10);
            *(f32*)(a + 0x804) = *(f32*)(this_ + 0x14);
            *(u8*)(a + 0x7f6) = 0;
        }
        a = *(char**)(gGraphicsMgr + 0x30);
        if (*(u8*)(a + 0x284) == 0) {
            *(u8*)(a + 0x284) = 1;
            *(f32*)(a + 0x28c) = lbl_8053D0E0;
        }
        if (*(s32*)(this_ + 0x26c) > 300) {
            *(s32*)(this_ + 0x26c) = 0;
            fn_801F6884(GetActorPool());
            Sound_StartBgm(gSoundMgr, 0x1000004, 0, 0);
            *(s32*)(this_ + 0x230) = 3;
        }
        *(s32*)(this_ + 0x26c) += 1;
        if (*(s32*)(this_ + 0x26c) < 0x32) break;
    case 3:
        ApproachClamped((f32*)(this_ + 0x294), lbl_8053D0E4, lbl_8053D0D8, lbl_8053D0DC);
        if (*(s32*)(this_ + 0x244) == 0) {
            *(s32*)(this_ + 0x244) = 9;
            *(s32*)(this_ + 0x25c) += 1;
            *(s32*)(this_ + 0x25c) &= 3;
        }
        Actor_PlaySound(this_, 0x4004d, 0);
        if (*(s32*)(this_ + 0x234) == 0) {
            *(s32*)(this_ + 0x234) = 9;
            *(s32*)(this_ + 0x258) += 1;
            if (*(s32*)(this_ + 0x258) > 3) {
                *(s32*)(this_ + 0x258) = 0;
            }
        }
        if (fn_80149AEC(this_) == 1) break;
        *(f32*)(this_ + 0x60) = lbl_8053D0D0;
        *(f32*)(this_ + 0x64) = lbl_8053D0D0;
        *(f32*)(this_ + 0x68) = lbl_8053D0D4;
        *(f32*)(this_ + 0x6c) = lbl_8053D0D4;
        *(u32*)(this_ + 0xb0) = 0x08040004;
        n = *(u16*)(this_ + 0x286) + 0x500 - (s32)(lbl_8053D0E8 * JMath::sincosTable_.sinShort(*(s32*)(this_ + 0x260)));
        *(s32*)(this_ + 0x260) += 0x500;
        fn_801F714C(this_ + 0x284, n, 1, 0x200);
        *(f32*)(this_ + 0x2a0) = *(f32*)(this_ + 0x290) * JMath::sincosTable_.sinShort(*(u16*)(this_ + 0x284));
        *(f32*)(this_ + 0x2a4) = *(f32*)(this_ + 0x290) * JMath::sincosTable_.cosShort(*(u16*)(this_ + 0x284));
        *(s32*)(this_ + 0x98) = dgtlIndexFromAngle(*(u16*)(this_ + 0x284));
        ApproachClamped((f32*)(this_ + 0x3c), *(f32*)(this_ + 0x2a0), *(f32*)(this_ + 0x288), *(f32*)(this_ + 0x28c));
        ApproachClamped((f32*)(this_ + 0x40), *(f32*)(this_ + 0x2a4), *(f32*)(this_ + 0x288), *(f32*)(this_ + 0x28c));
        ((JGeometry::TVec3f*)(this_ + 0xc))->add(*(JGeometry::TVec3f*)(this_ + 0x3c));
        if (Actor_ResolveTerrainCollision(this_, 0, 0)) {
            *(u16*)(this_ + 0x284) += 0x8000;
            *(s32*)(this_ + 0x98) = dgtlIndexFromAngle(*(u16*)(this_ + 0x284));
            if (*(s32*)(this_ + 0x29c) == *(s32*)(this_ + 0x98)) {
                if (*(u32*)(this_ + 0x90) == 0) {
                    *(u16*)(this_ + 0x284) += 0x4000;
                } else {
                    *(u16*)(this_ + 0x284) -= 0x4000;
                }
                *(s32*)(this_ + 0x98) = dgtlIndexFromAngle(*(u16*)(this_ + 0x284));
            }
            *(u16*)(this_ + 0x286) = *(u16*)(this_ + 0x284);
            *(f32*)(this_ + 0x2a0) = *(f32*)(this_ + 0x290) * JMath::sincosTable_.sinShort(*(u16*)(this_ + 0x284));
            *(f32*)(this_ + 0x2a4) = *(f32*)(this_ + 0x290) * JMath::sincosTable_.cosShort(*(u16*)(this_ + 0x284));
            *(f32*)(this_ + 0x3c) = *(f32*)(this_ + 0x2a0);
            *(f32*)(this_ + 0x40) = *(f32*)(this_ + 0x2a4);
            *(f32*)(this_ + 0x44) = *(f32*)(this_ + 0x2a8);
            *(s32*)(this_ + 0x29c) = *(s32*)(this_ + 0x298);
            *(s32*)(this_ + 0x298) = *(s32*)(this_ + 0x98);
            *(s32*)(this_ + 0x260) = 0;
            Actor_PlaySound(this_, 0x4000b, 0);
        } else {
            ang = 0;
            who = -1;
            Actor_FindNearestPlayer(this_, *(s32*)(this_ + 0x198), &ang, &who, 0, 0, *(s32*)(this_ + 0x280), 2);
            if (who >= 0 && *(s32*)(this_ + 0x280) >= 0 && *(s32*)(this_ + 0x280) < 4 &&
                !Actor_SweepTerrainCollision(this_, *(s32*)(this_ + 4), this_ + 0xc, GetPlayerPosition(*(s32*)(this_ + 0x280)), this_ + 0x80, 0, 0, 0)) {
                *(u16*)(this_ + 0x286) = ang;
            } else if (*(s32*)(this_ + 0x23c) == 0) {
                if (Game_CountActivePlayers(gGameContext) > 1) {
                    s32 rm;
                    s32 k;
                    for (k = 0; k < 4; k++) {
                        if (k == *(s32*)(this_ + 0x280)) continue;
                        if (!Player_IsEnabled(k)) continue;
                        if (IsPlayerLinked(k)) continue;
                        rm = *(s32*)(this_ + 4);
                        if (rm != GetPlayerRoom(k)) continue;
                        if (Players_GetField_0x454(k)) continue;
                        if (Player_IsGrabbed(k)) continue;
                        *(s32*)(this_ + 0x280) = k;
                        break;
                    }
                }
                *(s32*)(this_ + 0x23c) = (s32)(lbl_8053D0EC * dgtlRandom() + lbl_8053D0EC);
                *(u16*)(this_ + 0x286) += (s32)(lbl_8053D0F0 - lbl_8053D0F4 * dgtlRandom());
            }
        }
        {
            DgtlBox* src;
            char* base;
            s32 room = *(s32*)(this_ + 4);
            base = (char*)GetAreaManager();
            if (room < 8) {
                src = (DgtlBox*)(base + 0xcc);
            } else {
                src = (DgtlBox*)(base + 0xdc);
            }
            box = *src;
        }
        pos.x = *(f32*)(this_ + 0xc);
        pos.y = *(f32*)(this_ + 0x10);
        pos.z = *(f32*)(this_ + 0x14);
        pos.x -= box.i.x;
        pos.y -= box.i.y;
        if (*(s32*)(this_ + 0x90) == 1) {
            id = lbl_80539F58;
            if (id >= 0) {
                a = (char*)ActorPool_GetByHandle(GetActorPool(), id);
                if (a) {
                    *(JGeometry::TVec3f*)(a + 0xc) = pos;
                    if (*(u16*)(a + 0x94) != 0) {
                        *(s32*)(this_ + 0x230) = 4;
                    }
                }
            }
        }
        if (*(s32*)(this_ + 0x90) == 0) {
            id = lbl_80539F5C;
            if (id >= 0) {
                a = (char*)ActorPool_GetByHandle(GetActorPool(), id);
                if (a) {
                    *(JGeometry::TVec3f*)(a + 0xc) = pos;
                    if (*(u16*)(a + 0x94) != 0) {
                        *(s32*)(this_ + 0x230) = 4;
                    }
                }
            }
        }
        Dgtl_UpdateJoints(this_, 0);
        break;
    case 4:
        *(f32*)(this_ + 0x2a8) = lbl_8053D0B0;
        *(f32*)(this_ + 0x2a4) = lbl_8053D0B0;
        *(f32*)(this_ + 0x2a0) = lbl_8053D0B0;
        *(f32*)(this_ + 0x44) = lbl_8053D0B0;
        *(f32*)(this_ + 0x40) = lbl_8053D0B0;
        *(f32*)(this_ + 0x3c) = lbl_8053D0B0;
        *(f32*)(this_ + 0x44) = lbl_8053D0DC;
        ((JGeometry::TVec3f*)(this_ + 0xc))->add(*(JGeometry::TVec3f*)(this_ + 0x3c));
        *(s32*)(this_ + 0x248) = 200;
        *(s32*)(this_ + 0x230) = 5;
        break;
    case 5:
        if (*(f32*)(this_ + 0x14) <= 0.0f) {
            *(f32*)(this_ + 0x14) = 0.0f;
            *(f32*)(this_ + 0x44) = 0.0f;
            if (fn_80149AEC(this_) == 1) return;
        } else {
            *(f32*)(this_ + 0x44) = *(f32*)(this_ + 0x44) - lbl_8053D0B4;
        }
        ((JGeometry::TVec3f*)(this_ + 0xc))->add(*(JGeometry::TVec3f*)(this_ + 0x3c));
        ApproachClamped((f32*)(this_ + 0x294), lbl_8053D0B0, lbl_8053D0D8, lbl_8053D0DC);
        Dgtl_UpdateJoints(this_, 1);
        if (*(s32*)(this_ + 0x248) != 0) break;
        if (*(s32*)(this_ + 0x90) == 1) {
            id = lbl_80539F58;
            if (id >= 0) {
                a = (char*)ActorPool_GetByHandle(GetActorPool(), id);
                if (a) {
                    *(s32*)(a + 0x248) = 100;
                    *(u16*)(a + 0x94) = 0;
                }
            }
        }
        if (*(s32*)(this_ + 0x90) == 0) {
            id = lbl_80539F5C;
            if (id >= 0) {
                a = (char*)ActorPool_GetByHandle(GetActorPool(), id);
                if (a) {
                    *(s32*)(a + 0x248) = 100;
                    *(u16*)(a + 0x94) = 0;
                }
            }
        }
        *(s32*)(this_ + 0x230) = 3;
        break;
    case 6:
        if (*(s32*)(this_ + 0x23c) == 0) {
            *(s32*)(this_ + 0x238) = 0;
            *(s32*)(this_ + 0x260) = 8;
            *(s32*)(this_ + 0x230) = 7;
            break;
        }
        if (*(s32*)(this_ + 0x238) != 0) break;
        (Vec&)pos = obj->joints[*(s32*)(this_ + 0x264)];
        {
            f32 t = 16.0f * dgtlRandom();
            pos.x += 8.0f - t;
            t = 16.0f * dgtlRandom();
            pos.y += 8.0f - t;
        }
        SpawnParticleEffect(*(s32*)(this_ + 4), &pos, 0x68, 2, 0, 0, 0, 1, lbl_8053D0B4);
        SpawnParticleEffect(*(s32*)(this_ + 4), &pos, 0x69, 2, 0, 0, 0, 1, lbl_8053D0B4);
        Actor_PlaySound(this_, 0x30001, 0);
        if (*(s32*)(this_ + 0x260) == 0) {
            *(s32*)(this_ + 0x264) += 1;
            if (*(s32*)(this_ + 0x264) >= 7) {
                *(s32*)(this_ + 0x260) = 1;
            }
        } else {
            *(s32*)(this_ + 0x264) -= 1;
            if (*(s32*)(this_ + 0x264) <= 0) {
                *(s32*)(this_ + 0x260) = 0;
            }
        }
        *(s32*)(this_ + 0x238) = 8;
        break;
    case 7:
        if (*(s32*)(this_ + 0x238) != 0) break;
        *(s32*)(this_ + 0x238) = 0x14;
        *(s32*)(this_ + 0x260) -= 1;
        (Vec&)pos = obj->joints[*(s32*)(this_ + 0x260)];
        switch (*(s32*)(this_ + 0x260)) {
        case 7:
            SpawnParticleEffect(*(s32*)(this_ + 4), &pos, 0x119, 0, 1, 0, 0, 1, lbl_8053D100);
            SpawnParticleEffect(*(s32*)(this_ + 4), &pos, 0x11a, 0, 1, 0, 0, 1, lbl_8053D100);
            SpawnParticleEffect(*(s32*)(this_ + 4), &pos, 0x11b, 0, 1, 0, 0, 1, lbl_8053D100);
            type = 10;
            Actor_PlaySound(this_, 0x40004, 0);
            break;
        default:
            type = 6 - *(s32*)(this_ + 0x260);
            SpawnParticleEffect(*(s32*)(this_ + 4), &pos, 0x119, 0, type, 0, 0, 1, lbl_8053D0B4 - lbl_8053D0BC * (f32)*(s32*)(this_ + 0x260));
            SpawnParticleEffect(*(s32*)(this_ + 4), &pos, 0x11a, 0, type, 0, 0, 1, lbl_8053D0B4 - lbl_8053D0BC * (f32)*(s32*)(this_ + 0x260));
            SpawnParticleEffect(*(s32*)(this_ + 4), &pos, 0x11b, 0, type, 0, 0, 1, lbl_8053D0B4 - lbl_8053D0BC * (f32)*(s32*)(this_ + 0x260));
            type = 5;
            Actor_PlaySound(this_, 0x40004, 0);
            break;
        case 0:
            SpawnParticleEffect(*(s32*)(this_ + 4), &pos, 0x119, 0, 7, 0, 0, 1, lbl_8053D0B4);
            SpawnParticleEffect(*(s32*)(this_ + 4), &pos, 0x11a, 0, 7, 0, 0, 1, lbl_8053D0B4);
            SpawnParticleEffect(*(s32*)(this_ + 4), &pos, 0x11b, 0, 7, 0, 0, 1, lbl_8053D0B4);
            for (i = 0; i < (s32)(lbl_8053D104 * dgtlRandom()) + 1; i++) {
                pos.x = *(f32*)(this_ + 0xc);
                pos.y = *(f32*)(this_ + 0x10);
                pos.z = *(f32*)(this_ + 0x14);
                pos.x += lbl_8053D0F8 - lbl_8053D0FC * dgtlRandom();
                pos.y += lbl_8053D0F8 - lbl_8053D0FC * dgtlRandom();
                Actor_CreateByID(GetActorPool(), 0x48415254, *(s32*)(this_ + 4), &pos, 0, -1, -1);
            }
            fn_80134DE4(gGameContext, 2, 0);
            if (--lbl_8053AB30 == 0) {
                fn_802D7440(GetAreaManager(), 1);
                fn_8022ADCC();
            }
            *(u8*)(this_ + 0x11c) = 0;
            type = 0x1e;
            Actor_PlaySound(this_, 0x40006, 0);
            break;
        }
        Actor_CreateByID(GetActorPool(), 0x474f4c44, *(s32*)(this_ + 4), &obj->joints[*(s32*)(this_ + 0x260)], type, -1, -1);
        idx = *(s32*)(this_ + 0x260);
        n = lbl_8049F678[idx];
        if (n != -1) {
            u32 kind = n;
            if (lbl_8053AB30 != 0 && kind == 4) {
                kind = 3;
            }
            Actor_Spawn(GetActorPool(), 0x52555059, *(s32*)(this_ + 4), &obj->joints[idx].x, kind);
        }
        obj->joints[*(s32*)(this_ + 0x260)] = *(Vec*)(this_ + 0xc);
        break;
    case 8:
        if (*(s32*)(this_ + 0x248) != 0) break;
        *(u32*)(this_ + 0xb0) = 0x300;
        rect.i.add(ofs);
        rect.f.add(ofs);
        if (fn_801A4F5C(*(s32*)(this_ + 0x198), &rect.i.x, &ofs.x) != 0) {
            *(u16*)(this_ + 0x94) = 1;
        }
        *(u32*)(this_ + 0xb0) = 0;
        if (*(s32*)(this_ + 0x90) == 2 && lbl_80539F58 < 0) {
            if (Game_CountActivePlayers(gGameContext) > 1) {
                Actor_CreateByID(GetActorPool(), 0x474f4c44, *(s32*)(this_ + 4), this_ + 0xc, 0x1e, -1, -1);
                Actor_CreateByID(GetActorPool(), 0x52555059, *(s32*)(this_ + 4), this_ + 0xc, 5, -1, -1);
            }
            *(u8*)(this_ + 0x11c) = 0;
        }
        if (*(s32*)(this_ + 0x90) == 3 && lbl_80539F5C < 0) {
            if (Game_CountActivePlayers(gGameContext) > 1) {
                Actor_CreateByID(GetActorPool(), 0x474f4c44, *(s32*)(this_ + 4), this_ + 0xc, 0x1e, -1, -1);
                Actor_CreateByID(GetActorPool(), 0x52555059, *(s32*)(this_ + 4), this_ + 0xc, 5, -1, -1);
            }
            *(u8*)(this_ + 0x11c) = 0;
        }
        break;
    }
}

extern "C" void* fn_80149A10(char* this_, s16 freeFlag) {
    if (this_ != 0) {
        *(void**)this_ = __vt__4DGTL;
        int i;
        char* p = this_;
        i = 0;
        do {
            ReleaseEmitter(*(void**)(p + 0x798));
            i++;
            p += 4;
        } while (i < 10);
        i = 0;
        p = this_;
        do {
            ReleaseEmitter(*(void**)(p + 0x7c0));
            i++;
            p += 4;
        } while (i < 2);
        if (*(s32*)(this_ + 0x90) == 1) {
            lbl_80539F58 = -1;
        }
        if (*(s32*)(this_ + 0x90) == 0) {
            lbl_80539F5C = -1;
        }
        __dt__5ActorFv(this_, 0);
        if (freeFlag > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

/*
 * Checks whether the tail was just hit by the player of its colour (or by the player carrying them) and, if
 * so, takes one hit off. The last hit starts the death sequence. When the first Moldorm is down to 2 hits, the
 * second one appears, with its marker. Returns 1 if the tail was hurt.
 * (this_ is a DgtlObj; it's cast at each use because a typed copy of it doesn't match.)
 */
extern "C" s32 fn_80149AEC(char* this_) {
    char* shifted; // this_, moved along by one array element at a time
    s32 markerId;
    u8 hit;
    int count;
    s32 i;
    hit = 0;
    if (((DgtlObj*)this_)->timer240 || ((DgtlObj*)this_)->tailFlickerTimer || ((DgtlObj*)this_)->tailChangeTimer) return 0;
    // Test the hits at the tail's position, with a box its size.
    f32 x = ((DgtlObj*)this_)->pos.x;
    f32 y = ((DgtlObj*)this_)->pos.y;
    f32 z = ((DgtlObj*)this_)->pos.z;
    ((DgtlObj*)this_)->hitBox[0] = lbl_8053D108;
    ((DgtlObj*)this_)->hitBox[1] = lbl_8053D108;
    ((DgtlObj*)this_)->hitBox[2] = lbl_8053D0F8;
    ((DgtlObj*)this_)->hitBox[3] = lbl_8053D0F8;
    ((DgtlObj*)this_)->pos.x = ((DgtlObj*)this_)->joints[7].x;
    ((DgtlObj*)this_)->pos.y = ((DgtlObj*)this_)->joints[7].y;
    ((DgtlObj*)this_)->pos.z = ((DgtlObj*)this_)->joints[7].z;
    ((DgtlObj*)this_)->hitFlags = 0x08040000;
    for (i = 0; i < 4; ++i) {
        s32 player = Actor_FindOverlappingPlayer(this_, 0, 0, 1, i);
        if (player >= 0 && (player == ((DgtlObj*)this_)->tailColor || ResolveLinkedPlayerIndex(player) == ((DgtlObj*)this_)->tailColor) && fn_801F2FAC(this_) && ((DgtlObj*)this_)->actorHealth != 10000) {
            ((DgtlObj*)this_)->blockedCount = 0;
            ((DgtlObj*)this_)->pos.z = lbl_8053D0B0;
            ((DgtlObj*)this_)->velocity.z = lbl_8053D0B0;
            hit = 1;
        }
    }
    ((DgtlObj*)this_)->pos.x = x;
    ((DgtlObj*)this_)->pos.y = y;
    ((DgtlObj*)this_)->pos.z = z;
    if (!hit) return 0;
    ((DgtlObj*)this_)->field_260 = 0;
    ((DgtlObj*)this_)->field_264 = 0;
    ((DgtlObj*)this_)->targetVelocity.z = lbl_8053D0B0;
    ((DgtlObj*)this_)->targetVelocity.y = lbl_8053D0B0;
    ((DgtlObj*)this_)->targetVelocity.x = lbl_8053D0B0;
    ((DgtlObj*)this_)->velocity.z = lbl_8053D0B0;
    ((DgtlObj*)this_)->velocity.y = lbl_8053D0B0;
    ((DgtlObj*)this_)->velocity.x = lbl_8053D0B0;
    shifted = this_;
    for (count = 0; count < 2; ++count, shifted += sizeof(JPABaseEmitter*)) {
        if (*(void* volatile*)&((DgtlObj*)shifted)->eff[0]) {
            forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(((DgtlEffMgr*)GetParticleSystem())->mgr, *(void* volatile*)&((DgtlObj*)shifted)->eff[0]);
            *(void* volatile*)&((DgtlObj*)shifted)->eff[0] = 0;
        }
    }
    --((DgtlObj*)this_)->health;
    if (((DgtlObj*)this_)->health <= 0) {
        ((DgtlObj*)this_)->hitTimer = 0;
        ((DgtlObj*)this_)->hitDuration = 0;
        if (((DgtlObj*)this_)->type == DGTL_TYPE_FIRST) lbl_80539F58 = -1;
        if (((DgtlObj*)this_)->type == DGTL_TYPE_SECOND) lbl_80539F5C = -1;
        for (count = 0; count < 9; ++count) (&((DgtlObj*)this_)->headAnimTimer)[count] = 0; // all the timers
        ((DgtlObj*)this_)->turnTimer = 168;
        for (i = 0; i < 10; ++i) {
            if (((DgtlObj*)this_)->bodyEff[i]) {
                ((DgtlObj*)this_)->bodyEff[i]->becomeInvalidEmitter();
                ((DgtlObj*)this_)->bodyEff[i] = 0;
            }
        }
        fn_80134DE4(gGameContext, 168, 0);
        ((DgtlObj*)this_)->state = DGTL_STATE_DYING;
    } else {
        if (((DgtlObj*)this_)->health == 1) ((DgtlObj*)this_)->speed = lbl_8053D10C;
        ((DgtlObj*)this_)->bodyAnimFrame = 4;
        if (((DgtlObj*)this_)->health == 2) {
            if ((u32)((DgtlObj*)this_)->type == DGTL_TYPE_FIRST) {
                Actor_CreateByID(GetActorPool(), 'DGTL', ((DgtlObj*)this_)->room, this_ + 0xc /* pos */, DGTL_TYPE_SECOND, -1, -1);
                markerId = lbl_80539F58;
                if (markerId >= 0) {
                    DgtlObj* marker = (DgtlObj*)ActorPool_GetByHandle(GetActorPool(), markerId);
                    if (marker) {
                        lbl_80539F5C = Actor_CreateByID(GetActorPool(), 'DGTL', marker->room, &marker->pos, DGTL_TYPE_SECOND_MARKER, -1, -1);
                    }
                }
                Actor_PlaySound(this_, 0x40023, 0);
            } else {
                Actor_PlaySound(this_, 0x40005, 0);
            }
        } else {
            Actor_PlaySound(this_, 0x40005, 0);
        }
        // Gather the whole body at the head.
        shifted = this_;
        for (int j = 0; j < DGTL_HISTORY_NUM; ++j, shifted += sizeof(Vec)) {
            ((DgtlObj*)shifted)->history[0].x = ((DgtlObj*)this_)->pos.x;
            ((DgtlObj*)shifted)->history[0].y = ((DgtlObj*)this_)->pos.y;
            ((DgtlObj*)shifted)->history[0].z = ((DgtlObj*)this_)->pos.z;
        }
    }
    return 1;
}

static inline void dgtlDeleteEffects(DgtlObj* obj) {
    for (s32 i = 0; i < 2; i++) {
        if (obj->eff[i] != 0) {
            DgtlEffMgr* m = (DgtlEffMgr*)GetParticleSystem();
            m->mgr->forceDeleteEmitter(obj->eff[i]);
            obj->eff[i] = 0;
        }
    }
}

/* While the tail is changing colour it flickers through the four colours, ever slower
   (with a tick sound); when the change ends it settles on a random colour other than the
   last one, gets that colour's effects, and keeps it for 3600 frames.
   Returns 1 when no change is running. */
extern "C" s32 Dgtl_UpdateTailChange(char* this_) {
    DgtlObj* self = (DgtlObj*)this_;
    s32 tries;
    if (self->tailChangeTimer == 0) {
        return 1;
    }
    if (self->tailFlickerTimer == 0) {
        self->tailFlickerTimer = 300 - self->tailChangeTimer;
        self->tailFlickerTimer = (s32)((f32)self->tailFlickerTimer * lbl_8053D110);
        if (self->tailFlickerTimer < 8) {
            self->tailFlickerTimer = 8;
        }
        self->tailColor += 1;
        self->tailColor &= 3;
        if (self->state != DGTL_STATE_INTRO_START && self->state != DGTL_STATE_INTRO) {
            switch (self->tailColor) {
            case 0:
                Actor_PlaySound(this_, 0x400bb, 0);
                break;
            case 1:
                Actor_PlaySound(this_, 0x400bc, 0);
                break;
            case 2:
                Actor_PlaySound(this_, 0x400bd, 0);
                break;
            case 3:
                Actor_PlaySound(this_, 0x400be, 0);
                break;
            }
        }
    }
    if (self->tailChangeTimer != 1) {
        return 0;
    }
    self->tailColor = self->prevTailColor;
    tries = 0;
    while (self->prevTailColor == self->tailColor && tries < 100) {
        tries++;
        u8* game = gGameContext;
        *(u32*)(game + GAME_RNG_SEED) = *(u32*)(game + GAME_RNG_SEED) * 0x19660d + 0x3c6ef35f;
        u32 bits = (*(u32*)(game + GAME_RNG_SEED) >> 9) | 0x3f800000;
        f32 random = *(f32*)&bits; /* in [1, 2) */
        self->tailColor = (s32)(lbl_8053D114 * (random - lbl_8053D0B4));
        self->tailColor &= 3;
    }
    self->prevTailColor = self->tailColor;
    dgtlDeleteEffects(self);
    s32 color = self->tailColor;
    self->eff[0] = (JPABaseEmitter*)SpawnParticleEffect(self->room, this_ + 0xc, gDgtlTailColorEffects[color][0], 0, 0, 0, 0, 1, lbl_8053D0B4);
    self->eff[1] = (JPABaseEmitter*)SpawnParticleEffect(self->room, this_ + 0xc, gDgtlTailColorEffects[color][1], 0, 0, 0, 0, 1, lbl_8053D0B4);
    if (self->state != DGTL_STATE_INTRO_START && self->state != DGTL_STATE_INTRO) {
        Actor_PlaySound(this_, 0x400bf, 0);
    }
    self->tailColorTimer = 0xe10;
    return 0;
}

extern "C" s32 lbl_8049F640[];
extern "C" const f32 lbl_8053D118;
extern "C" void UpdateEmitterPosition(void*, void*, s32, s32, s32);
#pragma opt_propagation off
// Moves the Moldorm's joints along the path its head took. mode 0 pushes the head's
// position and angle into the history and puts every joint (and its body effect) on
// the history entry lbl_8049F640 picks for it (a closer set at 1 health); mode 1 only
// shifts the heights, for when the body is in the air.
extern "C" void Dgtl_UpdateJoints(char* p, s32 mode) {
    char* joint;
    u16* jointAngle;
    s32* jointDelay;
    char* bodyEff;
    s32 i;
    s32 delaySet = 0;
    if (((DgtlObj*)p)->health == 1) delaySet = 7;
    char* entry = p + 0x3a8;       // history[78], relative to history[0]
    char* angleEntry = p + 0x9c;   // historyAngles[78], relative to historyAngles[0]
    s32 n = DGTL_HISTORY_NUM - 2;
    if (mode == 0) {
        for (; n >= 0; entry -= 12, n--, angleEntry -= 2) {
            *(JGeometry::TVec3<f32>*)(p + 0x3d8 + (n+1)*12) = *(JGeometry::TVec3<f32>*)(entry + 0x3d8);
            *(u16*)(angleEntry+0x33a) = *(u16*)(angleEntry+0x338);
        }
    } else {
        for (; n >= 0; n--, entry -= 12) {
            *(f32*)(entry+0x3ec) = *(f32*)(entry+0x3e0);
        }
    }
    if (mode == 0) {
        ((DgtlObj*)p)->history[0].x = ((DgtlObj*)p)->pos.x;
        ((DgtlObj*)p)->history[0].y = ((DgtlObj*)p)->pos.y;
        ((DgtlObj*)p)->history[0].z = ((DgtlObj*)p)->pos.z;
        ((DgtlObj*)p)->historyAngles[0] = ((DgtlObj*)p)->angle;
    } else {
        ((DgtlObj*)p)->history[0].z = ((DgtlObj*)p)->pos.z;
    }
    // joints[1..6], angles[0..5], bodyEff[0..4]
    joint = p;
    jointAngle = (u16*)p;
    jointDelay = lbl_8049F640;
    bodyEff = p;
    for (i=0; i<6; i++, joint+=12, jointAngle++, jointDelay++, bodyEff+=4) {
        s32 index = lbl_8049F640[delaySet+i];
        char* src = p + index*12;
        *(f32*)(joint+0x2cc) = *(f32*)(src+0x3d8);
        *(f32*)(joint+0x2d0) = *(f32*)(src+0x3dc);
        *(f32*)(joint+0x2d4) = *(f32*)(src+0x3e0);
        *(u16*)((char*)jointAngle+0x2ae) = *(u16*)(p+0x338+index*2);
        if (mode != 0) {
            s32 heightIndex = *jointDelay;
            heightIndex *= lbl_8053D118;
            *(f32*)(joint+0x2d4) = *(f32*)(p+0x3e0+heightIndex*12);
        }
        if (i<5) {
            void* emitter = *(void**)(bodyEff+0x798);
            if (emitter == 0) {
                *(void**)(bodyEff+0x798) = SpawnParticleEffect(((DgtlObj*)p)->room, &((DgtlObj*)p)->joints[i+1], 0x11c, 0,0,0,0,1, lbl_8053D0B4-lbl_8053D0BC*(f32)i);
            } else {
                *((u8*)emitter+0xbb) = (u8)((DgtlObj*)p)->effectAlpha;
                UpdateEmitterPosition(*(void**)(bodyEff+0x798), &((DgtlObj*)p)->joints[i+1],0,0,1);
            }
        }
    }
    // The tail, joints[7], carries the two tail effects.
    s32* tailDelay = lbl_8049F640+6;
    DgtlObj* obj = (DgtlObj*)p;
    s32 index = tailDelay[delaySet];
    char* src = p+index*12;
    obj->joints[7].x = *(f32*)(src+0x3d8);
    obj->joints[7].y = *(f32*)(src+0x3dc);
    obj->joints[7].z = *(f32*)(src+0x3e0);
    obj->angles[6] = obj->historyAngles[index];
    bodyEff = p;
    for (s32 j=0;j<2;j++,bodyEff+=4) UpdateEmitterPosition(*(void**)(bodyEff+0x7c0),&obj->joints[7],0,0,1);
    if (mode != 0) {
        s32 heightIndex = *tailDelay;
        heightIndex *= lbl_8053D118;
        obj->joints[7].z = obj->history[heightIndex].z;
    }
    // The head joint is where the head is now.
    obj->joints[0].x = obj->history[0].x;
    obj->joints[0].y = obj->history[0].y;
    obj->joints[0].z = obj->history[0].z;
}
#pragma opt_propagation on
extern "C" void fn_802D7440(void* p, s32 x);
extern "C" void* GetAreaManager(void);
extern "C" void Sound_StopBgm(void* p, s32 x);
extern "C" u8 sincosTable___5JMath[];
extern "C" const f32 lbl_8053D0D0;
extern "C" const f32 lbl_8053D0D4;
extern "C" const f32 lbl_8053D0E4;
extern "C" const f32 lbl_8053D11C;
extern "C" const f32 lbl_8053D120;
extern "C" const f32 lbl_8053D124;
extern "C" void* gSoundMgr;
extern s32 lbl_8053AB30;
extern s32 lbl_8053AB34;
extern s32 lbl_8053AB38;
static inline u16 dgtlAngleFromIndex(u32 index) {
    u16 angle;
    switch (index) {
    case 0:
        angle = 0;
        break;
    case 1:
        angle = 0x2000;
        break;
    case 2:
        angle = 0x4000;
        break;
    case 3:
        angle = 0x6000;
        break;
    case 4:
        angle = 0x8000;
        break;
    case 5:
        angle = 0xa000;
        break;
    case 6:
        angle = 0xc000;
        break;
    case 7:
        angle = 0xe000;
        break;
    }
    return angle;
}

// Sets up a Moldorm or its marker when it's created: clears timers and effects, picks a random direction, puts
// all joints and the position history at the starting position, and chooses the first state by type.
extern "C" void fn_8014A5F4(char* this_) {
    DgtlObj* obj = (DgtlObj*)this_;
    u8* game;
    u32 bits;
    u16 angle;
    f32 random;

    obj->wallBox[0] = -8.0f;
    obj->wallBox[1] = -8.0f;
    obj->wallBox[2] = 8.0f;
    obj->wallBox[3] = 8.0f;
    obj->headAnimFrame = 0;
    obj->bodyAnimFrame = 0;
    obj->field_260 = 0;
    obj->field_264 = 0;
    obj->field_268 = 0;
    obj->introTimer = 0;
    obj->blockedCount = 0;
    obj->headAnimTimer = 0;
    obj->timer238 = 0;
    obj->turnTimer = 0;
    obj->timer240 = 0;
    obj->bodyAnimTimer = 0;
    obj->stateTimer = 0;
    obj->tailFlickerTimer = 0;
    obj->tailChangeTimer = 0;
    obj->tailColorTimer = 0;
    obj->health = DGTL_HEALTH;
    obj->tailColor = 0;
    obj->targetPlayer = obj->tailColor;
    obj->tailChangeTimer = 300;
    obj->prevTailColor = obj->tailColor;
    obj->bodyEff[0] = 0;
    obj->bodyEff[1] = 0;
    obj->bodyEff[2] = 0;
    obj->bodyEff[3] = 0;
    obj->bodyEff[4] = 0;
    obj->bodyEff[5] = 0;
    obj->bodyEff[6] = 0;
    obj->bodyEff[7] = 0;
    obj->bodyEff[8] = 0;
    obj->bodyEff[9] = 0;
    obj->eff[0] = 0;
    obj->eff[1] = 0;

    game = gGameContext;
    *(u32*)(game + GAME_RNG_SEED) = *(u32*)(game + GAME_RNG_SEED) * 0x19660d + 0x3c6ef35f;
    bits = (*(u32*)(game + GAME_RNG_SEED) >> 9) | 0x3f800000;
    random = *(f32*)&bits;
    // 0-14, though there are only 8 directions: from 8 on, dgtlAngleFromIndex returns an unset angle.
    obj->direction = (s32)((random - 1.0f) * 15.0f);
    obj->bounceDirection = obj->direction;
    obj->prevBounceDirection = -1;
    obj->effectAlpha = 255.0f;
    obj->field_196 = 1;

    angle = dgtlAngleFromIndex(obj->direction);
    obj->angle = angle;
    obj->targetAngle = obj->angle;

    // Put every joint at the starting position, five per round: joints and angles are obj, moved on by the
    // joints already done.
    {
        DgtlObj* joints = obj;
        DgtlObj* angles = obj;
        for (s32 i = 0; i < DGTL_JOINT_NUM / 5; i++) {
            joints->joints[0].x = obj->pos.x;
            joints->joints[0].y = obj->pos.y;
            joints->joints[0].z = obj->pos.z;
            angles->headAngle = obj->angle;
            joints->joints[1].x = obj->pos.x;
            joints->joints[1].y = obj->pos.y;
            joints->joints[1].z = obj->pos.z;
            angles->angles[0] = obj->angle;
            joints->joints[2].x = obj->pos.x;
            joints->joints[2].y = obj->pos.y;
            joints->joints[2].z = obj->pos.z;
            angles->angles[1] = obj->angle;
            joints->joints[3].x = obj->pos.x;
            joints->joints[3].y = obj->pos.y;
            joints->joints[3].z = obj->pos.z;
            angles->angles[2] = obj->angle;
            joints->joints[4].x = obj->pos.x;
            joints->joints[4].y = obj->pos.y;
            joints->joints[4].z = obj->pos.z;
            joints = (DgtlObj*)((char*)joints + 5 * sizeof(Vec));
            angles->angles[3] = obj->angle;
            angles = (DgtlObj*)((char*)angles + 5 * sizeof(u16));
        }
    }
    // The same for the history, eight per round.
    {
        DgtlObj* positions = obj;
        DgtlObj* angles = obj;
        for (s32 i = 0; i < DGTL_HISTORY_NUM / 8; i++) {
            positions->history[0].x = obj->pos.x;
            positions->history[0].y = obj->pos.y;
            positions->history[0].z = obj->pos.z;
            angles->historyAngles[0] = obj->angle;
            positions->history[1].x = obj->pos.x;
            positions->history[1].y = obj->pos.y;
            positions->history[1].z = obj->pos.z;
            angles->historyAngles[1] = obj->angle;
            positions->history[2].x = obj->pos.x;
            positions->history[2].y = obj->pos.y;
            positions->history[2].z = obj->pos.z;
            angles->historyAngles[2] = obj->angle;
            positions->history[3].x = obj->pos.x;
            positions->history[3].y = obj->pos.y;
            positions->history[3].z = obj->pos.z;
            angles->historyAngles[3] = obj->angle;
            positions->history[4].x = obj->pos.x;
            positions->history[4].y = obj->pos.y;
            positions->history[4].z = obj->pos.z;
            angles->historyAngles[4] = obj->angle;
            positions->history[5].x = obj->pos.x;
            positions->history[5].y = obj->pos.y;
            positions->history[5].z = obj->pos.z;
            angles->historyAngles[5] = obj->angle;
            positions->history[6].x = obj->pos.x;
            positions->history[6].y = obj->pos.y;
            positions->history[6].z = obj->pos.z;
            angles->historyAngles[6] = obj->angle;
            positions->history[7].x = obj->pos.x;
            positions->history[7].y = obj->pos.y;
            positions->history[7].z = obj->pos.z;
            positions = (DgtlObj*)((char*)positions + 8 * sizeof(Vec));
            angles->historyAngles[7] = obj->angle;
            angles = (DgtlObj*)((char*)angles + 8 * sizeof(u16));
        }
    }

    obj->bodyEff[0] = 0;
    obj->bodyEff[1] = 0;
    obj->bodyEff[2] = 0;
    obj->bodyEff[3] = 0;
    obj->bodyEff[4] = 0;
    obj->bodyEff[5] = 0;
    obj->bodyEff[6] = 0;
    obj->bodyEff[7] = 0;
    obj->bodyEff[8] = 0;
    obj->bodyEff[9] = 0;
    obj->speed = 1.3f;
    obj->targetVelocity.x = obj->speed * JMath::sincosTable_.sinShort(obj->angle);
    obj->targetVelocity.y = obj->speed * JMath::sincosTable_.cosShort(obj->angle);
    obj->targetVelocity.z = 0.0f;
    obj->accelRate = 0.3f;
    obj->accelMax = 1.0f;
    obj->type = obj->type & 3;
    obj->markerHit = 0;
    obj->field_0BC = 2;
    obj->hitFlags = 0x08040004;
    fn_802D7440(GetAreaManager(), 0);

    // lbl_8053AB30: Moldorms alive; lbl_8053AB34: the intro has begun; lbl_8053AB38: the markers' room.
    switch (obj->type) {
    case DGTL_TYPE_SECOND:
        lbl_8053AB30 = lbl_8053AB30 + 1;
        obj->state = DGTL_STATE_FIND_MARKER;
        return;
    case DGTL_TYPE_FIRST:
        lbl_80539F58 = -1;
        lbl_80539F5C = -1;
        lbl_8053AB34 = 0;
        lbl_8053AB38 = obj->room;
        Sound_StopBgm(gSoundMgr, 60);
        lbl_8053AB30 = 0;
        obj->state = DGTL_STATE_INTRO_START;
        lbl_8053AB30 = lbl_8053AB30 + 1;
        return;
    case DGTL_TYPE_FIRST_MARKER:
        lbl_8053AB38 = obj->room;
    case DGTL_TYPE_SECOND_MARKER:
        obj->hitBox[0] = -10.0f;
        obj->hitBox[1] = -10.0f;
        obj->hitBox[2] = 10.0f;
        obj->hitBox[3] = 10.0f;
        obj->stateTimer = 20;
        obj->state = DGTL_STATE_MARKER;
        return;
    }
}
#pragma opt_common_subs reset
