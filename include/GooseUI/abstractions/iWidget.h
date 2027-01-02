#ifndef _LIB_GOOSEUI_IWIDGET_H_
#define _LIB_GOOSEUI_IWIDGET_H_

#include "GooseUI/graphics/layout.h"
#include "GooseUI/event/event.h"


namespace GooseUI
{
    class iWindow;  // ABSTRACTION
    
    class iWidget
    {
        protected:
        iWindow* _host = nullptr;
        iWidget* _widget_host = nullptr;

        layout::restraints _restraints;
        layout::scale _scaleing;

        int _edgeDistanceArray[4];
        int _alignment;

        int _X, _Y;
        int _W, _H;
        
        bool _visible = false;

        void preDraw();

        public:

        // -- Individual
        virtual ~iWidget() = default;

        // core
        virtual void draw() = 0;
        virtual void poll(event::data data) = 0;

        // visbility
        virtual void show() { _visible = true; }
        virtual void hide() { _visible = false; }

        virtual void setSize(int width, int height) { _W = width, _H = height; };
        virtual void setPosistion(int X, int Y) { _X = X, _Y = Y; };
        virtual void setScaleRestraints(int minWidth, int minHeight, int maxWidth, int maxHeight) { _restraints.minWidth = minWidth; _restraints.minHeight = minHeight; _restraints.maxWidth = maxWidth; _restraints.maxHeight = maxHeight; };
        virtual void setPosRestraints(int minX, int minY, int maxX, int maxY) { _restraints.minX = minX; _restraints.minY = minY; _restraints.maxX = maxX; _restraints.maxY = maxY; };
            
        // -- Default
        void addToWindow(iWindow* window);
        void removeFromWindow();
        
        void setParent(iWidget* widget);
        void removeParent();

        // Returns
        iWindow* getWindow() const { return _host; }
        iWidget* getParent() const { return _widget_host; }

        bool isVisible() const { return _visible; }

        int getPosX() const { return _X; };
        int getPosY() const { return _Y; }
        int getWidth() const { return _W; }
        int getHeight() const { return _H; }
    };
}


#endif /*_LIB_GOOSEUI_IWIDGET_H_*/