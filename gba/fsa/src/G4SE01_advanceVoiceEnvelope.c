struct StepD418 {s16 duration,value;};
struct StateD418 {int current,target; u16 remaining; s16 delta; struct StepD418 *steps; s8 index;};
int G4SE01_advanceVoiceEnvelope(int *obj){
 struct StateD418 *s=(struct StateD418 *)(obj+16);
 if(!s->remaining){
 obj[16]=s->target;
 s->index++;
 if(s->steps[s->index].duration<0)s->index--;
 s->target=s->steps[s->index].value;
 s->remaining=s->steps[s->index].duration;
 s->delta=s->target;
 s->delta-=obj[16];
 s->delta=G4SE01_SignedDiv(s->delta,s->remaining);
 }
 s->current+=s->delta;
 s->remaining--;
 return s->current;
}
