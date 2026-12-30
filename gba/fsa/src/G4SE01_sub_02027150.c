extern const u8 D_0202FCE3[];
extern u8 gClientState[];
void G4SE01_sub_02027150(u8 index)
{
    if (index < 16) {
        u8 value = D_0202FCE3[index];
        if (value > gClientState[0x39])
            gClientState[0x39] = value;
    }
}
