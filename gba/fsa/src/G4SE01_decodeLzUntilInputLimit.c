/* Leave the current flag pending if the input ends partway through a token. */
void G4SE01_decodeLzUntilInputLimit(int inputLimit)
{
    int length, copyPos, i;

    while (gLzOutputPos < gLzOutputSize) {
        if (!gLzFlagMask) {
            if (gLzInputPos >= inputLimit)
                return;
            gLzFlags = gLzInput[gLzInputPos++];
            gLzFlagMask = LZ_FIRST_FLAG;
        }

        if (gLzFlags & gLzFlagMask) {
            if (gLzInputPos >= inputLimit)
                return;
            gLzOutput[gLzOutputPos++] = gLzInput[gLzInputPos++];
        } else {
            if (gLzInputPos >= inputLimit - 1)
                return;
            length = gLzInput[gLzInputPos];
            length <<= 8;
            length |= gLzInput[gLzInputPos + 1];
            copyPos = gLzOutputPos - (length & LZ_DISTANCE_MASK) - 1;
            length >>= LZ_DISTANCE_BITS;
            if (!length) {
                if (gLzInputPos >= inputLimit - 2)
                    return;
                gLzInputPos += 2;
                length = gLzInput[gLzInputPos++] + LZ_LONG_LENGTH_BIAS;
            } else {
                gLzInputPos += 2;
                length += LZ_SHORT_LENGTH_BIAS;
            }
            for (i = 0; i < length; i++) {
                gLzOutput[gLzOutputPos++] = gLzOutput[copyPos++];
            }
        }
        gLzFlagMask >>= 1;
    }
}
