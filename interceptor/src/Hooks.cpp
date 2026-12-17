#include "Hooks.h"
#include <chrono>

namespace {
  void post_event(ipc::CallType type, SOCKET s, int len, int flags, int result,
                  void *return_address) {
    auto *out = hooks::sender.load();
    if (!out)
      return;

    using namespace std::chrono;
    out->post({
        .timestamp_us = duration_cast<microseconds>(
            system_clock::now().time_since_epoch()).count(),
        .socket = static_cast<std::uint64_t>(s),
        .return_address = reinterpret_cast<std::uint64_t>(return_address),
        .pid = GetCurrentProcessId(),
        .tid = GetCurrentThreadId(),
        .type = type,
        .length = len,
        .result = result,
        .flags = flags,
    });
  }
}


namespace hooks {
  std::atomic<EventSender *> sender = nullptr;

  send_t original_send = nullptr;

  int WSAAPI hook_send(SOCKET s, const char *buf, int len, int flags) {
    std::println("[send] socket={:#x} buf={} len={} flags={:b} | retaddr={}", s,
                 static_cast<const void *>(buf), len, flags, _ReturnAddress());
    const auto ret = original_send(s, buf, len, flags);
    post_event(ipc::CallType::send, s, len, flags, ret, _ReturnAddress());
    return ret;
  }

  recv_t original_recv = nullptr;

  int WSAAPI hook_recv(SOCKET s, char *buf, int len, int flags) {
    const auto ret = original_recv(s, buf, len, flags);
    std::println("[recv] socket={:#x} buf={} len={} flags={:b} | retaddr={}", s,
                 static_cast<void *>(buf), len, flags, _ReturnAddress());
    post_event(ipc::CallType::recv, s, len, flags, ret, _ReturnAddress());
    return ret;
  }
}