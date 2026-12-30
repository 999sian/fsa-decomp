typedef struct { u16 cmd; u32 a,b,c; } Packet;
void G4SP01_sub_0202DA34(void);

void G4SP01_sub_0202DCF8(u8 a){
 Packet *p=*(Packet**)0x3000288;
 p->cmd=0x304; p->a=a;
 G4SP01_sub_0202DA34();
}
