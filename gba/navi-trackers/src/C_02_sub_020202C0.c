/* identical to C_00_sub_02020314 (matched), with its names changed by decompdecomp */
extern u8 D_03003950[];
extern const u16 D_02038800[],D_02038820[];
void C_02_sub_02025CC8(const void*,void*,u32);
void C_02_sub_020202C0(void){
 D_03003950[0x22ae]=1;
 if(++D_03003950[0x22ad]>=48){
  D_03003950[0x22ac]++;
  D_03003950[0x22ad]=0;
  C_02_sub_02025CC8(D_02038820,(void*)0x60032c0,32);
 }
}
void C_00_sub_02020368(void){
 if(++D_03003950[0x22ad]>=160){
  D_03003950[0x22ad]=0;
  D_03003950[0x22ac]++;
 }
}
void C_00_sub_020202A4(void){
 D_03003950[0x22ae]=1;
 if(++D_03003950[0x22ad]>=96){
  volatile u16 tile;
  D_03003950[0x22ac]++;
  tile=D_02038800[0];
  C_02_sub_02025CC8((const void*)&tile,(void*)0x60032c0,0x1000020);
  C_02_sub_02025CC8(D_02038820,(void*)0x6003300,32);
 }
}
void C_00_sub_02020238(void){
 D_03003950[0x22ae]=1;
 if(++D_03003950[0x22ad]>=48){
  D_03003950[0x22ac]++;
  D_03003950[0x22ad]=0;
  C_02_sub_02025CC8(D_02038820,(void*)0x60032c0,32);
  D_03003950[0x229a]=1;
  D_03003950[0x22a3]=0;
  D_03003950[0x229e]=0;
 }
}
