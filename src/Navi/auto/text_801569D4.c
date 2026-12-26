#include "Navi/musyx_input.h"

u16 fn_801569D4(SYNTH_VOICE* voice)
{
    return getVoiceInput(voice, INPUT_SURROUND);
}
