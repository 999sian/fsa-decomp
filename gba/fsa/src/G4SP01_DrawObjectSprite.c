struct Packed {
    u32 y:8, x:9, frameId:10, kind:3, large:1, transform:2;
} __attribute__((packed, aligned(4)));

extern u8 gClientState[];
extern u16 G4SP01_gObjectSpriteFrames[], G4SP01_gKind2SpriteFrames[];
void G4SP01_AppendObjectSpriteParts(struct Packed *, u16 *, int);
void G4SP01_AppendSpriteFrameToOam(struct Packed *);

/* Draw from the frame table selected by sprite kind and hide single-use sprites. */
void G4SP01_DrawObjectSprite(struct Packed *sprite)
{
    int kind = sprite->kind;

    if (kind <= 1) {
        if ((gClientState[0x32] == 1 || (gClientState[0x48] & 0x80)) &&
            sprite->frameId >= SPRITE_FIRST_SPECIAL_FRAME)
            G4SP01_AppendObjectSpriteParts(sprite, G4SP01_gObjectSpriteFrames, 1);
        else
            G4SP01_AppendObjectSpriteParts(sprite, G4SP01_gObjectSpriteFrames, 0);
    } else if (kind > SPRITE_KIND_SECONDARY) {
        G4SP01_AppendSpriteFrameToOam(sprite);
        sprite->x = SPRITE_HIDDEN_X;
    } else {
        if (sprite->frameId & SPRITE_FRAME_FLIP_Y) {
            sprite->transform = SPRITE_FLIP_Y;
            sprite->frameId &= SPRITE_FRAME_ID_MASK;
        }
        G4SP01_AppendObjectSpriteParts(sprite, G4SP01_gKind2SpriteFrames, 0);
        if (sprite->frameId <= SPRITE_LAST_SINGLE_USE_FRAME)
            sprite->x = SPRITE_HIDDEN_X;
    }
}
