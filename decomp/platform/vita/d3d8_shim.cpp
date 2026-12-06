#include "cl_draw_bounds.h"
#include "cl_port_guard.h"
#include "d3d8_shim.h"
#include "cl_globals.h"
#include "cl_platform.h"
#include "cl_trainer.h"
#include "cl_trainer_ui.h"
#include "renderer/d3d8_vita.h"
#include <malloc.h>
#include <psp2/ctrl.h>
#include <psp2/io/fcntl.h>
#include <psp2/kernel/clib.h>
#include <psp2/kernel/processmgr.h>
#include <psp2/kernel/sysmem.h>
#include <psp2/power.h>
#include <vitaGL.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <string>
#include <utility>
#include <vector>

namespace cl_decomp {

extern "C" void CL_CDECL CL_Cloth_GetDebugBounds(float out_bounds[6]);

namespace {

struct VitaD3DTexture8Shim {
  void** vtable;
  int32_t ref_count;
  cl_vita::CLTexture tex;
  std::vector<uint8_t> cpu_rgba;
  std::string debug_name;
};

constexpr uint32_t kDumpW = 960U;
constexpr uint32_t kDumpH = 544U;
bool g_dump_checked = false;
bool g_dump_enabled = false;
bool g_verify_3d_checked = false;
bool g_verify_3d_enabled = false;
std::vector<uint8_t> g_cpu_fb;
std::vector<float> g_cpu_zb;
struct CpuD3DLight8 {
  uint32_t type = 3U;
  float diffuse[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
  float ambient[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
  float position[3] = { 0.0f, 0.0f, 0.0f };
  float direction[3] = { 0.35f, -0.85f, -0.35f };
  bool valid = false;
};
CpuD3DLight8 g_cpu_lights[8]{};
bool g_cpu_light_en[8] = {};
bool g_any_light_set = false;
float g_cpu_ambient_rgb[3] = { 0.30f, 0.30f, 0.32f };
float g_cpu_mat_diffuse[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
float g_cpu_mat_ambient[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
float g_cpu_mat_emissive[3] = { 0.0f, 0.0f, 0.0f };
const VitaD3DTexture8Shim* g_cpu_tex0 = nullptr;
const VitaD3DTexture8Shim* g_cpu_tex1 = nullptr;
VitaD3D8FixedFuncState g_ff_state{};
bool g_cpu_lighting = true;
bool g_cpu_colorvertex = true;
bool g_cpu_zenable = true;
bool g_cpu_zwriteenable = true;
uint32_t g_cpu_cullmode = 2U;
bool g_cpu_alphatest = false;
uint32_t g_cpu_alpharef = 0U;
uint32_t g_cpu_colorop0 = 4U; // 4 = MODULATE, 5 = MODULATE2X
bool g_cpu_alpha_blend = true;
uint32_t g_cpu_src_blend = 5U;  // SRCALPHA
uint32_t g_cpu_dst_blend = 6U;  // INVSRCALPHA
alignas(16) float g_cpu_vs_c[96][4]{};
bool g_frame_has_notice = false;
bool g_frame_has_titlebg = false;
bool g_frame_has_pstbtn = false;
bool g_frame_has_titlights = false;
uint32_t g_notice_frames = 0;
uint32_t g_titlebg_frames = 0;
uint32_t g_titlemenu_frames = 0;
uint32_t g_present_frames = 0;
uint32_t g_draw_up_frames = 0;
bool g_dumped_notice = false;
bool g_dumped_title = false;
bool g_dumped_menu = false;
int32_t g_sim_start_frames = 0;
bool g_sim_start_sent = false;
bool g_auto_step1_checked = false;
bool g_auto_step1_enabled = false;
bool g_t4_19_checked = false;
bool g_t4_19_enabled = false;
bool g_t4_18_checked = false;
bool g_t4_18_enabled = false;
bool g_t4_31_checked = false;
bool g_t4_31_enabled = false;
bool g_hw3_opt_checked = false;
bool g_hw3_opt_enabled = false;
bool g_hw3_item_checked = false;
bool g_hw3_item_enabled = false;
uint32_t g_auto_frame_cnt = 0;
uint32_t g_auto_dip_cnt = 0;
uint32_t g_auto_st01_frames = 0;
bool g_auto_dumped_st01 = false;
bool g_auto_dumped_action = false;
bool g_auto_dumped_camera = false;
bool g_auto_dumped_enemies = false;
bool g_auto_dumped_legion = false;
bool g_auto_dumped_fx = false;
bool g_auto_dumped_hud = false;
bool g_auto_pause_sent = false;
uint32_t g_auto_pause_sent_f = 0U;
bool g_auto_dumped_pause = false;
bool g_auto_t4_13_done = false;
bool g_auto_t4_13_logged_a = false;
bool g_auto_t4_13_logged_b = false;
bool g_auto_t4_13_logged_hit = false;
bool g_auto_t4_13_logged_kill = false;
uint32_t g_auto_t4_13_start_f = 0U;
struct AutoEnemySnap { uint32_t h; float x, z; };
std::vector<AutoEnemySnap> g_auto_t4_13_snaps;
bool g_auto_dumped_movie_title = false;
bool g_auto_dumped_movie_prologue = false;
VitaD3DTexture8Shim* g_movie_tex_shim = nullptr;
uint32_t g_auto_wave_spawn_f = 0;
uint32_t g_auto_courtyard_f = 0;
uint32_t g_auto_ltrigger_sent_f = 0;
uint32_t g_auto_fx_slash_f = 0;
uint32_t g_auto_circle_sent_f = 0;
bool g_auto_circle_checked = false;
uint32_t g_auto_jump_sent_f = 0;
bool g_auto_jump_checked = false;
int32_t g_auto_start_pulse = 0;
int32_t g_auto_up_pulse = 0;
int32_t g_auto_down_pulse = 0;
int32_t g_auto_cross_pulse = 0;
int32_t g_auto_square_pulse = 0;
int32_t g_auto_circle_pulse = 0;
int32_t g_auto_ltrigger_pulse = 0;
uint8_t g_auto_stick_x = 0x80U;
uint8_t g_auto_stick_y = 0x80U;
uint8_t g_auto_stick_rx = 0x80U;

bool check_auto_step1_enabled() {
  if (!g_auto_step1_checked) {
    g_auto_step1_checked = true;
    SceUID fd = sceIoOpen("ux0:data/chaos_legion/cl_auto_step1.flag", SCE_O_RDONLY, 0);
    if (fd >= 0) {
      sceIoClose(fd);
      g_auto_step1_enabled = true;
      g_cpu_fb.assign(static_cast<size_t>(kDumpW) * kDumpH * 4U, 0);
      g_cpu_zb.assign(static_cast<size_t>(kDumpW) * kDumpH, 1.0f);
      sceClibPrintf("[CL-AUTO-STEP1] Automated Title -> NEW GAME -> ST01 test enabled\n");
    }
  }
  return g_auto_step1_enabled;
}

bool check_dump_enabled() {
  if (!g_dump_checked) {
    g_dump_checked = true;
    SceUID fd = sceIoOpen("ux0:data/chaos_legion/cl_debug_dump.flag", SCE_O_RDONLY, 0);
    if (fd >= 0) {
      sceIoClose(fd);
      g_dump_enabled = true;
      g_cpu_fb.assign(static_cast<size_t>(kDumpW) * kDumpH * 4U, 0);
      g_cpu_zb.assign(static_cast<size_t>(kDumpW) * kDumpH, 1.0f);
      sceClibPrintf("[CL-DUMP] CPU frame dump enabled (flag present)\n");
    }
  }
  return g_dump_enabled;
}

bool check_verify_3d_enabled() {
  if (!g_verify_3d_checked) {
    g_verify_3d_checked = true;
    SceUID fd = sceIoOpen("ux0:data/chaos_legion/cl_verify_3d.flag", SCE_O_RDONLY, 0);
    if (fd >= 0) {
      sceIoClose(fd);
      g_verify_3d_enabled = true;
      g_cpu_fb.assign(static_cast<size_t>(kDumpW) * kDumpH * 4U, 0);
      g_cpu_zb.assign(static_cast<size_t>(kDumpW) * kDumpH, 1.0f);
      sceClibPrintf("[CL-3D-VERIFY] Software 3D verification dump enabled (flag present)\n");
    }
  }
  return g_verify_3d_enabled;
}

bool check_t4_19_enabled() {
  if (!g_t4_19_checked) {
    g_t4_19_checked = true;
    SceUID fd = sceIoOpen("ux0:data/chaos_legion/cl_t4_19.flag", SCE_O_RDONLY, 0);
    if (fd >= 0) {
      sceIoClose(fd);
      g_t4_19_enabled = true;
      sceClibPrintf("[CL-T4-19-CAM] Wall-walk & orbit camera verification enabled\n");
    }
  }
  return g_t4_19_enabled;
}

bool check_t4_18_enabled() {
  if (!g_t4_18_checked) {
    g_t4_18_checked = true;
    SceUID fd = sceIoOpen("ux0:data/chaos_legion/cl_t4_18.flag", SCE_O_RDONLY, 0);
    if (fd >= 0) {
      sceIoClose(fd);
      g_t4_18_enabled = true;
      sceClibPrintf("[CL-T4-18] E009 floor-crawl & Sieg damage verification enabled\n");
    }
  }
  return g_t4_18_enabled;
}

bool check_t4_31_enabled() {
  if (!g_t4_31_checked) {
    g_t4_31_checked = true;
    SceUID fd = sceIoOpen("ux0:data/chaos_legion/cl_t4_31.flag", SCE_O_RDONLY, 0);
    if (fd >= 0) {
      sceIoClose(fd);
      g_t4_31_enabled = true;
      sceClibPrintf("[CL-T4-31] Bug #31 pure-Vulkan Jump + Slash + EXP verification enabled\n");
    }
  }
  return g_t4_31_enabled;
}

bool check_hw3_opt_enabled() {
  if (!g_hw3_opt_checked) {
    g_hw3_opt_checked = true;
    SceUID fd = sceIoOpen("ux0:data/chaos_legion/cl_hw3_opt.flag", SCE_O_RDONLY, 0);
    if (fd >= 0) {
      sceIoClose(fd);
      g_hw3_opt_enabled = true;
      sceClibPrintf("[CL-HW3-OPT] Automated Title -> OPTIONS -> GRAPHIC verification enabled\n");
    }
  }
  return g_hw3_opt_enabled;
}

bool check_hw3_item_enabled() {
  if (!g_hw3_item_checked) {
    g_hw3_item_checked = true;
    SceUID fd = sceIoOpen("ux0:data/chaos_legion/cl_hw3_item.flag", SCE_O_RDONLY, 0);
    if (fd >= 0) {
      sceIoClose(fd);
      g_hw3_item_enabled = true;
      sceClibPrintf("[CL-HW3-ITEM] Automated ST01 yellow-dot StageItem 3D view enabled\n");
    }
  }
  return g_hw3_item_enabled;
}

inline bool should_cpu_raster_frame() {
  if (check_t4_31_enabled() || check_hw3_opt_enabled()) {
    return false;
  }
  if (check_auto_step1_enabled() && check_t4_19_enabled()) {
    return g_auto_st01_frames == 25U || g_auto_st01_frames == 85U ||
           g_auto_st01_frames == 125U || g_auto_st01_frames == 225U;
  }
  return check_verify_3d_enabled() ||
         (check_auto_step1_enabled() && !g_auto_dumped_st01 && g_auto_st01_frames == 25U) ||
         (check_auto_step1_enabled() && !g_auto_dumped_action && g_auto_st01_frames == 72U) ||
         (check_auto_step1_enabled() && !g_auto_dumped_camera && g_auto_st01_frames == 95U) ||
         (check_auto_step1_enabled() && !g_auto_dumped_enemies &&
          g_auto_courtyard_f != 0U && g_auto_st01_frames >= g_auto_courtyard_f + 45U) ||
         (check_auto_step1_enabled() && !g_auto_dumped_legion &&
          g_auto_ltrigger_sent_f != 0U && g_auto_st01_frames >= g_auto_ltrigger_sent_f + 42U) ||
         (check_auto_step1_enabled() && !g_auto_dumped_fx &&
          g_auto_fx_slash_f != 0U && g_auto_st01_frames >= g_auto_fx_slash_f + 10U) ||
         (check_auto_step1_enabled() && !g_auto_dumped_hud &&
          g_auto_fx_slash_f != 0U && g_auto_st01_frames >= g_auto_fx_slash_f + 16U) ||
         (check_auto_step1_enabled() && !g_auto_dumped_pause &&
          g_auto_pause_sent && g_auto_st01_frames >= g_auto_pause_sent_f + 10U);
}

void cpu_fb_clear(uint8_t r, uint8_t g, uint8_t b, uint8_t a) {
  if ((!check_dump_enabled() && !check_verify_3d_enabled() && !check_auto_step1_enabled()) || g_cpu_fb.empty()) return;
  for (size_t i = 0; i < static_cast<size_t>(kDumpW) * kDumpH; ++i) {
    g_cpu_fb[i * 4 + 0] = r;
    g_cpu_fb[i * 4 + 1] = g;
    g_cpu_fb[i * 4 + 2] = b;
    g_cpu_fb[i * 4 + 3] = a;
  }
  if (g_cpu_zb.size() == static_cast<size_t>(kDumpW) * kDumpH) {
    for (size_t i = 0; i < static_cast<size_t>(kDumpW) * kDumpH; ++i) {
      g_cpu_zb[i] = 1.0f;
    }
  }
  g_frame_has_notice = false;
  g_frame_has_titlebg = false;
  g_frame_has_pstbtn = false;
  g_frame_has_titlights = false;
}

inline uint8_t clamp_u8(int v) {
  return (v < 0) ? 0U : (v > 255 ? 255U : static_cast<uint8_t>(v));
}

inline void apply_cpu_blend(size_t di, float sr_n, float sg_n, float sb_n, float al, bool write_opaque_a) {
  if (!g_cpu_alpha_blend || (g_cpu_src_blend == 2U && g_cpu_dst_blend == 1U)) {
    g_cpu_fb[di + 0] = clamp_u8(static_cast<int>(sr_n * 255.0f));
    g_cpu_fb[di + 1] = clamp_u8(static_cast<int>(sg_n * 255.0f));
    g_cpu_fb[di + 2] = clamp_u8(static_cast<int>(sb_n * 255.0f));
    g_cpu_fb[di + 3] = write_opaque_a ? 255U : clamp_u8(static_cast<int>(al * 255.0f));
    return;
  }
  const float dr = static_cast<float>(g_cpu_fb[di + 0]) / 255.0f;
  const float dg = static_cast<float>(g_cpu_fb[di + 1]) / 255.0f;
  const float db = static_cast<float>(g_cpu_fb[di + 2]) / 255.0f;
  const float da = static_cast<float>(g_cpu_fb[di + 3]) / 255.0f;
  auto blend_fac = [&](uint32_t fac, float out[3]) {
    switch (fac) {
      case 1: out[0] = out[1] = out[2] = 0.0f; break;
      case 2: out[0] = out[1] = out[2] = 1.0f; break;
      case 3: out[0] = sr_n; out[1] = sg_n; out[2] = sb_n; break;
      case 4: out[0] = 1.0f - sr_n; out[1] = 1.0f - sg_n; out[2] = 1.0f - sb_n; break;
      case 5: out[0] = out[1] = out[2] = al; break;
      case 6: out[0] = out[1] = out[2] = 1.0f - al; break;
      case 7: out[0] = out[1] = out[2] = da; break;
      case 8: out[0] = out[1] = out[2] = 1.0f - da; break;
      case 9: out[0] = dr; out[1] = dg; out[2] = db; break;
      default: out[0] = 1.0f - dr; out[1] = 1.0f - dg; out[2] = 1.0f - db; break;
    }
  };
  float sf[3], df[3];
  blend_fac(g_cpu_src_blend, sf);
  blend_fac(g_cpu_dst_blend, df);
  g_cpu_fb[di + 0] = clamp_u8(static_cast<int>((sr_n * sf[0] + dr * df[0]) * 255.0f));
  g_cpu_fb[di + 1] = clamp_u8(static_cast<int>((sg_n * sf[1] + dg * df[1]) * 255.0f));
  g_cpu_fb[di + 2] = clamp_u8(static_cast<int>((sb_n * sf[2] + db * df[2]) * 255.0f));
  g_cpu_fb[di + 3] = 255U;
}

void cpu_raster_tri(const cl_vita::CLVertex& a, const cl_vita::CLVertex& b, const cl_vita::CLVertex& c) {
  const float area = (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
  if (fabsf(area) < 1e-4f) return;
  const float inv_area = 1.0f / area;

  float fmin_x = a.x;
  if (b.x < fmin_x) fmin_x = b.x;
  if (c.x < fmin_x) fmin_x = c.x;
  float fmax_x = a.x;
  if (b.x > fmax_x) fmax_x = b.x;
  if (c.x > fmax_x) fmax_x = c.x;
  float fmin_y = a.y;
  if (b.y < fmin_y) fmin_y = b.y;
  if (c.y < fmin_y) fmin_y = c.y;
  float fmax_y = a.y;
  if (b.y > fmax_y) fmax_y = b.y;
  if (c.y > fmax_y) fmax_y = c.y;

  int min_x = static_cast<int>(floorf(fmin_x));
  int max_x = static_cast<int>(ceilf(fmax_x));
  int min_y = static_cast<int>(floorf(fmin_y));
  int max_y = static_cast<int>(ceilf(fmax_y));
  if (min_x < 0) min_x = 0;
  if (min_y < 0) min_y = 0;
  if (max_x >= static_cast<int>(kDumpW)) max_x = static_cast<int>(kDumpW) - 1;
  if (max_y >= static_cast<int>(kDumpH)) max_y = static_cast<int>(kDumpH) - 1;
  if (min_x > max_x || min_y > max_y) return;

  auto unpack_abgr = [](uint32_t abgr, float out[4]) {
    out[0] = static_cast<float>(abgr & 0xffU) / 255.0f;
    out[1] = static_cast<float>((abgr >> 8) & 0xffU) / 255.0f;
    out[2] = static_cast<float>((abgr >> 16) & 0xffU) / 255.0f;
    out[3] = static_cast<float>((abgr >> 24) & 0xffU) / 255.0f;
  };
  float ca[4], cb[4], cc[4];
  unpack_abgr(a.diffuse_abgr, ca);
  unpack_abgr(b.diffuse_abgr, cb);
  unpack_abgr(c.diffuse_abgr, cc);

  const VitaD3DTexture8Shim* tex = g_cpu_tex0;
  const bool has_tex = (tex && tex->tex.valid && !tex->cpu_rgba.empty());
  const uint32_t tw = has_tex ? tex->tex.width : 1U;
  const uint32_t th = has_tex ? tex->tex.height : 1U;

  for (int y = min_y; y <= max_y; ++y) {
    const float py = static_cast<float>(y) + 0.5f;
    for (int x = min_x; x <= max_x; ++x) {
      const float px = static_cast<float>(x) + 0.5f;
      const float w0 = ((b.x - px) * (c.y - py) - (b.y - py) * (c.x - px)) * inv_area;
      const float w1 = ((c.x - px) * (a.y - py) - (c.y - py) * (a.x - px)) * inv_area;
      const float w2 = 1.0f - w0 - w1;
      if (w0 < -1e-4f || w1 < -1e-4f || w2 < -1e-4f) continue;

      float sr = 1.0f, sg = 1.0f, sb = 1.0f, sa = 1.0f;
      if (has_tex) {
        float u = w0 * a.u + w1 * b.u + w2 * c.u;
        float v = w0 * a.v + w1 * b.v + w2 * c.v;
        if (u > 1.001f || u < -0.001f) u -= floorf(u);
        if (v > 1.001f || v < -0.001f) v -= floorf(v);
        if (u < 0.0f) u = 0.0f; else if (u > 1.0f) u = 1.0f;
        if (v < 0.0f) v = 0.0f; else if (v > 1.0f) v = 1.0f;
        uint32_t tx = static_cast<uint32_t>(u * static_cast<float>(tw - 1U));
        uint32_t ty = static_cast<uint32_t>(v * static_cast<float>(th - 1U));
        const size_t ti = (static_cast<size_t>(ty) * tw + tx) * 4U;
        sr = static_cast<float>(tex->cpu_rgba[ti + 0]) / 255.0f;
        sg = static_cast<float>(tex->cpu_rgba[ti + 1]) / 255.0f;
        sb = static_cast<float>(tex->cpu_rgba[ti + 2]) / 255.0f;
        sa = static_cast<float>(tex->cpu_rgba[ti + 3]) / 255.0f;
      }

      const float vr = w0 * ca[0] + w1 * cb[0] + w2 * cc[0];
      const float vg = w0 * ca[1] + w1 * cb[1] + w2 * cc[1];
      const float vb = w0 * ca[2] + w1 * cb[2] + w2 * cc[2];
      const float va = w0 * ca[3] + w1 * cb[3] + w2 * cc[3];
      const float al = sa * va;

      const size_t di = (static_cast<size_t>(y) * kDumpW + static_cast<size_t>(x)) * 4U;
      const float sr_n = sr * vr;
      const float sg_n = sg * vg;
      const float sb_n = sb * vb;
      apply_cpu_blend(di, sr_n, sg_n, sb_n, al, false);
    }
  }
}

void write_rgba_tga_file(const char* vita_path, const uint8_t* rgba, uint32_t w, uint32_t h, bool flip_y) {
  if (!rgba || w == 0U || h == 0U) return;
  uint8_t hdr[18]{};
  hdr[2] = 2; // uncompressed true-color
  hdr[12] = static_cast<uint8_t>(w & 0xffU);
  hdr[13] = static_cast<uint8_t>((w >> 8) & 0xffU);
  hdr[14] = static_cast<uint8_t>(h & 0xffU);
  hdr[15] = static_cast<uint8_t>((h >> 8) & 0xffU);
  hdr[16] = 32;
  hdr[17] = 0x28; // top-down + 8-bit alpha
  std::vector<uint8_t> bgra(static_cast<size_t>(w) * h * 4U);
  for (uint32_t y = 0; y < h; ++y) {
    const uint32_t sy = flip_y ? (h - 1U - y) : y;
    for (uint32_t x = 0; x < w; ++x) {
      const size_t src_i = (static_cast<size_t>(sy) * w + x) * 4U;
      const size_t dst_i = (static_cast<size_t>(y) * w + x) * 4U;
      bgra[dst_i + 0] = rgba[src_i + 2];
      bgra[dst_i + 1] = rgba[src_i + 1];
      bgra[dst_i + 2] = rgba[src_i + 0];
      bgra[dst_i + 3] = rgba[src_i + 3];
    }
  }
  SceUID fd = sceIoOpen(vita_path, SCE_O_WRONLY | SCE_O_CREAT | SCE_O_TRUNC, 0777);
  if (fd >= 0) {
    sceIoWrite(fd, hdr, sizeof(hdr));
    sceIoWrite(fd, bgra.data(), static_cast<SceSize>(bgra.size()));
    sceIoClose(fd);
    sceClibPrintf("[CL-DUMP] Wrote %s (%ux%u)\n", vita_path,
                  static_cast<unsigned>(w), static_cast<unsigned>(h));
  }
}

void write_tga_file(const char* vita_path) {
  if (g_cpu_fb.size() != static_cast<size_t>(kDumpW) * kDumpH * 4U) return;
  write_rgba_tga_file(vita_path, g_cpu_fb.data(), kDumpW, kDumpH, false);
}

void dump_vitagl_tga(const char* vita_path) {
  std::vector<uint8_t> rgba(static_cast<size_t>(kDumpW) * kDumpH * 4U, 0U);
  if (cl_vita::d3d8_readback_rgba(rgba.data(), static_cast<int>(kDumpW), static_cast<int>(kDumpH))) {
    write_rgba_tga_file(vita_path, rgba.data(), kDumpW, kDumpH, true);
  }
}

#ifdef CL_VITA3K_SOAK_TEST
struct SoakFbCaptureReq {
  bool pending = false;
  char tga_path[256]{};
  bool captured = false;
  float nonblack_pct = 0.0f;
  float mean_luma = 0.0f;
  uint8_t max_r = 0U;
  uint8_t max_g = 0U;
  uint8_t max_b = 0U;
  uint32_t frame_dip = 0U;
  uint32_t frame_up = 0U;
  uint32_t frame_tris = 0U;
};
SoakFbCaptureReq g_soak_fb_cap{};
#endif

struct VitaD3DVertexBuffer8Shim;
struct VitaD3DIndexBuffer8Shim;

struct StaticGpuCacheEntry {
  VitaD3DVertexBuffer8Shim* vb;
  VitaD3DIndexBuffer8Shim*  ib;
  uint32_t vb_gen;
  uint32_t ib_gen;
  uint32_t prim_type;
  uint32_t start_idx;
  uint32_t prim_cnt;
  uint32_t base_vtx;
  uint32_t stride;
  uint32_t fvf;
  uint32_t vs_handle;
  bool     has_diff;
  bool     is_skinned;
  uint32_t last_used_seq;
  cl_vita::CLStaticMeshGPU gpu;
};

struct VitaD3DVertexBuffer8Shim {
  void** vtable;
  uint32_t magic;
  int32_t ref_count;
  uint32_t fvf;
  uint32_t gen;
  std::vector<uint8_t> data;
  uint32_t last_seen_gen;
  uint32_t last_seen_ib_gen;
  VitaD3DIndexBuffer8Shim* last_seen_ib;
  uint32_t stable_draws;
  std::vector<StaticGpuCacheEntry> cached_draws;
};

struct VitaD3DIndexBuffer8Shim {
  void** vtable;
  uint32_t magic;
  int32_t ref_count;
  uint32_t gen;
  std::vector<uint8_t> data;
};

template <typename T>
struct ScratchBuf {
  T* ptr = nullptr;
  uint32_t cap = 0U;
  ~ScratchBuf() { free(ptr); }
  inline T* ensure(uint32_t count) {
    if (count > cap) {
      uint32_t new_cap = (cap == 0U) ? 256U : cap;
      while (new_cap < count) new_cap *= 2U;
      T* next = reinterpret_cast<T*>(realloc(ptr, static_cast<size_t>(new_cap) * sizeof(T)));
      if (!next) return nullptr;
      ptr = next;
      cap = new_cap;
    }
    return ptr;
  }
  inline void trim_if_above(uint32_t max_keep_cap) {
    if (cap > max_keep_cap) {
      free(ptr);
      ptr = nullptr;
      cap = 0U;
    }
  }
};

ScratchBuf<cl_vita::CLVertex> g_vbuf_scratch;
ScratchBuf<cl_vita::CLSkinnedVertex> g_skinvbuf_scratch;
ScratchBuf<uint16_t> g_ibuf_scratch;

std::vector<VitaD3DVertexBuffer8Shim*> g_vbs_with_cache;
uint32_t g_total_static_gpu_meshes = 0U;
uint32_t g_static_cache_use_seq = 0U;
uint32_t g_opt_vbo_hits = 0U;
uint32_t g_opt_vbo_uploads = 0U;
VitaD3D8TexStageCache g_tex_cache{};
uint32_t g_rs_cache_vals[256] = {};
bool g_rs_cache_valid[256] = {};
bool g_frame_cleared = false;
bool g_2d_const_active = false;
bool g_hw_light_dirty = true;
bool g_vs_c_synced_dirty = true;
float g_cached_vs_vp[16]{};
float g_last_hw_color_scale = -1.0f;
uint32_t g_2d_cached_w = 0U;
uint32_t g_2d_cached_h = 0U;

constexpr uint32_t kMax2DBatchVerts = 4095U; // 1365 triangles per batch
cl_vita::CLVertex g_2d_batch_verts[kMax2DBatchVerts]{};
uint32_t g_2d_batch_vcount = 0U;

// [PERF] Frame telemetry, per-phase timing, optional FPS HUD & optional perf log file
uint32_t g_perf_frame_dip = 0U;
uint32_t g_perf_frame_up = 0U;
uint32_t g_perf_frame_tris = 0U;
uint32_t g_perf_frame_verts = 0U;
uint64_t g_perf_begin_scene_us = 0ULL;
uint64_t g_perf_prev_swap_end_us = 0ULL;
uint64_t g_perf_frame_vwait_us = 0ULL;
uint64_t g_perf_frame_skin_us = 0ULL;
uint64_t g_perf_frame_draw_us = 0ULL;
bool g_perf_scene_begun = false;
bool g_perf_hud_checked = false;
bool g_perf_hud_enabled = false;
bool g_perf_log_checked = false;
bool g_perf_phase_checked = false;
bool g_perf_phase_enabled = false;
SceUID g_perf_log_fd = -1;
uint32_t g_perf_prev_combo = 0U;
float g_perf_hud_fps = 0.0f;
float g_perf_hud_avg_ms = 0.0f;

// Per-draw sceKernelGetProcessTimeWide() instrumentation is opt-in only via cl_perf_phase.flag
// so enabling the lightweight FPS HUD or timing-clean perf log never biases Cortex-A9 frame times.
inline bool perf_detail_timing_enabled() {
  return g_perf_phase_enabled;
}

inline void set_hw_color_scale(float scale) {
  if (g_last_hw_color_scale != scale) {
    g_last_hw_color_scale = scale;
    cl_vita::d3d8_set_color_scale(scale);
  }
}

void flush_2d_batch() {
  if (g_2d_batch_vcount == 0U) return;
  const uint32_t vc = g_2d_batch_vcount;
  if (CL_PORT_GUARD(vc > kMax2DBatchVerts || vc % 3U != 0U, "invalid 2D triangle batch size")) {
    g_2d_batch_vcount = 0U;
    return;
  }
  g_2d_batch_vcount = 0U;
  cl_vita::d3d8_draw_primitives_up(4U, g_2d_batch_verts, vc, true);
  ++g_perf_frame_up;
  g_perf_frame_tris += vc / 3U;
  g_perf_frame_verts += vc;
}

inline void load_2d_vert(cl_vita::CLVertex& dst, const uint8_t* s) {
  const float* fp = reinterpret_cast<const float*>(s);
  dst.x = fp[0];
  dst.y = fp[1];
  dst.z = fp[2];
  dst.nx = 0.0f;
  dst.ny = 1.0f;
  dst.nz = 0.0f;
  dst.diffuse_abgr = cl_decomp::vita_argb_to_abgr(*reinterpret_cast<const uint32_t*>(s + 0x10U));
  const float* uv = reinterpret_cast<const float*>(s + 0x18U);
  dst.u = uv[0];
  dst.v = uv[1];
  dst.u1 = uv[0];
  dst.v1 = uv[1];
}

void register_vb_cache(VitaD3DVertexBuffer8Shim* vb) {
  for (size_t i = 0; i < g_vbs_with_cache.size(); ++i) {
    if (g_vbs_with_cache[i] == vb) return;
  }
  g_vbs_with_cache.push_back(vb);
}

void unregister_vb_cache(VitaD3DVertexBuffer8Shim* vb) {
  for (size_t i = 0; i < g_vbs_with_cache.size(); ++i) {
    if (g_vbs_with_cache[i] == vb) {
      g_vbs_with_cache[i] = g_vbs_with_cache.back();
      g_vbs_with_cache.pop_back();
      return;
    }
  }
}

void invalidate_static_gpu_cache_for_vb(VitaD3DVertexBuffer8Shim* vb) {
  if (!vb || vb->cached_draws.empty()) return;
  for (size_t i = 0; i < vb->cached_draws.size(); ++i) {
    cl_vita::d3d8_destroy_static_mesh(&vb->cached_draws[i].gpu);
    if (g_total_static_gpu_meshes > 0U) --g_total_static_gpu_meshes;
  }
  vb->cached_draws.clear();
  unregister_vb_cache(vb);
}

void invalidate_static_gpu_cache_for_ib(const VitaD3DIndexBuffer8Shim* ib) {
  for (size_t vi = 0; vi < g_vbs_with_cache.size();) {
    VitaD3DVertexBuffer8Shim* vb = g_vbs_with_cache[vi];
    for (size_t i = 0; i < vb->cached_draws.size();) {
      if (vb->cached_draws[i].ib == ib) {
        cl_vita::d3d8_destroy_static_mesh(&vb->cached_draws[i].gpu);
        if (g_total_static_gpu_meshes > 0U) --g_total_static_gpu_meshes;
        vb->cached_draws[i] = vb->cached_draws.back();
        vb->cached_draws.pop_back();
      } else {
        ++i;
      }
    }
    if (vb->cached_draws.empty()) {
      g_vbs_with_cache[vi] = g_vbs_with_cache.back();
      g_vbs_with_cache.pop_back();
    } else {
      ++vi;
    }
  }
}

void clear_all_static_gpu_cache() {
  for (size_t vi = 0; vi < g_vbs_with_cache.size(); ++vi) {
    VitaD3DVertexBuffer8Shim* vb = g_vbs_with_cache[vi];
    for (size_t i = 0; i < vb->cached_draws.size(); ++i) {
      cl_vita::d3d8_destroy_static_mesh(&vb->cached_draws[i].gpu);
    }
    vb->cached_draws.clear();
  }
  g_vbs_with_cache.clear();
  g_total_static_gpu_meshes = 0U;
}

void evict_oldest_static_gpu_mesh() {
  VitaD3DVertexBuffer8Shim* best_vb = nullptr;
  size_t best_vi = 0U;
  size_t best_ci = 0U;
  uint32_t best_seq = UINT32_MAX;
  for (size_t vi = 0; vi < g_vbs_with_cache.size(); ++vi) {
    VitaD3DVertexBuffer8Shim* vb = g_vbs_with_cache[vi];
    for (size_t ci = 0; ci < vb->cached_draws.size(); ++ci) {
      if (vb->cached_draws[ci].last_used_seq <= best_seq) {
        best_seq = vb->cached_draws[ci].last_used_seq;
        best_vb = vb;
        best_vi = vi;
        best_ci = ci;
      }
    }
  }
  if (!best_vb) return;
  cl_vita::d3d8_destroy_static_mesh(&best_vb->cached_draws[best_ci].gpu);
  if (g_total_static_gpu_meshes > 0U) --g_total_static_gpu_meshes;
  best_vb->cached_draws[best_ci] = best_vb->cached_draws.back();
  best_vb->cached_draws.pop_back();
  if (best_vb->cached_draws.empty()) {
    g_vbs_with_cache[best_vi] = g_vbs_with_cache.back();
    g_vbs_with_cache.pop_back();
  }
}

inline void ensure_static_mesh_vram_budget() {
  constexpr uint32_t kMinFreeVramBytes = 8U * 1024U * 1024U;
  uint32_t evicted = 0U;
  while (g_total_static_gpu_meshes > 0U && evicted < 8U &&
         (g_total_static_gpu_meshes >= 1024U || vglMemFree(VGL_MEM_VRAM) < kMinFreeVramBytes)) {
    evict_oldest_static_gpu_mesh();
    ++evicted;
  }
}

struct VitaD3DDevice8Shim {
  void** vtable;
  int32_t ref_count;
  bool scene_active;
  uint32_t cur_fvf;
  VitaD3DVertexBuffer8Shim* cur_vb;
  uint32_t cur_stride;
  VitaD3DIndexBuffer8Shim* cur_ib;
  uint32_t cur_base_vtx;
  float mat_world[16];
  float mat_view[16];
  float mat_proj[16];
  float cpu_wvp[16];
  bool wvp_dirty;
};

struct VitaD3D8Shim {
  void** vtable;
  int32_t ref_count;
};

uint32_t CL_STDCALL tex_AddRef(void* self) {
  return static_cast<uint32_t>(++reinterpret_cast<VitaD3DTexture8Shim*>(self)->ref_count);
}
uint32_t CL_STDCALL tex_Release(void* self) {
  auto* t = reinterpret_cast<VitaD3DTexture8Shim*>(self);
  if (--t->ref_count <= 0) {
    flush_2d_batch();
    if (g_cpu_tex0 == t) g_cpu_tex0 = nullptr;
    if (g_cpu_tex1 == t) g_cpu_tex1 = nullptr;
    g_tex_cache.invalidate_released(t, &t->tex);
    cl_vita::d3d8_destroy_texture(&t->tex);
    delete t;
    return 0;
  }
  return static_cast<uint32_t>(t->ref_count);
}
int32_t CL_STDCALL tex_GetLevelDesc(void* self, uint32_t, void* desc_out) {
  auto* t = reinterpret_cast<VitaD3DTexture8Shim*>(self);
  if (desc_out) {
    uint32_t* d = reinterpret_cast<uint32_t*>(desc_out);
    memset(d, 0, 32);
    d[0] = 21; // D3DFMT_A8R8G8B8
    d[1] = 3;  // D3DRTYPE_TEXTURE
    d[6] = t->tex.width;
    d[7] = t->tex.height;
  }
  return 0;
}

uint16_t rd_u16(const uint8_t* p) {
  return static_cast<uint16_t>(p[0]) | (static_cast<uint16_t>(p[1]) << 8);
}
uint32_t rd_u32(const uint8_t* p) {
  return static_cast<uint32_t>(p[0]) | (static_cast<uint32_t>(p[1]) << 8) |
         (static_cast<uint32_t>(p[2]) << 16) | (static_cast<uint32_t>(p[3]) << 24);
}

bool decode_tga_or_tm2(const uint8_t* data, size_t sz, uint32_t& out_w, uint32_t& out_h, std::vector<uint8_t>& out_rgba) {
  if (!data || sz < 18) return false;
  if (sz >= 0x40 && memcmp(data, "TIM2", 4) == 0) {
    const uint8_t format = data[5];
    const size_t pic_off = (format == 0) ? 0x10U : 0x80U;
    if (sz < pic_off + 0x30U) return false;
    const uint32_t total_sz = rd_u32(data + pic_off + 0x00);
    const uint32_t clut_sz = rd_u32(data + pic_off + 0x04);
    const uint32_t img_sz = rd_u32(data + pic_off + 0x08);
    const uint16_t hdr_sz = rd_u16(data + pic_off + 0x0c);
    const uint8_t img_type = data[pic_off + 0x13];
    const uint16_t w = rd_u16(data + pic_off + 0x14);
    const uint16_t h = rd_u16(data + pic_off + 0x16);
    if (w == 0 || h == 0 || pic_off + total_sz > sz) return false;
    const size_t img_off = pic_off + hdr_sz;
    const size_t clut_off = img_off + img_sz;
    if (img_off + img_sz > sz) return false;
    out_w = w;
    out_h = h;
    out_rgba.resize(static_cast<size_t>(w) * h * 4);
    if (img_type == 3 && img_sz >= static_cast<size_t>(w) * h * 4) {
      memcpy(out_rgba.data(), data + img_off, static_cast<size_t>(w) * h * 4);
      return true;
    }
    if (img_type == 5 && clut_sz >= 256U * 4U && clut_off + clut_sz <= sz) {
      for (size_t i = 0; i < static_cast<size_t>(w) * h; ++i) {
        const size_t c = clut_off + static_cast<size_t>(data[img_off + i]) * 4U;
        out_rgba[i * 4 + 0] = data[c + 0];
        out_rgba[i * 4 + 1] = data[c + 1];
        out_rgba[i * 4 + 2] = data[c + 2];
        uint16_t a = static_cast<uint16_t>(data[c + 3]) * 2U;
        out_rgba[i * 4 + 3] = static_cast<uint8_t>(a > 255 ? 255 : a);
      }
      return true;
    }
    return false;
  }

  const uint8_t id_len = data[0];
  const uint8_t cmap_type = data[1];
  const uint8_t img_type = data[2];
  const uint16_t cmap_start = rd_u16(data + 3);
  const uint16_t cmap_len = rd_u16(data + 5);
  const uint8_t cmap_bpp = data[7];
  const uint16_t w = rd_u16(data + 12);
  const uint16_t h = rd_u16(data + 14);
  const uint8_t bpp = data[16];
  const uint8_t desc = data[17];
  if (w == 0 || h == 0) return false;
  size_t src = 18U + id_len;
  if (src >= sz) return false;
  const size_t px_cnt = static_cast<size_t>(w) * h;
  std::vector<uint8_t> tmp(px_cnt * 4U, 255);
  if (cmap_type == 1 && img_type == 1 && bpp == 8 && (cmap_bpp == 24 || cmap_bpp == 32)) {
    const size_t cb = cmap_bpp / 8U;
    const size_t csz = static_cast<size_t>(cmap_len) * cb;
    if (src + csz + px_cnt > sz) return false;
    const uint8_t* cmap = data + src;
    src += csz;
    for (size_t i = 0; i < px_cnt; ++i) {
      const uint8_t ri = data[src + i];
      const size_t ci = (ri >= cmap_start) ? static_cast<size_t>(ri - cmap_start) : 0U;
      if (ci < cmap_len) {
        const uint8_t* e = cmap + ci * cb;
        tmp[i * 4 + 0] = e[2];
        tmp[i * 4 + 1] = e[1];
        tmp[i * 4 + 2] = e[0];
        tmp[i * 4 + 3] = (cmap_bpp == 32) ? e[3] : 255;
      }
    }
  } else {
    if (cmap_type != 0 || (bpp != 24 && bpp != 32) || (img_type != 2 && img_type != 10)) {
      return false;
    }
    const size_t bypp = bpp / 8U;
    if (img_type == 2) {
      if (src + px_cnt * bypp > sz) return false;
      for (size_t i = 0; i < px_cnt; ++i) {
        tmp[i * 4 + 0] = data[src + 2];
        tmp[i * 4 + 1] = data[src + 1];
        tmp[i * 4 + 2] = data[src + 0];
        tmp[i * 4 + 3] = (bypp == 4) ? data[src + 3] : 255;
        src += bypp;
      }
    } else {
      size_t i = 0;
      while (i < px_cnt && src < sz) {
        const uint8_t hdr = data[src++];
        const size_t cnt = (hdr & 0x7fU) + 1U;
        if (hdr & 0x80U) {
          if (src + bypp > sz) return false;
          const uint8_t r = data[src + 2], g = data[src + 1], b = data[src + 0];
          const uint8_t a = (bypp == 4) ? data[src + 3] : 255;
          src += bypp;
          for (size_t k = 0; k < cnt && i < px_cnt; ++k, ++i) {
            tmp[i * 4 + 0] = r; tmp[i * 4 + 1] = g; tmp[i * 4 + 2] = b; tmp[i * 4 + 3] = a;
          }
        } else {
          for (size_t k = 0; k < cnt && i < px_cnt; ++k, ++i) {
            if (src + bypp > sz) return false;
            tmp[i * 4 + 0] = data[src + 2];
            tmp[i * 4 + 1] = data[src + 1];
            tmp[i * 4 + 2] = data[src + 0];
            tmp[i * 4 + 3] = (bypp == 4) ? data[src + 3] : 255;
            src += bypp;
          }
        }
      }
    }
  }
  out_w = w;
  out_h = h;
  out_rgba.resize(px_cnt * 4U);
  const bool top_down = (desc & 0x20U) != 0;
  for (uint32_t y = 0; y < h; ++y) {
    const uint32_t sy = top_down ? y : (h - 1U - y);
    memcpy(out_rgba.data() + static_cast<size_t>(y) * w * 4U,
           tmp.data() + static_cast<size_t>(sy) * w * 4U,
           static_cast<size_t>(w) * 4U);
  }
  return true;
}

uint32_t CL_STDCALL d3d_QueryInterface(void*, const void*, void** ppv) {
  if (ppv) *ppv = nullptr;
  return 0x80004002U; // E_NOINTERFACE
}
uint32_t CL_STDCALL d3d_AddRef(void* self) {
  return static_cast<uint32_t>(++reinterpret_cast<VitaD3D8Shim*>(self)->ref_count);
}
uint32_t CL_STDCALL d3d_Release(void* self) {
  auto* p = reinterpret_cast<VitaD3D8Shim*>(self);
  if (p->ref_count > 0) --p->ref_count;
  return static_cast<uint32_t>(p->ref_count);
}
int32_t CL_STDCALL d3d_GetAdapterDisplayMode(void*, uint32_t, void* mode_out) {
  if (mode_out) {
    uint32_t* m = reinterpret_cast<uint32_t*>(mode_out);
    m[0] = 960;
    m[1] = 544;
    m[2] = 60;
    m[3] = 0x16; // D3DFMT_X8R8G8B8
  }
  return 0;
}
int32_t CL_STDCALL d3d_CheckDeviceFormat(
    void*, uint32_t, uint32_t, uint32_t, uint32_t usage, uint32_t, uint32_t) {
  // Direct-to-backbuffer Vita shim does not implement D3D8 offscreen render targets
  // (D3DUSAGE_RENDERTARGET = 1) or depth-stencil textures (D3DUSAGE_DEPTHSTENCIL = 2).
  if ((usage & 3U) != 0U) {
    return static_cast<int32_t>(0x8876086aU); // D3DERR_NOTAVAILABLE
  }
  return 0;
}

uint32_t CL_STDCALL dev_AddRef(void* self) {
  return static_cast<uint32_t>(++reinterpret_cast<VitaD3DDevice8Shim*>(self)->ref_count);
}
uint32_t CL_STDCALL dev_Release(void* self) {
  auto* p = reinterpret_cast<VitaD3DDevice8Shim*>(self);
  if (p->ref_count > 0) --p->ref_count;
  return static_cast<uint32_t>(p->ref_count);
}
void draw_perf_hud_overlay(float fps, float avg_ms) {
  // 3x5 pixel bitmap glyphs for '0'..'9', '.', 'F', 'P', 'S', 'M', ' '
  auto glyph_bits = [](char ch) -> uint16_t {
    switch (ch) {
      case '0': return 0x7b6fU;
      case '1': return 0x2492U;
      case '2': return 0x73e7U;
      case '3': return 0x79e7U;
      case '4': return 0x49edU;
      case '5': return 0x79cfU;
      case '6': return 0x7bcfU;
      case '7': return 0x4927U;
      case '8': return 0x7befU;
      case '9': return 0x79efU;
      case '.': return 0x2000U;
      case 'F': return 0x13e7U;
      case 'P': return 0x13efU;
      case 'S': return 0x79cfU;
      case 'M': return 0x5bedU;
      default:  return 0x0000U;
    }
  };

  char txt[48]{};
  int fps10 = static_cast<int>(fps * 10.0f + 0.5f);
  int ms10 = static_cast<int>(avg_ms * 10.0f + 0.5f);
  if (fps10 < 0) fps10 = 0; else if (fps10 > 9999) fps10 = 9999;
  if (ms10 < 0) ms10 = 0; else if (ms10 > 99999) ms10 = 99999;
  snprintf(txt, sizeof(txt), "%d.%d FPS %d.%dMS", fps10 / 10, fps10 % 10, ms10 / 10, ms10 % 10);

  constexpr int kScale = 2;
  const int len = static_cast<int>(strlen(txt));
  const float box_w = static_cast<float>(len * 8 + 8);
  const float box_h = 16.0f;
  const float sw = static_cast<float>(cl_globals::g_ScreenW ? cl_globals::g_ScreenW : 960U);
  const float sh = static_cast<float>(cl_globals::g_ScreenH ? cl_globals::g_ScreenH : 544U);
  const float bx0 = sw - box_w - 6.0f;
  const float by0 = 6.0f;

  cl_vita::CLVertex* hv = g_vbuf_scratch.ensure(2048U);
  if (!hv) return;
  uint32_t vc = 0U;
  auto push_rect = [&](float x0, float y0, float x1, float y1, uint32_t abgr) {
    if (vc + 6U > 2048U) return;
    hv[vc + 0] = { x0, y0, 0.0f, 0.0f, 1.0f, 0.0f, abgr, 0.0f, 0.0f, 0.0f, 0.0f };
    hv[vc + 1] = { x1, y0, 0.0f, 0.0f, 1.0f, 0.0f, abgr, 0.0f, 0.0f, 0.0f, 0.0f };
    hv[vc + 2] = { x0, y1, 0.0f, 0.0f, 1.0f, 0.0f, abgr, 0.0f, 0.0f, 0.0f, 0.0f };
    hv[vc + 3] = { x1, y0, 0.0f, 0.0f, 1.0f, 0.0f, abgr, 0.0f, 0.0f, 0.0f, 0.0f };
    hv[vc + 4] = { x1, y1, 0.0f, 0.0f, 1.0f, 0.0f, abgr, 0.0f, 0.0f, 0.0f, 0.0f };
    hv[vc + 5] = { x0, y1, 0.0f, 0.0f, 1.0f, 0.0f, abgr, 0.0f, 0.0f, 0.0f, 0.0f };
    vc += 6U;
  };

  push_rect(bx0, by0, bx0 + box_w, by0 + box_h, 0xa0101010U);
  const uint32_t fg_col = (fps >= 55.0f) ? 0xff40ff60U : ((fps >= 30.0f) ? 0xff40e0ffU : 0xff4040ffU);
  float cx = bx0 + 4.0f;
  const float cy = by0 + 3.0f;
  for (int i = 0; i < len; ++i) {
    const uint16_t bits = glyph_bits(txt[i]);
    if (bits != 0U) {
      for (int r = 0; r < 5; ++r) {
        for (int c = 0; c < 3; ++c) {
          if (bits & (1U << (r * 3 + c))) {
            const float px = cx + static_cast<float>(c * kScale);
            const float py = cy + static_cast<float>(r * kScale);
            push_rect(px, py, px + static_cast<float>(kScale), py + static_cast<float>(kScale), fg_col);
          }
        }
      }
    }
    cx += 8.0f;
  }

  const float ortho[16] = {
      2.0f / sw, 0.0f,       0.0f, 0.0f,
      0.0f,     -2.0f / sh,  0.0f, 0.0f,
      0.0f,      0.0f,       1.0f, 0.0f,
     -1.0f,      1.0f,       0.0f, 1.0f,
  };
  const float c04[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
  const float c08[4] = { 0.0f, 1.0f, 0.0f, 0.0f };
  const float c09[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
  cl_vita::d3d8_set_vs_constant(4, c04, 1);
  cl_vita::d3d8_set_vs_constant(8, c08, 1);
  cl_vita::d3d8_set_vs_constant(9, c09, 1);
  cl_vita::d3d8_set_vs_constant(16, ortho, 4);
  cl_vita::d3d8_set_color_scale(1.0f);
  cl_vita::d3d8_set_lighting_env(nullptr, 0.0f, false, false);
  cl_vita::d3d8_set_material_sources(false, false, false);
  cl_vita::d3d8_set_s0_mode(g_ff_state.resolve_stage0_vs_mode());
  cl_vita::d3d8_set_texture(0U, nullptr);
  cl_vita::d3d8_set_render_state(cl_vita::CL_RS_ZENABLE, 0U);
  cl_vita::d3d8_set_render_state(cl_vita::CL_RS_ZWRITEENABLE, 0U);
  cl_vita::d3d8_set_render_state(cl_vita::CL_RS_ALPHATESTENABLE, 0U);
  cl_vita::d3d8_set_render_state(cl_vita::CL_RS_ALPHABLENDENABLE, 1U);
  cl_vita::d3d8_set_render_state(cl_vita::CL_RS_SRCBLEND, 5U);
  cl_vita::d3d8_set_render_state(cl_vita::CL_RS_DESTBLEND, 6U);
  cl_vita::d3d8_set_render_state(cl_vita::CL_RS_FOGENABLE, 0U);
  cl_vita::d3d8_set_render_state(cl_vita::CL_RS_CULLMODE, 1U);
  cl_vita::d3d8_draw_primitives_up(4U, hv, vc, true);
}
int32_t CL_STDCALL dev_Present(void*, const void*, const void*, void*, const void*) {
  flush_2d_batch();
  if (check_dump_enabled()) {
    ++g_present_frames;
    if (g_present_frames == 1U || (g_present_frames % 60U) == 0U) {
      sceClibPrintf("[CL-DUMP] frame=%u draws=%u notice=%d titlebg=%d pst=%d lights=%d\n",
                    static_cast<unsigned>(g_present_frames),
                    static_cast<unsigned>(g_draw_up_frames),
                    g_frame_has_notice ? 1 : 0, g_frame_has_titlebg ? 1 : 0,
                    g_frame_has_pstbtn ? 1 : 0, g_frame_has_titlights ? 1 : 0);
    }
    if (g_frame_has_notice) {
      ++g_notice_frames;
      if (!g_dumped_notice && g_notice_frames == 10U) {
        g_dumped_notice = true;
        write_tga_file("ux0:data/chaos_legion/decomp_1_notice.tga");
      }
    }
    if (g_frame_has_titlebg && g_frame_has_pstbtn) {
      ++g_titlebg_frames;
      if (!g_dumped_title && g_titlebg_frames >= 80U) {
        g_dumped_title = true;
        write_tga_file("ux0:data/chaos_legion/decomp_2_title_press_start.tga");
        if (!g_sim_start_sent) {
          g_sim_start_sent = true;
          g_sim_start_frames = 4;
          sceClibPrintf("[CL-DUMP] Pulsing simulated START button to open Title menu\n");
        }
      }
    }
    if (g_sim_start_sent && g_frame_has_titlebg && g_frame_has_titlights) {
      ++g_titlemenu_frames;
      if (!g_dumped_menu && g_titlemenu_frames >= 10U) {
        g_dumped_menu = true;
        write_tga_file("ux0:data/chaos_legion/decomp_3_title_menu.tga");
      }
    }
    g_draw_up_frames = 0U;
  }
  if (check_auto_step1_enabled()) {
    ++g_auto_frame_cnt;
    const uint32_t cam_ptr = cl_globals::g_ActiveCameraPtr;
    uint16_t t_a = 0xffffU, t_c = 0xffffU;
    int16_t t_18 = -1, t_1a = -1;
    if (cl_globals::g_CurrentTaskPtr != 0U) {
      const uint8_t* tp = reinterpret_cast<const uint8_t*>(cl_globals::g_CurrentTaskPtr);
      t_a = *reinterpret_cast<const uint16_t*>(tp + 0x0a);
      t_c = *reinterpret_cast<const uint16_t*>(tp + 0x0c);
      t_18 = *reinterpret_cast<const int16_t*>(tp + 0x18);
      t_1a = *reinterpret_cast<const int16_t*>(tp + 0x1a);
    }
    if ((g_auto_frame_cnt % 30U) == 0U || (cam_ptr != 0U && g_auto_st01_frames < 5U)) {
      sceClibPrintf("[CL-AUTO-STEP1] f=%u dip=%u cam=0x%x ta=%u tc=%u t18=%d t1a=%d cur=%d gm0=%u gm1=%u gm2=%u st01_f=%u\n",
                    static_cast<unsigned>(g_auto_frame_cnt),
                    static_cast<unsigned>(g_auto_dip_cnt),
                    static_cast<unsigned>(cam_ptr),
                    static_cast<unsigned>(t_a),
                    static_cast<unsigned>(t_c),
                    static_cast<int>(t_18),
                    static_cast<int>(t_1a),
                    static_cast<int>(cl_globals::g_TitleCursorIdx),
                    static_cast<unsigned>(cl_globals::g_GameModeWork[0] & 0xffffU),
                    static_cast<unsigned>((cl_globals::g_GameModeWork[0] >> 16) & 0xffffU),
                    static_cast<unsigned>(cl_globals::g_GameModeWork[1] & 0xffffU),
                    static_cast<unsigned>(g_auto_st01_frames));
    }
    if (cam_ptr == 0U) {
      if (check_hw3_opt_enabled()) {
        static bool s_opt_gfx_logged = false;
        static bool s_opt_entered = false;
        if (g_auto_frame_cnt == 220U || (g_auto_frame_cnt == 280U && cl_globals::g_TitleMenuDrawFlag == 0U && !s_opt_entered)) {
          g_auto_start_pulse = 2;
          sceClibPrintf("[CL-HW3-OPT] Pulsing START on Title (f=%u menu=%u)\n",
                        static_cast<unsigned>(g_auto_frame_cnt),
                        static_cast<unsigned>(cl_globals::g_TitleMenuDrawFlag));
        } else if (!s_opt_entered && cl_globals::g_TitleMenuDrawFlag != 0U && g_auto_frame_cnt >= 240U &&
                   (g_auto_frame_cnt % 12U) == 0U) {
          const int32_t opt_idx = (cl_globals::g_TitleMenuCount >= 2) ? (cl_globals::g_TitleMenuCount - 2) : 3;
          if (cl_globals::g_TitleCursorIdx < opt_idx) {
            g_auto_down_pulse = 2;
          } else if (cl_globals::g_TitleCursorIdx > opt_idx) {
            g_auto_up_pulse = 2;
          } else {
            s_opt_entered = true;
            g_auto_start_pulse = 2;
            sceClibPrintf("[CL-HW3-OPT] Entering OPTIONS (f=%u cur=%d cnt=%d)\n",
                          static_cast<unsigned>(g_auto_frame_cnt),
                          static_cast<int>(cl_globals::g_TitleCursorIdx),
                          static_cast<int>(cl_globals::g_TitleMenuCount));
          }
        } else if (s_opt_entered && cl_globals::g_OptScreenDone == 2U && (g_auto_frame_cnt % 12U) == 0U) {
          const uint16_t cur = static_cast<uint16_t>(cl_globals::g_OptCursor & 0xffffU);
          if (cur != 5U) {
            g_auto_up_pulse = 2;
          } else {
            g_auto_start_pulse = 2;
            sceClibPrintf("[CL-HW3-OPT] Entering GRAPHIC page (f=%u cur=%u)\n",
                          static_cast<unsigned>(g_auto_frame_cnt), static_cast<unsigned>(cur));
          }
        } else if (cl_globals::g_OptScreenDone == 4U && !s_opt_gfx_logged) {
          s_opt_gfx_logged = true;
          const uint8_t* cfg8 = reinterpret_cast<const uint8_t*>(cl_globals::g_GameConfig);
          sceClibPrintf("[CL-HW3-OPT-GRAPHIC] f=%u cfg(sh=%u fx=%u fb=%u cq=%u lm=%u) rt(cq=%u lm=%u fx=%u sh=%d fb=%d init=%u px=%u cap=%u alt=%u)\n",
                        static_cast<unsigned>(g_auto_frame_cnt),
                        static_cast<unsigned>(cfg8[0x23]), static_cast<unsigned>(cfg8[0x24]),
                        static_cast<unsigned>(cfg8[0x25]), static_cast<unsigned>(cfg8[0x26]),
                        static_cast<unsigned>(cfg8[0x28]),
                        static_cast<unsigned>(cl_globals::g_StageEnvAlphaMode),
                        static_cast<unsigned>(cl_globals::g_BumpOrDualTexMode),
                        static_cast<unsigned>(cl_globals::g_CameraNearClampMode),
                        static_cast<int>(cl_globals::g_D3DShadowMapCap_005d6364),
                        static_cast<int>(cl_globals::g_D3DSoftShadowCap_005d6360),
                        static_cast<unsigned>(cl_globals::g_D3DInitReady),
                        static_cast<unsigned>(cl_globals::g_D3DTexPixelMode),
                        static_cast<unsigned>(cl_globals::g_D3DShaderCapMode),
                        static_cast<unsigned>(cl_globals::g_SceneStageAltFlag));
        }
      } else {
      if (g_auto_frame_cnt == 220U) {
        g_auto_start_pulse = 2;
        sceClibPrintf("[CL-AUTO-STEP1] Pulsing START on Title (ta=%u tc=%u)\n",
                      static_cast<unsigned>(t_a), static_cast<unsigned>(t_c));
      } else if (cl_globals::g_TitleMenuDrawFlag != 0U &&
                 cl_globals::g_TitleCursorIdx > 0 && (g_auto_frame_cnt % 10U) == 0U) {
        g_auto_up_pulse = 2;
        sceClibPrintf("[CL-AUTO-STEP1] Pulsing UP to select NEW GAME (f=%u cur=%d)\n",
                      static_cast<unsigned>(g_auto_frame_cnt),
                      static_cast<int>(cl_globals::g_TitleCursorIdx));
      } else if (g_auto_frame_cnt >= 285U && ((g_auto_frame_cnt - 285U) % 35U) == 0U &&
                 !(cl_globals::g_TitleMenuDrawFlag != 0U && cl_globals::g_TitleCursorIdx > 0)) {
        const uint16_t gm0_cur = static_cast<uint16_t>(cl_globals::g_GameModeWork[0] & 0xffffU);
        const uint16_t gm2_cur = static_cast<uint16_t>(cl_globals::g_GameModeWork[1] & 0xffffU);
        const bool wait_prologue_cap =
            (!check_t4_31_enabled() && gm0_cur == 2U && gm2_cur == 0U && !g_auto_dumped_movie_prologue && g_auto_frame_cnt < 500U);
        if (!wait_prologue_cap) {
          g_auto_start_pulse = 2;
        }
        sceClibPrintf("[CL-AUTO-STEP1] Pulsing START/CONFIRM (f=%u ta=%u tc=%u t18=%d t1a=%d cur=%d)\n",
                      static_cast<unsigned>(g_auto_frame_cnt),
                      static_cast<unsigned>(t_a),
                      static_cast<unsigned>(t_c),
                      static_cast<int>(t_18),
                      static_cast<int>(t_1a),
                      static_cast<int>(cl_globals::g_TitleCursorIdx));
      }
      if (!check_t4_31_enabled()) {
        if (g_auto_frame_cnt == 160U) dump_vitagl_tga("ux0:data/chaos_legion/t4_1_title_gl.tga");
        if (g_auto_frame_cnt == 240U) dump_vitagl_tga("ux0:data/chaos_legion/t4_1_menu_gl.tga");
        if (g_auto_frame_cnt == 300U) dump_vitagl_tga("ux0:data/chaos_legion/t4_1_diff_gl.tga");
        if (g_auto_frame_cnt == 460U) dump_vitagl_tga("ux0:data/chaos_legion/t4_1_flash_a.tga");
        if (g_auto_frame_cnt == 568U) dump_vitagl_tga("ux0:data/chaos_legion/t4_1_flash_b.tga");
        if (g_auto_frame_cnt == 658U) dump_vitagl_tga("ux0:data/chaos_legion/t4_1_fade_gl.tga");
      }
      }
    } else if (check_t4_31_enabled()) {
      ++g_auto_st01_frames;
      const uint8_t* p0_dbg = reinterpret_cast<const uint8_t*>(cl_globals::g_Player0Buf);
      const uint8_t* menu_u8 = reinterpret_cast<const uint8_t*>(cl_globals::g_MenuSlotData);
      const uint8_t* mc_dbg = reinterpret_cast<const uint8_t*>(cl_globals::g_MissionConfigWork);
      float px = 0.0f, py = 0.0f, pz = 0.0f, cam_yaw = 0.0f;
      memcpy(&px, p0_dbg + 0x750U, 4U);
      memcpy(&py, p0_dbg + 0x754U, 4U);
      memcpy(&pz, p0_dbg + 0x758U, 4U);
      memcpy(&cam_yaw, menu_u8 + (0x00ad2e88U - 0x00ad2a38U), 4U);
      uint32_t exp_val = 0U, kills_all = 0U;
      memcpy(&exp_val, mc_dbg + 0x64U, 4U);
      memcpy(&kills_all, menu_u8 + (0x00ad6354U - 0x00ad2a38U), 4U);
      const uint8_t cs_lock = menu_u8[0x00ad6384U - 0x00ad2a38U];
      static bool s31_jump_logged = false;
      static bool s31_slash_logged = false;
      static bool s31_exp_logged = false;
      static bool s31_kill_logged = false;
      static size_t s31_wp = 0U;
      if (g_auto_st01_frames == 1U) {
        const uint8_t* cfg8 = reinterpret_cast<const uint8_t*>(cl_globals::g_GameConfig);
        sceClibPrintf("[CL-T4-31-INIT] cfg=(0x%08x,0x%08x) pos=(%.1f,%.1f,%.1f)\n",
                      static_cast<unsigned>(cl_globals::g_GameConfig[0]),
                      static_cast<unsigned>(cl_globals::g_GameConfig[1]), px, py, pz);
        sceClibPrintf("[CL-HW3-GFX] cfg(sh=%u fx=%u fb=%u cq=%u lm=%u) rt(cq=%u lm=%u fx=%u sh=%d fb=%d init=%u px=%u cap=%u alt=%u)\n",
                      static_cast<unsigned>(cfg8[0x23]), static_cast<unsigned>(cfg8[0x24]),
                      static_cast<unsigned>(cfg8[0x25]), static_cast<unsigned>(cfg8[0x26]),
                      static_cast<unsigned>(cfg8[0x28]),
                      static_cast<unsigned>(cl_globals::g_StageEnvAlphaMode),
                      static_cast<unsigned>(cl_globals::g_BumpOrDualTexMode),
                      static_cast<unsigned>(cl_globals::g_CameraNearClampMode),
                      static_cast<int>(cl_globals::g_D3DShadowMapCap_005d6364),
                      static_cast<int>(cl_globals::g_D3DSoftShadowCap_005d6360),
                      static_cast<unsigned>(cl_globals::g_D3DInitReady),
                      static_cast<unsigned>(cl_globals::g_D3DTexPixelMode),
                      static_cast<unsigned>(cl_globals::g_D3DShaderCapMode),
                      static_cast<unsigned>(cl_globals::g_SceneStageAltFlag));
      }
      g_auto_stick_x = 0x80U;
      g_auto_stick_y = 0x80U;
      g_auto_stick_rx = 0x80U;
      if (g_auto_st01_frames >= 25U && g_auto_st01_frames < 75U) {
        g_auto_stick_y = 0x10U; // forward
        if (g_auto_st01_frames == 36U) {
          g_auto_cross_pulse = 4;
        }
        if (!s31_jump_logged && p0_dbg[0x1df7] == 4U && p0_dbg[0x1df6] != 0U && py < -154.0f) {
          s31_jump_logged = true;
          sceClibPrintf("[CL-T4-31-JUMP] f=%u st=0x%x air=%u pos=(%.1f,%.1f,%.1f)\n",
                        static_cast<unsigned>(g_auto_st01_frames),
                        static_cast<unsigned>(p0_dbg[0x1df7]),
                        static_cast<unsigned>(p0_dbg[0x1df6]), px, py, pz);
        }
      } else if (g_auto_st01_frames >= 75U) {
        if (cs_lock != 0U) {
          // Wait for Wave 1 intro cutscene to finish without opening Pause menu
        } else {
          // Find nearest alive enemy (0x37 spider)
          float best_d2 = 1e9f, bx = 10.0f, bz = -310.0f;
          int16_t min_hp = 9999;
          uint32_t hh = 0U;
          memcpy(&hh, menu_u8 + (0x00ad6160U - 0x00ad2a38U), 4U);
          int guard = 0;
          while (hh != 0U && guard++ < 64) {
            const uint8_t* a = cl_ptr32_decode<uint8_t>(hh);
            if (!a) break;
            uint16_t sl = 0U; int16_t hp = 0;
            memcpy(&sl, a + 0x1ceU, 2U); memcpy(&hp, a + 0x1e0cU, 2U);
            if (a[0x20] == 1U && sl == 0x37U) {
              if (hp < min_hp) min_hp = hp;
              if (hp > 0) {
                float ax = 0.0f, ay = 0.0f, az = 0.0f;
                memcpy(&ax, a + 0x750U, 4U); memcpy(&ay, a + 0x754U, 4U); memcpy(&az, a + 0x758U, 4U);
                if (fabsf(ay - py) < 12.0f) {
                  const float dx = ax - px, dz = az - pz, d2 = dx * dx + dz * dz;
                  if (d2 < best_d2) { best_d2 = d2; bx = ax; bz = az; }
                }
              }
            }
            memcpy(&hh, a + 0x0cU, 4U);
          }
          static const float kWp31[][2] = {
            { -96.0f, -575.0f }, { -88.0f, -500.0f }, { -45.0f, -450.0f }, { 10.0f, -310.0f }
          };
          static const float kWpItem[][2] = {
            { -96.0f, -575.0f }, { -88.0f, -500.0f }, { -45.0f, -450.0f },
            { 0.0f, -295.0f }, { -55.0f, -312.0f }
          };
          const bool item_mode = check_hw3_item_enabled();
          float tx = bx, tz = bz;
          if (item_mode) {
            if (s31_wp < 5U) {
              tx = kWpItem[s31_wp][0];
              tz = kWpItem[s31_wp][1];
              const float wx = tx - px, wz = tz - pz;
              if (wx * wx + wz * wz < 22.0f * 22.0f) {
                ++s31_wp;
              }
            } else {
              tx = -96.0f; tz = -360.0f;
            }
          } else if (s31_wp < 4U) {
            tx = kWp31[s31_wp][0];
            tz = kWp31[s31_wp][1];
            const float wx = tx - px, wz = tz - pz;
            if (wx * wx + wz * wz < 32.0f * 32.0f) {
              ++s31_wp;
            }
          }
          if (item_mode) {
            const float dx_i = -96.0f - px, dz_i = -360.0f - pz;
            const float d_i = sqrtf(dx_i * dx_i + dz_i * dz_i);
            if (s31_wp < 5U) {
              const float want_yaw = atan2f(-(tx - px), -(tz - pz));
              const float theta = want_yaw - cam_yaw;
              g_auto_stick_x = static_cast<uint8_t>(clamp_u8(128 + static_cast<int>(112.0f * sinf(theta))));
              g_auto_stick_y = static_cast<uint8_t>(clamp_u8(128 - static_cast<int>(112.0f * cosf(theta))));
            } else {
              // Arrived at (-55, -312) facing (-96, -184, -360); align camera toward item
              const uint8_t* cam_dbg = reinterpret_cast<const uint8_t*>(cl_globals::g_CameraWorkBuf);
              float ex = px, ez = pz;
              if (cam_dbg) { memcpy(&ex, cam_dbg + 0x40U, 4U); memcpy(&ez, cam_dbg + 0x48U, 4U); }
              const float esx = px - ex, esz = pz - ez;
              const float es_len = sqrtf(esx * esx + esz * esz);
              const float dot = (es_len > 0.1f && d_i > 0.1f) ? ((esx * dx_i + esz * dz_i) / (es_len * d_i)) : 1.0f;
              g_auto_stick_rx = (dot < 0.94f) ? 0x00U : 0x80U;
              static uint32_t s_wp5_f = 0U;
              if (s_wp5_f == 0U) s_wp5_f = g_auto_st01_frames;
              if ((g_auto_st01_frames % 15U) == 0U) {
                sceClibPrintf("[CL-HW3-ITEM-CAM] f=%u d=%d dot=%d rx=%u\n",
                              static_cast<unsigned>(g_auto_st01_frames),
                              static_cast<int>(d_i), static_cast<int>(dot * 100.0f),
                              static_cast<unsigned>(g_auto_stick_rx));
              }
              static bool s_item_view_logged = false;
              if (!s_item_view_logged && (dot >= 0.85f || g_auto_st01_frames >= s_wp5_f + 90U)) {
                s_item_view_logged = true;
                sceClibPrintf("[CL-HW3-ITEM-VIEW] f=%u d=%d dot=%d\n",
                              static_cast<unsigned>(g_auto_st01_frames),
                              static_cast<int>(d_i), static_cast<int>(dot * 100.0f));
              }
            }
          } else if (s31_wp < 4U || (!s31_kill_logged && best_d2 > 225.0f)) {
            const float want_yaw = atan2f(-(tx - px), -(tz - pz));
            const float theta = want_yaw - cam_yaw;
            g_auto_stick_x = static_cast<uint8_t>(clamp_u8(128 + static_cast<int>(112.0f * sinf(theta))));
            g_auto_stick_y = static_cast<uint8_t>(clamp_u8(128 - static_cast<int>(112.0f * cosf(theta))));
          }
          if (!item_mode && !s31_kill_logged && s31_wp >= 4U && best_d2 < 900.0f && (g_auto_st01_frames % 12U) == 0U) {
            g_auto_square_pulse = 4;
          }
          static uint32_t s31_l1_sent_f = 0U;
          static bool s31_thanatos_logged = false;
          if (s31_kill_logged && !s31_thanatos_logged) {
            if (s31_l1_sent_f == 0U && p0_dbg[0x1df7] <= 5U && p0_dbg[0x1df6] == 0U) {
              s31_l1_sent_f = g_auto_st01_frames;
              g_auto_ltrigger_pulse = 4;
              sceClibPrintf("[CL-T4-31-L1] f=%u st=0x%x pos=(%.1f,%.1f,%.1f)\n",
                            static_cast<unsigned>(g_auto_st01_frames),
                            static_cast<unsigned>(p0_dbg[0x1df7]), px, py, pz);
            } else if (s31_l1_sent_f != 0U && g_auto_st01_frames >= s31_l1_sent_f + 45U) {
              s31_thanatos_logged = true;
              const uint8_t summoned = menu_u8[0x00ad2e91U - 0x00ad2a38U];
              const uint8_t leg_slot = menu_u8[0x00ad2e92U - 0x00ad2a38U];
              uint16_t act_cnt = 0U;
              memcpy(&act_cnt, menu_u8 + (0x00ad61b4U - 0x00ad2a38U), 2U);
              sceClibPrintf("[CL-T4-31-THANATOS] f=%u summoned=%u leg_slot=%u st=0x%x act_cnt=%u\n",
                            static_cast<unsigned>(g_auto_st01_frames),
                            static_cast<unsigned>(summoned),
                            static_cast<unsigned>(leg_slot),
                            static_cast<unsigned>(p0_dbg[0x1df7]),
                            static_cast<unsigned>(act_cnt));
            }
          }
          if (!s31_slash_logged && s31_wp >= 4U && p0_dbg[0x1df7] == 0x10U) {
            s31_slash_logged = true;
            sceClibPrintf("[CL-T4-31-SLASH] f=%u st=0x%x sub=0x%x pos=(%.1f,%.1f,%.1f) min_hp=%d exp=%u\n",
                          static_cast<unsigned>(g_auto_st01_frames),
                          static_cast<unsigned>(p0_dbg[0x1df7]),
                          static_cast<unsigned>(p0_dbg[0x1df9]), px, py, pz,
                          static_cast<int>(min_hp), static_cast<unsigned>(exp_val));
          }
          if (!s31_exp_logged && exp_val > 0U) {
            s31_exp_logged = true;
            sceClibPrintf("[CL-T4-31-EXP] f=%u exp=%u kills=%u min_hp=%d st=0x%x pos=(%.1f,%.1f,%.1f)\n",
                          static_cast<unsigned>(g_auto_st01_frames),
                          static_cast<unsigned>(exp_val), static_cast<unsigned>(kills_all),
                          static_cast<int>(min_hp), static_cast<unsigned>(p0_dbg[0x1df7]), px, py, pz);
          }
          if (!s31_kill_logged && (kills_all > 0U || exp_val >= 120U)) {
            s31_kill_logged = true;
            sceClibPrintf("[CL-T4-31-KILL] f=%u exp=%u kills=%u min_hp=%d st=0x%x pos=(%.1f,%.1f,%.1f)\n",
                          static_cast<unsigned>(g_auto_st01_frames),
                          static_cast<unsigned>(exp_val), static_cast<unsigned>(kills_all),
                          static_cast<int>(min_hp), static_cast<unsigned>(p0_dbg[0x1df7]), px, py, pz);
          }
          if ((g_auto_st01_frames % 30U) == 0U && s31_l1_sent_f != 0U) {
            uint32_t th = 0U;
            memcpy(&th, menu_u8 + (0x00ad6160U - 0x00ad2a38U), 4U);
            int tg = 0;
            while (th != 0U && tg++ < 64) {
              const uint8_t* a = cl_ptr32_decode<uint8_t>(th);
              if (!a) break;
              uint16_t sl = 0U;
              memcpy(&sl, a + 0x1ceU, 2U);
              if (sl == 0x29U) {
                float tx2 = 0.0f, ty2 = 0.0f, tz2 = 0.0f;
                memcpy(&tx2, a + 0x750U, 4U);
                memcpy(&ty2, a + 0x754U, 4U);
                memcpy(&tz2, a + 0x758U, 4U);
                const float ds = sqrtf((tx2 - px) * (tx2 - px) + (tz2 - pz) * (tz2 - pz));
                const float d0 = sqrtf(tx2 * tx2 + tz2 * tz2);
                sceClibPrintf("[CL-HW3-THANATOS] f=%u st=%u sub=%u pos=(%.1f,%.1f,%.1f) sieg=(%.1f,%.1f) d_sieg=%.1f d_orig=%.1f kills=%u exp=%u\n",
                              static_cast<unsigned>(g_auto_st01_frames),
                              static_cast<unsigned>(a[0x1df7]), static_cast<unsigned>(a[0x1df9]),
                              tx2, ty2, tz2, px, pz, ds, d0,
                              static_cast<unsigned>(kills_all), static_cast<unsigned>(exp_val));
                break;
              }
              memcpy(&th, a + 0x0cU, 4U);
            }
          }
          if ((g_auto_st01_frames % 30U) == 0U && s31_wp >= 3U) {
            uint32_t ih = 0U;
            memcpy(&ih, menu_u8 + (0x00ad6194U - 0x00ad2a38U), 4U);
            uint32_t icnt = 0U;
            int16_t fid = -1;
            uint16_t flife = 0U;
            float fx = 0.0f, fy = 0.0f, fz = 0.0f, fd = 0.0f, fyaw = 0.0f;
            uint32_t fnode = 0U;
            int ig = 0;
            while (ih != 0U && ig++ < 64) {
              const uint8_t* it = cl_ptr32_decode<uint8_t>(ih);
              if (!it) break;
              if (icnt == 0U) {
                memcpy(&fid, it + 0x8ecU, 2U);
                memcpy(&flife, it + 0x8e8U, 2U);
                memcpy(&fyaw, it + 0x34U, 4U);
                memcpy(&fx, it + 0x40U, 4U);
                memcpy(&fy, it + 0x44U, 4U);
                memcpy(&fz, it + 0x48U, 4U);
                memcpy(&fnode, it + 0x714U, 4U);
                fd = sqrtf((fx - px) * (fx - px) + (fz - pz) * (fz - pz));
              }
              ++icnt;
              memcpy(&ih, it + 0x0cU, 4U);
            }
            if (icnt > 0U) {
              sceClibPrintf("[CL-HW3-ITEMS] f=%u cnt=%u first(id=%d pos=(%.1f,%.1f,%.1f) yaw=%.2f node=0x%x life=%u d_sieg=%.1f)\n",
                            static_cast<unsigned>(g_auto_st01_frames), static_cast<unsigned>(icnt),
                            static_cast<int>(fid), fx, fy, fz, fyaw, static_cast<unsigned>(fnode),
                            static_cast<unsigned>(flife), fd);
            }
          }
          if ((g_auto_st01_frames % 60U) == 0U) {
            sceClibPrintf("[CL-T4-31-STAT] f=%u wp=%u cs=%u st=0x%x pos=(%.1f,%.1f,%.1f) d2=%.0f min_hp=%d exp=%u kills=%u\n",
                          static_cast<unsigned>(g_auto_st01_frames), static_cast<unsigned>(s31_wp),
                          static_cast<unsigned>(cs_lock), static_cast<unsigned>(p0_dbg[0x1df7]),
                          px, py, pz, best_d2, static_cast<int>(min_hp),
                          static_cast<unsigned>(exp_val), static_cast<unsigned>(kills_all));
          }
        }
      }
    } else {
      if (g_auto_st01_frames == 1U || g_auto_st01_frames == 25U) {
        const uint8_t* p0_u8 = reinterpret_cast<const uint8_t*>(cl_globals::g_Player0Buf);
        const uint8_t* cam_u8 = reinterpret_cast<const uint8_t*>(cl_globals::g_CameraWorkBuf);
        const float px = *reinterpret_cast<const float*>(p0_u8 + 0x750U);
        const float py = *reinterpret_cast<const float*>(p0_u8 + 0x754U);
        const float pz = *reinterpret_cast<const float*>(p0_u8 + 0x758U);
        const float pyaw = *reinterpret_cast<const float*>(p0_u8 + 0x744U);
        const float c64 = *reinterpret_cast<const float*>(cam_u8 + 0x64U);
        const float c74 = *reinterpret_cast<const float*>(cam_u8 + 0x74U);
        const float ad2e88 = *reinterpret_cast<const float*>(
            reinterpret_cast<const uint8_t*>(cl_globals::g_MenuSlotData) + (0x00ad2e88U - 0x00ad2a38U));
        const float ex = *reinterpret_cast<const float*>(cam_u8 + 0x40U);
        const float ey = *reinterpret_cast<const float*>(cam_u8 + 0x44U);
        const float ez = *reinterpret_cast<const float*>(cam_u8 + 0x48U);
        const float ax = *reinterpret_cast<const float*>(cam_u8 + 0x20U);
        const float ay = *reinterpret_cast<const float*>(cam_u8 + 0x24U);
        const float az = *reinterpret_cast<const float*>(cam_u8 + 0x28U);
        sceClibPrintf("[CL-T4-16-CAM] st01_f=%u p0=(%.1f,%.1f,%.1f) pyaw=%.4f c64=%.4f c74=%.4f ad2e88=%.4f eye=(%.1f,%.1f,%.1f) at=(%.1f,%.1f,%.1f) fwdXZ=(%.2f,%.2f)\n",
                      static_cast<unsigned>(g_auto_st01_frames),
                      px, py, pz, pyaw, c64, c74, ad2e88,
                      ex, ey, ez, ax, ay, az, ax - ex, az - ez);
      }
      if (g_auto_st01_frames == 25U) {
        dump_vitagl_tga("ux0:data/chaos_legion/t4_1_st01_gl.tga");
      }
      if (!g_auto_dumped_st01 && g_auto_st01_frames >= 25U && g_auto_dip_cnt > 0U) {
        g_auto_dumped_st01 = true;
        write_tga_file("ux0:data/chaos_legion/decomp_6_sieg_st01.tga");
        sceClibPrintf("[CL-AUTO-STEP1] Dumped CPU-verified ST01+Sieg frame (f=%u st01_f=%u dip=%u)\n",
                      static_cast<unsigned>(g_auto_frame_cnt),
                      static_cast<unsigned>(g_auto_st01_frames),
                      static_cast<unsigned>(g_auto_dip_cnt));
      }
      // Bug #19 Vita3K verify: walk Sieg flush against ST01 starting wall/corner and orbit camera into & along wall
      if (check_t4_19_enabled()) {
        if (g_auto_st01_frames >= 26U && g_auto_st01_frames < 86U) {
          g_auto_stick_x = 0x18U;
          g_auto_stick_y = 0x18U;
          g_auto_stick_rx = 0x80U;
        } else if (g_auto_st01_frames >= 86U && g_auto_st01_frames < 126U) {
          g_auto_stick_x = 0x80U;
          g_auto_stick_y = 0x80U;
          g_auto_stick_rx = 0x20U;
        } else if (g_auto_st01_frames >= 126U && g_auto_st01_frames <= 226U) {
          g_auto_stick_x = 0x80U;
          g_auto_stick_y = 0x80U;
          g_auto_stick_rx = 0xffU;
        } else {
          g_auto_stick_x = 0x80U;
          g_auto_stick_y = 0x80U;
          g_auto_stick_rx = 0x80U;
        }
        if ((g_auto_st01_frames == 85U || g_auto_st01_frames == 125U || g_auto_st01_frames == 225U) &&
            g_auto_dip_cnt > 0U) {
          const char* out_path = (g_auto_st01_frames == 85U)
              ? "ux0:data/chaos_legion/t4_19_wall.tga"
              : ((g_auto_st01_frames == 125U)
                     ? "ux0:data/chaos_legion/t4_19_orbit.tga"
                     : "ux0:data/chaos_legion/t4_19_closewall.tga");
          write_tga_file(out_path);
          const uint8_t* p0_dbg = reinterpret_cast<const uint8_t*>(cl_globals::g_Player0Buf);
          const uint8_t* cam_dbg = reinterpret_cast<const uint8_t*>(cl_globals::g_CameraWorkBuf);
          float px = 0.0f, py = 0.0f, pz = 0.0f;
          float ex = 0.0f, ey = 0.0f, ez = 0.0f, ax = 0.0f, ay = 0.0f, az = 0.0f, d12c = 0.0f, d130 = 0.0f;
          if (p0_dbg) {
            memcpy(&px, p0_dbg + 0x750U, 4U); memcpy(&py, p0_dbg + 0x754U, 4U); memcpy(&pz, p0_dbg + 0x758U, 4U);
          }
          if (cam_dbg) {
            memcpy(&ex, cam_dbg + 0x40U, 4U); memcpy(&ey, cam_dbg + 0x44U, 4U); memcpy(&ez, cam_dbg + 0x48U, 4U);
            memcpy(&ax, cam_dbg + 0x20U, 4U); memcpy(&ay, cam_dbg + 0x24U, 4U); memcpy(&az, cam_dbg + 0x28U, 4U);
            memcpy(&d12c, cam_dbg + 0x12cU, 4U); memcpy(&d130, cam_dbg + 0x130U, 4U);
          }
          sceClibPrintf("[CL-T4-19-CAM] st01_f=%u p0=(%.1f,%.1f,%.1f) eye=(%.1f,%.1f,%.1f) at=(%.1f,%.1f,%.1f) d12c=%.2f d130=%.2f dip=%u\n",
                        static_cast<unsigned>(g_auto_st01_frames), px, py, pz, ex, ey, ez, ax, ay, az, d12c, d130,
                        static_cast<unsigned>(g_auto_dip_cnt));
        }
      } else {
      // Pre-Thanatos clean jump test (st01_f 30..85): takeoff / peak / land
      if (g_auto_dumped_st01 && !g_auto_dumped_action) {
        if (g_auto_st01_frames == 30U) {
          g_auto_stick_y = 0xf0U;
        } else if (g_auto_st01_frames == 36U) {
          g_auto_cross_pulse = 4;
        }
        if (g_auto_st01_frames == 44U || g_auto_st01_frames == 56U || g_auto_st01_frames == 75U) {
          float cb[6]{};
          CL_Cloth_GetDebugBounds(cb);
          const uint8_t* p0_dbg = reinterpret_cast<const uint8_t*>(cl_globals::g_Player0Buf);
          float px = 0.0f, py = 0.0f, pz = 0.0f;
          memcpy(&px, p0_dbg + 0x750U, 4U); memcpy(&py, p0_dbg + 0x754U, 4U); memcpy(&pz, p0_dbg + 0x758U, 4U);
          const char* tag = (g_auto_st01_frames == 44U) ? "TAKEOFF" : (g_auto_st01_frames == 56U ? "PEAK" : "LAND");
          sceClibPrintf("[CL-T4-PREJUMP-%s] f=%u st=0x%x air=%u p0=(%.1f,%.1f,%.1f) cloth_dx=%.1f cloth_dy=%.1f cloth_dz=%.1f y=[%.1f..%.1f]\n",
                        tag, static_cast<unsigned>(g_auto_st01_frames),
                        static_cast<unsigned>(p0_dbg[0x1df7]), static_cast<unsigned>(p0_dbg[0x1df6]),
                        px, py, pz, cb[1] - cb[0], cb[3] - cb[2], cb[5] - cb[4], cb[2], cb[3]);
        }
      }
      g_auto_stick_y = (g_auto_st01_frames >= 90U && g_auto_st01_frames < 124U) ? 0xf0U :
                       ((g_auto_st01_frames >= 30U && g_auto_st01_frames < 75U) ? 0xf0U : 0x80U);
      if (g_auto_st01_frames == 128U) {
        g_auto_square_pulse = 4;
      }
      if (!g_auto_dumped_action && g_auto_st01_frames >= 134U && g_auto_dip_cnt > 0U) {
        g_auto_dumped_action = true;
        write_tga_file("ux0:data/chaos_legion/decomp_6_sieg_action.tga");
        const uint8_t* p0_dbg = reinterpret_cast<const uint8_t*>(cl_globals::g_Player0Buf);
        float px = 0.0f, py = 0.0f, pz = 0.0f;
        memcpy(&px, p0_dbg + 0x750U, 4U);
        memcpy(&py, p0_dbg + 0x754U, 4U);
        memcpy(&pz, p0_dbg + 0x758U, 4U);
        sceClibPrintf("[CL-AUTO-STEP2B] Dumped Sieg action frame (st01_f=%u st=0x%x sub=0x%x air=%u pos=(%.1f,%.1f,%.1f))\n",
                      static_cast<unsigned>(g_auto_st01_frames),
                      static_cast<unsigned>(p0_dbg[0x1df7]),
                      static_cast<unsigned>(p0_dbg[0x1df9]),
                      static_cast<unsigned>(p0_dbg[0x1df6]), px, py, pz);
      }
      g_auto_stick_rx = (g_auto_st01_frames >= 138U && g_auto_st01_frames < 156U) ? 0x20U : 0x80U;
      if (!g_auto_dumped_camera && g_auto_st01_frames >= 158U && g_auto_dip_cnt > 0U) {
        g_auto_dumped_camera = true;
        write_tga_file("ux0:data/chaos_legion/decomp_6_camera.tga");
        const uint8_t* cam_dbg = reinterpret_cast<const uint8_t*>(cl_globals::g_CameraWorkBuf);
        float ex = 0.0f, ey = 0.0f, ez = 0.0f, ay = 0.0f, cyaw = 0.0f;
        if (cam_dbg) {
          memcpy(&ex, cam_dbg + 0x40U, 4U);
          memcpy(&ey, cam_dbg + 0x44U, 4U);
          memcpy(&ez, cam_dbg + 0x48U, 4U);
          memcpy(&ay, cam_dbg + 0x24U, 4U);
          memcpy(&cyaw, cam_dbg + 0x120U, 4U);
        }
        const uint8_t* p0_dbg = reinterpret_cast<const uint8_t*>(cl_globals::g_Player0Buf);
        float px = 0.0f, py = 0.0f, pz = 0.0f;
        memcpy(&px, p0_dbg + 0x750U, 4U);
        memcpy(&py, p0_dbg + 0x754U, 4U);
        memcpy(&pz, p0_dbg + 0x758U, 4U);
        sceClibPrintf("[CL-AUTO-STEP3] f=%u p0=(%.1f,%.1f,%.1f) eye=(%.1f,%.1f,%.1f) ay=%.1f yaw=%.3f\n",
                      static_cast<unsigned>(g_auto_st01_frames), px, py, pz, ex, ey, ez, ay, cyaw);
      }
      // Step 4: Steer Sieg down ST01 center ramp (x=-96, z=-728 -> reg9 -> courtyard z=-445) toward Wave 1 enemies
      if (g_auto_dumped_camera && !g_auto_dumped_enemies) {
        const uint8_t* p0_dbg = reinterpret_cast<const uint8_t*>(cl_globals::g_Player0Buf);
        const uint8_t* menu_u8 = reinterpret_cast<const uint8_t*>(cl_globals::g_MenuSlotData);
        float px = 0.0f, py = 0.0f, pz = 0.0f, cam_yaw = 0.0f;
        memcpy(&px, p0_dbg + 0x750U, 4U);
        memcpy(&py, p0_dbg + 0x754U, 4U);
        memcpy(&pz, p0_dbg + 0x758U, 4U);
        memcpy(&cam_yaw, menu_u8 + (0x00ad2e88U - 0x00ad2a38U), 4U);
        uint16_t act_cnt = 0U;
        memcpy(&act_cnt, menu_u8 + (0x00ad61b4U - 0x00ad2a38U), 2U);
        if (g_auto_wave_spawn_f == 0U && act_cnt >= 10U) {
          g_auto_wave_spawn_f = g_auto_st01_frames;
          g_auto_t4_13_snaps.clear();
          uint32_t hh = 0U;
          memcpy(&hh, menu_u8 + (0x00ad6160U - 0x00ad2a38U), 4U);
          while (hh != 0U && g_auto_t4_13_snaps.size() < 32U) {
            const uint8_t* a = cl_ptr32_decode<uint8_t>(hh);
            if (!a) break;
            uint16_t sl = 0U; memcpy(&sl, a + 0x1ceU, 2U);
            if (a[0x20] == 1U && sl == 0x37U) {
              float ex = 0.0f, ez = 0.0f;
              memcpy(&ex, a + 0x750U, 4U); memcpy(&ez, a + 0x758U, 4U);
              g_auto_t4_13_snaps.push_back({ hh, ex, ez });
            }
            memcpy(&hh, a + 0x0cU, 4U);
          }
          sceClibPrintf("[CL-T4-13-WAVE] spawn_f=%u spiders=%u\n",
                        static_cast<unsigned>(g_auto_wave_spawn_f),
                        static_cast<unsigned>(g_auto_t4_13_snaps.size()));
        }
        if (g_auto_courtyard_f == 0U &&
            ((px >= 0.0f && pz >= -465.0f && act_cnt >= 10U) || g_auto_st01_frames >= 520U)) {
          g_auto_courtyard_f = g_auto_st01_frames;
        }
        if (g_auto_courtyard_f == 0U) {
          const float tx = (pz < -475.0f) ? -96.0f : 15.0f;
          const float tz = (pz < -475.0f) ? -455.0f : -440.0f;
          const float want_yaw = atan2f(-(tx - px), -(tz - pz));
          const float theta = want_yaw - cam_yaw;
          g_auto_stick_x = static_cast<uint8_t>(clamp_u8(128 + static_cast<int>(112.0f * sinf(theta))));
          g_auto_stick_y = static_cast<uint8_t>(clamp_u8(128 - static_cast<int>(112.0f * cosf(theta))));
          g_auto_stick_rx = 0x80U;
        } else if (g_auto_st01_frames < g_auto_courtyard_f + 38U) {
          g_auto_stick_x = 0x80U;
          g_auto_stick_y = 0x80U;
          const uint8_t* cam_dbg = reinterpret_cast<const uint8_t*>(cl_globals::g_CameraWorkBuf);
          float ex = px, ez = pz;
          if (cam_dbg) {
            memcpy(&ex, cam_dbg + 0x40U, 4U);
            memcpy(&ez, cam_dbg + 0x48U, 4U);
          }
          const float esx = px - ex, esz = pz - ez;
          const float es_len = sqrtf(esx * esx + esz * esz);
          const float sex = 31.0f - px, sez = -440.0f - pz;
          const float se_len = sqrtf(sex * sex + sez * sez);
          const float dot = (es_len > 0.1f && se_len > 0.1f)
              ? ((esx * sex + esz * sez) / (es_len * se_len))
              : 1.0f;
          // Cross product sign chooses shortest orbit direction
          const float cross = esx * sez - esz * sex;
          g_auto_stick_rx = (dot < 0.70f) ? ((cross >= 0.0f) ? 0x00U : 0xffU) : 0x80U;
        } else {
          g_auto_stick_x = 0x80U;
          g_auto_stick_y = 0x80U;
          g_auto_stick_rx = 0x80U;
        }
        if (g_auto_courtyard_f != 0U && g_auto_st01_frames == g_auto_courtyard_f + 39U) {
          g_auto_square_pulse = 4;
        }
        if (g_auto_courtyard_f != 0U && g_auto_st01_frames >= g_auto_courtyard_f + 45U && g_auto_dip_cnt > 0U) {
          g_auto_dumped_enemies = true;
          write_tga_file("ux0:data/chaos_legion/decomp_6_enemies.tga");
          const uint8_t* cam_dbg = reinterpret_cast<const uint8_t*>(cl_globals::g_CameraWorkBuf);
          float ex = 0.0f, ey = 0.0f, ez = 0.0f;
          if (cam_dbg) {
            memcpy(&ex, cam_dbg + 0x40U, 4U);
            memcpy(&ey, cam_dbg + 0x44U, 4U);
            memcpy(&ez, cam_dbg + 0x48U, 4U);
          }
          sceClibPrintf("[CL-AUTO-STEP4] f=%u act_cnt=%u reg=%u dip=%u p0=(%.1f,%.1f,%.1f) eye=(%.1f,%.1f,%.1f)\n",
                        static_cast<unsigned>(g_auto_st01_frames),
                        static_cast<unsigned>(act_cnt),
                        static_cast<unsigned>(p0_dbg[0x1e24U]),
                        static_cast<unsigned>(g_auto_dip_cnt),
                        px, py, pz, ex, ey, ez);
        }
      }
      // Bug #13 verify: spider AI movement, attack/damage, kill & EXP > 0 with real stick+Square input
      if (g_auto_dumped_enemies && !g_auto_t4_13_done && g_auto_courtyard_f != 0U) {
        if (g_auto_t4_13_start_f == 0U) {
          g_auto_t4_13_start_f = g_auto_st01_frames;
          if (!g_auto_t4_13_logged_a) {
            g_auto_t4_13_logged_a = true;
            uint32_t sp_moved = 0U, sp_act = 0U;
            float max_d = 0.0f;
            for (size_t i = 0; i < g_auto_t4_13_snaps.size(); ++i) {
              const uint8_t* a = cl_ptr32_decode<uint8_t>(g_auto_t4_13_snaps[i].h);
              if (!a) continue;
              float ax = 0.0f, az = 0.0f;
              memcpy(&ax, a + 0x750U, 4U); memcpy(&az, a + 0x758U, 4U);
              const float dd = sqrtf((ax - g_auto_t4_13_snaps[i].x) * (ax - g_auto_t4_13_snaps[i].x) +
                                     (az - g_auto_t4_13_snaps[i].z) * (az - g_auto_t4_13_snaps[i].z));
              if (dd > max_d) max_d = dd;
              if (dd > 1.0f) ++sp_moved;
              if (a[0x1df7] != 0U) ++sp_act;
            }
            sceClibPrintf("[CL-T4-13-MOVEA] f=%u snaps=%u moved_since_spawn=%u active_st=%u max_d=%.1f\n",
                          static_cast<unsigned>(g_auto_st01_frames),
                          static_cast<unsigned>(g_auto_t4_13_snaps.size()),
                          static_cast<unsigned>(sp_moved),
                          static_cast<unsigned>(sp_act), max_d);
          }
        }
        const uint32_t dt = g_auto_st01_frames - g_auto_t4_13_start_f;
        const uint8_t* p0_dbg = reinterpret_cast<const uint8_t*>(cl_globals::g_Player0Buf);
        const uint8_t* menu_u8 = reinterpret_cast<const uint8_t*>(cl_globals::g_MenuSlotData);
        const uint8_t* mc_dbg = reinterpret_cast<const uint8_t*>(cl_globals::g_MissionConfigWork);
        float px = 0.0f, pz = 0.0f, cam_yaw = 0.0f;
        memcpy(&px, p0_dbg + 0x750U, 4U); memcpy(&pz, p0_dbg + 0x758U, 4U);
        memcpy(&cam_yaw, menu_u8 + (0x00ad2e88U - 0x00ad2a38U), 4U);

        // Track nearest alive 0x37 spider on the same floor (|ay - py| < 8.0f), movement count, damage & kill
        float py = 0.0f;
        memcpy(&py, p0_dbg + 0x754U, 4U);
        float best_d2 = 1e9f, bx = px, bz = pz;
        int16_t min_hp = 240;
        uint32_t moved_cnt = 0U, active_st_cnt = 0U;
        for (size_t i = 0; i < g_auto_t4_13_snaps.size(); ++i) {
          const uint8_t* a = cl_ptr32_decode<uint8_t>(g_auto_t4_13_snaps[i].h);
          uint16_t sl = 0U; int16_t hp = 0;
          if (!a) continue;
          memcpy(&sl, a + 0x1ceU, 2U); memcpy(&hp, a + 0x1e0cU, 2U);
          if (a[0x20] != 1U || sl != 0x37U) continue;
          if (hp < min_hp) min_hp = hp;
          if (a[0x1df7] != 0U) ++active_st_cnt;
          float ax = 0.0f, ay = 0.0f, az = 0.0f;
          memcpy(&ax, a + 0x750U, 4U); memcpy(&ay, a + 0x754U, 4U); memcpy(&az, a + 0x758U, 4U);
          const float mdx = ax - g_auto_t4_13_snaps[i].x;
          const float mdz = az - g_auto_t4_13_snaps[i].z;
          if (mdx * mdx + mdz * mdz > 1.0f) ++moved_cnt;
          if (hp > 0 && fabsf(ay - py) < 8.0f) {
            const float dx = ax - px, dz = az - pz, d2 = dx * dx + dz * dz;
            if (d2 < best_d2) { best_d2 = d2; bx = ax; bz = az; }
          }
        }
        uint32_t exp_val = 0U, kills_all = 0U;
        uint16_t st_kills = 0U;
        memcpy(&exp_val, mc_dbg + 0x64U, 4U);
        memcpy(&kills_all, menu_u8 + (0x00ad6354U - 0x00ad2a38U), 4U);
        memcpy(&st_kills, mc_dbg + 0x98U, 2U);

        if (!g_auto_t4_13_logged_b && dt >= 30U) {
          g_auto_t4_13_logged_b = true;
          sceClibPrintf("[CL-T4-13-MOVEB] f=%u moved=%u active_st=%u min_hp=%d p0=(%.1f,%.1f) nearest=(%.1f,%.1f)\n",
                        static_cast<unsigned>(g_auto_st01_frames),
                        static_cast<unsigned>(moved_cnt),
                        static_cast<unsigned>(active_st_cnt),
                        static_cast<int>(min_hp), px, pz, bx, bz);
        }
        if (!g_auto_t4_13_logged_hit && min_hp < 240) {
          g_auto_t4_13_logged_hit = true;
          sceClibPrintf("[CL-T4-13-HIT] f=%u min_hp=%d exp=%u kills=%u\n",
                        static_cast<unsigned>(g_auto_st01_frames),
                        static_cast<int>(min_hp),
                        static_cast<unsigned>(exp_val),
                        static_cast<unsigned>(kills_all));
        }
        if (!g_auto_t4_13_logged_kill && (kills_all > 0U || st_kills > 0U || exp_val >= 120U)) {
          g_auto_t4_13_logged_kill = true;
          sceClibPrintf("[CL-T4-13-KILL] f=%u exp=%u kills=%u st_kills=%u min_hp=%d\n",
                        static_cast<unsigned>(g_auto_st01_frames),
                        static_cast<unsigned>(exp_val),
                        static_cast<unsigned>(kills_all),
                        static_cast<unsigned>(st_kills),
                        static_cast<int>(min_hp));
        }

        // Bug #17 verify (dt 0..210): finish slash, jump onto brick ledge (y=-168), walk off edge (state 9 fall -> state 5 land -> walk freely)
        static bool s_t17_saw_fall9 = false;
        static bool s_t17_saw_land = false;
        if (dt == 0U) { s_t17_saw_fall9 = false; s_t17_saw_land = false; }
        // Bug #18 verify: walk straight into courtyard (10, -310) and stand still so E009 spiders crawl on floor and attack Sieg
        if (check_t4_18_enabled()) {
          static int16_t s_t18_last_hp = 200;
          static uint32_t s_t18_arena_f = 0U;
          int16_t p0_hp_now = 0;
          memcpy(&p0_hp_now, p0_dbg + 0x1e0cU, 2U);
          const bool in_c = (pz > -340.0f);
          if (in_c && s_t18_arena_f == 0U) {
            s_t18_arena_f = g_auto_st01_frames;
            s_t18_last_hp = p0_hp_now;
            sceClibPrintf("[CL-T4-18-ARENA] f=%u p0=(%.1f,%.1f,%.1f) hp=%d\n",
                          static_cast<unsigned>(g_auto_st01_frames), px, py, pz, static_cast<int>(p0_hp_now));
          }
          if (!in_c) {
            const float want_yaw = atan2f(-(10.0f - px), -(-310.0f - pz));
            const float theta = want_yaw - cam_yaw;
            g_auto_stick_x = static_cast<uint8_t>(clamp_u8(128 + static_cast<int>(112.0f * sinf(theta))));
            g_auto_stick_y = static_cast<uint8_t>(clamp_u8(128 - static_cast<int>(112.0f * cosf(theta))));
            g_auto_stick_rx = 0x80U;
          } else {
            g_auto_stick_x = 0x80U;
            g_auto_stick_y = 0x80U;
            g_auto_stick_rx = 0x80U;
            if (p0_hp_now < s_t18_last_hp) {
              sceClibPrintf("[CL-T4-18-DMG] f=%u p0_hp=%d->%d (-%d) p0_st=%u p0=(%.1f,%.1f,%.1f)\n",
                            static_cast<unsigned>(g_auto_st01_frames),
                            static_cast<int>(s_t18_last_hp), static_cast<int>(p0_hp_now),
                            static_cast<int>(s_t18_last_hp - p0_hp_now),
                            static_cast<unsigned>(p0_dbg[0x1df7]), px, py, pz);
              s_t18_last_hp = p0_hp_now;
            }
            const uint32_t adt18 = g_auto_st01_frames - s_t18_arena_f;
            if ((adt18 % 30U) == 0U) {
              float ey1 = 0.0f, ey4 = 0.0f, ey5 = 0.0f;
              float ex1 = 0.0f, ez1 = 0.0f, ex4 = 0.0f, ez4 = 0.0f, ex5 = 0.0f, ez5 = 0.0f;
              uint8_t st1 = 0U, st4 = 0U, st5 = 0U;
              if (g_auto_t4_13_snaps.size() > 5U) {
                const uint8_t* a1 = cl_ptr32_decode<uint8_t>(g_auto_t4_13_snaps[1].h);
                const uint8_t* a4 = cl_ptr32_decode<uint8_t>(g_auto_t4_13_snaps[4].h);
                const uint8_t* a5 = cl_ptr32_decode<uint8_t>(g_auto_t4_13_snaps[5].h);
                if (a1) { memcpy(&ex1, a1+0x750U, 4U); memcpy(&ey1, a1+0x754U, 4U); memcpy(&ez1, a1+0x758U, 4U); st1 = a1[0x1df7]; }
                if (a4) { memcpy(&ex4, a4+0x750U, 4U); memcpy(&ey4, a4+0x754U, 4U); memcpy(&ez4, a4+0x758U, 4U); st4 = a4[0x1df7]; }
                if (a5) { memcpy(&ex5, a5+0x750U, 4U); memcpy(&ey5, a5+0x754U, 4U); memcpy(&ez5, a5+0x758U, 4U); st5 = a5[0x1df7]; }
              }
              sceClibPrintf("[CL-T4-18-TRACE] adt=%u p0_hp=%d p0=(%.1f,%.1f,%.1f) e1=(%.1f,%.1f,%.1f,st=%u) e4=(%.1f,%.1f,%.1f,st=%u) e5=(%.1f,%.1f,%.1f,st=%u)\n",
                            static_cast<unsigned>(adt18), static_cast<int>(p0_hp_now), px, py, pz,
                            ex1, ey1, ez1, static_cast<unsigned>(st1),
                            ex4, ey4, ez4, static_cast<unsigned>(st4),
                            ex5, ey5, ez5, static_cast<unsigned>(st5));
            }
          }
        } else if (dt < 210U) {
          if (p0_dbg[0x1df7] == 9U) s_t17_saw_fall9 = true;
          if (s_t17_saw_fall9 && p0_dbg[0x1df6] == 0U && !s_t17_saw_land) {
            s_t17_saw_land = true;
          }
          if (dt == 80U || dt == 110U || dt == 140U || dt == 170U || dt == 205U ||
              (p0_dbg[0x1df7] == 9U && (dt % 3U) == 0U)) {
            float fy = 0.0f; memcpy(&fy, p0_dbg + 0x240U, 4U);
            sceClibPrintf("[CL-T4-17-TRACE] dt=%u st=%u sub=%u air=%u pos=(%.1f,%.1f,%.1f) fl_y=%.1f fall9=%d land=%d\n",
                          static_cast<unsigned>(dt),
                          static_cast<unsigned>(p0_dbg[0x1df7]),
                          static_cast<unsigned>(p0_dbg[0x1df9]),
                          static_cast<unsigned>(p0_dbg[0x1df6]),
                          px, py, pz, fy,
                          static_cast<int>(s_t17_saw_fall9),
                          static_cast<int>(s_t17_saw_land));
          }
          if (dt < 75U) {
            // Run & jump onto the upper brick ledge (+X toward (31, -440))
            const float want_yaw = atan2f(-(31.0f - px), -(-440.0f - pz));
            const float theta = want_yaw - cam_yaw;
            g_auto_stick_x = static_cast<uint8_t>(clamp_u8(128 + static_cast<int>(112.0f * sinf(theta))));
            g_auto_stick_y = static_cast<uint8_t>(clamp_u8(128 - static_cast<int>(112.0f * cosf(theta))));
            if (dt == 30U) g_auto_cross_pulse = 4;
          } else if (!s_t17_saw_land) {
            // Walk straight off the -X edge of the brick ledge (-20, -440) -> triggers state 9 fall -> state 5 land
            const float want_yaw = atan2f(-(-20.0f - px), -(-440.0f - pz));
            const float theta = want_yaw - cam_yaw;
            g_auto_stick_x = static_cast<uint8_t>(clamp_u8(128 + static_cast<int>(112.0f * sinf(theta))));
            g_auto_stick_y = static_cast<uint8_t>(clamp_u8(128 - static_cast<int>(112.0f * cosf(theta))));
          } else {
            // After landing, walk freely +Z into the courtyard (0, -310)
            const float want_yaw = atan2f(-(0.0f - px), -(-310.0f - pz));
            const float theta = want_yaw - cam_yaw;
            g_auto_stick_x = static_cast<uint8_t>(clamp_u8(128 + static_cast<int>(112.0f * sinf(theta))));
            g_auto_stick_y = static_cast<uint8_t>(clamp_u8(128 - static_cast<int>(112.0f * cosf(theta))));
          }
        } else {
        // Walk straight +Z into the open courtyard (0, -310), then stand near nearest same-floor spider
        float tx = bx, tz = bz;
        bool in_arena = (pz > -365.0f);
        if (!in_arena) {
          tx = 0.0f; tz = -310.0f;
        }
        static uint32_t s_t15_arena_f = 0U;
        if (dt == 110U) s_t15_arena_f = 0U;
        if (in_arena && s_t15_arena_f == 0U) s_t15_arena_f = g_auto_st01_frames;
        const uint32_t adt = (s_t15_arena_f != 0U) ? (g_auto_st01_frames - s_t15_arena_f) : 0U;
        if (s_t15_arena_f != 0U && (adt == 5U || adt == 40U || adt == 80U || adt == 120U || adt == 160U)) {
          int16_t p0_hp_now = 0;
          memcpy(&p0_hp_now, p0_dbg + 0x1e0cU, 2U);
          float ex0 = 0.0f, ez0 = 0.0f, ex1 = 0.0f, ez1 = 0.0f, ex2 = 0.0f, ez2 = 0.0f;
          uint8_t st0 = 0U, st1 = 0U, st2 = 0U;
          if (g_auto_t4_13_snaps.size() > 5U) {
            const uint8_t* a0 = cl_ptr32_decode<uint8_t>(g_auto_t4_13_snaps[1].h);
            const uint8_t* a1 = cl_ptr32_decode<uint8_t>(g_auto_t4_13_snaps[4].h);
            const uint8_t* a2 = cl_ptr32_decode<uint8_t>(g_auto_t4_13_snaps[5].h);
            if (a0) { memcpy(&ex0, a0 + 0x750U, 4U); memcpy(&ez0, a0 + 0x758U, 4U); st0 = a0[0x1df7]; }
            if (a1) { memcpy(&ex1, a1 + 0x750U, 4U); memcpy(&ez1, a1 + 0x758U, 4U); st1 = a1[0x1df7]; }
            if (a2) { memcpy(&ex2, a2 + 0x750U, 4U); memcpy(&ez2, a2 + 0x758U, 4U); st2 = a2[0x1df7]; }
          }
          sceClibPrintf("[CL-T4-15-TRACE] adt=%u p0_hp=%d p0=(%.1f,%.1f) e1=(%.1f,%.1f,st=%u) e4=(%.1f,%.1f,st=%u) e5=(%.1f,%.1f,st=%u) moved=%u\n",
                        static_cast<unsigned>(adt), static_cast<int>(p0_hp_now), px, pz,
                        ex0, ez0, static_cast<unsigned>(st0),
                        ex1, ez1, static_cast<unsigned>(st1),
                        ex2, ez2, static_cast<unsigned>(st2),
                        static_cast<unsigned>(moved_cnt));
        }
        if (!in_arena || best_d2 > 225.0f) {
          const float want_yaw = atan2f(-(tx - px), -(tz - pz));
          const float theta = want_yaw - cam_yaw;
          g_auto_stick_x = static_cast<uint8_t>(clamp_u8(128 + static_cast<int>(112.0f * sinf(theta))));
          g_auto_stick_y = static_cast<uint8_t>(clamp_u8(128 - static_cast<int>(112.0f * cosf(theta))));
        } else {
          g_auto_stick_x = 0x80U;
          g_auto_stick_y = 0x80U;
        }
        if (s_t15_arena_f != 0U && adt >= 165U && (adt % 14U) == 4U) {
          g_auto_square_pulse = 4;
        }
        if ((g_auto_t4_13_logged_kill && adt >= 210U) || dt >= 520U) {
          g_auto_stick_x = 0x80U;
          g_auto_stick_y = 0x80U;
          g_auto_t4_13_done = true;
        }
        }
      }
      // Step 5: Wait until Sieg exits attack/slash state, then summon Thanatos via L1 and dump decomp_6_legion.tga
      if (g_auto_dumped_enemies && g_auto_t4_13_done && !g_auto_dumped_legion && g_auto_courtyard_f != 0U) {
        const uint8_t* p0_dbg = reinterpret_cast<const uint8_t*>(cl_globals::g_Player0Buf);
        if (g_auto_ltrigger_sent_f == 0U &&
            p0_dbg[0x1df7] <= 5U && p0_dbg[0x1df6] == 0U &&
            g_auto_st01_frames >= g_auto_courtyard_f + 50U) {
          g_auto_ltrigger_sent_f = g_auto_st01_frames;
          g_auto_ltrigger_pulse = 4;
          const uint8_t* mc_dbg = reinterpret_cast<const uint8_t*>(cl_globals::g_MissionConfigWork);
          const uint16_t* cfg16 = reinterpret_cast<const uint16_t*>(cl_globals::g_GameConfig);
          sceClibPrintf("[CL-AUTO-STEP5-PULSE] f=%u st=0x%x sub=0x%x clip=%u frm=%d f716=%u mc4=%u mc6=%u sp=%d cfg8=0x%x\n",
                        static_cast<unsigned>(g_auto_st01_frames),
                        static_cast<unsigned>(p0_dbg[0x1df7]),
                        static_cast<unsigned>(p0_dbg[0x1df9]),
                        static_cast<unsigned>(*reinterpret_cast<const uint16_t*>(p0_dbg + 0x6a4U)),
                        static_cast<int>(*reinterpret_cast<const int16_t*>(p0_dbg + 0x6a8U)),
                        static_cast<unsigned>(p0_dbg[0x716]),
                        static_cast<unsigned>(mc_dbg[0x04]),
                        static_cast<unsigned>(mc_dbg[0x06]),
                        static_cast<int>(*reinterpret_cast<const int16_t*>(mc_dbg + 0x14U)),
                        static_cast<unsigned>(cfg16[4]));
        }
        if (g_auto_ltrigger_sent_f != 0U &&
            g_auto_st01_frames >= g_auto_ltrigger_sent_f + 42U && g_auto_dip_cnt > 0U) {
          g_auto_dumped_legion = true;
          write_tga_file("ux0:data/chaos_legion/decomp_6_legion.tga");
          const uint8_t* menu_u8 = reinterpret_cast<const uint8_t*>(cl_globals::g_MenuSlotData);
          const uint8_t summoned = menu_u8[0x00ad2e91U - 0x00ad2a38U];
          const uint8_t leg_slot = menu_u8[0x00ad2e92U - 0x00ad2a38U];
          uint16_t act_cnt = 0U;
          memcpy(&act_cnt, menu_u8 + (0x00ad61b4U - 0x00ad2a38U), 2U);
          sceClibPrintf("[CL-AUTO-STEP5] f=%u summoned=%u leg_slot=%u st=0x%x sub=0x%x act_cnt=%u dip=%u\n",
                        static_cast<unsigned>(g_auto_st01_frames),
                        static_cast<unsigned>(summoned),
                        static_cast<unsigned>(leg_slot),
                        static_cast<unsigned>(p0_dbg[0x1df7]),
                        static_cast<unsigned>(p0_dbg[0x1df9]),
                        static_cast<unsigned>(act_cnt),
                        static_cast<unsigned>(g_auto_dip_cnt));
        }
      }
      // Step 6: Trigger Sieg sword slash with summoned Thanatos & Soul Crest + FX active, dump decomp_6_fx.tga
      if (g_auto_dumped_legion && !g_auto_dumped_fx && g_auto_ltrigger_sent_f != 0U) {
        if (g_auto_fx_slash_f == 0U && g_auto_st01_frames >= g_auto_ltrigger_sent_f + 46U) {
          g_auto_fx_slash_f = g_auto_st01_frames;
          g_auto_square_pulse = 4;
        }
        if (g_auto_fx_slash_f != 0U && g_auto_st01_frames >= g_auto_fx_slash_f + 10U && g_auto_dip_cnt > 0U) {
          g_auto_dumped_fx = true;
          write_tga_file("ux0:data/chaos_legion/decomp_6_fx.tga");
          const uint8_t* p0_dbg = reinterpret_cast<const uint8_t*>(cl_globals::g_Player0Buf);
          const uint32_t slash_h = *reinterpret_cast<const uint32_t*>(
              cl_globals::g_PlayerWorkVars + (0x00681358U - 0x00681320U));
          sceClibPrintf("[CL-AUTO-STEP6] f=%u st=0x%x sub=0x%x slash_h=%u dip=%u\n",
                        static_cast<unsigned>(g_auto_st01_frames),
                        static_cast<unsigned>(p0_dbg[0x1df7]),
                        static_cast<unsigned>(p0_dbg[0x1df9]),
                        static_cast<unsigned>(slash_h),
                        static_cast<unsigned>(g_auto_dip_cnt));
        }
      }
      // Step 7: Dump HUD LIFE/SOUL/EXP/SMASH + Circular Minimap frame decomp_6_hud.tga
      if (g_auto_dumped_fx && !g_auto_dumped_hud && g_auto_fx_slash_f != 0U &&
          g_auto_st01_frames >= g_auto_fx_slash_f + 16U && g_auto_dip_cnt > 0U) {
        g_auto_dumped_hud = true;
        write_tga_file("ux0:data/chaos_legion/decomp_6_hud.tga");
        dump_vitagl_tga("ux0:data/chaos_legion/t4_0_hud_gl.tga");
        const uint8_t* mc_dbg = reinterpret_cast<const uint8_t*>(cl_globals::g_MissionConfigWork);
        const uint8_t* p0_dbg = reinterpret_cast<const uint8_t*>(cl_globals::g_Player0Buf);
        sceClibPrintf("[CL-AUTO-STEP7] f=%u hp=%d sp=%d dip=%u\n",
                      static_cast<unsigned>(g_auto_st01_frames),
                      static_cast<int>(*reinterpret_cast<const int16_t*>(p0_dbg + 0x1e0cU)),
                      static_cast<int>(*reinterpret_cast<const int16_t*>(mc_dbg + 0x14U)),
                      static_cast<unsigned>(g_auto_dip_cnt));
        sceClibPrintf("[CL-OPT] static_vbo_hits=%u uploads=%u cached_meshes=%u\n",
                      static_cast<unsigned>(g_opt_vbo_hits),
                      static_cast<unsigned>(g_opt_vbo_uploads),
                      static_cast<unsigned>(g_total_static_gpu_meshes));
      }
      // Bug #10 verify: trigger Circle (Assist/Force) then try moving Sieg, before Pause
      if (g_auto_dumped_hud && !g_auto_circle_checked && g_auto_fx_slash_f != 0U) {
        const uint8_t* p0_dbg = reinterpret_cast<const uint8_t*>(cl_globals::g_Player0Buf);
        if (g_auto_circle_sent_f == 0U && p0_dbg && p0_dbg[0x1df7] <= 5U && p0_dbg[0x1df6] == 0U &&
            g_auto_st01_frames >= g_auto_fx_slash_f + 22U) {
          g_auto_circle_sent_f = g_auto_st01_frames;
          g_auto_circle_pulse = 4;
        }
        if (g_auto_circle_sent_f != 0U && g_auto_st01_frames >= g_auto_circle_sent_f + 30U &&
            g_auto_st01_frames < g_auto_circle_sent_f + 42U) {
          g_auto_stick_y = 0xf0U;
        }
        if (g_auto_circle_sent_f != 0U && g_auto_st01_frames >= g_auto_circle_sent_f + 42U) {
          g_auto_stick_y = 0x80U;
          g_auto_circle_checked = true;
          float px = 0.0f, py = 0.0f, pz = 0.0f;
          if (p0_dbg) {
            memcpy(&px, p0_dbg + 0x750U, 4U);
            memcpy(&py, p0_dbg + 0x754U, 4U);
            memcpy(&pz, p0_dbg + 0x758U, 4U);
          }
          sceClibPrintf("[CL-T4-CIRCLE] f=%u st=0x%x sub=0x%x pos=(%.1f,%.1f,%.1f)\n",
                        static_cast<unsigned>(g_auto_st01_frames),
                        p0_dbg ? static_cast<unsigned>(p0_dbg[0x1df7]) : 0xffU,
                        p0_dbg ? static_cast<unsigned>(p0_dbg[0x1df9]) : 0xffU,
                        px, py, pz);
        }
      }
      // Bug #11 verify: forward Jump mid-air capture before Pause
      if (g_auto_dumped_hud && g_auto_circle_checked && !g_auto_jump_checked) {
        const uint8_t* p0_dbg = reinterpret_cast<const uint8_t*>(cl_globals::g_Player0Buf);
        if (g_auto_jump_sent_f == 0U && p0_dbg && p0_dbg[0x1df7] <= 5U && p0_dbg[0x1df6] == 0U &&
            g_auto_st01_frames >= g_auto_circle_sent_f + 44U) {
          g_auto_jump_sent_f = g_auto_st01_frames;
          g_auto_stick_y = 0xf0U;
          g_auto_cross_pulse = 4;
        }
        if (g_auto_jump_sent_f != 0U && g_auto_st01_frames >= g_auto_jump_sent_f + 18U) {
          g_auto_stick_y = 0x80U;
          g_auto_jump_checked = true;
          float px = 0.0f, py = 0.0f, pz = 0.0f;
          if (p0_dbg) {
            memcpy(&px, p0_dbg + 0x750U, 4U);
            memcpy(&py, p0_dbg + 0x754U, 4U);
            memcpy(&pz, p0_dbg + 0x758U, 4U);
          }
          float cb[6]{};
          CL_Cloth_GetDebugBounds(cb);
          sceClibPrintf("[CL-T4-JUMP] f=%u st=0x%x sub=0x%x air=%u pos=(%.1f,%.1f,%.1f) cloth_d=(%.1f,%.1f,%.1f) cloth_y=[%.1f..%.1f]\n",
                        static_cast<unsigned>(g_auto_st01_frames),
                        p0_dbg ? static_cast<unsigned>(p0_dbg[0x1df7]) : 0xffU,
                        p0_dbg ? static_cast<unsigned>(p0_dbg[0x1df9]) : 0xffU,
                        p0_dbg ? static_cast<unsigned>(p0_dbg[0x1df6]) : 0xffU,
                        px, py, pz, cb[1] - cb[0], cb[3] - cb[2], cb[5] - cb[4], cb[2], cb[3]);
        }
      }
      // Step 8 / M5 Verify: trigger Pause (START) after HUD+Circle+Jump capture & dump decomp_8_pause.tga
      if (g_auto_dumped_hud && g_auto_circle_checked && g_auto_jump_checked && !g_auto_dumped_pause) {
        if (!g_auto_pause_sent && g_auto_st01_frames >= g_auto_jump_sent_f + 65U) {
          g_auto_pause_sent = true;
          g_auto_pause_sent_f = g_auto_st01_frames;
          g_auto_start_pulse = 4;
        }
        if (g_auto_pause_sent && g_auto_st01_frames >= g_auto_pause_sent_f + 10U) {
          g_auto_dumped_pause = true;
          write_tga_file("ux0:data/chaos_legion/decomp_8_pause.tga");
          sceClibPrintf("[CL-AUTO-M5-UI] dumped decomp_8_pause.tga vbo_hits=%u\n",
                        static_cast<unsigned>(g_opt_vbo_hits));
        }
      }
      }
      ++g_auto_st01_frames;
    }
    g_auto_dip_cnt = 0U;
  }
  // [PERF] Frame telemetry, per-phase timing, optional FPS HUD & optional perf log file
  {
    if (!g_perf_hud_checked) {
      g_perf_hud_checked = true;
      SceUID fd = sceIoOpen("ux0:data/chaos_legion/cl_perf_hud.flag", SCE_O_RDONLY, 0);
      if (fd >= 0) {
        sceIoClose(fd);
        g_perf_hud_enabled = true;
      }
    }
    if (!g_perf_log_checked) {
      g_perf_log_checked = true;
      SceUID fd = sceIoOpen("ux0:data/chaos_legion/cl_perf_log.flag", SCE_O_RDONLY, 0);
      if (fd >= 0) {
        sceIoClose(fd);
        g_perf_log_fd = sceIoOpen("ux0:data/chaos_legion/cl_perf.log",
                                  SCE_O_WRONLY | SCE_O_CREAT | SCE_O_TRUNC, 0777);
        if (g_perf_log_fd >= 0) {
          sceClibPrintf("[PERF] Logging to ux0:data/chaos_legion/cl_perf.log enabled\n");
        }
      }
    }
    if (!g_perf_phase_checked) {
      g_perf_phase_checked = true;
      SceUID fd = sceIoOpen("ux0:data/chaos_legion/cl_perf_phase.flag", SCE_O_RDONLY, 0);
      if (fd >= 0) {
        sceIoClose(fd);
        g_perf_phase_enabled = true;
        sceClibPrintf("[PERF] Per-draw phase profiling enabled (cl_perf_phase.flag)\n");
      }
    }
    SceCtrlData pad{};
    sceCtrlPeekBufferPositive(0, &pad, 1);
    const uint32_t kToggle = SCE_CTRL_LTRIGGER | SCE_CTRL_RTRIGGER | SCE_CTRL_START;
    const uint32_t combo = (pad.buttons & kToggle);
    if (combo == kToggle && g_perf_prev_combo != kToggle) {
      g_perf_hud_enabled = !g_perf_hud_enabled;
      sceClibPrintf("[PERF] FPS HUD %s\n", g_perf_hud_enabled ? "ON" : "OFF");
    }
    g_perf_prev_combo = combo;

    if (g_perf_hud_enabled && g_perf_hud_fps > 0.0f) {
      draw_perf_hud_overlay(g_perf_hud_fps, g_perf_hud_avg_ms);
    }

    ++cl_trainer_state().frame_counter;
    cl_trainer_apply_frame();
    cl_trainer_render_overlay();

#ifdef CL_VITA3K_SOAK_TEST
    if (g_soak_fb_cap.pending) {
      g_soak_fb_cap.pending = false;
      flush_2d_batch();
      std::vector<uint8_t> rgba(static_cast<size_t>(kDumpW) * kDumpH * 4U, 0U);
      if (cl_vita::d3d8_readback_rgba(rgba.data(), static_cast<int>(kDumpW), static_cast<int>(kDumpH))) {
        const size_t npix = static_cast<size_t>(kDumpW) * kDumpH;
        size_t nonblack = 0U;
        uint64_t luma_sum = 0ULL;
        uint8_t mr = 0U, mg = 0U, mb = 0U;
        for (size_t i = 0; i < npix; ++i) {
          const uint8_t r = rgba[i * 4U + 0U];
          const uint8_t g = rgba[i * 4U + 1U];
          const uint8_t b = rgba[i * 4U + 2U];
          if (r > 8U || g > 8U || b > 8U) ++nonblack;
          if (r > mr) mr = r;
          if (g > mg) mg = g;
          if (b > mb) mb = b;
          luma_sum += (static_cast<uint64_t>(r) * 77ULL +
                       static_cast<uint64_t>(g) * 150ULL +
                       static_cast<uint64_t>(b) * 29ULL) >> 8;
        }
        g_soak_fb_cap.nonblack_pct = (static_cast<float>(nonblack) * 100.0f) / static_cast<float>(npix);
        g_soak_fb_cap.mean_luma = static_cast<float>(luma_sum) / static_cast<float>(npix);
        g_soak_fb_cap.max_r = mr;
        g_soak_fb_cap.max_g = mg;
        g_soak_fb_cap.max_b = mb;
        g_soak_fb_cap.frame_dip = g_perf_frame_dip;
        g_soak_fb_cap.frame_up = g_perf_frame_up;
        g_soak_fb_cap.frame_tris = g_perf_frame_tris;
        g_soak_fb_cap.captured = true;
        if (g_soak_fb_cap.tga_path[0] != '\0') {
          write_rgba_tga_file(g_soak_fb_cap.tga_path, rgba.data(), kDumpW, kDumpH, true);
        }
      }
    }
#endif

    const bool want_telemetry = g_perf_hud_enabled || (g_perf_log_fd >= 0) || g_perf_phase_enabled;
    const bool want_full_log = (g_perf_log_fd >= 0) || g_perf_phase_enabled;
    const uint64_t swap_start_us = want_full_log ? sceKernelGetProcessTimeWide() : 0ULL;
    const uint64_t scene_span_us = (want_full_log && g_perf_scene_begun && swap_start_us >= g_perf_begin_scene_us)
        ? (swap_start_us - g_perf_begin_scene_us) : 0ULL;
    const uint64_t tick_us = (scene_span_us > g_perf_frame_draw_us)
        ? (scene_span_us - g_perf_frame_draw_us) : 0ULL;

    cl_vita::renderer_end_frame();
    const uint64_t swap_end_us = want_telemetry ? sceKernelGetProcessTimeWide() : 0ULL;
    const uint64_t swap_us = (want_full_log && swap_end_us >= swap_start_us) ? (swap_end_us - swap_start_us) : 0ULL;

    static uint64_t s_last_us = 0ULL;
    static uint32_t s_win_frames = 0U;
    static uint64_t s_win_sum_us = 0ULL;
    static uint64_t s_win_max_us = 0ULL;
    static uint64_t s_win_tick_us = 0ULL;
    static uint64_t s_win_skin_us = 0ULL;
    static uint64_t s_win_draw_us = 0ULL;
    static uint64_t s_win_swap_us = 0ULL;
    static uint64_t s_win_vwait_us = 0ULL;
    static uint32_t s_win_dip = 0U;
    static uint32_t s_win_up = 0U;
    static uint32_t s_win_vbo_hits = 0U;
    static uint32_t s_prev_vbo_hits = 0U;
    static uint64_t s_win_tris = 0ULL;
    static uint64_t s_win_verts = 0ULL;

    if (!want_telemetry) {
      s_last_us = 0ULL;
      s_win_frames = 0U;
      s_win_sum_us = 0ULL;
      s_win_max_us = 0ULL;
    } else if (s_last_us != 0ULL) {
      const uint64_t dt_us = (swap_end_us >= s_last_us) ? (swap_end_us - s_last_us) : 0ULL;
      ++s_win_frames;
      s_win_sum_us += dt_us;
      if (dt_us > s_win_max_us) s_win_max_us = dt_us;
      if (want_full_log) {
        s_win_tick_us += tick_us;
        s_win_skin_us += g_perf_frame_skin_us;
        s_win_draw_us += g_perf_frame_draw_us;
        s_win_swap_us += swap_us;
        s_win_vwait_us += g_perf_frame_vwait_us;
        s_win_dip += g_perf_frame_dip;
        s_win_up += g_perf_frame_up;
        const uint32_t frame_hits = g_opt_vbo_hits - s_prev_vbo_hits;
        s_prev_vbo_hits = g_opt_vbo_hits;
        s_win_vbo_hits += frame_hits;
        s_win_tris += g_perf_frame_tris;
        s_win_verts += g_perf_frame_verts;
      }

      if (s_win_frames >= 60U) {
        const double inv_ms = 1.0 / (static_cast<double>(s_win_frames) * 1000.0);
        const float fps = (s_win_sum_us > 0ULL)
            ? static_cast<float>(static_cast<double>(s_win_frames) * 1000000.0 / static_cast<double>(s_win_sum_us))
            : 0.0f;
        const float avg_ms = static_cast<float>(static_cast<double>(s_win_sum_us) * inv_ms);
        g_perf_hud_fps = fps;
        g_perf_hud_avg_ms = avg_ms;

        if (want_full_log) {
          const float max_ms = static_cast<float>(static_cast<double>(s_win_max_us) / 1000.0);
          const float tick_ms = static_cast<float>(static_cast<double>(s_win_tick_us) * inv_ms);
          const float skin_ms = static_cast<float>(static_cast<double>(s_win_skin_us) * inv_ms);
          const float draw_ms = static_cast<float>(static_cast<double>(s_win_draw_us) * inv_ms);
          const float swap_ms = static_cast<float>(static_cast<double>(s_win_swap_us) * inv_ms);
          const float vwait_ms = static_cast<float>(static_cast<double>(s_win_vwait_us) * inv_ms);

          cl_vita::CLPerfGLStats gls{};
          cl_vita::d3d8_get_and_reset_gl_stats(&gls);
          const struct mallinfo mi = mallinfo();
          const float heap_used_mb = static_cast<float>(mi.uordblks) / (1024.0f * 1024.0f);
          const float heap_free_mb = static_cast<float>(mi.fordblks) / (1024.0f * 1024.0f);
          const float vram_free_mb = static_cast<float>(vglMemFree(VGL_MEM_VRAM)) / (1024.0f * 1024.0f);

          const uint32_t avg_dip = s_win_dip / s_win_frames;
          const uint32_t avg_up = s_win_up / s_win_frames;
          const uint32_t avg_hits = s_win_vbo_hits / s_win_frames;
          const uint32_t avg_tris = static_cast<uint32_t>(s_win_tris / s_win_frames);
          const uint32_t avg_verts = static_cast<uint32_t>(s_win_verts / s_win_frames);
          const int arm_mhz = scePowerGetArmClockFrequency();
          const int bus_mhz = scePowerGetBusClockFrequency();
          const int gpu_mhz = scePowerGetGpuClockFrequency();
          const int xbar_mhz = scePowerGetGpuXbarClockFrequency();

          char perf_line[384]{};
          const int plen = snprintf(
              perf_line, sizeof(perf_line),
              "[PERF] fps=%.1f total=%.2fms(max=%.2f) phase(tick=%.2f,skin=%.2f,draw=%.2f,swap=%.2f,vwait=%.2f)ms "
              "draws=%u(dip=%u,up=%u,vbo=%u/%u,hwskin=%u,hsr=%u) tris=%u verts=%u "
              "gl(prog=%u,tex=%u,uni=%u) tex(565=%u,5551=%u,8888=%u) clk=%d/%d/%d/%dMHz mem(heap=%.1f/%.1fMB,vram=%.1fMB)\n",
              fps, avg_ms, max_ms, tick_ms, skin_ms, draw_ms, swap_ms, vwait_ms,
              static_cast<unsigned>(avg_dip + avg_up),
              static_cast<unsigned>(avg_dip),
              static_cast<unsigned>(avg_up),
              static_cast<unsigned>(avg_hits),
              static_cast<unsigned>(g_total_static_gpu_meshes),
              static_cast<unsigned>(gls.hw_skin_draws / s_win_frames),
              static_cast<unsigned>(gls.hsr_opaque_draws / s_win_frames),
              static_cast<unsigned>(avg_tris),
              static_cast<unsigned>(avg_verts),
              static_cast<unsigned>(gls.prog_switches / s_win_frames),
              static_cast<unsigned>(gls.tex_binds / s_win_frames),
              static_cast<unsigned>(gls.uniform_uploads / s_win_frames),
              static_cast<unsigned>(gls.tex_cnt_565),
              static_cast<unsigned>(gls.tex_cnt_5551),
              static_cast<unsigned>(gls.tex_cnt_8888),
              arm_mhz, bus_mhz, gpu_mhz, xbar_mhz,
              heap_used_mb, heap_free_mb, vram_free_mb);
          sceClibPrintf("%s", perf_line);
          if (g_perf_log_fd >= 0 && plen > 0) {
            sceIoWrite(g_perf_log_fd, perf_line, static_cast<SceSize>(plen));
          }
        }

        s_win_frames = 0U;
        s_win_sum_us = 0ULL;
        s_win_max_us = 0ULL;
        s_win_tick_us = 0ULL;
        s_win_skin_us = 0ULL;
        s_win_draw_us = 0ULL;
        s_win_swap_us = 0ULL;
        s_win_vwait_us = 0ULL;
        s_win_dip = 0U;
        s_win_up = 0U;
        s_win_vbo_hits = 0U;
        s_win_tris = 0ULL;
        s_win_verts = 0ULL;
      }
    }
    if (want_telemetry) {
      s_last_us = swap_end_us;
      g_perf_prev_swap_end_us = swap_end_us;
    }
    g_perf_scene_begun = false;
    g_perf_frame_vwait_us = 0ULL;
    g_perf_frame_skin_us = 0ULL;
    g_perf_frame_draw_us = 0ULL;
    g_perf_frame_dip = 0U;
    g_perf_frame_up = 0U;
    g_perf_frame_tris = 0U;
    g_perf_frame_verts = 0U;
  }
  g_frame_cleared = false;
  g_2d_const_active = false;
  g_hw_light_dirty = true;
  g_vs_c_synced_dirty = true;
  g_last_hw_color_scale = -1.0f;
  memset(g_rs_cache_valid, 0, sizeof(g_rs_cache_valid));
  g_tex_cache.reset_hw();
  // Restore hardware TSS combiner & stage-0 mode from g_ff_state because
  // end-of-frame overlays (cl_trainer_render_overlay / draw_perf_hud_overlay)
  // mutate d3d8_vita directly without updating g_ff_state.
  {
    cl_vita::d3d8_set_s0_mode(g_ff_state.resolve_stage0_vs_mode());
    uint32_t s1_op = 0U;
    bool s1_comp = false;
    uint32_t s1_aop = 0U;
    g_ff_state.resolve_stage1_combiner(s1_op, s1_comp, s1_aop);
    cl_vita::d3d8_set_tss_combiner(g_ff_state.resolve_stage0_alpha_use_tex(), s1_op, s1_comp, s1_aop);
  }
  return 0;
}
int32_t CL_STDCALL dev_BeginScene(void* self) {
  auto* dev = reinterpret_cast<VitaD3DDevice8Shim*>(self);
  if (!g_perf_scene_begun && (g_perf_log_fd >= 0 || g_perf_phase_enabled)) {
    const uint64_t now_us = sceKernelGetProcessTimeWide();
    g_perf_begin_scene_us = now_us;
    g_perf_frame_vwait_us = (g_perf_prev_swap_end_us != 0ULL && now_us >= g_perf_prev_swap_end_us)
        ? (now_us - g_perf_prev_swap_end_us) : 0ULL;
    g_perf_scene_begun = true;
  }
  if (!dev->scene_active) {
    if (!g_frame_cleared) {
      flush_2d_batch();
      cl_vita::d3d8_clear(3U, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f);
      g_frame_cleared = true;
    }
    if (!should_cpu_raster_frame()) {
      cpu_fb_clear(0U, 0U, 0U, 255U);
    }
    dev->scene_active = true;
  }
  return 0;
}
int32_t CL_STDCALL dev_EndScene(void* self) {
  flush_2d_batch();
  reinterpret_cast<VitaD3DDevice8Shim*>(self)->scene_active = false;
  return 0;
}
int32_t CL_STDCALL dev_FailUnsupported(void*, void**) {
  return -1;
}
int32_t CL_STDCALL dev_Clear(void*, uint32_t, const void*, uint32_t flags, uint32_t color, float z, uint32_t) {
  flush_2d_batch();
  const float r = static_cast<float>((color >> 16) & 0xffU) / 255.0f;
  const float g = static_cast<float>((color >> 8) & 0xffU) / 255.0f;
  const float b = static_cast<float>(color & 0xffU) / 255.0f;
  const float a = static_cast<float>((color >> 24) & 0xffU) / 255.0f;
  cl_vita::d3d8_clear(flags, r, g, b, a, z);
  if (flags & 1U) {
    g_frame_cleared = true;
    cpu_fb_clear(static_cast<uint8_t>((color >> 16) & 0xffU),
                 static_cast<uint8_t>((color >> 8) & 0xffU),
                 static_cast<uint8_t>(color & 0xffU),
                 static_cast<uint8_t>((color >> 24) & 0xffU));
  }
  return 0;
}
void mat4_mul_row(float* out, const float* a, const float* b) {
  float tmp[16]{};
  for (int r = 0; r < 4; ++r) {
    for (int c = 0; c < 4; ++c) {
      tmp[r * 4 + c] = a[r * 4 + 0] * b[0 * 4 + c] + a[r * 4 + 1] * b[1 * 4 + c] +
                       a[r * 4 + 2] * b[2 * 4 + c] + a[r * 4 + 3] * b[3 * 4 + c];
    }
  }
  memcpy(out, tmp, sizeof(tmp));
}

inline void ensure_cpu_wvp(VitaD3DDevice8Shim* dev) {
  if (dev->wvp_dirty) {
    float wv[16];
    mat4_mul_row(wv, dev->mat_world, dev->mat_view);
    mat4_mul_row(dev->cpu_wvp, wv, dev->mat_proj);
    dev->wvp_dirty = false;
  }
}

int32_t CL_STDCALL dev_SetTransform(void* self, uint32_t state, const float* mat4x4) {
  if (!mat4x4) return 0;
  auto* dev = reinterpret_cast<VitaD3DDevice8Shim*>(self);
  float* dst = nullptr;
  if (state == cl_vita::CL_TS_WORLD) dst = dev->mat_world;
  else if (state == cl_vita::CL_TS_VIEW) dst = dev->mat_view;
  else if (state == cl_vita::CL_TS_PROJECTION) dst = dev->mat_proj;
  else return 0;
  if (memcmp(dst, mat4x4, 64U) == 0) return 0;
  memcpy(dst, mat4x4, 64U);
  dev->wvp_dirty = true;
  g_2d_const_active = false;
  g_vs_c_synced_dirty = true;
  return 0;
}
void sync_hw_primary_light() {
  if (!g_hw_light_dirty) return;
  g_hw_light_dirty = false;
  for (int i = 0; i < 8; ++i) {
    if (g_cpu_light_en[i] && g_cpu_lights[i].valid) {
      float dx = -g_cpu_lights[i].direction[0];
      float dy = -g_cpu_lights[i].direction[1];
      float dz = -g_cpu_lights[i].direction[2];
      const float len = sqrtf(dx * dx + dy * dy + dz * dz);
      if (len > 1e-5f) { dx /= len; dy /= len; dz /= len; }
      else { dx = 0.0f; dy = 1.0f; dz = 0.0f; }
      const float c08[4] = { dx, dy, dz, 0.0f };
      cl_vita::d3d8_set_vs_constant(8, c08, 1);
      cl_vita::d3d8_set_vs_constant(9, g_cpu_lights[i].diffuse, 1);
      return;
    }
  }
  if (g_any_light_set) {
    const float zero4[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
    cl_vita::d3d8_set_vs_constant(9, zero4, 1);
  }
}

int32_t CL_STDCALL dev_SetLight(void*, uint32_t idx, const void* light_ptr) {
  if (idx >= 8U || !light_ptr) return 0;
  const uint32_t* lu = reinterpret_cast<const uint32_t*>(light_ptr);
  const float* lf = reinterpret_cast<const float*>(light_ptr);
  CpuD3DLight8& l = g_cpu_lights[idx];
  l.type = lu[0];
  for (int i = 0; i < 4; ++i) {
    l.diffuse[i] = lf[1 + i];
    l.ambient[i] = lf[9 + i];
  }
  for (int i = 0; i < 3; ++i) {
    l.position[i] = lf[13 + i];
    l.direction[i] = lf[16 + i];
  }
  l.valid = true;
  g_any_light_set = true;
  g_hw_light_dirty = true;
  return 0;
}

int32_t CL_STDCALL dev_LightEnable(void*, uint32_t idx, int32_t enable) {
  if (idx < 8U) {
    const bool en = (enable != 0);
    if (g_cpu_light_en[idx] != en) {
      g_cpu_light_en[idx] = en;
      g_hw_light_dirty = true;
    }
  }
  return 0;
}

int32_t CL_STDCALL dev_SetRenderState(void*, uint32_t state, uint32_t value) {
  g_ff_state.set_rs(state, value);
  if (state == cl_vita::CL_RS_VERTEXBLEND) {
    (void)CL_PORT_GUARD(value != 0U, "IDirect3DDevice8::SetRenderState(VERTEXBLEND != 0)");
  }
  if (state == cl_vita::CL_RS_ZENABLE) g_cpu_zenable = (value != 0U);
  else if (state == cl_vita::CL_RS_ZWRITEENABLE) g_cpu_zwriteenable = (value != 0U);
  else if (state == cl_vita::CL_RS_ALPHATESTENABLE) g_cpu_alphatest = (value != 0U);
  else if (state == cl_vita::CL_RS_CULLMODE) g_cpu_cullmode = value;
  else if (state == cl_vita::CL_RS_ALPHAREF) g_cpu_alpharef = value & 0xffU;
  else if (state == cl_vita::CL_RS_ALPHABLENDENABLE) g_cpu_alpha_blend = (value != 0U);
  else if (state == cl_vita::CL_RS_SRCBLEND) g_cpu_src_blend = value;
  else if (state == cl_vita::CL_RS_DESTBLEND) g_cpu_dst_blend = value;
  else if (state == 0x89U) g_cpu_lighting = (value != 0U);
  else if (state == 0x8bU) {
    g_cpu_ambient_rgb[0] = static_cast<float>((value >> 16) & 0xffU) / 255.0f;
    g_cpu_ambient_rgb[1] = static_cast<float>((value >> 8) & 0xffU) / 255.0f;
    g_cpu_ambient_rgb[2] = static_cast<float>(value & 0xffU) / 255.0f;
  } else if (state == 0x8dU) g_cpu_colorvertex = (value != 0U);
  if (state < 256U) {
    if (g_rs_cache_valid[state] && g_rs_cache_vals[state] == value) {
      return 0;
    }
    flush_2d_batch();
    g_rs_cache_valid[state] = true;
    g_rs_cache_vals[state] = value;
  } else {
    flush_2d_batch();
  }
  if (state == cl_vita::CL_RS_FOGENABLE || state == cl_vita::CL_RS_CULLMODE ||
      state == 0x89U || state == 0x8bU || state == 0x8dU ||
      (state >= 0x91U && state <= 0x94U) || state == cl_vita::CL_RS_ZBIAS) {
    g_2d_const_active = false;
  }
  cl_vita::d3d8_set_render_state(state, value);
  return 0;
}
static cl_vita::CLTexture g_white_tex{};
static bool g_white_tex_init = false;

const cl_vita::CLTexture* get_white_tex() {
  if (!g_white_tex_init) {
    flush_2d_batch();
    const uint8_t white[4] = { 0xffU, 0xffU, 0xffU, 0xffU };
    g_white_tex = cl_vita::d3d8_create_texture_rgba(1U, 1U, white);
    g_white_tex_init = g_white_tex.valid;
  }
  return g_white_tex_init ? &g_white_tex : nullptr;
}

int32_t CL_STDCALL dev_SetTexture(void*, uint32_t stage, void* tex_com) {
  if (stage == 0U) {
    g_cpu_tex0 = reinterpret_cast<VitaD3DTexture8Shim*>(tex_com);
  } else if (stage == 1U) {
    g_cpu_tex1 = reinterpret_cast<VitaD3DTexture8Shim*>(tex_com);
  }
  g_tex_cache.set_cpu_tex(stage, tex_com);
  const bool s0_use_tex = (stage != 0U) || g_ff_state.stage0_uses_texture_rgb();
  const cl_vita::CLTexture* ct = (tex_com && s0_use_tex)
      ? &reinterpret_cast<VitaD3DTexture8Shim*>(tex_com)->tex
      : ((stage == 0U && s0_use_tex) ? get_white_tex() : nullptr);
  if (g_tex_cache.is_hw_cached(stage, ct)) {
    return 0;
  }
  flush_2d_batch();
  g_tex_cache.set_hw_tex(stage, ct);
  cl_vita::d3d8_set_texture(stage, ct);
  return 0;
}
int32_t CL_STDCALL dev_SetTextureStageState(void*, uint32_t stage, uint32_t type, uint32_t value) {
  if (!g_ff_state.set_tss(stage, type, value)) {
    return 0;
  }
  if (stage >= 2U) {
    return 0;
  }
  flush_2d_batch();
  if (type == 0x0bU) {
    cl_vita::d3d8_set_s0_mode(g_ff_state.resolve_stage0_vs_mode());
    return 0;
  }
  if (type == 0x0dU || type == 0x0eU || type == 0x10U || type == 0x11U || type == 0x12U) {
    const VitaD3D8StageState& s = g_ff_state.tss[stage];
    cl_vita::d3d8_set_sampler_state(stage, s.address_u, s.address_v,
                                    s.min_filter, s.mag_filter, s.mip_filter);
    return 0;
  }
  if (type >= 1U && type <= 6U) {
    g_cpu_colorop0 = g_ff_state.tss[0].color_op;
    g_2d_const_active = false;
    g_vs_c_synced_dirty = true;
    set_hw_color_scale(g_ff_state.stage0_color_scale());
    cl_vita::d3d8_set_s0_mode(g_ff_state.resolve_stage0_vs_mode());
    const bool s0_use_tex = g_ff_state.stage0_uses_texture_rgb();
    const cl_vita::CLTexture* want_tex0 = s0_use_tex
        ? ((g_cpu_tex0 != nullptr) ? &g_cpu_tex0->tex : get_white_tex())
        : nullptr;
    if (!g_tex_cache.is_hw_cached(0U, want_tex0)) {
      g_tex_cache.set_hw_tex(0U, want_tex0);
      cl_vita::d3d8_set_texture(0U, want_tex0);
    }
    uint32_t s1_op = 0U;
    bool s1_comp = false;
    uint32_t s1_aop = 0U;
    g_ff_state.resolve_stage1_combiner(s1_op, s1_comp, s1_aop);
    cl_vita::d3d8_set_tss_combiner(g_ff_state.resolve_stage0_alpha_use_tex(), s1_op, s1_comp, s1_aop);
  }
  return 0;
}
uint32_t CL_STDCALL buf_AddRef(void* self) {
  return static_cast<uint32_t>(++reinterpret_cast<VitaD3DVertexBuffer8Shim*>(self)->ref_count);
}
uint32_t CL_STDCALL vb_Release(void* self) {
  auto* b = reinterpret_cast<VitaD3DVertexBuffer8Shim*>(self);
  if (--b->ref_count <= 0) {
    invalidate_static_gpu_cache_for_vb(b);
    delete b;
    return 0;
  }
  return static_cast<uint32_t>(b->ref_count);
}
uint32_t CL_STDCALL ib_Release(void* self) {
  auto* b = reinterpret_cast<VitaD3DIndexBuffer8Shim*>(self);
  if (--b->ref_count <= 0) {
    invalidate_static_gpu_cache_for_ib(b);
    delete b;
    return 0;
  }
  return static_cast<uint32_t>(b->ref_count);
}
int32_t CL_STDCALL vb_Lock(void* self, uint32_t offset, uint32_t, void** ppbData, uint32_t) {
  auto* b = reinterpret_cast<VitaD3DVertexBuffer8Shim*>(self);
  if (ppbData) *ppbData = (offset < b->data.size()) ? (b->data.data() + offset) : b->data.data();
  return 0;
}
int32_t CL_STDCALL ib_Lock(void* self, uint32_t offset, uint32_t, void** ppbData, uint32_t) {
  auto* b = reinterpret_cast<VitaD3DIndexBuffer8Shim*>(self);
  if (ppbData) *ppbData = (offset < b->data.size()) ? (b->data.data() + offset) : b->data.data();
  return 0;
}
int32_t CL_STDCALL buf_Unlock(void* self) {
  if (self) {
    const uint32_t magic = *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(self) + sizeof(void*));
    if (magic == 0x56423038U) {
      auto* vb = reinterpret_cast<VitaD3DVertexBuffer8Shim*>(self);
      ++vb->gen;
      vb->stable_draws = 0U;
      invalidate_static_gpu_cache_for_vb(vb);
    } else if (magic == 0x49423038U) {
      auto* ib = reinterpret_cast<VitaD3DIndexBuffer8Shim*>(self);
      ++ib->gen;
      invalidate_static_gpu_cache_for_ib(ib);
    }
  }
  return 0;
}

void* g_vb8_vt[16]{};
void* g_ib8_vt[16]{};

uint32_t fvf_vertex_stride(uint32_t fvf) {
  uint32_t sz = 0U;
  switch (fvf & 0x0eU) {
    case 2U: sz = 12U; break;
    case 4U: sz = 16U; break;
    case 6U: sz = 16U; break;
    case 8U: sz = 20U; break;
    case 0x0aU: sz = 24U; break;
    case 0x0cU: sz = 28U; break;
    case 0x0eU: sz = 44U; break;
    default: sz = 12U; break;
  }
  if (fvf & 0x10U) sz += 12U;
  if (fvf & 0x20U) sz += 4U;
  if (fvf & 0x40U) sz += 4U;
  if (fvf & 0x80U) sz += 4U;
  const uint32_t ntex = (fvf >> 8) & 0x0fU;
  for (uint32_t t = 0U; t < ntex; ++t) {
    const uint32_t fmt = (fvf >> (16U + t * 2U)) & 3U;
    sz += (fmt == 1U) ? 12U : ((fmt == 3U) ? 4U : ((fmt == 2U) ? 16U : 8U));
  }
  return sz ? sz : 12U;
}

int32_t CL_STDCALL dev_CreateVertexBuffer(
    void*, uint32_t length, uint32_t, uint32_t fvf, uint32_t, void** out_vb) {
  auto* vb = new VitaD3DVertexBuffer8Shim{
      g_vb8_vt, 0x56423038U, 1, fvf, 1U, std::vector<uint8_t>(length > 0 ? length : 4U, 0U),
      0U, 0U, nullptr, 0U, {}};
  if (out_vb) *out_vb = vb;
  return 0;
}
int32_t CL_STDCALL dev_CreateIndexBuffer(
    void*, uint32_t length, uint32_t, uint32_t, uint32_t, void** out_ib) {
  auto* ib = new VitaD3DIndexBuffer8Shim{
      g_ib8_vt, 0x49423038U, 1, 1U, std::vector<uint8_t>(length > 0 ? length : 4U, 0U)};
  if (out_ib) *out_ib = ib;
  return 0;
}
int32_t CL_STDCALL dev_SetVertexShader(void* self, uint32_t handle) {
  reinterpret_cast<VitaD3DDevice8Shim*>(self)->cur_fvf = handle;
  return 0;
}
int32_t CL_STDCALL dev_SetStreamSource(void* self, uint32_t stream, void* vb, uint32_t stride) {
  if (stream == 0U) {
    auto* dev = reinterpret_cast<VitaD3DDevice8Shim*>(self);
    dev->cur_vb = reinterpret_cast<VitaD3DVertexBuffer8Shim*>(vb);
    dev->cur_stride = stride;
  }
  return 0;
}
int32_t CL_STDCALL dev_SetIndices(void* self, void* ib, uint32_t base_vtx) {
  auto* dev = reinterpret_cast<VitaD3DDevice8Shim*>(self);
  dev->cur_ib = reinterpret_cast<VitaD3DIndexBuffer8Shim*>(ib);
  dev->cur_base_vtx = base_vtx;
  return 0;
}
int32_t CL_STDCALL dev_SetPixelShader(void*, uint32_t handle) {
  (void)CL_PORT_GUARD(handle != 0U, "IDirect3DDevice8::SetPixelShader (non-zero handle)");
  return 0;
}

void cpu_raster_3d_indexed(
    const VitaD3DDevice8Shim* dev, const cl_vita::CLVertex* vbuf, uint32_t avail_v,
    const uint16_t* ibuf, size_t icnt, const float* wvp_override, const float* wm_override,
    bool is_hw_skinned, bool has_diff) {
  if (!should_cpu_raster_frame() || g_cpu_fb.size() != static_cast<size_t>(kDumpW) * kDumpH * 4U ||
      g_cpu_zb.size() != static_cast<size_t>(kDumpW) * kDumpH || !vbuf || !ibuf || icnt < 3U) {
    return;
  }
  struct ScreenV {
    float sx, sy, sz, inv_w;
    float u, v;
    float r, g, b, a;
    bool valid;
  };
  static std::vector<ScreenV> sv;
  sv.resize(avail_v);
  const float* m = wvp_override ? wvp_override : dev->cpu_wvp;
  const float* wm = wm_override ? wm_override : dev->mat_world;

  const float* amb_rgb = (is_hw_skinned && g_cpu_vs_c[6][3] > 0.0f) ? g_cpu_vs_c[6] : g_cpu_ambient_rgb;
  const float mod_scale = (g_cpu_colorop0 == 5U) ? 2.0f : 1.0f;

  for (uint32_t i = 0U; i < avail_v; ++i) {
    const auto& vx = vbuf[i];
    const float cx = vx.x * m[0] + vx.y * m[4] + vx.z * m[8]  + m[12];
    const float cy = vx.x * m[1] + vx.y * m[5] + vx.z * m[9]  + m[13];
    const float cz = vx.x * m[2] + vx.y * m[6] + vx.z * m[10] + m[14];
    const float cw = vx.x * m[3] + vx.y * m[7] + vx.z * m[11] + m[15];
    if (cw <= 0.1f) {
      sv[i].valid = false;
      continue;
    }
    const float iw = 1.0f / cw;
    sv[i].sx = (cx * iw * 0.5f + 0.5f) * static_cast<float>(kDumpW);
    sv[i].sy = (0.5f - cy * iw * 0.5f) * static_cast<float>(kDumpH);
    sv[i].sz = cz * iw;
    sv[i].inv_w = iw;
    sv[i].u = vx.u;
    sv[i].v = vx.v;

    const float vd0 = has_diff ? (static_cast<float>(vx.diffuse_abgr & 0xffU) / 255.0f) : 1.0f;
    const float vd1 = has_diff ? (static_cast<float>((vx.diffuse_abgr >> 8) & 0xffU) / 255.0f) : 1.0f;
    const float vd2 = has_diff ? (static_cast<float>((vx.diffuse_abgr >> 16) & 0xffU) / 255.0f) : 1.0f;
    const float vd3 = has_diff ? (static_cast<float>((vx.diffuse_abgr >> 24) & 0xffU) / 255.0f) : 1.0f;

    float cr = 1.0f, cg = 1.0f, cb = 1.0f, ca = 1.0f;
    if (!g_cpu_lighting && !is_hw_skinned) {
      cr = vd0; cg = vd1; cb = vd2; ca = vd3;
    } else {
      float nx = vx.nx * wm[0] + vx.ny * wm[4] + vx.nz * wm[8];
      float ny = vx.nx * wm[1] + vx.ny * wm[5] + vx.nz * wm[9];
      float nz = vx.nx * wm[2] + vx.ny * wm[6] + vx.nz * wm[10];
      const float nlen = sqrtf(nx * nx + ny * ny + nz * nz);
      if (nlen > 1e-5f) { nx /= nlen; ny /= nlen; nz /= nlen; }
      else { nx = 0.0f; ny = 1.0f; nz = 0.0f; }

      const bool use_vtx_mat = (!is_hw_skinned && g_cpu_colorvertex && has_diff);
      const float md0 = use_vtx_mat ? vd0 : (g_cpu_mat_diffuse[0] * (is_hw_skinned && has_diff ? vd0 : 1.0f));
      const float md1 = use_vtx_mat ? vd1 : (g_cpu_mat_diffuse[1] * (is_hw_skinned && has_diff ? vd1 : 1.0f));
      const float md2 = use_vtx_mat ? vd2 : (g_cpu_mat_diffuse[2] * (is_hw_skinned && has_diff ? vd2 : 1.0f));
      ca = use_vtx_mat ? vd3 : (g_cpu_mat_diffuse[3] * (is_hw_skinned && has_diff ? vd3 : 1.0f));

      const float ma0 = use_vtx_mat ? vd0 : g_cpu_mat_ambient[0];
      const float ma1 = use_vtx_mat ? vd1 : g_cpu_mat_ambient[1];
      const float ma2 = use_vtx_mat ? vd2 : g_cpu_mat_ambient[2];

      float r_acc = amb_rgb[0] * ma0 + (is_hw_skinned ? 0.0f : g_cpu_mat_emissive[0]);
      float g_acc = amb_rgb[1] * ma1 + (is_hw_skinned ? 0.0f : g_cpu_mat_emissive[1]);
      float b_acc = amb_rgb[2] * ma2 + (is_hw_skinned ? 0.0f : g_cpu_mat_emissive[2]);

      if (g_any_light_set) {
        const float wx = vx.x * wm[0] + vx.y * wm[4] + vx.z * wm[8] + wm[12];
        const float wy = vx.x * wm[1] + vx.y * wm[5] + vx.z * wm[9] + wm[13];
        const float wz = vx.x * wm[2] + vx.y * wm[6] + vx.z * wm[10] + wm[14];
        for (int li = 0; li < 8; ++li) {
          if (!g_cpu_light_en[li] || !g_cpu_lights[li].valid) continue;
          const CpuD3DLight8& lt = g_cpu_lights[li];
          float lx, ly, lz;
          if (lt.type == 1U) {
            lx = lt.position[0] - wx; ly = lt.position[1] - wy; lz = lt.position[2] - wz;
          } else {
            lx = -lt.direction[0]; ly = -lt.direction[1]; lz = -lt.direction[2];
          }
          const float llen = sqrtf(lx * lx + ly * ly + lz * lz);
          if (llen > 1e-5f) { lx /= llen; ly /= llen; lz /= llen; }
          float ndotl = nx * lx + ny * ly + nz * lz;
          if (ndotl < 0.0f) ndotl = 0.0f;
          r_acc += ndotl * lt.diffuse[0] * md0 + lt.ambient[0] * ma0;
          g_acc += ndotl * lt.diffuse[1] * md1 + lt.ambient[1] * ma1;
          b_acc += ndotl * lt.diffuse[2] * md2 + lt.ambient[2] * ma2;
        }
      } else {
        const float il = 1.0f / sqrtf(0.35f * 0.35f + 0.85f * 0.85f + 0.35f * 0.35f);
        float ndotl = nx * (-0.35f * il) + ny * (0.85f * il) + nz * (0.35f * il);
        if (ndotl < 0.0f) ndotl = 0.0f;
        r_acc += ndotl * 0.85f * md0;
        g_acc += ndotl * 0.85f * md1;
        b_acc += ndotl * 0.85f * md2;
      }
      cr = r_acc; cg = g_acc; cb = b_acc;
    }

    sv[i].r = (cr < 0.0f) ? 0.0f : ((cr > 1.0f) ? 1.0f : cr);
    sv[i].g = (cg < 0.0f) ? 0.0f : ((cg > 1.0f) ? 1.0f : cg);
    sv[i].b = (cb < 0.0f) ? 0.0f : ((cb > 1.0f) ? 1.0f : cb);
    sv[i].a = (ca < 0.0f) ? 0.0f : ((ca > 1.0f) ? 1.0f : ca);
    sv[i].valid = true;
  }

  const VitaD3DTexture8Shim* tex = g_cpu_tex0;
  const bool has_tex = (tex && tex->tex.valid && !tex->cpu_rgba.empty());
  const uint32_t tw = has_tex ? tex->tex.width : 1U;
  const uint32_t th = has_tex ? tex->tex.height : 1U;
  for (size_t t = 0; t + 2U < icnt; t += 3U) {
    const ScreenV& a = sv[ibuf[t + 0U]];
    const ScreenV& b = sv[ibuf[t + 1U]];
    const ScreenV& c = sv[ibuf[t + 2U]];
    if (!a.valid || !b.valid || !c.valid) continue;
    if ((a.sz < 0.0f && b.sz < 0.0f && c.sz < 0.0f) || (a.sz > 1.0f && b.sz > 1.0f && c.sz > 1.0f)) continue;
    const float area = (b.sx - a.sx) * (c.sy - a.sy) - (b.sy - a.sy) * (c.sx - a.sx);
    if (fabsf(area) < 1e-3f) continue;
    // Mirror D3D8 backface culling (cpu_fb sy flips GL Y, so front-faces with D3DCULL_CW=2 have area < 0)
    if (g_cpu_cullmode == 2U && area > 0.0f) continue;
    if (g_cpu_cullmode == 3U && area < 0.0f) continue;
    const float inv_area = 1.0f / area;

    float fmin_x = a.sx; if (b.sx < fmin_x) fmin_x = b.sx; if (c.sx < fmin_x) fmin_x = c.sx;
    float fmax_x = a.sx; if (b.sx > fmax_x) fmax_x = b.sx; if (c.sx > fmax_x) fmax_x = c.sx;
    float fmin_y = a.sy; if (b.sy < fmin_y) fmin_y = b.sy; if (c.sy < fmin_y) fmin_y = c.sy;
    float fmax_y = a.sy; if (b.sy > fmax_y) fmax_y = b.sy; if (c.sy > fmax_y) fmax_y = c.sy;
    int min_x = static_cast<int>(floorf(fmin_x)); if (min_x < 0) min_x = 0;
    int max_x = static_cast<int>(ceilf(fmax_x));  if (max_x >= static_cast<int>(kDumpW)) max_x = static_cast<int>(kDumpW) - 1;
    int min_y = static_cast<int>(floorf(fmin_y)); if (min_y < 0) min_y = 0;
    int max_y = static_cast<int>(ceilf(fmax_y));  if (max_y >= static_cast<int>(kDumpH)) max_y = static_cast<int>(kDumpH) - 1;
    if (min_x > max_x || min_y > max_y) continue;

    for (int y = min_y; y <= max_y; ++y) {
      const float py = static_cast<float>(y) + 0.5f;
      for (int x = min_x; x <= max_x; ++x) {
        const float px = static_cast<float>(x) + 0.5f;
        const float w0 = ((b.sx - px) * (c.sy - py) - (b.sy - py) * (c.sx - px)) * inv_area;
        const float w1 = ((c.sx - px) * (a.sy - py) - (c.sy - py) * (a.sx - px)) * inv_area;
        const float w2 = 1.0f - w0 - w1;
        if (w0 < -1e-4f || w1 < -1e-4f || w2 < -1e-4f) continue;

        const float z = w0 * a.sz + w1 * b.sz + w2 * c.sz;
        const size_t pi = static_cast<size_t>(y) * kDumpW + static_cast<size_t>(x);
        if (z < 0.0f || z > 1.0f || (g_cpu_zenable && z >= g_cpu_zb[pi])) continue;

        float sr = 1.0f, sg = 1.0f, sb = 1.0f, sa = 1.0f;
        if (has_tex) {
          const float iw_interp = w0 * a.inv_w + w1 * b.inv_w + w2 * c.inv_w;
          const float inv_iw = (iw_interp > 1e-6f) ? (1.0f / iw_interp) : 1.0f;
          float u = (w0 * a.u * a.inv_w + w1 * b.u * b.inv_w + w2 * c.u * c.inv_w) * inv_iw;
          float v = (w0 * a.v * a.inv_w + w1 * b.v * b.inv_w + w2 * c.v * c.inv_w) * inv_iw;
          u -= floorf(u);
          v -= floorf(v);
          uint32_t tx = static_cast<uint32_t>(u * static_cast<float>(tw - 1U));
          uint32_t ty = static_cast<uint32_t>(v * static_cast<float>(th - 1U));
          if (tx >= tw) tx = tw - 1U;
          if (ty >= th) ty = th - 1U;
          const size_t ti = (static_cast<size_t>(ty) * tw + tx) * 4U;
          sr = static_cast<float>(tex->cpu_rgba[ti + 0]) / 255.0f;
          sg = static_cast<float>(tex->cpu_rgba[ti + 1]) / 255.0f;
          sb = static_cast<float>(tex->cpu_rgba[ti + 2]) / 255.0f;
          sa = static_cast<float>(tex->cpu_rgba[ti + 3]) / 255.0f;
        }

        const float vr = w0 * a.r + w1 * b.r + w2 * c.r;
        const float vg = w0 * a.g + w1 * b.g + w2 * c.g;
        const float vb = w0 * a.b + w1 * b.b + w2 * c.b;
        const float va = w0 * a.a + w1 * b.a + w2 * c.a;
        const float alpha = sa * va;
        if (g_cpu_alphatest) {
          if (alpha * 255.0f <= static_cast<float>(g_cpu_alpharef)) continue;
        } else if (g_cpu_alpha_blend && alpha < 0.02f) {
          continue;
        }

        if (g_cpu_zenable && g_cpu_zwriteenable) {
          g_cpu_zb[pi] = z;
        }
        const size_t di = pi * 4U;
        const float r_out = (sr * vr * mod_scale > 1.0f) ? 1.0f : (sr * vr * mod_scale);
        const float g_out = (sg * vg * mod_scale > 1.0f) ? 1.0f : (sg * vg * mod_scale);
        const float b_out = (sb * vb * mod_scale > 1.0f) ? 1.0f : (sb * vb * mod_scale);
        apply_cpu_blend(di, r_out, g_out, b_out, alpha, true);
      }
    }
  }
}

static cl_decomp::VitaVSDeclInfo g_vs_decls[128]{};

const cl_decomp::VitaVSDeclInfo* find_vs_decl(uint32_t handle) {
  if ((handle & 1U) == 0U || handle < 0x8001U) return nullptr;
  const uint32_t idx = (handle - 0x8001U) >> 1;
  return (idx < 128U && g_vs_decls[idx].valid) ? &g_vs_decls[idx] : nullptr;
}

static inline uint32_t argb_to_abgr(uint32_t argb) {
  return cl_decomp::vita_argb_to_abgr(argb);
}

static void convert_dip_skinned(
    cl_vita::CLVertex* __restrict dst, const uint8_t* __restrict vsrc, uint32_t avail_v,
    uint32_t stride, const cl_decomp::VitaVSDeclInfo* vs_decl,
    bool has_norm, uint32_t norm_off, bool has_diff, uint32_t diff_off, bool has_uv, uint32_t uv_off,
    bool has_uv1, uint32_t uv1_off) {
  const uint32_t pos_off = vs_decl->pos_off;
  const uint32_t w_off = vs_decl->w_off;
  const uint32_t idx_off = vs_decl->idx_off;
  uint32_t n_inf = (vs_decl->n_weights >= 1U && vs_decl->n_weights <= 4U)
                       ? static_cast<uint32_t>(vs_decl->n_weights) : 4U;
  while (n_inf > 0U && (w_off + n_inf * 4U > stride || idx_off + n_inf * 4U > stride)) {
    --n_inf;
  }
  const bool use_norm = (has_norm && norm_off + 12U <= stride);
  const bool use_diff = (has_diff && diff_off + 4U <= stride);
  const bool use_uv = (has_uv && uv_off + 8U <= stride);
  const bool use_uv1 = (has_uv1 && uv1_off + 8U <= stride);

  for (uint32_t i = 0U; i < avail_v; ++i) {
    const uint8_t* s = vsrc + static_cast<size_t>(i) * stride;
    float p[3];
    memcpy(p, s + pos_off, 12U);
    float w[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
    float bm3[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
    if (n_inf > 0U) {
      memcpy(w, s + w_off, static_cast<size_t>(n_inf) * 4U);
      memcpy(bm3, s + idx_off, static_cast<size_t>(n_inf) * 4U);
    }
    float nbuf[3] = { 0.0f, 1.0f, 0.0f };
    if (use_norm) memcpy(nbuf, s + norm_off, 12U);
    float sx = 0.0f, sy = 0.0f, sz = 0.0f;
    float nx = 0.0f, ny = 0.0f, nz = 0.0f;
    float wsum = 0.0f;
    const float px = p[0], py = p[1], pz = p[2];
    for (uint32_t k = 0U; k < n_inf; ++k) {
      const float wk = w[k];
      if (!isfinite(wk) || wk <= 0.0f) continue;
      const int r = cl_decomp::vita_sanitize_bone_vec4_index(bm3[k]);
      if (r < 0) continue;
      const float* r0 = g_cpu_vs_c[24 + r + 0];
      const float* r1 = g_cpu_vs_c[24 + r + 1];
      const float* r2 = g_cpu_vs_c[24 + r + 2];
      sx += wk * (px * r0[0] + py * r0[1] + pz * r0[2] + r0[3]);
      sy += wk * (px * r1[0] + py * r1[1] + pz * r1[2] + r1[3]);
      sz += wk * (px * r2[0] + py * r2[1] + pz * r2[2] + r2[3]);
      if (use_norm) {
        nx += wk * (nbuf[0] * r0[0] + nbuf[1] * r0[1] + nbuf[2] * r0[2]);
        ny += wk * (nbuf[0] * r1[0] + nbuf[1] * r1[1] + nbuf[2] * r1[2]);
        nz += wk * (nbuf[0] * r2[0] + nbuf[1] * r2[1] + nbuf[2] * r2[2]);
      }
      wsum += wk;
    }
    if (!isfinite(wsum) || wsum <= 1e-5f) {
      sx = px; sy = py; sz = pz;
      if (use_norm) { nx = nbuf[0]; ny = nbuf[1]; nz = nbuf[2]; }
    } else if (fabsf(wsum - 1.0f) > 1e-4f) {
      const float inv = 1.0f / wsum;
      sx *= inv; sy *= inv; sz *= inv;
      if (use_norm) { nx *= inv; ny *= inv; nz *= inv; }
    }
    dst[i].x = sx; dst[i].y = sy; dst[i].z = sz;
    if (use_norm) {
      dst[i].nx = nx; dst[i].ny = ny; dst[i].nz = nz;
    } else {
      dst[i].nx = 0.0f; dst[i].ny = 1.0f; dst[i].nz = 0.0f;
    }
    if (use_diff) {
      uint32_t argb = 0xffffffffU;
      memcpy(&argb, s + diff_off, 4U);
      dst[i].diffuse_abgr = argb_to_abgr(argb);
    } else {
      dst[i].diffuse_abgr = 0xffffffffU;
    }
    if (use_uv) {
      float uv[2];
      memcpy(uv, s + uv_off, 8U);
      dst[i].u = uv[0]; dst[i].v = uv[1];
    } else {
      dst[i].u = 0.0f; dst[i].v = 0.0f;
    }
    if (use_uv1) {
      float uv1[2];
      memcpy(uv1, s + uv1_off, 8U);
      dst[i].u1 = uv1[0]; dst[i].v1 = uv1[1];
    } else {
      dst[i].u1 = dst[i].u; dst[i].v1 = dst[i].v;
    }
  }
}

static void convert_dip_unskinned(
    cl_vita::CLVertex* __restrict dst, const uint8_t* __restrict vsrc, uint32_t avail_v,
    uint32_t stride, bool has_norm, uint32_t norm_off, bool has_diff, uint32_t diff_off,
    bool has_uv, uint32_t uv_off, bool has_uv1, uint32_t uv1_off) {
  cl_decomp::convert_dip_unskinned_to_gpu(
      dst, vsrc, avail_v, stride, has_norm, norm_off, has_diff, diff_off,
      has_uv, uv_off, has_uv1, uv1_off);
}

int32_t CL_STDCALL dev_DrawIndexedPrimitive(
    void* self, uint32_t prim_type, uint32_t min_idx, uint32_t num_verts,
    uint32_t start_idx, uint32_t prim_cnt) {
  (void)min_idx;
  (void)num_verts;
  auto* dev = reinterpret_cast<VitaD3DDevice8Shim*>(self);
  if (!dev->cur_vb || !dev->cur_ib || prim_cnt == 0U) return 0;
  if (dev->cur_vb->magic != 0x56423038U || dev->cur_ib->magic != 0x49423038U) {
    sceClibPrintf("[CL-3D-ERR] bad VB/IB ptr: vb=%p(0x%08x) ib=%p(0x%08x) prim=%u\n",
                  static_cast<void*>(dev->cur_vb), dev->cur_vb->magic,
                  static_cast<void*>(dev->cur_ib), dev->cur_ib->magic,
                  static_cast<unsigned>(prim_cnt));
    return 0;
  }
  flush_2d_batch();
  const bool timing = perf_detail_timing_enabled();
  const uint64_t draw_t0 = timing ? sceKernelGetProcessTimeWide() : 0ULL;
  const cl_decomp::VitaVSDeclInfo* vs_decl = find_vs_decl(dev->cur_fvf);
  const uint32_t fvf = (dev->cur_vb->fvf != 0U)
      ? dev->cur_vb->fvf
      : ((dev->cur_fvf != 0U && (dev->cur_fvf & 1U) == 0U && !vs_decl) ? dev->cur_fvf : 0x112U);
  const uint32_t stride = (dev->cur_stride != 0U) ? dev->cur_stride : fvf_vertex_stride(fvf);
  if (CL_PORT_GUARD(stride == 0U, "indexed draw has zero vertex stride")) return 0;
  if (CL_PORT_GUARD(!cl_decomp::CL_DrawIndexBounds(
          reinterpret_cast<const uint16_t*>(dev->cur_ib->data.data()), dev->cur_ib->data.size(),
          dev->cur_vb->data.size(), stride, prim_type, prim_cnt, start_idx, dev->cur_base_vtx),
          "indexed draw exceeds VB/IB bounds or uint16 index range")) {
    sceClibPrintf("[CL-BOUNDS] type=%u prim=%u start=%u base=%u vb=%u ib=%u stride=%u\n",
                  prim_type, prim_cnt, start_idx, dev->cur_base_vtx,
                  static_cast<unsigned>(dev->cur_vb->data.size()),
                  static_cast<unsigned>(dev->cur_ib->data.size()), stride);
    return 0;
  }
  const uint32_t avail_v = static_cast<uint32_t>(dev->cur_vb->data.size() / stride);
  const uint32_t avail_i = static_cast<uint32_t>(dev->cur_ib->data.size() / sizeof(uint16_t));
  if (avail_v == 0U || start_idx >= avail_i) return 0;

  const cl_decomp::VitaFvfLayout fvf_l = cl_decomp::vita_parse_fvf_layout(fvf);
  bool has_norm = fvf_l.has_norm;
  uint32_t norm_off = fvf_l.norm_off;
  bool has_diff = fvf_l.has_diff;
  uint32_t diff_off = fvf_l.diff_off;
  bool has_uv = fvf_l.has_uv;
  uint32_t uv_off = fvf_l.uv_off;
  bool has_uv1 = fvf_l.has_uv1;
  uint32_t uv1_off = fvf_l.uv1_off;

  const uint32_t n_inf = (vs_decl && vs_decl->n_weights >= 1U && vs_decl->n_weights <= 4U)
                             ? static_cast<uint32_t>(vs_decl->n_weights) : 4U;
  const bool is_hw_skinned = (vs_decl && vs_decl->skinned &&
                              vs_decl->pos_off + 12U <= stride &&
                              vs_decl->w_off + n_inf * 4U <= stride &&
                              vs_decl->idx_off + n_inf * 4U <= stride);
  if (vs_decl) {
    has_norm = vs_decl->has_norm;
    norm_off = vs_decl->norm_off;
    has_diff = vs_decl->has_diff;
    diff_off = vs_decl->diff_off;
    has_uv = vs_decl->has_uv;
    uv_off = vs_decl->uv_off;
    has_uv1 = vs_decl->has_uv1;
    uv1_off = vs_decl->uv1_off;
  }

  // Upload/set VS constants & lighting env first (needed for both static GPU cache and dynamic path)
  g_2d_const_active = false;
  const float emissive_avg = (g_cpu_mat_emissive[0] + g_cpu_mat_emissive[1] + g_cpu_mat_emissive[2]) / 3.0f;
  const bool cv_mat = (!is_hw_skinned && g_cpu_colorvertex && has_diff);
  bool use_vtx_diff = false;
  bool use_vtx_amb = false;
  bool use_vtx_emis = false;
  if (!is_hw_skinned) {
    g_ff_state.resolve_material_sources(has_diff, false, use_vtx_diff, use_vtx_amb, use_vtx_emis);
  }
  cl_vita::d3d8_set_material_sources(use_vtx_diff, use_vtx_amb, use_vtx_emis);
  set_hw_color_scale(g_ff_state.stage0_color_scale());
  cl_vita::d3d8_set_s0_mode(g_ff_state.resolve_stage0_vs_mode());
  const bool is_env_shader =
      (dev->cur_fvf != 0U) &&
      (dev->cur_fvf == cl_globals::g_D3DShader88b0[0] ||
       dev->cur_fvf == cl_globals::g_D3DShader88b0[1]);
  if (vs_decl) {
    if (g_vs_c_synced_dirty) {
      for (int r = 0; r < 4; ++r) {
        for (int c = 0; c < 4; ++c) {
          g_cached_vs_vp[c * 4 + r] = g_cpu_vs_c[16 + r][c];
        }
      }
      cl_vita::d3d8_set_vs_constant(4, g_cpu_vs_c[4], 1);
      cl_vita::d3d8_set_vs_constant(8, g_cpu_vs_c[8], 1);
      cl_vita::d3d8_set_vs_constant(9, g_cpu_vs_c[9], 1);
      g_hw_light_dirty = true;
      cl_vita::d3d8_set_vs_constant(16, g_cached_vs_vp, 4);
      g_vs_c_synced_dirty = false;
    }
    uint32_t c6w = 0U;
    memcpy(&c6w, &g_cpu_vs_c[6][3], 4U);
    const float* amb = (is_hw_skinned && c6w != 0U) ? g_cpu_vs_c[6] : g_cpu_ambient_rgb;
    if (is_env_shader) {
      // kVS_g_D3DShader88b0 is unlit (mov oD0.xyzw, c04) and generates sphere-map UVs from c20..c22 & c12..c13.
      cl_vita::d3d8_set_lighting_env(amb, 0.0f, false, false);
    } else {
      cl_vita::d3d8_set_lighting_env(amb, is_hw_skinned ? 0.0f : emissive_avg,
                                     is_hw_skinned ? true : g_cpu_lighting, cv_mat);
    }
  } else {
    ensure_cpu_wvp(dev);
    cl_vita::d3d8_set_vs_constant(4, g_cpu_mat_diffuse, 1);
    sync_hw_primary_light();
    cl_vita::d3d8_set_vs_constant(16, dev->cpu_wvp, 4);
    cl_vita::d3d8_set_lighting_env(g_cpu_ambient_rgb, emissive_avg, g_cpu_lighting, cv_mat);
    g_vs_c_synced_dirty = true;
  }
  g_rs_cache_valid[0x89U] = false;
  g_rs_cache_valid[0x8dU] = false;

  VitaD3DVertexBuffer8Shim* vb = dev->cur_vb;
  VitaD3DIndexBuffer8Shim* ib = dev->cur_ib;
  if (vb->last_seen_gen == vb->gen && vb->last_seen_ib == ib && vb->last_seen_ib_gen == ib->gen) {
    if (vb->stable_draws < 16U) ++vb->stable_draws;
  } else {
    vb->last_seen_gen = vb->gen;
    vb->last_seen_ib = ib;
    vb->last_seen_ib_gen = ib->gen;
    vb->stable_draws = 1U;
  }

  // Both static unskinned stage meshes AND GPU-skinned character/enemy meshes have unmodified VBs
  // and can live permanently in VRAM VBO/IBO objects (skip for dynamic env-map UV shaders).
  const bool is_static_unmodified =
      !is_env_shader && ((vb->gen <= 1U && ib->gen <= 1U) || vb->stable_draws >= 4U);
  const bool want_cpu_rast = should_cpu_raster_frame();
  if (is_static_unmodified && !want_cpu_rast) {
    for (size_t ci = 0; ci < vb->cached_draws.size(); ++ci) {
      StaticGpuCacheEntry& e = vb->cached_draws[ci];
      if (e.ib == ib && e.vb_gen == vb->gen && e.ib_gen == ib->gen &&
          e.prim_type == prim_type && e.start_idx == start_idx &&
          e.prim_cnt == prim_cnt && e.base_vtx == dev->cur_base_vtx &&
          e.stride == stride && e.fvf == fvf && e.vs_handle == dev->cur_fvf &&
          e.has_diff == has_diff && e.is_skinned == is_hw_skinned) {
        e.last_used_seq = ++g_static_cache_use_seq;
        cl_vita::d3d8_draw_static_mesh(e.gpu, e.has_diff);
        ++g_opt_vbo_hits;
        ++g_auto_dip_cnt;
        ++g_perf_frame_dip;
        g_perf_frame_tris += prim_cnt;
        g_perf_frame_verts += (num_verts > 0U && num_verts <= avail_v) ? num_verts : avail_v;
        if (timing) g_perf_frame_draw_us += (sceKernelGetProcessTimeWide() - draw_t0);
        return 0;
      }
    }
  }

  const uint16_t* isrc = reinterpret_cast<const uint16_t*>(ib->data.data());
  uint32_t ibuf_cnt = 0U;
  if (prim_type == 4U) {
    ibuf_cnt = prim_cnt * 3U;
    if (start_idx + ibuf_cnt > avail_i) return 0;
  } else if (prim_type == 5U) {
    if (start_idx + prim_cnt + 2U > avail_i) return 0;
    ibuf_cnt = prim_cnt * 3U;
  } else {
    return 0;
  }

  uint16_t* ibuf = g_ibuf_scratch.ensure(ibuf_cnt);
  if (!ibuf) return 0;

  const uint32_t base_vtx = dev->cur_base_vtx;
  uint32_t min_ref_idx = UINT32_MAX;
  uint32_t max_ref_idx = 0U;
  const uint16_t* s = isrc + start_idx;
  if (prim_type == 4U) {
    for (uint32_t i = 0U; i < ibuf_cnt; ++i) {
      const uint32_t raw = static_cast<uint32_t>(s[i]) + base_vtx;
      const uint32_t c = (raw < avail_v) ? raw : 0U;
      ibuf[i] = static_cast<uint16_t>(c);
      if (c < min_ref_idx) min_ref_idx = c;
      if (c > max_ref_idx) max_ref_idx = c;
    }
  } else {
    for (uint32_t i = 0U; i < prim_cnt; ++i) {
      const uint32_t r0 = static_cast<uint32_t>(s[i + 0U]) + base_vtx;
      const uint32_t r1 = static_cast<uint32_t>(s[i + ((i & 1U) ? 2U : 1U)]) + base_vtx;
      const uint32_t r2 = static_cast<uint32_t>(s[i + ((i & 1U) ? 1U : 2U)]) + base_vtx;
      const uint32_t c0 = (r0 < avail_v) ? r0 : 0U;
      const uint32_t c1 = (r1 < avail_v) ? r1 : 0U;
      const uint32_t c2 = (r2 < avail_v) ? r2 : 0U;
      ibuf[i * 3U + 0U] = static_cast<uint16_t>(c0);
      ibuf[i * 3U + 1U] = static_cast<uint16_t>(c1);
      ibuf[i * 3U + 2U] = static_cast<uint16_t>(c2);
      if (c0 < min_ref_idx) min_ref_idx = c0;
      if (c1 < min_ref_idx) min_ref_idx = c1;
      if (c2 < min_ref_idx) min_ref_idx = c2;
      if (c0 > max_ref_idx) max_ref_idx = c0;
      if (c1 > max_ref_idx) max_ref_idx = c1;
      if (c2 > max_ref_idx) max_ref_idx = c2;
    }
  }

  if (min_ref_idx > max_ref_idx || max_ref_idx >= avail_v) return 0;
  const uint32_t v_base = min_ref_idx;
  const uint32_t used_cnt = max_ref_idx - min_ref_idx + 1U;
  if (v_base > 0U) {
    for (uint32_t i = 0U; i < ibuf_cnt; ++i) {
      ibuf[i] = static_cast<uint16_t>(ibuf[i] - v_base);
    }
  }

  const uint8_t* vsrc = vb->data.data() + static_cast<size_t>(v_base) * stride;
  if (is_hw_skinned && !want_cpu_rast && !is_env_shader) {
    cl_vita::CLSkinnedVertex* svbuf = g_skinvbuf_scratch.ensure(used_cnt);
    if (!svbuf) return 0;
    const uint64_t skin_t0 = timing ? sceKernelGetProcessTimeWide() : 0ULL;
    const uint32_t max_bone_vec4 = cl_decomp::convert_dip_skinned_to_gpu(
        svbuf, vsrc, used_cnt, stride, vs_decl,
        has_norm, norm_off, has_diff, diff_off, has_uv, uv_off, has_uv1, uv1_off);
    if (timing) g_perf_frame_skin_us += (sceKernelGetProcessTimeWide() - skin_t0);

    bool drew_static = false;
    if (is_static_unmodified) {
      ensure_static_mesh_vram_budget();
      if (g_total_static_gpu_meshes < 1024U) {
        cl_vita::CLStaticMeshGPU gpu = cl_vita::d3d8_upload_static_skinned_mesh(
            svbuf, used_cnt, ibuf, ibuf_cnt, max_bone_vec4);
        if (gpu.valid) {
          StaticGpuCacheEntry entry{
            vb, ib, vb->gen, ib->gen,
            prim_type, start_idx, prim_cnt, base_vtx, stride, fvf, dev->cur_fvf, has_diff, true,
            ++g_static_cache_use_seq, gpu
          };
          vb->cached_draws.push_back(entry);
          register_vb_cache(vb);
          ++g_total_static_gpu_meshes;
          ++g_opt_vbo_uploads;
          cl_vita::d3d8_draw_static_mesh(gpu, has_diff);
          drew_static = true;
        }
      }
    }
    if (!drew_static) {
      cl_vita::d3d8_draw_skinned_triangles(svbuf, used_cnt, ibuf, ibuf_cnt, has_diff, max_bone_vec4);
    }
    ++g_auto_dip_cnt;
    ++g_perf_frame_dip;
    g_perf_frame_tris += prim_cnt;
    g_perf_frame_verts += used_cnt;
    if (timing) g_perf_frame_draw_us += (sceKernelGetProcessTimeWide() - draw_t0);
    return 0;
  }

  cl_vita::CLVertex* vbuf = g_vbuf_scratch.ensure(used_cnt);
  if (!vbuf) return 0;

  const uint64_t skin_t0 = timing ? sceKernelGetProcessTimeWide() : 0ULL;
  if (is_hw_skinned) {
    convert_dip_skinned(vbuf, vsrc, used_cnt, stride, vs_decl, has_norm, norm_off, has_diff, diff_off, has_uv, uv_off, has_uv1, uv1_off);
  } else {
    convert_dip_unskinned(vbuf, vsrc, used_cnt, stride, has_norm, norm_off, has_diff, diff_off, has_uv, uv_off, has_uv1, uv1_off);
  }
  if (is_env_shader) {
    // kVS_g_D3DShader88b0: m3x3 r0, v1/r10, c20; mov r0.w, 1.0; m4x4 oT0.xy, r0, c12
    const float* c12 = g_cpu_vs_c[12];
    const float* c13 = g_cpu_vs_c[13];
    const float* c20 = g_cpu_vs_c[20];
    const float* c21 = g_cpu_vs_c[21];
    const float* c22 = g_cpu_vs_c[22];
    for (uint32_t i = 0U; i < used_cnt; ++i) {
      cl_vita::CLVertex& v = vbuf[i];
      const float rx = v.nx * c20[0] + v.ny * c20[1] + v.nz * c20[2];
      const float ry = v.nx * c21[0] + v.ny * c21[1] + v.nz * c21[2];
      const float rz = v.nx * c22[0] + v.ny * c22[1] + v.nz * c22[2];
      v.u = rx * c12[0] + ry * c12[1] + rz * c12[2] + c12[3];
      v.v = rx * c13[0] + ry * c13[1] + rz * c13[2] + c13[3];
    }
  }
  if (timing) g_perf_frame_skin_us += (sceKernelGetProcessTimeWide() - skin_t0);

  bool drew_static = false;
  if (is_static_unmodified && !is_hw_skinned) {
    ensure_static_mesh_vram_budget();
    if (g_total_static_gpu_meshes < 1024U) {
      cl_vita::CLStaticMeshGPU gpu = cl_vita::d3d8_upload_static_mesh(
          vbuf, used_cnt, ibuf, ibuf_cnt);
      if (gpu.valid) {
        StaticGpuCacheEntry entry{
          vb, ib, vb->gen, ib->gen,
          prim_type, start_idx, prim_cnt, base_vtx, stride, fvf, dev->cur_fvf, has_diff, false,
          ++g_static_cache_use_seq, gpu
        };
        vb->cached_draws.push_back(entry);
        register_vb_cache(vb);
        ++g_total_static_gpu_meshes;
        ++g_opt_vbo_uploads;
        cl_vita::d3d8_draw_static_mesh(gpu, has_diff);
        drew_static = true;
      }
    }
  }
  if (!drew_static) {
    cl_vita::d3d8_draw_indexed_triangles(
        vbuf, used_cnt, ibuf, ibuf_cnt, has_diff);
  }
  ++g_auto_dip_cnt;
  ++g_perf_frame_dip;
  g_perf_frame_tris += prim_cnt;
  g_perf_frame_verts += used_cnt;
  if (timing) g_perf_frame_draw_us += (sceKernelGetProcessTimeWide() - draw_t0);

  if (want_cpu_rast) {
    float vs_vp[16]{};
    static const float id_mat[16] = {1,0,0,0, 0,1,0,0, 0,0,1,0, 0,0,0,1};
    const float* wvp_ovr = nullptr;
    const float* wm_ovr = nullptr;
    if (vs_decl) {
      for (int r = 0; r < 4; ++r) {
        for (int c = 0; c < 4; ++c) {
          vs_vp[c * 4 + r] = g_cpu_vs_c[16 + r][c];
        }
      }
      wvp_ovr = vs_vp;
      if (is_hw_skinned) wm_ovr = id_mat;
    }
    cpu_raster_3d_indexed(dev, vbuf, used_cnt, ibuf, ibuf_cnt,
                          wvp_ovr, wm_ovr, is_hw_skinned, has_diff);
  }
  return 0;
}

int32_t CL_STDCALL dev_DrawPrimitiveUP(
    void* self, uint32_t prim_type, uint32_t prim_count, const void* verts_ptr, uint32_t stride) {
  auto* dev = reinterpret_cast<VitaD3DDevice8Shim*>(self);
  const bool is_2d = (dev->cur_fvf == 0x1c4U && stride >= 32U);
  const bool is_3d_t1 = (dev->cur_fvf == 0x1d2U && stride >= 40U);
  const bool is_3d_t2 = (dev->cur_fvf == 0x1c2U && stride >= 28U);
  const bool is_3d_n_t1 = (dev->cur_fvf == 0x112U && stride >= 32U);
  static uint32_t s_diag_bad_logs = 0U;
  static uint32_t s_diag_up_logs = 0U;
  static uint32_t s_diag_max_prim = 0U;
  if (!verts_ptr || prim_count == 0U || (!is_2d && !is_3d_t1 && !is_3d_t2 && !is_3d_n_t1)) {
    if (prim_count != 0U && s_diag_bad_logs < 8U) {
      ++s_diag_bad_logs;
      sceClibPrintf("[CL-DRAW-UP] ignored fvf=0x%x type=%u prim=%u stride=%u ptr=%p\n",
                    static_cast<unsigned>(dev->cur_fvf), static_cast<unsigned>(prim_type),
                    static_cast<unsigned>(prim_count), static_cast<unsigned>(stride), verts_ptr);
    }
    return 0;
  }

  uint32_t v_count = 0U;
  if (prim_type == 4U) {
    if (prim_count > 21845U) {
      if (s_diag_bad_logs < 8U) {
        ++s_diag_bad_logs;
        sceClibPrintf("[CL-DRAW-UP] clamp tri-list prim=%u -> 21845 (fvf=0x%x stride=%u)\n",
                      static_cast<unsigned>(prim_count), static_cast<unsigned>(dev->cur_fvf),
                      static_cast<unsigned>(stride));
      }
      prim_count = 21845U;
    }
    v_count = prim_count * 3U;
  } else if (prim_type == 5U || prim_type == 6U) {
    if (prim_count > 65533U) {
      if (s_diag_bad_logs < 8U) {
        ++s_diag_bad_logs;
        sceClibPrintf("[CL-DRAW-UP] clamp strip/fan prim=%u -> 65533 (fvf=0x%x type=%u stride=%u)\n",
                      static_cast<unsigned>(prim_count), static_cast<unsigned>(dev->cur_fvf),
                      static_cast<unsigned>(prim_type), static_cast<unsigned>(stride));
      }
      prim_count = 65533U;
    }
    v_count = prim_count + 2U;
  } else if (prim_type == 2U) { // D3DPT_LINELIST
    if (prim_count > 32767U) prim_count = 32767U;
    v_count = prim_count * 2U;
  } else if (prim_type == 3U) { // D3DPT_LINESTRIP
    if (prim_count > 65534U) prim_count = 65534U;
    v_count = prim_count + 1U;
  } else {
    if (s_diag_bad_logs < 8U) {
      ++s_diag_bad_logs;
      sceClibPrintf("[CL-DRAW-UP] unsupported type=%u prim=%u fvf=0x%x stride=%u\n",
                    static_cast<unsigned>(prim_type), static_cast<unsigned>(prim_count),
                    static_cast<unsigned>(dev->cur_fvf), static_cast<unsigned>(stride));
    }
    return 0;
  }
  if (prim_count > s_diag_max_prim && s_diag_up_logs < 12U) {
    s_diag_max_prim = prim_count;
    ++s_diag_up_logs;
    SceKernelFreeMemorySizeInfo fmem{};
    fmem.size = sizeof(fmem);
    sceKernelGetFreeMemorySize(&fmem);
    const struct mallinfo mi = mallinfo();
    sceClibPrintf("[CL-DRAW-UP] peak fvf=0x%x type=%u prim=%u vc=%u stride=%u "
                  "heap(used=%d free=%d) phycont=%d vgl(vram=%u ram=%u)\n",
                  static_cast<unsigned>(dev->cur_fvf), static_cast<unsigned>(prim_type),
                  static_cast<unsigned>(prim_count), static_cast<unsigned>(v_count),
                  static_cast<unsigned>(stride), mi.uordblks, mi.fordblks, fmem.size_phycont,
                  static_cast<unsigned>(vglMemFree(VGL_MEM_VRAM)),
                  static_cast<unsigned>(vglMemFree(VGL_MEM_RAM)));
  }

  const bool timing = perf_detail_timing_enabled();
  const uint64_t up_t0 = timing ? sceKernelGetProcessTimeWide() : 0ULL;
  const bool has_diff = !is_3d_n_t1;
  const bool want_cpu_rast = should_cpu_raster_frame();
  const bool dump_en = check_dump_enabled();
  const bool auto_2d_rast = (is_2d && check_auto_step1_enabled() && want_cpu_rast &&
                             g_auto_dumped_fx && (!g_auto_dumped_hud || !g_auto_dumped_pause));
  const bool need_cpu_ibuf = (!is_2d && want_cpu_rast) || (is_2d && (dump_en || auto_2d_rast));

  const uint8_t* __restrict src = reinterpret_cast<const uint8_t*>(verts_ptr);

  // Batch consecutive 2D UI/HUD/font quads into one GL_TRIANGLES submission until state/texture changes.
  if (is_2d && !need_cpu_ibuf && prim_type >= 4U && prim_type <= 6U) {
    const uint32_t tri_vcount = prim_count * 3U;
    if (tri_vcount <= kMax2DBatchVerts) {
      const uint32_t sw_u = cl_globals::g_ScreenW ? cl_globals::g_ScreenW : 960U;
      const uint32_t sh_u = cl_globals::g_ScreenH ? cl_globals::g_ScreenH : 544U;
      if (!g_2d_const_active || g_2d_cached_w != sw_u || g_2d_cached_h != sh_u) {
        flush_2d_batch();
        const float w = static_cast<float>(sw_u);
        const float h = static_cast<float>(sh_u);
        const float ortho[16] = {
            2.0f / w, 0.0f,      0.0f, 0.0f,
            0.0f,    -2.0f / h,  0.0f, 0.0f,
            0.0f,     0.0f,      1.0f, 0.0f,
           -1.0f,     1.0f,      0.0f, 1.0f,
        };
        const float c04[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
        const float c08[4] = { 0.0f, 1.0f, 0.0f, 0.0f };
        const float c09[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
        cl_vita::d3d8_set_vs_constant(4, c04, 1);
        cl_vita::d3d8_set_vs_constant(8, c08, 1);
        cl_vita::d3d8_set_vs_constant(9, c09, 1);
        g_hw_light_dirty = true;
        cl_vita::d3d8_set_vs_constant(16, ortho, 4);
        set_hw_color_scale(1.0f);
        cl_vita::d3d8_set_lighting_env(nullptr, 0.0f, false, false);
  cl_vita::d3d8_set_material_sources(false, false, false);
  cl_vita::d3d8_set_s0_mode(g_ff_state.resolve_stage0_vs_mode());
        cl_vita::d3d8_set_render_state(cl_vita::CL_RS_FOGENABLE, 0U);
        cl_vita::d3d8_set_render_state(cl_vita::CL_RS_CULLMODE, 1U);
        g_rs_cache_valid[cl_vita::CL_RS_FOGENABLE] = true;
        g_rs_cache_vals[cl_vita::CL_RS_FOGENABLE] = 0U;
        g_rs_cache_valid[cl_vita::CL_RS_CULLMODE] = true;
        g_rs_cache_vals[cl_vita::CL_RS_CULLMODE] = 1U;
        g_rs_cache_valid[0x89U] = true;
        g_rs_cache_vals[0x89U] = 0U;
        g_rs_cache_valid[0x8dU] = true;
        g_rs_cache_vals[0x8dU] = 0U;
        g_vs_c_synced_dirty = true;
        g_2d_cached_w = sw_u;
        g_2d_cached_h = sh_u;
        g_2d_const_active = true;
      }
      if (g_2d_batch_vcount + tri_vcount > kMax2DBatchVerts) {
        flush_2d_batch();
      }
      if (CL_PORT_GUARD(!cl_decomp::CL_Append2DBatchFits(g_2d_batch_vcount, tri_vcount, kMax2DBatchVerts),
                        "2D batch append exceeds allocation")) return 0;
      cl_vita::CLVertex* __restrict dst = g_2d_batch_verts + g_2d_batch_vcount;
      if (prim_type == 4U) {
        for (uint32_t i = 0U; i < v_count; ++i) {
          load_2d_vert(dst[i], src + static_cast<size_t>(i) * stride);
        }
      } else if (prim_type == 5U) {
        for (uint32_t i = 0U; i < prim_count; ++i) {
          const uint32_t i1 = i + ((i & 1U) ? 2U : 1U);
          const uint32_t i2 = i + ((i & 1U) ? 1U : 2U);
          load_2d_vert(dst[i * 3U + 0U], src + static_cast<size_t>(i) * stride);
          load_2d_vert(dst[i * 3U + 1U], src + static_cast<size_t>(i1) * stride);
          load_2d_vert(dst[i * 3U + 2U], src + static_cast<size_t>(i2) * stride);
        }
      } else {
        cl_vita::CLVertex v0{};
        load_2d_vert(v0, src);
        for (uint32_t i = 0U; i < prim_count; ++i) {
          dst[i * 3U + 0U] = v0;
          load_2d_vert(dst[i * 3U + 1U], src + static_cast<size_t>(i + 1U) * stride);
          load_2d_vert(dst[i * 3U + 2U], src + static_cast<size_t>(i + 2U) * stride);
        }
      }
      g_2d_batch_vcount += tri_vcount;
      if (timing) g_perf_frame_draw_us += (sceKernelGetProcessTimeWide() - up_t0);
      return 0;
    }
  }

  flush_2d_batch();
  cl_vita::CLVertex* vbuf = g_vbuf_scratch.ensure(v_count);
  if (!vbuf) return 0;

  if (is_2d) {
    for (uint32_t i = 0U; i < v_count; ++i) {
      load_2d_vert(vbuf[i], src + static_cast<size_t>(i) * stride);
    }
  } else if (is_3d_n_t1) {
    for (uint32_t i = 0U; i < v_count; ++i) {
      const float* fp = reinterpret_cast<const float*>(src + static_cast<size_t>(i) * stride);
      vbuf[i].x = fp[0]; vbuf[i].y = fp[1]; vbuf[i].z = fp[2];
      vbuf[i].nx = fp[3]; vbuf[i].ny = fp[4]; vbuf[i].nz = fp[5];
      vbuf[i].diffuse_abgr = 0xffffffffU;
      vbuf[i].u = fp[6]; vbuf[i].v = fp[7];
      vbuf[i].u1 = fp[6]; vbuf[i].v1 = fp[7];
    }
  } else if (is_3d_t1) {
    for (uint32_t i = 0U; i < v_count; ++i) {
      const uint8_t* s = src + static_cast<size_t>(i) * stride;
      const float* fp = reinterpret_cast<const float*>(s);
      vbuf[i].x = fp[0]; vbuf[i].y = fp[1]; vbuf[i].z = fp[2];
      vbuf[i].nx = fp[3]; vbuf[i].ny = fp[4]; vbuf[i].nz = fp[5];
      vbuf[i].diffuse_abgr = argb_to_abgr(*reinterpret_cast<const uint32_t*>(s + 0x18U));
      const float* uv = reinterpret_cast<const float*>(s + 0x20U);
      vbuf[i].u = uv[0]; vbuf[i].v = uv[1];
      vbuf[i].u1 = uv[0]; vbuf[i].v1 = uv[1];
    }
  } else { // is_3d_t2
    for (uint32_t i = 0U; i < v_count; ++i) {
      const uint8_t* s = src + static_cast<size_t>(i) * stride;
      const float* fp = reinterpret_cast<const float*>(s);
      vbuf[i].x = fp[0]; vbuf[i].y = fp[1]; vbuf[i].z = fp[2];
      vbuf[i].nx = 0.0f; vbuf[i].ny = 1.0f; vbuf[i].nz = 0.0f;
      vbuf[i].diffuse_abgr = argb_to_abgr(*reinterpret_cast<const uint32_t*>(s + 0x0cU));
      const float* uv = reinterpret_cast<const float*>(s + 0x14U);
      vbuf[i].u = uv[0]; vbuf[i].v = uv[1];
      vbuf[i].u1 = uv[0]; vbuf[i].v1 = uv[1];
    }
  }

  uint16_t* ibuf = nullptr;
  uint32_t idx_cnt = 0U;
  if (need_cpu_ibuf && prim_type >= 4U) {
    idx_cnt = (prim_type == 4U) ? v_count : (prim_count * 3U);
    ibuf = g_ibuf_scratch.ensure(idx_cnt);
    if (ibuf) {
      if (prim_type == 4U) {
        for (uint32_t i = 0U; i < v_count; ++i) ibuf[i] = static_cast<uint16_t>(i);
      } else if (prim_type == 5U) {
        for (uint32_t i = 0U; i < prim_count; ++i) {
          ibuf[i * 3U + 0U] = static_cast<uint16_t>(i);
          ibuf[i * 3U + 1U] = static_cast<uint16_t>(i + ((i & 1U) ? 2U : 1U));
          ibuf[i * 3U + 2U] = static_cast<uint16_t>(i + ((i & 1U) ? 1U : 2U));
        }
      } else {
        for (uint32_t i = 0U; i < prim_count; ++i) {
          ibuf[i * 3U + 0U] = 0U;
          ibuf[i * 3U + 1U] = static_cast<uint16_t>(i + 1U);
          ibuf[i * 3U + 2U] = static_cast<uint16_t>(i + 2U);
        }
      }
    }
  }

  if (is_2d) {
    const uint32_t sw_u = cl_globals::g_ScreenW ? cl_globals::g_ScreenW : 960U;
    const uint32_t sh_u = cl_globals::g_ScreenH ? cl_globals::g_ScreenH : 544U;
    if (!g_2d_const_active || g_2d_cached_w != sw_u || g_2d_cached_h != sh_u) {
      const float w = static_cast<float>(sw_u);
      const float h = static_cast<float>(sh_u);
      const float ortho[16] = {
          2.0f / w, 0.0f,      0.0f, 0.0f,
          0.0f,    -2.0f / h,  0.0f, 0.0f,
          0.0f,     0.0f,      1.0f, 0.0f,
         -1.0f,     1.0f,      0.0f, 1.0f,
      };
      const float c04[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
      const float c08[4] = { 0.0f, 1.0f, 0.0f, 0.0f };
      const float c09[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
      cl_vita::d3d8_set_vs_constant(4, c04, 1);
      cl_vita::d3d8_set_vs_constant(8, c08, 1);
      cl_vita::d3d8_set_vs_constant(9, c09, 1);
      g_hw_light_dirty = true;
      cl_vita::d3d8_set_vs_constant(16, ortho, 4);
      set_hw_color_scale(1.0f);
      cl_vita::d3d8_set_lighting_env(nullptr, 0.0f, false, false);
  cl_vita::d3d8_set_material_sources(false, false, false);
  cl_vita::d3d8_set_s0_mode(g_ff_state.resolve_stage0_vs_mode());
      cl_vita::d3d8_set_render_state(cl_vita::CL_RS_FOGENABLE, 0U);
      cl_vita::d3d8_set_render_state(cl_vita::CL_RS_CULLMODE, 1U);
      g_rs_cache_valid[cl_vita::CL_RS_FOGENABLE] = true;
      g_rs_cache_vals[cl_vita::CL_RS_FOGENABLE] = 0U;
      g_rs_cache_valid[cl_vita::CL_RS_CULLMODE] = true;
      g_rs_cache_vals[cl_vita::CL_RS_CULLMODE] = 1U;
      g_rs_cache_valid[0x89U] = true;
      g_rs_cache_vals[0x89U] = 0U;
      g_rs_cache_valid[0x8dU] = true;
      g_rs_cache_vals[0x8dU] = 0U;
      g_vs_c_synced_dirty = true;
      g_2d_cached_w = sw_u;
      g_2d_cached_h = sh_u;
      g_2d_const_active = true;
    }
  } else {
    g_2d_const_active = false;
    ensure_cpu_wvp(dev);
    cl_vita::d3d8_set_vs_constant(4, g_cpu_mat_diffuse, 1);
    sync_hw_primary_light();
    cl_vita::d3d8_set_vs_constant(16, dev->cpu_wvp, 4);
    set_hw_color_scale(g_ff_state.stage0_color_scale());
    cl_vita::d3d8_set_s0_mode(g_ff_state.resolve_stage0_vs_mode());
    bool up_vd = false, up_va = false, up_ve = false;
    g_ff_state.resolve_material_sources(has_diff, false, up_vd, up_va, up_ve);
    cl_vita::d3d8_set_material_sources(up_vd, up_va, up_ve);
    const float em_avg = (g_cpu_mat_emissive[0] + g_cpu_mat_emissive[1] + g_cpu_mat_emissive[2]) / 3.0f;
    cl_vita::d3d8_set_lighting_env(g_cpu_ambient_rgb, em_avg, g_cpu_lighting, g_cpu_colorvertex && has_diff);
    cl_vita::d3d8_set_render_state(cl_vita::CL_RS_CULLMODE, g_cpu_cullmode);
    g_rs_cache_valid[cl_vita::CL_RS_CULLMODE] = true;
    g_rs_cache_vals[cl_vita::CL_RS_CULLMODE] = g_cpu_cullmode;
    g_rs_cache_valid[0x89U] = false;
    g_rs_cache_valid[0x8dU] = false;
    g_vs_c_synced_dirty = true;
    if (want_cpu_rast && ibuf && idx_cnt >= 3U) {
      cpu_raster_3d_indexed(dev, vbuf, v_count, ibuf, idx_cnt, nullptr, nullptr, false, has_diff);
    }
  }
  if (is_2d && dump_en) {
    ++g_draw_up_frames;
    if (g_cpu_tex0 && !g_cpu_tex0->debug_name.empty()) {
      if (g_cpu_tex0->debug_name.find("Mc_004") != std::string::npos ||
          g_cpu_tex0->debug_name.find("MWindow") != std::string::npos) {
        g_frame_has_notice = true;
      }
      if (g_cpu_tex0->debug_name.find("TitleBG") != std::string::npos) g_frame_has_titlebg = true;
      if (g_cpu_tex0->debug_name.find("PStButton") != std::string::npos) g_frame_has_pstbtn = true;
      if (g_cpu_tex0->debug_name.find("TitLights") != std::string::npos) g_frame_has_titlights = true;
    }
    const bool want_raster =
        (!g_dumped_notice && g_frame_has_notice && g_notice_frames >= 8U) ||
        (!g_dumped_title && g_frame_has_titlebg && g_titlebg_frames >= 78U) ||
        (g_sim_start_sent && !g_dumped_menu && g_titlemenu_frames >= 8U);
    if (want_raster && ibuf) {
      for (uint32_t t = 0U; t + 2U < idx_cnt; t += 3U) {
        cpu_raster_tri(vbuf[ibuf[t]], vbuf[ibuf[t + 1U]], vbuf[ibuf[t + 2U]]);
      }
    }
  }
  if (auto_2d_rast && ibuf) {
    for (uint32_t t = 0U; t + 2U < idx_cnt; t += 3U) {
      cpu_raster_tri(vbuf[ibuf[t]], vbuf[ibuf[t + 1U]], vbuf[ibuf[t + 2U]]);
    }
  }

  cl_vita::d3d8_draw_primitives_up(prim_type, vbuf, v_count, has_diff);
  ++g_perf_frame_up;
  g_perf_frame_tris += prim_count;
  g_perf_frame_verts += v_count;
  if (timing) g_perf_frame_draw_us += (sceKernelGetProcessTimeWide() - up_t0);
  return 0;
}
int32_t CL_STDCALL dev_SetVSConst(void*, uint32_t reg, const void* data, uint32_t count) {
  flush_2d_batch();
  g_2d_const_active = false;
  if (reg < 20U) {
    g_vs_c_synced_dirty = true;
  }
  if (reg <= 9U && reg + count > 8U) {
    g_hw_light_dirty = true;
  }
  const float* fdata = reinterpret_cast<const float*>(data);
  if (fdata) {
    for (uint32_t i = 0U; i < count && reg + i < 96U; ++i) {
      memcpy(g_cpu_vs_c[reg + i], fdata + i * 4U, 16U);
    }
    if (reg == 4U && count >= 1U) {
      for (int i = 0; i < 4; ++i) {
        float v = fdata[i];
        if (v < 0.0f) v = 0.0f;
        if (v > 1.0f) v = 1.0f;
        g_cpu_mat_diffuse[i] = v;
        g_cpu_mat_ambient[i] = v;
      }
    }
  }
  cl_vita::d3d8_set_vs_constant(reg, fdata, count);
  return 0;
}
int32_t CL_STDCALL dev_SetMaterial(void*, const void* mat_ptr) {
  if (!mat_ptr) return 0;
  flush_2d_batch();
  g_2d_const_active = false;
  g_vs_c_synced_dirty = true;
  const float* mf = reinterpret_cast<const float*>(mat_ptr);
  float c4[4]{};
  for (int i = 0; i < 4; ++i) {
    float dv = mf[i];
    if (dv < 0.0f) dv = 0.0f;
    if (dv > 1.0f) dv = 1.0f;
    g_cpu_mat_diffuse[i] = dv;
    float av = mf[4 + i];
    if (av < 0.0f) av = 0.0f;
    if (av > 1.0f) av = 1.0f;
    g_cpu_mat_ambient[i] = av;
    float ev = (i < 3) ? mf[12 + i] : 0.0f;
    if (ev < 0.0f) ev = 0.0f;
    if (ev > 1.0f) ev = 1.0f;
    if (i < 3) g_cpu_mat_emissive[i] = ev;
    float cv = dv + ev * 0.5f;
    c4[i] = (cv > 1.0f) ? 1.0f : cv;
  }
  cl_vita::d3d8_set_vs_constant(4, c4, 1);
  return 0;
}
static uint32_t g_next_vs_handle = 0U;
static uint32_t g_next_ps_handle = 1U;
int32_t CL_STDCALL dev_CreateVertexShader(void*, const uint32_t* decl, const void*, uint32_t* out_handle, uint32_t) {
  if (!out_handle) return -1;
  const uint32_t id = g_next_vs_handle++;
  if (id < 128U) {
    cl_decomp::vita_parse_vs_decl(g_vs_decls[id], decl);
  }
  *out_handle = 0x8001U + id * 2U;
  return 0;
}
int32_t CL_STDCALL dev_CreatePixelShader(void*, const void*, uint32_t* out_handle) {
  if (!out_handle) return -1;
  *out_handle = 0x200U + (g_next_ps_handle++);
  return 0;
}
int32_t CL_STDCALL dev_SetPSConst(void*, uint32_t, const void*, uint32_t) {
  (void)CL_PORT_GUARD(true, "IDirect3DDevice8::SetPixelShaderConstant");
  return 0;
}

static constexpr const char* kD3D8MethodNames[16] = {
  "IDirect3D8::QueryInterface",
  "IDirect3D8::AddRef",
  "IDirect3D8::Release",
  "IDirect3D8::RegisterSoftwareDevice",
  "IDirect3D8::GetAdapterCount",
  "IDirect3D8::GetAdapterIdentifier",
  "IDirect3D8::GetAdapterModeCount",
  "IDirect3D8::EnumAdapterModes",
  "IDirect3D8::GetAdapterDisplayMode",
  "IDirect3D8::CheckDeviceType",
  "IDirect3D8::CheckDeviceFormat",
  "IDirect3D8::CheckDeviceMultiSampleType",
  "IDirect3D8::CheckDepthStencilMatch",
  "IDirect3D8::GetDeviceCaps",
  "IDirect3D8::GetAdapterMonitor",
  "IDirect3D8::CreateDevice"
};

static constexpr const char* kVB8MethodNames[16] = {
  "IDirect3DVertexBuffer8::QueryInterface",
  "IDirect3DVertexBuffer8::AddRef",
  "IDirect3DVertexBuffer8::Release",
  "IDirect3DVertexBuffer8::GetDevice",
  "IDirect3DVertexBuffer8::SetPrivateData",
  "IDirect3DVertexBuffer8::GetPrivateData",
  "IDirect3DVertexBuffer8::FreePrivateData",
  "IDirect3DVertexBuffer8::SetPriority",
  "IDirect3DVertexBuffer8::GetPriority",
  "IDirect3DVertexBuffer8::PreLoad",
  "IDirect3DVertexBuffer8::GetType",
  "IDirect3DVertexBuffer8::Lock",
  "IDirect3DVertexBuffer8::Unlock",
  "IDirect3DVertexBuffer8::GetDesc",
  "IDirect3DVertexBuffer8::Slot14",
  "IDirect3DVertexBuffer8::Slot15"
};

static constexpr const char* kIB8MethodNames[16] = {
  "IDirect3DIndexBuffer8::QueryInterface",
  "IDirect3DIndexBuffer8::AddRef",
  "IDirect3DIndexBuffer8::Release",
  "IDirect3DIndexBuffer8::GetDevice",
  "IDirect3DIndexBuffer8::SetPrivateData",
  "IDirect3DIndexBuffer8::GetPrivateData",
  "IDirect3DIndexBuffer8::FreePrivateData",
  "IDirect3DIndexBuffer8::SetPriority",
  "IDirect3DIndexBuffer8::GetPriority",
  "IDirect3DIndexBuffer8::PreLoad",
  "IDirect3DIndexBuffer8::GetType",
  "IDirect3DIndexBuffer8::Lock",
  "IDirect3DIndexBuffer8::Unlock",
  "IDirect3DIndexBuffer8::GetDesc",
  "IDirect3DIndexBuffer8::Slot14",
  "IDirect3DIndexBuffer8::Slot15"
};

static constexpr const char* kTex8MethodNames[20] = {
  "IDirect3DTexture8::QueryInterface",
  "IDirect3DTexture8::AddRef",
  "IDirect3DTexture8::Release",
  "IDirect3DTexture8::GetDevice",
  "IDirect3DTexture8::SetPrivateData",
  "IDirect3DTexture8::GetPrivateData",
  "IDirect3DTexture8::FreePrivateData",
  "IDirect3DTexture8::SetPriority",
  "IDirect3DTexture8::GetPriority",
  "IDirect3DTexture8::PreLoad",
  "IDirect3DTexture8::GetType",
  "IDirect3DTexture8::SetLOD",
  "IDirect3DTexture8::GetLOD",
  "IDirect3DTexture8::GetLevelCount",
  "IDirect3DTexture8::GetLevelDesc",
  "IDirect3DTexture8::GetSurfaceLevel",
  "IDirect3DTexture8::LockRect",
  "IDirect3DTexture8::UnlockRect",
  "IDirect3DTexture8::AddDirtyRect",
  "IDirect3DTexture8::Slot19"
};

static constexpr const char* kDev8MethodNames[100] = {
  "IDirect3DDevice8::QueryInterface",
  "IDirect3DDevice8::AddRef",
  "IDirect3DDevice8::Release",
  "IDirect3DDevice8::TestCooperativeLevel",
  "IDirect3DDevice8::GetAvailableTextureMem",
  "IDirect3DDevice8::ResourceManagerDiscardBytes",
  "IDirect3DDevice8::GetDirect3D",
  "IDirect3DDevice8::GetDeviceCaps",
  "IDirect3DDevice8::GetDisplayMode",
  "IDirect3DDevice8::GetCreationParameters",
  "IDirect3DDevice8::SetCursorProperties",
  "IDirect3DDevice8::SetCursorPosition",
  "IDirect3DDevice8::ShowCursor",
  "IDirect3DDevice8::CreateAdditionalSwapChain",
  "IDirect3DDevice8::Reset",
  "IDirect3DDevice8::Present",
  "IDirect3DDevice8::GetBackBuffer",
  "IDirect3DDevice8::GetRasterStatus",
  "IDirect3DDevice8::SetGammaRamp",
  "IDirect3DDevice8::GetGammaRamp",
  "IDirect3DDevice8::CreateTexture",
  "IDirect3DDevice8::CreateVolumeTexture",
  "IDirect3DDevice8::CreateCubeTexture",
  "IDirect3DDevice8::CreateVertexBuffer",
  "IDirect3DDevice8::CreateIndexBuffer",
  "IDirect3DDevice8::CreateRenderTarget",
  "IDirect3DDevice8::CreateDepthStencilSurface",
  "IDirect3DDevice8::CreateImageSurface",
  "IDirect3DDevice8::CopyRects",
  "IDirect3DDevice8::UpdateTexture",
  "IDirect3DDevice8::GetFrontBuffer",
  "IDirect3DDevice8::SetRenderTarget",
  "IDirect3DDevice8::GetRenderTarget",
  "IDirect3DDevice8::GetDepthStencilSurface",
  "IDirect3DDevice8::BeginScene",
  "IDirect3DDevice8::EndScene",
  "IDirect3DDevice8::Clear",
  "IDirect3DDevice8::SetTransform",
  "IDirect3DDevice8::GetTransform",
  "IDirect3DDevice8::MultiplyTransform",
  "IDirect3DDevice8::SetViewport",
  "IDirect3DDevice8::GetViewport",
  "IDirect3DDevice8::SetMaterial",
  "IDirect3DDevice8::GetMaterial",
  "IDirect3DDevice8::SetLight",
  "IDirect3DDevice8::GetLight",
  "IDirect3DDevice8::LightEnable",
  "IDirect3DDevice8::GetLightEnable",
  "IDirect3DDevice8::SetClipPlane",
  "IDirect3DDevice8::GetClipPlane",
  "IDirect3DDevice8::SetRenderState",
  "IDirect3DDevice8::GetRenderState",
  "IDirect3DDevice8::BeginStateBlock",
  "IDirect3DDevice8::EndStateBlock",
  "IDirect3DDevice8::ApplyStateBlock",
  "IDirect3DDevice8::CaptureStateBlock",
  "IDirect3DDevice8::DeleteStateBlock",
  "IDirect3DDevice8::CreateStateBlock",
  "IDirect3DDevice8::SetClipStatus",
  "IDirect3DDevice8::GetClipStatus",
  "IDirect3DDevice8::GetTexture",
  "IDirect3DDevice8::SetTexture",
  "IDirect3DDevice8::GetTextureStageState",
  "IDirect3DDevice8::SetTextureStageState",
  "IDirect3DDevice8::ValidateDevice",
  "IDirect3DDevice8::GetInfo",
  "IDirect3DDevice8::SetPaletteEntries",
  "IDirect3DDevice8::GetPaletteEntries",
  "IDirect3DDevice8::SetCurrentTexturePalette",
  "IDirect3DDevice8::GetCurrentTexturePalette",
  "IDirect3DDevice8::DrawPrimitive",
  "IDirect3DDevice8::DrawIndexedPrimitive",
  "IDirect3DDevice8::DrawPrimitiveUP",
  "IDirect3DDevice8::DrawIndexedPrimitiveUP",
  "IDirect3DDevice8::ProcessVertices",
  "IDirect3DDevice8::CreateVertexShader",
  "IDirect3DDevice8::SetVertexShader",
  "IDirect3DDevice8::GetVertexShader",
  "IDirect3DDevice8::DeleteVertexShader",
  "IDirect3DDevice8::SetVertexShaderConstant",
  "IDirect3DDevice8::GetVertexShaderConstant",
  "IDirect3DDevice8::GetVertexShaderDeclaration",
  "IDirect3DDevice8::GetVertexShaderFunction",
  "IDirect3DDevice8::SetStreamSource",
  "IDirect3DDevice8::GetStreamSource",
  "IDirect3DDevice8::SetIndices",
  "IDirect3DDevice8::GetIndices",
  "IDirect3DDevice8::CreatePixelShader",
  "IDirect3DDevice8::SetPixelShader",
  "IDirect3DDevice8::GetPixelShader",
  "IDirect3DDevice8::DeletePixelShader",
  "IDirect3DDevice8::SetPixelShaderConstant",
  "IDirect3DDevice8::GetPixelShaderConstant",
  "IDirect3DDevice8::GetPixelShaderFunction",
  "IDirect3DDevice8::DrawRectPatch",
  "IDirect3DDevice8::DrawTriPatch",
  "IDirect3DDevice8::DeletePatch",
  "IDirect3DDevice8::Slot97",
  "IDirect3DDevice8::Slot98",
  "IDirect3DDevice8::Slot99"
};

template <size_t Slot>
int32_t CL_STDCALL d3d8_StubSlot(void*) {
  (void)CL_PORT_GUARD(true, kD3D8MethodNames[Slot]);
  return 0;
}
template <size_t Slot>
int32_t CL_STDCALL vb8_StubSlot(void*) {
  (void)CL_PORT_GUARD(true, kVB8MethodNames[Slot]);
  return 0;
}
template <size_t Slot>
int32_t CL_STDCALL ib8_StubSlot(void*) {
  (void)CL_PORT_GUARD(true, kIB8MethodNames[Slot]);
  return 0;
}
template <size_t Slot>
int32_t CL_STDCALL tex8_StubSlot(void*) {
  (void)CL_PORT_GUARD(true, kTex8MethodNames[Slot]);
  return 0;
}
template <size_t Slot>
int32_t CL_STDCALL dev_StubSlot(void*) {
  (void)CL_PORT_GUARD(true, kDev8MethodNames[Slot]);
  return 0;
}

template <size_t... Is>
void fill_d3d8_stubs(void** vt, std::index_sequence<Is...>) {
  ((vt[Is] = reinterpret_cast<void*>(&d3d8_StubSlot<Is>)), ...);
}
template <size_t... Is>
void fill_vb8_stubs(void** vt, std::index_sequence<Is...>) {
  ((vt[Is] = reinterpret_cast<void*>(&vb8_StubSlot<Is>)), ...);
}
template <size_t... Is>
void fill_ib8_stubs(void** vt, std::index_sequence<Is...>) {
  ((vt[Is] = reinterpret_cast<void*>(&ib8_StubSlot<Is>)), ...);
}
template <size_t... Is>
void fill_tex8_stubs(void** vt, std::index_sequence<Is...>) {
  ((vt[Is] = reinterpret_cast<void*>(&tex8_StubSlot<Is>)), ...);
}
template <size_t... Is>
void fill_dev8_stubs(void** vt, std::index_sequence<Is...>) {
  ((vt[Is] = reinterpret_cast<void*>(&dev_StubSlot<Is>)), ...);
}

void* g_d3d8_vt[16]{};
void* g_dev8_vt[100]{};
void* g_tex8_vt[20]{};
bool  g_vts_init = false;
bool  g_renderer_up = false;

VitaD3D8Shim g_d3d8_inst{ nullptr, 1 };
int32_t CL_STDCALL dev_GetDirect3D(void*, void** out_d3d) {
  if (!out_d3d) return static_cast<int32_t>(0x8876086cU);
  d3d_AddRef(&g_d3d8_inst);
  *out_d3d = &g_d3d8_inst;
  return 0;
}
VitaD3DDevice8Shim g_dev8_inst{
    nullptr, 1, false, 0, nullptr, 0, nullptr, 0,
    {1,0,0,0, 0,1,0,0, 0,0,1,0, 0,0,0,1},
    {1,0,0,0, 0,1,0,0, 0,0,1,0, 0,0,0,1},
    {1,0,0,0, 0,1,0,0, 0,0,1,0, 0,0,0,1},
    {1,0,0,0, 0,1,0,0, 0,0,1,0, 0,0,0,1},
    false
};

void init_vtables() {
  if (g_vts_init) return;
  g_vts_init = true;
  fill_d3d8_stubs(g_d3d8_vt, std::make_index_sequence<16>{});
  g_d3d8_vt[0] = reinterpret_cast<void*>(&d3d_QueryInterface);
  g_d3d8_vt[1] = reinterpret_cast<void*>(&d3d_AddRef);
  g_d3d8_vt[2] = reinterpret_cast<void*>(&d3d_Release);
  g_d3d8_vt[8] = reinterpret_cast<void*>(&d3d_GetAdapterDisplayMode);
  g_d3d8_vt[10] = reinterpret_cast<void*>(&d3d_CheckDeviceFormat);
  g_d3d8_inst.vtable = g_d3d8_vt;

  fill_vb8_stubs(g_vb8_vt, std::make_index_sequence<16>{});
  fill_ib8_stubs(g_ib8_vt, std::make_index_sequence<16>{});
  g_vb8_vt[0] = reinterpret_cast<void*>(&d3d_QueryInterface);
  g_vb8_vt[1] = reinterpret_cast<void*>(&buf_AddRef);
  g_vb8_vt[2] = reinterpret_cast<void*>(&vb_Release);
  g_vb8_vt[11] = reinterpret_cast<void*>(&vb_Lock);
  g_vb8_vt[12] = reinterpret_cast<void*>(&buf_Unlock);
  g_ib8_vt[0] = reinterpret_cast<void*>(&d3d_QueryInterface);
  g_ib8_vt[1] = reinterpret_cast<void*>(&buf_AddRef);
  g_ib8_vt[2] = reinterpret_cast<void*>(&ib_Release);
  g_ib8_vt[11] = reinterpret_cast<void*>(&ib_Lock);
  g_ib8_vt[12] = reinterpret_cast<void*>(&buf_Unlock);

  fill_dev8_stubs(g_dev8_vt, std::make_index_sequence<100>{});
  g_dev8_vt[0] = reinterpret_cast<void*>(&d3d_QueryInterface);
  g_dev8_vt[1] = reinterpret_cast<void*>(&dev_AddRef);
  g_dev8_vt[2] = reinterpret_cast<void*>(&dev_Release);
  g_dev8_vt[6] = reinterpret_cast<void*>(&dev_GetDirect3D);          // +0x18
  g_dev8_vt[15] = reinterpret_cast<void*>(&dev_Present);              // +0x3c
  g_dev8_vt[23] = reinterpret_cast<void*>(&dev_CreateVertexBuffer);   // +0x5c
  g_dev8_vt[24] = reinterpret_cast<void*>(&dev_CreateIndexBuffer);    // +0x60
  g_dev8_vt[32] = reinterpret_cast<void*>(&dev_FailUnsupported);      // +0x80 GetRenderTarget
  g_dev8_vt[33] = reinterpret_cast<void*>(&dev_FailUnsupported);      // +0x84 GetDepthStencilSurface
  g_dev8_vt[34] = reinterpret_cast<void*>(&dev_BeginScene);           // +0x88
  g_dev8_vt[35] = reinterpret_cast<void*>(&dev_EndScene);             // +0x8c
  g_dev8_vt[36] = reinterpret_cast<void*>(&dev_Clear);                // +0x90
  g_dev8_vt[37] = reinterpret_cast<void*>(&dev_SetTransform);         // +0x94
  g_dev8_vt[42] = reinterpret_cast<void*>(&dev_SetMaterial);          // +0xa8
  g_dev8_vt[44] = reinterpret_cast<void*>(&dev_SetLight);             // +0xb0
  g_dev8_vt[46] = reinterpret_cast<void*>(&dev_LightEnable);          // +0xb8
  g_dev8_vt[50] = reinterpret_cast<void*>(&dev_SetRenderState);       // +0xc8
  g_dev8_vt[61] = reinterpret_cast<void*>(&dev_SetTexture);           // +0xf4
  g_dev8_vt[63] = reinterpret_cast<void*>(&dev_SetTextureStageState); // +0xfc
  g_dev8_vt[71] = reinterpret_cast<void*>(&dev_DrawIndexedPrimitive); // +0x11c
  g_dev8_vt[72] = reinterpret_cast<void*>(&dev_DrawPrimitiveUP);      // +0x120
  g_dev8_vt[75] = reinterpret_cast<void*>(&dev_CreateVertexShader);   // +0x12c
  g_dev8_vt[76] = reinterpret_cast<void*>(&dev_SetVertexShader);      // +0x130
  g_dev8_vt[79] = reinterpret_cast<void*>(&dev_SetVSConst);           // +0x13c
  g_dev8_vt[83] = reinterpret_cast<void*>(&dev_SetStreamSource);      // +0x14c
  g_dev8_vt[85] = reinterpret_cast<void*>(&dev_SetIndices);           // +0x154
  g_dev8_vt[87] = reinterpret_cast<void*>(&dev_CreatePixelShader);    // +0x15c
  g_dev8_vt[88] = reinterpret_cast<void*>(&dev_SetPixelShader);       // +0x160
  g_dev8_vt[91] = reinterpret_cast<void*>(&dev_SetPSConst);           // +0x16c
  g_dev8_inst.vtable = g_dev8_vt;

  fill_tex8_stubs(g_tex8_vt, std::make_index_sequence<20>{});
  g_tex8_vt[0] = reinterpret_cast<void*>(&d3d_QueryInterface);
  g_tex8_vt[1] = reinterpret_cast<void*>(&tex_AddRef);
  g_tex8_vt[2] = reinterpret_cast<void*>(&tex_Release);
  g_tex8_vt[14] = reinterpret_cast<void*>(&tex_GetLevelDesc);         // +0x38
}

} // namespace

int32_t cl_plat_d3d_create(void* fw_self, void* hInstance) {
  (void)hInstance;
  init_vtables();

  if (!g_renderer_up) {
    if (!cl_vita::renderer_init(960, 544)) {
      sceClibPrintf("[CL-DECOMP] renderer_init(960, 544) failed!\n");
      return static_cast<int32_t>(0x80004005);
    }
    g_renderer_up = true;
  }

  uint8_t* p = reinterpret_cast<uint8_t*>(fw_self);
  *reinterpret_cast<uint32_t*>(p + 0x2a3d4) = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&g_d3d8_inst));
  *reinterpret_cast<uint32_t*>(p + 0x2a3d8) = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&g_dev8_inst));
  *reinterpret_cast<uint32_t*>(p + 0x2a384) = 1U;
  *reinterpret_cast<uint32_t*>(p + 0x2a388) = 1U;
  *reinterpret_cast<uint32_t*>(p + 0x2a4c8) = 960U;
  *reinterpret_cast<uint32_t*>(p + 0x2a4cc) = 544U;
  *reinterpret_cast<int32_t*>(p + 4 + 0x438) = 0x16;
  cl_globals::g_SubFrameworkMgr = reinterpret_cast<uintptr_t>(fw_self);
  cl_globals::g_D3DDeviceGlobal = reinterpret_cast<uintptr_t>(&g_dev8_inst);
  cl_globals::g_ScreenW = 960U;
  cl_globals::g_ScreenH = 544U;
  // Reflect direct-to-backbuffer capability (CheckDeviceFormat rejects D3DUSAGE_RENDERTARGET),
  // matching CL_D3D_ClampCapsToOptions004050d0 + CL_D3D_InitOffscreenTargets004e2050 when
  // CL_D3D_CheckA8R8G8B8RenderTarget() == 0.
  cl_globals::g_CameraNearClampMode = 0U;
  cl_globals::g_D3DInitReady = 0U;
  cl_globals::g_D3DSoftShadowCap_005d6360 = 0;
  // DirectX 8 MaxVertexShaderConst = 96 -> CL_Shader_MaxFixedMatrices() = (96-24)/3 = 24 bones.
  // Enables Chaos Legion's native hardware matrix-palette skinning path (c24..c95) on GPU VBOs,
  // avoiding per-frame CPU CL_D3D_SoftwareSkinAndXform + VB Lock/Unlock cache invalidation.
  cl_globals::g_SceneStageAltFlag = 96U;
  cl_globals::g_Unk00a5d3b0 = 1U;
  cl_globals::g_Unk005d634c = 960U;
  cl_globals::g_Unk005d6350 = 544U;
  cl_globals::g_Unk005d6354 = 0x400U;
  cl_globals::g_Unk005d6358 = 0x200U;
  cl_globals::g_CustomScreenW = 960U;
  cl_globals::g_CustomScreenH = 544U;
  cl_globals::g_FxDistortTexBase_00af5f18 = 0U;
  // Critical: CL_D3D_InitOffscreenTargets004e2050 sets g_Unk00ad9f18 = 1U
  // (PS2 FRAME_1 FBP=1 -> slot 2 main framebuffer). Leaving it 0U causes
  // CL_ScreenFlash_Draw004404e0 (Boss Siela's death flash) and GS post-FX to
  // switch to slot 1 -> g_D3DRenderPrimitiveReady = 0U, blanking Result/Credits.
  cl_globals::g_Unk00ad9f18 = 1U;
  cl_globals::g_D3DRenderPrimitiveReady = 1U;
  return 0;
}

int32_t upload_decoded_texture_rgba(uint32_t w, uint32_t h, std::vector<uint8_t>& rgba,
                                      const char* dbg_name, void** out_d3d_tex) {
  // Match D3DXCreateTextureFromFile[InMemory]Ex (0x00542340 / 0x00542380) D3DX_DEFAULT + D3DX_FILTER_NONE
  // NPOT -> POT top-left padding (e.g. 1024x384 stage atlases -> 1024x512).
  vita_d3dx_pad_pow2_rgba(w, h, rgba);
  flush_2d_batch();
  g_tex_cache.invalidate_stage0_hw();
  cl_vita::CLTexture ctex = cl_vita::d3d8_create_texture_rgba(w, h, rgba.data(), true);
  if (!ctex.valid) {
    return -1;
  }
  std::vector<uint8_t> kept_rgba;
  std::string dbg;
  if (check_dump_enabled() || check_verify_3d_enabled() || check_auto_step1_enabled()) {
    kept_rgba = std::move(rgba);
    dbg = dbg_name;
  }
  auto* shim = new VitaD3DTexture8Shim{ g_tex8_vt, 1, ctex, static_cast<std::vector<uint8_t>&&>(kept_rgba), dbg };
  *out_d3d_tex = shim;
  const char* fmt_tag = (ctex.fmt_bpp == 2U) ? (ctex.is_opaque ? "RGB565" : "RGBA5551") : "RGBA8";
  sceClibPrintf("[CL-TEX] Loaded %s (%ux%u %s gl=%u)\n", dbg_name,
                static_cast<unsigned>(w), static_cast<unsigned>(h), fmt_tag, static_cast<unsigned>(ctex.gl_id));
  return 0;
}

int32_t create_texture_from_raw(const uint8_t* raw, size_t sz, const char* dbg_name, void** out_d3d_tex) {
  uint32_t w = 0, h = 0;
  std::vector<uint8_t> rgba;
  if (!decode_tga_or_tm2(raw, sz, w, h, rgba)) {
    sceClibPrintf("[CL-TEX] Decode failed: %s (%u bytes)\n", dbg_name, static_cast<unsigned>(sz));
    return -1;
  }
  return upload_decoded_texture_rgba(w, h, rgba, dbg_name, out_d3d_tex);
}

int32_t cl_plat_d3d_create_texture_from_file(const char* path, void** out_d3d_tex) {
  init_vtables();
  if (!out_d3d_tex || !path) return -1;
  *out_d3d_tex = nullptr;

  void* fh = cl_plat_file_open_read(path);
  if (!fh) {
    sceClibPrintf("[CL-TEX] Open failed: %s\n", path);
    return -1;
  }
  const uint32_t fsz = cl_plat_file_size(fh);
  if (fsz == 0 || fsz == 0xffffffffU) {
    cl_plat_file_close(fh);
    return -1;
  }
  std::vector<uint8_t> raw(fsz);
  uint32_t rd = 0;
  const bool ok_rd = cl_plat_file_read(fh, raw.data(), fsz, &rd);
  cl_plat_file_close(fh);
  if (!ok_rd || rd != fsz) {
    return -1;
  }
  uint32_t w = 0, h = 0;
  std::vector<uint8_t> rgba;
  const bool decoded = decode_tga_or_tm2(raw.data(), raw.size(), w, h, rgba);
  // Release compressed file buffer immediately before POT padding & 16-bit scratch upload to cut load RAM peak.
  std::vector<uint8_t>().swap(raw);
  if (!decoded) {
    sceClibPrintf("[CL-TEX] Decode failed: %s (%u bytes)\n", path, static_cast<unsigned>(fsz));
    return -1;
  }
  return upload_decoded_texture_rgba(w, h, rgba, path, out_d3d_tex);
}

int32_t cl_plat_d3d_create_texture_from_memory(const void* data, uint32_t size, void** out_d3d_tex) {
  init_vtables();
  if (!out_d3d_tex || !data || size == 0U) return -1;
  *out_d3d_tex = nullptr;
  return create_texture_from_raw(reinterpret_cast<const uint8_t*>(data), size, "<mem>", out_d3d_tex);
}

int32_t cl_plat_d3d_assemble_shader(void* d3d_dev, const char* src_or_file, int32_t is_file,
                                    int32_t shader_type, const uint32_t* decl,
                                    uint32_t usage, uint32_t* out_handle) {
  init_vtables();
  if (!out_handle || !src_or_file || src_or_file[0] == '\0') return -1;
  (void)d3d_dev;
  if (is_file) {
    return -1; // Host/Vita have no c:\lws2mdl\redboots\shader_src\*.vsh on disk
  }
  if (shader_type == 0) {
    return dev_CreateVertexShader(d3d_dev, decl, src_or_file, out_handle, usage);
  }
  return dev_CreatePixelShader(d3d_dev, src_or_file, out_handle);
}

void cl_plat_d3d_set_default_states(void* d3d_dev) {
  (void)d3d_dev;
  flush_2d_batch();
  g_ff_state.reset();
  g_cpu_tex0 = nullptr;
  g_cpu_tex1 = nullptr;
  g_cpu_colorop0 = 4U;
  g_cpu_zenable = true;
  g_cpu_zwriteenable = true;
  g_cpu_alphatest = false;
  g_cpu_alpharef = 0U;
  g_cpu_cullmode = 3U;
  g_cpu_alpha_blend = false;
  g_cpu_src_blend = 2U;
  g_cpu_dst_blend = 1U;
  g_cpu_lighting = true;
  g_cpu_colorvertex = true;
  g_2d_const_active = false;
  g_vs_c_synced_dirty = true;
  g_hw_light_dirty = true;
  g_last_hw_color_scale = -1.0f;
  memset(g_rs_cache_valid, 0, sizeof(g_rs_cache_valid));
  g_tex_cache.set_cpu_tex(0U, nullptr);
  g_tex_cache.set_cpu_tex(1U, nullptr);
  g_tex_cache.reset_hw();

  cl_vita::d3d8_set_render_state(cl_vita::CL_RS_ZENABLE, 1U);
  cl_vita::d3d8_set_render_state(cl_vita::CL_RS_ZWRITEENABLE, 1U);
  cl_vita::d3d8_set_render_state(cl_vita::CL_RS_ZFUNC, 4U);
  cl_vita::d3d8_set_render_state(cl_vita::CL_RS_ALPHATESTENABLE, 0U);
  cl_vita::d3d8_set_render_state(cl_vita::CL_RS_ALPHAREF, 0U);
  cl_vita::d3d8_set_render_state(cl_vita::CL_RS_ALPHAFUNC, 8U);
  cl_vita::d3d8_set_render_state(cl_vita::CL_RS_SRCBLEND, 2U);
  cl_vita::d3d8_set_render_state(cl_vita::CL_RS_DESTBLEND, 1U);
  cl_vita::d3d8_set_render_state(cl_vita::CL_RS_ALPHABLENDENABLE, 0U);
  cl_vita::d3d8_set_render_state(cl_vita::CL_RS_CULLMODE, 3U);
  cl_vita::d3d8_set_render_state(cl_vita::CL_RS_FOGENABLE, 0U);
  cl_vita::d3d8_set_render_state(cl_vita::CL_RS_ZBIAS, 0U);
  cl_vita::d3d8_set_render_state(cl_vita::CL_RS_LIGHTING, 1U);
  cl_vita::d3d8_set_render_state(cl_vita::CL_RS_COLORVERTEX, 1U);
  set_hw_color_scale(g_ff_state.stage0_color_scale());
  cl_vita::d3d8_set_s0_mode(g_ff_state.resolve_stage0_vs_mode());
  cl_vita::d3d8_set_material_sources(false, false, false);
  cl_vita::d3d8_set_tss_combiner(g_ff_state.resolve_stage0_alpha_use_tex(), 0U, false, 0U);
  cl_vita::d3d8_set_sampler_state(0U, 1U, 1U, 2U, 2U, 0U);
  cl_vita::d3d8_set_sampler_state(1U, 1U, 1U, 2U, 2U, 0U);
  cl_vita::d3d8_set_texture(0U, nullptr);
  cl_vita::d3d8_set_texture(1U, nullptr);
}

void cl_plat_d3d_begin_frame_clear(void* d3d_dev) {
  (void)d3d_dev;
  flush_2d_batch();
  cl_vita::renderer_begin_frame(0.0f, 0.0f, 0.0f, 1.0f);
}

void cl_plat_d3d_begin_scene(void* d3d_dev) {
  (void)dev_BeginScene(d3d_dev ? d3d_dev : &g_dev8_inst);
}

void cl_plat_d3d_end_scene(void* d3d_dev) {
  (void)dev_EndScene(d3d_dev ? d3d_dev : &g_dev8_inst);
}

void cl_plat_d3d_present(void* d3d_dev) {
  (void)dev_Present(d3d_dev, nullptr, nullptr, nullptr, nullptr);
}

void cl_plat_release_movie_texture(void);

void cl_vita_d3d_shutdown(void) {
  flush_2d_batch();
  cl_plat_release_movie_texture();
  if (g_perf_log_fd >= 0) {
    sceIoClose(g_perf_log_fd);
    g_perf_log_fd = -1;
  }
  clear_all_static_gpu_cache();
  if (g_renderer_up) {
    cl_vita::renderer_shutdown();
    g_renderer_up = false;
  }
}

bool cl_vita_debug_dump_enabled(void) {
  return check_dump_enabled();
}

bool cl_vita_debug_consume_start_pulse(void) {
  if (!check_dump_enabled()) return false;
  if (g_sim_start_frames > 0) {
    --g_sim_start_frames;
    return true;
  }
  return false;
}

bool cl_vita_auto_step1_enabled(void) {
  return check_auto_step1_enabled();
}

bool cl_vita_auto_consume_start(void) {
  if (!check_auto_step1_enabled() || g_auto_start_pulse <= 0) return false;
  --g_auto_start_pulse;
  return true;
}

bool cl_vita_auto_consume_up(void) {
  if (!check_auto_step1_enabled() || g_auto_up_pulse <= 0) return false;
  --g_auto_up_pulse;
  return true;
}

bool cl_vita_auto_consume_down(void) {
  if (!check_auto_step1_enabled() || g_auto_down_pulse <= 0) return false;
  --g_auto_down_pulse;
  return true;
}

bool cl_vita_auto_consume_cross(void) {
  if (!check_auto_step1_enabled() || g_auto_cross_pulse <= 0) return false;
  --g_auto_cross_pulse;
  return true;
}

bool cl_vita_auto_consume_square(void) {
  if (!check_auto_step1_enabled() || g_auto_square_pulse <= 0) return false;
  --g_auto_square_pulse;
  return true;
}

bool cl_vita_auto_consume_circle(void) {
  if (!check_auto_step1_enabled() || g_auto_circle_pulse <= 0) return false;
  --g_auto_circle_pulse;
  return true;
}

bool cl_vita_auto_consume_ltrigger(void) {
  if (!check_auto_step1_enabled() || g_auto_ltrigger_pulse <= 0) return false;
  --g_auto_ltrigger_pulse;
  return true;
}

uint8_t cl_vita_auto_stick_x(void) {
  return check_auto_step1_enabled() ? g_auto_stick_x : 0x80U;
}

uint8_t cl_vita_auto_stick_y(void) {
  return check_auto_step1_enabled() ? g_auto_stick_y : 0x80U;
}

uint8_t cl_vita_auto_stick_rx(void) {
  return check_auto_step1_enabled() ? g_auto_stick_rx : 0x80U;
}

bool cl_vita_verify_3d_enabled(void) {
  return check_verify_3d_enabled();
}

void cl_vita_verify_3d_dump(const char* vita_path) {
  if (!check_verify_3d_enabled() || !vita_path) return;
  write_tga_file(vita_path);
}

static int32_t g_last_movie_clip_id = -1;

extern void cl_vita_vfs_bigalloc_log_stats(void);
extern void cl_plat_flush_logs(void);

void cl_plat_on_stage_cleanup(void) {
  g_vbuf_scratch.trim_if_above(4096U);
  g_skinvbuf_scratch.trim_if_above(4096U);
  g_ibuf_scratch.trim_if_above(16384U);
  if (g_renderer_up) {
    cl_vita::renderer_trim_scratch();
    cl_vita::renderer_log_memory_stats("stage_cleanup");
  }
  cl_vita_vfs_bigalloc_log_stats();
  cl_plat_flush_logs();
}

void cl_plat_release_movie_texture(void) {
  if (!g_movie_tex_shim) return;
  cl_plat_diag_log("release_movie_tex enter gl=%u", static_cast<unsigned>(g_movie_tex_shim->tex.gl_id));
  flush_2d_batch();
  // Do NOT call glFinish() mid-frame here: vitaGL's glDeleteTextures() already defers GPU
  // texture deallocation via its per-frame GC list, whereas mid-frame glFinish() forces an
  // extra sceGxmEndScene + sceGxmFinish right before CL_NowLoading_DrawQuad() begins another
  // scene on the same backbuffer.
  if (g_cpu_tex0 == g_movie_tex_shim) g_cpu_tex0 = nullptr;
  if (g_cpu_tex1 == g_movie_tex_shim) g_cpu_tex1 = nullptr;
  g_tex_cache.invalidate_released(g_movie_tex_shim, &g_movie_tex_shim->tex);
  cl_vita::d3d8_destroy_texture(&g_movie_tex_shim->tex);
  delete g_movie_tex_shim;
  g_movie_tex_shim = nullptr;
  g_last_movie_clip_id = -1;
  cl_plat_diag_log("release_movie_tex done");
}

void cl_plat_draw_movie_rgba(uint32_t w, uint32_t h, const uint8_t* rgba,
                             int32_t movie_clip_id, uint32_t frame_num,
                             bool new_frame) {
  init_vtables();
  if (!rgba || w == 0U || h == 0U) return;
  flush_2d_batch();

  if (g_movie_tex_shim && (g_movie_tex_shim->tex.width != w || g_movie_tex_shim->tex.height != h)) {
    if (g_cpu_tex0 == g_movie_tex_shim) g_cpu_tex0 = nullptr;
    if (g_cpu_tex1 == g_movie_tex_shim) g_cpu_tex1 = nullptr;
    g_tex_cache.invalidate_released(g_movie_tex_shim, &g_movie_tex_shim->tex);
    cl_vita::d3d8_destroy_texture(&g_movie_tex_shim->tex);
    delete g_movie_tex_shim;
    g_movie_tex_shim = nullptr;
  }
  if (!g_movie_tex_shim) {
    g_tex_cache.invalidate_stage0_hw();
    cl_vita::CLTexture ctex = cl_vita::d3d8_create_texture_rgba(w, h, rgba, false);
    if (!ctex.valid) return;
    g_movie_tex_shim = new VitaD3DTexture8Shim{ g_tex8_vt, 1, ctex, {}, "MOVIE_FRAME" };
    g_last_movie_clip_id = movie_clip_id;
  } else if (new_frame || g_last_movie_clip_id != movie_clip_id) {
    g_last_movie_clip_id = movie_clip_id;
    g_tex_cache.invalidate_stage0_hw();
    cl_vita::d3d8_update_texture_rgba(&g_movie_tex_shim->tex, rgba);
  }

  // Fullscreen D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_TEX1 (32 bytes/vtx; UV at +0x18)
  const float sw = static_cast<float>(cl_globals::g_ScreenW ? cl_globals::g_ScreenW : 960U);
  const float sh = static_cast<float>(cl_globals::g_ScreenH ? cl_globals::g_ScreenH : 544U);
  struct Vtx2D { float x, y, z, rhw; uint32_t argb; uint32_t pad; float u, v; };
  const Vtx2D quad[4] = {
    { 0.0f, 0.0f, 0.0f, 1.0f, 0xffffffffU, 0U, 0.0f, 0.0f },
    {   sw, 0.0f, 0.0f, 1.0f, 0xffffffffU, 0U, 1.0f, 0.0f },
    { 0.0f,   sh, 0.0f, 1.0f, 0xffffffffU, 0U, 0.0f, 1.0f },
    {   sw,   sh, 0.0f, 1.0f, 0xffffffffU, 0U, 1.0f, 1.0f },
  };
  const VitaD3D8FixedFuncState prev_ff = g_ff_state;
  const VitaD3DTexture8Shim* prev_tex0 = g_cpu_tex0;
  const VitaD3DTexture8Shim* prev_tex1 = g_cpu_tex1;
  const bool prev_z = g_cpu_zenable;
  const bool prev_zw = g_cpu_zwriteenable;
  const bool prev_ab = g_cpu_alpha_blend;
  const bool prev_at = g_cpu_alphatest;
  const uint32_t prev_cull = g_cpu_cullmode;
  const uint32_t prev_fvf = g_dev8_inst.cur_fvf;

  // Force clean 2D textured fixed-function state so stale 3D shadow/bump/dual-tex passes
  // can never blank or corrupt fullscreen video playback.
  g_ff_state.reset();
  g_ff_state.tss[0].address_u = 3U; // CLAMP_TO_EDGE
  g_ff_state.tss[0].address_v = 3U;
  g_cpu_colorop0 = 4U;
  g_2d_const_active = false;
  set_hw_color_scale(1.0f);
  cl_vita::d3d8_set_s0_mode(g_ff_state.resolve_stage0_vs_mode());
  cl_vita::d3d8_set_material_sources(false, false, false);
  cl_vita::d3d8_set_tss_combiner(true, 0U, false, 0U);
  cl_vita::d3d8_set_sampler_state(0U, 3U, 3U, 2U, 2U, 0U);
  dev_SetTexture(&g_dev8_inst, 1U, nullptr);
  g_tex_cache.invalidate_stage0_hw();
  dev_SetTexture(&g_dev8_inst, 0U, g_movie_tex_shim);
  dev_SetRenderState(&g_dev8_inst, cl_vita::CL_RS_ZENABLE, 0U);
  dev_SetRenderState(&g_dev8_inst, cl_vita::CL_RS_ZWRITEENABLE, 0U);
  dev_SetRenderState(&g_dev8_inst, cl_vita::CL_RS_ALPHABLENDENABLE, 0U);
  dev_SetRenderState(&g_dev8_inst, cl_vita::CL_RS_ALPHATESTENABLE, 0U);
  dev_SetRenderState(&g_dev8_inst, cl_vita::CL_RS_FOGENABLE, 0U);
  dev_SetRenderState(&g_dev8_inst, cl_vita::CL_RS_CULLMODE, 1U);
  g_dev8_inst.cur_fvf = 0x1c4U;
  dev_DrawPrimitiveUP(&g_dev8_inst, 5U, 2U, quad, sizeof(Vtx2D));
  flush_2d_batch();

  g_dev8_inst.cur_fvf = prev_fvf;
  g_ff_state = prev_ff;
  g_cpu_colorop0 = g_ff_state.tss[0].color_op;
  g_2d_const_active = false;
  set_hw_color_scale(g_ff_state.stage0_color_scale());
  cl_vita::d3d8_set_s0_mode(g_ff_state.resolve_stage0_vs_mode());
  uint32_t rs_s1_op = 0U, rs_s1_aop = 0U;
  bool rs_s1_comp = false;
  g_ff_state.resolve_stage1_combiner(rs_s1_op, rs_s1_comp, rs_s1_aop);
  cl_vita::d3d8_set_tss_combiner(g_ff_state.resolve_stage0_alpha_use_tex(),
                                 rs_s1_op, rs_s1_comp, rs_s1_aop);
  cl_vita::d3d8_set_sampler_state(0U, g_ff_state.tss[0].address_u, g_ff_state.tss[0].address_v,
                                  g_ff_state.tss[0].min_filter, g_ff_state.tss[0].mag_filter,
                                  g_ff_state.tss[0].mip_filter);
  g_tex_cache.invalidate_stage0_hw();
  dev_SetTexture(&g_dev8_inst, 0U, const_cast<VitaD3DTexture8Shim*>(prev_tex0));
  dev_SetTexture(&g_dev8_inst, 1U, const_cast<VitaD3DTexture8Shim*>(prev_tex1));
  dev_SetRenderState(&g_dev8_inst, cl_vita::CL_RS_CULLMODE, prev_cull);
  dev_SetRenderState(&g_dev8_inst, cl_vita::CL_RS_ALPHATESTENABLE, prev_at ? 1U : 0U);
  dev_SetRenderState(&g_dev8_inst, cl_vita::CL_RS_ALPHABLENDENABLE, prev_ab ? 1U : 0U);
  dev_SetRenderState(&g_dev8_inst, cl_vita::CL_RS_ZWRITEENABLE, prev_zw ? 1U : 0U);
  dev_SetRenderState(&g_dev8_inst, cl_vita::CL_RS_ZENABLE, prev_z ? 1U : 0U);

  if (check_auto_step1_enabled()) {
    const bool want_title = (movie_clip_id == 0x0f && !g_auto_dumped_movie_title && frame_num >= 12U);
    const bool want_prol  = (movie_clip_id == 0 && !g_auto_dumped_movie_prologue && frame_num >= 10U);
    if (want_title || want_prol) {
      g_cpu_fb.assign(static_cast<size_t>(kDumpW) * kDumpH * 4U, 0);
      for (uint32_t dy = 0U; dy < kDumpH; ++dy) {
        const uint32_t sy = (dy * h) / kDumpH;
        for (uint32_t dx = 0U; dx < kDumpW; ++dx) {
          const uint32_t sx = (dx * w) / kDumpW;
          const size_t si = (static_cast<size_t>(sy) * w + sx) * 4U;
          const size_t di = (static_cast<size_t>(dy) * kDumpW + dx) * 4U;
          g_cpu_fb[di + 0] = rgba[si + 0];
          g_cpu_fb[di + 1] = rgba[si + 1];
          g_cpu_fb[di + 2] = rgba[si + 2];
          g_cpu_fb[di + 3] = 255U;
        }
      }
      if (want_title) {
        g_auto_dumped_movie_title = true;
        write_tga_file("ux0:data/chaos_legion/decomp_7_movie_title.tga");
        sceClibPrintf("[CL-MOVIE-DUMP] Captured Title movie frame %u (%ux%u)\n",
                      static_cast<unsigned>(frame_num), static_cast<unsigned>(w), static_cast<unsigned>(h));
      }
      if (want_prol) {
        g_auto_dumped_movie_prologue = true;
        write_tga_file("ux0:data/chaos_legion/decomp_7_movie_prologue.tga");
        sceClibPrintf("[CL-MOVIE-DUMP] Captured Prologue movie frame %u (%ux%u)\n",
                      static_cast<unsigned>(frame_num), static_cast<unsigned>(w), static_cast<unsigned>(h));
      }
    }
  }
}

#ifdef CL_VITA3K_SOAK_TEST
void cl_soak_request_fb_capture(const char* tga_path_or_null) {
  g_soak_fb_cap.captured = false;
  g_soak_fb_cap.nonblack_pct = 0.0f;
  g_soak_fb_cap.mean_luma = 0.0f;
  g_soak_fb_cap.max_r = g_soak_fb_cap.max_g = g_soak_fb_cap.max_b = 0U;
  g_soak_fb_cap.frame_dip = g_soak_fb_cap.frame_up = g_soak_fb_cap.frame_tris = 0U;
  if (tga_path_or_null && tga_path_or_null[0] != '\0') {
    snprintf(g_soak_fb_cap.tga_path, sizeof(g_soak_fb_cap.tga_path), "%s", tga_path_or_null);
  } else {
    g_soak_fb_cap.tga_path[0] = '\0';
  }
  g_soak_fb_cap.pending = true;
}

bool cl_soak_take_fb_stats(float* out_nb_pct, float* out_luma,
                           uint8_t* out_mr, uint8_t* out_mg, uint8_t* out_mb,
                           uint32_t* out_dip, uint32_t* out_up, uint32_t* out_tris) {
  if (!g_soak_fb_cap.captured) return false;
  if (out_nb_pct) *out_nb_pct = g_soak_fb_cap.nonblack_pct;
  if (out_luma) *out_luma = g_soak_fb_cap.mean_luma;
  if (out_mr) *out_mr = g_soak_fb_cap.max_r;
  if (out_mg) *out_mg = g_soak_fb_cap.max_g;
  if (out_mb) *out_mb = g_soak_fb_cap.max_b;
  if (out_dip) *out_dip = g_soak_fb_cap.frame_dip;
  if (out_up) *out_up = g_soak_fb_cap.frame_up;
  if (out_tris) *out_tris = g_soak_fb_cap.frame_tris;
  g_soak_fb_cap.captured = false;
  return true;
}
#endif

} // namespace cl_decomp
