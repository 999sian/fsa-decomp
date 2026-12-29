/* identical to C_00_sub_0200E910 (matched), with its names changed by decompdecomp */
#define PLAYER(i) ((u8 *)0x03002FF0 + (i)*600)
void C_01_sub_02025D28(const void*,void*,u32);
void C_00_sub_0200EBE4(void);
void C_01_sub_0200E910(void){
 u16 *src=(u16*)0x03001472;
 C_01_sub_02025D28(src,src+512,512);
 C_00_sub_0200EBE4();
}
void C_00_sub_0200E8C8(u16 i){
 u8 a=0,b=0;
 u8 *p=PLAYER(i);
 if(p[456]!=8){a=6;b=4;}
 p[456]=b;p[451]=a;p[454]=0;
}
void C_00_sub_0200E86C(u16 i){
 u8 a=12;
 u8 s=PLAYER(i)[456];
 if(s!=9&&s!=12&&s!=4&&s!=10&&s!=1)a=8;
 PLAYER(i)[456]=a;PLAYER(i)[454]=0;
}
void C_00_sub_0200E868(void){}
