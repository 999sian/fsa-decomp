// TU 0x802AC03C-0x802AC58C — Dialogue/Event Trigger Actor.
#include "types.h"

void operator delete(void* p);
extern "C" void __dt__5ActorFv(void* this_, int how);

struct EventTriggerActor {
    /* 0x000 */ void* mVtable;
    /* 0x004 */ s32 mRoomId;
    /* 0x008 */ u8 _pad08[0x90 - 0x08];
    /* 0x090 */ u32 mSpawnParam;
    /* 0x094 */ u8 _pad94[0x11C - 0x94];
    /* 0x11C */ u8 mActiveFlag;
    /* 0x11D */ u8 _pad11D[0x230 - 0x11D];
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 mTriggerId;     // Unpacked from (spawnParam >> 12) & 0xF
    /* 0x238 */ s32 mDelayTimer;    // Initialized to 40
    /* 0x23C */ s32 mWaitAfterFlag; // Unpacked from (spawnParam >> 4) & 1
    /* 0x240 */ s32 mMappedPlayer;
};

extern void* lbl_804A82A8[];
extern "C" void* fn_802AC03C(EventTriggerActor* this_, s16 freeFlag) {
    if (this_ != 0) {
        this_->mVtable = lbl_804A82A8;
        __dt__5ActorFv(this_, 0);
        if (freeFlag > 0) {
            operator delete(this_);
        }
    }
    return this_;
}

extern "C" void fn_802AC09C(EventTriggerActor* this_) {
    this_->mDelayTimer = 0;
}

extern "C" void fn_802AC0A8(void) {}

extern "C" u8 Talk_TryFinish(s32 p);
extern "C" void TileMgr_ReplaceVerticalTilePair(void* mgr, u32 a, s32 room, u32 b, s32 c, s32 d);
extern "C" u8 Players_SetGroupHoldMode(s32 p, s32 a);
extern "C" u8 Players_SetAllHoldMode(s32 a);
extern "C" u8 IsPlayerLinked(s32 p);
extern "C" s32 GetPlayerLinkTargetIndex(s32 p);
extern void* lbl_8053AC98;
extern u8* gGameContext;

// Updates a dialogue/event trigger actor: waits for its delay timer and for the
// triggering player's dialogue to close, then applies the vertical 2-tile map swap
// encoded in mSpawnParam and (if mWaitAfterFlag is set) releases player event lock.
extern "C" void EventTriggerActor_Update(EventTriggerActor* self) {
    enum {
        STATE_WAIT_DIALOGUE = 0,
        STATE_RELEASE_PLAYERS = 1,
        CTX_OFF_SPLIT_SCREEN = 0x7e
    };
    switch (self->mState) {
    case STATE_WAIT_DIALOGUE:
        if (self->mDelayTimer == 0) {
            if (Talk_TryFinish(self->mTriggerId)) {
                u32 spawnParam = self->mSpawnParam;
                u32 tileIndex = spawnParam >> 16;
                u32 roomOffset = (spawnParam >> 8) & 0xf;
                switch (spawnParam & 0xf) {
                case 0:
                    break;
                case 1:
                    TileMgr_ReplaceVerticalTilePair(lbl_8053AC98, tileIndex, self->mRoomId, roomOffset, 0x18, 0x28);
                    break;
                case 2:
                    TileMgr_ReplaceVerticalTilePair(lbl_8053AC98, tileIndex, self->mRoomId, roomOffset, 0x19, 0x29);
                    break;
                case 3:
                    TileMgr_ReplaceVerticalTilePair(lbl_8053AC98, tileIndex, self->mRoomId, roomOffset, 0x1a, 0x2a);
                    break;
                case 4:
                    TileMgr_ReplaceVerticalTilePair(lbl_8053AC98, tileIndex, self->mRoomId, roomOffset, 0x1b, 0x2b);
                    break;
                case 5:
                    TileMgr_ReplaceVerticalTilePair(lbl_8053AC98, tileIndex, self->mRoomId, roomOffset, 0x1c, 0x2c);
                    break;
                case 6:
                    TileMgr_ReplaceVerticalTilePair(lbl_8053AC98, tileIndex, self->mRoomId, roomOffset, 0x1d, 0x2d);
                    break;
                case 7:
                    TileMgr_ReplaceVerticalTilePair(lbl_8053AC98, tileIndex, self->mRoomId, roomOffset, 0x1e, 0x2e);
                    break;
                case 8:
                    TileMgr_ReplaceVerticalTilePair(lbl_8053AC98, tileIndex, self->mRoomId, roomOffset, 0x1f, 0x2f);
                    break;
                case 9:
                    TileMgr_ReplaceVerticalTilePair(lbl_8053AC98, tileIndex, self->mRoomId, roomOffset, 0xa0, 0xb0);
                    break;
                case 10:
                    TileMgr_ReplaceVerticalTilePair(lbl_8053AC98, tileIndex, self->mRoomId, roomOffset, 0xa1, 0xb1);
                    break;
                case 11:
                    TileMgr_ReplaceVerticalTilePair(lbl_8053AC98, tileIndex, self->mRoomId, roomOffset, 0xa2, 0xb2);
                    break;
                case 12:
                    TileMgr_ReplaceVerticalTilePair(lbl_8053AC98, tileIndex, self->mRoomId, roomOffset, 0xa3, 0xb3);
                    break;
                case 13:
                    TileMgr_ReplaceVerticalTilePair(lbl_8053AC98, tileIndex, self->mRoomId, roomOffset, 0xfff, 0x100f);
                    break;
                }
                if (self->mWaitAfterFlag != 0) {
                    self->mState = STATE_RELEASE_PLAYERS;
                } else {
                    self->mActiveFlag = 0;
                }
            }
        } else if (self->mDelayTimer > 0) {
            self->mDelayTimer--;
        }
        break;
    case STATE_RELEASE_PLAYERS:
        if (gGameContext[CTX_OFF_SPLIT_SCREEN] == 1) {
            if (Players_SetGroupHoldMode(self->mMappedPlayer, 0) == 1) {
                self->mActiveFlag = 0;
            }
        } else if (Players_SetAllHoldMode(0) == 1) {
            self->mActiveFlag = 0;
        }
        break;
    }
}

extern "C" void fn_802AC2F4(EventTriggerActor* this_) {
    this_->mTriggerId = (this_->mSpawnParam >> 12) & 0xf;
    this_->mWaitAfterFlag = (this_->mSpawnParam >> 4) & 1;
    this_->mState = 0;
    this_->mDelayTimer = 40;
    this_->mMappedPlayer = this_->mTriggerId;
    if (IsPlayerLinked(this_->mTriggerId)) {
        this_->mMappedPlayer = GetPlayerLinkTargetIndex(this_->mTriggerId);
    }
}

#include "JSystem/JAudio/JASFakeMatchFSA.h"

static u8 lbl_804D14D4[0x94];
