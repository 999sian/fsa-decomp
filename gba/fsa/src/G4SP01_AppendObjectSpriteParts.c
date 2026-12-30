struct Packed {union {u32 raw; struct {u32 y:8,x:9,index:10,color:3,large:1,rot:2;} __attribute__((packed)) bits;} data;} __attribute__((packed,aligned(4)));
struct Oam {u32 y:8,mode:2,type:2,mosaic:1,bpp:1,shape:2;
u32 x:9,param:3,h:1,v:1,size:2;
u32 tile:10,prio:2,pal:4;u32 pad:16;};
struct State {u8 pad[46];s8 count;u8 unk,a,b,skip[10],state,more[10],flags;};
extern struct State gClientState;
extern struct Oam gOamBuffer[];
extern u8 D_0300152A;
extern s16 D_0202F1F8[3][4],D_0202F210[3][4],D_0202F310[];
#define W D_0202F1F8[o->shape][o->size]
#define H D_0202F210[o->shape][o->size]
#define ANGLE gClientState.skip[8]

void G4SP01_AppendObjectSpriteParts(struct Packed *p,u16 *base){

u32 i;
u16 *src,*end;
int flag=0,layer;
if(p->data.bits.x==384)return;
layer=G4SP01_GetObjectSpritePriority(p);
if(layer>2)layer=1;
else if(layer==2){layer=1;flag=1;}
else layer=0;
if(p->data.bits.color<2&&p->data.bits.index>972&&p->data.bits.index<=973)flag=1;
i=p->data.bits.index;
if(i>=base[0])i=base[0]-1;
src=base+(base[i+1]>>1);
end=base+(base[i+2]>>1);
for(;src<end;src+=3){
struct Oam *o;
int x,y;
u8 m;
if(gClientState.count<0)return;
o=&gOamBuffer[(u8)gClientState.count];
G4SP01_copyThreeHalfwords(src,(u16*)o);
x=(s8)o->x;y=(s8)o->y;m=0;
if(p->data.bits.rot==1){
int tmp;
o->mode=3;
{x+=W/2;y+=H/2;}
if(o->h==1&&x>=0)x--;
if(o->v==1&&y>=0)y--;
tmp=D_0202F310[ANGLE+64]*x-D_0202F310[ANGLE]*y;
y=(D_0202F310[ANGLE]*x+D_0202F310[ANGLE+64]*y)>>8;
x=tmp>>8;
if(p->data.bits.large){x=x*3/2;y=y*3/2;m+=4;}
else{x=x*3/4;y=y*3/4;}
x-=W;y-=H;m+=24;o->pal=7;
}else{
if(p->data.bits.rot==2){y=-y-H;o->v^=1;}
if(p->data.bits.large){
o->mode=3;x*=2;y*=2;
if(o->h==1&&x>=0)x--;
if(o->v==1&&y>=0)y--;
m+=16;}
}
if(m){
m+=(o->v<<1)|o->h;
o->param=m;o->h=m>>3;o->v=m>>4;
}
{unsigned px=p->data.raw<<15;unsigned mask=511;x+=px>>23;x&=mask;}y+=(s8)p->data.bits.y;
o->x=x;o->y=y;
if(layer==1)o->prio=2;else o->prio=3;
{if((gClientState.flags&48)&&gClientState.state==1)o->mosaic=1;
if(flag==1&&(gClientState.flags&12)!=8)o->type=1;}
gClientState.count++;
}
}
