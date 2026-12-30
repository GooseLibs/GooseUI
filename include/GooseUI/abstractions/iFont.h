#ifndef _LIB_GOOSEUI_IFONT_H_
#define _LIB_GOOSEUI_IFONT_H_

#include "GooseUI/font/fontAtlas.h"
#include "GooseUI/font/fontTypes.h"

#include <cstdint>
#include <string>

namespace GooseUI
{
    class iFont
    {
        public:
        virtual ~iFont() = default;
        
        virtual bool load(const std::string &PathToFont, const font::data &fontData) = 0;
        
        virtual const font::glyph& getGlyph(uint32_t codepoint) = 0;
        virtual const font::data& getFontData() = 0;
        virtual fontAtlas* fontAtlas() = 0;
    };

    iFont* createFont();
}

#endif /*_LIB_GOOSEUI_IFONT_H_*/