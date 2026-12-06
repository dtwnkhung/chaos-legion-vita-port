#include "cl_types.h"
#include "cl_globals.h"
#include "cl_platform.h"
#include "d3d8_shim.h"
#include "vita_pad_map.h"
#include "cl_trainer.h"
#include <psp2/ctrl.h>
#include <psp2/display.h>
#include <psp2/io/dirent.h>
#include <psp2/io/fcntl.h>
#include <psp2/io/stat.h>
#include <psp2/kernel/clib.h>
#include <psp2/kernel/processmgr.h>
#include <psp2/power.h>
#include <psp2/touch.h>
#include <ctype.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

namespace cl_decomp {

namespace {

int ascii_stricmp(const char* a, const char* b) {
  while (*a && *b) {
    int ca = tolower(static_cast<unsigned char>(*a));
    int cb = tolower(static_cast<unsigned char>(*b));
    if (ca != cb) return ca - cb;
    ++a;
    ++b;
  }
  return tolower(static_cast<unsigned char>(*a)) - tolower(static_cast<unsigned char>(*b));
}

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

bool vita_resolve_case_insensitive(const char* base_root, const char* rel, char* out_path, size_t out_sz) {
  char cur[512]{};
  snprintf(cur, sizeof(cur), "%s", base_root);
  char seg[256]{};
  const char* p = rel;
  while (*p == '/') ++p;
  while (*p) {
    const char* slash = strchr(p, '/');
    size_t len = slash ? static_cast<size_t>(slash - p) : strlen(p);
    if (len == 0) {
      p = slash + 1;
      continue;
    }
    if (len >= sizeof(seg)) return false;
    memcpy(seg, p, len);
    seg[len] = '\0';

    SceUID dir = sceIoDopen(cur);
    if (dir < 0) return false;
    bool found = false;
    SceIoDirent ent{};
    while (sceIoDread(dir, &ent) > 0) {
      if (ascii_stricmp(ent.d_name, seg) == 0) {
        size_t clen = strlen(cur);
        snprintf(cur + clen, sizeof(cur) - clen, "/%s", ent.d_name);
        found = true;
        break;
      }
    }
    sceIoDclose(dir);
    if (!found) return false;
    if (!slash) break;
    p = slash + 1;
  }
  snprintf(out_path, out_sz, "%s", cur);
  return true;
}

SceUID vita_open_read_fallback(const char* path) {
  char vpath[512]{};
  vita_translate_path(path, vpath, sizeof(vpath));
  SceUID fd = sceIoOpen(vpath, SCE_O_RDONLY, 0);
  if (fd >= 0) return fd;

  const char* prefix = "ux0:data/chaos_legion/";
  const size_t plen = strlen(prefix);
  if (strncmp(vpath, prefix, plen) == 0) {
    // Fast uppercase fallback (PC assets on Vita use uppercase filenames like TITLEBG.tga / UPPER)
    char alt[512]{};
    snprintf(alt, sizeof(alt), "%s", vpath);
    const char* last_slash = strrchr(alt + plen, '/');
    char* fname = last_slash ? const_cast<char*>(last_slash + 1) : (alt + plen);
    char* dot = strrchr(fname, '.');
    for (char* c = alt + plen; *c; ++c) {
      if (dot && c >= dot) break;
      *c = static_cast<char>(toupper(static_cast<unsigned char>(*c)));
    }
    fd = sceIoOpen(alt, SCE_O_RDONLY, 0);
    if (fd >= 0) return fd;

    char resolved[512]{};
    if (vita_resolve_case_insensitive("ux0:data/chaos_legion", vpath + plen, resolved, sizeof(resolved))) {
      fd = sceIoOpen(resolved, SCE_O_RDONLY, 0);
      if (fd >= 0) return fd;
    }
  }
  return -1;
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

void cl_plat_log(const char* fmt, ...) {
  char buf[1024]{};
  va_list ap;
  va_start(ap, fmt);
  vsnprintf(buf, sizeof(buf), fmt, ap);
  va_end(ap);
  sceClibPrintf("%s", buf);
  // Persist audit diagnostics on device, including before abort().
  if (FILE* log = fopen("ux0:data/chaos_legion/audit.log", "ab")) {
    fputs(buf, log);
    fclose(log);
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
  if (!path || path[0] == '\0') return nullptr;
  char vpath[512]{};
  vita_translate_path(path, vpath, sizeof(vpath));
  if (FILE* f = fopen(vpath, "rb")) return f;

  const char* prefix = "ux0:data/chaos_legion/";
  const size_t plen = strlen(prefix);
  if (strncmp(vpath, prefix, plen) == 0) {
    char alt[512]{};
    snprintf(alt, sizeof(alt), "%s", vpath);
    const char* last_slash = strrchr(alt + plen, '/');
    char* fname = last_slash ? const_cast<char*>(last_slash + 1) : (alt + plen);
    char* dot = strrchr(fname, '.');
    for (char* c = alt + plen; *c; ++c) {
      if (dot && c >= dot) break;
      *c = static_cast<char>(toupper(static_cast<unsigned char>(*c)));
    }
    if (FILE* f = fopen(alt, "rb")) return f;

    char resolved[512]{};
    if (vita_resolve_case_insensitive("ux0:data/chaos_legion", vpath + plen, resolved, sizeof(resolved))) {
      if (FILE* f = fopen(resolved, "rb")) return f;
    }
  }
  return nullptr;
}

void* cl_plat_file_open_write(const char* path) {
  char vpath[512]{};
  vita_translate_path(path, vpath, sizeof(vpath));
  SceUID fd = sceIoOpen(vpath, SCE_O_WRONLY | SCE_O_CREAT | SCE_O_TRUNC, 0777);
  if (fd < 0) return nullptr;
  auto* h = new VitaFileHandle{ fd };
  return h;
}

void* cl_plat_file_open_mode(const char* path, uint32_t access, uint32_t creation) {
  char vpath[512]{};
  vita_translate_path(path, vpath, sizeof(vpath));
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
