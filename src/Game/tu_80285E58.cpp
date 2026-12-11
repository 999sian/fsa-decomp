#include "types.h"
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JAudio/JASFakeMatchFSA.h"


extern void* lbl_8053AAF8;
extern "C" u8 fn_802413F0(void);
extern "C" u8 fn_80241E28(char* p, s32 a, char* b);
extern "C" s32 Player_GetLinkTargetIndex(char* p);
extern "C" u8 fn_80270A8C(char* p);
extern "C" u8 fn_8024B24C(char* p);
extern "C" u8 fn_802DEB58(void);
extern "C" u8 fn_802412CC(char* p);
extern "C" void fn_8024F0E8(char* p, s32 msg);
extern "C" u32 fn_8022461C(char* p, s32 a);
extern "C" u8 fn_80225BE4(char* p, s32 a);
extern "C" u8 Player_GetField_0x454(char* p);
extern "C" u8 fn_80240B84(char* p);
extern "C" u8 fn_80240D50(char* p);
extern "C" u8 fn_802412A4(char* p);
extern "C" u8 fn_80240670(char* p);
extern "C" u8 fn_80240F28(char* p);
extern "C" void fn_8013CC50(s32, void*, f32, s32, s32, s32, s32, s32, s32);
extern "C" s32 fn_8024064C(void* p);
extern "C" s32 fn_8023DE58(void* p);
extern "C" s32 fn_8030AAF4(s32 i);
extern "C" void* fn_8008E328(s32 slot);
extern "C" u8 fn_80247534(void* p);
extern "C" u8 fn_8022E438(s32 h, s32 i);
extern "C" u8 fn_80236B50(s32 i);
extern "C" u8 fn_8022D75C(s32 i);
extern "C" u8 Player_IsLinked(char* p);
extern "C" s32 fn_802486A0(char* p);
extern "C" s32 fn_8022EA0C(s32 h);
extern "C" u8 fn_80230188(s32 h);
extern "C" void* fn_8023E724(s32 h);
extern "C" u8 fn_8023EA28(s32 h);
extern "C" u8 fn_80234ECC(s32 h);
extern "C" u8 fn_80235274(s32 h);
extern "C" u8 fn_80234CF8(s32 h);
extern "C" u8 fn_80234C5C(s32 h);
extern "C" u8 fn_80235744(s32 h);
extern "C" u8 fn_802353AC(s32 h);
extern "C" u8 fn_80233DA4(s32 h);
extern "C" u8 fn_80233EDC(s32 h);
extern "C" u8 fn_80234E30(s32 h);
extern "C" s32 fn_80248970(char* p);
extern "C" void* fn_80309D6C(void* p, s32 a, s32 n);
extern "C" void fn_80248004(char* p, s32 a, s32 b);
extern "C" u8 fn_80234134(void);
extern "C" u8 fn_8022BC38(s32 a, s32 b, void* c);
extern "C" void fn_80230FD0(s32 h, void* s);
extern "C" u8 fn_8023ED8C(s32 h);
extern "C" void fn_8023ECF0(s32 h);
extern "C" void fn_8023105C(void);
extern "C" void fn_802310F8(s32 h);
extern void* lbl_8053AD30;
extern const f32 lbl_80540410;
extern const f32 lbl_8054042C;
extern const f32 lbl_80540430;
extern const f32 lbl_80540434;
extern "C" s32 fn_80241794(char*);
extern "C" u8 fn_80241200(char*);
extern "C" void fn_802870C8(char* p);
extern "C" void fn_80265E88(char* p);
extern "C" void fn_8024CA20(char* p);
extern "C" void fn_80285E58(char* p) {
    s32 count = *(s32*)(p + 0x11f4);
    if (count > 0) {
        *(s32*)(p + 0x11f4) = count - 1;
        char* q = p;
        for (int i = 0; i < 80; i++) {
            *(s32*)(q + 0xdb0) = -1;
            *(s32*)(q + 0x1030) = -1;
            q += 4;
        }
    } else {
        fn_802870C8(p);
    }
    fn_80265E88(p);
    fn_8024CA20(p);
}

extern "C" void* fn_802D6A9C();
static inline u8 playerRoomFlag(char* p) {
    s32 room = *(s32*)(p + 0x3b4);
    u8* base = (u8*)fn_802D6A9C() + 0x10000;
    return base[room + 0x31df];
}
extern const f32 lbl_80540414;
extern const f32 lbl_80540418;
extern const f32 lbl_80540424;
extern "C" u8 fn_80224B88(char*, s32);
extern "C" u8 fn_8022517C(char*, s32);
extern "C" u8 fn_80224E88(char*, s32);
extern "C" void* fn_801F856C();
extern "C" void Actor_CreateByID(void*, u32, s32, void*, u32, s32, s32);
extern "C" void fn_80285F44(char* p) {
    if (!fn_802413F0() || !fn_80241E28(p, *(s32*)(p + 0x3b8), p + 0x14) ||
        (Player_IsLinked(p) && fn_80234E30(Player_GetLinkTargetIndex(p))) || fn_80270A8C(p)) {
        *(s32*)(p + 0x448) = 4;
    } else {
        if ((*(f32*)(p + 0x10) <= lbl_80540410 && *(f32*)(p + 0x1c) > lbl_80540410 &&
             (*(s32*)(p + 0x1240) != 0x1f || !playerRoomFlag(p))) ||
            (playerRoomFlag(p) && (*(u8**)(p + 0xbf0))[0xb5] == 1 && (*(u8**)(p + 0xbf0))[0xb4] == 0)) {
            if (*(s32*)(p + 0x448) == 0) {
                *(s32*)(p + 0x448) = 4;
                s32 kind = fn_8022461C(p + 8, *(s32*)(p + 0x3b4));
                if (fn_8024B24C(p)) {
                    if (fn_802DEB58()) {
                        if (fn_802412CC(p)) fn_8024F0E8(p, 0x20065);
                        else fn_8024F0E8(p, 0x20055);
                    } else fn_8024F0E8(p, 0x2001f);
                } else if ((u16)kind != 0xe && (u16)kind != 3) {
                    if ((u16)kind == 0x39) fn_8024F0E8(p, 0x20055);
                    else if ((u16)kind == 0xd) fn_8024F0E8(p, 0x2003a);
                    else if (fn_80224B88(p + 8, *(s32*)(p + 0x3b4))) fn_8024F0E8(p, 0x20056);
                    else if (fn_8022517C(p + 8, *(s32*)(p + 0x3b4))) fn_8024F0E8(p, 0x20054);
                    else if (fn_80224E88(p + 8, *(s32*)(p + 0x3b4))) fn_8024F0E8(p, 0x2005f);
                    else fn_8024F0E8(p, 0x2001f);
                }
                if (*(s32*)(p + 0x1240) != 4 || *(s32*)(p + 0x45c) != 4) {
                    JGeometry::TVec3f pos = *(JGeometry::TVec3f*)(p + 8);
                    pos.y += lbl_80540414;
                    if (!fn_8024B24C(p) && ((u16)kind == 0xe || (fn_802DEB58() && fn_80225BE4(p + 8, *(s32*)(p + 0x3b4)))) && fn_802412CC(p)) {
                        fn_8013CC50(*(s32*)(p + 0x3b4), &pos, lbl_80540418, 0x4f7, -1, 0, 0, 0, 1);
                        fn_8013CC50(*(s32*)(p + 0x3b4), &pos, lbl_80540418, 0x4f8, 0, 0, 0, 0, 1);
                        fn_8013CC50(*(s32*)(p + 0x3b4), &pos, lbl_80540418, 0x4f9, 0, 0, 0, 0, 1);
                        fn_8013CC50(*(s32*)(p + 0x3b4), &pos, lbl_80540418, 0x4fa, 0, 0, 0, 0, 1);
                    }
                    if (fn_8024B24C(p)) {
                        fn_8013CC50(*(s32*)(p + 0x3b4), &pos, lbl_80540418, 0x3cf, 0, 0, 0, 0, 1);
                    } else if ((u16)kind != 0xe && (u16)kind != 3) {
                        if (fn_80225BE4(p + 8, *(s32*)(p + 0x3b4))) {
                            if (fn_802412CC(p)) {
                                fn_8013CC50(*(s32*)(p + 0x3b4), &pos, lbl_80540418, 0x4f3, -1, 0, 0, 0, 1);
                                fn_8013CC50(*(s32*)(p + 0x3b4), &pos, lbl_80540418, 0x4f4, 0, 0, 0, 0, 1);
                                fn_8013CC50(*(s32*)(p + 0x3b4), &pos, lbl_80540418, 0x4f5, 0, 0, 0, 0, 1);
                                fn_8013CC50(*(s32*)(p + 0x3b4), &pos, lbl_80540418, 0x4f6, 0, 0, 0, 0, 1);
                                s32 index = *(s32*)(p + 4);
                                Actor_CreateByID(fn_801F856C(), 'PEFF', *(s32*)(p + 0x3b4), p + 8, (index & 3) | 0x2c, -1, index);
                            } else {
                                fn_8013CC50(*(s32*)(p + 0x3b4), &pos, lbl_80540418, 0x3d0, 0, 0, 0, 0, 1);
                            }
                        } else if ((u16)kind == 0x39) {
                            fn_8013CC50(*(s32*)(p + 0x3b4), &pos, lbl_80540418, 0x3d0, 0, 0, 0, 0, 1);
                        } else {
                            fn_8013CC50(*(s32*)(p + 0x3b4), &pos, lbl_80540418, 0x3cf, 0, 0, 0, 0, 1);
                        }
                    }
                }
            } else *(s32*)(p + 0x448) = 4;
        } else if (*(s32*)(p + 0x448) > 0) {
            --*(s32*)(p + 0x448);
        }
    }
    if ((!playerRoomFlag(p) && *(f32*)(p + 0x10) <= lbl_80540410) ||
        (playerRoomFlag(p) && (*(u8**)(p + 0xbf0))[0xb4] == 0)) {
        if (!Player_GetField_0x454(p) && !fn_80240B84(p) && !fn_80240D50(p) &&
            !fn_802412A4(p) && !fn_80240670(p) && !fn_80240F28(p)) {
            const JGeometry::TVec3f& movement = *(JGeometry::TVec3f*)(p + 8) - *(JGeometry::TVec3f*)(p + 0x14);
            f32 distance = ((JGeometry::TVec2f&)movement).length();
            if (distance >= lbl_80540424) {
                s32 kind = fn_8022461C(p + 8, *(s32*)(p + 0x3b4));
                if ((u16)kind != 0xe && (u16)kind != 3 && (u16)kind != 0xd) {
                    if ((u16)kind == 0x39) fn_8024F0E8(p, 0x2001e);
                    else if (fn_8022517C(p + 8, *(s32*)(p + 0x3b4))) fn_8024F0E8(p, 0x2001c);
                }
            }
        }
    }
}

extern "C" void fn_80286688(u8* p) {
    void* pad;
    s32 ok = *(s32*)((u8*)lbl_8053AAF8 + 0x4c) == 0xb;
    if (ok != 0) return;
    if (!(*((u8*)lbl_8053AAF8 + 0x7e) == 0 && (*((u8*)lbl_8053AAF8 + 0x82) & ((1 << *(u32*)(p + 4)) & 0xff)) != 0)) return;
    {
        if (fn_8023DE58((void*)fn_8024064C(p)) < 8) {
            p[0x13b8] = 0;
        } else {
            pad = fn_8008E328(fn_8030AAF4(*(s32*)(p + 0x11ec)));
            if (fn_80247534(p) == 0 && pad != 0 && (*(u32*)((u8*)pad + 0x1c) & 0x10) != 0) {
                if (p[0x13b8] == 1) p[0x13b8] = 0;
                else p[0x13b8] = 1;
            }
        }
    }
}

extern "C" void fn_8027FA08(char*, void*);
extern "C" u8 fn_8025197C(char*, s32);
extern "C" u8 fn_80250D30(char*);
extern "C" u8 fn_8024FEFC(char*);
extern "C" u8 fn_80240DAC(char*);
extern "C" u8 fn_80240D8C(char*);
extern f32 lbl_80540428;
static inline f32 linkedSqrt(const f32 x) {
    if (x <= 0.0f) return x;
    f32 y = __frsqrte(x);
    y = 0.5f * y * (3.0f - x * (y * y));
    return x * y;
}

static inline f32 linkedDistanceXY(const JGeometry::TVec3f& v) {
    return JGeometry::TUtilf::sqrt(v.x * v.x + v.y * v.y);
}

extern "C" void fn_8028676C(char* p) {
    JGeometry::TVec3f saved;
    fn_8027FA08(p, &saved);
    if (!Player_IsLinked(p)) {
        if (*(u8*)(p + 0x1216)) {
            ++*(s32*)(p + 0x1228);
            if (fn_8025197C(p, 1) || *(s32*)(p + 0x1228) > 180) {
                *(f32*)(p + 8) = *(f32*)(p + 0x38);
                *(f32*)(p + 0xc) = *(f32*)(p + 0x3c);
                *(f32*)(p + 0x10) = *(f32*)(p + 0x40);
                *(f32*)(p + 0x2c) = *(f32*)(p + 8);
                *(f32*)(p + 0x30) = *(f32*)(p + 0xc);
                *(f32*)(p + 0x34) = *(f32*)(p + 0x10);
                *(s32*)(p + 0x1228) = 0;
            }
        } else *(s32*)(p + 0x1228) = 0;
        return;
    }
    if (!Player_GetField_0x454(p) && !fn_80270A8C(p) && !fn_80250D30(p) && !fn_8024FEFC(p) &&
        *(f32*)(p + 0x10) <= lbl_80540410 &&
        fn_8022BC38(Player_GetLinkTargetIndex(p), *(s32*)(p + 0x3b4), p + 8)) {
        if (!fn_80234ECC(Player_GetLinkTargetIndex(p))) {
            const JGeometry::TVec3f& a = *(JGeometry::TVec3f*)fn_8023E724(Player_GetLinkTargetIndex(p)) - saved;
            f32 alen = ((const JGeometry::TVec2f&)a).length();
            const JGeometry::TVec3f& b = *(JGeometry::TVec3f*)(p + 8) - saved;
            f32 blen = ((const JGeometry::TVec2f&)b).length();
            if (alen <= blen) {
                ++*(s32*)(p + 0x1228);
                if (*(s32*)(p + 0x1238) > 0) --*(s32*)(p + 0x1238);
                if ((!fn_80240DAC(p) && !fn_80240D8C(p) && !*(u8*)(p + 0x43e) &&
                    fn_8025197C(p, 1)) || (fn_802486A0(p) == 5 && fn_80240B84(p)) ||
                    *(s32*)(p + 0x1228) > 180) {
                    f32* pos = (f32*)fn_8023E724(Player_GetLinkTargetIndex(p));
                    *(f32*)(p + 8) = pos[0];
                    *(f32*)(p + 0xc) = pos[1];
                    *(f32*)(p + 0x10) = pos[2];
                    *(s32*)(p + 0x1228) = 0;
                    *(s32*)(p + 0x1238) = 0;
                }
                goto afterRecovery;
            }
        }
        *(s32*)(p + 0x1228) = 0;
    } else *(s32*)(p + 0x1228) = 0;
afterRecovery:
    if (fn_80234E30(Player_GetLinkTargetIndex(p))) *(s32*)(p + 0x1228) = 0;
    if (fn_802486A0(p) == 4) *(s32*)(p + 0x1238) = 0;
    else {
        const JGeometry::TVec3f& delta = saved - *(JGeometry::TVec3f*)(p + 8);
        if (JGeometry::TUtilf::sqrt(delta.x * delta.x + delta.y * delta.y) < lbl_80540428) *(s32*)(p + 0x1238) = 0;
    }
}

extern "C" void fn_80286B74(char* p) {
    JGeometry::TVec3f pos;
    JGeometry::TVec3f delta;
    if (*(f32*)(p + 0xb90) <= lbl_80540410) return;
    if (*((u8*)lbl_8053AAF8 + 0x7f) != 0 && fn_80241794(p) <= 0 && !fn_80241200(p)) {
        s32 dir = *(s32*)(p + 0x3dc);
        if (dir == 0) {
            pos.set(lbl_8054042C + *(f32*)(p + 8), *(f32*)(p + 0xc), *(f32*)(p + 0x10));
        } else if (dir == 1) {
            pos.set(*(f32*)(p + 8) - lbl_8054042C, *(f32*)(p + 0xc), *(f32*)(p + 0x10));
        } else if (dir == 2) {
            pos.set(*(f32*)(p + 8), lbl_8054042C + *(f32*)(p + 0xc), *(f32*)(p + 0x10));
        } else {
            pos.set(*(f32*)(p + 8), *(f32*)(p + 0xc) - lbl_8054042C, *(f32*)(p + 0x10));
        }
    } else {
        pos.set(*(JGeometry::TVec3f*)(p + 8));
    }
    delta = pos - *(JGeometry::TVec3f*)(p + 0x338);
    if (delta.length() < lbl_80540430 && delta.length() > lbl_80540434) {
        delta.normalize();
        delta.scale(lbl_80540434);
        *(JGeometry::TVec3f*)(p + 0x338) += delta;
    } else {
        ((JGeometry::TVec3f*)(p + 0x338))->set(pos);
    }
}

extern "C" void fn_80286E10(u8* p) {
    s32 h29;
    s32 h28;
    s32 start;
    s32 h;
    if (*(s32*)(p + 0x1220) > 0) {
        return;
    }
    if (p[0x1216] == 1) {
        return;
    }
    for (s32 i = 0; i < 4; i++) {
        if (fn_8022E438(*(s32*)(p + 0x4), i)) {
            if (fn_80236B50(i)) {
                return;
            }
            if (fn_8022D75C(i)) {
                return;
            }
        }
    }
    if (Player_IsLinked((char*)p)) {
        return;
    }
    h = *(s32*)(p + 0x4);
    if (fn_802486A0((char*)p) == 4) {
        h = fn_8022EA0C(*(s32*)(p + 0x4));
    }
    if (fn_80230188(h)) {
        return;
    }
    if (!(*(f32*)((u8*)fn_8023E724(h) + 0x8) <= lbl_80540410)) {
        return;
    }
    if (fn_8023EA28(h)) {
        return;
    }
    if (fn_80234ECC(h)) {
        return;
    }
    if (fn_80235274(h)) {
        return;
    }
    if (fn_80234CF8(h)) {
        return;
    }
    if (fn_80234C5C(h)) {
        return;
    }
    if (fn_80235744(h)) {
        return;
    }
    if (fn_802353AC(h)) {
        return;
    }
    if (fn_80233DA4(h)) {
        return;
    }
    if (fn_80233EDC(h)) {
        return;
    }
    if (fn_80234E30(h)) {
        return;
    }
    if (fn_80248970((char*)p) < 2) {
        return;
    }
    if (p[0x121e] != 0) {
        return;
    }
    if (fn_80309D6C(lbl_8053AD30, fn_8030AAF4(*(s32*)(p + 0x11ec)), 0x400) == 0) {
        return;
    }
    if (fn_802486A0((char*)p) == 4) {
        start = *(s32*)(p + 0x1224);
        h28 = fn_8022EA0C(*(s32*)(p + 0x4));
        do {
            *(s32*)(p + 0x1224) = *(s32*)(p + 0x1224) + 1;
            if (*(s32*)(p + 0x1224) >= fn_80248970((char*)p)) {
                *(s32*)(p + 0x1224) = 0;
            }
            h29 = fn_8022EA0C(*(s32*)(p + 0x4));
            if (fn_80234134() || fn_8023EA28(h29)) {
                continue;
            }
            if (fn_8022BC38(h29, fn_8023DE58((void*)h28), fn_8023E724(h28))) {
                break;
            }
        } while (start != *(s32*)(p + 0x1224));
        if (start == *(s32*)(p + 0x1224)) {
            return;
        }
        fn_80230FD0(h29, (void*)0x10010);
        if (fn_8023ED8C(h28)) {
            fn_8023ECF0(h28);
            fn_8023105C();
            fn_802310F8(h28);
        }
    } else {
        fn_80248004((char*)p, 4, 1);
    }
}

extern "C" {
// state leave handlers
void fn_80285388(char*); void fn_8027D4F4(char*); void fn_8027CBB0(char*); void fn_8027CB24(char*);
void fn_8027C6B8(char*); void fn_8027BC90(char*); void fn_8027B5F0(char*); void fn_8027AA10(char*);
void fn_8027A178(char*); void fn_80285074(char*); void fn_80284DE4(char*); void fn_8028496C(char*);
void fn_80277EBC(char*); void fn_8027774C(char*); void fn_802775C8(char*); void fn_80279F94(char*);
void fn_802796B8(char*); void fn_802791AC(char*); void fn_8028447C(char*); void fn_80283D2C(char*);
void fn_80263854(char*); void fn_802636D0(char*); void fn_802635D4(char*); void fn_802632A4(char*);
void fn_80262B8C(char*); void fn_80262234(char*); void fn_8026173C(char*); void fn_80290E90(char*);
void fn_80290D58(char*); void fn_80290F20(char*); void fn_802771C8(char*); void fn_80277100(char*);
void fn_8025B368(char*); void fn_8025C7BC(char*); void fn_8025BDD8(char*); void fn_8025D9FC(char*);
void fn_80284290(char*); void fn_8025D6A0(char*); void fn_8025AEC4(char*); void fn_8025AAF4(char*);
void fn_8025A0B0(char*); void fn_80259784(char*); void fn_80258BBC(char*); void fn_8025888C(char*);
void fn_802586CC(char*); void fn_80283944(char*); void fn_80282FC8(char*); void fn_80282AA8(char*);
void fn_802828A8(char*); void fn_8028211C(char*); void fn_80281E84(char*); void fn_80281A18(char*);
void fn_802811C0(char*); void fn_80280DD8(char*);
// state enter handlers
void fn_80285C28(char*); void fn_802859B8(char*); void fn_802857C8(char*); void fn_80285668(char*);
void fn_8027DEA0(char*); void fn_8027D320(char*); void fn_8027CB9C(char*); void fn_8027CAA8(char*);
void fn_8027C4FC(char*); void fn_8027BA2C(char*); void fn_8027B304(char*); void fn_8027A908(char*);
void fn_8027A0D4(char*); void fn_80264768(char*); void fn_80264410(char*); void fn_80263BA0(char*);
void fn_80263848(char*); void fn_802636C4(char*); void fn_802635C8(char*); void fn_80263078(char*);
void fn_80262B6C(char*); void fn_80262188(char*); void fn_8028537C(char*); void fn_80285068(char*);
void fn_80279CFC(char*); void fn_8027966C(char*); void fn_80284DD0(char*); void fn_802848F0(char*);
void fn_80294ADC(char*); void fn_80294374(char*); void fn_80293E8C(char*); void fn_80293B1C(char*);
void fn_802938B8(char*); void fn_80293760(char*); void fn_80293534(char*); void fn_802932BC(char*);
void fn_80292E90(char*); void fn_80292944(char*); void fn_802927B0(char*); void fn_802925C4(char*);
void fn_80292454(char*); void fn_802922D0(char*); void fn_80291CB8(char*); void fn_80291B64(char*);
void fn_80295584(char*); void fn_802954B8(char*); void fn_80295334(char*); void fn_80295240(char*);
void fn_80292124(char*); void fn_80291E44(char*); void fn_8029185C(char*); void fn_802790C0(char*);
void fn_80277E18(char*); void fn_8027769C(char*); void fn_80277580(char*); void fn_802771BC(char*);
void fn_8028414C(char*); void fn_8025E79C(char*); void fn_8025D090(char*); void fn_8025C79C(char*);
void fn_8025BDC8(char*); void fn_8025B35C(char*); void fn_80283D20(char*); void fn_80284430(char*);
void fn_80284328(char*); void fn_8025D7E4(char*); void fn_8025B218(char*); void fn_8025AEB0(char*);
void fn_8025A9C0(char*); void fn_8025A04C(char*); void fn_80259660(char*); void fn_80258BA8(char*);
void fn_80258880(char*); void fn_80283CEC(char*); void fn_80283848(char*); void fn_80282E6C(char*);
void fn_80282A24(char*); void fn_8028286C(char*); void fn_80282094(char*); void fn_80281D50(char*);
void fn_80281760(char*); void fn_802810E4(char*);
// state update handlers
void fn_802859C4(char*); void fn_802857F0(char*); void fn_80285690(char*); void fn_8028538C(char*);
void fn_8027D5F0(char*); void fn_8027CC90(char*); void fn_8027CB44(char*); void fn_8027C6C4(char*);
void fn_8027BE74(char*); void fn_8027B648(char*); void fn_8027AAD0(char*); void fn_8027A1E0(char*);
void fn_80279FE8(char*); void fn_8026441C(char*); void fn_80263C64(char*); void fn_80263860(char*);
void fn_802636D4(char*); void fn_802635D8(char*); void fn_802632A8(char*); void fn_80262BAC(char*);
void fn_80262254(char*); void fn_80261750(char*); void fn_80285098(char*); void fn_80284E04(char*);
void fn_80279824(char*); void fn_802791B0(char*); void fn_80284978(char*); void fn_802844F8(char*);
void fn_802948C0(char*); void fn_80293FE4(char*); void fn_80293B30(char*); void fn_80293900(char*);
void fn_80293774(char*); void fn_802935A4(char*); void fn_80293398(char*); void fn_80292ECC(char*);
void fn_802929FC(char*); void fn_80292820(char*); void fn_802925E4(char*); void fn_802924AC(char*);
void fn_802922EC(char*); void fn_80292198(char*); void fn_80291B8C(char*); void fn_80291910(char*);
void fn_802954DC(char*); void fn_802953A0(char*); void fn_80295268(char*); void fn_8029513C(char*);
void fn_80291F10(char*); void fn_80291D28(char*); void fn_80290FC0(char*); void fn_80277F98(char*);
void fn_8027776C(char*); void fn_8027761C(char*); void fn_80277220(char*); void fn_80277104(char*);
void fn_80283E70(char*); void fn_8025DACC(char*); void fn_8025C894(char*); void fn_8025BEB0(char*);
void fn_8025B3F0(char*); void fn_8025B22C(char*); void fn_80283D00(char*); void fn_8028434C(char*);
void fn_80284294(char*); void fn_8025D6AC(char*); void fn_8025AED0(char*); void fn_8025AB00(char*);
void fn_8025A15C(char*); void fn_80259830(char*); void fn_80258BE8(char*); void fn_80258890(char*);
void fn_802586D0(char*); void fn_80283948(char*); void fn_80282FE0(char*); void fn_80282ACC(char*);
void fn_80282958(char*); void fn_80282178(char*); void fn_80281E98(char*); void fn_80281A90(char*);
void fn_8028126C(char*); void fn_80280E44(char*);
// per-frame player parts
void fn_80242BC0(char*); void fn_80242940(char*); void fn_80242CB0(char*); void fn_80280B30(char*);
void fn_8025250C(char*); void fn_80270D08(char*); void fn_80261468(char*); void fn_80265DB0(char*);
void fn_8024EE24(char*); void fn_802585F4(char*); void fn_8025851C(char*); void fn_80258470(char*);
void fn_80258384(char*); void fn_8025825C(char*); void fn_8025819C(char*); void fn_802580E0(char*);
void fn_80258070(char*); void fn_80257FF4(char*); void fn_8025785C(char*); void fn_8024BBB8(char*);
void fn_80247F58(char*); void fn_80247F0C(char*); void fn_8024762C(char*); void fn_80265AE4(char*);
void fn_8027F1C8(char*); void fn_80250090(char*); void fn_8024F63C(char*); void fn_80265D8C(char*);
void fn_80265D68(char*); void fn_80241E64(char*);
u8 fn_8025F418(char* p);
u8 fn_8022F478(s32 h);
s32 fn_8022D498(s32 h);
u8 Player_GetField_0xce8(char* p);
void* fn_8023E214(s32 h);
s32 fn_8023E10C(s32 h);
void fn_80251AEC(char* p, s32 state);
void* fn_8023E32C(s32 h);
void fn_8030BD3C(void* a, s32 h);
s32 fn_80230CFC(s32 h);
void* fn_801F666C(void* mgr, s32 handle);
u8 fn_8025EFFC(char* p, s32 handle, s32 a, s32 b);
void fn_8025F698(char* p, s32 a);
void* fn_80131F0C(void);
u8 fn_80131D98(void* a);
void fn_80238548(s32 h, s32 a, void* pos, s32 b);
s32 fn_8024189C(char* p);
u8 fn_80241380(char* p);
u8 fn_802431B8(char* p);
u8 fn_802265DC(char* pos, s32 room, s32 a);
void fn_8029E508(void* map, void* pos, s32 h, s32 room);
u8 fn_80246464(char* p);
u8 fn_8025F590(char* p);
s32 fn_80239040(s32 a);
s32 fn_80238F78(s32 a);
u8 fn_802DEBF8(void);
u8 fn_802DEBA0(void);
void* fn_80246B10(char* p, s32 mask);
u8 fn_8023BCD4(s32 h);
u8 fn_802DEA34(void);
u8 fn_802DEABC(void);
s8 fn_8024EE0C(char* p);
s8 fn_8024EE14(char* p);
void fn_8013CB44(void* effect, void* pos, s32 a, s32 b, s32 c);
u8 fn_802518AC(char* p, s32 a);
u8 fn_802255F4(const JGeometry::TVec3f& pos, s32 room);
void fn_80226850(char* pos, s32 room);
s32 fn_8026FC20(char* p);
}
extern bool lbl_8053ABA8;
extern bool lbl_8053ABF0;
extern void* lbl_8053AC98;
extern char* lbl_8053AB10;
extern const f32 lbl_8054043C;
extern const f32 lbl_80540440;
extern const f32 lbl_80540444;
extern const f32 lbl_80540448;
extern const f32 lbl_8054044C;
extern const f32 lbl_80540450;
extern const f32 lbl_80540454;

// fn_802413F0 takes the player, though the older callers here pass nothing.
static inline u8 playerCanAct(char* p) {
    return ((u8 (*)(char*))fn_802413F0)(p);
}

// Stops the looping effect held in `slot`.
static inline void playerStopEffect(char** slot) {
    char* effect = *slot;
    if (effect != 0) {
        *(u32*)(effect + 0xf4) |= 1;
        *(s32*)(effect + 0x24) = 1;
        *slot = 0;
    }
}

// Starts looping effect `id` at the player, facing the way the player faces.
static inline void* playerStartEffect(char* p, s32 id) {
    s32 room = *(s32*)(p + 0x3b4);
    return ((void* (*)(s32, void*, f32, s32, s32, s32, s32, s32, s32))fn_8013CC50)(
        room, p + 8, lbl_80540418, id, fn_8024EE14(p), fn_8024EE0C(p), 0, 0, 1);
}

extern "C" void fn_8027F16C(char* p);
extern "C" s32 fn_80240888(char* p);
extern "C" s32 fn_80248778(char* p);
extern "C" void fn_802870C8(char* p) {
    if (Player_GetField_0x454(p)) {
        *(JGeometry::TVec3f*)(p + 8) = *(JGeometry::TVec3f*)(p + 0x32c);
        if (*(u8*)(p + 0x455)) {
            *(s32*)(p + 0x3b4) = 0;
            *(u8*)(p + 0x455) = 0;
            *(u8*)(p + 0x11e9) = 0;
            if (*(u8*)(p + 0x1201) == 1) {
                *(u8*)(p + 0x1201) = 0;
            }
            return;
        }
        fn_8027F16C(p);
        *(u8*)(p + 0x1202) = 0;
        *(s32*)(p + 0xca8) = 0;
        return;
    }
    if (fn_802486A0(p) == 4) {
        if (*(s32*)(p + 0x123c) == 1) {
            if (fn_80240888(p) == fn_80248778(p)) {
            }
        }
    }
}

