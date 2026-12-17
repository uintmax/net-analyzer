#ifndef NET_ANALYZER_PIPESERVER_H
#define NET_ANALYZER_PIPESERVER_H

#include <stop_token>
#include <thread>

#include "EventBuffer.h"

// Waits for the interceptor on the named pipe and pushes every
// received event into the buffer. Runs on its own thread.
class PipeServer {
public:
  explicit PipeServer(EventBuffer &buffer);

  ~PipeServer();

  PipeServer(const PipeServer &) = delete;

  PipeServer &operator=(const PipeServer &) = delete;

private:
  void run(std::stop_token st);

  EventBuffer &buffer;
  std::jthread thread;
};

#endif //NET_ANALYZER_PIPESERVER_H
