// FDWP_8012EA00: .text 0x8012EA00-0x8012F008 — Actor 'FDWP' (All-Players-Present Warp Trigger).
#include "types.h"

struct FdwpVec {
    f32 x;
    f32 y;
};

struct FdwpBox {
    f32 x0, y0, x1, y1;
};

extern "C" void v01__5ActorFv(void* this_);
extern "C" void v03__5ActorFv(void* this_);
extern "C" void __dt__5ActorFv(void* this_, s16 freeFlag);
extern "C" u8 Player_IsEnabled(s32 player);
extern "C" u8 Player_IsBeingCarried(s32 player);
extern "C" u8 fn_8023561C(s32 player);
extern "C" u8 Players_GetField_0x454(s32 player);
extern "C" FdwpVec* GetPlayerPosition(s32 player);
extern "C" void Players_TryHoldAll(void);
extern "C" void* getInstance__10ScreenFadeFv(void);
extern "C" void fn_80119998(void* mgr, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g);
extern "C" void* GetAreaManager(void);
extern "C" void AreaManager_SetDestination(void* rec, u32 a, u32 b);
extern "C" void GameContext_RequestStateChange(void* obj, int id, int arg);
void operator delete(void* p);
extern void* lbl_8049E8F8[];
extern u8* gGameContext;

class FDWP_Actor {
public:
    virtual void vf08(); virtual void vf0C(); virtual void vf10(); virtual void vf14();
    virtual void vf18(); virtual void vf1C(); virtual void vf20(); virtual void vf24();
    virtual void vf28(); virtual void vf2C();
    virtual void vf30(s32, s32);
    virtual u8 vf34();
    virtual void vf38();
    virtual s32 vf3C();

    /* 0x004 */ u32 mRoomId;
    /* 0x008 */ u32 mField08;
    /* 0x00C */ f32 mPosX;
    /* 0x010 */ f32 mPosY;
    /* 0x014 */ f32 mPosZ;
    /* 0x018 */ u8 _pad18[0x60 - 0x18];
    /* 0x060 */ FdwpBox mBounds60;
    /* 0x070 */ FdwpBox mBounds70;
    /* 0x080 */ FdwpBox mBounds80;
    /* 0x090 */ u32 mSpawnParam;
    /* 0x094 */ u8 _pad94[0x230 - 0x94];
    /* 0x230 */ s32 mState;      // 0 = checking players, 1 = delay timer, 2 = warping
    /* 0x234 */ s32 mDestArea;   // Unpacked from (spawnParam >> 8) & 0xF
    /* 0x238 */ s32 mDestRoom;   // Unpacked from (spawnParam >> 12) & 0xF
    /* 0x23C */ s32 mWarpTimer;
};

extern "C" void* fn_8012EA00(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        *(void**)this_ = lbl_8049E8F8;
        __dt__5ActorFv(this_, 0);
        if (freeFlag > 0) {
            operator delete(this_);
        }
    }
    return this_;
}

// FDWP update (vtable slot 3): once every active player stands inside the trigger box (enabled,
// not carried, and free to move), switches to the warping state and warps to mDestArea/mDestRoom.
extern "C" void FDWP_Update(FDWP_Actor* this_) {
    v03__5ActorFv(this_);
    switch (this_->mState) {
    case 0: {
        if (this_->vf3C() != 0 && !this_->vf34()) {
            break;
        }
        f32 left = this_->mBounds60.x0;
        f32 top = this_->mBounds60.y0;
        f32 right = this_->mBounds60.x1;
        f32 bottom = this_->mBounds60.y1;
        left += this_->mPosX;
        right += this_->mPosX;
        top += this_->mPosY;
        bottom += this_->mPosY;
        BOOL allInside;
        for (s32 player = 0; player < 4; player++) {
            if (gGameContext[0x82] & (u8)(1 << player)) {
                if (!Player_IsEnabled(player)) {
                    allInside = FALSE;
                    goto done;
                }
                if (Player_IsBeingCarried(player)) {
                    allInside = FALSE;
                    goto done;
                }
                if (!fn_8023561C(player)) {
                    allInside = FALSE;
                    goto done;
                }
                if (Players_GetField_0x454(player)) {
                    allInside = FALSE;
                    goto done;
                }
                FdwpVec* pos = GetPlayerPosition(player);
                f32 x = pos->x;
                u8 inside = FALSE;
                if (x >= left && pos->y >= top && x < right && pos->y < bottom) {
                    inside = TRUE;
                }
                if (!inside) {
                    allInside = FALSE;
                    goto done;
                }
            }
        }
        allInside = TRUE;
    done:
        if ((u8)allInside) {
            this_->mState = 2;
            switch (this_->mState) {
            case 1:
                Players_TryHoldAll();
                fn_80119998(getInstance__10ScreenFadeFv(), 0x3C, 0, 1, 0, 1, 0x5A, 0);
                break;
            case 0:
                break;
            case 2:
                AreaManager_SetDestination(GetAreaManager(), this_->mDestArea, this_->mDestRoom);
                GameContext_RequestStateChange(gGameContext, 0xF, 0);
                break;
            }
        }
        break;
    }
    case 1:
        this_->mWarpTimer++;
        if (this_->mWarpTimer == 0x78) {
            this_->mState = 2;
            switch (this_->mState) {
            case 1:
                Players_TryHoldAll();
                fn_80119998(getInstance__10ScreenFadeFv(), 0x3C, 0, 1, 0, 1, 0x5A, 0);
                break;
            case 0:
                break;
            case 2:
                AreaManager_SetDestination(GetAreaManager(), this_->mDestArea, this_->mDestRoom);
                GameContext_RequestStateChange(gGameContext, 0xF, 0);
                break;
            }
        }
        break;
    case 2:
    default:
        break;
    }
}

// FDWP init (vtable slot 1)
extern "C" void fn_8012ED40(FDWP_Actor* this_) {
    v01__5ActorFv(this_);
    this_->mDestArea = (this_->mSpawnParam >> 8) & 0xF;
    this_->mDestRoom = (this_->mSpawnParam >> 12) & 0xF;
    this_->mBounds60.x0 = -32.0f;
    this_->mBounds60.y0 = -16.0f;
    this_->mBounds60.x1 = 32.0f;
    this_->mBounds60.y1 = 16.0f;
    this_->mBounds70.x0 = this_->mBounds60.x0;
    this_->mBounds70.y0 = this_->mBounds60.y0;
    this_->mBounds70.x1 = this_->mBounds60.x1;
    this_->mBounds70.y1 = this_->mBounds60.y1;
    this_->mBounds80.x0 = this_->mBounds60.x0;
    this_->mBounds80.y0 = this_->mBounds60.y0;
    this_->mBounds80.x1 = this_->mBounds60.x1;
    this_->mBounds80.y1 = this_->mBounds60.y1;
}

// Construct the nine shared JAS memory pools once and register their destructors.
#include "Game/SinitPoolChain.h"
