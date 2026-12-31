#ifndef _LIB_GOOSEUI_TEXT_H_
#define _LIB_GOOSEUI_TEXT_H_

#include <GooseUI/graphics/style.h>

#include <string>


namespace GooseUI
{
    class iFont; // FORWARD DECLERATION
    
    class text
    {
        static void _bitmap(iFont *font, const std::string &text, int X, int Y, float scale, const color &color);
        static void _sdf(iFont *font, const std::string &text, int X, int Y, float scale, const color &color);

        public:
        static void draw(iFont *font, const std::string &text, int X, int Y, float scale, const color &color);
        static void getSize(iFont *font, const std::string &text, float scale, int& outWidth, int &outHeight);
    };
}


#endif /*_LIB_GOOSEUI_TEXT_H_*/