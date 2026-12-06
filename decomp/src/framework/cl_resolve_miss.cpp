#include "cl_resolve_miss.h"
#include "cl_platform.h"
#include <atomic>
#include <cstdlib>
#include <mutex>
#include <set>
#include <string>
#include <utility>

namespace cl_decomp {
extern "C" void CL_CDECL CL_NoOp_00405ba0(void);
namespace {
std::atomic<uint64_t> miss_count{0};
std::mutex miss_mutex;
std::set<std::pair<uint32_t, std::string>> reported;
}

bool CL_IsOriginalNoOpVA(uint32_t va) {
  // Verified original 0x00405ba0: C3 (ret). Generated list contains only
  // evidenced function starts whose first instruction is a plain ret.
  switch (va) {
#include "cl_original_noop.inc"
    default: return false;
  }
}

uint64_t CL_ResolveMissCount() { return miss_count.load(); }

void* CL_ResolveMiss(uint32_t va, const char* table, uint32_t ctx) {
  if (!CL_IsOriginalNoOpVA(va)) {
    ++miss_count;
    {
      std::lock_guard<std::mutex> lock(miss_mutex);
      if (reported.emplace(va, table ? table : "<null>").second) {
        cl_plat_log("[VA-MISS] va=0x%08x table=%s ctx=0x%x\n",
                    va, table ? table : "<null>", ctx);
      }
    }
#ifdef CL_STRICT_VA_MISS
    std::abort();
#endif
  }
  return reinterpret_cast<void*>(&CL_NoOp_00405ba0);
}
} // namespace cl_decomp
