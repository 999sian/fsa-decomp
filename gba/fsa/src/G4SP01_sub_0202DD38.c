typedef struct { u16 cmd; u32 a,b,c; } Packet;
void G4SP01_sub_0202DA34(void);
void G4SP01_sub_0202DD38(u32 a){
 Packet *p=*(Packet**)0x3000288;
 p->cmd=0x302; p->a=a;
 G4SP01_sub_0202DA34();
}
