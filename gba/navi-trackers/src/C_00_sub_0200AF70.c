extern u8 D_0202D133[];
extern u16 *D_0202F3F4[],D_0202E12C[][4],D_0202ED2C[][4];
extern struct MapState {u8 pad[0x1a84];u16 x,y;u8 gap[0x212a-0x1a88];u16 tile;} D_03003950;
u32 C_00_sub_0200AF70(u32 x,u32 y){
 u32 ty,tile,pos=((x>>5)&15)|(((y>>5)&15)<<4);
 tile=(((y-0x2000)>>5)&240);
 tile+=(x>>9);
 {u8 page=D_0202D133[tile];
 tile=D_0202F3F4[page][pos];}
 pos=(x>>4)&31,ty=(y>>4)&31;
 D_03003950.x=pos;
 D_03003950.y=ty;
 pos&=1;
 ty=(ty&1)<<1;
 pos+=ty;
 D_03003950.tile=D_0202E12C[tile][pos];
 pos=((x>>3)&1);
 pos|=((y>>2)&2);
 tile=D_0202ED2C[D_03003950.tile][pos];
 return tile;
}
