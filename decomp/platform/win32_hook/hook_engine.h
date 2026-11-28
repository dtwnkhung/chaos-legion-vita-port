#pragma once

#include <stdint.h>
#include <windows.h>

namespace cl_hook {

enum class HookMode : uint8_t {
  Disabled = 0, // Original function runs untouched
  Enabled  = 1, // Patched JMP -> decompiled function
  Verify   = 2, // Patched JMP -> A/B verifier comparing original vs decompiled
};

struct HookEntry {
  uint32_t addr;
  const char* name;
  void* replacement;
  void* verify_wrapper;
  HookMode mode;
  bool patched;
  uint8_t orig_bytes[5];
};

void hook_init(HMODULE self_module);
void hook_shutdown();
void hook_register(uint32_t addr, const char* name, void* replacement, void* verify_wrapper);
void hook_apply_all();

// Temporarily unpatch / repatch a specific hook for A/B verification inside verify wrappers.
void hook_begin_orig_call(uint32_t addr);
void hook_end_orig_call(uint32_t addr);

void hook_log(const char* fmt, ...);

} // namespace cl_hook
