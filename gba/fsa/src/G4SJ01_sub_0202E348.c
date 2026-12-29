/* identical to G4SE01_sub_0202DFC8 (matched), with its names changed by decompdecomp */
int G4SJ01_sub_0202E800(u8 **);
extern void G4SJ01__call_via_r7(void);
extern void G4SJ01__call_via_r2(void);
extern void _call_via_r7(void) __attribute__((alias("G4SJ01__call_via_r7")));
extern void _call_via_r2(void) __attribute__((alias("G4SJ01__call_via_r2")));
struct Player {int a;u8 *base;struct T *tracks[10];u16 step;s16 extra;u8 pad[8],flags,b[3],vol,c[3],mode;};
struct T {u8 *pc;int a;struct Player *player;int b;u16 f16,pad;int f20,f24;u8 active,flags,key,p;u16 f32,f34;u8 *stack[3],**sp;int wait,c,d;u16 f64,f66,len,delay;u8 velocity,f73,f74,f75,f76,f77,f78,f79,f80,f81,f82,f83;};
extern void (*D_03000048)(struct T*,u8,u8,u32);
extern void (*D_0300004C)(struct T*,u8);
void G4SJ01_sub_0202E300(struct T*);
void G4SJ01_sub_0202E330(struct T*);
void G4SJ01_sub_0202E828(struct T*,u8);
struct T *G4SJ01_sub_0202E21C(void);
void G4SJ01_sub_0202E244(struct T*,struct Player*,u8*);
#define READ() (*t->pc++)
#define OFFSET() do {((u8*)&off)[0]=READ();((u8*)&off)[1]=READ();}while(0)
int G4SJ01_sub_0202E348(struct T *t){
struct Player *p;
u8 op,v;
int n;
u16 off;u8 *base;
if(!t||!t->player)return 1;
p=t->player;
if(p->flags&1){G4SJ01_sub_0202E300(t);return 0;}
goto check;
finish:G4SJ01_sub_0202E330(t);return 2;
check:while(t->wait<=0){
op=READ();
if(op<192){
if(op<96){n=t->len;v=t->velocity;}
else{n=(u16)G4SJ01_sub_0202E800(&t->pc);t->len=n;v=READ();t->velocity=v;op-=96;}
n*=150;
if(D_03000048&&(p->mode&1))D_03000048(t,op,v,n);
else G4SJ01_sub_0202DD40(t,op,v,n);
if(t->f83==1)t->wait+=n;
}else if(op==192){n=t->delay;n*=150;t->wait+=n;}else if(op==193){n=(u16)G4SJ01_sub_0202E800(&t->pc);t->delay=n;
n*=150;t->wait+=n;
}else if((op&240)==208){
t->flags=op&15;t->key=*t->pc+t->f81;t->pc++;
t->f34=READ();
if(t->flags&1){t->f32=READ();}else t->f32=0;
t->active=1;
}else switch(op){
case 255:if(t->sp==t->stack)goto finish;t->pc=*--t->sp;break;
case 232:t->active=0;break;
case 240:OFFSET();base=p->base;goto jump;
case 244:OFFSET();*t->sp++=t->pc;base=p->base;jump:base+=off;t->pc=base;break;
case 194:t->f66=READ();break;
case 199:G4SJ01_sub_0202E828(t,READ());break;
case 195:t->f75=READ();break;
case 196:t->f82=READ();break;
case 224:t->f77=READ();break;
case 234:t->player->vol=READ();break;
case 225:t->f79=READ();break;
case 226:t->f80=READ();break;
case 233:t->f81=READ();break;
case 227:t->f76=READ();break;
case 197:case 198:G4SJ01_sub_0202E300(t);t->f73=op==197;break;
case 200:t->f83=1;break;
case 201:t->f83=0;break;
case 202:if(D_0300004C)D_0300004C(t,READ());else t->pc++;break;
case 228:p->step=(u16)G4SJ01_sub_0202E800(&t->pc);break;
case 229:t->f16=READ();break;
case 231:t->f24=READ();break;
case 230:t->f20=READ();break;
case 248:{
struct T *q;
u8 i=READ();OFFSET();
if(!p->tracks[i]){q=G4SJ01_sub_0202E21C();p->tracks[i]=q;}
else G4SJ01_sub_0202E330(q=p->tracks[i]);
G4SJ01_sub_0202E244(q,p,p->base+off);
q->a=t->a;
q->f64=t->f64;
q->f66=t->f66;
q->f75=t->f75;
q->f76=t->f76;
q->f77=t->f77;
q->f78=t->f78;
q->f82=t->f82;
q->f79=t->f79;
q->f80=t->f80;
q->f81=t->f81;
break;}
}
}
t->wait-=p->step;t->wait-=p->extra;return 0;
}
