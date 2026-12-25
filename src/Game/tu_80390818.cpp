#pragma optimization_level 3
// TU 0x80390818-0x80391ce4.
// Function bodies adapted from EverydaySimpleDev/FSA-Decomp (CC0), commit 09725c3.
// Remaining functions of this TU are not yet decompiled.
#include "types.h"

namespace JMessage {
struct TControl {
    void reset();
    bool setMessageCode(u16, u16);
    void* mVtbl;
    void* mBaseProcSeq;
    void* mBaseProcRender;
    u16 mMessageCode;
    u16 mMessageIndex;
    void* mResourceCache;
};
}

struct Tu80390818_Proc {
    u8 pad0[0x8];
    void* m08;
};

// ---- small accessors (0x80390818-0x80390EBC) ----
#include "Game/MessageWindowState.h"

struct Tu80390818_Mgr {
    u8 pad0[0x44];
    s32 m44;
    u8 pad48[0xE9 - 0x48];
    u8 mE9;
    u8 padEA[0xED - 0xEA];
    u8 mED;
    u8 padEE[0x110 - 0xEE];
    s32 m110;
};
extern Tu80390818_Mgr* gMsgMgr;

extern "C" s32 fn_80390818(Tu80390818* t) {
    s32 r = 0;
    switch (t->m24) {
    case 1: case 2: case 3: case 4: case 5:
        r = 2;
        break;
    case 6: case 7: case 8:
        r = 1;
        break;
    }
    return r;
}

extern "C" s32 fn_80390850(Tu80390818* t) {
    s32 r = -1;
    switch (t->m24) {
    case 1: case 2: case 3: case 4: case 5:
        r = t->m4C->m174;
        break;
    case 6: case 7: case 8:
        r = t->m48->m174;
        break;
    }
    return r;
}

extern "C" u8 fn_80390894(Tu80390818* t, s32 i) {
    if (t->m24 == 5) {
        return t->m4C->m3B2[i];
    }
    if (t->m24 == 8) {
        return t->m48->m3B2[i];
    }
    return 0;
}

struct Tu80390818_Game {
    u8 pad0[0x4C];
    s32 mode;
    u8 pad50[0x7F - 0x50];
    u8 b7F;
};
extern Tu80390818_Game* lbl_8053AAF8;

static inline bool Tu80390818_inModeA(Tu80390818_Game* g) {
    bool r = false;
    if (g->mode == 7 || g->mode == 8 || g->mode == 9 || g->mode == 0x16 || g->mode == 10 || g->mode == 11) {
        r = true;
    }
    return r;
}
static inline bool Tu80390818_inModeB(Tu80390818_Game* g) {
    bool r = false;
    if (g->mode == 7 || g->mode == 8 || g->mode == 9 || g->mode == 0x16 || g->mode == 10 || g->mode == 11 || g->mode == 12) {
        r = true;
    }
    return r;
}
static inline bool Tu80390818_isShared() {
    Tu80390818_Game* g = lbl_8053AAF8;
    if (g->b7F) {
        return Tu80390818_inModeA(g) != 0;
    } else {
        return Tu80390818_inModeB(g) != 0;
    }
}

extern "C" void* GetActorPool(void);
extern "C" u8* ActorPool_GetByHandle(void* mgr, s32 id);
extern "C" u8 fn_802EB27C(u8* actor);

static inline u8* Tu80390818_getActor(s32 id) {
    return ActorPool_GetByHandle(GetActorPool(), id);
}

static inline bool Tu80390818_isSharedMode() {
    Tu80390818_Game* g = lbl_8053AAF8;
    return g->b7F
        ? (u8)(g->mode == 7 || g->mode == 8 || g->mode == 9 || g->mode == 0x16 || g->mode == 10 || g->mode == 11) != 0
        : (u8)(g->mode == 7 || g->mode == 8 || g->mode == 9 || g->mode == 0x16 || g->mode == 10 || g->mode == 11 || g->mode == 12) != 0;
}

static inline void Tu80390818_releaseActor(s32 id) {
    if (Tu80390818_isSharedMode() == true) {
        u8* a = ActorPool_GetByHandle(GetActorPool(), id);
        if (a != 0 && *(u32*)(a + 0x1A0) == 'TKRA') {
            fn_802EB27C(a);
        }
    }
}

static inline bool Tu80390818_modeA(const Tu80390818_Game* g) {
    return g->mode == 7 || g->mode == 8 || g->mode == 9 || g->mode == 0x16 || g->mode == 10 || g->mode == 11;
}
static inline bool Tu80390818_modeB(const Tu80390818_Game* g) {
    return g->mode == 7 || g->mode == 8 || g->mode == 9 || g->mode == 0x16 || g->mode == 10 || g->mode == 11 || g->mode == 12;
}
static inline bool Tu80390818_shared2() {
    if (lbl_8053AAF8->b7F) {
        return Tu80390818_modeA(lbl_8053AAF8) != 0;
    }
    return Tu80390818_modeB(lbl_8053AAF8) != 0;
}
static inline void Tu80390818_release2(s32 id) {
    if (Tu80390818_shared2() == true) {
        u8* a = ActorPool_GetByHandle(GetActorPool(), id);
        if (a != 0 && *(u32*)(a + 0x1A0) == 'TKRA') {
            fn_802EB27C(a);
        }
    }
}

static inline void Tu80390818_resetState(Tu80390818* t) {
    t->m08 = 0;
    t->m20 = 0;
    t->m24 = 0;
    t->m25 = t->m24;
    t->m26 = 0;
    t->m41 = 0;
    t->m40 = 1;
    t->m28 = 0;
    t->m10 = 0;
    t->m14 = 0;
    t->m42 = 0;
    t->m43 = 0;
    t->m3C = 0;
    t->m3E = 0;
    t->m34 = 0;
    t->m38 = 0;
    t->m30 = -1;
    t->m50 = 0.0f;
    t->m54 = 0.0f;
    t->m58 = 0.0f;
    t->m44 = 0;
    if (gMsgMgr->mED != 0 && t->m18 == gMsgMgr->m110) {
        gMsgMgr->mED = 0;
    }
}

static inline s32 Tu80390818_getHandle(Tu80390818_Sub* s, s32 i) {
    return s->m180[i];
}
static inline void Tu80390818_clearHandle(Tu80390818_Sub* s, s32 i) {
    s->m180[i] = -1;
}
static inline u8 Tu80390818_mA(Tu80390818_Game* g) {
    return g->mode == 7 || g->mode == 8 || g->mode == 9 || g->mode == 0x16 || g->mode == 10 || g->mode == 11;
}
static inline u8 Tu80390818_mB(Tu80390818_Game* g) {
    return g->mode == 7 || g->mode == 8 || g->mode == 9 || g->mode == 0x16 || g->mode == 10 || g->mode == 11 || g->mode == 12;
}
static inline bool Tu80390818_s1() {
    Tu80390818_Game* g = lbl_8053AAF8;
    if (g->b7F) {
        return Tu80390818_mA(g);
    }
    return Tu80390818_mB(g);
}
static inline bool Tu80390818_s2() {
    return lbl_8053AAF8->b7F ? Tu80390818_mA(lbl_8053AAF8) : Tu80390818_mB(lbl_8053AAF8);
}
static inline bool Tu80390818_s3() {
    bool r;
    if (lbl_8053AAF8->b7F) {
        r = Tu80390818_mA(lbl_8053AAF8);
    } else {
        r = Tu80390818_mB(lbl_8053AAF8);
    }
    return r;
}
static inline bool Tu80390818_s4(Tu80390818_Game* g) {
    if (g->b7F) {
        return (u8)(g->mode == 7 || g->mode == 8 || g->mode == 9 || g->mode == 0x16 || g->mode == 10 || g->mode == 11);
    }
    return (u8)(g->mode == 7 || g->mode == 8 || g->mode == 9 || g->mode == 0x16 || g->mode == 10 || g->mode == 11 || g->mode == 12);
}
static inline u8 Tu80390818_s5(Tu80390818_Game* g) {
    if (g->b7F) {
        return Tu80390818_mA(g) != 0;
    }
    return Tu80390818_mB(g) != 0;
}
static inline s32 Tu80390818_isFree(s32 id) {
    if (Tu80390818_isShared() == true) {
        u8* a = Tu80390818_getActor(id);
        if (a != 0 && *(u32*)(a + 0x1A0) == 'TKRA' && !fn_802EB27C(a)) {
            return 0;
        }
    }
    return 1;
}
static inline u8* Tu80390818_findActor(s32 id) {
    s32 handle = id;
    return ActorPool_GetByHandle(GetActorPool(), handle);
}
static inline u8* Tu80390818_actorAt(Tu80390818_Sub* s, s32 id) {
    return Tu80390818_getActor(id);
}
static inline s32 Tu80390818_clearAll(Tu80390818* t) {
    for (s32 i = 0; i < 4; i++) {
        s32 id = Tu80390818_getHandle(t->m48, i);
        if (id >= 0) {
            if (Tu80390818_isShared() == true) {
                u8* a = Tu80390818_getActor(id);
                if (a != 0 && *(u32*)(a + 0x1A0) == 'TKRA' && !fn_802EB27C(a)) {
                    return 0;
                }
            }
            Tu80390818_clearHandle(t->m48, i);
        }
        id = Tu80390818_getHandle(t->m4C, i);
        if (id >= 0) {
            if (Tu80390818_isShared() == true) {
                u8* a = Tu80390818_getActor(id);
                if (a != 0 && *(u32*)(a + 0x1A0) == 'TKRA' && !fn_802EB27C(a)) {
                    return 0;
                }
            }
            Tu80390818_clearHandle(t->m4C, i);
        }
    }
    return 1;
}

extern "C" s32 fn_803908D0(Tu80390818* t) {
    s32 id;
    s32 i;
    for (i = 0; i < 4; i++) {
        id = t->m48->m180[i];
        if (id >= 0) {
            if (Tu80390818_s1() == true) {
                u8* a = Tu80390818_getActor(id);
                if (a != 0 && *(u32*)(a + 0x1A0) == 'TKRA' && !fn_802EB27C(a)) {
                    return 0;
                }
            }
            t->m48->m180[i] = -1;
        }
        id = t->m4C->m180[i];
        if (id >= 0) {
            if (Tu80390818_s1() == true) {
                u8* a = Tu80390818_getActor(id);
                if (a != 0 && *(u32*)(a + 0x1A0) == 'TKRA' && !fn_802EB27C(a)) {
                    return 0;
                }
            }
            t->m4C->m180[i] = -1;
        }
    }
    return 1;
}
extern "C" void fn_80390B64(Tu80390818* t) {
    if (t->m24 == 5) {
        Tu80390818_Sub* p = t->m4C;
        p->m19E = 0xFF;
        p->m19F = 1;
    } else if (t->m24 == 8) {
        Tu80390818_Sub* p = t->m48;
        p->m19E = 0xFF;
        p->m19F = 1;
    }
}

extern "C" u8 fn_80390BA8(Tu80390818* t) {
    if (t->m24 == 5) {
        return t->m4C->m19E;
    }
    if (t->m24 == 8) {
        return t->m48->m19E;
    }
    return 0xFF;
}

extern "C" s32 fn_80390BDC(Tu80390818* t) {
    if (t->m24 == 5) {
        Tu80390818_Sub* p = t->m4C;
        if (p->m150 != 0) {
            p->m150--;
        }
        return p->m150;
    }
    if (t->m24 == 8) {
        Tu80390818_Sub* p = t->m48;
        if (p->m150 != 0) {
            p->m150--;
        }
        return p->m150;
    }
    return 0;
}

extern "C" s32 fn_80390C38(Tu80390818* t) {
    if (t->m24 == 5) {
        return t->m4C->m148;
    }
    if (t->m24 == 8) {
        return t->m48->m148;
    }
    return -1;
}

static inline u16 Tu80390818_read16(u8* p) {
    return (p[0] << 8) | (p[1] & 0xff);
}

extern "C" u16 fn_80390C6C(Tu80390818* t) {
    if (t->m24 == 3) {
        switch (t->m41) {
        case 0:
            t->m26 = Tu80390818_read16(t->m0C);
            t->m41 = 1;
            t->m10 = 2;
            t->m14 = 0;
            t->m43++;
            t->m0C++;
            t->m0C++;
            break;
        case 1:
            if (t->m28 & 1) {
                t->m26 = 0xFFFC;
                t->m41 = 2;
                t->m43++;
                break;
            }
            t->m41 = 2;
        case 2:
            t->m26 = Tu80390818_read16(t->m0C);
            if (t->m26 == 0xFFF0) {
                t->m10 += 2;
                t->m14++;
                t->m0C++;
                t->m0C++;
            } else if (t->m26 == 0xFFFE) {
                t->m41 = 3;
                t->m40 = t->m4C->m3AF;
            } else {
                t->m10 += 2;
                t->m0C++;
                t->m0C++;
            }
            if (t->m10 >= t->m4C->m14->m2D0) {
                t->m41 = 3;
                t->m40 = t->m4C->m3AF;
            }
            t->m43++;
            break;
        case 3:
            t->m24 = 4;
            t->m26 = 0xFFFE;
            t->m41 = 0;
            t->m43++;
            break;
        }
    } else {
        t->m26 = 0;
    }
    return t->m26;
}

extern "C" s32 fn_80390E40(Tu80390818* t, s32 v, u8 force) {
    if (t->m24 == 0 || force) {
        t->m20 = v;
        return 1;
    }
    return 0;
}

extern "C" void fn_80394690(Tu80390818_Sub*);
extern "C" void fn_8039499C(Tu80390818_Sub*, u8);
extern "C" void fn_803A2F74(void*);
extern "C" void fn_80396F94(Tu80390818_Sub*);
extern "C" void fn_80396884(Tu80390818_Sub*);
extern "C" void fn_803944EC(Tu80390818_Sub*, f32);
extern u8 lbl_8053AD04[8];
extern u8 lbl_8050DB0C[];
extern f32 lbl_80543168;

struct Tu80390818_Vec {
    f32 x;
    f32 y;
    f32 z;
};
struct Tu80390818_Inner {
    u8 pad0[0x179];
    u8 m179;
    u8 pad17A;
    u8 m17B;
};
struct Tu80390818_Top {
    u8 pad0[0x24];
    Tu80390818_Inner* m24;
};
extern Tu80390818_Top* lbl_8053AB10;

extern "C" void fn_80390E68(Tu80390818* t) {
    u8 b = 0;
    if ((t->m28 >> 1) & 1) {
        if (t->m28 & 0x40) {
            fn_80394690(t->m48);
        } else {
            if (t->m28 & 0x2000) {
                b = 1;
            }
            fn_8039499C(t->m48, b);
        }
    }
}

#include "JSystem/JGeometry/Vec.h"

static inline void Tu80390818_reset(Tu80390818_Sub* s, u8 kind) {
    s->m08->reset();
    JMessage::TControl* c = s->m08;
    if (c->mBaseProcSeq != 0) ((Tu80390818_Proc*)c->mBaseProcSeq)->m08 = 0;
    if (c->mBaseProcRender != 0) ((Tu80390818_Proc*)c->mBaseProcRender)->m08 = 0;
    c->mResourceCache = 0;
    s->m1A2 = kind;
}

static inline void Tu80390818_setMessage(Tu80390818_Sub* s, const u32 code, const JGeometry::TVec3<f32> pos, const JGeometry::TVec3<f32> anchor) {
    s->m14C = code;
    JMessage::TControl* control = s->m08;
    control->setMessageCode((u16)(code >> 16), (u16)code);
    JGeometry::setTVec3f(&pos.x, s->m98);
    s->mA4[0] = anchor.x;
    s->mA4[1] = anchor.y;
    s->mA4[2] = anchor.z;
}

// Advances TV and GBA message windows and records their current text and choice state.
extern "C" void MsgSub_Update(Tu80390818* message) {
    switch (message->state) {
    case MESSAGE_WINDOW_IDLE:
        message->flags &= ~MESSAGE_WINDOW_TV_VISIBLE;
        break;
    case MESSAGE_WINDOW_GBA_OPEN: {
        message->textReadCount = 0;
        message->selectedChoice = -1;
        message->gbaWindow->useGba = 1;
        message->gbaWindow->m190 = message->m3C;
        message->gbaWindow->m192 = message->m3E;
        message->gbaWindow->m178 = message->m34;
        message->gbaWindow->m17C = message->m38;
        Tu80390818_reset(message->gbaWindow, 0);
        message->windowType = 2;
        Tu80390818_setMessage(message->gbaWindow, message->messageCode, *(JGeometry::TVec3<f32>*)&message->positionX, *(JGeometry::TVec3<f32>*)&message->positionX);
        message->state = MESSAGE_WINDOW_GBA_PREPARE;
        break;
    }
    case MESSAGE_WINDOW_GBA_PREPARE:
        if (message->previousState == MESSAGE_WINDOW_GBA_ACTIVE) {
            fn_803A2F74(message->gbaWindow->messageProcessor);
        }
        fn_80396F94(message->gbaWindow);
        fn_8039499C(message->gbaWindow, 0);
        message->state = message->gbaWindow->nextState;
        message->textCursor = &message->gbaWindow->renderedText;
        break;
    case MESSAGE_WINDOW_GBA_READ_TEXT:
        message->selectedChoice = message->gbaWindow->selectedChoice;
        break;
    case MESSAGE_WINDOW_GBA_WAIT:
        message->selectedChoice = message->gbaWindow->selectedChoice;
        if (lbl_8053AD04[message->playerIndex] != 0) {
            message->textReadCount = 0;
            message->state = MESSAGE_WINDOW_GBA_ACTIVE;
        }
        break;
    case MESSAGE_WINDOW_GBA_ACTIVE:
        fn_80396884(message->gbaWindow);
        message->selectedChoice = message->gbaWindow->selectedChoice;
        break;
    case MESSAGE_WINDOW_TV_OPEN: {
        Tu80390818_Vec anchor;
        u8 layout;
        if (message->flags & MESSAGE_WINDOW_USE_CONFIGURED_SCALE) {
            fn_803944EC(message->tvWindow, *(f32*)(lbl_8050DB0C + 0x38));
        } else {
            fn_803944EC(message->tvWindow, lbl_80543168);
        }
        message->selectedChoice = -1;
        message->tvWindow->useGba = 0;
        message->tvWindow->m190 = message->m3C;
        message->tvWindow->m192 = message->m3E;
        message->tvWindow->m178 = message->m34;
        message->tvWindow->m17C = message->m38;
        message->windowType = 1;
        layout = 0;
        if ((message->flags >> MESSAGE_WINDOW_LAYOUT_1_SHIFT) & 1) {
            layout = 1;
        } else if (message->flags & MESSAGE_WINDOW_LAYOUT_2) {
            layout = 2;
        }
        Tu80390818_reset(message->tvWindow, layout);
        {
            s32 speakerHandle = message->speakerHandle;
            if (speakerHandle != -1) {
                u8* speaker = ActorPool_GetByHandle(GetActorPool(), speakerHandle);
                if (speaker != 0) anchor = *(Tu80390818_Vec*)(speaker + 0xc);
                else anchor = *(Tu80390818_Vec*)&message->positionX;
                Tu80390818_setMessage(message->tvWindow, message->messageCode, *(JGeometry::TVec3<f32>*)&message->positionX, *(JGeometry::TVec3<f32>*)&anchor);
            } else {
                Tu80390818_setMessage(message->tvWindow, message->messageCode, *(JGeometry::TVec3<f32>*)&message->positionX, *(JGeometry::TVec3<f32>*)&message->positionX);
            }
        }
        message->state = MESSAGE_WINDOW_TV_PREPARE;
        break;
    }
    case MESSAGE_WINDOW_TV_PREPARE:
        message->tvWindow->nextState = MESSAGE_WINDOW_TV_PREPARE;
        fn_80396F94(message->tvWindow);
        message->flags |= MESSAGE_WINDOW_TV_VISIBLE;
        message->state = message->tvWindow->nextState;
        if (message->state == MESSAGE_WINDOW_TV_ACTIVE) {
            message->messageResult = message->tvWindow->messageResult;
        }
        break;
    case MESSAGE_WINDOW_TV_ACTIVE:
        fn_80396F94(message->tvWindow);
        message->flags |= MESSAGE_WINDOW_TV_VISIBLE;
        message->messageResult = message->tvWindow->messageResult;
        message->selectedChoice = message->tvWindow->selectedChoice;
        break;
    }
    if ((u32)gMsgMgr->m44 == 0) {
        if ((message->tvWindow->m3B1 != 0 || message->gbaWindow->m3B1 != 0) && message->state == MESSAGE_WINDOW_IDLE) {
            message->tvWindow->m3B1 = 0;
            message->gbaWindow->m3B1 = 0;
            gMsgMgr->mE9 = 1;
        }
    }
    message->previousState = message->state;
    if (message->state == MESSAGE_WINDOW_TV_OPEN || message->state == MESSAGE_WINDOW_TV_PREPARE || message->state == MESSAGE_WINDOW_TV_ACTIVE) {
        if (lbl_8053AB10->m24->m179 == 0) {
            lbl_8053AB10->m24->m17B = 1;
        }
    }
}

#pragma optimization_level 3
#pragma opt_strength_reduction off
extern "C" void fn_803913E0(Tu80390818* t) {
    s32 i;
    t->m08 = 0;
    t->m25 = 0;
    t->m26 = 0;
    t->m41 = 0;
    t->m40 = 1;
    t->m10 = 0;
    t->m14 = 0;
    t->m42 = 0;
    t->m43 = 0;
    i = 0;
    do {
        s32 id = t->m48->m180[i];
        if (id >= 0) {
            if (Tu80390818_isShared() == true) {
                u8* a = ActorPool_GetByHandle(GetActorPool(), id);
                if (a != 0 && *(u32*)(a + 0x1A0) == 'TKRA') {
                    fn_802EB27C(a);
                }
            }
            t->m48->m180[i] = -1;
        }
        id = t->m4C->m180[i];
        if (id >= 0) {
            if (Tu80390818_isShared() == true) {
                u8* a = ActorPool_GetByHandle(GetActorPool(), id);
                if (a != 0 && *(u32*)(a + 0x1A0) == 'TKRA') {
                    fn_802EB27C(a);
                }
            }
            t->m4C->m180[i] = -1;
        }
        i++;
    } while (i < 4);
}
#pragma optimization_level 4
#pragma opt_strength_reduction on
extern "C" void fn_80391678(Tu80390818* t) {
    s32 id;
    s32 i;
    t->m08 = 0;
    t->m20 = 0;
    t->m24 = 0;
    t->m25 = t->m24;
    t->m26 = 0;
    t->m41 = 0;
    t->m40 = 1;
    t->m28 = 0;
    t->m10 = 0;
    t->m14 = 0;
    t->m42 = 0;
    t->m43 = 0;
    t->m3C = 0;
    t->m3E = 0;
    t->m34 = 0;
    t->m38 = 0;
    t->m30 = -1;
    t->m50 = 0.0f;
    t->m54 = 0.0f;
    t->m58 = 0.0f;
    t->m44 = 0;
    if (gMsgMgr->mED != 0 && t->m18 == gMsgMgr->m110) {
        gMsgMgr->mED = 0;
    }
    for (i = 0; i < 4; i++) {
        id = t->m48->m180[i];
        if (id >= 0) {
            Tu80390818_release2(id);
            t->m48->m180[i] = -1;
        }
        id = t->m4C->m180[i];
        if (id >= 0) {
            Tu80390818_release2(id);
            t->m4C->m180[i] = -1;
        }
    }
}
#pragma optimization_level 3
#pragma opt_strength_reduction off
// ---- from src/Game/Dtor_lbl804AF490_80391974.cpp ----
// fn_80391974 - actor@lbl_804AF490: destructor. Reinstalls the base
// vtable, calls own virtual slot 0 (byte offset 0x8) on this->0x48 and
// this->0x4c if set, clearing each afterward, then conditionally
// forwards to __dl__FPv. See
// [[reference_fsa_virtual_dispatch_codegen_trick]] for why this calls
// through a real `virtual` member rather than a manual cast.
extern "C" void __dl__FPv(void* this_);
extern void* lbl_804AF490[];

struct Slot0 {
    virtual void slot0(s32 arg);
};

extern "C" void* fn_80391974(void* this_, s16 flag) {
    if (this_ != 0) {
        *(void**)this_ = lbl_804AF490;
        void* p1 = *(void**)((char*)this_ + 0x48);
        if (p1 != 0) {
            ((Slot0*)p1)->slot0(1);
        }
        *(void**)((char*)this_ + 0x48) = 0;
        void* p2 = *(void**)((char*)this_ + 0x4c);
        if (p2 != 0) {
            ((Slot0*)p2)->slot0(1);
        }
        *(void**)((char*)this_ + 0x4c) = 0;
        if (flag > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

// ---- from src/Game/fn_80391A1C_ctor.cpp ----
class ArchiveHolder_803973E8 {
public:
    ArchiveHolder_803973E8(void* owner, s32 val, const char* name);
private:
    unsigned char pad[0x3c4];
};

extern void* lbl_804AF490[];
extern char lbl_804756D8[];
extern char lbl_804756F4[];

extern "C" void* __ct__6MsgSubFl(void* this_, s32 param2) {
    char* p = (char*)this_;
    *(void**)p = lbl_804AF490;
    *(s32*)(p + 0x18) = param2;
    ArchiveHolder_803973E8* obj1 = new ArchiveHolder_803973E8(this_, *(s32*)(p + 0x18), lbl_804756D8);
    *(ArchiveHolder_803973E8**)(p + 0x48) = obj1;
    ArchiveHolder_803973E8* obj2 = new ArchiveHolder_803973E8(this_, *(s32*)(p + 0x18), lbl_804756F4);
    *(ArchiveHolder_803973E8**)(p + 0x4c) = obj2;
    *(char*)(p + 0x44) = 0;
    *(s32*)(p + 0x1c) = 1;
    return this_;
}

#include "JSystem/JAudio/JASFakeMatchFSA.h"
