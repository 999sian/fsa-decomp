extern u8 D_0202D133[],D_02036000[];
typedef struct {u16 pad[79],a,gap[4],b,c,rest[68],flags;u8 gap2[141],mode,end[148];} Player;
extern Player D_03002FF0[];
int C_00_sub_0200AD00(u32 x,u32 y){
 u32 block,t;
 y-=0x2000;
 block=D_0202D133[((y>>5)&240)+(x>>9)]<<10;
 t=D_02036000[block+((x>>4)&31)+(((y>>4)&31)<<5)]&127;
 if(t==18||t==19||t==20||t==21||t==22||t==23||t==24)return 1;
 return 0;
}
void C_00_sub_0200ACCC(u16 v,u16 i){
 v=(v>>8)|(v<<8);
 D_03002FF0[i].a|=v;
}
void C_00_sub_0200AC60(u16 v,u16 i){D_03002FF0[i].b|=v;}
void C_00_sub_0200ABFC(u16 v,u16 i){
 u16 mask=v;
 if(!(D_03002FF0[i].flags&1024))mask=(v>>8)|(v<<8);
 if(D_03002FF0[i].mode!=6)D_03002FF0[i].c|=mask;
 D_03002FF0[i].a|=v;
}
