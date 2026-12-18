find_package(imgui CONFIG REQUIRED)
find_package(implot CONFIG REQUIRED)

add_executable(analyzer src/main.cpp
        src/ui/Ui.cpp
        src/ui/Ui.h
        src/ui/StatusBar.cpp
        src/ui/StatusBar.h
        src/ui/AppWindow.cpp
        src/ui/AppWindow.h
        src/ui/EventTable.cpp
        src/ui/EventTable.h
        src/EventBuffer.h
        src/EventBuffer.cpp
        src/PipeServer.cpp
        src/PipeServer.h
        src/ui/EventPlot.cpp
        src/ui/EventPlot.h
)

target_link_libraries(analyzer PRIVATE net_analyzer_protocol imgui::imgui implot::implot d3d11 dxgi)
