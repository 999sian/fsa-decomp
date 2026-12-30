#include "Game/RegionalOffsets.h"
#include "Game/SinitPoolChain.h"
#include "JSystem/JMath/JMath.h"
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JGeometry/Box.h"
#define GAME_ACTOR_USE_SDK_VEC
#include "Game/Actor.h"


extern "C" void __dt__5ActorFv(void* this_, int how);
void operator delete(void* p);
extern "C" char lbl_804AD1C8[];
extern "C" void* fn_803567AC(void* this_, short how) {
    if (this_) {
        *(void**)this_ = lbl_804AD1C8;
        __dt__5ActorFv(this_, 0);
        if (how > 0) {
            operator delete(this_);
        }
    }
    return this_;
}

extern "C" void Actor_GetNearestPlayerDir(void* a, void* b, f32* c, s32 d);
extern "C" void* GetAreaManager(void);
extern "C" float lbl_805427E8;
extern "C" float lbl_805427EC;
extern "C" void MovingActor_UpdateFacing(u8* this_) {
    switch (*(s32*)(this_ + 0x250)) {
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
        *(s32*)(this_ + 0x248) = 0;
        return;
    case 1:
    case 3:
        if (this_[0x268] == 1 && *(s32*)((u8*)GetAreaManager() + 4) == 1 && *(s32*)((u8*)GetAreaManager() + 8) == 1) {
            *(s32*)(this_ + 0x248) = 0;
            return;
        }
        break;
    }

    switch (*(s32*)(this_ + 0x230)) {
    case 0:
    case 1:
    case 4:
        {
            s32 n = *(s32*)(this_ + 0x244);
            if (n != 0) {
                *(s32*)(this_ + 0x244) = n - 1;
            } else {
                f32 v[3];
                f32 len;
                *(s32*)(this_ + 0x244) = 0x14;
                Actor_GetNearestPlayerDir(this_, v, &len, 0);
                if (len < lbl_805427E8) {
                    f32 a = JMath::atanTable_.atan2_(-v[0], -v[1]);
                    u16 ang = (s32)(a * lbl_805427EC);
                    if (ang < 0x2000 || ang >= 0xe000) {
                        *(s32*)(this_ + 0x248) = 3;
                    } else if (ang >= 0x2000 && ang < 0x6000) {
                        *(s32*)(this_ + 0x248) = 1;
                    } else if (ang >= 0x6000 && ang <= 0xa000) {
                        *(s32*)(this_ + 0x248) = 2;
                    } else {
                        *(s32*)(this_ + 0x248) = 0;
                    }
                } else {
                    *(s32*)(this_ + 0x248) = 3;
                }
            }
        }
        break;
    case 3:
    case 5:
        if (*(s32*)(this_ + 0x250) == 5) {
            if (*(s32*)(this_ + 0x25c) > 0) {
                *(s32*)(this_ + 0x248) = 0;
            } else {
                *(s32*)(this_ + 0x248) = 1;
            }
        } else if (*(s32*)(this_ + 0x258) > 0) {
            *(s32*)(this_ + 0x248) = 0;
        } else {
            *(s32*)(this_ + 0x248) = 1;
        }
        if (*(s32*)(this_ + 0x230) == 5) {
            *(s32*)(this_ + 0x248) ^= 1;
        }
        break;
    }
}

extern "C" s32 lbl_804ABB40[];
extern "C" s32 lbl_804ABB50[];
extern "C" s32 lbl_804ACDC8[][4];
extern "C" s32 lbl_804ACE08[][4];
extern "C" s32 lbl_804ACE48[][4];
extern "C" s32 lbl_804ACE88[];
extern "C" s32 lbl_804ACE98[];
extern "C" s32 lbl_804ACEA8[];
extern "C" s32 lbl_804ACEB8[];
extern "C" s32 lbl_804ACEC8[];
extern "C" s32 lbl_804ACED8[];
extern "C" s32 lbl_804ACEE8[][4];
extern "C" s32 lbl_804ACF28[][4];
extern "C" s32 lbl_804ACF68[];
extern "C" s32 lbl_804ACF78[];
extern "C" s32 lbl_804ACF88[][4];
extern "C" s32 lbl_804ACFC8[][4];
extern "C" s32 lbl_804AD008[];
extern "C" s32 lbl_804AD018[];
extern "C" s32 lbl_804AD028[][4];
extern "C" s32 lbl_804AD068[][4];
extern "C" s32 lbl_804AD0A8[];
extern "C" s32 lbl_804AD0B8[];
extern "C" s32 lbl_804AD0C8[][4];
extern "C" s32 lbl_804AD108[][4];
extern "C" s32 lbl_804AD148[][4];
extern "C" s32 lbl_804AD188[][4];

/* Frame durations, then sprite offsets by facing and frame, for each kind. */
struct MovingAnimEntry {
    s32* idle;
    s32* moving;
    s32 (*idleSprites)[4];
    s32 (*movingSprites)[4];
};
/* Which sprite file each kind is in, and its first sprite there. */
struct MovingSpriteEntry {
    s32 bothFile;
    s32 base;
};
extern "C" const MovingAnimEntry sMovingAnims[11] = {
    { lbl_804ACE88, lbl_804ACE98, lbl_804ACDC8, lbl_804ACE48 },
    { lbl_804ABB40, lbl_804ABB50, lbl_804ACDC8, lbl_804ACE48 },
    { lbl_804ABB40, lbl_804ABB50, lbl_804ACDC8, lbl_804ACE48 },
    { lbl_804ACEB8, lbl_804ACEB8, lbl_804ACDC8, lbl_804ACE08 },
    { lbl_804ACEA8, lbl_804ACEB8, lbl_804ACDC8, lbl_804ACE08 },
    { lbl_804ACEC8, lbl_804ACED8, lbl_804ACEE8, lbl_804ACF28 },
    { lbl_804ABB40, lbl_804ABB50, lbl_804ACF88, lbl_804ACFC8 },
    { lbl_804ACF68, lbl_804ACF78, lbl_804ACF88, lbl_804ACFC8 },
    { lbl_804AD008, lbl_804AD018, lbl_804AD028, lbl_804AD068 },
    { lbl_804AD0A8, lbl_804AD0B8, lbl_804AD0C8, lbl_804AD108 },
    { lbl_804ACEA8, lbl_804ACEB8, lbl_804AD148, lbl_804AD188 },
};
static const MovingSpriteEntry sMovingSprites[11] = {
    { 0, 0x516 }, { 0, 0x4e2 }, { 0, 0x4f0 }, { 0, 0x4fe }, { 0, 0x50a }, { 1, 0x13a },
    { 0, 0x540 }, { 0, 0x537 }, { 0, 0x53b }, { 1, 0x14c }, { 0, 0x530 },
};
extern "C" float lbl_805427E4;
extern "C" void Actor_DrawSprite(void* this_, const char* file, int sprite, int p4, int p5, float f6, float f7);
extern "C" void fn_80307AC8(void* obj, unsigned int id, void* pos, int kind, unsigned int a, unsigned int b, int c);
extern "C" u8* gGameContext;
extern "C" u8 IsOutsideAreaBounds(void* pos, u32 room, f32 r);

static f32 tu803567AC_rnd() {
    union { f32 f; u32 s; } out;
    u32* seed = (u32*)(gGameContext + GAME_RNG_SEED);
    *seed = *seed * 0x19660d + 0x3c6ef35f;
    out.s = (*seed >> 9) | 0x3f800000;
    return out.f - 1.0f;
}

extern "C" void fn_80356A24(char* this_) {
    if (*(s32*)(this_ + 0x230) != 2) {
        const char* file = sMovingSprites[*(s32*)(this_ + 0x250)].bothFile == 1 ? "enemy_both_sob.bin" : "enemy_gc_sob.bin";
        int sprite;
        if (*(s32*)(this_ + 0x230) == 0 || *(s32*)(this_ + 0x230) == 3 || *(s32*)(this_ + 0x230) == 4 || *(s32*)(this_ + 0x230) == 1) {
            sprite = sMovingSprites[*(s32*)(this_ + 0x250)].base + sMovingAnims[*(s32*)(this_ + 0x250)].idleSprites[*(int*)(this_ + 0x248)][*(int*)(this_ + 0x238)];
        } else {
            sprite = sMovingSprites[*(s32*)(this_ + 0x250)].base + sMovingAnims[*(s32*)(this_ + 0x250)].movingSprites[*(int*)(this_ + 0x248)][*(int*)(this_ + 0x238)];
        }
        Actor_DrawSprite(this_, file, sprite, 0, 0, lbl_805427E4, lbl_805427E4);
        if (*(int*)(this_ + 0x250) == 5) {
            fn_80307AC8(*(void**)(this_ + 0x198), *(unsigned int*)(this_ + 4), this_ + 0xc, sprite, 0, 0, -1);
        }
    }
}

extern "C" float lbl_805427F0;
extern "C" float lbl_805427F4;
extern "C" float lbl_805427F8;
extern "C" float lbl_805427FC;
extern "C" float lbl_80542800;
extern "C" void Players_RegisterArea(void* box, u32 room, u32 h);
extern "C" int fn_8023A30C(void);
extern "C" void Players_OfferInteractionInArea(void* box, u32 room, u32 h, s32 a, s32 b);
extern "C" s32 Talk_GetRequestingPlayer(u32 h);
extern "C" void* GetPlayerPosition(s32 i);
extern "C" u8 fn_802300EC(s32 i);
extern "C" u8 Msg_TryShowForPlayer(s32 id, s32 kind, u32 h, u32 room, void* pos, s32 c);
extern "C" int fn_802DCD0C(void);
extern "C" u8 Talk_IsFinished(s32 id, u32 h);
extern "C" float lbl_805427E0;
struct MovingActor : Actor {
    s32 state, timer, frame, duration, remaining, hintTimer, facing, player, kind;
    s32* frames() { MovingAnimEntry* table = (MovingAnimEntry*)sMovingAnims; return table[kind].moving; }
    void setState(const int next) {
        MovingAnimEntry* table = (MovingAnimEntry*)sMovingAnims;
        state = next;
        frame = 0;
        if (next == 3 || next == 5) timer = table[kind].moving[0];
        else timer = table[kind].idle[0];
    }
};
static inline void movingBeginJump(char* p) {
    JGeometry::TVec3f v((*(f32*)(p+0x278)-*(f32*)(p+0xc))/40.0f,
                       (*(f32*)(p+0x27c)-*(f32*)(p+0x10))/40.0f, 4.0f);
    *(JGeometry::TVec3f*)(p+0x3c) = v;
    *(f32*)(p+0x260) = 0.2f;
}
static inline void movingSetState(char* p, const int state) { ((MovingActor*)p)->setState(state); }
extern "C" void fn_80356B60(char* this_) {
    JGeometry::TBox2f box;
    box.set(*(JGeometry::TBox2f*)(this_ + 0x60));
    JGeometry::TVec3f tmp;
    JGeometry::TVec3f tmp2;
    box.i.x -= 2.0f;
    box.f.x += 2.0f;
    if (*(s32*)(this_ + 0x254) == 1 && (*(s32*)(this_ + 0x230) == 0 || *(s32*)(this_ + 0x230) == 4 || *(s32*)(this_ + 0x230) == 1)) {
        box.addPos(*(JGeometry::TVec2<f32>*)(this_ + 0x26c));
    } else {
        box.addPos(*(JGeometry::TVec2<f32>*)(this_ + 0xc));
    }
    if (*(s32*)(this_ + 0x230) != 2) {
        Players_RegisterArea(&box, *(u32*)(this_ + 4), *(u32*)(this_ + 0x198));
    }
    *(JGeometry::TVec3f*)(this_ + 0xc) += *(JGeometry::TVec3f*)(this_ + 0x3c);

    switch (*(s32*)(this_ + 0x230)) {
    case 0:
        if (*(u8*)(this_ + 0x268) == 0 && (u8)fn_8023A30C()) {
            movingBeginJump(this_);
            *(s32*)(this_ + 0x230) = 3;
            break;
        }
        Players_OfferInteractionInArea(&box, *(u32*)(this_ + 4), *(u32*)(this_ + 0x198), 1, 0);
        *(s32*)(this_ + 0x24c) = Talk_GetRequestingPlayer(*(u32*)(this_ + 0x198));
        if (*(s32*)(this_ + 0x24c) >= 0 && 0.0f == *(f32*)((char*)GetPlayerPosition(*(s32*)(this_ + 0x24c)) + 8) && fn_802300EC(*(s32*)(this_ + 0x24c))) {
            u32 handle = *(u32*)(this_ + 0x198);
            u32 room = *(u32*)(this_ + 4);
            tmp = *(JGeometry::TVec3f*)(this_ + 0xc);
            if (Msg_TryShowForPlayer(*(s32*)(this_ + 0x24c), *(s32*)(this_ + 0x264), handle, room, &tmp, 0)) {
                *(s32*)(this_ + 0x230) = 4;
            }
        }
        break;
    case 1:
        Players_OfferInteractionInArea(&box, *(u32*)(this_ + 4), *(u32*)(this_ + 0x198), 1, 0);
        *(s32*)(this_ + 0x24c) = Talk_GetRequestingPlayer(*(u32*)(this_ + 0x198));
        if (*(s32*)(this_ + 0x24c) >= 0) {
            if (!(0.0f == *(f32*)((char*)GetPlayerPosition(*(s32*)(this_ + 0x24c)) + 8) && fn_802300EC(*(s32*)(this_ + 0x24c)))) {
                break;
            }
            u32 handle = *(u32*)(this_ + 0x198);
            u32 room = *(u32*)(this_ + 4);
            tmp2 = *(JGeometry::TVec3f*)(this_ + 0xc);
            if (Msg_TryShowForPlayer(*(s32*)(this_ + 0x24c), *(s32*)(this_ + 0x264), handle, room, &tmp2, 0)) {
                *(s32*)(this_ + 0x230) = 4;
                break;
            }
        }
        /* fall through */
    case 2: {
        if ((u8)((Actor*)this_)->v11() != 1) {
            break;
        }
        GetAreaManager();
        if ((u8)fn_802DCD0C()) {
            break;
        }
        *(s32*)(this_ + 0x254) = 1;
        {
            s32 dur = 0x1e + 0x46 * ((*(u32*)(this_ + 0x90) >> 16) & 3);
            *(s32*)(this_ + 0x23c) = dur;
            *(JGeometry::TVec3f*)(this_ + 0xc) = *(JGeometry::TVec3f*)(this_ + 0x278);
            JGeometry::TVec3f w((*(f32*)(this_ + 0x24) - *(f32*)(this_ + 0xc)) / (f32)*(s32*)(this_ + 0x23c), (*(f32*)(this_ + 0x28) - *(f32*)(this_ + 0x10)) / (f32)*(s32*)(this_ + 0x23c), 0.0f);
            *(JGeometry::TVec3f*)(this_ + 0x3c) = w;

            *(s32*)(this_ + 0x240) = *(s32*)(this_ + 0x23c);
            movingSetState(this_, 5);
        }
        break;
    }
    case 3:
        if (*(f32*)(this_ + 0x14) > 0.0f) {
            *(f32*)(this_ + 0x44) = *(f32*)(this_ + 0x44) - *(f32*)(this_ + 0x260);
            break;
        }
        if (*(f32*)(this_ + 0x14) <= 0.0f && *(f32*)(this_ + 0x44) < 0.0f) {
            *(f32*)(this_ + 0x14) = 0.0f;
            {
                s32 dur = 0x1e + 0x46 * ((*(u32*)(this_ + 0x90) >> 16) & 3);
                *(s32*)(this_ + 0x23c) = dur;
                *(JGeometry::TVec3f*)(this_ + 0xc) = *(JGeometry::TVec3f*)(this_ + 0x278);
            JGeometry::TVec3f w((*(f32*)(this_ + 0x24) - *(f32*)(this_ + 0xc)) / (f32)*(s32*)(this_ + 0x23c), (*(f32*)(this_ + 0x28) - *(f32*)(this_ + 0x10)) / (f32)*(s32*)(this_ + 0x23c), 0.0f);
                *(JGeometry::TVec3f*)(this_ + 0x3c) = w;

                *(s32*)(this_ + 0x240) = *(s32*)(this_ + 0x23c);
                movingSetState(this_, 5);
            }
        }
        break;
    case 5:
        if (*(u8*)(this_ + 0x268) == 0 && (u8)fn_8023A30C()) {
            movingBeginJump(this_);
            *(s32*)(this_ + 0x240) = 0;
            movingSetState(this_, 3);
            break;
        }
        if (*(s32*)(this_ + 0x240) <= 0 ||
            (*(f32*)(this_ + 0xc) == *(f32*)(this_ + 0x24) && *(f32*)(this_ + 0x10) == *(f32*)(this_ + 0x28))) {
            *(JGeometry::TVec3f*)(this_ + 0xc) = *(JGeometry::TVec3f*)(this_ + 0x24);
            *(f32*)(this_ + 0x44) = 0.0f;
            *(f32*)(this_ + 0x40) = 0.0f;
            *(f32*)(this_ + 0x3c) = 0.0f;
            movingSetState(this_, 0);
        }
        break;
    case 4:
        Players_OfferInteractionInArea(&box, *(u32*)(this_ + 4), *(u32*)(this_ + 0x198), 1, 0);
        if (Talk_IsFinished(*(s32*)(this_ + 0x24c), *(u32*)(this_ + 0x198))) {
            if (*(s32*)(this_ + 0x254) == 1) *(s32*)(this_ + 0x230) = 0;
            else *(s32*)(this_ + 0x230) = 1;
        }
        break;
    default:
        break;
    }

    MovingActor_UpdateFacing((u8*)this_);
    *(s32*)(this_ + 0x234) -= 1;
    if (*(s32*)(this_ + 0x234) <= 0) {
        s32 kind;
        *(s32*)(this_ + 0x238) += 1;
        kind = *(s32*)(this_ + 0x250);
        switch (kind) {
        case 0:
        case 1:
        case 2:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        {
            if (*(s32*)(this_+0x230)==0 || *(s32*)(this_+0x230)==1 ||
                *(s32*)(this_+0x230)==3 || *(s32*)(this_+0x230)==4) {
                *(s32*)(this_ + 0x238) &= 1;
                *(s32*)(this_ + 0x234) = ((MovingAnimEntry*)sMovingAnims)[*(s32*)(this_ + 0x250)].idle[*(s32*)(this_ + 0x238)];
            } else if (*(s32*)(this_+0x230)==5) {
                *(s32*)(this_ + 0x238) &= 3;
                *(s32*)(this_ + 0x234) = ((MovingActor*)this_)->frames()[*(s32*)(this_ + 0x238)];
            }
        }
        break;
        case 3:
        case 4:
        case 10:
        {
            if (*(s32*)(this_+0x230)==0 || *(s32*)(this_+0x230)==1 ||
                *(s32*)(this_+0x230)==3 || *(s32*)(this_+0x230)==4) {
                *(s32*)(this_ + 0x238) &= 1;
                *(s32*)(this_ + 0x234) = ((MovingAnimEntry*)sMovingAnims)[*(s32*)(this_ + 0x250)].idle[*(s32*)(this_ + 0x238)];
            } else if (*(s32*)(this_+0x230)==5) {
                *(s32*)(this_ + 0x238) &= 1;
                *(s32*)(this_ + 0x234) = ((MovingActor*)this_)->frames()[*(s32*)(this_ + 0x238)];
            }
        }
        break;
        }
        if (*(s32*)(this_ + 0x238) == 0) {
            u8* g = gGameContext;
            u32* seed = (u32*)(g + GAME_RNG_SEED);
            union { f32 f; u32 s; } out;
            *seed = *seed * 0x19660d + 0x3c6ef35f;
            out.s = (*seed >> 9) | 0x3f800000;
            *(s32*)(this_ + 0x234) += (s32)((out.f - 1.0f) * 3.0f);
        }
    }
    if (*(s32*)(this_ + 0x240) > 0) {
        *(s32*)(this_ + 0x240) -= 1;
    }
}

// Initialises the NPC from its spawn parameter: home position jittered by up to 3 units,
// a destination offset in 16-unit tiles (bits 18-25), message id (bits 0-11), kind
// (bits 12-15) and whether it starts away from home (bit 26).
extern "C" void MovingActor_Init(char* this_) {
    union { f32 f; u32 s; } rnd;
    u8* game;
    *(s32*)(this_ + 0x230) = 0;
    *(s32*)(this_ + 0xb0) = 0;
    *(f32*)(this_ + 0x3c) = 0.0f;
    *(f32*)(this_ + 0x40) = 0.0f;
    *(f32*)(this_ + 0x44) = 0.0f;
    *(s32*)(this_ + 0x108) = 10000;
    *(s32*)(this_ + 0x23c) = 0;
    *(JGeometry::TVec3f*)(this_ + 0x26c) = *(JGeometry::TVec3f*)(this_ + 0x24);
    game = gGameContext;
    *(u32*)(game + GAME_RNG_SEED) = *(u32*)(game + GAME_RNG_SEED) * 0x19660d + 0x3c6ef35f;
    rnd.s = (*(u32*)(game + GAME_RNG_SEED) >> 9) | 0x3f800000;
    *(f32*)(this_ + 0xc) = *(f32*)(this_ + 0xc) + (f32)((s32)(7.0f * (rnd.f - 1.0f)) - 3);
    game = gGameContext;
    *(u32*)(game + GAME_RNG_SEED) = *(u32*)(game + GAME_RNG_SEED) * 0x19660d + 0x3c6ef35f;
    rnd.s = (*(u32*)(game + GAME_RNG_SEED) >> 9) | 0x3f800000;
    *(f32*)(this_ + 0x10) = *(f32*)(this_ + 0x10) + (f32)((s32)(7.0f * (rnd.f - 1.0f)) - 3);
    *(JGeometry::TVec3f*)(this_ + 0x24) = *(JGeometry::TVec3f*)(this_ + 0xc);
    *(s32*)(this_ + 0x238) = 0;
    *(s32*)(this_ + 0x234) = 0;
    *(s32*)(this_ + 0x244) = 0;
    *(s32*)(this_ + 0x248) = 3;
    *(s32*)(this_ + 0x258) = (*(u32*)(this_ + 0x90) >> 22) & 7;
    if ((*(u32*)(this_ + 0x90) >> 25) & 1) {
        *(s32*)(this_ + 0x258) = -*(s32*)(this_ + 0x258);
    }
    *(f32*)(this_ + 0x278) = *(f32*)(this_ + 0x24) + 16.0f * (f32)*(s32*)(this_ + 0x258);
    *(s32*)(this_ + 0x25c) = (*(u32*)(this_ + 0x90) >> 18) & 7;
    if ((*(u32*)(this_ + 0x90) >> 21) & 1) {
        *(s32*)(this_ + 0x25c) = -*(s32*)(this_ + 0x25c);
    }
    *(f32*)(this_ + 0x27c) = *(f32*)(this_ + 0x28) + 16.0f * (f32)*(s32*)(this_ + 0x25c);
    *(f32*)(this_ + 0x280) = 0.0f;
    *(s32*)(this_ + 0x24c) = -1;
    *(s32*)(this_ + 0x264) = (*(u32*)(this_ + 0x90) & 0xfff) + 0x12b;
    *(s32*)(this_ + 0x250) = (*(u32*)(this_ + 0x90) >> 12) & 0xf;
    *(s32*)(this_ + 0x240) = 0;
    *(f32*)(this_ + 0x260) = 0.0f;
    *(s32*)(this_ + 0x254) = 1;
    *(u8*)(this_ + 0x268) = (*(u32*)(this_ + 0x90) >> 26) & 1;
    if (*(u8*)(this_ + 0x268) == 1) {
        *(s32*)(this_ + 0x230) = 2;
        *(s32*)(this_ + 0x254) = 0;
        if (IsOutsideAreaBounds(this_ + 0x278, *(u32*)(this_ + 4), 0.0f) == 0) {
            *(s32*)(this_ + 0x230) = 1;
            *(JGeometry::TVec3f*)(this_ + 0xc) = *(JGeometry::TVec3f*)(this_ + 0x278);
        }
    }
    MovingActor_UpdateFacing((u8*)this_);
    *(f32*)(this_ + 0x80) = -8.0f;
    *(f32*)(this_ + 0x84) = -8.0f;
    *(f32*)(this_ + 0x88) = 8.0f;
    *(f32*)(this_ + 0x8c) = 8.0f;
    *(f32*)(this_ + 0x60) = -8.0f;
    *(f32*)(this_ + 0x64) = -8.0f;
    *(f32*)(this_ + 0x68) = 8.0f;
    *(f32*)(this_ + 0x6c) = 8.0f;
    *(s32*)(this_ + 0x234) = ((MovingAnimEntry*)sMovingAnims)[*(s32*)(this_ + 0x250)].idle[0];
    *(u8*)(this_ + 0x194) = 1;
}

