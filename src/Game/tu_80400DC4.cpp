#include "Game/RegionalOffsets.h"
#include "types.h"
#include "JSystem/J2D/J2DGrafContext.h"
#include "JSystem/J3D/J3DSys.h"
#include "JSystem/JFramework/JFWDisplay.h"
#include "JSystem/JUtility/JUTVideo.h"
#include "JSystem/J2D/J2DPane.h"
#include "JSystem/J2D/J2DPicture.h"
#include "JSystem/JUtility/JUTFont.h"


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
extern "C" u8 gGameSharedState[];
extern "C" void* lbl_8053ACA8;
extern "C" s32 lbl_8053ADE0;
extern "C" s8 lbl_8053ADE4;
extern "C" void* lbl_8053ADD8;
extern "C" void* gSoundMgr;
extern "C" void fn_80400DC4(s32, s32);
extern "C" void fn_804595E4(void*, s32);
extern "C" u8 lbl_80479CA0[];
extern "C" u8 lbl_80479F00[];
extern "C" u8 lbl_80479C60[];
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
// Centers a disc error message in the framebuffer and draws it with a drop shadow.
extern "C" void fn_80400DC4(s32 unused, s32 messageIndex) {
    DvdMsgInfoBlock* info = (DvdMsgInfoBlock*)(lbl_80479CA0 + 0x20);
    char* message = (char*)info + info->size + info->offsets[messageIndex] + 8;
    f32 frameWidth = (f32)(s32)JUTVideo::getManager()->getRenderMode()->fbWidth;
    J2DTextBox::TFontSize fontSize;
    fontSize.x = 27.0f;
    fontSize.y = 27.0f;
    f32 left = 0.0f;
    J2DTextBox foregroundText(0x5445585431ULL, JGeometry::TBox2f(left, 0.0f, left + frameWidth, 200.0f), (ResFONT*)lbl_80479F00, (const char*)message, -1, J2DHBIND_Center, J2DVBIND_Center);
    J2DTextBox shadowText(0x5445585432ULL, JGeometry::TBox2f(left, 0.0f, left + frameWidth, 200.0f), (ResFONT*)lbl_80479F00, (const char*)message, -1, J2DHBIND_Center, J2DVBIND_Center);
    J2DPicture backdrop(0x5049435431ULL, JGeometry::TBox2f(0.0f, 0.0f, 665.0f, 530.0f), (ResTIMG*)lbl_80479C60, (ResTLUT*)0);
    foregroundText.setFontSize(fontSize);
    setTextCharColor(foregroundText, JUtility::TColor(255, 200, 0, 255));
    setTextGradColor(foregroundText, JUtility::TColor(255, 180, 0, 255));
    foregroundText.setCharSpace(0.0f);
    foregroundText.setLineSpace(27.0f);
    foregroundText.setBlack(JUtility::TColor(255, 255, 255, 0));
    shadowText.setFontSize(fontSize);
    setTextCharColor(shadowText, JUtility::TColor(0, 0, 0, 200));
    setTextGradColor(shadowText, JUtility::TColor(0, 0, 0, 200));
    shadowText.setCharSpace(0.0f);
    shadowText.setLineSpace(27.0f);
    backdrop.setAlpha(130);
    JUTResFont font((ResFONT*)lbl_80479F00, (JKRHeap*)0);
    JUTFont::TWidth glyphWidth;
    f32 lineWidths[6];
    JUTFont* fontPtr = &font;
    s16 textHeight;
    int lineIndex;
    f32 maxLineWidth;
    f32 y;
    f32 x;

    maxLineWidth = 0.0f;
    for (int i = 0; i < 6; i++) {
        lineWidths[i] = 0.0f;
    }
    textHeight = 0x1b;
    lineIndex = 0;
    while (*message != 0) {
        if (*message == '\n') {
            textHeight += 0x1b;
            lineIndex++;
        } else {
            fontPtr->getWidthEntry((u8)*message, &glyphWidth);
            lineWidths[lineIndex] += (f32)(s32)glyphWidth.w1;
        }
        message++;
    }

    for (int i = 0; i < 6; i++) {
        if (maxLineWidth < lineWidths[i]) {
            maxLineWidth = lineWidths[i];
        }
    }
    const GXRenderModeObj* mode = JUTVideo::getManager()->getRenderMode();
    x = ((f32)(s32)mode->fbWidth - maxLineWidth) / 2.0f;
    y = (f32)((s32)mode->efbHeight - textHeight) / 2.0f;
    shadowText.draw(2.0f + x, 2.0f + (10.0f + y), frameWidth, J2DHBIND_Left);
    foregroundText.draw(x, 10.0f + y, frameWidth, J2DHBIND_Left);
}
#pragma fp_contract reset
extern "C" void fn_80401318(s32 param_1, s32 param_2) {
    JFWDisplay::getManager()->beginRender();
    if (gGameSharedState[SHARED_FLAG_OFFSET(0x251)] == 0 || gGameSharedState[SHARED_FLAG_OFFSET(0x251)] > 0x5a) {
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
        fn_804595E4(gSoundMgr, 1);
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
    if (status2 == 1) gGameSharedState[SHARED_FLAG_OFFSET(0x250)] = 1;
    return status2;
}

class DvdErrorChecker {
public:
    DvdErrorChecker() {}
    virtual ~DvdErrorChecker();
};

// Static initialization registers the DVD error checker for destruction and initializes the JAS pools.
DvdErrorChecker gDvdErrorChecker;

#include "JSystem/JAudio/JASFakeMatchFSA.h"
