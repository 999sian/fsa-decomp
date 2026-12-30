typedef struct { u16 cmd; u32 a,b,c; } Packet;
void G4SP01_sub_0202DA34(void);
void G4SP01_sub_0202DB38(u16 a,u16 b){
 Packet *p=*(Packet**)0x03000288;
 p->cmd=2; p->a=a; p->b=b;
 G4SP01_sub_0202DA34();
}
