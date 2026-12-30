/* Compute CRC-8 over the low halfword, low byte first and MSB first within each byte. */
u32 G4SP01_ComputeHalfwordCrc8(u32 value)
{
    u32 remainder = 0;
    u32 i;
    u32 bitMask;

    for (i = 2; i; i--) {
        for (bitMask = 0x80; bitMask; bitMask >>= 1) {
            remainder <<= 1;
            if (value & bitMask) {
                if (remainder & CRC8_CARRY) {
                    remainder ^= (CRC8_POLYNOMIAL ^ 1);
                } else {
                    remainder++;
                }
            } else if (remainder & CRC8_CARRY) {
                remainder ^= CRC8_POLYNOMIAL;
            }
        }
        value >>= 8;
    }

    for (i = 0; i < 8; i++) {
        remainder <<= 1;
        if (remainder & CRC8_CARRY) {
            remainder ^= CRC8_POLYNOMIAL;
        }
    }

    i = remainder;
    return i & 0xFF;
}
