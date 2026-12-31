// TU 0x802233a4-0x802242f4.
// Function bodies from EverydaySimpleDev/FSA-Decomp (CC0), commit 09725c3.
#include "types.h"

// ---- fn_80223534.cpp ----
extern "C" void fn_80221184(void* this_);
extern "C" void* GetParticleSystem();
extern "C" void forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(void* table, s32 id);
extern "C" void fn_801CDC8C(void* this_, s32 event);
extern "C" void* ReleaseEmitter(void* handle);

extern "C" void fn_80223534(void* this_) {
    fn_80221184(this_);
    char* p = (char*)this_;
    if (*(u32*)(p + 0x2b8) != 0) {
        void* base = GetParticleSystem();
        forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(*(void**)((char*)base + 0xc), *(s32*)(p + 0x2b8));
        *(s32*)(p + 0x2b8) = 0;
    }
    fn_801CDC8C(this_, 0x4000E);
    ReleaseEmitter(*(void**)(p + 0x2bc));
    ReleaseEmitter(*(void**)(p + 0x2c0));
    *(s32*)(p + 0x2bc) = 0;
    *(s32*)(p + 0x2c0) = 0;
}

// ---- fn_80223F90_dtor.cpp ----
extern "C" void* GetParticleSystem();
extern "C" void forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(void* table, s32 id);
extern "C" void fn_801CDC8C(void* this_, s32 event);
extern "C" void* ReleaseEmitter(void* handle);
extern "C" void __dt__5ActorFv(void* this_, int flag);
#ifndef dtor_80084580
#define dtor_80084580(p) (::operator delete(p))
#endif
extern void* lbl_804A6D00[];
extern void* lbl_804A6A00[];
extern void* lbl_804A4808[];
extern void* lbl_8049CC34[];

extern "C" void* fn_80223F90(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        char* p = (char*)this_;
        *(void**)p = lbl_804A6D00;
        if (*(u32*)(p + 0x2b8) != 0) {
            void* base = GetParticleSystem();
            forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(*(void**)((char*)base + 0xc), *(s32*)(p + 0x2b8));
            *(s32*)(p + 0x2b8) = 0;
        }
        fn_801CDC8C(this_, 0x4000E);
        ReleaseEmitter(*(void**)(p + 0x2bc));
        ReleaseEmitter(*(void**)(p + 0x2c0));
        *(s32*)(p + 0x2bc) = 0;
        *(s32*)(p + 0x2c0) = 0;
        if (this_ != 0) {
            *(void**)p = lbl_804A6A00;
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

// ---- fn_80224084_ctor.cpp ----
extern "C" void* fn_802218C8(void* this_);
extern void* lbl_804A6D00[];

extern "C" void* fn_80224084(void* this_) {
    fn_802218C8(this_);
    char* p = (char*)this_;
    *(void**)p = lbl_804A6D00;
    *(s32*)(p + 0x2b8) = 0;
    *(s32*)(p + 0x2bc) = 0;
    *(s32*)(p + 0x2c0) = 0;
    return this_;
}


// ---- fn_802233A4 / fn_802235B0 / fn_80223608 / fn_80223F14 ----
extern "C" {
extern f32 gZnljGravity;
s32 Actor_HitOverlappingPlayers(void* this_, s32 a, s32 b, s32 c);
void fn_80221250(void* this_);
void ItemBase_SetVelocityFromDirection(void* this_);
void fn_80221210(void* this_);
void UpdateEmitterPosition(void* h, void* pos, u32 a, u32 b, u32 c);
void fn_802217C8(void* this_);
void AnmSeqCtrl_SetSeq(void* anim, s32 idx, s32 a, s32 b);

struct Rect_802233A4 {
    Rect_802233A4() {}
    Rect_802233A4(f32 a, f32 b, f32 c, f32 d) { x0 = a; y0 = b; x1 = c; y1 = d; }
    void set(f32 a, f32 b, f32 c, f32 d) { x0 = a; y0 = b; x1 = c; y1 = d; }
    void add(f32 dx, f32 dy) { x0 += dx; y0 += dy; x1 += dx; y1 += dy; }
    bool isValid() const { return x1 - x0 > 0.0f && y1 - y0 > 0.0f; }
    f32 x0, y0, x1, y1;
};

static inline void AddRect_802233A4(f32& x0, f32& y0, f32& x1, f32& y1, f32 dx, f32 dy) {
    x0 += dx;
    y0 += dy;
    x1 += dx;
    y1 += dy;
}

static inline void CalcRect_802233A4(char* p, Rect_802233A4& r) {
    r.set(1.0f, 1.0f, -1.0f, -1.0f);
    if (*(s32*)(p + 0x248) == 5) {
        r.set(-8.0f, -8.0f, 8.0f, 8.0f);
        switch (*(s32*)(p + 0x98)) {
        case 0:
            r.add(16.0f, 0.0f);
            break;
        case 1:
            r.add(-16.0f, 0.0f);
            break;
        case 2:
            r.add(0.0f, 16.0f);
            break;
        case 3:
            r.add(0.0f, -16.0f);
            break;
        }
    }
}

s32 fn_802233A4(void* this_) {
    char* p = (char*)this_;
    s32 ret = 0;
    Rect_802233A4 r;
    CalcRect_802233A4(p, r);
    if (r.x1 - r.x0 > 0.0f && r.y1 - r.y0 > 0.0f) {
        Rect_802233A4 save = *(Rect_802233A4*)(p + 0x60);
        *(Rect_802233A4*)(p + 0x60) = r;
        ret = Actor_HitOverlappingPlayers(this_, *(s32*)(p + 0x114), -1, 1);
        *(Rect_802233A4*)(p + 0x60) = save;
    }
    return ret;
}

void fn_802235B0(void* this_) {
    char* p = (char*)this_;
    switch (*(s32*)(p + 0x248)) {
    case 2:
        fn_80221250(this_);
        break;
    case 6:
        *(f32*)(p + 0x44) += gZnljGravity;
        break;
    default:
        ItemBase_SetVelocityFromDirection(this_);
        break;
    }
}

void fn_80223608(void* this_) {
    char* p = (char*)this_;
    fn_80221210(this_);
    UpdateEmitterPosition(*(void**)(p + 0x2bc), p + 0xc, 0, 0, 1);
    UpdateEmitterPosition(*(void**)(p + 0x2c0), p + 0xc, 0, 0, 1);
}

void fn_80223F14(void* this_) {
    char* p = (char*)this_;
    fn_802217C8(this_);
    *(u32*)(p + 0x98) = *(u32*)(p + 0x90) & 3;
    *(u32*)(p + 0x230) &= ~0x100;
    *(s32*)(p + 0x248) = 4;
    *(s32*)(p + 0x24c) = 0;
    *(s32*)(p + 0x250) = -1;
    *(f32*)(p + 0x254) = 0.0f;
    *(f32*)(p + 0x258) = 0.0f;
    AnmSeqCtrl_SetSeq(p + 0x270, 2, 0, 0);
}
}

// ---- ZnljAttack_Update (update) / ZnljAttack_ProcessCorners (spawn rect corners) ----
#include "JSystem/JGeometry.h"

extern "C" {
extern const f32 lbl_8053FE70;
extern void* lbl_8053AC98;
void fn_80221408(void* this_);
void fn_80221334(void* this_);
void fn_802212AC(void* this_);
void EnemyBase_CheckTrigger(void* this_, s32 t);
void fn_8022149C(void* this_, s32 a);
void Actor_PlaySound(void* this_, s32 p1, s32 p2);
u16 getMapCellType(void* pos, u32 room);
u8 fn_80224B88(void* pos, u32 room);
u8 fn_80224E88(void* pos, u32 room);
s32 fn_801CD30C(s32 val);
void fn_802A20F0(void* mgr, JGeometry::TVec3<f32>* pos, s32 a, u32 room, s32 b, s32 c);
void ZnljAttack_SetState(void* this_, s32 state);
struct Actor_802238CC {
    u32 vtbl;
    u32 room;            // 0x4
    u32 unk8;
    f32 posX;            // 0xC
    f32 posY;            // 0x10
    f32 posZ;            // 0x14
    u8 pad18[0x98 - 0x18];
    s32 dir;             // 0x98
    u8 pad9C[0x248 - 0x9C];
    s32 state;           // 0x248
};
void ZnljAttack_ProcessCorners(const Actor_802238CC* this_);


void ZnljAttack_Update(void* actor, u8 endStrike) {
    // Strike the tile ahead, then jump and spin before returning to the base sequence.
    char* actorBytes = (char*)actor;
    Actor_802238CC* attack = (Actor_802238CC*)actor;
    switch (attack->state) {
    case 0:
        fn_80221408(actor);
        break;
    case 1:
        fn_80221334(actor);
        break;
    case 2:
        fn_802212AC(actor);
        break;
    case 3:
        if (*(s32*)(actorBytes + 0x24c) >= 120) {
            ZnljAttack_SetState(actor, 5);
        }
        break;
    case 4:
        EnemyBase_CheckTrigger(actor, 120);
        if (attack->posZ <= 0.0f) {
            if (*(u32*)(actorBytes + 0x230) & 0x2000) {
                ZnljAttack_SetState(actor, 5);
            } else {
                *(f32*)(actorBytes + 0x44) = lbl_8053FE70;
            }
        }
        break;
    case 5: {
        s32 soundId = 0x400e7;
        if (getMapCellType(&attack->posX, attack->room) == 0x39) {
            soundId = 0x400e8;
        } else if (fn_80224B88(&attack->posX, attack->room)) {
            soundId = 0x400e9;
        } else if (fn_80224E88(&attack->posX, attack->room)) {
            soundId = 0x400ea;
        }
        Actor_PlaySound(actor, soundId, 0);
        ZnljAttack_ProcessCorners(attack);
        if (*(s32*)(actorBytes + 0x24c) > 1 && endStrike) {
            ReleaseEmitter(*(void**)(actorBytes + 0x2bc));
            ReleaseEmitter(*(void**)(actorBytes + 0x2c0));
            *(s32*)(actorBytes + 0x2bc) = 0;
            *(s32*)(actorBytes + 0x2c0) = 0;
            ZnljAttack_SetState(actor, 6);
        }
        break;
    }
    case 6:
        if (*(s32*)(actorBytes + 0x24c) > 1 && attack->posZ <= 0.0f) {
            ZnljAttack_SetState(actor, 7);
        }
        break;
    case 7:
        if (*(s32*)(actorBytes + 0x24c) >= 123) {
            if (*(u32*)(actorBytes + 0x2b8) != 0) {
                void* particles = GetParticleSystem();
                forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(*(void**)((char*)particles + 0xc), *(s32*)(actorBytes + 0x2b8));
                *(s32*)(actorBytes + 0x2b8) = 0;
            }
            fn_801CDC8C(actor, 0x4000E);
            ZnljAttack_SetState(actor, 8);
        } else if (*(s32*)(actorBytes + 0x24c) % 6 == 0) {
            attack->dir = fn_801CD30C(attack->dir);
            AnmSeqCtrl_SetSeq(actorBytes + 0x270, attack->dir, 0, 0);
        }
        break;
    case 8:
        if (*(s32*)(actorBytes + 0x24c) >= 30) {
            fn_8022149C(actor, 1);
        }
        break;
    }
}

extern "C" const f32 lbl_8053FF1C;
void ZnljAttack_ProcessCorners(const Actor_802238CC* this_) {
    f32 x0, y0, x1, y1;
    y0 = x0 = 1.0f;
    y1 = x1 = -1.0f;
    if (this_->state == 5) {
        y0 = x0 = -8.0f;
        y1 = x1 = 8.0f;
        switch (this_->dir) {
        case 0:
            AddRect_802233A4(x0, y0, x1, y1, 16.0f, 0.0f);
            break;
        case 1:
            AddRect_802233A4(x0, y0, x1, y1, -16.0f, 0.0f);
            break;
        case 2:
            AddRect_802233A4(x0, y0, x1, y1, 0.0f, 16.0f);
            break;
        case 3:
            AddRect_802233A4(x0, y0, x1, y1, 0.0f, -16.0f);
            break;
        }
    }
    if (x1 - x0 > 0.0f && y1 - y0 > 0.0f) {
        f32 dx = this_->posX;
        f32 dy = this_->posY;
        x0 += dx;
        y0 += dy;
        x1 += dx;
        y1 += dy;
        u32 room;
        JGeometry::TVec3<f32> a;
        room = this_->room;
        a.set(x0, y0, 0.0f);
        fn_802A20F0(lbl_8053AC98, &a, -1, room, 0, 0);
        JGeometry::TVec3<f32> b;
        room = this_->room;
        b.set(x1, y0, 0.0f);
        fn_802A20F0(lbl_8053AC98, &b, -1, room, 0, 0);
        JGeometry::TVec3<f32> c;
        room = this_->room;
        c.set(x1, y1, 0.0f);
        fn_802A20F0(lbl_8053AC98, &c, -1, room, 0, 0);
        JGeometry::TVec3<f32> d;
        room = this_->room;
        d.set(x0, y1, 0.0f);
        fn_802A20F0(lbl_8053AC98, &d, -1, room, 0, 0);
    }
}

extern "C" void fn_801D22A0(void* anim, s32 idx, s32 a);
extern "C" s32 SpawnParticleEffect(u32 room, void* pos, s32 id, s32 a, s32 b, s32 c, s32 d, s32 e, f32 scale);
extern "C" u8 IsGbaRoom(s32 room);
extern "C" void* GetActorPool(void);
extern "C" s32 fn_801F7884(void* mgr, u32 kind, s32 room);
extern "C" void* ActorPool_GetByHandle(void* mgr, s32 id);
extern "C" void fn_8036D858(void* actor, JGeometry::TVec3<f32>* pos);
extern "C" void* GetAreaManager(void);
extern "C" void AreaManager_ShakeRoom(void* mgr, s32 room, s32 a, f32 b, f32 c);
extern "C" void fn_80134DE4(void* game, s32 a, s32 b);
extern "C" void SpriteMgr_AddWarpEffect(void* h, JGeometry::TVec3<f32>* pos, f32 a, f32 b, s32 c, JGeometry::TVec3<f32>* dir);
extern void* gGameContext;
extern void* gGraphicsMgr;
// Set up the actor's animation, movement, and effects when entering states 5 through 8.
extern "C" void ZnljAttack_SetState(void* actor, s32 nextState) {
    char* actorBytes = (char*)actor;
    JGeometry::TVec3<f32> effectOffset;
    JGeometry::TVec3<f32> effectDirection;
    JGeometry::TVec3<f32> effectPosition;
    JGeometry::TVec3<f32> landingPosition;
    JGeometry::TVec3<f32> particlePosition;
    JGeometry::TVec3<f32> offsetPosition;
    switch (nextState) {
    case 5:
        *(f32*)(actorBytes + 0x258) = 2.5f;
        fn_801D22A0(actorBytes + 0x270, *(s32*)(actorBytes + 0x98) + 0x14, 2);
        *(s32*)(actorBytes + 0x2bc) = SpawnParticleEffect(*(s32*)(actorBytes + 0x4), actorBytes + 0xc, 0x116, 0, 0, 0, 0, 1, 1.0f);
        *(s32*)(actorBytes + 0x2c0) = SpawnParticleEffect(*(s32*)(actorBytes + 0x4), actorBytes + 0xc, 0x115, 0, 0, 0, 0, 1, 1.0f);
        break;
    case 6: {
        *(f32*)(actorBytes + 0x258) = 0.0f;
        JGeometry::TVec3<f32>* velocity = (JGeometry::TVec3<f32>*)(actorBytes + 0x3c);
        velocity->set(-velocity->x, -velocity->y, 0.0f);
        velocity->normalize();
        velocity->scale(1.2f);
        *(f32*)(actorBytes + 0x44) = 4.0f;
        AnmSeqCtrl_SetSeq(actorBytes + 0x270, *(s32*)(actorBytes + 0x98) + 0xc, 0, 0);
        if (!IsGbaRoom(*(s32*)(actorBytes + 0x4))) {
            s32 leafHandle = fn_801F7884(GetActorPool(), 'LFGN', *(s32*)(actorBytes + 0x4));
            if (leafHandle >= 0) {
                void* leafActor = ActorPool_GetByHandle(GetActorPool(), leafHandle);
                if (leafActor != 0) {
                    landingPosition = *(JGeometry::TVec3<f32>*)(actorBytes + 0xc);
                    fn_8036D858(leafActor, &landingPosition);
                }
            }
        }
        Actor_PlaySound(actor, 0x400eb, 0);
        effectOffset.set(0.0f, 0.0f, 0.0f);
        switch (*(s32*)(actorBytes + 0x98)) {
        case 0:
        case 1:
            effectOffset.set(0.0f, -8.0f, 0.0f);
            AreaManager_ShakeRoom(GetAreaManager(), *(s32*)(actorBytes + 0x4), 0, 0.0f, 4.0f);
            break;
        default:
            AreaManager_ShakeRoom(GetAreaManager(), *(s32*)(actorBytes + 0x4), 0, 4.0f, 0.0f);
            break;
        }
        fn_80134DE4(gGameContext, 1, 0);
        effectDirection.set(-velocity->x, -velocity->y, 0.0f);
        effectDirection.normalize();
        offsetPosition = *(JGeometry::TVec3<f32>*)(actorBytes + 0xc);
        offsetPosition += effectOffset;
        effectPosition = offsetPosition;
        if (*(s32*)(actorBytes + 0x4) < 8) {
            SpriteMgr_AddWarpEffect(*(void**)((u8*)gGraphicsMgr + 0x20), &effectPosition, 1.0f, 1.0f, 3, &effectDirection);
        }
        break;
    }
    case 7:
    case 8:
        *(f32*)(actorBytes + 0x254) = 0.0f;
        *(f32*)(actorBytes + 0x258) = 0.0f;
        *(f32*)(actorBytes + 0x3c) = 0.0f;
        *(f32*)(actorBytes + 0x40) = 0.0f;
        fn_801D22A0(actorBytes + 0x270, *(s32*)(actorBytes + 0x98), 0);
        if (nextState == 7) {
            particlePosition = *(JGeometry::TVec3<f32>*)(actorBytes + 0xc);
            *(s32*)(actorBytes + 0x2b8) = SpawnParticleEffect(*(s32*)(actorBytes + 0x4), &particlePosition, 0x565, 0, 1, 0, 0, 1, 0.5f);
            Actor_PlaySound(actor, 0x4000e, 0);
        }
        break;
    }
    *(s32*)(actorBytes + 0x24c) = 0;
    *(s32*)(actorBytes + 0x248) = nextState;
}

}

#include "JSystem/JAudio/JASFakeMatchFSA.h"
