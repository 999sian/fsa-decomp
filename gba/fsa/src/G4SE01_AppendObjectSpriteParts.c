struct Packed {
    union {
        u32 raw;
        struct {
            u32 y : 8, x : 9, frameId : 10, kind : 3, large : 1, transform : 2;
        } __attribute__((packed)) bits;
    } data;
} __attribute__((packed, aligned(4)));
extern struct SpriteBuildState gClientState;
extern struct SpriteOamEntry gOamBuffer[];
extern s16 gObjWidths[3][4], gObjHeights[3][4], gSineTableQ8[];
#define PART_WIDTH gObjWidths[entry->shape][entry->size]
#define PART_HEIGHT gObjHeights[entry->shape][entry->size]
#define SPRITE_ANGLE gClientState.angle

/* Transform each part of the selected sprite frame and append it to shadow OAM. */
void G4SE01_AppendObjectSpriteParts(struct Packed *sprite, u16 *frames)
{

    u32 frame;
    u16 *part, *partsEnd;
    int blend = 0, foreground;
    if (sprite->data.bits.x == SPRITE_HIDDEN_X)
        return;
    foreground = G4SE01_GetObjectSpritePriority(sprite);
    if (foreground > 2)
        foreground = 1;
    else if (foreground == 2) {
        foreground = 1;
        blend = 1;
    } else
        foreground = 0;
    if (sprite->data.bits.kind < 2 && sprite->data.bits.frameId > 972 &&
        sprite->data.bits.frameId <= 973)
        blend = 1;
    frame = sprite->data.bits.frameId;
    if (frame >= frames[0])
        frame = frames[0] - 1;
    part = frames + (frames[frame + 1] >> 1);
    partsEnd = frames + (frames[frame + 2] >> 1);
    for (; part < partsEnd; part += 3) {
        struct SpriteOamEntry *entry;
        int x, y;
        u8 matrix;
        if (gClientState.oamCount < 0)
            return;
        entry = &gOamBuffer[(u8)gClientState.oamCount];
        G4SE01_copyThreeHalfwords(part, (u16 *)entry);
        x = (s8)entry->x;
        y = (s8)entry->y;
        matrix = 0;
        if (sprite->data.bits.transform == SPRITE_ROTATE) {
            int rotatedX;
            entry->affineMode = OBJ_AFFINE_DOUBLE;
            {
                x += PART_WIDTH / 2;
                y += PART_HEIGHT / 2;
            }
            if (entry->hFlip == 1 && x >= 0)
                x--;
            if (entry->vFlip == 1 && y >= 0)
                y--;
            rotatedX = gSineTableQ8[SPRITE_ANGLE + 64] * x - gSineTableQ8[SPRITE_ANGLE] * y;
            y = (gSineTableQ8[SPRITE_ANGLE] * x + gSineTableQ8[SPRITE_ANGLE + 64] * y) >> 8;
            x = rotatedX >> 8;
            if (sprite->data.bits.large) {
                x = x * 3 / 2;
                y = y * 3 / 2;
                matrix += 4;
            } else {
                x = x * 3 / 4;
                y = y * 3 / 4;
            }
            x -= PART_WIDTH;
            y -= PART_HEIGHT;
            matrix += 24;
            entry->palette = 7;
        } else {
            if (sprite->data.bits.transform == SPRITE_FLIP_Y) {
                y = -y - PART_HEIGHT;
                entry->vFlip ^= 1;
            }
            if (sprite->data.bits.large) {
                entry->affineMode = OBJ_AFFINE_DOUBLE;
                x *= 2;
                y *= 2;
                if (entry->hFlip == 1 && x >= 0)
                    x--;
                if (entry->vFlip == 1 && y >= 0)
                    y--;
                matrix += 16;
            }
        }
        if (matrix) {
            matrix += (entry->vFlip << 1) | entry->hFlip;
            entry->matrixLow = matrix;
            entry->hFlip = matrix >> 3;
            entry->vFlip = matrix >> 4;
        }
        {
            unsigned packedX = sprite->data.raw << 15;
            unsigned mask = OBJ_X_MASK;
            x += packedX >> 23;
            x &= mask;
        }
        y += (s8)sprite->data.bits.y;
        entry->x = x;
        entry->y = y;
        if (foreground == 1)
            entry->priority = 2;
        else
            entry->priority = 3;
        {
            if ((gClientState.flags & OBJ_MOSAIC_MASK) && gClientState.state == 1)
                entry->mosaic = 1;
            if (blend == 1 && (gClientState.flags & OBJ_BLEND_MASK) != 8)
                entry->objMode = 1;
        }
        gClientState.oamCount++;
    }
}
