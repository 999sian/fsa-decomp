#ifndef GAME_BIRD_GROUP_PATH_H
#define GAME_BIRD_GROUP_PATH_H

#include "types.h"
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JMath/JMath.h"

enum GroupPathState {
    GROUP_PATH_ENTER = 0,       /* straight to the far circle */
    GROUP_PATH_FAR_TURN = 1,    /* half a turn around it */
    GROUP_PATH_RETURN = 2,      /* straight back to the near circle */
    GROUP_PATH_NEAR_TURN = 3,   /* half a turn around it */
    GROUP_PATH_LEAVE = 4        /* straight on, out of the view */
};

enum GroupPathDirection {
    GROUP_PATH_FROM_LEFT = 0,
    GROUP_PATH_FROM_RIGHT = 1
};

// The path at +0x34c of BRMN, which leads a group of birds (FOBR) across the view: straight to the edge of a
// circle, half a turn, back, half a turn, out.
struct GroupPath {
    /* 0x00 */ s32 mState;                    // GroupPathState
    /* 0x04 */ JGeometry::TVec2<f32> mPos;
    /* 0x0c */ s32 mDirection;                // GroupPathDirection
    /* 0x10 */ s16 mAngle;
    /* 0x12 */ s16 mAngleStep;
    /* 0x14 */ JGeometry::TVec2<f32> mLeft;   // centre of the left circle
    /* 0x1c */ JGeometry::TVec2<f32> mRight;  // centre of the right circle

    // Moves straight; true once the centre of the circle on that side is reached.
    bool slide(bool toRight) {
        bool done = false;
        f32 step = toRight ? 1.2f : -1.2f; // unused, but it keeps toRight a value of its own
        if (toRight) {
            mPos.x += 1.2f;
            if (mPos.x >= mRight.x) {
                mPos.x = mRight.x;
                done = true;
            }
        } else {
            mPos.x -= 1.2f;
            if (mPos.x <= mLeft.x) {
                mPos.x = mLeft.x;
                done = true;
            }
        }
        return done;
    }

    // Turns around the circle on that side; true after half a turn.
    bool turn(bool onRight) {
        mAngle += mAngleStep;
        bool done = false;
        if (onRight) {
            if (mAngle <= 0) {
                if (mAngleStep > 0) {
                    mAngle = -0x8000;
                } else {
                    mAngle = 0;
                }
                done = true;
            }
        } else {
            if (mAngle >= 0) {
                if (mAngleStep > 0) {
                    mAngle = 0;
                } else {
                    mAngle = -0x8000;
                }
                done = true;
            }
        }
        JGeometry::TVec2<f32> offset;
        offset.set(JMASinShort(mAngle), JMACosShort(mAngle));
        offset.scale(125.0f);
        if (onRight) {
            mPos = mRight;
        } else {
            mPos = mLeft;
        }
        mPos.add(offset);
        return done;
    }
};

#endif
