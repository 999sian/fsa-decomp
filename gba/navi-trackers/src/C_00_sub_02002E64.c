extern u8 *D_0202A440[],D_02026160[];
extern void (*D_0202612C[])(void);
extern u8 D_03003950[], D_03002FF0[];
void C_00_sub_02002E64(void){
 u8 *p=D_03002FF0+600*D_03003950[0x2287];
 int retry=0, id;
 again: {
 int pos=*(u16 *)(p+0x150);
 u8 *s=D_0202A440[*(u16 *)(p+0x148)-1]+pos;
 id=*s;
 if(id==0xcc){
 id=s[1]; id-=0xf4;
 if((unsigned)id>12) id=1;
 id=D_02026160[id];
 }else{
 id=0;
 if((u8)(*s+10)<=7) id=1;
 }
 C_00_CallViaR0(D_0202612C[id]);
 if(!retry && !id){retry=1; goto again;}
 }
}
