#include "renderer/d3d8_vita.h"
#include "renderer/cl_shaders.h"
#include <malloc.h>
#include <math.h>
#include <psp2/gxm.h>
#include <psp2/io/stat.h>
#include <psp2/kernel/clib.h>
#include <psp2/kernel/sysmem.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <vitaGL.h>
#include <vitashark.h>

namespace cl_vita {

enum UniformDirtyBit : uint32_t {
  UDIRTY_WVP       = 1U << 0,
  UDIRTY_C04       = 1U << 1,
  UDIRTY_C06       = 1U << 2,
  UDIRTY_C08       = 1U << 3,
  UDIRTY_C09       = 1U << 4,
  UDIRTY_EMISSIVE  = 1U << 5,
  UDIRTY_USE_VCOL  = 1U << 6,
  UDIRTY_FOG_COLOR = 1U << 7,
  UDIRTY_ALPHA     = 1U << 8,
  UDIRTY_BONES     = 1U << 9,
  UDIRTY_TSS       = 1U << 10,
  UDIRTY_ALL       = (1U << 11) - 1U,
};

enum ProgVariant : int {
  PROG_STD_OPAQUE     = 0, // unskinned + opaque (HSR/Early-Z)
  PROG_STD_ALPHA_GT   = 1, // unskinned + fast D3DCMP_GREATER cutout
  PROG_STD_ALPHA_GEN  = 2, // unskinned + full D3D8 alpha compare + TSS
  PROG_STD_TSS_OPAQUE = 3, // unskinned + Stage-1 TSS opaque (no discard -> HSR/Early-Z!)
  PROG_SKIN_OPAQUE    = 4, // GPU-skinned + opaque (HSR/Early-Z)
  PROG_SKIN_ALPHA_GT  = 5, // GPU-skinned + fast D3DCMP_GREATER cutout
  PROG_SKIN_ALPHA_GEN = 6, // GPU-skinned + full D3D8 alpha compare + TSS
  PROG_SKIN_TSS_OPAQUE= 7, // GPU-skinned + Stage-1 TSS opaque (no discard -> HSR/Early-Z!)
  PROG_STD_BLENDED_NO_FOG = 8, // unskinned blended effects, no fog or depth writes
  PROG_COUNT          = 9,
};

struct ShaderProgState {
  GLuint prog;
  GLint loc_wvp;
  GLint loc_c04;
  GLint loc_c06;
  GLint loc_c08;
  GLint loc_c09;
  GLint loc_emissive_flags;
  GLint loc_vtx_flags;
  GLint loc_fog_color;
  GLint loc_alpha_test;
  GLint loc_tss_mode;
  GLint loc_bones;
  GLint loc_tex0;
  GLint loc_tex1;
  GLint attr_loc[7];
  uint32_t attrib_mask;
  bool tex0_bound;
  bool is_skinned;
  uint32_t dirty_mask;
  float s_wvp[16];
  float s_c04[4];
  float s_c06[4];
  float s_c08[4];
  float s_c09[4];
  float s_emissive_flags[4];
  float s_vtx_flags[4];
  float s_fog_color[4];
  float s_alpha_test[4];
  float s_tss_mode[4];
  uint32_t s_bone_vec4_cnt;
  uint32_t dirty_bone_end;
  float s_bones[72][4];
};

static GLuint g_vs_std = 0;
static GLuint g_vs_skin = 0;
static GLuint g_fs_opaque = 0;
static GLuint g_fs_alpha_gt = 0;
static GLuint g_fs_alpha_gen = 0;
static GLuint g_fs_tss_opaque = 0;
static GLuint g_fs_blended_no_fog = 0;
static GLuint g_prog_reserved = 0;
static ShaderProgState g_progs[PROG_COUNT]{};

// D3D8 vertex shader constant bank c0..c31 + bone palette c24..c95 (72 vec4 = 24 3x4 bones).
static float g_vs_const[32][4];
static float g_bone_const[72][4];
static uint32_t g_bone_vec4_hwm = 3U; // high-water mark of bone vec4s touched (multiple of 3, <= 72)
static float g_c08_pack[4] = { 0.35f, -0.85f, -0.35f, 0.0f }; // xyz=norm light dir, w=fog_enable
static float g_c09_pack[4] = { 1.0f, 1.0f, 1.0f, 1.0f };      // rgb=light color, w=effective color_scale
static bool g_has_tex0 = false;
static float g_color_scale = 1.0f;
static float g_light_ambient[4] = { 0.30f, 0.30f, 0.32f, 0.0f };
static float g_fog_start = 100.0f;
static float g_fog_end = 800.0f;
static float g_emissive_flags[4] = { 1.0f, 8.0f, 1.0f / 700.0f, 800.0f };
static float g_fog_color[4] = { 0.35f, 0.35f, 0.38f, 1.0f };
static float g_alpha_test[4] = { 0.0f, 8.0f, 0.0f, 0.001f };
static float g_tss_mode[4] = { 1.0f, 0.0f, 0.0f, 0.0f }; // {s0_alpha_use_tex, s1_color_op, s1_arg1_comp, s1_alpha_op}
static bool g_mat_use_vtx_diff = false;
static bool g_mat_use_vtx_amb = false;
static bool g_mat_use_vtx_emis = false;
static uint32_t g_rs_zbias = 0U;
static int g_rs_poly_offset = -1;

struct StageSamplerState {
  uint8_t addr_u = 1U; // D3DTADDRESS_WRAP
  uint8_t addr_v = 1U;
  uint8_t min_f = 2U;  // D3DTEXF_LINEAR
  uint8_t mag_f = 2U;
  uint8_t mip_f = 0U;  // D3DTEXF_NONE
};
static StageSamplerState g_stage_sampler[2]{};
static CLGLTexBindingState g_tex_bind{};
static bool g_has_tex1 = false;

static CLTexture g_internal_white_tex{};
static uint16_t* g_tex16_scratch = nullptr;
static size_t g_tex16_scratch_cap = 0U;

// Lightweight GL state cache to avoid redundant driver calls during combat.
static int g_rs_zenable = -1;
static int g_rs_zwrite = -1;
static int g_rs_blend = -1;
static GLenum g_rs_src_blend = GL_SRC_ALPHA;
static GLenum g_rs_dst_blend = GL_ONE_MINUS_SRC_ALPHA;
static bool g_rs_src_known = false;
static bool g_rs_dst_known = false;
static int g_rs_cull = -1;
static GLenum g_rs_zfunc = GL_LEQUAL;
static bool g_rs_zfunc_known = false;
static bool g_bound_tex0_opaque = true;
static GLuint g_bound_vbo = 0xffffffffU;
static GLuint g_bound_ibo = 0xffffffffU;
static int g_active_prog_idx = -1;
static uint32_t g_enabled_attrib_mask = 0U;
static const uint8_t* g_last_attrib_ptr = reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(0xffffffffU));
static GLuint g_last_attrib_vbo = 0xffffffffU;
static bool g_last_attrib_skinned = false;

static uint32_t g_perf_prog_switches = 0U;
static uint32_t g_perf_tex_binds = 0U;
static uint32_t g_perf_uniform_uploads = 0U;
static uint32_t g_perf_hw_skin_draws = 0U;
static uint32_t g_perf_hsr_opaque_draws = 0U;
static uint32_t g_tex_cnt_565 = 0U;
static uint32_t g_tex_cnt_5551 = 0U;
static uint32_t g_tex_cnt_8888 = 0U;

static inline void mark_uniform_dirty(uint32_t bits) {
  for (int i = 0; i < PROG_COUNT; ++i) {
    g_progs[i].dirty_mask |= bits;
  }
}

static inline void mark_alpha_dirty() {
  // kFsAlphaGreaterCg packs (alpha_ref + 0.001f) in u_fog_color.w (16 B uniform buffer).
  g_progs[PROG_STD_ALPHA_GT].dirty_mask |= UDIRTY_FOG_COLOR;
  g_progs[PROG_SKIN_ALPHA_GT].dirty_mask |= UDIRTY_FOG_COLOR;
  g_progs[PROG_STD_ALPHA_GEN].dirty_mask |= UDIRTY_ALPHA;
  g_progs[PROG_SKIN_ALPHA_GEN].dirty_mask |= UDIRTY_ALPHA;
}

static inline void mark_tss_dirty() {
  g_progs[PROG_STD_ALPHA_GEN].dirty_mask |= UDIRTY_TSS;
  g_progs[PROG_STD_TSS_OPAQUE].dirty_mask |= UDIRTY_TSS;
  g_progs[PROG_SKIN_ALPHA_GEN].dirty_mask |= UDIRTY_TSS;
  g_progs[PROG_SKIN_TSS_OPAQUE].dirty_mask |= UDIRTY_TSS;
}

static inline void mark_bones_dirty_up_to(uint32_t end_vec4) {
  for (int i = PROG_SKIN_OPAQUE; i <= PROG_SKIN_TSS_OPAQUE; ++i) {
    if (end_vec4 > g_progs[i].dirty_bone_end) {
      g_progs[i].dirty_bone_end = end_vec4;
    }
    g_progs[i].dirty_mask |= UDIRTY_BONES;
  }
}

static inline void update_fog_uniforms() {
  const float span = (g_fog_end - g_fog_start > 1.0f) ? (g_fog_end - g_fog_start) : 1.0f;
  const float inv = 1.0f / span;
  if (g_emissive_flags[2] != inv || g_emissive_flags[3] != g_fog_end) {
    g_emissive_flags[2] = inv;
    g_emissive_flags[3] = g_fog_end;
    mark_uniform_dirty(UDIRTY_EMISSIVE);
  }
}

static inline void sync_c09_scale() {
  const float eff_scale = g_has_tex0 ? g_color_scale : 1.0f;
  if (g_c09_pack[3] != eff_scale) {
    g_c09_pack[3] = eff_scale;
    mark_uniform_dirty(UDIRTY_C09);
  }
}

static void reset_gl_state_cache() {
  g_rs_zenable = -1;
  g_rs_zwrite = -1;
  g_rs_blend = -1;
  g_rs_src_known = false;
  g_rs_dst_known = false;
  g_rs_cull = -1;
  g_rs_zfunc_known = false;
  g_rs_poly_offset = -1;
  g_tex_bind.reset();
  g_bound_tex0_opaque = true;
  g_bound_vbo = 0xffffffffU;
  g_bound_ibo = 0xffffffffU;
  g_active_prog_idx = -1;
  g_enabled_attrib_mask = 0U;
  g_last_attrib_ptr = reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(0xffffffffU));
  g_last_attrib_vbo = 0xffffffffU;
  g_last_attrib_skinned = false;
}

static GLenum map_d3d_cmp(uint32_t d3d_cmp) {
  switch (d3d_cmp) {
    case 1: return GL_NEVER;
    case 2: return GL_LESS;
    case 3: return GL_EQUAL;
    case 4: return GL_LEQUAL;
    case 5: return GL_GREATER;
    case 6: return GL_NOTEQUAL;
    case 7: return GL_GEQUAL;
    case 8: return GL_ALWAYS;
    default: return GL_LEQUAL;
  }
}

static GLenum map_d3d_blend(uint32_t d3d_blend) {
  switch (d3d_blend) {
    case 1: return GL_ZERO;
    case 2: return GL_ONE;
    case 3: return GL_SRC_COLOR;
    case 4: return GL_ONE_MINUS_SRC_COLOR;
    case 5: return GL_SRC_ALPHA;
    case 6: return GL_ONE_MINUS_SRC_ALPHA;
    case 7: return GL_DST_ALPHA;
    case 8: return GL_ONE_MINUS_DST_ALPHA;
    case 9: return GL_DST_COLOR;
    case 10: return GL_ONE_MINUS_DST_COLOR;
    default: return GL_ONE;
  }
}

static GLuint compile_shader(GLenum type, const char* src) {
  GLuint sh = glCreateShader(type);
  GLint len = static_cast<GLint>(strlen(src));
  glShaderSource(sh, 1, &src, &len);
  glCompileShader(sh);
  GLint ok = 0;
  glGetShaderiv(sh, GL_COMPILE_STATUS, &ok);
  if (!ok) {
    char log[512]{};
    GLsizei log_len = 0;
    glGetShaderInfoLog(sh, sizeof(log) - 1, &log_len, log);
    sceClibPrintf("[CL] Shader compile failed (type=%u): %s\n", static_cast<unsigned>(type), log);
    glDeleteShader(sh);
    return 0;
  }
  return sh;
}

static void log_compiled_shader_gxp_info(const char* tag, GLuint sh) {
  if (!sh) return;
  constexpr size_t kCap = 65536U;
  uint8_t* raw = static_cast<uint8_t*>(malloc(kCap));
  if (!raw) return;
  GLsizei len = 0;
  vglGetShaderBinary(sh, static_cast<GLsizei>(kCap), &len, raw);
  if (len > 16 && static_cast<size_t>(len) <= kCap) {
    size_t gxp_off = kCap;
    for (size_t i = 0U; i + 4U <= static_cast<size_t>(len); ++i) {
      if (raw[i] == 'G' && raw[i + 1U] == 'X' && raw[i + 2U] == 'P' && raw[i + 3U] == '\0') {
        gxp_off = i;
        break;
      }
    }
    if (gxp_off < static_cast<size_t>(len)) {
      const size_t gxp_sz = static_cast<size_t>(len) - gxp_off;
      uint32_t* aligned = static_cast<uint32_t*>(malloc((gxp_sz + 3U) & ~3U));
      if (aligned) {
        memcpy(aligned, raw + gxp_off, gxp_sz);
        const SceGxmProgram* gxp = reinterpret_cast<const SceGxmProgram*>(aligned);
        const unsigned int unif_sz = sceGxmProgramGetDefaultUniformBufferSize(gxp);
        const SceGxmProgramParameter* bones_p = sceGxmProgramFindParameterByName(gxp, "u_bones");
        if (bones_p) {
          const unsigned int bones_off = sceGxmProgramParameterGetResourceIndex(bones_p) * 4U;
          const unsigned int bones_type = static_cast<unsigned int>(sceGxmProgramParameterGetType(bones_p));
          sceClibPrintf("[CL-GXP] %s: gxp_sz=%u unif_sz=%u(mod16=%u) u_bones_off=%u(mod16=%u) u_bones_type=%u\n",
                        tag, static_cast<unsigned>(gxp_sz), unif_sz, unif_sz & 15U,
                        bones_off, bones_off & 15U, bones_type);
        } else {
          sceClibPrintf("[CL-GXP] %s: gxp_sz=%u unif_sz=%u(mod16=%u)\n",
                        tag, static_cast<unsigned>(gxp_sz), unif_sz, unif_sz & 15U);
        }
        free(aligned);
      }
    }
  }
  free(raw);
}

static bool link_program_variant(ShaderProgState& p, GLuint vs, GLuint fs, bool is_skinned) {
  memset(&p, 0, sizeof(p));
  p.prog = glCreateProgram();
  p.is_skinned = is_skinned;
  glAttachShader(p.prog, vs);
  glAttachShader(p.prog, fs);
  glBindAttribLocation(p.prog, 0, "in_pos");
  glBindAttribLocation(p.prog, 1, "in_normal");
  glBindAttribLocation(p.prog, 2, "in_color");
  glBindAttribLocation(p.prog, 3, "in_uv0");
  glBindAttribLocation(p.prog, 4, "in_uv1");
  if (is_skinned) {
    glBindAttribLocation(p.prog, 5, "in_weights");
    glBindAttribLocation(p.prog, 6, "in_bone_idx");
  }
  glLinkProgram(p.prog);

  GLint linked = 0;
  glGetProgramiv(p.prog, GL_LINK_STATUS, &linked);
  if (!linked) {
    char log[512]{};
    GLsizei log_len = 0;
    glGetProgramInfoLog(p.prog, sizeof(log) - 1, &log_len, log);
    sceClibPrintf("[CL] Program link failed (skinned=%d): %s\n", is_skinned ? 1 : 0, log);
    return false;
  }

  static const char* const kAttrNames[7] = {
    "in_pos", "in_normal", "in_color", "in_uv0", "in_uv1", "in_weights", "in_bone_idx"
  };
  const int expected_attrs = is_skinned ? 7 : 5;
  p.attrib_mask = 0U;
  for (int i = 0; i < 7; ++i) {
    p.attr_loc[i] = (i < expected_attrs) ? glGetAttribLocation(p.prog, kAttrNames[i]) : -1;
    if (i < expected_attrs) {
      if (p.attr_loc[i] < 0 || p.attr_loc[i] >= 7) {
        sceClibPrintf("[CL] Missing/invalid Cg attr '%s' (loc=%d, skinned=%d)\n",
                      kAttrNames[i], static_cast<int>(p.attr_loc[i]), is_skinned ? 1 : 0);
        return false;
      }
      p.attrib_mask |= (1U << static_cast<uint32_t>(p.attr_loc[i]));
    }
  }

  p.loc_wvp = glGetUniformLocation(p.prog, "u_wvp");
  p.loc_c04 = glGetUniformLocation(p.prog, "u_c04_diffuse");
  p.loc_c06 = glGetUniformLocation(p.prog, "u_c06_ambient");
  p.loc_c08 = glGetUniformLocation(p.prog, "u_c08_light_dir");
  p.loc_c09 = glGetUniformLocation(p.prog, "u_c09_light_color");
  p.loc_emissive_flags = glGetUniformLocation(p.prog, "u_emissive_flags");
  p.loc_vtx_flags = glGetUniformLocation(p.prog, "u_vtx_flags");
  p.loc_fog_color = glGetUniformLocation(p.prog, "u_fog_color");
  p.loc_alpha_test = glGetUniformLocation(p.prog, "u_alpha_test");
  p.loc_tss_mode = glGetUniformLocation(p.prog, "u_tss_mode");
  if (is_skinned) {
    p.loc_bones = glGetUniformLocation(p.prog, "u_bones");
    if (p.loc_bones < 0) {
      p.loc_bones = glGetUniformLocation(p.prog, "u_bones[0]");
    }
    if (p.loc_bones < 0) {
      sceClibPrintf("[CL] Missing uniform u_bones in skinned Cg program %u\n",
                    static_cast<unsigned>(p.prog));
      return false;
    }
  } else {
    p.loc_bones = -1;
  }
  p.loc_tex0 = glGetUniformLocation(p.prog, "u_tex0");
  p.loc_tex1 = glGetUniformLocation(p.prog, "u_tex1");
  p.dirty_mask = UDIRTY_ALL;
  p.s_vtx_flags[0] = -1.0f;
  p.s_tss_mode[0] = -1.0f;
  p.s_wvp[0] = 999999.0f;
  p.s_c04[0] = -999.0f;
  p.s_c06[0] = -999.0f;
  p.s_c08[0] = -999.0f;
  p.s_c09[0] = -999.0f;
  p.s_emissive_flags[0] = -999.0f;
  p.s_fog_color[0] = -999.0f;
  p.s_alpha_test[0] = -999.0f;
  p.s_bone_vec4_cnt = 0U;

  // Pre-seed all 72 bone vec4 slots in vitaGL's unif_vbuffer to 24 identity 3x4 matrices so
  // real SceGxm can never read zero-initialized tail slots (which would spike vertices to origin).
  if (is_skinned) {
    for (int b = 0; b < 24; ++b) {
      p.s_bones[b * 3 + 0][0] = 1.0f;
      p.s_bones[b * 3 + 1][1] = 1.0f;
      p.s_bones[b * 3 + 2][2] = 1.0f;
    }
    glUseProgram(p.prog);
    glUniform4fv(p.loc_bones, 72, &p.s_bones[0][0]);
    p.s_bone_vec4_cnt = 72U;
  }
  return true;
}

static void normalize_c08() {
  const float x = g_vs_const[8][0];
  const float y = g_vs_const[8][1];
  const float z = g_vs_const[8][2];
  const float len2 = x * x + y * y + z * z;
  if (len2 > 1e-8f) {
    const float inv = 1.0f / sqrtf(len2);
    g_c08_pack[0] = x * inv;
    g_c08_pack[1] = y * inv;
    g_c08_pack[2] = z * inv;
  } else {
    g_c08_pack[0] = 0.0f;
    g_c08_pack[1] = 1.0f;
    g_c08_pack[2] = 0.0f;
  }
}

bool renderer_init(int width, int height) {
  // Enable vitaGL on-disk shader cache inside our app data folder (cuts warm boot shader compile to ~ms).
  sceIoMkdir("ux0:data", 0777);
  sceIoMkdir("ux0:data/chaos_legion", 0777);
  sceIoMkdir("ux0:data/chaos_legion/shader_cache", 0777);
  vglSetShaderCachePath("ux0:data/chaos_legion/shader_cache");

  vglUseTripleBuffering(GL_TRUE);
  vglWaitVblankStart(GL_TRUE);
  vglUseVramForUSSE(GL_TRUE);
  vglSetCircularPoolSize(8 * 1024 * 1024);
  // Reserve 100% of ScePhyMemPartPhyCont (26 MiB) for SceAvPlayer/SceAvcdec hardware H.264 decoding.
  const GLboolean res_fallback = vglInitWithCustomThreshold(
      0x100000, width, height,
      0x1000000, // ram_threshold: leave 16 MB user RAM free for OS/sysmodules/threads
      0,         // cdram_threshold: use all free CDRAM (~96 MB VRAM)
      0x2000000, // phycont_threshold: >= 26 MB -> leave all PHYCONT free for SceAvPlayer
      0x8c6000,  // cdlg_threshold: same default as vglInitExtended (leave CDLG untouched)
      SCE_GXM_MULTISAMPLE_NONE);
  SceKernelFreeMemorySizeInfo fmem{};
  fmem.size = sizeof(fmem);
  sceKernelGetFreeMemorySize(&fmem);
  const struct mallinfo mi = mallinfo();
  sceClibPrintf("[CL] vglInitWithCustomThreshold OK (res_fallback=%d, circ=8MB, vram_usse=1) "
                "vgl(vram=%u/%u ram=%u/%u phy=%u/%u) free(user=%d cdram=%d phycont=%d) heap(used=%d free=%d)\n",
                static_cast<int>(res_fallback),
                static_cast<unsigned>(vglMemFree(VGL_MEM_VRAM)),
                static_cast<unsigned>(vglMemTotal(VGL_MEM_VRAM)),
                static_cast<unsigned>(vglMemFree(VGL_MEM_RAM)),
                static_cast<unsigned>(vglMemTotal(VGL_MEM_RAM)),
                static_cast<unsigned>(vglMemFree(VGL_MEM_PHYCONT)),
                static_cast<unsigned>(vglMemTotal(VGL_MEM_PHYCONT)),
                fmem.size_user, fmem.size_cdram, fmem.size_phycont,
                mi.uordblks, mi.fordblks);

  glViewport(0, 0, width, height);
  glEnable(GL_DEPTH_TEST);
  glDepthFunc(GL_LEQUAL);
  glEnable(GL_CULL_FACE);
  glCullFace(GL_BACK);

  memset(g_vs_const, 0, sizeof(g_vs_const));
  memset(g_bone_const, 0, sizeof(g_bone_const));
  for (int b = 0; b < 24; ++b) {
    g_bone_const[b * 3 + 0][0] = 1.0f;
    g_bone_const[b * 3 + 1][1] = 1.0f;
    g_bone_const[b * 3 + 2][2] = 1.0f;
  }
  g_bone_vec4_hwm = 3U;

  g_vs_const[4][0] = 1.0f; g_vs_const[4][1] = 1.0f; g_vs_const[4][2] = 1.0f; g_vs_const[4][3] = 1.0f;
  g_vs_const[8][0] = 0.35f; g_vs_const[8][1] = -0.85f; g_vs_const[8][2] = -0.35f; g_vs_const[8][3] = 0.0f;
  normalize_c08();
  g_c08_pack[3] = 0.0f;
  g_vs_const[9][0] = 1.0f; g_vs_const[9][1] = 1.0f; g_vs_const[9][2] = 1.0f; g_vs_const[9][3] = 1.0f;
  g_c09_pack[0] = 1.0f; g_c09_pack[1] = 1.0f; g_c09_pack[2] = 1.0f; g_c09_pack[3] = 1.0f;
  g_vs_const[16][0] = 1.0f;
  g_vs_const[17][1] = 1.0f;
  g_vs_const[18][2] = 1.0f;
  g_vs_const[19][3] = 1.0f;

  // Vertex shaders: native Cg compiles immediately inside glCompileShader() (bypassing vitaGL's
  // VGL_MODE_POSTPONED GLSL deferral) with FP32 (fastprecision=OFF) and INT32 (fastint=OFF)
  // so matrix-palette bone indexing & world transforms never suffer FP16/INT16 truncation on SGX543.
  vglSetupRuntimeShaderCompiler(SHARK_OPT_FAST, SHARK_ENABLE, SHARK_DISABLE, SHARK_DISABLE);
  g_vs_std = compile_shader(GL_CG_VERTEX_SHADER_EXT, kVsStandardCg);
  g_vs_skin = compile_shader(GL_CG_VERTEX_SHADER_EXT, kVsSkinnedCg);

  // Fragment shaders: native Cg compiled with fastprecision=OFF so float4 uniforms stay 16-byte F32
  // (preventing 8-byte F16 uniform reservations from misaligning vitaGL's shared circular uniform pool),
  // while shader bodies use explicit half/half3/half4 ALU + fastmath=ON for full SGX543 FP16 pixel speed.
  vglSetupRuntimeShaderCompiler(SHARK_OPT_FAST, SHARK_ENABLE, SHARK_DISABLE, SHARK_ENABLE);
  g_fs_opaque = compile_shader(GL_CG_FRAGMENT_SHADER_EXT, kFsOpaqueCg);
  g_fs_alpha_gt = compile_shader(GL_CG_FRAGMENT_SHADER_EXT, kFsAlphaGreaterCg);
  g_fs_alpha_gen = compile_shader(GL_CG_FRAGMENT_SHADER_EXT, kFsStandardCg);
  g_fs_tss_opaque = compile_shader(GL_CG_FRAGMENT_SHADER_EXT, kFsTssOpaqueCg);
  g_fs_blended_no_fog = compile_shader(GL_CG_FRAGMENT_SHADER_EXT, kFsBlendedNoFogCg);

  // Restore safe FP32/INT32 defaults after fragment shader compilation.
  vglSetupRuntimeShaderCompiler(SHARK_OPT_FAST, SHARK_ENABLE, SHARK_DISABLE, SHARK_DISABLE);

  if (!g_vs_std || !g_vs_skin || !g_fs_opaque || !g_fs_alpha_gt || !g_fs_alpha_gen || !g_fs_tss_opaque ||
      !g_fs_blended_no_fog) {
    return false;
  }

  log_compiled_shader_gxp_info("vs_std", g_vs_std);
  log_compiled_shader_gxp_info("vs_skin", g_vs_skin);
  log_compiled_shader_gxp_info("fs_opaque", g_fs_opaque);
  log_compiled_shader_gxp_info("fs_alpha_gt", g_fs_alpha_gt);
  log_compiled_shader_gxp_info("fs_alpha_gen", g_fs_alpha_gen);
  log_compiled_shader_gxp_info("fs_tss_opaque", g_fs_tss_opaque);
  log_compiled_shader_gxp_info("fs_blended_no_fog", g_fs_blended_no_fog);

  // Reserve program slot 1 so g_progs[*].prog >= 2 (STRICT_UNIFORMS_COMPLIANCE safe).
  g_prog_reserved = glCreateProgram();
  if (!link_program_variant(g_progs[PROG_STD_OPAQUE],      g_vs_std,  g_fs_opaque,     false) ||
      !link_program_variant(g_progs[PROG_STD_ALPHA_GT],    g_vs_std,  g_fs_alpha_gt,   false) ||
      !link_program_variant(g_progs[PROG_STD_ALPHA_GEN],   g_vs_std,  g_fs_alpha_gen,  false) ||
      !link_program_variant(g_progs[PROG_STD_TSS_OPAQUE],  g_vs_std,  g_fs_tss_opaque, false) ||
      !link_program_variant(g_progs[PROG_SKIN_OPAQUE],     g_vs_skin, g_fs_opaque,     true)  ||
      !link_program_variant(g_progs[PROG_SKIN_ALPHA_GT],   g_vs_skin, g_fs_alpha_gt,   true)  ||
      !link_program_variant(g_progs[PROG_SKIN_ALPHA_GEN],  g_vs_skin, g_fs_alpha_gen,  true)  ||
      !link_program_variant(g_progs[PROG_SKIN_TSS_OPAQUE], g_vs_skin, g_fs_tss_opaque, true)  ||
      !link_program_variant(g_progs[PROG_STD_BLENDED_NO_FOG], g_vs_std, g_fs_blended_no_fog, false)) {
    return false;
  }
  glUseProgram(0);
  g_active_prog_idx = -1;

  // Internal 1x1 white texture so untextured draws still sample a valid opaque texel (1,1,1,1).
  const uint8_t white_px[4] = { 0xffU, 0xffU, 0xffU, 0xffU };
  g_internal_white_tex = d3d8_create_texture_rgba(1U, 1U, white_px, true);

  sceClibPrintf("[CL] Native Cg shaders linked std=(%u,%u,%u) skin=(%u,%u,%u) bones_loc=%d "
                "std_attr=[%d,%d,%d,%d] skin_attr=[%d,%d,%d,%d,%d,%d] white_tex=%u\n",
                static_cast<unsigned>(g_progs[PROG_STD_OPAQUE].prog),
                static_cast<unsigned>(g_progs[PROG_STD_ALPHA_GT].prog),
                static_cast<unsigned>(g_progs[PROG_STD_ALPHA_GEN].prog),
                static_cast<unsigned>(g_progs[PROG_SKIN_OPAQUE].prog),
                static_cast<unsigned>(g_progs[PROG_SKIN_ALPHA_GT].prog),
                static_cast<unsigned>(g_progs[PROG_SKIN_ALPHA_GEN].prog),
                static_cast<int>(g_progs[PROG_SKIN_OPAQUE].loc_bones),
                static_cast<int>(g_progs[PROG_STD_OPAQUE].attr_loc[0]),
                static_cast<int>(g_progs[PROG_STD_OPAQUE].attr_loc[1]),
                static_cast<int>(g_progs[PROG_STD_OPAQUE].attr_loc[2]),
                static_cast<int>(g_progs[PROG_STD_OPAQUE].attr_loc[3]),
                static_cast<int>(g_progs[PROG_SKIN_OPAQUE].attr_loc[0]),
                static_cast<int>(g_progs[PROG_SKIN_OPAQUE].attr_loc[1]),
                static_cast<int>(g_progs[PROG_SKIN_OPAQUE].attr_loc[2]),
                static_cast<int>(g_progs[PROG_SKIN_OPAQUE].attr_loc[3]),
                static_cast<int>(g_progs[PROG_SKIN_OPAQUE].attr_loc[4]),
                static_cast<int>(g_progs[PROG_SKIN_OPAQUE].attr_loc[5]),
                static_cast<unsigned>(g_internal_white_tex.gl_id));

  return true;
}

void d3d8_set_color_scale(float scale) {
  if (g_color_scale != scale) {
    g_color_scale = scale;
    sync_c09_scale();
  }
}

static GLenum map_d3d_addr(uint32_t addr) {
  switch (addr) {
    case 1U: return GL_REPEAT;          // D3DTADDRESS_WRAP
    case 2U: return GL_MIRRORED_REPEAT; // D3DTADDRESS_MIRROR
    case 3U: return GL_CLAMP_TO_EDGE;   // D3DTADDRESS_CLAMP
    case 4U: return GL_CLAMP_TO_EDGE;   // D3DTADDRESS_BORDER (fallback on ES2/vitaGL)
    default: return GL_REPEAT;
  }
}

static GLenum map_d3d_filter(uint32_t flt) {
  return (flt == 1U) ? GL_NEAREST : GL_LINEAR; // 1=D3DTEXF_POINT, 2=D3DTEXF_LINEAR
}

struct VitaGLTexOps {
  void active_texture(uint32_t stage) const {
    glActiveTexture(stage == 0U ? GL_TEXTURE0 : GL_TEXTURE1);
  }
  void bind_texture(uint32_t id) const {
    glBindTexture(GL_TEXTURE_2D, static_cast<GLuint>(id));
  }
  void set_wrap_s(uint8_t addr) const {
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, static_cast<GLint>(map_d3d_addr(addr)));
  }
  void set_wrap_t(uint8_t addr) const {
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, static_cast<GLint>(map_d3d_addr(addr)));
  }
  void set_min_filter(uint8_t flt) const {
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, static_cast<GLint>(map_d3d_filter(flt)));
  }
  void set_mag_filter(uint8_t flt) const {
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, static_cast<GLint>(map_d3d_filter(flt)));
  }
};

static void apply_stage_sampler_to_bound_tex(uint32_t stage) {
  if (stage >= 2U) return;
  const StageSamplerState& s = g_stage_sampler[stage];
  g_tex_bind.apply_sampler(stage, s.addr_u, s.addr_v, s.min_f, s.mag_f, VitaGLTexOps{});
}

void d3d8_set_lighting_env(const float* ambient_rgb, float emissive_avg, bool lighting, bool color_vertex_mat) {
  (void)color_vertex_mat;
  float a0 = g_light_ambient[0];
  float a1 = g_light_ambient[1];
  float a2 = g_light_ambient[2];
  if (ambient_rgb) {
    a0 = ambient_rgb[0];
    a1 = ambient_rgb[1];
    a2 = ambient_rgb[2];
  }
  if (a0 != g_light_ambient[0] || a1 != g_light_ambient[1] ||
      a2 != g_light_ambient[2] || emissive_avg != g_light_ambient[3]) {
    g_light_ambient[0] = a0;
    g_light_ambient[1] = a1;
    g_light_ambient[2] = a2;
    g_light_ambient[3] = emissive_avg;
    mark_uniform_dirty(UDIRTY_C06);
  }
  const float f0 = lighting ? 1.0f : 0.0f;
  if (f0 != g_emissive_flags[0]) {
    g_emissive_flags[0] = f0;
    mark_uniform_dirty(UDIRTY_EMISSIVE);
  }
}

void d3d8_set_material_sources(bool use_vtx_diff, bool use_vtx_amb, bool use_vtx_emis) {
  if (g_mat_use_vtx_diff != use_vtx_diff ||
      g_mat_use_vtx_amb != use_vtx_amb ||
      g_mat_use_vtx_emis != use_vtx_emis) {
    g_mat_use_vtx_diff = use_vtx_diff;
    g_mat_use_vtx_amb = use_vtx_amb;
    g_mat_use_vtx_emis = use_vtx_emis;
    mark_uniform_dirty(UDIRTY_USE_VCOL);
  }
}

void d3d8_set_s0_mode(uint32_t s0_mode) {
  const float fv = static_cast<float>(s0_mode & 0x0fU);
  if (g_emissive_flags[1] != fv) {
    g_emissive_flags[1] = fv;
    mark_uniform_dirty(UDIRTY_EMISSIVE);
  }
}

void d3d8_set_sampler_state(uint32_t stage, uint32_t addr_u, uint32_t addr_v,
                            uint32_t min_f, uint32_t mag_f, uint32_t mip_f) {
  if (stage >= 2U) return;
  StageSamplerState& s = g_stage_sampler[stage];
  const uint8_t au = static_cast<uint8_t>(addr_u);
  const uint8_t av = static_cast<uint8_t>(addr_v);
  const uint8_t mn = static_cast<uint8_t>(min_f);
  const uint8_t mg = static_cast<uint8_t>(mag_f);
  const uint8_t mp = static_cast<uint8_t>(mip_f);
  if (s.addr_u == au && s.addr_v == av && s.min_f == mn && s.mag_f == mg && s.mip_f == mp) {
    return;
  }
  s.addr_u = au;
  s.addr_v = av;
  s.min_f = mn;
  s.mag_f = mg;
  s.mip_f = mp;
  apply_stage_sampler_to_bound_tex(stage);
}

void d3d8_set_tss_combiner(bool s0_alpha_use_tex, uint32_t s1_color_op,
                           bool s1_arg1_comp, uint32_t s1_alpha_op) {
  const float n0 = s0_alpha_use_tex ? 1.0f : 0.0f;
  const float n1 = static_cast<float>(s1_color_op);
  const float n2 = s1_arg1_comp ? 1.0f : 0.0f;
  const float n3 = static_cast<float>(s1_alpha_op);
  if (g_tss_mode[0] != n0 || g_tss_mode[1] != n1 ||
      g_tss_mode[2] != n2 || g_tss_mode[3] != n3) {
    g_tss_mode[0] = n0;
    g_tss_mode[1] = n1;
    g_tss_mode[2] = n2;
    g_tss_mode[3] = n3;
    mark_tss_dirty();
  }
}

void d3d8_clear(uint32_t flags, float r, float g, float b, float a, float z) {
  GLbitfield gl_mask = 0;
  if (flags & 1U) {
    gl_mask |= GL_COLOR_BUFFER_BIT;
    glClearColor(r, g, b, a);
  }
  if (flags & 2U) {
    gl_mask |= GL_DEPTH_BUFFER_BIT;
    if (g_rs_zwrite != 1) {
      g_rs_zwrite = 1;
      glDepthMask(GL_TRUE);
    }
    glClearDepth(static_cast<GLdouble>(z));
  }
  if (gl_mask != 0) {
    glClear(gl_mask);
  }
}

void renderer_begin_frame(float r, float g, float b, float a) {
  reset_gl_state_cache();
  d3d8_clear(3U, r, g, b, a, 1.0f);
}

void renderer_end_frame() {
  vglSwapBuffers(GL_FALSE);
  reset_gl_state_cache();
}

void renderer_shutdown() {
  d3d8_destroy_texture(&g_internal_white_tex);
  free(g_tex16_scratch);
  g_tex16_scratch = nullptr;
  g_tex16_scratch_cap = 0U;
  for (int i = 0; i < PROG_COUNT; ++i) {
    if (g_progs[i].prog) {
      glDeleteProgram(g_progs[i].prog);
      g_progs[i].prog = 0;
    }
  }
  if (g_prog_reserved) {
    glDeleteProgram(g_prog_reserved);
    g_prog_reserved = 0;
  }
  if (g_vs_std) { glDeleteShader(g_vs_std); g_vs_std = 0; }
  if (g_vs_skin) { glDeleteShader(g_vs_skin); g_vs_skin = 0; }
  if (g_fs_opaque) { glDeleteShader(g_fs_opaque); g_fs_opaque = 0; }
  if (g_fs_alpha_gt) { glDeleteShader(g_fs_alpha_gt); g_fs_alpha_gt = 0; }
  if (g_fs_alpha_gen) { glDeleteShader(g_fs_alpha_gen); g_fs_alpha_gen = 0; }
  if (g_fs_tss_opaque) { glDeleteShader(g_fs_tss_opaque); g_fs_tss_opaque = 0; }
  if (g_fs_blended_no_fog) { glDeleteShader(g_fs_blended_no_fog); g_fs_blended_no_fog = 0; }
  glFinish();
}

void d3d8_set_vs_constant(uint32_t start_reg, const float* data, uint32_t vec4_count) {
  if (!data || start_reg >= 96U || vec4_count == 0U) return;
  if (start_reg + vec4_count > 96U) {
    vec4_count = 96U - start_reg;
  }

  // Bone matrix palette region c24..c95 (72 vec4s = 24 3x4 matrices)
  if (start_reg + vec4_count > 24U) {
    const uint32_t b_start = (start_reg >= 24U) ? (start_reg - 24U) : 0U;
    const uint32_t src_off = (start_reg >= 24U) ? 0U : (24U - start_reg);
    const uint32_t b_cnt = (start_reg + vec4_count) - (24U + b_start);
    const size_t b_bytes = static_cast<size_t>(b_cnt) * 16U;
    const float* b_src = data + static_cast<size_t>(src_off) * 4U;
    if (b_start + b_cnt > g_bone_vec4_hwm) {
      g_bone_vec4_hwm = b_start + b_cnt;
      mark_bones_dirty_up_to(b_start + b_cnt);
    }
    if (memcmp(g_bone_const[b_start], b_src, b_bytes) != 0) {
      memcpy(g_bone_const[b_start], b_src, b_bytes);
      mark_bones_dirty_up_to(b_start + b_cnt);
    }
    if (start_reg >= 24U) return;
    vec4_count = 24U - start_reg;
  }

  const size_t nbytes = static_cast<size_t>(vec4_count) * 16U;
  if (memcmp(g_vs_const[start_reg], data, nbytes) == 0) {
    return;
  }
  memcpy(g_vs_const[start_reg], data, nbytes);
  const uint32_t end_reg = start_reg + vec4_count;
  uint32_t bits = 0U;
  if (start_reg < 20U && end_reg > 16U) bits |= UDIRTY_WVP;
  if (start_reg <= 4U && end_reg > 4U)   bits |= UDIRTY_C04;
  if (start_reg <= 8U && end_reg > 8U) {
    normalize_c08();
    bits |= UDIRTY_C08;
  }
  if (start_reg <= 9U && end_reg > 9U) {
    g_c09_pack[0] = g_vs_const[9][0];
    g_c09_pack[1] = g_vs_const[9][1];
    g_c09_pack[2] = g_vs_const[9][2];
    bits |= UDIRTY_C09;
  }
  if (bits) mark_uniform_dirty(bits);
}

void d3d8_set_render_state(uint32_t state, uint32_t value) {
  switch (state) {
    case CL_RS_ZENABLE: {
      const int v = value ? 1 : 0;
      if (g_rs_zenable != v) {
        g_rs_zenable = v;
        if (v) glEnable(GL_DEPTH_TEST);
        else glDisable(GL_DEPTH_TEST);
      }
      break;
    }
    case CL_RS_ZWRITEENABLE: {
      const int v = value ? 1 : 0;
      if (g_rs_zwrite != v) {
        g_rs_zwrite = v;
        glDepthMask(v ? GL_TRUE : GL_FALSE);
      }
      break;
    }
    case CL_RS_ALPHABLENDENABLE: {
      const int v = value ? 1 : 0;
      if (g_rs_blend != v) {
        g_rs_blend = v;
        if (v) glEnable(GL_BLEND);
        else glDisable(GL_BLEND);
      }
      break;
    }
    case CL_RS_SRCBLEND: {
      const GLenum sb = map_d3d_blend(value);
      if (!g_rs_src_known || g_rs_src_blend != sb) {
        g_rs_src_known = true;
        g_rs_src_blend = sb;
        glBlendFunc(g_rs_src_blend, g_rs_dst_blend);
      }
      break;
    }
    case CL_RS_DESTBLEND: {
      const GLenum db = map_d3d_blend(value);
      if (!g_rs_dst_known || g_rs_dst_blend != db) {
        g_rs_dst_known = true;
        g_rs_dst_blend = db;
        glBlendFunc(g_rs_src_blend, g_rs_dst_blend);
      }
      break;
    }
    case CL_RS_CULLMODE: {
      const int v = static_cast<int>(value);
      if (g_rs_cull != v) {
        g_rs_cull = v;
        if (v == 1) { // D3DCULL_NONE
          glDisable(GL_CULL_FACE);
        } else {
          glEnable(GL_CULL_FACE);
          glCullFace(v == 2 ? GL_BACK : GL_FRONT);
        }
      }
      break;
    }
    case CL_RS_ZFUNC: {
      const GLenum fn = map_d3d_cmp(value);
      if (!g_rs_zfunc_known || g_rs_zfunc != fn) {
        g_rs_zfunc_known = true;
        g_rs_zfunc = fn;
        glDepthFunc(g_rs_zfunc);
      }
      break;
    }
    case CL_RS_ALPHATESTENABLE: {
      const float fv = value ? 1.0f : 0.0f;
      if (g_alpha_test[0] != fv) {
        g_alpha_test[0] = fv;
        mark_alpha_dirty();
      }
      break;
    }
    case CL_RS_ALPHAREF: {
      const float fv = static_cast<float>(value & 0xffU) / 255.0f;
      if (g_alpha_test[2] != fv) {
        g_alpha_test[2] = fv;
        mark_alpha_dirty();
      }
      break;
    }
    case CL_RS_ALPHAFUNC: {
      const float fv = static_cast<float>((value >= 1U && value <= 8U) ? value : 8U);
      if (g_alpha_test[1] != fv) {
        g_alpha_test[1] = fv;
        mark_alpha_dirty();
      }
      break;
    }
    case CL_RS_FOGENABLE: {
      const float fv = value ? 1.0f : 0.0f;
      if (g_c08_pack[3] != fv) {
        g_c08_pack[3] = fv;
        mark_uniform_dirty(UDIRTY_C08);
      }
      break;
    }
    case CL_RS_FOGCOLOR: {
      const float r = static_cast<float>((value >> 16) & 0xffU) / 255.0f;
      const float g = static_cast<float>((value >> 8) & 0xffU) / 255.0f;
      const float b = static_cast<float>(value & 0xffU) / 255.0f;
      if (g_fog_color[0] != r || g_fog_color[1] != g || g_fog_color[2] != b) {
        g_fog_color[0] = r;
        g_fog_color[1] = g;
        g_fog_color[2] = b;
        mark_uniform_dirty(UDIRTY_FOG_COLOR);
      }
      break;
    }
    case CL_RS_FOGSTART: {
      float f = 100.0f;
      memcpy(&f, &value, 4);
      if (g_fog_start != f) {
        g_fog_start = f;
        update_fog_uniforms();
      }
      break;
    }
    case CL_RS_FOGEND: {
      float f = 800.0f;
      memcpy(&f, &value, 4);
      if (g_fog_end != f) {
        g_fog_end = f;
        update_fog_uniforms();
      }
      break;
    }
    case CL_RS_LIGHTING: {
      const float fv = value ? 1.0f : 0.0f;
      if (g_emissive_flags[0] != fv) {
        g_emissive_flags[0] = fv;
        mark_uniform_dirty(UDIRTY_EMISSIVE);
      }
      break;
    }
    case CL_RS_AMBIENT: {
      const float r = static_cast<float>((value >> 16) & 0xffU) / 255.0f;
      const float g = static_cast<float>((value >> 8) & 0xffU) / 255.0f;
      const float b = static_cast<float>(value & 0xffU) / 255.0f;
      if (g_light_ambient[0] != r || g_light_ambient[1] != g || g_light_ambient[2] != b) {
        g_light_ambient[0] = r;
        g_light_ambient[1] = g;
        g_light_ambient[2] = b;
        mark_uniform_dirty(UDIRTY_C06);
      }
      break;
    }
    case CL_RS_ZBIAS: {
      // 0x004864a6 / 0x004de020 / 0x004de977 pass 4 (decal/shadow bias); 0x0048655c / 0x004de166 / 0x00540d49 pass 0.
      const uint32_t zb = (value <= 16U) ? value : 16U;
      const int want_en = (zb > 0U) ? 1 : 0;
      if (g_rs_poly_offset != want_en || g_rs_zbias != zb) {
        g_rs_poly_offset = want_en;
        g_rs_zbias = zb;
        if (want_en) {
          glEnable(GL_POLYGON_OFFSET_FILL);
          glPolygonOffset(-1.0f, -4.0f * static_cast<float>(zb));
        } else {
          glDisable(GL_POLYGON_OFFSET_FILL);
        }
      }
      break;
    }
    case CL_RS_COLORVERTEX: {
      // Material source routing is handled via d3d8_set_material_sources().
      break;
    }
    case CL_RS_FILLMODE:
    case CL_RS_SHADEMODE:
    case CL_RS_LASTPIXEL:
    case CL_RS_DITHERENABLE:
    case CL_RS_SPECULARENABLE:
    case CL_RS_TEXTUREFACTOR:
    case CL_RS_NORMALIZENORMALS:
    case CL_RS_DIFFUSEMATERIALSOURCE:
    case CL_RS_SPECULARMATERIALSOURCE:
    case CL_RS_AMBIENTMATERIALSOURCE:
    case CL_RS_EMISSIVEMATERIALSOURCE:
    case CL_RS_VERTEXBLEND:
      break;
    default:
      break;
  }
}

void d3d8_set_texture(uint32_t stage, const CLTexture* tex) {
  if (stage >= 2U) return;
  const bool has = (tex && tex->valid && tex->gl_id != 0U);
  if (stage == 0U) {
    const bool is_opq = has ? tex->is_opaque : true;
    if (g_has_tex0 != has) {
      g_has_tex0 = has;
      sync_c09_scale();
    }
    g_bound_tex0_opaque = is_opq;
    if (g_tex_bind.bind_stage(0U, tex, &g_internal_white_tex, VitaGLTexOps{})) {
      ++g_perf_tex_binds;
    }
    apply_stage_sampler_to_bound_tex(0U);
  } else {
    if (g_has_tex1 != has) {
      g_has_tex1 = has;
      mark_tss_dirty();
    }
    if (g_tex_bind.bind_stage(1U, tex, &g_internal_white_tex, VitaGLTexOps{})) {
      ++g_perf_tex_binds;
    }
    apply_stage_sampler_to_bound_tex(1U);
  }
}

static uint16_t* ensure_tex16_scratch(size_t npix) {
  if (npix > g_tex16_scratch_cap) {
    uint16_t* next = reinterpret_cast<uint16_t*>(realloc(g_tex16_scratch, npix * sizeof(uint16_t)));
    if (!next) return nullptr;
    g_tex16_scratch = next;
    g_tex16_scratch_cap = npix;
  }
  return g_tex16_scratch;
}

CLTexture d3d8_create_texture_rgba(uint32_t width, uint32_t height, const uint8_t* rgba, bool allow_16bit) {
  CLTexture tex{};
  if (!rgba || width == 0 || height == 0) return tex;

  const size_t npix = static_cast<size_t>(width) * height;
  bool all_opaque = true;
  bool binary_alpha = true;
  for (size_t i = 0; i < npix; ++i) {
    const uint8_t a = rgba[i * 4U + 3U];
    if (a != 255U) {
      all_opaque = false;
      if (a != 0U) {
        binary_alpha = false;
        break;
      }
    }
  }

  GLuint id = 0;
  glGenTextures(1, &id);
  if (id == 0) return tex;

  g_tex_bind.on_create_unit0(static_cast<uint32_t>(id), VitaGLTexOps{});
  g_bound_tex0_opaque = all_opaque;
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

  uint8_t fmt_bpp = 4U;
  if (allow_16bit && all_opaque) {
    uint16_t* dst16 = ensure_tex16_scratch(npix);
    if (dst16) {
      for (size_t i = 0; i < npix; ++i) {
        const uint32_t r = rgba[i * 4U + 0U];
        const uint32_t g = rgba[i * 4U + 1U];
        const uint32_t b = rgba[i * 4U + 2U];
        dst16[i] = static_cast<uint16_t>(((r >> 3U) << 11U) | ((g >> 2U) << 5U) | (b >> 3U));
      }
      glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, static_cast<GLsizei>(width),
                   static_cast<GLsizei>(height), 0, GL_RGB, GL_UNSIGNED_SHORT_5_6_5, dst16);
      fmt_bpp = 2U;
      ++g_tex_cnt_565;
    }
  } else if (allow_16bit && binary_alpha) {
    uint16_t* dst16 = ensure_tex16_scratch(npix);
    if (dst16) {
      for (size_t i = 0; i < npix; ++i) {
        const uint32_t r = rgba[i * 4U + 0U];
        const uint32_t g = rgba[i * 4U + 1U];
        const uint32_t b = rgba[i * 4U + 2U];
        const uint32_t a = (rgba[i * 4U + 3U] >= 128U) ? 1U : 0U;
        dst16[i] = static_cast<uint16_t>(((r >> 3U) << 11U) | ((g >> 3U) << 6U) | ((b >> 3U) << 1U) | a);
      }
      glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, static_cast<GLsizei>(width),
                   static_cast<GLsizei>(height), 0, GL_RGBA, GL_UNSIGNED_SHORT_5_5_5_1, dst16);
      fmt_bpp = 2U;
      ++g_tex_cnt_5551;
    }
  }
  if (fmt_bpp == 4U) {
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, static_cast<GLsizei>(width),
                 static_cast<GLsizei>(height), 0, GL_RGBA, GL_UNSIGNED_BYTE, rgba);
    ++g_tex_cnt_8888;
  }

  tex.gl_id = id;
  tex.width = width;
  tex.height = height;
  tex.valid = true;
  tex.is_opaque = all_opaque;
  tex.fmt_bpp = fmt_bpp;
  tex.wrap_u = 1U; // GL_REPEAT
  tex.wrap_v = 1U; // GL_REPEAT
  tex.min_f = 2U;  // GL_LINEAR
  tex.mag_f = 2U;  // GL_LINEAR
  return tex;
}

void d3d8_update_texture_rgba(CLTexture* tex, const uint8_t* rgba) {
  if (!tex || !tex->valid || tex->gl_id == 0U || !rgba) return;
  if (g_tex_bind.bind_stage(0U, tex, &g_internal_white_tex, VitaGLTexOps{})) {
    ++g_perf_tex_binds;
  }
  if (!g_has_tex0) {
    g_has_tex0 = true;
    sync_c09_scale();
  }
  g_bound_tex0_opaque = tex->is_opaque;
  glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0,
                  static_cast<GLsizei>(tex->width),
                  static_cast<GLsizei>(tex->height),
                  GL_RGBA, GL_UNSIGNED_BYTE, rgba);
}

void d3d8_destroy_texture(CLTexture* tex) {
  if (tex && tex->valid && tex->gl_id != 0) {
    GLuint id = tex->gl_id;
    bool cleared_s0 = false;
    bool cleared_s1 = false;
    g_tex_bind.on_destroy(tex, &g_internal_white_tex, VitaGLTexOps{}, cleared_s0, cleared_s1);
    if (cleared_s0) {
      g_bound_tex0_opaque = true;
      if (g_has_tex0) {
        g_has_tex0 = false;
        sync_c09_scale();
      }
    }
    if (cleared_s1 && g_has_tex1) {
      g_has_tex1 = false;
      mark_tss_dirty();
    }
    glDeleteTextures(1, &id);
    tex->gl_id = 0;
    tex->valid = false;
    tex->is_opaque = false;
    tex->fmt_bpp = 0U;
  }
}

static void bind_cl_shader_and_attribs(const uint8_t* base_ptr, bool use_vertex_color,
                                       bool is_skinned, bool verts_opaque,
                                       uint32_t mesh_max_bone_vec4) {
  // Determine if alpha test can actually discard any pixel.
  // ChaosLegion.exe sets D3DRS_ALPHATESTENABLE=1, ALPHAFUNC=GREATER(5), ALPHAREF=0 on ALL 3D submeshes,
  // even completely opaque stone walls/floors/characters. Bypassing discard when tex & alpha are opaque
  // re-enables PowerVR SGX543MP4+ TBDR Hardware HSR / Early-Z across 85%+ of the scene!
  const bool need_tss_gen = (g_tss_mode[1] > 0.5f && g_has_tex1) ||
                            (g_tss_mode[0] < 0.5f && !g_bound_tex0_opaque);
  const bool alpha_test_active = (g_alpha_test[0] > 0.5f && g_alpha_test[1] < 7.5f);
  const bool is_greater = (g_alpha_test[1] > 4.5f && g_alpha_test[1] < 5.5f);
  const bool s0_alpha_opaque = (g_tss_mode[0] < 0.5f) || g_bound_tex0_opaque;
  const bool guaranteed_no_discard =
      !alpha_test_active ||
      (is_greater && g_alpha_test[2] <= 0.0f && s0_alpha_opaque &&
       (!use_vertex_color || verts_opaque) && g_vs_const[4][3] > 0.02f &&
       (!need_tss_gen || !g_has_tex1 || g_tss_mode[3] < 0.5f));
  int fs_kind = 0; // 0 = opaque (HSR), 1 = fast GREATER cutout, 2 = general alpha+TSS, 3 = Stage-1 TSS opaque (HSR)
  if (need_tss_gen) {
    fs_kind = guaranteed_no_discard ? 3 : 2;
  } else if (!guaranteed_no_discard) {
    fs_kind = is_greater ? 1 : 2;
  }
  if (fs_kind == 0 || fs_kind == 3) {
    ++g_perf_hsr_opaque_draws;
  }
  if (is_skinned) {
    ++g_perf_hw_skin_draws;
  }

  const int pidx = d3d8_use_blended_no_fog_shader(is_skinned, use_vertex_color, fs_kind,
                                               g_c08_pack[3], g_rs_blend, g_rs_zwrite)
      ? PROG_STD_BLENDED_NO_FOG : (is_skinned ? 4 : 0) + fs_kind;
  ShaderProgState& p = g_progs[pidx];
  if (g_active_prog_idx != pidx) {
    g_active_prog_idx = pidx;
    glUseProgram(p.prog);
    ++g_perf_prog_switches;
    if (!p.tex0_bound) {
      if (p.loc_tex0 >= 0) {
        glUniform1i(p.loc_tex0, 0);
        ++g_perf_uniform_uploads;
      }
      if (p.loc_tex1 >= 0) {
        glUniform1i(p.loc_tex1, 1);
        ++g_perf_uniform_uploads;
      }
      p.tex0_bound = true;
    }
  }

  const float vf_want[4] = {
    use_vertex_color ? 1.0f : 0.0f,
    (use_vertex_color && g_mat_use_vtx_diff) ? 1.0f : 0.0f,
    (use_vertex_color && g_mat_use_vtx_amb) ? 1.0f : 0.0f,
    (use_vertex_color && g_mat_use_vtx_emis) ? 1.0f : 0.0f
  };
  if (memcmp(p.s_vtx_flags, vf_want, 16U) != 0) {
    p.dirty_mask |= UDIRTY_USE_VCOL;
  }

  // Upload only the bone slots actually referenced by this mesh (keeping dirty_bone_end
  // high-water tracking so any larger subsequent mesh still receives updated tail bones).
  uint32_t bone_cnt = 0U;
  if (is_skinned) {
    bone_cnt = (mesh_max_bone_vec4 > 0U) ? mesh_max_bone_vec4 : g_bone_vec4_hwm;
    if (bone_cnt < 3U) bone_cnt = 3U;
    if (bone_cnt > 72U) bone_cnt = 72U;
    // Round up to full 3-vec4 bone matrix boundary (clamped to 72).
    bone_cnt = ((bone_cnt + 2U) / 3U) * 3U;
    if (bone_cnt > 72U) bone_cnt = 72U;
    if (p.s_bone_vec4_cnt < bone_cnt) {
      if (bone_cnt > p.dirty_bone_end) {
        p.dirty_bone_end = bone_cnt;
      }
      p.dirty_mask |= UDIRTY_BONES;
    }
  }

  uint32_t d = p.dirty_mask;
  if (d != 0U) {
    if ((d & UDIRTY_WVP) && p.loc_wvp >= 0) {
      if (memcmp(p.s_wvp, &g_vs_const[16][0], 64U) != 0) {
        memcpy(p.s_wvp, &g_vs_const[16][0], 64U);
        glUniformMatrix4fv(p.loc_wvp, 1, GL_FALSE, p.s_wvp);
        ++g_perf_uniform_uploads;
      }
    }
    if ((d & UDIRTY_C04) && p.loc_c04 >= 0) {
      if (memcmp(p.s_c04, g_vs_const[4], 16U) != 0) {
        memcpy(p.s_c04, g_vs_const[4], 16U);
        glUniform4fv(p.loc_c04, 1, p.s_c04);
        ++g_perf_uniform_uploads;
      }
    }
    if ((d & UDIRTY_C06) && p.loc_c06 >= 0) {
      if (memcmp(p.s_c06, g_light_ambient, 16U) != 0) {
        memcpy(p.s_c06, g_light_ambient, 16U);
        glUniform4fv(p.loc_c06, 1, p.s_c06);
        ++g_perf_uniform_uploads;
      }
    }
    if ((d & UDIRTY_C08) && p.loc_c08 >= 0) {
      if (memcmp(p.s_c08, g_c08_pack, 16U) != 0) {
        memcpy(p.s_c08, g_c08_pack, 16U);
        glUniform4fv(p.loc_c08, 1, p.s_c08);
        ++g_perf_uniform_uploads;
      }
    }
    if ((d & UDIRTY_C09) && p.loc_c09 >= 0) {
      if (memcmp(p.s_c09, g_c09_pack, 16U) != 0) {
        memcpy(p.s_c09, g_c09_pack, 16U);
        glUniform4fv(p.loc_c09, 1, p.s_c09);
        ++g_perf_uniform_uploads;
      }
    }
    if ((d & UDIRTY_EMISSIVE) && p.loc_emissive_flags >= 0) {
      if (memcmp(p.s_emissive_flags, g_emissive_flags, 16U) != 0) {
        memcpy(p.s_emissive_flags, g_emissive_flags, 16U);
        glUniform4fv(p.loc_emissive_flags, 1, p.s_emissive_flags);
        ++g_perf_uniform_uploads;
      }
    }
    if ((d & UDIRTY_USE_VCOL) && p.loc_vtx_flags >= 0) {
      if (memcmp(p.s_vtx_flags, vf_want, 16U) != 0) {
        memcpy(p.s_vtx_flags, vf_want, 16U);
        glUniform4fv(p.loc_vtx_flags, 1, p.s_vtx_flags);
        ++g_perf_uniform_uploads;
      }
    }
    if ((d & UDIRTY_FOG_COLOR) && p.loc_fog_color >= 0) {
      const float fc_upload[4] = {
        g_fog_color[0], g_fog_color[1], g_fog_color[2],
        (fs_kind == 1) ? (g_alpha_test[2] + 0.001f) : 1.0f
      };
      if (memcmp(p.s_fog_color, fc_upload, 16U) != 0) {
        memcpy(p.s_fog_color, fc_upload, 16U);
        glUniform4fv(p.loc_fog_color, 1, p.s_fog_color);
        ++g_perf_uniform_uploads;
      }
    }
    if ((d & UDIRTY_ALPHA) && p.loc_alpha_test >= 0) {
      const float at_upload[4] = { g_alpha_test[0], g_alpha_test[1], g_alpha_test[2], 0.001f };
      if (memcmp(p.s_alpha_test, at_upload, 16U) != 0) {
        memcpy(p.s_alpha_test, at_upload, 16U);
        glUniform4fv(p.loc_alpha_test, 1, p.s_alpha_test);
        ++g_perf_uniform_uploads;
      }
    }
    if ((d & UDIRTY_TSS) && p.loc_tss_mode >= 0) {
      const float tss_upload[4] = {
        g_tss_mode[0],
        g_has_tex1 ? g_tss_mode[1] : 0.0f,
        g_tss_mode[2],
        g_has_tex1 ? g_tss_mode[3] : 0.0f
      };
      if (memcmp(p.s_tss_mode, tss_upload, 16U) != 0) {
        memcpy(p.s_tss_mode, tss_upload, 16U);
        glUniform4fv(p.loc_tss_mode, 1, p.s_tss_mode);
        ++g_perf_uniform_uploads;
      }
    }
    bool keep_bones_dirty = false;
    if ((d & UDIRTY_BONES) && is_skinned && p.loc_bones >= 0) {
      const size_t nbytes = static_cast<size_t>(bone_cnt) * 16U;
      if (p.s_bone_vec4_cnt < bone_cnt || memcmp(p.s_bones, g_bone_const, nbytes) != 0) {
        memcpy(p.s_bones, g_bone_const, nbytes);
        if (bone_cnt > p.s_bone_vec4_cnt) p.s_bone_vec4_cnt = bone_cnt;
        glUniform4fv(p.loc_bones, static_cast<GLsizei>(bone_cnt), &p.s_bones[0][0]);
        ++g_perf_uniform_uploads;
      }
      if (p.dirty_bone_end > bone_cnt) {
        keep_bones_dirty = true;
      } else {
        p.dirty_bone_end = 0U;
      }
    } else if (d & UDIRTY_BONES) {
      keep_bones_dirty = (p.dirty_bone_end != 0U);
    }
    p.dirty_mask = keep_bones_dirty ? UDIRTY_BONES : 0U;
  }

  const uint32_t want_mask = p.attrib_mask;
  if (g_enabled_attrib_mask != want_mask) {
    for (uint32_t a = 0U; a < 7U; ++a) {
      const uint32_t bit = 1U << a;
      if ((want_mask & bit) != (g_enabled_attrib_mask & bit)) {
        if (want_mask & bit) glEnableVertexAttribArray(a);
        else glDisableVertexAttribArray(a);
      }
    }
    g_enabled_attrib_mask = want_mask;
  }

  // For static VBOs (vbo != 0), skip redundant glVertexAttribPointer calls when unchanged.
  if (g_bound_vbo == 0U || g_last_attrib_vbo != g_bound_vbo ||
      g_last_attrib_ptr != base_ptr || g_last_attrib_skinned != is_skinned) {
    g_last_attrib_vbo = g_bound_vbo;
    g_last_attrib_ptr = base_ptr;
    g_last_attrib_skinned = is_skinned;
    if (is_skinned) {
      const GLsizei stride = static_cast<GLsizei>(sizeof(CLSkinnedVertex));
      glVertexAttribPointer(static_cast<GLuint>(p.attr_loc[0]), 3, GL_FLOAT, GL_FALSE, stride, base_ptr + offsetof(CLSkinnedVertex, x));
      glVertexAttribPointer(static_cast<GLuint>(p.attr_loc[1]), 3, GL_FLOAT, GL_FALSE, stride, base_ptr + offsetof(CLSkinnedVertex, nx));
      glVertexAttribPointer(static_cast<GLuint>(p.attr_loc[2]), 4, GL_UNSIGNED_BYTE, GL_TRUE, stride, base_ptr + offsetof(CLSkinnedVertex, diffuse_abgr));
      glVertexAttribPointer(static_cast<GLuint>(p.attr_loc[3]), 2, GL_FLOAT, GL_FALSE, stride, base_ptr + offsetof(CLSkinnedVertex, u));
      glVertexAttribPointer(static_cast<GLuint>(p.attr_loc[4]), 2, GL_FLOAT, GL_FALSE, stride, base_ptr + offsetof(CLSkinnedVertex, u1));
      glVertexAttribPointer(static_cast<GLuint>(p.attr_loc[5]), 4, GL_FLOAT, GL_FALSE, stride, base_ptr + offsetof(CLSkinnedVertex, w0));
      glVertexAttribPointer(static_cast<GLuint>(p.attr_loc[6]), 4, GL_FLOAT, GL_FALSE, stride, base_ptr + offsetof(CLSkinnedVertex, bi0));
    } else {
      const GLsizei stride = static_cast<GLsizei>(sizeof(CLVertex));
      glVertexAttribPointer(static_cast<GLuint>(p.attr_loc[0]), 3, GL_FLOAT, GL_FALSE, stride, base_ptr + offsetof(CLVertex, x));
      glVertexAttribPointer(static_cast<GLuint>(p.attr_loc[1]), 3, GL_FLOAT, GL_FALSE, stride, base_ptr + offsetof(CLVertex, nx));
      glVertexAttribPointer(static_cast<GLuint>(p.attr_loc[2]), 4, GL_UNSIGNED_BYTE, GL_TRUE, stride, base_ptr + offsetof(CLVertex, diffuse_abgr));
      glVertexAttribPointer(static_cast<GLuint>(p.attr_loc[3]), 2, GL_FLOAT, GL_FALSE, stride, base_ptr + offsetof(CLVertex, u));
      glVertexAttribPointer(static_cast<GLuint>(p.attr_loc[4]), 2, GL_FLOAT, GL_FALSE, stride, base_ptr + offsetof(CLVertex, u1));
    }
  }
}

static void bind_vbo_ibo(GLuint vbo, GLuint ibo) {
  if (g_bound_vbo != vbo) {
    g_bound_vbo = vbo;
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
  }
  if (g_bound_ibo != ibo) {
    g_bound_ibo = ibo;
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ibo);
  }
}

CLStaticMeshGPU d3d8_upload_static_mesh(const CLVertex* vertices, uint32_t vertex_count,
                                        const uint16_t* indices, uint32_t index_count) {
  CLStaticMeshGPU out{};
  if (!vertices || !indices || vertex_count == 0 || index_count == 0) return out;

  bool all_v_opaque = true;
  for (uint32_t i = 0U; i < vertex_count; ++i) {
    if ((vertices[i].diffuse_abgr >> 24U) < 16U) {
      all_v_opaque = false;
      break;
    }
  }

  GLuint vbo = 0, ibo = 0;
  glGenBuffers(1, &vbo);
  glGenBuffers(1, &ibo);
  if (vbo == 0 || ibo == 0) {
    if (vbo) glDeleteBuffers(1, &vbo);
    if (ibo) glDeleteBuffers(1, &ibo);
    return out;
  }

  bind_vbo_ibo(vbo, ibo);
  glBufferData(GL_ARRAY_BUFFER,
               static_cast<GLsizeiptr>(vertex_count * sizeof(CLVertex)),
               vertices, GL_STATIC_DRAW);
  glBufferData(GL_ELEMENT_ARRAY_BUFFER,
               static_cast<GLsizeiptr>(index_count * sizeof(uint16_t)),
               indices, GL_STATIC_DRAW);
  bind_vbo_ibo(0, 0);

  out.vbo_id = vbo;
  out.ibo_id = ibo;
  out.index_count = index_count;
  out.max_bone_vec4 = 0U;
  out.valid = true;
  out.is_skinned = false;
  out.verts_opaque = all_v_opaque;
  return out;
}

CLStaticMeshGPU d3d8_upload_static_skinned_mesh(const CLSkinnedVertex* vertices, uint32_t vertex_count,
                                                const uint16_t* indices, uint32_t index_count,
                                                uint32_t max_bone_vec4) {
  CLStaticMeshGPU out{};
  if (!vertices || !indices || vertex_count == 0 || index_count == 0) return out;

  bool all_v_opaque = true;
  uint32_t max_b_v4 = (max_bone_vec4 >= 3U && max_bone_vec4 <= 72U) ? max_bone_vec4 : 3U;
  const bool scan_bones = (max_bone_vec4 == 0U);
  for (uint32_t i = 0U; i < vertex_count; ++i) {
    const CLSkinnedVertex& v = vertices[i];
    if (all_v_opaque && (v.diffuse_abgr >> 24U) < 16U) {
      all_v_opaque = false;
    }
    if (scan_bones) {
      const float ws[4] = { v.w0, v.w1, v.w2, v.w3 };
      const float bs[4] = { v.bi0, v.bi1, v.bi2, v.bi3 };
      for (int k = 0; k < 4; ++k) {
        if (ws[k] > 0.0f && isfinite(bs[k]) && bs[k] >= 0.0f && bs[k] <= 69.5f) {
          const uint32_t b_idx = (static_cast<uint32_t>(floorf(bs[k] + 0.5f)) / 3U) * 3U;
          const uint32_t end_v4 = (b_idx <= 69U) ? (b_idx + 3U) : 72U;
          if (end_v4 > max_b_v4) max_b_v4 = end_v4;
        }
      }
    }
  }
  max_b_v4 = ((max_b_v4 + 2U) / 3U) * 3U;
  if (max_b_v4 > 72U) max_b_v4 = 72U;

  GLuint vbo = 0, ibo = 0;
  glGenBuffers(1, &vbo);
  glGenBuffers(1, &ibo);
  if (vbo == 0 || ibo == 0) {
    if (vbo) glDeleteBuffers(1, &vbo);
    if (ibo) glDeleteBuffers(1, &ibo);
    return out;
  }

  bind_vbo_ibo(vbo, ibo);
  glBufferData(GL_ARRAY_BUFFER,
               static_cast<GLsizeiptr>(vertex_count * sizeof(CLSkinnedVertex)),
               vertices, GL_STATIC_DRAW);
  glBufferData(GL_ELEMENT_ARRAY_BUFFER,
               static_cast<GLsizeiptr>(index_count * sizeof(uint16_t)),
               indices, GL_STATIC_DRAW);
  bind_vbo_ibo(0, 0);

  out.vbo_id = vbo;
  out.ibo_id = ibo;
  out.index_count = index_count;
  out.max_bone_vec4 = static_cast<uint8_t>(max_b_v4);
  out.valid = true;
  out.is_skinned = true;
  out.verts_opaque = all_v_opaque;
  return out;
}

void d3d8_draw_static_mesh(const CLStaticMeshGPU& mesh, bool use_vertex_color) {
  if (!g_progs[0].prog || !mesh.valid || mesh.vbo_id == 0 || mesh.ibo_id == 0 || mesh.index_count == 0) {
    return;
  }
  bind_vbo_ibo(mesh.vbo_id, mesh.ibo_id);
  bind_cl_shader_and_attribs(nullptr, use_vertex_color, mesh.is_skinned, mesh.verts_opaque,
                             mesh.max_bone_vec4);
  glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(mesh.index_count), GL_UNSIGNED_SHORT, nullptr);
}

void d3d8_destroy_static_mesh(CLStaticMeshGPU* mesh) {
  if (!mesh) return;
  if (mesh->vbo_id != 0) {
    if (g_bound_vbo == mesh->vbo_id) bind_vbo_ibo(0, g_bound_ibo);
    if (g_last_attrib_vbo == mesh->vbo_id) g_last_attrib_vbo = 0xffffffffU;
    GLuint id = mesh->vbo_id;
    glDeleteBuffers(1, &id);
    mesh->vbo_id = 0;
  }
  if (mesh->ibo_id != 0) {
    if (g_bound_ibo == mesh->ibo_id) bind_vbo_ibo(g_bound_vbo, 0);
    GLuint id = mesh->ibo_id;
    glDeleteBuffers(1, &id);
    mesh->ibo_id = 0;
  }
  mesh->index_count = 0;
  mesh->max_bone_vec4 = 0U;
  mesh->valid = false;
  mesh->is_skinned = false;
  mesh->verts_opaque = false;
}

void d3d8_draw_indexed_triangles(const CLVertex* vertices, uint32_t vertex_count,
                                 const uint16_t* indices, uint32_t index_count,
                                 bool use_vertex_color) {
  if (!g_progs[0].prog || !vertices || !indices || vertex_count == 0 || index_count == 0) return;
  bind_vbo_ibo(0, 0);
  bind_cl_shader_and_attribs(reinterpret_cast<const uint8_t*>(vertices), use_vertex_color, false, !use_vertex_color, 0U);
  glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(index_count), GL_UNSIGNED_SHORT, indices);
}

void d3d8_draw_skinned_triangles(const CLSkinnedVertex* vertices, uint32_t vertex_count,
                                 const uint16_t* indices, uint32_t index_count,
                                 bool use_vertex_color, uint32_t max_bone_vec4) {
  if (!g_progs[PROG_SKIN_OPAQUE].prog || !vertices || !indices || vertex_count == 0 || index_count == 0) return;
  bind_vbo_ibo(0, 0);
  bind_cl_shader_and_attribs(reinterpret_cast<const uint8_t*>(vertices), use_vertex_color, true, !use_vertex_color,
                             max_bone_vec4);
  glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(index_count), GL_UNSIGNED_SHORT, indices);
}

void d3d8_draw_primitives_up(uint32_t d3d_prim_type, const CLVertex* vertices,
                             uint32_t vertex_count, bool use_vertex_color) {
  if (!g_progs[0].prog || !vertices || vertex_count == 0) return;
  GLenum gl_mode = GL_TRIANGLES;
  switch (d3d_prim_type) {
    case 2U: gl_mode = GL_LINES; break;
    case 3U: gl_mode = GL_LINE_STRIP; break;
    case 4U: gl_mode = GL_TRIANGLES; break;
    case 5U: gl_mode = GL_TRIANGLE_STRIP; break;
    case 6U: gl_mode = GL_TRIANGLE_FAN; break;
    default: return;
  }
  bind_vbo_ibo(0, 0);
  if (vertex_count <= kVitaGLMaxDrawArraysVerts) {
    bind_cl_shader_and_attribs(reinterpret_cast<const uint8_t*>(vertices), use_vertex_color, false, !use_vertex_color, 0U);
    glDrawArrays(gl_mode, 0, static_cast<GLsizei>(vertex_count));
    return;
  }
  uint32_t pos = 0U;
  while (pos < vertex_count) {
    const CLDrawArraysChunk ch = d3d8_next_draw_arrays_chunk(d3d_prim_type, pos, vertex_count);
    if (ch.count == 0U) break;
    bind_cl_shader_and_attribs(reinterpret_cast<const uint8_t*>(vertices + ch.start),
                               use_vertex_color, false, !use_vertex_color, 0U);
    glDrawArrays(gl_mode, 0, static_cast<GLsizei>(ch.count));
    if (ch.next_start <= pos) break;
    pos = ch.next_start;
  }
}

void d3d8_get_and_reset_gl_stats(CLPerfGLStats* out) {
  if (out) {
    out->prog_switches = g_perf_prog_switches;
    out->tex_binds = g_perf_tex_binds;
    out->uniform_uploads = g_perf_uniform_uploads;
    out->hw_skin_draws = g_perf_hw_skin_draws;
    out->hsr_opaque_draws = g_perf_hsr_opaque_draws;
    out->tex_cnt_565 = g_tex_cnt_565;
    out->tex_cnt_5551 = g_tex_cnt_5551;
    out->tex_cnt_8888 = g_tex_cnt_8888;
  }
  g_perf_prog_switches = 0U;
  g_perf_tex_binds = 0U;
  g_perf_uniform_uploads = 0U;
  g_perf_hw_skin_draws = 0U;
  g_perf_hsr_opaque_draws = 0U;
}

bool d3d8_readback_rgba(uint8_t* dst_rgba, int width, int height) {
  if (!dst_rgba || width <= 0 || height <= 0) return false;
  glFinish();
  glReadPixels(0, 0, width, height, GL_RGBA, GL_UNSIGNED_BYTE, dst_rgba);
  return true;
}

void renderer_log_memory_stats(const char* tag) {
  SceKernelFreeMemorySizeInfo fmem{};
  fmem.size = sizeof(fmem);
  sceKernelGetFreeMemorySize(&fmem);
  const struct mallinfo mi = mallinfo();
  sceClibPrintf("[CL-MEM:%s] vgl(vram=%u/%u ram=%u/%u phy=%u/%u) "
                "free(user=%d cdram=%d phycont=%d) heap(arena=%d used=%d free=%d) tex(565=%u 5551=%u 8888=%u)\n",
                tag ? tag : "?",
                static_cast<unsigned>(vglMemFree(VGL_MEM_VRAM)),
                static_cast<unsigned>(vglMemTotal(VGL_MEM_VRAM)),
                static_cast<unsigned>(vglMemFree(VGL_MEM_RAM)),
                static_cast<unsigned>(vglMemTotal(VGL_MEM_RAM)),
                static_cast<unsigned>(vglMemFree(VGL_MEM_PHYCONT)),
                static_cast<unsigned>(vglMemTotal(VGL_MEM_PHYCONT)),
                fmem.size_user, fmem.size_cdram, fmem.size_phycont,
                mi.arena, mi.uordblks, mi.fordblks,
                g_tex_cnt_565, g_tex_cnt_5551, g_tex_cnt_8888);
}

void renderer_trim_scratch(void) {
  if (g_tex16_scratch) {
    free(g_tex16_scratch);
    g_tex16_scratch = nullptr;
    g_tex16_scratch_cap = 0U;
  }
}

} // namespace cl_vita
