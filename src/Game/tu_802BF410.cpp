#include "Game/Actor.h"

extern "C" void* GetAreaManager(void);
extern "C" void MapData_SetTile(void* mgr, s32 id, s32 n, s32 flag);
extern "C" void* gGraphicsMgr;
static const u16 sTileFlags[] = {0x20, 0x360, 0x370, 0x361, 0x371};
static const u16 sUpperTiles[] = {0x18, 0x19, 0x1a, 0x1b, 0x1c, 0x1d, 0x1e, 0x1f, 0xa0, 0xa1, 0xa2, 0xa3, 0xfff};
static const u16 sLowerTiles[] = {0x28, 0x29, 0x2a, 0x2b, 0x2c, 0x2d, 0x2e, 0x2f, 0xb0, 0xb1, 0xb2, 0xb3, 0x100f};
static const u16 sTilePairs[][2] = {{0, 0}, {0, 0}, {0x18, 0x28}, {0x19, 0x29}, {0x1a, 0x2a}, {0x1b, 0x2b}, {0x1c, 0x2c}, {0x1d, 0x2d}, {0x1e, 0x2e}, {0x1f, 0x2f}, {0xa0, 0xb0}, {0xa1, 0xb1}, {0xa2, 0xb2}, {0xa3, 0xb3}, {0xfff, 0x100f}};
extern "C" f32 lbl_80540C30;
extern "C" f32 lbl_80540C34;
extern "C" u16 fn_802D7B34(void* cfg, s32 room, s32 n);
extern "C" void fn_802D7BE8(void* cfg, s32 room, s32 n, s32 k);
extern "C" void Actor_PlayJingle(Actor* this_, s32 state);
extern "C" void SpawnParticleEffect(s32 id, void* pos, f32 scale, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
extern "C" void Actor_PlaySound(Actor* this_, s32 a, s32 b);


extern "C" char lbl_804A8C28[];
extern "C" void __dt__5ActorFv(Actor*, s32);
struct ActorSlots {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual u8 v11();
    virtual void v12();
    virtual u8 v13();
};

extern "C" Actor* fn_802BF410(Actor* p, s16 n) {
    if (p != NULL) {
        *(void**)p = lbl_804A8C28;
        __dt__5ActorFv(p, 0);
        if (n > 0) {
            operator delete(p);
        }
    }
    return p;
}

extern "C" void fn_802BF470(void) {
}

#pragma opt_propagation off
#pragma opt_lifetimes off
// Fires the tile setter once its delay (0x248) has run out: depending on its action (0x234) it
// sets its tile, places a two-tile piece (lower and upper half) or changes the actor's state,
// then plays the effect if asked to and deactivates itself.
extern "C" void TileSetter_Trigger(Actor* this_) {
    u32 layer;
    s32 cell;
    u8* self = (u8*)this_;
    u16 pairIndex;
    u32 lowerTile;
    u8 layerOffset;

    if ((*(u32*)(self + 0x90) >> 27) != 0) {
        if (((ActorSlots*)this_)->v11() != 1) {
            return;
        }
    }
    if (*(s32*)(self + 0x248) == 0) {
        switch (*(s32*)(self + 0x234)) {
        case 0:
            MapData_SetTile(*(void**)((u8*)gGraphicsMgr + 0x20), *(s32*)(self + 0x4), *(s32*)(self + 0x24c), 0x30);
            break;
        case 1:
            MapData_SetTile(*(void**)((u8*)gGraphicsMgr + 0x20), *(s32*)(self + 0x4), *(s32*)(self + 0x24c),
                        sTileFlags[*(s32*)(self + 0x23c)]);
            break;
        case 2: {
            cell = *(s32*)(self + 0x4);
            layer = 8;
            if (cell < 8) {
                layer = 1;
            }
            pairIndex = fn_802D7B34(GetAreaManager(), cell + 1, *(s32*)(self + 0x254));
            cell = *(s32*)(self + 0x24c);
            if (pairIndex == 0) {
                lowerTile = sLowerTiles[*(s32*)(self + 0x240)];
                if (lowerTile < 0xa0) {
                    fn_802D7BE8(GetAreaManager(), *(s32*)(self + 0x4), *(s32*)(self + 0x254), lowerTile - 0x26);
                } else {
                    fn_802D7BE8(GetAreaManager(), *(s32*)(self + 0x4), *(s32*)(self + 0x254), lowerTile - 0xa6);
                }
                layerOffset = layer;
                MapData_SetTile(*(void**)((u8*)gGraphicsMgr + 0x20), *(s32*)(self + 0x4) + layerOffset, cell,
                            sLowerTiles[*(s32*)(self + 0x240)]);
                // the cell above, across the 16x16 block boundary if needed
                if ((cell & 0x100) != ((cell - 0x10) & 0x100)) {
                    cell -= 0x110;
                } else {
                    cell -= 0x10;
                }
                MapData_SetTile(*(void**)((u8*)gGraphicsMgr + 0x20), *(s32*)(self + 0x4) + layerOffset, cell,
                            sUpperTiles[*(s32*)(self + 0x240)]);
            } else {
                MapData_SetTile(*(void**)((u8*)gGraphicsMgr + 0x20), *(s32*)(self + 0x4) + (u8)layer, cell,
                            sTilePairs[pairIndex][1]);
                if ((cell & 0x100) != ((cell - 0x10) & 0x100)) {
                    cell -= 0x110;
                } else {
                    cell -= 0x10;
                }
                MapData_SetTile(*(void**)((u8*)gGraphicsMgr + 0x20), *(s32*)(self + 0x4) + (u8)layer, cell,
                            sTilePairs[pairIndex][0]);
            }
            MapData_SetTile(*(void**)((u8*)gGraphicsMgr + 0x20), *(s32*)(self + 0x4), *(s32*)(self + 0x24c), 0x17);
            break;
        }
        case 3:
            switch (*(s32*)(self + 0x244)) {
            case 0:
            case 3:
                Actor_PlayJingle(this_, 3);
                break;
            case 1:
                Actor_PlayJingle(this_, 0x42);
                break;
            case 2:
                Actor_PlayJingle(this_, 6);
                break;
            case 4:
                Actor_PlayJingle(this_, 0x61);
                break;
            case 5:
                Actor_PlayJingle(this_, 0x61);
                this_->detach();
                break;
            }
            break;
        }

        if (self[0x260] != 0) {
            SpawnParticleEffect(*(s32*)(self + 0x4), self + 0xc, lbl_80540C30, 0x564, 0, 0, 0, 0, 1);
            SpawnParticleEffect(*(s32*)(self + 0x4), self + 0xc, lbl_80540C34, 0x503, 1, 0, 0, 0, 1);
            Actor_PlaySound(this_, 0x30003, 0);
        }
        self[0x11c] = 0;
    } else {
        *(s32*)(self + 0x248) -= 1;
    }
}
#pragma opt_lifetimes reset
#pragma opt_propagation reset
extern "C" void* GetAreaManager(void);
extern "C" void fn_802D4874(void* cfg, s32 room, u16 tile, void* a, void* b);
extern "C" void fn_802D4768(void* cfg, s32 room, u16 tile, void* a, void* b);
extern "C" u8 fn_802D4ADC(void* cfg, s32 room, u16 tile);
extern "C" void MapData_SetTile(void* mgr, s32 id, s32 n, s32 flag);
extern "C" s32 Map_GetTileIndexAtPosition(f32* pos, s32 n);
extern "C" void* gGraphicsMgr;
extern "C" f32 lbl_80540C30;
extern "C" f32 lbl_80540C34;
extern "C" u16 fn_802D7B34(void* cfg, s32 room, s32 n);
extern "C" void fn_802D7BE8(void* cfg, s32 room, s32 n, s32 k);
extern "C" void Actor_PlayJingle(Actor* this_, s32 state);
extern "C" void SpawnParticleEffect(s32 id, void* pos, f32 scale, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
extern "C" void Actor_PlaySound(Actor* this_, s32 a, s32 b);
extern "C" void fn_802BF7CC(Actor* this_) {
    u8* self = (u8*)this_;
    f32 pos[2];
    f32 y;

    *(u32*)(self + 0x234) = *(u32*)(self + 0x90) & 0x3f;
    *(u32*)(self + 0x238) = (*(u32*)(self + 0x90) >> 6) & 0xf;
    *(u32*)(self + 0x23c) = (*(u32*)(self + 0x90) >> 10) & 0xf;
    *(u32*)(self + 0x240) = (*(u32*)(self + 0x90) >> 14) & 0xf;
    *(u32*)(self + 0x244) = (*(u32*)(self + 0x90) >> 18) & 0xf;
    if ((*(u32*)(self + 0x90) & 0x4000000) != 0) {
        self[0x260] = 1;
    } else {
        self[0x260] = 0;
    }
    y = *(f32*)(self + 0x10);
    pos[0] = *(f32*)(self + 0xc);
    pos[1] = y;
    *(s32*)(self + 0x24c) = Map_GetTileIndexAtPosition(pos, *(s32*)(self + 0x4));
    *(s32*)(self + 0x248) = 0;

    switch (*(s32*)(self + 0x234)) {
    case 0:
        fn_802D4874(GetAreaManager(), *(s32*)(self + 0x4), (u16)*(s32*)(self + 0x24c), self + 0x250, self + 0x258);
        if (fn_802D4ADC(GetAreaManager(), *(s32*)(self + 0x4), (u16)*(s32*)(self + 0x24c)) == 1) {
            MapData_SetTile(*(void**)((u8*)gGraphicsMgr + 0x20), *(s32*)(self + 0x4), *(s32*)(self + 0x24c), 0x10);
            self[0x11c] = 0;
        }
        break;
    case 2:
        fn_802D4768(GetAreaManager(), *(s32*)(self + 0x4) + 1, (u16)*(s32*)(self + 0x24c), self + 0x250, self + 0x258);
        break;
    case 3:
        if (*(s32*)(self + 0x244) == 0) {
            *(s32*)(self + 0x248) = 0x32;
        }
        break;
    }

    if (self[0x11c] != 0) {
        ((ActorSlots*)this_)->v3();
    }
}
#include "JSystem/JAudio/JASFakeMatchFSA.h"
