typedef struct { u16 cmd; u32 a,b,c; } Packet;
void G4SE01_sub_0202E7D4(void);

void G4SE01_sub_0202EAF4(u32 a){
 Packet *p=*(Packet**)0x3000288;
 p->cmd=0x303; p->a=a;
 G4SE01_sub_0202E7D4();
}
