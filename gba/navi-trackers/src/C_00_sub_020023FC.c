extern u8 D_03003950[];
extern struct ScriptPlayer {u8 pad[0x148];u16 script;u8 gap[6];u16 offset;u8 rest[201],code,tail[60];} D_03002FF0[];
extern const u8 *D_0202A440[];
void C_00_sub_020023FC(void){
 u8 i=D_03003950[0x2287];
 u8 code;
 D_03002FF0[i].offset+=2;
 code=D_0202A440[D_03002FF0[i].script-1][D_03002FF0[i].offset];
 D_03002FF0[i].offset+=2;
 if(code==10)code=13;
 else if(code==9)code=12;
 D_03002FF0[i].code=code;
}
