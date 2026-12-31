#include "types.h"
#include "JSystem/JGeometry/Box.h"
#include "Game/ItemBase.h"
#include "JSystem/JUtility/TColor.h"

extern "C" void ReleaseEmitter(void* obj);
extern "C" void __dt__5ActorFv(void* this_, s16 freeFlag);
void operator delete(void* p);
extern "C" void* __vt__4CRNV[];
extern void* lbl_8049CC34[];
extern f32 lbl_8053CD30;

static inline void crnvReleaseEffects(u8* self) {
    u8* p;
    s32 i;
    void* none;
    for (i = 0, p = self, none = NULL; i < 2; i++, p += 4) {
        ReleaseEmitter(*(void**)(p + 0x278));
        *(void**)(p + 0x278) = none;
    }
}

#pragma opt_strength_reduction on
extern "C" void* fn_8013394C(u8* this_, s16 freeFlag) {
    if (this_ != 0) {
        *(void**)this_ = __vt__4CRNV;
        crnvReleaseEffects(this_);
        if (this_ + 0x240 != 0) {
            if (this_ + 0x264 != 0) {
                *(void**)(this_ + 0x264) = lbl_8049CC34;
            }
        }
        __dt__5ActorFv(this_, 0);
        if (freeFlag > 0) {
            operator delete(this_);
        }
    }
    return this_;
}
#pragma opt_strength_reduction on
extern "C" void UpdateEmitterPosition(void* obj, void* p, s32 a, s32 b, s32 c);
extern "C" void fn_801339EC(u8* this_) {
    static JUtility::TColor tbl[6] = {
        JUtility::TColor(0x2d, 0x78, 0xff, 0xff),
        JUtility::TColor(0xc8, 0xa0, 0x28, 0xff),
        JUtility::TColor(0x4b, 0xff, 0x2d, 0xff),
        JUtility::TColor(0x1e, 0xa0, 0xbe, 0xff),
        JUtility::TColor(0xff, 0x41, 0x37, 0xff),
        JUtility::TColor(0xdc, 0x1e, 0xdc, 0xff),
    };
    u8* p = this_;
    s32 i = 0;
    do {
        if (*(void**)(p + 0x278) != NULL) {
            UpdateEmitterPosition(*(void**)(p + 0x278), this_ + 0xc, 0, 0, 1);
            ((JUtility::TColor*)(*(u8**)(p + 0x278) + 0xbc))->setRGB(tbl[*(s32*)(this_ + 0x234)]);
        }
        i++;
        p += 4;
    } while (i < 2);
}

extern "C" void* GetActorPool(void);
extern "C" s32 ActorPool_FindFirstOfType(void* pool, s32 type);
extern "C" void* ActorPool_GetByHandle(void* reg, s32 id);
extern "C" s32 ActorPool_FindNextOfType(void* pool, s32 type, s32 afterId);
extern "C" void ReleaseEmitter(void* p);
extern "C" void detach__5ActorFv(void* actor);
extern f32 lbl_8053CD34;

#include "Game/CrnvActor.h"
static inline void releaseHandles(u8* self) {
    for (int i = 0; i < 2; i++) {
        ReleaseEmitter(((CrnvActor*)self)->effects[i]);
        ((CrnvActor*)self)->effects[i] = NULL;
    }
}

#pragma push
#pragma opt_propagation off
#pragma opt_loop_invariants off
// Start every idle figure rising. A figure in conversation has to wait.
extern "C" s32 fn_80133B58(void) {
    struct Loop {
        static inline bool change(u8*& actor) {
            if (((CrnvActor*)actor)->mState == CRNV_STATE_TALKING) return false;
            ((CrnvActor*)actor)->mState = CRNV_STATE_RISING;
            switch (((CrnvActor*)actor)->mState) {
            case CRNV_STATE_WAITING:
                ((CrnvActor*)actor)->mTalkingPlayer = -1;
                break;
            case CRNV_STATE_RISING:
                ((CrnvActor*)actor)->mRiseSpeed = lbl_8053CD34;
                break;
            case CRNV_STATE_GONE:
                crnvReleaseEffects(actor);
                detach__5ActorFv(actor);
                break;
            }
            return true;
        }
        static inline BOOL run(s32& id, u8*& actor) {
            s32 prefix;
            BOOL success = TRUE;
            id = ActorPool_FindFirstOfType(GetActorPool(), 'CRNV');
            prefix = 'CRNV' & 0xffff0000;
            while (id != -1) {
                actor = (u8*)ActorPool_GetByHandle(GetActorPool(), id);
                if (!actor) break;
                if (!change(actor)) success = FALSE;
                id = ActorPool_FindNextOfType(GetActorPool(), prefix + ('CRNV' & 0xffff), id);
            }
            return success;
        }
    };
    s32 id;
    u8* actor;
    return Loop::run(id, actor);
}
#pragma pop
extern "C" void v06__5ActorFv(void* this_);
extern "C" void Actor_DrawSobSprite(void* this_, const char* name, s32 id, void* rec, s32 a, s32 b, s32 c, f32 s0, f32 s1);
extern const char lbl_804652D8[];
extern s32 lbl_804652C0[];
extern "C" void fn_80133C6C(u8* this_) {
    v06__5ActorFv(this_);
    DrawRec rec;
    s32 frame = lbl_804652C0[*(s32*)(this_ + 0x234)];
    Actor_DrawSobSprite(this_, lbl_804652D8, frame += *(s32*)(this_ + 0x250), &rec, 7, 0, 0, lbl_8053CD30, lbl_8053CD30);
}

extern "C" void v03__5ActorFv(void*);
extern "C" void Players_OfferInteractionInArea(void*,s32,s32,s32,s32);
extern "C" s32 Talk_GetRequestingPlayer(s32);
extern "C" bool fn_802300EC(s32);
extern "C" bool Msg_OpenMessage(s32,s32,s32,s32,const JGeometry::TVec3f&,s32);
extern "C" void fn_8022FF8C(s32,void*,s32,s32,s32,s32);
extern "C" bool Talk_IsFinished(s32,s32);
extern "C" void ApproachByStep(f32*,f32,f32);
extern "C" void Players_RegisterArea(void*,s32,s32);
extern "C" void fn_801D1C18(void*);
extern s32 lbl_804652A4[];
extern f32 lbl_8053CD38, lbl_8053CD3C, lbl_8053CD40, lbl_8053CD44;
#pragma opt_propagation off
static inline void crnvSetState(u8* p, s32 state) {
*(s32*)(p+0x230)=state;
switch (*(s32*)(p+0x230)) {
case 0: *(s32*)(p+0x238)=-1; break;
case 2: *(f32*)(p+0x23c)=lbl_8053CD34; break;
case 3: {
releaseHandles(p);
detach__5ActorFv(p); break;
}
}
}
static inline s32 crnvTryTalk(u8* p,u32 msg) {
s32 r;

JGeometry::TBox2f box2;
JGeometry::TVec3f pos;
box2.set(*(JGeometry::TBox2f*)(p+0x60));
box2.i.x += *(f32*)(p+0xc); box2.i.y += *(f32*)(p+0x10); box2.f.x += *(f32*)(p+0xc); box2.f.y += *(f32*)(p+0x10);
Players_OfferInteractionInArea(&box2,*(s32*)(p+4),*(s32*)(p+0x198),1,0);
r=Talk_GetRequestingPlayer(*(s32*)(p+0x198));
if(r<0 || r>=4) return -1;
if(!fn_802300EC(r)) return -1;
{ s32 handle=*(s32*)(p+0x198); s32 area=*(s32*)(p+4); if(Msg_OpenMessage(r,msg,handle,area,(pos = *(JGeometry::TVec3f*)(p+0xc),pos),0x28)) return r; }
return -1;
}
#pragma opt_propagation reset

#pragma opt_propagation on
extern "C" void fn_80133DD0(u8* self) {
    // CRNV's update (Actor::v03): waits for a player to talk to it, follows the conversation, or rises until it is gone.
    CrnvActor* crnv = (CrnvActor*)self;
    v03__5ActorFv(self);
    JGeometry::TBox2f hitBox;
    hitBox.set(crnv->mHitBox);
    hitBox.i.x += crnv->mPos.x;
    hitBox.i.y += crnv->mPos.y;
    hitBox.f.x += crnv->mPos.x;
    hitBox.f.y += crnv->mPos.y;
    switch (crnv->mState) {
    case CRNV_STATE_WAITING:
        fn_801339EC(self); // moves and colours the effects
        crnv->mTalkingPlayer = crnvTryTalk(self, lbl_804652A4[crnv->mKind]);
        if (crnv->mTalkingPlayer >= 0) crnvSetState(self, CRNV_STATE_TALKING);
        break;
    case CRNV_STATE_TALKING:
        fn_8022FF8C(crnv->mTalkingPlayer, &hitBox, crnv->mRoom, crnv->mHandle, 1, 0);
        // Talk_IsFinished: has the player finished the message?
        if (Talk_IsFinished(crnv->mTalkingPlayer, crnv->mHandle)) crnvSetState(self, CRNV_STATE_WAITING);
        break;
    case CRNV_STATE_RISING:
        ApproachByStep(&crnv->mRiseSpeed, lbl_8053CD38, lbl_8053CD3C);
        ApproachByStep(&crnv->mPos.z, lbl_8053CD40, crnv->mRiseSpeed);
        fn_801339EC(self);
        if (crnv->mPos.z >= lbl_8053CD44) crnvSetState(self, CRNV_STATE_GONE);
        break;
    case CRNV_STATE_GONE:
    default:
        break;
    }
    Players_RegisterArea(&hitBox, crnv->mRoom, crnv->mHandle); // tells the players about its area
    fn_801D1C18(crnv->mAnimation);
}
#pragma opt_propagation reset

extern "C" void v01__5ActorFv(void* this_);
extern "C" void AnmSeqCtrl_SetSequenceTable(void*, void*, s32);
extern "C" void AnmSeqCtrl_SetSeq(void*, s32, s32, s32);
extern "C" void AnmSeqCtrl_SetFrame(void*, f32);
extern "C" s32 SpawnParticleEffect(s32 id, void* p, f32 f, s32 a, s32 b, s32 c, s32 d, s32 e, s32 g);
extern u8 lbl_80539F50[8];
extern f32 lbl_8053CD30;
extern const f32 lbl_8053CD48;
extern const f32 lbl_8053CD4C;
extern "C" void fn_8013416C(u8* param_1)
{
    v01__5ActorFv(param_1);
    *(s32*)(param_1 + 0x234) = *(u32*)(param_1 + 0x90) & 0x1f;
    *(f32*)(param_1 + 0x60) = lbl_8053CD48;
    *(f32*)(param_1 + 0x64) = lbl_8053CD48;
    *(f32*)(param_1 + 0x68) = lbl_8053CD4C;
    *(f32*)(param_1 + 0x6c) = lbl_8053CD4C;
    *(f32*)(param_1 + 0x70) = *(f32*)(param_1 + 0x60);
    *(f32*)(param_1 + 0x74) = *(f32*)(param_1 + 0x64);
    *(f32*)(param_1 + 0x78) = *(f32*)(param_1 + 0x68);
    *(f32*)(param_1 + 0x7c) = *(f32*)(param_1 + 0x6c);
    *(f32*)(param_1 + 0x80) = *(f32*)(param_1 + 0x60);
    *(f32*)(param_1 + 0x84) = *(f32*)(param_1 + 0x64);
    *(f32*)(param_1 + 0x88) = *(f32*)(param_1 + 0x68);
    *(f32*)(param_1 + 0x8c) = *(f32*)(param_1 + 0x6c);
    AnmSeqCtrl_SetSequenceTable(param_1 + 0x240, lbl_80539F50, 1);
    AnmSeqCtrl_SetSeq(param_1 + 0x240, 0, 2, 0);
    AnmSeqCtrl_SetFrame(param_1 + 0x240, lbl_8053CD34);
    if (*(u32*)(param_1 + 0x278) == 0) {
        *(s32*)(param_1 + 0x278) = SpawnParticleEffect(*(s32*)(param_1 + 4), param_1 + 0xc, lbl_8053CD30, 0x32c, 0, 0, 0, 0, 1);
    }
    if (*(u32*)(param_1 + 0x27c) == 0) {
        *(s32*)(param_1 + 0x27c) = SpawnParticleEffect(*(s32*)(param_1 + 4), param_1 + 0xc, lbl_8053CD30, 0x183, 0, 0, 0, 0, 1);
    }
}

#include "JSystem/JAudio/JASFakeMatchFSA.h"

