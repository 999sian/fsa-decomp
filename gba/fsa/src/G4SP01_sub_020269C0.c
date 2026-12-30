extern u8 gPlayerSprites[];
extern struct State27760 {u16 a,b,c,d; u8 pad[53],count, pad2[9]; s8 flags; u8 next;} gClientState;
extern u16 G4SP01_UpdateBlendAndBg2Visibility(u16);
void G4SP01_sub_020269C0(void){
struct State27760 *p=&gClientState;
if(p->flags&12)p->a&=~0x400;
if((p->flags&48)==16){
 if(p->d<16)p->d++;
 if(++p->count>=16)p->flags|=48;
}else if((p->flags&48)==32){
 if(p->d)p->d--;
 if(!--p->count){p->flags&=~48;p->d=0;p->a=G4SP01_UpdateBlendAndBg2Visibility(p->a);}
}else if(!gPlayerSprites[49] && gPlayerSprites[41]==5){
 p->count=16;p->flags=(p->flags&~48)|32;p->next|=8;p->next|=16;
}
}
