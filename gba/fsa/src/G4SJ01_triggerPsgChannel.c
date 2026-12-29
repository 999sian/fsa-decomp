struct VoiceCCC {u8 type,pad[11];u32 freq;u8 gap[68];u8 *instr;u8 rest[12];union {u8 *wave;u8 duty;} data;};
extern u8 *D_03000030;
extern u8 D_02030540[];
#define REG(x) (*(vu8*)(0x4000000+(x)))
#define FREQ(x) (*(vu16*)(0x4000000+(x)))
void G4SJ01_triggerPsgChannel(struct VoiceCCC *p,u8 vol){
 u8 n;
 switch(p->type){
 case 1:
 REG(0x60)=p->instr[8];
 FREQ(0x64)=p->freq|0x8000;
 REG(0x63)=vol;
 if(p->instr[1]&1)REG(0x62)=p->data.wave[2]<<6;
 else REG(0x62)=p->data.duty<<6;
 FREQ(0x64)=p->freq|0x8000;
 break;
 case 2:
 REG(0x69)=vol;
 FREQ(0x6c)=p->freq|0x8000;
 REG(0x68)=p->data.duty<<6;
 break;
 case 3:
 if(p->data.wave!=D_03000030){
 REG(0x70)=0;
 G4SJ01_sub_0202F3EC(p->data.wave,0x4000090,8);
 D_03000030=p->data.wave;
 }
 REG(0x70)=192;
 FREQ(0x74)=p->freq|0x8000;
 REG(0x73)=D_02030540[vol];
 REG(0x72)=0;
 break;
 case 4:
 REG(0x79)=vol;
 if(p->instr[1]&1){
 n=G4SJ01_sub_0202D77C((u16)p->freq);
 if(p->data.wave[2])n|=8;
 }else{
 n=G4SJ01_sub_0202D77C((u16)p->freq);
 if(p->data.duty)n|=8;
 }
 REG(0x7c)=n;
 REG(0x7d)=128;
 REG(0x78)=0;
 break;
 }
}
