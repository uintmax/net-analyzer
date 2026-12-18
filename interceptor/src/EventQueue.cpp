#include "EventQueue.h"

EventQueue::EventQueue(std::size_t capacity) : max_events(capacity) {
}

bool EventQueue::try_push(const ipc::CallEvent &event) {
  {
    std::lock_guard lock(m);
    if (events.size() >= max_events) {
      ++dropped_events;
      return false;
    }
    events.push_back(event);
  }
  cv.notify_one();
  return true;
}

void EventQueue::pop_all(std::vector<ipc::CallEvent> &out, std::stop_token st) {
  out.clear();
  std::unique_lock lock(m);
  cv.wait(lock, st, [&] { return !events.empty(); });
  std::swap(out, events);
}

std::uint64_t EventQueue::dropped() const {
  std::lock_guard lock(m);
  return dropped_events;
}