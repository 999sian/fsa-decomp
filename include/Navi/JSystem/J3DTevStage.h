#ifndef NAVI_JSYSTEM_J3DTEVSTAGE_H
#define NAVI_JSYSTEM_J3DTEVSTAGE_H

#include "types.h"

// Views of JSystem's J3DTevStageInfo and J3DTevStage (JSystem/J3D/J3DTypes.h),
// for the Navi sources whose own GX prototypes clash with that header.

struct NaviJ3DTevStageInfo {
    /* 0x00 */ u8 tevStageMode;
    /* 0x01 */ u8 colorInA;
    /* 0x02 */ u8 colorInB;
    /* 0x03 */ u8 colorInC;
    /* 0x04 */ u8 colorInD;
    /* 0x05 */ u8 colorOp;
    /* 0x06 */ u8 colorBias;
    /* 0x07 */ u8 colorScale;
    /* 0x08 */ u8 colorClamp;
    /* 0x09 */ u8 colorRegId;
    /* 0x0A */ u8 alphaInA;
    /* 0x0B */ u8 alphaInB;
    /* 0x0C */ u8 alphaInC;
    /* 0x0D */ u8 alphaInD;
    /* 0x0E */ u8 alphaOp;
    /* 0x0F */ u8 alphaBias;
    /* 0x10 */ u8 alphaScale;
    /* 0x11 */ u8 alphaClamp;
    /* 0x12 */ u8 alphaRegId;
    /* 0x13 */ u8 unk_0x13;
};

// The two BP commands (colour and alpha) of a TEV stage.
struct NaviJ3DTevStage {
    void setTevColorOp(u8 op, u8 bias, u8 scale, u8 clamp, u8 reg) {
        tevColorOp = tevColorOp & ~0x04 | op << 2;
        if (op <= 1) {
            tevColorOp = tevColorOp & ~0x30 | scale << 4;
            tevColorOp = tevColorOp & ~0x03 | bias;
        } else {
            tevColorOp = tevColorOp & ~0x30 | (op >> 1 & 3) << 4;
            tevColorOp = tevColorOp & ~0x03 | 3;
        }
        tevColorOp = tevColorOp & ~0x08 | clamp << 3;
        tevColorOp = tevColorOp & ~0xc0 | reg << 6;
    }
    void setTevColorAB(u8 a, u8 b) { tevColorAB = a << 4 | b; }
    void setTevColorCD(u8 c, u8 d) { tevColorCD = c << 4 | d; }
    void setAlphaA(u8 a) { tevAlphaAB = tevAlphaAB & ~0xe0 | a << 5; }
    void setAlphaB(u8 b) { tevAlphaAB = tevAlphaAB & ~0x1c | b << 2; }
    void setAlphaC(u8 c) {
        tevAlphaAB = tevAlphaAB & ~0x03 | c >> 1;
        tevSwapModeInfo = tevSwapModeInfo & ~0x80 | c << 7;
    }
    void setAlphaD(u8 d) { tevSwapModeInfo = tevSwapModeInfo & ~0x70 | d << 4; }
    void setAlphaABCD(u8 a, u8 b, u8 c, u8 d) {
        setAlphaA(a);
        setAlphaB(b);
        setAlphaC(c);
        setAlphaD(d);
    }
    void setTevAlphaOp(u8 op, u8 bias, u8 scale, u8 clamp, u8 reg) {
        tevAlphaOp = tevAlphaOp & ~0x04 | op << 2;
        if (op <= 1) {
            tevAlphaOp = tevAlphaOp & ~0x03 | bias;
            tevAlphaOp = tevAlphaOp & ~0x30 | scale << 4;
        } else {
            tevAlphaOp = tevAlphaOp & ~0x30 | (op >> 1 & 3) << 4;
            tevAlphaOp = tevAlphaOp & ~0x03 | 3;
        }
        tevAlphaOp = tevAlphaOp & ~0x08 | clamp << 3;
        tevAlphaOp = tevAlphaOp & ~0xc0 | reg << 6;
    }
    void setTevStageInfo(const NaviJ3DTevStageInfo& info) {
        setTevColorOp(info.colorOp, info.colorBias, info.colorScale, info.colorClamp, info.colorRegId);
        setTevColorAB(info.colorInA, info.colorInB);
        setTevColorCD(info.colorInC, info.colorInD);
        setAlphaABCD(info.alphaInA, info.alphaInB, info.alphaInC, info.alphaInD);
        setTevAlphaOp(info.alphaOp, info.alphaBias, info.alphaScale, info.alphaClamp, info.alphaRegId);
    }

    /* 0x0 */ u8 bpCommand1;
    /* 0x1 */ u8 tevColorOp;
    /* 0x2 */ u8 tevColorAB;
    /* 0x3 */ u8 tevColorCD;
    /* 0x4 */ u8 bpCommand2;
    /* 0x5 */ u8 tevAlphaOp;
    /* 0x6 */ u8 tevAlphaAB;
    /* 0x7 */ u8 tevSwapModeInfo;
};

#endif
