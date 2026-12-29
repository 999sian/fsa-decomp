#include "Navi/musyx_input.h"

u16 fn_80156AF4(SYNTH_VOICE* voice)
{
    return getVoiceInput(voice, INPUT_PEDAL);
}
