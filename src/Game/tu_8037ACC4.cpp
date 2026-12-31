#include "types.h"


extern void* lbl_804AE9B0[];
extern void* gGameContext[2];
extern void* gCollectMenu;
extern void* lbl_8053AF48;
extern void* lbl_8053AD70;
extern "C" void CollectMenu_Create(void*);
extern "C" void fn_80454DEC(void*);
void operator delete(void*);
void* operator new(unsigned long);

typedef void (*DtorFn)(void*, s32);
struct VObj {
    void** vtbl;
};
struct CollectMenuObj {
    CollectMenuObj() { CollectMenu_Create(this); }
    u8 pad[0x188];
};
struct Obj80454DEC {
    Obj80454DEC() { fn_80454DEC(this); }
    u8 pad[0x5c];
};
struct VBase {
    virtual ~VBase();
};
extern "C" void fn_8044CB08(void*);
extern "C" u32 fn_8044CB00(void*);
extern "C" u32 fn_8037ACC4(void)
{
    if (*((u8*)gGameContext[0] + 0x7f) != 0) {
        return fn_8044CB00(gCollectMenu);
    }
    return 0;
}

extern "C" void fn_8037AD00(void)
{
    if (*((u8*)gGameContext[0] + 0x7f) != 0) {
        fn_8044CB08(gCollectMenu);
    }
}

extern "C" u32 fn_8044D290(void*);
extern "C" u32 fn_8037AD34(void)
{
    if (*((u8*)gGameContext[0] + 0x7f) != 0) {
        return fn_8044D290(gCollectMenu);
    }
    return 0;
}

extern "C" void fn_8044D298(void*);
extern "C" void fn_8037AD70(void)
{
    if (*((u8*)gGameContext[0] + 0x7f) != 0) {
        fn_8044D298(gCollectMenu);
    }
}

extern "C" void fn_8044D894(void*);
extern "C" void fn_8037ADA4(void)
{
    if (*((u8*)gGameContext[0] + 0x7f) != 0) {
        fn_8044D894(gCollectMenu);
    }
}

extern "C" u8 fn_8037ADD8(void)
{
    if (*((u8*)gGameContext[0] + 0x7f) != 0) {
        return ((u8*)gCollectMenu)[0x13f];
    }
    return ((u8*)lbl_8053AF48)[0x54];
}

extern "C" void fn_8037AE00(void)
{
    if (*((u8*)gGameContext[0] + 0x7f) != 0) {
        *((u8*)gCollectMenu + 0x13f) = 0;
    } else {
        *((u8*)lbl_8053AF48 + 0x54) = 0;
    }
}

extern "C" void fn_8037AE30(void)
{
    if (*((u8*)gGameContext[0] + 0x7f) != 0) {
        *((u8*)gCollectMenu + 0x13f) = 1;
    } else {
        *((u8*)lbl_8053AF48 + 0x54) = 1;
    }
}

extern "C" u32 fn_8044F664(void);
extern "C" u32 fn_80453AF8(void);
extern "C" u32 fn_8044F680(void*);
extern "C" u32 fn_80453B14(void*);
extern "C" void fn_80452308(void*);
extern "C" void fn_80454A00(void*);
extern "C" u32 fn_8037AE60(void)
{
    u32 ret;
    if (lbl_8053AD70 != NULL) {
        if (*((u8*)gGameContext[0] + 0x7f) != 0) {
            ret = fn_8044F664();
        } else {
            ret = fn_80453AF8();
        }
    } else {
        ret = 9;
    }
    return ret;
}

extern "C" void* gGameContext[2];
#pragma global_optimizer off
extern "C" int fn_8037AEAC(void* self_) {
    u8* self = (u8*)self_;
    int ret;
    if (*((u8*)gGameContext[0] + 0x7f)) ret = fn_8044F680(gCollectMenu);
    else ret = fn_80453B14(lbl_8053AF48);
    int state;
    if (lbl_8053AD70 != 0) {
        if (*((u8*)gGameContext[0] + 0x7f) != 0) state = fn_8044F664();
        else state = fn_80453AF8();
    } else state = 9;
    if (state != 9) self[0xc] = 0;
    return ret;
}
#pragma global_optimizer reset
extern "C" void fn_804522C8(void*);
extern "C" void fn_8037AF4C(void)
{
    if (*((u8*)gGameContext[0] + 0x7f) != 0) {
        fn_804522C8(gCollectMenu);
    }
}

extern "C" void fn_8037AF80(void)
{
    if (*((u8*)gGameContext[0] + 0x7f) != 0) {
        fn_80452308(gCollectMenu);
    } else {
        fn_80454A00(lbl_8053AF48);
    }
}

extern "C" void fn_80452350(void*);
extern "C" void ContinueMenu_Reset(void*);
extern void* gGameContext[2];
extern "C" void fn_8037AFC0(void* this_) {
    if (*(u8*)((char*)gGameContext[0] + 0x7f) != 0) {
        fn_80452350(*(void**)((char*)this_ + 0x4));
    } else {
        ContinueMenu_Reset(*(void**)((char*)this_ + 0x8));
    }
}

extern "C" void* fn_8037B000(VBase** self, s16 flag)
{
    if (self != NULL) {
        *(void**)self = lbl_804AE9B0;
        if (self[1] != NULL) {
            delete self[1];
            self[1] = NULL;
        }
        if (self[2] != NULL) {
            delete self[2];
            self[2] = NULL;
        }
        lbl_8053AD70 = NULL;
        if (flag > 0) {
            operator delete(self);
        }
    }
    return self;
}

extern "C" void* fn_8037B0B8(void** self)
{
    self[0] = lbl_804AE9B0;
    lbl_8053AD70 = self;
    self[1] = NULL;
    self[2] = NULL;
    *((u8*)self + 0xc) = 0;
    if (*((u8*)gGameContext[0] + 0x7f) != 0) {
        self[1] = new CollectMenuObj;
    } else {
        self[2] = new Obj80454DEC;
    }
    return self;
}


#include "JSystem/JAudio/JASFakeMatchFSA.h"
