#pragma once
#include "cl_types.h"
#include "../../../src/renderer/d3d8_vita.h"
#include <math.h>
#include <string.h>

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
  uint8_t n_weights;
  uint32_t pos_off;
  uint32_t w_off;
  uint32_t idx_off;
  uint32_t norm_off;
  uint32_t diff_off;
  uint32_t uv_off;
  uint32_t min_stride;
};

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

// Convert Chaos Legion D3D8 skinned VB vertices into 68-byte GPU CLSkinnedVertex records
// with F32 bone*3 indices, compacted non-zero-first weights, OOB/NaN/non-mult3 sanitization,
// renormalization when influences are dropped, and exact max_bone_vec4 tracking ([3..72]).
inline uint32_t convert_dip_skinned_to_gpu(
    cl_vita::CLSkinnedVertex* __restrict dst, const uint8_t* __restrict vsrc, uint32_t avail_v,
    uint32_t stride, const VitaVSDeclInfo* vs_decl,
    bool has_norm, uint32_t norm_off, bool has_diff, uint32_t diff_off, bool has_uv, uint32_t uv_off) {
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

} // namespace cl_decomp
