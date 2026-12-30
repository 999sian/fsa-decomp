typedef struct SoundNode SoundNode;
typedef struct {u8 pad[12]; SoundNode *head;} SoundList;
struct SoundNode {u32 pad; SoundList *owner; u8 gap[104]; SoundNode *prev,*next;};

typedef struct {u32 *offsets;u32 pad[3];u16 *indices;} Bank;
typedef struct {u32 x;u8 *data;u16 **map;u8 pad[52];u16 index,count;} Cursor;
void G4SE01_SelectTrackStream(Cursor *s,int i){
 Bank *b;
 s->index=i;s->count=0;
 b=*(Bank**)0x3000294;
 s->data=(u8*)b->offsets+b->offsets[b->indices[(*s->map)[i]]];
}
