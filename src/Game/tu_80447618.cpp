#include "Game/RegionalOffsets.h"
#include "types.h"
struct fn_80447190_Obj {
    virtual void Release(int);
};


struct fn_80447B34_Obj {
    virtual void Release(int);
};

struct JKRArchive;
struct J2DPane {
virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C();
virtual void vf50(); virtual void vf54(); virtual void vf58(); virtual void vf5C();
virtual void vf60(); virtual void vf64(); virtual void vf68(); virtual void vf6C();
virtual void vf70(); virtual void vf74(); virtual void vf78(); virtual void vf7C();
virtual void vf80(); virtual void vf84(); virtual void vf88(); virtual void vf8C();
virtual void vf90(); virtual void vf94(); virtual void vf98(); virtual void vf9C();
virtual void vfA0(); virtual void vfA4(); virtual void vfA8(); virtual void vfAC();
virtual void vfB0(); virtual void vfB4(); virtual void vfB8(); virtual void vfBC();
virtual void vfC0(); virtual void vfC4(); virtual void vfC8(); virtual void vfCC();
virtual void vfD0(); virtual void vfD4(); virtual void vfD8(); virtual void vfDC();
virtual void vfE0(); virtual void vfE4(); virtual void vfE8(); virtual void vfEC();
virtual void vfF0(); virtual void vfF4(); virtual void vfF8(); virtual void vfFC();
virtual void vf100(); virtual void vf104();
virtual void changeTexture(void*, u8);
bool isVisible() const { return mVisible; }
void show() { mVisible = true; }
void hide() { mVisible = false; }
u8 pad[0xac];
bool mVisible;
};
struct J2DScreen {
    J2DScreen();
    void setPriority(const char*, unsigned long, JKRArchive*);
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual J2DPane* search(u64);
    u8 pad[0x114];
};
struct TagEntry {
    u8 pad[0x30];
    u64 tag0;
    union {
        u8 pad2[0x30];
        struct {
            u8 pad2_[0x10];
            u64 tensDigit;
            u64 tensDigitShadow;
            u64 onesDigit;
            u64 onesDigitShadow;
        } digits;
    };
    u64 tag1;
};
struct ArcHolder {
    u8 pad[SHARED_SCENE_ARCHIVE];
    JKRArchive* arc;
};
extern "C" {
extern const TagEntry sCounterHud2PaneTags[];
extern ArcHolder lbl_80529DEC_;
}
struct PaneCtrl {
    PaneCtrl();
    void* vt;
    u8 pad[0x28];
};
struct Obj80447C30 {
    void* vt;
    J2DScreen* screen;
    PaneCtrl* a[4];
    PaneCtrl* b[4];
    u8 f28, f29, f2a, f2b, f2c;
};

extern "C" {
extern void* lbl_804B1C20[];
extern void* lbl_8053AF08;
extern char lbl_80490698[];
extern char lbl_804AF86C[];
extern char lbl_80529DEC[];

extern void* __nw__FUl(unsigned long size);
extern void __ct__9J2DScreenFv();
extern void setPriority__9J2DScreenFPCcUlP10JKRArchive(void* pane, const char* name, unsigned long id, void* archive);
extern void PaneState_Init(void* a, void* b);
extern void* lbl_8053AED0;
extern f32 Hud_GetTopSlideOffset(void* a);
extern f32 Hud_GetBottomSlideOffset(void* a);
extern void PaneState_MoveFromCenter(void* a, f32 b, f32 c);
}

extern "C" void* GetSharedArchiveResource(u32 type, const char* name);
extern "C" const char* sCounterHud2DigitTextures[];
typedef void (*PaneSetFn)(J2DPane*, void*, int);
extern "C" void fn_8013B490(void*);
extern u8* lbl_8053AB10;
extern f32 lbl_80543D98;
struct J2DGrafContext;
extern "C" void draw__9J2DScreenFffPC14J2DGrafContext(J2DScreen*, f32, f32, const J2DGrafContext*);
#pragma opt_propagation on
// Per-frame update of the four players' two-digit counter panes: slides them with the HUD
// (players 1-2 top, 3-4 bottom), shows the ones flagged this frame in f2c and hides the rest,
// and sets the tens/ones digit textures of each visible counter (clamped to 99).
extern "C" void CounterHud2_Update(Obj80447C30* hud) {
    for (int player = 0; player < 4; player++) {
        if (player < 2) {
            PaneState_MoveFromCenter(hud->a[player], lbl_80543D98, Hud_GetTopSlideOffset(lbl_8053AED0));
            PaneState_MoveFromCenter(hud->b[player], lbl_80543D98, Hud_GetTopSlideOffset(lbl_8053AED0));
        } else {
            PaneState_MoveFromCenter(hud->a[player], lbl_80543D98, Hud_GetBottomSlideOffset(lbl_8053AED0));
            PaneState_MoveFromCenter(hud->b[player], lbl_80543D98, Hud_GetBottomSlideOffset(lbl_8053AED0));
        }
        if (hud->f2c & (u8)(1 << player)) {
            if (!hud->screen->search(sCounterHud2PaneTags[player].tag0)->isVisible()) {
                hud->screen->search(sCounterHud2PaneTags[player].tag0)->show();
                hud->screen->search(sCounterHud2PaneTags[player].tag1)->show();
            }
        } else {
            if (hud->screen->search(sCounterHud2PaneTags[player].tag0)->isVisible()) {
                hud->screen->search(sCounterHud2PaneTags[player].tag0)->hide();
                hud->screen->search(sCounterHud2PaneTags[player].tag1)->hide();
            }
        }
        if (hud->screen->search(sCounterHud2PaneTags[player].tag0)->isVisible()) {
            u8* count = &hud->f28 + player;
            if (*count >= 100) *count = 99;
            void* digitTex;
            int ones = *count % 10;
            digitTex = GetSharedArchiveResource('TIMG', sCounterHud2DigitTextures[*count / 10]);
            hud->screen->search(sCounterHud2PaneTags[player].digits.tensDigit)->changeTexture(digitTex, 0);
            hud->screen->search(sCounterHud2PaneTags[player].digits.tensDigitShadow)->changeTexture(digitTex, 0);
            digitTex = GetSharedArchiveResource('TIMG', sCounterHud2DigitTextures[ones]);
            hud->screen->search(sCounterHud2PaneTags[player].digits.onesDigit)->changeTexture(digitTex, 0);
            hud->screen->search(sCounterHud2PaneTags[player].digits.onesDigitShadow)->changeTexture(digitTex, 0);
        }
    }
    hud->f2c = 0;
}
#pragma opt_propagation reset
extern "C" void fn_80447958(void* self_) {
    u8* self = (u8*)self_;
    fn_8013B490(lbl_8053AB10);
    f32 f = lbl_80543D98;
    draw__9J2DScreenFffPC14J2DGrafContext(*(J2DScreen**)(self + 4), f, f, *(const J2DGrafContext**)(lbl_8053AB10 + 0x10));
}

extern "C" void fn_804479A0(Obj80447C30* self)
{
    void* res;
    for (int i = 0; i < 4; i++) {
        self->f2c &= ~(u8)(1 << i);
        res = GetSharedArchiveResource('TIMG', sCounterHud2DigitTextures[0]);
        self->screen->search(*(u64*)(sCounterHud2PaneTags[i].pad2 + 0x10))->changeTexture(res, 0);
        self->screen->search(*(u64*)(sCounterHud2PaneTags[i].pad2 + 0x18))->changeTexture(res, 0);
        self->screen->search(*(u64*)(sCounterHud2PaneTags[i].pad2 + 0x20))->changeTexture(res, 0);
        self->screen->search(*(u64*)(sCounterHud2PaneTags[i].pad2 + 0x28))->changeTexture(res, 0);
        self->screen->search(sCounterHud2PaneTags[i].tag0)->hide();
        self->screen->search(sCounterHud2PaneTags[i].tag1)->hide();
    }
}

extern "C" void __dl__FPv(void*);
extern "C" void* fn_80447B34(void* param_1, short param_2)
{
    void* result = param_1;

    if (result != 0) {
        *(void**)result = (void*)lbl_804B1C20;

        if (((fn_80447190_Obj**)result)[1] != 0) {
            ((fn_80447190_Obj**)result)[1]->Release(1);
        }
        ((fn_80447190_Obj**)result)[1] = 0;

        fn_80447190_Obj** ptr = (fn_80447190_Obj**)result;
        int i = 0;
        do {
            if (ptr[2] != 0) {
                ptr[2]->Release(1);
            }
            ptr[2] = 0;
            if (ptr[6] != 0) {
                ptr[6]->Release(1);
            }
            i++;
            ptr[6] = 0;
            ptr++;
        } while (i < 4);

        lbl_8053AF08 = 0;

        if (param_2 > 0) {
            __dl__FPv(result);
        }
    }

    return result;
}

extern "C" Obj80447C30* fn_80447C30(Obj80447C30* self) {
    self->vt = &lbl_804B1C20;
    lbl_8053AF08 = self;
    self->screen = new J2DScreen();
    self->screen->setPriority((const char*)&lbl_80490698, 0x1100000, ((ArcHolder*)&lbl_80529DEC)->arc);
    for (int i = 0; i < 4; i++) {
        PaneCtrl* p = (PaneCtrl*)operator new(0x2c);
        if (p) p->vt = &lbl_804AF86C;
        self->a[i] = p;
        u64 tag0 = sCounterHud2PaneTags[i].tag0;
        PaneState_Init(self->a[i], self->screen->search(tag0));
        p = (PaneCtrl*)operator new(0x2c);
        if (p) p->vt = &lbl_804AF86C;
        self->b[i] = p;
        u64 tag1 = sCounterHud2PaneTags[i].tag1;
        PaneState_Init(self->b[i], self->screen->search(tag1));
    }
    self->f28 = 0;
    self->f29 = 0;
    self->f2a = 0;
    self->f2b = 0;
    self->f2c = 0;
    return self;
}

#include "JSystem/JAudio/JASFakeMatchFSA.h"

