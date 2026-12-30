typedef struct { u16 cmd; u32 a,b,c; } Packet;
void G4SJ01_sub_0202EB54(void);

void G4SJ01_sub_0202EC7C(u16 a, u8 b){
 Packet *p=*(Packet**)0x3000288;
 p->cmd=0x3; p->a=a; p->b=b;
 G4SJ01_sub_0202EB54();
}
