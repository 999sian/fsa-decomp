#include "dolphin/gx.h"
#include "dolphin/mtx.h"
#include "JSystem/J2D/J2DMaterial.h"
#include "JSystem/JGeometry.h"
#include "JSystem/JUtility/JUTTexture.h"
#include "JSystem/JUtility/TColor.h"
#include "JSystem/JUtility/JUTResource.h"
#include "types.h"

// Initialize an empty window with white contents and no textures.
J2DWindow::J2DWindow()
    : J2DPane()
    , mFrameTextureA(nullptr)
    , mFrameTextureB(nullptr)
    , mFrameTextureC(nullptr)
    , mFrameTextureD(nullptr)
    , mContentsTexture(nullptr)
    , mPalette(nullptr)
{
    mWrapFlags = 0;
    setContentsColor(TCOLOR_WHITE_U32);
    mBlack = TCOLOR_BLACK_U32;
    mWhite = TCOLOR_WHITE_U32;
}

J2DWindow::J2DWindow(J2DPane* parent, JSURandomInputStream* input, JKRArchive* archive)
    : J2DPane()
    , mFrameTextureA(nullptr)
    , mFrameTextureB(nullptr)
    , mFrameTextureC(nullptr)
    , mFrameTextureD(nullptr)
    , mContentsTexture(nullptr)
    , mPalette(nullptr)
{
    private_readStream(parent, input, archive);
}

// Load the window pane and its frame and contents textures from the material table.
J2DWindow::J2DWindow(J2DPane* parent, JSURandomInputStream* input, J2DMaterial* materialList)
    : mFrameTextureA(nullptr)
    , mFrameTextureB(nullptr)
    , mFrameTextureC(nullptr)
    , mFrameTextureD(nullptr)
    , mContentsTexture(nullptr)
    , mPalette(nullptr)
{
    u32 windowBlockHeader[2];
    u32 windowBlockStart = input->getPosition();
    input->read(windowBlockHeader, 8);

    mBloBlockType = 'WIN1';

    u32 paneBlockStart = input->getPosition();
    int paneBlockHeader[2];
    input->peek(paneBlockHeader, 8);
    makePaneExStream(parent, input);
    input->seek(paneBlockStart + paneBlockHeader[1], SEEK_SET);

    J2DWindowData data;
    input->read(&data, sizeof(J2DWindowData));

    JUTColor* contentsColors[4] = {
        &mContentsColorA,
        &mContentsColorB,
        &mContentsColorC,
        &mContentsColorD,
    };

    u16 frameMaterialIds[4];
    J2DMaterial* frameMaterials[4];
    for (int i = 0; i < 4; i++) {
        frameMaterialIds[i] = data.mContentIds[i];
        frameMaterials[i]   = nullptr;
        if (frameMaterialIds[i] != 0xFFFF) {
            frameMaterials[i] = &materialList[frameMaterialIds[i]];
        }
        *contentsColors[i] = JUTColor(data.mContentColors[i]);
    }

    mWrapFlags = data._18;
    mWindowArea.set(data.mMinX, data.mMinY, data.mMinX + data.mOffsetX, data.mMinY + data.mOffsetY);

    u16 contentsMaterialId           = data.mParentId;
    J2DMaterial* contentsMaterial = nullptr;
    if (contentsMaterialId != 0xFFFF) {
        contentsMaterial = &materialList[contentsMaterialId];
    }

    input->seek(windowBlockStart + windowBlockHeader[1], SEEK_SET);
    if (frameMaterials[0]) {
        mAlpha = frameMaterials[0]->getColorBlock()->getMatColor(0)->a;
    }

    mBlack = JUTColor(TCOLOR_BLACK_U32);
    mWhite = JUTColor(TCOLOR_WHITE_U32);

    if (frameMaterials[0] && frameMaterials[0]->getTevBlock()) {
        if (frameMaterials[0]->getTevBlock()->getTevStageNum() != 1) {
            J2DGXColorS10* black = frameMaterials[0]->getTevBlock()->getTevColor(0);
            s16 blackr           = black->r;
            s16 blackg           = black->g;
            s16 blackb           = black->b;
            s16 blacka           = black->a;
            J2DGXColorS10* white = frameMaterials[0]->getTevBlock()->getTevColor(1);
            s16 whiter           = white->r;
            s16 whiteg           = white->g;
            s16 whiteb           = white->b;
            s16 whitea           = white->a;
            mBlack               = JUTColor((((u8)blackr) << 24) | (((u8)blackg) << 16) | (((u8)blackb) << 8) | ((u8)blacka));
            mWhite               = JUTColor((((u8)whiter) << 24) | (((u8)whiteg) << 16) | (((u8)whiteb) << 8) | ((u8)whitea));
        }
    }

    JUTTexture** frameTextureSlots[4] = {
        &mFrameTextureA,
        &mFrameTextureB,
        &mFrameTextureC,
        &mFrameTextureD,
    };

    for (u32 i = 0; i < 4; i++) {
        if (frameMaterials[i] && frameMaterials[i]->getTevBlock()) {
            JUTTexture* texture = frameMaterials[i]->getTevBlock()->getTexture(0);
            if (texture) {
                *frameTextureSlots[i] = texture;
                frameMaterials[i]->getTevBlock()->setUndeleteFlag(~0x1);
            }
        }
    }

    mContentsTexture = nullptr;
    if (contentsMaterial && contentsMaterial->getTevBlock()) {
        JUTTexture* texture = contentsMaterial->getTevBlock()->getTexture(0);
        if (texture) {
            mContentsTexture = texture;
            contentsMaterial->getTevBlock()->setUndeleteFlag(0xfe);
        }
    }
    initinfo2();
}

/**
 * Reads a window from a BLO file's block: the pane, the contents area, the textures of the frame's four
 * corners, the palette, the contents' corner colors and, when the block has them, the contents texture and the
 * black and white colors. Leaves the stream at the end of the block.
 */
void J2DWindow::private_readStream(J2DPane* parent, JSURandomInputStream* input, JKRArchive* archive)
{
    int blockStart = input->getPosition();
    u32 blockHeader[2]; // type, size
    input->read(blockHeader, 8);
    mBloBlockType = blockHeader[0];
    makePaneStream(parent, input);
    JUTResReference resRef; // unused
    u8 fieldsLeft = input->readU8();
    f32 x0        = input->read16b();
    f32 y0        = input->read16b();
    f32 x1        = x0 + input->read16b();
    f32 y1        = y0 + input->read16b();
    mWindowArea.set(x0, y0, x1, y1);
    ResTIMG* timg = (ResTIMG*)getPointer(input, 'TIMG', archive);
    if (timg) {
        mFrameTextureA = new JUTTexture(timg, 0);
    }
    timg = (ResTIMG*)getPointer(input, 'TIMG', archive);
    if (timg) {
        mFrameTextureB = new JUTTexture(timg, 0);
    }
    timg = (ResTIMG*)getPointer(input, 'TIMG', archive);
    if (timg) {
        mFrameTextureC = new JUTTexture(timg, 0);
    }
    timg = (ResTIMG*)getPointer(input, 'TIMG', archive);
    if (timg) {
        mFrameTextureD = new JUTTexture(timg, 0);
    }
    ResTLUT* tlut = (ResTLUT*)getPointer(input, 'TLUT', archive);
    if (tlut) {
        mPalette = new JUTPalette(GX_TLUT0, tlut);
    }
    mWrapFlags = input->read8b();
    mContentsColorA.set(input->read32b());
    mContentsColorB.set(input->read32b());
    mContentsColorC.set(input->read32b());
    mContentsColorD.set(input->read32b());
    fieldsLeft -= 14; // the fields every window has, read above
    mContentsTexture = nullptr;
    if (fieldsLeft != 0) {
        timg = (ResTIMG*)getPointer(input, 'TIMG', archive);
        if (timg) {
            mContentsTexture = new JUTTexture(timg, 0);
        }
        fieldsLeft--;
    }
    mBlack = JUTColor(0);
    mWhite = JUTColor(0xFFFFFFFF);
    if (fieldsLeft != 0) {
        mBlack = JUTColor(input->readU32());
        fieldsLeft--;
    }
    if (fieldsLeft != 0) {
        mWhite = JUTColor(input->readU32());
    }
    input->seek(blockStart + blockHeader[1], SEEK_SET);
    initinfo2();
}

// Computes the window's minimum frame dimensions and flags which corner textures differ from
// the previously bound texture during drawing (top-left -> top-right -> bottom-right -> bottom-left).
void J2DWindow::initinfo2()
{
    if (mFrameTextureA && mFrameTextureB && mFrameTextureC && mFrameTextureD) {
        mMinWidth  = mFrameTextureA->getWidth() + mFrameTextureB->getWidth();
        mMinHeight = mFrameTextureA->getHeight() + mFrameTextureC->getHeight();
    } else {
        mMinWidth  = 1;
        mMinHeight = 1;
        return;
    }

    _145 = 0;
    JUTTexture* loadedTexture = mFrameTextureA;
    if (*mFrameTextureB != *loadedTexture) {
        _145 |= LoadTopRightTexture;
        loadedTexture = mFrameTextureB;
    }
    if (*mFrameTextureD != *loadedTexture) {
        _145 |= LoadBottomRightTexture;
        loadedTexture = mFrameTextureD;
    }
    if (*mFrameTextureC != *loadedTexture) {
        _145 |= LoadBottomLeftTexture;
    }
}

J2DWindow::~J2DWindow()
{
    delete mFrameTextureA;
    delete mFrameTextureB;
    delete mFrameTextureC;
    delete mFrameTextureD;
    delete mPalette;
    delete mContentsTexture;
}

void J2DWindow::draw(const JGeometry::TBox2f& inBox)
{
    JGeometry::TBox2f newBox;
    if (mFrameTextureA && mFrameTextureB && mFrameTextureC && mFrameTextureD) {
        newBox.set(mFrameTextureA->getWidth(), mFrameTextureA->getHeight(), inBox.getWidth() - mFrameTextureB->getWidth(),
                   inBox.getHeight() - mFrameTextureC->getHeight());
    } else {
        newBox.set(0.0f, 0.0f, inBox.getWidth(), inBox.getHeight());
    }
    draw(inBox, newBox);
}

// Draws the window contents, then fills the frame with corner textures and stretched edge strips.
void J2DWindow::draw_private(const JGeometry::TBox2f& windowBounds, const JGeometry::TBox2f& localContentsBounds)
{
    JGeometry::TBox2f contentsBounds(localContentsBounds);
    contentsBounds.addPos(windowBounds.i);
    drawContents(contentsBounds);

    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetNumTexGens(1);

    if (mFrameTextureA && mFrameTextureB && mFrameTextureC && mFrameTextureD) {
        f32 left = windowBounds.i.x;
        f32 top = windowBounds.i.y;

        f32 rightEdgeX = windowBounds.f.x - mFrameTextureD->getWidth();
        f32 bottomEdgeY = windowBounds.f.y - mFrameTextureD->getHeight();

        f32 innerLeft = left + mFrameTextureA->getWidth();
        f32 innerTop = top + mFrameTextureA->getHeight();

        drawFrameTexture(mFrameTextureA, left, top, mWrapFlags & FrameFlipTopLeftU, mWrapFlags & FrameFlipTopLeftV, true);

        drawFrameTexture(mFrameTextureB, rightEdgeX, top, mWrapFlags & FrameFlipTopRightU, mWrapFlags & FrameFlipTopRightV, _145 & LoadTopRightTexture);

        u16 topEdgeU;
        if (mWrapFlags & FrameFlipTopRightU) {
            topEdgeU = FrameTexCoordOne;
        } else {
            topEdgeU = 0;
        }
        u16 topEdgeVStart;
        if (mWrapFlags & FrameFlipTopRightV) {
            topEdgeVStart = 0;
        } else {
            topEdgeVStart = FrameTexCoordOne;
        }
        u16 edgeVEnd = topEdgeVStart ^ FrameTexCoordOne;

        drawFrameTexture(mFrameTextureB, innerLeft, top, rightEdgeX - innerLeft, mFrameTextureB->getHeight(), topEdgeU, topEdgeVStart, topEdgeU, edgeVEnd, false);

        drawFrameTexture(mFrameTextureD, rightEdgeX, bottomEdgeY, mWrapFlags & FrameFlipBottomRightU, mWrapFlags & FrameFlipBottomRightV, _145 & LoadBottomRightTexture);

        u16 bottomEdgeU;
        if (mWrapFlags & FrameFlipBottomRightU) {
            bottomEdgeU = FrameTexCoordOne;
        } else {
            bottomEdgeU = 0;
        }
        u16 bottomEdgeVStart;
        if (mWrapFlags & FrameFlipBottomRightV) {
            bottomEdgeVStart = 0;
        } else {
            bottomEdgeVStart = FrameTexCoordOne;
        }
        edgeVEnd = bottomEdgeVStart ^ FrameTexCoordOne;
        drawFrameTexture(mFrameTextureD, innerLeft, bottomEdgeY, rightEdgeX - innerLeft, mFrameTextureD->getHeight(), bottomEdgeU, bottomEdgeVStart, bottomEdgeU, edgeVEnd, false);

        u16 rightEdgeUStart;
        if (mWrapFlags & FrameFlipBottomRightU) {
            rightEdgeUStart = 0;
        } else {
            rightEdgeUStart = FrameTexCoordOne;
        }
        u16 rightEdgeUEnd = rightEdgeUStart ^ FrameTexCoordOne;
        u16 rightEdgeV;
        if (mWrapFlags & FrameFlipBottomRightV) {
            rightEdgeV = FrameTexCoordOne;
        } else {
            rightEdgeV = 0;
        }
        drawFrameTexture(mFrameTextureD, rightEdgeX, innerTop, mFrameTextureD->getWidth(), bottomEdgeY - innerTop, rightEdgeUStart, rightEdgeV, rightEdgeUEnd, rightEdgeV, false);

        drawFrameTexture(mFrameTextureC, left, bottomEdgeY, mWrapFlags & FrameFlipBottomLeftU, mWrapFlags & FrameFlipBottomLeftV, _145 & LoadBottomLeftTexture);

        u16 leftEdgeUStart;
        if (mWrapFlags & FrameFlipBottomLeftU) {
            leftEdgeUStart = 0;
        } else {
            leftEdgeUStart = FrameTexCoordOne;
        }
        u16 leftEdgeUEnd = leftEdgeUStart ^ FrameTexCoordOne;
        u16 leftEdgeV;
        if (mWrapFlags & FrameFlipBottomLeftV) {
            leftEdgeV = FrameTexCoordOne;
        } else {
            leftEdgeV = 0;
        }
        drawFrameTexture(mFrameTextureC, left, innerTop, mFrameTextureC->getWidth(), bottomEdgeY - innerTop, leftEdgeUStart, leftEdgeV, leftEdgeUEnd, leftEdgeV, false);
    }
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetNumTexGens(0);
    GXSetVtxDesc(GX_VA_TEX0, GX_NONE);
}

void J2DWindow::draw(const JGeometry::TBox2f& box0, const JGeometry::TBox2f& box1)
{
    if (box0.getWidth() >= mMinWidth && box0.getHeight() >= mMinHeight && isVisible()) {
        makeMatrix(box0.i.x, box0.i.y, 0.0f, 0.0f);
        GXLoadPosMtxImm(mPositionMtx, GX_PNMTX0);
        GXSetCurrentMtx(0);
        mColorAlpha = mAlpha;
        JGeometry::TBox2f newBox(0.0f, 0.0f, box0.getWidth(), box0.getHeight());
        draw_private(newBox, box1);
        Mtx mtx;
        PSMTXIdentity(mtx);
        GXLoadPosMtxImm(mtx, GX_PNMTX0);
    }
}

void J2DWindow::resize(f32 maxX, f32 maxY)
{
    f32 width  = getWidth();
    f32 height = getHeight();
    J2DPane::resize(maxX, maxY);
    mWindowArea.f.x += maxX - width;
    mWindowArea.f.y += maxY - height;
    for (JSUTreeIterator<J2DPane> it(getFirstChild()); it != getEndChild(); it++) {
        if (it->getTypeID() == J2DPaneType_TextBox && it->isConnectParent()) {
            f32 newX = maxX - width + it->getWidth();
            f32 newY = maxY - height + it->getHeight();
            it->J2DPane::resize(newX, newY);
        }
    }
}

void J2DWindow::setContentsColor(JUTColor colorA, JUTColor colorB, JUTColor colorC, JUTColor colorD)
{
    mContentsColorA.set(colorA);
    mContentsColorB.set(colorB);
    mContentsColorC.set(colorC);
    mContentsColorD.set(colorD);
}

void J2DWindow::drawSelf(f32 offsetX, f32 offsetY)
{
    Mtx mtx;
    PSMTXIdentity(mtx);
    drawSelf(offsetX, offsetY, &mtx);
}

void J2DWindow::drawSelf(f32 offsetX, f32 offsetY, Mtx* mtx)
{
    JGeometry::TBox2f box(mBounds);
    box.addPos(JGeometry::TVec2<f32>(offsetX, offsetY));
    if (box.getWidth() >= mMinWidth && box.getHeight() >= mMinHeight) {
        Mtx posMtx;
        PSMTXConcat(*mtx, mGlobalMtx, posMtx);
        GXLoadPosMtxImm(posMtx, 0);
        draw_private(box, mWindowArea);
    }
    clip(mWindowArea);
}

// Fills the window's content area: a quad with the four corner colours (scaled by the
// pane alpha) when there is no contents texture, otherwise the textured contents.
void J2DWindow::drawContents(const JGeometry::TBox2f& box)
{
    if (box.isValid()) {
        GXSetNumChans(1);
        GXSetNumTexGens(0);
        GXSetNumTevStages(1);
        GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
        if ((mContentsColorA & 0xFF) == 0xFF && (mContentsColorB & 0xFF) == 0xFF && (mContentsColorC & 0xFF) == 0xFF
            && (mContentsColorD & 0xFF) == 0xFF && mColorAlpha == 0xFF) {
            GXSetBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ZERO, GX_LO_SET);
        } else {
            GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_SET);
        }

        GXClearVtxDesc();
        GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
        GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
        GXSetChanCtrl(GX_COLOR0A0, 0, GX_SRC_REG, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
        GXSetNumIndStages(0);
        for (int stage = 0; stage < 16; stage++) {
            GXSetTevDirect(GXTevStageID(stage));
        }

        if (!mContentsTexture) {
            JUTColor topLeft(mContentsColorA);
            JUTColor bottomLeft(mContentsColorC);
            JUTColor topRight(mContentsColorB);
            JUTColor bottomRight(mContentsColorD);
            if (mColorAlpha != 0xFF) {
                topLeft.a = topLeft.a * mColorAlpha / 0xFF;
                bottomLeft.a = bottomLeft.a * mColorAlpha / 0xFF;
                topRight.a = topRight.a * mColorAlpha / 0xFF;
                bottomRight.a = bottomRight.a * mColorAlpha / 0xFF;
            }
            GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
            GXBegin(GX_QUADS, GX_VTXFMT0, 4);
            f32 z = 0.0f;
            GXPosition3f32(box.i.x, box.i.y, z);
            GXColor1u32(topLeft);
            GXPosition3f32(box.f.x, box.i.y, z);
            GXColor1u32(topRight);
            GXPosition3f32(box.f.x, box.f.y, z);
            GXColor1u32(bottomRight);
            GXPosition3f32(box.i.x, box.f.y, z);
            GXColor1u32(bottomLeft);
            GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_S16, 0);
        } else {
            GXClearVtxDesc();
            GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
            GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
            GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
            GXSetNumTexGens(1);
            drawContentsTexture(box.i.x, box.i.y, box.getWidth(), box.getHeight());
        }
    }
}

// Writes one 16-bit texture coordinate pair to the FIFO, reading both values before the first write.
static inline void sendTexCoord(u16 u, u16 v)
{
    u16 texU = u;
    u16 texV = v;
    GXWGFifo.u16 = texU;
    GXWGFifo.u16 = texV;
}

// Draw a frame quad using the UVs at each edge, reusing the bound texture when possible.
void J2DWindow::drawFrameTexture(JUTTexture* texture, f32 left, f32 top, f32 width, f32 height, u16 rightU, u16 bottomV, u16 leftU, u16 topV, bool loadTexture)
{
    f32 right = left + width;
    f32 bottom = top + height;
    if (loadTexture) {
        texture->load(GX_TEXMAP0);
        setTevMode(texture, mBlack, mWhite);
    }

    JUTColor vertexColor(0xFFFFFF00 | mColorAlpha);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);

    f32 z = 0.0f;
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(left, top, z);
    GXColor1u32(vertexColor);
    sendTexCoord(leftU, topV);

    GXPosition3f32(right, top, z);
    GXColor1u32(vertexColor);
    sendTexCoord(rightU, topV);

    GXPosition3f32(right, bottom, z);
    GXColor1u32(vertexColor);
    sendTexCoord(rightU, bottomV);

    GXPosition3f32(left, bottom, z);
    GXColor1u32(vertexColor);
    sendTexCoord(leftU, bottomV);
    GXEnd();
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_S16, 0);
}

void J2DWindow::drawFrameTexture(JUTTexture* texture, f32 x0, f32 y0, bool doInvertU, bool doInvertV, bool doLoad)
{
    drawFrameTexture(texture, x0, y0, texture->getWidth(), texture->getHeight(), doInvertU ? (u16)0 : (u16)0x8000,
                     doInvertV ? (u16)0 : (u16)0x8000, doInvertU ? (u16)0x8000 : (u16)0, doInvertV ? (u16)0x8000 : (u16)0, doLoad);
}

// Draws the window's contents texture as one quad at (x0, y0) of the given size, centred on the
// texture, with the four corner contents colours faded by the window's alpha.
void J2DWindow::drawContentsTexture(f32 x0, f32 y0, f32 xOffset, f32 yOffset)
{
    f32 x1     = x0 + xOffset;
    f32 y1     = y0 + yOffset;
    f32 width  = mContentsTexture->getWidth();
    f32 height = mContentsTexture->getHeight();
    f32 xTex0  = -(xOffset / width - 1.0f) / 2.0f;
    f32 yTex0  = -(yOffset / height - 1.0f) / 2.0f;
    f32 xTex1  = xTex0 + xOffset / width;
    f32 yTex1  = yTex0 + yOffset / height;
    TContentsColor contentsColor;
    getContentsColor(contentsColor);
    if (mColorAlpha != 0xff) {
        contentsColor.mColorA.a = contentsColor.mColorA.a * mColorAlpha / 0xff;
        contentsColor.mColorB.a = contentsColor.mColorB.a * mColorAlpha / 0xff;
        contentsColor.mColorC.a = contentsColor.mColorC.a * mColorAlpha / 0xff;
        contentsColor.mColorD.a = contentsColor.mColorD.a * mColorAlpha / 0xff;
    }
    mContentsTexture->load(GX_TEXMAP0);
    setTevMode(mContentsTexture, 0, 0xffffffff);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_CLR_RGBA, GX_RGBA6, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);

    f32 z = 0.0f;

    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(x0, y0, z);
    GXColor1u32(contentsColor.mColorA);
    GXTexCoord2f32(xTex0, yTex0);

    GXPosition3f32(x1, y0, z);
    GXColor1u32(contentsColor.mColorB);
    GXTexCoord2f32(xTex1, yTex0);

    GXPosition3f32(x1, y1, z);
    GXColor1u32(contentsColor.mColorD);
    GXTexCoord2f32(xTex1, yTex1);

    GXPosition3f32(x0, y1, z);
    GXColor1u32(contentsColor.mColorC);
    GXTexCoord2f32(xTex0, yTex1);

    // Restore the default 2D vertex format.
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_CLR_RGBA, GX_RGBX8, 15);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_S16, 0);
}

// Sets up TEV for drawing a window frame texture: with the default black/white pair the texture is
// just modulated by the vertex color; otherwise it is first mapped between black and white (one stage),
// then modulated by the vertex color (a second stage). Opaque textures get alpha 1 from TEVREG2.
void J2DWindow::setTevMode(JUTTexture* texture, JUTColor black, JUTColor white)
{
    if (black == 0 && white == 0xFFFFFFFF) {
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
        GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_RASC, GX_CC_ZERO);
        if (texture->getTransparency()) {
            GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_RASA, GX_CA_ZERO);
        } else {
            GXSetTevColor(GX_TEVREG2, JUTColor(0xFFFFFFFF));
            GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_A2, GX_CA_RASA, GX_CA_ZERO);
        }
        GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
        GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
        GXSetNumTevStages(1);
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_SET);
    } else {
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
        GXSetTevColor(GX_TEVREG0, black);
        GXSetTevColor(GX_TEVREG1, white);
        GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_C0, GX_CC_C1, GX_CC_TEXC, GX_CC_ZERO);
        if (texture->getTransparency()) {
            GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_A0, GX_CA_A1, GX_CA_TEXA, GX_CA_ZERO);
        } else {
            GXSetTevColor(GX_TEVREG2, JUTColor(0xFFFFFFFF));
            GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_A0, GX_CA_A1, GX_CA_A2, GX_CA_ZERO);
        }
        GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
        GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
        GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
        GXSetTevColorIn(GX_TEVSTAGE1, GX_CC_ZERO, GX_CC_CPREV, GX_CC_RASC, GX_CC_ZERO);
        GXSetTevAlphaIn(GX_TEVSTAGE1, GX_CA_ZERO, GX_CA_APREV, GX_CA_RASA, GX_CA_ZERO);
        GXSetTevColorOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
        GXSetTevAlphaOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
        GXSetNumTevStages(2);
    }
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_SET);
}

JUTTexture* J2DWindow::getFrameTexture(u8 frameMaterialIndex, u8 textureIndex) const
{
    JUTTexture* textures[4] = { mFrameTextureA, mFrameTextureB, mFrameTextureC, mFrameTextureD };
    if (frameMaterialIndex >= 4 || textureIndex != 0) {
        return nullptr;
    }
    return textures[frameMaterialIndex];
}

bool J2DWindow::isUsed(const ResTIMG* resource)
{
    JUTTexture* textures[5] = { mFrameTextureA, mFrameTextureB, mFrameTextureC, mFrameTextureD, mContentsTexture };
    for (u8 i = 0; i < 5; i++) {
        if (textures[i] != nullptr && textures[i]->mTexInfo == resource) {
            return true;
        }
    }
    return J2DPane::isUsed(resource);
}
