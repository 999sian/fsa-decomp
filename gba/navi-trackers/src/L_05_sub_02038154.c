/* identical to L_01_sub_020380B0 (matched), with its names changed by decompdecomp */
typedef struct {u8 pad[0x724];u32 tiles[256];} TileMap;
extern TileMap D_03003080;
void L_05_sub_02038154(u8 i){L_05_sub_0203AA58((void*)(0x600a000+D_03003080.tiles[i]*32),(void*)0x6010200,8);L_05_sub_0203AA58((void*)(0x600a200+D_03003080.tiles[i]*32),(void*)0x6010600,8);}
extern u8 D_0203AD65[],D_0203AD6D[];
void L_01_sub_02038100(u16 *p){if(++p[18]>=D_0203AD65[p[20]]){p[18]=0;if(++p[20]>7)p[20]=0;p[19]=D_0203AD6D[p[20]];}}
void L_01_sub_02038148(void){}
extern u8 D_0203ADC1[],D_03002D40[];
int L_01_sub_02038294(u16 off,u8 i){u8 *p=D_03002D40+50+i;if((u16)(*p-25)>4)return 0;*p+=41;*(u16*)(0x600b000+off)=0xf100|D_0203ADC1[*p-46];return 1;}
