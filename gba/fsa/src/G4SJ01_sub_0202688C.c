struct State {u8 pad[70];u8 a:4,b:3,c:1;u8 d:2,e:2,f:2,g:2;u8 h:1,i:1,j:1,k:4,l:1;u8 m:1,n:1,o:3,p:1,q:1,r:1;u8 t:1;};
#define F (*(struct State*)S)
extern u8 gClientState[],gPlayerSprites[],gJoyBusReplyStatus,D_030046B0,D_03005820,D_03005824,gTransferMode,D_03002560,D_02000200[];
extern volatile u8 gJoyBusPacketEvent;
extern u16 D_03001740;
extern u32 gJoyBusReplyWord,gTransferByteCount,gTransferTarget;
extern u8 *gTransferWritePtr;
extern struct Link {u8 pad[96];u32 *ptr;} gJoyBusSession;
#define S gClientState
#define C gPlayerSprites
#define N D_03005824
#define NEXT() N=(N+1)&3
int G4SJ01_ComputeHalfwordCrc8(int);
void G4SJ01_sub_0202688C(void){
for(;;){
G4SJ01_sub_02026D3C();
gJoyBusReplyWord=(G4SJ01_ComputeHalfwordCrc8(D_03001740|(F.t<<15))<<24)|(F.t<<23)|(D_03001740<<8)|gJoyBusReplyStatus;
gJoyBusReplyStatus=1;
G4SJ01_sub_02025F78();
if(C[45]){
if(!F.f&&C[49])G4SJ01_StartMosaicTransition(C[49]);
if(F.f!=1){
if(C[41]==5&&C[46])D_030046B0=1;
else if(C[41]==13||!C[46]){
if(D_030046B0==1)G4SJ01_sub_0202813C();
D_030046B0=0;
}}
if(C[41]==13){S[52]=15;S[54]=0;F.p=0;}
if(S[52]==15)F.j=0;
if(F.j&&C[41]!=13){if(!D_03005820)G4SJ01_DrawHud();}
else{G4SJ01_sub_0202813C();G4SJ01_StageOamAndFlip();}
G4SJ01_DrawNumber();G4SJ01_sub_0202CB00();G4SJ01_ResetOamAndInitAffineMatrices();
switch(C[41]){
case 5:
if(F.f==1&&S[60]!=3)break;
F.e=C[51];
G4SJ01_StagePlayerScroll();G4SJ01_DrawSpritesInPriorityOrder();
if(S[50]==1||F.l)F.b=5;
else F.b=C[50];
if((F.b==4&&S[51]!=S[50])||(F.b!=0&&F.b!=4&&!F.c))G4SJ01_InitScrollWave();
else if(S[51]!=S[50]&&F.b!=5)F.c=0;
G4SJ01_sub_0202A1F8();G4SJ01_StageOamAndFlip();S[51]=S[50];break;
case 6:gTransferWritePtr=D_02000200;gTransferByteCount=0;N=C[42];
gTransferMode=gJoyBusSession.ptr[2];gTransferTarget=gJoyBusSession.ptr[3];
if(gTransferTarget==0x6000000)F.n=0;break;
case 7:NEXT();if(N==C[42])G4SJ01_AppendJoyBusTransferChunk();else G4SJ01_InitJoyBusHardware();break;
case 8:NEXT();if(N!=C[42])G4SJ01_InitJoyBusHardware();else{G4SJ01_AppendJoyBusTransferChunk();G4SJ01_FinishJoyBusTransfer();}N=255;break;
case 10:N=C[42];F.q=0;F.r=0;F.t=0;break;
case 11:NEXT();if(N!=C[42]||F.q)G4SJ01_InitJoyBusHardware();break;
case 12:if(N!=255){NEXT();}
if(N==255||(N==C[42]&&!F.r)){gJoyBusReplyStatus=3;F.q=1;}
else{F.q=0;G4SJ01_InitJoyBusHardware();}
N=255;F.t=0;break;
case 13:D_03002560=0;G4SJ01_ResetLowerWindow();break;
}
G4SJ01_UpdateDisplayControl();F.h=1;
}
while(!gJoyBusPacketEvent){if(gJoyBusSession.pad[3]==1)G4SJ01_InitJoyBusHardware();}
gJoyBusPacketEvent=0;G4SJ01_sub_02025F34();
}
}
