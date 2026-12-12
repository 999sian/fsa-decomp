#include "types.h"
#include "JSystem/J2D/J2DGrafContext.h"
#include "JSystem/J3D/J3DSys.h"
#include "JSystem/JFramework/JFWDisplay.h"
#include "JSystem/JUtility/JUTVideo.h"
#include "JSystem/J2D/J2DPane.h"
#include "JSystem/J2D/J2DPicture.h"
#include "JSystem/JUtility/JUTFont.h"


static inline void setTextColors(J2DTextBox& box, JUtility::TColor a, JUtility::TColor b) {
    box.mCharColor = JUtility::TColor(a.toUInt32());
    box.mGradientColor = JUtility::TColor(b.toUInt32());
}

static inline void setTextCharColor(J2DTextBox& box, JUtility::TColor color) {
    box.mCharColor = JUtility::TColor(color.toUInt32());
}

static inline void setTextGradColor(J2DTextBox& box, JUtility::TColor color) {
    box.mGradientColor = JUtility::TColor(color.toUInt32());
}

extern "C" s32 DVDGetDriveStatus(void);
extern "C" u32 fn_802B1DCC(void*);
extern "C" void fn_802B1DE8(void*);
extern "C" void fn_802B1BE0(void*, s32, u32, s32);
extern "C" void fn_80401318(s32, s32);
extern "C" u8 lbl_80529DEC[];
extern "C" void* lbl_8053ACA8;
extern "C" s32 lbl_8053ADE0;
extern "C" s8 lbl_8053ADE4;
extern "C" void* lbl_8053ADD8;
extern "C" void* lbl_8053AF80;
extern "C" void fn_80400DC4(s32, s32);
extern "C" void fn_804595E4(void*, s32);
extern "C" f32 lbl_80543830;
extern "C" const f32 lbl_80543834;
extern "C" f32 lbl_80543838;
extern "C" f32 lbl_8054383C;
extern "C" f32 lbl_80543840;
extern "C" f64 lbl_80543850;
extern "C" u8 lbl_80479CA0[];
extern "C" u8 lbl_80479F00[];
extern "C" u8 lbl_80479C60[];
extern "C" f32 lbl_80543844;
extern "C" f32 lbl_80543848;
extern "C" f32 lbl_8054384C;
static inline void setTextSize(J2DTextBox& box, J2DTextBox::TFontSize size) {
    box.mFontSize.x = size.x > lbl_80543834 ? size.x : lbl_80543834;
    box.mFontSize.y = size.y > lbl_80543834 ? size.y : lbl_80543834;
}
// INF1 block of the disc error message file; the text block follows it.
struct DvdMsgInfoBlock {
    u32 magic;
    u32 size;
    u16 num;
    u16 entrySize;
    u32 pad;
    u32 offsets[1];
};

#pragma fp_contract off
extern "C" void fn_80400DC4(s32 param_1, s32 param_2) {
    DvdMsgInfoBlock* info = (DvdMsgInfoBlock*)(lbl_80479CA0 + 0x20);
    char* str = (char*)info + info->size + info->offsets[param_2] + 8;
    f32 width = (f32)(s32)JUTVideo::getManager()->getRenderMode()->fbWidth;
    J2DTextBox::TFontSize size;
    size.x = 27.0f;
    size.y = 27.0f;
    f32 left = 0.0f;
    J2DTextBox tb1(0x5445585431ULL, JGeometry::TBox2f(left, 0.0f, left + width, 200.0f), (ResFONT*)lbl_80479F00, (const char*)str, -1, (J2DTextBoxHBinding)0, (J2DTextBoxVBinding)0);
    J2DTextBox tb2(0x5445585432ULL, JGeometry::TBox2f(left, 0.0f, left + width, 200.0f), (ResFONT*)lbl_80479F00, (const char*)str, -1, (J2DTextBoxHBinding)0, (J2DTextBoxVBinding)0);
    J2DPicture pic(0x5049435431ULL, JGeometry::TBox2f(0.0f, 0.0f, 665.0f, 530.0f), (ResTIMG*)lbl_80479C60, (ResTLUT*)0);
    tb1.setFontSize(size);
    setTextCharColor(tb1, JUtility::TColor(255, 200, 0, 255));
    setTextGradColor(tb1, JUtility::TColor(255, 180, 0, 255));
    tb1.setCharSpace(0.0f);
    tb1.setLineSpace(27.0f);
    tb1.setBlack(JUtility::TColor(255, 255, 255, 0));
    tb2.setFontSize(size);
    setTextCharColor(tb2, JUtility::TColor(0, 0, 0, 200));
    setTextGradColor(tb2, JUtility::TColor(0, 0, 0, 200));
    tb2.setCharSpace(0.0f);
    tb2.setLineSpace(27.0f);
    pic.setAlpha(130);
    JUTResFont font((ResFONT*)lbl_80479F00, (JKRHeap*)0);
    JUTFont::TWidth tw;
    f32 lines[6];
    JUTFont* fontPtr = &font;
    s16 yy;
    int line;
    f32 maxW;
    f32 y;
    f32 x;

    maxW = 0.0f;
    for (int i = 0; i < 6; i++) {
        lines[i] = 0.0f;
    }
    yy = 0x1b;
    line = 0;
    while (*str != 0) {
        if (*str == '\n') {
            yy += 0x1b;
            line++;
        } else {
            fontPtr->getWidthEntry((u8)*str, &tw);
            lines[line] += (f32)(s32)tw.w1;
        }
        str++;
    }

    for (int i = 0; i < 6; i++) {
        if (maxW < lines[i]) {
            maxW = lines[i];
        }
    }
    const GXRenderModeObj* mode = JUTVideo::getManager()->getRenderMode();
    x = ((f32)(s32)mode->fbWidth - maxW) / 2.0f;
    y = (f32)((s32)mode->efbHeight - yy) / 2.0f;
    tb2.draw(2.0f + x, 2.0f + (10.0f + y), width, (J2DTextBoxHBinding)2);
    tb1.draw(x, 10.0f + y, width, (J2DTextBoxHBinding)2);
}
#pragma fp_contract reset
extern "C" void fn_80401318(s32 param_1, s32 param_2) {
    JFWDisplay::getManager()->beginRender();
    if (lbl_80529DEC[0x251] == 0 || lbl_80529DEC[0x251] > 0x5a) {
        j3dSys.drawInit();
        J2DOrthoGraph ortho(0.0f, 0.0f, (int)JUTVideo::getManager()->getFbWidth(), (int)JUTVideo::getManager()->getEfbHeight(), -1.0f, 1.0f);
        JFWDisplay::getManager()->setClearColor(JUtility::TColor(0, 0, 0, 0));
        ortho.setPort();
        if (param_2 == 4) {
            fn_80400DC4(param_1, 2);
        } else if (param_2 == 5) {
            fn_80400DC4(param_1, 1);
        } else if (param_2 == 6) {
            fn_80400DC4(param_1, 3);
        } else if (param_2 == 0xb) {
            fn_80400DC4(param_1, 4);
        } else if (param_2 == 1) {
            fn_80400DC4(param_1, 0);
        } else if (param_2 == -1) {
            fn_80400DC4(param_1, 5);
        }
    }
    JFWDisplay::getManager()->endRender();
    JFWDisplay::getManager()->endFrame();
    if (param_2 == -1 && *((u8*)lbl_8053ADD8 + 4) != 0) {
        fn_804595E4(lbl_8053AF80, 1);
    }
}

extern "C" s32 fn_80401518(s32 param_1) {
    s32 status;
    s32 status2;
    if (lbl_8053ADE4 == 0) {
        lbl_8053ADE0 = 0;
        lbl_8053ADE4 = 1;
    }
    status = DVDGetDriveStatus();
    if (status != 0 && status != 1) lbl_8053ADE0 = 1;
    if (lbl_8053ADE0 != 0) {
        if (status == 0) lbl_8053ADE0 = 0;
        else {
            status2 = DVDGetDriveStatus();
            if (status2 != -1 && (u8)fn_802B1DCC(lbl_8053ACA8)) {
                fn_802B1DE8(lbl_8053ACA8);
                fn_802B1BE0(lbl_8053ACA8, 1, 0x80000000, 0);
            } else fn_80401318(param_1, status);
        }
    }
    status2 = lbl_8053ADE0;
    if (status2 == 1) lbl_80529DEC[0x250] = 1;
    return status2;
}

class DvdErrorChecker {
public:
    DvdErrorChecker() {}
    virtual ~DvdErrorChecker();
};

DvdErrorChecker lbl_8053ADE8;

#include "JSystem/JAudio/JASFakeMatchFSA.h"
