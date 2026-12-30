// TU 0x80204d44-0x80206b30 (actor TZOK).
// Function bodies from EverydaySimpleDev/FSA-Decomp (CC0), commit 09725c3.
#include "Game/RegionalOffsets.h"
#include "Game/Tzok.h"
#include "types.h"
#include "JSystem/JGeometry/Vec.h"

struct TzokVec3 { f32 x, y, z; };

extern "C" u8 sTzokVariantParams[];
extern "C" s32 Actor_AngleToPlayerRecord(u8* this_, s32 idx);
extern "C" void TurnTimer_Reset(void* p);
extern "C" void WanderAngle_Init(void* p, s16 tag);

extern "C" bool IsGbaRoom(s32 id);
extern "C" u8 fn_802046FC(void* base, void* a, void* b);
extern "C" u8 Actor_ResolveTerrainCollision(u8* p, u8* q, u8 c);
extern "C" u8 lbl_8053EFC0;
extern "C" u32 RandomInt(s32 id);
extern "C" void* GetActorPool(void);
extern "C" void* ActorPool_GetByHandle(void* reg, s32 id);
extern "C" s32 Actor_Spawn(void* reg, u32 id, s32 room, void* pos, s32 kind);
extern "C" s16 DirectionToAngle(void* a);
extern "C" void* TzokManager_Get(void);
extern "C" u8 AreaManager_IsSwitchSet(void* record, s32 roomIdx);
extern "C" void* GetAreaManager(void);
extern "C" void fn_802072E4(void* this_);
extern "C" void ItemBase_Init(void* this_);
extern "C" void AnmSeqCtrl_SetSequenceTable(void* base, void* table, s32 n);
extern "C" void AnmSeqCtrl_SetSeq(void* obj, s32 a, s32 b, s32 c);
extern "C" void fn_801D1D60(void* base);
extern "C" void fn_80204A20(void* base, void* this_);
extern "C" void fn_80204834(void);
extern u8 lbl_804A59B0[];
extern f32 lbl_8053F89C;
extern f32 lbl_8053F8A0;
extern f32 lbl_8053F8A4;
extern f32 lbl_8053F860;
extern "C" f32 lbl_8053F870;
extern "C" f32 lbl_8053F878;
extern "C" f32 lbl_8053F890;
extern "C" f32 lbl_8053F894;
extern "C" f32 lbl_8053F898;
struct TzokRng {
    u8 pad0[GAME_RNG_SEED];
    u32 seed;
};
extern "C" TzokRng* gGameContext;

static inline f32 tzokRand01() {
    TzokRng* g = gGameContext;
    f32 one = 1.0f;
    union {
        f32 f;
        u32 s;
    } out;
    g->seed = g->seed * 0x19660d + 0x3c6ef35f;
    out.s = (g->seed >> 9) | 0x3f800000;
    return out.f - one;
}

static inline bool tzokRoomActive(void* self) {
    s32 room = *(s32*)((char*)self + 0x354);
    bool active = false;
    if (room != 0 && AreaManager_IsSwitchSet(GetAreaManager(), room)) active = true;
    return active;
}


// ---- fn_80206758_dtor.cpp ----
extern "C" void __dt__5ActorFv(void* this_, int flag);
#ifndef dtor_80084580
#define dtor_80084580(p) (::operator delete(p))
#endif
extern "C" void ReleaseEmitter(void* handle);
extern "C" void* TzokManager_Get(void);
extern "C" void fn_802049E0(void* base, void* this_);
extern void* lbl_804A5A30[];
extern void* lbl_804A46F4[];
extern void* lbl_804A4808[];
extern void* lbl_8049CC34[];

extern "C" void* fn_80206758(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        char* p = (char*)this_;
        *(void**)p = lbl_804A5A30;
        ReleaseEmitter(*(void**)(p + 0x358));
        void* base = TzokManager_Get();
        fn_802049E0(base, this_);
        if (this_ != 0) {
            *(void**)p = lbl_804A46F4;
            if (this_ != 0) {
                *(void**)p = lbl_804A4808;
                if (p + 0x270 != 0) {
                    if (p + 0x294 != 0) {
                        *(void**)(p + 0x294) = lbl_8049CC34;
                    }
                }
                __dt__5ActorFv(this_, 0);
            }
        }
        if (freeFlag > 0) {
            dtor_80084580(this_);
        }
    }
    return this_;
}

struct TzokActor {
    u8 pad0[4];
    s32 mRoom;
    u8 pad8[4];
    f32 mX;
    f32 mY;
    f32 mZ;
    u8 pad18[0x94 - 0x18];
    u16 m94;
    u8 pad96[0xc4 - 0x96];
    u8 mc4;
    u8 padc5[0x248 - 0xc5];
    s32 mState;
};

struct TzokGlobals {
    u8 pad0[0x24];
    void* m24;
};

extern TzokGlobals* gGraphicsMgr;
extern "C" void Camera_AddFocusPoint(void* mgr, f32* pos);

extern "C" BOOL fn_80204D44(TzokActor* self) {
    BOOL r = FALSE;
    if (self->m94 == 1 || self->mc4 != 0) {
        r = TRUE;
    }
    return r;
}

extern "C" void fn_80204D6C(TzokActor* self) {
    if (self->mState != 9 && self->mState != 8) {
        Camera_AddFocusPoint(gGraphicsMgr->m24, &self->mX);
    }
}

extern "C" void* Player_GetFacingByIndex(void* a);
extern "C" s16 DirectionToAngle(void* a);
extern "C" f32* GetPlayerPos(void* a);
extern "C" s32 GetPlayerRoom(void* a);
extern "C" u8 IsPlayerLinked(void* a);
extern "C" void* GetPlayerLinkTargetIndex(void* a);
extern "C" f32* GetPlayerPosition(void* a);
extern "C" void ItemBase_UpdatePhysics(void);
extern f32 lbl_8053F860;
extern "C" void fn_80204DAC(void* this_) {
    char* p = (char*)this_;
    if (*(s32*)(p + 0x248) == 3) {
        if (*(u8*)(p + 0xc4) != 0) {
            *(void**)(p + 0x98) = Player_GetFacingByIndex(*(void**)(p + 0xc8));
            *(s16*)(p + 0x33c) = DirectionToAngle(*(void**)(p + 0x98));
            TzokVec3* src = (TzokVec3*)GetPlayerPos(*(void**)(p + 0xc8));
            *(f32*)(p + 0xc) = src->x;
            *(f32*)(p + 0x10) = src->y;
            *(f32*)(p + 0x14) = src->z;
            *(f32*)(p + 0x3c) = 0.0f;
            *(f32*)(p + 0x40) = 0.0f;
            *(f32*)(p + 0x44) = 0.0f;
            if (*(s32*)(p + 4) != GetPlayerRoom(*(void**)(p + 0xc8))) {
                *(s32*)(p + 4) = GetPlayerRoom(*(void**)(p + 0xc8));
                *(s32*)(p + 0x2a8) = 0;
                void* obj = *(void**)(p + 0xc8);
                if (IsPlayerLinked(obj)) {
                    obj = GetPlayerLinkTargetIndex(obj);
                }
                TzokVec3* pos = (TzokVec3*)GetPlayerPosition(obj);
                *(TzokVec3*)(p + 0x32c) = *pos;
            }
        }
    } else if ((*(u32*)(p + 0x230) & 7) == 0) {
        ItemBase_UpdatePhysics();
    }
}

extern "C" void fn_80204EB8(TzokActor* self) {
    bool outside = false;
    if (self->m94 == 1 && !IsGbaRoom(self->mRoom)) {
        s32 room = self->mRoom;
        u8* cfg = (u8*)GetAreaManager();
        f32* rect = (f32*)(room < 8 ? cfg + 0xcc : cfg + 0xdc);
        f32 x = self->mX;
        bool inside = false;
        if (x >= rect[0] && self->mY >= rect[1] && x < rect[2] && self->mY < rect[3]) {
            inside = true;
        }
        if (!inside) {
            outside = true;
        }
    }
    if (outside) {
        return;
    }
    switch (self->mState) {
    case 1:
    case 2:
    case 6:
    case 8:
        break;
    default:
        return;
    }
    if (fn_802046FC(TzokManager_Get(), (u8*)self + 0x3c, &self->mX) != 0 &&
        (*(u32*)((u8*)self + 0x230) & 0x1000)) {
        Actor_ResolveTerrainCollision((u8*)self, (u8*)self + 0x264, lbl_8053EFC0);
    }
}

extern "C" u8 sincosTable___5JMath[];
struct TzokVt {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
};
extern "C" void Actor_CalcStepToPos(TzokActor* self, TzokVec3* pos, f32* out, f32 scale);
extern "C" void fn_80204FEC(TzokActor* self) {
    struct SinCos { f32 s; f32 c; };
    ((TzokVt*)self)->v31();
    bool outside = false;
    if (self->m94 == 1 && !IsGbaRoom(self->mRoom)) {
        s32 room = self->mRoom;
        u8* cfg = (u8*)GetAreaManager();
        f32* rect = (f32*)(room < 8 ? cfg + 0xcc : cfg + 0xdc);
        f32 x = self->mX;
        bool inside = false;
        if (x >= rect[0] && self->mY >= rect[1] && x < rect[2] && self->mY < rect[3]) {
            inside = true;
        }
        if (!inside) {
            outside = true;
        }
    }
    if (outside) {
        *(f32*)((u8*)self + 0x3c) = 0.0f;
        *(f32*)((u8*)self + 0x40) = 0.0f;
        return;
    }
    f32 out[2];
    switch (self->mState) {
    case 4:
        break;
    case 3:
    case 7:
        *(f32*)((u8*)self + 0x3c) = 0.0f;
        *(f32*)((u8*)self + 0x40) = 0.0f;
        break;
    case 5:
        out[0] = *(f32*)((u8*)self + 0x360);
        out[1] = *(f32*)((u8*)self + 0x364);
        *(f32*)((u8*)self + 0x3c) = out[0];
        *(f32*)((u8*)self + 0x40) = out[1];
        break;
    case 6:
    case 8:
    case 9:
        out[0] = ((SinCos*)sincosTable___5JMath)[(u16)*(s16*)((u8*)self + 0x33c) >> 5].s;
        out[1] = ((SinCos*)sincosTable___5JMath)[(u16)*(s16*)((u8*)self + 0x33c) >> 5].c;
        *(f32*)((u8*)self + 0x3c) = out[0] * *(f32*)((u8*)self + 0x254);
        *(f32*)((u8*)self + 0x40) = out[1] * *(f32*)((u8*)self + 0x254);
        break;
    default:
        Actor_CalcStepToPos(self, (TzokVec3*)((u8*)self + 0x32c), out, *(f32*)((u8*)self + 0x254));
        *(f32*)((u8*)self + 0x3c) = out[0];
        *(f32*)((u8*)self + 0x40) = out[1];
        break;
    }
}

extern "C" void fn_80230C6C(s32 id);
extern "C" void Tzok_SetState(u8* self, s32 n);
extern "C" u8 Player_IsAvailable(s32 idx);
extern "C" u8 fn_80239C00(s32 idx, void* buf, s32 room);
extern "C" u8 TryPlayerPickUpActor(s32 idx, void* a, s32 b, s32 c);
extern "C" void Actor_GetHitBox(void* self, void* buf);
extern "C" void fn_801CE0A4(void* self, s32 param);
extern "C" void fn_8020FADC(void* self);
// Per-frame update of the TZOK actor: releases a held player, drops into the
// "room active" state (9), counts down its target-lock timers, and while on
// screen grabs the first available player touching it (state 3) before
// running the common ItemBase tick and post-update.
extern "C" void Tzok_Update(char* this_, int arg) {
    char* self = this_;
    s32 roomIdx;
    bool roomActive;
    if (*(u8*)(self + 0xc4) != 0 && *(s32*)(self + 0xc8) >= 0 && *(s32*)(self + 0xc8) < 4) {
        if (*(u8*)TzokManager_Get() != 0 || tzokRoomActive(self)) {
            fn_80230C6C(*(s32*)(self + 0xc8));
        }
    }
    roomActive = false;
    roomIdx = *(s32*)(self + 0x354);
    if (roomIdx != 0 && AreaManager_IsSwitchSet(GetAreaManager(), roomIdx)) {
        roomActive = true;
    }
    if (roomActive) {
        switch (*(s32*)(self + 0x248)) {
        case 3:
        case 4:
        case 5:
        case 7:
        case 9:
            break;
        default:
            Tzok_SetState((u8*)self, 9);
        }
    }
    if (*(u8*)(self + 0x348) != 0) {
        *(u8*)(self + 0x348) -= 1;
    }
    if (*(u8*)(self + 0x349) != 0) {
        *(u8*)(self + 0x349) -= 1;
    }
    s32 room;
    bool outside = false;
    if (*(u16*)(self + 0x94) == 1 && !IsGbaRoom(*(s32*)(self + 4))) {
        room = *(s32*)(self + 4);
        u8* area = (u8*)GetAreaManager();
        f32* bounds;
        if (room < 8) bounds = (f32*)(area + 0xcc);
        else bounds = (f32*)(area + 0xdc);
        f32 x = *(f32*)(self + 0xc);
        bool inside = false;
        if (x >= bounds[0] && *(f32*)(self + 0x10) >= bounds[1] && x < bounds[2] && *(f32*)(self + 0x10) < bounds[3]) {
            inside = true;
        }
        if (!inside) {
            outside = true;
        }
    }
    if (!outside) {
        s32 state = *(s32*)(self + 0x248);
        switch (state) { case 3: case 4: case 9: break; default: {
            if (*(u8*)TzokManager_Get() == 0 && !tzokRoomActive(self)) {
                f32 hitBox[6];
                Actor_GetHitBox(self, hitBox);
                s32 selfRoom;
                s32 player = 0;
                do {
                    if (Player_IsAvailable(player)) {
                    selfRoom = *(s32*)(self + 4);
                    s32 playerRoom = GetPlayerRoom((void*)player);
                    if (playerRoom == selfRoom &&
                        fn_80239C00(player, hitBox, *(s32*)(self + 4)) && TryPlayerPickUpActor(player, *(void**)(self + 0x198), 1, 0)) {
                        Tzok_SetState((u8*)self, 3);
                        break;
                    }
                    }
                    player++;
                } while (player < 4);
            }
        }
        }
        fn_801CE0A4(self, arg);
        fn_8020FADC(self);
    }
}

extern "C" void fn_801D22A0(void* obj, s32 a, s32 b);
extern "C" void fn_801D2264(void* obj, s32 a, s32 b);
extern "C" void AnmSeqCtrl_SetSeq(void* obj, s32 a, s32 b, s32 c);
extern "C" void fn_801CE4BC(void* this_);
extern "C" void fn_80205478(void* this_) {
    char* p = (char*)this_;
    s32 state = *(s32*)(p + 0x248);
    switch (state) {
    case 5:
    case 7:
        return;
    }
    if (*(s32*)(p + 0x350) == 2) {
        fn_801D22A0(p + 0x270, *(s32*)(p + 0x98), 2);
    } else if (state == 0) {
        switch (*(s32*)(p + 0x278)) {
        case 0:
        case 1:
        case 2:
        case 3:
            fn_801D2264(p + 0x270, *(s32*)(p + 0x98), 2);
            break;
        default:
            AnmSeqCtrl_SetSeq(p + 0x270, *(s32*)(p + 0x98), 2, 0);
            break;
        }
    } else {
        switch (*(s32*)(p + 0x278)) {
        case 0:
        case 1:
        case 2:
        case 3:
            AnmSeqCtrl_SetSeq(p + 0x270, *(s32*)(p + 0x98) + 4, 2, 0);
            break;
        default:
            if (*(s32*)(p + 0x350) == 0) {
                fn_801D22A0(p + 0x270, *(s32*)(p + 0x98) + 4, 2);
            } else {
                fn_801D2264(p + 0x270, *(s32*)(p + 0x98) + 4, 2);
            }
            break;
        }
    }
    fn_801CE4BC(this_);
}

extern "C" void fn_801F11B4(void);
extern "C" u8 Actor_IsRupee(void*);
extern "C" u8 ItemBase_IsPathBlocked(void*,void*,void*,s32);
extern "C" s32 fn_802063FC(u8*);
extern "C" s32 Actor_FindPlayerInRange(void*,void*,f32);
extern "C" s32 fn_801CCF34(s32);
extern "C" u8 fn_801D183C(void*,f32);
extern "C" s16 fn_80217374(void*,s16);
extern "C" s16 fn_8021B904(void*,s16,u8);
extern "C" void fn_801D11FC(void*);
extern "C" void Actor_PlaySound(void*,u32,u32);
extern "C" s32 Rupy_GetValueByKind(void*,u32);
extern "C" u8 Actor_CanTargetPlayer(void*,s32);
extern "C" u8 Actor_IsPlayerInRange(void*,s32,void*,f32);
static inline bool tzokTargetOutOfRange(u8* p) {
    return !Actor_IsPlayerInRange(p,*(s32*)(p+0x338),p+0xc,16.0f*p[0x34c]);
}
struct TzokActorV {
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24();
    virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34();
    virtual void v38(); virtual void v3C(); virtual void v40(); virtual void v44();
    virtual void v48();
    virtual u8 checkLanding(s32 room, void* pos);
};
extern "C" u8 PlayerFollower_UpdatePath(void*);
extern "C" s16 fn_801D02E0(void*,void*);
extern "C" u8 fn_801D2918(void*);
extern "C" void ApproachAngleS16(void*,s16,s32);
extern "C" u32 lbl_8046A288[];
extern "C" s32 ClassifyBamAngleToQuadrant(u32);
extern "C" void fn_802055A4(u8* p, u8 flag) {
    struct Tzok {
        static inline u8 outOfRange(u8* p) {
            u8 out = !Actor_IsPlayerInRange(p,*(s32*)(p+0x338),p+0xc,16.0f*p[0x34c]);
            return out;
        }
        static inline u8 blocked(u8* p, f32* target, s32 room) {
            return ItemBase_IsPathBlocked(p,p+0xc,target,room);
        }
        static inline f32 rand01() {
            TzokRng* g = gGameContext;
            g->seed = g->seed * 0x19660d + 0x3c6ef35f;
            u32 bits = (g->seed >> 9) | 0x3f800000;
            return *(f32*)&bits - 1.0f;
        }
        // Whether the item it was after is gone or out of reach.
        static inline bool isItemLost(u8* p) {
            s32 id=*(s32*)(p+0x340);
            bool lost=true;
            if(id>=0) {
                u8* item=(u8*)ActorPool_GetByHandle(GetActorPool(),id);
                if(item && Actor_IsRupee(item) && !ItemBase_IsPathBlocked(p,p+0xc,item+0xc,*(s32*)(p+4))) lost=false;
            }
            return lost;
        }
        // Takes the most valuable rupee that still fits out of what was stolen; returns its kind.
        static inline s32 takeKind(u8* p) {
            s32 kind;
            for(s32 i=11;i>=0;i--) {
                if(*(u32*)(p+0x344)>=lbl_8046A288[i*2+1]) {
                    kind=lbl_8046A288[i*2];
                    *(u32*)(p+0x344)-=lbl_8046A288[i*2+1];
                    break;
                }
            }
            return kind;
        }
    };
    u8* obj;
    if (flag) fn_801F11B4();
    else switch (*(s32*)(p+0x248)) { case 1:case 2:
        if (((TzokActorV*)p)->checkLanding(*(s32*)(p+4),p+0xc)) {
            *(f32*)(p+0xc)=*(f32*)(p+0x18);
            *(f32*)(p+0x10)=*(f32*)(p+0x1c);
            Tzok_SetState(p,0);
        }
        break;
    }
    if (p[0x348]) *(s32*)(p+0x340)=-1;
    else {
        switch (*(s32*)(p+0x248)) {
        case 3: case 4: case 5: case 7: case 9: *(s32*)(p+0x340)=-1; break;
        default:
            if(Tzok::isItemLost(p)) *(s32*)(p+0x340)=fn_802063FC(p);
        }
    }
    if(p[0x349]) *(s32*)(p+0x338)=-1;
    else {
        switch(*(s32*)(p+0x248)) {
        case 3:case 4:case 5:case 7:case 9: *(s32*)(p+0x338)=-1; break;
        case 2:case 6: break;
        default: *(s32*)(p+0x338)=Actor_FindPlayerInRange(p,p+0xc,16.0f*p[0x34b]); break;
        }
    }
    switch(*(s32*)(p+0x248)) {
    case 0:case 8:
        if(*(s32*)(p+0x340)>=0) Tzok_SetState(p,1);
        else if(*(s32*)(p+0x338)>=0) {
            if(fn_801CCF34(*(s32*)(p+0x338))<=0 && !Tzok::blocked(p,GetPlayerPosition((void*)*(s32*)(p+0x338)),*(s32*)(p+4))) Tzok_SetState(p,6);
            else if(fn_801D183C(p,0.0f)) Tzok_SetState(p,2);
        }
        if(*(s32*)(p+0x248)==0) {
            if(*(u16*)(p+0x94)==1) Tzok_SetState(p,8);
            else *(s16*)(p+0x33c)=fn_80217374(p+0x368,*(s16*)(p+0x33c));
        } else if(*(s32*)(p+0x248)==8) {
            if(flag) fn_801D11FC(p);
            *(s16*)(p+0x33c)=fn_8021B904(p+0x374,*(s16*)(p+0x33c),flag);
        }
        break;
    case 1: {
        s32 actorID=*(s32*)(p+0x340);
        if(actorID<0) {Tzok_SetState(p,0);break;}
        u8* actor=(u8*)ActorPool_GetByHandle(GetActorPool(),actorID);
        *(TzokVec3*)(p+0x32c)=*(TzokVec3*)(actor+0xc);
        f32 dx=*(f32*)(p+0x32c)-*(f32*)(p+0xc);
        f32 dy=*(f32*)(p+0x330)-*(f32*)(p+0x10);
        f32 dx2=dx*dx; f32 dy2=dy*dy;
        if(dx2+dy2<=100.0f) {
            Actor_PlaySound(p,0x4009f,0);
            s32 amount=Rupy_GetValueByKind(actor,*(u32*)(actor+0x90)&255);
            s32 value=amount;
            if(amount>3000)value=3000;else if(amount<1)value=1;
            *(s32*)(p+0x344)+=value;
            u32 handle=*(u32*)(p+0x198);
            *(u16*)(actor+0x94)=1;
            *(u32*)(actor+0x264)=handle;
            actor[0x282]=1;
            *(s32*)(actor+0x230)=3;
            *(s32*)(p+0x340)=fn_802063FC(p);
        }
        break;
    }
    case 2:
        if(*(s32*)(p+0x340)>=0) {Tzok_SetState(p,1);break;}
        if(*(s32*)(p+0x338)<0 || fn_801CCF34(*(s32*)(p+0x338))<=0 || !Actor_CanTargetPlayer(p,*(s32*)(p+0x338)) || Tzok::outOfRange(p)) {Tzok_SetState(p,0);break;}
        if(!PlayerFollower_UpdatePath(p)) {Tzok_SetState(p,0);break;}
        *(s16*)(p+0x33c)=fn_801D02E0(p,p+0x32c);
        break;
    case 3: if(!p[0xc4])Tzok_SetState(p,4); break;
    case 4:
        if(*(f32*)(p+0x14)<=0.0f) {
            while(*(u32*)(p+0x344)!=0) {
                JGeometry::TVec3f v;
                JGeometry::TVec3f pos;
                s32 kind=Tzok::takeKind(p);
                pos.set(*(f32*)(p+0xc),*(f32*)(p+0x10),24.0f+*(f32*)(p+0x14));
                s32 id=Actor_Spawn(GetActorPool(),0x52555059,*(s32*)(p+4),&pos,kind);
                if(id>=0) {
                    obj=(u8*)ActorPool_GetByHandle(GetActorPool(),id);
                    if(obj) {
                        v.set(1.2f*(2.0f*Tzok::rand01()-1.0f),1.2f*(2.0f*Tzok::rand01()-1.0f),6.0f+3.0f*Tzok::rand01());
                        *(JGeometry::TVec3f*)(obj+0x3c)=v;
                    }
                }
            }
            Tzok_SetState(p,0);
        }
        break;
    case 5: if(fn_801D2918(p+0x35c))Tzok_SetState(p,7); break;
    case 6:
        if(*(s32*)(p+0x340)>=0) {Tzok_SetState(p,1);break;}
        if(*(s32*)(p+0x338)<0 || fn_801CCF34(*(s32*)(p+0x338))>0 || !Actor_CanTargetPlayer(p,*(s32*)(p+0x338)) || Tzok::outOfRange(p) || Tzok::blocked(p,GetPlayerPosition((void*)*(s32*)(p+0x338)),*(s32*)(p+4))) {Tzok_SetState(p,0);break;}
        if(flag) fn_801D11FC(p);
        else ApproachAngleS16(p+0x33c,(s16)(Actor_AngleToPlayerRecord(p,*(s32*)(p+0x338))-0x8000),0x200);
        break;
    case 7: if(*(s32*)(p+0x24c)>=60)Tzok_SetState(p,0); break;
    case 9:
        if(flag)fn_801D11FC(p);
        *(s16*)(p+0x33c)=fn_8021B904(p+0x374,*(s16*)(p+0x33c),flag);
        break;
    }
    switch(*(s32*)(p+0x248)) {
    case 0:case 6:case 8:case 9:
        *(s32*)(p+0x98)=ClassifyBamAngleToQuadrant((u16)*(s16*)(p+0x33c));break;
    case 3:case 4:case 5:case 7: break;
    default:
        *(s16*)(p+0x33c)=fn_801D02E0(p,p+0x32c);
        *(s32*)(p+0x98)=ClassifyBamAngleToQuadrant((u16)*(s16*)(p+0x33c));break;
    }
}

extern "C" void Tzok_SetState(u8* self, s32 nextState) {
    // Reset movement and targeting for the new state, preserving wander timers across the transition.
    TzokThief* thief = (TzokThief*)self;
    if (nextState == TZOK_RECOVER) {
        switch (thief->state) {
        case TZOK_HIT:
        case TZOK_FALL:
            return;
        }
    }
    switch (thief->state) {
    case TZOK_CHASE_ITEM:
    case TZOK_CHASE_PLAYER:
    case TZOK_HIT:
        thief->flags &= ~TZOK_CHASE_FLAG;
        break;
    }
    switch (nextState) {
    case TZOK_IDLE:
        thief->targetItem = -1;
        thief->targetPlayer = -1;
        thief->targetSpeed = 0.0f;
        thief->unk2a8 = 0;
        TurnTimer_Reset(self + TZOK_TURN_TIMER_OFFSET);
        break;
    case TZOK_CHASE_ITEM:
        thief->targetItem = -1;
        thief->itemCooldown = TZOK_TARGET_COOLDOWN;
        thief->targetSpeed = ((const TzokVariantParams*)sTzokVariantParams)[thief->variant].moveSpeed;
        thief->unk2a8 = 0;
        thief->flags |= TZOK_CHASE_FLAG;
        break;
    case TZOK_CHASE_PLAYER: {
        const TzokVariantParams* __restrict params = (const TzokVariantParams*)sTzokVariantParams;
        thief->playerCooldown = TZOK_TARGET_COOLDOWN;
        thief->targetSpeed = params[thief->variant].chaseSpeed;
        thief->flags |= TZOK_CHASE_FLAG;
        break;
    }
    case TZOK_HIT: {
        s32 noTarget = -1;
        f32 zero = 0.0f;
        thief->targetItem = noTarget;
        thief->targetPlayer = noTarget;
        thief->speed = zero;
        thief->targetSpeed = zero;
        thief->velocity[0] = zero;
        thief->velocity[1] = zero;
        thief->velocity[2] = zero;
        thief->unk2a8 = 0;
        thief->flags |= TZOK_CHASE_FLAG;
        break;
    }
    case TZOK_FALL:
        thief->unk110 = -1;
        break;
    case TZOK_WAIT:
        thief->targetItem = -1;
        thief->targetPlayer = -1;
        thief->unk2a8 = 0;
        break;
    case TZOK_FLEE:
        thief->targetItem = -1;
        thief->itemCooldown = TZOK_TARGET_COOLDOWN;
        thief->targetSpeed = ((const TzokVariantParams*)sTzokVariantParams)[thief->variant].moveSpeed;
        thief->unk2a8 = 0;
        thief->heading = Actor_AngleToPlayerRecord(self, thief->targetPlayer) - 0x8000;
        break;
    case TZOK_RECOVER: {
        s32 noTarget = -1;
        f32 zero = 0.0f;
        thief->targetItem = noTarget;
        thief->targetPlayer = noTarget;
        thief->speed = zero;
        thief->targetSpeed = zero;
        thief->unk2a8 = 0;
        break;
    }
    case TZOK_START_WANDER:
        thief->targetItem = -1;
        thief->targetPlayer = -1;
        thief->targetSpeed = ((const TzokVariantParams*)sTzokVariantParams)[thief->variant].moveSpeed;
        thief->unk2a8 = 0;
        WanderAngle_Init(self + TZOK_WANDER_OFFSET, thief->heading);
        break;
    case TZOK_WANDER:
        if (thief->state != TZOK_START_WANDER) {
            thief->targetItem = -1;
            thief->targetPlayer = -1;
            thief->targetSpeed = ((const TzokVariantParams*)sTzokVariantParams)[thief->variant].moveSpeed;
            thief->unk2a8 = 0;
            WanderAngle_Init(self + TZOK_WANDER_OFFSET, thief->heading);
        }
        break;
    }
    thief->stateFrames = 0;
    thief->state = nextState;
}

struct TzokPt { f32 x, y; };
extern TzokPt lbl_8053AC60;

static inline f32 tzokDist2(TzokActor* p) {
    f32 dy = p->mY - lbl_8053AC60.y;
    f32 dx = p->mX - lbl_8053AC60.x;
    f32 dy2 = dy * dy;
    f32 dx2 = dx * dx;
    return dx2 + dy2;
}

extern "C" s32 fn_802068A0(TzokActor** a, TzokActor** b) {
    s32 r = 0;
    f32 da = tzokDist2(*a);
    f32 db = tzokDist2(*b);
    if (da < db) {
        r = -1;
    } else if (da > db) {
        r = 1;
    }
    return r;
}

extern "C" void fn_801D1974(void* self);
extern "C" void TurnTimer_Reset(void* p);
extern "C" void* fn_80206810(u8* self) {
    fn_801D1974(self);
    *(void***)self = lbl_804A5A30;
    *(s32*)(self + 0x340) = -1;
    *(s32*)(self + 0x344) = 0;
    self[0x348] = 0;
    self[0x349] = 0;
    self[0x34a] = 0;
    self[0x34b] = 0;
    self[0x34c] = 0;
    *(s32*)(self + 0x350) = 0;
    *(s32*)(self + 0x354) = 0;
    *(s32*)(self + 0x358) = 0;
    *(s32*)(self + 0x35c) = 0;
    *(f32*)(self + 0x360) = 0.0f;
    *(f32*)(self + 0x364) = 0.0f;
    TurnTimer_Reset(self + 0x368);
    WanderAngle_Init(self + 0x374, 0);
    return self;
}

extern "C" bool IsGbaRoom(s32 id);

struct TzokRect { f32 x0, y0, x1, y1; };

static inline u8 tzokInRect(TzokRect* r, f32* p) {
    return p[0] >= r->x0 && p[1] >= r->y0 && p[0] < r->x1 && p[1] < r->y1;
}

static inline TzokRect* tzokRoomRect(s32 room) {
    u8* cfg = (u8*)GetAreaManager();
    return room < 8 ? (TzokRect*)(cfg + 0xcc) : (TzokRect*)(cfg + 0xdc);
}

#pragma opt_propagation off
extern "C" BOOL fn_8020609C(const TzokActor* self) {
    s32 room;
    u16 state = self->m94;
    BOOL r;
    const TzokActor* actor = self;
    r = FALSE;
    if (state == 1) {
        if (!IsGbaRoom(actor->mRoom)) {
            room = actor->mRoom;
            u8* cfg = (u8*)GetAreaManager();
            f32* rect = (f32*)(room < 8 ? cfg + 0xcc : cfg + 0xdc);
            f32 x = actor->mX;
            bool inside = false;
            if (x >= rect[0] && actor->mY >= rect[1] && x < rect[2] && actor->mY < rect[3]) inside = true;
            if (!inside) r = TRUE;
        }
    }
    return r;
}
#pragma opt_propagation reset

union TzokRandomFloat {
    f32 f;
    u32 u;
};

static inline bool tzokCoinFlip() {
    TzokRandomFloat out;
    TzokRng* g;
    f32 raw;
    f32 one;
    g = gGameContext;
    one = 1.0f;
    g->seed = g->seed * 0x19660d + 0x3c6ef35f;
    out.u = (g->seed >> 9) | 0x3f800000;
    raw = out.f;
    return raw - one < 0.5f;
}

// Random velocity for a dropped rupee: spread sideways, always upwards.
static inline void tzokScatter(JGeometry::TVec3f& vel) {
    TzokRandomFloat ux;
    TzokRandomFloat uy;
    TzokRandomFloat uz;
    TzokRng* gx;
    TzokRng* gy;
    TzokRng* gz;
    f32 one;
    f32 spread;
    f32 two;
    f32 randX;
    f32 x;
    f32 y;
    f32 randY;
    f32 randZ;
    f32 lift;
    f32 z;
    gz = gGameContext;
    gz->seed = gz->seed * 0x19660d + 0x3c6ef35f;
    uz.u = (gz->seed >> 9) | 0x3f800000;
    one = 1.0f;
    two = 2.0f;
    spread = 1.5f;
    lift = -0.5f;
    randZ = uz.f;
    randZ -= one;
    z = lift * randZ;
    gy = gGameContext;
    gy->seed = gy->seed * 0x19660d + 0x3c6ef35f;
    uy.u = (gy->seed >> 9) | 0x3f800000;
    randY = uy.f;
    randY -= one;
    randY = two * randY - one;
    y = spread * randY;
    gx = gGameContext;
    gx->seed = gx->seed * 0x19660d + 0x3c6ef35f;
    ux.u = (gx->seed >> 9) | 0x3f800000;
    randX = ux.f;
    x = randX - one;
    x = two * x - one;
    x = spread * x;
    vel.x = x;
    vel.y = y;
    vel.z = z;
}

#pragma opt_propagation off
// Scatter a share of the stolen rupees, favoring multiples of 20 in GBA rooms.
extern "C" void Tzok_DropStolenRupees(char* actor) {
    s32 kind;
    u32 remaining;
    u32 amount;
    bool gbaRoom;

    if (*(u32*)(actor + 0x344) != 0) {
        gbaRoom = IsGbaRoom(*(s32*)(actor + 4));
        {
            u32 dropLimit = RandomInt(31) + 20;
            amount = *(u32*)(actor + 0x344);
            if (amount >= dropLimit) {
                amount = dropLimit;
            }
        }
        remaining = amount;
        if (gbaRoom && amount >= 20) {
            remaining = amount - amount % 20;
        }
        *(u32*)(actor + 0x344) -= remaining;
        while (remaining != 0) {
            if (remaining >= 50) {
                kind = TZOK_RUPEE_50;
                remaining -= 50;
            } else if (remaining >= 20 && (gbaRoom || tzokCoinFlip())) {
                kind = TZOK_RUPEE_20;
                remaining -= 20;
            } else if (remaining >= 5 && (gbaRoom || tzokCoinFlip())) {
                kind = TZOK_RUPEE_5;
                remaining -= 5;
            } else {
                kind = TZOK_RUPEE_1;
                remaining -= 1;
            }
            s32 handle = Actor_Spawn(GetActorPool(), 'RUPY', *(s32*)(actor + 4), actor + 0xc, kind);
            if (handle < 0) {
                continue;
            }
            char* rupee = (char*)ActorPool_GetByHandle(GetActorPool(), handle);
            if (rupee == 0) {
                continue;
            }
            JGeometry::TVec3f velocity;
            tzokScatter(velocity);
            *(JGeometry::TVec3f*)(rupee + 0x3c) = velocity;
        }
    }
}
#pragma opt_propagation reset
extern "C" void* GetActorPool(void);
extern "C" s32 fn_801F7274(void* pool, s32 param, void* out, s32 exceptId);
extern "C" u8 ItemBase_IsPathBlocked(void* this_, void* a, void* b, s32 c);
extern "C" void qsort(void* base, size_t nmemb, size_t size, s32 (*compar)(void*, void*));
extern "C" s32 fn_802063FC(u8* this_) {
    TzokPt pt;
    TzokActor* list[1024];
    s32 count;
    s32 n;
    s32 i;
    s32 result;
    TzokActor** p;

    pt.x = *(f32*)(this_ + 0xc);
    pt.y = *(f32*)(this_ + 0x10);
    count = fn_801F7274(GetActorPool(), *(s32*)(this_ + 4), list, -1);
    if (count >= 2) {
        lbl_8053AC60 = pt;
        qsort(list, count, 4, (s32 (*)(void*, void*))fn_802068A0);
    }
    p = list;
    result = -1;
    n = count > 20 ? 20 : count;
    for (i = 0; i < n; i++, p++) {
        if (ItemBase_IsPathBlocked(this_, &pt, &(*p)->mX, *(s32*)(this_ + 4)) == 0) {
            result = *(s32*)((u8*)*p + 0x198);
            break;
        }
    }
    return result;
}

// NEW ACTOR (vtable lbl_804A5A30). Room-membership predicate: true
// when this->0x354 (a room index) is set and matches via the confirmed
// GetAreaManager/AreaManager_IsSwitchSet pair.
extern "C" bool Tzok_IsSwitchSet(void* this_) {
    bool result = false;
    s32 roomIdx = *(s32*)((char*)this_ + 0x354);
    if (roomIdx != 0) {
        if (AreaManager_IsSwitchSet(GetAreaManager(), roomIdx)) {
            result = 1;
        }
    }
    return result;
}

extern "C" void fn_80206538(void* this_) {
    char* p = (char*)this_;
    u32 v;
    s32 w;
    ItemBase_Init(this_);
    v = *(u32*)(p + 0x90) & 0xf;
    *(u8*)(p + 0x34a) = v > 9 ? 9 : v;
    v = (*(u32*)(p + 0x90) >> 8) & 0xff;
    *(u8*)(p + 0x34b) = v > 3 ? v : 3;
    v = (*(u32*)(p + 0x90) >> 16) & 0xff;
    *(u8*)(p + 0x34c) = v > 3 ? v : 3;
    if (*(u8*)(p + 0x34c) <= *(u8*)(p + 0x34b)) {
        *(u8*)(p + 0x34c) = *(u8*)(p + 0x34b) + 1;
    }
    w = (*(u32*)(p + 0x90) >> 24) & 3;
    *(s32*)(p + 0x350) = w < 3 ? w : 3;
    *(u32*)(p + 0x354) = *(u32*)(p + 0x90) >> 27;
    fn_802072E4(this_);
    *(f32*)(p + 0x80) = -8.0f;
    *(f32*)(p + 0x84) = -8.0f;
    *(f32*)(p + 0x88) = 8.0f;
    *(f32*)(p + 0x8c) = 8.0f;
    *(u32*)(p + 0xb0) = 0x51303;
    *(u32*)(p + 0x230) |= 0x200;
    *(s32*)(p + 0x108) = 1000;
    *(s32*)(p + 0x244) = *(s32*)(p + 0x108);
    *(f32*)(p + 0x32c) = *(f32*)(p + 0xc);
    *(f32*)(p + 0x330) = *(f32*)(p + 0x10);
    *(f32*)(p + 0x334) = *(f32*)(p + 0x14);
    *(s16*)(p + 0x33c) = DirectionToAngle(*(void**)(p + 0x98));
    *(s32*)(p + 0x248) = 0;
    *(s32*)(p + 0x24c) = 0;
    *(s32*)(p + 0x250) = -1;
    *(f32*)(p + 0x254) = 0.0f;
    *(f32*)(p + 0x258) = 0.0f;
    AnmSeqCtrl_SetSequenceTable(p + 0x270, lbl_804A59B0 + (*(s32*)(p + 0x350) << 5), 8);
    AnmSeqCtrl_SetSeq(p + 0x270, *(s32*)(p + 0x98), 2, 0);
    fn_801D1D60(p + 0x270);
    fn_80204A20(TzokManager_Get(), this_);
    if (tzokRoomActive(this_)) {
        *(f32*)(p + 0x60) = 1.0f;
        *(f32*)(p + 0x64) = 1.0f;
        *(f32*)(p + 0x68) = -1.0f;
        *(f32*)(p + 0x6c) = -1.0f;
        *(f32*)(p + 0x70) = *(f32*)(p + 0x60);
        *(f32*)(p + 0x74) = *(f32*)(p + 0x64);
        *(f32*)(p + 0x78) = *(f32*)(p + 0x68);
        *(f32*)(p + 0x7c) = *(f32*)(p + 0x6c);
        *(s32*)(p + 0xb0) = 0;
        *(u8*)(p + 0x11c) = 0;
        TzokManager_Get();
        fn_80204834();
    }
}

#include "JSystem/JAudio/JASFakeMatchFSA.h"
