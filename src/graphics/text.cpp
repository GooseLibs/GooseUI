#include "GooseUI/graphics/text.h"
#include "GooseUI/graphics/context.h"

#include "GooseUI/font/fontlayout.h"

#include "GooseUI/abstractions/iFont.h"


namespace GooseUI // Local
{
    static void _uploadFontAtlas(fontAtlas &atlas)
    {
        if(atlas.isUploaded()){ return; }
        unsigned int id = context::getRenderer()->uploadTexture(atlas.getPixels().data(), atlas.getWidth(), atlas.getHeight(), true, true);
        
        atlas.setid(id);
        atlas.uploaded();
    }
}

namespace GooseUI // Private
{
    void text::_sdf(iFont *font, const std::string &text, int X, int Y, float scale, const color &color)
    {
        
    }
    
    void text::_bitmap(iFont *font, const std::string &text, int X, int Y, float scale, const color &color)
    {
        fontAtlas& atlas = *font->fontAtlas();

        fontLayout layout;
        layout.setText(text, font);

        _uploadFontAtlas(atlas);

        for(const font::glyphPos &glyphPos : layout.getGlyphs())
        {
            if (glyphPos.g->width == 0 || glyphPos.g->height == 0){ X += glyphPos.g->xAdvance * scale; continue; }
            context::getRenderer()->drawTexture(
                atlas.getId(), 
                X, Y + (glyphPos.g->yOffset * scale), 
                glyphPos.g->width * scale, -glyphPos.g->height * scale, 
                glyphPos.g->u0, glyphPos.g->u1, 
                glyphPos.g->v0, glyphPos.g->v1, 
                color
            );

            X += (glyphPos.g->xAdvance * scale) + scale;
        }
    }
}

namespace GooseUI // Public
{
    void text::draw(iFont *font, const std::string &text, int X, int Y, float scale, const color &color)
    {
        switch(font->getFontData().fontType) 
        {
            case font::type::SDF:
            {
                _sdf(font, text, X, Y, scale, color);
            }
            default: // Bitmap
            {
                _bitmap(font, text, X, Y, scale, color);
            }
        }
    }
    
    void text::getSize(iFont *font, const std::string &text, float scale, int &outWidth, int &outHeight)
    {
        fontLayout layout;
        layout.setText(text, font);

        outHeight = 0;
        outWidth = 0;

        for(const font::glyphPos& glyphPos : layout.getGlyphs())
        {
            if(glyphPos.g->width == 0 || glyphPos.g->height == 0)
            {
                outWidth += glyphPos.g->xAdvance * scale;
            }else 
            {
                outWidth += (glyphPos.g->xAdvance * scale) + scale;
                if(glyphPos.g->height * scale > outHeight){ outHeight = glyphPos.g->height * scale; }
            }
        }
    }
}