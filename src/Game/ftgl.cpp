// TU 0x803172dc-0x80317eb8 (actor FTGL).
// Function bodies from EverydaySimpleDev/FSA-Decomp (CC0), commit 09725c3.
#include "Game/esd/types.h"

// ---- FTGL functions before the ctor ----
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
#ifndef unknown
#define unknown jsys_unknown
#endif
#include "JSystem/JGeometry/Vec.h"
#include "Game/AnimEffectRec.h"
extern const f32 lbl_805418C4;
extern const f32 lbl_805418E4;
extern const f32 lbl_805418E8;
extern const f32 lbl_805418EC;
extern const f32 lbl_805418F0;
extern const f32 lbl_805418F4;
extern const char lbl_80471620[];
extern "C" void* lbl_804AADD8[];
extern "C" void Actor_SyncSpriteToGba(u32 callerID, u32 ownerID, void* posPtr, s32 effectRef, s32 flag,
                            s32 mode, s32 targetPlayerIdx, s32 kind, s32 stackArg9, s32 stackArg10);
extern "C" void Actor_DrawSprite(void* this_, const char* name, s32 id, s32 a, s32 b, f32 s0, f32 s1);
extern "C" void __dt__5ActorFv(void* this_, int how);

// fn_803172DC - FTGL: draw().
extern "C" void fn_803172DC(char* p) {
    s32 st = *(s32*)(p + 0x230);
    if (st == 12 || st == 11) {
        return;
    }
    Actor_SyncSpriteToGba(*(u32*)(p + 0x198), *(u32*)(p + 0x4), p + 0xc, *(s32*)(p + 0x23c) + 0xc0, 0, 2, -1, 0, 0, 0);
    Actor_DrawSprite(p, lbl_80471620, *(s32*)(p + 0x23c) + 0xc0, 0, 7, lbl_805418C4, lbl_805418C4);
}

extern "C" void Players_RegisterArea(f32* box, s32 room, s32 h);
extern "C" s32 GetPlayerRoom(s32 i);
extern "C" u8 IsPlayerCarrying(s32 i);
extern "C" void fn_80230C6C(s32 i);
extern "C" void Sound_StartBgm(void* a, s32 b, s32 c, s32 d);
extern "C" void* gSoundMgr;
extern "C" void* GetActorPool(void);
extern "C" s32 fn_801F68E0(void* p);
extern "C" u8 fn_80233E40(s32 i);
extern "C" u8 Player_IsBeingCarried(s32 i);
extern "C" u8 fn_80236B50(s32 i);
extern "C" JGeometry::TVec3<f32>* GetPlayerPosition(s32 i);
extern "C" void SetPlayerPoseAtPosition(s32 i, JGeometry::TVec3<f32>* pos, s32 a, s32 b, s32 c, s32 d, s32 e);
extern "C" void fn_80230BF4(s32 a, s32 b);
extern "C" void* gGameContext;
extern "C" s32 Game_CountActivePlayers(void* game);
extern "C" s32 ResolveLinkedPlayerIndex(s32 a);
extern "C" void Actor_PlaySound(char* p, s32 a, s32 b);
extern "C" void PlayerMgr_OfferInteraction(s32 a, s32 room, s32 h, s32 b, s32 c);
extern "C" s32 Talk_GetRequestingPlayer(s32 h);
extern "C" u8 Msg_OpenMessage(s32 a, s32 id, s32 h, s32 room, JGeometry::TVec3<f32> pos, s32 c);
extern "C" u8 Msg_StepMessageWindow(s32 a);
extern "C" u8 fn_8038470C(s32 a, s32 id);
extern "C" u8 Talk_IsFinished(s32 a, s32 h);
extern "C" void fn_801F6884(void* p);
extern "C" u8 fn_8022B978(s32 room, f32* box, s32 c);
extern "C" void Camera_AddFocusPoint(void* a, void* pos);
extern "C" void fn_80138B7C(void* game);
extern "C" void Actor_Deactivate(char* p);
extern "C" u8* gGraphicsMgr;
extern "C" s16* lbl_804AADC8[];
extern const f32 lbl_805418C0;
extern const f32 lbl_805418C8;
extern const f32 lbl_805418CC;
extern const f32 lbl_805418D0;
extern const f32 lbl_805418D4;
extern const f32 lbl_805418D8;
extern const f32 lbl_805418DC;
extern const f32 lbl_805418E0;

static inline f32 ftglSquareDistance(register const Vec* a, register const Vec* b) {
#ifdef __MWERKS__
    register f32 axy, bxy, ayz, byz;
    // clang-format off
    __asm {
        psq_l   ayz, 4(a), 0, 0
        psq_l   byz, 4(b), 0, 0
        ps_sub  ayz, ayz, byz
        psq_l   axy, 0(a), 0, 0
        psq_l   bxy, 0(b), 0, 0
        ps_sub  bxy, axy, bxy
        ps_mul  ayz, ayz, ayz
        ps_madd bxy, bxy, bxy, ayz
        ps_sum0 bxy, bxy, ayz, ayz
    }
    // clang-format on
    return bxy;
#else
    return PSVECSquareDistance(a, b);
#endif
}

// Turns the players in the room towards the boss and returns the nearest one.
static inline s32 ftglPickTarget(char* p) {
    int n;
    s32 room;
    s32 side;
    s32 room0;
    s32 best;
    f32 bestD;
    s32 i;
    s32 id;
    int j;
    for (i = 0; i < 4; i++) {
        room0 = *(s32*)(p + 0x4);
        s32 room = room0;
        s32 r = GetPlayerRoom(i);
        if (r == room && !fn_80233E40(i) && !Player_IsBeingCarried(i) && !fn_80236B50(i)) {
            side = GetPlayerPosition(i)->x > *(f32*)(p + 0xc) ? 1 : 0;
            SetPlayerPoseAtPosition(i, GetPlayerPosition(i), side + 0x3c, 0xff, -0x80, -0x80, 1);
            fn_80230BF4(i, side);
        }
    }
    n = Game_CountActivePlayers(gGameContext);
    best = 0;
    bestD = lbl_805418C0;
    for (j = 0; j < n; j++) {
        id = ResolveLinkedPlayerIndex(j);
        room = *(s32*)(p + 0x4);
        s32 r = GetPlayerRoom(id);
        if (r == room) {
            f32 d = ftglSquareDistance((Vec*)(p + 0xc), GetPlayerPosition(id));
            if (d < bestD) {
                bestD = d;
                best = id;
            }
        }
    }
    return best;
}

extern "C" void fn_80317378(char* p) {
    f32 box[4];
    s32& roomId = *(s32*)(p + 4);
    JGeometry::TVec3<f32>& pos = *(JGeometry::TVec3<f32>*)(p + 0xc);
    JGeometry::TVec3<f32>& velocity = *(JGeometry::TVec3<f32>*)(p + 0x3c);
    s32& handle = *(s32*)(p + 0x198);
    s32& state = *(s32*)(p + 0x230);
    s32& targetPlayer = *(s32*)(p + 0x234);
    s32& timer = *(s32*)(p + 0x238);
    s32& frame = *(s32*)(p + 0x23c);
    s32& animation = *(s32*)(p + 0x240);
    s32& step = *(s32*)(p + 0x244);
    s32& elapsed = *(s32*)(p + 0x248);
    AnimEffectRec*& effect = *(AnimEffectRec**)(p + 0x24c);
    const f32* bounds = (f32*)(p + 0x60);
    const f32* flightBounds = (f32*)(p + 0x260);
    u8& bgmStarted = *(u8*)(p + 0x270);

    for (int i = 0; i < 4; i++) {
        box[i] = bounds[i];
    }
    box[0] += pos.x;
    box[1] += pos.y;
    box[2] += pos.x;
    box[3] += pos.y;
    if (state < 9) {
        Players_RegisterArea(box, roomId, handle);
    }
    switch (state) {
    case 0:
        timer--;
        if (timer <= 0) {
            for (s32 i = 0; i < 4; i++) {
                s32 room = roomId;
                s32 playerRoom = GetPlayerRoom(i);
                if (playerRoom == room && IsPlayerCarrying(i)) {
                    fn_80230C6C(i);
                }
            }
            state = 1;
        }
        if (!bgmStarted) {
            Sound_StartBgm(gSoundMgr, 0x1000025, 0, 0);
            bgmStarted = 1;
        }
        break;
    case 1:
        if (fn_801F68E0(GetActorPool())) {
            targetPlayer = ftglPickTarget(p);
            timer = 60;
            state = 2;
            Actor_PlaySound(p, 0x50050, 0);
        }
        break;
    case 3:
        timer = 120;
        state = 4;
        break;
    case 5: {
        PlayerMgr_OfferInteraction(targetPlayer, roomId, handle, 0, 0);
        s32 speaker = Talk_GetRequestingPlayer(handle);
        if (speaker >= 0) {
            s32 requestHandle = handle;
            s32 requestRoom = roomId;
            if (Msg_OpenMessage(speaker, 0x50d, requestHandle, requestRoom, pos, 0x102)) {
                state = 6;
                s32 room = roomId;
                fn_80316E50(effect, room, JGeometry::TVec3<f32>(pos));
            }
        }
        break;
    }
    case 6:
        PlayerMgr_OfferInteraction(targetPlayer, roomId, handle, 1, 0);
        if (Msg_StepMessageWindow(targetPlayer)) {
            state = 7;
        }
        break;
    case 7:
        PlayerMgr_OfferInteraction(targetPlayer, roomId, handle, 0, 0);
        if (fn_8038470C(targetPlayer, 0x50e)) {
            state = 8;
            s32 room = roomId;
            fn_80316E50(effect, room, JGeometry::TVec3<f32>(pos));
        }
        break;
    case 8:
        PlayerMgr_OfferInteraction(targetPlayer, roomId, handle, 1, 0);
        if (Talk_IsFinished(targetPlayer, handle)) {
            state = 9;
            targetPlayer = -1;
            animation = 1;
            step = 0;
            elapsed = 0;
        }
        break;
    case 9:
        if (animation >= 2) {
            velocity.x = lbl_805418C8;
            velocity.z = lbl_805418CC;
            state = 10;
            fn_801F6884(GetActorPool());
        }
        // Fall through: movement also runs while waiting for the animation.
    case 10:
        if (pos.z >= lbl_805418D0) {
            velocity.z = lbl_805418D4;
        }
        pos.add(velocity);
        box[0] = flightBounds[0];
        box[1] = flightBounds[1];
        box[2] = flightBounds[2];
        box[3] = flightBounds[3];
        box[0] += pos.x;
        box[1] += pos.y;
        box[2] += pos.x;
        box[3] += pos.y;
        if (!fn_8022B978(roomId, box, 1)) {
            timer = 60;
            state = 11;
        }
        break;
    case 11:
        pos.x = lbl_805418D8;
        pos.y = lbl_805418DC;
        pos.z = lbl_805418D4;
        roomId = 0;
        velocity.x = lbl_805418E0;
        velocity.z = lbl_805418CC;
        state = 12;
        Camera_AddFocusPoint(*(void**)(gGraphicsMgr + 0x24), p + 0xc);
        fn_80138B7C(gGameContext);
        break;
    case 12:
        timer--;
        if (timer <= 0) {
            state = 13;
            Actor_PlaySound(p, 0x5001b, 0);
        }
        Camera_AddFocusPoint(*(void**)(gGraphicsMgr + 0x24), p + 0xc);
        break;
    case 13:
        if (pos.z >= lbl_805418D0) {
            velocity.z = lbl_805418D4;
        }
        pos.add(velocity);
        box[0] = flightBounds[0];
        box[1] = flightBounds[1];
        box[2] = flightBounds[2];
        box[3] = flightBounds[3];
        box[0] += pos.x;
        box[1] += pos.y;
        box[2] += pos.x;
        box[3] += pos.y;
        if (!fn_8022B978(roomId, box, 1)) {
            Actor_Deactivate(p);
        } else {
            Camera_AddFocusPoint(*(void**)(gGraphicsMgr + 0x24), p + 0xc);
        }
        break;
    case 2:
    case 4:
        timer--;
        if (timer <= 0) {
            state++;
        }
        break;
    }
    if (state == 8 && targetPlayer >= 0) {
        u32 soundId = fn_80316E74(effect, targetPlayer);
        if (fn_80316E34(effect) >= 0) {
            frame = fn_80316E34(effect);
            if (soundId != 0xffffffff) {
                Actor_PlaySound(p, soundId, 0);
            }
        } else {
            frame = 0x14;
        }
    } else if (state >= 3) {
        // Each animation lists frame/duration pairs, ending with a negative frame.
        const s16* anim = lbl_804AADC8[animation];
        frame = anim[step * 2];
        s32 duration = anim[step * 2 + 1];
        if (duration > 0) {
            elapsed++;
            if (elapsed >= duration) {
                elapsed = 0;
                step++;
                if (anim[step * 2] < 0) {
                    step = 0;
                    if (animation < 3) {
                        animation++;
                    }
                }
            }
        }
    }
}

// fn_80317B08 - FTGL: setParams().
extern "C" void fn_80317B08(char* p) {
    *(f32*)(p + 0x60) = lbl_805418E4;
    *(f32*)(p + 0x64) = lbl_805418E8;
    *(f32*)(p + 0x68) = lbl_805418EC;
    *(f32*)(p + 0x6c) = lbl_805418EC;
    *(s32*)(p + 0x230) = 0;
    *(s32*)(p + 0x238) = 50;
    *(s32*)(p + 0x234) = -1;
    *(s32*)(p + 0x23c) = 0x1d;
    *(s32*)(p + 0x240) = 0;
    *(s32*)(p + 0x244) = 0;
    *(s32*)(p + 0x248) = 0;
    s32 room = *(s32*)(p + 0x4);
    JGeometry::TVec3<f32> pos(*(JGeometry::TVec3<f32>*)(p + 0xc));
    fn_80316E50(*(AnimEffectRec**)(p + 0x24c), room, pos);
    *(f32*)(p + 0x260) = lbl_805418F0;
    *(f32*)(p + 0x264) = lbl_805418F0;
    *(f32*)(p + 0x268) = lbl_805418F4;
    *(f32*)(p + 0x26c) = lbl_805418F4;
    *(u8*)(p + 0x270) = 0;
}

// fn_80317BB8 - FTGL: destructor.
extern "C" void* fn_80317BB8(char* p, s16 how) {
    if (p != 0) {
        *(void**)p = lbl_804AADD8;
        AnimEffectRec* r = *(AnimEffectRec**)(p + 0x24c);
        if (r != 0) {
            delete r;
            *(AnimEffectRec**)(p + 0x24c) = 0;
        }
        __dt__5ActorFv(p, 0);
        if (how > 0) {
            operator delete(p);
        }
    }
    return p;
}

// ---- Ftgl_ctor_80317C38.cpp ----
// fn_80317C38 - "FTGL" real constructor. Identical shape to JIJI/TWTG:
// base Actor ctor + own vtable install, then allocates a 0x1c-byte
// resource handle and resets it via ResetResourceHandleRecord if the
// allocation succeeded, storing the handle (or null) at +0x24c.
//
// This is the first "owned resource + base-class exception safety"
// pattern landed as real C++ - it needed genuine C++ inheritance (not a
// raw Actor_ctor(this) function call) to get MWCC to emit the real
// DESTROYBASE+DELETEPOINTER extab pair, plus aliasing Actor_ctor/
// __dt__5ActorFv to their mangled Actor::Actor()/Actor::~Actor() call
// targets via the LCF (see config/G4SE01/ldscript.tpl and
// reference_fsa_operator_new_delete_identified.md). The key remaining
// trick: calling ResetResourceHandleRecord from INSIDE ResourceHandle's
// own (trivial, MWCC-inlined) constructor reuses the compiler's own
// "did the allocation succeed" check instead of adding a second,
// redundant explicit null-check - that redundant check is what broke
// both the register allocation and the extab region shape in earlier
// attempts.



struct Actor {
    Actor();
    ~Actor();
};

extern "C" void ResetResourceHandleRecord(void* h);

class ResourceHandle {
public:
    ResourceHandle() { ResetResourceHandleRecord(this); }
    ~ResourceHandle();
private:
    unsigned char pad[0x1c];
};

class Ftgl : public Actor {
public:
    Ftgl();
};

Ftgl::Ftgl() : Actor() {
    *(void**)this = lbl_804AADD8;
    ResourceHandle* h = new ResourceHandle();
    *(ResourceHandle**)((char*)this + 0x24c) = h;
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
