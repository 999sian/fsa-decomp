#include "Navi/musyx_input.h"

u16 fn_80156A1C(SYNTH_VOICE* voice)
{
    return getVoiceInput(voice, INPUT_PITCH_BEND);
}
