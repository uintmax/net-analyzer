#ifndef NET_ANALYZER_STATUSBAR_H
#define NET_ANALYZER_STATUSBAR_H

#include <span>
#include "IpcProtocol.h"

class StatusBar {
public:
  void draw(std::span<const ipc::CallEvent> events);
};


#endif //NET_ANALYZER_STATUSBAR_H
