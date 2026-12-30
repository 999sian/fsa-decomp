extern const u8 D_020300AB[];
extern u8 gClientState[];
void G4SJ01_sub_0202714C(u8 index)
{
    if (index < 16) {
        u8 value = D_020300AB[index];
        if (value > gClientState[0x39])
            gClientState[0x39] = value;
    }
}
