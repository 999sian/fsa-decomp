#define GAME_ACTOR_USE_SDK_VEC
#include "Game/RegionalOffsets.h"
#include "JSystem/JGeometry/Box.h"
#include "Game/Actor.h"
#include "JSystem/JMath/JMath.h"

extern "C" u8 isRoomSwitchSet(void*, s32);
extern "C" void Players_RegisterArea(void*, s32, void*);
extern "C" void Players_OfferInteractionInArea(f32*, s32, void*, s32, s32);
extern "C" void fn_8022FF8C(s32, f32*, s32, void*, s32, s32);
extern "C" s32 Talk_GetRequestingPlayer(void*);
extern "C" u8 fn_802300EC(void);
extern "C" u16 getMapTileId(f32*, s32);
extern "C" u8 Msg_TryShowForPlayer(s32, s32, void*, s32, void*, s32);
extern "C" u8 Talk_IsFinished(s32, void*);
extern "C" void PlayMenuSound(void*, s32, s32);
extern "C" void Map_SetTileAndSetFlagAtPosition(void*, void*, s32, s32, s32);
extern "C" const f32 lbl_805417B8;
extern "C" const f32 lbl_805417BC;
extern "C" const f32 lbl_805417C0;
extern "C" const f32 lbl_805417C4;
extern "C" const f32 lbl_805417C8;
extern "C" const f32 lbl_805417CC;
extern "C" const f32 lbl_805417D0;
extern "C" void* gGameContext;
extern "C" void* gSoundMgr;
extern "C" void* lbl_8053AC98;
extern "C" const f32 lbl_805417E0;


extern "C" char lbl_804AAB40[];
extern "C" void __dt__5ActorFv(Actor*, s32);
extern "C" char lbl_80471488[];
extern "C" void Actor_DrawSprite(void*, void*, s32, s32, s32, f32, f32);
extern "C" void Actor_SyncSpriteToGba(void*, s32, void*, s32, s32, s32, s32, s32, s32, s32);
extern "C" void* gHud;
extern "C" void* GetAreaManager(void);
extern "C" void setRoomSwitch(void*, s32, s32, s32);
extern "C" u8 fn_8023A97C(s32 i, void* area, s32 b, f32* pos);
extern "C" u16 fn_80226998(f32* pos, s32 room);
extern "C" u8 isSamePlayerGroup(s32 i, s32 b);
extern "C" s32 GetPlayerFormation(s32 i);
extern "C" void Hud_ShowMessage(void* mgr, s32 id, s32 arg, s32 flag);
extern "C" u32 __cvt_fp2unsigned(f64);

// Advances the game's random seed (at +0xb4) and returns a value in [0, 1).
static inline f32 tuRandom(u8* game, u32 multiplier) {
    union { f32 f; u32 u; } value;
    *(u32*)(game + GAME_RNG_SEED) = *(u32*)(game + GAME_RNG_SEED) * multiplier + 0x3c6ef35f;
    value.u = (*(u32*)(game + GAME_RNG_SEED) >> 9) | 0x3f800000;
    return value.f - 1.0f;
}

static inline void tuPlayerMessage(u8* p, s32 id, s32 player) {
    if (player == *(s32*)(p + 0x250) ||
        (isSamePlayerGroup(player, *(s32*)(p + 0x250)) && GetPlayerFormation(player) == 4)) {
        Hud_ShowMessage(gHud, id, player, 0);
    }
}
// Gives players directional hints until they reach the target tile, then sets the room flag.
extern "C" void fn_8031179C(u8* actor) {
    s32 playerIndex = 0;
    f32 playerCenter[2];
    do {
        if (fn_8023A97C(playerIndex, actor + 0x230, 0, playerCenter) && fn_80226998(playerCenter, 0) == 0x1b0) {
            if (*(actor + 0x259) == 0) {
                tuPlayerMessage(actor, 0x826, *(s32*)(actor + 0x250));
            } else {
                s32 tileDeltaX = ((__cvt_fp2unsigned(playerCenter[0]) & 0xfffffff0) + 8) - (s32)*(f32*)(actor + 0x240);
                s32 tileDeltaY = ((__cvt_fp2unsigned(playerCenter[1]) & 0xfffffff0) + 8) - (s32)*(f32*)(actor + 0x244);
                if (tileDeltaY < -0x30) {
                    tuPlayerMessage(actor, 0x825, playerIndex);
                } else if (tileDeltaY > 0x30) {
                    tuPlayerMessage(actor, 0x826, playerIndex);
                } else if (tileDeltaX < -0x30) {
                    tuPlayerMessage(actor, 0x827, playerIndex);
                } else if (tileDeltaX > 0x30) {
                    tuPlayerMessage(actor, 0x828, playerIndex);
                } else if (tileDeltaY < -0x10) {
                    tuPlayerMessage(actor, 0x829, playerIndex);
                } else if (tileDeltaY > 0x10) {
                    tuPlayerMessage(actor, 0x82a, playerIndex);
                } else if (tileDeltaX < -0x10) {
                    tuPlayerMessage(actor, 0x82b, playerIndex);
                } else if (tileDeltaX > 0x10) {
                    tuPlayerMessage(actor, 0x82c, playerIndex);
                } else if (tileDeltaY < -8) {
                    tuPlayerMessage(actor, 0x82d, playerIndex);
                } else if (tileDeltaY > 8) {
                    tuPlayerMessage(actor, 0x82e, playerIndex);
                } else if (tileDeltaX < -8) {
                    tuPlayerMessage(actor, 0x82f, playerIndex);
                } else if (tileDeltaX > 8) {
                    tuPlayerMessage(actor, 0x830, playerIndex);
                } else {
                    setRoomSwitch(GetAreaManager(), 0x14, 1, 0xff);
                }
            }
        }
        playerIndex++;
    } while (playerIndex < 4);
}

extern "C" void fn_80311C58(void* p) {
    Actor_DrawSprite(p, lbl_80471488, 0x386, 0, 0, lbl_805417C4, lbl_805417C4);
    Actor_SyncSpriteToGba(*(void**)((u8*)p + 0x198), *(s32*)((u8*)p + 4), (u8*)p + 0xc, 0x386, 0, 2, -1, 0, 0, 0);
}

#pragma opt_lifetimes off
// Handle the tile-search encounter, from the initial player interaction to the result dialogue.
extern "C" void fn_80311CD0(Actor* actor) {
    JGeometry::TBox2<f32> bounds;
    JGeometry::TVec3<f32> completedDialogPosition, noTileDialogPosition, introDialogPosition, followupDialogPosition, tilePositionCopy, tilePosition, savedTilePosition;
    f32 tileSize, zero, searchY, searchX, searchMinX, searchMinY, searchEndX, searchEndY;
    s32 row, interactingPlayer, column;
    s32 state;
    bool found;
    bounds.i.x = *(f32*)(((u8*)actor) + 0x60);
    bounds.i.y = *(f32*)(((u8*)actor) + 0x64);
    bounds.f.x = *(f32*)(((u8*)actor) + 0x68);
    bounds.f.y = *(f32*)(((u8*)actor) + 0x6c);
    bounds.addPos(*(JGeometry::TVec2<f32>*)(((u8*)actor)+0xc));
    Players_RegisterArea(&bounds, *(s32*)(((u8*)actor) + 4), *(void**)(((u8*)actor) + 0x198));

    state = *(s32*)(((u8*)actor) + 0x24c);
    switch (state) {
    case 0:
        Players_OfferInteractionInArea(&bounds.i.x, *(s32*)(((u8*)actor) + 4), *(void**)(((u8*)actor) + 0x198), 1, 0);
        interactingPlayer = Talk_GetRequestingPlayer(*(void**)(((u8*)actor) + 0x198));
        if (interactingPlayer < 0) {
            break;
        }
        if (!fn_802300EC()) {
            break;
        }
        if ((u8)isRoomSwitchSet(GetAreaManager(), 0x14)) {
            void* completedDialogHandle=*(void**)(((u8*)actor)+0x198);
            s32 completedDialogRoom=*(s32*)(((u8*)actor)+4);
            completedDialogPosition=*(JGeometry::TVec3<f32>*)(((u8*)actor)+0xc);
            if (Msg_TryShowForPlayer(interactingPlayer, 0x834,completedDialogHandle,completedDialogRoom,&completedDialogPosition, 0x28)) {
                *(s32*)(((u8*)actor) + 0x254) = interactingPlayer;
                *(s32*)(((u8*)actor) + 0x24c) = 3;
            }
            break;
        }
        searchMinX=*(f32*)(((u8*)actor)+0x230);
        searchMinY=*(f32*)(((u8*)actor)+0x234);
        searchEndX=*(f32*)(((u8*)actor)+0x238);
        searchEndY=*(f32*)(((u8*)actor)+0x23c);
        f32 offsetY, offsetX, rangeY, rangeX;
        offsetX=64.0f;
        offsetY=32.0f;
        rangeX=416.0f;
        rangeY=320.0f;
        searchMinX+=offsetX;
        searchMinY+=offsetY;
        searchEndX-=offsetY;
        searchEndY-=offsetY;
        zero=lbl_805417CC;
        tileSize=lbl_805417D0;
        u32 multiplier=0x19660d;
        u8* game1=(u8*)gGameContext;
        searchX=rangeX*tuRandom(game1,multiplier)+searchMinX;
        u8* game2=(u8*)gGameContext;
        searchY=rangeY*tuRandom(game2,multiplier)+searchMinY;
        for (row = 0; row < 0x14; row++) {
            for (column = 0; column < 0x1a; column++) {
                tilePosition.x = searchX;
                tilePosition.y = searchY;
                tilePosition.z = zero;
                if (getMapTileId(&tilePosition.x, 0) == 0x1b0) {
                    tilePosition.x = (f32)(__cvt_fp2unsigned(tilePosition.x) & ~0xf);
                    tilePosition.y = (f32)(__cvt_fp2unsigned(tilePosition.y) & ~0xf);
                    *(f32*)(((u8*)actor) + 0x240) = tilePosition.x;
                    *(f32*)(((u8*)actor) + 0x244) = tilePosition.y;
                    *(f32*)(((u8*)actor) + 0x248) = tilePosition.z;
                    tilePositionCopy = tilePosition;
                    savedTilePosition = tilePositionCopy;
                    u8* manager = (u8*)GetAreaManager()+0x10000;
                    *(f32*)(manager+0x3280)=savedTilePosition.x;
                    *(f32*)(manager+0x3284)=savedTilePosition.y;
                    *(f32*)(manager+0x3288)=savedTilePosition.z;
                    found = true;
                    goto searchDone;
                }
                searchX = searchX + tileSize;
                if (searchX >= searchEndX) {
                    searchX = searchMinX;
                }
            }
            searchY = searchY + tileSize;
            if (searchY >= searchEndY) {
                searchY = searchMinY;
            }
        }
        found=false;
searchDone:
        if (!found) {
            void* noTileDialogHandle=*(void**)(((u8*)actor)+0x198);
            s32 noTileDialogRoom=*(s32*)(((u8*)actor)+4);
            noTileDialogPosition=*(JGeometry::TVec3<f32>*)(((u8*)actor)+0xc);
            if (Msg_TryShowForPlayer(interactingPlayer,0x84f,noTileDialogHandle,noTileDialogRoom,&noTileDialogPosition,0x28)) {
                *(s32*)(((u8*)actor)+0x254)=interactingPlayer;
                *(s32*)(((u8*)actor)+0x24c)=3;
            }
        } else {
            void* introDialogHandle=*(void**)(((u8*)actor)+0x198);
            s32 introDialogRoom=*(s32*)(((u8*)actor)+4);
            introDialogPosition=*(JGeometry::TVec3<f32>*)(((u8*)actor)+0xc);
            if (Msg_TryShowForPlayer(interactingPlayer,0x835,introDialogHandle,introDialogRoom,&introDialogPosition,8)) {
                *(s32*)(((u8*)actor)+0x250)=interactingPlayer;
                *(s32*)(((u8*)actor)+0x24c)=1;
            }
        }
        break;
    case 1:
        fn_8022FF8C(*(s32*)(((u8*)actor) + 0x250), &bounds.i.x, *(s32*)(((u8*)actor) + 4), *(void**)(((u8*)actor) + 0x198), 1, 0);
        if (Talk_IsFinished(*(s32*)(((u8*)actor) + 0x250), *(void**)(((u8*)actor) + 0x198))) {
            *(f32*)(((u8*)actor) + 0x240) = *(f32*)(((u8*)actor) + 0x240) + lbl_805417E0;
            *(f32*)(((u8*)actor) + 0x244) = *(f32*)(((u8*)actor) + 0x244) + lbl_805417E0;
            ((u8*)actor)[0x258] = 0;
            ((u8*)actor)[0x259] = 1;
            *(s32*)(((u8*)actor) + 0x24c) = 2;
        }
        break;
    case 2:
        if ((u8)isRoomSwitchSet(GetAreaManager(),0x14)==0) {
            fn_8031179C(((u8*)actor));
        } else if (((u8*)actor)[0x25a]==0) {
            Map_SetTileAndSetFlagAtPosition(lbl_8053AC98,((u8*)actor)+0x240,0,0,0x7a);
            PlayMenuSound(gSoundMgr,3,-1);
            ((u8*)actor)[0x25a]=1;
        }
        if (((u8*)actor)[0x258] == 0) {
            Players_OfferInteractionInArea(&bounds.i.x, *(s32*)(((u8*)actor) + 4), *(void**)(((u8*)actor) + 0x198), 1, 0);
            s32 player = Talk_GetRequestingPlayer(*(void**)(((u8*)actor) + 0x198));
            if (player < 0) {
                break;
            }
            if (!fn_802300EC()) {
                break;
            }
            s32 message;
            if (isSamePlayerGroup(player,*(s32*)(((u8*)actor)+0x250))) {
                if ((u8)isRoomSwitchSet(GetAreaManager(),0x14)) message=0x834;
                else message=0x832;
            } else message=0x833;
            void* followupDialogHandle=*(void**)(((u8*)actor)+0x198);
            s32 followupDialogRoom=*(s32*)(((u8*)actor)+4);
            followupDialogPosition=*(JGeometry::TVec3<f32>*)(((u8*)actor)+0xc);
            if (Msg_TryShowForPlayer(player,message,followupDialogHandle,followupDialogRoom,&followupDialogPosition,8)) {
                *(s32*)(((u8*)actor)+0x254)=player;
                ((u8*)actor)[0x258]=1;
            }
        } else {
            fn_8022FF8C(*(s32*)(((u8*)actor) + 0x254), &bounds.i.x, *(s32*)(((u8*)actor) + 4), *(void**)(((u8*)actor) + 0x198), 1, 0);
            if (Talk_IsFinished(*(s32*)(((u8*)actor) + 0x254), *(void**)(((u8*)actor) + 0x198))) {
                *(s32*)(((u8*)actor) + 0x254) = -1;
                ((u8*)actor)[0x258] = 0;
            }
        }
        break;
    case 3:
        fn_8022FF8C(*(s32*)(((u8*)actor) + 0x254), &bounds.i.x, *(s32*)(((u8*)actor) + 4), *(void**)(((u8*)actor) + 0x198), 1, 0);
        if (Talk_IsFinished(*(s32*)(((u8*)actor) + 0x254), *(void**)(((u8*)actor) + 0x198))) {
            *(s32*)(((u8*)actor) + 0x254) = -1;
            *(s32*)(((u8*)actor) + 0x24c) = 0;
        }
        break;
    }
}
#pragma opt_lifetimes reset
extern "C" Actor* fn_803122F8(Actor* p, s16 n) {
    if (p) {
        *(void**)p = lbl_804AAB40;
        __dt__5ActorFv(p, 0);
        if (n > 0) {
            operator delete(p);
        }
    }
    return p;
}

extern "C" void* GetAreaManager(void);
extern "C" u8 isRoomSwitchSet(void*, s32);
extern "C" void setRoomSwitch(void*, s32, s32, s32);
extern "C" void Map_SetTileAndSetFlagAtPosition(void*, void*, s32, s32, s32);
extern "C" void* lbl_8053AC98;
extern "C" const f32 lbl_805417E4;
extern "C" void fn_80312358(Actor* p) {
    void* base;
    *(f32*)((u8*)p + 0x60) = lbl_805417E4;
    *(f32*)((u8*)p + 0x64) = lbl_805417E4;
    *(f32*)((u8*)p + 0x68) = lbl_805417E0;
    *(f32*)((u8*)p + 0x6c) = lbl_805417E0;
    base = GetAreaManager();
    *(JGeometry::TBox2<f32>*)((u8*)p + 0x230) = *(JGeometry::TBox2<f32>*)((u8*)base + 0xcc);
    *(f32*)((u8*)p + 0x240) = *(f32*)((u8*)p + 0xc);
    *(f32*)((u8*)p + 0x244) = *(f32*)((u8*)p + 0x10);
    *(f32*)((u8*)p + 0x248) = *(f32*)((u8*)p + 0x14);
    *(s32*)((u8*)p + 0x24c) = 0;
    *(s32*)((u8*)p + 0x250) = -1;
    *(s32*)((u8*)p + 0x254) = -1;
    *((u8*)p + 0x258) = 0;
    *((u8*)p + 0x259) = 0;
    *((u8*)p + 0x25a) = 0;
    base = GetAreaManager();
    if ((u8)isRoomSwitchSet(base, 0x14) != 0) {
        base = GetAreaManager();
        Map_SetTileAndSetFlagAtPosition(lbl_8053AC98, (u8*)base + 0x13280, 0, 0, 0x7a);
    } else {
        base = GetAreaManager();
        setRoomSwitch(base, 0x15, 0, 0xff);
    }
}

#include "JSystem/JAudio/JASFakeMatchFSA.h"

