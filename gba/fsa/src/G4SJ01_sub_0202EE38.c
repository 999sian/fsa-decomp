typedef struct { u16 cmd; u32 a,b,c; } Packet;
void G4SJ01_sub_0202EB54(void);

void G4SJ01_sub_0202EE38(u32 a, u32 b){
 Packet *p=*(Packet**)0x3000288;
 p->cmd=0x301; p->a=a; p->b=b;
 G4SJ01_sub_0202EB54();
}
