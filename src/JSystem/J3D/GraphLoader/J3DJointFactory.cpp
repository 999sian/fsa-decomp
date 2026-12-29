#include "JSystem/J3D/J3DJointFactory.h"
#include "JSystem/J3D/J3DJoint.h"
#include "JSystem/JSupport.h"

/**
 * @note Address: 0x80071B20
 * @note Size: 0x58
 */
J3DJointFactory::J3DJointFactory(const J3DJointBlock& block)
{
	mInitData = JSUConvertOffsetToPtr<J3DJointInitData>(&block, block.mJointInitData);
	mIndexMap = JSUConvertOffsetToPtr<u16>(&block, block.mRemapTableOffset);
}

/**
 * @brief Allocates joint number jointIndex and fills it from the model file's joint data.
 *
 * mIndexMap translates the joint number to its entry in mInitData. An mIgnoreParentScaling of 0xFF in the
 * file means "not set" and is stored as 0.
 */
J3DJoint* J3DJointFactory::create(int jointIndex)
{
	J3DJoint* joint             = new J3DJoint;
	joint->mJointIdx            = jointIndex;
	joint->mKind                = mInitData[mIndexMap[jointIndex]].mKind;
	joint->mIgnoreParentScaling = mInitData[mIndexMap[jointIndex]].mIgnoreParentScaling;
	joint->mTransformInfo       = mInitData[mIndexMap[jointIndex]].mTransformInfo;
	joint->mRadius              = mInitData[mIndexMap[jointIndex]].mRadius;
	joint->mMin                 = mInitData[mIndexMap[jointIndex]].mMin;
	joint->mMax                 = mInitData[mIndexMap[jointIndex]].mMax;
	joint->mMtxCalc             = nullptr;
	if (joint->mIgnoreParentScaling == 0xFF) {
		joint->mIgnoreParentScaling = 0;
	}
	return joint;
}
