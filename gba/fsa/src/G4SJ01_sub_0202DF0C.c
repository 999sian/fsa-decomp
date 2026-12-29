/* identical to G4SE01_sub_0202DB8C (matched), with its names changed by decompdecomp */
typedef struct {u8 ch,state;u8 *p;u32 pad[2];u16 freq;u32 env;u8 a[3],flag,val,b[59],vol;} Voice;
#define B(x) (*(vu8*)(x))
#define H(x) (*(vu16*)(x))
void G4SJ01_sub_0202DF0C(Voice *v){
u8 *p;u16 freq;u8 vol;
if(v->state!=1)return;
if(v->p[73])return;
freq=v->freq;vol=v->vol;
if(v->ch==3)v->state=2;
else{
u8 level=vol>>5;if(!level)vol=0;else vol=level|v->env<<4;
switch(v->ch){
case 1:B(0x4000063)=vol;H(0x4000064)=freq|0x8000;B(0x4000062)&=192;break;
case 2:B(0x4000069)=vol;H(0x400006c)=freq|0x8000;B(0x4000068)&=192;break;
case 4:B(0x4000079)=vol;B(0x400007d)=128;break;}
v->state=0;}
if(!v->flag)v->val=v->p[75];
G4SE01_sub_0202E7D4(v->p,v);}
