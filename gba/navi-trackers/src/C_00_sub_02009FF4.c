extern struct PlayerBits {u8 pad[158];u16 local;u8 gap[36];u16 flags;u8 gap2[36];u16 extra;u8 rest[364];} D_03002FF0[];
void C_00_sub_02009F9C(u16 v,u16 i){struct PlayerBits *p=&D_03002FF0[i];p->extra|=(v>>8)|(v<<8);}
void C_00_sub_02009FF4(void){}
void C_00_sub_02009FF8(void){}
void C_00_sub_02009F3C(u16 v,u16 i){struct PlayerBits *p=&D_03002FF0[i];p->flags|=(v>>8)|(v<<8);p->local|=v;}
