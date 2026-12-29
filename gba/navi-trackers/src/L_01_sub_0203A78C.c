typedef struct {u32 x,y;u8 pad[24];u16 a,b,c,frame,d,busy,done,state,flags,target,e,timer,rest[10];} Slot;
extern Slot D_03003080[];
extern void (*D_0203D31C[])(u8);
extern void (*D_0203E008)(int,int);
u8 L_01_sub_02039DC4(u8);
void L_01_sub_0203A78C(u8 i){
 void (**table)(u8)=D_0203D31C;
 Slot *base=D_03003080;
 L_01_sub_0203ABC4(i,table[base[i].state]);
}
void L_01_sub_0203A7B4(u8 i){
 if(L_01_sub_02039DC4(i) && (*(u16*)((u8*)D_03003080+0x738)&1) && !D_03003080[i].busy){
 L_01_sub_02039CAC((u16)(D_03003080[i].x>>12),(u16)(D_03003080[i].y>>12),0);
 D_03003080[i].busy=1;
 L_01_sub_0203A098(i,0);
 L_01_sub_0203ABC8(30,0,D_0203E008);
 }}
void L_01_sub_0203A738(u8 i){
 Slot *base=D_03003080,*p=base+i;
 if(p->timer)p->timer--;
 else{p->frame++;p->timer=8;if(p->frame>7){base[p->target].done=1;p->a=0;p->b=0;if(p->flags&1)L_01_sub_02039EF4();}}
}
void L_01_sub_0203A824(u8 i){
 Slot *base=D_03003080,*p=base+i;
 if(p->timer)p->timer--;
 else{p->frame++;p->timer=8;if(p->frame>2){p->a=0;p->b=0;}}
}
