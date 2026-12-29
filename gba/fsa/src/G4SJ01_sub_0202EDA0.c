/* identical to G4SP01_sub_0202DC80 (matched), with its names changed by decompdecomp */
typedef struct {u16 cmd;u32 a,b;} Packet;
void G4SJ01_sub_0202EB54(void);
void G4SJ01_sub_0202EDA0(u16 a,u32 b,int c,int d){
 u32 hi=(u32)a<<16;
 u8 byte=c;
 Packet *p=*(Packet**)0x3000288;
 p->cmd=0x103;
 p->a=(byte<<8)|hi|(u8)d;
 p->b=b;
 G4SJ01_sub_0202EB54();
}
