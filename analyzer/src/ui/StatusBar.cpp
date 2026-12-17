#include "StatusBar.h"
#include <imgui.h>
#include <chrono>

using namespace std::chrono;

void StatusBar::draw(std::span<const ipc::CallEvent> events) {
  ImGui::Text("Events: %zu", events.size());
  ImGui::SameLine();

  if (events.empty()) {
    ImGui::TextUnformatted("| No events yet");
    return;
  }

  const sys_time<microseconds> last_event{
      microseconds{events.back().timestamp_us}};
  const duration<double> time_diff = system_clock::now() - last_event;
  ImGui::Text("| Last event: %.1f s ago", time_diff.count());
}