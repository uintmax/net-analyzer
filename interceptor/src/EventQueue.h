#ifndef NET_ANALYZER_EVENTQUEUE_H
#define NET_ANALYZER_EVENTQUEUE_H

#include <condition_variable>
#include <cstddef>
#include <cstdint>
#include <mutex>
#include <stop_token>
#include <utility>
#include <vector>
#include "IpcProtocol.h"

class EventQueue {
public:
  explicit EventQueue(std::size_t capacity);

  bool try_push(const ipc::CallEvent &event);

  void pop_all(std::vector<ipc::CallEvent> &out, std::stop_token st);

  std::uint64_t dropped() const;

private:
  mutable std::mutex m;
  std::condition_variable_any cv;
  std::vector<ipc::CallEvent> events;
  std::size_t max_events;
  std::uint64_t dropped_events = 0;
};

#endif //NET_ANALYZER_EVENTQUEUE_H