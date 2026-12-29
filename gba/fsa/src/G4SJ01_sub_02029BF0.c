void G4SJ01_sub_02029BF0(int i, int x, int y) {
    u16 (*tiles)[4]=(u16 (*)[4])0x0203C000;
    ((u16 *)0x02030F80)[i+0] = tiles[x][0];
    ((u16 *)0x02030F80)[i+1] = tiles[x][1];
    ((u16 *)0x02030F80)[i+32] = tiles[x][2];
    ((u16 *)0x02030F80)[i+33] = tiles[x][3];
    ((u16 *)0x02030F80)[i+64] = tiles[y][0];
    ((u16 *)0x02030F80)[i+65] = tiles[y][1];
    ((u16 *)0x02030F80)[i+96] = tiles[y][2];
    ((u16 *)0x02030F80)[i+97] = tiles[y][3];
}
