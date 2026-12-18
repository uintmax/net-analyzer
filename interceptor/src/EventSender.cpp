#include "EventSender.h"
#include <vector>
#include <windows.h>

EventSender::EventSender()
  : thread([this](std::stop_token st) { run(st); }) {
}

void EventSender::run(std::stop_token st) {
  std::vector<ipc::CallEvent> batch;
  HANDLE pipe = INVALID_HANDLE_VALUE;

  while (!st.stop_requested()) {
    queue.pop_all(batch, st);
    if (batch.empty())
      continue;

    if (pipe == INVALID_HANDLE_VALUE)
      pipe = CreateFileW(ipc::pipe_name, GENERIC_WRITE, 0, nullptr,
                         OPEN_EXISTING, 0, nullptr);
    if (pipe == INVALID_HANDLE_VALUE)
      continue;

    const auto bytes =
        static_cast<DWORD>(batch.size() * sizeof(ipc::CallEvent));
    DWORD written = 0;
    if (!WriteFile(pipe, batch.data(), bytes, &written, nullptr)) {
      CloseHandle(pipe);
      pipe = INVALID_HANDLE_VALUE;
    }
  }

  if (pipe != INVALID_HANDLE_VALUE)
    CloseHandle(pipe);
}

void EventSender::post(const ipc::CallEvent &event) {
  queue.try_push(event);
}