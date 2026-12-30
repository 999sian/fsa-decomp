extern u8 D_03002560,gPlayerSprites[],gClientState[],D_03005B58,D_03005C28[];
extern u16 D_0203BCA0[],D_02039560[],D_0203BEA0[],D_02039760[],gFixedNumberTilemap[];
void G4SJ01_DrawGlyphHalf(u16*,int,int,int);
void G4SJ01_sub_0202C018(void);
#define MAP gFixedNumberTilemap
#define POS D_03005C28
#define DRAW(data,i,dy,part) G4SJ01_DrawGlyphHalf(data,POS[2*(i)],POS[2*(i)+1]+(dy),part)
void G4SJ01_sub_0202CB00(void){
int i,j,tile=0x34c;
if(D_03002560){
if((u8)(gPlayerSprites[41]-10)>2&&(gClientState[73]&64)){
G4SJ01_sub_0202C018();
if(D_03005B58==3){
switch(gClientState[56]){
case 1:
DRAW(D_02039560,0,0,0);
DRAW(D_02039760,0,0,1);
DRAW(D_0203BCA0,1,0,0);
DRAW(D_0203BEA0,1,0,1);
DRAW(D_0203BCA0,2,0,0);
DRAW(D_0203BEA0,2,0,1);
break;
case 2:
DRAW(D_0203BCA0,0,0,0);
DRAW(D_0203BEA0,0,0,1);
DRAW(D_02039560,1,0,0);
DRAW(D_02039760,1,0,1);
DRAW(D_0203BCA0,2,0,0);
DRAW(D_0203BEA0,2,0,1);
break;
case 3:
DRAW(D_0203BCA0,0,0,0);
DRAW(D_0203BEA0,0,0,1);
DRAW(D_0203BCA0,1,0,0);
DRAW(D_0203BEA0,1,0,1);
DRAW(D_02039560,2,0,0);
DRAW(D_02039760,2,0,1);
break;
}
}else if(D_03005B58==4){
switch(gClientState[56]){
case 1:
DRAW(D_02039560,0,0,1);
DRAW(D_02039760,0,1,0);
DRAW(D_0203BCA0,1,0,1);
DRAW(D_0203BEA0,1,1,0);
DRAW(D_0203BCA0,2,0,1);
DRAW(D_0203BEA0,2,1,0);
break;
case 2:
DRAW(D_0203BCA0,0,0,1);
DRAW(D_0203BEA0,0,1,0);
DRAW(D_02039560,1,0,1);
DRAW(D_02039760,1,1,0);
DRAW(D_0203BCA0,2,0,1);
DRAW(D_0203BEA0,2,1,0);
break;
case 3:
DRAW(D_0203BCA0,0,0,1);
DRAW(D_0203BEA0,0,1,0);
DRAW(D_0203BCA0,1,0,1);
DRAW(D_0203BEA0,1,1,0);
DRAW(D_02039560,2,0,1);
DRAW(D_02039760,2,1,0);
break;
}
}else if(D_03005B58==1){
switch(gClientState[56]){
case 1:
DRAW(D_02039560,0,0,1);
DRAW(D_02039760,0,1,0);
DRAW(D_0203BCA0,1,0,1);
DRAW(D_0203BEA0,1,1,0);
break;
case 2:
DRAW(D_0203BCA0,0,0,1);
DRAW(D_0203BEA0,0,1,0);
DRAW(D_02039560,1,0,1);
DRAW(D_02039760,1,1,0);
break;
}
}else if(D_03005B58==2){
switch(gClientState[56]){
case 1:
DRAW(D_02039560,0,0,0);
DRAW(D_02039760,0,0,1);
DRAW(D_0203BCA0,1,0,0);
DRAW(D_0203BEA0,1,0,1);
break;
case 2:
DRAW(D_0203BCA0,0,0,0);
DRAW(D_0203BEA0,0,0,1);
DRAW(D_02039560,1,0,0);
DRAW(D_02039760,1,0,1);
break;
}
}
}
MAP[384]=0x35b;
for(j=385;j<413;j++)MAP[j]=0x359;
MAP[413]=0x75b;
for(j=416;j<608;j+=32)MAP[j]=0x35a;
for(j=445;j<637;j+=32)MAP[j]=0x75a;
MAP[608]=0xb5b;
for(j=609;j<637;j++)MAP[j]=0xb59;
MAP[637]=0xf5b;
}else G4SJ01_ClearLowerWindow();
for(i=0;i<3;i++){
for(j=i*64+417;j<=i*64+444;j++){
MAP[j]=tile;MAP[j+32]=tile+16;
if((tile&15)==15)tile+=17;else tile++;
}
}
}
