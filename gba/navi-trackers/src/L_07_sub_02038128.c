struct State {int x,y,a[9];u16 b[13],c[6];u8 pad[11],mode,active,d,e,f,g,h,i[4];};
#define S ((struct State *)0x03002ef0)
void L_07_sub_020381AC(void){S->a[0]=0;S->a[7]=0;S->a[8]=0;S->a[4]=0;S->a[5]=0;S->a[6]=0;S->mode=0;S->d=0;S->b[0]=0;S->e=0;S->g=0;S->h=0;S->i[3]=0;}
void L_07_sub_02038188(void){L_07_sub_02039748(((void(**)(void))0x0203cd64)[S->mode]);L_07_sub_02037E64();}
void L_07_sub_0203812C(void){
 if(++S->b[0]>=((u8*)0x0203cd5e)[S->d]){
 S->b[0]=0;
 if(++S->d==4)L_07_sub_020394F0();
 if(S->d>4){S->d=0;S->i[2]=0;S->mode=0;}
 }
 L_07_sub_02037E64();
}
void L_07_sub_02038128(void){}
