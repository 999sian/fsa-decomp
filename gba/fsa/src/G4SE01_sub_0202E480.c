typedef struct SoundNode SoundNode;
typedef struct {u8 pad[12]; SoundNode *head;} SoundList;
struct SoundNode {u32 pad; SoundList *owner; u8 gap[104]; SoundNode *prev,*next;};

int G4SE01_sub_0202E480(u8 **p){
 int v=*(*p)++;
 if(v&128)v=((v&127)<<8)|*(*p)++;
 return v;
}
