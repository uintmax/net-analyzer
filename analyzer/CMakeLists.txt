find_package(imgui CONFIG REQUIRED)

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
        src/PipeServer.cpp
        src/PipeServer.h
)

target_link_libraries(analyzer PRIVATE net_analyzer_protocol imgui::imgui d3d11 dxgi)
