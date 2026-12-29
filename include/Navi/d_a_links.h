#ifndef NAVI_D_A_LINKS_H
#define NAVI_D_A_LINKS_H

#include "types.h"
#include "Navi/d_npc.h" // NaviJ3DModel and NaviNpcMatAnm

// The actor that shows the four Links together with six other models (p1b.bmd, p1c.bmd...).
// Its real name isn't known yet: "links" comes from the Links' animation files (link_green.bck...).

// What the symbols that still have placeholder names are:
//   fn_80064FB0  createHeap: builds the models and their animations
//   fn_80065DC4  draw
//   fn_8006686C  places the models
//   fn_80066A80  runs the state function
//
// and the functions of other files that it calls (The Wind Waker's names):
//   fn_8000DABC  mDoExt_btpAnm::init
//   fn_8000E7B0  mDoExt_bckAnm::init

#define NAVI_LINKS_NUM 4

// mDoExt_bckAnm: a joint animation that is applied to a model.
struct NaviBckAnm {
    /* 0x0 */ void* vtable;
    /* 0x4 */ void* frameCtrl; // J3DFrameCtrl
    /* 0x8 */ void* anm;
    /* 0xC */ void* mtxCalc;
}; // size 0x10

struct NaviLinks : NaviActor {
    /* 0x244 */ u8 unk_0x244[8];
    /* 0x24C */ NaviJ3DModelData* linkModelData; // shared by the Links
    /* 0x250 */ NaviJ3DModel* linkModels[NAVI_LINKS_NUM];
    /* 0x260 */ NaviJ3DModel* models[6];         // the other models
    /* 0x278 */ void* linkTextures[NAVI_LINKS_NUM]; // each Link's texture, put in the shared model to draw them
    /* 0x288 */ void* emitters[5];               // particles
    /* 0x29C */ NaviBckAnm linkBck[NAVI_LINKS_NUM];
    /* 0x2DC */ NaviBckAnm modelBck[6];          // of models[]
    /* 0x33C */ NaviNpcMatAnm linkBtk[NAVI_LINKS_NUM]; // mDoExt_btkAnm (texture matrices)
    /* 0x36C */ NaviNpcMatAnm modelBtk;          // of models[0]
    /* 0x378 */ NaviNpcMatAnm linkBtp[NAVI_LINKS_NUM]; // mDoExt_btpAnm (texture patterns)
    /* 0x3A8 */ NaviNpcMatAnm modelBtp;          // of models[0]
};

#endif
