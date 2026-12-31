#include "Game/RegionalOffsets.h"
#include "Game/MemCardMenu.h"
#include "types.h"
#include "Game/ResultScreens.h"

struct VObj {
    virtual void v00(int);
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
};
extern u8 lbl_804AE9A0[];
extern "C" u32 getTotalFreeSize__7JKRHeapFv(void* heap);
extern "C" void __dl__FPv(void* p);


extern void* gMemCardMenu;
extern "C" void* fn_803D5090(void* game);
extern void* lbl_8053AD68;
extern void* gMenuMain;
extern void* gStageScreen;
extern void* gTotalScreen;
extern "C" void fn_803B6768(void* p);
extern "C" void fn_803B8188(void* p);
extern "C" void fn_803D87C0(void* p);
extern "C" void fn_803A97A0(void* p);
extern "C" void fn_803B7E64(void* p);
extern "C" void fn_803D8670(void* p);
extern "C" void* fn_8037AA7C(void);
extern "C" void fn_803A8F5C(void* p);
extern "C" void fn_803B31AC(void* p);
extern "C" void fn_803B7DCC(void* p);
extern "C" void fn_803D8364(void);
extern "C" void fn_803D82EC(void* p);
extern void* gGameContext;
#pragma opt_propagation off
#pragma opt_lifetimes off
extern "C" BOOL fn_80379F84(void* this_) {
    if (*((u8*)gGameContext + 0x7f) == 1 && *((u8*)gGameContext + 0x7e) == 1 && lbl_8053AD68 != 0 &&
        *(void**)((u8*)this_ + 4) != 0) {
        u32 v = *((u8*)gMenuMain + 0x4c0);
        u8 c = v;
        if (c != 5 && c != 8 && c != 7 && c != 9) {
            return TRUE;
        }
    }
    return FALSE;
}
#pragma opt_lifetimes reset
#pragma opt_propagation reset
extern u8 gGameSharedState[];
extern u8 gSaveSlots[];
extern "C" void fn_80379FF4(void* this_) {
    s32 x = *(s32*)(gGameSharedState + 0x118);
    s32 y = *(s32*)(gGameSharedState + 0x11c);
    if (x < 8 && y < 4 && x >= 0 && x <= 7 && y >= 0 && y <= 3) {
        u8* rec = gSaveSlots + *(s32*)(gSaveSlots + 0x10) * 0xc8;
        *(u32*)(rec + 0x28) |= 1 << (y + x * 4);
    }
    if (x >= 8) {
        return;
    }
    s32 ny = y + 1;
    if (ny > 3) {
        s32 nx = x + 1;
        ny = 0;
        if (nx >= 8) {
            nx = 0;
        }
        *(s32*)(gGameSharedState + 0x118) = nx;
    } else {
        if ((x == 0 && ny == 2) || (x == 1 && ny == 2) || (x == 2 && ny == 2) || (x == 3 && ny == 2) ||
            (x == 4 && ny == 2) || (x == 5 && ny == 2) || (x == 6 && ny == 2) || (x == 7 && ny == 1)) {
            ny++;
        }
    }
    *(s32*)(gGameSharedState + 0x11c) = ny;
}

extern "C" u8 fn_8037A120(void) {
    if (*(void**)((u8*)lbl_8053AD68 + 4) != 0) {
        return *((u8*)gMenuMain + 0x4c0);
    }
    if (*(void**)((u8*)lbl_8053AD68 + 8) != 0) {
        return *((u8*)gStageScreen + 0x294);
    }
    if (*(void**)((u8*)lbl_8053AD68 + 0xc) != 0) {
        return *((u8*)gTotalScreen + 0x76);
    }
    return 0;
}

extern "C" void* fn_8037AA58(void);      // restarts the memory card menu
extern "C" void* fn_8037AA34(void);      // updates the memory card menu
extern "C" u8 fn_8037AA28(void);         // the memory card menu's step
extern "C" void Menu_UpdateMain(void*);      // updates mMenuMain
extern "C" void fn_803B7F6C(void*);      // updates mStageScreen
extern "C" void fn_803D8718(void*);      // updates mTotalScreen

#define SELECTED_STAGE ((StageSelection*)gGameSharedState)
#define STAGE_IS(stage, area) (SELECTED_STAGE->mStage == (stage) && SELECTED_STAGE->mArea == (area))
// The stages outside the normal order, which fn_80379FF4 steps over.
#define STAGE_IS_EXTRA()                                                                              \
    (STAGE_IS(0, 2) || STAGE_IS(1, 2) || STAGE_IS(2, 2) || STAGE_IS(3, 2) || STAGE_IS(4, 2) ||        \
     STAGE_IS(5, 2) || STAGE_IS(6, 2) || STAGE_IS(7, 1) || STAGE_IS(10, 2))
#define MENU_MAIN_STATE_OF(screen) (*((u8*)(screen) + MENU_MAIN_STATE))
#define STAGE_SCREEN_STATE_OF(screen) (*((u8*)(screen) + STAGE_SCREEN_STATE))
#define TOTAL_SCREEN_STATE_OF(screen) (*((u8*)(screen) + TOTAL_SCREEN_STATE))

#pragma dont_inline on
// Updates whichever screen is up after a stage, and the memory card menu once that screen has
// given way to it. When the player goes on, selects the next stage, unless the stage was left
// early or is an extra one (after stage 10, area 2, it's back to the stage before it).
extern "C" void fn_8037A174(ResultScreens* screens) {
    if (screens->mMenuMain != 0) {
        if (MENU_MAIN_STATE_OF(gMenuMain) == RESULT_SAVE) {
            if (screens->mState != RESULT_SAVE) fn_8037AA58();
            fn_8037AA34();
            if (fn_8037AA28() == MEM_CARD_MENU_CONTINUE) {
                MENU_MAIN_STATE_OF(gMenuMain) = RESULT_CONTINUE;
                if (STAGE_IS_EXTRA() || SELECTED_STAGE->mStartMode == STAGE_START_LEFT) {
                    if (STAGE_IS(10, 2)) {
                        SELECTED_STAGE->mStage = SELECTED_STAGE->mReturnStage;
                        SELECTED_STAGE->mArea = SELECTED_STAGE->mReturnArea;
                    }
                } else {
                    fn_80379FF4(screens);
                }
            } else if (fn_8037AA28() == MEM_CARD_MENU_QUIT) {
                MENU_MAIN_STATE_OF(gMenuMain) = RESULT_QUIT;
            }
        }
        screens->mState = MENU_MAIN_STATE_OF(gMenuMain);
        Menu_UpdateMain(gMenuMain);
        if (MENU_MAIN_STATE_OF(gMenuMain) == RESULT_CONTINUE_UNSAVED) {
            if (STAGE_IS_EXTRA() || SELECTED_STAGE->mStartMode == STAGE_START_LEFT) {
                if (STAGE_IS(10, 2)) {
                    SELECTED_STAGE->mStage = SELECTED_STAGE->mReturnStage;
                    SELECTED_STAGE->mArea = SELECTED_STAGE->mReturnArea;
                }
            } else {
                fn_80379FF4(screens);
            }
        }
    }

    if (screens->mStageScreen != 0) {
        if (STAGE_SCREEN_STATE_OF(gStageScreen) == RESULT_SAVE) {
            if (screens->mState != RESULT_SAVE) fn_8037AA58();
            fn_8037AA34();
            if (fn_8037AA28() == MEM_CARD_MENU_CONTINUE) {
                STAGE_SCREEN_STATE_OF(gStageScreen) = RESULT_CONTINUE;
                if (SELECTED_STAGE->mStartMode != STAGE_START_LEFT) fn_80379FF4(screens);
            } else if (fn_8037AA28() == MEM_CARD_MENU_QUIT) {
                STAGE_SCREEN_STATE_OF(gStageScreen) = RESULT_QUIT;
            }
        }
        screens->mState = STAGE_SCREEN_STATE_OF(gStageScreen);
        fn_803B7F6C(gStageScreen);
    }

    if (screens->mTotalScreen != 0) {
        screens->mState = TOTAL_SCREEN_STATE_OF(gTotalScreen);
        fn_803D8718(gTotalScreen);
    }
}
#pragma dont_inline reset

extern "C" void fn_8037A580(u8* p) {
    if (*(void**)(p + 4) != 0) {
        u32 v = *((u8*)gMenuMain + 0x4c0);
        u8 c = v;
        if (c != 5 && c != 8 && c != 7) {
            fn_803A8F5C(gMenuMain);
        } else {
            fn_8037AA7C();
            fn_803B31AC(gMenuMain);
        }
    }
    if (*(void**)(p + 8) != 0) {
        u32 v = *((u8*)gStageScreen + 0x294);
        u8 c = v;
        if (c == 5 || c == 8 || c == 7) {
            fn_8037AA7C();
            fn_803B7DCC(gStageScreen);
        }
    }
    if (*(void**)(p + 0xc) != 0) {
        u32 v = *((u8*)gTotalScreen + 0x76);
        u8 c = v;
        if (c == 2 || c == 8 || c == 7) {
            fn_803D8364();
            fn_803D82EC(gTotalScreen);
        }
    }
}

extern "C" void fn_8037A664(u8* p) {
    if (*(void**)(p + 4) != 0) {
        u32 v = *((u8*)gMenuMain + 0x4c0);
        u8 c = v;
        if (c != 5 && c != 8 && c != 7) {
            fn_803A97A0(gMenuMain);
        }
    }
    if (*(void**)(p + 8) != 0) {
        u32 v = *((u8*)gStageScreen + 0x294);
        u8 c = v;
        if (c != 5 && c != 8 && c != 7) {
            fn_803B7E64(gStageScreen);
        }
    }
    if (*(void**)(p + 0xc) != 0) {
        fn_803D8670(gTotalScreen);
    }
}

extern "C" void fn_8037A708(u8* p) {
    if (*(void**)(p + 4) != 0) {
        fn_803B6768(*(void**)(p + 4));
    }
    if (*(void**)(p + 8) != 0) {
        fn_803B8188(*(void**)(p + 8));
    }
    if (*(void**)(p + 0xc) != 0) {
        fn_803D87C0(*(void**)(p + 0xc));
    }
    p[0x1c] = 0;
}

extern "C" void* fn_8037A768(void* this_, short flag) {
    if (this_ != 0) {
        *(void**)this_ = lbl_804AE9A0;
        getTotalFreeSize__7JKRHeapFv(*(void**)(gGameSharedState + 0x8));
        gGameSharedState[SHARED_FLAG_OFFSET(0x242)] = 0;
        VObj* p1 = *(VObj**)((u8*)this_ + 0x4);
        if (p1 != 0) {
            if (p1 != 0) {
                p1->v00(1);
            }
            *(void**)((u8*)this_ + 0x4) = 0;
        }
        VObj* p2 = *(VObj**)((u8*)this_ + 0x8);
        if (p2 != 0) {
            if (p2 != 0) {
                p2->v00(1);
            }
            *(void**)((u8*)this_ + 0x8) = 0;
        }
        VObj* p3 = *(VObj**)((u8*)this_ + 0xc);
        if (p3 != 0) {
            if (p3 != 0) {
                p3->v00(1);
            }
            *(void**)((u8*)this_ + 0xc) = 0;
        }
        getTotalFreeSize__7JKRHeapFv(*(void**)(gGameSharedState + 0x8));
        VObj* p4 = *(VObj**)((u8*)this_ + 0x10);
        if (p4 != 0) {
            p4->v00(1);
        }
        *(void**)((u8*)this_ + 0x10) = 0;
        ((VObj*)*(void**)((u8*)this_ + 0x14))->v07();
        VObj* p5 = *(VObj**)((u8*)this_ + 0x18);
        if (p5 != 0) {
            p5->v07();
        }
        lbl_8053AD68 = 0;
        if (flag > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

extern u8 lbl_804AE9A0[];
extern void* gGraphicsMgr;
extern "C" void* __nw__FUl(u32 size);
extern "C" u32 getTotalFreeSize__7JKRHeapFv(void* heap);
extern "C" void fn_80158B3C(void* p);
extern "C" void __ct__11TotalScreenFv(void* p);
extern "C" void StageScreen_ctor(void* p);
extern "C" void fn_803B6FD8(void* p);
extern "C" void MemCardMenu_Init(void* a, void* b, s32 c);

struct MenuMainScreen {
    MenuMainScreen() { fn_803B6FD8(this); }
    u8 mData[0x4e0];
};
struct StageScreen {
    StageScreen() { StageScreen_ctor(this); }
    u8 mData[0x2a0];
};
struct TotalScreenObject {
    TotalScreenObject() { __ct__11TotalScreenFv(this); }
    u8 mData[0x84];
};
struct MemCardMenuObject {
    MemCardMenuObject(void* heap, s32 mode) { MemCardMenu_Init(this, heap, mode); }
    u8 mData[MC_MENU_SIZE];
};
#pragma opt_propagation off
extern "C" void* fn_8037A8D4(ResultScreens* screens) {
    screens->vtable = lbl_804AE9A0;
    getTotalFreeSize__7JKRHeapFv(*(void**)(gGameSharedState + 8));
    lbl_8053AD68 = screens;
    fn_80158B3C(*(void**)((u8*)gGraphicsMgr + 0x2c));
    screens->mHeap = *(void**)(gGameSharedState + SHARED_STATE_OFFSET(0x38));
    screens->mScreenHeap = 0;
    screens->mFadedOut = 0;
    screens->field_1E = 0;
    screens->mMenuMain = 0;
    screens->mStageScreen = 0;
    screens->mTotalScreen = 0;

    if (*((u8*)gGameContext + 0x7f) != 0) {
        if (*((u8*)gGameContext + 0x7e) != 0) {
            screens->mScreenHeap = *(void**)(gGameSharedState + SHARED_STATE_OFFSET(0x44));
            *(void**)(gGameSharedState + SHARED_STATE_OFFSET(0x3c)) = screens->mScreenHeap;
            screens->mMenuMain = new MenuMainScreen();
        } else {
            screens->mScreenHeap = *(void**)(gGameSharedState + SHARED_STATE_OFFSET(0x40));
            *(void**)(gGameSharedState + SHARED_STATE_OFFSET(0x3c)) = screens->mScreenHeap;
            screens->mStageScreen = new StageScreen();
        }
    } else {
        screens->mTotalScreen = new TotalScreenObject();
    }

    getTotalFreeSize__7JKRHeapFv(*(void**)(gGameSharedState + 8));
    screens->mMemCardMenu = new MemCardMenuObject(((ResultScreens*)lbl_8053AD68)->mHeap, 1);
    screens->mState = 0;
    return screens;
}
#pragma opt_propagation reset
extern "C" u8 fn_8037AA28(void) {
    return *((u8*)gMemCardMenu + MC_STATE_OFFSET);
}

extern "C" void* fn_8037AA34(void) { return fn_803D5090(gMemCardMenu); }

extern void* gMemCardMenu;
extern "C" void* fn_803D5554(void* game);
extern "C" void* fn_8037AA58(void) { return fn_803D5554(gMemCardMenu); }

extern "C" void* MemCardMenu_Draw(void* game);
extern "C" void* fn_8037AA7C(void) { return MemCardMenu_Draw(gMemCardMenu); }

extern "C" void __ct__17JASGenericMemPoolFv(void*);
extern "C" void __register_global_object(void*, void (*)(void*), void*);
extern "C" void __dt__50JASMemPool_MultiThreaded_Q28JASTrack11TChannelMgrFv(void*);
extern "C" void __dt__35JASMemPool_MultiThreaded_8JASTrackFv(void*);
extern "C" void __dt__38JASMemPool_MultiThreaded_10JASChannelFv(void*);
extern "C" void __dt__29JASMemPool_15JASPoolObj3_FSAFv(void*);
extern "C" void __dt__29JASMemPool_15JASPoolObj4_FSAFv(void*);
extern "C" void __dt__22JASMemPool_9JAIStreamFv(void*);
extern "C" void __dt__27JASMemPool_13JAISoundChildFv(void*);
extern "C" void __dt__19JASMemPool_6JAISeqFv(void*);
extern "C" void __dt__18JASMemPool_5JAISeFv(void*);
extern "C" char lbl_8050D700[];
extern "C" char memPool___58JASPoolAllocObject_MultiThreaded_Q28JASTrack11TChannelMgr[];
extern "C" char __init__memPool___58JASPoolAllocObject_MultiThreaded_Q28JASTrack11TChannelMgr;
extern "C" char memPool___43JASPoolAllocObject_MultiThreaded_8JASTrack[];
extern "C" char __init__memPool___43JASPoolAllocObject_MultiThreaded_8JASTrack;
extern "C" char memPool___46JASPoolAllocObject_MultiThreaded_10JASChannel[];
extern "C" char __init__memPool___46JASPoolAllocObject_MultiThreaded_10JASChannel;
extern "C" char memPool___37JASPoolAllocObject_15JASPoolObj3_FSA[];
extern "C" char __init__memPool___37JASPoolAllocObject_15JASPoolObj3_FSA;
extern "C" char memPool___37JASPoolAllocObject_15JASPoolObj4_FSA[];
extern "C" char __init__memPool___37JASPoolAllocObject_15JASPoolObj4_FSA;
extern "C" char memPool___30JASPoolAllocObject_9JAIStream[];
extern "C" char __init__memPool___30JASPoolAllocObject_9JAIStream;
extern "C" char memPool___35JASPoolAllocObject_13JAISoundChild[];
extern "C" char __init__memPool___35JASPoolAllocObject_13JAISoundChild;
extern "C" char memPool___27JASPoolAllocObject_6JAISeq[];
extern "C" char __init__memPool___27JASPoolAllocObject_6JAISeq;
extern "C" char memPool___26JASPoolAllocObject_5JAISe[];
extern "C" char __init__memPool___26JASPoolAllocObject_5JAISe;
extern "C" void fn_8037AAA0(void) {
    static u32 c0[3], c1[3], c2[3], c3[3], c4[3], c5[3], c6[3], c7[3], c8[3];
    if (__init__memPool___58JASPoolAllocObject_MultiThreaded_Q28JASTrack11TChannelMgr == 0) {
        __ct__17JASGenericMemPoolFv(memPool___58JASPoolAllocObject_MultiThreaded_Q28JASTrack11TChannelMgr);
        __register_global_object(memPool___58JASPoolAllocObject_MultiThreaded_Q28JASTrack11TChannelMgr, __dt__50JASMemPool_MultiThreaded_Q28JASTrack11TChannelMgrFv, c0);
        __init__memPool___58JASPoolAllocObject_MultiThreaded_Q28JASTrack11TChannelMgr = 1;
    }
    if (__init__memPool___43JASPoolAllocObject_MultiThreaded_8JASTrack == 0) {
        __ct__17JASGenericMemPoolFv(memPool___43JASPoolAllocObject_MultiThreaded_8JASTrack);
        __register_global_object(memPool___43JASPoolAllocObject_MultiThreaded_8JASTrack, __dt__35JASMemPool_MultiThreaded_8JASTrackFv, c1);
        __init__memPool___43JASPoolAllocObject_MultiThreaded_8JASTrack = 1;
    }
    if (__init__memPool___46JASPoolAllocObject_MultiThreaded_10JASChannel == 0) {
        __ct__17JASGenericMemPoolFv(memPool___46JASPoolAllocObject_MultiThreaded_10JASChannel);
        __register_global_object(memPool___46JASPoolAllocObject_MultiThreaded_10JASChannel, __dt__38JASMemPool_MultiThreaded_10JASChannelFv, c2);
        __init__memPool___46JASPoolAllocObject_MultiThreaded_10JASChannel = 1;
    }
    if (__init__memPool___37JASPoolAllocObject_15JASPoolObj3_FSA == 0) {
        __ct__17JASGenericMemPoolFv(memPool___37JASPoolAllocObject_15JASPoolObj3_FSA);
        __register_global_object(memPool___37JASPoolAllocObject_15JASPoolObj3_FSA, __dt__29JASMemPool_15JASPoolObj3_FSAFv, c3);
        __init__memPool___37JASPoolAllocObject_15JASPoolObj3_FSA = 1;
    }
    if (__init__memPool___37JASPoolAllocObject_15JASPoolObj4_FSA == 0) {
        __ct__17JASGenericMemPoolFv(memPool___37JASPoolAllocObject_15JASPoolObj4_FSA);
        __register_global_object(memPool___37JASPoolAllocObject_15JASPoolObj4_FSA, __dt__29JASMemPool_15JASPoolObj4_FSAFv, c4);
        __init__memPool___37JASPoolAllocObject_15JASPoolObj4_FSA = 1;
    }
    if (__init__memPool___30JASPoolAllocObject_9JAIStream == 0) {
        __ct__17JASGenericMemPoolFv(memPool___30JASPoolAllocObject_9JAIStream);
        __register_global_object(memPool___30JASPoolAllocObject_9JAIStream, __dt__22JASMemPool_9JAIStreamFv, c5);
        __init__memPool___30JASPoolAllocObject_9JAIStream = 1;
    }
    if (__init__memPool___35JASPoolAllocObject_13JAISoundChild == 0) {
        __ct__17JASGenericMemPoolFv(memPool___35JASPoolAllocObject_13JAISoundChild);
        __register_global_object(memPool___35JASPoolAllocObject_13JAISoundChild, __dt__27JASMemPool_13JAISoundChildFv, c6);
        __init__memPool___35JASPoolAllocObject_13JAISoundChild = 1;
    }
    if (__init__memPool___27JASPoolAllocObject_6JAISeq == 0) {
        __ct__17JASGenericMemPoolFv(memPool___27JASPoolAllocObject_6JAISeq);
        __register_global_object(memPool___27JASPoolAllocObject_6JAISeq, __dt__19JASMemPool_6JAISeqFv, c7);
        __init__memPool___27JASPoolAllocObject_6JAISeq = 1;
    }
    if (__init__memPool___26JASPoolAllocObject_5JAISe == 0) {
        __ct__17JASGenericMemPoolFv(memPool___26JASPoolAllocObject_5JAISe);
        __register_global_object(memPool___26JASPoolAllocObject_5JAISe, __dt__18JASMemPool_5JAISeFv, c8);
        __init__memPool___26JASPoolAllocObject_5JAISe = 1;
    }
}

