#include "Game/RegionalOffsets.h"
#include "types.h"
#include "JSystem/JMath/Inline.h"
#include "JSystem/JGeometry/Vec.h"

class SobResMgr {
public:
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void* vf18(u32 type, const char* name);
};

struct Actor;


extern "C" char lbl_804AB5D8[];
extern "C" void __dt__5ActorFv(Actor*, s32);
extern "C" Actor* fn_80328D6C(Actor* param_1, s16 param_2)
{
    if (param_1 != 0) {
        *(void**)param_1 = lbl_804AB5D8;
        __dt__5ActorFv(param_1, 0);
        if (param_2 > 0) {
            operator delete(param_1);
        }
    }
    return param_1;
}

extern "C" void Map_DrawSpriteFrame(void*, void*, void*, s32, f32, f32, s32);
extern "C" void Actor_SyncSpriteToGba(void*, s32, void*, s32, s32, s32, s32, s32, s32, s32);
extern "C" u8* gGameContext;
extern "C" u8* gGraphicsMgr;
extern "C" const f32 lbl_80541CE0;
extern "C" const char lbl_80471918[];
extern "C" void fn_80328DCC(u8* this_) {
    if (*(s32*)(this_ + 4) < 8) {
        SobResMgr* mgr = *(SobResMgr**)(gGameContext + GAME_UI_ARCHIVE);
        void* res = mgr->vf18('SOB ', lbl_80471918);
        Map_DrawSpriteFrame(*(void**)(gGraphicsMgr + 0x20), this_ + 0xC, res, 0x17A, lbl_80541CE0, lbl_80541CE0, 0);
    }
    Actor_SyncSpriteToGba(*(void**)(this_ + 0x198), *(s32*)(this_ + 4), this_ + 0xC, 0x17A, 0, 2, -1, 0, 0, 0);
}

extern "C" const f32 lbl_80541CE4;
extern "C" const f32 lbl_80541CE8;
extern "C" const f32 lbl_80541CEC;
extern "C" const f32 lbl_80541CF0;
extern "C" const f32 lbl_80541CF4;
extern "C" const f32 lbl_80541CF8;
extern "C" const f32 lbl_80541CFC;
extern "C" const f32 lbl_80541D00;
extern "C" u8 Actor_ResolveTerrainCollision(Actor* a, f32* out, u32 c);
extern "C" u8 Player_IsEnabled(s32 idx);
extern "C" u8 Player_IsBeingCarried(s32 idx);
extern "C" void* GetPlayerPosition(s32 idx);
extern "C" u8 fn_8023B190(s32 idx, f32* rect, s32 room);
extern "C" u8 HitPlayerGroup(s32 idx, s32 hit, f32* dst, s32 a3);
extern "C" void fn_802399D8(s32 idx, f32* rect, s32 room, s32 handle);
extern "C" u8 fn_80239718(s32 idx, s32 handle);
extern "C" void* GetAreaManager(void);
extern "C" void AreaManager_ShakeRoom(void* mgr, s32 room, s32 zero, f32 a, f32 b);
extern "C" s32 Actor_PlaySound(Actor* a, u32 code, u32 z);
#pragma opt_propagation off
// Crushing block: idle (0) until a player comes near in x, then falls (1), hurting players it
// lands on; when it hits the ground or a player it shakes the room and waits 100 frames (2),
// then rises back to its home height (3). Players standing on it ride along (0x238 + player).
extern "C" void CrushBlock_Update(Actor* this_) {
    BOOL landed;
    s32 i;
    u8 hitPlayer = 0;
    u8* self = (u8*)this_;
    Vec* pos = (Vec*)(self + 0xC);
    Vec* vel = (Vec*)(self + 0x3C);
    f32 box[4];
    f32 hitPos[2];

    f32 y = pos->y;
    f32 x = pos->x;
    box[0] = *(f32*)(self+0x60);
    box[1] = *(f32*)(self+0x64);
    box[2] = *(f32*)(self+0x68);
    box[3] = *(f32*)(self+0x6c);
    box[0] += x; box[1] += y; box[2] += x; box[3] += y;
    self[0x238] = 0;
    self[0x239] = 0;
    self[0x23A] = 0;
    self[0x23B] = 0;
    JMathInlineVEC::PSVECAdd(pos, vel, pos);
    landed = Actor_ResolveTerrainCollision(this_, 0, 0);
    for (i=0;i<4;i++) {
        if (Player_IsEnabled(i) && !Player_IsBeingCarried(i)) {
            if (((f32*)GetPlayerPosition(i))[1] > pos->y &&
                pos->x - lbl_80541CE4 < ((f32*)GetPlayerPosition(i))[0] &&
                lbl_80541CE4 + pos->x > ((f32*)GetPlayerPosition(i))[0] &&
                *(s32*)(self+0x230)==1 && !landed &&
                fn_8023B190(i,box,*(s32*)(self+4))) {
                f32 t = lbl_80541CE8;
                f32 right = box[2];
                f32 bottom = box[3];
                hitPos[0]=t*(box[0]-right)+right;
                hitPos[1]=t*(box[1]-bottom)+bottom;
                HitPlayerGroup(i,*(s32*)(self+0x114),hitPos,0x14);
                if (!hitPlayer) hitPlayer=1;
            }
            fn_802399D8(i,box,*(s32*)(self+4),*(s32*)(self+0x198));
            self[0x238+i]=fn_80239718(i,*(s32*)(self+0x198));
        }
        if (*(s32*)(self+0x230)==0) {
            if (pos->x-lbl_80541CEC < ((f32*)GetPlayerPosition(i))[0] &&
                lbl_80541CEC+pos->x > ((f32*)GetPlayerPosition(i))[0]) *(s32*)(self+0x230)=1;
        }
    }
    switch (*(s32*)(self+0x230)) {
    case 0: break;
    case 1:
        if (landed || hitPlayer == 1) {
            AreaManager_ShakeRoom(GetAreaManager(),*(s32*)(self+4),0,lbl_80541CF0,lbl_80541CF4);
            Actor_PlaySound(this_,0x3000f,0);
            *(s32*)(self+0x230)=2; *(s32*)(self+0x234)=100;
        }
        break;
    case 2:
        --*(s32*)(self+0x234);
        if (*(s32*)(self+0x234)<=0) *(s32*)(self+0x230)=3;
        break;
    case 3:
        if (pos->y <= *(f32*)(self+0x240)) {
            pos->y=*(f32*)(self+0x240); *(s32*)(self+0x230)=0;
        }
        break;
    }
    if (*(s32*)(self + 0x230) == 1) {
        if (vel->y < lbl_80541CF8) {
            vel->y = vel->y + lbl_80541CFC;
        }
    } else if (*(s32*)(self + 0x230) == 3) {
        vel->y = lbl_80541D00;
    } else {
        vel->y = lbl_80541CF4;
    }
}
#pragma opt_propagation reset
extern "C" const f32 lbl_80541D04;
extern "C" const f32 lbl_80541D08;
extern "C" const f32 lbl_80541D0C;
extern "C" void fn_803291D4(u8* p) {
    *(s32*)(p + 0x108) = 10000;
    *(JGeometry::TVec3f*)(p + 0x23C) = *(JGeometry::TVec3f*)(p + 0xC);
    *(s32*)(p + 0x230) = 0;
    *(s32*)(p + 0x234) = 0;
    *(u8*)(p + 0x238) = 0;
    *(u8*)(p + 0x239) = 0;
    *(u8*)(p + 0x23A) = 0;
    *(u8*)(p + 0x23B) = 0;
    *(s32*)(p + 0x114) = 4;
    *(f32*)(p + 0x80) = lbl_80541D04;
    *(f32*)(p + 0x84) = lbl_80541D08;
    *(f32*)(p + 0x88) = lbl_80541CE4;
    *(f32*)(p + 0x8C) = lbl_80541D0C;
    *(f32*)(p + 0x60) = lbl_80541D04;
    *(f32*)(p + 0x64) = lbl_80541D08;
    *(f32*)(p + 0x68) = lbl_80541CE4;
    *(f32*)(p + 0x6C) = lbl_80541CE4;
}
#include "JSystem/JAudio/JASFakeMatchFSA.h"
