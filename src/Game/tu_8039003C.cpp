#include "Game/RegionalOffsets.h"
#include "Game/SinitPoolChain.h"
#include "JSystem/JAudio/JASFakeMatchFSA.h"
extern void* lbl_80557E40;
extern void* lbl_80558260;



typedef unsigned char u8;

struct VObj {
    virtual void v00(int);
    virtual void v01();
};
extern char __vt__13Menu_8039027C[];
extern u8 gGameSharedState[];
extern "C" void getTotalFreeSize__7JKRHeapFv(void* heap);
extern "C" void __dl__FPv(void* p);
extern u8* gGameContext;
extern u8* lbl_8053ADF8;
extern u8* lbl_8053AE00;
extern "C" void fn_8040F480(void*);
extern "C" void fn_80416BD0(void*);
extern u8* lbl_8053AD80;
extern u8* gGraphicsMgr;
extern u8* gSoundMgr;
extern char lbl_80475670[];
struct TResMgr {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void* get(u32 type, const char* name);
};
extern "C" void fn_80158B3C(void* obj);
extern "C" void SpriteMgr_Reset(void* mgr);
extern "C" void SpriteMgr_LoadSch(void* mgr, void* res, s32 a, s32 b, s32 c, s32 d);
extern "C" void SpriteMgr_LoadScl(void* mgr, void* res, s32 a, s32 b, s32 c, s32 d, s32 e);
extern "C" void* __nw__FUl(u32 size);
extern "C" void __ct__13Menu_804122F4Fv(void* obj);
extern "C" void __ct__13Menu_8041787CFv(void* obj);
extern "C" void Sound_StartBgm(void* obj, u32 id, s32 a, s32 b);
extern "C" void Sound_SetMenuBgmLayer(void* obj, u32 id, s32 a);
extern "C" u8 Sound_IsWaveArcLoaded(void* obj, s32 a);
extern "C" void Sound_LoadMenuWaveArcs(void* obj);
extern "C" int fn_8040F474(void);
extern "C" int fn_80414F6C(void);
extern "C" int fn_8039003C(void) {
    if (lbl_8053AD80 != 0) {
        if (*(u8*)(gGameContext + 0x7f)) {
            return fn_8040F474();
        } else {
            return fn_80414F6C();
        }
    }
    return 6;
}

extern void* lbl_80558268;
extern "C" void fn_8044A28C(void*);
extern "C" void fn_8044C994(void*);
extern "C" void fn_80390088(void)
{
    if (*((u8*)lbl_80557E40 + 0x7f) != 0) {
        fn_8044A28C(lbl_80558260);
    } else {
        fn_8044C994(lbl_80558268);
    }
}

extern "C" void fn_804108B4(void*);
extern "C" void fn_804170B0__10TU80414F6CFv(void*);
extern "C" void fn_803900C8(void) {
    if (*(u8*)(gGameContext + 0x7f)) {
        fn_804108B4(lbl_8053ADF8);
    } else {
        fn_804170B0__10TU80414F6CFv(lbl_8053AE00);
    }
}

extern "C" void fn_804111C4(void*);
extern void* lbl_80557E40;
extern void* lbl_80558260;
extern "C" void fn_80444988(void*);
extern "C" void fn_80390108(void)
{
    if (*((u8*)lbl_80557E40 + 0x7f) != 0) {
        fn_80444988(lbl_80558260);
    }
}

extern "C" void fn_80411230(void*);
extern "C" void fn_804170EC(void*);
extern "C" void fn_8039013C(void) {
    if (*(u8*)(gGameContext + 0x7f)) {
        fn_80411230(lbl_8053ADF8);
    } else {
        fn_804170EC(lbl_8053AE00);
    }
}

extern "C" void* fn_8039017C(void* this_, short flag) {
    if (this_ != 0) {
        *(void**)this_ = __vt__13Menu_8039027C;
        getTotalFreeSize__7JKRHeapFv(*(void**)(gGameSharedState + 0x8));
        *(unsigned int*)(gGameSharedState + SHARED_STATE_OFFSET(0xf8)) = 0;
        *(unsigned int*)(gGameSharedState + SHARED_STATE_OFFSET(0xfc)) = 0;
        *(unsigned int*)(gGameSharedState + SHARED_STATE_OFFSET(0x100)) = 0;
        *(unsigned int*)(gGameSharedState + SHARED_STATE_OFFSET(0x104)) = 0;
        void* p1 = *(void**)((u8*)this_ + 0x4);
        if (p1 != 0) {
            if (p1 != 0) {
                ((VObj*)p1)->v00(1);
            }
            *(void**)((u8*)this_ + 0x4) = 0;
        }
        void* p2 = *(void**)((u8*)this_ + 0x8);
        if (p2 != 0) {
            if (p2 != 0) {
                ((VObj*)p2)->v00(1);
            }
            *(void**)((u8*)this_ + 0x8) = 0;
        }
        ((VObj*)*(void**)(gGameSharedState + SHARED_STATE_OFFSET(0x34)))->v01();
        lbl_8053AD80 = 0;
        if (flag > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

struct Menu_8039027C {
    Menu_8039027C();
    virtual ~Menu_8039027C();
    void* standard;
    void* handheld;
};

// The two menus the constructor below creates (constructors at 0x804122F4 and 0x8041787C).
struct Menu_804122F4 {
    Menu_804122F4();
    u8 data[0x66c];
};
struct Menu_8041787C {
    Menu_8041787C();
    u8 data[0x154];
};

static inline void* getRes(u32 type, const char* name) {
    return ((TResMgr*)*(void**)(gGameContext + GAME_UI_ARCHIVE))->get(type, name);
}

// Creates the menu scene: registers itself as the current menu, loads the shared sprite resources once,
// builds the TV (standard) or GBA-only (handheld) menu, and starts the menu music if it isn't playing.
Menu_8039027C::Menu_8039027C() {
    getTotalFreeSize__7JKRHeapFv(*(void**)(gGameSharedState + 0x8));
    lbl_8053AD80 = (u8*)this;
    standard = 0;
    handheld = 0;
    fn_80158B3C(*(void**)(gGraphicsMgr + 0x2c));
    if (gGameSharedState[SHARED_FLAG_OFFSET(0x242)] == 0) {
        gGameSharedState[SHARED_FLAG_OFFSET(0x242)] = 1;
        SpriteMgr_Reset(*(void**)(gGraphicsMgr + 0x20));
        SpriteMgr_LoadSch(*(void**)(gGraphicsMgr + 0x20), getRes('SCH ', "gb_ch_obj_base_sch.szs"), 0, 0, 0, 0);
        SpriteMgr_LoadSch(*(void**)(gGraphicsMgr + 0x20), getRes('SCH ', "gb_ch_obj_tr_schE.szs"), 0, 0, 0x7000, 0);
        SpriteMgr_LoadScl(*(void**)(gGraphicsMgr + 0x20), getRes('SCL ', "cu_cl_obj_base_scl.szs"), 0, 0, 0, 0, 0);
        SpriteMgr_LoadSch(*(void**)(gGraphicsMgr + 0x20), getRes('SCH ', "player_sch.szs"), 0, 2, 0, 0);
        SpriteMgr_LoadScl(*(void**)(gGraphicsMgr + 0x20), getRes('SCL ', "cu_cl_obj_base_scl.szs"), 0, 2, 0, 0, 0);
        SpriteMgr_LoadSch(*(void**)(gGraphicsMgr + 0x20), getRes('SCH ', "gals_sch.szs"), 0, 3, 0, 0);
        SpriteMgr_LoadScl(*(void**)(gGraphicsMgr + 0x20), getRes('SCL ', "cu_cl_obj_base_scl.szs"), 0, 3, 0, 0, 0);
        *((u8*)*(void**)(gGraphicsMgr + 0x20) + 0x2364) = 1;
    }
    if (gGameContext[0x7f] != 0) {
        standard = new Menu_804122F4();
    } else {
        handheld = new Menu_8041787C();
    }
    if (*(u32*)(gSoundMgr + SOUND_CURRENT_BGM) != 0x100001a) {
        Sound_StartBgm(gSoundMgr, 0x100001a, 1, 0);
        Sound_SetMenuBgmLayer(gSoundMgr, 0x100001a, 1);
        gGameSharedState[0x248] = 1;
    } else if (gGameSharedState[0x248] != 1) {
        Sound_SetMenuBgmLayer(gSoundMgr, 0x100001a, 1);
        gGameSharedState[0x248] = 1;
    }
    if (!Sound_IsWaveArcLoaded(*(void**)(gGameSharedState + SHARED_STATE_OFFSET(0xc)), 3)) {
        Sound_LoadMenuWaveArcs(gSoundMgr);
    }
}
void __sinit_tu_8039003C_cpp(void) {}

