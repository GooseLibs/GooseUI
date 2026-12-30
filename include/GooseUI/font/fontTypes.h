#ifndef _LIB_GOOSEUI_FONT_TYPES_H_
#define _LIB_GOOSEUI_FONT_TYPES_H_

#include <variant>


namespace GooseUI
{
    namespace font
    {
        struct glyph
        {
            float xAdvance;
            float xOffset, yOffset;
            float width, height;
            float u0, u1, v0, v1;
    
            float paddingLeft   = 0.0f;
            float paddingTop    = 0.0f;
            float paddingRight  = 0.0f;
            float paddingBottom = 0.0f;
        };
    
        struct glyphPos
        {
            const glyph* g;
            float x, y;
        };
    
        struct BITMAP_CFG
        {
            bool createMipmaps = false;         // Should we use the multi-bitmap scale method
            int mipmap_amount = 0;              // How many bitmap to make for this font? - Only create larger ones
            int mipmap_sizeRatio = 1;           // How much should each bitmap scale? - Add to scale factor
        };
            
        struct SDF_CFG
        {
            bool enableMsdf = true;             // Enable Multi-channel SDF
            int pixelRange = 4;                 // Distance of glyph edge to edge of texture (pixels)
            int upsacleRes = 32;                // Resolution for a single texture glyph
        };

        enum class type
        {
            bitmap,
            SDF
        };

        struct data
        {
            int size = 0;
            
            type fontType = type::bitmap;
            std::variant<BITMAP_CFG, SDF_CFG> advanceConfiguration = BITMAP_CFG();
        };
    }
}


#endif /*_LIB_GOOSEUI_FONT_TYPES_H_*/