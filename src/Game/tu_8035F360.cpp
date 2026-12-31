#include "types.h"
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JMath/JMath.h"
#include "Game/ItemBase.h"
#include "Game/PalActorLayout.h"
#include "dolphin/mtx.h"


extern "C" u8* lbl_804ADA98[];
struct OwlColor { u8 r, g, b; };
struct OwlPalette {
    OwlColor colors[6];
    u8 padding[2];
};
#include "Game/owlTables.inc"

struct FsaActorList {
    u8 pad0[8];
    u8* actors[0x400];
    s32 count;
    s32 getCount() const { return count; }
    u8* getActor(s32 idx) const { return actors[idx]; }
};
extern "C" u8* GetActorPool(void);
static inline FsaActorList* getActorList() { return (FsaActorList*)GetActorPool(); }
static inline void findEndmActor(u8* param_1) {
    s32 count = getActorList()->count;
    for (s32 i = 0; i < count; i++) {
        u8* act = getActorList()->actors[i];
        if (act != NULL && *(u32*)(act + 0x1a0) == 0x454e444d && *(u8*)(act + 0x11c) == 1) {
            *(u8**)(param_1 + 0x29c) = act;
            break;
        }
    }
}
extern "C" s32 Actor_CreateByID(void* mgr, u32 fourcc, s32 room, void* pos, u32 param, s32 a, s32 b);
extern "C" u8* SpawnParticleEffect(s32 room, void* pos, f32 scale, s32 id, s32 a, s32 b, s32 c, s32 d, s32 e);
extern "C" s32 SetPlayerPoseAtPosition(s32 index, const JGeometry::TVec3<f32>& pos, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5);
extern "C" void fn_80360914(u8* p);
extern "C" u8 __vt__4EOWL[];
extern "C" void __dt__5ActorFv(void* p, s32 flag);
extern "C" void __dl__FPv(void* p);
class EOWL {
public:
    void state0();
    void state1();
    void state2();
    void state3();
    void state4();
    void state5();
};
typedef void (EOWL::*EowlStateFn)();
typedef EOWL FsaState;
struct FsaStateEntry {
    EowlStateFn fn;
};
static FsaStateEntry lbl_804ADA50[] = {
    {&EOWL::state0}, {&EOWL::state1}, {&EOWL::state2},
    {&EOWL::state3}, {&EOWL::state4}, {&EOWL::state5},
};

struct JMathSinCos { f32 sin; f32 cos; };
struct FsaCurEntry {
    s32 key;
    f32 radius;
    JGeometry::TVec3<f32> pos;
    u8 type;
};
extern "C" const JMathSinCos sincosTable___5JMath[];
extern "C" u8 fn_802E948C(char* p, f32 target, s32 frames);
static inline void executeCurEntry(u8* p) {
    FsaCurEntry* entry=*(FsaCurEntry**)(p+0x298);
    s32 key=entry->key;
    if(key<0) {
        if(key==-1) fn_802E948C(*(char**)(p+0x29c),entry->pos.x,(s32)entry->pos.y);
        else *(s32*)(p+0x230)=key+5;
    } else {
        s8 kind=key;
        s32 count=getActorList()->getCount();
        for(s32 i=0;i<count;++i) {
            u8* actor=getActorList()->getActor(i);
            if(actor && *(u32*)(actor+0x1a0)==0x45455443 && kind==*(s8*)(actor+0x230)) {
                *(u8*)(actor+0x230)=0;
                break;
            }
        }
    }
}
static inline u8 advanceCurEntry(u8* p) {
    *(FsaCurEntry**)(p+0x298)+=1;
    if((*(FsaCurEntry**)(p+0x298))->key==-1000) *(FsaCurEntry**)(p+0x298)=0;
    return 1;
}
static inline u8 triggerCurEntry(u8* p) {
    executeCurEntry(p);
    *(u8*)(p+0x294)=(*(FsaCurEntry**)(p+0x298))->type;
    return advanceCurEntry(p);
}

extern "C" u8 fn_8035F3C0(u8* p);
extern "C" f32 lbl_80542A00;
extern "C" f32 lbl_80542A04;
extern "C" f32 lbl_80542A08;
extern "C" f32 lbl_80542A0C;
extern "C" f32 lbl_80542A10;
extern "C" void UpdateEmitterPosition(u8* owner, u8* p, s32 a, s32 b, s32 c);
extern "C" void* fn_8035F360(void* param_1, s16 param_2) {
  if (param_1 != 0) {
    *(u8**)param_1 = __vt__4EOWL;
    __dt__5ActorFv(param_1, 0);
    if (param_2 > 0) {
      __dl__FPv(param_1);
    }
  }
  return param_1;
}

// Advance the owl's event sequence when it enters a radius or crosses an axis threshold.
extern "C" u8 fn_8035F3C0(u8* owl) {
    if (!owl[0x294] || !*(FsaCurEntry**)(owl + 0x298)) {
        return 0;
    }
    JGeometry::TVec3f owlPosition = *(JGeometry::TVec3f*)(owl + 0xc);
    owlPosition.z = 0.0f;
    JGeometry::TVec3f triggerPosition;
    FsaCurEntry* entry = *(FsaCurEntry**)(owl + 0x298);
    if (entry->key == -1) {
        if (lbl_80542A04 == entry->radius || lbl_80542A08 == entry->radius) {
            triggerPosition.x = entry->pos.z;
            triggerPosition.y = 0.0f;
            triggerPosition.z = 0.0f;
        } else if (lbl_80542A0C == entry->radius || lbl_80542A10 == entry->radius) {
            triggerPosition.y = entry->pos.z;
            triggerPosition.x = 0.0f;
            triggerPosition.z = 0.0f;
        } else {
            return advanceCurEntry(owl);
        }
    } else {
        triggerPosition.set(entry->pos.x, entry->pos.y, entry->pos.z);
    }
    entry = *(FsaCurEntry**)(owl + 0x298);
    if (entry->radius > 0.0f) {
        if (PSVECDistance(&owlPosition, &triggerPosition) < (*(FsaCurEntry**)(owl + 0x298))->radius) {
            return triggerCurEntry(owl);
        }
    } else if (lbl_80542A04 == entry->radius) {
        if (owlPosition.x < triggerPosition.x) {
            return triggerCurEntry(owl);
        }
    } else if (lbl_80542A08 == entry->radius) {
        if (owlPosition.x > triggerPosition.x) {
            return triggerCurEntry(owl);
        }
    } else if (lbl_80542A0C == entry->radius) {
        if (owlPosition.y < triggerPosition.y) {
            return triggerCurEntry(owl);
        }
    } else {
        if (owlPosition.y > triggerPosition.y) {
            return triggerCurEntry(owl);
        }
    }
    return 0;
}

extern "C" f32 __fres(f32);
extern "C" f32 lbl_80542A18;
extern "C" f32 lbl_80542A1C;
extern "C" f32 lbl_80542A20;
extern "C" f32 lbl_80542A24;
extern "C" f32 lbl_80542A28;
extern "C" f32 lbl_80542A2C;
extern "C" void state5__4EOWLFv(u8* param_1) {
    if (*(s32*)(param_1 + 0x234) == 0) {
        if (lbl_804742A8[*(s32*)(param_1 + 0x240) * 2] < 0) {
            *(s32*)(param_1 + 0x240) = 0;
        }
        *(s32*)(param_1 + 0x234) = lbl_804742A8[*(s32*)(param_1 + 0x240) * 2 + 1];
        *(s32*)(param_1 + 0x23c) = lbl_804742A8[*(s32*)(param_1 + 0x240) * 2];
        *(s32*)(param_1 + 0x240) = *(s32*)(param_1 + 0x240) + 1;
    }
    if (*(f32*)(param_1 + 0x26c) > 3.0f) {
        *(f32*)(param_1 + 0x26c) -= actorStep(param_1, 0.2f);
    }
    f32 speed = 1.3f;
    f32 inv = __fres(6.283184f * *(f32*)(param_1 + 0x26c));
    s32 step = (s32)(65536.0f * (inv * speed));
    *(s16*)(param_1 + 0x254) = *(s16*)(param_1 + 0x254) - step;
    *(f32*)(param_1 + 0x3c) = speed * sincosTable___5JMath[(*(s16*)(param_1 + 0x254) >> 5) & 0x7ff].cos;
    *(f32*)(param_1 + 0x40) = speed * sincosTable___5JMath[(*(s16*)(param_1 + 0x254) >> 5) & 0x7ff].sin;
    *(f32*)(param_1 + 0x44) = -0.2f;
    *(JGeometry::TVec3<f32>*)(param_1 + 0xc) += *(JGeometry::TVec3<f32>*)(param_1 + 0x3c);
    *(s32*)(param_1 + 0x264) = *(s32*)(param_1 + 0x264) + (s16)step;
    if (*(f32*)(param_1 + 0x26c) < 3.0f) {
        u8* c = *(u8**)(param_1 + 0x2b4);
        if (c != NULL) {
            *(u32*)(c + 0xf4) |= 1;
            *(s32*)(c + 0x24) = 1;
            *(u8**)(param_1 + 0x2b4) = NULL;
        }
        c = *(u8**)(param_1 + 0x2b8);
        if (c != NULL) {
            *(u32*)(c + 0xf4) |= 1;
            *(s32*)(c + 0x24) = 1;
            *(u8**)(param_1 + 0x2b8) = NULL;
        }
        *(u8*)(param_1 + 0x11c) = 0;
    }
}

extern "C" void state4__4EOWLFv(u8* param_1) {
    if (*(s32*)(param_1 + 0x234) == 0) {
        if (lbl_804742A8[*(s32*)(param_1 + 0x240) * 2] < 0) {
            *(s32*)(param_1 + 0x240) = 0;
        }
        *(s32*)(param_1 + 0x234) = lbl_804742A8[*(s32*)(param_1 + 0x240) * 2 + 1];
        *(s32*)(param_1 + 0x23c) = lbl_804742A8[*(s32*)(param_1 + 0x240) * 2];
        *(s32*)(param_1 + 0x240) = *(s32*)(param_1 + 0x240) + 1;
    }
    if (*(f32*)(param_1 + 0x26c) < 16.0f) {
        *(f32*)(param_1 + 0x26c) += actorStep(param_1, 0.2f);
    }
    f32 speed = 1.75f;
    f32 inv = __fres(6.283184f * *(f32*)(param_1 + 0x26c));
    s32 step = (s32)(65536.0f * (inv * speed));
    *(s16*)(param_1 + 0x254) = *(s16*)(param_1 + 0x254) - step;
    *(f32*)(param_1 + 0x3c) = speed * sincosTable___5JMath[(*(s16*)(param_1 + 0x254) >> 5) & 0x7ff].cos;
    *(f32*)(param_1 + 0x40) = speed * sincosTable___5JMath[(*(s16*)(param_1 + 0x254) >> 5) & 0x7ff].sin;
    *(f32*)(param_1 + 0x44) = 0.2f;
    *(JGeometry::TVec3<f32>*)(param_1 + 0xc) += *(JGeometry::TVec3<f32>*)(param_1 + 0x3c);
    *(s32*)(param_1 + 0x264) = *(s32*)(param_1 + 0x264) + (s16)step;
    if (*(f32*)(param_1 + 0x26c) >= 16.0f) {
        fn_80360914(param_1);
        *(f32*)(param_1 + 0x44) = 0.0f;
    }
}

struct MovingAnimFrame {
    s32 m_0;
    u32 m_4;
};
static inline u8 advanceMovingAnim(u8* p, const s32 animation) {
    if (*(s32*)(p + 0x234) == 0) {
        s32 index = *(s32*)(p + 0x240);
        MovingAnimFrame* table = (MovingAnimFrame*)lbl_804ADA98[animation];
        if (table[index].m_0 < 0) return 1;
        *(u32*)(p + 0x234) = table[index].m_4;
        *(s32*)(p + 0x23c) = table[*(s32*)(p + 0x240)].m_0;
        *(s32*)(p + 0x240) = *(s32*)(p + 0x240) + 1;
    }
    return 0;
}
static inline void restartMovingAnim(u8* p, s32 animation) {
    *(s32*)(p + 0x234) = 0;
    *(s32*)(p + 0x240) = 0;
    advanceMovingAnim(p, animation);
}

extern "C" void state3__4EOWLFv(u8* param_1) {
  u8 done;
  s32 tbl = *(s32*)(param_1 + 0x244);
  if (*(s32*)(param_1 + 0x234) == 0) {
    s32 idx = *(s32*)(param_1 + 0x240);
    struct Entry {
      s32 m_0;
      u32 m_4;
    };
    Entry* base = (Entry*)lbl_804ADA98[tbl];
    if (base[idx].m_0 < 0) {
      done = 1;
      goto end;
    }
    *(u32*)(param_1 + 0x234) = base[idx].m_4;
    *(u32*)(param_1 + 0x23c) = base[*(s32*)(param_1 + 0x240)].m_0;
    *(s32*)(param_1 + 0x240) = *(s32*)(param_1 + 0x240) + 1;
  }
  done = 0;
end:
  if (done == 1) {
    fn_80360914(param_1);
  }
}

extern "C" s32 lbl_80474020[];
extern "C" f32 lbl_80542A14;
extern "C" f32 lbl_80542A00;
extern "C" f32 lbl_80542A04;
extern "C" f32 lbl_80542A08;
extern "C" f32 lbl_80542A0C;
extern "C" f32 lbl_80542A10;
extern "C" void state2__4EOWLFv(u8* param_1) {
  s32 tbl = *(s32*)(param_1 + 0x244);
  u8 done = advanceMovingAnim(param_1, tbl);
  if (done == 1) {
    *(s32*)(param_1 + 0x278) = 0;
    *(s32*)(param_1 + 0x27c) = 0;
    f32 ang = JMath::atanTable_.atan2_(*(f32*)(param_1 + 0x28c) - *(f32*)(param_1 + 0x10),
                                       *(f32*)(param_1 + 0x288) - *(f32*)(param_1 + 0xc));
    *(s16*)(param_1 + 0x254) = (s16)(ang * lbl_80542A14);
    *(f32*)(param_1 + 0x3c) = *(f32*)(param_1 + 0x268) * sincosTable___5JMath[(*(s16*)(param_1 + 0x254) >> 5) & 0x7ff].cos;
    *(f32*)(param_1 + 0x40) = *(f32*)(param_1 + 0x268) * sincosTable___5JMath[(*(s16*)(param_1 + 0x254) >> 5) & 0x7ff].sin;
    if ((u16)*(s16*)(param_1 + 0x254) >= 0x2000 && (u16)*(s16*)(param_1 + 0x254) < 0x6000) {
      *(s32*)(param_1 + 0x274) = 3;
    } else if ((u16)*(s16*)(param_1 + 0x254) >= 0x6000 && (u16)*(s16*)(param_1 + 0x254) < 0xa000) {
      *(s32*)(param_1 + 0x274) = 1;
    } else if ((u16)*(s16*)(param_1 + 0x254) >= 0xa000 && (u16)*(s16*)(param_1 + 0x254) < 0xe000) {
      *(s32*)(param_1 + 0x274) = 2;
    } else {
      *(s32*)(param_1 + 0x274) = 0;
    }
    *(s32*)(param_1 + 0x244) = lbl_80474020[*(s32*)(param_1 + 0x274)];
    tbl = *(s32*)(param_1 + 0x244);
    *(s32*)(param_1 + 0x234) = 0;
    *(s32*)(param_1 + 0x240) = 0;
    advanceMovingAnim(param_1, tbl);
  }
}

extern "C" void fn_8021A570(u8* r, s32 active);
extern "C" void state1__4EOWLFv(u8* param_1) {
    if (*(u8*)(param_1 + 0x2b0) == 1) {
        if (*(s32*)(param_1 + 0x270) == 0) {
            fn_8021A570(param_1 + 0x2a0, 1);
        } else if (*(s32*)(param_1 + 0x234) == 0) {
            if (lbl_804742A8[*(s32*)(param_1 + 0x240) * 2] < 0) {
                *(s32*)(param_1 + 0x240) = 0;
            }
            *(s32*)(param_1 + 0x234) = lbl_804742A8[*(s32*)(param_1 + 0x240) * 2 + 1];
            *(s32*)(param_1 + 0x23c) = lbl_804742A8[*(s32*)(param_1 + 0x240) * 2];
            *(s32*)(param_1 + 0x240) = *(s32*)(param_1 + 0x240) + 1;
        }
    }
    if (*(s32*)(param_1 + 0x280) == 0) {
        fn_80360914(param_1);
    }
}

extern "C" s32 RandomInt(s32 n);
extern "C" f32 lbl_80542A20;
extern "C" f32 lbl_80542A24;
extern "C" f32 lbl_80542A38;
extern "C" f32 lbl_80542A3C;
extern const f32 lbl_80542A40;
extern "C" f32 lbl_80542A44;
extern "C" f32 lbl_80542A48;
extern "C" void SwingRecord_Choose(u8* r);
static inline void releaseEffects(u8* p) {
    u8* e = *(u8**)(p + 0x2b4);
    if (e != NULL) {
        *(u32*)(e + 0xf4) |= 1;
        *(s32*)(e + 0x24) = 1;
        *(u8**)(p + 0x2b4) = NULL;
    }
    e = *(u8**)(p + 0x2b8);
    if (e != NULL) {
        *(u32*)(e + 0xf4) |= 1;
        *(s32*)(e + 0x24) = 1;
        *(u8**)(p + 0x2b8) = NULL;
    }
    *(u8*)(p + 0x11c) = 0;
}

extern "C" void state0__4EOWLFv(u8* p) {
    s32 oldState = *(s32*)(p + 0x274);
    *(s32*)(p + 0x248) = *(s32*)(p + 0x244);
    if (*(s32*)(p + 0x270) == 0) {
        s32 tbl = *(s32*)(p + 0x244);
        u8 done = advanceMovingAnim(p, tbl);
        if (done == 1 && *(u8*)(p + 0x2b0) == 1) {
            *(s32*)(p + 0x244) = lbl_80474020[*(s32*)(p + 0x274)];
            if (RandomInt(100) < 5 || (*(s32*)(p + 0x250) == 0 && *(s32*)(p + 0x27c) != 0 && *(s32*)(p + 0x27c) != 1 && *(f32*)(p + 0x26c) < lbl_80542A38)) {
                *(s32*)(p + 0x244) = *(s32*)(p + 0x244) + 1;
            }
            tbl = *(s32*)(p + 0x244);
            *(s32*)(p + 0x234) = 0;
            *(s32*)(p + 0x240) = 0;
            advanceMovingAnim(p, tbl);
            if ((*(u32*)(p + 0x248) & 1) == 0 && (*(u32*)(p + 0x244) & 1) != 0) {
                *(s32*)(p + 0x240) = 4;
                *(s32*)(p + 0x234) = 0;
                advanceMovingAnim(p, *(s32*)(p + 0x244));
                *(s32*)(p + 0x240) = 0;
                *(s32*)(p + 0x234) = 6;
            }
        }
    } else {
        if (*(s32*)(p + 0x250) == 9 && *(f32*)(p + 0x10) >= lbl_80542A3C) {
            *(s8*)(p + 0x24c) = -1;
            *(u8*)(p + 0x24d) = 0;
        } else {
            *(u8*)(p + 0x24c) = 1;
            *(u8*)(p + 0x24d) = 1;
        }
        if (*(s32*)(p + 0x234) == 0) {
            if (lbl_804742A8[*(s32*)(p + 0x240) * 2] < 0) {
                *(s32*)(p + 0x240) = 0;
            }
            *(s32*)(p + 0x234) = lbl_804742A8[*(s32*)(p + 0x240) * 2 + 1];
            *(s32*)(p + 0x23c) = lbl_804742A8[*(s32*)(p + 0x240) * 2];
            *(s32*)(p + 0x240) = *(s32*)(p + 0x240) + 1;
        }
    }
    if (*(s32*)(p + 0x27c) == 0) {
        *(JGeometry::TVec3<f32>*)(p + 0xc) += *(JGeometry::TVec3<f32>*)(p + 0x3c);
        if (__fabsf(*(f32*)(p + 0x288) - *(f32*)(p + 0xc)) < *(f32*)(p + 0x268) &&
            __fabsf(*(f32*)(p + 0x28c) - *(f32*)(p + 0x10)) < *(f32*)(p + 0x268)) {
            *(JGeometry::TVec3<f32>*)(p + 0xc) = *(JGeometry::TVec3<f32>*)(p + 0x288);
            fn_80360914(p);
            goto end;
        }
    } else if (*(s32*)(p + 0x27c) == 1) {
        *(JGeometry::TVec3<f32>*)(p + 0xc) += *(JGeometry::TVec3<f32>*)(p + 0x3c);
        f32 m = PSVECMag((Vec*)(p + 0x3c));
        *(f32*)(p + 0x25c) += m;
        if (*(f32*)(p + 0x25c) >= *(f32*)(p + 0x258)) {
            *(f32*)(p + 0x25c) = lbl_80542A00;
            fn_80360914(p);
            goto end;
        }
    } else if (*(s32*)(p + 0x27c) == 2 || *(s32*)(p + 0x27c) == 4) {
        JGeometry::TVec3<f32> saved = *(JGeometry::TVec3<f32>*)(p + 0xc);
        f32 inv = __fres(lbl_80542A20 * *(f32*)(p + 0x26c));
        s32 step = (s32)(lbl_80542A24 * (inv * *(f32*)(p + 0x268)));
        if (*(s32*)(p + 0x27c) == 2) {
            *(s16*)(p + 0x254) = *(s16*)(p + 0x254) + step;
        } else {
            *(s16*)(p + 0x254) = *(s16*)(p + 0x254) - step;
        }
        f32 speed = *(f32*)(p + 0x268);
        f32 cosine = sincosTable___5JMath[(*(s16*)(p + 0x254) >> 5) & 0x7ff].cos;
        cosine = speed * cosine;
        *(f32*)(p + 0x3c) = cosine;
        *(f32*)(p + 0x40) = *(f32*)(p + 0x268) * sincosTable___5JMath[(*(s16*)(p + 0x254) >> 5) & 0x7ff].sin;
        *(JGeometry::TVec3<f32>*)(p + 0xc) += *(JGeometry::TVec3<f32>*)(p + 0x3c);
        *(s32*)(p + 0x264) += (s16)step;
        if (*(s32*)(p + 0x264) >= *(s32*)(p + 0x260)) {
            s16 d;
            if (*(s32*)(p + 0x27c) == 2) {
                d = (s16)(*(s32*)(p + 0x260) - *(s32*)(p + 0x264));
            } else {
                d = (s16)(*(s32*)(p + 0x264) - *(s32*)(p + 0x260));
            }
            if (d != 0) {
                *(JGeometry::TVec3<f32>*)(p + 0xc) = saved;
                *(s16*)(p + 0x254) = *(s16*)(p + 0x254) + d;
                *(f32*)(p + 0x3c) = *(f32*)(p + 0x268) * sincosTable___5JMath[(*(s16*)(p + 0x254) >> 5) & 0x7ff].cos;
                *(f32*)(p + 0x40) = *(f32*)(p + 0x268) * sincosTable___5JMath[(*(s16*)(p + 0x254) >> 5) & 0x7ff].sin;
                *(JGeometry::TVec3<f32>*)(p + 0xc) += *(JGeometry::TVec3<f32>*)(p + 0x3c);
            }
            fn_80360914(p);
            goto end;
        }
    } else {
        f32 inv = __fres(lbl_80542A20 * *(f32*)(p + 0x26c));
        s32 step = (s32)(lbl_80542A24 * (inv * *(f32*)(p + 0x268)));
        if (*(s32*)(p + 0x27c) == 3) {
            *(s16*)(p + 0x254) = *(s16*)(p + 0x254) + step;
        } else {
            *(s16*)(p + 0x254) = *(s16*)(p + 0x254) - step;
        }
        *(f32*)(p + 0x3c) = *(f32*)(p + 0x268) * sincosTable___5JMath[(*(s16*)(p + 0x254) >> 5) & 0x7ff].cos;
        *(f32*)(p + 0x40) = *(f32*)(p + 0x268) * sincosTable___5JMath[(*(s16*)(p + 0x254) >> 5) & 0x7ff].sin;
        *(JGeometry::TVec3<f32>*)(p + 0xc) += *(JGeometry::TVec3<f32>*)(p + 0x3c);
        *(s32*)(p + 0x264) += (s16)step;
        if (*(s32*)(p + 0x264) >= *(s32*)(p + 0x260)) {
            fn_80360914(p);
            goto end;
        }
    }
    {
        f32 ang = JMath::atanTable_.atan2_(*(f32*)(p + 0x40), *(f32*)(p + 0x3c));
        u16 q = (u16)(s32)(ang * lbl_80542A14);
        if (q >= 0x2000 && q < 0x6000) {
            *(s32*)(p + 0x274) = 3;
        } else if (q >= 0x6000 && q < 0xa000) {
            *(s32*)(p + 0x274) = 1;
        } else if (q >= 0xa000 && q < 0xe000) {
            *(s32*)(p + 0x274) = 2;
        } else {
            *(s32*)(p + 0x274) = 0;
        }
        if (*(s32*)(p + 0x270) == 0 && *(u8*)(p + 0x2b0) == 1 && *(s32*)(p + 0x274) != oldState) {
            *(s32*)(p + 0x244) = lbl_80474020[*(s32*)(p + 0x274)];
            if ((*(s32*)(p + 0x248) & 1) == 1 || RandomInt(100) < 5 ||
                (*(s32*)(p + 0x250) == 0 && *(s32*)(p + 0x27c) != 0 &&
                 *(s32*)(p + 0x27c) != 1 && *(f32*)(p + 0x26c) < lbl_80542A38)) {
                *(s32*)(p + 0x244) += 1;
                if ((*(u32*)(p + 0x248) & 1) == 0) {
                    restartMovingAnim(p, *(s32*)(p + 0x244));
                    *(s32*)(p + 0x240) = 4;
                    *(s32*)(p + 0x234) = 0;
                    advanceMovingAnim(p, *(s32*)(p + 0x244));
                    *(s32*)(p + 0x240) = 0;
                    *(s32*)(p + 0x234) = 6;
                } else {
                    s32 animation = *(s32*)(p + 0x244);
                    MovingAnimFrame* table = (MovingAnimFrame*)lbl_804ADA98[animation];
                    s32 index = *(s32*)(p + 0x240);
                    if (index == 0) *(s32*)(p + 0x23c) = table[4].m_0;
                    else {
                        index -= 1;
                        *(s32*)(p + 0x23c) = table[index].m_0;
                    }
                }
            } else {
                restartMovingAnim(p, *(s32*)(p + 0x244));
            }
        }
    }
end:
    ;
}

extern "C" void fn_80360914(u8* p) {
    *(f32*)(p + 0x26c) = 0.0f;
    *(s32*)(p + 0x264) = 0;
    *(f32*)(p + 0x25c) = 0.0f;
    if (*(s32*)(p + 0x270) != 0 && *(s32*)(p + 0x27c) == 6) {
        u8* e = *(u8**)(p + 0x2b8);
        if (e != NULL) {
            *(u32*)(e + 0xf4) |= 1;
            *(s32*)(e + 0x24) = 1;
            *(u8**)(p + 0x2b8) = SpawnParticleEffect(*(s32*)(p + 4), p + 0xc, lbl_80542A40, 0x171, *(s8*)(p + 0x24c), *(s8*)(p + 0x24d), 0, 0, 1);
        }
    }
    *(s32*)(p + 0x27c) = (s32)*(*(f32**)(p + 0x284))++;
    switch (*(u32*)(p + 0x27c)) {
    case 0:
        *(s32*)(p + 0x278) = 0;
        *(f32*)(p + 0x268) = *(*(f32**)(p + 0x284))++;
        *(f32*)(p + 0x288) = *(*(f32**)(p + 0x284))++;
        if (-1000.0f == *(f32*)(p + 0x288)) {
            *(f32*)(p + 0x288) = *(f32*)(p + 0xc);
        }
        *(f32*)(p + 0x28c) = *(*(f32**)(p + 0x284))++;
        if (-1000.0f == *(f32*)(p + 0x28c)) {
            *(f32*)(p + 0x28c) = *(f32*)(p + 0x10);
        }
        *(f32*)(p + 0x290) = *(*(f32**)(p + 0x284))++;
        {
            f32 ang = JMath::atanTable_.atan2_(*(f32*)(p + 0x28c) - *(f32*)(p + 0x10),
                                               *(f32*)(p + 0x288) - *(f32*)(p + 0xc));
            *(s16*)(p + 0x254) = (s16)(ang * lbl_80542A14);
        }
    setVelocity:
#if defined(VERSION_G4SP01)
        *(f32*)(p + 0x268) = actorStep(p, *(f32*)(p + 0x268));
#endif
        *(f32*)(p + 0x3c) = *(f32*)(p + 0x268) * sincosTable___5JMath[(*(s16*)(p + 0x254) >> 5) & 0x7ff].cos;
        *(f32*)(p + 0x40) = *(f32*)(p + 0x268) * sincosTable___5JMath[(*(s16*)(p + 0x254) >> 5) & 0x7ff].sin;
        *(s32*)(p + 0x248) = *(s32*)(p + 0x244);
        if (*(s32*)(p + 0x270) == 0) {
            f32 ang = JMath::atanTable_.atan2_(*(f32*)(p + 0x40), *(f32*)(p + 0x3c));
            u16 q = (u16)(s32)(ang * lbl_80542A14);
            if (q >= 0x2000 && q < 0x6000) {
                *(s32*)(p + 0x274) = 3;
            } else if (q >= 0x6000 && q < 0xa000) {
                *(s32*)(p + 0x274) = 1;
            } else if (q >= 0xa000 && q < 0xe000) {
                *(s32*)(p + 0x274) = 2;
            } else {
                *(s32*)(p + 0x274) = 0;
            }
            *(s32*)(p + 0x244) = lbl_80474020[*(s32*)(p + 0x274)];
            if (*(u8*)(p + 0x2b0) == 1) {
                if ((*(s32*)(p + 0x248) & 1) == 1 || RandomInt(100) < 5 ||
                    (*(s32*)(p + 0x250) == 0 && *(s32*)(p + 0x27c) != 0 &&
                     *(s32*)(p + 0x27c) != 1 && *(f32*)(p + 0x26c) < lbl_80542A38)) {
                    *(s32*)(p + 0x244) += 1;
                    if ((*(u32*)(p + 0x248) & 1) == 0) {
                        restartMovingAnim(p, *(s32*)(p + 0x244));
                        *(s32*)(p + 0x240) = 4;
                        *(s32*)(p + 0x234) = 0;
                        advanceMovingAnim(p, *(s32*)(p + 0x244));
                        *(s32*)(p + 0x240) = 0;
                        *(s32*)(p + 0x234) = 6;
                    } else {
                        s32 animation = *(s32*)(p + 0x244);
                        MovingAnimFrame* table = (MovingAnimFrame*)lbl_804ADA98[animation];
                        s32 index = *(s32*)(p + 0x240);
                        if (index == 0) *(s32*)(p + 0x23c) = table[4].m_0;
                        else {
                            index -= 1;
                            *(s32*)(p + 0x23c) = table[index].m_0;
                        }
                    }
                } else {
                    restartMovingAnim(p, *(s32*)(p + 0x244));
                }
            }
        }
        break;
    case 1:
        *(s32*)(p + 0x278) = 0;
        *(f32*)(p + 0x268) = *(*(f32**)(p + 0x284))++;
        *(f32*)(p + 0x258) = *(*(f32**)(p + 0x284))++;
        goto setVelocity;
    case 2:
    case 4:
        *(s32*)(p + 0x278) = 0;
        *(f32*)(p + 0x268) = *(*(f32**)(p + 0x284))++;
        *(s32*)(p + 0x260) = (s32)*(*(f32**)(p + 0x284))++;
        if (*(s32*)(p + 0x27c) == 2) {
            if ((u16)*(s16*)(p + 0x254) <= (u16)*(s32*)(p + 0x260)) {
                *(s32*)(p + 0x260) = *(s32*)(p + 0x260) - (u16)*(s16*)(p + 0x254);
            } else {
                *(s32*)(p + 0x260) = 0x10000 - (u16)*(s16*)(p + 0x254) + *(s32*)(p + 0x260);
            }
        } else {
            if ((u16)*(s16*)(p + 0x254) >= (u16)*(s32*)(p + 0x260)) {
                *(s32*)(p + 0x260) = (u16)*(s16*)(p + 0x254) - *(s32*)(p + 0x260);
            } else {
                *(s32*)(p + 0x260) = 0x10000 - *(s32*)(p + 0x260) + (u16)*(s16*)(p + 0x254);
            }
        }
        *(f32*)(p + 0x26c) = *(*(f32**)(p + 0x284))++;
        goto setVelocity;
    case 3:
    case 5:
        *(s32*)(p + 0x278) = 0;
        *(f32*)(p + 0x268) = *(*(f32**)(p + 0x284))++;
        *(s32*)(p + 0x260) = (s32)*(*(f32**)(p + 0x284))++;
        *(f32*)(p + 0x26c) = *(*(f32**)(p + 0x284))++;
        goto setVelocity;
    case 6:
        *(s32*)(p + 0x278) = 1;
        *(s32*)(p + 0x280) = actorFrames(p, (s32)*(*(f32**)(p + 0x284))++);
        if (*(s32*)(p + 0x270) == 0) {
            *(s32*)(p + 0x234) = 0;
            *(s32*)(p + 0x240) = 0;
            SwingRecord_Choose(p + 0x2a0);
        } else {
            u8* e = *(u8**)(p + 0x2b8);
            if (e != NULL) {
                *(u32*)(e + 0xf4) |= 1;
                *(s32*)(e + 0x24) = 1;
                *(u8**)(p + 0x2b8) = SpawnParticleEffect(*(s32*)(p + 4), p + 0xc, lbl_80542A40, 0x184, *(s8*)(p + 0x24c), *(s8*)(p + 0x24d), 0, 0, 1);
            }
        }
        *(JGeometry::TVec3<f32>*)(p + 0x3c) = JGeometry::TVec3<f32>(0.0f, 0.0f, 0.0f);
        *(s16*)(p + 0x254) = 0;
        break;
    case 7:
        if (*(s32*)(p + 0x270) != 0) {
            releaseEffects(p);
        } else {
            *(s32*)(p + 0x278) = 3;
            *(s32*)(p + 0x244) = RandomInt(2) + 8;
            restartMovingAnim(p, *(s32*)(p + 0x244));
        }
        break;
    case 8:
        if (*(s32*)(p + 0x270) != 0) {
            releaseEffects(p);
        } else {
            *(s32*)(p + 0x278) = 2;
            *(f32*)(p + 0x268) = *(*(f32**)(p + 0x284))++;
            *(f32*)(p + 0x288) = *(*(f32**)(p + 0x284))++;
            *(f32*)(p + 0x28c) = *(*(f32**)(p + 0x284))++;
            *(f32*)(p + 0x290) = *(*(f32**)(p + 0x284))++;
            *(s32*)(p + 0x244) = RandomInt(2) + 10;
            restartMovingAnim(p, *(s32*)(p + 0x244));
        }
        break;
    case 9:
        if (*(s32*)(p + 0x270) == 0) {
            releaseEffects(p);
        } else {
            *(s32*)(p + 0x278) = 4;
            *(f32*)(p + 0x26c) = 3.0f;
        }
        break;
    case 10:
        if (*(s32*)(p + 0x270) == 0) {
            releaseEffects(p);
        } else {
            *(s32*)(p + 0x278) = 5;
            *(f32*)(p + 0x26c) = 15.0f;
        }
        break;
    case 11:
        releaseEffects(p);
        break;
    case 12:
        *(f32*)(p + 0xc) = *(*(f32**)(p + 0x284))++;
        *(f32*)(p + 0x10) = *(*(f32**)(p + 0x284))++;
        *(f32*)(p + 0x14) = *(*(f32**)(p + 0x284))++;
        fn_80360914(p);
        break;
    case 13:
        *(u8*)(p + 0x294) = 1;
        fn_80360914(p);
        break;
    case 14:
        *(u8*)(p + 0x2b0) = 0;
        fn_80360914(p);
        break;
    case 15:
        *(u8*)(p + 0x2b0) = 1;
        fn_80360914(p);
        break;
    }
}

extern "C" void fn_803613D0(u8* param_1) {
  u8* e = *(u8**)(param_1 + 0x2b4);
  if (e != 0) {
    *(u32*)(e + 0xf4) |= 1;
    *(s32*)(e + 0x24) = 1;
    *(u8**)(param_1 + 0x2b4) = 0;
  }
  e = *(u8**)(param_1 + 0x2b8);
  if (e != 0) {
    *(u32*)(e + 0xf4) |= 1;
    *(s32*)(e + 0x24) = 1;
    *(u8**)(param_1 + 0x2b8) = 0;
  }
}

extern "C" char sEnemyGcSpriteFile[];
extern "C" const u16 sOwlYawOffsets[4];
extern "C" void Actor_DrawSprite(void* this_, const char* name, s32 id, DrawRec* rec, s32 p5, f32 a, f32 b);
extern "C" void Actor_DrawShadow(s32 room, void* pos, DrawRec* rec, s32 mask, const char* name, s32 id, s32 e);
// Draws the owl's sprite (frame +0x23C of enemy_gc) turned about Y by its yaw (+0x254) minus the offset for
// its facing (+0x274). The draw layer depends on the scene (+0x250) and, in scene 1, on its height: between
// y 740 and 952 it's drawn behind with a sprite shadow copy (0x407) on the TV.
extern "C" void Owl_DrawTurned(u8* owl) {
    DrawRec rec;
    f32 rotMtx[3][4];
    u8 withShadow = 0;
    s32 scene = *(s32*)(owl + 0x250);

    if (scene == 1) {
        f32 y = *(f32*)(owl + 0x10);
        if (y >= 580.0f && y < 740.0f) {
            rec.b1c = 0;
            rec.b1d = 1;
            withShadow = 0;
        } else if (y >= 740.0f && y < 952.0f) {
            rec.b1c = 1;
            rec.b1d = 2;
            withShadow = 1;
        } else {
            rec.b1c = 1;
            rec.b1d = 2;
            withShadow = 0;
        }
    } else if (scene == 0x10) {
        rec.b1d = 2;
    } else if (scene == 0) {
        rec.b1c = 1;
        rec.b1d = 2;
    }

    rec.b1f = 0;
    // Y-axis rotation matrix
    u32 yaw = (u16)*(s16*)(owl + 0x254) - sOwlYawOffsets[*(s32*)(owl + 0x274)];
    f32 cos;
    f32 sin = sincosTable___5JMath[(yaw >> 5) & 0x7ff].sin;
    cos = sincosTable___5JMath[(yaw >> 5) & 0x7ff].cos;
    rotMtx[1][1] = 1.0f;
    rotMtx[0][2] = sin;
    rotMtx[0][0] = cos;
    rotMtx[2][0] = -sin;
    rotMtx[2][2] = cos;
    rotMtx[2][1] = 0.0f;
    rotMtx[1][2] = 0.0f;
    rotMtx[1][0] = 0.0f;
    rotMtx[0][1] = 0.0f;
    rotMtx[0][3] = 0.0f;
    rotMtx[1][3] = 0.0f;
    rotMtx[2][3] = 0.0f;
    rec.w18 = rotMtx;

    if (withShadow == 0) {
        Actor_DrawSprite(owl, sEnemyGcSpriteFile, *(s32*)(owl + 0x23c) + 0x3e0, &rec, 7, 1.0f, 1.0f);
    } else {
        Actor_DrawSprite(owl, sEnemyGcSpriteFile, *(s32*)(owl + 0x23c) + 0x3e0, &rec, -1, 1.0f, 1.0f);
        rec.b1c = 0;
        rec.b1d = 0xff;
        s32 frame = *(s32*)(owl + 0x23c) + 0x3e0;
        if (*(u32*)(owl + 0x138) == 0) {
            Actor_DrawShadow(*(s32*)(owl + 4), owl + 0xc, &rec, 0x407, sEnemyGcSpriteFile, frame, 0);
        }
    }
}

static inline void resetDrawRec(DrawRec& rec) {
    for (u32 i = 0; (u8)i < 0x10; i += 8) {
        rec.ids[(u8)i] = i;
        rec.ids[(u8)(i + 1)] = i + 1;
        rec.ids[(u8)(i + 2)] = i + 2;
        rec.ids[(u8)(i + 3)] = i + 3;
        rec.ids[(u8)(i + 4)] = i + 4;
        rec.ids[(u8)(i + 5)] = i + 5;
        rec.ids[(u8)(i + 6)] = i + 6;
        rec.ids[(u8)(i + 7)] = i + 7;
    }
    rec.w10 = -1; rec.w14 = 0; rec.w18 = 0;
    rec.b1c = 0; rec.b1d = 0; rec.b1e = 0; rec.b1f = 1;
    rec.b20 = 1; rec.b21 = 0; rec.b22 = 0; rec.b23 = 0;
    rec.b24 = 0; rec.b25 = 0; rec.b26 = 1; rec.w28 = 3;
    rec.b2c = 1; rec.b2d = 0; rec.b2e = 0;
    rec.w30 = -1; rec.w34 = 0; rec.w38 = 2;
}

// Draws the actor's two sprites (0x279, then 0x27a rotated about Y by the
// angle at +0x2a4 and raised 21 units), each with a translucent 0x407 copy on
// the TV when +0x138 is clear; the position is restored afterwards.
extern "C" void fn_803616FC(u8* actor) {
    DrawRec rec;
    f32 rotMtx[3][4];
    JGeometry::TVec3<f32> savedPos;
    rec.b1f = 0;
    savedPos = *(JGeometry::TVec3<f32>*)(actor + 0xc);
    Actor_DrawSprite(actor, sEnemyGcSpriteFile, 0x279, &rec, -1, 1.0f, 1.0f);
    ((u8*)&rec)[0x13] = 0xc8; // colour alpha
    if (*(u32*)(actor + 0x138) == 0)
        Actor_DrawShadow(*(s32*)(actor + 4), actor + 0xc, &rec, 0x407, sEnemyGcSpriteFile, 0x279, 0);
    resetDrawRec(rec);
    rec.b1f = 0;
    rec.b1d = 1;

    // Y-axis rotation matrix
    rotMtx[0][3] = 0.0f;
    rotMtx[1][3] = 0.0f;
    rotMtx[2][3] = 0.0f;
    f32 cos;
    f32 sin = sincosTable___5JMath[(*(s16*)(actor + 0x2a4) >> 5) & 0x7ff].sin;
    cos = sincosTable___5JMath[(*(s16*)(actor + 0x2a4) >> 5) & 0x7ff].cos;
    rotMtx[1][1] = 1.0f;
    rotMtx[0][2] = sin;
    rotMtx[0][0] = cos;
    rotMtx[2][0] = -sin;
    rotMtx[2][2] = cos;
    rotMtx[2][1] = 0.0f;
    rotMtx[1][2] = 0.0f;
    rotMtx[1][0] = 0.0f;
    rotMtx[0][1] = 0.0f;
    rec.w18 = rotMtx;

    *(f32*)(actor + 0x10) += -21.0f;
    Actor_DrawSprite(actor, sEnemyGcSpriteFile, 0x27a, &rec, -1, 1.0f, 1.0f);
    *(f32*)(actor + 0x10) -= -21.0f;
    ((u8*)&rec)[0x13] = 0xc8;
    *(f32*)(actor + 0x10) += -10.5f;
    if (*(u32*)(actor + 0x138) == 0)
        Actor_DrawShadow(*(s32*)(actor + 4), actor + 0xc, &rec, 0x407, sEnemyGcSpriteFile, 0x27a, 0);
    *(f32*)(actor + 0x10) -= -10.5f;
    *(JGeometry::TVec3<f32>*)(actor + 0xc) = savedPos;
}

extern "C" char sEnemyBoth2SpriteFile[];
extern "C" void fn_803616FC(u8* param_1);
extern const f32 lbl_80542A40;
#pragma opt_lifetimes off
static inline void drawOwlDefault(u8* param_1) {
    DrawRec rec;
    rec.b1f = 0;
    Actor_DrawSprite(param_1, sEnemyGcSpriteFile, *(s32*)(param_1 + 0x23c) + 0x25c, &rec, -1, 1.0f, 1.0f);
    *(u8*)((u8*)&rec + 0x13) = 200;
    s32 id = *(s32*)(param_1 + 0x23c) + 0x25c;
    if (*(u32*)(param_1 + 0x138) == 0) {
        Actor_DrawShadow(*(s32*)(param_1 + 4), param_1 + 0xc, &rec, 0x407, sEnemyGcSpriteFile, id, 0);
    }
}

// Draws the actor once it's visible (+0x2B0): normally by its draw mode (+0x278: 1, 0, or the
// default enemy_gc sprite); otherwise frame +0x238 + +0x23C of enemy_both2_sob.bin, with a
// sprite shadow (0x407: ACTOR_SHADOW_SPRITE | ACTOR_SHADOW_FADE_WITH_ACTOR) on the TV.
extern "C" void Owl_Draw(u8* owl) {
    if (*(u8*)(owl + 0x2b0) != 0) {
        if (*(s32*)(owl + 0x270) == 0) {
            if (*(s32*)(owl + 0x278) == 1) {
                fn_803616FC(owl);
            } else if (*(s32*)(owl + 0x278) == 0) {
                Owl_DrawTurned(owl);
            } else {
                drawOwlDefault(owl);
            }
        } else {
            DrawRec rec;
            rec.b1f = 0;
            rec.b1c = *(u8*)(owl + 0x24c);
            rec.b1d = *(u8*)(owl + 0x24d);
            Actor_DrawSprite(owl, sEnemyBoth2SpriteFile, *(s32*)(owl + 0x238) + *(s32*)(owl + 0x23c), &rec, -1, 1.0f, 1.0f);
            if (*(s8*)(owl + 0x24c) < 0) {
                rec.b1c = 0;
            }
            s32 frame = *(s32*)(owl + 0x238) + *(s32*)(owl + 0x23c);
            if (*(u32*)(owl + 0x138) == 0) {
                Actor_DrawShadow(*(s32*)(owl + 4), owl + 0xc, &rec, 0x407, sEnemyBoth2SpriteFile, frame, 0);
            }
        }
    }
}
#pragma opt_lifetimes reset
extern "C" void fn_80361DAC(u8* param_1) {
    if (*(s32*)(param_1 + 0x280) != 0) {
        *(s32*)(param_1 + 0x280) = *(s32*)(param_1 + 0x280) - 1;
    }
    if (*(s32*)(param_1 + 0x234) != 0) {
        *(s32*)(param_1 + 0x234) = *(s32*)(param_1 + 0x234) - 1;
    }
    do {
    } while (fn_8035F3C0(param_1) != 0);
    (((FsaState*)param_1)->*lbl_804ADA50[*(s32*)(param_1 + 0x278)].fn)();
    if (*(u8*)(param_1 + 0x2b0) == 0) {
        if (*(u8**)(param_1 + 0x2b4) != 0) {
            UpdateEmitterPosition(*(u8**)(param_1 + 0x2b4), param_1 + 0xc, -2, -2, 1);
        }
        if (*(u8**)(param_1 + 0x2b8) != 0) {
            UpdateEmitterPosition(*(u8**)(param_1 + 0x2b8), param_1 + 0xc, -2, -2, 1);
        }
    } else {
        if (*(u8**)(param_1 + 0x2b4) != 0) {
            UpdateEmitterPosition(*(u8**)(param_1 + 0x2b4), param_1 + 0xc, *(s8*)(param_1 + 0x24c), *(s8*)(param_1 + 0x24d), 1);
        }
        if (*(u8**)(param_1 + 0x2b8) != 0) {
            UpdateEmitterPosition(*(u8**)(param_1 + 0x2b8), param_1 + 0xc, *(s8*)(param_1 + 0x24c), *(s8*)(param_1 + 0x24d), 1);
        }
    }
}

// Initializes the owl's scripted movement, particle effects, and associated actors from its spawn parameters.
extern "C" void fn_80361ECC(u8* owl) {
    s32 actorIndex;
    *(f32*)(owl + 0x44) = 0.0f;
    *(f32*)(owl + 0x40) = 0.0f;
    *(f32*)(owl + 0x3c) = 0.0f;
    *(s32*)(owl + 0x230) = 0;
    *(s32*)(owl + 0x234) = 0;
    *(s32*)(owl + 0x238) = 0;
    *(s32*)(owl + 0x23c) = 0;
    *(s32*)(owl + 0x240) = 0;
    *(s32*)(owl + 0x248) = 0;
    *(s32*)(owl + 0x244) = 0;
    *(s16*)(owl + 0x254) = 0;
    *(f32*)(owl + 0x25c) = 0.0f;
    *(f32*)(owl + 0x258) = 0.0f;
    *(s32*)(owl + 0x264) = 0;
    *(s32*)(owl + 0x260) = 0;
    *(f32*)(owl + 0x268) = 0.0f;
    *(f32*)(owl + 0x26c) = 0.0f;
    *(s32*)(owl + 0x270) = *(u32*)(owl + 0x90) & 7;
    *(s32*)(owl + 0x274) = 0;
    *(s32*)(owl + 0x250) = (*(u32*)(owl + 0x90) >> 3) & 0x1f;
    *(u8*)(owl + 0x2b0) = 1;
    *(s32*)(owl + 0x280) = 0;
    *(f32*)(owl + 0x290) = 0.0f;
    *(f32*)(owl + 0x28c) = 0.0f;
    *(f32*)(owl + 0x288) = 0.0f;
    *(u8*)(owl + 0x294) = 0;
    *(void**)(owl + 0x2b4) = NULL;
    *(void**)(owl + 0x2b8) = NULL;
    *(void**)(owl + 0x29c) = NULL;

#if !defined(EOWL_RETAIL)
    // The scene field has five bits, but there are only 22 script pointers per table.
    if (*(u32*)(owl + 0x250) >= sizeof(owlScripts) / sizeof(owlScripts[0])) {
        owl[0x11c] = 0;
        return;
    }
#endif
    if ((*(u32*)(owl + 0x90) & 0x100) == 0) {
        if (owlPartnerFlags[*(s32*)(owl + 0x250)] == 1) {
            *(u8*)(owl + 0x2b0) = 0;
            Actor_CreateByID(GetActorPool(), 'EOWL', *(s32*)(owl + 4), owl + 0xc, *(u32*)(owl + 0x90) | 0x100, -1, -1);
            *(const u8**)(owl + 0x298) = owlTriggers[*(s32*)(owl + 0x250)];
            *(const u8**)(owl + 0x284) = owlScripts[*(s32*)(owl + 0x250)];
        } else {
            *(const u8**)(owl + 0x298) = owlTriggers[*(s32*)(owl + 0x250)];
            *(const u8**)(owl + 0x284) = owlScripts[*(s32*)(owl + 0x250)];
        }
    } else {
        *(const void**)(owl + 0x298) = owlPartnerPath;
        *(const u8**)(owl + 0x284) = owlPartnerScripts[*(s32*)(owl + 0x250)];
    }

    *(s8*)(owl + 0x24c) = 1;
    *(s8*)(owl + 0x24d) = 1;
    if (*(s32*)(owl + 0x270) == 0) {
        fn_80360914(owl);
    } else {
        *(u32*)(owl + 0x238) = owlEffects[*(s32*)(owl + 0x270) - 1];
        fn_80360914(owl);
        if ((*(u32*)(owl + 0x90) & 0x100) != 0) {
            *(u8**)(owl + 0x2b4) = SpawnParticleEffect(*(s32*)(owl + 4), owl + 0xc, 1.0f, 0x32c, *(s8*)(owl + 0x24c), *(s8*)(owl + 0x24d), 0, 0, 1);
            *(u8**)(owl + 0x2b8) = SpawnParticleEffect(*(s32*)(owl + 4), owl + 0xc, 1.0f, 0x171, *(s8*)(owl + 0x24c), *(s8*)(owl + 0x24d), 0, 0, 1);
            u8* emitter = *(u8**)(owl + 0x2b4);
            if (emitter != NULL) {
                s32 effectVariant = *(s32*)(owl + 0x270);
#if !defined(EOWL_RETAIL)
                // Retail assumes variants 1-6. Custom levels can encode 7.
                if ((u32)(effectVariant - 1) >= sizeof(owlPalette.colors) / sizeof(OwlColor)) {
                    emitter[0xbc] = emitter[0xbd] = emitter[0xbe] = 0;
                } else
#endif
                {
                    emitter[0xbc] = owlPalette.colors[effectVariant - 1].r;
                    emitter[0xbd] = owlPalette.colors[effectVariant - 1].g;
                    emitter[0xbe] = owlPalette.colors[effectVariant - 1].b;
                }
            }
        }
    }

    if ((*(u32*)(owl + 0x90) & 0x100) == 0) {
        if (*(s32*)(owl + 0x250) == 0x12) {
            Actor_CreateByID(GetActorPool(), 'ELK2', *(s32*)(owl + 4), owl + 0xc, 0, -1, -1);
            static JGeometry::TVec3<f32> spawnOffsets[4] = {
                JGeometry::TVec3<f32>(-18.0f, -126.0f, 0.0f),
                JGeometry::TVec3<f32>(18.0f, -126.0f, 0.0f),
                JGeometry::TVec3<f32>(-26.0f, -156.0f, 0.0f),
                JGeometry::TVec3<f32>(26.0f, -156.0f, 0.0f),
            };
            for (actorIndex = 0; actorIndex < 4; actorIndex++) {
                Actor_CreateByID(GetActorPool(), 'EETC', *(s32*)(owl + 4), &(*(JGeometry::TVec3<f32>*)(owl + 0xc) + spawnOffsets[actorIndex]), ((actorIndex + 0x26) << 5) | 4 | 0x80000000, -1, -1);
            }
        } else if (*(s32*)(owl + 0x250) == 0x13) {
            Actor_CreateByID(GetActorPool(), 'EETC', *(s32*)(owl + 4), owl + 0xc, 0x10, -1, -1);
            *(s32*)(owl + 0x230) = 1;
            SetPlayerPoseAtPosition(0, JGeometry::TVec3<f32>(0.0f, 0.0f, 0.0f), *(s32*)(owl + 0x238) + *(s32*)(owl + 0x23c), 0xff, -0x80, -0x80, 1);
        }
        s32 actorCount = getActorList()->getCount();
        for (actorIndex = 0; actorIndex < actorCount; actorIndex++) {
            u8* actor = getActorList()->getActor(actorIndex);
            if (actor != NULL && *(u32*)(actor + 0x1a0) == 'ENDM' && *(u8*)(actor + 0x11c) == 1) {
                *(u8**)(owl + 0x29c) = actor;
                break;
            }
        }
    }
}

#include "JSystem/JAudio/JASFakeMatchFSA.h"

