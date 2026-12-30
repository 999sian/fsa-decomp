#ifndef GAME_PLAYERFOLLOWER_H
#define GAME_PLAYERFOLLOWER_H

#include "types.h"
#include "JSystem/JGeometry/Vec.h"

enum { FOLLOWER_MAX_POINTS = 16 };

struct PointTrail {
    s32 count;
    JGeometry::TVec2<f32> pts[FOLLOWER_MAX_POINTS];

    JGeometry::TVec2<f32>& get(s32 i) {
        if (count <= i) {
            i = 0;
        }
        return pts[i];
    }
    void removeFront() {
        if (count >= 1) {
            s32 n = count - 1;
            for (s32 i = 0; i < n; i++) {
                s32 j = i + 1;
                pts[i].x = pts[j].x;
                pts[i].y = pts[j].y;
            }
            count = n;
        }
    }
    void add(const JGeometry::TVec2<f32>& p) {
        if (count < FOLLOWER_MAX_POINTS) {
            pts[count].x = p.x;
            pts[count].y = p.y;
            count++;
        }
    }
};

struct PlayerFollower {
    void* vtbl;
    s32 mRoom;
    u8 pad08[4];
    JGeometry::TVec3<f32> mPos;
    u8 pad18[0x24c - 0x18];
    s32 unk_0x24c;
    u8 pad250[8];
    f32 mReachDistance;
    u8 pad25c[0x2a8 - 0x25c];
    s32 mPointCount;
    JGeometry::TVec2<f32> mPoints[FOLLOWER_MAX_POINTS];
    f32 mTargetX;
    f32 mTargetY;
    f32 mTargetZ;
    s32 mPlayerIndex;
    s16 mHeading;

    PointTrail& trail() { return *(PointTrail*)&mPointCount; }
    JGeometry::TVec2<f32>& pointAt(s32 i) { return mPoints[i]; }
    s32 pointIndex(s32 i) {
        if (mPointCount <= i) i = 0;
        return i;
    }
    JGeometry::TVec2<f32>& point(s32 i) {
        return mPoints[pointIndex(i)];
    }
    void popPoint() {
        if (mPointCount >= 1) {
            s32 n = mPointCount - 1;
            for (s32 i = 0; i < n; i++) {
                JGeometry::TVec2<f32>& dst = ((PointTrail*)((u8*)&mPointCount + i * 8))->pts[0];
                const PointTrail* from = (const PointTrail*)((u8*)&trail() + 8 * (1 + i));
                const JGeometry::TVec2<f32>& src = from->pts[0];
                dst.x = src.x;
                dst.y = src.y;
            }
            mPointCount = n;
        }
    }
    void pushPoint(f32 x, f32 y) {
        if (mPointCount < FOLLOWER_MAX_POINTS) {
            PlayerFollower* dst = (PlayerFollower*)((u8*)this + mPointCount * 8);
            dst->mPoints[0].x = x;
            dst->mPoints[0].y = y;
            mPointCount++;
        }
    }
    void pushPoint(const JGeometry::TVec2<f32>& p) {
        if (mPointCount < FOLLOWER_MAX_POINTS) {
            PlayerFollower* dst = (PlayerFollower*)((u8*)this + mPointCount * 8);
            dst->mPoints[0].x = p.x;
            dst->mPoints[0].y = p.y;
            mPointCount++;
        }
    }
};

#endif
