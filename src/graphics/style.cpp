#include "GooseUI/graphics/style.h"


namespace GooseUI // LOCAL
{
    static style _globalStyle;
}

namespace GooseUI // PUBLIC
{
    style &appStyle::getStyle(){ return _globalStyle; }
}