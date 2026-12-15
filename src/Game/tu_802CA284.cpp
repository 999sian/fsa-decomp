#define GAME_ACTOR_USE_SDK_VEC
#include "Game/Actor.h"
#include "Game/SinitPoolChain.h"
#include "Game/ItemBase.h"
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JParticle/JPAEmitter.h"


extern "C" u8 lbl_804A8F74[];
extern "C" void __dl__FPv(void* p);
extern "C" void __dt__5ActorFv(Actor* self, s16 flag);
extern u8* lbl_8053AAF8;
extern "C" u8 fn_802DEBF8(void);
extern "C" u8 fn_802DEBA0(void);
extern "C" u8 fn_802DE814(void);
extern "C" s32 fn_80237774(s32);
typedef f32 Mtx[3][4];
extern "C" u8* fn_802D6A9C(void);
extern "C" s32 fn_8022EA0C(s32 i, void* m);
extern "C" Vec* GetPlayerPosition(s32 i = 0);
extern "C" void* GetSharedArchiveResource(u32 tag, const char* name);
extern "C" void fn_802F745C(void* obj, Vec* pos, void* tex, u8* idx);
extern u8* lbl_8053AB10;
extern "C" u8 lbl_80540D88[4];
extern "C" u8 lbl_80540D8C[4];
extern "C" u8 lbl_80540D90[4];
extern "C" const char* lbl_804A8F50[];
extern "C" const char* lbl_804A8F60[];
extern "C" char lbl_8046D8CC[];
extern "C" char lbl_8046D8E0[];
extern "C" f32 lbl_80540D94;
extern "C" const f32 lbl_80540D98;
extern "C" f32 lbl_80540D9C;
extern "C" f32 lbl_80540DA0;
static inline u32 Tu802CA284_isActive(s32 i) {
    return (lbl_8053AAF8[0x82] & (u8)(1 << i)) != 0;
}

#pragma opt_common_subs off
// Draws each active player's item or magic feedback icon above their on-screen position.
extern "C" void fn_802CA284(u8* actor) {
    u8* playerSlot;
    s32 playerIndex;
    u8* iconActor;

    iconActor = actor;
    playerSlot = iconActor;
    for (playerIndex = 0; playerIndex < 4; playerIndex++) {
        if (fn_802D6A9C()[0x131ef] == 0 && *(s32*)(playerSlot + 0x27c) != 0) {
            DrawRec draw;
            f32 transform[3][4];
            u8* tintBytes = (u8*)&draw.w10;
            u32 isActive = (lbl_8053AAF8[0x82] & (u8)((u32)1 << playerIndex)) != 0;

            if (isActive == 1) {
                switch (*(s32*)(playerSlot + 0x28c)) {
                case 1: {
                    JGeometry::TVec3<f32> iconPosition;
                    void* texture;

                    transform[0][3] = lbl_80540D94;
                    transform[1][3] = lbl_80540D94;
                    transform[2][3] = lbl_80540D94;
                    draw.b1c = 1;
                    draw.b1d = 1;
                    draw.b2d = 1;
                    tintBytes[0] = lbl_80540D88[*(s32*)(playerSlot + 0x244)];
                    tintBytes[1] = lbl_80540D8C[*(s32*)(playerSlot + 0x244)];
                    tintBytes[2] = lbl_80540D90[*(s32*)(playerSlot + 0x244)];
                    tintBytes[3] = iconActor[0x274 + playerIndex];
                    transform[0][0] = lbl_80540D98; transform[0][1] = lbl_80540D94; transform[0][2] = lbl_80540D94;
                    transform[1][0] = lbl_80540D94; transform[1][1] = lbl_80540D98; transform[1][2] = lbl_80540D94;
                    transform[2][0] = lbl_80540D94; transform[2][1] = lbl_80540D94; transform[2][2] = lbl_80540D98;
                    draw.w18 = transform;
                    *(JGeometry::TVec3<f32>*)(iconActor + 0xc) = *(JGeometry::TVec3<f32>*)GetPlayerPosition(fn_8022EA0C(playerIndex, transform));
                    texture = GetSharedArchiveResource(0x54494D47, lbl_804A8F50[*(s32*)(playerSlot + 0x244)]);
                    iconPosition.set(*(f32*)(iconActor + 0xc), *(f32*)(iconActor + 0x10) - lbl_80540D9C, *(f32*)(iconActor + 0x14));
                    if (*(s32*)(iconActor + 4) < 8) {
                        fn_802F745C(*(void**)(lbl_8053AB10 + 0x20), &iconPosition, texture, (u8*)&draw);
                    }
                    break;
                }
                case 2: {
                    JGeometry::TVec3<f32> iconPosition;
                    void* texture;

                    transform[0][3] = lbl_80540D94;
                    transform[1][3] = lbl_80540D94;
                    transform[2][3] = lbl_80540D94;
                    draw.b1c = 1;
                    draw.b1d = 1;
                    draw.b2d = 1;
                    tintBytes[0] = 0xf2;
                    tintBytes[1] = 0x49;
                    tintBytes[2] = 0x12;
                    tintBytes[3] = iconActor[0x274 + playerIndex];
                    transform[0][0] = lbl_80540D98; transform[0][1] = lbl_80540D94; transform[0][2] = lbl_80540D94;
                    transform[1][0] = lbl_80540D94; transform[1][1] = lbl_80540D98; transform[1][2] = lbl_80540D94;
                    transform[2][0] = lbl_80540D94; transform[2][1] = lbl_80540D94; transform[2][2] = lbl_80540D98;
                    draw.w18 = transform;
                    *(JGeometry::TVec3<f32>*)(iconActor + 0xc) = *(JGeometry::TVec3<f32>*)GetPlayerPosition(fn_8022EA0C(playerIndex, transform));
                    texture = GetSharedArchiveResource(0x54494D47, lbl_8046D8CC);
                    iconPosition.set(*(f32*)(iconActor + 0xc), *(f32*)(iconActor + 0x10) - lbl_80540D9C, *(f32*)(iconActor + 0x14));
                    if (*(s32*)(iconActor + 4) < 8) {
                        fn_802F745C(*(void**)(lbl_8053AB10 + 0x20), &iconPosition, texture, (u8*)&draw);
                    }
                    break;
                }
                case 3: {
                    JGeometry::TVec3<f32> iconPosition;
                    void* texture;

                    transform[0][3] = lbl_80540D94;
                    transform[1][3] = lbl_80540D94;
                    transform[2][3] = lbl_80540D94;
                    draw.b1c = 1;
                    draw.b1d = 1;
                    draw.b2d = 1;
                    tintBytes[0] = 0xf2;
                    tintBytes[1] = 0x49;
                    tintBytes[2] = 0x12;
                    tintBytes[3] = iconActor[0x274 + playerIndex];
                    transform[0][0] = lbl_80540D98; transform[0][1] = lbl_80540D94; transform[0][2] = lbl_80540D94;
                    transform[1][0] = lbl_80540D94; transform[1][1] = lbl_80540D98; transform[1][2] = lbl_80540D94;
                    transform[2][0] = lbl_80540D94; transform[2][1] = lbl_80540D94; transform[2][2] = lbl_80540D98;
                    draw.w18 = transform;
                    *(JGeometry::TVec3<f32>*)(iconActor + 0xc) = *(JGeometry::TVec3<f32>*)GetPlayerPosition(fn_8022EA0C(playerIndex, transform));
                    texture = GetSharedArchiveResource(0x54494D47, lbl_8046D8E0);
                    iconPosition.set(*(f32*)(iconActor + 0xc), *(f32*)(iconActor + 0x10) - lbl_80540D9C, *(f32*)(iconActor + 0x14));
                    if (*(s32*)(iconActor + 4) < 8) {
                        fn_802F745C(*(void**)(lbl_8053AB10 + 0x20), &iconPosition, texture, (u8*)&draw);
                    }
                    break;
                }
                case 4:
                case 5:
                case 6:
                case 7:
                case 8: {
                    JGeometry::TVec3<f32> iconPosition;
                    void* texture;

                    transform[0][3] = lbl_80540D94;
                    transform[1][3] = lbl_80540D94;
                    transform[2][3] = lbl_80540D94;
                    draw.b1c = 1;
                    draw.b1d = 1;
                    draw.b2d = 1;
                    tintBytes[0] = 0xff;
                    tintBytes[1] = 0xff;
                    tintBytes[2] = 0xff;
                    tintBytes[3] = iconActor[0x274 + playerIndex];
                    transform[0][0] = lbl_80540DA0; transform[0][1] = lbl_80540D94; transform[0][2] = lbl_80540D94;
                    transform[1][0] = lbl_80540D94; transform[1][1] = lbl_80540DA0; transform[1][2] = lbl_80540D94;
                    transform[2][0] = lbl_80540D94; transform[2][1] = lbl_80540D94; transform[2][2] = lbl_80540DA0;
                    draw.w18 = transform;
                    *(JGeometry::TVec3<f32>*)(iconActor + 0xc) = *(JGeometry::TVec3<f32>*)GetPlayerPosition(fn_8022EA0C(playerIndex, transform));
                    texture = GetSharedArchiveResource(0x54494D47, lbl_804A8F60[*(s32*)(playerSlot + 0x28c) - 4]);
                    iconPosition.set(*(f32*)(iconActor + 0xc), *(f32*)(iconActor + 0x10) - lbl_80540D9C, *(f32*)(iconActor + 0x14));
                    if (*(s32*)(iconActor + 4) < 8) {
                        fn_802F745C(*(void**)(lbl_8053AB10 + 0x20), &iconPosition, texture, (u8*)&draw);
                    }
                    break;
                }
                }
            }
        }
        playerSlot += 4;
    }
}
#pragma opt_common_subs on
extern "C" u8 lbl_8050EC80[];
extern "C" s32 fn_80138A30(void* p);
extern "C" s32 fn_80236100(s32 i);
extern "C" s32 fn_80237774(s32 i);
extern "C" u8 fn_8022AF5C(void);
extern "C" s32 fn_8023DE58(s32 i);
extern "C" u8 fn_8023BE0C(s32 i);
extern "C" u8 fn_8022D75C(s32 i);
extern "C" u8 fn_8023BCD4(s32 i);
extern "C" u8 fn_802D46D8(u8* a, s32 i, s32 b, s32 c = 0);
extern "C" s32 SpawnParticleEffect(s32 a, Vec* b, s32 id, s32 c, s32 d, s32 e, s32 f, s32 g, f32 h);
// Recalculate player ranks and update the timed rank-change indicators and particles.
extern "C" void fn_802CA7F4(u8* indicator) {
    u8* playerFields;
    s32 player;
    u8* effectFields;
    u8* emitter;
    s32 otherPlayer;
    s32 higherScores;
    s32 rankedPlayer;
    s32 alternateScore;
    s32 score;
    s32 alternateScores[5];
    s32 scores[4];
    u8 rankingMode;
    u32 active;

    *(Vec*)(indicator + 0xc) = *GetPlayerPosition(0);

    if (lbl_8053AAF8[0x7e] == 1) {
        if (lbl_8053AAF8[0x7f] == 1) {
            for (player = 0; player < fn_80138A30(lbl_8053AAF8); player++) {
                alternateScores[player] = fn_80236100(player);
            }
            for (rankedPlayer = 0; rankedPlayer < fn_80138A30(lbl_8053AAF8); rankedPlayer++) {
                alternateScore = alternateScores[rankedPlayer];
                higherScores = 0;
                for (otherPlayer = 0; otherPlayer < fn_80138A30(lbl_8053AAF8); otherPlayer++) {
                    if (rankedPlayer != otherPlayer && alternateScore < alternateScores[otherPlayer]) {
                        higherScores++;
                    }
                }
                *(s32*)(indicator + 0x244 + rankedPlayer * 4) = higherScores;
            }
        } else {
            for (player = 0; player < 4; player++) {
                active = (lbl_8053AAF8[0x82] & (u8)((u32)1 << player)) != 0;
                if (active == 1) {
                    scores[player] = fn_80237774(player);
                } else {
                    scores[player] = 0;
                }
            }
            for (rankedPlayer = 0; rankedPlayer < 4; rankedPlayer++) {
                score = scores[rankedPlayer];
                higherScores = 0;
                for (otherPlayer = 0; otherPlayer < 4; otherPlayer++) {
                    if (rankedPlayer != otherPlayer && score < scores[otherPlayer]) {
                        higherScores++;
                    }
                }
                *(s32*)(indicator + 0x244 + rankedPlayer * 4) = higherScores;
            }
        }
    }

    {
        u8* playerFields;
        s32 player;
        s32 otherPlayer;
        u8* effectFields;
        playerFields = indicator;
        for (player = 0; player < 4; player++) {
            if (*(s32*)(playerFields + 0x244) != *(s32*)(playerFields + 0x254)) {
                if (indicator[0x278] != 0 && !fn_8022AF5C()) {
                    for (otherPlayer = 0; otherPlayer < 4; otherPlayer++) {
                        effectFields = indicator + otherPlayer * 4;
                        active = (lbl_8053AAF8[0x82] & (u8)((u32)1 << otherPlayer)) != 0;
                        if (active) {
                            rankingMode = lbl_8053AAF8[0x7f];
                            if ((rankingMode == 1 && (lbl_8050EC80 + *(s32*)(lbl_8050EC80 + 0x10)*0xc8)[0x88] != 0) ||
                            (rankingMode == 0 && (lbl_8050EC80 + *(s32*)(lbl_8050EC80 + 0x10)*0xc8)[0x89] != 0)) {
                                if (fn_8023DE58(otherPlayer) < 8) {
                                    *(s32*)(effectFields + 0x27c) = 0xb4;
                                    *(s32*)(effectFields + 0x28c) = 1;
                                    if (*(s32*)(effectFields + 0x244) < *(s32*)(effectFields + 0x254)) {
                                        if (*(u32*)(effectFields + 0x234) != 0) {
                                            emitter = (u8*)*(u32*)(effectFields + 0x234);
                                            *(s32*)(emitter + 0xf4) |= 1;
                                            *(s32*)(emitter + 0x24) = 1;
                                            *(s32*)(effectFields + 0x234) = 0;
                                        }
                                        if (*(u32*)(effectFields + 0x234) == 0) {
                                            Vec effectPosition;
                                            f32 effectY;
                                            f32 z;
                                            z = GetPlayerPosition(otherPlayer)->z;
                                            effectY = GetPlayerPosition(otherPlayer)->y - lbl_80540D9C;
                                            effectPosition.x = GetPlayerPosition(otherPlayer)->x;
                                            effectPosition.y = effectY;
                                            effectPosition.z = z;
                                            *(s32*)(effectFields + 0x234) = SpawnParticleEffect(0, &effectPosition, 0x3a6, 0, 0, 0, 0, 1, lbl_80540D98);
                                        }
                                    } else if (*(s32*)(effectFields + 0x244) > *(s32*)(effectFields + 0x254)) {
                                        if (*(u32*)(effectFields + 0x234) != 0) {
                                            emitter = (u8*)*(u32*)(effectFields + 0x234);
                                            *(s32*)(emitter + 0xf4) |= 1;
                                            *(s32*)(emitter + 0x24) = 1;
                                            *(s32*)(effectFields + 0x234) = 0;
                                        }
                                        if (*(u32*)(effectFields + 0x234) == 0) {
                                            Vec effectPosition;
                                            f32 effectY;
                                            f32 z;
                                            z = GetPlayerPosition(otherPlayer)->z;
                                            effectY = GetPlayerPosition(otherPlayer)->y - lbl_80540D9C;
                                            effectPosition.x = GetPlayerPosition(otherPlayer)->x;
                                            effectPosition.y = effectY;
                                            effectPosition.z = z;
                                            *(s32*)(effectFields + 0x234) = SpawnParticleEffect(0, &effectPosition, 0x3a5, 0, 0, 0, 0, 1, lbl_80540D98);
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
                *(s32*)(playerFields + 0x254) = *(s32*)(playerFields + 0x244);
            }
            if (fn_8023BE0C(player)) {
                if (fn_8023DE58(player) < 8) {
                    if (fn_802D46D8(fn_802D6A9C(), player, 0xeb, 0) == 1) {
                        *(s32*)(playerFields + 0x27c) = 0x1e;
                        *(s32*)(playerFields + 0x28c) = 2;
                    }
                }
            }
            playerFields += 4;
        }

    }
    {
        for (player = 0; player < 4; player++) {
            playerFields = indicator + player*4;
            indicator[0x274 + player] = 0xff;
            if (fn_8022D75C(player)) {
                indicator[0x274 + player] = fn_8023BCD4(player);
            }
            if (*(s32*)(playerFields + 0x27c) != 0) {
                *(s32*)(playerFields + 0x27c) = *(s32*)(playerFields + 0x27c) - 1;
            } else {
                *(s32*)(playerFields + 0x28c) = 0;
            }
            if (*(s32*)(playerFields + 0x28c) == 1) {
                if (*(u32*)(playerFields + 0x234) != 0) {
                    f32 effectY;
                    f32 z;
                    f32 x;
                    z = GetPlayerPosition(player)->z;
                    effectY = GetPlayerPosition(player)->y - lbl_80540D9C;
                    x = GetPlayerPosition(player)->x;
                    (*(JPABaseEmitter**)(playerFields + 0x234))->setGlobalTranslation(x, effectY, z);
                    (*(JPABaseEmitter**)(playerFields + 0x234))->setScale(lbl_80540D98, lbl_80540D98);
                }
            } else {
                if (*(u32*)(playerFields + 0x234) != 0) {
                    emitter = (u8*)*(u32*)(playerFields + 0x234);
                    *(s32*)(emitter + 0xf4) |= 1;
                    *(s32*)(emitter + 0x24) = 1;
                    *(s32*)(playerFields + 0x234) = 0;
                }
            }
        }
    }
}

extern "C" void fn_802CADB0(u8* this_) {
    u8* p;
    s32 i;

    if (lbl_8053AAF8[0x7e] == 1 && !fn_802DEBF8() && !fn_802DEBA0() && !fn_802DE814()) {
        this_[0x278] = 1;
    } else {
        this_[0x278] = 0;
    }

    p = this_;
    for (i = 0; i < 4; i++) {
        *(s32*)(p + 0x234) = 0;
        *(s32*)(p + 0x244) = 0;
        *(s32*)(p + 0x254) = 0;
        this_[0x274 + i] = 0xff;
        if (lbl_8053AAF8[0x82] & (u8)(1 << i)) {
            *(s32*)(p + 0x264) = fn_80237774(i);
        } else {
            *(s32*)(p + 0x264) = 0;
        }
        p += 4;
    }

    *(s32*)(this_ + 0x27c) = 0;
    *(s32*)(this_ + 0x28c) = 0;
    *(s32*)(this_ + 0x280) = 0;
    *(s32*)(this_ + 0x290) = 0;
    *(s32*)(this_ + 0x284) = 0;
    *(s32*)(this_ + 0x294) = 0;
    *(s32*)(this_ + 0x288) = 0;
    *(s32*)(this_ + 0x298) = 0;
    this_[0x11f] = 1;
}

#pragma optimization_level 4
#pragma opt_propagation off
extern "C" Actor* fn_802CAEB0(Actor* self, s16 flag)
{
    if (self != 0) {
        *(void**)self = lbl_804A8F74;
        u8* p = (u8*)self;
        for (s32 i = 0; i < 2; i++, p += 8) {
            JPABaseEmitter* emitter = *(JPABaseEmitter**)(p + 0x234);
            if (emitter) {
                emitter->becomeInvalidEmitter();
                *(JPABaseEmitter**)(p + 0x234) = 0;
            }
            emitter = *(JPABaseEmitter**)(p + 0x238);
            if (emitter) {
                emitter->becomeInvalidEmitter();
                *(JPABaseEmitter**)(p + 0x238) = 0;
            }
        }
        __dt__5ActorFv(self, 0);
        if (flag > 0) __dl__FPv(self);
    }
    return self;
}
#pragma opt_propagation reset
#pragma optimization_level reset


