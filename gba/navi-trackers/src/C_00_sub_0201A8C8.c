extern u8 D_03003950[];
extern void (*D_02028510[])(void);
void C_00_sub_0201A7CC(void){return;}
void C_00_sub_0201A7B4(void){u8 *p=D_03003950; *(u16*)(p+60* *(u16*)(p+0x20f8)+0xbf4)=0;}
void C_00_sub_0201A8C8(u16 i){void (**table)(void)=D_02028510; u8 *p=D_03003950; C_00_CallViaR0(table[*(u16*)(p+i*60+0xc16)]);}
typedef struct {int x,y;u16 pad[7],id,b[3],dir,c[2],state,d[2],timer,e[8];} Obj;
typedef struct {u8 pad[0xbe0];Obj objs[60];} World;
void C_00_sub_0201A8FC(u16 x,u16 y,u16 id,u16 dir){
u8 *p;
if(!(u16)C_00_sub_020186C0(11,5)){
Obj *o; p=D_03003950;o=&((Obj*)(p+0xbe0))[*(u16*)(p+0x1aa2)];
o->state=3;o->x=(s16)x<<8;o->y=(s16)y<<8;o->id=id;o->timer=0;if(dir)o->dir=8;else o->dir=0;
}}
