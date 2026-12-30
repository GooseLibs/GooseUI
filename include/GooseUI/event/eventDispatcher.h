#ifndef _LIB_GOOSEUI_EVENT_DISPATCHER_H_
#define _LIB_GOOSEUI_EVENT_DISPATCHER_H_

#include "GooseUI/event/event.h"

#include <unordered_map>
#include <functional>


namespace GooseUI
{
    class evtDispatcher
    {
        std::unordered_map<int, std::function<void(event::data)>> EventsObj;

        public:
        void add(const int& eventID, std::function<void(event::data)> EvtCallback);
        void remove(const int& eventID);
        
        void dispatch(const int& eventID, const event::data& Evt);
    };
}


#endif /*_LIB_GOOSEUI_EVENT_DISPATCHER_H_*/