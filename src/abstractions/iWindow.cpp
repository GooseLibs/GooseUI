#include "GooseUI/abstractions/iWindow.h"

#include <algorithm>


namespace GooseUI // PRIVATE
{
    void iWindow::addWidgetToQueue(iWidget *widget){ _widgets.push_back(widget); }
    void iWindow::removeWidgetFromQueue(iWidget *widget)
    {
        std::vector<iWidget*>::iterator target = std::find(_widgets.begin(), _widgets.end(), widget);
        if(target != _widgets.end()){ _widgets.erase(target); }
    }
}

#if defined(_WIN32)
    GooseUI::iWindow* GooseUI::createWindow(const windowCreationInfo &info)
    {
        
    }
#elif defined(__unix__) && !defined(__APPLE__)
    #if defined(GOOSEUI_HAS_X11)
    #endif

    #if defined(GOOSEUI_HAS_WAYLAND)
    #endif

    GooseUI::iWindow* GooseUI::createWindow(const windowCreationInfo &info)
    {
        #if defined(GOOSEUI_HAS_WAYLAND)
        const char* xdgSession = std::getenv("XDG_SESSION_TYPE");
        const char* wlDisplay = std::getenv("WAYLAND_DISPLAY");

        if(wlDisplay !=nullptr || (xdgSession && std::string(xdgSession) == "wayland")){ }
        #endif

        #if defined(GOOSEUI_HAS_X11)
        #endif

        return nullptr;
    }
#endif