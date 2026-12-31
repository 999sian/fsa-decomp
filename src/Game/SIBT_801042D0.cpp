#include "types.h"
#define GAME_ACTOR_USE_SDK_VEC
#include "Game/Actor.h"
#include "JSystem/JGeometry/Box.h"
#include "Game/ItemBase.h"
extern s32 lbl_80463E50[];
extern f32 lbl_80463E74[];
extern const f64 lbl_8053C200;

extern void* lbl_8049CB04[];
extern "C" void* gGameContext;
extern "C" void* GetAreaManager(void);
extern "C" void fn_80138B7C(void* mgr);
extern "C" void __dt__5ActorFv(Actor* self, s32 flag);
extern "C" void Actor_FindNearestPlayer(void* this_, void* room, s16* a, s32* dir, f32* dist, s32* player, s32 b, s32 c);
extern "C" void* GetPlayerPosition(s32 i);
extern "C" void Players_RegisterArea(void* box, u32 room, u32 id);
extern "C" void Sound_StartBgm(void* a, u32 b, s32 c, s32 d);
extern "C" void AreaManager_ShakeRoom(void* mgr, u32 room, s32 b, f32 x, f32 y);
extern "C" void fn_80134DE4(void* a, s32 b, s32 c);
extern u8 lbl_80463C30[];
extern s16 lbl_8049C3B8[];
extern "C" void* gSoundMgr;
extern const f32 lbl_8053C1F8;
extern const f32 lbl_8053C1FC;
extern const f32 lbl_8053C210;
extern const f32 lbl_8053C214;
extern const f32 lbl_8053C218;
extern const f32 lbl_8053C21C;
extern const f32 lbl_8053C220;
extern const f32 lbl_8053C224;
extern "C" void Actor_DrawTexture(Actor* this_, void* res, u8* idx, s32 n, f32 a, f32 b, f32 c);
extern "C" void* Archive10_GetResource(u32 type, const char* name);
extern const char* lbl_8049CA98[];

#pragma pool_strings off
static const char* sBaseTextures[9] = {
    "bg_tenkuu.bti",
    "tenkuunotou.bti",
    "koorinoshinden.bti",
    "yaminosinden.bti",
    "honounotou.bti",
    "pyramid.bti",
    "sabaku_sinden_l.bti",
    "ana.bti",
    "higasi_sinden.bti",
};
static const char* sTopTextures[9] = {
    "bg_tenkuu_ue.bti",
    "tenkuunotou_ue.bti",
    "koorinoshinden_kabuse.bti",
    "yaminosinden_ue.bti",
    "honounotou_ue.bti",
    "pyramid_kabuse.bti",
    "sabaku_sinden_l_ue.bti",
    "ana_ue.bti",
    "higasi_sinden_ue.bti",
};
static const char* sDoorTextures[9] = {
    "bg_tenkuu_tobira.bti",
    "tenkuunotou_tobira.bti",
    "koorinoshinden_tobira.bti",
    "yaminosinden_tobira.bti",
    "honounotou_tobira.bti",
    "pyramid_tobira.bti",
    "sabaku_sinden_l_tobira.bti",
    "ana_tobira.bti",
    "higasi_sinden_tobira.bti",
};
#pragma pool_strings reset
static const s32 sDoorOffsetY[9] = { -4, -3, 4, -2, -1, 3, 0, -1, -6 };
static const f32 sTopOffsetY[9] = { -5.0f, 0.0f, 2.0f, -3.0f, 0.0f, 2.0f, -3.5f, -2.0f, -6.0f };
static const f32 sEntranceOffsetY[9] = { 0.0f, 4.0f, -24.0f, 0.0f, 0.0f, -12.0f, 0.0f, 0.0f, 0.0f };
static const u32 sBgmIds[9] = {
    0x01000016, 0x01000015, 0x01000015, 0x01000011, 0x01000011, 0x01000012, 0x01000012, 0x01000000, 0x0100000e,
};
/* Dungeon entrance backdrop with a sliding door (one of nine stage styles). */
struct SibtActor : public Actor {
    /* 0x230 */ u8 unk_230[4];
    /* 0x234 */ s32 mMode;        /* 0: open, 1: no door, 2: door opens when a player comes near */
    /* 0x238 */ s32 mStyle;       /* index into the per-stage texture/offset tables */
    /* 0x23C */ s32 unk_23C;
    /* 0x240 */ f32 mDoorOffsetY; /* door slide, 0 down to -40 */
    /* 0x244 */ u8 mSolid;        /* blocks the entrance while set */
    /* 0x245 */ u8 mDoorState;    /* 0: closed, 1: opening, 2: open */
    /* 0x246 */ u8 mBgmRequest;   /* 1: start BGM, 2: start BGM variant, 0: none */
};

/* SIBT draw: the entrance backdrop, then its door (slid by mDoorOffsetY) unless the
 * entrance has none, then the overlay drawn on top, all at the actor's position. */
extern "C" void Sibt_Draw(Actor* this_) {
    SibtActor* actor = (SibtActor*)this_;
    DrawRec rec;
    JGeometry::TVec3<f32> pos(actor->field_0C);
    rec.b1d = -1;
    rec.b24 = 1;
    rec.b21 = 1;
    void* tex = Archive10_GetResource('TIMG', sBaseTextures[actor->mStyle]);
    Actor_DrawTexture(actor, tex, rec.ids, -1, lbl_8053C1F8, lbl_8053C1F8, lbl_8053C1F8);
    if (actor->mMode != 1) {
        actor->field_0C.y += lbl_8053C1FC * (f32)(lbl_8049C3B8[0] + sDoorOffsetY[actor->mStyle]) + actor->mDoorOffsetY;
        if (actor->mDoorOffsetY < lbl_8053C200) rec.b1d = 1;
        else rec.b1d = 0;
        tex = Archive10_GetResource('TIMG', sDoorTextures[actor->mStyle]);
        Actor_DrawTexture(actor, tex, rec.ids, -1, lbl_8053C1F8, lbl_8053C1F8, lbl_8053C1F8);
        actor->field_0C.y = pos.y;
    }
    if (actor->mStyle == 5 && actor->mMode == 0) rec.b1d = 0;
    else rec.b1d = 2;
    actor->field_0C.y += lbl_8053C1FC * ((f32)lbl_8049C3B8[1] + sTopOffsetY[actor->mStyle]);
    tex = Archive10_GetResource('TIMG', sTopTextures[actor->mStyle]);
    Actor_DrawTexture(actor, tex, rec.ids, -1, lbl_8053C1F8, lbl_8053C1F8, lbl_8053C1F8);
    actor->field_0C.y = pos.y;
}
#pragma opt_propagation reset

#pragma opt_propagation off
// SIBT update: opens the door when a player comes near (sliding it down with a rumble), keeps the
// entrance solid while it is closed, and starts the stage's BGM when one was requested.
extern "C" void Sibt_Update(Actor* this_) {
    SibtActor* actor = (SibtActor*)this_;
    f32 y = (f32)lbl_8049C3B8[2] + (actor->field_0C.y + 16.0f * (f32)(lbl_8049C3B8[0] + sDoorOffsetY[actor->mStyle]) + sEntranceOffsetY[actor->mStyle]);

    switch (actor->mMode) {
    case 0:
        actor->mSolid = 1;
        break;
    case 1:
        actor->mSolid = 0;
        break;
    case 2:
        if (actor->mDoorState == 0) {
            s16 angle = 0;
            f32 dist = 0.0f;
            s32 dir = 0;
            s32 player = 0;
            Actor_FindNearestPlayer(this_, *(void**)((u8*)this_ + 0x198), &angle, &dir, &dist, &player, 0, 0);
            if (player >= 0 && ((f32*)GetPlayerPosition(player))[1] - y < 80.0f) {
                this_->v10(0xff, 1);
                actor->mDoorState = 1;
            }
        } else if (actor->mDoorState == 1) {
            actor->mDoorOffsetY -= 0.2f;
            if (actor->mDoorOffsetY < -24.0f) {
                actor->mSolid = 0;
            }
            if (actor->mDoorOffsetY < -40.0f) {
                actor->mDoorOffsetY = -40.0f;
                actor->mDoorState = 2;
            }
            AreaManager_ShakeRoom(GetAreaManager(), *(u32*)((u8*)this_ + 4), 0, 1.0f, 0.0f);
            fn_80134DE4(gGameContext, 1, 0);
        } else {
            actor->mDoorOffsetY = -40.0f;
            actor->mSolid = 0;
        }
        break;
    }

    if (actor->mSolid != 0) {
        f32 box[4];
        f32 top, left, right, x;
        x = actor->field_0C.x;
        top = y - 32.0f;
        right = 32.0f + x;
        left = x - 32.0f;
        box[1] = top;
        box[0] = left;
        box[2] = right;
        box[3] = 32.0f + y;
        Players_RegisterArea(box, *(u32*)((u8*)this_ + 4), *(u32*)((u8*)this_ + 0x198));
    }
    if (actor->mBgmRequest != 0) {
        if (actor->mBgmRequest == 1) {
            Sound_StartBgm(gSoundMgr, sBgmIds[actor->mStyle], 0, 0);
        } else if (actor->mBgmRequest == 2) {
            Sound_StartBgm(gSoundMgr, sBgmIds[actor->mStyle], 1, 0);
        }
        actor->mBgmRequest = 0;
    }
}
#pragma opt_propagation reset
extern "C" Actor* fn_80104894(Actor* p, s16 n) {
    if (p != NULL) {
        *(void**)p = lbl_8049CB04;
        if (*(s32*)((u8*)p + 0x234) == 2) {
            s32 kind = *(s32*)((u8*)gGameContext + 0x4c);
            if (kind != 9 && kind != 0xb) {
                u8* mgr = (u8*)GetAreaManager();
                *(s32*)(mgr + 0x1328c) = 0;
                fn_80138B7C(gGameContext);
            }
        }
        __dt__5ActorFv(p, 0);
        if (n > 0) {
            operator delete(p);
        }
    }
    return p;
}

extern "C" void fn_80104934(Actor* this_) {
 f32 zero = 0.0f;
 *(u32*)((u8*)this_+0x238)=*(u32*)((u8*)this_+0x90)&0xf;
 *(u32*)((u8*)this_+0x234)=(*(u32*)((u8*)this_+0x90)>>8)&0xf;
 *(f32*)((u8*)this_+0x240)=zero;
 *(s32*)((u8*)this_+0x23c)=0;
 *(u8*)((u8*)this_+0x244)=0;
 *(u8*)((u8*)this_+0x245)=0;
 *(u8*)((u8*)this_+0x246)=0;
 if (*(s32*)((u8*)this_+0x234)==2) *(u8*)((u8*)this_+0x244)=1;
 if (*(u8*)((u8*)GetAreaManager()+0x131f9)!=0) this_->v10(0xff,1);
 if (*(s32*)((u8*)this_+0x234)==2) {
  if ((u8)this_->v11()!=0) {
   *(u8*)((u8*)this_+0x245)=2;
   *(u8*)((u8*)this_+0x246)=1;
  } else *(u8*)((u8*)this_+0x246)=2;
 }
}

// SinitPoolChain.h below generates the initializer that constructs the nine shared JAS pools once and registers their destructors.
void __sinit_SIBT_801042D0_cpp(void) {}

#include "Game/SinitPoolChain.h"
