typedef struct {int x;u8 pad[58];u16 flag;u8 pad2[36];u16 a;u8 gap[18];u16 b;u8 gap2[23];u8 c;u8 tail[18];} Entry;
extern struct {u8 pad[432];Entry entries[4];u8 rest[0x22ff-1088];u8 flags;} D_03003950;
extern struct {u8 pad[0x1837];u8 flags;} D_03000C60;
extern s16 D_0202D32A;
void C_00_sub_02016420(u16 i){
if(D_03000C60.flags&1){
if(D_03003950.flags&1){C_00_sub_020105D8(i);return;}
D_03003950.entries[i].flag=1;}
D_03003950.entries[i].x+=D_0202D32A*256;
D_03003950.entries[i].c=0;
D_03003950.entries[i].a=1;
D_03003950.entries[i].b=0;}
