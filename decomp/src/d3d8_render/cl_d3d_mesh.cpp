#include "cl_types.h"
#include "cl_globals.h"
#include <string.h>

namespace cl_decomp {

extern "C" uint32_t CL_CDECL CL_Fvf_GetTexCoordFormat(uint32_t fvf, uint32_t coord_idx);
extern "C" void*    CL_CDECL CL_Fvf_GetFieldPtr(void* base_ptr, uint32_t fvf, uint32_t mask);
extern "C" void*    CL_CDECL CL_Fvf_GetNormalPtr(void* base_ptr, uint32_t fvf);
extern "C" void*    CL_CDECL CL_Fvf_GetTexCoordPtr(void* base_ptr, uint32_t fvf, uint32_t coord_idx);
extern "C" float*   CL_CDECL CL_Vec3_Normalize(float* out, const float* in);

namespace {

// helper: FVF vertex tangent field pointer lookup
inline uint8_t* get_tangent_ptr(void* base_ptr, uint32_t fvf) {
  return reinterpret_cast<uint8_t*>(CL_Fvf_GetFieldPtr(base_ptr, fvf, 0x10U));
}

// helper: D3D8 SetRenderState wrapper
inline void d3d_set_rs(uint32_t state, uint32_t val) {
  const uintptr_t dev_addr = CL_GLOBAL_VAR(uintptr_t, g_D3DDeviceGlobal, 0x00b4dbd0);
  if (!dev_addr) return;
  void* dev = reinterpret_cast<void*>(dev_addr);
  void** vt = *reinterpret_cast<void***>(dev);
  typedef int32_t (CL_STDCALL *PFN)(void*, uint32_t, uint32_t);
  reinterpret_cast<PFN>(vt[0xc8 / 4])(dev, state, val);
}

// helper: D3D8 SetTexture wrapper
inline void d3d_set_tex(uint32_t stage, void* tex) {
  const uintptr_t dev_addr = CL_GLOBAL_VAR(uintptr_t, g_D3DDeviceGlobal, 0x00b4dbd0);
  if (!dev_addr) return;
  void* dev = reinterpret_cast<void*>(dev_addr);
  void** vt = *reinterpret_cast<void***>(dev);
  typedef int32_t (CL_STDCALL *PFN)(void*, uint32_t, void*);
  reinterpret_cast<PFN>(vt[0xf4 / 4])(dev, stage, tex);
}

// helper: D3D8 SetTextureStageState wrapper
inline void d3d_set_tss(uint32_t stage, uint32_t type, uint32_t val) {
  const uintptr_t dev_addr = CL_GLOBAL_VAR(uintptr_t, g_D3DDeviceGlobal, 0x00b4dbd0);
  if (!dev_addr) return;
  void* dev = reinterpret_cast<void*>(dev_addr);
  void** vt = *reinterpret_cast<void***>(dev);
  typedef int32_t (CL_STDCALL *PFN)(void*, uint32_t, uint32_t, uint32_t);
  reinterpret_cast<PFN>(vt[0xfc / 4])(dev, stage, type, val);
}

// helper: D3D8 SetVertexShader wrapper
inline int32_t d3d_set_vs(uint32_t handle) {
  const uintptr_t dev_addr = CL_GLOBAL_VAR(uintptr_t, g_D3DDeviceGlobal, 0x00b4dbd0);
  if (!dev_addr) return -1;
  void* dev = reinterpret_cast<void*>(dev_addr);
  void** vt = *reinterpret_cast<void***>(dev);
  typedef int32_t (CL_STDCALL *PFN)(void*, uint32_t);
  return reinterpret_cast<PFN>(vt[0x130 / 4])(dev, handle);
}

// helper: D3D8 SetVertexShaderConstant wrapper
inline void d3d_set_vs_const(uint32_t reg, const float* data, uint32_t count) {
  const uintptr_t dev_addr = CL_GLOBAL_VAR(uintptr_t, g_D3DDeviceGlobal, 0x00b4dbd0);
  if (!dev_addr) return;
  void* dev = reinterpret_cast<void*>(dev_addr);
  void** vt = *reinterpret_cast<void***>(dev);
  typedef int32_t (CL_STDCALL *PFN)(void*, uint32_t, const float*, uint32_t);
  reinterpret_cast<PFN>(vt[0x13c / 4])(dev, reg, data, count);
}

// helper: D3D8 SetStreamSource wrapper
inline void d3d_set_stream(uint32_t stream, void* vb, uint32_t stride) {
  const uintptr_t dev_addr = CL_GLOBAL_VAR(uintptr_t, g_D3DDeviceGlobal, 0x00b4dbd0);
  if (!dev_addr) return;
  void* dev = reinterpret_cast<void*>(dev_addr);
  void** vt = *reinterpret_cast<void***>(dev);
  typedef int32_t (CL_STDCALL *PFN)(void*, uint32_t, void*, uint32_t);
  reinterpret_cast<PFN>(vt[0x14c / 4])(dev, stream, vb, stride);
}

// helper: D3D8 SetIndices wrapper
inline void d3d_set_indices(void* ib, uint32_t base_vtx) {
  const uintptr_t dev_addr = CL_GLOBAL_VAR(uintptr_t, g_D3DDeviceGlobal, 0x00b4dbd0);
  if (!dev_addr) return;
  void* dev = reinterpret_cast<void*>(dev_addr);
  void** vt = *reinterpret_cast<void***>(dev);
  typedef int32_t (CL_STDCALL *PFN)(void*, void*, uint32_t);
  reinterpret_cast<PFN>(vt[0x154 / 4])(dev, ib, base_vtx);
}

// helper: D3D8 SetPixelShader wrapper
inline void d3d_set_ps(uint32_t handle) {
  const uintptr_t dev_addr = CL_GLOBAL_VAR(uintptr_t, g_D3DDeviceGlobal, 0x00b4dbd0);
  if (!dev_addr) return;
  void* dev = reinterpret_cast<void*>(dev_addr);
  void** vt = *reinterpret_cast<void***>(dev);
  typedef int32_t (CL_STDCALL *PFN)(void*, uint32_t);
  reinterpret_cast<PFN>(vt[0x160 / 4])(dev, handle);
}

// helper: D3D8 DrawIndexedPrimitive wrapper
inline void d3d_draw_indexed(uint32_t prim_type, uint32_t min_idx, uint32_t num_verts,
                             uint32_t start_idx, uint32_t prim_cnt) {
  const uintptr_t dev_addr = CL_GLOBAL_VAR(uintptr_t, g_D3DDeviceGlobal, 0x00b4dbd0);
  if (!dev_addr) return;
  void* dev = reinterpret_cast<void*>(dev_addr);
  void** vt = *reinterpret_cast<void***>(dev);
  typedef int32_t (CL_STDCALL *PFN)(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
  reinterpret_cast<PFN>(vt[0x11c / 4])(dev, prim_type, min_idx, num_verts, start_idx, prim_cnt);
}

// helper: D3D8 VertexBuffer Lock wrapper
inline int32_t vb_lock(void* vb, uint32_t offset, uint32_t size, void** out_ptr, uint32_t flags) {
  void** vt = *reinterpret_cast<void***>(vb);
  typedef int32_t (CL_STDCALL *PFN)(void*, uint32_t, uint32_t, void**, uint32_t);
  return reinterpret_cast<PFN>(vt[0x2c / 4])(vb, offset, size, out_ptr, flags);
}

// helper: D3D8 VertexBuffer Unlock wrapper
inline int32_t vb_unlock(void* vb) {
  void** vt = *reinterpret_cast<void***>(vb);
  typedef int32_t (CL_STDCALL *PFN)(void*);
  return reinterpret_cast<PFN>(vt[0x30 / 4])(vb);
}

} // namespace

// 0x005493f0 FUN_005493f0 (CL_D3D_SetVertexShader)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_D3D_SetVertexShader(uint32_t shader_handle) {
  if (CL_GLOBAL_VAR(uint32_t, g_SceneStageModeFlag, 0x01b888fc) != 0U) {
    const uint8_t* custom = CL_GLOBAL_PTR(uint8_t, g_D3DShaderIsCustom, 0x01b77828);
    if (shader_handle < 0x10000U && custom[shader_handle] == 0U) {
      d3d_set_rs(0x99U, 0U);
    } else {
      d3d_set_rs(0x99U, 1U);
    }
  }
  return (d3d_set_vs(shader_handle) >= 0) ? 1U : 0U;
}

// 0x0054a4f0 FUN_0054a4f0 (CL_D3D_UpdateTexCoordStream)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3D_UpdateTexCoordStream(
    void* dst_base, uint32_t dst_fvf, uint32_t dst_stride,
    const void* src_base, uint32_t src_fvf, uint32_t src_stride,
    int32_t vert_count, uint32_t dst_coord_idx, uint32_t src_coord_idx) {
  if ((dst_fvf & 0xf00U) == 0U || vert_count <= 0) return;
  uint8_t* d = reinterpret_cast<uint8_t*>(dst_base);
  const uint8_t* s = reinterpret_cast<const uint8_t*>(src_base);
  for (int32_t i = 0; i < vert_count; ++i) {
    const uint32_t fmt = CL_Fvf_GetTexCoordFormat(dst_fvf, dst_coord_idx);
    const uint32_t* sp = reinterpret_cast<const uint32_t*>(
        CL_Fvf_GetTexCoordPtr(const_cast<uint8_t*>(s), src_fvf, src_coord_idx));
    uint32_t* dp = reinterpret_cast<uint32_t*>(
        CL_Fvf_GetTexCoordPtr(d, dst_fvf, dst_coord_idx));
    if (fmt == 1U) {
      dp[0] = sp[0];
      dp[1] = sp[1];
      dp[2] = sp[2];
    } else {
      dp[0] = sp[0];
      dp[1] = sp[1];
    }
    d += dst_stride;
    s += src_stride;
  }
}

// 0x0054a690 FUN_0054a690 (CL_D3D_UpdateBumpTangentStream)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3D_UpdateBumpTangentStream(
    void* dst_base, uint32_t dst_fvf, uint32_t dst_stride,
    const void* src_base, uint32_t src_fvf, uint32_t src_stride,
    int32_t vert_count, uint32_t dst_coord_idx) {
  if ((dst_fvf & 0xf00U) == 0U || vert_count <= 0) return;
  if (CL_GLOBAL_VAR(uint32_t, g_BumpTangentSrcMode, 0x01bfdc04) == 0U) {
    void* s_tex_ptr = CL_Fvf_GetFieldPtr(const_cast<void*>(src_base), src_fvf, 0x2000U);
    void* d_tex_ptr = CL_Fvf_GetTexCoordPtr(dst_base, dst_fvf, dst_coord_idx);
    const uintptr_t s_tex_off = reinterpret_cast<uintptr_t>(s_tex_ptr) - reinterpret_cast<uintptr_t>(src_base);
    const uintptr_t d_tex_off = reinterpret_cast<uintptr_t>(d_tex_ptr) - reinterpret_cast<uintptr_t>(dst_base);
    if (d_tex_off + 36U > dst_stride) return;
    const uint8_t* src_p = reinterpret_cast<const uint8_t*>(src_base) + s_tex_off + 0x0cU;
    uint8_t* dst_p = reinterpret_cast<uint8_t*>(dst_base) + d_tex_off + 0x0cU;
    for (int32_t i = 0; i < vert_count; ++i) {
      memcpy(dst_p - 0x0cU, src_p - 0x0cU, 36U);
      src_p += src_stride;
      dst_p += dst_stride;
    }
  } else {
    void* d_tex_ptr = CL_Fvf_GetTexCoordPtr(dst_base, dst_fvf, dst_coord_idx);
    const uintptr_t d_tex_off = reinterpret_cast<uintptr_t>(d_tex_ptr) - reinterpret_cast<uintptr_t>(dst_base);
    if (d_tex_off + 36U > dst_stride) return;
    uint8_t* dst_p = reinterpret_cast<uint8_t*>(dst_base) + d_tex_off + 0x0cU;
    const uint8_t* tan_fb = reinterpret_cast<const uint8_t*>(
        CL_GLOBAL_PTR(uint32_t, g_BumpFallbackVecs, 0x01b8890c));
    for (int32_t i = 0; i < vert_count; ++i) {
      const size_t src_off = static_cast<size_t>(i) * 0x24U;
      memcpy(dst_p - 0x0cU, (tan_fb - 0x0cU) + src_off, 12U);
      memcpy(dst_p,         tan_fb + src_off, 12U);
      memcpy(dst_p + 0x0cU, (tan_fb + 0x0cU) + src_off, 12U);
      dst_p += dst_stride;
    }
  }
  (void)get_tangent_ptr;
  (void)CL_Fvf_GetNormalPtr;
}

// 0x0054a990 FUN_0054a990 (CL_D3D_ApplyStageClampModes)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3D_ApplyStageClampModes(const void* mat_ent, uint32_t stage) {
  const uint8_t* m = reinterpret_cast<const uint8_t*>(mat_ent);
  const uint32_t* tbl = CL_GLOBAL_PTR(uint32_t, g_D3DTexStageClampTable, 0x00627bdc);
  uint16_t idx_u = 0U, idx_v = 0U;
  memcpy(&idx_u, m + 0x10U, 2U);
  memcpy(&idx_v, m + 0x12U, 2U);
  d3d_set_tss(stage, 0x0dU, tbl[idx_u]);
  d3d_set_tss(stage, 0x0eU, tbl[idx_v]);
  const uint32_t filter = ((m[8] & 8U) == 0U) ? 1U : 2U;
  d3d_set_tss(stage, 0x11U, filter);
  d3d_set_tss(stage, 0x10U, filter);
  d3d_set_tss(stage, 0x12U, filter);
}

// 0x0054b2a0 FUN_0054b2a0 (CL_D3D_DrawMeshEnvPass)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_D3D_DrawMeshEnvPass(
    void* mesh_prim, const void* src_mesh, const void* mat_ent,
    const float* light_mat_colors, void* tex2, const float* light_dir,
    const float* cam_dir, const float* c9_color, uint32_t has_spec, int32_t shader_idx) {
  (void)src_mesh;
  (void)mat_ent;
  void* dummy_tex = reinterpret_cast<void*>(
      static_cast<uintptr_t>(CL_GLOBAL_VAR(uint32_t, g_SceneD3DVertexFmt, 0x01b4e180)));

  d3d_set_tex(0U, dummy_tex);
  d3d_set_tss(0U, 0x0bU, 0U);
  d3d_set_tss(0U, 0x0dU, 3U);
  d3d_set_tss(0U, 0x0eU, 3U);
  d3d_set_tss(0U, 0x11U, 2U);
  d3d_set_tss(0U, 0x10U, 2U);

  d3d_set_tex(1U, dummy_tex);
  d3d_set_tss(1U, 0x0bU, 1U);
  d3d_set_tss(1U, 0x0dU, 3U);
  d3d_set_tss(1U, 0x0eU, 3U);
  d3d_set_tss(1U, 0x11U, 2U);
  d3d_set_tss(1U, 0x10U, 2U);

  d3d_set_tex(2U, tex2);

  float c4[4] = {};
  if (cam_dir == nullptr) { /* 0x54b3b8: test %esi,%esi; jne 0x54b46e */
    memcpy(c4, light_mat_colors, 16U);
    const uint32_t* vs_arr = CL_GLOBAL_PTR(uint32_t, g_D3DEnvShaderIds, 0x01b87868);
    CL_D3D_SetVertexShader(vs_arr[shader_idx]);
    d3d_set_vs_const(4U, c4, 1U);
    d3d_set_vs_const(8U, light_dir, 1U);
    d3d_set_vs_const(9U, c9_color, 1U);
    d3d_set_ps(CL_GLOBAL_VAR(uint32_t, g_D3DPSBump, 0x01b878d0));
  } else {
    memcpy(c4, light_mat_colors + 8, 16U);
    if (has_spec == 0U) {
      const uint32_t* vs_arr = CL_GLOBAL_PTR(uint32_t, g_D3DEnvShaderIds, 0x01b87868);
      CL_D3D_SetVertexShader(vs_arr[shader_idx]);
      d3d_set_vs_const(4U, c4, 1U);
      float half_vec[4] = {
        light_dir[0] + cam_dir[0], light_dir[1] + cam_dir[1], light_dir[2] + cam_dir[2], c4[3]
      };
      CL_Vec3_Normalize(half_vec, half_vec);
      d3d_set_vs_const(8U, half_vec, 1U);
      d3d_set_vs_const(9U, c9_color, 1U);
    } else {
      const uint32_t* vs_arr = CL_GLOBAL_PTR(uint32_t, g_D3DEnvSpecShaderIds, 0x01b87870);
      CL_D3D_SetVertexShader(vs_arr[shader_idx]);
      d3d_set_vs_const(4U, c4, 1U);
      d3d_set_vs_const(8U, light_dir, 1U);
      d3d_set_vs_const(9U, c9_color, 1U);
      d3d_set_vs_const(10U, cam_dir, 1U);
    }
    d3d_set_ps(CL_GLOBAL_VAR(uint32_t, g_D3DPSBumpSpec, 0x01b878d8));
  }

  const uint32_t* prim = reinterpret_cast<const uint32_t*>(mesh_prim);
  d3d_set_stream(0U, cl_ptr32_decode(prim[0]), prim[6]);
  d3d_set_indices(cl_ptr32_decode(prim[1]), 0U);
  d3d_draw_indexed(4U, 0U, prim[2], 0U, static_cast<uint32_t>(static_cast<int32_t>(prim[3]) / 3));
  d3d_set_ps(0U);
  return 1U;
}

// 0x0054bb80 FUN_0054bb80 (CL_D3D_DrawMeshBumpPass)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_D3D_DrawMeshBumpPass(
    void* mesh_prim, const void* src_mesh, const void* mat_arr, int32_t mat_idx,
    const float* light_mat_colors, void* tex0, void* tex2, const float* light_dir,
    const float* cam_dir, const float* c9_color, uint32_t has_spec, int32_t shader_idx) {
  if (!tex0) return 0U; /* 0x54bb9d: test %ebp,%ebp; jne 0x54bbac */

  uint32_t* prim = reinterpret_cast<uint32_t*>(mesh_prim);
  const uint32_t* src = reinterpret_cast<const uint32_t*>(src_mesh);
  const uint8_t* mat_ent =
      reinterpret_cast<const uint8_t*>(mat_arr) + static_cast<size_t>(mat_idx + 4) * 0x38U;
  uint32_t uv_src = 0U;
  memcpy(&uv_src, mat_ent + 4U, 4U);

  if (prim[7] != uv_src) {
    void* vb = cl_ptr32_decode(prim[0]);
    void* vb_data = nullptr;
    vb_lock(vb, 0U, 0U, &vb_data, 0U);
    CL_D3D_UpdateTexCoordStream(
        vb_data, prim[4], prim[6],
        cl_ptr32_decode(src[0]), src[1], src[7], static_cast<int32_t>(src[5]),
        0U, uv_src);
    vb_unlock(vb);
    prim[7] = uv_src;
  }

  if (prim[8] != 99U) {
    void* vb = cl_ptr32_decode(prim[0]);
    void* vb_data = nullptr;
    vb_lock(vb, 0U, 0U, &vb_data, 0U);
    CL_D3D_UpdateBumpTangentStream(
        vb_data, prim[4], prim[6],
        cl_ptr32_decode(src[0]), src[1], src[7], static_cast<int32_t>(src[5]),
        1U);
    vb_unlock(vb);
    prim[8] = 99U;
    prim[9] = 99U;
    prim[10] = 99U;
  }

  void* dummy_tex = reinterpret_cast<void*>(
      static_cast<uintptr_t>(CL_GLOBAL_VAR(uint32_t, g_SceneD3DVertexFmt, 0x01b4e180)));

  d3d_set_tex(0U, tex0);
  d3d_set_tss(0U, 0x0bU, 0U);
  CL_D3D_ApplyStageClampModes(mat_ent, 0U);

  d3d_set_tex(1U, dummy_tex);
  d3d_set_tss(1U, 0x0bU, 1U);
  d3d_set_tss(1U, 0x0dU, 3U);
  d3d_set_tss(1U, 0x0eU, 3U);
  d3d_set_tss(1U, 0x11U, 2U);
  d3d_set_tss(1U, 0x10U, 2U);

  d3d_set_tex(2U, tex2);
  CL_D3D_ApplyStageClampModes(mat_ent, 2U);

  float c4[4] = {};
  if (cam_dir == nullptr) { /* 0x54bd33: test %edi,%edi; jne 0x54bde9 */
    memcpy(c4, light_mat_colors, 16U);
    const uint32_t* vs_arr = CL_GLOBAL_PTR(uint32_t, g_D3DBumpShaderIds, 0x01b87848);
    CL_D3D_SetVertexShader(vs_arr[shader_idx]);
    d3d_set_vs_const(4U, c4, 1U);
    d3d_set_vs_const(8U, light_dir, 1U);
    d3d_set_vs_const(9U, c9_color, 1U);
    d3d_set_ps(CL_GLOBAL_VAR(uint32_t, g_D3DPSBump, 0x01b878d0));
  } else {
    memcpy(c4, light_mat_colors + 8, 16U);
    if (has_spec == 0U) {
      const uint32_t* vs_arr = CL_GLOBAL_PTR(uint32_t, g_D3DBumpShaderIds, 0x01b87848);
      CL_D3D_SetVertexShader(vs_arr[shader_idx]);
      d3d_set_vs_const(4U, c4, 1U);
      float half_vec[4] = {
        light_dir[0] + cam_dir[0], light_dir[1] + cam_dir[1], light_dir[2] + cam_dir[2], c4[3]
      };
      CL_Vec3_Normalize(half_vec, half_vec);
      d3d_set_vs_const(8U, half_vec, 1U);
      d3d_set_vs_const(9U, c9_color, 1U);
    } else {
      const uint32_t* vs_arr = CL_GLOBAL_PTR(uint32_t, g_D3DBumpSpecShaderIds, 0x01b87850);
      CL_D3D_SetVertexShader(vs_arr[shader_idx]);
      d3d_set_vs_const(4U, c4, 1U);
      d3d_set_vs_const(8U, light_dir, 1U);
      d3d_set_vs_const(9U, c9_color, 1U);
      d3d_set_vs_const(10U, cam_dir, 1U);
    }
    d3d_set_ps(CL_GLOBAL_VAR(uint32_t, g_D3DPSBumpSpec, 0x01b878d8));
  }

  d3d_set_stream(0U, cl_ptr32_decode(prim[0]), prim[6]);
  d3d_set_indices(cl_ptr32_decode(prim[1]), 0U);
  d3d_draw_indexed(4U, 0U, prim[2], 0U, static_cast<uint32_t>(static_cast<int32_t>(prim[3]) / 3));
  d3d_set_ps(0U);
  return 1U;
}

// 0x0054c950 FUN_0054c950 (CL_D3D_DrawMeshBasicPass)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_D3D_DrawMeshBasicPass(
    void* mesh_prim, const void* mat_ent, const float* light_dir,
    const float* light_col, const void* unused_4, uint32_t has_spec, int32_t shader_idx) {
  (void)mat_ent;
  (void)unused_4;
  const uint32_t vs = (has_spec != 0U)
      ? CL_GLOBAL_PTR(uint32_t, g_D3DBasicSpecShaderIds, 0x01b87840)[shader_idx]
      : CL_GLOBAL_PTR(uint32_t, g_D3DBasicShaderIds, 0x01b87838)[shader_idx];
  CL_D3D_SetVertexShader(vs);
  d3d_set_vs_const(4U, light_col, 1U);
  d3d_set_vs_const(5U, light_dir, 1U);
  d3d_set_ps(0U);
  d3d_set_tss(0U, 1U, 1U);
  d3d_set_tss(0U, 4U, 1U);
  const uint32_t* prim = reinterpret_cast<const uint32_t*>(mesh_prim);
  d3d_set_stream(0U, cl_ptr32_decode(prim[0]), prim[6]);
  d3d_set_indices(cl_ptr32_decode(prim[1]), 0U);
  d3d_draw_indexed(4U, 0U, prim[2], 0U, static_cast<uint32_t>(static_cast<int32_t>(prim[3]) / 3));
  return 1U;
}

} // namespace cl_decomp
