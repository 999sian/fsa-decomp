/* identical to G4SE01_sub_0202EAD8 (matched), with its names changed by decompdecomp */
typedef struct { u16 cmd; u32 a,b,c; } Packet;
void G4SJ01_sub_0202EB54(void);
void G4SJ01_sub_0202EE58(u32 a){
 Packet *p=*(Packet**)0x3000288;
 p->cmd=0x302; p->a=a; 
 G4SJ01_sub_0202EB54();
}
void G4SE01_sub_0202EAF4(u32 a){
 Packet *p=*(Packet**)0x3000288;
 p->cmd=0x303; p->a=a; 
 G4SJ01_sub_0202EB54();
}
void G4SE01_sub_0202EAB8(u32 a, u32 b){
 Packet *p=*(Packet**)0x3000288;
 p->cmd=0x301; p->a=a; p->b=b;
 G4SJ01_sub_0202EB54();
}
void G4SE01_sub_0202EA98(u8 a){
 Packet *p=*(Packet**)0x3000288;
 p->cmd=0x304; p->a=a; 
 G4SJ01_sub_0202EB54();
}
