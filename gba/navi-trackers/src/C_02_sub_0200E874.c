/* identical to C_00_sub_0200E8C8 (matched), with its names changed by decompdecomp */
typedef struct {u8 pad[451],mode,x[2],timer,y,state,z[143];} Actor;
extern Actor D_03002FF0[];
#define PLAYER(i) D_03002FF0[i]
void C_02_sub_0200E874(u16 i){
 u8 a=0,b=0;
 
 if(PLAYER(i).state!=8){a=6;b=4;}
 PLAYER(i).state=b;PLAYER(i).mode=a;PLAYER(i).timer=0;
}
