#ifndef _LIB_GOOSEUI_CLIENT_DECORATION_H_
#define _LIB_GOOSEUI_CLIENT_DECORATION_H_

#include "GooseUI/event/eventDispatcher.h"

#define DEF_GOOSE_UI_CLIENT_DECOR_BORDER_PADDING 3
#define DEF_GOOSE_UI_CLIENT_DECOR_BAR_HEIGHT 25


namespace GooseUI
{
    class iWindow; // FORWARD DECLERATION
    
    struct clientTitleBarData
    {
        evtDispatcher *evtDispatcher;

        clientTitleBarData() = default;
        ~clientTitleBarData()
        {
            
        }
    };

    enum class windowDecoration
    {
        client,
        server
    };
    
    class clientDecoration
    {
        public:
        static void create(windowDecoration type, clientTitleBarData *&titleBar, iWindow *iWindow, int evtID, evtDispatcher &evtDispatcher);
        static void destroy(clientTitleBarData *titleBar, int evtID, iWindow* iWindow);
        static void modifie();
    };
}


#endif /*_LIB_GOOSEUI_CLIENT_DECORATION_H_*/