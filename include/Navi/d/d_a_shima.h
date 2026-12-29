#ifndef NAVI_D_D_A_SHIMA_H
#define NAVI_D_D_A_SHIMA_H

#include "Navi/J3DFrameCtrl.h"
#include "Navi/JSystem/J3DModel.h"

// mDoExt_btkAnm (m_Do/m_Do_ext.h): a texture scroll (.btk) animation.
struct NaviBtkAnm {
    /* 0x0 */ void* unk_0x0;
    /* 0x4 */ NaviJ3DFrameCtrl* frameCtrl;
    /* 0x8 */ void* anm; // J3DAnmTextureSRTKey
};

// The island ("shima") actor, d_a_shima.cpp. The model names come from its asserts.
struct daShima_c {
    /* 0x000 */ u8 unk_0x0[0x180];
    /* 0x180 */ u8 tevStr[0xCC]; // light and fog settings (dKy_tevstr_c in The Wind Waker); real size unknown
    /* 0x24C */ NaviJ3DModel* m_simaModel;
    /* 0x250 */ NaviJ3DModel* m_ike2Model; // the pond ("ike")
    /* 0x254 */ NaviBtkAnm m_btk;          // scrolls the pond's textures
    /* 0x260 */ s8 m_state;
};

#endif
