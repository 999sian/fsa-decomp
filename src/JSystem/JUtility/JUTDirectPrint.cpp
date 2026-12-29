#include <stdio.h>

#include <dolphin/os.h>
#include "JSystem/JUtility/JUTDirectPrint.h"

JUTDirectPrint *JUTDirectPrint::sDirectPrint;

JUTDirectPrint::JUTDirectPrint()
{
    changeFrameBuffer(nullptr, 0, 0);
    setCharColor(0xff, 0xff, 0xff);
}

JUTDirectPrint *JUTDirectPrint::start()
{
    if (!sDirectPrint) {
        sDirectPrint = new JUTDirectPrint();
    }

    return sDirectPrint;
}

void JUTDirectPrint::erase(int x, int y, int width, int height)
{
    if (!mFramebuffer) {
        return;
    }

    if (400 < mFbWidth)
    {
        x = x << 1;
        width = width << 1;
    }

    if (300 < mFbHeight)
    {
        y = y << 1;
        height = height << 1;
    }

    u16 *pixel = mFrameMemory + mStride * y + x;
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            *pixel = 0x1080;
            pixel = pixel + 1;
        }

        pixel += mStride - width;
    }
}

u8 JUTDirectPrint::sAsciiTable[128] = {
#include "JUTDirectPrint/sAsciiTable.inc"
};

u32 JUTDirectPrint::sFontData[64] = {
#include "JUTDirectPrint/sFontData.inc"
};

u32 JUTDirectPrint::sFontData2[77] = {
#include "JUTDirectPrint/sFontData2.inc"
};

void JUTDirectPrint::drawChar(int position_x, int position_y, int ch)
{
    // Draw a scaled glyph in YCbCr pairs, filtering chroma across adjacent pixels.
    static u32 twiceBit[4] = {
        0x00000000,
        0x00000003,
        0x0000000C,
        0x0000000F
    };

    int glyphIndex = (SecondFontBase <= ch) ? ch - SecondFontBase : ch;
    int bitOffset = (glyphIndex % GlyphsPerWord) * GlyphWidth;
    int rowOffset = (glyphIndex / GlyphsPerWord) * GlyphHeight;

    const u32 *font_data = (SecondFontBase > ch) ? sFontData + rowOffset : sFontData2 + rowOffset;

    int scale_x = (mFbWidth < 400) ? 1 : 2;
    int scale_y = (mFbHeight < 300) ? 1 : 2;

    u16 *pixel = mFrameMemory + mStride * position_y * scale_y + position_x * scale_x;
    for (int y = 0; y < GlyphHeight; y++)
    {
        u32 rowBits = *font_data << bitOffset;
        font_data += 1;

        if (scale_x == 1)
        {
            rowBits = (rowBits & 0xfc000000) >> 1;
        }
        else
        {
            u32 rightPair = twiceBit[(rowBits >> 26) & 3];
            u32 middlePair = twiceBit[(rowBits >> 28) & 3] << 4;
            u32 leftPair = twiceBit[(rowBits >> 30) & 3] << 8;
            rowBits = (rightPair | middlePair | leftPair) << 19;
        }

        for (int x = 0; x < scale_x * GlyphWidth; x += 2)
        {
            u16 packedPixel;

            packedPixel = (((rowBits & 0x40000000) ? mCharColorY : 0) |
                        ((rowBits & 0x80000000) ? mCharColorCb4 : 32) +
                        ((rowBits & 0x40000000) ? mCharColorCb2 : 64) +
                        ((rowBits & 0x20000000) ? mCharColorCb4 : 32));
            pixel[0] = packedPixel;
            if (scale_y > 1)
                pixel[mStride] = packedPixel;

            packedPixel = (((rowBits & 0x20000000) ? mCharColorY : 0) |
                        ((rowBits & 0x40000000) ? mCharColorCr4 : 32) +
                        ((rowBits & 0x20000000) ? mCharColorCr2 : 64) +
                        ((rowBits & 0x10000000) ? mCharColorCr4 : 32));
            pixel[1] = packedPixel;
            if (scale_y > 1)
                pixel[1 + mStride] = packedPixel;

            pixel += 2;
            rowBits <<= 2;

        }

        pixel += mStride * scale_y - GlyphWidth * scale_x;
    }
}

void JUTDirectPrint::changeFrameBuffer(void *fb, u16 width, u16 height)
{
    mFramebuffer = fb;
    mFrameMemory = (u16 *)fb;
    mFbWidth = width;
    mFbHeight = height;
    mStride = ALIGN_NEXT(width, 16);
    mFbSize = (u32)mStride * (u32)mFbHeight * 2;
}

void JUTDirectPrint::printSub(u16 position_x, u16 position_y, const char *format, va_list args,
                              bool clear)
{
    char buffer[256];
    if (!mFrameMemory)
    {
        return;
    }

    int buffer_length = vsnprintf(buffer, ARRAY_SIZE(buffer), format, args);
    u16 x = position_x;
    if (buffer_length > 0)
    {
        if (clear)
        {
            erase(position_x - 6, position_y - 3, (buffer_length + 2) * 6, 0xd);
        }

        char *ptr = buffer;
        for (; 0 < buffer_length; buffer_length--, ptr++)
        {
            int codepoint = sAsciiTable[*ptr & 0x7f];
            if (codepoint == 0xfe)
            {
                position_x = x;
                position_y += 7;
            }
            else if (codepoint == 0xfd)
            {
                s32 current_position = (int)position_x;
                s32 tab = (current_position - x + 0x2f) % 0x30;
                position_x = current_position + 0x30 - tab;
            }
            else
            {
                if (codepoint != 0xff)
                {
                    drawChar(position_x, position_y, codepoint);
                }
                position_x += 6;
            }
        }
    }

    DCStoreRange(mFrameMemory, mFbSize);
}

void JUTDirectPrint::print(u16 position_x, u16 position_y, char const *format, ...)
{
    if (mFrameMemory)
    {
        va_list args;
        va_start(args, format);
        printSub(position_x, position_y, format, args, true);
        va_end(args);
    }
}

void JUTDirectPrint::drawString(u16 position_x, u16 position_y, char *text)
{
    drawString_f(position_x, position_y, "%s", text);
}

void JUTDirectPrint::drawString_f(u16 position_x, u16 position_y, char const *format, ...)
{
    if (mFrameMemory)
    {
        va_list args;
        va_start(args, format);
        printSub(position_x, position_y, format, args, false);
        va_end(args);
    }
}

void JUTDirectPrint::setCharColor(JUtility::TColor color) {
    setCharColor(color.r, color.g, color.b);
}

void JUTDirectPrint::setCharColor(u8 r, u8 g, u8 b)
{
    mCharColor = JUtility::TColor(r, g, b, 0xFF);
    u16 Y = 0.257 * (int)r + 0.504 * (int)g + 0.098 * (int)b + 16;
    u16 Cb = -0.148 * (int)r - 0.291 * (int)g + 0.439 * (int)b + 128;
    u16 Cr = 0.439 * (int)r - 0.368 * (int)g - 0.071 * (int)b + 128;

    mCharColorY = Y << 8;
    mCharColorCb = Cb;
    mCharColorCb2 = Cb / 2;
    mCharColorCb4 = Cb / 4;
    mCharColorCr = Cr;
    mCharColorCr2 = Cr / 2;
    mCharColorCr4 = Cr / 4;
}