#include "Game/esd/types.h"
#include "types.h"
#include "JSystem/JGeometry/Vec.h"
#include "Game/ItemBase.h"
#include "dolphin/mtx.h"


extern "C" void Map_SetTileAndSetFlagAtPosition(void* mgr, void* pos, s32 player, u32 room, s32 id);
extern "C" void Map_SetTileAndClearFlagAtPosition(void* mgr, void* pos, s32 player, u32 room, s32 id);
extern "C" void Actor_PlaySound(void* this_, u32 id, s32 c);
extern "C" void Players_SetGroupHoldMode(s32 p, s32 a);
extern "C" char lbl_804AAAE8[];
extern "C" void __dt__5ActorFv(void* this_, s32 flag);
extern "C" f32 lbl_805417A0;
extern "C" f32 lbl_805417A4;
extern "C" f32 lbl_805417A8;
extern void* lbl_8053AC98;

struct Vec2_FSA {
    f32 x;
    f32 y;
};

struct Vec3_FSA {
    Vec2_FSA xy;
    f32 z;
};

extern "C" void Actor_DrawSprite(void* this_, void* p, s32 id, u8* ids, s32 flag, f32 a, f32 b);
extern "C" void Actor_SyncSpriteToGba(void* a, void* b, void* c, s32 d, s32 e, s32 f, s32 g, s32 h, s32 i, s32 j);
static const s32 sGmblPrizeAmounts[5] = {1, 100, 150, 300, 1000};
static const s32 lbl_8047144C[5] = {1, 0x11, 0x15, 0x1d, 0x45a};
static const char lbl_80471460[] = "enemy_gc_sob.bin";
static const char lbl_80471474[] = "enemy_both2_sob.bin";
extern "C" f32 lbl_80541798;
extern "C" f32 lbl_8054179C;
extern "C" void* fn_80310DE8(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        *(void**)this_ = lbl_804AAAE8;
        __dt__5ActorFv(this_, 0);
        if (freeFlag > 0) {
            operator delete(this_);
        }
    }
    return this_;
}

extern "C" void fn_80310E48(void* this_) {
    Map_SetTileAndSetFlagAtPosition(lbl_8053AC98, (u8*)this_ + 0xc, 0, *(u32*)((u8*)this_ + 4), 0x10);
    *(s32*)((u8*)this_ + 0x234) = -1;
    *(s32*)((u8*)this_ + 0x230) = 0;
}

extern "C" void fn_80310E98(u8* this_) {
    if (*(s32*)(this_ + 0x230) == 1) {
        Map_SetTileAndSetFlagAtPosition(lbl_8053AC98, this_ + 0xc, 0, *(u32*)(this_ + 4), 0x10);
        Actor_PlaySound(this_, 0x30076, 0);
        *(f32*)(this_ + 0x248) = *(f32*)(this_ + 0xc);
        *(f32*)(this_ + 0x24c) = *(f32*)(this_ + 0x10);
        *(f32*)(this_ + 0x250) = *(f32*)(this_ + 0x14);
        *(u8*)(this_ + 0x254) = 0;
        *(s32*)(this_ + 0x240) = 0x5a;
        *(s32*)(this_ + 0x230) = 2;
    } else if (*(s32*)(this_ + 0x230) == 3) {
        Players_SetGroupHoldMode(*(s32*)(this_ + 0x234), 0);
        *(s32*)(this_ + 0x234) = -1;
        *(s32*)(this_ + 0x230) = 0;
    }
}

extern "C" void fn_80310F50(void* this_, s32 p2, s32 p3, s32 p4) {
    Map_SetTileAndClearFlagAtPosition(lbl_8053AC98, (u8*)this_ + 0xc, 0, *(u32*)((u8*)this_ + 4), 0x30);
    *(s32*)((u8*)this_ + 0x234) = p2;
    *(s32*)((u8*)this_ + 0x238) = p3;
    *(s32*)((u8*)this_ + 0x23c) = p4;
    *(s32*)((u8*)this_ + 0x230) = 1;
}

extern "C" void Gmbl_DrawPrize(u8* prize) {
    // Draw at the animated prize position on both screens, then restore the actor position.
    if (*(s32*)(prize + 0x230) >= 2) {
        Vec savedPos;
        JGeometry::setTVec3f((f32*)(prize + 0xc), (f32*)&savedPos);
        JGeometry::setTVec3f((f32*)(prize + 0x248), (f32*)(prize + 0xc));
        DrawRec rec;
        Mtx scaleMatrix;
        rec.mSubLayer = 1;
        rec.mLayer = 1;
        rec.b1f = 0;
        if (*(s32*)(prize + 0x238) == 4) {
            PSMTXScale(scaleMatrix, lbl_80541798, lbl_80541798, lbl_80541798);
            rec.mMatrix = scaleMatrix;
            Actor_DrawSprite(prize, (void*)lbl_80471460, 0x45a, rec.ids, -1, lbl_8054179C, lbl_8054179C);
            Actor_SyncSpriteToGba(*(void**)(prize + 0x198), *(void**)(prize + 4), prize + 0xc, 0x11, 1, 2, -1, 1, 0, 0);
        } else {
            Actor_DrawSprite(prize, (void*)lbl_80471474, lbl_8047144C[*(s32*)(prize + 0x238)], rec.ids, -1, lbl_8054179C, lbl_8054179C);
            Actor_SyncSpriteToGba(*(void**)(prize + 0x198), *(void**)(prize + 4), prize + 0xc, lbl_8047144C[*(s32*)(prize + 0x238)], 0, 2, -1, 1, 0, 0);
        }
        JGeometry::setTVec3f((f32*)&savedPos, (f32*)(prize + 0xc));
    }
}

extern "C" s32 ResolveLinkedPlayerIndex(s32 h);
extern "C" s32 FindPlayerInBox(f32* box, u32 room, f32 f, s32 flag);
extern "C" s32 Player_GetFacingByIndex(s32 h);
extern "C" u8 IsPlayerCarrying(s32 h);
extern "C" void GetLinkedOrOwnPlayerIndex(s32 h);
extern "C" u32 PlayerIndexToPadChannel(void);
extern "C" void* Pad_GetTriggeredButtons(void* a, u32 b, s32 c);
extern "C" u8 fn_802300EC(s32 h);
extern "C" void fn_802308E0(s32 h);
extern "C" void PlayPlayerSoundByIndex(s32 h, s32 id);
extern "C" void* GetActorPool(void);
extern "C" void* ActorPool_GetByHandle(void* a, s32 b);
extern "C" void Gmbl_OnPrizeCollected(void* a, s32 b);
extern "C" void* GetPlayerPosition(s32 h);
extern "C" void SetPlayerPoseAtPosition(s32 h, void* pos, s32 a, s32 b, s32 c, s32 d, s32 e);
extern "C" void fn_802362C4(s32 h, s32 id);
extern void* gPadState;
// Prize from the gambling game: waits until its owner touches it (state 1), then the
// player holds it up for 90 frames while it rises (state 2), paying out the prize amount.
extern "C" void GmblPrize_Update(u8* this_) {
    switch (*(s32*)(this_ + 0x230)) {
    case 0:
        break;
    case 1: {
        f32 box[4];
        box[0] = *(f32*)(this_ + 0x60);
        box[1] = *(f32*)(this_ + 0x64);
        box[2] = *(f32*)(this_ + 0x68);
        box[3] = *(f32*)(this_ + 0x6c);
        box[0] += *(f32*)(this_ + 0xc);
        box[1] += *(f32*)(this_ + 0x10);
        box[2] += *(f32*)(this_ + 0xc);
        box[3] += *(f32*)(this_ + 0x10);
        s32 player = ResolveLinkedPlayerIndex(*(s32*)(this_ + 0x234));
        if (player == FindPlayerInBox(box, *(u32*)(this_ + 4), lbl_805417A0, 0)) {
            if (Player_GetFacingByIndex(player) == 3 && IsPlayerCarrying(player) == 0) {
                GetLinkedOrOwnPlayerIndex(player);
                void* slot = Pad_GetTriggeredButtons(gPadState, PlayerIndexToPadChannel(), 0x100);
                if (slot != 0 && fn_802300EC(player) == 1) {
                    *(s32*)(this_ + 0x234) = player;
                    fn_802308E0(*(s32*)(this_ + 0x234));
                    Map_SetTileAndSetFlagAtPosition(lbl_8053AC98, this_ + 0xc, 0, *(u32*)(this_ + 4), 0x10);
                    PlayPlayerSoundByIndex(*(s32*)(this_ + 0x234), 0x20013);
                    void* gmbl = ActorPool_GetByHandle(GetActorPool(), *(s32*)(this_ + 0x23c));
                    if (gmbl != 0 && *(s32*)((u8*)gmbl + 0x1a0) == 'GMBL') {
                        Gmbl_OnPrizeCollected(gmbl, *(s32*)(this_ + 0x238));
                    }
                    JGeometry::TVec3f playerPos(*(JGeometry::TVec3f*)GetPlayerPosition(*(s32*)(this_ + 0x234)));
                    f32 y = playerPos.y - lbl_805417A4;
                    f32 z = playerPos.z;
                    *(f32*)(this_ + 0x248) = playerPos.x;
                    *(f32*)(this_ + 0x24c) = y;
                    *(f32*)(this_ + 0x250) = z;
                    *(s32*)(this_ + 0x244) = 0;
                    *(u8*)(this_ + 0x254) = 1;
                    SetPlayerPoseAtPosition(*(s32*)(this_ + 0x234), &playerPos, *(s32*)(this_ + 0x244) + 0xed, 0xff, -0x80, -0x80, 1);
                    fn_802362C4(*(s32*)(this_ + 0x234), ((s32*)sGmblPrizeAmounts)[*(s32*)(this_ + 0x238)]);
                    *(s32*)(this_ + 0x240) = 90;
                    *(s32*)(this_ + 0x230) = 2;
                }
            }
        }
        break;
    }
    case 2:
        switch (*(s32*)(this_ + 0x240)) {
        case 0:
            if (*(u8*)(this_ + 0x254) != 0) {
                *(s32*)(this_ + 0x230) = 3;
            } else {
                *(s32*)(this_ + 0x234) = -1;
                *(s32*)(this_ + 0x230) = 0;
            }
            return;
        case 0x48:
            if (*(u8*)(this_ + 0x254) != 0) {
                PlayPlayerSoundByIndex(*(s32*)(this_ + 0x234), 0x10008);
            }
        case 0x4c:
        case 0x50:
            *(f32*)(this_ + 0x24c) = *(f32*)(this_ + 0x24c) - lbl_805417A8;
            if (*(u8*)(this_ + 0x254) != 0) {
                *(s32*)(this_ + 0x244) = *(s32*)(this_ + 0x244) + 1;
                SetPlayerPoseAtPosition(*(s32*)(this_ + 0x234), GetPlayerPosition(*(s32*)(this_ + 0x234)), *(s32*)(this_ + 0x244) + 0xed, 0xff, -0x80, -0x80, 1);
            }
            break;
        }
        *(s32*)(this_ + 0x240) = *(s32*)(this_ + 0x240) - 1;
        break;
    case 3:
        break;
    }
}

extern "C" f32 lbl_805417AC;
extern "C" f32 lbl_805417A4;
extern "C" f32 lbl_805417B0;
extern "C" f32 lbl_805417A0;
extern "C" f32 lbl_805417B4;
extern "C" void fn_80311504(u8* this_) {
    JGeometry::TVec3f* pos = (JGeometry::TVec3f*)(this_ + 0xc);
    pos->x += 8.0f;
    pos->y += 12.0f;
    *(f32*)(this_ + 0x60) = -6.0f;
    *(f32*)(this_ + 0x64) = 0.0f;
    *(f32*)(this_ + 0x68) = 6.0f;
    *(f32*)(this_ + 0x6c) = 6.0f;
    *(s32*)(this_ + 0x230) = 0;
    *(s32*)(this_ + 0x234) = -1;
    *(s32*)(this_ + 0x238) = 0;
    *(s32*)(this_ + 0x23c) = -1;
    *(s32*)(this_ + 0x240) = 0;
    *(JGeometry::TVec3f*)(this_ + 0x248) = *pos;
    *(u8*)(this_ + 0x254) = 0;
    *(s32*)(this_ + 0x244) = 0;
}

#include "JSystem/JAudio/JASFakeMatchFSA.h"
