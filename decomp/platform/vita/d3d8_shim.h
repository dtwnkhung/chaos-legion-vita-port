#pragma once
#include "cl_types.h"
#include "../../../src/renderer/d3d8_vita.h"
#include <math.h>
#include <string.h>
#include <vector>

namespace cl_decomp {

void cl_vita_d3d_shutdown(void);
bool cl_vita_debug_dump_enabled(void);
bool cl_vita_debug_consume_start_pulse(void);
bool cl_vita_auto_step1_enabled(void);
bool cl_vita_auto_consume_start(void);
bool cl_vita_auto_consume_up(void);
bool cl_vita_auto_consume_down(void);
bool cl_vita_auto_consume_cross(void);
bool cl_vita_auto_consume_square(void);
bool cl_vita_auto_consume_circle(void);
bool cl_vita_auto_consume_ltrigger(void);
uint8_t cl_vita_auto_stick_x(void);
uint8_t cl_vita_auto_stick_y(void);
uint8_t cl_vita_auto_stick_rx(void);
bool cl_vita_verify_3d_enabled(void);
void cl_vita_verify_3d_dump(const char* vita_path);

// Pure host-testable D3D8 vertex shader declaration & GPU skinning conversion helpers.
// Shared identically between PS Vita d3d8_shim.cpp and host regression unit tests.

struct VitaVSDeclInfo {
  bool valid;
  bool skinned;
  bool has_norm;
  bool has_diff;
  bool has_uv;
  bool has_uv1;
  uint8_t n_weights;
  uint32_t pos_off;
  uint32_t w_off;
  uint32_t idx_off;
  uint32_t norm_off;
  uint32_t diff_off;
  uint32_t uv_off;
  uint32_t uv1_off;
  uint32_t min_stride;
};

struct VitaFvfLayout {
  bool has_norm;
  bool has_diff;
  bool has_uv;
  bool has_uv1;
  uint32_t norm_off;
  uint32_t diff_off;
  uint32_t uv_off;
  uint32_t uv1_off;
  uint32_t tex_count;
};

inline VitaFvfLayout vita_parse_fvf_layout(uint32_t fvf) {
  VitaFvfLayout l{};
  uint32_t off = 12U;
  switch (fvf & 0x0eU) {
    case 4U: off = 16U; break;
    case 6U: off = 16U; break;
    case 8U: off = 20U; break;
    case 0x0aU: off = 24U; break;
    case 0x0cU: off = 28U; break;
    case 0x0eU: off = 44U; break;
    default: off = 12U; break;
  }
  l.has_norm = (fvf & 0x10U) != 0U;
  l.norm_off = off;
  if (l.has_norm) off += 12U;
  if (fvf & 0x20U) off += 4U;
  l.has_diff = (fvf & 0x40U) != 0U;
  l.diff_off = off;
  if (l.has_diff) off += 4U;
  if (fvf & 0x80U) off += 4U;
  l.tex_count = (fvf >> 8U) & 0x0fU;
  l.has_uv = (l.tex_count >= 1U);
  l.uv_off = off;
  const uint32_t fmt0 = (fvf >> 16U) & 3U;
  const uint32_t uv0_sz = (fmt0 == 1U) ? 12U : ((fmt0 == 3U) ? 4U : ((fmt0 == 2U) ? 16U : 8U));
  l.has_uv1 = (l.tex_count >= 2U);
  l.uv1_off = off + uv0_sz;
  return l;
}

inline uint32_t vita_argb_to_abgr(uint32_t argb) {
  return (argb & 0xff00ff00U) | ((argb & 0xffU) << 16) | ((argb >> 16) & 0xffU);
}

inline void vita_parse_vs_decl(VitaVSDeclInfo& info, const uint32_t* decl) {
  memset(&info, 0, sizeof(info));
  info.valid = true;
  uint32_t byte_off = 0U;
  bool has_w = false;
  bool has_idx = false;
  uint8_t w_comps = 0U;
  uint8_t idx_comps = 0U;
  if (decl) {
    for (int i = 0; i < 32 && decl[i] != 0xffffffffU; ++i) {
      const uint32_t tok = decl[i];
      const uint32_t tok_type = (tok >> 29U) & 7U;
      if (tok_type == 2U) {
        if ((tok & 0x10000000U) != 0U) {
          byte_off += ((tok >> 16U) & 0xfU) * 4U;
        } else {
          const uint32_t dtype = (tok >> 16U) & 0xfU;
          const uint32_t reg = tok & 0xfU;
          uint32_t sz = 0U;
          if (dtype == 0U) sz = 4U;
          else if (dtype == 1U) sz = 8U;
          else if (dtype == 2U) sz = 12U;
          else if (dtype == 3U) sz = 16U;
          else if (dtype == 4U) sz = 4U;
          if (reg == 0U) {
            info.pos_off = byte_off;
          } else if (reg == 1U && dtype <= 3U && !has_w && dtype != 2U) {
            // Skinned decls declare reg 1 as FLOAT4 (dtype==3), FLOAT2 (1), or FLOAT1 (0).
            // Unskinned decls declare reg 1 as FLOAT3 normal (dtype==2).
            info.w_off = byte_off;
            w_comps = static_cast<uint8_t>(dtype + 1U);
            has_w = true;
          } else if (reg == 2U && dtype <= 3U && has_w && !has_idx) {
            info.idx_off = byte_off;
            idx_comps = static_cast<uint8_t>(dtype + 1U);
            has_idx = true;
          } else if ((reg == 3U || (reg == 1U && !has_w)) && dtype == 2U && !info.has_norm) {
            info.has_norm = true;
            info.norm_off = byte_off;
          } else if ((reg == 2U || reg == 3U) && dtype == 4U && !info.has_diff) {
            info.has_diff = true;
            info.diff_off = byte_off;
          } else if ((reg == 2U || reg == 4U || reg == 6U) && dtype == 1U && !info.has_uv) {
            info.has_uv = true;
            info.uv_off = byte_off;
          } else if (reg >= 2U && dtype == 1U && info.has_uv && !info.has_uv1) {
            info.has_uv1 = true;
            info.uv1_off = byte_off;
          }
          byte_off += sz;
        }
      }
    }
  }
  info.min_stride = byte_off;
  if (has_w && has_idx) {
    info.skinned = true;
    const uint8_t n = (w_comps < idx_comps) ? w_comps : idx_comps;
    info.n_weights = (n >= 1U && n <= 4U) ? n : 4U;
  }
}

// Snap a raw D3D8 bone*3 float index to a valid multiple-of-3 palette slot in [0, 69].
// Returns -1 if NaN/Inf or out of range (< -0.5 or > 69.5).
inline int vita_sanitize_bone_vec4_index(float raw_bm3) {
  if (!isfinite(raw_bm3) || raw_bm3 < -0.5f || raw_bm3 > 69.5f) {
    return -1;
  }
  int r = static_cast<int>(floorf(raw_bm3 + 0.5f));
  if (r < 0 || r > 69) {
    return -1;
  }
  // Every 3x4 bone matrix occupies 3 consecutive float4 slots (0, 3, 6, ..., 69).
  r = (r / 3) * 3;
  return r;
}

// Convert Chaos Legion D3D8 unskinned VB vertices into 44-byte GPU CLVertex records (UV0 + UV1).
inline void convert_dip_unskinned_to_gpu(
    cl_vita::CLVertex* __restrict dst, const uint8_t* __restrict vsrc, uint32_t avail_v,
    uint32_t stride, bool has_norm, uint32_t norm_off, bool has_diff, uint32_t diff_off,
    bool has_uv, uint32_t uv_off, bool has_uv1 = false, uint32_t uv1_off = 0U) {
  const bool use_norm = (has_norm && norm_off + 12U <= stride);
  const bool use_diff = (has_diff && diff_off + 4U <= stride);
  const bool use_uv = (has_uv && uv_off + 8U <= stride);
  const bool use_uv1 = (has_uv1 && uv1_off + 8U <= stride);

  // Fast path: standard Pos(12) + Norm(12) + UV0(8) = 32 bytes (1-UV unskinned game meshes)
  if (use_norm && !use_diff && use_uv && !use_uv1 && norm_off == 12U && uv_off == 24U) {
    for (uint32_t i = 0U; i < avail_v; ++i) {
      const float* fp = reinterpret_cast<const float*>(vsrc + static_cast<size_t>(i) * stride);
      dst[i].x = fp[0]; dst[i].y = fp[1]; dst[i].z = fp[2];
      dst[i].nx = fp[3]; dst[i].ny = fp[4]; dst[i].nz = fp[5];
      dst[i].diffuse_abgr = 0xffffffffU;
      dst[i].u = fp[6]; dst[i].v = fp[7];
      dst[i].u1 = fp[6]; dst[i].v1 = fp[7];
    }
    return;
  }
  // Fast path: standard Pos(12) + Norm(12) + Diff(4) + UV0(8) = 36 bytes
  if (use_norm && use_diff && use_uv && !use_uv1 && norm_off == 12U && diff_off == 24U && uv_off == 28U) {
    for (uint32_t i = 0U; i < avail_v; ++i) {
      const uint8_t* s = vsrc + static_cast<size_t>(i) * stride;
      const float* fp = reinterpret_cast<const float*>(s);
      dst[i].x = fp[0]; dst[i].y = fp[1]; dst[i].z = fp[2];
      dst[i].nx = fp[3]; dst[i].ny = fp[4]; dst[i].nz = fp[5];
      uint32_t argb = 0xffffffffU;
      memcpy(&argb, s + 24U, 4U);
      dst[i].diffuse_abgr = vita_argb_to_abgr(argb);
      dst[i].u = fp[7]; dst[i].v = fp[8];
      dst[i].u1 = fp[7]; dst[i].v1 = fp[8];
    }
    return;
  }

  for (uint32_t i = 0U; i < avail_v; ++i) {
    const uint8_t* s = vsrc + static_cast<size_t>(i) * stride;
    float p[3];
    memcpy(p, s, 12U);
    dst[i].x = p[0]; dst[i].y = p[1]; dst[i].z = p[2];
    if (use_norm) {
      float n[3];
      memcpy(n, s + norm_off, 12U);
      dst[i].nx = n[0]; dst[i].ny = n[1]; dst[i].nz = n[2];
    } else {
      dst[i].nx = 0.0f; dst[i].ny = 1.0f; dst[i].nz = 0.0f;
    }
    if (use_diff) {
      uint32_t argb = 0xffffffffU;
      memcpy(&argb, s + diff_off, 4U);
      dst[i].diffuse_abgr = vita_argb_to_abgr(argb);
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

// Convert Chaos Legion D3D8 skinned VB vertices into 76-byte GPU CLSkinnedVertex records
// with F32 bone*3 indices, compacted non-zero-first weights, OOB/NaN/non-mult3 sanitization,
// renormalization when influences are dropped, exact max_bone_vec4 tracking ([3..72]), and UV1.
inline uint32_t convert_dip_skinned_to_gpu(
    cl_vita::CLSkinnedVertex* __restrict dst, const uint8_t* __restrict vsrc, uint32_t avail_v,
    uint32_t stride, const VitaVSDeclInfo* vs_decl,
    bool has_norm, uint32_t norm_off, bool has_diff, uint32_t diff_off, bool has_uv, uint32_t uv_off,
    bool has_uv1 = false, uint32_t uv1_off = 0U) {
  const uint32_t pos_off = vs_decl ? vs_decl->pos_off : 0U;
  const uint32_t w_off = vs_decl ? vs_decl->w_off : 12U;
  const uint32_t idx_off = vs_decl ? vs_decl->idx_off : 28U;
  uint32_t n_inf = (vs_decl && vs_decl->n_weights >= 1U && vs_decl->n_weights <= 4U)
                       ? static_cast<uint32_t>(vs_decl->n_weights)
                       : 4U;
  while (n_inf > 0U && (w_off + n_inf * 4U > stride || idx_off + n_inf * 4U > stride)) {
    --n_inf;
  }
  const bool use_pos = (pos_off + 12U <= stride);
  const bool use_norm = (has_norm && norm_off + 12U <= stride);
  const bool use_diff = (has_diff && diff_off + 4U <= stride);
  const bool use_uv = (has_uv && uv_off + 8U <= stride);
  const bool use_uv1 = (has_uv1 && uv1_off + 8U <= stride);

  uint32_t max_bone_vec4 = 3U;
  for (uint32_t i = 0U; i < avail_v; ++i) {
    const uint8_t* s = vsrc + static_cast<size_t>(i) * stride;
    cl_vita::CLSkinnedVertex& out = dst[i];
    if (use_pos) {
      float p[3];
      memcpy(p, s + pos_off, 12U);
      out.x = p[0]; out.y = p[1]; out.z = p[2];
    } else {
      out.x = 0.0f; out.y = 0.0f; out.z = 0.0f;
    }
    if (use_norm) {
      float n[3];
      memcpy(n, s + norm_off, 12U);
      out.nx = n[0]; out.ny = n[1]; out.nz = n[2];
    } else {
      out.nx = 0.0f; out.ny = 1.0f; out.nz = 0.0f;
    }
    if (use_diff) {
      uint32_t argb = 0xffffffffU;
      memcpy(&argb, s + diff_off, 4U);
      out.diffuse_abgr = vita_argb_to_abgr(argb);
    } else {
      out.diffuse_abgr = 0xffffffffU;
    }
    if (use_uv) {
      float uv[2];
      memcpy(uv, s + uv_off, 8U);
      out.u = uv[0]; out.v = uv[1];
    } else {
      out.u = 0.0f; out.v = 0.0f;
    }
    if (use_uv1) {
      float uv1[2];
      memcpy(uv1, s + uv1_off, 8U);
      out.u1 = uv1[0]; out.v1 = uv1[1];
    } else {
      out.u1 = out.u; out.v1 = out.v;
    }

    float w_in[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
    float bm3_in[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
    if (n_inf > 0U) {
      memcpy(w_in, s + w_off, static_cast<size_t>(n_inf) * 4U);
      memcpy(bm3_in, s + idx_off, static_cast<size_t>(n_inf) * 4U);
    }

    // Compact valid finite positive bone influences to front so GPU shader early-out is lossless.
    float cw[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
    float ci[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
    int out_k = 0;
    float wsum = 0.0f;
    for (uint32_t k = 0U; k < n_inf; ++k) {
      const float wk = w_in[k];
      if (!isfinite(wk) || wk <= 0.0f) continue;
      const int r = vita_sanitize_bone_vec4_index(bm3_in[k]);
      if (r < 0) continue;
      cw[out_k] = wk;
      ci[out_k] = static_cast<float>(r);
      wsum += wk;
      const uint32_t end_v4 = static_cast<uint32_t>(r + 3);
      if (end_v4 > max_bone_vec4) max_bone_vec4 = end_v4;
      ++out_k;
    }
    if (!isfinite(wsum) || wsum <= 1e-5f || out_k == 0) {
      cw[0] = 1.0f; cw[1] = 0.0f; cw[2] = 0.0f; cw[3] = 0.0f;
      ci[0] = 0.0f; ci[1] = 0.0f; ci[2] = 0.0f; ci[3] = 0.0f;
    } else if (fabsf(wsum - 1.0f) > 1e-4f) {
      const float inv = 1.0f / wsum;
      for (int k = 0; k < out_k; ++k) {
        cw[k] *= inv;
      }
    }
    out.w0 = cw[0]; out.w1 = cw[1]; out.w2 = cw[2]; out.w3 = cw[3];
    out.bi0 = ci[0]; out.bi1 = ci[1]; out.bi2 = ci[2]; out.bi3 = ci[3];
  }
  return (max_bone_vec4 > 72U) ? 72U : max_bone_vec4;
}

// 0x00542340 (CL_D3DX_CreateTextureFromFile) & 0x00542380 (CL_D3DX_CreateTextureFromMemory):
// Original EXE calls D3DXCreateTextureFromFile[InMemory]Ex with Width=D3DX_DEFAULT (-1, 0x54236d/0x5423b1),
// Height=D3DX_DEFAULT (-1, 0x54236b/0x5423af), Filter=D3DX_FILTER_NONE (1, 0x54235f/0x54239f).
// On D3D8 hardware, D3DX8 rounds NPOT dimensions (e.g. 1024x384 stage atlases -> 1024x512,
// 512x448 UI -> 512x512) up to the next power of two and copies the source unscaled into the
// top-left (0,0)..(src_w,src_h) region without rescaling UV coordinates.
inline uint32_t vita_d3dx_next_pow2(uint32_t v) {
  if (v <= 1U) return 1U;
  uint32_t p = 1U;
  while (p < v && p < 4096U) p <<= 1U;
  return p;
}

inline bool vita_d3dx_pad_pow2_rgba(uint32_t& w, uint32_t& h, std::vector<uint8_t>& rgba) {
  if (w == 0U || h == 0U) return false;
  const uint32_t pw = vita_d3dx_next_pow2(w);
  const uint32_t ph = vita_d3dx_next_pow2(h);
  if (pw == w && ph == h) return false;
  const size_t src_px = static_cast<size_t>(w) * h;
  if (rgba.size() < src_px * 4U) return false;

  bool all_opaque = true;
  for (size_t i = 0U; i < src_px; ++i) {
    if (rgba[i * 4U + 3U] != 255U) {
      all_opaque = false;
      break;
    }
  }

  const size_t dst_px = static_cast<size_t>(pw) * ph;
  std::vector<uint8_t> padded(dst_px * 4U, 0U);
  if (all_opaque) {
    // Keep RGB=0 in the padded margin while preserving alpha=255 so opaque stage atlases
    // stay RGB565 with PowerVR SGX543 Early-Z/HSR enabled.
    for (size_t i = 0U; i < dst_px; ++i) {
      padded[i * 4U + 3U] = 255U;
    }
  }
  const size_t row_bytes = static_cast<size_t>(w) * 4U;
  for (uint32_t y = 0U; y < h; ++y) {
    memcpy(padded.data() + static_cast<size_t>(y) * pw * 4U,
           rgba.data() + static_cast<size_t>(y) * row_bytes,
           row_bytes);
  }
  rgba.swap(padded);
  w = pw;
  h = ph;
  return true;
}

// ============================================================================
// Pure host-testable D3D8 Fixed-Function State Machine (R12-R2)
// Shared identically between PS Vita d3d8_shim.cpp and host shim unit tests.
// ============================================================================

struct VitaD3D8StageState {
  uint32_t color_op = 1U;       // D3DTOP_DISABLE (stage 0 init to 4=MODULATE)
  uint32_t color_arg1 = 2U;     // D3DTA_TEXTURE
  uint32_t color_arg2 = 1U;     // D3DTA_CURRENT
  uint32_t alpha_op = 1U;       // D3DTOP_DISABLE (stage 0 init to 2=SELECTARG1)
  uint32_t alpha_arg1 = 2U;     // D3DTA_TEXTURE
  uint32_t alpha_arg2 = 1U;     // D3DTA_CURRENT
  uint32_t texcoord_idx = 0U;   // stage index
  uint32_t address_u = 1U;      // D3DTADDRESS_WRAP
  uint32_t address_v = 1U;      // D3DTADDRESS_WRAP
  uint32_t mag_filter = 2U;     // D3DTEXF_LINEAR
  uint32_t min_filter = 2U;     // D3DTEXF_LINEAR
  uint32_t mip_filter = 0U;     // D3DTEXF_NONE
};

struct VitaD3D8FixedFuncState {
  VitaD3D8StageState tss[4]{};
  // D3DRS defaults (matching D3D8 spec and CL_D3D_InitRenderStates 0x00540c00)
  uint32_t fill_mode = 3U;          // CL_RS_FILLMODE (8): D3DFILL_SOLID
  uint32_t shade_mode = 2U;         // CL_RS_SHADEMODE (9): D3DSHADE_GOURAUD
  uint32_t last_pixel = 1U;         // CL_RS_LASTPIXEL (0x10): TRUE
  uint32_t dither_enable = 0U;      // CL_RS_DITHERENABLE (0x1a): FALSE
  uint32_t specular_enable = 0U;    // CL_RS_SPECULARENABLE (0x1d): FALSE
  uint32_t zbias = 0U;              // CL_RS_ZBIAS (0x2f): 0..16
  uint32_t texture_factor = 0xffffffffU; // CL_RS_TEXTUREFACTOR (0x3c)
  uint32_t color_vertex = 1U;       // CL_RS_COLORVERTEX (0x8d): TRUE
  uint32_t normalize_normals = 0U;  // CL_RS_NORMALIZENORMALS (0x8f): FALSE
  uint32_t diffuse_mat_src = 1U;    // CL_RS_DIFFUSEMATERIALSOURCE (0x91): D3DMCS_COLOR1
  uint32_t specular_mat_src = 2U;   // CL_RS_SPECULARMATERIALSOURCE (0x92): D3DMCS_COLOR2
  uint32_t ambient_mat_src = 0U;    // CL_RS_AMBIENTMATERIALSOURCE (0x93): D3DMCS_MATERIAL
  uint32_t emissive_mat_src = 0U;   // CL_RS_EMISSIVEMATERIALSOURCE (0x94): D3DMCS_MATERIAL
  uint32_t vertex_blend = 0U;       // CL_RS_VERTEXBLEND (0x97): D3DVBF_DISABLE

  VitaD3D8FixedFuncState() {
    reset();
  }

  void reset() {
    for (uint32_t i = 0U; i < 4U; ++i) {
      tss[i] = VitaD3D8StageState{};
      tss[i].texcoord_idx = i;
    }
    tss[0].color_op = 4U; // D3DTOP_MODULATE
    tss[0].alpha_op = 2U; // D3DTOP_SELECTARG1
    fill_mode = 3U;
    shade_mode = 2U;
    last_pixel = 1U;
    dither_enable = 0U;
    specular_enable = 0U;
    zbias = 0U;
    texture_factor = 0xffffffffU;
    color_vertex = 1U;
    normalize_normals = 0U;
    diffuse_mat_src = 1U;
    specular_mat_src = 2U;
    ambient_mat_src = 0U;
    emissive_mat_src = 0U;
    vertex_blend = 0U;
  }

  void set_rs(uint32_t state, uint32_t value) {
    switch (state) {
      case cl_vita::CL_RS_FILLMODE: fill_mode = value; break;
      case cl_vita::CL_RS_SHADEMODE: shade_mode = value; break;
      case cl_vita::CL_RS_LASTPIXEL: last_pixel = value; break;
      case cl_vita::CL_RS_DITHERENABLE: dither_enable = value; break;
      case cl_vita::CL_RS_SPECULARENABLE: specular_enable = value; break;
      case cl_vita::CL_RS_ZBIAS: zbias = (value <= 16U) ? value : 16U; break;
      case cl_vita::CL_RS_TEXTUREFACTOR: texture_factor = value; break;
      case cl_vita::CL_RS_COLORVERTEX: color_vertex = value; break;
      case cl_vita::CL_RS_NORMALIZENORMALS: normalize_normals = value; break;
      case cl_vita::CL_RS_DIFFUSEMATERIALSOURCE: diffuse_mat_src = value; break;
      case cl_vita::CL_RS_SPECULARMATERIALSOURCE: specular_mat_src = value; break;
      case cl_vita::CL_RS_AMBIENTMATERIALSOURCE: ambient_mat_src = value; break;
      case cl_vita::CL_RS_EMISSIVEMATERIALSOURCE: emissive_mat_src = value; break;
      case cl_vita::CL_RS_VERTEXBLEND: vertex_blend = value; break;
      default: break;
    }
  }

  bool set_tss(uint32_t stage, uint32_t type, uint32_t value) {
    if (stage >= 4U) return false;
    VitaD3D8StageState& s = tss[stage];
    switch (type) {
      case 0x01U: if (s.color_op == value) return false; s.color_op = value; return true;
      case 0x02U: if (s.color_arg1 == value) return false; s.color_arg1 = value; return true;
      case 0x03U: if (s.color_arg2 == value) return false; s.color_arg2 = value; return true;
      case 0x04U: if (s.alpha_op == value) return false; s.alpha_op = value; return true;
      case 0x05U: if (s.alpha_arg1 == value) return false; s.alpha_arg1 = value; return true;
      case 0x06U: if (s.alpha_arg2 == value) return false; s.alpha_arg2 = value; return true;
      case 0x0bU: if (s.texcoord_idx == value) return false; s.texcoord_idx = value; return true;
      case 0x0dU: if (s.address_u == value) return false; s.address_u = value; return true;
      case 0x0eU: if (s.address_v == value) return false; s.address_v = value; return true;
      case 0x10U: if (s.mag_filter == value) return false; s.mag_filter = value; return true;
      case 0x11U: if (s.min_filter == value) return false; s.min_filter = value; return true;
      case 0x12U: if (s.mip_filter == value) return false; s.mip_filter = value; return true;
      default: return false;
    }
  }

  // Per-channel D3D8 material source resolution:
  // When COLORVERTEX==0 -> all channels use MATERIAL.
  // When COLORVERTEX==1 -> COLOR1(1) uses vertex diffuse if has_diff; COLOR2(2) uses vertex specular
  // if has_spec else falls back to MATERIAL (matching D3D8 spec; used at 0x004dff30 / 0x0054d8af).
  void resolve_material_sources(bool has_diff, bool has_spec,
                                bool& out_use_vtx_diff, bool& out_use_vtx_amb,
                                bool& out_use_vtx_emis) const {
    if (color_vertex == 0U) {
      out_use_vtx_diff = false;
      out_use_vtx_amb = false;
      out_use_vtx_emis = false;
      return;
    }
    (void)has_spec; // Chaos Legion FVF streams carry D3DFVF_DIFFUSE (COLOR1) only, never COLOR2.
    out_use_vtx_diff = (diffuse_mat_src == 1U && has_diff);
    out_use_vtx_amb = (ambient_mat_src == 1U && has_diff);
    out_use_vtx_emis = (emissive_mat_src == 1U && has_diff);
  }

  bool stage0_uses_texture_rgb() const {
    const uint32_t op = tss[0].color_op;
    if (op == 1U) return false; // D3DTOP_DISABLE
    if (op == 2U) return ((tss[0].color_arg1 & 0x0fU) == 2U); // SELECTARG1(TEXTURE)
    if (op == 3U) return ((tss[0].color_arg2 & 0x0fU) == 2U); // SELECTARG2(TEXTURE)
    return true;
  }

  float stage0_color_scale() const {
    return (tss[0].color_op == 5U) ? 2.0f : 1.0f; // D3DTOP_MODULATE2X
  }

  // Bit 0 (1): force v_color.rgb = 1 (SELECTARG1(TEXTURE))
  // Bit 1 (2): force v_color.a   = 1 (ALPHAOP=SELECTARG1(TEXTURE))
  // Bit 2 (4): Stage 0 TEXCOORDINDEX != 0 -> select in_uv1
  // Bit 3 (8): Stage 1 TEXCOORDINDEX != 0 -> select in_uv1
  uint32_t resolve_stage0_vs_mode() const {
    uint32_t mode = 0U;
    if (tss[0].color_op == 2U && (tss[0].color_arg1 & 0x0fU) == 2U) {
      mode |= 1U;
    }
    if (tss[0].alpha_op == 2U && (tss[0].alpha_arg1 & 0x0fU) == 2U) {
      mode |= 2U;
    }
    if ((tss[0].texcoord_idx & 3U) != 0U) {
      mode |= 4U;
    }
    if ((tss[1].texcoord_idx & 3U) != 0U) {
      mode |= 8U;
    }
    return mode;
  }

  // Select UV channel (0 or 1) for stage 0 or 1 matching VS u_emissive_flags.y bits 2..3.
  uint32_t resolve_stage_uv_index(uint32_t stage) const {
    if (stage >= 2U) return 0U;
    return ((tss[stage].texcoord_idx & 3U) != 0U) ? 1U : 0U;
  }

  void select_stage_uv(uint32_t stage, const cl_vita::CLVertex& v, float out_uv[2]) const {
    if (resolve_stage_uv_index(stage) != 0U) {
      out_uv[0] = v.u1;
      out_uv[1] = v.v1;
    } else {
      out_uv[0] = v.u;
      out_uv[1] = v.v;
    }
  }

  // Returns true if Stage 0 output alpha multiplies/samples tex0.a, false if diffuse.a only.
  bool resolve_stage0_alpha_use_tex() const {
    if (tss[0].color_op == 1U) return false; // Stage 0 disabled -> diffuse alpha
    const uint32_t aop = tss[0].alpha_op;
    if (aop == 1U) return false; // D3DTOP_DISABLE -> diffuse alpha
    if (aop == 2U) return ((tss[0].alpha_arg1 & 0x0fU) == 2U); // SELECTARG1
    if (aop == 3U) return ((tss[0].alpha_arg2 & 0x0fU) == 2U); // SELECTARG2
    return true; // MODULATE / ADD / etc.
  }

  void resolve_stage1_combiner(uint32_t& out_color_op, bool& out_arg1_comp, uint32_t& out_alpha_op) const {
    if (tss[0].color_op == 1U || tss[1].color_op == 1U) {
      out_color_op = 0U;
      out_arg1_comp = false;
      out_alpha_op = 0U;
      return;
    }
    out_color_op = tss[1].color_op;
    out_arg1_comp = ((tss[1].color_arg1 & 0x10U) != 0U); // D3DTA_COMPLEMENT (0x0054b1d4)
    out_alpha_op = (tss[1].alpha_op == 1U) ? 0U : tss[1].alpha_op;
  }

  void resolve_zbias_offset(bool& out_enable, float& out_factor, float& out_units) const {
    out_enable = (zbias > 0U);
    out_factor = out_enable ? -1.0f : 0.0f;
    out_units = out_enable ? (-4.0f * static_cast<float>(zbias)) : 0.0f;
  }

  // Exact D3D8 2-stage fixed-function combiner evaluation in [0,1] RGBA (for CPU rasterizer & host tests).
  void eval_combiner_rgba(const float diffuse[4], const float tex0[4], bool has_tex0,
                          const float tex1[4], bool has_tex1, float out_rgba[4]) const {
    auto clamp01 = [](float v) -> float { return (v < 0.0f) ? 0.0f : ((v > 1.0f) ? 1.0f : v); };
    float tfac[4] = {
      static_cast<float>((texture_factor >> 16U) & 0xffU) / 255.0f,
      static_cast<float>((texture_factor >> 8U) & 0xffU) / 255.0f,
      static_cast<float>(texture_factor & 0xffU) / 255.0f,
      static_cast<float>((texture_factor >> 24U) & 0xffU) / 255.0f
    };
    auto pick_arg = [&](uint32_t arg, const float cur[4], const float tex[4], bool has_t, float dst[4]) {
      const uint32_t src = arg & 0x0fU;
      if (src == 0U) { memcpy(dst, diffuse, 16U); }
      else if (src == 1U) { memcpy(dst, cur, 16U); }
      else if (src == 2U && has_t) { memcpy(dst, tex, 16U); }
      else if (src == 4U) { memcpy(dst, tfac, 16U); }
      else { dst[0] = dst[1] = dst[2] = dst[3] = 1.0f; }
      if ((arg & 0x10U) != 0U) { // D3DTA_COMPLEMENT
        for (int c = 0; c < 4; ++c) dst[c] = 1.0f - dst[c];
      }
    };
    float cur[4] = { diffuse[0], diffuse[1], diffuse[2], diffuse[3] };
    for (int st = 0; st < 2; ++st) {
      const VitaD3D8StageState& s = tss[st];
      if (s.color_op == 1U) break; // D3DTOP_DISABLE stops cascade
      const float* tx = (st == 0) ? tex0 : tex1;
      const bool ht = (st == 0) ? has_tex0 : has_tex1;
      float a1[4], a2[4];
      pick_arg(s.color_arg1, cur, tx, ht, a1);
      pick_arg(s.color_arg2, cur, tx, ht, a2);
      float next_rgb[3] = { cur[0], cur[1], cur[2] };
      switch (s.color_op) {
        case 2U: // SELECTARG1
          for (int c = 0; c < 3; ++c) next_rgb[c] = clamp01(a1[c]);
          break;
        case 3U: // SELECTARG2
          for (int c = 0; c < 3; ++c) next_rgb[c] = clamp01(a2[c]);
          break;
        case 4U: // MODULATE
          for (int c = 0; c < 3; ++c) next_rgb[c] = clamp01(a1[c] * a2[c]);
          break;
        case 5U: // MODULATE2X
          for (int c = 0; c < 3; ++c) next_rgb[c] = clamp01(a1[c] * a2[c] * 2.0f);
          break;
        case 7U: // ADD
          for (int c = 0; c < 3; ++c) next_rgb[c] = clamp01(a1[c] + a2[c]);
          break;
        case 8U: // ADDSIGNED
          for (int c = 0; c < 3; ++c) next_rgb[c] = clamp01(a1[c] + a2[c] - 0.5f);
          break;
        case 24U: { // DOTPRODUCT3
          const float dp = clamp01((a1[0] * 2.0f - 1.0f) * (a2[0] * 2.0f - 1.0f) +
                                   (a1[1] * 2.0f - 1.0f) * (a2[1] * 2.0f - 1.0f) +
                                   (a1[2] * 2.0f - 1.0f) * (a2[2] * 2.0f - 1.0f));
          next_rgb[0] = next_rgb[1] = next_rgb[2] = dp;
          break;
        }
        default:
          for (int c = 0; c < 3; ++c) next_rgb[c] = clamp01(a1[c] * a2[c]);
          break;
      }
      float aa1[4], aa2[4];
      pick_arg(s.alpha_arg1, cur, tx, ht, aa1);
      pick_arg(s.alpha_arg2, cur, tx, ht, aa2);
      float next_a = cur[3];
      switch (s.alpha_op) {
        case 1U: break; // DISABLE -> keep cur[3]
        case 2U: next_a = clamp01(aa1[3]); break;
        case 3U: next_a = clamp01(aa2[3]); break;
        case 4U: next_a = clamp01(aa1[3] * aa2[3]); break;
        case 7U: next_a = clamp01(aa1[3] + aa2[3]); break;
        case 8U: next_a = clamp01(aa1[3] + aa2[3] - 0.5f); break;
        default: next_a = clamp01(aa1[3] * aa2[3]); break;
      }
      cur[0] = next_rgb[0];
      cur[1] = next_rgb[1];
      cur[2] = next_rgb[2];
      cur[3] = next_a;
    }
    memcpy(out_rgba, cur, 16U);
  }
};

// Pure host-testable D3D8 shim texture-stage cache (mirrors d3d8_shim.cpp stage tracking).
// Clears all 8 stage slots and CPU tex0/tex1 pointers whenever a texture shim is released,
// preventing stale pointer hits if a new texture is allocated at the same heap address.
struct VitaD3D8TexStageCache {
  const cl_vita::CLTexture* last_hw_tex[8] = {};
  const void* cpu_tex[2] = {};

  void reset_hw() {
    memset(last_hw_tex, 0, sizeof(last_hw_tex));
  }

  void invalidate_stage0_hw() {
    last_hw_tex[0] = nullptr;
  }

  void set_cpu_tex(uint32_t stage, const void* shim_ptr) {
    if (stage < 2U) cpu_tex[stage] = shim_ptr;
  }

  bool is_hw_cached(uint32_t stage, const cl_vita::CLTexture* ct) const {
    return (stage < 8U) && (last_hw_tex[stage] == ct);
  }

  void set_hw_tex(uint32_t stage, const cl_vita::CLTexture* ct) {
    if (stage < 8U) last_hw_tex[stage] = ct;
  }

  void invalidate_released(const void* shim_ptr, const cl_vita::CLTexture* hw_tex) {
    if (cpu_tex[0] == shim_ptr) cpu_tex[0] = nullptr;
    if (cpu_tex[1] == shim_ptr) cpu_tex[1] = nullptr;
    for (uint32_t s = 0U; s < 8U; ++s) {
      if (last_hw_tex[s] == hw_tex) last_hw_tex[s] = nullptr;
    }
  }
};

} // namespace cl_decomp
