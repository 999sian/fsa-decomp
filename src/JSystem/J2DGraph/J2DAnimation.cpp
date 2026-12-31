#include "JSystem/J2D/J2DAnimation.h"
#include "JSystem/J2D/J2DPane.h"
#include "JSystem/J2D/J2DScreen.h"
#include "JSystem/J3D/J3DAnmTransform.h"
#include "JSystem/J3D/J3DAnmVisibilityFull.h"
#include "JSystem/J3D/J3DTypes.h"
#include "JSystem/JUtility/JUTResource.h"
#include "JSystem/J3D/J3DAnmTexPattern.h"
#include "JSystem/J3D/J3DAnmTevRegKey.h"
#include "types.h"

template <class T>
static f32 J2DGetKeyFrameInterpolation(f32, J3DAnmKeyTableBase *, T *);

void J2DAnmTransformFull::getTransform(u16 p1, J3DTransformInfo *transformInfo) const
{
    u16 idx = (p1 * 3);
    J3DAnmTransformFullTable *xPart = &mTable[idx];
    J3DAnmTransformFullTable *yPart = &mTable[idx + 1];
    J3DAnmTransformFullTable *zPart = &mTable[idx + 2];
    u16 xMaxFrame = xPart->mScaleMaxFrame;
    if (getFrame() < 0)
    {
        transformInfo->mScale.x = mScaleVals[xPart->mScaleOffset];
    }
    else if (getFrame() >= xMaxFrame)
    {
        transformInfo->mScale.x = mScaleVals[(xPart->mScaleOffset + (xMaxFrame - 1))];
    }
    else
    {
        transformInfo->mScale.x = mScaleVals[(xPart->mScaleOffset + (int)getFrame())];
    }
    u16 yMaxFrame = yPart->mScaleMaxFrame;
    if (getFrame() < 0)
    {
        transformInfo->mScale.y = mScaleVals[yPart->mScaleOffset];
    }
    else if (getFrame() >= yMaxFrame)
    {
        transformInfo->mScale.y = mScaleVals[(yPart->mScaleOffset + (yMaxFrame - 1))];
    }
    else
    {
        transformInfo->mScale.y = mScaleVals[(yPart->mScaleOffset + (int)getFrame())];
    }
    u16 zMaxFrame = zPart->mScaleMaxFrame;
    if (getFrame() < 0)
    {
        transformInfo->mScale.z = mScaleVals[zPart->mScaleOffset];
    }
    else if (getFrame() >= zMaxFrame)
    {
        transformInfo->mScale.z = mScaleVals[(zPart->mScaleOffset + (zMaxFrame - 1))];
    }
    else
    {
        transformInfo->mScale.z = mScaleVals[(zPart->mScaleOffset + (int)getFrame())];
    }
    xMaxFrame = xPart->mRotationMaxFrame;
    if (getFrame() < 0)
    {
        transformInfo->mRotation.x = mRotationVals[xPart->mRotationOffset];
    }
    else if (getFrame() >= xMaxFrame)
    {
        transformInfo->mRotation.x = mRotationVals[(xPart->mRotationOffset + (xMaxFrame - 1))];
    }
    else
    {
        transformInfo->mRotation.x = mRotationVals[(xPart->mRotationOffset + (int)getFrame())];
    }
    yMaxFrame = yPart->mRotationMaxFrame;
    if (getFrame() < 0)
    {
        transformInfo->mRotation.y = mRotationVals[yPart->mRotationOffset];
    }
    else if (getFrame() >= yMaxFrame)
    {
        transformInfo->mRotation.y = mRotationVals[(yPart->mRotationOffset + (yMaxFrame - 1))];
    }
    else
    {
        transformInfo->mRotation.y = mRotationVals[(yPart->mRotationOffset + (int)getFrame())];
    }
    zMaxFrame = zPart->mRotationMaxFrame;
    if (getFrame() < 0)
    {
        transformInfo->mRotation.z = mRotationVals[zPart->mRotationOffset];
    }
    else if (getFrame() >= zMaxFrame)
    {
        transformInfo->mRotation.z = mRotationVals[(zPart->mRotationOffset + (zMaxFrame - 1))];
    }
    else
    {
        transformInfo->mRotation.z = mRotationVals[(zPart->mRotationOffset + (int)getFrame())];
    }
    xMaxFrame = xPart->mTranslationMaxFrame;
    if (getFrame() < 0)
    {
        transformInfo->mTranslation.x = mTranslationVals[xPart->mTranslationOffset];
    }
    else if (getFrame() >= xMaxFrame)
    {
        transformInfo->mTranslation.x = mTranslationVals[(xPart->mTranslationOffset + (xMaxFrame - 1))];
    }
    else
    {
        transformInfo->mTranslation.x = mTranslationVals[(xPart->mTranslationOffset + (int)getFrame())];
    }
    yMaxFrame = yPart->mTranslationMaxFrame;
    if (getFrame() < 0)
    {
        transformInfo->mTranslation.y = mTranslationVals[yPart->mTranslationOffset];
    }
    else if (getFrame() >= yMaxFrame)
    {
        transformInfo->mTranslation.y = mTranslationVals[(yPart->mTranslationOffset + (yMaxFrame - 1))];
    }
    else
    {
        transformInfo->mTranslation.y = mTranslationVals[(yPart->mTranslationOffset + (int)getFrame())];
    }
    zMaxFrame = zPart->mTranslationMaxFrame;
    if (getFrame() < 0)
    {
        transformInfo->mTranslation.z = mTranslationVals[zPart->mTranslationOffset];
    }
    else if (getFrame() >= zMaxFrame)
    {
        transformInfo->mTranslation.z = mTranslationVals[(zPart->mTranslationOffset + (zMaxFrame - 1))];
    }
    else
    {
        transformInfo->mTranslation.z = mTranslationVals[(zPart->mTranslationOffset + (int)getFrame())];
    }
}

void J2DAnmTransformKey::calcTransform(f32 p1, u16 p2, J3DTransformInfo *transformInfo) const
{
    u16 idx = p2 * 3;
    J3DAnmTransformKeyTable *xInf = &mInfoTable[idx];
    J3DAnmTransformKeyTable *yInf = &mInfoTable[idx + 1];
    J3DAnmTransformKeyTable *zInf = &mInfoTable[idx + 2];

    switch (xInf->mScaleInfo.mMaxFrame)
    {
    case 0:
        transformInfo->mScale.x = 1;
        break;
    case 1:
        transformInfo->mScale.x = mScaleVals[xInf->mScaleInfo.mOffset];
        break;
    default:
        transformInfo->mScale.x = J2DGetKeyFrameInterpolation<f32>(p1, &xInf->mScaleInfo, &mScaleVals[xInf->mScaleInfo.mOffset]);
    }

    switch (yInf->mScaleInfo.mMaxFrame)
    {
    case 0:
        transformInfo->mScale.y = 1;
        break;
    case 1:
        transformInfo->mScale.y = mScaleVals[yInf->mScaleInfo.mOffset];
        break;
    default:
        transformInfo->mScale.y = J2DGetKeyFrameInterpolation<f32>(p1, &yInf->mScaleInfo, &mScaleVals[yInf->mScaleInfo.mOffset]);
    }

    switch (zInf->mScaleInfo.mMaxFrame)
    {
    case 0:
        transformInfo->mScale.z = 1;
        break;
    case 1:
        transformInfo->mScale.z = mScaleVals[zInf->mScaleInfo.mOffset];
        break;
    default:
        transformInfo->mScale.z = J2DGetKeyFrameInterpolation<f32>(p1, &zInf->mScaleInfo, &mScaleVals[zInf->mScaleInfo.mOffset]);
    }

    switch (xInf->mRotationInfo.mMaxFrame)
    {
    case 0:
        transformInfo->mRotation.x = 0;
        break;
    case 1:
        transformInfo->mRotation.x = mRotationVals[xInf->mRotationInfo.mOffset] << mRotationScale;
        break;
    default:
        transformInfo->mRotation.x = static_cast<s32>(J2DGetKeyFrameInterpolation<s16>(p1, &xInf->mRotationInfo, &mRotationVals[xInf->mRotationInfo.mOffset]))
                                     << mRotationScale;
    }

    switch (yInf->mRotationInfo.mMaxFrame)
    {
    case 0:
        transformInfo->mRotation.y = 0;
        break;
    case 1:
        transformInfo->mRotation.y = mRotationVals[yInf->mRotationInfo.mOffset] << mRotationScale;
        break;
    default:
        transformInfo->mRotation.y = static_cast<s32>(J2DGetKeyFrameInterpolation<s16>(p1, &yInf->mRotationInfo, &mRotationVals[yInf->mRotationInfo.mOffset]))
                                     << mRotationScale;
    }

    switch (zInf->mRotationInfo.mMaxFrame)
    {
    case 0:
        transformInfo->mRotation.z = 0;
        break;
    case 1:
        transformInfo->mRotation.z = mRotationVals[zInf->mRotationInfo.mOffset] << mRotationScale;
        break;
    default:
        transformInfo->mRotation.z = static_cast<s32>(J2DGetKeyFrameInterpolation<s16>(p1, &zInf->mRotationInfo, &mRotationVals[zInf->mRotationInfo.mOffset]))
                                     << mRotationScale;
    }

    switch (xInf->mTranslationInfo.mMaxFrame)
    {
    case 0:
        transformInfo->mTranslation.x = 0;
        break;
    case 1:
        transformInfo->mTranslation.x = mTranslationVals[xInf->mTranslationInfo.mOffset];
        break;
    default:
        transformInfo->mTranslation.x = J2DGetKeyFrameInterpolation<f32>(p1, &xInf->mTranslationInfo, &mTranslationVals[xInf->mTranslationInfo.mOffset]);
    }

    switch (yInf->mTranslationInfo.mMaxFrame)
    {
    case 0:
        transformInfo->mTranslation.y = 0;
        break;
    case 1:
        transformInfo->mTranslation.y = mTranslationVals[yInf->mTranslationInfo.mOffset];
        break;
    default:
        transformInfo->mTranslation.y = J2DGetKeyFrameInterpolation<f32>(p1, &yInf->mTranslationInfo, &mTranslationVals[yInf->mTranslationInfo.mOffset]);
    }

    switch (zInf->mTranslationInfo.mMaxFrame)
    {
    case 0:
        transformInfo->mTranslation.z = 0;
        break;
    case 1:
        transformInfo->mTranslation.z = mTranslationVals[zInf->mTranslationInfo.mOffset];
        break;
    default:
        transformInfo->mTranslation.z = J2DGetKeyFrameInterpolation<f32>(p1, &zInf->mTranslationInfo, &mTranslationVals[zInf->mTranslationInfo.mOffset]);
    }
}

void J2DAnmColor::searchUpdateMaterialID(J2DScreen *screen)
{
    if (screen != nullptr && screen->mNameTab != nullptr)
    {
        for (u16 i = 0; i < getUpdateMaterialNum(); i++)
        {
            int index = screen->mNameTab->getIndex(mNameTab.getName(i));
            if (index != -1)
            {
                mUpdateMaterialID[i] = index;
            }
            else
            {
                mUpdateMaterialID[i] = 0xFFFF;
            }
        }
    }
}

// Sample each RGBA channel at the current frame, clamping to its own frame range.
void J2DAnmColorFull::getColor(u16 tableIndex, GXColor *color) const
{
    typedef J3DAnmColorFullTable Table;
    Table *table = &mTables[tableIndex];

    u16 frameCount = table->mData[Table::Red][Table::FrameCount];
    if (getFrame() < 0)
    {
        color->r = mRedVals[table->mData[Table::Red][Table::ValueOffset]];
    }
    else if (getFrame() >= frameCount)
    {
        color->r = mRedVals[table->mData[Table::Red][Table::ValueOffset] + (frameCount - 1)];
    }
    else
    {
        color->r = mRedVals[table->mData[Table::Red][Table::ValueOffset] + (int)getFrame()];
    }

    frameCount = table->mData[Table::Green][Table::FrameCount];
    if (getFrame() < 0)
    {
        color->g = mGreenVals[table->mData[Table::Green][Table::ValueOffset]];
    }
    else if (getFrame() >= frameCount)
    {
        color->g = mGreenVals[table->mData[Table::Green][Table::ValueOffset] + (frameCount - 1)];
    }
    else
    {
        color->g = mGreenVals[table->mData[Table::Green][Table::ValueOffset] + (int)getFrame()];
    }

    frameCount = table->mData[Table::Blue][Table::FrameCount];
    if (getFrame() < 0)
    {
        color->b = mBlueVals[table->mData[Table::Blue][Table::ValueOffset]];
    }
    else if (getFrame() >= frameCount)
    {
        color->b = mBlueVals[table->mData[Table::Blue][Table::ValueOffset] + (frameCount - 1)];
    }
    else
    {
        color->b = mBlueVals[table->mData[Table::Blue][Table::ValueOffset] + (int)getFrame()];
    }

    frameCount = table->mData[Table::Alpha][Table::FrameCount];
    if (getFrame() < 0)
    {
        color->a = mAlphaVals[table->mData[Table::Alpha][Table::ValueOffset]];
    }
    else if (getFrame() >= frameCount)
    {
        color->a = mAlphaVals[table->mData[Table::Alpha][Table::ValueOffset] + (frameCount - 1)];
    }
    else
    {
        color->a = mAlphaVals[table->mData[Table::Alpha][Table::ValueOffset] + (int)getFrame()];
    }
}

/* Evaluates the keyed RGBA color animation of material `index` at the current frame, clamping each channel to 0..255. */
void J2DAnmColorKey::getColor(u16 index, GXColor *color) const
{
    J3DAnmColorKeyTable *table = &mTables[index];
    f32 value;

    switch (table->mColorInfo[0].mMaxFrame)
    {
    case 0:
        color->r = 0;
        break;
    case 1:
        color->r = mRedVals[table->mColorInfo[0].mOffset];
        break;
    default:
        value = J2DGetKeyFrameInterpolation<s16>(getFrame(), &table->mColorInfo[0], &mRedVals[table->mColorInfo[0].mOffset]);
        if (value < 0)
        {
            color->r = 0;
        }
        else if (value > 255)
        {
            color->r = 255;
        }
        else
        {
            OSf32tou8(&value, &color->r);
        }
    }
    switch (table->mColorInfo[1].mMaxFrame)
    {
    case 0:
        color->g = 0;
        break;
    case 1:
        color->g = mGreenVals[table->mColorInfo[1].mOffset];
        break;
    default:
        value = J2DGetKeyFrameInterpolation<s16>(getFrame(), &table->mColorInfo[1], &mGreenVals[table->mColorInfo[1].mOffset]);
        if (value < 0)
        {
            color->g = 0;
        }
        else if (value > 255)
        {
            color->g = 255;
        }
        else
        {
            OSf32tou8(&value, &color->g);
        }
    }
    switch (table->mColorInfo[2].mMaxFrame)
    {
    case 0:
        color->b = 0;
        break;
    case 1:
        color->b = mBlueVals[table->mColorInfo[2].mOffset];
        break;
    default:
        value = J2DGetKeyFrameInterpolation<s16>(getFrame(), &table->mColorInfo[2], &mBlueVals[table->mColorInfo[2].mOffset]);
        if (value < 0)
        {
            color->b = 0;
        }
        else if (value > 255)
        {
            color->b = 255;
        }
        else
        {
            OSf32tou8(&value, &color->b);
        }
    }
    switch (table->mColorInfo[3].mMaxFrame)
    {
    case 0:
        color->a = 0;
        break;
    case 1:
        color->a = mAlphaVals[table->mColorInfo[3].mOffset];
        break;
    default:
        value = J2DGetKeyFrameInterpolation<s16>(getFrame(), &table->mColorInfo[3], &mAlphaVals[table->mColorInfo[3].mOffset]);
        if (value < 0)
        {
            color->a = 0;
        }
        else if (value > 255)
        {
            color->a = 255;
        }
        else
        {
            OSf32tou8(&value, &color->a);
        }
    }
}

// Sample the vertex color, clamping the frame separately for each RGBA channel.
void J2DAnmVtxColorFull::getColor(u8 tableIdx, u16 colorIdx, GXColor *color) const
{
    typedef J3DAnmColorFullTable Table;
    Table *info = &mInfoTables[tableIdx][colorIdx];

    u16 frameCount = info->mData[Table::Red][Table::FrameCount];
    if (getFrame() < 0)
    {
        color->r = mRedVals[info->mData[Table::Red][Table::ValueOffset]];
    }
    else if (getFrame() >= frameCount)
    {
        color->r = mRedVals[info->mData[Table::Red][Table::ValueOffset] + (frameCount - 1)];
    }
    else
    {
        color->r = mRedVals[info->mData[Table::Red][Table::ValueOffset] + (int)getFrame()];
    }

    frameCount = info->mData[Table::Green][Table::FrameCount];
    if (getFrame() < 0)
    {
        color->g = mGreenVals[info->mData[Table::Green][Table::ValueOffset]];
    }
    else if (getFrame() >= frameCount)
    {
        color->g = mGreenVals[info->mData[Table::Green][Table::ValueOffset] + (frameCount - 1)];
    }
    else
    {
        color->g = mGreenVals[info->mData[Table::Green][Table::ValueOffset] + (int)getFrame()];
    }

    frameCount = info->mData[Table::Blue][Table::FrameCount];
    if (getFrame() < 0)
    {
        color->b = mBlueVals[info->mData[Table::Blue][Table::ValueOffset]];
    }
    else if (getFrame() >= frameCount)
    {
        color->b = mBlueVals[info->mData[Table::Blue][Table::ValueOffset] + (frameCount - 1)];
    }
    else
    {
        color->b = mBlueVals[info->mData[Table::Blue][Table::ValueOffset] + (int)getFrame()];
    }

    frameCount = info->mData[Table::Alpha][Table::FrameCount];
    if (getFrame() < 0)
    {
        color->a = mAlphaVals[info->mData[Table::Alpha][Table::ValueOffset]];
    }
    else if (getFrame() >= frameCount)
    {
        color->a = mAlphaVals[info->mData[Table::Alpha][Table::ValueOffset] + (frameCount - 1)];
    }
    else
    {
        color->a = mAlphaVals[info->mData[Table::Alpha][Table::ValueOffset] + (int)getFrame()];
    }
}

// Evaluates the keyframed vertex color (r, g, b, a channels, each clamped to 0..255) at the current frame.
void J2DAnmVtxColorKey::getColor(u8 tableIdx, u16 colorIdx, GXColor *color) const
{
    J3DAnmColorKeyTable *info = &mInfoTables[tableIdx][colorIdx];
    f32 val;
    switch (info->mColorInfo[0].mMaxFrame)
    {
    case 0:
        color->r = 0;
        break;
    case 1:
        color->r = mRedVals[info->mColorInfo[0].mOffset];
        break;
    default:
        val = J2DGetKeyFrameInterpolation<s16>(getFrame(), &info->mColorInfo[0], &mRedVals[info->mColorInfo[0].mOffset]);
        if ((val <= 0))
        {
            color->r = 0;
        }
        else if (val <= 255)
        {
            OSf32tou8(&val, &color->r);
        }
        else
        {
            color->r = 255;
        }
    }
    switch (info->mColorInfo[1].mMaxFrame)
    {
    case 0:
        color->g = 0;
        break;
    case 1:
        color->g = mGreenVals[info->mColorInfo[1].mOffset];
        break;
    default:
        val = J2DGetKeyFrameInterpolation<s16>(getFrame(), &info->mColorInfo[1], &mGreenVals[info->mColorInfo[1].mOffset]);
        if (val <= 0)
        {
            color->g = 0;
        }
        else if (val <= 255)
        {
            OSf32tou8(&val, &color->g);
        }
        else
        {
            color->g = 255;
        }
    }
    switch (info->mColorInfo[2].mMaxFrame)
    {
    case 0:
        color->b = 0;
        break;
    case 1:
        color->b = mBlueVals[info->mColorInfo[2].mOffset];
        break;
    default:
        val = J2DGetKeyFrameInterpolation<s16>(getFrame(), &info->mColorInfo[2], &mBlueVals[info->mColorInfo[2].mOffset]);
        if (val <= 0)
        {
            color->b = 0;
        }
        else if (val <= 255)
        {
            OSf32tou8(&val, &color->b);
        }
        else
        {
            color->b = 255;
        }
    }
    switch (info->mColorInfo[3].mMaxFrame)
    {
    case 0:
        color->a = 0;
        break;
    case 1:
        color->a = mAlphaVals[info->mColorInfo[3].mOffset];
        break;
    default:
        val = J2DGetKeyFrameInterpolation<s16>(getFrame(), &info->mColorInfo[3], &mAlphaVals[info->mColorInfo[3].mOffset]);
        if (val <= 0)
        {
            color->a = 0;
        }
        else if (val <= 255)
        {
            OSf32tou8(&val, &color->a);
        }
        else
        {
            color->a = 255;
        }
    }
}

// Fills texInfo with the texture scale, rotation and translation of animation entry animIdx at the
// given frame. Each entry has three key tables: X and Y give scale and translation, Z the rotation.
// A track without keys gives the default, one key is a constant, more are interpolated.
void J2DAnmTextureSRTKey::calcTransform(f32 frame, u16 animIdx, J3DTextureSRTInfo *texInfo) const
{
    u16 tableIdx = animIdx * 3;
    J3DAnmTransformKeyTable *xTable = &mInfoTable[tableIdx];
    J3DAnmTransformKeyTable *yTable = &mInfoTable[tableIdx + 1];
    J3DAnmTransformKeyTable *zTable = &mInfoTable[tableIdx + 2];
    switch (xTable->mScaleInfo.mMaxFrame)
    {
    case 0:
        texInfo->mScaleX = 1;
        break;
    case 1:
        texInfo->mScaleX = mScaleVals[xTable->mScaleInfo.mOffset];
        break;
    default:
        texInfo->mScaleX = J2DGetKeyFrameInterpolation<f32>(frame, &xTable->mScaleInfo, &mScaleVals[xTable->mScaleInfo.mOffset]);
    }
    switch (yTable->mScaleInfo.mMaxFrame)
    {
    case 0:
        texInfo->mScaleY = 1;
        break;
    case 1:
        texInfo->mScaleY = mScaleVals[yTable->mScaleInfo.mOffset];
        break;
    default:
        texInfo->mScaleY = J2DGetKeyFrameInterpolation<f32>(frame, &yTable->mScaleInfo, &mScaleVals[yTable->mScaleInfo.mOffset]);
    }
    // Rotation keys are stored shifted right by mRotationScale bits.
    switch (zTable->mRotationInfo.mMaxFrame)
    {
    case 0:
        texInfo->mRotation = 0;
        break;
    case 1:
        texInfo->mRotation = mRotationVals[zTable->mRotationInfo.mOffset] << mRotationScale;
        break;
    default:
        texInfo->mRotation = static_cast<s32>(J2DGetKeyFrameInterpolation<s16>(frame, &zTable->mRotationInfo, &mRotationVals[zTable->mRotationInfo.mOffset]))
                             << mRotationScale;
    }
    switch (xTable->mTranslationInfo.mMaxFrame)
    {
    case 0:
        texInfo->mTranslationX = 0;
        break;
    case 1:
        texInfo->mTranslationX = mTranslationVals[xTable->mTranslationInfo.mOffset];
        break;
    default:
        texInfo->mTranslationX = J2DGetKeyFrameInterpolation<f32>(frame, &xTable->mTranslationInfo, &mTranslationVals[xTable->mTranslationInfo.mOffset]);
    }
    switch (yTable->mTranslationInfo.mMaxFrame)
    {
    case 0:
        texInfo->mTranslationY = 0;
        break;
    case 1:
        texInfo->mTranslationY = mTranslationVals[yTable->mTranslationInfo.mOffset];
        break;
    default:
        texInfo->mTranslationY = J2DGetKeyFrameInterpolation<f32>(frame, &yTable->mTranslationInfo, &mTranslationVals[yTable->mTranslationInfo.mOffset]);
    }
}

void J2DAnmTextureSRTKey::calcPostTransform(f32, u16, J3DTextureSRTInfo *) const
{
    // UNUSED FUNCTION
}

void J2DAnmTextureSRTKey::searchUpdateMaterialID(J2DScreen *screen)
{
    if (screen && screen->mNameTab)
    {
        for (u16 entry = 0; entry < getUpdateMaterialNum(); entry++)
        {
            s32 idx = screen->mNameTab->getIndex(mNameTab.getName(entry));
            if (idx != -1)
            {
                mUpdateMaterialID[entry] = idx;
            }
            else
            {
                mUpdateMaterialID[entry] = 0xFFFF;
            }
        }
    }
}

void J2DAnmTexPattern::searchUpdateMaterialID(J2DScreen *screen)
{
    if (screen && screen->mNameTab && screen->mTexRes)
    {
        for (u16 entry = 0; entry < this->getUpdateMaterialNum(); entry++)
        {
            s32 idx = screen->mNameTab->getIndex(mNameTab.getName(entry));
            if (idx != -1)
            {
                mUpdateMaterialID[entry] = idx;
            }
            else
            {
                mUpdateMaterialID[entry] = 0xFFFF;
            }
        }

        delete[] mImgPtrArray;
        mImgPtrArray = new J2DAnmTexPatternTIMGPointer[screen->mTexRes->mCount];
        if (mImgPtrArray)
        {
            JUTResReference resRef;
            for (u16 i = 0; i < screen->mTexRes->mCount; i++)
            {
                s8 *var1 = screen->mTexRes->getResReference(i);
                ResTIMG *var2 = nullptr;
                if (var1)
                {
                    var2 = (ResTIMG *)resRef.getResource(var1, 'TIMG', nullptr);
                    if (!var2 && J2DScreen::getDataManage())
                    {
                        var2 = (ResTIMG *)J2DScreen::getDataManage()->get(screen->mTexRes->getName(i));
                    }
                }
                mImgPtrArray[i].mImg = var2;
                if (var2 && var2->mPaletteFormat)
                {
                    JUTPalette *palette = new JUTPalette(GX_TLUT0, (GXTlutFmt)var2->mLutFormat, (JUTTransparency)var2->mTransparency,
                                                         var2->mPaletteEntryCount, ((u8 *)var2) + var2->mPaletteOffset);
                    mImgPtrArray[i].mPalette = palette;
                }
            }
        }
    }
}

void J2DAnmTexPattern::getTexNo(u16 idx, u16 *texNo) const
{
    u16 maxFrame = mAnmTable[idx].mData[0][0];
    f32 frame = getFrame();
    if (frame < 0)
    {
        *texNo = mValues[mAnmTable[idx].mData[0][1]];
    }
    else if (frame >= maxFrame)
    {
        *texNo = mValues[mAnmTable[idx].mData[0][1] + (maxFrame - 1)];
    }
    else
    {
        *texNo = mValues[mAnmTable[idx].mData[0][1] + (int)frame];
    }
}

ResTIMG *J2DAnmTexPattern::getResTIMG(u16 idx) const
{
    if (!mImgPtrArray)
    {
        return nullptr;
    }
    else
    {
        u16 texNo;
        this->getTexNo(idx, &texNo);
        return mImgPtrArray[texNo].mImg;
    }
}

JUTPalette *J2DAnmTexPattern::getPalette(u16 idx) const
{
    if (!mImgPtrArray)
    {
        return nullptr;
    }
    else
    {
        u16 texNo;
        this->getTexNo(idx, &texNo);
        return mImgPtrArray[texNo].mPalette;
    }
}

void J2DAnmVisibilityFull::getVisibility(u16 p1, u8 *visibility) const
{
    u16 maxFrame = mTable[p1]._00[0];
    if (getFrame() < 0)
    {
        *visibility = mValues[mTable[p1]._00[1]];
    }
    else if (getFrame() >= maxFrame)
    {
        *visibility = mValues[mTable[p1]._00[1] + (maxFrame - 1)];
    }
    else
    {
        int frame = getFrame();
        *visibility = mValues[mTable[p1]._00[1] + frame];
    }
}

/* Evaluates the keyed TEV color register animation `index` at the current frame, clamping each channel to the signed 10-bit range -1024..1023. */
void J2DAnmTevRegKey::getTevColorReg(u16 index, GXColorS10 *color) const
{
    J3DAnmCRegKeyTable *table = &mCRegKeyTable[index];
    f32 value;
    switch (table->mTables[0].mMaxFrame)
    {
    case 0:
        color->r = 0;
        break;
    case 1:
        color->r = mCRedVals[table->mTables[0].mOffset];
        break;
    default:
        value = J2DGetKeyFrameInterpolation<s16>(getFrame(), &table->mTables[0], &mCRedVals[table->mTables[0].mOffset]);
        if (value < -1024)
        {
            color->r = -1024;
        }
        else if (value > 1023)
        {
            color->r = 1023;
        }
        else
        {
            OSf32tos16(&value, &color->r);
        }
    }
    switch (table->mTables[1].mMaxFrame)
    {
    case 0:
        color->g = 0;
        break;
    case 1:
        color->g = mCGreenVals[table->mTables[1].mOffset];
        break;
    default:
        value = J2DGetKeyFrameInterpolation<s16>(getFrame(), &table->mTables[1], &mCGreenVals[table->mTables[1].mOffset]);
        if (value < -1024)
        {
            color->g = -1024;
        }
        else if (value > 1023)
        {
            color->g = 1023;
        }
        else
        {
            OSf32tos16(&value, &color->g);
        }
    }
    switch (table->mTables[2].mMaxFrame)
    {
    case 0:
        color->b = 0;
        break;
    case 1:
        color->b = mCBlueVals[table->mTables[2].mOffset];
        break;
    default:
        value = J2DGetKeyFrameInterpolation<s16>(getFrame(), &table->mTables[2], &mCBlueVals[table->mTables[2].mOffset]);
        if (value < -1024)
        {
            color->b = -1024;
        }
        else if (value > 1023)
        {
            color->b = 1023;
        }
        else
        {
            OSf32tos16(&value, &color->b);
        }
    }
    switch (table->mTables[3].mMaxFrame)
    {
    case 0:
        color->a = 0;
        break;
    case 1:
        color->a = mCAlphaVals[table->mTables[3].mOffset];
        break;
    default:
        value = J2DGetKeyFrameInterpolation<s16>(getFrame(), &table->mTables[3], &mCAlphaVals[table->mTables[3].mOffset]);
        if (value < -1024)
        {
            color->a = -1024;
        }
        else if (value > 1023)
        {
            color->a = 1023;
        }
        else
        {
            OSf32tos16(&value, &color->a);
        }
    }
}

/* Evaluates the keyed TEV konst color animation `index` at the current frame, clamping each channel to 0..255. */
void J2DAnmTevRegKey::getTevKonstReg(u16 index, GXColor *color) const
{
    J3DAnmKRegKeyTable *table = &mKRegKeyTable[index];
    f32 value;
    switch (table->mTables[0].mMaxFrame)
    {
    case 0:
        color->r = 0;
        break;
    case 1:
        color->r = mKRedVals[table->mTables[0].mOffset];
        break;
    default:
        value = J2DGetKeyFrameInterpolation<s16>(getFrame(), &table->mTables[0], &mKRedVals[table->mTables[0].mOffset]);
        if (value < 0)
        {
            color->r = 0;
        }
        else if (value > 255)
        {
            color->r = 255;
        }
        else
        {
            OSf32tou8(&value, &color->r);
        }
    }
    switch (table->mTables[1].mMaxFrame)
    {
    case 0:
        color->g = 0;
        break;
    case 1:
        color->g = mKGreenVals[table->mTables[1].mOffset];
        break;
    default:
        value = J2DGetKeyFrameInterpolation<s16>(getFrame(), &table->mTables[1], &mKGreenVals[table->mTables[1].mOffset]);
        if (value < 0)
        {
            color->g = 0;
        }
        else if (value > 255)
        {
            color->g = 255;
        }
        else
        {
            OSf32tou8(&value, &color->g);
        }
    }
    switch (table->mTables[2].mMaxFrame)
    {
    case 0:
        color->b = 0;
        break;
    case 1:
        color->b = mKBlueVals[table->mTables[2].mOffset];
        break;
    default:
        value = J2DGetKeyFrameInterpolation<s16>(getFrame(), &table->mTables[2], &mKBlueVals[table->mTables[2].mOffset]);
        if (value < 0)
        {
            color->b = 0;
        }
        else if (value > 255)
        {
            color->b = 255;
        }
        else
        {
            OSf32tou8(&value, &color->b);
        }
    }
    switch (table->mTables[3].mMaxFrame)
    {
    case 0:
        color->a = 0;
        break;
    case 1:
        color->a = mKAlphaVals[table->mTables[3].mOffset];
        break;
    default:
        value = J2DGetKeyFrameInterpolation<s16>(getFrame(), &table->mTables[3], &mKAlphaVals[table->mTables[3].mOffset]);
        if (value < 0)
        {
            color->a = 0;
        }
        else if (value > 255)
        {
            color->a = 255;
        }
        else
        {
            OSf32tou8(&value, &color->a);
        }
    }
}

void J2DAnmTevRegKey::searchUpdateMaterialID(J2DScreen *screen)
{
    if (screen != nullptr && screen->mNameTab != nullptr)
    {
        for (u16 i = 0; i < mCRegUpdateMaterialNum; i++)
        {
            int index = screen->mNameTab->getIndex(mCRegNameTab.getName(i));
            if (index != -1)
            {
                mCRegUpdateMaterialID[i] = index;
            }
            else
            {
                mCRegUpdateMaterialID[i] = 0xFFFF;
            }
        }
        for (u16 i = 0; i < mKRegUpdateMaterialNum; i++)
        {
            int index = screen->mNameTab->getIndex(mKRegNameTab.getName(i));
            if (index != -1)
            {
                mKRegUpdateMaterialID[i] = index;
            }
            else
            {
                mKRegUpdateMaterialID[i] = 0xFFFF;
            }
        }
    }
}

// Clamp outside the key range. Otherwise, binary search for the key pair and apply Hermite interpolation.
template <class T>
f32 J2DGetKeyFrameInterpolation(f32 frame, J3DAnmKeyTableBase *table, T *values)
{
    if (frame < values[0])
    {
        return values[1];
    }
    else
    {
        if (table->mType == 0)
        {
            if (values[(table->mMaxFrame - 1) * 3] <= frame)
            {
                return values[(table->mMaxFrame - 1) * 3 + 1];
            }
            else
            {
                u32 keyCount = table->mMaxFrame;
                while (keyCount > 1)
                {
                    u32 halfCount = keyCount / 2;
                    u32 midKeyOffset = halfCount * 3;
                    if (frame >= values[midKeyOffset])
                    {
                        values = values + midKeyOffset;
                        keyCount -= halfCount;
                    }
                    else
                    {
                        keyCount = halfCount;
                    }
                }
                return J2DHermiteInterpolation<T>(frame, &values[0], &values[1], &values[2], &values[3], &values[4], &values[5]);
            }
        }
        else
        {
            if (values[(table->mMaxFrame - 1) * 4] <= frame)
            {
                return values[(table->mMaxFrame - 1) * 4 + 1];
            }
            else
            {
                u32 keyCount = table->mMaxFrame;
                while (keyCount > 1)
                {
                    u32 halfCount = keyCount / 2;
                    u32 midKeyOffset = halfCount * 4;
                    if (frame >= values[midKeyOffset])
                    {
                        values = values + midKeyOffset;
                        keyCount -= halfCount;
                    }
                    else
                    {
                        keyCount = halfCount;
                    }
                }
                return J2DHermiteInterpolation<T>(frame, &values[0], &values[1], &values[3], &values[4], &values[5], &values[6]);
            }
        }
    }
}
