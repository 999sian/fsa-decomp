/* identical to G4SE01_updatePsgChannels (matched), with its names changed by decompdecomp */
u8 G4SJ01_sub_0202D77C(u16);
struct Seq {u16 len;u8 data[1];};
struct T {u8 ch,state,pad[2];u8 *src;u32 unk[2],freq,vol;u16 time;u8 x,flag,pan,unused[55];u8 *cfg;u8 decay,skip[7];u32 pos;struct Seq *seq;u32 tail[4];};
extern struct T D_03000A84[];
extern u8 D_02030540[];
void G4SJ01_sub_0202DF0C(struct T*);
u32 G4SJ01_sub_0202D918(struct T*);
u8 G4SJ01_sub_0202D808(struct T*,int);
void G4SJ01_sub_0202DFE0(struct T*);
#define R(a) (*(volatile u8*)(0x04000000+(a)))
#define H(a) (*(volatile u16*)(0x04000000+(a)))
void G4SJ01_updatePsgChannels(void){
int i;
for(i=0;i<4;i++){
struct T *p=&D_03000A84[i];
u32 freq;
u8 pan,v,ch,mask,duty;
volatile u8 *reg;
if(p->state==1 && !p->time)G4SJ01_sub_0202DF0C(p);
if(!p->state)continue;
if(p->state==1){
freq=G4SJ01_sub_0202D918(p);p->freq=freq;
pan=p->flag?p->pan:p->src[75];
}else{freq=p->freq;pan=p->pan;}
v=G4SJ01_sub_0202D808(p,pan!=64);
reg=&R(0x81);ch=p->ch-1;mask=~(17<<ch);
if(pan==64)*reg=(*reg&mask)|(17<<ch);
else if(pan<64)*reg=(*reg&mask)|(16<<ch);
else *reg=(*reg&mask)|(1<<ch);
if(p->state==1){
if(!p->pos){G4SJ01_triggerPsgChannel(p,v);p->pos=1;p->time--;continue;}
p->pos++;p->time--;
}else if(p->ch==3){
u32 vol=p->vol=((p->decay+230)*p->vol)>>9;
if(pan!=64)vol*=2;
vol*=5;vol>>=7;
if(vol){if(vol>4)vol=4;{u8 index=vol;R(0x73)=D_02030540[index];};}
else G4SJ01_sub_0202DFE0(p);
continue;
}
if(p->cfg[1]&1){
struct Seq *q=p->seq;
if(p->pos<q->len)duty=q->data[p->pos];
else duty=q->data[q->len-1];
}else duty=255;
switch(p->ch){
case 1:
if(v!=8){R(0x63)=v;H(0x64)=freq|0x8000;}
else if(p->cfg[8]==8)H(0x64)=freq;
R(0x62)&=192;if(duty!=255)R(0x62)=duty<<6;break;
case 2:
if(v!=8){R(0x69)=v;H(0x6c)=freq|0x8000;}
else H(0x6c)=freq;
R(0x68)&=192;if(duty!=255)R(0x68)=duty<<6;break;
case 3:H(0x74)=(H(0x74)&0x4000)|freq;
if(v!=8)R(0x73)=D_02030540[v];break;
case 4:
if(v!=8){R(0x79)=v;R(0x7d)=128;}
if(duty!=255)R(0x7c)=G4SJ01_sub_0202D77C(freq)|(duty?8:0);
else R(0x7c)=G4SJ01_sub_0202D77C(freq)|(R(0x7c)&8);
break;
}
}
}
