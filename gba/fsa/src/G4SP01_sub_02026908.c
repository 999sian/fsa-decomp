/* identical to G4SJ01_sub_020276A4 (matched), with its names changed by decompdecomp */
struct State76 {u16 pad0,value; u8 pad[57],count,pad2[9]; unsigned char lo:4,mode:2,hi:2; u8 a:3,b:1,c:1;}; extern u8 D_030014F0[],D_030046C0[];
void G4SP01_sub_02026908(void){
 
 u32 v; struct State76 *st=(struct State76*)D_030014F0;
 if(st->mode==1){
 st->count++; if(st->count>31)st->mode=3;
 else {v=st->count>>1; st->value=v|((v<<12)|(v<<8)|(v<<4));}
 }else if(st->mode==2){
 --st->count; v=st->count>>1; st->value=v|((v<<12)|(v<<8)|(v<<4));
 if(!st->count)st->mode=0;
 }else{
 if(!D_030046C0[49] && D_030046C0[41]==5){
 st->count=32; st->mode=2; st->b=1; st->c=1;
 }
 }
}
