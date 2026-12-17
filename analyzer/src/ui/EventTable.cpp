#include "EventTable.h"
#include <imgui.h>
#include <string>
#include <format>
#include <chrono>

namespace {
  const char *call_name(ipc::CallType type) {
    switch (type) {
    case ipc::CallType::send: return "send";
    case ipc::CallType::recv: return "recv";
    }
    return "?";
  }

  std::string format_time(std::int64_t timestamp_us) {
    using namespace std::chrono;
    const sys_time<microseconds> t{microseconds{timestamp_us}};
    return std::format("{:%H:%M:%S}",
                       zoned_time{current_zone(), floor<milliseconds>(t)});
  }

  void text_cell(const std::string &text) {
    ImGui::TableNextColumn();
    ImGui::TextUnformatted(text.c_str());
  }
}


void EventTable::draw(std::span<const ipc::CallEvent> events) {

  constexpr ImGuiTableFlags flags =
      ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg |
      ImGuiTableFlags_Resizable | ImGuiTableFlags_ScrollY;
  if (ImGui::BeginTable("events", 6, flags,
                        ImVec2(0, -ImGui::GetTextLineHeightWithSpacing()))) {
    ImGui::TableSetupScrollFreeze(0, 1); // header stays visible
    ImGui::TableSetupColumn("Time");
    ImGui::TableSetupColumn("Call");
    ImGui::TableSetupColumn("Socket");
    ImGui::TableSetupColumn("Length");
    ImGui::TableSetupColumn("Result");
    ImGui::TableSetupColumn("Return address");
    ImGui::TableHeadersRow();

    ImGuiListClipper clipper;
    clipper.Begin(static_cast<int>(events.size()));
    while (clipper.Step()) {
      for (int row = clipper.DisplayStart; row < clipper.DisplayEnd; ++row) {
        const ipc::CallEvent &e = events[static_cast<std::size_t>(row)];
        ImGui::TableNextRow();
        text_cell(format_time(e.timestamp_us));
        text_cell(call_name(e.type));
        text_cell(std::format("{:#x}", e.socket));
        text_cell(std::format("{}", e.length));
        text_cell(std::format("{}", e.result));
        text_cell(std::format("{:#018x}", e.return_address));
      }
    }
    ImGui::EndTable();
  }
}