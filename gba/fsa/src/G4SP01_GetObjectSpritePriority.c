struct Packed {
    u32 y:8, x:9, frameId:10, kind:3, large:1, transform:2;
} __attribute__((packed, aligned(4)));

/* Select the draw priority by sprite kind and frame, skipping excluded frames. */
int G4SP01_GetObjectSpritePriority(struct Packed *sprite)
{
    int kind = sprite->kind, frame;

    if (kind == SPRITE_KIND_SECONDARY) {
        int secondaryFrame = sprite->frameId;

        if (secondaryFrame >= SPRITE_SECONDARY_FIRST_PRIORITY_4_FRAME &&
            secondaryFrame <= SPRITE_LAST_SINGLE_USE_FRAME)
            return SPRITE_PRIORITY_LAST;
        if ((unsigned)secondaryFrame <= SPRITE_SECONDARY_LAST_SKIPPED_FRAME)
            return SPRITE_PRIORITY_SKIP;
        if (secondaryFrame > SPRITE_FRAME_ID_MASK || sprite->transform == SPRITE_FLIP_Y)
            return 1;
    } else if (kind <= 1) {
        frame = sprite->frameId;
        if ((frame >= 192 && frame <= 210) || (frame >= 341 && frame <= 343))
            return 3;
        if (frame >= 55 && frame <= 64)
            return 2;
        if ((*(u16 *)((u8 *)sprite + 2) & SPRITE_FRAME_HALFWORD_MASK) == (SPRITE_SKIP_FRAME << 1))
            return SPRITE_PRIORITY_SKIP;
        if (frame >= 675 && frame <= 681)
            return SPRITE_PRIORITY_LAST;
        return kind;
    }
    return 0;
}
