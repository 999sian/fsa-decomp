#include "types.h"
#include "JSystem/J2D/J2DPane.h"
#include "JSystem/JAudio/JASFakeMatchFSA.h"
#include "JSystem/J2D/J2DScreen.h"
#include "JSystem/J2D/J2DPicture.h"


extern "C" void PrologueText_SetScroll(u8* this_, f32 val) {
    this_[0x18] = 1;
    *(f32*)(this_ + 0x14) = val;
}

extern "C" void PrologueText_Update(u8* this_) {
    if (this_[0x18] != 0) {
        f32 x = (*(J2DPane**)(this_ + 8))->search(0x54703031)->getBounds()->i.x;
        (*(J2DPane**)(this_ + 8))->search(0x54703031)->move(x, *(f32*)(this_ + 0xc) - *(f32*)(this_ + 0x14));
        x = (*(J2DPane**)(this_ + 8))->search(0x54703032)->getBounds()->i.x;
        (*(J2DPane**)(this_ + 8))->search(0x54703032)->move(x, *(f32*)(this_ + 0x10) - *(f32*)(this_ + 0x14));
    }
}

extern "C" void Graphics_SetOrthoPort(void* p);
extern "C" void* gGraphicsMgr;
extern "C" const f32 lbl_80543DC8;
extern "C" void draw__9J2DScreenFffPC14J2DGrafContext(void* self, f32 x, f32 y, void* ctx);
extern "C" void PrologueText_Draw(u8* this_) {
    if (this_[0x18] != 0) {
        Graphics_SetOrthoPort(gGraphicsMgr);
        (*(J2DScreen**)(this_ + 4))->draw(lbl_80543DC8, lbl_80543DC8, *(J2DGrafContext**)((u8*)gGraphicsMgr + 0x10));
        (*(J2DScreen**)(this_ + 8))->setScissor(true);
        (*(J2DScreen**)(this_ + 8))->draw(lbl_80543DC8, lbl_80543DC8, *(J2DGrafContext**)((u8*)gGraphicsMgr + 0x10));
        this_[0x18] = 0;
    }
}

extern "C" void __dl__FPv(void* p);
extern "C" char PrologueText_vtable[];
extern "C" s32 gPrologueText;

class RupyDeletable {
public:
    virtual ~RupyDeletable();
};
extern "C" void* PrologueText_Delete(void** this_, s16 param_2) {
    if (this_ != nullptr) {
        void** p = this_;
        s32 i = 0;
        *this_ = PrologueText_vtable;
        do {
            delete (RupyDeletable*)p[1];
            i++;
            p++;
            *p = nullptr;
        } while (i < 2);
        gPrologueText = 0;
        if (param_2 > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

extern "C" char sPrologueBloName[];
extern "C" char sPrologueMaskBloName[];
extern "C" char gGameSharedState[];
extern "C" u8* gMsgMgr;
extern "C" f32 lbl_80543DCC;
extern "C" f32 lbl_80543DD0;
extern "C" f32 FormatMessageAndMeasure(char*, s32, s32, s32, s32);
extern "C" char* getStringPtr__10J2DTextBoxCFv(void* this_);
// Constructor of the opening prologue's scrolling text: loads op_prologue.blo (+4) and the
// masked text screen op_prologue_m.blo (+8), gives the two text boxes 'Tp01'/'Tp02' the game font
// and their formatted message, remembers their start Y (+0xc, +0x10), stretches them vertically,
// and blacks out the 'Pblk01' picture.
extern "C" void* PrologueText_Create(u8* this_) {
    *(void**)this_ = PrologueText_vtable;
    gPrologueText = (s32)this_;
    *(J2DScreen**)(this_ + 4) = new J2DScreen();
    (*(J2DScreen**)(this_ + 4))->setPriority(sPrologueBloName, 0x1100000, *(JKRArchive**)(gGameSharedState + 0x10));
    *(J2DScreen**)(this_ + 8) = new J2DScreen();
    (*(J2DScreen**)(this_ + 8))->setPriority(sPrologueMaskBloName, 0x1100000, *(JKRArchive**)(gGameSharedState + 0x10));
    JUTFont* font = *(JUTFont**)(gMsgMgr + 0x154);
    ((J2DTextBox*)(*(J2DScreen**)(this_ + 8))->search('Tp01'))->setFont(font);
    font = *(JUTFont**)(gMsgMgr + 0x154);
    ((J2DTextBox*)(*(J2DScreen**)(this_ + 8))->search('Tp02'))->setFont(font);
    FormatMessageAndMeasure(((J2DTextBox*)(*(J2DScreen**)(this_ + 8))->search('Tp01'))->getStringPtr(), 0x14a, 0, 0, 0);
    FormatMessageAndMeasure(((J2DTextBox*)(*(J2DScreen**)(this_ + 8))->search('Tp02'))->getStringPtr(), 0x14a, 0, 0, 0);
    *(f32*)(this_ + 0xc) = lbl_80543DCC + (*(J2DScreen**)(this_ + 8))->search('Tp01')->getBounds()->i.y;
    *(f32*)(this_ + 0x10) = lbl_80543DCC + (*(J2DScreen**)(this_ + 8))->search('Tp02')->getBounds()->i.y;
    f32 height = (*(J2DScreen**)(this_ + 8))->search('Tp01')->getHeight();
    J2DPane* text1 = (*(J2DScreen**)(this_ + 8))->search('Tp01');
    (*(J2DScreen**)(this_ + 8))->search('Tp01')->resize(text1->getWidth(), height = lbl_80543DD0 * height);
    J2DPane* text2 = (*(J2DScreen**)(this_ + 8))->search('Tp02');
    (*(J2DScreen**)(this_ + 8))->search('Tp02')->resize(text2->getWidth(), height);
    ((J2DPicture*)(*(J2DScreen**)(this_ + 8))->search(0x000050626C6B3031ULL /* 'Pblk01' */))->setBlackWhite(JUtility::TColor(0), JUtility::TColor(0));
    *(u8*)(this_ + 0x18) = 0;              // visible
    *(f32*)(this_ + 0x14) = lbl_80543DC8;  // scroll
    return this_;
}


