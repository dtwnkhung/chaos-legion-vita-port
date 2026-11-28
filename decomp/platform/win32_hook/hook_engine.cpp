#include "hook_engine.h"
#include <ctype.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

namespace cl_hook {

namespace {

constexpr size_t kMaxHooks = 512;
HookEntry g_hooks[kMaxHooks]{};
size_t g_num_hooks = 0;

struct IniOverride {
  uint32_t addr;
  HookMode mode;
};
IniOverride g_overrides[kMaxHooks]{};
size_t g_num_overrides = 0;
HookMode g_default_mode = HookMode::Disabled;

CRITICAL_SECTION g_cs;
bool g_cs_init = false;
FILE* g_log_file = nullptr;
char g_base_dir[MAX_PATH]{};

void trim_inplace(char* s) {
  if (!s) return;
  size_t len = strlen(s);
  while (len > 0 && (s[len - 1] == '\r' || s[len - 1] == '\n' || isspace(static_cast<unsigned char>(s[len - 1])))) {
    s[--len] = '\0';
  }
  char* p = s;
  while (*p && isspace(static_cast<unsigned char>(*p))) {
    ++p;
  }
  if (p != s) {
    memmove(s, p, strlen(p) + 1);
  }
}

HookMode parse_mode(const char* v) {
  if (!v) return HookMode::Disabled;
  if (_stricmp(v, "verify") == 0 || strcmp(v, "2") == 0) return HookMode::Verify;
  if (_stricmp(v, "true") == 0 || _stricmp(v, "on") == 0 || strcmp(v, "1") == 0) return HookMode::Enabled;
  return HookMode::Disabled;
}

void open_log_path(const char* path_spec) {
  if (!path_spec || !path_spec[0]) return;
  char full_path[MAX_PATH * 2]{};
  if (path_spec[0] == '\\' || path_spec[0] == '/' || (isalpha(static_cast<unsigned char>(path_spec[0])) && path_spec[1] == ':')) {
    snprintf(full_path, sizeof(full_path), "%s", path_spec);
  } else {
    snprintf(full_path, sizeof(full_path), "%s\\%s", g_base_dir, path_spec);
  }
  // Ensure parent directory exists (best-effort)
  char dir[MAX_PATH * 2]{};
  snprintf(dir, sizeof(dir), "%s", full_path);
  for (char* p = dir; *p; ++p) {
    if (*p == '/' || *p == '\\') {
      char ch = *p;
      *p = '\0';
      if (strlen(dir) > 2) {
        CreateDirectoryA(dir, nullptr);
      }
      *p = ch;
    }
  }
  g_log_file = fopen(full_path, "w");
}

void load_hooks_ini() {
  char ini_path[MAX_PATH + 32]{};
  snprintf(ini_path, sizeof(ini_path), "%s\\hooks.ini", g_base_dir);
  FILE* f = fopen(ini_path, "r");
  if (!f) {
    open_log_path("decomp_verify.log");
    hook_log("[hook] hooks.ini not found at %s; all hooks disabled\n", ini_path);
    return;
  }

  char line[512]{};
  char section[64]{};
  char log_path[MAX_PATH] = "decomp_verify.log";

  while (fgets(line, sizeof(line), f)) {
    char* comment = strpbrk(line, ";#");
    if (comment) *comment = '\0';
    trim_inplace(line);
    if (!line[0]) continue;

    if (line[0] == '[') {
      char* end = strchr(line, ']');
      if (end) {
        *end = '\0';
        strncpy(section, line + 1, sizeof(section) - 1);
        section[sizeof(section) - 1] = '\0';
        trim_inplace(section);
      }
      continue;
    }

    char* eq = strchr(line, '=');
    if (!eq) continue;
    *eq = '\0';
    char* key = line;
    char* val = eq + 1;
    trim_inplace(key);
    trim_inplace(val);

    if (_stricmp(section, "settings") == 0) {
      if (_stricmp(key, "log_path") == 0) {
        snprintf(log_path, sizeof(log_path), "%s", val);
      } else if (_stricmp(key, "default_mode") == 0) {
        g_default_mode = parse_mode(val);
      }
    } else if (_stricmp(section, "hooks") == 0) {
      if (g_num_overrides < kMaxHooks) {
        uint32_t addr = static_cast<uint32_t>(strtoul(key, nullptr, 0));
        if (addr != 0) {
          g_overrides[g_num_overrides++] = { addr, parse_mode(val) };
        }
      }
    }
  }
  fclose(f);

  open_log_path(log_path);
  hook_log("[hook] Loaded %s (%u overrides, default_mode=%u)\n",
           ini_path,
           static_cast<unsigned>(g_num_overrides),
           static_cast<unsigned>(g_default_mode));
}

bool write_jmp(uint32_t src_addr, void* dst_addr) {
  uint8_t* p = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(src_addr));
  DWORD old_prot = 0;
  if (!VirtualProtect(p, 5, PAGE_EXECUTE_READWRITE, &old_prot)) {
    return false;
  }
  const int32_t rel = static_cast<int32_t>(reinterpret_cast<uintptr_t>(dst_addr) - (static_cast<uintptr_t>(src_addr) + 5));
  p[0] = 0xE9;
  memcpy(p + 1, &rel, 4);
  DWORD dummy = 0;
  VirtualProtect(p, 5, old_prot, &dummy);
  FlushInstructionCache(GetCurrentProcess(), p, 5);
  return true;
}

bool restore_bytes(uint32_t src_addr, const uint8_t bytes[5]) {
  uint8_t* p = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(src_addr));
  DWORD old_prot = 0;
  if (!VirtualProtect(p, 5, PAGE_EXECUTE_READWRITE, &old_prot)) {
    return false;
  }
  memcpy(p, bytes, 5);
  DWORD dummy = 0;
  VirtualProtect(p, 5, old_prot, &dummy);
  FlushInstructionCache(GetCurrentProcess(), p, 5);
  return true;
}

HookEntry* find_hook(uint32_t addr) {
  for (size_t i = 0; i < g_num_hooks; ++i) {
    if (g_hooks[i].addr == addr) return &g_hooks[i];
  }
  return nullptr;
}

} // namespace

void hook_init(HMODULE self_module) {
  if (!g_cs_init) {
    InitializeCriticalSection(&g_cs);
    g_cs_init = true;
  }
  GetModuleFileNameA(self_module, g_base_dir, sizeof(g_base_dir));
  char* slash = strrchr(g_base_dir, '\\');
  if (slash) *slash = '\0';
  else strcpy(g_base_dir, ".");

  load_hooks_ini();
}

void hook_shutdown() {
  if (g_cs_init) EnterCriticalSection(&g_cs);
  for (size_t i = 0; i < g_num_hooks; ++i) {
    if (g_hooks[i].patched) {
      restore_bytes(g_hooks[i].addr, g_hooks[i].orig_bytes);
      g_hooks[i].patched = false;
    }
  }
  hook_log("[hook] Shutdown complete.\n");
  if (g_log_file) {
    fflush(g_log_file);
    fclose(g_log_file);
    g_log_file = nullptr;
  }
  if (g_cs_init) {
    LeaveCriticalSection(&g_cs);
    DeleteCriticalSection(&g_cs);
    g_cs_init = false;
  }
}

void hook_register(uint32_t addr, const char* name, void* replacement, void* verify_wrapper) {
  if (g_num_hooks >= kMaxHooks) return;
  HookEntry& e = g_hooks[g_num_hooks++];
  e.addr = addr;
  e.name = name;
  e.replacement = replacement;
  e.verify_wrapper = verify_wrapper;
  e.mode = g_default_mode;
  e.patched = false;
  memset(e.orig_bytes, 0, sizeof(e.orig_bytes));

  for (size_t i = 0; i < g_num_overrides; ++i) {
    if (g_overrides[i].addr == addr) {
      e.mode = g_overrides[i].mode;
      break;
    }
  }
}

void hook_apply_all() {
  for (size_t i = 0; i < g_num_hooks; ++i) {
    HookEntry& e = g_hooks[i];
    if (e.mode == HookMode::Disabled) {
      hook_log("[hook] SKIP   0x%08x (%s) [disabled]\n", e.addr, e.name);
      continue;
    }
    void* target = (e.mode == HookMode::Verify && e.verify_wrapper) ? e.verify_wrapper : e.replacement;
    if (!target) continue;
    memcpy(e.orig_bytes, reinterpret_cast<const void*>(static_cast<uintptr_t>(e.addr)), 5);
    if (write_jmp(e.addr, target)) {
      e.patched = true;
      hook_log("[hook] PATCH  0x%08x (%s) -> %p [mode=%s]\n",
               e.addr, e.name, target, e.mode == HookMode::Verify ? "verify" : "enabled");
    } else {
      hook_log("[hook] FAIL   0x%08x (%s) VirtualProtect failed (err=%lu)\n",
               e.addr, e.name, static_cast<unsigned long>(GetLastError()));
    }
  }
}

void hook_begin_orig_call(uint32_t addr) {
  if (g_cs_init) EnterCriticalSection(&g_cs);
  HookEntry* e = find_hook(addr);
  if (e && e->patched) {
    restore_bytes(e->addr, e->orig_bytes);
  }
}

void hook_end_orig_call(uint32_t addr) {
  HookEntry* e = find_hook(addr);
  if (e && e->patched) {
    void* target = (e->mode == HookMode::Verify && e->verify_wrapper) ? e->verify_wrapper : e->replacement;
    write_jmp(e->addr, target);
  }
  if (g_cs_init) LeaveCriticalSection(&g_cs);
}

void hook_log(const char* fmt, ...) {
  char buf[1024]{};
  va_list ap;
  va_start(ap, fmt);
  vsnprintf(buf, sizeof(buf), fmt, ap);
  va_end(ap);

  OutputDebugStringA(buf);
  if (g_log_file) {
    fputs(buf, g_log_file);
    fflush(g_log_file);
  }
}

} // namespace cl_hook
