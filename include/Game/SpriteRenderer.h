#ifndef GAME_SPRITE_RENDERER_H
#define GAME_SPRITE_RENDERER_H

enum SpriteRendererOffset {
    SPRITE_BG_PALETTES = 0xc,         /* u8*[3]: the background palettes, big endian RGB5A3 */
    SPRITE_BG_BRIGHT_PALETTES = 0x18, /* u8*[3]: brightened copies of them */
    SPRITE_UNPACK_BUFFER = 0xf8,      /* u8*: where compressed resources are unpacked */
    SPRITE_GBA_WINDOW = 0xfc,
    SPRITE_POSITION_BUFFERS = 0x100,
    SPRITE_COLOR_BUFFERS = 0x108,
    SPRITE_TEXCOORD_BUFFER = 0x110,
    SPRITE_BG_BACKDROP_COLORS = 0x114, /* u16[3]: color 0 of each background palette, which is drawn as transparent */
    SPRITE_FILTER_TEXTURES = 0xe428,
    SPRITE_CIRCLE_TEXTURE = 0xe454,
};

enum SpriteRendererCapacity {
    SPRITE_PALETTE_SIZE = 0x200, /* 256 colors of 2 bytes */
    SPRITE_UNPACK_BUFFER_SIZE = 0x8000,
    SPRITE_VERTEX_BUFFER_COUNT = 2,
    SPRITE_POSITION_COLOR_CAPACITY = 0x1081,
    SPRITE_TEXCOORD_CAPACITY = 0x1000,
    SPRITE_FILTER_TEXTURE_COUNT = 10,
};

#endif
