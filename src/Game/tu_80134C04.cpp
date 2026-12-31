// tu_80134C04: .text 0x80134C04-0x80139BE8
// Function bodies adapted from EverydaySimpleDev/FSA-Decomp (CC0).
#include "Game/RegionalOffsets.h"
#include "types.h"
#include "JSystem/JKernel/JKRHeap.h"
#include "Game/GameContext.h"
#include "JSystem/JGeometry/Box.h"
#include "JSystem/J3D/J3DSys.h"
#include "JSystem/JFramework/JFWDisplay.h"
#include "JSystem/J2D/J2DPicture.h"
#include "JSystem/JMath/JMath.h"

extern "C" void fn_80139BE8(void* p);
extern "C" void* GameSystems_Create(void* p, void* heap);
extern "C" void fn_8013A1A4(void* p);
extern "C" void* fn_8037A8D4(void* p);
extern "C" void* fn_803A59E0(void* p);
#if defined(VERSION_G4SP01)
enum { Mode1Size = 0x16c, MsgMgrSize = 0x164 };
#else
enum { Mode1Size = 0x158, MsgMgrSize = 0x158 };
#endif
extern "C" void* fn_803DFF40(void* p);
extern "C" void* fn_803D0264(void* p);
extern "C" void* __ct__13Menu_803A8884Fv(void* p);
extern "C" void* __ct__13Menu_8039027CFv(void* p);
extern "C" void fn_8013BE04(void*);
extern "C" void* GetAreaManager(void);
extern "C" void fn_80139958(void);
extern u32 lbl_804652F0[];
extern void* lbl_8053AD80;
extern u8 gSaveSlots[];
extern "C" void fn_80158B3C(void*);
extern "C" void fn_80390088(void*);
extern "C" void fn_80458F04(void*, u32);
extern "C" void Sound_StartBgm(void*, u32, s32, u8);
struct TuOwnedObject {
    virtual ~TuOwnedObject();
};

struct TuStateObject {
    u32 unk0;
    u8 state;
    u8 pad5[3];
    virtual void v0(s32 flags);
    virtual void v1();
    virtual void v2(s32 flags);
};

struct TuVtable7 {
    virtual void v0(s32 flags);
    virtual void v1();
    virtual void v2(s32 flags);
};

// ---- from Game/oscluster_80134dc0.cpp

extern "C" {

// fn_80134DC0(this) - a byte-flag toggle: this->0x86 = !this->0x86.
void fn_80134DC0(void* thisPtr)
{
    char* t = (char*)thisPtr;
    if (*(u8*)(t + 0x86) == 0) {
        *(u8*)(t + 0x86) = 1;
    } else {
        *(u8*)(t + 0x86) = 0;
    }
}

} // extern "C"

// ---- from Game/DiscErrorStateSetter_80134DE4.cpp

extern "C" void* fn_8008E328(s32 p1);
extern "C" void fn_8008E1FC(void* p1, void* p2, s32 p3, s32 p4);

extern u8 gGameSharedState[];
extern u8 lbl_8049ED88[];

// fn_80134DE4(this, code, param) - a "set disc-error/status code" method.
// No-op if the boot-config struct's byte (gGameSharedState->0x246, the SAME
// struct main() itself reads/writes) is 0. Otherwise re-fetches the DVD
// drive status object (fn_8008E328) and dispatches on `code`: 1-4 set a
// fixed retry-wait timer; 5-9 display a disc-error message string via
// fn_8008E1FC (each code picks a different message-table entry) then set
// a follow-up code; 10 uses `param` (or a default); anything else stores
// `code` verbatim.
extern "C" void fn_80134DE4(void* this_, s32 code, s32 param) {
    char* t = (char*)this_;
    u8* msgTable = lbl_8049ED88;
    if (*(u8*)(gGameSharedState + 0x246) == 0) {
        return;
    }

    char* drive = (char*)fn_8008E328(0);
    *(s32*)(t + GAME_CONTEXT_OFFSET(0x10c)) = 0;

    if (code == 1) {
        *(s32*)(t + GAME_CONTEXT_OFFSET(0x108)) = 0x1e;
    } else if (code == 2) {
        *(s32*)(t + GAME_CONTEXT_OFFSET(0x108)) = 0x3c;
    } else if (code == 3) {
        *(s32*)(t + GAME_CONTEXT_OFFSET(0x108)) = 0x5a;
    } else if (code == 4) {
        *(s32*)(t + GAME_CONTEXT_OFFSET(0x108)) = 0x78;
    } else if (code == 5) {
        fn_8008E1FC(drive + 0x68, msgTable + 0xd0, 0, 0x3c);
        *(s32*)(t + GAME_CONTEXT_OFFSET(0x10c)) = 1;
        *(s32*)(t + GAME_CONTEXT_OFFSET(0x108)) = 0x41a;
    } else if (code == 6) {
        fn_8008E1FC(drive + 0x68, msgTable + 0x158, 0, 0x3c);
        *(s32*)(t + GAME_CONTEXT_OFFSET(0x10c)) = 1;
        *(s32*)(t + GAME_CONTEXT_OFFSET(0x108)) = 0x5b;
    } else if (code == 7) {
        fn_8008E1FC(drive + 0x68, msgTable + 0x168, 0, 0x3c);
        *(s32*)(t + GAME_CONTEXT_OFFSET(0x10c)) = 1;
        *(s32*)(t + GAME_CONTEXT_OFFSET(0x108)) = 0x5b;
    } else if (code == 8) {
        fn_8008E1FC(drive + 0x68, msgTable + 0x178, 0, 0x3c);
        *(s32*)(t + GAME_CONTEXT_OFFSET(0x10c)) = 1;
        *(s32*)(t + GAME_CONTEXT_OFFSET(0x108)) = 0x5b;
    } else if (code == 9) {
        fn_8008E1FC(drive + 0x68, msgTable + 0x188, 0, 0x3c);
        *(s32*)(t + GAME_CONTEXT_OFFSET(0x10c)) = 1;
        *(s32*)(t + GAME_CONTEXT_OFFSET(0x108)) = 0x5b;
    } else if (code == 10) {
        s32 val10 = param;
        if (param == 0) {
            val10 = 0x78;
        }
        *(s32*)(t + GAME_CONTEXT_OFFSET(0x108)) = val10;
    } else {
        *(s32*)(t + GAME_CONTEXT_OFFSET(0x108)) = code;
    }
}

// ---- from Game/oscluster_80134fbc.cpp

extern "C" {

// fn_80134FBC(this, val) - trivial setter, this->0x96 = val.
// fn_80134FC4(this, val) - setter with a side effect: this->0x94 = val;
// if the new value isn't 1, also sets this->0x95 = 1 (a "changed away
// from mode 1" latch).
void fn_80134FBC(void* thisPtr, u8 val)
{
    *(u8*)((char*)thisPtr + 0x96) = val;
}

void fn_80134FC4(void* thisPtr, u8 val)
{
    char* t = (char*)thisPtr;
    *(u8*)(t + 0x94) = val;
    if (*(u8*)(t + 0x94) != 1) {
        *(u8*)(t + 0x95) = 1;
    }
}

} // extern "C"


// ---- small accessors ----
extern char* gGraphicsMgr;
extern char* gGameContext;
extern void* gSoundMgr;
extern "C" void fn_80458658(void*, s32);
extern "C" void fn_80021840(void);
extern "C" void fn_802AC8AC(void*, s32);
extern void* lbl_8053ACA0;
extern void* lbl_8053ACA8;

extern "C" void fn_80134CC0(void* this_, s32 v) { *(s32*)((char*)this_ + GAME_CONTEXT_OFFSET(0x108)) = v; }

extern "C" BOOL fn_80134CC8(char* this_) {
    bool ok;
    if (*(s32*)(this_ + 0x4c) == 0xb) {
        ok = TRUE;
    } else {
        ok = *(u8*)(this_ + 0x88) == 2;
    }
    if (ok) {
        return *(u8*)(*(char**)(gGraphicsMgr + 0x2c) + 0xc) == 0;
    }
    return FALSE;
}

extern "C" void fn_80134D14(void*, u8 v) { *(u8*)(gGameContext + 0x88) = v; }

extern "C" void fn_80134FE0(u8* this_, u8 v) {
    this_[0x94] = v;
    if (this_[0x94] == 1) {
        fn_80458658(gSoundMgr, this_[0x94]);
    } else {
        this_[0x95] = 1;
    }
}

// Lazily creates the object for game mode `mode` on the manager's heap (+0x98) if it doesn't exist yet;
// most are allocated in heap group 1 and stored in the manager's per-mode slot.
extern "C" void fn_80135020(char* this_, s32 mode) {
    switch (mode) {
    case 7:
        if (*(void**)(this_ + 4) == 0) {
            void* obj = operator new(0x38, *(JKRHeap**)(this_ + 0x98), 0);
            if (obj != 0) {
                obj = GameSystems_Create(obj, *(void**)(this_ + 0x98));
            }
            *(void**)(this_ + 4) = obj;
            fn_8013BE04(gGraphicsMgr);
            if (*(u8*)(gGameContext + 0x7f) != 0) {
                s32 areaB = *(s32*)(gGameSharedState + SHARED_STAGE_PART);
                s32 areaA = *(s32*)(gGameSharedState + SHARED_STAGE);
                char* areaMgr = (char*)GetAreaManager();
                *(s32*)(areaMgr + 4) = areaA;
                *(s32*)(areaMgr + 8) = areaB;
            } else {
                s32 areaB = *(s32*)(gGameSharedState + SHARED_STATE_OFFSET(0x12c));
                s32 areaA = *(s32*)(gGameSharedState + SHARED_STATE_OFFSET(0x128));
                char* areaMgr = (char*)GetAreaManager();
                *(s32*)(areaMgr + 4) = areaA;
                *(s32*)(areaMgr + 8) = areaB;
            }
            fn_8013A1A4(*(void**)(this_ + 4));
        }
        break;
    case 12:
        if (*(void**)(this_ + 0x1c) == 0) {
            u8 prevGroup = (*(JKRHeap**)(this_ + 0x98))->changeGroupID(1);
            void* obj = operator new(0x20, *(JKRHeap**)(this_ + 0x98), 0);
            if (obj != 0) {
                obj = fn_8037A8D4(obj);
            }
            *(void**)(this_ + 0x1c) = obj;
            (*(JKRHeap**)(this_ + 0x98))->changeGroupID(prevGroup);
            fn_80139958();
        }
        break;
    case 1:
        if (*(void**)(this_ + 0x20) == 0) {
            u8 prevGroup = (*(JKRHeap**)(this_ + 0x98))->changeGroupID(1);
            void* obj = operator new(Mode1Size, *(JKRHeap**)(this_ + 0x98), 0);
            if (obj != 0) {
                obj = fn_803A59E0(obj);
            }
            *(void**)(this_ + 0x20) = obj;
            (*(JKRHeap**)(this_ + 0x98))->changeGroupID(prevGroup);
            this_[0x87] = 0;
        }
        break;
    case 2:
    case 5:
        if (*(void**)(this_ + 0x28) == 0) {
            u8 prevGroup = (*(JKRHeap**)(this_ + 0x98))->changeGroupID(1);
            void* obj = operator new(0x120, *(JKRHeap**)(this_ + 0x98), 0);
            if (obj != 0) {
                obj = fn_803DFF40(obj);
            }
            *(void**)(this_ + 0x28) = obj;
            (*(JKRHeap**)(this_ + 0x98))->changeGroupID(prevGroup);
        }
        break;
    case 3:
        if (*(void**)(this_ + 0x24) == 0) {
            u8 prevGroup = (*(JKRHeap**)(this_ + 0x98))->changeGroupID(1);
            void* obj = operator new(0x1ac, *(JKRHeap**)(this_ + 0x98), 0);
            if (obj != 0) {
                obj = fn_803D0264(obj);
            }
            *(void**)(this_ + 0x24) = obj;
            (*(JKRHeap**)(this_ + 0x98))->changeGroupID(prevGroup);
        }
        break;
    case 4:
        if (*(void**)(this_ + 0x2c) == 0) {
            u8 prevGroup = (*(JKRHeap**)(this_ + 0x98))->changeGroupID(1);
            void* obj = operator new(0x10, *(JKRHeap**)(this_ + 0x98), 0);
            if (obj != 0) {
                obj = __ct__13Menu_803A8884Fv(obj);
            }
            *(void**)(this_ + 0x2c) = obj;
            (*(JKRHeap**)(this_ + 0x98))->changeGroupID(prevGroup);
        }
        break;
    case 6:
        if (*(void**)(this_ + 0x30) == 0) {
            u8 prevGroup = (*(JKRHeap**)(this_ + 0x98))->changeGroupID(1);
            void* obj = operator new(0x10, *(JKRHeap**)(this_ + 0x98), 0);
            if (obj != 0) {
                obj = __ct__13Menu_8039027CFv(obj);
            }
            *(void**)(this_ + 0x30) = obj;
            (*(JKRHeap**)(this_ + 0x98))->changeGroupID(prevGroup);
        }
        break;
    }
}

extern "C" void fn_801352F4(char* this_, s32 which) {
    switch (which) {
    case 7:
        if (*(void**)(this_ + 4) != 0) {
            fn_80139BE8(*(void**)(this_ + 4));
            if (*(TuVtable7**)(this_ + 4) != 0) {
                (*(TuVtable7**)(this_ + 4))->v0(1);
            }
            *(void**)(this_ + 4) = 0;
        }
        break;
    case 12:
        if (*(TuVtable7**)(this_ + 0x1c) != 0) {
            if (*(TuVtable7**)(this_ + 0x1c) != 0) {
                (*(TuVtable7**)(this_ + 0x1c))->v0(1);
            }
            *(void**)(this_ + 0x1c) = 0;
        }
        break;
    case 1:
        if (*(TuVtable7**)(this_ + 0x20) != 0) {
            if (*(TuVtable7**)(this_ + 0x20) != 0) {
                (*(TuVtable7**)(this_ + 0x20))->v0(1);
            }
            *(void**)(this_ + 0x20) = 0;
        }
        break;
    case 2:
    case 5:
        if (*(TuVtable7**)(this_ + 0x28) != 0) {
            if (*(TuVtable7**)(this_ + 0x28) != 0) {
                (*(TuVtable7**)(this_ + 0x28))->v0(1);
            }
            *(void**)(this_ + 0x28) = 0;
        }
        break;
    case 3:
        if (*(TuVtable7**)(this_ + 0x24) != 0) {
            if (*(TuVtable7**)(this_ + 0x24) != 0) {
                (*(TuVtable7**)(this_ + 0x24))->v0(1);
            }
            *(void**)(this_ + 0x24) = 0;
        }
        break;
    case 4:
        if (*(TuVtable7**)(this_ + 0x2c) != 0) {
            if (*(TuVtable7**)(this_ + 0x2c) != 0) {
                (*(TuVtable7**)(this_ + 0x2c))->v0(1);
            }
            *(void**)(this_ + 0x2c) = 0;
        }
        break;
    case 6:
        if (*(TuVtable7**)(this_ + 0x30) != 0) {
            if (*(TuVtable7**)(this_ + 0x30) != 0) {
                (*(TuVtable7**)(this_ + 0x30))->v0(1);
            }
            *(void**)(this_ + 0x30) = 0;
        }
        break;
    }
}

extern "C" void OSReport(const char* fmt, ...);
extern "C" void* ArchiveLoader_Request(const char* name, s32 a, void* heap);
extern f32 lbl_8053CD50;

static inline void tu80134_heapReport(char* this_, const char* fmt) {
    f32 t = (s32)(*(JKRHeap**)(this_ + 0x98))->getTotalFreeSize();
    f32 total = t * lbl_8053CD50;
    f32 f = (s32)(*(JKRHeap**)(this_ + 0x98))->getFreeSize();
    OSReport(fmt, f * lbl_8053CD50, total);
}

static inline void* tu80134_load(const char* name) {
    return ArchiveLoader_Request(name, 0, *(void**)(gGameSharedState + 8));
}

static inline u32 tu80134SoundID(const s32 st) {
    const u32* table = lbl_804652F0;
    return table[st];
}

static inline void tu80134PlayTransition(char* const this_) {
u32 uVar1 = *(u32*)((char*)GetAreaManager() + 0x1328c);
                    s32 st = *(s32*)((char*)GetAreaManager() + 0x34);
                    if (st != 0x11) {
                        if (*(u8*)(gGameContext + 0x7f) == 1) {
                            if (st == 0x14 || st == 0x1e) {
                                fn_80458F04(*(void**)(this_ + GAME_CONTEXT_OFFSET(0xa0)), tu80134SoundID(st));
                            } else {
                                u32 id = tu80134SoundID(st);
                                Sound_StartBgm(*(void**)(this_ + GAME_CONTEXT_OFFSET(0xa0)), id, 0, (u8)uVar1);
                                char* manager = (char*)GetAreaManager();
                                *(u32*)(manager + 0x1328c) = uVar1 + 1;
                            }
                         } else if (st != 0x19) {
                            if (*(u8*)(this_ + 0x86) == 0) {
                                Sound_StartBgm(*(void**)(this_ + GAME_CONTEXT_OFFSET(0xa0)), 0x1000004, 0, 0);
                            } else {
                                Sound_StartBgm(*(void**)(this_ + GAME_CONTEXT_OFFSET(0xa0)), 0x100000d, 0, 0);
                            }
                        } else {
                            Sound_StartBgm(*(void**)(this_ + GAME_CONTEXT_OFFSET(0xa0)), 0x1000019, 0, 0);
                        }
                    }
}

extern "C" void fn_80135494(char* game, s32 command) {
    // Wait for the required requests to finish before committing the pending game state.
    enum {
        currentState = 0x4c, pendingState = 0x50, transitionDelay = 0x7c,
        primaryRequest = GAME_CONTEXT_OFFSET(0xac), secondaryRequest = GAME_CONTEXT_OFFSET(0xb0)
    };
    u8 processedRequests = 0;
    if ((command == 2 && *(s32*)(game + currentState) != 2 && *(s32*)(game + currentState) != 5) ||
        (command == 5 && *(s32*)(game + currentState) != 2 && *(s32*)(game + currentState) != 5) ||
        (u32)(command - 3) <= 1 || command == 6 || (command == 7 && *(u32*)(game + 4) == 0)) {
        char* request = *(char**)(game + primaryRequest);
        if (*(u8*)(request + 4) != 1) {
            return;
        }
        if (*(char**)(game + secondaryRequest) != 0 && *(u8*)(*(char**)(game + secondaryRequest) + 4) != 1) {
            return;
        }
        switch (command) {
        case 7:
            *(s32*)(gGameSharedState + SHARED_SCENE_ARCHIVE) = *(s32*)(request + 0x14);
            *(s32*)(gGameSharedState + SHARED_STATE_OFFSET(0x4c)) = *(s32*)(*(char**)(game + secondaryRequest) + 0x14);
            fn_80135020(game, 7);
            break;
        case 2:
        case 5:
            if (*(s32*)(game + currentState) != 2 && *(s32*)(game + currentState) != 5) {
                *(s32*)(gGameSharedState + SHARED_STATE_OFFSET(0x2c)) = *(s32*)(request + 0x14);
                fn_80135020(game, 2);
            }
            break;
        case 3:
            *(s32*)(gGameSharedState + SHARED_STATE_OFFSET(0x30)) = *(s32*)(request + 0x14);
            fn_80135020(game, 3);
            break;
        case 4:
            *(s32*)(gGameSharedState + SHARED_STATE_OFFSET(0x28)) = *(s32*)(request + 0x14);
            fn_80135020(game, 4);
            break;
        case 6:
            *(s32*)(gGameSharedState + SHARED_STATE_OFFSET(0x34)) = *(s32*)(request + 0x14);
            fn_80135020(game, 6);
            fn_80390088(lbl_8053AD80);
            break;
        }
        request = *(char**)(game + primaryRequest);
        if (request != 0) {
            ((TuStateObject*)request)->v0(1);
        }
        request = *(char**)(game + secondaryRequest);
        if (request != 0) {
            ((TuStateObject*)request)->v0(1);
        }
        processedRequests = 1;
    } else if (command == 0xc && gGameSharedState[SHARED_FLAG_OFFSET(0x24d)] == 1 && *(s16*)(game + transitionDelay) < 0x78) {
        *(s16*)(game + transitionDelay) = *(s16*)(game + transitionDelay) + 1;
        return;
    }
    if (!processedRequests && (*(s32*)(game + pendingState) == 1 || *(s32*)(game + pendingState) == 5 ||
                   *(s32*)(game + pendingState) == 2 || *(s32*)(game + pendingState) == 0xc)) {
        *(s32*)(game + 0x60) = 0;
    }
    *(s32*)(game + currentState) = *(s32*)(game + pendingState);
    if (*(s32*)(game + currentState) == 1 || *(s32*)(game + currentState) == 6) {
        fn_80158B3C(*(void**)(gGraphicsMgr + 0x2c));
    }
    *(s32*)(game + 0x64) = 0;
    if (*(u8*)(game + GAME_CONTEXT_OFFSET(0xfd)) == 0) {
        if (*(s32*)(game + pendingState) == 0x11) {
            *(s32*)(game + 0x58) = 3;
        } else {
            *(s32*)(game + 0x58) = 2;
        }
    } else {
        *(u8*)(game + GAME_CONTEXT_OFFSET(0xfd)) = 0;
    }
    if (*(s32*)(game + currentState) == 7) {
        if (processedRequests) {
            {
                char* globalGame = gGameContext;
                globalGame[GAME_FLAG_FE] = 1;
                globalGame[GAME_CONTEXT_OFFSET(0xfc)] = 0;
                *(s32*)(globalGame + GAME_CONTEXT_OFFSET(0xf8)) = 0;
            }
            if (*(s32*)((char*)GetAreaManager() + 0x3c) != 0) {
                *(s32*)(game + 0x60) = 0;
            } else {
                *(s32*)(game + 0x60) = 4;
                if (*(s32*)((char*)GetAreaManager() + 4) != 0 || *(s32*)((char*)GetAreaManager() + 8) != 0 ||
                    (*(s32*)((char*)GetAreaManager() + 4) == 0 && *(s32*)((char*)GetAreaManager() + 8) == 0 &&
                     (*(s32*)(gSaveSlots + *(s32*)(gSaveSlots + 0x10) * 0xc8 + 0x28) & 1) != 0)) {
                    tu80134PlayTransition(game);
                }
            }
        } else if (*(s32*)(game + pendingState) == 0xe) {
            *(s32*)(game + 0x60) = 4;
            tu80134PlayTransition(game);
        }
    }
}

extern "C" void* GetParticleSystem(void);
extern "C" void forceDeleteAllEmitter__17JPAEmitterManagerFv(void* mgr);
extern "C" char* strcpy(char* d, const char* s);
extern "C" char* strcat(char* d, const char* s);
extern "C" void fn_80135A04(char* this_, u32 which) {
    char* base = (char*)lbl_804652F0;
    if (*(u8*)(this_ + 0x84) != 0) {
        fn_801352F4(this_, *(s32*)(this_ + 0x4c));
        *(u8*)(this_ + 0x84) = 0;
    }
    switch (which) {
    case 7:
        if (*(void**)(this_ + 4) == 0) {
            fn_801352F4(this_, 1);
            fn_801352F4(this_, 2);
            fn_801352F4(this_, 3);
            fn_801352F4(this_, 4);
            fn_801352F4(this_, 6);
            fn_801352F4(this_, 0xc);
            tu80134_heapReport(this_, base + 0x324);
            if (*(u8*)(gGameContext + 0x7f) != 0) {
                char buf[0x20];
                if (((s32 (*)(void))fn_80021840)() == 2) {
                    strcpy(buf, base + 0x350);
                } else if (((s32 (*)(void))fn_80021840)() == 0 || ((s32 (*)(void))fn_80021840)() == 1) {
                    strcpy(buf, base + 0x360);
                }
                strcat(buf, ((char**)(lbl_8049ED88 + *(s32*)(gGameSharedState + SHARED_STAGE) * 16))[*(s32*)(gGameSharedState + SHARED_STAGE_PART)]);
                *(void**)(this_ + GAME_CONTEXT_OFFSET(0xac)) = tu80134_load(buf);
            } else if (((s32 (*)(void))fn_80021840)() == 2) {
                *(void**)(this_ + GAME_CONTEXT_OFFSET(0xac)) = tu80134_load(base + 0x374);
            } else if (((s32 (*)(void))fn_80021840)() == 0 || ((s32 (*)(void))fn_80021840)() == 1) {
                *(void**)(this_ + GAME_CONTEXT_OFFSET(0xac)) = tu80134_load(base + 0x390);
            }
            if (((s32 (*)(void))fn_80021840)() == 2) {
                *(void**)(this_ + GAME_CONTEXT_OFFSET(0xb0)) = tu80134_load(base + 0x3b0);
            } else if (((s32 (*)(void))fn_80021840)() == 0 || ((s32 (*)(void))fn_80021840)() == 1) {
                *(void**)(this_ + GAME_CONTEXT_OFFSET(0xb0)) = tu80134_load(base + 0x3c8);
            }
        }
        break;
    case 12:
        forceDeleteAllEmitter__17JPAEmitterManagerFv(*(void**)((char*)GetParticleSystem() + 0xc));
        fn_801352F4(this_, 1);
        fn_801352F4(this_, 2);
        fn_801352F4(this_, 3);
        fn_801352F4(this_, 4);
        fn_801352F4(this_, 6);
        fn_801352F4(this_, 7);
        tu80134_heapReport(this_, base + 0x3e4);
        fn_80135020(this_, 0xc);
        break;
    case 1:
        fn_801352F4(this_, 7);
        fn_801352F4(this_, 2);
        fn_801352F4(this_, 3);
        fn_801352F4(this_, 4);
        fn_801352F4(this_, 6);
        fn_801352F4(this_, 0xc);
        tu80134_heapReport(this_, base + 0x414);
        fn_80135020(this_, 1);
        break;
    case 2:
    case 5:
        if (*(s32*)(this_ + 0x4c) == 2 || *(s32*)(this_ + 0x4c) == 5) {
            break;
        }
        fn_801352F4(this_, 7);
        fn_801352F4(this_, 1);
        fn_801352F4(this_, 3);
        fn_801352F4(this_, 4);
        fn_801352F4(this_, 6);
        fn_801352F4(this_, 0xc);
        tu80134_heapReport(this_, base + 0x440);
        if (((s32 (*)(void))fn_80021840)() == 2) {
            *(void**)(this_ + GAME_CONTEXT_OFFSET(0xac)) = tu80134_load(base + 0x474);
        } else if (((s32 (*)(void))fn_80021840)() == 0 || ((s32 (*)(void))fn_80021840)() == 1) {
            *(void**)(this_ + GAME_CONTEXT_OFFSET(0xac)) = tu80134_load(base + 0x48c);
        }
        *(void**)(this_ + GAME_CONTEXT_OFFSET(0xb0)) = 0;
        break;
    case 3:
        fn_801352F4(this_, 7);
        fn_801352F4(this_, 1);
        fn_801352F4(this_, 2);
        fn_801352F4(this_, 4);
        fn_801352F4(this_, 6);
        fn_801352F4(this_, 0xc);
        tu80134_heapReport(this_, base + 0x4a8);
        if (((s32 (*)(void))fn_80021840)() == 2) {
            *(void**)(this_ + GAME_CONTEXT_OFFSET(0xac)) = tu80134_load(base + 0x4dc);
        } else if (((s32 (*)(void))fn_80021840)() == 0 || ((s32 (*)(void))fn_80021840)() == 1) {
            *(void**)(this_ + GAME_CONTEXT_OFFSET(0xac)) = tu80134_load(base + 0x4f0);
        }
        *(void**)(this_ + GAME_CONTEXT_OFFSET(0xb0)) = 0;
        break;
    case 4:
        fn_801352F4(this_, 7);
        fn_801352F4(this_, 1);
        fn_801352F4(this_, 2);
        fn_801352F4(this_, 3);
        fn_801352F4(this_, 6);
        fn_801352F4(this_, 0xc);
        tu80134_heapReport(this_, base + 0x508);
        if (((s32 (*)(void))fn_80021840)() == 2) {
            *(void**)(this_ + GAME_CONTEXT_OFFSET(0xac)) = tu80134_load(base + 0x534);
        } else if (((s32 (*)(void))fn_80021840)() == 0 || ((s32 (*)(void))fn_80021840)() == 1) {
            *(void**)(this_ + GAME_CONTEXT_OFFSET(0xac)) = tu80134_load(base + 0x548);
        }
        *(void**)(this_ + GAME_CONTEXT_OFFSET(0xb0)) = 0;
        break;
    case 6:
        fn_801352F4(this_, 7);
        fn_801352F4(this_, 1);
        fn_801352F4(this_, 2);
        fn_801352F4(this_, 3);
        fn_801352F4(this_, 4);
        fn_801352F4(this_, 0xc);
        tu80134_heapReport(this_, base + 0x560);
        if (((s32 (*)(void))fn_80021840)() == 2) {
            if (*(u8*)(gGameContext + 0x7f) != 0) {
                *(void**)(this_ + GAME_CONTEXT_OFFSET(0xac)) = tu80134_load(base + 0x590);
            } else {
                *(void**)(this_ + GAME_CONTEXT_OFFSET(0xac)) = tu80134_load(base + 0x5a4);
            }
        } else if (((s32 (*)(void))fn_80021840)() == 0 || ((s32 (*)(void))fn_80021840)() == 1) {
            if (*(u8*)(gGameContext + 0x7f) != 0) {
                *(void**)(this_ + GAME_CONTEXT_OFFSET(0xac)) = tu80134_load(base + 0x5b8);
            } else {
                *(void**)(this_ + GAME_CONTEXT_OFFSET(0xac)) = tu80134_load(base + 0x5d0);
            }
        }
        *(void**)(this_ + GAME_CONTEXT_OFFSET(0xb0)) = 0;
        break;
    }
}

extern "C" BOOL fn_80136320(char* this_) {
    if (gGameContext != 0) {
        s32 m = *(s32*)(this_ + 0x4c);
        if (m == 0 || (u32)(m - 1) <= 5 || m == 9 || m == 0xc) {
            return TRUE;
        }
    }
    return FALSE;
}

extern "C" void fn_801365A8(void) { fn_80021840(); }

extern "C" void fn_801365C8(char* this_, u8 v) {
    this_[GAME_FLAG_FE] = v;
    if (v == 1) {
        this_[GAME_CONTEXT_OFFSET(0xfc)] = 0;
        *(s32*)(this_ + GAME_CONTEXT_OFFSET(0xf8)) = 0;
    }
}

struct BootCfg_80529DEC { u8 pad[SHARED_STAGE]; s32 m118, m11C, m120, m124; u8 pad2[SHARED_FLAG_OFFSET(0x237) - SHARED_STATE_OFFSET(0x128)]; u8 m237; u8 pad3[0x24b - 0x238]; u8 m24B; };
#define sBootCfg (*(BootCfg_80529DEC*)gGameSharedState)
extern "C" void fn_802AC980(void*);

extern "C" void fn_801365E8(char* this_, s32 a, s32 b, s32 c) {
    *(s32*)(this_ + 0x50) = 7;
    *(s32*)(this_ + 0x58) = 1;
    fn_802AC8AC(lbl_8053ACA0, c);
    sBootCfg.m118 = a;
    sBootCfg.m11C = b;
    this_[0x84] = 1;
}

extern "C" void fn_8013665C(char* this_, s32 a, s32 b) {
    *(s32*)(this_ + 0x50) = 7;
    *(s32*)(this_ + 0x58) = 1;
    fn_802AC8AC(lbl_8053ACA0, 0);
    sBootCfg.m118 = a;
    sBootCfg.m11C = b;
    this_[0x84] = 1;
    if (a == 10 && b == 2) {
        if (*(s32*)(this_ + 0x4c) == 9) {
            sBootCfg.m24B = 2;
        } else {
            sBootCfg.m24B = 1;
        }
        sBootCfg.m237 = 7;
    }
}

extern "C" void fn_8013670C(char* this_, s32 a) {
    *(s32*)(this_ + 0x60) = 0;
    *(s32*)(this_ + 0x64) = 0;
    if (sBootCfg.m118 == 10 && sBootCfg.m11C == 2) {
        sBootCfg.m118 = sBootCfg.m120;
        sBootCfg.m11C = sBootCfg.m124;
        sBootCfg.m237 = 7;
    }
    *(s32*)(this_ + 0x50) = a;
    *(s32*)(this_ + 0x58) = 1;
    fn_802AC8AC(lbl_8053ACA0, 0);
    this_[0x84] = 0;
}

extern "C" void GameContext_RequestStateChange(char* this_, s32 a, s32 b) {
    *(s32*)(this_ + 0x50) = a;
    *(s32*)(this_ + 0x58) = 1;
    fn_802AC8AC(lbl_8053ACA0, b);
    this_[0x84] = 0;
}

extern "C" void fn_801367E0(char* this_, s32 a) {
    if (a == 10) {
        fn_802AC980(lbl_8053ACA0);
    }
    *(s32*)(this_ + 0x4c) = a;
}

extern "C" void fn_803A44D8(void*);
extern "C" void fn_8013B4F8(void*);
extern "C" void fn_803DF624(void*);
extern "C" void fn_803CEED4(void*);
extern "C" void fn_8013BB64(void*);
extern "C" void fn_8013BB18(void*);
extern "C" void fn_803A8664(void*);
extern "C" void fn_8013B71C(void*);
extern "C" void fn_8013B618(void*);
extern "C" void fn_803A71F0(void*);
extern "C" void fn_8039013C(void*);
extern "C" void fn_80390108(void*);
extern void* gTitleScreen;
extern void* gFsaModeMenu;
extern void* gMenu803C;
extern void* gCurrentMenu;
extern void* lbl_8053AD90;
extern "C" void fn_80139D3C(void*);
extern "C" void fn_80139CC4(void*);
extern "C" void fn_80139C84(void*);
extern "C" void fn_80139C5C(void*);
extern "C" void fn_8043D39C(void*);
extern "C" void fn_8043DB58(void*);
extern "C" void fn_803DA6B4(void*);
extern "C" void fn_8037AF80(void*);
extern "C" void fn_8037AF4C(void*);
extern "C" void fn_802AC98C(void*);
extern "C" void fn_8013B538(void*);
extern "C" void fn_804399A0(void*);
extern "C" void fn_8037A664(void*);
extern "C" void fn_8013BAF4(void*);
extern "C" void fn_8037A580(void*);
extern "C" void Graphics_SetOrthoPort(void*);
extern "C" void getInstance__10ScreenFadeFv(void);
extern "C" void ScreenFade_Update(void);
extern "C" void ScreenFade_Draw(void);
extern "C" void fn_80442200(void*);
extern "C" void fn_802ACA64(void*);
extern "C" char* strcpy(char*, const char*);
extern "C" f32 FormatMessageAndMeasure(char*, s32, s32, s32, s32);
extern void* lbl_8053AD68;
extern void* lbl_8053AD70;
extern void* lbl_8053ADC8;
extern void* gHud;
extern void* gGameOver;
extern void* lbl_8053AEE0;
extern u8* sManager__8JUTVideo;
extern const f32 lbl_8053CD60;
extern const f32 lbl_8053CD64;
extern const f32 lbl_8053CD68;
extern const f32 lbl_8053CD6C;
extern const f32 lbl_8053CD70;
extern const f32 lbl_8053CD74;
extern const f32 lbl_8053CD78;
extern const f32 lbl_8053CD80;
extern const f32 lbl_8053CD84;
extern const f32 lbl_8053CD88;
extern const f32 lbl_8053CD8C;
extern const f32 lbl_8053CD90;
extern const f32 lbl_8053CD94;
extern const f32 lbl_8053CD98;
extern const f32 lbl_8053CD9C;
extern const f32 lbl_8053CDA0;
extern "C" void fn_80136828(void* this_) {
    char* t = (char*)this_;
    j3dSys.drawInit();
    if (*(s32*)(t + 0x58) != 8 && *(u8*)(t + GAME_CONTEXT_OFFSET(0xfd)) != 2) {
        switch (*(u32*)(t + 0x4c)) {
        case 1:
            if (gTitleScreen != 0) {
                fn_803A44D8(gTitleScreen);
            }
            fn_8013B4F8(gGraphicsMgr);
            break;
        case 2:
            fn_803DF624(gFsaModeMenu);
            break;
        case 3:
            fn_803CEED4(gMenu803C);
            break;
        case 4:
            fn_8013BB64(gGraphicsMgr);
            fn_8013BB18(gGraphicsMgr);
            fn_803A8664(gCurrentMenu);
            fn_8013B71C(gGraphicsMgr);
            fn_8013B618(gGraphicsMgr);
            break;
        case 5:
            fn_803A71F0(lbl_8053AD90);
            break;
        case 6:
            fn_8013BB64(gGraphicsMgr);
            fn_8013BB18(gGraphicsMgr);
            fn_8039013C(lbl_8053AD80);
            fn_8013B71C(gGraphicsMgr);
            fn_8013B618(gGraphicsMgr);
            fn_80390108(lbl_8053AD80);
            break;
        case 7:
        case 8:
            JFWDisplay::getManager()->setClearColor(JUtility::TColor(0x19, 0x19, 0x19, 0));
            fn_8013BB64(gGraphicsMgr);
            fn_80139D3C(*(void**)(t + 4));
            fn_8013BB18(gGraphicsMgr);
            fn_80139CC4(*(void**)(t + 4));
            fn_8013B71C(gGraphicsMgr);
            fn_80139C84(*(void**)(t + 4));
            fn_8013B618(gGraphicsMgr);
            fn_80139C5C(*(void**)(t + 4));
            fn_8043D39C(gHud);
            fn_8043DB58(gHud);
            fn_803DA6B4(lbl_8053ADC8);
            if (*(s32*)(t + 0x58) != 0) {
                break;
            }
            switch (*(s32*)(t + 0x60)) {
            case 0:
            case 1:
            case 2:
            case 3:
                if (*(u8*)(gGameContext + 0x7e) == 0) {
                    break;
                }
                if (*(u8*)(gGameContext + 0x7f) == 0) {
                    J2DPicture* pic = *(J2DPicture**)(t + GAME_CONTEXT_OFFSET(0xb8));
                    f32 h;
                    f32 w;
                    w = lbl_8053CD60 * *(f32*)(t + 0x8c);
                    h = lbl_8053CD64 * *(f32*)(t + 0x8c);
                    pic->setAlpha(*(s32*)(t + 0x68));
                    (*(J2DPicture**)(t + GAME_CONTEXT_OFFSET(0xb8)))->draw(lbl_8053CD68 - w * lbl_8053CD6C, lbl_8053CD70 - h * lbl_8053CD6C, w, h, false, false, false);
                } else {
                    J2DTextBox::TFontSize size;
                    size.x = lbl_8053CD74 * *(f32*)(t + 0x8c);
                    size.y = lbl_8053CD78 * *(f32*)(t + 0x8c);
                    (*(J2DTextBox**)(t + GAME_CONTEXT_OFFSET(0xc0)))->setFontSize(size);
                    (*(J2DTextBox**)(t + GAME_CONTEXT_OFFSET(0xc4)))->setFontSize(size);
                    if (*(u8*)(gGameContext + 0x7f) != 0) {
                        *(f32*)(t + 0xf4) = FormatMessageAndMeasure(t + GAME_CONTEXT_OFFSET(0xc8), 0x42, 0, 0, 0);
                    } else {
                        *(f32*)(t + 0xf4) = FormatMessageAndMeasure(t + GAME_CONTEXT_OFFSET(0xc8), 0x41, 0, 0, 0);
                    }
                    f32 y = size.y * lbl_8053CD6C + lbl_8053CD80;
                    strcpy((*(J2DTextBox**)(t + GAME_CONTEXT_OFFSET(0xc4)))->getStringPtr(), t + GAME_CONTEXT_OFFSET(0xc8));
                    strcpy((*(J2DTextBox**)(t + GAME_CONTEXT_OFFSET(0xc0)))->getStringPtr(), t + GAME_CONTEXT_OFFSET(0xc8));
                    (*(J2DTextBox**)(t + GAME_CONTEXT_OFFSET(0xc4)))->setAlpha(*(s32*)(t + 0x68));
                    (*(J2DTextBox**)(t + GAME_CONTEXT_OFFSET(0xc0)))->setAlpha(*(s32*)(t + 0x68));
                    Graphics_SetOrthoPort(gGraphicsMgr);
                    (*(J2DTextBox**)(t + GAME_CONTEXT_OFFSET(0xc4)))->draw(lbl_8053CD84, lbl_8053CD88 + y, lbl_8053CD8C + (f32)(int)*(u16*)(*(u8**)(sManager__8JUTVideo + 4) + 4), (J2DTextBoxHBinding)0);
                    (*(J2DTextBox**)(t + GAME_CONTEXT_OFFSET(0xc0)))->draw(lbl_8053CD90, y, lbl_8053CD8C + (f32)(int)*(u16*)(*(u8**)(sManager__8JUTVideo + 4) + 4), (J2DTextBoxHBinding)0);
                }
                if (*(s32*)(t + 0x60) >= 2) {
                    f32 h;
                    f32 w;
                    w = lbl_8053CD94 * *(f32*)(t + 0x90);
                    h = lbl_8053CD98 * *(f32*)(t + 0x90);
                    (*(J2DPicture**)(t + GAME_CONTEXT_OFFSET(0xbc)))->setBlackWhite(JUtility::TColor(0x50282800), JUtility::TColor(0xff5050ff));
                    (*(J2DPicture**)(t + GAME_CONTEXT_OFFSET(0xbc)))->setAlpha(*(s32*)(t + 0x6c));
                    (*(J2DPicture**)(t + GAME_CONTEXT_OFFSET(0xbc)))->draw(lbl_8053CD9C - w * lbl_8053CD6C, lbl_8053CDA0 - h * lbl_8053CD6C, w, h, false, false, false);
                }
                break;
            case 4:
                break;
            }
            break;
        case 9:
            JFWDisplay::getManager()->setClearColor(JUtility::TColor(0x19, 0x19, 0x19, 0));
            fn_8013BB64(gGraphicsMgr);
            fn_80139D3C(*(void**)(t + 4));
            fn_8013BB18(gGraphicsMgr);
            fn_80139CC4(*(void**)(t + 4));
            fn_8013B71C(gGraphicsMgr);
            fn_80139C84(*(void**)(t + 4));
            fn_8013B618(gGraphicsMgr);
            fn_80139C5C(*(void**)(t + 4));
            fn_8043D39C(gHud);
            fn_8043DB58(gHud);
            fn_8037AF80(lbl_8053AD70);
            fn_8013B4F8(gGraphicsMgr);
            fn_8037AF4C(lbl_8053AD70);
            break;
        case 10:
            JFWDisplay::getManager()->setClearColor(JUtility::TColor(0, 0, 0, 0));
            fn_8013BB64(gGraphicsMgr);
            fn_80139D3C(*(void**)(t + 4));
            fn_8013BB18(gGraphicsMgr);
            if (*(u8*)(gGameContext + 0x7f) == 0 || *(u8*)(gGameContext + 0x7e) == 1) {
                fn_802AC98C(lbl_8053ACA0);
            }
            fn_80139CC4(*(void**)(t + 4));
            fn_8013B71C(gGraphicsMgr);
            fn_80139C84(*(void**)(t + 4));
            fn_8013B618(gGraphicsMgr);
            fn_80139C5C(*(void**)(t + 4));
            if (*(u8*)(gGameContext + 0x7f) == 1 && *(u8*)(gGameContext + 0x7e) == 0) {
                fn_802AC98C(lbl_8053ACA0);
            }
            break;
        case 11:
            JFWDisplay::getManager()->setClearColor(JUtility::TColor(0x19, 0x19, 0x19, 0));
            fn_8013BB64(gGraphicsMgr);
            fn_80139D3C(*(void**)(t + 4));
            fn_8013BB18(gGraphicsMgr);
            fn_80139CC4(*(void**)(t + 4));
            fn_8013B71C(gGraphicsMgr);
            fn_80139C84(*(void**)(t + 4));
            fn_8013B538(gGraphicsMgr);
            fn_804399A0(gGameOver);
            fn_8013B4F8(gGraphicsMgr);
            fn_80139C5C(*(void**)(t + 4));
            fn_803DA6B4(lbl_8053ADC8);
            break;
        case 12:
            JFWDisplay::getManager()->setClearColor(JUtility::TColor(0, 0, 0, 0));
            if (*(u8*)(gGameContext + 0x7f) != 0) {
                fn_8013BB64(gGraphicsMgr);
                fn_8037A664(lbl_8053AD68);
                fn_8013BAF4(gGraphicsMgr);
                fn_8037A580(lbl_8053AD68);
                fn_8013B71C(gGraphicsMgr);
                fn_8013B618(gGraphicsMgr);
                fn_803DA6B4(lbl_8053ADC8);
            } else {
                fn_8013BB64(gGraphicsMgr);
                fn_8013B71C(gGraphicsMgr);
                fn_8037A664(lbl_8053AD68);
                fn_8013BAF4(gGraphicsMgr);
                fn_8037A580(lbl_8053AD68);
                fn_8013B618(gGraphicsMgr);
                fn_803DA6B4(lbl_8053ADC8);
            }
            break;
        case 13:
        case 14:
            fn_8013BB64(gGraphicsMgr);
            fn_80139D3C(*(void**)(t + 4));
            fn_8013BB18(gGraphicsMgr);
            fn_80139CC4(*(void**)(t + 4));
            fn_8013B71C(gGraphicsMgr);
            fn_80139C84(*(void**)(t + 4));
            fn_8013B618(gGraphicsMgr);
            fn_80139C5C(*(void**)(t + 4));
            break;
        case 17:
        case 18:
            JFWDisplay::getManager()->setClearColor(JUtility::TColor(0x19, 0x19, 0x19, 0));
            fn_8013BB64(gGraphicsMgr);
            fn_80139D3C(*(void**)(t + 4));
            fn_8013BB18(gGraphicsMgr);
            fn_80139CC4(*(void**)(t + 4));
            fn_8013B71C(gGraphicsMgr);
            fn_80139C84(*(void**)(t + 4));
            fn_8013B618(gGraphicsMgr);
            break;
        case 22:
            JFWDisplay::getManager()->setClearColor(JUtility::TColor(0x19, 0x19, 0x19, 0));
            fn_8013BB64(gGraphicsMgr);
            if (*(void**)(t + 0x1c) != 0) {
                if (*(u8*)(gGameContext + 0x7f) != 0) {
                    fn_8013BB64(gGraphicsMgr);
                    fn_8037A664(lbl_8053AD68);
                    fn_8013BAF4(gGraphicsMgr);
                    fn_8037A580(lbl_8053AD68);
                    fn_8013B71C(gGraphicsMgr);
                    fn_8013B618(gGraphicsMgr);
                    fn_803DA6B4(lbl_8053ADC8);
                } else {
                    fn_8013BB64(gGraphicsMgr);
                    fn_8013B71C(gGraphicsMgr);
                    fn_8037A664(lbl_8053AD68);
                    fn_8013BAF4(gGraphicsMgr);
                    fn_8037A580(lbl_8053AD68);
                    fn_8013B618(gGraphicsMgr);
                    fn_803DA6B4(lbl_8053ADC8);
                }
            } else {
                if (*(void**)(t + 4) != 0) {
                    fn_80139D3C(*(void**)(t + 4));
                }
                fn_8013BB18(gGraphicsMgr);
                if (*(void**)(t + 4) != 0) {
                    fn_80139CC4(*(void**)(t + 4));
                }
                if (*(void**)(t + 0x30) != 0) {
                    fn_8039013C(lbl_8053AD80);
                }
                fn_8013B71C(gGraphicsMgr);
                if (*(void**)(t + 4) != 0) {
                    fn_80139C84(*(void**)(t + 4));
                }
                fn_8013B618(gGraphicsMgr);
                if (*(void**)(t + 0x30) != 0) {
                    fn_80390108(lbl_8053AD80);
                }
                if (*(void**)(t + 4) != 0) {
                    fn_80139C5C(*(void**)(t + 4));
                    fn_8043D39C(gHud);
                    fn_8043DB58(gHud);
                    if (*(u8*)((char*)lbl_8053AD70 + 0xc) != 0) {
                        fn_8037AF80(lbl_8053AD70);
                        fn_8013B4F8(gGraphicsMgr);
                        fn_8037AF4C(lbl_8053AD70);
                    }
                }
            }
            getInstance__10ScreenFadeFv();
            ScreenFade_Update();
            getInstance__10ScreenFadeFv();
            ScreenFade_Draw();
            fn_803DA6B4(lbl_8053ADC8);
            fn_80442200(lbl_8053AEE0);
            break;
        }
    }
    if (*(s32*)(t + 0x58) != 0) {
        fn_802ACA64(lbl_8053ACA0);
    }
    if (*(s32*)(t + 0x4c) != 0x16) {
        getInstance__10ScreenFadeFv();
        ScreenFade_Update();
        getInstance__10ScreenFadeFv();
        ScreenFade_Draw();
    }
}

extern "C" void* PlayerIndexToPadChannel(s32);
extern "C" u8 Pad_IsGbaActive(void*, void*);
extern void* gPadState;
extern void* lbl_8053AD68;
extern void* lbl_8053ACA8;
extern "C" void fn_8037A708(void*);
extern "C" void ResetPad_HandleReset(void*, s32, s32);

extern "C" {
void* fn_8008E328(s32);
void JUTGamePad_CRumble_stopMotor(s16, s32);
void PlayMenuSound(void*, s32, s32);
void* PlayerIndexToPadChannel(s32);
u8 fn_802DCD0C(void*);
u8 fn_802DEBF8(void*);
void fn_80458F04(void*, u32);
void Sound_StartBgm(void*, u32, s32, u8);
void* GetAreaManager(void);
void fn_8030A43C(void*);
void JUTGamePad_CRumble_startMotor(s16);
u8 fn_802B1DCC(void*);
u8 AnimTable_IsField0xdcLessThan3(void*, void*);
u8 AnimTable_IsField0xe0LessThan3(void*, void*);
u8 fn_8037A120(void);
u8 fn_802DEBA0(void);
void fn_80442254(void*, s32, s32);
void TitleScreen_Start(void*);
void fn_8013BBE0(void*);
void fn_803A34A0(void*);
s32 TitleScreen_GetResult(void);
void FsaModeMenu_ResetChoices(void*);
void fn_803DF810(void*);
s32 fn_803DAC3C(void);
void fn_803CF504(void*);
void fn_803CE9EC(void*);
s32 fn_803CE4B0(void);
void fn_803A86A4(void*);
void fn_803A8600(void*);
s32 fn_803A85E4(void);
void fn_803A7280(void*);
void fn_803A6608(void*);
s32 fn_803A65EC(void);
void fn_803900C8(void*);
s32 fn_8039003C(void);
void fn_8043A0E8(s32);
void fn_80139D9C(void*);
void fn_80139D70(void*);
void fn_8037AEAC(void*);
s32 fn_8037AE60(void);
void fn_803037D4(s32, s32);
void fn_803B8C74(u8);
void fn_8043D644(void*);
s32 fn_80438E94(void*);
void fn_8013B4C0(void*);
void fn_80438E10(void*, s32);
void MsgMgr_Update(void);
void fn_8037A174(void*);
void Sound_StopBgm(void*, s32);
void fn_802DBD60(void*);
void fn_802DB6F0(void*);
void fn_802DA8DC(void*);
void fn_802DA788(void*);
u8 fn_802DA630(void*);
void fn_802DA010(void*);
u8 fn_802DA000(void*);
s32 fn_80441A1C(void*);
u8 fn_802AC8B4(void*);
u8 fn_802B1DB0(void*);
void fn_804595E4(void*, s32);
u8 fn_8045959C(void*);
void fn_80459508(void*);
void fn_802B1DE8(void*);
void fn_802B1BE0(void*, s32, s32, s32);
void fn_80459674(void*);
void fn_8013BBBC(void*);
void fn_80304FB0(void*);
s32 fn_8013997C(s32);
void Game_ResetCallback(s32, s32);
void fn_80139BE8(void*);
void* fn_803A59E0(void*);
void* GetParticleSystem(void);
void fn_80458658(void*, s32);
void fn_802AC8AC(void*, s32);
void forceDeleteAllEmitter__17JPAEmitterManagerFv(void*);
}
extern u8 gSaveSlots[];
extern void* lbl_8053AD68;
extern void* lbl_8053ACA8;
extern char* lbl_8053AAF0;
extern char gMenuSettings[];
extern const f32 lbl_8053CD74;
extern const f32 lbl_8053CDA4;
extern const f32 lbl_8053CDA8;
extern const f32 lbl_8053CDAC;
extern u8 JUTGamePad_sResetOccurred;
extern void (*JUTGamePad_sResetCallback)(s32, s32);
extern s32 lbl_8053A940;
extern void* gPadState;
extern void* gSoundMgr;
extern void* lbl_8053ACA0;
extern void* lbl_8053AD80;
extern void* gTitleScreen;
extern void* gFsaModeMenu;
extern void* gMenu803C;
extern void* gCurrentMenu;
extern void* lbl_8053AD90;
extern void* lbl_8053AD70;
extern void* gHud;
extern void* gGameOver;
extern void* lbl_8053AEE0;

static inline void tu80134SetNext(char* const this_, s32 next) {
    *(s32*)(this_ + 0x50) = next;
    *(s32*)(this_ + 0x58) = 1;
    fn_802AC8AC(lbl_8053ACA0, 0);
    *(u8*)(this_ + 0x84) = 0;
}

static inline s32 tu80134FindPlayer() {
    for (s32 i = 0; i < 4; i++) {
        if ((u8)fn_8013997C(i) != 0) {
            if (!AnimTable_IsField0xdcLessThan3(gPadState, PlayerIndexToPadChannel(i)) &&
                !AnimTable_IsField0xe0LessThan3(gPadState, PlayerIndexToPadChannel(i))) {
                return i + 1;
            }
            if ((u8)fn_8013997C(i) == 1 && !AnimTable_IsField0xdcLessThan3(gPadState, PlayerIndexToPadChannel(i))) {
                return i + 1;
            }
            if ((u8)fn_8013997C(i) == 2 && !AnimTable_IsField0xe0LessThan3(gPadState, PlayerIndexToPadChannel(i))) {
                return i + 1;
            }
        }
    }
    return 0;
}

static inline s32 tu80134GetMode() { return *(s32*)(gGameContext + 0x4c); }

static inline u8 tu80134IsStoryMenuMode() {
    return tu80134GetMode() == 7 || tu80134GetMode() == 8 || tu80134GetMode() == 9 || tu80134GetMode() == 0x16 ||
           tu80134GetMode() == 10 || tu80134GetMode() == 0xb;
}

static inline u8 tu80134IsBattleMenuMode() {
    return tu80134GetMode() == 7 || tu80134GetMode() == 8 || tu80134GetMode() == 9 || tu80134GetMode() == 0x16 ||
           tu80134GetMode() == 10 || tu80134GetMode() == 0xb || tu80134GetMode() == 0xc;
}

static inline bool tu80134IsMenuMode() {
    if (*(u8*)(gGameContext + 0x7f) != 0) {
        return tu80134IsStoryMenuMode() != 0;
    }
    return tu80134IsBattleMenuMode() != 0;
}

extern "C" void fn_80137300(char* this_) {
    (*(s32*)(this_ + 0x5c))++;
    fn_8030A43C(*(void**)(this_ + 8));
    *(u8*)(gGameContext + 0x85) = 0;
    char* p = (char*)fn_8008E328(0);
    if (*(s32*)(this_ + GAME_CONTEXT_OFFSET(0x108)) != 0) {
        if (*(s32*)(this_ + GAME_CONTEXT_OFFSET(0x10c)) == 0) {
            JUTGamePad_CRumble_startMotor(*(s16*)(p + 0x7c));
        }
        (*(s32*)(this_ + GAME_CONTEXT_OFFSET(0x108)))--;
    } else {
        JUTGamePad_CRumble_stopMotor(*(s16*)(p + 0x7c), 0);
    }
    if (*(s32*)(this_ + 0x58) < 5 && fn_802B1DCC(lbl_8053ACA8) && gGameSharedState[0x24c] == 0) {
        *(s32*)(this_ + 0x58) = 5;
    }
    u8 fd = *(u8*)(this_ + GAME_CONTEXT_OFFSET(0xfd));
    if (fd == 0 && (*(s32*)(this_ + 0x58) == 0 || *(s32*)(this_ + 0x58) == 2 || *(s32*)(this_ + 0x58) == 3)) {
        if (gGameSharedState[0x24c] == 0 &&
            (*(s32*)(this_ + 0x4c) == 7 || (u32)(*(s32*)(this_ + 0x4c) - 8) <= 7 ||
             (u32)(*(s32*)(this_ + 0x4c) - 0x11) <= 1 || *(s32*)(this_ + 0x4c) == 6)) {
            s32 player = tu80134FindPlayer();
            u8 ok = 1;
            if (*(s32*)(this_ + 0x4c) == 0xc) {
                if (*(void**)(this_ + 0x1c) != 0 && fn_8037A120() >= 5) {
                    ok = 0;
                }
            } else if (tu80134IsMenuMode()) {
                if ((fn_802DCD0C(GetAreaManager()) == 1 && *(u8*)(this_ + GAME_CONTEXT_OFFSET(0xfc)) != 0) ||
                    (((u8 (*)(void))fn_802DEBF8)() &&
                     (*(u32*)((char*)gSoundMgr + SOUND_CURRENT_BGM) == 0x100002c ||
                      *(u32*)((char*)gSoundMgr + SOUND_CURRENT_BGM) == 0x100001d ||
                      *(u32*)((char*)gSoundMgr + SOUND_CURRENT_BGM) - 0x100001f <= 1 ||
                      *(u32*)((char*)gSoundMgr + SOUND_CURRENT_BGM) == 0x100002b)) ||
                    (fn_802DEBA0() && (*(u32*)((char*)gSoundMgr + SOUND_CURRENT_BGM) == 0x1000026 ||
                                       *(u32*)((char*)gSoundMgr + SOUND_CURRENT_BGM) == 0x1000028))) {
                    ok = 0;
                }
            }
            if (player != 0 && ok) {
                fn_80442254(lbl_8053AEE0, *(s32*)(this_ + 0x4c), player);
                *(s32*)(this_ + 0x4c) = 0x16;
            }
        }
        switch (*(s32*)(this_ + 0x4c)) {
        case 0:
            if (*(u8*)(lbl_8053AAF0 + BOOT_SCREEN_STATE) >= 4) {
                tu80134SetNext(this_, 1);
            }
            break;
        case 1:
            if (*(u8*)(this_ + 0x87) == 0) {
                *(u8*)(this_ + 0x87) = 1;
                if (gTitleScreen != 0) {
                    TitleScreen_Start(gTitleScreen);
                }
            }
            fn_8013BBE0(gGraphicsMgr);
            if (gTitleScreen != 0) {
                fn_803A34A0(gTitleScreen);
            }
            if (TitleScreen_GetResult() != 1) {
                tu80134SetNext(this_, TitleScreen_GetResult());
                *(s32*)(this_ + 0x60) = 0;
            }
            break;
        case 2:
            if (*(s32*)(this_ + 0x60) == 0) {
                *(s32*)(this_ + 0x60) = 1;
                FsaModeMenu_ResetChoices(gFsaModeMenu);
            }
            fn_803DF810(gFsaModeMenu);
            fn_8013BBE0(gGraphicsMgr);
            if (fn_803DAC3C() != 2) {
                if (fn_803DAC3C() == 1 || fn_803DAC3C() == 6) {
                    tu80134SetNext(this_, fn_803DAC3C());
                } else {
                    tu80134SetNext(this_, fn_803DAC3C());
                }
                *(s32*)(this_ + 0x60) = 0;
            }
            break;
        case 3:
            if (*(s32*)(this_ + 0x60) == 0) {
                *(s32*)(this_ + 0x60) = 1;
                fn_803CF504(gMenu803C);
            }
            fn_803CE9EC(gMenu803C);
            if (fn_803CE4B0() != 3) {
                if (fn_803CE4B0() == 1 || fn_803CE4B0() == 6) {
                    tu80134SetNext(this_, fn_803CE4B0());
                } else {
                    tu80134SetNext(this_, fn_803CE4B0());
                }
                *(s32*)(this_ + 0x60) = 0;
            }
            break;
        case 4:
            if (*(s32*)(this_ + 0x60) == 0) {
                *(s32*)(this_ + 0x60) = 1;
                fn_803A86A4(gCurrentMenu);
            }
            fn_803A8600(gCurrentMenu);
            fn_8013BBE0(gGraphicsMgr);
            if (fn_803A85E4() != 4) {
                if (fn_803A85E4() == 1 || fn_803A85E4() == 6) {
                    tu80134SetNext(this_, fn_803A85E4());
                } else {
                    tu80134SetNext(this_, fn_803A85E4());
                }
                *(s32*)(this_ + 0x60) = 0;
            }
            break;
        case 5:
            if (*(s32*)(this_ + 0x60) == 0) {
                *(s32*)(this_ + 0x60) = 1;
                fn_803A7280(lbl_8053AD90);
            }
            fn_803A6608(lbl_8053AD90);
            if (fn_803A65EC() != 5) {
                tu80134SetNext(this_, fn_803A65EC());
            }
            break;
        case 6:
            if (*(s32*)(this_ + 0x60) == 0) {
                *(s32*)(this_ + 0x60) = 1;
            }
            fn_803900C8(lbl_8053AD80);
            fn_8013BBE0(gGraphicsMgr);
            if (fn_8039003C() != 6) {
                *(s32*)(this_ + 0x60) = 0;
                *(s32*)(this_ + 0x64) = 0;
                tu80134SetNext(this_, fn_8039003C());
            }
            break;
        case 7:
        case 8:
            switch (*(s32*)(this_ + 0x60)) {
            case 0:
                if (*(u8*)(gGameContext + 0x7e) != 0) {
                    *(s32*)(this_ + 0x64) = 300;
                } else {
                    *(s32*)(this_ + 0x64) = 10;
                }
                (*(s32*)(this_ + 0x60))++;
                *(f32*)(this_ + 0x8c) = *(s16*)(gMenuSettings + 0x60);
                *(f32*)(this_ + 0x90) = lbl_8053CD74;
                *(s32*)(this_ + 0x68) = 0xff;
                *(s32*)(this_ + 0x6c) = 0xff;
                if (*(u8*)(gGameContext + 0x7e) != 0) {
                    *(u8*)(this_ + 0x80) = 1;
                    PlayMenuSound(*(void**)(this_ + GAME_CONTEXT_OFFSET(0xa0)), 0x23, -1);
                }
                break;
            case 1:
                (*(s32*)(this_ + 0x64))--;
                if (*(s32*)(this_ + 0x64) == 0) {
                    *(s32*)(this_ + 0x64) = 40;
                    (*(s32*)(this_ + 0x60))++;
                    if (*(u8*)(gGameContext + 0x7e) != 0) {
                        PlayMenuSound(*(void**)(this_ + GAME_CONTEXT_OFFSET(0xa0)), 0x24, -1);
                    }
                }
                if (*(f32*)(this_ + 0x8c) >= lbl_8053CDA4) {
                    *(f32*)(this_ + 0x8c) -= lbl_8053CDA8 / *(s16*)(gMenuSettings + 0x62);
                    if (*(f32*)(this_ + 0x8c) < lbl_8053CDA4) {
                        *(f32*)(this_ + 0x8c) = lbl_8053CDA4;
                    }
                }
                break;
            case 2:
                (*(s32*)(this_ + 0x64))--;
                if (*(s32*)(this_ + 0x64) == 0) {
                    *(s32*)(this_ + 0x64) = 30;
                    (*(s32*)(this_ + 0x60))++;
                }
                if (*(s32*)(this_ + 0x68) != 0) {
                    *(s32*)(this_ + 0x68) -= 10;
                    if (*(s32*)(this_ + 0x68) < 0) {
                        *(s32*)(this_ + 0x68) = 0;
                    }
                }
                if (*(f32*)(this_ + 0x90) > lbl_8053CDA4) {
                    *(f32*)(this_ + 0x90) -= lbl_8053CDAC;
                    if (*(f32*)(this_ + 0x90) < lbl_8053CDA4) {
                        *(f32*)(this_ + 0x90) = lbl_8053CDA4;
                        tu80134PlayTransition(this_);
                    }
                }
            case 3:
                if (*(s32*)(this_ + 0x60) == 3) {
                    *(s32*)(this_ + 0x6c) -= 6;
                    if (*(s32*)(this_ + 0x6c) <= 0) {
                        *(s32*)(this_ + 0x6c) = 0;
                        *(s32*)(this_ + 0x64) = 0;
                        (*(s32*)(this_ + 0x60))++;
                    }
                }
                break;
            case 4:
                fn_8043A0E8(0);
                (*(s32*)(this_ + 0x60))++;
                *(u8*)(this_ + 0x80) = 0;
                break;
            case 5:
                break;
            }
            fn_8013BBE0(gGraphicsMgr);
            fn_80139D9C(*(void**)(this_ + 4));
            fn_80139D70(*(void**)(this_ + 4));
            break;
        case 9:
            fn_8037AEAC(lbl_8053AD70);
            fn_8013BBE0(gGraphicsMgr);
            *(s32*)(this_ + 0x4c) = fn_8037AE60();
            if (*(s32*)(this_ + 0x4c) != 9 && *(s32*)(this_ + 0x4c) != 7) {
                *(s32*)(this_ + 0x4c) = 9;
                tu80134SetNext(this_, fn_8037AE60());
                *(s32*)(this_ + 0x60) = 0;
                for (s32 i = 0; i < 4; i++) {
                    fn_803037D4(i, 0x12);
                }
            }
            break;
        case 10:
            fn_8013BBE0(gGraphicsMgr);
            fn_803B8C74(gGameSharedState[0x24f]);
            if (*(u8*)(gGameContext + 0x7f) != 0 && *(u8*)(gGameContext + 0x7e) == 0) {
                s32 a = *(s32*)(gGameSharedState + SHARED_STAGE);
                s32 b = *(s32*)(gGameSharedState + SHARED_STAGE_PART);
                if (a < 8 && b < 4) {
                    if (a >= 0 && a <= 7 && b >= 0 && b <= 3) {
                        *(u32*)(gSaveSlots + *(s32*)(gSaveSlots + 0x10) * 0xc8 + 0x28) |= 1 << (b + a * 4);
                    }
                }
                if (a < 8) {
                    s32 nb = b + 1;
                    if (nb > 3) {
                        s32 na = a + 1;
                        nb = 0;
                        if (na >= 8) {
                            na = 0;
                        }
                        *(s32*)(gGameSharedState + SHARED_STAGE) = na;
                    } else if ((a == 0 && nb == 2) || (a == 1 && nb == 2) || (a == 2 && nb == 2) ||
                               (a == 3 && nb == 2) || (a == 4 && nb == 2) || (a == 5 && nb == 2) ||
                               (a == 6 && nb == 2) || (a == 7 && nb == 1)) {
                        nb++;
                    }
                    *(s32*)(gGameSharedState + SHARED_STAGE_PART) = nb;
                }
                gGameSharedState[0x237] = 6;
                tu80134SetNext(this_, 6);
            } else {
                tu80134SetNext(this_, 0xc);
            }
            fn_8043D644(gHud);
            break;
        case 11: {
            fn_8013BBE0(gGraphicsMgr);
            fn_80139D9C(*(void**)(this_ + 4));
            fn_80139D70(*(void**)(this_ + 4));
            fn_8043D644(gHud);
            s32 r = fn_80438E94(gGameOver);
            if (r == 7) {
                fn_80139BE8(*(void**)(this_ + 4));
                fn_8013B4C0(gGraphicsMgr);
                tu80134SetNext(this_, 0xc);
                gGameSharedState[0x237] = 8;
                *(s32*)(this_ + 0x60) = 0;
            } else if (r == 5) {
                fn_8013BBE0(gGraphicsMgr);
                fn_80139D9C(*(void**)(this_ + 4));
                fn_80438E10(gGameOver, 0);
                if (*(u32*)(gGameSharedState + 0x1ac) != 0) {
                    Sound_StartBgm(*(void**)(this_ + GAME_CONTEXT_OFFSET(0xa0)), *(u32*)(gGameSharedState + 0x1ac), 0, 0);
                }
                gGameSharedState[0x253] = 0;
                *(s32*)(this_ + 0x4c) = 7;
            }
            break;
        }
        case 12:
            fn_8013BBE0(gGraphicsMgr);
            MsgMgr_Update();
            fn_8037A174(lbl_8053AD68);
            if (fn_8037A120() == 7) {
                if (gGameSharedState[SHARED_FLAG_OFFSET(0x24d)] != 0) {
                    gGameSharedState[SHARED_FLAG_OFFSET(0x24d)] = 0;
                    *(s32*)(this_ + 0x50) = 7;
                    *(s32*)(this_ + 0x58) = 1;
                    fn_802AC8AC(lbl_8053ACA0, 0);
                    *(s32*)(gGameSharedState + SHARED_STAGE) = 9;
                    *(s32*)(gGameSharedState + SHARED_STAGE_PART) = 3;
                    *(u8*)(this_ + 0x84) = 1;
                } else {
                    tu80134SetNext(this_, 1);
                    fn_8013B4C0(gGraphicsMgr);
                    Sound_StopBgm(*(void**)(this_ + GAME_CONTEXT_OFFSET(0xa0)), 10);
                }
            } else if (fn_8037A120() == 8 || fn_8037A120() == 9) {
                if (*(u8*)(gGameContext + 0x7e) != 0) {
                    if (*(u8*)(gGameContext + 0x7f) != 0 &&
                        ((*(s32*)(gGameSharedState + SHARED_STAGE) == 0 && *(s32*)(gGameSharedState + SHARED_STAGE_PART) == 2) ||
                         (*(s32*)(gGameSharedState + SHARED_STAGE) == 1 && *(s32*)(gGameSharedState + SHARED_STAGE_PART) == 2) ||
                         (*(s32*)(gGameSharedState + SHARED_STAGE) == 2 && *(s32*)(gGameSharedState + SHARED_STAGE_PART) == 2) ||
                         (*(s32*)(gGameSharedState + SHARED_STAGE) == 3 && *(s32*)(gGameSharedState + SHARED_STAGE_PART) == 2) ||
                         (*(s32*)(gGameSharedState + SHARED_STAGE) == 4 && *(s32*)(gGameSharedState + SHARED_STAGE_PART) == 2) ||
                         (*(s32*)(gGameSharedState + SHARED_STAGE) == 5 && *(s32*)(gGameSharedState + SHARED_STAGE_PART) == 2) ||
                         (*(s32*)(gGameSharedState + SHARED_STAGE) == 6 && *(s32*)(gGameSharedState + SHARED_STAGE_PART) == 2) ||
                         (*(s32*)(gGameSharedState + SHARED_STAGE) == 7 && *(s32*)(gGameSharedState + SHARED_STAGE_PART) == 1) ||
                         (*(s32*)(gGameSharedState + SHARED_STAGE) == 10 && *(s32*)(gGameSharedState + SHARED_STAGE_PART) == 2) ||
                         gGameSharedState[0x237] == 8)) {
                        gGameSharedState[0x237] = 7;
                    } else {
                        gGameSharedState[0x237] = 6;
                    }
                    tu80134SetNext(this_, 6);
                    fn_8013B4C0(gGraphicsMgr);
                    Sound_StopBgm(*(void**)(this_ + GAME_CONTEXT_OFFSET(0xa0)), 10);
                } else {
                    if (gGameSharedState[0x237] == 8) {
                        gGameSharedState[0x237] = 7;
                    } else {
                        gGameSharedState[0x237] = 6;
                    }
                    tu80134SetNext(this_, 6);
                    fn_8013B4C0(gGraphicsMgr);
                    Sound_StopBgm(*(void**)(this_ + GAME_CONTEXT_OFFSET(0xa0)), 10);
                }
            }
            break;
        case 13:
            fn_802DBD60(GetAreaManager());
            tu80134SetNext(this_, 7);
            break;
        case 14:
            fn_802DBD60(GetAreaManager());
            PlayMenuSound(*(void**)(this_ + GAME_CONTEXT_OFFSET(0xa0)), 0x38, -1);
            tu80134PlayTransition(this_);
            tu80134SetNext(this_, 7);
            break;
        case 15:
            fn_802DB6F0(GetAreaManager());
            tu80134SetNext(this_, 7);
            break;
        case 16:
            fn_802DA8DC(GetAreaManager());
            tu80134SetNext(this_, 7);
            break;
        case 17:
            fn_802DA788(GetAreaManager());
            *(s32*)(this_ + 0x4c) = 0x12;
            break;
        case 18:
            if (!fn_802DA630(GetAreaManager())) {
                *(s32*)(this_ + 0x58) = 4;
                *(s32*)(this_ + 0x4c) = 7;
            }
            fn_8013BBE0(gGraphicsMgr);
            fn_80139D9C(*(void**)(this_ + 4));
            break;
        case 19:
            fn_8013BBE0(gGraphicsMgr);
            fn_80139D9C(*(void**)(this_ + 4));
            fn_802DA010(GetAreaManager());
            tu80134SetNext(this_, 7);
            break;
        case 20:
            if (!fn_802DA000(GetAreaManager())) {
                *(s32*)(this_ + 0x58) = 4;
                *(s32*)(this_ + 0x4c) = 7;
            }
            fn_8013BBE0(gGraphicsMgr);
            fn_80139D9C(*(void**)(this_ + 4));
            break;
        case 22: {
            s32 r = fn_80441A1C(lbl_8053AEE0);
            if (r == 1) {
                tu80134SetNext(this_, r);
                *(s32*)(this_ + 0x60) = 0;
                *(s32*)(this_ + 0x64) = 0;
            } else {
                *(s32*)(this_ + 0x4c) = r;
            }
            break;
        }
        }
        if (*(s32*)(this_ + 0x58) == 2) {
            *(s32*)(this_ + 0x58) = 4;
        }
    } else if (fd != 0) {
        if (fd == 1) {
            fn_80135A04(this_, *(s32*)(this_ + 0x50));
            *(u8*)(this_ + GAME_CONTEXT_OFFSET(0xfd)) = 2;
        }
        fn_80135494(this_, *(s32*)(this_ + 0x50));
    } else if (fn_802AC8B4(lbl_8053ACA0)) {
        s32 st = *(s32*)(this_ + 0x58);
        if (st == 1) {
            *(s16*)(this_ + 0x7c) = 0;
            if (*(s32*)(this_ + 0x4c) == 9 || *(s32*)(this_ + 0x4c) == 0x16 || *(u8*)(this_ + 0x84) != 0) {
                if (*(void**)(this_ + 4) != 0) {
                    fn_80139BE8(*(void**)(this_ + 4));
                }
                fn_8013B4C0(gGraphicsMgr);
            }
            fn_80135A04(this_, *(s32*)(this_ + 0x50));
            *(s32*)(this_ + 0x58) = 8;
            fn_80135494(this_, *(s32*)(this_ + 0x50));
        } else if (st == 8) {
            fn_80135494(this_, *(s32*)(this_ + 0x50));
        } else if (st == 2) {
            *(s32*)(this_ + 0x58) = 4;
        } else if (st == 4) {
            *(s32*)(this_ + 0x58) = 0;
        } else if (st == 5) {
            Sound_StopBgm(*(void**)(this_ + GAME_CONTEXT_OFFSET(0xa0)), 10);
            if (fn_802B1DB0(lbl_8053ACA8)) {
                fn_804595E4(*(void**)(this_ + GAME_CONTEXT_OFFSET(0xa0)), 0);
            } else {
                fn_804595E4(*(void**)(this_ + GAME_CONTEXT_OFFSET(0xa0)), 1);
            }
            *(s32*)(this_ + 0x58) = 6;
        } else if (st == 6) {
            if (fn_8045959C(*(void**)(this_ + GAME_CONTEXT_OFFSET(0xa0))) == 2) {
                *(s32*)(this_ + 0x58) = 7;
            }
        } else if (st == 7) {
            gGameSharedState[0x21b] = 0xa5;
            if (fn_802B1DB0(lbl_8053ACA8)) {
                if (*(void**)(this_ + 4) != 0) {
                    fn_80139BE8(*(void**)(this_ + 4));
                    delete *(TuOwnedObject**)(this_ + 4);
                    *(void**)(this_ + 4) = 0;
                }
                if (*(void**)(this_ + 0x1c) != 0) {
                    delete *(TuOwnedObject**)(this_ + 0x1c);
                    *(void**)(this_ + 0x1c) = 0;
                }
                if (*(void**)(this_ + 0x28) != 0) {
                    delete *(TuOwnedObject**)(this_ + 0x28);
                    *(void**)(this_ + 0x28) = 0;
                }
                if (*(void**)(this_ + 0x24) != 0) {
                    delete *(TuOwnedObject**)(this_ + 0x24);
                    *(void**)(this_ + 0x24) = 0;
                }
                if (*(void**)(this_ + 0x2c) != 0) {
                    delete *(TuOwnedObject**)(this_ + 0x2c);
                    *(void**)(this_ + 0x2c) = 0;
                }
                if (*(void**)(this_ + 0x30) != 0) {
                    delete *(TuOwnedObject**)(this_ + 0x30);
                    *(void**)(this_ + 0x30) = 0;
                }
                if (*(void**)(this_ + 0x20) != 0) {
                    delete *(TuOwnedObject**)(this_ + 0x20);
                    *(void**)(this_ + 0x20) = 0;
                }
                if (*(void**)(this_ + 0x20) == 0) {
                    u8 group = (*(JKRHeap**)(this_ + 0x98))->changeGroupID(1);
                    void* obj = operator new(Mode1Size, *(JKRHeap**)(this_ + 0x98), 0);
                    if (obj != 0) {
                        obj = fn_803A59E0(obj);
                    }
                    *(void**)(this_ + 0x20) = obj;
                    (*(JKRHeap**)(this_ + 0x98))->changeGroupID(group);
                    *(u8*)(this_ + 0x87) = 0;
                }
                fn_80459508(*(void**)(this_ + GAME_CONTEXT_OFFSET(0xa0)));
                *(s32*)(this_ + 0x4c) = 1;
                *(s32*)(this_ + 0x60) = 0;
                *(s32*)(this_ + 0x64) = 0;
                *(s32*)(this_ + 0x58) = 2;
                forceDeleteAllEmitter__17JPAEmitterManagerFv(*(void**)((char*)GetParticleSystem() + 0xc));
                fn_802B1DE8(lbl_8053ACA8);
                JUTGamePad_sResetOccurred = 0;
                JUTGamePad_sResetCallback = Game_ResetCallback;
                lbl_8053A940 = 0;
            } else {
                fn_802B1BE0(lbl_8053ACA8, 0, 0, 0);
            }
        }
    }
    fn_80459674(*(void**)(this_ + GAME_CONTEXT_OFFSET(0xa0)));
    if (*(u8*)(this_ + 0x95) == 1) {
        *(u8*)(this_ + 0x95) = 0;
        fn_80458658(gSoundMgr, 0);
    }
    fn_8013BBBC(gGraphicsMgr);
    fn_80304FB0(*(void**)(this_ + 0xc));
    *(s32*)(gGameContext + 0xb4) = *(s32*)(gGameContext + 0xb4) * 0x19660d + 0x3c6ef35f;
}

extern "C" s32 Game_CountActivePlayers(void) {
    s32 n = 0;
    for (int i = 0; i < 4; i++) {
        if (*(u8*)(gGameContext + 0x82) & (u8)(1 << i)) {
            n++;
        }
    }
    return n;
}

extern "C" BOOL fn_80138AB0(void) {
    if (*(u8*)(gGameContext + 0x7e) == 1) {
        if (Pad_IsGbaActive(gPadState, PlayerIndexToPadChannel(0)) && Pad_IsGbaActive(gPadState, PlayerIndexToPadChannel(1)) &&
            Pad_IsGbaActive(gPadState, PlayerIndexToPadChannel(2)) && Pad_IsGbaActive(gPadState, PlayerIndexToPadChannel(3))) {
            return TRUE;
        }
    } else if (Pad_IsGbaActive(gPadState, PlayerIndexToPadChannel(0))) {
        return TRUE;
    }
    return FALSE;
}

extern "C" void fn_80139958(void) { fn_8037A708(lbl_8053AD68); }

extern "C" s32 fn_8013997C(s32 i) { return (*(u8*)(gGameContext + 0x83) >> (i * 2)) & 3; }

extern "C" void Game_ResetCallback(s32 a, s32 b) { ResetPad_HandleReset(lbl_8053ACA8, a, b); }

// JASFakeMatchFSA.h makes MWCC initialize the nine shared audio pools once and register their destructors.
void __sinit_tu_80134C04_cpp(void)
{
}

extern "C" void JUTException_waitTime(s32);
extern "C" void fn_8008B8B4(void*, u32*, s32);
extern char* lbl_8053A900;
extern u16 lbl_804655FC[];
extern void* lbl_8053AD70;
extern "C" void fn_8037ADA4(void*);
extern "C" void PlayMenuSound(void*, s32, s32);
extern "C" void fn_804593D4(void*);
extern "C" void JUTGamePad_CRumble_stopMotor(s16, s32);
extern "C" void fn_8008E2B8(void*, s16);
extern "C" u8 GbaLink_GetState(s32);

extern "C" void fn_80134C04(void) {
    s32 i = 0;
    JUTException_waitTime(0xc8);
    struct Pad { u8 p[0x84]; s32 a, b; };
    Pad* pad = (Pad*)lbl_8053A900;
    pad->a = -1;
    pad->b = -1;
    while (lbl_804655FC[i] != 0) {
        u32 key;
        JUTException_waitTime(0x64);
        fn_8008B8B4(lbl_8053A900, &key, 0);
        if (key != 0) {
            if (key == lbl_804655FC[i]) {
                i++;
            } else {
                i = 0;
            }
        }
    }
    pad = (Pad*)lbl_8053A900;
    pad->a = 0;
    pad->b = -1;
}

extern "C" void fn_80134D20(char* this_, u8 flag) {
    *(s32*)(this_ + 0x4c) = 9;
    fn_8037ADA4(lbl_8053AD70);
    *((u8*)lbl_8053AD70 + 0xc) = 1;
    PlayMenuSound(*(void**)(this_ + GAME_CONTEXT_OFFSET(0xa0)), 1, -1);
    if (flag) {
        fn_804593D4(*(void**)(this_ + GAME_CONTEXT_OFFSET(0xa0)));
    }
    char* drive = (char*)fn_8008E328(0);
    *(s32*)(this_ + GAME_CONTEXT_OFFSET(0x10c)) = 0;
    *(s32*)(this_ + GAME_CONTEXT_OFFSET(0x108)) = 0;
    JUTGamePad_CRumble_stopMotor(*(s16*)(drive + 0x7c), 0);
    fn_8008E2B8(drive + 0x68, *(s16*)(drive + 0x7c));
}

extern "C" void fn_80136500(u8* this_) {
    char* g = gGameContext;
    u8 paused = *(u8*)(g + 0x94);
    if (*(u8*)(g + 0x96) != 0) {
        paused = 1;
    }
    if (*(u8*)(g + 0x7e) == 0 && GbaLink_GetState(0)) {
        paused = 1;
    }
    if (this_[GAME_FLAG_FE] == 1 && !paused) {
        this_[GAME_CONTEXT_OFFSET(0xfc)]++;
        if (this_[GAME_CONTEXT_OFFSET(0xfc)] >= 0x3c) {
            this_[GAME_CONTEXT_OFFSET(0xfc)] = 0;
            (*(s32*)(this_ + GAME_CONTEXT_OFFSET(0xf8)))++;
        }
    }
}

extern "C" void* GetAreaManager(void);
extern "C" u8 fn_802DCD0C(void*);
extern "C" u8 fn_802DEBF8(void*);
extern "C" void* Pad_IsTriggered(void*, s32, s32);
extern "C" u8 fn_8037AD34(void*);
extern "C" u8 fn_8037ACC4(void*);
extern "C" u8 fn_8037ADD8(void*);

extern "C" void fn_80136364(char* this_) {
    if (*(u8*)(this_ + GAME_FLAG_FE) != 1) return;
    if (fn_802DCD0C(GetAreaManager())) return;
    if (*(s32*)(gGameContext + 0x4c) == 0xb) return;
    if (Pad_IsTriggered(gPadState, 0x1000, -1) == 0) return;
    if (fn_8037AD34(lbl_8053AD70)) return;
    if (fn_8037ACC4(lbl_8053AD70)) return;
    if (*(u8*)(gGameContext + 0x85) == 1) {
        if (*(s32*)(this_ + 0x54) == 7) {
            fn_801365E8(this_, *(s32*)(this_ + 0x74), *(s32*)(this_ + 0x78), 0);
        } else {
            GameContext_RequestStateChange(this_, *(s32*)(this_ + 0x54), 0);
        }
    } else if (!fn_802DEBF8(gGameContext) && fn_8037ADD8(lbl_8053AD70)) {
        fn_80134D20(this_, 1);
    }
}

extern u32 lbl_804652F0[];
extern "C" void fn_80458F04(void*, u32);
extern "C" void Sound_StartBgm(void*, u32, s32, u8);

extern "C" void fn_80138B7C(char* this_) {
    s32 cnt = *(s32*)((char*)GetAreaManager() + 0x1328c);
    s32 st = *(s32*)((char*)GetAreaManager() + 0x34);
    if (st == 0x11) return;
    if (*(u8*)(gGameContext + 0x7f) == 1) {
        if (st == 0x14 || st == 0x1e) {
            fn_80458F04(*(void**)(this_ + GAME_CONTEXT_OFFSET(0xa0)), lbl_804652F0[st]);
        } else {
            Sound_StartBgm(*(void**)(this_ + GAME_CONTEXT_OFFSET(0xa0)), lbl_804652F0[st], 0, cnt);
            char* m = (char*)GetAreaManager();
            *(s32*)(m + 0x1328c) = cnt + 1;
        }
    } else if (st != 0x19) {
        if (*(u8*)(this_ + 0x86) == 0) {
            Sound_StartBgm(*(void**)(this_ + GAME_CONTEXT_OFFSET(0xa0)), 0x1000004, 0, 0);
        } else {
            Sound_StartBgm(*(void**)(this_ + GAME_CONTEXT_OFFSET(0xa0)), 0x100000d, 0, 0);
        }
    } else {
        Sound_StartBgm(*(void**)(this_ + GAME_CONTEXT_OFFSET(0xa0)), 0x1000019, 0, 0);
    }
}

#include "JSystem/J2D/J2DPicture.h"
#include "JSystem/JKernel/JKRFileLoader.h"
extern char lbl_8053CDB0[8];
extern "C" char* strcpy(char*, const char*);
extern "C" void fn_8013BE04(void*);
extern "C" void fn_802ACB58(void*);
extern "C" void getInstance__10ScreenFadeFv(void);
extern "C" void fn_80119D48(void);
extern "C" void GetDemoState(void);
extern "C" void fn_801190E4(void);
extern "C" f32 FormatMessageAndMeasure(char*, s32, s32, s32, s32);

struct BootCfgB { u8 pad[0x21a]; u8 m21A, m21B; u8 pad2[0x249 - 0x21c]; u8 m249; };

inline f32 randF_80138C9C(char* game = gGameContext, int multiplier = 0x19660d) {
    u32* seed = (u32*)(game + GAME_RNG_SEED);
    *seed = multiplier * *seed + 1013904223;
    u32 bits = (*seed >> 9) | 0x3f800000;
    return *(f32*)&bits - 1.0f;
}

extern "C" void fn_80138C9C(char* this_) {
    struct LocalGame {
        u8 pad0[0x10];
        void* m10;
        u8 pad14[0x38];
        s32 m4c;
        s32 m50;
        s32 m54;
        s32 m58;
        s32 m5c;
        s32 m60;
        s32 m64;
        s32 m68;
        s32 m6c;
        s32 m70;
        u8 pad74[0xa];
        u8 m7e;
        u8 m7f;
        u8 m80;
        u8 m81;
        u8 m82;
        u8 m83;
        u8 m84;
        u8 m85;
        u8 m86;
        u8 pad87[0xd];
        u8 m94;
        u8 m95;
        u8 m96;
        u8 pad97[0x9];
        u8* ma0;
        u8 pada4[0x10];
        JMARandFast mRnd;
        u8 padb8[0x8];
        J2DTextBox* mc0;
        J2DTextBox* mc4;
        char mc8[0x28];
        f32 mf0;
        f32 mf4;
        u8 padf8[0x7];
        u8 mff;
        u8 pad100[0x8];
        s32 m108;
        s32 m10c;
    };
    LocalGame* self = (LocalGame*)this_;
    self->ma0[5] = 4;
    fn_8013BE04(gGraphicsMgr);
    fn_802ACB58(self->m10);
    getInstance__10ScreenFadeFv();
    fn_80119D48();
    GetDemoState();
    fn_801190E4();
    BootCfgB* cfg = (BootCfgB*)gGameSharedState;
    self->m5c = 0;
    self->m94 = 0;
    self->m96 = 0;
    self->m10c = 0;
    self->m108 = 0;
    self->m58 = 0;
    if (cfg->m21A != 0xa7) {
        cfg->m21A = 0xa7;
        self->m4c = 1;
    } else {
        if (cfg->m21B != 0xa5) {
            cfg->m249 = 1;
            GameContext_RequestStateChange(this_, 2, 0);
        } else {
            GameContext_RequestStateChange(this_, 1, 0);
        }
        cfg->m21B = 0;
    }
    self->m60 = 0;
    self->m64 = 0;
    self->m68 = 0;
    self->mRnd.setSeed(19750304);
    self->m70 = 0;
    self->m80 = 0;
    self->m81 = 0;
    self->m7e = 1;
    self->m7f = 1;
    self->m82 = 0;
    self->m83 = 0;
    self->mff = 0;
    self->mf0 = 0.0f;
    self->m86 = (s32)(50.0f * ((LocalGame*)gGameContext)->mRnd.get_ufloat_1()) & 1;
    self->mf4 = FormatMessageAndMeasure(self->mc8, 0x42, 0, 0, 0);
    strcpy(self->mc4->getStringPtr(), self->mc8);
    strcpy(self->mc0->getStringPtr(), self->mc8);
}

extern "C" u8 lbl_8049EF20[];
extern "C" void __dl__FPv(void* p);
extern "C" void fn_8007A298(void* p);
extern "C" void fn_803007A0(void);
extern "C" void releaseSound__14JAISoundHandleFv(void* p);
extern "C" void destroy__7JKRHeapFv(void* p);
// Releases the game context's resources and optionally frees the context itself.
extern "C" void* fn_80138E78(GameContext* context, s16 deleteFlag) {
    void* soundState;
    void* primaryPad;

    if (context != 0) {
        context->vtable = lbl_8049EF20;
        primaryPad = fn_8008E328(0);
        context->unk_0x10c = 0;
        context->unk_0x108 = 0;
        JUTGamePad_CRumble_stopMotor(*(s16*)((u8*)primaryPad + 0x7c), 0);
        fn_8008E2B8((u8*)primaryPad + 0x68, *(s16*)((u8*)primaryPad + 0x7c));
        if (context->unk_0x104 != 0) {
            __dl__FPv(context->unk_0x104);
        }
        if (context->unk_0x04 != 0) {
            delete context->unk_0x04;
            context->unk_0x04 = 0;
        }
        delete context->messageMgr;
        context->messageMgr = 0;

        delete (TuOwnedObject*)gGraphicsMgr;
        delete context->unk_0x08;

        delete context->unk_0x0c;

        delete context->unk_0x10;

        if (context->unk_0x20 != 0) {
            delete context->unk_0x20;
            context->unk_0x20 = 0;
        }
        if (context->unk_0x28 != 0) {
            delete context->unk_0x28;
            context->unk_0x28 = 0;
        }
        if (context->unk_0x24 != 0) {
            delete context->unk_0x24;
            context->unk_0x28 = 0;
        }
        if (context->unk_0x2c != 0) {
            delete context->unk_0x2c;
            context->unk_0x2c = 0;
        }
        if (context->unk_0x30 != 0) {
            delete context->unk_0x30;
            context->unk_0x30 = 0;
        }
        if (context->unk_0x1c != 0) {
            delete context->unk_0x1c;
            context->unk_0x1c = 0;
        }
        fn_8007A298(*(void**)(gGameSharedState + SHARED_STATE_OFFSET(0x24)));
        fn_8007A298(*(void**)(gGameSharedState + SHARED_STATE_OFFSET(0x38)));
        fn_8007A298(*(void**)(gGameSharedState + SHARED_STATE_OFFSET(0x40)));
        fn_8007A298(*(void**)(gGameSharedState + SHARED_STATE_OFFSET(0x44)));
        delete context->unk_0x34;
        context->unk_0x34 = 0;

        delete context->unk_0x38;
        context->unk_0x38 = 0;

        delete context->unk_0x3c;
        context->unk_0x3c = 0;

        delete context->unk_0x40;
        context->unk_0x40 = 0;

        (context->uiArchive)->v1();
        (context->unk_0xa8)->v1();
        (*(TuVtable7**)(gGameSharedState + SHARED_STATE_OFFSET(0x20)))->v1();
        fn_803007A0();
        soundState = context->soundState;
        if (soundState != 0) {
            if ((u32)soundState + SOUND_OFFSET(0x84) != 0) {
                releaseSound__14JAISoundHandleFv((u8*)soundState + SOUND_OFFSET(0x84));
            }
            if ((u32)soundState + SOUND_OFFSET(0x80) != 0) {
                releaseSound__14JAISoundHandleFv((u8*)soundState + SOUND_OFFSET(0x80));
            }
            __dl__FPv(soundState);
        }
        destroy__7JKRHeapFv(context->resourceHeap);
        delete context->unk_0xb8;
        context->unk_0xb8 = 0;

        delete context->unk_0xbc;
        context->unk_0xbc = 0;

        delete context->unk_0xc0;
        context->unk_0xc0 = 0;

        delete context->unk_0xc4;
        context->unk_0xc4 = 0;

        destroy__7JKRHeapFv(context->gameHeap);
#if defined(VERSION_G4SP01)
        destroy__7JKRHeapFv(context->palHeap);
#endif
        if (deleteFlag > 0) {
            __dl__FPv(context);
        }
    }
    return context;
}

extern u8 lbl_8049EF20[];
extern u8* sManager__8JUTVideo;
extern const f32 lbl_8053CD80;
extern const f32 lbl_8053CD84;
extern const f32 lbl_8053CD8C;
extern const f32 lbl_8053CD90;
extern const f32 lbl_8053CDB8;
extern const f32 lbl_8053CDBC;
extern "C" void* __ct__6MsgMgrFv(void*);
extern "C" void* __ct__10J2DPictureFPC7ResTIMG(void*, const void*);
extern "C" void* fn_8013BFEC(void*, void*);
extern "C" void* fn_802ACBE8(void*);
extern "C" void* fn_803DA8FC(void*);
extern "C" void* fn_8044243C(void*);
extern "C" void* fn_80440FDC(void*);
extern "C" void* fn_80431D84(void*);
extern "C" void* GetSharedArchiveResource(u32, void*);
#if defined(VERSION_G4SP01)
extern "C" void* UI_GetArchive4CResource(u32, void*);
extern "C" s32 fn_800219A0(void);
extern char lbl_8055A318[8];
#endif
extern "C" void fn_8008C494(void*);
extern "C" void fn_8008C484(void*);
extern "C" void __ct__Q25JMath13TRandom_fast_FUl(void*, u32);
#pragma opt_propagation on
extern "C" void* __ct__10J2DTextBoxFUxRCQ29JGeometry8TBox2_f_PCcPCcs18J2DTextBoxHBinding18J2DTextBoxVBinding(void*,u64,const JGeometry::TBox2f&,const char*,const char*,s16,s32,s32);
extern "C" void* fn_80139300(char* this_) {
#if defined(VERSION_G4SP01)
    enum { TextOffset = 0xd60, AltTextOffset = 0xd74, ReportOffset = 0xd88 };
#else
    enum { TextOffset = 0x5f8, AltTextOffset = 0x60c, ReportOffset = 0x620 };
#endif
    u8* base = (u8*)lbl_804652F0;
    *(void**)this_ = lbl_8049EF20;
    __ct__Q25JMath13TRandom_fast_FUl(this_ + GAME_RNG_SEED, 0);
    gGameContext = this_;
    *(s32*)(this_ + GAME_CONTEXT_OFFSET(0x9c)) = *(s32*)(gGameSharedState + 4);
    *(s32*)(this_ + 0x98) = *(s32*)(gGameSharedState + 8);
#if defined(VERSION_G4SP01)
    *(JKRHeap**)(this_ + 0x9c) = *(JKRHeap**)(gGameSharedState + 0xc);
#endif
    *(s32*)(this_ + GAME_CONTEXT_OFFSET(0xa0)) = *(s32*)(gGameSharedState + SHARED_STATE_OFFSET(0xc));
    *(s32*)(this_ + GAME_UI_ARCHIVE) = *(s32*)(gGameSharedState + SHARED_EFFECT_ARCHIVE);
    *(s32*)(this_ + GAME_CONTEXT_OFFSET(0xa8)) = *(s32*)(gGameSharedState + SHARED_STATE_OFFSET(0x1c));
    JKRHeap* heap = *(JKRHeap**)(this_ + 0x98);
    heap->becomeCurrentHeap();

    void* p = operator new(MsgMgrSize, *(JKRHeap**)(this_ + 0x98), 0);
    if (p != 0) {
        p = __ct__6MsgMgrFv(p);
    }
    *(void**)(this_ + 0x18) = p;

    p = operator new(0x3c, *(JKRHeap**)(this_ + 0x98), 0);
    if (p != 0) {
        p = fn_8013BFEC(p, *(JKRHeap**)(this_ + 0x98));
    }
    gGraphicsMgr = (char*)p;

    *(s32*)(this_ + 8) = *(s32*)(gGameSharedState + SHARED_STATE_OFFSET(0x5c));
    *(s32*)(this_ + 0xc) = *(s32*)(gGameSharedState + SHARED_STATE_OFFSET(0x60));

    p = operator new(0x1c, *(JKRHeap**)(this_ + 0x98), 0);
    if (p != 0) {
        p = fn_802ACBE8(p);
    }
    *(void**)(this_ + 0x10) = p;

    p = operator new(0x24, *(JKRHeap**)(this_ + 0x98), 0);
    if (p != 0) {
        p = fn_803DA8FC(p);
    }
    *(void**)(this_ + 0x34) = p;

    p = operator new(0x28, *(JKRHeap**)(this_ + 0x98), 0);
    if (p != 0) {
        p = fn_8044243C(p);
    }
    *(void**)(this_ + 0x38) = p;

    p = operator new(0x14, *(JKRHeap**)(this_ + 0x98), 0);
    if (p != 0) {
        p = fn_80440FDC(p);
    }
    *(void**)(this_ + 0x3c) = p;

    p = operator new(0xf0, *(JKRHeap**)(this_ + 0x98), 0);
    if (p != 0) {
        p = fn_80431D84(p);
    }
    *(void**)(this_ + 0x40) = p;

    *(s32*)(this_ + GAME_CONTEXT_OFFSET(0xac)) = 0;
    *(s32*)(this_ + GAME_CONTEXT_OFFSET(0xb0)) = 0;
    *(s32*)(this_ + 4) = 0;
    *(s32*)(this_ + 0x1c) = 0;
    *(s32*)(this_ + 0x28) = 0;
    *(s32*)(this_ + 0x24) = 0;
    *(s32*)(this_ + 0x2c) = 0;
    *(s32*)(this_ + 0x30) = 0;
    *(u8*)(this_ + GAME_CONTEXT_OFFSET(0xfd)) = 0;
    *(u8*)(this_ + 0x84) = 0;
    *(s32*)(this_ + 0x54) = 0;
    *(u8*)(this_ + 0x85) = 0;
    *(s32*)(this_ + 0x74) = 0;
    *(s32*)(this_ + 0x78) = 0;
    *(u8*)(this_ + 0x86) = 0;
    *(u8*)(this_ + 0x88) = 0;
    *(u8*)(this_ + 0x94) = 0;
    *(u8*)(this_ + 0x95) = 0;
    *(u8*)(this_ + 0x96) = 0;
    *(s32*)(this_ + GAME_CONTEXT_OFFSET(0x10c)) = 0;
    *(s32*)(this_ + GAME_CONTEXT_OFFSET(0x108)) = 0;
    *(s16*)(this_ + 0x7c) = 0;

    u8 group = (*(JKRHeap**)(this_ + 0x98))->changeGroupID(1);
    p = operator new(Mode1Size, *(JKRHeap**)(this_ + 0x98), 0);
    if (p != 0) {
        p = fn_803A59E0(p);
    }
    *(void**)(this_ + 0x20) = p;
    (*(JKRHeap**)(this_ + 0x98))->changeGroupID(group);
    *(u8*)(this_ + 0x87) = 0;

#if defined(VERSION_G4SP01)
    void* tex = UI_GetArchive4CResource('TIMG', base + 0xc3c);
#else
    void* tex = GetSharedArchiveResource(0x54494d47, base + 0x5e8);
#endif
    p = operator new(0x168, *(JKRHeap**)(this_ + 0x98), 0);
    if (p != 0) {
        p = __ct__10J2DPictureFPC7ResTIMG(p, tex);
    }
    *(void**)(this_ + GAME_CONTEXT_OFFSET(0xb8)) = p;
    (*(J2DPicture**)(this_ + GAME_CONTEXT_OFFSET(0xb8)))->setBlackWhite(JUtility::TColor(0, 0, 0, 0), JUtility::TColor(255, 210, 0, 255));
#if defined(VERSION_G4SP01)
    if (fn_800219A0() == 1) {
        tex = UI_GetArchive4CResource('TIMG', lbl_8055A318);
    } else {
        tex = (*(JKRFileLoader**)(gGameContext + GAME_UI_ARCHIVE))->getResource('TIMG', lbl_8055A318);
    }
#else
    tex = (*(JKRFileLoader**)(gGameContext + GAME_UI_ARCHIVE))->getResource('TIMG', lbl_8053CDB0);
#endif
    p = operator new(0x168, *(JKRHeap**)(this_ + 0x98), 0);
    if (p != 0) {
        p = __ct__10J2DPictureFPC7ResTIMG(p, tex);
    }
    *(void**)(this_ + GAME_CONTEXT_OFFSET(0xbc)) = p;

#if defined(VERSION_G4SP01)
    if (fn_800219A0() == 2) {
#else
    if (((s32 (*)(void))fn_80021840)() == 2) {
#endif
        *(J2DTextBox**)(this_ + GAME_CONTEXT_OFFSET(0xc0)) = new (*(JKRHeap**)(this_ + 0x98), 0) J2DTextBox('TEXT1',
            JGeometry::TBox2f(-30000.0f, 210.0f, 60000.0f + (s32)JUTVideo::getManager()->getFbWidth(), 180.0f),
            (char*)(base + TextOffset), this_ + GAME_CONTEXT_OFFSET(0xc8), 0x28, (J2DTextBoxHBinding)0, (J2DTextBoxVBinding)0);
        *(J2DTextBox**)(this_ + GAME_CONTEXT_OFFSET(0xc4)) = new (*(JKRHeap**)(this_ + 0x98), 0) J2DTextBox('TEXT2',
            JGeometry::TBox2f(-29997.0f, 213.0f, 60000.0f + (s32)JUTVideo::getManager()->getFbWidth(), 180.0f),
            (char*)(base + TextOffset), this_ + GAME_CONTEXT_OFFSET(0xc8), 0x28, (J2DTextBoxHBinding)0, (J2DTextBoxVBinding)0);
    } else {
        *(J2DTextBox**)(this_ + GAME_CONTEXT_OFFSET(0xc0)) = new (*(JKRHeap**)(this_ + 0x98), 0) J2DTextBox('TEXT1',
            JGeometry::TBox2f(-30000.0f, 210.0f, 60000.0f + (s32)JUTVideo::getManager()->getFbWidth(), 180.0f),
            (char*)(base + AltTextOffset), this_ + GAME_CONTEXT_OFFSET(0xc8), 0x28, (J2DTextBoxHBinding)0, (J2DTextBoxVBinding)0);
        *(J2DTextBox**)(this_ + GAME_CONTEXT_OFFSET(0xc4)) = new (*(JKRHeap**)(this_ + 0x98), 0) J2DTextBox('TEXT2',
            JGeometry::TBox2f(-29997.0f, 213.0f, 60000.0f + (s32)JUTVideo::getManager()->getFbWidth(), 180.0f),
            (char*)(base + AltTextOffset), this_ + GAME_CONTEXT_OFFSET(0xc8), 0x28, (J2DTextBoxHBinding)0, (J2DTextBoxVBinding)0);
    }
    (*(J2DTextBox**)(this_ + GAME_CONTEXT_OFFSET(0xc0)))->setBlackWhite(JUtility::TColor(0x50502800), JUtility::TColor(0xffff50ff));
    (*(J2DTextBox**)(this_ + GAME_CONTEXT_OFFSET(0xc4)))->setFontColor(JUtility::TColor(0xff), JUtility::TColor(0xff));
    *(s32*)(this_ + GAME_CONTEXT_OFFSET(0x104)) = 0;

    fn_8008C494(base + ReportOffset);
    fn_8008C484((void*)fn_80134C04);
    return this_;
}
#pragma opt_propagation reset
#include "JSystem/JAudio/JASFakeMatchFSA.h"
