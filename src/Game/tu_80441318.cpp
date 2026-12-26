#include "Game/RegionalOffsets.h"
#include "Game/Actor.h"
#include "types.h"


extern "C" char lbl_804B19E0[];
extern "C" void GetAreaManager(void);
extern "C" u8 fn_802D39CC(void);
extern "C" int fn_80231A50(void);
extern "C" s32 fn_8022F340(s32 p);
extern "C" u8* sManager__8JUTVideo;
extern "C" u8* lbl_8053AB10;
struct State_80441490 {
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
        *(s32*)(param_1 + 4) = fn_8022F340(r);
        *(s32*)(param_1 + 8) = 0;
    }
    v = *(int*)(param_1 + 4);
    if (v >= 0) {
        u8* mode = *(u8**)(sManager__8JUTVideo + 4);
        u16 w = *(u16*)(mode + 4);
        u16 h = *(u16*)(mode + 6);
        obj = *(u8**)(lbl_8053AB10 + 0x20);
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

extern "C" u8* lbl_8053AAF8;
extern "C" u8* gMsgMgr;
extern "C" u8 lbl_80529DEC[];
extern "C" s32 lbl_8053A160;
extern "C" u8 fn_802DCD0C(void);
extern "C" s32 GetPlayerRoom(s32 n);
extern "C" s32 Game_CountActivePlayers(u8* p);
extern "C" void __ptmf_scall(void* obj, s32 off);
extern "C" PMF80441490 lbl_804B19BC[3] = {
    &State_80441490::fn_80441444,
    &State_80441490::fn_804413F0,
    &State_80441490::fn_80441318,
};
#pragma opt_propagation off
extern "C" void fn_80441490(u8* param_1) {
    u16 uVar2;
    u16 uVar3;
    if (*(u8*)(lbl_8053AAF8 + 0x7f) == 0) {
        s32 halfW;
        s32 halfH;
        s32 count = 0;
        s32 i;
        *(s32*)(param_1 + 4) = -1;
        uVar2 = *(u16*)(*(u8**)(sManager__8JUTVideo + 4) + 4);
        uVar3 = *(u16*)(*(u8**)(sManager__8JUTVideo + 4) + 6);
        halfW = (int)(uVar2 - 0x16d) / 2;
        halfH = (int)(uVar3 - 0x105) / 2;
        if (*(s32*)(lbl_80529DEC + SHARED_STATE_OFFSET(0x1a8)) >= 0 && *(s32*)(lbl_80529DEC + SHARED_STATE_OFFSET(0x1a8)) < 4) {
            if (GetPlayerRoom(*(s32*)(lbl_80529DEC + SHARED_STATE_OFFSET(0x1a8))) >= 8) {
                *(s32*)(param_1 + 4) = *(s32*)(lbl_80529DEC + SHARED_STATE_OFFSET(0x1a8));
            }
        } else if (*(s32*)(lbl_80529DEC + SHARED_STATE_OFFSET(0x1a8)) == 4) {
            for (i = 0; i < 4; i++) {
                if ((*(u8*)(lbl_8053AAF8 + 0x82) & (u8)(1 << i)) != 0 && GetPlayerRoom(i) >= 8) {
                    count++;
                }
            }
            if (count == Game_CountActivePlayers(lbl_8053AAF8)) {
                *(s32*)(param_1 + 4) = 0;
            }
        }
        if (*(s32*)(param_1 + 4) >= 0) {
            u8* p = *(u8**)(lbl_8053AB10 + 0x20);
            *(s32*)(p + 0x22c) = *(s32*)(param_1 + 4);
            *(s32*)(p + 0x238) = halfW;
            *(s32*)(p + 0x23c) = halfH;
            *(s32*)(p + 0x240) = 0x16d;
            *(s32*)(p + 0x244) = 0x105;
            *(s32*)(p + 0x234) = 0;
        }
    } else if (*(u8*)(gMsgMgr + 0xed) != 0) {
        s32 halfW;
        s32 halfH;
        s32 v;
        uVar2 = *(u16*)(*(u8**)(sManager__8JUTVideo + 4) + 4);
        uVar3 = *(u16*)(*(u8**)(sManager__8JUTVideo + 4) + 6);
        halfW = (int)(uVar2 - 0x16d) / 2;
        *(s32*)(param_1 + 4) = *(s32*)(gMsgMgr + 0x110);
        halfH = (int)(uVar3 - 0x105) / 2;
        v = *(s32*)(param_1 + 4);
        if (v >= 0) {
            u8 flag = *(u8*)(gMsgMgr + 0xee);
            u8* p = *(u8**)(lbl_8053AB10 + 0x20);
            *(s32*)(p + 0x22c) = v;
            *(s32*)(p + 0x238) = halfW;
            *(s32*)(p + 0x23c) = halfH;
            *(s32*)(p + 0x240) = 0x16d;
            *(s32*)(p + 0x244) = 0x105;
            *(s32*)(p + 0x234) = flag;
        }
    } else {
        if (*(s32*)(lbl_80529DEC + SHARED_STAGE) == 0 && *(s32*)(lbl_80529DEC + SHARED_STAGE_PART) == 2) {
            s32 halfW;
            s32 halfH;
            u8* p;
            s32 v;
            *(s32*)(param_1 + 4) = lbl_8053A160;
            v = *(s32*)(param_1 + 4);
            if (v >= 0) {
                u8* mode = *(u8**)(sManager__8JUTVideo + 4);
                u16 w = *(u16*)(mode + 4);
                u16 h = *(u16*)(mode + 6);
                p = *(u8**)(lbl_8053AB10 + 0x20);
                halfW = (int)(w - 0x16d) / 2;
                halfH = (int)(h - 0x105) / 2;
                *(s32*)(p + 0x22c) = v;
                *(s32*)(p + 0x238) = halfW;
                *(s32*)(p + 0x23c) = halfH;
                *(s32*)(p + 0x240) = 0x16d;
                *(s32*)(p + 0x244) = 0x105;
                *(s32*)(p + 0x234) = 0;
            }
        } else {
            GetAreaManager();
            if (fn_802DCD0C() == 1) {
                param_1[0xe] = 0;
            }
            (((State_80441490*)param_1)->*lbl_804B19BC[param_1[0xe]])();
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

