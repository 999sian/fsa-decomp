/* identical to L_01_sub_020393C4 (matched), with its names changed by decompdecomp */
extern u8 D_03004100[];
extern u16 D_03002FF0[];
u16 L_03_sub_0203954C(u32 x,u32 y){u16 a=(x&0xfff8)>>2,b=(y>>3)*64;int i=a+b;u16 t=D_03004100[i];t|=D_03004100[i+1]<<8;return t;}
void L_03_sub_02039574(u16 mask,u16 x,u16 y){u16 t=L_03_sub_0203954C(x,y);t=(u32)(t<<22)>>22;if((u16)(t-484)<=1||t==500||t==501||t==486||t==487)D_03002FF0[35]|=mask<<8;else D_03002FF0[35]|=mask;}
void L_01_sub_020394A0(u16 axis){u16 v=axis?D_03002FF0[20]:D_03002FF0[18];if((s16)v<0)v=-v;if((s16)v>=0 && v>2)v=2;D_03002FF0[41]=v;}
void L_01_sub_020394E0(u16 axis){u16 v=axis?D_03002FF0[20]:D_03002FF0[18];if((s16)v>=0)v=-v;D_03002FF0[42]=v;}
