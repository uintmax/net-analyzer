add_library(net_analyzer_protocol INTERFACE
        include/IpcProtocol.h)
target_include_directories(net_analyzer_protocol INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include)