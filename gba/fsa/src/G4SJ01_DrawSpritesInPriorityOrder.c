int G4SJ01_GetObjectSpritePriority(struct Packed *);
void G4SJ01_DrawObjectSprite(struct Packed *);
struct Packed {
    u32 y : 8, x : 9, attributes : 15;
    u32 data;
};
extern struct Packed gObjectSprites[2 * OBJECTS_PER_LIST], gPlayerSprites[PLAYER_SPRITE_COUNT];
extern struct State030014F0 gClientState;
int G4SJ01_GetPlayerSpritePriority(int);
void G4SJ01_DrawPlayerSprite(int);

#define PLAYER_PRIORITY(i) G4SJ01_GetPlayerSpritePriority(i)
#define OBJECT_PRIORITY(i) G4SJ01_GetObjectSpritePriority(&gObjectSprites[i])
#define PLAYER_FIRST(i, j) (PLAYER_PRIORITY(i) > OBJECT_PRIORITY(j) || \
    (PLAYER_PRIORITY(i) == OBJECT_PRIORITY(j) && gPlayerSprites[i].y >= gObjectSprites[j].y))

/* Advance scale timers, then merge players and two object lists by descending priority and Y. */
void G4SJ01_DrawSpritesInPriorityOrder(void)
{
    int end, i, player, first, second;

    for (end = 0; end < PLAYER_SPRITE_COUNT; end++) {
        if (gClientState.scaleActive[end]) {
            if (gClientState.scaleTimer[end] <= SPRITE_SCALE_LAST_FRAME)
                gClientState.scaleTimer[end]++;
        } else {
            gClientState.scaleTimer[end] = 0;
        }
    }

    for (end = PLAYER_SPRITE_COUNT - 1; end > 0; end--) {
        for (i = 0; i < end; i++) {
            if (PLAYER_PRIORITY(i) < PLAYER_PRIORITY(i + 1) ||
                (PLAYER_PRIORITY(i) == PLAYER_PRIORITY(i + 1) &&
                 gPlayerSprites[i].y < gPlayerSprites[i + 1].y)) {
                u32 *left = (u32 *)&gPlayerSprites[i], *right = (u32 *)&gPlayerSprites[i + 1], tmp;
                tmp = *left;
                *left++ = *right;
                *right++ = tmp;
                tmp = *left;
                *left = *right;
                *right = tmp;
            }
        }
    }

    player = 0;
    first = 0;
    second = 0;
    while (first < OBJECTS_PER_LIST) {
        int x = gObjectSprites[first].x;
        if (x != SPRITE_UNUSED_X)
            break;
        first++;
    }
    while (second < OBJECTS_PER_LIST) {
        int x = gObjectSprites[second + OBJECTS_PER_LIST].x;
        if (x != SPRITE_UNUSED_X)
            break;
        second++;
    }

    while (player < PLAYER_SPRITE_COUNT || first < OBJECTS_PER_LIST || second < OBJECTS_PER_LIST) {
        if (player < PLAYER_SPRITE_COUNT &&
            (first >= OBJECTS_PER_LIST || PLAYER_FIRST(player, first)) &&
            (second >= OBJECTS_PER_LIST || PLAYER_FIRST(player, second + OBJECTS_PER_LIST))) {
            G4SJ01_DrawPlayerSprite(player);
            player++;
        } else if (first < OBJECTS_PER_LIST &&
                   (second >= OBJECTS_PER_LIST ||
                    OBJECT_PRIORITY(first) > OBJECT_PRIORITY(second + OBJECTS_PER_LIST) ||
                    (OBJECT_PRIORITY(first) == OBJECT_PRIORITY(second + OBJECTS_PER_LIST) &&
                     gObjectSprites[first].y >= gObjectSprites[second + OBJECTS_PER_LIST].y))) {
            G4SJ01_DrawObjectSprite(&gObjectSprites[first]);
            first++;
            while (first < OBJECTS_PER_LIST) {
                int x = gObjectSprites[first].x;
                if (x != SPRITE_UNUSED_X)
                    break;
                first++;
            }
        } else {
            G4SJ01_DrawObjectSprite(&gObjectSprites[second + OBJECTS_PER_LIST]);
            second++;
            while (second < OBJECTS_PER_LIST) {
                int x = gObjectSprites[second + OBJECTS_PER_LIST].x;
                if (x != SPRITE_UNUSED_X)
                    break;
                second++;
            }
        }
    }
}
#undef PLAYER_PRIORITY
#undef OBJECT_PRIORITY
#undef PLAYER_FIRST
