/* identical to G4SE01_sub_0202EAD8 (matched), with its names changed by decompdecomp */
typedef struct { u16 cmd; u32 a,b,c; } Packet;
void G4SP01_sub_0202DA34(void);
void G4SP01_sub_0202DD38(u32 a){
 Packet *p=*(Packet**)0x3000288;
 p->cmd=0x302; p->a=a; 
 G4SP01_sub_0202DA34();
}
void G4SE01_sub_0202EAF4(u32 a){
 Packet *p=*(Packet**)0x3000288;
 p->cmd=0x303; p->a=a; 
 G4SP01_sub_0202DA34();
}
void G4SE01_sub_0202EAB8(u32 a, u32 b){
 Packet *p=*(Packet**)0x3000288;
 p->cmd=0x301; p->a=a; p->b=b;
 G4SP01_sub_0202DA34();
}
void G4SE01_sub_0202EA98(u8 a){
 Packet *p=*(Packet**)0x3000288;
 p->cmd=0x304; p->a=a; 
 G4SP01_sub_0202DA34();
}
