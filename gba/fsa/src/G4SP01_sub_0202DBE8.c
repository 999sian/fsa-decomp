/* identical to G4SE01_sub_0202E988 (matched), with its names changed by decompdecomp */
typedef struct { u16 cmd; u32 a,b,c; } Packet;
void G4SP01_sub_0202DA34(void);
void G4SE01_sub_0202E8D8(u16 a,u16 b){
 Packet *p=*(Packet**)0x03000288;
 p->cmd=2; p->a=a; p->b=b;
 G4SP01_sub_0202DA34();
}
void G4SP01_sub_0202DBE8(u16 a,u8 b){
 Packet *p=*(Packet**)0x03000288;
 p->cmd=5; p->a=a; p->b=b;
 G4SP01_sub_0202DA34();
}
void G4SE01_sub_0202E9AC(u16 a,u8 b){
 Packet *p=*(Packet**)0x03000288;
 p->cmd=6; p->a=a; p->b=b;
 G4SP01_sub_0202DA34();
}
void G4SE01_sub_0202E9D0(u32 a,u32 b,u8 c){
 Packet *p=*(Packet**)0x03000288;
 p->cmd=0x100; p->a=(a<<16)|c; p->b=b;
 G4SP01_sub_0202DA34();
}
