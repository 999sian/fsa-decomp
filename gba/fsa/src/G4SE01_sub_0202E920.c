typedef struct { u16 cmd; u32 a,b,c; } Packet;
void G4SE01_sub_0202E7D4(void);
void G4SE01_sub_0202E920(u32 a, u16 b){
 Packet *p=*(Packet**)0x3000288;
 p->cmd=0x200; p->a=b; p->b=a;
 G4SE01_sub_0202E7D4();
}
