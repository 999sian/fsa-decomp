#include "JSystem/J2D/J2DPane.h"
#include "JSystem/J2D/J2DPicture.h"
#include "JSystem/J2D/J2DScreen.h"
#include "JSystem/JAudio/JASFakeMatchFSA.h"

struct fn_804461D0_Self {
    void* vt;
    J2DScreen* screen;
    void* a[4];
    void* b[4];
    void* c[4];
    u8 d[4];
    u8 e[4];
    u8 f[4];
    u8 g;
};
extern "C" const u64 lbl_8048FC08[];
extern "C" char lbl_80490020[];
extern "C" u8 lbl_80529DEC[];
extern "C" u8 lbl_804AF86C[];
extern "C" void fn_80402F04(void*, void*);


extern "C" void fn_8013B490(void*);
extern u8* lbl_8053AB10;
extern f32 lbl_80543D88;
struct J2DGrafContext;
typedef void (*fn_80445D24_VFn)(void*, void*, int);
extern "C" void* fn_804030C4(u32, u32);
extern "C" u32 lbl_804B1B78[];
extern "C" u32 lbl_804B1BA0[];
static inline void SetAnimation(J2DPane* pane, void* anm) {
    ((fn_80445D24_VFn*)*(void**)pane)[0x110 / 4](pane, anm, 0);
}
extern "C" void draw__9J2DScreenFffPC14J2DGrafContext(J2DScreen*, f32, f32, const J2DGrafContext*);
struct fn_804460AC_Obj {
    virtual void Release(int);
};

extern "C" u8* lbl_8053AED0;
extern "C" f32 fn_8043D514(u8*);
extern "C" f32 fn_8043D57C(u8*);
extern "C" void fn_80402E08(void*, f32, f32);
// Shows one digit on a pair of panes (the digit and its shadow).
static inline void SetDigit(J2DScreen* screen, u64 tag0, u64 tag1, int digit) {
    const ResTIMG* anm = (const ResTIMG*)fn_804030C4('TIMG', lbl_804B1B78[digit]);
    ((J2DPicture*)screen->search(tag0))->changeTexture(anm, 0);
    ((J2DPicture*)screen->search(tag1))->changeTexture(anm, 0);
}
static inline void SetNumber(fn_804461D0_Self* self, int i, int min, int sec, int num) {
    int secTens = sec / 10;
    int numTens = num / 10;
    const ResTIMG* anm = (const ResTIMG*)fn_804030C4('TIMG', lbl_804B1B78[min]);
    ((J2DPicture*)self->screen->search(lbl_8048FC08[i * 24 + 13]))->changeTexture(anm, 0);
    ((J2DPicture*)self->screen->search(lbl_8048FC08[i * 24 + 14]))->changeTexture(anm, 0);
    anm = (const ResTIMG*)fn_804030C4('TIMG', lbl_804B1B78[secTens]);
    ((J2DPicture*)self->screen->search(lbl_8048FC08[i * 24 + 15]))->changeTexture(anm, 0);
    ((J2DPicture*)self->screen->search(lbl_8048FC08[i * 24 + 16]))->changeTexture(anm, 0);
    anm = (const ResTIMG*)fn_804030C4('TIMG', lbl_804B1B78[sec % 10]);
    ((J2DPicture*)self->screen->search(lbl_8048FC08[i * 24 + 17]))->changeTexture(anm, 0);
    ((J2DPicture*)self->screen->search(lbl_8048FC08[i * 24 + 18]))->changeTexture(anm, 0);
    anm = (const ResTIMG*)fn_804030C4('TIMG', lbl_804B1B78[numTens]);
    ((J2DPicture*)self->screen->search(lbl_8048FC08[i * 24 + 19]))->changeTexture(anm, 0);
    ((J2DPicture*)self->screen->search(lbl_8048FC08[i * 24 + 20]))->changeTexture(anm, 0);
    anm = (const ResTIMG*)fn_804030C4('TIMG', lbl_804B1B78[num % 10]);
    ((J2DPicture*)self->screen->search(lbl_8048FC08[i * 24 + 21]))->changeTexture(anm, 0);
    ((J2DPicture*)self->screen->search(lbl_8048FC08[i * 24 + 22]))->changeTexture(anm, 0);
}
#pragma opt_propagation off
#pragma opt_lifetimes on
extern "C" void fn_804455E0(fn_804461D0_Self* self) {
    void** ptr = (void**)self;
    const u64* row;
    int s;
    int d;
    int sTens;
    int dTens;
    int i;
    const ResTIMG* anm;
    row = lbl_8048FC08;
    for (i = 0; i < 4; i++, ptr++, row += 24) {
        if (i < 2) {
            fn_80402E08(ptr[2], lbl_80543D88, fn_8043D514(lbl_8053AED0));
            fn_80402E08(ptr[6], lbl_80543D88, fn_8043D514(lbl_8053AED0));
            fn_80402E08(ptr[10], lbl_80543D88, fn_8043D514(lbl_8053AED0));
        } else {
            fn_80402E08(ptr[2], lbl_80543D88, fn_8043D57C(lbl_8053AED0));
            fn_80402E08(ptr[6], lbl_80543D88, fn_8043D57C(lbl_8053AED0));
            fn_80402E08(ptr[10], lbl_80543D88, fn_8043D57C(lbl_8053AED0));
        }
        if (self->g & (u8)(1 << i)) {
            if (((u8*)self->screen->search(row[23]))[0xb0] == 0) {
                self->screen->search(row[8])->show();
                self->screen->search(row[23])->show();
            }
        } else {
            if (((u8*)self->screen->search(row[23]))[0xb0] != 0) {
                self->screen->search(row[8])->hide();
                self->screen->search(row[23])->hide();
            }
        }
        if (((u8*)self->screen->search(row[23]))[0xb0] != 0) {
            if (self->d[i] >= 100) {
                self->d[i] = 99;
            }
            int e = self->e[i];
            d = self->d[i];
            s = e % 60;
            sTens = s / 10;
            dTens = d / 10;
            anm = (const ResTIMG*)fn_804030C4(0x54494D47, lbl_804B1B78[e / 60]);
            ((J2DPicture*)self->screen->search(row[13]))->changeTexture(anm, 0);
            ((J2DPicture*)self->screen->search(row[14]))->changeTexture(anm, 0);
            anm = (const ResTIMG*)fn_804030C4(0x54494D47, lbl_804B1B78[sTens]);
            ((J2DPicture*)self->screen->search(row[15]))->changeTexture(anm, 0);
            ((J2DPicture*)self->screen->search(row[16]))->changeTexture(anm, 0);
            anm = (const ResTIMG*)fn_804030C4(0x54494D47, lbl_804B1B78[s % 10]);
            ((J2DPicture*)self->screen->search(row[17]))->changeTexture(anm, 0);
            ((J2DPicture*)self->screen->search(row[18]))->changeTexture(anm, 0);
            anm = (const ResTIMG*)fn_804030C4(0x54494D47, lbl_804B1B78[dTens]);
            ((J2DPicture*)self->screen->search(row[19]))->changeTexture(anm, 0);
            ((J2DPicture*)self->screen->search(row[20]))->changeTexture(anm, 0);
            anm = (const ResTIMG*)fn_804030C4(0x54494D47, lbl_804B1B78[d % 10]);
            ((J2DPicture*)self->screen->search(row[21]))->changeTexture(anm, 0);
            ((J2DPicture*)self->screen->search(row[22]))->changeTexture(anm, 0);
        }
        if (self->g & (u8)(1 << (i + 4))) {
            if (((u8*)self->screen->search(row[1]))[0xb0] == 0) {
                self->screen->search(row[1])->show();
            }
        } else {
            if (((u8*)self->screen->search(row[1]))[0xb0] != 0) {
                self->screen->search(row[1])->hide();
            }
        }
        if (((u8*)self->screen->search(row[1]))[0xb0] != 0) {
            u8 f = self->f[i];
            if (f >= 1 && f <= 4) {
                anm = (const ResTIMG*)fn_804030C4(0x54494D47, lbl_804B1BA0[f - 1]);
                ((J2DPicture*)self->screen->search(row[0]))->changeTexture(anm, 0);
                ((J2DPicture*)self->screen->search(row[1]))->changeTexture(anm, 0);
            }
        }
    }
    self->g = 0;
}
#pragma opt_lifetimes reset
#pragma opt_propagation reset
extern "C" void fn_80445CDC(void* self_) {
    u8* self = (u8*)self_;
    fn_8013B490(lbl_8053AB10);
    f32 f = lbl_80543D88;
    draw__9J2DScreenFffPC14J2DGrafContext(*(J2DScreen**)(self + 4), f, f, *(const J2DGrafContext**)(lbl_8053AB10 + 0x10));
}

extern "C" void fn_80445D24(fn_804461D0_Self* self) {
    const ResTIMG* anm;
    for (int i = 0; i < 4; i++) {
        self->g &= ~(u8)(1 << i);
        self->g &= ~(u8)(1 << (i + 4));
        anm = (const ResTIMG*)fn_804030C4('TIMG', lbl_804B1B78[0]);
        ((J2DPicture*)self->screen->search(lbl_8048FC08[i * 24 + 13]))->changeTexture(anm, 0);
        ((J2DPicture*)self->screen->search(lbl_8048FC08[i * 24 + 14]))->changeTexture(anm, 0);
        ((J2DPicture*)self->screen->search(lbl_8048FC08[i * 24 + 15]))->changeTexture(anm, 0);
        ((J2DPicture*)self->screen->search(lbl_8048FC08[i * 24 + 16]))->changeTexture(anm, 0);
        ((J2DPicture*)self->screen->search(lbl_8048FC08[i * 24 + 17]))->changeTexture(anm, 0);
        ((J2DPicture*)self->screen->search(lbl_8048FC08[i * 24 + 18]))->changeTexture(anm, 0);
        ((J2DPicture*)self->screen->search(lbl_8048FC08[i * 24 + 19]))->changeTexture(anm, 0);
        ((J2DPicture*)self->screen->search(lbl_8048FC08[i * 24 + 20]))->changeTexture(anm, 0);
        ((J2DPicture*)self->screen->search(lbl_8048FC08[i * 24 + 21]))->changeTexture(anm, 0);
        ((J2DPicture*)self->screen->search(lbl_8048FC08[i * 24 + 22]))->changeTexture(anm, 0);
        anm = (const ResTIMG*)fn_804030C4('TIMG', lbl_804B1BA0[0]);
        ((J2DPicture*)self->screen->search(lbl_8048FC08[i * 24 + 0]))->changeTexture(anm, 0);
        ((J2DPicture*)self->screen->search(lbl_8048FC08[i * 24 + 1]))->changeTexture(anm, 0);
        self->screen->search(lbl_8048FC08[i * 24 + 8])->hide();
        self->screen->search(lbl_8048FC08[i * 24 + 23])->hide();
        self->screen->search(lbl_8048FC08[i * 24 + 1])->hide();
    }
}

extern "C" void __dl__FPv(void*);
extern "C" u8 lbl_804B1BB0[];
extern u8* lbl_8053AEF8;
extern "C" void* fn_804460AC(void* param_1, short param_2) {
    void* result = param_1;

    if (result != 0) {
        *(void**)result = (void*)lbl_804B1BB0;

        if (((fn_804460AC_Obj**)result)[1] != 0) {
            ((fn_804460AC_Obj**)result)[1]->Release(1);
        }
        ((fn_804460AC_Obj**)result)[1] = 0;

        fn_804460AC_Obj** ptr = (fn_804460AC_Obj**)result;
        int i = 0;
        do {
            if (ptr[2] != 0) {
                ptr[2]->Release(1);
            }
            ptr[2] = 0;
            if (ptr[6] != 0) {
                ptr[6]->Release(1);
            }
            ptr[6] = 0;
            if (ptr[10] != 0) {
                ptr[10]->Release(1);
            }
            i++;
            ptr[10] = 0;
            ptr++;
        } while (i < 4);

        lbl_8053AEF8 = 0;

        if (param_2 > 0) {
            __dl__FPv(result);
        }
    }

    return result;
}

extern "C" void* fn_804461D0(fn_804461D0_Self* self) {
    self->vt = lbl_804B1BB0;
    lbl_8053AEF8 = (u8*)self;
    self->screen = new J2DScreen();
    self->screen->setPriority(lbl_80490020, 0x1100000, *(JKRArchive**)(lbl_80529DEC + 0x10));
    fn_804461D0_Self* q = self;
    for (int i = 0; i < 4; i++) {
        const u64* row = &lbl_8048FC08[i * 24];
        void* obj = operator new(0x2c);
        if (obj != 0) {
            *(void**)obj = lbl_804AF86C;
        }
        q->a[0] = obj;
        fn_80402F04(q->a[0], self->screen->search(row[1]));
        obj = operator new(0x2c);
        if (obj != 0) {
            *(void**)obj = lbl_804AF86C;
        }
        q->b[0] = obj;
        fn_80402F04(q->b[0], self->screen->search(row[8]));
        obj = operator new(0x2c);
        if (obj != 0) {
            *(void**)obj = lbl_804AF86C;
        }
        q->c[0] = obj;
        fn_80402F04(q->c[0], self->screen->search(row[23]));
        q = (fn_804461D0_Self*)((u8*)q + 4);
    }
    self->d[0] = 0;
    self->e[0] = 0;
    self->f[0] = 1;
    self->d[1] = 0;
    self->e[1] = 0;
    self->f[1] = 1;
    self->d[2] = 0;
    self->e[2] = 0;
    self->f[2] = 1;
    self->d[3] = 0;
    self->e[3] = 0;
    self->f[3] = 1;
    self->g = 0;
    return self;
}

