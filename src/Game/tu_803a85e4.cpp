// TU 0x803a85e4-0x803a8dfc.
// Function bodies adapted from EverydaySimpleDev/FSA-Decomp (CC0), commit 09725c3.
// __ct__13Menu_803A8884Fv (ctor) is ~97.4%: this/string-base callee-saved regs swapped.
#include "Game/RegionalOffsets.h"
#include "types.h"

// ---- from src/Game/fn_803A8600.cpp ----
extern void* gGameContext[2];
extern void* gCurrentMenu;
extern "C" void* fn_803A85E4(void) {
    if (gCurrentMenu != 0) {
        return *(void**)((char*)gCurrentMenu + 0xc);
    }
    return (void*)4;
}


extern "C" void fn_803ED83C(void* subObj);
extern "C" void fn_803FC304(void* subObj);

// fn_803A8600 - actor@lbl_804AF860: vtable-slot function. Calls
// fn_803FC304/fn_803ED83C (both inside the still-unexamined 156KB
// non-actor stretch found earlier in this gap - confirms actors here
// do call into that shared subsystem).
extern "C" void fn_803A8600(void* this_) {
    u8 flag = *(u8*)((char*)gGameContext[0] + 0x7f);
    if (flag != 0) {
        void* obj = *(void**)((char*)this_ + 0x4);
        fn_803ED83C(obj);
        obj = *(void**)((char*)this_ + 0x4);
        *(s32*)((char*)this_ + 0xc) = *(s32*)((char*)obj + 0x360);
    } else {
        void* obj = *(void**)((char*)this_ + 0x8);
        fn_803FC304(obj);
        obj = *(void**)((char*)this_ + 0x8);
        *(s32*)((char*)this_ + 0xc) = *(s32*)((char*)obj + 0x350);
    }
}

extern "C" void fn_803EDA2C(void* subObj);
extern "C" void fn_803FC46C(void* subObj);

extern "C" void fn_803A8664(void* this_) {
    if (*(u8*)((char*)gGameContext[0] + 0x7f) != 0) {
        fn_803EDA2C(*(void**)((char*)this_ + 0x4));
    } else {
        fn_803FC46C(*(void**)((char*)this_ + 0x8));
    }
}

extern u8 gGameSharedState[];
extern "C" void fn_803EDBF0(void* subObj, s32 mode);
extern "C" void fn_803FC5E4(void* subObj, s32 mode);

extern "C" void fn_803A86A4(void* this_) {
    *(s32*)((char*)this_ + 0xc) = 4;
    u8 st = gGameSharedState[SHARED_STATE_OFFSET(0x237)];
    if (st == 3 || st == 4) {
        if (*(u8*)((char*)gGameContext[0] + 0x7f) != 0) {
            if (*(u8*)((char*)gGameContext[0] + 0x7e) == 0) {
                fn_803EDBF0(*(void**)((char*)this_ + 0x4), 2);
            } else {
                fn_803EDBF0(*(void**)((char*)this_ + 0x4), 1);
            }
            st = gGameSharedState[SHARED_STATE_OFFSET(0x237)];
            if (st == 3) {
                gGameSharedState[SHARED_STATE_OFFSET(0x237)] = 9;
            } else if (st == 4) {
                gGameSharedState[SHARED_STATE_OFFSET(0x237)] = 7;
            } else {
                gGameSharedState[SHARED_STATE_OFFSET(0x237)] = 0;
            }
        } else {
            fn_803FC5E4(*(void**)((char*)this_ + 0x8), 1);
            gGameSharedState[SHARED_STATE_OFFSET(0x237)] = 0;
        }
    } else {
        if (*(u8*)((char*)gGameContext[0] + 0x7f) != 0) {
            fn_803EDBF0(*(void**)((char*)this_ + 0x4), 0);
        } else {
            fn_803FC5E4(*(void**)((char*)this_ + 0x8), 0);
        }
        gGameSharedState[SHARED_STATE_OFFSET(0x237)] = 0;
    }
}

// ---- from src/Game/SubobjDtor_lbl804AF860_803A87A8.cpp ----
// fn_803A87A8 - actor@lbl_804AF860 vt+0x20 slot: destructor of an
// embedded base-class sub-object. Reinstalls the sub-view vtable
// __vt__13Menu_803A8884, calls getTotalFreeSize__7JKRHeapFv on a manager sub-object
// (gGameSharedState->0x8), calls own virtual slot 0 (byte offset 0x8) on
// this->0x4/0x8 if set (clearing each afterward), calls a real
// virtual slot 1 (byte offset 0xc) on another manager sub-object
// (gGameSharedState->0x28), zeroes the global gCurrentMenu, then
// conditionally forwards to __dl__FPv. See
// [[reference_fsa_virtual_dispatch_codegen_trick]] for why the calls
// go through real `virtual` members rather than manual casts.
extern "C" void getTotalFreeSize__7JKRHeapFv(void* p);
extern "C" void __dl__FPv(void* this_);
extern void* __vt__13Menu_803A8884[];

struct SlotA {
    virtual void slot0(s32 arg);
};

struct SlotB {
    virtual void v0();
    virtual void slot1();
};

extern "C" void* fn_803A87A8(void* this_, s16 flag) {
    if (this_ != 0) {
        *(void**)this_ = __vt__13Menu_803A8884;
        void* obj = *(void**)((u8*)gGameSharedState + 0x8);
        getTotalFreeSize__7JKRHeapFv(obj);
        void* p1 = *(void**)((char*)this_ + 0x4);
        if (p1 != 0) {
            ((SlotA*)p1)->slot0(1);
        }
        *(void**)((char*)this_ + 0x4) = 0;
        void* p2 = *(void**)((char*)this_ + 0x8);
        if (p2 != 0) {
            ((SlotA*)p2)->slot0(1);
        }
        *(void**)((char*)this_ + 0x8) = 0;
        void* obj2 = *(void**)((u8*)gGameSharedState + SHARED_STATE_OFFSET(0x28));
        ((SlotB*)obj2)->slot1();
        gCurrentMenu = NULL;
        if (flag > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

struct T85ResMgr {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void* get(u32 type, const char* name);
};
extern char* gGraphicsMgr;
extern const char lbl_804761A0[];
extern char* gSoundMgr;
extern "C" void SpriteMgr_Reset(void* mgr);
extern "C" void SpriteMgr_LoadSch(void* mgr, void* res, s32 a, s32 b, s32 c, s32 d);
extern "C" void SpriteMgr_LoadScl(void* mgr, void* res, s32 a, s32 b, s32 c, s32 d, s32 e);
extern "C" void* __nw__FUl(u32 size);
extern "C" void __ct__13Menu_803EE254Fv(void* obj);
extern "C" void __ct__13Menu_803FCBC4Fv(void* obj);
struct Menu_803A8884 {
    Menu_803A8884();
    virtual ~Menu_803A8884();
    void* menuTv;
    void* menuGba;
    s32 result;
};
// The two menus the constructor below owns (constructors at 0x803EE254 and 0x803FCBC4).
struct Menu_803EE254 {
    Menu_803EE254();
    u8 data[0x364];
};
struct Menu_803FCBC4 {
    Menu_803FCBC4();
    u8 data[0x354];
};
extern "C" void Sound_StartBgm(void* obj, u32 id, s32 a, s32 b);
extern "C" void Sound_SetMenuBgmLayer(void* obj, u32 id, s32 a);
extern "C" u8 Sound_IsWaveArcLoaded(void* obj, s32 a);
extern "C" void Sound_LoadMenuWaveArcs(void* obj);

#define T85_RES (*(T85ResMgr**)((char*)gGameContext[0] + 0xa4))

static inline void* getRes(u32 type, const char* name) {
    return T85_RES->get(type, name);
}

// Builds the menu: loads the GBA menu graphics once, creates the TV and GBA
// menus, starts the menu BGM (0x100001a) with its layer enabled, and loads
// the menu wave archives if they aren't loaded yet.
Menu_803A8884::Menu_803A8884() {
    getTotalFreeSize__7JKRHeapFv(*(void**)(gGameSharedState + 0x8));
    result = 4;
    if (gGameSharedState[SHARED_FLAG_OFFSET(0x242)] == 0) {
        gGameSharedState[SHARED_FLAG_OFFSET(0x242)] = 1;
        SpriteMgr_Reset(*(void**)(gGraphicsMgr + 0x20));
        SpriteMgr_LoadSch(*(void**)(gGraphicsMgr + 0x20), getRes('SCH ', "gb_ch_obj_base_sch.szs"), 0, 0, 0, 0);
        SpriteMgr_LoadSch(*(void**)(gGraphicsMgr + 0x20), getRes('SCH ', "gb_ch_obj_tr_schE.szs"), 0, 0, 0x7000, 0);
        SpriteMgr_LoadScl(*(void**)(gGraphicsMgr + 0x20), getRes('SCL ', "cu_cl_obj_base_scl.szs"), 0, 0, 0, 0, 0);
        SpriteMgr_LoadSch(*(void**)(gGraphicsMgr + 0x20), getRes('SCH ', "player_sch.szs"), 0, 2, 0x4000, 0);
        SpriteMgr_LoadScl(*(void**)(gGraphicsMgr + 0x20), getRes('SCL ', "cu_cl_obj_base_scl.szs"), 0, 2, 0, 0, 0);
        SpriteMgr_LoadSch(*(void**)(gGraphicsMgr + 0x20), getRes('SCH ', "gals_sch.szs"), 0, 3, 0, 0);
        SpriteMgr_LoadScl(*(void**)(gGraphicsMgr + 0x20), getRes('SCL ', "cu_cl_obj_base_scl.szs"), 0, 3, 0, 0, 0);
        *(u8*)(*(char**)(gGraphicsMgr + 0x20) + 0x2364) = 1;
    }
    menuTv = new Menu_803EE254();
    menuGba = new Menu_803FCBC4();
    if (*(u32*)(gSoundMgr + SOUND_CURRENT_BGM) != 0x100001a) {
        Sound_StartBgm(gSoundMgr, 0x100001a, 0, 0);
        Sound_SetMenuBgmLayer(gSoundMgr, 0x100001a, 1);
        gGameSharedState[SHARED_FLAG_OFFSET(0x248)] = 1;
    } else if (gGameSharedState[SHARED_FLAG_OFFSET(0x248)] != 1) {
        Sound_SetMenuBgmLayer(gSoundMgr, 0x100001a, 1);
        gGameSharedState[SHARED_FLAG_OFFSET(0x248)] = 1;
    }
    if (!Sound_IsWaveArcLoaded(*(void**)(gGameSharedState + 0xc), 3)) {
        Sound_LoadMenuWaveArcs(gSoundMgr);
    }
    gCurrentMenu = this;
}
#include "JSystem/JAudio/JASFakeMatchFSA.h"
