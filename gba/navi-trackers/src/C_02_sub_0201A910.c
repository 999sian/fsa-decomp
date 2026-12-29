/* identical to C_00_sub_0201A964 (matched), with its names changed by decompdecomp */
typedef struct {u8 pad[20];u16 active;u8 gap[14];u16 timer;u8 gap2[4];u16 frame;u8 tail[16];} Entry60;
extern struct GameData {u8 pad[0xbe0];Entry60 entries[16];u8 gap[0x1f88-0xbe0-960];u16 masks[16];u8 gap2[0x22bf-0x1fa8];u8 pending;u8 gap3[47];u8 refresh;} D_03003950;
void C_02_sub_0201A910(u16 i){if(!D_03003950.entries[i].timer){Entry60 *p=&D_03003950.entries[i];p->timer=3;if(++p->frame>5)p->active=0;}}
void C_00_sub_0201A9A8(void){}
void C_00_sub_0201B0CC(void){}
void C_00_sub_0201C140(u16),C_00_sub_0201C1BC(u16),C_00_sub_0201C354(void);
void C_00_sub_0201C46C(void){unsigned i;if(D_03003950.pending){for(i=0;i<16;i++){if(D_03003950.masks[i]&1){C_00_sub_0201C140(i);C_00_sub_0201C1BC(i);}}D_03003950.pending=0;}if(D_03003950.refresh){C_00_sub_0201C354();D_03003950.refresh=0;}}
