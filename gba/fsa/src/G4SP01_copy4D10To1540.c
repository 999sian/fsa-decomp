void G4SP01_CpuFastSet(const void *,void *,u32);
void G4SP01_copy4D10To1540(void){
 G4SP01_CpuFastSet((void*)0x3004d10,(void*)0x3001540,128);
}
