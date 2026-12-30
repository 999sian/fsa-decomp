typedef struct SoundNode SoundNode;
typedef struct {u8 pad[12]; SoundNode *head;} SoundList;
struct SoundNode {u32 pad; SoundList *owner; u8 gap[104]; SoundNode *prev,*next;};

void G4SP01_unlinkTrackVoice(SoundList *s,SoundNode *n){
 if(n->owner){
 n->owner=NULL;
 if(n->next)n->next->prev=n->prev;
 if(n->prev)n->prev->next=n->next;
 else s->head=n->next;
 }
}
