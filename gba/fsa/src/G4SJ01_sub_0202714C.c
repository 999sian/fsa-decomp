extern const u8 D_020300AB[];
extern u8 D_030014F0[];
void G4SJ01_sub_0202714C(u8 index)
{
    if (index < 16) {
        u8 value = D_020300AB[index];
        if (value > D_030014F0[0x39])
            D_030014F0[0x39] = value;
    }
}
