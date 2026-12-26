#include "Navi/musyx_input.h"

u16 fn_80156944(SYNTH_VOICE* voice)
{
    return getVoiceInput(voice, INPUT_VOLUME);
}
