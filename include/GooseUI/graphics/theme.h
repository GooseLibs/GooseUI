#ifndef _LIB_GOOSEUI_THEME_H_
#define _LIB_GOOSEUI_THEME_H_

#include "GooseUI/graphics/style.h"


namespace GooseUI
{
    class theme
    {
        static style appStyle;

        public:
        static void loadSystemStyle();
        static style &getStyle();
    };
}


#endif /* _LIB_GOOSEUI_THEME_H_*/