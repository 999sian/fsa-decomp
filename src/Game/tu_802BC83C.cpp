#include "Game/RegionalOffsets.h"
#include "types.h"
#define GAME_ACTOR_USE_SDK_VEC
#include "JSystem/JGeometry/Vec.h"
#include "Game/Actor.h"

extern void* gGameContext;
extern "C" u8 fn_801EE3C0(s32 id);
extern "C" u8 fn_802D7384(void* mgr, u32 v);
extern "C" u16 getMapTileId(void* a, s32 b);
extern "C" s32 SpawnParticleEffect(u32 id, void* p, f32 f, u32 a, u32 b, u32 c, u32 d, u32 e, u32 g);
extern "C" f32 lbl_8046D3B0[];
extern "C" f32 lbl_8046D3F0[];
extern "C" const f32 lbl_80540BB8;
extern "C" void* lbl_8053AC98;
extern "C" void* gGraphicsMgr;
extern "C" const f32 lbl_80540BBC;
extern "C" const f32 lbl_80540BC0;
extern "C" const f32 lbl_80540BC4;
extern "C" f32 lbl_80540BC8;
extern "C" const f32 lbl_80540BCC;
extern "C" f32 lbl_8046D3B0[];
extern "C" f32 lbl_8046D3F0[];
extern "C" u8 Actor_HitOverlappingPlayers(void* p, s32 a, s32 b, s32 c);
extern "C" void fn_801F2B20(void* p, s32 a);
extern "C" void Actor_PlaySound(void* p, u32 a, s32 b);
extern "C" void fn_802A20F0(void* a, void* b, s32 c, s32 d, u32 e, s32 f);
extern "C" void fn_802A381C(void* a, void* b, s32 c, s32 d);
extern "C" void Map_SetTileAndSetFlagAtPosition(void* a, void* b, s32 c, s32 d, s32 e);
extern "C" void Camera_AddFocusPoint(void* a, void* b);
extern "C" void* GetActorPool(void);
extern "C" void* Actor_CreateByID(void* mgr, u32 id, s32 room, void* pos, u32 flags, s32 a, s32 b);


extern "C" void* GetAreaManager();
extern "C" void fn_802D73CC(void*, u32, s32);
extern "C" void ReleaseEmitter(void*);
extern "C" char lbl_804A8A50[];
extern "C" void __dt__5ActorFv(Actor*, s32);
extern "C" void fn_802BC83C(u8* p) {
    struct VObj {
        virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0C();
        virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C();
        virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C();
        virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3C();
        virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4C();
    };
    ((VObj*)p)->v4C();
    *(u8*)(p + 0x11c) = 0;
    fn_802D73CC(GetAreaManager(), *(u32*)(p + 0x26c), 0);
}

extern "C" void fn_802BC88C(u8* p) {
    u8* e = *(u8**)(p + 0x230);
    if (e) {
        *(u32*)(e + 0xf4) |= 1;
        *(s32*)(e + 0x24) = 1;
        *(u8**)(p + 0x230) = 0;
    }
    e = *(u8**)(p + 0x234);
    if (e) {
        *(u32*)(e + 0xf4) |= 1;
        *(s32*)(e + 0x24) = 1;
        *(u8**)(p + 0x234) = 0;
    }
    e = *(u8**)(p + 0x238);
    if (e) {
        *(u32*)(e + 0xf4) |= 1;
        *(s32*)(e + 0x24) = 1;
        *(u8**)(p + 0x238) = 0;
    }
    e = *(u8**)(p + 0x23c);
    if (e) {
        *(u32*)(e + 0xf4) |= 1;
        *(s32*)(e + 0x24) = 1;
        *(u8**)(p + 0x23c) = 0;
    }
}

extern "C" void Actor_SyncSpriteToGba(void*, s32, void*, s32, s32, s32, s32, s32, s32, s32);
extern "C" void Actor_DrawSprite(void*, char*, s32, s32, s32, f32, f32);
extern "C" char lbl_8046D430[];
extern "C" const f32 lbl_80540BB8;
extern "C" void fn_802BC930(u8* p) {
    if (*(s32*)(p + 0x240) != 6) {
        s32 n = *(s32*)(p + 0x4);
        if (n >= 8) {
            Actor_SyncSpriteToGba(*(void**)(p + 0x198), n, p + 0xc, (*(s32*)(p + 0x280) >> 1) + 0x109, 0, 2, -1, 0, 0, 0);
        }
    } else {
        Actor_DrawSprite(p, lbl_8046D430, 0x18e, 0, 0, lbl_80540BB8, lbl_80540BB8);
        Actor_SyncSpriteToGba(*(void**)(p + 0x198), *(s32*)(p + 0x4), p + 0xc, 0x18e, 0, 2, -1, 0, 0, 0);
    }
}

extern "C" void fn_802BC9F8(u8* p) {
    JGeometry::TVec3<f32> pos(*(JGeometry::TVec3<f32>*)(p+0xc));
    f32 tmpA[3];
    JGeometry::TVec3<f32> tmpB;
    s32 room,k;
    u32 packed;
    u32* s;
    u32 bits;
    s32 hit=*(s32*)(p+0x114);
    if(*(u8*)((u8*)gGameContext+0x7f)==1) hit=0;
    if(*(s32*)(p+0x250)!=4) {
        if(!Actor_HitOverlappingPlayers(p,hit,-1,7)) fn_801F2B20(p,5);
    } else fn_801F2B20(p,5);
    switch(*(u32*)(p+0x240)) {
    case 0:
        *(s32*)(p+0x240)=1;
        *(u16*)(p+0x29c)=getMapTileId(p+0xc,*(s32*)(p+4));
        if(fn_801EE3C0(*(u16*)(p+0x29c))==1) {
            Actor_PlaySound(p,0x3002f,0);
            fn_802A20F0(lbl_8053AC98,p+0xc,*(s32*)(p+0x258),*(s32*)(p+4),0x10000,1);
        } else if(*(u16*)(p+0x29c)==0x3eb) {
            fn_802A381C(lbl_8053AC98,p+0xc,*(s32*)(p+4),0xf);
            Actor_PlaySound(p,0x30061,0);
            SpawnParticleEffect(*(s32*)(p+4),p+0xc,lbl_80540BB8,0x254,0,0,0,0,1);
            SpawnParticleEffect(*(s32*)(p+4),p+0xc,lbl_80540BB8,0x255,0,0,0,0,1);
            tmpB.set(*(f32*)(p+0xc),*(f32*)(p+0x10)-lbl_80540BBC,lbl_80540BC0);
            if(getMapTileId(&tmpB,*(s32*)(p+4))==0x3eb) {
                *(JGeometry::TVec3<f32>*)(p+0x284)=*(JGeometry::TVec3<f32>*)(p+0xc);
                *(f32*)(p+0x10)-=lbl_80540BBC;
                *(s32*)(p+0x240)=5;
            } else Map_SetTileAndSetFlagAtPosition(lbl_8053AC98,p+0xc,0,*(s32*)(p+4),0x3e0);
        } else if(*(u16*)(p+0x29c)==0x33) {
            Actor_PlaySound(p,0x30061,0);
            Map_SetTileAndSetFlagAtPosition(lbl_8053AC98,p+0xc,0,*(s32*)(p+4),0xad);
            SpawnParticleEffect(*(s32*)(p+4),p+0xc,lbl_80540BB8,0x254,0,0,0,0,1);
            SpawnParticleEffect(*(s32*)(p+4),p+0xc,lbl_80540BB8,0x255,0,0,0,0,1);
        } else if(*(u16*)(p+0x29c)==0x34) {
            Actor_PlaySound(p,0x30061,0);
            Map_SetTileAndSetFlagAtPosition(lbl_8053AC98,p+0xc,0,*(s32*)(p+4),0x251);
            SpawnParticleEffect(*(s32*)(p+4),p+0xc,lbl_80540BB8,0x254,0,0,0,0,1);
            SpawnParticleEffect(*(s32*)(p+4),p+0xc,lbl_80540BB8,0x255,0,0,0,0,1);
        }
        s=(u32*)((u8*)gGameContext+GAME_RNG_SEED);
        *s=*s*0x19660d+0x3c6ef35f;
        bits=(*s>>9)|0x3f800000;
        *(u32*)(p+0x27c)=(s32)(lbl_80540BC4*(*(f32*)&bits-lbl_80540BB8))&7;
        *(s32*)(p+0x298)=8;
        break;
    case 1:
        if (*(s32*)(p + 0x298) != 0) {
            *(s32*)(p + 0x298) = *(s32*)(p + 0x298) - 1;
        }
        Actor_PlaySound(p, 0x3002f, 0);
        *(s32*)(p + 0x254) = *(s32*)(p + 0x254) - 1;
        if (*(s32*)(p + 0x254) <= 0x14 && !(*(s32*)(p + 0x254) & 1) && *(u8*)(p + 0x278) < 8) {
            k = *(s32*)(p + 0x27c);
            tmpA[0] = *(f32*)(p + 0xc) + lbl_8046D3B0[k];
            tmpA[1] = *(f32*)(p + 0x10) + lbl_8046D3F0[k];
            tmpA[2] = *(f32*)(p + 0x14);
            *(s32*)(p + 0x27c) = k + 1;
            *(u8*)(p + 0x278) = *(u8*)(p + 0x278) + 1;
            if (fn_801EE3C0(getMapTileId(tmpA, *(s32*)(p+4))) == 1 && *(s32*)(p + 0x250) != 5 && *(s32*)(p + 0x250) != 6) {
                *(s32*)(p + 0x270) = (s32)(tmpA[0] - *(f32*)(p + 0x25c));
                *(s32*)(p + 0x274) = (s32)(tmpA[1] - *(f32*)(p + 0x260));
                if (*(s32*)(p + 0x270) < 0) {
                    *(s32*)(p + 0x270) = 0;
                } else if (*(s32*)(p + 0x270) >= 0x200) {
                    *(s32*)(p + 0x270) = 0x1ff;
                }
                if (*(s32*)(p + 0x274) < 0) {
                    *(s32*)(p + 0x274) = 0;
                } else if (*(s32*)(p + 0x274) >= 0x200) {
                    *(s32*)(p + 0x274) = 0x1ff;
                }
                void* map=GetAreaManager();
                packed = ((*(u32*)(p + 0x274) & 0x100) << 1) | (*(u32*)(p + 0x270) & 0x100) | (*(u32*)(p + 0x274) & 0xf0) | ((*(u32*)(p + 0x270) >> 4) & 0xf);
                if (!fn_802D7384(map, packed)) {
                    s32 spawn=*(s32*)(p+0x258);
                    if (spawn == -1) {
                        Actor_CreateByID(GetActorPool(), 0x424c5a45, *(s32*)(p+4), tmpA, (*(u32*)(p + 0x98) << 4) | 0xf, -1, -1);
                    } else {
                        Actor_CreateByID(GetActorPool(), 0x424c5a45, *(s32*)(p+4), tmpA, spawn | (*(u32*)(p + 0x98) << 4), -1, *(u32*)(p + 0x110));
                    }
                }
            }
            if (*(u8*)(p + 0x278) == 8) {
                *(s32*)(p + 0x240) = 2;
            }
        }
        break;

    case 2:
        *(s32*)(p+0x254)-=1;
        if(*(s32*)(p+0x254)==0) ((Actor*)p)->v07();
        break;
    case 3:
        *(s32*)(p+0x280)+=1;
        if(*(s32*)(p+0x280)>=32) {
            if(fn_801EE3C0(*(u16*)(p+0x29c))==1)
                fn_802A20F0(lbl_8053AC98,p+0xc,*(s32*)(p+0x258),*(s32*)(p+4),0x10000,1);
            ((Actor*)p)->v07();
        }
        break;
    case 4: break;
    case 5:
        *(s32*)(p+0x254)-=1;
        if(*(s32*)(p+0x254)==0) {
            fn_802A381C(lbl_8053AC98,p+0xc,*(s32*)(p+4),0x3e0);
            *(s32*)(p+0x240)=6;
        }
        break;
    case 6: {
        f32 step=lbl_80540BC8;
        for(;;) {
            *(f32*)(p+0x10)+=step;
            if(*(f32*)(p+0x10)!=*(f32*)(p+0x288)) continue;
            fn_802A381C(lbl_8053AC98,p+0xc,*(s32*)(p+4),0x3eb);
            room=*(s32*)(p+4);
            if(room>=8) Actor_CreateByID(GetActorPool(),0x4b4d5249,room,p+0xc,0,-1,-1);
            *(f32*)(p+0x288)-=lbl_80540BBC;
            *(f32*)(p+0x10)-=lbl_80540BCC;
            if(getMapTileId(p+0xc,*(s32*)(p+4))!=0x3eb) {
                *(f32*)(p+0x10)+=lbl_80540BBC;
                Map_SetTileAndSetFlagAtPosition(lbl_8053AC98,p+0xc,0,*(s32*)(p+4),0x3e0);
                ((Actor*)p)->v07();
                break;
            }
            fn_802A381C(lbl_8053AC98,p+0xc,*(s32*)(p+4),0x3e0);
        }
        break;
    }
    case 7:
        *(s32*)(p+0x254)-=1;
        if(*(s32*)(p+0x254)==0) ((Actor*)p)->v07();
        break;
    }
    if(*(s32*)(p+0x250)!=3) Camera_AddFocusPoint(*(void**)((u8*)gGraphicsMgr+0x24),p+0xc);
}

extern "C" Actor* fn_802BD1A8(Actor* a, s16 n) {
    if (a) {
        u8* p = (u8*)a;
        *(void**)p = lbl_804A8A50;
        if (*(void**)(p + 0x230)) ReleaseEmitter(*(void**)(p + 0x230));
        if (*(void**)(p + 0x234)) ReleaseEmitter(*(void**)(p + 0x234));
        if (*(void**)(p + 0x238)) ReleaseEmitter(*(void**)(p + 0x238));
        if (*(void**)(p + 0x23c)) ReleaseEmitter(*(void**)(p + 0x23c));
        fn_802D73CC(GetAreaManager(), *(u32*)(p + 0x26c), 0);
        __dt__5ActorFv(a, 0);
        if (n > 0) operator delete(a);
    }
    return a;
}

extern "C" u8 fn_801EE3C0(s32 id);
extern "C" u8 fn_802D7384(void* mgr, u32 v);
extern "C" u16 getMapTileId(void* a, s32 b);
extern "C" s32 SpawnParticleEffect(u32 id, void* p, f32 f, u32 a, u32 b, u32 c, u32 d, u32 e, u32 g);
extern void* gGameContext;
// Initialize the actor's spawn settings, stage cell, collision bounds, and particles.
extern "C" void fn_802BD25C(Actor* actor) {
    struct BoundsWords {
        u32 words[4];
    };
    s32 room;
    u8* stage;
    BoundsWords* roomBounds;

    *(u32*)((u8*)actor + 0x250) = (actor->field_90 >> 6) & 0xf;
    actor->field_98 = (actor->field_90 >> 4) & 3;
    *(s32*)((u8*)actor + 0x258) = actor->field_90 & 0xf;
    if (*(s32*)((u8*)actor + 0x258) == 0xf) {
        *(s32*)((u8*)actor + 0x258) = -1;
    }
    *(u8*)((u8*)actor + 0x290) = 0;
    *(s32*)((u8*)actor + 0x294) = 0;
    *(s32*)((u8*)actor + 0x27c) = 0;
    *(void**)((u8*)actor + 0x230) = 0;
    *(void**)((u8*)actor + 0x234) = 0;
    *(void**)((u8*)actor + 0x238) = 0;
    *(void**)((u8*)actor + 0x23c) = 0;

    room = (s32)actor->mRoom;
    stage = (u8*)GetAreaManager();
    roomBounds = (BoundsWords*)(room < 8 ? stage + 0xcc : stage + 0xdc);
    *(BoundsWords*)((u8*)actor + 0x25c) = *roomBounds;

    *(s32*)((u8*)actor + 0x270) = (s32)(actor->mPos.x - *(f32*)((u8*)actor + 0x25c));
    *(s32*)((u8*)actor + 0x274) = (s32)(actor->mPos.y - *(f32*)((u8*)actor + 0x260));
    if (*(s32*)((u8*)actor + 0x270) < 0) {
        *(s32*)((u8*)actor + 0x270) = 0;
    } else if (*(s32*)((u8*)actor + 0x270) >= 0x200) {
        *(s32*)((u8*)actor + 0x270) = 0x1ff;
    }
    if (*(s32*)((u8*)actor + 0x274) < 0) {
        *(s32*)((u8*)actor + 0x274) = 0;
    } else if (*(s32*)((u8*)actor + 0x274) >= 0x200) {
        *(s32*)((u8*)actor + 0x274) = 0x1ff;
    }
    *(u32*)((u8*)actor + 0x26c) = ((*(u32*)((u8*)actor + 0x274) & 0x100) << 1) | (*(u32*)((u8*)actor + 0x270) & 0x100) | (*(u32*)((u8*)actor + 0x274) & 0xf0) | ((*(u32*)((u8*)actor + 0x270) >> 4) & 0xf);

    if (*(s32*)((u8*)actor + 0x250) != 0 || (*(s32*)((u8*)actor + 0x250) == 0 && !fn_802D7384(GetAreaManager(), *(u32*)((u8*)actor + 0x26c)))) {
        actor->field_60 = -6.0f;
        actor->field_64 = -6.0f;
        actor->field_68 = 6.0f;
        actor->field_6C = 6.0f;
        actor->field_7C.y = -8.0f;
        actor->field_7C.z = -8.0f;
        actor->field_88 = 8.0f;
        actor->field_8C = 8.0f;
        *(u16*)((u8*)actor + 0x29c) = getMapTileId(&actor->mPos, (s32)actor->mRoom);

        if ((s32)actor->mRoom < 8) {
            *(s32*)((u8*)actor + 0x240) = 0;
            if (*(s32*)((u8*)actor + 0x250) == 3) {
                *(s32*)((u8*)actor + 0x230) = SpawnParticleEffect(actor->mRoom, &actor->mPos, 1.0f, 0x19f, 0, 0, 0, 0, 1);
                *(s32*)((u8*)actor + 0x234) = SpawnParticleEffect(actor->mRoom, &actor->mPos, 1.0f, 0x1a0, 0, 0, 0, 0, 1);
                *(s32*)((u8*)actor + 0x238) = SpawnParticleEffect(actor->mRoom, &actor->mPos, 1.0f, 0x1a1, 0, 0, 0, 0, 1);
                SpawnParticleEffect(actor->mRoom, &actor->mPos, 1.5f, 0x54d, 1, 0, 0, 0, 1);
            } else if (*(s32*)((u8*)actor + 0x250) != 6) {
                SpawnParticleEffect(actor->mRoom, &actor->mPos, 1.0f, 0x349, 0, 0, 0, 0, 1);
                SpawnParticleEffect(actor->mRoom, &actor->mPos, 1.0f, 0x34a, 0, 0, 0, 0, 1);
                SpawnParticleEffect(actor->mRoom, &actor->mPos, 1.0f, 0x34b, 0, 0, 0, 0, 1);
                SpawnParticleEffect(actor->mRoom, &actor->mPos, 1.0f, 0x54d, 1, 0, 0, 0, 1);
                *(u8*)((u8*)actor + 0x290) = 1;
                *(s32*)((u8*)actor + 0x294) = 10;
            }

            if ((actor->field_90 >> 12 & 0xf) == 0) {
                *(s32*)((u8*)actor + 0x254) = 0x1e;
            } else {
                *(u32*)((u8*)actor + 0x254) = (actor->field_90 >> 12 & 0xf) << 1;
                if (*(s32*)((u8*)actor + 0x254) < 0x15) {
                    u32* randomState = (u32*)((u8*)gGameContext + GAME_RNG_SEED);
                    u32 randomFloatBits;
                    *randomState = *randomState * 0x19660du + 0x3c6ef35fu;
                    randomFloatBits = (*randomState >> 9) | 0x3f800000u;
                    *(u32*)((u8*)actor + 0x27c) = (s32)(1000.88f * (*(f32*)&randomFloatBits - 1.0f)) & 7;
                }
            }

            *(u8*)((u8*)actor + 0x278) = 0;
            room = (s32)actor->mRoom;
            stage = (u8*)GetAreaManager();
            if (stage[room + 0x131df] == 0 && fn_801EE3C0(*(u16*)((u8*)actor + 0x29c)) == 1) {
                fn_802D73CC(GetAreaManager(), *(u32*)((u8*)actor + 0x26c), 1);
            }
        } else {
            *(s32*)((u8*)actor + 0x240) = 3;
            *(s32*)((u8*)actor + 0x280) = 0;
        }
    } else {
        actor->field_11C = 0;
    }
}

#include "Game/SinitPoolChain.h"
