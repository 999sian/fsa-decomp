void G4SJ01__call_via_r1(u32,void (*)(u32));
typedef struct { u16 cmd; void (*cb)(u32); u32 arg; } Packet;
Packet *G4SJ01_sub_0202EBBC(void);
extern void (*D_02030548[])(Packet*);
extern void (*D_0300004C)(u32),(*D_03000048)(u32);
void G4SJ01_sub_0202F0FC(void){
 Packet *p=G4SJ01_sub_0202EBBC();
 while(p){
  G4SJ01__call_via_r1((u32)p,(void (*)(u32))D_02030548[p->cmd>>8]);
  p=G4SJ01_sub_0202EBBC();
 }
}
extern u8 D_02030648[];
u8 G4SJ01_sub_0202D77C(u16 i){
 if(i>119)i=119;
 return D_02030648[i];
}
void G4SJ01_sub_0202F4E8(void){}
void G4SJ01_sub_02029CD8(int i,int n){
 ((u16*)0x02031000)[i]=((u16*)0x0203C000)[4*n];
 ((u16*)0x02031002)[i]=((u16*)0x0203C002)[4*n];
 ((u16*)0x02031040)[i]=((u16*)0x0203C004)[4*n];
 ((u16*)0x02031042)[i]=((u16*)0x0203C006)[4*n];
}
