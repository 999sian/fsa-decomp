/* identical to L_01_sub_0203EC74 (matched), with its names changed by decompdecomp */
typedef struct {s16 step; u16 speed,unk4; s8 depth; u8 delay; s16 amplitude,unkA; u16 phase; s16 output;} Wave;
void L_07_sub_0203EDDC(Wave *p){p->depth=0; p->output=0;}
void L_01_sub_0203EC70(int *p,int x){p[2]=x;}
void L_01_sub_0203EC6C(int *p,int x){p[1]=x;}
void L_01_sub_0203EC7C(Wave *p){
 int value;
 p->output=0;
 if(p->depth){
 if(p->delay) p->delay--;
 else{
 if(p->amplitude!=p->depth<<4)
 p->amplitude=L_01_sub_0203EDE0(p->amplitude+p->step,0,p->depth<<4);
 value=L_01_sub_0203ED3C(p);
 p->output=p->amplitude*value>>8;
 p->phase=(p->phase+p->speed)&0x7fff;
 }
 }
}
