#include "EventBuffer.h"

void EventBuffer::push(const ipc::CallEvent &event) {
  std::lock_guard lock(m);
  pending.push_back(event);
}

void EventBuffer::take_all(std::vector<ipc::CallEvent> &out) {
  std::lock_guard lock(m);
  out.insert(out.end(), pending.begin(), pending.end());
  pending.clear();
}