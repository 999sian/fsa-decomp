#define GAME_ACTOR_USE_SDK_VEC
#include "Game/RegionalOffsets.h"
#include "Game/Actor.h"
#include "JSystem/JGeometry/Vec.h"
#include "Game/ItemBase.h"
#include "Game/SinitPoolChain.h"

extern "C" u8* gGameContext;
extern "C" u8* gGraphicsMgr;
extern "C" char lbl_8046ADF0[];
extern "C" const f32 lbl_8053FFD8;
extern "C" void Map_DrawSpriteFrame(void* mgr, void* pos, void* res, s32 id, f32 sx, f32 sy, struct SobDrawParam* prm);
extern "C" void Actor_SyncSpriteToGba(void* p, s32 room, void* pos, s32 id, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);

extern "C" f32* GetPlayerPosition(u32 idx);

struct SobResMgr {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void* getRes(u32 type, const char* name);
};

struct SobDrawParam {
    SobDrawParam() : m40(-1), m44(-1) {
        for (u8 i = 0; i < 16; i++) {
            mIdx[i] = i;
        }
    }
    void reset() {
        m40 = -1;
        m44 = 0;
        mMtx = NULL;
        m4C = 0;
        m4D = 0;
        m4E = 0;
        m4F = 1;
        m50 = 1;
        m51 = 0;
        m52 = 0;
        m53 = 0;
        m54 = 0;
        m55 = 0;
        m56 = 1;
        m58 = 3;
        m5C = 1;
        m5D = 0;
        m5E = 0;
        m60 = -1;
        m64 = 0;
        m68 = 2;
    }
    u8 mIdx[16];
    s32 m40;
    s32 m44;
    f32 (*mMtx)[4];
    u8 m4C, m4D, m4E, m4F, m50, m51, m52, m53, m54, m55, m56;
    s32 m58;
    u8 m5C, m5D, m5E;
    s32 m60;
    s32 m64;
    s32 m68;
};

static inline void drawSob(s32 room, const JGeometry::TVec3<f32>& pos, s32 id, void* prm) {
    if (room < 8) {
        void* res = (*(SobResMgr**)(gGameContext + GAME_UI_ARCHIVE))->getRes('SOB ', lbl_8046ADF0);
        Map_DrawSpriteFrame(*(void**)(gGraphicsMgr + 0x20), (void*)&pos, res, id, lbl_8053FFD8, lbl_8053FFD8, (SobDrawParam*)prm);
    }
}

static inline void syncSob(u8* p, s32 flag) {
    Actor_SyncSpriteToGba(*(void**)(p + 0x198), *(s32*)(p + 4), p + 0xc, *(s32*)(p + 0x234), 0, 1, -1, flag, 0, 0);
}



extern "C" char lbl_804A6E20[];
extern "C" void __dt__5ActorFv(Actor*, s32);
extern "C" Actor* fn_8022979C(Actor* p, s16 n) {
    if (p != NULL) {
        *(void**)p = lbl_804A6E20;
        __dt__5ActorFv(p, 0);
        if (n > 0) {
            operator delete(p);
        }
    }
    return p;
}

#pragma opt_propagation off
extern "C" void fn_802297FC(Actor* this_) {
    u8* p = (u8*)this_;
    JGeometry::TVec3<f32>* pos;
    s32 id;
    DrawRec prm;
    switch ((*(u32*)(p + 0x90) >> 2) & 0x3f) {
    case 0:
        id = *(s32*)(p + 0x234);
        pos = (JGeometry::TVec3<f32>*)(p + 0xc);
        drawSob(*(s32*)(p + 4), *pos, id, 0);
        syncSob(p, 1);
        break;
    case 1:
        id = *(s32*)(p + 0x234);
        pos = (JGeometry::TVec3<f32>*)(p + 0xc);
        drawSob(*(s32*)(p + 4), *pos, id, 0);
        syncSob(p, 0);
        break;
    case 2:
        id = *(s32*)(p + 0x234);
        pos = (JGeometry::TVec3<f32>*)(p + 0xc);
        drawSob(*(s32*)(p + 4), *pos, id, 0);
        syncSob(p, 1);
        break;
    case 3:
        id = *(s32*)(p + 0x234);
        pos = (JGeometry::TVec3<f32>*)(p + 0xc);
        drawSob(*(s32*)(p + 4), *pos, id, 0);
        syncSob(p, 1);
        break;
    case 4:
    case 14:
        id = *(s32*)(p + 0x234);
        pos = (JGeometry::TVec3<f32>*)(p + 0xc);
        drawSob(*(s32*)(p + 4), *pos, id, 0);
        syncSob(p, 1);
        break;
    case 6:
    case 7:
    case 8:
    case 9:
        prm.b1c = 2;
        prm.b2d = 1;
        id = *(s32*)(p + 0x234);
        pos = (JGeometry::TVec3<f32>*)(p + 0xc);
        drawSob(*(s32*)(p + 4), *pos, id, &prm);
        syncSob(p, 1);
        break;
    case 10:
        id = *(s32*)(p + 0x234);
        pos = (JGeometry::TVec3<f32>*)(p + 0xc);
        drawSob(*(s32*)(p + 4), *pos, id, 0);
        syncSob(p, 1);
        break;
    case 11:
        id = *(s32*)(p + 0x234);
        pos = (JGeometry::TVec3<f32>*)(p + 0xc);
        drawSob(*(s32*)(p + 4), *pos, id, 0);
        syncSob(p, 1);
        break;
    case 12:
        id = *(s32*)(p + 0x234);
        pos = (JGeometry::TVec3<f32>*)(p + 0xc);
        drawSob(*(s32*)(p + 4), *pos, id, 0);
        syncSob(p, 1);
        break;
    case 13:
        id = *(s32*)(p + 0x234);
        pos = (JGeometry::TVec3<f32>*)(p + 0xc);
        drawSob(*(s32*)(p + 4), *pos, id, 0);
        syncSob(p, 1);
        break;
    case 5:
        break;
    }
}
#pragma opt_propagation reset
extern "C" s32 fn_80237774(u32 idx);
extern "C" s32 gGameSharedState[];
extern "C" u16 getMapCellType(void* pos, u32 room);
extern "C" u8 fn_80239D38(void);
extern "C" u8 fn_80236B50(u32 idx);
extern "C" u8 fn_80236AB4(u32 idx);
extern "C" u8 fn_80235274(u32 idx);
extern "C" void fn_802A20F0(void* mgr, void* pos, u32 idx, u32 room, s32 a, s32 b);
extern "C" void* lbl_8053AC98;
extern "C" const f32 lbl_8046ACC8[][2];
// Offsets of the three rings of splashes, from the inside out.
static const f32 sSplashInner[9][2] = {
    { 0.0f, 0.0f },   { -16.0f, -16.0f }, { 0.0f, -16.0f },
    { 16.0f, -16.0f }, { -16.0f, 0.0f },  { 16.0f, 0.0f },
    { -16.0f, 16.0f }, { 0.0f, 16.0f },   { 16.0f, 16.0f },
};
static const f32 sSplashMiddle[12][2] = {
    { -16.0f, -32.0f }, { 0.0f, -32.0f }, { 16.0f, -32.0f },
    { -32.0f, -16.0f }, { -32.0f, 0.0f }, { -32.0f, 16.0f },
    { 32.0f, -16.0f },  { 32.0f, 0.0f },  { 32.0f, 16.0f },
    { -16.0f, 32.0f },  { 0.0f, 32.0f },  { 16.0f, 32.0f },
};
static const f32 sSplashOuter[16][2] = {
    { -16.0f, -48.0f }, { 0.0f, -48.0f }, { 16.0f, -48.0f },
    { -48.0f, -16.0f }, { -48.0f, 0.0f }, { -48.0f, 16.0f },
    { 48.0f, -16.0f },  { 48.0f, 0.0f },  { 48.0f, 16.0f },
    { -16.0f, 48.0f },  { 0.0f, 48.0f },  { 16.0f, 48.0f },
    { 32.0f, 32.0f },   { 32.0f, -32.0f }, { -32.0f, 32.0f },
    { -32.0f, -32.0f },
};

extern "C" u8 fn_8022FA80(u32 idx);
extern "C" s32 GetLinkedOrOwnPlayerIndex(u32 idx);
extern "C" u8 fn_8037E694(u32 idx);
extern "C" const f32 lbl_8053FFDC;
extern "C" const f32 lbl_8053FFE0;
extern "C" const f32 lbl_8053FFE4;
extern "C" const f32 lbl_8053FFE8;
extern "C" const f32 lbl_8053FFEC;
extern "C" const f32 lbl_8053FFF0;
extern "C" const f32 lbl_8053FFF4;

static inline u8 playerLinkState(u32 idx) {
    s32 slot = GetLinkedOrOwnPlayerIndex(idx);
    return (gGameContext[0x83] >> (slot << 1)) & 3;
}

extern "C" void fn_80229F1C(Actor* this_) {
    u8* p = (u8*)this_;
    u32 idx;
    *(u32*)(p + 0x230) = *(u32*)(p + 0x230) + 1;
    u32 flags = *(u32*)(p + 0x90);
    switch ((flags >> 2) & 0x3f) {
    case 0:
        if (*(u32*)(p + 0x230) <= 2) {
            *(s32*)(p + 0x234) = 0x85;
        } else if (*(u32*)(p + 0x230) <= 4) {
            *(s32*)(p + 0x234) = 0x86;
        } else if (*(u32*)(p + 0x230) <= 6) {
            *(s32*)(p + 0x234) = 0x87;
        } else if (*(u32*)(p + 0x230) <= 8) {
            *(s32*)(p + 0x234) = 0x88;
        } else {
            *(u8*)(p + 0x11c) = 0;
        }
        break;
    case 1: {
        JGeometry::setTVec3f(GetPlayerPosition(flags & 3), (f32*)(p + 0xc));
        *(s32*)(p + 0x234) = ((*(u32*)(p + 0x230) >> 1) & 7) + 0x7d;
        idx = *(u32*)(p + 0x90) & 3;
        s32 r = fn_80237774(idx);
        if (r == gGameSharedState[idx + SHARED_STATE_OFFSET(0xd8) / 4]) {
            *(u8*)(p + 0x11c) = 0;
        }
        break;
    }
    case 2:
        if (*(u32*)(p + 0x230) <= 2) {
            *(s32*)(p + 0x234) = 0x2ab;
        } else if (*(u32*)(p + 0x230) <= 4) {
            *(s32*)(p + 0x234) = 0x2ac;
        } else if (*(u32*)(p + 0x230) <= 6) {
            *(s32*)(p + 0x234) = 0x2ad;
        } else if (*(u32*)(p + 0x230) <= 8) {
            *(s32*)(p + 0x234) = 0x2ae;
        } else if (*(u32*)(p + 0x230) <= 10) {
            *(s32*)(p + 0x234) = 0x2ab;
        } else {
            *(u8*)(p + 0x11c) = 0;
        }
        break;
    case 3: {
        *(f32*)(p + 0x10) -= lbl_8053FFDC;
        *(s32*)(p + 0x234) = 0x1aa;
        u8* rng = gGameContext;
        *(u32*)(rng + GAME_RNG_SEED) = *(u32*)(rng + GAME_RNG_SEED) * 0x19660d + 0x3c6ef35f;
        u32 bits = (*(u32*)(rng + GAME_RNG_SEED) >> 9) | 0x3f800000;
        if ((s32)(lbl_8053FFE0 * (*(f32*)&bits - lbl_8053FFD8)) == 0) {
            *(f32*)(p + 0xc) -= lbl_8053FFDC;
        } else {
            *(f32*)(p + 0xc) += lbl_8053FFDC;
        }
        if (*(f32*)(p + 0x10) < *(f32*)(p + 0x28) - lbl_8053FFE4 || getMapCellType(p + 0xc, *(u32*)(p + 0x4)) != 0x3b) {
            *(u8*)(p + 0x11c) = 0;
        }
        break;
    }
    case 4:
    case 14:
        JGeometry::setTVec3f(GetPlayerPosition(flags & 3), (f32*)(p + 0xc));
        *(f32*)(p + 0x14) += lbl_8053FFE8;
        if (*(u32*)(p + 0x230) >= 0xc) {
            *(u32*)(p + 0x230) = 0;
        }
        *(s32*)(p + 0x234) = (u16)(*(u32*)(p + 0x230) / 3) + 0x1c3;
        if ((s32)((*(u32*)(p + 0x90) >> 2) & 0x3f) == 0xe) {
            *(f32*)(p + 0xc) -= lbl_8053FFEC;
            if (fn_80239D38() || !fn_80236B50(*(u32*)(p + 0x90) & 3) || fn_80236AB4(*(u32*)(p + 0x90) & 3)) {
                *(u8*)(p + 0x11c) = 0;
            }
        } else if (!fn_80235274(*(u32*)(p + 0x90) & 3)) {
            *(u8*)(p + 0x11c) = 0;
        }
        break;
    case 5:
        if (*(u32*)(p + 0x230) == 1) {
            for (s32 i = 0; i < 9; i++) {
                JGeometry::TVec3<f32> pos(*(JGeometry::TVec3<f32>*)(p + 0xc));
                pos.x = pos.x + sSplashInner[i][0];
                pos.y = pos.y + sSplashInner[i][1];
                fn_802A20F0(lbl_8053AC98, &pos, *(u32*)(p + 0x90) & 3, *(u32*)(p + 0x4), 0, 1);
            }
        } else if (*(u32*)(p + 0x230) == 0xb) {
            for (s32 i = 0; i < 12; i++) {
                JGeometry::TVec3<f32> pos(*(JGeometry::TVec3<f32>*)(p + 0xc));
                pos.x = pos.x + sSplashMiddle[i][0];
                pos.y = pos.y + sSplashMiddle[i][1];
                fn_802A20F0(lbl_8053AC98, &pos, *(u32*)(p + 0x90) & 3, *(u32*)(p + 0x4), 0, 1);
            }
        } else if (*(u32*)(p + 0x230) == 0x15) {
            for (s32 i = 0; i < 16; i++) {
                JGeometry::TVec3<f32> pos(*(JGeometry::TVec3<f32>*)(p + 0xc));
                pos.x = pos.x + sSplashOuter[i][0];
                pos.y = pos.y + sSplashOuter[i][1];
                fn_802A20F0(lbl_8053AC98, &pos, *(u32*)(p + 0x90) & 3, *(u32*)(p + 0x4), 0, 1);
            }
            *(u8*)(p + 0x11c) = 0;
        }
        break;
    case 6:
    case 8:
        JGeometry::setTVec3f(GetPlayerPosition(flags & 3), (f32*)(p + 0xc));
        *(f32*)(p + 0xc) += lbl_8053FFF0;
        *(f32*)(p + 0x14) += lbl_8053FFF4;
        if (fn_8022FA80(*(u32*)(p + 0x90) & 3) == 1 || (s32)((*(u32*)(p + 0x90) >> 2) & 0x3f) == 8) {
            if (*(u32*)(p + 0x230) >= 2 && *(s32*)(p + 0x234) == 0x2a3) {
                *(u32*)(p + 0x230) = 2;
                if (playerLinkState(*(u32*)(p + 0x90) & 3) == 2) {
                    *(s32*)(p + 0x234) = 0x2a5;
                } else if (fn_8037E694(*(u32*)(p + 0x90) & 3) == 1) {
                    if (*(s32*)(p + 0x4) < 8) {
                        *(s32*)(p + 0x234) = 0x2a5;
                    } else {
                        *(s32*)(p + 0x234) = 0x2a8;
                    }
                } else if (fn_8037E694(*(u32*)(p + 0x90) & 3) == 2) {
                    if (*(s32*)(p + 0x4) < 8) {
                        *(s32*)(p + 0x234) = 0x2a4;
                    } else {
                        *(s32*)(p + 0x234) = 0x2a5;
                    }
                } else if (*(s32*)(p + 0x4) < 8) {
                    *(s32*)(p + 0x234) = 0x2a5;
                } else {
                    *(s32*)(p + 0x234) = 0x2a8;
                }
            }
        } else {
            *(u8*)(p + 0x11c) = 0;
        }
        break;
    case 7:
    case 9:
        JGeometry::setTVec3f(GetPlayerPosition(flags & 3), (f32*)(p + 0xc));
        *(f32*)(p + 0xc) -= lbl_8053FFF0;
        *(f32*)(p + 0x14) += lbl_8053FFF4;
        if (fn_8022FA80(*(u32*)(p + 0x90) & 3) == 1 || (s32)((*(u32*)(p + 0x90) >> 2) & 0x3f) == 9) {
            if (*(u32*)(p + 0x230) > 2 && *(s32*)(p + 0x234) == 0x2a3) {
                *(u32*)(p + 0x230) = 2;
                if (playerLinkState(*(u32*)(p + 0x90) & 3) == 2) {
                    *(s32*)(p + 0x234) = 0x2a6;
                } else if (fn_8037E694(*(u32*)(p + 0x90) & 3) == 1) {
                    if (*(s32*)(p + 0x4) < 8) {
                        *(s32*)(p + 0x234) = 0x2a6;
                    } else {
                        *(s32*)(p + 0x234) = 0x2a9;
                    }
                } else if (fn_8037E694(*(u32*)(p + 0x90) & 3) == 2) {
                    if (*(s32*)(p + 0x4) < 8) {
                        *(s32*)(p + 0x234) = 0x2a7;
                    } else {
                        *(s32*)(p + 0x234) = 0x2a6;
                    }
                } else if (*(s32*)(p + 0x4) < 8) {
                    *(s32*)(p + 0x234) = 0x2a6;
                } else {
                    *(s32*)(p + 0x234) = 0x2a9;
                }
            }
        } else {
            *(u8*)(p + 0x11c) = 0;
        }
        break;
    case 10:
        JGeometry::setTVec3f(GetPlayerPosition(flags & 3), (f32*)(p + 0xc));
        if (*(u32*)(p + 0x230) <= 2) {
            *(s32*)(p + 0x234) = 0x2f5;
        } else {
            *(s32*)(p + 0x234) = 0x2f6;
        }
        if (*(u32*)(p + 0x230) > 4) {
            *(u8*)(p + 0x11c) = 0;
        }
        break;
    case 11:
        if (*(u32*)(p + 0x230) <= 2) {
            *(s32*)(p + 0x234) = 0x306;
        } else if (*(u32*)(p + 0x230) <= 4) {
            *(s32*)(p + 0x234) = 0x307;
        } else if (*(u32*)(p + 0x230) <= 6) {
            *(s32*)(p + 0x234) = 0x308;
        } else if (*(u32*)(p + 0x230) <= 8) {
            *(s32*)(p + 0x234) = 0x309;
        } else if (*(u32*)(p + 0x230) <= 10) {
            *(s32*)(p + 0x234) = 0x30a;
        } else if (*(u32*)(p + 0x230) <= 12) {
            *(s32*)(p + 0x234) = 0x30b;
        } else {
            *(u8*)(p + 0x11c) = 0;
        }
        break;
    case 12:
        if (*(u32*)(p + 0x230) <= 2) {
            *(s32*)(p + 0x234) = 0x30c;
        } else if (*(u32*)(p + 0x230) <= 4) {
            *(s32*)(p + 0x234) = 0x30d;
        } else if (*(u32*)(p + 0x230) <= 6) {
            *(s32*)(p + 0x234) = 0x30e;
        } else {
            *(u8*)(p + 0x11c) = 0;
        }
        break;
    case 13:
        if (*(u32*)(p + 0x230) <= 2) {
            *(s32*)(p + 0x234) = 0x300;
        } else if (*(u32*)(p + 0x230) <= 4) {
            *(s32*)(p + 0x234) = 0x301;
        } else if (*(u32*)(p + 0x230) <= 6) {
            *(s32*)(p + 0x234) = 0x302;
        } else if (*(u32*)(p + 0x230) <= 8) {
            *(s32*)(p + 0x234) = 0x303;
        } else if (*(u32*)(p + 0x230) <= 10) {
            *(s32*)(p + 0x234) = 0x304;
        } else if (*(u32*)(p + 0x230) <= 12) {
            *(s32*)(p + 0x234) = 0x305;
        } else {
            *(u8*)(p + 0x11c) = 0;
        }
        break;
    }
}

extern "C" u8 IsPlayerLinked(u32 idx);
extern "C" f32* GetPlayerPosition(u32 idx);
extern "C" u8* gGameContext;
extern "C" u8* gGraphicsMgr;
extern "C" char lbl_8046ADF0[];
extern "C" void Map_DrawSpriteFrame(void* mgr, void* pos, void* res, s32 id, f32 sx, f32 sy, struct SobDrawParam* prm);
extern "C" void Actor_SyncSpriteToGba(void* p, s32 room, void* pos, s32 id, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);

extern "C" const f32 lbl_8053FFD8;
extern "C" const f32 lbl_8053FFE0;
extern "C" const f32 lbl_8053FFE8;
extern "C" const f32 lbl_8053FFEC;
extern "C" const f32 lbl_8053FFF0;
extern "C" const f32 lbl_8053FFF4;
extern "C" const f32 lbl_8053FFF8;
// Sets up a PEFF (player effect sprite) from its spawn parameter: bits 0-1 are the
// player, bits 2-7 the effect kind. Kills effects that make no sense where they were
// spawned, offsets the position per kind (random jitter, next to the player) and picks
// the first sprite frame of the effect's animation.
extern "C" void Peff_Init(u8* p) {
    s32 kind;
    u32 spawnParam = *(u32*)(p + 0x90);
    kind = (spawnParam >> 2) & 0x3f;
    f32* playerPos;
    if (kind != 5) {
        if (kind == 1) {
            if (IsPlayerLinked(spawnParam & 3)) {
                *(u8*)(p + 0x11c) = 0; // inactive
                return;
            }
        } else if (kind != 6 && kind != 7 && kind != 8 && kind != 9 && *(s32*)(p + 0x4) < 8) {
            // Only GBA-side rooms show these effects.
            *(u8*)(p + 0x11c) = 0;
            return;
        }
    }
    kind = (*(u32*)(p + 0x90) >> 2) & 0x3f;
    if (kind == 3) {
        // Random jitter of the position (inline linear congruential RNG returning [1,2)).
        u8* game = gGameContext;
        *(u32*)(game + GAME_RNG_SEED) = *(u32*)(game + GAME_RNG_SEED) * 0x19660d + 0x3c6ef35f;
        u32 randBitsX = (*(u32*)(game + GAME_RNG_SEED) >> 9) | 0x3f800000;
        *(f32*)(p + 0xc) += (f32)(s32)(lbl_8053FFEC * (*(f32*)&randBitsX - lbl_8053FFD8)) - lbl_8053FFE0;
        game = gGameContext;
        *(u32*)(game + GAME_RNG_SEED) = *(u32*)(game + GAME_RNG_SEED) * 0x19660d + 0x3c6ef35f;
        u32 randBitsY = (*(u32*)(game + GAME_RNG_SEED) >> 9) | 0x3f800000;
        *(f32*)(p + 0x10) += (f32)(s32)(lbl_8053FFEC * (*(f32*)&randBitsY - lbl_8053FFD8)) - lbl_8053FFF8;
    } else if (kind == 4) {
        *(f32*)(p + 0x14) += lbl_8053FFE8;
    } else if (kind == 14) {
        *(f32*)(p + 0xc) -= lbl_8053FFEC;
        *(f32*)(p + 0x14) += lbl_8053FFE8;
    }
    *(u32*)(p + 0x108) = 0; // priority
    *(u32*)(p + 0x230) = 0; // frame counter
    *(u32*)(p + 0x234) = 0; // sprite id
    kind = (*(u32*)(p + 0x90) >> 2) & 0x3f;
    switch (kind) {
        case 0:
            *(s32*)(p + 0x234) = 0x85;
            break;
        case 1:
            *(s32*)(p + 0x234) = 0x7d;
            break;
        case 2:
            *(s32*)(p + 0x234) = 0x2ab;
            break;
        case 3:
            *(s32*)(p + 0x234) = 0x1aa;
            break;
        case 4:
        case 14:
            *(s32*)(p + 0x234) = 0x1c3;
            break;
        case 6:
        case 8:
            // To the player's right.
            playerPos = GetPlayerPosition(*(u32*)(p + 0x90) & 3);
            JGeometry::setTVec3f(playerPos, (f32*)(p + 0xc));
            *(f32*)(p + 0xc) += lbl_8053FFF0;
            *(f32*)(p + 0x14) += lbl_8053FFF4;
            *(s32*)(p + 0x234) = 0x2a3;
            break;
        case 7:
        case 9:
            // To the player's left.
            playerPos = GetPlayerPosition(*(u32*)(p + 0x90) & 3);
            JGeometry::setTVec3f(playerPos, (f32*)(p + 0xc));
            *(f32*)(p + 0xc) -= lbl_8053FFF0;
            *(f32*)(p + 0x14) += lbl_8053FFF4;
            *(s32*)(p + 0x234) = 0x2a3;
            break;
        case 10:
            *(s32*)(p + 0x234) = 0x2f5;
            break;
        case 11:
            *(s32*)(p + 0x234) = 0x306;
            break;
        case 12:
            *(s32*)(p + 0x234) = 0x30c;
            break;
        case 13:
            *(s32*)(p + 0x234) = 0x300;
            break;
    }
    *(u8*)(p + 0x11f) = 1;
}



