#ifndef NAVI_JSYSTEM_FUNCTIONVALUE_H
#define NAVI_JSYSTEM_FUNCTIONVALUE_H

#include "types.h"

// JStudio's function values: curves the cutscene player evaluates at a time.

// How the time is changed before the curve is evaluated.
enum NaviFunctionValueProgress {
    NAVI_FV_PROGRESS_NORMAL,
    NAVI_FV_PROGRESS_NEGATE,         // mirrored around 0
    NAVI_FV_PROGRESS_MIRROR_BEGIN,   // mirrored around the start of the range
    NAVI_FV_PROGRESS_MIRROR_END,     // mirrored around the end of the range
    NAVI_FV_PROGRESS_MIRROR_AVERAGE  // mirrored around the middle of the range
};

// How the values between two keys are found.
enum NaviFunctionValueInterpolate {
    NAVI_FV_INTERPOLATE_NONE,
    NAVI_FV_INTERPOLATE_LINEAR,
    NAVI_FV_INTERPOLATE_PLATEAU, // eased, flat at each key
    NAVI_FV_INTERPOLATE_BSPLINE
};

// Start of every function value that covers a range of time.
// The time used is progressOrigin + progressScale * (time - progressOrigin).
struct NaviFunctionValueRange {
    /* 0x00 */ void* vtable;
    /* 0x08 */ f64 begin;
    /* 0x10 */ f64 end;
    /* 0x18 */ f64 difference; // end - begin
    /* 0x20 */ s8 progress; // NaviFunctionValueProgress
    /* 0x21 */ s8 adjust; // what the time is relative to
    /* 0x28 */ f64 progressOrigin;
    /* 0x30 */ f64 progressScale;
    /* 0x38 */ s32 beginOutside; // what to do with a time before the range
    /* 0x3C */ s32 endOutside; // what to do with a time after the range
};

struct NaviFunctionValueList;
struct NaviFunctionValueListParameter;

// Where a time falls in a NaviFunctionValueList.
struct NaviFunctionValueListPosition {
    /* 0x00 */ f64 position; // in keys, with the fraction
    /* 0x08 */ f64 floorPosition;
    /* 0x10 */ u32 index; // floorPosition as an integer
};

typedef f64 (*NaviFunctionValueListUpdate)(NaviFunctionValueList*, NaviFunctionValueListPosition*);
typedef f64 (*NaviFunctionValueListParameterUpdate)(NaviFunctionValueListParameter*, f64);

// JStudio::TFunctionValue_list: values at a fixed interval.
struct NaviFunctionValueList {
    /* 0x00 */ NaviFunctionValueRange range;
    /* 0x40 */ s32 interpolate; // NaviFunctionValueInterpolate
    /* 0x44 */ f32* values;
    /* 0x48 */ u32 valueNum;
    /* 0x50 */ f64 interval; // time between two values
    /* 0x58 */ NaviFunctionValueListUpdate update;
};

// A key of a NaviFunctionValueListParameter.
struct NaviFunctionValueKey {
    /* 0x0 */ f32 time;
    /* 0x4 */ f32 value;
};

// JStudio::TFunctionValue_list_parameter: keys with their own times.
struct NaviFunctionValueListParameter {
    /* 0x00 */ NaviFunctionValueRange range;
    /* 0x40 */ s32 interpolate; // NaviFunctionValueInterpolate
    /* 0x44 */ NaviFunctionValueKey* keys;
    /* 0x48 */ u32 keyNum;
    /* 0x4C */ NaviFunctionValueKey* keysBegin;
    /* 0x50 */ NaviFunctionValueKey* keysEnd;
    /* 0x54 */ NaviFunctionValueKey* nextKey; // first key after the time evaluated
    /* 0x58 */ NaviFunctionValueListParameterUpdate update;
};

// A key of a NaviFunctionValueHermite, as an iterator over its floats.
struct NaviFunctionValueHermiteKey {
    /* 0x0 */ f32* key; // time, value, then one or two slopes
    /* 0x4 */ u32 stride; // floats per key
};

// JStudio::TFunctionValue_hermite: keys with their own times and slopes.
struct NaviFunctionValueHermite {
    /* 0x00 */ NaviFunctionValueRange range;
    /* 0x40 */ f32* keys;
    /* 0x44 */ u32 keyNum;
    /* 0x48 */ u32 stride; // floats per key
    /* 0x4C */ NaviFunctionValueHermiteKey keysBegin;
    /* 0x54 */ NaviFunctionValueHermiteKey keysEnd;
    /* 0x5C */ NaviFunctionValueHermiteKey nextKey; // first key after the time evaluated
};

#endif
