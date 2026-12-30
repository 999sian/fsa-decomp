#include "Game/RegionalOffsets.h"
#include "types.h"
#define GAME_ACTOR_USE_SDK_VEC
#include "Game/Actor.h"
#include "JSystem/JGeometry/Vec.h"
#include "Game/SinitPoolChain.h"
#include "JSystem/JGeometry/Box.h"
#include "Game/Nwok.h"


extern "C" char __vt__4NWOK[];
extern "C" void __dt__5ActorFv(Actor*, s32);
/* Frame durations of the first kind's animation. */
extern "C" const s32 lbl_804720E8[4] = { 10, 7, 10, 7 };
/* Sprite offsets by direction and frame, one table per kind. */
static const s32 sNwokFrames0[4][4] = {
    { 1, 0, 2, 0 },
    { 4, 3, 5, 3 },
    { 7, 6, 8, 6 },
    { 10, 9, 11, 9 },
};
static const s32 sNwokFrames1[4][2] = {
    { 0, 1 },
    { 2, 3 },
    { 4, 5 },
    { 6, 7 },
};
extern "C" f32 lbl_80542518;
extern "C" f32 lbl_80542528;
extern "C" f32 lbl_8054252C;
extern "C" f32 lbl_80542530;
extern "C" f32 lbl_80542534;
extern "C" const s32 sNwokRemainingNotices[3] = { 10, 5, 1 };
extern "C" void* gHud;
extern "C" void* gSoundMgr;
extern "C" void Hud_ShowMessage(void* snd, s32 a, s32 b, s32 c = 0);
extern "C" void Sound_SetBgmTempoMode(void* obj, s32 a);
extern "C" void* GetActorPool(void);
extern "C" s32 ActorPool_FindNextOfType(void* pool, u32 type, s32 afterId);
extern "C" void* ActorPool_GetByHandle(void* reg, s32 id);
extern "C" void Actor_DrawSprite(void*, const char*, s32, f32, f32, s32, s32);
extern "C" void* GetPlayerPosition(s32 idx);
extern "C" void Actor_GetNearestPlayerDir(void* this_, void* p, f32* len, s32 p4);
extern "C" f32 lbl_8054254C;
extern "C" f32 lbl_80542558;
extern "C" f32 lbl_80542568;
extern "C" f32 lbl_8054255C;
extern "C" f32 lbl_8054256C;
extern "C" void* lbl_80542510;
extern "C" f32 lbl_80542538;
extern "C" f32 lbl_8054253C;
extern "C" f32 lbl_80542540;
extern "C" f32 lbl_80542544;
extern "C" f32 lbl_80542548;
extern "C" f32 lbl_80542550;
extern "C" f32 lbl_80542554;
extern "C" int Player_IsBeingCarried(int idx);
extern "C" void Player_RequestKnockback(s32 idx, JGeometry::TVec3f v);

extern "C" Actor* fn_8034AA40(Actor* p, s16 n) {
    if (p) {
        *(void**)p = __vt__4NWOK;
        __dt__5ActorFv(p, 0);
        if (n > 0) operator delete(p);
    }
    return p;
}

// Counts grounded, free 'NIWA' chickens inside the pen bounds (pos + [24..88, 8..72]),
// marks each as in-pen and tallies per-player scores in mScores[4]. Triggers the
// "chickens remaining" HUD notices (10, 5, 1) and speeds up BGM at the final notice.
extern "C" s32 Nwok_CountChickens(u8* self) {
    NwokActor* pen = (NwokActor*)self;
    JGeometry::TBox2f penBox;
    f32 penRect[4];
    s32 handle = -1;
    s32 count = 0;

    penRect[0] = lbl_80542528; // 24.0f
    penRect[1] = lbl_8054252C; // 8.0f
    penRect[2] = lbl_80542530; // 88.0f
    penRect[3] = lbl_80542534; // 72.0f
    penBox = *(JGeometry::TBox2f*)penRect;
    penBox.addPos(*(JGeometry::TVec2<f32>*)&pen->mPos);

    pen->mScores[0] = 0;
    pen->mScores[1] = 0;
    pen->mScores[2] = 0;
    pen->mScores[3] = 0;

    while (1) {
        handle = ActorPool_FindNextOfType(GetActorPool(), 'NIWA', handle);
        if (handle < 0) {
            break;
        }
        NiwaActor* chicken = (NiwaActor*)ActorPool_GetByHandle(GetActorPool(), handle);
        if (chicken != NULL && (s32)pen->mRoom == (s32)chicken->mRoom && chicken->mPos.z < lbl_8054252C) {
            u8 inside = 0;
            if (chicken->mPos.x >= penBox.i.x && chicken->mPos.y >= penBox.i.y && chicken->mPos.x < penBox.f.x && chicken->mPos.y < penBox.f.y) {
                inside = 1;
            }
            if (inside == 1 && chicken->field_C4 == 0) {
                count++;
                chicken->mInPen = 1;
                pen->mScores[chicken->mPlayer]++;
            }
        }
    }

    s32 quota = sNwokRemainingNotices[pen->mLevel];
    if (quota >= pen->mGoal - count && pen->field_28C[pen->mLevel] == 0) {
        Hud_ShowMessage(gHud, NwokActor::MSG_CHICKENS_REMAINING, 0, quota);
        pen->field_28C[pen->mLevel] = 1;
        if (pen->mLevel == NwokActor::LAST_NOTICE) {
            Sound_SetBgmTempoMode(gSoundMgr, 1);
        }
        if (pen->mLevel < NwokActor::LAST_NOTICE) {
            pen->mLevel++;
        }
    }
    return count;
}

/* Players thrown into the pen bounce back out: while a player is carried their position is
   remembered (NwokActor::mCarryPos), on release the throw direction is worked out from it
   (mPushDir: 0 +x, 1 -x, 2 +y, 3 -y), and a player who lands inside the pen is knocked back
   the way they came. */
extern "C" void Nwok_BounceThrownPlayers(u8* self) {
    JGeometry::TBox2f pen;
    JGeometry::TVec3f pos, landPos, knockback;
    f32 penRect[4];
    s32 i;

    penRect[0] = lbl_80542538;
    penRect[1] = lbl_8054253C;
    penRect[2] = lbl_80542540;
    penRect[3] = lbl_80542544;
    pen = *(JGeometry::TBox2f*)penRect;

    pen.i.x += *(f32*)(self + 0xc);
    pen.i.y += *(f32*)(self + 0x10);
    pen.f.x += *(f32*)(self + 0xc);
    pen.f.y += *(f32*)(self + 0x10);

    for (i = 0; i < 4; i++) {
        if ((u8)Player_IsBeingCarried(i) == 1) {
            self[0x288 + i] = 1; /* mWasCarried[i] */
            *(JGeometry::TVec3f*)(self + 0x290 + i * 0xc) = *(JGeometry::TVec3f*)GetPlayerPosition(i);
        } else if (self[0x288 + i] == 1) {
            pos = *(JGeometry::TVec3f*)GetPlayerPosition(i);
            JGeometry::TVec3f* carryPos = (JGeometry::TVec3f*)(self + 0x290 + i * 0xc);
            if (pos.x > carryPos->x) {
                *(s32*)(self + 0x260 + i * 4) = 0;
            } else if (pos.x < carryPos->x) {
                *(s32*)(self + 0x260 + i * 4) = 1;
            } else if (pos.y > carryPos->y) {
                *(s32*)(self + 0x260 + i * 4) = 2;
            } else {
                *(s32*)(self + 0x260 + i * 4) = 3;
            }
            self[0x288 + i] = 0;
        }

        landPos = *(JGeometry::TVec3f*)GetPlayerPosition(i);
        if (landPos.z <= 0.0f) {
            u8 inside = 0;
            if (landPos.x >= pen.i.x && landPos.y >= pen.i.y && landPos.x < pen.f.x && landPos.y < pen.f.y) {
                inside = 1;
            }
            if (inside == 1) {
                Hud_ShowMessage(gHud, 0x410, 0, 0);
                switch (*(s32*)(self + 0x260 + i * 4)) {
                case 0: /* thrown toward +x: pushed back toward -x */
                    knockback.x = lbl_80542548;
                    knockback.y = lbl_8054254C;
                    knockback.z = lbl_80542550;
                    break;
                case 1:
                    knockback.x = lbl_80542554;
                    knockback.y = lbl_8054254C;
                    knockback.z = lbl_80542550;
                    break;
                case 2:
                    knockback.x = lbl_8054254C;
                    knockback.y = lbl_80542548;
                    knockback.z = lbl_80542550;
                    break;
                case 3:
                    knockback.x = lbl_8054254C;
                    knockback.y = lbl_80542554;
                    knockback.z = lbl_80542550;
                    break;
                }
                Player_RequestKnockback(i, knockback);
            }
        }
    }
}

#pragma opt_propagation off
extern "C" void fn_8034AFE8(u8* p) {
    const char* str;
    s32 id;
    switch (*(s32*)(p + 0x244)) {
    case 0:
        str = "enemy_both2_sob.bin";
        id = sNwokFrames0[*(s32*)(p + 0x23c)][*(s32*)(p + 0x238)] + 0x218;
        break;
    case 1:
        str = "enemy_gc_sob.bin";
        id = sNwokFrames1[*(s32*)(p + 0x23c)][*(s32*)(p + 0x238)] + 0x2e6;
        break;
    }
    Actor_DrawSprite(p, str, id, lbl_80542518, lbl_80542518, 0, 0);
}
#pragma opt_propagation reset
#include "JSystem/JMath/JMath.h"
extern "C" u8* gGameContext;
extern "C" u8* lbl_8053AF08;
extern "C" void* gGraphicsMgr;
extern "C" void Players_RegisterArea(void*,s32,s32);
extern "C" u8* fn_8020D58C(void);
extern "C" void fn_8020D8C0(void*,void*,s32,s32);
extern "C" void Players_OfferInteractionInArea(void*,s32,s32,s32,s32);
extern "C" s32 Talk_GetRequestingPlayer(s32);
extern "C" u8 fn_802300EC(s32);
extern "C" u8 Msg_OpenMessage(s32,s32,s32,s32,const JGeometry::TVec3f&,s32);
extern "C" u8 Msg_StepMessageWindow(s32);
extern "C" s32 fn_8037EFB4(s32);
extern "C" u8 fn_8038470C(s32,s32);
extern "C" void fn_8038938C(s32,s32);
extern "C" void fn_803894BC(s32,s32);
extern "C" void fn_80389254(s32,s32);
extern "C" u8 Talk_IsFinished(s32,s32);
extern "C" void* GetAreaManager(void);
extern "C" void fn_801F6884(void*);
extern "C" s32 fn_801F68E0(void*);
extern "C" void Actor_PlayJingle(void*,s32);
extern "C" void Sound_StartBgm(void*,u32,s32,s32);
extern "C" void fn_8022ADE4(void);
extern "C" void fn_8022ADCC(void);
extern "C" void fn_80138B7C(void*);
extern "C" s32 Game_CountActivePlayers(void*);
extern "C" void fn_802D7844(void*,s32,s32);
extern "C" u8 fn_802308E0(s32);
extern "C" u8 fn_80236B50(s32);
extern "C" u8 IsPlayerLinked(s32);
extern "C" s32 GetPlayerLinkTargetIndex(s32);
extern "C" s32 Actor_CreateByID(void*,u32,u32,void*,u32,s32,s32);
extern "C" void fn_8043D874(void*,s32,s32,s32);
extern "C" void Camera_AddFocusPoint(void*,void*);
extern "C" f32 lbl_80542560;
extern "C" f32 lbl_80542564;
extern "C" void fn_8022FF8C(s32,void*,s32,s32,s32,s32);
#pragma inline_depth(8)
static inline u8 nwokEnabled(s32 i){u8 mask=1<<i;return (gGameContext[0x82]&mask)!=0;}
static inline bool nwokHasChicken(u8* self,JGeometry::TBox2f& tmp,JGeometry::TBox2f& box){
tmp.i.x=lbl_80542528;tmp.i.y=lbl_8054252C;tmp.f.x=lbl_80542530;tmp.f.y=lbl_80542534;
box=tmp;box.addPos(*(JGeometry::TVec2<f32>*)(self+0xc));
s32 index=-1;
for(;;){index=ActorPool_FindNextOfType(GetActorPool(),0x4e495741,index);if(index<0)break;
u8* obj=(u8*)ActorPool_GetByHandle(GetActorPool(),index);
if(obj&&*(s32*)(self+0x4)==*(s32*)(obj+0x4)&&*(f32*)(obj+0x14)<lbl_8054252C){u8 inside=0;if(*(f32*)(obj+0xc)>=box.i.x&&*(f32*)(obj+0x10)>=box.i.y&&*(f32*)(obj+0xc)<box.f.x&&*(f32*)(obj+0x10)<box.f.y)inside=1;if(inside==1&&obj[0xc4]==0)return true;}
}return false;
}
static inline void nwokTally(u8* self,JGeometry::TBox2f& tmp,JGeometry::TBox2f& box){
tmp.i.x=lbl_80542528;tmp.i.y=lbl_8054252C;tmp.f.x=lbl_80542530;tmp.f.y=lbl_80542534;
box=tmp;box.addPos(*(JGeometry::TVec2<f32>*)(self+0xc));
*(s32*)(self+0x274)=0;*(s32*)(self+0x278)=0;*(s32*)(self+0x27c)=0;*(s32*)(self+0x280)=0;s32 index=-1;
for(;;){index=ActorPool_FindNextOfType(GetActorPool(),0x4e495741,index);if(index<0)break;
u8* obj=(u8*)ActorPool_GetByHandle(GetActorPool(),index);
if(obj){s32 owner=*(s32*)(obj+0x25c);if(owner>=0&&*(s32*)(self+0x4)==*(s32*)(obj+0x4)&&*(f32*)(obj+0x14)<lbl_8054252C){
u8 inside=0;if(*(f32*)(obj+0xc)>=box.i.x&&*(f32*)(obj+0x10)>=box.i.y&&*(f32*)(obj+0xc)<box.f.x&&*(f32*)(obj+0x10)<box.f.y)inside=1;if(inside==1){if(obj[0x2a3]==1)self[0x284+owner]=1;*(s32*)(self+0x274);(*(s32*)(self+0x274+*(s32*)(obj+0x25c)*4))+=1;}
}}}
}
static inline f32 nwokRandom() {
    return ((JMARandFast*)(gGameContext+GAME_RNG_SEED))->get_ufloat_1();
}
/* Shows player `i`'s score. */
static inline void nwokShowScore(s32 i,s32 score) {
    u8 mask=1<<i;
    lbl_8053AF08[0x28+i]=score;
    lbl_8053AF08[0x2c]|=mask;
}
/* The room's rectangle in the world. */
static inline JGeometry::TBox2f& nwokRoomBox(s32 room) {
    u8* manager=(u8*)GetAreaManager();
    return *(JGeometry::TBox2f*)(room<8 ? manager+0xcc : manager+0xdc);
}
/* Adds the actor's hit rectangle to the list. */
static inline void nwokAddOwnRect(u8* self,JGeometry::TBox2f* box) {
    s32 room;
    s32 handle;
    handle=*(s32*)(self+0x198);
    room=*(s32*)(self+4);
    u8* list=fn_8020D58C();
    fn_8020D8C0(list+list[0]*0x784+4,box,room,handle);
}
#pragma opt_propagation reset


/* The player with the most chickens, a random one of them when several do. */
static inline s32 nwokBestPlayer(NwokActor* self, s32* choices) {
    s32 best = self->mScores[0];
    s32 count = 0;
    if (Game_CountActivePlayers(gGameContext) == 1) {
        return 0;
    }
    for (s32 i = 1; i < 4; i++) {
        if (best < self->mScores[i]) {
            best = self->mScores[i];
        }
    }
    s32 i;
    s32* next = choices;
    for (i = 0; i < 4; i++) {
        if (best == self->mScores[i]) {
            *next++ = i;
            count++;
        }
    }
    if (count == 1) {
        return choices[0];
    }
    return choices[(s32)((f32)count * nwokRandom())];
}

/* Drops a prize where `player` stands. */
static inline void nwokDropPrize(NwokActor* self, s32 player, s32 param) {
    void* pos = GetPlayerPosition(player);
    Actor_CreateByID(GetActorPool(), 'IMUP', self->field_04, pos, param, -1, -1);
}

extern "C" void fn_8034B088(NwokActor* self) {
    JGeometry::TBox2f box;
    JGeometry::TVec3f msg0, msg4, msg6, msg9, msg11, camera;
    JGeometry::TBox2f queryTmp, queryBox, tallyTmp, tallyBox;
    s32 choices[4];
    JGeometry::TVec3f delta;
    f32 distance;
    s32 count = 0;

    if (self->mState == 6 || self->mState == 7) {
        for (s32 i = 0; i < 4; i++) {
            if (nwokEnabled(i) == 1) {
                nwokShowScore(i, self->mScores[i]);
            }
        }
        count = Nwok_CountChickens((u8*)self);
    }
    box.i.x = self->field_60;
    box.i.y = self->field_64;
    box.f.x = self->field_68;
    box.f.y = self->field_6C;
    box.addPos(*(JGeometry::TVec2<f32>*)&self->field_0C);
    Players_RegisterArea(&box, self->field_04, self->field_198);
    nwokAddOwnRect((u8*)self, &box);
    Nwok_BounceThrownPlayers((u8*)self);

    s32 state = self->mState;
    switch (state) {
    case 0:
        if (nwokHasChicken((u8*)self, queryTmp, queryBox) == 1) {
            self->mState = 4;
            break;
        }
        Players_OfferInteractionInArea(&box, self->field_04, self->field_198, 1, 0);
        self->mPlayer = Talk_GetRequestingPlayer(self->field_198);
        if (self->mPlayer >= 0 && fn_802300EC(self->mPlayer)) {
            s32 handle = self->field_198;
            s32 room = self->field_04;
            if (Msg_OpenMessage(self->mPlayer, self->mMessage, handle, room, (msg0 = *(JGeometry::TVec3f*)&self->field_0C, msg0), 0)) {
                self->mState = 1;
            }
        }
        break;
    case 1:
        Players_OfferInteractionInArea(&box, self->field_04, self->field_198, 1, 0);
        if (Msg_StepMessageWindow(self->mPlayer)) {
            switch (fn_8037EFB4(self->mPlayer)) {
            case 0:
                switch (self->mKind) {
                case 0:
                    self->mMessage = 0x425;
                    break;
                case 1:
                    self->mMessage = 0x429;
                    break;
                }
                fn_8038938C(self->mPlayer, self->mGoal);
                if (fn_8038470C(self->mPlayer, self->mMessage)) {
                    self->mState = 3;
                }
                break;
            case 1:
                switch (self->mKind) {
                case 0:
                    self->mMessage = 0x424;
                    break;
                case 1:
                    self->mMessage = 0x428;
                    break;
                }
                if (fn_8038470C(self->mPlayer, self->mMessage)) {
                    self->mState = 2;
                }
                break;
            }
        }
        break;
    case 2:
    case 3:
    case 5:
    case 12:
        if (state == 5) {
            box = nwokRoomBox(self->field_04);
        }
        Players_OfferInteractionInArea(&box, self->field_04, self->field_198, 1, 0);
        if (!Talk_IsFinished(self->mPlayer, self->field_198)) {
            break;
        }
        fn_801F6884(GetActorPool());
        switch (self->mState) {
        case 3:
        case 5:
            Actor_PlayJingle(self, 0x3a);
            Sound_StartBgm(gSoundMgr, 0x1000007, 1, 0);
            fn_8022ADE4();
            self->mState = 6;
            break;
        case 2:
            switch (self->mKind) {
            case 0:
                self->mMessage = 0x423;
                break;
            case 1:
                self->mMessage = 0x427;
                break;
            }
            self->mState = 0;
            break;
        case 12:
            Players_OfferInteractionInArea(&box, self->field_04, self->field_198, 1, 0);
            if (Talk_IsFinished(self->mPlayer, self->field_198)) {
                fn_801F6884(GetActorPool());
                self->mState = 11;
            }
            break;
        }
        break;
    case 4: {
        if (fn_801F68E0(GetActorPool()) != 1) {
            break;
        }
        box = nwokRoomBox(self->field_04);
        Players_OfferInteractionInArea(&box, self->field_04, self->field_198, 0, 0);
        self->mPlayer = Talk_GetRequestingPlayer(self->field_198);
        if (self->mPlayer < 0) {
            break;
        }
        fn_8038938C(self->mPlayer, self->mGoal);
        s32 handle = self->field_198;
        s32 room = self->field_04;
        if (Msg_OpenMessage(self->mPlayer, 0x42f, handle, room, (msg4 = *(JGeometry::TVec3f*)&self->field_0C, msg4), 0x112)) {
            self->mState = 5;
        }
        break;
    }
    case 6:
        if (count >= self->mGoal) {
            Actor_PlayJingle(self, 0x3b);
            Sound_SetBgmTempoMode(gSoundMgr, 0);
            fn_80138B7C(gGameContext);
            nwokTally((u8*)self, tallyTmp, tallyBox);
            for (s32 i = 0; i < 4; i++) {
                fn_802D7844(GetAreaManager(), self->field_284[i], i);
            }
            self->field_254 = nwokBestPlayer(self, choices);
            fn_8022ADCC();
            *(bool*)&self->field_28C[3] = fn_801F68E0(GetActorPool()) != 0;
            self->mState = 9;
        } else {
            self->field_270 = count;
            self->field_248++;
            Players_OfferInteractionInArea(&box, self->field_04, self->field_198, 1, 0);
            self->mPlayer = Talk_GetRequestingPlayer(self->field_198);
            if (self->mPlayer >= 0 && fn_802300EC(self->mPlayer)) {
                fn_8038938C(self->mPlayer, self->field_270);
                switch (self->mKind) {
                case 0:
                    self->mMessage = 0x42c;
                    break;
                case 1:
                    self->mMessage = 0x42a;
                    break;
                }
                if (fn_802300EC(self->mPlayer)) {
                    s32 handle = self->field_198;
                    s32 room = self->field_04;
                    if (Msg_OpenMessage(self->mPlayer, self->mMessage, handle, room, (msg6 = *(JGeometry::TVec3f*)&self->field_0C, msg6), 1)) {
                        self->mState = 7;
                    }
                }
            }
        }
        break;
    case 7:
    case 8:
        if (count < self->mGoal) {
            self->field_248++;
        }
        Players_OfferInteractionInArea(&box, self->field_04, self->field_198, 1, 0);
        if (Msg_StepMessageWindow(self->mPlayer)) {
            switch (self->mState) {
            case 7:
                fn_8038938C(self->mPlayer, self->mGoal - self->field_270);
                switch (self->mKind) {
                case 0:
                    self->mMessage = 0x42e;
                    break;
                case 1:
                    self->mMessage = 0x42d;
                    break;
                }
                if (fn_8038470C(self->mPlayer, self->mMessage)) {
                    self->mState = 8;
                }
                break;
            case 8:
                if (Talk_IsFinished(self->mPlayer, self->field_198)) {
                    fn_801F6884(GetActorPool());
                    self->mState = 6;
                }
                break;
            }
        }
        break;
    case 9: {
        if (self->field_28C[3] == 0) {
            *(bool*)&self->field_28C[3] = fn_801F68E0(GetActorPool()) != 0;
        }
        if (self->field_250 > 0) {
            self->field_250--;
            break;
        }
        if (!self->field_28C[3]) {
            break;
        }
        box = nwokRoomBox(self->field_04);
        switch (self->mKind) {
        case 0:
            Players_OfferInteractionInArea(&box, self->field_04, self->field_198, 0, 0);
            break;
        case 1:
            fn_8022FF8C(self->field_254, &box, self->field_04, self->field_198, 0, 0);
            break;
        }
        self->mPlayer = Talk_GetRequestingPlayer(self->field_198);
        if (self->mPlayer < 0) {
            break;
        }
        switch (self->mKind) {
        case 0:
            self->mMessage = 0x426;
            break;
        case 1:
            self->mMessage = 0x42b;
            fn_803894BC(self->mPlayer, self->field_254);
            break;
        }
        s32 handle = self->field_198;
        s32 room = self->field_04;
        if (Msg_OpenMessage(self->mPlayer, self->mMessage, handle, room, (msg9 = *(JGeometry::TVec3f*)&self->field_0C, msg9), 0x112)) {
            self->mState = 10;
        }
        break;
    }
    case 10: {
        s32 restrictArea = 1;
        if (self->mKind == 0) {
            box = nwokRoomBox(self->field_04);
            restrictArea = 0;
        }
        Players_OfferInteractionInArea(&box, self->field_04, self->field_198, restrictArea, 0);
        if (!Msg_StepMessageWindow(self->mPlayer)) {
            break;
        }
        switch (self->mKind) {
        case 0:
            if (self->field_258 < Game_CountActivePlayers(gGameContext)) {
                fn_803894BC(self->mPlayer, self->field_258 + 1);
                fn_8038938C(self->mPlayer, self->mScores[self->field_258]);
                fn_80389254(self->mPlayer, self->mScores[self->field_258] * 100);
                if (self->mScores[self->field_258] > 0) {
                    if (fn_8038470C(self->mPlayer, 0x427) == 1) {
                        fn_8043D874(gHud, self->field_258, self->mScores[self->field_258] * 100, 0);
                        self->field_258++;
                    }
                } else if (fn_8038470C(self->mPlayer, 0x428) == 1) {
                    self->field_258++;
                }
            } else if (self->field_258 == Game_CountActivePlayers(gGameContext)) {
                if (fn_8038470C(self->mPlayer, 0x429) == 1) {
                    self->field_258++;
                }
            } else if (Talk_IsFinished(self->mPlayer, self->field_198)) {
                fn_801F6884(GetActorPool());
                self->mState = 11;
                self->v10(0xff, 1);
            }
            break;
        case 1:
            if (!Talk_IsFinished(self->mPlayer, self->field_198)) {
                break;
            }
            fn_801F6884(GetActorPool());
            if (fn_802308E0(self->field_254) != 1) {
                break;
            }
            s32 winner;
            s32 i;
            for (i = 0; i < 4; i++) {
                winner = self->field_254;
                if (winner == i) {
                    nwokDropPrize(self, winner, (winner << 26) | (winner << 24) | 0x1000a);
                } else if (!fn_80236B50(i) && IsPlayerLinked(i) == 1 && self->field_254 == GetPlayerLinkTargetIndex(i)) {
                    winner = self->field_254;
                    nwokDropPrize(self, i, (winner << 26) | 0x10000000 | (i << 24) | 0x1000a);
                }
            }
            self->mState = 11;
            self->v10(0xff, 1);
            break;
        }
        break;
    }
    case 11:
        Players_OfferInteractionInArea(&box, self->field_04, self->field_198, 1, 0);
        self->mPlayer = Talk_GetRequestingPlayer(self->field_198);
        if (self->mPlayer < 0) {
            break;
        }
        switch (self->mKind) {
        case 0:
            self->mMessage = 0x435;
            break;
        case 1:
            self->mMessage = 0x430;
            break;
        }
        if (fn_802300EC(self->mPlayer)) {
            s32 handle = self->field_198;
            s32 room = self->field_04;
            if (Msg_OpenMessage(self->mPlayer, self->mMessage, handle, room, (msg11 = *(JGeometry::TVec3f*)&self->field_0C, msg11), 0)) {
                self->mState = 12;
            }
        }
        break;
    case 13:
        if (self->field_250 <= 0) {
            self->field_0C.x -= lbl_80542560;
        } else {
            self->field_250--;
        }
        if (self->field_24.x - self->field_0C.x >= lbl_80542564) {
            self->mState = 11;
        }
        break;
    }

    Actor_GetNearestPlayerDir(self, &delta, &distance, 0);
    if (distance < lbl_80542558) {
        f32 radians = JMath::atanTable_.atan2_(-delta.x, -delta.y);
        radians *= lbl_8054255C;
        u16 angle = (s32)radians;
        if (angle < 0x2000 || angle >= 0xe000) {
            self->mDirection = 3;
        } else if (angle >= 0x2000 && angle < 0x6000) {
            self->mDirection = 1;
        } else if (angle >= 0x6000 && angle <= 0xa000) {
            self->mDirection = 2;
        } else {
            self->mDirection = 0;
        }
    } else if (self->mState == 13) {
        self->mDirection = 1;
    } else {
        self->mDirection = 2;
    }

    *(s32*)&self->mResName -= 1;
    if (*(s32*)&self->mResName <= 0) {
        self->mFrame++;
        switch (self->mKind) {
        case 0:
            self->mFrame &= 3;
            *(s32*)&self->mResName = lbl_804720E8[self->mFrame];
            break;
        case 1:
            self->mFrame &= 1;
            *(s32*)&self->mResName = ((s32*)&lbl_80542510)[self->mFrame];
            break;
        }
    }
    if (self->mState >= 6 && self->mState <= 10) {
        f32 x;
        f32 y;
        y = self->field_0C.y;
        y -= self->field_0C.z;
        x = self->field_0C.x;
        camera.set(x, y, lbl_8054254C);
        Camera_AddFocusPoint(((void**)gGraphicsMgr)[9], &camera);
    }
}
#pragma opt_propagation reset
extern "C" void* GetActorPool(void);
extern "C" s32 ActorPool_FindNextOfType(void* mgr, u32 code, s32 idx);
extern "C" void* ActorPool_GetByHandle(void* mgr, s32 idx);
extern "C" u8* gGameContext;
extern "C" void fn_8034C358(void) {
    s32 list[30];
    s32 idx = -1;
    s32 count = 0;
    while (1) {
        s32 v = ActorPool_FindNextOfType(GetActorPool(), 0x4e495741, idx);
        idx = v;
        if (v < 0) break;
        if (count < 30) {
            list[count] = v;
            count++;
        }
    }
    u8* g = gGameContext;
    *(u32*)(g + GAME_RNG_SEED) = *(u32*)(g + GAME_RNG_SEED) * 0x19660d + 0x3c6ef35f;
    u32 bits = (*(u32*)(g + GAME_RNG_SEED) >> 9) | 0x3f800000;
    void* mgr = GetActorPool();
    f32 r = *(f32*)&bits;
    s32 n = (s32)((f32)count * (r - lbl_80542518));
    u8* p = (u8*)ActorPool_GetByHandle(mgr, list[n]);
    if (p != 0) {
        p[0x2a3] = 1;
    }
}

// Initialises an NWOK actor: clears its state and per-player records, snaps it to the centre of its
// 16-unit tile, faces it towards a nearby player (or a default way), and picks its resource and message by kind.
extern "C" void Nwok_Init(NwokActor* self) {
    self->mState = 0;
    self->field_B0 = 0x1000;
    self->field_3C.x = 0.0f;
    self->field_3C.y = 0.0f;
    self->field_3C.z = 0.0f;
    self->field_108 = 10000;
    self->mFrame = 0;
    self->mResName = 0;
    self->mMessage = 0;
    self->mKind = self->field_90 & 0xf;
    self->field_248 = 0;
    self->mGoal = (self->field_90 >> 4) & 0xff;
    self->field_270 = 0;
    self->field_250 = 0x3c;
    self->field_254 = -1;
    self->field_258 = 0;
    self->mLevel = 0;
    self->field_28C[3] = 0;
    for (int j = 0; j < 3; j++) {
        self->field_28C[j] = 0;
    }
    for (s32 player = 0; player < 4; player++) {
        self->mScores[player] = 0;
        self->field_284[player] = 0;
        self->mPushDir[player] = -1;
        self->mWasCarried[player] = 0;
        self->mCarryPos[player] = *(JGeometry::TVec3f*)GetPlayerPosition(player);
    }
    self->field_0C.x = (f32)((s32)self->field_0C.x / 16) * 16.0f + 8.0f;
    self->field_0C.y = (f32)((s32)self->field_0C.y / 16) * 16.0f + 8.0f;

    Vec toPlayer;
    f32 distance;
    Actor_GetNearestPlayerDir(self, &toPlayer, &distance, 0);
    if (distance < 100.0f) {
        f32 angle = JMath::atanTable_.atan2_(-toPlayer.x, -toPlayer.y);
        angle *= lbl_8054255C;
        u32 ang = (u16)angle;
        if (ang < 0x2000 || ang >= 0xe000) {
            self->mDirection = 3;
        } else if (ang >= 0x2000 && ang < 0x6000) {
            self->mDirection = 1;
        } else if (ang >= 0x6000 && ang <= 0xa000) {
            self->mDirection = 2;
        } else {
            self->mDirection = 0;
        }
    } else {
        if (self->mState == 0xd) {
            self->mDirection = 1;
        } else {
            self->mDirection = 2;
        }
    }
    self->field_60 = -8.0f;
    self->field_64 = -8.0f;
    self->field_68 = 8.0f;
    self->field_6C = 8.0f;
    switch (self->mKind) {
    case 0:
        self->mResName = *(void**)lbl_804720E8;
        self->mMessage = 0x423;
        break;
    case 1:
        self->mResName = lbl_80542510;
        self->mMessage = 0x427;
        break;
    }
    if ((u8)self->v11() == 1) {
        self->mState = 0xb;
    }
}
#pragma opt_propagation reset



