extern struct ScrollBufferState gClientState;
extern struct PlayerScrollSource gPlayerSprites;

/* Save player scroll in the inactive buffer and queue map and palette copies on a mode change. */
void G4SJ01_StagePlayerScroll(void)
{
    if (gClientState.displayFlags & DISPLAY_BUFFER_B) {
        gClientState.scrollAX = gPlayerSprites.x;
        gClientState.scrollAY = gPlayerSprites.y;
    } else {
        gClientState.scrollBX = gPlayerSprites.x;
        gClientState.scrollBY = gPlayerSprites.y;
    }

    if (gClientState.paletteMode != gClientState.mode) {
        gClientState.copyPalette = 1;
        gClientState.copyMaps = 1;
    }
}
