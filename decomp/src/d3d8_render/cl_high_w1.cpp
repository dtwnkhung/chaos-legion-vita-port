// ============================================================================
// Chaos Legion Decompilation — High-Address Engine Functions (0x00510000+)
// Owned by W1 (d3d8_render / framework / cpc_anim / tex_mgr / audio helpers)
// ============================================================================

#include "cl_globals.h"
#include "cl_platform.h"
#include "cl_types.h"

#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <cstring>

namespace cl_globals {
extern uint32_t g_SndVtbl_0059e6d8[8];
uint32_t g_Unk01c7339c = 0U;            // 0x01c7339c
// g_SoundBaseDir_01c733ac moved to cl_globals.h/.cpp
int32_t  g_SceneMatStackDepth = 0;      // 0x01b4eeb8
uint8_t  g_SceneMatStack[0x800] = {};   // 0x01b4e614 (32 * 0x40)
int32_t  g_SceneProjStackDepth = 0;     // 0x01b4eebc
float    g_SceneProjStack[32 * 4] = {}; // 0x01b4e2d4 (32 * 0x10)
float    g_SceneProjCur[4] = { 1.0f, 0.75f, 0.25f, 100.0f }; // 0x00607dd0
uint32_t g_D3DCapsFlag00b4dc00 = 0U;    // 0x00b4dc00
uint32_t g_D3DCapsFlag00b4dc04 = 0U;    // 0x00b4dc04
uint32_t g_D3DCapsFlag00b4dd24 = 0U;    // 0x00b4dd24
}  // namespace cl_globals

namespace cl_decomp {

extern "C" {
void     CL_CDECL CL_TexMgr_SetUseDirectPath(uint32_t enable);                       // 0x005428b0
void     CL_CDECL CL_Scene_SetViewport(uint32_t mode, float aspect);                 // 0x00542e70
void     CL_CDECL CL_Scene_SetViewMat(const float* view_m);                          // 0x00542fe0
void     CL_CDECL CL_Scene_SetProjection(float w, float h, float zn, float zf);      // 0x00542ec0
void     CL_CDECL CL_Mat4_Copy(void* dst, const void* src);                          // 0x00543ba0
float*   CL_CDECL CL_Mat4_Transpose(float* out, const float* in);                    // 0x00543bc0
void     CL_CDECL CL_Mat4_MulRev(float* out, const float* a, const float* b);        // 0x00543bd0
void     CL_CDECL CL_Mat4_InvRigid(float* out, const float* m);                      // 0x00543bf0
void     CL_CDECL CL_Mat4_Identity(float* out);                                      // 0x00543ce0
void     CL_CDECL CL_Mat4_MulRotZ(float* out, const float* in, float angle);         // 0x00543d20
void     CL_CDECL CL_Mat4_MulRotX(float* out, const float* in, float angle);         // 0x00543d50
void     CL_CDECL CL_Mat4_MulRotY(float* out, const float* in, float angle);         // 0x00543d80
void     CL_CDECL CL_Vec3_TransformPoint4x3(float* out, const float* m, const float* v); // 0x00543e70
float    CL_CDECL CL_Vec3_DotRaw(const float* a, const float* b);                    // 0x00543f50
void     CL_CDECL CL_Vec4_Copy(void* dst, const void* src);                          // 0x005440c0
void     CL_CDECL CL_Vec4_Add(float* out, const float* a, const float* b);           // 0x005440e0
void     CL_CDECL CL_Vec4_Sub(float* out, const float* a, const float* b);           // 0x00544140
void     CL_CDECL CL_Vec3_CrossVec4(float* out, const float* a, const float* b);     // 0x00544280
void     CL_CDECL CL_Vec3_NormalizeVec4(float* out, const float* in);                // 0x005442f0
void     CL_CDECL CL_Vec4_Scale(float* out, const float* v, float scale);            // 0x00544380
uint32_t CL_CDECL CL_SceneModel_LoadTextures(void* tmpl_obj);                        // 0x00552e70
void     CL_CDECL CL_StageModel_ReleaseAllBuffers(void* stage_model);                // 0x00551c40
uint32_t CL_CDECL CL_Cpc_UploadAllMeshBuffers(void* model_ptr);                      // 0x00545ff0
void     CL_CDECL CL_TexData_Release(void* tex_data);                                // 0x005423c0
uint32_t CL_CDECL CL_TexData_Upload(void* tex_data);                                 // 0x00541e90
}

// ============================================================================
// Batch 1 (16 funcs: 0x00541450..0x005567b0)
// ============================================================================

// 0x00541450 FUN_00541450 (CL_Math_IdentityF32)
// @verified: emu_ab
// @vita: yes
extern "C" float CL_CDECL CL_Math_IdentityF32(float v) {
  return v;
}

// 0x005413a0 FUN_005413a0 (CL_TexMgr_SetUseDirectPathThunk)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_TexMgr_SetUseDirectPathThunk(uint32_t enable) {
  CL_TexMgr_SetUseDirectPath(enable);
}

// 0x00541a60 FUN_00541a60 (CL_Tex_ReadU16)
// @verified: emu_ab
// @vita: yes
extern "C" uint16_t CL_CDECL CL_Tex_ReadU16(const void* p) {
  // 00541a66..00541a6b reads two bytes, without an alignment precondition.
  uint16_t value;
  memcpy(&value, p, sizeof(value));
  return value;
}

// 0x00541a70 FUN_00541a70 (CL_Tex_ReadU32)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Tex_ReadU32(const void* p) {
  // 00541a78..00541a8f assembles four bytes, including unaligned BMP fields.
  uint32_t value;
  memcpy(&value, p, sizeof(value));
  return value;
}

// 0x00541460 FUN_00541460 (CL_Color_MaxRgbChannel)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Color_MaxRgbChannel(uint32_t rgb) {
  const uint32_t r = (rgb >> 16) & 0xffU;
  const uint32_t g = (rgb >> 8) & 0xffU;
  const uint32_t b = rgb & 0xffU;
  if (g < r) {
    if (b < r) {
      return r;
    }
    if (b < g) {
      return g;
    }
  } else {
    if (b < g) {
      return g;
    }
    if (b < r) {
      return r;
    }
  }
  return b;
}

// 0x00549320 FUN_00549320 (CL_D3D_IsVertexShaderVerGt10)
// @verified: emu_ab
// @vita: yes
extern "C" bool CL_CDECL CL_D3D_IsVertexShaderVerGt10(const void* caps) {
  uint32_t ver = 0U;
  std::memcpy(&ver, static_cast<const uint8_t*>(caps) + 0xc4U, 4U);
  return 0xfffe0100U < ver;
}

// 0x00556190 FUN_00556190 (CL_Audio_GetWorkPtr_00556190)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Audio_GetWorkPtr_00556190(void) {
  return CL_GLOBAL_VAR(uint32_t, g_Unk01c7339c, 0x01c7339c);
}

// 0x005567b0 FUN_005567b0 (CL_Audio_GetStateAddr_005567b0)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t* CL_CDECL CL_Audio_GetStateAddr_005567b0(void) {
  return reinterpret_cast<uint32_t*>(CL_GLOBAL_PTR(char, g_SoundBaseDir_01c733ac, 0x01c733ac));
}

// 0x00543040 FUN_00543040 (CL_D3DScene_PopViewMat)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3DScene_PopViewMat(void) {
  int32_t& depth = CL_GLOBAL_VAR(int32_t, g_SceneMatStackDepth, 0x01b4eeb8);
  depth -= 1;
  const uint8_t* stack = CL_GLOBAL_PTR(uint8_t, g_SceneMatStack, 0x01b4e614);
  CL_Scene_SetViewMat(reinterpret_cast<const float*>(stack + static_cast<size_t>(depth) * 0x40U));
}

// 0x00543000 FUN_00543000 (CL_D3DScene_PushViewMat)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3DScene_PushViewMat(const float* new_mat) {
  int32_t& depth = CL_GLOBAL_VAR(int32_t, g_SceneMatStackDepth, 0x01b4eeb8);
  uint8_t* stack = CL_GLOBAL_PTR(uint8_t, g_SceneMatStack, 0x01b4e614);
  CL_Mat4_Copy(stack + static_cast<size_t>(depth) * 0x40U,
               CL_GLOBAL_PTR(float, g_ViewMat, 0x01b4e294));
  depth += 1;
  CL_Scene_SetViewMat(new_mat);
}

// 0x00543250 FUN_00543250 (CL_D3DScene_ReleaseAllObjects)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3DScene_ReleaseAllObjects(void) {
  uint32_t cur_h = CL_GLOBAL_VAR(uint32_t, g_SceneModelRoot, 0x01b4e610);
  while (cur_h != 0U) {
    uint32_t* node = cl_ptr32_decode<uint32_t>(cur_h);
    uint32_t next_h = node[0];
    CL_StageModel_ReleaseAllBuffers(node);
    cur_h = next_h;
  }
}

// 0x00551c10 FUN_00551c10 (CL_CpcModel_UploadAllMeshes)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_CpcModel_UploadAllMeshes(void* stage_model) {
  uint32_t cur_h = 0U;
  std::memcpy(&cur_h, static_cast<const uint8_t*>(stage_model) + 0x20U, 4U);
  while (cur_h != 0U) {
    uint32_t* node = cl_ptr32_decode<uint32_t>(cur_h);
    uint32_t next_h = node[0];
    CL_Cpc_UploadAllMeshBuffers(node);
    cur_h = next_h;
  }
  return 1U;
}

// 0x00542e40 FUN_00542e40 (CL_TexMgr_ReleaseAllTextures)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_TexMgr_ReleaseAllTextures(void) {
  uintptr_t cur = CL_GLOBAL_VAR(uintptr_t, g_TexCacheHead, 0x01b4e06c);
  while (cur != 0U) {
    const uint8_t* node = reinterpret_cast<const uint8_t*>(cur);
    uintptr_t next = 0U;
    uintptr_t tex = 0U;
    std::memcpy(&next, node + 4U, sizeof(uint32_t));
    std::memcpy(&tex, node + 8U, sizeof(uint32_t));
    if (tex != 0U) {
      CL_TexData_Release(cl_ptr32_decode<void>(static_cast<uint32_t>(tex)));
    }
    cur = next ? reinterpret_cast<uintptr_t>(cl_ptr32_decode<void>(static_cast<uint32_t>(next))) : 0U;
  }
}

// 0x00542d20 FUN_00542d20 (CL_TexMgr_UploadAllTextures)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_TexMgr_UploadAllTextures(void) {
  uintptr_t cur = CL_GLOBAL_VAR(uintptr_t, g_TexCacheHead, 0x01b4e06c);
  while (cur != 0U) {
    const uint8_t* node = reinterpret_cast<const uint8_t*>(cur);
    uintptr_t next = 0U;
    uintptr_t tex = 0U;
    std::memcpy(&next, node + 4U, sizeof(uint32_t));
    std::memcpy(&tex, node + 8U, sizeof(uint32_t));
    if (tex != 0U) {
      CL_TexData_Upload(cl_ptr32_decode<void>(static_cast<uint32_t>(tex)));
    }
    cur = next ? reinterpret_cast<uintptr_t>(cl_ptr32_decode<void>(static_cast<uint32_t>(next))) : 0U;
  }
  return 1U;
}

// 0x005550c0 FUN_005550c0 (CL_Mat4_AddPosW1)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Mat4_AddPosW1(float* dst_mat, const float* src_mat, const float* delta) {
  CL_Vec4_Add(dst_mat + 12, src_mat + 12, delta);
  dst_mat[15] = 1.0f;
}

// 0x00542880 FUN_00542880 (CL_TexMgr_SetBaseDir)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_TexMgr_SetBaseDir(const char* path) {
  char* dst = CL_GLOBAL_PTR(char, g_TexBaseDir, 0x01b4e078);
  const size_t len = std::strlen(path) + 1U;
  std::memcpy(dst, path, len);
}

// ============================================================================
// Batch 2 (13 funcs: Euler matrix builders, scene proj stack, palette/caps)
// ============================================================================

// 0x00541aa0 FUN_00541aa0 (CL_Tex_ReadPaletteRgb)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Tex_ReadPaletteRgb(const void* tex_info, uint8_t* out_rgb, uint8_t idx) {
  uint32_t pal_h = 0U;
  std::memcpy(&pal_h, static_cast<const uint8_t*>(tex_info) + 0x10U, 4U);
  const uint8_t* pal = cl_ptr32_decode<const uint8_t>(pal_h);
  const size_t off = static_cast<size_t>(idx) * 4U;
  out_rgb[0] = pal[off];
  out_rgb[1] = pal[off + 1U];
  out_rgb[2] = pal[off + 2U];
}

// 0x005414a0 FUN_005414a0 (CL_Color_MaxRgb444Channel)
// @verified: emu_ab
// @vita: yes
extern "C" uint16_t CL_CDECL CL_Color_MaxRgb444Channel(uint16_t rgb444) {
  const uint16_t r = static_cast<uint16_t>((rgb444 >> 8) & 0xfU);
  uint16_t g = static_cast<uint16_t>((rgb444 >> 4) & 0xfU);
  const uint16_t b = static_cast<uint16_t>(rgb444 & 0xfU);
  if (g < r) {
    if (b < r) {
      return r;
    }
    if (g <= b) {
      return b;
    }
  } else if (g <= b) {
    g = r;
    if (r <= b) {
      g = b;
    }
  }
  return g;
}

// 0x005430a0 FUN_005430a0 (CL_D3DScene_PopProjection)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3DScene_PopProjection(void) {
  int32_t& depth = CL_GLOBAL_VAR(int32_t, g_SceneProjStackDepth, 0x01b4eebc);
  depth -= 1;
  const float* stack = CL_GLOBAL_PTR(float, g_SceneProjStack, 0x01b4e2d4);
  const float* e = stack + static_cast<size_t>(depth) * 4U;
  CL_Scene_SetProjection(e[0], e[1], e[2], e[3]);
}

// 0x00543060 FUN_00543060 (CL_D3DScene_PushProjection)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3DScene_PushProjection(float w, float h, float zn, float zf) {
  int32_t& depth = CL_GLOBAL_VAR(int32_t, g_SceneProjStackDepth, 0x01b4eebc);
  float* stack = CL_GLOBAL_PTR(float, g_SceneProjStack, 0x01b4e2d4);
  CL_Vec4_Copy(stack + static_cast<size_t>(depth) * 4U,
               CL_GLOBAL_PTR(float, g_SceneProjCur, 0x00607dd0));
  depth += 1;
  CL_Scene_SetProjection(w, h, zn, zf);
}

// 0x005411a0 FUN_005411a0 (CL_D3D_ResetCapsDefaults)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3D_ResetCapsDefaults(void) {
  CL_GLOBAL_VAR(uint32_t, g_D3DCapsFlag00b4dc00, 0x00b4dc00) = 0U;
  CL_GLOBAL_VAR(uint32_t, g_D3DCapsFlag00b4dc04, 0x00b4dc04) = 0U;
  CL_GLOBAL_VAR(int32_t, g_DebugDrawBbox, 0x00b4dd2c) = 0;
  CL_GLOBAL_VAR(uint32_t, g_D3DShaderCapMode, 0x00b4dd18) = 3U;
  CL_GLOBAL_VAR(uint32_t, g_D3DMaxTexStages, 0x00b4dd10) = 8U;
  CL_GLOBAL_VAR(uint32_t, g_D3DVertexBlendEnable, 0x00b4dd1c) = 1U;
  CL_GLOBAL_VAR(uint32_t, g_D3DTexPixelMode, 0x00b4dd20) = 2U;
  CL_GLOBAL_VAR(uint32_t, g_D3DCapsFlag00b4dd24, 0x00b4dd24) = 1U;
  CL_GLOBAL_VAR(uint32_t, g_D3DSpecularCap, 0x00b4dd28) = 0U;
}

// 0x00554e50 FUN_00554e50 (CL_Cam_CalcProjectedSpan)
// @verified: emu_ab
// @vita: yes
extern "C" float CL_CDECL CL_Cam_CalcProjectedSpan(
    const float* p0, float radius, const float* p1, float scale) {
  float diff[4];
  CL_Vec4_Sub(diff, p0, p1);
  const double d2 = static_cast<double>(CL_Vec3_DotRaw(diff, diff));
  const double d = std::sqrt(d2);
  const double s = static_cast<double>(radius) / d;
  return static_cast<float>(
      (std::sqrt(1.0 - s * s) * d * static_cast<double>(scale)) /
      (static_cast<double>(radius) + static_cast<double>(radius)));
}

// 0x00556830 FUN_00556830 (CL_Audio_InitWorkStruct_00556830)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Audio_InitWorkStruct_00556830(void* self) {
  uint32_t* p = static_cast<uint32_t*>(self);
  p[0] = 0U;
  p[1] = 0U;
  p[2] = 0U;
  p[3] = 0U;
  p[4] = 0U;
  p[5] = 0U;
  p[6] = 0U;
  p[7] = 0U;
  p[9] = 0U;
  p[10] = 0U;
  p[0xb] = 0U;
  p[0xc] = 0U;
  p[0xd] = 0U;
  p[0xe] = 0U;
  p[0x1a] = 0U;
  p[0x1b] = 0U;
  p[0x1c] = 0U;
  reinterpret_cast<uint8_t*>(p)[0x1d * 4] = 0U;
  for (int32_t i = 0; i < 6; ++i) {
    p[0xf + i] = 0U;
  }
  p[0x15] = 0U;
  p[0x16] = 0U;
  p[0x17] = 0U;
  p[0x18] = 0U;
  uint16_t z16 = 0U;
  std::memcpy(&p[0x19], &z16, 2U);
}

// 0x00554610 FUN_00554610 (CL_Mat4_FromEulerXYZ)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Mat4_FromEulerXYZ(float* out_mat, const float* euler) {
  float m0[16];
  float m1[16];
  CL_Mat4_Identity(m0);
  CL_Mat4_MulRotX(m1, m0, euler[0]);
  CL_Mat4_MulRotY(m0, m1, euler[1]);
  CL_Mat4_MulRotZ(out_mat, m0, euler[2]);
}

// 0x00554670 FUN_00554670 (CL_Mat4_FromEulerXZY)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Mat4_FromEulerXZY(float* out_mat, const float* euler) {
  float m0[16];
  float m1[16];
  CL_Mat4_Identity(m0);
  CL_Mat4_MulRotX(m1, m0, euler[0]);
  CL_Mat4_MulRotZ(m0, m1, euler[2]);
  CL_Mat4_MulRotY(out_mat, m0, euler[1]);
}

// 0x005546d0 FUN_005546d0 (CL_Mat4_FromEulerYZX)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Mat4_FromEulerYZX(float* out_mat, const float* euler) {
  float m0[16];
  float m1[16];
  CL_Mat4_Identity(m0);
  CL_Mat4_MulRotY(m1, m0, euler[1]);
  CL_Mat4_MulRotZ(m0, m1, euler[2]);
  CL_Mat4_MulRotX(out_mat, m0, euler[0]);
}

// 0x00554730 FUN_00554730 (CL_Mat4_FromEulerYXZ_00554730)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Mat4_FromEulerYXZ_00554730(float* out_mat, const float* euler) {
  float m0[16];
  float m1[16];
  CL_Mat4_Identity(m0);
  CL_Mat4_MulRotY(m1, m0, euler[1]);
  CL_Mat4_MulRotX(m0, m1, euler[0]);
  CL_Mat4_MulRotZ(out_mat, m0, euler[2]);
}

// 0x00554790 FUN_00554790 (CL_Mat4_FromEulerZXY)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Mat4_FromEulerZXY(float* out_mat, const float* euler) {
  float m0[16];
  float m1[16];
  CL_Mat4_Identity(m0);
  CL_Mat4_MulRotZ(m1, m0, euler[2]);
  CL_Mat4_MulRotX(m0, m1, euler[0]);
  CL_Mat4_MulRotY(out_mat, m0, euler[1]);
}

// 0x005547f0 FUN_005547f0 (CL_Mat4_FromEulerZYX)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Mat4_FromEulerZYX(float* out_mat, const float* euler) {
  float m0[16];
  float m1[16];
  CL_Mat4_Identity(m0);
  CL_Mat4_MulRotZ(m1, m0, euler[2]);
  CL_Mat4_MulRotY(m0, m1, euler[1]);
  CL_Mat4_MulRotX(out_mat, m0, euler[0]);
}

// ============================================================================
// Batch 3 (5 funcs: Euler dispatch/extract, LookAt rigid inv, scene upload)
// ============================================================================

// 0x00541390 FUN_00541390 (CL_TexMgr_SetBaseDirThunk)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_TexMgr_SetBaseDirThunk(const char* path) {
  CL_TexMgr_SetBaseDir(path);
}

// 0x00543220 FUN_00543220 (CL_D3DScene_LoadAndUploadAllObjects)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_D3DScene_LoadAndUploadAllObjects(void) {
  uint32_t cur_h = CL_GLOBAL_VAR(uint32_t, g_SceneModelRoot, 0x01b4e610);
  while (cur_h != 0U) {
    uint32_t* node = cl_ptr32_decode<uint32_t>(cur_h);
    uint32_t next_h = node[0];
    CL_SceneModel_LoadTextures(node);
    CL_CpcModel_UploadAllMeshes(node);
    cur_h = next_h;
  }
  return 1U;
}

// 0x005444d0 FUN_005444d0 (CL_Mat4_FromEulerOrder)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Mat4_FromEulerOrder(float* out_mat, const float* euler, uint32_t order) {
  switch (order) {
    case 0U:
      CL_Mat4_FromEulerXYZ(out_mat, euler);
      return;
    case 1U:
      CL_Mat4_FromEulerXZY(out_mat, euler);
      return;
    case 2U:
      CL_Mat4_FromEulerYZX(out_mat, euler);
      return;
    case 3U:
      CL_Mat4_FromEulerYXZ_00554730(out_mat, euler);
      return;
    case 4U:
      CL_Mat4_FromEulerZXY(out_mat, euler);
      return;
    case 5U:
      CL_Mat4_FromEulerZYX(out_mat, euler);
      return;
    default:
      return;
  }
}

// 0x00555030 FUN_00555030 (CL_Mat4_BuildLookAtRigidInv)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Mat4_BuildLookAtRigidInv(
    float* out_mat, const float* eye, const float* z_dir, const float* up_dir) {
  float right[4];
  float m[16];
  CL_Mat4_Identity(m);
  CL_Vec3_CrossVec4(right, up_dir, z_dir);
  CL_Vec3_NormalizeVec4(m + 0, right);
  CL_Vec3_NormalizeVec4(m + 8, z_dir);
  CL_Vec3_CrossVec4(m + 4, m + 8, m + 0);
  CL_Mat4_AddPosW1(m, m, eye);
  CL_Mat4_InvRigid(out_mat, m);
}

// 0x00554850 FUN_00554850 (CL_Mat4_ExtractEulerXYZ)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Mat4_ExtractEulerXYZ(float* out_euler, const float* mat) {
  float m[16];
  float v[3];
  float t[3];
  CL_Mat4_Copy(m, mat);
  v[0] = 1.0f;
  v[1] = 0.0f;
  v[2] = 0.0f;
  CL_Vec3_TransformPoint4x3(t, m, v);
  out_euler[2] = std::atan2f(t[1], t[0]);
  out_euler[1] = -std::atan2f(t[2], std::sqrtf(t[0] * t[0] + t[1] * t[1]));
  v[0] = 0.0f;
  v[1] = 0.0f;
  v[2] = 1.0f;
  CL_Vec3_TransformPoint4x3(t, m, v);
  v[0] = 0.0f;
  v[1] = -out_euler[1];
  v[2] = -out_euler[2];
  CL_Mat4_FromEulerOrder(m, v, 5U);
  CL_Vec3_TransformPoint4x3(v, m, t);
  out_euler[0] = -std::atan2f(v[1], v[2]);
}

// ============================================================================
// Batch 4 (5 funcs: Euler extractors 0x00554950..0x00554d50)
// ============================================================================

// 0x00554950 FUN_00554950 (CL_Mat4_ExtractEulerXZY)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Mat4_ExtractEulerXZY(float* out_euler, const float* mat) {
  float m[16];
  float v[3];
  float t[3];
  CL_Mat4_Copy(m, mat);
  v[0] = 1.0f;
  v[1] = 0.0f;
  v[2] = 0.0f;
  CL_Vec3_TransformPoint4x3(t, m, v);
  out_euler[1] = -std::atan2f(t[2], t[0]);
  out_euler[2] = std::atan2f(t[1], std::sqrtf(t[0] * t[0] + t[2] * t[2]));
  v[0] = 0.0f;
  v[1] = 0.0f;
  v[2] = 1.0f;
  CL_Vec3_TransformPoint4x3(t, m, v);
  v[0] = 0.0f;
  v[1] = -out_euler[1];
  v[2] = -out_euler[2];
  CL_Mat4_FromEulerOrder(m, v, 2U);
  CL_Vec3_TransformPoint4x3(v, m, t);
  out_euler[0] = -std::atan2f(v[1], v[2]);
}

// 0x00554a50 FUN_00554a50 (CL_Mat4_ExtractEulerYZX)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Mat4_ExtractEulerYZX(float* out_euler, const float* mat) {
  float m[16];
  float v[3];
  float t[3];
  CL_Mat4_Copy(m, mat);
  v[0] = 0.0f;
  v[1] = 1.0f;
  v[2] = 0.0f;
  CL_Vec3_TransformPoint4x3(t, m, v);
  out_euler[0] = std::atan2f(t[2], t[1]);
  out_euler[2] = -std::atan2f(t[0], std::sqrtf(t[1] * t[1] + t[2] * t[2]));
  v[0] = 1.0f;
  v[1] = 0.0f;
  v[2] = 0.0f;
  CL_Vec3_TransformPoint4x3(t, m, v);
  v[0] = -out_euler[0];
  v[1] = 0.0f;
  v[2] = -out_euler[2];
  CL_Mat4_FromEulerOrder(m, v, 1U);
  CL_Vec3_TransformPoint4x3(v, m, t);
  out_euler[1] = -std::atan2f(v[2], v[0]);
}

// 0x00554b50 FUN_00554b50 (CL_Mat4_ExtractEulerYXZ)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Mat4_ExtractEulerYXZ(float* out_euler, const float* mat) {
  float m[16];
  float v[3];
  float t[3];
  CL_Mat4_Copy(m, mat);
  v[0] = 0.0f;
  v[1] = 1.0f;
  v[2] = 0.0f;
  CL_Vec3_TransformPoint4x3(t, m, v);
  out_euler[2] = -std::atan2f(t[0], t[1]);
  out_euler[0] = std::atan2f(t[2], std::sqrtf(t[1] * t[1] + t[0] * t[0]));
  v[0] = 1.0f;
  v[1] = 0.0f;
  v[2] = 0.0f;
  CL_Vec3_TransformPoint4x3(t, m, v);
  v[0] = -out_euler[0];
  v[1] = 0.0f;
  v[2] = -out_euler[2];
  CL_Mat4_FromEulerOrder(m, v, 4U);
  CL_Vec3_TransformPoint4x3(v, m, t);
  out_euler[1] = -std::atan2f(v[2], v[0]);
}

// 0x00554c50 FUN_00554c50 (CL_Mat4_ExtractEulerZXY)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Mat4_ExtractEulerZXY(float* out_euler, const float* mat) {
  float m[16];
  float v[3];
  float t[3];
  CL_Mat4_Copy(m, mat);
  v[0] = 0.0f;
  v[1] = 0.0f;
  v[2] = 1.0f;
  CL_Vec3_TransformPoint4x3(t, m, v);
  out_euler[1] = std::atan2f(t[0], t[2]);
  out_euler[0] = -std::atan2f(t[1], std::sqrtf(t[2] * t[2] + t[0] * t[0]));
  v[0] = 0.0f;
  v[1] = 1.0f;
  v[2] = 0.0f;
  CL_Vec3_TransformPoint4x3(t, m, v);
  v[0] = -out_euler[0];
  v[1] = -out_euler[1];
  v[2] = 0.0f;
  CL_Mat4_FromEulerOrder(m, v, 3U);
  CL_Vec3_TransformPoint4x3(v, m, t);
  out_euler[2] = -std::atan2f(v[0], v[1]);
}

// 0x00554d50 FUN_00554d50 (CL_Mat4_ExtractEulerZYX)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Mat4_ExtractEulerZYX(float* out_euler, const float* mat) {
  float m[16];
  float v[3];
  float t[3];
  CL_Mat4_Copy(m, mat);
  v[0] = 0.0f;
  v[1] = 0.0f;
  v[2] = 1.0f;
  CL_Vec3_TransformPoint4x3(t, m, v);
  out_euler[0] = -std::atan2f(t[1], t[2]);
  out_euler[1] = std::atan2f(t[0], std::sqrtf(t[2] * t[2] + t[1] * t[1]));
  v[0] = 0.0f;
  v[1] = 1.0f;
  v[2] = 0.0f;
  CL_Vec3_TransformPoint4x3(t, m, v);
  v[0] = -out_euler[0];
  v[1] = -out_euler[1];
  v[2] = 0.0f;
  CL_Mat4_FromEulerOrder(m, v, 0U);
  CL_Vec3_TransformPoint4x3(v, m, t);
  out_euler[2] = -std::atan2f(v[0], v[1]);
}

// ============================================================================
// Batch 5 (13 funcs: D3D caps check, scene reset, sound/stream object leaves)
// ============================================================================

// 0x00540450 FUN_00540450 (CL_D3D_ValidateCapsForFlags)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_D3D_ValidateCapsForFlags(const void* caps, uint8_t flags) {
  if (!CL_D3D_IsVertexShaderVerGt10(caps)) { // 0x54045d: test %eax,%eax; jne 0x54047d
    if ((flags & 0x10U) != 0U) {
      return 0x80004005U;
    }
    if ((flags & 0x40U) != 0U) {
      return 0x80004005U;
    }
  }
  return 0U;
}

// 0x005431f0 FUN_005431f0 (CL_D3DScene_ResetAllRoots)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3DScene_ResetAllRoots(void) {
  CL_GLOBAL_VAR(uint32_t, g_SceneModelRoot, 0x01b4e610) = 0U;
  CL_GLOBAL_VAR(uint32_t, g_SceneNodeRoot, 0x01b4ee18) = 0U;
  CL_GLOBAL_VAR(uint32_t, g_SceneLightRoot, 0x01b4e4e4) = 0U;
  CL_GLOBAL_VAR(uint32_t, g_SceneCamRoot, 0x01b4e57c) = 0U;
  const float w_f = 512.0f;
  uint32_t w_bits = 0U;
  std::memcpy(&w_bits, &w_f, 4U);
  CL_Scene_SetViewport(w_bits, 0.47f);
}

// 0x00559000 FUN_00559000 (CL_SoundObj_GetField00_00559000)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_SoundObj_GetField00_00559000(const void* self) {
  uint32_t v = 0U;
  std::memcpy(&v, self, 4U);
  return v;
}

// 0x0055ab60 FUN_0055ab60 (CL_SoundObj_GetField00_0055ab60)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_SoundObj_GetField00_0055ab60(const void* self) {
  uint32_t v = 0U;
  std::memcpy(&v, self, 4U);
  return v;
}

// 0x00559010 FUN_00559010 (CL_SoundObj_GetFlag64_00559010)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t CL_CDECL CL_SoundObj_GetFlag64_00559010(const void* self) {
  return static_cast<const uint8_t*>(self)[0x64];
}

// 0x00559960 FUN_00559960 (CL_SoundObj_GetField08_00559960)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_SoundObj_GetField08_00559960(const void* self) {
  uint32_t v = 0U;
  std::memcpy(&v, static_cast<const uint8_t*>(self) + 8U, 4U);
  return v;
}

// 0x0055abb0 FUN_0055abb0 (CL_SoundObj_GetField08_0055abb0)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_SoundObj_GetField08_0055abb0(const void* self) {
  uint32_t v = 0U;
  std::memcpy(&v, static_cast<const uint8_t*>(self) + 8U, 4U);
  return v;
}

// 0x0055abc0 FUN_0055abc0 (CL_SoundObj_GetField0C_0055abc0)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_SoundObj_GetField0C_0055abc0(const void* self) {
  uint32_t v = 0U;
  std::memcpy(&v, static_cast<const uint8_t*>(self) + 0x0cU, 4U);
  return v;
}

// 0x005580c0 FUN_005580c0 (CL_SoundObj_CopyU32IfNonNull_005580c0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_SoundObj_CopyU32IfNonNull_005580c0(uint32_t* dst, const uint32_t* src) {
  if (dst != nullptr) { // 0x5580c4: test %eax,%eax; je 0x5580d0
    *dst = *src;
  }
}

// 0x0055a9d0 FUN_0055a9d0 (CL_SoundObj_ResetHeader_0055a9d0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_SoundObj_ResetHeader_0055a9d0(void* self) {
  uint32_t* p = static_cast<uint32_t*>(self);
  p[0] = 0U;
  reinterpret_cast<uint8_t*>(p)[4] = 0U;
  p[2] = 0U;
  p[3] = 0U;
  p[4] = 0U;
}

// 0x0055ab70 FUN_0055ab70 (CL_SoundObj_SetField00IfUnlocked_0055ab70)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_SoundObj_SetField00IfUnlocked_0055ab70(void* self, uint32_t val) {
  uint8_t* p = static_cast<uint8_t*>(self);
  if (p[4] == 0U) {
    std::memcpy(p, &val, 4U);
    return 1U;
  }
  return 0U;
}

// 0x00559af0 FUN_00559af0 (CL_SoundObj_SetIndex3C_00559af0)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_SoundObj_SetIndex3C_00559af0(void* self, int32_t idx) {
  uint8_t* p = static_cast<uint8_t*>(self);
  int32_t limit = 0;
  std::memcpy(&limit, p + 0x40U, 4U);
  if (idx < 0 || limit <= idx) {
    return 0U;
  }
  std::memcpy(p + 0x3cU, &idx, 4U);
  return 1U;
}

// 0x00559b10 FUN_00559b10 (CL_SoundObj_SetIndex44_00559b10)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_SoundObj_SetIndex44_00559b10(void* self, int32_t idx) {
  uint8_t* p = static_cast<uint8_t*>(self);
  int32_t limit = 0;
  std::memcpy(&limit, p + 0x48U, 4U);
  if (idx < 0 || limit < idx) {
    return 0U;
  }
  std::memcpy(p + 0x44U, &idx, 4U);
  return 1U;
}

// ============================================================================
// Batch 6 (6 funcs: sound/stream object array fill, zero, slot lookups)
// ============================================================================

// 0x00558090 FUN_00558090 (CL_SoundObj_FillU32IfNonNull_00558090)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_SoundObj_FillU32IfNonNull_00558090(
    uint32_t* dst, int32_t count, const uint32_t* src) {
  if (count != 0) {
    do {
      if (dst != nullptr) { // 0x5580a3: test %eax,%eax; je 0x5580ab
        *dst = *src;
      }
      dst += 1;
      count -= 1;
    } while (count != 0);
  }
}

// 0x00558220 FUN_00558220 (CL_SoundObj_ZeroSlots_00558220)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_SoundObj_ZeroSlots_00558220(void* self) {
  uint32_t* p = static_cast<uint32_t*>(self);
  p[1] = 0U;
  p[2] = 0U;
  p[3] = 0U;
  p[4] = 0U;
  p[5] = 0U;
  for (int32_t i = 0; i < 0x10; ++i) {
    p[6 + i] = 0U;
  }
  return 1U;
}

// 0x005598e0 FUN_005598e0 (CL_SoundObj_LookupSlot30_005598e0)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_SoundObj_LookupSlot30_005598e0(const void* self, uint32_t handle) {
  const uint8_t* p = static_cast<const uint8_t*>(self);
  const int32_t idx = static_cast<int32_t>(handle & 0x8fffffffU);
  int32_t count = 0;
  std::memcpy(&count, p + 0x40U, 4U);
  if (idx < count && idx >= 0) {
    uint32_t flags_h = 0U;
    std::memcpy(&flags_h, p + 0x34U, 4U);
    const uint8_t* flags = cl_ptr32_decode<const uint8_t>(flags_h);
    if (flags[idx] != 0U) {
      uint32_t tbl_h = 0U;
      std::memcpy(&tbl_h, p + 0x30U, 4U);
      const uint32_t* tbl = cl_ptr32_decode<const uint32_t>(tbl_h);
      return tbl[idx];
    }
  }
  return 0U;
}

// 0x00559910 FUN_00559910 (CL_SoundObj_LookupSlot4C_00559910)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_SoundObj_LookupSlot4C_00559910(const void* self, uint32_t handle) {
  const uint8_t* p = static_cast<const uint8_t*>(self);
  if ((handle & 0x40000000U) == 0U) {
    return 0U;
  }
  const int32_t idx = static_cast<int32_t>(handle & 0x8fffffffU);
  int32_t count = 0;
  std::memcpy(&count, p + 0x54U, 4U);
  if (count <= idx || idx < 0) {
    return 0U;
  }
  uint32_t flags_h = 0U;
  std::memcpy(&flags_h, p + 0x50U, 4U);
  const uint8_t* flags = cl_ptr32_decode<const uint8_t>(flags_h);
  if (flags[idx] == 0U) {
    return 0U;
  }
  uint32_t tbl_h = 0U;
  std::memcpy(&tbl_h, p + 0x4cU, 4U);
  const uint32_t* tbl = cl_ptr32_decode<const uint32_t>(tbl_h);
  return tbl[idx];
}

#if !defined(CL_VITA)  // excluded third-party lib (D3DX/zlib/png/CRT/DirectShow)
// 0x0055c140 FUN_0055c140 (CL_StreamObj_GetBuf10_0055c140)
// @verified: emu_ab
// @vita: no
extern "C" void* CL_CDECL CL_StreamObj_GetBuf10_0055c140(void* self) {
  return static_cast<uint8_t*>(self) + 0x10U;
}

// 0x0055c2c0 FUN_0055c2c0 (CL_StreamObj_GetField0C_0055c2c0)
// @verified: emu_ab
// @vita: no
extern "C" uint32_t CL_CDECL CL_StreamObj_GetField0C_0055c2c0(const void* self) {
  uint32_t v = 0U;
  std::memcpy(&v, static_cast<const uint8_t*>(self) + 0x0cU, 4U);
  return v;
}
#endif  // !defined(CL_VITA)

// ============================================================================
// Batch 7 (0x00555360..0x0055c740): Shadow projection matrix, sound/stream
// slot/buffer helpers, and dword range copy (13 pure leaf functions)
// ============================================================================

// 0x00555360 FUN_00555360 (CL_Mat4_BuildShadowProj_00555360)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Mat4_BuildShadowProj_00555360(
    float* out, const float* light_pos, float plane_a, float plane_b, float plane_c,
    int32_t is_point_light) {
  const float f1 = light_pos[0];
  if (is_point_light == 0) {
    const float f2 = light_pos[1];
    const float f3 = light_pos[2];
    out[3] = 0.0f;
    out[7] = 0.0f;
    out[11] = 0.0f;
    const float f4 = f3 * plane_c + f2 * plane_b + f1 * plane_a;
    const float f5 = -1.0f / f4;
    out[0] = (f1 * plane_a - f4) * f5;
    out[4] = f1 * plane_b * f5;
    out[8] = f1 * plane_c * f5;
    out[12] = -f1 * f5;
    out[1] = f2 * plane_a * f5;
    out[5] = (f2 * plane_b - f4) * f5;
    out[9] = f2 * plane_c * f5;
    out[13] = -f2 * f5;
    out[2] = f3 * plane_a * f5;
    out[6] = f3 * plane_b * f5;
    out[10] = (f3 * plane_c - f4) * f5;
    out[14] = -f3 * f5;
    out[15] = -f4 * f5;
    return;
  }
  const float f2 = light_pos[1];
  const float f3 = light_pos[2];
  out[3] = plane_a;
  out[7] = plane_b;
  out[11] = plane_c;
  const float f4 = 1.0f - (f3 * plane_c + f2 * plane_b + f1 * plane_a);
  out[0] = f1 * plane_a + f4;
  out[4] = f1 * plane_b;
  out[8] = f1 * plane_c;
  out[12] = -f1;
  out[1] = f2 * plane_a;
  out[5] = f2 * plane_b + f4;
  out[9] = f2 * plane_c;
  out[13] = -f2;
  out[2] = f3 * plane_a;
  out[6] = f3 * plane_b;
  out[10] = f3 * plane_c + f4;
  out[14] = -f3;
  out[15] = f4 - 1.0f;
}

// 0x0055a8a0 FUN_0055a8a0 (CL_SoundObj_ReleaseSlot38_0055a8a0)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t CL_CDECL CL_SoundObj_ReleaseSlot38_0055a8a0(void* self, uint32_t val) {
  uint8_t* p = static_cast<uint8_t*>(self);
  if (val != 0U) {
    uint32_t count = 0U;
    std::memcpy(&count, p + 0x40U, 4U);
    if (count != 0U) {
      uint32_t flags_h = 0U;
      uint32_t tbl_h = 0U;
      std::memcpy(&flags_h, p + 0x3cU, 4U);
      std::memcpy(&tbl_h, p + 0x38U, 4U);
      uint8_t* flags = cl_ptr32_decode<uint8_t>(flags_h);
      uint32_t* tbl = cl_ptr32_decode<uint32_t>(tbl_h);
      for (uint32_t i = 0U; i != count; ++i) {
        if (flags[i] != 0U && tbl[i] == val) {
          flags[i] = 0U;
          tbl[i] = 0U;
          return 1U;
        }
      }
    }
  }
  return 0U;
}

// 0x0055ab20 FUN_0055ab20 (CL_MemStream_WriteBlocks_0055ab20)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_MemStream_WriteBlocks_0055ab20(
    void* self, const void* src, int32_t count, int32_t start_block) {
  uint8_t* p = static_cast<uint8_t*>(self);
  if (p[4] == 0U) {
    return 0;
  }
  uint32_t stride = 0U;
  std::memcpy(&stride, p + 0x10U, 4U);
  const uint32_t nbytes = stride * static_cast<uint32_t>(count);
  if (nbytes != 0U) {
    uint32_t buf_h = 0U;
    std::memcpy(&buf_h, p + 0x00U, 4U);
    uint8_t* dst = cl_ptr32_decode<uint8_t>(buf_h) + stride * static_cast<uint32_t>(start_block);
    std::memcpy(dst, src, nbytes);
  }
  return count;
}

#if !defined(CL_VITA)  // excluded third-party lib (D3DX/zlib/png/CRT/DirectShow)
// 0x0055b920 FUN_0055b920 (CL_NullNoOp_0055b920)
// @verified: emu_ab
// @vita: no
extern "C" void CL_CDECL CL_NullNoOp_0055b920(void) {}

// 0x0055b930 FUN_0055b930 (CL_DwordRange_Copy_0055b930)
// @verified: emu_ab
// @vita: no
extern "C" uint32_t* CL_CDECL CL_DwordRange_Copy_0055b930(
    const uint32_t* first, const uint32_t* last, uint32_t* dst) {
  if (first == last) {
    return dst;
  }
  do {
    if (dst != nullptr) { // 0x55b941: test %eax,%eax; je 0x55b949
      *dst = *first;
    }
    ++first;
    ++dst;
  } while (first != last);
  return dst;
}

// 0x0055bce0 FUN_0055bce0 (CL_StreamObj_SetField04_0055bce0)
// @verified: emu_ab
// @vita: no
extern "C" uint32_t CL_CDECL CL_StreamObj_SetField04_0055bce0(void* self, uint32_t val) {
  std::memcpy(static_cast<uint8_t*>(self) + 0x04U, &val, 4U);
  return 1U;
}

// 0x0055c160 FUN_0055c160 (CL_StreamObj_GetField11C_0055c160)
// @verified: emu_ab
// @vita: no
extern "C" uint32_t CL_CDECL CL_StreamObj_GetField11C_0055c160(const void* self) {
  uint32_t v = 0U;
  std::memcpy(&v, static_cast<const uint8_t*>(self) + 0x11cU, 4U);
  return v;
}

// 0x0055c170 FUN_0055c170 (CL_StreamObj_GetField114_0055c170)
// @verified: emu_ab
// @vita: no
extern "C" uint32_t CL_CDECL CL_StreamObj_GetField114_0055c170(const void* self) {
  uint32_t v = 0U;
  std::memcpy(&v, static_cast<const uint8_t*>(self) + 0x114U, 4U);
  return v;
}

// 0x0055c180 FUN_0055c180 (CL_StreamObj_GetField120_0055c180)
// @verified: emu_ab
// @vita: no
extern "C" uint32_t CL_CDECL CL_StreamObj_GetField120_0055c180(const void* self) {
  uint32_t v = 0U;
  std::memcpy(&v, static_cast<const uint8_t*>(self) + 0x120U, 4U);
  return v;
}

// 0x0055c2d0 FUN_0055c2d0 (CL_StreamObj_GetField124_0055c2d0)
// @verified: emu_ab
// @vita: no
extern "C" uint32_t CL_CDECL CL_StreamObj_GetField124_0055c2d0(const void* self) {
  uint32_t v = 0U;
  std::memcpy(&v, static_cast<const uint8_t*>(self) + 0x124U, 4U);
  return v;
}

// 0x0055c2e0 FUN_0055c2e0 (CL_StreamObj_SetField128_0055c2e0)
// @verified: emu_ab
// @vita: no
extern "C" uint32_t CL_CDECL CL_StreamObj_SetField128_0055c2e0(void* self, uint32_t val) {
  std::memcpy(static_cast<uint8_t*>(self) + 0x128U, &val, 4U);
  return 1U;
}

// 0x0055c2f0 FUN_0055c2f0 (CL_StreamObj_GetField128_0055c2f0)
// @verified: emu_ab
// @vita: no
extern "C" uint32_t CL_CDECL CL_StreamObj_GetField128_0055c2f0(const void* self) {
  uint32_t v = 0U;
  std::memcpy(&v, static_cast<const uint8_t*>(self) + 0x128U, 4U);
  return v;
}

// 0x0055c740 FUN_0055c740 (CL_StreamObj_SetField2C_0055c740)
// @verified: emu_ab
// @vita: no
extern "C" uint32_t CL_CDECL CL_StreamObj_SetField2C_0055c740(void* self, uint32_t val) {
  std::memcpy(static_cast<uint8_t*>(self) + 0x2cU, &val, 4U);
  return 1U;
}
#endif  // !defined(CL_VITA)

// ============================================================================
// Batch 8 (4 pure 3D math funcs: Euler dispatch + ShadowMap projection rig)
// ============================================================================

// 0x00544570 FUN_00544570 (CL_Mat4_ToEulerByOrder_00544570)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Mat4_ToEulerByOrder_00544570(
    float* out_euler, const float* mat_in, uint32_t order) {
  float m[16];
  CL_Mat4_Identity(m);
  CL_Vec4_Copy(m + 0, mat_in + 0);
  CL_Vec4_Copy(m + 4, mat_in + 4);
  CL_Vec4_Copy(m + 8, mat_in + 8);
  switch (order) {
    case 0U:
      CL_Mat4_ExtractEulerZYX(out_euler, m);
      return;
    case 1U:
      CL_Mat4_ExtractEulerYZX(out_euler, m);
      return;
    case 2U:
      CL_Mat4_ExtractEulerXZY(out_euler, m);
      return;
    case 3U:
      CL_Mat4_ExtractEulerZXY(out_euler, m);
      return;
    case 4U:
      CL_Mat4_ExtractEulerYXZ(out_euler, m);
      return;
    case 5U:
      CL_Mat4_ExtractEulerXYZ(out_euler, m);
      return;
    default:
      return;
  }
}

// 0x005550f0 FUN_005550f0 (CL_ShadowMap_BuildTexProj_005550f0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_ShadowMap_BuildTexProj_005550f0(
    void* rig_out, float half_w, float half_h, const float* eye_pos, const float* forward_dir,
    const float* right_dir, float span, int32_t is_point_light) {
  uint8_t* p = static_cast<uint8_t*>(rig_out);
  float* v0 = reinterpret_cast<float*>(p + 0x00U);
  float* v1 = reinterpret_cast<float*>(p + 0x10U);
  float* v2 = reinterpret_cast<float*>(p + 0x20U);
  float* v3 = reinterpret_cast<float*>(p + 0x30U);
  float* mat_out = reinterpret_cast<float*>(p + 0x40U);

  const float row3_w[4] = {0.0f, 0.0f, 0.0f, 1.0f};
  const float bias[4] = {0.5f, 0.5f, 1.0f, 0.0f};
  const float dist = (is_point_light == 0) ? 1.0f : span;

  CL_Vec4_Scale(v0, forward_dir, dist);
  CL_Vec4_Add(v0, v0, eye_pos);
  CL_Vec4_Scale(v2, forward_dir, -1.0f);
  const float d = CL_Vec3_DotRaw(v0, v2);
  CL_Vec4_Scale(v1, v2, 1.0f / d);
  CL_Vec4_Scale(v0, v0, -1.0f);
  CL_Vec4_Copy(v3, right_dir);

  const float* light_src = (is_point_light != 0) ? eye_pos : forward_dir;
  CL_Mat4_BuildShadowProj_00555360(
      mat_out, light_src, v1[0], v1[1], v1[2], (is_point_light != 0) ? 1 : 0);

  float m_trans[16];
  CL_Mat4_Identity(m_trans);
  CL_Mat4_AddPosW1(m_trans, m_trans, v0);

  float m_basis[16];
  CL_Vec3_CrossVec4(m_basis + 0, v2, v3);
  CL_Vec3_NormalizeVec4(m_basis + 0, m_basis + 0);
  CL_Vec4_Copy(m_basis + 4, v3);
  CL_Vec4_Copy(m_basis + 8, v2);
  CL_Vec4_Copy(m_basis + 12, row3_w);
  CL_Mat4_Transpose(m_basis, m_basis);

  CL_Mat4_MulRev(mat_out, m_trans, mat_out);
  CL_Mat4_MulRev(mat_out, m_basis, mat_out);

  float m_scale[16];
  CL_Mat4_Identity(m_scale);
  if (is_point_light == 0) {
    half_w = span;
  } else {
    span = half_h;
  }
  m_scale[0] = 1.0f / half_w;
  m_scale[5] = -1.0f / span;
  CL_Mat4_MulRev(mat_out, m_scale, mat_out);

  CL_Mat4_Identity(m_trans);
  CL_Mat4_AddPosW1(m_trans, m_trans, bias);
  CL_Mat4_MulRev(mat_out, m_trans, mat_out);
}

// 0x00554ea0 FUN_00554ea0 (CL_ShadowMap_BuildLightRig_00554ea0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_ShadowMap_BuildLightRig_00554ea0(
    const float* target_pos, const float* light_vec, float radius, void* rig_out,
    float half_w, float half_h, float* view_mat_out, float* span_out, int32_t is_point_light) {
  float eye[4];
  float fwd[4];
  float right[4];
  const float up[4] = {0.0f, 0.0f, 1.0f, 0.0f};
  float view_mat[16];

  if (is_point_light == 0) {
    CL_Vec4_Copy(fwd, light_vec);
    CL_Vec4_Scale(eye, fwd, -radius);
    CL_Vec4_Add(eye, target_pos, eye);
    eye[3] = 1.0f;
  } else {
    CL_Vec4_Copy(eye, light_vec);
    CL_Vec4_Sub(fwd, target_pos, eye);
    CL_Vec3_NormalizeVec4(fwd, fwd);
  }
  CL_Vec3_CrossVec4(right, fwd, up);
  CL_Vec3_NormalizeVec4(right, right);

  float span = 0.0f;
  if (is_point_light == 0) {
    span = radius + radius;
  } else {
    span = CL_Cam_CalcProjectedSpan(target_pos, radius, eye, half_w);
  }
  CL_Mat4_BuildLookAtRigidInv(view_mat, eye, fwd, right);
  CL_Mat4_Copy(view_mat_out, view_mat);
  CL_ShadowMap_BuildTexProj_005550f0(
      rig_out, half_w, half_h, eye, fwd, right, span, is_point_light);
  *span_out = span;
}

// 0x005487b0 FUN_005487b0 (CL_ShadowMap_ComputeMatrix_005487b0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_ShadowMap_ComputeMatrix_005487b0(
    float* tex_proj_out, float* view_mat_out, float* span_out, const float* target_pos,
    const float* light_vec, float radius, float half_w, float half_h, int32_t is_point_light) {
  uint8_t rig[0x80];
  CL_ShadowMap_BuildLightRig_00554ea0(
      target_pos, light_vec, radius, rig, half_w, half_h, view_mat_out, span_out, is_point_light);
  CL_Mat4_Copy(tex_proj_out, rig + 0x40U);
}

// ============================================================================
// Batch 9 (11 pure audio/vorbis/ring-buffer funcs: 0x0055cf50..0x00561e40)
// ============================================================================

#if !defined(CL_VITA)  // excluded third-party lib (D3DX/zlib/png/CRT/DirectShow)
// 0x0055f390 FUN_0055f390 (CL_WaveReader_IsEof_0055f390)
// @verified: emu_ab
// @vita: no
extern "C" uint8_t CL_CDECL CL_WaveReader_IsEof_0055f390(const void* self) {
  return (static_cast<const uint8_t*>(self)[0x5cU] == 0U) ? 1U : 0U;
}

// 0x0055f3a0 FUN_0055f3a0 (CL_WaveReader_GetFlag1D4_0055f3a0)
// @verified: emu_ab
// @vita: no
extern "C" uint8_t CL_CDECL CL_WaveReader_GetFlag1D4_0055f3a0(const void* self) {
  return static_cast<const uint8_t*>(self)[0x1d4U];
}

// 0x0055f3f0 FUN_0055f3f0 (CL_WaveReader_CopyFormat_0055f3f0)
// @verified: emu_ab
// @vita: no
extern "C" uint32_t CL_CDECL CL_WaveReader_CopyFormat_0055f3f0(const void* self, void* dst) {
  std::memcpy(dst, static_cast<const uint8_t*>(self) + 0x16fU, 18U);
  return 1U;
}

// 0x0055f450 FUN_0055f450 (CL_WaveReader_GetField198_0055f450)
// @verified: emu_ab
// @vita: no
extern "C" uint32_t CL_CDECL CL_WaveReader_GetField198_0055f450(const void* self) {
  uint32_t v = 0U;
  std::memcpy(&v, static_cast<const uint8_t*>(self) + 0x198U, 4U);
  return v;
}

// 0x0055f520 FUN_0055f520 (CL_WaveReader_GetField1DC_0055f520)
// @verified: emu_ab
// @vita: no
extern "C" uint32_t CL_CDECL CL_WaveReader_GetField1DC_0055f520(const void* self) {
  uint32_t v = 0U;
  std::memcpy(&v, static_cast<const uint8_t*>(self) + 0x1dcU, 4U);
  return v;
}

// 0x0055cf50 FUN_0055cf50 (CL_WaveStream_GetField1DC_0055cf50)
// @verified: emu_ab
// @vita: no
extern "C" uint32_t CL_CDECL CL_WaveStream_GetField1DC_0055cf50(const void* self) {
  return CL_WaveReader_GetField1DC_0055f520(static_cast<const uint8_t*>(self) + 4U);
}

// 0x005608c0 FUN_005608c0 (CL_Ov_PcmTotal_005608c0)
// @verified: emu_ab
// @vita: no
extern "C" int64_t CL_CDECL CL_Ov_PcmTotal_005608c0(const void* vf, int32_t link) {
  const uint8_t* p = static_cast<const uint8_t*>(vf);
  int32_t ready_state = 0;
  int32_t seekable = 0;
  std::memcpy(&ready_state, p + 0x58U, 4U);
  std::memcpy(&seekable, p + 0x04U, 4U);
  if (ready_state > 1 && seekable != 0) {
    int32_t links = 0;
    std::memcpy(&links, p + 0x34U, 4U);
    if (link < links) {
      if (link >= 0) {
        uint32_t pcmlengths_h = 0U;
        std::memcpy(&pcmlengths_h, p + 0x44U, 4U);
        const uint8_t* tbl = cl_ptr32_decode<const uint8_t>(pcmlengths_h);
        int64_t val = 0;
        std::memcpy(&val, tbl + 8U + static_cast<size_t>(link) * 0x10U, 8U);
        return val;
      }
      int64_t total = 0;
      for (int32_t i = 0; i < links; ++i) {
        total += CL_Ov_PcmTotal_005608c0(vf, i);
      }
      return total;
    }
  }
  return -131;
}

// 0x00560930 FUN_00560930 (CL_Ov_TimeTotal_00560930)
// @verified: emu_ab
// @vita: no
extern "C" double CL_CDECL CL_Ov_TimeTotal_00560930(const void* vf, int32_t link) {
  const uint8_t* p = static_cast<const uint8_t*>(vf);
  int32_t ready_state = 0;
  int32_t seekable = 0;
  std::memcpy(&ready_state, p + 0x58U, 4U);
  std::memcpy(&seekable, p + 0x04U, 4U);
  if (ready_state > 1 && seekable != 0) {
    int32_t links = 0;
    std::memcpy(&links, p + 0x34U, 4U);
    if (link < links) {
      if (link >= 0) {
        uint32_t pcmlengths_h = 0U;
        uint32_t vi_h = 0U;
        std::memcpy(&pcmlengths_h, p + 0x44U, 4U);
        std::memcpy(&vi_h, p + 0x48U, 4U);
        const uint8_t* pcm_tbl = cl_ptr32_decode<const uint8_t>(pcmlengths_h);
        const uint8_t* vi_tbl = cl_ptr32_decode<const uint8_t>(vi_h);
        int64_t pcm = 0;
        int32_t rate = 0;
        std::memcpy(&pcm, pcm_tbl + 8U + static_cast<size_t>(link) * 0x10U, 8U);
        std::memcpy(&rate, vi_tbl + 8U + static_cast<size_t>(link) * 0x20U, 4U);
        return static_cast<double>(pcm) / static_cast<double>(rate);
      }
      double total = 0.0;
      for (int32_t i = 0; i < links; ++i) {
        total += CL_Ov_TimeTotal_00560930(vf, i);
      }
      return total;
    }
  }
  return -131.0;
}

// 0x00561980 FUN_00561980 (CL_Ov_Info_00561980)
// @verified: emu_ab
// @vita: no
extern "C" uint32_t CL_CDECL CL_Ov_Info_00561980(const void* vf, int32_t link) {
  const uint8_t* p = static_cast<const uint8_t*>(vf);
  int32_t seekable = 0;
  uint32_t vi_h = 0U;
  std::memcpy(&seekable, p + 0x04U, 4U);
  std::memcpy(&vi_h, p + 0x48U, 4U);
  if (seekable != 0) {
    if (link >= 0) {
      int32_t links = 0;
      std::memcpy(&links, p + 0x34U, 4U);
      if (link < links) {
        return vi_h + static_cast<uint32_t>(link) * 0x20U;
      }
      return 0U;
    }
    int32_t ready_state = 0;
    std::memcpy(&ready_state, p + 0x58U, 4U);
    if (ready_state > 2) {
      uint32_t cur_link = 0U;
      std::memcpy(&cur_link, p + 0x60U, 4U);
      return vi_h + cur_link * 0x20U;
    }
  }
  return vi_h;
}

// 0x00561d60 FUN_00561d60 (CL_RingBuf_Reset_00561d60)
// @verified: emu_ab
// @vita: no
extern "C" void CL_CDECL CL_RingBuf_Reset_00561d60(void* self) {
  std::memset(self, 0, 16U);
}

// 0x00561e40 FUN_00561e40 (CL_RingBuf_Clear_00561e40)
// @verified: emu_ab
// @vita: no
extern "C" uint8_t CL_CDECL CL_RingBuf_Clear_00561e40(void* self) {
  uint8_t* p = static_cast<uint8_t*>(self);
  uint32_t buf_h = 0U;
  std::memcpy(&buf_h, p + 0x00U, 4U);
  if (buf_h == 0U) {
    return 0U;
  }
  uint32_t size = 0U;
  std::memcpy(&size, p + 0x04U, 4U);
  if (size != 0U) {
    uint8_t* buf = cl_ptr32_decode<uint8_t>(buf_h);
    std::memset(buf, 0, size);
  }
  std::memset(p + 0x08U, 0, 8U);
  return 1U;
}

// ============================================================================
// Batch 10 (14 pure ring-buffer / libogg / vorbis funcs: 0x00562090..0x00562d70)
// ============================================================================

// 0x00562090 FUN_00562090 (CL_RingBuf_AdvanceRead_00562090)
// @verified: emu_ab
// @vita: no
extern "C" uint8_t CL_CDECL CL_RingBuf_AdvanceRead_00562090(void* self, int32_t delta) {
  uint8_t* p = static_cast<uint8_t*>(self);
  int32_t rd = 0;
  int32_t wr = 0;
  int32_t cap = 0;
  std::memcpy(&cap, p + 0x04U, 4U);
  std::memcpy(&rd, p + 0x08U, 4U);
  std::memcpy(&wr, p + 0x0cU, 4U);
  if (wr < rd) {
    if (delta < 0) {
      if (rd + delta <= wr) {
        return 0U;
      }
    } else if (cap <= rd + delta && wr < (rd - cap) + delta) {
      return 0U;
    }
  } else if (rd < wr) {
    if (delta < 0) {
      if (cap <= rd + delta && (rd - cap) + delta <= wr) {
        return 0U;
      }
    } else if (wr < rd + delta) {
      return 0U;
    }
  } else if (delta != 0) {
    return 0U;
  }
  rd = delta + rd;
  if (cap <= rd) {
    rd -= cap;
  }
  if (rd < 0) {
    rd += cap;
  }
  std::memcpy(p + 0x08U, &rd, 4U);
  if (rd == wr) {
    const int32_t zero = 0;
    std::memcpy(p + 0x0cU, &zero, 4U);
    std::memcpy(p + 0x08U, &zero, 4U);
  }
  return 1U;
}

// 0x00562150 FUN_00562150 (CL_RingBuf_AdvanceWrite_00562150)
// @verified: emu_ab
// @vita: no
extern "C" uint8_t CL_CDECL CL_RingBuf_AdvanceWrite_00562150(void* self, int32_t delta) {
  uint8_t* p = static_cast<uint8_t*>(self);
  int32_t cap = 0;
  int32_t rd = 0;
  int32_t wr = 0;
  std::memcpy(&cap, p + 0x04U, 4U);
  std::memcpy(&rd, p + 0x08U, 4U);
  std::memcpy(&wr, p + 0x0cU, 4U);
  if (wr < rd) {
    if (delta < 1) {
      if (delta < 0 && wr + delta < 1 && cap + wr + delta < rd) {
        return 0U;
      }
    } else if (rd <= wr + delta) {
      return 0U;
    }
  } else if (rd < wr) {
    if (delta < 1) {
      if (delta < 0 && wr + delta < rd) {
        return 0U;
      }
    } else if (cap <= wr + delta && rd <= (wr - cap) + delta) {
      return 0U;
    }
  }
  wr += delta;
  if (wr < 0) {
    wr += cap;
  }
  if (cap <= wr) {
    wr -= cap;
  }
  std::memcpy(p + 0x0cU, &wr, 4U);
  return 1U;
}

// 0x00562240 FUN_00562240 (CL_OggPage_Version_00562240)
// @verified: emu_ab
// @vita: no
extern "C" uint8_t CL_CDECL CL_OggPage_Version_00562240(const void* og) {
  uint32_t hdr_h = 0U;
  std::memcpy(&hdr_h, og, 4U);
  return cl_ptr32_decode<const uint8_t>(hdr_h)[4];
}

// 0x00562250 FUN_00562250 (CL_OggPage_Continued_00562250)
// @verified: emu_ab
// @vita: no
extern "C" uint8_t CL_CDECL CL_OggPage_Continued_00562250(const void* og) {
  uint32_t hdr_h = 0U;
  std::memcpy(&hdr_h, og, 4U);
  return static_cast<uint8_t>(cl_ptr32_decode<const uint8_t>(hdr_h)[5] & 1U);
}

// 0x00562260 FUN_00562260 (CL_OggPage_Bos_00562260)
// @verified: emu_ab
// @vita: no
extern "C" uint8_t CL_CDECL CL_OggPage_Bos_00562260(const void* og) {
  uint32_t hdr_h = 0U;
  std::memcpy(&hdr_h, og, 4U);
  return static_cast<uint8_t>(cl_ptr32_decode<const uint8_t>(hdr_h)[5] & 2U);
}

// 0x00562270 FUN_00562270 (CL_OggPage_Eos_00562270)
// @verified: emu_ab
// @vita: no
extern "C" uint8_t CL_CDECL CL_OggPage_Eos_00562270(const void* og) {
  uint32_t hdr_h = 0U;
  std::memcpy(&hdr_h, og, 4U);
  return static_cast<uint8_t>(cl_ptr32_decode<const uint8_t>(hdr_h)[5] & 4U);
}

// 0x00562360 FUN_00562360 (CL_OggPage_SerialNo_00562360)
// @verified: emu_ab
// @vita: no
extern "C" uint32_t CL_CDECL CL_OggPage_SerialNo_00562360(const void* og) {
  uint32_t hdr_h = 0U;
  std::memcpy(&hdr_h, og, 4U);
  uint32_t v = 0U;
  std::memcpy(&v, cl_ptr32_decode<const uint8_t>(hdr_h) + 0x0eU, 4U);
  return v;
}

// 0x00562390 FUN_00562390 (CL_OggPage_PageNo_00562390)
// @verified: emu_ab
// @vita: no
extern "C" uint32_t CL_CDECL CL_OggPage_PageNo_00562390(const void* og) {
  uint32_t hdr_h = 0U;
  std::memcpy(&hdr_h, og, 4U);
  uint32_t v = 0U;
  std::memcpy(&v, cl_ptr32_decode<const uint8_t>(hdr_h) + 0x12U, 4U);
  return v;
}

// 0x005625b0 FUN_005625b0 (CL_OggSync_Init_005625b0)
// @verified: emu_ab
// @vita: no
extern "C" int32_t CL_CDECL CL_OggSync_Init_005625b0(void* oy) {
  if (oy != nullptr) { // 0x5625b5: test %edi,%edi; je 0x5625c2
    std::memset(oy, 0, 28U);
  }
  return 0;
}

// 0x00562680 FUN_00562680 (CL_OggSync_Wrote_00562680)
// @verified: emu_ab
// @vita: no
extern "C" int32_t CL_CDECL CL_OggSync_Wrote_00562680(void* oy, int32_t bytes) {
  uint8_t* p = static_cast<uint8_t*>(oy);
  int32_t storage = 0;
  int32_t fill = 0;
  std::memcpy(&storage, p + 0x04U, 4U);
  std::memcpy(&fill, p + 0x08U, 4U);
  const int32_t next_fill = fill + bytes;
  if (storage < next_fill) {
    return -1;
  }
  std::memcpy(p + 0x08U, &next_fill, 4U);
  return 0;
}

// 0x00562ae0 FUN_00562ae0 (CL_OggSync_Reset_00562ae0)
// @verified: emu_ab
// @vita: no
extern "C" int32_t CL_CDECL CL_OggSync_Reset_00562ae0(void* oy) {
  std::memset(static_cast<uint8_t*>(oy) + 0x08U, 0, 20U);
  return 0;
}

// 0x00562b00 FUN_00562b00 (CL_OggStream_Reset_00562b00)
// @verified: emu_ab
// @vita: no
extern "C" int32_t CL_CDECL CL_OggStream_Reset_00562b00(void* os) {
  uint8_t* p = static_cast<uint8_t*>(os);
  const uint32_t zero = 0U;
  const uint32_t neg1 = 0xffffffffU;
  std::memcpy(p + 0x158U, &zero, 4U);
  std::memcpy(p + 0x160U, &zero, 4U);
  std::memcpy(p + 0x08U, &zero, 4U);
  std::memcpy(p + 0x0cU, &zero, 4U);
  std::memcpy(p + 0x1cU, &zero, 4U);
  std::memcpy(p + 0x20U, &zero, 4U);
  std::memcpy(p + 0x24U, &zero, 4U);
  std::memcpy(p + 0x144U, &zero, 4U);
  std::memcpy(p + 0x148U, &zero, 4U);
  std::memcpy(p + 0x14cU, &zero, 4U);
  std::memcpy(p + 0x154U, &neg1, 4U);
  std::memcpy(p + 0x15cU, &zero, 4U);
  std::memcpy(p + 0x164U, &zero, 4U);
  return 0;
}

// 0x00562ce0 FUN_00562ce0 (CL_VorbisComment_Init_00562ce0)
// @verified: emu_ab
// @vita: no
extern "C" void CL_CDECL CL_VorbisComment_Init_00562ce0(void* vc) {
  std::memset(vc, 0, 16U);
}

// 0x00562d70 FUN_00562d70 (CL_VorbisInfo_Blocksize_00562d70)
// @verified: emu_ab
// @vita: no
extern "C" int32_t CL_CDECL CL_VorbisInfo_Blocksize_00562d70(const void* vi, int32_t zo) {
  uint32_t codec_h = 0U;
  std::memcpy(&codec_h, static_cast<const uint8_t*>(vi) + 0x1cU, 4U);
  if (codec_h == 0U) {
    return -1;
  }
  const int32_t* tbl = cl_ptr32_decode<const int32_t>(codec_h);
  return tbl[zo];
}

// ============================================================================
// Batch 11 (17 pure Vorbis DSP / bitpack / MDCT funcs: 0x00564040..0x0056aae0)
// ============================================================================

// 0x00564040 FUN_00564040 (CL_Vorbis_SynthesisPcmOut_00564040)
// @verified: emu_ab
// @vita: no
extern "C" int32_t CL_CDECL CL_Vorbis_SynthesisPcmOut_00564040(void* vd, uint32_t* pcm_out) {
  const uint8_t* p = static_cast<const uint8_t*>(vd);
  uint32_t vi_h = 0U;
  int32_t pcm_returned = 0;
  int32_t pcm_current = 0;
  std::memcpy(&vi_h, p + 0x04U, 4U);
  std::memcpy(&pcm_current, p + 0x14U, 4U);
  std::memcpy(&pcm_returned, p + 0x18U, 4U);
  if (pcm_returned < 0 || pcm_current <= pcm_returned) {
    return 0;
  }
  if (pcm_out != nullptr) { // 0x564059: test %esi,%esi; je 0x56408a
    const uint8_t* vi = cl_ptr32_decode<const uint8_t>(vi_h);
    int32_t channels = 0;
    std::memcpy(&channels, vi + 0x04U, 4U);
    uint32_t pcm_h = 0U;
    uint32_t pcmret_h = 0U;
    std::memcpy(&pcm_h, p + 0x08U, 4U);
    std::memcpy(&pcmret_h, p + 0x0cU, 4U);
    const uint32_t* pcm = cl_ptr32_decode<const uint32_t>(pcm_h);
    uint32_t* pcmret = cl_ptr32_decode<uint32_t>(pcmret_h);
    for (int32_t i = 0; i < channels; ++i) {
      pcmret[i] = pcm[i] + static_cast<uint32_t>(pcm_returned) * 4U;
    }
    *pcm_out = pcmret_h;
  }
  return pcm_current - pcm_returned;
}

// 0x005640a0 FUN_005640a0 (CL_Vorbis_SynthesisRead_005640a0)
// @verified: emu_ab
// @vita: no
extern "C" int32_t CL_CDECL CL_Vorbis_SynthesisRead_005640a0(void* vd, int32_t bytes) {
  uint8_t* p = static_cast<uint8_t*>(vd);
  int32_t pcm_current = 0;
  int32_t pcm_returned = 0;
  std::memcpy(&pcm_current, p + 0x14U, 4U);
  std::memcpy(&pcm_returned, p + 0x18U, 4U);
  if (bytes == 0 || pcm_returned + bytes <= pcm_current) {
    pcm_returned += bytes;
    std::memcpy(p + 0x18U, &pcm_returned, 4U);
    return 0;
  }
  return -131;
}

// 0x005650a0 FUN_005650a0 (CL_Vorbis_MinCurve56_005650a0)
// @verified: emu_ab
// @vita: no
extern "C" void CL_CDECL CL_Vorbis_MinCurve56_005650a0(float* dst, const float* src) {
  for (int32_t i = 0; i < 0x38; ++i) {
    if (src[i] < dst[i]) {
      dst[i] = src[i];
    }
  }
}

// 0x005650d0 FUN_005650d0 (CL_Vorbis_MaxCurve56_005650d0)
// @verified: emu_ab
// @vita: no
extern "C" void CL_CDECL CL_Vorbis_MaxCurve56_005650d0(float* dst, const float* src) {
  for (int32_t i = 0; i < 0x38; ++i) {
    if (dst[i] < src[i]) {
      dst[i] = src[i];
    }
  }
}

// 0x00565100 FUN_00565100 (CL_Vorbis_AddCurve56_00565100)
// @verified: emu_ab
// @vita: no
extern "C" void CL_CDECL CL_Vorbis_AddCurve56_00565100(float* dst, float offset) {
  for (int32_t i = 0; i < 0x38; ++i) {
    dst[i] = offset + dst[i];
  }
}

// 0x00565e20 FUN_00565e20 (CL_Vorbis_SeedCurve_00565e20)
// @verified: emu_ab
// @vita: no
extern "C" void CL_CDECL CL_Vorbis_SeedCurve_00565e20(
    const void* psy, const float* floor_in, const float* logmdct, int32_t band, float* out) {
  const uint8_t* p = static_cast<const uint8_t*>(psy);
  int32_t n = 0;
  uint32_t vi_h = 0U;
  uint32_t ath_tbl_h = 0U;
  std::memcpy(&n, p + 0x00U, 4U);
  std::memcpy(&vi_h, p + 0x04U, 4U);
  std::memcpy(&ath_tbl_h, p + 0x0cU, 4U);
  const uint8_t* vi = cl_ptr32_decode<const uint8_t>(vi_h);
  float band_bias = 0.0f;
  float max_val = 0.0f;
  std::memcpy(&band_bias, vi + 0x0cU + static_cast<size_t>(band) * 4U, 4U);
  std::memcpy(&max_val, vi + 0x6cU, 4U);
  const uint32_t* ath_ptrs = cl_ptr32_decode<const uint32_t>(ath_tbl_h);
  const float* ath = cl_ptr32_decode<const float>(ath_ptrs[band]);
  for (int32_t i = 0; i < n; ++i) {
    float v = ath[i] + floor_in[i];
    if (max_val < v) {
      v = max_val;
    }
    const float v2 = band_bias + logmdct[i];
    if (v <= v2) {
      v = v2;
    }
    out[i] = v;
  }
}

// 0x00566000 FUN_00566000 (CL_Vorbis_HypotSignedDiff_00566000)
// @verified: emu_ab
// @vita: no
extern "C" float CL_CDECL CL_Vorbis_HypotSignedDiff_00566000(float a, float b) {
  if (a <= 0.0f) {
    if (b < 0.0f) {
      return -std::sqrtf(b * b + a * a);
    }
    if (b < -a) {
      return -std::sqrtf(a * a - b * b);
    }
    return std::sqrtf(b * b - a * a);
  }
  if (0.0f < b) {
    return std::sqrtf(b * b + a * a);
  }
  if (-b < a) {
    return std::sqrtf(a * a - b * b);
  }
  return -std::sqrtf(b * b - a * a);
}

// 0x005660d0 FUN_005660d0 (CL_Vorbis_HypotSignedSum_005660d0)
// @verified: emu_ab
// @vita: no
extern "C" float CL_CDECL CL_Vorbis_HypotSignedSum_005660d0(float a, float b) {
  if (a <= 0.0f) {
    if (b < 0.0f || b < -a) {
      return -std::sqrtf(b * b + a * a);
    }
  } else if (b <= 0.0f) {
    const float s = b * b + a * a;
    if (a <= -b) {
      return -std::sqrtf(s);
    }
    return std::sqrtf(s);
  }
  return std::sqrtf(b * b + a * a);
}

// 0x00566610 FUN_00566610 (CL_Vorbis_SignUnitF32_00566610)
// @verified: emu_ab
// @vita: no
extern "C" float CL_CDECL CL_Vorbis_SignUnitF32_00566610(uint32_t bits) {
  const uint32_t out_bits = (bits & 0xbf800000U) | 0x3f800000U;
  float out = 0.0f;
  std::memcpy(&out, &out_bits, 4U);
  return out;
}

// 0x00566a20 FUN_00566a20 (CL_Vorbis_CoupleMagAngle_00566a20)
// @verified: emu_ab
// @vita: no
extern "C" void CL_CDECL CL_Vorbis_CoupleMagAngle_00566a20(
    float a, float b, float* mag, float* ang) {
  int32_t cmp = static_cast<int32_t>(std::fabs(*ang) < std::fabs(*mag)) -
                static_cast<int32_t>(std::fabs(*mag) < std::fabs(*ang));
  if (cmp == 0) {
    cmp = static_cast<int32_t>(std::fabs(b) < std::fabs(a)) * 2 - 1;
  }
  if (cmp == 1) {
    if (*mag <= 0.0f) {
      *ang = *ang - *mag;
    } else {
      *ang = *mag - *ang;
    }
  } else {
    const float m = *ang;
    const float d = (*ang <= 0.0f) ? (*ang - *mag) : (*mag - *ang);
    *ang = d;
    *mag = m;
  }
  if (std::fabs(*mag) * 1.9999 < static_cast<double>(*ang)) {
    *ang = static_cast<float>(std::fabs(*mag) * -2.0);
    *mag = -*mag;
  }
}

// 0x00566b60 FUN_00566b60 (CL_Vorbis_Ilog_00566b60)
// @verified: emu_ab
// @vita: no
extern "C" int32_t CL_CDECL CL_Vorbis_Ilog_00566b60(uint32_t v) {
  int32_t ret = 0;
  for (; v != 0U; v >>= 1U) {
    ++ret;
  }
  return ret;
}

// 0x00567520 FUN_00567520 (CL_Vorbis_BitReverse32_00567520)
// @verified: emu_ab
// @vita: no
extern "C" uint32_t CL_CDECL CL_Vorbis_BitReverse32_00567520(uint32_t x) {
  uint32_t u = ((x >> 16U) | (x << 16U));
  u = ((u & 0x00ff00ffU) << 8U) | ((u >> 8U) & 0x00ff00ffU);
  u = ((u & 0x0f0f0f0fU) << 4U) | ((u >> 4U) & 0x0f0f0f0fU);
  u = ((u & 0x33333333U) << 2U) | ((u >> 2U) & 0x33333333U);
  return ((u >> 1U) & 0x55555555U) | ((u & 0x55555555U) << 1U);
}

// 0x00567630 FUN_00567630 (CL_Oggpack_ReadInit_00567630)
// @verified: emu_ab
// @vita: no
extern "C" void CL_CDECL CL_Oggpack_ReadInit_00567630(void* opb, uint32_t buf_h, int32_t bytes) {
  uint8_t* p = static_cast<uint8_t*>(opb);
  std::memset(p, 0, 20U);
  std::memcpy(p + 0x08U, &buf_h, 4U);
  std::memcpy(p + 0x0cU, &buf_h, 4U);
  std::memcpy(p + 0x10U, &bytes, 4U);
}

// 0x00567810 FUN_00567810 (CL_Oggpack_Adv_00567810)
// @verified: emu_ab
// @vita: no
extern "C" void CL_CDECL CL_Oggpack_Adv_00567810(void* opb, int32_t bits) {
  uint8_t* p = static_cast<uint8_t*>(opb);
  int32_t endbyte = 0;
  int32_t endbit = 0;
  uint32_t ptr_h = 0U;
  std::memcpy(&endbyte, p + 0x00U, 4U);
  std::memcpy(&endbit, p + 0x04U, 4U);
  std::memcpy(&ptr_h, p + 0x0cU, 4U);
  const int32_t total = bits + endbit;
  const int32_t new_bit = total & 7;
  const int32_t adv_bytes = total / 8;
  endbyte += adv_bytes;
  ptr_h += static_cast<uint32_t>(adv_bytes);
  std::memcpy(p + 0x00U, &endbyte, 4U);
  std::memcpy(p + 0x04U, &new_bit, 4U);
  std::memcpy(p + 0x0cU, &ptr_h, 4U);
}

// 0x00567910 FUN_00567910 (CL_Oggpack_Bytes_00567910)
// @verified: emu_ab
// @vita: no
extern "C" int32_t CL_CDECL CL_Oggpack_Bytes_00567910(const void* opb) {
  const uint8_t* p = static_cast<const uint8_t*>(opb);
  int32_t endbyte = 0;
  int32_t endbit = 0;
  std::memcpy(&endbyte, p + 0x00U, 4U);
  std::memcpy(&endbit, p + 0x04U, 4U);
  return endbyte + (endbit + 7) / 8;
}

// 0x00568690 FUN_00568690 (CL_Vorbis_HasFloorState_00568690)
// @verified: emu_ab
// @vita: no
extern "C" uint8_t CL_CDECL CL_Vorbis_HasFloorState_00568690(const void* vb) {
  uint32_t h1 = 0U;
  std::memcpy(&h1, static_cast<const uint8_t*>(vb) + 0x40U, 4U);
  uint32_t h2 = 0U;
  std::memcpy(&h2, cl_ptr32_decode<const uint8_t>(h1) + 0x68U, 4U);
  uint32_t v = 0U;
  std::memcpy(&v, cl_ptr32_decode<const uint8_t>(h2) + 0x50U, 4U);
  return (v != 0U) ? 1U : 0U;
}

// 0x0056aae0 FUN_0056aae0 (CL_Vorbis_MdctButterfly8_0056aae0)
// @verified: emu_ab
// @vita: no
extern "C" void CL_CDECL CL_Vorbis_MdctButterfly8_0056aae0(float* x) {
  const float x0 = x[0];
  const float x1 = x[1];
  const float x2 = x[2];
  const float x3 = x[3];
  const float x4 = x[4];
  const float x5 = x[5];
  const float x6 = x[6];
  const float x7 = x[7];
  x[6] = x0 + x4 + x2 + x6;
  x[4] = (x2 + x6) - (x0 + x4);
  x[0] = (x6 - x2) + (x5 - x1);
  x[2] = (x6 - x2) - (x5 - x1);
  x[3] = (x4 - x0) + (x7 - x3);
  x[1] = (x7 - x3) - (x4 - x0);
  x[7] = x3 + x7 + x1 + x5;
  x[5] = (x3 + x7) - (x1 + x5);
}

// ============================================================================
// Batch 12 (17 pure Vorbis floor1 / MovieObj / D3DFormat funcs: 0x0056be20..0x00572d80)
// ============================================================================

// 0x0056be20 FUN_0056be20 (CL_Vorbis_TodB_0056be20)
// @verified: emu_ab
// @vita: no
extern "C" float CL_CDECL CL_Vorbis_TodB_0056be20(const uint32_t* fbits) {
  return static_cast<float>(static_cast<double>(*fbits & 0x7fffffffU) * 7.1771143e-07 - 764.2712);
}

// 0x0056c3a0 FUN_0056c3a0 (CL_Vorbis_PopCount32_0056c3a0)
// @verified: emu_ab
// @vita: no
extern "C" int32_t CL_CDECL CL_Vorbis_PopCount32_0056c3a0(uint32_t v) {
  int32_t c = 0;
  for (; v != 0U; v >>= 1U) {
    c += static_cast<int32_t>(v & 1U);
  }
  return c;
}

// 0x0056d8d0 FUN_0056d8d0 (CL_Vorbis_IlogMinus1_0056d8d0)
// @verified: emu_ab
// @vita: no
extern "C" int32_t CL_CDECL CL_Vorbis_IlogMinus1_0056d8d0(int32_t n) {
  int32_t ret = 0;
  if (n != 0) {
    for (uint32_t u = static_cast<uint32_t>(n - 1); u != 0U; u >>= 1U) {
      ++ret;
    }
  }
  return ret;
}

// 0x0056e1f0 FUN_0056e1f0 (CL_Vorbis_RenderPoint_0056e1f0)
// @verified: emu_ab
// @vita: no
extern "C" int32_t CL_CDECL CL_Vorbis_RenderPoint_0056e1f0(
    int32_t x0, int32_t x1, uint32_t y0, uint32_t y1, int32_t x) {
  y0 &= 0x7fffU;
  const int32_t dy = static_cast<int32_t>(y1 & 0x7fffU) - static_cast<int32_t>(y0);
  const int32_t ady = (dy < 0) ? -dy : dy;
  const int32_t off = (ady * (x - x0)) / (x1 - x0);
  if (dy < 0) {
    return static_cast<int32_t>(y0) - off;
  }
  return static_cast<int32_t>(y0) + off;
}

// 0x0056e8a0 FUN_0056e8a0 (CL_Vorbis_AvgPosPair_0056e8a0)
// @verified: emu_ab
// @vita: no
extern "C" int32_t CL_CDECL CL_Vorbis_AvgPosPair_0056e8a0(
    const int32_t* a, const int32_t* b, int32_t idx) {
  int32_t va = a[idx];
  if (va < 0) {
    return b[idx];
  }
  const int32_t vb = b[idx];
  if (vb >= 0) {
    va = (va + vb) >> 1;
  }
  return va;
}

// 0x0056ef70 FUN_0056ef70 (CL_Vorbis_Ilog2_0056ef70)
// @verified: emu_ab
// @vita: no
extern "C" int32_t CL_CDECL CL_Vorbis_Ilog2_0056ef70(uint32_t v) {
  int32_t ret = 0;
  for (; v != 0U; v >>= 1U) {
    ++ret;
  }
  return ret;
}

// 0x0056ef80 FUN_0056ef80 (CL_Vorbis_RenderLine_0056ef80)
// @verified: emu_ab
// @vita: no
extern "C" void CL_CDECL CL_Vorbis_RenderLine_0056ef80(
    int32_t x0, int32_t x1, int32_t y0, int32_t y1, int32_t* d) {
  const int32_t dy = y1 - y0;
  const int32_t adx = x1 - x0;
  const int32_t base = dy / adx;
  const int32_t sy = (dy < 0) ? (base - 1) : (base + 1);
  const int32_t ady = ((dy < 0) ? -dy : dy) - ((base * adx < 0) ? -(base * adx) : (base * adx));
  int32_t y = y0;
  int32_t err = 0;
  d[x0] = y;
  for (int32_t x = x0 + 1; x < x1; ++x) {
    err += ady;
    if (err >= adx) {
      err -= adx;
      y += sy;
    } else {
      y += base;
    }
    d[x] = y;
  }
}

// 0x00570580 FUN_00570580 (CL_PtrList_GetNthNonNull_00570580)
// @verified: emu_ab
// @vita: no
extern "C" uint32_t CL_CDECL CL_PtrList_GetNthNonNull_00570580(const void* self, int32_t nth) {
  const uint8_t* p = static_cast<const uint8_t*>(self);
  uint32_t arr_h = 0U;
  int32_t cap = 0;
  std::memcpy(&arr_h, p + 0x04U, 4U);
  std::memcpy(&cap, p + 0x08U, 4U);
  if (arr_h != 0U && cap != 0) {
    const uint32_t* arr = cl_ptr32_decode<const uint32_t>(arr_h);
    int32_t seen = 0;
    for (int32_t i = 0; i != cap; ++i) {
      if (arr[i] != 0U) {
        ++seen;
        if (seen == nth) {
          return arr[i];
        }
      }
    }
  }
  return 0U;
}

// 0x00571ba0 FUN_00571ba0 (CL_MovieObj_GetU64At158_00571ba0)
// @verified: emu_ab
// @vita: no
extern "C" uint64_t CL_CDECL CL_MovieObj_GetU64At158_00571ba0(const void* self) {
  uint64_t v = 0ULL;
  std::memcpy(&v, static_cast<const uint8_t*>(self) + 0x158U, 8U);
  return v;
}
#endif  // !defined(CL_VITA)

// 0x00572ba0 FUN_00572ba0 (CL_MovieObj_GetU64At108_00572ba0)
// @verified: emu_ab
// @vita: yes
extern "C" uint64_t CL_CDECL CL_MovieObj_GetU64At108_00572ba0(const void* self) {
  uint64_t v = 0ULL;
  std::memcpy(&v, static_cast<const uint8_t*>(self) + 0x108U, 8U);
  return v;
}

// 0x00572bb0 FUN_00572bb0 (CL_MovieObj_GetField11C_00572bb0)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_MovieObj_GetField11C_00572bb0(const void* self) {
  uint32_t v = 0U;
  std::memcpy(&v, static_cast<const uint8_t*>(self) + 0x11cU, 4U);
  return v;
}

// 0x00572bc0 FUN_00572bc0 (CL_MovieObj_GetField120_00572bc0)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_MovieObj_GetField120_00572bc0(const void* self) {
  uint32_t v = 0U;
  std::memcpy(&v, static_cast<const uint8_t*>(self) + 0x120U, 4U);
  return v;
}

// 0x00572bd0 FUN_00572bd0 (CL_MovieObj_SetPair158_00572bd0)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_MovieObj_SetPair158_00572bd0(
    void* self, int32_t idx, uint32_t a, uint32_t b) {
  if (idx < 0 || idx > 1) {
    return 0U;
  }
  uint8_t* p = static_cast<uint8_t*>(self);
  std::memcpy(p + 0x158U + static_cast<size_t>(idx) * 4U, &a, 4U);
  std::memcpy(p + 0x160U + static_cast<size_t>(idx) * 4U, &b, 4U);
  return 1U;
}

// 0x00572c00 FUN_00572c00 (CL_MovieObj_SetPair168_00572c00)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_MovieObj_SetPair168_00572c00(
    void* self, uint32_t a, uint32_t b) {
  uint8_t* p = static_cast<uint8_t*>(self);
  std::memcpy(p + 0x168U, &a, 4U);
  std::memcpy(p + 0x16cU, &b, 4U);
  return 1U;
}

// 0x00572c20 FUN_00572c20 (CL_MovieObj_GetPtr17C_00572c20)
// @verified: emu_ab
// @vita: yes
extern "C" void* CL_CDECL CL_MovieObj_GetPtr17C_00572c20(void* self) {
  return static_cast<uint8_t*>(self) + 0x17cU;
}

// 0x00572c30 FUN_00572c30 (CL_MovieObj_GetField194_00572c30)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_MovieObj_GetField194_00572c30(const void* self) {
  uint32_t v = 0U;
  std::memcpy(&v, static_cast<const uint8_t*>(self) + 0x194U, 4U);
  return v;
}

// 0x00572d80 FUN_00572d80 (CL_D3DFormat_CalcPitch_00572d80)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_D3DFormat_CalcPitch_00572d80(
    void* self, uint32_t fmt, int32_t width, uint32_t height) {
  uint8_t* p = static_cast<uint8_t*>(self);
  std::memset(p + 0x04U, 0, 0x28U);
  int32_t bpp = 0;
  switch (fmt) {
    case 0x14U:
      bpp = 3;
      break;
    case 0x15U:
    case 0x16U: {
      const int32_t pitch = width * 4;
      std::memcpy(p + 0x08U, &width, 4U);
      std::memcpy(p + 0x0cU, &height, 4U);
      std::memcpy(p + 0x10U, &fmt, 4U);
      std::memcpy(p + 0x04U, &pitch, 4U);
      return 1U;
    }
    case 0x17U:
    case 0x18U:
    case 0x19U:
      bpp = 2;
      break;
    default:
      return 0U;
  }
  const uint32_t pitch =
      (static_cast<uint32_t>((width + 1) * bpp) - 1U) & ~static_cast<uint32_t>(bpp - 1);
  std::memcpy(p + 0x08U, &width, 4U);
  std::memcpy(p + 0x04U, &pitch, 4U);
  std::memcpy(p + 0x0cU, &height, 4U);
  std::memcpy(p + 0x10U, &fmt, 4U);
  return 1U;
}

// ============================================================================
// Batch 13 (10 pure D3DFormat / pixel-format blitter / codec funcs: 0x00572e30..0x00575f20)
// ============================================================================

// 0x00572e30 FUN_00572e30 (CL_D3DFormat_Reset_00572e30)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_D3DFormat_Reset_00572e30(void* self) {
  std::memset(static_cast<uint8_t*>(self) + 0x04U, 0, 0x28U);
  return 1U;
}

// 0x00572fb0 FUN_00572fb0 (CL_D3DFormat_GetField14_00572fb0)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_D3DFormat_GetField14_00572fb0(const void* self) {
  uint32_t v = 0U;
  std::memcpy(&v, static_cast<const uint8_t*>(self) + 0x14U, 4U);
  return v;
}

// 0x00573780 FUN_00573780 (CL_Blit_A1R5G5B5_To_A8R8G8B8_00573780)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Blit_A1R5G5B5_To_A8R8G8B8_00573780(
    const void* self, void* dst, const void* src, int32_t width, int32_t height) {
  const uint8_t* sp = static_cast<const uint8_t*>(self);
  int32_t src_pitch = 0;
  int32_t dst_pitch = 0;
  std::memcpy(&src_pitch, sp + 0x04U, 4U);
  std::memcpy(&dst_pitch, sp + 0x20U, 4U);
  if (height == 0) {
    return 1U;
  }
  uint8_t* dst_row = static_cast<uint8_t*>(dst);
  const uint8_t* src_row = static_cast<const uint8_t*>(src);
  for (int32_t y = height; y != 0; --y) {
    uint32_t* d = reinterpret_cast<uint32_t*>(dst_row);
    const uint16_t* s = reinterpret_cast<const uint16_t*>(src_row);
    for (int32_t x = width; x != 0; --x) {
      const uint16_t v16 = *s++;
      const uint32_t u = static_cast<uint32_t>(v16);
      const uint32_t a = ((v16 & 0x8000U) != 0U) ? 0xff000000U : 0U;
      *d++ = ((((((u & 0x7c00U) << 5U) | (u & 0x7000U)) << 1U) | (u & 0x3ffU)) << 2U |
              (u & 0x380U)) << 1U |
             a | ((u >> 2U) & 7U);
    }
    src_row += src_pitch;
    dst_row += dst_pitch;
  }
  return 1U;
}

// 0x00573860 FUN_00573860 (CL_Blit_R8G8B8_To_X8R8G8B8_00573860)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Blit_R8G8B8_To_X8R8G8B8_00573860(
    const void* self, void* dst, const void* src, int32_t width, int32_t height) {
  const uint8_t* sp = static_cast<const uint8_t*>(self);
  int32_t src_pitch = 0;
  int32_t dst_pitch = 0;
  std::memcpy(&src_pitch, sp + 0x04U, 4U);
  std::memcpy(&dst_pitch, sp + 0x20U, 4U);
  if (height == 0) {
    return 1U;
  }
  uint8_t* dst_row = static_cast<uint8_t*>(dst);
  const uint8_t* src_row = static_cast<const uint8_t*>(src);
  for (int32_t y = height; y != 0; --y) {
    uint8_t* d = dst_row;
    const uint8_t* s = src_row;
    for (int32_t x = width - 1; x != 0; --x) {
      uint32_t px = 0U;
      std::memcpy(&px, s, 4U);
      px |= 0xff000000U;
      std::memcpy(d, &px, 4U);
      d += 4U;
      s += 3U;
    }
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = 0xffU;
    src_row += src_pitch;
    dst_row += dst_pitch;
  }
  return 1U;
}

// 0x005738f0 FUN_005738f0 (CL_Blit_R8G8B8_To_A8R8G8B8_005738f0)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Blit_R8G8B8_To_A8R8G8B8_005738f0(
    const void* self, void* dst, const void* src, int32_t width, int32_t height) {
  const uint8_t* sp = static_cast<const uint8_t*>(self);
  int32_t src_pitch = 0;
  int32_t dst_pitch = 0;
  std::memcpy(&src_pitch, sp + 0x04U, 4U);
  std::memcpy(&dst_pitch, sp + 0x20U, 4U);
  if (height == 0) {
    return 1U;
  }
  uint8_t* dst_row = static_cast<uint8_t*>(dst);
  const uint8_t* src_row = static_cast<const uint8_t*>(src);
  for (int32_t y = height; y != 0; --y) {
    uint8_t* d = dst_row;
    const uint8_t* s = src_row;
    for (int32_t x = width - 1; x != 0; --x) {
      uint32_t px = 0U;
      std::memcpy(&px, s, 4U);
      px |= 0xff000000U;
      std::memcpy(d, &px, 4U);
      d += 4U;
      s += 3U;
    }
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = 0xffU;
    src_row += src_pitch;
    dst_row += dst_pitch;
  }
  return 1U;
}

// 0x00573da0 FUN_00573da0 (CL_Blit_R5G6B5_To_A1R5G5B5_00573da0)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Blit_R5G6B5_To_A1R5G5B5_00573da0(
    const void* self, void* dst, const void* src, int32_t width, int32_t height) {
  const uint8_t* sp = static_cast<const uint8_t*>(self);
  int32_t src_pitch = 0;
  int32_t dst_pitch = 0;
  std::memcpy(&src_pitch, sp + 0x04U, 4U);
  std::memcpy(&dst_pitch, sp + 0x20U, 4U);
  if (height == 0) {
    return 1U;
  }
  uint8_t* dst_row = static_cast<uint8_t*>(dst);
  const uint8_t* src_row = static_cast<const uint8_t*>(src);
  for (int32_t y = height; y != 0; --y) {
    uint16_t* d = reinterpret_cast<uint16_t*>(dst_row);
    const uint16_t* s = reinterpret_cast<const uint16_t*>(src_row);
    for (int32_t x = width; x - 1 != 0; --x) {
      const uint16_t u = *s++;
      *d++ = static_cast<uint16_t>(((u >> 1U) & 0xffe0U) | (u & 0x1fU) | 0x8000U);
    }
    src_row += src_pitch;
    dst_row += dst_pitch;
  }
  return 1U;
}

// 0x00573e40 FUN_00573e40 (CL_Blit_R5G6B5_To_A4R4G4B4_00573e40)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Blit_R5G6B5_To_A4R4G4B4_00573e40(
    const void* self, void* dst, const void* src, int32_t width, int32_t height) {
  const uint8_t* sp = static_cast<const uint8_t*>(self);
  int32_t src_pitch = 0;
  int32_t dst_pitch = 0;
  std::memcpy(&src_pitch, sp + 0x04U, 4U);
  std::memcpy(&dst_pitch, sp + 0x20U, 4U);
  if (height == 0) {
    return 1U;
  }
  uint8_t* dst_row = static_cast<uint8_t*>(dst);
  const uint8_t* src_row = static_cast<const uint8_t*>(src);
  for (int32_t y = height; y != 0; --y) {
    uint16_t* d = reinterpret_cast<uint16_t*>(dst_row);
    const uint16_t* s = reinterpret_cast<const uint16_t*>(src_row);
    for (int32_t x = width; x - 1 != 0; --x) {
      const uint16_t u = *s++;
      *d++ = static_cast<uint16_t>(
          ((((((u >> 1U) & 0xf807U) | (u & 0x780U)) >> 2U) | (u & 0x1eU)) >> 1U) | 0xf000U);
    }
    src_row += src_pitch;
    dst_row += dst_pitch;
  }
  return 1U;
}

// 0x00573ef0 FUN_00573ef0 (CL_Blit_R5G6B5_To_X8R8G8B8_00573ef0)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Blit_R5G6B5_To_X8R8G8B8_00573ef0(
    const void* self, void* dst, const void* src, int32_t width, int32_t height) {
  const uint8_t* sp = static_cast<const uint8_t*>(self);
  int32_t src_pitch = 0;
  int32_t dst_pitch = 0;
  std::memcpy(&src_pitch, sp + 0x04U, 4U);
  std::memcpy(&dst_pitch, sp + 0x20U, 4U);
  if (height == 0) {
    return 1U;
  }
  uint8_t* dst_row = static_cast<uint8_t*>(dst);
  const uint8_t* src_row = static_cast<const uint8_t*>(src);
  for (int32_t y = height; y != 0; --y) {
    uint32_t* d = reinterpret_cast<uint32_t*>(dst_row);
    const uint16_t* s = reinterpret_cast<const uint16_t*>(src_row);
    for (int32_t x = width; x - 1 != 0; --x) {
      const uint32_t u = static_cast<uint32_t>(*s++);
      *d++ = (((((u & 0xfffff800U) | 0xffff0000U) << 3U) | (u & 0x7e0U)) << 2U | (u & 0x1fU)) << 3U;
    }
    src_row += src_pitch;
    dst_row += dst_pitch;
  }
  return 1U;
}

// 0x00573fa0 FUN_00573fa0 (CL_Blit_X1R5G5B5_To_A4R4G4B4_00573fa0)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Blit_X1R5G5B5_To_A4R4G4B4_00573fa0(
    const void* self, void* dst, const void* src, int32_t width, int32_t height) {
  const uint8_t* sp = static_cast<const uint8_t*>(self);
  int32_t src_pitch = 0;
  int32_t dst_pitch = 0;
  std::memcpy(&src_pitch, sp + 0x04U, 4U);
  std::memcpy(&dst_pitch, sp + 0x20U, 4U);
  if (height == 0) {
    return 1U;
  }
  uint8_t* dst_row = static_cast<uint8_t*>(dst);
  const uint8_t* src_row = static_cast<const uint8_t*>(src);
  for (int32_t y = height; y != 0; --y) {
    uint16_t* d = reinterpret_cast<uint16_t*>(dst_row);
    const uint16_t* s = reinterpret_cast<const uint16_t*>(src_row);
    for (int32_t x = width; x - 1 != 0; --x) {
      const uint16_t u = *s++;
      *d++ = static_cast<uint16_t>(
          ((((((u >> 1U) & 0xfc03U) | (u & 0x3c0U)) >> 1U) | (u & 0x1eU)) >> 1U) | 0xf000U);
    }
    src_row += src_pitch;
    dst_row += dst_pitch;
  }
  return 1U;
}

// 0x00575f20 FUN_00575f20 (CL_Codec_SetParams74_00575f20)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Codec_SetParams74_00575f20(
    void* obj, uint32_t p2, uint32_t p3, uint32_t p4, uint32_t p5, uint32_t p6, uint32_t p7) {
  uint8_t* p = static_cast<uint8_t*>(obj);
  std::memcpy(p + 0x74U, &p2, 4U);
  std::memcpy(p + 0x78U, &p3, 4U);
  std::memcpy(p + 0x7cU, &p4, 4U);
  std::memcpy(p + 0x80U, &p5, 4U);
  std::memcpy(p + 0x84U, &p6, 4U);
  std::memcpy(p + 0x88U, &p7, 4U);
  return 0U;
}

// ============================================================================
// Batch 14 (9 remaining pixel-format blitters + refcount helpers: 0x00573980..0x00573cf0)
// ============================================================================

// 0x00573980 FUN_00573980 (CL_Blit_RGB_To_X8R8G8B8_Flip_00573980)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Blit_RGB_To_X8R8G8B8_Flip_00573980(
    const void* self, void* dst, const void* src, int32_t width, int32_t height) {
  const uint8_t* sp = static_cast<const uint8_t*>(self);
  int32_t src_pitch = 0;
  int32_t dst_pitch = 0;
  std::memcpy(&src_pitch, sp + 0x04U, 4U);
  std::memcpy(&dst_pitch, sp + 0x20U, 4U);
  uint8_t* dst_row = static_cast<uint8_t*>(dst);
  const uint8_t* src_row = static_cast<const uint8_t*>(src);
  int32_t step = 0;
  if (src_pitch < width * 4) {
    step = 3;
  } else {
    const int32_t total = dst_pitch * height;
    dst_pitch = -dst_pitch;
    step = 4;
    dst_row += dst_pitch + total;
  }
  for (int32_t y = height; y != 0; --y) {
    uint8_t* d = dst_row;
    const uint8_t* s = src_row;
    for (int32_t x = width; x != 0; --x) {
      uint32_t px = 0U;
      std::memcpy(&px, s, 4U);
      px |= 0xff000000U;
      std::memcpy(d, &px, 4U);
      d += 4U;
      s += step;
    }
    src_row += src_pitch;
    dst_row += dst_pitch;
  }
  return 1U;
}

// 0x00573a10 FUN_00573a10 (CL_Blit_RGB_To_A8R8G8B8_Flip_00573a10)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Blit_RGB_To_A8R8G8B8_Flip_00573a10(
    const void* self, void* dst, const void* src, int32_t width, int32_t height) {
  const uint8_t* sp = static_cast<const uint8_t*>(self);
  int32_t src_pitch = 0;
  int32_t dst_pitch = 0;
  std::memcpy(&src_pitch, sp + 0x04U, 4U);
  std::memcpy(&dst_pitch, sp + 0x20U, 4U);
  uint8_t* dst_row = static_cast<uint8_t*>(dst);
  const uint8_t* src_row = static_cast<const uint8_t*>(src);
  int32_t step = 0;
  if (src_pitch < width * 4) {
    step = 3;
  } else {
    const int32_t total = dst_pitch * height;
    dst_pitch = -dst_pitch;
    step = 4;
    dst_row += dst_pitch + total;
  }
  for (int32_t y = height; y != 0; --y) {
    uint8_t* d = dst_row;
    const uint8_t* s = src_row;
    for (int32_t x = width; x != 0; --x) {
      uint32_t px = 0U;
      std::memcpy(&px, s, 4U);
      px |= 0xff000000U;
      std::memcpy(d, &px, 4U);
      d += 4U;
      s += step;
    }
    src_row += src_pitch;
    dst_row += dst_pitch;
  }
  return 1U;
}

// 0x00573aa0 FUN_00573aa0 (CL_D3DFormat_IncRef28_00573aa0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3DFormat_IncRef28_00573aa0(void* self) {
  uint8_t* p = static_cast<uint8_t*>(self) + 0x28U;
  int32_t v = 0;
  std::memcpy(&v, p, 4U);
  v += 1;
  std::memcpy(p, &v, 4U);
}

// 0x00573ab0 FUN_00573ab0 (CL_D3DFormat_DecRef28_00573ab0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3DFormat_DecRef28_00573ab0(void* self) {
  uint8_t* p = static_cast<uint8_t*>(self) + 0x28U;
  int32_t v = 0;
  std::memcpy(&v, p, 4U);
  v -= 1;
  std::memcpy(p, &v, 4U);
}

// 0x00573ac0 FUN_00573ac0 (CL_D3DFormat_GetRef28_00573ac0)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_D3DFormat_GetRef28_00573ac0(const void* self) {
  uint32_t v = 0U;
  std::memcpy(&v, static_cast<const uint8_t*>(self) + 0x28U, 4U);
  return v;
}

// 0x00573ad0 FUN_00573ad0 (CL_Blit_R8G8B8_To_A1R5G5B5_00573ad0)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Blit_R8G8B8_To_A1R5G5B5_00573ad0(
    const void* self, void* dst, const void* src, int32_t width, int32_t height) {
  const uint8_t* sp = static_cast<const uint8_t*>(self);
  int32_t src_pitch = 0;
  int32_t dst_pitch = 0;
  std::memcpy(&src_pitch, sp + 0x04U, 4U);
  std::memcpy(&dst_pitch, sp + 0x20U, 4U);
  if (height == 0) {
    return 1U;
  }
  uint8_t* dst_row = static_cast<uint8_t*>(dst);
  const uint8_t* src_row = static_cast<const uint8_t*>(src);
  for (int32_t y = height; y != 0; --y) {
    uint16_t* d = reinterpret_cast<uint16_t*>(dst_row);
    const uint8_t* s = src_row;
    for (int32_t x = width - 1; x != 0; --x) {
      *d++ = static_cast<uint16_t>(
          (((static_cast<uint32_t>(s[2]) & 0xfff8U) | 0xff00U) << 5U |
           static_cast<uint32_t>(s[1] & 0xf8U)) << 2U |
          static_cast<uint32_t>(s[0] >> 3U));
      s += 3U;
    }
    src_row += src_pitch;
    dst_row += dst_pitch;
  }
  return 1U;
}

// 0x00573b90 FUN_00573b90 (CL_Blit_R8G8B8_To_A4R4G4B4_00573b90)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Blit_R8G8B8_To_A4R4G4B4_00573b90(
    const void* self, void* dst, const void* src, int32_t width, int32_t height) {
  const uint8_t* sp = static_cast<const uint8_t*>(self);
  int32_t src_pitch = 0;
  int32_t dst_pitch = 0;
  std::memcpy(&src_pitch, sp + 0x04U, 4U);
  std::memcpy(&dst_pitch, sp + 0x20U, 4U);
  if (height == 0) {
    return 1U;
  }
  uint8_t* dst_row = static_cast<uint8_t*>(dst);
  const uint8_t* src_row = static_cast<const uint8_t*>(src);
  for (int32_t y = height; y != 0; --y) {
    uint16_t* d = reinterpret_cast<uint16_t*>(dst_row);
    const uint8_t* s = src_row;
    for (int32_t x = width - 1; x != 0; --x) {
      const uint8_t b0 = s[0];
      const uint8_t b1 = s[1];
      const uint8_t b2 = s[2];
      s += 3U;
      *d++ = static_cast<uint16_t>(
          static_cast<uint32_t>(static_cast<uint8_t>((b1 & 0xf0U) | (b0 >> 4U))) |
          (((static_cast<uint32_t>(b2) & 0xfff0U) | 0xff00U) << 4U));
    }
    src_row += src_pitch;
    dst_row += dst_pitch;
  }
  return 1U;
}

// 0x00573c40 FUN_00573c40 (CL_Blit_X8R8G8B8_To_A1R5G5B5_00573c40)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Blit_X8R8G8B8_To_A1R5G5B5_00573c40(
    const void* self, void* dst, const void* src, int32_t width, int32_t height) {
  const uint8_t* sp = static_cast<const uint8_t*>(self);
  int32_t src_pitch = 0;
  int32_t dst_pitch = 0;
  std::memcpy(&src_pitch, sp + 0x04U, 4U);
  std::memcpy(&dst_pitch, sp + 0x20U, 4U);
  if (height == 0) {
    return 1U;
  }
  uint8_t* dst_row = static_cast<uint8_t*>(dst);
  const uint8_t* src_row = static_cast<const uint8_t*>(src);
  for (int32_t y = height; y != 0; --y) {
    uint16_t* d = reinterpret_cast<uint16_t*>(dst_row);
    const uint32_t* s = reinterpret_cast<const uint32_t*>(src_row);
    for (int32_t x = width - 1; x != 0; --x) {
      const uint32_t u = *s++;
      *d++ = static_cast<uint16_t>(
          ((u >> 6U) & 0x3e0U) | ((u >> 3U) & 0x1fU) | ((u >> 9U) & 0xfc00U) | 0x8000U);
    }
    src_row += src_pitch;
    dst_row += dst_pitch;
  }
  return 1U;
}

// 0x00573cf0 FUN_00573cf0 (CL_Blit_X8R8G8B8_To_A4R4G4B4_00573cf0)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Blit_X8R8G8B8_To_A4R4G4B4_00573cf0(
    const void* self, void* dst, const void* src, int32_t width, int32_t height) {
  const uint8_t* sp = static_cast<const uint8_t*>(self);
  int32_t src_pitch = 0;
  int32_t dst_pitch = 0;
  std::memcpy(&src_pitch, sp + 0x04U, 4U);
  std::memcpy(&dst_pitch, sp + 0x20U, 4U);
  if (height == 0) {
    return 1U;
  }
  uint8_t* dst_row = static_cast<uint8_t*>(dst);
  const uint8_t* src_row = static_cast<const uint8_t*>(src);
  for (int32_t y = height; y != 0; --y) {
    uint16_t* d = reinterpret_cast<uint16_t*>(dst_row);
    const uint32_t* s = reinterpret_cast<const uint32_t*>(src_row);
    for (int32_t x = width - 1; x != 0; --x) {
      const uint32_t u = *s++;
      *d++ = static_cast<uint16_t>(
          ((u >> 8U) & 0xf0U) | ((u >> 4U) & 0x0fU) | ((u >> 12U) & 0xff00U) | 0xf000U);
    }
    src_row += src_pitch;
    dst_row += dst_pitch;
  }
  return 1U;
}

// ============================================================================
// Batch 15 (14 pure isqrt / UTF-16 string / CBaseList / MediaType funcs: 0x005788b0..0x0057b610)
// ============================================================================

#if !defined(CL_VITA)  // excluded third-party lib (D3DX/zlib/png/CRT/DirectShow)
// 0x005788b0 FUN_005788b0 (CL_DShowObj_GetField14_005788b0)
// @verified: emu_ab
// @vita: no
extern "C" uint32_t CL_CDECL CL_DShowObj_GetField14_005788b0(const void* self) {
  uint32_t v = 0U;
  std::memcpy(&v, static_cast<const uint8_t*>(self) + 0x14U, 4U);
  return v;
}

// 0x00578ef0 FUN_00578ef0 (CL_RetZero_00578ef0)
// @verified: emu_ab
// @vita: no
extern "C" uint32_t CL_CDECL CL_RetZero_00578ef0(void) {
  return 0U;
}

// 0x00578ff0 FUN_00578ff0 (CL_DShowObj_ClearField68_00578ff0)
// @verified: emu_ab
// @vita: no
extern "C" void CL_CDECL CL_DShowObj_ClearField68_00578ff0(void* self) {
  const uint32_t zero = 0U;
  std::memcpy(static_cast<uint8_t*>(self) + 0x68U, &zero, 4U);
}

// 0x00579eb0 FUN_00579eb0 (CL_TimerObj_SetPair150_00579eb0)
// @verified: emu_ab
// @vita: no
extern "C" void CL_CDECL CL_TimerObj_SetPair150_00579eb0(
    void* self, uint32_t a, uint32_t b) {
  uint8_t* p = static_cast<uint8_t*>(self);
  std::memcpy(p + 0x150U, &a, 4U);
  std::memcpy(p + 0x154U, &b, 4U);
}

// 0x0057a900 FUN_0057a900 (CL_Math_ISqrt_0057a900)
// @verified: emu_ab
// @vita: no
extern "C" int32_t CL_CDECL CL_Math_ISqrt_0057a900(int32_t n) {
  int32_t x = 1;
  if (n > 0x40000000) {
    return 0x8000;
  }
  if (n > 1) {
    do {
      x *= 2;
    } while (x * x < n);
  }
  if (n == 0) {
    return 0;
  }
  x = (x * x + n) / (x * 2);
  if (x >= 0) {
    x = (x * x + n) / (x * 2);
    if (x >= 0) {
      x = (x * x + n) / (x * 2);
    }
  }
  return x;
}

// 0x0057aba0 FUN_0057aba0 (CL_Wcs_Copy_0057aba0)
// @verified: emu_ab
// @vita: no
extern "C" int16_t* CL_CDECL CL_Wcs_Copy_0057aba0(int16_t* dst, const int16_t* src) {
  int16_t* ret = dst;
  int16_t ch = *src;
  *dst = ch;
  while (ch != 0) {
    ++src;
    ++dst;
    ch = *src;
    *dst = ch;
  }
  return ret;
}

// 0x0057abe0 FUN_0057abe0 (CL_Wcs_CopyN_0057abe0)
// @verified: emu_ab
// @vita: no
extern "C" int16_t* CL_CDECL CL_Wcs_CopyN_0057abe0(
    int16_t* dst, const int16_t* src, int32_t max_chars) {
  int16_t* ret = dst;
  if (max_chars != 0) {
    max_chars -= 1;
    if (max_chars != 0) {
      while (true) {
        const int16_t ch = *src++;
        *dst++ = ch;
        if (ch == 0) {
          break;
        }
        max_chars -= 1;
        if (max_chars == 0) {
          *dst = 0;
          return ret;
        }
      }
      if (max_chars != 0) {
        return ret;
      }
    }
    *dst = 0;
  }
  return ret;
}

// 0x0057ac30 FUN_0057ac30 (CL_Wcs_Cmp_0057ac30)
// @verified: emu_ab
// @vita: no
extern "C" int32_t CL_CDECL CL_Wcs_Cmp_0057ac30(const uint16_t* a, const uint16_t* b) {
  uint16_t ca = *a;
  uint16_t cb = *b;
  if (ca == cb) {
    do {
      ++a;
      if (ca == 0U || (++b, cb == 0U)) {
        return 0;
      }
      ca = *a;
      cb = *b;
    } while (ca == cb);
  }
  return static_cast<int32_t>(static_cast<uint32_t>(ca) - static_cast<uint32_t>(cb));
}

// 0x0057ac80 FUN_0057ac80 (CL_Wcs_Len_0057ac80)
// @verified: emu_ab
// @vita: no
extern "C" int32_t CL_CDECL CL_Wcs_Len_0057ac80(const int16_t* s) {
  int32_t len = 0;
  while (*s != 0) {
    ++s;
    ++len;
  }
  return len;
}

// 0x0057b2f0 FUN_0057b2f0 (CL_BaseList_Init_0057b2f0)
// @verified: emu_ab
// @vita: no
extern "C" void CL_CDECL CL_BaseList_Init_0057b2f0(void* self) {
  uint8_t* p = static_cast<uint8_t*>(self);
  std::memset(p, 0, 24U);
  const uint32_t ten = 10U;
  std::memcpy(p + 0x0cU, &ten, 4U);
}

// 0x0057b3b0 FUN_0057b3b0 (CL_BaseList_GetHead_0057b3b0)
// @verified: emu_ab
// @vita: no
extern "C" uint32_t CL_CDECL CL_BaseList_GetHead_0057b3b0(const void* self) {
  uint32_t v = 0U;
  std::memcpy(&v, self, 4U);
  return v;
}

// 0x0057b3c0 FUN_0057b3c0 (CL_BaseList_Next_0057b3c0)
// @verified: emu_ab
// @vita: no
extern "C" uint32_t CL_CDECL CL_BaseList_Next_0057b3c0(uint32_t* pos_inout) {
  const uint32_t node_h = *pos_inout;
  if (node_h == 0U) {
    return 0U;
  }
  const uint8_t* node = cl_ptr32_decode<const uint8_t>(node_h);
  uint32_t next_h = 0U;
  uint32_t data = 0U;
  std::memcpy(&next_h, node + 0x04U, 4U);
  std::memcpy(&data, node + 0x08U, 4U);
  *pos_inout = next_h;
  return data;
}

// 0x0057b3e0 FUN_0057b3e0 (CL_BaseList_GetNodeData_0057b3e0)
// @verified: emu_ab
// @vita: no
extern "C" uint32_t CL_CDECL CL_BaseList_GetNodeData_0057b3e0(const void* node) {
  if (node == nullptr) { // 0x57b3e4: test %eax,%eax; jne 0x57b3eb
    return 0U;
  }
  uint32_t data = 0U;
  std::memcpy(&data, static_cast<const uint8_t*>(node) + 0x08U, 4U);
  return data;
}

// 0x0057b610 FUN_0057b610 (CL_MediaType_Init_0057b610)
// @verified: emu_ab
// @vita: no
extern "C" void CL_CDECL CL_MediaType_Init_0057b610(void* self) {
  uint8_t* p = static_cast<uint8_t*>(self);
  std::memset(p, 0, 0x48U);
  const uint32_t one = 1U;
  std::memcpy(p + 0x20U, &one, 4U);
  std::memcpy(p + 0x28U, &one, 4U);
}
#endif  // !defined(CL_VITA)

// ============================================================================
// Batch 16 (7 pure D3DX8 struct/2x2-boxfilter funcs: 0x00511446..0x00517fc8)
// ============================================================================

// 0x00511446 FUN_00511446 (CL_D3DX_CopyDesc60_00511446)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_D3DX_CopyDesc60_00511446(const void* self, void* dst) {
  if (dst == nullptr) { // 0x51144b: test %edi,%edi; jne 0x511456
    return 0x8876086cU;
  }
  std::memcpy(dst, static_cast<const uint8_t*>(self) + 0x0cU, 0x3cU);
  return 0U;
}

// 0x00512020 FUN_00512020 (CL_D3DX_FileMap_Init_00512020)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3DX_FileMap_Init_00512020(void* self) {
  uint8_t* p = static_cast<uint8_t*>(self);
  const uint32_t inv = 0xffffffffU;
  const uint32_t zero = 0U;
  std::memcpy(p + 0x00U, &inv, 4U);
  std::memcpy(p + 0x04U, &inv, 4U);
  std::memcpy(p + 0x08U, &zero, 4U);
  std::memcpy(p + 0x0cU, &zero, 4U);
}

// 0x00514ed7 FUN_00514ed7 (CL_D3DX_Codec_Reset_00514ed7)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3DX_Codec_Reset_00514ed7(void* self) {
  uint8_t* p = static_cast<uint8_t*>(self);
  const uint32_t zero = 0U;
  std::memcpy(p + 0x00U, &zero, 4U);
  std::memcpy(p + 0x04U, &zero, 4U);
  std::memcpy(p + 0x08U, &zero, 4U);
  std::memcpy(p + 0x38U, &zero, 4U);
  std::memcpy(p + 0x3cU, &zero, 4U);
  std::memcpy(p + 0x4cU, &zero, 4U);
  std::memcpy(p + 0x50U, &zero, 4U);
}

// 0x00516ba2 FUN_00516ba2 (CL_D3DX_BltPair_Init_00516ba2)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3DX_BltPair_Init_00516ba2(void* self) {
  std::memset(self, 0, 8U);
}

// 0x00517dee FUN_00517dee (CL_D3DX_BoxFilter2x2_R3G3B2_00517dee)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_D3DX_BoxFilter2x2_R3G3B2_00517dee(void* self) {
  const uint8_t* sp = static_cast<const uint8_t*>(self);
  uint32_t src_obj_h = 0U;
  uint32_t dst_obj_h = 0U;
  std::memcpy(&src_obj_h, sp + 0x00U, 4U);
  std::memcpy(&dst_obj_h, sp + 0x04U, 4U);
  const uint8_t* src_obj = cl_ptr32_decode<const uint8_t>(src_obj_h);
  const uint8_t* dst_obj = cl_ptr32_decode<const uint8_t>(dst_obj_h);
  uint32_t dst_buf_h = 0U;
  uint32_t src_buf_h = 0U;
  int32_t src_pitch = 0;
  int32_t dst_pitch = 0;
  int32_t src_w = 0;
  int32_t src_h = 0;
  std::memcpy(&dst_buf_h, dst_obj + 0x18U, 4U);
  std::memcpy(&src_buf_h, src_obj + 0x18U, 4U);
  std::memcpy(&src_pitch, src_obj + 0x1050U, 4U);
  std::memcpy(&dst_pitch, dst_obj + 0x1050U, 4U);
  std::memcpy(&src_w, src_obj + 0x1058U, 4U);
  std::memcpy(&src_h, src_obj + 0x105cU, 4U);
  uint8_t* dst_row = cl_ptr32_decode<uint8_t>(dst_buf_h);
  const uint8_t* src_row = cl_ptr32_decode<const uint8_t>(src_buf_h);
  const uint8_t* src_end = src_row + src_h * src_pitch;
  for (; src_row < src_end; src_row += src_pitch * 2) {
    const uint8_t* row1 = src_row + src_pitch;
    uint8_t* d = dst_row;
    for (const uint8_t* s = src_row; s < src_row + src_w; s += 2) {
      const uint32_t b0 = s[0];
      const uint32_t b1 = s[1];
      const uint32_t b2 = row1[0];
      const uint32_t b3 = row1[1];
      row1 += 2;
      const uint32_t g = (((b3 & 0x1cU) + (b0 & 0x1cU) + (b2 & 0x1cU) + 8U + (b1 & 0x1cU)) >> 2U);
      const uint32_t rb = (((b3 & 0xe3U) + (b0 & 0xe3U) + (b2 & 0xe3U) + 0x42U + (b1 & 0xe3U)) >> 2U);
      *d++ = static_cast<uint8_t>((g & 0x1cU) | (rb & 0xe3U));
    }
    dst_row += dst_pitch;
  }
  return 0U;
}

// 0x00517f2d FUN_00517f2d (CL_D3DX_BoxFilter2x2_8bit_00517f2d)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_D3DX_BoxFilter2x2_8bit_00517f2d(void* self) {
  const uint8_t* sp = static_cast<const uint8_t*>(self);
  uint32_t src_obj_h = 0U;
  uint32_t dst_obj_h = 0U;
  std::memcpy(&src_obj_h, sp + 0x00U, 4U);
  std::memcpy(&dst_obj_h, sp + 0x04U, 4U);
  const uint8_t* src_obj = cl_ptr32_decode<const uint8_t>(src_obj_h);
  const uint8_t* dst_obj = cl_ptr32_decode<const uint8_t>(dst_obj_h);
  uint32_t dst_buf_h = 0U;
  uint32_t src_buf_h = 0U;
  int32_t src_pitch = 0;
  int32_t dst_pitch = 0;
  int32_t src_w = 0;
  int32_t src_h = 0;
  std::memcpy(&dst_buf_h, dst_obj + 0x18U, 4U);
  std::memcpy(&src_buf_h, src_obj + 0x18U, 4U);
  std::memcpy(&src_pitch, src_obj + 0x1050U, 4U);
  std::memcpy(&dst_pitch, dst_obj + 0x1050U, 4U);
  std::memcpy(&src_w, src_obj + 0x1058U, 4U);
  std::memcpy(&src_h, src_obj + 0x105cU, 4U);
  uint8_t* dst_row = cl_ptr32_decode<uint8_t>(dst_buf_h);
  const uint8_t* src_row = cl_ptr32_decode<const uint8_t>(src_buf_h);
  const uint8_t* src_end = src_row + src_h * src_pitch;
  for (; src_row < src_end; src_row += src_pitch * 2) {
    const uint8_t* row1 = src_row + src_pitch;
    uint8_t* d = dst_row;
    for (const uint8_t* s = src_row; s < src_row + src_w; s += 2) {
      *d++ = static_cast<uint8_t>(
          (static_cast<uint32_t>(row1[1]) + static_cast<uint32_t>(s[1]) +
           static_cast<uint32_t>(row1[0]) + 2U + static_cast<uint32_t>(s[0])) >> 2U);
      row1 += 2;
    }
    dst_row += dst_pitch;
  }
  return 0U;
}

// 0x00517fc8 FUN_00517fc8 (CL_D3DX_BoxFilter2x2_A8R3G3B2_00517fc8)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_D3DX_BoxFilter2x2_A8R3G3B2_00517fc8(void* self) {
  const uint8_t* sp = static_cast<const uint8_t*>(self);
  uint32_t src_obj_h = 0U;
  uint32_t dst_obj_h = 0U;
  std::memcpy(&src_obj_h, sp + 0x00U, 4U);
  std::memcpy(&dst_obj_h, sp + 0x04U, 4U);
  const uint8_t* src_obj = cl_ptr32_decode<const uint8_t>(src_obj_h);
  const uint8_t* dst_obj = cl_ptr32_decode<const uint8_t>(dst_obj_h);
  uint32_t dst_buf_h = 0U;
  uint32_t src_buf_h = 0U;
  int32_t src_pitch = 0;
  int32_t dst_pitch = 0;
  int32_t src_w = 0;
  int32_t src_h = 0;
  std::memcpy(&dst_buf_h, dst_obj + 0x18U, 4U);
  std::memcpy(&src_buf_h, src_obj + 0x18U, 4U);
  std::memcpy(&src_pitch, src_obj + 0x1050U, 4U);
  std::memcpy(&dst_pitch, dst_obj + 0x1050U, 4U);
  std::memcpy(&src_w, src_obj + 0x1058U, 4U);
  std::memcpy(&src_h, src_obj + 0x105cU, 4U);
  uint8_t* dst_row = cl_ptr32_decode<uint8_t>(dst_buf_h);
  const uint8_t* src_row = cl_ptr32_decode<const uint8_t>(src_buf_h);
  const uint8_t* src_end = src_row + src_h * src_pitch;
  for (; src_row < src_end; src_row += src_pitch * 2) {
    const uint16_t* r0 = reinterpret_cast<const uint16_t*>(src_row);
    const uint16_t* r1 = reinterpret_cast<const uint16_t*>(src_row + src_pitch);
    uint16_t* d = reinterpret_cast<uint16_t*>(dst_row);
    for (const uint16_t* s = r0; s < r0 + src_w; s += 2) {
      const uint32_t u0 = s[0];
      const uint32_t u1 = s[1];
      const uint32_t u2 = r1[0];
      const uint32_t u3 = r1[1];
      r1 += 2;
      const uint32_t lo =
          (((u3 & 0xe3U) + (u0 & 0xe3U) + (u2 & 0xe3U) + 0x42U + (u1 & 0xe3U)) >> 2U);
      const uint32_t hi =
          (((u3 & 0xff1cU) + (u0 & 0xff1cU) + (u2 & 0xff1cU) + 0x208U + (u1 & 0xff1cU)) >> 2U);
      *d++ = static_cast<uint16_t>((lo & 0xe3U) | (hi & 0xff1cU));
    }
    dst_row += dst_pitch;
  }
  return 0U;
}

// ============================================================================
// Batch 17 (6 more D3DX8 2x2 box-filter downsamplers: 0x00517642..0x00518381)
// ============================================================================

// 0x00517642 FUN_00517642 (CL_D3DX_BoxFilter2x2_X8R8G8B8_00517642)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_D3DX_BoxFilter2x2_X8R8G8B8_00517642(
    void* dst, const void* src, int32_t src_w, uint32_t src_h, int32_t src_pitch,
    int32_t dst_pitch) {
  uint8_t* dst_row = static_cast<uint8_t*>(dst);
  const uint8_t* src_row = static_cast<const uint8_t*>(src);
  const uint8_t* src_end = src_row + src_h * static_cast<uint32_t>(src_pitch);
  for (; src_row < src_end; src_row += src_pitch * 2) {
    const uint32_t* r0 = reinterpret_cast<const uint32_t*>(src_row);
    const uint32_t* r1 = reinterpret_cast<const uint32_t*>(src_row + src_pitch);
    uint32_t* d = reinterpret_cast<uint32_t*>(dst_row);
    for (int32_t x = 0; x < src_w; x += 2) {
      const uint32_t p0 = r0[x];
      const uint32_t p1 = r0[x + 1];
      const uint32_t p2 = r1[x];
      const uint32_t p3 = r1[x + 1];
      const uint32_t rb =
          ((p0 & 0x00ff00ffU) + (p2 & 0x00ff00ffU) + (p3 & 0x00ff00ffU) + 0x00020002U +
           (p1 & 0x00ff00ffU)) & 0x03fc03fcU;
      const uint32_t g =
          ((p0 & 0x0000ff00U) + (p2 & 0x0000ff00U) + (p3 & 0x0000ff00U) + 0x00000200U +
           (p1 & 0x0000ff00U)) & 0x0003fc00U;
      *d++ = (rb | g) >> 2U;
    }
    dst_row += dst_pitch;
  }
  return 0U;
}

// 0x005178d8 FUN_005178d8 (CL_D3DX_BoxFilter2x2_R5G6B5_005178d8)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_D3DX_BoxFilter2x2_R5G6B5_005178d8(void* self) {
  const uint8_t* sp = static_cast<const uint8_t*>(self);
  uint32_t src_obj_h = 0U;
  uint32_t dst_obj_h = 0U;
  std::memcpy(&src_obj_h, sp + 0x00U, 4U);
  std::memcpy(&dst_obj_h, sp + 0x04U, 4U);
  const uint8_t* src_obj = cl_ptr32_decode<const uint8_t>(src_obj_h);
  const uint8_t* dst_obj = cl_ptr32_decode<const uint8_t>(dst_obj_h);
  uint32_t dst_buf_h = 0U;
  uint32_t src_buf_h = 0U;
  int32_t src_pitch = 0;
  int32_t dst_pitch = 0;
  int32_t src_w = 0;
  int32_t src_h = 0;
  std::memcpy(&dst_buf_h, dst_obj + 0x18U, 4U);
  std::memcpy(&src_buf_h, src_obj + 0x18U, 4U);
  std::memcpy(&src_pitch, src_obj + 0x1050U, 4U);
  std::memcpy(&dst_pitch, dst_obj + 0x1050U, 4U);
  std::memcpy(&src_w, src_obj + 0x1058U, 4U);
  std::memcpy(&src_h, src_obj + 0x105cU, 4U);
  uint8_t* dst_row = cl_ptr32_decode<uint8_t>(dst_buf_h);
  const uint8_t* src_row = cl_ptr32_decode<const uint8_t>(src_buf_h);
  const uint8_t* src_end = src_row + src_h * src_pitch;
  for (; src_row < src_end; src_row += src_pitch * 2) {
    const uint16_t* r0 = reinterpret_cast<const uint16_t*>(src_row);
    const uint16_t* r1 = reinterpret_cast<const uint16_t*>(src_row + src_pitch);
    uint16_t* d = reinterpret_cast<uint16_t*>(dst_row);
    for (const uint16_t* s = r0; s < r0 + src_w; s += 2) {
      const uint32_t u0 = s[0];
      const uint32_t u1 = s[1];
      const uint32_t u2 = r1[0];
      const uint32_t u3 = r1[1];
      r1 += 2;
      const uint32_t rb =
          (((u3 & 0xf81fU) + (u0 & 0xf81fU) + (u2 & 0xf81fU) + 0x1002U + (u1 & 0xf81fU)) >> 2U);
      const uint32_t g =
          (((u3 & 0x07e0U) + (u0 & 0x07e0U) + (u2 & 0x07e0U) + 0x0040U + (u1 & 0x07e0U)) >> 2U);
      *d++ = static_cast<uint16_t>((rb & 0xf81fU) | (g & 0x07e0U));
    }
    dst_row += dst_pitch;
  }
  return 0U;
}

// 0x00517a28 FUN_00517a28 (CL_D3DX_BoxFilter2x2_X1R5G5B5_00517a28)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_D3DX_BoxFilter2x2_X1R5G5B5_00517a28(void* self) {
  const uint8_t* sp = static_cast<const uint8_t*>(self);
  uint32_t src_obj_h = 0U;
  uint32_t dst_obj_h = 0U;
  std::memcpy(&src_obj_h, sp + 0x00U, 4U);
  std::memcpy(&dst_obj_h, sp + 0x04U, 4U);
  const uint8_t* src_obj = cl_ptr32_decode<const uint8_t>(src_obj_h);
  const uint8_t* dst_obj = cl_ptr32_decode<const uint8_t>(dst_obj_h);
  uint32_t dst_buf_h = 0U;
  uint32_t src_buf_h = 0U;
  int32_t src_pitch = 0;
  int32_t dst_pitch = 0;
  int32_t src_w = 0;
  int32_t src_h = 0;
  std::memcpy(&dst_buf_h, dst_obj + 0x18U, 4U);
  std::memcpy(&src_buf_h, src_obj + 0x18U, 4U);
  std::memcpy(&src_pitch, src_obj + 0x1050U, 4U);
  std::memcpy(&dst_pitch, dst_obj + 0x1050U, 4U);
  std::memcpy(&src_w, src_obj + 0x1058U, 4U);
  std::memcpy(&src_h, src_obj + 0x105cU, 4U);
  uint8_t* dst_row = cl_ptr32_decode<uint8_t>(dst_buf_h);
  const uint8_t* src_row = cl_ptr32_decode<const uint8_t>(src_buf_h);
  const uint8_t* src_end = src_row + src_h * src_pitch;
  for (; src_row < src_end; src_row += src_pitch * 2) {
    const uint16_t* r0 = reinterpret_cast<const uint16_t*>(src_row);
    const uint16_t* r1 = reinterpret_cast<const uint16_t*>(src_row + src_pitch);
    uint16_t* d = reinterpret_cast<uint16_t*>(dst_row);
    for (const uint16_t* s = r0; s < r0 + src_w; s += 2) {
      const uint32_t u0 = s[0];
      const uint32_t u1 = s[1];
      const uint32_t u2 = r1[0];
      const uint32_t u3 = r1[1];
      r1 += 2;
      const uint32_t g =
          (((u3 & 0x03e0U) + (u0 & 0x03e0U) + (u2 & 0x03e0U) + 0x0040U + (u1 & 0x03e0U)) >> 2U);
      const uint32_t rb =
          (((u3 & 0x7c1fU) + (u0 & 0x7c1fU) + (u2 & 0x7c1fU) + 0x0802U + (u1 & 0x7c1fU)) >> 2U);
      *d++ = static_cast<uint16_t>((g & 0x03e0U) | (rb & 0x7c1fU));
    }
    dst_row += dst_pitch;
  }
  return 0U;
}

// 0x00518114 FUN_00518114 (CL_D3DX_BoxFilter2x2_X4R4G4B4_00518114)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_D3DX_BoxFilter2x2_X4R4G4B4_00518114(void* self) {
  const uint8_t* sp = static_cast<const uint8_t*>(self);
  uint32_t src_obj_h = 0U;
  uint32_t dst_obj_h = 0U;
  std::memcpy(&src_obj_h, sp + 0x00U, 4U);
  std::memcpy(&dst_obj_h, sp + 0x04U, 4U);
  const uint8_t* src_obj = cl_ptr32_decode<const uint8_t>(src_obj_h);
  const uint8_t* dst_obj = cl_ptr32_decode<const uint8_t>(dst_obj_h);
  uint32_t dst_buf_h = 0U;
  uint32_t src_buf_h = 0U;
  int32_t src_pitch = 0;
  int32_t dst_pitch = 0;
  int32_t src_w = 0;
  int32_t src_h = 0;
  std::memcpy(&dst_buf_h, dst_obj + 0x18U, 4U);
  std::memcpy(&src_buf_h, src_obj + 0x18U, 4U);
  std::memcpy(&src_pitch, src_obj + 0x1050U, 4U);
  std::memcpy(&dst_pitch, dst_obj + 0x1050U, 4U);
  std::memcpy(&src_w, src_obj + 0x1058U, 4U);
  std::memcpy(&src_h, src_obj + 0x105cU, 4U);
  uint8_t* dst_row = cl_ptr32_decode<uint8_t>(dst_buf_h);
  const uint8_t* src_row = cl_ptr32_decode<const uint8_t>(src_buf_h);
  const uint8_t* src_end = src_row + src_h * src_pitch;
  for (; src_row < src_end; src_row += src_pitch * 2) {
    const uint16_t* r0 = reinterpret_cast<const uint16_t*>(src_row);
    const uint16_t* r1 = reinterpret_cast<const uint16_t*>(src_row + src_pitch);
    uint16_t* d = reinterpret_cast<uint16_t*>(dst_row);
    for (const uint16_t* s = r0; s < r0 + src_w; s += 2) {
      const uint32_t u0 = s[0];
      const uint32_t u1 = s[1];
      const uint32_t u2 = r1[0];
      const uint32_t u3 = r1[1];
      r1 += 2;
      const uint32_t g =
          (((u3 & 0x00f0U) + (u0 & 0x00f0U) + (u2 & 0x00f0U) + 0x0020U + (u1 & 0x00f0U)) >> 2U);
      const uint32_t rb =
          (((u3 & 0x0f0fU) + (u0 & 0x0f0fU) + (u2 & 0x0f0fU) + 0x0202U + (u1 & 0x0f0fU)) >> 2U);
      *d++ = static_cast<uint16_t>((g & 0x00f0U) | (rb & 0x0f0fU));
    }
    dst_row += dst_pitch;
  }
  return 0U;
}

// 0x00518235 FUN_00518235 (CL_D3DX_BoxFilter2x2_A8L8_00518235)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_D3DX_BoxFilter2x2_A8L8_00518235(void* self) {
  const uint8_t* sp = static_cast<const uint8_t*>(self);
  uint32_t src_obj_h = 0U;
  uint32_t dst_obj_h = 0U;
  std::memcpy(&src_obj_h, sp + 0x00U, 4U);
  std::memcpy(&dst_obj_h, sp + 0x04U, 4U);
  const uint8_t* src_obj = cl_ptr32_decode<const uint8_t>(src_obj_h);
  const uint8_t* dst_obj = cl_ptr32_decode<const uint8_t>(dst_obj_h);
  uint32_t dst_buf_h = 0U;
  uint32_t src_buf_h = 0U;
  int32_t src_pitch = 0;
  int32_t dst_pitch = 0;
  int32_t src_w = 0;
  int32_t src_h = 0;
  std::memcpy(&dst_buf_h, dst_obj + 0x18U, 4U);
  std::memcpy(&src_buf_h, src_obj + 0x18U, 4U);
  std::memcpy(&src_pitch, src_obj + 0x1050U, 4U);
  std::memcpy(&dst_pitch, dst_obj + 0x1050U, 4U);
  std::memcpy(&src_w, src_obj + 0x1058U, 4U);
  std::memcpy(&src_h, src_obj + 0x105cU, 4U);
  uint8_t* dst_row = cl_ptr32_decode<uint8_t>(dst_buf_h);
  const uint8_t* src_row = cl_ptr32_decode<const uint8_t>(src_buf_h);
  const uint8_t* src_end = src_row + src_h * src_pitch;
  for (; src_row < src_end; src_row += src_pitch * 2) {
    const uint16_t* r0 = reinterpret_cast<const uint16_t*>(src_row);
    const uint16_t* r1 = reinterpret_cast<const uint16_t*>(src_row + src_pitch);
    uint16_t* d = reinterpret_cast<uint16_t*>(dst_row);
    for (const uint16_t* s = r0; s < r0 + src_w; s += 2) {
      const uint32_t u0 = s[0];
      const uint32_t u1 = s[1];
      const uint32_t u2 = r1[0];
      const uint32_t u3 = r1[1];
      r1 += 2;
      const uint32_t lo =
          (((u3 & 0x00ffU) + (u0 & 0x00ffU) + (u2 & 0x00ffU) + 2U + (u1 & 0x00ffU)) >> 2U);
      const uint32_t hi =
          (((u3 & 0xff00U) + (u0 & 0xff00U) + (u2 & 0xff00U) + 0x0200U + (u1 & 0xff00U)) >> 2U);
      *d++ = static_cast<uint16_t>((lo & 0x00ffU) | (hi & 0xff00U));
    }
    dst_row += dst_pitch;
  }
  return 0U;
}

// 0x00518381 FUN_00518381 (CL_D3DX_BoxFilter2x2_A4L4_00518381)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_D3DX_BoxFilter2x2_A4L4_00518381(void* self) {
  const uint8_t* sp = static_cast<const uint8_t*>(self);
  uint32_t src_obj_h = 0U;
  uint32_t dst_obj_h = 0U;
  std::memcpy(&src_obj_h, sp + 0x00U, 4U);
  std::memcpy(&dst_obj_h, sp + 0x04U, 4U);
  const uint8_t* src_obj = cl_ptr32_decode<const uint8_t>(src_obj_h);
  const uint8_t* dst_obj = cl_ptr32_decode<const uint8_t>(dst_obj_h);
  uint32_t dst_buf_h = 0U;
  uint32_t src_buf_h = 0U;
  int32_t src_pitch = 0;
  int32_t dst_pitch = 0;
  int32_t src_w = 0;
  int32_t src_h = 0;
  std::memcpy(&dst_buf_h, dst_obj + 0x18U, 4U);
  std::memcpy(&src_buf_h, src_obj + 0x18U, 4U);
  std::memcpy(&src_pitch, src_obj + 0x1050U, 4U);
  std::memcpy(&dst_pitch, dst_obj + 0x1050U, 4U);
  std::memcpy(&src_w, src_obj + 0x1058U, 4U);
  std::memcpy(&src_h, src_obj + 0x105cU, 4U);
  uint8_t* dst_row = cl_ptr32_decode<uint8_t>(dst_buf_h);
  const uint8_t* src_row = cl_ptr32_decode<const uint8_t>(src_buf_h);
  const uint8_t* src_end = src_row + src_h * src_pitch;
  for (; src_row < src_end; src_row += src_pitch * 2) {
    const uint8_t* row1 = src_row + src_pitch;
    uint8_t* d = dst_row;
    for (const uint8_t* s = src_row; s < src_row + src_w; s += 2) {
      const uint32_t b0 = s[0];
      const uint32_t b1 = s[1];
      const uint32_t b2 = row1[0];
      const uint32_t b3 = row1[1];
      row1 += 2;
      const uint32_t lo = (((b3 & 0x0fU) + (b0 & 0x0fU) + (b2 & 0x0fU) + 2U + (b1 & 0x0fU)) >> 2U);
      const uint32_t hi =
          (((b3 & 0xf0U) + (b0 & 0xf0U) + (b2 & 0xf0U) + 0x20U + (b1 & 0xf0U)) >> 2U);
      *d++ = static_cast<uint8_t>((lo & 0x0fU) | (hi & 0xf0U));
    }
    dst_row += dst_pitch;
  }
  return 0U;
}

// ============================================================================
// Batch 18 (16 pure D3DX8 / Mat4MulTranspose / libpng funcs: 0x0051a4e0..0x0052402b)
// ============================================================================

// 0x0051a4e0 FUN_0051a4e0 (CL_D3DX_ClearPtr0_0051a4e0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3DX_ClearPtr0_0051a4e0(void* self) {
  const uint32_t zero = 0U;
  std::memcpy(self, &zero, 4U);
}

// 0x0051b7ed FUN_0051b7ed (CL_D3DX_ApplyColorKey_0051b7ed)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3DX_ApplyColorKey_0051b7ed(const void* self, float* row_rgba) {
  const uint8_t* p = static_cast<const uint8_t*>(self);
  int32_t width = 0;
  float key[4] = {};
  std::memcpy(&width, p + 0x1058U, 4U);
  std::memcpy(key, p + 0x1cU, 16U);
  for (int32_t i = 0; i < width; ++i) {
    float* px = row_rgba + i * 4;
    if (px[0] == key[0] && px[1] == key[1] && px[2] == key[2] && px[3] == key[3]) {
      px[3] = 0.0f;
      px[2] = 0.0f;
      px[1] = 0.0f;
      px[0] = 0.0f;
    }
  }
}

// 0x0051ffea FUN_0051ffea (CL_D3DX_Sprite_Init_0051ffea)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3DX_Sprite_Init_0051ffea(void* self) {
  uint32_t* p = static_cast<uint32_t*>(self);
  p[0] = 1U;
  p[1] = 0U;
  p[3] = 0U;
  p[2] = 0U;
  for (int32_t i = 0; i < 8; ++i) {
    p[4 + i] = 0U;
    p[12 + i] = 0U;
  }
  p[0x18] = 0U;
  p[0x19] = 0U;
  p[0x1a] = 0U;
  p[0x26] = 0U;
  p[0x27] = 0U;
  p[0x2a] = 0U;
  p[0x1b] = 0U;
  p[0x2b] = 0U;
}

// 0x00520a34 FUN_00520a34 (CL_D3DX_Rect_Clear_00520a34)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3DX_Rect_Clear_00520a34(void* self) {
  std::memset(self, 0, 16U);
}

// 0x00520ac0 FUN_00520ac0 (CL_D3DX_TakeErr0C_00520ac0)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_D3DX_TakeErr0C_00520ac0(void* self) {
  uint8_t* p = static_cast<uint8_t*>(self) + 0x0cU;
  uint32_t prev = 0U;
  const uint32_t zero = 0U;
  std::memcpy(&prev, p, 4U);
  std::memcpy(p, &zero, 4U);
  return prev;
}

// 0x00520ac8 FUN_00520ac8 (CL_D3DX_Stack_Init_00520ac8)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3DX_Stack_Init_00520ac8(void* self) {
  std::memset(self, 0, 20U);
}

// 0x00520bbf FUN_00520bbf (CL_D3DX_Stack_Pop_00520bbf)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_D3DX_Stack_Pop_00520bbf(void* self, uint32_t* out_val) {
  uint8_t* p = static_cast<uint8_t*>(self);
  int32_t count = 0;
  std::memcpy(&count, p + 0x04U, 4U);
  if (count == 0) {
    if (out_val != nullptr) { // 0x520bca: test %eax,%eax; je 0x520bd1
      *out_val = 0U;
    }
    const uint32_t err = 0x80004005U;
    std::memcpy(p + 0x0cU, &err, 4U);
    return err;
  }
  count -= 1;
  std::memcpy(p + 0x04U, &count, 4U);
  if (out_val != nullptr) { // 0x520be0: test %edx,%edx; je 0x520bee
    uint32_t arr_h = 0U;
    std::memcpy(&arr_h, p + 0x00U, 4U);
    const uint32_t* arr = cl_ptr32_decode<const uint32_t>(arr_h);
    *out_val = arr[count];
  }
  return 0U;
}

// 0x005216b9 FUN_005216b9 (CL_D3DX_Mat4MulTranspose_005216b9)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3DX_Mat4MulTranspose_005216b9(
    float* out, const float* a, const float* b) {
  float tmp[16];
  float* dst = (out == a || out == b) ? tmp : out;
  for (int32_t r = 0; r < 4; ++r) {
    const float a0 = a[r * 4 + 0];
    const float a1 = a[r * 4 + 1];
    const float a2 = a[r * 4 + 2];
    const float a3 = a[r * 4 + 3];
    for (int32_t c = 0; c < 4; ++c) {
      dst[c * 4 + r] = a3 * b[12 + c] + a2 * b[8 + c] + a1 * b[4 + c] + a0 * b[0 + c];
    }
  }
  if (dst != out) {
    std::memcpy(out, dst, 64U);
  }
}

// 0x0052338d FUN_0052338d (CL_Png_ResetReadState_0052338d)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Png_ResetReadState_0052338d(void* png_ptr) {
  uint8_t* p = static_cast<uint8_t*>(png_ptr);
  const uint32_t zero = 0U;
  std::memcpy(p + 0xc4U, &zero, 4U);
  std::memcpy(p + 0x7cU, &zero, 4U);
  std::memcpy(p + 0x178U, &zero, 4U);
  uint32_t sub_h = 0U;
  std::memcpy(&sub_h, p + 400U, 4U);
  uint8_t* sub = cl_ptr32_decode<uint8_t>(sub_h);
  sub[0x50U] = 0U;
  sub[0x51U] = 0U;
  std::memcpy(sub + 0x58U, &zero, 4U);
}

// 0x005235fb FUN_005235fb (CL_Png_SetErrorFn_005235fb)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Png_SetErrorFn_005235fb(
    void* png_ptr, uint32_t err_ptr, uint32_t err_fn, uint32_t warn_fn) {
  uint8_t* p = static_cast<uint8_t*>(png_ptr);
  std::memcpy(p + 0x48U, &err_ptr, 4U);
  std::memcpy(p + 0x40U, &err_fn, 4U);
  std::memcpy(p + 0x44U, &warn_fn, 4U);
}

// 0x00523ec0 FUN_00523ec0 (CL_Png_GetValid_00523ec0)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Png_GetValid_00523ec0(
    const void* png_ptr, const void* info_ptr, uint32_t flag) {
  if (png_ptr == nullptr || info_ptr == nullptr) { // 0x523ec0: cmpl $0x0,0x4(%esp); je 0x523ed7
    return 0U;
  }
  uint32_t valid = 0U;
  std::memcpy(&valid, static_cast<const uint8_t*>(info_ptr) + 0x08U, 4U);
  return valid & flag;
}

// 0x00523eda FUN_00523eda (CL_Png_GetRowbytes_00523eda)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Png_GetRowbytes_00523eda(
    const void* png_ptr, const void* info_ptr) {
  if (png_ptr == nullptr || info_ptr == nullptr) { // 0x523eda: cmpl $0x0,0x4(%esp); je 0x523eed
    return 0U;
  }
  uint32_t v = 0U;
  std::memcpy(&v, static_cast<const uint8_t*>(info_ptr) + 0x0cU, 4U);
  return v;
}

// 0x00523ef0 FUN_00523ef0 (CL_Png_GetChannels_00523ef0)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t CL_CDECL CL_Png_GetChannels_00523ef0(
    const void* png_ptr, const void* info_ptr) {
  if (png_ptr == nullptr || info_ptr == nullptr) { // 0x523ef0: cmpl $0x0,0x4(%esp); je 0x523f03
    return 0U;
  }
  return static_cast<const uint8_t*>(info_ptr)[0x1dU];
}

// 0x00523f06 FUN_00523f06 (CL_Png_GetGamma_00523f06)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Png_GetGamma_00523f06(
    const void* png_ptr, const void* info_ptr, double* out_gamma) {
  if (png_ptr == nullptr || info_ptr == nullptr || out_gamma == nullptr) { // 0x523f06: cmpl $0x0,0x4(%esp); je 0x523f2c
    return 0U;
  }
  const uint8_t* info = static_cast<const uint8_t*>(info_ptr);
  if ((info[0x08U] & 1U) == 0U) {
    return 0U;
  }
  float g = 0.0f;
  std::memcpy(&g, info + 0x28U, 4U);
  *out_gamma = static_cast<double>(g);
  return 1U;
}

// 0x00523f2f FUN_00523f2f (CL_Png_GetSrgb_00523f2f)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Png_GetSrgb_00523f2f(
    const void* png_ptr, const void* info_ptr, uint32_t* out_intent) {
  if (png_ptr == nullptr || info_ptr == nullptr || out_intent == nullptr) { // 0x523f2f: cmpl $0x0,0x4(%esp); je 0x523f57
    return 0U;
  }
  const uint8_t* info = static_cast<const uint8_t*>(info_ptr);
  uint32_t valid = 0U;
  std::memcpy(&valid, info + 0x08U, 4U);
  if ((valid & 0x800U) == 0U) {
    return 0U;
  }
  *out_intent = static_cast<uint32_t>(info[0x2cU]);
  return 0x800U;
}

// 0x0052402b FUN_0052402b (CL_Png_GetPlte_0052402b)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Png_GetPlte_0052402b(
    const void* png_ptr, const void* info_ptr, uint32_t* out_palette, uint32_t* out_num) {
  if (png_ptr == nullptr || info_ptr == nullptr || out_palette == nullptr) { // 0x52402b: cmpl $0x0,0x4(%esp); je 0x52405b
    return 0U;
  }
  const uint8_t* info = static_cast<const uint8_t*>(info_ptr);
  if ((info[0x08U] & 8U) == 0U) {
    return 0U;
  }
  uint32_t pal = 0U;
  uint16_t num = 0U;
  std::memcpy(&pal, info + 0x10U, 4U);
  std::memcpy(&num, info + 0x14U, 2U);
  *out_palette = pal;
  *out_num = static_cast<uint32_t>(num);
  return 8U;
}

// ============================================================================
// Batch 19 (16 pure libpng / D3DXVec2Transform funcs: 0x0052405e..0x005276d0)
// ============================================================================

// 0x0052405e FUN_0052405e (CL_Png_GetTrns_0052405e)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Png_GetTrns_0052405e(
    const void* png_ptr, const void* info_ptr, uint32_t* out_trans, uint32_t* out_num,
    uint32_t* out_values) {
  uint32_t ret = 0U;
  if (png_ptr != nullptr && info_ptr != nullptr) { // 0x524063: cmp %eax,0x8(%ebp); je 0x5240c3
    const uint8_t* info = static_cast<const uint8_t*>(info_ptr);
    if ((info[0x08U] & 0x10U) != 0U) {
      const uint32_t info_h = cl_ptr32_encode(info_ptr);
      if (info[0x19U] == 3U) {
        if (out_trans != nullptr) { // 0x52407e: test %edx,%edx; je 0x52408a
          std::memcpy(out_trans, info + 0x30U, 4U);
          ret = 0x10U;
        }
        if (out_values != nullptr) { // 0x52408d: test %edx,%edx; je 0x5240b3
          *out_values = info_h + 0x34U;
        }
      } else {
        if (out_values != nullptr) { // 0x52409d: test %edx,%edx; je 0x5240a9
          *out_values = info_h + 0x34U;
          ret = 0x10U;
        }
        if (out_trans != nullptr) { // 0x5240ac: test %edx,%edx; je 0x5240b3
          *out_trans = 0U;
        }
      }
      if (out_num != nullptr) { // 0x5240b6: test %edx,%edx; je 0x5240c3
        uint16_t num = 0U;
        std::memcpy(&num, info + 0x16U, 2U);
        *out_num = static_cast<uint32_t>(num);
        ret = 0x10U;
      }
    }
  }
  return ret;
}

// 0x005240c5 FUN_005240c5 (CL_Png_SetBgr_005240c5)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Png_SetBgr_005240c5(void* png_ptr) {
  uint8_t* p = static_cast<uint8_t*>(png_ptr) + 0x60U;
  uint32_t v = 0U;
  std::memcpy(&v, p, 4U);
  v |= 1U;
  std::memcpy(p, &v, 4U);
}

// 0x005240ce FUN_005240ce (CL_Png_SetStrip16_005240ce)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Png_SetStrip16_005240ce(void* png_ptr) {
  uint8_t* p = static_cast<uint8_t*>(png_ptr);
  if (p[0x117U] == 0x10U) {
    uint32_t v = 0U;
    std::memcpy(&v, p + 0x60U, 4U);
    v |= 0x10U;
    std::memcpy(p + 0x60U, &v, 4U);
  }
}

// 0x005240e0 FUN_005240e0 (CL_Png_SetPacking_005240e0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Png_SetPacking_005240e0(void* png_ptr) {
  uint8_t* p = static_cast<uint8_t*>(png_ptr);
  if (p[0x117U] < 8U) {
    uint32_t v = 0U;
    std::memcpy(&v, p + 0x60U, 4U);
    v |= 4U;
    std::memcpy(p + 0x60U, &v, 4U);
    p[0x118U] = 8U;
  }
}

// 0x005240f9 FUN_005240f9 (CL_Png_SetInterlaceHandling_005240f9)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Png_SetInterlaceHandling_005240f9(void* png_ptr) {
  uint8_t* p = static_cast<uint8_t*>(png_ptr);
  if (p[0x113U] == 0U) {
    return 1U;
  }
  uint32_t v = 0U;
  std::memcpy(&v, p + 0x60U, 4U);
  v |= 2U;
  std::memcpy(p + 0x60U, &v, 4U);
  return 7U;
}

// 0x00524112 FUN_00524112 (CL_Png_SetFiller_00524112)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Png_SetFiller_00524112(void* png_ptr, uint8_t filler, int32_t flags) {
  uint8_t* p = static_cast<uint8_t*>(png_ptr);
  p[0x61U] |= 0x80U;
  const uint16_t f16 = static_cast<uint16_t>(filler);
  std::memcpy(p + 0x11eU, &f16, 2U);
  if (flags == 1) {
    p[0x5cU] |= 0x80U;
  } else {
    p[0x5cU] &= 0x7fU;
  }
  if (p[0x116U] == 2U) {
    p[0x11bU] = 4U;
  }
  if (p[0x116U] == 0U && p[0x117U] > 7U) {
    p[0x11bU] = 2U;
  }
}

// 0x0052415f FUN_0052415f (CL_Png_DoSwap16_0052415f)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Png_DoSwap16_0052415f(const void* row_info, uint8_t* row) {
  const uint8_t* ri = static_cast<const uint8_t*>(row_info);
  if (ri[9] == 0x10U) {
    int32_t width = 0;
    std::memcpy(&width, ri, 4U);
    int32_t count = static_cast<int32_t>(ri[10]) * width;
    for (int32_t i = 0; i < count; ++i) {
      const uint8_t t = row[0];
      row[0] = row[1];
      row[1] = t;
      row += 2;
    }
  }
}

// 0x0052424b FUN_0052424b (CL_Png_SetGamma_0052424b)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Png_SetGamma_0052424b(
    void* png_ptr, double screen_gamma, double file_gamma) {
  uint8_t* p = static_cast<uint8_t*>(png_ptr);
  if (std::fabs(screen_gamma * file_gamma - 1.0) > 0.05) {
    p[0x61U] |= 0x20U;
  }
  const float fg = static_cast<float>(file_gamma);
  const float sg = static_cast<float>(screen_gamma);
  std::memcpy(p + 0x130U, &fg, 4U);
  std::memcpy(p + 0x134U, &sg, 4U);
}

// 0x00524281 FUN_00524281 (CL_Png_SetExpand_00524281)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Png_SetExpand_00524281(void* png_ptr) {
  static_cast<uint8_t*>(png_ptr)[0x61U] |= 0x10U;
}

// 0x005245fc FUN_005245fc (CL_Png_DoChop16_005245fc)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Png_DoChop16_005245fc(void* row_info, uint8_t* row) {
  uint8_t* ri = static_cast<uint8_t*>(row_info);
  if (ri[9] == 0x10U) {
    int32_t width = 0;
    std::memcpy(&width, ri, 4U);
    const int32_t count = static_cast<int32_t>(ri[10]) * width;
    uint8_t* src = row;
    uint8_t* dst = row;
    for (int32_t i = 0; i < count; ++i) {
      *dst++ = *src;
      src += 2;
    }
    ri[9] = 8U;
    ri[11] = static_cast<uint8_t>(ri[10] << 3U);
    std::memcpy(ri + 4U, &count, 4U);
  }
}

// 0x00525802 FUN_00525802 (CL_Png_SetInfoGamma_00525802)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Png_SetInfoGamma_00525802(
    const void* png_ptr, void* info_ptr, double gamma) {
  if (png_ptr != nullptr && info_ptr != nullptr) { // 0x525802: cmpl $0x0,0x4(%esp); je 0x52581c
    uint8_t* info = static_cast<uint8_t*>(info_ptr);
    uint32_t valid = 0U;
    std::memcpy(&valid, info + 0x08U, 4U);
    valid |= 1U;
    std::memcpy(info + 0x08U, &valid, 4U);
    const float g = static_cast<float>(gamma);
    std::memcpy(info + 0x28U, &g, 4U);
  }
}

// 0x005258be FUN_005258be (CL_Png_SetInfoPlte_005258be)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Png_SetInfoPlte_005258be(
    const void* png_ptr, void* info_ptr, uint32_t palette_h, uint16_t num_palette) {
  if (png_ptr != nullptr && info_ptr != nullptr) { // 0x5258be: cmpl $0x0,0x4(%esp); je 0x5258e1
    uint8_t* info = static_cast<uint8_t*>(info_ptr);
    uint32_t valid = 0U;
    std::memcpy(&valid, info + 0x08U, 4U);
    valid |= 8U;
    std::memcpy(info + 0x08U, &valid, 4U);
    std::memcpy(info + 0x10U, &palette_h, 4U);
    std::memcpy(info + 0x14U, &num_palette, 2U);
  }
}

// 0x005258e2 FUN_005258e2 (CL_Png_SetInfoSrgb_005258e2)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Png_SetInfoSrgb_005258e2(
    const void* png_ptr, void* info_ptr, uint8_t intent) {
  if (png_ptr != nullptr && info_ptr != nullptr) { // 0x5258e2: cmpl $0x0,0x4(%esp); je 0x5258fc
    uint8_t* info = static_cast<uint8_t*>(info_ptr);
    info[0x09U] |= 8U;
    info[0x2cU] = intent;
  }
}

// 0x00525936 FUN_00525936 (CL_Png_SetInfoTrns_00525936)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Png_SetInfoTrns_00525936(
    const void* png_ptr, void* info_ptr, uint32_t trans_h, int32_t num_trans,
    const void* trans_values) {
  if (png_ptr != nullptr && info_ptr != nullptr) { // 0x525939: cmpl $0x0,0x8(%ebp); je 0x52597b
    uint8_t* info = static_cast<uint8_t*>(info_ptr);
    if (trans_h != 0U) {
      std::memcpy(info + 0x30U, &trans_h, 4U);
    }
    if (trans_values != nullptr) { // 0x525954: test %esi,%esi; je 0x52596e
      std::memcpy(info + 0x34U, trans_values, 10U);
      if (num_trans == 0) {
        num_trans = 1;
      }
    }
    uint32_t valid = 0U;
    std::memcpy(&valid, info + 0x08U, 4U);
    valid |= 0x10U;
    std::memcpy(info + 0x08U, &valid, 4U);
    const uint16_t nt = static_cast<uint16_t>(num_trans);
    std::memcpy(info + 0x16U, &nt, 2U);
  }
}

// 0x00525adb FUN_00525adb (CL_D3DX_Clear64_00525adb)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3DX_Clear64_00525adb(uint32_t unused, void* dst) {
  (void)unused;
  std::memset(dst, 0, 64U);
}

// 0x005276d0 FUN_005276d0 (CL_D3DX_Vec2Transform_005276d0)
// @verified: emu_ab
// @vita: yes
extern "C" float* CL_CDECL CL_D3DX_Vec2Transform_005276d0(
    float* out, const float* v, const float* m) {
  const float x = v[0];
  const float y = v[1];
  const float m0 = m[0];
  const float m1 = m[1];
  const float m2 = m[2];
  const float m3 = m[3];
  const float m4 = m[4];
  const float m5 = m[5];
  const float m6 = m[6];
  const float m7 = m[7];
  const float m12 = m[12];
  const float m13 = m[13];
  const float m14 = m[14];
  const float m15 = m[15];
  out[0] = x * m0 + m12 + y * m4;
  out[1] = x * m1 + m13 + y * m5;
  out[2] = x * m2 + m14 + y * m6;
  out[3] = x * m3 + m15 + y * m7;
  return out;
}

// ============================================================================
// Batch 20 (12 pure libjpeg / libpng utility funcs: 0x0053012a..0x005348fb)
// ============================================================================

// 0x0053012a FUN_0053012a (CL_Jpeg_DivRoundUp_0053012a)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_Jpeg_DivRoundUp_0053012a(int32_t a, int32_t b) {
  return (a - 1 + b) / b;
}

// 0x0053013a FUN_0053013a (CL_Jpeg_RoundUp_0053013a)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_Jpeg_RoundUp_0053013a(int32_t a, int32_t b) {
  const int32_t t = a - 1 + b;
  return t - (t % b);
}

// 0x00530152 FUN_00530152 (CL_Jpeg_CopySampleRows_00530152)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Jpeg_CopySampleRows_00530152(
    const uint32_t* input_array, int32_t source_row, const uint32_t* output_array,
    int32_t dest_row, int32_t num_rows, uint32_t num_cols) {
  const uint32_t* in_p = input_array + source_row;
  const uint32_t* out_p = output_array + dest_row;
  for (int32_t r = num_rows; r > 0; --r) {
    const uint8_t* src = cl_ptr32_decode<const uint8_t>(*in_p++);
    uint8_t* dst = cl_ptr32_decode<uint8_t>(*out_p++);
    if (num_cols != 0U) {
      std::memcpy(dst, src, num_cols);
    }
  }
}

// 0x00530199 FUN_00530199 (CL_Jpeg_CopyBlockRow_00530199)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Jpeg_CopyBlockRow_00530199(
    const void* src, void* dst, uint32_t num_blocks) {
  const size_t nbytes = static_cast<size_t>(num_blocks & 0x1ffffffU) << 7U;
  if (nbytes != 0U) {
    std::memcpy(dst, src, nbytes);
  }
}

// 0x005301bb FUN_005301bb (CL_Jpeg_ZeroFar_005301bb)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Jpeg_ZeroFar_005301bb(void* dst, uint32_t nbytes) {
  if (nbytes != 0U) {
    std::memset(dst, 0, nbytes);
  }
}

// 0x00531d37 FUN_00531d37 (CL_Png_Memcpy_00531d37)
// @verified: emu_ab
// @vita: yes
extern "C" void* CL_CDECL CL_Png_Memcpy_00531d37(
    const void* png_ptr, void* dst, const void* src, uint32_t nbytes) {
  (void)png_ptr;
  if (nbytes != 0U) {
    std::memcpy(dst, src, nbytes);
  }
  return dst;
}

// 0x00531d5a FUN_00531d5a (CL_Png_Memset_00531d5a)
// @verified: emu_ab
// @vita: yes
extern "C" void* CL_CDECL CL_Png_Memset_00531d5a(
    const void* png_ptr, void* dst, uint8_t val, uint32_t nbytes) {
  (void)png_ptr;
  if (nbytes != 0U) {
    std::memset(dst, val, nbytes);
  }
  return dst;
}

// 0x00531d8b FUN_00531d8b (CL_Png_GetUint32BE_00531d8b)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Png_GetUint32BE_00531d8b(const uint8_t* buf) {
  return (static_cast<uint32_t>(buf[0]) << 24U) | (static_cast<uint32_t>(buf[1]) << 16U) |
         (static_cast<uint32_t>(buf[2]) << 8U) | static_cast<uint32_t>(buf[3]);
}

// 0x00533390 FUN_00533390 (CL_NoOp_00533390)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_NoOp_00533390(void) {}

// 0x005342ce FUN_005342ce (CL_Jpeg_RetArg3_005342ce)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Jpeg_RetArg3_005342ce(uint32_t a, uint32_t b, uint32_t c) {
  (void)a;
  (void)b;
  return c;
}

// 0x005342e7 FUN_005342e7 (CL_Jpeg_RetZero_005342e7)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Jpeg_RetZero_005342e7(void) {
  return 0U;
}

// 0x005348fb FUN_005348fb (CL_Jpeg_StartPassMain_005348fb)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Jpeg_StartPassMain_005348fb(void* cinfo) {
  const uint8_t* p = static_cast<const uint8_t*>(cinfo);
  uint32_t main_h = 0U;
  int32_t comps_in_scan = 0;
  std::memcpy(&main_h, p + 0x184U, 4U);
  std::memcpy(&comps_in_scan, p + 0x120U, 4U);
  uint8_t* main_ptr = cl_ptr32_decode<uint8_t>(main_h);
  if (comps_in_scan < 2) {
    uint32_t out_row = 0U;
    int32_t total_rows = 0;
    uint32_t comp_h = 0U;
    std::memcpy(&out_row, p + 0x80U, 4U);
    std::memcpy(&total_rows, p + 0x118U, 4U);
    std::memcpy(&comp_h, p + 0x124U, 4U);
    const uint8_t* comp = cl_ptr32_decode<const uint8_t>(comp_h);
    uint32_t rows = 0U;
    if (out_row < static_cast<uint32_t>(total_rows - 1)) {
      std::memcpy(&rows, comp + 0x0cU, 4U);
    } else {
      std::memcpy(&rows, comp + 0x48U, 4U);
    }
    std::memcpy(main_ptr + 0x1cU, &rows, 4U);
  } else {
    const uint32_t one = 1U;
    std::memcpy(main_ptr + 0x1cU, &one, 4U);
  }
  const uint32_t zero = 0U;
  std::memcpy(main_ptr + 0x14U, &zero, 4U);
  std::memcpy(main_ptr + 0x18U, &zero, 4U);
}

// ============================================================================
// Batch 21 (6 pure libjpeg upsampler / quantizer / idct_1x1 funcs: 0x0053700e..0x0053aa2d)
// ============================================================================

// 0x0053700e FUN_0053700e (CL_Jpeg_IntUpsample_0053700e)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Jpeg_IntUpsample_0053700e(
    const void* cinfo, const void* compptr, const uint32_t* input_data,
    const uint32_t* output_data_ptr) {
  const uint8_t* ci = static_cast<const uint8_t*>(cinfo);
  uint32_t upsample_h = 0U;
  int32_t comp_idx = 0;
  int32_t max_v_samp = 0;
  int32_t out_width = 0;
  std::memcpy(&upsample_h, ci + 0x19cU, 4U);
  std::memcpy(&comp_idx, static_cast<const uint8_t*>(compptr) + 4U, 4U);
  std::memcpy(&max_v_samp, ci + 0x110U, 4U);
  std::memcpy(&out_width, ci + 0x5cU, 4U);
  const uint8_t* up = cl_ptr32_decode<const uint8_t>(upsample_h) + comp_idx;
  const uint32_t h_expand = up[0x8cU];
  const uint32_t v_expand = up[0x96U];
  const uint32_t out_arr_h = *output_data_ptr;
  const uint32_t* out_rows = cl_ptr32_decode<const uint32_t>(out_arr_h);
  int32_t outrow = 0;
  int32_t inrow = 0;
  while (outrow < max_v_samp) {
    const uint8_t* inptr = cl_ptr32_decode<const uint8_t>(input_data[inrow]);
    uint8_t* outptr = cl_ptr32_decode<uint8_t>(out_rows[outrow]);
    uint8_t* outend = outptr + out_width;
    while (outptr < outend) {
      const uint8_t v = *inptr++;
      if (h_expand != 0U) {
        std::memset(outptr, v, h_expand);
        outptr += h_expand;
      }
    }
    if (v_expand > 1U) {
      CL_Jpeg_CopySampleRows_00530152(
          out_rows, outrow, out_rows, outrow + 1, static_cast<int32_t>(v_expand - 1U),
          static_cast<uint32_t>(out_width));
    }
    outrow += static_cast<int32_t>(v_expand);
    ++inrow;
  }
}

// 0x005370eb FUN_005370eb (CL_Jpeg_H2V1Upsample_005370eb)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Jpeg_H2V1Upsample_005370eb(
    const void* cinfo, const void* compptr, const uint32_t* input_data,
    const uint32_t* output_data_ptr) {
  (void)compptr;
  const uint8_t* ci = static_cast<const uint8_t*>(cinfo);
  int32_t max_v_samp = 0;
  int32_t out_width = 0;
  std::memcpy(&max_v_samp, ci + 0x110U, 4U);
  std::memcpy(&out_width, ci + 0x5cU, 4U);
  const uint32_t* out_rows = cl_ptr32_decode<const uint32_t>(*output_data_ptr);
  for (int32_t row = 0; row < max_v_samp; ++row) {
    const uint8_t* inptr = cl_ptr32_decode<const uint8_t>(input_data[row]);
    uint8_t* outptr = cl_ptr32_decode<uint8_t>(out_rows[row]);
    uint8_t* outend = outptr + out_width;
    for (; outptr < outend; outptr += 2) {
      const uint8_t v = *inptr++;
      outptr[0] = v;
      outptr[1] = v;
    }
  }
}

// 0x00537142 FUN_00537142 (CL_Jpeg_H2V2Upsample_00537142)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Jpeg_H2V2Upsample_00537142(
    const void* cinfo, const void* compptr, const uint32_t* input_data,
    const uint32_t* output_data_ptr) {
  (void)compptr;
  const uint8_t* ci = static_cast<const uint8_t*>(cinfo);
  int32_t max_v_samp = 0;
  int32_t out_width = 0;
  std::memcpy(&max_v_samp, ci + 0x110U, 4U);
  std::memcpy(&out_width, ci + 0x5cU, 4U);
  const uint32_t* out_rows = cl_ptr32_decode<const uint32_t>(*output_data_ptr);
  int32_t inrow = 0;
  for (int32_t outrow = 0; outrow < max_v_samp; outrow += 2, ++inrow) {
    const uint8_t* inptr = cl_ptr32_decode<const uint8_t>(input_data[inrow]);
    uint8_t* outptr = cl_ptr32_decode<uint8_t>(out_rows[outrow]);
    uint8_t* outend = outptr + out_width;
    for (; outptr < outend; outptr += 2) {
      const uint8_t v = *inptr++;
      outptr[0] = v;
      outptr[1] = v;
    }
    CL_Jpeg_CopySampleRows_00530152(
        out_rows, outrow, out_rows, outrow + 1, 1, static_cast<uint32_t>(out_width));
  }
}

// 0x005371ac FUN_005371ac (CL_Jpeg_H2V1FancyUpsample_005371ac)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Jpeg_H2V1FancyUpsample_005371ac(
    const void* cinfo, const void* compptr, const uint32_t* input_data,
    const uint32_t* output_data_ptr) {
  const uint8_t* ci = static_cast<const uint8_t*>(cinfo);
  int32_t max_v_samp = 0;
  int32_t downsampled_w = 0;
  std::memcpy(&max_v_samp, ci + 0x110U, 4U);
  std::memcpy(&downsampled_w, static_cast<const uint8_t*>(compptr) + 0x28U, 4U);
  const uint32_t* out_rows = cl_ptr32_decode<const uint32_t>(*output_data_ptr);
  for (int32_t row = 0; row < max_v_samp; ++row) {
    const uint8_t* inptr = cl_ptr32_decode<const uint8_t>(input_data[row]);
    uint8_t* outptr = cl_ptr32_decode<uint8_t>(out_rows[row]);
    uint32_t v = *inptr++;
    *outptr = static_cast<uint8_t>(v);
    outptr[1] = static_cast<uint8_t>((v * 3U + 2U + static_cast<uint32_t>(*inptr)) >> 2U);
    outptr += 2;
    for (int32_t col = downsampled_w - 2; col > 0; --col) {
      const uint32_t cur = *inptr;
      const uint32_t prev = inptr[-1];
      ++inptr;
      outptr[0] = static_cast<uint8_t>((prev + 1U + cur * 3U) >> 2U);
      outptr[1] = static_cast<uint8_t>((static_cast<uint32_t>(*inptr) + 2U + cur * 3U) >> 2U);
      outptr += 2;
    }
    v = *inptr;
    outptr[0] = static_cast<uint8_t>((static_cast<uint32_t>(inptr[-1]) + 1U + v * 3U) >> 2U);
    outptr[1] = static_cast<uint8_t>(v);
  }
}

// 0x005395d3 FUN_005395d3 (CL_Jpeg_ColorQuantize3_005395d3)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Jpeg_ColorQuantize3_005395d3(
    const void* cinfo, const uint32_t* input_buf, const uint32_t* output_buf, int32_t num_rows) {
  const uint8_t* ci = static_cast<const uint8_t*>(cinfo);
  uint32_t quant_h = 0U;
  int32_t width = 0;
  std::memcpy(&quant_h, ci + 0x1a4U, 4U);
  std::memcpy(&width, ci + 0x5cU, 4U);
  const uint8_t* quant = cl_ptr32_decode<const uint8_t>(quant_h);
  uint32_t colorindex_h = 0U;
  std::memcpy(&colorindex_h, quant + 0x18U, 4U);
  const uint32_t* ci_ptrs = cl_ptr32_decode<const uint32_t>(colorindex_h);
  const uint8_t* idx0 = cl_ptr32_decode<const uint8_t>(ci_ptrs[0]);
  const uint8_t* idx1 = cl_ptr32_decode<const uint8_t>(ci_ptrs[1]);
  const uint8_t* idx2 = cl_ptr32_decode<const uint8_t>(ci_ptrs[2]);
  for (int32_t r = 0; r < num_rows; ++r) {
    const uint8_t* inptr = cl_ptr32_decode<const uint8_t>(input_buf[r]);
    uint8_t* outptr = cl_ptr32_decode<uint8_t>(output_buf[r]);
    for (int32_t col = 0; col < width; ++col) {
      const uint8_t c0 = inptr[0];
      const uint8_t c1 = inptr[1];
      const uint8_t c2 = inptr[2];
      inptr += 3;
      *outptr++ = static_cast<uint8_t>(idx0[c0] + idx1[c1] + idx2[c2]);
    }
  }
}

// 0x0053aa2d FUN_0053aa2d (CL_Jpeg_Idct1x1_0053aa2d)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Jpeg_Idct1x1_0053aa2d(
    const void* cinfo, const void* compptr, const int16_t* coef_block,
    const uint32_t* output_buf, uint32_t output_col) {
  uint32_t qtbl_h = 0U;
  uint32_t range_h = 0U;
  std::memcpy(&qtbl_h, static_cast<const uint8_t*>(compptr) + 0x50U, 4U);
  std::memcpy(&range_h, static_cast<const uint8_t*>(cinfo) + 0x11cU, 4U);
  const int16_t* qtbl = cl_ptr32_decode<const int16_t>(qtbl_h);
  const uint8_t* range_limit = cl_ptr32_decode<const uint8_t>(range_h) + 0x80U;
  uint8_t* out_row = cl_ptr32_decode<uint8_t>(output_buf[0]);
  const uint32_t dc = static_cast<uint32_t>(
      (static_cast<int32_t>(qtbl[0]) * static_cast<int32_t>(coef_block[0]) + 4) >> 3) & 0x3ffU;
  out_row[output_col] = range_limit[dc];
}

// ============================================================================
// Batch 22 (6 more pure libjpeg upsampler/convert/quantizer funcs: 0x00537250..0x0053974b)
// ============================================================================

// 0x00537250 FUN_00537250 (CL_Jpeg_H2V2FancyUpsample_00537250)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Jpeg_H2V2FancyUpsample_00537250(
    const void* cinfo, const void* compptr, const uint32_t* input_data,
    const uint32_t* output_data_ptr) {
  const uint8_t* ci = static_cast<const uint8_t*>(cinfo);
  int32_t max_v_samp = 0;
  int32_t downsampled_w = 0;
  std::memcpy(&max_v_samp, ci + 0x110U, 4U);
  std::memcpy(&downsampled_w, static_cast<const uint8_t*>(compptr) + 0x28U, 4U);
  const uint32_t* out_rows = cl_ptr32_decode<const uint32_t>(*output_data_ptr);
  int32_t outrow = 0;
  int32_t inrow = 0;
  while (outrow < max_v_samp) {
    for (int32_t v = 0; v < 2; ++v) {
      const uint8_t* inptr0 = cl_ptr32_decode<const uint8_t>(input_data[inrow]);
      const uint8_t* inptr1 =
          cl_ptr32_decode<const uint8_t>(input_data[(v == 0) ? (inrow - 1) : (inrow + 1)]);
      uint8_t* outptr = cl_ptr32_decode<uint8_t>(out_rows[outrow++]);
      int32_t thiscolsum = static_cast<int32_t>(inptr0[0]) * 3 + static_cast<int32_t>(inptr1[0]);
      int32_t nextcolsum = static_cast<int32_t>(inptr0[1]) * 3 + static_cast<int32_t>(inptr1[1]);
      outptr[0] = static_cast<uint8_t>((thiscolsum * 4 + 8) >> 4);
      outptr[1] = static_cast<uint8_t>((thiscolsum * 3 + 7 + nextcolsum) >> 4);
      inptr0 += 2;
      inptr1 += 2;
      outptr += 2;
      int32_t lastcolsum = thiscolsum;
      for (int32_t col = downsampled_w - 2; col > 0; --col) {
        thiscolsum = nextcolsum;
        nextcolsum = static_cast<int32_t>(*inptr0++) * 3 + static_cast<int32_t>(*inptr1++);
        outptr[0] = static_cast<uint8_t>((thiscolsum * 3 + 8 + lastcolsum) >> 4);
        outptr[1] = static_cast<uint8_t>((thiscolsum * 3 + 7 + nextcolsum) >> 4);
        outptr += 2;
        lastcolsum = thiscolsum;
      }
      outptr[0] = static_cast<uint8_t>((nextcolsum * 3 + 8 + lastcolsum) >> 4);
      outptr[1] = static_cast<uint8_t>((nextcolsum * 4 + 7) >> 4);
    }
    ++inrow;
  }
}

// 0x005375c8 FUN_005375c8 (CL_Jpeg_NullConvert_005375c8)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Jpeg_NullConvert_005375c8(
    const void* cinfo, const uint32_t* input_buf, int32_t input_row,
    const uint32_t* output_buf, int32_t num_rows) {
  const uint8_t* ci = static_cast<const uint8_t*>(cinfo);
  int32_t num_comps = 0;
  int32_t width = 0;
  std::memcpy(&num_comps, ci + 0x20U, 4U);
  std::memcpy(&width, ci + 0x5cU, 4U);
  for (int32_t r = 0; r < num_rows; ++r) {
    uint8_t* out_base = cl_ptr32_decode<uint8_t>(output_buf[r]);
    for (int32_t ci_idx = 0; ci_idx < num_comps; ++ci_idx) {
      const uint32_t* comp_rows = cl_ptr32_decode<const uint32_t>(input_buf[ci_idx]);
      const uint8_t* inptr = cl_ptr32_decode<const uint8_t>(comp_rows[input_row + r]);
      uint8_t* outptr = out_base + ci_idx;
      for (int32_t col = 0; col < width; ++col) {
        *outptr = *inptr++;
        outptr += num_comps;
      }
    }
  }
}

// 0x00537633 FUN_00537633 (CL_Jpeg_GrayscaleConvert_00537633)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Jpeg_GrayscaleConvert_00537633(
    const void* cinfo, const uint32_t* input_buf, int32_t input_row,
    const uint32_t* output_buf, int32_t num_rows) {
  uint32_t width = 0U;
  std::memcpy(&width, static_cast<const uint8_t*>(cinfo) + 0x5cU, 4U);
  const uint32_t* comp0_rows = cl_ptr32_decode<const uint32_t>(input_buf[0]);
  CL_Jpeg_CopySampleRows_00530152(comp0_rows, input_row, output_buf, 0, num_rows, width);
}

// 0x0053954b FUN_0053954b (CL_Jpeg_ColorQuantize_0053954b)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Jpeg_ColorQuantize_0053954b(
    const void* cinfo, const uint32_t* input_buf, const uint32_t* output_buf, int32_t num_rows) {
  const uint8_t* ci = static_cast<const uint8_t*>(cinfo);
  uint32_t quant_h = 0U;
  int32_t width = 0;
  int32_t nc = 0;
  std::memcpy(&quant_h, ci + 0x1a4U, 4U);
  std::memcpy(&width, ci + 0x5cU, 4U);
  std::memcpy(&nc, ci + 0x64U, 4U);
  const uint8_t* quant = cl_ptr32_decode<const uint8_t>(quant_h);
  uint32_t colorindex_h = 0U;
  std::memcpy(&colorindex_h, quant + 0x18U, 4U);
  const uint32_t* ci_ptrs = cl_ptr32_decode<const uint32_t>(colorindex_h);
  for (int32_t r = 0; r < num_rows; ++r) {
    const uint8_t* inptr = cl_ptr32_decode<const uint8_t>(input_buf[r]);
    uint8_t* outptr = cl_ptr32_decode<uint8_t>(output_buf[r]);
    for (int32_t col = 0; col < width; ++col) {
      uint8_t pixcode = 0U;
      for (int32_t i = 0; i < nc; ++i) {
        const uint8_t* tbl = cl_ptr32_decode<const uint8_t>(ci_ptrs[i]);
        pixcode = static_cast<uint8_t>(pixcode + tbl[*inptr++]);
      }
      *outptr++ = pixcode;
    }
  }
}

// 0x00539660 FUN_00539660 (CL_Jpeg_QuantizeOrdDither_00539660)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Jpeg_QuantizeOrdDither_00539660(
    const void* cinfo, const uint32_t* input_buf, const uint32_t* output_buf, int32_t num_rows) {
  const uint8_t* ci = static_cast<const uint8_t*>(cinfo);
  int32_t nc = 0;
  uint32_t quant_h = 0U;
  int32_t width = 0;
  std::memcpy(&nc, ci + 0x64U, 4U);
  std::memcpy(&quant_h, ci + 0x1a4U, 4U);
  std::memcpy(&width, ci + 0x5cU, 4U);
  uint8_t* quant = cl_ptr32_decode<uint8_t>(quant_h);
  uint32_t colorindex_h = 0U;
  std::memcpy(&colorindex_h, quant + 0x18U, 4U);
  const uint32_t* ci_ptrs = cl_ptr32_decode<const uint32_t>(colorindex_h);
  for (int32_t r = 0; r < num_rows; ++r) {
    uint8_t* out_row = cl_ptr32_decode<uint8_t>(output_buf[r]);
    CL_Jpeg_ZeroFar_005301bb(out_row, static_cast<uint32_t>(width));
    int32_t row_index = 0;
    std::memcpy(&row_index, quant + 0x30U, 4U);
    const uint8_t* in_row = cl_ptr32_decode<const uint8_t>(input_buf[r]);
    for (int32_t comp = 0; comp < nc; ++comp) {
      const uint8_t* inptr = in_row + comp;
      uint8_t* outptr = out_row;
      const uint8_t* tbl = cl_ptr32_decode<const uint8_t>(ci_ptrs[comp]);
      uint32_t dither_h = 0U;
      std::memcpy(&dither_h, quant + 0x34U + static_cast<size_t>(comp) * 4U, 4U);
      const int32_t* dither_row =
          cl_ptr32_decode<const int32_t>(dither_h) + static_cast<size_t>(row_index) * 16U;
      uint32_t col_index = 0U;
      for (int32_t col = 0; col < width; ++col) {
        const uint8_t s = *inptr;
        inptr += nc;
        *outptr = static_cast<uint8_t>(
            *outptr + tbl[static_cast<int32_t>(s) + dither_row[col_index]]);
        ++outptr;
        col_index = (col_index + 1U) & 0xfU;
      }
    }
    const uint32_t next_row = (static_cast<uint32_t>(row_index) + 1U) & 0xfU;
    std::memcpy(quant + 0x30U, &next_row, 4U);
  }
}

// 0x0053974b FUN_0053974b (CL_Jpeg_Quantize3OrdDither_0053974b)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Jpeg_Quantize3OrdDither_0053974b(
    const void* cinfo, const uint32_t* input_buf, const uint32_t* output_buf, int32_t num_rows) {
  const uint8_t* ci = static_cast<const uint8_t*>(cinfo);
  uint32_t quant_h = 0U;
  int32_t width = 0;
  std::memcpy(&quant_h, ci + 0x1a4U, 4U);
  std::memcpy(&width, ci + 0x5cU, 4U);
  uint8_t* quant = cl_ptr32_decode<uint8_t>(quant_h);
  uint32_t colorindex_h = 0U;
  std::memcpy(&colorindex_h, quant + 0x18U, 4U);
  const uint32_t* ci_ptrs = cl_ptr32_decode<const uint32_t>(colorindex_h);
  const uint8_t* idx0 = cl_ptr32_decode<const uint8_t>(ci_ptrs[0]);
  const uint8_t* idx1 = cl_ptr32_decode<const uint8_t>(ci_ptrs[1]);
  const uint8_t* idx2 = cl_ptr32_decode<const uint8_t>(ci_ptrs[2]);
  uint32_t d0_h = 0U;
  uint32_t d1_h = 0U;
  uint32_t d2_h = 0U;
  std::memcpy(&d0_h, quant + 0x34U, 4U);
  std::memcpy(&d1_h, quant + 0x38U, 4U);
  std::memcpy(&d2_h, quant + 0x3cU, 4U);
  const int32_t* d0_tbl = cl_ptr32_decode<const int32_t>(d0_h);
  const int32_t* d1_tbl = cl_ptr32_decode<const int32_t>(d1_h);
  const int32_t* d2_tbl = cl_ptr32_decode<const int32_t>(d2_h);
  for (int32_t r = 0; r < num_rows; ++r) {
    const uint8_t* inptr = cl_ptr32_decode<const uint8_t>(input_buf[r]);
    uint8_t* outptr = cl_ptr32_decode<uint8_t>(output_buf[r]);
    int32_t row_index = 0;
    std::memcpy(&row_index, quant + 0x30U, 4U);
    const int32_t* dr0 = d0_tbl + static_cast<size_t>(row_index) * 16U;
    const int32_t* dr1 = d1_tbl + static_cast<size_t>(row_index) * 16U;
    const int32_t* dr2 = d2_tbl + static_cast<size_t>(row_index) * 16U;
    uint32_t col_index = 0U;
    for (int32_t col = 0; col < width; ++col) {
      *outptr++ = static_cast<uint8_t>(
          idx0[static_cast<int32_t>(inptr[0]) + dr0[col_index]] +
          idx1[static_cast<int32_t>(inptr[1]) + dr1[col_index]] +
          idx2[static_cast<int32_t>(inptr[2]) + dr2[col_index]]);
      inptr += 3;
      col_index = (col_index + 1U) & 0xfU;
    }
    const uint32_t next_row = (static_cast<uint32_t>(row_index) + 1U) & 0xfU;
    std::memcpy(quant + 0x30U, &next_row, 4U);
  }
}

// ============================================================================
// Batch 23 (10 pure D3DX8 2x2 box-filters & FetchRow decoders: 0x00517b4c..0x0051dbc8)
// ============================================================================

// 0x00517b4c FUN_00517b4c (CL_D3DX_BoxFilter2x2_A1R5G5B5_00517b4c)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_D3DX_BoxFilter2x2_A1R5G5B5_00517b4c(void* self) {
  const uint8_t* sp = static_cast<const uint8_t*>(self);
  uint32_t src_obj_h = 0U;
  uint32_t dst_obj_h = 0U;
  std::memcpy(&src_obj_h, sp + 0x00U, 4U);
  std::memcpy(&dst_obj_h, sp + 0x04U, 4U);
  const uint8_t* src_obj = cl_ptr32_decode<const uint8_t>(src_obj_h);
  const uint8_t* dst_obj = cl_ptr32_decode<const uint8_t>(dst_obj_h);
  uint32_t dst_buf_h = 0U;
  uint32_t src_buf_h = 0U;
  int32_t src_pitch = 0;
  int32_t dst_pitch = 0;
  int32_t src_w = 0;
  int32_t src_h = 0;
  std::memcpy(&dst_buf_h, dst_obj + 0x18U, 4U);
  std::memcpy(&src_buf_h, src_obj + 0x18U, 4U);
  std::memcpy(&src_pitch, src_obj + 0x1050U, 4U);
  std::memcpy(&dst_pitch, dst_obj + 0x1050U, 4U);
  std::memcpy(&src_w, src_obj + 0x1058U, 4U);
  std::memcpy(&src_h, src_obj + 0x105cU, 4U);
  uint8_t* dst_row = cl_ptr32_decode<uint8_t>(dst_buf_h);
  const uint8_t* src_row = cl_ptr32_decode<const uint8_t>(src_buf_h);
  const uint8_t* src_end = src_row + src_h * src_pitch;
  for (; src_row < src_end; src_row += src_pitch * 2) {
    const uint16_t* r0 = reinterpret_cast<const uint16_t*>(src_row);
    const uint16_t* r1 = reinterpret_cast<const uint16_t*>(src_row + src_pitch);
    uint16_t* d = reinterpret_cast<uint16_t*>(dst_row);
    for (const uint16_t* s = r0; s < r0 + src_w; s += 2) {
      const uint32_t u0 = s[0];
      const uint32_t u1 = s[1];
      const uint32_t u2 = r1[0];
      const uint32_t u3 = r1[1];
      r1 += 2;
      const uint32_t ag =
          (((u3 & 0x83e0U) + (u0 & 0x83e0U) + (u2 & 0x83e0U) + 0x10040U + (u1 & 0x83e0U)) >> 2U);
      const uint32_t rb =
          (((u3 & 0x7c1fU) + (u0 & 0x7c1fU) + (u2 & 0x7c1fU) + 0x0802U + (u1 & 0x7c1fU)) >> 2U);
      *d++ = static_cast<uint16_t>((ag & 0x83e0U) | (rb & 0x7c1fU));
    }
    dst_row += dst_pitch;
  }
  return 0U;
}

// 0x00517c9b FUN_00517c9b (CL_D3DX_BoxFilter2x2_A4R4G4B4_00517c9b)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_D3DX_BoxFilter2x2_A4R4G4B4_00517c9b(void* self) {
  const uint8_t* sp = static_cast<const uint8_t*>(self);
  uint32_t src_obj_h = 0U;
  uint32_t dst_obj_h = 0U;
  std::memcpy(&src_obj_h, sp + 0x00U, 4U);
  std::memcpy(&dst_obj_h, sp + 0x04U, 4U);
  const uint8_t* src_obj = cl_ptr32_decode<const uint8_t>(src_obj_h);
  const uint8_t* dst_obj = cl_ptr32_decode<const uint8_t>(dst_obj_h);
  uint32_t dst_buf_h = 0U;
  uint32_t src_buf_h = 0U;
  int32_t src_pitch = 0;
  int32_t dst_pitch = 0;
  int32_t src_w = 0;
  int32_t src_h = 0;
  std::memcpy(&dst_buf_h, dst_obj + 0x18U, 4U);
  std::memcpy(&src_buf_h, src_obj + 0x18U, 4U);
  std::memcpy(&src_pitch, src_obj + 0x1050U, 4U);
  std::memcpy(&dst_pitch, dst_obj + 0x1050U, 4U);
  std::memcpy(&src_w, src_obj + 0x1058U, 4U);
  std::memcpy(&src_h, src_obj + 0x105cU, 4U);
  uint8_t* dst_row = cl_ptr32_decode<uint8_t>(dst_buf_h);
  const uint8_t* src_row = cl_ptr32_decode<const uint8_t>(src_buf_h);
  const uint8_t* src_end = src_row + src_h * src_pitch;
  for (; src_row < src_end; src_row += src_pitch * 2) {
    const uint16_t* r0 = reinterpret_cast<const uint16_t*>(src_row);
    const uint16_t* r1 = reinterpret_cast<const uint16_t*>(src_row + src_pitch);
    uint16_t* d = reinterpret_cast<uint16_t*>(dst_row);
    for (const uint16_t* s = r0; s < r0 + src_w; s += 2) {
      const uint32_t u0 = s[0];
      const uint32_t u1 = s[1];
      const uint32_t u2 = r1[0];
      const uint32_t u3 = r1[1];
      r1 += 2;
      const uint32_t ag =
          (((u3 & 0xf0f0U) + (u0 & 0xf0f0U) + (u2 & 0xf0f0U) + 0x2020U + (u1 & 0xf0f0U)) >> 2U);
      const uint32_t rb =
          (((u3 & 0x0f0fU) + (u0 & 0x0f0fU) + (u2 & 0x0f0fU) + 0x0202U + (u1 & 0x0f0fU)) >> 2U);
      *d++ = static_cast<uint16_t>((ag & 0xf0f0U) | (rb & 0x0f0fU));
    }
    dst_row += dst_pitch;
  }
  return 0U;
}

// 0x0051d5ec FUN_0051d5ec (CL_D3DX_FetchRow_R8G8B8_0051d5ec)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3DX_FetchRow_R8G8B8_0051d5ec(
    const void* self, int32_t y, int32_t z, float* out_rgba) {
  const uint8_t* p = static_cast<const uint8_t*>(self);
  int32_t row_pitch = 0;
  int32_t slice_pitch = 0;
  uint32_t buf_h = 0U;
  int32_t row_bytes = 0;
  int32_t width = 0;
  int32_t has_ck = 0;
  std::memcpy(&row_pitch, p + 0x1050U, 4U);
  std::memcpy(&slice_pitch, p + 0x1054U, 4U);
  std::memcpy(&buf_h, p + 0x18U, 4U);
  std::memcpy(&row_bytes, p + 0x1064U, 4U);
  std::memcpy(&width, p + 0x1058U, 4U);
  std::memcpy(&has_ck, p + 0x10U, 4U);
  const uint8_t* s = cl_ptr32_decode<const uint8_t>(buf_h) + row_pitch * y + slice_pitch * z;
  const uint8_t* end = s + row_bytes;
  float* d = out_rgba;
  for (; s < end; s += 3, d += 4) {
    d[0] = static_cast<float>(s[2]) * 0.003921569f;
    d[1] = static_cast<float>(s[1]) * 0.003921569f;
    d[2] = static_cast<float>(s[0]) * 0.003921569f;
    d[3] = 1.0f;
  }
  if (has_ck != 0) {
    CL_D3DX_ApplyColorKey_0051b7ed(self, d - width * 4);
  }
}

// 0x0051d678 FUN_0051d678 (CL_D3DX_FetchRow_A8R8G8B8_0051d678)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3DX_FetchRow_A8R8G8B8_0051d678(
    const void* self, int32_t y, int32_t z, float* out_rgba) {
  const uint8_t* p = static_cast<const uint8_t*>(self);
  int32_t row_pitch = 0;
  int32_t slice_pitch = 0;
  uint32_t buf_h = 0U;
  int32_t width = 0;
  int32_t has_ck = 0;
  std::memcpy(&row_pitch, p + 0x1050U, 4U);
  std::memcpy(&slice_pitch, p + 0x1054U, 4U);
  std::memcpy(&buf_h, p + 0x18U, 4U);
  std::memcpy(&width, p + 0x1058U, 4U);
  std::memcpy(&has_ck, p + 0x10U, 4U);
  const uint8_t* s = cl_ptr32_decode<const uint8_t>(buf_h) + row_pitch * y + slice_pitch * z;
  float* d = out_rgba;
  for (int32_t i = 0; i < width; ++i, s += 4, d += 4) {
    d[0] = static_cast<float>(s[2]) * 0.003921569f;
    d[1] = static_cast<float>(s[1]) * 0.003921569f;
    d[2] = static_cast<float>(s[0]) * 0.003921569f;
    d[3] = static_cast<float>(s[3]) * 0.003921569f;
  }
  if (has_ck != 0) {
    CL_D3DX_ApplyColorKey_0051b7ed(self, d - width * 4);
  }
}

// 0x0051d85f FUN_0051d85f (CL_D3DX_FetchRow_X1R5G5B5_0051d85f)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3DX_FetchRow_X1R5G5B5_0051d85f(
    const void* self, int32_t y, int32_t z, float* out_rgba) {
  const uint8_t* p = static_cast<const uint8_t*>(self);
  int32_t row_pitch = 0;
  int32_t slice_pitch = 0;
  uint32_t buf_h = 0U;
  int32_t width = 0;
  int32_t has_ck = 0;
  std::memcpy(&row_pitch, p + 0x1050U, 4U);
  std::memcpy(&slice_pitch, p + 0x1054U, 4U);
  std::memcpy(&buf_h, p + 0x18U, 4U);
  std::memcpy(&width, p + 0x1058U, 4U);
  std::memcpy(&has_ck, p + 0x10U, 4U);
  const uint16_t* s = reinterpret_cast<const uint16_t*>(
      cl_ptr32_decode<const uint8_t>(buf_h) + row_pitch * y + slice_pitch * z);
  float* d = out_rgba;
  for (int32_t i = 0; i < width; ++i, ++s, d += 4) {
    const uint16_t u = *s;
    d[0] = static_cast<float>((u >> 10U) & 0x1fU) * 0.032258064f;
    d[1] = static_cast<float>((u >> 5U) & 0x1fU) * 0.032258064f;
    d[2] = static_cast<float>(u & 0x1fU) * 0.032258064f;
    d[3] = 1.0f;
  }
  if (has_ck != 0) {
    CL_D3DX_ApplyColorKey_0051b7ed(self, d - width * 4);
  }
}

// 0x0051d901 FUN_0051d901 (CL_D3DX_FetchRow_A1R5G5B5_0051d901)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3DX_FetchRow_A1R5G5B5_0051d901(
    const void* self, int32_t y, int32_t z, float* out_rgba) {
  const uint8_t* p = static_cast<const uint8_t*>(self);
  int32_t row_pitch = 0;
  int32_t slice_pitch = 0;
  uint32_t buf_h = 0U;
  int32_t width = 0;
  int32_t has_ck = 0;
  std::memcpy(&row_pitch, p + 0x1050U, 4U);
  std::memcpy(&slice_pitch, p + 0x1054U, 4U);
  std::memcpy(&buf_h, p + 0x18U, 4U);
  std::memcpy(&width, p + 0x1058U, 4U);
  std::memcpy(&has_ck, p + 0x10U, 4U);
  const uint16_t* s = reinterpret_cast<const uint16_t*>(
      cl_ptr32_decode<const uint8_t>(buf_h) + row_pitch * y + slice_pitch * z);
  float* d = out_rgba;
  for (int32_t i = 0; i < width; ++i, ++s, d += 4) {
    const uint16_t u = *s;
    d[0] = static_cast<float>((u >> 10U) & 0x1fU) * 0.032258064f;
    d[1] = static_cast<float>((u >> 5U) & 0x1fU) * 0.032258064f;
    d[2] = static_cast<float>(u & 0x1fU) * 0.032258064f;
    d[3] = static_cast<float>(u >> 15U);
  }
  if (has_ck != 0) {
    CL_D3DX_ApplyColorKey_0051b7ed(self, d - width * 4);
  }
}

// 0x0051d9b1 FUN_0051d9b1 (CL_D3DX_FetchRow_A4R4G4B4_0051d9b1)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3DX_FetchRow_A4R4G4B4_0051d9b1(
    const void* self, int32_t y, int32_t z, float* out_rgba) {
  const uint8_t* p = static_cast<const uint8_t*>(self);
  int32_t row_pitch = 0;
  int32_t slice_pitch = 0;
  uint32_t buf_h = 0U;
  int32_t width = 0;
  int32_t has_ck = 0;
  std::memcpy(&row_pitch, p + 0x1050U, 4U);
  std::memcpy(&slice_pitch, p + 0x1054U, 4U);
  std::memcpy(&buf_h, p + 0x18U, 4U);
  std::memcpy(&width, p + 0x1058U, 4U);
  std::memcpy(&has_ck, p + 0x10U, 4U);
  const uint16_t* s = reinterpret_cast<const uint16_t*>(
      cl_ptr32_decode<const uint8_t>(buf_h) + row_pitch * y + slice_pitch * z);
  float* d = out_rgba;
  for (int32_t i = 0; i < width; ++i, ++s, d += 4) {
    const uint16_t u = *s;
    d[0] = static_cast<float>((u >> 8U) & 0x0fU) * 0.06666667f;
    d[1] = static_cast<float>((u >> 4U) & 0x0fU) * 0.06666667f;
    d[2] = static_cast<float>(u & 0x0fU) * 0.06666667f;
    d[3] = static_cast<float>(u >> 12U) * 0.06666667f;
  }
  if (has_ck != 0) {
    CL_D3DX_ApplyColorKey_0051b7ed(self, d - width * 4);
  }
}

// 0x0051da60 FUN_0051da60 (CL_D3DX_FetchRow_A2B10G10R10_0051da60)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3DX_FetchRow_A2B10G10R10_0051da60(
    const void* self, int32_t y, int32_t z, float* out_rgba) {
  const uint8_t* p = static_cast<const uint8_t*>(self);
  int32_t row_pitch = 0;
  int32_t slice_pitch = 0;
  uint32_t buf_h = 0U;
  int32_t width = 0;
  int32_t has_ck = 0;
  std::memcpy(&row_pitch, p + 0x1050U, 4U);
  std::memcpy(&slice_pitch, p + 0x1054U, 4U);
  std::memcpy(&buf_h, p + 0x18U, 4U);
  std::memcpy(&width, p + 0x1058U, 4U);
  std::memcpy(&has_ck, p + 0x10U, 4U);
  const uint32_t* s = reinterpret_cast<const uint32_t*>(
      cl_ptr32_decode<const uint8_t>(buf_h) + row_pitch * y + slice_pitch * z);
  float* d = out_rgba;
  for (int32_t i = 0; i < width; ++i, ++s, d += 4) {
    const uint32_t u = *s;
    d[0] = static_cast<float>(u & 0x3ffU) * 0.0009775171f;
    d[1] = static_cast<float>((u >> 10U) & 0x3ffU) * 0.0009775171f;
    d[2] = static_cast<float>((u >> 20U) & 0x3ffU) * 0.0009775171f;
    d[3] = static_cast<float>(u >> 30U) * 0.33333334f;
  }
  if (has_ck != 0) {
    CL_D3DX_ApplyColorKey_0051b7ed(self, d - width * 4);
  }
}

// 0x0051db36 FUN_0051db36 (CL_D3DX_FetchRow_G16R16_0051db36)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3DX_FetchRow_G16R16_0051db36(
    const void* self, int32_t y, int32_t z, float* out_rgba) {
  const uint8_t* p = static_cast<const uint8_t*>(self);
  int32_t row_pitch = 0;
  int32_t slice_pitch = 0;
  uint32_t buf_h = 0U;
  int32_t width = 0;
  int32_t has_ck = 0;
  std::memcpy(&row_pitch, p + 0x1050U, 4U);
  std::memcpy(&slice_pitch, p + 0x1054U, 4U);
  std::memcpy(&buf_h, p + 0x18U, 4U);
  std::memcpy(&width, p + 0x1058U, 4U);
  std::memcpy(&has_ck, p + 0x10U, 4U);
  const uint32_t* s = reinterpret_cast<const uint32_t*>(
      cl_ptr32_decode<const uint8_t>(buf_h) + row_pitch * y + slice_pitch * z);
  float* d = out_rgba;
  for (int32_t i = 0; i < width; ++i, ++s, d += 4) {
    const uint32_t u = *s;
    d[0] = static_cast<float>(u & 0xffffU) * 1.5259022e-05f;
    d[1] = static_cast<float>(u >> 16U) * 1.5259022e-05f;
    d[2] = 1.0f;
    d[3] = 1.0f;
  }
  if (has_ck != 0) {
    CL_D3DX_ApplyColorKey_0051b7ed(self, d - width * 4);
  }
}

// 0x0051dbc8 FUN_0051dbc8 (CL_D3DX_FetchRow_R3G3B2_0051dbc8)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3DX_FetchRow_R3G3B2_0051dbc8(
    const void* self, int32_t y, int32_t z, float* out_rgba) {
  const uint8_t* p = static_cast<const uint8_t*>(self);
  int32_t row_pitch = 0;
  int32_t slice_pitch = 0;
  uint32_t buf_h = 0U;
  int32_t width = 0;
  int32_t has_ck = 0;
  std::memcpy(&row_pitch, p + 0x1050U, 4U);
  std::memcpy(&slice_pitch, p + 0x1054U, 4U);
  std::memcpy(&buf_h, p + 0x18U, 4U);
  std::memcpy(&width, p + 0x1058U, 4U);
  std::memcpy(&has_ck, p + 0x10U, 4U);
  const uint8_t* s = cl_ptr32_decode<const uint8_t>(buf_h) + row_pitch * y + slice_pitch * z;
  float* d = out_rgba;
  for (int32_t i = 0; i < width; ++i, ++s, d += 4) {
    const uint8_t u = *s;
    d[0] = static_cast<float>(u >> 5U) * 0.14285715f;
    d[1] = static_cast<float>((u >> 2U) & 7U) * 0.14285715f;
    d[2] = static_cast<float>(u & 3U) * 0.33333334f;
    d[3] = 1.0f;
  }
  if (has_ck != 0) {
    CL_D3DX_ApplyColorKey_0051b7ed(self, d - width * 4);
  }
}

// ============================================================================
// Batch 24 (12 more D3DX8 FetchRow pixel decoders: 0x0051d71e..0x0051e25c)
// ============================================================================

// 0x0051d71e FUN_0051d71e (CL_D3DX_FetchRow_X8R8G8B8_0051d71e)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3DX_FetchRow_X8R8G8B8_0051d71e(
    const void* self, int32_t y, int32_t z, float* out_rgba) {
  const uint8_t* p = static_cast<const uint8_t*>(self);
  int32_t row_pitch = 0, slice_pitch = 0, width = 0, has_ck = 0;
  uint32_t buf_h = 0U;
  std::memcpy(&row_pitch, p + 0x1050U, 4U);
  std::memcpy(&slice_pitch, p + 0x1054U, 4U);
  std::memcpy(&buf_h, p + 0x18U, 4U);
  std::memcpy(&width, p + 0x1058U, 4U);
  std::memcpy(&has_ck, p + 0x10U, 4U);
  const uint8_t* s = cl_ptr32_decode<const uint8_t>(buf_h) + row_pitch * y + slice_pitch * z;
  float* d = out_rgba;
  for (int32_t i = 0; i < width; ++i, s += 4, d += 4) {
    d[0] = static_cast<float>(s[2]) * 0.003921569f;
    d[1] = static_cast<float>(s[1]) * 0.003921569f;
    d[2] = static_cast<float>(s[0]) * 0.003921569f;
    d[3] = 1.0f;
  }
  if (has_ck != 0) {
    CL_D3DX_ApplyColorKey_0051b7ed(self, d - width * 4);
  }
}

// 0x0051d7ba FUN_0051d7ba (CL_D3DX_FetchRow_R5G6B5_0051d7ba)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3DX_FetchRow_R5G6B5_0051d7ba(
    const void* self, int32_t y, int32_t z, float* out_rgba) {
  const uint8_t* p = static_cast<const uint8_t*>(self);
  int32_t row_pitch = 0, slice_pitch = 0, width = 0, has_ck = 0;
  uint32_t buf_h = 0U;
  std::memcpy(&row_pitch, p + 0x1050U, 4U);
  std::memcpy(&slice_pitch, p + 0x1054U, 4U);
  std::memcpy(&buf_h, p + 0x18U, 4U);
  std::memcpy(&width, p + 0x1058U, 4U);
  std::memcpy(&has_ck, p + 0x10U, 4U);
  const uint16_t* s = reinterpret_cast<const uint16_t*>(
      cl_ptr32_decode<const uint8_t>(buf_h) + row_pitch * y + slice_pitch * z);
  float* d = out_rgba;
  for (int32_t i = 0; i < width; ++i, ++s, d += 4) {
    const uint16_t u = *s;
    d[0] = static_cast<float>(u >> 11U) * 0.032258064f;
    d[1] = static_cast<float>((u >> 5U) & 0x3fU) * 0.015873017f;
    d[2] = static_cast<float>(u & 0x1fU) * 0.032258064f;
    d[3] = 1.0f;
  }
  if (has_ck != 0) {
    CL_D3DX_ApplyColorKey_0051b7ed(self, d - width * 4);
  }
}

// 0x0051dc6a FUN_0051dc6a (CL_D3DX_FetchRow_A8_0051dc6a)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3DX_FetchRow_A8_0051dc6a(
    const void* self, int32_t y, int32_t z, float* out_rgba) {
  const uint8_t* p = static_cast<const uint8_t*>(self);
  int32_t row_pitch = 0, slice_pitch = 0, width = 0, has_ck = 0;
  uint32_t buf_h = 0U;
  std::memcpy(&row_pitch, p + 0x1050U, 4U);
  std::memcpy(&slice_pitch, p + 0x1054U, 4U);
  std::memcpy(&buf_h, p + 0x18U, 4U);
  std::memcpy(&width, p + 0x1058U, 4U);
  std::memcpy(&has_ck, p + 0x10U, 4U);
  const uint8_t* s = cl_ptr32_decode<const uint8_t>(buf_h) + row_pitch * y + slice_pitch * z;
  float* d = out_rgba;
  for (int32_t i = 0; i < width; ++i, ++s, d += 4) {
    d[0] = 0.0f;
    d[1] = 0.0f;
    d[2] = 0.0f;
    d[3] = static_cast<float>(*s) * 0.003921569f;
  }
  if (has_ck != 0) {
    CL_D3DX_ApplyColorKey_0051b7ed(self, d - width * 4);
  }
}

// 0x0051dcdc FUN_0051dcdc (CL_D3DX_FetchRow_A8R3G3B2_0051dcdc)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3DX_FetchRow_A8R3G3B2_0051dcdc(
    const void* self, int32_t y, int32_t z, float* out_rgba) {
  const uint8_t* p = static_cast<const uint8_t*>(self);
  int32_t row_pitch = 0, slice_pitch = 0, width = 0, has_ck = 0;
  uint32_t buf_h = 0U;
  std::memcpy(&row_pitch, p + 0x1050U, 4U);
  std::memcpy(&slice_pitch, p + 0x1054U, 4U);
  std::memcpy(&buf_h, p + 0x18U, 4U);
  std::memcpy(&width, p + 0x1058U, 4U);
  std::memcpy(&has_ck, p + 0x10U, 4U);
  const uint8_t* s = cl_ptr32_decode<const uint8_t>(buf_h) + row_pitch * y + slice_pitch * z;
  float* d = out_rgba;
  for (int32_t i = 0; i < width; ++i, s += 2, d += 4) {
    d[0] = static_cast<float>(s[0] >> 5U) * 0.14285715f;
    d[1] = static_cast<float>((s[0] >> 2U) & 7U) * 0.14285715f;
    d[2] = static_cast<float>(s[0] & 3U) * 0.33333334f;
    d[3] = static_cast<float>(s[1]) * 0.003921569f;
  }
  if (has_ck != 0) {
    CL_D3DX_ApplyColorKey_0051b7ed(self, d - width * 4);
  }
}

// 0x0051dd8e FUN_0051dd8e (CL_D3DX_FetchRow_X4R4G4B4_0051dd8e)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3DX_FetchRow_X4R4G4B4_0051dd8e(
    const void* self, int32_t y, int32_t z, float* out_rgba) {
  const uint8_t* p = static_cast<const uint8_t*>(self);
  int32_t row_pitch = 0, slice_pitch = 0, width = 0, has_ck = 0;
  uint32_t buf_h = 0U;
  std::memcpy(&row_pitch, p + 0x1050U, 4U);
  std::memcpy(&slice_pitch, p + 0x1054U, 4U);
  std::memcpy(&buf_h, p + 0x18U, 4U);
  std::memcpy(&width, p + 0x1058U, 4U);
  std::memcpy(&has_ck, p + 0x10U, 4U);
  const uint8_t* s = cl_ptr32_decode<const uint8_t>(buf_h) + row_pitch * y + slice_pitch * z;
  float* d = out_rgba;
  for (int32_t i = 0; i < width; ++i, s += 2, d += 4) {
    d[0] = static_cast<float>(s[1] & 0x0fU) * 0.06666667f;
    d[1] = static_cast<float>(s[0] >> 4U) * 0.06666667f;
    d[2] = static_cast<float>(s[0] & 0x0fU) * 0.06666667f;
    d[3] = 1.0f;
  }
  if (has_ck != 0) {
    CL_D3DX_ApplyColorKey_0051b7ed(self, d - width * 4);
  }
}

// 0x0051de2d FUN_0051de2d (CL_D3DX_FetchRow_A8P8_0051de2d)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3DX_FetchRow_A8P8_0051de2d(
    const void* self, int32_t y, int32_t z, float* out_rgba) {
  const uint8_t* p = static_cast<const uint8_t*>(self);
  int32_t row_pitch = 0, slice_pitch = 0, width = 0, has_ck = 0;
  uint32_t buf_h = 0U;
  std::memcpy(&row_pitch, p + 0x1050U, 4U);
  std::memcpy(&slice_pitch, p + 0x1054U, 4U);
  std::memcpy(&buf_h, p + 0x18U, 4U);
  std::memcpy(&width, p + 0x1058U, 4U);
  std::memcpy(&has_ck, p + 0x10U, 4U);
  const uint8_t* s = cl_ptr32_decode<const uint8_t>(buf_h) + row_pitch * y + slice_pitch * z;
  float* d = out_rgba;
  for (int32_t i = 0; i < width; ++i, s += 2, d += 4) {
    std::memcpy(d, p + (static_cast<size_t>(s[0]) + 3U) * 0x10U, 16U);
    d[3] = static_cast<float>(s[1]) * 0.003921569f;
  }
  if (has_ck != 0) {
    CL_D3DX_ApplyColorKey_0051b7ed(self, d - width * 4);
  }
}

// 0x0051df86 FUN_0051df86 (CL_D3DX_FetchRow_A8L8_0051df86)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3DX_FetchRow_A8L8_0051df86(
    const void* self, int32_t y, int32_t z, float* out_rgba) {
  const uint8_t* p = static_cast<const uint8_t*>(self);
  int32_t row_pitch = 0, slice_pitch = 0, width = 0, has_ck = 0;
  uint32_t buf_h = 0U;
  std::memcpy(&row_pitch, p + 0x1050U, 4U);
  std::memcpy(&slice_pitch, p + 0x1054U, 4U);
  std::memcpy(&buf_h, p + 0x18U, 4U);
  std::memcpy(&width, p + 0x1058U, 4U);
  std::memcpy(&has_ck, p + 0x10U, 4U);
  const uint8_t* s = cl_ptr32_decode<const uint8_t>(buf_h) + row_pitch * y + slice_pitch * z;
  float* d = out_rgba;
  for (int32_t i = 0; i < width; ++i, s += 2, d += 4) {
    const float l = static_cast<float>(s[0]) * 0.003921569f;
    d[0] = l;
    d[1] = l;
    d[2] = l;
    d[3] = static_cast<float>(s[1]) * 0.003921569f;
  }
  if (has_ck != 0) {
    CL_D3DX_ApplyColorKey_0051b7ed(self, d - width * 4);
  }
}

// 0x0051e00f FUN_0051e00f (CL_D3DX_FetchRow_A4L4_0051e00f)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3DX_FetchRow_A4L4_0051e00f(
    const void* self, int32_t y, int32_t z, float* out_rgba) {
  const uint8_t* p = static_cast<const uint8_t*>(self);
  int32_t row_pitch = 0, slice_pitch = 0, width = 0, has_ck = 0;
  uint32_t buf_h = 0U;
  std::memcpy(&row_pitch, p + 0x1050U, 4U);
  std::memcpy(&slice_pitch, p + 0x1054U, 4U);
  std::memcpy(&buf_h, p + 0x18U, 4U);
  std::memcpy(&width, p + 0x1058U, 4U);
  std::memcpy(&has_ck, p + 0x10U, 4U);
  const uint8_t* s = cl_ptr32_decode<const uint8_t>(buf_h) + row_pitch * y + slice_pitch * z;
  float* d = out_rgba;
  for (int32_t i = 0; i < width; ++i, ++s, d += 4) {
    const float l = static_cast<float>(*s & 0x0fU) * 0.06666667f;
    d[0] = l;
    d[1] = l;
    d[2] = l;
    d[3] = static_cast<float>(*s >> 4U) * 0.06666667f;
  }
  if (has_ck != 0) {
    CL_D3DX_ApplyColorKey_0051b7ed(self, d - width * 4);
  }
}

// 0x0051e098 FUN_0051e098 (CL_D3DX_FetchRow_V8U8_0051e098)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3DX_FetchRow_V8U8_0051e098(
    const void* self, int32_t y, int32_t z, float* out_rgba) {
  const uint8_t* p = static_cast<const uint8_t*>(self);
  int32_t row_pitch = 0, slice_pitch = 0, width = 0, has_ck = 0;
  uint32_t buf_h = 0U;
  std::memcpy(&row_pitch, p + 0x1050U, 4U);
  std::memcpy(&slice_pitch, p + 0x1054U, 4U);
  std::memcpy(&buf_h, p + 0x18U, 4U);
  std::memcpy(&width, p + 0x1058U, 4U);
  std::memcpy(&has_ck, p + 0x10U, 4U);
  const int8_t* s = reinterpret_cast<const int8_t*>(
      cl_ptr32_decode<const uint8_t>(buf_h) + row_pitch * y + slice_pitch * z);
  float* d = out_rgba;
  for (int32_t i = 0; i < width; ++i, s += 2, d += 4) {
    d[0] = static_cast<float>(s[0]) * 0.0078125f;
    d[1] = static_cast<float>(s[1]) * 0.0078125f;
    d[2] = 0.0f;
    d[3] = 1.0f;
  }
  if (has_ck != 0) {
    CL_D3DX_ApplyColorKey_0051b7ed(self, d - width * 4);
  }
}

// 0x0051e11a FUN_0051e11a (CL_D3DX_FetchRow_L6V5U5_0051e11a)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3DX_FetchRow_L6V5U5_0051e11a(
    const void* self, int32_t y, int32_t z, float* out_rgba) {
  const uint8_t* p = static_cast<const uint8_t*>(self);
  int32_t row_pitch = 0, slice_pitch = 0, width = 0, has_ck = 0;
  uint32_t buf_h = 0U;
  std::memcpy(&row_pitch, p + 0x1050U, 4U);
  std::memcpy(&slice_pitch, p + 0x1054U, 4U);
  std::memcpy(&buf_h, p + 0x18U, 4U);
  std::memcpy(&width, p + 0x1058U, 4U);
  std::memcpy(&has_ck, p + 0x10U, 4U);
  const uint16_t* s = reinterpret_cast<const uint16_t*>(
      cl_ptr32_decode<const uint8_t>(buf_h) + row_pitch * y + slice_pitch * z);
  float* d = out_rgba;
  for (int32_t i = 0; i < width; ++i, ++s, d += 4) {
    const uint16_t u = *s;
    const int8_t u_s = static_cast<int8_t>(static_cast<uint8_t>(u & 0x1fU) << 3U) >> 3;
    const int8_t v_s = static_cast<int8_t>(static_cast<uint8_t>((u >> 5U) & 0x1fU) << 3U) >> 3;
    d[0] = static_cast<float>(u_s) * 0.0625f;
    d[1] = static_cast<float>(v_s) * 0.0625f;
    d[2] = 0.0f;
    d[3] = static_cast<float>(u >> 10U) * 0.015873017f;
  }
  if (has_ck != 0) {
    CL_D3DX_ApplyColorKey_0051b7ed(self, d - width * 4);
  }
}

// 0x0051e1cb FUN_0051e1cb (CL_D3DX_FetchRow_X8L8V8U8_0051e1cb)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3DX_FetchRow_X8L8V8U8_0051e1cb(
    const void* self, int32_t y, int32_t z, float* out_rgba) {
  const uint8_t* p = static_cast<const uint8_t*>(self);
  int32_t row_pitch = 0, slice_pitch = 0, width = 0, has_ck = 0;
  uint32_t buf_h = 0U;
  std::memcpy(&row_pitch, p + 0x1050U, 4U);
  std::memcpy(&slice_pitch, p + 0x1054U, 4U);
  std::memcpy(&buf_h, p + 0x18U, 4U);
  std::memcpy(&width, p + 0x1058U, 4U);
  std::memcpy(&has_ck, p + 0x10U, 4U);
  const int8_t* s = reinterpret_cast<const int8_t*>(
      cl_ptr32_decode<const uint8_t>(buf_h) + row_pitch * y + slice_pitch * z);
  float* d = out_rgba;
  for (int32_t i = 0; i < width; ++i, s += 4, d += 4) {
    d[0] = static_cast<float>(s[0]) * 0.0078125f;
    d[1] = static_cast<float>(s[1]) * 0.0078125f;
    d[2] = 0.0f;
    d[3] = static_cast<float>(static_cast<uint8_t>(s[2])) * 0.003921569f;
  }
  if (has_ck != 0) {
    CL_D3DX_ApplyColorKey_0051b7ed(self, d - width * 4);
  }
}

// 0x0051e25c FUN_0051e25c (CL_D3DX_FetchRow_Q8W8V8U8_0051e25c)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3DX_FetchRow_Q8W8V8U8_0051e25c(
    const void* self, int32_t y, int32_t z, float* out_rgba) {
  const uint8_t* p = static_cast<const uint8_t*>(self);
  int32_t row_pitch = 0, slice_pitch = 0, width = 0, has_ck = 0;
  uint32_t buf_h = 0U;
  std::memcpy(&row_pitch, p + 0x1050U, 4U);
  std::memcpy(&slice_pitch, p + 0x1054U, 4U);
  std::memcpy(&buf_h, p + 0x18U, 4U);
  std::memcpy(&width, p + 0x1058U, 4U);
  std::memcpy(&has_ck, p + 0x10U, 4U);
  const int8_t* s = reinterpret_cast<const int8_t*>(
      cl_ptr32_decode<const uint8_t>(buf_h) + row_pitch * y + slice_pitch * z);
  float* d = out_rgba;
  for (int32_t i = 0; i < width; ++i, s += 4, d += 4) {
    d[0] = static_cast<float>(s[0]) * 0.0078125f;
    d[1] = static_cast<float>(s[1]) * 0.0078125f;
    d[2] = static_cast<float>(s[2]) * 0.0078125f;
    d[3] = static_cast<float>(s[3]) * 0.0078125f;
  }
  if (has_ck != 0) {
    CL_D3DX_ApplyColorKey_0051b7ed(self, d - width * 4);
  }
}

// ============================================================================
// Batch 25 (8 final D3DX8 FetchRow pixel decoders: 0x0051df18..0x0051e68d)
// ============================================================================

// 0x0051df18 FUN_0051df18 (CL_D3DX_FetchRow_L8_0051df18)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3DX_FetchRow_L8_0051df18(
    const void* self, int32_t y, int32_t z, float* out_rgba) {
  const uint8_t* p = static_cast<const uint8_t*>(self);
  int32_t row_pitch = 0, slice_pitch = 0, width = 0, has_ck = 0;
  uint32_t buf_h = 0U;
  std::memcpy(&row_pitch, p + 0x1050U, 4U);
  std::memcpy(&slice_pitch, p + 0x1054U, 4U);
  std::memcpy(&buf_h, p + 0x18U, 4U);
  std::memcpy(&width, p + 0x1058U, 4U);
  std::memcpy(&has_ck, p + 0x10U, 4U);
  const uint8_t* s = cl_ptr32_decode<const uint8_t>(buf_h) + row_pitch * y + slice_pitch * z;
  float* d = out_rgba;
  for (int32_t i = 0; i < width; ++i, ++s, d += 4) {
    const float l = static_cast<float>(*s) * 0.003921569f;
    d[0] = l;
    d[1] = l;
    d[2] = l;
    d[3] = 1.0f;
  }
  if (has_ck != 0) {
    CL_D3DX_ApplyColorKey_0051b7ed(self, d - width * 4);
  }
}

// 0x0051e2f3 FUN_0051e2f3 (CL_D3DX_FetchRow_V16U16_0051e2f3)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3DX_FetchRow_V16U16_0051e2f3(
    const void* self, int32_t y, int32_t z, float* out_rgba) {
  const uint8_t* p = static_cast<const uint8_t*>(self);
  int32_t row_pitch = 0, slice_pitch = 0, width = 0, has_ck = 0;
  uint32_t buf_h = 0U;
  std::memcpy(&row_pitch, p + 0x1050U, 4U);
  std::memcpy(&slice_pitch, p + 0x1054U, 4U);
  std::memcpy(&buf_h, p + 0x18U, 4U);
  std::memcpy(&width, p + 0x1058U, 4U);
  std::memcpy(&has_ck, p + 0x10U, 4U);
  const int16_t* s = reinterpret_cast<const int16_t*>(
      cl_ptr32_decode<const uint8_t>(buf_h) + row_pitch * y + slice_pitch * z);
  float* d = out_rgba;
  for (int32_t i = 0; i < width; ++i, s += 2, d += 4) {
    d[0] = static_cast<float>(s[0]) * 3.0517578e-05f;
    d[1] = static_cast<float>(s[1]) * 3.0517578e-05f;
    d[2] = 0.0f;
    d[3] = 1.0f;
  }
  if (has_ck != 0) {
    CL_D3DX_ApplyColorKey_0051b7ed(self, d - width * 4);
  }
}

// 0x0051e376 FUN_0051e376 (CL_D3DX_FetchRow_W11V11U10_0051e376)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3DX_FetchRow_W11V11U10_0051e376(
    const void* self, int32_t y, int32_t z, float* out_rgba) {
  const uint8_t* p = static_cast<const uint8_t*>(self);
  int32_t row_pitch = 0, slice_pitch = 0, width = 0, has_ck = 0;
  uint32_t buf_h = 0U;
  std::memcpy(&row_pitch, p + 0x1050U, 4U);
  std::memcpy(&slice_pitch, p + 0x1054U, 4U);
  std::memcpy(&buf_h, p + 0x18U, 4U);
  std::memcpy(&width, p + 0x1058U, 4U);
  std::memcpy(&has_ck, p + 0x10U, 4U);
  const uint32_t* s = reinterpret_cast<const uint32_t*>(
      cl_ptr32_decode<const uint8_t>(buf_h) + row_pitch * y + slice_pitch * z);
  float* d = out_rgba;
  for (int32_t i = 0; i < width; ++i, ++s, d += 4) {
    const uint32_t u = *s;
    const int16_t u_s = static_cast<int16_t>(static_cast<uint16_t>(u & 0x3ffU) << 6U) >> 6;
    const int16_t v_s = static_cast<int16_t>(static_cast<uint16_t>((u >> 10U) & 0x7ffU) << 5U) >> 5;
    const int16_t w_s = static_cast<int16_t>(static_cast<int32_t>(u) >> 21);
    d[0] = static_cast<float>(u_s) * 0.001953125f;
    d[1] = static_cast<float>(v_s) * 0.0009765625f;
    d[2] = static_cast<float>(w_s) * 0.0009765625f;
    d[3] = 1.0f;
  }
  if (has_ck != 0) {
    CL_D3DX_ApplyColorKey_0051b7ed(self, d - width * 4);
  }
}

// 0x0051e430 FUN_0051e430 (CL_D3DX_FetchRow_A2W10V10U10_0051e430)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3DX_FetchRow_A2W10V10U10_0051e430(
    const void* self, int32_t y, int32_t z, float* out_rgba) {
  const uint8_t* p = static_cast<const uint8_t*>(self);
  int32_t row_pitch = 0, slice_pitch = 0, width = 0, has_ck = 0;
  uint32_t buf_h = 0U;
  std::memcpy(&row_pitch, p + 0x1050U, 4U);
  std::memcpy(&slice_pitch, p + 0x1054U, 4U);
  std::memcpy(&buf_h, p + 0x18U, 4U);
  std::memcpy(&width, p + 0x1058U, 4U);
  std::memcpy(&has_ck, p + 0x10U, 4U);
  const uint32_t* s = reinterpret_cast<const uint32_t*>(
      cl_ptr32_decode<const uint8_t>(buf_h) + row_pitch * y + slice_pitch * z);
  float* d = out_rgba;
  for (int32_t i = 0; i < width; ++i, ++s, d += 4) {
    const uint32_t u = *s;
    const int16_t u_s = static_cast<int16_t>(static_cast<uint16_t>(u & 0x3ffU) << 6U) >> 6;
    const int16_t v_s = static_cast<int16_t>(static_cast<uint16_t>((u >> 10U) & 0x3ffU) << 6U) >> 6;
    const int16_t w_s = static_cast<int16_t>(static_cast<uint16_t>((u >> 20U) & 0x3ffU) << 6U) >> 6;
    d[0] = static_cast<float>(u_s) * 0.001953125f;
    d[1] = static_cast<float>(v_s) * 0.001953125f;
    d[2] = static_cast<float>(w_s) * 0.001953125f;
    d[3] = static_cast<float>(u >> 30U) * 0.33333334f;
  }
  if (has_ck != 0) {
    CL_D3DX_ApplyColorKey_0051b7ed(self, d - width * 4);
  }
}

// 0x0051e503 FUN_0051e503 (CL_D3DX_FetchRow_L16_0051e503)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3DX_FetchRow_L16_0051e503(
    const void* self, int32_t y, int32_t z, float* out_rgba) {
  const uint8_t* p = static_cast<const uint8_t*>(self);
  int32_t row_pitch = 0, slice_pitch = 0, width = 0, has_ck = 0;
  uint32_t buf_h = 0U;
  std::memcpy(&row_pitch, p + 0x1050U, 4U);
  std::memcpy(&slice_pitch, p + 0x1054U, 4U);
  std::memcpy(&buf_h, p + 0x18U, 4U);
  std::memcpy(&width, p + 0x1058U, 4U);
  std::memcpy(&has_ck, p + 0x10U, 4U);
  const uint16_t* s = reinterpret_cast<const uint16_t*>(
      cl_ptr32_decode<const uint8_t>(buf_h) + row_pitch * y + slice_pitch * z);
  float* d = out_rgba;
  for (int32_t i = 0; i < width; ++i, ++s, d += 4) {
    const float l = static_cast<float>(*s) * 1.5259022e-05f;
    d[0] = l;
    d[1] = l;
    d[2] = l;
    d[3] = 1.0f;
  }
  if (has_ck != 0) {
    CL_D3DX_ApplyColorKey_0051b7ed(self, d - width * 4);
  }
}

// 0x0051e573 FUN_0051e573 (CL_D3DX_FetchRow_A16L16_0051e573)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3DX_FetchRow_A16L16_0051e573(
    const void* self, int32_t y, int32_t z, float* out_rgba) {
  const uint8_t* p = static_cast<const uint8_t*>(self);
  int32_t row_pitch = 0, slice_pitch = 0, width = 0, has_ck = 0;
  uint32_t buf_h = 0U;
  std::memcpy(&row_pitch, p + 0x1050U, 4U);
  std::memcpy(&slice_pitch, p + 0x1054U, 4U);
  std::memcpy(&buf_h, p + 0x18U, 4U);
  std::memcpy(&width, p + 0x1058U, 4U);
  std::memcpy(&has_ck, p + 0x10U, 4U);
  const uint16_t* s = reinterpret_cast<const uint16_t*>(
      cl_ptr32_decode<const uint8_t>(buf_h) + row_pitch * y + slice_pitch * z);
  float* d = out_rgba;
  for (int32_t i = 0; i < width; ++i, s += 2, d += 4) {
    const float l = static_cast<float>(s[0]) * 1.5259022e-05f;
    d[0] = l;
    d[1] = l;
    d[2] = l;
    d[3] = static_cast<float>(s[1]) * 1.5259022e-05f;
  }
  if (has_ck != 0) {
    CL_D3DX_ApplyColorKey_0051b7ed(self, d - width * 4);
  }
}

// 0x0051e601 FUN_0051e601 (CL_D3DX_FetchRow_R16G16B16_0051e601)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3DX_FetchRow_R16G16B16_0051e601(
    const void* self, int32_t y, int32_t z, float* out_rgba) {
  const uint8_t* p = static_cast<const uint8_t*>(self);
  int32_t row_pitch = 0, slice_pitch = 0, row_bytes = 0, width = 0, has_ck = 0;
  uint32_t buf_h = 0U;
  std::memcpy(&row_pitch, p + 0x1050U, 4U);
  std::memcpy(&slice_pitch, p + 0x1054U, 4U);
  std::memcpy(&buf_h, p + 0x18U, 4U);
  std::memcpy(&row_bytes, p + 0x1064U, 4U);
  std::memcpy(&width, p + 0x1058U, 4U);
  std::memcpy(&has_ck, p + 0x10U, 4U);
  const uint8_t* base = cl_ptr32_decode<const uint8_t>(buf_h) + row_pitch * y + slice_pitch * z;
  const uint16_t* s = reinterpret_cast<const uint16_t*>(base);
  const uint16_t* end = reinterpret_cast<const uint16_t*>(base + row_bytes);
  float* d = out_rgba;
  for (; s < end; s += 3, d += 4) {
    d[0] = static_cast<float>(s[2]) * 1.5259022e-05f;
    d[1] = static_cast<float>(s[1]) * 1.5259022e-05f;
    d[2] = static_cast<float>(s[0]) * 1.5259022e-05f;
    d[3] = 1.0f;
  }
  if (has_ck != 0) {
    CL_D3DX_ApplyColorKey_0051b7ed(self, d - width * 4);
  }
}

// 0x0051e68d FUN_0051e68d (CL_D3DX_FetchRow_A16R16G16B16_0051e68d)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3DX_FetchRow_A16R16G16B16_0051e68d(
    const void* self, int32_t y, int32_t z, float* out_rgba) {
  const uint8_t* p = static_cast<const uint8_t*>(self);
  int32_t row_pitch = 0, slice_pitch = 0, width = 0, has_ck = 0;
  uint32_t buf_h = 0U;
  std::memcpy(&row_pitch, p + 0x1050U, 4U);
  std::memcpy(&slice_pitch, p + 0x1054U, 4U);
  std::memcpy(&buf_h, p + 0x18U, 4U);
  std::memcpy(&width, p + 0x1058U, 4U);
  std::memcpy(&has_ck, p + 0x10U, 4U);
  const uint16_t* s = reinterpret_cast<const uint16_t*>(
      cl_ptr32_decode<const uint8_t>(buf_h) + row_pitch * y + slice_pitch * z);
  float* d = out_rgba;
  for (int32_t i = 0; i < width; ++i, s += 4, d += 4) {
    d[0] = static_cast<float>(s[2]) * 1.5259022e-05f;
    d[1] = static_cast<float>(s[1]) * 1.5259022e-05f;
    d[2] = static_cast<float>(s[0]) * 1.5259022e-05f;
    d[3] = static_cast<float>(s[3]) * 1.5259022e-05f;
  }
  if (has_ck != 0) {
    CL_D3DX_ApplyColorKey_0051b7ed(self, d - width * 4);
  }
}

// ============================================================================
// Batch 26 (9 pure RingBuf R/W, libogg packetout, MDCT generic, CBaseList Find)
// ============================================================================

// 0x005258fd FUN_005258fd (CL_Png_SetInfoSrgbAndGamma_005258fd)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Png_SetInfoSrgbAndGamma_005258fd(
    const void* png_ptr, void* info_ptr, uint8_t intent) {
  if (png_ptr != nullptr && info_ptr != nullptr) { // 0x525900: cmpl $0x0,0x8(%ebp); je 0x525934
    CL_Png_SetInfoSrgb_005258e2(png_ptr, info_ptr, intent);
    const uint64_t gbits = 0x3fdd1758e0000000ULL;
    double g = 0.0;
    std::memcpy(&g, &gbits, 8U);
    CL_Png_SetInfoGamma_00525802(png_ptr, info_ptr, g);
  }
}

#if !defined(CL_VITA)  // excluded third-party lib (D3DX/zlib/png/CRT/DirectShow)
// 0x00561e80 FUN_00561e80 (CL_RingBuf_Write_00561e80)
// @verified: emu_ab
// @vita: no
extern "C" uint32_t CL_CDECL CL_RingBuf_Write_00561e80(
    void* self, const void* src, uint32_t len) {
  uint8_t* p = static_cast<uint8_t*>(self);
  uint32_t buf_h = 0U;
  int32_t cap = 0, rd = 0, wr = 0;
  std::memcpy(&buf_h, p + 0x00U, 4U);
  std::memcpy(&cap, p + 0x04U, 4U);
  std::memcpy(&rd, p + 0x08U, 4U);
  std::memcpy(&wr, p + 0x0cU, 4U);
  int32_t used = 0;
  if (wr != rd) {
    used = wr - rd;
    if (used < 0) {
      used += cap;
    }
  }
  uint32_t to_write = len;
  if (cap - used < static_cast<int32_t>(len)) {
    to_write = static_cast<uint32_t>(cap - used);
  }
  if (to_write == 0U) {
    return 0U;
  }
  uint8_t* buf = cl_ptr32_decode<uint8_t>(buf_h);
  const uint8_t* s = static_cast<const uint8_t*>(src);
  uint32_t first = 0U;
  if (cap < wr + static_cast<int32_t>(to_write)) {
    first = static_cast<uint32_t>(cap - wr);
    if (to_write < first) {
      first = to_write;
    }
    if (first != 0U) {
      std::memcpy(buf + wr, s, first);
    }
    if (CL_RingBuf_AdvanceWrite_00562150(self, static_cast<int32_t>(first)) == 0U) {
      return 0U;
    }
    if (first == to_write) {
      return to_write;
    }
  }
  std::memcpy(&wr, p + 0x0cU, 4U);
  const uint32_t rem = to_write - first;
  if (rem != 0U) {
    std::memcpy(buf + wr, s + first, rem);
  }
  CL_RingBuf_AdvanceWrite_00562150(self, static_cast<int32_t>(rem));
  return to_write;
}

// 0x00561f80 FUN_00561f80 (CL_RingBuf_Read_00561f80)
// @verified: emu_ab
// @vita: no
extern "C" uint32_t CL_CDECL CL_RingBuf_Read_00561f80(
    void* self, void* dst, uint32_t len) {
  uint8_t* p = static_cast<uint8_t*>(self);
  uint32_t buf_h = 0U;
  int32_t cap = 0, rd = 0, wr = 0;
  std::memcpy(&buf_h, p + 0x00U, 4U);
  std::memcpy(&cap, p + 0x04U, 4U);
  std::memcpy(&rd, p + 0x08U, 4U);
  std::memcpy(&wr, p + 0x0cU, 4U);
  int32_t avail = 0;
  if (wr != rd) {
    avail = wr - rd;
    if (avail < 0) {
      avail += cap;
    }
  }
  uint32_t to_read = len;
  if (avail < static_cast<int32_t>(len)) {
    to_read = static_cast<uint32_t>(avail);
  }
  if (to_read == 0U) {
    return 0U;
  }
  const uint8_t* buf = cl_ptr32_decode<const uint8_t>(buf_h);
  uint8_t* d = static_cast<uint8_t*>(dst);
  uint32_t first = 0U;
  if (wr < rd) {
    first = static_cast<uint32_t>(cap - rd);
    if (to_read < first) {
      first = to_read;
    }
    if (first != 0U) {
      std::memcpy(d, buf + rd, first);
    }
    if (CL_RingBuf_AdvanceRead_00562090(self, static_cast<int32_t>(first)) == 0U) {
      return 0U;
    }
    if (first == to_read) {
      return to_read;
    }
  }
  std::memcpy(&rd, p + 0x08U, 4U);
  const uint32_t rem = to_read - first;
  if (rem != 0U) {
    std::memcpy(d + first, buf + rd, rem);
  }
  CL_RingBuf_AdvanceRead_00562090(self, static_cast<int32_t>(rem));
  return to_read;
}

// 0x00562b50 FUN_00562b50 (CL_OggStream_ResetSerialNo_00562b50)
// @verified: emu_ab
// @vita: no
extern "C" int32_t CL_CDECL CL_OggStream_ResetSerialNo_00562b50(void* os, uint32_t serialno) {
  CL_OggStream_Reset_00562b00(os);
  std::memcpy(static_cast<uint8_t*>(os) + 0x150U, &serialno, 4U);
  return 0;
}

// 0x00562b90 FUN_00562b90 (CL_OggStream_PacketOut_00562b90)
// @verified: emu_ab
// @vita: no
extern "C" int32_t CL_CDECL CL_OggStream_PacketOut_00562b90(
    void* os, void* op, int32_t adv) {
  uint8_t* p = static_cast<uint8_t*>(os);
  int32_t lacing_fill = 0, lacing_returned = 0;
  std::memcpy(&lacing_fill, p + 0x20U, 4U);
  std::memcpy(&lacing_returned, p + 0x24U, 4U);
  if (lacing_fill <= lacing_returned) {
    return 0;
  }
  uint32_t lacing_h = 0U;
  std::memcpy(&lacing_h, p + 0x10U, 4U);
  const uint32_t* lacing = cl_ptr32_decode<const uint32_t>(lacing_h);
  const uint32_t v0 = lacing[lacing_returned];
  if ((v0 & 0x400U) != 0U) {
    uint64_t pno = 0ULL;
    std::memcpy(&pno, p + 0x158U, 8U);
    pno += 1ULL;
    lacing_returned += 1;
    std::memcpy(p + 0x158U, &pno, 8U);
    std::memcpy(p + 0x24U, &lacing_returned, 4U);
    return -1;
  }
  if (op == nullptr && adv == 0) { // 0x562be2: test %esi,%esi; jne 0x562bf7
    return 1;
  }
  uint32_t bytes = v0 & 0xffU;
  uint32_t eos = v0 & 0x200U;
  int32_t idx = lacing_returned;
  if (bytes == 0xffU) {
    uint32_t val = 0U;
    do {
      idx += 1;
      const uint32_t lv = lacing[idx];
      val = lv & 0xffU;
      if ((lv & 0x200U) != 0U) {
        eos = 0x200U;
      }
      bytes += val;
    } while (val == 0xffU);
  }
  if (op != nullptr) { // 0x562c48: test %esi,%esi; je 0x562c82
    uint8_t* o = static_cast<uint8_t*>(op);
    uint32_t body_h = 0U, body_ret = 0U, gran_h = 0U;
    uint64_t pno = 0ULL;
    std::memcpy(&body_h, p + 0x00U, 4U);
    std::memcpy(&body_ret, p + 0x0cU, 4U);
    std::memcpy(&gran_h, p + 0x14U, 4U);
    std::memcpy(&pno, p + 0x158U, 8U);
    const uint32_t pkt_ptr = body_h + body_ret;
    const uint32_t bos = v0 & 0x100U;
    const uint8_t* gran = cl_ptr32_decode<const uint8_t>(gran_h) + static_cast<size_t>(idx) * 8U;
    std::memcpy(o + 0x00U, &pkt_ptr, 4U);
    std::memcpy(o + 0x04U, &bytes, 4U);
    std::memcpy(o + 0x08U, &bos, 4U);
    std::memcpy(o + 0x0cU, &eos, 4U);
    std::memcpy(o + 0x10U, gran, 8U);
    std::memcpy(o + 0x18U, &pno, 8U);
  }
  if (adv != 0) {
    uint32_t body_ret = 0U;
    uint64_t pno = 0ULL;
    std::memcpy(&body_ret, p + 0x0cU, 4U);
    std::memcpy(&pno, p + 0x158U, 8U);
    body_ret += bytes;
    pno += 1ULL;
    const int32_t next_ret = idx + 1;
    std::memcpy(p + 0x0cU, &body_ret, 4U);
    std::memcpy(p + 0x158U, &pno, 8U);
    std::memcpy(p + 0x24U, &next_ret, 4U);
  }
  return 1;
}

// 0x0056ab70 FUN_0056ab70 (CL_Vorbis_MdctButterflyGeneric_0056ab70)
// @verified: emu_ab
// @vita: no
extern "C" void CL_CDECL CL_Vorbis_MdctButterflyGeneric_0056ab70(
    const float* trig, float* x, int32_t points, int32_t trigint) {
  float* x1 = x + points - 8;
  float* x2 = x + (points >> 1) - 8;
  const float* t = trig;
  do {
    for (int32_t k = 6; k >= 0; k -= 2) {
      const float r0 = x1[k] - x2[k];
      const float r1 = x1[k + 1] - x2[k + 1];
      x1[k] = x1[k] + x2[k];
      x1[k + 1] = x2[k + 1] + x1[k + 1];
      x2[k] = r0 * t[0] + r1 * t[1];
      x2[k + 1] = r1 * t[0] - r0 * t[1];
      t += trigint;
    }
    x1 -= 8;
    x2 -= 8;
  } while (x2 >= x);
}

// 0x0057b400 FUN_0057b400 (CL_BaseList_FindNode_0057b400)
// @verified: emu_ab
// @vita: no
extern "C" uint32_t CL_CDECL CL_BaseList_FindNode_0057b400(const void* self, uint32_t target) {
  uint32_t node_h = CL_BaseList_GetHead_0057b3b0(self);
  while (node_h != 0U) {
    const void* node = cl_ptr32_decode<const void>(node_h);
    if (CL_BaseList_GetNodeData_0057b3e0(node) == target) {
      return node_h;
    }
    std::memcpy(&node_h, static_cast<const uint8_t*>(node) + 0x04U, 4U);
  }
  return 0U;
}

// 0x0057b530 FUN_0057b530 (CL_MediaType_InitThunk_0057b530)
// @verified: emu_ab
// @vita: no
extern "C" void CL_CDECL CL_MediaType_InitThunk_0057b530(void* self) {
  CL_MediaType_Init_0057b610(self);
}

// 0x0057b820 FUN_0057b820 (CL_SetOutOne_0057b820)
// @verified: emu_ab
// @vita: no
extern "C" uint32_t CL_CDECL CL_SetOutOne_0057b820(const void* unused, uint32_t* out_val) {
  (void)unused;
  if (out_val == nullptr) { // 0x57b824: test %eax,%eax; jne 0x57b830
    return 0x80004003U;
  }
  *out_val = 1U;
  return 0U;
}

// =========================================================================
// Batch 27 (w1-hi-batch27): libogg packetout/peek, oggpack look/read,
//   MovieObj init, NoOp, libpng BGR/transform/dither, D3DX unpremultiply
// =========================================================================

static constexpr uint32_t kOggPackMask_0062e1c8[33] = {
    0x00000000U, 0x00000001U, 0x00000003U, 0x00000007U, 0x0000000fU, 0x0000001fU, 0x0000003fU,
    0x0000007fU, 0x000000ffU, 0x000001ffU, 0x000003ffU, 0x000007ffU, 0x00000fffU, 0x00001fffU,
    0x00003fffU, 0x00007fffU, 0x0000ffffU, 0x0001ffffU, 0x0003ffffU, 0x0007ffffU, 0x000fffffU,
    0x001fffffU, 0x003fffffU, 0x007fffffU, 0x00ffffffU, 0x01ffffffU, 0x03ffffffU, 0x07ffffffU,
    0x0fffffffU, 0x1fffffffU, 0x3fffffffU, 0x7fffffffU, 0xffffffffU,
};

// 0x00562b70 FUN_00562b70 (CL_OggStream_PacketOut_00562b70)
// @verified: emu_ab
// @vita: no
extern "C" int32_t CL_CDECL CL_OggStream_PacketOut_00562b70(void* os, void* op) {
  return CL_OggStream_PacketOut_00562b90(os, op, 1);
}

// 0x00562cc0 FUN_00562cc0 (CL_OggStream_PacketPeek_00562cc0)
// @verified: emu_ab
// @vita: no
extern "C" int32_t CL_CDECL CL_OggStream_PacketPeek_00562cc0(void* os, void* op) {
  return CL_OggStream_PacketOut_00562b90(os, op, 0);
}

// 0x00567760 FUN_00567760 (CL_OggPack_Look_00567760)
// @verified: emu_ab
// @vita: no
extern "C" uint32_t CL_CDECL CL_OggPack_Look_00567760(const int32_t* b, int32_t bits) {
  const int32_t endbit = b[1];
  const int32_t total_bits = bits + endbit;
  if (b[4] <= b[0] + 4 && b[4] * 8 < total_bits + b[0] * 8) {
    return 0xffffffffU;
  }
  const uint8_t* ptr = cl_ptr32_decode<const uint8_t>(static_cast<uint32_t>(b[3]));
  uint32_t ret = static_cast<uint32_t>(ptr[0] >> (static_cast<uint32_t>(endbit) & 0x1fU));
  if (total_bits > 8) {
    const uint32_t shift_base = static_cast<uint32_t>(static_cast<uint8_t>(endbit));
    ret |= static_cast<uint32_t>(ptr[1]) << ((8U - shift_base) & 0x1fU);
    if (total_bits > 16) {
      ret |= static_cast<uint32_t>(ptr[2]) << ((16U - shift_base) & 0x1fU);
      if (total_bits > 24) {
        ret |= static_cast<uint32_t>(ptr[3]) << ((24U - shift_base) & 0x1fU);
        if (total_bits > 32 && endbit != 0) {
          ret |= static_cast<uint32_t>(ptr[4]) << ((32U - shift_base) & 0x1fU);
        }
      }
    }
  }
  return ret & kOggPackMask_0062e1c8[bits];
}

// 0x00567840 FUN_00567840 (CL_OggPack_Read_00567840)
// @verified: emu_ab
// @vita: no
extern "C" uint32_t CL_CDECL CL_OggPack_Read_00567840(int32_t* b, int32_t bits) {
  const int32_t endbit = b[1];
  const int32_t total_bits = bits + endbit;
  const uint8_t* ptr = cl_ptr32_decode<const uint8_t>(static_cast<uint32_t>(b[3]));
  uint32_t ret = 0xffffffffU;
  if (b[0] + 4 < b[4] || (total_bits + b[0] * 8) <= b[4] * 8) {
    ret = static_cast<uint32_t>(ptr[0] >> (static_cast<uint32_t>(endbit) & 0x1fU));
    if (total_bits > 8) {
      const uint32_t shift_base = static_cast<uint32_t>(static_cast<uint8_t>(endbit));
      ret |= static_cast<uint32_t>(ptr[1]) << ((8U - shift_base) & 0x1fU);
      if (total_bits > 16) {
        ret |= static_cast<uint32_t>(ptr[2]) << ((16U - shift_base) & 0x1fU);
        if (total_bits > 24) {
          ret |= static_cast<uint32_t>(ptr[3]) << ((24U - shift_base) & 0x1fU);
          if (total_bits > 32 && endbit != 0) {
            ret |= static_cast<uint32_t>(ptr[4]) << ((32U - shift_base) & 0x1fU);
          }
        }
      }
    }
    ret &= kOggPackMask_0062e1c8[bits];
  }
  b[1] = total_bits & 7;
  const int32_t adv = (total_bits + ((total_bits >> 31) & 7)) >> 3;
  b[3] = static_cast<int32_t>(cl_ptr32_encode(ptr + adv));
  b[0] += adv;
  return ret;
}

// 0x00571c20 FUN_00571c20 (CL_MovieObj_InitFields_00571c20)
// @verified: emu_ab
// @vita: no
extern "C" void CL_CDECL CL_MovieObj_InitFields_00571c20(uint32_t* self) {
  self[0x42] = 0U;
  self[0x44] = 0U;
  self[0x43] = 0U;
  self[0x45] = 0U;
  reinterpret_cast<uint8_t*>(self + 0x46)[0] = 0U;
  self[0x47] = 0U;
  self[0x48] = 0U;
  self[0x49] = 0U;
  self[0x4a] = 0U;
  self[0x4b] = 0U;
  self[0x4c] = 0U;
  self[0x4d] = 0U;
  self[0x4e] = 0U;
  self[0x4f] = 0U;
  self[0x50] = 0U;
  self[0x51] = 0U;
  self[0x52] = 0U;
  self[0x53] = 0U;
  self[0x54] = 0U;
  self[0x55] = 0U;
  self[0x5a] = 0U;
  self[0x5b] = 0U;
  reinterpret_cast<uint8_t*>(self + 0x5c)[0] = 0U;
  self[100] = 0U;
  self[0x65] = 0xffffffffU;
  for (int32_t i = 0; i < 2; ++i) {
    self[0x56 + i] = 0U;
    self[0x58 + i] = 0U;
  }
  self[0x5d] = 0U;
  self[0x5e] = 0U;
  for (int32_t i = 0; i < 0x41; ++i) {
    self[i] = 0U;
  }
}

// 0x0057cd20 FUN_0057cd20 (CL_NoOp_0057cd20)
// @verified: emu_ab
// @vita: no
extern "C" void CL_CDECL CL_NoOp_0057cd20() {
}
#endif  // !defined(CL_VITA)

// 0x0052418c FUN_0052418c (CL_Png_DoBgr_0052418c)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Png_DoBgr_0052418c(const int32_t* row_info, uint8_t* row) {
  const uint8_t color_type = reinterpret_cast<const uint8_t*>(row_info)[8];
  if ((color_type & 2U) == 0U) {
    return;
  }
  int32_t width = row_info[0];
  const uint8_t bit_depth = reinterpret_cast<const uint8_t*>(row_info)[9];
  if (bit_depth == 8U) {
    if (color_type == 2U) {
      while (width != 0) {
        const uint8_t tmp = row[0];
        row[0] = row[2];
        row[2] = tmp;
        row += 3;
        --width;
      }
    } else if (color_type == 6U) {
      while (width != 0) {
        const uint8_t tmp = row[0];
        row[0] = row[2];
        row[2] = tmp;
        row += 4;
        --width;
      }
    }
  } else if (bit_depth == 16U) {
    if (color_type == 2U) {
      while (width != 0) {
        uint8_t tmp = row[0];
        row[0] = row[4];
        row[4] = tmp;
        tmp = row[1];
        row[1] = row[5];
        row[5] = tmp;
        row += 6;
        --width;
      }
    } else if (color_type == 6U) {
      while (width != 0) {
        uint8_t tmp = row[0];
        row[0] = row[4];
        row[4] = tmp;
        tmp = row[1];
        row[1] = row[5];
        row[5] = tmp;
        row += 8;
        --width;
      }
    }
  }
}

// 0x0052428a FUN_0052428a (CL_Png_ReadTransformInfo_0052428a)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Png_ReadTransformInfo_0052428a(const void* png_ptr_v, void* info_ptr_v) {
  const auto* png = static_cast<const uint8_t*>(png_ptr_v);
  auto* info = static_cast<uint8_t*>(info_ptr_v);
  if ((png[0x61] & 0x10U) != 0U) {
    uint16_t num_trans = 0U;
    std::memcpy(&num_trans, png + 0x10a, 2U);
    if (info[0x19] == 3U) {
      info[0x19] = static_cast<uint8_t>((num_trans != 0U ? 4U : 0U) + 2U);
      info[0x18] = 8U;
    } else {
      if (num_trans != 0U) {
        info[0x19] = static_cast<uint8_t>(info[0x19] | 4U);
      }
      if (info[0x18] < 8U) {
        info[0x18] = 8U;
      }
    }
    const uint16_t zero16 = 0U;
    std::memcpy(info + 0x16, &zero16, 2U);
  }
  if ((png[0x61] & 0x20U) != 0U) {
    uint32_t bg = 0U;
    std::memcpy(&bg, png + 0x130, 4U);
    std::memcpy(info + 0x28, &bg, 4U);
  }
  if ((png[0x61] & 4U) != 0U && info[0x18] == 16U) {
    info[0x18] = 8U;
  }
  if ((png[0x60] & 0x40U) != 0U) {
    uint32_t palette_lookup = 0U;
    std::memcpy(&palette_lookup, png + 0x174, 4U);
    if ((info[0x19] == 2U || info[0x19] == 6U) && palette_lookup != 0U && info[0x18] == 8U) {
      info[0x19] = 3U;
    }
  }
  if ((png[0x60] & 4U) != 0U && info[0x18] < 8U) {
    info[0x18] = 8U;
  }
  const uint8_t color_type = info[0x19];
  if (color_type == 3U || (color_type & 2U) == 0U) {
    info[0x1d] = 1U;
  } else {
    info[0x1d] = 3U;
  }
  if ((color_type & 4U) != 0U) {
    info[0x1d] = static_cast<uint8_t>(info[0x1d] + 1U);
  }
  if ((png[0x61] & 0x80U) != 0U && (color_type == 2U || color_type == 0U)) {
    info[0x1d] = static_cast<uint8_t>(info[0x1d] + 1U);
  }
  const uint8_t pixel_depth = static_cast<uint8_t>(info[0x18] * info[0x1d]);
  info[0x1e] = pixel_depth;
  uint32_t width = 0U;
  std::memcpy(&width, info, 4U);
  const uint32_t rowbytes = (static_cast<uint32_t>(pixel_depth) * width + 7U) >> 3;
  std::memcpy(info + 0x0c, &rowbytes, 4U);
}

// 0x00525120 FUN_00525120 (CL_Png_DoDither_00525120)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Png_DoDither_00525120(void* row_info_v, uint8_t* row,
                                                 const uint8_t* palette_lookup,
                                                 const uint8_t* dither_index) {
  auto* ri_u8 = static_cast<uint8_t*>(row_info_v);
  auto* ri_u32 = static_cast<uint32_t*>(row_info_v);
  const uint8_t color_type = ri_u8[8];
  const uint8_t bit_depth = ri_u8[9];
  uint32_t width = ri_u32[0];
  if (color_type == 2U && palette_lookup != nullptr && bit_depth == 8U) { // 0x525138: cmpl $0x0,0x10(%ebp); je 0x5251ab
    uint8_t* dst = row;
    const uint8_t* src = row;
    for (uint32_t i = width; i != 0U; --i) {
      const uint32_t r = src[0];
      const uint32_t g = src[1];
      const uint32_t b = src[2];
      src += 3;
      const uint32_t idx = ((((r & 0xf8U) << 5) | (g & 0xf8U)) << 2) | (b >> 3);
      *dst++ = palette_lookup[idx];
    }
  } else if (color_type == 6U && palette_lookup != nullptr && bit_depth == 8U) { // 0x5251b0: cmpl $0x0,0x10(%ebp); je 0x525204
    uint8_t* dst = row;
    const uint8_t* src = row;
    for (uint32_t i = width; i != 0U; --i) {
      const uint32_t r = src[0];
      const uint32_t g = src[1];
      const uint32_t b = src[2];
      src += 4;
      const uint32_t idx = ((((r & 0xf8U) << 5) | (g & 0xf8U)) << 2) | (b >> 3);
      *dst++ = palette_lookup[idx];
    }
  } else {
    if (color_type != 3U || dither_index == nullptr || bit_depth != 8U) { // 0x52520c: test %esi,%esi; je 0x525229
      return;
    }
    for (uint32_t i = width; i != 0U; --i) {
      *row = dither_index[*row];
      ++row;
    }
    return;
  }
  ri_u8[11] = ri_u8[9];
  ri_u8[8] = 3U;
  ri_u8[10] = 1U;
  ri_u32[1] = (static_cast<uint32_t>(ri_u8[9]) * width + 7U) >> 3;
}

// 0x00525b5b FUN_00525b5b (CL_D3DX_UnpremultiplyAlpha16_00525b5b)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_D3DX_UnpremultiplyAlpha16_00525b5b(float* rgba16) {
  for (int32_t i = 0; i < 16; ++i) {
    const float a = rgba16[3];
    if (a == 0.0f) {
      rgba16[0] = 0.0f;
      rgba16[1] = 0.0f;
      rgba16[2] = 0.0f;
    } else if (a < 1.0f) {
      const float inv_a = 1.0f / a;
      rgba16[0] = (a <= rgba16[0]) ? 1.0f : (inv_a * rgba16[0]);
      rgba16[1] = (a <= rgba16[1]) ? 1.0f : (inv_a * rgba16[1]);
      rgba16[2] = (a <= rgba16[2]) ? 1.0f : (inv_a * rgba16[2]);
    }
    rgba16 += 4;
  }
  return 0U;
}

// =========================================================================
// Batch 28 (w1-hi-batch28): D3DX StoreRowUYVY/InitDxtAlpha/Mat4Mul/UnpackR5G6B5/
//   PremultiplyAlpha16, libpng DoUnpack, libjpeg PrescanQuantize,
//   libogg ChecksumSet, Vorbis ApplyWindow, DirectShow MediaType Equals
// =========================================================================

// 0x0051e8d5 FUN_0051e8d5 (CL_D3DX_StoreRowUYVY_0051e8d5)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_D3DX_StoreRowUYVY_0051e8d5(void* self_v) {
  auto* self = static_cast<uint8_t*>(self_v);
  uint32_t dirty = 0U;
  uint32_t has_data = 0U;
  std::memcpy(&dirty, self + 0x108c, 4U);
  std::memcpy(&has_data, self + 0x1090, 4U);
  if (dirty != 0U && has_data != 0U) {
    uint32_t x = 0U;
    uint32_t x_end = 0U;
    int32_t y = 0;
    int32_t z = 0;
    int32_t row_pitch = 0;
    int32_t slice_pitch = 0;
    uint32_t base_h = 0U;
    uint32_t src_h = 0U;
    uint32_t y_shift = 0U;
    uint32_t uv_shift = 0U;
    std::memcpy(&x, self + 0x1070, 4U);
    std::memcpy(&x_end, self + 0x1078, 4U);
    std::memcpy(&y, self + 0x1074, 4U);
    std::memcpy(&z, self + 0x1080, 4U);
    std::memcpy(&row_pitch, self + 0x1050, 4U);
    std::memcpy(&slice_pitch, self + 0x1054, 4U);
    std::memcpy(&base_h, self + 0x18, 4U);
    std::memcpy(&src_h, self + 0x106c, 4U);
    std::memcpy(&y_shift, self + 0x1094, 4U);
    std::memcpy(&uv_shift, self + 0x1098, 4U);

    auto* dst = reinterpret_cast<uint16_t*>(
        cl_ptr32_decode<uint8_t>(base_h) + z * slice_pitch + y * row_pitch + static_cast<int32_t>(x) * 2);
    const auto* pf = cl_ptr32_decode<const float>(src_h);
    auto clamp255 = [](int32_t v) -> int32_t {
      if (v < 0) return 0;
      if (v > 0xff) return 0xff;
      return v;
    };
    while (x < x_end) {
      int32_t y0 = static_cast<int32_t>(std::lrint(pf[2] * 24.966 + pf[1] * 128.553 + pf[0] * 65.481 + 0.5)) + 0x10;
      int32_t y1 = static_cast<int32_t>(std::lrint(pf[5] * 128.553 + pf[6] * 24.966 + pf[4] * 65.481 + 0.5)) + 0x10;
      int32_t u = static_cast<int32_t>(std::lrint(((pf[2] * 112.0 - pf[1] * 74.203) - pf[0] * 37.797) + 0.5)) + 0x80;
      int32_t v = static_cast<int32_t>(std::lrint((pf[0] * 112.0 - (pf[2] * 18.214 + pf[1] * 93.786)) + 0.5)) + 0x80;
      y0 = clamp255(y0);
      y1 = clamp255(y1);
      u = clamp255(u);
      v = clamp255(v);
      dst[0] = static_cast<uint16_t>((y0 << (y_shift & 0x1fU)) | (u << (uv_shift & 0x1fU)));
      dst[1] = static_cast<uint16_t>((y1 << (y_shift & 0x1fU)) | (v << (uv_shift & 0x1fU)));
      x += 2U;
      pf += 8;
      dst += 2;
    }
    const uint32_t zero = 0U;
    std::memcpy(self + 0x108c, &zero, 4U);
  }
  return 0U;
}

// 0x0051f224 FUN_0051f224 (CL_D3DX_InitDxtAlpha_0051f224)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3DX_InitDxtAlpha_0051f224(void* self_v) {
  auto* self = static_cast<uint8_t*>(self_v);
  uint32_t fmt = 0U;
  std::memcpy(&fmt, self + 4, 4U);
  const float alpha_scale = (fmt == 0x32545844U || fmt == 0x33545844U) ? 15.0f : 255.0f;
  const float inv_alpha = 1.0f / alpha_scale;
  std::memcpy(self + 0x106c, &alpha_scale, 4U);
  std::memcpy(self + 0x1070, &inv_alpha, 4U);
  float c[4] = {};
  std::memcpy(c, self + 0x1c, 16U);
  c[0] = static_cast<float>(static_cast<int32_t>(std::lrint(c[0] * 31.0f + 0.5f))) * 0.032258064f;
  c[1] = static_cast<float>(static_cast<int32_t>(std::lrint(c[1] * 63.0f + 0.5f))) * 0.015873017f;
  c[2] = static_cast<float>(static_cast<int32_t>(std::lrint(c[2] * 31.0f + 0.5f))) * 0.032258064f;
  c[3] = static_cast<float>(static_cast<int32_t>(std::lrint(alpha_scale * c[3] + 0.5f))) * inv_alpha;
  std::memcpy(self + 0x1c, c, 16U);
}

// 0x005215d6 FUN_005215d6 (CL_D3DX_Mat4Mul_005215d6)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3DX_Mat4Mul_005215d6(float* out, const float* m1, const float* m2) {
  float tmp[16];
  if (m2 == out) {
    if (m1 != out) {
      for (int32_t c = 0; c < 4; ++c) {
        const double b0 = m2[c];
        const double b1 = m2[c + 4];
        const double b2 = m2[c + 8];
        const double b3 = m2[c + 12];
        for (int32_t r = 0; r < 4; ++r) {
          out[r * 4 + c] = static_cast<float>(b3 * m1[r * 4 + 3] + b1 * m1[r * 4 + 1] +
                                              b0 * m1[r * 4 + 0] + b2 * m1[r * 4 + 2]);
        }
      }
      return;
    }
    std::memcpy(tmp, m2, sizeof(tmp));
    m2 = tmp;
  }
  for (int32_t r = 0; r < 4; ++r) {
    const double a0 = m1[r * 4 + 0];
    const double a1 = m1[r * 4 + 1];
    const double a2 = m1[r * 4 + 2];
    const double a3 = m1[r * 4 + 3];
    for (int32_t c = 0; c < 4; ++c) {
      out[r * 4 + c] = static_cast<float>(a3 * m2[12 + c] + a1 * m2[4 + c] +
                                          a0 * m2[0 + c] + a2 * m2[8 + c]);
    }
  }
}

// 0x00524375 FUN_00524375 (CL_Png_DoUnpack_00524375)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Png_DoUnpack_00524375(void* row_info_v, uint8_t* row) {
  auto* ri_u8 = static_cast<uint8_t*>(row_info_v);
  auto* ri_u32 = static_cast<uint32_t*>(row_info_v);
  const uint8_t bit_depth = ri_u8[9];
  if (bit_depth >= 8U) {
    return;
  }
  const uint32_t width = ri_u32[0];
  if (bit_depth == 1U) {
    const uint8_t* sp = row + ((width - 1U) >> 3);
    uint8_t* dp = row + (width - 1U);
    uint32_t shift = 7U - ((width - 1U) & 7U);
    for (uint32_t i = width; i != 0U; --i) {
      *dp-- = static_cast<uint8_t>((*sp >> (shift & 0x1fU)) & 1U);
      if (shift == 7U) {
        shift = 0U;
        --sp;
      } else {
        ++shift;
      }
    }
  } else if (bit_depth == 2U) {
    const uint8_t* sp = row + ((width - 1U) >> 2);
    uint8_t* dp = row + (width - 1U);
    uint32_t shift = 6U - (((width - 1U) & 3U) * 2U);
    for (uint32_t i = width; i != 0U; --i) {
      *dp-- = static_cast<uint8_t>((*sp >> (shift & 0x1fU)) & 3U);
      if (shift == 6U) {
        shift = 0U;
        --sp;
      } else {
        shift += 2U;
      }
    }
  } else if (bit_depth == 4U) {
    const uint8_t* sp = row + ((width - 1U) >> 1);
    uint8_t* dp = row + (width - 1U);
    uint32_t shift = 4U - (((width - 1U) & 1U) * 4U);
    for (uint32_t i = width; i != 0U; --i) {
      *dp-- = static_cast<uint8_t>((*sp >> (shift & 0x1fU)) & 0xfU);
      if (shift == 4U) {
        shift = 0U;
        --sp;
      } else {
        shift = 4U;
      }
    }
  }
  ri_u8[9] = 8U;
  ri_u8[11] = static_cast<uint8_t>(ri_u8[10] << 3);
  ri_u32[1] = static_cast<uint32_t>(ri_u8[10]) * width;
}

// 0x00525b0f FUN_00525b0f (CL_D3DX_UnpackR5G6B5_00525b0f)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3DX_UnpackR5G6B5_00525b0f(float* out_rgba, uint32_t pixel16) {
  out_rgba[0] = static_cast<float>((pixel16 >> 11) & 0x1fU) * 0.032258064f;
  out_rgba[1] = static_cast<float>((pixel16 >> 5) & 0x3fU) * 0.015873017f;
  out_rgba[2] = static_cast<float>(pixel16 & 0x1fU) * 0.032258064f;
  out_rgba[3] = 1.0f;
}

// 0x00525bd9 FUN_00525bd9 (CL_D3DX_PremultiplyAlpha16_00525bd9)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_D3DX_PremultiplyAlpha16_00525bd9(const float* src16, float* dst16) {
  for (int32_t i = 0; i < 16; ++i) {
    dst16[0] = src16[3] * src16[0];
    dst16[1] = src16[1] * src16[3];
    dst16[2] = src16[2] * src16[3];
    dst16[3] = src16[3];
    src16 += 4;
    dst16 += 4;
  }
  return 0U;
}

// 0x00538150 FUN_00538150 (CL_Jpeg_PrescanQuantize_00538150)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Jpeg_PrescanQuantize_00538150(const void* cinfo_v,
                                                          const uint32_t* input_buf,
                                                          void* output_buf,
                                                          int32_t num_rows) {
  (void)output_buf;
  const auto* cinfo = static_cast<const uint8_t*>(cinfo_v);
  uint32_t width = 0U;
  uint32_t cquantize_h = 0U;
  std::memcpy(&width, cinfo + 0x5c, 4U);
  std::memcpy(&cquantize_h, cinfo + 0x1a4, 4U);
  const auto* cquantize = cl_ptr32_decode<const uint8_t>(cquantize_h);
  uint32_t hist_h = 0U;
  std::memcpy(&hist_h, cquantize + 0x18, 4U);
  const auto* hist = cl_ptr32_decode<const uint32_t>(hist_h);
  for (int32_t row = 0; row < num_rows; ++row) {
    const auto* ptr = cl_ptr32_decode<const uint8_t>(input_buf[row]);
    for (uint32_t col = width; col != 0U; --col) {
      auto* plane = cl_ptr32_decode<int16_t>(hist[ptr[0] >> 3]);
      int16_t* cell = plane + (static_cast<uint32_t>(ptr[1] >> 2) * 0x20U + static_cast<uint32_t>(ptr[2] >> 3));
      *cell = static_cast<int16_t>(*cell + 1);
      if (*cell == 0) {
        *cell = -1;
      }
      ptr += 3;
    }
  }
}

#if !defined(CL_VITA)  // excluded third-party lib (D3DX/zlib/png/CRT/DirectShow)
// 0x00562480 FUN_00562480 (CL_OggPage_ChecksumSet_00562480)
// @verified: emu_ab
// @vita: no
extern "C" void CL_CDECL CL_OggPage_ChecksumSet_00562480(const int32_t* og) {
  if (og == nullptr) { // 0x562486: cmp %edx,%ecx; je 0x562520
    return;
  }
  static const uint32_t* const kCrcTable = []() {
    static uint32_t tbl[256];
    for (uint32_t i = 0U; i < 256U; ++i) {
      uint32_t r = i << 24;
      for (int32_t b = 0; b < 8; ++b) {
        r = (r & 0x80000000U) != 0U ? ((r << 1) ^ 0x04c11db7U) : (r << 1);
      }
      tbl[i] = r;
    }
    return tbl;
  }();
  auto* header = cl_ptr32_decode<uint8_t>(static_cast<uint32_t>(og[0]));
  const int32_t header_len = og[1];
  const auto* body = cl_ptr32_decode<const uint8_t>(static_cast<uint32_t>(og[2]));
  const int32_t body_len = og[3];
  uint32_t crc = 0U;
  header[0x16] = 0U;
  header[0x17] = 0U;
  header[0x18] = 0U;
  header[0x19] = 0U;
  for (int32_t i = 0; i < header_len; ++i) {
    crc = (crc << 8) ^ kCrcTable[(crc >> 24) ^ header[i]];
  }
  for (int32_t i = 0; i < body_len; ++i) {
    crc = (crc << 8) ^ kCrcTable[(crc >> 24) ^ body[i]];
  }
  header[0x16] = static_cast<uint8_t>(crc & 0xffU);
  header[0x17] = static_cast<uint8_t>((crc >> 8) & 0xffU);
  header[0x18] = static_cast<uint8_t>((crc >> 16) & 0xffU);
  header[0x19] = static_cast<uint8_t>((crc >> 24) & 0xffU);
}

// 0x00569d70 FUN_00569d70 (CL_Vorbis_ApplyWindow_00569d70)
// @verified: emu_ab
// @vita: no
extern "C" void CL_CDECL CL_Vorbis_ApplyWindow_00569d70(float* d,
                                                        const uint32_t* window_ptrs,
                                                        const int32_t* blocksizes,
                                                        uint32_t lW,
                                                        int32_t W,
                                                        uint32_t nW) {
  lW = (W != 0) ? lW : 0U;
  nW = (W != 0) ? nW : 0U;
  const int32_t n = blocksizes[W];
  const int32_t ln = blocksizes[lW];
  const int32_t rn = blocksizes[nW];
  const int32_t leftbegin = (n / 4) - (ln / 4);
  const int32_t leftend = leftbegin + (ln / 2);
  const int32_t rightbegin = (n / 2) + (n / 4) - (rn / 4);
  const int32_t rightend = rightbegin + (rn / 2);
  int32_t i = 0;
  for (; i < leftbegin; ++i) {
    d[i] = 0.0f;
  }
  if (i < leftend) {
    const auto* w_left = cl_ptr32_decode<const float>(window_ptrs[lW]);
    for (int32_t j = 0; i < leftend; ++i, ++j) {
      d[i] *= w_left[j];
    }
  }
  if (rightbegin < rightend) {
    const auto* w_right = cl_ptr32_decode<const float>(window_ptrs[nW]);
    int32_t idx = rn / 2;
    for (int32_t r = rightbegin; r < rightend; ++r) {
      --idx;
      d[r] *= w_right[idx];
    }
  }
  for (int32_t r = rightend; r < n; ++r) {
    d[r] = 0.0f;
  }
}

// 0x0057b540 FUN_0057b540 (CL_MediaType_Equals_0057b540)
// @verified: emu_ab
// @vita: no
extern "C" uint32_t CL_CDECL CL_MediaType_Equals_0057b540(const uint32_t* self, const uint32_t* other) {
  if (std::memcmp(self, other, 16U) != 0) {
    return 0U;
  }
  if (std::memcmp(self + 4, other + 4, 16U) != 0) {
    return 0U;
  }
  if (std::memcmp(self + 11, other + 11, 16U) != 0) {
    return 0U;
  }
  if (self[16] != other[16]) {
    return 0U;
  }
  if (self[16] != 0U) {
    const auto* p0 = cl_ptr32_decode<const uint8_t>(self[17]);
    const auto* p1 = cl_ptr32_decode<const uint8_t>(other[17]);
    if (std::memcmp(p0, p1, self[16]) != 0) {
      return 0U;
    }
  }
  return 1U;
}
#endif  // !defined(CL_VITA)

// =========================================================================
// D3DX8 CPU math dispatch initializer (0x00514d6a + callees) for (c) diffs
// =========================================================================

// 0x00514abf FUN_00514abf (CL_D3DX_ReadRegSetting_00514abf)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_D3DX_ReadRegSetting_00514abf(uint32_t type, const char* name, void* out_buf, uint32_t buf_sz) {
  (void)type; (void)name; (void)out_buf; (void)buf_sz;
  return 0U;
}

// 0x00514bd9 FUN_00514bd9 (CL_D3DX_Has3DNow_00514bd9)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_D3DX_Has3DNow_00514bd9(void) {
  return 0U;
}

// 0x00514c11 FUN_00514c11 (CL_D3DX_DetectIntelSimd_00514c11)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_D3DX_DetectIntelSimd_00514c11(void) {
  return 0x0cU;  // cpuid(1) SSE (0x4) | SSE2 (0x8)
}

// 0x00514cb6 FUN_00514cb6 (CL_D3DX_IsCpuFeaturePresent_00514cb6)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_D3DX_IsCpuFeaturePresent_00514cb6(uint32_t feature) {
  // Matches GetVersionExA NT 5.1 (dwPlatformId == 2) path in 0x00514cb6..0x00514d69
  if (feature == 10U) {
    return CL_D3DX_DetectIntelSimd_00514c11() & 8U;
  }
  return 0U;
}

// 0x00520ff0 FUN_00520ff0 (CL_D3DX_DetectAmdCpuCaps_00520ff0)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_D3DX_DetectAmdCpuCaps_00520ff0(void) {
  return 0x27U;  // CPUID(1) | std(2) | ext(4) | MMX(0x20), no 3DNow!(0x80)
}

// 0x00521747 FUN_00521747 (CL_D3DX_InitCMatTable_00521747)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3DX_InitCMatTable_00521747(uint32_t* tbl) {
  tbl[3] = cl_ptr32_encode(reinterpret_cast<void*>(&CL_D3DX_Mat4Mul_005215d6));
  tbl[4] = cl_ptr32_encode(reinterpret_cast<void*>(&CL_D3DX_Mat4MulTranspose_005216b9));
}

// 0x00520dd0 FUN_00520dd0 (CL_D3DX_InitSse1Table_00520dd0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3DX_InitSse1Table_00520dd0(uint32_t* tbl) {
  tbl[3] = cl_ptr32_encode(reinterpret_cast<void*>(&CL_D3DX_Mat4Mul_005215d6));
  tbl[4] = cl_ptr32_encode(reinterpret_cast<void*>(&CL_D3DX_Mat4MulTranspose_005216b9));
}

// 0x00520ee0 FUN_00520ee0 (CL_D3DX_InitSse2Table_00520ee0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3DX_InitSse2Table_00520ee0(uint32_t* tbl) {
  tbl[3] = cl_ptr32_encode(reinterpret_cast<void*>(&CL_D3DX_Mat4Mul_005215d6));
  tbl[4] = cl_ptr32_encode(reinterpret_cast<void*>(&CL_D3DX_Mat4MulTranspose_005216b9));
}

// 0x005210c5 FUN_005210c5 (CL_D3DX_Init3DNowTable_005210c5)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3DX_Init3DNowTable_005210c5(uint32_t* tbl) {
  const uint32_t caps = CL_D3DX_DetectAmdCpuCaps_00520ff0();
  if ((caps & 0x20U) != 0U && (caps & 0x80U) != 0U) {
    (void)tbl;
  }
}

// 0x00514d6a FUN_00514d6a (CL_D3DX_CpuOptimizations)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_D3DX_CpuOptimizations(int32_t enable) {
  uint32_t& mode = CL_GLOBAL_VAR(uint32_t, g_D3DXCpuOptMode_0060431c, 0x0060431c);
  uint32_t* tbl = CL_GLOBAL_PTR(uint32_t, g_D3DXMathTbl_006039a0, 0x006039a0);
  if (enable == 0) {
    mode = 0xffffU;
    std::memset(tbl, 0, 0x39U * 4U);
    CL_D3DX_InitCMatTable_00521747(tbl);
  } else if (mode == 0xffffU) {
    mode = 0U;
    std::memset(tbl, 0, 0x39U * 4U);
    CL_D3DX_InitCMatTable_00521747(tbl);
    uint32_t disable_psgp = 0U;
    if (CL_D3DX_ReadRegSetting_00514abf(4U, "DisableD3DXPSGP", &disable_psgp, 4U) == 0U) {
      disable_psgp = 0U;
    }
    if (disable_psgp != 1U) {
      if (CL_D3DX_IsCpuFeaturePresent_00514cb6(7U) != 0U) {
        CL_D3DX_Init3DNowTable_005210c5(tbl);
        mode = 1U;
      } else if (CL_D3DX_IsCpuFeaturePresent_00514cb6(10U) != 0U) {
        CL_D3DX_InitSse2Table_00520ee0(tbl);
        mode = 2U;
      } else if (CL_D3DX_IsCpuFeaturePresent_00514cb6(6U) != 0U) {
        CL_D3DX_InitSse1Table_00520dd0(tbl);
        mode = 3U;
      }
    }
  }
  return static_cast<int32_t>(mode);
}

extern "C" {
void     CL_CDECL    CL_TexData_Release(void* tex_data);
void     CL_CDECL    CL_Vec3_Copy(void* dst, const void* src);
int32_t  CL_THISCALL CD3DApplication_DisplayErrorMsg(void* self, int32_t hr, int32_t msg_type);
int32_t  CL_THISCALL CD3DApplication_Initialize3DEnvironment(void* self);
float    CL_CDECL    DXUtil_Timer(uint32_t command);
}

#if !defined(CL_VITA)  // excluded third-party lib (D3DX/zlib/png/CRT/DirectShow)
// 0x00541380 thunk_FUN_00542e40 (CL_TexMgr_ReleaseAllTexturesThunk)
// @verified: emu_ab
// @vita: no
extern "C" void CL_CDECL CL_TexMgr_ReleaseAllTexturesThunk(void) {
  CL_TexMgr_ReleaseAllTextures();
}
#endif  // !defined(CL_VITA)

// 0x00540440 FUN_00540440 (CL_D3DApp_InvalidateDeviceObjects)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_D3DApp_InvalidateDeviceObjects(void) {
  CL_TexMgr_ReleaseAllTextures();
  return 0U;
}

// 0x00542e00 FUN_00542e00 (CL_TexMgr_ReleaseGlobalCubeAndDepth)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_TexMgr_ReleaseGlobalCubeAndDepth(void) {
  typedef uint32_t (CL_STDCALL *PFN_Rel)(void*);
  uint32_t& cube_h = CL_GLOBAL_VAR(uint32_t, g_SceneD3DVertexFmt, 0x01b4e180);
  if (cube_h != 0U) {
    void* p = cl_ptr32_decode<void>(cube_h);
    void** vt = *reinterpret_cast<void***>(p);
    reinterpret_cast<PFN_Rel>(vt[2])(p);
    cube_h = 0U;
  }
  uint32_t& depth_h = CL_GLOBAL_VAR(uint32_t, g_Unk01b4e060, 0x01b4e060);
  if (depth_h != 0U) {
    void* p = cl_ptr32_decode<void>(depth_h);
    void** vt = *reinterpret_cast<void***>(p);
    reinterpret_cast<PFN_Rel>(vt[2])(p);
    depth_h = 0U;
  }
}

// 0x005454f0 FUN_005454f0 (CL_D3D_ReleaseBumpResources)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3D_ReleaseBumpResources(void) {
  typedef uint32_t (CL_STDCALL *PFN_Rel)(void*);
  uint32_t* res = CL_GLOBAL_PTR(uint32_t, g_D3DBumpRes_01b76efc, 0x01b76efc);
  for (int i = 0; i < 3; ++i) {
    if (res[i] != 0U) {
      void* p = cl_ptr32_decode<void>(res[i]);
      void** vt = *reinterpret_cast<void***>(p);
      reinterpret_cast<PFN_Rel>(vt[2])(p);
      res[i] = 0U;
    }
  }
}

// 0x00548f30 FUN_00548f30 (CL_D3D_ReleaseAllShaders)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3D_ReleaseAllShaders(void) {
  typedef int32_t (CL_STDCALL *PFN_SetShader)(void*, uint32_t);
  typedef int32_t (CL_STDCALL *PFN_DelShader)(void*, uint32_t);
  void* dev = reinterpret_cast<void*>(CL_GLOBAL_VAR(uintptr_t, g_D3DDeviceGlobal, 0x00b4dbd0));
  auto set_vs = [](void* d, uint32_t h) {
    void** vt = *reinterpret_cast<void***>(d);
    reinterpret_cast<PFN_SetShader>(vt[0x130 / 4])(d, h);
  };
  auto set_ps = [](void* d, uint32_t h) {
    void** vt = *reinterpret_cast<void***>(d);
    reinterpret_cast<PFN_SetShader>(vt[0x160 / 4])(d, h);
  };
  auto del_vs = [](uint32_t& h) {
    if (h != 0U) {
      void* d = reinterpret_cast<void*>(CL_GLOBAL_VAR(uintptr_t, g_D3DDeviceGlobal, 0x00b4dbd0));
      void** vt = *reinterpret_cast<void***>(d);
      reinterpret_cast<PFN_DelShader>(vt[0x138 / 4])(d, h);
      h = 0U;
    }
  };
  auto del_ps = [](uint32_t& h) {
    if (h != 0U) {
      void* d = reinterpret_cast<void*>(CL_GLOBAL_VAR(uintptr_t, g_D3DDeviceGlobal, 0x00b4dbd0));
      void** vt = *reinterpret_cast<void***>(d);
      reinterpret_cast<PFN_DelShader>(vt[0x168 / 4])(d, h);
      h = 0U;
    }
  };
  set_vs(dev, 2U);
  del_vs(CL_GLOBAL_VAR(uint32_t, g_D3DVSShadowVolume, 0x01b87880));
  set_vs(reinterpret_cast<void*>(CL_GLOBAL_VAR(uintptr_t, g_D3DDeviceGlobal, 0x00b4dbd0)), 2U);
  uint32_t* vs_pairs[18] = {
      CL_GLOBAL_PTR(uint32_t, g_D3DShadowShaderIds, 0x01b87828),
      CL_GLOBAL_PTR(uint32_t, g_D3DShadowSpecShaderIds, 0x01b87830),
      CL_GLOBAL_PTR(uint32_t, g_D3DBasicShaderIds, 0x01b87838),
      CL_GLOBAL_PTR(uint32_t, g_D3DBasicSpecShaderIds, 0x01b87840),
      CL_GLOBAL_PTR(uint32_t, g_D3DBumpShaderIds, 0x01b87848),
      CL_GLOBAL_PTR(uint32_t, g_D3DBumpSpecShaderIds, 0x01b87850),
      CL_GLOBAL_PTR(uint32_t, g_D3DBumpDiffuseShaderIds, 0x01b87858),
      CL_GLOBAL_PTR(uint32_t, g_D3DEnvShaderIds, 0x01b87868),
      CL_GLOBAL_PTR(uint32_t, g_D3DEnvSpecShaderIds, 0x01b87870),
      CL_GLOBAL_PTR(uint32_t, g_D3DSpecBumpShaderIds, 0x01b87878),
      CL_GLOBAL_PTR(uint32_t, g_D3DShader8888, 0x01b87888),
      CL_GLOBAL_PTR(uint32_t, g_D3DShader8890, 0x01b87890),
      CL_GLOBAL_PTR(uint32_t, g_D3DShader8898, 0x01b87898),
      CL_GLOBAL_PTR(uint32_t, g_D3DShader88a0, 0x01b878a0),
      CL_GLOBAL_PTR(uint32_t, g_D3DShader88a8, 0x01b878a8),
      CL_GLOBAL_PTR(uint32_t, g_D3DShader88b0, 0x01b878b0),
      CL_GLOBAL_PTR(uint32_t, g_D3DShader88b8, 0x01b878b8),
      CL_GLOBAL_PTR(uint32_t, g_D3DShader88c0, 0x01b878c0),
  };
  for (int k = 0; k < 2; ++k) {
    for (int i = 0; i < 18; ++i) {
      del_vs(vs_pairs[i][k]);
    }
  }
  set_ps(reinterpret_cast<void*>(CL_GLOBAL_VAR(uintptr_t, g_D3DDeviceGlobal, 0x00b4dbd0)), 0U);
  del_ps(CL_GLOBAL_VAR(uint32_t, g_D3DPSBumpPow16, 0x01b878d4));
  del_ps(CL_GLOBAL_VAR(uint32_t, g_D3DPSBumpSpec, 0x01b878d8));
  del_ps(CL_GLOBAL_VAR(uint32_t, g_D3DPSBumpNoSpec, 0x01b878cc));
  del_ps(CL_GLOBAL_VAR(uint32_t, g_D3DPSBump, 0x01b878d0));
  del_ps(CL_GLOBAL_VAR(uint32_t, g_D3DPSDiffuse3LightBump, 0x01b878e0));
  del_ps(CL_GLOBAL_VAR(uint32_t, g_D3DPSDiffuse3Light, 0x01b878dc));
  del_ps(CL_GLOBAL_VAR(uint32_t, g_D3DPSEnvBump, 0x01b878e4));
  del_ps(CL_GLOBAL_VAR(uint32_t, g_D3DPSShadowMap, 0x01b878e8));
  del_ps(CL_GLOBAL_VAR(uint32_t, g_D3DPSShadowClear, 0x01b878ec));
}

// 0x00541360 FUN_00541360 (CL_D3D_ShutdownSceneAndShaders)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3D_ShutdownSceneAndShaders(void) {
  CL_D3DScene_ReleaseAllObjects();
  CL_TexMgr_ReleaseGlobalCubeAndDepth();
  CL_D3D_ReleaseBumpResources();
  CL_D3D_ReleaseAllShaders();
}

// 0x00540430 FUN_00540430 (CL_D3DApp_DeleteDeviceObjects)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_D3DApp_DeleteDeviceObjects(void) {
  CL_D3D_ShutdownSceneAndShaders();
  return 0U;
}

// 0x005402b0 FUN_005402b0 (CD3DApplication_CheckD24S8)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_THISCALL CD3DApplication_CheckD24S8(void* self) {
  uint8_t* p = reinterpret_cast<uint8_t*>(self);
  const uint32_t adapter = *reinterpret_cast<const uint32_t*>(p + 0x2a380);
  const uint32_t dev_idx = *reinterpret_cast<const uint32_t*>(p + 0x438c + adapter * 0x438c);
  uint8_t* adp = p + 4 + adapter * 0x438c;
  uint32_t* dev_info = reinterpret_cast<uint32_t*>(adp + 0x440 + dev_idx * 0xca8);
  const uint32_t mode_idx = *reinterpret_cast<const uint32_t*>(adp + 0x10dc + dev_idx * 0xca8);
  uint32_t d3d_h = 0U;
  std::memcpy(&d3d_h, p + 0x2a3d4, 4U);
  void* d3d = cl_ptr32_decode<void>(d3d_h);
  void** vt = *reinterpret_cast<void***>(d3d);
  typedef int32_t (CL_STDCALL *PFN_CheckFmt)(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
  typedef int32_t (CL_STDCALL *PFN_CheckDS)(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
  const uint32_t fmt = dev_info[mode_idx * 5 + 0x3b];
  if (reinterpret_cast<PFN_CheckFmt>(vt[10])(d3d, adapter, dev_info[0], fmt, 2U, 1U, 0x4bU) >= 0 &&
      reinterpret_cast<PFN_CheckDS>(vt[12])(d3d, adapter, dev_info[0], fmt, fmt, 0x4bU) >= 0) {
    dev_info[mode_idx * 5 + 0x3d] = 0x4bU;
    CL_GLOBAL_VAR(uint32_t, g_D3DCapsFlag00b4dc04, 0x00b4dc04) = 1U;
    return 1U;
  }
  CL_GLOBAL_VAR(uint32_t, g_D3DCapsFlag00b4dc04, 0x00b4dc04) = 0U;
  return 0U;
}

// 0x00540360 FUN_00540360 (CD3DApplication_CheckTexFormat)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t CL_THISCALL CD3DApplication_CheckTexFormat(void* self, uint32_t fmt) {
  uint8_t* p = reinterpret_cast<uint8_t*>(self);
  const uint32_t adapter = *reinterpret_cast<const uint32_t*>(p + 0x2a380);
  const uint32_t dev_idx = *reinterpret_cast<const uint32_t*>(p + 0x438c + adapter * 0x438c);
  uint32_t* dev_info = reinterpret_cast<uint32_t*>(p + adapter * 0x438c + 0x444 + dev_idx * 0xca8);
  uint32_t d3d_h = 0U;
  std::memcpy(&d3d_h, p + 0x2a3d4, 4U);
  void* d3d = cl_ptr32_decode<void>(d3d_h);
  void** vt = *reinterpret_cast<void***>(d3d);
  typedef int32_t (CL_STDCALL *PFN_CheckFmt)(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
  return (reinterpret_cast<PFN_CheckFmt>(vt[10])(d3d, adapter, dev_info[0], dev_info[dev_info[0x327] * 5 + 0x3b], 0U, 3U, fmt) >= 0) ? 1U : 0U;
}

// 0x00541280 FUN_00541280 (CL_D3D_ClampCapsToHardware)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3D_ClampCapsToHardware(void) {
  uint32_t& shader_mode = CL_GLOBAL_VAR(uint32_t, g_D3DShaderCapMode, 0x00b4dd18);
  const uint32_t hw_shader = CL_GLOBAL_VAR(uint32_t, g_Unk00b4dbfc, 0x00b4dbfc);
  if (hw_shader < shader_mode) {
    shader_mode = hw_shader;
  }
  uint32_t& has_mt = CL_GLOBAL_VAR(uint32_t, g_D3DHasMultitex, 0x00b4dd14);
  uint32_t& max_stg = CL_GLOBAL_VAR(uint32_t, g_D3DMaxTexStages, 0x00b4dd10);
  uint32_t& pix_mode = CL_GLOBAL_VAR(uint32_t, g_D3DTexPixelMode, 0x00b4dd20);
  uint32_t& stencil_ok = CL_GLOBAL_VAR(uint32_t, g_D3DCapsFlag00b4dd24, 0x00b4dd24);
  if (shader_mode == 0U) {
    has_mt = 0U;
    max_stg = 1U;
    pix_mode = 0U;
    stencil_ok = 0U;
  } else {
    has_mt = 1U;
    const uint32_t hw_stg = CL_GLOBAL_VAR(uint32_t, g_D3DCapsMaxStages_00b4dbf8, 0x00b4dbf8);
    if (hw_stg < max_stg) max_stg = hw_stg;
    if (max_stg < 2U) pix_mode = 0U;
    const int32_t hw_pix = static_cast<int32_t>(CL_GLOBAL_VAR(uint32_t, g_D3DCapsFlag00b4dc00, 0x00b4dc00));
    if (hw_pix < static_cast<int32_t>(pix_mode)) pix_mode = static_cast<uint32_t>(hw_pix);
    stencil_ok &= CL_GLOBAL_VAR(uint32_t, g_D3DCapsFlag00b4dc04, 0x00b4dc04);
    if (pix_mode != 0U) {
      if (shader_mode == 3U) {
        pix_mode = 2U;
      } else {
        pix_mode = (shader_mode == 1U) ? 1U : 0U;
      }
    }
  }
}

// 0x00549340 FUN_00549340 (CL_D3D_InitVertexShaderCaps)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_D3D_InitVertexShaderCaps(void* dev, const void* caps_ptr) {
  CL_GLOBAL_VAR(uint32_t, g_SceneStageModeFlag, 0x01b888fc) = 0U;
  uint32_t vs_ver = 0U, max_const = 0U;
  std::memcpy(&vs_ver, reinterpret_cast<const uint8_t*>(caps_ptr) + 0xc4U, 4U);
  std::memcpy(&max_const, reinterpret_cast<const uint8_t*>(caps_ptr) + 200U, 4U);
  const bool has_hw_vs = (0xfffe0100U < vs_ver);
  CL_GLOBAL_VAR(uint32_t, g_D3DVsCapOk_01b888f4, 0x01b888f4) = has_hw_vs ? 1U : 0U;
  if (has_hw_vs) {
    CL_GLOBAL_VAR(uint32_t, g_SceneStageAltFlag, 0x01b888f8) = max_const;
    return 1U;
  }
  void** vt = *reinterpret_cast<void***>(dev);
  typedef int32_t (CL_STDCALL *PFN_SetRS)(void*, uint32_t, uint32_t);
  typedef int32_t (CL_STDCALL *PFN_GetCaps)(void*, void*);
  uint32_t sw_caps[0x35]{};
  reinterpret_cast<PFN_SetRS>(vt[200 / 4])(dev, 0x99U, 1U);
  reinterpret_cast<PFN_GetCaps>(vt[0x1c / 4])(dev, sw_caps);
  reinterpret_cast<PFN_SetRS>(vt[200 / 4])(dev, 0x99U, 0U);
  CL_GLOBAL_VAR(uint32_t, g_D3DVsCapOk_01b888f4, 0x01b888f4) = 1U;
  CL_GLOBAL_VAR(uint32_t, g_SceneStageModeFlag, 0x01b888fc) = 1U;
  CL_GLOBAL_VAR(uint32_t, g_SceneStageAltFlag, 0x01b888f8) = sw_caps[200 / 4];
  return 1U;
}

// 0x005411f0 FUN_005411f0 (CL_D3D_InitDeviceCapsAndTextures)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_D3D_InitDeviceCapsAndTextures(void* dev, const uint32_t* caps) {
  CL_GLOBAL_VAR(uintptr_t, g_D3DDeviceGlobal, 0x00b4dbd0) = reinterpret_cast<uintptr_t>(dev);
  uint32_t* dst_caps = CL_GLOBAL_PTR(uint32_t, g_D3DCapsStruct_00b4dc28, 0x00b4dc28);
  std::memcpy(dst_caps, caps, 0x35U * 4U);
  const uint32_t max_stages = dst_caps[0x26];
  const uint32_t ps_ver = dst_caps[0x33];
  CL_GLOBAL_VAR(uint32_t, g_D3DCapsMaxStages_00b4dbf8, 0x00b4dbf8) = max_stages;
  if (ps_ver < 0xffff0101U) {
    CL_GLOBAL_VAR(uint32_t, g_Unk00b4dbfc, 0x00b4dbfc) = 1U;
    CL_GLOBAL_VAR(uint32_t, g_D3DCapsFlag00b4dc00, 0x00b4dc00) = 1U;
  } else {
    CL_GLOBAL_VAR(uint32_t, g_Unk00b4dbfc, 0x00b4dbfc) = 3U;
    CL_GLOBAL_VAR(uint32_t, g_D3DCapsFlag00b4dc00, 0x00b4dc00) = 2U;
  }
  if (max_stages < 2U) {
    CL_GLOBAL_VAR(uint32_t, g_D3DCapsFlag00b4dc00, 0x00b4dc00) = 0U;
  }
  CL_D3D_ClampCapsToHardware();
  CL_TexMgr_UploadAllTextures();
  CL_D3D_InitVertexShaderCaps(dev, caps);
  return 1U;
}

// 0x005403d0 FUN_005403d0 (CL_D3DApp_RestoreDeviceObjects)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_THISCALL CL_D3DApp_RestoreDeviceObjects(void* self) {
  CD3DApplication_CheckD24S8(self);
  CL_GLOBAL_VAR(uint32_t, g_D3DTexFmtFlag0, 0x00b4dc08) = CD3DApplication_CheckTexFormat(self, 0x15U);
  CL_GLOBAL_VAR(uint32_t, g_D3DTexFmtFlag1, 0x00b4dc0c) = CD3DApplication_CheckTexFormat(self, 0x1aU);
  CL_GLOBAL_VAR(uint32_t, g_D3DTexFmtFlag2, 0x00b4dc10) = CD3DApplication_CheckTexFormat(self, 0x19U);
  uint8_t* p = reinterpret_cast<uint8_t*>(self);
  uint32_t dev_h = 0U;
  std::memcpy(&dev_h, p + 0x2a3d8, 4U);
  void* dev = cl_ptr32_decode<void>(dev_h);
  CL_D3D_InitDeviceCapsAndTextures(dev, reinterpret_cast<const uint32_t*>(p + 0x2a3dc));
  return 0U;
}

// 0x00540490 FUN_00540490 (CD3DApplication_ToggleFullscreen)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_THISCALL CD3DApplication_ToggleFullscreen(void* self) {
  uint8_t* p = reinterpret_cast<uint8_t*>(self);
  int32_t* s32 = reinterpret_cast<int32_t*>(self);
  s32[0xa8e1] = s32[s32[0xa8e0] * 0x10e3 + s32[(s32[0xa8e0] + 1) * 0x10e3] * 0x32a + 0x439];
#if !defined(CL_VITA)
  uint32_t self_vt_h = 0U;
  std::memcpy(&self_vt_h, self, 4U);
  void** vt = cl_ptr32_decode<void*>(self_vt_h);
  typedef int32_t (CL_THISCALL *PFN_V0)(void*);
  reinterpret_cast<PFN_V0>(vt[0x1c / 4])(self);
  reinterpret_cast<PFN_V0>(vt[0x20 / 4])(self);
#endif
  CD3DApplication_CheckD24S8(self);
#if !defined(CL_VITA)
  uint32_t dev_h = 0U;
  std::memcpy(&dev_h, p + 0x2a3d8U, 4U);
  void* dev = cl_ptr32_decode<void>(dev_h);
  void** dvt = *reinterpret_cast<void***>(dev);
  typedef uint32_t (CL_STDCALL *PFN_Rel)(void*);
  if (reinterpret_cast<PFN_Rel>(dvt[2])(dev) != 0U) {
    return CD3DApplication_DisplayErrorMsg(self, static_cast<int32_t>(0x8200000aU), 1);
  }
#endif
  const int32_t hr = CD3DApplication_Initialize3DEnvironment(self);
  if (hr < 0) {
    return CD3DApplication_DisplayErrorMsg(self, hr, 1);
  }
  uint32_t f_e4 = 0U;
  std::memcpy(&f_e4, p + 0x2a390U, 4U);
  if (f_e4 == 0U) {
    const uint32_t one = 1U;
    std::memcpy(p + 0x2a394U, &one, 4U);
    (void)DXUtil_Timer(1U);
    (void)DXUtil_Timer(2U);
  }
  return 0;
}

// 0x00546ff8 FUN_00546ff8 (CL_SceneMesh_ComputeTransformedRadius)
// @verified: emu_ab
// @vita: yes
extern "C" float CL_CDECL CL_SceneMesh_ComputeTransformedRadius(const void* mesh_tmpl, const float* mat) {
  static const uint8_t kCornerX[8] = { 0, 1, 0, 1, 0, 1, 0, 1 };
  static const uint8_t kCornerY[8] = { 0, 0, 1, 1, 0, 0, 1, 1 };
  static const uint8_t kCornerZ[8] = { 0, 0, 0, 0, 1, 1, 1, 1 };
  float aabb[2][3]{};
  const uint8_t* base = reinterpret_cast<const uint8_t*>(mesh_tmpl) + 0x160U;
  for (int i = 0; i < 2; ++i) {
    CL_Vec3_Copy(aabb[i], base + static_cast<size_t>(i) * 12U);
  }
  float max_d2 = 0.0f;
  for (int i = 0; i < 8; ++i) {
    float pt[3] = { aabb[kCornerX[i]][0], aabb[kCornerY[i]][1], aabb[kCornerZ[i]][2] };
    CL_Vec3_TransformPoint4x3(pt, mat, pt);
    const float d2 = pt[0] * pt[0] + pt[1] * pt[1] + pt[2] * pt[2];
    if (max_d2 < d2) max_d2 = d2;
  }
  return sqrtf(max_d2);
}

extern "C" void CL_CDECL CL_CD3DApplication_Ctor_0053d9e0(void* self_v);

// 0x00540260 FUN_00540260 (CL_MyD3DApplication_Ctor_00540260)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_THISCALL CL_MyD3DApplication_Ctor_00540260(void* self_v) {
  CL_CD3DApplication_Ctor_0053d9e0(self_v);
  uint32_t* self = static_cast<uint32_t*>(self_v);
  self[0] = cl_ptr32_encode(CL_GLOBAL_PTR(uint32_t, g_D3DAppVtbl_0059e488, 0x0059e488));
  CL_GLOBAL_VAR(uint32_t, g_D3DAppInst_00b4db64, 0x00b4db64) = cl_ptr32_encode(self_v);
  self[0xa966] = 0x280U;
  self[0xa967] = 0x1e0U;
  self[0xa963] = 1U;
  self[0xa964] = 0x10U;
  CL_D3D_ResetCapsDefaults();
}

// 0x00542550 FUN_00542550 (CL_D3D_CreateNormCubeMap_00542550)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_D3D_CreateNormCubeMap_00542550(
    void* pd3d_dev, uint32_t size, uint32_t levels, uint32_t* out_cube) {
  extern void CL_CDECL CL_Vec3_Normalize(float* dst, const float* src);
  *out_cube = 0U;
  if (pd3d_dev == nullptr) { /* 0x5106e8: test %esi,%esi; je 0x5106f2 (D3DXCreateCubeTexture) */
    return static_cast<int32_t>(0x8876086cU);
  }
  struct CLLockedRect {
    int32_t pitch;
    void*   bits;
  };
  void** dev_vt = *reinterpret_cast<void***>(pd3d_dev);
  typedef int32_t (CL_STDCALL *PFN_CreateCubeTex)(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, void**);
  void* cube = nullptr;
  const int32_t hr = reinterpret_cast<PFN_CreateCubeTex>(dev_vt[0x58 / 4])(
      pd3d_dev, size, levels & 0xffffU, 0U, 0x16U, 1U, &cube);
  if (hr < 0) {
    return hr;
  }
  void** c_vt = *reinterpret_cast<void***>(cube);
  typedef int32_t (CL_STDCALL *PFN_GetLevelDesc)(void*, uint32_t, void*);
  typedef int32_t (CL_STDCALL *PFN_LockRect)(void*, uint32_t, uint32_t, CLLockedRect*, const void*, uint32_t);
  typedef int32_t (CL_STDCALL *PFN_UnlockRect)(void*, uint32_t, uint32_t);
  for (int32_t face = 0; face < 6; ++face) {
    uint32_t desc[8] = {};
    reinterpret_cast<PFN_GetLevelDesc>(c_vt[0x38 / 4])(cube, 0U, desc);
    CLLockedRect lr = {};
    reinterpret_cast<PFN_LockRect>(c_vt[0x40 / 4])(cube, static_cast<uint32_t>(face), 0U, &lr, nullptr, 0U);
    const uint32_t w = desc[6];
    const uint32_t h = desc[7];
    uint8_t* bits = static_cast<uint8_t*>(lr.bits);
    for (uint32_t y = 0U; y < h; ++y) {
      const float v = (static_cast<float>(y) / static_cast<float>(h - 1U)) * 2.0f - 1.0f;
      uint32_t* row = reinterpret_cast<uint32_t*>(bits + static_cast<intptr_t>(y) * lr.pitch);
      for (uint32_t x = 0U; x < w; ++x) {
        const float u = (static_cast<float>(x) / static_cast<float>(w - 1U)) * 2.0f - 1.0f;
        float n[3] = { 0.0f, 0.0f, 0.0f };
        switch (face) {
          case 0: n[0] =  1.0f; n[1] = -v;    n[2] = -u;    break;
          case 1: n[0] = -1.0f; n[1] = -v;    n[2] =  u;    break;
          case 2: n[0] =  u;    n[1] =  1.0f; n[2] =  v;    break;
          case 3: n[0] =  u;    n[1] = -1.0f; n[2] = -v;    break;
          case 4: n[0] =  u;    n[1] = -v;    n[2] =  1.0f; break;
          case 5: n[0] = -u;    n[1] = -v;    n[2] = -1.0f; break;
        }
        CL_Vec3_Normalize(n, n);
        const int32_t r = static_cast<int32_t>((n[0] + 1.0f) * 127.0f);
        const int32_t g = static_cast<int32_t>((n[1] + 1.0f) * 127.0f);
        const int32_t b = static_cast<int32_t>((n[2] + 1.0f) * 127.0f);
        row[x] = (static_cast<uint32_t>(r) << 16U) |
                 (static_cast<uint32_t>(g) << 8U) |
                 static_cast<uint32_t>(b);
      }
    }
    reinterpret_cast<PFN_UnlockRect>(c_vt[0x44 / 4])(cube, static_cast<uint32_t>(face), 0U);
  }
  *out_cube = cl_ptr32_encode(cube);
  return 0;
}

// 0x00542d50 FUN_00542d50 (CL_D3D_InitShadowAndCubeTextures_00542d50)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3D_InitShadowAndCubeTextures_00542d50(void) {
  void* dev = reinterpret_cast<void*>(CL_GLOBAL_VAR(uintptr_t, g_D3DDeviceGlobal, 0x00b4dbd0));
  uint32_t& cube_h = CL_GLOBAL_VAR(uint32_t, g_SceneD3DVertexFmt, 0x01b4e180);
  if (CL_GLOBAL_VAR(uint32_t, g_D3DShaderCapMode, 0x00b4dd18) == 3U && cube_h == 0U) {
    CL_D3D_CreateNormCubeMap_00542550(dev, 0x100U, 1U, &cube_h);
  }
  struct CLLockedRect {
    int32_t pitch;
    void*   bits;
  };
  dev = reinterpret_cast<void*>(CL_GLOBAL_VAR(uintptr_t, g_D3DDeviceGlobal, 0x00b4dbd0));
  void** dev_vt = *reinterpret_cast<void***>(dev);
  typedef int32_t (CL_STDCALL *PFN_CreateTex)(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, void**);
  void* tex = nullptr;
  const int32_t hr = reinterpret_cast<PFN_CreateTex>(dev_vt[0x50 / 4])(
      dev, 0x800U, 1U, 1U, 0U, 0x15U, 1U, &tex);
  CL_GLOBAL_VAR(uint32_t, g_Unk01b4e060, 0x01b4e060) = cl_ptr32_encode(tex);
  if (hr < 0) {
    return;
  }
  void** t_vt = *reinterpret_cast<void***>(tex);
  typedef int32_t (CL_STDCALL *PFN_LockRect)(void*, uint32_t, CLLockedRect*, const void*, uint32_t);
  typedef int32_t (CL_STDCALL *PFN_UnlockRect)(void*, uint32_t);
  CLLockedRect lr = {};
  if (reinterpret_cast<PFN_LockRect>(t_vt[0x40 / 4])(tex, 0U, &lr, nullptr, 0U) < 0) {
    return;
  }
  uint32_t* dst = static_cast<uint32_t*>(lr.bits);
  for (int32_t i = 0; i < 0x800; ++i) {
    const uint32_t hi = (static_cast<uint32_t>(i) & 0xffU) << 8U;
    const uint32_t lo = static_cast<uint32_t>(i >> 3) & 0xe0U;
    dst[i] = (hi | lo) << 8U;
  }
  reinterpret_cast<PFN_UnlockRect>(t_vt[0x44 / 4])(tex, 0U);
}

// 0x00541340 FUN_00541340 (CL_D3D_RestoreDeviceObjectsInner_00541340)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3D_RestoreDeviceObjectsInner_00541340(void) {
  extern uint32_t CL_CDECL CL_TimerStub(void);
  extern int32_t  CL_CDECL CL_D3D_InitShaders(void);
  CL_D3D_ClampCapsToHardware();
  CL_D3DScene_LoadAndUploadAllObjects();
  CL_D3D_InitShadowAndCubeTextures_00542d50();
  CL_TimerStub();
  CL_D3D_InitShaders();
}

// 0x00540420 FUN_00540420 (CL_MyD3DApplication_RestoreDeviceObjects_00540420)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_THISCALL CL_MyD3DApplication_RestoreDeviceObjects_00540420(void* self_v) {
  (void)self_v;
  CL_D3D_RestoreDeviceObjectsInner_00541340();
  return 0;
}

#if !defined(CL_VITA)
// PC-only Hetima IKSound / DirectSound8 & Hetima Movie Play Lib functions
// (excluded on Vita which uses native SceAudioOut / SceAvPlayer)

// 0x00559020 FUN_00559020 (CL_IKSoundDev_Ctor_00559020)
// @verified: emu_ab
// @vita: no
extern "C" void* CL_THISCALL CL_IKSoundDev_Ctor_00559020(void* self_v) {
  uint32_t* p = static_cast<uint32_t*>(self_v);
  p[0] = 0U;
  p[1] = 0U;
  p[2] = 0U;
  p[3] = 0U;
  p[5] = 0U;
  p[6] = 0U;
  p[7] = 0U;
  for (int i = 9; i <= 0x18; ++i) {
    p[i] = 0U;
  }
  reinterpret_cast<uint8_t*>(p)[0x64] = 0U;
  return self_v;
}

// 0x00559970 FUN_00559970 (CL_IKSoundDev_CreatePrimaryBuf_00559970)
// @verified: emu_ab
// @vita: no
extern "C" uint32_t CL_THISCALL CL_IKSoundDev_CreatePrimaryBuf_00559970(void* self_v) {
  uint32_t* p = static_cast<uint32_t*>(self_v);
  struct CL_WaveFormatEx {
    uint16_t wFormatTag;
    uint16_t nChannels;
    uint32_t nSamplesPerSec;
    uint32_t nAvgBytesPerSec;
    uint16_t nBlockAlign;
    uint16_t wBitsPerSample;
    uint16_t cbSize;
  };
  struct CL_DSBufferDesc {
    uint32_t dwSize;
    uint32_t dwFlags;
    uint32_t dwBufferBytes;
    uint32_t dwReserved;
    void*    lpwfxFormat;
    uint32_t guid3DAlgorithm[4];
  };
  CL_WaveFormatEx wfx = {};
  wfx.wFormatTag = 1U;
  wfx.nChannels = 1U;
  wfx.nSamplesPerSec = 0xac44U;
  wfx.nAvgBytesPerSec = 0x15888U;
  wfx.nBlockAlign = 2U;
  wfx.wBitsPerSample = 16U;
  wfx.cbSize = 0U;

  CL_DSBufferDesc desc = {};
  desc.dwSize = 0x24U;
  desc.dwFlags = 0x40080U;
  desc.dwBufferBytes = 0x15888U;
  desc.dwReserved = 0U;
  desc.lpwfxFormat = &wfx;

  void* ds = cl_ptr32_decode<void>(p[0]);
  void** ds_vt = *reinterpret_cast<void***>(ds);
  typedef int32_t (CL_STDCALL *PFN_CreateSoundBuffer)(void*, const void*, void**, void*);
  void* tmp_buf = nullptr;
  int32_t hr = reinterpret_cast<PFN_CreateSoundBuffer>(ds_vt[0x0c / 4])(ds, &desc, &tmp_buf, nullptr);
  if (hr != 0) {
    return 0U;
  }

  static const uint32_t kIidDSBuf8[4] = {0x6825a449U, 0x4d827524U, 0xe3500f92U, 0x1eabb36aU};
  void** tmp_vt = *reinterpret_cast<void***>(tmp_buf);
  typedef int32_t (CL_STDCALL *PFN_QueryInterface)(void*, const void*, void**);
  typedef uint32_t (CL_STDCALL *PFN_Release)(void*);
  void* buf8 = nullptr;
  reinterpret_cast<PFN_QueryInterface>(tmp_vt[0])(tmp_buf, kIidDSBuf8, &buf8);
  p[3] = cl_ptr32_encode(buf8);
  if (tmp_buf != nullptr) { /* 0x559a36: cmp %ebp,%eax; je 0x559a44 */
    reinterpret_cast<PFN_Release>(tmp_vt[0x08 / 4])(tmp_buf);
    tmp_buf = nullptr;
  }

  void* b8 = cl_ptr32_decode<void>(p[3]);
  void** b8_vt = *reinterpret_cast<void***>(b8);
  typedef int32_t (CL_STDCALL *PFN_Lock)(void*, uint32_t, uint32_t, void**, uint32_t*, void**, uint32_t*, uint32_t);
  typedef int32_t (CL_STDCALL *PFN_Unlock)(void*, void*, uint32_t, void*, uint32_t);
  typedef int32_t (CL_STDCALL *PFN_SetVolume)(void*, int32_t);
  typedef int32_t (CL_STDCALL *PFN_Play)(void*, uint32_t, uint32_t, uint32_t);
  void* ptr1 = nullptr;
  uint32_t len1 = 0U;
  void* ptr2 = nullptr;
  uint32_t len2 = 0U;
  hr = reinterpret_cast<PFN_Lock>(b8_vt[0x2c / 4])(b8, 0U, 0U, &ptr1, &len1, &ptr2, &len2, 2U);
  if (hr >= 0) {
    if (ptr1 != nullptr) { /* 0x559a7c: cmp %ebp,%edi; je 0x559a94 */
      std::memset(ptr1, 0, len1);
    }
    if (ptr2 != nullptr) { /* 0x559a98: cmp %ebp,%edi; je 0x559ab4 */
      std::memset(ptr2, 0, len2);
    }
    b8 = cl_ptr32_decode<void>(p[3]);
    b8_vt = *reinterpret_cast<void***>(b8);
    reinterpret_cast<PFN_Unlock>(b8_vt[0x4c / 4])(b8, ptr1, len1, ptr2, len2);
  }
  b8 = cl_ptr32_decode<void>(p[3]);
  b8_vt = *reinterpret_cast<void***>(b8);
  reinterpret_cast<PFN_SetVolume>(b8_vt[0x3c / 4])(b8, static_cast<int32_t>(0xffffd8f0U));
  b8 = cl_ptr32_decode<void>(p[3]);
  b8_vt = *reinterpret_cast<void***>(b8);
  reinterpret_cast<PFN_Play>(b8_vt[0x30 / 4])(b8, 0U, 0U, 5U);
  return 1U;
}

// 0x0055a9f0 FUN_0055a9f0 (CL_IKSoundBuf_Release_0055a9f0)
// @verified: emu_ab
// @vita: no
extern "C" void CL_THISCALL CL_IKSoundBuf_Release_0055a9f0(void* self_v) {
  uint32_t* p = static_cast<uint32_t*>(self_v);
  if ((p[1] & 0xffU) != 0U && p[0] != 0U) {
    free(cl_ptr32_decode(p[0]));
  }
  p[0] = 0U;
  reinterpret_cast<uint8_t*>(p + 1)[0] = 0U;
  p[2] = 0U;
  p[3] = 0U;
  p[4] = 0U;
}

// 0x005593f0 FUN_005593f0 (CL_IKSoundDev_Shutdown_005593f0)
// @verified: emu_ab
// @vita: no
extern "C" uint32_t CL_THISCALL CL_IKSoundDev_Shutdown_005593f0(void* self_v) {
  uint32_t* p = static_cast<uint32_t*>(self_v);
  typedef int32_t (CL_STDCALL *PFN_Stop)(void*);
  typedef uint32_t (CL_STDCALL *PFN_Release)(void*);

  if (p[1] != 0U) {
    void* obj = cl_ptr32_decode<void>(p[1]);
    void** vt = *reinterpret_cast<void***>(obj);
    reinterpret_cast<PFN_Stop>(vt[0x48 / 4])(obj);
  }
  if (p[0x0d] != 0U && p[0x0c] != 0U && p[0x10] != 0U) {
    uint32_t i = 0U;
    do {
      const uint8_t* flags = cl_ptr32_decode<const uint8_t>(p[0x0d]);
      if (flags[i] != 0U) {
        uint32_t* arr = cl_ptr32_decode<uint32_t>(p[0x0c]);
        if (arr[i] != 0U) {
          void* obj = cl_ptr32_decode<void>(arr[i]);
          void** vt = *reinterpret_cast<void***>(obj);
          reinterpret_cast<PFN_Stop>(vt[0x48 / 4])(obj);
          arr = cl_ptr32_decode<uint32_t>(p[0x0c]);
          if (arr[i] != 0U) {
            obj = cl_ptr32_decode<void>(arr[i]);
            vt = *reinterpret_cast<void***>(obj);
            reinterpret_cast<PFN_Release>(vt[0x08 / 4])(obj);
            arr = cl_ptr32_decode<uint32_t>(p[0x0c]);
            arr[i] = 0U;
          }
        }
      }
      ++i;
    } while (i != p[0x10]);
  }
  if (p[0x14] != 0U && p[0x13] != 0U && p[0x15] != 0U) {
    uint32_t i = 0U;
    do {
      const uint8_t* flags = cl_ptr32_decode<const uint8_t>(p[0x14]);
      if (flags[i] != 0U) {
        uint32_t* arr = cl_ptr32_decode<uint32_t>(p[0x13]);
        if (arr[i] != 0U) {
          void* obj = cl_ptr32_decode<void>(arr[i]);
          void** vt = *reinterpret_cast<void***>(obj);
          reinterpret_cast<PFN_Release>(vt[0x08 / 4])(obj);
          arr = cl_ptr32_decode<uint32_t>(p[0x13]);
          arr[i] = 0U;
        }
      }
      ++i;
    } while (i != p[0x15]);
  }
  if (p[3] != 0U) {
    void* obj = cl_ptr32_decode<void>(p[3]);
    void** vt = *reinterpret_cast<void***>(obj);
    reinterpret_cast<PFN_Stop>(vt[0x48 / 4])(obj);
  }
  if (p[3] != 0U) {
    void* obj = cl_ptr32_decode<void>(p[3]);
    void** vt = *reinterpret_cast<void***>(obj);
    reinterpret_cast<PFN_Release>(vt[0x08 / 4])(obj);
    p[3] = 0U;
  }
  if (p[1] != 0U) {
    void* obj = cl_ptr32_decode<void>(p[1]);
    void** vt = *reinterpret_cast<void***>(obj);
    reinterpret_cast<PFN_Release>(vt[0x08 / 4])(obj);
    p[1] = 0U;
  }
  if (p[0] != 0U) {
    void* obj = cl_ptr32_decode<void>(p[0]);
    void** vt = *reinterpret_cast<void***>(obj);
    reinterpret_cast<PFN_Release>(vt[0x08 / 4])(obj);
    p[0] = 0U;
  }
  free(cl_ptr32_decode<void>(p[0x0c]));
  free(cl_ptr32_decode<void>(p[0x0d]));
  free(cl_ptr32_decode<void>(p[0x13]));
  free(cl_ptr32_decode<void>(p[0x14]));
  free(cl_ptr32_decode<void>(p[0x0e]));
  p[0x0e] = 0U;
  p[1] = 0U;
  p[3] = 0U;
  for (int i = 0x0c; i <= 0x17; ++i) {
    p[i] = 0U;
  }
  return 1U;
}

// 0x00559080 FUN_00559080 (CL_IKSoundDev_Dtor_00559080)
// @verified: emu_ab
// @vita: no
extern "C" void CL_THISCALL CL_IKSoundDev_Dtor_00559080(void* self_v) {
  CL_IKSoundDev_Shutdown_005593f0(self_v);
  uint32_t* p = static_cast<uint32_t*>(self_v);
  free(cl_ptr32_decode<void>(p[0x24 / 4]));
  p[0x24 / 4] = 0U;
  p[0x28 / 4] = 0U;
  p[0x2c / 4] = 0U;
  free(cl_ptr32_decode<void>(p[0x14 / 4]));
  p[0x14 / 4] = 0U;
  p[0x18 / 4] = 0U;
  p[0x1c / 4] = 0U;
}

// 0x005590f0 FUN_005590f0 (CL_IKSoundDev_Init_005590f0)
// @verified: emu_ab
// @vita: no
extern "C" uint32_t CL_THISCALL CL_IKSoundDev_Init_005590f0(
    void* self_v, uint32_t hwnd, uint32_t max_se, uint32_t max_ch, uint32_t use_3d) {
  uint32_t* p = static_cast<uint32_t*>(self_v);
  CL_IKSoundDev_Shutdown_005593f0(self_v);

  void* ds = nullptr;
  int32_t hr = cl_plat_dsound_create8(&ds);
  if (hr < 0) {
    return 0U;
  }
  p[0] = cl_ptr32_encode(ds);
  if (p[0] == 0U) {
    return 0U;
  }

  void** ds_vt = *reinterpret_cast<void***>(ds);
  typedef int32_t (CL_STDCALL *PFN_SetCoop)(void*, uint32_t, uint32_t);
  hr = reinterpret_cast<PFN_SetCoop>(ds_vt[0x18 / 4])(ds, hwnd, 2U);
  if (hr < 0) {
    return 0U;
  }

  struct CL_DSBufferDesc {
    uint32_t dwSize;
    uint32_t dwFlags;
    uint32_t dwBufferBytes;
    uint32_t dwReserved;
    void*    lpwfxFormat;
    uint32_t guid3DAlgorithm[4];
  };
  CL_DSBufferDesc desc = {};
  p[0x18] = use_3d;
  desc.dwSize = 0x24U;
  desc.dwFlags = (use_3d != 0U) ? 0x11U : 1U;
  desc.dwBufferBytes = 0U;
  desc.lpwfxFormat = nullptr;

  typedef int32_t (CL_STDCALL *PFN_CreateSoundBuffer)(void*, const void*, void**, void*);
  void* primary = nullptr;
  ds = cl_ptr32_decode<void>(p[0]);
  ds_vt = *reinterpret_cast<void***>(ds);
  hr = reinterpret_cast<PFN_CreateSoundBuffer>(ds_vt[0x0c / 4])(ds, &desc, &primary, nullptr);
  p[1] = cl_ptr32_encode(primary);
  if (hr < 0 || primary == nullptr) { /* 0x5591a4: test/jge; 0x5591b9: cmp %ebx,%eax; jne 0x5591cc */
    return 0U;
  }

  struct CL_WaveFormatEx {
    uint16_t wFormatTag;
    uint16_t nChannels;
    uint32_t nSamplesPerSec;
    uint32_t nAvgBytesPerSec;
    uint16_t nBlockAlign;
    uint16_t wBitsPerSample;
    uint16_t cbSize;
  };
  CL_WaveFormatEx wfx = {};
  void** pri_vt = *reinterpret_cast<void***>(primary);
  typedef int32_t (CL_STDCALL *PFN_GetFormat)(void*, void*, uint32_t, uint32_t*);
  hr = reinterpret_cast<PFN_GetFormat>(pri_vt[0x14 / 4])(primary, &wfx, 0x12U, nullptr);
  if (hr != 0) {
    return 0U;
  }

  wfx.wFormatTag = 1U;
  wfx.nChannels = 2U;
  wfx.nSamplesPerSec = 0xac44U;
  wfx.nAvgBytesPerSec = 0x2b110U;
  wfx.nBlockAlign = 4U;
  wfx.wBitsPerSample = 16U;
  wfx.cbSize = 0U;
  typedef int32_t (CL_STDCALL *PFN_SetFormat)(void*, const void*);
  primary = cl_ptr32_decode<void>(p[1]);
  pri_vt = *reinterpret_cast<void***>(primary);
  hr = reinterpret_cast<PFN_SetFormat>(pri_vt[0x38 / 4])(primary, &wfx);
  if (hr != 0) {
    return 0U;
  }

  if (p[0x18] != 0U) {
    static const uint32_t kIidDS3DListener[4] = {0x279afa84U, 0x11ce4981U, 0x200021a5U, 0x60e50bafU};
    typedef int32_t (CL_STDCALL *PFN_QueryInterface)(void*, const void*, void**);
    void* listener = nullptr;
    p[2] = 0U;
    primary = cl_ptr32_decode<void>(p[1]);
    pri_vt = *reinterpret_cast<void***>(primary);
    reinterpret_cast<PFN_QueryInterface>(pri_vt[0])(primary, kIidDS3DListener, &listener);
    p[2] = cl_ptr32_encode(listener);
    if (p[2] == 0U) {
      return 0U;
    }
  }

  uint32_t caps[0x18] = {};
  caps[0] = 0x60U;
  ds = cl_ptr32_decode<void>(p[0]);
  ds_vt = *reinterpret_cast<void***>(ds);
  typedef int32_t (CL_STDCALL *PFN_GetCaps)(void*, void*);
  hr = reinterpret_cast<PFN_GetCaps>(ds_vt[0x10 / 4])(ds, caps);
  if (hr != 0) {
    return 0U;
  }
  if ((caps[1] & 0x10U) != 0U) {
    p[0x16] = caps[2];
    p[0x17] = caps[2];
  }

  p[0x0f] = max_se;
  p[0x10] = max_se;
  p[0x15] = max_se;
  p[0x11] = max_ch;
  p[0x12] = max_ch;

  uint32_t* arr_c = static_cast<uint32_t*>(malloc(static_cast<size_t>(max_se) * 4U));
  p[0x0c] = cl_ptr32_encode(arr_c);
  uint8_t* arr_d = static_cast<uint8_t*>(malloc(static_cast<size_t>(max_se)));
  p[0x0d] = cl_ptr32_encode(arr_d);
  uint32_t* arr_13 = static_cast<uint32_t*>(malloc(static_cast<size_t>(max_se) * 4U));
  p[0x13] = cl_ptr32_encode(arr_13);
  uint8_t* arr_14 = static_cast<uint8_t*>(malloc(static_cast<size_t>(max_se)));
  p[0x14] = cl_ptr32_encode(arr_14);
  uint32_t* arr_e = static_cast<uint32_t*>(malloc(static_cast<size_t>(max_se) * 4U));
  p[0x0e] = cl_ptr32_encode(arr_e);

  if (!arr_c || !arr_d || !arr_13 || !arr_14 || !arr_e) { /* 0x559310: cmp %ebx,%edi; jne 0x559326 (also 0x559329/55933c/559353/559366) */
    return 0U;
  }
  for (uint32_t i = 0U; i < max_se; ++i) {
    arr_c[i] = 0U;
    arr_d[i] = 0U;
    arr_e[i] = 0U;
  }
  for (uint32_t i = 0U; i < max_se; ++i) {
    arr_13[i] = 0U;
    arr_14[i] = 0U;
  }

  uint32_t spk_cfg = 0U;
  reinterpret_cast<uint8_t*>(p)[0x64] = 0U;
  ds = cl_ptr32_decode<void>(p[0]);
  ds_vt = *reinterpret_cast<void***>(ds);
  typedef int32_t (CL_STDCALL *PFN_GetSpkCfg)(void*, uint32_t*);
  hr = reinterpret_cast<PFN_GetSpkCfg>(ds_vt[0x2c / 4])(ds, &spk_cfg);
  if (hr == 0 && spk_cfg == 0U) {
    reinterpret_cast<uint8_t*>(p)[0x64] = 1U;
  }
  CL_IKSoundDev_CreatePrimaryBuf_00559970(self_v);
  return 1U;
}

// 0x0055ba20 FUN_0055ba20 (CL_SndFade_Reset_0055ba20)
// @verified: emu_ab
// @vita: no
extern "C" uint8_t CL_THISCALL CL_SndFade_Reset_0055ba20(void* self_v) {
  uint32_t* p = static_cast<uint32_t*>(self_v);
  p[1] = 0U;
  p[5] = 0U;
  p[6] = 0U;
  p[7] = 0U;
  p[8] = 0U;
  reinterpret_cast<uint8_t*>(p)[0x24] = 0U;
  p[10] = 0U;
  p[4] = 0U;
  p[2] = 0x3f800000U;
  p[3] = 0x3f800000U;
  return 1U;
}

// 0x005585a0 FUN_005585a0 (CL_IKSoundMgr_Shutdown_005585a0)
// @verified: emu_ab
// @vita: no
extern "C" uint8_t CL_THISCALL CL_IKSoundMgr_Shutdown_005585a0(void* self_v) {
  extern uint32_t CL_CDECL CL_Snd_DestroyObj_005566c0(void* obj_v);
  uint32_t* p = static_cast<uint32_t*>(self_v);
  if (p[0x10] != 0U) {
    CL_Snd_DestroyObj_005566c0(cl_ptr32_decode<void>(p[0x10]));
  }
  if (p[0x12] != 0U) {
    free(cl_ptr32_decode<void>(p[0x12]));
  }
  if (p[0x14] != 0U) {
    free(cl_ptr32_decode<void>(p[0x14]));
  }
  if (p[0x13] != 0U) {
    free(cl_ptr32_decode<void>(p[0x13]));
  }
  if (p[0x15] != 0U) {
    free(cl_ptr32_decode<void>(p[0x15]));
  }
  if (p[0x0e] != 0U) {
    void* obj = cl_ptr32_decode<void>(p[0x0e]);
    void** vt = *reinterpret_cast<void***>(obj);
    typedef void (CL_THISCALL *PFN_Dtor)(void*, uint32_t);
    reinterpret_cast<PFN_Dtor>(vt[0])(obj, 3U);
  }
  for (int i = 0x0d; i <= 0x17; ++i) {
    p[i] = 0U;
  }
  uintptr_t* sub_vt = cl_ptr32_decode<uintptr_t>(p[1]);
  typedef uint8_t (CL_THISCALL *PFN_FadeReset)(void*);
  reinterpret_cast<PFN_FadeReset>(sub_vt[2])(p + 1);
  return 1U;
}

// 0x00558500 FUN_00558500 (CL_IKSoundMgr_Init_00558500)
// @verified: emu_ab
// @vita: no
extern "C" uint8_t CL_THISCALL CL_IKSoundMgr_Init_00558500(void* self_v, const uint32_t* cfg) {
  uint32_t* p = static_cast<uint32_t*>(self_v);
  uintptr_t* vt = cl_ptr32_decode<uintptr_t>(p[0]);
  typedef uint8_t (CL_THISCALL *PFN_Shutdown)(void*);
  reinterpret_cast<PFN_Shutdown>(vt[2])(self_v);
  uintptr_t* sub_vt = cl_ptr32_decode<uintptr_t>(p[1]);
  typedef uint32_t (CL_CDECL *PFN_FadeStart)(void*, int32_t);
  reinterpret_cast<PFN_FadeStart>(sub_vt[1])(p + 1, 0);
  uint32_t* a48 = static_cast<uint32_t*>(malloc(0x200U));
  p[0x12] = cl_ptr32_encode(a48);
  uint32_t* a4c = static_cast<uint32_t*>(malloc(0x200U));
  p[0x13] = cl_ptr32_encode(a4c);
  uint32_t* a50 = static_cast<uint32_t*>(malloc(0x200U));
  p[0x14] = cl_ptr32_encode(a50);
  uint32_t* a54 = static_cast<uint32_t*>(malloc(0x200U));
  p[0x15] = cl_ptr32_encode(a54);
  const uint32_t count = cfg[1];
  p[0x17] = count;
  p[0x16] = count;
  std::memcpy(p + 0x18, cfg, 6U * sizeof(uint32_t));
  for (uint32_t i = 0U; i < count; ++i) {
    a4c[i] = 0U;
    a50[i] = 0U;
    a54[i] = 0U;
    a48[i] = 0U;
  }
  return 1U;
}

extern "C" void CL_CDECL CL_SndFade_Ctor1_0055b9c0(void*);

// 0x00558f40 Original vtable+0x60 getter, mov eax,[ecx+0x84].
extern "C" int32_t CL_THISCALL CL_IKSoundMgr_GetMode00558f40(void* self) {
  int32_t value;
  std::memcpy(&value, static_cast<uint8_t*>(self)+0x84,4);
  return value;
}

// 0x005584a0 IKSoundMgr destructor (normal SEH path 005584bd..005584e1).
extern "C" void CL_THISCALL CL_IKSoundMgr_Dtor005584a0(void* self) {
  uint32_t* p = static_cast<uint32_t*>(self);
  p[0] = cl_ptr32_encode(CL_GLOBAL_PTR(uintptr_t, g_IKSoundMgrVtbl_0059e664, 0x0059e664));
  CL_IKSoundMgr_Shutdown_005585a0(self);
  CL_SndFade_Ctor1_0055b9c0(static_cast<uint8_t*>(self) + 4U);
  p[0] = cl_ptr32_encode(CL_GLOBAL_PTR(uint32_t, g_SndVtbl_0059e6d8, 0x0059e6d8));
}

// 0x00558f50 Scalar deleting destructor, 00558f58 tests byte flags & 1.
extern "C" void* CL_THISCALL CL_IKSoundMgr_Delete00558f50(void* self, uint32_t flags) {
  CL_IKSoundMgr_Dtor005584a0(self);
  if ((flags & 1U) != 0U) free(self);
  return self;
}

// 0x00558410 FUN_00558410 (CL_IKSoundMgr_Ctor_00558410)
// @verified: emu_ab
// @vita: no
extern "C" void* CL_THISCALL CL_IKSoundMgr_Ctor_00558410(void* self_v) {
  extern void CL_CDECL CL_SndFade_Ctor0_0055b990(void* self_v);
  extern uint32_t CL_CDECL CL_SndFade_Start_0055b9f0(void* self_v, int32_t param);
  uintptr_t* fade_vt = CL_GLOBAL_PTR(uintptr_t, g_SndVtbl_0059e9b8, 0x0059e9b8);
  fade_vt[1] = reinterpret_cast<uintptr_t>(&CL_SndFade_Start_0055b9f0);
  fade_vt[2] = reinterpret_cast<uintptr_t>(&CL_SndFade_Reset_0055ba20);
  uintptr_t* mgr_vt = CL_GLOBAL_PTR(uintptr_t, g_IKSoundMgrVtbl_0059e664, 0x0059e664);
  mgr_vt[0] = reinterpret_cast<uintptr_t>(&CL_IKSoundMgr_Delete00558f50);
  mgr_vt[1] = reinterpret_cast<uintptr_t>(&CL_IKSoundMgr_Init_00558500);
  mgr_vt[2] = reinterpret_cast<uintptr_t>(&CL_IKSoundMgr_Shutdown_005585a0);
  mgr_vt[24] = reinterpret_cast<uintptr_t>(&CL_IKSoundMgr_GetMode00558f40);
  CL_SndFade_Ctor0_0055b990(static_cast<uint8_t*>(self_v) + 4U);
  uint32_t* p = static_cast<uint32_t*>(self_v);
  for (int i = 0xd; i <= 0x17; ++i) {
    p[i] = 0U;
  }
  p[0x21] = 0xffffffffU;
  p[0] = cl_ptr32_encode(mgr_vt);
  p[0x1e] = 0U;
  p[0x1f] = 0U;
  p[0x20] = 0U;
  return self_v;
}

// 0x00558140 FUN_00558140 (CL_IKSoundListener_Init_00558140)
// @verified: emu_ab
// @vita: no
extern "C" uint32_t CL_THISCALL CL_IKSoundListener_Init_00558140(void* self_v, const uint32_t* params) {
  if (!params) { /* 0x55814b: test %esi,%esi; jne 0x558159 */
    return 0U;
  }
  uint32_t* p = static_cast<uint32_t*>(self_v);
  uintptr_t* self_vt = cl_ptr32_decode<uintptr_t>(p[0]);
  typedef void (CL_THISCALL *PFN_Reset)(void*);
  reinterpret_cast<PFN_Reset>(self_vt[2])(self_v);
  const uint32_t dev = CL_Audio_GetWorkPtr_00556190();
  const uint32_t listener_h = CL_SoundObj_GetField08_00559960(cl_ptr32_decode<void>(dev));
  p[1] = listener_h;
  if (listener_h == 0U) {
    return 0U;
  }
  p[2] = params[0];
  p[3] = params[1];
  p[4] = params[2];
  p[5] = params[3];
  uint32_t ds3d[16] = {};
  ds3d[0] = 0x40U;
  ds3d[9] = 0x3f800000U;
  ds3d[11] = 0x3f800000U;
  ds3d[13] = params[3];
  ds3d[14] = params[1];
  ds3d[15] = params[2];
  void* listener = cl_ptr32_decode<void>(listener_h);
  void** l_vt = *reinterpret_cast<void***>(listener);
  typedef int32_t (CL_STDCALL *PFN_SetAllParams)(void*, const void*, uint32_t);
  reinterpret_cast<PFN_SetAllParams>(l_vt[0x28 / 4])(listener, ds3d, 0U);
  return 1U;
}

// 0x00556560 FUN_00556560 (CL_IKSound_Set3DListener_00556560)
// @verified: emu_ab
// @vita: no
extern "C" void CL_CDECL CL_IKSound_Set3DListener_00556560(const uint32_t* params) {
  CL_IKSoundListener_Init_00558140(
      CL_GLOBAL_PTR(uint32_t, g_SoundObj_01c73330, 0x01c73330), params);
}

// 0x00557100 FUN_00557100 (CL_IKSoundStream_ApplyVol_00557100)
// @verified: emu_ab
// @vita: no
extern "C" uint32_t CL_THISCALL CL_IKSoundStream_ApplyVol_00557100(void* self_v) {
  uint8_t* p = static_cast<uint8_t*>(self_v);
  uint32_t fader_h = 0U;
  uint32_t dsbuf_h = 0U;
  std::memcpy(&fader_h, p + 0x14U, 4U);
  if (fader_h == 0U) {
    return 0U;
  }
  std::memcpy(&dsbuf_h, p + 0x0cU, 4U);
  if (dsbuf_h == 0U) {
    return 0U;
  }
  void* fader = cl_ptr32_decode<void>(fader_h);
  void** f_vt = *reinterpret_cast<void***>(fader);
  typedef void (CL_THISCALL *PFN_FaderTick)(void*);
  typedef float (CL_THISCALL *PFN_FaderGet)(void*);
  reinterpret_cast<PFN_FaderTick>(f_vt[0x0c / 4])(fader);
  std::memcpy(&fader_h, p + 0x14U, 4U);
  fader = cl_ptr32_decode<void>(fader_h);
  f_vt = *reinterpret_cast<void***>(fader);
  const float lin = reinterpret_cast<PFN_FaderGet>(f_vt[0x1c / 4])(fader);
  float db = -10000.0f;
  if (lin != 0.0f) {
    db = static_cast<float>(std::log10(static_cast<double>(lin))) * 1000.0f;
    if (db < -10000.0f) {
      db = -10000.0f;
    }
  }
  float cur = 0.0f;
  std::memcpy(&cur, p + 0x6cU, 4U);
  if (cur != db) {
    std::memcpy(p + 0x6cU, &db, 4U);
    std::memcpy(&dsbuf_h, p + 0x0cU, 4U);
    void* dsbuf = cl_ptr32_decode<void>(dsbuf_h);
    void** d_vt = *reinterpret_cast<void***>(dsbuf);
    typedef int32_t (CL_STDCALL *PFN_SetVolume)(void*, int32_t);
    const int32_t hr = reinterpret_cast<PFN_SetVolume>(d_vt[0x3c / 4])(dsbuf, static_cast<int32_t>(db));
    return (hr != 0) ? 1U : 0U;
  }
  return 1U;
}

// 0x00557870 FUN_00557870 (CL_IKSoundStream_UpdatePos_00557870)
// @verified: emu_ab
// @vita: no
extern "C" uint32_t CL_THISCALL CL_IKSoundStream_UpdatePos_00557870(void* self_v) {
  uint32_t* p = static_cast<uint32_t*>(self_v);
  uint8_t* pb = static_cast<uint8_t*>(self_v);
  if (p[3] == 0U) {
    return 0U;
  }
  void* dsbuf = cl_ptr32_decode<void>(p[3]);
  void** d_vt = *reinterpret_cast<void***>(dsbuf);
  typedef int32_t (CL_STDCALL *PFN_GetCurPos)(void*, uint32_t*, uint32_t*);
  uint32_t play_cur = 0U;
  reinterpret_cast<PFN_GetCurPos>(d_vt[0x10 / 4])(dsbuf, &play_cur, nullptr);
  if (play_cur < p[0x0b]) {
    p[0x0c] += 1U;
  }
  p[0x0b] = play_cur;
  uint16_t blk = 0U;
  std::memcpy(&blk, pb + 0x60U, 2U);
  const uint32_t wrap_samples = p[0x0c] * p[0x16];
  const uint32_t cur_samples = play_cur / static_cast<uint32_t>(blk);
  const float total_f = (static_cast<float>(wrap_samples) + static_cast<float>(wrap_samples)) +
                        static_cast<float>(cur_samples);
  p[0x0d] = static_cast<uint32_t>(static_cast<int32_t>(total_f));

  void* src = cl_ptr32_decode<void>(p[1]);
  void** s_vt = *reinterpret_cast<void***>(src);
  typedef int32_t (CL_THISCALL *PFN_SrcI32)(void*);
  if (reinterpret_cast<PFN_SrcI32>(s_vt[0x38 / 4])(src) != 0) {
    src = cl_ptr32_decode<void>(p[1]);
    s_vt = *reinterpret_cast<void***>(src);
    const int32_t loops = reinterpret_cast<PFN_SrcI32>(s_vt[0x38 / 4])(src);
    const int32_t per_loop = reinterpret_cast<PFN_SrcI32>(s_vt[0x30 / 4])(src);
    p[0x0e] = static_cast<uint32_t>(loops * per_loop);
  }

  const uint32_t limit = p[0x0e];
  if (limit != 0U) {
    std::memcpy(&blk, pb + 0x60U, 2U);
    const uint32_t cur_s2 = p[0x0b] / static_cast<uint32_t>(blk);
    const float half_s = static_cast<float>(p[0x16]);
    const int32_t adj = static_cast<int32_t>(static_cast<float>(cur_s2) - (half_s + half_s));
    if (static_cast<uint32_t>(p[0x0d] - static_cast<uint32_t>(adj)) >= limit) {
      dsbuf = cl_ptr32_decode<void>(p[3]);
      d_vt = *reinterpret_cast<void***>(dsbuf);
      typedef int32_t (CL_STDCALL *PFN_GetStatus)(void*, uint32_t*);
      typedef int32_t (CL_STDCALL *PFN_Play)(void*, uint32_t, uint32_t, uint32_t);
      uint32_t status = 0U;
      reinterpret_cast<PFN_GetStatus>(d_vt[0x24 / 4])(dsbuf, &status);
      if ((status & 4U) != 0U) {
        dsbuf = cl_ptr32_decode<void>(p[3]);
        d_vt = *reinterpret_cast<void***>(dsbuf);
        reinterpret_cast<PFN_Play>(d_vt[0x30 / 4])(dsbuf, 0U, 0U, 0U);
      }
    }
  }
  return 1U;
}

// 0x00557390 FUN_00557390 (CL_IKSoundStream_FillLoop_00557390)
// @verified: emu_ab
// @vita: no
extern "C" uint32_t CL_THISCALL CL_IKSoundStream_FillLoop_00557390(void* self_v, int32_t frames) {
  uint32_t tmp_buf[5] = {};
  CL_SoundObj_ResetHeader_0055a9d0(tmp_buf);
  uint32_t* p = static_cast<uint32_t*>(self_v);
  uint8_t* pb = static_cast<uint8_t*>(self_v);
  if (p[1] == 0U) {
    CL_IKSoundBuf_Release_0055a9f0(tmp_buf);
    return 0U;
  }
  uint16_t blk = 0U;
  std::memcpy(&blk, pb + 0x60U, 2U);
  uint32_t req_bytes = static_cast<uint32_t>(blk) * static_cast<uint32_t>(frames);

  void* src = cl_ptr32_decode<void>(p[1]);
  void** s_vt = *reinterpret_cast<void***>(src);
  typedef int32_t (CL_THISCALL *PFN_SrcType)(void*);
  typedef void (CL_THISCALL *PFN_SrcRead)(void*, void*, int32_t);

  uint32_t src_data_h = 0U;
  uint32_t avail = 0U;
  if (pb[0x74] != 0U && reinterpret_cast<PFN_SrcType>(s_vt[0x44 / 4])(src) == 2) {
    src = cl_ptr32_decode<void>(p[1]);
    s_vt = *reinterpret_cast<void***>(src);
    if (reinterpret_cast<PFN_SrcType>(s_vt[0x44 / 4])(src) != 2) {
      src = cl_ptr32_decode<void>(p[1]);
      s_vt = *reinterpret_cast<void***>(src);
      reinterpret_cast<PFN_SrcRead>(s_vt[0x14 / 4])(src, tmp_buf, frames);
    }
    avail = CL_SoundObj_GetField08_0055abb0(tmp_buf);
    src_data_h = CL_SoundObj_GetField00_0055ab60(tmp_buf);
  } else {
    src = cl_ptr32_decode<void>(p[1]);
    s_vt = *reinterpret_cast<void***>(src);
    reinterpret_cast<PFN_SrcRead>(s_vt[0x14 / 4])(src, tmp_buf, frames);
    src_data_h = CL_SoundObj_GetField00_0055ab60(tmp_buf);
    avail = CL_SoundObj_GetField08_0055abb0(tmp_buf);
  }

  const uint32_t dev_h = CL_Audio_GetWorkPtr_00556190();
  const uint32_t slot_h = CL_SoundObj_LookupSlot30_005598e0(cl_ptr32_decode<void>(dev_h), p[2]);
  void* slot_buf = cl_ptr32_decode<void>(slot_h);
  void** sb_vt = *reinterpret_cast<void***>(slot_buf);
  typedef int32_t (CL_STDCALL *PFN_GetCaps)(void*, void*);
  uint32_t caps[5] = {};
  caps[0] = 0x14U;
  reinterpret_cast<PFN_GetCaps>(sb_vt[0x0c / 4])(slot_buf, caps);
  if (caps[2] < req_bytes) {
    req_bytes = caps[2];
  }

  void* ptr1 = nullptr;
  uint32_t len1 = 0U;
  void* ptr2 = nullptr;
  uint32_t len2 = 0U;
  void* dsbuf = cl_ptr32_decode<void>(p[3]);
  void** d_vt = *reinterpret_cast<void***>(dsbuf);
  typedef int32_t (CL_STDCALL *PFN_Lock)(void*, uint32_t, uint32_t, void**, uint32_t*, void**, uint32_t*, uint32_t);
  typedef int32_t (CL_STDCALL *PFN_Unlock)(void*, void*, uint32_t, void*, uint32_t);
  const int32_t hr = reinterpret_cast<PFN_Lock>(d_vt[0x2c / 4])(
      dsbuf, p[9], req_bytes, &ptr1, &len1, &ptr2, &len2, 0U);
  if (hr >= 0) {
    const uint8_t* src_bytes = cl_ptr32_decode<const uint8_t>(src_data_h);
    uint32_t rem = 0U;
    if (avail > len1) {
      if (len1 != 0U) {
        std::memcpy(ptr1, src_bytes, len1);
      }
      rem = avail - len1;
    } else if (avail == len1) {
      if (avail != 0U) {
        std::memcpy(ptr1, src_bytes, avail);
      }
      rem = 0U;
    } else {
      if (avail != 0U) {
        std::memcpy(ptr1, src_bytes, avail);
      }
      const uint32_t pad = len1 - avail;
      if (pad != 0U) {
        std::memset(static_cast<uint8_t*>(ptr1) + avail, 0, pad);
      }
      rem = 0U;
    }
    if (ptr2 != nullptr) { /* 0x557594: cmp %esi,%edx; je 0x5575e6 */
      if (rem != 0U) {
        std::memcpy(ptr2, src_bytes + len1, rem);
      }
      if (rem < len2) {
        const uint32_t pad2 = len2 - rem;
        if (pad2 != 0U) {
          std::memset(static_cast<uint8_t*>(ptr2) + rem, 0, pad2);
        }
      }
    }
    dsbuf = cl_ptr32_decode<void>(p[3]);
    d_vt = *reinterpret_cast<void***>(dsbuf);
    reinterpret_cast<PFN_Unlock>(d_vt[0x4c / 4])(dsbuf, ptr1, len1, ptr2, len2);
  }
  const uint32_t next_pos = p[9] + len1 + len2;
  p[9] = next_pos;
  const uint32_t mod = next_pos % p[7];
  if (mod < next_pos) {
    p[9] = mod;
    p[10] += next_pos / p[7];
  }
  CL_IKSoundBuf_Release_0055a9f0(tmp_buf);
  return 1U;
}

// 0x00557660 FUN_00557660 (CL_IKSoundStream_FillOnce_00557660)
// @verified: emu_ab
// @vita: no
extern "C" uint32_t CL_THISCALL CL_IKSoundStream_FillOnce_00557660(void* self_v, uint32_t frames) {
  uint32_t tmp_buf[5] = {};
  CL_SoundObj_ResetHeader_0055a9d0(tmp_buf);
  uint32_t* p = static_cast<uint32_t*>(self_v);
  if (p[1] == 0U) {
    CL_IKSoundBuf_Release_0055a9f0(tmp_buf);
    return 0U;
  }
  void* src = cl_ptr32_decode<void>(p[1]);
  void** s_vt = *reinterpret_cast<void***>(src);
  typedef void (CL_THISCALL *PFN_SrcRead)(void*, void*, uint32_t);
  reinterpret_cast<PFN_SrcRead>(s_vt[0x14 / 4])(src, tmp_buf, frames);
  const uint32_t avail = CL_SoundObj_GetField08_0055abb0(tmp_buf);
  if (avail == 0U) {
    CL_IKSoundBuf_Release_0055a9f0(tmp_buf);
    return 1U;
  }
  void* ptr1 = nullptr;
  uint32_t len1 = 0U;
  void* ptr2 = nullptr;
  uint32_t len2 = 0U;
  void* dsbuf = cl_ptr32_decode<void>(p[3]);
  void** d_vt = *reinterpret_cast<void***>(dsbuf);
  typedef int32_t (CL_STDCALL *PFN_Lock)(void*, uint32_t, uint32_t, void**, uint32_t*, void**, uint32_t*, uint32_t);
  typedef int32_t (CL_STDCALL *PFN_Unlock)(void*, void*, uint32_t, void*, uint32_t);
  const int32_t hr = reinterpret_cast<PFN_Lock>(d_vt[0x2c / 4])(
      dsbuf, p[9], avail, &ptr1, &len1, &ptr2, &len2, 0U);
  if (hr >= 0) {
    uint32_t rem = 0U;
    if (avail > len1) {
      const uint8_t* src_bytes = cl_ptr32_decode<const uint8_t>(CL_SoundObj_GetField00_0055ab60(tmp_buf));
      if (len1 != 0U) {
        std::memcpy(ptr1, src_bytes, len1);
      }
      rem = avail - len1;
    } else {
      const uint8_t* src_bytes = cl_ptr32_decode<const uint8_t>(CL_SoundObj_GetField00_0055ab60(tmp_buf));
      if (avail != 0U) {
        std::memcpy(ptr1, src_bytes, avail);
      }
      rem = 0U;
    }
    if (ptr2 != nullptr && rem != 0U) { /* 0x557789: test %ecx,%ecx; je; 0x55778d: test %ebp,%ebp; je */
      const uint8_t* src_bytes = cl_ptr32_decode<const uint8_t>(CL_SoundObj_GetField00_0055ab60(tmp_buf));
      std::memcpy(ptr2, src_bytes + len1, rem);
    }
    dsbuf = cl_ptr32_decode<void>(p[3]);
    d_vt = *reinterpret_cast<void***>(dsbuf);
    reinterpret_cast<PFN_Unlock>(d_vt[0x4c / 4])(dsbuf, ptr1, len1, ptr2, len2);
  }
  const uint32_t next_pos = p[9] + len1 + len2;
  p[9] = next_pos;
  const uint32_t mod = next_pos % p[7];
  if (mod < next_pos) {
    p[9] = mod;
    p[10] += next_pos / p[7];
  }
  CL_IKSoundBuf_Release_0055a9f0(tmp_buf);
  return 1U;
}

// 0x005572d0 FUN_005572d0 (CL_IKSoundStream_Refill_005572d0)
// @verified: emu_ab
// @vita: no
extern "C" uint32_t CL_THISCALL CL_IKSoundStream_Refill_005572d0(void* self_v, float sec) {
  uint32_t* p = static_cast<uint32_t*>(self_v);
  uint8_t* pb = static_cast<uint8_t*>(self_v);
  if (p[1] == 0U) {
    return 0U;
  }
  if (p[0x0e] != 0U) {
    void* src = cl_ptr32_decode<void>(p[1]);
    void** s_vt = *reinterpret_cast<void***>(src);
    typedef uint32_t (CL_THISCALL *PFN_SrcPos)(void*);
    if (reinterpret_cast<PFN_SrcPos>(s_vt[0x2c / 4])(src) > p[0x0e]) {
      return 1U;
    }
  }
  uint32_t bytes = static_cast<uint32_t>(static_cast<int32_t>(static_cast<float>(p[0x17]) * sec));
  const uint32_t wr = p[9];
  const uint32_t rd = p[0x0b];
  if (rd < wr && rd <= (wr - p[7]) + bytes) {
    bytes = (p[7] - wr) + rd;
  }
  if (wr < rd && rd <= wr + bytes) {
    bytes = rd - wr;
  }
  uint16_t blk = 0U;
  std::memcpy(&blk, pb + 0x60U, 2U);
  if (pb[0x20] != 0U) {
    return CL_IKSoundStream_FillOnce_00557660(self_v, bytes / static_cast<uint32_t>(blk));
  }
  return CL_IKSoundStream_FillLoop_00557390(self_v, static_cast<int32_t>(bytes / static_cast<uint32_t>(blk)));
}

// 0x00556eb0 FUN_00556eb0 (CL_IKSoundStream_Start_00556eb0)
// @verified: emu_ab
// @vita: no
extern "C" uint32_t CL_THISCALL CL_IKSoundStream_Start_00556eb0(void* self_v) {
  uint32_t* p = static_cast<uint32_t*>(self_v);
  uint8_t* pb = static_cast<uint8_t*>(self_v);
  if (p[3] == 0U || p[1] == 0U) {
    return 0U;
  }
  void* dsbuf = cl_ptr32_decode<void>(p[3]);
  void** d_vt = *reinterpret_cast<void***>(dsbuf);
  typedef int32_t (CL_STDCALL *PFN_Stop)(void*);
  typedef int32_t (CL_STDCALL *PFN_SetCurPos)(void*, uint32_t);
  typedef int32_t (CL_STDCALL *PFN_GetStatus)(void*, uint32_t*);
  typedef int32_t (CL_STDCALL *PFN_Play)(void*, uint32_t, uint32_t, uint32_t);
  reinterpret_cast<PFN_Stop>(d_vt[0x48 / 4])(dsbuf);
  pb[0x20] = 0U;
  CL_IKSoundStream_ApplyVol_00557100(self_v);
  p[0x0e] = 0U;

  void* src = cl_ptr32_decode<void>(p[1]);
  void** s_vt = *reinterpret_cast<void***>(src);
  typedef float (CL_THISCALL *PFN_SrcF32)(void*);
  typedef int32_t (CL_THISCALL *PFN_SrcI32)(void*);
  if (reinterpret_cast<PFN_SrcF32>(s_vt[0x28 / 4])(src) == 0.0f) {
    dsbuf = cl_ptr32_decode<void>(p[3]);
    d_vt = *reinterpret_cast<void***>(dsbuf);
    reinterpret_cast<PFN_SetCurPos>(d_vt[0x34 / 4])(dsbuf, 0U);
    uint16_t blk = 0U;
    std::memcpy(&blk, pb + 0x60U, 2U);
    p[9] = 0U;
    p[0x0d] = 0U;
    CL_IKSoundStream_FillLoop_00557390(self_v, static_cast<int32_t>(p[7] / static_cast<uint32_t>(blk)));
  }

  uint32_t flags = 0U;
  src = cl_ptr32_decode<void>(p[1]);
  s_vt = *reinterpret_cast<void***>(src);
  if (reinterpret_cast<PFN_SrcI32>(s_vt[0x38 / 4])(src) != 0) {
    src = cl_ptr32_decode<void>(p[1]);
    s_vt = *reinterpret_cast<void***>(src);
    const int32_t loops = reinterpret_cast<PFN_SrcI32>(s_vt[0x38 / 4])(src);
    const int32_t per_loop = reinterpret_cast<PFN_SrcI32>(s_vt[0x30 / 4])(src);
    uint16_t blk = 0U;
    std::memcpy(&blk, pb + 0x60U, 2U);
    if (static_cast<uint32_t>(loops * per_loop * static_cast<int32_t>(blk)) != p[7]) {
      flags = 1U;
    }
  } else {
    flags = 1U;
  }

  const uint32_t dev_h = CL_Audio_GetWorkPtr_00556190();
  if (CL_SoundObj_GetFlag64_00559010(cl_ptr32_decode<void>(dev_h)) == 0U) {
    flags |= 4U;
  }

  uint32_t status = 0U;
  dsbuf = cl_ptr32_decode<void>(p[3]);
  d_vt = *reinterpret_cast<void***>(dsbuf);
  int32_t hr = reinterpret_cast<PFN_GetStatus>(d_vt[0x24 / 4])(dsbuf, &status);
  if (hr >= 0 && (status & 2U) == 0U) {
    dsbuf = cl_ptr32_decode<void>(p[3]);
    d_vt = *reinterpret_cast<void***>(dsbuf);
    hr = reinterpret_cast<PFN_Play>(d_vt[0x30 / 4])(dsbuf, 0U, 0U, flags);
    if (hr == 0) {
      dsbuf = cl_ptr32_decode<void>(p[3]);
      d_vt = *reinterpret_cast<void***>(dsbuf);
      hr = reinterpret_cast<PFN_GetStatus>(d_vt[0x24 / 4])(dsbuf, &status);
      if (hr >= 0 && (status & 1U) != 0U && (status & 2U) == 0U) {
        CL_IKSoundStream_UpdatePos_00557870(self_v);
        p[6] = 3U;
        return 1U;
      }
    }
  }
  void* owner = cl_ptr32_decode<void>(p[0]);
  void** o_vt = *reinterpret_cast<void***>(owner);
  typedef void (CL_THISCALL *PFN_OnErr)(void*, uint32_t);
  reinterpret_cast<PFN_OnErr>(o_vt[0x5c / 4])(owner, 3U);
  p[6] = 6U;
  return 0U;
}

// 0x005571c0 FUN_005571c0 (CL_IKSoundStream_Tick_005571c0)
// @verified: emu_ab
// @vita: no
extern "C" void CL_THISCALL CL_IKSoundStream_Tick_005571c0(void* self_v) {
  uint32_t* p = static_cast<uint32_t*>(self_v);
  uint8_t* pb = static_cast<uint8_t*>(self_v);
  switch (p[6]) {
    case 0U: case 1U: case 4U: case 5U: case 6U:
      return;
    case 2U:
      CL_IKSoundStream_Start_00556eb0(self_v);
      return;
    default: {
      typedef void (CL_THISCALL *PFN_OnErr)(void*, uint32_t);
      if (p[3] == 0U || p[0] == 0U) {
        if (p[0] != 0U) {
          void* owner = cl_ptr32_decode<void>(p[0]);
          void** o_vt = *reinterpret_cast<void***>(owner);
          reinterpret_cast<PFN_OnErr>(o_vt[0x5c / 4])(owner, 2U);
        }
        p[6] = 6U;
        return;
      }
      void* dsbuf = cl_ptr32_decode<void>(p[3]);
      void** d_vt = *reinterpret_cast<void***>(dsbuf);
      typedef int32_t (CL_STDCALL *PFN_GetStatus)(void*, uint32_t*);
      typedef int32_t (CL_STDCALL *PFN_Restore)(void*);
      typedef int32_t (CL_STDCALL *PFN_Stop)(void*);
      uint32_t status = 0U;
      int32_t hr = reinterpret_cast<PFN_GetStatus>(d_vt[0x24 / 4])(dsbuf, &status);
      if (hr < 0) {
        return;
      }
      if ((status & 2U) != 0U) {
        for (;;) {
          dsbuf = cl_ptr32_decode<void>(p[3]);
          d_vt = *reinterpret_cast<void***>(dsbuf);
          hr = reinterpret_cast<PFN_Restore>(d_vt[0x50 / 4])(dsbuf);
          if (static_cast<uint32_t>(hr) == 0x88780096U) {
            cl_plat_sleep_ms(10U);
            continue;
          }
          if (hr == 0) {
            break;
          }
        }
      }
      if (CL_IKSoundStream_UpdatePos_00557870(self_v) == 0U) {
        dsbuf = cl_ptr32_decode<void>(p[3]);
        d_vt = *reinterpret_cast<void***>(dsbuf);
        reinterpret_cast<PFN_Stop>(d_vt[0x48 / 4])(dsbuf);
        status &= ~1U;
      }
      if ((status & 1U) == 0U) {
        void* owner = cl_ptr32_decode<void>(p[0]);
        void** o_vt = *reinterpret_cast<void***>(owner);
        reinterpret_cast<PFN_OnErr>(o_vt[0x5c / 4])(owner, 3U);
        p[6] = 6U;
        return;
      }
      CL_IKSoundStream_ApplyVol_00557100(self_v);
      if (pb[0x74] == 0U) {
        CL_IKSoundStream_Refill_005572d0(self_v, 0.5f);
      }
      return;
    }
  }
}

// 0x00557f40 FUN_00557f40 (CL_IKSoundPool_Pump_00557f40)
// @verified: emu_ab
// @vita: no
extern "C" uint32_t CL_THISCALL CL_IKSoundPool_Pump_00557f40(void* self_v) {
  extern void* CL_CDECL CL_IKSound_GetInstance(void);
  extern uint32_t CL_CDECL CL_Snd_StopAndFree_005565f0(void* obj_v);
  uint32_t* p = static_cast<uint32_t*>(self_v);
  cl_plat_wait_single(p[0], 0xffffffffU);
  if (p[2] != 0U && ((p[3] - p[2]) & 0xfffffffcU) != 0U) {
    void* mgr = CL_IKSound_GetInstance();
    int32_t idx = 0;
    for (;;) {
      const int32_t cnt = (p[2] == 0U) ? 0 : (static_cast<int32_t>(p[3] - p[2]) >> 2);
      if (idx == cnt) {
        break;
      }
      uint32_t* arr = cl_ptr32_decode<uint32_t>(p[2]);
      const uint32_t elem_h = arr[idx];
      if (elem_h != 0U) {
        void* elem = cl_ptr32_decode<void>(elem_h);
        void** e_vt = *reinterpret_cast<void***>(elem);
        typedef void* (CL_THISCALL *PFN_GetStream)(void*);
        typedef int32_t (CL_THISCALL *PFN_GetState)(void*);
        typedef uint8_t (CL_THISCALL *PFN_CanRemove)(void*);
        typedef void (CL_THISCALL *PFN_MgrNotify)(void*, void*);

        uint8_t* stream = static_cast<uint8_t*>(reinterpret_cast<PFN_GetStream>(e_vt[0x60 / 4])(elem));
        if (stream[0x20] == 0U) {
          void* stream2 = reinterpret_cast<PFN_GetStream>(e_vt[0x60 / 4])(elem);
          CL_IKSoundStream_Tick_005571c0(stream2);
        }
        const int32_t st = reinterpret_cast<PFN_GetState>(e_vt[0x4c / 4])(elem);
        if (st >= 2) {
          if (st <= 3) {
            if (reinterpret_cast<PFN_CanRemove>(e_vt[0x54 / 4])(elem) != 0U) {
              uintptr_t* m_vt = cl_ptr32_decode<uintptr_t>(*static_cast<uint32_t*>(mgr));
              reinterpret_cast<PFN_MgrNotify>(m_vt[0x24 / 4])(mgr, elem);
              CL_Snd_StopAndFree_005565f0(elem);
              arr[idx] = 0U;
            }
          } else if (st == 4) {
            CL_Snd_StopAndFree_005565f0(elem);
            arr[idx] = 0U;
          }
        }
      }
      ++idx;
    }
    int32_t i = (p[2] == 0U) ? 0 : (static_cast<int32_t>(p[3] - p[2]) >> 2);
    while (--i >= 0) {
      uint32_t* arr = cl_ptr32_decode<uint32_t>(p[2]);
      if (arr[i] == 0U) {
        const int32_t cur_cnt = static_cast<int32_t>(p[3] - p[2]) >> 2;
        for (int32_t j = i + 1; j < cur_cnt; ++j) {
          arr[j - 1] = arr[j];
        }
        p[3] -= 4U;
      }
    }
  }
  cl_plat_release_semaphore(p[0], 1);
  return 1U;
}

// 0x00557c80 FUN_00557c80 (CL_IKSoundPool_Reset_00557c80)
// @verified: emu_ab
// @vita: no
extern "C" uint32_t CL_THISCALL CL_IKSoundPool_Reset_00557c80(void* self_v) {
  uint32_t* p = static_cast<uint32_t*>(self_v);
  if (p[2] != p[3]) {
    uint32_t i = 0U;
    do {
      uint32_t* arr = cl_ptr32_decode<uint32_t>(p[2]);
      if (arr[i] != 0U) {
        void* elem = cl_ptr32_decode<void>(arr[i]);
        void** e_vt = *reinterpret_cast<void***>(elem);
        typedef void (CL_THISCALL *PFN_Stop)(void*);
        typedef void (CL_THISCALL *PFN_SetState)(void*, uint32_t);
        reinterpret_cast<PFN_Stop>(e_vt[0x24 / 4])(elem);
        elem = cl_ptr32_decode<void>(arr[i]);
        e_vt = *reinterpret_cast<void***>(elem);
        reinterpret_cast<PFN_SetState>(e_vt[0x5c / 4])(elem, 4U);
      }
      ++i;
    } while (p[2] + i * 4U != p[3]);
  }
  while (p[2] != 0U && ((p[3] - p[2]) & 0xfffffffcU) != 0U) {
    CL_IKSoundPool_Pump_00557f40(self_v);
    cl_plat_sleep_ms(0x32U);
  }
  if (p[0] != 0U) {
    cl_plat_close_handle(cl_ptr32_decode<void>(p[0]));
  }
  p[0] = 0U;
  p[0] = cl_plat_create_semaphore(1, 0x80);
  return 1U;
}

// 0x00557d00 FUN_00557d00 (CL_IKSoundPool_Shutdown_00557d00)
// @verified: emu_ab
// @vita: no
extern "C" uint32_t CL_THISCALL CL_IKSoundPool_Shutdown_00557d00(void* self_v) {
  uint32_t* p = static_cast<uint32_t*>(self_v);
  if (p[2] != p[3]) {
    uint32_t i = 0U;
    do {
      uint32_t* arr = cl_ptr32_decode<uint32_t>(p[2]);
      if (arr[i] != 0U) {
        void* elem = cl_ptr32_decode<void>(arr[i]);
        void** e_vt = *reinterpret_cast<void***>(elem);
        typedef void (CL_THISCALL *PFN_Stop)(void*);
        typedef void (CL_THISCALL *PFN_SetState)(void*, uint32_t);
        reinterpret_cast<PFN_Stop>(e_vt[0x24 / 4])(elem);
        elem = cl_ptr32_decode<void>(arr[i]);
        e_vt = *reinterpret_cast<void***>(elem);
        reinterpret_cast<PFN_SetState>(e_vt[0x5c / 4])(elem, 4U);
      }
      ++i;
    } while (p[2] + i * 4U != p[3]);
  }
  while (p[2] != 0U && ((p[3] - p[2]) & 0xfffffffcU) != 0U) {
    CL_IKSoundPool_Pump_00557f40(self_v);
    cl_plat_sleep_ms(0x32U);
  }
  if (p[0] != 0U) {
    cl_plat_close_handle(cl_ptr32_decode<void>(p[0]));
  }
  p[0] = 0U;
  return 1U;
}

// 0x00555e70 FUN_00555e70 (CL_IKSound_StartEngine_00555e70)
// @verified: emu_ab
// @vita: no
extern "C" uint32_t CL_CDECL CL_IKSound_StartEngine_00555e70(void) {
  CL_GLOBAL_VAR(uint32_t, g_Unk01c7339c, 0x01c7339c) = 0U;
  CL_GLOBAL_VAR(uint32_t, g_IKSoundMgrObj_01c733a0, 0x01c733a0) = 0U;
  CL_IKSoundPool_Reset_00557c80(CL_GLOBAL_PTR(uint32_t, g_IKSoundPool_01c73388, 0x01c73388));
  uint32_t* cfg = CL_GLOBAL_PTR(uint32_t, g_IKSoundCfg_01c73318, 0x01c73318);
  const uint32_t u4 = cfg[5];
  const uint32_t u2 = cfg[2];
  const uint32_t u1 = cfg[1];
  const uint32_t u3 = cfg[3];
  const uint32_t prev_dev = CL_GLOBAL_VAR(uint32_t, g_Unk01c7339c, 0x01c7339c);
  if (prev_dev != 0U) {
    CL_IKSoundDev_Shutdown_005593f0(cl_ptr32_decode<void>(prev_dev));
    const uint32_t dev2 = CL_GLOBAL_VAR(uint32_t, g_Unk01c7339c, 0x01c7339c);
    if (dev2 != 0U) {
      void* dp = cl_ptr32_decode<void>(dev2);
      CL_IKSoundDev_Dtor_00559080(dp);
      free(dp);
    }
  }
  CL_GLOBAL_VAR(uint32_t, g_Unk01c7339c, 0x01c7339c) = 0U;
  void* dev_mem = malloc(0x68U);
  void* dev_obj = (dev_mem != nullptr) ? CL_IKSoundDev_Ctor_00559020(dev_mem) : nullptr; // 0x555f26: test %eax,%eax; je 0x555f3e
  CL_GLOBAL_VAR(uint32_t, g_Unk01c7339c, 0x01c7339c) = cl_ptr32_encode(dev_obj);
  if ((CL_IKSoundDev_Init_005590f0(dev_obj, u3, u1, u2, u4) & 0xffU) == 0U) {
    return 0U;
  }
  void* mgr_mem = malloc(0x88U);
  void* mgr_obj = (mgr_mem != nullptr) ? CL_IKSoundMgr_Ctor_00558410(mgr_mem) : nullptr; // 0x555fb3: test %eax,%eax; je 0x555fcb
  CL_GLOBAL_VAR(uint32_t, g_IKSoundMgrObj_01c733a0, 0x01c733a0) = cl_ptr32_encode(mgr_obj);
  uintptr_t* m_vt = cl_ptr32_decode<uintptr_t>(*static_cast<uint32_t*>(mgr_obj));
  typedef uint8_t (CL_THISCALL *PFN_MgrInit)(void*, const uint32_t*);
  reinterpret_cast<PFN_MgrInit>(m_vt[1])(mgr_obj, cfg);
  return 1U;
}

// 0x005561a0 FUN_005561a0 (CL_IKSound_Init_005561a0)
// @verified: emu_ab
// @vita: no
extern "C" uint8_t CL_CDECL CL_IKSound_Init_005561a0(const uint32_t* init_cfg) {
  if (!init_cfg || init_cfg[3] == 0U || static_cast<int32_t>(init_cfg[2]) < 1 || static_cast<int32_t>(init_cfg[1]) < 1) { /* 0x5561b2: cmp %ebx,%esi; jne 0x5561e4 (also 0x5561e4/556217/55624a) */
    return 0U;
  }
  uint32_t* cfg = CL_GLOBAL_PTR(uint32_t, g_IKSoundCfg_01c73318, 0x01c73318);
  if ((cfg[4] & 0xffU) == 0U) {
    CL_IKSoundPool_Shutdown_00557d00(CL_GLOBAL_PTR(uint32_t, g_IKSoundPool_01c73388, 0x01c73388));
    const uint32_t mgr_h = CL_GLOBAL_VAR(uint32_t, g_IKSoundMgrObj_01c733a0, 0x01c733a0);
    if (mgr_h != 0U) { /* 0x5562cd: cmp %ebx,%ecx; je 0x5562e6 */
      void* mgr = cl_ptr32_decode<void>(mgr_h);
      uintptr_t* m_vt = cl_ptr32_decode<uintptr_t>(*static_cast<uint32_t*>(mgr));
      typedef uint8_t (CL_THISCALL *PFN_MgrShut)(void*);
      reinterpret_cast<PFN_MgrShut>(m_vt[2])(mgr);
      const uint32_t mgr_h2 = CL_GLOBAL_VAR(uint32_t, g_IKSoundMgrObj_01c733a0, 0x01c733a0);
      if (mgr_h2 != 0U) { /* 0x5562dc: cmp %ebx,%ecx; je 0x5562e6 */
        void* mgr2 = cl_ptr32_decode<void>(mgr_h2);
        uintptr_t* m_vt2 = cl_ptr32_decode<uintptr_t>(*static_cast<uint32_t*>(mgr2));
        typedef void (CL_THISCALL *PFN_MgrDtor)(void*, uint32_t);
        reinterpret_cast<PFN_MgrDtor>(m_vt2[0])(mgr2, 1U);
      }
    }
    const uint32_t dev = CL_GLOBAL_VAR(uint32_t, g_Unk01c7339c, 0x01c7339c);
    if (dev != 0U) {
      CL_IKSoundDev_Shutdown_005593f0(cl_ptr32_decode<void>(dev));
      const uint32_t dev2 = CL_GLOBAL_VAR(uint32_t, g_Unk01c7339c, 0x01c7339c);
      if (dev2 != 0U) {
        void* dp = cl_ptr32_decode<void>(dev2);
        CL_IKSoundDev_Dtor_00559080(dp);
        free(dp);
      }
    }
    CL_GLOBAL_VAR(uint32_t, g_Unk01c7339c, 0x01c7339c) = 0U;
    CL_GLOBAL_VAR(uint32_t, g_IKSoundMgrObj_01c733a0, 0x01c733a0) = 0U;
    CL_GLOBAL_VAR(int32_t, g_IKSoundThread_00627c6c, 0x00627c6c) = -1;
  } else {
    const uint32_t ev0 = CL_GLOBAL_VAR(uint32_t, g_IKSoundEvt0_01c733a4, 0x01c733a4);
    if (ev0 != 0U) {
      cl_plat_pulse_event(ev0);
      cl_plat_sleep_ms(200U);
      cl_plat_close_handle(cl_ptr32_decode<void>(CL_GLOBAL_VAR(uint32_t, g_IKSoundEvt0_01c733a4, 0x01c733a4)));
      CL_GLOBAL_VAR(uint32_t, g_IKSoundEvt0_01c733a4, 0x01c733a4) = 0U;
    }
  }
  std::memcpy(cfg, init_cfg, 6U * sizeof(uint32_t));
  if ((cfg[4] & 0xffU) == 0U) {
    return static_cast<uint8_t>(CL_IKSound_StartEngine_00555e70());
  }
  if (CL_GLOBAL_VAR(int32_t, g_IKSoundThread_00627c6c, 0x00627c6c) == -1) {
    const uint32_t e0 = cl_plat_create_event();
    CL_GLOBAL_VAR(uint32_t, g_IKSoundEvt0_01c733a4, 0x01c733a4) = e0;
    const uint32_t e1 = cl_plat_create_event();
    CL_GLOBAL_VAR(uint32_t, g_IKSoundEvt1_01c733a8, 0x01c733a8) = e1;
    cl_plat_reset_event(CL_GLOBAL_VAR(uint32_t, g_IKSoundEvt0_01c733a4, 0x01c733a4));
    cl_plat_reset_event(CL_GLOBAL_VAR(uint32_t, g_IKSoundEvt1_01c733a8, 0x01c733a8));
    CL_GLOBAL_VAR(int32_t, g_IKSoundThread_00627c6c, 0x00627c6c) = cl_plat_begin_thread(0x005563d0U);
    cl_plat_wait_multiple(1U, &CL_GLOBAL_VAR(uint32_t, g_IKSoundEvt1_01c733a8, 0x01c733a8), 1, 0xffffffffU);
    cl_plat_close_handle(cl_ptr32_decode<void>(CL_GLOBAL_VAR(uint32_t, g_IKSoundEvt1_01c733a8, 0x01c733a8)));
    CL_GLOBAL_VAR(uint32_t, g_IKSoundEvt1_01c733a8, 0x01c733a8) = 0U;
  }
  return 1U;
}

// 0x00556490 FUN_00556490 (CL_IKSound_Shutdown_00556490)
// @verified: emu_ab
// @vita: no
extern "C" uint32_t CL_CDECL CL_IKSound_Shutdown_00556490(void) {
  const uint32_t* cfg = CL_GLOBAL_PTR(uint32_t, g_IKSoundCfg_01c73318, 0x01c73318);
  if ((cfg[4] & 0xffU) != 0U) {
    const uint32_t ev0 = CL_GLOBAL_VAR(uint32_t, g_IKSoundEvt0_01c733a4, 0x01c733a4);
    if (ev0 != 0U) {
      cl_plat_pulse_event(ev0);
      cl_plat_sleep_ms(200U);
      cl_plat_close_handle(cl_ptr32_decode<void>(CL_GLOBAL_VAR(uint32_t, g_IKSoundEvt0_01c733a4, 0x01c733a4)));
      CL_GLOBAL_VAR(uint32_t, g_IKSoundEvt0_01c733a4, 0x01c733a4) = 0U;
    }
    return 1U;
  }
  CL_IKSoundPool_Shutdown_00557d00(CL_GLOBAL_PTR(uint32_t, g_IKSoundPool_01c73388, 0x01c73388));
  const uint32_t mgr_h = CL_GLOBAL_VAR(uint32_t, g_IKSoundMgrObj_01c733a0, 0x01c733a0);
  if (mgr_h != 0U) { /* 0x5564dd: test %ecx,%ecx; je 0x5564f6 */
    void* mgr = cl_ptr32_decode<void>(mgr_h);
    uintptr_t* m_vt = cl_ptr32_decode<uintptr_t>(*static_cast<uint32_t*>(mgr));
    typedef uint8_t (CL_THISCALL *PFN_MgrShut)(void*);
    reinterpret_cast<PFN_MgrShut>(m_vt[2])(mgr);
    const uint32_t mgr_h2 = CL_GLOBAL_VAR(uint32_t, g_IKSoundMgrObj_01c733a0, 0x01c733a0);
    if (mgr_h2 != 0U) { /* 0x5564ec: test %ecx,%ecx; je 0x5564f6 */
      void* mgr2 = cl_ptr32_decode<void>(mgr_h2);
      uintptr_t* m_vt2 = cl_ptr32_decode<uintptr_t>(*static_cast<uint32_t*>(mgr2));
      typedef void (CL_THISCALL *PFN_MgrDtor)(void*, uint32_t);
      reinterpret_cast<PFN_MgrDtor>(m_vt2[0])(mgr2, 1U);
    }
  }
  const uint32_t dev = CL_GLOBAL_VAR(uint32_t, g_Unk01c7339c, 0x01c7339c);
  if (dev != 0U) {
    CL_IKSoundDev_Shutdown_005593f0(cl_ptr32_decode<void>(dev));
    const uint32_t dev2 = CL_GLOBAL_VAR(uint32_t, g_Unk01c7339c, 0x01c7339c);
    if (dev2 != 0U) {
      void* dp = cl_ptr32_decode<void>(dev2);
      CL_IKSoundDev_Dtor_00559080(dp);
      free(dp);
    }
  }
  CL_GLOBAL_VAR(uint32_t, g_Unk01c7339c, 0x01c7339c) = 0U;
  CL_GLOBAL_VAR(uint32_t, g_IKSoundMgrObj_01c733a0, 0x01c733a0) = 0U;
  CL_GLOBAL_VAR(int32_t, g_IKSoundThread_00627c6c, 0x00627c6c) = -1;
  return 1U;
}

// 0x00570320 FUN_00570320 (CL_HetimaMovieObj_Shutdown_00570320)
// @verified: emu_ab
// @vita: no
extern "C" uint8_t CL_THISCALL CL_HetimaMovieObj_Shutdown_00570320(void* self_v) {
  uint32_t* p = static_cast<uint32_t*>(self_v);
  if (p[1] != 0U) {
    if (p[2] != 0U) {
      uint32_t i = 0U;
      do {
        uint32_t* arr = cl_ptr32_decode<uint32_t>(p[1]);
        if (arr[i] != 0U) {
          void* obj = cl_ptr32_decode<void>(arr[i]);
          void** vt = *reinterpret_cast<void***>(obj);
          typedef void (CL_THISCALL *PFN_Stop)(void*);
          typedef void (CL_THISCALL *PFN_Dtor)(void*, uint32_t);
          reinterpret_cast<PFN_Stop>(vt[2])(obj);
          reinterpret_cast<PFN_Dtor>(vt[0])(obj, 1U);
          arr = cl_ptr32_decode<uint32_t>(p[1]);
          arr[i] = 0U;
        }
        ++i;
      } while (i != p[2]);
    }
    free(cl_ptr32_decode<void>(p[1]));
  }
  p[1] = 0U;
  p[2] = 0U;
  p[0x44] = 0U;
  std::memset(p + 3, 0, 0x41U * sizeof(uint32_t));
  p[0x45] = 0U;
  p[0x46] = 0U;
  return 1U;
}

// 0x005702c0 FUN_005702c0 (CL_HetimaMovieObj_Init_005702c0)
// @verified: emu_ab
// @vita: no
extern "C" uint8_t CL_THISCALL CL_HetimaMovieObj_Init_005702c0(void* self_v, const uint32_t* params) {
  uint32_t* p = static_cast<uint32_t*>(self_v);
  uintptr_t* vt = cl_ptr32_decode<uintptr_t>(p[0]);
  typedef uint8_t (CL_THISCALL *PFN_Shutdown)(void*);
  reinterpret_cast<PFN_Shutdown>(vt[2])(self_v);
  p[0x45] = params[0];
  p[0x46] = params[1];
  p[2] = 3U;
  uint32_t* slots = static_cast<uint32_t*>(malloc(0x0cU));
  p[1] = cl_ptr32_encode(slots);
  if (slots == nullptr) { /* 0x5702f1: test %edi,%edi; jne 0x570306 */
    vt = cl_ptr32_decode<uintptr_t>(p[0]);
    reinterpret_cast<PFN_Shutdown>(vt[2])(self_v);
    return 0U;
  }
  for (uint32_t i = 0U; i < p[2]; ++i) {
    slots[i] = 0U;
  }
  return 1U;
}

// 0x005703b0 FUN_005703b0 (CL_HetimaMovieObj_SetDir_005703b0)
// @verified: emu_ab
// @vita: no
extern "C" uint8_t CL_THISCALL CL_HetimaMovieObj_SetDir_005703b0(void* self_v, uint32_t path_h) {
  uint32_t* p = static_cast<uint32_t*>(self_v);
  if (p[1] == 0U || p[2] == 0U) {
    return 0U;
  }
  char* dst = reinterpret_cast<char*>(p + 3);
  std::memset(dst, 0, 0x41U * 4U);
  if (path_h == 0U) {
    return 0U;
  }
  const char* src = cl_ptr32_decode<const char>(path_h);
  std::strcpy(dst, src);
  const size_t len = std::strlen(dst);
  if (len != 0U && dst[len - 1U] != '/' && dst[len - 1U] != '\\') {
    std::strcat(dst, "\\");
  }
  return 1U;
}

// 0x0056fc70 FUN_0056fc70 (CL_HetimaMovie_Init_0056fc70)
// @verified: emu_ab
// @vita: no
extern "C" uint8_t CL_CDECL CL_HetimaMovie_Init_0056fc70(const void* init_params) {
  extern void CL_CDECL CL_DShow_ObjCtor_00570240(void* self_v);
  if (!init_params) { /* 0x56fc93: test %esi,%esi; jne 0x56fcaf */
    return 0U;
  }
  if (CL_GLOBAL_VAR(uint32_t, g_VorbisFlag_01c734b8, 0x01c734b8) != 0U) {
    return 0U;
  }
  uintptr_t* dshow_vt = CL_GLOBAL_PTR(uintptr_t, g_DShowVtbl_0059ed9c, 0x0059ed9c);
  dshow_vt[1] = reinterpret_cast<uintptr_t>(&CL_HetimaMovieObj_Init_005702c0);
  dshow_vt[2] = reinterpret_cast<uintptr_t>(&CL_HetimaMovieObj_Shutdown_00570320);
  dshow_vt[3] = reinterpret_cast<uintptr_t>(&CL_HetimaMovieObj_SetDir_005703b0);
  void* mem = malloc(0x11cU);
  if (mem != nullptr) { /* 0x56fce1: test %eax,%eax; je 0x56fcf9 */
    CL_DShow_ObjCtor_00570240(mem);
  }
  CL_GLOBAL_VAR(uint32_t, g_VorbisFlag_01c734b8, 0x01c734b8) = cl_ptr32_encode(mem);
  uintptr_t* vt = cl_ptr32_decode<uintptr_t>(*static_cast<uint32_t*>(mem));
  typedef uint8_t (CL_THISCALL *PFN_MovieInit)(void*, const void*);
  const uint8_t ok = reinterpret_cast<PFN_MovieInit>(vt[1])(mem, init_params);
  if (ok == 0U) {
    return 0U;
  }
  return 1U;
}
#endif  // !defined(CL_VITA)

}  // namespace cl_decomp
