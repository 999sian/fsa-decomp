#include "Navi/m_Do_hostIO.h"
#include "dolphin/card.h"
#include "Navi/f_ap_game.h"
// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x80016928-0x8001757c (13 functions). split_file divides it into the game's real files.

extern void* fapGm_HIO_c_vtable[];
extern "C" void fn_8015AB1C(void* ptr);
extern char lbl_80205058[];
extern char g_fapGmHIO[];
extern "C" void fn_8001A53C(void);
extern "C" void fn_80019A24(void);
extern "C" void fn_8001978C(void);
extern "C" void fn_8001D288(s32, void (*)(void));
extern "C" void fn_801149B0(s32);
extern "C" void fn_8001D434(void);
extern "C" void fn_8001A59C(void);
extern "C" void fn_80019AE0(void);
extern "C" void fn_80019790(void);
extern "C" void fn_8001AB40(void);
extern "C" void fn_8001A4AC(s32, s32, s32, s32);
extern "C" void fn_801D7F2C(u8 param_1, u32 param_2, void* param_3);
extern u8 lbl_802AE880[];


extern "C" void* memcpy(void* dst, const void* src, unsigned long n);
extern "C" s64 OSGetTime(void);
extern "C" void fn_801E4250(void*, s32, void*, ...);
extern "C" void fn_801C20AC(s64, u32*);
extern u8 lbl_80204FF0[];
extern void* lbl_802FECC4;
extern "C" void fn_80016D58(void* param_1)
{
    u8* self = (u8*)param_1;
    u8* base = lbl_80204FF0;
    u32 buf[8];
    u8* r30;
    u8* r31;

    fn_801E4250(self + 0x1c00, 0x20, base);
    fn_801C20AC(OSGetTime(), buf);
    fn_801E4250(self + 0x1c20, 0x20, base + 0x1c, buf[4] + 1, buf[3]);
    r30 = (u8*)((void* (*)(void*, void*))(*(void**)((u8*)*(void**)lbl_802FECC4 + 0x14)))(lbl_802FECC4, base + 0x3c);
    r31 = (u8*)((void* (*)(void*, void*))(*(void**)((u8*)*(void**)lbl_802FECC4 + 0x14)))(lbl_802FECC4, base + 0x54);
    memcpy(self, r30 + *(u32*)(r30 + 0x1c), (u32)*(u16*)(r30 + 0xa) * 2 + 0xc00);
    memcpy(self + 0xe00, r31 + *(u32*)(r31 + 0x1c), (u32)*(u16*)(r31 + 0xa) * 2 + 0x400);
}

extern "C" void fn_801D81B4(u8, u32, CARDStat*);
extern "C" void fn_80016E48(CARDFileInfo* file)
{
    CARDStat stat;
    fn_801D7F2C(lbl_802AE880[0x1fa4], file->fileNo, &stat);
    CARDSetIconAddress(&stat, 0);
    CARDSetCommentAddress(&stat, 0x1c00);
    CARDSetBannerFormat(&stat, CARD_STAT_BANNER_C8);
    CARDSetBannerFormat(&stat, CARD_STAT_BANNER_C8);
    CARDSetIconAnim(&stat, CARD_STAT_ANIM_LOOP);
    CARDSetIconFormat(&stat, 0, CARD_STAT_ICON_C8);
    for (int j = 1; j < CARD_ICON_MAX; j++) {
        CARDSetIconFormat(&stat, j, CARD_STAT_ICON_NONE);
    }
    CARDSetIconSpeed(&stat, 0, CARD_STAT_SPEED_SLOW);
    for (int i = 1; i < CARD_ICON_MAX; i++) {
        CARDSetIconSpeed(&stat, i, CARD_STAT_SPEED_END);
    }
    fn_801D81B4(lbl_802AE880[0x1fa4], file->fileNo, &stat);
}

extern "C" int fn_80016FA0(u8* param_1)
{
    u8 buf[0x78];
    u16 a;
    u16 b;

    fn_801D7F2C(lbl_802AE880[0x1fa4], *(u32*)(param_1 + 4), buf);
    if (*(u32*)(buf + 0x30) == 0 && *(u32*)(buf + 0x38) == 0x1c00 && (buf[0x2e] & 3) == 1 && !(buf[0x2e] & 4)) {
        a = *(u16*)(buf + 0x34);
        if ((a & 3) == 1 && ((a >> 2) & 3) == 0 && ((a >> 4) & 3) == 0 && ((a >> 6) & 3) == 0 && ((a >> 8) & 3) == 0 && ((a >> 10) & 3) == 0 && ((a >> 12) & 3) == 0 && ((a >> 14) & 3) == 0) {
            b = *(u16*)(buf + 0x36);
            if ((b & 3) == 3 && ((b >> 2) & 3) == 0 && ((b >> 4) & 3) == 0 && ((b >> 6) & 3) == 0 && ((b >> 8) & 3) == 0 && ((b >> 10) & 3) == 0 && ((b >> 12) & 3) == 0 && ((b >> 14) & 3) == 0) {
                return 1;
            }
        }
    }
    return 0;
}

extern "C" u32 fn_800170A0(u16* p, u32 n)
{
    u32 sum = 0;
    u32 nsum = 0;
    s32 i;

    n >>= 1;
    if (n > 0) {
        i = n >> 3;
        if (i != 0) {
            do {
                sum += p[0];
                nsum = (u16)(nsum + ~p[0]);
                sum += p[1];
                nsum = (u16)(nsum + ~p[1]);
                sum += p[2];
                nsum = (u16)(nsum + ~p[2]);
                sum += p[3];
                nsum = (u16)(nsum + ~p[3]);
                sum += p[4];
                nsum = (u16)(nsum + ~p[4]);
                sum += p[5];
                nsum = (u16)(nsum + ~p[5]);
                sum += p[6];
                nsum = (u16)(nsum + ~p[6]);
                sum += p[7];
                nsum = (u16)(nsum + ~p[7]);
                p += 8;
            } while (--i != 0);
        }
        i = n & 7;
        if (i != 0) {
            do {
                sum += p[0];
                nsum = (u16)(nsum + ~p[0]);
                p++;
            } while (--i != 0);
        }
    }
    return (sum << 16) | nsum;
}

extern "C" u32 fn_8001719C(u8* param_1)
{
    u8* p = param_1;
    u32 nsum = 0;
    u32 sum = 0;
    s32 i;
    u8 b;

    for (i = 0x164; i != 0; i--) {
        b = p[0];
        sum += b;
        nsum += ~b;
        b = p[1];
        sum += b;
        nsum += ~b;
        b = p[2];
        sum += b;
        nsum += ~b;
        b = p[3];
        sum += b;
        nsum += ~b;
        b = p[4];
        sum += b;
        nsum += ~b;
        b = p[5];
        sum += b;
        nsum += ~b;
        b = p[6];
        sum += b;
        nsum += ~b;
        p += 7;
    }
    return ((nsum ^ *(u32*)(param_1 + 0x9c0)) | (sum ^ *(u32*)(param_1 + 0x9bc))) == 0;
}

extern "C" void fn_80017248(u8* base, u8 idx)
{
    u8* q = base + idx * 0x9c4 + 0x258;
    u8* p = q;
    u32 nsum = 0;
    u32 sum = 0;
    s32 i;
    u8 b;

    for (i = 0x164; i != 0; i--) {
        b = p[0];
        sum += b;
        nsum += ~b;
        b = p[1];
        sum += b;
        nsum += ~b;
        b = p[2];
        sum += b;
        nsum += ~b;
        b = p[3];
        sum += b;
        nsum += ~b;
        b = p[4];
        sum += b;
        nsum += ~b;
        b = p[5];
        sum += b;
        nsum += ~b;
        b = p[6];
        sum += b;
        nsum += ~b;
        p += 7;
    }
    *(u32*)(q + 0x9c0) = nsum;
    *(u32*)(q + 0x9bc) = sum;
}

extern s8 mDoMain_developmentMode;
extern f32 lbl_802FFBC0;
extern f32 lbl_802FFBC4;
extern f32 lbl_802FFBC8;
// fapGm_HIO_c's constructor: sets the game system's debug settings to their defaults.
extern "C" void* fapGm_HIO_c_ct(void* p)
{
    fapGm_HIO_c* self = (fapGm_HIO_c*)p;
    self->vtable = fapGm_HIO_c_vtable;
    *(u32*)&self->unk_0x20 = -1;
    *(u32*)&self->unk_0x3C = -1;
    *(u32*)&self->unk_0x40 = -1;
    *(u32*)&self->unk_0x44 = -1;
    *(u32*)&self->unk_0x48 = -1;
    self->unk_0x05 = 1;
    if (mDoMain_developmentMode) {
        self->unk_0x06 = 0;
        self->unk_0x07 = 1;
    } else {
        self->unk_0x06 = 0;
        self->unk_0x07 = 0;
    }
    self->unk_0x09 = 1;
    self->unk_0x0A = 1;
    self->unk_0x0B = 1;
    self->unk_0x0C = 1.0f;
    self->unk_0x10 = 0;
    self->unk_0x11 = 0;
    self->vFilter[0] = 8;
    self->vFilter[1] = 8;
    self->vFilter[2] = 10;
    self->vFilter[3] = 12;
    self->vFilter[4] = 10;
    self->vFilter[5] = 8;
    self->vFilter[6] = 8;
    self->unk_0x19 = -1;
    self->unk_0x1A = 0;
    self->unk_0x1B = 1;
    self->unk_0x1C = 0;
    self->width = 608;
    self->height = 448;
    self->unk_0x30 = 0;
    self->unk_0x20.r = 255;
    self->unk_0x20.g = 255;
    self->unk_0x20.b = 255;
    self->unk_0x20.a = 255;
    self->unk_0x24 = 0.9f;
    self->unk_0x28 = 0.6f;
    self->unk_0x3C.r = 255;
    self->unk_0x3C.g = 150;
    self->unk_0x3C.b = 0;
    self->unk_0x3C.a = 255;
    self->unk_0x40.r = 255;
    self->unk_0x40.g = 120;
    self->unk_0x40.b = 0;
    self->unk_0x40.a = 255;
    self->unk_0x44.r = 0;
    self->unk_0x44.g = 0;
    self->unk_0x44.b = 0;
    self->unk_0x44.a = 255;
    self->unk_0x48.r = 0;
    self->unk_0x48.g = 0;
    self->unk_0x48.b = 0;
    self->unk_0x48.a = 255;
    self->unk_0x4C = 0;
    self->unk_0x4E = 10;
    self->unk_0x54 = 27;
    self->unk_0x50 = 0;
    self->unk_0x52 = 0;
    self->unk_0x56 = 130;
    return p;
}

extern "C" void fn_80017468(void)
{
    fn_8001A53C();
    fn_80019A24();
    fn_8001978C();
}

extern "C" void fn_80017490(void)
{
    fn_8001D288(0, fn_80017468);
    fn_801149B0(0);
}

extern "C" void fn_800174C4(void)
{
    fn_8001D434();
    fn_8001A59C();
    fn_80019AE0();
    fn_80019790();
    fn_8001AB40();
    fn_8001A4AC(1, 0x7fff, 0, 0);
    g_fapGmHIO[4] = fn_800126C8(&g_mDoHIO_root.subRoot, lbl_80205058, g_fapGmHIO);
}

extern "C" void* fapGm_HIO_c_dt(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = fapGm_HIO_c_vtable;
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}
