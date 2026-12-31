#include "types.h"
#include "JSystem/JAudio/JASFakeMatchFSA.h"
#include "JSystem/JGeometry.h"
#define GAME_ACTOR_USE_SDK_VEC
#include "Game/Actor.h"
#include "Game/Tzok.h"

extern void* lbl_804ACB40[];

extern "C" void __dt__5ActorFv(void* this_, int flag);
extern "C" void __dl__FPv(void* p);

extern "C" void* fn_80351EC4(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        *(void**)this_ = lbl_804ACB40;
        __dt__5ActorFv(this_, 0);
        if (freeFlag > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

extern "C" void fn_80351F24(void) {}

extern u8* gGraphicsMgr;
extern u8* gMsgMgr;
extern "C" void* GetActorPool(void);
extern "C" s32 ActorPool_FindNextOfType(void* pool, u32 type, s32 afterId);
extern "C" void* ActorPool_GetByHandle(void* reg, s32 id);
extern "C" char* GetAreaManager(void);
extern "C" bool isRoomSwitchSet(char* p, s32 bit);
extern "C" void Camera_AddFocusBox(void* a, void* b);
extern "C" void* TzokManager_Get(void);
static const f32 sTzokAreaHeightLimit = 8.0f;

static inline bool inArea(char* a, char* p) {
    f32 x = *(f32*)(a + 0xc);
    f32 y;
    bool in = false;
    if (x >= *(f32*)(p + 0x240) && (y = *(f32*)(a + 0x10)) >= *(f32*)(p + 0x244) &&
        x < *(f32*)(p + 0x248) && y < *(f32*)(p + 0x24c)) {
        in = true;
    }
    return in;
}
// Count eligible thieves in the area and update the remaining total and completion switch.
extern "C" void TzokArea_Update(TzokArea* area) {
    s32 id;
    TzokThief* thief;
    u8 enoughThieves;
    s32 switchId;

    area->thiefCount = 0;
    id = -1;
    do {
        do {
            id = ActorPool_FindNextOfType(GetActorPool(), 'TZOK', id);
            if (id < 0) {
                goto done;
            }
            thief = (TzokThief*)ActorPool_GetByHandle(GetActorPool(), id);
        } while (thief == NULL);
        if (area->room == thief->room &&
            (thief->position[2] < sTzokAreaHeightLimit || thief->hitTimer > 0) && thief->isHeld == 0 &&
            inArea((char*)thief, (char*)area) == true && !isRoomSwitchSet(GetAreaManager(), area->switchId))
        {
            thief->inCountingArea = 1;
            area->thiefCount = area->thiefCount + 1;
            continue;
        }
        thief->inCountingArea = 0;
    } while (true);

done:
    *(s32*)(gMsgMgr + 0x10c) = area->requiredCount - area->thiefCount;
    if (area->thiefCount > 0) {
        Camera_AddFocusBox(*(void**)(gGraphicsMgr + 0x24), area->bounds);
    }
    enoughThieves = area->thiefCount >= area->requiredCount;
    if (enoughThieves == 1 && !(u8)((Actor*)area)->v11()) {
        ((Actor*)area)->v10(0xff, 1);
        u8* completionFlag = (u8*)TzokManager_Get();
        *completionFlag = 1;
    }
    switchId = area->switchId;
    if (switchId > 0 && isRoomSwitchSet(GetAreaManager(), switchId) == true) {
        if ((u8)((Actor*)area)->v11() == 1) {
            ((Actor*)area)->v10(0xff, 0);
        }
    }
}

#pragma opt_propagation off
extern "C" void fn_80352160(void* this_) {
    u8* p = (u8*)this_;
    f32 x;
    f32 y;
    f32 scale;
    *(u32*)(p + 0x234) = *(u32*)(p + 0x90) & 0xff;
    *(u32*)(p + 0x23c) = (*(u32*)(p + 0x90) >> 22) & 31;
    *(u32*)(p + 0x238) = 0;
    scale = 16.0f;
    *(f32*)(p + 0xc) = scale * (f32)((s32)*(f32*)(p + 0xc) / 16);
    *(f32*)(p + 0x10) = scale * (f32)((s32)*(f32*)(p + 0x10) / 16);
    u32 w = *(u32*)(p + 0x90);
    y = (f32)((w >> 13) & 0x1f8);
    ((JGeometry::TBox2f*)(p + 0x60))->i.set(0.0f, 0.0f);
    x = (f32)((w >> 5) & 0x1f8);
    ((JGeometry::TBox2f*)(p + 0x60))->f.set(x, y);
    *(JGeometry::TBox2f*)(p + 0x240) = *(JGeometry::TBox2f*)(p + 0x60);
    ((JGeometry::TBox2f*)(p + 0x240))->addPos(*(JGeometry::TVec2<f32>*)(p + 0xc));
}
#pragma opt_propagation reset


