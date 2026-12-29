/* identical to G4SE01_sub_02027760 (matched), with its names changed by decompdecomp */
extern u8 D_030046C0[];
extern struct State27760 {u16 a,b,c,d; u8 pad[53],count, pad2[9]; s8 flags; u8 next;} D_030014F0;
extern u16 G4SP01_sub_020263D8(u16);
void G4SP01_sub_020269C0(void){
struct State27760 *p=&D_030014F0;
if(p->flags&12)p->a&=~0x400;
if((p->flags&48)==16){
 if(p->d<16)p->d++;
 if(++p->count>=16)p->flags|=48;
}else if((p->flags&48)==32){
 if(p->d)p->d--;
 if(!--p->count){p->flags&=~48;p->d=0;p->a=G4SP01_sub_020263D8(p->a);}
}else if(!D_030046C0[49] && D_030046C0[41]==5){
 p->count=16;p->flags=(p->flags&~48)|32;p->next|=8;p->next|=16;
}
}
