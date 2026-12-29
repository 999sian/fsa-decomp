/* identical to C_00_sub_0201810C (matched), with its names changed by decompdecomp */
typedef struct {int x,y;u8 pad[12];u16 active,arg;u8 gap[12];u16 timer,unk,step,frame;u8 tail[16];} NTEffect60;
extern NTEffect60 D_03004530[];
typedef struct {int pos[3],start[3];u16 fields[26];} NTObjectReset;
void C_00_sub_020173BC(NTObjectReset *p){
p->pos[0]=p->start[0];p->pos[1]=p->start[1];p->pos[2]=p->start[2];
p->fields[13]=p->fields[25];
p->fields[0]=0; p->fields[1]=0; p->fields[2]=0; p->fields[6]=0; p->fields[7]=0; p->fields[8]=0; p->fields[9]=0; p->fields[10]=0; p->fields[11]=0; p->fields[12]=0;
}
extern u8 D_03003950[],D_03002FF0[];
void C_00_sub_02017AF4(void){
 u8 *base=D_03003950;
 u8 *p=base+*(u16*)(base+0x2128)*0xa4;
 u16 i=p[0x23b]-1;
 u8 *q=D_03002FF0+i*600;
 if(!q[0x1cf]){*(u16*)(p+0x1e0)=2;*(u16*)(p+0x21a)=0;}
}
void C_00_sub_02017F9C(void){}
void C_02_sub_020180B8(u16 i){NTEffect60 *p=&D_03004530[i];if(!p->timer){p->frame++;p->timer=4;if(p->frame>2){p->frame=2;p->active=0;}}}
