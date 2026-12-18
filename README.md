# net-analyzer

Network traffic analysis tool for Windows


## Features

### Interceptor

- DLL that hooks Windows' socket APIs in target process
- Collects function arguments, return value and return address of each call
- Sends data via a pipe to the analyzer process

### Analyzer

- Displays socket API calls in a table and a live plot
- TODO: Lua scripting and maybe a Binja plugin to aid static analysis with collected data

## Build

The project can be built from the x64 Native Tools Command Prompt for VS.

`cmake --preset release`  
`cmake --build --preset release`


## Dependencies

The dependencies are installed automatically by vcpkg during
configuration. `VCPKG_ROOT` must point to your vcpkg installation.

- minhook
- imgui
- implot
- gtest