#define GAME_ACTOR_USE_SDK_VEC
#include "types.h"
#include "Game/Actor.h"
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JGeometry/Box.h"


extern "C" char __vt__4RASN[];
extern "C" void __dt__5ActorFv(void* this_, int flag);
extern "C" void __dl__FPv(void* p);
extern "C" void* fn_8028DD78(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        *(void**)this_ = __vt__4RASN;
        __dt__5ActorFv(this_, 0);
        if (freeFlag > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

extern "C" f32* fn_8023E724(s32 index);
extern "C" s32 fn_80138A30(s32 value);
extern "C" s32 fn_8022E970(s32 value);
extern "C" u8 fn_8022F514(s32 index);
extern "C" s32 fn_8022F340(s32 index);
extern "C" s32 fn_8022F3DC(s32 value);
extern "C" s32 lbl_8053AAF8;
extern "C" void fn_8028DDD8(u8* param_1, s32* param_2) {
    f32 local[4];
    f32* pf;
    s32 i;
    s32 j;
    s32 k;
    s32 t;

    pf = local;
    for (i = 0; i < 4; i++, pf++) {
        s32 kind = *(s32*)(param_1 + 0x90) & 0xf;
        if (kind == 6 || kind == 7) {
            *pf = fn_8023E724(i)[1];
        } else {
            *pf = fn_8023E724(i)[0];
        }
    }

    switch (fn_80138A30(lbl_8053AAF8)) {
    case 2:
        k = 1;
        if (local[0] <= local[1]) {
            param_2[0] = 0;
            if (fn_8022E970(0) > 1) {
                for (i = 0; i < 4; i++) {
                    if (fn_8022F514(i) && fn_8022F340(i) == 0) {
                        param_2[k++] = i;
                    }
                }
            }
            param_2[k++] = 1;
            if (fn_8022E970(1) > 1) {
                for (i = 0; i < 4; i++) {
                    if (fn_8022F514(i) && fn_8022F340(i) == 1) {
                        param_2[k++] = i;
                    }
                }
            }
        } else {
            param_2[0] = 1;
            if (fn_8022E970(1) > 1) {
                for (i = 0; i < 4; i++) {
                    if (fn_8022F514(i) && fn_8022F340(i) == 1) {
                        param_2[k++] = i;
                    }
                }
            }
            param_2[k++] = 0;
            if (fn_8022E970(0) > 1) {
                for (i = 0; i < 4; i++) {
                    if (fn_8022F514(i) && fn_8022F340(i) == 0) {
                        param_2[k++] = i;
                    }
                }
            }
        }
        break;
    case 3:
        param_2[0] = 0;
        param_2[1] = 1;
        param_2[2] = 2;
        param_2[3] = 3;
        for (i = 0; i < 2; i++) {
            if (local[param_2[i]] > local[param_2[i + 1]]) {
                t = param_2[i];
                param_2[i] = param_2[i + 1];
                param_2[i + 1] = t;
                i = -1;
            }
        }
        t = fn_8022F3DC(3);
        for (j = 0; j < 3; j++) {
            if (t == param_2[j]) {
                if (j == 2) {
                    param_2[3] = 3;
                } else {
                    for (k = 3; k > j + 1; k--) {
                        param_2[k] = param_2[k - 1];
                    }
                    param_2[j + 1] = 3;
                }
            }
        }
        break;
    case 4:
        param_2[0] = 0;
        param_2[1] = 1;
        param_2[2] = 2;
        param_2[3] = 3;
        for (i = 0; i < 3; i++) {
            if (local[param_2[i]] > local[param_2[i + 1]]) {
                t = param_2[i];
                param_2[i] = param_2[i + 1];
                param_2[i + 1] = t;
                i = -1;
            }
        }
        break;
    case 1:
    default:
        param_2[0] = 0;
        param_2[1] = 1;
        param_2[2] = 2;
        param_2[3] = 3;
        break;
    }
}

extern "C" void fn_8028E1E8(void) {
}

extern "C" u8* fn_802D6A9C(void);
extern "C" void fn_802D9FF4(u8*, s32, s32);
extern "C" u8 fn_8023EA28(s32);
extern "C" s32 fn_8023DE58(s32);
extern "C" void fn_802381B8(s32);
extern "C" u8 fn_8023F264(s32);
extern "C" u8 fn_802300EC(s32);
extern "C" u8 fn_80230188(s32);
extern "C" u8 fn_80236B50(s32);
extern "C" u8 fn_8022F478(s32);
extern "C" u8 fn_8023ED8C(s32);
extern "C" void fn_80230C6C(s32);
extern "C" void fn_8037AE00(void*);
extern "C" void fn_8037AE30(void*);
extern "C" void fn_80230AD4(s32);
extern "C" void fn_80230BF4(s32, s32);
extern "C" void fn_80230FD0(s32, s32);
extern "C" void fn_802303FC(s32, JGeometry::TVec3<f32>*, u8);
extern "C" void fn_8022E088(s32, s32, JGeometry::TVec3<f32>*);
extern "C" u8 fn_802265DC(JGeometry::TVec3<f32>*, s32, s32);
extern "C" u16 fn_8023CBC0(s32);
extern "C" void fn_80230498(s32, JGeometry::TVec3<f32>*, s32, s32, s32, s32, s32);
extern "C" void fn_8043A608(void*);
extern "C" void fn_8043ABCC(void*, s32, s32);
extern "C" void fn_80136798(s32, s32, s32);
extern "C" void fn_80231368(void);
extern "C" void fn_8022CA6C(s32, s32, s32);
extern "C" void fn_80230224(s32, s32);
extern "C" void* lbl_8053AD70;
extern "C" void* lbl_8053AED0;

struct RasnRoomModes {
    u8 pad_0x0[0x131df];
    u8 mode[16];
};

inline u8 rasnRoomMode(u32 room) {
    RasnRoomModes* g = (RasnRoomModes*)fn_802D6A9C();
    return g->mode[room];
}

inline bool rasnPlayerInRoom(s32 room, s32 player) {
    return room == fn_8023DE58(player);
}

inline bool rasnPlayerOutOfRoom(s32 room, s32 player) {
    return fn_8023DE58(player) != room;
}

struct Rasn {
    u8 pad_0x0[0x238];
    JGeometry::TVec3<f32> target[4]; // 0x238
    s32 alpha;                       // 0x268
};

inline JGeometry::TVec3<f32>& rasnTarget(u8* self, s32 index) {
    return ((Rasn*)self)->target[index];
}

inline bool rasnBoxContains(const JGeometry::TBox2f& box, f32 x, f32 y) {
    bool inside = false;
    if (x >= box.i.x && y >= box.i.y && x < box.f.x && y < box.f.y) {
        inside = true;
    }
    return inside;
}

struct RasnRect {
    f32 v[4];
};

inline bool rasnSameRoom(s32 a, s32 b) {
    return a == b;
}

inline bool rasnPosInBox(const JGeometry::TVec3<f32>& pos, const JGeometry::TBox2f& box) {
    bool inside = false;
    f32 x = pos.x;
    if (x >= box.i.x) {
        f32 y = pos.y;
        if (y >= box.i.y && x < box.f.x && y < box.f.y) {
            inside = true;
        }
    }
    return inside;
}

inline bool rasnBoxContains(const JGeometry::TBox2f& box, const JGeometry::TVec3<f32>& pos) {
    bool inside = false;
    if (pos.x >= box.i.x && pos.y >= box.i.y && pos.x < box.f.x && pos.y < box.f.y) {
        inside = true;
    }
    return inside;
}

inline s32 rasnKind(u8* self) {
    return *(s32*)(self + 0x90) & 0xf;
}

inline s32 rasnOffsetX(u8* self) {
    s32 v = (*(u32*)(self + 0x90) >> 16) & 0x7f;
    if (*(u32*)(self + 0x90) & 0x800000) {
        v = -v;
    }
    return v;
}

struct RasnParam {
    u32 pad : 7;
    u32 noFade : 1;
    u32 xNeg : 1;
    u32 xMag : 7;
    u32 yNeg : 1;
    u32 yMag : 7;
    s32 sound : 4;
    u32 kind : 4;
};

inline s32 rasnOffsetY(u8* self) {
    s32 v;
    if (*(u32*)(self + 0x90) & 0x8000) {
        v = -(s32)((*(u32*)(self + 0x90) >> 8) & 0x7f);
    } else {
        v = (*(u32*)(self + 0x90) >> 8) & 0x7f;
    }
    return v;
}

#define RASN_OFFSET_X(self) \
    ((*(u32*)((self) + 0x90) & 0x800000) ? -(s32)((*(u32*)((self) + 0x90) >> 16) & 0x7f) \
                                         : (s32)((*(u32*)((self) + 0x90) >> 16) & 0x7f))

inline s32 rasnDecodeY(u32 param) {
    s32 v = (param >> 8) & 0x7f;
    if (param & 0x8000) {
        v = -v;
    }
    return v;
}

inline s32 rasnShiftX(u8* self) {
    if (*(u32*)(self + 0x90) & 0x800000) {
        return -(s32)((*(u32*)(self + 0x90) >> 16) & 0x7f);
    }
    return (*(u32*)(self + 0x90) >> 16) & 0x7f;
}

inline s32 rasnShiftY(u8* self) {
    if (*(u32*)(self + 0x90) & 0x8000) {
        return -(s32)((*(u32*)(self + 0x90) >> 8) & 0x7f);
    }
    return (*(u32*)(self + 0x90) >> 8) & 0x7f;
}

inline s32 rasnShiftX2(u8* self) {
    s32 v = (*(u32*)(self + 0x90) >> 16) & 0x7f;
    return (*(u32*)(self + 0x90) & 0x800000) ? -v : v;
}

inline s32 rasnApplySign(s32 v, u32 negative) {
    if (negative) {
        v = -v;
    }
    return v;
}

#define RASN_OFFSET_Y(self) \
    ((*(u32*)((self) + 0x90) & 0x8000) ? -(s32)((*(u32*)((self) + 0x90) >> 8) & 0x7f) \
                                       : (s32)((*(u32*)((self) + 0x90) >> 8) & 0x7f))

inline int rasnT1(u8* self) {
    if (*(u32*)(self + 0x90) & 0x800000) {
        return -(int)((*(u32*)(self + 0x90) >> 16) & 0x7f);
    }
    return (*(u32*)(self + 0x90) >> 16) & 0x7f;
}

inline s32 rasnT2(u8* self) {
    u32 v = (*(u32*)(self + 0x90) >> 8) & 0x7f;
    if (*(u32*)(self + 0x90) & 0x8000) {
        v = -v;
    }
    return v;
}

inline s32 rasnT3(u8* self) {
    u8 mag = (*(u32*)(self + 0x90) >> 16) & 0x7f;
    s32 v = mag;
    if (*(u32*)(self + 0x90) & 0x800000) {
        v = -v;
    }
    return v;
}

inline s32 rasnT4(u8* self) {
    u8 mag = (*(u32*)(self + 0x90) >> 8) & 0x7f;
    return (*(u32*)(self + 0x90) & 0x8000) ? -mag : mag;
}

inline s32 rasnT5(u8* self) {
    u32 sign = *(u32*)(self + 0x90) & 0x800000;
    s32 v = (*(u32*)(self + 0x90) >> 16) & 0x7f;
    if (sign) {
        v = -v;
    }
    return v;
}

inline f32 rasnT6(u8* self) {
    s32 v = (*(u32*)(self + 0x90) >> 8) & 0x7f;
    if (*(u32*)(self + 0x90) & 0x8000) {
        v = -v;
    }
    return v;
}

inline s32 rasnT7(u8* self) {
    s32 v = (*(u32*)(self + 0x90) >> 16) & 0x7f;
    if (*(u32*)(self + 0x90) & 0x800000) {
        v *= -1;
    }
    return v;
}

inline f32 rasnT8(u8* self) {
    if (*(u32*)(self + 0x90) & 0x8000) {
        return -(s32)((*(u32*)(self + 0x90) >> 8) & 0x7f);
    }
    return (*(u32*)(self + 0x90) >> 8) & 0x7f;
}

inline s32 rasnU1(u8* self) {
    if (*(u32*)(self + 0x90) & 0x800000) {
        return -(s32)((*(u32*)(self + 0x90) & 0x7f0000) >> 16);
    }
    return (*(u32*)(self + 0x90) >> 16) & 0x7f;
}

#define RASN_U2(self) \
    ((*(u32*)((self) + 0x90) & 0x8000) ? -(s32)((*(u32*)((self) + 0x90) >> 8) & 0x7f) \
                                       : (s32)((*(u32*)((self) + 0x90) & 0x7f00) >> 8))

#define RASN_U3(p) (((p) & 0x800000) ? -(s32)(((p) >> 16) & 0x7f) : (s32)(((p) >> 16) & 0x7f))
#define RASN_U4(p) (((p) & 0x8000) ? -(s32)(((p) >> 8) & 0x7f) : (s32)(((p) >> 8) & 0x7f))

inline JGeometry::TVec2<f32> rasnAbove(const JGeometry::TVec3<f32>& pos) {
    return JGeometry::TVec2<f32>(pos.x, pos.y - 384.0f);
}

inline JGeometry::TVec2<f32> rasnBelow(const JGeometry::TVec3<f32>& pos) {
    return JGeometry::TVec2<f32>(pos.x, 384.0f + pos.y);
}

inline s32 rasnV1X(const u32& p) {
    if (p & 0x800000) {
        return -(s32)((p >> 16) & 0x7f);
    }
    return (p >> 16) & 0x7f;
}

inline s32 rasnV1Y(const u32& p) {
    if (p & 0x8000) {
        return -(s32)((p >> 8) & 0x7f);
    }
    return (p >> 8) & 0x7f;
}

inline s32 rasnV2X(const u32& p) {
    s32 v = (p >> 16) & 0x7f;
    if (p & 0x800000) {
        v = -v;
    }
    return v;
}

inline s32 rasnV2Y(const u32& p) {
    s32 v = (p >> 8) & 0x7f;
    if (p & 0x8000) {
        v = -v;
    }
    return v;
}

inline s32 rasnV3X(const u32& p) {
    return (p & 0x800000) ? -(s32)((p >> 16) & 0x7f) : (s32)((p >> 16) & 0x7f);
}

inline s32 rasnV4X(const u32* p) {
    s32 v = (*p >> 16) & 0x7f;
    return (*p & 0x800000) ? -v : v;
}

inline s32 rasnWA(u8* self) {
    s32 p = *(s32*)(self + 0x90);
    s32 v = (p >> 16) & 0x7f;
    if (p & 0x800000) {
        v = -v;
    }
    return v;
}

inline s32 rasnWB(u8* self) {
    bool neg = (*(u32*)(self + 0x90) & 0x8000) != 0;
    s32 v = (*(u32*)(self + 0x90) >> 8) & 0x7f;
    if (neg) {
        v = -v;
    }
    return v;
}

inline s32 rasnWP(u8* self) {
    if (!(*(u32*)(self + 0x90) & 0x800000)) {
        return (*(u32*)(self + 0x90) >> 16) & 0x7f;
    }
    return -(s32)((*(u32*)(self + 0x90) >> 16) & 0x7f);
}

inline s32 rasnWC(u8* self) {
    s32 v = (*(u32*)(self + 0x90) >> 8) & 0x7f;
    if (*(u32*)(self + 0x90) & 0x8000) {
        v = ~v + 1;
    }
    return v;
}

inline s32 rasnWD(u8* self) {
    s32 v = (*(u32*)(self + 0x90) >> 16) & 0x7f;
    if (*(u32*)(self + 0x90) & 0x800000) {
        v = 0 - v;
    }
    return v;
}

inline s32 rasnWT(u8* self) {
    s32 v = (*(u32*)(self + 0x90) >> 8) & 0x7f;
    if ((*(u32*)(self + 0x90) >> 15) & 1) {
        v = -v;
    }
    return v;
}

inline s32 rasnWQ(u8* self) {
    s32 v = (*(u32*)(self + 0x90) >> 16) & 0x7f;
    if (!(*(u32*)(self + 0x90) & 0x800000)) {
    } else {
        v = -v;
    }
    return v;
}

inline s32 rasnWA2(u8* self) {
    if (*(s32*)(self + 0x90) & 0x8000) {
        return -((*(s32*)(self + 0x90) >> 8) & 0x7f);
    }
    return (*(s32*)(self + 0x90) >> 8) & 0x7f;
}

inline s32 rasnXa(u8* self) {
    s32 v;
    if (*(u32*)(self + 0x90) & 0x800000) {
        v = (*(u32*)(self + 0x90) >> 16) & 0x7f;
        v = -v;
    } else {
        v = (*(u32*)(self + 0x90) >> 16) & 0x7f;
    }
    return v;
}

inline s32 rasnXd(u8* self) {
    if (*(s32*)(self + 0x90) & 0x8000) {
        return -(s32)((*(u32*)(self + 0x90) >> 8) & 0x7f);
    }
    return (*(u32*)(self + 0x90) >> 8) & 0x7f;
}

struct RasnP {
    u8 pad[0x90];
    u32 param;

    s32 shiftX() const {
        if (param & 0x800000) {
            return -(s32)((param >> 16) & 0x7f);
        }
        return (param >> 16) & 0x7f;
    }
};

inline s32 rasnMagX(u8* self) {
    return (*(u32*)(self + 0x90) >> 16) & 0x7f;
}

inline s32 rasnMagY(u8* self) {
    return (*(u32*)(self + 0x90) >> 8) & 0x7f;
}

inline u32 rasnNegX(u8* self) {
    return *(u32*)(self + 0x90) & 0x800000;
}

inline u32 rasnNegY(u8* self) {
    return *(u32*)(self + 0x90) & 0x8000;
}

inline bool rasnIsNegY(u8* self) {
    return (*(u32*)(self + 0x90) & 0x8000) != 0;
}

inline s32 rasnXj(u8* self) {
    return rasnNegY(self) ? -rasnMagY(self) : rasnMagY(self);
}

inline s32 rasnXj2(u8* self) {
    s32 v = rasnMagX(self);
    if (rasnNegX(self)) {
        v = -v;
    }
    return v;
}

inline s32 rasnXk(u8* self) {
    s32 v = rasnMagY(self);
    if (rasnIsNegY(self)) {
        v = -v;
    }
    return v;
}

#define RASN_Y1(self) \
    ((*(s32*)((self) + 0x90) & 0x800000) ? -(s32)((*(u32*)((self) + 0x90) >> 16) & 0x7f) \
                                         : (s32)((*(u32*)((self) + 0x90) >> 16) & 0x7f))

inline s32 rasnY2(u8* self) {
    return (*(s32*)(self + 0x90) & 0x8000) ? -(s32)((*(u32*)(self + 0x90) >> 8) & 0x7f)
                                           : (s32)((*(u32*)(self + 0x90) >> 8) & 0x7f);
}

inline s32 rasnY3(u8* self) {
    s32 v;
    if (*(s32*)(self + 0x90) & 0x800000) {
        v = (*(u32*)(self + 0x90) >> 16) & 0x7f;
        v = -v;
    } else {
        v = (*(u32*)(self + 0x90) >> 16) & 0x7f;
    }
    return v;
}

inline s32 rasnY4(u8* self) {
    s32 v;
    if (*(s32*)(self + 0x90) & 0x8000) {
        v = -(s32)((*(u32*)(self + 0x90) >> 8) & 0x7f);
    } else {
        v = (*(u32*)(self + 0x90) >> 8) & 0x7f;
    }
    return v;
}

inline s32 rasnY5(u8* self) {
    if (*(u32*)(self + 0x90) & 0x800000) {
        return -((*(s32*)(self + 0x90) >> 16) & 0x7f);
    }
    return (*(s32*)(self + 0x90) >> 16) & 0x7f;
}

#define RASN_Y6(self) \
    ((*(u32*)((self) + 0x90) & 0x8000) ? -((*(s32*)((self) + 0x90) >> 8) & 0x7f) \
                                       : ((*(s32*)((self) + 0x90) >> 8) & 0x7f))

inline s32 rasnY7(u8* self) {
    return (*(s32*)(self + 0x90) & 0x800000) ? -rasnMagX(self) : rasnMagX(self);
}

inline s32 rasnY8(u8* self) {
    s32 v;
    if (*(u32*)(self + 0x90) & 0x8000) {
        v = -((*(s32*)(self + 0x90) >> 8) & 0x7f);
    } else {
        v = (*(s32*)(self + 0x90) >> 8) & 0x7f;
    }
    return v;
}

inline s32 rasnZ2(u8* self) {
    switch (*(u32*)(self + 0x90) & 0x8000) {
    case 0:
        return (*(u32*)(self + 0x90) >> 8) & 0x7f;
    default:
        return -(s32)((*(u32*)(self + 0x90) >> 8) & 0x7f);
    }
}

inline f32 rasnZ4(u8* self, const f32& base) {
    return 16.0f * (f32)rasnShiftX(self) + base;
}

inline s32 rasnZ9(u8* self) {
    if (*(u32*)(self + 0x90) & 0x800000) {
        return -((u8)(*(u32*)(self + 0x90) >> 16) & 0x7f);
    }
    return (u8)(*(u32*)(self + 0x90) >> 16) & 0x7f;
}

inline s32 rasnZ10(u8* self) {
    if (*(u32*)(self + 0x90) & 0x8000) {
        return -(s32)((*(u32*)(self + 0x90) & 0x7f00) >> 8);
    }
    return (*(u32*)(self + 0x90) & 0x7f00) >> 8;
}

inline bool rasnQNegX(u8* self) {
    if (*(u32*)(self + 0x90) & 0x800000) {
        return true;
    }
    return false;
}

inline s32 rasnQ2(u8* self) {
    if (rasnQNegX(self)) {
        return -(s32)((*(u32*)(self + 0x90) >> 16) & 0x7f);
    }
    return (*(u32*)(self + 0x90) >> 16) & 0x7f;
}

inline s32 rasnQ3(u8* self) {
    if (((RasnP*)self)->param & 0x800000) {
        return -(s32)((*(u32*)(self + 0x90) >> 16) & 0x7f);
    }
    return (*(u32*)(self + 0x90) >> 16) & 0x7f;
}

inline s32 rasnQ4(u8* self) {
    if (*(u32*)(self + 0x90) & 0x8000) {
        return -(s32)((((RasnP*)self)->param >> 8) & 0x7f);
    }
    return (((RasnP*)self)->param >> 8) & 0x7f;
}

inline s32 rasnQ9(u8* self) {
    s32 v;
    do {
        v = (*(u32*)(self + 0x90) >> 16) & 0x7f;
        if (!(*(u32*)(self + 0x90) & 0x800000)) {
            break;
        }
        v = -v;
    } while (0);
    return v;
}

inline s32 rasnQ10(u8* self) {
    s32 v = (*(u32*)(self + 0x90) >> 8) & 0x7f;
    for (; *(u32*)(self + 0x90) & 0x8000;) {
        v = -v;
        break;
    }
    return v;
}

inline s32 rasnR1(u8* self) {
    if (rasnNegX(self)) {
        return -(s32)((*(u32*)(self + 0x90) >> 16) & 0x7f);
    }
    return (*(u32*)(self + 0x90) >> 16) & 0x7f;
}

inline s32 rasnR2(u8* self) {
    if (rasnIsNegY(self)) {
        return -(s32)((*(u32*)(self + 0x90) >> 8) & 0x7f);
    }
    return (*(u32*)(self + 0x90) >> 8) & 0x7f;
}

inline u32 rasnR3Neg(u8* self) {
    if (*(u32*)(self + 0x90) & 0x800000) {
        return 0x800000;
    }
    return 0;
}

inline s32 rasnR3(u8* self) {
    if (rasnR3Neg(self)) {
        return -(s32)((*(u32*)(self + 0x90) >> 16) & 0x7f);
    }
    return (*(u32*)(self + 0x90) >> 16) & 0x7f;
}

inline u32 rasnR4Neg(u8* self) {
    if (*(u32*)(self + 0x90) & 0x8000) {
        return *(u32*)(self + 0x90) & 0x8000;
    }
    return 0;
}

inline s32 rasnR4(u8* self) {
    if (rasnR4Neg(self)) {
        return -(s32)((*(u32*)(self + 0x90) >> 8) & 0x7f);
    }
    return (*(u32*)(self + 0x90) >> 8) & 0x7f;
}

inline s32 rasnR5(u8* self) {
    s32 v = (*(u32*)(self + 0x90) >> 16) & 0x7f;
    if (rasnQNegX(self)) {
        v = -v;
    }
    return v;
}

inline bool rasnR6Neg(u8* self) {
    return (*(u32*)(self + 0x90) & 0x8000) ? true : false;
}

inline s32 rasnR6(u8* self) {
    if (rasnR6Neg(self)) {
        return -(s32)((*(u32*)(self + 0x90) >> 8) & 0x7f);
    }
    return (*(u32*)(self + 0x90) >> 8) & 0x7f;
}

inline u32 rasnR7Neg(u32 p) {
    return p & 0x800000;
}

inline s32 rasnR7(u8* self) {
    if (rasnR7Neg(*(u32*)(self + 0x90))) {
        return -(s32)((*(u32*)(self + 0x90) >> 16) & 0x7f);
    }
    return (*(u32*)(self + 0x90) >> 16) & 0x7f;
}

inline bool rasnR8Neg(u8* self) {
    bool r = false;
    if (*(u32*)(self + 0x90) & 0x8000) {
        r = true;
    }
    return r;
}

inline s32 rasnR8(u8* self) {
    if (rasnR8Neg(self)) {
        return -(s32)((*(u32*)(self + 0x90) >> 8) & 0x7f);
    }
    return (*(u32*)(self + 0x90) >> 8) & 0x7f;
}

#define RASN_PW(self) (*(u32*)((self) + 0x90))

inline s32 rasnS1(u8* self) {
    if ((RASN_PW(self) & 0x800000) == 0x800000) {
        return -(s32)((RASN_PW(self) >> 16) & 0x7f);
    }
    return (RASN_PW(self) >> 16) & 0x7f;
}

inline s32 rasnS2(u8* self) {
    if ((RASN_PW(self) & 0x8000) > 0) {
        return -(s32)((RASN_PW(self) >> 8) & 0x7f);
    }
    return (RASN_PW(self) >> 8) & 0x7f;
}

inline s32 rasnS3(u8* self) {
    if ((RASN_PW(self) & 0x800000) ? true : false) {
        return -(s32)((RASN_PW(self) >> 16) & 0x7f);
    }
    return (RASN_PW(self) >> 16) & 0x7f;
}

inline s32 rasnS4(u8* self) {
    if (!!(RASN_PW(self) & 0x8000)) {
        return -(s32)((RASN_PW(self) >> 8) & 0x7f);
    }
    return (RASN_PW(self) >> 8) & 0x7f;
}

inline s32 rasnS5(u8* self) {
    if (((RASN_PW(self) & 0x800000) != 0) == true) {
        return -(s32)((RASN_PW(self) >> 16) & 0x7f);
    }
    return (RASN_PW(self) >> 16) & 0x7f;
}

inline s32 rasnS6(u8* self) {
    if ((RASN_PW(self) & 0x8000) != 0 ? 1 : 0) {
        return -(s32)((RASN_PW(self) >> 8) & 0x7f);
    }
    return (RASN_PW(self) >> 8) & 0x7f;
}

inline bool rasnS7Neg(u8* self) {
    return (RASN_PW(self) & 0x800000) ? true : false;
}

inline s32 rasnS7(u8* self) {
    if (rasnS7Neg(self) == true) {
        return -(s32)((RASN_PW(self) >> 16) & 0x7f);
    }
    return (RASN_PW(self) >> 16) & 0x7f;
}

inline s32 rasnS8(u8* self) {
    bool neg = (RASN_PW(self) & 0x8000) ? true : false;
    if (neg) {
        return -(s32)((RASN_PW(self) >> 8) & 0x7f);
    }
    return (RASN_PW(self) >> 8) & 0x7f;
}

inline s32 rasnSM8(u8 raw) {
    if (raw & 0x80) {
        return -(raw & 0x7f);
    }
    return raw & 0x7f;
}

inline s32 rasnSM32(u32 raw) {
    if (raw & 0x80) {
        return -(s32)(raw & 0x7f);
    }
    return raw & 0x7f;
}

inline s32 rasnSM8T(u8 raw) {
    return (raw & 0x80) ? -(raw & 0x7f) : (raw & 0x7f);
}

inline s32 rasnSMS(s32 raw) {
    s32 v = raw & 0x7f;
    if (raw & 0x80) {
        v = -v;
    }
    return v;
}

inline s32 rasnSM8I(u8 raw) {
    s32 v = raw & 0x7f;
    if (raw & 0x80) {
        v = -v;
    }
    return v;
}

inline s32 rasnSMSel(u8* self) {
    if ((RASN_PW(self) & 0x8000) ? 0x8000 : 0) {
        return -(s32)((RASN_PW(self) >> 8) & 0x7f);
    }
    return (RASN_PW(self) >> 8) & 0x7f;
}

inline s32 rasnSMLocal(u8* self) {
    u8 raw = RASN_PW(self) >> 16;
    if (raw & 0x80) {
        return -(raw & 0x7f);
    }
    return raw & 0x7f;
}

inline s32 rasnSM16(u16 raw) {
    if (raw & 0x80) {
        return -(raw & 0x7f);
    }
    return raw & 0x7f;
}

inline s32 rasnDA(u32 raw) {
    if (raw & 0x800000) {
        return -(s32)((raw >> 16) & 0x7f);
    }
    return (raw >> 16) & 0x7f;
}

inline s32 rasnD16(u16 raw) {
    if (raw & 0x8000) {
        return -((raw >> 8) & 0x7f);
    }
    return (raw >> 8) & 0x7f;
}

inline s32 rasnD3(u8* self) {
    if ((s32)RASN_PW(self) & 0x800000) {
        return -(s32)((RASN_PW(self) >> 16) & 0x7f);
    }
    return (RASN_PW(self) >> 16) & 0x7f;
}

inline s32 rasnD4(u8* self) {
    if ((u16)RASN_PW(self) & 0x8000) {
        return -(s32)((RASN_PW(self) >> 8) & 0x7f);
    }
    return (RASN_PW(self) >> 8) & 0x7f;
}

inline s32 rasnD5(u8* self) {
    if (*(s32*)(self + 0x90) & 0x800000) {
        return -(s32)(((u32)*(s32*)(self + 0x90) >> 16) & 0x7f);
    }
    return ((u32)*(s32*)(self + 0x90) >> 16) & 0x7f;
}

inline s32 rasnD16T(u16 raw) {
    return (raw & 0x8000) ? -((raw >> 8) & 0x7f) : ((raw >> 8) & 0x7f);
}

inline s32 rasnD7(u8* self) {
    u32 raw = RASN_PW(self) & 0xffffff;
    if (raw & 0x800000) {
        return -(s32)((raw >> 16) & 0x7f);
    }
    return (raw >> 16) & 0x7f;
}

inline s32 rasnD16I(u16 raw) {
    s32 v = (raw >> 8) & 0x7f;
    if (raw & 0x8000) {
        v = -v;
    }
    return v;
}

inline s32 rasnXA(u8* self) {
    u32 raw = RASN_PW(self) & 0xffffff;
    if (raw & 0x800000) {
        return -(s32)((RASN_PW(self) >> 16) & 0x7f);
    }
    return (RASN_PW(self) >> 16) & 0x7f;
}

inline u32 rasnLow24(u8* self) {
    return RASN_PW(self) & 0xffffff;
}

inline s32 rasnXB(u8* self) {
    if (rasnLow24(self) & 0x800000) {
        return -(s32)((RASN_PW(self) >> 16) & 0x7f);
    }
    return (RASN_PW(self) >> 16) & 0x7f;
}

inline s32 rasnXC(u8* self) {
    if (((RASN_PW(self) << 8) >> 8) & 0x800000) {
        return -(s32)((RASN_PW(self) >> 16) & 0x7f);
    }
    return (RASN_PW(self) >> 16) & 0x7f;
}

inline s32 rasnXD(u8* self) {
    s32 v = (RASN_PW(self) >> 16) & 0x7f;
    u32 raw = RASN_PW(self) & 0xffffff;
    if (raw & 0x800000) {
        v = -v;
    }
    return v;
}

inline s32 rasnXE(u8* self) {
    if ((unsigned int)RASN_PW(self) & 0x800000) {
        return -(s32)((RASN_PW(self) >> 16) & 0x7f);
    }
    return (RASN_PW(self) >> 16) & 0x7f;
}

inline s32 rasnXF(u8* self, u32 raw) {
    if (raw & 0x800000) {
        return -(s32)((RASN_PW(self) >> 16) & 0x7f);
    }
    return (RASN_PW(self) >> 16) & 0x7f;
}

inline s32 rasnXG(u32 raw) {
    s32 m = (raw >> 16) & 0x7f;
    if (raw & 0x800000) {
        return -m;
    }
    return m;
}

inline s32 rasnXH(u8* self) {
    if ((int)RASN_PW(self) & 0x800000) {
        return -(s32)((RASN_PW(self) >> 16) & 0x7f);
    }
    return (RASN_PW(self) >> 16) & 0x7f;
}

inline s32 rasnXI(u32 v, s32 shift) {
    if (v & (0x80 << shift)) {
        return -(s32)((v >> shift) & 0x7f);
    }
    return (v >> shift) & 0x7f;
}

inline s32 rasnXJ(u8* self, s32 shift) {
    if (RASN_PW(self) & (0x80 << shift)) {
        return -(s32)((RASN_PW(self) >> shift) & 0x7f);
    }
    return (RASN_PW(self) >> shift) & 0x7f;
}

inline s32 rasnXK(u32 v, u32 signMask, s32 shift) {
    if (v & signMask) {
        return -(s32)((v >> shift) & 0x7f);
    }
    return (v >> shift) & 0x7f;
}

inline s32 rasnXL(u32 v, s32 shift) {
    s32 r = (v >> shift) & 0x7f;
    if (v & (0x80 << shift)) {
        r = -r;
    }
    return r;
}

struct RasnWord {
    u32 hi : 8;
    u32 lo : 24;
};

inline s32 rasnXM(u8* self) {
    if (((RasnWord*)(self + 0x90))->lo & 0x800000) {
        return -(s32)((RASN_PW(self) >> 16) & 0x7f);
    }
    return (RASN_PW(self) >> 16) & 0x7f;
}

inline s32 rasnXN(u8* self) {
    if ((u64)RASN_PW(self) & 0x800000) {
        return -(s32)((RASN_PW(self) >> 16) & 0x7f);
    }
    return (RASN_PW(self) >> 16) & 0x7f;
}

inline s32 rasnXO(u8* self) {
    if ((s64)RASN_PW(self) & 0x800000) {
        return -(s32)((RASN_PW(self) >> 16) & 0x7f);
    }
    return (RASN_PW(self) >> 16) & 0x7f;
}

inline u32 rasnWordLo(u8* self) {
    return ((RasnWord*)(self + 0x90))->lo;
}

inline s32 rasnXQ(u8* self) {
    if (rasnWordLo(self) & 0x800000) {
        return -(s32)((rasnWordLo(self) >> 16) & 0x7f);
    }
    return (rasnWordLo(self) >> 16) & 0x7f;
}

union RasnWordU {
    u32 word;
    RasnWord bits;
};

inline s32 rasnF1(u8* self) {
    s32 m = (((RasnWord*)(self + 0x90))->lo >> 16) & 0x7f;
    if (((RasnWord*)(self + 0x90))->lo & 0x800000) {
        return -m;
    }
    return m;
}

inline s32 rasnF3(u8* self) {
    if (((RasnWordU*)(self + 0x90))->bits.lo & 0x800000) {
        return -(s32)((((RasnWordU*)(self + 0x90))->word >> 16) & 0x7f);
    }
    return (((RasnWordU*)(self + 0x90))->word >> 16) & 0x7f;
}

inline s32 rasnF4(u8* self) {
    if (((RasnWord*)(self + 0x90))->lo & 0x800000) {
        return -(s32)((((RasnWord*)(self + 0x90))->lo >> 16) & 0x7f);
    }
    return (s32)((((RasnWord*)(self + 0x90))->lo >> 16) & 0x7f);
}

inline s32 rasnF7(u8* self) {
    RasnWord* w = (RasnWord*)(self + 0x90);
    s32 v = (w->lo >> 16) & 0x7f;
    if (w->lo & 0x800000) {
        v = -v;
    }
    return v;
}

struct RasnPoint {
    RasnPoint(f32 x_, f32 y_) : x(x_), y(y_) {}
    f32 x, y;
};

inline void rasnScrollPoint(RasnPoint pt) {
    s32 y;
    s32 x;
    x = *(s32*)(fn_802D6A9C() + 0x14);
    y = *(s32*)(fn_802D6A9C() + 0x18);
    RasnRect rect = *(RasnRect*)(fn_802D6A9C() + 0xcc);
    if (pt.x < rect.v[0]) {
        x--;
    } else if (pt.x >= rect.v[2]) {
        x++;
    }
    if (pt.y < rect.v[1]) {
        y--;
    } else if (pt.y >= rect.v[3]) {
        y++;
    }
    fn_802D9FF4(fn_802D6A9C(), x, y);
}

inline s32 rasnSound(u8* self) {
    if (*(u32*)(self + 0x90) & 0x80) {
        return ((*(u32*)(self + 0x90) >> 4) & 7) - 8;
    }
    return (*(u32*)(self + 0x90) >> 4) & 7;
}

inline void rasnScroll(JGeometry::TVec2<f32> pt) {
    s32 y;
    s32 x;
    x = *(s32*)(fn_802D6A9C() + 0x14);
    y = *(s32*)(fn_802D6A9C() + 0x18);
    RasnRect rect = *(RasnRect*)(fn_802D6A9C() + 0xcc);
    if (pt.x < rect.v[0]) {
        x--;
    } else if (pt.x >= rect.v[2]) {
        x++;
    }
    if (pt.y < rect.v[1]) {
        y--;
    } else if (pt.y >= rect.v[3]) {
        y++;
    }
    fn_802D9FF4(fn_802D6A9C(), x, y);
}

inline void rasnScrollTo(f32 x, f32 y) {
    rasnScroll(JGeometry::TVec2<f32>(x, y));
}

extern "C" void fn_8028E1EC(u8* this_) {
    s32 i;
    s32 count;
    s32 order[4];
    JGeometry::TVec3<f32> pos;

    switch (*(s32*)(this_ + 0x230)) {
    case 0: {
        if (((Actor*)this_)->v13() != 0 && !(u8)((Actor*)this_)->v11()) {
            break;
        }
        JGeometry::TBox2f box;
        box.set(*(JGeometry::TBox2f*)(this_ + 0x60));
        box.addPos(*(f32*)(this_ + 0xc), *(f32*)(this_ + 0x10));
        for (i = 0; i < 4; i++) {
            if (fn_8023E724(i)[2] > 0.0f && !fn_8023EA28(i)) {
                return;
            }
            if (!rasnSameRoom(fn_8023DE58(i), *(s32*)(this_ + 4))) {
                return;
            }
            if (rasnPosInBox(*(JGeometry::TVec3<f32>*)fn_8023E724(i), box)) {
                fn_802381B8(i);
            }
        }
        count = 0;
        for (i = 0; i < 4; i++) {
            if (fn_8023F264(i)) {
                if (!fn_802300EC(i)) {
                    return;
                }
                if (fn_80230188(i)) {
                    return;
                }
                if (fn_80236B50(i)) {
                    return;
                }
                if (fn_8023E724(i)[2] > 0.0f && !fn_8023EA28(i)) {
                    return;
                }
                if (!rasnSameRoom(fn_8023DE58(i), *(s32*)(this_ + 4))) {
                    return;
                }
                if (rasnPosInBox(*(JGeometry::TVec3<f32>*)fn_8023E724(i), box) && !fn_8022F478(i)) {
                    count++;
                }
            }
        }
        if (fn_80138A30(lbl_8053AAF8) > count) {
            return;
        }
        for (i = 0; i < 4; i++) {
            if (fn_8023ED8C(i)) {
                fn_80230C6C(i);
            }
        }
        fn_8028DDD8(this_, order);
        for (i = 0; i < 4; i++) {
            if (fn_8023F264(order[i])) {
                fn_8037AE00(lbl_8053AD70);
                fn_80230AD4(order[i]);
                switch (rasnKind(this_)) {
                case 0:
                case 1:
                case 4:
                    fn_80230BF4(order[i], 3);
                    fn_80230FD0(i, 0x20018);
                    pos.set(*(JGeometry::TVec3<f32>*)(this_ + 0xc));
                    pos.x += 16.0f * (f32)i - 24.0f;
                    fn_802303FC(order[i], &pos, *(s32*)(this_ + 0x268));
                    rasnTarget(this_, order[i]).set(pos);
                    break;
                case 5:
                    fn_80230BF4(order[i], 2);
                    fn_80230FD0(i, 0x2001a);
                    pos.set(*(JGeometry::TVec3<f32>*)(this_ + 0xc));
                    pos.x += 16.0f * (f32)i - 24.0f;
                    fn_802303FC(order[i], &pos, *(s32*)(this_ + 0x268));
                    rasnTarget(this_, order[i]).set(pos);
                    break;
                case 6:
                    fn_80230BF4(order[i], 0);
                    fn_80230FD0(i, 0x2001a);
                    pos.set(*(JGeometry::TVec3<f32>*)(this_ + 0xc));
                    pos.y += 16.0f * (f32)i - 24.0f;
                    fn_802303FC(order[i], &pos, *(s32*)(this_ + 0x268));
                    rasnTarget(this_, order[i]).set(pos);
                    break;
                case 7:
                    fn_80230BF4(order[i], 1);
                    fn_80230FD0(i, 0x2001a);
                    pos.set(*(JGeometry::TVec3<f32>*)(this_ + 0xc));
                    pos.y += 16.0f * (f32)i - 24.0f;
                    fn_802303FC(order[i], &pos, *(s32*)(this_ + 0x268));
                    rasnTarget(this_, order[i]).set(pos);
                    break;
                }
            }
        }
        *(s32*)(this_ + 0x230) = 1;
        break;
    }
    case 1:
        if (!(*(u32*)(this_ + 0x90) & 0x1000000)) {
            *(s32*)(this_ + 0x268) -= 7;
            if (*(s32*)(this_ + 0x268) < 0) {
                *(s32*)(this_ + 0x268) = 0;
            }
        }
        for (i = 0; i < 4; i++) {
            if (fn_8023F264(i)) {
                JGeometry::TVec3<f32>* src = (JGeometry::TVec3<f32>*)fn_8023E724(i);
                JGeometry::TVec3<f32> cur(*src);
                JGeometry::TVec3<f32> old(*src);
                JGeometry::TVec3<f32> dir;
                switch (rasnKind(this_)) {
                case 0:
                case 1:
                    cur.y -= 0.5f;
                    break;
                case 4:
                    if (rasnRoomMode(*(s32*)(this_ + 4)) == 0) {
                        cur.y -= 0.5f;
                    }
                    fn_8022E088(i, 3, &dir);
                    break;
                case 5:
                    if (rasnRoomMode(*(s32*)(this_ + 4)) == 0) {
                        cur.y += 0.5f;
                    }
                    fn_8022E088(i, 2, &dir);
                    break;
                case 6:
                    cur.x += 0.5f;
                    fn_8022E088(i, 0, &dir);
                    break;
                case 7:
                    cur.x -= 0.5f;
                    fn_8022E088(i, 1, &dir);
                    break;
                }
                if (rasnKind(this_) >= 4 && fn_802265DC(&dir, fn_8023DE58(i), 1)) {
                    cur.set(old.x, old.y, old.z);
                }
                fn_802303FC(i, &cur, *(s32*)(this_ + 0x268));
            }
        }
        ++*(s32*)(this_ + 0x234);
        if (rasnKind(this_) >= 4) {
            if (*(s32*)(this_ + 0x234) >= 40) {
                *(s32*)(this_ + 0x234) = 0;
                *(s32*)(this_ + 0x230) = 2;
            }
        } else {
            if (*(s32*)(this_ + 0x234) >= 64) {
                *(s32*)(this_ + 0x234) = 0;
                *(s32*)(this_ + 0x230) = 2;
            }
        }
        break;
    case 2:
        switch (rasnKind(this_)) {
        case 0:
            for (i = 0; i < 4; i++) {
                if (fn_80230188(i)) {
                    JGeometry::TVec3<f32> p(*(JGeometry::TVec3<f32>*)fn_8023E724(i));
                    p.y -= 384.0f;
                    fn_80230498(i, &p, fn_8023CBC0(i), 255, -128, -128, 1);
                    fn_80230BF4(i, 2);
                }
            }
            rasnScroll(rasnAbove(rasnTarget(this_, 0)));
            break;
        case 1:
            for (i = 0; i < 4; i++) {
                if (fn_80230188(i)) {
                    JGeometry::TVec3<f32> p(*(JGeometry::TVec3<f32>*)fn_8023E724(i));
                    p.y += 384.0f;
                    fn_80230498(i, &p, fn_8023CBC0(i), 255, -128, -128, 1);
                    fn_80230BF4(i, 2);
                }
            }
            rasnScroll(rasnBelow(rasnTarget(this_, 0)));
            break;
        case 4:
            for (i = 0; i < 4; i++) {
                if (fn_80230188(i)) {
                    JGeometry::TVec3<f32> p(*(JGeometry::TVec3<f32>*)fn_8023E724(i));
                    p.x = 16.0f * (f32)rasnXA(this_) + rasnTarget(this_, i).x;
                    p.y = 16.0f + (16.0f * (f32)rasnD4(this_) + rasnTarget(this_, i).y);
                    fn_80230498(i, &p, fn_8023CBC0(i), 0, -128, -128, 1);
                    fn_80230BF4(i, 3);
                }
            }
            rasnScroll(JGeometry::TVec2<f32>(16.0f * (f32)RASN_OFFSET_X(this_) + rasnTarget(this_, 0).x,
                16.0f * (f32)rasnD16(*(u32*)(this_ + 0x90)) + rasnTarget(this_, 0).y));
            break;
        case 5:
            for (i = 0; i < 4; i++) {
                if (fn_80230188(i)) {
                    JGeometry::TVec3<f32> p(*(JGeometry::TVec3<f32>*)fn_8023E724(i));
                    p.x = 16.0f * (f32)rasnXB(this_) + rasnTarget(this_, i).x;
                    p.y = (16.0f * (f32)rasnD4(this_) + rasnTarget(this_, i).y) - 16.0f;
                    fn_80230498(i, &p, fn_8023CBC0(i), 0, -128, -128, 1);
                    fn_80230BF4(i, 2);
                }
            }
            rasnScroll(JGeometry::TVec2<f32>(16.0f * (f32)RASN_OFFSET_X(this_) + rasnTarget(this_, 0).x,
                16.0f * (f32)rasnD4(this_) + rasnTarget(this_, 0).y));
            break;
        case 6:
            for (i = 0; i < 4; i++) {
                if (fn_80230188(i)) {
                    JGeometry::TVec3<f32> p(*(JGeometry::TVec3<f32>*)fn_8023E724(i));
                    p.x = (16.0f * (f32)rasnXC(this_) + rasnTarget(this_, i).x) - 16.0f;
                    p.y = 16.0f * (f32)rasnD16(*(u32*)(this_ + 0x90)) + rasnTarget(this_, i).y;
                    fn_80230498(i, &p, fn_8023CBC0(i), 0, -128, -128, 1);
                    fn_80230BF4(i, 0);
                }
            }
            rasnScroll(JGeometry::TVec2<f32>(16.0f * (f32)rasnShiftX(this_) + rasnTarget(this_, 0).x,
                16.0f * (f32)rasnD16(*(u32*)(this_ + 0x90)) + rasnTarget(this_, 0).y));
            break;
        case 7:
            for (i = 0; i < 4; i++) {
                if (fn_80230188(i)) {
                    JGeometry::TVec3<f32> p(*(JGeometry::TVec3<f32>*)fn_8023E724(i));
                    p.x = 16.0f + (16.0f * (f32)rasnXD(this_) + rasnTarget(this_, i).x);
                    p.y = 16.0f * (f32)rasnD16(*(u32*)(this_ + 0x90)) + rasnTarget(this_, i).y;
                    fn_80230498(i, &p, fn_8023CBC0(i), 0, -128, -128, 1);
                    fn_80230BF4(i, 1);
                }
            }
            rasnScroll(JGeometry::TVec2<f32>(16.0f * (f32)rasnShiftX(this_) + rasnTarget(this_, 0).x,
                16.0f * (f32)rasnD4(this_) + rasnTarget(this_, 0).y));
            break;
        }
        if (rasnSound(this_) == -8) {
            fn_8043A608(lbl_8053AED0);
        } else if (rasnSound(this_) != 0) {
            fn_8043ABCC(lbl_8053AED0, rasnSound(this_), 0);
        }
        fn_80136798(lbl_8053AAF8, 0x13, 0);
        *(s32*)(this_ + 0x230) = 3;
        break;
    case 3:
        if (!(*(u32*)(this_ + 0x90) & 0x1000000)) {
            *(s32*)(this_ + 0x268) += 7;
            if (*(s32*)(this_ + 0x268) > 255) {
                *(s32*)(this_ + 0x268) = 255;
            }
        }
        for (i = 0; i < 4; i++) {
            if (fn_8023F264(i)) {
                JGeometry::TVec3<f32> p(*(JGeometry::TVec3<f32>*)fn_8023E724(i));
                switch (rasnKind(this_)) {
                case 0:
                case 1:
                    if (rasnRoomMode(*(s32*)(this_ + 4)) != 0) {
                        if (*(s32*)(this_ + 0x234) == 0) {
                            p.y += 8.0f;
                        }
                    } else {
                        p.y += 0.5f;
                    }
                    break;
                case 4:
                    if (rasnRoomMode(*(s32*)(this_ + 4)) != 0) {
                        if (*(s32*)(this_ + 0x234) == 0) {
                            p.y -= 8.0f;
                        }
                    } else {
                        p.y -= 0.5f;
                    }
                    break;
                case 5:
                    if (rasnRoomMode(*(s32*)(this_ + 4)) != 0) {
                        if (*(s32*)(this_ + 0x234) == 0) {
                            p.y += 8.0f;
                        }
                    } else {
                        p.y += 0.5f;
                    }
                    break;
                case 6:
                    p.x += 0.5f;
                    break;
                case 7:
                    p.x -= 0.5f;
                    break;
                }
                fn_802303FC(i, &p, *(s32*)(this_ + 0x268));
            }
        }
        ++*(s32*)(this_ + 0x234);
        if (rasnKind(this_) >= 4) {
            if (*(s32*)(this_ + 0x234) >= 40) {
                *(s32*)(this_ + 0x234) = 0;
                *(s32*)(this_ + 0x230) = 4;
            }
        } else {
            if (*(s32*)(this_ + 0x234) >= 98) {
                *(s32*)(this_ + 0x234) = 0;
                *(s32*)(this_ + 0x230) = 4;
            }
        }
        break;
    case 4:
        fn_80231368();
        for (i = 0; i < 4; i++) {
            if (fn_8023F264(i)) {
                switch (rasnKind(this_)) {
                case 0:
                case 1:
                case 4:
                case 5:
                    fn_8022CA6C(i, 5, 0);
                    break;
                case 6:
                case 7:
                    fn_8022CA6C(i, 5, 0);
                    break;
                }
                fn_80230224(i, 0);
            }
        }
        *(u8*)(this_ + 0x11c) = 0;
        fn_8037AE30(lbl_8053AD70);
        break;
    }
}

extern "C" void fn_8028F890(u8* param_1) {
    s32 kind = *(s32*)(param_1 + 0x90) & 0xf;
    switch (kind) {
    case 0:
    case 1:
    case 4:
        *(f32*)(param_1 + 0x60) = -40.0f;
        *(f32*)(param_1 + 0x64) = -10.0f;
        *(f32*)(param_1 + 0x68) = 40.0f;
        *(f32*)(param_1 + 0x6c) = 8.0f;
        break;
    case 5:
        *(f32*)(param_1 + 0x60) = -40.0f;
        *(f32*)(param_1 + 0x64) = -8.0f;
        *(f32*)(param_1 + 0x68) = 40.0f;
        *(f32*)(param_1 + 0x6c) = 10.0f;
        break;
    case 6:
        *(f32*)(param_1 + 0x60) = -8.0f;
        *(f32*)(param_1 + 0x64) = -40.0f;
        *(f32*)(param_1 + 0x68) = 10.0f;
        *(f32*)(param_1 + 0x6c) = 40.0f;
        break;
    case 7:
        *(f32*)(param_1 + 0x60) = -10.0f;
        *(f32*)(param_1 + 0x64) = -40.0f;
        *(f32*)(param_1 + 0x68) = 8.0f;
        *(f32*)(param_1 + 0x6c) = 40.0f;
        break;
    }
    *(s32*)(param_1 + 0x108) = 0;
    *(s32*)(param_1 + 0x230) = 0;
    *(s32*)(param_1 + 0x234) = 0;
    *(s32*)(param_1 + 0x268) = 0xff;
}
#include "JSystem/JAudio/JASFakeMatchFSA.h"
