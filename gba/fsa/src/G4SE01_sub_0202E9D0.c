typedef struct { u16 cmd; u32 a,b,c; } Packet;
void G4SE01_sub_0202E7D4(void);

void G4SE01_sub_0202E9D0(u32 a,u32 b,u8 c){
 Packet *p=*(Packet**)0x03000288;
 p->cmd=0x100; p->a=(a<<16)|c; p->b=b;
 G4SE01_sub_0202E7D4();
}
