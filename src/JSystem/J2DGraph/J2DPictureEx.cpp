#include "dolphin/gx.h"
#include "dolphin/gx/GXEnum.h"
#include "dolphin/mtx.h"
#include "JSystem/J2D/J2DAnimation.h"
#include "JSystem/J2D/J2DMaterial.h"
#include "JSystem/J2D/J2DPicture.h"
#include "JSystem/J2D/J2DTypes.h"
#include "JSystem/J3D/J3DAnmVtxColor.h"
#include "JSystem/JGeometry.h"
#include "JSystem/JUtility/JUTPalette.h"
#include "types.h"

J2DPictureEx::J2DPictureEx()
    : J2DPicture()
{
    initialize(0x1100000);
}

J2DPictureEx::J2DPictureEx(const ResTIMG* img, u32 matFlag)
    : J2DPicture()
{
    initialize(matFlag);
    append(img, 1.0f);
}

J2DPictureEx::J2DPictureEx(const char* fileName, u32 matFlag)
    : J2DPicture()
{
    initialize(matFlag);
    append(fileName, 1.0f);
}

void J2DPictureEx::initiate(const ResTIMG* img, const ResTLUT* lut)
{
    if (mMaterial->mTexGenBlock.mTexGenNum != 0) {
        return;
    }
    if (append(img, 1.0f) && lut && !mMaterial->mTevBlock->getPalette(0)) {
        mMaterial->mTevBlock->setPalette(0, lut);
    }
}

void J2DPictureEx::initialize(u32 matFlag)
{
    mBloBlockType   = 'PIC2';
    mMaterial       = new J2DMaterial(matFlag);
    mWasInitialized = true;
    mMaterialNum    = 0xFFFF;
    mMaterialID     = 0xFFFF;
    for (int i = 0; i < 4; i++) {
        _170[i] = 0xFFFF;
    }

    for (int i = 0; i < 4; i++) {
        mExBlendColorRatio[i] = 1.0f;
        mExBlendAlphaRatio[i] = 1.0f;
    }
    setTexCoord(nullptr, J2DBIND_Unk15, J2DMIRROR_Unk0, false);
    mAnmVisibility = nullptr;
    mAnmVtxColor   = nullptr;
}

// Builds a picture pane from a screen (.blo) PIC2 block: the block header (type, size), the pane part
// (makePaneExStream), then the picture parameters (material, texture indices, texture coordinates, corner
// colours). The material comes from the screen's `materials` table, and the stream ends up past the block.
J2DPictureEx::J2DPictureEx(J2DPane* parent, JSURandomInputStream* input, u32 flags, J2DMaterial* materials)
{
    mAnmVisibility   = nullptr;
    mAnmVtxColor     = nullptr;
    int blockStart = input->getPosition();

    u32 blockHeader[2]; // type, size
    input->read(blockHeader, 8);
    mBloBlockType = blockHeader[0];

    int paneStart = input->getPosition();
    u32 paneHeader[2]; // type, size
    input->peek(paneHeader, 8);
    makePaneExStream(parent, input);
    input->seek(paneStart + paneHeader[1], SEEK_SET);
    J2DScrnBlockPictureParameter params;
    input->read(&params, sizeof(J2DScrnBlockPictureParameter));
    mMaterialNum = params.mMaterialNum;
    mMaterialID  = params.mMaterialID;

    for (int i = 0; i < 4; i++) {
        _170[i]       = params._08[i];
        mTexCoords[i] = params.mTexCoords[i];
        mCornerColors[i] = params.mCornerColor[i];
    }

    input->seek(blockStart + blockHeader[1], SEEK_SET);
    mMaterial = nullptr;
    if (mMaterialID != 0xFFFF) {
        mMaterial                    = &(materials[mMaterialID]);
        materials[mMaterialID].mPane = this;
    }
    mWasInitialized = false;
    mAlpha          = 255;
    rewriteAlpha();
    for (int i = 0; i < 4; i++) {
        mBlendColorRatio[i] = 1.0f;
        mBlendAlphaRatio[i] = 1.0f;
    }
    for (int i = 0; i < 4; i++) {
        mExBlendColorRatio[i] = 1.0f;
        mExBlendAlphaRatio[i] = 1.0f;
    }
}

J2DPictureEx::J2DPictureEx(u64 id, const JGeometry::TBox2f& bounds, const ResTIMG* img, u32 matFlag)
    : J2DPicture(id, bounds)
{
    mBloBlockType = 'PIC2';
    initialize(matFlag);
    append(img, 1.0f);
}

J2DPictureEx::J2DPictureEx(u64 id, const JGeometry::TBox2f& bounds, const char* fileName, u32 matFlag)
    : J2DPicture(id, bounds)
{
    mBloBlockType = 'PIC2';
    initialize(matFlag);
    append(fileName, 1.0f);
}

J2DPictureEx::~J2DPictureEx()
{
    if (mWasInitialized) {
        delete mMaterial;
    }
}

bool J2DPictureEx::prepareTexture(u8 texNum)
{
    if (!mMaterial->getTevBlock()->prepareTexture(texNum)) {
        return false;
    }

    for (u8 i = 0; i < texNum; i++) {
        J2DTexMtx texMtx;
        mMaterial->getTexGenBlock()->setTexMtx(i, texMtx);
    }
    return true;
}

void J2DPictureEx::drawSelf(f32 x, f32 y, Mtx* texMtx)
{
    if (!mMaterial) {
        return;
    }
    mMaterial->setGX();
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    drawFullSet(x, y, getWidth(), getHeight(), texMtx);
}

void J2DPictureEx::drawFullSet(f32 x, f32 y, f32 width, f32 height, Mtx* texMtx)
{
    drawTexCoord(mBounds.i.x, mBounds.i.y, width, height, mTexCoords[0].x, mTexCoords[0].y, mTexCoords[1].x, mTexCoords[1].y,
                 mTexCoords[2].x, mTexCoords[2].y, mTexCoords[3].x, mTexCoords[3].y, texMtx);
}

// Draws the picture as one quad at (x, y, width, height) with explicit s16 texture coordinates for each
// corner, its corner colours (alpha scaled by the pane alpha if the material asks for it) and texMtx
// applied in front of the pane's global matrix.
void J2DPictureEx::drawTexCoord(f32 x, f32 y, f32 width, f32 height, s16 xTex0, s16 yTex0, s16 xTex1, s16 yTex1, s16 xTex2, s16 yTex2,
                                s16 xTex3, s16 yTex3, Mtx* texMtx)
{
    f32 right = x + width;
    f32 bottom = y + height;
    Mtx posMtx;
    PSMTXConcat(*texMtx, mGlobalMtx, posMtx);
    if (mMaterial && mMaterial->mIsVisible == 0) {
        return;
    }
    GXLoadPosMtxImm(posMtx, 0);
    JUTColor colorTL(mCornerColors[0]);
    JUTColor colorTR(mCornerColors[1]);
    JUTColor colorBL(mCornerColors[2]);
    JUTColor colorBR(mCornerColors[3]);

    if (mMaterial) {
        if ((mMaterial->mColorBlock.mChannels[1].getMatSrc()) == 1) {
            if (mMaterial->getMaterialAlphaCalc() == 1) {
                colorTL.a = (colorTL.a * mColorAlpha) / 255;
                colorTR.a = (colorTR.a * mColorAlpha) / 255;
                colorBL.a = (colorBL.a * mColorAlpha) / 255;
                colorBR.a = (colorBR.a * mColorAlpha) / 255;
            }
        } else if (mIsInfluencedAlpha) {
            GXSetChanMatColor(GX_ALPHA0, JUTColor(mColorAlpha));
        }
    }
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_S16, 8);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);

    f32 z = 0.0f;
    // top left
    GXPosition3f32(x, y, z);
    GXColor1u32(colorTL);
    GXTexCoord2s16(xTex0, yTex0);

    // top right
    GXPosition3f32(right, y, z);
    GXColor1u32(colorTR);
    GXTexCoord2s16(xTex1, yTex1);

    // bottom right
    GXPosition3f32(right, bottom, z);
    GXColor1u32(colorBR);
    GXTexCoord2s16(xTex3, yTex3);

    // bottom left
    GXPosition3f32(x, bottom, z);
    GXColor1u32(colorBL);
    GXTexCoord2s16(xTex2, yTex2);
    GXEnd();

    // Restore the default vertex formats.
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_U16, 15);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_S16, 0);
}

bool J2DPictureEx::append(const ResTIMG* img, JUTPalette* palette, f32 blendRatio)
{
    return (!mMaterial) ? false : insert(img, palette, mMaterial->mTexGenBlock.mTexGenNum, blendRatio);
}

bool J2DPictureEx::append(const char* p1, JUTPalette* palette, f32 blendRatio)
{
    return (!mMaterial) ? false : insert(p1, palette, mMaterial->mTexGenBlock.mTexGenNum, blendRatio);
}

bool J2DPictureEx::append(JUTTexture* texture, f32 blendRatio)
{
    return (!mMaterial) ? false : insert(texture, mMaterial->mTexGenBlock.mTexGenNum, blendRatio);
}

bool J2DPictureEx::insert(const ResTIMG* img, JUTPalette* palette, u8 index, f32 blendRatio)
{
    if (!img) {
        return false;
    }
    if (!isInsert(index)) {
        return false;
    }
    insertCommon(index, blendRatio);
    mMaterial->mTevBlock->insertTexture(index, img, palette);
    return true;
}

bool J2DPictureEx::insert(const char* filename, JUTPalette* palette, u8 index, f32 blendRatio)
{
    return insert((ResTIMG*)J2DScreen::getNameResource(filename), palette, index, blendRatio);
}

bool J2DPictureEx::insert(JUTTexture* texture, u8 index, f32 blendRatio)
{
    if (!texture) {
        return false;
    }
    if (!isInsert(index)) {
        return false;
    }
    insertCommon(index, blendRatio);
    mMaterial->mTevBlock->insertTexture(index, texture);
    return true;
}

// Makes room for a new texture at slot `index` in the material: shifts the blend ratios,
// tex coords and tex matrices above it up by one, then rebuilds the TEV stages and
// konst colors for the new texture count.
void J2DPictureEx::insertCommon(u8 index, f32 blendRatio)
{
    u8 texGenNum = mMaterial->getTexGenBlock()->getTexGenNum();
    mMaterial->getTevBlock()->getMaxStage();
    u8 stageNum = mMaterial->getTevBlock()->getTevStageNum();

    // the material has an extra stage beyond one per texture (plus the blend stage)
    bool extraStage;
    if (texGenNum <= 1) {
        extraStage = stageNum != 1;
    } else {
        extraStage = (stageNum != (texGenNum + 1));
    }

    shiftSetBlendRatio(index, blendRatio, true, true);
    shiftSetBlendRatio(index, blendRatio, false, true);

    texGenNum++;

    mMaterial->getTexGenBlock()->setTexGenNum(texGenNum);

    J2DTexCoordInfo coordInfo;
    coordInfo.mTexGenType = GX_TG_MTX2x4;
    coordInfo.mTexGenSrc = GX_TG_TEX0;

    // every coord from `index` up uses its own slot's tex matrix
    for (int i = (texGenNum - 1); i >= index; i--) {
        coordInfo.mTexGenMtx = (i * 3 + GX_TEXMTX0);
        J2DTexCoord coord(coordInfo);
        mMaterial->getTexGenBlock()->setTexCoord((u8)i, coord);
    }

    for (int i = texGenNum - 1; i > index; i--) {
        mMaterial->getTexGenBlock()->setTexMtx((u8)i, mMaterial->getTexGenBlock()->getTexMtx((u8)(i - 1)));
    }

    J2DTexMtx texMtx;
    mMaterial->getTexGenBlock()->setTexMtx(index, texMtx);

    if (texGenNum == 1) {
        stageNum = 1;
    } else {
        stageNum = texGenNum + (extraStage ? 2 : 1);
    }

    mMaterial->getTevBlock()->setTevStageNum(stageNum);

    setTevOrder(texGenNum, stageNum, extraStage);
    setTevStage(texGenNum, stageNum, extraStage);
    setTevKColor(texGenNum);
    setTevKColorSel(texGenNum);
    setTevKAlphaSel(texGenNum);
}

bool J2DPictureEx::isInsert(u8 p1) const
{
    if (!mMaterial) {
        return false;
    }
    if (!mMaterial->mTevBlock) {
        return false;
    }
    u8 texGenNum = mMaterial->getTexGenBlock()->getTexGenNum();
    if (!((texGenNum < 8 && p1 < 8) && p1 <= texGenNum)) {
        return false;
    }
    u32 maxStage = mMaterial->getTevBlock()->getMaxStage();
    if ((u8)maxStage <= 2 && texGenNum != 0) {
        return false;
    }
    u8 tevStageNum = mMaterial->getTevBlock()->getTevStageNum();
    if ((u8)maxStage == tevStageNum && texGenNum != 0) {
        return false;
    }
    return true;
}

BOOL J2DPictureEx::remove(u8 id)
{
    if (!isRemove(id)) {
        return FALSE;
    }
    u8 texGenNum = mMaterial->getTexGenBlock()->getTexGenNum();
    u8 tevStageNum = (u8)mMaterial->getTevBlock()->getTevStageNum();
    bool v1 = (tevStageNum == (texGenNum + 1)) ? false : true;
    shiftSetBlendRatio(id, 0.0f, true, false);
    shiftSetBlendRatio(id, 0.0f, false, false);
    texGenNum--;
    mMaterial->getTexGenBlock()->setTexGenNum(texGenNum);

    // it needs to stop optimising texGenNum - 1 down into a new variable and dynamically do it
    mMaterial->getTevBlock()->removeTexture(id);
    if (texGenNum != 1) {
        tevStageNum = texGenNum + (v1 ? 2 : 1);
    } else {
        tevStageNum = v1 ? 2 : 1;
    }
    mMaterial->getTevBlock()->setTevStageNum(tevStageNum);
    setTevOrder(texGenNum, tevStageNum, v1);
    setTevStage(texGenNum, tevStageNum, v1);
    setTevKColor(texGenNum);
    setTevKColorSel(texGenNum);
    setTevKAlphaSel(texGenNum);
    return TRUE;
}

BOOL J2DPictureEx::remove()
{
    if (!mMaterial) {
        return FALSE;
    }

    return (!mMaterial->getTevBlock()) ? FALSE : remove((u8)mMaterial->getTexGenBlock()->getTexGenNum() - 1);
}

BOOL J2DPictureEx::remove(JUTTexture* texture)
{
    if (mMaterial == nullptr) {
        return FALSE;
    }

    if (mMaterial->getTevBlock() == nullptr) {
        return FALSE;
    }

    u8 texGenNum = mMaterial->getTexGenBlock()->getTexGenNum();
    u8 i;
    for (i = 0; i < texGenNum; i++) {
        if (mMaterial->getTevBlock()->getTexture(i) == texture)
            break;
    }
    return remove(i);
}

bool J2DPictureEx::isRemove(u8 index) const
{
    if (!mMaterial) {
        return false;
    }
    if (!mMaterial->mTevBlock) {
        return false;
    }
    u8 texGenNum = mMaterial->mTexGenBlock.mTexGenNum;
    if (texGenNum <= index || texGenNum == 1) {
        return false;
    }
    return true;
}

// Draw the picture at the selected texture's native dimensions.
void J2DPictureEx::draw(f32 x, f32 y, u8 textureIndex, bool flipX, bool flipY, bool rotate90)
{
    if (mMaterial && mMaterial->mTevBlock && mIsVisible && textureIndex < mMaterial->mTexGenBlock.mTexGenNum) {
        JUTTexture* texture = mMaterial->mTevBlock->getTexture(textureIndex);
        if (texture) {
            draw(x, y, texture->getWidth(), texture->getHeight(), flipX, flipY, rotate90);
        }
    }
}

void J2DPictureEx::draw(f32 x, f32 y, f32 width, f32 height, bool p5, bool p6, bool p7)
{
    if (!isVisible()) {
        return;
    }

    if (!mMaterial) {
        return;
    }

    if (!mMaterial->getTevBlock()) {
        return;
    }

    if (mMaterial->getTexGenBlock()->mTexGenNum == 0) {
        return;
    }

    mMaterial->setGX();
    makeMatrix(x, y, 0.0f, 0.0f);
    GXLoadPosMtxImm(mPositionMtx, 0);
    GXSetCurrentMtx(0);

    if (!mMaterial->isVisible()) {
        return;
    }

    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);

    mColorAlpha   = mAlpha;
    int alphaCalc = mMaterial->getMaterialAlphaCalc();
    JUTColor colors[4];
    for (int i = 0; i < 4; i++) {
        colors[i] = mCornerColors[i];
    }

    if (alphaCalc == 1) {
        for (int i = 0; i < 4; i++) {
            colors[i].a = (mColorAlpha * colors[i].a) / 255;
        }
    }

    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    f32 z = 0.0f;
    (*(volatile PPCWGPipe*)GXFIFO_ADDR).f32 = z;
    (*(volatile PPCWGPipe*)GXFIFO_ADDR).f32 = z;
    (*(volatile PPCWGPipe*)GXFIFO_ADDR).f32 = z;
    (*(volatile PPCWGPipe*)GXFIFO_ADDR).u32 = colors[0];

    if (!p7) {
        (*(volatile PPCWGPipe*)GXFIFO_ADDR).s16 = p5 ? 0x8000 : 0;
        (*(volatile PPCWGPipe*)GXFIFO_ADDR).s16 = p6 ? 0x8000 : 0;
    } else {
        (*(volatile PPCWGPipe*)GXFIFO_ADDR).s16 = p5 ? 0x8000 : 0;
        (*(volatile PPCWGPipe*)GXFIFO_ADDR).s16 = p6 ? 0 : 0x8000;
    }

    (*(volatile PPCWGPipe*)GXFIFO_ADDR).f32 = width;
    (*(volatile PPCWGPipe*)GXFIFO_ADDR).f32 = z;
    (*(volatile PPCWGPipe*)GXFIFO_ADDR).f32 = z;
    (*(volatile PPCWGPipe*)GXFIFO_ADDR).u32 = colors[1];

    if (!p7) {
        (*(volatile PPCWGPipe*)GXFIFO_ADDR).s16 = p5 ? 0 : 0x8000;
        (*(volatile PPCWGPipe*)GXFIFO_ADDR).s16 = p6 ? 0x8000 : 0;
    } else {
        (*(volatile PPCWGPipe*)GXFIFO_ADDR).s16 = p5 ? 0x8000 : 0;
        (*(volatile PPCWGPipe*)GXFIFO_ADDR).s16 = p6 ? 0x8000 : 0;
    }

    (*(volatile PPCWGPipe*)GXFIFO_ADDR).f32 = width;
    (*(volatile PPCWGPipe*)GXFIFO_ADDR).f32 = height;
    (*(volatile PPCWGPipe*)GXFIFO_ADDR).f32 = z;
    (*(volatile PPCWGPipe*)GXFIFO_ADDR).u32 = colors[3];

    if (!p7) {
        (*(volatile PPCWGPipe*)GXFIFO_ADDR).s16 = p5 ? 0 : 0x8000;
        (*(volatile PPCWGPipe*)GXFIFO_ADDR).s16 = p6 ? 0 : 0x8000;
    } else {
        (*(volatile PPCWGPipe*)GXFIFO_ADDR).s16 = p5 ? 0 : 0x8000;
        (*(volatile PPCWGPipe*)GXFIFO_ADDR).s16 = p6 ? 0x8000 : 0;
    }

    (*(volatile PPCWGPipe*)GXFIFO_ADDR).f32 = z;
    (*(volatile PPCWGPipe*)GXFIFO_ADDR).f32 = height;
    (*(volatile PPCWGPipe*)GXFIFO_ADDR).f32 = z;
    (*(volatile PPCWGPipe*)GXFIFO_ADDR).u32 = colors[2];

    if (!p7) {
        (*(volatile PPCWGPipe*)GXFIFO_ADDR).s16 = p5 ? 0x8000 : 0;
        (*(volatile PPCWGPipe*)GXFIFO_ADDR).s16 = p6 ? 0 : 0x8000;
    } else {
        (*(volatile PPCWGPipe*)GXFIFO_ADDR).s16 = p5 ? 0 : 0x8000;
        (*(volatile PPCWGPipe*)GXFIFO_ADDR).s16 = p6 ? 0 : 0x8000;
    }

    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_S16, 0);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);

    for (int i = 0; i < 4; i++) {
        GXSetTevSwapModeTable(GXTevSwapSel(i), GX_CH_RED, GX_CH_GREEN, GX_CH_BLUE, GX_CH_ALPHA);
    }

    GXSetNumIndStages(0);

    for (int i = 0; i < 16; i++) {
        GXSetTevDirect(GXTevStageID(i));
    }

    Mtx posMtx;
    PSMTXIdentity(posMtx);
    GXLoadPosMtxImm(posMtx, 0);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, 0, GX_DF_NONE, GX_AF_NONE);
    GXSetVtxDesc(GX_VA_TEX0, GX_NONE);
}

// Draw the picture quad with texture coordinates derived from its bounds and the texture rectangle.
void J2DPictureEx::drawOut(const JGeometry::TBox2<f32>& drawBounds, const JGeometry::TBox2<f32>& textureBounds)
{

    if (!mMaterial) {
        return;
    }

    if (!mMaterial->getTevBlock()) {
        return;
    }

    if (!isVisible()) {
        return;
    }
    mMaterial->setGX();

    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);

    if (!mMaterial->isVisible()) {
        return;
    }
    mColorAlpha   = mAlpha;
    int alphaCalc = mMaterial->getMaterialAlphaCalc();
    JUTColor colors[4];
    for (int i = 0; i < 4; i++) {
        colors[i] = mCornerColors[i];
    }

    if (alphaCalc == 1) {
        for (int i = 0; i < 4; i++) {
            colors[i].a = (mColorAlpha * colors[i].a) / 255;
        }
    }

    f32 texX0 = (drawBounds.i.x - textureBounds.i.x) / textureBounds.getWidth();
    f32 texX1 = 1.0f + ((drawBounds.f.x - textureBounds.f.x) / textureBounds.getWidth());
    f32 texY0 = (drawBounds.i.y - textureBounds.i.y) / textureBounds.getHeight();
    f32 texY1 = 1.0f + ((drawBounds.f.y - textureBounds.f.y) / textureBounds.getHeight());

    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    f32 depth = 0.0f;
    GXPosition3f32(drawBounds.i.x, drawBounds.i.y, depth);
    GXColor1u32(colors[0]);
    GXPosition2f32(texX0, texY0);

    GXPosition3f32(drawBounds.f.x, drawBounds.i.y, depth);
    GXColor1u32(colors[1]);
    GXPosition2f32(texX1, texY0);

    GXPosition3f32(drawBounds.f.x, drawBounds.f.y, depth);
    GXColor1u32(colors[3]);
    GXPosition2f32(texX1, texY1);

    GXPosition3f32(drawBounds.i.x, drawBounds.f.y, depth);
    GXColor1u32(colors[2]);
    GXPosition2f32(texX0, texY1);

    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_S16, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_POS_XYZ, GX_U16, 15);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);

    for (int i = 0; i < 4; i++) {
        GXSetTevSwapModeTable(GXTevSwapSel(i), GX_CH_RED, GX_CH_GREEN, GX_CH_BLUE, GX_CH_ALPHA);
    }

    GXSetNumIndStages(0);

    for (int i = 0; i < 16; i++) {
        GXSetTevDirect(GXTevStageID(i));
    }

    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, 0, GX_DF_NONE, GX_AF_NONE);
    GXSetVtxDesc(GX_VA_TEX0, GX_NONE);
}

void J2DPictureEx::drawOut(f32 p1, f32 p2, f32 p3, f32 p4, f32 p5, f32 p6)
{
    if (mMaterial && mMaterial->mTevBlock && mIsVisible) {
        JUTTexture* texture = mMaterial->mTevBlock->getTexture(0);
        if (texture) {
            drawOut(JGeometry::TBox2f(p1, p2, p1 + p3, p2 + p4),
                    JGeometry::TBox2f(p5, p6, p5 + texture->getWidth(), p6 + texture->getHeight()));
        }
    }
}

void J2DPictureEx::load(GXTexMapID p1, u8 p2)
{
    if (mMaterial && mMaterial->mTevBlock) {
        mMaterial->mTevBlock->loadTexture(p1, p2);
    }
}

void J2DPictureEx::setTevOrder(u8 p1, u8 p2, bool p3)
{
    u16 data[16];
    if (p1 == 1) {
        if (p3 == false) {
            data[0] = 4;
        } else {
            data[0] = 0x00FF;
            data[1] = 0xFF04;
        }
    } else {
        for (u8 i = 0; i < p1; i++) {
            data[i] = i * 0x100 | 0xFF;
        }
        if (p3 == false) {
            data[p1] = 0xFF04;
        } else {
            data[p1]     = 0xFFFF;
            data[p1 + 1] = 0xFF04;
        }
    }
    for (u8 i = 0; i < p2; i++) {
        J2DTevOrder order(data[i] >> 8, data[i] >> 8, data[i]);
        mMaterial->mTevBlock->setTevOrder(i, order);
    }
}

void J2DPictureEx::setTevStage(u8 texGenCount, u8 tevStageCount, bool useCustomColors)
{
    // Blend the textures and apply any custom black and white colors before raster modulation.
    J2DTevStage* stage;

    if (texGenCount == 1) {
        stage = mMaterial->getTevBlock()->getTevStage(0);
        JUTTexture* texture = mMaterial->getTevBlock()->getTexture(0);
        bool opaqueIntensity = false;
        if (texture != nullptr) {
            if (texture->getTexInfo() != nullptr) {
                if ((texture->getFormat() == (s8)GX_TF_I4 || texture->getFormat() == (s8)GX_TF_I8)
                    && texture->getTransparency() == (s8)0) {
                    opaqueIntensity = true;
                }
            }
        }
        if (useCustomColors == false) {
            setStage(stage, opaqueIntensity ? Stage_1 : Stage_0);
        } else {
            setStage(stage, (opaqueIntensity ? Stage_6 : Stage_5));
            stage = mMaterial->getTevBlock()->getTevStage((1));
            setStage(stage, Stage_4);
        }
    } else {
        if (useCustomColors == false) {
            stage = mMaterial->getTevBlock()->getTevStage((0));
            setStage(stage, Stage_2);
            for (u8 i = 1; i < texGenCount; i++) {
                stage = mMaterial->getTevBlock()->getTevStage((i));
                setStage(stage, Stage_3);
            }
            stage = mMaterial->getTevBlock()->getTevStage((texGenCount));
            setStage(stage, Stage_4);
        } else {
            stage = mMaterial->getTevBlock()->getTevStage((0));
            setStage(stage, Stage_2);
            for (u8 i = 1; i < texGenCount; i++) {
                stage = mMaterial->getTevBlock()->getTevStage((i));
                setStage(stage, Stage_3);
            }
            stage = mMaterial->getTevBlock()->getTevStage((texGenCount));
            setStage(stage, Stage_7);
            stage = mMaterial->getTevBlock()->getTevStage((u8)(texGenCount + 1));
            setStage(stage, Stage_4);
        }
    }
}

// Configures one TEV stage for the picture's blending mode `stage`: the color and alpha
// inputs (texture, rasterized color, konst, previous stage, color registers) and the
// add operation, clamped for most modes, writing to GX_TEVPREV.
void J2DPictureEx::setStage(J2DTevStage* tevStage, J2DPictureEx::stage_enum stage)
{
    const u8 colorABCDs[8][4] = {
        { GX_CC_ZERO, GX_CC_TEXC, GX_CC_RASC, GX_CC_ZERO },
        { GX_CC_ZERO, GX_CC_TEXC, GX_CC_RASC, GX_CC_ZERO },
        { GX_CC_ZERO, GX_CC_TEXC, GX_CC_KONST, GX_CC_ZERO },
        { GX_CC_ZERO, GX_CC_TEXC, GX_CC_KONST, GX_CC_CPREV },
        { GX_CC_ZERO, GX_CC_RASC, GX_CC_CPREV, GX_CC_ZERO },
        { GX_CC_C0, GX_CC_C1, GX_CC_TEXC, GX_CC_ZERO },
        { GX_CC_C0, GX_CC_C1, GX_CC_TEXC, GX_CC_ZERO },
        { GX_CC_C0, GX_CC_C1, GX_CC_CPREV, GX_CC_ZERO },
    };
    const u8 alphaABCDs[8][4] = {
        { GX_CA_ZERO, GX_CA_TEXA, GX_CA_RASA, GX_CA_ZERO },
        { GX_CA_RASA, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO },
        { GX_CA_ZERO, GX_CA_TEXA, GX_CA_KONST, GX_CA_ZERO },
        { GX_CA_ZERO, GX_CA_TEXA, GX_CA_KONST, GX_CA_APREV },
        { GX_CA_ZERO, GX_CA_RASA, GX_CA_APREV, GX_CA_ZERO },
        { GX_CA_A0, GX_CA_A1, GX_CA_TEXA, GX_CA_ZERO },
        { GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_A1 },
        { GX_CA_A0, GX_CA_A1, GX_CA_APREV, GX_CA_ZERO },
    };
    // op, bias, scale, clamp, output register
    const u8 ops[8][5] = {
        { GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV },
        { GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV },
        { GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV },
        { GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV },
        { GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV },
        { GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV },
        { GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV },
        { GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV },
    };

    tevStage->setTevColorAB(colorABCDs[stage][0], colorABCDs[stage][1]);
    tevStage->setTevColorCD(colorABCDs[stage][2], colorABCDs[stage][3]);
    tevStage->setTevColorOp(ops[stage][0], ops[stage][1], ops[stage][2], ops[stage][3], ops[stage][4]);
    tevStage->setAlphaABCD(alphaABCDs[stage][0], alphaABCDs[stage][1], alphaABCDs[stage][2], alphaABCDs[stage][3]);
    tevStage->setTevAlphaOp(ops[stage][0], ops[stage][1], ops[stage][2], ops[stage][3], ops[stage][4]);
}

// Normalize the texture blend weights and pack them into the TEV konst color registers.
void J2DPictureEx::setTevKColor(u8 textureCount)
{
    if (textureCount == 1) {
        return;
    }

    f32 totalColorRatio = 0.0f;
    f32 totalAlphaRatio = 0.0f;
    if (textureCount < BASE_BLEND_TEXTURE_COUNT) {
        for (u8 i = 0; i < textureCount; i++) {
            totalColorRatio += mBlendColorRatio[i];
            totalAlphaRatio += mBlendAlphaRatio[i];
        }
    } else {
        for (u8 i = 0; i < BASE_BLEND_TEXTURE_COUNT; i++) {
            totalColorRatio += mBlendColorRatio[i];
            totalAlphaRatio += mBlendAlphaRatio[i];
        }

        for (u8 i = 0; i < (textureCount - BASE_BLEND_TEXTURE_COUNT); i++) {
            totalColorRatio += mExBlendColorRatio[i];
            totalAlphaRatio += mExBlendAlphaRatio[i];
        }
    }

    u8 colorWeights[MAX_BLEND_TEXTURE_COUNT];
    u8 alphaWeights[MAX_BLEND_TEXTURE_COUNT];

    for (u8 i = 0; i < MAX_BLEND_TEXTURE_COUNT; i++) {
        colorWeights[i] = 255;
        alphaWeights[i] = 255;
    }

    for (u8 i = 0; i < textureCount; i++) {
        if (i < BASE_BLEND_TEXTURE_COUNT) {
            colorWeights[i] = (255.0f * mBlendColorRatio[i] / totalColorRatio);
            alphaWeights[i] = (255.0f * mBlendAlphaRatio[i] / totalAlphaRatio);
        } else {
            colorWeights[i] = (255.0f * mExBlendColorRatio[i - BASE_BLEND_TEXTURE_COUNT] / totalColorRatio);
            alphaWeights[i] = (255.0f * mExBlendAlphaRatio[i - BASE_BLEND_TEXTURE_COUNT] / totalAlphaRatio);
        }
    }

    JUTColor konstColors[BLEND_KCOLOR_COUNT];
    konstColors[3] = colorWeights[0] | (colorWeights[1] << 8 | (colorWeights[3] << 24 | (colorWeights[2] << 16)));
    konstColors[2] = colorWeights[4] | (colorWeights[5] << 8 | (colorWeights[7] << 24 | (colorWeights[6] << 16)));
    konstColors[1] = alphaWeights[0] | (alphaWeights[1] << 8 | (alphaWeights[3] << 24 | (alphaWeights[2] << 16)));
    konstColors[0] = alphaWeights[4] | (alphaWeights[5] << 8 | (alphaWeights[7] << 24 | (alphaWeights[6] << 16)));

    for (u8 i = 0; i < BLEND_KCOLOR_COUNT; i++) {
        mMaterial->getTevBlock()->setTevKColor(i, konstColors[i]);
    }
}

void J2DPictureEx::setTevKColorSel(u8 texNum)
{
    for (u8 i = 0; i < texNum; i++) {
        if (i < 4) {
            mMaterial->getTevBlock()->setTevKColorSel(i, 31 - 4 * i);
        } else {
            mMaterial->getTevBlock()->setTevKColorSel(i, 30 - 4 * (i - 4));
        }
    }
}

void J2DPictureEx::setTevKAlphaSel(u8 texNum)
{
    for (u8 i = 0; i < texNum; i++) {
        if (i < 4) {
            mMaterial->getTevBlock()->setTevKAlphaSel(i, 29 - 4 * i);
        } else {
            mMaterial->getTevBlock()->setTevKAlphaSel(i, 28 - 4 * (i - 4));
        }
    }
}

void J2DPictureEx::shiftSetBlendRatio(u8 id, f32 blendRatio, bool isColorRatio, bool isInsert)
{
    f32* ratio   = isColorRatio != 0 ? mBlendColorRatio : mBlendAlphaRatio;
    f32* exRatio = isColorRatio != 0 ? mExBlendColorRatio : mExBlendAlphaRatio;

    if (isInsert) {
        for (int i = 7; i > id; i--) {
            if (i > 4) {
                exRatio[i - 4] = exRatio[i - 5];
            } else if (i == 4) {
                exRatio[0] = ratio[3];
            } else {
                ratio[i] = ratio[i - 1];
            }
        }
        if (id >= 4) {
            exRatio[id - 4] = blendRatio;
        } else {
            ratio[id] = blendRatio;
        }
    } else {
        for (int i = id + 1; i < 8; i++) {
            if (i > 4) {
                exRatio[i - 5] = exRatio[i - 4];
            } else if (i == 4) {
                ratio[3] = exRatio[0];
            } else {
                ratio[i - 1] = ratio[i];
            }
        }
    }
}

void J2DPictureEx::setBlendColorRatio(f32 ratio0, f32 ratio1, f32 ratio2, f32 ratio3, f32 exRatio0, f32 exRatio1, f32 exRatio2,
                                      f32 exRatio3)
{
    if (mMaterial != nullptr) {
        mBlendColorRatio[0]   = ratio0;
        mBlendColorRatio[1]   = ratio1;
        mBlendColorRatio[2]   = ratio2;
        mBlendColorRatio[3]   = ratio3;
        mExBlendColorRatio[0] = exRatio0;
        mExBlendColorRatio[1] = exRatio1;
        mExBlendColorRatio[2] = exRatio2;
        mExBlendColorRatio[3] = exRatio3;
        setTevKColor(mMaterial->mTexGenBlock.mTexGenNum);
    }
}

void J2DPictureEx::setBlendAlphaRatio(f32 ratio0, f32 ratio1, f32 ratio2, f32 ratio3, f32 exRatio0, f32 exRatio1, f32 exRatio2,
                                      f32 exRatio3)
{
    if (mMaterial) {
        mBlendAlphaRatio[0]   = ratio0;
        mBlendAlphaRatio[1]   = ratio1;
        mBlendAlphaRatio[2]   = ratio2;
        mBlendAlphaRatio[3]   = ratio3;
        mExBlendAlphaRatio[0] = exRatio0;
        mExBlendAlphaRatio[1] = exRatio1;
        mExBlendAlphaRatio[2] = exRatio2;
        mExBlendAlphaRatio[3] = exRatio3;
        setTevKColor(mMaterial->getTexGenBlock()->getTexGenNum());
    }
}

ResTIMG* J2DPictureEx::changeTexture(const ResTIMG* resource, u8 id)
{
    if (mMaterial == nullptr || resource == nullptr) {
        return nullptr;
    }
    u32 texNum = mMaterial->getTexGenBlock()->getTexGenNum();
    if (id > texNum) {
        return nullptr;
    }

    u32 maxStage = mMaterial->getTevBlock()->getMaxStage();
    maxStage    = (u8)maxStage > 8 ? 8 : maxStage;

    if (id >= (u8)maxStage) {
        return nullptr;
    }

    if (id < texNum) {
        const ResTIMG* texInfo = getTexture(id)->getTexInfo();
        u8 usableID            = 0;
        if (resource->mPaletteFormat != 0) {
            usableID = getUsableTlut(id);
        }
        getTexture(id)->storeTIMG(resource, usableID);
        return (ResTIMG*)texInfo;
    }
    append(resource, 1.0f);
    return nullptr;
}

ResTIMG* J2DPictureEx::changeTexture(const char* fileName, u8 id)
{
    return changeTexture((ResTIMG*)J2DScreen::getNameResource(fileName), id);
}

ResTIMG* J2DPictureEx::changeTexture(const ResTIMG* resource, u8 id, JUTPalette* palette)
{
    if (mMaterial == nullptr || resource == nullptr) {
        return nullptr;
    }
    u32 texNum = mMaterial->getTexGenBlock()->getTexGenNum();
    if (id > texNum) {
        return nullptr;
    }
    u32 maxStage = mMaterial->getTevBlock()->getMaxStage();
    maxStage    = (u8)maxStage > 8 ? 8 : maxStage;

    if (id >= (u8)maxStage) {
        return nullptr;
    }
    if (id < texNum) {
        ResTIMG* texInfo = getTexture(id)->getTexInfo();
        GXTlut tlut         = GX_TLUT0;
        if (resource->mPaletteFormat != 0) {
            u8 usableID = getUsableTlut(id);
            tlut        = getTlutID(resource, usableID);
        }
        getTexture(id)->storeTIMG(resource, palette, tlut);
        return texInfo;
    }
    append(resource, palette, 1.0f);
    return nullptr;
}

ResTIMG* J2DPictureEx::changeTexture(const char* name, u8 p2, JUTPalette* palette)
{
    return changeTexture((ResTIMG*)J2DScreen::getNameResource(name), p2, palette);
}

JUTTexture* J2DPictureEx::getTexture(u8 id) const
{
    if (mMaterial == nullptr) {
        return nullptr;
    }

    if (mMaterial->getTevBlock() == nullptr) {
        return nullptr;
    }

    return mMaterial->getTevBlock()->getTexture(id);
}

u8 J2DPictureEx::getTextureCount() const
{
    if (mMaterial == nullptr) {
        return 0;
    }
    return mMaterial->mTexGenBlock.mTexGenNum;
}

bool J2DPictureEx::setBlack(JUTColor black)
{
    JUTColor oldBlack, oldWhite;
    if (!getBlackWhite(&oldBlack, &oldWhite)) {
        return false;
    }
    return setBlackWhite(black, oldWhite);
}

bool J2DPictureEx::setWhite(JUTColor white)
{
    JUTColor oldBlack, oldWhite;
    if (!getBlackWhite(&oldBlack, &oldWhite)) {
        return false;
    }
    return setBlackWhite(oldBlack, white);
}

// Configure TEV stages to remap the picture's black and white endpoints.
bool J2DPictureEx::setBlackWhite(JUTColor black, JUTColor white)
{
    if (mMaterial == nullptr) {
        return false;
    }

    if (mMaterial->getTevBlock() == nullptr) {
        return false;
    }

    if (!isSetBlackWhite(black, white)) {
        return false;
    }

    bool useCustomColors = true;
    u8 texGenCount      = mMaterial->getTexGenBlock()->getTexGenNum();
    u8 tevStageCount;
    if ((black == 0) && (white == 0xFFFFFFFF)) {
        useCustomColors = false;
    }
    if (texGenCount == 1) {
        tevStageCount = (useCustomColors) ? 2 : 1;
    } else {
        tevStageCount = texGenCount + ((useCustomColors) ? 2 : 1);
    }
    mMaterial->getTevBlock()->setTevStageNum(tevStageCount);
    setTevOrder(texGenCount, tevStageCount, useCustomColors);
    setTevStage(texGenCount, tevStageCount, useCustomColors);
    setTevKColor(texGenCount);
    setTevKColorSel(texGenCount);
    setTevKAlphaSel(texGenCount);
    if (useCustomColors) {
        J2DGXColorS10 tevColor;
        tevColor.r = black.r;
        tevColor.g = black.g;
        tevColor.b = black.b;
        tevColor.a = black.a;
        mMaterial->getTevBlock()->setTevColor(0, tevColor);
        tevColor.r = white.r;
        tevColor.g = white.g;
        tevColor.b = white.b;
        tevColor.a = white.a;
        mMaterial->getTevBlock()->setTevColor(1, tevColor);
    }
    return true;
}

bool J2DPictureEx::getBlackWhite(JUTColor* outBlack, JUTColor* outWhite) const
{
    if (mMaterial == nullptr) {
        return false;
    }
    if (mMaterial->mTevBlock == nullptr) {
        return false;
    }
    u8 texGenNum   = mMaterial->getTexGenBlock()->getTexGenNum();
    u8 tevStageNum = mMaterial->getTevBlock()->getTevStageNum();
    u8 texCheck    = (texGenNum == 1) ? tevStageNum != 1 : tevStageNum != (texGenNum + 1);

    *outBlack = 0;
    *outWhite = 0xFFFFFFFF;
    if (texCheck) {
        J2DGXColorS10 tevBlack, tevWhite;
        tevBlack  = *mMaterial->getTevBlock()->getTevColor(0);
        tevWhite  = *mMaterial->getTevBlock()->getTevColor(1);
        *outBlack = JUTColor(((u8)tevBlack.r << 0x18) | ((u8)tevBlack.g << 0x10) | ((u8)tevBlack.b << 8) | (u8)tevBlack.a);
        *outWhite = JUTColor(((u8)tevWhite.r << 0x18) | ((u8)tevWhite.g << 0x10) | ((u8)tevWhite.b << 8) | (u8)tevWhite.a);
    }
    return true;
}

bool J2DPictureEx::isSetBlackWhite(JUTColor black, JUTColor white) const
{
    if (black == 0 && white == 0xFFFFFFFF) {
        return true;
    }

    u8 texGenNum = mMaterial->getTexGenBlock()->getTexGenNum();
    mMaterial->getTevBlock()->getTevStageNum();
    int maxStage = mMaterial->getTevBlock()->getMaxStage();
    if ((u8)maxStage == 16) {
        return true;
    }

    if ((u8)maxStage == 1) {
        return false;
    }
    u8 temp = (texGenNum == 1 ? 2 : (texGenNum + 2));
    return temp <= (u8)maxStage;
}

JUTColor J2DPictureEx::getBlack() const
{
    JUTColor black, white;
    if (!getBlackWhite(&black, &white)) {
        return TCOLOR_BLACK_U32;
    }
    return black;
}

JUTColor J2DPictureEx::getWhite() const
{
    JUTColor black, white;
    if (!getBlackWhite(&black, &white)) {
        return TCOLOR_WHITE_U32;
    }
    return white;
}

void J2DPictureEx::setAlpha(u8 alpha)
{
    mAlpha = alpha;
    if (mMaterial == nullptr) {
        return;
    }
    if (mMaterial->getColorBlock() == nullptr) {
        return;
    }
    mMaterial->getColorBlock()->mColors[0].a = alpha;
}

void J2DPictureEx::setCullBack(_GXCullMode cullMode)
{
    mCullMode = cullMode;
    if (mMaterial != nullptr) {
        mMaterial->mColorBlock.mCullMode = cullMode;
    }
    J2DPane::setCullBack(cullMode);
}

void J2DPictureEx::rewriteAlpha()
{
    if (mMaterial == nullptr) {
        return;
    }
    mAlpha = mMaterial->mColorBlock.mColors[0].a;
}

bool J2DPictureEx::isUsed(const ResTIMG* resource)
{
    if (mMaterial != nullptr && mMaterial->mTevBlock != nullptr) {
        for (u32 i = 0; i < 8; i++) {
            JUTTexture* texture = mMaterial->mTevBlock->getTexture(i);
            if (texture != nullptr && texture->mTexInfo == resource) {
                return true;
            }
        }
    }
    return J2DPane::isUsed(resource);
}

void J2DPictureEx::setAnimation(J2DAnmColor* animation)
{
    if (mMaterial != nullptr) {
        mMaterial->setAnimation(animation);
    }
}

void J2DPictureEx::setAnimation(J2DAnmTextureSRTKey* animation)
{
    if (mMaterial != nullptr) {
        mMaterial->setAnimation(animation);
    }
}

void J2DPictureEx::setAnimation(J2DAnmTexPattern* animation)
{
    if (mMaterial != nullptr) {
        mMaterial->setAnimation(animation);
    }
}

void J2DPictureEx::setAnimation(J2DAnmTevRegKey* animation)
{
    if (mMaterial != nullptr) {
        mMaterial->setAnimation(animation);
    }
}

void J2DPictureEx::setAnimation(J2DAnmVisibilityFull* animation) { mAnmVisibility = animation; }

void J2DPictureEx::setAnimation(J2DAnmVtxColor* animation)
{
    mAnmVtxColor = animation;
    _1A4         = 0;
    if (animation != nullptr) {
        u32 tableNum = animation->getAnmTableNum(0);
        for (u8 a = 0; a < 4; a++) {

            if (_170[a] == 0xFFFF) continue;
            
            for (u16 b = 0; b < tableNum; b++) {
                J3DAnmVtxColorIndexData* data = animation->getAnmVtxColorIndexData(0, b);
                u16 *idx = &animation->getVtxColorIndexPointer(0)[(u32)data->mData];
                for (u16 c = 0; c < data->mNum; c++) {
                    if (idx[c] == _170[a]) {
                        mAnmVtxColor = animation;
                        _1A4 |= 1 << a;
                        goto skip_loop2;
                    }
                }
            }
skip_loop2:;
        }
    }

    if (_1A4 == 0) {
        mAnmVtxColor = nullptr;
    }
}

const J2DAnmTransform* J2DPictureEx::animationPane(const J2DAnmTransform* animation)
{
    if (mAnmVisibility && mMaterialNum != 0xFFFF) {
        u8 vis;
        mAnmVisibility->getVisibility(mMaterialNum, &vis);
        if (vis) {
            show();
        } else {
            hide();
        }
    }

    if (mAnmVtxColor) {
        u32 num0 = mAnmVtxColor->getAnmTableNum(0);
        for (u8 i = 0; i < 4; i++) {
            if (_1A4 & (1 << i)) {
                // inline?
                for (u16 j = 0; j < num0; j++) {
                    J3DAnmVtxColorIndexData* data = mAnmVtxColor->getAnmVtxColorIndexData(0, j);
                    u16 *colorPtr = &mAnmVtxColor->getVtxColorIndexPointer(0)[(u32)data->mData];
                    for (u16 k = 0; k < data->mNum; k++) {
                        if (_170[i] == colorPtr[k]) {
                            mAnmVtxColor->getColor(0, j, &mCornerColors[i]);
                            goto next_color;
                        }
                    }
                }
            }
        next_color:;
        }
    }

    J2DPane::animationPane(animation);
}

u8 J2DPictureEx::getUsableTlut(u8 id)
{
    u8 usedTexFlags = 0;
    u32 texNum      = mMaterial->getTexGenBlock()->getTexGenNum();
    for (u8 i = 0; i < texNum; i++) {
        JUTTexture* texture = mMaterial->getTevBlock()->getTexture(i);
        if (i != id && texture != nullptr) {
            const ResTIMG* img = texture->getTexInfo();

            if (img != nullptr && img->mPaletteFormat != 0) {
                int name   = texture->getTlutName();
                int tlutID = name >= GX_BIGTLUT0 ? GX_BIGTLUT0 : GX_TLUT0;

                u8 diffID = name - tlutID;
                if (diffID < 8) {
                    usedTexFlags |= (1 << diffID);
                }
            }
        }
    }

    for (u8 i = 0; i < 8; i++) {
        if (!(usedTexFlags & (1 << i))) {
            return i;
        }
    }

    return 0;
}

