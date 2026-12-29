struct State {u8 pad[70];u8 a:4,b:3,c:1;u8 d:2,e:2,f:2,g:2;u8 h:1,i:1,j:1,k:4,l:1;u8 m:1,n:1,o:3,p:1,q:1,r:1;u8 t:1;};
#define F (*(struct State*)S)
extern u8 D_030014F0[],D_030046C0[],D_03002F24,D_030046B0,D_03005820,D_03005824,D_030044A0,D_03002560,D_02000200[];
extern volatile u8 D_03002F20;
extern u16 D_03001740;
extern u32 D_03004D00,D_03001214,D_030014B0;
extern u8 *D_03002F28;
extern struct Link {u8 pad[96];u32 *ptr;} D_03005A40;
#define S D_030014F0
#define C D_030046C0
#define N D_03005824
#define NEXT() N=(N+1)&3
int G4SP01_sub_02024A1C(int);
void G4SP01_sub_02025AF0(void){
for(;;){
G4SP01_sub_02025FA0();
D_03004D00=(G4SP01_sub_02024A1C(D_03001740|(F.t<<15))<<24)|(F.t<<23)|(D_03001740<<8)|D_03002F24;
D_03002F24=1;
G4SP01_sub_02024F78();
if(C[45]){
if(!F.f&&C[49])G4SP01_sub_02026884(C[49]);
if(F.f!=1){
if(C[41]==5&&C[46])D_030046B0=1;
else if(C[41]==13||!C[46]){
if(D_030046B0==1)G4SP01_sub_020273A0();
D_030046B0=0;
}}
if(C[41]==13){S[52]=15;S[54]=0;F.p=0;}
if(S[52]==15)F.j=0;
if(F.j&&C[41]!=13){if(!D_03005820)G4SP01_sub_0202A70C();}
else{G4SP01_sub_020273A0();G4SP01_sub_02027328();}
G4SP01_sub_0202A42C();G4SP01_sub_0202B9E0();G4SP01_sub_02027040();
switch(C[41]){
case 5:
if(F.f==1&&S[60]!=3)break;
F.e=C[51];
G4SP01_sub_02028480();G4SP01_sub_020281A0();
if(S[50]==1||F.l)F.b=5;
else F.b=C[50];
if((F.b==4&&S[51]!=S[50])||(F.b!=0&&F.b!=4&&!F.c))G4SP01_sub_02026738();
else if(S[51]!=S[50]&&F.b!=5)F.c=0;
G4SP01_sub_02029464();G4SP01_sub_02027328();S[51]=S[50];break;
case 6:D_03002F28=D_02000200;D_03001214=0;N=C[42];
D_030044A0=D_03005A40.ptr[2];D_030014B0=D_03005A40.ptr[3];
if(D_030014B0==0x6000000)F.n=0;break;
case 7:NEXT();if(N==C[42])G4SP01_sub_0202619C();else G4SP01_sub_02024DB0();break;
case 8:NEXT();if(N!=C[42])G4SP01_sub_02024DB0();else{G4SP01_sub_0202619C();G4SP01_sub_02026000();}N=255;break;
case 10:N=C[42];F.q=0;F.r=0;F.t=0;break;
case 11:NEXT();if(N!=C[42]||F.q)G4SP01_sub_02024DB0();break;
case 12:if(N!=255){NEXT();}
if(N==255||(N==C[42]&&!F.r)){D_03002F24=3;F.q=1;}
else{F.q=0;G4SP01_sub_02024DB0();}
N=255;F.t=0;break;
case 13:D_03002560=0;G4SP01_sub_0202B874();break;
}
G4SP01_sub_020264AC();F.h=1;
}
while(!D_03002F20){if(D_03005A40.pad[3]==1)G4SP01_sub_02024DB0();}
D_03002F20=0;G4SP01_sub_02024F34();
}
}
