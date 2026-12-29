/* identical to G4SE01_sub_0202E940 (matched), with its names changed by decompdecomp */
typedef struct { u16 cmd; u32 a,b,c; } Packet;
void G4SP01_sub_0202DA34(void);
void G4SE01_sub_0202E920(u32 a, u16 b){
 Packet *p=*(Packet**)0x3000288;
 p->cmd=0x200; p->a=b; p->b=a;
 G4SP01_sub_0202DA34();
}
void G4SP01_sub_0202DBA0(u32 a, u8 b){
 Packet *p=*(Packet**)0x3000288;
 p->cmd=0x201; p->a=b; p->b=a;
 G4SP01_sub_0202DA34();
}
void G4SE01_sub_0202E8FC(u16 a, u8 b){
 Packet *p=*(Packet**)0x3000288;
 p->cmd=0x3; p->a=a; p->b=b;
 G4SP01_sub_0202DA34();
}
void G4SE01_sub_0202E964(u16 a, s16 b){
 Packet *p=*(Packet**)0x3000288;
 p->cmd=0x4; p->a=a; p->b=b;
 G4SP01_sub_0202DA34();
}
