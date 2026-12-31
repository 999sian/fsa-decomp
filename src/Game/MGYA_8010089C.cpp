// MGYA_8010089C: .text 0x8010089C-0x80102278 (actor MGYA)
// Function bodies adapted from EverydaySimpleDev/FSA-Decomp (CC0).
#include "Game/RegionalOffsets.h"
#include "types.h"
#include "JSystem/JUtility/JUTVideo.h"

// ---- from Game/fn_8010089C_dtor.cpp

extern "C" void __dt__5ActorFv(void* this_, int flag);
#ifndef dtor_80084580
#define dtor_80084580(p) (::operator delete(p))
#endif
extern void* lbl_8049C8EC[];

extern "C" void* fn_8010089C(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        *(void**)this_ = lbl_8049C8EC;
        __dt__5ActorFv(this_, 0);
        if (freeFlag > 0) {
            dtor_80084580(this_);
        }
    }
    return this_;
}

#include "JSystem/JGeometry/Vec.h"
#include "Game/ItemBase.h"
extern "C" void Actor_DrawSprite(void* actor, const char* file, s32 idx, DrawRec* rec, s32 p5, f32 a, f32 b);
extern const char sMGYAEnemySpriteFile[];
extern u8* gMinigameScoreHud;
extern const f32 sMGYAFramesPerHundredth;
extern const f32 sMGYAUnitScale;
extern "C" void Actor_PlaySound(void* this_, s32 id, s32 c);
extern "C" void Camera_AddFocusPoint(void*, void*);
extern "C" void detach__5ActorFv(void* this_);
extern "C" s32 fn_801F3D94(void* this_, s32 a);
extern "C" s32 SpawnParticleEffect(s32 id, void* pos, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, f32 g);
extern "C" u8 IsPlayerLinked(s32);
extern "C" s32 GetPlayerLinkTargetIndex(s32);
extern "C" void HitPlayerGroup(s32, s32, void*, s32);
extern "C" void* Game_CountActivePlayers(void*);
struct MGYA_Random {
    u32 seed;
    f32 get() {
        union { f32 f; u32 s; } out;
        seed = seed * 0x19660d + 0x3c6ef35f;
        out.s = (seed >> 9) | 0x3f800000;
        return out.f - sMGYAUnitScale;
    }
};
struct MGYA_Game { u8 pad[GAME_RNG_SEED]; MGYA_Random rnd; f32 randf() { return rnd.get(); } };
extern MGYA_Game* gGameContext;
extern "C" void* GetActorPool(void);
extern "C" void* ActorPool_GetByHandle(void*, s32);
extern const f32 sMGYATargetBoxMin;
extern const f32 sMGYATargetBoxMax;
extern const f32 sMGYAHundred;
extern u8* gGraphicsMgr;
extern const f32 lbl_8053C144;
extern const f32 lbl_8053C190;
extern const f32 lbl_8053C194;
extern const f32 lbl_8053C198;
extern const f32 lbl_8053C19C;
extern const f32 lbl_8053C1A0;

class MGYA {
public:
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30(s32, s32);
    virtual u8 v34();
    s32 m04;
    u8 pad08[4];
    JGeometry::TVec3f mPos; // 0x0c
    u8 pad18[0x60 - 0x18];
    f32 m60, m64, m68, m6C;
    f32 m70, m74, m78, m7C;
    u8 pad80[0x90 - 0x80];
    u32 m90;
    u8 pad94[0xb0 - 0x94];
    s32 mB0;
    u8 padB4[0x10c - 0xb4];
    s32 m10C;
    u8 pad110[0x198 - 0x110];
    s32 m198;
    u8 pad19C[0x230 - 0x19c];
    s32 m230;
    s32 m234;
    s32 m238;
    s32 m23C;
    u32 m240;
    u8 m244;
    u8 m245;
    u8 m246;
    u8 m247;
    u8 m248;
    u8 pad249[0x24c - 0x249];
    JGeometry::TVec3f m24C;
    f32 m258;
    u8 m25C[4];
    u16 m260[4];
    u16 m268[4];
    s32 m270[4];
    s32 m280[4];
    MGYA* m290;
};

extern "C" void fn_80100D28(MGYA* this_);

extern "C" void fn_801008FC(MGYA* this_) {
    s32 pl = this_->m10C;
    if (pl < 0) {
        return;
    }
    Actor_PlaySound(this_, 0x40099, 0);
    if (IsPlayerLinked(pl)) {
        pl = GetPlayerLinkTargetIndex(pl);
    }
    if (this_->m244 == 1) {
        JGeometry::TVec3f pos = this_->mPos;
        pos.x += lbl_8053C144;
        SpawnParticleEffect(this_->m04, &pos, 0x59, 1, 1, 0, 0, 1, sMGYAUnitScale);
        SpawnParticleEffect(this_->m04, &pos, 0x5a, 1, 1, 0, 0, 1, sMGYAUnitScale);
        SpawnParticleEffect(this_->m04, &pos, 0x5b, 1, 1, 0, 0, 1, sMGYAUnitScale);
        Actor_PlaySound(this_, 0x30001, 0);
        f32 xy[2];
        xy[0] = pos.x;
        xy[1] = pos.y;
        HitPlayerGroup(pl, 0, xy, 0xb);
    } else {
        s32 a = 1;
        s32 b = 0;
        if (pl == this_->m244 - 2) {
            a = 3;
        } else if (this_->m244 != 0) {
            b = 1;
        }
        struct L {
            static inline void add(MGYA* m, s32 i, s32 a, s32 b) {
                m->m260[i] += a;
                m->m268[i] += b;
            }
        };
        L::add(this_->m290, pl, a, b);
    }
}

/* Set up a pop-up target spawned by the MGYA minigame controller: hit box, and a random kind in m244
 * (1 = bomb, 2..5 = belongs to player 1..4, 0 = plain). In the last 12 seconds of the controller's timer,
 * every target is a bomb or a player's target. */
extern "C" void MGYA_InitTarget(MGYA* target) {
    target->m290 = (MGYA*)ActorPool_GetByHandle(GetActorPool(), target->m90 & 0xffff);
    target->m60 = sMGYATargetBoxMin;
    target->m64 = sMGYATargetBoxMin;
    target->m68 = sMGYATargetBoxMax;
    target->m6C = sMGYATargetBoxMax;
    target->m70 = sMGYATargetBoxMin;
    target->m74 = sMGYATargetBoxMin;
    target->m78 = sMGYATargetBoxMax;
    target->m7C = sMGYATargetBoxMax;
    target->m234 = 0;
    target->m246 = 0;
    target->m245 = 0;
    target->m240 = 0;
    s32 roll = sMGYAHundred * gGameContext->rnd.get();
    int numPlayers = (u8)(u32)Game_CountActivePlayers(gGameContext);
    if (target->m290->m23C > 12 * 60) {
        if (roll < 10) {
            target->m244 = 1;
        } else if (numPlayers >= 1 && roll < 15) {
            target->m244 = 2;
        } else if (numPlayers >= 2 && roll < 20) {
            target->m244 = 3;
        } else if (numPlayers >= 3 && roll < 25) {
            target->m244 = 4;
        } else if (numPlayers == 4 && roll < 30) {
            target->m244 = 5;
        } else {
            target->m244 = 0;
        }
    } else {
        s32 chance3;
        s32 limit;
        s32 chance2;
        s32 chance4;
        s32 bombChance;
        bombChance = 0;
        chance4 = 0;
        chance2 = 0;
        limit = 0;
        switch (numPlayers) {
        case 1:
            limit = 90;
            bombChance = 10;
            break;
        case 2:
            limit = 45;
            chance2 = 45;
            bombChance = 10;
            break;
        case 3:
            limit = 30;
            chance2 = 30;
            chance3 = 30;
            bombChance = 10;
            break;
        case 4:
            limit = 22;
            chance2 = 22;
            chance3 = 22;
            chance4 = 22;
            bombChance = 12;
            break;
        }
        if (roll < bombChance) {
            target->m244 = 1;
        } else if (roll < (limit = bombChance + limit)) {
            target->m244 = 2;
        } else if (roll < (limit = chance2 + limit)) {
            target->m244 = 3;
        } else if (roll < (limit = chance3 + limit)) {
            target->m244 = 4;
        } else if (roll < chance4 + limit) {
            target->m244 = 5;
        }
    }
    SpawnParticleEffect(target->m04, &target->mPos, 0x1da, 0, 1, 0, 0, 1, sMGYAUnitScale);
}

extern "C" void Players_RegisterArea(void*, s32, s32);
extern "C" void Players_OfferInteractionInArea(void*, s32, s32, s32, s32);
extern "C" s32 Talk_GetRequestingPlayer(s32);
extern "C" u8 fn_802300EC(s32);
extern "C" u8 Msg_OpenMessage(s32, s32, s32, s32, const JGeometry::TVec3<f32>&, s32);
extern "C" void fn_802308E0(s32);
extern "C" void Actor_GetNearestPlayerDir(void*, void*, f32*, s32);
extern "C" u8 Talk_PollMessageDone(s32);
extern "C" s32 fn_8037EFB4(s32);
extern "C" void fn_8038470C(s32, s32);
extern "C" s32 fn_802373EC(s32);
extern "C" s32 fn_8023725C(s32);
extern "C" void fn_802372F8(s32, s32, s32);
extern "C" u8 Talk_IsFinished(s32, s32);
extern "C" void Players_SetAllHoldMode(s32);
extern "C" s32 GetPlayerRoom(s32);
extern "C" void PlayerMgr_OfferInteraction(s32, s32, s32, s32, s32);
extern "C" void fn_8022B22C();
extern "C" void QueueMenuNumber(void*, s32, s32, s32, s32, s32, f32, f32, f32);
extern "C" void Actor_PlayJingle(void*, s32);
extern "C" void* GetAreaManager();
extern "C" void setRoomSwitch(void*, s32, s32, s32);
extern "C" void Sound_StartBgm(void*, s32, s32, s32);
extern "C" void Sound_SetBgmTempoMode(void*, s32);
extern "C" void Hud_ShowMessage(void*, s32, s32, s32);
extern "C" s32 Actor_CreateByID(void*, u32, s32, void*, s32, s32, s32);
extern "C" s32 fn_801F68E0(void*);
extern "C" s32 ResolveLinkedPlayerIndex(s32);
extern "C" void fn_8022B214();
extern "C" void fn_80138B7C(void*);
extern "C" void fn_8043D874(void*, s32, s32, s32);
extern "C" void fn_803894BC(s32, s32);
extern "C" void fn_8038938C(s32, s32);
extern "C" void fn_80389254(s32, s32);
extern "C" u8 Talk_TryEndInteraction(s32, s32);
extern "C" void fn_801F6884(void*);
extern "C" void fn_802362C4(s32, s32);
extern "C" void fn_802D7844(void*, s32, s32);
extern const f32 lbl_8053C160;
extern const f32 lbl_8053C164;
extern const f32 lbl_8053C168;
extern const f32 lbl_8053C16C;
extern const f32 lbl_8053C170;
extern const f32 lbl_8053C174;
extern const f32 lbl_8053C178;
extern const f32 lbl_8053C17C;
extern const f32 lbl_8053C180;
extern const f32 lbl_8053C184;
extern const f32 lbl_8053C188;
extern const f32 lbl_8053C18C;
extern const u8 lbl_80539EB0[2];
extern const s32 lbl_8049C8D8[];
extern void* gHud;
extern u8* gSoundMgr;
extern "C" u8* sManager__8JUTVideo;
static inline void MGYA_SavePlayers(MGYA* t) {
    for (int i = 0; i < 4; i++) {
        t->m270[i] = fn_802373EC(i);
        t->m280[i] = fn_8023725C(i);
        fn_802372F8(i, 5, 1);
    }
}
static inline void MGYA_ClearScores(MGYA* t) {
    for (int i = 0; i < 4; i++) {
        t->m25C[i] = 0;
        t->m260[i] = 0;
    }
}
static inline void MGYA_FacePlayer(MGYA* t, JGeometry::TVec3f* dir, f32* dist) {
    Actor_GetNearestPlayerDir(t, dir, dist, t->m238 + 1);
    if (*dist < sMGYAHundred) {
        f32 radians = JMath::atanTable_.atan2_(-dir->x, -dir->y);
        u32 angle = (u16)(radians * lbl_8053C164);
        if (angle < 0x2000 || angle >= 0xE000) t->m247 = 3;
        else if (angle >= 0x2000 && angle < 0x6000) t->m247 = 1;
        else if (angle >= 0x6000 && angle <= 0xA000) t->m247 = 2;
        else t->m247 = 0;
    }
}
static inline void MGYA_SpawnTarget(MGYA* t, f32* spawn) {
    s32 n = lbl_8053C178 * gGameContext->randf();
    spawn[0] = lbl_8053C17C + t->m24C.x + lbl_8053C180 * (n % 3) + (lbl_8053C184 * gGameContext->randf() - lbl_8053C188);
    spawn[1] = t->m24C.y - lbl_8053C18C + lbl_8053C180 * (n / 3) + (lbl_8053C184 * gGameContext->randf() - lbl_8053C188);
    spawn[2] = lbl_8053C190;
    Actor_CreateByID(GetActorPool(), 'MGYA', t->m04, spawn, t->m198 + 0x10000, -1, -1);
}
static inline void MGYA_RestorePlayers(MGYA* t) {
    for (int i = 0; i < 4; i++) {
        if (!IsPlayerLinked(i)) {
            fn_802372F8(i, t->m270[i], t->m280[i]);
        }
    }
}
static inline void MGYA_AwardBest(MGYA* t) {
    s32 best = -1;
    for (int i = 0; i < t->m244; i++) {
        if (best < t->m268[i]) best = t->m268[i];
    }
    if (best != 0) {
        for (int i = 0; i < t->m244; i++) {
            if (best == t->m268[i]) {
                fn_802D7844(GetAreaManager(), 1, i);
            } else {
                fn_802D7844(GetAreaManager(), 0, i);
            }
        }
    }
}
#pragma opt_strength_reduction on
extern "C" void fn_80100D28(MGYA* this_) {
    JGeometry::TVec3f pos(this_->mPos);
    pos.y -= lbl_8053C160;
    JGeometry::TVec3f cam(this_->mPos);
    f32 box[4];
    JGeometry::TVec3f temp0, temp1, temp2;
    JGeometry::TVec3f dir;
    f32 spawn[3];
    JGeometry::TVec3f dir2;
    f32 dist;
    f32 dist2;
    int i;
    box[0] = this_->m60;
    box[1] = this_->m64;
    box[2] = this_->m68;
    box[3] = this_->m6C;
    box[0] += this_->mPos.x;
    box[1] += this_->mPos.y;
    box[2] += this_->mPos.x;
    box[3] += this_->mPos.y;
    Players_RegisterArea(box, this_->m04, this_->m198);
    ++this_->m245;
    if (this_->m245 == lbl_80539EB0[this_->m246]) {
        ++this_->m246;
        if (this_->m246 == 2) this_->m246 = 0;
        this_->m245 = 0;
    }
    switch (this_->m230) {
    case 0:
        Players_OfferInteractionInArea(box, this_->m04, this_->m198, 1, 0);
        this_->m238 = Talk_GetRequestingPlayer(this_->m198);
        if (this_->m238 >= 0 && fn_802300EC(this_->m238)) {
            s32 id0 = this_->m244 == 1 ? 0x328 : 0x31f;
            s32 handle0 = this_->m198;
            s32 room0 = this_->m04;
            if (Msg_OpenMessage(this_->m238, id0, handle0, room0, (temp0 = pos, temp0), 0)) {
                for (i = 0; i < 4; i++) fn_802308E0(i);
                MGYA_ClearScores(this_);
                this_->m230 = 1;
                MGYA_FacePlayer(this_, &dir, &dist);
            }
        }
        break;
    case 1:
        { u8* c = *(u8**)(gGraphicsMgr + 0x24);
        if (c[0x7F5] == 0) {
            c[0x7F4] = 1;
            *(s32*)(c + 0x7F8) = 4;
            *(f32*)(c + 0x7FC) = cam.x;
            *(f32*)(c + 0x800) = cam.y;
            *(f32*)(c + 0x804) = cam.z;
            c[0x7F6] = 0;
        } }
        Players_OfferInteractionInArea(box, this_->m04, this_->m198, 1, 0);
        if (Talk_PollMessageDone(this_->m238)) {
            switch (fn_8037EFB4(this_->m238)) {
            case 0:
                fn_8038470C(this_->m238, this_->m244 == 1 ? 0x329 : 0x320);
                MGYA_SavePlayers(this_);
                this_->m230 = 3;
                this_->m234 = 0;
                break;
            case 1:
                fn_8038470C(this_->m238, 0x321);
                this_->m230 = 2;
                this_->m234 = 0;
                break;
            }
        }
        break;
    case 2:
        { u8* c = *(u8**)(gGraphicsMgr + 0x24);
        if (c[0x7F5] == 0) {
            c[0x7F4] = 1;
            *(s32*)(c + 0x7F8) = 4;
            *(f32*)(c + 0x7FC) = cam.x;
            *(f32*)(c + 0x800) = cam.y;
            *(f32*)(c + 0x804) = cam.z;
            c[0x7F6] = 0;
        } }
        Players_OfferInteractionInArea(box, this_->m04, this_->m198, 1, 0);
        if (Talk_IsFinished(this_->m238, this_->m198)) {
            this_->m230 = 0;
            this_->m234 = 0;
            Players_SetAllHoldMode(0);
        }
        break;
    case 3:
        { u8* c = *(u8**)(gGraphicsMgr + 0x24);
        if (c[0x7F5] == 0) {
            c[0x7F4] = 1;
            *(s32*)(c + 0x7F8) = 4;
            *(f32*)(c + 0x7FC) = cam.x;
            *(f32*)(c + 0x800) = cam.y;
            *(f32*)(c + 0x804) = cam.z;
            c[0x7F6] = 0;
        } }
        if (this_->m247 == 3) {
            this_->m258 += sMGYAUnitScale;
        } else {
            this_->m258 -= sMGYAUnitScale;
        }
        if (this_->m258 >= lbl_8053C168) {
            this_->m258 = lbl_8053C168;
        } else if (this_->m258 <= lbl_8053C16C) {
            this_->m258 = lbl_8053C16C;
        }
        PlayerMgr_OfferInteraction(this_->m238, GetPlayerRoom(0), this_->m198, 0, 0);
        if (Talk_IsFinished(this_->m238, this_->m198)) {
            this_->m230 = 4;
            this_->m234 = 0;
            this_->m23C = 3600;
            Players_SetAllHoldMode(0);
            fn_8022B22C();
        }
        break;
    case 4:
        QueueMenuNumber(gHud, 3 - this_->m234 / 60, 0xff, 0, 1, 1,
                    lbl_8053C170 * (f32)(s32)JUTVideo::getManager()->getFbWidth(),
                    lbl_8053C170 * (f32)(s32)JUTVideo::getManager()->getEfbHeight(), lbl_8053C174);
        if (this_->m234 % 60 == 0) {
            Actor_PlayJingle(this_, 0x3f);
        }
        this_->m234++;
        if (this_->m234 == 180) {
            this_->m230 = 5;
            this_->m234 = 0;
            Actor_PlayJingle(this_, 0x3a);
            setRoomSwitch(GetAreaManager(), this_->m248, 1, 0xff);
            this_->m240 = *(u32*)(gSoundMgr + SOUND_CURRENT_BGM);
            Sound_StartBgm(gSoundMgr, 0x1000007, 1, 0);
        }
        break;
    case 5:
        this_->m23C--;
        if (this_->m23C / 60 <= 10 && this_->m23C % 60 == 59) {
            Actor_PlayJingle(this_, 0x3f);
            Sound_SetBgmTempoMode(gSoundMgr, 1);
        }
        if (this_->m23C / 60 == 10) {
            Hud_ShowMessage(gHud, 0x326, 0, 0);
        }
        this_->m234++;
        if (this_->m234 >= lbl_8049C8D8[this_->m244] && this_->m23C >= 120) {
            MGYA_SpawnTarget(this_, spawn);
            this_->m234 = 0;
        }
        if (this_->m23C == 0) {
            fn_801F68E0(GetActorPool());
            this_->m230 = 6;
            this_->m234 = 0;
            Actor_PlayJingle(this_, 0x3b);
            Sound_SetBgmTempoMode(gSoundMgr, 0);
            setRoomSwitch(GetAreaManager(), this_->m248, 0, 0xff);
            this_->m247 = 2;
        }
        break;
    case 6:
        {
        Camera_AddFocusPoint(*(void**)(gGraphicsMgr + 0x24), &this_->mPos);
        this_->m234++;
        s32 st = fn_801F68E0(GetActorPool());
        if (this_->m234 > 50 && st == 1) {
            this_->m238 = ResolveLinkedPlayerIndex(this_->m238);
            PlayerMgr_OfferInteraction(this_->m238, GetPlayerRoom(this_->m238), this_->m198, 0, 0);
            if (Talk_GetRequestingPlayer(this_->m198) >= 0) {
                s32 handle1 = this_->m198;
                s32 room1 = this_->m04;
                Msg_OpenMessage(this_->m238, 0x322, handle1, room1, (temp1 = pos, temp1), 2);
                this_->m230 = 7;
                this_->m234 = 0;
                fn_8022B214();
                fn_80138B7C(gGameContext);
                this_->m234 = 0;
            }
        }
        }
        break;
    case 7:
        Camera_AddFocusPoint(*(void**)(gGraphicsMgr + 0x24), &this_->mPos);
        PlayerMgr_OfferInteraction(this_->m238, GetPlayerRoom(this_->m238), this_->m198, 0, 0);
        if (Talk_PollMessageDone(this_->m238)) {
            if (this_->m234 > 0 && this_->m260[this_->m234 - 1] != 0) {
                fn_8043D874(gHud, this_->m234 - 1, this_->m260[this_->m234 - 1] * 20, 0);
            }
            if (this_->m234 < this_->m244) {
                fn_803894BC(this_->m238, this_->m234 + 1);
                fn_8038938C(this_->m238, this_->m260[this_->m234]);
                fn_80389254(this_->m238, this_->m260[this_->m234] * 20);
                u16 v = this_->m260[this_->m234];
                s32 id;
                if (v >= 40) {
                    id = 0x323;
                } else if (v < 40 && v >= 20) {
                    id = 0x324;
                } else if (v < 20 && v >= 1) {
                    id = 0x325;
                } else {
                    id = 0x31e;
                }
                fn_8038470C(this_->m238, id);
            } else {
                fn_8038470C(this_->m238, 0x327);
                this_->m230 = 8;
                this_->m234 = 0;
            }
            this_->m234++;
        }
        break;
    case 8:
        Camera_AddFocusPoint(*(void**)(gGraphicsMgr + 0x24), &this_->mPos);
        PlayerMgr_OfferInteraction(this_->m238, GetPlayerRoom(this_->m238), this_->m198, 0, 0);
        if (Talk_PollMessageDone(this_->m238) && Talk_TryEndInteraction(this_->m238, this_->m198)) {
            this_->m230 = 9;
            this_->m234 = 0;
            fn_801F6884(GetActorPool());
            MGYA_RestorePlayers(this_);
            if (this_->m244 == 1) {
                if (this_->m25C[0] == 1) {
                    fn_802362C4(0, 500);
                }
            } else {
                MGYA_AwardBest(this_);
            }
            this_->v30(0xff, 1);
        }
        break;
    case 9:
        Players_OfferInteractionInArea(box, this_->m04, this_->m198, 1, 0);
        this_->m238 = Talk_GetRequestingPlayer(this_->m198);
        if (this_->m238 >= 0) {
            s32 handle2 = this_->m198;
            s32 room2 = this_->m04;
            if (Msg_OpenMessage(this_->m238, 0x328, handle2, room2, (temp2 = pos, temp2), 0)) {
                this_->m230 = 10;
                this_->m234 = 0;
                MGYA_FacePlayer(this_, &dir2, &dist2);
            }
        }
        break;
    case 10:
        Players_OfferInteractionInArea(box, this_->m04, this_->m198, 1, 0);
        if (Talk_IsFinished(this_->m238, this_->m198)) {
            this_->m230 = 9;
            this_->m234 = 0;
        }
        break;
    }
}
#pragma opt_strength_reduction reset
/* Draw the MGYA sprite and update the timer and player scores for the minigame controller. */
extern "C" void MGYA_Draw(MGYA* actor) {
    s32 player;
    MGYA* scoreCursor;
    if (actor->m90 & 0x10000) {
        DrawRec drawOptions;
        if (actor->m244 == 1) {
            drawOptions.ids[0xb] = 6;
        } else if (actor->m244 != 0 && actor->m244 <= 5) {
            drawOptions.ids[0xb] = actor->m244;
        }
        if (actor->m240 != 0) {
            Actor_DrawSprite(actor, sMGYAEnemySpriteFile, actor->m246 + 0x155, &drawOptions, -1, sMGYAUnitScale, sMGYAUnitScale);
        }
    } else {
        actor->mPos.y = actor->m24C.y + actor->m258;
        s32 directionOffset = actor->m247 << 1;
        s32 sprite = actor->m246;
        sprite = directionOffset + sprite;
        sprite += 0x311;
        Actor_DrawSprite(actor, sMGYAEnemySpriteFile, sprite, 0, 0, sMGYAUnitScale, sMGYAUnitScale);
        s32 state = actor->m230;
        if (state == 5 || (u32)(state - 6) <= 1 || state == 8) {
            s32 frames = actor->m23C;
            s32 seconds = frames / 60;
            gMinigameScoreHud[0x30] = seconds;
            gMinigameScoreHud[0x31] = (frames - seconds * 60) / sMGYAFramesPerHundredth;
            gMinigameScoreHud[0x32] |= 0x10;
            scoreCursor = actor;
            for (player = 0; player < actor->m244; player++, scoreCursor = (MGYA*)((u8*)scoreCursor + sizeof(u16))) {
                gMinigameScoreHud[0x32] |= (u8)(1 << player);
                gMinigameScoreHud[0x2c + player] = scoreCursor->m260[0];
            }
        }
    }
}
#pragma opt_propagation reset
extern "C" void fn_80101DF0(MGYA* this_) {
    if (this_->m90 & 0x10000) {
        this_->m245++;
        if (this_->m245 == 8) {
            this_->m246++;
            if (this_->m246 == 2) {
                this_->m246 = 0;
            }
            this_->m245 = 0;
        }
        Camera_AddFocusPoint(*(void**)(gGraphicsMgr + 0x24), &this_->mPos);
        this_->m234++;
        if (this_->m234 < 0x28) {
            if ((this_->m234 & 3) == 0) {
                SpawnParticleEffect(this_->m04, &this_->mPos, 0x1da, 0, 1, 0, 0, 1, sMGYAUnitScale);
            }
        } else {
            this_->m240 = 1;
            this_->mB0 = 0x1100;
            if (this_->m234 == 0xa0) {
                SpawnParticleEffect(this_->m04, &this_->mPos, 0x1da, 0, 1, 0, 0, 1, sMGYAUnitScale);
                detach__5ActorFv(this_);
            }
            fn_801F3D94(this_, 1);
        }
    } else {
        fn_80100D28(this_);
    }
}

extern "C" void fn_80101F20(MGYA* this_) {
    if (this_->m90 & 0x10000) {
        MGYA_InitTarget(this_);
        return;
    }
    this_->m60 = lbl_8053C194;
    this_->m64 = lbl_8053C194;
    this_->m68 = lbl_8053C198;
    this_->m6C = lbl_8053C198;
    this_->m247 = 1;
    this_->m246 = 0;
    this_->m245 = 0;
    this_->m238 = -1;
    this_->mPos.x += lbl_8053C19C;
    this_->mPos.y += lbl_8053C1A0;
    this_->m24C.x = this_->mPos.x;
    this_->m24C.y = this_->mPos.y;
    this_->m24C.z = this_->mPos.z;
    this_->m258 = lbl_8053C190;
    for (int i = 0; i < 4; i++) {
        this_->m25C[i] = 0;
        this_->m260[i] = 0;
        this_->m268[i] = 0;
    }
    this_->m244 = (u8)(u32)Game_CountActivePlayers(gGameContext);
    this_->m248 = (this_->m90 >> 22) & 0x1f;
    if (this_->v34()) {
        this_->m230 = 9;
        this_->m234 = 0;
    } else {
        this_->m230 = 0;
        this_->m234 = 0;
    }
}

// Initialize the nine JAS memory pools and register their destructors at startup.
#include "JSystem/JAudio/JASFakeMatchFSA.h"
#include "JSystem/JMath/JMath.h"
