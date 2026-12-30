typedef struct { u16 cmd; u32 a,b,c; } Packet;
void G4SP01_sub_0202DA34(void);
void G4SP01_sub_0202DB80(u32 a, u16 b){
 Packet *p=*(Packet**)0x3000288;
 p->cmd=0x200; p->a=b; p->b=a;
 G4SP01_sub_0202DA34();
}
