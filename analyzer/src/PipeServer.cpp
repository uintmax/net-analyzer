#include "PipeServer.h"

#include <windows.h>

namespace {
  bool read_exact(HANDLE pipe, void *data, DWORD size) {
    auto *p = static_cast<char *>(data);
    while (size > 0) {
      DWORD n = 0;
      if (!ReadFile(pipe, p, size, &n, nullptr) || n == 0)
        return false;
      p += n;
      size -= n;
    }
    return true;
  }
}

PipeServer::PipeServer(EventBuffer &buffer)
  : buffer(buffer), thread([this](std::stop_token st) { run(st); }) {
}

void PipeServer::run(std::stop_token st) {
  while (!st.stop_requested()) {
    HANDLE pipe = CreateNamedPipeW(
        ipc::pipe_name, PIPE_ACCESS_INBOUND,
        PIPE_TYPE_BYTE | PIPE_READMODE_BYTE | PIPE_WAIT |
        PIPE_REJECT_REMOTE_CLIENTS,
        1, 0, 64 * 1024, 0, nullptr);
    if (pipe == INVALID_HANDLE_VALUE)
      return;

    const bool connected = ConnectNamedPipe(pipe, nullptr) ||
                           GetLastError() == ERROR_PIPE_CONNECTED;
    if (connected) {
      ipc::CallEvent event;
      while (read_exact(pipe, &event, sizeof(event)))
        buffer.push(event);
    }

    CloseHandle(pipe);
  }
}

PipeServer::~PipeServer() {
  thread.request_stop();

  const HANDLE h = thread.native_handle();
  while (WaitForSingleObject(h, 10) == WAIT_TIMEOUT)
    CancelSynchronousIo(h);
}