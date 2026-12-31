#ifndef GAME_SPRITE_RENDERER_H
#define GAME_SPRITE_RENDERER_H

enum SpriteGridMode {
    SPRITE_GRID_HEIGHT = 1,
    SPRITE_GRID_MATRIX = 2,
};

enum SpriteRendererOffset {
    SPRITE_BG_ORIGIN_X = 0x2368,
    SPRITE_BG_ORIGIN_Y = 0x236c,
    SPRITE_BG_BUFFER_INDEX = 0x2388,
    SPRITE_GRID_ACTIVITY = 0xc21c,
    SPRITE_BG_CHAR_BANKS = 0x4, /* u8*[2] */
    SPRITE_BG_CHAR_BANK1 = 0x8,
    SPRITE_BG_TILE_COPY = 0x238c, /* u8*: copy of bank 1 bytes 0x200..0x2ff */
    SPRITE_BG_PALETTES = 0xc,         /* u8*[3]: the background palettes, big endian RGB5A3 */
    SPRITE_BG_BRIGHT_PALETTES = 0x18, /* u8*[3]: brightened copies of them */
    SPRITE_BG_TILE_PARTS = 0x24,      /* u16*: the four 8x8 tiles (BgTile bits) of each 16x16 map tile */
    SPRITE_BG_TILE_MAPS = 0x28,       /* u16*[8]: map tile numbers of each layer, in 2x2 blocks of 16x16 */
    SPRITE_UNPACK_BUFFER = 0xf8,      /* u8*: where compressed resources are unpacked */
    SPRITE_GBA_WINDOW = 0xfc,
    SPRITE_POSITION_BUFFERS = 0x100,
    SPRITE_COLOR_BUFFERS = 0x108,
    SPRITE_TEXCOORD_BUFFER = 0x110,
    SPRITE_BG_BACKDROP_COLORS = 0x114, /* u16[3]: color 0 of each background palette, which is drawn as transparent */
    SPRITE_BG_WIDTH_TILES = 0x2380,  /* s32: size of the room's background in 8x8 tiles */
    SPRITE_BG_HEIGHT_TILES = 0x2384, /* s32 */
    SPRITE_FILTER_TEXTURES = 0xe428,
    SPRITE_CIRCLE_TEXTURE = 0xe454,
};

enum SpriteHudContextOffset {
    SPRITE_CTX_MODE = 0x4c,
    SPRITE_CTX_FLAG_7F = 0x7f,
    SPRITE_CTX_PLAYER_MODES = 0x83, /* two bits per player */
};

enum SpriteRendererCapacity {
    SPRITE_TRAIL_COUNT = 0x100,
    SPRITE_PALETTE_SIZE = 0x200, /* 256 colors of 2 bytes */
    SPRITE_UNPACK_BUFFER_SIZE = 0x8000,
    SPRITE_VERTEX_BUFFER_COUNT = 2,
    SPRITE_POSITION_COLOR_CAPACITY = 0x1081,
    SPRITE_TEXCOORD_CAPACITY = 0x1000,
    SPRITE_FILTER_TEXTURE_COUNT = 10,
    SPRITE_BG_PALETTE_COUNT = 16,     /* 16-color palettes */
    SPRITE_BG_PALETTE_BYTES = 0x20,
    SPRITE_BG_BLOCK_SIZE = 16,        /* map tiles along each side of a tile map block */
    SPRITE_BG_VERTICES_PER_ROW = 65,  /* the position and color grid has a vertex at each 8x8 tile corner */
};

/* A background tile, laid out like a GBA tile map entry. */
enum BgTile {
    BG_TILE_FLIP_X = 0x400,
    BG_TILE_FLIP_Y = 0x800,
    BG_TILE_TEXCOORD_MASK = 0xfff, /* tile number and flips: index of a corner's texture coordinate */
    BG_TILE_PALETTE_SHIFT = 12,
    BG_TILE_PALETTE_MASK = 15,
};

#endif
