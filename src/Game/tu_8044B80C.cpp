#include "types.h"
#include "JSystem/J2D/J2DPane.h"
#include "JSystem/J2D/J2DScreen.h"

struct MenuArchive {
    u8 pad0[8];
    virtual void release(int);
};

struct FsaHeapUser {
    virtual void m0(int) = 0;
    virtual void m1() = 0;
    virtual void m2(int) = 0;
};


extern "C" char lbl_804B1D10[];
extern "C" void* lbl_8053AF30;
extern "C" void* gGraphicsMgr;
extern "C" f32 lbl_80543DC0;
extern "C" void Graphics_SetOrthoPort(void*);
extern "C" void draw__9J2DScreenFffPC14J2DGrafContext(void*, f32, f32, void*);
extern "C" void* gGameContext;
extern "C" void* sCurrentHeap__7JKRHeap;
extern "C" void becomeCurrentHeap__7JKRHeapFv(void*);
extern "C" void freeAll__7JKRHeapFv(void*);
extern "C" void __dl__FPv(void* p);
extern "C" int StaffRoll_RequestPage(u8* p, u8 param_2)
{
    void* oldHeap;

    if (param_2 >= 8) {
        return 0;
    }
    if (p[0x16] == 3) {
        if (p[0x15] == param_2) {
            return 1;
        }
        p[0x15] = param_2;
        p[0x16] = 1;
        oldHeap = sCurrentHeap__7JKRHeap;
        becomeCurrentHeap__7JKRHeapFv(*(void**)((u8*)*(void**)((u8*)gGameContext + 4) + 0x30));
        if (*(void**)(p + 8) != NULL) {
            FsaHeapUser* obj = *(FsaHeapUser**)(p + 8);
            obj->m0(1);
        }
        *(void**)(p + 8) = NULL;
        freeAll__7JKRHeapFv(*(void**)((u8*)*(void**)((u8*)gGameContext + 4) + 0x30));
        becomeCurrentHeap__7JKRHeapFv(oldHeap);
    } else if (p[0x16] == 0) {
        p[0x15] = param_2;
        p[0x16] = 1;
    }
    return 0;
}

extern "C" void StaffRoll_Draw(u8* p)
{
    if (p[0x14] != 0 && p[0x16] == 3 && *(void**)(p + 8) != NULL) {
        Graphics_SetOrthoPort(gGraphicsMgr);
        draw__9J2DScreenFffPC14J2DGrafContext(*(void**)(p + 8), lbl_80543DC0, lbl_80543DC0, *(void**)((u8*)gGraphicsMgr + 0x10));
        p[0x14] = 0;
    }
}

static const u32 staffMessageIds[8] = {0x85b, 0x85c, 0x85d, 0x85e, 0x85f, 0x860, 0x862, 0x863};
extern "C" void* gMsgMgr;
static inline JUTFont* getMenuFont() { return *(JUTFont**)((u8*)gMsgMgr + 0x154); }
extern "C" int snprintf(char* s, unsigned long n, const char* fmt, ...);
extern "C" void* ArchiveLoader_Request(const char* path, int mode, void* heap);
extern "C" void* __nw__FUl(unsigned long size);
extern "C" void __ct__9J2DScreenFv(void* self);
extern "C" void setPriority__9J2DScreenFPCcUlP10JKRArchive(void* pane, const char* name, unsigned long id, void* archive);
extern "C" const char* getStringPtr__10J2DTextBoxCFv(void* self);
extern "C" void FormatMessageAndMeasure(const char*, u32, u32, u32, u32);
#pragma peephole on
#pragma opt_strength_reduction off
// Loads the requested staff roll page in the staff heap: queues staff<n>.arc (state 1 -> 2); once it is in, builds
// staffroll_p<n>.blo, gives its text boxes the menu font and their credit messages, and frees the archive (state 3).
extern "C" void StaffRoll_UpdateLoad(u8* staff)
{
    char archivePath[32];
    char screenName[20];

    if (staff[0x16] == 1 || staff[0x16] == 2) {
        void* oldHeap = sCurrentHeap__7JKRHeap;
        becomeCurrentHeap__7JKRHeapFv(*(void**)((u8*)*(void**)((u8*)gGameContext + 4) + 0x30));
        if (staff[0x16] == 1) {
            snprintf(archivePath, 0x1f, "/GC4Sword_usa/staff/staff%d.arc", staff[0x15] + 1);
            *(void**)(staff + 0xc) = ArchiveLoader_Request(archivePath, 0, *(void**)((u8*)*(void**)((u8*)gGameContext + 4) + 0x30));
            staff[0x16] = 2;
        }
        if (*(void**)(staff + 0xc) != NULL) {
            if (((u8*)*(void**)(staff + 0xc))[4] == 1) { // loaded
                *(J2DScreen**)(staff + 8) = new J2DScreen();
                snprintf(screenName, 0x11, "staffroll_p%d.blo", staff[0x15] + 1);
                (*(J2DScreen**)(staff + 8))->setPriority(screenName, 0x1100000, *(JKRArchive**)((u8*)*(void**)(staff + 0xc) + 0x14));
                ((J2DTextBox*)(*(J2DScreen**)(staff + 8))->search('Tstf01'))->setFont(getMenuFont());
                ((J2DTextBox*)(*(J2DScreen**)(staff + 8))->search('Tstf02'))->setFont(getMenuFont());
                FormatMessageAndMeasure(getStringPtr__10J2DTextBoxCFv((*(J2DScreen**)(staff + 8))->search('Tstf01')), staffMessageIds[staff[0x15]], 0, 0, 0);
                FormatMessageAndMeasure(getStringPtr__10J2DTextBoxCFv((*(J2DScreen**)(staff + 8))->search('Tstf02')), staffMessageIds[staff[0x15]], 0, 0, 0);
                if (staff[0x15] == 5) {
                    ((J2DTextBox*)(*(J2DScreen**)(staff + 8))->search('Tstf03'))->setFont(getMenuFont());
                    ((J2DTextBox*)(*(J2DScreen**)(staff + 8))->search('Tstf04'))->setFont(getMenuFont());
                    FormatMessageAndMeasure(getStringPtr__10J2DTextBoxCFv((*(J2DScreen**)(staff + 8))->search('Tstf03')), 0x861, 0, 0, 0);
                    FormatMessageAndMeasure(getStringPtr__10J2DTextBoxCFv((*(J2DScreen**)(staff + 8))->search('Tstf04')), 0x861, 0, 0, 0);
                }
                if (*(void**)(staff + 0xc) != NULL) {
                    (*(MenuArchive**)(staff + 0xc))->release(1);
                }
                staff[0x16] = 3;
            }
        }
        becomeCurrentHeap__7JKRHeapFv(oldHeap);
    }
}
#pragma opt_strength_reduction reset
extern "C" void* fn_8044BCA4(u8* p, s16 param_2)
{
    void* oldHeap;

    if (p != 0) {
        *(char**)p = lbl_804B1D10;
        if (*(void**)(p + 4) != 0) {
            oldHeap = sCurrentHeap__7JKRHeap;
            becomeCurrentHeap__7JKRHeapFv(*(void**)((u8*)*(void**)((u8*)gGameContext + 4) + 0x30));
            if (*(void**)(p + 4) != 0) {
                ((FsaHeapUser*)*(void**)(p + 4))->m0(1);
            }
            *(void**)(p + 4) = 0;
            freeAll__7JKRHeapFv(*(void**)((u8*)*(void**)((u8*)gGameContext + 4) + 0x30));
            becomeCurrentHeap__7JKRHeapFv(oldHeap);
        }
        if (*(void**)(p + 8) != 0) {
            oldHeap = sCurrentHeap__7JKRHeap;
            becomeCurrentHeap__7JKRHeapFv(*(void**)((u8*)*(void**)((u8*)gGameContext + 4) + 0x30));
            if (*(void**)(p + 8) != 0) {
                ((FsaHeapUser*)*(void**)(p + 8))->m0(1);
            }
            *(void**)(p + 8) = 0;
            freeAll__7JKRHeapFv(*(void**)((u8*)*(void**)((u8*)gGameContext + 4) + 0x30));
            becomeCurrentHeap__7JKRHeapFv(oldHeap);
        }
        lbl_8053AF30 = 0;
        if (param_2 > 0) {
            __dl__FPv(p);
        }
    }
    return p;
}

extern "C" void fn_8044BDCC(u8* p)
{
    *(char**)p = lbl_804B1D10;
    lbl_8053AF30 = p;
    *(u32*)(p + 4) = 0;
    *(u32*)(p + 8) = 0;
    *(u32*)(p + 0xc) = 0;
    *(u32*)(p + 0x10) = 0;
    p[0x14] = 0;
    p[0x15] = 0xff;
    p[0x16] = 0;
}

void __sinit_tu_8044B80C_cpp(void) {}

#include "JSystem/JAudio/JASFakeMatchFSA.h"

