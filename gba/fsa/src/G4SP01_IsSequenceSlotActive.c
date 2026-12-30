extern u8 gSequenceSlots[];
int G4SP01_IsSequenceSlotActive(int i){u8 *p=gSequenceSlots; int off=i*72;p+=66;return p[off];}
