#include "Navi/musyx_input.h"

u16 fn_80156AAC(SYNTH_VOICE* voice)
{
    return getVoiceInput(voice, INPUT_MODULATION);
}
