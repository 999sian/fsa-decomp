void G4SJ01_CpuFastSet(const void *, void *, u32);
#define NUMBER_PAL ((gPlayerSprites[44] + 6) << 12)
extern struct NumberDisplayState gClientState;
extern u8 gPlayerSprites[];
extern u16 gFixedNumberTilemap[];
extern u32 G4SJ01___udivsi3(u32, u32);
extern u32 G4SJ01___umodsi3(u32, u32);

/* Draw one or two digits at the fixed or computed position, clearing the other display. */
void G4SJ01_DrawNumber(void)
{
    u8 *onesBottom, *fixedOnesBottom;

    if (gClientState.number && !(gClientState.mode & 1))
    {
        if (gClientState.flags & NUMBER_FIXED)
        {
            if (gClientState.number >= 10)
            {
                u32 value = gClientState.number;
                u32 tensOffset;
                u32 onesOffset;
                u8 *tensTop;
                u8 *onesTop;
                tensOffset = ((u16) G4SJ01___udivsi3(value, 10)) * DIGIT_TILE_BYTES;
                tensTop = DIGIT_TOP_TILES + tensOffset;
                onesOffset = ((u16) G4SJ01___umodsi3(value, 10)) * DIGIT_TILE_BYTES;
                onesTop = DIGIT_TOP_TILES + onesOffset;
                G4SJ01_CpuFastSet(tensTop, DIGIT_VRAM(DIGIT_TENS_TOP), 8);
                G4SJ01_CpuFastSet(DIGIT_BOTTOM_TILES + tensOffset, DIGIT_VRAM(DIGIT_TENS_BOTTOM), 8);
                G4SJ01_CpuFastSet(onesTop, DIGIT_VRAM(DIGIT_ONES_TOP), 8);
                fixedOnesBottom = onesTop + DIGIT_ROW_BYTES;
                G4SJ01_CpuFastSet(fixedOnesBottom, DIGIT_VRAM(DIGIT_ONES_BOTTOM), 8);
                G4SJ01_ClearPositionedNumber();
                gFixedNumberTilemap[142] = DIGIT_TENS_TOP;
                gFixedNumberTilemap[174] = DIGIT_TENS_BOTTOM;
                gFixedNumberTilemap[143] = DIGIT_ONES_TOP;
                gFixedNumberTilemap[175] = DIGIT_ONES_BOTTOM;
            }
            else
            {
                u32 onesOffset;
                u8 *onesTop;
                onesOffset = ((u16) G4SJ01___umodsi3(gClientState.number, 10)) * DIGIT_TILE_BYTES;
                onesTop = DIGIT_TOP_TILES + onesOffset;
                G4SJ01_CpuFastSet(onesTop, DIGIT_VRAM(DIGIT_ONES_TOP), 8);
                G4SJ01_CpuFastSet(DIGIT_BOTTOM_TILES + onesOffset, DIGIT_VRAM(DIGIT_ONES_BOTTOM), 8);
                G4SJ01_ClearPositionedNumber();
                gFixedNumberTilemap[142] = 0;
                gFixedNumberTilemap[174] = 0;
                gFixedNumberTilemap[143] = DIGIT_ONES_TOP;
                gFixedNumberTilemap[175] = DIGIT_ONES_BOTTOM;
            }
        }
        else
        {
            if (gClientState.tilePos == NUMBER_POS_UNSET)
            {
                gClientState.tilePos = gClientState.y >> 3;
                if (gClientState.tilePos > 2)
                {
                    gClientState.tilePos -= 2;
                }
                gClientState.tilePos = (gClientState.tilePos * 32) + (gClientState.x >> 3);
            }
            if (gClientState.number >= 10)
            {
                u32 value = gClientState.number;
                u32 tensOffset;
                u32 onesOffset;
                u8 *tensTop;
                u8 *onesTop;
                tensOffset = ((u16) G4SJ01___udivsi3(value, 10)) * DIGIT_TILE_BYTES;
                tensTop = DIGIT_TOP_TILES + tensOffset;
                onesOffset = ((u16) G4SJ01___umodsi3(value, 10)) * DIGIT_TILE_BYTES;
                onesTop = DIGIT_TOP_TILES + onesOffset;
                G4SJ01_CopyRecoloredTile(tensTop, DIGIT_VRAM(DIGIT_TENS_TOP));
                G4SJ01_CopyRecoloredTile(DIGIT_BOTTOM_TILES + tensOffset, DIGIT_VRAM(DIGIT_TENS_BOTTOM));
                G4SJ01_CopyRecoloredTile(onesTop, DIGIT_VRAM(DIGIT_ONES_TOP));
                onesBottom = onesTop + DIGIT_ROW_BYTES;
                G4SJ01_CopyRecoloredTile(onesBottom, DIGIT_VRAM(DIGIT_ONES_BOTTOM));
                G4SJ01_ClearFixedNumber();
                ((u16 *) 0x600a800)[gClientState.tilePos] = NUMBER_PAL | DIGIT_TENS_TOP;
                ((u16 *) 0x600a840)[gClientState.tilePos] = NUMBER_PAL | DIGIT_TENS_BOTTOM;
                ((u16 *) 0x600a802)[gClientState.tilePos] = NUMBER_PAL | DIGIT_ONES_TOP;
                ((u16 *) 0x600a842)[gClientState.tilePos] = NUMBER_PAL | DIGIT_ONES_BOTTOM;
            }
            else
            {
                u32 onesOffset;
                u8 *onesTop;
                onesOffset = ((u16) G4SJ01___umodsi3(gClientState.number, 10)) * DIGIT_TILE_BYTES;
                onesTop = DIGIT_TOP_TILES + onesOffset;
                G4SJ01_CopyRecoloredTile(onesTop, DIGIT_VRAM(DIGIT_ONES_TOP));
                G4SJ01_CopyRecoloredTile(DIGIT_BOTTOM_TILES + onesOffset, DIGIT_VRAM(DIGIT_ONES_BOTTOM));
                G4SJ01_ClearFixedNumber();
                ((u16 *) 0x600a800)[gClientState.tilePos] = 0;
                ((u16 *) 0x600a840)[gClientState.tilePos] = 0;

                ((u16 *) 0x600a802)[gClientState.tilePos] = NUMBER_PAL | DIGIT_ONES_TOP;
                ((u16 *) 0x600a842)[gClientState.tilePos] = NUMBER_PAL | DIGIT_ONES_BOTTOM;
            }
        }
    }
    else
    {
        G4SJ01_ClearFixedNumber();
        G4SJ01_ClearPositionedNumber();
    }
}

#undef NUMBER_PAL
