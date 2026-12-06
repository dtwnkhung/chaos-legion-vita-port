#pragma once

#include <ctype.h>
#include <stdint.h>
#include <string>
#include <unordered_map>
#include <vector>

namespace cl_decomp {

// Per-directory listing & negative miss cache for slow PS Vita ux0: storage.
// Enumerates each directory at most once via EnumFn(dir_full_path, out_names),
// eliminating repeated sceIoOpen/sceIoDopen/sceIoDread walks for mixed-case or
// missing loose assets (movies, optional textures, stage scripts).
// Pure C++ (no Vita headers) so host unit tests can verify every edge case.
class VitaFsCache {
 public:
  struct Stats {
    uint32_t dir_scans = 0U;
    uint32_t positive_hits = 0U;
    uint32_t negative_hits = 0U;
    uint32_t misses = 0U;
  };

  explicit VitaFsCache(const char* root = "ux0:data/chaos_legion") : root_(root ? root : "") {}

  void clear() {
    dirs_.clear();
    files_.clear();
    stats_ = Stats{};
  }

  const Stats& stats() const { return stats_; }

  static std::string normalize_rel(const char* rel) {
    if (!rel) return std::string();
    const char* p = rel;
    while (p[0] == '.' && (p[1] == '/' || p[1] == '\\')) p += 2;
    while (*p == '/' || *p == '\\') ++p;
    std::string out;
    out.reserve(64U);
    bool prev_slash = false;
    for (; *p; ++p) {
      char c = (*p == '\\') ? '/' : *p;
      if (c == '/') {
        if (prev_slash) continue;
        prev_slash = true;
      } else {
        prev_slash = false;
      }
      out.push_back(static_cast<char>(tolower(static_cast<unsigned char>(c))));
    }
    while (!out.empty() && out.back() == '/') out.pop_back();
    return out;
  }

  // EnumFn signature: bool(const std::string& full_dir_path, std::vector<std::string>& out_entries)
  template <typename EnumFn>
  bool resolve(const char* rel_path, std::string& out_full_path, EnumFn&& enum_dir) {
    const std::string key = normalize_rel(rel_path);
    if (key.empty()) return false;

    auto fit = files_.find(key);
    if (fit != files_.end()) {
      if (fit->second.empty()) {
        ++stats_.negative_hits;
        return false;
      }
      ++stats_.positive_hits;
      out_full_path = fit->second;
      return true;
    }

    ++stats_.misses;
    std::string cur_key;
    std::string cur_real = root_;
    size_t pos = 0U;
    while (pos < key.size()) {
      const size_t slash = key.find('/', pos);
      const std::string seg = (slash == std::string::npos)
          ? key.substr(pos)
          : key.substr(pos, slash - pos);
      if (seg.empty()) {
        if (slash == std::string::npos) break;
        pos = slash + 1U;
        continue;
      }

      const DirEntry& dir = get_or_scan_dir(cur_key, cur_real, enum_dir);
      if (!dir.exists) {
        files_[key] = std::string();
        return false;
      }
      auto eit = dir.entries.find(seg);
      if (eit == dir.entries.end()) {
        files_[key] = std::string();
        return false;
      }

      if (!cur_key.empty()) cur_key.push_back('/');
      cur_key += seg;
      cur_real.push_back('/');
      cur_real += eit->second;

      if (slash == std::string::npos) break;
      pos = slash + 1U;
    }

    files_[key] = cur_real;
    out_full_path = cur_real;
    return true;
  }

  // Invalidate cached state after writing/creating a file (e.g. CL_UD*.DAT, config.txt).
  void invalidate(const char* rel_path) {
    const std::string key = normalize_rel(rel_path);
    if (key.empty()) return;
    files_.erase(key);
    const size_t slash = key.rfind('/');
    const std::string parent_key = (slash == std::string::npos) ? std::string() : key.substr(0U, slash);
    dirs_.erase(parent_key);
    // Also erase any cached child paths under this key in case it was a directory.
    const std::string prefix = key + "/";
    for (auto it = files_.begin(); it != files_.end();) {
      if (it->first.size() >= prefix.size() && it->first.compare(0U, prefix.size(), prefix) == 0) {
        it = files_.erase(it);
      } else {
        ++it;
      }
    }
  }

 private:
  struct DirEntry {
    bool exists = false;
    std::unordered_map<std::string, std::string> entries;
  };

  template <typename EnumFn>
  const DirEntry& get_or_scan_dir(const std::string& dir_key,
                                  const std::string& full_dir,
                                  EnumFn&& enum_dir) {
    auto it = dirs_.find(dir_key);
    if (it != dirs_.end()) return it->second;

    ++stats_.dir_scans;
    DirEntry de{};
    std::vector<std::string> names;
    if (enum_dir(full_dir, names)) {
      de.exists = true;
      de.entries.reserve(names.size());
      for (const std::string& name : names) {
        std::string lower;
        lower.reserve(name.size());
        for (char c : name) {
          lower.push_back(static_cast<char>(tolower(static_cast<unsigned char>(c))));
        }
        de.entries[lower] = name;
      }
    }
    auto ins = dirs_.emplace(dir_key, static_cast<DirEntry&&>(de));
    return ins.first->second;
  }

  std::string root_;
  std::unordered_map<std::string, DirEntry> dirs_;
  std::unordered_map<std::string, std::string> files_;
  Stats stats_{};
};

} // namespace cl_decomp
