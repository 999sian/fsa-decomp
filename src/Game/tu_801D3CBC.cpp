#include "Game/RegionalOffsets.h"
#include "types.h"
#define GAME_ACTOR_USE_SDK_VEC
#include "Game/Actor.h"
#include "Game/SinitPoolChain.h"
#include "Game/ItemBase.h"
#include "JSystem/JKernel/JKRFileLoader.h"
#include "dolphin/mtx.h"
#include "JSystem/JGeometry/Vec.h"

extern "C" void Player_DrawWarpFade(void* this_);
extern "C" void fn_801D3DAC(void* this_, void* p2);
extern "C" bool IsGbaRoom(s32 id);
extern "C" void Area_TvToGbaPos(void* src, void* dst);
extern "C" void Actor_SyncSpriteToGba(s32 a, s32 b, void* c, s32 d, s32 e, s32 f, s32 g, s32 h, s32 i, s32 j);
extern "C" void fn_801D3CBC(void* this_) {
    s32 state = *(s32*)((u8*)this_ + 0x248);
    u8 buf[16];
    s32 arg;

    switch (state) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 0xd:
        return;
    case 0x17:
        if ((*(u32*)((u8*)this_ + 0x524) & 0x200) != 0) {
            Player_DrawWarpFade(this_);
        }
        return;
    }

    arg = *(s32*)((u8*)this_ + 0x348);
    switch (state) {
    case 0x18:
    case 0x19:
    case 0x1a:
        arg = *(s32*)((u8*)this_ + 0x98) + 0x3c;
        break;
    }
    fn_801D3DAC(this_, (void*)arg);
    if ((*(u32*)((u8*)this_ + 0x230) & 0x10000) != 0 && !IsGbaRoom(*(s32*)((u8*)this_ + 4))) {
        Area_TvToGbaPos((u8*)this_ + 0xc, buf);
        Actor_SyncSpriteToGba(*(s32*)((u8*)this_ + 0x198), 8, buf, 0x176, 0, 2, -1, 0, 0, 0);
    }
}

extern "C" void* GetAreaManager();
extern "C" void Actor_DrawShadow(s32 idx, f32* pos, u8* p3, u32 mask, u8* p5, u32 p6, u8* p7);
extern "C" void Actor_DrawSpriteShadow(u8* a, void* b, u8* c, u8* d);
extern "C" void Area_GbaToTvPos(void* a, u8* b);
extern "C" void Map_DrawSpriteFrame(void* mgr, void* pos, void* name, void* p3, void* rec, f32 f1, f32 f2);
extern "C" void Actor_DrawSprite(void* a, void* p2, void* p3, const void* p4, u32 p5, f32 f6, f32 f7);
extern "C" void Actor_SyncSmallSpriteToGba(void* h, s32 room, void* pos, void* p3, u32 a, u32 b, u32 c, u32 k);
extern u8 lbl_80469488[];
extern s32 lbl_8053EDF8;
extern s32 lbl_8053EDFC;
extern f32 lbl_8053F0A0;
extern f32 lbl_8053F0A4;
extern void* gGameContext;
extern void* gGraphicsMgr;

// Draws the player sprite, crossfades sprite variants during transitions, and updates the GBA representation.
extern "C" void fn_801D3DAC(void* __restrict player, void* spriteFrame) {
    DrawRec draw;
    u8 gbaPosition[12];
    s32 room;
    u8* roomManager;

    draw.w30 = 0xe;
    draw.b2e = 0x40;
    room = *(s32*)((u8*)player + 4);
    roomManager = (u8*)GetAreaManager();
    if (roomManager[room + 0x131df] != 0) {
        draw.b1f = 0;
    }
    s32 playerType = *(s32*)((u8*)player + 0x560);
    if (playerType != 4 && (*(s32*)((u8*)player + 0x248) == 8 || *(s32*)((u8*)player + 0x248) == 9)) {
        if (*(s32*)((u8*)player + 0x248) == 8) {
            ((u8*)&draw.w10)[3] = 0xff;
        } else {
            ((u8*)&draw.w10)[3] = (u8)(s32)(lbl_8053F0A0 - (lbl_8053F0A0 * (f32)*(s32*)((u8*)player + 0x24c)) / (f32)lbl_8053EDF8);
        }
        if (((u8*)&draw.w10)[3] != 0) {
            Actor_DrawSprite(player, lbl_80469488, spriteFrame, &draw, 7, lbl_8053F0A4, lbl_8053F0A4);
        }
        s32 spriteVariant = *(s32*)((u8*)player + 0x560);
        spriteVariant += 0xc;
        draw.ids[7] = spriteVariant;
        if (*(s32*)((u8*)player + 0x248) == 8) {
            ((u8*)&draw.w10)[3] = (u8)(s32)((lbl_8053F0A0 * (f32)*(s32*)((u8*)player + 0x24c)) / (f32)lbl_8053EDFC);
        } else {
            ((u8*)&draw.w10)[3] = 0xff;
        }
        if (((u8*)&draw.w10)[3] != 0) {
            Actor_DrawSprite(player, lbl_80469488, spriteFrame, &draw, 7, lbl_8053F0A4, lbl_8053F0A4);
        }
    } else {
        if (playerType != 4 && *(s32*)((u8*)player + 0x248) > 8 && *(s32*)((u8*)player + 0x248) != 0x29) {
            draw.ids[7] = playerType + 0xc;
        }
        if (*(s32*)((u8*)player + 0x248) == 0x10) {
            if (*(u32*)((u8*)player + 0x138) == 0) {
                Actor_DrawShadow(*(s32*)((u8*)player + 4), (f32*)((u8*)player + 0xc), draw.ids, 7, lbl_80469488, (u32)spriteFrame, NULL);
            }
            if (*(s32*)((u8*)player + 4) < 8) {
                JKRFileLoader* resourceLoader = *(JKRFileLoader**)((u8*)gGameContext + GAME_UI_ARCHIVE);
                void* spriteResource = resourceLoader->getResource('SOB ', (const char*)lbl_80469488);
                Map_DrawSpriteFrame(*(void**)((u8*)gGraphicsMgr + 0x20), (u8*)player + 0xc, spriteResource, spriteFrame, &draw, lbl_8053F0A4, lbl_8053F0A4);
            }
            if (*(s32*)((u8*)player + 4) == 8) {
                Area_GbaToTvPos((u8*)player + 0xc, gbaPosition);
                Actor_DrawSpriteShadow(lbl_80469488, spriteFrame, gbaPosition, draw.ids);
            }
        } else {
            Actor_DrawSprite(player, lbl_80469488, spriteFrame, &draw, 7, lbl_8053F0A4, lbl_8053F0A4);
        }
    }
    u32 gbaPlayerType = *(u32*)((u8*)player + 0x560) & 0xff;
    if (*(s32*)((u8*)player + 0x248) == 0x29) {
        gbaPlayerType = 4;
    }
    Actor_SyncSmallSpriteToGba(*(void**)((u8*)player + 0x198), *(s32*)((u8*)player + 4), (u8*)player + 0xc, spriteFrame, 0, 1, 0, gbaPlayerType);
}

extern s32 lbl_8053EE00;
extern "C" u16 getMapCellType(void* pos, s32 room);
extern "C" u16 getMapTileId(void* pos, s32 room);
#pragma opt_propagation off
// Player transition overlay (state 0x17): when the player stands on tile 0x9b/0x9c, draws
// the fading TV-side sprite at the player (heading to a GBA room) or at the stored
// destination, fading in or out with the transition timer.
extern "C" void Player_DrawWarpFade(void* __restrict player) {
    f32 pos[3];
    s32 frame;
    s32 alpha;
    u8 onWarpTile;
    u16 tile;

    pos[0] = 0.0f;
    pos[1] = 0.0f;
    pos[2] = 0.0f;
    onWarpTile = FALSE;
    if (IsGbaRoom(*(s32*)((u8*)player + 0x56c))) {
        f32 z, y, x;
        x = *(f32*)((u8*)player + 0xc);
        y = *(f32*)((u8*)player + 0x10);
        z = *(f32*)((u8*)player + 0x14);
        alpha = (s32)(lbl_8053F0A0 * (f32)*(s32*)((u8*)player + 0x24c) * (lbl_8053F0A4 / (f32)lbl_8053EE00));
        frame = 0x3e;
        pos[0] = x;
        pos[1] = y;
        pos[2] = z;
    } else {
        f32 z, y, x;
        x = *(f32*)((u8*)player + 0x570);
        y = *(f32*)((u8*)player + 0x574);
        z = *(f32*)((u8*)player + 0x578);
        alpha = (s32)(lbl_8053F0A0 - (lbl_8053F0A0 * (f32)*(s32*)((u8*)player + 0x24c)) * (lbl_8053F0A4 / (f32)lbl_8053EE00));
        frame = 0x3f;
        pos[0] = x;
        pos[1] = y;
        pos[2] = z;
    }

    if (getMapCellType(pos, 0) == 1) {
        tile = getMapTileId(pos, 0);
        switch (tile) {
        case 0x9b:
        case 0x9c:
            onWarpTile = TRUE;
            break;
        }
    }

    if (onWarpTile && (u8)alpha) {
        DrawRec rec;
        s32 room;
        u8* roomManager;

        rec.w30 = 0xe;
        rec.b2e = 0;
        ((u8*)&rec.w10)[3] = alpha;
        room = *(s32*)((u8*)player + 4);
        roomManager = (u8*)GetAreaManager();
        if (roomManager[room + 0x131df] != 0) {
            rec.b1f = 0;
        }
        if (*(s32*)((u8*)player + 0x560) != 4) {
            rec.ids[7] = *(s32*)((u8*)player + 0x560) + 0xc;
        }
        {
            JKRFileLoader* resourceLoader = *(JKRFileLoader**)((u8*)gGameContext + GAME_UI_ARCHIVE);
            void* spriteResource = resourceLoader->getResource('SOB ', (const char*)lbl_80469488);
            Map_DrawSpriteFrame(*(void**)((u8*)gGraphicsMgr + 0x20), pos, spriteResource, (void*)frame, &rec, lbl_8053F0A4, lbl_8053F0A4);
        }
    }
}

// SinitPoolChain.h makes MWCC initialize each shared JAS pool once and register its destructor.
void __sinit_tu_801D3CBC_cpp(void) {}

#pragma opt_propagation reset
