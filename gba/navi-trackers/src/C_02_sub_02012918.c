/* identical to C_00_sub_0201296C (matched), with its names changed by decompdecomp */
void C_03_sub_02010584(u16);
extern u8 D_03003950[],D_03002FF0[];
void C_00_sub_02012C50(u16 i){C_00_sub_02012A80(i,6);}
void C_00_sub_02012CDC(u16 i){C_00_sub_02012A80(i,4);}
void C_02_sub_02012918(u16 i){u8 *b,*y;int offset;C_02_sub_020128C0(i);b=D_03003950;offset=i*164;y=b+436;if(*(int*)(y+offset)<-8192)*(u16*)(offset+b+496)=1;if(*(int*)(y+offset)<-40960)C_03_sub_02010584(i);}
void C_00_sub_0201204C(void){u16*p=(u16*)(D_03002FF0+600*D_03003950[0x2287]);if((p[129]>>4)!=(p[136]>>4))C_00_sub_02012010(p);if((p[133]>>4)!=(p[137]>>4))C_00_sub_02011ED0(p);}
