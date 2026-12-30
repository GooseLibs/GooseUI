#ifndef _LIB_GOOSEUI_IWIDGET_H_
#define _LIB_GOOSEUI_IWIDGET_H_


namespace GooseUI
{
    class iWindow;  // ABSTRACTION
    
    class iWidget
    {
        protected:
        iWindow* _host = nullptr;
        iWidget* _widget_host = nullptr;
    };
}


#endif /*_LIB_GOOSEUI_IWIDGET_H_*/