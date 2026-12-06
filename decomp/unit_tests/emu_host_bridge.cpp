#include "cl_host_data.h"
#include <cstdarg>
#include "cl_types.h"
#include "cl_globals.h"
#include "cl_platform.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

namespace cl_globals {
extern uint32_t g_Unk00b4dbfc;
extern int32_t  g_Unk00a5d3e8;
extern uint32_t g_Unk00a5d3ec[0x20];
extern uint8_t  g_Unk00a5d46c[0x20 * 0x14];
extern uint32_t g_PrngStateA_00a686f4;
extern uint32_t g_PrngStateB_00a686f8;
extern uint8_t  g_Unk0095c160;
extern uint8_t  g_Unk00acb0b8[0x100];
extern int32_t  g_Unk00ace1bc;
extern uint8_t  g_Unk00ace1c8[0x1000];
extern int32_t  g_Unk00acb0ac;
extern uint8_t  g_ShadowAuraAndQueue_00a80df8[0x518];
extern uint32_t g_Unk00600808[0x80];
extern uint32_t g_Unk00600a08;
extern uint32_t g_Unk00600aa0;
extern uint32_t g_Unk00600a90;
extern float    g_Unk00600a94[4];
extern float    g_Unk00600aa4[40];
extern uint32_t g_Unk00600b44[12];
extern uint32_t g_Unk00600b78[36];
extern uint32_t g_Unk00600c08;
extern int32_t  g_Unk00a85ea4;
extern int32_t  g_Unk00a85ea8;
extern uint16_t g_Unk00a89ec0;
extern uint32_t g_Unk00acad68[0x40];
extern int32_t  g_Unk005d30c0;
extern int32_t  g_Unk005d30c4;
extern uint8_t* g_Unk00ace1b8;
extern int32_t  g_Unk00ace1c0;
extern uint8_t  g_Unk00acb1b8[0x3000];
extern uint32_t g_Unk00602518;
extern uint32_t g_Unk00a80dcc;
extern uint32_t g_Unk00a80dd0;
extern uint32_t g_Unk00a80dd4;
extern uint32_t g_Unk00a80dd8;
extern uint32_t g_Unk00a80ddc;
extern uint32_t g_Unk00acb0b0;
extern uint32_t g_Unk00602498[0x20];
extern uint8_t  g_Unk0095c1b4[0x400];
extern uint8_t  g_Unk0095c32c[0x400];
extern uint32_t g_Unk0095c3b8;
extern uint32_t g_Unk00ad9f18;
extern uint32_t g_Unk0095c0e8;
extern uint32_t g_Unk0095c164;
extern uint8_t  g_Unk0095c328[0x48 * 16];
extern int32_t  g_Unk0095d13c;
extern uint32_t g_Unk00596e00[6];
extern float    g_Unk005d5008[10 * 8];
extern uint32_t g_Unk005d5400[16];
extern uint8_t  g_Unk005d609c[0x260];
extern uint32_t g_Unk005d60d0[30];
extern uint8_t  g_Unk005d61a0[0x290];
extern float    g_SinCosLut_006011a8[640];
extern int16_t  g_Unk00603210[30 * 2 * 10];
extern float    g_Unk0095bec4[16];
extern uint32_t g_Unk005d5660[16];
extern uint32_t g_Unk005d6078[22];
extern uint8_t  g_Unk005d6084[0x200];
extern float    g_Unk0095d07c[64];
extern uint32_t g_Unk00acaea0;
extern uint32_t g_Unk00acaea4;
extern int32_t  g_Unk00a5d160;
extern uint32_t g_Unk005cc7f8[0x80];
extern uint32_t g_Unk005d6064[4];
extern uint32_t g_Unk00630ba8;
extern uint32_t g_Unk00630bb0;
extern uint8_t  g_Unk0095ad30[0x188];
extern float    g_Unk0095c0ec[16];
extern uint8_t  g_Unk0095c1f8[0x4c * 4];
extern float    g_Unk0095c3bc[0x30];
extern float    g_Unk0095c47c[0x30 * 16];
extern uint32_t g_Unk00a5d3b0;
extern uint32_t g_Unk00a5d3d8;
extern uint32_t g_Unk00a5d3dc;
extern uint32_t g_Unk00a5d3e0;
extern uint32_t g_Unk00a5d3e4;
extern uint8_t  g_Unk00600a10[0x80];
extern uint32_t g_D3DXSavedFpuCw_00b4dad8;
extern uint32_t g_D3DXFpuCw2_00b4dae0;
extern uint32_t g_OleAut32Mod_01c734f0;
extern int16_t  g_DShowPinName_0062ec28[8];
extern uint32_t g_SoundObj_01c73330[22];
} // namespace cl_globals

namespace cl_decomp {

namespace {
int64_t  g_emu_qpf = 1000000;
int64_t  g_emu_qpc = 1000000;
int64_t  g_emu_qpc_seq[32] = {};
int32_t  g_emu_qpc_seq_len = 0;
int32_t  g_emu_qpc_seq_idx = 0;
uint32_t g_emu_ticks_ms = 0U;
uint32_t g_emu_crt_rand_seed = 1U;
int32_t  g_emu_msgbox_cnt = 0;
uint8_t  g_emu_pad_pkt32[32] = {};
char     g_emu_file_root[512] = "../Chaos_Legion_(ran setup)";
bool     g_emu_timer_qpf_ok = true;
bool     g_emu_mutex_already_exists = false;
int32_t  g_emu_mock_tex_release_cnt = 0;
uint32_t g_emu_shader_next_id = 1U;
int32_t  g_emu_ds8_create_hr = -1;
void*    g_emu_ds8_create_ptr = nullptr;
uint32_t g_emu_sem_next = 0x00000501U;
uint32_t g_emu_evt_next = 0x00000601U;
int32_t  g_emu_thread_ret = 0x00000701;
int32_t  g_emu_sync_counts[8] = {};  // 0=wait1, 1=relsem, 2=csem, 3=cevt, 4=revt, 5=pevt, 6=waitm, 7=sleep

struct EmuMockD3DTex {
  void**   vtbl;
  uint32_t w;
  uint32_t h;
  uint32_t fmt;
  uint32_t ref_cnt;
  void*    pixels;
};

uint32_t CL_STDCALL emu_mock_tex_release(void* self) {
  auto* t = reinterpret_cast<EmuMockD3DTex*>(self);
  ++g_emu_mock_tex_release_cnt;
  if (!t) return 0U;
  if (t->ref_cnt > 0U) --t->ref_cnt;
  const uint32_t r = t->ref_cnt;
  if (r == 0U) {
    if (t->pixels) free(t->pixels);
    free(t);
  }
  return r;
}

uint32_t CL_STDCALL emu_mock_tex_get_level_count(void* /*self*/) {
  return 1U;
}

int32_t CL_STDCALL emu_mock_tex_get_level_desc(void* self, uint32_t /*level*/, void* out_desc) {
  auto* t = reinterpret_cast<EmuMockD3DTex*>(self);
  if (out_desc) {
    uint32_t* d = reinterpret_cast<uint32_t*>(out_desc);
    memset(d, 0, 32U);
    if (t) {
      d[0] = t->fmt;
      d[6] = t->w;
      d[7] = t->h;
    }
  }
  return 0;
}

struct EmuMockLockedRect {
  int32_t pitch;
  void*   bits;
};

int32_t CL_STDCALL emu_mock_tex_lock_rect(
    void* self, uint32_t /*level*/, void* out_lr, const void* /*rect*/, uint32_t /*flags*/) {
  auto* t = reinterpret_cast<EmuMockD3DTex*>(self);
  if (!t || !out_lr) return -1;
  const uint32_t pitch = t->w * 4U;
  if (!t->pixels) {
    t->pixels = calloc(1U, static_cast<size_t>(pitch) * static_cast<size_t>(t->h) + 16U);
  }
  auto* lr = reinterpret_cast<EmuMockLockedRect*>(out_lr);
  lr->pitch = static_cast<int32_t>(pitch);
  lr->bits = t->pixels;
  return 0;
}

int32_t CL_STDCALL emu_mock_tex_unlock_rect(void* /*self*/, uint32_t /*level*/) {
  return 0;
}

void* g_emu_mock_tex_vtbl[20] = {
  nullptr,
  nullptr,
  reinterpret_cast<void*>(&emu_mock_tex_release),
  nullptr, nullptr, nullptr, nullptr, nullptr,
  nullptr, nullptr, nullptr, nullptr, nullptr,
  reinterpret_cast<void*>(&emu_mock_tex_get_level_count),
  reinterpret_cast<void*>(&emu_mock_tex_get_level_desc),
  nullptr,
  reinterpret_cast<void*>(&emu_mock_tex_lock_rect),
  reinterpret_cast<void*>(&emu_mock_tex_unlock_rect),
  nullptr, nullptr,
};

EmuMockD3DTex* emu_alloc_mock_tex(uint32_t w, uint32_t h) {
  auto* t = reinterpret_cast<EmuMockD3DTex*>(calloc(1U, sizeof(EmuMockD3DTex)));
  t->vtbl = g_emu_mock_tex_vtbl;
  t->w = w ? w : 64U;
  t->h = h ? h : 64U;
  t->fmt = 0x15U;
  t->ref_cnt = 1U;
  return t;
}

void resolve_path(const char* path, char* out, size_t out_sz) {
  if (!path) {
    out[0] = '\0';
    return;
  }
  if (path[0] == '/') {
    snprintf(out, out_sz, "%s", path);
  } else {
    snprintf(out, out_sz, "%s/%s", g_emu_file_root, path);
  }
  for (char* q = out; *q; ++q) {
    if (*q == '\\') *q = '/';
  }
}

inline void* invalid_handle() {
  return reinterpret_cast<void*>(static_cast<uintptr_t>(-1));
}
} // namespace

void* cl_plat_create_mutex(const char*, bool* out_already_exists) {
  if (out_already_exists) *out_already_exists = g_emu_mutex_already_exists;
  return reinterpret_cast<void*>(static_cast<uintptr_t>(0x1234));
}
void cl_plat_close_handle(void*) {}
static char g_emu_last_msgbox_text[512] = {};
static char g_emu_last_msgbox_cap[128] = {};
static uint32_t g_emu_last_msgbox_type = 0U;

int cl_plat_message_box(void*, const char* text, const char* caption, uint32_t type) {
  ++g_emu_msgbox_cnt;
  snprintf(g_emu_last_msgbox_text, sizeof(g_emu_last_msgbox_text), "%s", text ? text : "");
  snprintf(g_emu_last_msgbox_cap, sizeof(g_emu_last_msgbox_cap), "%s", caption ? caption : "");
  g_emu_last_msgbox_type = type;
  return 1;
}
extern "C" void emu_get_last_msgbox(char* out_text, char* out_cap, uint32_t* out_type) {
  if (out_text) strcpy(out_text, g_emu_last_msgbox_text);
  if (out_cap) strcpy(out_cap, g_emu_last_msgbox_cap);
  if (out_type) *out_type = g_emu_last_msgbox_type;
}
uint32_t cl_plat_get_ticks_ms(void) { return g_emu_ticks_ms; }
void cl_plat_log(const char* fmt, ...) {
  va_list ap; va_start(ap, fmt); vfprintf(stderr, fmt, ap); va_end(ap);
}
void cl_plat_crt_srand(uint32_t seed) { g_emu_crt_rand_seed = seed; }
int32_t cl_plat_crt_rand(void) {
  g_emu_crt_rand_seed = g_emu_crt_rand_seed * 0x343fdU + 0x269ec3U;
  return static_cast<int32_t>((g_emu_crt_rand_seed >> 16U) & 0x7fffU);
}

bool cl_plat_query_perf_freq(int64_t* f) {
  if (!g_emu_timer_qpf_ok) return false;
  if (f) *f = g_emu_qpf;
  return true;
}
bool cl_plat_query_perf_counter(int64_t* c) {
  if (!g_emu_timer_qpf_ok) return false;
  int64_t v = g_emu_qpc;
  if (g_emu_qpc_seq_idx < g_emu_qpc_seq_len) {
    v = g_emu_qpc_seq[g_emu_qpc_seq_idx++];
  }
  if (c) *c = v;
  return true;
}

void* cl_plat_file_open_read(const char* path) {
  if (!path) return nullptr;
  char norm[768];
  resolve_path(path, norm, sizeof(norm));
  FILE* f = fopen(norm, "rb");
  if (!f) {
    f = cl_host::open_data(path);
  }
  return f;
}

void* cl_plat_file_open_write(const char* path) {
  if (!path) return nullptr;
  char norm[768];
  resolve_path(path, norm, sizeof(norm));
  return fopen(norm, "wb");
}

void* cl_plat_file_open_mode(const char* path, uint32_t access, uint32_t creation) {
  if (!path) return invalid_handle();
  char norm[768];
  resolve_path(path, norm, sizeof(norm));
  FILE* f = nullptr;
  if (creation == 1U /* CREATE_NEW */) {
    FILE* ex = fopen(norm, "rb");
    if (ex) {
      fclose(ex);
      return invalid_handle();
    }
    f = fopen(norm, "w+b");
  } else if (creation == 2U /* CREATE_ALWAYS */) {
    f = fopen(norm, "w+b");
  } else {
    const char* mode = (access == 0x80000000U) ? "rb" : "r+b";
    f = fopen(norm, mode);
    if (!f && access == 0x80000000U) {
      f = cl_host::open_data(path);
    }
  }
  return f ? static_cast<void*>(f) : invalid_handle();
}

uint32_t cl_plat_file_size(void* h) {
  if (!h || h == invalid_handle()) return 0xffffffffU;
  FILE* f = reinterpret_cast<FILE*>(h);
  long cur = ftell(f);
  fseek(f, 0, SEEK_END);
  long sz = ftell(f);
  fseek(f, cur, SEEK_SET);
  return (sz >= 0) ? static_cast<uint32_t>(sz) : 0xffffffffU;
}

bool cl_plat_file_read(void* h, void* dst, uint32_t bytes, uint32_t* out_rd) {
  if (!h || h == invalid_handle() || !dst) return false;
  size_t r = fread(dst, 1, bytes, reinterpret_cast<FILE*>(h));
  if (out_rd) *out_rd = static_cast<uint32_t>(r);
  return true;
}

bool cl_plat_file_write(void* h, const void* src, uint32_t bytes, uint32_t* out_wr) {
  if (!h || h == invalid_handle() || !src) return false;
  size_t w = fwrite(src, 1, bytes, reinterpret_cast<FILE*>(h));
  if (out_wr) *out_wr = static_cast<uint32_t>(w);
  return true;
}

bool cl_plat_file_close(void* h) {
  if (!h || h == invalid_handle()) return false;
  return fclose(reinterpret_cast<FILE*>(h)) == 0;
}

int32_t cl_plat_show_cursor(bool) { return 0; }
int32_t cl_plat_get_system_metrics(int32_t index) {
  return (index == 0) ? 640 : ((index == 1) ? 480 : 0);
}
void cl_plat_post_quit_message(void*, int32_t) {}
void cl_plat_pad_poll(int32_t, int32_t, uint8_t* out_pkt32) {
  if (out_pkt32) memcpy(out_pkt32, g_emu_pad_pkt32, 32U);
}

int32_t cl_plat_d3d_create(void*, void*) { return 0; }
void cl_plat_d3d_set_default_states(void*) {}
void cl_plat_d3d_begin_frame_clear(void*) {}
void cl_plat_d3d_begin_scene(void*) {}
void cl_plat_d3d_end_scene(void*) {}
void cl_plat_d3d_present(void*) {}
int32_t cl_plat_d3d_create_texture_from_file(const char* path, void** out) {
  if (out) *out = nullptr;
  if (!path || !path[0]) return -1;
  char norm[768];
  resolve_path(path, norm, sizeof(norm));
  FILE* f = fopen(norm, "rb");
  if (!f) f = cl_host::open_data(path);
  if (!f) return -1;
  uint8_t hdr[18] = {};
  const size_t n = fread(hdr, 1, sizeof(hdr), f);
  fclose(f);
  uint32_t w = 64U, h = 64U;
  if (n >= 18U) {
    const uint32_t tw = static_cast<uint32_t>(hdr[12]) | (static_cast<uint32_t>(hdr[13]) << 8);
    const uint32_t th = static_cast<uint32_t>(hdr[14]) | (static_cast<uint32_t>(hdr[15]) << 8);
    if (tw > 0U && tw <= 4096U && th > 0U && th <= 4096U) {
      w = tw;
      h = th;
    }
  }
  if (out) *out = emu_alloc_mock_tex(w, h);
  return 0;
}
int32_t cl_plat_d3d_create_texture_from_memory(const void* data, uint32_t size, void** out) {
  if (out) *out = nullptr;
  if (!data || size == 0U) return -1;
  uint32_t w = 64U, h = 64U;
  if (size >= 18U) {
    const auto* hdr = reinterpret_cast<const uint8_t*>(data);
    const uint32_t tw = static_cast<uint32_t>(hdr[12]) | (static_cast<uint32_t>(hdr[13]) << 8);
    const uint32_t th = static_cast<uint32_t>(hdr[14]) | (static_cast<uint32_t>(hdr[15]) << 8);
    if (tw > 0U && tw <= 4096U && th > 0U && th <= 4096U) {
      w = tw;
      h = th;
    }
  }
  if (out) *out = emu_alloc_mock_tex(w, h);
  return 0;
}
int32_t cl_plat_d3d_assemble_shader(void*, const char* src, int32_t is_file, int32_t, const uint32_t*, uint32_t, uint32_t* out) {
  if (!is_file && (!src || !src[0])) return -1;
  if (out) *out = g_emu_shader_next_id++;
  return 0;
}
bool cl_plat_poll_events(void) { return true; }
void cl_plat_wait_vblank(void) {}

int32_t cl_plat_dsound_create8(void** out_ds8) {
  if (out_ds8) *out_ds8 = g_emu_ds8_create_ptr;
  return g_emu_ds8_create_hr;
}
uint32_t cl_plat_create_semaphore(int32_t, int32_t) {
  ++g_emu_sync_counts[2];
  return g_emu_sem_next++;
}
uint32_t cl_plat_wait_single(uint32_t, uint32_t) {
  ++g_emu_sync_counts[0];
  return 0U;
}
int32_t cl_plat_release_semaphore(uint32_t, int32_t) {
  ++g_emu_sync_counts[1];
  return 1;
}
uint32_t cl_plat_create_event(void) {
  ++g_emu_sync_counts[3];
  return g_emu_evt_next++;
}
int32_t cl_plat_reset_event(uint32_t) {
  ++g_emu_sync_counts[4];
  return 1;
}
int32_t cl_plat_pulse_event(uint32_t) {
  ++g_emu_sync_counts[5];
  return 1;
}
uint32_t cl_plat_wait_multiple(uint32_t, const uint32_t*, int32_t, uint32_t) {
  ++g_emu_sync_counts[6];
  return 0U;
}
void cl_plat_sleep_ms(uint32_t) {
  ++g_emu_sync_counts[7];
}
static void* g_emu_thread_ikdev = nullptr;
int32_t cl_plat_begin_thread(uint32_t) {
  if (g_emu_thread_ikdev != nullptr) {
    cl_globals::g_Unk01c7339c = cl_ptr32_encode(g_emu_thread_ikdev);
  }
  return g_emu_thread_ret;
}
extern "C" void emu_set_begin_thread_ikdev(void* dev_ptr) {
  g_emu_thread_ikdev = dev_ptr;
}

static char     g_emu_cwd_str[256] = "C:\\ChaosLegion";
static int32_t  g_emu_cwd_ok = 1;
static int32_t  g_emu_ui_counts[12] = {};
// 0=del_gdi, 1=send_close, 2=set_wpos, 3=move_win, 4=destroy_quit, 5=set_cur, 6=popup, 7=def_wnd
static int32_t  g_emu_win_rect[4] = { 10, 20, 650, 500 };
static int32_t  g_emu_cli_rect[4] = { 0, 0, 640, 480 };
static int32_t  g_emu_adj_pad[4]  = { -4, -24, 4, 4 };
static int32_t  g_emu_last_move[6] = {};
static int32_t  g_emu_last_wpos[7] = {};
static int32_t  g_emu_dialog_ret = 0;
static int32_t  g_emu_def_wnd_ret = 0;
static uint32_t g_emu_class_cursor = 0U;
static int32_t  g_emu_cursor_pt[2] = { 0, 0 };
static int32_t  g_emu_icon_ok = 0;
static uint32_t g_emu_icon_info[5] = {};
static int32_t  g_emu_bm_w = 0;
static int32_t  g_emu_bm_h = 0;
static uint32_t g_emu_dib_mask[64] = {};
static uint32_t g_emu_dib_color[64] = {};
static uint32_t g_emu_dib_mask_hbm = 0U;
static void*    g_emu_d3d8_create_ptr = nullptr;
static uint32_t g_emu_created_hwnd = 0U;
static uint32_t g_emu_win_style = 0x90ce0000U;
static uint32_t g_emu_app_cursor = 0U;
static int32_t  g_emu_msg_queue_len = -1;
static int32_t  g_emu_msg_queue_pos = 0;
static uint32_t g_emu_msg_queue[16][8] = {}; // [has_msg, hwnd, msg, wp, lp, time, pt_x, pt_y]

int32_t cl_plat_get_cwd(char* buf, int32_t max_len) {
  if (!g_emu_cwd_ok || !buf || max_len <= 0) return 0;
  snprintf(buf, static_cast<size_t>(max_len), "%s", g_emu_cwd_str);
  return 1;
}
void cl_plat_delete_gdi_object(uint32_t) { ++g_emu_ui_counts[0]; }
void cl_plat_send_close(uint32_t) { ++g_emu_ui_counts[1]; }
void cl_plat_set_window_pos(uint32_t hwnd, int32_t after, int32_t x, int32_t y,
                            int32_t cx, int32_t cy, uint32_t flags) {
  ++g_emu_ui_counts[2];
  g_emu_last_wpos[0] = static_cast<int32_t>(hwnd);
  g_emu_last_wpos[1] = after;
  g_emu_last_wpos[2] = x;
  g_emu_last_wpos[3] = y;
  g_emu_last_wpos[4] = cx;
  g_emu_last_wpos[5] = cy;
  g_emu_last_wpos[6] = static_cast<int32_t>(flags);
}
uint32_t cl_plat_get_class_cursor(uint32_t) { return g_emu_class_cursor; }
void cl_plat_get_window_rect(uint32_t, int32_t rc[4]) {
  if (rc) memcpy(rc, g_emu_win_rect, 16U);
}
void cl_plat_get_client_rect(uint32_t, int32_t rc[4]) {
  if (rc) memcpy(rc, g_emu_cli_rect, 16U);
}
void cl_plat_adjust_window_rect(int32_t rc[4], uint32_t, int32_t) {
  if (rc) {
    for (int i = 0; i < 4; ++i) rc[i] += g_emu_adj_pad[i];
  }
}
void cl_plat_move_window(uint32_t hwnd, int32_t x, int32_t y, int32_t w, int32_t h, int32_t repaint) {
  ++g_emu_ui_counts[3];
  g_emu_last_move[0] = static_cast<int32_t>(hwnd);
  g_emu_last_move[1] = x;
  g_emu_last_move[2] = y;
  g_emu_last_move[3] = w;
  g_emu_last_move[4] = h;
  g_emu_last_move[5] = repaint;
}
int32_t cl_plat_select_device_dialog(void*, uint32_t) { return g_emu_dialog_ret; }
void cl_plat_destroy_window_and_quit(uint32_t) { ++g_emu_ui_counts[4]; }
void cl_plat_set_cursor(uint32_t) { ++g_emu_ui_counts[5]; }
void cl_plat_track_popup_menu(uint32_t, int32_t, int32_t) { ++g_emu_ui_counts[6]; }
void cl_plat_get_client_cursor_pos(uint32_t, int32_t pt[2]) {
  if (pt) { pt[0] = g_emu_cursor_pt[0]; pt[1] = g_emu_cursor_pt[1]; }
}
intptr_t cl_plat_def_window_proc(uint32_t, uint32_t, uintptr_t, intptr_t) {
  ++g_emu_ui_counts[7];
  return g_emu_def_wnd_ret;
}
int32_t cl_plat_get_icon_info(uint32_t, uint32_t out_info5[5]) {
  if (!g_emu_icon_ok) return 0;
  if (out_info5) memcpy(out_info5, g_emu_icon_info, 20U);
  return 1;
}
int32_t cl_plat_get_bitmap_dims(uint32_t, int32_t* out_w, int32_t* out_h) {
  if (g_emu_bm_w <= 0 || g_emu_bm_h <= 0) return 0;
  if (out_w) *out_w = g_emu_bm_w;
  if (out_h) *out_h = g_emu_bm_h;
  return 1;
}
int32_t cl_plat_get_dibits32(uint32_t hbm, uint32_t w, uint32_t h, uint32_t* out_pixels) {
  if (!out_pixels) return 0;
  const uint32_t n = w * h;
  const uint32_t* src = (hbm == g_emu_dib_mask_hbm) ? g_emu_dib_mask : g_emu_dib_color;
  for (uint32_t i = 0U; i < n && i < 64U; ++i) out_pixels[i] = src[i];
  return static_cast<int32_t>(h);
}
int32_t cl_plat_d3d_create8(uint32_t, void** out_d3d) {
  if (out_d3d) *out_d3d = g_emu_d3d8_create_ptr;
  return 1;
}
void cl_plat_create_d3d_window(void* self, void*) {
  uint8_t* p = reinterpret_cast<uint8_t*>(self);
  uint32_t hwnd = 0U;
  memcpy(&hwnd, p + 0x2a3ccU, 4U);
  if (hwnd == 0U) {
    const uint32_t style = 0x90ce0000U;
    memcpy(p + 0x2a4d4U, &style, 4U);
    hwnd = g_emu_created_hwnd;
    memcpy(p + 0x2a3ccU, &hwnd, 4U);
  }
  uint32_t hfocus = 0U;
  memcpy(&hfocus, p + 0x2a3d0U, 4U);
  if (hfocus == 0U) {
    memcpy(p + 0x2a3d0U, &hwnd, 4U);
  }
  memcpy(p + 0x2a4d4U, &g_emu_win_style, 4U);
  memcpy(p + 0x2a4d8U, g_emu_win_rect, 16U);
  memcpy(p + 0x2a4e8U, g_emu_cli_rect, 16U);
  ++g_emu_ui_counts[8];
}
void cl_plat_setup_app_window(void* self, void*) {
  uint8_t* p = reinterpret_cast<uint8_t*>(self);
  memcpy(p + 0x2a5a8U, &g_emu_app_cursor, 4U);
  ++g_emu_ui_counts[9];
}
void cl_plat_show_update_window(uint32_t) { ++g_emu_ui_counts[10]; }
void cl_plat_co_uninit(void) { ++g_emu_ui_counts[11]; }
int32_t cl_plat_peek_msg(int32_t mode, uint32_t out_msg[7]) {
  if (g_emu_msg_queue_len < 0) return -1;
  if (g_emu_msg_queue_pos >= g_emu_msg_queue_len) {
    if (out_msg) { memset(out_msg, 0, 28U); out_msg[1] = 0x12U; }
    return 1;
  }
  const uint32_t* e = g_emu_msg_queue[g_emu_msg_queue_pos];
  if (mode != 0) ++g_emu_msg_queue_pos;
  if (out_msg) memcpy(out_msg, e + 1, 28U);
  return static_cast<int32_t>(e[0]);
}
void cl_plat_dispatch_msg(uint32_t, const uint32_t*) { ++g_emu_ui_counts[7]; }
static uint32_t g_emu_mm_caps_err = 0U;
static uint32_t g_emu_mm_pmin = 1U;
static uint32_t g_emu_mm_pmax = 1000U;
static uint32_t g_emu_mm_begin_err = 0U;
static uint32_t g_emu_mm_set_ret = 1U;
static uint32_t g_emu_mm_kill_ret = 0U;
static uint32_t g_emu_mm_last_period = 0U;
static uint32_t g_emu_mm_last_kill_id = 0U;
uint32_t cl_plat_mm_timer_start(uint32_t period_ms, uintptr_t) {
  if (g_emu_mm_caps_err != 0U) return 0U;
  uint32_t p = period_ms;
  if (p < g_emu_mm_pmin || p > g_emu_mm_pmax) p = g_emu_mm_pmin;
  g_emu_mm_last_period = p;
  if (g_emu_mm_begin_err != 0U) return 0U;
  return g_emu_mm_set_ret;
}
uint32_t cl_plat_mm_timer_stop(uint32_t timer_id) {
  g_emu_mm_last_kill_id = timer_id;
  return g_emu_mm_kill_ret;
}
extern "C" void emu_set_mm_timer_mock(uint32_t caps_err, uint32_t pmin, uint32_t pmax,
                                      uint32_t begin_err, uint32_t set_ret, uint32_t kill_ret) {
  g_emu_mm_caps_err = caps_err;
  g_emu_mm_pmin = pmin;
  g_emu_mm_pmax = pmax;
  g_emu_mm_begin_err = begin_err;
  g_emu_mm_set_ret = set_ret;
  g_emu_mm_kill_ret = kill_ret;
  g_emu_mm_last_period = 0U;
  g_emu_mm_last_kill_id = 0U;
}
extern "C" void emu_get_mm_timer_last(uint32_t* out_period, uint32_t* out_kill_id) {
  if (out_period) *out_period = g_emu_mm_last_period;
  if (out_kill_id) *out_kill_id = g_emu_mm_last_kill_id;
}
static int32_t g_emu_di8_active = 0;
static int32_t g_emu_di8_hr = 0;
static void*   g_emu_di8_ptr = nullptr;
static int32_t g_emu_post_close_cnt = 0;
int32_t cl_plat_dinput8_create(void** out_di8, int32_t* out_hr) {
  if (!g_emu_di8_active) {
    if (out_di8) *out_di8 = nullptr;
    if (out_hr) *out_hr = 0;
    return 0;
  }
  if (out_di8) *out_di8 = g_emu_di8_ptr;
  if (out_hr) *out_hr = g_emu_di8_hr;
  return 1;
}
void cl_plat_post_close(uint32_t) { ++g_emu_post_close_cnt; }
extern "C" void emu_set_dinput8_mock(int32_t active, int32_t hr, void* di8_ptr) {
  g_emu_di8_active = active;
  g_emu_di8_hr = hr;
  g_emu_di8_ptr = di8_ptr;
}
extern "C" void emu_reset_post_close_count(void) { g_emu_post_close_cnt = 0; }
extern "C" int32_t emu_get_post_close_count(void) { return g_emu_post_close_cnt; }

extern "C" void emu_set_d3d8_create_mock(void* d3d_ptr, uint32_t created_hwnd, uint32_t style, uint32_t app_cur) {
  g_emu_d3d8_create_ptr = d3d_ptr;
  g_emu_created_hwnd = created_hwnd;
  g_emu_win_style = style;
  g_emu_app_cursor = app_cur;
}
extern "C" void emu_set_msg_queue(int32_t len, const uint32_t* entries8) {
  g_emu_msg_queue_len = (len > 16) ? 16 : len;
  g_emu_msg_queue_pos = 0;
  if (len > 0 && entries8) {
    memcpy(g_emu_msg_queue, entries8, static_cast<size_t>(g_emu_msg_queue_len) * 32U);
  }
}

extern "C" void emu_reset_ui_state(void) {
  memset(g_emu_ui_counts, 0, sizeof(g_emu_ui_counts));
  memset(g_emu_last_move, 0, sizeof(g_emu_last_move));
  memset(g_emu_last_wpos, 0, sizeof(g_emu_last_wpos));
  g_emu_dialog_ret = 0;
  g_emu_def_wnd_ret = 0;
  g_emu_class_cursor = 0U;
  g_emu_cursor_pt[0] = 0; g_emu_cursor_pt[1] = 0;
  g_emu_icon_ok = 0;
  g_emu_bm_w = 0; g_emu_bm_h = 0;
}
extern "C" void emu_set_ui_cwd(const char* s, int32_t ok) {
  g_emu_cwd_ok = ok;
  if (s) snprintf(g_emu_cwd_str, sizeof(g_emu_cwd_str), "%s", s);
}
extern "C" void emu_set_ui_rects(const int32_t win[4], const int32_t cli[4], const int32_t pad[4]) {
  if (win) memcpy(g_emu_win_rect, win, 16U);
  if (cli) memcpy(g_emu_cli_rect, cli, 16U);
  if (pad) memcpy(g_emu_adj_pad, pad, 16U);
}
extern "C" void emu_set_ui_dialog_def(int32_t dlg_ret, int32_t def_ret, uint32_t cls_cur, int32_t cx, int32_t cy) {
  g_emu_dialog_ret = dlg_ret;
  g_emu_def_wnd_ret = def_ret;
  g_emu_class_cursor = cls_cur;
  g_emu_cursor_pt[0] = cx;
  g_emu_cursor_pt[1] = cy;
}
extern "C" void emu_set_ui_icon(int32_t ok, const uint32_t info5[5], int32_t bm_w, int32_t bm_h,
                                const uint32_t* mask_px, const uint32_t* color_px, uint32_t count) {
  g_emu_icon_ok = ok;
  if (info5) {
    memcpy(g_emu_icon_info, info5, 20U);
    g_emu_dib_mask_hbm = info5[3];
  }
  g_emu_bm_w = bm_w;
  g_emu_bm_h = bm_h;
  memset(g_emu_dib_mask, 0, sizeof(g_emu_dib_mask));
  memset(g_emu_dib_color, 0, sizeof(g_emu_dib_color));
  if (mask_px) memcpy(g_emu_dib_mask, mask_px, (count < 64U ? count : 64U) * 4U);
  if (color_px) memcpy(g_emu_dib_color, color_px, (count < 64U ? count : 64U) * 4U);
}
extern "C" int32_t emu_get_ui_count(int32_t idx) {
  return (idx >= 0 && idx < 12) ? g_emu_ui_counts[idx] : 0;
}
extern "C" void emu_get_ui_last_move(int32_t out6[6]) {
  if (out6) memcpy(out6, g_emu_last_move, 24U);
}
extern "C" void emu_get_ui_last_wpos(int32_t out7[7]) {
  if (out7) memcpy(out7, g_emu_last_wpos, 28U);
}

extern "C" void emu_set_dsound_create8_mock(int32_t hr, void* ds8_ptr) {
  g_emu_ds8_create_hr = hr;
  g_emu_ds8_create_ptr = ds8_ptr;
}
extern "C" void emu_reset_sync_state(uint32_t sem_start, uint32_t evt_start, int32_t thread_ret) {
  g_emu_sem_next = sem_start;
  g_emu_evt_next = evt_start;
  g_emu_thread_ret = thread_ret;
  memset(g_emu_sync_counts, 0, sizeof(g_emu_sync_counts));
}
extern "C" int32_t emu_get_sync_count(int32_t idx) {
  return (idx >= 0 && idx < 8) ? g_emu_sync_counts[idx] : 0;
}

// Exported host harness controls
extern "C" void emu_set_timer_state(int64_t qpf, int64_t qpc, uint32_t ticks_ms, int32_t qpf_ok) {
  g_emu_qpf = qpf;
  g_emu_qpc = qpc;
  g_emu_qpc_seq_len = 0;
  g_emu_qpc_seq_idx = 0;
  g_emu_ticks_ms = ticks_ms;
  g_emu_timer_qpf_ok = (qpf_ok != 0);
}

extern "C" void emu_set_qpc_seq(const int64_t* vals, int32_t count) {
  g_emu_qpc_seq_idx = 0;
  if (!vals || count <= 0) {
    g_emu_qpc_seq_len = 0;
    return;
  }
  int32_t n = count < 32 ? count : 32;
  for (int32_t i = 0; i < n; ++i) {
    g_emu_qpc_seq[i] = vals[i];
  }
  g_emu_qpc_seq_len = n;
}

extern "C" void emu_set_file_root(const char* root) {
  if (root) {
    snprintf(g_emu_file_root, sizeof(g_emu_file_root), "%s", root);
  }
}

extern "C" void emu_set_pad_pkt(const uint8_t* pkt32) {
  if (pkt32) memcpy(g_emu_pad_pkt32, pkt32, 32U);
  else memset(g_emu_pad_pkt32, 0, 32U);
}

extern "C" void emu_reset_msgbox_count(void) { g_emu_msgbox_cnt = 0; }
extern "C" int32_t emu_get_msgbox_count(void) { return g_emu_msgbox_cnt; }
extern "C" void emu_set_mutex_already_exists(int32_t v) { g_emu_mutex_already_exists = (v != 0); }
extern "C" void emu_reset_mock_tex_release_count(void) { g_emu_mock_tex_release_cnt = 0; }
extern "C" int32_t emu_get_mock_tex_release_count(void) { return g_emu_mock_tex_release_cnt; }
extern "C" void emu_reset_shader_id_counter(uint32_t start_id) { g_emu_shader_next_id = start_id; }
extern "C" void emu_set_crt_rand_seed(uint32_t seed) { g_emu_crt_rand_seed = seed; }

extern "C" uint32_t emu_ptr32_encode(const void* p) { return cl_ptr32_encode(p); }
extern "C" void* emu_ptr32_decode(uint32_t h) { return cl_ptr32_decode_raw(h); }
extern "C" void* emu_malloc(uint32_t sz) { return calloc(1U, sz ? sz : 4U); }
extern "C" void emu_free(void* p) { free(p); }
extern "C" void emu_set_draw_queue_ptr(int32_t slot, void* p) {
  if (slot >= 0 && slot < 10) {
    cl_globals::g_DrawQueuePtrs[slot] = reinterpret_cast<uintptr_t>(p);
  }
}

extern "C" void* emu_resolve_global(uint32_t addr, uint32_t* out_size) {
  auto ret = [out_size](void* p, uint32_t sz) -> void* {
    if (out_size) *out_size = sz;
    return p;
  };
  using namespace cl_globals;
  switch (addr) {
    case 0x005b57a8U: return ret(&g_FadeStepCount, 4U);
    case 0x005b5ac8U: return ret(g_UdConfPresets, sizeof(g_UdConfPresets));
    case 0x005b70c8U: return ret(g_UdConfActive, sizeof(g_UdConfActive));
    case 0x005b8148U: return ret(g_LabelTable, sizeof(g_LabelTable));
    case 0x005bc26cU: return ret(&g_PadLatchMask, 4U);
    case 0x005bd2bcU: return ret(g_KeyBindingTableA, sizeof(g_KeyBindingTableA));
    case 0x005bd324U: return ret(g_KeyBindingTableB, sizeof(g_KeyBindingTableB));
    case 0x006037a0U: return ret(g_StageLightTemplate, sizeof(g_StageLightTemplate));
    case 0x00607ea4U: return ret(g_IdentityMat4, sizeof(g_IdentityMat4));
    case 0x00627bdcU: return ret(g_D3DTexStageClampTable, sizeof(g_D3DTexStageClampTable));
    case 0x00630bc8U: return ret(&g_InputManager, sizeof(g_InputManager));
    case 0x00630be4U: return ret(g_StartupErrorTitle, sizeof(g_StartupErrorTitle));
    case 0x00630ce4U: return ret(g_StartupErrorMessage, sizeof(g_StartupErrorMessage));
    case 0x00630de4U: return ret(&g_StartupErrorHwnd, sizeof(g_StartupErrorHwnd));
    case 0x00630de8U: return ret(&g_HasStartupError, 1U);
    case 0x00630ef8U: return ret(&g_ArenaTopPtr, sizeof(g_ArenaTopPtr));
    case 0x00630efcU: return ret(&g_ArenaCurPtr, sizeof(g_ArenaCurPtr));
    case 0x00630f00U: return ret(g_IhtPathBuf, sizeof(g_IhtPathBuf));
    case 0x00632000U: return ret(g_TaskSlots, sizeof(g_TaskSlots));
    case 0x006320e8U: return ret(&g_ArenaHeadPtr, sizeof(g_ArenaHeadPtr));
    case 0x006320ecU: return ret(&g_StaticArenaBase, sizeof(g_StaticArenaBase));
    case 0x006320f0U: return ret(&g_LanguageId, 4U);
    case 0x00673e68U: return ret(g_DefaultLabel, sizeof(g_DefaultLabel));
    case 0x00674130U: return ret(g_SaveFileObj, sizeof(g_SaveFileObj));
    case 0x00a5d148U: return ret(&g_ConfigDrawMode, 4U);
    case 0x00a5d14cU: return ret(&g_ConfigOutputFps, 4U);
    case 0x00a69520U: return ret(g_VfsListHeads, sizeof(g_VfsListHeads));
    case 0x00a69530U: return ret(g_VfsNodePool, sizeof(g_VfsNodePool));
    case 0x00acad58U: return ret(&g_GameUpdatePhase, 4U);
    case 0x00ad99f4U: return ret(&g_CurrentTaskPtr, sizeof(g_CurrentTaskPtr));
    case 0x00ad01ccU: return ret(g_ActorFlipVec, sizeof(g_ActorFlipVec));
    case 0x00ad02dcU: return ret(g_TempMatrix, sizeof(g_TempMatrix));
    case 0x00ad031cU: return ret(g_TempMatrix1, sizeof(g_TempMatrix1));
    case 0x00ad0410U: return ret(g_GameConfig, sizeof(g_GameConfig));
    case 0x00ad6410U: return ret(&g_PrngSeed, 4U);
    case 0x00ad6414U: return ret(&g_PadButtonsHeld, 4U);
    case 0x00ad6418U: return ret(&g_PadButtonsPrev, 4U);
    case 0x00ad6428U: return ret(g_PadStructs, sizeof(g_PadStructs));
    case 0x00ad998cU: return ret(&g_PadInputFlagA, 4U);
    case 0x00ad99f8U: return ret(g_PadStickAngle, sizeof(g_PadStickAngle));
    case 0x00ad9a00U: return ret(g_PadAxisRaw, sizeof(g_PadAxisRaw));
    case 0x00ad9cfcU: return ret(&g_PadButtonsTrig, 4U);
    case 0x00af5f28U: return ret(g_StageLightRig, sizeof(g_StageLightRig));
    case 0x00afc1d8U: return ret(&g_ActorMirrorByte, 1U);
    case 0x00afc6b8U: return ret(&g_LoopFrameCounter, 4U);
    case 0x00b4db58U: return ret(&g_D3DLastFpsTime, 4U);
    case 0x00b4db5cU: return ret(&g_D3DFpsFrames, 4U);
    case 0x01b4e294U: return ret(g_ViewMat, sizeof(g_ViewMat));
    case 0x01b4e528U: return ret(g_ViewProjMat, sizeof(g_ViewProjMat));
    case 0x01b4e580U: return ret(g_SceneAmbientBase, sizeof(g_SceneAmbientBase));
    case 0x01b4e590U: return ret(g_ViewProjOnlyMat, sizeof(g_ViewProjOnlyMat));
    case 0x01b774bcU: return ret(g_SceneAmbientColor, sizeof(g_SceneAmbientColor));
    case 0x01c1b208U: return ret(&g_TimerQpfChecked, 4U);
    case 0x01c1b20cU: return ret(&g_TimerUsingQpf, 4U);
    case 0x01c1b210U: return ret(&g_TimerQpfFreq, 8U);
    case 0x01c1b218U: return ret(&g_TimerStopTime, 8U);
    case 0x01c1b220U: return ret(&g_TimerLastElapsed, 8U);
    case 0x01c1b228U: return ret(&g_TimerBaseTime, 8U);
    case 0x01c1b230U: return ret(&g_TimerDwordLastElapsed, 8U);
    case 0x01c1b238U: return ret(&g_TimerDwordBaseTime, 8U);
    case 0x01c1b240U: return ret(&g_TimerDwordStopTime, 8U);
    case 0x01c734bcU: return ret(&g_LoopDeltaMs, 4U);
    case 0x005a51ccU: return ret(&g_InputEnabledB, sizeof(g_InputEnabledB));
    case 0x005a52d0U: return ret(&g_CursorShownFlag, sizeof(g_CursorShownFlag));
    case 0x005b2270U: return ret(g_PermTexHandles, sizeof(g_PermTexHandles));
    case 0x005b57ccU: return ret(&g_TitleLastSelected, sizeof(g_TitleLastSelected));
    case 0x005b5890U: return ret(&g_TitleCheckNoticeFlag, sizeof(g_TitleCheckNoticeFlag));
    case 0x005bc818U: return ret(&g_LoopActiveFlag, sizeof(g_LoopActiveFlag));
    case 0x005bd390U: return ret(&g_InputEnabledA, sizeof(g_InputEnabledA));
    case 0x005d30a4U: return ret(&g_ScreenSaverMode, sizeof(g_ScreenSaverMode));
    case 0x005d6344U: return ret(&g_D3DRenderPrimitiveReady, sizeof(g_D3DRenderPrimitiveReady));
    case 0x005d6348U: return ret(&g_D3DInitReady, sizeof(g_D3DInitReady));
    case 0x005d6368U: return ret(&g_BumpOrDualTexMode, sizeof(g_BumpOrDualTexMode));
    case 0x005d75ecU: return ret(&g_D3DRenderMode, sizeof(g_D3DRenderMode));
    case 0x005d75f0U: return ret(g_SceneStageBboxIdxX, sizeof(g_SceneStageBboxIdxX));
    case 0x005d75f8U: return ret(g_SceneStageBboxIdxY, sizeof(g_SceneStageBboxIdxY));
    case 0x005d7600U: return ret(g_SceneStageBboxIdxZ, sizeof(g_SceneStageBboxIdxZ));
    case 0x005ff808U: return ret(g_StageGcsBuf, sizeof(g_StageGcsBuf));
    case 0x00607de0U: return ret(&g_SceneFogEnable, sizeof(g_SceneFogEnable));
    case 0x00607de8U: return ret(&g_FogEnd, sizeof(g_FogEnd));
    case 0x00607e10U: return ret(g_SceneBboxIdxX2, sizeof(g_SceneBboxIdxX2));
    case 0x00607e18U: return ret(g_SceneBboxIdxY2, sizeof(g_SceneBboxIdxY2));
    case 0x00607e20U: return ret(g_SceneBboxIdxZ2, sizeof(g_SceneBboxIdxZ2));
    case 0x00607e28U: return ret(g_SceneBboxIdxX, sizeof(g_SceneBboxIdxX));
    case 0x00607e30U: return ret(g_SceneBboxIdxY, sizeof(g_SceneBboxIdxY));
    case 0x00607e38U: return ret(g_SceneBboxIdxZ, sizeof(g_SceneBboxIdxZ));
    case 0x00630ba0U: return ret(&g_ScreenW, sizeof(g_ScreenW));
    case 0x00630ba4U: return ret(&g_ScreenH, sizeof(g_ScreenH));
    case 0x00630bb4U: return ret(&g_AppHInstance, sizeof(g_AppHInstance));
    case 0x00630bccU: return ret(&g_SoundManager, sizeof(g_SoundManager));
    case 0x00630bd0U: return ret(&g_SubFrameworkMgr, sizeof(g_SubFrameworkMgr));
    case 0x00630bd4U: return ret(&g_ScreenSaverDisabledFlag, sizeof(g_ScreenSaverDisabledFlag));
    case 0x00630decU: return ret(&g_PadInitZeroA, sizeof(g_PadInitZeroA));
    case 0x00630ef0U: return ret(&g_MediaCheckOk, sizeof(g_MediaCheckOk));
    case 0x006320f8U: return ret(&g_PadUiAxisCur, sizeof(g_PadUiAxisCur));
    case 0x006320fcU: return ret(&g_PadUiButtonCur, sizeof(g_PadUiButtonCur));
    case 0x00632104U: return ret(&g_PadUiTrigCur, sizeof(g_PadUiTrigCur));
    case 0x00632105U: return ret(&g_TransientFlag1, sizeof(g_TransientFlag1));
    case 0x00632106U: return ret(&g_TransientFlag2, sizeof(g_TransientFlag2));
    case 0x00632108U: return ret(g_TransientCopyDst, sizeof(g_TransientCopyDst));
    case 0x006324d8U: return ret(&g_Title3DLogoEnabled, sizeof(g_Title3DLogoEnabled));
    case 0x006324f1U: return ret(&g_MoviePlayedFlag, sizeof(g_MoviePlayedFlag));
    case 0x0067097cU: return ret(&g_2DBatchBasePtr, sizeof(g_2DBatchBasePtr));
    case 0x00670980U: return ret(&g_2DBatchStride, sizeof(g_2DBatchStride));
    case 0x00670984U: return ret(&g_2DBatchTexHandle, sizeof(g_2DBatchTexHandle));
    case 0x00670988U: return ret(&g_2DBatchCount, sizeof(g_2DBatchCount));
    case 0x0067098cU: return ret(&g_2DBatchFvfMode, sizeof(g_2DBatchFvfMode));
    case 0x00670990U: return ret(&g_2DTexQueueBusy, sizeof(g_2DTexQueueBusy));
    case 0x00670994U: return ret(&g_2DBatchActive, sizeof(g_2DBatchActive));
    case 0x00671798U: return ret(g_McCheckData, sizeof(g_McCheckData));
    case 0x0067183dU: return ret(&g_MsgBoxConfirmLock, sizeof(g_MsgBoxConfirmLock));
    case 0x00671850U: return ret(&g_MsgBoxType, sizeof(g_MsgBoxType));
    case 0x00671856U: return ret(&g_MsgBoxOpen, sizeof(g_MsgBoxOpen));
    case 0x006732a0U: return ret(&g_MsgCurId, sizeof(g_MsgCurId));
    case 0x006732a4U: return ret(&g_MsgPrevId, sizeof(g_MsgPrevId));
    case 0x006732a8U: return ret(&g_MsgCurSlot, sizeof(g_MsgCurSlot));
    case 0x006732acU: return ret(&g_MsgLruSeq, sizeof(g_MsgLruSeq));
    case 0x006732b0U: return ret(&g_MsgX, sizeof(g_MsgX));
    case 0x006732b4U: return ret(&g_MsgY, sizeof(g_MsgY));
    case 0x006732b8U: return ret(&g_MsgColor, sizeof(g_MsgColor));
    case 0x006732c0U: return ret(&g_MsgDrawActive, sizeof(g_MsgDrawActive));
    case 0x006732c4U: return ret(g_MsgSlots, sizeof(g_MsgSlots));
    case 0x00673308U: return ret(g_MsgSlotTex, sizeof(g_MsgSlotTex));
    case 0x00673c00U: return ret(&g_DebugFlag, sizeof(g_DebugFlag));
    case 0x00673c04U: return ret(&g_GameFpsB, sizeof(g_GameFpsB));
    case 0x00673c08U: return ret(&g_TitleInitFlag, sizeof(g_TitleInitFlag));
    case 0x00673c10U: return ret(&g_StageReadyFlag, sizeof(g_StageReadyFlag));
    case 0x00673c18U: return ret(&g_GameQuitFlag, sizeof(g_GameQuitFlag));
    case 0x00673c1cU: return ret(&g_SubLoopReadyFlag, sizeof(g_SubLoopReadyFlag));
    case 0x00673c20U: return ret(&g_GameFpsA, sizeof(g_GameFpsA));
    case 0x00673c24U: return ret(&g_ExitFlag3c24, sizeof(g_ExitFlag3c24));
    case 0x00673c2cU: return ret(&g_GameInitPresentFlag, sizeof(g_GameInitPresentFlag));
    case 0x00673c2dU: return ret(&g_LoopPaused, sizeof(g_LoopPaused));
    case 0x00673c48U: return ret(&g_SceneStateFlag, sizeof(g_SceneStateFlag));
    case 0x00673c4cU: return ret(&g_ScenePrevStateFlag, sizeof(g_ScenePrevStateFlag));
    case 0x00673c50U: return ret(&g_PerfLastQpc, sizeof(g_PerfLastQpc));
    case 0x00673c58U: return ret(&g_PerfFreq, sizeof(g_PerfFreq));
    case 0x00673c60U: return ret(&g_PerfChecked, sizeof(g_PerfChecked));
    case 0x00673c64U: return ret(&g_LoopLastTimeMs, sizeof(g_LoopLastTimeMs));
    case 0x00673c68U: return ret(&g_TitleCursorIdx, sizeof(g_TitleCursorIdx));
    case 0x00673c70U: return ret(&g_TitleMenuCount, sizeof(g_TitleMenuCount));
    case 0x00673c74U: return ret(&g_TitleScrollOffset, sizeof(g_TitleScrollOffset));
    case 0x00673c78U: return ret(g_TitleItemDisabled, sizeof(g_TitleItemDisabled));
    case 0x00673c80U: return ret(g_TitleSubPath, sizeof(g_TitleSubPath));
    case 0x00673df0U: return ret(&g_TitleInitDoneFlag, sizeof(g_TitleInitDoneFlag));
    case 0x00673df1U: return ret(&g_TitleSubLoaded, sizeof(g_TitleSubLoaded));
    case 0x00673df4U: return ret(&g_TitleSubTimer, sizeof(g_TitleSubTimer));
    case 0x00673df8U: return ret(&g_TitleEnterPressed, sizeof(g_TitleEnterPressed));
    case 0x006740f8U: return ret(g_FadeColors, sizeof(g_FadeColors));
    case 0x00674108U: return ret(g_FadeWorkZero, sizeof(g_FadeWorkZero));
    case 0x0067410cU: return ret(&g_FadePhase, sizeof(g_FadePhase));
    case 0x00674118U: return ret(&g_FadeTimer, sizeof(g_FadeTimer));
    case 0x00674124U: return ret(&g_FadeR, sizeof(g_FadeR));
    case 0x00674125U: return ret(&g_FadeG, sizeof(g_FadeG));
    case 0x00674126U: return ret(&g_FadeB, sizeof(g_FadeB));
    case 0x00674128U: return ret(&g_AnalogLastDirBit, sizeof(g_AnalogLastDirBit));
    case 0x00674336U: return ret(reinterpret_cast<uint8_t*>(g_OptPageState_00674328) + 0x0eU, 1U);
    case 0x006754aeU: return ret(&g_UdConfGamepadFlag, sizeof(g_UdConfGamepadFlag));
    case 0x006754c0U: return ret(&g_AnalogRepeatTimer, sizeof(g_AnalogRepeatTimer));
    case 0x006754c4U: return ret(&g_AnalogRepeatState, sizeof(g_AnalogRepeatState));
    case 0x006754c8U: return ret(&g_FadeQuadType, sizeof(g_FadeQuadType));
    case 0x006754d4U: return ret(&g_ConfirmYesNoCursor, sizeof(g_ConfirmYesNoCursor));
    case 0x0067555eU: return ret(&g_ScreenFadeActive, sizeof(g_ScreenFadeActive));
    case 0x00675574U: return ret(&g_PadHoldTickCnt, sizeof(g_PadHoldTickCnt));
    case 0x00677358U: return ret(&g_PadPollBusy, sizeof(g_PadPollBusy));
    case 0x00677360U: return ret(&g_McYesNoState, sizeof(g_McYesNoState));
    case 0x0067736cU: return ret(&g_McYesNoTimer, sizeof(g_McYesNoTimer));
    case 0x006775ecU: return ret(&g_McSelectedSlot, sizeof(g_McSelectedSlot));
    case 0x006775f0U: return ret(&g_McModalResult, sizeof(g_McModalResult));
    case 0x006775f8U: return ret(&g_McMode, sizeof(g_McMode));
    case 0x00677656U: return ret(&g_McSaveCheckState, sizeof(g_McSaveCheckState));
    case 0x00677696U: return ret(&g_McFlowSub, sizeof(g_McFlowSub));
    case 0x006776a0U: return ret(&g_McPromptDone, sizeof(g_McPromptDone));
    case 0x006776a8U: return ret(&g_McErrCount, sizeof(g_McErrCount));
    case 0x006776c4U: return ret(&g_CurrentMcCheckPtr, sizeof(g_CurrentMcCheckPtr));
    case 0x006776c8U: return ret(&g_McRetryWait, sizeof(g_McRetryWait));
    case 0x00677950U: return ret(&g_TitleMenuDrawFlag, sizeof(g_TitleMenuDrawFlag));
    case 0x00677954U: return ret(&g_TitleArrowUpFlag, sizeof(g_TitleArrowUpFlag));
    case 0x00677958U: return ret(&g_TitleArrowDownFlag, sizeof(g_TitleArrowDownFlag));
    case 0x0067795cU: return ret(&g_TitleAnimTimerA, sizeof(g_TitleAnimTimerA));
    case 0x00677960U: return ret(&g_TitleAnimTimerB, sizeof(g_TitleAnimTimerB));
    case 0x00677968U: return ret(&g_TitlePicLoadedFlag, sizeof(g_TitlePicLoadedFlag));
    case 0x00677970U: return ret(&g_GameOverSprite, sizeof(g_GameOverSprite));
    case 0x0067899cU: return ret(&g_InputHResult, sizeof(g_InputHResult));
    case 0x006789b0U: return ret(&g_PadWorkZero, sizeof(g_PadWorkZero));
    case 0x006789d0U: return ret(g_PadPortReady, sizeof(g_PadPortReady));
    case 0x006789d8U: return ret(g_PadWorkBuf, sizeof(g_PadWorkBuf));
    case 0x00678a44U: return ret(&g_InputActivePort, sizeof(g_InputActivePort));
    case 0x00678a48U: return ret(&g_InputPrevActivePort, sizeof(g_InputPrevActivePort));
    case 0x00678a60U: return ret(&g_FpsOverlayPtr, sizeof(g_FpsOverlayPtr));
    case 0x00693d38U: return ret(&g_SavedLoopActive_00693d38, sizeof(g_SavedLoopActive_00693d38));
    case 0x00694d64U: return ret(g_FadeStateWords, sizeof(g_FadeStateWords));
    case 0x00694d82U: return ret(&g_FadeOverlayBusy_00694d82, sizeof(g_FadeOverlayBusy_00694d82));
    case 0x00694d84U: return ret(&g_FadeOverlayCd_00694d84, sizeof(g_FadeOverlayCd_00694d84));
    case 0x00694d88U: return ret(&g_NowLoadingActive_00694d88, sizeof(g_NowLoadingActive_00694d88));
    case 0x00694d89U: return ret(&g_FadeCaptureReq, sizeof(g_FadeCaptureReq));
    case 0x00694d8aU: return ret(&g_FadeCaptureDone, sizeof(g_FadeCaptureDone));
    case 0x00694d90U: return ret(&g_NowLoadingSkip_00694d90, sizeof(g_NowLoadingSkip_00694d90));
    case 0x00696e3cU: return ret(&g_SlotRotateA, sizeof(g_SlotRotateA));
    case 0x0069ce40U: return ret(&g_SlotRotateC, sizeof(g_SlotRotateC));
    case 0x0069ce44U: return ret(&g_SlotRotateB, sizeof(g_SlotRotateB));
    case 0x007b4180U: return ret(&g_RenderCmdPtr, sizeof(g_RenderCmdPtr));
    case 0x007b4188U: return ret(g_RenderCmdPool, sizeof(g_RenderCmdPool));
    case 0x00934188U: return ret(&g_RenderQueueSlotIdx, sizeof(g_RenderQueueSlotIdx));
    case 0x00934190U: return ret(&g_GpuSlotFlag, sizeof(g_GpuSlotFlag));
    case 0x00934198U: return ret(g_GpuListCounts, sizeof(g_GpuListCounts));
    case 0x009351afU: return ret(g_GpuListIndices, sizeof(g_GpuListIndices));
    case 0x009353b0U: return ret(g_GpuListFlags, sizeof(g_GpuListFlags));
    case 0x00a5d150U: return ret(&g_D3DDrawCallCount, sizeof(g_D3DDrawCallCount));
    case 0x00a5d180U: return ret(&g_CustomScreenW, sizeof(g_CustomScreenW));
    case 0x00a5d3b4U: return ret(&g_CustomScreenH, sizeof(g_CustomScreenH));
    case 0x00a5d3b8U: return ret(&g_UseCustomResolution, sizeof(g_UseCustomResolution));
    case 0x00a63638U: return ret(g_DrawQueue0, sizeof(g_DrawQueue0));
    case 0x00a636d8U: return ret(g_DrawQueue1, sizeof(g_DrawQueue1));
    case 0x00a63718U: return ret(g_DrawQueue2, sizeof(g_DrawQueue2));
    case 0x00a63758U: return ret(&g_DrawSlotTagA, sizeof(g_DrawSlotTagA));
    case 0x00a6375cU: return ret(&g_DrawSlotTagB, sizeof(g_DrawSlotTagB));
    case 0x00a63760U: return ret(g_DrawDefaultCmd, sizeof(g_DrawDefaultCmd));
    case 0x00a63adcU: return ret(g_PerfCounterBuf, sizeof(g_PerfCounterBuf));
    case 0x00a690b8U: return ret(g_StageTileClear, sizeof(g_StageTileClear));
    case 0x00a694b8U: return ret(&g_StageTileBaseTag, sizeof(g_StageTileBaseTag));
    case 0x00a694bcU: return ret(&g_StageTileCursor, sizeof(g_StageTileCursor));
    case 0x00a694c0U: return ret(&g_StagePacPtr, sizeof(g_StagePacPtr));
    case 0x00a694d0U: return ret(g_StageTileWork, sizeof(g_StageTileWork));
    case 0x00a69500U: return ret(&g_StageGcsHeader, sizeof(g_StageGcsHeader));
    case 0x00a69504U: return ret(&g_StagePacHeader, sizeof(g_StagePacHeader));
    case 0x00a69514U: return ret(&g_ScenePacStageSlot, sizeof(g_ScenePacStageSlot));
    case 0x00a69518U: return ret(&g_ScenePacTexCount, sizeof(g_ScenePacTexCount));
    case 0x00ad03e8U: return ret(&g_SaveFilePresent, sizeof(g_SaveFilePresent));
    case 0x00ad03f8U: return ret(g_PadRepeatCntA, sizeof(g_PadRepeatCntA));
    case 0x00ad03faU: return ret(g_PadRepeatCntB, sizeof(g_PadRepeatCntB));
    case 0x00ad0400U: return ret(&g_FadeReqType, sizeof(g_FadeReqType));
    case 0x00ad0404U: return ret(&g_StageSlotPtr, sizeof(g_StageSlotPtr));
    case 0x00ad0429U: return ret(&g_UdConfPresetIndex, sizeof(g_UdConfPresetIndex));
    case 0x00ad0608U: return ret(g_SaveSysWork, sizeof(g_SaveSysWork));
    case 0x00ad1c58U: return ret(g_SaveSlotsWork, sizeof(g_SaveSlotsWork));
    case 0x00ad2a38U: return ret(g_MenuSlotData, sizeof(g_MenuSlotData));
    case 0x00ad7528U: return ret(g_SaveSysBuf, sizeof(g_SaveSysBuf));
    case 0x00ad7938U: return ret(g_MenuConfigBak, sizeof(g_MenuConfigBak));
    case 0x00ad7978U: return ret(g_OptionBak, sizeof(g_OptionBak));
    case 0x00ad8b78U: return ret(g_SaveSlotsBuf, sizeof(g_SaveSlotsBuf));
    case 0x00ad9cf0U: return ret(g_PadBtnRepeatArr, sizeof(g_PadBtnRepeatArr));
    case 0x00ad9cf8U: return ret(g_PadBtnTrigArr, sizeof(g_PadBtnTrigArr));
    case 0x00ad9d0cU: return ret(g_PadBtnCur, sizeof(g_PadBtnCur));
    case 0x00ad9d14U: return ret(g_PadBtnHist1, sizeof(g_PadBtnHist1));
    case 0x00ad9d1cU: return ret(g_PadBtnHist2, sizeof(g_PadBtnHist2));
    case 0x00ad9d24U: return ret(g_PadBtnHist3, sizeof(g_PadBtnHist3));
    case 0x00ad9d30U: return ret(&g_GpuActiveBufIdx, sizeof(g_GpuActiveBufIdx));
    case 0x00ad9f24U: return ret(&g_SoundPrngSeed, sizeof(g_SoundPrngSeed));
    case 0x00aded38U: return ret(g_StageDataArray, sizeof(g_StageDataArray));
    case 0x00af5f1cU: return ret(&g_SceneTransitionFlag, sizeof(g_SceneTransitionFlag));
    case 0x00af5f20U: return ret(g_PadReplayMask, sizeof(g_PadReplayMask));
    case 0x00af6abcU: return ret(&g_PadPollTicks, sizeof(g_PadPollTicks));
    case 0x00afa7c0U: return ret(&g_StageSlotIdx, sizeof(g_StageSlotIdx));
    case 0x00afa7c4U: return ret(&g_LoopFrameMod4, sizeof(g_LoopFrameMod4));
    case 0x00afc6baU: return ret(&g_GameExitRequest, sizeof(g_GameExitRequest));
    case 0x00afc6c0U: return ret(g_OptionData, sizeof(g_OptionData));
    case 0x00afd8e4U: return ret(&g_PadPollSeq, sizeof(g_PadPollSeq));
    case 0x00b1e92cU: return ret(g_StageGcsFileBuf, sizeof(g_StageGcsFileBuf));
    case 0x00b22930U: return ret(g_MainFrameworkBuf, sizeof(g_MainFrameworkBuf));
    case 0x00b4ceecU: return ret(&g_SingleInstanceMutex, sizeof(g_SingleInstanceMutex));
    case 0x00b4dbccU: return ret(&g_D3DBoundTexHandle, sizeof(g_D3DBoundTexHandle));
    case 0x00b4dbd0U: return ret(&g_D3DDeviceGlobal, sizeof(g_D3DDeviceGlobal));
    case 0x00b4dc08U: return ret(&g_D3DTexFmtFlag0, sizeof(g_D3DTexFmtFlag0));
    case 0x00b4dc0cU: return ret(&g_D3DTexFmtFlag1, sizeof(g_D3DTexFmtFlag1));
    case 0x00b4dc10U: return ret(&g_D3DTexFmtFlag2, sizeof(g_D3DTexFmtFlag2));
    case 0x00b4dd10U: return ret(&g_D3DMaxTexStages, sizeof(g_D3DMaxTexStages));
    case 0x00b4dd14U: return ret(&g_D3DHasMultitex, sizeof(g_D3DHasMultitex));
    case 0x00b4dd18U: return ret(&g_D3DShaderCapMode, sizeof(g_D3DShaderCapMode));
    case 0x00b4dd1cU: return ret(&g_D3DVertexBlendEnable, sizeof(g_D3DVertexBlendEnable));
    case 0x00b4dd20U: return ret(&g_D3DTexPixelMode, sizeof(g_D3DTexPixelMode));
    case 0x00b4dd28U: return ret(&g_D3DSpecularCap, sizeof(g_D3DSpecularCap));
    case 0x01b4e078U: return ret(g_TexBaseDir, sizeof(g_TexBaseDir));
    case 0x01b4e180U: return ret(&g_SceneD3DVertexFmt, sizeof(g_SceneD3DVertexFmt));
    case 0x01b4e184U: return ret(&g_TexCacheUseDirectPath, sizeof(g_TexCacheUseDirectPath));
    case 0x01b4e288U: return ret(&g_FogColorR, sizeof(g_FogColorR));
    case 0x01b4e28cU: return ret(&g_FogColorG, sizeof(g_FogColorG));
    case 0x01b4e290U: return ret(&g_FogColorB, sizeof(g_FogColorB));
    case 0x01b4e4d4U: return ret(&g_ViewHalfW, sizeof(g_ViewHalfW));
    case 0x01b4e4d8U: return ret(&g_ViewHalfH, sizeof(g_ViewHalfH));
    case 0x01b4e4dcU: return ret(&g_ViewMode32, sizeof(g_ViewMode32));
    case 0x01b4e4e4U: return ret(&g_SceneLightRoot, sizeof(g_SceneLightRoot));
    case 0x01b4e57cU: return ret(&g_SceneCamRoot, sizeof(g_SceneCamRoot));
    case 0x01b4e58cU: return ret(&g_FogColorARGB, sizeof(g_FogColorARGB));
    case 0x01b4e610U: return ret(&g_SceneModelRoot, sizeof(g_SceneModelRoot));
    case 0x01b4ee18U: return ret(&g_SceneNodeRoot, sizeof(g_SceneNodeRoot));
    case 0x01b4ee5cU: return ret(&g_ViewWidth32, sizeof(g_ViewWidth32));
    case 0x01b4ee60U: return ret(&g_SceneViewAspect, sizeof(g_SceneViewAspect));
    case 0x01b4eea8U: return ret(&g_FogStart, sizeof(g_FogStart));
    case 0x01b4eeacU: return ret(&g_SceneObjAllocBytes, sizeof(g_SceneObjAllocBytes));
    case 0x01b4eeb0U: return ret(&g_SceneAnimAllocBytes, sizeof(g_SceneAnimAllocBytes));
    case 0x01b4eeb4U: return ret(&g_SceneNodeAllocBytes, sizeof(g_SceneNodeAllocBytes));
    case 0x01b4eec8U: return ret(&g_D3DPrimMode, sizeof(g_D3DPrimMode));
    case 0x01b4eed0U: return ret(g_D3DCurTexDesc, sizeof(g_D3DCurTexDesc));
    case 0x01b774b8U: return ret(&g_SceneAmbientIsWhite, sizeof(g_SceneAmbientIsWhite));
    case 0x01b774c8U: return ret(g_SceneLightEnabled, sizeof(g_SceneLightEnabled));
    case 0x01b774e8U: return ret(g_SceneLights, sizeof(g_SceneLights));
    case 0x01b77828U: return ret(g_D3DShaderIsCustom, sizeof(g_D3DShaderIsCustom));
    case 0x01b87828U: return ret(g_D3DShadowShaderIds, sizeof(g_D3DShadowShaderIds));
    case 0x01b87830U: return ret(g_D3DShadowSpecShaderIds, sizeof(g_D3DShadowSpecShaderIds));
    case 0x01b87838U: return ret(g_D3DBasicShaderIds, sizeof(g_D3DBasicShaderIds));
    case 0x01b87840U: return ret(g_D3DBasicSpecShaderIds, sizeof(g_D3DBasicSpecShaderIds));
    case 0x01b87848U: return ret(g_D3DBumpShaderIds, sizeof(g_D3DBumpShaderIds));
    case 0x01b87850U: return ret(g_D3DBumpSpecShaderIds, sizeof(g_D3DBumpSpecShaderIds));
    case 0x01b87858U: return ret(g_D3DBumpDiffuseShaderIds, sizeof(g_D3DBumpDiffuseShaderIds));
    case 0x01b87868U: return ret(g_D3DEnvShaderIds, sizeof(g_D3DEnvShaderIds));
    case 0x01b87870U: return ret(g_D3DEnvSpecShaderIds, sizeof(g_D3DEnvSpecShaderIds));
    case 0x01b87878U: return ret(g_D3DSpecBumpShaderIds, sizeof(g_D3DSpecBumpShaderIds));
    case 0x01b87880U: return ret(&g_D3DVSShadowVolume, sizeof(g_D3DVSShadowVolume));
    case 0x01b878b8U: return ret(g_D3DShader88b8, sizeof(g_D3DShader88b8));
    case 0x01b878c0U: return ret(g_D3DShader88c0, sizeof(g_D3DShader88c0));
    case 0x01b878d0U: return ret(&g_D3DPSBump, sizeof(g_D3DPSBump));
    case 0x01b878d8U: return ret(&g_D3DPSBumpSpec, sizeof(g_D3DPSBumpSpec));
    case 0x01b878dcU: return ret(&g_D3DPSDiffuse3Light, sizeof(g_D3DPSDiffuse3Light));
    case 0x01b878e0U: return ret(&g_D3DPSDiffuse3LightBump, sizeof(g_D3DPSDiffuse3LightBump));
    case 0x01b888f0U: return ret(g_D3DCustomPSAsmBuf, sizeof(g_D3DCustomPSAsmBuf));
    case 0x01b888f8U: return ret(&g_SceneStageAltFlag, sizeof(g_SceneStageAltFlag));
    case 0x01b888fcU: return ret(&g_SceneStageModeFlag, sizeof(g_SceneStageModeFlag));
    case 0x01b88900U: return ret(g_SkinTangentBase, 90003U * sizeof(uint32_t));
    case 0x01b8890cU: return ret(g_BumpFallbackVecs, 90000U * sizeof(uint32_t));
    case 0x01be0740U: return ret(g_BumpBinormalFallback, sizeof(g_BumpBinormalFallback));
    case 0x01bfdc04U: return ret(&g_BumpTangentSrcMode, sizeof(g_BumpTangentSrcMode));
    case 0x01bfdc08U: return ret(g_SkinTransformedPos, sizeof(g_SkinTransformedPos));
    case 0x01c1b0c8U: return ret(&g_SkinSoftwareXformed, sizeof(g_SkinSoftwareXformed));
    case 0x01c1b0ccU: return ret(&g_SkinGroupCount, sizeof(g_SkinGroupCount));
    case 0x01c1b0d0U: return ret(&g_SkinCurFvf, sizeof(g_SkinCurFvf));
    case 0x01c1b0d4U: return ret(&g_SkinGroupMatIdxPtr, sizeof(g_SkinGroupMatIdxPtr));
    case 0x01c1b0d8U: return ret(&g_SkinMeshSrc, sizeof(g_SkinMeshSrc));
    case 0x01c1b0e0U: return ret(&g_SkinBoneWeightTbl, sizeof(g_SkinBoneWeightTbl));
    case 0x01c1b0e4U: return ret(&g_SkinIdxMapCount, sizeof(g_SkinIdxMapCount));
    case 0x01c1b0e8U: return ret(&g_SkinUvSetCount, sizeof(g_SkinUvSetCount));
    case 0x01c1b0ecU: return ret(&g_SkinVtxStride, sizeof(g_SkinVtxStride));
    case 0x01c1b0f4U: return ret(&g_SkinGroupKeysPtr, sizeof(g_SkinGroupKeysPtr));
    case 0x01c1b0f8U: return ret(&g_SkinIdxMapPtr, sizeof(g_SkinIdxMapPtr));
    case 0x01c1b0fcU: return ret(&g_SkinMeshFlagA, sizeof(g_SkinMeshFlagA));
    case 0x005d635cU: return ret(&g_CameraNearClampMode, sizeof(g_CameraNearClampMode));
    case 0x005d636cU: return ret(&g_StageEnvAlphaMode, sizeof(g_StageEnvAlphaMode));
    case 0x005d63a8U: return ret(&g_CameraCtrlPtr, sizeof(g_CameraCtrlPtr));
    case 0x005d71a8U: return ret(&g_FogHwMode, sizeof(g_FogHwMode));
    case 0x00602994U: return ret(g_CamOriginVec, sizeof(g_CamOriginVec));
    case 0x006029d4U: return ret(&g_AlgCurPtr, sizeof(g_AlgCurPtr));
    case 0x006754f0U: return ret(&g_RenderFogTarget, sizeof(g_RenderFogTarget));
    case 0x00675552U: return ret(&g_LoadNowLoadingFlag, sizeof(g_LoadNowLoadingFlag));
    case 0x00675554U: return ret(&g_RenderFogCur, sizeof(g_RenderFogCur));
    case 0x0067555cU: return ret(&g_CombatPadFlag555c, sizeof(g_CombatPadFlag555c));
    case 0x0067555dU: return ret(&g_CombatPadFlag555d, sizeof(g_CombatPadFlag555d));
    case 0x0067555fU: return ret(&g_CombatLoopAbortFlag, sizeof(g_CombatLoopAbortFlag));
    case 0x00675570U: return ret(&g_LoadNowLoadingDots, sizeof(g_LoadNowLoadingDots));
    case 0x00693ce0U: return ret(&g_GsBlendParam, sizeof(g_GsBlendParam));
    case 0x00693d18U: return ret(g_GsRegCache, sizeof(g_GsRegCache));
    case 0x00a5d6f0U: return ret(g_CombatCamVisPtrs, sizeof(g_CombatCamVisPtrs));
    case 0x00a5dff0U: return ret(g_CombatCamVisGrid, sizeof(g_CombatCamVisGrid));
    case 0x00a5e7f0U: return ret(&g_CamTargetOverrideFlag, sizeof(g_CamTargetOverrideFlag));
    case 0x00a5e7f8U: return ret(g_CameraWorkBuf, sizeof(g_CameraWorkBuf));
    case 0x00a5eb90U: return ret(g_ViewProjCombined, sizeof(g_ViewProjCombined));
    case 0x00a5ebd0U: return ret(g_ParticleWorkBuf, sizeof(g_ParticleWorkBuf));
    case 0x00a63190U: return ret(g_CameraViewMatTmp, sizeof(g_CameraViewMatTmp));
    case 0x00a63770U: return ret(g_ClearColorQuad, sizeof(g_ClearColorQuad));
    case 0x00a637d0U: return ret(&g_StageSortReverseFlag, sizeof(g_StageSortReverseFlag));
    case 0x00a63ad8U: return ret(&g_EnvTexHandle, sizeof(g_EnvTexHandle));
    case 0x00a63b1cU: return ret(&g_FogSavedParam, sizeof(g_FogSavedParam));
    case 0x00a641faU: return ret(g_OverlayFadeWords, sizeof(g_OverlayFadeWords));
    case 0x00a64200U: return ret(g_ActorRenderPool, sizeof(g_ActorRenderPool));
    case 0x00a67180U: return ret(g_HudSpritePoolA, sizeof(g_HudSpritePoolA));
    case 0x00a679a8U: return ret(g_HudSpritePoolB, sizeof(g_HudSpritePoolB));
    case 0x00a68b48U: return ret(&g_EffectMgrTargetState_00a68b48, sizeof(g_EffectMgrTargetState_00a68b48));
    case 0x00a68b50U: return ret(g_EffectMgrWork, sizeof(g_EffectMgrWork));
    case 0x00a68bb0U: return ret(g_EffectMgrWorkExt_00a68bb0, sizeof(g_EffectMgrWorkExt_00a68bb0));
    case 0x00ad03e0U: return ret(&g_FogColorCur, sizeof(g_FogColorCur));
    case 0x00ad03e4U: return ret(&g_FogColorAlt, sizeof(g_FogColorAlt));
    case 0x00ad03ecU: return ret(&g_ModeUnlockFlag, sizeof(g_ModeUnlockFlag));
    case 0x00ad0448U: return ret(g_MissionConfigSaved, sizeof(g_MissionConfigSaved));
    case 0x00ad6408U: return ret(&g_ActiveCameraPtr, sizeof(g_ActiveCameraPtr));
    case 0x00ad99a0U: return ret(g_GameModeWork, sizeof(g_GameModeWork));
    case 0x00ad9b30U: return ret(g_MissionConfigWork, sizeof(g_MissionConfigWork));
    case 0x00ad9d38U: return ret(g_MissionConfigBackup, sizeof(g_MissionConfigBackup));
    case 0x00ad9f28U: return ret(g_Player0Buf, sizeof(g_Player0Buf));
    case 0x00adc030U: return ret(g_Player1Buf, sizeof(g_Player1Buf));
    case 0x00afb918U: return ret(g_CombatCameraWork, sizeof(g_CombatCameraWork));
    case 0x00afd8c0U: return ret(g_StageUnlockSlot, sizeof(g_StageUnlockSlot));
    case 0x00afd940U: return ret(g_AlgSlotPtrs, sizeof(g_AlgSlotPtrs));
    case 0x00afdb40U: return ret(g_AlgArenaBuf, sizeof(g_AlgArenaBuf));
    case 0x00ad03a0U: return ret(&g_DepthFadeBias, sizeof(g_DepthFadeBias));
    case 0x00ad03a4U: return ret(&g_DepthFadeScale, sizeof(g_DepthFadeScale));
    case 0x00ad0440U: return ret(&g_DepthFadeNear, sizeof(g_DepthFadeNear));
    case 0x00ad9d34U: return ret(&g_DepthFadeFar, sizeof(g_DepthFadeFar));
    case 0x00694f98U: return ret(&g_DepthFadeAlt, sizeof(g_DepthFadeAlt));
    case 0x01c73100U: return ret(&g_SceneMatRoot, sizeof(g_SceneMatRoot));
    case 0x006779d8U: return ret(g_DeferredCallPool, sizeof(g_DeferredCallPool));
    case 0x00678978U: return ret(&g_DeferredCallCount, sizeof(g_DeferredCallCount));
    case 0x00681320U: return ret(g_PlayerWorkVars, sizeof(g_PlayerWorkVars));
    case 0x00ada66cU: return ret(reinterpret_cast<uint8_t*>(g_Player0Buf) + 0x744U, 4U);
    case 0x00ada678U: return ret(reinterpret_cast<uint8_t*>(g_Player0Buf) + 0x750U, 16U);
    case 0x00adbd39U: return ret(reinterpret_cast<uint8_t*>(g_Player0Buf) + 0x1e11U, 1U);
    case 0x00b1db48U: return ret(g_WallColScratch, sizeof(g_WallColScratch));
    case 0x00b1dbd0U: return ret(g_WaveSpawnerPool, sizeof(g_WaveSpawnerPool));
    case 0x00b1e710U: return ret(g_EnemyTargetSlotWork, sizeof(g_EnemyTargetSlotWork));
    case 0x00b1e820U: return ret(g_StageItemCpcWork, sizeof(g_StageItemCpcWork));
    case 0x00b2292cU: return ret(&g_GcsInitPassFlag, sizeof(g_GcsInitPassFlag));
    case 0x00670971U: return ret(&g_SoundEnabled, sizeof(g_SoundEnabled));
    case 0x00670978U: return ret(&g_SoundActiveCh, sizeof(g_SoundActiveCh));
    case 0x005b0f1cU: return ret(&g_SoundInitStage, sizeof(g_SoundInitStage));
    case 0x006700acU: return ret(g_SoundGroupVol, sizeof(g_SoundGroupVol));
    case 0x0066f6c0U: return ret(g_SoundGroupBank, sizeof(g_SoundGroupBank));
    case 0x0066ffa4U: return ret(g_SoundGroupCueMax, sizeof(g_SoundGroupCueMax));
    case 0x006326a0U: return ret(g_SoundGroupLoaded, sizeof(g_SoundGroupLoaded));
    case 0x005ce9b4U: return ret(&g_SoundActorOverrideBank, sizeof(g_SoundActorOverrideBank));
    case 0x00683458U: return ret(g_SoundCurBankMask_00683458, sizeof(g_SoundCurBankMask_00683458));
    case 0x00683460U: return ret(g_StagePreloadCpcBits, sizeof(g_StagePreloadCpcBits));
    case 0x005d2e18U: return ret(g_Unk005d2e18, sizeof(g_Unk005d2e18));
    case 0x005d1d68U: return ret(g_Unk005d1d68, sizeof(g_Unk005d1d68));
    case 0x005d1754U: return ret(g_Unk005d1754, sizeof(g_Unk005d1754));
    case 0x00678a6cU: return ret(&g_ClothPrevClip_00678a6c, sizeof(g_ClothPrevClip_00678a6c));
    case 0x00683bc4U: return ret(&g_BgmStageId, sizeof(g_BgmStageId));
    case 0x0066ffa0U: return ret(&g_BgmMasterVol, sizeof(g_BgmMasterVol));
    case 0x006327b4U: return ret(g_BgmStreamVol, sizeof(g_BgmStreamVol));
    case 0x006327a4U: return ret(g_BgmPausedFlag, sizeof(g_BgmPausedFlag));
    case 0x00670960U: return ret(g_BgmCurrentTrack, sizeof(g_BgmCurrentTrack));
    case 0x005a7be8U: return ret(&g_BgmSwapMaintitle, sizeof(g_BgmSwapMaintitle));
    case 0x00acad5cU: return ret(&g_RenderAlphaOverrideFlag, sizeof(g_RenderAlphaOverrideFlag));
    case 0x00acad60U: return ret(&g_RenderAlphaOverrideVal, sizeof(g_RenderAlphaOverrideVal));
    case 0x00ad039cU: return ret(&g_SceneFadeLevel_00ad039c, sizeof(g_SceneFadeLevel_00ad039c));
    case 0x00a5d158U: return ret(&g_2DPrimBatchMode, sizeof(g_2DPrimBatchMode));
    case 0x00a5d15cU: return ret(&g_2DPrimSpriteMode, sizeof(g_2DPrimSpriteMode));
    case 0x00a5d164U: return ret(&g_2DPrimFlushA, sizeof(g_2DPrimFlushA));
    case 0x00a5d16cU: return ret(&g_2DPrimIdxCount, sizeof(g_2DPrimIdxCount));
    case 0x00a5d170U: return ret(&g_2DPrimFlushB, sizeof(g_2DPrimFlushB));
    case 0x00a5d174U: return ret(&g_2DPrimPresetRet, sizeof(g_2DPrimPresetRet));
    case 0x00a5d178U: return ret(&g_2DPrimTriVertCount, sizeof(g_2DPrimTriVertCount));
    case 0x00a5d17cU: return ret(&g_2DPrimSpriteVertCount, sizeof(g_2DPrimSpriteVertCount));
    case 0x00ac6d58U: return ret(g_TempFixedVerts_00ac6d58, sizeof(g_TempFixedVerts_00ac6d58));
    case 0x00696df8U: return ret(g_GsTexSlotRing_00696df8, sizeof(g_GsTexSlotRing_00696df8));
    case 0x0079e120U: return ret(g_D3DScreenVertBuf_0079e120, sizeof(g_D3DScreenVertBuf_0079e120));
    case 0x007b4174U: return ret(&g_D3DScreenVertCnt_007b4174, sizeof(g_D3DScreenVertCnt_007b4174));
    case 0x005d30c8U: return ret(&g_D3DTexCurW_005d30c8, sizeof(g_D3DTexCurW_005d30c8));
    case 0x005d30ccU: return ret(&g_D3DTexCurH_005d30cc, sizeof(g_D3DTexCurH_005d30cc));
    case 0x00ab0d58U: return ret(g_2DVertBuf3, sizeof(g_2DVertBuf3));
    case 0x00682c30U: return ret(g_SoundFadeCmdQueue_00682c30, sizeof(g_SoundFadeCmdQueue_00682c30));
    case 0x0068344cU: return ret(&g_SoundFadeCmdWriteIdx_0068344c, sizeof(g_SoundFadeCmdWriteIdx_0068344c));
    case 0x0069d270U: return ret(g_FxBlurParams_0069d270, sizeof(g_FxBlurParams_0069d270));
    case 0x0079e0a4U: return ret(&g_FxBlurActive_0079e0a4, sizeof(g_FxBlurActive_0079e0a4));
    case 0x00694d8cU: return ret(&g_NowLoadingTexHandle_00694d8c, sizeof(g_NowLoadingTexHandle_00694d8c));
    case 0x0067322cU: return ret(&g_InterConfirmTex0_0067322c, sizeof(g_InterConfirmTex0_0067322c));
    case 0x00673230U: return ret(&g_InterConfirmTex1_00673230, sizeof(g_InterConfirmTex1_00673230));
    case 0x00673b08U: return ret(g_MenuCursorWork_00673b08, sizeof(g_MenuCursorWork_00673b08));
    case 0x00673b60U: return ret(g_HudMsgBannerState_00673b60, sizeof(g_HudMsgBannerState_00673b60));
    case 0x00ad63efU: return ret(&g_MenuCursorActive_00ad63ef, sizeof(g_MenuCursorActive_00ad63ef));
    case 0x00675c78U: return ret(&g_ItemIconSprite_00675c78, sizeof(g_ItemIconSprite_00675c78));
    case 0x005ba9b4U: return ret(&g_ItemIconCurId_005ba9b4, sizeof(g_ItemIconCurId_005ba9b4));
    case 0x00632690U: return ret(&g_Unk00632690, sizeof(g_Unk00632690));
    case 0x00673238U: return ret(g_Unk00673238, sizeof(g_Unk00673238));
    case 0x006732bcU: return ret(&g_Unk006732bc, sizeof(g_Unk006732bc));
    case 0x00673329U: return ret(&g_Unk00673329, sizeof(g_Unk00673329));
    case 0x00675460U: return ret(&g_Unk00675460, sizeof(g_Unk00675460));
    case 0x00675484U: return ret(&g_Unk00675484, sizeof(g_Unk00675484));
    case 0x00674342U: return ret(reinterpret_cast<uint8_t*>(g_OptPageState_00674328) + 0x1aU, 2U);
    case 0x0067765aU: return ret(&g_McSaveCheckB, sizeof(g_McSaveCheckB));
    case 0x0067765eU: return ret(&g_McSaveCheckC, sizeof(g_McSaveCheckC));
    case 0x006776d4U: return ret(g_FontTexHandles, sizeof(g_FontTexHandles));
    case 0x0067d880U: return ret(&g_Unk0067d880, sizeof(g_Unk0067d880));
    case 0x0067d9b4U: return ret(&g_Unk0067d9b4, sizeof(g_Unk0067d9b4));
    case 0x0067da14U: return ret(&g_Unk0067da14, sizeof(g_Unk0067da14));
    case 0x0067e748U: return ret(&g_Unk0067e748, sizeof(g_Unk0067e748));
    case 0x0069d254U: return ret(&g_Unk0069d254, sizeof(g_Unk0069d254));
    case 0x0069d256U: return ret(&g_Unk0069d256, sizeof(g_Unk0069d256));
    case 0x0069d258U: return ret(&g_Unk0069d258, sizeof(g_Unk0069d258));
    case 0x00937640U: return ret(&g_Unk00937640, sizeof(g_Unk00937640));
    case 0x00937642U: return ret(&g_Unk00937642, sizeof(g_Unk00937642));
    case 0x00959d10U: return ret(&g_SpawnedUnitIdx_00959d10, sizeof(g_SpawnedUnitIdx_00959d10));
    case 0x0095c160U: return ret(&g_Unk0095c160, sizeof(g_Unk0095c160));
    case 0x00b4dbfcU: return ret(&g_Unk00b4dbfc, sizeof(g_Unk00b4dbfc));
    case 0x00a5d3e8U: return ret(&g_Unk00a5d3e8, sizeof(g_Unk00a5d3e8));
    case 0x00a5d3ecU: return ret(g_Unk00a5d3ec, sizeof(g_Unk00a5d3ec));
    case 0x00a5d46cU: return ret(g_Unk00a5d46c, sizeof(g_Unk00a5d46c));
    case 0x00a686f4U: return ret(&g_PrngStateA_00a686f4, sizeof(g_PrngStateA_00a686f4));
    case 0x00a686f8U: return ret(&g_PrngStateB_00a686f8, sizeof(g_PrngStateB_00a686f8));
    case 0x00a80df8U: return ret(g_ShadowAuraAndQueue_00a80df8, sizeof(g_ShadowAuraAndQueue_00a80df8));
    case 0x00a80e10U: return ret(g_ShadowAuraAndQueue_00a80df8 + 0x18U, sizeof(g_ShadowAuraAndQueue_00a80df8) - 0x18U);
    case 0x00a80f78U: return ret(g_ShadowAuraAndQueue_00a80df8 + 0x180U, sizeof(g_ShadowAuraAndQueue_00a80df8) - 0x180U);
    case 0x00600808U: return ret(g_Unk00600808, sizeof(g_Unk00600808));
    case 0x00600a08U: return ret(&g_Unk00600a08, sizeof(g_Unk00600a08));
    case 0x00600aa0U: return ret(&g_Unk00600aa0, sizeof(g_Unk00600aa0));
    case 0x00600a90U: return ret(&g_Unk00600a90, sizeof(g_Unk00600a90));
    case 0x00600a94U: return ret(g_Unk00600a94, sizeof(g_Unk00600a94));
    case 0x00600aa4U: return ret(g_Unk00600aa4, sizeof(g_Unk00600aa4));
    case 0x00600b44U: return ret(g_Unk00600b44, sizeof(g_Unk00600b44));
    case 0x00600b78U: return ret(g_Unk00600b78, sizeof(g_Unk00600b78));
    case 0x00600c08U: return ret(&g_Unk00600c08, sizeof(g_Unk00600c08));
    case 0x00a85ea4U: return ret(&g_Unk00a85ea4, sizeof(g_Unk00a85ea4));
    case 0x00a85ea8U: return ret(&g_Unk00a85ea8, sizeof(g_Unk00a85ea8));
    case 0x00a89ec0U: return ret(&g_Unk00a89ec0, sizeof(g_Unk00a89ec0));
    case 0x00acb0acU: return ret(&g_Unk00acb0ac, sizeof(g_Unk00acb0ac));
    case 0x00acaea8U: return ret(g_MsgQueueWork, sizeof(g_MsgQueueWork));
    case 0x00ace1bcU: return ret(&g_Unk00ace1bc, sizeof(g_Unk00ace1bc));
    case 0x00acb0b8U: return ret(g_Unk00acb0b8, sizeof(g_Unk00acb0b8));
    case 0x00ace1c8U: return ret(g_Unk00ace1c8, sizeof(g_Unk00ace1c8));
    case 0x00acb1d4U: return ret(g_Unk00acb1b8 + 0x1cU, sizeof(g_Unk00acb1b8) - 0x1cU);
    case 0x0067332aU: return ret(&g_DoorHudHideFlag, sizeof(g_DoorHudHideFlag));
    case 0x0067fc7cU: return ret(&g_Unk0067fc7c, sizeof(g_Unk0067fc7c));
    case 0x0067fc7eU: return ret(&g_Unk0067fc7e, sizeof(g_Unk0067fc7e));
    case 0x0067fc80U: return ret(&g_Unk0067fc80, sizeof(g_Unk0067fc80));
    case 0x006775e8U: return ret(&g_Unk006775e8, sizeof(g_Unk006775e8));
    case 0x00677616U: return ret(&g_Unk00677616, sizeof(g_Unk00677616));
    case 0x0067761aU: return ret(&g_Unk0067761a, sizeof(g_Unk0067761a));
    case 0x0067761eU: return ret(&g_Unk0067761e, sizeof(g_Unk0067761e));
    case 0x00683444U: return ret(&g_Unk00683444, sizeof(g_Unk00683444));
    case 0x00683030U: return ret(&g_Unk00683030, sizeof(g_Unk00683030));
    case 0x00673410U: return ret(g_MinimapWorkBuf_00673410, sizeof(g_MinimapWorkBuf_00673410));
    case 0x00672730U: return ret(g_Unk00672730, sizeof(g_Unk00672730));
    case 0x006731f0U: return ret(&g_Unk006731f0, sizeof(g_Unk006731f0));
    case 0x0063211cU: return ret(g_Unk0063211c, sizeof(g_Unk0063211c));
    case 0x005a5f50U: return ret(&g_Unk005a5f50, sizeof(g_Unk005a5f50));
    case 0x006324f4U: return ret(&g_Unk006324f4, sizeof(g_Unk006324f4));
    case 0x00678988U: return ret(&g_Unk00678988, sizeof(g_Unk00678988));
    case 0x0067898cU: return ret(&g_Unk0067898c, sizeof(g_Unk0067898c));
    case 0x00678990U: return ret(&g_Unk00678990, sizeof(g_Unk00678990));
    case 0x00678994U: return ret(&g_Unk00678994, sizeof(g_Unk00678994));
    case 0x00acad68U: return ret(g_Unk00acad68, sizeof(g_Unk00acad68));
    case 0x005a5b00U: return ret(&g_Unk005a5b00, sizeof(g_Unk005a5b00));
    case 0x005d30c0U: return ret(&g_Unk005d30c0, sizeof(g_Unk005d30c0));
    case 0x005d30c4U: return ret(&g_Unk005d30c4, sizeof(g_Unk005d30c4));
    case 0x006324e8U: return ret(&g_Unk006324e8, sizeof(g_Unk006324e8));
    case 0x0066ff78U: return ret(g_Unk0066ff78, sizeof(g_Unk0066ff78));
    case 0x006700a8U: return ret(&g_Unk006700a8, sizeof(g_Unk006700a8));
    case 0x006731f8U: return ret(g_Unk006731f8, sizeof(g_Unk006731f8));
    case 0x00675d48U: return ret(g_Unk00675d48, sizeof(g_Unk00675d48));
    case 0x00675fc8U: return ret(g_Unk00675fc8, sizeof(g_Unk00675fc8));
    case 0x0067602cU: return ret(g_Unk0067602c, sizeof(g_Unk0067602c));
    case 0x00676090U: return ret(g_Unk00676090, sizeof(g_Unk00676090));
    case 0x00677350U: return ret(&g_Unk00677350, sizeof(g_Unk00677350));
    case 0x00677354U: return ret(&g_Unk00677354, sizeof(g_Unk00677354));
    case 0x006955f8U: return ret(g_Unk006955f8, sizeof(g_Unk006955f8));
    case 0x0079e0a8U: return ret(&g_Unk0079e0a8, sizeof(g_Unk0079e0a8));
    case 0x00af5f18U: return ret(&g_FxDistortTexBase_00af5f18, sizeof(g_FxDistortTexBase_00af5f18));
    case 0x00681080U: return ret(g_Unk00681080, sizeof(g_Unk00681080));
    case 0x0067f268U: return ret(g_Unk0067f268, sizeof(g_Unk0067f268));
    case 0x00935450U: return ret(g_Unk00935450, sizeof(g_Unk00935450));
    case 0x00937648U: return ret(g_Unk00937648, sizeof(g_Unk00937648));
    case 0x00a80dd8U: return ret(&g_Unk00a80dd8, sizeof(g_Unk00a80dd8));
    case 0x00a80dd4U: return ret(&g_Unk00a80dd4, sizeof(g_Unk00a80dd4));
    case 0x00a80ddcU: return ret(&g_Unk00a80ddc, sizeof(g_Unk00a80ddc));
    case 0x00a80dd0U: return ret(&g_Unk00a80dd0, sizeof(g_Unk00a80dd0));
    case 0x00a80dccU: return ret(&g_Unk00a80dcc, sizeof(g_Unk00a80dcc));
    case 0x00602518U: return ret(&g_Unk00602518, sizeof(g_Unk00602518));
    case 0x00acb1b8U: return ret(g_Unk00acb1b8, sizeof(g_Unk00acb1b8));
    case 0x00ace1b8U: return ret(&g_Unk00ace1b8, sizeof(g_Unk00ace1b8));
    case 0x00acb0b0U: return ret(&g_Unk00acb0b0, sizeof(g_Unk00acb0b0));
    case 0x00602498U: return ret(g_Unk00602498, sizeof(g_Unk00602498));
    case 0x00ace1c0U: return ret(&g_Unk00ace1c0, sizeof(g_Unk00ace1c0));
    case 0x0067333cU: return ret(g_Unk0067333c, sizeof(g_Unk0067333c));
    case 0x0095c1b4U: return ret(g_Unk0095c1b4, sizeof(g_Unk0095c1b4));
    case 0x0095c32cU: return ret(g_Unk0095c32c, sizeof(g_Unk0095c32c));
    case 0x0095c3b8U: return ret(&g_Unk0095c3b8, sizeof(g_Unk0095c3b8));
    case 0x00683454U: return ret(&g_Unk00683454, sizeof(g_Unk00683454));
    case 0x00ad9f18U: return ret(&g_Unk00ad9f18, sizeof(g_Unk00ad9f18));
    case 0x0079e118U: return ret(&g_Unk0079e118, sizeof(g_Unk0079e118));
    case 0x0079e0bcU: return ret(&g_Unk0079e0bc, sizeof(g_Unk0079e0bc));
    case 0x0079e0c8U: return ret(&g_Unk0079e0c8, sizeof(g_Unk0079e0c8));
    case 0x0079e0c0U: return ret(&g_Unk0079e0c0, sizeof(g_Unk0079e0c0));
    case 0x0079e0b8U: return ret(&g_Unk0079e0b8, sizeof(g_Unk0079e0b8));
    case 0x0079e0c4U: return ret(&g_Unk0079e0c4, sizeof(g_Unk0079e0c4));
    case 0x0079e0d0U: return ret(&g_Unk0079e0d0, sizeof(g_Unk0079e0d0));
    case 0x007b4160U: return ret(&g_Unk007b4160, sizeof(g_Unk007b4160));
    case 0x00683b78U: return ret(&g_SoundLastPackedSe_00683b78, sizeof(g_SoundLastPackedSe_00683b78));
    case 0x00acb02cU: return ret(g_Unk00acb02c, sizeof(g_Unk00acb02c));
    case 0x01c733acU: return ret(g_SoundBaseDir_01c733ac, sizeof(g_SoundBaseDir_01c733ac));
    case 0x00630bdcU: return ret(&g_MmTimerId_00630bdc, sizeof(g_MmTimerId_00630bdc));
    case 0x00630be0U: return ret(&g_MmTimerActive_00630be0, sizeof(g_MmTimerActive_00630be0));
    case 0x01b4e568U: return ret(g_SceneClearRgb_01b4e568, sizeof(g_SceneClearRgb_01b4e568));
    case 0x00a73e34U: return ret(g_FxBlurAnchor_00a73e34, sizeof(g_FxBlurAnchor_00a73e34));
    case 0x00a80dc8U: return ret(&g_FxBlurScale_00a80dc8, sizeof(g_FxBlurScale_00a80dc8));
    case 0x00675490U: return ret(&g_Unk00675490, sizeof(g_Unk00675490));
    case 0x0095c0e8U: return ret(&g_Unk0095c0e8, sizeof(g_Unk0095c0e8));
    case 0x0095c164U: return ret(&g_Unk0095c164, sizeof(g_Unk0095c164));
    case 0x0095c328U: return ret(g_Unk0095c328, sizeof(g_Unk0095c328));
    case 0x0095d13cU: return ret(&g_Unk0095d13c, sizeof(g_Unk0095d13c));
    case 0x00936eb8U: return ret(g_FxRing_00936eb8, sizeof(g_FxRing_00936eb8));
    case 0x00937ca8U: return ret(g_FxRig_00937ca8, sizeof(g_FxRig_00937ca8));
    case 0x005a5f4cU: return ret(&g_MovieCurClip_005a5f4c, sizeof(g_MovieCurClip_005a5f4c));
    case 0x00632118U: return ret(&g_MovieSeqClipIdx_00632118, sizeof(g_MovieSeqClipIdx_00632118));
    case 0x006324dcU: return ret(&g_MovieSeqRemMask_006324dc, sizeof(g_MovieSeqRemMask_006324dc));
    case 0x006324ecU: return ret(&g_Unk006324ec, sizeof(g_Unk006324ec));
    case 0x006324f8U: return ret(&g_MovieCaptionPtr_006324f8, sizeof(g_MovieCaptionPtr_006324f8));
    case 0x006775fcU: return ret(&g_Unk006775fc, sizeof(g_Unk006775fc));
    case 0x00934194U: return ret(&g_GpuSlotInitFlag_00934194, sizeof(g_GpuSlotInitFlag_00934194));
    case 0x00936eacU: return ret(&g_MuzzleLightPtr_00936eac, sizeof(g_MuzzleLightPtr_00936eac));
    case 0x0068242cU: return ret(&g_Unk0068242c, sizeof(g_Unk0068242c));
    case 0x00683af8U: return ret(&g_Unk00683af8, sizeof(g_Unk00683af8));
    case 0x00683afcU: return ret(&g_Unk00683afc, sizeof(g_Unk00683afc));
    case 0x00683afdU: return ret(&g_Unk00683afd, sizeof(g_Unk00683afd));
    case 0x00683afeU: return ret(&g_Unk00683afe, sizeof(g_Unk00683afe));
    case 0x00683affU: return ret(&g_Unk00683aff, sizeof(g_Unk00683aff));
    case 0x005d634cU: return ret(&g_Unk005d634c, sizeof(g_Unk005d634c));
    case 0x005d6350U: return ret(&g_Unk005d6350, sizeof(g_Unk005d6350));
    case 0x005d6354U: return ret(&g_Unk005d6354, sizeof(g_Unk005d6354));
    case 0x005d6358U: return ret(&g_Unk005d6358, sizeof(g_Unk005d6358));
    case 0x00a5d3c0U: return ret(&g_Unk00a5d3c0, sizeof(g_Unk00a5d3c0));
    case 0x00a5d3c4U: return ret(&g_Unk00a5d3c4, sizeof(g_Unk00a5d3c4));
    case 0x00a5d3c8U: return ret(&g_Unk00a5d3c8, sizeof(g_Unk00a5d3c8));
    case 0x00a5d3ccU: return ret(&g_Unk00a5d3cc, sizeof(g_Unk00a5d3cc));
    case 0x00a5d3d0U: return ret(&g_Unk00a5d3d0, sizeof(g_Unk00a5d3d0));
    case 0x00a5d3d4U: return ret(&g_Unk00a5d3d4, sizeof(g_Unk00a5d3d4));
    case 0x00a5d3bcU: return ret(&g_OffscreenPending_00a5d3bc, sizeof(g_OffscreenPending_00a5d3bc));
    case 0x00a5d188U: return ret(g_OffscreenTexDesc_00a5d188, sizeof(g_OffscreenTexDesc_00a5d188));
    case 0x01b77170U: return ret(g_D3DRtStackSurf_01b77170, sizeof(g_D3DRtStackSurf_01b77170));
    case 0x01b771b0U: return ret(g_D3DRtStackObj_01b771b0, sizeof(g_D3DRtStackObj_01b771b0));
    case 0x01b77490U: return ret(g_D3DRtStackDepth_01b77490, sizeof(g_D3DRtStackDepth_01b77490));
    case 0x01b774b0U: return ret(&g_D3DRtStackCount_01b774b0, sizeof(g_D3DRtStackCount_01b774b0));
    case 0x00b4db64U: return ret(&g_D3DAppInst_00b4db64, sizeof(g_D3DAppInst_00b4db64));
    case 0x00596e00U: return ret(g_Unk00596e00, sizeof(g_Unk00596e00));
    case 0x005b1d94U: return ret(g_InterSlotTable_005b1d94, sizeof(g_InterSlotTable_005b1d94));
    case 0x005d3db4U: return ret(&g_MuzzleTaskId_005d3db4, sizeof(g_MuzzleTaskId_005d3db4));
    case 0x005d5008U: return ret(g_Unk005d5008, sizeof(g_Unk005d5008));
    case 0x005d5400U: return ret(g_Unk005d5400, sizeof(g_Unk005d5400));
    case 0x005d609cU: return ret(g_Unk005d609c, sizeof(g_Unk005d609c));
    case 0x005d60d0U: return ret(g_Unk005d60d0, sizeof(g_Unk005d60d0));
    case 0x005d61a0U: return ret(g_Unk005d61a0, sizeof(g_Unk005d61a0));
    case 0x006011a8U: return ret(g_SinCosLut_006011a8, sizeof(g_SinCosLut_006011a8));
    case 0x00603210U: return ret(g_Unk00603210, sizeof(g_Unk00603210));
    case 0x006717e8U: return ret(g_MsgWinWork, sizeof(g_MsgWinWork));
    case 0x006717f8U: return ret(&g_MsgWinWork[4], sizeof(uint32_t));
    case 0x006754f8U: return ret(g_Unk006754f8, sizeof(g_Unk006754f8));
    case 0x00675584U: return ret(&g_Unk00675584, sizeof(g_Unk00675584));
    case 0x00677600U: return ret(&g_UiFadeCtxPtr_00677600, sizeof(g_UiFadeCtxPtr_00677600));
    case 0x006776ccU: return ret(&g_UiFadeInState_006776cc, sizeof(g_UiFadeInState_006776cc));
    case 0x006776d0U: return ret(&g_UiFadeOutState_006776d0, sizeof(g_UiFadeOutState_006776d0));
    case 0x00678a68U: return ret(&g_Unk00678a68, sizeof(g_Unk00678a68));
    case 0x00678a70U: return ret(&g_Unk00678a70, sizeof(g_Unk00678a70));
    case 0x00678a72U: return ret(&g_Unk00678a72, sizeof(g_Unk00678a72));
    case 0x00678b6cU: return ret(&g_Unk00678b6c, sizeof(g_Unk00678b6c));
    case 0x00678e10U: return ret(&g_Unk00678e10, sizeof(g_Unk00678e10));
    case 0x00679f98U: return ret(&g_Unk00679f98, sizeof(g_Unk00679f98));
    case 0x00679f9cU: return ret(&g_Unk00679f9c, sizeof(g_Unk00679f9c));
    case 0x0067fe40U: return ret(g_BossArmorDebris_0067fe40, sizeof(g_BossArmorDebris_0067fe40));
    case 0x006955a4U: return ret(&g_FxSceneLightsPtr_006955a4, sizeof(g_FxSceneLightsPtr_006955a4));
    case 0x006955a8U: return ret(g_FxSceneWorldMat_006955a8, sizeof(g_FxSceneWorldMat_006955a8));
    case 0x006955ecU: return ret(&g_FxSceneRenderFlags_006955ec, sizeof(g_FxSceneRenderFlags_006955ec));
    case 0x005d5660U: return ret(g_Unk005d5660, sizeof(g_Unk005d5660));
    case 0x005d6078U: return ret(g_Unk005d6078, sizeof(g_Unk005d6078));
    case 0x005d6084U: return ret(g_Unk005d6084, sizeof(g_Unk005d6084));
    case 0x0095d07cU: return ret(g_Unk0095d07c, sizeof(g_Unk0095d07c));
    case 0x00acaea0U: return ret(&g_Unk00acaea0, sizeof(g_Unk00acaea0));
    case 0x00acaea4U: return ret(&g_Unk00acaea4, sizeof(g_Unk00acaea4));
    case 0x00a5d160U: return ret(&g_Unk00a5d160, sizeof(g_Unk00a5d160));
    case 0x005cc7f8U: return ret(g_Unk005cc7f8, sizeof(g_Unk005cc7f8));
    case 0x005d6064U: return ret(g_Unk005d6064, sizeof(g_Unk005d6064));
    case 0x005d6364U: return ret(&g_D3DShadowMapCap_005d6364, sizeof(g_D3DShadowMapCap_005d6364));
    case 0x00630ba8U: return ret(&g_Unk00630ba8, sizeof(g_Unk00630ba8));
    case 0x00630bb0U: return ret(&g_Unk00630bb0, sizeof(g_Unk00630bb0));
    case 0x0095ad30U: return ret(g_Unk0095ad30, sizeof(g_Unk0095ad30));
    case 0x0095c0ecU: return ret(g_Unk0095c0ec, sizeof(g_Unk0095c0ec));
    case 0x0095c1f8U: return ret(g_Unk0095c1f8, sizeof(g_Unk0095c1f8));
    case 0x0095c3bcU: return ret(g_Unk0095c3bc, sizeof(g_Unk0095c3bc));
    case 0x0095c47cU: return ret(g_Unk0095c47c, sizeof(g_Unk0095c47c));
    case 0x00a5d3b0U: return ret(&g_Unk00a5d3b0, sizeof(g_Unk00a5d3b0));
    case 0x00a5d3d8U: return ret(&g_Unk00a5d3d8, sizeof(g_Unk00a5d3d8));
    case 0x00a5d3dcU: return ret(&g_Unk00a5d3dc, sizeof(g_Unk00a5d3dc));
    case 0x00a5d3e0U: return ret(&g_Unk00a5d3e0, sizeof(g_Unk00a5d3e0));
    case 0x00a5d3e4U: return ret(&g_Unk00a5d3e4, sizeof(g_Unk00a5d3e4));
    case 0x00b4db68U: return ret(g_Unk00b4db68, sizeof(g_Unk00b4db68));
    case 0x00b4db78U: return ret(g_D3DMatRest_00b4db78, sizeof(g_D3DMatRest_00b4db78));
    case 0x01b4e060U: return ret(&g_Unk01b4e060, sizeof(g_Unk01b4e060));
    case 0x01b87890U: return ret(g_D3DShader8890, sizeof(g_D3DShader8890));
    case 0x01b87898U: return ret(g_D3DShader8898, sizeof(g_D3DShader8898));
    case 0x01b878a0U: return ret(g_D3DShader88a0, sizeof(g_D3DShader88a0));
    case 0x01b878a8U: return ret(g_D3DShader88a8, sizeof(g_D3DShader88a8));
    case 0x01b878e8U: return ret(&g_D3DPSShadowMap, sizeof(g_D3DPSShadowMap));
    case 0x01b878ecU: return ret(&g_D3DPSShadowClear, sizeof(g_D3DPSShadowClear));
    case 0x006325f0U: return ret(g_Unk006325f0, sizeof(g_Unk006325f0));
    case 0x00632694U: return ret(&g_Unk00632694, sizeof(g_Unk00632694));
    case 0x00632698U: return ret(&g_Unk00632698, sizeof(g_Unk00632698));
    case 0x00671858U: return ret(&g_MsgBoxAlpha, sizeof(g_MsgBoxAlpha));
    case 0x00683bd4U: return ret(&g_Unk00683bd4, sizeof(g_Unk00683bd4));
    case 0x00683bd8U: return ret(&g_Unk00683bd8, sizeof(g_Unk00683bd8));
    case 0x00693be0U: return ret(g_Unk00693be0, sizeof(g_Unk00693be0));
    case 0x00693ce4U: return ret(&g_Unk00693ce4, sizeof(g_Unk00693ce4));
    case 0x00693cecU: return ret(&g_Unk00693cec, sizeof(g_Unk00693cec));
    case 0x00693cf0U: return ret(&g_Unk00693cf0, sizeof(g_Unk00693cf0));
    case 0x00a89ec8U: return ret(&g_Unk00a89ec8, sizeof(g_Unk00a89ec8));
    case 0x00a8ed1cU: return ret(g_Unk00a8ed1c, sizeof(g_Unk00a8ed1c));
    case 0x0095bec4U: return ret(g_Unk0095bec4, sizeof(g_Unk0095bec4));
    case 0x00b1dbb8U: return ret(g_CutsceneDoorTmp, sizeof(g_CutsceneDoorTmp));
    case 0x00ad641cU: return ret(&g_CombatAssistFlags, sizeof(g_CombatAssistFlags));
    case 0x00ac7d58U: return ret(g_Unk00ac7d58, sizeof(g_Unk00ac7d58));
    case 0x00693cf8U: return ret(g_Unk00693cf8, sizeof(g_Unk00693cf8));
    case 0x00693d3cU: return ret(g_Unk00693d3c, sizeof(g_Unk00693d3c));
    case 0x00694d7cU: return ret(&g_Unk00694d7c, sizeof(g_Unk00694d7c));
    case 0x00694d7eU: return ret(&g_Unk00694d7e, sizeof(g_Unk00694d7e));
    case 0x00694d80U: return ret(&g_Unk00694d80, sizeof(g_Unk00694d80));
    case 0x00ac8d58U: return ret(g_TempDistortFix_00ac8d58, sizeof(g_TempDistortFix_00ac8d58));
    case 0x005b2518U: return ret(&g_MinimapDoorColor_005b2518, sizeof(g_MinimapDoorColor_005b2518));
    case 0x005b2580U: return ret(g_MinimapDoorVerts_005b2580, sizeof(g_MinimapDoorVerts_005b2580));
    case 0x005b2600U: return ret(g_MinimapArrowVerts_005b2600, sizeof(g_MinimapArrowVerts_005b2600));
    case 0x005b596cU: return ret(&g_KeyConfigSelSlot_005b596c, sizeof(g_KeyConfigSelSlot_005b596c));
    case 0x005b7bc8U: return ret(g_UdConfBackup_005b7bc8, sizeof(g_UdConfBackup_005b7bc8));
    case 0x005b9ef8U: return ret(&g_FontDrawMode_005b9ef8, sizeof(g_FontDrawMode_005b9ef8));
    case 0x00672568U: return ret(g_Unk00672568, sizeof(g_Unk00672568));
    case 0x006726a8U: return ret(&g_Unk006726a8, sizeof(g_Unk006726a8));
    case 0x006726b0U: return ret(g_InterSlotHitRects_006726b0, sizeof(g_InterSlotHitRects_006726b0));
    case 0x006726d0U: return ret(&g_InterSlotHitCnt_006726d0, sizeof(g_InterSlotHitCnt_006726d0));
    case 0x006726d8U: return ret(g_Unk006726d8, sizeof(g_Unk006726d8));
    case 0x00672728U: return ret(&g_Unk00672728, sizeof(g_Unk00672728));
    case 0x00673130U: return ret(g_Unk00673130, sizeof(g_Unk00673130));
    case 0x006731f4U: return ret(&g_Unk006731f4, sizeof(g_Unk006731f4));
    case 0x00673234U: return ret(&g_Unk00673234, sizeof(g_Unk00673234));
    case 0x006736b0U: return ret(g_MinimapRmapBin_006736b0, sizeof(g_MinimapRmapBin_006736b0));
    case 0x00673f18U: return ret(&g_KeyConfigBtnSprite_00673f18, sizeof(g_KeyConfigBtnSprite_00673f18));
    case 0x00673fb8U: return ret(g_OptListHitRects_00673fb8, sizeof(g_OptListHitRects_00673fb8));
    case 0x00674058U: return ret(g_Unk00674058, sizeof(g_Unk00674058));
    case 0x00674140U: return ret(g_Unk00674140, sizeof(g_Unk00674140));
    case 0x00674328U: return ret(g_OptPageState_00674328, sizeof(g_OptPageState_00674328));
    case 0x00674338U: return ret(reinterpret_cast<uint8_t*>(g_OptPageState_00674328) + 0x10U, 4U);
    case 0x0067433cU: return ret(reinterpret_cast<uint8_t*>(g_OptPageState_00674328) + 0x14U, 2U);
    case 0x0067433eU: return ret(reinterpret_cast<uint8_t*>(g_OptPageState_00674328) + 0x16U, 2U);
    case 0x00674368U: return ret(g_SoundTestHitRects_00674368, sizeof(g_SoundTestHitRects_00674368));
    case 0x00674458U: return ret(g_OptionBgSprites_00674458, sizeof(g_OptionBgSprites_00674458));
    case 0x00674e18U: return ret(g_OptionFgSprites_00674e18, sizeof(g_OptionFgSprites_00674e18));
    case 0x00675464U: return ret(g_Unk00675464, sizeof(g_Unk00675464));
    case 0x00675488U: return ret(&g_Unk00675488, sizeof(g_Unk00675488));
    case 0x0067548cU: return ret(&g_Unk0067548c, sizeof(g_Unk0067548c));
    case 0x00675494U: return ret(&g_Unk00675494, sizeof(g_Unk00675494));
    case 0x006754acU: return ret(&g_KeyCfgSideFlag_006754ac, sizeof(g_KeyCfgSideFlag_006754ac));
    case 0x006754adU: return ret(&g_KeyCfgEditing_006754ad, sizeof(g_KeyCfgEditing_006754ad));
    case 0x006754afU: return ret(&g_KeyCfgPrevCustom_006754af, sizeof(g_KeyCfgPrevCustom_006754af));
    case 0x006754b0U: return ret(&g_KeyCfgConfirmPend_006754b0, sizeof(g_KeyCfgConfirmPend_006754b0));
    case 0x006754b4U: return ret(&g_KeyCfgCooldown_006754b4, sizeof(g_KeyCfgCooldown_006754b4));
    case 0x006754b8U: return ret(&g_KeyCfgPulseAngle_006754b8, sizeof(g_KeyCfgPulseAngle_006754b8));
    case 0x006754bcU: return ret(&g_TotalResArTex_006754bc, sizeof(g_TotalResArTex_006754bc));
    case 0x006754d8U: return ret(&g_Unk006754d8, sizeof(g_Unk006754d8));
    case 0x006754e0U: return ret(&g_Unk006754e0, sizeof(g_Unk006754e0));
    case 0x006754e4U: return ret(&g_OptListHitCnt_006754e4, sizeof(g_OptListHitCnt_006754e4));
    case 0x006754e8U: return ret(&g_SoundTestHitCnt_006754e8, sizeof(g_SoundTestHitCnt_006754e8));
    case 0x00675588U: return ret(g_ResultRowHiFlags_00675588, sizeof(g_ResultRowHiFlags_00675588));
    case 0x006755acU: return ret(g_ResultRowRankStr_006755ac, sizeof(g_ResultRowRankStr_006755ac));
    case 0x006757ecU: return ret(g_ResultRowTargetStr_006757ec, sizeof(g_ResultRowTargetStr_006757ec));
    case 0x00675a2cU: return ret(g_ResultRowActualStr_00675a2c, sizeof(g_ResultRowActualStr_00675a2c));
    case 0x00675bacU: return ret(g_ResultTotalRankStr_00675bac, sizeof(g_ResultTotalRankStr_00675bac));
    case 0x00675becU: return ret(g_ResultBonusMultStr_00675bec, sizeof(g_ResultBonusMultStr_00675bec));
    case 0x00675c2cU: return ret(g_ResultTotalExpStr_00675c2c, sizeof(g_ResultTotalExpStr_00675c2c));
    case 0x00675c6cU: return ret(&g_ResultBonusItem_00675c6c, sizeof(g_ResultBonusItem_00675c6c));
    case 0x006774b0U: return ret(&g_McStageIconSprite_006774b0, sizeof(g_McStageIconSprite_006774b0));
    case 0x00677518U: return ret(&g_ContinueBgSprite_00677518, sizeof(g_ContinueBgSprite_00677518));
    case 0x00677580U: return ret(&g_ContinueLightSprite_00677580, sizeof(g_ContinueLightSprite_00677580));
    case 0x00677618U: return ret(&g_McMenuCursor_00677618, sizeof(g_McMenuCursor_00677618));
    case 0x00677648U: return ret(&g_McSlotUiCtx_00677648, sizeof(g_McSlotUiCtx_00677648));
    case 0x00677658U: return ret(&g_McSlotCursor_00677658, sizeof(g_McSlotCursor_00677658));
    case 0x00677660U: return ret(&g_McSaveDelayTimer_00677660, sizeof(g_McSaveDelayTimer_00677660));
    case 0x0067897cU: return ret(&g_SceneWrapCam_0067897c, sizeof(g_SceneWrapCam_0067897c));
    case 0x00678980U: return ret(&g_SceneWrapNode0_00678980, sizeof(g_SceneWrapNode0_00678980));
    case 0x00678984U: return ret(&g_SceneWrapNode1_00678984, sizeof(g_SceneWrapNode1_00678984));
    case 0x00681364U: return ret(g_PlayerWorkVars + (0x00681364U - 0x00681320U), 4U);
    case 0x00683bc0U: return ret(&g_BgmBattleState, sizeof(g_BgmBattleState));
    case 0x00683bccU: return ret(&g_BgmTestTrackIdx_00683bcc, sizeof(g_BgmTestTrackIdx_00683bcc));
    case 0x00683bceU: return ret(&g_BgmTestFadeTimer_00683bce, sizeof(g_BgmTestFadeTimer_00683bce));
    case 0x00ad03eaU: return ret(&g_SaveClearNorm, sizeof(g_SaveClearNorm));
    case 0x00ad03ebU: return ret(&g_Slot3LoadedFlag, sizeof(g_Slot3LoadedFlag));
    case 0x006029d8U: return ret(&g_AlgAttackHitFlag, sizeof(g_AlgAttackHitFlag));
    case 0x00b1db40U: return ret(g_AlgHitTmp, sizeof(g_AlgHitTmp));
    case 0x00afd8e0U: return ret(&g_StageRunKills_00afd8e0, sizeof(g_StageRunKills_00afd8e0));
    case 0x00afd8e8U: return ret(&g_StageAssistDropCnt_00afd8e8, sizeof(g_StageAssistDropCnt_00afd8e8));
    case 0x0095c12cU: return ret(&g_FxE014HitGen_0095c12c, sizeof(g_FxE014HitGen_0095c12c));
    case 0x0095c15cU: return ret(&g_FxHitAuraGen_0095c15c, sizeof(g_FxHitAuraGen_0095c15c));
    case 0x00937f90U: return ret(g_FxCase2Ring_00937f90, sizeof(g_FxCase2Ring_00937f90));
    case 0x00935448U: return ret(&g_FxFrameClock64_00935448, sizeof(g_FxFrameClock64_00935448));
    case 0x009382f0U: return ret(&g_SoulCrestWaveSeq_009382f0, sizeof(g_SoulCrestWaveSeq_009382f0));
    case 0x00a8ed20U: return ret(&g_Unk00a8ed1c[1], sizeof(uint32_t));
    case 0x00936e98U: return ret(&g_LandDustGen_00936e98, sizeof(g_LandDustGen_00936e98));
    case 0x00937644U: return ret(&g_HitSparkSeq_00937644, sizeof(g_HitSparkSeq_00937644));
    case 0x01c733a0U: return ret(&g_IKSoundMgrObj_01c733a0, sizeof(g_IKSoundMgrObj_01c733a0));
    case 0x00600a10U: return ret(g_Unk00600a10, sizeof(g_Unk00600a10));
    case 0x00a81084U: return ret(g_Unk00a81084, sizeof(g_Unk00a81084));
    case 0x00a89ef4U: return ret(g_Unk00a89ef4, sizeof(g_Unk00a89ef4));
    case 0x00a8ed14U: return ret(&g_Unk00a8ed14, sizeof(g_Unk00a8ed14));
    case 0x00a85eb8U: return ret(&g_Unk00a85eb8, sizeof(g_Unk00a85eb8));
    case 0x00a85eb4U: return ret(&g_Unk00a85eb4, sizeof(g_Unk00a85eb4));
    case 0x01b4e17cU: return ret(&g_TexCacheCount, sizeof(g_TexCacheCount));
    case 0x01b4e068U: return ret(g_TexCacheRoot_01b4e068, sizeof(g_TexCacheRoot_01b4e068));
    case 0x01b4e06cU: return ret(&g_TexCacheHead, sizeof(g_TexCacheHead));
    case 0x01b87888U: return ret(g_D3DShader8888, sizeof(g_D3DShader8888));
    case 0x01b878b0U: return ret(g_D3DShader88b0, sizeof(g_D3DShader88b0));
    case 0x01b878ccU: return ret(&g_D3DPSBumpNoSpec, sizeof(g_D3DPSBumpNoSpec));
    case 0x01b878d4U: return ret(&g_D3DPSBumpPow16, sizeof(g_D3DPSBumpPow16));
    case 0x01b878e4U: return ret(&g_D3DPSEnvBump, sizeof(g_D3DPSEnvBump));
    case 0x00b4dd38U: return ret(g_TexBmpTmpBuf_00b4dd38, sizeof(g_TexBmpTmpBuf_00b4dd38));
    case 0x01b4de40U: return ret(g_TexBmpHdr_01b4de40, sizeof(g_TexBmpHdr_01b4de40));
    case 0x00b4dad8U: return ret(&g_D3DXSavedFpuCw_00b4dad8, 4U);
    case 0x00b4dae0U: return ret(&g_D3DXFpuCw2_00b4dae0, 4U);
    case 0x01c734f0U: return ret(&g_OleAut32Mod_01c734f0, 4U);
    case 0x0062ec28U: return ret(g_DShowPinName_0062ec28, sizeof(g_DShowPinName_0062ec28));
    case 0x01c73330U: return ret(g_SoundObj_01c73330, sizeof(g_SoundObj_01c73330));
    case 0x00b4dd24U: return ret(&g_D3DCapsFlag00b4dd24, sizeof(g_D3DCapsFlag00b4dd24));
    case 0x00b4dc00U: return ret(&g_D3DCapsFlag00b4dc00, sizeof(g_D3DCapsFlag00b4dc00));
    case 0x00b4dc04U: return ret(&g_D3DCapsFlag00b4dc04, sizeof(g_D3DCapsFlag00b4dc04));
    case 0x00b4dc28U: return ret(g_D3DCapsStruct_00b4dc28, sizeof(g_D3DCapsStruct_00b4dc28));
    case 0x00b4dbf8U: return ret(&g_D3DCapsMaxStages_00b4dbf8, sizeof(g_D3DCapsMaxStages_00b4dbf8));
    case 0x01b888f4U: return ret(&g_D3DVsCapOk_01b888f4, sizeof(g_D3DVsCapOk_01b888f4));
    case 0x0060431cU: return ret(&g_D3DXCpuOptMode_0060431c, sizeof(g_D3DXCpuOptMode_0060431c));
    case 0x006039a0U: return ret(g_D3DXMathTbl_006039a0, sizeof(g_D3DXMathTbl_006039a0));
    case 0x01b76efcU: return ret(g_D3DBumpRes_01b76efc, sizeof(g_D3DBumpRes_01b76efc));
    case 0x01c73318U: return ret(g_IKSoundCfg_01c73318, sizeof(g_IKSoundCfg_01c73318));
    case 0x01c73388U: return ret(g_IKSoundPool_01c73388, sizeof(g_IKSoundPool_01c73388));
    case 0x01c7339cU: return ret(&g_Unk01c7339c, sizeof(g_Unk01c7339c));
    case 0x01c733a4U: return ret(&g_IKSoundEvt0_01c733a4, sizeof(g_IKSoundEvt0_01c733a4));
    case 0x01c733a8U: return ret(&g_IKSoundEvt1_01c733a8, sizeof(g_IKSoundEvt1_01c733a8));
    case 0x00627c6cU: return ret(&g_IKSoundThread_00627c6c, sizeof(g_IKSoundThread_00627c6c));
    case 0x01c734b8U: return ret(&g_VorbisFlag_01c734b8, sizeof(g_VorbisFlag_01c734b8));
    case 0x0066ff88U: return ret(g_SoundInitCfg_0066ff88, sizeof(g_SoundInitCfg_0066ff88));
    case 0x0066ff90U: return ret(&g_SoundMaxChCap_0066ff90, sizeof(g_SoundMaxChCap_0066ff90));
    case 0x00670970U: return ret(&g_SoundEaxCaps_00670970, sizeof(g_SoundEaxCaps_00670970));
    case 0x00670972U: return ret(&g_Sound3DMode_00670972, sizeof(g_Sound3DMode_00670972));
    case 0x00630bb8U: return ret(&g_DesktopH_00630bb8, sizeof(g_DesktopH_00630bb8));
    case 0x00630bbcU: return ret(&g_DesktopW_00630bbc, sizeof(g_DesktopW_00630bbc));
    case 0x0066f7c8U: return ret(g_BgmTrackSlot1_0066f7c8, sizeof(g_BgmTrackSlot1_0066f7c8));
    case 0x006701b0U: return ret(g_BgmTrackSlot0_006701b0, sizeof(g_BgmTrackSlot0_006701b0));
    case 0x00673d80U: return ret(&g_TitleCursorPtr, sizeof(g_TitleCursorPtr));
    case 0x00675ce0U: return ret(g_Unk00675ce0, sizeof(g_Unk00675ce0));
    case 0x00675568U: return ret(&g_Unk00675568, sizeof(g_Unk00675568));
    case 0x00675556U: return ret(&g_GameOverInitFlag_00675556, sizeof(g_GameOverInitFlag_00675556));
    case 0x00675560U: return ret(&g_PauseMenuMode_00675560, sizeof(g_PauseMenuMode_00675560));
    case 0x00675564U: return ret(&g_PauseMenuDelay_00675564, sizeof(g_PauseMenuDelay_00675564));
    case 0x005b5970U: return ret(&g_UdConfDevType_005b5970, sizeof(g_UdConfDevType_005b5970));
    case 0x006741e0U: return ret(&g_KeyCfgPrevPreset_006741e0, sizeof(g_KeyCfgPrevPreset_006741e0));
    case 0x005b9ed8U: return ret(g_OptMenuHdrNormal_005b9ed8, sizeof(g_OptMenuHdrNormal_005b9ed8));
    case 0x005b9ee8U: return ret(g_OptMenuHdrAlt_005b9ee8, sizeof(g_OptMenuHdrAlt_005b9ee8));
    case 0x005b9efcU: return ret(g_OptPageTable_005b9efc, sizeof(g_OptPageTable_005b9efc));
    case 0x005b9f00U: return ret(&g_OptPageTable_005b9efc[1], sizeof(uint32_t));
    case 0x005b9e70U: return ret(&g_OptSaveDirty_005b9e70, sizeof(g_OptSaveDirty_005b9e70));
    case 0x00673f80U: return ret(g_CfgSnap_00673f80, sizeof(g_CfgSnap_00673f80));
    case 0x00673328U: return ret(g_HudWork00673328, sizeof(g_HudWork00673328));
    case 0x006733f8U: return ret(&g_HudDrawPlayerPtr_006733f8, sizeof(g_HudDrawPlayerPtr_006733f8));
    case 0x006733fcU: return ret(&g_HudDrawWorkPtr_006733fc, sizeof(g_HudDrawWorkPtr_006733fc));
    case 0x00673400U: return ret(&g_HudDrawActive_00673400, sizeof(g_HudDrawActive_00673400));
    case 0x00675540U: return ret(&g_StageLightTemplatePtr_00675540, sizeof(g_StageLightTemplatePtr_00675540));
    case 0x00afa7ccU: return ret(&g_CoopSlotFlag_00afa7cc, sizeof(g_CoopSlotFlag_00afa7cc));
    case 0x00a637d8U: return ret(g_Unk00a637d8, sizeof(g_Unk00a637d8));
    case 0x00ad0408U: return ret(&g_Unk00ad0408, sizeof(g_Unk00ad0408));
    case 0x00694d98U: return ret(g_GsPktBuf_00694d98, sizeof(g_GsPktBuf_00694d98));
    case 0x00694e98U: return ret(g_GsPktBuf_00694e98, sizeof(g_GsPktBuf_00694e98));
    case 0x00694fa0U: return ret(g_GsPktBuf_00694fa0, sizeof(g_GsPktBuf_00694fa0));
    case 0x006950a0U: return ret(g_GsPktBuf_006950a0, sizeof(g_GsPktBuf_006950a0));
    case 0x006953a0U: return ret(g_GsPktBuf_006953a0, sizeof(g_GsPktBuf_006953a0));
    case 0x00607dd0U: return ret(g_SceneProjCur, sizeof(g_SceneProjCur));
    case 0x01b4eeb8U: return ret(&g_SceneMatStackDepth, sizeof(g_SceneMatStackDepth));
    case 0x01b4eebcU: return ret(&g_SceneProjStackDepth, sizeof(g_SceneProjStackDepth));
    case 0x00673ae8U: return ret(g_BannerStageClear_00673ae8, sizeof(g_BannerStageClear_00673ae8));
    case 0x00673bf8U: return ret(&g_TutMsgKeyReady_00673bf8, sizeof(g_TutMsgKeyReady_00673bf8));
    case 0x00673bf9U: return ret(&g_TutMsgDrawPass_00673bf9, sizeof(g_TutMsgDrawPass_00673bf9));
    case 0x005ce8bcU: return ret(&g_BgmSavedVol_005ce8bc, sizeof(g_BgmSavedVol_005ce8bc));
    case 0x00a68b4cU: return ret(&g_LensFlareAngle_00a68b4c, sizeof(g_LensFlareAngle_00a68b4c));
    case 0x00683bc8U: return ret(&g_BgmBattleFlag, sizeof(g_BgmBattleFlag));
    case 0x00631000U: return ret(g_HudNumFmtBuf_00631000, sizeof(g_HudNumFmtBuf_00631000));
    case 0x00673ab0U: return ret(g_MinimapTileBasis_00673ab0, sizeof(g_MinimapTileBasis_00673ab0));
    case 0x0067fb68U: return ret(&g_ScreenFlashIntensity_0067fb68, sizeof(g_ScreenFlashIntensity_0067fb68));
    case 0x0067fc74U: return ret(&g_ScreenFlashPending_0067fc74, sizeof(g_ScreenFlashPending_0067fc74));
    case 0x005d309cU: return ret(&g_DepthFogW_005d309c, sizeof(g_DepthFogW_005d309c));
    case 0x005d30a0U: return ret(&g_DepthFogH_005d30a0, sizeof(g_DepthFogH_005d30a0));
    case 0x005d30e0U: return ret(&g_FxBlurTint_005d30e0, sizeof(g_FxBlurTint_005d30e0));
    case 0x00683bd0U: return ret(&g_DepthFogCurScale_00683bd0, sizeof(g_DepthFogCurScale_00683bd0));
    case 0x00683be0U: return ret(g_DepthFogPkt0_00683be0, sizeof(g_DepthFogPkt0_00683be0));
    case 0x0068bbe0U: return ret(g_DepthFogPkt1_0068bbe0, sizeof(g_DepthFogPkt1_0068bbe0));
    case 0x00693cf4U: return ret(&g_DepthFogHiRes_00693cf4, sizeof(g_DepthFogHiRes_00693cf4));
    case 0x00696e40U: return ret(g_CoronaOccBuf_00696e40, sizeof(g_CoronaOccBuf_00696e40));
    case 0x0069ce48U: return ret(g_FxColorOverlayPkt_0069ce48, sizeof(g_FxColorOverlayPkt_0069ce48));
    case 0x0069d260U: return ret(g_FxFadeRgba_0069d260, sizeof(g_FxFadeRgba_0069d260));
    case 0x0069d290U: return ret(g_FxVibEntries_0069d290, sizeof(g_FxVibEntries_0069d290));
    case 0x0079e0a0U: return ret(&g_Unk0079e0a0, sizeof(g_Unk0079e0a0));
    case 0x0069d250U: return ret(&g_Unk0069d250, sizeof(g_Unk0069d250));
    case 0x0069d89cU: return ret(&g_Unk0069d89c, sizeof(g_Unk0069d89c));
    case 0x0069d8a8U: return ret(&g_Unk0069d8a8, sizeof(g_Unk0069d8a8));
    case 0x0069d8acU: return ret(&g_Unk0069d8ac, sizeof(g_Unk0069d8ac));
    case 0x0069d8c0U: return ret(g_Unk0069d8c0, sizeof(g_Unk0069d8c0));
    case 0x006955f0U: return ret(&g_FxBlendAlpha_006955f0, sizeof(g_FxBlendAlpha_006955f0));
    case 0x006955f4U: return ret(&g_FxBlendCurAlpha_006955f4, sizeof(g_FxBlendCurAlpha_006955f4));
    case 0x0069d891U: return ret(&g_FxBlurMode6Flag_0069d891, sizeof(g_FxBlurMode6Flag_0069d891));
    case 0x005d6360U: return ret(&g_D3DSoftShadowCap_005d6360, sizeof(g_D3DSoftShadowCap_005d6360));
    case 0x00675548U: return ret(&g_CombatLastQpc_00675548, sizeof(g_CombatLastQpc_00675548));
    case 0x00675578U: return ret(&g_CombatQpf_00675578, sizeof(g_CombatQpf_00675578));
    case 0x00675580U: return ret(&g_CombatQpfInit_00675580, sizeof(g_CombatQpfInit_00675580));
    case 0x00630df0U: return ret(g_DebugPrintfBuf_00630df0, sizeof(g_DebugPrintfBuf_00630df0));
    case 0x0079e0acU: return ret(&g_PauseBlurFade_0079e0ac, sizeof(g_PauseBlurFade_0079e0ac));
    case 0x0079e0b0U: return ret(&g_PauseBlurActive_0079e0b0, sizeof(g_PauseBlurActive_0079e0b0));
    case 0x0079e0b4U: return ret(&g_PauseBlurSlotPtr_0079e0b4, sizeof(g_PauseBlurSlotPtr_0079e0b4));
    case 0x005d6240U: return ret(g_PauseBlurStages_005d6240, sizeof(g_PauseBlurStages_005d6240));
    case 0x0095d144U: return ret(g_PauseCaptureBuf_0095d144, sizeof(g_PauseCaptureBuf_0095d144));
    default: return ret(nullptr, 0U);
  }
}

extern "C" void emu_set_transient_src(uint32_t a, uint32_t b) {
  cl_globals::g_PadUiAxisCur = a;
  cl_globals::g_PadUiButtonCur = b;
}

extern "C" void emu_get_transient_dst(uint32_t* out2) {
  if (out2) {
    out2[0] = cl_globals::g_TransientCopyDst[0];
    out2[1] = cl_globals::g_TransientCopyDst[1];
  }
}

extern "C" void emu_set_sprite_tex(int32_t idx, uint64_t val) {
  if (idx >= 0 && idx < 6) {
    cl_globals::g_TitleSprites[idx].tex_handle = static_cast<uintptr_t>(val);
  }
}

extern "C" void* emu_get_sprite_tail(int32_t idx) {
  if (idx < 0 || idx >= 6) return nullptr;
  return &cl_globals::g_TitleSprites[idx].verts[0];
}

extern "C" uint64_t emu_get_sprite_tex(int32_t idx) {
  if (idx < 0 || idx >= 6) return 0ULL;
  return static_cast<uint64_t>(cl_globals::g_TitleSprites[idx].tex_handle);
}

extern "C" void* emu_get_gameover_sprite_tail(void) {
  return &cl_globals::g_GameOverSprite.verts[0];
}

extern "C" uint64_t emu_get_gameover_sprite_tex(void) {
  return static_cast<uint64_t>(cl_globals::g_GameOverSprite.tex_handle);
}

extern "C" uint64_t emu_get_font_tex(int32_t idx) {
  if (idx < 0 || idx >= 2) return 0ULL;
  return static_cast<uint64_t>(cl_globals::g_FontTexHandles[idx]);
}

extern "C" void emu_set_font_tex(int32_t idx, uint64_t val) {
  if (idx >= 0 && idx < 2) {
    cl_globals::g_FontTexHandles[idx] = static_cast<uintptr_t>(val);
  }
}

} // namespace cl_decomp
