/* identical to C_00_sub_02001F64 (matched), with its names changed by decompdecomp */
extern u8 D_03003950[],D_03000C60[],D_02039000[];
extern void C_03_sub_02025D38(const void*,void*,u32);
void C_03_sub_02001F64(u16 *p){
 if(p[202])p[202]--;
 else{
 if(D_03003950[0x2287]==D_03000C60[0x1833])
 C_03_sub_02025D38(D_02039000,(void*)0x6009000,1024);
 p[168]=0;p[166]=0;p[167]=0;p[164]=0;
 p[170]++;
 }
}
