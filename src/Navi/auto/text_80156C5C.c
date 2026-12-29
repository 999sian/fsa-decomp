#include "Navi/musyx_input.h"

u16 fn_80156C5C(SYNTH_VOICE* voice)
{
    return getVoiceInput(voice, INPUT_TREMOLO);
}
