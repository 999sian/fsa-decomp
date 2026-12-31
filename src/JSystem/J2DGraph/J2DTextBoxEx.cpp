#include "dolphin/gx.h"
#include "dolphin/mtx.h"
#include "JSystem/J2D/J2DMaterial.h"
#include "JSystem/J2D/J2DPrint.h"
#include "JSystem/J2D/J2DPane.h"
#include "JSystem/J2D/J2DTypes.h"
#include "JSystem/JSupport/JSUStream.h"
#include "JSystem/JUtility/JUTFont.h"
#include "JSystem/JUtility/TColor.h"
#include "stdarg.h"
#include "types.h"

// Builds an extended text box from a BLO "TBX" block: reads the pane, binds its material (and the
// material's font), reads layout/colour settings, and copies the initial string into a new buffer
// (unless flag 0x2000000 says not to allocate one).
J2DTextBoxEx::J2DTextBoxEx(J2DPane* parent, JSURandomInputStream* input, u32 flags, J2DMaterial* materials)
{
    J2DTextBoxBlock info;

    mAnmVisibility = nullptr;

    int startPos = input->getPosition();

    J2DScrnBlockHeader header;
    input->read(&header, sizeof(J2DScrnBlockHeader));
    mBloBlockType = header.mBloBlockType;

    int paneHeaderPos = input->getPosition();
    J2DScrnBlockHeader paneHeader;
    input->peek(&paneHeader, sizeof(J2DScrnBlockHeader));
    makePaneExStream(parent, input);
    input->seek(paneHeaderPos + paneHeader.mBlockLength, SEEK_SET);

    input->read(&info, sizeof(J2DTextBoxBlock));
    mAnimVisibilityIndex = info.mAnimPaneIndex;
    mMaterialID          = info.mMaterialNum;
    mMaterial            = nullptr;

    if (mMaterialID != 0xFFFF) {
        mMaterial                    = &materials[mMaterialID];
        materials[mMaterialID].mPane = this;
        rewriteAlpha();

        if (mMaterial) {
            if (mMaterial->getTevBlock() != nullptr) {
                mFont = static_cast<JUTResFont*>(mMaterial->getTevBlock()->getFont());
            }
        }
    }

    mCharSpacing   = info.mCharSpacing;
    mLineSpacing   = info.mLineSpacing;
    mFontSize.x    = info.mFontSizeX;
    mFontSize.y    = info.mFontSizeY;
    mFlags         = (info.mHBind << 2) | info.mVBind;
    mCharColor     = JUTColor(info.mCharColor);
    mGradientColor = JUTColor(info.mGradientColor);
    setConnectParent(info.mDoConnectParent);

    u16 bufferSize = 0;
    if (!(flags & 0x2000000)) {
        bufferSize = info.mTextBoxLength;
        if ((s16)info.mTextBoxLength == -1) {
            bufferSize = info.mMaxReadLength + 1;
        }
    }

    mStringLength = 0;
    mStringPtr    = nullptr;

    if (bufferSize != 0) {
        mStringPtr = new char[bufferSize];
    }

    if (mStringPtr) {
        mStringLength     = bufferSize;
        int maxChars      = (u16)bufferSize - 1;
        u16 copyLength    = info.mMaxReadLength;

        if (maxChars < copyLength) {
            copyLength = (u16)maxChars;
        }

        input->peek(mStringPtr, copyLength);
        mStringPtr[copyLength] = 0;
    }

    input->skip(info.mMaxReadLength);
    input->seek(startPos + header.mBlockLength, SEEK_SET);

    mOffsetX         = 0.0f;
    mOffsetY         = 0.0f;
    mIsTextFontOwned = false;
    _140             = 0;
}

J2DTextBoxEx::~J2DTextBoxEx()
{
    if (_140) {
        delete mMaterial;
    }
}

// Draws the text box's string with its material's font and colors at (x, y) under mtx,
// applying the pane's alpha either per vertex or through the material color.
void J2DTextBoxEx::drawSelf(f32 x, f32 y, Mtx* mtx)
{
    Mtx drawMtx;

    JUTFont* font = nullptr;
    if (mMaterial && mMaterial->getTevBlock()) {
        font = mMaterial->getTevBlock()->getFont();
    }

    J2DPrint print(font, (int)mCharSpacing, (int)mLineSpacing, mCharColor, mGradientColor, mBlack, mWhite);
    print.setFontSize((int)mFontSize.x, (int)mFontSize.y);

    if (mMaterial) {
        mMaterial->setGX();
        PSMTXConcat(*mtx, mGlobalMtx, drawMtx);

        GXLoadPosMtxImm(drawMtx, GX_PNMTX0);
        GXClearVtxDesc();
        GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
        GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
        GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);

        print.locate(x + mBounds.i.x, y + mBounds.i.y);

        if (mMaterial->isVisible() && mStringPtr) {
            u8 alpha = 255;

            if (mMaterial->getColorBlock()->getColorChan(1)->getMatSrc() == GX_SRC_VTX) {
                if (mMaterial->getMaterialAlphaCalc() == 1) {
                    alpha = mColorAlpha;
                }
            } else if (mIsInfluencedAlpha) {
                GXSetChanMatColor(GX_ALPHA0, JUTColor(mColorAlpha));
            }

            print.printReturn(mStringPtr, (int)(mBounds.getWidth() + 0.0001f), (int)mBounds.getHeight(), getHBinding(), getVBinding(),
                              mOffsetX, mOffsetY, alpha);
        }
    }
}

// Draw the text at (x, y), then reset the TEV swap tables, indirect stages and position matrix.
void J2DTextBoxEx::draw(f32 x, f32 y)
{
    Mtx identity;

    if (isVisible()) {
        JUTFont* font = nullptr;
        if (mMaterial && mMaterial->getTevBlock()) {
            font = mMaterial->getTevBlock()->getFont();
        }

        J2DPrint print(font, mCharSpacing, mLineSpacing, mCharColor, mGradientColor, mBlack, mWhite);
        print.setFontSize(mFontSize.x, mFontSize.y);
        mColorAlpha = mAlpha;

        if (mMaterial) {
            mMaterial->setGX();
            makeMatrix(x, y, 0.0f, 0.0f);

            GXLoadPosMtxImm(mPositionMtx, GX_PNMTX0);
            GXSetCurrentMtx(GX_PNMTX0);

            if (!mMaterial->isVisible()) {
                return;
            }

            GXClearVtxDesc();
            GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
            GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
            GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);

            if (mStringPtr) {
                u8 alpha = 255;
                if (mMaterial->getMaterialAlphaCalc() == 1) {
                    alpha = mColorAlpha;
                }

                print.print(0.0f, 0.0f, alpha, "%s", mStringPtr);
            }

            for (int table = 0; table < GX_MAX_TEVSWAP; table++) {
                GXSetTevSwapModeTable((GXTevSwapSel)table, GX_CH_RED, GX_CH_GREEN, GX_CH_BLUE, GX_CH_ALPHA);
            }

            GXSetNumIndStages(0);

            for (int stage = 0; stage < GX_MAX_TEVSTAGE; stage++) {
                GXSetTevDirect((GXTevStageID)stage);
            }

            PSMTXIdentity(identity);
            GXLoadPosMtxImm(identity, GX_PNMTX0);
        }
    }
}

void J2DTextBoxEx::draw(f32 x, f32 y, f32 width, J2DTextBoxHBinding horizontalBinding)
{
    // Draw wrapped text within the supplied width, then reset the TEV stages and position matrix.
    Mtx identity;

    if (isVisible()) {
        JUTFont* font = nullptr;
        if (mMaterial && mMaterial->getTevBlock()) {
            font = mMaterial->getTevBlock()->getFont();
        }

        J2DPrint print(font, mCharSpacing, mLineSpacing, mCharColor, mGradientColor, mBlack, mWhite);
        print.setFontSize(mFontSize.x, mFontSize.y);
        mColorAlpha = mAlpha;

        if (mMaterial) {
            mMaterial->setGX();
            makeMatrix(x, y, 0.0f, 0.0f);

            GXLoadPosMtxImm(mPositionMtx, GX_PNMTX0);
            GXSetCurrentMtx(GX_PNMTX0);

            if (!mMaterial->isVisible()) {
                return;
            }

            GXClearVtxDesc();
            GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
            GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
            GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);

            if (mStringPtr) {
                u8 alpha = 255;
                if (mMaterial->getMaterialAlphaCalc() == 1) {
                    alpha = mColorAlpha;
                }

                print.printReturn(mStringPtr, width, 0.0f, horizontalBinding, J2DVBIND_Top, 0.0f, -mFontSize.y, alpha);
            }

            for (int i = 0; i < GX_MAX_TEVSWAP; i++) {
                GXSetTevSwapModeTable((GXTevSwapSel)i, GX_CH_RED, GX_CH_GREEN, GX_CH_BLUE, GX_CH_ALPHA);
            }

            GXSetNumIndStages(0);

            for (int i = 0; i < GX_MAX_TEVSTAGE; i++) {
                GXSetTevDirect((GXTevStageID)i);
            }

            PSMTXIdentity(identity);
            GXLoadPosMtxImm(identity, GX_PNMTX0);
        }
    }
}

void J2DTextBoxEx::setFont(JUTFont* font)
{
    if (font && mMaterial && mMaterial->getTevBlock()) {
        mMaterial->getTevBlock()->setFont(font);
        //mFont = font;
    }
}

JUTFont* J2DTextBoxEx::getFont() const
{
    if (mMaterial && mMaterial->getTevBlock()) {
        return mMaterial->getTevBlock()->getFont();
    }

    return nullptr;
}

void J2DTextBoxEx::setTevOrder(bool doBeyondStage0)
{
    u16 tevInfo[2];
    if (!doBeyondStage0) {
        tevInfo[0] = 4;
        tevInfo[1] = 0xffff;
    } else {
        tevInfo[0] = 0xff;
        tevInfo[1] = 0xff04;
    }
    for (u8 i = 0; i < 2; i++) {
        if ((u8)mMaterial->getTevBlock()->getMaxStage() > i) {
            J2DTevOrderInfo info;
            info.mTexCoord       = (tevInfo[i]) >> 8;
            info.mTexMap         = (tevInfo[i]) >> 8;
            info.mColor          = tevInfo[i] & 0xff;
            J2DTevOrder tevOrder = info;
            mMaterial->getTevBlock()->setTevOrder(i, tevOrder);
        }
    }
}

void J2DTextBoxEx::setTevStage(bool doBeyondStage0)
{
    J2DTevStage* stage = mMaterial->getTevBlock()->getTevStage(GX_TEVSTAGE0);
    if (!doBeyondStage0) {
        setStage(stage, STAGE_0);
    } else {
        setStage(stage, STAGE_1);
        setStage(mMaterial->getTevBlock()->getTevStage(GX_TEVSTAGE1), STAGE_2);
    }
}

void J2DTextBoxEx::setStage(J2DTevStage* stage, J2DTextBoxEx::stage_enum stageNum)
{
    const u8 tevColors[3][4] = {
        { 0x0F, 0x08, 0x0A, 0x0F },
        { 0x02, 0x04, 0x08, 0x0F },
        { 0x0F, 0x0A, 0x00, 0x0F },
    };
    const u8 tevAlpha[3][4] = {
        { 0x07, 0x04, 0x05, 0x07 },
        { 0x01, 0x02, 0x04, 0x07 },
        { 0x07, 0x05, 0x00, 0x07 },
    };

    const u8 tevColorOps[3][5] = {
        { 0x00, 0x00, 0x00, 0x01, 0x00 },
        { 0x00, 0x00, 0x00, 0x01, 0x00 },
        { 0x00, 0x00, 0x00, 0x01, 0x00 },
    };

    const u8 tevAlphaOps[3][5] = {
        { 0x00, 0x00, 0x00, 0x01, 0x00 },
        { 0x00, 0x00, 0x00, 0x01, 0x00 },
        { 0x00, 0x00, 0x00, 0x01, 0x00 },
    };

    stage->setTevColorAB(tevColors[stageNum][0], tevColors[stageNum][1]);
    stage->setTevColorCD(tevColors[stageNum][2], tevColors[stageNum][3]);
    stage->setTevColorOp(tevColorOps[stageNum][0], tevColorOps[stageNum][1], tevColorOps[stageNum][2], tevColorOps[stageNum][3],
                         tevColorOps[stageNum][4]);
    stage->setAlphaABCD(tevAlpha[stageNum][0], tevAlpha[stageNum][1], tevAlpha[stageNum][2], tevAlpha[stageNum][3]);
    stage->setTevAlphaOp(tevAlphaOps[stageNum][0], tevAlphaOps[stageNum][1], tevAlphaOps[stageNum][2], tevAlphaOps[stageNum][3],
                         tevAlphaOps[stageNum][4]);
}

bool J2DTextBoxEx::setBlack(JUTColor black)
{
    JUTColor currBlack;
    JUTColor currWhite;

    if (!getBlackWhite(&currBlack, &currWhite)) {
        return false;
    }

    setBlackWhite(black, currWhite);
}

bool J2DTextBoxEx::setWhite(JUTColor white)
{
    JUTColor currBlack;
    JUTColor currWhite;

    if (!getBlackWhite(&currBlack, &currWhite)) {
        return false;
    }

    setBlackWhite(currBlack, white);
}

// Remap glyph colors between black and white using a second TEV stage only for custom endpoints.
bool J2DTextBoxEx::setBlackWhite(JUTColor black, JUTColor white)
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

    bool useColorRemap = false;
    if (black != TCOLOR_BLACK_U32 || white != TCOLOR_WHITE_U32) {
        useColorRemap = true;
    }

    mMaterial->getTevBlock()->setTevStageNum(useColorRemap ? 2 : 1);
    setTevOrder(useColorRemap);
    setTevStage(useColorRemap);

    if (useColorRemap) {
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

bool J2DTextBoxEx::getBlackWhite(JUTColor* outBlack, JUTColor* outWhite) const
{
    if (mMaterial == nullptr) {
        return false;
    }
    if (mMaterial->mTevBlock == nullptr) {
        return false;
    }
    bool tevStageNum = mMaterial->getTevBlock()->getTevStageNum() != 1;
    *outBlack        = TCOLOR_BLACK_U32;
    *outWhite        = TCOLOR_WHITE_U32;
    if (tevStageNum > 0) {
        J2DGXColorS10 tevBlack, tevWhite;
        tevBlack  = *mMaterial->getTevBlock()->getTevColor(0);
        tevWhite  = *mMaterial->getTevBlock()->getTevColor(1);
        *outBlack = JUTColor(((u8)tevBlack.r << 0x18) | ((u8)tevBlack.g << 0x10) | ((u8)tevBlack.b << 8) | (u8)tevBlack.a);
        *outWhite = JUTColor(((u8)tevWhite.r << 0x18) | ((u8)tevWhite.g << 0x10) | ((u8)tevWhite.b << 8) | (u8)tevWhite.a);
    }
    return true;
}

bool J2DTextBoxEx::isSetBlackWhite(JUTColor black, JUTColor white) const
{
    if (black == 0 && white == 0xFFFFFFFF) {
        return true;
    }

    mMaterial->getTevBlock()->getTevStageNum();
    if ((u8)mMaterial->getTevBlock()->getMaxStage() == 1) {
        return false;
    }
    return true;
}

JUTColor J2DTextBoxEx::getBlack() const
{
    JUTColor black, white;
    if (!getBlackWhite(&black, &white)) {
        return TCOLOR_BLACK_U32;
    }
    return black;
}

JUTColor J2DTextBoxEx::getWhite() const
{
    JUTColor black, white;
    if (!getBlackWhite(&black, &white)) {
        return TCOLOR_WHITE_U32;
    }
    return white;
}

void J2DTextBoxEx::setAlpha(u8 alpha)
{
    mAlpha = alpha;
    if (!mMaterial) {
        return;
    }
    J2DColorBlock* color = &mMaterial->mColorBlock;
    if (!color) {
        return;
    }
    color->mColors[0].a = alpha;
}

void J2DTextBoxEx::setCullBack(_GXCullMode cull)
{
    mCullMode = cull;
    if (mMaterial) {
        mMaterial->mColorBlock.mCullMode = cull;
    }
    J2DPane::setCullBack(cull);
}

void J2DTextBoxEx::rewriteAlpha()
{
    if (!mMaterial) {
        return;
    }
    mAlpha = mMaterial->mColorBlock.mColors[0].a;
}

bool J2DTextBoxEx::isUsed(const ResFONT* font)
{
    if (getFont() && getFont()->getResFont() == font) {
        return true;
    }
    return J2DPane::isUsed(font);
}

void J2DTextBoxEx::setAnimation(J2DAnmColor* anim)
{
    if (mMaterial) {
        mMaterial->setAnimation(anim);
    }
}

void J2DTextBoxEx::setAnimation(J2DAnmTextureSRTKey* anim)
{
    if (mMaterial) {
        mMaterial->setAnimation(anim);
    }
}

void J2DTextBoxEx::setAnimation(J2DAnmTexPattern* anim)
{
    if (mMaterial) {
        mMaterial->setAnimation(anim);
    }
}

void J2DTextBoxEx::setAnimation(J2DAnmTevRegKey* anim)
{
    if (mMaterial) {
        mMaterial->setAnimation(anim);
    }
}

void J2DTextBoxEx::setAnimation(J2DAnmVisibilityFull* anim) { mAnmVisibility = anim; }

const J2DAnmTransform* J2DTextBoxEx::animationPane(const J2DAnmTransform* anm)
{
    if (mAnmVisibility && mAnimVisibilityIndex != 0xFFFF) {
        u8 data[16];
        mAnmVisibility->getVisibility(mAnimVisibilityIndex, data);
        if (data[0]) {
            show();
        } else {
            hide();
        }
    }
    J2DPane::animationPane(anm);
}
