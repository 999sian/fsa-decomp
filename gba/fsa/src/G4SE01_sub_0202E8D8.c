typedef struct { u16 cmd; u32 a,b,c; } Packet;
void G4SE01_sub_0202E7D4(void);
void G4SE01_sub_0202E8D8(u16 a,u16 b){
 Packet *p=*(Packet**)0x03000288;
 p->cmd=2; p->a=a; p->b=b;
 G4SE01_sub_0202E7D4();
}
