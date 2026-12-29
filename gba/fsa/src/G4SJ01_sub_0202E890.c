/* identical to G4SE01_sub_0202E510 (matched), with its names changed by decompdecomp */
typedef struct {
 void *data; u16 *table; void *handle; u8 pad[36];
 u16 a,b,c,d,e,f; u8 flags:1,other:7,pad2[3],x,y,active,state,z;
} Slot;
void G4SJ01_sub_0202E890(Slot *p){
 p->flags = 0;
 p->a=150; p->b=0;
 p->x=128; p->y=128;
 p->c=0x8000; p->d=0;
 p->f=0; p->e=0; p->z=0;
}
