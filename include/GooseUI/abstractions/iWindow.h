#ifndef _LIB_GOOSEUI_IWINDOW_H_
#define _LIB_GOOSEUI_IWINDOW_H_

#include "GooseUI/graphics/clientDecoration.h"

#include <string>


namespace GooseUI
{
    class evtDispatcher; // FORWARD DECLERATION
    
    enum class displayPosistion
    {
        top,
        bottom,
        left,
        right,
        top_left,
        top_right,
        bottom_left,
        bottom_right,
        center
    };
    
    struct windowCreationInfo
    {
        std::string title = "GooseUI Window";

        int width = 800;
        int height = 800;

        displayPosistion posOnDisplay = displayPosistion::center;
    };

    struct decorationCreationInfo
    {
        evtDispatcher *evtDispatcher;
        windowDecoration type;

        std::string title = "GooseUI Window";

        bool visible = true;
        bool hasCloseButton = true;
        bool hasMinimizeButton = true;
        bool hasMaximizeButton = true;
    };
    
    class iWindow
    {
        public:
    };
}


#endif /*_LIB_GOOSEUI_IWINDOW_H_*/