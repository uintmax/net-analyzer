#ifndef NET_ANALYZER_HOOKMANAGER_H
#define NET_ANALYZER_HOOKMANAGER_H

#include "Hooks.h"
#include <stdexcept>
#include <unordered_map>
#include <string>
#include <print>

class HookManager {
public:
  HookManager();

  void enable_all();

  void disable_all();

  ~HookManager();

  HookManager(const HookManager &) = delete;

  HookManager &operator=(const HookManager &) = delete;

private:
  std::unordered_map<std::string, void *> hooks_map;
};

#endif //NET_ANALYZER_HOOKMANAGER_H