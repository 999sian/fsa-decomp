// TU 0x80217374-0x8021775C.
#include "Game/RegionalOffsets.h"
#include "types.h"

void operator delete(void* p);
extern "C" void __dt__5ActorFv(void* this_, int how);

struct Random {
    u32 seed;
    f32 get_ufloat_1() {
        union {
            f32 f;
            u32 s;
        } out;
        seed = seed * 0x19660d + 0x3c6ef35f;
        out.s = (seed >> 9) | 0x3f800000;
        return out.f - 1.0f;
    }
};
struct Game { u8 pad[GAME_RNG_SEED]; Random rnd; };
extern Game* gGameContext;
extern "C" s32 RandomInt(s32 n);

struct TurnTimer {
    s32 mode;
    s32 tick;
    s32 limit;
};

extern "C" s16 fn_80217374(TurnTimer* t, s16 angle) {
    s16 ret = angle;
    t->tick++;
    if (t->tick >= t->limit) {
        switch (t->mode) {
        case 0:
            if (RandomInt(2) == 0) {
                t->limit = RandomInt(0x3d) + 0x3c;
                t->mode = 1;
                t->tick = 0;
                ret = angle - 0x4000;
            } else {
                t->limit = RandomInt(0x3d) + 0x3c;
                t->mode = 2;
                t->tick = 0;
                ret = angle + 0x4000;
            }
            break;
        case 1:
        case 2:
            t->limit = RandomInt(1) + 0xb4;
            if (t->mode == 1) {
                ret = angle + 0x4000;
            } else {
                ret = -0x4000;
                ret += angle;
            }
            t->mode = 0;
            t->tick = 0;
            break;
        }
    }
    return ret;
}

extern "C" void TurnTimer_Reset(TurnTimer* t) {
    t->mode = 0;
    t->tick = 0;
    t->limit = RandomInt(1) + 0xb4;
    t->limit = t->limit * gGameContext->rnd.get_ufloat_1();
}

#include "JSystem/JAudio/JASFakeMatchFSA.h"

static u8 lbl_804CD7A4[0x94];
