#include <iostream>
#include <fstream>
#include <vector>
#include <cstdint>
#include <cstring>

#define STB_TRUETYPE_IMPLEMENTATION
#include "stb_truetype.h"

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

struct GlyphInfo {
    uint32_t codepoint;
    float advance;
    float planeBounds[4];
    float atlasBounds[4];
};

struct MyFontMetrics {
    float lineHeight;
    float ascender;
    float descender;
};

int main(int argc, char* argv[]) {
    if (argc < 5) {
        std::cout << "usage: fontgen <font.ttf> <outputName> <atlasWidth> <atlasHeight>\n";
        return 0;
    }

    const char* fontFile = argv[1];
    const char* outputName = argv[2];
    int atlasWidth = std::stoi(argv[3]);
    int atlasHeight = std::stoi(argv[4]);

    // Load TTF into memory
    std::vector<unsigned char> fontBuffer;
    {
        std::ifstream file(fontFile, std::ios::binary);
        fontBuffer = std::vector<unsigned char>((std::istreambuf_iterator<char>(file)),
                                                std::istreambuf_iterator<char>());
    }

    stbtt_fontinfo font;
    if (!stbtt_InitFont(&font, fontBuffer.data(), stbtt_GetFontOffsetForIndex(fontBuffer.data(), 0))) {
        std::cerr << "Failed to load font\n";
        return -1;
    }

    // Allocate atlas
    std::vector<unsigned char> atlas(atlasWidth * atlasHeight, 0);

    stbtt_pack_context packCtx;
    stbtt_PackBegin(&packCtx, atlas.data(), atlasWidth, atlasHeight, 0, 1, nullptr);
    stbtt_PackSetOversampling(&packCtx, 2, 2);

    const float fontPixelHeight = 40.0f;
    stbtt_packedchar packedChars[96]; // ASCII 32..126

    stbtt_PackFontRange(&packCtx, fontBuffer.data(), 0, fontPixelHeight, 32, 96, packedChars);
    stbtt_PackEnd(&packCtx);

    // Save PNG
    std::string pngPath = std::string(outputName) + ".png";
    stbi_write_png(pngPath.c_str(), atlasWidth, atlasHeight, 1, atlas.data(), atlasWidth);

    // Font metrics
    MyFontMetrics metrics;
    {
        float scale = stbtt_ScaleForPixelHeight(&font, fontPixelHeight);
        int ascent, descent, lineGap;
        stbtt_GetFontVMetrics(&font, &ascent, &descent, &lineGap);
        metrics.ascender = ascent * scale;
        metrics.descender = descent * scale;
        metrics.lineHeight = (ascent - descent + lineGap) * scale;
    }

    // Save glyph metadata
    std::string fontPath = std::string(outputName) + ".font";
    std::ofstream out(fontPath, std::ios::binary);

    // Write metrics
    out.write((char*)&metrics, sizeof(metrics));

    // Write glyphs
    for (int i = 0; i < 96; i++) {
        int codepoint = 32 + i;
        stbtt_packedchar &pc = packedChars[i];

        GlyphInfo g;
        g.codepoint = codepoint;
        g.advance = pc.xadvance;

        // Plane bounds (normalized to pixel height)
        g.planeBounds[0] = pc.xoff;
        g.planeBounds[1] = pc.yoff;
        g.planeBounds[2] = pc.xoff + (pc.x1 - pc.x0);
        g.planeBounds[3] = pc.yoff + (pc.y1 - pc.y0);

        // Atlas pixel bounds
        g.atlasBounds[0] = pc.x0;
        g.atlasBounds[1] = pc.y0;
        g.atlasBounds[2] = pc.x1;
        g.atlasBounds[3] = pc.y1;

        out.write((char*)&g, sizeof(g));
    }

    out.close();

    std::cout << "Done! Generated bitmap atlas + font metadata.\n";
    return 0;
}

