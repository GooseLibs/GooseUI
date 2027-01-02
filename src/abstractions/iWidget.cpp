#include "GooseUI/abstractions/iWidget.h"
#include "GooseUI/abstractions/iWindow.h"

#include "GooseUI/graphics/layout.h"


namespace GooseUI // PRIVATE
{
    void iWidget::preDraw()
    {
        if(_widget_host){ _visible = _widget_host->isVisible(); }
        if(_visible || !_host){ return; }

        if(_widget_host)
        {
            layout::calcWidgetLayout(
                true,
                _scaleing,
                _alignment,
                _restraints,
                _edgeDistanceArray,
                _widget_host->getWidth(),
                _widget_host->getHeight(),
                _widget_host->getPosX(),
                _widget_host->getPosY(),
                _X,
                _Y,
                _W,
                _H
            );
        }else
        {
            layout::calcWidgetLayout(
                false,
                _scaleing,
                _alignment,
                _restraints,
                _edgeDistanceArray,
                _host->getWidth(),
                _host->getHeight(),
                0,
                0,
                _X,
                _Y,
                _W,
                _H
            );
        }
    }
}

namespace GooseUI // Public
{
    // Parent = Window
    void iWidget::addToWindow(iWindow* window)
    {
        if(!window || _widget_host){ return; }
        
        _host = window;
        _host->addWidgetToQueue(this);
        
        layout::getInitalOffsets(
            _edgeDistanceArray, 
            _host->getWidth(), 
            _host->getHeight(),
            _X, _Y, 
            _W, _H
        );
    }
    
    void iWidget::removeFromWindow()
    {
        if(!_host|| _widget_host){ return; }
        
        _host->removeWidgetFromQueue(this);
        _host = nullptr;
    }
    
    // Parent = Widget
    void iWidget::setParent(iWidget* widget)
    {
        if(!widget || _host){ return; }
        
        _widget_host = widget; 
        
        _host = _widget_host->getWindow();
        _host->addWidgetToQueue(this);
        
        _restraints.minX = _widget_host->getPosX();
        _restraints.minY = _widget_host->getPosY();
        
        layout::getInitalOffsets(
            _edgeDistanceArray, 
            _widget_host->getWidth(), 
            _widget_host->getHeight(), 
            _X, _Y, 
            _W, _H
        );
    }
    
    void iWidget::removeParent()
    {
        if(!_widget_host){ return; }
        
        _host->removeWidgetFromQueue(this);
        
        _host = nullptr; 
        _widget_host = nullptr;
        
        _restraints.minX = 0;
        _restraints.minY = 0;
    }
}