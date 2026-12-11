// tu_80134C04: .text 0x80134C04-0x80139BE8
// Function bodies adapted from EverydaySimpleDev/FSA-Decomp (CC0).
#include "types.h"
#include "JSystem/JKernel/JKRHeap.h"
#include "JSystem/JGeometry/Box.h"
#include "JSystem/J3D/J3DSys.h"
#include "JSystem/JFramework/JFWDisplay.h"
#include "JSystem/J2D/J2DPicture.h"
void* operator new(unsigned long size, JKRHeap* heap, int align);

extern "C" void fn_80139BE8(void* p);
extern "C" void* fn_8013A538(void* p, void* heap);
extern "C" void fn_8013A1A4(void* p);
extern "C" void* fn_8037A8D4(void* p);
extern "C" void* fn_803A59E0(void* p);
extern "C" void* fn_803DFF40(void* p);
extern "C" void* fn_803D0264(void* p);
extern "C" void* fn_803A8884(void* p);
extern "C" void* fn_8039027C(void* p);
extern "C" void fn_8013BE04(void*);
extern "C" void* fn_802D6A9C(void);
extern "C" void fn_80139958(void);
extern u32 lbl_804652F0[];
extern void* lbl_8053AD80;
extern u8 lbl_8050EC80[];
extern "C" void fn_80158B3C(void*);
extern "C" void fn_80390088(void*);
extern "C" void fn_80458F04(void*, u32);
extern "C" void fn_80458FF0(void*, u32, s32, u8);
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

extern u8 lbl_80529DEC[];
extern u8 lbl_8049ED88[];

// fn_80134DE4(this, code, param) - a "set disc-error/status code" method.
// No-op if the boot-config struct's byte (lbl_80529DEC->0x246, the SAME
// struct main() itself reads/writes) is 0. Otherwise re-fetches the DVD
// drive status object (fn_8008E328) and dispatches on `code`: 1-4 set a
// fixed retry-wait timer; 5-9 display a disc-error message string via
// fn_8008E1FC (each code picks a different message-table entry) then set
// a follow-up code; 10 uses `param` (or a default); anything else stores
// `code` verbatim.
extern "C" void fn_80134DE4(void* this_, s32 code, s32 param) {
    char* t = (char*)this_;
    u8* msgTable = lbl_8049ED88;
    if (*(u8*)(lbl_80529DEC + 0x246) == 0) {
        return;
    }

    char* drive = (char*)fn_8008E328(0);
    *(s32*)(t + 0x10c) = 0;

    if (code == 1) {
        *(s32*)(t + 0x108) = 0x1e;
    } else if (code == 2) {
        *(s32*)(t + 0x108) = 0x3c;
    } else if (code == 3) {
        *(s32*)(t + 0x108) = 0x5a;
    } else if (code == 4) {
        *(s32*)(t + 0x108) = 0x78;
    } else if (code == 5) {
        fn_8008E1FC(drive + 0x68, msgTable + 0xd0, 0, 0x3c);
        *(s32*)(t + 0x10c) = 1;
        *(s32*)(t + 0x108) = 0x41a;
    } else if (code == 6) {
        fn_8008E1FC(drive + 0x68, msgTable + 0x158, 0, 0x3c);
        *(s32*)(t + 0x10c) = 1;
        *(s32*)(t + 0x108) = 0x5b;
    } else if (code == 7) {
        fn_8008E1FC(drive + 0x68, msgTable + 0x168, 0, 0x3c);
        *(s32*)(t + 0x10c) = 1;
        *(s32*)(t + 0x108) = 0x5b;
    } else if (code == 8) {
        fn_8008E1FC(drive + 0x68, msgTable + 0x178, 0, 0x3c);
        *(s32*)(t + 0x10c) = 1;
        *(s32*)(t + 0x108) = 0x5b;
    } else if (code == 9) {
        fn_8008E1FC(drive + 0x68, msgTable + 0x188, 0, 0x3c);
        *(s32*)(t + 0x10c) = 1;
        *(s32*)(t + 0x108) = 0x5b;
    } else if (code == 10) {
        s32 val10 = param;
        if (param == 0) {
            val10 = 0x78;
        }
        *(s32*)(t + 0x108) = val10;
    } else {
        *(s32*)(t + 0x108) = code;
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
extern char* lbl_8053AB10;
extern char* lbl_8053AAF8;
extern void* lbl_8053AF80;
extern "C" void fn_80458658(void*, s32);
extern "C" void fn_80021840(void);
extern "C" void fn_802AC8AC(void*, s32);
extern void* lbl_8053ACA0;
extern void* lbl_8053ACA8;

extern "C" void fn_80134CC0(void* this_, s32 v) { *(s32*)((char*)this_ + 0x108) = v; }

extern "C" BOOL fn_80134CC8(char* this_) {
    bool ok;
    if (*(s32*)(this_ + 0x4c) == 0xb) {
        ok = TRUE;
    } else {
        ok = *(u8*)(this_ + 0x88) == 2;
    }
    if (ok) {
        return *(u8*)(*(char**)(lbl_8053AB10 + 0x2c) + 0xc) == 0;
    }
    return FALSE;
}

extern "C" void fn_80134D14(void*, u8 v) { *(u8*)(lbl_8053AAF8 + 0x88) = v; }

extern "C" void fn_80134FE0(u8* this_, u8 v) {
    this_[0x94] = v;
    if (this_[0x94] == 1) {
        fn_80458658(lbl_8053AF80, this_[0x94]);
    } else {
        this_[0x95] = 1;
    }
}

extern "C" void fn_80135020(char* this_, s32 which) {
    switch (which) {
    case 7:
        if (*(void**)(this_ + 4) == 0) {
            void* p = operator new(0x38, *(JKRHeap**)(this_ + 0x98), 0);
            if (p != 0) {
                p = fn_8013A538(p, *(void**)(this_ + 0x98));
            }
            *(void**)(this_ + 4) = p;
            fn_8013BE04(lbl_8053AB10);
            if (*(u8*)(lbl_8053AAF8 + 0x7f) != 0) {
                s32 b = *(s32*)(lbl_80529DEC + 0x11c);
                s32 a = *(s32*)(lbl_80529DEC + 0x118);
                char* drive = (char*)fn_802D6A9C();
                *(s32*)(drive + 4) = a;
                *(s32*)(drive + 8) = b;
            } else {
                s32 b = *(s32*)(lbl_80529DEC + 0x12c);
                s32 a = *(s32*)(lbl_80529DEC + 0x128);
                char* drive = (char*)fn_802D6A9C();
                *(s32*)(drive + 4) = a;
                *(s32*)(drive + 8) = b;
            }
            fn_8013A1A4(*(void**)(this_ + 4));
        }
        break;
    case 12:
        if (*(void**)(this_ + 0x1c) == 0) {
            u8 group = (*(JKRHeap**)(this_ + 0x98))->changeGroupID(1);
            void* p = operator new(0x20, *(JKRHeap**)(this_ + 0x98), 0);
            if (p != 0) {
                p = fn_8037A8D4(p);
            }
            *(void**)(this_ + 0x1c) = p;
            (*(JKRHeap**)(this_ + 0x98))->changeGroupID(group);
            fn_80139958();
        }
        break;
    case 1:
        if (*(void**)(this_ + 0x20) == 0) {
            u8 group = (*(JKRHeap**)(this_ + 0x98))->changeGroupID(1);
            void* p = operator new(0x158, *(JKRHeap**)(this_ + 0x98), 0);
            if (p != 0) {
                p = fn_803A59E0(p);
            }
            *(void**)(this_ + 0x20) = p;
            (*(JKRHeap**)(this_ + 0x98))->changeGroupID(group);
            this_[0x87] = 0;
        }
        break;
    case 2:
    case 5:
        if (*(void**)(this_ + 0x28) == 0) {
            u8 group = (*(JKRHeap**)(this_ + 0x98))->changeGroupID(1);
            void* p = operator new(0x120, *(JKRHeap**)(this_ + 0x98), 0);
            if (p != 0) {
                p = fn_803DFF40(p);
            }
            *(void**)(this_ + 0x28) = p;
            (*(JKRHeap**)(this_ + 0x98))->changeGroupID(group);
        }
        break;
    case 3:
        if (*(void**)(this_ + 0x24) == 0) {
            u8 group = (*(JKRHeap**)(this_ + 0x98))->changeGroupID(1);
            void* p = operator new(0x1ac, *(JKRHeap**)(this_ + 0x98), 0);
            if (p != 0) {
                p = fn_803D0264(p);
            }
            *(void**)(this_ + 0x24) = p;
            (*(JKRHeap**)(this_ + 0x98))->changeGroupID(group);
        }
        break;
    case 4:
        if (*(void**)(this_ + 0x2c) == 0) {
            u8 group = (*(JKRHeap**)(this_ + 0x98))->changeGroupID(1);
            void* p = operator new(0x10, *(JKRHeap**)(this_ + 0x98), 0);
            if (p != 0) {
                p = fn_803A8884(p);
            }
            *(void**)(this_ + 0x2c) = p;
            (*(JKRHeap**)(this_ + 0x98))->changeGroupID(group);
        }
        break;
    case 6:
        if (*(void**)(this_ + 0x30) == 0) {
            u8 group = (*(JKRHeap**)(this_ + 0x98))->changeGroupID(1);
            void* p = operator new(0x10, *(JKRHeap**)(this_ + 0x98), 0);
            if (p != 0) {
                p = fn_8039027C(p);
            }
            *(void**)(this_ + 0x30) = p;
            (*(JKRHeap**)(this_ + 0x98))->changeGroupID(group);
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
extern "C" void* fn_80401E10(const char* name, s32 a, void* heap);
extern f32 lbl_8053CD50;

static inline void tu80134_heapReport(char* this_, const char* fmt) {
    f32 t = (s32)(*(JKRHeap**)(this_ + 0x98))->getTotalFreeSize();
    f32 total = t * lbl_8053CD50;
    f32 f = (s32)(*(JKRHeap**)(this_ + 0x98))->getFreeSize();
    OSReport(fmt, f * lbl_8053CD50, total);
}

static inline void* tu80134_load(const char* name) {
    return fn_80401E10(name, 0, *(void**)(lbl_80529DEC + 8));
}

static inline u32 tu80134SoundID(const s32 st) {
    const u32* table = lbl_804652F0;
    return table[st];
}

static inline void tu80134PlayTransition(char* const this_) {
u32 uVar1 = *(u32*)((char*)fn_802D6A9C() + 0x1328c);
                    s32 st = *(s32*)((char*)fn_802D6A9C() + 0x34);
                    if (st != 0x11) {
                        if (*(u8*)(lbl_8053AAF8 + 0x7f) == 1) {
                            if (st == 0x14 || st == 0x1e) {
                                fn_80458F04(*(void**)(this_ + 0xa0), tu80134SoundID(st));
                            } else {
                                u32 id = tu80134SoundID(st);
                                fn_80458FF0(*(void**)(this_ + 0xa0), id, 0, (u8)uVar1);
                                char* manager = (char*)fn_802D6A9C();
                                *(u32*)(manager + 0x1328c) = uVar1 + 1;
                            }
                         } else if (st != 0x19) {
                            if (*(u8*)(this_ + 0x86) == 0) {
                                fn_80458FF0(*(void**)(this_ + 0xa0), 0x1000004, 0, 0);
                            } else {
                                fn_80458FF0(*(void**)(this_ + 0xa0), 0x100000d, 0, 0);
                            }
                        } else {
                            fn_80458FF0(*(void**)(this_ + 0xa0), 0x1000019, 0, 0);
                        }
                    }
}

extern "C" void fn_80135494(char* this_, s32 cmd) {
    u8 bVar2 = 0;
    if ((cmd == 2 && *(s32*)(this_ + 0x4c) != 2 && *(s32*)(this_ + 0x4c) != 5) ||
        (cmd == 5 && *(s32*)(this_ + 0x4c) != 2 && *(s32*)(this_ + 0x4c) != 5) ||
        (u32)(cmd - 3) <= 1 || cmd == 6 || (cmd == 7 && *(u32*)(this_ + 4) == 0)) {
        char* obj = *(char**)(this_ + 0xac);
        if (*(u8*)(obj + 4) != 1) {
            return;
        }
        if (*(char**)(this_ + 0xb0) != 0 && *(u8*)(*(char**)(this_ + 0xb0) + 4) != 1) {
            return;
        }
        switch (cmd) {
        case 7:
            *(s32*)(lbl_80529DEC + 0x10) = *(s32*)(obj + 0x14);
            *(s32*)(lbl_80529DEC + 0x4c) = *(s32*)(*(char**)(this_ + 0xb0) + 0x14);
            fn_80135020(this_, 7);
            break;
        case 2:
        case 5:
            if (*(s32*)(this_ + 0x4c) != 2 && *(s32*)(this_ + 0x4c) != 5) {
                *(s32*)(lbl_80529DEC + 0x2c) = *(s32*)(obj + 0x14);
                fn_80135020(this_, 2);
            }
            break;
        case 3:
            *(s32*)(lbl_80529DEC + 0x30) = *(s32*)(obj + 0x14);
            fn_80135020(this_, 3);
            break;
        case 4:
            *(s32*)(lbl_80529DEC + 0x28) = *(s32*)(obj + 0x14);
            fn_80135020(this_, 4);
            break;
        case 6:
            *(s32*)(lbl_80529DEC + 0x34) = *(s32*)(obj + 0x14);
            fn_80135020(this_, 6);
            fn_80390088(lbl_8053AD80);
            break;
        }
        obj = *(char**)(this_ + 0xac);
        if (obj != 0) {
            ((TuStateObject*)obj)->v0(1);
        }
        obj = *(char**)(this_ + 0xb0);
        if (obj != 0) {
            ((TuStateObject*)obj)->v0(1);
        }
        bVar2 = 1;
    } else if (cmd == 0xc && lbl_80529DEC[0x24d] == 1 && *(s16*)(this_ + 0x7c) < 0x78) {
        *(s16*)(this_ + 0x7c) = *(s16*)(this_ + 0x7c) + 1;
        return;
    }
    if (!bVar2 && (*(s32*)(this_ + 0x50) == 1 || *(s32*)(this_ + 0x50) == 5 ||
                   *(s32*)(this_ + 0x50) == 2 || *(s32*)(this_ + 0x50) == 0xc)) {
        *(s32*)(this_ + 0x60) = 0;
    }
    *(s32*)(this_ + 0x4c) = *(s32*)(this_ + 0x50);
    if (*(s32*)(this_ + 0x4c) == 1 || *(s32*)(this_ + 0x4c) == 6) {
        fn_80158B3C(*(void**)(lbl_8053AB10 + 0x2c));
    }
    *(s32*)(this_ + 0x64) = 0;
    if (*(u8*)(this_ + 0xfd) == 0) {
        if (*(s32*)(this_ + 0x50) == 0x11) {
            *(s32*)(this_ + 0x58) = 3;
        } else {
            *(s32*)(this_ + 0x58) = 2;
        }
    } else {
        *(u8*)(this_ + 0xfd) = 0;
    }
    if (*(s32*)(this_ + 0x4c) == 7) {
        if (bVar2) {
            {
                char* g = lbl_8053AAF8;
                g[0xfe] = 1;
                g[0xfc] = 0;
                *(s32*)(g + 0xf8) = 0;
            }
            if (*(s32*)((char*)fn_802D6A9C() + 0x3c) != 0) {
                *(s32*)(this_ + 0x60) = 0;
            } else {
                *(s32*)(this_ + 0x60) = 4;
                if (*(s32*)((char*)fn_802D6A9C() + 4) != 0 || *(s32*)((char*)fn_802D6A9C() + 8) != 0 ||
                    (*(s32*)((char*)fn_802D6A9C() + 4) == 0 && *(s32*)((char*)fn_802D6A9C() + 8) == 0 &&
                     (*(s32*)(lbl_8050EC80 + *(s32*)(lbl_8050EC80 + 0x10) * 0xc8 + 0x28) & 1) != 0)) {
                    tu80134PlayTransition(this_);
                }
            }
        } else if (*(s32*)(this_ + 0x50) == 0xe) {
            *(s32*)(this_ + 0x60) = 4;
            tu80134PlayTransition(this_);
        }
    }
}

extern "C" void* fn_8013C824(void);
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
            if (*(u8*)(lbl_8053AAF8 + 0x7f) != 0) {
                char buf[0x20];
                if (((s32 (*)(void))fn_80021840)() == 2) {
                    strcpy(buf, base + 0x350);
                } else if (((s32 (*)(void))fn_80021840)() == 0 || ((s32 (*)(void))fn_80021840)() == 1) {
                    strcpy(buf, base + 0x360);
                }
                strcat(buf, ((char**)(lbl_8049ED88 + *(s32*)(lbl_80529DEC + 0x118) * 16))[*(s32*)(lbl_80529DEC + 0x11c)]);
                *(void**)(this_ + 0xac) = tu80134_load(buf);
            } else if (((s32 (*)(void))fn_80021840)() == 2) {
                *(void**)(this_ + 0xac) = tu80134_load(base + 0x374);
            } else if (((s32 (*)(void))fn_80021840)() == 0 || ((s32 (*)(void))fn_80021840)() == 1) {
                *(void**)(this_ + 0xac) = tu80134_load(base + 0x390);
            }
            if (((s32 (*)(void))fn_80021840)() == 2) {
                *(void**)(this_ + 0xb0) = tu80134_load(base + 0x3b0);
            } else if (((s32 (*)(void))fn_80021840)() == 0 || ((s32 (*)(void))fn_80021840)() == 1) {
                *(void**)(this_ + 0xb0) = tu80134_load(base + 0x3c8);
            }
        }
        break;
    case 12:
        forceDeleteAllEmitter__17JPAEmitterManagerFv(*(void**)((char*)fn_8013C824() + 0xc));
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
            *(void**)(this_ + 0xac) = tu80134_load(base + 0x474);
        } else if (((s32 (*)(void))fn_80021840)() == 0 || ((s32 (*)(void))fn_80021840)() == 1) {
            *(void**)(this_ + 0xac) = tu80134_load(base + 0x48c);
        }
        *(void**)(this_ + 0xb0) = 0;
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
            *(void**)(this_ + 0xac) = tu80134_load(base + 0x4dc);
        } else if (((s32 (*)(void))fn_80021840)() == 0 || ((s32 (*)(void))fn_80021840)() == 1) {
            *(void**)(this_ + 0xac) = tu80134_load(base + 0x4f0);
        }
        *(void**)(this_ + 0xb0) = 0;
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
            *(void**)(this_ + 0xac) = tu80134_load(base + 0x534);
        } else if (((s32 (*)(void))fn_80021840)() == 0 || ((s32 (*)(void))fn_80021840)() == 1) {
            *(void**)(this_ + 0xac) = tu80134_load(base + 0x548);
        }
        *(void**)(this_ + 0xb0) = 0;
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
            if (*(u8*)(lbl_8053AAF8 + 0x7f) != 0) {
                *(void**)(this_ + 0xac) = tu80134_load(base + 0x590);
            } else {
                *(void**)(this_ + 0xac) = tu80134_load(base + 0x5a4);
            }
        } else if (((s32 (*)(void))fn_80021840)() == 0 || ((s32 (*)(void))fn_80021840)() == 1) {
            if (*(u8*)(lbl_8053AAF8 + 0x7f) != 0) {
                *(void**)(this_ + 0xac) = tu80134_load(base + 0x5b8);
            } else {
                *(void**)(this_ + 0xac) = tu80134_load(base + 0x5d0);
            }
        }
        *(void**)(this_ + 0xb0) = 0;
        break;
    }
}

extern "C" BOOL fn_80136320(char* this_) {
    if (lbl_8053AAF8 != 0) {
        s32 m = *(s32*)(this_ + 0x4c);
        if (m == 0 || (u32)(m - 1) <= 5 || m == 9 || m == 0xc) {
            return TRUE;
        }
    }
    return FALSE;
}

extern "C" void fn_801365A8(void) { fn_80021840(); }

extern "C" void fn_801365C8(char* this_, u8 v) {
    this_[0xfe] = v;
    if (v == 1) {
        this_[0xfc] = 0;
        *(s32*)(this_ + 0xf8) = 0;
    }
}

struct BootCfg_80529DEC { u8 pad[0x118]; s32 m118, m11C, m120, m124; u8 pad2[0x237 - 0x128]; u8 m237; u8 pad3[0x24b - 0x238]; u8 m24B; };
#define sBootCfg (*(BootCfg_80529DEC*)lbl_80529DEC)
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

extern "C" void fn_80136798(char* this_, s32 a, s32 b) {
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
extern void* lbl_8053AD88;
extern void* lbl_8053ADD0;
extern void* lbl_8053ADB0;
extern void* lbl_8053AD98;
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
extern "C" void fn_8013B490(void*);
extern "C" void fn_80119DD0(void);
extern "C" void fn_80119628(void);
extern "C" void fn_801194C4(void);
extern "C" void fn_80442200(void*);
extern "C" void fn_802ACA64(void*);
extern "C" char* strcpy(char*, const char*);
extern "C" f32 fn_803832BC(char*, s32, s32, s32, s32);
extern void* lbl_8053AD68;
extern void* lbl_8053AD70;
extern void* lbl_8053ADC8;
extern void* lbl_8053AED0;
extern void* lbl_8053AEC8;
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
    if (*(s32*)(t + 0x58) != 8 && *(u8*)(t + 0xfd) != 2) {
        switch (*(u32*)(t + 0x4c)) {
        case 1:
            if (lbl_8053AD88 != 0) {
                fn_803A44D8(lbl_8053AD88);
            }
            fn_8013B4F8(lbl_8053AB10);
            break;
        case 2:
            fn_803DF624(lbl_8053ADD0);
            break;
        case 3:
            fn_803CEED4(lbl_8053ADB0);
            break;
        case 4:
            fn_8013BB64(lbl_8053AB10);
            fn_8013BB18(lbl_8053AB10);
            fn_803A8664(lbl_8053AD98);
            fn_8013B71C(lbl_8053AB10);
            fn_8013B618(lbl_8053AB10);
            break;
        case 5:
            fn_803A71F0(lbl_8053AD90);
            break;
        case 6:
            fn_8013BB64(lbl_8053AB10);
            fn_8013BB18(lbl_8053AB10);
            fn_8039013C(lbl_8053AD80);
            fn_8013B71C(lbl_8053AB10);
            fn_8013B618(lbl_8053AB10);
            fn_80390108(lbl_8053AD80);
            break;
        case 7:
        case 8:
            JFWDisplay::getManager()->setClearColor(JUtility::TColor(0x19, 0x19, 0x19, 0));
            fn_8013BB64(lbl_8053AB10);
            fn_80139D3C(*(void**)(t + 4));
            fn_8013BB18(lbl_8053AB10);
            fn_80139CC4(*(void**)(t + 4));
            fn_8013B71C(lbl_8053AB10);
            fn_80139C84(*(void**)(t + 4));
            fn_8013B618(lbl_8053AB10);
            fn_80139C5C(*(void**)(t + 4));
            fn_8043D39C(lbl_8053AED0);
            fn_8043DB58(lbl_8053AED0);
            fn_803DA6B4(lbl_8053ADC8);
            if (*(s32*)(t + 0x58) != 0) {
                break;
            }
            switch (*(s32*)(t + 0x60)) {
            case 0:
            case 1:
            case 2:
            case 3:
                if (*(u8*)(lbl_8053AAF8 + 0x7e) == 0) {
                    break;
                }
                if (*(u8*)(lbl_8053AAF8 + 0x7f) == 0) {
                    J2DPicture* pic = *(J2DPicture**)(t + 0xb8);
                    f32 h;
                    f32 w;
                    w = lbl_8053CD60 * *(f32*)(t + 0x8c);
                    h = lbl_8053CD64 * *(f32*)(t + 0x8c);
                    pic->setAlpha(*(s32*)(t + 0x68));
                    (*(J2DPicture**)(t + 0xb8))->draw(lbl_8053CD68 - w * lbl_8053CD6C, lbl_8053CD70 - h * lbl_8053CD6C, w, h, false, false, false);
                } else {
                    J2DTextBox::TFontSize size;
                    size.x = lbl_8053CD74 * *(f32*)(t + 0x8c);
                    size.y = lbl_8053CD78 * *(f32*)(t + 0x8c);
                    (*(J2DTextBox**)(t + 0xc0))->setFontSize(size);
                    (*(J2DTextBox**)(t + 0xc4))->setFontSize(size);
                    if (*(u8*)(lbl_8053AAF8 + 0x7f) != 0) {
                        *(f32*)(t + 0xf4) = fn_803832BC(t + 0xc8, 0x42, 0, 0, 0);
                    } else {
                        *(f32*)(t + 0xf4) = fn_803832BC(t + 0xc8, 0x41, 0, 0, 0);
                    }
                    f32 y = size.y * lbl_8053CD6C + lbl_8053CD80;
                    strcpy((*(J2DTextBox**)(t + 0xc4))->getStringPtr(), t + 0xc8);
                    strcpy((*(J2DTextBox**)(t + 0xc0))->getStringPtr(), t + 0xc8);
                    (*(J2DTextBox**)(t + 0xc4))->setAlpha(*(s32*)(t + 0x68));
                    (*(J2DTextBox**)(t + 0xc0))->setAlpha(*(s32*)(t + 0x68));
                    fn_8013B490(lbl_8053AB10);
                    (*(J2DTextBox**)(t + 0xc4))->draw(lbl_8053CD84, lbl_8053CD88 + y, lbl_8053CD8C + (f32)(int)*(u16*)(*(u8**)(sManager__8JUTVideo + 4) + 4), (J2DTextBoxHBinding)0);
                    (*(J2DTextBox**)(t + 0xc0))->draw(lbl_8053CD90, y, lbl_8053CD8C + (f32)(int)*(u16*)(*(u8**)(sManager__8JUTVideo + 4) + 4), (J2DTextBoxHBinding)0);
                }
                if (*(s32*)(t + 0x60) >= 2) {
                    f32 h;
                    f32 w;
                    w = lbl_8053CD94 * *(f32*)(t + 0x90);
                    h = lbl_8053CD98 * *(f32*)(t + 0x90);
                    (*(J2DPicture**)(t + 0xbc))->setBlackWhite(JUtility::TColor(0x50282800), JUtility::TColor(0xff5050ff));
                    (*(J2DPicture**)(t + 0xbc))->setAlpha(*(s32*)(t + 0x6c));
                    (*(J2DPicture**)(t + 0xbc))->draw(lbl_8053CD9C - w * lbl_8053CD6C, lbl_8053CDA0 - h * lbl_8053CD6C, w, h, false, false, false);
                }
                break;
            case 4:
                break;
            }
            break;
        case 9:
            JFWDisplay::getManager()->setClearColor(JUtility::TColor(0x19, 0x19, 0x19, 0));
            fn_8013BB64(lbl_8053AB10);
            fn_80139D3C(*(void**)(t + 4));
            fn_8013BB18(lbl_8053AB10);
            fn_80139CC4(*(void**)(t + 4));
            fn_8013B71C(lbl_8053AB10);
            fn_80139C84(*(void**)(t + 4));
            fn_8013B618(lbl_8053AB10);
            fn_80139C5C(*(void**)(t + 4));
            fn_8043D39C(lbl_8053AED0);
            fn_8043DB58(lbl_8053AED0);
            fn_8037AF80(lbl_8053AD70);
            fn_8013B4F8(lbl_8053AB10);
            fn_8037AF4C(lbl_8053AD70);
            break;
        case 10:
            JFWDisplay::getManager()->setClearColor(JUtility::TColor(0, 0, 0, 0));
            fn_8013BB64(lbl_8053AB10);
            fn_80139D3C(*(void**)(t + 4));
            fn_8013BB18(lbl_8053AB10);
            if (*(u8*)(lbl_8053AAF8 + 0x7f) == 0 || *(u8*)(lbl_8053AAF8 + 0x7e) == 1) {
                fn_802AC98C(lbl_8053ACA0);
            }
            fn_80139CC4(*(void**)(t + 4));
            fn_8013B71C(lbl_8053AB10);
            fn_80139C84(*(void**)(t + 4));
            fn_8013B618(lbl_8053AB10);
            fn_80139C5C(*(void**)(t + 4));
            if (*(u8*)(lbl_8053AAF8 + 0x7f) == 1 && *(u8*)(lbl_8053AAF8 + 0x7e) == 0) {
                fn_802AC98C(lbl_8053ACA0);
            }
            break;
        case 11:
            JFWDisplay::getManager()->setClearColor(JUtility::TColor(0x19, 0x19, 0x19, 0));
            fn_8013BB64(lbl_8053AB10);
            fn_80139D3C(*(void**)(t + 4));
            fn_8013BB18(lbl_8053AB10);
            fn_80139CC4(*(void**)(t + 4));
            fn_8013B71C(lbl_8053AB10);
            fn_80139C84(*(void**)(t + 4));
            fn_8013B538(lbl_8053AB10);
            fn_804399A0(lbl_8053AEC8);
            fn_8013B4F8(lbl_8053AB10);
            fn_80139C5C(*(void**)(t + 4));
            fn_803DA6B4(lbl_8053ADC8);
            break;
        case 12:
            JFWDisplay::getManager()->setClearColor(JUtility::TColor(0, 0, 0, 0));
            if (*(u8*)(lbl_8053AAF8 + 0x7f) != 0) {
                fn_8013BB64(lbl_8053AB10);
                fn_8037A664(lbl_8053AD68);
                fn_8013BAF4(lbl_8053AB10);
                fn_8037A580(lbl_8053AD68);
                fn_8013B71C(lbl_8053AB10);
                fn_8013B618(lbl_8053AB10);
                fn_803DA6B4(lbl_8053ADC8);
            } else {
                fn_8013BB64(lbl_8053AB10);
                fn_8013B71C(lbl_8053AB10);
                fn_8037A664(lbl_8053AD68);
                fn_8013BAF4(lbl_8053AB10);
                fn_8037A580(lbl_8053AD68);
                fn_8013B618(lbl_8053AB10);
                fn_803DA6B4(lbl_8053ADC8);
            }
            break;
        case 13:
        case 14:
            fn_8013BB64(lbl_8053AB10);
            fn_80139D3C(*(void**)(t + 4));
            fn_8013BB18(lbl_8053AB10);
            fn_80139CC4(*(void**)(t + 4));
            fn_8013B71C(lbl_8053AB10);
            fn_80139C84(*(void**)(t + 4));
            fn_8013B618(lbl_8053AB10);
            fn_80139C5C(*(void**)(t + 4));
            break;
        case 17:
        case 18:
            JFWDisplay::getManager()->setClearColor(JUtility::TColor(0x19, 0x19, 0x19, 0));
            fn_8013BB64(lbl_8053AB10);
            fn_80139D3C(*(void**)(t + 4));
            fn_8013BB18(lbl_8053AB10);
            fn_80139CC4(*(void**)(t + 4));
            fn_8013B71C(lbl_8053AB10);
            fn_80139C84(*(void**)(t + 4));
            fn_8013B618(lbl_8053AB10);
            break;
        case 22:
            JFWDisplay::getManager()->setClearColor(JUtility::TColor(0x19, 0x19, 0x19, 0));
            fn_8013BB64(lbl_8053AB10);
            if (*(void**)(t + 0x1c) != 0) {
                if (*(u8*)(lbl_8053AAF8 + 0x7f) != 0) {
                    fn_8013BB64(lbl_8053AB10);
                    fn_8037A664(lbl_8053AD68);
                    fn_8013BAF4(lbl_8053AB10);
                    fn_8037A580(lbl_8053AD68);
                    fn_8013B71C(lbl_8053AB10);
                    fn_8013B618(lbl_8053AB10);
                    fn_803DA6B4(lbl_8053ADC8);
                } else {
                    fn_8013BB64(lbl_8053AB10);
                    fn_8013B71C(lbl_8053AB10);
                    fn_8037A664(lbl_8053AD68);
                    fn_8013BAF4(lbl_8053AB10);
                    fn_8037A580(lbl_8053AD68);
                    fn_8013B618(lbl_8053AB10);
                    fn_803DA6B4(lbl_8053ADC8);
                }
            } else {
                if (*(void**)(t + 4) != 0) {
                    fn_80139D3C(*(void**)(t + 4));
                }
                fn_8013BB18(lbl_8053AB10);
                if (*(void**)(t + 4) != 0) {
                    fn_80139CC4(*(void**)(t + 4));
                }
                if (*(void**)(t + 0x30) != 0) {
                    fn_8039013C(lbl_8053AD80);
                }
                fn_8013B71C(lbl_8053AB10);
                if (*(void**)(t + 4) != 0) {
                    fn_80139C84(*(void**)(t + 4));
                }
                fn_8013B618(lbl_8053AB10);
                if (*(void**)(t + 0x30) != 0) {
                    fn_80390108(lbl_8053AD80);
                }
                if (*(void**)(t + 4) != 0) {
                    fn_80139C5C(*(void**)(t + 4));
                    fn_8043D39C(lbl_8053AED0);
                    fn_8043DB58(lbl_8053AED0);
                    if (*(u8*)((char*)lbl_8053AD70 + 0xc) != 0) {
                        fn_8037AF80(lbl_8053AD70);
                        fn_8013B4F8(lbl_8053AB10);
                        fn_8037AF4C(lbl_8053AD70);
                    }
                }
            }
            fn_80119DD0();
            fn_80119628();
            fn_80119DD0();
            fn_801194C4();
            fn_803DA6B4(lbl_8053ADC8);
            fn_80442200(lbl_8053AEE0);
            break;
        }
    }
    if (*(s32*)(t + 0x58) != 0) {
        fn_802ACA64(lbl_8053ACA0);
    }
    if (*(s32*)(t + 0x4c) != 0x16) {
        fn_80119DD0();
        fn_80119628();
        fn_80119DD0();
        fn_801194C4();
    }
}

extern "C" void* fn_8030AAF4(s32);
extern "C" u8 fn_8030A308(void*, void*);
extern void* lbl_8053AD30;
extern void* lbl_8053AD68;
extern void* lbl_8053ACA8;
extern "C" void fn_8037A708(void*);
extern "C" void fn_802B1610(void*, s32, s32);

extern "C" {
void* fn_8008E328(s32);
void fn_8008DF30(s16, s32);
void fn_80458880(void*, s32, s32);
void* fn_8030AAF4(s32);
u8 fn_802DCD0C(void*);
u8 fn_802DEBF8(void*);
void fn_80458F04(void*, u32);
void fn_80458FF0(void*, u32, s32, u8);
void* fn_802D6A9C(void);
void fn_8030A43C(void*);
void fn_8008DED8(s16);
u8 fn_802B1DCC(void*);
u8 AnimTable_IsField0xdcLessThan3(void*, void*);
u8 AnimTable_IsField0xe0LessThan3(void*, void*);
u8 fn_8037A120(void);
u8 fn_802DEBA0(void);
void fn_80442254(void*, s32, s32);
void fn_803A5380(void*);
void fn_8013BBE0(void*);
void fn_803A34A0(void*);
s32 fn_803A3484(void);
void fn_803DF9E8(void*);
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
void fn_8038D570(void);
void fn_8037A174(void*);
void fn_80458F9C(void*, s32);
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
void fn_80139994(s32, s32);
void fn_80139BE8(void*);
void* fn_803A59E0(void*);
void* fn_8013C824(void);
void fn_80458658(void*, s32);
void fn_802AC8AC(void*, s32);
void forceDeleteAllEmitter__17JPAEmitterManagerFv(void*);
}
extern u8 lbl_8050EC80[];
extern void* lbl_8053AD68;
extern void* lbl_8053ACA8;
extern char* lbl_8053AAF0;
extern char lbl_8050DB0C[];
extern const f32 lbl_8053CD74;
extern const f32 lbl_8053CDA4;
extern const f32 lbl_8053CDA8;
extern const f32 lbl_8053CDAC;
extern u8 lbl_8053A951;
extern void (*lbl_8053A93C)(s32, s32);
extern s32 lbl_8053A940;
extern void* lbl_8053AD30;
extern void* lbl_8053AF80;
extern void* lbl_8053ACA0;
extern void* lbl_8053AD80;
extern void* lbl_8053AD88;
extern void* lbl_8053ADD0;
extern void* lbl_8053ADB0;
extern void* lbl_8053AD98;
extern void* lbl_8053AD90;
extern void* lbl_8053AD70;
extern void* lbl_8053AED0;
extern void* lbl_8053AEC8;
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
            if (!AnimTable_IsField0xdcLessThan3(lbl_8053AD30, fn_8030AAF4(i)) &&
                !AnimTable_IsField0xe0LessThan3(lbl_8053AD30, fn_8030AAF4(i))) {
                return i + 1;
            }
            if ((u8)fn_8013997C(i) == 1 && !AnimTable_IsField0xdcLessThan3(lbl_8053AD30, fn_8030AAF4(i))) {
                return i + 1;
            }
            if ((u8)fn_8013997C(i) == 2 && !AnimTable_IsField0xe0LessThan3(lbl_8053AD30, fn_8030AAF4(i))) {
                return i + 1;
            }
        }
    }
    return 0;
}

static inline s32 tu80134GetMode() { return *(s32*)(lbl_8053AAF8 + 0x4c); }

enum Tu80134Mode {
    TU80134_MODE_7 = 7,
    TU80134_MODE_8 = 8,
    TU80134_MODE_9 = 9,
    TU80134_MODE_10 = 10,
    TU80134_MODE_11 = 11,
    TU80134_MODE_12 = 12,
    TU80134_MODE_22 = 22
};

static inline u8 tu80134IsMenuModeA(Tu80134Mode m) {
    u8 r = 0;
    if (m == TU80134_MODE_7 || m == TU80134_MODE_8 || m == TU80134_MODE_9 || m == TU80134_MODE_22 ||
        m == TU80134_MODE_10 || m == TU80134_MODE_11) {
        r = 1;
    }
    return r;
}

static inline u8 tu80134IsMenuModeB(Tu80134Mode m) {
    u8 r = 0;
    if (m == TU80134_MODE_7 || m == TU80134_MODE_8 || m == TU80134_MODE_9 || m == TU80134_MODE_22 ||
        m == TU80134_MODE_10 || m == TU80134_MODE_11 || m == TU80134_MODE_12) {
        r = 1;
    }
    return r;
}

static inline bool tuTest4() {
    return tu80134GetMode() == 7 || tu80134GetMode() == 8 || tu80134GetMode() == 9 || tu80134GetMode() == 0x16 ||
           tu80134GetMode() == 10 || tu80134GetMode() == 0xb;
}
static inline u8 tuTest5(char* g) {
    return *(s32*)(g + 0x4c) == 7 || *(s32*)(g + 0x4c) == 8 || *(s32*)(g + 0x4c) == 9 || *(s32*)(g + 0x4c) == 0x16 ||
           *(s32*)(g + 0x4c) == 10 || *(s32*)(g + 0x4c) == 0xb;
}
static inline bool tuTestEq(s32 m, s32 v) { return m == v; }
static inline bool tuTest1(s32 m) {
    return tuTestEq(m, 7) || tuTestEq(m, 8) || tuTestEq(m, 9) || tuTestEq(m, 0x16) || tuTestEq(m, 10) ||
           tuTestEq(m, 0xb);
}
static inline u8 tuTest2(s32 m) {
    u8 r = 0;
    if (m == 7) {
        r = 1;
    } else if (m == 8) {
        r = 1;
    } else if (m == 9) {
        r = 1;
    } else if (m == 0x16) {
        r = 1;
    } else if (m == 10) {
        r = 1;
    } else if (m == 0xb) {
        r = 1;
    }
    return r;
}
static inline u8 tuTest3(s32 m) {
    if (m == 7) return 1;
    if (m == 8) return 1;
    if (m == 9) return 1;
    if (m == 0x16) return 1;
    if (m == 10) return 1;
    if (m == 0xb) return 1;
    return 0;
}

static inline u8 tu80134IsStoryMenuMode() {
    return tu80134GetMode() == 7 || tu80134GetMode() == 8 || tu80134GetMode() == 9 || tu80134GetMode() == 0x16 ||
           tu80134GetMode() == 10 || tu80134GetMode() == 0xb;
}

static inline u8 tu80134IsBattleMenuMode() {
    return tu80134GetMode() == 7 || tu80134GetMode() == 8 || tu80134GetMode() == 9 || tu80134GetMode() == 0x16 ||
           tu80134GetMode() == 10 || tu80134GetMode() == 0xb || tu80134GetMode() == 0xc;
}

static inline bool tu80134IsMenuMode() {
    if (*(u8*)(lbl_8053AAF8 + 0x7f) != 0) {
        return tu80134IsStoryMenuMode() != 0;
    }
    return tu80134IsBattleMenuMode() != 0;
}

extern "C" void fn_80137300(char* this_) {
    (*(s32*)(this_ + 0x5c))++;
    fn_8030A43C(*(void**)(this_ + 8));
    *(u8*)(lbl_8053AAF8 + 0x85) = 0;
    char* p = (char*)fn_8008E328(0);
    if (*(s32*)(this_ + 0x108) != 0) {
        if (*(s32*)(this_ + 0x10c) == 0) {
            fn_8008DED8(*(s16*)(p + 0x7c));
        }
        (*(s32*)(this_ + 0x108))--;
    } else {
        fn_8008DF30(*(s16*)(p + 0x7c), 0);
    }
    if (*(s32*)(this_ + 0x58) < 5 && fn_802B1DCC(lbl_8053ACA8) && lbl_80529DEC[0x24c] == 0) {
        *(s32*)(this_ + 0x58) = 5;
    }
    u8 fd = *(u8*)(this_ + 0xfd);
    if (fd == 0 && (*(s32*)(this_ + 0x58) == 0 || *(s32*)(this_ + 0x58) == 2 || *(s32*)(this_ + 0x58) == 3)) {
        if (lbl_80529DEC[0x24c] == 0 &&
            (*(s32*)(this_ + 0x4c) == 7 || (u32)(*(s32*)(this_ + 0x4c) - 8) <= 7 ||
             (u32)(*(s32*)(this_ + 0x4c) - 0x11) <= 1 || *(s32*)(this_ + 0x4c) == 6)) {
            s32 player = tu80134FindPlayer();
            u8 ok = 1;
            if (*(s32*)(this_ + 0x4c) == 0xc) {
                if (*(void**)(this_ + 0x1c) != 0 && fn_8037A120() >= 5) {
                    ok = 0;
                }
            } else if (tu80134IsMenuMode()) {
                if ((fn_802DCD0C(fn_802D6A9C()) == 1 && *(u8*)(this_ + 0xfc) != 0) ||
                    (((u8 (*)(void))fn_802DEBF8)() &&
                     (*(u32*)((char*)lbl_8053AF80 + 0x58) == 0x100002c ||
                      *(u32*)((char*)lbl_8053AF80 + 0x58) == 0x100001d ||
                      *(u32*)((char*)lbl_8053AF80 + 0x58) - 0x100001f <= 1 ||
                      *(u32*)((char*)lbl_8053AF80 + 0x58) == 0x100002b)) ||
                    (fn_802DEBA0() && (*(u32*)((char*)lbl_8053AF80 + 0x58) == 0x1000026 ||
                                       *(u32*)((char*)lbl_8053AF80 + 0x58) == 0x1000028))) {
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
            if (*(u8*)(lbl_8053AAF0 + 0x78) >= 4) {
                tu80134SetNext(this_, 1);
            }
            break;
        case 1:
            if (*(u8*)(this_ + 0x87) == 0) {
                *(u8*)(this_ + 0x87) = 1;
                if (lbl_8053AD88 != 0) {
                    fn_803A5380(lbl_8053AD88);
                }
            }
            fn_8013BBE0(lbl_8053AB10);
            if (lbl_8053AD88 != 0) {
                fn_803A34A0(lbl_8053AD88);
            }
            if (fn_803A3484() != 1) {
                tu80134SetNext(this_, fn_803A3484());
                *(s32*)(this_ + 0x60) = 0;
            }
            break;
        case 2:
            if (*(s32*)(this_ + 0x60) == 0) {
                *(s32*)(this_ + 0x60) = 1;
                fn_803DF9E8(lbl_8053ADD0);
            }
            fn_803DF810(lbl_8053ADD0);
            fn_8013BBE0(lbl_8053AB10);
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
                fn_803CF504(lbl_8053ADB0);
            }
            fn_803CE9EC(lbl_8053ADB0);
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
                fn_803A86A4(lbl_8053AD98);
            }
            fn_803A8600(lbl_8053AD98);
            fn_8013BBE0(lbl_8053AB10);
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
                fn_803900C8(lbl_8053AD80);
            }
            fn_8013BBE0(lbl_8053AB10);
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
                if (*(u8*)(lbl_8053AAF8 + 0x7e) != 0) {
                    *(s32*)(this_ + 0x64) = 300;
                } else {
                    *(s32*)(this_ + 0x64) = 10;
                }
                (*(s32*)(this_ + 0x60))++;
                *(f32*)(this_ + 0x8c) = *(s16*)(lbl_8050DB0C + 0x60);
                *(f32*)(this_ + 0x90) = lbl_8053CD74;
                *(s32*)(this_ + 0x68) = 0xff;
                *(s32*)(this_ + 0x6c) = 0xff;
                if (*(u8*)(lbl_8053AAF8 + 0x7e) != 0) {
                    *(u8*)(this_ + 0x80) = 1;
                    fn_80458880(*(void**)(this_ + 0xa0), 0x23, -1);
                }
                break;
            case 1:
                (*(s32*)(this_ + 0x64))--;
                if (*(s32*)(this_ + 0x64) == 0) {
                    *(s32*)(this_ + 0x64) = 40;
                    (*(s32*)(this_ + 0x60))++;
                    if (*(u8*)(lbl_8053AAF8 + 0x7e) != 0) {
                        fn_80458880(*(void**)(this_ + 0xa0), 0x24, -1);
                    }
                }
                if (*(f32*)(this_ + 0x8c) >= lbl_8053CDA4) {
                    *(f32*)(this_ + 0x8c) -= lbl_8053CDA8 / *(s16*)(lbl_8050DB0C + 0x62);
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
            fn_8013BBE0(lbl_8053AB10);
            fn_80139D9C(*(void**)(this_ + 4));
            fn_80139D70(*(void**)(this_ + 4));
            break;
        case 9:
            fn_8037AEAC(lbl_8053AD70);
            fn_8013BBE0(lbl_8053AB10);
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
            fn_8013BBE0(lbl_8053AB10);
            fn_803B8C74(lbl_80529DEC[0x24f]);
            if (*(u8*)(lbl_8053AAF8 + 0x7f) != 0 && *(u8*)(lbl_8053AAF8 + 0x7e) == 0) {
                s32 a = *(s32*)(lbl_80529DEC + 0x118);
                s32 b = *(s32*)(lbl_80529DEC + 0x11c);
                if (a < 8 && b < 4) {
                    if (a >= 0 && a <= 7 && b >= 0 && b <= 3) {
                        *(u32*)(lbl_8050EC80 + *(s32*)(lbl_8050EC80 + 0x10) * 0xc8 + 0x28) |= 1 << (b + a * 4);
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
                        *(s32*)(lbl_80529DEC + 0x118) = na;
                    } else if ((a == 0 && nb == 2) || (a == 1 && nb == 2) || (a == 2 && nb == 2) ||
                               (a == 3 && nb == 2) || (a == 4 && nb == 2) || (a == 5 && nb == 2) ||
                               (a == 6 && nb == 2) || (a == 7 && nb == 1)) {
                        nb++;
                    }
                    *(s32*)(lbl_80529DEC + 0x11c) = nb;
                }
                lbl_80529DEC[0x237] = 6;
                tu80134SetNext(this_, 6);
            } else {
                tu80134SetNext(this_, 0xc);
            }
            fn_8043D644(lbl_8053AED0);
            break;
        case 11: {
            fn_8013BBE0(lbl_8053AB10);
            fn_80139D9C(*(void**)(this_ + 4));
            fn_80139D70(*(void**)(this_ + 4));
            fn_8043D644(lbl_8053AED0);
            s32 r = fn_80438E94(lbl_8053AEC8);
            if (r == 7) {
                fn_80139BE8(*(void**)(this_ + 4));
                fn_8013B4C0(lbl_8053AB10);
                tu80134SetNext(this_, 0xc);
                lbl_80529DEC[0x237] = 8;
                *(s32*)(this_ + 0x60) = 0;
            } else if (r == 5) {
                fn_8013BBE0(lbl_8053AB10);
                fn_80139D9C(*(void**)(this_ + 4));
                fn_80438E10(lbl_8053AEC8, 0);
                if (*(u32*)(lbl_80529DEC + 0x1ac) != 0) {
                    fn_80458FF0(*(void**)(this_ + 0xa0), *(u32*)(lbl_80529DEC + 0x1ac), 0, 0);
                }
                lbl_80529DEC[0x253] = 0;
                *(s32*)(this_ + 0x4c) = 7;
            }
            break;
        }
        case 12:
            fn_8013BBE0(lbl_8053AB10);
            fn_8038D570();
            fn_8037A174(lbl_8053AD68);
            if (fn_8037A120() == 7) {
                if (lbl_80529DEC[0x24d] != 0) {
                    lbl_80529DEC[0x24d] = 0;
                    *(s32*)(this_ + 0x50) = 7;
                    *(s32*)(this_ + 0x58) = 1;
                    fn_802AC8AC(lbl_8053ACA0, 0);
                    *(s32*)(lbl_80529DEC + 0x118) = 9;
                    *(s32*)(lbl_80529DEC + 0x11c) = 3;
                    *(u8*)(this_ + 0x84) = 1;
                } else {
                    tu80134SetNext(this_, 1);
                    fn_8013B4C0(lbl_8053AB10);
                    fn_80458F9C(*(void**)(this_ + 0xa0), 10);
                }
            } else if (fn_8037A120() == 8 || fn_8037A120() == 9) {
                if (*(u8*)(lbl_8053AAF8 + 0x7e) != 0) {
                    if (*(u8*)(lbl_8053AAF8 + 0x7f) != 0 &&
                        ((*(s32*)(lbl_80529DEC + 0x118) == 0 && *(s32*)(lbl_80529DEC + 0x11c) == 2) ||
                         (*(s32*)(lbl_80529DEC + 0x118) == 1 && *(s32*)(lbl_80529DEC + 0x11c) == 2) ||
                         (*(s32*)(lbl_80529DEC + 0x118) == 2 && *(s32*)(lbl_80529DEC + 0x11c) == 2) ||
                         (*(s32*)(lbl_80529DEC + 0x118) == 3 && *(s32*)(lbl_80529DEC + 0x11c) == 2) ||
                         (*(s32*)(lbl_80529DEC + 0x118) == 4 && *(s32*)(lbl_80529DEC + 0x11c) == 2) ||
                         (*(s32*)(lbl_80529DEC + 0x118) == 5 && *(s32*)(lbl_80529DEC + 0x11c) == 2) ||
                         (*(s32*)(lbl_80529DEC + 0x118) == 6 && *(s32*)(lbl_80529DEC + 0x11c) == 2) ||
                         (*(s32*)(lbl_80529DEC + 0x118) == 7 && *(s32*)(lbl_80529DEC + 0x11c) == 1) ||
                         (*(s32*)(lbl_80529DEC + 0x118) == 10 && *(s32*)(lbl_80529DEC + 0x11c) == 2) ||
                         lbl_80529DEC[0x237] == 8)) {
                        lbl_80529DEC[0x237] = 7;
                    } else {
                        lbl_80529DEC[0x237] = 6;
                    }
                    tu80134SetNext(this_, 6);
                    fn_8013B4C0(lbl_8053AB10);
                    fn_80458F9C(*(void**)(this_ + 0xa0), 10);
                } else {
                    if (lbl_80529DEC[0x237] == 8) {
                        lbl_80529DEC[0x237] = 7;
                    } else {
                        lbl_80529DEC[0x237] = 6;
                    }
                    tu80134SetNext(this_, 6);
                    fn_8013B4C0(lbl_8053AB10);
                    fn_80458F9C(*(void**)(this_ + 0xa0), 10);
                }
            }
            break;
        case 13:
            fn_802DBD60(fn_802D6A9C());
            tu80134SetNext(this_, 7);
            break;
        case 14:
            fn_802DBD60(fn_802D6A9C());
            fn_80458880(*(void**)(this_ + 0xa0), 0x38, -1);
            tu80134PlayTransition(this_);
            tu80134SetNext(this_, 7);
            break;
        case 15:
            fn_802DB6F0(fn_802D6A9C());
            tu80134SetNext(this_, 7);
            break;
        case 16:
            fn_802DA8DC(fn_802D6A9C());
            tu80134SetNext(this_, 7);
            break;
        case 17:
            fn_802DA788(fn_802D6A9C());
            *(s32*)(this_ + 0x4c) = 0x12;
            break;
        case 18:
            if (!fn_802DA630(fn_802D6A9C())) {
                *(s32*)(this_ + 0x58) = 4;
                *(s32*)(this_ + 0x4c) = 7;
            }
            fn_8013BBE0(lbl_8053AB10);
            fn_80139D9C(*(void**)(this_ + 4));
            break;
        case 19:
            fn_8013BBE0(lbl_8053AB10);
            fn_80139D9C(*(void**)(this_ + 4));
            fn_802DA010(fn_802D6A9C());
            tu80134SetNext(this_, 7);
            break;
        case 20:
            if (!fn_802DA000(fn_802D6A9C())) {
                *(s32*)(this_ + 0x58) = 4;
                *(s32*)(this_ + 0x4c) = 7;
            }
            fn_8013BBE0(lbl_8053AB10);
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
            *(u8*)(this_ + 0xfd) = 2;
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
                fn_8013B4C0(lbl_8053AB10);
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
            fn_80458F9C(*(void**)(this_ + 0xa0), 10);
            if (fn_802B1DB0(lbl_8053ACA8)) {
                fn_804595E4(*(void**)(this_ + 0xa0), 0);
            } else {
                fn_804595E4(*(void**)(this_ + 0xa0), 1);
            }
            *(s32*)(this_ + 0x58) = 6;
        } else if (st == 6) {
            if (fn_8045959C(*(void**)(this_ + 0xa0)) == 2) {
                *(s32*)(this_ + 0x58) = 7;
            }
        } else if (st == 7) {
            lbl_80529DEC[0x21b] = 0xa5;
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
                    void* obj = operator new(0x158, *(JKRHeap**)(this_ + 0x98), 0);
                    if (obj != 0) {
                        obj = fn_803A59E0(obj);
                    }
                    *(void**)(this_ + 0x20) = obj;
                    (*(JKRHeap**)(this_ + 0x98))->changeGroupID(group);
                    *(u8*)(this_ + 0x87) = 0;
                }
                fn_80459508(*(void**)(this_ + 0xa0));
                *(s32*)(this_ + 0x4c) = 1;
                *(s32*)(this_ + 0x60) = 0;
                *(s32*)(this_ + 0x64) = 0;
                *(s32*)(this_ + 0x58) = 2;
                forceDeleteAllEmitter__17JPAEmitterManagerFv(*(void**)((char*)fn_8013C824() + 0xc));
                fn_802B1DE8(lbl_8053ACA8);
                lbl_8053A951 = 0;
                lbl_8053A93C = fn_80139994;
                lbl_8053A940 = 0;
            } else {
                fn_802B1BE0(lbl_8053ACA8, 0, 0, 0);
            }
        }
    }
    fn_80459674(*(void**)(this_ + 0xa0));
    if (*(u8*)(this_ + 0x95) == 1) {
        *(u8*)(this_ + 0x95) = 0;
        fn_80458658(lbl_8053AF80, 0);
    }
    fn_8013BBBC(lbl_8053AB10);
    fn_80304FB0(*(void**)(this_ + 0xc));
    *(s32*)(lbl_8053AAF8 + 0xb4) = *(s32*)(lbl_8053AAF8 + 0xb4) * 0x19660d + 0x3c6ef35f;
}

extern "C" s32 fn_80138A30(void) {
    s32 n = 0;
    for (int i = 0; i < 4; i++) {
        if (*(u8*)(lbl_8053AAF8 + 0x82) & (u8)(1 << i)) {
            n++;
        }
    }
    return n;
}

extern "C" BOOL fn_80138AB0(void) {
    if (*(u8*)(lbl_8053AAF8 + 0x7e) == 1) {
        if (fn_8030A308(lbl_8053AD30, fn_8030AAF4(0)) && fn_8030A308(lbl_8053AD30, fn_8030AAF4(1)) &&
            fn_8030A308(lbl_8053AD30, fn_8030AAF4(2)) && fn_8030A308(lbl_8053AD30, fn_8030AAF4(3))) {
            return TRUE;
        }
    } else if (fn_8030A308(lbl_8053AD30, fn_8030AAF4(0))) {
        return TRUE;
    }
    return FALSE;
}

extern "C" void fn_80139958(void) { fn_8037A708(lbl_8053AD68); }

extern "C" s32 fn_8013997C(s32 i) { return (*(u8*)(lbl_8053AAF8 + 0x83) >> (i * 2)) & 3; }

extern "C" void fn_80139994(s32 a, s32 b) { fn_802B1610(lbl_8053ACA8, a, b); }

extern "C" void fn_8008C308(s32);
extern "C" void fn_8008B8B4(void*, u32*, s32);
extern char* lbl_8053A900;
extern u16 lbl_804655FC[];
extern void* lbl_8053AD70;
extern "C" void fn_8037ADA4(void*);
extern "C" void fn_80458880(void*, s32, s32);
extern "C" void fn_804593D4(void*);
extern "C" void fn_8008DF30(s16, s32);
extern "C" void fn_8008E2B8(void*, s16);
extern "C" u8 fn_8037F1E4(s32);

extern "C" void fn_80134C04(void) {
    s32 i = 0;
    fn_8008C308(0xc8);
    struct Pad { u8 p[0x84]; s32 a, b; };
    Pad* pad = (Pad*)lbl_8053A900;
    pad->a = -1;
    pad->b = -1;
    while (lbl_804655FC[i] != 0) {
        u32 key;
        fn_8008C308(0x64);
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
    fn_80458880(*(void**)(this_ + 0xa0), 1, -1);
    if (flag) {
        fn_804593D4(*(void**)(this_ + 0xa0));
    }
    char* drive = (char*)fn_8008E328(0);
    *(s32*)(this_ + 0x10c) = 0;
    *(s32*)(this_ + 0x108) = 0;
    fn_8008DF30(*(s16*)(drive + 0x7c), 0);
    fn_8008E2B8(drive + 0x68, *(s16*)(drive + 0x7c));
}

extern "C" void fn_80136500(u8* this_) {
    char* g = lbl_8053AAF8;
    u8 paused = *(u8*)(g + 0x94);
    if (*(u8*)(g + 0x96) != 0) {
        paused = 1;
    }
    if (*(u8*)(g + 0x7e) == 0 && fn_8037F1E4(0)) {
        paused = 1;
    }
    if (this_[0xfe] == 1 && !paused) {
        this_[0xfc]++;
        if (this_[0xfc] >= 0x3c) {
            this_[0xfc] = 0;
            (*(s32*)(this_ + 0xf8))++;
        }
    }
}

extern "C" void* fn_802D6A9C(void);
extern "C" u8 fn_802DCD0C(void*);
extern "C" u8 fn_802DEBF8(void*);
extern "C" void* fn_80309C4C(void*, s32, s32);
extern "C" u8 fn_8037AD34(void*);
extern "C" u8 fn_8037ACC4(void*);
extern "C" u8 fn_8037ADD8(void*);

extern "C" void fn_80136364(char* this_) {
    if (*(u8*)(this_ + 0xfe) != 1) return;
    if (fn_802DCD0C(fn_802D6A9C())) return;
    if (*(s32*)(lbl_8053AAF8 + 0x4c) == 0xb) return;
    if (fn_80309C4C(lbl_8053AD30, 0x1000, -1) == 0) return;
    if (fn_8037AD34(lbl_8053AD70)) return;
    if (fn_8037ACC4(lbl_8053AD70)) return;
    if (*(u8*)(lbl_8053AAF8 + 0x85) == 1) {
        if (*(s32*)(this_ + 0x54) == 7) {
            fn_801365E8(this_, *(s32*)(this_ + 0x74), *(s32*)(this_ + 0x78), 0);
        } else {
            fn_80136798(this_, *(s32*)(this_ + 0x54), 0);
        }
    } else if (!fn_802DEBF8(lbl_8053AAF8) && fn_8037ADD8(lbl_8053AD70)) {
        fn_80134D20(this_, 1);
    }
}

extern u32 lbl_804652F0[];
extern "C" void fn_80458F04(void*, u32);
extern "C" void fn_80458FF0(void*, u32, s32, u8);

extern "C" void fn_80138B7C(char* this_) {
    s32 cnt = *(s32*)((char*)fn_802D6A9C() + 0x1328c);
    s32 st = *(s32*)((char*)fn_802D6A9C() + 0x34);
    if (st == 0x11) return;
    if (*(u8*)(lbl_8053AAF8 + 0x7f) == 1) {
        if (st == 0x14 || st == 0x1e) {
            fn_80458F04(*(void**)(this_ + 0xa0), lbl_804652F0[st]);
        } else {
            fn_80458FF0(*(void**)(this_ + 0xa0), lbl_804652F0[st], 0, cnt);
            char* m = (char*)fn_802D6A9C();
            *(s32*)(m + 0x1328c) = cnt + 1;
        }
    } else if (st != 0x19) {
        if (*(u8*)(this_ + 0x86) == 0) {
            fn_80458FF0(*(void**)(this_ + 0xa0), 0x1000004, 0, 0);
        } else {
            fn_80458FF0(*(void**)(this_ + 0xa0), 0x100000d, 0, 0);
        }
    } else {
        fn_80458FF0(*(void**)(this_ + 0xa0), 0x1000019, 0, 0);
    }
}

#include "JSystem/J2D/J2DPicture.h"
#include "JSystem/JKernel/JKRFileLoader.h"
extern char lbl_8053CDB0[8];
extern "C" char* strcpy(char*, const char*);
extern "C" void fn_8013BE04(void*);
extern "C" void fn_802ACB58(void*);
extern "C" void fn_80119DD0(void);
extern "C" void fn_80119D48(void);
extern "C" void fn_8011921C(void);
extern "C" void fn_801190E4(void);
extern "C" f32 fn_803832BC(char*, s32, s32, s32, s32);

struct BootCfgB { u8 pad[0x21a]; u8 m21A, m21B; u8 pad2[0x249 - 0x21c]; u8 m249; };

inline f32 randF_80138C9C() {
    u32* seed = (u32*)(lbl_8053AAF8 + 0xb4);
    *seed = *seed * 0x19660d + 0x3c6ef35f;
    u32 bits = (*seed >> 9) | 0x3f800000;
    return *(f32*)&bits - 1.0f;
}

extern "C" void fn_80138C9C(char* this_) {
    *(u8*)(*(char**)(this_ + 0xa0) + 5) = 4;
    fn_8013BE04(lbl_8053AB10);
    fn_802ACB58(*(void**)(this_ + 0x10));
    fn_80119DD0();
    fn_80119D48();
    fn_8011921C();
    fn_801190E4();
    BootCfgB* cfg = (BootCfgB*)lbl_80529DEC;
    *(s32*)(this_ + 0x5c) = 0;
    this_[0x94] = 0;
    this_[0x96] = 0;
    *(s32*)(this_ + 0x10c) = 0;
    *(s32*)(this_ + 0x108) = 0;
    *(s32*)(this_ + 0x58) = 0;
    if (cfg->m21A != 0xa7) {
        cfg->m21A = 0xa7;
        *(s32*)(this_ + 0x4c) = 1;
    } else {
        if (cfg->m21B != 0xa5) {
            cfg->m249 = 1;
            fn_80136798(this_, 2, 0);
        } else {
            fn_80136798(this_, 1, 0);
        }
        cfg->m21B = 0;
    }
    *(s32*)(this_ + 0x60) = 0;
    *(s32*)(this_ + 0x64) = 0;
    *(s32*)(this_ + 0x68) = 0;
    *(s32*)(this_ + 0xb4) = 19750304;
    *(s32*)(this_ + 0x70) = 0;
    this_[0x80] = 0;
    this_[0x81] = 0;
    this_[0x7e] = 1;
    this_[0x7f] = 1;
    this_[0x82] = 0;
    this_[0x83] = 0;
    this_[0xff] = 0;
    *(f32*)(this_ + 0xf0) = 0.0f;
    this_[0x86] = (s32)(2.0f * randF_80138C9C()) & 1;
    *(f32*)(this_ + 0xf4) = fn_803832BC(this_ + 0xc8, 0x42, 0, 0, 0);
    strcpy((*(J2DTextBox**)(this_ + 0xc4))->getStringPtr(), this_ + 0xc8);
    strcpy((*(J2DTextBox**)(this_ + 0xc0))->getStringPtr(), this_ + 0xc8);
}

extern "C" u8 lbl_8049EF20[];
extern "C" void __dl__FPv(void* p);
extern "C" void fn_8007A298(void* p);
extern "C" void fn_803007A0(void);
extern "C" void releaseSound__14JAISoundHandleFv(void* p);
extern "C" void destroy__7JKRHeapFv(void* p);
extern "C" void* fn_80138E78(u8* p, s16 how) {
    void* sound;
    void* tmp;

    if (p != 0) {
        *(void**)p = lbl_8049EF20;
        tmp = fn_8008E328(0);
        *(s32*)(p + 0x10c) = 0;
        *(s32*)(p + 0x108) = 0;
        fn_8008DF30(*(s16*)((u8*)tmp + 0x7c), 0);
        fn_8008E2B8((u8*)tmp + 0x68, *(s16*)((u8*)tmp + 0x7c));
        if (*(void**)(p + 0x104) != 0) {
            __dl__FPv(*(void**)(p + 0x104));
        }
        if (*(void**)(p + 0x4) != 0) {
            delete *(TuOwnedObject**)(p + 0x4);
            *(void**)(p + 0x4) = 0;
        }
        delete *(TuOwnedObject**)(p + 0x18);
        *(void**)(p + 0x18) = 0;

        delete (TuOwnedObject*)lbl_8053AB10;
        delete *(TuOwnedObject**)(p + 0x8);

        delete *(TuOwnedObject**)(p + 0xc);

        delete *(TuOwnedObject**)(p + 0x10);

        if (*(void**)(p + 0x20) != 0) {
            delete *(TuOwnedObject**)(p + 0x20);
            *(void**)(p + 0x20) = 0;
        }
        if (*(void**)(p + 0x28) != 0) {
            delete *(TuOwnedObject**)(p + 0x28);
            *(void**)(p + 0x28) = 0;
        }
        if (*(void**)(p + 0x24) != 0) {
            delete *(TuOwnedObject**)(p + 0x24);
            *(void**)(p + 0x28) = 0;
        }
        if (*(void**)(p + 0x2c) != 0) {
            delete *(TuOwnedObject**)(p + 0x2c);
            *(void**)(p + 0x2c) = 0;
        }
        if (*(void**)(p + 0x30) != 0) {
            delete *(TuOwnedObject**)(p + 0x30);
            *(void**)(p + 0x30) = 0;
        }
        if (*(void**)(p + 0x1c) != 0) {
            delete *(TuOwnedObject**)(p + 0x1c);
            *(void**)(p + 0x1c) = 0;
        }
        fn_8007A298(*(void**)(lbl_80529DEC + 0x24));
        fn_8007A298(*(void**)(lbl_80529DEC + 0x38));
        fn_8007A298(*(void**)(lbl_80529DEC + 0x40));
        fn_8007A298(*(void**)(lbl_80529DEC + 0x44));
        delete *(TuOwnedObject**)(p + 0x34);
        *(void**)(p + 0x34) = 0;

        delete *(TuOwnedObject**)(p + 0x38);
        *(void**)(p + 0x38) = 0;

        delete *(TuOwnedObject**)(p + 0x3c);
        *(void**)(p + 0x3c) = 0;

        delete *(TuOwnedObject**)(p + 0x40);
        *(void**)(p + 0x40) = 0;

        (*(TuVtable7**)(p + 0xa4))->v1();
        (*(TuVtable7**)(p + 0xa8))->v1();
        (*(TuVtable7**)(lbl_80529DEC + 0x20))->v1();
        fn_803007A0();
        sound = *(void**)(p + 0xa0);
        if (sound != 0) {
            if ((u32)sound + 0x84 != 0) {
                releaseSound__14JAISoundHandleFv((u8*)sound + 0x84);
            }
            if ((u32)sound + 0x80 != 0) {
                releaseSound__14JAISoundHandleFv((u8*)sound + 0x80);
            }
            __dl__FPv(sound);
        }
        destroy__7JKRHeapFv(*(void**)(p + 0x9c));
        delete *(TuOwnedObject**)(p + 0xb8);
        *(void**)(p + 0xb8) = 0;

        delete *(TuOwnedObject**)(p + 0xbc);
        *(void**)(p + 0xbc) = 0;

        delete *(TuOwnedObject**)(p + 0xc0);
        *(void**)(p + 0xc0) = 0;

        delete *(TuOwnedObject**)(p + 0xc4);
        *(void**)(p + 0xc4) = 0;

        destroy__7JKRHeapFv(*(void**)(p + 0x98));
        if (how > 0) {
            __dl__FPv(p);
        }
    }
    return p;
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
extern "C" void* fn_804030C4(u32, void*);
extern "C" void fn_8008C494(void*);
extern "C" void fn_8008C484(void*);
extern "C" void __ct__Q25JMath13TRandom_fast_FUl(void*, u32);
#pragma opt_propagation on
extern "C" void* __ct__10J2DTextBoxFUxRCQ29JGeometry8TBox2_f_PCcPCcs18J2DTextBoxHBinding18J2DTextBoxVBinding(void*,u64,const JGeometry::TBox2f&,const char*,const char*,s16,s32,s32);
extern "C" void* fn_80139300(char* this_) {
    u8* base = (u8*)lbl_804652F0;
    *(void**)this_ = lbl_8049EF20;
    __ct__Q25JMath13TRandom_fast_FUl(this_ + 0xb4, 0);
    lbl_8053AAF8 = this_;
    *(s32*)(this_ + 0x9c) = *(s32*)(lbl_80529DEC + 4);
    *(s32*)(this_ + 0x98) = *(s32*)(lbl_80529DEC + 8);
    *(s32*)(this_ + 0xa0) = *(s32*)(lbl_80529DEC + 0xc);
    *(s32*)(this_ + 0xa4) = *(s32*)(lbl_80529DEC + 0x14);
    *(s32*)(this_ + 0xa8) = *(s32*)(lbl_80529DEC + 0x1c);
    JKRHeap* heap = *(JKRHeap**)(this_ + 0x98);
    heap->becomeCurrentHeap();

    void* p = operator new(0x158, *(JKRHeap**)(this_ + 0x98), 0);
    if (p != 0) {
        p = __ct__6MsgMgrFv(p);
    }
    *(void**)(this_ + 0x18) = p;

    p = operator new(0x3c, *(JKRHeap**)(this_ + 0x98), 0);
    if (p != 0) {
        p = fn_8013BFEC(p, *(JKRHeap**)(this_ + 0x98));
    }
    lbl_8053AB10 = (char*)p;

    *(s32*)(this_ + 8) = *(s32*)(lbl_80529DEC + 0x5c);
    *(s32*)(this_ + 0xc) = *(s32*)(lbl_80529DEC + 0x60);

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

    *(s32*)(this_ + 0xac) = 0;
    *(s32*)(this_ + 0xb0) = 0;
    *(s32*)(this_ + 4) = 0;
    *(s32*)(this_ + 0x1c) = 0;
    *(s32*)(this_ + 0x28) = 0;
    *(s32*)(this_ + 0x24) = 0;
    *(s32*)(this_ + 0x2c) = 0;
    *(s32*)(this_ + 0x30) = 0;
    *(u8*)(this_ + 0xfd) = 0;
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
    *(s32*)(this_ + 0x10c) = 0;
    *(s32*)(this_ + 0x108) = 0;
    *(s16*)(this_ + 0x7c) = 0;

    u8 group = (*(JKRHeap**)(this_ + 0x98))->changeGroupID(1);
    p = operator new(0x158, *(JKRHeap**)(this_ + 0x98), 0);
    if (p != 0) {
        p = fn_803A59E0(p);
    }
    *(void**)(this_ + 0x20) = p;
    (*(JKRHeap**)(this_ + 0x98))->changeGroupID(group);
    *(u8*)(this_ + 0x87) = 0;

    void* tex = fn_804030C4(0x54494d47, base + 0x5e8);
    p = operator new(0x168, *(JKRHeap**)(this_ + 0x98), 0);
    if (p != 0) {
        p = __ct__10J2DPictureFPC7ResTIMG(p, tex);
    }
    *(void**)(this_ + 0xb8) = p;
    (*(J2DPicture**)(this_+0xb8))->setBlackWhite(JUtility::TColor(0,0,0,0), JUtility::TColor(255,210,0,255));
    tex = (*(JKRFileLoader**)(lbl_8053AAF8+0xa4))->getResource('TIMG', lbl_8053CDB0);
    p = operator new(0x168, *(JKRHeap**)(this_ + 0x98), 0);
    if (p != 0) {
        p = __ct__10J2DPictureFPC7ResTIMG(p, tex);
    }
    *(void**)(this_ + 0xbc) = p;

    if (((s32 (*)(void))fn_80021840)() == 2) {
        *(J2DTextBox**)(this_+0xc0) = new (*(JKRHeap**)(this_+0x98),0) J2DTextBox(0x5445585431ULL,
            JGeometry::TBox2f(lbl_8053CD90,lbl_8053CDB8,(f32)(int)*(u16*)(*(u8**)(sManager__8JUTVideo+4)+4)+lbl_8053CD8C,lbl_8053CD80),
            (char*)(base+0x5f8),this_+0xc8,0x28,(J2DTextBoxHBinding)0,(J2DTextBoxVBinding)0);
        *(J2DTextBox**)(this_+0xc4) = new (*(JKRHeap**)(this_+0x98),0) J2DTextBox(0x5445585432ULL,
            JGeometry::TBox2f(lbl_8053CD84,lbl_8053CDBC,(f32)(int)*(u16*)(*(u8**)(sManager__8JUTVideo+4)+4)+lbl_8053CD8C,lbl_8053CD80),
            (char*)(base+0x5f8),this_+0xc8,0x28,(J2DTextBoxHBinding)0,(J2DTextBoxVBinding)0);
    } else {
        *(J2DTextBox**)(this_+0xc0) = new (*(JKRHeap**)(this_+0x98),0) J2DTextBox(0x5445585431ULL,
            JGeometry::TBox2f(lbl_8053CD90,lbl_8053CDB8,(f32)(int)*(u16*)(*(u8**)(sManager__8JUTVideo+4)+4)+lbl_8053CD8C,lbl_8053CD80),
            (char*)(base+0x60c),this_+0xc8,0x28,(J2DTextBoxHBinding)0,(J2DTextBoxVBinding)0);
        *(J2DTextBox**)(this_+0xc4) = new (*(JKRHeap**)(this_+0x98),0) J2DTextBox(0x5445585432ULL,
            JGeometry::TBox2f(lbl_8053CD84,lbl_8053CDBC,(f32)(int)*(u16*)(*(u8**)(sManager__8JUTVideo+4)+4)+lbl_8053CD8C,lbl_8053CD80),
            (char*)(base+0x60c),this_+0xc8,0x28,(J2DTextBoxHBinding)0,(J2DTextBoxVBinding)0);
    }
    (*(J2DTextBox**)(this_+0xc0))->setBlackWhite(JUtility::TColor(0x50502800),JUtility::TColor(0xffff50ff));
    (*(J2DTextBox**)(this_+0xc4))->setFontColor(JUtility::TColor(0xff),JUtility::TColor(0xff));
    *(s32*)(this_+0x104)=0;

    fn_8008C494(base + 0x620);
    fn_8008C484((void*)fn_80134C04);
    return this_;
}
#pragma opt_propagation reset
#include "JSystem/JAudio/JASFakeMatchFSA.h"
