extern u32 G4SP01_sub_0202C608(u8*,u8,u8);
struct Inst {u8 type,flags;u16 index,pad;u8 x,y;};
struct Info {struct Inst *i;u32 a,b,c;u8 d,e,f;};
struct V {u8 type,pad[8],key,vel;u32 freq,z,a;u16 len;u8 b,c,d;u32 phase,delay;void *params;int slide[5];u32 g,h;u16 j;u32 k;u8 l;struct Inst *i;u8 m;u8 *ptr;u32 n;union {u8 byte;u32 word;} o;};
struct T {int a;u32 *base;u16 *tempo;struct V *v;u16 delay;u8 pad[10],slide,flags,key,x;u16 start,time;u8 rest[37],reuse,mute,z,b,p[4],offset,priority;};
extern u8 D_0202F5F0[];
extern struct V *G4SP01_sub_0202D08C(u8,u8);
extern u32 G4SP01_sub_0202E49C(u32,u32);
extern int G4SP01_sub_0202E334(int,int);
void G4SP01_sub_0202CC20(struct T *t,u8 key,u8 vel,u32 len){
struct Info info;
u16 *tempo=t->tempo;
u8 orig=key;
struct Inst *i;
struct V *v;
u32 freq;
if(t->mute)return;
key+=t->offset;
G4SP01_sub_0202C4E0(t,key,&info);
i=info.i;
if(i->flags&16)len=G4SP01_sub_0202E49C(len,tempo[24]);else len=G4SP01_sub_0202E49C(len,tempo[24]+(s16)tempo[25]);
if(t->reuse && t->v)v=t->v;
else{
v=G4SP01_sub_0202D08C(D_0202F5F0[i->type],t->priority);
if(!v)return;
G4SP01_sub_0202D698(t,v);
v->key=orig;v->n=0;v->params=&t->delay;v->phase=0;v->delay=t->delay;
v->k=info.a;v->g=0;v->h=0;v->j=0;v->l=255;v->m=i->x;
v->i=i;
}
v->c=info.e;if(v->c){key=48;v->d=info.d;}else if(info.f)key=48;
v->vel=vel;v->a=0;v->len=len;v->b=t->b;
v->freq=G4SP01_sub_0202C608((u8*)v,key,i->y);
if(!t->slide)G4SP01_sub_0202E5D4(v->slide,20);
else{
freq=G4SP01_sub_0202C608((u8*)v,t->key,i->y);
v->slide[0]=t->start;v->slide[1]=len*t->time>>8;
if(t->flags&2)v->slide[3]=freq-v->freq;
else{v->slide[3]=v->freq-freq;v->freq=freq;}
v->slide[4]=v->slide[3];v->slide[4]=G4SP01_sub_0202E334(v->slide[4],v->slide[1]);
if(t->flags&4)t->key=key;else t->slide=0;
v->slide[2]=0;
}
if(!v->type)v->ptr=(u8*)t->base+t->base[i->index];
else if(v->type!=3){if(i->flags&1)v->o.word=info.b;else v->o.byte=i->index;}
else v->o.word=info.c;
if(!len)G4SP01_sub_0202CDEC(v);
}
