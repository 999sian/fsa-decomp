void C_00_CallViaR0(void (*fn)(void));
extern struct {u8 pad[0x20e6]; u16 timer; u8 gap[0xbe]; u16 value; u8 gap2[0x4a],states[4],gap3[0xe3],busy,unk[3],mode,x,index;} D_03003950;
extern u8 D_03002FF0[];
extern void (*D_0202A9C0[])(void);
void C_00_sub_0201F568(void){
u16 i; int total;
if(D_03003950.mode){
D_03003950.value=0;
if(!D_03003950.index && (D_03003950.timer&3)==3) D_03003950.value=2;
C_00_CallViaR0(D_0202A9C0[D_03003950.mode]);
}else if(!D_03003950.busy && (total=D_03002FF0[0x239]+D_03002FF0[0x491]+D_03002FF0[0x6e9], D_03002FF0[0x941]+total)){
D_03003950.mode=1;
for(i=0;i<4;i++) if(!D_03003950.states[i]) D_03003950.states[i]=5;
}
}
