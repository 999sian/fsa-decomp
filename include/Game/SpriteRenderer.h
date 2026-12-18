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
    SPRITE_FILTER_TEXTURES = 0xe428,
    SPRITE_CIRCLE_TEXTURE = 0xe454,
};

enum SpriteRendererCapacity {
    SPRITE_VERTEX_BUFFER_COUNT = 2,
    SPRITE_POSITION_COLOR_CAPACITY = 0x1081,
    SPRITE_TEXCOORD_CAPACITY = 0x1000,
    SPRITE_FILTER_TEXTURE_COUNT = 10,
};

#endif
