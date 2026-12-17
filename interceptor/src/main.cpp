#include <windows.h>
#include <print>
#include <stdexcept>
#include "HookManager.h"
#include "EventSender.h"

DWORD WINAPI init_thread(LPVOID param) {
  const auto module = static_cast<HMODULE>(param);
  const bool console = AllocConsole();
  SetConsoleTitleW(L"net-analyzer");

  FILE *f = nullptr;
  freopen_s(&f, "CONOUT$", "w", stdout);
  freopen_s(&f, "CONOUT$", "w", stderr);
  freopen_s(&f, "CONIN$", "r", stdin);

  try {
    EventSender sender;
    HookManager manager;
    hooks::sender = &sender;
    std::println("net-analyzer: hooks installed");
    manager.enable_all();
    std::println("Press enter to unload");
    std::getchar();
    hooks::sender = nullptr;
  } catch (const std::exception &e) {
    std::println(stderr, "net-analyzer: {}", e.what());
    std::println("Press enter to unload");
    std::getchar();
  }
  std::println("Unloading net-analyzer");

  Sleep(100);

  // Only free if no console existed before injection
  if (console)
    FreeConsole();

  FreeLibraryAndExitThread(module, 0);
}


BOOL WINAPI DllMain(
    HINSTANCE hinstDLL, // handle to DLL module
    DWORD fdwReason, // reason for calling function
    LPVOID lpReserved) // reserved
{
  // Perform actions based on the reason for calling.
  switch (fdwReason) {
  case DLL_PROCESS_ATTACH:
    // Initialize once for each new process.
    // Return FALSE to fail DLL load.
    if (auto h = CreateThread(nullptr, 0, init_thread, hinstDLL, 0, nullptr))
      CloseHandle(h);
    break;
  }
  return TRUE; // Successful DLL_PROCESS_ATTACH.
}