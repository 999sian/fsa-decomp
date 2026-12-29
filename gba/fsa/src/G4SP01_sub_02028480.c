/* identical to G4SE01_sub_02029220 (matched), with its names changed by decompdecomp */
typedef struct {u16 h[25];u8 a,b,pad[19],flags;u8 pad2:3,m:1,p:1;} Display;
extern Display D_030014F0;
extern struct {u16 pad[18],x,y;} D_030046C0;
#define S D_030014F0
#define P D_030046C0
void G4SP01_sub_02028480(void);

void G4SP01_sub_02028480(void){
if(S.flags&64){S.h[6]=P.x;S.h[7]=P.y;}
else {S.h[8]=P.x;S.h[9]=P.y;}
if(S.a!=S.b){S.p=1; S.m=1;}
}
#define R(i) (*(vu16*)0x040000##i)
void G4SE01_sub_02029278(void){
int x,y;
if(!(S.flags&64)){R(18)=x=S.h[6]&511;R(1A)=y=S.h[7]&511;}
else {R(18)=x=S.h[8]&511;R(1A)=y=S.h[9]&511;}
R(1C)=x;R(1E)=y;
}
extern u16 D_02031000[];
void G4SE01_sub_020292D8(void){
u16 *tiles=(u16*)0x0203C000,*src=(u16*)0x02007000,*out=D_02031000;
int i,j=0;
for(i=0;i<1024;i++){
u16 *t=tiles+(*src&0x3fff)*4;
out[j]=t[0];out[1+j]=t[1];out[32+j]=t[2];out[33+j]=t[3];
j+=2;if(!(j&31))j+=32;src++;
}
}
