#ifndef _LIB_GOOSEUI_FONT_MANAGER_H_
#define _LIB_GOOSEUI_FONT_MANAGER_H_

#include "GooseUI/font/fontTypes.h"

#include <string>
#include <unordered_map>


namespace GooseUI
{
    class iFont; // FORWARD DECLERATION
    
    class fontManager
    {
        fontManager() = default;

        void* _fontFactory = nullptr;
        std::unordered_map<std::string, iFont*> _fonts;

        public:
        static fontManager& instance();

        void setFontFactory(void* factory);
        void* getFontFactory();
            
        iFont* getFont(const std::string &PathToFont, const font::data &fontData);
    };
}


#endif /*_LIB_GOOSEUI_FONT_MANAGER_H_*/