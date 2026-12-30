void G4SP01_WriteLayer0Metatile(int,int);
void G4SP01_WriteLayer1Metatile(int,int);
void G4SP01_WriteMetatileRow2(int p,int a,int b,int layer){
 if(!layer){G4SP01_WriteLayer0Metatile(p,a); G4SP01_WriteLayer0Metatile((((p+2)&31)==0 ? p+994 : p+2),b);}
 else {G4SP01_WriteLayer1Metatile(p,a); G4SP01_WriteLayer1Metatile((((p+2)&31)==0 ? p+994 : p+2),b);}
}
