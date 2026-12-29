// TU 0x8038f9f4-0x8039003c — Actor 'KNBN' (Kanban / Signboard Interaction Actor).
#include "types.h"
#include "JSystem/JGeometry/Box.h"

extern "C" void __dt__5ActorFv(void* this_, int flag);
extern "C" void __dl__FPv(void* this_);
extern void* lbl_804AF428[];

struct KnbnMgr { u8 flag(u32 i) { return mFlags[i]; } u8 pad[0x131df]; u8 mFlags[1]; };
struct KnbnBox { f32 x0, y0, x1, y1; };

// Map tile ids a signboard can stand on.
enum {
    KNBN_TILE_SIGN_A = 0x3C,
    KNBN_TILE_SIGN_B = 0x71,  // uses talk flag 0x200, the others 0x400
    KNBN_TILE_SIGN_LARGE = 0x1C7, // 32x32 bounds instead of 16x16
};

enum { KNBN_STATE_IDLE = 0, KNBN_STATE_READING = 1 };

// Message ids of signboard texts start here; the spawn parameter's low half is the offset.
#define KNBN_MSG_BASE 0x12B

struct KnbnActor {
    /* 0x000 */ void* mVtable;
    /* 0x004 */ u32 mRoomId;
    /* 0x008 */ u32 mField08;
    /* 0x00C */ JGeometry::TVec2<f32> mPosXY;
    /* 0x014 */ f32 mPosZ;
    /* 0x018 */ u8 _pad18[0x3C - 0x18];
    /* 0x03C */ f32 mVel[3];
    /* 0x048 */ u8 _pad48[0x60 - 0x48];
    /* 0x060 */ KnbnBox mBounds60;
    /* 0x070 */ u8 _pad70[0x90 - 0x70];
    /* 0x090 */ u32 mSpawnParam;
    /* 0x094 */ u8 _pad94[0x11C - 0x94];
    /* 0x11C */ u8 mActiveFlag;
    /* 0x11D */ u8 _pad11D[0x198 - 0x11D];
    /* 0x198 */ u32 mRoomHandle;
    /* 0x19C */ u8 _pad19C[0x230 - 0x19C];
    /* 0x230 */ s32 mState;         // 0 = idle, 1 = reading sign
    /* 0x234 */ s32 mReaderPlayer;  // Player index reading sign (-1 = none)
};

extern "C" void* fn_8038F9F4(KnbnActor* this_, s16 freeFlag) {
    if (this_ != 0) {
        this_->mVtable = lbl_804AF428;
        __dt__5ActorFv(this_, 0);
        if (freeFlag > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

extern "C" {
void fn_8038FA54(void) {}
}

extern "C" u16 getMapTileId(void* pos, u32 id);
extern "C" void* GetAreaManager(void);
extern "C" void Players_OfferInteractionInArea(JGeometry::TBox2<f32>* box, u32 id, u32 p3, int p4, int p5);
extern "C" s32 Talk_GetRequestingPlayer(u32 p);
extern "C" Vec* GetPlayerPosition(s32 obj);
extern "C" u8 Msg_TryShowForPlayer(s32 obj, u32 p2, u32 p3, u32 p4, JGeometry::TVec3<f32>* pos, u32 p6);
extern "C" s32 Player_GetFacingByIndex(s32 obj);
extern "C" u8 Talk_IsFinished(s32 obj, u32 p);
extern "C" u8 fn_80138AB0(void);
extern u8* gGameContext;

// Signboard update: offers "read" to players standing near it, and once a player
// facing it from below asks to read, shows its message until the talk is finished.
extern "C" void Knbn_Update(KnbnActor* sign) {
    u32 talkFlags;
    u32 handle, room;
    u32 roomId;
    int tile = getMapTileId(&sign->mPosXY, sign->mRoomId);
    if (tile == KNBN_TILE_SIGN_LARGE) {
        sign->mBounds60.x0 = 0.0f;
        sign->mBounds60.y0 = 0.0f;
        sign->mBounds60.x1 = 32.0f;
        sign->mBounds60.y1 = 32.0f;
    }
    JGeometry::TBox2<f32> area(2.0f + sign->mBounds60.x0, sign->mBounds60.y0, sign->mBounds60.x1 - 2.0f, sign->mBounds60.y1 - 2.0f);
    area.addPos(sign->mPosXY);

    switch (sign->mState) {
    case KNBN_STATE_IDLE:
        if (tile == KNBN_TILE_SIGN_B || tile == KNBN_TILE_SIGN_A || tile == KNBN_TILE_SIGN_LARGE) {
            roomId = sign->mRoomId;
            if (((KnbnMgr*)GetAreaManager())->flag(roomId) != 0) {
                Players_OfferInteractionInArea(&area, sign->mRoomId, sign->mRoomHandle, 1, 0);
            } else {
                Players_OfferInteractionInArea(&area, sign->mRoomId, sign->mRoomHandle, 1, 1);
            }
            sign->mReaderPlayer = Talk_GetRequestingPlayer(sign->mRoomHandle);
            talkFlags = (tile == KNBN_TILE_SIGN_B) ? 0x200 : 0x400;
            u32 roomId2 = sign->mRoomId;
            if (((KnbnMgr*)GetAreaManager())->flag(roomId2) != 0) {
                // Readable from any side.
                if (sign->mReaderPlayer >= 0) {
                    handle = sign->mRoomHandle;
                    room = sign->mRoomId;
                    JGeometry::TVec3<f32> pos(*GetPlayerPosition(sign->mReaderPlayer));
                    if (Msg_TryShowForPlayer(sign->mReaderPlayer, (sign->mSpawnParam & 0xFFFF) + KNBN_MSG_BASE, handle, room, &pos, talkFlags)) {
                        sign->mState = KNBN_STATE_READING;
                    }
                }
            } else {
                // Only readable by a player facing up from below the sign.
                if (sign->mReaderPlayer >= 0 && Player_GetFacingByIndex(sign->mReaderPlayer) == 3
                    && sign->mPosXY.y <= GetPlayerPosition(sign->mReaderPlayer)->y) {
                    u32 handle = sign->mRoomHandle;
                    u32 room = sign->mRoomId;
                    JGeometry::TVec3<f32> pos(*GetPlayerPosition(sign->mReaderPlayer));
                    if (Msg_TryShowForPlayer(sign->mReaderPlayer, (sign->mSpawnParam & 0xFFFF) + KNBN_MSG_BASE, handle, room, &pos, talkFlags)) {
                        sign->mState = KNBN_STATE_READING;
                    }
                }
            }
        } else {
            sign->mActiveFlag = 0;
        }
        break;
    case KNBN_STATE_READING:
        Players_OfferInteractionInArea(&area, sign->mRoomId, sign->mRoomHandle, 1, 0);
        if (Talk_IsFinished(sign->mReaderPlayer, sign->mRoomHandle)) {
            sign->mState = KNBN_STATE_IDLE;
        }
        break;
    }
}

static inline void knbnKill(KnbnActor* p) { p->mActiveFlag = 0; }

// KNBN init (vtable slot 1)
extern "C" void fn_8038FD08(KnbnActor* p) {
    p->mBounds60.x0 = 0.0f;
    p->mBounds60.y0 = 0.0f;
    p->mBounds60.x1 = 16.0f;
    p->mBounds60.y1 = 16.0f;
    p->mVel[0] = 0.0f;
    p->mVel[1] = 0.0f;
    p->mVel[2] = 0.0f;
    p->mState = 0;
    p->mReaderPlayer = -1;
    if (gGameContext[0x7e] == 1) {
        if (p->mSpawnParam & 0x80000000) {
            knbnKill(p);
        } else if (fn_80138AB0() == 1 && (p->mSpawnParam & 0x20000000)) {
            knbnKill(p);
        } else if (p->mSpawnParam & 0x10000000) {
            knbnKill(p);
        }
    } else {
        if (p->mSpawnParam & 0x40000000) {
            knbnKill(p);
        } else if (fn_80138AB0() == 1 && (p->mSpawnParam & 0x20000000)) {
            knbnKill(p);
        } else if (p->mSpawnParam & 0x10000000) {
            knbnKill(p);
        }
    }
}

#include "JSystem/JAudio/JASFakeMatchFSA.h"
