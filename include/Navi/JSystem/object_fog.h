#ifndef NAVI_JSYSTEM_OBJECT_FOG_H
#define NAVI_JSYSTEM_OBJECT_FOG_H

#include "types.h"
#include "Navi/JSystem/object_camera.h"

// JStudio_JStage's fog adaptor: it changes the game's fog with the values of a cutscene.

// JStage::TFog
struct NaviStageFog : NaviStageObject {
    virtual s32 JSGGetFogFunction();
    virtual void JSGSetFogFunction(s32 function);
    virtual f32 JSGGetStartZ();
    virtual void JSGSetStartZ(f32 startZ);
    virtual f32 JSGGetEndZ();
    virtual void JSGSetEndZ(f32 endZ);
    virtual u32 JSGGetColor(); // a GXColor, RGBA
    virtual void JSGSetColor(const u32& color);
};

// The adaptor's values.
enum NaviStudioFogValue {
    NAVI_FOG_VALUE_COLOR_R,
    NAVI_FOG_VALUE_COLOR_G,
    NAVI_FOG_VALUE_COLOR_B,
    NAVI_FOG_VALUE_COLOR_A,
    NAVI_FOG_VALUE_START_Z,
    NAVI_FOG_VALUE_END_Z,
    NAVI_FOG_VALUE_NUM
};

// JStudio_JStage::TAdaptor_fog
struct NaviStudioFogAdaptor {
    /* 0x00 */ void* vtable;
    /* 0x04 */ NaviStudioVariableValue* values;
    /* 0x08 */ u32 valueNum;
    /* 0x0C */ NaviStudioVariableValue valueStorage[NAVI_FOG_VALUE_NUM];
    /* 0x84 */ void* system; // JStage::TSystem, finds objects by name
    /* 0x88 */ NaviStageFog* fog;
};

// Ties one of the adaptor's values to the fog's setter and getter for it.
struct NaviStudioFogOutput {
    /* 0x00 */ void* vtable;
    /* 0x04 */ s32 valueId; // NaviStudioFogValue, -1 ends the table
    /* 0x08 */ void (NaviStageFog::*setter)(f32 value);
    /* 0x14 */ f32 (NaviStageFog::*getter)();
}; // size 0x20

#endif
