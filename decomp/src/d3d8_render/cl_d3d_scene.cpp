#include "cl_types.h"
#include "cl_globals.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

namespace cl_decomp {

extern "C" void*    CL_CDECL CL_TexObj_GetD3DTex(void* tex_entry);
extern "C" void     CL_CDECL CL_D3D_SetVertexShader(uint32_t shader_handle);
extern "C" void     CL_CDECL CL_D3D_UpdateTexCoordStream(void* dst_vb, uint32_t dst_fvf, uint32_t dst_stride, const void* src_vb, uint32_t src_fvf, uint32_t src_stride, int32_t n_verts, int32_t dst_coord_idx, int32_t src_coord_idx);
extern "C" void     CL_CDECL CL_D3D_UpdateBumpTangentStream(void* dst_vb, uint32_t dst_fvf, uint32_t dst_stride, const void* src_vb, uint32_t src_fvf, uint32_t src_stride, int32_t n_verts, uint32_t use_xformed_pos);
extern "C" void     CL_CDECL CL_D3D_ApplyStageClampModes(const void* mat_ent, uint32_t stage);
extern "C" uint32_t CL_CDECL CL_D3D_DrawMeshEnvPass(void* mesh_prim, const void* src_mesh, const void* mat_ent, const float* light_mat_colors, void* tex2, const float* light_dir, const float* cam_dir, const float* c9_color, uint32_t has_spec, int32_t shader_idx);
extern "C" uint32_t CL_CDECL CL_D3D_DrawMeshBumpPass(void* mesh_prim, const void* src_mesh, const void* mat_arr, int32_t mat_idx, const float* light_mat_colors, void* tex0, void* tex2, const float* light_dir, const float* cam_dir, const float* c9_color, uint32_t has_spec, int32_t shader_idx);
extern "C" uint32_t CL_CDECL CL_D3D_DrawMeshBasicPass(void* mesh_prim, const void* mat_ent, const float* light_dir, const float* light_col, const void* unused_4, uint32_t has_spec, int32_t shader_idx);
extern "C" void     CL_CDECL CL_D3D_ClearFogVertexShaderConst(void); // 0x00549460

extern "C" void*    CL_CDECL CL_Fvf_GetFieldPtr(void* base_ptr, uint32_t fvf, uint32_t mask);
extern "C" void*    CL_CDECL CL_Fvf_GetNormalPtr(void* base_ptr, uint32_t fvf);
extern "C" void*    CL_CDECL CL_Fvf_GetTexCoordPtr(void* base_ptr, uint32_t fvf, uint32_t coord_idx);
extern "C" int32_t  CL_CDECL CL_Cpc_FindBoneById(const void* bone_list, int32_t id, uint32_t start_idx);
extern "C" int32_t  CL_CDECL CL_Shader_MaxFixedMatrices(void);
extern "C" const uint8_t* CL_CDECL CL_GetActiveCpcBase(void);
extern "C" float*   CL_STDCALL CL_Mat4_Mul(float* out, const float* a, const float* b);
extern "C" float*   CL_CDECL CL_Mat4_Transpose(float* out, const float* in);
extern "C" float*   CL_CDECL CL_Vec3_Normalize(float* out, const float* in);
extern "C" void     CL_CDECL CL_2DTex_FreeHandle(uintptr_t tex_handle);

namespace {

// helper: D3D8 device global accessor
inline void* get_dev() {
  return reinterpret_cast<void*>(CL_GLOBAL_VAR(uintptr_t, g_D3DDeviceGlobal, 0x00b4dbd0));
}

// helper: D3D8 SetTransform wrapper
inline void d3d_set_transform(uint32_t state, const float* m) {
  void* dev = get_dev();
  if (!dev) return;
  void** vt = *reinterpret_cast<void***>(dev);
  typedef int32_t (CL_STDCALL *PFN)(void*, uint32_t, const float*);
  reinterpret_cast<PFN>(vt[0x94 / 4])(dev, state, m);
}

// helper: D3D8 SetMaterial wrapper
inline void d3d_set_material(const void* mat44) {
  void* dev = get_dev();
  if (!dev) return;
  void** vt = *reinterpret_cast<void***>(dev);
  typedef int32_t (CL_STDCALL *PFN)(void*, const void*);
  reinterpret_cast<PFN>(vt[0xa8 / 4])(dev, mat44);
}

// helper: D3D8 SetRenderState wrapper
inline void d3d_set_rs(uint32_t state, uint32_t val) {
  void* dev = get_dev();
  if (!dev) return;
  void** vt = *reinterpret_cast<void***>(dev);
  typedef int32_t (CL_STDCALL *PFN)(void*, uint32_t, uint32_t);
  reinterpret_cast<PFN>(vt[0xc8 / 4])(dev, state, val);
}

// helper: D3D8 SetTexture wrapper
inline void d3d_set_tex(uint32_t stage, void* tex) {
  void* dev = get_dev();
  if (!dev) return;
  void** vt = *reinterpret_cast<void***>(dev);
  typedef int32_t (CL_STDCALL *PFN)(void*, uint32_t, void*);
  reinterpret_cast<PFN>(vt[0xf4 / 4])(dev, stage, tex);
}

// helper: D3D8 SetTextureStageState wrapper
inline void d3d_set_tss(uint32_t stage, uint32_t type, uint32_t val) {
  void* dev = get_dev();
  if (!dev) return;
  void** vt = *reinterpret_cast<void***>(dev);
  typedef int32_t (CL_STDCALL *PFN)(void*, uint32_t, uint32_t, uint32_t);
  reinterpret_cast<PFN>(vt[0xfc / 4])(dev, stage, type, val);
}

// helper: D3D8 SetVertexShaderConstant wrapper
inline void d3d_set_vs_const(uint32_t reg, const float* data, uint32_t count) {
  void* dev = get_dev();
  if (!dev) return;
  void** vt = *reinterpret_cast<void***>(dev);
  typedef int32_t (CL_STDCALL *PFN)(void*, uint32_t, const float*, uint32_t);
  reinterpret_cast<PFN>(vt[0x13c / 4])(dev, reg, data, count);
}

// helper: D3D8 SetStreamSource wrapper
inline void d3d_set_stream(uint32_t stream, void* vb, uint32_t stride) {
  void* dev = get_dev();
  if (!dev) return;
  void** vt = *reinterpret_cast<void***>(dev);
  typedef int32_t (CL_STDCALL *PFN)(void*, uint32_t, void*, uint32_t);
  reinterpret_cast<PFN>(vt[0x14c / 4])(dev, stream, vb, stride);
}

// helper: D3D8 SetIndices wrapper
inline void d3d_set_indices(void* ib, uint32_t base_vtx) {
  void* dev = get_dev();
  if (!dev) return;
  void** vt = *reinterpret_cast<void***>(dev);
  typedef int32_t (CL_STDCALL *PFN)(void*, void*, uint32_t);
  reinterpret_cast<PFN>(vt[0x154 / 4])(dev, ib, base_vtx);
}

// helper: D3D8 SetPixelShader wrapper
inline void d3d_set_ps(uint32_t handle) {
  void* dev = get_dev();
  if (!dev) return;
  void** vt = *reinterpret_cast<void***>(dev);
  typedef int32_t (CL_STDCALL *PFN)(void*, uint32_t);
  reinterpret_cast<PFN>(vt[0x160 / 4])(dev, handle);
}

// helper: D3D8 SetPixelShaderConstant wrapper
inline void d3d_set_ps_const(uint32_t reg, const float* data, uint32_t count) {
  void* dev = get_dev();
  if (!dev) return;
  void** vt = *reinterpret_cast<void***>(dev);
  typedef int32_t (CL_STDCALL *PFN)(void*, uint32_t, const float*, uint32_t);
  reinterpret_cast<PFN>(vt[0x16c / 4])(dev, reg, data, count);
}

// helper: D3D8 DrawIndexedPrimitive wrapper
inline void d3d_draw_indexed(uint32_t prim_type, uint32_t min_idx, uint32_t num_verts,
                             uint32_t start_idx, uint32_t prim_cnt) {
  void* dev = get_dev();
  if (!dev) return;
  void** vt = *reinterpret_cast<void***>(dev);
  typedef int32_t (CL_STDCALL *PFN)(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
  reinterpret_cast<PFN>(vt[0x11c / 4])(dev, prim_type, min_idx, num_verts, start_idx, prim_cnt);
}

// helper: D3D8 buffer Lock wrapper
inline void* com_lock(void* buf) {
  void* locked = nullptr;
  void** vt = *reinterpret_cast<void***>(buf);
  typedef int32_t (CL_STDCALL *PFN)(void*, uint32_t, uint32_t, void**, uint32_t);
  reinterpret_cast<PFN>(vt[0x2c / 4])(buf, 0U, 0U, &locked, 0U);
  return locked;
}

// helper: D3D8 buffer Unlock wrapper
inline void com_unlock(void* buf) {
  void** vt = *reinterpret_cast<void***>(buf);
  typedef int32_t (CL_STDCALL *PFN)(void*);
  reinterpret_cast<PFN>(vt[0x30 / 4])(buf);
}

// helper: D3D8 texture GetLevelDesc wrapper
inline void tex_get_level_desc(void* tex, uint32_t* out_wh) {
  uint32_t desc[8]{};
  void** vt = *reinterpret_cast<void***>(tex);
  typedef int32_t (CL_STDCALL *PFN)(void*, uint32_t, uint32_t*);
  reinterpret_cast<PFN>(vt[0x38 / 4])(tex, 0U, desc);
  out_wh[0] = desc[6];
  out_wh[1] = desc[7];
}

// helper: 3D position transform by 4x4 matrix
inline void vec3_transform_coord(float* out, const float* in, const float* m) {
  const float x = in[0], y = in[1], z = in[2];
  const float rx = x * m[0] + y * m[4] + z * m[8] + m[12];
  const float ry = x * m[1] + y * m[5] + z * m[9] + m[13];
  const float rz = x * m[2] + y * m[6] + z * m[10] + m[14];
  const float rw = x * m[3] + y * m[7] + z * m[11] + m[15];
  if (rw != 0.0f && rw != 1.0f) {
    out[0] = rx / rw;
    out[1] = ry / rw;
    out[2] = rz / rw;
  } else {
    out[0] = rx;
    out[1] = ry;
    out[2] = rz;
  }
}

// helper: 3D normal transform by 4x4 matrix upper 3x3
inline void vec3_transform_normal(float* out, const float* in, const float* m) {
  const float x = in[0], y = in[1], z = in[2];
  out[0] = x * m[0] + y * m[4] + z * m[8];
  out[1] = x * m[1] + y * m[5] + z * m[9];
  out[2] = x * m[2] + y * m[6] + z * m[10];
}

// helper: decode primitive vertex buffer ptr32
inline uint32_t* get_prim_vb(const uint32_t* p) { return cl_ptr32_decode<uint32_t>(p[0]); }
// helper: decode primitive index buffer ptr32
inline uint32_t* get_prim_ib(const uint32_t* p) { return cl_ptr32_decode<uint32_t>(p[1]); }

// helper: relocate CPC scene offset or 64-bit tagged ptr32
template <typename T>
inline T* reloc_sm_ptr(uint32_t val32) {
  if (val32 == 0U) return nullptr;
#if INTPTR_MAX == INT32_MAX
  return reinterpret_cast<T*>(static_cast<uintptr_t>(val32));
#else
  if ((val32 & 0x80000000U) != 0U) return cl_ptr32_decode<T>(val32);
  const uint8_t* base = CL_GetActiveCpcBase();
  return base ? reinterpret_cast<T*>(const_cast<uint8_t*>(base + val32)) : nullptr;
#endif
}

} // namespace

// helper: pack float[3] ambient color [0..1] into 24-bit RGB D3DRS_AMBIENT
inline uint32_t pack_ambient_rgb24(const float* amb) {
  const int32_t ar = static_cast<int32_t>(amb[0] * 255.0f) & 0xff;
  const int32_t ag = static_cast<int32_t>(amb[1] * 255.0f) & 0xff;
  const int32_t ab = static_cast<int32_t>(amb[2] * 255.0f) & 0xff;
  return static_cast<uint32_t>(((ar << 8) | ag) << 8 | ab);
}

// 0x00551b50 FUN_00551b50 (CL_Fvf_GetPosPtr)
// @verified: emu_ab
// @vita: yes
extern "C" void* CL_CDECL CL_Fvf_GetPosPtr(void* vb, uint32_t fvf) {
  return CL_Fvf_GetFieldPtr(vb, fvf, 2U);
}

// 0x00542500 FUN_00542500 (CL_TexEntry_GetD3DTex)
// @verified: emu_ab
// @vita: yes
extern "C" void* CL_CDECL CL_TexEntry_GetD3DTex(const void* tex_entry, const void* mat_stage) {
  if (!tex_entry) return nullptr; // 0x542505: test %esi,%esi; je 0x542548
  const uint8_t* te = static_cast<const uint8_t*>(tex_entry);
  const uint32_t* st = static_cast<const uint32_t*>(mat_stage);
  if (st[0] == 2U) {
    const int32_t frame = atoi(reinterpret_cast<const char*>(st) + 4);
    for (int32_t i = 0; i < frame; ++i) {
      uint32_t next_h = 0U;
      memcpy(&next_h, te + 4U, 4U);
      te = next_h ? cl_ptr32_decode<const uint8_t>(next_h) : nullptr;
      if (!te) return nullptr; // 0x542533: test %esi,%esi; je 0x542548
    }
    if (!te) return nullptr; // 0x54253c: test %esi,%esi; je 0x542548
  }
  return CL_TexObj_GetD3DTex(const_cast<uint8_t*>(te));
}

extern "C" void CL_CDECL CL_Scene_InvertMat4(float* dst, const float* src);

// 0x00543bf0 FUN_00543bf0 (CL_Mat4_InvRigid)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Mat4_InvRigid(float* out, const float* m) {
  float mm[16];
  memcpy(mm, m, sizeof(mm));
  float tmp[16]{};
  for (int r = 0; r < 4; ++r) {
    for (int c = 0; c < 4; ++c) {
      tmp[r * 4 + c] = mm[c * 4 + r];
    }
  }
  tmp[3] = 0.0f;
  tmp[7] = 0.0f;
  tmp[11] = 0.0f;
  tmp[15] = 1.0f;
  tmp[12] = -(tmp[0] * mm[12] + tmp[4] * mm[13] + tmp[8] * mm[14]);
  tmp[13] = -(tmp[1] * mm[12] + tmp[5] * mm[13] + tmp[9] * mm[14]);
  tmp[14] = -(tmp[2] * mm[12] + tmp[6] * mm[13] + tmp[10] * mm[14]);
  extern void CL_CDECL CL_Mat4_Copy(void* dst, const void* src);
  CL_Mat4_Copy(out, tmp);
}

// 0x00544310 FUN_00544310 (CL_Vec3_Length)
// @verified: emu_ab
// @vita: yes
extern "C" float CL_CDECL CL_Vec3_Length(const float* v) {
  const float len2 = v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
  return (len2 != 0.0f) ? sqrtf(len2) : 0.0f;
}

// 0x005494e0 FUN_005494e0 (CL_D3D_SoftwareSkinAndXform)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3D_SoftwareSkinAndXform(
    void* dst_vb, uint32_t dst_fvf, uint32_t dst_stride,
    const void* src_vb, uint32_t src_fvf, uint32_t src_stride,
    int32_t n_verts, const float* bone_mats, const uint16_t* idx_map,
    const uint32_t* blend_tracks, const float* blend_weights, int32_t n_blends,
    uint32_t tangent_flag) {
  if (n_verts <= 0) return;
  const uint32_t has_norm = ((dst_fvf & 0xffU) >> 4) & 1U;
  const uint32_t has_tan = ((src_fvf >> 0xd) & 1U) & tangent_flag;

  int32_t n_weights = 0;
  const uint32_t pos_type = src_fvf & 0x0eU;
  if (pos_type == 2U) n_weights = 1;
  else if (pos_type == 6U) n_weights = 2;
  else if (pos_type == 8U) n_weights = 3;
  else if (pos_type == 0x0aU) n_weights = 4;
  else if (pos_type == 0x0cU) n_weights = 5;

  uint8_t* dcur = reinterpret_cast<uint8_t*>(CL_Fvf_GetPosPtr(dst_vb, dst_fvf));
  const uint8_t* scur = reinterpret_cast<const uint8_t*>(src_vb);
  float* tan_out = CL_GLOBAL_PTR(float, g_SkinTangentBase, 0x01b88900);
  float* bin_buf = reinterpret_cast<float*>(CL_GLOBAL_PTR(uint32_t, g_BumpBinormalFallback, 0x01be0740));
  float* pos_buf = CL_GLOBAL_PTR(float, g_SkinTransformedPos, 0x01bfdc08);

  const uint16_t* map_ptr = idx_map;
  for (int32_t v = 0; v < n_verts; ++v) {
    const float* sp = reinterpret_cast<const float*>(CL_Fvf_GetFieldPtr(const_cast<uint8_t*>(scur), src_fvf, 2U));
    const float* sn = has_norm ? reinterpret_cast<const float*>(CL_Fvf_GetNormalPtr(const_cast<uint8_t*>(scur), src_fvf)) : nullptr;
    const float* st = has_tan ? reinterpret_cast<const float*>(CL_Fvf_GetFieldPtr(const_cast<uint8_t*>(scur), src_fvf, 0x2000U)) : nullptr;

    float bp[3] = { sp[0], sp[1], sp[2] };
    float bn[3] = { sn ? sn[0] : 0.0f, sn ? sn[1] : 0.0f, sn ? sn[2] : 0.0f };
    if (n_blends > 0 && map_ptr) {
      const uint16_t m_idx = *map_ptr;
      for (int32_t bi = 0; bi < n_blends; ++bi) {
        const uint8_t* bobj = cl_ptr32_decode<uint8_t>(blend_tracks[bi]);
        const uint16_t* bmap = cl_ptr32_decode<uint16_t>(*reinterpret_cast<const uint32_t*>(bobj + 0x80));
        const uint16_t bv = bmap[m_idx];
        if (bv != 0xffffU) {
          const float w = blend_weights[bi];
          const float* bpos = cl_ptr32_decode<float>(*reinterpret_cast<const uint32_t*>(bobj + 0x88)) + bv * 3;
          bp[0] += (bpos[0] - bp[0]) * w;
          bp[1] += (bpos[1] - bp[1]) * w;
          bp[2] += (bpos[2] - bp[2]) * w;
          if (sn) {
            const float* bnrm = cl_ptr32_decode<float>(*reinterpret_cast<const uint32_t*>(bobj + 0x90)) + bv * 3;
            bn[0] += (bnrm[0] - bn[0]) * w;
            bn[1] += (bnrm[1] - bn[1]) * w;
            bn[2] += (bnrm[2] - bn[2]) * w;
          }
        }
      }
    }

    float xp[3]{}, xn[3]{};
    float xt[9]{};
    const bool is_indexed = (src_fvf & 0x1000U) != 0U;
    if (!is_indexed && n_weights < 2) { // 0x5495f8: test $0x10,%bh; je 0x549bff
      vec3_transform_coord(xp, bp, bone_mats);
      if (sn) vec3_transform_normal(xn, bn, bone_mats);
      if (st) {
        vec3_transform_normal(xt + 0, st + 0, bone_mats);
        vec3_transform_normal(xt + 3, st + 3, bone_mats);
        vec3_transform_normal(xt + 6, st + 6, bone_mats);
      }
    } else {
      float weights[6]{};
      const int32_t cnt = is_indexed ? (n_weights - 1) : n_weights;
      float rem = 1.0f;
      const float* wsrc = reinterpret_cast<const float*>(scur + 12);
      for (int32_t k = 0; k < cnt - 1; ++k) {
        weights[k] = wsrc[k];
        rem -= wsrc[k];
      }
      if (cnt > 0) weights[cnt - 1] = rem;
      uint32_t packed_idx = is_indexed ? *reinterpret_cast<const uint32_t*>(wsrc + (cnt - 1)) : 0U;

      for (int32_t k = 0; k < cnt; ++k) {
        const float w = weights[k];
        const uint32_t bone_id = is_indexed ? (packed_idx & 0xffU) : static_cast<uint32_t>(k);
        if (is_indexed) packed_idx >>= 8;
        if (w > 0.0f) {
          const float* bm = bone_mats + bone_id * 16;
          float tv[3]{};
          vec3_transform_coord(tv, bp, bm);
          xp[0] += tv[0] * w; xp[1] += tv[1] * w; xp[2] += tv[2] * w;
          if (sn) {
            vec3_transform_normal(tv, bn, bm);
            xn[0] += tv[0] * w; xn[1] += tv[1] * w; xn[2] += tv[2] * w;
          }
          if (st) {
            for (int c = 0; c < 3; ++c) {
              vec3_transform_normal(tv, st + c * 3, bm);
              xt[c * 3 + 0] += tv[0] * w;
              xt[c * 3 + 1] += tv[1] * w;
              xt[c * 3 + 2] += tv[2] * w;
            }
          }
        }
      }
    }

    if (v < 10000) {
      pos_buf[v * 3 + 0] = xp[0];
      pos_buf[v * 3 + 1] = xp[1];
      pos_buf[v * 3 + 2] = xp[2];
      if (sn) {
        bin_buf[v * 3 + 0] = xn[0];
        bin_buf[v * 3 + 1] = xn[1];
        bin_buf[v * 3 + 2] = xn[2];
      }
      if (!is_indexed) {
        float* dp = reinterpret_cast<float*>(CL_Fvf_GetFieldPtr(dcur, dst_fvf, 2U));
        if (dp) { dp[0] = xp[0]; dp[1] = xp[1]; dp[2] = xp[2]; }
        if (sn) {
          float* dn = reinterpret_cast<float*>(CL_Fvf_GetNormalPtr(dcur, dst_fvf));
          if (dn) { dn[0] = xn[0]; dn[1] = xn[1]; dn[2] = xn[2]; }
        }
      }
      if (st) {
        memcpy(tan_out + v * 9, xt, 36U);
      }
    } else if (!is_indexed) {
      float* dp = reinterpret_cast<float*>(CL_Fvf_GetFieldPtr(dcur, dst_fvf, 2U));
      if (dp) { dp[0] = xp[0]; dp[1] = xp[1]; dp[2] = xp[2]; }
      if (sn) {
        float* dn = reinterpret_cast<float*>(CL_Fvf_GetNormalPtr(dcur, dst_fvf));
        if (dn) { dn[0] = xn[0]; dn[1] = xn[1]; dn[2] = xn[2]; }
      }
    }

    dcur += dst_stride;
    scur += src_stride;
    if (map_ptr) ++map_ptr;
  }
}

// 0x0054a5c0 FUN_0054a5c0 (CL_D3D_WriteShadowMeshVerts)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3D_WriteShadowMeshVerts(
    void* dst_vb, uint32_t dst_fvf, uint32_t dst_stride,
    const void*, uint32_t, uint32_t, int32_t n_verts) {
  const int32_t lim = (n_verts < 10000) ? n_verts : 10000;
  const int32_t write_nrm = (dst_fvf & 0x10U) ? 1 : 0;
  uint8_t* dst_p = reinterpret_cast<uint8_t*>(CL_Fvf_GetPosPtr(dst_vb, dst_fvf));
  const float* src_pos = CL_GLOBAL_PTR(float, g_SkinTransformedPos, 0x01bfdc08);
  if (!write_nrm) { // 0x54a5e8: test %ebp,%ebp; je 0x54a64d
    uint8_t* d = dst_p;
    for (int32_t i = 0; i < lim; ++i) {
      memcpy(d, src_pos + i * 3, 12U);
      d += dst_stride;
    }
    return;
  }
  uint8_t* dst_n = reinterpret_cast<uint8_t*>(CL_Fvf_GetNormalPtr(dst_vb, dst_fvf));
  const float* src_nrm = reinterpret_cast<const float*>(CL_GLOBAL_PTR(uint32_t, g_BumpBinormalFallback, 0x01be0740));
  for (int32_t i = 0; i < lim; ++i) {
    memcpy(dst_p + i * dst_stride, src_pos + i * 3, 12U);
    memcpy(dst_n + i * dst_stride, src_nrm + i * 3, 12U);
  }
}

// 0x0054a7c0 FUN_0054a7c0 (CL_D3D_UpdateSkinTangentStream)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3D_UpdateSkinTangentStream(
    void* dst_vb, uint32_t dst_fvf, uint32_t dst_stride,
    const void* src_vb, uint32_t src_fvf, uint32_t src_stride,
    const void* unused_sm4, int32_t n_verts, const void* unused_mat,
    float light_x, float light_y, float light_z,
    const uint32_t* surf_desc, uint32_t dst_coord_idx, uint32_t src_coord_idx) {
  (void)unused_sm4; (void)unused_mat;
  if ((dst_fvf & 0xf00U) == 0U || n_verts <= 0) return;
  uint8_t* dcur = reinterpret_cast<uint8_t*>(dst_vb);
  const uint8_t* scur = reinterpret_cast<const uint8_t*>(src_vb);
  const float* tan_vecs = CL_GLOBAL_PTR(float, g_SkinTangentBase, 0x01b88900);
  const uint32_t use_xform = CL_GLOBAL_VAR(uint32_t, g_BumpTangentSrcMode, 0x01bfdc04);
  const uint32_t tex_w = (surf_desc && surf_desc[6] != 0U) ? surf_desc[6] : 1U;
  const uint32_t tex_h = (surf_desc && surf_desc[7] != 0U) ? surf_desc[7] : 1U;
  for (int32_t i = 0; i < n_verts; ++i) {
    const float* m = use_xform
        ? (tan_vecs + i * 9)
        : reinterpret_cast<const float*>(CL_Fvf_GetFieldPtr(const_cast<uint8_t*>(scur), src_fvf, 0x2000U));
    float cx = light_x * m[0] + light_y * m[1] + light_z * m[2];
    float cy = light_x * m[3] + light_y * m[4] + light_z * m[5];
    float cz = light_x * m[6] + light_y * m[7] + light_z * m[8];
    const float az = fabsf(cz);
    float uv_off[2] = { (az > 1e-12f) ? (cx / az) : 0.0f, (az > 1e-12f) ? (cy / az) : 0.0f };
    const float len2d = sqrtf(uv_off[0] * uv_off[0] + uv_off[1] * uv_off[1]);
    if (len2d > 0.0f) {
      uv_off[0] /= len2d;
      uv_off[1] /= len2d;
    }
    const float* suv = reinterpret_cast<const float*>(CL_Fvf_GetTexCoordPtr(const_cast<uint8_t*>(scur), src_fvf, src_coord_idx));
    float* duv = reinterpret_cast<float*>(CL_Fvf_GetTexCoordPtr(dcur, dst_fvf, dst_coord_idx));
    if (suv && duv) {
      duv[0] = suv[0] + uv_off[0] / static_cast<float>(tex_w);
      duv[1] = suv[1] + uv_off[1] / static_cast<float>(tex_h);
    }
    dcur += dst_stride;
    scur += src_stride;
  }
}

// 0x0054aa60 FUN_0054aa60 (CL_D3D_CopyMorphTargetsToVB)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3D_CopyMorphTargetsToVB(
    void* prim_mesh, const void* sub_mesh,
    const uint32_t* blend_tracks, const float* blend_weights, int32_t n_blends) {
  const uint32_t* pm = reinterpret_cast<const uint32_t*>(prim_mesh);
  const uint32_t* sm = reinterpret_cast<const uint32_t*>(sub_mesh);
  void* vb = get_prim_vb(pm);
  uint8_t* dst = reinterpret_cast<uint8_t*>(com_lock(vb));
  const uint8_t* src = reloc_sm_ptr<uint8_t>(sm[0]);
  const int32_t n_verts = static_cast<int32_t>(sm[1]);
  const uint32_t d_fvf = pm[4], d_stride = pm[6];
  const uint32_t s_fvf = sm[5], s_stride = sm[7];
  const uint16_t* idx_map = reloc_sm_ptr<uint16_t>(sm[4]);

  for (int32_t i = 0; i < n_verts; ++i) {
    const float* sn = (d_fvf & 0x10U) ? reinterpret_cast<const float*>(CL_Fvf_GetNormalPtr(const_cast<uint8_t*>(src), s_fvf)) : nullptr;
    float* dn = (d_fvf & 0x10U) ? reinterpret_cast<float*>(CL_Fvf_GetNormalPtr(dst, d_fvf)) : nullptr;
    const float* sp = reinterpret_cast<const float*>(src);
    float bp[3] = { sp[0], sp[1], sp[2] };
    float bn[3] = { sn ? sn[0] : 0.0f, sn ? sn[1] : 0.0f, sn ? sn[2] : 0.0f };
    if (n_blends > 0 && idx_map) {
      const uint16_t m_idx = idx_map[i];
      for (int32_t bi = 0; bi < n_blends; ++bi) {
        const uint8_t* bobj = cl_ptr32_decode<uint8_t>(blend_tracks[bi]);
        const uint16_t* bmap = cl_ptr32_decode<uint16_t>(*reinterpret_cast<const uint32_t*>(bobj + 0x80));
        const uint16_t bv = bmap[m_idx];
        if (bv != 0xffffU) {
          const float w = blend_weights[bi];
          const float* bpos = cl_ptr32_decode<float>(*reinterpret_cast<const uint32_t*>(bobj + 0x88)) + bv * 3;
          bp[0] += (bpos[0] - bp[0]) * w;
          bp[1] += (bpos[1] - bp[1]) * w;
          bp[2] += (bpos[2] - bp[2]) * w;
          if (dn) {
            const float* bnrm = cl_ptr32_decode<float>(*reinterpret_cast<const uint32_t*>(bobj + 0x90)) + bv * 3;
            bn[0] += (bnrm[0] - bn[0]) * w;
            bn[1] += (bnrm[1] - bn[1]) * w;
            bn[2] += (bnrm[2] - bn[2]) * w;
          }
        }
      }
    }
    float* dp = reinterpret_cast<float*>(dst);
    dp[0] = bp[0]; dp[1] = bp[1]; dp[2] = bp[2];
    if (dn) { dn[0] = bn[0]; dn[1] = bn[1]; dn[2] = bn[2]; }
    dst += d_stride;
    src += s_stride;
  }
  com_unlock(vb);
}

// 0x0054ac70 FUN_0054ac70 (CL_D3D_SetupMaterialTextures)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_D3D_SetupMaterialTextures(
    void* prim_mesh, const void* sub_mesh, void* mat_entry,
    const void* tex_entries, const void* tex_cache_ptrs, int32_t specular_flag) {
  uint32_t* pm = reinterpret_cast<uint32_t*>(prim_mesh);
  const uint32_t* sm = reinterpret_cast<const uint32_t*>(sub_mesh);
  uint8_t* mat = reinterpret_cast<uint8_t*>(mat_entry);
  const int32_t n_stages = *reinterpret_cast<const int32_t*>(mat + 0x2a0);
  int32_t active_stage = 0;
  int32_t did_draw = 0;

  const uint32_t max_stages = CL_GLOBAL_VAR(uint32_t, g_D3DMaxTexStages, 0x00b4dd10);
  const uint32_t has_multitex = CL_GLOBAL_VAR(uint32_t, g_D3DHasMultitex, 0x00b4dd14);
  const uint32_t spec_cap = CL_GLOBAL_VAR(uint32_t, g_D3DSpecularCap, 0x00b4dd28);

  for (int32_t s = 0; s < n_stages; ++s) {
    uint32_t* st = reinterpret_cast<uint32_t*>(mat + (s + 4) * 0x38);
    if (st[1] >= 8U) st[1] = 0U;
    bool bind_tex = false;
    switch (st[0]) {
      case 0: case 4: case 5: case 6:
        break;
      case 1:
        d3d_set_tss(active_stage, 1U, specular_flag ? 5U : 4U);
        d3d_set_tss(active_stage, 4U, 4U);
        d3d_set_tss(active_stage, 5U, 2U);
        d3d_set_tss(active_stage, 6U, 0U);
        bind_tex = true;
        break;
      case 2:
        if (spec_cap == 0U) {
          d3d_set_tss(active_stage, 1U, (active_stage != 0) ? 4U : 2U);
          bind_tex = true;
        }
        break;
      case 3:
        d3d_set_tss(active_stage, 1U, (active_stage != 0) ? 4U : 2U);
        bind_tex = true;
        break;
      case 7:
        d3d_set_tss(active_stage, 1U, 4U);
        bind_tex = true;
        break;
      default:
        break;
    }

    if (st[0] != 0 && st[0] != 4 && st[0] != 5 && st[0] != 6 && (st[0] != 2 || spec_cap == 0U)) {
      d3d_set_tss(active_stage, 2U, 2U);
      d3d_set_tss(active_stage, 3U, 1U);
      const int32_t tidx = static_cast<int32_t>(st[3]);
      if (tidx < 0) {
        d3d_set_tex(active_stage, nullptr);
      } else {
        const uint32_t* tptrs = reinterpret_cast<const uint32_t*>(tex_cache_ptrs);
        void* cache_obj = cl_ptr32_decode<void>(tptrs[tidx]);
        const uint8_t* tent = reinterpret_cast<const uint8_t*>(tex_entries) + tidx * 0x194;
        d3d_set_tex(active_stage, CL_TexEntry_GetD3DTex(cache_obj ? cache_obj : const_cast<uint8_t*>(tent), st));
      }
      CL_D3D_ApplyStageClampModes(st, active_stage);
      if (bind_tex) {
        const uint32_t n_uv = (pm[4] >> 8) & 0x0fU;
        const uint32_t u_slot = (st[1] < n_uv) ? st[1] : 0U;
        d3d_set_tss(active_stage, 0x0bU, u_slot);
        d3d_set_tss(active_stage, 0x18U, 0U);
        if (pm[u_slot + 7] != st[1]) {
          void* vb = get_prim_vb(pm);
          void* dst = com_lock(vb);
          const void* src = reloc_sm_ptr<void>(sm[0]);
          CL_D3D_UpdateTexCoordStream(dst, pm[4], pm[6], src, sm[5], sm[7], sm[1], u_slot, st[1]);
          com_unlock(vb);
          pm[u_slot + 7] = st[1];
        }
      }
      if (did_draw != 0 && active_stage == 0) {
        d3d_set_rs(0x1bU, 1U);
        d3d_set_rs(0x13U, 9U);
        d3d_set_rs(0x14U, 1U);
      }
      ++active_stage;
      if (static_cast<uint32_t>(active_stage) >= max_stages) {
        d3d_set_tss(active_stage, 1U, 1U);
        d3d_set_tss(active_stage, 4U, 1U);
        d3d_draw_indexed(4U, 0U, pm[2], 0U, static_cast<int32_t>(pm[3]) / 3);
        active_stage = 0;
        did_draw = 1;
        if (has_multitex == 0U) return 1U;
      }
    }
  }
  if (did_draw == 0 || active_stage >= 1) {
    d3d_set_tss(active_stage, 1U, 1U);
    d3d_set_tss(active_stage, 4U, 1U);
    d3d_draw_indexed(4U, 0U, pm[2], 0U, static_cast<int32_t>(pm[3]) / 3);
  }
  return 1U;
}

// 0x0054afe0 FUN_0054afe0 (CL_D3D_DrawMeshAlphaBumpPass)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_D3D_DrawMeshAlphaBumpPass(
    void* prim_mesh, const void* sub_mesh, const void* mat_entry,
    int32_t bump_slot, void* tex0, const float* light_dir, uint32_t bump_coord_idx) {
  if (!tex0) return 0U; // 0x54affe: test %ebp,%ebp; jne 0x54b010
  uint32_t* pm = reinterpret_cast<uint32_t*>(prim_mesh);
  const uint32_t* sm = reinterpret_cast<const uint32_t*>(sub_mesh);
  const uint8_t* mat_st = reinterpret_cast<const uint8_t*>(mat_entry) + (bump_slot + 4) * 0x38;
  const uint32_t st_uv = *reinterpret_cast<const uint32_t*>(mat_st + 4);
  uint32_t wh[2]{};
  tex_get_level_desc(tex0, wh);

  void* vb = get_prim_vb(pm);
  const void* src = cl_ptr32_decode<void>(sm[0]);
  if (pm[7] != st_uv) {
    void* dst = com_lock(vb);
    CL_D3D_UpdateTexCoordStream(dst, pm[4], pm[6], src, sm[5], sm[7], sm[1], 0U, st_uv);
    com_unlock(vb);
    pm[7] = st_uv;
  }
  void* dst = com_lock(vb);
  uint32_t surf_desc[8]{};
  surf_desc[6] = wh[0];
  surf_desc[7] = wh[1];
  CL_D3D_UpdateSkinTangentStream(
      dst, pm[4], pm[6], src, sm[5], sm[7], cl_ptr32_decode<void>(sm[4]),
      static_cast<int32_t>(sm[1]), mat_entry,
      light_dir[0], light_dir[1], light_dir[2], surf_desc, bump_coord_idx, st_uv);
  com_unlock(vb);
  pm[8] = 0xffffffffU;

  CL_D3D_ApplyStageClampModes(mat_st, 0U);
  d3d_set_tex(0U, tex0);
  d3d_set_tss(0U, 0x0bU, 0U);
  d3d_set_tss(0U, 0x18U, 0U);
  d3d_set_tss(0U, 2U, 2U);
  d3d_set_tss(0U, 1U, 2U);
  d3d_set_tss(0U, 5U, 2U);
  d3d_set_tss(0U, 4U, 2U);
  CL_D3D_ApplyStageClampModes(mat_st, 1U);
  d3d_set_tex(1U, tex0);
  d3d_set_tss(1U, 0x0bU, 1U);
  d3d_set_tss(1U, 0x18U, 0U);
  d3d_set_tss(1U, 2U, 0x12U);
  d3d_set_tss(1U, 3U, 1U);
  d3d_set_tss(1U, 1U, 8U);
  d3d_set_tss(1U, 5U, 0x12U);
  d3d_set_tss(1U, 6U, 1U);
  d3d_set_tss(1U, 4U, 8U);
  d3d_set_tss(2U, 1U, 1U);
  d3d_set_tss(2U, 4U, 1U);
  d3d_draw_indexed(4U, 0U, pm[2], 0U, static_cast<int32_t>(pm[3]) / 3);
  return 1U;
}

// 0x0054b640 FUN_0054b640 (CL_D3D_DrawMeshSpecular3LightPass)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_D3D_DrawMeshSpecular3LightPass(
    void* prim_mesh, const void*, const void*, const float* mat_anim,
    const float* light_dirs, const float* eye_vec, const float* light_colors,
    int32_t n_lights, int32_t is_skinned) {
  const uint32_t* pm = reinterpret_cast<const uint32_t*>(prim_mesh);
  void* norm_cube = reinterpret_cast<void*>(CL_GLOBAL_VAR(uintptr_t, g_SceneD3DVertexFmt, 0x01b4e180));
  for (uint32_t st = 0; st < 4; ++st) {
    d3d_set_tex(st, norm_cube);
    d3d_set_tss(st, 0x0bU, st);
    d3d_set_tss(st, 0x0dU, 3U);
    d3d_set_tss(st, 0x0eU, 3U);
    d3d_set_tss(st, 0x11U, 2U);
    d3d_set_tss(st, 0x10U, 2U);
  }
  const uint32_t vs_id = CL_GLOBAL_PTR(uint32_t, g_D3DSpecBumpShaderIds, 0x01b87878)[is_skinned];
  CL_D3D_SetVertexShader(vs_id);
  if (!eye_vec) { // 0x54b84b: test %ebx,%ebx; jne 0x54b988
    d3d_set_ps(CL_GLOBAL_VAR(uint32_t, g_D3DPSDiffuse3Light, 0x01b878dc));
    for (int32_t i = 0; i < n_lights; ++i) {
      d3d_set_vs_const(static_cast<uint32_t>(i + 8), light_dirs + i * 3, 1U);
      float c[4] = {
        mat_anim[0] * light_colors[i * 3 + 0],
        mat_anim[1] * light_colors[i * 3 + 1],
        mat_anim[2] * light_colors[i * 3 + 2],
        mat_anim[3]
      };
      d3d_set_ps_const(static_cast<uint32_t>(i), c, 1U);
    }
    const float zeros[4] = {};
    for (int32_t i = n_lights; i < 3; ++i) d3d_set_ps_const(static_cast<uint32_t>(i), zeros, 1U);
  } else {
    for (int32_t i = 0; i < n_lights; ++i) {
      float h[4] = {
        light_dirs[i * 3 + 0] + eye_vec[0],
        light_dirs[i * 3 + 1] + eye_vec[1],
        light_dirs[i * 3 + 2] + eye_vec[2],
        0.0f
      };
      CL_Vec3_Normalize(h, h);
      d3d_set_vs_const(static_cast<uint32_t>(i + 8), h, 1U);
      float c[4] = {
        mat_anim[8] * light_colors[i * 3 + 0],
        mat_anim[9] * light_colors[i * 3 + 1],
        mat_anim[10] * light_colors[i * 3 + 2],
        mat_anim[11]
      };
      d3d_set_ps_const(static_cast<uint32_t>(i), c, 1U);
    }
    const float zeros[4] = {};
    for (int32_t i = n_lights; i < 3; ++i) d3d_set_ps_const(static_cast<uint32_t>(i), zeros, 1U);
    d3d_set_ps(CL_GLOBAL_VAR(uint32_t, g_D3DPSDiffuse3LightBump, 0x01b878e0));
  }
  d3d_set_stream(0U, get_prim_vb(pm), pm[6]);
  d3d_set_indices(get_prim_ib(pm), 0U);
  d3d_draw_indexed(4U, 0U, pm[2], 0U, static_cast<int32_t>(pm[3]) / 3);
  d3d_set_ps(0U);
  return 1U;
}

// 0x0054bfb0 FUN_0054bfb0 (CL_D3D_DrawMeshDiffuse3LightPass)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_D3D_DrawMeshDiffuse3LightPass(
    void* prim_mesh, const void* sub_mesh, const void* mat_entry,
    int32_t bump_slot, const float* mat_anim, void* tex0,
    const float* light_dirs, const float* eye_vec, const float* light_colors,
    int32_t n_lights, int32_t is_skinned) {
  if (!tex0) return 0U; // 0x54bfcd: test %ebp,%ebp; jne 0x54bfdc
  uint32_t* pm = reinterpret_cast<uint32_t*>(prim_mesh);
  const uint32_t* sm = reinterpret_cast<const uint32_t*>(sub_mesh);
  const uint8_t* mat_st = reinterpret_cast<const uint8_t*>(mat_entry) + (bump_slot + 4) * 0x38;
  const uint32_t st_uv = *reinterpret_cast<const uint32_t*>(mat_st + 4);
  void* vb = get_prim_vb(pm);
  if (pm[7] != st_uv) {
    const void* src = cl_ptr32_decode<void>(sm[0]);
    void* dst = com_lock(vb);
    CL_D3D_UpdateTexCoordStream(dst, pm[4], pm[6], src, sm[5], sm[7], sm[1], 0U, st_uv);
    com_unlock(vb);
    pm[7] = st_uv;
  }
  if (pm[8] != 99U) {
    const void* src = cl_ptr32_decode<void>(sm[0]);
    void* dst = com_lock(vb);
    CL_D3D_UpdateBumpTangentStream(dst, pm[4], pm[6], src, sm[5], sm[7], sm[1], 1U);
    com_unlock(vb);
    pm[8] = 99U; pm[9] = 99U; pm[10] = 99U;
  }
  d3d_set_tex(0U, tex0);
  d3d_set_tss(0U, 0x0bU, 0U);
  CL_D3D_ApplyStageClampModes(mat_st, 0U);

  void* norm_cube = reinterpret_cast<void*>(CL_GLOBAL_VAR(uintptr_t, g_SceneD3DVertexFmt, 0x01b4e180));
  for (uint32_t st = 1; st <= 3; ++st) {
    d3d_set_tex(st, norm_cube);
    d3d_set_tss(st, 0x0bU, st);
    d3d_set_tss(st, 0x0dU, 3U);
    d3d_set_tss(st, 0x0eU, 3U);
    d3d_set_tss(st, 0x11U, 2U);
    d3d_set_tss(st, 0x10U, 2U);
  }
  const uint32_t vs_id = CL_GLOBAL_PTR(uint32_t, g_D3DBumpDiffuseShaderIds, 0x01b87858)[is_skinned];
  CL_D3D_SetVertexShader(vs_id);
  const float zeros[4] = {};
  if (!eye_vec) { // 0x54c250: test %ebx,%ebx; jne 0x54c397
    d3d_set_ps(CL_GLOBAL_VAR(uint32_t, g_D3DPSDiffuse3Light, 0x01b878dc));
    for (int32_t i = 0; i < n_lights; ++i) {
      d3d_set_vs_const(static_cast<uint32_t>(i + 8), light_dirs + i * 3, 1U);
      float c[4] = {
        mat_anim[0] * light_colors[i * 3 + 0],
        mat_anim[1] * light_colors[i * 3 + 1],
        mat_anim[2] * light_colors[i * 3 + 2],
        mat_anim[3]
      };
      d3d_set_ps_const(static_cast<uint32_t>(i), c, 1U);
    }
    for (int32_t i = n_lights; i < 3; ++i) d3d_set_ps_const(static_cast<uint32_t>(i), zeros, 1U);
  } else {
    d3d_set_ps(CL_GLOBAL_VAR(uint32_t, g_D3DPSDiffuse3LightBump, 0x01b878e0));
    for (int32_t i = 0; i < n_lights; ++i) {
      float h[4] = {
        light_dirs[i * 3 + 0] + eye_vec[0],
        light_dirs[i * 3 + 1] + eye_vec[1],
        light_dirs[i * 3 + 2] + eye_vec[2],
        0.0f
      };
      CL_Vec3_Normalize(h, h);
      d3d_set_vs_const(static_cast<uint32_t>(i + 8), h, 1U);
      float c[4] = {
        mat_anim[8] * light_colors[i * 3 + 0],
        mat_anim[9] * light_colors[i * 3 + 1],
        mat_anim[10] * light_colors[i * 3 + 2],
        mat_anim[11]
      };
      d3d_set_ps_const(static_cast<uint32_t>(i), c, 1U);
    }
    for (int32_t i = n_lights; i < 3; ++i) d3d_set_ps_const(static_cast<uint32_t>(i), zeros, 1U);
  }
  d3d_set_stream(0U, get_prim_vb(pm), pm[6]);
  d3d_set_indices(get_prim_ib(pm), 0U);
  d3d_draw_indexed(4U, 0U, pm[2], 0U, static_cast<int32_t>(pm[3]) / 3);
  d3d_set_ps(0U);
  return 1U;
}

// 0x0054c580 FUN_0054c580 (CL_D3D_DrawMeshDualTexPass)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_D3D_DrawMeshDualTexPass(
    void* prim_mesh, const void* sub_mesh, const void* mat_entry,
    int32_t uv0, void* tex0, int32_t uv1, void* tex1) {
  (void)mat_entry;
  if (!tex0 || !tex1) return 0U; // 0x54c586: test %ebp,%ebp; je 0x54c7bd
  uint32_t* pm = reinterpret_cast<uint32_t*>(prim_mesh);
  const uint32_t* sm = reinterpret_cast<const uint32_t*>(sub_mesh);

  void* vb = get_prim_vb(pm);
  void* dst = com_lock(vb);
  const void* src = cl_ptr32_decode<void>(sm[0]);
  CL_D3D_UpdateTexCoordStream(dst, pm[4], pm[6], src, sm[5], sm[7], sm[1], 0U, static_cast<uint32_t>(uv0));
  CL_D3D_UpdateTexCoordStream(dst, pm[4], pm[6], src, sm[5], sm[7], sm[1], 1U, static_cast<uint32_t>(uv1));
  com_unlock(vb);

  d3d_set_tex(0U, tex0);
  d3d_set_tss(0U, 0x0bU, 0U);
  d3d_set_tss(0U, 0x0dU, 1U);
  d3d_set_tss(0U, 0x0eU, 1U);
  d3d_set_tss(0U, 2U, 2U);
  d3d_set_tss(0U, 1U, 2U);
  d3d_set_tss(0U, 4U, 1U);
  d3d_set_tex(1U, tex1);
  d3d_set_tss(1U, 0x0bU, 1U);
  d3d_set_tss(1U, 0x0dU, 1U);
  d3d_set_tss(1U, 0x0eU, 1U);
  d3d_set_tss(1U, 2U, 2U);
  d3d_set_tss(1U, 3U, 1U);
  d3d_set_tss(1U, 1U, 0x18U);
  d3d_set_tss(1U, 4U, 1U);
  d3d_set_tss(0U, 0x18U, 0U);
  d3d_set_tss(1U, 0x18U, 0U);
  d3d_set_tss(2U, 1U, 1U);
  d3d_set_tss(2U, 4U, 1U);
  d3d_draw_indexed(4U, 0U, pm[2], 0U, static_cast<int32_t>(pm[3]) / 3);
  return 1U;
}

// 0x0054c7d0 FUN_0054c7d0 (CL_D3D_DrawMeshGlossPass)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_D3D_DrawMeshGlossPass(
    void* prim_mesh, const void* sub_mesh, const void* mat_entry,
    int32_t slot_idx, void* tex0, int32_t, int32_t) {
  if (!tex0) return 0U; // 0x54c7ea: test %edi,%edi; jne 0x54c7f6
  uint32_t* pm = reinterpret_cast<uint32_t*>(prim_mesh);
  const uint32_t* sm = reinterpret_cast<const uint32_t*>(sub_mesh);
  const uint8_t* mat_st = reinterpret_cast<const uint8_t*>(mat_entry) + (slot_idx + 4) * 0x38;
  const uint32_t uv = *reinterpret_cast<const uint32_t*>(mat_st + 4);
  if (pm[7] != uv) {
    void* vb = get_prim_vb(pm);
    void* dst = com_lock(vb);
    const void* src = cl_ptr32_decode<void>(sm[0]);
    CL_D3D_UpdateTexCoordStream(dst, pm[4], pm[6], src, sm[5], sm[7], sm[1], 0U, uv);
    com_unlock(vb);
    pm[7] = uv;
  }
  d3d_set_tex(0U, tex0);
  d3d_set_tss(0U, 0x0bU, 0U);
  d3d_set_tss(0U, 0x0dU, 1U);
  d3d_set_tss(0U, 0x0eU, 1U);
  d3d_set_rs(0x80U, 3U);
  d3d_set_tss(0U, 2U, 2U);
  d3d_set_tss(0U, 3U, 4U);
  d3d_set_tss(0U, 1U, 4U);
  d3d_set_tss(0U, 4U, 1U);
  d3d_set_tss(1U, 1U, 1U);
  d3d_draw_indexed(4U, 0U, pm[2], 0U, static_cast<int32_t>(pm[3]) / 3);
  return 1U;
}

// 0x0054ca50 FUN_0054ca50 (CL_D3D_DrawMeshShadowPass)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_D3D_DrawMeshShadowPass(
    void* prim_mesh, const void*, const float* c4_color, void* tex0,
    int32_t is_skinned, int32_t shader_idx) {
  const uint32_t* pm = reinterpret_cast<const uint32_t*>(prim_mesh);
  d3d_set_tex(0U, tex0);
  const uint32_t* tbl = is_skinned
      ? CL_GLOBAL_PTR(uint32_t, g_D3DShadowSpecShaderIds, 0x01b87830)
      : CL_GLOBAL_PTR(uint32_t, g_D3DShadowShaderIds, 0x01b87828);
  CL_D3D_SetVertexShader(tbl[shader_idx]);
  d3d_set_vs_const(4U, c4_color, 1U);
  d3d_set_ps(0U);
  d3d_set_tss(0U, 1U, 2U);
  d3d_set_tss(0U, 2U, 0U);
  d3d_set_tss(0U, 4U, 4U);
  d3d_set_tss(0U, 5U, 2U);
  d3d_set_tss(0U, 6U, 1U);
  d3d_set_tss(1U, 1U, 1U);
  d3d_set_tss(1U, 4U, 1U);
  d3d_set_stream(0U, get_prim_vb(pm), pm[6]);
  d3d_set_indices(get_prim_ib(pm), 0U);
  d3d_draw_indexed(4U, 0U, pm[2], 0U, static_cast<int32_t>(pm[3]) / 3);
  return 1U;
}

// 0x0054cbb0 FUN_0054cbb0 (CL_D3D_TransformLightsToObjectSpace)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3D_TransformLightsToObjectSpace(
    float* out_cam_fwd_world, float* out_cam_fwd_local,
    float* out_eye_pos_world, float* out_eye_pos_local,
    float* out_light_dirs_world, float* out_light_dirs_local,
    float* out_light_colors, int32_t* out_n_lights,
    const float* world_mat, const float* unused_mat,
    int32_t lighting_enable) {
  (void)unused_mat;
  if (lighting_enable == 0) {
    d3d_set_rs(0x8bU, 0x00ffffffU);
    *out_n_lights = 0;
    return;
  }

  float inv_world[16]{};
  CL_Scene_InvertMat4(inv_world, world_mat);
  const int32_t* enabled = CL_GLOBAL_PTR(int32_t, g_SceneLightEnabled, 0x01b774c8);
  const uint32_t* lights = CL_GLOBAL_PTR(uint32_t, g_SceneLights, 0x01b774e8);
  int32_t cnt = 0;

  for (int i = 0; i < 3; ++i) {
    if (enabled[i] == 0) break;
    const uint8_t* l = reinterpret_cast<const uint8_t*>(lights + i * 26);
    const int32_t ltype = *reinterpret_cast<const int32_t*>(l + 0x00);
    const float* ldiff = reinterpret_cast<const float*>(l + 0x04);
    const float* lpos  = reinterpret_cast<const float*>(l + 0x34);
    const float* ldir  = reinterpret_cast<const float*>(l + 0x40);

    float d_in[3]{};
    float c_out[3] = { ldiff[0], ldiff[1], ldiff[2] };
    if (ltype == 1) {
      const float dx = lpos[0] - world_mat[12];
      const float dy = lpos[1] - world_mat[13];
      const float dz = lpos[2] - world_mat[14];
      const float inv_r = 1.0f / sqrtf(dx * dx + dy * dy + dz * dz);
      d_in[0] = dx; d_in[1] = dy; d_in[2] = dz;
      c_out[0] *= inv_r; c_out[1] *= inv_r; c_out[2] *= inv_r;
      CL_Vec3_Normalize(d_in, d_in);
    } else {
      d_in[0] = -ldir[0]; d_in[1] = -ldir[1]; d_in[2] = -ldir[2];
    }
    out_light_dirs_world[i * 3 + 0] = d_in[0];
    out_light_dirs_world[i * 3 + 1] = d_in[1];
    out_light_dirs_world[i * 3 + 2] = d_in[2];
    out_light_colors[i * 3 + 0] = c_out[0];
    out_light_colors[i * 3 + 1] = c_out[1];
    out_light_colors[i * 3 + 2] = c_out[2];
    vec3_transform_normal(out_light_dirs_local + i * 3, out_light_dirs_world + i * 3, inv_world);
    ++cnt;
  }

  const float* vm = CL_GLOBAL_PTR(float, g_ViewMat, 0x01b4e294);
  out_cam_fwd_world[0] = -vm[2];
  out_cam_fwd_world[1] = -vm[6];
  out_cam_fwd_world[2] = -vm[10];
  vec3_transform_normal(out_cam_fwd_local, out_cam_fwd_world, inv_world);

  float view_inv[16]{};
  CL_Mat4_InvRigid(view_inv, vm);
  out_eye_pos_world[0] = view_inv[12];
  out_eye_pos_world[1] = view_inv[13];
  out_eye_pos_world[2] = view_inv[14];
  {
    const float x = out_eye_pos_world[0], y = out_eye_pos_world[1], z = out_eye_pos_world[2];
    const float w = x * inv_world[3] + y * inv_world[7] + z * inv_world[11] + inv_world[15];
    const float inv_w = (w != 0.0f) ? (1.0f / w) : 1.0f;
    out_eye_pos_local[0] = (x * inv_world[0] + y * inv_world[4] + z * inv_world[8]  + inv_world[12]) * inv_w;
    out_eye_pos_local[1] = (x * inv_world[1] + y * inv_world[5] + z * inv_world[9]  + inv_world[13]) * inv_w;
    out_eye_pos_local[2] = (x * inv_world[2] + y * inv_world[6] + z * inv_world[10] + inv_world[14]) * inv_w;
  }

  const float* amb = CL_GLOBAL_PTR(float, g_SceneAmbientColor, 0x01b774bc);
  d3d_set_rs(0x8bU, pack_ambient_rgb24(amb));
  *out_n_lights = cnt;
}

// 0x005430e0 FUN_005430e0 (CL_Scene_SetFog)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Scene_SetFog(
    uint32_t enable, float fog_start, float fog_end,
    uint32_t r, uint32_t g, uint32_t b) {
  CL_GLOBAL_VAR(int32_t, g_SceneFogEnable, 0x00607de0) = static_cast<int32_t>(enable);
  CL_GLOBAL_VAR(float, g_FogStart, 0x01b4eea8) = fog_start;
  CL_GLOBAL_VAR(float, g_FogEnd, 0x00607de8) = fog_end;
  CL_GLOBAL_VAR(int32_t, g_FogColorR, 0x01b4e288) = static_cast<int32_t>(r);
  CL_GLOBAL_VAR(int32_t, g_FogColorG, 0x01b4e28c) = static_cast<int32_t>(g);
  CL_GLOBAL_VAR(int32_t, g_FogColorB, 0x01b4e290) = static_cast<int32_t>(b);
  uint32_t argb = r;
  argb = (argb << 8U) | r;
  argb = (argb << 8U) | g;
  argb = (argb << 8U) | b;
  CL_GLOBAL_VAR(uint32_t, g_FogColorARGB, 0x01b4e58c) = argb;
  if (fog_end != fog_start) {
    const float f_a = (255.0f - ((fog_start + fog_end) * 255.0f) / (fog_end - fog_start)) * 0.5f;
    const float f_b = (fog_start * fog_end * 255.0f) / (fog_end - fog_start);
    (void)f_a;
    (void)f_b;
  }
}

// 0x0054ceb0 FUN_0054ceb0 (CL_D3D_SetupFogParams)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3D_SetupFogParams(
    float* out_fog_dist, float* out_fog_color, int32_t fog_enable) {
  const float fstart = CL_GLOBAL_VAR(float, g_FogStart, 0x01b4eea8);
  const float fend   = CL_GLOBAL_VAR(float, g_FogEnd, 0x00607de8);
  if (fog_enable == 0) {
    d3d_set_rs(0x1cU, 0U);
  } else {
    d3d_set_rs(0x1cU, 1U);
    d3d_set_rs(0x22U, CL_GLOBAL_VAR(uint32_t, g_FogColorARGB, 0x01b4e58c));
    if (out_fog_dist) {
      out_fog_dist[0] = fstart;
      out_fog_dist[1] = fend;
      out_fog_dist[2] = fend - fstart;
      out_fog_dist[3] = 1.0f;
    }
    if (out_fog_color) {
      out_fog_color[0] = static_cast<float>(CL_GLOBAL_VAR(int32_t, g_FogColorR, 0x01b4e288)) * 0.003921568859368563f;
      out_fog_color[1] = static_cast<float>(CL_GLOBAL_VAR(int32_t, g_FogColorG, 0x01b4e28c)) * 0.003921568859368563f;
      out_fog_color[2] = static_cast<float>(CL_GLOBAL_VAR(int32_t, g_FogColorB, 0x01b4e290)) * 0.003921568859368563f;
      out_fog_color[3] = 1.0f;
    }
  }
  uint32_t bits_s = 0U, bits_e = 0U;
  memcpy(&bits_s, &fstart, 4U);
  memcpy(&bits_e, &fend, 4U);
  d3d_set_rs(0x24U, bits_s);
  d3d_set_rs(0x25U, bits_e);
  d3d_set_rs(0x26U, 0x3f800000U);
  d3d_set_rs(0x23U, 0U);
  d3d_set_rs(0x8cU, 3U);
  d3d_set_rs(0x30U, 0U);
}

// 0x0054cff0 FUN_0054cff0 (CL_D3D_SetWorldMatrixStates)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3D_SetWorldMatrixStates(const float* bone_mats, int32_t n_mats) {
  if (CL_GLOBAL_VAR(uint32_t, g_D3DVertexBlendEnable, 0x00b4dd1c) == 1U) {
    d3d_set_transform(0x100U, bone_mats);
    return;
  }
  for (int32_t i = 0; i < n_mats; ++i) {
    d3d_set_transform(static_cast<uint32_t>(i + 0x100), bone_mats + i * 16);
  }
}

// 0x0054d050 FUN_0054d050 (CL_D3D_PrepareMeshAndMorphs)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3D_PrepareMeshAndMorphs(
    void* prim_mesh, const void* sub_mesh,
    const uint32_t* blend_tracks, const float* blend_weights, int32_t n_blends,
    const float* bone_mats, const void* ctrl_blk, int32_t bump_slot) {
  uint32_t* pm = reinterpret_cast<uint32_t*>(prim_mesh);
  const uint32_t* sm = reinterpret_cast<const uint32_t*>(sub_mesh);
  CL_GLOBAL_VAR(uint32_t, g_SkinSoftwareXformed, 0x01c1b0c8) = 0U;
  CL_GLOBAL_VAR(uint32_t, g_BumpTangentSrcMode, 0x01bfdc04) = 0U;

  const uint32_t has_blend = (pm[0x10] & 1U);
  if (!has_blend) { // 0x54d070: test %dl,%bl; jne 0x54d140
    if (CL_GLOBAL_VAR(uint32_t, g_D3DVertexBlendEnable, 0x00b4dd1c) == 1U &&
        (sm[5] & 0x0eU) != 2U && (pm[4] & 0x0eU) != 0x0eU) {
      const uint32_t use_bump = (bump_slot >= 0) ? 1U : 0U;
      void* vb = get_prim_vb(pm);
      void* dst = com_lock(vb);
      const void* src = reloc_sm_ptr<void>(sm[0]);
      const uint16_t* idx_map = reloc_sm_ptr<uint16_t>(sm[4]);
      CL_D3D_SoftwareSkinAndXform(
          dst, pm[4], pm[6], src, sm[5], sm[7], static_cast<int32_t>(sm[1]),
          bone_mats, idx_map, blend_tracks, blend_weights, n_blends, use_bump);
      CL_GLOBAL_VAR(uint32_t, g_SkinSoftwareXformed, 0x01c1b0c8) = 1U;
      pm[0x10] |= 1U;
      if (use_bump) {
        pm[8] = 0xffffffffU; pm[9] = 0xffffffffU; pm[10] = 0xffffffffU;
        CL_GLOBAL_VAR(uint32_t, g_BumpTangentSrcMode, 0x01bfdc04) = 1U;
      }
      if ((pm[4] & 0x0eU) == 0x0eU) {
        d3d_set_rs(0x97U, pm[5]);
      }
      if (CL_GLOBAL_VAR(uint32_t, g_SkinSoftwareXformed, 0x01c1b0c8) != 0U) {
        CL_D3D_WriteShadowMeshVerts(dst, pm[4], pm[6], src, sm[5], sm[7], static_cast<int32_t>(sm[1]));
      }
      if (CL_GLOBAL_VAR(uint32_t, g_BumpTangentSrcMode, 0x01bfdc04) != 0U && pm[8] != 99U) {
        CL_D3D_UpdateBumpTangentStream(dst, pm[4], pm[6], src, sm[5], sm[7], static_cast<int32_t>(sm[1]), 1U);
        pm[8] = 99U; pm[9] = 99U; pm[10] = 99U;
      }
      com_unlock(vb);
      return;
    } else if (n_blends != 0 && (pm[0x10] & 2U) == 0U) {
      CL_D3D_CopyMorphTargetsToVB(prim_mesh, sub_mesh, blend_tracks, blend_weights, n_blends);
      pm[0x10] |= 2U;
    }
  }
  if ((pm[0x10] & 1U) == 0U) {
    if ((pm[4] & 0x1000U) != 0U && (pm[4] & 0x0eU) != 0x0eU) {
      d3d_set_rs(0x99U, 1U);
      d3d_set_rs(0xa7U, 1U);
    }
    d3d_set_rs(0x97U, pm[5]);
  }
  if (CL_GLOBAL_VAR(uint32_t, g_SkinSoftwareXformed, 0x01c1b0c8) != 0U ||
      CL_GLOBAL_VAR(uint32_t, g_BumpTangentSrcMode, 0x01bfdc04) != 0U) {
    void* vb = get_prim_vb(pm);
    void* dst = com_lock(vb);
    const void* src = reloc_sm_ptr<void>(sm[0]);
    if (CL_GLOBAL_VAR(uint32_t, g_SkinSoftwareXformed, 0x01c1b0c8) != 0U) {
      CL_D3D_WriteShadowMeshVerts(dst, pm[4], pm[6], src, sm[5], sm[7], static_cast<int32_t>(sm[1]));
    }
    if (CL_GLOBAL_VAR(uint32_t, g_BumpTangentSrcMode, 0x01bfdc04) != 0U && pm[8] != 99U) {
      CL_D3D_UpdateBumpTangentStream(dst, pm[4], pm[6], src, sm[5], sm[7], static_cast<int32_t>(sm[1]), 1U);
      pm[8] = 99U; pm[9] = 99U; pm[10] = 99U;
    }
    com_unlock(vb);
  }
  (void)ctrl_blk;
}

// 0x0054d260 FUN_0054d260 (CL_Scene_DrawPrimGroup)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Scene_DrawPrimGroup(
    void* dev, void* prim_group, const void* ctrl_blk,
    const void* mat_arr, const float* mat_anim_out,
    const void* tex_entries, const void* tex_cache_ptrs,
    const float* bone_mats, int32_t n_bones,
    const uint32_t* blend_tracks, const float* blend_weights, int32_t n_blends,
    float shader_alpha, uint32_t bump_mode, uint32_t vis_flags, uint32_t env_cull_override) {
  if (!prim_group) return; // 0x54d287: cmp %ebp,%ebx; je 0x54eea0
  const uint32_t* pg = reinterpret_cast<const uint32_t*>(prim_group);
  const int32_t n_prims = static_cast<int32_t>(pg[1]);
  const uint8_t* prim_base = cl_ptr32_decode<uint8_t>(pg[0]);

  struct {
    float eye_pos_w[3];     // 0x54d260 stack S+0x154
    float cam_fwd_l[3];     // S+0x160
    float cam_fwd_w[3];     // S+0x16c (adjacent to eye_pos_l[0] for 4-float SetVSC(14))
    float eye_pos_l[3];     // S+0x178
    float light_colors[9];  // S+0x184
    float pad_colors[4];
  } ls{};
  struct {
    float light_dirs_w[9];  // S+0x20c
    float light_dirs_l[9];  // S+0x230
    float pad_dirs[4];
  } ld{};
  float* light_dirs_w = ld.light_dirs_w;
  float* light_dirs_l = ld.light_dirs_l;
  float* light_colors = ls.light_colors;
  float* cam_fwd_w = ls.cam_fwd_w;
  float* cam_fwd_l = ls.cam_fwd_l;
  float* eye_pos_w = ls.eye_pos_w;
  float* eye_pos_l = ls.eye_pos_l;
  float fog_dist[4]{};
  float fog_color[4]{};
  int32_t n_lights = 0;

  float world_id[16] = {1,0,0,0, 0,1,0,0, 0,0,1,0, 0,0,0,1};
  CL_D3D_TransformLightsToObjectSpace(
      cam_fwd_w, cam_fwd_l, eye_pos_w, eye_pos_l,
      light_dirs_w, light_dirs_l, light_colors, &n_lights,
      bone_mats, nullptr, static_cast<int32_t>(bump_mode));
  const float* p_light_dirs = light_dirs_l;
  const float* p_cam_fwd = cam_fwd_l;
  const float* p_eye_pos = eye_pos_l;
  (void)p_eye_pos;

  CL_D3D_SetupFogParams(fog_dist, fog_color, static_cast<int32_t>(vis_flags));
  CL_D3D_SetWorldMatrixStates(bone_mats, n_bones);
  d3d_set_rs(0x17U, 4U);

  float vp[16];
  memcpy(vp, CL_GLOBAL_PTR(float, g_ViewProjMat, 0x01b4e528), sizeof(vp));
  float world_t[16]{};
  float mvp_t[16]{};
  float wvp[16]{};
  float bone_t[64 * 16]{};
  int32_t last_xform_mode = -1;

  const uint8_t* mats = reinterpret_cast<const uint8_t*>(mat_arr);
  const uint32_t* tptrs = reinterpret_cast<const uint32_t*>(tex_cache_ptrs);
  const uint8_t* tents = reinterpret_cast<const uint8_t*>(tex_entries);

  for (int32_t pi = 0; pi < n_prims; ++pi) {
    uint32_t use_bump_pipe =
        (bump_mode == 3U && CL_GLOBAL_VAR(uint32_t, g_D3DShaderCapMode, 0x00b4dd18) == 3U) ? 1U : 0U;
    int32_t has_spec = 1;

    uint8_t* pm_bytes = const_cast<uint8_t*>(prim_base) + pi * 0x44;
    uint32_t* pm = reinterpret_cast<uint32_t*>(pm_bytes);
    const uint32_t* sm = cl_ptr32_decode<uint32_t>(pm[0x0f]);
    const uint32_t is_skinned = ((pm[4] & 0x0eU) == 0x0eU) ? 1U : 0U;

    const int32_t mat_idx = static_cast<int32_t>(sm[8]);
    const float* manim_src = mat_anim_out + mat_idx * 0x11;
    if (manim_src[3] <= 0.0f) continue;

    const uint8_t* mat_ent = mats + mat_idx * 0x2a4;
    int32_t env_slot          = CL_Cpc_FindBoneById(mat_ent, 6, 0U);
    const int32_t gloss_slot  = CL_Cpc_FindBoneById(mat_ent, 5, 0U);
    const int32_t alpha_slot  = CL_Cpc_FindBoneById(mat_ent, 0, 0U);
    const int32_t diff_slot   = CL_Cpc_FindBoneById(mat_ent, 1, 0U);

    const uint8_t* env_stage = nullptr;
    if (env_slot >= 0) {
      env_stage = mat_ent + static_cast<size_t>(env_slot + 4) * 0x38U;
      const int32_t etidx = *reinterpret_cast<const int32_t*>(env_stage + 0x0cU);
      const uint8_t* ec = cl_ptr32_decode<const uint8_t>(tptrs[etidx]);
      if (ec == nullptr || *reinterpret_cast<const uintptr_t*>(ec + 0x220U) == 0U) { // 0x54d5fa: test %eax,%eax; je 0x54d608
        env_slot = -1;
      }
      if (CL_GLOBAL_VAR(uint32_t, g_D3DTexPixelMode, 0x00b4dd20) == 0U) {
        env_slot = -1;
      }
    }
    if (use_bump_pipe != 0U) {
      use_bump_pipe = (alpha_slot < 0) ? 1U : 0U;
    }

    if (*reinterpret_cast<const uint32_t*>(mat_ent + 0x88) != 0U) {
      d3d_set_rs(0x16U, 1U); // D3DCULL_NONE
    } else if (env_cull_override != 0U) {
      d3d_set_rs(0x16U, 2U);
    } else {
      d3d_set_rs(0x16U, 2U);
    }
    d3d_set_rs(0x0fU, 1U); // D3DRS_ALPHATESTENABLE
    d3d_set_rs(0x19U, 5U); // D3DRS_ALPHAFUNC
    d3d_set_rs(0x18U, 0U); // D3DRS_ALPHAREF

    float manim_buf[17];
    const float* manim = manim_src;
    if (shader_alpha > 0.0f) {
      env_slot = -1;
      use_bump_pipe = 0U;
      d3d_set_rs(0x1bU, 1U);
      d3d_set_rs(0x13U, 5U);
      d3d_set_rs(0x14U, 6U);
      const float inv_a = 1.0f - shader_alpha;
      memcpy(manim_buf, manim_src, sizeof(manim_buf));
      manim_buf[3] *= inv_a;
      manim_buf[11] *= inv_a;
      manim = manim_buf;
    } else {
      d3d_set_rs(0x1bU, 0U);
    }

    const int32_t blend_mode = *reinterpret_cast<const int32_t*>(mat_ent + 0xa4);
    if (blend_mode == 1) {
      use_bump_pipe = 0U;
      d3d_set_rs(0x1bU, 1U);
      d3d_set_rs(0x13U, 5U);
      d3d_set_rs(0x14U, 2U);
    } else if (blend_mode == 2) {
      use_bump_pipe = 0U;
      d3d_set_rs(0x1bU, 1U);
      d3d_set_rs(0x13U, 1U);
      d3d_set_rs(0x14U, 6U);
    } else if (alpha_slot >= 0 || *reinterpret_cast<const float*>(mat_ent + 0xcc) > 0.0f) {
      use_bump_pipe = 0U;
      d3d_set_rs(0x1bU, 1U);
      d3d_set_rs(0x13U, 5U);
      d3d_set_rs(0x14U, 6U);
    }

    const int32_t has_vtx_color = ((sm[5] & 0x40U) != 0U) ? 1 : 0;
    if (has_vtx_color != 0) {
      d3d_set_rs(0x8dU, 1U);
      d3d_set_rs(0x91U, 2U);
      d3d_set_rs(0x92U, 1U);
      d3d_set_rs(0x93U, 1U);
      d3d_set_rs(0x94U, 0U);
    } else {
      d3d_set_rs(0x8dU, 0U);
    }

    if (CL_Vec3_Length(manim + 8) <= 0.0f) {
      has_spec = 0;
    }

    CL_D3D_PrepareMeshAndMorphs(
        pm_bytes, sm, blend_tracks, blend_weights, n_blends, bone_mats, ctrl_blk,
        env_slot);

    const int32_t soft_xform = static_cast<int32_t>(pm[0x10] & 1U);
    const int32_t xform_mode = (soft_xform != 0) ? 2 : ((is_skinned != 0U) ? 1 : 0);
    if (xform_mode != last_xform_mode) {
      void** dvt = *reinterpret_cast<void***>(dev);
      typedef int32_t (CL_STDCALL *PFN_SetXform)(void*, uint32_t, const float*);
      if (soft_xform != 0) {
        p_cam_fwd = cam_fwd_w;
        p_eye_pos = eye_pos_w;
        p_light_dirs = light_dirs_w;
        reinterpret_cast<PFN_SetXform>(dvt[0x94 / 4])(dev, 0x100U, world_id);
        d3d_set_rs(0x97U, 0U);
        CL_Mat4_Transpose(mvp_t, vp);
        CL_Mat4_Transpose(world_t, world_id);
      } else if (is_skinned == 0U) {
        p_cam_fwd = cam_fwd_l;
        p_eye_pos = eye_pos_l;
        p_light_dirs = light_dirs_l;
        reinterpret_cast<PFN_SetXform>(dvt[0x94 / 4])(dev, 0x100U, bone_mats);
        CL_Mat4_Mul(wvp, bone_mats, vp);
        CL_Mat4_Transpose(mvp_t, wvp);
        CL_Mat4_Transpose(world_t, bone_mats);
      } else {
        p_light_dirs = light_dirs_w;
        p_cam_fwd = cam_fwd_w;
        p_eye_pos = eye_pos_w;
        CL_Mat4_Transpose(mvp_t, vp);
        CL_Mat4_Transpose(world_t, world_id);
        for (int32_t b = 0; b < n_bones; ++b) {
          CL_Mat4_Transpose(bone_t + b * 16, bone_mats + b * 16);
        }
      }
      last_xform_mode = xform_mode;
    }

    if (use_bump_pipe != 0U) {
      const uint8_t* diff_stage = (diff_slot >= 0)
          ? (mat_ent + static_cast<size_t>(diff_slot + 4) * 0x38U)
          : nullptr;
      d3d_set_rs(0x1cU, 0U);
      d3d_set_vs_const(16U, mvp_t, 4U);
      d3d_set_vs_const(20U, world_t, 4U);
      if (is_skinned != 0U) {
        for (int32_t b = 0; b < n_bones; ++b) {
          if (b >= CL_Shader_MaxFixedMatrices()) break;
          d3d_set_vs_const(static_cast<uint32_t>(24 + b * 3), bone_t + b * 16, 3U);
        }
      }
      if (static_cast<int32_t>(vis_flags) <= 1) {
        const uint32_t* vs_spec = CL_GLOBAL_PTR(uint32_t, g_D3DShadowSpecShaderIds, 0x01b87830);
        const uint32_t* vs_norm = CL_GLOBAL_PTR(uint32_t, g_D3DShadowShaderIds, 0x01b87828);
        const float* amb = CL_GLOBAL_PTR(float, g_SceneAmbientColor, 0x01b774bc);
        const int32_t amb_white = CL_GLOBAL_VAR(int32_t, g_SceneAmbientIsWhite, 0x01b774b8);
        if (env_slot >= 0) {
          if (amb_white == 0) {
            float c4[4] = { amb[0] + manim[12], amb[1] + manim[13], amb[2] + manim[14], 1.0f };
            void* dtex = nullptr;
            if (diff_stage != nullptr) { // 0x54dcf4: test %eax,%eax; je 0x54dd24
              const int32_t dt = *reinterpret_cast<const int32_t*>(diff_stage + 0x0cU);
              dtex = CL_TexEntry_GetD3DTex(cl_ptr32_decode<void>(tptrs[dt]), tents + dt * 0x194U);
            }
            CL_D3D_DrawMeshShadowPass(pm_bytes, sm, c4, dtex, has_vtx_color, static_cast<int32_t>(is_skinned));
            d3d_set_rs(0x1bU, 1U);
            d3d_set_rs(0x13U, 2U);
            d3d_set_rs(0x14U, 2U);
            const int32_t et = *reinterpret_cast<const int32_t*>(env_stage + 0x0cU);
            void* etex = CL_TexEntry_GetD3DTex(cl_ptr32_decode<void>(tptrs[et]), tents + et * 0x194U);
            CL_D3D_DrawMeshDiffuse3LightPass(
                pm_bytes, sm, mat_ent, env_slot, manim, etex,
                p_light_dirs, nullptr, light_colors, n_lights, static_cast<int32_t>(is_skinned));
            d3d_set_rs(0x1bU, 1U);
            d3d_set_rs(0x13U, 9U);
            d3d_set_rs(0x14U, 1U);
            CL_D3D_SetVertexShader(has_vtx_color ? vs_spec[is_skinned] : vs_norm[is_skinned]);
            d3d_set_vs_const(4U, manim, 1U);
            d3d_set_stream(0U, get_prim_vb(pm), pm[6]);
            d3d_set_indices(get_prim_ib(pm), 0U);
          } else {
            CL_D3D_SetVertexShader(has_vtx_color ? vs_spec[is_skinned] : vs_norm[is_skinned]);
            float c4[4] = { amb[0] + manim[12], amb[1] + manim[13], amb[2] + manim[14], 1.0f };
            d3d_set_vs_const(4U, c4, 1U);
            d3d_set_stream(0U, get_prim_vb(pm), pm[6]);
            d3d_set_indices(get_prim_ib(pm), 0U);
          }
          CL_D3D_SetupMaterialTextures(
              pm_bytes, sm, const_cast<uint8_t*>(mat_ent), tex_entries, tex_cache_ptrs, has_vtx_color);
          if (has_spec != 0) {
            d3d_set_rs(0x1bU, 1U);
            d3d_set_rs(0x13U, 2U);
            d3d_set_rs(0x14U, 2U);
            for (int32_t l = 0; l < n_lights; ++l) {
              void* dtex = nullptr;
              if (diff_stage != nullptr) { // 0x54e073: cmp %eax,%ecx; je 0x54e0a3
                const int32_t dt = *reinterpret_cast<const int32_t*>(diff_stage + 0x0cU);
                dtex = CL_TexEntry_GetD3DTex(cl_ptr32_decode<void>(tptrs[dt]), tents + dt * 0x194U);
              }
              const int32_t et = *reinterpret_cast<const int32_t*>(env_stage + 0x0cU);
              void* etex = CL_TexEntry_GetD3DTex(cl_ptr32_decode<void>(tptrs[et]), tents + et * 0x194U);
              CL_D3D_DrawMeshBumpPass(
                  pm_bytes, sm, mat_ent, env_slot, manim, etex, dtex,
                  p_light_dirs + l * 3, p_cam_fwd, light_colors + l * 3,
                  static_cast<uint32_t>(has_vtx_color), static_cast<int32_t>(is_skinned));
            }
          }
        } else {
          if (amb_white == 0) {
            float c4[4] = { amb[0] + manim[12], amb[1] + manim[13], amb[2] + manim[14], 1.0f };
            void* dtex = nullptr;
            if (diff_stage != nullptr) { // 0x54e200: test %eax,%eax; je 0x54e22e
              const int32_t dt = *reinterpret_cast<const int32_t*>(diff_stage + 0x0cU);
              dtex = CL_TexEntry_GetD3DTex(cl_ptr32_decode<void>(tptrs[dt]), tents + dt * 0x194U);
            }
            CL_D3D_DrawMeshShadowPass(pm_bytes, sm, c4, dtex, has_vtx_color, static_cast<int32_t>(is_skinned));
            d3d_set_rs(0x1bU, 1U);
            d3d_set_rs(0x13U, 2U);
            d3d_set_rs(0x14U, 2U);
            CL_D3D_DrawMeshSpecular3LightPass(
                pm_bytes, sm, mat_ent, manim,
                p_light_dirs, nullptr, light_colors, n_lights, static_cast<int32_t>(is_skinned));
            d3d_set_rs(0x1bU, 1U);
            d3d_set_rs(0x13U, 9U);
            d3d_set_rs(0x14U, 1U);
            CL_D3D_SetVertexShader(has_vtx_color ? vs_spec[is_skinned] : vs_norm[is_skinned]);
            d3d_set_vs_const(4U, manim, 1U);
            d3d_set_stream(0U, get_prim_vb(pm), pm[6]);
            d3d_set_indices(get_prim_ib(pm), 0U);
          } else {
            CL_D3D_SetVertexShader(has_vtx_color ? vs_spec[is_skinned] : vs_norm[is_skinned]);
            float c4[4] = { amb[0] + manim[12], amb[1] + manim[13], amb[2] + manim[14], 1.0f };
            d3d_set_vs_const(4U, c4, 1U);
            d3d_set_stream(0U, get_prim_vb(pm), pm[6]);
            d3d_set_indices(get_prim_ib(pm), 0U);
          }
          CL_D3D_SetupMaterialTextures(
              pm_bytes, sm, const_cast<uint8_t*>(mat_ent), tex_entries, tex_cache_ptrs, has_vtx_color);
          if (has_spec != 0) {
            d3d_set_rs(0x1bU, 1U);
            d3d_set_rs(0x13U, 2U);
            d3d_set_rs(0x14U, 2U);
            for (int32_t l = 0; l < n_lights; ++l) {
              void* dtex = nullptr;
              if (diff_stage != nullptr) { // 0x54e523: test %eax,%eax; je 0x54e553
                const int32_t dt = *reinterpret_cast<const int32_t*>(diff_stage + 0x0cU);
                dtex = CL_TexEntry_GetD3DTex(cl_ptr32_decode<void>(tptrs[dt]), tents + dt * 0x194U);
              }
              CL_D3D_DrawMeshEnvPass(
                  pm_bytes, sm, mat_ent, manim, dtex,
                  p_light_dirs + l * 3, p_cam_fwd, light_colors + l * 3,
                  static_cast<uint32_t>(has_vtx_color), static_cast<int32_t>(is_skinned));
            }
          }
        }
      }
      if (vis_flags != 0U) {
        d3d_set_rs(0x1bU, 1U);
        d3d_set_rs(0x13U, 5U);
        d3d_set_rs(0x14U, 6U);
        void* dtex = nullptr;
        if (diff_stage != nullptr) { // 0x54e649: test %eax,%eax; je 0x54e679
          const int32_t dt = *reinterpret_cast<const int32_t*>(diff_stage + 0x0cU);
          dtex = CL_TexEntry_GetD3DTex(cl_ptr32_decode<void>(tptrs[dt]), tents + dt * 0x194U);
        }
        CL_D3D_DrawMeshBasicPass(
            pm_bytes, sm, fog_dist, fog_color, dtex,
            static_cast<uint32_t>(has_vtx_color), static_cast<int32_t>(is_skinned));
      }
      d3d_set_rs(0x1cU, vis_flags);
    } else {
      if (bump_mode != 0U) {
        d3d_set_rs(0x89U, 1U);
        if (CL_GLOBAL_VAR(uint32_t, g_D3DTexPixelMode, 0x00b4dd20) != 0U && gloss_slot >= 0) {
          d3d_set_rs(0x1dU, 0U);
        } else {
          d3d_set_rs(0x1dU, 1U);
        }
        d3d_set_rs(0x1dU, static_cast<uint32_t>(has_spec));
      } else {
        d3d_set_rs(0x89U, 0U);
        d3d_set_rs(0x1dU, 0U);
      }

      if (is_skinned != 0U) {
        const uint32_t* vs_arr = has_spec
            ? CL_GLOBAL_PTR(uint32_t, g_D3DShader88b8, 0x01b878b8)
            : CL_GLOBAL_PTR(uint32_t, g_D3DShader88c0, 0x01b878c0);
        CL_D3D_SetVertexShader(vs_arr[1]);
        d3d_set_vs_const(3U, fog_dist, 1U);
        d3d_set_vs_const(4U, manim, 1U);
        float c5[4] = { manim[8], manim[9], manim[10], manim[16] };
        d3d_set_vs_const(5U, c5, 1U);
        const float* amb = CL_GLOBAL_PTR(float, g_SceneAmbientColor, 0x01b774bc);
        float c6[4] = { amb[0], amb[1], amb[2], 0.0f };
        memcpy(&c6[3], CL_GLOBAL_PTR(int32_t, g_SceneLightEnabled, 0x01b774c8), 4U);
        d3d_set_vs_const(6U, c6, 1U);
        d3d_set_vs_const(16U, mvp_t, 4U);
        d3d_set_vs_const(20U, world_t, 4U);
        for (int32_t b = 0; b < n_bones; ++b) {
          if (b >= CL_Shader_MaxFixedMatrices()) break;
          d3d_set_vs_const(static_cast<uint32_t>(24 + b * 3), bone_t + b * 16, 3U);
        }
        for (int32_t l = 0; l < n_lights; ++l) {
          d3d_set_vs_const(static_cast<uint32_t>(8 + l * 2), p_light_dirs + l * 3, 1U);
          d3d_set_vs_const(static_cast<uint32_t>(9 + l * 2), light_colors + l * 3, 1U);
        }
        const float zeros[4] = {};
        for (int32_t l = n_lights; l < 3; ++l) {
          d3d_set_vs_const(static_cast<uint32_t>(8 + l * 2), zeros, 1U);
          d3d_set_vs_const(static_cast<uint32_t>(9 + l * 2), zeros, 1U);
        }
        d3d_set_vs_const(14U, p_cam_fwd, 1U);
        d3d_set_stream(0U, get_prim_vb(pm), pm[6]);
        d3d_set_indices(get_prim_ib(pm), 0U);
        d3d_set_ps(0U);
      } else {
        d3d_set_material(manim);
        CL_D3D_SetVertexShader(pm[4] & 0x1fffU);
        d3d_set_stream(0U, get_prim_vb(pm), pm[6]);
        d3d_set_indices(get_prim_ib(pm), 0U);
      }

      CL_D3D_SetupMaterialTextures(
          pm_bytes, sm, const_cast<uint8_t*>(mat_ent), tex_entries, tex_cache_ptrs, has_vtx_color);

      if (bump_mode != 0U && alpha_slot < 0) {
        d3d_set_rs(0x0fU, 0U);
        const int32_t sp_slot = CL_Cpc_FindBoneById(mat_ent, 2, 0U);
        if (sp_slot >= 0 && CL_GLOBAL_VAR(uint32_t, g_D3DSpecularCap, 0x00b4dd28) != 0U && env_slot >= 0) {
          const uint8_t* sp_st = mat_ent + static_cast<size_t>(sp_slot + 4) * 0x38U;
          const uint8_t* ev_st = mat_ent + static_cast<size_t>(env_slot + 4) * 0x38U;
          d3d_set_rs(0x1bU, 0U);
          d3d_set_rs(0x13U, 9U);
          d3d_set_rs(0x14U, 1U);
          const int32_t et = *reinterpret_cast<const int32_t*>(ev_st + 0x0cU);
          const int32_t st = *reinterpret_cast<const int32_t*>(sp_st + 0x0cU);
          void* etex = CL_TexEntry_GetD3DTex(cl_ptr32_decode<void>(tptrs[et]), tents + et * 0x194U);
          void* stex = CL_TexEntry_GetD3DTex(cl_ptr32_decode<void>(tptrs[st]), tents + st * 0x194U);
          CL_D3D_DrawMeshDualTexPass(pm_bytes, sm, mat_ent, env_slot, etex, sp_slot, stex);
        } else if (CL_GLOBAL_VAR(uint32_t, g_D3DTexPixelMode, 0x00b4dd20) != 0U) {
          if (gloss_slot >= 0) {
            const uint8_t* gl_st = mat_ent + static_cast<size_t>(gloss_slot + 4) * 0x38U;
            d3d_set_rs(0x1dU, 1U);
            d3d_set_rs(0x1bU, 1U);
            d3d_set_rs(0x13U, 2U);
            d3d_set_rs(0x14U, 2U);
            const int32_t gt = *reinterpret_cast<const int32_t*>(gl_st + 0x0cU);
            void* gtex = CL_TexEntry_GetD3DTex(cl_ptr32_decode<void>(tptrs[gt]), tents + gt * 0x194U);
            CL_D3D_DrawMeshGlossPass(pm_bytes, sm, mat_ent, gloss_slot, gtex, 0, 0);
          }
          if (env_slot >= 0) {
            const uint8_t* ev_st = mat_ent + static_cast<size_t>(env_slot + 4) * 0x38U;
            d3d_set_rs(0x1dU, 0U);
            d3d_set_rs(0x1bU, 1U);
            d3d_set_rs(0x13U, 9U);
            d3d_set_rs(0x14U, 1U);
            const uint32_t cb_18 = *reinterpret_cast<const uint32_t*>(
                reinterpret_cast<const uint8_t*>(ctrl_blk) + 0x18U);
            const int32_t et = *reinterpret_cast<const int32_t*>(ev_st + 0x0cU);
            void* etex = CL_TexEntry_GetD3DTex(cl_ptr32_decode<void>(tptrs[et]), tents + et * 0x194U);
            CL_D3D_DrawMeshAlphaBumpPass(pm_bytes, sm, mat_ent, env_slot, etex, p_light_dirs, cb_18);
            d3d_set_rs(0x13U, 9U);
            d3d_set_rs(0x14U, 2U);
            d3d_set_tss(0U, 1U, 1U);
            d3d_draw_indexed(4U, 0U, pm[2], 0U, static_cast<int32_t>(pm[3]) / 3);
          }
        }
      }
    }

    if ((pm[0x10] & 1U) == 0U) {
      if ((pm[4] & 0x1000U) != 0U) {
        d3d_set_rs(0xa7U, 0U);
        d3d_set_rs(0x99U, 0U);
      }
      if ((pm[4] & 0x0eU) == 10U) {
        d3d_set_rs(0x99U, 0U);
      }
    }
  }
  CL_D3D_ClearFogVertexShaderConst();
}

// 0x004e9ff0 FUN_004e9ff0 (CL_EnvTex_FreeHandle)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_EnvTex_FreeHandle(void) {
  uintptr_t& h = CL_GLOBAL_VAR(uintptr_t, g_EnvTexHandle, 0x00a63ad8);
  if (h != 0) {
    CL_2DTex_FreeHandle(h);
    h = 0;
  }
}

extern "C" {
int32_t  CL_CDECL CL_D3D_CheckDeviceFormat(uint32_t fmt, uint32_t rtype, uint32_t usage);
void     CL_CDECL CL_D3DX_Dispatch_0050d662(void);
void     CL_CDECL CL_Mat4_Copy(void* dst, const void* src);
uint32_t CL_CDECL CL_SceneMeshObj_IsVisible(const void* mesh_obj);
uint32_t CL_CDECL CL_SceneMeshObj_CullAABB(void* mesh_obj, const void* tmpl_ptr, uint32_t* out_fog_mode);
int32_t  CL_CDECL CL_SceneMeshObj_GatherBlendTracks(const void* mesh_obj, uint32_t* out_track_ptrs32, float* out_weights);
int32_t  CL_CDECL CL_SceneMeshObj_BuildBonePalette(const void* mesh_obj, uint32_t* out_palette_ptr32);
}

// 0x00540af0 FUN_00540af0 (CL_D3D_SetMaterialFromParams)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3D_SetMaterialFromParams(const float* params) {
  float* diff = CL_GLOBAL_PTR(float, g_Unk00b4db68, 0x00b4db68);
  float* rest = CL_GLOBAL_PTR(float, g_D3DMatRest_00b4db78, 0x00b4db78);
  float mat[17]{};
  mat[0] = params[0] * params[4];
  mat[1] = params[1] * params[4];
  mat[2] = params[2] * params[4];
  mat[3] = params[3];
  mat[4] = mat[0];
  mat[5] = mat[1];
  mat[6] = mat[2];
  mat[7] = params[3];
  mat[8] = params[5];
  mat[9] = params[5];
  mat[10] = params[5];
  mat[11] = params[3];
  mat[12] = params[6] * params[0];
  mat[13] = params[1] * params[6];
  mat[14] = params[2] * params[6];
  mat[15] = params[3];
  mat[16] = (params[5] <= 0.0f) ? 0.0f : 16.0f;
  memcpy(diff, mat, 4U * sizeof(float));
  memcpy(rest, mat + 4, 13U * sizeof(float));
  void* dev = reinterpret_cast<void*>(CL_GLOBAL_VAR(uintptr_t, g_D3DDeviceGlobal, 0x00b4dbd0));
  void** vt = *reinterpret_cast<void***>(dev);
  typedef int32_t (CL_STDCALL *PFN_SetMaterial)(void*, const void*);
  reinterpret_cast<PFN_SetMaterial>(vt[0xa8 / 4])(dev, mat);
  memcpy(CL_GLOBAL_PTR(float, g_D3DMatParams_00b4dbb0, 0x00b4dbb0), params, 7U * sizeof(float));
}

// 0x00545540 FUN_00545540 (CL_D3D_CreateRenderTarget)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t CL_CDECL CL_D3D_CreateRenderTarget(void* out_rt, const void* cfg) {
  void* dev = reinterpret_cast<void*>(CL_GLOBAL_VAR(uintptr_t, g_D3DDeviceGlobal, 0x00b4dbd0));
  if (!dev) return 0U; // 0x545548: test %eax,%eax; jne 0x545554
  uint32_t* rt = reinterpret_cast<uint32_t*>(out_rt);
  const uint32_t* src = reinterpret_cast<const uint32_t*>(cfg);
  memset(rt, 0, 9U * 4U);
  rt[0] = src[0];
  int16_t w = 0, h = 0, vw = 0, vh = 0;
  memcpy(&w, reinterpret_cast<const uint8_t*>(cfg) + 4U, 2U);
  memcpy(&h, reinterpret_cast<const uint8_t*>(cfg) + 6U, 2U);
  memcpy(&vw, reinterpret_cast<const uint8_t*>(cfg) + 8U, 2U);
  memcpy(&vh, reinterpret_cast<const uint8_t*>(cfg) + 10U, 2U);
  memcpy(reinterpret_cast<uint8_t*>(out_rt) + 4U, &w, 2U);
  memcpy(reinterpret_cast<uint8_t*>(out_rt) + 6U, &h, 2U);
  rt[3] = src[4];
  const int16_t rw = (vw > 0) ? vw : w;
  const int16_t rh = (vh > 0) ? vh : h;
  memcpy(reinterpret_cast<uint8_t*>(out_rt) + 8U, &rw, 2U);
  memcpy(reinterpret_cast<uint8_t*>(out_rt) + 10U, &rh, 2U);
  const uint32_t ds_fmt = rt[3];
  if (src[3] == 2U) {
    if (CL_D3D_CheckDeviceFormat(ds_fmt, 3U, 2U) < 0) return 0U;
  }
  void** vt = *reinterpret_cast<void***>(dev);
  typedef int32_t (CL_STDCALL *PFN_CreateTex)(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, void**);
  typedef int32_t (CL_STDCALL *PFN_CreateDS)(void*, uint32_t, uint32_t, uint32_t, uint32_t, void**);
  typedef int32_t (CL_STDCALL *PFN_GetSurf)(void*, uint32_t, void**);
  if (src[3] == 1U) {
    void* ds = nullptr;
    if (reinterpret_cast<PFN_CreateDS>(vt[0x68 / 4])(dev, static_cast<uint32_t>(w), static_cast<uint32_t>(h), ds_fmt, 0U, &ds) < 0 || !ds) return 0U; // 0x5455dd: cmpl $0x0,(%ebx); jne 0x545661
    rt[7] = cl_ptr32_encode(ds);
  } else if (src[3] == 2U) {
    void* dstex = nullptr;
    if (reinterpret_cast<PFN_CreateTex>(vt[0x50 / 4])(dev, static_cast<uint32_t>(w), static_cast<uint32_t>(h), 1U, 2U, ds_fmt, 0U, &dstex) < 0 || !dstex) return 0U; // 0x545632: test %ebx,%ebx; jne 0x54563d
    rt[8] = cl_ptr32_encode(dstex);
    void* dssurf = nullptr;
    void** dtvt = *reinterpret_cast<void***>(dstex);
    if (reinterpret_cast<PFN_GetSurf>(dtvt[0x3c / 4])(dstex, 0U, &dssurf) < 0 || !dssurf) return 0U; // 0x545654: cmpl $0x0,0x0(%ebp); jne 0x545661
    rt[7] = cl_ptr32_encode(dssurf);
  }
  uint32_t col_fmt = rt[0];
  if (ds_fmt == 0x50U || ds_fmt == 0x49U) col_fmt = 0x17U;
  void* ctex = nullptr;
  if (reinterpret_cast<PFN_CreateTex>(vt[0x50 / 4])(dev, static_cast<uint32_t>(w), static_cast<uint32_t>(h), 1U, 1U, col_fmt, 0U, &ctex) < 0 || !ctex) return 0U; // 0x54569f: test %edi,%edi; jne 0x5456aa
  rt[6] = cl_ptr32_encode(ctex);
  void* csurf = nullptr;
  void** ctvt = *reinterpret_cast<void***>(ctex);
  if (reinterpret_cast<PFN_GetSurf>(ctvt[0x3c / 4])(ctex, 0U, &csurf) < 0) return 0U;
  rt[5] = cl_ptr32_encode(csurf);
  return csurf ? 1U : 0U;
}

// 0x005456d0 FUN_005456d0 (CL_D3D_ReleaseRenderTarget)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3D_ReleaseRenderTarget(void* rt_ptr) {
  uint32_t* rt = reinterpret_cast<uint32_t*>(rt_ptr);
  const int idxs[4] = { 6, 5, 8, 7 };
  for (int i = 0; i < 4; ++i) {
    if (rt[idxs[i]] != 0U) { /* 0x5456db/5456eb/5456fb/54570b: cmp %edi,%eax; je */
      void* p = cl_ptr32_decode<void>(rt[idxs[i]]);
      void** vt = *reinterpret_cast<void***>(p);
      typedef uint32_t (CL_STDCALL *PFN_Release)(void*);
      reinterpret_cast<PFN_Release>(vt[2])(p);
      rt[idxs[i]] = 0U;
    }
  }
}

// 0x0054eeb0 FUN_0054eeb0 (CL_Scene_DrawShadowPassPrimGroup)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Scene_DrawShadowPassPrimGroup(
    void* dev, void* prim_grp, const void* ctrl_blk,
    const float* bone_mats, int32_t n_bones,
    const uint32_t* blend_tracks, const float* blend_weights, int32_t n_blends,
    float alpha, int32_t bump_slot, const float* light_mat, const void* pass_cfg) {
  (void)alpha;
  (void)bump_slot;
  (void)light_mat;
  if (!prim_grp) return; // 0x54eecd: cmp %ecx,%eax; je 0x54f6d0

  float vp[16];
  memcpy(vp, CL_GLOBAL_PTR(float, g_ViewProjMat, 0x01b4e528), sizeof(vp));
  float world_id[16] = {1,0,0,0, 0,1,0,0, 0,0,1,0, 0,0,0,1};

  const uint32_t* pg = reinterpret_cast<const uint32_t*>(prim_grp);
  const int32_t count = static_cast<int32_t>(pg[1]);
  uint8_t* base = cl_ptr32_decode<uint8_t>(pg[0]);
  uint32_t prev_skin = 0xffffffffU;
  const uint32_t* cfg = reinterpret_cast<const uint32_t*>(pass_cfg);
  const uint8_t* cfg_b = reinterpret_cast<const uint8_t*>(pass_cfg);

  float mvp_t[16]{};
  float l_mvp_t[16]{};
  float mv_t[16]{};
  float bone_t[64 * 16]{};

  for (int32_t i = 0; i < count; ++i) {
    uint8_t* pm_bytes = base + static_cast<size_t>(i) * 0x44U;
    uint32_t* pm = reinterpret_cast<uint32_t*>(pm_bytes);
    const uint32_t is_skinned = ((pm[4] & 0x0eU) == 0x0eU) ? 1U : 0U;
    const void* sm = cl_ptr32_decode<const void>(pm[0x0f]);

    CL_D3D_PrepareMeshAndMorphs(
        pm_bytes, sm, blend_tracks, blend_weights, n_blends, bone_mats, ctrl_blk, -1);

    const uint32_t soft_xform = pm[0x10] & 1U;
    if (soft_xform != prev_skin) {
      const float* light_vp = reinterpret_cast<const float*>(cfg_b + 0x10U);
      const float* view_mat = CL_GLOBAL_PTR(float, g_ViewMat, 0x01b4e294);
      void** dvt = *reinterpret_cast<void***>(dev);
      typedef int32_t (CL_STDCALL *PFN_SetXform)(void*, uint32_t, const float*);
      if (soft_xform != 0U) {
        reinterpret_cast<PFN_SetXform>(dvt[0x94 / 4])(dev, 0x100U, world_id);
        d3d_set_rs(0x97U, 0U);
        CL_Mat4_Transpose(mvp_t, vp);
        CL_Mat4_Transpose(l_mvp_t, light_vp);
        CL_Mat4_Transpose(mv_t, view_mat);
      } else if (is_skinned == 0U) {
        reinterpret_cast<PFN_SetXform>(dvt[0x94 / 4])(dev, 0x100U, bone_mats);
        float tmp[16];
        CL_Mat4_Mul(tmp, bone_mats, vp);
        CL_Mat4_Transpose(mvp_t, tmp);
        CL_Mat4_Mul(tmp, bone_mats, light_vp);
        CL_Mat4_Transpose(l_mvp_t, tmp);
        CL_Mat4_Mul(tmp, bone_mats, view_mat);
        CL_Mat4_Transpose(mv_t, tmp);
      } else {
        CL_Mat4_Transpose(mvp_t, vp);
        CL_Mat4_Transpose(l_mvp_t, light_vp);
        CL_Mat4_Transpose(mv_t, view_mat);
        for (int32_t b = 0; b < n_bones; ++b) {
          CL_Mat4_Transpose(bone_t + b * 16, bone_mats + b * 16);
        }
      }
      prev_skin = soft_xform;
    }

    const uint32_t cfg0 = cfg[0];
    const uint32_t cfg1 = cfg[1];
    bool upload_bones = false;

    if (cfg1 == 1U) {
      if (cfg0 == 1U) {
        CL_D3D_SetVertexShader(CL_GLOBAL_PTR(uint32_t, g_D3DShader8898, 0x01b87898)[is_skinned]);
        d3d_set_vs_const(4U, CL_GLOBAL_PTR(float, g_Unk00b4db68, 0x00b4db68), 1U);
        d3d_set_vs_const(16U, mvp_t, 4U);
        d3d_set_vs_const(20U, l_mvp_t, 4U);
        float tmp[16];
        CL_Mat4_Transpose(tmp, l_mvp_t);
        const uint32_t bias_u[16] = {
          0x3f000000U, 0U, 0U, 0U,
          0U, 0xbf000000U, 0U, 0U,
          0U, 0U, 0U, 0U,
          0x3f000000U, 0x3f000000U, 0x3f800000U, 0x3f800000U,
        };
        float bias[16];
        memcpy(bias, bias_u, sizeof(bias));
        CL_Mat4_Mul(tmp, tmp, bias);
        CL_Mat4_Transpose(tmp, tmp);
        d3d_set_vs_const(12U, tmp, 4U);
        float fx = 0.0f, fy = 0.0f;
        memcpy(&fx, cfg_b + 0x60U, 4U);
        memcpy(&fy, cfg_b + 0x64U, 4U);
        const float c8[4]  = {  fx,  fy, 0.0f, 0.0f };
        const float c9[4]  = { -fx,  fy, 0.0f, 0.0f };
        const float c10[4] = {  fx, -fy, 0.0f, 0.0f };
        const float c11[4] = { -fx, -fy, 0.0f, 0.0f };
        d3d_set_vs_const(8U, c8, 1U);
        d3d_set_vs_const(9U, c9, 1U);
        d3d_set_vs_const(10U, c10, 1U);
        d3d_set_vs_const(11U, c11, 1U);
        float f78 = 0.0f;
        memcpy(&f78, cfg_b + 0x78U, 4U);
        const float c5[4] = { f78, 1.0f, 0.0f, 0.0f };
        d3d_set_vs_const(5U, c5, 1U);
        d3d_set_vs_const(6U, reinterpret_cast<const float*>(cfg_b + 0x50U), 1U);
        d3d_set_ps(CL_GLOBAL_VAR(uint32_t, g_D3DPSShadowMap, 0x01b878e8));
        upload_bones = true;
      } else {
        CL_D3D_SetVertexShader(CL_GLOBAL_PTR(uint32_t, g_D3DShader8890, 0x01b87890)[is_skinned]);
        d3d_set_vs_const(4U, CL_GLOBAL_PTR(float, g_Unk00b4db68, 0x00b4db68), 1U);
        d3d_set_vs_const(16U, mvp_t, 4U);
        d3d_set_vs_const(20U, l_mvp_t, 4U);
        upload_bones = true;
      }
    } else if (cfg0 == 1U) {
      d3d_set_tex(0U, cl_ptr32_decode<void>(CL_GLOBAL_VAR(uint32_t, g_Unk01b4e060, 0x01b4e060)));
      CL_D3D_SetVertexShader(CL_GLOBAL_PTR(uint32_t, g_D3DShader88a0, 0x01b878a0)[is_skinned]);
      d3d_set_vs_const(16U, mvp_t, 4U);
      d3d_set_ps(CL_GLOBAL_VAR(uint32_t, g_D3DPSShadowClear, 0x01b878ec));
      upload_bones = true;
    } else if (cfg1 == 2U) {
      CL_D3D_SetVertexShader(CL_GLOBAL_PTR(uint32_t, g_D3DShader88a8, 0x01b878a8)[is_skinned]);
      d3d_set_vs_const(4U, CL_GLOBAL_PTR(float, g_Unk00b4db68, 0x00b4db68), 1U);
      d3d_set_vs_const(16U, mvp_t, 4U);
      d3d_set_vs_const(20U, mv_t, 4U);
      const uint32_t c5_u[4] = { 0x3f000000U, 0xbf000000U, 0x3f800000U, 0x3f800000U };
      const uint32_t c7_u[4] = { 0x3dcccccdU, 0xbdcccccdU, 0U, 0U };
      float c5[4], c7[4];
      memcpy(c5, c5_u, sizeof(c5));
      memcpy(c7, c7_u, sizeof(c7));
      const float c6[4] = { 1.0f, 1.0f, 0.0f, 0.0f };
      d3d_set_vs_const(5U, c5, 1U);
      d3d_set_vs_const(6U, c6, 1U);
      d3d_set_vs_const(7U, c7, 1U);
      upload_bones = true;
    } else if (cfg1 == 3U) {
      CL_D3D_SetVertexShader(CL_GLOBAL_PTR(uint32_t, g_D3DShader88b0, 0x01b878b0)[is_skinned]);
      d3d_set_vs_const(4U, CL_GLOBAL_PTR(float, g_Unk00b4db68, 0x00b4db68), 1U);
      d3d_set_vs_const(16U, mvp_t, 4U);
      d3d_set_vs_const(20U, mv_t, 4U);
      const uint32_t scale_u[16] = {
        0x3f000000U, 0U, 0U, 0U,
        0U, 0x3f000000U, 0U, 0U,
        0U, 0U, 0x3f800000U, 0U,
        0x3f000000U, 0x3f000000U, 0U, 0x3f800000U,
      };
      float scale_m[16];
      memcpy(scale_m, scale_u, sizeof(scale_m));
      float tmp[16];
      CL_Mat4_Transpose(tmp, scale_m);
      d3d_set_vs_const(12U, tmp, 4U);
      upload_bones = true;
    } else if (is_skinned != 0U) {
      CL_D3D_SetVertexShader(CL_GLOBAL_PTR(uint32_t, g_D3DShader88b8, 0x01b878b8)[1]);
      d3d_set_vs_const(4U, CL_GLOBAL_PTR(float, g_Unk00b4db68, 0x00b4db68), 1U);
      const float* mr = CL_GLOBAL_PTR(float, g_D3DMatRest_00b4db78, 0x00b4db78);
      const float c5[4] = { mr[4], mr[5], mr[6], mr[12] };
      d3d_set_vs_const(5U, c5, 1U);
      const float* amb = CL_GLOBAL_PTR(float, g_SceneAmbientColor, 0x01b774bc);
      float c6[4] = { amb[0], amb[1], amb[2], 0.0f };
      memcpy(&c6[3], CL_GLOBAL_PTR(int32_t, g_SceneLightEnabled, 0x01b774c8), 4U);
      d3d_set_vs_const(6U, c6, 1U);
      d3d_set_vs_const(16U, mvp_t, 4U);
      d3d_set_vs_const(20U, l_mvp_t, 4U);
      const float zeros[4] = {};
      for (uint32_t reg = 8U; reg < 14U; reg += 2U) {
        d3d_set_vs_const(reg, zeros, 1U);
        d3d_set_vs_const(reg + 1U, zeros, 1U);
      }
      upload_bones = true;
    } else {
      CL_D3D_SetVertexShader(pm[4] & 0x1fffU);
    }

    if (upload_bones && is_skinned != 0U) {
      for (int32_t b = 0; b < n_bones; ++b) {
        if (b >= CL_Shader_MaxFixedMatrices()) break;
        d3d_set_vs_const(static_cast<uint32_t>(24 + b * 3), bone_t + b * 16, 3U);
      }
    }

    d3d_set_stream(0U, get_prim_vb(pm), pm[6]);
    d3d_set_indices(get_prim_ib(pm), 0U);
    d3d_draw_indexed(4U, 0U, pm[2], 0U, static_cast<int32_t>(pm[3]) / 3);
  }
  CL_D3D_ClearFogVertexShaderConst();
}

// 0x00547ea0 FUN_00547ea0 (CL_SceneMeshObj_RenderShadowPass)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_SceneMeshObj_RenderShadowPass(void* mesh_obj, const void* pass_cfg) {
  uint8_t* m = reinterpret_cast<uint8_t*>(mesh_obj);
  uint32_t parent_h = 0U, tmpl_h = 0U;
  memcpy(&parent_h, m + 8U, 4U);
  memcpy(&tmpl_h, m + 4U, 4U);
  uint8_t* parent = cl_ptr32_decode<uint8_t>(parent_h);
  uint8_t* tmpl = cl_ptr32_decode<uint8_t>(tmpl_h);
  if (CL_SceneMeshObj_IsVisible(mesh_obj) == 0U) return;
  const uint32_t* cfg = reinterpret_cast<const uint32_t*>(pass_cfg);
  const uint32_t pass_mode = cfg[2];
  uint32_t saved_dc = 0U;
  memcpy(&saved_dc, m + 0xdcU, 4U);
  if (pass_mode == 0U) {
    CL_SceneMeshObj_CullAABB(mesh_obj, tmpl, nullptr);
    uint32_t e0 = 0U;
    memcpy(&e0, m + 0xe0U, 4U);
    if (e0 != 0U) return;
  } else if (pass_mode == 1U) {
    const uint32_t z = 0U;
    memcpy(m + 0xdcU, &z, 4U);
  } else if (pass_mode == 2U) {
    const uint32_t o = 1U;
    memcpy(m + 0xdcU, &o, 4U);
  } else if (pass_mode == 3U) {
    uint32_t e0 = 0U;
    memcpy(&e0, m + 0xe0U, 4U);
    if (e0 != 0U) return;
  }
  if (parent) {
    uint32_t p144 = 0U;
    memcpy(&p144, parent + 0x144U, 4U);
    if (p144 == 0U) {
      const uint32_t one = 1U;
      memcpy(parent + 0x144U, &one, 4U);
    }
    CL_Mat4_Copy(reinterpret_cast<float*>(m + 0x5cU), reinterpret_cast<const float*>(parent + 0x10U));
  }
  float light_mat[16]{};
  if (cfg[1] == 1U) {
    memcpy(light_mat, reinterpret_cast<const uint8_t*>(pass_cfg) + 0x10U, 64U);
  }
  uint32_t blend_tracks[8]{};
  float blend_weights[8]{};
  const int32_t n_blends = CL_SceneMeshObj_GatherBlendTracks(mesh_obj, blend_tracks, blend_weights);
  uint32_t pal_h = 0U;
  const int32_t n_bones = CL_SceneMeshObj_BuildBonePalette(mesh_obj, &pal_h);
  float* pal = cl_ptr32_decode<float>(pal_h);
  void* dev = reinterpret_cast<void*>(CL_GLOBAL_VAR(uintptr_t, g_D3DDeviceGlobal, 0x00b4dbd0));
  uint32_t sub_h = 0U;
  float alpha = 1.0f;
  memcpy(&sub_h, m + 0xecU, 4U);
  memcpy(&alpha, m + 0x18U, 4U);
  const void* sub_mesh = cl_ptr32_decode<const void>(sub_h);
  if (n_bones != 0) {
    int32_t n_f4 = 0;
    memcpy(&n_f4, m + 0xf4U, 4U);
    if (n_f4 > 0) {
      CL_Scene_DrawShadowPassPrimGroup(dev, m + 0xf0U, sub_mesh, pal, n_bones,
                                       blend_tracks, blend_weights, n_blends, alpha, 0, light_mat, pass_cfg);
    }
  }
  if (pal != nullptr) { // 0x548261: test %eax,%eax; je 0x54826e
    free(pal);
  }
  if (pass_mode == 1U || pass_mode == 2U) {
    memcpy(m + 0xdcU, &saved_dc, 4U);
  }
}

// 0x00546df0 FUN_00546df0 (CL_SceneModel_RenderShadowPass)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_SceneModel_RenderShadowPass(void* model_ptr, const void* pass_cfg) {
  uint8_t* mdl = reinterpret_cast<uint8_t*>(model_ptr);
  uint32_t b0 = 0U, active = 0U;
  memcpy(&b0, mdl + 0xb0U, 4U);
  memcpy(&active, mdl + 4U, 4U);
  if (b0 != 0U || active == 0U) return;
  void* dev = reinterpret_cast<void*>(CL_GLOBAL_VAR(uintptr_t, g_D3DDeviceGlobal, 0x00b4dbd0));
  void** vt = *reinterpret_cast<void***>(dev);
  typedef int32_t (CL_STDCALL *PFN_SetXform)(void*, uint32_t, const void*);
  reinterpret_cast<PFN_SetXform>(vt[0x94 / 4])(dev, 2U, CL_GLOBAL_PTR(float, g_ViewMat, 0x01b4e294));
  reinterpret_cast<PFN_SetXform>(vt[0x94 / 4])(dev, 3U, CL_GLOBAL_PTR(float, g_ViewProjOnlyMat, 0x01b4e590));
  const uint32_t zero = 0U;
  memcpy(mdl + 0x144U, &zero, 4U);
  int32_t n_meshes = 0;
  uint32_t arr_h = 0U;
  memcpy(&n_meshes, mdl + 0x10cU, 4U);
  memcpy(&arr_h, mdl + 0x108U, 4U);
  const uint32_t* arr = cl_ptr32_decode<const uint32_t>(arr_h);
  for (int32_t i = 0; i < n_meshes; ++i) {
    uint8_t* mo = cl_ptr32_decode<uint8_t>(arr[i]);
    float alpha = 1.0f;
    memcpy(&alpha, mo + 0x18U, 4U);
    if (alpha < 0.999f) {
      CL_SceneMeshObj_RenderShadowPass(mo, pass_cfg);
    } else {
      uint32_t e0 = 0U;
      memcpy(&e0, mo + 0xe0U, 4U);
      e0 |= 4U;
      memcpy(mo + 0xe0U, &e0, 4U);
    }
  }
}

} // namespace cl_decomp
