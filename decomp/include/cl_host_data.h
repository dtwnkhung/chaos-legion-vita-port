#pragma once
// Host fixture support only. Never changes process cwd or redirects writes.
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <string>
#include <vector>
#include <dlfcn.h>
#if defined(__APPLE__)
#include <mach-o/dyld.h>
#else
#include <unistd.h>
#endif

namespace cl_host {
inline std::string normalized(const char* value) {
  std::string path = value ? value : "";
  std::replace(path.begin(), path.end(), '\\', '/');
  return path;
}
inline const std::vector<std::filesystem::path>& data_candidates() {
  static const auto candidates = [] {
    namespace fs = std::filesystem;
    std::vector<fs::path> dirs;
    Dl_info module{};
    if (dladdr(reinterpret_cast<void*>(&data_candidates), &module) && module.dli_fname)
      dirs.push_back(fs::absolute(module.dli_fname).parent_path());
    char exe[4096] = {};
#if defined(__APPLE__)
    uint32_t capacity = sizeof(exe);
    if (_NSGetExecutablePath(exe, &capacity) == 0) dirs.push_back(fs::absolute(exe).parent_path());
#else
    const auto count = readlink("/proc/self/exe", exe, sizeof(exe)-1);
    if (count > 0) { exe[count] = '\0'; dirs.push_back(fs::path(exe).parent_path()); }
#endif
    std::vector<fs::path> roots;
    for (auto dir : dirs) {
      while (!dir.empty()) {
        roots.push_back(dir);
        roots.push_back(dir / "Chaos_Legion_(ran setup)");
        const auto parent = dir.parent_path();
        if (parent == dir) break;
        dir = parent;
      }
    }
    return roots;
  }();
  return candidates;
}
inline FILE* open_data(const char* value) {
  if (!value || !*value) return nullptr;
  if (FILE* f = std::fopen(value, "rb")) return f; // preserve literal fixture filenames
  const auto path = std::filesystem::path(normalized(value));
  if (path.is_absolute()) return std::fopen(path.c_str(), "rb");
  if (const char* root = std::getenv("CL_DATA_ROOT")) {
    if (*root) {
      if (FILE* f = std::fopen((std::filesystem::path(root) / path).c_str(), "rb")) return f;
    }
  }
  if (FILE* f = std::fopen(path.c_str(), "rb")) return f;
  // Retain legacy lookup orders for runs from the repo and build directories.
  for (const char* prefix : {"../Chaos_Legion_(ran setup)", "Chaos_Legion_(ran setup)", "../../Chaos_Legion_(ran setup)"})
    if (FILE* f = std::fopen((std::filesystem::path(prefix) / path).c_str(), "rb")) return f;
  for (const auto& root : data_candidates())
    if (FILE* f = std::fopen((root / path).c_str(), "rb")) return f;
  return nullptr;
}
}
