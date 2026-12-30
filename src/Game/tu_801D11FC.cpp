#include "types.h"
#define GAME_ACTOR_USE_SDK_VEC
#include "Game/Actor.h"
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JMath/JMath.h"
#include "Game/SinitPoolChain.h"

#include "Game/PlayerFollower.h"

extern const f32 lbl_8053F018;
extern const f32 lbl_8053F01C;
extern const f64 lbl_8053F020;
extern const f32 sFollowerZero;
extern void* lbl_804A46F4[];
extern "C" void fn_801D0F40(void* p);
extern "C" void __construct_array(void* ptr, void* ctor, void* dtor, u32 size, u32 n);
extern "C" void __ct__Q29JGeometry8TVec2_f_Fv();
extern "C" u8 Actor_IsPlayerInRoom(void* a, s32 x);
extern "C" u8 Actor_NeedsGbaToTvPos(void* a, s32 x);
extern "C" u8 ItemBase_IsPathBlocked(void* this_, void* a, void* b, s32 c);
extern "C" void Area_TvToGbaPos(const JGeometry::TVec3<f32>* src, JGeometry::TVec3<f32>* dst);
extern "C" void fn_8022E114(int index, JGeometry::TVec3<f32>* a0);
extern const f32 sFollowerReachEpsilon;
extern const f32 sFollowerPointSpacingSq;
extern "C" u8 Actor_CanTargetPlayer(void* this_);
extern "C" u16 Map_GetTerrainAtPosition(JGeometry::TVec3<f32>* a, s32 room);
extern "C" const JGeometry::TVec3<f32>* fn_8023E578(s32 idx);
extern "C" const JGeometry::TVec3<f32>* GetPlayerPosition(s32 idx);
typedef u8 (*VirtFn)(void*, s32, void*);

static inline s16 dirToAngle(const JGeometry::TVec2<f32>& v) {
    f32 radian = JMath::atanTable_.atan2_(v.x, v.y);
    return (s16)(radian * lbl_8053F018);
}

// Distance between two angles, in degrees.
static inline f32 angleDistance(s16 a, s16 b) {
    s16 diff = a - b;
    f32 distance = __fabsf((f32)diff);
    return lbl_8053F01C * distance;
}


#pragma opt_propagation off
extern "C" void fn_801D11FC(u8* this_)
{
    s32 minus;
    s16 plus;
    s16 target = dirToAngle(*(JGeometry::TVec2<f32>*)(this_ + 0x264));
    s16 cur = *(s16*)(this_ + 0x33c);
    plus = cur + 0x5b0;
    f32 plusDist = __fabsf((f32)(s16)(target - plus));
    f32 minusDist = __fabsf((f32)(s16)(target - (minus = (s16)(cur - 0x5b0))));
    if (0.000030517578125f * plusDist < 0.000030517578125f * minusDist) {
        *(s16*)(this_ + 0x33c) = plus;
    } else {
        *(s16*)(this_ + 0x33c) = minus;
    }
}
#pragma opt_propagation reset
extern "C" s32 PlayerFollower_UpdatePath(PlayerFollower* self) {
    // Aim directly at the player when possible, otherwise follow the oldest waypoint.
    PlayerFollower* follower = self;
    s32 tracking = 0;
    u8 trailBlocked;
    s32 index;
    u8 needsPoint;

    JGeometry::TVec3<f32> playerPos;
    JGeometry::TVec3<f32> probe;
    JGeometry::TVec3<f32> convertedPos;
    JGeometry::TVec3<f32> rawPos;

    if (follower->mPlayerIndex >= 0 && ((u8 (*)(void*, s32))Actor_CanTargetPlayer)(follower, follower->mPlayerIndex)) {
        index = follower->mPlayerIndex;
        fn_8022E114(index, &rawPos);
        if (Actor_NeedsGbaToTvPos(follower, index)) {
            Area_TvToGbaPos(&rawPos, &convertedPos);
            playerPos.x = convertedPos.x;
            playerPos.y = convertedPos.y;
            playerPos.z = convertedPos.z;
        } else {
            playerPos.x = rawPos.x;
            playerPos.y = rawPos.y;
            playerPos.z = rawPos.z;
        }
        probe.x = playerPos.x;
        probe.y = playerPos.y;
        probe.z = sFollowerZero;
        if ((u8)((Actor*)follower)->v17(follower->mRoom, (f32*)&probe)) {
            s32 terrain = Map_GetTerrainAtPosition(&playerPos, follower->mRoom);
            if (terrain >= 0x2c || terrain < 0x27) {
                follower->mPointCount = 0;
                return 0;
            }
        }
        tracking = 1;
        if (!ItemBase_IsPathBlocked(follower, &follower->mPos, &playerPos, follower->mRoom)) {
            follower->mPointCount = 0;
            ((JGeometry::TVec3<f32>*)&follower->mTargetX)->set(playerPos.x, playerPos.y, sFollowerZero);
        } else {
            if (follower->mPointCount >= 1) {
                f32 dy;
                f32 dx;
                dx = follower->mTargetX - follower->mPos.x;
                dy = follower->mTargetY - follower->mPos.y;
                f32 reach = sFollowerReachEpsilon + follower->mReachDistance;
                f32 dx2 = dx * dx;
                f32 dy2 = dy * dy;
                if (dx2 + dy2 <= reach * reach) {
                    follower->popPoint();
                }
            }
            needsPoint = 0;
            trailBlocked = 0;
            if (follower->mPointCount == 0) {
                trailBlocked = 1;
            } else {
                JGeometry::TVec2<f32> lastPoint;
                s32 pointIndex = follower->pointIndex(follower->mPointCount - 1);
                lastPoint.x = follower->mPoints[pointIndex].x;
                lastPoint.y = follower->mPoints[pointIndex].y;
                if (ItemBase_IsPathBlocked(follower, &lastPoint, &playerPos, follower->mRoom)) {
                    trailBlocked = 1;
                } else {
                    f32 gapX = playerPos.x - lastPoint.x;
                    f32 gapY = playerPos.y - lastPoint.y;
                    if (gapX * gapX + gapY * gapY >= sFollowerPointSpacingSq) {
                        needsPoint = 1;
                        if (follower->mPointCount >= 2) {
                            JGeometry::TVec2<f32> previousPoint;
                            s32 pointIndex = follower->pointIndex(follower->mPointCount - 2);
                            previousPoint.x = follower->mPoints[pointIndex].x;
                            previousPoint.y = follower->mPoints[pointIndex].y;
                            if (!ItemBase_IsPathBlocked(follower, &previousPoint, &playerPos, follower->mRoom)) {
                                if (follower->mPointCount > 0) {
                                    follower->mPointCount--;
                                }
                            }
                        }
                    }
                }
            }
            if (needsPoint || trailBlocked) {
                index = follower->mPointCount;
                if (index >= FOLLOWER_MAX_POINTS) {
                    follower->mPointCount = 0;
                    return 0;
                }
                if (trailBlocked && follower->unk_0x24c > 2) {
                    f32 y = playerPos.y - (GetPlayerPosition(follower->mPlayerIndex)->y - fn_8023E578(follower->mPlayerIndex)->y);
                    f32 x = playerPos.x - (GetPlayerPosition(follower->mPlayerIndex)->x - fn_8023E578(follower->mPlayerIndex)->x);
                    follower->pushPoint(JGeometry::TVec2<f32>(x, y));
                } else {
                    if (index < FOLLOWER_MAX_POINTS) {
                        PlayerFollower* slot = (PlayerFollower*)((u8*)follower + index * 8);
                        slot->mPoints[0].x = playerPos.x;
                        slot->mPoints[0].y = playerPos.y;
                        follower->mPointCount++;
                    }
                }
            }
            ((JGeometry::TVec3<f32>*)&follower->mTargetX)->set(follower->mPoints[follower->pointIndex(0)].x, follower->mPoints[follower->pointIndex(0)].y, sFollowerZero);
        }
    }
    if (!(u8)tracking) {
        follower->mPointCount = 0;
    }
    return tracking;
}

extern "C" s32 fn_801D183C(u8* this_, f32 radius) {
    s32 result = 0;
    JGeometry::TVec3<f32> v;
    JGeometry::TVec3<f32> tmp;
    JGeometry::TVec3<f32> pos;
    s32 idx;

    idx = *(s32*)(this_ + 0x338);
    if (idx >= 0 && idx < 4 && Actor_IsPlayerInRoom(this_, idx)) {
        idx = *(s32*)(this_ + 0x338);
        fn_8022E114(idx, &pos);
        if (Actor_NeedsGbaToTvPos(this_, idx)) {
            Area_TvToGbaPos(&pos, &tmp);
            v.x = tmp.x;
            v.y = tmp.y;
            v.z = tmp.z;
        } else {
            v.x = pos.x;
            v.y = pos.y;
            v.z = pos.z;
        }
        if (sFollowerZero == radius ||
            (v.x - *(f32*)(this_ + 0xc)) * (v.x - *(f32*)(this_ + 0xc)) + (v.y - *(f32*)(this_ + 0x10)) * (v.y - *(f32*)(this_ + 0x10)) <= radius * radius) {
            if (!ItemBase_IsPathBlocked(this_, this_ + 0xc, &v, *(s32*)(this_ + 4))) {
                result = 1;
            }
        }
    }
    return result;
}

extern "C" PlayerFollower* fn_801D1974(PlayerFollower* p)
{
    fn_801D0F40(p);
    p->vtbl = lbl_804A46F4;
    p->mPointCount = 0;
    __construct_array(p->mPoints, (void*)__ct__Q29JGeometry8TVec2_f_Fv, 0, 8, 0x10);
    p->mTargetX = sFollowerZero;
    p->mTargetY = sFollowerZero;
    p->mTargetZ = sFollowerZero;
    p->mPlayerIndex = -1;
    p->mHeading = 0;
    return p;
}

