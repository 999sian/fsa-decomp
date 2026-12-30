struct Rec {u8 type,flags; u16 off,data;};
struct Out {struct Rec *r; u8 *a,*b,*c; u8 v,x,y;};
struct In {u32 p[2];u16 **map;u8 pad[52];u16 i,j;};
extern struct Root {u32 pad;u32 *table;} *D_03000294;
extern struct Rec D_03000028;
extern u8 D_02030534[];
void G4SJ01_resolveInstrument(struct In *p,u8 n,struct Out *o){
 struct Root *root=D_03000294;
 u16 idx=(*p->map)[p->i];
 u32 *table=root->table;
 u8 *base=(u8 *)table+table[idx];
 struct Rec *r=(struct Rec *)(base+*(u16 *)(base+((unsigned)p->j<<1)));
 o->x=0;o->y=0;
 if(r->type&0xf0){
 if(r->type==16){
 struct Item {u16 off;u8 v,pad;} *items=(struct Item *)(base+r->off);
 n-=*(u8 *)&r->data;
 o->x=1;o->v=items[n].v;
 o->r=(struct Rec *)(base+items[n].off);
 o->a=base+o->r->data;
 }else if(r->type==17){
 u16 *list=(u16 *)(base+r->off);
 D_03000028.off=list[n];o->r=&D_03000028;o->a=D_02030534;o->y=1;
 }else if(r->type==18){
 struct Range {u8 max,pad;u16 off;} *q=(struct Range *)(base+r->off);
 while(n>q->max)q++;
 o->r=(struct Rec *)(base+q->off);
 o->a=base+o->r->data;
 }
 }else{o->r=r;o->a=base+r->data;}
 if(o->r->type==3)o->c=base+r->off;
 if(o->r->flags&1)o->b=base+o->r->off;
}
