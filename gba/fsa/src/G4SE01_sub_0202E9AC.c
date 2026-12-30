typedef struct { u16 cmd; u32 a,b,c; } Packet;
void G4SE01_sub_0202E7D4(void);

void G4SE01_sub_0202E9AC(u16 a,u8 b){
 Packet *p=*(Packet**)0x03000288;
 p->cmd=6; p->a=a; p->b=b;
 G4SE01_sub_0202E7D4();
}
