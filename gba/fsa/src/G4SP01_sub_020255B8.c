extern vu8 D_030014E4;
void G4SP01_sub_0202E2D0(const void*,void*);
void G4SP01_sub_02025534(int);
void G4SP01_sub_02025580(int,const u16*,const u16*,int);
void G4SP01_sub_020255B8(void){
 int i; u16 *tile=(u16*)0x600a300; vu8 *mode=&D_030014E4;
 vu8 *bank; u32 mask;
 u32 clear=0;
 for(i=127;i>=0;tile++,i--) *tile=clear;
 switch(*mode){
 case 1:
  G4SP01_sub_0202E2D0((void*)0x202ed70,(void*)0x60068c0);
  G4SP01_sub_02025534(0x348);
  G4SP01_sub_02025580(0x30e,(u16*)0x202f002,(u16*)0x202f01c,13);
  G4SP01_sub_02025580(0x38e,(u16*)0x202f036,(u16*)0x202f05c,19);
  break;
 case 2:
  G4SP01_sub_0202E2D0((void*)0x202edc0,(void*)0x60068c0);
  G4SP01_sub_02025534(0x302);
  G4SP01_sub_02025580(0x308,(u16*)0x202f082,(u16*)0x202f0b4,25);
  break;
 case 3:
  G4SP01_sub_0202E2D0((void*)0x202ee24,(void*)0x60068c0);
  G4SP01_sub_02025534(0x30c);
  G4SP01_sub_02025580(0x312,(u16*)0x202f0e6,(u16*)0x202f106,16);
  break;
 case 4:
  G4SP01_sub_0202E2D0((void*)0x202ee24,(void*)0x60068c0);
  G4SP01_sub_02025534(0x300);
  G4SP01_sub_02025580(0x306,(u16*)0x202f126,(u16*)0x202f15c,27);
  break;
 case 0:
 default:
  G4SP01_sub_0202E2D0((void*)0x202ee24,(void*)0x60068c0);
  G4SP01_sub_02025534(0x304);
  G4SP01_sub_02025580(0x30a,(u16*)0x202efa6,(u16*)0x202efd4,23);
  break;
 }
 tile=(u16*)0x600a2c0;bank=(vu8*)0x3001210;mask=4095;
 for(i=159;i>=0;tile++,i--) *tile=((*bank+6)<<12)|(*tile&mask);
}
