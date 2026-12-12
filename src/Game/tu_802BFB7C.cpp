#include "types.h"
#include "Game/ItemBase.h"
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JAudio/JASFakeMatchFSA.h"


extern "C" char lbl_804A8C80[];
extern "C" void __dt__5ActorFv(void*, int);
void operator delete(void*);
extern "C" f32 lbl_80540C40;
extern "C" const f32 lbl_80540C38;
extern "C" f32 lbl_80540C44;
extern "C" char lbl_8046D54C[];
extern "C" u8* lbl_8053AB10;
extern "C" void fn_801F06F0(void* a, const char* name, s32 id, void* rec, s32 p5, f32 f6, f32 f7);
extern "C" void fn_803075AC(void*, s32, void*, s32, s32, s32, s32, s32, s32, s32);
struct Col4;
extern "C" void fn_80158B5C(void*, s32, void*, Col4, f32);
extern "C" u8* fn_8020D58C(void);
extern "C" u8 fn_8020D6AC(u8* a, s32 b, s32 c, s32 d, s32 e);
extern "C" s32 fn_8022461C(s32 a, s32 b);
extern "C" s32 fn_80226850(s32 a, s32 b);
extern "C" u8* fn_802D6A9C(void);

extern "C" f32 lbl_80540C48;
extern "C" f32 lbl_80540C4C;
extern "C" f32 lbl_80540C50;
extern "C" f32 lbl_80540C54;
extern "C" f32 lbl_80540C64;
extern "C" f32 lbl_80540C6C;
extern "C" u8* lbl_8053AAF8;
extern "C" s32 fn_801CD664(s32 a);
extern "C" u8 fn_801F2618(char* a, void* b, s32 c);

struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
};

struct Vec2f {
    f32 x;
    f32 y;
};

struct Rec {
    u32 w00;
    u32 w04;
    u32 w08;
    u32 w0c;
    u32 w10;
    u32 w14;
    u32 w18;
    u8 b1c;
    u8 b1d;
    u8 b1e;
    u8 b1f;
    u8 b20;
    u8 b21;
    u8 b22;
    u8 b23;
    u8 b24;
    u8 b25;
    u8 b26;
    u32 w28;
    u8 b2c;
    u8 b2d;
    u8 b2e;
    u32 w30;
    u32 w34;
    u32 w38;
};

struct Col4 {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
    Col4() {}
    Col4(u8 r_, u8 g_, u8 b_, u8 a_) { r = r_; g = g_; b = b_; a = a_; }
};
extern "C" void* fn_802BFB7C(void* p, s16 flags) {
    if (p != 0) {
        *(char**)p = lbl_804A8C80;
        __dt__5ActorFv(p, 0);
        if (flags > 0) {
            operator delete(p);
        }
    }
    return p;
}

extern "C" s32 fn_802BFBDC(char* p, s32 a, s32 b) {
    u8* base;
    u8* mgr;
    s32 handle;
    s32 type;
    s32 kind;

    if (*(s32*)(p + 0x258) == 0) {
        handle = *(s32*)(p + 0x198);
        base = fn_8020D58C();
        if (fn_8020D6AC(base + base[1] * 0x784 + 4, a, b, handle, 0)) {
            return 1;
        }
        type = (u16)fn_8022461C(b, a);
        kind = (u16)fn_80226850(b, a);
        if (kind == 0x230 || kind == 0x231) {
            return 0;
        }
        if ((u32)(kind - 0x19e) <= 1 || (u32)(kind - 0x350) <= 1 || (u32)(kind - 0x342) <= 1 || (u32)(kind - 0x345) <= 1 || (u32)(kind - 0x355) <= 1 || (u32)(kind - 0x2ee) <= 1 || (u32)(kind - 0x2fe) <= 1 || (u32)(kind - 0x338) <= 1 || (u32)(kind - 0x32a) <= 1 || (u32)(kind - 0x32d) <= 1 || (u32)(kind - 0x33d) <= 1 || (u32)(kind - 0x2ce) <= 1 || (u32)(kind - 0x2de) <= 1 || (u32)(kind - 0x3b0) <= 1 || (u32)(kind - 0x3a2) <= 1 || (u32)(kind - 0x3a5) <= 1 || kind == 0x3b6 || (u32)(kind - 0x398) <= 1 || (u32)(kind - 0x38a) <= 1 || kind == 0x39d || (u32)(kind - 0x38d) <= 1 || kind == 0x39e) {
            return 1;
        }
        if (type != 0 && type != 4 && type != 5 && type != 6 && type != 7 && type != 2 && type != 3 && type != 0x50 && type != 0xe && type != 0xc && type != 0x2c && type != 0x2d && type != 0x2e && type != 0x2f && type != 0x20 && type != 0xd && type != 0x39 && type != 0x3a && type != 0x3b && type != 0x4c && type != 0x4d && type != 0x4e && type != 0x4f && type != 0x24) {
            if ((u32)(type - 0x10) <= 2 || type == 0x13) {
                *(s32*)(p + 0x258) = 0x78;
                return 0;
            }
            if ((u16)fn_80226850(b, a) == 0x3a || (u16)fn_80226850(b, a) == 0x3d) {
                return 0;
            }
            if (type == 0x25) {
                mgr = fn_802D6A9C();
                return mgr[0x171] == 0;
            }
            if (type == 0x26) {
                mgr = fn_802D6A9C();
                return mgr[0x171] == 1;
            }
            if (type != 0x22 || fn_802D6A9C()[0x170] == 1) {
                return 1;
            }
        }
    } else {
        *(s32*)(p + 0x258) = *(s32*)(p + 0x258) - 1;
    }
    return 0;
}

extern "C" u32 fn_8022F514(s32 a);
extern "C" s32 fn_8022F3DC(s32 a);
extern "C" BOOL fn_802308E0(s32 a);
extern "C" u8 fn_8023077C(void);
extern "C" void* lbl_8053AD70;
extern "C" const u32 lbl_8046D4F0[];
extern "C" const f32 lbl_80540C3C;
extern "C" void fn_8037AE30(void* a);
extern "C" void* fn_8023E724(s32 a);
extern "C" s32 fn_8023DE58(s32 a);
extern "C" void* fn_801F856C(void);
extern "C" void Actor_CreateByID(void* a, u32 id, void* rec, void* d, s32 e, s32 f, s32 g);
extern "C" u8* fn_802D6A9C(void);
extern "C" void fn_802D6F38(void* a, void* b, void* c, s32 d, s32 e);
// The player this one is linked to, or the player itself.
static inline s32 linkedPlayer(s32 player) {
    s32 linked = player;
    if ((u8)fn_8022F514(player)) linked = fn_8022F3DC(player);
    return linked;
}

static inline void createRoomItem(s32 player, Vec* position, u32 param) {
    s32 destination = fn_8023DE58(player);
    void* manager = fn_801F856C();
    Actor_CreateByID(manager, 0x494D5550, (void*)destination, position, param, -1, -1);
}

#pragma opt_strength_reduction off
#pragma opt_propagation off
#pragma opt_lifetimes off
extern "C" BOOL fn_802BFF30(u8* this_, s32 room) {
    u32 tableOffset;
    u32 offset;
    u32 roomBits;
    s32 i;
    s32 selected;
    s32 ownDestination;
    s32 original;
    const u8* table;
    s32 index;
    original = room;
    selected = original;
    if ((u8)fn_8022F514(original)) selected = fn_8022F3DC(original);
    if (lbl_8053AAF8[0x7e] == 1) {
        if (!(u8)fn_802308E0(selected)) return 0;
    } else {
        if (!(u8)fn_8023077C()) return 0;
        fn_8037AE30(lbl_8053AD70);
    }
    index = *(s32*)(this_ + 0x238);
    if (*(s32*)(this_ + 0x23c) == 2) index += 11;
    f32 yOffset;
    f32 xOffset;
    xOffset = lbl_80540C38;
    yOffset = lbl_80540C3C;
    tableOffset = index * 4;
    table = (const u8*)lbl_8046D4F0;
    roomBits = (u32)room << 26;
    i = 0;
    offset = 0;
    for (; i < 4; i++, offset += 0x1000000) {
        JGeometry::TVec3<f32> source(*(Vec*)fn_8023E724(i));
        Vec pos;
        pos.x = xOffset + source.x;
        pos.y = source.y - yOffset;
        pos.z = source.z;
        if (lbl_8053AAF8[0x7e] == 1) {
            if ((u8)fn_8022F514(i) == 1) {
                if (selected == fn_8022F3DC(i)) {
                    if (i == room) {
                        u32 baseValue = *(const u32*)(table + tableOffset);
                        original = baseValue + roomBits;
                        original = offset + original;
                        ownDestination = fn_8023DE58(i);
                        void* manager = fn_801F856C();
                        Actor_CreateByID(manager, 0x494D5550, (void*)ownDestination, &pos, original, -1, -1);
                    } else {
                        u32 baseValue = *(const u32*)(table + tableOffset);
                        s32 destination;
                        u32 sum = baseValue + roomBits;
                        u32 param = sum + 0x30000000;
                        param = offset + param;
                        destination = fn_8023DE58(i);
                        void* manager = fn_801F856C();
                        Actor_CreateByID(manager, 0x494D5550, (void*)destination, &pos, param, -1, -1);
                    }
                }
            } else if (i == selected) {
                if (i == room) {
                    u32 baseValue = *(const u32*)(table + tableOffset);
                    s32 destination;
                    u32 param = baseValue + roomBits;
                    param = offset + param;
                    destination = fn_8023DE58(i);
                    void* manager = fn_801F856C();
                    Actor_CreateByID(manager, 0x494D5550, (void*)destination, &pos, param, -1, -1);
                } else {
                    u32 baseValue = *(const u32*)(table + tableOffset);
                    s32 destination;
                    u32 sum = baseValue + roomBits;
                    u32 param = sum + 0x30000000;
                    param = offset + param;
                    destination = fn_8023DE58(i);
                    void* manager = fn_801F856C();
                    Actor_CreateByID(manager, 0x494D5550, (void*)destination, &pos, param, -1, -1);
                }
            }
        } else {
            if (i == room) {
                u32 baseValue = *(const u32*)(table + tableOffset);
                s32 destination;
                u32 param = baseValue + roomBits;
                param = offset + param;
                destination = fn_8023DE58(i);
                void* manager = fn_801F856C();
                Actor_CreateByID(manager, 0x494D5550, (void*)destination, &pos, param, -1, -1);
            } else {
                u32 baseValue = *(const u32*)(table + tableOffset);
                s32 destination;
                u32 sum = baseValue + roomBits;
                u32 param = sum + 0x30000000;
                param = offset + param;
                destination = fn_8023DE58(i);
                void* manager = fn_801F856C();
                Actor_CreateByID(manager, 0x494D5550, (void*)destination, &pos, param, -1, -1);
            }
        }
    }
    if (*(s32*)(this_ + 0x244) >= 0) {
        void* handle;
        s32 value;
        value = *(s32*)(this_ + 0x270);
        handle = *(void**)(this_ + 0x264);
        Vec2f pair = *(Vec2f*)(this_ + 0x268);
        fn_802D6F38(fn_802D6A9C(), handle, &pair, value, 0);
    }
    return 1;
}
#pragma opt_lifetimes reset
#pragma opt_propagation reset
#pragma opt_strength_reduction reset
extern "C" void fn_802C0278(char* p) {
    s32 iVar1;
    u8* buf;
    u32 i;

    if (*(s32*)(p + 0x230) == 1) {
        return;
    }
    iVar1 = *(s32*)(p + 4);
    if (iVar1 == 0) {
        DrawRec rec;
        buf = (u8*)&rec;
        buf[0x13] = (u8)*(s32*)(p + 0x24c);
        if (*(f32*)(p + 0x14) != lbl_80540C40) {
            fn_801F06F0(p, lbl_8046D54C, *(s32*)(p + 0x238) + 0x40, &rec, 0, lbl_80540C38, lbl_80540C38);
        } else if (*(s32*)(p + 0x23c) == 2) {
            fn_801F06F0(p, lbl_8046D54C, *(s32*)(p + 0x238) + 0x20c, &rec, 0, lbl_80540C38, lbl_80540C38);
        } else {
            fn_801F06F0(p, lbl_8046D54C, *(s32*)(p + 0x238) + 0x182, &rec, 0, lbl_80540C38, lbl_80540C38);
        }
    } else if ((*(s32*)(p + 0x248) == 0 || (*(s32*)(p + 0x248) != 0 && (*(s32*)(p + 0x248) & 3) == 0)) &&
               (*(s32*)(p + 0x254) >= 0x78 || (*(s32*)(p + 0x254) != 0 && (*(s32*)(p + 0x254) & 3) == 0))) {
        if (*(f32*)(p + 0x14) != lbl_80540C40) {
            fn_803075AC(*(void**)(p + 0x198), iVar1, p + 0xc, *(s32*)(p + 0x238) + 0x40, 0, 2, -1, 0, 0, 0);
        } else if (*(s32*)(p + 0x23c) == 2) {
            fn_803075AC(*(void**)(p + 0x198), iVar1, p + 0xc, *(s32*)(p + 0x238) + 0x20c, 0, 2, -1, 0, 0, 0);
        } else {
            fn_803075AC(*(void**)(p + 0x198), iVar1, p + 0xc, *(s32*)(p + 0x238) + 0x182, 0, 2, -1, 0, 0, 0);
        }
    }
    s32 room = *(s32*)(p + 4);
    Col4 col(0, 0, 0, 0x80);
    fn_80158B5C(*(void**)(lbl_8053AB10 + 0x2c), room, p + 0xc, col, lbl_80540C44);
}

extern "C" u8 fn_801F2740(void* a, s32 b);
extern "C" s32 fn_80230CFC(s32 a);
extern "C" void fn_802C0570(char* p) {
    s32 room;
    *(f32*)(p + 0x60) = -7.0f;
    *(f32*)(p + 0x64) = -7.0f;
    *(f32*)(p + 0x68) = 7.0f;
    *(f32*)(p + 0x6c) = 7.0f;
    JGeometry::TVec3<f32> saved(*(JGeometry::TVec3<f32>*)(p + 0xc));
    u8 flag = fn_801F2740(p, -1);
    if (flag) {
        u8 bit = 1;
        for (s32 i = 0; i < 4; i++, bit <<= 1) {
            if (flag & bit) {
                JGeometry::TVec3<f32> vec(*(JGeometry::TVec3<f32>*)fn_8023E724(i));
                s32 ix = (f32)__fabs(*(f32*)(p + 0xc) - vec.x);
                s32 iy = (f32)__fabs(*(f32*)(p + 0x10) - vec.y);
                s32 mode = fn_80230CFC(i);
                if ((ix >= 0 && ix <= 15 && mode == 0) || mode == 1) {
                    if (*(f32*)(p + 0xc) > vec.x) {
                        *(f32*)(p + 0xc) += (f32)((15 - ix) >> 1);
                    } else {
                        *(f32*)(p + 0xc) -= (f32)((15 - ix) >> 1);
                    }
                }
                room = *(s32*)(p + 4);
                u8* mgr = fn_802D6A9C();
                if (mgr[room + 0x131df] == 0) {
                    if ((iy >= 0 && iy <= 15 && mode == 3) || mode == 2) {
                        if (*(f32*)(p + 0x10) > vec.y) {
                            *(f32*)(p + 0x10) += (f32)((15 - iy) >> 1);
                        } else {
                            *(f32*)(p + 0x10) -= (f32)((15 - iy) >> 1);
                        }
                    }
                }
            }
        }
    }
    if (flag) {
        if (fn_801F2618(p, 0, 0) == 1) {
            *(JGeometry::TVec3<f32>*)(p + 0xc) = saved;
        }
    }
    *(f32*)(p + 0x60) = -8.0f;
    *(f32*)(p + 0x64) = -8.0f;
    *(f32*)(p + 0x68) = 8.0f;
    *(f32*)(p + 0x6c) = 8.0f;
}

extern "C" f32 lbl_80540C60;
extern "C" f32 lbl_80540C68;
extern "C" s32 fn_8023AF14(f32* box, s32 room, s32 zero, f32 z = lbl_80540C40);
extern "C" void fn_8022FE80(s32 a, s32 room, s32 handle, s32 d, s32 e);
extern "C" BOOL fn_80388CAC(s32 a, s32 b);
extern "C" BOOL fn_8023061C(s32 a, s32 b);
extern "C" BOOL fn_80230534(s32 a);
extern "C" void fn_801F35AC(char* p);
extern "C" void fn_8038AD24(s32 a, s32 b, s32 c, s32 d, void* e, s32 f);
extern "C" void fn_8013CC50(s32 room, void* pos, f32 f, s32 id, s32 a, s32 b, s32 c, s32 d, s32 e);
extern "C" void fn_801F0E34(char* p, s32 id, s32 zero);
extern "C" BOOL fn_802DE9A0(void);
extern "C" BOOL fn_802DEB58(void);
extern "C" BOOL fn_802DE7CC(void);
extern "C" BOOL fn_802D46D8(u8* mgr, s32 a, s32 b, s32 c);
extern "C" s32 fn_8022CAF8(s32 a);
extern "C" BOOL fn_8022F478(s32 a);
extern "C" BOOL fn_8022C0A0(s32 a);
extern "C" BOOL fn_8023E8F0(s32 a);
extern "C" void fn_802C0570(char* p);
extern "C" BOOL fn_802BFF30(u8* this_, s32 room);
extern "C" void fn_802C07DC(char* p) {
    f32 box[4];
    Vec3f zero;
    Vec3f v2;
    JGeometry::TVec3<f32> position;
    u32 tmp[2];
    s32 hit;
    s32 room;
    u8* mgr;
    s32 state;

    f32 b3, b2, b1, b0, raw;
    f32 y = *(f32*)(p + 0x10);
    f32 x = *(f32*)(p + 0xc);
    box[0] = *(f32*)(p + 0x60); b0 = box[0] + x;
    box[1] = *(f32*)(p + 0x64); b1 = box[1] + y;
    box[2] = *(f32*)(p + 0x68); b2 = box[2] + x;
    raw = *(f32*)(p + 0x6c); b3 = raw + y; box[3] = raw;
    box[0] = b0; box[1] = b1; box[2] = b2; box[3] = b3;
    hit = fn_8023AF14(box, *(s32*)(p + 4), 0, 0.0f);
    if (*(s32*)(p + 0x248) != 0) {
        if (*(s32*)(p + 0x250) != 0) {
            *(s32*)(p + 0x24c) -= 8;
            if (*(s32*)(p + 0x24c) < 0x3c) {
                *(s32*)(p + 0x250) = 0;
            }
        } else {
            *(s32*)(p + 0x24c) += 8;
            if (*(s32*)(p + 0x24c) >= 0xff) {
                *(s32*)(p + 0x24c) = 0xff;
                *(s32*)(p + 0x250) = 1;
            }
        }
        *(s32*)(p + 0x248) -= 1;
        if (*(s32*)(p + 0x248) == 0) {
            *(s32*)(p + 0x24c) = 0xff;
            *(s32*)(p + 0x250) = 1;
        }
    }
    state = *(s32*)(p + 0x230);
    switch (state) {
    case 0:
        *(JGeometry::TVec3<f32>*)(p + 0xc) += *(JGeometry::TVec3<f32>*)(p + 0x3c);
        room = *(s32*)(p + 4);
        mgr = fn_802D6A9C();
        if (mgr[0x131df + room] == 0) {
            if (*(f32*)(p + 0x14) > 0.0f) {
                *(f32*)(p + 0x44) = *(f32*)(p + 0x44) - lbl_80540C60;
                zero.x = 0.0f;
                zero.y = 0.0f;
                zero.z = 0.0f;
                if (fn_801F2618(p, &zero, 0)) {
                    if (zero.x != lbl_80540C40) {
                        *(f32*)(p + 0x3c) = *(f32*)(p + 0x3c) * lbl_80540C64;
                    }
                    if (zero.y != lbl_80540C40) {
                        *(f32*)(p + 0x40) = *(f32*)(p + 0x40) * lbl_80540C64;
                    }
                }
            } else if (*(f32*)(p + 0x14) <= 0.0f) {
                *(f32*)(p + 0x14) = 0.0f;
                *(f32*)(p + 0x44) = 0.0f;
                *(f32*)(p + 0x40) = 0.0f;
                *(f32*)(p + 0x3c) = 0.0f;
            }
        } else {
                if (fn_801F2618(p, &v2, 0) == 1 && 0.0f != v2.y) {
                    *(f32*)(p + 0x44) = 0.0f;
                *(f32*)(p + 0x40) = 0.0f;
                *(f32*)(p + 0x3c) = 0.0f;
                }
                *(f32*)(p + 0x40) = *(f32*)(p + 0x40) + lbl_80540C68;
        }
        fn_802C0570(p);
        if (hit >= 0) {
            if ((u8)fn_8022C0A0(hit)) {
                if ((u8)fn_8023E8F0(hit) && (u8)fn_802BFF30((u8*)p, hit) == 1) {
                *(s32*)(p + 0xb0) = 0;
                *(s32*)(p + 0x230) = 1;
                return;
                }
            } else {                if (*(u8*)(lbl_8053AAF8 + 0x7f) == 1 && (fn_8022CAF8(hit) != 4 || !(u8)fn_8022F478(hit))) {
                    *(s32*)(p + 0x260) = hit;
                    if ((u8)fn_8022F514(hit)) {
                        *(s32*)(p + 0x260) = fn_8022F3DC(hit);
                    }
                    if (!(u8)fn_802D46D8(fn_802D6A9C(), *(s32*)(p + 0x260), 0x151, 0) && (u8)fn_802DE7CC()) {
                        *(s32*)(p + 0x25c) = hit;
                        if (fn_8022CAF8(hit) != 4) {
                            *(s32*)(p + 0x25c) = *(s32*)(p + 0x260);
                        }
                        if (*(u8*)(lbl_8053AAF8 + 0x7e) == 1) {
                            if ((u8)fn_802308E0(*(s32*)(p + 0x260)) == 1) {
                                fn_8022FE80(*(s32*)(p + 0x25c), *(s32*)(p + 4), *(s32*)(p + 0x198), 0, 0);
                                *(s32*)(p + 0x230) = 2;
                                return;
                            }
                        } else if (fn_8023077C() == 1) {
                            fn_8022FE80(*(s32*)(p + 0x25c), *(s32*)(p + 4), *(s32*)(p + 0x198), 0, 0);
                            *(s32*)(p + 0x230) = 2;
                            return;
                        }
                    }
                }
            }
        }

        {
            s32 type = fn_8022461C((s32)(p + 0xc), *(s32*)(p + 4));
            if ((u16)type == 3 || (u16)type == 14 || (u16)type == 13) {
                if ((u16)type == 14) {
                    if ((u8)fn_802DE9A0()) {
                        fn_8013CC50(*(s32*)(p + 4), p + 0xc, lbl_80540C38, 0x2a9, -1, 1, 0, 0, 1);
                        fn_8013CC50(*(s32*)(p + 4), p + 0xc, lbl_80540C38, 0x2aa, 0, 0, 0, 0, 1);
                        fn_801F0E34(p, 0x5005f, 0);
                    } else if ((u8)fn_802DEB58()) {
                        fn_8013CC50(*(s32*)(p + 4), p + 0xc, lbl_80540C38, 0x45e, -1, 1, 0, 0, 1);
                        fn_8013CC50(*(s32*)(p + 4), p + 0xc, lbl_80540C38, 0x45f, 0, 0, 0, 0, 1);
                        fn_801F0E34(p, 0x5003f, 0);
                    }
                } else if ((u16)type == 13) {
                    fn_8013CC50(*(s32*)(p + 4), p + 0xc, lbl_80540C38, 0x3d0, 0, 1, 0, 0, 1);
                    fn_801F0E34(p, 0x30022, 0);
                }
                *(u8*)(p + 0x11c) = 0;
            } else {
        if (*(u8*)(lbl_8053AAF8 + 0x7f) == 0) {
            *(s32*)(p + 0x254) -= 1;
            if (*(s32*)(p + 0x254) <= 0x78) {
                if (*(s32*)(p + 0x250) != 0) {
                    *(s32*)(p + 0x24c) -= 8;
                    if (*(s32*)(p + 0x24c) < 0x3c) {
                        *(s32*)(p + 0x250) = 0;
                    }
                } else {
                    *(s32*)(p + 0x24c) += 8;
                    if (*(s32*)(p + 0x24c) >= 0xff) {
                        *(s32*)(p + 0x24c) = 0xff;
                        *(s32*)(p + 0x250) = 1;
                    }
                }
                if (*(s32*)(p + 0x254) == 0) {
                    *(u8*)(p + 0x11c) = 0;
                }
            }
        }

            }
        }
        break;
    default:
        *(u8*)(p + 0x11c) = 0;
        if (*(s32*)(p + 0x234) == 1) {
            fn_801F35AC(p);
        } else {
            void* owner;
            s32 item;
            item = *(s32*)(p + 0x270);
            owner = *(void**)(p + 0x264);
            const u32* words = (u32*)(p + 0x268);
            u32 t1, t0;
            t0 = *words++;
            t1 = *words;
            tmp[0] = t0;
            tmp[1] = t1;
            fn_802D6F38(fn_802D6A9C(), owner, tmp, item, 0);
        }
        break;
    case 2:
        fn_8022FE80(*(s32*)(p + 0x25c), *(s32*)(p + 4), *(s32*)(p + 0x198), 0, 0);
        {
            s32 handle = *(s32*)(p + 0x198);
            s32 area = *(s32*)(p + 4);
            position = *(JGeometry::TVec3<f32>*)(p + 0xc);
            fn_8038AD24(*(s32*)(p + 0x25c), 0x151, handle, area, &position, 4);
        }
        *(s32*)(p + 0x230) = 3;
        break;
    case 3:
        fn_8022FE80(*(s32*)(p + 0x25c), *(s32*)(p + 4), *(s32*)(p + 0x198), 0, 0);
        if (!(u8)fn_80388CAC(*(s32*)(p + 0x25c), *(s32*)(p + 0x198))) {
            return;
        }
        if (*(u8*)(lbl_8053AAF8 + 0x7e) == 1) {
            if ((u8)fn_8023061C(*(s32*)(p + 0x260), 0) == 1) {
                *(s32*)(p + 0x230) = 0;
            }
        } else {
            if ((u8)fn_80230534(0) == 1) {
                *(s32*)(p + 0x230) = 0;
            }
        }
        break;

    }
}

extern "C" void fn_802C0EE0(char* p) {
    f32 z = lbl_80540C40;
    *(f32*)(p + 0x44) = z;
    *(f32*)(p + 0x40) = z;
    *(f32*)(p + 0x3c) = z;
    *(s32*)(p + 0x248) = 0;
    if (*(s32*)(p + 0x254) < 0xb4) {
        *(s32*)(p + 0x254) = 0xb4;
    }
    *(s32*)(p + 0x24c) = 0xff;
    *(s32*)(p + 0x250) = 1;
}

extern "C" void fn_802C0F20(char* p) {
    s32 t;
    s32 v;
    s32 w;
    u32 g;

    *(s32*)(p + 0x238) = *(s32*)(p + 0x90) & 0x7f;
    t = *(s32*)(p + 0x238);
    if (t == 0xb || t == 0x16) {
        *(s32*)(p + 0x23c) = (*(u32*)(p + 0x90) >> 22) & 0x1f;
        *(s32*)(p + 0x234) = (*(u32*)(p + 0x90) >> 7) & 0x1f;
        *(s32*)(p + 0x240) = (*(u32*)(p + 0x90) >> 12) & 0x1f;
        *(s32*)(p + 0x244) = (*(u32*)(p + 0x90) >> 17) & 0x1f;
    } else {
        *(s32*)(p + 0x23c) = (*(u32*)(p + 0x90) >> 22) & 0x1f;
        *(s32*)(p + 0x234) = (*(u32*)(p + 0x90) >> 7) & 0x1f;
        *(s32*)(p + 0x240) = (*(u32*)(p + 0x90) >> 12) & 0x1f;
        *(s32*)(p + 0x244) = (*(u32*)(p + 0x90) >> 17) & 0x1f;
        if (*(s32*)(p + 0x244) >= 4) {
            *(s32*)(p + 0x244) = -1;
        }
    }
    *(s32*)(p + 0xb0) = 0x20000;
    *(u32*)(p + 0x264) = *(u32*)(p + 0x90);
    {
        f32 x = *(f32*)(p + 0xc);
        f32 y = *(f32*)(p + 0x10);
        *(f32*)(p + 0x268) = x;
        *(f32*)(p + 0x26c) = y;
    }
    v = *(u32*)(fn_802D6A9C() + 0x18);
    {
        u8* m = fn_802D6A9C();
        *(u32*)(p + 0x270) = (*(u32*)(p + 0x244) << 24) | ((*(u32*)(m + 0x14) & 0xff) << 16) | ((v & 0xff) << 8) | (*(u32*)(p + 4) & 0xff);
    }
    *(f32*)(p + 0x60) = -8.0f;
    *(f32*)(p + 0x64) = -8.0f;
    *(f32*)(p + 0x68) = 8.0f;
    *(f32*)(p + 0x6c) = 8.0f;
    *(f32*)(p + 0x80) = -6.0f;
    *(f32*)(p + 0x84) = -6.0f;
    *(f32*)(p + 0x88) = 6.0f;
    *(f32*)(p + 0x8c) = 6.0f;
    t = *(s32*)(p + 0x234);
    if (t == 0 || t == 2 || t == 3) {
        Vec3f d;
        *(s32*)(p + 0x230) = 0;
        if (*(s32*)(p + 0x234) == 2) {
            *(s32*)(p + 0x234) = 0;
        }
        if (*(s32*)(p + 0x234) == 3) {
            w = *(s32*)(p + 4);
            if (*(u8*)((u32)fn_802D6A9C() + 0x131df + w) != 0) {
                w = fn_801CD664(2) + 1;
                JGeometry::TVec3<f32> vec(0.0f, -(f32)w, 0.0f);
                *(JGeometry::TVec3<f32>*)(p + 0x3c) = vec;
            } else {
                w = fn_801CD664(3) + 1;
                JGeometry::TVec3<f32> vec(0.0f, 0.0f, (f32)w);
                *(JGeometry::TVec3<f32>*)(p + 0x3c) = vec;
            }
        } else {
            w = *(s32*)(p + 4);
            if (*(u8*)((u32)fn_802D6A9C() + 0x131df + w) != 0) {
                w = fn_801CD664(3) + 1;
                v = fn_801CD664(5) - 2;
                JGeometry::TVec3<f32> vec(lbl_80540C6C * (f32)v, 0.0f, (f32)w);
                *(JGeometry::TVec3<f32>*)(p + 0x3c) = vec;
            } else {
                w = fn_801CD664(3) + 2;
                v = fn_801CD664(5) - 2;
                s32 b = fn_801CD664(5) - 2;
                JGeometry::TVec3<f32> vec(lbl_80540C6C * (f32)b, lbl_80540C6C * (f32)v, (f32)w);
                *(JGeometry::TVec3<f32>*)(p + 0x3c) = vec;
            }
        }
        if (fn_801F2618(p, &d, 0)) {
            if (d.x != lbl_80540C40) {
                *(f32*)(p + 0x3c) = *(f32*)(p + 0x3c) * lbl_80540C64;
            }
            if (d.y != lbl_80540C40) {
                *(f32*)(p + 0x40) = *(f32*)(p + 0x40) * lbl_80540C64;
            }
        }
        if (*(s32*)(p + 0x234) == 0) {
            Vec2f pos;
            g = *(u32*)(fn_802D6A9C() + 0x18);
            u8* mgr = fn_802D6A9C();
            pos.x = *(f32*)(p + 0xc);
            pos.y = *(f32*)(p + 0x10);
            w = (*(u32*)(p + 0x244) << 24) | ((*(u32*)(mgr + 0x14) & 0xff) << 16) | ((g & 0xff) << 8) | (*(u32*)(p + 4) & 0xff);
            v = *(u32*)(p + 0x90);
            Vec2f tmp = pos;
            fn_802D6F38(fn_802D6A9C(), (void*)v, &tmp, w, 1);
        }
        *(s32*)(p + 0x248) = 0x96;
    } else {
        *(s32*)(p + 0x230) = 0;
        *(s32*)(p + 0x248) = 0;
    }
    *(s32*)(p + 0x24c) = 0xff;
    *(s32*)(p + 0x250) = 1;
    *(s32*)(p + 0x258) = 0;
    *(s32*)(p + 0x254) = 0xb4;
    if (*(u8*)(lbl_8053AAF8 + 0x7f) == 0) {
        if (*(s32*)(p + 0x234) == 0) {
            *(s32*)(p + 0x254) = 0xb4;
        } else {
            *(s32*)(p + 0x254) = 0x258;
        }
    }
    g = *(s32*)(p + 4);
    if (*(u8*)((u32)fn_802D6A9C() + 0x131df + g) == 1) {
        *(f32*)(p + 0x10) = *(f32*)(p + 0x10) - *(f32*)(p + 0x14);
        *(f32*)(p + 0x14) = 0.0f;
        *(f32*)(p + 0x40) = *(f32*)(p + 0x40) - *(f32*)(p + 0x44);
        *(f32*)(p + 0x44) = 0.0f;
    }
}

static void __sinit_tu_802BFB7C_cpp(void) {}

