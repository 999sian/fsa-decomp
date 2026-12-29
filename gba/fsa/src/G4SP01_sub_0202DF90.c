/* identical to G4SE01_sub_0202ED30 (matched), with its names changed by decompdecomp */
void G4SP01__call_via_r1(u32,void (*)(u32));
typedef struct { u16 cmd; void (*cb)(u32); u32 arg; } Packet;
Packet *G4SE01_sub_0202E83C(void);
extern void (*D_02030140[])(Packet*);
extern void (*D_0300004C)(u32),(*D_03000048)(u32);
void G4SE01_sub_0202ED7C(void){
 Packet *p=G4SE01_sub_0202E83C();
 while(p){
  G4SP01__call_via_r1((u32)p,(void (*)(u32))D_02030140[p->cmd>>8]);
  p=G4SE01_sub_0202E83C();
 }
}
void G4SP01_sub_0202DF90(Packet *p){
 switch(p->cmd){
 case 0x301:G4SP01__call_via_r1(p->arg,p->cb);break;
 case 0x302:D_0300004C=p->cb;break;
 case 0x303:D_03000048=p->cb;break;
 }
}
