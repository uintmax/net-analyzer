#ifndef NET_ANALYZER_EVENTTABLE_H
#define NET_ANALYZER_EVENTTABLE_H

#include <span>
#include "IpcProtocol.h"

class EventTable {
public:
  void draw(std::span<const ipc::CallEvent> events);
};


#endif //NET_ANALYZER_EVENTTABLE_H
