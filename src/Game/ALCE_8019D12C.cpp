#include "types.h"
#include "JSystem/JGeometry/Vec.h"

extern const f32 lbl_8053E440;
extern const f32 lbl_8053E444;
extern const f32 lbl_8053E448;
extern const f32 lbl_8053E44C;
extern const f32 lbl_8053E450;
extern const f32 lbl_8053E454;
extern const f32 lbl_8053E458;
extern "C" void fn_80134DE4(void*, s32, s32);
extern "C" void fn_8022ADE4(void);
extern "C" void Actor_PlaySound(void*, s32, s32);
extern "C" u8 Player_IsEnabled(s32);
extern "C" s32 GetPlayerRoom(s32);
extern "C" void* GetPlayerPosition(s32);
extern "C" void AreaManager_ShakeRoom(void*, s32, s32, f32, f32);

struct AlceActorList {
    u8 unk_0x0[8];
    char* mActors[0x400]; // 0x0008
    s32 mCount; // 0x1008

    s32 getCount() { return mCount; }
    char* getActor(int i) { return mActors[i]; }
};

// Per actor slot: where it was, a countdown (or its 0x16c word) and whether it's being handled
// MWCC constructs the positions before registering the JAS pools in __sinit_ALCE_8019D12C_cpp.
enum { ALCE_SLOT_COUNT = 1024 };
static JGeometry::TVec3<f32> sPositions[ALCE_SLOT_COUNT];
static u32 sWords[ALCE_SLOT_COUNT];
static u8 sFlags[ALCE_SLOT_COUNT];
extern u8 lbl_804C1E30[];
extern "C" void* GetActorPool(void);
extern "C" f32 Actor_GetEffectScale(void*);
extern "C" void* SpawnParticleEffect(u32, void*, f32, s32, s32, s32, s32, s32, s32);
extern "C" void* GetParticleSystem(void);
extern "C" void fn_8013C830(void*, s32, void*);
extern "C" void Actor_PlayDefeatSounds(void*);
extern "C" void detach__5ActorFv(void*);
extern "C" void Actor_Spawn(void*, u32, void*, void*, s32);
extern "C" void Actor_CreateByID(void*, u32, void*, void*, s32, s32, s32);

extern "C" void ReleaseEmitter(void*);
extern "C" void fn_8022ADCC(void);
extern "C" void fn_80134FC4(void*, s32);
extern "C" void fn_8037AE30(void*);
extern "C" void __dt__5ActorFv(void*, s32);
extern "C" void __dl__FPv(void*);
extern char lbl_804A2AB0[];
extern void* gGameContext;
extern void* lbl_8053AD70;
extern u8 lbl_8053ABB0;

struct AlceEmitter {
    u8 unk_0x0[0x24];
    s32 mLifetime; // 0x24
    u8 unk_0x28[0xcc];
    u32 mFlags; // 0xf4
};

struct AlceEmitters {
    u8 unk_0x0[0x260];
    AlceEmitter* mEmitters[2]; // 0x260
};

struct AlceGame {
    u8 unk_0x0[0xb4];
    u32 mSeed; // 0xb4
};

static inline f32 alceRand() {
    union { u32 bits; f32 value; } random;
    AlceGame* game = (AlceGame*)gGameContext;
    game->mSeed = game->mSeed * 0x19660d + 0x3c6ef35f;
    random.bits = (game->mSeed >> 9) | 0x3f800000;
    return random.value - 1.0f;
}

struct Quad {
    f32 v[4];
};
struct Words {
    u32 v[4];
};
struct VActor {
    virtual void v00(void);
    virtual void v01(void);
    virtual void v02(void);
    virtual void v03(void);
    virtual void v04(void);
    virtual void v05(void);
    virtual void v06(void);
    virtual void v07(void);
    virtual void v08(void);
    virtual void v09(void);
    virtual void v10(void);
    virtual u8 v11(void);
};

extern "C" void* GetAreaManager(void);
extern "C" void Alce_UpdateKind1(char* p);
extern "C" void fn_8019D2AC(char* p);
extern "C" void Alce_HitRoomEnemies(char* p);
extern "C" void Actor_PlayJingle(char* p, s32 n);
extern void* gGraphicsMgr;
extern "C" void fn_8019D12C(char* this_) {
    s32 n = *(s32*)(this_ + 0x4);
    char* base = (char*)GetAreaManager();
    u32* src;
    if (n < 8) {
        src = (u32*)(base + 0xcc);
    } else {
        src = (u32*)(base + 0xdc);
    }
    u32 tmp[4];
    tmp[0] = src[0];
    tmp[1] = src[1];
    tmp[2] = src[2];
    tmp[3] = src[3];
    char* st = *(char**)((char*)gGraphicsMgr + 0x24);
    if (*(u8*)(st + 0x7f5) == 0) {
        *(u8*)(st + 0x7f4) = 1;
        *(s32*)(st + 0x7f8) = 5;
        *(f32*)(st + 0x808) = *(f32*)&tmp[0];
        *(f32*)(st + 0x80c) = *(f32*)&tmp[1];
        *(f32*)(st + 0x810) = *(f32*)&tmp[2];
        *(f32*)(st + 0x814) = *(f32*)&tmp[3];
        *(u8*)(st + 0x7f6) = 0;
    }
    switch (*(s32*)(this_ + 0x238)) {
    case 0:
        switch (*(s32*)(this_ + 0x230)) {
        case 0:
            if (((VActor*)this_)->v11()) {
                Actor_PlayJingle(this_, 0x42);
                Alce_HitRoomEnemies(this_);
                *(u8*)(this_ + 0x11c) = 0;
            }
            break;
        }
        break;
    case 1:
        Alce_UpdateKind1(this_);
        break;
    case 2:
    case 3:
        fn_8019D2AC(this_);
        break;
    }
    for (s32 i = 0; i < 3; i++) {
        if (*(s32*)(this_ + 0x23c + i * 4) > 0) {
            *(s32*)(this_ + 0x23c + i * 4) -= 1;
        }
    }
}

extern "C" void fn_8019D2AC(char* p) {
    char* st = *(char**)((char*)gGraphicsMgr + 0x24);
    f32 pos[3];
    pos[0] = -*(f32*)(st + 0x10);
    pos[1] = -*(f32*)(st + 0x20);
    pos[2] = 0.0f;
    switch (*(s32*)(p + 0x230)) {
    case 3:
        fn_80134FC4(gGameContext, 1);
        if (*(s32*)(p + 0x25c) == 0) {
            if (*(s32*)(p + 0x238) != 3) {
                SpawnParticleEffect(*(u32*)(p + 4), p + 0xc, 1.0f, 0x73, 1, 7, 0, 0, 1);
                SpawnParticleEffect(*(u32*)(p + 4), p + 0xc, 1.0f, 0x74, 1, 7, 0, 0, 1);
                SpawnParticleEffect(*(u32*)(p + 4), p + 0xc, 1.0f, 0x75, 1, 7, 0, 0, 1);
                Actor_PlaySound(p, 0x30001, 0);
            }
            fn_8022ADE4();
        }
        *(s32*)(p + 0x25c) = *(s32*)(p + 0x25c) + 1;
        if (*(s32*)(p + 0x25c) < 0x3c) {
            return;
        }
        SpawnParticleEffect(*(u32*)(p + 4), p + 0xc, 1.0f, 0x61, 1, 7, 0, 0, 1);
        SpawnParticleEffect(*(u32*)(p + 4), p + 0xc, 1.0f, 0x62, 1, 7, 0, 0, 1);
        SpawnParticleEffect(*(u32*)(p + 4), p + 0xc, 1.0f, 0x63, 1, 7, 0, 0, 1);
        SpawnParticleEffect(*(u32*)(p + 4), p + 0xc, 1.0f, 0x64, 1, 7, 0, 0, 1);
        ((AlceEmitters*)p)->mEmitters[0] = (AlceEmitter*)SpawnParticleEffect(*(u32*)(p + 4), pos, 1.0f, 0x45c, 1, 7, 0, 0, 1);
        ((AlceEmitters*)p)->mEmitters[1] = (AlceEmitter*)SpawnParticleEffect(*(u32*)(p + 4), pos, 1.0f, 0x45d, 1, 7, 0, 0, 1);
        Alce_HitRoomEnemies(p);
        *(s32*)(p + 0x230) = 4;
        return;
    case 4:
        *(s32*)(p + 0x24c) = *(s32*)(p + 0x24c) + 1;
        if (*(s32*)(p + 0x24c) == 2) {
            Actor_PlaySound(p, 0x3005d, 0);
            fn_80134DE4(gGameContext, 2, 0);
        }
        if (*(s32*)(p + 0x24c) < 0x5a) {
            AreaManager_ShakeRoom(GetAreaManager(), *(u32*)(p + 4), 0, 8.0f, 0.0f);
            return;
        }
        *(s32*)(p + 0x24c) = 2;
        *(s32*)(p + 0x258) = 0;
        *(s32*)(p + 0x230) = 5;
        /* fall through */
    case 5:
        *(s32*)(p + 0x24c) = *(s32*)(p + 0x24c) + 1;
        if (*(s32*)(p + 0x24c) > 2) {
            *(s32*)(p + 0x24c) = 0;
            if (*(s32*)(p + 0x258) < *(s32*)(p + 0x250)) {
                for (int i = 0; i < *(s32*)(p + 0x254); i++) {
                    if (sFlags[i] == 1) {
                        char* actor = ((AlceActorList*)GetActorPool())->getActor(i);
                        if (actor != 0) {
                            if ((s32)sWords[i] == 4) {
                                pos[0] = sPositions[i].x;
                                pos[1] = sPositions[i].y;
                                pos[2] = sPositions[i].z;
                                SpawnParticleEffect(*(u32*)(p + 4), pos, 1.0f, 0x18, 1, 7, 0, 0, 1);
                                f32 scale = Actor_GetEffectScale(actor);
                                void* r = SpawnParticleEffect(*(u32*)(p + 4), pos, scale, 0x19, 1, 7, 0, 0, 1);
                                Actor_PlaySound(p, 0x3005e, 0);
                                if (r != 0) {
                                    fn_8013C830(GetParticleSystem(), *(s32*)(p + 0x234), r);
                                }
                                scale = Actor_GetEffectScale(actor);
                                SpawnParticleEffect(*(u32*)(p + 4), pos, scale, 0x1a, 1, 7, 0, 0, 1);
                                sWords[i]--;
                                break;
                            }
                            sWords[i]--;
                            if ((s32)sWords[i] <= 0) {
                                sFlags[i] = 0;
                                *(s32*)(p + 0x258) = *(s32*)(p + 0x258) + 1;
                                Actor_PlayDefeatSounds(actor);
                                detach__5ActorFv(actor);
                                break;
                            }
                        } else {
                            sFlags[i] = 0;
                            *(s32*)(p + 0x258) += 1;
                            break;
                        }
                    }
                }
            }
        }
        if (*(s32*)(p + 0x258) >= *(s32*)(p + 0x250)) {
            *(s32*)(p + 0x254) = 0;
            *(s32*)(p + 0x230) = 6;
        }
        return;
    case 6:
        if (*(s32*)(p + 0x258) < 0x32) {
            *(s32*)(p + 0x24c) = *(s32*)(p + 0x24c) + 1;
            if (*(s32*)(p + 0x24c) <= 2) {
                return;
            }
            *(s32*)(p + 0x24c) = 0;
            pos[0] += 150.0f - 300.0f * alceRand();
            pos[1] += 100.0f - 200.0f * alceRand();
            SpawnParticleEffect(*(u32*)(p + 4), pos, 1.0f, 0x18, 1, 7, 0, 0, 1);
            Actor_PlaySound(p, 0x3005f, 0);
            *(s32*)(p + 0x258) = *(s32*)(p + 0x258) + 1;
            return;
        }
        if (*(s32*)(p + 0x254) == 0) {
            SpawnParticleEffect(*(u32*)(p + 4), pos, 1.0f, 0x65, 1, 7, 0, 0, 1);
            Actor_PlaySound(p, 0x30090, 0);
            for (int i = 0; i < 2; i++) {
                AlceEmitter* emitter = ((AlceEmitters*)p)->mEmitters[i];
                if (emitter != 0) {
                    emitter->mFlags |= 1;
                    emitter->mLifetime = 1;
                    ((AlceEmitters*)p)->mEmitters[i] = 0;
                }
            }
        }
        *(s32*)(p + 0x254) = *(s32*)(p + 0x254) + 1;
        if (*(s32*)(p + 0x254) < 0x32) {
            return;
        }
        *(u8*)(p + 0x11c) = 0;
        fn_80134FC4(gGameContext, 0);
        fn_8037AE30(lbl_8053AD70);
        fn_8022ADCC();
        *(s32*)(p + 0x248) = 0;
        lbl_8053ABB0 = 0;
        return;
    }
}

/* ALCE (room-wide attack) of kind 1: on start (step 1) pause the game, burst effects at the
 * actor, the screen origin and every player in the room; then (step 2) shake the screen, hit
 * every enemy in the room at frame 190 and end the attack at frame 260. */
extern "C" void Alce_UpdateKind1(char* this_) {
    s32 room;
    s32 player;
    f32 zero = 0.0f;
    char* camera = *(char**)((char*)gGraphicsMgr + 0x24);
    f32 screenPos[3];
    screenPos[0] = -*(f32*)(camera + 0x10);
    screenPos[1] = -*(f32*)(camera + 0x20);
    screenPos[2] = zero;
    switch (*(s32*)(this_ + 0x230)) {
    case 1:
        fn_80134FC4(gGameContext, 1);
        fn_8022ADE4();
        SpawnParticleEffect(*(s32*)(this_ + 4), this_ + 0xc, lbl_8053E444, 0x8e, 1, 7, 0, 0, 1);
        SpawnParticleEffect(*(s32*)(this_ + 4), this_ + 0xc, lbl_8053E444, 0x8f, 1, 7, 0, 0, 1);
        SpawnParticleEffect(*(s32*)(this_ + 4), this_ + 0xc, lbl_8053E444, 0x90, 1, 7, 0, 0, 1);
        SpawnParticleEffect(*(s32*)(this_ + 4), this_ + 0xc, lbl_8053E444, 0x421, 1, 7, 0, 0, 1);
        SpawnParticleEffect(*(s32*)(this_ + 4), this_ + 0xc, lbl_8053E444, 0x422, 1, 7, 0, 0, 1);
        SpawnParticleEffect(*(s32*)(this_ + 4), this_ + 0xc, lbl_8053E444, 0x423, 1, 7, 0, 0, 1);
        SpawnParticleEffect(*(s32*)(this_ + 4), screenPos, lbl_8053E444, 0x425, 1, 7, 0, 0, 1);
        Actor_PlaySound(this_, 0x30001, 0);
        fn_80134DE4(gGameContext, 3, 0);
        for (player = 0; player < 4; player++) {
            if (Player_IsEnabled(player)) {
                room = *(s32*)(this_ + 4);
                if (room != GetPlayerRoom(player)) continue;
                SpawnParticleEffect(*(s32*)(this_ + 4), GetPlayerPosition(player), lbl_8053E444, 0x424, 1, 4, 0, 0, 1);
            }
        }
        SpawnParticleEffect(*(s32*)(this_ + 4), screenPos, lbl_8053E444, 0x550, 1, 7, 0, 0, 1);
        *(s32*)(this_ + 0x230) = 2;
        break;
    case 2:
        Actor_PlaySound(this_, 0x3005b, 0);
        ++*(s32*)(this_ + 0x24c);
        if (*(s32*)(this_ + 0x24c) == 190) {
            AreaManager_ShakeRoom(GetAreaManager(), *(s32*)(this_ + 4), 0, lbl_8053E448, lbl_8053E440);
            Actor_PlaySound(this_, 0x3005c, 0);
            Alce_HitRoomEnemies(this_);
        } else {
            Actor_PlayJingle(this_, 0x4f);
            if (*(s32*)(this_ + 0x24c) >= 260) {
                *(u8*)(this_ + 0x11c) = 0;
                fn_80134FC4(gGameContext, 0);
                fn_8022ADCC();
                fn_8037AE30(lbl_8053AD70);
                *(s32*)(this_ + 0x248) = 0;
                lbl_8053ABB0 = 0;
            }
        }
        break;
    }
}

extern "C" void Alce_HitRoomEnemies(char* self) {
    // Save targets before spawning replacements so reused slots aren't scanned again.
    enum { ALCE_RUPEES, ALCE_ZASL, ALCE_KIND_2, ALCE_KIND_3 };
    char* enemy;
    s32 room;
    s32 slotCount = ((AlceActorList*)GetActorPool())->getCount();
    for (int i = 0; i < slotCount; i++) {
        enemy = ((AlceActorList*)GetActorPool())->getActor(i);
        if (enemy != 0 && *(s32*)(enemy + 4) == *(s32*)(self + 4) && *(u8*)(enemy + 0x1A8) == 1 && *(u8*)(enemy + 0x196) == 0) {
            sWords[i] = *(u32*)(enemy + 0x16C);
            sFlags[i] = 1;
            sPositions[i].x = *(f32*)(enemy + 0xc);
            sPositions[i].y = *(f32*)(enemy + 0x10);
            sPositions[i].z = *(f32*)(enemy + 0x14);
            switch (*(s32*)(self + 0x238)) {
            case ALCE_RUPEES:
                room = *(s32*)(enemy + 4);
                SpawnParticleEffect(room, enemy + 0xc, Actor_GetEffectScale(enemy), 0x172, 1, 1, 0, 0, 1);
                room = *(s32*)(enemy + 4);
                SpawnParticleEffect(room, enemy + 0xc, Actor_GetEffectScale(enemy), 0x173, 1, 1, 0, 0, 1);
                Actor_PlayDefeatSounds(enemy);
                detach__5ActorFv(enemy);
                break;
            case ALCE_ZASL:
                room = *(s32*)(enemy + 4);
                SpawnParticleEffect(room, enemy + 0xc, Actor_GetEffectScale(enemy), 0x35c, 1, 1, 0, 0, 1);
                *(u8*)(enemy + 0x11C) = 0;
                break;
            case ALCE_KIND_2:
            case ALCE_KIND_3:
                sWords[i] = 4;
                *(s32*)(self + 0x250) = *(s32*)(self + 0x250) + 1;
                *(s32*)(self + 0x254) = slotCount;
                break;
            }
        }
    }
    for (int j = 0; j < slotCount; j++) {
        if (sFlags[j] == 1) {
            switch (*(s32*)(self + 0x238)) {
            case ALCE_RUPEES:
                Actor_Spawn(GetActorPool(), 'RUPY', *(void**)(self + 4), &sPositions[j], 2);
                break;
            case ALCE_ZASL:
                Actor_CreateByID(GetActorPool(), 'ZASL', *(void**)(self + 4), &sPositions[j], 0, sWords[j], -1);
                break;
            }
        }
    }
}
extern "C" void* fn_8019DEB4(char* this_, s16 freeFlag) {
    if (this_ != 0) {
        *(void**)this_ = lbl_804A2AB0;
        char* p = this_;
        int i = 0;
        do {
            ReleaseEmitter(*(void**)(p + 0x260));
            i++;
            p += 4;
        } while (i < 2);
        if (*(s32*)(this_ + 0x248) == 1) {
            fn_8022ADCC();
            *(s32*)(this_ + 0x248) = 0;
            fn_80134FC4(gGameContext, 0);
            lbl_8053ABB0 = 0;
            fn_8037AE30(lbl_8053AD70);
        }
        __dt__5ActorFv(this_, 0);
        if (freeFlag > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

extern u8 lbl_804C1E30[];
extern const f32 lbl_8053E440;
extern "C" void fn_8037AE00(void* p);
extern "C" void fn_8019DF7C(char* this_) {
    for (int i = 0; i < ALCE_SLOT_COUNT; i++) {
        sPositions[i].zero();
        sWords[i] = -1;
        sFlags[i] = 0;
    }

    *(u32*)(this_ + 0x238) = *(u32*)(this_ + 0x90) & 0xf;
    *(u32*)(this_ + 0x234) = (*(u32*)(this_ + 0x90) >> 4) & 3;
    *(s32*)(this_ + 0x248) = 0;
    *(s32*)(this_ + 0x24c) = 0;
    *(s32*)(this_ + 0x250) = 0;
    *(s32*)(this_ + 0x254) = 0;
    *(s32*)(this_ + 0x258) = 0;
    *(s32*)(this_ + 0x25c) = 0;
    *(s32*)(this_ + 0x23c) = 0;
    *(s32*)(this_ + 0x240) = 0;
    *(s32*)(this_ + 0x244) = 0;
    *(s32*)(this_ + 0x260) = 0;
    *(s32*)(this_ + 0x264) = 0;

    if (lbl_8053ABB0 == 1) {
        *(u8*)(this_ + 0x11c) = 0;
    } else {
        switch (*(s32*)(this_ + 0x238)) {
        case 0:
            *(s32*)(this_ + 0x230) = 0;
            break;
        case 1:
            fn_8037AE00(lbl_8053AD70);
            lbl_8053ABB0 = 1;
            *(s32*)(this_ + 0x248) = 1;
            *(s32*)(this_ + 0x230) = 1;
            break;
        case 2:
        case 3:
            fn_8037AE00(lbl_8053AD70);
            lbl_8053ABB0 = 1;
            *(s32*)(this_ + 0x248) = 1;
            *(s32*)(this_ + 0x230) = 3;
            break;
        }
    }
}

#include "JSystem/JAudio/JASFakeMatchFSA.h"

