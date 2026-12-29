void G4SP01_sub_020255B8(void);
void G4SP01_sub_0202E2D0(const void*,void*);
void G4SP01_sub_0202E2C8(const void*,void*,u32);
void G4SP01_initBg0Graphics(void){
 int i;vu8 *bank;u32 mask;vu32 *dma;u16 *pal,*colors;vu16 *tile;
 G4SP01_sub_0202E2D0((void*)0x202e65c,(void*)0x6006000);
 G4SP01_sub_0202E2D0((void*)0x202ee80,(void*)0x600a000);
 G4SP01_sub_020255B8();
 dma=(vu32*)0x40000d4;pal=(u16*)0x202eb70;dma[0]=(u32)pal;dma[1]=0x5000000;dma[2]=0x84000080;dma[2];
 G4SP01_sub_0202E2C8(pal,(void*)0x3001540,128);
 colors=(u16*)0x30014f0;colors[15]=colors[16]=pal[0];
 tile=(vu16*)0x600a2c0;bank=(vu8*)0x3001210;mask=4095;for(i=95;i>=0;tile++,i--) *tile=((*bank+6)<<12)|(*tile&mask);
 *(vu16*)0x4000008=0x1201;
 *(vu16*)0x4000010=0;
 *(vu16*)0x4000012=0;
}
