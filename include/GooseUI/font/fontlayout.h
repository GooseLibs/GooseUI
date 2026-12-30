#ifndef _LIB_GOOSEUI_FONT_LAYOUT_H_
#define _LIB_GOOSEUI_FONT_LAYOUT_H_

#include "GooseUI/font/fontTypes.h"
#include "GooseUI/abstractions/iFont.h"


namespace GooseUI
{
    class fontLayout
    {
        std::vector<font::glyphPos> _glyphsPoses;

        public:
        void setText(const std::string& text, iFont* font);
        const std::vector<font::glyphPos>& getGlyphs() const;
    };
}


#endif /*_LIB_GOOSEUI_FONT_LAYOUT_H_*/