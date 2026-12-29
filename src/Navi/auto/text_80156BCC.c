#include "Navi/musyx_input.h"

u16 fn_80156BCC(SYNTH_VOICE* voice)
{
    return getVoiceInput(voice, INPUT_PRE_AUX_B);
}
