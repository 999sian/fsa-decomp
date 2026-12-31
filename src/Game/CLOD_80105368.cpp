// CLOD_80105368: .text 0x80105368-0x80105DD4 (actor CLOD)
// Function bodies adapted from EverydaySimpleDev/FSA-Decomp (CC0).
#include "Game/RegionalOffsets.h"
#include "types.h"
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JGeometry/Box.h"
#include "JSystem/JMath/JMath.h"
extern "C" void v03__5ActorFv(void*);
extern "C" u8* GetAreaManager(void);
extern "C" s32 CLOD_IsPlayerRiding(char*,s32);
extern "C" void Players_RegisterArea(f32*,s32,s32);
extern "C" u8 isRoomSwitchSet(void*,s32);
extern "C" void fn_800FE3EC(void*,s32,JGeometry::TVec3f*,s32);
extern "C" u8 Rail_CollectNodeIndicesByRoom(void*,s32,s32,s32);
extern "C" s32 RailRing_CalcVelocity(void*,JGeometry::TVec3f*,JGeometry::TVec3f*,s32*,s32*,s32,f32);
extern "C" u32 fn_800FE21C(void*,u8);
extern "C" u8 fn_8022D75C(s32);
extern "C" u8 Players_GetField_0x454(s32);
extern "C" JGeometry::TVec3f* GetPlayerPosition(s32);
extern "C" void Player_ApplyPlatformMove(s32,JGeometry::TVec3f*);
extern "C" void fn_801D1C18(void*);
extern const f32 lbl_8053C240;
extern const f32 lbl_8053C234;

extern "C" void v06__5ActorFv(void* this_);
extern "C" void Sprite_DrawTexture(void* mgr, JGeometry::TVec3f* pos, s32 id, void* out);
extern char* gGraphicsMgr;
extern const f32 lbl_8053C23C;
extern "C" void __ct__5ActorFv(void* this_);
extern "C" void fn_801D267C(void* anim);
extern void* lbl_8049CBE0[];
extern const f32 lbl_8053C228;
extern "C" void v01__5ActorFv(void* this_);
extern "C" void AnmSeqCtrl_SetSequenceTable(void* anim, void* arg, s32 n);
extern "C" void AnmSeqCtrl_SetSeq(void* anim, s32 a, s32 b, s32 c);
extern "C" void AnmSeqCtrl_SetFrame(void* anim, f32 scale);
extern u8 lbl_80539EC0;
extern char* gGameContext;
extern const char* lbl_8049CBB0[][4];
extern const f32 lbl_8053C250;
extern const f32 lbl_8053C254;
extern const f32 lbl_8053C258;
extern const f32 lbl_8053C25C;
extern const f32 lbl_8053C260;
extern const f32 lbl_8053C264;
extern const f32 lbl_8053C268;
extern const f32 lbl_8053C26C;
class CLOD_ResMgr {
public:
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void* vf18(u32 type, const char* name);
};

extern "C" void fn_80105654(char* p) {
    v06__5ActorFv(p);
    p[0x325] = -1;
    s32 idx = *(s32*)(p + 0x390);
    JGeometry::TVec3f pos = *(JGeometry::TVec3f*)(p + 0xc);
    if (*(s32*)(p + 0x36c) == 2) {
        pos.y -= lbl_8053C23C;
    }
    s32 id = ((s32*)(p + 0x2f8))[idx];
    if (*(s32*)(p + 0x4) < 8) {
        Sprite_DrawTexture(*(void**)(gGraphicsMgr + 0x20), &pos, id, p + 0x308);
    }
}

// CLOD update: disappears once its room switch is set; otherwise follows its
// path (state 0: start path, 1: move along it, 2: pause 60 frames at the end),
// carries every player riding it by its movement, and steps its animation.
// Fields: 0x354 path id, 0x358 speed level, 0x360 timer, 0x364 start node,
// 0x368 vanish switch, 0x370 state, 0x374 animation.
extern "C" void CLOD_Update(char* clod) {
    v03__5ActorFv(clod);
    s32 room = *(s32*)(clod+4);
    u8* flags = GetAreaManager() + 0x10000;
    if(flags[room+0x31df]) {
        JGeometry::TBox2f box;
        box.set(*(JGeometry::TBox2f*)(clod+0x60));
        box.addPos(*(JGeometry::TVec2f*)(clod+0xc));
        Players_RegisterArea((f32*)&box,*(s32*)(clod+4),*(s32*)(clod+0x198));
    }
    s32 vanishSwitch=*(s32*)(clod+0x368);
    if(vanishSwitch>0 && isRoomSwitchSet(GetAreaManager(),vanishSwitch)) {
        clod[0x11c]=0;
        return;
    }
    JGeometry::TVec3f vel;
    switch(*(s32*)(clod+0x370)) {
    case 0:
        if(*(s32*)(clod+0x354)>0) {
            JGeometry::TVec3f pos=*(JGeometry::TVec3f*)(clod+0xc);
            fn_800FE3EC(clod+0x230,*(s32*)(clod+0x354),&pos,*(s32*)(clod+4));
            if(*(s32*)(clod+0x354)>0 && *(s32*)(clod+0x364)>0) {
                u8 nodeCount=Rail_CollectNodeIndicesByRoom(clod+0x230,-1,0,0);
                s32 startNode=*(s32*)(clod+0x364);
                if(startNode<=nodeCount) {
                    u8 node=startNode;
                    if(node < *(u8*)(clod+0x232)) *(u8*)(clod+0x233)=node;
                }
            }
            *(s32*)(clod+0x360)=0;
            *(s32*)(clod+0x370)=1;
        }
        break;
    case 1:
        if(*(s32*)(clod+0x354)>0) {
            vel.set(lbl_8053C228,lbl_8053C228,lbl_8053C228);
            s32 room=*(s32*)(clod+4);
            s32 out;
            f32 speed=lbl_8053C240 * *(s32*)(clod+0x358)+lbl_8053C234;
            JGeometry::TVec3f pos=*(JGeometry::TVec3f*)(clod+0xc);
            s32 reachedNode=RailRing_CalcVelocity(clod+0x230,&pos,&vel,&room,&out,0x200, speed);
            *(f32*)(clod+0x3c)=vel.x;
            *(f32*)(clod+0x40)=vel.y;
            *(f32*)(clod+0x44)=vel.z;
            *(JGeometry::TVec3f*)(clod+0xc)+=*(JGeometry::TVec3f*)(clod+0x3c);
            if(reachedNode && fn_800FE21C(clod+0x230,0xff)) {
                *(s32*)(clod+0x360)=0;
                *(f32*)(clod+0x44)=lbl_8053C228;
                *(f32*)(clod+0x40)=lbl_8053C228;
                *(f32*)(clod+0x3c)=lbl_8053C228;
                *(s32*)(clod+0x370)=2;
            }
        }
        break;
    case 2:
        ++*(s32*)(clod+0x360);
        if(*(s32*)(clod+0x360)>=60) {
            *(s32*)(clod+0x360)=0;
            *(s32*)(clod+0x370)=1;
        }
        break;
    }
    for(s32 player=0;player<4;player++) {
        if((u8)CLOD_IsPlayerRiding(clod,player) && !fn_8022D75C(player) && !Players_GetField_0x454(player)) {
            if(GetPlayerPosition(player)->z>lbl_8053C228) continue;
            {
                JGeometry::TVec3f push;
                JGeometry::TVec3f moved=*(JGeometry::TVec3f*)(clod+0xc);
                moved-=*(JGeometry::TVec3f*)(clod+0x18);
                push=moved;
                Player_ApplyPlatformMove(player,&push);
            }
        }
    }
    fn_801D1C18(clod+0x374);
}

extern "C" void fn_80105A34(char* p) {
    v01__5ActorFv(p);
    *(s32*)(p + 0x354) = *(s32*)(p + 0x90) & 0xFF;
    *(s32*)(p + 0x358) = (*(s32*)(p + 0x90) >> 12) & 0x1F;
    *(s32*)(p + 0x36c) = (*(s32*)(p + 0x90) >> 17) & 0x1F;
    *(s32*)(p + 0x364) = (*(s32*)(p + 0x90) >> 22) & 0x1F;
    *(s32*)(p + 0x368) = (*(s32*)(p + 0x90) >> 22) & 0x1F;
    *(u32*)(p + 0x35c) = (u32)*(s32*)(p + 0x90) >> 27;
    for (s32 i = 0; i < 4; i++) {
        *(void**)(p + i * 4 + 0x2f8) = (*(CLOD_ResMgr**)(gGameContext + GAME_UI_ARCHIVE))->vf18(0x3f3f3f3f, lbl_8049CBB0[*(s32*)(p + 0x36c)][i]);
    }
    switch (*(s32*)(p + 0x36c)) {
    case 1:
        *(f32*)(p + 0x60) = lbl_8053C250;
        *(f32*)(p + 0x64) = lbl_8053C250;
        *(f32*)(p + 0x68) = lbl_8053C254;
        *(f32*)(p + 0x6c) = lbl_8053C254;
        break;
    case 2:
        *(f32*)(p + 0x60) = lbl_8053C258;
        *(f32*)(p + 0x64) = lbl_8053C25C;
        *(f32*)(p + 0x68) = lbl_8053C260;
        *(f32*)(p + 0x6c) = lbl_8053C264;
        break;
    case 0:
    default:
        *(f32*)(p + 0x60) = lbl_8053C268;
        *(f32*)(p + 0x64) = lbl_8053C268;
        *(f32*)(p + 0x68) = lbl_8053C26C;
        *(f32*)(p + 0x6c) = lbl_8053C26C;
        break;
    }
    *(f32*)(p + 0x70) = *(f32*)(p + 0x60);
    *(f32*)(p + 0x74) = *(f32*)(p + 0x64);
    *(f32*)(p + 0x78) = *(f32*)(p + 0x68);
    *(f32*)(p + 0x7c) = *(f32*)(p + 0x6c);
    *(f32*)(p + 0x80) = *(f32*)(p + 0x60);
    *(f32*)(p + 0x84) = *(f32*)(p + 0x64);
    *(f32*)(p + 0x88) = *(f32*)(p + 0x68);
    *(f32*)(p + 0x8c) = *(f32*)(p + 0x6c);
    AnmSeqCtrl_SetSequenceTable(p + 0x374, &lbl_80539EC0, 1);
    AnmSeqCtrl_SetSeq(p + 0x374, 0, 2, 0);
    AnmSeqCtrl_SetFrame(p + 0x374, lbl_8053C228);
}

extern "C" void* fn_80105BEC(char* p) {
    __ct__5ActorFv(p);
    *(void**)p = lbl_8049CBE0;
    *(s32*)(p + 0x318) = -1;
    *(s32*)(p + 0x31c) = -1;
    for (s32 i = 0; (u8)i < 0x10; i += 8) {
        p[(u8)(i + 0) + 0x308] = i + 0;
        p[(u8)(i + 1) + 0x308] = i + 1;
        p[(u8)(i + 2) + 0x308] = i + 2;
        p[(u8)(i + 3) + 0x308] = i + 3;
        p[(u8)(i + 4) + 0x308] = i + 4;
        p[(u8)(i + 5) + 0x308] = i + 5;
        p[(u8)(i + 6) + 0x308] = i + 6;
        p[(u8)(i + 7) + 0x308] = i + 7;
    }
    *(s32*)(p + 0x318) = -1;
    *(s32*)(p + 0x31c) = 0;
    *(s32*)(p + 0x320) = 0;
    p[0x324] = 0;
    p[0x325] = 0;
    p[0x326] = 0;
    p[0x327] = 1;
    p[0x328] = 1;
    p[0x329] = 0;
    p[0x32a] = 0;
    p[0x32b] = 0;
    p[0x32c] = 0;
    p[0x32d] = 0;
    p[0x32e] = 1;
    *(s32*)(p + 0x330) = 3;
    p[0x334] = 1;
    p[0x335] = 0;
    p[0x336] = 0;
    *(s32*)(p + 0x338) = -1;
    *(s32*)(p + 0x33c) = 0;
    *(s32*)(p + 0x340) = 2;
    *(f32*)(p + 0x344) = lbl_8053C228;
    *(f32*)(p + 0x348) = lbl_8053C228;
    *(f32*)(p + 0x34c) = lbl_8053C228;
    *(f32*)(p + 0x350) = lbl_8053C228;
    *(s32*)(p + 0x354) = 0;
    *(s32*)(p + 0x358) = 0;
    *(s32*)(p + 0x35c) = -1;
    *(s32*)(p + 0x360) = 0;
    *(s32*)(p + 0x364) = 0;
    *(s32*)(p + 0x368) = 0;
    *(s32*)(p + 0x36c) = 0;
    *(s32*)(p + 0x370) = 0;
    fn_801D267C(p + 0x374);
    *(s32*)(p + 0x2f8) = 0;
    *(s32*)(p + 0x2fc) = 0;
    *(s32*)(p + 0x300) = 0;
    *(s32*)(p + 0x304) = 0;
    return p;
}

// ---- from Game/fn_80105368_dtor.cpp

extern "C" void __dt__5ActorFv(void* this_, int flag);
#ifndef dtor_80084580
#define dtor_80084580(p) (::operator delete(p))
#endif
extern void* lbl_8049CBE0[];
extern void* lbl_8049CC34[];

extern "C" void* fn_80105368(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        char* p = (char*)this_;
        *(void**)p = lbl_8049CBE0;
        if (p + 0x374 != 0) {
            if (p + 0x398 != 0) {
                *(void**)(p + 0x398) = lbl_8049CC34;
            }
        }
        __dt__5ActorFv(this_, 0);
        if (freeFlag > 0) {
            dtor_80084580(this_);
        }
    }
    return this_;
}

extern "C" s32 GetPlayerRoom(s32 arg);
extern "C" u8* GetAreaManager(void);
extern "C" u8 Player_CheckAreaByIndex(s32 arg, f32* box, f32 zero, s32 id, s32 flag);
extern "C" void Players_MarkPlatformContact(s32 arg);
extern "C" void Players_GetCollisionProbePosition(s32 arg, s32 idx, JGeometry::TVec3f* out);
extern const f32 lbl_8053C22C;
extern const f32 lbl_8053C230;
extern const f32 lbl_8053C234;
extern const f32 lbl_8053C238;
static inline f32 clod_sqrtf(f32 x) { // same shape as JGeometry::TUtilf::sqrt, on this file's literals
    if (x <= lbl_8053C228) {
        return x;
    }
    f32 y = __frsqrte(x);
    y = lbl_8053C234 * y * (lbl_8053C238 - (x * (y * y)));
    return x * y;
}
// Check whether `playerIndex` is standing on this cloud platform. In side-scrolling rooms
// (AreaManager flag 0x131df + room), tests the cloud's world bounding box (expanded 2 units upward)
// via Player_CheckAreaByIndex; in top-down rooms, tests the player's 8 foot sample points (Players_GetCollisionProbePosition) against
// the local bounding box. On hit, notifies the player's platform state (Players_MarkPlatformContact) and returns 1.
extern "C" s32 CLOD_IsPlayerRiding(char* actorRaw, s32 playerIndex) {
    struct ClodActor {
        /* 0x00 */ u8 pad0[0x4];
        /* 0x04 */ s32 room;
        /* 0x08 */ u8 pad8[0x4];
        /* 0x0c */ JGeometry::TVec3f pos;
        /* 0x18 */ u8 pad18[0x60 - 0x18];
        /* 0x60 */ f32 bounds[4];
    };
    enum {
        PLAYER_SAMPLE_POINT_COUNT = 8
    };
    ClodActor* clod = (ClodActor*)actorRaw;

    if (playerIndex < 0) {
        return 0;
    }
    s32 playerRoom = GetPlayerRoom(playerIndex);
    s32 room = clod->room;
    if (room != playerRoom) {
        return 0;
    }
    f32 box[4];
    box[0] = clod->bounds[0];
    box[1] = clod->bounds[1];
    box[2] = clod->bounds[2];
    box[3] = clod->bounds[3];
    // Side-scrolling room flag table at AreaManager + 0x131df.
    u8* sideScrollFlagsHigh = (u8*)GetAreaManager() + 0x10000;
    if (sideScrollFlagsHigh[room + 0x31df] != 0) {
        box[0] += clod->pos.x;
        box[1] += clod->pos.y;
        box[2] += clod->pos.x;
        box[3] += clod->pos.y;
        box[1] -= lbl_8053C22C; // extend top edge by 2.0f
        if (Player_CheckAreaByIndex(playerIndex, box, lbl_8053C228, clod->room, 0)) {
            Players_MarkPlatformContact(playerIndex);
            return 1;
        }
        return 0;
    }
    f32 radToShortAngle;
    f32 zero;
    zero = lbl_8053C228;
    radToShortAngle = lbl_8053C230;
    for (s32 sampleIndex = 0; sampleIndex < PLAYER_SAMPLE_POINT_COUNT; sampleIndex++) {
        JGeometry::TVec3f sampleOffset;
        Players_GetCollisionProbePosition(playerIndex, sampleIndex, &sampleOffset);
        sampleOffset -= clod->pos;
        sampleOffset.z = zero;
        f32 angleRad = JMath::atanTable_.atan2_(sampleOffset.y, sampleOffset.x);
        s32 shortAngle = angleRad * radToShortAngle;
        f32 distance = clod_sqrtf(sampleOffset.x * sampleOffset.x + sampleOffset.y * sampleOffset.y);
        sampleOffset.z = zero;
        sampleOffset.x = distance * JMath::sincosTable_.mTable[(u16)shortAngle >> 5].second;
        sampleOffset.y = distance * JMath::sincosTable_.mTable[(u16)shortAngle >> 5].first;
        u8 inside = 0;
        if (sampleOffset.x >= box[0] && sampleOffset.y >= box[1] && sampleOffset.x < box[2] && sampleOffset.y < box[3]) {
            inside = 1;
        }
        if (inside) {
            Players_MarkPlatformContact(playerIndex);
            return 1;
        }
    }
    return 0;
}

// ---- from Game/dtor_80105D80.cpp

#ifndef dtor_80084580
#define dtor_80084580(p) (::operator delete(p))
#endif
extern void* lbl_8049CC34[];

extern "C" void* __dt__7AnimSubFv(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        char* p = (char*)this_;
        if (p + 0x24 != 0) {
            *(void**)(p + 0x24) = lbl_8049CC34;
        }
        if (freeFlag > 0) {
            dtor_80084580(this_);
        }
    }
    return this_;
}
