extern int __divsi3(int, int) __attribute__((alias("G4SE01_SignedDiv")));
extern int __modsi3(int, int) __attribute__((alias("G4SE01_SignedMod")));
extern u16 gFixedNumberTilemap[], gHudIconTiles[][4];
extern u8 gHudIconPositions[];
extern struct HudDisplayState gClientState;

/* Draw the framed icon, meter and signed counter with leading zeros suppressed.
 */
void G4SE01_DrawHud(void)
{
    int i, remaining, units, needsMinus, hasDigits;
    u16 counterTiles[4];
    for (i = 0; i < 4; i++)
        gFixedNumberTilemap[gHudIconPositions[i]] =
            gHudIconTiles[gClientState.icon][i];
    gFixedNumberTilemap[26] = 0x35b;
    gFixedNumberTilemap[27] = 0x359;
    gFixedNumberTilemap[28] = 0x359;
    gFixedNumberTilemap[29] = 0x75b;
    gFixedNumberTilemap[58] = 0x35a;
    gFixedNumberTilemap[61] = 0x75a;
    gFixedNumberTilemap[90] = 0x35a;
    gFixedNumberTilemap[93] = 0x75a;
    gFixedNumberTilemap[122] = 0xb5b;
    gFixedNumberTilemap[123] = 0xb59;
    gFixedNumberTilemap[124] = 0xb59;
    gFixedNumberTilemap[125] = 0xf5b;
    remaining = gClientState.meterCapacity;
    units = gClientState.meterValue;
    for (i = 0; i < HUD_METER_SLOTS; i++)
    {
        if (remaining)
        {
            switch (units)
            {
            case 0:
                gFixedNumberTilemap[i + 34] = HUD_METER_EMPTY;
                break;
            case 1:
                gFixedNumberTilemap[i + 34] = HUD_METER_QUARTER;
                units = 0;
                break;
            case 2:
                gFixedNumberTilemap[i + 34] = HUD_METER_HALF;
                units = 0;
                break;
            case 3:
                gFixedNumberTilemap[i + 34] = HUD_METER_THREE_QUARTERS;
                units = 0;
                break;
            default:
                gFixedNumberTilemap[34 + i] = HUD_METER_FULL;
                units -= 4;
                break;
            }
            remaining -= 4;
        }
        else
            gFixedNumberTilemap[34 + i] = 0;
    }
    counterTiles[0] = HUD_COUNTER_PREFIX;
    needsMinus = 0;
    if (gClientState.counter > 9999)
        remaining = 9999;
    else if (gClientState.counter < 0)
    {
        needsMinus = 1;
        remaining = -gClientState.counter;
    }
    else
        remaining = gClientState.counter;
    hasDigits = 0;
    units = remaining / 1000;
    remaining = remaining % 1000;
    if (!units && !hasDigits)
        counterTiles[1] = units;
    else
    {
        counterTiles[1] = HUD_DIGIT_ZERO + units;
        hasDigits = 1;
        if (needsMinus)
        {
            counterTiles[0] = HUD_MINUS;
            needsMinus = 0;
        }
    }
    units = remaining / 100;
    remaining = remaining % 100;
    if (!units && !hasDigits)
        counterTiles[2] = units;
    else
    {
        counterTiles[2] = HUD_DIGIT_ZERO + units;
        hasDigits = 1;
        if (needsMinus)
        {
            counterTiles[1] = HUD_MINUS;
            needsMinus = 0;
        }
    }
    units = remaining / 10;
    remaining = remaining % 10;
    if (!units && !hasDigits)
        counterTiles[3] = units;
    else
    {
        hasDigits = 1;
        counterTiles[3] = HUD_DIGIT_ZERO + units;
        if (needsMinus)
        {
            counterTiles[2] = HUD_MINUS;
            needsMinus = 0;
        }
    }
    gFixedNumberTilemap[69] = HUD_DIGIT_ZERO + remaining;
    if (needsMinus)
        counterTiles[3] = HUD_MINUS;
    for (i = 0; i < 4; i++)
        gFixedNumberTilemap[65 + i] = counterTiles[i];
}
