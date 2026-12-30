typedef struct { u16 cmd; u32 a,b,c; } Packet;
void G4SP01_sub_0202DA34(void);

void G4SP01_sub_0202DC0C(u16 a,u8 b){
 Packet *p=*(Packet**)0x03000288;
 p->cmd=6; p->a=a; p->b=b;
 G4SP01_sub_0202DA34();
}
