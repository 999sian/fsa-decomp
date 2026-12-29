/* identical to G4SE01_sub_0202D488 (matched), with its names changed by decompdecomp */
struct A488 {u8 type,pad[3]; u8 *ptr; u16 x; u8 level,rest[9];u32 value;u8 gap[40];u32 start,end;u16 ticks;};
u8 G4SP01_sub_0202C6E8(struct A488 *p,u8 flag){
 u8 ret=0;
 u32 v=p->level,w;
 u8 *q;
 u16 t;
 int diff;
 if(!p->ticks) ret=1;
 G4SP01_sub_0202C678(p);
 if(!ret)return 8;
 if(flag)v*=2;
 v<<=15;
 q=p->ptr;
 v*=q[77]; v>>=14;
 v*=q[78]; v>>=7;
 q=*(u8**)(q+8);
 v*=q[64]; v>>=7;
 v*=q[65]; v>>=8;
 v*=*(u16*)(q+52); 
 if(p->type==3){
 v>>=15;
 v*=p->start; v>>=22;
 p->value=v;
 v*=5; v>>=7;
 if(v>4)v=4;
 return v;
 }
 v>>=15;
 p->value=v;
 v*=p->start; v>>=25;
 if(v&~15)v=15;
 p->value=p->value*p->end>>25;
 if(p->value&~15)p->value=15;
 w=p->value;
 if(w!=v){
 t=p->ticks; t+=15;
 diff=w-v;
 if(diff<0)diff=-diff;
 t=G4SP01_sub_0202E334(t,diff);
 }
 if(w==v||!t)ret=(v<<4)|8;
 else {
 if(t&0xfff8)t=7;
 ret=(v<<4)|t;
 if(v<w)ret|=8;
 }return ret;
}
