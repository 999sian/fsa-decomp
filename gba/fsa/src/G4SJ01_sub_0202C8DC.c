extern u16 gFixedNumberTilemap[];
extern u8 D_03005C30;
void G4SJ01_FillVramTilePairs(void);
void G4SJ01_sub_0202C8DC(void){
 int i;

 gFixedNumberTilemap[384]=0;
 for(i=385;i<413;i++)gFixedNumberTilemap[i]=0;
 gFixedNumberTilemap[413]=0;
 for(i=416;i<608;i+=32)gFixedNumberTilemap[i]=0;
 for(i=445;i<637;i+=32)gFixedNumberTilemap[i]=0;
 gFixedNumberTilemap[608]=0;
 for(i=609;i<637;i++)gFixedNumberTilemap[i]=0;
 gFixedNumberTilemap[637]=0;
 G4SJ01_FillVramTilePairs();
 if(D_03005C30==1)D_03005C30=0;
}
