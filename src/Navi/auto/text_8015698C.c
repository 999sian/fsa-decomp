#include "Navi/musyx_input.h"

u16 fn_8015698C(SYNTH_VOICE* voice)
{
    return getVoiceInput(voice, INPUT_PANNING);
}
