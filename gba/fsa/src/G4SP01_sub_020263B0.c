extern const u8 D_0202F1AF[];
extern u8 gClientState[];
void G4SP01_sub_020263B0(u8 index)
{
    if (index < 16) {
        u8 value = D_0202F1AF[index];
        if (value > gClientState[0x39])
            gClientState[0x39] = value;
    }
}
