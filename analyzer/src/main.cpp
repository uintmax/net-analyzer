#include <print>
#include <vector>
#include <stdexcept>
#include "ui/AppWindow.h"
#include "ui/Ui.h"
#include "IpcProtocol.h"
#include "PipeServer.h"
#include "EventBuffer.h"


int main() {
  try {
    EventBuffer buffer;
    PipeServer server{buffer};

    AppWindow window{L"net-analyzer", 1500, 1000};
    Ui ui;

    std::vector<ipc::CallEvent> events;

    while (window.begin_frame()) {
      buffer.take_all(events);
      ui.draw(events);
      window.end_frame();
    }
  } catch (const std::exception &e) {
    std::println(stderr, "net-analyzer: {}", e.what());
    return 1;
  }
  return 0;
}