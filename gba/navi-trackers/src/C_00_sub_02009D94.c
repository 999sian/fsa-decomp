extern struct FlagRecord {u8 pad[158];u16 flags;u8 gap[371];u8 active,ready;u8 gap2[24];u8 status;u8 rest[42];} D_03002FF0[];
void C_00_sub_02009DE0(u16 v,u16 i){struct FlagRecord *base=D_03002FF0,*p=base+i;p->active=1;p->flags|=(v>>8)|(v<<8);}
void C_00_sub_02009DBC(int v,u16 i){struct FlagRecord *base=D_03002FF0,*p=base+i;p->ready=1;}
void C_00_sub_02009E0C(void){}
void C_00_sub_02009D94(int v,u16 i){struct FlagRecord *base=D_03002FF0,*p=base+i;p->status|=1;}
