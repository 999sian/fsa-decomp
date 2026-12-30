extern u8 D_03002560,gPlayerSprites[],gClientState[],D_03005B58,D_03005C28[];
extern u16 D_02039420[],D_02039560[],D_02039620[],D_02039760[],gFixedNumberTilemap[];
void G4SP01_sub_0202AEB8(u16*,int,int,int);
void G4SP01_sub_0202AEFC(void);
#define MAP gFixedNumberTilemap
#define POS D_03005C28
#define DRAW(data,i,dy,part) G4SP01_sub_0202AEB8(data,POS[2*(i)],POS[2*(i)+1]+(dy),part)
void G4SP01_sub_0202B9E0(void){
int i,j,tile=0x34c;
if(D_03002560){
if((u8)(gPlayerSprites[41]-10)>2&&(gClientState[73]&64)){
G4SP01_sub_0202AEFC();
if(D_03005B58==3){
switch(gClientState[56]){
case 1:
DRAW(D_02039560,0,0,0);
DRAW(D_02039760,0,0,1);
DRAW(D_02039420,1,0,0);
DRAW(D_02039620,1,0,1);
DRAW(D_02039420,2,0,0);
DRAW(D_02039620,2,0,1);
break;
case 2:
DRAW(D_02039420,0,0,0);
DRAW(D_02039620,0,0,1);
DRAW(D_02039560,1,0,0);
DRAW(D_02039760,1,0,1);
DRAW(D_02039420,2,0,0);
DRAW(D_02039620,2,0,1);
break;
case 3:
DRAW(D_02039420,0,0,0);
DRAW(D_02039620,0,0,1);
DRAW(D_02039420,1,0,0);
DRAW(D_02039620,1,0,1);
DRAW(D_02039560,2,0,0);
DRAW(D_02039760,2,0,1);
break;
}
}else if(D_03005B58==4){
switch(gClientState[56]){
case 1:
DRAW(D_02039560,0,0,1);
DRAW(D_02039760,0,1,0);
DRAW(D_02039420,1,0,1);
DRAW(D_02039620,1,1,0);
DRAW(D_02039420,2,0,1);
DRAW(D_02039620,2,1,0);
break;
case 2:
DRAW(D_02039420,0,0,1);
DRAW(D_02039620,0,1,0);
DRAW(D_02039560,1,0,1);
DRAW(D_02039760,1,1,0);
DRAW(D_02039420,2,0,1);
DRAW(D_02039620,2,1,0);
break;
case 3:
DRAW(D_02039420,0,0,1);
DRAW(D_02039620,0,1,0);
DRAW(D_02039420,1,0,1);
DRAW(D_02039620,1,1,0);
DRAW(D_02039560,2,0,1);
DRAW(D_02039760,2,1,0);
break;
}
}else if(D_03005B58==1){
switch(gClientState[56]){
case 1:
DRAW(D_02039560,0,0,1);
DRAW(D_02039760,0,1,0);
DRAW(D_02039420,1,0,1);
DRAW(D_02039620,1,1,0);
break;
case 2:
DRAW(D_02039420,0,0,1);
DRAW(D_02039620,0,1,0);
DRAW(D_02039560,1,0,1);
DRAW(D_02039760,1,1,0);
break;
}
}else if(D_03005B58==2){
switch(gClientState[56]){
case 1:
DRAW(D_02039560,0,0,0);
DRAW(D_02039760,0,0,1);
DRAW(D_02039420,1,0,0);
DRAW(D_02039620,1,0,1);
break;
case 2:
DRAW(D_02039420,0,0,0);
DRAW(D_02039620,0,0,1);
DRAW(D_02039560,1,0,0);
DRAW(D_02039760,1,0,1);
break;
}
}
}
MAP[384]=0x30d;
for(j=385;j<413;j++)MAP[j]=0x359;
MAP[413]=0x70d;
for(j=416;j<608;j+=32)MAP[j]=0x31d;
for(j=445;j<637;j+=32)MAP[j]=0x71d;
MAP[608]=0xb0d;
for(j=609;j<637;j++)MAP[j]=0xb59;
MAP[637]=0xf0d;
}else G4SP01_ClearLowerWindow();
for(i=0;i<3;i++){
for(j=i*64+417;j<=i*64+444;j++){
MAP[j]=tile;MAP[j+32]=tile+16;
if((tile&15)==15)tile+=17;else tile++;
}
}
}
