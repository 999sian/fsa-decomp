// TU 0x80207548-0x80207d84.
// Function bodies from EverydaySimpleDev/FSA-Decomp (CC0), commit 09725c3.
#include "types.h"
#include "Game/ItemBase.h"
#define GAME_ACTOR_USE_SDK_VEC
#include "Game/Actor.h"
#include "JSystem/JGeometry/Vec.h"

extern "C" void detach__5ActorFv(void* this_);

class ActorV19 : public Actor {
public:
    virtual u8 v19(s32 a, f32* b);
};

struct Entry_80207548 {
    s32 m00;
    u8 m04;
    s32 m08;
    s32 m0C;
    f32 m10[3];
    s32 m1C;
    u8 m20;
};

struct Layout_80207548 : public Actor {
    u8 pad[0x2a8 - sizeof(Actor)];
    u8 m2A8;
    u8 m2A9;
    u8 m2AA;
    s32 m2AC;
    Entry_80207548 entries[4];
};

// ---- fn_80207548_dtor.cpp ----
extern "C" void __dt__5ActorFv(void* this_, int flag);
#ifndef dtor_80084580
#define dtor_80084580(p) (::operator delete(p))
#endif
extern void* lbl_804A5B28[];
extern void* lbl_804A4808[];
extern void* lbl_8049CC34[];

extern "C" void* fn_80207548(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        char* p = (char*)this_;
        *(void**)p = lbl_804A5B28;
        if (this_ != 0) {
            *(void**)p = lbl_804A4808;
            if (p + 0x270 != 0) {
                if (p + 0x294 != 0) {
                    *(void**)(p + 0x294) = lbl_8049CC34;
                }
            }
            __dt__5ActorFv(this_, 0);
        }
        if (freeFlag > 0) {
            dtor_80084580(this_);
        }
    }
    return this_;
}

extern "C" void* GetActorPool(void);
extern "C" void* ActorPool_GetByHandle(void* mgr, s32 id);
extern "C" s32 SpawnRupee(s32 a, f32* b, s32 c);
extern "C" s32 GetPlayerRoom(s32 i);
extern "C" f32* GetPlayerPosition(s32 i);

static inline Actor* getActor(s32 id) {
    return (Actor*)ActorPool_GetByHandle(GetActorPool(), id);
}

#include "Game/ActorGroup.h"

// Leaves a rupee at pos. If the player who hit the member is in this room, the rupee flies towards them.
static inline void dropRupeeTowardsPlayer(ActorGroup* group, u16 memberIndex, s32& player, JGeometry::TVec3f& pos,
                                          JGeometry::TVec3f& velocity) {
    s32 room;
    s32 rupeeHandle;
    rupeeHandle = SpawnRupee(group->mRoom, (f32*)&pos, 1);
    player = group->mMembers[(s32)memberIndex].mHitPlayer;
    if (player >= 0 && player < 4) {
        room = group->mRoom;
        if (room == GetPlayerRoom(player) && (u8)group->v17(group->mRoom, (f32*)&pos)) {
            Actor* rupee = getActor(rupeeHandle);
            if (rupee != 0) {
                JGeometry::TVec2f dir(GetPlayerPosition(player)[0] - pos.x, GetPlayerPosition(player)[1] - pos.y);
                dir.normalize();
                dir.scale(2.0f);
                velocity.set(dir.x, dir.y, rupee->mVel.z);
                *(JGeometry::TVec3f*)&rupee->mVel = velocity;
            }
        }
    }
}

// A member of the group is gone. If the players hit all four together, the members picked for it
// leave a rupee behind. The group itself goes away with its last member.
extern "C" void ActorGroup_OnMemberGone(ActorGroup* group, u16 memberIndex) {
    bool allGone = true;

    group->mMembers[(s32)memberIndex].mIsGone = 1;
    for (int i = 0; i < ACTOR_GROUP_SIZE; i++) {
        if (i != memberIndex && group->mMembers[i].mIsGone == 0) {
            allGone = false;
        }
    }
    if (group->mAllHitTogether != 0 && (group->mRupeeMask & (1 << memberIndex))) {
        JGeometry::TVec3f velocity;
        JGeometry::TVec3f pos(group->mPos);
        Actor* member = (Actor*)ActorPool_GetByHandle(GetActorPool(), group->mMembers[(s32)memberIndex].mHandle);
        if (member != 0) {
            pos.x = member->mPos.x;
            pos.y = member->mPos.y;
            pos.z = member->mPos.z;
        }
        s32 player;
        dropRupeeTowardsPlayer(group, memberIndex, player, pos, velocity);
    }
    if (allGone) {
        detach__5ActorFv(group);
    }
}

// ---- small members ----
class Obj_80207548 : public ItemBase {
public:
    virtual void v39();
    virtual void v40();
};

extern "C" {
void fn_80207A60(void* this_) {
    char* p = (char*)this_;
    if (*(u8*)(p + 0x2aa) != 0) {
        (*(u8*)(p + 0x2aa))--;
        if (*(u8*)(p + 0x2aa) == 0 && *(u8*)(p + 0x2a8) == 0) {
            ((Obj_80207548*)this_)->v39();
        }
    }
}

void fn_80207AB8(void) {}

void fn_80207ABC(void) {}

Entry_80207548* fn_80207B2C(Entry_80207548* e) {
    e->m00 = -1;
    e->m04 = 0;
    e->m08 = -1;
    e->m0C = 0;
    e->m10[0] = 0.0f;
    e->m10[1] = 0.0f;
    e->m10[2] = 0.0f;
    e->m1C = 0;
    e->m20 = 0;
    return e;
}
}

extern "C" void __construct_array(void* ptr, void* ctor, void* dtor, u32 size, u32 n);
extern "C" void* fn_801D0F40(void* this_);

extern "C" void* fn_80207AC0(char* p) {
    fn_801D0F40(p);
    *(void**)p = lbl_804A5B28;
    *(u8*)(p + 0x2a8) = 0;
    *(u8*)(p + 0x2a9) = 0;
    *(u8*)(p + 0x2aa) = 0;
    *(u32*)(p + 0x2ac) = 0;
    __construct_array(p + 0x2b0, (void*)fn_80207B2C, 0, 0x24, 4);
    return p;
}

extern "C" s32 Game_CountActivePlayers(void* mgr);
extern "C" s32 RandomInt(s32 n);
extern char* gGameContext;
extern const u8 lbl_8053F8C8[4];

extern "C" void fn_80207830(Layout_80207548* p, u16 idx, s32 a, s32 b, const f32* __restrict pos, s32 c) {
    struct PoolHelper {
        static inline void step(Layout_80207548& obj, s32 (&pool)[4], s32& count, s32*& q) {
            s32 v;
            v = pool[RandomInt(count)];
            obj.m2A9 |= 1 << v;
            erase(pool, count, q, v);
        }
        static inline void erase(s32* pool, s32& count, s32*& q, s32 v) {
            bool found;
            found = false;
            q = pool;
            if (count > 0) {
                for (s32 j = 0; j < count; j++, q++) {
                    if (!found) {
                        if (v == *q) {
                            found = true;
                        }
                    } else {
                        q[-1] = *q;
                    }
                }
                if (found) {
                    count--;
                }
            }
        }
    };
    if (p->entries[idx].m04 != 0) {
        return;
    }
    p->entries[idx].m04 = 1;
    p->entries[idx].m08 = a;
    p->entries[idx].m0C = b;
    p->entries[idx].m10[0] = pos[0];
    p->entries[idx].m10[1] = pos[1];
    p->entries[idx].m10[2] = pos[2];
    p->entries[idx].m1C = c;
    bool noneSet;
    s32 i, remaining, n;
    s32* q;
    bool allSet;
    s32 pool[4];
    allSet = noneSet = true;
    for (i = 0; i < 4; i++) {
        if (i != idx) {
            if (p->entries[i].m04 != 0) {
                noneSet = false;
            } else {
                allSet = false;
            }
        }
    }
    if (noneSet) {
        p->m2AA = lbl_8053F8C8[Game_CountActivePlayers(gGameContext) - 1];
    } else if (allSet && p->m2AA != 0) {
        p->m2A8 = n = 1;
        switch (Game_CountActivePlayers(gGameContext)) {
        case 3:
            n = 2;
            break;
        case 4:
            n = 3;
            break;
        }
        pool[0] = 0;
        pool[1] = 1;
        pool[2] = 2;
        pool[3] = 3;
        remaining = 4;
        for (i = 0; i < n; i++) {
            PoolHelper::step(*p, pool, remaining, q);
        }
        ((Obj_80207548*)p)->v40();
    }
}

#include "JSystem/JAudio/JASFakeMatchFSA.h"
