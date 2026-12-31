#include "Game/RegionalOffsets.h"
#include "types.h"
// MWCC emits this unit's __sinit to construct the shared JAS pools once and register their destructors.
#include "Game/SinitPoolChain.h"
#define GAME_ACTOR_USE_SDK_VEC
#include "Game/Actor.h"
#define JGEOMETRY_VEC2_EXPLICIT_COPY
#include "JSystem/JGeometry/Vec.h"
#include "sdk/stl/float.h"
#include "Game/PlayerFollow.h"

struct JMathSinCos { f32 sin; f32 cos; };
struct BomePath {
    JGeometry::TVec2<f32> start;
    JGeometry::TVec2<f32> end;
    s32 startRoom;
    s32 endRoom;
};
struct BomeMovement : Actor {
    s32 state;          // 0x230 0: flying out, 1: returning along the path
    s32 timers[4];      // 0x234 count down each frame; [0] spin sound, [2] steer lock
    s32 returning;      // 0x244 set when it has to come back
    s32 unk248;
    s32 unk24C;
    s32 spinFrame;      // 0x250 0..3
    s32 hitWall;        // 0x254
    s32 lifeTimer;      // 0x258 frames left once returning
    s32 fast;           // 0x25c from the spawn param, bit 8
    u8 caught;          // 0x260
    u8 unk261;
    u8 _262[2];
    s32 pathCount;
    s32 targetCount;
    s32 pathIndex;
    s32 targetIndex;
    BomePath path[5];
    BomePath targetPath[5];
    JGeometry::TVec3<f32> targetVelocity;
    f32 bounds[4];
};


static inline f32 bomeInvSqrt(f32 x) {
    if (x <= 0.0f) {
        return x;
    }
    f32 y = __frsqrte(x);
    y = 0.5f * y * (3.0f - (x * (y * y)));
    return y;
}
extern "C" const JMathSinCos sincosTable___5JMath[];
extern "C" u32 Bome_DirectionAngles[];
extern "C" void Bome_GetWallBounds(void* this_, void* pos, s32 room, void* out);
extern "C" s32 GetPlayerRoom(s32 idx);

extern "C" {
void* GetPlayerPosition(s32 idx);
u8 Player_IsBeingCarried(s32 idx);
u8 isSamePlayerGroup(s32 idx, s32 other);
u8 fn_80235580(s32 idx);
u8 Player_CheckAreaByIndex(s32 idx, void* box, s32 a2, s32 a3, f32 f);
s32 GetPlayerFormation(s32 idx);
s32 Player_RequestBoomerangHit(s32 idx, void* p);
void Player_ResetTrailByIndex(s32 idx);
u8 IsPlayerLinked(s32 idx);
void Player_AddDisplacement(s32 idx, Vec* pos = 0);
}

struct SwbmDrawParam {
    SwbmDrawParam() : m40(-1), m44(-1) {
        for (u8 i = 0; i < 16; i++) {
            mIdx[i] = i;
        }
    }
    void reset() {
        m40 = -1;
        m44 = 0;
        mMtx = NULL;
        m4C = 0;
        m4D = 0;
        m4E = 0;
        m4F = 1;
        m50 = 1;
        m51 = 0;
        m52 = 0;
        m53 = 0;
        m54 = 0;
        m55 = 0;
        m56 = 1;
        m58 = 3;
        m5C = 1;
        m5D = 0;
        m5E = 0;
        m60 = -1;
        m64 = 0;
        m68 = 2;
    }
    u8 mIdx[16];
    s32 m40;
    s32 m44;
    f32 (*mMtx)[4];
    u8 m4C, m4D, m4E, m4F, m50, m51, m52, m53, m54, m55, m56;
    s32 m58;
    u8 m5C, m5D, m5E;
    s32 m60;
    s32 m64;
    s32 m68;
};

struct SwbmResMgr {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void* getRes(u32 type, const char* name);
};

extern u8* gGameContext;
extern u8* gGraphicsMgr;
extern const char lbl_80466350[];
extern "C" void Map_DrawSpriteFrame(void* mgr, void* pos, void* res, s32 id, f32 sx, f32 sy, SwbmDrawParam* prm);
extern "C" void Actor_SyncSpriteToGba(void* p, s32 room, void* pos, s32 id, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);

extern "C" char __vt__4BOME[];
extern "C" void __dt__5ActorFv(Actor*, s32);
extern "C" Actor* fn_801688AC(Actor* p, s16 n) {
    if (p) {
        *(void**)p = __vt__4BOME;
        __dt__5ActorFv(p, 0);
        if (n > 0) operator delete(p);
    }
    return p;
}

extern "C" u16 getMapTileId(Vec* p, s32 room);
extern "C" void* GetAreaManager(void);
#pragma opt_propagation off
// Writes the box {left, top, right, bottom} around `pos`: walks outward on the 8-unit tile grid
// until a wall tile (odd id 8..15) or the 512-unit map edge, at most 64 tiles each way.
// Room 0 uses the stage's whole TV area instead.
extern "C" void Bome_GetWallBounds(void* this_, void* pos, s32 room, void* out) {
    u32 tileX;
    u32 tileY;
    u16 tile;
    f32* bounds = (f32*)out;
    if (room == 0) {
        u8* stage = (u8*)GetAreaManager();
        f32* box;
        if (room < 8) box = (f32*)(stage + 0xcc);
        else box = (f32*)(stage + 0xdc);
        bounds[0] = box[0]; bounds[1] = box[1]; bounds[2] = box[2]; bounds[3] = box[3];
    } else {
        JGeometry::TVec3<f32> p(*(Vec*)pos);
        tileX = (u32)p.x & ~7;
        tileY = (u32)p.y & ~7;
        p.set((f32)tileX, (f32)tileY, 0.0f);
        {
            // right
            for (s32 i = 0; i < 0x40; i++) {
                if (p.x >= 512.0f) { p.x = 512.0f; break; }
                tile = getMapTileId(&p, room);
                if (tile >= 8 && tile < 0x10 && (tile & 1)) break;
                p.x += 8.0f;
            }
        }
        bounds[2] = p.x;
        p.x = (f32)tileX;
        {
            // left
            for (s32 i = 0; i < 0x40; i++) {
                if (p.x < 8.0f) { p.x = 0.0f; break; }
                tile = getMapTileId(&p, room);
                if (tile >= 8 && tile < 0x10 && (tile & 1)) { p.x += 8.0f; break; }
                p.x -= 8.0f;
            }
        }
        bounds[0] = p.x;
        p.set((f32)tileX, (f32)tileY, 0.0f);
        {
            // bottom
            for (s32 i = 0; i < 0x40; i++) {
                if (p.y >= 512.0f) { p.y = 512.0f; break; }
                tile = getMapTileId(&p, room);
                if (tile >= 8 && tile < 0x10 && (tile & 1)) break;
                p.y += 8.0f;
            }
        }
        bounds[3] = p.y;
        p.y = (f32)tileY;
        {
            // top
            for (s32 i = 0; i < 0x40; i++) {
                if (p.y < 8.0f) { p.y = 0.0f; break; }
                tile = getMapTileId(&p, room);
                if (tile >= 8 && tile < 0x10 && (tile & 1)) { p.y += 8.0f; break; }
                p.y -= 8.0f;
            }
        }
        bounds[1] = p.y;
    }
}
#pragma opt_propagation reset
// Catch the last eligible player in range and pull linked group members to the boomerang.
extern "C" s32 Bome_CheckPlayerHit(char* this_) {
    BomeMovement* bome = (BomeMovement*)this_;
    f32 bounds[4];
    f32 ownerOffset[2];
    Vec* playerPos;
    f32 margin = 4.0f;
    f32 x;
    f32 y;
    int hitPlayer;
    s32 player;

    playerPos = (Vec*)GetPlayerPosition((s32)bome->field_90);
    hitPlayer = -1;
    ownerOffset[0] = playerPos->x;
    ownerOffset[1] = playerPos->y;
    x = bome->mPos.x;
    y = bome->mPos.y;
    *(volatile f32*)&ownerOffset[0] = ownerOffset[0] - x;
    *(volatile f32*)&ownerOffset[1] = ownerOffset[1] - y;
    bounds[0] = bome->mHitBoxMinX;
    bounds[1] = bome->mHitBoxMinY;
    bounds[2] = bome->mHitBoxMaxX;
    bounds[3] = bome->mHitBoxMaxY;
    bounds[0] = bounds[0] + x;
    bounds[1] = bounds[1] + y;
    bounds[2] = bounds[2] + x;
    bounds[3] = bounds[3] + y;
    bounds[0] = bounds[0] - margin;
    bounds[1] = bounds[1] - margin;
    bounds[2] = bounds[2] + margin;
    bounds[3] = bounds[3] + margin;
    for (player = 0; player < 4; player++) {
        if (Player_IsBeingCarried(player) != 1) {
            if (isSamePlayerGroup(player, (s32)bome->field_90) == 0) {
                goto checkBounds;
            }
            if (isSamePlayerGroup(player, (s32)bome->field_90) == 1 && player != (s32)bome->field_90 &&
                fn_80235580(player) == 1) {
                goto checkBounds;
            }
        }
        continue;
    checkBounds:
        if (Player_CheckAreaByIndex(player, bounds, (s32)bome->mRoom, 0, 0.0f)) {
            hitPlayer = player;
        }
    }
    if (hitPlayer >= 0) {
        if (GetPlayerFormation(hitPlayer) != PLAYER_FORMATION_SINGLE) {
            for (player = 0; player < 4; player++) {
                if (isSamePlayerGroup(player, hitPlayer) == 1) {
                    bome->unk261 = 1;
                    Player_RequestBoomerangHit(player, (void*)bome->field_198);
                    Player_ResetTrailByIndex(player);
                    if (IsPlayerLinked(player) == 1) {
                        JGeometry::TVec3<f32> displacement(bome->mPos);
                        playerPos = (Vec*)GetPlayerPosition(player);
                        displacement.sub(*(JGeometry::TVec3<f32>*)playerPos);
                        Player_AddDisplacement(player, &displacement);
                    }
                }
            }
        } else {
            bome->unk261 = 1;
            return Player_RequestBoomerangHit(hitPlayer, (void*)bome->field_198);
        }
        return 1;
    }
    return 0;
}
#pragma opt_dead_code reset
extern "C" void fn_80168E78(char* this_) {
    SwbmDrawParam prm;
    prm.reset();
    prm.m60 = 0x11;
    s32 id = *(s32*)(this_ + 0x250) + 0x69;
    if (*(s32*)(this_ + 4) < 8) {
        void* res = (*(SwbmResMgr**)(gGameContext + GAME_UI_ARCHIVE))->getRes('SOB ', lbl_80466350);
        Map_DrawSpriteFrame(*(void**)(gGraphicsMgr + 0x20), this_ + 0xc, res, id, 1.0f, 1.0f, &prm);
    }
    Actor_SyncSpriteToGba(*(void**)(this_ + 0x198), *(s32*)(this_ + 4), this_ + 0xc, *(s32*)(this_ + 0x250) + 0x69, 0, 2,
                -1, 0, 0, 0);
}

extern "C" u8 fn_8022F478(s32 idx);
extern "C" void ApproachClamped(void* p, f32 a, f32 b, f32 c);
extern "C" s32 GetPlayerLinkTargetIndex(s32 idx);
extern "C" u8 fn_8022BC38(s32, s32, void*);
static inline u8 bomePathCheck(JGeometry::TVec3<f32>* point, s32 room, s32 index) { return fn_8022BC38(index, room, point); }
extern "C" u8 fn_8022C274(s32);
extern "C" u8 fn_8022D75C(s32);
extern "C" s32 fn_802373EC(s32);
extern "C" u8 IsOutsideAreaBounds(void*, s32, f32);
extern "C" void Camera_AddFocusPoint(void*, void*);
extern "C" void Actor_PlaySound(void*, u32, s32);
extern "C" void fn_802A20F0(void*, void*, s32, s32, s32, s32);
extern u8* lbl_8053AC98;
static inline s32 bomeIndex(const u8* p) { return *(const s32*)(p + 0x90); }
static inline u8 bomeOutside(const Vec* point, const f32 margin, const f32* box) {
    if (point->x <= box[0] - margin || point->x >= box[2] + margin ||
        point->y <= box[1] - margin || point->y >= box[3] + margin) return 1;
    else return 0;
}


extern "C" const f32 lbl_8053D8C8;
extern "C" const f32 lbl_8053D8CC;
extern "C" const f32 lbl_8053D8D0;
extern "C" const f32 lbl_8053D8D4;
extern "C" const f32 lbl_8053D8E4;
extern "C" const f32 lbl_8053D8E8;
extern "C" const f32 lbl_8053D8EC;
extern "C" const f32 lbl_8053D8F0;
extern "C" const f32 lbl_8053D8F4;
extern "C" const f32 lbl_8053D8F8;
extern "C" const f32 lbl_8053D8FC;

extern "C" void fn_80169030(u8* p) {
BomeMovement* a=(BomeMovement*)p;
s32 idx=*(s32*)(p+0x90);
if(fn_8022F478(*(s32*)(p+0x90))==1&&IsPlayerLinked(*(s32*)(p+0x90))==1)idx=GetPlayerLinkTargetIndex(*(s32*)(p+0x90));
if(*(s32*)(p+0x23c)==0){
if((f32)__fabs(*(f32*)(p+0x3c)-*(f32*)(p+0x364))>lbl_8053D8C8)ApproachClamped(p+0x3c,*(f32*)(p+0x364),lbl_8053D8CC,lbl_8053D8D0);else *(f32*)(p+0x364)=*(f32*)(p+0x3c);
if((f32)__fabs(*(f32*)(p+0x40)-*(f32*)(p+0x368))>lbl_8053D8C8)ApproachClamped(p+0x40,*(f32*)(p+0x368),lbl_8053D8CC,lbl_8053D8D0);else *(f32*)(p+0x368)=*(f32*)(p+0x40);
}
if(((u8(*)(void*,f32,s32))IsOutsideAreaBounds)(p+0xc,lbl_8053D8D4,*(s32*)(p+4)))p[0x11c]=0;
if(*(s32*)(p+0x268)<5){
JGeometry::TVec3<f32> probe;
probe.zero();
JGeometry::TVec2<f32>* pos2=(JGeometry::TVec2<f32>*)&probe;
pos2->set(a->targetPath[a->targetCount].end);
if(fn_8022BC38(idx,a->targetPath[a->targetCount].endRoom,pos2)==1){
f32* v=(f32*)GetPlayerPosition(idx);
((JGeometry::TVec2<f32>*)(p+*(s32*)(p+0x268)*0x18+0x2f4))->set(*(JGeometry::TVec2<f32>*)v);
}else{
a->targetPath[a->targetCount].startRoom=GetPlayerRoom(idx);
f32* v=(f32*)GetPlayerPosition(idx);
((JGeometry::TVec2<f32>*)(p+*(s32*)(p+0x268)*0x18+0x2ec))->set(*(JGeometry::TVec2<f32>*)v);
++*(s32*)(p+0x268);
if(*(s32*)(p+0x268)<5){
a->targetPath[a->targetCount].endRoom=GetPlayerRoom(idx);
f32* v=(f32*)GetPlayerPosition(idx);
((JGeometry::TVec2<f32>*)(p+*(s32*)(p+0x268)*0x18+0x2f4))->set(*(JGeometry::TVec2<f32>*)v);
}}}
JGeometry::TVec3<f32>& pos=*(JGeometry::TVec3<f32>*)(p+0xc);
JGeometry::TVec3<f32>& vel=*(JGeometry::TVec3<f32>*)(p+0x3c);
pos.add(vel);
switch(*(s32*)(p+0x230)){
case 0:
if((f32)__fabs(*(f32*)(p+0x3c)-*(f32*)(p+0x364))<=1.0f&&(f32)__fabs(*(f32*)(p+0x40)-*(f32*)(p+0x368))<=1.0f){
*(s32*)(p+0x174)=*(s32*)(p+0x180);
vel.set(*(JGeometry::TVec3<f32>*)(p+0x364));
if(*(s32*)(p+0x244)!=0){
*(s32*)(p+0x26c)=*(s32*)(p+0x264);*(s32*)(p+0x230)=1;*(s32*)(p+0x174)=0;
s32 room=*(s32*)(p+4);
if(room!=GetPlayerRoom(*(s32*)(p+0x90))){
JGeometry::TVec2<f32> dir;
if(*(s32*)(p+0x264)>0){dir=*(JGeometry::TVec2<f32>*)(p+(*(s32*)(p+0x264)-1)*0x18+0x27c)-*(JGeometry::TVec2<f32>*)(p+0xc);}
else if(*(s32*)(p+0x268)>0){dir=*(JGeometry::TVec2<f32>*)(p+0x2f4)-*(JGeometry::TVec2<f32>*)(p+0xc);}
else{*(s32*)(p+0x26c)=*(s32*)(p+0x264);*(s32*)(p+0x230)=1;*(s32*)(p+0x174)=0;}
dir.normalize();if(*(s32*)(p+0x25c)!=0){*(f32*)(p+0x3c)=lbl_8053D8E4*dir.x;*(f32*)(p+0x40)=lbl_8053D8E4*dir.y;}else{*(f32*)(p+0x3c)=lbl_8053D8E8*dir.x;*(f32*)(p+0x40)=lbl_8053D8E8*dir.y;}
}
break;
}else{
JGeometry::TVec2<f32> d;
f32* v=(f32*)GetPlayerPosition(*(s32*)(p+0x90));
d=*(JGeometry::TVec2<f32>*)(v)-*(JGeometry::TVec2<f32>*)&pos;
if(d.y*d.y+d.x*d.x<lbl_8053D8EC){(*(JGeometry::TVec3<f32>*)(p+0xc))=*(JGeometry::TVec3<f32>*)GetPlayerPosition(*(s32*)(p+0x90));(*(f32*)(p+0x14))=0.0f;p[0x11c]=0;break;}
}
}else{
if(*(s32*)(p+0x264)<5){
if(p[0x17d]==0){((JGeometry::TVec2<f32>*)(p+*(s32*)(p+0x264)*0x18+0x274))->set(*(JGeometry::TVec2<f32>*)(p+0xc));}
else{
a->path[a->pathCount].endRoom=*(s32*)(p+4);
((JGeometry::TVec2<f32>*)(p+*(s32*)(p+0x264)*0x18+0x27c))->set(*(JGeometry::TVec2<f32>*)(p+0xc));
++*(s32*)(p+0x264);
if(*(s32*)(p+0x264)<5){
a->path[a->pathCount].startRoom=*(s32*)(p+4);
((JGeometry::TVec2<f32>*)(p+*(s32*)(p+0x264)*0x18+0x274))->set(*(JGeometry::TVec2<f32>*)(p+0xc));
}
Bome_GetWallBounds(p,p+0xc,*(s32*)(p+4),p+0x370);
}
}
}
if((*(s32*)(p+4)==0&&((u8(*)(void*,f32,s32))IsOutsideAreaBounds)(p+0xc,lbl_8053D8F0,*(s32*)(p+4))==1)||(*(s32*)(p+4)>=8&&
bomeOutside((Vec*)(p+0xc),lbl_8053D8F4,(f32*)(p+0x370))==1)){
vel.zero();((JGeometry::TVec3<f32>*)(p+0x364))->zero();
}
if(!fn_8022C274(idx))*(s32*)(p+0x244)=1;
s32 otherRoom=*(s32*)(p+8);
if(otherRoom!=GetPlayerRoom(*(s32*)(p+0x90))||fn_802373EC(*(s32*)(p+0x90))!=3)*(s32*)(p+0x244)=1;
if(GetPlayerFormation(*(s32*)(p+0x90))==4&&fn_8022F478(*(s32*)(p+0x90))==1)*(s32*)(p+0x244)=1;
if((u8)Bome_CheckPlayerHit((char*)p)==1||*(s32*)(p+0x254)!=0){
vel.scale(lbl_8053D8F8);
if(*(s32*)(p+0x254)==0)*(s32*)(p+0x254)=1;
s32 room=*(s32*)(p+4);
if(room!=GetPlayerRoom(*(s32*)(p+0x90))){
JGeometry::TVec2<f32> dir;
if(*(s32*)(p+0x264)>0){dir=*(JGeometry::TVec2<f32>*)(p+(*(s32*)(p+0x264)-1)*0x18+0x27c)-*(JGeometry::TVec2<f32>*)(p+0xc);}
else if(*(s32*)(p+0x268)>0){dir=*(JGeometry::TVec2<f32>*)(p+0x2f4)-*(JGeometry::TVec2<f32>*)(p+0xc);}
else{*(s32*)(p+0x174)=0;*(s32*)(p+0x26c)=*(s32*)(p+0x264);*(s32*)(p+0x230)=1;break;}
dir.normalize();if(*(s32*)(p+0x25c)!=0){*(f32*)(p+0x3c)=lbl_8053D8E4*dir.x;*(f32*)(p+0x40)=lbl_8053D8E4*dir.y;}else{*(f32*)(p+0x3c)=lbl_8053D8E8*dir.x;*(f32*)(p+0x40)=lbl_8053D8E8*dir.y;}
}
*(s32*)(p+0x174)=0;*(s32*)(p+0x26c)=*(s32*)(p+0x264);*(s32*)(p+0x230)=1;
}
break;
case 1:
if(fn_8022BC38(*(s32*)(p+0x90),*(s32*)(p+4),&pos)==1&&(fn_8022D75C(idx)!=1||(GetPlayerFormation(*(s32*)(p+0x90))==4&&idx!=*(s32*)(p+0x90)))){
JGeometry::TVec2<f32> dir;
f32* v=(f32*)GetPlayerPosition(*(s32*)(p+0x90));dir=*(JGeometry::TVec2<f32>*)(v)-*(JGeometry::TVec2<f32>*)(p+0xc);
if(p[0x260]==1){p[0x11c]=0;}
else if(dir.squared()<lbl_8053D8EC){(*(JGeometry::TVec3<f32>*)(p+0xc))=*(JGeometry::TVec3<f32>*)GetPlayerPosition(*(s32*)(p+0x90));(*(f32*)(p+0x14))=0.0f;p[0x260]=1;}
else{dir.normalize();if(*(s32*)(p+0x25c)!=0&&p[0x261]==0){*(f32*)(p+0x3c)=lbl_8053D8E4*dir.x;*(f32*)(p+0x40)=lbl_8053D8E4*dir.y;}else{*(f32*)(p+0x3c)=lbl_8053D8E8*dir.x;*(f32*)(p+0x40)=lbl_8053D8E8*dir.y;}}
}else{
JGeometry::TVec2<f32> dir;
if(*(s32*)(p+0x26c)>0){dir=*(JGeometry::TVec2<f32>*)(p+(*(s32*)(p+0x26c)-1)*0x18+0x27c)-*(JGeometry::TVec2<f32>*)(p+0xc);}
else if(*(s32*)(p+0x270)<*(s32*)(p+0x268)){dir=*(JGeometry::TVec2<f32>*)(p+*(s32*)(p+0x270)*0x18+0x2f4)-*(JGeometry::TVec2<f32>*)(p+0xc);}
else{
s32 room=*(s32*)(p+4);
if(room!=GetPlayerRoom(idx))break;
f32* v=(f32*)GetPlayerPosition(idx);dir=*(JGeometry::TVec2<f32>*)(v)-*(JGeometry::TVec2<f32>*)(p+0xc);
}
dir.normalize();if(*(s32*)(p+0x25c)>0&&p[0x261]==0){*(f32*)(p+0x3c)=lbl_8053D8E4*dir.x;*(f32*)(p+0x40)=lbl_8053D8E4*dir.y;}else{*(f32*)(p+0x3c)=lbl_8053D8E8*dir.x;*(f32*)(p+0x40)=lbl_8053D8E8*dir.y;}
if((*(s32*)(p+0x264)>0&&*(s32*)(p+0x26c)>0)||(*(s32*)(p+0x268)>0&&*(s32*)(p+0x270)<*(s32*)(p+0x268))){
u8 used=1;
u8* rec;
if(*(s32*)(p+0x264)>0&&*(s32*)(p+0x26c)>0)rec=p+(*(s32*)(p+0x26c)-1)*0x18+0x274;
else{used=0;rec=p+*(s32*)(p+0x270)*0x18+0x2ec;}
if((f32)__fabs(*(f32*)(rec+8)-(*(f32*)(p+0xc)))<=lbl_8053D8FC&&(f32)__fabs(*(f32*)(rec+12)-(*(f32*)(p+0x10)))<=lbl_8053D8FC){
JGeometry::TVec3<f32> target(0.0f,0.0f,0.0f);target.x=*(f32*)rec;target.y=*(f32*)(rec+4);
*(s32*)(p+4)=*(s32*)(rec+16);(*(JGeometry::TVec3<f32>*)(p+0xc))=target;
if(used==1)--*(s32*)(p+0x26c);else++*(s32*)(p+0x270);
}
}
}
Bome_CheckPlayerHit((char*)p);
break;
}
JGeometry::TVec3<f32> draw((*(f32*)(p+0xc)),(*(f32*)(p+0x10))-(*(f32*)(p+0x14)),0.0f);
Camera_AddFocusPoint(*(void**)(gGraphicsMgr+0x24),&draw);
if(*(s32*)(p+0x234)>0)--*(s32*)(p+0x234);
if(*(s32*)(p+0x238)>0)--*(s32*)(p+0x238);
if(*(s32*)(p+0x23c)>0)--*(s32*)(p+0x23c);
if(*(s32*)(p+0x240)>0)--*(s32*)(p+0x240);
if(*(s32*)(p+0x244)!=0){--*(s32*)(p+0x258);if(*(s32*)(p+0x258)<=0)p[0x11c]=0;}
if(*(s32*)(p+0x234)==0){++*(s32*)(p+0x250);*(s32*)(p+0x250)&=3;*(s32*)(p+0x234)=2;if(*(s32*)(p+0x250)==0)Actor_PlaySound(p,0x3008d,0);}
if(!((u8(*)(void*,f32,s32))IsOutsideAreaBounds)(p+0xc,0.0f,*(s32*)(p+4)))fn_802A20F0(lbl_8053AC98,p+0xc,*(s32*)(p+0x90),*(s32*)(p+4),0,0);
}

// Bome (boomerang) init: decodes the spawn param (owner player, throw direction, fast flag),
// resets the flight path to the start position, and launches it along the throw direction.
extern "C" void Bome_Init(char* this_) {
    BomeMovement* bome = (BomeMovement*)this_;
    char* target;
    s32 i;
    JGeometry::TVec2<f32> dir;

    *(s32*)(this_ + 0x98) = (*(u32*)(this_ + 0x90) >> 4) & 7; // direction index
    bome->fast = (*(u32*)(this_ + 0x90) >> 8) & 1;
    *(u32*)(this_ + 0x90) = *(u32*)(this_ + 0x90) & 3; // owner player
    *(f32*)(this_ + 0x80) = -4.0f;
    *(f32*)(this_ + 0x84) = -4.0f;
    *(f32*)(this_ + 0x88) = 4.0f;
    *(f32*)(this_ + 0x8c) = 4.0f;
    bome->returning = 0;
    bome->unk248 = 0;
    bome->unk24C = 0;
    bome->timers[0] = 0;
    bome->timers[1] = 0;
    bome->timers[2] = 0;
    bome->timers[3] = 0;
    bome->path[0].start.x = bome->mPos.x;
    bome->path[0].start.y = bome->mPos.y;
    bome->path[0].startRoom = bome->mRoom;
    bome->path[1].start.x = bome->mPos.x;
    bome->path[1].start.y = bome->mPos.y;
    bome->path[1].startRoom = bome->mRoom;
    bome->path[2].start.x = bome->mPos.x;
    bome->path[2].start.y = bome->mPos.y;
    bome->path[2].startRoom = bome->mRoom;
    bome->path[3].start.x = bome->mPos.x;
    bome->path[3].start.y = bome->mPos.y;
    bome->path[3].startRoom = bome->mRoom;
    bome->path[4].start.x = bome->mPos.x;
    bome->path[4].start.y = bome->mPos.y;
    bome->path[4].startRoom = bome->mRoom;
    target = this_;
    for (i = 0; i < 5; i++) {
        f32* playerPos = (f32*)GetPlayerPosition(*(s32*)(this_ + 0x90));
        *(f32*)(target + 0x2f4) = playerPos[0]; // targetPath[i].end
        *(f32*)(target + 0x2f8) = playerPos[1];
        *(s32*)(target + 0x300) = GetPlayerRoom(*(s32*)(this_ + 0x90)); // targetPath[i].endRoom
        target += sizeof(BomePath);
    }
    bome->pathCount = 0;
    bome->targetCount = 0;
    bome->pathIndex = 0;
    bome->targetIndex = 0;
    bome->spinFrame = 0;
    bome->targetVelocity.z = 0.0f;
    bome->targetVelocity.y = 0.0f;
    bome->targetVelocity.x = 0.0f;
    bome->mVel.z = 0.0f;
    bome->mVel.y = 0.0f;
    bome->mVel.x = 0.0f;
    Bome_GetWallBounds(this_, this_ + 0xc, *(s32*)(this_ + 4), this_ + 0x370);
    dir.x = JMASSin(Bome_DirectionAngles[*(s32*)(this_ + 0x98)]) * 1000.0f;
    dir.y = JMASCos(Bome_DirectionAngles[*(s32*)(this_ + 0x98)]) * 1000.0f;
    dir.normalize();
    if (bome->fast != 0) {
        bome->mVel.x = 9.0f * dir.x;
        bome->mVel.y = 9.0f * dir.y;
    } else {
        bome->mVel.x = 6.0f * dir.x;
        bome->mVel.y = 6.0f * dir.y;
    }
    *(s16*)(this_ + 0x94) = 0;
    bome->timers[2] = 4;
    if (*(s32*)(this_ + 0x98) > 3) { // diagonal throws go a bit faster
        bome->mVel.x *= 1.2f;
        bome->mVel.y *= 1.2f;
    }
    bome->hitWall = 0;
    bome->caught = 0;
    bome->unk261 = 0;
    bome->lifeTimer = 300;
    *(s32*)(this_ + 0x180) = 60;
    *(f32*)(this_ + 0x184) = 80.0f;
    bome->state = 0;
}

