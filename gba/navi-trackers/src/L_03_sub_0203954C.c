/* identical to L_01_sub_0203939C (matched), with its names changed by decompdecomp */
extern u8 D_03004100[];
extern u16 D_03002FF0[];
u16 L_03_sub_0203954C(u32 x,u32 y){u16 a=(x&0xfff8)>>2,b=(y>>3)*64;u16 t=D_03004100[a+b];t|=D_03004100[a+b+1]<<8;return t;}
void L_01_sub_020394A0(u16 axis){u16 v=axis?D_03002FF0[20]:D_03002FF0[18];if((s16)v<0){v=-v;if((s16)v<0)goto done;}if(v>2)v=2;done:D_03002FF0[41]=v;}
