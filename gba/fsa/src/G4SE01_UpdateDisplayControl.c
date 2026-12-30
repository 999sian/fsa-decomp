extern struct VBlankClientState gClientState;
extern u8 D_030046B0, D_03005820, D_03002560;
extern int G4SE01_UpdateBlendAndBg2Visibility(u16);

/* Set visible layers and BG1 scroll for the current state, then advance any scroll wave. */
void G4SE01_UpdateDisplayControl(void)
{
    u16 control = gClientState.displayControl;

    if (gClientState.displayFlags & 0x80)
        return;
    if (gClientState.displayFlags & 0x30)
        G4SE01_RunCallbackIfCurrentState(1);

    if (!D_030046B0 || !(gClientState.flags.raw & 4))
        control &= ~(DISPLAY_BG2 | DISPLAY_BG3);
    else
        control |= DISPLAY_BG2 | DISPLAY_BG3 | DISPLAY_OBJ;
    if ((gClientState.displayFlags & 3) == 3)
        control &= ~DISPLAY_OBJ;
    if (gClientState.flags.raw & 4)
        control |= DISPLAY_BG0;
    else
        control &= ~DISPLAY_BG0;

    if (D_03005820)
    {
        control |= DISPLAY_OBJ;
        control &= ~DISPLAY_BG1;
        if (!D_03002560)
        {
            gClientState.bg1ScrollX = 0;
            control |= DISPLAY_BG1;
        }
    }
    else if ((gClientState.flags.raw & 2) || (gClientState.displayFlags & 3) == 3 ||
             !(gClientState.flags.raw & 4))
    {
        gClientState.bg1ScrollX = 0;
        control |= DISPLAY_BG1;
    }
    else if (!(gClientState.flags.raw & 0x40))
    {
        gClientState.bg1ScrollX = 256;
        control |= DISPLAY_BG1;
    }
    else
        control &= ~DISPLAY_BG1;

    if (!(gClientState.displayFlags & 0x30) || (u8)(gClientState.stateId - 2) > 1)
        control = G4SE01_UpdateBlendAndBg2Visibility(control), control &= ~DISPLAY_WIN0;
    gClientState.displayControl = control;
    if (gClientState.effects & 0x80)
        G4SE01_UpdateScrollWave();
}
