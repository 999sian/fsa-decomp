/* identical to G4SE01_sub_0202E480 (matched), with its names changed by decompdecomp */
typedef struct SoundNode SoundNode;
typedef struct {u8 pad[12]; SoundNode *head;} SoundList;
struct SoundNode {u32 pad; SoundList *owner; u8 gap[104]; SoundNode *prev,*next;};
void G4SE01_sub_0202E438(SoundList *s,SoundNode *n){
 if(!n->owner){
 SoundNode *old;
 n->owner=s; n->prev=NULL;
 old=s->head;n->next=old;s->head=n;
 if(old)old->prev=n;
 }
}
void G4SE01_sub_0202E454(SoundList *s,SoundNode *n){
 if(n->owner){
 n->owner=NULL;
 if(n->next)n->next->prev=n->prev;
 if(n->prev)n->prev->next=n->next;
 else s->head=n->next;
 }
}
int G4SP01_sub_0202D6E0(u8 **p){
 int v=*(*p)++;
 if(v&128)v=((v&127)<<8)|*(*p)++;
 return v;
}
typedef struct {u32 *offsets;u32 pad[3];u16 *indices;} Bank;
typedef struct {u32 x;u8 *data;u16 **map;u8 pad[52];u16 index,count;} Cursor;
void G4SE01_sub_0202E4A8(Cursor *s,int i){
 Bank *b;
 s->index=i;s->count=0;
 b=*(Bank**)0x3000294;
 s->data=(u8*)b->offsets+b->offsets[b->indices[(*s->map)[i]]];
}
