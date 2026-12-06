#pragma once

#include <ctype.h>
#include <stdint.h>
#include <string.h>

namespace cl_vita {

// Pure whole-word boolean parser & disable-first runtime feature toggle decision.
// Avoids two classic Vita A/B testing traps (vita-port-skill runtime.md §5c / measurement.md §2.10):
//  1) Testing presence instead of value (VAR=0 silently enables) or first-char ('off' starts with 'o').
//  2) Checking enable before disable (control arm cannot force feature OFF) or relying only on getenv()
//     on a console with no shell (must ship BOTH enable and disable marker files under ux0:data/).
inline bool parse_flag_value_enabled(const char* val) noexcept {
  if (!val || val[0] == '\0') return false;
  char lower[16]{};
  size_t n = 0U;
  while (val[n] != '\0' && n + 1U < sizeof(lower)) {
    lower[n] = static_cast<char>(tolower(static_cast<unsigned char>(val[n])));
    ++n;
  }
  lower[n] = '\0';
  if (strcmp(lower, "0") == 0 ||
      strcmp(lower, "no") == 0 ||
      strcmp(lower, "off") == 0 ||
      strcmp(lower, "false") == 0 ||
      strcmp(lower, "disable") == 0 ||
      strcmp(lower, "disabled") == 0) {
    return false;
  }
  return true;
}

// Strict precedence: disable_file > disable_env > enable_env > enable_file > default_on.
inline bool resolve_runtime_toggle(bool disable_file_exists,
                                   const char* disable_env_val,
                                   const char* enable_env_val,
                                   bool enable_file_exists,
                                   bool default_on = false) noexcept {
  if (disable_file_exists) return false;
  if (parse_flag_value_enabled(disable_env_val)) return false;
  if (enable_env_val != nullptr && enable_env_val[0] != '\0') {
    return parse_flag_value_enabled(enable_env_val);
  }
  if (enable_file_exists) return true;
  return default_on;
}

enum class CpuCore : uint8_t { User0 = 0, User1 = 1, User2 = 2, System = 3 };
enum class ThreadRole : uint8_t { Main, Audio, Worker, Other };

struct FourthCoreProbe {
  bool attempted = false;
  int set_result = 0;
  int readback = 0;
  bool accepted = false;
  const char* verdict = "not probed";
};

void cpu_placement_init() noexcept;
int cpu_register_current_thread(const char* name, ThreadRole role, CpuCore preferred) noexcept;
int cpu_register_thread_id(int thid, const char* name, ThreadRole role, CpuCore preferred) noexcept;
bool cpu_pinning_requested() noexcept;
int cpu_apply_pinning(bool pin_main_and_workers) noexcept;
const FourthCoreProbe& cpu_fourth_core_probe() noexcept;
void cpu_placement_log_census() noexcept;

} // namespace cl_vita
