/* identical to G4SE01_sub_0202D07C (matched), with its names changed by decompdecomp */
void G4SJ01_sub_0202EC30(int,int,int);
void G4SJ01_sub_0202ED78(u8,u8,u16);
extern u32 D_020304EC[];
extern s16 D_03000008[];
extern u8 D_03000014[], D_0300001C[], D_03000021,D_03000022,D_03000023;
#define PRIORITY(x) ((x)&0x4000000 ? 2 : (int)(!((x)&0x2000000)))
void G4SJ01_sub_0202D3FC(u16 id){
 u32 a; u16 n;
 u32 v=D_020304EC[id];
 u8 i=(v&0xff0000)>>16;
 int vol;
 a=v;
 vol=128;
 if(D_03000008[i]!=-1){
 u32 b;
 if((a&0x10000000)&&id==D_03000008[i])return;
 b=D_020304EC[D_03000008[i]];
 if(PRIORITY(a)<PRIORITY(b))return;
 if(a==b){
 if(D_0300001C[i]>150)vol=16;
 else D_0300001C[i]++;
 }else D_0300001C[i]=0;
 }
 n=a;
 if(id==3){
 if(D_03000021==1){
 if(D_03000022<70){
 if(D_03000023<3)D_03000023++;
 else vol=16;
 }else {D_03000021=0;D_03000023=0;}
 D_03000022=0;
 }else D_03000021=1;
 }
 G4SJ01_sub_0202EC30(i,0,n);
 D_03000008[i]=id;
 D_03000014[i]=1;
 G4SJ01_sub_0202ED78(i,1,vol);
}
