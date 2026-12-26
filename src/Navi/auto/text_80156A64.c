#include "Navi/musyx_input.h"

u16 fn_80156A64(SYNTH_VOICE* voice)
{
    return getVoiceInput(voice, INPUT_DOPPLER);
}
