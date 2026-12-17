#ifndef NET_ANALYZER_EVENTBUFFER_H
#define NET_ANALYZER_EVENTBUFFER_H

#include <mutex>
#include <vector>

#include "IpcProtocol.h"

// Hands events from the pipe thread to the UI thread.
class EventBuffer {
public:
  void push(const ipc::CallEvent &event) {
    std::lock_guard lock(m);
    pending.push_back(event);
  }

  void take_all(std::vector<ipc::CallEvent> &out) {
    std::lock_guard lock(m);
    out.insert(out.end(), pending.begin(), pending.end());
    pending.clear();
  }

private:
  std::mutex m;
  std::vector<ipc::CallEvent> pending;
};

#endif //NET_ANALYZER_EVENTBUFFER_H
