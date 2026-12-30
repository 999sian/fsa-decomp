void G4SP01__call_via_r1(u32,void (*)(u32));
typedef struct { u16 cmd; void (*cb)(u32); u32 arg; } Packet;
extern void (*D_02030140[])(Packet*);
extern void (*D_0300004C)(u32),(*D_03000048)(u32);

void G4SP01_sub_0202DF90(Packet *p){
 switch(p->cmd){
 case 0x301:G4SP01__call_via_r1(p->arg,p->cb);break;
 case 0x302:D_0300004C=p->cb;break;
 case 0x303:D_03000048=p->cb;break;
 }
}
