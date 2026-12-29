#ifndef NAVI_JSYSTEM_STUDIO_OBJECT_H
#define NAVI_JSYSTEM_STUDIO_OBJECT_H

#include "types.h"

// JStudio's objects: what a cutscene controls, through an adaptor made for each kind of object.

struct NaviStudioObject;
struct NaviStudioAdaptor;
struct NaviStudioVariableValue;

// JStudio::TVariableValue::TOutput: receives a value each time it's computed.
struct NaviStudioValueOutput {
    virtual void output(NaviStudioAdaptor* adaptor, f32 value);
};

typedef void (*NaviStudioValueUpdate)(NaviStudioVariableValue* value, f64 secondsPerFrame);

#define NAVI_STUDIO_AGE_MAX 0xFFFFFFFF

// JStudio::TVariableValue: a value the cutscene changes over time.
struct NaviStudioVariableValue {
    /* 0x00 */ f32 value;
    /* 0x04 */ u32 age; // frames since the value was set, stops at NAVI_STUDIO_AGE_MAX
    /* 0x08 */ NaviStudioValueUpdate update; // computes the value, NULL when it doesn't change
    /* 0x0C */ f32 parameter; // for the update function
    /* 0x10 */ NaviStudioValueOutput* output;
}; // size 0x14

// JStudio::data::TEOperationData: how the data of a cutscene gives a value.
enum NaviStudioOperationData {
    NAVI_STUDIO_DATA_VOID = 1,        // no data: the value stops changing
    NAVI_STUDIO_DATA_IMMEDIATE = 2,   // the value itself
    NAVI_STUDIO_DATA_TIME = 3,        // a speed: the value is multiplied by the time since it was set
    NAVI_STUDIO_DATA_FVR_NAME = 0x10, // the name of a function value
    NAVI_STUDIO_DATA_FVR_INDEX = 0x12 // the index of a function value
};

// JStudio::TAdaptor: applies the values of a cutscene to an object of the game.
struct NaviStudioAdaptor {
    virtual void destroy();
    virtual void prepare(NaviStudioObject* object);
    virtual void begin(NaviStudioObject* object);
    virtual void end(NaviStudioObject* object);
    virtual void update(NaviStudioObject* object, u32 frames);
    /* 0x04 */ NaviStudioVariableValue* values;
    /* 0x08 */ s32 valueNum;
};

// JStudio::TControl: the player, which can place the whole cutscene elsewhere in the world.
struct NaviStudioControl {
    /* 0x00 */ u8 unk_0x00[0x58];
    /* 0x58 */ f64 secondsPerFrame;
    /* 0x60 */ u8 unk_0x60[0x14];
    /* 0x74 */ u8 transformOnSet; // values given to the objects go through setMtx
    /* 0x75 */ u8 transformOnGet; // values read from the objects go through getMtx
    /* 0x78 */ f32 origin[3];
    /* 0x84 */ u8 unk_0x84[0x14];
    /* 0x98 */ f32 setMtx[3][4]; // cutscene to world
    /* 0xC8 */ f32 getMtx[3][4]; // world to cutscene
};

// JStudio::TObject
struct NaviStudioObject {
    /* 0x00 */ u8 unk_0x00[0x14];
    /* 0x14 */ NaviStudioControl* control;
    /* 0x18 */ u8 unk_0x18[0x1C];
    /* 0x34 */ NaviStudioAdaptor* adaptor;
};

#endif
