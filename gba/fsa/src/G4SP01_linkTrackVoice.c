typedef struct SoundNode SoundNode;
typedef struct {u8 pad[12]; SoundNode *head;} SoundList;
struct SoundNode {u32 pad; SoundList *owner; u8 gap[104]; SoundNode *prev,*next;};
void G4SP01_linkTrackVoice(SoundList *s,SoundNode *n){
 if(!n->owner){
 SoundNode *old;
 n->owner=s; n->prev=NULL;
 old=s->head;n->next=old;s->head=n;
 if(old)old->prev=n;
 }
}
