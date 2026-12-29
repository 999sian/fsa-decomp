/* identical to G4SE01_sub_0202EA78 (matched), with its names changed by decompdecomp */
typedef struct { u16 cmd; u32 a,b,c; } Packet;
void G4SJ01_sub_0202EB54(void);
void G4SJ01_sub_0202EDF8(u8 a){
 Packet *p=*(Packet**)0x3000288;
 p->cmd=0x300; p->a=a; 
 G4SJ01_sub_0202EB54();
}
void G4SE01_sub_0202EA50(u16 a, u32 b,u8 c){
 Packet *p=*(Packet**)0x3000288;
 p->cmd=0x101; p->a=((u32)a<<16)|c; p->b=b;
 G4SJ01_sub_0202EB54();
}
void G4SE01_sub_0202EA20(u16 a, u32 b,u8 c,u8 d){
 Packet *p=*(Packet**)0x3000288;
 p->cmd=0x103; p->a=((u32)a<<16)|(c<<8)|d; p->b=b;
 G4SJ01_sub_0202EB54();
}
void G4SE01_sub_0202E9F8(u16 a, u32 b,u8 c){
 Packet *p=*(Packet**)0x3000288;
 p->cmd=0x102; p->a=((u32)a<<16)|c; p->b=b;
 G4SJ01_sub_0202EB54();
}
