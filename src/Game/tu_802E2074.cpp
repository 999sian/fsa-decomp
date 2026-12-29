// TU 0x802e2074-0x802e2990.
// Function bodies from EverydaySimpleDev/FSA-Decomp (CC0), commit 09725c3.
#include "Game/esd/types.h"
#define GAME_ACTOR_USE_SDK_VEC
#include "Game/Actor.h"
#include "JSystem/JGeometry/Vec.h"

// ---- fn_802E2074_dtor.cpp ----
extern "C" void __dt__5ActorFv(void* this_, int flag);
extern "C" void dtor_80084580(void* this_);
extern void* lbl_804A9BC8[];
extern "C" void* GetAreaManager(void);
extern "C" char* fn_802D9C7C(void* a, u32 b, u32 c);
extern "C" u32 Archive10_GetResource(u32 tag, char* buf);
extern "C" int sprintf(char* buf, const char* fmt, ...);
extern const char lbl_8046E9F8[];
extern u32 lbl_8053ACB0;
extern u8 lbl_804D4768[];

extern "C" void* fn_802E2074(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        *(void**)this_ = lbl_804A9BC8;
        __dt__5ActorFv(this_, 0);
        if (freeFlag > 0) {
            operator delete(this_);
        }
    }
    return this_;
}

// ---- EmptyHook_802E20D4.cpp ----
// Unnamed actor cluster, part 2/4. EmptyHook_802E20D4 - empty override (bare
// blr), no extab.
static inline s32 genDestinationRoom(const u8 destination) { return destination + 7; }

#pragma opt_propagation reset
struct GenRecordReader {
    u8* p;
    GenRecordReader(u8* data) : p(data) {}
    u32 read8() { return *p++; }
    u16 readCoord() { return read8(); }
    u32 read32() {
        u32 a=read8(), b=read8(), c=read8(), d=read8();
        return (a<<24)|(b<<16)|(c<<8)|d;
    }
};


struct Box4 {
    f32 x0, y0, x1, y1;
};

extern "C" void* GetActorPool(void);
extern "C" void* ActorPool_GetByHandle(void* mgr, s32 idx);
extern "C" s32 ActorPool_ListOfTypeInRoom(void* mgr, u32 name, u32 room, void* list, s32 max);
extern "C" s32 Actor_CreateByID(void* mgr, u32 name, u32 room, f32* pos, u32 param, s32 a, s32 b);
extern "C" void detach__5ActorFv(void* actor);
extern u16 lbl_8046E9D8[][4];

extern "C" {

void EmptyHook_802E20D4(void) {}

#pragma peephole off
extern const f32 lbl_805411BC, lbl_805411B8;
void fn_802E20D8(u8* generator)
{
    /* Wait for spawned actors to clear, then spawn the next batch of stage records. */
    s32 room = *(s32*)(generator + 4);
    u8* stageData = (u8*)GetAreaManager();
    Box4* bounds;
    if (room < 8) bounds=(Box4*)(stageData+0xcc); else bounds=(Box4*)(stageData+0xdc);
    Box4 spawnBounds = *bounds;
    s32 recordOffset = 0;
    u8 batchComplete = 0;
    switch (*(s32*)(generator + 0x230)) {
    case 0:
        if ((s32)lbl_8053ACB0 != 0) {
            s32* entry;
            s32 handle;
            for (s32 i = 0; i < 80; i++) {
                entry = &((s32*)lbl_804D4768)[i];
                handle = *entry;
                if (handle >= 0 && ActorPool_GetByHandle(GetActorPool(), handle) == 0) {
                    *entry = -1;
                    if (--lbl_8053ACB0 == 0) {
                        u8* generators[1024];
                        s32 count = ActorPool_ListOfTypeInRoom(GetActorPool(), 0x47454e32, *(u32*)(generator + 4), generators, -1);
                        for (s32 j = 0; j < count; j++) {
                            u8* actor = generators[j];
                            if (actor != 0) {
                                if (actor != 0) *(s32*)(actor + 0x230) = 1;
                            }
                        }
                        *(s32*)(generator + 0x230) = 1;
                        return;
                    }
                }
            }
            return;
        }
        *(s32*)(generator + 0x230) = 1;
    case 1:
        *(s32*)(generator + 0x240) = 0;
        do {
            u8 found;
            u32 actorType;
            for (;;) {
                u8* data = *(u8**)(generator + 0x244) + recordOffset;
                found = 1;
                actorType = (data[0] << 24) | (data[1] << 16) | (data[2] << 8) | data[3];
                if (actorType == 0x20202020) {
                    *(u16*)(generator + 0x24c) += 2;
                    recordOffset = 0;
                    found = 0;
                    ++*(s32*)(generator + 0x240);
                    if (*(u16*)(generator + 0x24c) != *(u16*)(generator + 0x24e)) continue;
                    batchComplete = 1;
                    if (*(u16*)(generator + 0x24c) == 64) detach__5ActorFv(generator);
                    else *(u16*)(generator + 0x24e) += 8;
                    break;
                }
                if (*(s32*)(generator + 0x23c) < 2) {
                    if (*(u16*)(generator + 0x24c) == data[6]) break;
                } else {
                    if (*(u16*)(generator + 0x24c) == data[5]) break;
                }
                recordOffset += 11;
            }
            if (found != 1) break;
            {
                u32 destination;
                u16 x, y;
                u8* data = *(u8**)(generator + 0x244) + recordOffset;
                recordOffset += 11;
                s32 room;
                GenRecordReader reader(data+4);
                destination=reader.read8();
                x=reader.readCoord();
                y=reader.readCoord();
                u32 spawnParam=(data[7]<<24)|(data[8]<<16)|(data[9]<<8)|data[10];
                f32 baseX, baseY;
                if (destination == 0) {
                    baseX = spawnBounds.x0; baseY = spawnBounds.y0; room = 0;
                } else {
                    baseX = baseY = lbl_805411B8; room = genDestinationRoom(destination);
                }
                s32 direction = *(s32*)(generator + 0x23c);
                if (direction < 2) {
                    JGeometry::TVec3<f32> pos;
                    pos.set(lbl_805411BC*(u16)x+baseX, lbl_805411BC*lbl_8046E9D8[direction][*(s32*)(generator+0x240)]+baseY, lbl_805411B8);
                    ((s32*)lbl_804D4768)[lbl_8053ACB0] = Actor_CreateByID(GetActorPool(), actorType, room, (f32*)&pos, spawnParam, 0, -1);
                } else {
                    JGeometry::TVec3<f32> pos;
                    pos.set(lbl_805411BC*lbl_8046E9D8[direction][*(s32*)(generator+0x240)]+baseX, lbl_805411BC*(u16)y+baseY, lbl_805411B8);
                    ((s32*)lbl_804D4768)[lbl_8053ACB0] = Actor_CreateByID(GetActorPool(), actorType, room, (f32*)&pos, spawnParam, 0, -1);
                }
                if (((s32*)lbl_804D4768)[lbl_8053ACB0] >= 0) {
                    if ((s32)++lbl_8053ACB0 >= 80) { detach__5ActorFv(generator); break; }
                }
            }
        } while (batchComplete != 1);
        *(s32*)(generator + 0x230) = 0;
        break;
    case 2:
        if ((*(u32*)(generator + 0x90) >> 27) == 0 || (u8)((Actor*)generator)->v11() == 1) *(s32*)(generator + 0x230) = 1;
        break;
    }
}
#pragma peephole reset
extern "C" void fn_802E2548(u8* param_1)
{
  char buf[28];
  int i;
  s32* tbl = (s32*)lbl_804D4768;
  for (i = 0; i < 0x50; i++) {
    tbl[i] = -1;
  }
  lbl_8053ACB0 = 0;
  *(u32*)(param_1 + 0x234) = (*(u32*)(param_1 + 0x90) >> 23) & 0xf;
  *(u32*)(param_1 + 0x238) = (*(u32*)(param_1 + 0x90) >> 19) & 0xf;
  u32 uVar7 = *(u32*)((u8*)GetAreaManager() + 4);
  u8* b = (u8*)GetAreaManager();
  char* name = fn_802D9C7C(GetAreaManager(), uVar7, *(u32*)(b + 8));
  s32 base = *(s32*)(param_1 + 0x234);
  u8* t = (u8*)(base + (s32)GetAreaManager());
  s32 raw = t[*(s32*)(param_1 + 0x238) * 10 + 0x60];
  s32 v = raw;
  if (raw == 0xff) {
    v = 0;
  }
  u32 key = 0x42202020;
  sprintf(buf, lbl_8046E9F8, name, v / 10, v % 10);
  key += ((name[0] - 0x20) << 16) + ((name[1] - 0x20) << 8) + (name[2] - 0x20);
  *(u32*)(param_1 + 0x244) = Archive10_GetResource(key, buf);
  *(u32*)(param_1 + 0x248) = 0;
  *(u32*)(param_1 + 0x23c) = (*(u32*)(param_1 + 0x90) >> 16) & 7;
  *(u16*)(param_1 + 0x24c) = 0;
  *(u16*)(param_1 + 0x24e) = 8;
  *(u32*)(param_1 + 0x240) = 0;
  *(u32*)(param_1 + 0x230) = 2;
}

}

static u8 lbl_804D4768[0x140];

// Shared JAudio pool __sinit (docs/game/sinit_pools.md). Drop the ESD
// macros/typedefs that clash with the JSystem headers first.
#undef ALIGN_NEXT
#undef ALIGN_PREV
#undef ARRAY_SIZE
#undef ASM
#undef ATTRIBUTE_ALIGN
#undef IS_ALIGNED
#undef IS_NOT_ALIGNED
#undef MACROS_H
#undef MAX
#undef MIN
#undef NULL
#define NULL 0
#define unknown jsys_unknown
#include "JSystem/JAudio/JASFakeMatchFSA.h"
