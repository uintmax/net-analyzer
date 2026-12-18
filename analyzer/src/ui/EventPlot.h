#ifndef NET_ANALYZER_EVENTPLOT_H
#define NET_ANALYZER_EVENTPLOT_H

#include <span>
#include "IpcProtocol.h"

class EventPlot {
public:
  void draw(std::span<const ipc::CallEvent> events);
};


#endif //NET_ANALYZER_EVENTPLOT_H