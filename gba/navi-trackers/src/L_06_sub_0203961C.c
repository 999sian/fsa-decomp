/* identical to L_01_sub_020391E8 (matched), with its names changed by decompdecomp */
struct State {int x,y,a[13];u16 b[14],c[6];u8 pad[15],mode,active,d,e,f,g,h;};
#define S ((struct State *)0x03002ff0)
void L_01_sub_020391C0(void){}
void L_06_sub_020395FC(void){S->c[0]=0;S->c[1]=0;S->c[4]=4;S->c[5]=4;}
void L_06_sub_020395AC(void){S->a[0]=0;S->a[7]=0;S->a[8]=0;S->a[4]=0;S->a[5]=0;S->a[6]=0;S->mode=0;S->d=0;S->b[0]=0;S->e=0;S->g=0;S->h=0;}
void L_06_sub_0203961C(void){L_06_sub_020395AC();S->x=0x7000;S->y=0x4000;S->mode=2;S->active=1;L_06_sub_020395FC();}
