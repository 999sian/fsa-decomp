/* identical to C_00_sub_0200E86C (matched), with its names changed by decompdecomp */
typedef struct {u8 pad[451],mode,x[2],timer,y,state,z[143];} Actor;
extern Actor D_03002FF0[];
#define PLAYER(i) D_03002FF0[i]
void C_02_sub_0200E818(u16 i){
 u8 a=12;
 u8 s=PLAYER(i).state;
 if(s!=9&&s!=12&&s!=4&&s!=10&&s!=1)a=8;
 PLAYER(i).state=a;PLAYER(i).timer=0;
}
