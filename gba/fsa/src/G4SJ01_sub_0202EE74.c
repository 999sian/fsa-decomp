typedef struct { u16 cmd; u32 a,b,c; } Packet;
void G4SJ01_sub_0202EB54(void);

void G4SJ01_sub_0202EE74(u32 a){
 Packet *p=*(Packet**)0x3000288;
 p->cmd=0x303; p->a=a;
 G4SJ01_sub_0202EB54();
}
