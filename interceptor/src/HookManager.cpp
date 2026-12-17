#include "HookManager.h"
#include <MinHook.h>

HookManager::HookManager() {
  if (MH_Initialize() != MH_OK)
    throw std::runtime_error("Failed to initialize minhook");

  try {

    LPVOID hook_state_send;
    if (MH_CreateHookApiEx(L"ws2_32.dll", "send", &hooks::hook_send,
                           reinterpret_cast<void **>(&hooks::original_send),
                           &hook_state_send) != MH_OK)
      throw std::runtime_error("Failed to hook ws2_32::send");
    hooks_map["send"] = hook_state_send;

    LPVOID hook_state_recv;
    if (MH_CreateHookApiEx(L"ws2_32.dll", "recv", &hooks::hook_recv,
                           reinterpret_cast<void **>(&hooks::original_recv),
                           &hook_state_recv) != MH_OK)
      throw std::runtime_error("Failed to hook ws2_32::recv");
    hooks_map["recv"] = hook_state_recv;
  } catch (const std::exception &e) {
    MH_Uninitialize();
    throw;
  }
}

void HookManager::enable_all() {
  if (MH_EnableHook(MH_ALL_HOOKS) != MH_OK)
    throw std::runtime_error("Failed to enable all hooks");
}

void HookManager::disable_all() {
  if (MH_DisableHook(MH_ALL_HOOKS) != MH_OK)
    throw std::runtime_error("Failed to disable all hooks");
}

HookManager::~HookManager() {
  for (const auto &[name, target] : hooks_map) {
    if (auto s = MH_RemoveHook(target); s != MH_OK)
      std::println(stderr, "Failed to remove {}: {}", name,
                   MH_StatusToString(s));
  }

  MH_Uninitialize();
}