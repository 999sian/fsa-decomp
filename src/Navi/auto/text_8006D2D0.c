#include "types.h"
#include "Navi/d_a_stamp.h"
#include "JSystem/ResTIMG.h"

extern "C" s16 fn_80015CA4(s16*);
extern "C" void fn_8011586C(Vec*, const Vec*, const Vec*);
extern "C" void fn_801158C0(Vec*, const Vec*, const Vec*);
static inline void stampWorldPos(NaviStamp* stamp, const Vec& offset) {
    Vec result;
    fn_8011586C(&result, &stamp->startPos, &offset);
    stamp->current.pos = result;
}

struct StateObj_8006D798;
typedef BOOL (StateObj_8006D798::*StateFunc_8006D798)(void*);
struct StateObj_8006D798 : NaviActor {
    u8 unk_244[8];
    NaviJ3DModel* models[2];
    NaviModelAnm anm[2];
    s8 step;
    StateFunc_8006D798 stateFunc;
};
extern StateFunc_8006D798 lbl_80280694;
#include "sdk/Dolphin/vec.h"
struct NaviScale : Vec {
    ~NaviScale() {}
    void set(f32 sx, f32 sy, f32 sz) {
        x = sx;
        y = sy;
        z = sz;
    }
};
extern "C" NaviScale fn_8008DA68(void);
extern "C" u8 lbl_802FF189;
extern "C" f32 lbl_803004B0;
extern "C" u8 lbl_802BB0FC[];
extern "C" void fn_80017FCC(void*);
extern "C" u8 g_naviStampDeleteTossed;
extern u32 g_naviRuleFlags;
extern NaviStampStateFunc lbl_802807E8; // daStamp_stateToss
extern char lbl_802807F4[];
extern u8 lbl_802C2E44[];
extern u8 g_mDoHIO_root[];
extern "C" s8 mDoHIO_createChild(void*, const char*, void*);
extern "C" Vec fn_8008D6F8(void);
extern "C" void fn_801C68C8(const Vec*, const Vec&, Vec*); // PSVECAdd
extern "C" void fn_8006E190(u8* p);
extern "C" BOOL fn_8006E244(NaviStamp* stamp, NaviStampStateFunc newFunc, void* arg);
// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x8006d2d0-0x8006f1b4 (29 functions). split_file divides it into the game's real files.

extern u8 lbl_802FC990;
extern void* lbl_8027F6DC[];
extern "C" void* fn_800638A4(void*, s32, void*, s32);
extern "C" NaviJ3DModel* fn_80011CF4(void*, u32, u32);
extern void* lbl_8027FB70[];
extern u8 lbl_802BF814[];
extern "C" void fn_800175B8(void*);
extern "C" int fn_800183AC(void*, void*, s32);
extern "C" int fn_80020EA4(void*, void*);
extern "C" void fn_80115D38(s16*, s16, int, int);
extern "C" void fn_8000C8A4(void*, s16, s16, s16);
extern void* lbl_80280910[];
extern "C" void fn_8015AB1C(void* ptr);
extern "C" int fn_8006D320(StateObj_8006D798*);
extern void* lbl_802473D8[];
extern "C" void fn_8006D2D0(void* p);
extern "C" void fn_8006D2D0(void* p) {
    f32* f = (f32*)p;
    *(void**)p = lbl_802473D8;
    f[1] = 0.0f;
    f[2] = 0.0f;
    f[3] = 0.0f;
    f[4] = 1.0f;
    f[5] = 1.0f;
    f[6] = 1.0f;
}

extern "C" int fn_8006D300(StateObj_8006D798* p) {
    return fn_8006D320(p);
}

extern char lbl_80280620[], lbl_802B7CA0[], lbl_802FC998, lbl_802FC99C;
extern f32 lbl_8030049C;
extern "C" int fn_8000DE00(void*, void*, void*, int, int, f32, int, int);
extern "C" void* JUTAssertion_getSDevice();
extern "C" void JUTAssertion_showAssert_f(void*, const char*, int, const char*, ...);
extern "C" void OSPanic(const char*, int, const char*, ...);
#pragma push
#pragma use_lmw_stmw off
#pragma opt_propagation off
extern "C" int fn_8006D320(StateObj_8006D798* obj) {
    StateObj_8006D798* p = obj;
    char* str = lbl_80280620;
    char* ctrl = lbl_802B7CA0 + 0x2200;
    u8* res = (u8*)fn_800638A4((char*)&lbl_802FC990, 4, ctrl, 0x40);
    if (!res) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), str + 0x18, 195, &lbl_802FC998, str + 48);
        OSPanic(str + 0x18, 195, &lbl_802FC99C);
    }
    p->models[0] = fn_80011CF4(res, 0, 0x11020203);
    if (!p->models[0]) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), str + 0x18, 198, &lbl_802FC998, str + 68);
        OSPanic(str + 0x18, 198, &lbl_802FC99C);
    }
    void* data = fn_800638A4((char*)&lbl_802FC990, 8, ctrl, 0x40);
    if (!data) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), str + 0x18, 202, &lbl_802FC998, str + 84);
        OSPanic(str + 0x18, 202, &lbl_802FC99C);
    }
    if (!fn_8000DE00(&p->anm[0], res + 0x58, data, 1, 2, lbl_8030049C, 0, -1))
        return 0;
    res = (u8*)fn_800638A4((char*)&lbl_802FC990, 5, ctrl, 0x40);
    if (!res) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), str + 0x18, 211, &lbl_802FC998, str + 48);
        OSPanic(str + 0x18, 211, &lbl_802FC99C);
    }
    p->models[1] = fn_80011CF4(res, 0, 0x11020203);
    if (!p->models[1]) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), str + 0x18, 214, &lbl_802FC998, str + 96);
        OSPanic(str + 0x18, 214, &lbl_802FC99C);
    }
    data = fn_800638A4((char*)&lbl_802FC990, 9, ctrl, 0x40);
    if (!data) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), str + 0x18, 218, &lbl_802FC998, str + 84);
        OSPanic(str + 0x18, 218, &lbl_802FC99C);
    }
    if (!fn_8000DE00(&p->anm[1], res + 0x58, data, 1, 2, lbl_8030049C, 0, -1))
        return 0;
    return 1;
}
#pragma pop
extern "C" void fn_80041268(void*, void*, s32);
extern "C" void mDoExt_btkAnm_entry(void*, void*, f32);
extern "C" void fn_8000EBB8(void*);
extern NaviStampStateFunc g_naviStampFlyFunc;
extern f32 lbl_803004A4;
extern "C" void cXyz_scale(f32*, void*, f32 = lbl_803004A4);
extern "C" void fn_801C61AC(void*, f32, f32, f32);
extern "C" void fn_8000C950(void*, s32, s32, s32);
extern "C" void fn_801C5D74(void*, void*);
extern "C" BOOL fn_801E10A0(void*);
extern "C" BOOL fn_801E1070(void*);
extern "C" void fn_801E10DC(void*, void*);
extern u8 g_mDoMtx_stack_now[];
extern f32 g_naviStampHIO[];
extern "C" BOOL fn_8006D5A8(char* p) {
    if (p[0x26c] == 0) {
        p[0x26c]++;
    }
    return TRUE;
}

extern "C" int fn_8006D5C4(u8* p) {
    int phase = fn_80020EA4(p + 0x244, &lbl_802FC990);
    if (phase == 4) {
        if ((*(u32*)(p + 0xf8) & 8) == 0) {
            if (p != nullptr) {
                fn_800175B8(p);
                *(void**)(p + 0x254) = lbl_8027F6DC;
                *(u32*)(p + 0x258) = 0;
                *(void**)(p + 0x254) = lbl_8027FB70;
                *(u32*)(p + 0x25c) = 0;
                *(void**)(p + 0x260) = lbl_8027F6DC;
                *(u32*)(p + 0x264) = 0;
                *(void**)(p + 0x260) = lbl_8027FB70;
                *(u32*)(p + 0x268) = 0;
            }
            *(u32*)(p + 0xf8) |= 8;
        }
        if ((u8)fn_800183AC(p, (void*)fn_8006D300, 0x5440)) {
            u8* model = *(u8**)(p + 0x24c);
            *(f32*)(model + 0x18) = *(f32*)(p + 0x144);
            *(f32*)(model + 0x1c) = *(f32*)(p + 0x148);
            *(f32*)(model + 0x20) = *(f32*)(p + 0x14c);
            model = *(u8**)(p + 0x250);
            *(f32*)(model + 0x18) = *(f32*)(p + 0x144);
            *(f32*)(model + 0x1c) = *(f32*)(p + 0x148);
            *(f32*)(model + 0x20) = *(f32*)(p + 0x14c);
            fn_801C61AC(g_mDoMtx_stack_now, *(f32*)(p + 0x128), *(f32*)(p + 0x12c), *(f32*)(p + 0x130));
            s16 rot[3];
            fn_80115D38(rot, *(s16*)(p + 0x13c), 0, 0);
            fn_8000C8A4(g_mDoMtx_stack_now, rot[0], rot[1], rot[2]);
            fn_801C5D74(g_mDoMtx_stack_now, *(u8**)(p + 0x24c) + 0x24);
            fn_801C5D74(g_mDoMtx_stack_now, *(u8**)(p + 0x250) + 0x24);
            *(f32*)(lbl_802BF814 + 0x1a4) = *(f32*)(p + 0x100);
            *(f32*)(lbl_802BF814 + 0x1a8) = *(f32*)(p + 0x104);
            *(f32*)(lbl_802BF814 + 0x1ac) = *(f32*)(p + 0x108);
            *(f32*)(lbl_802BF814 + 0x1b0) = *(f32*)(p + 0x144);
            *(f32*)(lbl_802BF814 + 0x1b4) = *(f32*)(p + 0x148);
            *(f32*)(lbl_802BF814 + 0x1b8) = *(f32*)(p + 0x14c);
            return 4;
        }
        return 5;
    }
    return phase;
}

extern u8 lbl_802FC990;
extern "C" void fn_800636F4(void*, void*, s32);
extern char lbl_802B7CA0[];
extern "C" int fn_8006D760(void)
{
    fn_800636F4(&lbl_802FC990, lbl_802B7CA0 + 0x2200, 0x40);
    return 1;
}

extern "C" void fn_8000D6F4(void*);
extern "C" void fn_8000C8A4(void*,s16,s16,s16);
extern "C" BOOL fn_8006D798(u8* p) {
    StateObj_8006D798* self = (StateObj_8006D798*)p;
    fn_8000D6F4(&self->anm[0]);
    fn_8000D6F4(&self->anm[1]);
    StateFunc_8006D798* stateFunc = &self->stateFunc;
    if (!*stateFunc) {
        StateFunc_8006D798 newFunc = lbl_80280694;
        if (*stateFunc != newFunc) {
            if (*stateFunc) {
                self->step = -1;
                (self->**stateFunc)(0);
            }
            *stateFunc = newFunc;
            self->step = 0;
            (self->**stateFunc)(0);
        }
    }
    (self->**stateFunc)(0);
    self->models[0]->baseScale = *(Vec*)(p + 0x144);
    self->models[1]->baseScale = *(Vec*)(p + 0x144);
    fn_801C61AC(g_mDoMtx_stack_now, self->current.pos.x, self->current.pos.y, self->current.pos.z);
    s16 angle[3];
    fn_80115D38(angle, self->shapeAngle[0], 0, 0);
    fn_8000C8A4(g_mDoMtx_stack_now, angle[0], angle[1], angle[2]);
    fn_801C5D74(g_mDoMtx_stack_now, self->models[0]->baseTRMtx);
    fn_801C5D74(g_mDoMtx_stack_now, self->models[1]->baseTRMtx);
    return TRUE;
}

extern "C" BOOL fn_8006D93C(u8* p) {
    fn_80041268(*(void**)(p + 0x24c), p + 0x180, 5);
    mDoExt_btkAnm_entry(p + 0x254, *(u8**)(*(u8**)(p + 0x24c) + 4) + 0x58, *(f32*)(*(u8**)(p + 0x258) + 0x10));
    fn_8000EBB8(*(void**)(p + 0x24c));
    mDoExt_btkAnm_entry(p + 0x260, *(u8**)(*(u8**)(p + 0x250) + 4) + 0x58, *(f32*)(*(u8**)(p + 0x264) + 0x10));
    fn_8000EBB8(*(void**)(p + 0x250));
    return TRUE;
}

extern "C" BOOL fn_8006D9C0(void);
extern "C" BOOL fn_8006D9C0(void)
{
    return TRUE;
}

extern "C" BOOL fn_8006DAD4(NaviStamp*);
extern "C" BOOL fn_8006D9C8(NaviStamp* stamp) {
    return fn_8006DAD4(stamp);
}

extern "C" void fn_800175B8(void*);
extern "C" int fn_800183AC(void*, void*, s32);
extern "C" int fn_8006DD20(void*);
extern void* lbl_8027F6DC[];
extern void* lbl_8027FCD0[];
extern void* lbl_8027FB48[];
#pragma push
#pragma dont_inline on
extern "C" int fn_8006D9E8(u8* p) {
    if ((*(u32*)(p + 0xf8) & 8) == 0) {
        if (p != nullptr) {
            fn_800175B8(p);
            *(void**)(p + 0x254) = lbl_8027F6DC;
            *(u32*)(p + 0x258) = 0;
            *(void**)(p + 0x254) = lbl_8027FCD0;
            *(u32*)(p + 0x25c) = 0;
            *(void**)(p + 0x260) = lbl_8027F6DC;
            *(u32*)(p + 0x264) = 0;
            *(void**)(p + 0x260) = lbl_8027FB48;
            *(u32*)(p + 0x268) = 0;
            *(u8*)(p + 0x295) = *(u32*)(p + 0xb0) >> 24;
            *(u8*)(p + 0x296) = *(u32*)(p + 0xb0) >> 16;
            *(u8*)(p + 0x298) = (*(u32*)(p + 0xb0) >> 12) & 0xf;
            *(u8*)(p + 0x294) = (*(u32*)(p + 0xb0) >> 8) & 0xf;
            *(u8*)(p + 0x297) = *(u32*)(p + 0xb0);
        }
        *(u32*)(p + 0xf8) |= 8;
    }
    if ((u8)fn_800183AC(p, (void*)fn_8006D9C8, 0x15a0)) {
        return fn_8006DD20(p);
    }
    return 5;
}

extern char lbl_80280770[];
extern u8 lbl_802BB0FC[];
extern char lbl_802FC9B8;
extern void* lbl_802FEC60;
extern u8 lbl_802FEE42;
extern "C" void* fn_800638A4(void*, s32, void*, s32);
extern "C" NaviJ3DModel* fn_80011CF4(void*, u32, u32);
extern "C" int fn_801E41AC(char*, const char*, ...);
extern "C" void* fn_8015FDA8(const char*, void*);
extern "C" BOOL fn_8006DAD4(NaviStamp* stamp) {
    char name[100];
    char* strings = lbl_80280770;
    void* data = fn_800638A4(&lbl_802FC9B8, 0x1d, lbl_802B7CA0 + 0x2200, 0x40);
    stamp->model = fn_80011CF4(data, 0, 0x11000022);
    if (!stamp->model) {
        return FALSE;
    }
    if ((s8)stamp->color < 4) {
        if ((s8)stamp->stampNo & 0x80) {
            int number = *(s32*)(lbl_802BB0FC + 0x3f0) + 1;
            if (number < 100) {
                fn_801E41AC(name, strings + 0x18, number);
            } else {
                fn_801E41AC(name, strings + 0x28);
            }
        } else if ((s8)stamp->stampNo < 100) {
            fn_801E41AC(name, strings + 0x18, (s8)stamp->stampNo);
        } else {
            fn_801E41AC(name, strings + 0x28);
        }
    } else if ((s8)stamp->stampNo < 100) {
        fn_801E41AC(name, strings + 0x38);
    } else {
        fn_801E41AC(name, strings + 0x50);
    }
    stamp->stampTexture = fn_8015FDA8(name, lbl_802FEC60);
    if (!stamp->stampTexture) {
        return FALSE;
    }
    stamp->stamperTexture = fn_8015FDA8(strings + 0x6c, lbl_802FEC60);
    if (!stamp->stamperTexture) {
        return FALSE;
    }
    stamp->unk_0x290 = 0;
    if (*(s8*)&stamp->stampNo & 0x80) {
        if (lbl_802FEE42 == lbl_802BB0FC[0x2df + (*(s32*)(lbl_802BB0FC + 0x3f0) % 10) * 12]) {
            stamp->unk_0x290 = 1;
        }
    } else if (stamp->unk_0x298 && lbl_802FEE42 == lbl_802BB0FC[0x2df + ((*(s8*)&stamp->stampNo - 1) % 10) * 12]) {
        stamp->unk_0x290 = 1;
    }
    return TRUE;
}

#pragma pop

extern "C" int fn_8006DD20(void* p) {
    ((NaviStamp*)p)->unk_0x29a = 0;
    NaviStamp* stamp = (NaviStamp*)p;
    stamp->unk_0x29c = 0;
    Vec baseScale = fn_8008DA68();
    NaviStampHIO* hio = (NaviStampHIO*)g_naviStampHIO;
    ((NaviScale*)&stamp->scale)->set(hio->unk_0x68 * baseScale.x, hio->unk_0x68 * baseScale.y, baseScale.z);
    ((NaviScale*)&stamp->modelScale)->set(hio->unk_0x18.x * baseScale.x, hio->unk_0x18.y * baseScale.y, hio->unk_0x18.z * baseScale.z);
    hio->unk_0x0c.x = stamp->current.pos.x;
    hio->unk_0x0c.y = stamp->current.pos.y;
    hio->unk_0x0c.z = stamp->current.pos.z;
    if (stamp->type == 1) {
        ((NaviScale*)&stamp->modelScale)->set(0.29f * baseScale.x, 0.29f * baseScale.y, 0.29f * baseScale.z);
        stamp->unk_0x29b = 0;
        g_naviStampDeleteTossed = 0;
        fn_8006E244(stamp, lbl_802807E8, 0);
    } else {
        stamp->startPos.x = stamp->current.pos.x;
        stamp->startPos.y = stamp->current.pos.y;
        stamp->startPos.z = stamp->current.pos.z;
        fn_801C68C8(&stamp->current.pos, fn_8008D6F8(), &stamp->current.pos);
    }
    fn_8006E190((u8*)stamp);
    u8* params = lbl_802C2E44;
    if ((s8)params[4] < 0) {
        params[4] = mDoHIO_createChild(g_mDoHIO_root + 4, lbl_802807F4, params);
    }
    *(s32*)(lbl_802C2E44 + 8) += 1;
    return NAVI_PHASE_COMPLETE;
}

extern u8 lbl_801F9B08[][4];
#pragma push
#pragma use_lmw_stmw off
extern "C" int fn_8006DEC4(NaviStamp* stamp) {
    u16 i;
    u8 *color, *alpha, *blue, *green;
    ResTIMG* src = (ResTIMG*)stamp->stampTexture;
    ResTIMG** textures = *(ResTIMG***)((u8*)stamp->model->modelData + 0x6c);
    {
        textures[1][0] = *src;
        textures[1][0].mImageDataOffset = (u32)src + textures[1][0].mImageDataOffset - (u32)&textures[1][0];
        textures[1][0].mPaletteOffset = (u32)src + textures[1][0].mPaletteOffset - (u32)&textures[1][0];
    }
    {
        src = (ResTIMG*)stamp->stamperTexture;
        textures[1][1] = *src;
        textures[1][1].mImageDataOffset = (u32)src + textures[1][1].mImageDataOffset - (u32)&textures[1][1];
        textures[1][1].mPaletteOffset = (u32)src + textures[1][1].mPaletteOffset - (u32)&textures[1][1];
    }
    int index;
    if ((s8)stamp->color < 4 && stamp->unk_0x29c)
        index = (s8)stamp->color;
    else if (stamp->unk_0x290)
        index = 5;
    else
        index = 4;
    color = lbl_801F9B08[index];
    green = color + 1;
    blue = color + 2;
    alpha = color + 3;
    for (i = 0; i < 2; i++) {
        u8** materials = *(u8***)((u8*)stamp->model->modelData + 0x60);
        void* tev = *(void**)(materials[i] + 0x2c);
        typedef s16* (*GetColor)(void*, int);
        s16* dst = (*(GetColor**)tev)[26](tev, 0);
        s16 r = *color;
        s16 g = *green;
        dst[0] = r;
        s16 b = *blue;
        dst[1] = g;
        s16 a = *alpha;
        dst[2] = b;
        dst[3] = a;
    }
    fn_8000EBB8(stamp->model);
    return 1;
}
#pragma pop

extern "C" void fn_8006E190(u8* p) {
    f32 v[3];
    cXyz_scale(v, p + 0x278);
    u8* q = *(u8**)(p + 0x250);
    *(f32*)(q + 0x18) = v[0];
    *(f32*)(q + 0x1c) = v[1];
    *(f32*)(q + 0x20) = v[2];
    fn_801C61AC(g_mDoMtx_stack_now, *(f32*)(p + 0x128), *(f32*)(p + 0x12c), *(f32*)(p + 0x130) + g_naviStampHIO[0x6c / 4]);
    fn_8000C950(g_mDoMtx_stack_now, *(s16*)(p + 0x13c), *(s16*)(p + 0x13e), *(s16*)(p + 0x140));
    fn_801C5D74(g_mDoMtx_stack_now, *(u8**)(p + 0x250) + 0x24);
}

extern "C" BOOL fn_8006E244(NaviStamp* stamp, NaviStampStateFunc newFunc, void* arg) {
    if (stamp->stateFunc) {
        if (stamp->stateFunc) {
            stamp->step = NAVI_STAMP_STEP_LEAVE;
            (stamp->*stamp->stateFunc)(arg);
        }
        stamp->stateFunc = newFunc;
        stamp->step = NAVI_STAMP_STEP_ENTER;
        (stamp->*stamp->stateFunc)(arg);
    }
    return TRUE;
}

extern "C" void fn_8002F358(u32, int);
extern u32 lbl_801F9B20[];
extern u32 lbl_801F9B34[][5];
extern NaviStampStateFunc lbl_8028081C;
extern "C" BOOL daStamp_stateFly(NaviStamp* stamp) {
    if (stamp->step == NAVI_STAMP_STEP_ENTER) {
        stamp->step++;
        stamp->timer = 10;
        stamp->spinSpeed = stamp->unk_0x296 + 5;
        *((s16*)stamp->unk_0x2b0) = 16;
        Vec delta, tmp;
        fn_801158C0(&tmp, (Vec*)((u8*)stamp + 0x2bc), &stamp->startPos);
        *(NaviScale*)&delta = *(NaviScale*)&tmp;
        stamp->speed.x = delta.x / stamp->timer;
        stamp->speed.y = delta.y / stamp->timer;
        if (stamp->unk_0x298)
            fn_8002F358(lbl_801F9B20[stamp->unk_0x298-1], 0);
    } else if (stamp->step != NAVI_STAMP_STEP_LEAVE) {
        if (lbl_802FF189) {
            fn_80017FCC(stamp);
        } else {
            if (stamp->step == 1) {
                if (!fn_80015CA4((s16*)stamp->unk_0x2b0)) {
                    *((s16*)stamp->unk_0x2b0) = 16;
                    stamp->step++;
                    if (stamp->unk_0x298)
                        fn_8002F358(lbl_801F9B34[stamp->unk_0x290][stamp->unk_0x298-1], 0);
                }
            } else if (stamp->step == 2) {
                fn_80015CA4((s16*)stamp->unk_0x2b0);
                stamp->shapeAngle[1] += 0x1000;
                if (stamp->shapeAngle[1] < 0) {
                    stamp->shapeAngle[1] = -0x8000;
                    stamp->unk_0x29c = 1;
                    stamp->step++;
                }
            } else if (stamp->step == 3) {
                if (!fn_80015CA4((s16*)stamp->unk_0x2b0)) stamp->step++;
            } else if (fn_80015CA4(&stamp->timer)) {
                stamp->startPos.x += stamp->speed.x;
                stamp->startPos.y += stamp->speed.y;
            } else {
                stamp->startPos = *(Vec*)((u8*)stamp + 0x2bc);
                if (!fn_80015CA4(&stamp->spinSpeed)) {
                    NaviStampStateFunc next = lbl_8028081C;
                    if (stamp->stateFunc != next) {
                        if (stamp->stateFunc) {
                            stamp->step = NAVI_STAMP_STEP_LEAVE;
                            (stamp->*stamp->stateFunc)(0);
                        }
                        stamp->stateFunc = next;
                        stamp->step = NAVI_STAMP_STEP_ENTER;
                        (stamp->*stamp->stateFunc)(0);
                    }
                }
            }
            stampWorldPos(stamp, fn_8008D6F8());
        }
    }
    return TRUE;
}

extern void* g_dPa_control;
extern "C" void* dPa_control_set(void*, s32, s32, void*, void*, void*, s32, s32, s32, s32, s32);
extern f32 lbl_803004B4;
extern f32 lbl_803004B8;
extern f32 lbl_803004BC;
extern "C" s16 fn_80015CA4(s16*);
extern "C" f32 fn_80116314(f32*, f32, f32, f32, f32);
extern "C" s32 fn_80021994(void*);
extern Vec lbl_801F9AD8[];
extern "C" void fn_8011586C(Vec*, const Vec*, const Vec*);
extern "C" void fn_801158C0(Vec*, const Vec*, const Vec*);
extern "C" void fn_80115A74(Vec*, Vec*);
extern "C" BOOL fn_8006E604(NaviStamp* stamp) {
    if (stamp->step == NAVI_STAMP_STEP_ENTER) {
        stamp->step++;
        stamp->timer = 120;
        stamp->spinSpeed = ((NaviStampHIO*)g_naviStampHIO)->unk_0x7a;
        ((NaviScale*)&stamp->speed)->set(0.0f, 10.0f, 0.0f);
        stamp->emitter = g_dPa_control
            ? dPa_control_set(g_dPa_control, 1, 0x9d, &stamp->current.pos, 0, 0, 0xff, 0, 0, 0, 0)
            : NULL;
    } else if (stamp->step == NAVI_STAMP_STEP_LEAVE) {
        u8* emitter = (u8*)stamp->emitter;
        if (emitter != NULL) {
            *(u32*)(emitter + 0xf4) |= 1;
            *(s32*)(emitter + 0x24) = 1;
            stamp->emitter = NULL;
        }
    } else if (lbl_802FF189 != 0) {
        fn_80017FCC(stamp);
    } else {
        if (fn_80015CA4(&stamp->spinSpeed) == 0) {
            stamp->unk_0x29b = 0;
        }
        stamp->shapeAngle[0] += ((NaviStampHIO*)g_naviStampHIO)->unk_0x24;
        stamp->shapeAngle[1] += ((NaviStampHIO*)g_naviStampHIO)->unk_0x26;
        stamp->shapeAngle[2] += ((NaviStampHIO*)g_naviStampHIO)->unk_0x28;
        fn_801C68C8(&stamp->current.pos, stamp->speed, &stamp->current.pos);
        u8* emitter = (u8*)stamp->emitter;
        if (emitter != NULL) {
            f32 y = stamp->current.pos.y;
            f32 z = stamp->current.pos.z;
            f32 x = stamp->current.pos.x;
            *(f32*)(emitter + 0xa4) = x;
            *(f32*)(emitter + 0xa8) = y;
            *(f32*)(emitter + 0xac) = z;
        }
        if (stamp->step == 1) {
            if (!fn_80116314(&stamp->speed.y, 0.0f, 0.5f, 0.5f, 0.001f)) {
                s8 color = stamp->color;
                Vec* camPos = (Vec*)(*(u8**)(lbl_802B7CA0 + 0x13e4) + 0xd8);
                s32 idx = (color < 4) ? color : fn_80021994(lbl_802BB0FC);
                if (idx < 0 || idx >= 4) {
                    idx = 0;
                }
                Vec dir;
                Vec tmp1, tmp2, tmp3, tmp4;
                fn_8011586C(&tmp1, camPos, &lbl_801F9AD8[idx]);
                dir = tmp1;
                fn_801158C0(&tmp2, &dir, &stamp->current.pos);
                dir = tmp2;
                fn_80115A74(&tmp3, &dir);
                cXyz_scale(&tmp4.x, &dir, ((NaviStampHIO*)g_naviStampHIO)->unk_0x5c);
                stamp->speed.x = tmp4.x;
                stamp->speed.y = tmp4.y;
                stamp->speed.z = tmp4.z;
                stamp->timer = 120;
                stamp->startHeight = ((NaviStampHIO*)g_naviStampHIO)->unk_0x60;
                stamp->step++;
            }
        } else if (fn_80015CA4(&stamp->timer) == 0) {
            fn_80017FCC(stamp);
        }
    }
    return TRUE;
}

#pragma push
#pragma fp_contract off
/**
 * State function: the stamp is tossed up, towards the viewer (z), and falls back while it spins around. It's drawn
 * larger the higher it is. When it's back where it started, it sets NAVI_RULE_FLAG_STAMP_LANDED and deletes itself.
 */
extern "C" BOOL daStamp_stateToss(NaviStamp* stamp) {
    f32& height = stamp->current.pos.z;
    f32& speed = stamp->speedF;
    f32& gravity = stamp->gravity;
    f32& startHeight = stamp->startHeight;
    f32& scaleOffset = stamp->scaleOffset;
    if (stamp->step == NAVI_STAMP_STEP_ENTER) {
        stamp->step++;
        stamp->timer = 60;
        stamp->spinSpeed = ((NaviStampHIO*)&g_naviStampHIO)->jumpTurnSpeed;
        startHeight = height;
        scaleOffset = 0.0f;
        speed = ((NaviStampHIO*)&g_naviStampHIO)->jumpSpeed;
        gravity = ((NaviStampHIO*)&g_naviStampHIO)->jumpGravity;
        g_naviRuleFlags &= ~NAVI_RULE_FLAG_STAMP_LANDED;
    } else if (stamp->step != NAVI_STAMP_STEP_LEAVE) {
        if (g_naviStampDeleteTossed) {
            fn_80017FCC(stamp); // fopAcM_delete
        } else {
            scaleOffset += 0.0075f * speed;
            if (scaleOffset < 0.0f) scaleOffset = 0.0f;
            Vec baseScale = fn_8008DA68();
            ((NaviScale*)&stamp->modelScale)->set(0.29f * baseScale.x + scaleOffset, 0.29f * baseScale.y + scaleOffset, 0.29f * baseScale.z);
            stamp->shapeAngle[1] += stamp->spinSpeed;
            height += speed;
            speed -= gravity;
            if (height < startHeight) {
                g_naviRuleFlags |= NAVI_RULE_FLAG_STAMP_LANDED;
                fn_80017FCC(stamp); // fopAcM_delete
            }
        }
    }
    return TRUE;
}
#pragma pop

extern "C" int fn_8006D9E8(u8* p);
extern "C" void fn_8006EA60(u8* p) {
    fn_8006D9E8(p);
}

extern u8 lbl_802C2E44[];
extern u8 g_mDoHIO_root[];
extern "C" void mDoHIO_deleteChild(void* p);
extern "C" s32 fn_8006EA80(u8* p) {
    s8 b = (s8)lbl_802C2E44[4];
    if (b >= 0) {
        if (--*(s32*)&lbl_802C2E44[8] == 0) {
            mDoHIO_deleteChild(g_mDoHIO_root + 4);
            *(s8*)&lbl_802C2E44[4] = -1;
        }
    }
    u8* q = *(u8**)(p + 0x26c);
    if (q != NULL) {
        *(u32*)(q + 0xf4) |= 1;
        *(s32*)(q + 0x24) = 1;
        *(u8**)(p + 0x26c) = NULL;
    }
    return 1;
}

// Runs the stamp actor for one frame: calls its state function, after switching to the flying state if it has none
// yet, then gives the model the actor's scale, position and rotation.
extern "C" BOOL daStamp_execute(u8* p) {
    NaviStamp* stamp = (NaviStamp*)p;
    NaviStampStateFunc* stateFunc = &stamp->stateFunc;
    if (!*stateFunc) {
        NaviStampStateFunc newFunc = g_naviStampFlyFunc;
        if (*stateFunc != newFunc) {
            if (*stateFunc) {
                stamp->step = NAVI_STAMP_STEP_LEAVE;
                (stamp->**stateFunc)(0);
            }
            *stateFunc = newFunc;
            stamp->step = NAVI_STAMP_STEP_ENTER;
            (stamp->**stateFunc)(0);
        }
    }
    (stamp->**stateFunc)(0);
    NaviScale scaled;
    cXyz_scale(&scaled.x, &stamp->modelScale, lbl_803004A4);
    NaviScale scale;
    scale.x = scaled.x;
    scale.y = scaled.y;
    scale.z = scaled.z;
    stamp->model->baseScale = scale;
    fn_801C61AC(g_mDoMtx_stack_now, stamp->current.pos.x, stamp->current.pos.y, stamp->current.pos.z + ((NaviStampHIO*)g_naviStampHIO)->modelOffsetZ);
    fn_8000C950(g_mDoMtx_stack_now, stamp->shapeAngle[0], stamp->shapeAngle[1], stamp->shapeAngle[2]);
    fn_801C5D74(g_mDoMtx_stack_now, stamp->model->baseTRMtx);
    return TRUE;
}

extern "C" int fn_8006DEC4(NaviStamp*);
extern "C" int fn_8006EC94(NaviStamp* stamp) {
    return fn_8006DEC4(stamp);
}

extern "C" BOOL fn_8006ECB4(void);
extern "C" BOOL fn_8006ECB4(void)
{
    return TRUE;
}

#include "sdk/Dolphin/vec.h"

struct QueuePosition : Vec {
    ~QueuePosition() {}
};

struct QueueEntry {
    Vec start;
    Vec end;
    u32 key;
    u8 kind;
    u8 active;
};

extern "C" u8 lbl_802C2E50[];
extern "C" u8 g_naviStampDeleteTossed;
extern "C" u8 lbl_802FF189;
extern "C" u8 lbl_802FF18A;
extern "C" u8 lbl_802FF18B;
extern "C" f32 lbl_803004B0;
extern "C" void fn_8006ECBC(void) {
    int i;
    g_naviStampDeleteTossed = 0;
    lbl_802FF189 = 0;
    lbl_802FF18A = 0;
    lbl_802FF18B = 0;
    for (i = 0; i < 256; i++) {
        *(u8*)(lbl_802C2E50 + i * 0x20 + 0x1d) = 0;
        *(s32*)(lbl_802C2E50 + i * 0x20 + 0x18) = 0;
        *(f32*)(lbl_802C2E50 + i * 0x20 + 0x0) = lbl_803004B0;
        *(f32*)(lbl_802C2E50 + i * 0x20 + 0x4) = lbl_803004B0;
        *(f32*)(lbl_802C2E50 + i * 0x20 + 0x8) = lbl_803004B0;
    }
}

extern "C" void fn_8008D72C(f32*, s32);
extern "C" void fn_8006ED94(s32 a, s32 from, s32 c, s32 d, s32 to, u8 kind, QueuePosition* start) {
    QueuePosition pos;
    lbl_802FF189 = 0;
    u32 key = ((d & 255) << 16) | ((c & 15) << 12) | ((a & 15) << 8) | (from & 255);
    if (start) {
        pos = *start;
    } else {
        QueuePosition tmp;
        fn_8008D72C(&tmp.x, from);
        pos = tmp;
    }
    ((QueueEntry*)lbl_802C2E50)[lbl_802FF18B].key = key;
    ((QueueEntry*)lbl_802C2E50)[lbl_802FF18B].start.x = pos.x;
    ((QueueEntry*)lbl_802C2E50)[lbl_802FF18B].start.y = pos.y;
    ((QueueEntry*)lbl_802C2E50)[lbl_802FF18B].start.z = pos.z;
    QueuePosition end;
    fn_8008D72C(&end.x, to);
    pos = end;
    s32 index = lbl_802FF18B;
    ((QueueEntry*)lbl_802C2E50)[index].end = pos;
    ((QueueEntry*)lbl_802C2E50)[index].kind = kind;
    ((QueueEntry*)lbl_802C2E50)[index].active = 1;
    lbl_802FF18B = index + 1;
}

extern "C" NaviActor* fn_800181AC(s32, u32, void*, s16*, s32, s32, s32, s32);
extern NaviStampStateFunc lbl_80280804;
extern "C" void fn_8006EEB8() {
    NaviStampStateFunc* stateFunc;
    s16 angle[3];
    fn_80115D38(angle, 0, 0, 0);
    NaviStampRequest* queue = (NaviStampRequest*)lbl_802C2E50;
    u8* pending = lbl_802C2E50 + 0x1d;
    if (pending[(u32)lbl_802FF18A << 5]) {
        Vec pos;
        NaviStampRequest* req = &queue[lbl_802FF18A];
        pos.x = req->startPos.x;
        pos.y = req->startPos.y;
        pos.z = req->startPos.z;
        if (req->turned)
            angle[1] = -0x8000;
        NaviStamp* stamp = (NaviStamp*)fn_800181AC(0x10, ((NaviStampRequest*)lbl_802C2E50)[lbl_802FF18A].parameters, &pos, angle, 0, -1, 0, 0);
        if (stamp) {
            Vec* target = (Vec*)((u8*)stamp + 0x2bc);
            Vec* src = &((NaviStampRequest*)lbl_802C2E50)[lbl_802FF18A].targetPos;
            ((NaviScale*)target)->set(src->x, src->y, src->z);
            stateFunc = &stamp->stateFunc;
            NaviStampStateFunc newFunc = lbl_80280804;
            if (*stateFunc != newFunc) {
                if (*stateFunc) {
                    stamp->step = NAVI_STAMP_STEP_LEAVE;
                    (stamp->**stateFunc)(0);
                }
                *stateFunc = newFunc;
                stamp->step = NAVI_STAMP_STEP_ENTER;
                (stamp->**stateFunc)(0);
            }
            NaviScale scaled;
            cXyz_scale(&scaled.x, &stamp->modelScale, lbl_803004A4);
            NaviScale scale;
            scale.x = scaled.x;
            scale.y = scaled.y;
            scale.z = scaled.z;
            stamp->model->baseScale = scale;
            fn_801C61AC(g_mDoMtx_stack_now, stamp->current.pos.x, stamp->current.pos.y, stamp->current.pos.z + ((NaviStampHIO*)g_naviStampHIO)->modelOffsetZ);
            fn_8000C950(g_mDoMtx_stack_now, stamp->shapeAngle[0], stamp->shapeAngle[1], stamp->shapeAngle[2]);
            fn_801C5D74(g_mDoMtx_stack_now, stamp->model->baseTRMtx);
        }
        pending[lbl_802FF18A * sizeof(NaviStampRequest)] = 0;
        ++lbl_802FF18A;
    }
}

extern "C" u8 lbl_802BB0FC[];
extern "C" void fn_8008D938(void* p);
extern "C" NaviActor* fn_800181AC(s32 a, u32 b, void* c, s16* d, s32 e, s32 f, s32 g, s32 h);
extern "C" void fn_8006F0F4(void) {
    f32 b[3];
    f32 a[3];
    if (*(s32*)(lbl_802BB0FC + 0x44) == 0xc) {
        fn_8008D938(a);
        b[0] = a[0];
        b[1] = a[1];
        b[2] = a[2];
        fn_800181AC(0x10, 0x1000080, b, 0, 0, -1, 0, 0);
    }
}

extern "C" void* fn_8006F16C(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80280910;
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}
