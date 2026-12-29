/* identical to G4SE01_sub_020285C8 (matched), with its names changed by decompdecomp */
typedef struct {u16 x,y;u16 tile:10,flags:6;} Obj;
void G4SP01_sub_02027828(u32 *out,Obj *obj,u8 i){int t;out[0]=0x2030000+32*obj->tile;if(i<8){out[1]=0x6010000+i*64;obj->tile=i*2;}else{i-=8;out[1]=0x6013800+i*64;obj->tile=i*2+448;}}
