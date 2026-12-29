/* identical to G4SJ01_sub_02029340 (matched), with its names changed by decompdecomp */
extern u16 D_03001430[],D_03002EA0[],D_02007000[],D_0203C000[],D_0203E000[],D_0203E002[],D_0203E040[],D_0203E042[];
extern int D_03005B44,D_03005B3C,D_03005B38,D_03005B28,D_03005B34,D_03005B1C;
extern u16 D_03005B18,D_03005B20,D_03005B2C,D_03005B30,D_03005B24,D_03005B40;
#define kind D_03001430
#define loc D_03002EA0
#define map D_02007000
#define U D_03005B44
#define W D_03005B3C
#define D D_03005B38
#define DD D_03005B28
#define E D_03005B34
#define EE D_03005B1C
#define up D_03005B18
#define down D_03005B20
#define left D_03005B2C
#define right D_03005B30
void G4SE01_sub_02029344(void){
u16 n,last;
int i,j,skip;
u16 t,*p;
u32 off;
for(i=0;i<64;i++){loc[i]|=65535;kind[i]|=65535;}
j=0;n=0;last=60;
for(i=0;i<=1023;i++){
t=map[i];
off=(u32)t<<18;
D_0203E000[j]=*(u16*)((u8*)D_0203C000+(off>>15));
p=(u16*)((u8*)D_0203C000+(off>>15));
D_0203E002[j]=p[1];D_0203E040[j]=p[2];D_0203E042[j]=p[3];
if((u16)(t-0x16)<=1){loc[last]=j;kind[last]=t;last-=4;}
else if((u16)(t-0x26)<=1||t==0x36||t==0x37){
loc[n]=j;kind[n]=t;
if(t==0x26){if((j&1024)!=((j-64)&1024))loc[n+1]=j-1088;else loc[n+1]=j-64;}
else if(t==0x27){if((j&1024)!=((j+64)&1024))loc[n+1]=j+1088;else loc[n+1]=j+64;}
else if(t==0x36){if(!(j&31))loc[n+1]=j-994;else loc[n+1]=j-2;}
else{if(!((j+2)&31))loc[n+1]=j+994;else loc[n+1]=j+2;}
kind[n+1]=32;n+=2;
}else if((u16)(t-0x12)<=3||
(u16)(t-0x50)<=2||
(u16)(t-0x21)<=4||
t==0x30||
t==0x10||
(u16)(t-0xaa)<=1||
(u16)(t-0x40)<=4||
(u16)(t-0x45)<=4||
t==0x4e||
t==0x4f||
t==0x99||
t==0x9a||
t==0x76||
t==0x3a||
t==0x3f||
t==0xbf||
t==0xac||
t==0x2||
t==0x3ec||
t==0xb8||
t==0x80||
t==0x81||
(u16)(t-0xdc)<=1||
t==0x1||
(u16)(t-0xea)<=2||
t==0xf9||
t==0x2e0||
t==0x2f0||
t==0x2e2||
t==0x2e3||
t==0x300||
t==0x310||
t==0x302||
t==0x303||
t==0x30a||
t==0x31a||
t==0x30c||
t==0x30d||
t==0x348||
t==0x358||
t==0x34a||
t==0x34b||
t==0x304||
t==0x314||
t==0x306||
t==0x307||
t==0x308||
t==0x318||
t==0x309||
t==0x319||
t==0x330||
t==0x322||
t==0x325||
t==0x326||
t==0x30e||
t==0x31e||
t==0x30f||
t==0x31f||
t==0x3a8||
t==0x3b8||
t==0x3aa||
t==0x3ab||
t==0x390||
t==0x382||
t==0x385||
t==0x386||
t==0x68||
t==0x75||
t==0x6a||
t==0x6b||
t==0xae||
t==0xfa||
t==0x74||
t==0x146||
(u16)(t-0x19c)<=1||
t==0x5f||
t==0x38||
(u16)(t-0x70)<=2){
skip=0;
if((i&256)!=((i-16)&256))U=i-272;else U=i-16;
if(!(i&15))W=i-241;else W=i-1;
if((i&256)!=((i+16)&256))D=i+272;else D=i+16;
if((D&256)!=((D+16)&256))DD=D+272;else DD=D+16;
if(!((i+1)&15))E=i+241;else E=i+1;
if(!((E+1)&15))EE=E+241;else EE=E+1;
up=map[U];down=map[D];left=map[W];right=map[E];D_03005B24=map[DD];D_03005B40=map[EE];
if(t==0x300){if(left!=0x30a)skip++;}
else if(t==0x310){if(left!=0x31a)skip++;}
else if(t==0x302){if(up!=0x30c)skip++;}
else if(t==0x303){if(up!=0x30d)skip++;}
else if(t==0x30a){if(D_03005B40!=0x300)skip++;}
else if(t==0x31a){if(D_03005B40!=0x310)skip++;}
else if(t==0x30c){if(D_03005B24!=0x302)skip++;}
else if(t==0x30d){if(D_03005B24!=0x303)skip++;}
else if(t==0x304){if(left!=0x30a)skip++;}
else if(t==0x314){if(left!=0x31a)skip++;}
else if(t==0x306){if(up!=0x30c)skip++;}
else if(t==0x307){if(up!=0x30d)skip++;}
else if(t==0x308){if(left!=0x30a)skip++;}
else if(t==0x318){if(left!=0x31a)skip++;}
else if(t==0x309){if(up!=0x30c)skip++;}
else if(t==0x319){if(up!=0x30d)skip++;}
else if(t==0x330){if(right!=0x331)skip++;}
else if(t==0x322){if(right!=0x323)skip++;}
else if(t==0x325){if(down!=0x335)skip++;}
else if(t==0x326){if(down!=0x336)skip++;}
else if(t==0x30e){if(left!=0x330)skip++;}
else if(t==0x31e){if(left!=0x322)skip++;}
else if(t==0x30f){if(up!=0x325)skip++;}
else if(t==0x31f){if(up!=0x326)skip++;}
if(skip==0){loc[n]=j;kind[n]=t;n++;}
}
j+=2;if(!(j&31))j+=32;
}
}
