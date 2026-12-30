typedef struct { u16 cmd; u32 a,b,c; } Packet;
void G4SE01_sub_0202E7D4(void);

void G4SE01_sub_0202EAB8(u32 a, u32 b){
 Packet *p=*(Packet**)0x3000288;
 p->cmd=0x301; p->a=a; p->b=b;
 G4SE01_sub_0202E7D4();
}
