extern struct ScrollBufferState gClientState;
extern struct PlayerScrollSource gPlayerSprites;

/* Stage the player's scroll in the inactive buffer and request map and palette copies if the modes differ. */
void G4SP01_StagePlayerScroll(void)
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
