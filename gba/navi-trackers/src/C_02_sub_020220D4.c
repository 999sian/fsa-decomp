/* identical to C_00_sub_02022128 (matched), with its names changed by decompdecomp */
extern u8 D_03003950[];
typedef struct {u8 pad[544],flags,tail[55];} PlayerFlags;
extern PlayerFlags D_03002FF0[];
void C_02_sub_020220D4(void){
 u16 i;
 for(i=0;i<4;i++)
 if(!(D_03002FF0[i].flags&2))D_03002FF0[i].flags|=1;
}
void C_00_sub_020221D4(void){}
void C_00_sub_020221D8(void){}
void C_00_sub_02022240(void){D_03003950[0x22a5]=1;}
