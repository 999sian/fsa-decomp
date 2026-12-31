#include "Game/esd/types.h"
#include "JSystem/JGeometry/Vec.h"

struct ActorGroups80204638 {
    u8 flags;
    u8* actors[10][2];

    ActorGroups80204638() : flags(0) {}
};

struct TzokManager : ActorGroups80204638 {
    s32 count;
    JGeometry::TVec3f positions[10];

    TzokManager() : count(0) {
        flags = 0;
        actors[0][1] = actors[0][0] = NULL;
        actors[1][1] = actors[1][0] = NULL;
        actors[2][1] = actors[2][0] = NULL;
        actors[3][1] = actors[3][0] = NULL;
        actors[4][1] = actors[4][0] = NULL;
        actors[5][1] = actors[5][0] = NULL;
        actors[6][1] = actors[6][0] = NULL;
        actors[7][1] = actors[7][0] = NULL;
        actors[8][1] = actors[8][0] = NULL;
        actors[9][1] = actors[9][0] = NULL;
    }
};

extern "C" void* TzokManager_Get(void)
{
    static TzokManager manager;
    return &manager;
}

#pragma exceptions off
#include "Game/SinitPoolChain.h"
#pragma exceptions on

extern "C" u8 fn_80204D44(u8* param_1);
extern "C" int __float_max[];
extern "C" u8 Vec2_PushAwayFromPoint(void* a, void* b, f32* c, f32 x, f32 y);
#pragma fp_contract off
static inline s32 findNearestPosition(u8* self, f32* pos) {
    s32 count = *(volatile s32*)(self + 0x54);
    s32 idx = 0;
    if (count > 1) {
        f32 best = *(f32*)__float_max;
        u8* p;
        s32 i;
        for (i = 0, p = self; i < count; p += 0xc, i++) {
            f32 dy = *(f32*)(p + 0x5c) - pos[1];
            f32 dx = *(f32*)(p + 0x58) - pos[0];
            f32 d = dx * dx + dy * dy;
            if (d < best) {
                best = d;
                idx = i;
            }
        }
    }
    return idx;
}

extern "C" u8 fn_802046FC(u8* param_1, void* param_2, f32* param_3) {
    u8 ret;
    if (*(s32*)(param_1 + 0x54) >= 10) {
        return 0;
    }
    ret = 0;
    if (*(s32*)(param_1 + 0x54) >= 1) {
        JGeometry::TVec2<f32> local(param_3[0], param_3[1]);
        s32 idx = findNearestPosition(param_1, param_3);
        ret = Vec2_PushAwayFromPoint(param_1 + idx * 0xc + 0x58, param_2, &local.x, 20.0f, 0.5f);
        if (ret) {
            param_3[0] = local.x;
            param_3[1] = local.y;
        }
    }
    f32* q = (f32*)(param_1 + *(s32*)(param_1 + 0x54) * 0xc + 0x58);
    q[0] = param_3[0];
    q[1] = param_3[1];
    q[2] = param_3[2];
    *(s32*)(param_1 + 0x54) = *(s32*)(param_1 + 0x54) + 1;
    return ret;
}

// Defining this inline here keeps MWCC from emitting fn_80204834 before fn_802046FC.
static inline bool actorInsideBounds(const f32* rect, const f32* pos) {
    return pos[0] >= rect[0] && pos[1] >= rect[1] && pos[0] < rect[2] && pos[1] < rect[3];
}

extern "C" void fn_80204834(ActorGroups80204638* groups) {
    u8* actor;
    for (s32 i = 0; i < 10; i++) {
        for (s32 j = 0; j < 2; j++) {
            actor = groups->actors[i][j];
            if (actor != NULL) {
                actor[0x11c] = 0;
            }
        }
    }
}

extern "C" void* GetAreaManager(void);
extern "C" void fn_802048F4(u8* param_1) {
 u8** slot;
 u8* row;
 u8* p;
 s32 i;
 s32 j;
 u8* mgr=(u8*)GetAreaManager();
 i=0;
 row=param_1;
 for(;i<10;i++) {
  j=0;
  slot=(u8**)row;
  for(;j<2;j++) {
   p=slot[1];
   if(p!=NULL && p[0x11c]!=0 && *(s32*)(p+4)==0) {
    bool inside=actorInsideBounds((f32*)(mgr+0xcc),(f32*)(p+0xc));
    if(!inside && fn_80204D44(p)==0) p[0x11c]=0;
   }
   slot++;
  }
  row+=8;
 }
}

extern "C" void fn_802049E0(u8* param_1, u8* param_2) {
    u8** slot = (u8**)(param_1 + ((u32)param_2[0x34a] & 0xff) * 8 + 4);
    if (slot[0] == param_2) {
        slot[0] = 0;
        return;
    }
    if (slot[1] == param_2) {
        slot[1] = 0;
    }
}

extern "C" void fn_80204A20(u8* param_1, u8* param_2) {
    u8** slot = (u8**)(param_1 + ((u32)param_2[0x34a] & 0xff) * 8 + 4);
    if (slot[0] == 0) {
        slot[0] = param_2;
        if (slot[1] != 0 && fn_80204D44(slot[1])) {
            param_2[0x11c] = 0;
        }
    } else if (slot[1] == 0) {
        slot[1] = param_2;
        if (slot[0] != 0 && fn_80204D44(slot[0])) {
            param_2[0x11c] = 0;
        }
    }
}

extern "C" void fn_80204ABC(u8* param_1, u8 param_2) {
    if (param_2 == 0) {
        return;
    }
    *param_1 = 0;
    for (int i = 1; i <= 20; i++) {
        ((u32*)param_1)[i] = 0;
    }
}

