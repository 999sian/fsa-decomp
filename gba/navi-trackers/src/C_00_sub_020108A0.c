extern void (*D_02028620[])(u16);
extern struct State { u8 pad[0x1e0]; struct { u16 unknown, state; u8 rest[160]; } entries[16]; } D_03003950;
void C_00_sub_020108A0(u16 i) {
    C_00_sub_02025F7C(i, D_02028620[D_03003950.entries[i].state]);
}
