#ifndef NET_ANALYZER_EVENTSENDER_H
#define NET_ANALYZER_EVENTSENDER_H
#include <stop_token>
#include <thread>
#include "EventQueue.h"
#include "IpcProtocol.h"

// Collects events from the hooks and writes them to the analyzer's pipe
// on its own thread. Hooks never block: when the queue is full, events
// are dropped.
class EventSender {
public:
  EventSender();

  EventSender(const EventSender &) = delete;

  EventSender &operator=(const EventSender &) = delete;

  void post(const ipc::CallEvent &event) { queue.try_push(event); }

private:
  void run(std::stop_token st);

  EventQueue queue{4096};
  std::jthread thread;
};


#endif //NET_ANALYZER_EVENTSENDER_H