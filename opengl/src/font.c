#include "font.h"
#include "renderer.h"
#include "file.h" // For your File_Create function
#include <stdlib.h>

// stb_truetype needs to be implemented in one C file.
#define STB_TRUETYPE_IMPLEMENTATION
#include "stb_truetype.h"

FontAtlas* Font_Load(const char* ttf_path, float font_pixel_height) {
    // 1. Read the entire TTF file into memory
    File* ttf_file = File_Create(ttf_path);
    if (!ttf_file) {
        printf("ERROR::FONT: Failed to load TTF file: %s\n", ttf_path);
        return NULL;
    }

    // 2. Allocate memory for the font atlas bitmap (single channel: alpha)
    unsigned char* atlas_bitmap = (unsigned char*)malloc(FONT_ATLAS_WIDTH * FONT_ATLAS_HEIGHT);
    if (!atlas_bitmap) {
        printf("ERROR::FONT: Failed to allocate memory for font atlas.\n");
        File_Free(ttf_file);
        return NULL;
    }

    FontAtlas* font = (FontAtlas*)malloc(sizeof(FontAtlas));
    if (!font) {
        printf("ERROR::FONT: Failed to allocate memory for FontAtlas struct.\n");
        free(atlas_bitmap);
        File_Free(ttf_file);
        return NULL;
    }

    // 3. Use stb_truetype to bake the character glyphs into our bitmap
    int result = stbtt_BakeFontBitmap(
        (const unsigned char*)ttf_file->data,
        0,                      // font index (for TTC files)
        font_pixel_height,      // font height in pixels
        atlas_bitmap,           // target bitmap buffer
        FONT_ATLAS_WIDTH,       // bitmap width
        FONT_ATLAS_HEIGHT,      // bitmap height
        FONT_FIRST_CHAR,        // first character to bake
        FONT_CHAR_COUNT,        // number of characters to bake
        font->char_data         // output character data
    );

    if (result <= 0) {
        printf("ERROR::FONT: Failed to bake font bitmap. Not enough space in atlas?\n");
        free(atlas_bitmap);
        free(font);
        File_Free(ttf_file);
        return NULL;
    }

    // 4. Upload the bitmap to the GPU as a texture
    // The format is 1 for single-channel (GL_RED)
    font->texture_handle = Renderer_CreateTexture(atlas_bitmap, FONT_ATLAS_WIDTH, FONT_ATLAS_HEIGHT, 1);

    // 5. Clean up temporary buffers
    free(atlas_bitmap);
    File_Free(ttf_file);

    printf("Successfully loaded and baked font: %s\n", ttf_path);
    return font;
}

void Font_Delete(FontAtlas* font) {
    if (font) {
        // You should add a Renderer_DeleteTexture function to your renderer
        // glad_glDeleteTextures(1, &font->texture_handle);
        free(font);
    }
}
