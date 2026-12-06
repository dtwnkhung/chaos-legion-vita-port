#include "vita_cpu_placement.h"

#include <psp2/io/stat.h>
#include <psp2/kernel/clib.h>
#include <psp2/kernel/cpu.h>
#include <psp2/kernel/threadmgr.h>
#include <psp2/power.h>
#include <stdlib.h>

namespace cl_vita {
namespace {

constexpr int kMaxTrackedThreads = 16;

struct TrackedThread {
  int thid = -1;
  const char* name = nullptr;
  ThreadRole role = ThreadRole::Other;
  CpuCore preferred = CpuCore::User0;
  int original_mask = 0;
  int applied_mask = 0;
  bool applied = false;
};

TrackedThread g_threads[kMaxTrackedThreads];
int g_thread_count = 0;
bool g_inited = false;
bool g_pinned = false;
FourthCoreProbe g_fourth{};

const char* role_str(ThreadRole r) noexcept {
  switch (r) {
    case ThreadRole::Main: return "main";
    case ThreadRole::Audio: return "audio";
    case ThreadRole::Worker: return "worker";
    case ThreadRole::Other: return "other";
  }
  return "other";
}

int core_to_mask(CpuCore c) noexcept {
  switch (c) {
    case CpuCore::User0: return SCE_KERNEL_CPU_MASK_USER_0;
    case CpuCore::User1: return SCE_KERNEL_CPU_MASK_USER_1;
    case CpuCore::User2: return SCE_KERNEL_CPU_MASK_USER_2;
    case CpuCore::System: return SCE_KERNEL_CPU_MASK_SYSTEM;
  }
  return SCE_KERNEL_CPU_MASK_USER_0;
}

bool vita_file_exists(const char* path) noexcept {
  SceIoStat st{};
  return sceIoGetstat(path, &st) >= 0;
}

void probe_fourth_core() noexcept {
  g_fourth.attempted = true;
  const int thid = sceKernelGetThreadId();
  const int before = sceKernelGetThreadCpuAffinityMask(thid);
  const int want = SCE_KERNEL_CPU_MASK_USER_0 | SCE_KERNEL_CPU_MASK_SYSTEM;
  g_fourth.set_result = sceKernelChangeThreadCpuAffinityMask(thid, want);
  g_fourth.readback = sceKernelGetThreadCpuAffinityMask(thid);
  g_fourth.accepted = (g_fourth.set_result >= 0) && ((g_fourth.readback & SCE_KERNEL_CPU_MASK_SYSTEM) != 0);
  if (g_fourth.accepted) {
    g_fourth.verdict = "available (4th/system core released by kernel plugin)";
  } else if (g_fourth.set_result < 0) {
    g_fourth.verdict = "unavailable (CapUnlocker absent or inactive)";
  } else {
    g_fourth.verdict = "unavailable (kernel accepted call but cleared system bit)";
  }
  if (before >= 0) {
    sceKernelChangeThreadCpuAffinityMask(thid, before);
    g_fourth.readback = before;
  }
}

} // namespace

void cpu_placement_init() noexcept {
  if (g_inited) return;
  g_inited = true;
  probe_fourth_core();
}

int cpu_register_thread_id(int thid, const char* name, ThreadRole role, CpuCore preferred) noexcept {
  cpu_placement_init();
  if (thid < 0) return -1;
  for (int i = 0; i < g_thread_count; ++i) {
    if (g_threads[i].thid == thid) return i;
  }
  if (g_thread_count >= kMaxTrackedThreads) return -1;
  TrackedThread& e = g_threads[g_thread_count];
  e.thid = thid;
  e.name = name;
  e.role = role;
  e.preferred = preferred;
  e.original_mask = sceKernelGetThreadCpuAffinityMask(thid);
  e.applied_mask = e.original_mask;
  e.applied = (e.original_mask == core_to_mask(preferred));
  return g_thread_count++;
}

int cpu_register_current_thread(const char* name, ThreadRole role, CpuCore preferred) noexcept {
  return cpu_register_thread_id(sceKernelGetThreadId(), name, role, preferred);
}

bool cpu_pinning_requested() noexcept {
  return resolve_runtime_toggle(
      vita_file_exists("ux0:data/chaos_legion/no_pin_threads"),
      getenv("CL_NO_PIN_THREADS"),
      getenv("CL_PIN_THREADS"),
      vita_file_exists("ux0:data/chaos_legion/pin_threads"),
      false);
}

int cpu_apply_pinning(bool pin_main_and_workers) noexcept {
  cpu_placement_init();
  int ok = 0;
  for (int i = 0; i < g_thread_count; ++i) {
    TrackedThread& e = g_threads[i];
    if (e.role == ThreadRole::Other) continue;
    // Audio thread keeps its explicit Core 1 pin unless explicitly unpinned via no_pin_threads?
    // When pin_main_and_workers==false, leave Main unpinned (scheduler decides) while keeping
    // Audio's creation mask intact so default behavior matches v1.1.0 until A/B-tested on hardware.
    if (!pin_main_and_workers && e.role != ThreadRole::Main) continue;
    const int target = pin_main_and_workers
        ? core_to_mask(e.preferred)
        : (e.original_mask > 0 ? e.original_mask : SCE_KERNEL_CPU_MASK_USER_ALL);
    if (sceKernelChangeThreadCpuAffinityMask(e.thid, target) >= 0) {
      const int back = sceKernelGetThreadCpuAffinityMask(e.thid);
      e.applied_mask = back;
      e.applied = pin_main_and_workers && ((back & target) != 0);
      ++ok;
    }
  }
  g_pinned = pin_main_and_workers && (ok > 0);
  return ok;
}

const FourthCoreProbe& cpu_fourth_core_probe() noexcept {
  cpu_placement_init();
  return g_fourth;
}

void cpu_placement_log_census() noexcept {
  cpu_placement_init();
  sceClibPrintf("[CL-CPU] 4th-core probe: %s (rc=0x%08x readback=0x%05x)\n",
                g_fourth.verdict,
                static_cast<unsigned>(g_fourth.set_result),
                static_cast<unsigned>(g_fourth.readback));
  sceClibPrintf("[CL-CPU] clocks: ARM=%dMHz BUS=%dMHz GPU=%dMHz XBAR=%dMHz | main_pin=%s | registered=%d "
                "(registry-only; SDK/system threads omitted)\n",
                scePowerGetArmClockFrequency(),
                scePowerGetBusClockFrequency(),
                scePowerGetGpuClockFrequency(),
                scePowerGetGpuXbarClockFrequency(),
                g_pinned ? "PINNED(core0)" : "unpinned(default; touch pin_threads to enable)",
                g_thread_count);
  for (int i = 0; i < g_thread_count; ++i) {
    const TrackedThread& e = g_threads[i];
    const int cur = sceKernelGetThreadCpuAffinityMask(e.thid);
    sceClibPrintf("[CL-CPU]   %-14s role=%-6s thid=0x%08x pref=core%d mask=0x%05x->0x%05x%s\n",
                  e.name ? e.name : "?",
                  role_str(e.role),
                  static_cast<unsigned>(e.thid),
                  static_cast<int>(e.preferred),
                  static_cast<unsigned>(e.original_mask),
                  static_cast<unsigned>(cur),
                  e.applied ? " (pinned)" : "");
  }
}

} // namespace cl_vita
