#ifndef NAVI_JSYSTEM_J2DGRAFCONTEXT_H
#define NAVI_JSYSTEM_J2DGRAFCONTEXT_H

#include "types.h"

// Views of JSystem's 2D graphics contexts (JSystem/J2D/J2DGrafContext.h) for the
// Navi sources that can't include the JSystem headers yet.

// J2DGrafContext: the virtual functions, in vtable order.
struct NaviJ2DGrafContext {
    virtual void destroy(void);                                 // 0x08, ~J2DGrafContext
    virtual void place(const void* bounds);                     // 0x0C, takes a TBox2f
    virtual void placeRect(f32 x, f32 y, f32 width, f32 height); // 0x10, the other place()
    virtual void setPort(void);                                 // 0x14
    virtual void setup2D(void);                                 // 0x18
    virtual void setScissor(void);                              // 0x1C
    virtual s32 getGrafType(void);                              // 0x20
    virtual void setLookat(void);                               // 0x24

    /* 0x04 */ u8 unk_0x04[0xB8];
}; // size 0xBC

// J2DOrthoGraph
struct NaviJ2DOrthoGraph : NaviJ2DGrafContext {
    /* 0xBC */ f32 orthoLeft;
    /* 0xC0 */ f32 orthoTop;
    /* 0xC4 */ f32 orthoRight;
    /* 0xC8 */ f32 orthoBottom;
    /* 0xCC */ f32 near; // negated
    /* 0xD0 */ f32 far;  // negated
}; // size 0xD4

#endif
