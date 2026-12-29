struct State {int x,y,a[9];u16 b[13],c[6];u8 pad[11],mode,active,d,e,f,g,h,i[4];};
#define S ((struct State *)0x03002ef0)
void L_07_sub_020381E4(void){S->c[0]=0;S->c[1]=0;S->c[4]=4;S->c[5]=4;}
void L_07_sub_020381AC(void){S->a[0]=0;S->a[7]=0;S->a[8]=0;S->a[4]=0;S->a[5]=0;S->a[6]=0;S->mode=0;S->d=0;S->b[0]=0;S->e=0;S->g=0;S->h=0;S->i[3]=0;}
void L_07_sub_02038204(void){L_07_sub_020381AC();S->x=0x7000;S->y=0x5800;S->mode=2;S->active=0;L_07_sub_020381E4();}
void L_07_sub_020381DC(void){}
