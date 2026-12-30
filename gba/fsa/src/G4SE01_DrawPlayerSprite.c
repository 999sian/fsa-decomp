extern int __divsi3(int,int) __attribute__((alias("G4SE01_SignedDiv")));
struct Packed {u32 y:8,x:9,index:10,half:1,color:2,extra:2,blend:1;} __attribute__((packed,aligned(4)));
struct Oam {u32 y:8,mode:2,type:2,mosaic:1,bpp:1,shape:2;
u32 x:9,param:3,h:1,v:1,size:2;
u32 tile:10,prio:2,pal:4;u16 pad;};
extern struct Oam gOamBuffer[];
extern struct State {u8 pad[46];s8 count;u8 unk,a,b,skip[10],state,more[1],scale[4],rest[4];u8 bits:4;u8 flags,gap,other;} gClientState;
extern u16 D_02010000[];
extern struct Packed gPlayerSprites[];
int G4SE01_GetPlayerSpritePriority(int);
#define P gPlayerSprites[id]
#define Z S.scale[P.color]
#define O gOamBuffer
extern s16 gObjWidths[3][4],gObjHeights[3][4],gSineTableQ8[];
extern struct Slot {u32 data[4];} gSpriteTransfersA[],gSpriteTransfersB[];
void G4SE01_PrepareSpriteTileTransfer(u32*,struct Oam*,u8);
#define S gClientState
#define W gObjWidths[o->shape][o->size]
#define H gObjHeights[o->shape][o->size]
void G4SE01_DrawPlayerSprite(int id){
u16 *base=D_02010000;
u32 count=base[0],i;
u16 *src,*end;
if(P.x==384)return;
i=P.index;
if(i>count)i=count-1;
src=base+(((u16*)0x02010002)[i]>>1);
end=base+(((u16*)0x02010004)[i]>>1);
for(;src<end;src+=3){
struct Oam *o;
int x,y,nx;
u8 m;
if(S.count<0)return;
o=&gOamBuffer[(u8)S.count];
G4SE01_copyThreeHalfwords(src,(u16*)o);
x=(s8)o->x;y=(s8)o->y;
if(Z>16)return;
if(Z){
int k=P.color*16;
O[k].pad=256+Z*48;
O[k+3].pad=256-Z*8;
O[k+4].pad=-256-Z*48;
O[k+7].pad=256-Z*8;
O[k+8].pad=256+Z*48;
O[k+11].pad=-256+Z*8;
O[k+12].pad=-256-Z*48;
O[k+15].pad=-256+Z*8;
o->mode=3;
x=((x+8)*256)/(256+Z*48)-W;
y+=H/2;y=y*(256+Z*16)/256;y-=H;
m=P.color*4+((o->v<<1)|o->h);
o->param=m;o->h=m>>3;o->v=m>>4;
}else if(P.half){
o->mode=1;
y=(y-H/2)/2;
if(o->v&&y>=-(H/4))y--;
if(o->h&&x>=0)x--;
m=12+((o->v<<1)|(o->h|8));
o->param=m;o->h=m>>3;o->v=m>>4;
}
x+=(P.x&0x1ff);
nx=x&0x1ff;
y+=P.y;
o->x=nx;o->y=y;
if(o->prio>1u){
if(S.flags&64){
if(S.a<16){int n=S.a;G4SE01_PrepareSpriteTileTransfer(gSpriteTransfersA[n].data,o,n);S.a++;}
}else if(S.b<16){int n=S.b;G4SE01_PrepareSpriteTileTransfer(gSpriteTransfersB[n].data,o,n);S.b++;}
if(!(((S.bits)>>P.color)&1))o->pal=P.color+12;else o->pal=7;
}else{
if(!(((S.bits)>>P.color)&1)){
if((u16)(o->tile-16)<=9||(u16)(o->tile-48)<=8)o->pal=P.color+12;
}else o->pal=7;
}
if((S.other&16)&&(((u8*)o)[5]&240)==160)o->pal=6;
if(G4SE01_GetPlayerSpritePriority(id)>1&&!(S.flags&12))o->prio=2;else o->prio=3;
if((S.flags&48)&&S.state==1)o->mosaic=1;
if(P.blend&&(S.flags&12)!=8)o->type=1;
S.count++;
}
}
