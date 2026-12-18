#include "Ui.h"
#include <imgui.h>

void Ui::draw(std::span<const ipc::CallEvent> events) {
  const ImGuiViewport *vp = ImGui::GetMainViewport();
  ImGui::SetNextWindowPos(vp->WorkPos);
  ImGui::SetNextWindowSize(vp->WorkSize);
  ImGui::Begin("main", nullptr,
               ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove |
               ImGuiWindowFlags_NoSavedSettings);

  event_plot.draw(events);
  event_table.draw(events);
  status_bar.draw(events);

  ImGui::End();
}
