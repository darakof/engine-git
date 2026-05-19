#ifndef FONT_H
#define FONT_H

 // For Renderer_Handle
#include "cglm/types.h"
#include "stb_truetype.h" // stb_truetype is now a dependency

#define FONT_ATLAS_WIDTH  512
#define FONT_ATLAS_HEIGHT 512
#define FONT_FIRST_CHAR   32  // Start at the space character
#define FONT_CHAR_COUNT   95  // To character 126 (~)

// Holds the GPU texture and the character data for a baked font
typedef struct {
    unsigned int texture_handle;
    stbtt_bakedchar char_data[FONT_CHAR_COUNT];
} FontAtlas;

// Function prototypes
FontAtlas* Font_Load(const char* ttf_path, float font_pixel_height);
void Font_Delete(FontAtlas* font);

#endif // FONT_H
