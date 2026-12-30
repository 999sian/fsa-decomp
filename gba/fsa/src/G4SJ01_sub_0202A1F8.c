extern u32 D_03003898,D_03001424,D_02030124[];
extern u8 D_02030144[];
extern volatile u16 D_03002EA0[]; extern u16 D_03001430[],D_0203014C[],D_0203016C[];
extern u16 D_0203E002[],D_0203E040[],D_0203E042[];
void G4SJ01_WriteLayer0MetatileColumn6FromTop(int,int,int,int,int,int,int);
void G4SJ01_WriteLayer0MetatileColumn4AtSecond(int,int,int,int,int);
void G4SJ01_sub_0202A1F8(void){
u32 bits=D_03003898,mask=1;
u16 *tile; int i,k,j,q;
for(i=0;i<64;i++){
k=i;
if(i==32){bits=D_03001424;mask=1;}
if(i>31)k=i-32;
if(D_03002EA0[i]==65535)continue;
tile=&D_03001430[i];
j=((u16*)D_03002EA0)[i];
if((u16)(*tile-0x16)<=1){
G4SJ01_WriteLayer1MetatileColumn2AtBottomLinear(j,D_0203014C[(bits&D_02030124[k>>2])>>D_02030144[k>>2]],D_0203016C[(bits&D_02030124[k>>2])>>D_02030144[k>>2]]);
continue;
}
if(bits&mask){
switch(*tile){
case 0x6b: case 0x70: case 0x75:
G4SJ01_WriteLayer0Metatile(j,0x79);
break;
case 0x71:
G4SJ01_WriteLayer0Metatile(j,0x7b);
break;
case 0x72:
G4SJ01_WriteLayer0Metatile(j,0x7c);
break;
case 0x5f:
G4SJ01_WriteLayer0Metatile(j,0x83);
break;
case 0xfa:
G4SJ01_WriteLayer0Metatile(j,0x5a);
break;
case 0x74: case 0x146:
G4SJ01_WriteLayer0Metatile(j,0x7d);
break;
case 0xae:
G4SJ01_WriteLayer0Metatile(j,0xaf);
break;
case 0x19c:
G4SJ01_WriteLayer0Metatile(j,0x19e);
break;
case 0x19d:
G4SJ01_WriteLayer0Metatile(j,0x19f);
break;
case 0x10: case 0x30:
G4SJ01_WriteLayer0Metatile(j,0x10);
break;
case 0xaa:
G4SJ01_WriteLayer0Metatile(j,0xbc);
if(!((j+2)&31))q=j+994;else q=j+2;
G4SJ01_WriteLayer0Metatile(q,0xbd);
break;
case 0x40: case 0x42: case 0x44: case 0x4e: case 0x4f:
G4SJ01_WriteLayer0Metatile(j,0x11);
break;
case 0x1:
G4SJ01_WriteLayer0Metatile(j,0x3e0);
break;
case 0x12: case 0x41:
G4SJ01_WriteLayer0Metatile(j,0x13);
break;
case 0x14: case 0x45: case 0x47: case 0x49: case 0x52: case 0x99: case 0x9a:
G4SJ01_WriteLayer0Metatile(j,0x15);
break;
case 0x50:
G4SJ01_WriteLayer0Metatile(j,0x51);
break;
case 0x76:
G4SJ01_WriteLayer0Metatile(j,0x77);
break;
case 0x3a:
G4SJ01_WriteLayer0Metatile(j,0x3b);
break;
case 0x3f:
G4SJ01_WriteLayer0Metatile(j,0x3e);
break;
case 0xbf:
G4SJ01_WriteLayer0Metatile(j,0xbe);
break;
case 0xac:
G4SJ01_WriteLayer0Metatile(j,0x35);
break;
case 0x2:
G4SJ01_WriteLayer0Metatile(j,0xb8);
break;
case 0x3ec:
G4SJ01_WriteLayer0Metatile(j,0x3fc);
break;
case 0x81:
G4SJ01_WriteLayer0Metatile(j,0x9d);
break;
case 0x80: case 0xdc:
G4SJ01_WriteLayer0Metatile(j,0x9e);
break;
case 0x20: case 0xdd:
G4SJ01_WriteLayer0Metatile(j,0x20);
break;
case 0xea:
G4SJ01_WriteLayer0Metatile(j,0x252);
break;
case 0xeb:
G4SJ01_WriteLayer0Metatile(j,0x253);
break;
case 0xec:
G4SJ01_WriteLayer0Metatile(j,0x254);
break;
case 0xf9:
G4SJ01_WriteLayer0Metatile(j,0x25b);
break;
case 0x2e0: case 0x348:
G4SJ01_WriteMetatileRow2(j,0x350,0x351,0);
break;
case 0x2f0: case 0x358:
G4SJ01_WriteMetatileRow2(j,0x342,0x343,0);
break;
case 0x2e2: case 0x34a:
G4SJ01_WriteMetatileColumn2(j,0x345,0x355,0);
break;
case 0x2e3: case 0x34b:
G4SJ01_WriteMetatileColumn2(j,0x346,0x356,0);
break;
case 0x300: case 0x304:
G4SJ01_WriteLayer0MetatileRow4AtSecond(j,0x2ea,0x2ee,0x2ee,0x2eb);
break;
case 0x310: case 0x314:
G4SJ01_WriteLayer0MetatileRow4AtSecond(j,0x2fa,0x2fe,0x2fe,0x2fb);
break;
case 0x302: case 0x306:
G4SJ01_WriteLayer0MetatileColumn4AtSecond(j,0x2ec,0x2ef,0x2ef,0x2fc);
break;
case 0x303: case 0x307:
G4SJ01_WriteLayer0MetatileColumn4AtSecond(j,0x2ed,0x2ff,0x2ff,0x2fd);
break;
case 0x30a:
G4SJ01_WriteLayer0MetatileRow6(j,0x2ea,0x2ee,0x2ee,0x2ee,0x2ee,0x2eb);
break;
case 0x31a:
G4SJ01_WriteLayer0MetatileRow6(j,0x2fa,0x2fe,0x2fe,0x2fe,0x2fe,0x2fb);
break;
case 0x30c:
G4SJ01_WriteLayer0MetatileColumn6FromTop(j,0x2ec,0x2ef,0x2ef,0x2ef,0x2ef,0x2fc);
break;
case 0x30d:
G4SJ01_WriteLayer0MetatileColumn6FromTop(j,0x2ed,0x2ff,0x2ff,0x2ff,0x2ff,0x2fd);
break;
case 0x308:
G4SJ01_WriteLayer0MetatileRow6AtSecond(j,0x2ea,0x2ee,0x2ee,0x2ee,0x2ee,0x2eb);
break;
case 0x318:
G4SJ01_WriteLayer0MetatileRow6AtSecond(j,0x2fa,0x2fe,0x2fe,0x2fe,0x2fe,0x2fb);
break;
case 0x309:
G4SJ01_WriteLayer0MetatileColumn6(j,0x2ec,0x2ef,0x2ef,0x2ef,0x2ef,0x2fc);
break;
case 0x319:
G4SJ01_WriteLayer0MetatileColumn6(j,0x2ed,0x2ff,0x2ff,0x2ff,0x2ff,0x2fd);
break;
case 0x330:
G4SJ01_WriteMetatileRow2(j,0x338,0x339,0);
if((j&1024)!=((j-64)&1024))q=j-1088;else q=j-64;
G4SJ01_WriteMetatileRow2(q,0x328,0x329,1);
break;
case 0x322:
G4SJ01_WriteMetatileRow2(j,0x32a,0x32b,0);
if((j&1024)!=((j+64)&1024))q=j+1088;else q=j+64;
G4SJ01_WriteMetatileRow2(q,0x33a,0x33b,1);
break;
case 0x325:
G4SJ01_WriteMetatileColumn2(j,0x32d,0x33d,0);
if(!(j&31))q=j-994;else q=j-2;
G4SJ01_WriteMetatileColumn2(q,0x32c,0x33c,1);
break;
case 0x326:
G4SJ01_WriteMetatileColumn2(j,0x32e,0x33e,0);
if(!((j+2)&31))q=j+994;else q=j+2;
G4SJ01_WriteMetatileColumn2(q,0x32f,0x33f,1);
break;
case 0x30e:
G4SJ01_WriteLayer0MetatileRow4AtSecond(j,0x2ca,0x2ce,0x2ce,0x2cb);
if((j&1024)!=((j-64)&1024))q=j-1088;else q=j-64;
G4SJ01_WriteLayer0MetatileRow4AtSecond(q,0x2c4,0x2c5,0x2c5,0x2c6);
break;
case 0x31e:
G4SJ01_WriteLayer0MetatileRow4AtSecond(j,0x2da,0x2de,0x2de,0x2db);
if((j&1024)!=((j+64)&1024))q=j+1088;else q=j+64;
G4SJ01_WriteLayer0MetatileRow4AtSecond(q,0x2d4,0x2d5,0x2d5,0x2d6);
break;
case 0x30f:
G4SJ01_WriteLayer0MetatileColumn4AtSecond(j,0x2cc,0x2cf,0x2cf,0x2dc);
if(!(j&31))q=j-994;else q=j-2;
G4SJ01_WriteLayer0MetatileColumn4AtSecond(q,0x2c7,0x2c8,0x2c8,0x2c9);
break;
case 0x31f:
G4SJ01_WriteLayer0MetatileColumn4AtSecond(j,0x2cd,0x2df,0x2df,0x2dd);
if(!((j+2)&31))q=j+994;else q=j+2;
G4SJ01_WriteLayer0MetatileColumn4AtSecond(q,0x2d7,0x2d8,0x2d8,0x2d9);
break;
case 0x3a8:
G4SJ01_WriteMetatileRow2(j,0x3b0,0x3b1,0);
break;
case 0x3b8:
G4SJ01_WriteMetatileRow2(j,0x3a2,0x3a3,0);
break;
case 0x3aa:
G4SJ01_WriteMetatileColumn2(j,0x3a5,0x3b5,0);
break;
case 0x3ab:
G4SJ01_WriteMetatileColumn2(j,0x3a6,0x3b6,0);
break;
case 0x390:
G4SJ01_WriteMetatileRow2(j,0x398,0x399,0);
if((j&1024)!=((j-64)&1024))q=j-1088;else q=j-64;
G4SJ01_WriteMetatileRow2(q,0x388,0x389,1);
break;
case 0x382:
G4SJ01_WriteMetatileRow2(j,0x38a,0x38b,0);
if((j&1024)!=((j+64)&1024))q=j+1088;else q=j+64;
G4SJ01_WriteMetatileRow2(q,0x39a,0x39b,1);
break;
case 0x385:
G4SJ01_WriteMetatileColumn2(j,0x38d,0x39d,0);
if(!(j&31))q=j-994;else q=j-2;
G4SJ01_WriteMetatileColumn2(q,0x38c,0x39c,1);
break;
case 0x386:
G4SJ01_WriteMetatileColumn2(j,0x38e,0x39e,0);
if(!((j+2)&31))q=j+994;else q=j+2;
G4SJ01_WriteMetatileColumn2(q,0x38f,0x39f,1);
break;
case 0x38:
G4SJ01_WriteLayer0Metatile(j,0x38);
if((j&1024)!=((j-64)&1024))q=j-1088;else q=j-64;
G4SJ01_WriteLayer1Metatile(q,0x39);
break;
case 0x26:
if((j&1024)!=((j+64)&1024))q=j+1088;else q=j+64;
((u16 *)0x203e000)[j]=((u16 *)0x203e000)[q];
D_0203E002[j]=D_0203E002[q];
D_0203E040[j]=D_0203E040[q];
D_0203E042[j]=D_0203E042[q];
break;
case 0x27:
if((j&1024)!=((j-64)&1024))q=j-1088;else q=j-64;
((u16 *)0x203e000)[j]=((u16 *)0x203e000)[q];
D_0203E002[j]=D_0203E002[q];
D_0203E040[j]=D_0203E040[q];
D_0203E042[j]=D_0203E042[q];
break;
case 0x36:
if(!((j+2)&31))q=j+994;else q=j+2;
((u16 *)0x203e000)[j]=((u16 *)0x203e000)[q];
D_0203E002[j]=D_0203E002[q];
D_0203E040[j]=D_0203E040[q];
D_0203E042[j]=D_0203E042[q];
break;
case 0x37:
if(!(j&31))q=j-994;else q=j-2;
((u16 *)0x203e000)[j]=((u16 *)0x203e000)[q];
D_0203E002[j]=D_0203E002[q];
D_0203E040[j]=D_0203E040[q];
D_0203E042[j]=D_0203E042[q];
break;
case 0x68:
G4SJ01_WriteLayer0Metatile(j,0x12);
break;
case 0x46:
G4SJ01_WriteLayer0Metatile(j,0x14);
break;
case 0x43: case 0x6a:
G4SJ01_WriteLayer0Metatile(j,0x50);
break;
case 0x48:
G4SJ01_WriteLayer0Metatile(j,0x52);
break;
case 0xb8:
G4SJ01_WriteLayer0Metatile(j,2);
break;
}
}
else{
switch(D_03001430[i]){
case 0x10: case 0x30:
G4SJ01_WriteLayer0Metatile(j,0x30);
break;
case 0xae:
G4SJ01_WriteLayer0Metatile(j,0xae);
break;
case 0x12: case 0x41:
G4SJ01_WriteLayer0Metatile(j,0x12);
break;
case 0x14:
G4SJ01_WriteLayer0Metatile(j,0x14);
break;
case 0x50:
G4SJ01_WriteLayer0Metatile(j,0x50);
break;
case 0x52:
G4SJ01_WriteLayer0Metatile(j,0x52);
break;
case 0xbf:
G4SJ01_WriteLayer0Metatile(j,0xbf);
break;
case 0xac:
G4SJ01_WriteLayer0Metatile(j,0xac);
break;
case 0x2:
G4SJ01_WriteLayer0Metatile(j,2);
break;
case 0x3ec:
G4SJ01_WriteLayer0Metatile(j,0x3ec);
break;
case 0xdc:
G4SJ01_WriteLayer0Metatile(j,0xdc);
break;
case 0xdd:
G4SJ01_WriteLayer0Metatile(j,0xdd);
break;
case 0x4f:
G4SJ01_WriteLayer0Metatile(j,0x4f);
break;
case 0x4e:
G4SJ01_WriteLayer0Metatile(j,0x4e);
break;
case 0x2e0:
G4SJ01_WriteMetatileRow2(j,0x2e0,0x2e1,0);
break;
case 0x2f0:
G4SJ01_WriteMetatileRow2(j,0x2f0,0x2f1,0);
break;
case 0x2e2:
G4SJ01_WriteMetatileColumn2(j,0x2e2,0x2f2,0);
break;
case 0x2e3:
G4SJ01_WriteMetatileColumn2(j,0x2e3,0x2f3,0);
break;
case 0x300:
G4SJ01_WriteLayer0MetatileRow4AtSecond(j,0x30a,0x300,0x301,0x30b);
break;
case 0x310:
G4SJ01_WriteLayer0MetatileRow4AtSecond(j,0x31a,0x310,0x311,0x31b);
break;
case 0x302:
G4SJ01_WriteLayer0MetatileColumn4AtSecond(j,0x30c,0x302,0x312,0x31c);
break;
case 0x303:
G4SJ01_WriteLayer0MetatileColumn4AtSecond(j,0x30d,0x303,0x313,0x31d);
break;
case 0x30a:
G4SJ01_WriteLayer0MetatileRow6(j,0x30a,0x308,0x300,0x301,0x308,0x30b);
break;
case 0x31a:
G4SJ01_WriteLayer0MetatileRow6(j,0x31a,0x318,0x310,0x311,0x318,0x31b);
break;
case 0x30c:
G4SJ01_WriteLayer0MetatileColumn6FromTop(j,0x30c,0x309,0x302,0x312,0x309,0x31c);
break;
case 0x30d:
G4SJ01_WriteLayer0MetatileColumn6FromTop(j,0x30d,0x319,0x303,0x313,0x319,0x31d);
break;
case 0x38:
if((j&1024)!=((j-64)&1024))q=j-1088;else q=j-64;
G4SJ01_WriteLayer1Metatile(q,0);
break;
}
}
mask<<=1;
}
}
