#ifndef _LIB_GOOSEUI_IWINDOW_H_
#define _LIB_GOOSEUI_IWINDOW_H_

#include "GooseUI/graphics/clientDecoration.h"
#include "GooseUI/graphics/style.h"

#include <string>


namespace GooseUI
{
    class evtDispatcher; // FORWARD DECLERATION
    class iWidget;       // FORWARD DECLERATION
    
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

    enum class displayService
    {
        win32,
        x11,
        wayland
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
        friend class iWidget;
        void addWidgetToQueue(iWidget *widget);
        void removeWidgetFromQueue(iWidget *widget);

        protected:
        std::vector<iWidget*> _widgets;
        clientTitleBarData* _clientDecorations = nullptr;

        color _backgroundColor;
        bool _running;

        public:

        // -- Individual Platform
        virtual ~iWindow() = default;
        virtual displayService getDisplayService() const = 0;

        // Configuration
        virtual void setDecorations(const decorationCreationInfo& info) = 0;

        // Size
        virtual void setSize(int width, int height) = 0;
        virtual void isResizeable(bool isResizeable) = 0;
            
        virtual void maximize() = 0;
        virtual void minimize() = 0;
        virtual void restoreSize() = 0;

        virtual int getWidth() = 0;
        virtual int getHeight() = 0;

        // Visiblity
        virtual void isAllwaysOnTop(bool isOnTop) = 0;
        
        virtual void show() = 0;
        virtual void hide() = 0;
        virtual void close() = 0;

        // Rendering
        virtual void renderWidgets() = 0;
        virtual void handelEvents() = 0;

        // -- Default
        bool isRunning() const { return _running; }
        iWidget* getClientDecorations(){ if(_clientDecorations != nullptr){ return _clientDecorations->bar; } return nullptr; };
        void setBackgroundColor(color &color){ _backgroundColor = color; }
    };

    iWindow* createWindow(const windowCreationInfo& info);
}


#endif /*_LIB_GOOSEUI_IWINDOW_H_*/