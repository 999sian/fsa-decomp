#include "types.h"
#include "Game/RegionalOffsets.h"
#if defined(VERSION_G4SJ01)
#include "JSystem/J2D/J2DPicture.h"
#include "JSystem/JUtility/JUTVideo.h"
#else
#include "JSystem/J2D/J2DScreen.h"
#endif

struct StaffLoadBase {
    void* next;
    u8 done;
};

struct StaffLoad : StaffLoadBase {
    virtual ~StaffLoad();
    u8 padC[8];
    void* data;
};

struct StaffRoll {
    char* vtable;
#if !defined(VERSION_G4SJ01)
    J2DPane* picture;
#endif
    J2DPane* page;
    StaffLoad* loader;
#if !defined(VERSION_G4SJ01)
    u32 unk10;
#endif
    u8 drawRequest;
    u8 pageIndex;
    u8 state;
#if !defined(VERSION_G4SJ01)
    J2DScreen* screen() const { return static_cast<J2DScreen*>(page); }
#endif
};

#ifdef __MWERKS__
typedef char StaffRollSizeCheck[sizeof(StaffRoll) == STAFF_ROLL_SIZE ? 1 : -1];
#endif

extern "C" char lbl_804B1D10[];
extern "C" void* lbl_8053AF30;
extern "C" void* gGraphicsMgr;
extern "C" void Graphics_SetOrthoPort(void*);
extern "C" void* gGameContext;
extern "C" void* sCurrentHeap__7JKRHeap;
extern "C" void becomeCurrentHeap__7JKRHeapFv(void*);
extern "C" void freeAll__7JKRHeapFv(void*);
extern "C" void __dl__FPv(void* p);
extern "C" int snprintf(char* s, unsigned long n, const char* fmt, ...);
#if defined(VERSION_G4SJ01)
extern "C" void* fn_804019A8(void* path, u8 allocDir, void* heap);
#else
extern "C" f32 lbl_80543DC0;
extern "C" void* gMsgMgr;
extern "C" void* ArchiveLoader_Request(const char* path, int mode, void* heap);
extern "C" const char* getStringPtr__10J2DTextBoxCFv(void* self);
extern "C" void FormatMessageAndMeasure(const char*, u32, u32, u32, u32);
static const u32 staffMessageIds[8] = {0x85b, 0x85c, 0x85d, 0x85e, 0x85f, 0x860, 0x862, 0x863};
static inline JUTFont* getMenuFont() { return *(JUTFont**)((u8*)gMsgMgr + 0x154); }
#endif

static inline void* getStaffHeap()
{
    return *(void**)((u8*)*(void**)((u8*)gGameContext + 4) + 0x30);
}

static inline void freeStaffPage(J2DPane*& page)
{
    void* oldHeap = sCurrentHeap__7JKRHeap;
    becomeCurrentHeap__7JKRHeapFv(getStaffHeap());
    delete page;
    page = NULL;
    freeAll__7JKRHeapFv(getStaffHeap());
    becomeCurrentHeap__7JKRHeapFv(oldHeap);
}

extern "C" u8 StaffRoll_RequestPage(void* obj, u8 index)
{
    StaffRoll* staff = (StaffRoll*)obj;
    if (index >= 8) {
        return 0;
    }
    if (staff->state == 3) {
        if (staff->pageIndex == index) {
            return 1;
        }
        staff->pageIndex = index;
        staff->state = 1;
        freeStaffPage(staff->page);
    } else if (staff->state == 0) {
        staff->pageIndex = index;
        staff->state = 1;
    }
    return 0;
}

extern "C" void StaffRoll_Draw(void* obj)
{
    StaffRoll* staff = (StaffRoll*)obj;
    if (staff->drawRequest != 0 && staff->state == 3 && staff->page != NULL) {
        Graphics_SetOrthoPort(gGraphicsMgr);
#if defined(VERSION_G4SJ01)
        static_cast<J2DPicture*>(staff->page)->draw(0.0f, 0.0f, (int)JUTGetVideoManager()->getFbWidth(),
                                                   (int)JUTGetVideoManager()->getEfbHeight(), false, false, false);
#else
        staff->screen()->draw(lbl_80543DC0, lbl_80543DC0, *(J2DGrafContext**)((u8*)gGraphicsMgr + 0x10));
#endif
        staff->drawRequest = 0;
    }
}

#pragma peephole on
#pragma opt_strength_reduction off
// Japan loads each page as a raw BTI; other regions populate a screen from an archive.
extern "C" void StaffRoll_UpdateLoad(void* obj)
{
    StaffRoll* staff = (StaffRoll*)obj;
#if defined(VERSION_G4SJ01)
    char path[0x25];
#else
    char path[32];
    char screenName[20];
#endif

    if (staff->state == 1 || staff->state == 2) {
        void* oldHeap = sCurrentHeap__7JKRHeap;
        becomeCurrentHeap__7JKRHeapFv(getStaffHeap());
        if (staff->state == 1) {
#if defined(VERSION_G4SJ01)
            snprintf(path, sizeof(path), "/GC4Sword/staff/kk_staffroll_p0%d.bti", staff->pageIndex + 1);
            staff->loader = (StaffLoad*)fn_804019A8(path, 0, getStaffHeap());
#else
            snprintf(path, 0x1f, "/GC4Sword_usa/staff/staff%d.arc", staff->pageIndex + 1);
            staff->loader = (StaffLoad*)ArchiveLoader_Request(path, 0, getStaffHeap());
#endif
            staff->state = 2;
        }
        if (staff->loader != NULL && staff->loader->done == 1) {
#if defined(VERSION_G4SJ01)
            staff->page = new J2DPicture((const ResTIMG*)staff->loader->data);
#else
            staff->page = new J2DScreen();
            snprintf(screenName, 0x11, "staffroll_p%d.blo", staff->pageIndex + 1);
            staff->screen()->setPriority(screenName, 0x1100000, (JKRArchive*)staff->loader->data);
            ((J2DTextBox*)staff->page->search('Tstf01'))->setFont(getMenuFont());
            ((J2DTextBox*)staff->page->search('Tstf02'))->setFont(getMenuFont());
            FormatMessageAndMeasure(getStringPtr__10J2DTextBoxCFv(staff->page->search('Tstf01')), staffMessageIds[staff->pageIndex], 0, 0, 0);
            FormatMessageAndMeasure(getStringPtr__10J2DTextBoxCFv(staff->page->search('Tstf02')), staffMessageIds[staff->pageIndex], 0, 0, 0);
            if (staff->pageIndex == 5) {
                ((J2DTextBox*)staff->page->search('Tstf03'))->setFont(getMenuFont());
                ((J2DTextBox*)staff->page->search('Tstf04'))->setFont(getMenuFont());
                FormatMessageAndMeasure(getStringPtr__10J2DTextBoxCFv(staff->page->search('Tstf03')), 0x861, 0, 0, 0);
                FormatMessageAndMeasure(getStringPtr__10J2DTextBoxCFv(staff->page->search('Tstf04')), 0x861, 0, 0, 0);
            }
#endif
            delete staff->loader;
            staff->state = 3;
        }
        becomeCurrentHeap__7JKRHeapFv(oldHeap);
    }
}
#pragma opt_strength_reduction reset

extern "C" void* fn_8044BCA4(StaffRoll* staff, s16 freeFlag)
{
    if (staff != NULL) {
        staff->vtable = lbl_804B1D10;
#if !defined(VERSION_G4SJ01)
        if (staff->picture != NULL) {
            freeStaffPage(staff->picture);
        }
#endif
        if (staff->page != NULL) {
            freeStaffPage(staff->page);
        }
        lbl_8053AF30 = NULL;
        if (freeFlag > 0) {
            __dl__FPv(staff);
        }
    }
    return staff;
}

extern "C" void* fn_8044BDCC(void* obj)
{
    StaffRoll* staff = (StaffRoll*)obj;
    staff->vtable = lbl_804B1D10;
    lbl_8053AF30 = staff;
#if !defined(VERSION_G4SJ01)
    staff->picture = NULL;
#endif
    staff->page = NULL;
    staff->loader = NULL;
#if !defined(VERSION_G4SJ01)
    staff->unk10 = 0;
#endif
    staff->drawRequest = 0;
    staff->pageIndex = 0xff;
    staff->state = 0;
    return staff;
}

#include "JSystem/JAudio/JASFakeMatchFSA.h"
