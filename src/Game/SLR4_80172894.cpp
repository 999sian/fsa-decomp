#include "Game/RegionalOffsets.h"
#include "types.h"
#include "Game/SinitPoolChain.h"
#define GAME_ACTOR_USE_SDK_VEC
#include "Game/Actor.h"
#include "Game/ItemBase.h"
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JGeometry/Box.h"

struct Box4 {
    f32 a, b, c, d;
};

struct Vec3f {
    f32 x, y, z;
};

// Actor::field_90 once fn_80174B44 has taken the rest of the spawn parameter out of it. 0-5 come in pairs;
// a soldier of type 2 or 3 becomes 4 or 5 when it's hurt.
enum Slr4Type {
    SLR4_TYPE_PATROL = 2,
    SLR4_TYPE_PATROL_2 = 3,
    SLR4_TYPE_CHASE = 4,
    SLR4_TYPE_CHASE_2 = 5,
    SLR4_TYPE_6 = 6,       // drops a 'HART' when it dies
    SLR4_TYPE_PART = 7,    // a soldier's separate hit area, on the TV
    SLR4_TYPE_PART_GBA = 8 // the same for a soldier on a GBA screen
};

// Slr4Actor::mState, as far as it's understood.
enum Slr4State {
    SLR4_STATE_WAIT = 0,
    SLR4_STATE_WALK = 1,
    SLR4_STATE_CHASE = 2,
    SLR4_STATE_ATTACK_START = 5,
    SLR4_STATE_ATTACK = 6,
    SLR4_STATE_ATTACK_END = 7,
    SLR4_STATE_DYING = 9,
    SLR4_STATE_PART = 10
};

// Actor 'SLR4': a soldier. Each one creates a second 'SLR4' (SLR4_TYPE_PART) as a hit area in front of it.
struct Slr4Actor : public Actor {
    /* 0x230 */ s32 mState;         // Slr4State
    /* 0x234 */ u8 mPalette;
    /* 0x236 */ s16 mAttackAngle;
    /* 0x238 */ s32 mPartner;       // handle: the soldier's part, or the part's soldier; -1: none
    /* 0x23C */ s32 mVariant;       // 0: ordinary, 1: drawn larger and with its own health on a GBA screen
    // Counted down to 0 every frame.
    /* 0x240 */ s32 mAnimTimer;
    /* 0x244 */ s32 mTurnTimer;
    /* 0x248 */ s32 mStateTimer;
    /* 0x24C */ s32 mAimTimer;
    /* 0x250 */ s32 mAttackDelay;
    /* 0x254 */ s32 timer254;
    /* 0x258 */ s32 mStunTimer;
    /* 0x25C */ s32 timer25C;
    /* 0x260 */ s32 timer260;
    /* 0x264 */ s32 mAnimStep;
    /* 0x268 */ s32 field_268;
    /* 0x26C */ s32 field_26C;
    /* 0x270 */ s32 field_270;
    /* 0x274 */ s32 field_274;
    /* 0x278 */ s32 field_278;
    /* 0x27C */ s32 field_27C;
    /* 0x280 */ s32 mSprite;
    /* 0x284 */ s32 mOwnHealth;     // used instead of Actor's health by variant 1 on a GBA screen
    /* 0x288 */ s32 mWalkMode;      // 0: towards the player, 1: away
    /* 0x28C */ s32 field_28C;
    /* 0x290 */ s32 field_290;
    /* 0x294 */ s32 mApproachTime;  // frames, 0: random
    /* 0x298 */ s32 mRetreatTime;   // frames, 0: random
    /* 0x29C */ s32 mAnim;
    /* 0x2A0 */ s32 mPrevAnim;
    /* 0x2A4 */ u8 mAnimDone;
    /* 0x2A5 */ u8 field_2A5;
    /* 0x2A8 */ Vec mTargetVel;
    /* 0x2B4 */ Vec mStartPos;
    /* 0x2C0 */ s32 mHelpers[4];    // handles of actors that die with it, -1: none
};

extern "C" u8 Actor_HitOverlappingPlayers(void* this_, s32 a, s32 b, s32 c);
extern f32 Slr4_DirOffsets[];
extern Box4 Slr4_HitBoxes[];
extern const f32 lbl_8053DAC0;
extern const f32 lbl_8053DAC8;
extern "C" s32 Actor_FindOverlappingPlayer(void* this_, s32 a, s32 b, s32 c, s32 d);
extern "C" void fn_801EF510(void* this_);
extern "C" u8 fn_80235448(void);
extern "C" u8 fn_80237948(s32 idx, f32* pos);
extern "C" void PlayPlayerSoundByIndex(s32 idx, s32 id);
extern "C" s32 SpawnParticleEffect(u32 id, void* pos, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, f32 g);
extern "C" void* GetAreaManager(void);
extern Box4 lbl_804A0A58[];
extern const f32 lbl_8053DB48;

extern "C" void* GetActorPool(void);
extern "C" s32 Actor_CreateByID(void* base, u32 fourCC, u32 owner, void* posPtr, s32 a, s32 b, s32 c);
extern "C" void* ActorPool_GetByHandle(void* base, s32 id);
static inline void slr4PlayEffect(void* actor, s32 effect) {
    char* p = (char*)actor;
    SpawnParticleEffect(*(u32*)(p + 4), p + 0xc, effect, 0, 1, 0, 0, 1, lbl_8053DAC0);
}
static inline void* slr4FindActor(s32 id) {
    return ActorPool_GetByHandle(GetActorPool(), id);
}
extern "C" s32 GetPlayerRoom(s32 a);
extern u8 gGameSharedState[];
extern const f32 lbl_8053DB4C;
extern const f32 lbl_8053DB00;
extern const f32 lbl_8053DB04;
extern const f32 lbl_8053DB20;
extern const f32 lbl_8053DB24;
extern const f32 lbl_8053DB28;
extern const f32 lbl_8053DB2C;
extern const f32 lbl_8053DB30;
extern const f32 lbl_8053DB34;
extern const f32 lbl_8053DB38;
extern const f32 lbl_8053DB3C;
extern const f32 lbl_8053DB40;
extern const f32 lbl_8053DB44;
extern const f32 lbl_8053DACC;
extern const f32 lbl_8053DAD0;
extern s32 lbl_804A0AF8[];
extern u8 lbl_80539F78[8];
extern "C" u8 fn_802DE814(void);
extern "C" void fn_801746DC(void* this_);
extern u8 lbl_8053AB60;
extern const f32 lbl_8053DAB8;
extern const f32 lbl_8053DABC;
extern const f32 lbl_8053DAC0;
extern char lbl_80466808[];
extern "C" void Slr4_DrawScaled(void* this_);
extern "C" void Actor_DrawSobSprite(void* this_, char* name, s32 id, DrawRec* rec, s32 a, s32 b, s32 c, f32 s0, f32 s1);
extern "C" void Actor_DrawSpriteShadow(void* a, void* b, f32* v, DrawRec* rec);
extern "C" void Actor_SyncSpriteToGba(void*, s32, void*, s32, s32, s32, s32, s32, s32, s32);
struct PukuResMgr {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void* get(u32 type, const char* name);
};
struct PukuGameRes {
    u8 pad[GAME_UI_ARCHIVE];
    PukuResMgr* res;
};
extern "C" void Map_DrawSpriteFrame(void* layer, void* pos, void* res, s32 id, f32 sx, f32 sy, DrawRec* rec);
extern void* gGameContext;
extern u8* gGraphicsMgr;
extern const f32 lbl_8053DAB8;
extern const f32 lbl_8053DABC;
extern const f32 lbl_8053DAC0;
extern char lbl_80466808[];
extern "C" void v07__5ActorFv(void* this_);
extern "C" void fn_80172894(void* this_) {
    char* p = (char*)this_;
    if ((s32)(*(u32*)(p + 0x90) & 0xff) == 6) {
        *(s32*)(p + 0x18c) = 0;
        Actor_CreateByID(GetActorPool(), 0x48415254, *(u32*)(p + 0x4), p + 0xc, 0, -1, -1);
    }
    v07__5ActorFv(this_);
}

// Draws the SLR4 actor's sprite: variants 7/8 use Slr4_DrawScaled; on a GBA room
// the sprite is drawn offset by the area's GBA view origin (with an identity
// matrix in mode 1) and synced to the GBA, otherwise it is drawn on the TV.
extern "C" void Slr4_Draw(void* this_) {
    register char* self = (char*)this_;
    DrawRec rec;
    f32 mtx[3][4];

    mtx[0][3] = 0.0f;
    mtx[1][3] = 0.0f;
    mtx[2][3] = 0.0f;
    if (lbl_8053AB60 != 1) {
        s32 variant = *(u32*)(self + 0x90) & 0xff;
        if (variant == 7 || variant == 8) {
            Slr4_DrawScaled(this_);
        } else {
            BOOL useMtx = 0;
            rec.ids[1] = *(u8*)(self + 0x234);
            if (*(s32*)(self + 0x230) == 6 && *(s32*)(self + 0x264) >= 3) {
                rec.w30 = 0x11;
            }
            if (*(s32*)(self + 0x4) >= 8) {
                if (*(s32*)(self + 0x23c) == 1) {
                    useMtx = 1;
                    mtx[0][0] = lbl_8053DABC;
                    mtx[0][1] = lbl_8053DAB8;
                    mtx[0][2] = lbl_8053DAB8;
                    mtx[1][0] = lbl_8053DAB8;
                    mtx[1][1] = lbl_8053DABC;
                    mtx[1][2] = lbl_8053DAB8;
                    mtx[2][0] = lbl_8053DAB8;
                    mtx[2][1] = lbl_8053DAB8;
                    mtx[2][2] = lbl_8053DABC;
                    rec.w18 = mtx;
                }
                Box4 view = *(Box4*)((char*)GetAreaManager() + 0xcc);
                Vec3f pos;
                    pos.x = *(f32*)(self + 0xc);
                    pos.y = *(f32*)(self + 0x10);
                    pos.z = *(f32*)(self + 0x14);
                    pos.x += view.a;
                    pos.y += view.b;
                if ((s32)(*(u32*)(self + 0x90) & 0xff) != 6) {
                    Actor_DrawSpriteShadow(lbl_80466808, (void*)(*(s32*)(self + 0x280) + 0x226), (f32*)&pos, &rec);
                }
                Actor_SyncSpriteToGba(*(void**)(self + 0x198), *(s32*)(self + 0x4), self + 0xc, *(s32*)(self + 0x280) + 0x318, (bool)useMtx, 2, -1, 0, 0, 0);
            } else {
                Actor_DrawSobSprite(this_, lbl_80466808, *(s32*)(self + 0x280) + 0x226, &rec, 7, 0, 0, lbl_8053DAC0, lbl_8053DAC0);
            }
        }
    }
}

extern "C" void Slr4_DrawScaled(void* this_) {
    register char* p = (char*)this_;
    DrawRec rec;
    f32 mtx[3][4];
    mtx[0][3] = 0.0f;
    mtx[1][3] = 0.0f;
    mtx[2][3] = 0.0f;
    if (*(u32*)(p + 0x90) != 7) {
        mtx[0][0] = 2.0f;
        mtx[0][1] = 0.0f;
        mtx[0][2] = 0.0f;
        mtx[1][0] = 0.0f;
        mtx[1][1] = 2.0f;
        mtx[1][2] = 0.0f;
        mtx[2][0] = 0.0f;
        mtx[2][1] = 0.0f;
        mtx[2][2] = 2.0f;
        if (*(s32*)(p + 0x23c) == 0) {
            mtx[0][0] = 1.0f;
            mtx[0][1] = 0.0f;
            mtx[0][2] = 0.0f;
            mtx[1][0] = 0.0f;
            mtx[1][1] = 1.0f;
            mtx[1][2] = 0.0f;
            mtx[2][0] = 0.0f;
            mtx[2][1] = 0.0f;
            mtx[2][2] = 1.0f;
        }
        rec.w18 = mtx;
        register u32 id = *(s32*)(p + 0x280) + 0x3fd;
        if (*(s32*)(p + 4) < 8) {
            void* res = ((PukuGameRes*)gGameContext)->res->get('SOB ', lbl_80466808);
            Map_DrawSpriteFrame(*(void**)((char*)gGraphicsMgr + 0x20), p + 0xc, res, id, 1.0f, 1.0f, &rec);
        }
    }
}

extern "C" void Camera_AddFocusPoint(void* a, void* b);
extern "C" void fn_8043E7CC(void* a, ...);
extern "C" void fn_801752D8(void* this_);
extern "C" void fn_80175024(void* this_);
extern "C" s32 fn_801F3D94(void* this_, s32 a);
extern "C" void Actor_ResolveTerrainCollision(void* this_, s32 a, s32 b);
extern "C" void Slr4_UpdateTriggerHit(void* this_);
extern void* gHud;
extern "C" JGeometry::TVec3f* GetPlayerPosition(s32);
extern "C" s32 ClassifyBamAngleToQuadrant(u16);
extern "C" void ApproachClamped(void*,f32,f32,f32);
extern "C" void Actor_FindNearestPlayer(void*,s32,void*,void*,void*,s32,s32,s32);
extern "C" u8 fn_801F2FAC(void*);
extern "C" u8 fn_801F2DB4(void*,u32,u32,s32);
extern "C" void Actor_PlaySound(void*,u32,s32);
extern "C" void Sound_StartBgm(void*,u32,s32,s32);
extern void* gSoundMgr;
extern const f32 lbl_8053DAC4,lbl_8053DAD4,lbl_8053DAD8,lbl_8053DADC,lbl_8053DAE0,lbl_8053DAE4,lbl_8053DAE8,lbl_8053DAEC,lbl_8053DAF0,lbl_8053DAF4,lbl_8053DAF8,lbl_8053DAFC,lbl_8053DB08,lbl_8053DB0C;
extern s32 lbl_804A0920[];
static inline f32 slr4Random() {
    char* rng=(char*)gGameContext;
    *(u32*)(rng+GAME_RNG_SEED)=*(u32*)(rng+GAME_RNG_SEED)*0x19660d+0x3c6ef35f;
    u32 bits=(*(u32*)(rng+GAME_RNG_SEED)>>9)|0x3f800000;
    return *(f32*)&bits-1.0f;
}

f32 lbl_804A08C0[4][2] = {{-20.0f,-44.0f},{20.0f,-46.0f},{4.0f,-42.0f},{-8.0f,-10.0f}};
static s32 slr4Idle[20] = {0,1,0,2,3,4,3,5,6,7,6,8,9,10,9,11,6,9,3,0};
static s32 slr4Waits[4] = {8,12,8,12};
static s32 slr4Attack[40] = {12,13,14,13,12,15,16,15,17,18,19,18,17,20,21,20,22,23,24,23,22,25,26,25,27,28,29,28,27,30,31,30,15,5,5,3,15,5,5,3};
static s32 slr4Anim[24] = {33,32,33,34,35,36,38,37,38,39,40,41,43,42,43,44,45,46,49,47,48,49,50,51};
static s32 slr4Times[6] = {3,30,2,2,2,5};
extern "C" void fn_80172DC4(void* this_) {
    s32 player;
    s32 i;
    char* p=(char*)this_;
    u16 angle=0;
    s32 direction=0;
    f32 distance=0.0f;
    JGeometry::TVec3f pos;
    if(lbl_8053AB60==1) { (*(f32*)(p+0xc))=(*(f32*)(p+0x2b4)); (*(f32*)(p+0x10))=(*(f32*)(p+0x2b8)); (*(f32*)(p+0x14))=(*(f32*)(p+0x2bc)); return; }
    Camera_AddFocusPoint(*(void**)(gGraphicsMgr+0x24),p+0xc);
    JGeometry::TVec3f save((*(JGeometry::TVec3f*)(p+0xc)));
    ((void(*)(void*,JGeometry::TVec3f))fn_8043E7CC)(gHud,(*(JGeometry::TVec3f*)(p+0xc)));
    if((s32)((*(u32*)(p+0x90))&0xff)==7 || (s32)((*(u32*)(p+0x90))&0xff)==8) { Slr4_UpdateTriggerHit(p);return; }
    if((*(s32*)(p+0x230))!=8 && (*(s32*)(p+0x230))!=9) fn_801752D8(p);
    fn_80175024(p);
    if(fn_801F3D94(p,1)) {
        Actor_ResolveTerrainCollision(p,0,0);
        if((*(s32*)(p+0x23c))==0) { (*(s32*)(p+0x250))=20;return; }
        (*(s32*)(p+0x254))=1;(*(s32*)(p+0x250))=60;
    }
    if((*(s32*)(p+0x230))!=8 && (*(s32*)(p+0x230))!=9 && (*(s32*)(p+0xd8))==0) {
        for(i=0;i<4;i++) {
            player=Actor_FindOverlappingPlayer(p,0,0,1,i);
            if((*(u16*)(p+0x94))!=0) player=(*(u16*)(p+0x94))-1;
            if(player<0) continue;
            if(((u8(*)(s32))fn_80235448)(player)) break;
            f32 dx=(*(f32*)(p+0xc))-GetPlayerPosition(player)->x;
            f32 dy=(*(f32*)(p+0x10))-GetPlayerPosition(player)->y;
            f32 radians=JMAAtan2Radian(-dx,-dy);
            radians *= lbl_8053DAC4;
            u16 a=(s32)radians;
            if((*(s32*)(p+0x98))!=ClassifyBamAngleToQuadrant(a)) break;
            (*(s32*)(p+0x254))=1;
            f32 px,py,t,x0,y0,x1,y1;
            py=(*(f32*)(p+0x10));y0=(*(f32*)(p+0x64));y0+=py;y1=(*(f32*)(p+0x6c));y1+=py;
            px=(*(f32*)(p+0xc));x0=(*(f32*)(p+0x60));x0+=px;x1=(*(f32*)(p+0x68));x1+=px;t=0.5f;
            JGeometry::TVec2f center;
            center.set(t*(x0-x1)+x1,t*(y0-y1)+y1);
            if((*(u16*)(p+0x94))!=0 || ((*(u16*)(p+0x94))==0 && fn_80237948(player,(f32*)&center))) {
                Actor_PlaySound(p,0x400d1,0);
                if((*(u16*)(p+0x94))==0) {
                    SpawnParticleEffect((*(u32*)(p+0x4)),p+0xc,0x117,0,1,0,0,1,lbl_8053DAC0);
                    SpawnParticleEffect((*(u32*)(p+0x4)),p+0xc,0x118,0,1,0,0,1,lbl_8053DAC0);
                }
                (*(JGeometry::TVec3f*)(p+0x2a8)).zero();(*(s32*)(p+0x258))=40;(*(s32*)(p+0x24c))=0;
                if((*(u32*)(p+0x90))!=4 && (*(u32*)(p+0x90))!=5 && (*(u32*)(p+0x90))!=6 && (*(s32*)(p+0x230))==0) (*(s32*)(p+0x230))=1;
                if((*(u32*)(p+0x90))==2 || (*(u32*)(p+0x90))==3) {
                    if((*(s32*)(p+0x23c))==0 && *((u8*)gGameContext+0x7f)==1) Sound_StartBgm(gSoundMgr,0x1000021,0,0);
                    (*(u32*)(p+0x90))+=2;(*(s32*)(p+0x240))=0;(*(s32*)(p+0x264))=0;(*(s32*)(p+0x250))=20;(*(s32*)(p+0x288))=2;
                    if((*(u8*)(p+0x2a5))==1) Actor_PlaySound(p,0x5001f,0);
                    (*(s32*)(p+0x230))=2;
                }
                (*(JGeometry::TVec3f*)(p+0x2a8)).zero();
                switch((*(s32*)(p+0x98))^1) {
                case 0: (*(JGeometry::TVec3f*)(p+0x3c)).set(lbl_8053DACC,0.0f,0.0f);break;
                case 1: (*(JGeometry::TVec3f*)(p+0x3c)).set(lbl_8053DAD0,0.0f,0.0f);break;
                case 2: (*(JGeometry::TVec3f*)(p+0x3c)).set(0.0f,lbl_8053DACC,0.0f);break;
                case 3: (*(JGeometry::TVec3f*)(p+0x3c)).set(0.0f,lbl_8053DAD0,0.0f);break;
                }
            }
            break;
        }
        (*(u16*)(p+0x94))=0;
        s32 hp=(*(s32*)(p+0x108));
        if((*(s32*)(p+0xd8))==0 && (((*(s32*)(p+0x254))==0 && fn_801F2FAC(p)) || fn_801F2DB4(p,0x4e554c4c,0x4e554c4c,0))) {
            if(hp!=(*(s32*)(p+0x108))) {
                if((s32)((*(u32*)(p+0x90))&0xff)!=6 && (*(s32*)(p+0x4))>=8 && (*(s32*)(p+0x23c))==1) {
                    (*(s32*)(p+0x284))-=10000-(*(s32*)(p+0x108));
                    if((*(s32*)(p+0x284))<0) (*(s32*)(p+0x284))=0;
                    (*(s32*)(p+0x250))=0;(*(s32*)(p+0x108))=10000;(*(s32*)(p+0x29c))=0;
                    if(direction>=0) { (*(s32*)(p+0x98))=direction;(*(s32*)(p+0x240))=0;(*(s32*)(p+0x264))=0; }
                    if((*(u32*)(p+0x90))==4 || (*(u32*)(p+0x90))==5 || (*(u32*)(p+0x90))==6) (*(s32*)(p+0x230))=2;
                    else { (*(s32*)(p+0x248))=0;(*(s32*)(p+0x230))=0; }
                    (*(s32*)(p+0x250))=20;
                }
                if((*(s32*)(p+0x108))>0 && (*(s32*)(p+0x284))>0) {
                    if((*(s32*)(p+0x23c))==1) Actor_PlaySound(p,0x4008c,0);
                } else {
                    s32 id=(*(s32*)(p+0x238));
                    if(id>=0) {
                        void* obj=slr4FindActor(id);
                        if(obj) *((u8*)obj+0x11c)=0;
                    }
                    (*(s32*)(p+0x238))=-1;
                    if((*(s32*)(p+0x4))>=8 && (*(s32*)(p+0x23c))==1) {
                        char* entry;
                        Actor* obj;
                        s32 index;
                        for(index=0,entry=p;index<4;index++,entry+=4) {
                            s32 id=(*(s32*)(entry+0x2c0));
                            if(id>=0) {
                                obj=(Actor*)ActorPool_GetByHandle(GetActorPool(),id);
                                Actor_PlaySound(p,0x4008d,0);
                                if(obj) obj->v07();
                                (*(s32*)(entry+0x2c0))=-1;
                            }
                        }
                        (*(s32*)(p+0x230))=8;
                    }
                }
            }
            (*(s32*)(p+0x24c))=0;
            if((*(u32*)(p+0x90))!=4 && (*(u32*)(p+0x90))!=5 && (*(u32*)(p+0x90))!=6 && (*(s32*)(p+0x230))==0) (*(s32*)(p+0x230))=1;
            if((*(u32*)(p+0x90))==2 || (*(u32*)(p+0x90))==3) {
                if((*(s32*)(p+0x23c))==0 && *((u8*)gGameContext+0x7f)==1) Sound_StartBgm(gSoundMgr,0x1000021,0,0);
                (*(u32*)(p+0x90))+=2;(*(s32*)(p+0x240))=0;(*(s32*)(p+0x264))=0;(*(s32*)(p+0x250))=20;(*(s32*)(p+0x288))=2;
                if((*(u8*)(p+0x2a5))==1) Actor_PlaySound(p,0x5001f,0);
                (*(s32*)(p+0x230))=2;
            }
            (*(s32*)(p+0x26c))=150;
            Actor_ResolveTerrainCollision(p,0,0);
            if((*(s32*)(p+0x23c))==0) return;
        }
    ApproachClamped(p+0x3c,(*(f32*)(p+0x2a8)),lbl_8053DAD4,lbl_8053DAC0);
    ApproachClamped(p+0x40,(*(f32*)(p+0x2ac)),lbl_8053DAD4,lbl_8053DAC0);
    (*(JGeometry::TVec3f*)(p+0xc)).add((*(JGeometry::TVec3f*)(p+0x3c)));
    Actor_FindNearestPlayer(p,(*(s32*)(p+0x198)),&angle,&direction,&distance,0,0,0);
    if((*(s32*)(p+0x29c))!=2 || (*(s32*)(p+0x264))<4) Actor_HitOverlappingPlayers(p,-100,-1,1);
    else if((s32)((*(u32*)(p+0x90))&0xff)==6) Actor_HitOverlappingPlayers(p,4,-1,3);
    }
    u8 collision=((u8(*)(void*,s32,s32))Actor_ResolveTerrainCollision)(p,0,0);
    switch((*(s32*)(p+0x230))) {
    case 0:
        if((*(s32*)(p+0x278))>0) --(*(s32*)(p+0x278));
        if((*(s32*)(p+0x278))==0 && (*(s32*)(p+0x290))<=0) {
            (*(s32*)(p+0x240))=0;(*(s32*)(p+0x264))=0;(*(s32*)(p+0x250))=20;
            if(((*(u32*)(p+0x90))==2 || (*(u32*)(p+0x90))==3) && (*(s32*)(p+0x290))==-1 && (*(u8*)(p+0x2a5))==1) {
                (*(s32*)(p+0x288))=2;Actor_PlaySound(p,0x5001f,0);
            }
            if((*(s32*)(p+0x23c))==0 && *((u8*)gGameContext+0x7f)==1) Sound_StartBgm(gSoundMgr,0x1000021,0,0);
            (*(u32*)(p+0x90))=4;(*(s32*)(p+0x230))=2;break;
        }
        if((*(u32*)(p+0x90))==2 || (*(u32*)(p+0x90))==3) {
            (*(s32*)(p+0x230))=0;
            if((*(s32*)(p+0x294))==0 && (*(s32*)(p+0x298))==0) { (*(s32*)(p+0x288))=3;break; }
        }
        s32 facing=direction;
        if(facing>=0) {
            if(((*(u32*)(p+0x90))!=2 && (*(u32*)(p+0x90))!=3) || (*(u8*)(p+0x2a5))==0) (*(s32*)(p+0x98))=facing;
            (*(s32*)(p+0x29c))=0;
        } else (*(s32*)(p+0x29c))=1;
        if((*(s32*)(p+0x248))==0) {
            if((*(s32*)(p+0x288))!=2) { (*(s32*)(p+0x288))^=1;(*(s32*)(p+0x288))&=1; }
            (*(s32*)(p+0x248))=(s32)(slr4Random()*lbl_8053DAD8)+200;
            if((*(s32*)(p+0x288))==0) {
                if((*(s32*)(p+0x294))!=0) (*(s32*)(p+0x248))=(*(s32*)(p+0x294));
                if((*(s32*)(p+0x278))==0 && (*(s32*)(p+0x290))!=0) Actor_PlaySound(p,0x4008e,0);
            } else {
                if((*(s32*)(p+0x298))!=0) (*(s32*)(p+0x248))=(*(s32*)(p+0x298));
                if((*(s32*)(p+0x278))==0 && (*(s32*)(p+0x290))!=0) Actor_PlaySound(p,0x4008f,0);
            }
            if((*(u32*)(p+0x90))!=2 && (*(u32*)(p+0x90))!=3) (*(s32*)(p+0x230))=1;
        }
        break;
    case 1:
        if((*(s32*)(p+0x248))==0) { (*(s32*)(p+0x230))=0;break; }
        if((*(s32*)(p+0x24c))==0) {
            (*(s32*)(p+0x24c))=10;
            if(direction<0) { (*(JGeometry::TVec3f*)(p+0x2a8)).zero();(*(JGeometry::TVec3f*)(p+0x3c)).zero();(*(s32*)(p+0x29c))=1;break; }
            (*(s32*)(p+0x98))=direction;
            if((*(s32*)(p+0x288))==1) angle+=0x8000;
            if((*(s32*)(p+0x258))==0) {
                (*(f32*)(p+0x2a8))=lbl_8053DADC*JMath::sincosTable_.mTable[((u32)angle&0xffffU)>>5].first;
                (*(f32*)(p+0x2ac))=lbl_8053DADC*JMath::sincosTable_.mTable[((u32)angle&0xffffU)>>5].second;
                if((*(s32*)(p+0x4))>=8 && (*(s32*)(p+0x23c))==1) {
                    (*(f32*)(p+0x2a8))=lbl_8053DAE0*JMath::sincosTable_.mTable[((u32)angle&0xffffU)>>5].first;
                    (*(f32*)(p+0x2ac))=lbl_8053DAE0*JMath::sincosTable_.mTable[((u32)angle&0xffffU)>>5].second;
                }
            }
            (*(s32*)(p+0x29c))=0;
        }
        if((*(s32*)(p+0x250))==0 && direction>=0 && distance<lbl_8053DAE4) (*(s32*)(p+0x230))=5;
        if((*(s32*)(p+0x29c))==1 && (*(u8*)(p+0x2a4))==1) (*(s32*)(p+0x230))=4;
        break;
    case 2:
        ++(*(s32*)(p+0x270));
        if((*(s32*)(p+0x270))>3) { (*(s32*)(p+0x288))=1;(*(s32*)(p+0x270))=3; }
        if((*(s32*)(p+0x244))==0) {
            (*(s32*)(p+0x244))=40;
            Actor_FindNearestPlayer(p,(*(s32*)(p+0x198)),&angle,&direction,&distance,0,1,0);
            if(direction>=0) {
                (*(s32*)(p+0x98))=direction;
                if((*(s32*)(p+0x258))==0) {
                    (*(f32*)(p+0x2a8))=lbl_8053DAE8*JMath::sincosTable_.mTable[((u32)angle&0xffffU)>>5].first;
                    (*(f32*)(p+0x2ac))=lbl_8053DAE8*JMath::sincosTable_.mTable[((u32)angle&0xffffU)>>5].second;
                    if((*(s32*)(p+0x4))>=8 && (*(s32*)(p+0x23c))==1) {
                        (*(f32*)(p+0x2a8))=lbl_8053DAEC*JMath::sincosTable_.mTable[((u32)angle&0xffffU)>>5].first;
                        (*(f32*)(p+0x2ac))=lbl_8053DAEC*JMath::sincosTable_.mTable[((u32)angle&0xffffU)>>5].second;
                    }
                }
                (*(s32*)(p+0x29c))=0;
            } else { (*(JGeometry::TVec3f*)(p+0x2a8)).zero();(*(s32*)(p+0x29c))=1; }
        }
        if((*(s32*)(p+0x250))==0 && direction>=0 && distance<lbl_8053DAE4) (*(s32*)(p+0x230))=5;
        if((*(s32*)(p+0x29c))==1 && (*(u8*)(p+0x2a4))==1) (*(s32*)(p+0x230))=4;
        break;
    case 3:
        (*(s32*)(p+0x29c))=0; (*(s32*)(p+0x244))=(s32)(slr4Random()*lbl_8053DAF0)+50;(*(s32*)(p+0x230))=4;
    case 4:
        if(collision) {
            (*(JGeometry::TVec3f*)(p+0x3c)).zero();(*(JGeometry::TVec3f*)(p+0x2a8)).zero();(*(s32*)(p+0x240))=8;(*(s32*)(p+0x98))^=1;(*(s32*)(p+0x280))=lbl_804A0920[(*(s32*)(p+0x98))];(*(s32*)(p+0x29c))=0;
            break;
        }
        if((*(s32*)(p+0x244))==0) {
            (*(s32*)(p+0x29c))=1;(*(JGeometry::TVec3f*)(p+0x3c)).zero();(*(JGeometry::TVec3f*)(p+0x2a8)).zero();
            if((*(u8*)(p+0x2a4))==1) {
                (*(s32*)(p+0x244))=(s32)(slr4Random()*lbl_8053DAF0)+50;(*(s32*)(p+0x29c))=0;
                if(!((*(s32*)(p+0x98))&2)) {
                    if(slr4Random()<lbl_8053DAC8) (*(s32*)(p+0x98))=2;else (*(s32*)(p+0x98))=3;
                } else {
                    if(slr4Random()<lbl_8053DAC8) (*(s32*)(p+0x98))=0;else (*(s32*)(p+0x98))=1;
                }
            }
            break;
        }
        if((*(s32*)(p+0x258))==0) {
            switch((*(s32*)(p+0x98))) {
            case 0: (*(JGeometry::TVec3f*)(p+0x2a8)).set(lbl_8053DAF4,0.0f,0.0f);break;
            case 1: (*(JGeometry::TVec3f*)(p+0x2a8)).set(lbl_8053DAF8,0.0f,0.0f);break;
            case 2: (*(JGeometry::TVec3f*)(p+0x2a8)).set(0.0f,lbl_8053DAF4,0.0f);break;
            case 3: (*(JGeometry::TVec3f*)(p+0x2a8)).set(0.0f,lbl_8053DAF8,0.0f);break;
            }
        }
        if(direction>=0) {
            (*(JGeometry::TVec3f*)(p+0x3c)).zero();(*(JGeometry::TVec3f*)(p+0x2a8)).zero();
            pos.set(*(JGeometry::TVec3f*)(p+0xc));pos.y+=lbl_8053DAFC;
            Actor_PlaySound(p,0x40088,0);
            SpawnParticleEffect((*(u32*)(p+0x4)),&pos,0x33b,0,1,0,0,1,lbl_8053DAC0);
            (*(s32*)(p+0x29c))=0;
            if((*(u32*)(p+0x90))==4 || (*(u32*)(p+0x90))==5 || (*(u32*)(p+0x90))==6) (*(s32*)(p+0x230))=2;
            else { (*(s32*)(p+0x248))=0;(*(s32*)(p+0x230))=0; }
        }
        break;
    case 5:
        (*(JGeometry::TVec3f*)(p+0x3c)).zero();(*(JGeometry::TVec3f*)(p+0x2a8)).zero();(*(s32*)(p+0x26c))=0;(*(s32*)(p+0x29c))=2;(*(s32*)(p+0x230))=6;
    case 6:
        (*(u16*)(p+0x236))=angle;
        if((*(s32*)(p+0x264))<3) break;
        pos.set(*(JGeometry::TVec3f*)(p+0xc));
        (*(f32*)(p+0xc))=pos.x;(*(f32*)(p+0x10))=pos.y;(*(f32*)(p+0x14))=pos.z;
        if((*(u8*)(p+0x2a4))==1) {
            ++(*(s32*)(p+0x26c));
            s32 duration=70;
            if((*(s32*)(p+0x90))>1) duration=42;
            (*(JGeometry::TVec3f*)(p+0x3c)).zero();(*(JGeometry::TVec3f*)(p+0x2a8)).zero();
            if((*(s32*)(p+0x26c))>duration) {
                (*(s32*)(p+0x250))=120;
                if((*(s32*)(p+0x4))>=8 && (*(s32*)(p+0x23c))==1) {
                    (*(f32*)(p+0x60))=lbl_8053DB00;(*(f32*)(p+0x64))=lbl_8053DB00;(*(f32*)(p+0x68))=lbl_8053DB04;(*(f32*)(p+0x6c))=lbl_8053DB04;
                }
                (*(s32*)(p+0x29c))=3;(*(s32*)(p+0x230))=7;
            }
        }
        break;
    case 7:
        if((*(u8*)(p+0x2a4))==1) {
            (*(s32*)(p+0x29c))=0;
            if((*(u32*)(p+0x90))==4 || (*(u32*)(p+0x90))==5 || (*(u32*)(p+0x90))==6) (*(s32*)(p+0x230))=2;
            else { (*(s32*)(p+0x248))=0;(*(s32*)(p+0x230))=0; }
        }
        break;
    case 8:
        (*(s32*)(p+0x248))=150;(*(s32*)(p+0x230))=9;
    case 9:
        if((*(s32*)(p+0x248))!=0) {
            if(!((*(s32*)(p+0x248))&7)) {
                pos.set(*(JGeometry::TVec3f*)(p+0xc));
                pos.x+=lbl_8053DB08-lbl_8053DB0C*slr4Random();
                pos.y+=lbl_8053DB08-lbl_8053DB0C*slr4Random();
                Actor_CreateByID(GetActorPool(),0x48424d42,(*(u32*)(p+0x4)),&pos,7,-1,-1);
            }
        } else v07__5ActorFv(p);
        break;
    }
    if((*(s32*)(p+0x240))>0)--(*(s32*)(p+0x240));
    if((*(s32*)(p+0x244))>0)--(*(s32*)(p+0x244));
    if((*(s32*)(p+0x248))>0)--(*(s32*)(p+0x248));
    if((*(s32*)(p+0x24c))>0)--(*(s32*)(p+0x24c));
    if((*(s32*)(p+0x250))>0)--(*(s32*)(p+0x250));
    if((*(s32*)(p+0x254))>0)--(*(s32*)(p+0x254));
    if((*(s32*)(p+0x258))>0)--(*(s32*)(p+0x258));
    if((*(s32*)(p+0x25c))>0)--(*(s32*)(p+0x25c));
    if((*(s32*)(p+0x260))>0)--(*(s32*)(p+0x260));
    if((*(s32*)(p+0x230))!=8 && (*(s32*)(p+0x230))!=9) fn_801746DC(p);
}

#pragma opt_common_subs reset
// SLR4 trigger collision (spawn types 7/8): shifts the actor by its direction offset, sets its
// hit box, notifies the linked actor when it's touched, and flags every player standing on it.
extern "C" void Slr4_UpdateTriggerHit(void* this_) {
#define p ((char*)this_)
    s32 boxIndex = *(s32*)(p + 0x98);
    s32 handle;
    s32 i;
    f32 savedX, savedY, savedZ;
    if ((s32)(u8)*(u32*)(p + 0x90) == 8 && *(s32*)(p + 0x23c) != 0) {
        boxIndex += 4;
    }
    if (boxIndex < 4) {
        f32 x = *(f32*)(p + 0xc);
        savedX = *(volatile f32*)(p + 0xc);
        savedY = *(f32*)(p + 0x10);
        savedZ = *(f32*)(p + 0x14);
        *(f32*)(p + 0xc) = x + Slr4_DirOffsets[*(s32*)(p + 0x98) * 2];
        *(f32*)(p + 0x10) += Slr4_DirOffsets[*(s32*)(p + 0x98) * 2 + 1];
    }
    ((JGeometry::TBox2<f32>*)(p + 0x60))->set(Slr4_HitBoxes[boxIndex].a, Slr4_HitBoxes[boxIndex].b, Slr4_HitBoxes[boxIndex].c, Slr4_HitBoxes[boxIndex].d);
    if (*(u16*)(p + 0x94) == 0 || *(u16*)(p + 0x94) == 2) {
        handle = *(s32*)(p + 0x238);
        if (handle >= 0) {
            void* obj = ActorPool_GetByHandle(GetActorPool(), handle);
            if (obj != 0 && *(s32*)((char*)obj + 0xd8) == 0) {
                if (*(u16*)(p + 0x94) == 0) {
                    Actor_HitOverlappingPlayers(p, *(s32*)(p + 0x114), -1, 1);
                } else {
                    Actor_HitOverlappingPlayers(p, 4, -1, 3);
                }
            }
        }
        *(s32*)(p + 0x108) = 10000;
        fn_801EF510(p);
        for (i = 0; i < 4; i++) {
            s32 slot = Actor_FindOverlappingPlayer(p, 0, 0, 1, i);
            JGeometry::TVec2f v;
            if (slot < 0) continue;
            if (fn_80235448()) continue;
            {
                f32 px, py, t, x0, y0, x1, y1;
                py = *(f32*)(p + 0x10);
                y0 = *(f32*)(p + 0x64);
                y0 += py;
                y1 = *(f32*)(p + 0x6c);
                y1 += py;
                px = *(f32*)(p + 0xc);
                x0 = *(f32*)(p + 0x60);
                x0 += px;
                x1 = *(f32*)(p + 0x68);
                x1 += px;
                t = 0.5f;
                v.set(t * (x0 - x1) + x1, t * (y0 - y1) + y1);
            }
            if (!fn_80237948(slot, (f32*)&v)) continue;
            PlayPlayerSoundByIndex(slot, 0x20002);
            handle = *(s32*)(p + 0x238);
            if (handle < 0) continue;
            {
                void* obj = ActorPool_GetByHandle(GetActorPool(), handle);
                if (obj == 0) continue;
                *(s16*)((char*)obj + 0x94) = (s16)(slot + 1);
            }
            slr4PlayEffect(this_, 0x473);
            slr4PlayEffect(this_, 0x474);
        }
    }
    *(f32*)(p + 0xc) = savedX;
    *(f32*)(p + 0x10) = savedY;
    *(f32*)(p + 0x14) = savedZ;
#undef p
}
extern "C" void* ActorPool_GetByHandle(void* a, s32 b);
extern "C" void Actor_PlaySound(void* this_, u32 id, s32 b);
extern "C" void Sound_StartBgm(void* a, u32 b, s32 c, s32 d);
extern void* gGameContext;
extern void* gSoundMgr;
extern "C" s32 Actor_FindOverlappingPlayer(void* this_, s32 a, s32 b, s32 c, s32 d);
extern "C" void fn_801EF510(void* this_);
extern "C" u8 fn_80235448(void);
extern "C" u8 fn_80237948(s32 idx, f32* pos);
extern "C" void PlayPlayerSoundByIndex(s32 idx, s32 id);
extern "C" s32 SpawnParticleEffect(u32 id, void* pos, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, f32 g);
extern f32 Slr4_DirOffsets[];
extern Box4 Slr4_HitBoxes[];
extern const f32 lbl_8053DAC0;
extern const f32 lbl_8053DAC8;
extern "C" void fn_801744E4(void* this_) {
    char* p = (char*)this_;
    if (*(u32*)(p + 0x90) == 2 || *(u32*)(p + 0x90) == 3) {
        *(u32*)(p + 0x90) += 2;
        *(s32*)(p + 0x240) = 0;
        *(s32*)(p + 0x264) = 0;
        *(s32*)(p + 0x250) = 0x14;
        if (*(s32*)(p + 0x23c) == 0 && *(u8*)((char*)gGameContext + 0x7f) == 1) {
            Sound_StartBgm(gSoundMgr, 0x1000021, 0, 0);
        }
        *(s32*)(p + 0x288) = 2;
        if (*(u8*)(p + 0x2a5) == 1) {
            Actor_PlaySound(this_, 0x5001f, 0);
        }
        *(s32*)(p + 0x230) = 2;
    }
    s32 state = *(u32*)(p + 0x90) & 0xff;
    if (state != 7 && state != 8 && *(s32*)(p + 0x108) <= 0) {
        s32 idx = *(s32*)(p + 0x238);
        if (idx >= 0) {
            void* obj = ActorPool_GetByHandle(GetActorPool(), idx);
            if (obj != 0) {
                *(u8*)((char*)obj + 0x11c) = 0;
            }
        }
        *(s32*)(p + 0x238) = -1;
    }
}

extern void* lbl_804A0B90[];
extern "C" void __dt__5ActorFv(void* this_, s32 flag);
extern "C" void fn_80138B7C(void* mgr);
extern "C" void __dl__FPv(void*);
extern "C" void* fn_80174600(void* this_, s16 flag) {
    char* p = (char*)this_;
    if (this_ != 0) {
        *(void**)this_ = lbl_804A0B90;
        s32 mode = *(u32*)(p + 0x90) & 0xff;
        if (mode != 7 && mode != 8) {
            if (mode != 6) {
                s32 st = *(s32*)((char*)gGameContext + 0x4c);
                if (st != 9 && st != 0xb && *(s32*)(p + 0x108) != 0) {
                    fn_80138B7C(gGameContext);
                }
            }
            s32 id = *(s32*)(p + 0x238);
            if (id >= 0) {
                void* obj = ActorPool_GetByHandle(GetActorPool(), id);
                if (obj != 0) {
                    *(u8*)((char*)obj + 0x11c) = 0;
                }
            }
        }
        __dt__5ActorFv(this_, 0);
        if (flag > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

struct Slr4AnimTables {
    f32 offsets[4][2];
    s32 idle[20];
    s32 waits[4];
    s32 attack[40];
    s32 anim[24];
    s32 times[6];
    s32 idleAt(s32 n) { return idle[n]; }
    s32 waitAt(s32 n) { return waits[n]; }
    s32 attackAt(s32 n) { return attack[n]; }
    s32 animAt(s32 n) { return anim[n]; }
    s32 timeAt(s32 n) { return times[n]; }
    f32* offsetAt(s32 n) { return offsets[n]; }
};
extern const f32 lbl_8053DB10;
extern "C" void fn_801746DC(void* actor) {
    /* Advance the soldier's animation, including effects and movement on timed steps. */
    char* tbl = (char*)lbl_804A08C0;
    Slr4Actor* soldier = (Slr4Actor*)actor;
    char* actorBytes = (char*)actor;

    if (soldier->mAnim != soldier->mPrevAnim) {
        soldier->mPrevAnim = soldier->mAnim;
        soldier->mAnimDone = 0;
        soldier->mAnimTimer = 0;
        soldier->mAnimStep = 0;
        soldier->field_274 = 0;
        soldier->timer25C = 0;
        if (soldier->mAnim == 3) {
            soldier->mAnimStep = 5;
        }
    }

    switch (soldier->mAnim) {
    case 0:
        if (soldier->mAnimTimer == 0) {
            soldier->mAnimTimer = slr4Waits[soldier->mAnimStep];
            soldier->mSprite = slr4Idle[(*(s32*)(actorBytes+0x98)<<2) + soldier->mAnimStep];
            soldier->mAnimStep += 1;
            (volatile s32&)soldier->mAnimStep &= 3;
        }
        break;
    case 1:
        if (soldier->mAnimTimer == 0) {
            soldier->mAnimTimer = slr4Attack[soldier->mAnimStep];
            soldier->mSprite = slr4Attack[(*(s32*)(actorBytes+0x98)<<3) + soldier->mAnimStep];
            soldier->mAnimStep += 1;
            (volatile s32&)soldier->mAnimStep &= 7;
            if (soldier->mAnimStep == 0) {
                soldier->mAnimDone = 1;
            }
        }
        break;
    case 2:
        if (soldier->mAnimTimer == 0) {
            if (soldier->mAnimStep >= 6) {
                soldier->mAnimDone = 1;
                break;
            }
            soldier->mAnimTimer = slr4Times[soldier->mAnimStep];
            if (*(s32*)(actorBytes + 4) >= 8 && soldier->mVariant == 1) {
                soldier->mAnimTimer = (s32)(lbl_8053DAC8 * (f32)soldier->mAnimTimer);
            }
            if (soldier->mAnimStep == 1) {
                Vec3f pos;
                soldier->mAnimTimer += 10;
                pos = *(Vec3f*)(actorBytes + 0xc);
                pos.x += lbl_804A08C0[*(s32*)(actorBytes+0x98)][0];
                pos.y += lbl_804A08C0[*(s32*)(actorBytes+0x98)][1];
                SpawnParticleEffect(*(u32*)(actorBytes + 4), &pos, 0xcb, 0, 3, 0, 0, 1, lbl_8053DAC0);
                SpawnParticleEffect(*(u32*)(actorBytes + 4), &pos, 0xcc, 0, 3, 0, 0, 1, lbl_8053DAC0);
            }
            soldier->mSprite = slr4Anim[*(s32*)(actorBytes+0x98)*6 + soldier->mAnimStep];
            soldier->mAnimStep += 1;
            if (soldier->mAnimStep == 6) {
                soldier->mAnimTimer += 0xf;
            }
            if (soldier->mAnimStep == 4) {
                Actor_PlaySound(actor, 0x4008b, 0);
                switch (*(s32*)(actorBytes + 0x98)) {
                case 0:
                    *(f32*)(actorBytes + 0x3c) = lbl_8053DB10;
                    *(f32*)(actorBytes + 0x40) = 0.0f;
                    *(f32*)(actorBytes + 0x44) = 0.0f;
                    break;
                case 1:
                    *(f32*)(actorBytes + 0x3c) = -lbl_8053DB10;
                    *(f32*)(actorBytes + 0x40) = 0.0f;
                    *(f32*)(actorBytes + 0x44) = 0.0f;
                    break;
                case 2:
                    *(f32*)(actorBytes + 0x3c) = 0.0f;
                    *(f32*)(actorBytes + 0x40) = lbl_8053DB10;
                    *(f32*)(actorBytes + 0x44) = 0.0f;
                    break;
                case 3:
                    *(f32*)(actorBytes + 0x3c) = 0.0f;
                    *(f32*)(actorBytes + 0x40) = -lbl_8053DB10;
                    *(f32*)(actorBytes + 0x44) = 0.0f;
                    break;
                }
            }
        }
        if (soldier->timer25C == 0) {
            soldier->timer25C = 4;
            soldier->field_274 += 1;
            if (soldier->field_274 > 5) {
                soldier->field_274 = 0;
            }
        }
        break;
    case 3:
        if (soldier->mAnimTimer == 0) {
            if (soldier->mAnimStep <= 0) {
                soldier->mAnimDone = 1;
                break;
            }
            soldier->mAnimTimer = slr4Times[soldier->mAnimStep];
            soldier->mSprite = slr4Anim[*(s32*)(actorBytes+0x98)*6 + soldier->mAnimStep];
            soldier->mAnimStep -= 1;
        }
        if (soldier->timer25C == 0) {
            soldier->timer25C = (6 - soldier->mAnimStep) * 2;
            soldier->field_274 += 1;
            if (soldier->field_274 > 5) {
                soldier->field_274 = 0;
            }
        }
        break;
    case 9:
        break;
    }
}

/*
 * Sets up a soldier from its spawn parameter: bits 0-7 type, 8-11 retreat time and 12-15 approach time (in 20
 * frames), 16-23 variant, 24-31 field_28C. Creates the soldier's separate hit area, and chooses its health and
 * boxes by type, variant and whether it's on a GBA screen.
 */
extern "C" void fn_80174B44(void* this_) {
    Slr4Actor* actor = (Slr4Actor*)this_;
    char* rng;
    s32 value; // a type or a handle
    s32 room;
    s32 partType;
    void* part;
    u32 bits;

    // field_60-6C: hit box, field_7C.y-8C: wall box
    actor->field_60 = lbl_8053DB20;
    actor->field_64 = lbl_8053DB24;
    actor->field_68 = lbl_8053DB28;
    actor->field_6C = lbl_8053DB2C;
    actor->field_7C.y = lbl_8053DAD0;
    actor->field_7C.z = lbl_8053DAD0;
    actor->field_88 = lbl_8053DACC;
    actor->field_8C = lbl_8053DACC;
    actor->mAnimStep = 0;
    actor->field_268 = 0;
    actor->field_26C = 0;
    actor->field_270 = 0;
    actor->field_274 = 0;
    actor->field_278 = 0;
    actor->field_27C = 0;
    actor->mAnimTimer = 0;
    actor->mTurnTimer = 0;
    actor->mStateTimer = 0;
    actor->mAimTimer = 0;
    actor->mAttackDelay = 0;
    actor->timer254 = 0;
    actor->mStunTimer = 0;
    actor->timer25C = 0;
    actor->timer260 = 0;
    actor->mHelpers[0] = -1;
    actor->mHelpers[1] = -1;
    actor->mHelpers[2] = -1;
    actor->mHelpers[3] = -1;
    actor->field_278 = 3;
    actor->mRetreatTime = ((actor->field_90 >> 8) & 0xf) * 20;
    actor->mApproachTime = ((actor->field_90 >> 12) & 0xf) * 20;
    actor->field_2A5 = 0;
    actor->mAnim = 0;
    actor->mPrevAnim = 0;
    actor->mVariant = (actor->field_90 >> 16) & 0xff;
    if (actor->mVariant != 0) {
        actor->field_196 = 1;
        actor->mSoundSet = 0;
    }
    actor->mAnimDone = 0;
    // Face a random direction.
    rng = (char*)gGameContext;
    *(u32*)(rng + GAME_RNG_SEED) = *(u32*)(rng + GAME_RNG_SEED) * 0x19660d + 0x3c6ef35f;
    bits = (*(u32*)(rng + GAME_RNG_SEED) >> 9) | 0x3f800000;
    actor->field_98 = (s32)(lbl_8053DB30 * (*(f32*)&bits - lbl_8053DAC0)) & 3;
    actor->mStartPos.x = actor->mPos.x;
    actor->mStartPos.y = actor->mPos.y;
    actor->mStartPos.z = actor->mPos.z;
    actor->mOwnHealth = 10000;
    actor->mPartner = -1;
    value = actor->field_90 & 0xff;
    if (value != SLR4_TYPE_PART && value != SLR4_TYPE_PART_GBA && value != SLR4_TYPE_6) {
        value = actor->field_90 & 0xff;
        if (value != SLR4_TYPE_PATROL && value != SLR4_TYPE_PATROL_2 && actor->mVariant == 0 && *(u8*)((char*)gGameContext + 0x7f) == 1) {
            Sound_StartBgm(gSoundMgr, 0x1000021, 0, 0);
        }
        actor->mHealth = lbl_804A0AF8[actor->field_90 & 0xff] << 1;
        if (fn_802DE814() == 1) {
            actor->mHealth = lbl_804A0AF8[actor->field_90 & 0xff];
        }
        s32 originalRoom = actor->mRoom;
        room = originalRoom;
        partType = SLR4_TYPE_PART;
        if (originalRoom >= 8) {
            partType = SLR4_TYPE_PART_GBA;
            room = 0;
        }
        actor->mPartner = Actor_CreateByID(GetActorPool(), 'SLR4', room, &actor->mPos, partType, -1, -1);
        value = actor->mPartner;
        if (value >= 0) {
            part = ActorPool_GetByHandle(GetActorPool(), value);
            if (part != 0) {
                ((Slr4Actor*)part)->field_114 = actor->field_114;
                ((Slr4Actor*)part)->mPartner = actor->field_198;
                ((Slr4Actor*)part)->mVariant = actor->mVariant;
            }
        }
    }
    value = actor->field_90 & 0xff;
    if (value != SLR4_TYPE_PART && value != SLR4_TYPE_PART_GBA && value != SLR4_TYPE_6 && (s32)actor->mRoom >= 8) {
        actor->mHealth = 50;
        if (actor->mVariant == 1) {
            actor->field_60 = lbl_8053DB00;
            actor->field_64 = lbl_8053DB00;
            actor->field_68 = lbl_8053DB04;
            actor->field_6C = lbl_8053DB04;
        } else {
            actor->mHealth = 25;
            actor->field_60 = lbl_8053DB34;
            actor->field_64 = lbl_8053DB34;
            actor->field_68 = lbl_8053DB38;
            actor->field_6C = lbl_8053DB38;
            actor->field_7C.y = lbl_8053DB34;
            actor->field_7C.z = lbl_8053DB34;
            actor->field_88 = lbl_8053DB38;
            actor->field_8C = lbl_8053DB38;
        }
    }
    actor->mOwnHealth = actor->mHealth;
    value = actor->field_90 & 0xff;
    if (value != SLR4_TYPE_6 && (s32)actor->mRoom >= 8 && actor->mVariant == 1) {
        actor->mHealth = 10000;
    }
    actor->mSprite = 0;
    actor->mWalkMode = 0;
    actor->field_28C = actor->field_90 >> 24;
    if (actor->field_28C == 0) {
        actor->field_28C = -1;
    }
    actor->field_90 = actor->field_90 & 0xff; // from here on just the type
    actor->mPalette = lbl_80539F78[actor->field_90 >> 1];
    actor->mTargetVel.z = lbl_8053DAB8;
    actor->mTargetVel.y = lbl_8053DAB8;
    actor->mTargetVel.x = lbl_8053DAB8;
    actor->field_290 = 0;
    actor->mTurnTimer = 10;
    actor->mAttackAngle = 0;
    actor->mFlagsB0 = 0xa042209;
    actor->field_B8 = 1;
    if (actor->field_90 == SLR4_TYPE_PATROL || actor->field_90 == SLR4_TYPE_PATROL_2) {
        actor->field_98 = 3;
    }
    actor->mState = SLR4_STATE_WAIT;
    fn_801746DC(actor);
    actor->field_C0 = 3;
    actor->field_BC = 3;
    if (actor->field_90 == SLR4_TYPE_CHASE || actor->field_90 == SLR4_TYPE_CHASE_2 || actor->field_90 == SLR4_TYPE_6) {
        actor->mState = SLR4_STATE_CHASE;
    }
    value = actor->field_90 & 0xff;
    if (value == SLR4_TYPE_PART || value == SLR4_TYPE_PART_GBA) {
        actor->field_1A8 = 0;
        actor->mFlagsB0 = 0xa040004;
        actor->mHealth = 10000;
        actor->field_B8 = 0;
        actor->field_60 = lbl_8053DB3C;
        actor->field_64 = lbl_8053DB3C;
        actor->field_68 = lbl_8053DB40;
        actor->field_6C = lbl_8053DB40;
        actor->field_7C.y = lbl_8053DAC0;
        actor->field_7C.z = lbl_8053DAC0;
        actor->field_88 = lbl_8053DB44;
        actor->field_8C = lbl_8053DB44;
        actor->mState = SLR4_STATE_PART;
    }
}

#pragma opt_common_subs on
// Keeps this SLR4's linked 'SLR4' part (handle at +0x238) alive and in step with it: spawns it when it is
// gone, otherwise sets its display mode (+0x94) from our state and copies our position and direction to it.
extern "C" void fn_80175024(void* this_) {
    char* self = (char*)this_;
    void* part;
    s32 spawnKind;
    s32 handle;
    if ((s32)(*(u32*)(self + 0x90) & 0xff) != 6) {
        handle = *(s32*)(self + 0x238);
        if (handle >= 0) {
            part = slr4FindActor(handle);
            if (part == 0) {
                // respawn the part: kind 7 on a TV room, kind 8 (room 0) for a GBA room
                spawnKind = 7;
                s32 currentRoom = *(s32*)(self + 0x4);
                handle = currentRoom;
                if (currentRoom >= 8) {
                    spawnKind = 8;
                    handle = 0;
                }
                *(s32*)(self + 0x238) = Actor_CreateByID(GetActorPool(), 0x534c5234 /* 'SLR4' */, handle, self + 0xc, spawnKind, -1, -1);
                handle = *(s32*)(self + 0x238);
                if (handle >= 0) {
                    part = slr4FindActor(handle);
                    if (part != 0) {
                        *(s32*)((char*)part + 0x114) = *(s32*)(self + 0x114);
                        *(s32*)((char*)part + 0x238) = *(s32*)(self + 0x198);
                        *(s32*)((char*)part + 0x23c) = *(s32*)(self + 0x23c);
                    }
                }
            } else {
                switch (*(s32*)(self + 0x29c)) {
                case 2:
                    if (*(s32*)(self + 0x264) >= 4) {
                        if (*(f32*)(self + 0x3c) < lbl_8053DB48 && *(f32*)(self + 0x40) < lbl_8053DB48) {
                            // settled: hit players with our own hit type
                            *(s16*)((char*)part + 0x94) = 0;
                            if (*(s32*)(self + 0x4) >= 8 && *(s32*)(self + 0x23c) == 1) {
                                s32 dir = *(s32*)(self + 0x98);
                                ((JGeometry::TBox2f*)(self + 0x60))->set(lbl_804A0A58[dir].a, lbl_804A0A58[dir].b, lbl_804A0A58[dir].c, lbl_804A0A58[dir].d);
                            }
                            Actor_HitOverlappingPlayers(self, -100, -1, 1);
                        } else {
                            Actor_HitOverlappingPlayers(self, 4, -1, 3);
                            *(s16*)((char*)part + 0x94) = 2;
                        }
                    } else {
                        *(s16*)((char*)part + 0x94) = 1;
                    }
                case 0:
                case 1:
                case 3:
                    if (*(s32*)(self + 0x29c) != 2) {
                        *(s16*)((char*)part + 0x94) = 0;
                    }
                    if (*(s32*)(self + 0x29c) == 3) {
                        *(s16*)((char*)part + 0x94) = 1;
                    }
                    {
                        // follow our position, shifted by the screen scroll unless the part is kind 7
                        JGeometry::TVec3f pos;
                        if (*(u32*)((char*)part + 0x90) == 7) {
                            pos.x = *(f32*)(self + 0xc);
                            pos.y = *(f32*)(self + 0x10);
                            pos.z = *(f32*)(self + 0x14);
                        } else {
                            handle = *(s32*)((char*)part + 0x4);
                            char* area = (char*)GetAreaManager();
                            Box4* scroll;
                            if (handle < 8) {
                                scroll = (Box4*)(area + 0xcc);
                            } else {
                                scroll = (Box4*)(area + 0xdc);
                            }
                            Box4 offset = *scroll;
                            pos.x = *(f32*)(self + 0xc);
                            pos.y = *(f32*)(self + 0x10);
                            pos.z = *(f32*)(self + 0x14);
                            pos.x += offset.a;
                            pos.y += offset.b;
                        }
                        *(JGeometry::TVec3f*)((char*)part + 0xc) = pos;
                    }
                    *(u32*)((char*)part + 0x98) = *(u32*)(self + 0x98);
                    break;
                }
                if (*(u32*)((char*)part + 0x90) == 8) {
                    *(s32*)((char*)part + 0x280) = *(s32*)(self + 0x280);
                }
            }
        }
    }
}
extern "C" void fn_801752D8(void* this_) {
    struct L {
        static inline BOOL isRoom(s32 room) { return room == GetPlayerRoom(0); }
    };
    s32 i;
    s32 cnt;
    char* p = (char*)this_;
    if (*(s32*)(p + 0x4) >= 8 && *(s32*)(p + 0x23c) == 1 && *(s32*)(gGameSharedState + SHARED_STAGE) == 6) {
        i = 0;
        cnt = 0;
        for (; i < 4; i++) {
            s32 id = *(s32*)(p + 0x2c0 + i * 4);
            if (id < 0) {
                cnt++;
            } else {
                void* a = ActorPool_GetByHandle(GetActorPool(), id);
                if (a == 0) {
                    *(s32*)(p + 0x2c0 + i * 4) = -1;
                    cnt++;
                } else {
                    JGeometry::TVec3f pos = *(JGeometry::TVec3f*)(p + 0xc);
                    ((JGeometry::TVec3f*)((char*)a + 0x280))->x = pos.x;
                    ((JGeometry::TVec3f*)((char*)a + 0x280))->y = pos.y;
                    ((JGeometry::TVec3f*)((char*)a + 0x280))->z = pos.z;
                    *(s32*)(p + 0x260) = 0x384;
                }
            }
        }
        if (*(s32*)(p + 0x260) == 0 && cnt == 4) {
            if (L::isRoom(*(s32*)(p + 0x4))) {
                int n = 0;
                for (cnt = 0; cnt < 4; cnt++) {
                    void* a;
                    *(s32*)(p + 0x2c0 + cnt * 4) = Actor_CreateByID(GetActorPool(), 0x4b455448, *(u32*)(p + 0x4), p + 0xc, 4, -1, -1);
                    i = *(s32*)(p + 0x2c0 + cnt * 4);
                    if (i >= 0) {
                        a = ActorPool_GetByHandle(GetActorPool(), i);
                        if (a != 0) {
                            n++;
                            *(s16*)((char*)a + 0x268) = cnt * 0x4000;
                            *(f32*)((char*)a + 0x270) = lbl_8053DB4C;
                            if (n >= 4) {
                                *(s32*)(p + 0x260) = 0x384;
                            }
                        }
                    }
                }
            }
        }
    }
}

// MWCC emits the JAudio pool constructors and destructor registrations here.
void __sinit_SLR4_80172894_cpp(void) {
}

