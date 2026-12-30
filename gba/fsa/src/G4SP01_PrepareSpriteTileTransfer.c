/* Save the source address before retargeting the sprite to its two-tile VRAM slot. */
void G4SP01_PrepareSpriteTileTransfer(struct VBlankSpriteTransfer *transfer, struct SpriteTileAttributes *sprite, u8 slot)
{
    transfer->src = SPRITE_TILE_SOURCE + OBJ_TILE_BYTES * sprite->tile;
    if (slot < SPRITE_FIRST_BANK_SLOTS) {
        transfer->dst = OBJ_TILE_VRAM + slot * SPRITE_SLOT_BYTES;
        sprite->tile = slot * SPRITE_TILES_PER_SLOT;
    } else {
        slot -= SPRITE_FIRST_BANK_SLOTS;
        transfer->dst = SPRITE_SECOND_BANK_VRAM + slot * SPRITE_SLOT_BYTES;
        sprite->tile = slot * SPRITE_TILES_PER_SLOT + SPRITE_SECOND_BANK_TILE;
    }
}
