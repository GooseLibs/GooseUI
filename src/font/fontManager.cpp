#include "GooseUI/font/fontManager.h"
#include "GooseUI/font/fontTypes.h"

#include "GooseUI/abstractions/iFont.h"


namespace GooseUI
{
    fontManager& fontManager::instance()
    {
        static fontManager instance;
        return instance;
    }

    void fontManager::setFontFactory(void *factory)
    {
        if(_fontFactory){ return; }
        _fontFactory = factory;
    }

    void* fontManager::getFontFactory(){ return _fontFactory; }

    iFont* fontManager::getFont(const std::string &PathToFont, const font::data &fontData)
    {
        std::string key = PathToFont + "_" + ((fontData.fontType == font::type::bitmap) ? "bitmap" : "SDF") + "_" + std::to_string(fontData.size);

        std::unordered_map<std::string, iFont*>::iterator iterator = _fonts.find(key);
        if(iterator != _fonts.end()){ return iterator->second; }

        iFont* font = createFont();
        if(!font->load(PathToFont, fontData)){ return nullptr; }

        _fonts[key] = font;
        return _fonts[key];
    }
}