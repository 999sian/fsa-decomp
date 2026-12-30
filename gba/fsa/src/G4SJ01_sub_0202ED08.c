typedef struct { u16 cmd; u32 a,b,c; } Packet;
void G4SJ01_sub_0202EB54(void);

void G4SJ01_sub_0202ED08(u16 a,u8 b){
 Packet *p=*(Packet**)0x03000288;
 p->cmd=5; p->a=a; p->b=b;
 G4SJ01_sub_0202EB54();
}
