#include "cl_types.h"
#include "cl_globals.h"
#include "cl_platform.h"
#include "d3d8_shim.h"
#include "vita_pad_map.h"
#include "vita_fs_cache.h"
#include "cl_trainer.h"
#include <psp2/ctrl.h>
#include <psp2/display.h>
#include <psp2/io/dirent.h>
#include <psp2/io/fcntl.h>
#include <psp2/io/stat.h>
#include <psp2/kernel/clib.h>
#include <psp2/kernel/processmgr.h>
#include <psp2/kernel/threadmgr.h>
#include <psp2/power.h>
#include <psp2/touch.h>
#include <ctype.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

namespace cl_decomp {

namespace {

void vita_translate_path(const char* in_path, char* out_path, size_t out_sz) {
  if (!in_path) {
    out_path[0] = '\0';
    return;
  }
  // Strip leading "./" or ".\\" and convert '\\' -> '/'
  const char* p = in_path;
  while (p[0] == '.' && (p[1] == '/' || p[1] == '\\')) {
    p += 2;
  }
  if (strncmp(p, "ux0:", 4) == 0) {
    snprintf(out_path, out_sz, "%s", p);
  } else {
    snprintf(out_path, out_sz, "ux0:data/chaos_legion/%s", p);
  }
  for (char* c = out_path; *c; ++c) {
    if (*c == '\\') *c = '/';
  }
}

static constexpr const char* kVitaDataRoot = "ux0:data/chaos_legion";
static constexpr const char* kVitaDataPrefix = "ux0:data/chaos_legion/";

SceKernelLwMutexWork g_fs_cache_mtx{};
bool g_fs_cache_mtx_ready = false;
VitaFsCache g_fs_cache(kVitaDataRoot);

void fs_cache_lock() {
  if (!g_fs_cache_mtx_ready) {
    sceKernelCreateLwMutex(&g_fs_cache_mtx, "cl_fs_cache_mtx", 0, 0, nullptr);
    g_fs_cache_mtx_ready = true;
  }
  sceKernelLockLwMutex(&g_fs_cache_mtx, 1, nullptr);
}

void fs_cache_unlock() {
  if (g_fs_cache_mtx_ready) {
    sceKernelUnlockLwMutex(&g_fs_cache_mtx, 1);
  }
}

bool vita_enum_dir(const std::string& full_dir, std::vector<std::string>& out_names) {
  SceUID dir = sceIoDopen(full_dir.c_str());
  if (dir < 0) return false;
  SceIoDirent ent{};
  while (sceIoDread(dir, &ent) > 0) {
    if (ent.d_name[0] != '\0') {
      out_names.emplace_back(ent.d_name);
    }
  }
  sceIoDclose(dir);
  return true;
}

bool vita_resolve_cached_read_path(const char* path, char* out_path, size_t out_sz) {
  if (!path || path[0] == '\0' || !out_path || out_sz == 0U) return false;
  char vpath[512]{};
  vita_translate_path(path, vpath, sizeof(vpath));
  const size_t plen = strlen(kVitaDataPrefix);
  if (strncmp(vpath, kVitaDataPrefix, plen) != 0) {
    snprintf(out_path, out_sz, "%s", vpath);
    return true;
  }
  std::string resolved;
  fs_cache_lock();
  const bool found = g_fs_cache.resolve(vpath + plen, resolved, vita_enum_dir);
  fs_cache_unlock();
  if (!found) {
    return false;
  }
  snprintf(out_path, out_sz, "%s", resolved.c_str());
  return true;
}

void vita_fs_cache_invalidate_vpath(const char* vpath) {
  if (!vpath) return;
  const size_t plen = strlen(kVitaDataPrefix);
  if (strncmp(vpath, kVitaDataPrefix, plen) != 0) return;
  fs_cache_lock();
  g_fs_cache.invalidate(vpath + plen);
  fs_cache_unlock();
}

SceUID vita_open_read_fallback(const char* path) {
  char resolved[512]{};
  if (!vita_resolve_cached_read_path(path, resolved, sizeof(resolved))) {
    return -1;
  }
  return sceIoOpen(resolved, SCE_O_RDONLY, 0);
}

struct VitaFileHandle {
  SceUID fd;
};

} // namespace

void* cl_plat_create_mutex(const char* name, bool* out_already_exists) {
  (void)name;
  if (out_already_exists) *out_already_exists = false;
  return reinterpret_cast<void*>(static_cast<uintptr_t>(1));
}

void cl_plat_close_handle(void* handle) {
  (void)handle;
}

int cl_plat_message_box(void* hwnd, const char* text, const char* caption, uint32_t type) {
  (void)hwnd;
  (void)type;
  sceClibPrintf("[CL-MSG] %s: %s\n", caption ? caption : "", text ? text : "");
  return 1; // IDOK
}

uint32_t cl_plat_get_ticks_ms(void) {
  return static_cast<uint32_t>(sceKernelGetProcessTimeWide() / 1000ULL);
}

static FILE* g_audit_log_fp = nullptr;
static bool g_diag_checked = false;
static bool g_diag_enabled = false;
static bool g_diag_truncated = false;

bool cl_plat_diag_enabled(void) {
  if (!g_diag_checked) {
    g_diag_checked = true;
    SceIoStat st{};
    g_diag_enabled = (sceIoGetstat("ux0:data/chaos_legion/cl_diag.flag", &st) >= 0);
  }
  return g_diag_enabled;
}

void cl_plat_diag_log(const char* fmt, ...) {
  if (!cl_plat_diag_enabled()) return;
  char msg[512]{};
  va_list ap;
  va_start(ap, fmt);
  vsnprintf(msg, sizeof(msg), fmt, ap);
  va_end(ap);
  char line[576]{};
  const uint32_t ms = cl_plat_get_ticks_ms();
  const int n = snprintf(line, sizeof(line), "[%u.%03u] %s\n",
                         static_cast<unsigned>(ms / 1000U),
                         static_cast<unsigned>(ms % 1000U), msg);
  if (n <= 0) return;
  sceClibPrintf("[DIAG] %s", line);
  const int flags = !g_diag_truncated
      ? (SCE_O_WRONLY | SCE_O_CREAT | SCE_O_TRUNC)
      : (SCE_O_WRONLY | SCE_O_CREAT | SCE_O_APPEND);
  g_diag_truncated = true;
  SceUID fd = sceIoOpen("ux0:data/chaos_legion/cl_diag.log", flags, 0777);
  if (fd >= 0) {
    sceIoWrite(fd, line, static_cast<SceSize>(n));
    sceIoClose(fd);
  }
}

void cl_plat_flush_logs(void) {
  if (g_audit_log_fp) {
    fflush(g_audit_log_fp);
  }
}

void cl_plat_close_logs(void) {
  if (g_audit_log_fp) {
    fflush(g_audit_log_fp);
    fclose(g_audit_log_fp);
    g_audit_log_fp = nullptr;
  }
}

void cl_plat_log(const char* fmt, ...) {
  char buf[1024]{};
  va_list ap;
  va_start(ap, fmt);
  vsnprintf(buf, sizeof(buf), fmt, ap);
  va_end(ap);
  sceClibPrintf("%s", buf);
  // Keep audit.log open once instead of fopen/fclose per line (avoids exFAT/eMMC metadata sync stalls).
  if (!g_audit_log_fp) {
    g_audit_log_fp = fopen("ux0:data/chaos_legion/audit.log", "ab");
  }
  if (g_audit_log_fp) {
    fputs(buf, g_audit_log_fp);
    if (strstr(buf, "ERR") || strstr(buf, "FAIL") || strstr(buf, "ABORT") || strstr(buf, "VA-MISS")) {
      fflush(g_audit_log_fp);
    }
  }
}

static uint32_t g_vita_crt_rand_seed = 1U;
void cl_plat_crt_srand(uint32_t seed) { g_vita_crt_rand_seed = seed; }
int32_t cl_plat_crt_rand(void) {
  g_vita_crt_rand_seed = g_vita_crt_rand_seed * 0x343fdU + 0x269ec3U;
  return static_cast<int32_t>((g_vita_crt_rand_seed >> 16U) & 0x7fffU);
}

bool cl_plat_query_perf_freq(int64_t* out_freq) {
  if (out_freq) *out_freq = 1000000LL;
  return true;
}

bool cl_plat_query_perf_counter(int64_t* out_count) {
  if (out_count) *out_count = static_cast<int64_t>(sceKernelGetProcessTimeWide());
  return true;
}

void* cl_plat_file_open_read(const char* path) {
  SceUID fd = vita_open_read_fallback(path);
  if (fd < 0) return nullptr;
  auto* h = new VitaFileHandle{ fd };
  return h;
}

FILE* cl_plat_file_open_read_stdio(const char* path) {
  char resolved[512]{};
  if (!vita_resolve_cached_read_path(path, resolved, sizeof(resolved))) {
    return nullptr;
  }
  return fopen(resolved, "rb");
}

void* cl_plat_file_open_write(const char* path) {
  char vpath[512]{};
  vita_translate_path(path, vpath, sizeof(vpath));
  SceUID fd = sceIoOpen(vpath, SCE_O_WRONLY | SCE_O_CREAT | SCE_O_TRUNC, 0777);
  if (fd < 0) return nullptr;
  vita_fs_cache_invalidate_vpath(vpath);
  auto* h = new VitaFileHandle{ fd };
  return h;
}

void* cl_plat_file_open_mode(const char* path, uint32_t access, uint32_t creation) {
  char vpath[512]{};
  vita_translate_path(path, vpath, sizeof(vpath));
  const bool want_write = ((access & 0x40000000U) != 0U) || (creation == 1U || creation == 2U || creation == 4U);
  if (!want_write) {
    char resolved[512]{};
    if (!vita_resolve_cached_read_path(path, resolved, sizeof(resolved))) {
      return reinterpret_cast<void*>(static_cast<uintptr_t>(-1));
    }
    SceUID fd = sceIoOpen(resolved, SCE_O_RDONLY, 0);
    if (fd < 0) return reinterpret_cast<void*>(static_cast<uintptr_t>(-1));
    return new VitaFileHandle{ fd };
  }
  int flags = SCE_O_RDONLY;
  if ((access & 0x40000000U) != 0 && (access & 0x80000000U) != 0) {
    flags = SCE_O_RDWR;
  } else if ((access & 0x40000000U) != 0) {
    flags = SCE_O_WRONLY;
  }
  if (creation == 1) { // CREATE_NEW
    flags |= SCE_O_CREAT | SCE_O_EXCL;
  } else if (creation == 2) { // CREATE_ALWAYS
    flags |= SCE_O_CREAT | SCE_O_TRUNC;
  } else if (creation == 4) { // OPEN_ALWAYS
    flags |= SCE_O_CREAT;
  }
  SceUID fd = sceIoOpen(vpath, flags, 0777);
  if (fd < 0) return reinterpret_cast<void*>(static_cast<uintptr_t>(-1));
  vita_fs_cache_invalidate_vpath(vpath);
  return new VitaFileHandle{ fd };
}

uint32_t cl_plat_file_size(void* handle) {
  auto* h = static_cast<VitaFileHandle*>(handle);
  if (!h || h->fd < 0) return 0xFFFFFFFFU;
  SceIoStat st{};
  if (sceIoGetstatByFd(h->fd, &st) < 0) return 0xFFFFFFFFU;
  return static_cast<uint32_t>(st.st_size);
}

bool cl_plat_file_read(void* handle, void* dst, uint32_t bytes, uint32_t* out_read) {
  auto* h = static_cast<VitaFileHandle*>(handle);
  if (!h || h->fd < 0) return false;
  SceSSize rd = sceIoRead(h->fd, dst, bytes);
  if (rd < 0) return false;
  if (out_read) *out_read = static_cast<uint32_t>(rd);
  return true;
}

bool cl_plat_file_write(void* handle, const void* src, uint32_t bytes, uint32_t* out_written) {
  auto* h = static_cast<VitaFileHandle*>(handle);
  if (!h || h->fd < 0) return false;
  SceSSize wr = sceIoWrite(h->fd, src, bytes);
  if (wr < 0) return false;
  if (out_written) *out_written = static_cast<uint32_t>(wr);
  return true;
}

bool cl_plat_file_close(void* handle) {
  if (!handle || handle == reinterpret_cast<void*>(static_cast<intptr_t>(-1))) return false;
  auto* h = static_cast<VitaFileHandle*>(handle);
  const int res = sceIoClose(h->fd);
  delete h;
  return res >= 0;
}

int32_t cl_plat_show_cursor(bool show) {
  (void)show;
  return 0;
}

int32_t cl_plat_get_system_metrics(int32_t index) {
  if (index == 0) return 960; // SM_CXSCREEN
  if (index == 1) return 544; // SM_CYSCREEN
  return 0;                   // SM_CLEANBOOT (0x33) -> 0 (normal boot)
}

void cl_plat_post_quit_message(void* hwnd, int32_t exit_code) {
  (void)hwnd;
  sceKernelExitProcess(exit_code);
}

void cl_plat_trainer_open(void) {
  cl_trainer_open_from_menu();
}

#ifdef CL_VITA3K_SOAK_TEST
uint8_t g_soak_pad_pkt2_and = 0xffU;
uint8_t g_soak_pad_pkt3_and = 0xffU;
#endif

void cl_plat_pad_poll(int32_t port, int32_t slot, uint8_t* out_pkt32) {
  if (!out_pkt32 || port != 0) {
    return;
  }

  static bool s_ext_mode_init = false;
  if (!s_ext_mode_init) {
    s_ext_mode_init = true;
    sceCtrlSetSamplingModeExt(SCE_CTRL_MODE_ANALOG_WIDE);
  }

  SceCtrlData pad{};
  bool is_ext2 = true;
  if (sceCtrlPeekBufferPositiveExt2(0, &pad, 1) < 0) {
    is_ext2 = false;
    if (sceCtrlPeekBufferPositive(0, &pad, 1) < 0) {
      pad.lx = 0x80U;
      pad.ly = 0x80U;
      pad.rx = 0x80U;
      pad.ry = 0x80U;
    }
  }

  if (slot == 0) {
    const bool capture = cl_trainer_step_input(pad.buttons, is_ext2, cl_trainer_state().frame_counter);
    cl_trainer_apply_frame();
    if (capture) {
      VitaPadInput neutral{};
      neutral.buttons = 0U;
      neutral.is_ext2 = false;
      neutral.lx = 0x80U;
      neutral.ly = 0x80U;
      neutral.rx = 0x80U;
      neutral.ry = 0x80U;
      neutral.rear_touches = nullptr;
      neutral.rear_touch_count = 0U;
      neutral.menu_mode = (cl_globals::g_InputActivePort == 0);
      vita_build_cl_pad_packet(neutral, out_pkt32);
      return;
    }
  } else if (cl_trainer_state().menu_open || cl_trainer_state().suppress_game_pad) {
    VitaPadInput neutral{};
    neutral.lx = 0x80U;
    neutral.ly = 0x80U;
    neutral.rx = 0x80U;
    neutral.ry = 0x80U;
    neutral.menu_mode = (cl_globals::g_InputActivePort == 0);
    vita_build_cl_pad_packet(neutral, out_pkt32);
    return;
  }

  VitaRearTouchPoint rear_pts[4]{};
  uint32_t rear_cnt = 0U;
  SceTouchData rear{};
  if (sceTouchPeek(SCE_TOUCH_PORT_BACK, &rear, 1) >= 0) {
    rear_cnt = (rear.reportNum > 4U) ? 4U : rear.reportNum;
    for (uint32_t i = 0U; i < rear_cnt; ++i) {
      rear_pts[i].x = rear.report[i].x;
      rear_pts[i].y = rear.report[i].y;
    }
  }

  VitaPadInput in{};
  in.buttons = pad.buttons;
  in.is_ext2 = is_ext2;
  in.lx = pad.lx;
  in.ly = pad.ly;
  in.rx = pad.rx;
  in.ry = pad.ry;
  in.rear_touches = rear_pts;
  in.rear_touch_count = rear_cnt;
  in.menu_mode = (cl_globals::g_InputActivePort == 0);
  in.button_preset = cl_globals::g_UdConfPresetIndex;
  in.pad_bindings = cl_globals::g_KeyBindingTableB;
  in.key_config_editing = (cl_globals::g_KeyCfgEditing_006754ad != 0U);
  vita_build_cl_pad_packet(in, out_pkt32);

  // Preserve automated Vita3K verification harness overrides when physical input is idle.
  if (out_pkt32[6] == 0x80U) {
    const uint8_t auto_lx = cl_vita_auto_stick_x();
    if (auto_lx != 0x80U) out_pkt32[6] = auto_lx;
  }
  if (out_pkt32[7] == 0x80U) {
    const uint8_t auto_ly = cl_vita_auto_stick_y();
    if (auto_ly != 0x80U) out_pkt32[7] = auto_ly;
  }
  if (out_pkt32[4] == 0x80U) {
    const uint8_t auto_rx = cl_vita_auto_stick_rx();
    if (auto_rx != 0x80U) out_pkt32[4] = auto_rx;
  }
  if (cl_vita_debug_consume_start_pulse() || cl_vita_auto_consume_start()) {
    out_pkt32[2] &= 0xf7U;
  }
  if (cl_vita_auto_consume_up()) {
    out_pkt32[2] &= 0xefU;
  }
  if (cl_vita_auto_consume_down()) {
    out_pkt32[2] &= 0xbfU;
  }
  if (cl_vita_auto_consume_ltrigger()) {
    out_pkt32[3] &= 0xfbU;
  }
  if (cl_vita_auto_consume_circle()) {
    out_pkt32[3] &= 0xdfU;
  }
  if (cl_vita_auto_consume_cross()) {
    out_pkt32[3] &= 0xbfU;
  }
  if (cl_vita_auto_consume_square()) {
    out_pkt32[3] &= 0x7fU;
  }
#ifdef CL_VITA3K_SOAK_TEST
  out_pkt32[2] &= g_soak_pad_pkt2_and;
  out_pkt32[3] &= g_soak_pad_pkt3_and;
#endif
}

bool cl_plat_poll_events(void) {
  // PS Vita applications exit via the system PS button; do not abort on START+SELECT
  // because START (Pause) and SELECT (Map) sit adjacent on Vita hardware.
  return true;
}
void cl_plat_wait_vblank(void) {
  static uint64_t s_last_vblank_us = 0ULL;
  const uint64_t now = sceKernelGetProcessTimeWide();
  if (s_last_vblank_us != 0ULL && (now - s_last_vblank_us) >= 15800ULL) {
    // Frame already took >= 15.8ms; skip sceDisplayWaitVblankStart() so a ~17ms frame
    // does not stall until the next 33.3ms vblank (hard 60->30 FPS cliff).
    // Triple-buffered sceGxmDisplayQueueAddEntry in vitaGL paces flips tear-free.
    s_last_vblank_us = now;
    return;
  }
  sceDisplayWaitVblankStart();
  s_last_vblank_us = sceKernelGetProcessTimeWide();
}
void cl_plat_sleep_ms(uint32_t ms) {
  sceKernelDelayThread(ms * 1000U);
}

} // namespace cl_decomp
