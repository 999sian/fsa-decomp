/* identical to C_00_sub_02017AF4 (matched), with its names changed by decompdecomp */
extern u8 D_03003950[],D_03002FF0[];
void C_05_sub_02017A90(void){
 u8 *base=D_03003950;
 u8 *p=base+*(u16*)(base+0x2128)*0xa4;
 u16 i=p[0x23b]-1;
 u8 *records=D_03002FF0; u8 *q=records+i*600;
 if(!q[0x1cf]){*(u16*)(p+0x1e0)=2;*(u16*)(p+0x21a)=0;}
}
