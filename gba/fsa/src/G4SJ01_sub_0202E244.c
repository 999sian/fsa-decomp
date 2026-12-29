/* identical to G4SE01_sub_0202DEC4 (matched), with its names changed by decompdecomp */
typedef struct {u32 a,b;u8 *src;u32 d;u16 e;u32 f,g;u8 h,i,j,k;u16 l,m;u8 n[12];u8 *ptr;u32 o;u8 pad[12];u16 q,r;u8 s,t,u,v,w,x,y,z,aa,ab,ac,ad;} State;
void G4SJ01_sub_0202E244(State *p,u8 *src,u32 a){
if(!p)return;
if(p->src)G4SJ01_sub_0202E330(p);
p->o=0;p->t=0;p->u=0;p->a=a;p->src=src;p->d=0;
G4SJ01_sub_0202E828(p,0);
p->v=64;p->e=0;p->f=34;p->g=0;p->h=0;p->i=0;p->j=0;p->l=0;p->m=0;p->x=128;p->y=128;p->z=0;p->aa=2;p->ab=0;
if(src[67]==1){p->ac=12;p->w=127;p->ad=1;}
else{p->ac=3;p->w=0;p->ad=0;}
p->q=127;p->s=127;p->r=0;p->ptr=p->n;}
