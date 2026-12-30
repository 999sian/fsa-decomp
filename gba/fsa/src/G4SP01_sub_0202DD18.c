typedef struct { u16 cmd; u32 a,b,c; } Packet;
void G4SP01_sub_0202DA34(void);

void G4SP01_sub_0202DD18(u32 a, u32 b){
 Packet *p=*(Packet**)0x3000288;
 p->cmd=0x301; p->a=a; p->b=b;
 G4SP01_sub_0202DA34();
}
