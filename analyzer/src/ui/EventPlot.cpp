#include "EventPlot.h"

#include <array>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <imgui.h>
#include <implot.h>

namespace {
  constexpr std::int64_t window_seconds = 60;
  constexpr std::int64_t point_count = window_seconds + 1;
}

void EventPlot::draw(std::span<const ipc::CallEvent> events) {
  using namespace std::chrono;
  const auto now_us = duration_cast<microseconds>(
      system_clock::now().time_since_epoch()).count();
  const double now_s = static_cast<double>(now_us) / 1'000'000.0;

  const std::int64_t window_end = now_us / 1'000'000;
  const std::int64_t window_start = window_end - point_count;

  std::array<double, point_count> offsets{};
  std::array<double, point_count> counts{};
  for (std::int64_t i = 0; i < point_count; ++i)
    offsets[static_cast<std::size_t>(i)] =
        static_cast<double>(window_start + i + 1) - now_s;

  for (auto it = events.rbegin(); it != events.rend(); ++it) {
    if (it->timestamp_us < 0)
      continue;
    const std::int64_t second = it->timestamp_us / 1'000'000;
    if (second >= window_end)
      continue;
    if (second < window_start)
      break;
    counts[static_cast<std::size_t>(second - window_start)]++;
  }

  const ImVec2 size{-1, ImGui::GetFontSize() * 12};
  constexpr ImPlotFlags plot_flags =
      ImPlotFlags_NoTitle | ImPlotFlags_NoLegend | ImPlotFlags_NoMenus |
      ImPlotFlags_NoMouseText;

  ImPlot::PushStyleVar(ImPlotStyleVar_PlotPadding, ImVec2(4, 4));
  if (ImPlot::BeginPlot("##events", size, plot_flags)) {
    ImPlot::SetupAxes(nullptr, nullptr, 0,
                      ImPlotAxisFlags_AutoFit | ImPlotAxisFlags_RangeFit);
    ImPlot::SetupAxisLimits(ImAxis_X1, -static_cast<double>(window_seconds), 0,
                            ImPlotCond_Always);
    ImPlot::PlotShaded("events", offsets.data(), counts.data(),
                       static_cast<int>(point_count));
    ImPlot::PlotLine("events", offsets.data(), counts.data(),
                     static_cast<int>(point_count));
    ImPlot::EndPlot();
  }
  ImPlot::PopStyleVar();
}