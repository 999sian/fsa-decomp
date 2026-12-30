struct Packed {
    u32 y:8, x:9, frameId:10, color:3, large:1, transform:2;
} __attribute__((packed, aligned(4)));

extern struct SpriteBuildState gClientState;
extern struct SpriteOamEntry gOamBuffer[];
extern struct SpriteTileTransferSlot gSpriteTransfersA[], gSpriteTransfersB[];
extern u16 D_02010000[];
extern s16 D_0202F1F8[3][4], D_0202F210[3][4], D_0202F310[];
void G4SP01_PrepareSpriteTileTransfer(u32 *, struct SpriteOamEntry *, u8);

#define PART_WIDTH D_0202F1F8[entry->shape][entry->size]
#define PART_HEIGHT D_0202F210[entry->shape][entry->size]
#define SINE_Q8 D_0202F310

/* Append the transformed frame parts to shadow OAM and queue their tile transfers. */
void G4SP01_AppendSpriteFrameToOam(struct Packed *sprite)
{
    u16 *frames = D_02010000;
    u32 frame = sprite->frameId;
    u16 *part;
    u16 *partsEnd;
    int wrappedX;
    if (frame > frames[0]) {
        frame = frames[0] - 1;
    }
    part = frames + (((u16 *) 0x02010002)[frame] >> 1);
    partsEnd = frames + (((u16 *) 0x02010004)[frame] >> 1);
    for (; part < partsEnd; part += 3) {
        struct SpriteOamEntry *entry;
        int x;
        int y;
        u8 matrix;
        if (gClientState.oamCount < 0) {
            return;
        }
        entry = &gOamBuffer[(u8) gClientState.oamCount];
        G4SP01_copyThreeHalfwords(part, (u16 *) entry);
        x = (s8) entry->x;
        y = (s8) entry->y;
        matrix = 0;
        if (sprite->transform) {
            int rotatedXQ8, rotatedX, rotatedY;
            entry->affineMode = OBJ_AFFINE_DOUBLE;
            x += PART_WIDTH / 2;
            y = y + PART_HEIGHT / 2;
            if ((entry->hFlip == 1) && (x >= 0)) {
                x--;
            }
            if ((entry->vFlip == 1) && (y >= 0)) {
                y--;
            }
            rotatedXQ8 = (SINE_Q8[gClientState.angle + SINE_QUARTER_TURN] * x) - (SINE_Q8[gClientState.angle] * y);
            y = ((SINE_Q8[gClientState.angle] * x) + (SINE_Q8[gClientState.angle + SINE_QUARTER_TURN] * y)) >> 8;
            x = rotatedXQ8 >> 8;
            rotatedX = x;
            rotatedY = y;
            if (sprite->large) {
                x = (rotatedX * 3) / 2;
                y = (rotatedY * 3) / 2;
                matrix += 4;
            } else {
                x = (rotatedX * 3) / 4;
                y = (rotatedY * 3) / 4;
            }
            x -= PART_WIDTH;
            y -= PART_HEIGHT;
            matrix += 24;
            entry->palette = 7;
        } else if (sprite->large) {
            entry->affineMode = OBJ_AFFINE_DOUBLE;
            x *= 2;
            y = y * 2;
            if ((entry->hFlip == 1) && (x >= 0)) {
                x--;
            }
            if ((entry->vFlip == 1) && (y >= 0)) {
                y--;
            }
            matrix += 16;
        }

        if (matrix) {
            matrix += (entry->vFlip << 1) | entry->hFlip;
            entry->matrixLow = matrix;
            entry->hFlip = matrix >> 3;
            entry->vFlip = matrix >> 4;
        }

        {
            u32 bits = sprite->x << 23;
            int mask = OBJ_X_MASK;
            x += bits >> 23;
            wrappedX = x & mask;
        }
        y += sprite->y;
        entry->x = wrappedX;
        entry->y = y;
        if (entry->priority > 1u) {
            if (gClientState.flags & SPRITE_TRANSFER_A_FLAG) {
                if (gClientState.transferCountA < SPRITE_TRANSFER_LIMIT) {
                    int slot = gClientState.transferCountA;
                    G4SP01_PrepareSpriteTileTransfer(gSpriteTransfersA[slot].data, entry, slot);
                    gClientState.transferCountA++;
                }
            } else if (gClientState.transferCountB < SPRITE_TRANSFER_LIMIT) {
                int slot = gClientState.transferCountB;
                G4SP01_PrepareSpriteTileTransfer(gSpriteTransfersB[slot].data, entry, slot);
                gClientState.transferCountB++;
            }
        }
        if ((sprite->color & 4) && ((((u8 *) entry)[5] & 0xf0) == 0x70)) {
            entry->palette = sprite->color | 12;
        }
        entry->priority = 3;
        if ((gClientState.flags & OBJ_MOSAIC_MASK) && (gClientState.state == 1)) {
            entry->mosaic = 1;
        }
        gClientState.oamCount++;
    }
}
