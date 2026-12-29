/* identical to C_00_sub_020172D8 (matched), with its names changed by decompdecomp */
typedef struct {u8 pad[0x88]; u16 state; u8 rest[0x1a];} Entry164;
extern Entry164 D_03003AF0[];
extern void (*D_02027298[])(Entry164 *,u16);
void C_00_sub_02025F80(Entry164 *,u16,void (*)(Entry164 *,u16));
void C_00_sub_02011B68(u16);
extern u8 D_03003950[];
void C_00_sub_02016A24(u16 i){
    Entry164 *p=&D_03003AF0[i];
    C_00_sub_02025F80(p,i,D_02027298[p->state]);
    C_00_sub_02011B68(i);
}
void C_00_sub_02017254(void){}
void C_02_sub_02017284(u16 i){
    u8 *p=D_03003950;
    if(!p[0x22f3]) *(u16 *)(p+i*60+0xbf4)=0;
}
void C_00_sub_020173B8(void){}
