/* identical to G4SE01_sub_0202C55C (matched), with its names changed by decompdecomp */
extern u16 D_03003CA0[];
extern u8 D_03005C30;
void G4SP01_sub_0202A978(void);
void G4SP01_sub_0202B7BC(void){
 int i;
 
 D_03003CA0[384]=0;
 for(i=385;i<413;i++)D_03003CA0[i]=0;
 D_03003CA0[413]=0;
 for(i=416;i<608;i+=32)D_03003CA0[i]=0;
 for(i=445;i<637;i+=32)D_03003CA0[i]=0;
 D_03003CA0[608]=0;
 for(i=609;i<637;i++)D_03003CA0[i]=0;
 D_03003CA0[637]=0;
 G4SP01_sub_0202A978();
 if(D_03005C30==1)D_03005C30=0;
}
