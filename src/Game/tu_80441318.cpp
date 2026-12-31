#include "Game/RegionalOffsets.h"
#include "Game/Actor.h"
#include "types.h"


extern "C" char lbl_804B19E0[];
extern "C" void GetAreaManager(void);
extern "C" u8 fn_802D39CC(void);
extern "C" int fn_80231A50(void);
extern "C" s32 GetLinkedOrOwnPlayerIndex(s32 p);
extern "C" u8* sManager__8JUTVideo;
extern "C" u8* gGraphicsMgr;
enum { GBA_WINDOW_WIDTH = 365, GBA_WINDOW_HEIGHT = 261 };

struct GbaWindowLayout {
    u8 unk_0x0[0x22c];
    s32 player;
    s32 unk_0x230;
    s32 flags;
    s32 left, top, width, height;
};

struct State_80441490 {
    u32 unk_0x0;
    s32 player;
    s32 unk_0x8;
    u16 timer;
    u8 state;

    void fn_80441318();
    void fn_804413F0();
    void fn_80441444();
};
typedef void (State_80441490::*PMF80441490)();

void State_80441490::fn_80441318() {
    u8* param_1 = (u8*)this;
    u8* obj;
    int v;
    s32 r = fn_80231A50();
    if (r < 0) {
        s32 n = *(s32*)(param_1 + 8);
        if (n < 3) {
            *(s32*)(param_1 + 8) = n + 1;
        } else {
            *(s32*)(param_1 + 4) = r;
        }
    } else {
        *(s32*)(param_1 + 4) = GetLinkedOrOwnPlayerIndex(r);
        *(s32*)(param_1 + 8) = 0;
    }
    v = *(int*)(param_1 + 4);
    if (v >= 0) {
        u8* mode = *(u8**)(sManager__8JUTVideo + 4);
        u16 w = *(u16*)(mode + 4);
        u16 h = *(u16*)(mode + 6);
        obj = *(u8**)(gGraphicsMgr + 0x20);
        *(s32*)(obj + 0x22c) = v;
        *(s32*)(obj + 0x238) = (w - 0x16d) / 2;
        *(s32*)(obj + 0x23c) = (h - 0x105) / 2;
        *(s32*)(obj + 0x240) = 0x16d;
        *(s32*)(obj + 0x244) = 0x105;
        *(s32*)(obj + 0x234) = 0;
    } else {
        param_1[0xe] = 1;
    }
}

void State_80441490::fn_804413F0() {
    u8* param_1 = (u8*)this;
    u16 n = *(u16*)(param_1 + 0xc);
    if (n < 300) {
        *(u16*)(param_1 + 0xc) = n + 1;
    } else if (fn_80231A50() >= 0) {
        param_1[0xe] = 2;
    }
}

void State_80441490::fn_80441444() {
    u8* param_1 = (u8*)this;
    GetAreaManager();
    if (fn_802D39CC() == 0) {
        param_1[0xe] = 1;
        *(u16*)(param_1 + 0xc) = 0;
    }
}

extern "C" void fn_8044148C(void) {
}

extern "C" u8* gGameContext;
extern "C" u8* gMsgMgr;
extern "C" u8 gGameSharedState[];
extern "C" s32 gHrmnGbaWindowPlayer;
extern "C" u8 fn_802DCD0C(void);
extern "C" s32 GetPlayerRoom(s32 n);
extern "C" s32 Game_CountActivePlayers(u8* p);
extern "C" void __ptmf_scall(void* obj, s32 off);
// At startup, the compiler copies these three handlers into the writable table before initializing the JAS pools.
extern "C" PMF80441490 sGbaWindowHandlers[3] = {
    &State_80441490::fn_80441444,
    &State_80441490::fn_804413F0,
    &State_80441490::fn_80441318,
};
#pragma opt_propagation off
// Center the selected player's GBA view on the TV or advance automatic selection.
extern "C" void UpdateGbaWindow(State_80441490* window) {
    u16 fbWidth;
    u16 efbHeight;
    if (*(u8*)(gGameContext + 0x7f) == 0) {
        s32 left;
        s32 top;
        s32 gbaPlayers = 0;
        s32 player;
        window->player = -1;
        fbWidth = *(u16*)(*(u8**)(sManager__8JUTVideo + 4) + 4);
        efbHeight = *(u16*)(*(u8**)(sManager__8JUTVideo + 4) + 6);
        left = (int)(fbWidth - GBA_WINDOW_WIDTH) / 2;
        top = (int)(efbHeight - GBA_WINDOW_HEIGHT) / 2;
        if (*(s32*)(gGameSharedState + SHARED_STATE_OFFSET(0x1a8)) >= 0 && *(s32*)(gGameSharedState + SHARED_STATE_OFFSET(0x1a8)) < 4) {
            if (GetPlayerRoom(*(s32*)(gGameSharedState + SHARED_STATE_OFFSET(0x1a8))) >= 8) {
                window->player = *(s32*)(gGameSharedState + SHARED_STATE_OFFSET(0x1a8));
            }
        } else if (*(s32*)(gGameSharedState + SHARED_STATE_OFFSET(0x1a8)) == 4) {
            for (player = 0; player < 4; player++) {
                if ((*(u8*)(gGameContext + 0x82) & (u8)(1 << player)) != 0 && GetPlayerRoom(player) >= 8) {
                    gbaPlayers++;
                }
            }
            if (gbaPlayers == Game_CountActivePlayers(gGameContext)) {
                window->player = 0;
            }
        }
        if (window->player >= 0) {
            GbaWindowLayout* layout = *(GbaWindowLayout**)(gGraphicsMgr + 0x20);
            layout->player = window->player;
            layout->left = left;
            layout->top = top;
            layout->width = GBA_WINDOW_WIDTH;
            layout->height = GBA_WINDOW_HEIGHT;
            layout->flags = 0;
        }
    } else if (*(u8*)(gMsgMgr + 0xed) != 0) {
        s32 left;
        s32 top;
        s32 selectedPlayer;
        fbWidth = *(u16*)(*(u8**)(sManager__8JUTVideo + 4) + 4);
        efbHeight = *(u16*)(*(u8**)(sManager__8JUTVideo + 4) + 6);
        left = (int)(fbWidth - GBA_WINDOW_WIDTH) / 2;
        window->player = *(s32*)(gMsgMgr + 0x110);
        top = (int)(efbHeight - GBA_WINDOW_HEIGHT) / 2;
        selectedPlayer = window->player;
        if (selectedPlayer >= 0) {
            u8 flags = *(u8*)(gMsgMgr + 0xee);
            GbaWindowLayout* layout = *(GbaWindowLayout**)(gGraphicsMgr + 0x20);
            layout->player = selectedPlayer;
            layout->left = left;
            layout->top = top;
            layout->width = GBA_WINDOW_WIDTH;
            layout->height = GBA_WINDOW_HEIGHT;
            layout->flags = flags;
        }
    } else {
        if (*(s32*)(gGameSharedState + SHARED_STAGE) == 0 && *(s32*)(gGameSharedState + SHARED_STAGE_PART) == 2) {
            s32 left;
            s32 top;
            GbaWindowLayout* layout;
            s32 selectedPlayer;
            window->player = gHrmnGbaWindowPlayer;
            selectedPlayer = window->player;
            if (selectedPlayer >= 0) {
                u8* mode = *(u8**)(sManager__8JUTVideo + 4);
                u16 width = *(u16*)(mode + 4);
                u16 height = *(u16*)(mode + 6);
                layout = *(GbaWindowLayout**)(gGraphicsMgr + 0x20);
                left = (int)(width - GBA_WINDOW_WIDTH) / 2;
                top = (int)(height - GBA_WINDOW_HEIGHT) / 2;
                layout->player = selectedPlayer;
                layout->left = left;
                layout->top = top;
                layout->width = GBA_WINDOW_WIDTH;
                layout->height = GBA_WINDOW_HEIGHT;
                layout->flags = 0;
            }
        } else {
            GetAreaManager();
            if (fn_802DCD0C() == 1) {
                window->state = 0;
            }
            (window->*sGbaWindowHandlers[window->state])();
        }
    }
}
#pragma opt_propagation reset
extern "C" void fn_8044172C(void) {
}

extern "C" u8* fn_80441730(u8* param_1, s16 param_2) {
    if (param_1 != 0) {
        *(void**)param_1 = lbl_804B19E0;
        if (param_2 > 0) {
            operator delete(param_1);
        }
    }
    return param_1;
}

extern "C" void fn_80441778(void* p) {
    *(void**)p = lbl_804B19E0;
    *(s16*)((u8*)p + 0xc) = 0;
    *(u8*)((u8*)p + 0xe) = 0;
    *(u8*)((u8*)p + 0xf) = 0;
    *(s32*)((u8*)p + 0x4) = -1;
    	*(s32*)((u8*)p + 0x8) = 0;
}


#include "JSystem/JAudio/JASFakeMatchFSA.h"

