#ifndef NET_ANALYZER_HOOKS_H
#define NET_ANALYZER_HOOKS_H

#include <winsock2.h>
#include <print>
#include <intrin.h>
#include <atomic>
#include "EventSender.h"

namespace hooks {

  extern std::atomic<EventSender *> sender;

  using send_t = int(WSAAPI*)(SOCKET, const char *, int, int);
  extern send_t original_send;

  int WSAAPI hook_send(SOCKET s, const char *buf, int len, int flags);


  using recv_t = int(WSAAPI*)(SOCKET, char *, int, int);
  extern recv_t original_recv;

  int WSAAPI hook_recv(SOCKET s, char *buf, int len, int flags);

}


#endif //NET_ANALYZER_HOOKS_H