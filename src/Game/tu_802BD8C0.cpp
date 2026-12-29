#define GAME_ACTOR_USE_SDK_VEC
#include "Game/RegionalOffsets.h"
#include "Game/Actor.h"
#include "JSystem/JGeometry/Vec.h"
#include "Game/SinitPoolChain.h"
#include "JSystem/JGeometry/Box.h"

extern "C" u16 getMapTileId(void* a, s32 b);
extern "C" void* GetAreaManager(void);
extern "C" void* GetActorPool(void);
extern "C" void Actor_PlayJingle(void*, s32);
extern "C" void fn_80138B7C(void*);
extern "C" f32* GetPlayerPosition(s32);
extern "C" s32 GetPlayerRoom(s32);
extern "C" u8 fn_801F75B4(void*, s32, f32*);
extern void* gSoundMgr;
extern void* gGameContext;
extern const f32 lbl_80540BE0;
extern const f32 lbl_80540BE4;
extern const f32 lbl_80540BE8;

#include "Game/RoomTrigger.h"

static inline u8 rectContains(Rect4* rect, f32* p) {
    return p[0] >= rect->x0 && p[1] >= rect->y0 && p[0] < rect->x1 && p[1] < rect->y1;
}


extern "C" char lbl_804A8AC8[];
extern "C" void __dt__5ActorFv(Actor*, s32);
extern "C" Actor* fn_802BD8C0(Actor* param_1, s16 param_2)
{
    if (param_1 != 0) {
        *(void**)param_1 = lbl_804A8AC8;
        __dt__5ActorFv(param_1, 0);
        if (param_2 > 0) {
            operator delete(param_1);
        }
    }
    return param_1;
}

extern "C" void fn_802BD920(void)
{
    return;
}

// Updates the room trigger and starts music when its activation condition is met.
extern "C" void fn_802BD924(RoomTrigger* trigger) {
    if (trigger->mHasInitialMusic == 0) {
        trigger->mInitialMusic = *(u32*)((u8*)gSoundMgr + SOUND_CURRENT_BGM);
        trigger->mHasInitialMusic = 1;
        return;
    }

    switch (trigger->mState) {
    case RoomTrigger::CHECK_CONDITION:
        switch (trigger->mCondition) {
        case 0:
        case 1:
            if (((u8*)GetActorPool())[0x305c] == 1) {
                if (trigger->mRepeatMode == RoomTrigger::TRIGGER_ONCE || (trigger->mRepeatMode == RoomTrigger::TRACK_CONDITION && !(u8)trigger->v11())) {
                    trigger->v10(0xff, 1);
                    if (trigger->mCondition == 0) {
                        Actor_PlayJingle(trigger, 3);
                    }
                    if (trigger->mRepeatMode == RoomTrigger::TRIGGER_ONCE) {
                        trigger->mState = RoomTrigger::FINISHED;
                    }
                    if (trigger->mMusicMode == RoomTrigger::PLAY_MUSIC_IF_CHANGED) {
                        if (trigger->mInitialMusic != *(u32*)((u8*)gSoundMgr + SOUND_CURRENT_BGM)) {
                            fn_80138B7C(gGameContext);
                            trigger->mMusicMode = RoomTrigger::MUSIC_STARTED;
                        }
                    } else if (trigger->mMusicMode == RoomTrigger::PLAY_MUSIC_ON_ACTIVATION) {
                        fn_80138B7C(gGameContext);
                        trigger->mMusicMode = RoomTrigger::MUSIC_STARTED;
                    }
                }
            } else {
                if (trigger->mRepeatMode == RoomTrigger::TRACK_CONDITION && (u8)trigger->v11() == 1) {
                    trigger->v10(0xff, 0);
                }
            }
            break;
        case 2:
        case 3:
        case 4:
        case 5: {
            bool playerInside = false;
            for (s32 playerIndex = 0; playerIndex < 4; playerIndex++) {
                if (rectContains(&trigger->mBounds, GetPlayerPosition(playerIndex)) == 1 && (s32)trigger->field_04 == GetPlayerRoom(playerIndex)) {
                    playerInside = true;
                }
            }
            if (!playerInside) {
                break;
            }
        }
        case 6:
        case 7:
        case 8:
        case 9:
            if (fn_801F75B4(GetActorPool(), (s32)trigger->field_04, (f32*)&trigger->mBounds) == 1) {
                if (trigger->mRepeatMode == RoomTrigger::TRIGGER_ONCE || (trigger->mRepeatMode == RoomTrigger::TRACK_CONDITION && !(u8)trigger->v11())) {
                    trigger->v10(0xff, 1);
                    if (trigger->mCondition == 2 || trigger->mCondition == 4 || trigger->mCondition == 6 || trigger->mCondition == 8) {
                        Actor_PlayJingle(trigger, 3);
                    }
                    if (trigger->mRepeatMode == RoomTrigger::TRIGGER_ONCE) {
                        trigger->mState = RoomTrigger::FINISHED;
                    }
                    if (trigger->mMusicMode == RoomTrigger::PLAY_MUSIC_IF_CHANGED) {
                        if (trigger->mInitialMusic != *(u32*)((u8*)gSoundMgr + SOUND_CURRENT_BGM)) {
                            fn_80138B7C(gGameContext);
                            trigger->mMusicMode = RoomTrigger::MUSIC_STARTED;
                        }
                    } else if (trigger->mMusicMode == RoomTrigger::PLAY_MUSIC_ON_ACTIVATION) {
                        fn_80138B7C(gGameContext);
                        trigger->mMusicMode = RoomTrigger::MUSIC_STARTED;
                    }
                }
            } else {
                if (trigger->mRepeatMode == RoomTrigger::TRACK_CONDITION && (u8)trigger->v11() == 1) {
                    trigger->v10(0xff, 0);
                }
            }
            break;
        }
        break;
    case RoomTrigger::FINISHED:
        break;
    }
}

// Set the trigger's bounds to the area it stands in: the whole TV screen rect on the TV, or on the
// GBA the span between the nearest wall tiles (odd ids 8..15) left/right and above/below its position.
extern "C" void RoomTrigger_FitBoundsToRoom(u8* self) {
    s32 room;
    u32 tileX;
    u32 tileY;
    u16 tile;
    RoomTrigger* trigger = (RoomTrigger*)self;
    f32* bounds = &trigger->mBounds.x0;
    room = (s32)trigger->mRoom;
    if (room < 8) {
        u8* mgr = (u8*)GetAreaManager();
        f32* screenRect;
        if (room < 8) screenRect = (f32*)(mgr + 0xcc);
        else screenRect = (f32*)(mgr + 0xdc);
        *(JGeometry::TBox2f*)bounds = *(JGeometry::TBox2f*)screenRect;
    } else {
        JGeometry::TVec3<f32> probe(trigger->mPos);
        tileX = (u32)probe.x & ~7;
        tileY = (u32)probe.y & ~7;
        probe.set((f32)tileX, (f32)tileY, 0.0f);
        {
            // Right edge: step right until a wall tile or the map edge.
            for (s32 i = 0; i < 0x40; i++) {
                if (probe.x >= 512.0f) { probe.x = 512.0f; break; }
                tile = getMapTileId(&probe, (s32)trigger->mRoom);
                if (tile >= 8 && tile < 0x10 && (tile & 1)) break;
                probe.x += 8.0f;
            }
        }
        bounds[2] = probe.x;
        probe.x = (f32)tileX;
        {
            // Left edge: step left; the bound is just right of the wall tile.
            for (s32 i = 0; i < 0x40; i++) {
                if (probe.x < 8.0f) { probe.x = 0.0f; break; }
                tile = getMapTileId(&probe, (s32)trigger->mRoom);
                if (tile >= 8 && tile < 0x10 && (tile & 1)) { probe.x += 8.0f; break; }
                probe.x -= 8.0f;
            }
        }
        bounds[0] = probe.x;
        probe.set((f32)tileX, (f32)tileY, 0.0f);
        {
            // Bottom edge.
            for (s32 i = 0; i < 0x40; i++) {
                if (probe.y >= 512.0f) { probe.y = 512.0f; break; }
                tile = getMapTileId(&probe, (s32)trigger->mRoom);
                if (tile >= 8 && tile < 0x10 && (tile & 1)) break;
                probe.y += 8.0f;
            }
        }
        bounds[3] = probe.y;
        probe.y = (f32)tileY;
        {
            // Top edge.
            for (s32 i = 0; i < 0x40; i++) {
                if (probe.y < 8.0f) { probe.y = 0.0f; break; }
                tile = getMapTileId(&probe, (s32)trigger->mRoom);
                if (tile >= 8 && tile < 0x10 && (tile & 1)) { probe.y += 8.0f; break; }
                probe.y -= 8.0f;
            }
        }
        bounds[1] = probe.y;
    }
}

extern const f64 lbl_80540BF8;
extern "C" void RoomTrigger_FitBoundsToRoom(u8* param_1);
extern "C" void fn_802BE008(u8* param_1)
{
    s32 t;

    *(s32*)(param_1 + 0x230) = 0;
    *(u32*)(param_1 + 0x234) = *(u32*)(param_1 + 0x90) & 0x1f;
    *(u32*)(param_1 + 0x238) = (*(u32*)(param_1 + 0x90) >> 7) & 0x1f;
    *(u32*)(param_1 + 0x258) = ((*(u32*)(param_1 + 0x90) >> 22) & 0x1f) + 1;
    *(u32*)(param_1 + 0x25c) = ((*(u32*)(param_1 + 0x90) >> 17) & 0x1f) + 1;
    *(u32*)(param_1 + 0x254) = (*(u32*)(param_1 + 0x90) >> 12) & 0x1f;
    *(u8*)(param_1 + 0x250) = 0;

    t = *(s32*)(param_1 + 0x234);
    if (t < 6) {
        if (t >= 4) {
            goto call;
        }
        if (t < 2) {
            return;
        }
    } else {
        if (t >= 10) {
            return;
        }
        if (t >= 8) {
            goto call;
        }
    }

    {
        JGeometry::TBox2<f32>* box = (JGeometry::TBox2<f32>*)(param_1 + 0x23c);
        box->set(lbl_80540BE8 * (f32)(-*(s32*)(param_1 + 0x258)), lbl_80540BE8 * (f32)(-*(s32*)(param_1 + 0x25c)),
                 lbl_80540BE8 * (f32)*(s32*)(param_1 + 0x258), lbl_80540BE8 * (f32)*(s32*)(param_1 + 0x25c));
        box->addPos(*(JGeometry::TVec2<f32>*)(param_1 + 0xc));
    }
    return;

call:
    RoomTrigger_FitBoundsToRoom(param_1);
}

