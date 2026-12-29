#include "Navi/musyx_input.h"

u16 fn_80156C14(SYNTH_VOICE* voice)
{
    return getVoiceInput(voice, INPUT_POST_AUX_B);
}
