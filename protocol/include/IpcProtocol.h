#ifndef NET_ANALYZER_IPCPROTOCOL_H
#define NET_ANALYZER_IPCPROTOCOL_H

#include <cstdint>

namespace ipc {
  inline constexpr wchar_t pipe_name[] = LR"(\\.\pipe\net-analyzer)";

  enum class CallType : std::uint32_t {
    send = 1,
    recv = 2,
  };

  struct CallEvent {
    std::int64_t timestamp_us;
    std::uint64_t socket;
    std::uint64_t return_address;
    std::uint32_t pid;
    std::uint32_t tid;
    CallType type;
    std::int32_t length;
    std::int32_t result;
    std::int32_t flags;
  };
}

#endif //NET_ANALYZER_IPCPROTOCOL_H