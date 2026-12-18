#ifndef _JSYSTEM_J3D_J3DANMBASE_H
#define _JSYSTEM_J3D_J3DANMBASE_H

#include <dolphin/gx.h>
#include "types.h"

#include "JSystem/J3D/J3DFileBlock.h"


struct J3DAnmKeyTableBase;

template <typename T>
f32 J3DGetKeyFrameInterpolation(f32, J3DAnmKeyTableBase *, T *);

/**
 * @fabricated
 */
enum J3DAnmKind
{
    J3DAnmKind_Cluster = 3,
    J3DAnmKind_ClusterFull = 12,
    J3DAnmKind_ClusterKey = 13,
    J3DAnmKind_Color = 1,
    J3DAnmKind_ColorFull = 10,
    J3DAnmKind_ColorKey = 11,
    J3DAnmKind_TevRegKey = 5,
    J3DAnmKind_TextureSRTKey = 4,
    J3DAnmKind_TexPattern = 2,
    J3DAnmKind_Transform = 0,
    J3DAnmKind_TransformFull = 9,
    J3DAnmKind_TransformKey = 8,
    J3DAnmKind_VisibilityFull = 6,
    J3DAnmKind_VtxColor = 7,
    J3DAnmKind_VtxColorFull = 14,
    J3DAnmKind_VtxColorKey = 15,
    J3DAnmKind_TransformFullWithLerp = 16
};

#pragma enumalwaysint off
// Intended size: byte
enum J3DAnmAttr
{
    J3DAA_UNKNOWN_0,
    J3DAA_UNKNOWN_1,
    J3DAA_UNKNOWN_2,
    J3DAA_UNKNOWN_3,
    J3DAA_UNKNOWN_4,
};
#pragma enumalwaysint reset

struct J3DAnmBase
{
    inline J3DAnmBase()
        : mAttribute(0), _05(0), mMaxFrame(0), mCurrentFrame(0.0f)
    {
    }

    inline J3DAnmBase(s16 frameMax)
        : mAttribute(0), _05(0), mMaxFrame(frameMax), mCurrentFrame(0.0f)
    {
    }

    virtual ~J3DAnmBase() {}                // _08 (weak)
    virtual J3DAnmKind getKind() const = 0; // _0C

    u8 getAttribute() const { return mAttribute; }
    s16 getFrameMax() const { return mMaxFrame; }
    f32 getFrame() const { return mCurrentFrame; }
    void setFrame(f32 frame) { mCurrentFrame = frame; }

    // _00 = VTBL
    u8 mAttribute;     // _04
    u8 _05;            // _05
    s16 mMaxFrame;     // _06
    f32 mCurrentFrame; // _08
};

/**
 * @fabricated
 */
struct J3DAnmFullData : public J3DFileBlockBase {
    u8 mAttribute;        // _08
    u8 mRotationScale;    // _09
    s16 mTotalFrameCount; // _0A
    u16 mExtraInfo1;      // _0C
    u16 mExtraInfo2;      // _0E
};

enum J3DAnmKeyCount {
    J3DAnmKeyCount_Default = 0,
    J3DAnmKeyCount_Constant = 1,
};

// Where one animated value's keyframes are in the animation's value array.
struct J3DAnmKeyTableBase
{
    u16 mMaxFrame; // _00, number of keys (not frames): 0 = not animated, 1 = constant, just the value is stored
    u16 mOffset;   // _02, index of the first key in the value array
    u16 mType;     // _04, 0 = keys are {frame, value, slope}, else {frame, value, slope in, slope out}
};

#endif
