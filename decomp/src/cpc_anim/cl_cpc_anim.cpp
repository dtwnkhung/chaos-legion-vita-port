#include "cl_cpc_reloc.h"
#include "cl_port_guard.h"
#include "cl_types.h"
#include "cl_globals.h"
#include "cl_platform.h"

#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

namespace cl_decomp {

// Existing symbols defined in cl_cpc_loader.cpp / cl_d3d_scene.cpp / cl_d3d_mesh.cpp
extern "C" float*   CL_STDCALL CL_Mat4_Mul(float* out, const float* a, const float* b);
extern "C" float*   CL_STDCALL CL_Mat4_RotX(float* out, float angle);
extern "C" float*   CL_STDCALL CL_Mat4_RotY(float* out, float angle);
extern "C" float*   CL_STDCALL CL_Mat4_RotZ(float* out, float angle);
extern "C" void     CL_CDECL CL_Mat4_Identity(float* out);
extern "C" float*   CL_CDECL CL_Mat4_Transpose(float* out, const float* in);
extern "C" void     CL_CDECL CL_Mat4_InvRigid(float* out, const float* m);
extern "C" void     CL_CDECL CL_Vec3_Copy(uint32_t* dst, const uint32_t* src);
extern "C" void     CL_CDECL CL_Vec3_Add(float* out, const float* a, const float* b);
extern "C" float*   CL_CDECL CL_Vec3_Normalize(float* out, const float* in);
extern "C" float    CL_CDECL CL_Vec3_Length(const float* v);
extern "C" int32_t  CL_CDECL CL_Cpc_FindBoneById(const void* model_ptr, int32_t bone_id, int32_t start_idx);
extern "C" void     CL_CDECL CL_SetActiveCpcBase(const void* base);
extern "C" void     CL_CDECL CL_Material_FormatTexAnimName(void* mat_ptr, int32_t frame_offset);
extern "C" void     CL_CDECL CL_List32_Append(uint32_t* head32, void* node);
extern "C" void     CL_CDECL CL_List32_Remove(uint32_t* head32, void* node);
extern "C" void     CL_CDECL CL_Mat4_ApplyEulerZXY(float* out, const float* in, const float* euler_xyz);
extern "C" void     CL_CDECL CL_Mat4_SetRowsAddPos(float* out, const float* m_in, const float* pos4);
extern "C" void     CL_CDECL CL_Mat4_MulRotX(float* out, const float* in, float angle);
extern "C" void     CL_CDECL CL_Mat4_MulRotY(float* out, const float* in, float angle);
extern "C" void     CL_CDECL CL_Mat4_MulRotZ(float* out, const float* in, float angle);
extern "C" void     CL_CDECL CL_NoOpLog(void);
extern "C" void     CL_CDECL CL_Cpc_ClearEventTrackA(void* actor_obj);
extern "C" void     CL_CDECL CL_Cpc_ClearEventTrackB(void* actor_obj);
extern "C" void     CL_CDECL CL_Mat4_MulRevProxy(float* out, const float* a, const float* b);
extern "C" uint32_t CL_CDECL CL_TempMat_TransformVec4WFix16(float* out, const float* in);
extern "C" void     CL_CDECL CL_TempMat_TransformVec3Mat(float* out, const float* in);
extern "C" void     CL_CDECL CL_Camera_GetLockOnAimPos(float* out4, const void* actor);
extern "C" float    CL_CDECL CL_Vec3_Dist3D(const float* a, const float* b);
extern "C" void     CL_CDECL CL_Vec3_NormalizeVec4(float* out, const float* in);
extern "C" float    CL_CDECL CL_ClampFloatRange(float lo, float hi, float val);
extern "C" void     CL_CDECL CL_Actor_UpdateOpacityByDist(uint8_t* actor);
extern "C" void     CL_CDECL CL_ShadowQueue_PushActor(void* actor_obj);

extern "C" void CL_CDECL CL_Scene_DrawPrimGroup(
    void* d3d_dev, const void* mesh_prim, const void* anim_ctrl,
    const void* mat_arr, const float* mat_anim_state, const void* tex_entries,
    const void* tex_cache_ptrs, const float* bone_mats, int32_t n_bones,
    const uint32_t* blend_tracks32, const float* blend_weights,
    int32_t n_blends, float alpha, uint32_t vis_flags,
    uint32_t cull_mode, uint32_t shadow_pass);

// Port pointer representation adapter; shared by CPC and gameplay consumers.
// helper: relocate CPC relative offset or 64-bit tagged ptr32
void* CL_Cpc_RelocPtr(const uint8_t* cpc_base, uint32_t val32) {
  if (val32 == 0U) return nullptr;
  if ((val32 & 0x80000000U) != 0U) {
    return cl_ptr32_decode<void>(val32);
  }
  if (!cpc_base) {
#if INTPTR_MAX == INT32_MAX
    return reinterpret_cast<void*>(static_cast<uintptr_t>(val32));
#else
    return nullptr;
#endif
  }
#if INTPTR_MAX == INT32_MAX
  // On 32-bit native/Wine, relocated pointers in cpc_buf are already valid absolute addresses.
  if (val32 >= 0x00100000U) {
    return reinterpret_cast<void*>(static_cast<uintptr_t>(val32));
  }
#endif
  return const_cast<uint8_t*>(cpc_base + val32);
}

namespace {

// helper: unaligned uint32 read
inline uint32_t rd_u32(const void* p, size_t off) {
  uint32_t v = 0U;
  memcpy(&v, static_cast<const uint8_t*>(p) + off, 4U);
  return v;
}
// helper: unaligned int32 read
inline int32_t rd_i32(const void* p, size_t off) {
  int32_t v = 0;
  memcpy(&v, static_cast<const uint8_t*>(p) + off, 4U);
  return v;
}
// helper: unaligned uint16 read
inline uint16_t rd_u16(const void* p, size_t off) {
  uint16_t v = 0U;
  memcpy(&v, static_cast<const uint8_t*>(p) + off, 2U);
  return v;
}
// helper: unaligned float read
inline float rd_f32(const void* p, size_t off) {
  float v = 0.0f;
  memcpy(&v, static_cast<const uint8_t*>(p) + off, 4U);
  return v;
}
// helper: unaligned uint32 write
inline void wr_u32(void* p, size_t off, uint32_t v) {
  memcpy(static_cast<uint8_t*>(p) + off, &v, 4U);
}
// helper: unaligned int32 write
inline void wr_i32(void* p, size_t off, int32_t v) {
  memcpy(static_cast<uint8_t*>(p) + off, &v, 4U);
}
// helper: unaligned uint16 write
inline void wr_u16(void* p, size_t off, uint16_t v) {
  memcpy(static_cast<uint8_t*>(p) + off, &v, 2U);
}
// helper: unaligned float write
inline void wr_f32(void* p, size_t off, float v) {
  memcpy(static_cast<uint8_t*>(p) + off, &v, 4U);
}

// helper: D3D8 device global accessor
inline void* get_d3d_dev() {
  return reinterpret_cast<void*>(CL_GLOBAL_VAR(uintptr_t, g_D3DDeviceGlobal, 0x00b4dbd0));
}

// helper: D3D8 SetTransform wrapper
inline void d3d_dev_set_transform(uint32_t state, const float* m) {
  void* dev = get_d3d_dev();
  if (!dev) return;
  void** vt = *reinterpret_cast<void***>(dev);
  typedef int32_t (CL_STDCALL *PFN)(void*, uint32_t, const float*);
  reinterpret_cast<PFN>(vt[0x94 / 4])(dev, state, m);
}

// helper: D3D8 SetLight wrapper
inline void d3d_dev_set_light(uint32_t idx, const void* d3d_light) {
  void* dev = get_d3d_dev();
  if (!dev) return;
  void** vt = *reinterpret_cast<void***>(dev);
  typedef int32_t (CL_STDCALL *PFN)(void*, uint32_t, const void*);
  reinterpret_cast<PFN>(vt[0xb0 / 4])(dev, idx, d3d_light);
}

// helper: D3D8 LightEnable wrapper
inline void d3d_dev_light_enable(uint32_t idx, uint32_t enable) {
  void* dev = get_d3d_dev();
  if (!dev) return;
  void** vt = *reinterpret_cast<void***>(dev);
  typedef int32_t (CL_STDCALL *PFN)(void*, uint32_t, uint32_t);
  reinterpret_cast<PFN>(vt[0xb8 / 4])(dev, idx, enable);
}

// helper: decode ptr32 field
inline void* dec_ptr_field(const void* p, size_t off) {
  return cl_ptr32_decode<void>(rd_u32(p, off));
}

} // namespace

// ============================================================================
// Math / Matrix / Vector helpers (0x0050d290, 0x0050d662, 0x005437a0..0x00544570)
// ============================================================================

// 0x0050d290 FUN_0050d290 (CL_Vec3_TransformCoord / D3DXVec4Transform)
// @verified: emu_ab
// @vita: yes
extern "C" float* CL_STDCALL CL_Vec3_TransformCoord(float* out, const float* v, const float* m) {
  extern int32_t CL_CDECL CL_D3DX_CpuOptimizations(int32_t enable);
  CL_D3DX_CpuOptimizations(1);
  float mv[4], mm[16];
  memcpy(mv, v, sizeof(mv));
  memcpy(mm, m, sizeof(mm));
  const float x = mv[0], y = mv[1], z = mv[2], w = mv[3];
  float tmp[4];
  tmp[0] = x * mm[0] + y * mm[4] + z * mm[8]  + w * mm[12];
  tmp[1] = x * mm[1] + y * mm[5] + z * mm[9]  + w * mm[13];
  tmp[2] = x * mm[2] + y * mm[6] + z * mm[10] + w * mm[14];
  tmp[3] = x * mm[3] + y * mm[7] + z * mm[11] + w * mm[15];
  memcpy(out, tmp, sizeof(tmp));
  return out;
}

// 0x005437a0 FUN_005437a0 (CL_Light_SumColorRGB)
// @verified: emu_ab
// @vita: yes
extern "C" float CL_CDECL CL_Light_SumColorRGB(const float* light_ptr) {
  return light_ptr[8] + light_ptr[9] + light_ptr[10];
}

// 0x00543ba0 FUN_00543ba0 (CL_Mat4_Copy)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Mat4_Copy(void* dst, const void* src) {
  memcpy(dst, src, 64U);
}

// 0x00543bd0 FUN_00543bd0 (CL_Mat4_MulRev)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Mat4_MulRev(float* out, const float* a, const float* b) {
  CL_Mat4_Mul(out, b, a);
}

// 0x00543e20 FUN_00543e20 (CL_Vec3_Sub)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Vec3_Sub(float* out, const float* a, const float* b) {
  const float ax = a[0], ay = a[1], az = a[2];
  const float bx = b[0], by = b[1], bz = b[2];
  out[0] = ax - bx;
  out[1] = ay - by;
  out[2] = az - bz;
}

// 0x00543e70 FUN_00543e70 (CL_Vec3_TransformPoint4x3)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Vec3_TransformPoint4x3(float* out, const float* m, const float* v) {
  float mm[16], mv[3];
  memcpy(mm, m, sizeof(mm));
  memcpy(mv, v, sizeof(mv));
  float tmp[3];
  tmp[0] = mm[0] * mv[0] + mm[4] * mv[1] + mm[8] * mv[2] + mm[12];
  tmp[1] = mm[1] * mv[0] + mm[5] * mv[1] + mm[9] * mv[2] + mm[13];
  tmp[2] = mm[2] * mv[0] + mm[6] * mv[1] + mm[10] * mv[2] + mm[14];
  CL_Vec3_Copy(reinterpret_cast<uint32_t*>(out), reinterpret_cast<const uint32_t*>(tmp));
}

// 0x00543f50 FUN_00543f50 (CL_Vec3_DotRaw)
// @verified: emu_ab
// @vita: yes
extern "C" float CL_CDECL CL_Vec3_DotRaw(const float* a, const float* b) {
  return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

// 0x00543f70 FUN_00543f70 (CL_Vec3_NormalizeThunk)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Vec3_NormalizeThunk(float* out, const float* in) {
  CL_Vec3_Normalize(out, in);
}

// 0x00543fb0 FUN_00543fb0 (CL_Vec3_ScaleRaw)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Vec3_ScaleRaw(float* out, const float* v, float scale) {
  const float x = v[0], y = v[1], z = v[2];
  out[0] = x * scale;
  out[1] = y * scale;
  out[2] = z * scale;
}

// 0x00544000 FUN_00544000 (CL_Vec3_Clamp)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Vec3_Clamp(float* out, const float* v, float lo, float hi) {
  float tmp[3];
  for (int i = 0; i < 3; ++i) {
    float c = v[i];
    if (c < lo) c = lo;
    else if (c > hi) c = hi;
    tmp[i] = c;
  }
  CL_Vec3_Copy(reinterpret_cast<uint32_t*>(out), reinterpret_cast<const uint32_t*>(tmp));
}

// 0x005440c0 FUN_005440c0 (CL_Vec4_Copy)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Vec4_Copy(void* dst, const void* src) {
  memcpy(dst, src, 16U);
}

// 0x005440e0 FUN_005440e0 (CL_Vec4_Add)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Vec4_Add(float* out, const float* a, const float* b) {
  const float x = a[0] + b[0];
  const float y = a[1] + b[1];
  const float z = a[2] + b[2];
  const float w = a[3] + b[3];
  out[0] = x; out[1] = y; out[2] = z; out[3] = w;
}

// 0x00544140 FUN_00544140 (CL_Vec4_Sub)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Vec4_Sub(float* out, const float* a, const float* b) {
  const float x = a[0] - b[0];
  const float y = a[1] - b[1];
  const float z = a[2] - b[2];
  const float w = a[3] - b[3];
  out[0] = x; out[1] = y; out[2] = z; out[3] = w;
}

// 0x005441a0 FUN_005441a0 (CL_Vec3_TransformCoordMatFirst)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Vec3_TransformCoordMatFirst(float* out, const float* m, const float* v) {
  CL_Vec3_TransformCoord(out, v, m);
}

// 0x005441c0 FUN_005441c0 (CL_Vec3_TransformVec4W)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Vec3_TransformVec4W(float* out, const float* m, const float* v4) {
  const float w = m[3] * v4[0] + m[7] * v4[1] + m[11] * v4[2] + m[15] * v4[3];
  const float inv_w = (fabsf(w) > 1e-12f) ? (1.0f / w) : 1.0f;
  float tmp[4];
  tmp[0] = (m[0] * v4[0] + m[4] * v4[1] + m[8]  * v4[2] + m[12] * v4[3]) * inv_w;
  tmp[1] = (m[1] * v4[0] + m[5] * v4[1] + m[9]  * v4[2] + m[13] * v4[3]) * inv_w;
  tmp[2] = (m[2] * v4[0] + m[6] * v4[1] + m[10] * v4[2] + m[14] * v4[3]) * inv_w;
  tmp[3] = w;
  CL_Vec4_Copy(out, tmp);
}

// 0x00544350 FUN_00544350 (CL_Vec4_Mul)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Vec4_Mul(float* out, const float* a, const float* b) {
  out[0] = a[0] * b[0];
  out[1] = a[1] * b[1];
  out[2] = a[2] * b[2];
  out[3] = a[3] * b[3];
}

// 0x00544380 FUN_00544380 (CL_Vec4_Scale)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Vec4_Scale(float* out, const float* v, float scale) {
  const float x = v[0], y = v[1], z = v[2], w = v[3];
  out[0] = x * scale;
  out[1] = y * scale;
  out[2] = z * scale;
  out[3] = w * scale;
}

// 0x005443e0 FUN_005443e0 (CL_Vec4_Clamp)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Vec4_Clamp(float* out, const float* v, float lo, float hi) {
  float tmp[4];
  for (int i = 0; i < 4; ++i) {
    float c = v[i];
    if (c < lo) c = lo;
    else if (c > hi) c = hi;
    tmp[i] = c;
  }
  CL_Vec4_Copy(out, tmp);
}

// 0x00548540 FUN_00548540 (CL_SceneNode_SetLocalRot)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_SceneNode_SetLocalRot(float* dst_mat, const float* euler_xyz) {
  float local_80[16];
  float local_40[16];
  CL_Mat4_MulRotZ(local_80, CL_GLOBAL_PTR(float, g_IdentityMat4, 0x00607ea4), euler_xyz[2]);
  CL_Mat4_MulRotX(local_40, local_80, euler_xyz[0]);
  CL_Mat4_MulRotY(dst_mat, local_40, euler_xyz[1]);
}

// 0x004fb2a0 FUN_004fb2a0 (CL_Mat4_ApplyEulerYXZ)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Mat4_ApplyEulerYXZ(float* out, const float* in, const float* euler_xyz) {
  CL_Mat4_MulRotX(out, in, euler_xyz[0]);
  CL_Mat4_MulRotY(out, out, euler_xyz[1]);
  CL_Mat4_MulRotZ(out, out, euler_xyz[2]);
}

// 0x004fcd40 FUN_004fcd40 (CL_TempMat_Identity)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_TempMat_Identity(void) {
  CL_Mat4_Identity(CL_GLOBAL_PTR(float, g_TempMatrix, 0x00ad02dc));
}

// 0x004fcd50 FUN_004fcd50 (CL_TempMat_Load)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_TempMat_Load(const void* src) {
  CL_Mat4_Copy(CL_GLOBAL_PTR(float, g_TempMatrix, 0x00ad02dc), src);
}

// 0x004fcd90 FUN_004fcd90 (CL_TempMat_Store)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_TempMat_Store(void* dst) {
  CL_Mat4_Copy(dst, CL_GLOBAL_PTR(float, g_TempMatrix, 0x00ad02dc));
}

// 0x004fce00 FUN_004fce00 (CL_TempMat_AddTranslation)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_TempMat_AddTranslation(const float* pos3) {
  float* t = CL_GLOBAL_PTR(float, g_TempMatrix, 0x00ad02dc);
  t[12] += pos3[0];
  t[13] += pos3[1];
  t[14] += pos3[2];
}

// 0x004fced0 FUN_004fced0 (CL_TempMat_MulRotX)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_TempMat_MulRotX(float angle) {
  float local_80[16];
  float local_40[16];
  CL_Mat4_Identity(local_80);
  CL_Mat4_MulRotX(local_40, local_80, angle);
  float* t = CL_GLOBAL_PTR(float, g_TempMatrix, 0x00ad02dc);
  CL_Mat4_MulRev(t, local_40, t);
}

// 0x004fcf20 FUN_004fcf20 (CL_TempMat_MulRotY)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_TempMat_MulRotY(float angle) {
  float local_80[16];
  float local_40[16];
  CL_Mat4_Identity(local_80);
  CL_Mat4_MulRotY(local_40, local_80, angle);
  float* t = CL_GLOBAL_PTR(float, g_TempMatrix, 0x00ad02dc);
  CL_Mat4_MulRev(t, local_40, t);
}

// 0x004fcf70 FUN_004fcf70 (CL_TempMat_MulRotZ)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_TempMat_MulRotZ(float angle) {
  float local_80[16];
  float local_40[16];
  CL_Mat4_Identity(local_80);
  CL_Mat4_MulRotZ(local_40, local_80, angle);
  float* t = CL_GLOBAL_PTR(float, g_TempMatrix, 0x00ad02dc);
  CL_Mat4_MulRev(t, local_40, t);
}

// 0x004fd230 FUN_004fd230 (CL_Color_UnpackSignedBytesToVec4)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Color_UnpackSignedBytesToVec4(float* out4, uint32_t packed) {
  out4[0] = static_cast<float>(static_cast<int8_t>(packed & 0xffU));
  out4[1] = static_cast<float>(static_cast<int8_t>((packed >> 8U) & 0xffU));
  out4[2] = static_cast<float>(static_cast<int8_t>((packed >> 16U) & 0xffU));
  out4[3] = static_cast<float>(static_cast<int8_t>((packed >> 24U) & 0xffU));
}

// 0x004fd280 FUN_004fd280 (CL_TempMat_MulEulerYXZ)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_TempMat_MulEulerYXZ(const float* euler_xyz) {
  float local_40[16];
  CL_Mat4_Identity(local_40);
  CL_Mat4_MulRotX(local_40, local_40, euler_xyz[0]);
  CL_Mat4_MulRotY(local_40, local_40, euler_xyz[1]);
  CL_Mat4_MulRotZ(CL_GLOBAL_PTR(float, g_TempMatrix, 0x00ad02dc), local_40, euler_xyz[2]);
}

// 0x004fd2e0 FUN_004fd2e0 (CL_TempMat_SetEulerZXY)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_TempMat_SetEulerZXY(const float* euler_xyz) {
  float cur[16], rot[16];
  CL_Mat4_RotZ(cur, euler_xyz[2]);
  CL_Mat4_RotX(rot, euler_xyz[0]);
  CL_Mat4_Mul(cur, cur, rot);
  CL_Mat4_RotY(rot, euler_xyz[1]);
  CL_Mat4_Mul(CL_GLOBAL_PTR(float, g_TempMatrix, 0x00ad02dc), cur, rot);
}

// 0x004fcfc0 FUN_004fcfc0 (CL_TempMat_Scale)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_TempMat_Scale(const float* scale3) {
  float s[16];
  CL_Mat4_Identity(s);
  s[0]  = scale3[0];
  s[5]  = scale3[1];
  s[10] = scale3[2];
  float* t = CL_GLOBAL_PTR(float, g_TempMatrix, 0x00ad02dc);
  CL_Mat4_MulRev(t, s, t);
}

// 0x004fce40 FUN_004fce40 (CL_TempMat_LeftMul)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_TempMat_LeftMul(const void* mat) {
  float* t = CL_GLOBAL_PTR(float, g_TempMatrix, 0x00ad02dc);
  CL_Mat4_MulRev(t, reinterpret_cast<const float*>(mat), t);
}

// 0x004fce60 FUN_004fce60 (CL_TempMat_MulToTemp1)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_TempMat_MulToTemp1(const void* mat) {
  CL_Mat4_MulRev(
      CL_GLOBAL_PTR(float, g_TempMatrix1, 0x00ad031c),
      reinterpret_cast<const float*>(mat),
      CL_GLOBAL_PTR(float, g_TempMatrix, 0x00ad02dc));
}

// 0x004fcdb0 FUN_004fcdb0 (CL_TempMat1_Store)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_TempMat1_Store(void* dst) {
  CL_Mat4_Copy(dst, CL_GLOBAL_PTR(float, g_TempMatrix1, 0x00ad031c));
}

// 0x004fcdd0 FUN_004fcdd0 (CL_TempMat1_StoreRot3x3)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_TempMat1_StoreRot3x3(void* dst) {
  float* d = static_cast<float*>(dst);
  CL_Mat4_Copy(d, CL_GLOBAL_PTR(float, g_TempMatrix1, 0x00ad031c));
  d[12] = 0.0f;
  d[13] = 0.0f;
  d[14] = 0.0f;
  d[15] = 1.0f;
}

// 0x004fce80 FUN_004fce80 (CL_TempMat_MulRot3x3ToTemp1)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_TempMat_MulRot3x3ToTemp1(const void* mat) {
  float tmp[16];
  CL_Mat4_Copy(tmp, mat);
  tmp[12] = 0.0f;
  tmp[13] = 0.0f;
  tmp[14] = 0.0f;
  tmp[15] = 1.0f;
  CL_Mat4_MulRev(
      CL_GLOBAL_PTR(float, g_TempMatrix1, 0x00ad031c),
      tmp,
      CL_GLOBAL_PTR(float, g_TempMatrix, 0x00ad02dc));
}

// 0x004fb8a0 FUN_004fb8a0 (CL_BoneNode_ComputeRenderMatFast)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_BoneNode_ComputeRenderMatFast(
    void* bn_p10, const void* parent_p10, const void* light_rig) {
  uint8_t* bn = static_cast<uint8_t*>(bn_p10);
  const uintptr_t pval = reinterpret_cast<uintptr_t>(parent_p10);
  static const float kOrigin0001[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
  static const float kFlipX[4] = { -1.0f, 1.0f, 1.0f, 1.0f };
  static const float kFlipY[4] = { 1.0f, -1.0f, 1.0f, 1.0f };

  if (pval == 0U || pval == 1U) {
    CL_TempMat_Identity();
    if (pval == 1U) {
      float* tmp = CL_GLOBAL_PTR(float, g_ActorFlipVec, 0x00ad01cc);
      CL_Vec4_Mul(tmp, reinterpret_cast<const float*>(bn), kFlipY);
      CL_TempMat_SetEulerZXY(tmp);
      CL_TempMat_Scale(kFlipX);
    } else {
      CL_TempMat_SetEulerZXY(reinterpret_cast<const float*>(bn));
    }
    CL_TempMat_AddTranslation(reinterpret_cast<const float*>(bn + 0x10U));
    const uint8_t* rig = static_cast<const uint8_t*>(light_rig);
    CL_TempMat_MulRot3x3ToTemp1(rig + 0x14U);
    CL_TempMat1_StoreRot3x3(bn + 0x130U);
    if ((bn[0x1c4] & 0x40U) != 0U) {
      float saved[16];
      float tmp_mat[16] = {};
      CL_TempMat_Store(saved);
      CL_NoOpLog();
      CL_TempMat_Load(saved);
      CL_TempMat_MulRot3x3ToTemp1(tmp_mat);
      CL_TempMat1_StoreRot3x3(bn + 0x170U);
    }
    if ((bn[0x1c4] & 0x08U) != 0U) {
      wr_f32(bn, 0x20U, 1.0f);
      wr_f32(bn, 0x24U, 1.0f);
      wr_f32(bn, 0x28U, 1.0f);
      wr_f32(bn, 0x2cU, 1.0f);
      CL_TempMat_Scale(reinterpret_cast<const float*>(bn + 0x20U));
    }
    CL_TempMat_Store(bn + 0xb0U);
    const uint8_t* cam = cl_ptr32_decode<const uint8_t>(
        CL_GLOBAL_VAR(uint32_t, g_ActiveCameraPtr, 0x00ad6408));
    CL_TempMat_LeftMul(cam + 0xf0U);
    CL_TempMat_Store(bn + 0x30U);
    const uint32_t clip = CL_TempMat_TransformVec4WFix16(
        reinterpret_cast<float*>(bn + 0x1b0U), kOrigin0001);
    bn[0x1cc] = static_cast<uint8_t>(clip & 0xffU);
    return;
  }

  const uint8_t* par = static_cast<const uint8_t*>(parent_p10);
  CL_TempMat_Identity();
  CL_TempMat_MulEulerYXZ(reinterpret_cast<const float*>(bn));
  CL_TempMat_AddTranslation(reinterpret_cast<const float*>(bn + 0x10U));
  CL_TempMat_MulRot3x3ToTemp1(par + 0x130U);
  CL_TempMat1_StoreRot3x3(bn + 0x130U);
  if ((bn[0x1c4] & 0x40U) != 0U) {
    CL_TempMat_MulRot3x3ToTemp1(par + 0x170U);
    CL_TempMat1_StoreRot3x3(bn + 0x170U);
  }
  if ((bn[0x1c4] & 0x08U) != 0U) {
    wr_f32(bn, 0x20U, 1.0f);
    wr_f32(bn, 0x24U, 1.0f);
    wr_f32(bn, 0x28U, 1.0f);
    wr_f32(bn, 0x2cU, 1.0f);
    CL_TempMat_Scale(reinterpret_cast<const float*>(bn + 0x20U));
  }
  CL_TempMat_Store(bn + 0xb0U);
  CL_TempMat_MulToTemp1(par + 0xb0U);
  CL_TempMat1_Store(bn + 0xb0U);
  CL_TempMat_LeftMul(par + 0x30U);
  CL_TempMat_Store(bn + 0x30U);
  wr_u32(bn, 0x1c0U, rd_u32(par, 0x1c0U));
  CL_Vec4_Copy(reinterpret_cast<float*>(bn + 0x1b0U),
               reinterpret_cast<const float*>(par + 0x1b0U));
  bn[0x1cc] = par[0x1cc];
  bn[0x1cd] = par[0x1cd];
}

// 0x004fbbb0 FUN_004fbbb0 (CL_BoneNode_ComputeRenderMatFull)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_BoneNode_ComputeRenderMatFull(
    void* bn_p10, const void* parent_p10, const void* light_rig) {
  uint8_t* bn = static_cast<uint8_t*>(bn_p10);
  const uintptr_t pval = reinterpret_cast<uintptr_t>(parent_p10);
  static const float kOrigin0001[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
  static const float kFlipX[4] = { -1.0f, 1.0f, 1.0f, 1.0f };
  static const float kFlipY[4] = { 1.0f, -1.0f, 1.0f, 1.0f };

  if (pval == 0U || pval == 1U) {
    CL_TempMat_Identity();
    if (pval == 1U) {
      float* tmp = CL_GLOBAL_PTR(float, g_ActorFlipVec, 0x00ad01cc);
      CL_Vec4_Mul(tmp, reinterpret_cast<const float*>(bn), kFlipY);
      CL_TempMat_SetEulerZXY(tmp);
      CL_TempMat_Scale(kFlipX);
    } else {
      CL_TempMat_SetEulerZXY(reinterpret_cast<const float*>(bn));
    }
    CL_TempMat_AddTranslation(reinterpret_cast<const float*>(bn + 0x10U));
    const uint8_t* rig = static_cast<const uint8_t*>(light_rig);
    CL_TempMat_MulRot3x3ToTemp1(rig + 0x14U);
    CL_TempMat1_StoreRot3x3(bn + 0x130U);
    if ((bn[0x1c4] & 0x40U) != 0U) {
      float saved[16];
      float tmp_mat[16] = {};
      CL_TempMat_Store(saved);
      CL_NoOpLog();
      CL_TempMat_Load(saved);
      CL_TempMat_MulRot3x3ToTemp1(tmp_mat);
      CL_TempMat1_StoreRot3x3(bn + 0x170U);
    }
    if ((bn[0x1c4] & 0x08U) != 0U) {
      wr_f32(bn, 0x20U, 1.0f);
      wr_f32(bn, 0x24U, 1.0f);
      wr_f32(bn, 0x28U, 1.0f);
      wr_f32(bn, 0x2cU, 1.0f);
      CL_TempMat_Scale(reinterpret_cast<const float*>(bn + 0x20U));
    }
    CL_TempMat_Store(bn + 0xb0U);
    const uint8_t* cam = cl_ptr32_decode<const uint8_t>(
        CL_GLOBAL_VAR(uint32_t, g_ActiveCameraPtr, 0x00ad6408));
    CL_TempMat_MulToTemp1(cam + 0x130U);
    CL_TempMat1_Store(bn + 0x70U);
    CL_TempMat_LeftMul(cam + 0xf0U);
    CL_TempMat_Store(bn + 0x30U);
    const uint32_t clip = CL_TempMat_TransformVec4WFix16(
        reinterpret_cast<float*>(bn + 0x1b0U), kOrigin0001);
    bn[0x1cc] = static_cast<uint8_t>(clip & 0xffU);
    return;
  }

  const uint8_t* par = static_cast<const uint8_t*>(parent_p10);
  CL_TempMat_Identity();
  CL_TempMat_MulEulerYXZ(reinterpret_cast<const float*>(bn));
  CL_TempMat_AddTranslation(reinterpret_cast<const float*>(bn + 0x10U));
  CL_TempMat_MulRot3x3ToTemp1(par + 0x130U);
  CL_TempMat1_StoreRot3x3(bn + 0x130U);
  if ((bn[0x1c4] & 0x40U) != 0U) {
    CL_TempMat_MulRot3x3ToTemp1(par + 0x170U);
    CL_TempMat1_StoreRot3x3(bn + 0x170U);
  }
  if ((bn[0x1c4] & 0x08U) != 0U) {
    wr_f32(bn, 0x20U, 1.0f);
    wr_f32(bn, 0x24U, 1.0f);
    wr_f32(bn, 0x28U, 1.0f);
    wr_f32(bn, 0x2cU, 1.0f);
    CL_TempMat_Scale(reinterpret_cast<const float*>(bn + 0x20U));
  }
  CL_TempMat_MulToTemp1(par + 0xb0U);
  CL_TempMat1_Store(bn + 0xb0U);
  CL_TempMat_MulToTemp1(par + 0x70U);
  CL_TempMat1_Store(bn + 0x70U);
  CL_TempMat_LeftMul(par + 0x30U);
  CL_TempMat_Store(bn + 0x30U);
  wr_u32(bn, 0x1c0U, rd_u32(par, 0x1c0U));
  CL_Vec4_Copy(reinterpret_cast<float*>(bn + 0x1b0U),
               reinterpret_cast<const float*>(par + 0x1b0U));
  bn[0x1cc] = par[0x1cc];
  bn[0x1cd] = par[0x1cd];
}

// 0x004fc120 FUN_004fc120 (CL_BoneTree_UpdateRenderFast)
// @verified: emu_ab
// @vita: yes
static void CL_BoneTree_UpdateRenderFast_Impl(
    void* root_bone_node, const void* parent_p10, const void* light_rig, int depth) {
  if (depth >= 64) return;
  uint8_t* bn = static_cast<uint8_t*>(root_bone_node);
  const void* par = parent_p10;
  while (bn != nullptr) { // 0x4fc153: test %esi,%esi; je 0x4fc15b
    uint8_t* bn_p10 = bn + 0x10U;
    CL_BoneNode_ComputeRenderMatFast(bn_p10, par, light_rig);
    void* sibling = dec_ptr_field(bn, 8U);
    if (sibling != nullptr) { // 0x4fc141: test %eax,%eax; je 0x4fc150
      CL_BoneTree_UpdateRenderFast_Impl(sibling, par, light_rig, depth + 1);
    }
    bn = static_cast<uint8_t*>(dec_ptr_field(bn, 4U));
    par = bn_p10;
  }
}

extern "C" void CL_CDECL CL_BoneTree_UpdateRenderFast(
    void* root_bone_node, const void* parent_p10, const void* light_rig) {
  CL_BoneTree_UpdateRenderFast_Impl(root_bone_node, parent_p10, light_rig, 0);
}

// 0x004fc160 FUN_004fc160 (CL_BoneTree_UpdateRenderFull)
// @verified: emu_ab
// @vita: yes
static void CL_BoneTree_UpdateRenderFull_Impl(
    void* root_bone_node, const void* parent_p10, const void* light_rig, int depth) {
  if (depth >= 64) return;
  uint8_t* bn = static_cast<uint8_t*>(root_bone_node);
  const void* par = parent_p10;
  while (bn != nullptr) { // 0x4fc193: test %esi,%esi; je 0x4fc19b
    uint8_t* bn_p10 = bn + 0x10U;
    CL_BoneNode_ComputeRenderMatFull(bn_p10, par, light_rig);
    void* sibling = dec_ptr_field(bn, 8U);
    if (sibling != nullptr) { // 0x4fc181: test %eax,%eax; je 0x4fc190
      CL_BoneTree_UpdateRenderFull_Impl(sibling, par, light_rig, depth + 1);
    }
    bn = static_cast<uint8_t*>(dec_ptr_field(bn, 4U));
    par = bn_p10;
  }
}

extern "C" void CL_CDECL CL_BoneTree_UpdateRenderFull(
    void* root_bone_node, const void* parent_p10, const void* light_rig) {
  CL_BoneTree_UpdateRenderFull_Impl(root_bone_node, parent_p10, light_rig, 0);
}

// 0x004fc1e0 FUN_004fc1e0 (CL_BoneTree_UpdateRenderSimple)
// @verified: emu_ab
// @vita: yes
static void CL_BoneTree_UpdateRenderSimple_Impl(
    void* root_bone_node, const void* parent_p10, const void* light_rig, uint32_t mode_byte, int depth) {
  if (!root_bone_node || depth >= 64) return;
  uint8_t* bn = static_cast<uint8_t*>(root_bone_node);
  const uint32_t buf_idx = CL_GLOBAL_VAR(uint32_t, g_GpuActiveBufIdx, 0x00ad9d30);
  uint8_t* bn_p10 = bn + 0x10U;
  uint8_t* slot = bn + 0x1e0U + static_cast<size_t>(buf_idx) * 0x280U;
  CL_BoneNode_ComputeRenderMatFull(bn_p10, parent_p10, light_rig);
  const uint8_t* cam = cl_ptr32_decode<const uint8_t>(
      CL_GLOBAL_VAR(uint32_t, g_ActiveCameraPtr, 0x00ad6408));
  float vp_tmp[16];
  CL_Mat4_MulRevProxy(
      vp_tmp,
      reinterpret_cast<const float*>(cam + 0x170U),
      reinterpret_cast<const float*>(cam + 0x1b0U));
  CL_Mat4_MulRevProxy(
      reinterpret_cast<float*>(slot + 0x150U),
      vp_tmp,
      reinterpret_cast<const float*>(bn + 0xc0U));
  wr_u32(slot, 0x3cU, rd_u32(cam, 0x0cU));
  bn[0x1de] = static_cast<uint8_t>(mode_byte);
  void* sibling = dec_ptr_field(bn, 8U);
  if (sibling != nullptr) { // 0x4fc25a: test %eax,%eax; je 0x4fc278
    CL_BoneTree_UpdateRenderSimple_Impl(sibling, parent_p10, light_rig, mode_byte, depth + 1);
  }
  void* child = dec_ptr_field(bn, 4U);
  if (child != nullptr) { // 0x4fc27b: test %esi,%esi; je 0x4fc28b
    CL_BoneTree_UpdateRenderSimple_Impl(child, bn_p10, light_rig, mode_byte, depth + 1);
  }
}

extern "C" void CL_CDECL CL_BoneTree_UpdateRenderSimple(
    void* root_bone_node, const void* parent_p10, const void* light_rig, uint32_t mode_byte) {
  CL_BoneTree_UpdateRenderSimple_Impl(root_bone_node, parent_p10, light_rig, mode_byte, 0);
}

// 0x004ec9d0 FUN_004ec9d0 (CL_Actor_FrustumTest)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Actor_FrustumTest(const void* actor_obj) {
  const uint8_t* act = static_cast<const uint8_t*>(actor_obj);
  const uint8_t* desc = cl_ptr32_decode<const uint8_t>(rd_u32(act, 0x1dc8U));
  const uint32_t cnt = desc[0x4bU];
  const uint8_t* box_p = cl_ptr32_decode<const uint8_t>(rd_u32(desc, 0x4cU));
  const uint8_t* cam = cl_ptr32_decode<const uint8_t>(
      CL_GLOBAL_VAR(uint32_t, g_ActiveCameraPtr, 0x00ad6408));
  float vp_mat[16];
  CL_TempMat_Load(cam + 0x1b0U);
  CL_TempMat_LeftMul(CL_GLOBAL_PTR(uint32_t, g_MenuSlotData, 0x00ad2a38));
  CL_TempMat_Store(vp_mat);

  uint32_t all_out = 0x3fU;
  uint32_t any_out = 0U;
  for (uint32_t i = 0U; i < cnt; ++i) {
    const uint32_t bone_idx = box_p[3];
    const uint8_t* bone = cl_ptr32_decode<const uint8_t>(
        rd_u32(act, 0x2e4U + bone_idx * 4U));
    CL_TempMat_Load(bone + 0xc0U);
    float pt[4];
    CL_Color_UnpackSignedBytesToVec4(pt, rd_u32(box_p, 0U));
    CL_TempMat_TransformVec3Mat(pt, pt);
    CL_TempMat_Load(vp_mat);
    CL_TempMat_TransformVec3Mat(pt, pt);
    uint32_t mask = 0U;
    if (pt[0] > pt[3]) mask |= 1U;
    if (pt[0] < -pt[3]) mask |= 2U;
    if (pt[1] > pt[3]) mask |= 4U;
    if (pt[1] < -pt[3]) mask |= 8U;
    if (pt[2] > pt[3]) mask |= 0x10U;
    if (pt[2] < -pt[3]) mask |= 0x20U;
    all_out &= mask;
    any_out |= mask;
    box_p += 4U;
  }
  if (all_out != 0U) return 2U;
  return (any_out != 0U) ? 1U : 0U;
}

// 0x004e32c0 FUN_004e32c0 (CL_Vec3_DistXZLt)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Vec3_DistXZLt(
    const float* p1, float radius, const float* p2) {
  float a[4];
  float b[4];
  CL_Vec4_Copy(a, p1);
  CL_Vec4_Copy(b, p2);
  a[1] = 0.0f;
  b[1] = 0.0f;
  CL_Vec4_Sub(a, a, b);
  return (CL_Vec3_Length(a) < radius) ? 1U : 0U;
}

// 0x004e3220 FUN_004e3220 (CL_Actor_InPointZone)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Actor_InPointZone(const void* actor_obj) {
  const uint8_t* act = static_cast<const uint8_t*>(actor_obj);
  float pos[4];
  CL_Vec4_Copy(pos, reinterpret_cast<const float*>(act + 0x750U));
  const uint8_t* cfg = cl_ptr32_decode<const uint8_t>(rd_u32(act, 0x1e28U));
  pos[1] += rd_f32(cfg, 4U);
  pos[3] = 1.0f;
  int32_t idx = CL_GLOBAL_VAR(int32_t, g_Unk00a5d3e8, 0x00a5d3e8);
  const uint32_t act_h = cl_ptr32_encode(act);
  const uint32_t* owners = CL_GLOBAL_PTR(uint32_t, g_Unk00a5d3ec, 0x00a5d3ec);
  const uint8_t* zones = CL_GLOBAL_PTR(uint8_t, g_Unk00a5d46c, 0x00a5d46c);
  while (static_cast<uint16_t>(idx) != 0U) {
    --idx;
    const int32_t si = static_cast<int16_t>(idx);
    if (owners[si] != act_h) {
      const uint8_t* z = zones + static_cast<size_t>(si) * 0x14U;
      if (CL_Vec3_DistXZLt(reinterpret_cast<const float*>(z), rd_f32(z, 0x10U), pos) != 0U) {
        return 1U;
      }
    }
  }
  return 0U;
}

// 0x004e2f60 FUN_004e2f60 (CL_Actor_UpdateZoneLightRig)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Actor_UpdateZoneLightRig(void* actor_obj) {
  static const uint8_t kSkipSlots5d6370[0x21] = {
    18, 19, 20, 21, 23, 24, 25, 28, 29, 30, 7, 8, 58, 33, 34, 35,
    36, 37, 39, 5, 6, 7, 8, 9, 10, 11, 16, 17, 18, 20, 21, 22, 23
  };
  uint8_t* act = static_cast<uint8_t*>(actor_obj);
  const uint16_t cid = rd_u16(act, 0x1ceU);
  for (int32_t i = 0; i < 0x21; ++i) {
    if (cid == static_cast<uint16_t>(kSkipSlots5d6370[i])) return;
  }
  const uint32_t zone_hit = CL_Actor_InPointZone(act);
  const uint32_t sub = (rd_u16(act, 0x1e24U) >> 12U) & 3U;
  const uint32_t idx = (zone_hit + sub) & 0xffffU;
  const uint8_t* slot_base = reinterpret_cast<const uint8_t*>(
      CL_GLOBAL_PTR(uint32_t, g_MenuSlotData, 0x00ad2a38)) +
      (0x00ad5470U - 0x00ad2a38U) + static_cast<size_t>(idx) * 16U;
  const float target0 = rd_f32(slot_base, 0U);
  const float target1 = rd_f32(slot_base, 4U);
  const float step0 = rd_f32(slot_base, 8U);
  const float step1 = rd_f32(slot_base, 12U);
  const uint16_t flags = rd_u16(act, 0x1ae6U);
  const uint8_t* src_rig = cl_ptr32_decode<const uint8_t>(rd_u32(act, 0x1dc4U));
  if ((flags & 1U) != 0U) {
    wr_u16(act, 0x1ae6U, static_cast<uint16_t>(flags ^ 1U));
    wr_f32(act, 0x1aecU, target0);
    wr_f32(act, 0x1af0U, target1);
    CL_Vec4_Scale(reinterpret_cast<float*>(act + 0x1cb4U),
                  reinterpret_cast<const float*>(src_rig + 0x1d4U), target0);
    CL_Vec4_Scale(reinterpret_cast<float*>(act + 0x1ce4U),
                  reinterpret_cast<const float*>(src_rig + 0x204U), target1);
    return;
  }
  float cur0 = rd_f32(act, 0x1aecU);
  if (target0 < cur0) {
    cur0 -= step0;
    if (cur0 <= target0) cur0 = target0;
    wr_f32(act, 0x1aecU, cur0);
    CL_Vec4_Scale(reinterpret_cast<float*>(act + 0x1cb4U),
                  reinterpret_cast<const float*>(src_rig + 0x1d4U), cur0);
  } else if (target0 > cur0) {
    cur0 += step0;
    if (cur0 >= target0) cur0 = target0;
    wr_f32(act, 0x1aecU, cur0);
    CL_Vec4_Scale(reinterpret_cast<float*>(act + 0x1cb4U),
                  reinterpret_cast<const float*>(src_rig + 0x1d4U), cur0);
  }
  float cur1 = rd_f32(act, 0x1af0U);
  if (target1 < cur1) {
    cur1 -= step1;
    if (cur1 <= target1) cur1 = target1;
    wr_f32(act, 0x1af0U, cur1);
    CL_Vec4_Scale(reinterpret_cast<float*>(act + 0x1ce4U),
                  reinterpret_cast<const float*>(src_rig + 0x204U), cur1);
  } else if (target1 > cur1) {
    cur1 += step1;
    if (cur1 >= target1) cur1 = target1;
    wr_f32(act, 0x1af0U, cur1);
    CL_Vec4_Scale(reinterpret_cast<float*>(act + 0x1ce4U),
                  reinterpret_cast<const float*>(src_rig + 0x204U), cur1);
  }
}

// 0x004eaac0 FUN_004eaac0 (CL_Actor_ApplyDynamicLights)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Actor_ApplyDynamicLights(void* actor_obj) {
  static const uint8_t kLightFlags5d756c[128] = {
    130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130,
    130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130,
    130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130,
    130, 130, 130, 130, 130, 130, 130, 130, 130,   2, 130, 130, 130, 130, 130, 130,
    130, 130, 130, 130, 130, 130, 128, 128, 128, 128, 130, 130, 130, 130, 130, 130,
    130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130,
    130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130,
    130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130
  };
  uint8_t* act = static_cast<uint8_t*>(actor_obj);
  float aim_pos[4];
  CL_Camera_GetLockOnAimPos(aim_pos, act);

  int8_t best_idx[4] = { -1, -1, -1, -1 };
  float best_dist[4] = { 999990.0f, 999990.0f, 999990.0f, 999990.0f };
  const uint8_t* pool = CL_GLOBAL_PTR(uint8_t, g_HudSpritePoolA, 0x00a67180);
  const uint32_t act_handle = rd_u32(act, 0U);
  for (int32_t i = 0; i < 32; ++i) {
    const uint8_t* ent = pool + static_cast<size_t>(i) * 0x40U;
    const int8_t flg = static_cast<int8_t>(ent[0]);
    if (flg < 0) continue;
    if ((flg & 0x08) != 0 && act_handle != rd_u32(ent, 4U)) continue;
    if ((flg & 0x10) != 0 && act_handle == rd_u32(ent, 4U)) continue;
    const float d = CL_Vec3_Dist3D(aim_pos, reinterpret_cast<const float*>(ent + 0x20U));
    if (d < rd_f32(ent, 8U)) {
      for (int32_t slot = 0; slot < 4; ++slot) {
        if (d < best_dist[slot]) {
          for (int32_t j = 3; j > slot; --j) {
            best_idx[j] = best_idx[j - 1];
            best_dist[j] = best_dist[j - 1];
          }
          best_idx[slot] = static_cast<int8_t>(i);
          best_dist[slot] = d;
          break;
        }
      }
    }
  }

  const uint16_t cid = rd_u16(act, 0x1df2U);
  const int32_t n_lights = static_cast<int32_t>(kLightFlags5d756c[cid & 0x7fU] & 0x7fU);
  if (n_lights <= 0) return;

  const uint16_t skip_masks[2] = { 0x10U, 0x20U };
  const uint16_t act_mask = rd_u16(act, 0x1e46U);
  for (int32_t k = 0; k < n_lights; ++k) {
    if ((act_mask & skip_masks[k]) != 0U) continue;
    float dir[4];
    float col[4];
    const int8_t idx = best_idx[k];
    if (idx < 0) {
      dir[0] = 0.0f;
      dir[1] = 0.0f;
      dir[2] = 1.0f;
      dir[3] = 0.0f;
      col[0] = 0.0f;
      col[1] = 0.0f;
      col[2] = 0.0f;
      col[3] = 0.0f;
    } else {
      const uint8_t* ent = pool + static_cast<size_t>(static_cast<int32_t>(idx)) * 0x40U;
      if (best_dist[k] == 0.0f) {
        dir[0] = 0.0f;
        dir[1] = 1.0f;
        dir[2] = 0.0f;
      } else {
        CL_Vec4_Sub(dir, aim_pos, reinterpret_cast<const float*>(ent + 0x20U));
        CL_Vec3_NormalizeVec4(dir, dir);
      }
      dir[3] = 0.0f;
      float atten = 1.0f;
      if ((ent[0] & 1U) != 0U) {
        float t = CL_Vec3_DotRaw(dir, reinterpret_cast<const float*>(ent + 0x10U)) + rd_f32(ent, 0x1cU);
        t = CL_ClampFloatRange(0.0f, 1.0f, t);
        if ((ent[0] & 2U) != 0U) t = t * t;
        if ((ent[0] & 4U) != 0U) {
          t = t * t;
          t = t * t;
        }
        atten = t;
      }
      const float scale = (1.0f - best_dist[k] / rd_f32(ent, 8U)) * atten;
      CL_Vec4_Scale(col, reinterpret_cast<const float*>(ent + 0x30U), scale);
    }
    memcpy(act + 0x1c84U + static_cast<size_t>(k) * 0x10U, dir, 16U);
    memcpy(act + 0x1cc4U + static_cast<size_t>(k) * 0x10U, col, 16U);
  }
}

// 0x004fc700 FUN_004fc700 (CL_Actor_UpdateDynamicLighting)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Actor_UpdateDynamicLighting(void* actor_obj) {
  static const uint8_t kLightFlags5d756c[128] = {
    130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130,
    130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130,
    130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130,
    130, 130, 130, 130, 130, 130, 130, 130, 130,   2, 130, 130, 130, 130, 130, 130,
    130, 130, 130, 130, 130, 130, 128, 128, 128, 128, 130, 130, 130, 130, 130, 130,
    130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130,
    130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130,
    130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130, 130
  };
  uint8_t* act = static_cast<uint8_t*>(actor_obj);
  const uint16_t cid = rd_u16(act, 0x1ceU);
  if (cid < 0x7fU && (kLightFlags5d756c[cid] & 0x80U) != 0U) {
    CL_Actor_UpdateZoneLightRig(act);
  }
  CL_Actor_ApplyDynamicLights(act);
}

// 0x004fbf00 FUN_004fbf00 (CL_BoneNode_ComputeWorldMat)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_BoneNode_ComputeWorldMat(void* bn_p10, const void* parent_p10) {
  uint8_t* bn = static_cast<uint8_t*>(bn_p10);
  const uintptr_t pval = reinterpret_cast<uintptr_t>(parent_p10);

  if (pval == 0U) {
    CL_TempMat_Identity();
    CL_TempMat_SetEulerZXY(reinterpret_cast<const float*>(bn));
    CL_TempMat_AddTranslation(reinterpret_cast<const float*>(bn + 0x10U));
    if ((bn[0x1c4] & 0x08U) != 0U) {
      wr_f32(bn, 0x20U, 1.0f);
      wr_f32(bn, 0x24U, 1.0f);
      wr_f32(bn, 0x28U, 1.0f);
      wr_f32(bn, 0x2cU, 1.0f);
      CL_TempMat_Scale(reinterpret_cast<const float*>(bn + 0x20U));
    }
    CL_TempMat_Store(bn + 0xb0U);
    return;
  }

  if (pval == 1U) {
    static const float kFlipY[4] = { 1.0f, -1.0f, 1.0f, 1.0f };
    static const float kFlipX[4] = { -1.0f, 1.0f, 1.0f, 1.0f };
    CL_TempMat_Identity();
    float* tmp = CL_GLOBAL_PTR(float, g_ActorFlipVec, 0x00ad01cc);
    CL_Vec4_Mul(tmp, reinterpret_cast<const float*>(bn), kFlipY);
    CL_TempMat_SetEulerZXY(tmp);
    CL_TempMat_Scale(kFlipX);
    CL_TempMat_AddTranslation(reinterpret_cast<const float*>(bn + 0x10U));
    if ((bn[0x1c4] & 0x08U) != 0U) {
      wr_f32(bn, 0x20U, 1.0f);
      wr_f32(bn, 0x24U, 1.0f);
      wr_f32(bn, 0x28U, 1.0f);
      wr_f32(bn, 0x2cU, 1.0f);
      CL_TempMat_Scale(reinterpret_cast<const float*>(bn + 0x20U));
    }
    CL_TempMat_Store(bn + 0xb0U);
    return;
  }

  const uint8_t* par = static_cast<const uint8_t*>(parent_p10);
  CL_TempMat_Identity();
  CL_TempMat_MulEulerYXZ(reinterpret_cast<const float*>(bn));
  CL_TempMat_AddTranslation(reinterpret_cast<const float*>(bn + 0x10U));
  if ((bn[0x1c4] & 0x08U) != 0U) {
    wr_f32(bn, 0x20U, 1.0f);
    wr_f32(bn, 0x24U, 1.0f);
    wr_f32(bn, 0x28U, 1.0f);
    wr_f32(bn, 0x2cU, 1.0f);
    CL_TempMat_Scale(reinterpret_cast<const float*>(bn + 0x20U));
  }
  CL_TempMat_MulToTemp1(par + 0xb0U);
  CL_TempMat1_Store(bn + 0xb0U);
}

// 0x004fc1a0 FUN_004fc1a0 (CL_BoneTree_UpdateWorld)
// @verified: emu_ab
// @vita: yes
static void CL_BoneTree_UpdateWorld_Impl(void* root_bone_node, const void* parent_p10, int depth) {
  if (depth >= 64) return;
  uint8_t* bn = static_cast<uint8_t*>(root_bone_node);
  const void* par = parent_p10;
  while (bn != nullptr) { // 0x4fc1cc: test %esi,%esi; je 0x4fc1d4
    uint8_t* bn_p10 = bn + 0x10U;
    CL_BoneNode_ComputeWorldMat(bn_p10, par);
    void* sibling = dec_ptr_field(bn, 8U);
    if (sibling != nullptr) { // 0x4fc1bb: test %eax,%eax; je 0x4fc1c9
      CL_BoneTree_UpdateWorld_Impl(sibling, par, depth + 1);
    }
    bn = static_cast<uint8_t*>(dec_ptr_field(bn, 4U));
    par = bn_p10;
  }
}

extern "C" void CL_CDECL CL_BoneTree_UpdateWorld(void* root_bone_node, const void* parent_p10) {
  CL_BoneTree_UpdateWorld_Impl(root_bone_node, parent_p10, 0);
}

// 0x004fcab0 FUN_004fcab0 (CL_Actor_UpdateBoneMatrices)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Actor_UpdateBoneMatrices(void* actor_obj) {
  uint8_t* act = static_cast<uint8_t*>(actor_obj);
  uint32_t phase = CL_GLOBAL_VAR(uint32_t, g_GameUpdatePhase, 0x00acad58);
  if (phase == 0U || phase == 1U) {
    CL_Actor_UpdateOpacityByDist(act);
    CL_GLOBAL_VAR(uint8_t, g_ActorMirrorByte, 0x00afc1d8) = act[0x1e13];

    const uintptr_t mirror_flag = static_cast<uintptr_t>(act[0x1e13]);
    uint8_t* root_prs = act + 0x740U;
    uint8_t* sub_prs  = act + 0x1110U;
    CL_BoneNode_ComputeWorldMat(root_prs, reinterpret_cast<const void*>(mirror_flag));
    CL_BoneNode_ComputeWorldMat(sub_prs, root_prs);
    CL_BoneTree_UpdateWorld(dec_ptr_field(act, 0x2e4U), sub_prs);

    phase = CL_GLOBAL_VAR(uint32_t, g_GameUpdatePhase, 0x00acad58);
    if (phase == 1U) {
      CL_ShadowQueue_PushActor(act);
      phase = CL_GLOBAL_VAR(uint32_t, g_GameUpdatePhase, 0x00acad58);
    }
  }
  if (phase == 0U || phase == 1U) {
    const uint32_t cb_slot_h = rd_u32(act, 0x1e54U);
    if (cb_slot_h != 0U) { // 0x4fcb31: test %eax,%eax; je 0x4fcb45
      const uint32_t cb_fn_h = rd_u32(cl_ptr32_decode<const uint8_t>(cb_slot_h), 0U);
      if (cb_fn_h != 0U) { // 0x4fcb37: test %eax,%eax; je 0x4fcb45
        typedef void (CL_CDECL* ExtraCb)(void*, int32_t, int32_t);
        reinterpret_cast<ExtraCb>(cl_ptr32_decode<void>(cb_fn_h))(act, 2, 0);
      }
    }
  }
}

// ============================================================================
// Animation Curve & Material Anim Evaluators
// ============================================================================

// 0x00553fc0 FUN_00553fc0 (CL_AnimCurve_HermiteBasis)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_AnimCurve_HermiteBasis(
    float t, float* h00, float* h01, float* h10, float* h11) {
  const float t2 = t * t;
  const float t3 = t2 * t;
  *h00 = ((t3 + t3) - t2 * 3.0f) + 1.0f;
  *h01 = t2 * 3.0f - (t3 + t3);
  *h10 = (t3 - (t2 + t2)) + t;
  *h11 = t3 - t2;
}

// 0x00553ac0 FUN_00553ac0 (CL_AnimCurve_EvalFloat)
// @verified: emu_ab
// @vita: yes
extern "C" float CL_CDECL CL_AnimCurve_EvalFloat(void* curve_ptr, float time) {
  uint32_t* hdr = static_cast<uint32_t*>(curve_ptr);
  const int32_t count = static_cast<int32_t>(hdr[1]);
  const float* keys = reinterpret_cast<const float*>(dec_ptr_field(hdr, 0U));
  float offset_val = 0.0f;
  if (count < 1) {
    wr_f32(hdr, 24U, 0.0f);
    return 0.0f;
  }
  if (count == 1) {
    wr_f32(hdr, 24U, keys[0]);
    return keys[0];
  }
  const float* last_k = keys + static_cast<size_t>(count) * 9U - 9U;
  const float span = last_k[1] - keys[1];

  if (time < keys[1]) {
    switch (hdr[3]) {
      case 0:
        wr_f32(hdr, 24U, 0.0f);
        return 0.0f;
      case 1:
        wr_f32(hdr, 24U, keys[0]);
        return keys[0];
      case 2:
        if (span > 0.0f) {
          do { time += span; } while (time < keys[1]);
        }
        break;
      case 3: {
        uint32_t wraps = 0U;
        if (span > 0.0f) {
          do { time += span; ++wraps; } while (time < keys[1]);
          if ((wraps & 1U) != 0U) {
            time = span - time;
          }
        }
        break;
      }
      case 4:
        if (span > 0.0f) {
          do {
            time += span;
            offset_val -= (last_k[0] - keys[0]);
          } while (time < keys[1]);
        }
        break;
      case 5: {
        const uint32_t interp = rd_u32(keys, 8U);
        float v = 0.0f;
        if (interp == 3U) {
          const float dt0 = keys[1] - keys[10];
          const float slope = (fabsf(dt0) > 1e-12f) ? ((keys[0] - keys[9]) / dt0) : 0.0f;
          v = (time - keys[10]) * slope + keys[9];
        } else {
          v = (time - keys[1]) * keys[7] + keys[0];
        }
        wr_f32(hdr, 24U, v);
        return v;
      }
      default:
        break;
    }
  } else if (last_k[1] <= time) {
    switch (hdr[4]) {
      case 0:
        wr_f32(hdr, 24U, 0.0f);
        return 0.0f;
      case 1:
        wr_f32(hdr, 24U, last_k[0]);
        return last_k[0];
      case 2:
        if (span > 0.0f) {
          do { time -= span; } while (last_k[1] <= time);
        }
        break;
      case 3: {
        uint32_t wraps = 0U;
        if (span > 0.0f) {
          do { time -= span; ++wraps; } while (last_k[1] <= time);
          if ((wraps & 1U) != 0U) {
            time = span - time;
          }
        }
        break;
      }
      case 4:
        if (span > 0.0f) {
          do {
            time -= span;
            offset_val += (last_k[0] - keys[0]);
          } while (last_k[1] <= time);
        }
        break;
      case 5: {
        const uint32_t interp = rd_u32(last_k, 8U);
        float v = 0.0f;
        if (interp == 3U) {
          const float dtn = last_k[1] - last_k[-8];
          const float slope = (fabsf(dtn) > 1e-12f) ? ((last_k[0] - last_k[-9]) / dtn) : 0.0f;
          v = (time - last_k[-8]) * slope + last_k[-9];
        } else {
          v = (time - last_k[1]) * last_k[6] + last_k[0];
        }
        wr_f32(hdr, 24U, v);
        return v;
      }
      default:
        break;
    }
  }

  int32_t idx = 0;
  for (; idx < count - 1; ++idx) {
    if (time < keys[static_cast<size_t>(idx) * 9U + 10U]) break;
  }
  if (idx >= count - 1) idx = count - 2;

  const float* k0 = keys + static_cast<size_t>(idx) * 9U;
  const float* k1 = k0 + 9;
  const float dt = k1[1] - k0[1];
  const float u = (fabsf(dt) > 1e-12f) ? ((time - k0[1]) / dt) : 0.0f;
  const uint32_t mode = rd_u32(k1, 8U);
  float res = 0.0f;

  if (mode == 0U) {
    float h00 = 0.0f, h01 = 0.0f, h10 = 0.0f, h11 = 0.0f;
    CL_AnimCurve_HermiteBasis(u, &h00, &h01, &h10, &h11);
    const float a0 = (k0[4] + 1.0f) * (k0[5] + 1.0f) * (1.0f - k0[3]);
    const float a1 = (1.0f - k0[4]) * (1.0f - k0[5]) * (1.0f - k0[3]);
    const float b0 = (1.0f - k1[4]) * (k1[5] + 1.0f) * (1.0f - k1[3]);
    const float b1 = (k1[4] + 1.0f) * (1.0f - k1[5]) * (1.0f - k1[3]);
    float s0 = 1.0f, s1 = 1.0f;
    if (k0 != keys) {
      const float dprev = k1[1] - k0[-8];
      s0 = (fabsf(dprev) > 1e-12f) ? (dt / dprev) : 1.0f;
    }
    if (k1 != last_k) {
      const float dnext = k1[10] - k0[1];
      s1 = (fabsf(dnext) > 1e-12f) ? (dt / dnext) : 1.0f;
    }
    const float dv = k1[0] - k0[0];
    const float m0 = (k0 == keys)
        ? ((a1 + a0) * dv * 0.5f)
        : ((dv * a1 + (k0[0] - k0[-9]) * a0) * s0);
    const float m1 = (k1 == last_k)
        ? ((b1 + b0) * dv * 0.5f)
        : ((dv * b0 + (k1[9] - k1[0]) * b1) * s1);
    res = m1 * h11 + m0 * h10 + h00 * k0[0] + h01 * k1[0] + offset_val;
  } else if (mode == 1U || mode == 2U) {
    float tan_in = k1[6];
    float tan_out = k0[7];
    if (0.0f < k0[1]) {
      const float dprev = k1[1] - k0[-8];
      if (fabsf(dprev) > 1e-12f) tan_out = (dt / dprev) * tan_out;
    }
    if (k1[1] < static_cast<float>(static_cast<int32_t>(hdr[5]))) {
      const float dnext = k1[10] - k0[1];
      if (fabsf(dnext) > 1e-12f) tan_in = (dt / dnext) * tan_in;
    }
    float h00 = 0.0f, h01 = 0.0f, h10 = 0.0f, h11 = 0.0f;
    CL_AnimCurve_HermiteBasis(u, &h00, &h01, &h10, &h11);
    res = tan_in * h11 + tan_out * h10 + h00 * k0[0] + h01 * k1[0] + offset_val;
  } else if (mode == 3U) {
    res = (k1[0] - k0[0]) * u + k0[0] + offset_val;
  } else if (mode == 4U) {
    res = k0[0] + offset_val;
  } else {
    res = offset_val;
  }
  wr_f32(hdr, 24U, res);
  return res;
}

// 0x00554010 FUN_00554010 (CL_AnimCurve_EvalIntTime)
// @verified: emu_ab
// @vita: yes
extern "C" float CL_CDECL CL_AnimCurve_EvalIntTime(void* curve_ptr, int32_t time_i) {
  uint32_t* hdr = static_cast<uint32_t*>(curve_ptr);
  const int32_t count = static_cast<int32_t>(hdr[1]);
  const uint8_t* raw = static_cast<const uint8_t*>(dec_ptr_field(hdr, 0U));
  const float* keys = reinterpret_cast<const float*>(raw);
  float offset_val = 0.0f;
  if (count < 1) {
    wr_f32(hdr, 24U, 0.0f);
    return 0.0f;
  }
  if (count == 1) {
    wr_f32(hdr, 24U, keys[0]);
    return keys[0];
  }
  const uint16_t t0 = rd_u16(raw, 4U);
  const uint16_t tn = rd_u16(raw, static_cast<size_t>(count) * 8U - 4U);
  const uint32_t span = static_cast<uint32_t>(static_cast<uint16_t>(tn - t0));

  if (static_cast<uint16_t>(time_i) < t0) {
    switch (hdr[3]) {
      case 0:
        wr_f32(hdr, 24U, 0.0f);
        return 0.0f;
      case 1:
        wr_f32(hdr, 24U, keys[0]);
        return keys[0];
      case 2:
        if (span > 0U) {
          do { time_i += static_cast<int32_t>(span); } while (static_cast<uint16_t>(time_i) < t0);
        }
        break;
      case 3:
        if (span > 0U) {
          uint32_t wraps = 0U;
          do { time_i += static_cast<int32_t>(span); ++wraps; } while (static_cast<uint16_t>(time_i) < t0);
          if ((wraps & 1U) != 0U) time_i = static_cast<int32_t>(span) - time_i;
        }
        break;
      case 4:
        if (span > 0U) {
          do {
            offset_val -= (keys[static_cast<size_t>(count) * 2U - 2U] - keys[0]);
            time_i += static_cast<int32_t>(span);
          } while (static_cast<uint16_t>(time_i) < t0);
        }
        break;
      default:
        break;
    }
  } else if (tn <= static_cast<uint16_t>(time_i)) {
    switch (hdr[4]) {
      case 0:
        wr_f32(hdr, 24U, 0.0f);
        return 0.0f;
      case 1:
        wr_f32(hdr, 24U, keys[static_cast<size_t>(count) * 2U - 2U]);
        return keys[static_cast<size_t>(count) * 2U - 2U];
      case 2:
        if (span > 0U) {
          do { time_i -= static_cast<int32_t>(span); } while (tn <= static_cast<uint16_t>(time_i));
        }
        break;
      case 3:
        if (span > 0U) {
          uint32_t wraps = 0U;
          do { time_i -= static_cast<int32_t>(span); ++wraps; } while (tn <= static_cast<uint16_t>(time_i));
          if ((wraps & 1U) != 0U) time_i = static_cast<int32_t>(span) - time_i;
        }
        break;
      case 4:
        if (span > 0U) {
          do {
            offset_val += (keys[static_cast<size_t>(count) * 2U - 2U] - keys[0]);
            time_i -= static_cast<int32_t>(span);
          } while (tn <= static_cast<uint16_t>(time_i));
        }
        break;
      default:
        break;
    }
  }

  int32_t idx = 0;
  for (; idx < count - 1; ++idx) {
    if (static_cast<uint16_t>(time_i) < rd_u16(raw, static_cast<size_t>(idx) * 8U + 12U)) break;
  }
  if (idx >= count - 1) idx = count - 2;

  const uint16_t ta = rd_u16(raw, static_cast<size_t>(idx) * 8U + 4U);
  const uint16_t tb = rd_u16(raw, static_cast<size_t>(idx) * 8U + 12U);
  const float dt = static_cast<float>(static_cast<int32_t>(tb) - static_cast<int32_t>(ta));
  const float u = (fabsf(dt) > 1e-12f)
      ? (static_cast<float>((static_cast<uint32_t>(time_i) - static_cast<uint32_t>(ta)) & 0xffffU) / dt)
      : 0.0f;
  const uint16_t mode = rd_u16(raw, static_cast<size_t>(idx) * 8U + 14U);
  const float v0 = keys[static_cast<size_t>(idx) * 2U];
  const float v1 = keys[static_cast<size_t>(idx) * 2U + 2U];
  float res = 0.0f;
  switch (mode) {
    case 0:
    case 1:
    case 2: {
      float h00 = 0.0f, h01 = 0.0f, h10 = 0.0f, h11 = 0.0f;
      CL_AnimCurve_HermiteBasis(u, &h00, &h01, &h10, &h11);
      res = h00 * v0 + h01 * v1;
      break;
    }
    case 3:
      res = (v1 - v0) * u + v0;
      break;
    case 4:
      res = v0;
      break;
    default:
      res = 0.0f;
      break;
  }
  res += offset_val;
  wr_f32(hdr, 24U, res);
  return res;
}

// 0x005542c0 FUN_005542c0 (CL_AnimCurve_Eval)
// @verified: emu_ab
// @vita: yes
extern "C" float CL_CDECL CL_AnimCurve_Eval(void* curve_ptr, uint32_t time_f32_bits) {
  float ftime = 0.0f;
  memcpy(&ftime, &time_f32_bits, 4U);
  if (rd_i32(curve_ptr, 8U) < 0) {
    return CL_AnimCurve_EvalIntTime(curve_ptr, static_cast<int32_t>(ftime));
  }
  return CL_AnimCurve_EvalFloat(curve_ptr, ftime);
}

// 0x005536c0 FUN_005536c0 (CL_MatAnim_InitColor)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_MatAnim_InitColor(
    void* out_state, uint32_t r_bits, uint32_t g_bits, uint32_t b_bits, uint32_t a_bits) {
  uint32_t* p = static_cast<uint32_t*>(out_state);
  memset(p, 0, 0x44U);
  p[4] = r_bits; p[0] = r_bits;
  p[5] = g_bits; p[1] = g_bits;
  p[6] = b_bits; p[2] = b_bits;
  p[7] = a_bits; p[3] = a_bits;
}

// 0x005486e0 FUN_005486e0 (CL_Material_StepTexAnimFrame)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Material_StepTexAnimFrame(void* tex_entry, int32_t frame_offset) {
  if (rd_i32(tex_entry, 0U) == 2 && rd_u16(tex_entry, 0x88U) != 0U) {
    const int32_t div = static_cast<int32_t>(rd_u16(tex_entry, 0x88U));
    const int32_t cur = static_cast<int32_t>(rd_u16(tex_entry, 0x86U)) + frame_offset;
    snprintf(static_cast<char*>(tex_entry) + 4, 0x80U, "%d", cur % div);
  }
}

// 0x00548730 FUN_00548730 (CL_Anim_EvalScalar)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Anim_EvalScalar(void* chan_ptr, void* curves_base, uint32_t time_bits) {
  const int32_t curve_idx = rd_i32(chan_ptr, 0U);
  if (curve_idx > -1) {
    uint8_t* curve = static_cast<uint8_t*>(curves_base) + static_cast<size_t>(curve_idx) * 0x1cU;
    wr_f32(chan_ptr, 4U, CL_AnimCurve_Eval(curve, time_bits));
  }
}

// 0x00548760 FUN_00548760 (CL_Anim_EvalVec3)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Anim_EvalVec3(void* chan_ptr, void* curves_base, uint32_t time_bits) {
  int32_t* ch = static_cast<int32_t*>(chan_ptr);
  if (ch[0] > -1) {
    for (int i = 0; i < 3; ++i) {
      const int32_t curve_idx = ch[i];
      if (curve_idx > -1) {
        uint8_t* curve = static_cast<uint8_t*>(curves_base) + static_cast<size_t>(curve_idx) * 0x1cU;
        wr_f32(ch, static_cast<size_t>(i + 3) * 4U, CL_AnimCurve_Eval(curve, time_bits));
      }
    }
  }
}

// 0x0054fc50 FUN_0054fc50 (CL_Scene_UpdateMaterialAnim)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Scene_UpdateMaterialAnim(
    void* dst_mat_anim, void* mats_base, int32_t n_mats,
    void* curves_base, const uint32_t* mat_times) {
  if (n_mats <= 0) return;
  uint8_t* pf = static_cast<uint8_t*>(mats_base) + 0x98U;
  uint32_t* pu = static_cast<uint32_t*>(dst_mat_anim) + 1;
  const uint32_t* tptr = mat_times;
  for (int32_t i = 0; i < n_mats; ++i) {
    const uint32_t cur_t = tptr ? *tptr : 0U;
    CL_Anim_EvalVec3(pf - 12, curves_base, cur_t);
    float col_r = rd_f32(pf, 0U);
    float col_g = rd_f32(pf, 4U);
    float col_b = rd_f32(pf, 8U);
    CL_Anim_EvalScalar(pf + 0x18, curves_base, cur_t);
    const float k_diff = rd_f32(pf, 0x1cU);
    CL_Anim_EvalScalar(pf + 0x20, curves_base, cur_t);
    const float k_spec = rd_f32(pf, 0x24U);
    CL_Anim_EvalScalar(pf + 0x10, curves_base, cur_t);
    const float k_emit = rd_f32(pf, 0x14U);

    if ((rd_u32(pf - 0x14, 0U) & 8U) == 0U &&
        CL_Cpc_FindBoneById(pf - 0x98, 1, 0) > -1) {
      col_r = 1.0f; col_g = 1.0f; col_b = 1.0f;
    }

    uint32_t br = 0U, bg = 0U, bb = 0U, ba = 0U;
    const float dr = k_diff * col_r, dg = k_diff * col_g, db = k_diff * col_b;
    const float da = 1.0f - rd_f32(pf, 0x34U);
    memcpy(&br, &dr, 4U);
    memcpy(&bg, &dg, 4U);
    memcpy(&bb, &db, 4U);
    memcpy(&ba, &da, 4U);
    CL_MatAnim_InitColor(pu - 1, br, bg, bb, ba);

    pu[3] = pu[-1];
    pu[4] = pu[0];
    wr_f32(pu, 7U * 4U, k_spec * col_r);
    pu[6] = pu[2];
    pu[5] = pu[1];
    pu[10] = pu[2];
    wr_f32(pu, 8U * 4U, k_spec * col_g);
    wr_f32(pu, 9U * 4U, k_spec * col_b);
    wr_f32(pu, 0xfU * 4U, (k_spec <= 0.0f) ? 0.0f : 16.0f);
    pu[0xe] = pu[2];
    wr_f32(pu, 0xbU * 4U, k_emit * col_r);
    wr_f32(pu, 0xcU * 4U, k_emit * col_g);
    wr_f32(pu, 0xdU * 4U, k_emit * col_b);

    pf += 0x2a4U;
    pu += 0x11U;
    if (tptr) ++tptr;
  }
}

// ============================================================================
// Scene MeshObj & Model Render Pipeline (0x00545a10..0x00547b60, 0x00548290..0x00548470)
// ============================================================================

// 0x00545a10 FUN_00545a10 (CL_SceneMeshObj_IsVisible)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_SceneMeshObj_IsVisible(const void* mesh_obj) {
  const uint8_t* src_mesh = cl_ptr32_decode<uint8_t>(rd_u32(mesh_obj, 0xecU));
  if (rd_i32(src_mesh, 4U) == 0 && rd_i32(src_mesh, 0xcU) == 0 && rd_i32(src_mesh, 0x14U) == 0) {
    return 0U;
  }
  return 1U;
}

// 0x00546070 FUN_00546070 (CL_SceneMeshObj_ClearDraws)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_SceneMeshObj_ClearDraws(void* mesh_obj) {
  wr_u32(mesh_obj, 0xe0U, rd_u32(mesh_obj, 0xe0U) & 0xfffffffbU);
  const int32_t n0 = rd_i32(mesh_obj, 0xf4U);
  uint8_t* p0 = cl_ptr32_decode<uint8_t>(rd_u32(mesh_obj, 0xf0U));
  for (int32_t i = 0; i < n0 && p0; ++i) {
    wr_u32(p0, static_cast<size_t>(i) * 0x44U + 0x40U, 0U);
  }
  const int32_t n1 = rd_i32(mesh_obj, 0xfcU);
  uint8_t* p1 = cl_ptr32_decode<uint8_t>(rd_u32(mesh_obj, 0xf8U));
  for (int32_t i = 0; i < n1 && p1; ++i) {
    const int32_t sub = rd_i32(p1, static_cast<size_t>(i) * 8U + 4U);
    uint8_t* sp = cl_ptr32_decode<uint8_t>(rd_u32(p1, static_cast<size_t>(i) * 8U));
    for (int32_t j = 0; j < sub && sp; ++j) {
      wr_u32(sp, static_cast<size_t>(j) * 0x44U + 0x40U, 0U);
    }
  }
  const int32_t n2 = rd_i32(mesh_obj, 0x104U);
  uint8_t* p2 = cl_ptr32_decode<uint8_t>(rd_u32(mesh_obj, 0x100U));
  for (int32_t i = 0; i < n2 && p2; ++i) {
    const int32_t sub = rd_i32(p2, static_cast<size_t>(i) * 8U + 4U);
    uint8_t* sp = cl_ptr32_decode<uint8_t>(rd_u32(p2, static_cast<size_t>(i) * 8U));
    for (int32_t j = 0; j < sub && sp; ++j) {
      wr_u32(sp, static_cast<size_t>(j) * 0x44U + 0x40U, 0U);
    }
  }
}

// 0x00546130 FUN_00546130 (CL_Scene_ClearRenderFlags)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Scene_ClearRenderFlags(void* scene_model) {
  wr_u32(scene_model, 0xb0U, rd_u32(scene_model, 0xb0U) & 0xfffffffbU);
  const int32_t mesh_cnt = rd_i32(scene_model, 0x10cU);
  uint32_t* meshes = cl_ptr32_decode<uint32_t>(rd_u32(scene_model, 0x108U));
  for (int32_t i = 0; i < mesh_cnt && meshes; ++i) {
    CL_SceneMeshObj_ClearDraws(cl_ptr32_decode<void>(meshes[i]));
  }
}

// 0x00546fd0 FUN_00546fd0 (CL_SceneMeshObj_ComputeBoundRadius)
// @verified: emu_ab
// @vita: yes
extern "C" float CL_CDECL CL_SceneMeshObj_ComputeBoundRadius(const void* mesh_obj, const float* mat4) {
  const uint8_t* root_node = cl_ptr32_decode<uint8_t>(rd_u32(mesh_obj, 0U));
  const uint8_t* tmpl = cl_ptr32_decode<uint8_t>(rd_u32(mesh_obj, 4U));
  if (!root_node || !tmpl) return 0.0f; // 0x546fdc: test %edx,%edx; jne 0x546fea

  float ab[6];
  memcpy(ab, tmpl + 0x160, 24U);
  const uint8_t* ix = CL_GLOBAL_PTR(uint8_t, g_SceneBboxIdxX2, 0x00607e10);
  const uint8_t* iy = CL_GLOBAL_PTR(uint8_t, g_SceneBboxIdxY2, 0x00607e18);
  const uint8_t* iz = CL_GLOBAL_PTR(uint8_t, g_SceneBboxIdxZ2, 0x00607e20);

  float max_r2 = 0.0f;
  for (int i = 0; i < 8; ++i) {
    float pt[3] = {
      ab[ix[i] * 3 + 0],
      ab[iy[i] * 3 + 1],
      ab[iz[i] * 3 + 2]
    };
    CL_Vec3_TransformPoint4x3(pt, mat4, pt);
    const float r2 = pt[0] * pt[0] + pt[1] * pt[1] + pt[2] * pt[2];
    if (r2 > max_r2) max_r2 = r2;
  }
  return sqrtf(max_r2);
}

// 0x005470c0 FUN_005470c0 (CL_Scene_ComputeBoundRadius)
// @verified: emu_ab
// @vita: yes
extern "C" float CL_CDECL CL_Scene_ComputeBoundRadius(const void* scene_model, const float* mat4) {
  float inv[16];
  CL_Mat4_InvRigid(inv, mat4);
  const int32_t mesh_cnt = rd_i32(scene_model, 0x10cU);
  const uint32_t* meshes = cl_ptr32_decode<uint32_t>(rd_u32(scene_model, 0x108U));
  float max_r2 = 0.0f;
  for (int32_t i = 0; i < mesh_cnt && meshes; ++i) {
    const uint8_t* mo = cl_ptr32_decode<uint8_t>(meshes[i]);
    const uint8_t* node = cl_ptr32_decode<uint8_t>(rd_u32(mo, 0U));
    if (rd_u32(mo, 4U) != 0U && node && CL_SceneMeshObj_IsVisible(mo) != 0U) {
      float rel[16];
      CL_Mat4_MulRev(rel, inv, reinterpret_cast<const float*>(node + 0x58U));
      const float r = CL_SceneMeshObj_ComputeBoundRadius(mo, rel);
      if (r * r > max_r2) max_r2 = r * r;
    }
  }
  return sqrtf(max_r2);
}

// 0x0054fe00 FUN_0054fe00 (CL_D3D_DrawDebugAABB)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3D_DrawDebugAABB(const float* corners4, const float* world_mat) {
  void* dev = get_d3d_dev();
  void** vt = *reinterpret_cast<void***>(dev);
  typedef int32_t (CL_STDCALL *PFN_ST)(void*, uint32_t, const float*);
  typedef int32_t (CL_STDCALL *PFN_TT)(void*, uint32_t, void*);
  typedef int32_t (CL_STDCALL *PFN_RS)(void*, uint32_t, uint32_t);
  typedef int32_t (CL_STDCALL *PFN_VS)(void*, uint32_t);
  typedef int32_t (CL_STDCALL *PFN_DP)(void*, uint32_t, uint32_t, const void*, uint32_t);
  reinterpret_cast<PFN_ST>(vt[0x94 / 4])(dev, 0x100U, world_mat);
  reinterpret_cast<PFN_TT>(vt[0xf4 / 4])(dev, 0U, nullptr);
  reinterpret_cast<PFN_TT>(vt[0xf4 / 4])(dev, 1U, nullptr);
  reinterpret_cast<PFN_RS>(vt[0xc8 / 4])(dev, 0x89U, 0U);
  reinterpret_cast<PFN_VS>(vt[0x130 / 4])(dev, 2U);
  static const uint8_t kEdges[12][2] = {
    {0,1}, {0,2}, {3,1}, {3,2}, {4,5}, {4,6}, {7,5}, {7,6}, {0,4}, {1,5}, {2,6}, {3,7}
  };
  for (int i = 0; i < 12; ++i) {
    const float* p0 = corners4 + static_cast<size_t>(kEdges[i][0]) * 4U;
    const float* p1 = corners4 + static_cast<size_t>(kEdges[i][1]) * 4U;
    float line[6] = { p0[0], p0[1], p0[2], p1[0], p1[1], p1[2] };
    reinterpret_cast<PFN_DP>(vt[0x120 / 4])(dev, 2U, 1U, line, 0x0cU);
  }
  reinterpret_cast<PFN_RS>(vt[0xc8 / 4])(dev, 0x89U, 1U);
}

// 0x005471a0 FUN_005471a0 (CL_SceneMeshObj_CullAABB)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_SceneMeshObj_CullAABB(
    void* mesh_obj, const void* tmpl_ptr, uint32_t* out_fog_mode) {
  uint32_t vis = rd_u32(mesh_obj, 0xe0U) & 0xfffffffdU;
  wr_u32(mesh_obj, 0xe0U, vis);
  if (vis != 0U) return 0U;

  const uint8_t* node = cl_ptr32_decode<uint8_t>(rd_u32(mesh_obj, 0U));

  float wvp[16];
  CL_Mat4_Mul(wvp, reinterpret_cast<const float*>(node + 0x58U),
              CL_GLOBAL_PTR(float, g_ViewProjMat, 0x01b4e528));

  const float* ab = reinterpret_cast<const float*>(static_cast<const uint8_t*>(tmpl_ptr) + 0x160U);
  const uint8_t* ix = CL_GLOBAL_PTR(uint8_t, g_SceneBboxIdxX, 0x00607e28);
  const uint8_t* iy = CL_GLOBAL_PTR(uint8_t, g_SceneBboxIdxY, 0x00607e30);
  const uint8_t* iz = CL_GLOBAL_PTR(uint8_t, g_SceneBboxIdxZ, 0x00607e38);

  uint32_t all_out = 0x3fU;
  uint32_t any_out = 0U;
  int32_t any_fog = 0;
  int32_t all_beyond_end = 1;
  float corners[8 * 4];

  for (int i = 0; i < 8; ++i) {
    const float cx = ab[ix[i] * 3 + 0];
    const float cy = ab[iy[i] * 3 + 1];
    const float cz = ab[iz[i] * 3 + 2];
    corners[i * 4 + 0] = cx;
    corners[i * 4 + 1] = cy;
    corners[i * 4 + 2] = cz;
    corners[i * 4 + 3] = 1.0f;
    float proj[4];
    CL_Vec3_TransformCoord(proj, corners + i * 4, wvp);
    const float px = proj[0];
    const float py = proj[1];
    const float pz = proj[2];
    const float rw = proj[3];

    uint32_t mask = 0U;
    if (rw < px) mask |= 1U;
    if (px < -rw) mask |= 2U;
    if (rw < py) mask |= 4U;
    if (py < -rw) mask |= 8U;
    if (rw < pz) mask |= 0x10U;
    if (pz < -rw) mask |= 0x20U;

    any_out |= mask;
    all_out &= mask;

    if (CL_GLOBAL_VAR(float, g_FogStart, 0x01b4eea8) <= pz || rw <= pz) {
      any_fog = 1;
    }
    if (pz < CL_GLOBAL_VAR(float, g_FogEnd, 0x00607de8)) {
      all_beyond_end = 0;
    }
  }

  if (out_fog_mode) {
    if (CL_GLOBAL_VAR(int32_t, g_SceneFogEnable, 0x00607de0) == 0) {
      *out_fog_mode = 0U;
    } else if (all_beyond_end != 0) {
      *out_fog_mode = 2U;
    } else {
      *out_fog_mode = (any_fog != 0) ? 1U : 0U;
    }
  }

  if (CL_GLOBAL_VAR(int32_t, g_DebugDrawBbox, 0x00b4dd2c) != 0) {
    CL_D3D_DrawDebugAABB(corners, reinterpret_cast<const float*>(node + 0x58U));
  }

  if (all_out != 0U) {
    wr_u32(mesh_obj, 0xe0U, rd_u32(mesh_obj, 0xe0U) | 2U);
    return 1U;
  }
  wr_i32(mesh_obj, 0xdcU, (any_out != 0U) ? 2 : 1);
  return 0U;
}

// 0x005479e0 FUN_005479e0 (CL_SceneMeshObj_GatherBlendTracks)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_SceneMeshObj_GatherBlendTracks(
    const void* mesh_obj, uint32_t* out_track_ptrs32, float* out_weights) {
  const uint8_t* tmpl = cl_ptr32_decode<uint8_t>(rd_u32(mesh_obj, 4U));
  const uint8_t* scene_model = cl_ptr32_decode<uint8_t>(rd_u32(mesh_obj, 8U));
  const uint32_t base32 = rd_u32(tmpl, 0x148U);
  const uint8_t* cpc_bytes = scene_model ? cl_ptr32_decode<uint8_t>(rd_u32(scene_model, 0x0cU)) : nullptr;
  // Determine base pointer for morph targets (tmpl+0x148 is relocated relative to cpc_bytes at 0x00555560)
  uint8_t* targets = static_cast<uint8_t*>(CL_Cpc_RelocPtr(cpc_bytes, base32));
  int32_t n = 0;
  for (int i = 0; i < 3; ++i) {
    const int32_t track_idx = rd_i32(mesh_obj, 0xacU + static_cast<size_t>(i) * 4U);
    if (track_idx > -1 && targets) {
      out_weights[n] = rd_f32(mesh_obj, 0x9cU + static_cast<size_t>(i) * 4U);
      out_track_ptrs32[n] = cl_ptr32_encode(targets + static_cast<size_t>(rd_i32(mesh_obj, 0xccU + static_cast<size_t>(i) * 4U)) * 0x98U);
      ++n;
    }
  }
  if (rd_i32(mesh_obj, 0xbcU) != 1) {
    return n;
  }
  const float w = rd_f32(mesh_obj, 0x9cU);
  const int32_t wi = static_cast<int32_t>(w);
  const float frac = w - static_cast<float>(wi);
  const int32_t base_k = rd_i32(mesh_obj, 0xccU);
  const int32_t max_k = rd_i32(tmpl, 0x14cU);
  if (wi == 0) {
    out_weights[0] = frac;
    out_track_ptrs32[0] = cl_ptr32_encode(targets + static_cast<size_t>(base_k) * 0x98U);
    return 1;
  }
  if (base_k + wi < max_k) {
    out_weights[0] = 1.0f;
    out_track_ptrs32[0] = cl_ptr32_encode(targets + static_cast<size_t>(base_k + wi - 1) * 0x98U);
    out_weights[1] = frac;
    out_track_ptrs32[1] = cl_ptr32_encode(targets + static_cast<size_t>(base_k + wi) * 0x98U);
    return 2;
  }
  out_weights[0] = 1.0f;
  out_track_ptrs32[0] = cl_ptr32_encode(targets + static_cast<size_t>(max_k - 1) * 0x98U);
  return 1;
}

// 0x00547b60 FUN_00547b60 (CL_SceneMeshObj_BuildBonePalette)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_SceneMeshObj_BuildBonePalette(
    const void* mesh_obj, uint32_t* out_palette_ptr32) {
  const uint8_t* tmpl = cl_ptr32_decode<uint8_t>(rd_u32(mesh_obj, 4U));
  const uint8_t* scene_model = cl_ptr32_decode<uint8_t>(rd_u32(mesh_obj, 8U));

  const int32_t n_pal = rd_i32(tmpl, 0x154U);
  const int32_t total = n_pal + 1;
  float* pal = static_cast<float*>(malloc(static_cast<size_t>(total) * 64U));
  if (!pal) return 0; // 0x547b8e: cmp %ecx,%ebp; jne 0x547b9c

  const int32_t root_bone = rd_i32(tmpl, 0x80U);
  const uint32_t* model_nodes = cl_ptr32_decode<uint32_t>(rd_u32(scene_model, 0x100U));
  const uint8_t* root_node = (root_bone < 0)
      ? cl_ptr32_decode<uint8_t>(rd_u32(scene_model, 4U))
      : (model_nodes ? cl_ptr32_decode<uint8_t>(model_nodes[root_bone]) : nullptr);
  if (root_node) {
    CL_Mat4_Copy(pal, root_node + 0x58U);
  } else {
    CL_Mat4_Identity(pal);
  }

  const uint8_t* cpc_bytes = cl_ptr32_decode<uint8_t>(rd_u32(scene_model, 0x0cU));
  const uint8_t* sm_arr = static_cast<const uint8_t*>(CL_Cpc_RelocPtr(cpc_bytes, rd_u32(tmpl, 0x150U)));
  for (int32_t i = 0; i < n_pal && sm_arr; ++i) {
    const uint8_t* sm = sm_arr + static_cast<size_t>(i) * 0xfcU;
    const int32_t b_idx = rd_i32(sm, 0x80U);
    const uint8_t* b_node = (model_nodes && b_idx >= 0) ? cl_ptr32_decode<uint8_t>(model_nodes[b_idx]) : nullptr;
    const float* bone_world = b_node ? reinterpret_cast<const float*>(b_node + 0x58U)
                                     : CL_GLOBAL_PTR(float, g_IdentityMat4, 0x00607ea4);
    const float* inv_bind = reinterpret_cast<const float*>(sm + 0x84U);
    CL_Mat4_MulRev(pal + static_cast<size_t>(i + 1) * 16U, bone_world, inv_bind);
  }

  *out_palette_ptr32 = cl_ptr32_encode(pal);
  return total;
}

// 0x00548470 FUN_00548470 (CL_D3D_LightEnable)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3D_LightEnable(int32_t idx, uint32_t enabled) {
  if (idx < 0 || idx >= 8) return;
  d3d_dev_light_enable(static_cast<uint32_t>(idx), enabled != 0U ? 1U : 0U);
  CL_GLOBAL_PTR(int32_t, g_SceneLightEnabled, 0x01b774c8)[idx] = enabled ? 1 : 0;
}

// 0x00553710 FUN_00553710 (CL_D3DLIGHT8_Init)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3DLIGHT8_Init(
    uint32_t* dst_light, uint32_t type, float r, float g, float b) {
  memset(dst_light, 0, 0x68U);
  dst_light[0] = type;
  wr_f32(dst_light, 4U, 1.0f);
  wr_f32(dst_light, 8U, 1.0f);
  wr_f32(dst_light, 12U, 1.0f);
  const float len = sqrtf(r * r + g * g + b * b);
  const float inv = (len > 0.0f) ? (1.0f / len) : 0.0f;
  wr_f32(dst_light, 0x40U, r * inv);
  wr_f32(dst_light, 0x44U, g * inv);
  wr_f32(dst_light, 0x48U, b * inv);
  wr_f32(dst_light, 0x34U, r);
  wr_f32(dst_light, 0x38U, g);
  wr_f32(dst_light, 0x3cU, b);
  wr_f32(dst_light, 0x4cU, 1000.0f);
}

// 0x00548290 FUN_00548290 (CL_D3D_SetLightFromScene)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_D3D_SetLightFromScene(
    const uint8_t* light, int32_t light_idx, const float* world_pos) {
  if (light_idx < 0 || light_idx >= 8) return 0U;
  uint32_t d3dl[26]{};
  const uint32_t type = rd_u32(light, 0x0cU) & 0xffU;
  float col_r = 0.0f, col_g = 0.0f, col_b = 0.0f;
  if (type == 1U) {
    float dir[3];
    const uint8_t* node = cl_ptr32_decode<uint8_t>(rd_u32(light, 4U));
    if (!node) { // 0x548369: test %eax,%eax; je 0x5483ba
      CL_Vec3_Copy(reinterpret_cast<uint32_t*>(dir), reinterpret_cast<const uint32_t*>(light + 0x14U));
    } else {
      float rot[16];
      CL_Mat4_Copy(rot, node + 0x58U);
      rot[12] = rot[13] = rot[14] = 0.0f;
      CL_Vec3_TransformPoint4x3(dir, rot, reinterpret_cast<const float*>(light + 0x14U));
    }
    CL_D3DLIGHT8_Init(d3dl, 3U, dir[0], dir[1], dir[2]);
    col_r = rd_f32(light, 0x20U);
    col_g = rd_f32(light, 0x24U);
    col_b = rd_f32(light, 0x28U);
  } else if (type == 2U) {
    const uint8_t* node = cl_ptr32_decode<uint8_t>(rd_u32(light, 4U));
    float diff[3];
    const float lpos[3] = { rd_f32(node, 0x88U), rd_f32(node, 0x8cU), rd_f32(node, 0x90U) };
    CL_Vec3_Sub(diff, lpos, world_pos);
    const float dist = sqrtf(diff[0] * diff[0] + diff[1] * diff[1] + diff[2] * diff[2]);
    const float range = rd_f32(light, 0x2cU);
    const float atten = (range > 1e-6f) ? ((range - dist) / range) : 0.0f;
    CL_Vec3_Normalize(diff, diff);
    CL_D3DLIGHT8_Init(d3dl, 3U, -diff[0], -diff[1], -diff[2]);
    col_r = rd_f32(light, 0x20U) * atten;
    col_g = rd_f32(light, 0x24U) * atten;
    col_b = rd_f32(light, 0x28U) * atten;
  } else {
    return 0U;
  }

  wr_f32(d3dl, 4U,  col_r);
  wr_f32(d3dl, 8U,  col_g);
  wr_f32(d3dl, 12U, col_b);
  wr_f32(d3dl, 20U, col_r);
  wr_f32(d3dl, 24U, col_g);
  wr_f32(d3dl, 28U, col_b);

  d3d_dev_set_light(static_cast<uint32_t>(light_idx), d3dl);
  d3d_dev_light_enable(static_cast<uint32_t>(light_idx), 1U);
  CL_GLOBAL_PTR(int32_t, g_SceneLightEnabled, 0x01b774c8)[light_idx] = 1;
  memcpy(CL_GLOBAL_PTR(uint32_t, g_SceneLights, 0x01b774e8) + static_cast<size_t>(light_idx) * 26U,
         d3dl, 0x68U);
  return 1U;
}

// 0x005437b0 FUN_005437b0 (CL_Scene_SetupActiveLights)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Scene_SetupActiveLights(
    float* out_dirs, const float* out_cols_c, const float* world_pos, float radius) {
  float* out_cols = const_cast<float*>(out_cols_c);
  const uint8_t* candidates[32]{};
  float weights[32]{};
  float cand_dirs[32][3]{};
  float cand_cols[32][3]{};
  uint8_t used[32]{};
  int32_t count = 0;
  int32_t total = 0;

  uint32_t cur_h = CL_GLOBAL_VAR(uint32_t, g_SceneLightRoot, 0x01b4e4e4);
  while (cur_h != 0U && count < 32) {
    const uint8_t* l = cl_ptr32_decode<uint8_t>(cur_h);
    const uint32_t ltype = rd_u32(l, 0x0cU) & 0xffU;
    if (ltype == 2U) {
      const uint8_t* lnode = cl_ptr32_decode<uint8_t>(rd_u32(l, 4U));
      if (lnode && world_pos) {
        float diff[3];
        CL_Vec3_Sub(diff, reinterpret_cast<const float*>(lnode + 0x88U), world_pos);
        const float dist = sqrtf(diff[0] * diff[0] + diff[1] * diff[1] + diff[2] * diff[2]);
        const float range = rd_f32(l, 0x2cU);
        if (dist - radius < range && range > 1e-6f) {
          candidates[count] = l;
          const float att = (range - dist) / range;
          weights[count] = CL_Light_SumColorRGB(reinterpret_cast<const float*>(l)) * att;
          cand_cols[count][0] = rd_f32(l, 0x20U) * att;
          cand_cols[count][1] = rd_f32(l, 0x24U) * att;
          cand_cols[count][2] = rd_f32(l, 0x28U) * att;
          CL_Vec3_Normalize(cand_dirs[count], diff);
          ++count;
        }
      }
    } else if (ltype == 1U) {
      candidates[count] = l;
      weights[count] = CL_Light_SumColorRGB(reinterpret_cast<const float*>(l));
      cand_cols[count][0] = rd_f32(l, 0x20U);
      cand_cols[count][1] = rd_f32(l, 0x24U);
      cand_cols[count][2] = rd_f32(l, 0x28U);
      const uint8_t* lnode = cl_ptr32_decode<uint8_t>(rd_u32(l, 4U));
      if (!lnode) { // 0x54392d: test %eax,%eax; je 0x543974
        CL_Vec3_Copy(reinterpret_cast<uint32_t*>(cand_dirs[count]),
                     reinterpret_cast<const uint32_t*>(l + 0x14U));
      } else {
        float rot[16];
        CL_Mat4_Copy(rot, lnode + 0x58U);
        rot[12] = rot[13] = rot[14] = 0.0f;
        CL_Vec3_TransformPoint4x3(cand_dirs[count], rot,
                                  reinterpret_cast<const float*>(l + 0x14U));
      }
      CL_Vec3_ScaleRaw(cand_dirs[count], cand_dirs[count], -1.0f);
      ++count;
    }
    cur_h = rd_u32(l, 0U);
    ++total;
  }

  const int32_t disable_cnt = (total > 3) ? total : 4;
  for (int32_t i = 0; i < disable_cnt && i < 8; ++i) {
    CL_D3D_LightEnable(i, 0U);
  }
  int32_t active = 0;
  for (int32_t pass = 0; pass < count && active < 3; ++pass) {
    float best_w = 0.0f;
    int32_t best_i = -1;
    for (int32_t i = 0; i < count; ++i) {
      if (!used[i] && weights[i] > best_w) { // 0x543a44: test %al,%al; jne 0x543a57
        best_w = weights[i];
        best_i = i;
      }
    }
    if (best_w <= 0.0f || best_i < 0) break;
    used[best_i] = 1U;
    if (CL_D3D_SetLightFromScene(candidates[best_i], active, world_pos) != 0U) {
      if (out_dirs) {
        CL_Vec3_Copy(reinterpret_cast<uint32_t*>(out_dirs + active * 4),
                     reinterpret_cast<const uint32_t*>(cand_dirs[best_i]));
      }
      if (out_cols) {
        CL_Vec3_Copy(reinterpret_cast<uint32_t*>(out_cols + active * 4),
                     reinterpret_cast<const uint32_t*>(cand_cols[best_i]));
      }
      ++active;
    }
  }
  CL_D3D_LightEnable(active, 0U);
  return 1U;
}

// 0x00547540 FUN_00547540 (CL_SceneMeshObj_Render)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_SceneMeshObj_Render(void* mesh_obj) {
  uint8_t* mo = static_cast<uint8_t*>(mesh_obj);
  uint8_t* tmpl = cl_ptr32_decode<uint8_t>(rd_u32(mo, 4U));
  uint8_t* scene_model = cl_ptr32_decode<uint8_t>(rd_u32(mo, 8U));
  uint8_t* parent_tmpl = cl_ptr32_decode<uint8_t>(rd_u32(scene_model, 8U));
  uint8_t* cpc_bytes = cl_ptr32_decode<uint8_t>(rd_u32(scene_model, 0x0cU));
  CL_SetActiveCpcBase(cpc_bytes);

  if (CL_SceneMeshObj_IsVisible(mo) == 0U) return;

  uint32_t fog_mode = 0U;
  CL_SceneMeshObj_CullAABB(mo, tmpl, &fog_mode);
  if (rd_u32(mo, 0xe0U) != 0U) return;

  const uint8_t* src_mesh = cl_ptr32_decode<uint8_t>(rd_u32(mo, 0xecU));
  uint32_t bump_en = src_mesh ? (rd_u32(src_mesh, 0x20U) & CL_GLOBAL_VAR(uint32_t, g_D3DShaderCapMode, 0x00b4dd18)) : 0U;
  if (bump_en != 0U) {
    bump_en = rd_u32(parent_tmpl, 0x2cU);
  }

  void* mat_arr = CL_Cpc_RelocPtr(cpc_bytes, rd_u32(cpc_bytes, 0x30U));
  void* tex_entries = CL_Cpc_RelocPtr(cpc_bytes, rd_u32(cpc_bytes, 0x38U));
  void* curves_base = CL_Cpc_RelocPtr(cpc_bytes, rd_u32(cpc_bytes, 0x10U));

  if (rd_i32(scene_model, 0x144U) == 0) {
    const uint32_t n_mats = rd_u32(cpc_bytes, 0x34U);
    const uint32_t* mat_times = cl_ptr32_decode<uint32_t>(rd_u32(scene_model, 0x128U));
    for (uint32_t mi = 0; mi < n_mats && mat_arr && tex_entries; ++mi) {
      uint8_t* mat = static_cast<uint8_t*>(mat_arr) + static_cast<size_t>(mi) * 0x2a4U;
      const int32_t n_slots = rd_i32(mat, 0x2a0U);
      const float t_val = mat_times ? rd_f32(mat_times, static_cast<size_t>(mi) * 4U) : 0.0f;
      const int32_t frame_off = static_cast<int32_t>(t_val);
      for (int32_t si = 0; si < n_slots; ++si) {
        const int32_t tex_idx = rd_i32(mat, 0xecU + static_cast<size_t>(si) * 0x38U);
        if (tex_idx >= 0) {
          CL_Material_StepTexAnimFrame(static_cast<uint8_t*>(tex_entries) + static_cast<size_t>(tex_idx) * 0x194U, frame_off);
        }
      }
    }
    CL_Scene_UpdateMaterialAnim(
        cl_ptr32_decode<void>(rd_u32(scene_model, 0x130U)),
        mat_arr,
        static_cast<int32_t>(n_mats),
        curves_base,
        mat_times);
    if (bump_en != 0U && rd_u32(scene_model, 4U) != 0U) {
      const uint8_t* mroot = cl_ptr32_decode<uint8_t>(rd_u32(scene_model, 4U));
      CL_Scene_SetupActiveLights(
          reinterpret_cast<float*>(scene_model + 0x10U),
          reinterpret_cast<const float*>(scene_model + 0x50U),
          reinterpret_cast<const float*>(mroot + 0x88U),
          0.0f);
    }
    wr_i32(scene_model, 0x144U, 1);
  }

  CL_Mat4_Copy(mo + 0x5cU, scene_model + 0x10U);

  uint32_t track_ptrs32[8]{};
  float track_weights[8]{};
  const int32_t n_blends = CL_SceneMeshObj_GatherBlendTracks(mo, track_ptrs32, track_weights);

  uint32_t pal32 = 0U;
  const int32_t n_bones = CL_SceneMeshObj_BuildBonePalette(mo, &pal32);
  float* pal_ptr = cl_ptr32_decode<float>(pal32);

  if (n_bones > 0 && pal_ptr) {
    void* dev = get_d3d_dev();
    const float* mat_anim = cl_ptr32_decode<float>(rd_u32(scene_model, 0x130U));
    const void* tex_cache_ptrs = CL_Cpc_RelocPtr(nullptr, rd_u32(parent_tmpl, 0x38U));
    const float alpha = rd_f32(mo, 0x18U);
    const uint32_t vis_flags = rd_u32(scene_model, 0xe0U);
    float bone_tmp[64 * 16];

    void* dev_arg = dev ? dev : &pal32; // preserve dispatch even on offline/headless tests

    const int32_t n_split1 = rd_i32(mo, 0xfcU);
    uint8_t* split1 = cl_ptr32_decode<uint8_t>(rd_u32(mo, 0xf8U));
    uint8_t* sm1_arr = static_cast<uint8_t*>(CL_Cpc_RelocPtr(cpc_bytes, rd_u32(tmpl, 0x150U)));
    for (int32_t si = 0; si < n_split1 && split1 && sm1_arr; ++si) {
      uint8_t* pg = split1 + static_cast<size_t>(si) * 8U;
      if (rd_i32(pg, 4U) > 0) {
        const uint8_t* sm = sm1_arr + static_cast<size_t>(si) * 0xfcU;
        const int32_t nb = rd_i32(sm, 0xd4U);
        for (int32_t bi = 0; bi < nb && bi < 64; ++bi) {
          const int32_t pal_idx = rd_i32(sm, 0xc4U + static_cast<size_t>(bi) * 4U) + 1;
          memcpy(bone_tmp + bi * 16, pal_ptr + static_cast<size_t>(pal_idx) * 16U, 64U);
        }
        CL_Scene_DrawPrimGroup(
            dev_arg, pg, src_mesh, mat_arr, mat_anim, tex_entries, tex_cache_ptrs,
            bone_tmp, nb, track_ptrs32, track_weights, n_blends, alpha, bump_en, fog_mode, 0U);
      }
    }

    const int32_t n_split2 = rd_i32(mo, 0x104U);
    uint8_t* split2 = cl_ptr32_decode<uint8_t>(rd_u32(mo, 0x100U));
    uint8_t* sm2_arr = static_cast<uint8_t*>(CL_Cpc_RelocPtr(cpc_bytes, rd_u32(tmpl, 0x158U)));
    for (int32_t si = 0; si < n_split2 && split2 && sm2_arr; ++si) {
      uint8_t* pg = split2 + static_cast<size_t>(si) * 8U;
      if (rd_i32(pg, 4U) > 0) {
        const uint8_t* sm2 = sm2_arr + static_cast<size_t>(si) * 0x30U;
        const int32_t nb = rd_i32(sm2, 0x10U);
        for (int32_t bi = 0; bi < nb && bi < 64; ++bi) {
          const int32_t pal_idx = rd_i32(sm2, static_cast<size_t>(bi) * 4U) + 1;
          memcpy(bone_tmp + bi * 16, pal_ptr + static_cast<size_t>(pal_idx) * 16U, 64U);
        }
        CL_Scene_DrawPrimGroup(
            dev_arg, pg, src_mesh, mat_arr, mat_anim, tex_entries, tex_cache_ptrs,
            bone_tmp, nb, track_ptrs32, track_weights, n_blends, alpha, bump_en, fog_mode, 0U);
      }
    }

    if (rd_i32(mo, 0xf4U) > 0) {
      CL_Scene_DrawPrimGroup(
          dev_arg, mo + 0xf0U, src_mesh, mat_arr, mat_anim, tex_entries, tex_cache_ptrs,
          pal_ptr, n_bones, track_ptrs32, track_weights, n_blends, alpha, bump_en, fog_mode, 0U);
    }
    (void)vis_flags;
  }

  if (pal_ptr) {
    free(pal_ptr);
  }
}

// 0x00546ba0 FUN_00546ba0 (CL_Scene_RenderModel)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Scene_RenderModel(void* scene_model) {
  uint8_t* sm = static_cast<uint8_t*>(scene_model);
  if (rd_i32(sm, 0xb0U) != 0 || rd_u32(sm, 4U) == 0U) return;

  d3d_dev_set_transform(2U, CL_GLOBAL_PTR(float, g_ViewMat, 0x01b4e294));
  d3d_dev_set_transform(3U, CL_GLOBAL_PTR(float, g_ViewProjOnlyMat, 0x01b4e590));

  float* amb = CL_GLOBAL_PTR(float, g_SceneAmbientColor, 0x01b774bc);
  CL_Vec3_Add(amb, CL_GLOBAL_PTR(float, g_SceneAmbientBase, 0x01b4e580), reinterpret_cast<const float*>(sm + 0xa0U));
  if (amb[0] < 1.0f || amb[1] < 1.0f || amb[2] < 1.0f) {
    CL_GLOBAL_VAR(int32_t, g_SceneAmbientIsWhite, 0x01b774b8) = 0;
  } else {
    CL_GLOBAL_VAR(int32_t, g_SceneAmbientIsWhite, 0x01b774b8) = 1;
  }
  CL_Vec3_Clamp(amb, amb, 0.0f, 1.0f);

  wr_i32(sm, 0x144U, 0);
  const int32_t mesh_cnt = rd_i32(sm, 0x10cU);
  const uint32_t* meshes = cl_ptr32_decode<uint32_t>(rd_u32(sm, 0x108U));
  for (int32_t i = 0; i < mesh_cnt && meshes; ++i) {
    uint8_t* mo = cl_ptr32_decode<uint8_t>(meshes[i]);
    if (rd_f32(mo, 0x18U) < 0.999f) {
      CL_SceneMeshObj_Render(mo);
    } else {
      wr_u32(mo, 0xe0U, rd_u32(mo, 0xe0U) | 4U);
    }
  }
}

// ============================================================================
// Skeletal .CPC Bone Node & Hermite Motion Engine (0x004ee210..0x004f1e60)
// ============================================================================

// 0x004ef450 FUN_004ef450 (CL_MemTrack_FindFreeSlot)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t* CL_CDECL CL_MemTrack_FindFreeSlot(void) {
  auto* pool = CL_GLOBAL_PTR(cl_globals::CLVfsPoolNode, g_VfsNodePool, 0x00a69530);
  for (int32_t i = 0; i < 4999; ++i) {
    if (pool[i].buf == 0U) {
      return reinterpret_cast<uint32_t*>(&pool[i]);
    }
  }
  return nullptr;
}

// 0x004ef540 FUN_004ef540 (CL_Mem_AllocZeroTracked)
// @verified: emu_ab
// @vita: yes
extern "C" void* CL_CDECL CL_Mem_AllocZeroTracked(uint32_t size, int32_t bucket) {
  if (size == 0U) return nullptr; // 0x004ef545..0x004ef54c
  if (CL_PORT_GUARD(bucket < 0 || bucket >= 4, "tracked allocation bucket outside port storage")) return nullptr;
  // 0x004ef564/0x004ef56b: original explicitly zeroes every allocated byte.
  void* mem = calloc(1U, size);
#ifdef CL_HOST_TEST
  extern void CL_CDECL CL_VfsPool_TrackHostAlloc(void* ptr, uint32_t size, int32_t bucket);
  CL_VfsPool_TrackHostAlloc(mem, size, bucket);
#endif
  auto* slot = reinterpret_cast<cl_globals::CLVfsPoolNode*>(CL_MemTrack_FindFreeSlot());
  if (slot) {
    uintptr_t* heads = CL_GLOBAL_PTR(uintptr_t, g_VfsListHeads, 0x00a69520);
    slot->buf = reinterpret_cast<uintptr_t>(mem);
    slot->next = heads[bucket];
    heads[bucket] = reinterpret_cast<uintptr_t>(slot);
  }
  return mem;
}

// 0x004ef5b0 FUN_004ef5b0 (CL_Mem_FreeTracked)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Mem_FreeTracked(void* ptr, int32_t bucket) {
  if (!ptr || bucket < 0 || bucket >= 4) return; // 0x4ef5b5: test %esi,%esi; je 0x4ef628
  const uintptr_t target = reinterpret_cast<uintptr_t>(ptr);
#ifdef CL_HOST_TEST
  extern void CL_CDECL CL_VfsPool_TrackHostFree(void* ptr, int32_t bucket);
  CL_VfsPool_TrackHostFree(ptr, bucket);
#endif
  free(ptr);
  uintptr_t* heads = CL_GLOBAL_PTR(uintptr_t, g_VfsListHeads, 0x00a69520);
  auto* prev = reinterpret_cast<cl_globals::CLVfsPoolNode*>(heads[bucket]);
  if (!prev) return; // 0x4ef5cd: test %edx,%edx; je 0x4ef628
  auto* next = reinterpret_cast<cl_globals::CLVfsPoolNode*>(prev->next);
  if (prev->buf == target) {
    prev->buf = 0U;
    if (next) {
      heads[bucket] = reinterpret_cast<uintptr_t>(next);
    }
    prev->next = 0U;
    return;
  }
  while (next && next->buf != target) {
    auto* nn = reinterpret_cast<cl_globals::CLVfsPoolNode*>(next->next);
    if (!nn || nn == next) return; // 0x4ef601: test %ecx,%ecx; je 0x4ef628
    prev = next;
    next = nn;
  }
  if (next && next->buf == target) {
    next->buf = 0U;
    if (next->next != 0U) {
      prev->next = next->next;
      next->next = 0U;
    }
  }
}

// 0x004ef630 FUN_004ef630 (CL_BoneNode_Alloc)
// @verified: emu_ab
// @vita: yes
extern "C" void* CL_CDECL CL_BoneNode_Alloc(void) {
  void* node = CL_Mem_AllocZeroTracked(0x988U, 1);
  if (node) {
    memset(node, 0, 0x988U);
  }
  return node;
}

// 0x004ee210 FUN_004ee210 (CL_Cpc_BuildSkeletonNodes)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_Cpc_BuildSkeletonNodes(uint32_t* bone_ptr32_arr, const void* skel_hdr) {
  const int32_t n_bones = rd_i32(skel_hdr, 0U);
  if (n_bones <= 0) return n_bones;

  for (int32_t i = 0; i < n_bones; ++i) {
    void* bn = cl_ptr32_decode<void>(bone_ptr32_arr[i]);
    if (!bn) { // 0x4ee238: cmp %ebx,(%esi); jne 0x4ee247
      bn = CL_BoneNode_Alloc();
      bone_ptr32_arr[i] = cl_ptr32_encode(bn);
    }
    if (bn) {
      memset(bn, 0, 0x988U);
      static_cast<uint8_t*>(bn)[0x980] = 0U;
      wr_f32(bn, 0x2cU, 1.0f);
      wr_f32(bn, 0x1cU, 1.0f);
      wr_f32(bn, 0x30U, 1.0f);
      wr_f32(bn, 0x34U, 1.0f);
      wr_f32(bn, 0x38U, 1.0f);
      wr_f32(bn, 0x3cU, 1.0f);
    }
  }

  const uint8_t* desc = static_cast<const uint8_t*>(skel_hdr) + 0x10U;
  for (int32_t i = 0; i < n_bones; ++i) {
    uint8_t* bn = cl_ptr32_decode<uint8_t>(bone_ptr32_arr[i]);
    if (bn) {
      if (desc[1] != 0xffU) {
        wr_u32(bn, 0U, bone_ptr32_arr[desc[1]]);
        if (desc[4] != 0xffU) {
          wr_u32(bn, 0x1d8U, bone_ptr32_arr[desc[4]]);
        }
      }
      if (desc[2] != 0xffU) {
        wr_u32(bn, 4U, bone_ptr32_arr[desc[2]]);
      }
      if (desc[3] != 0xffU) {
        wr_u32(bn, 8U, bone_ptr32_arr[desc[3]]);
      }
      if (desc[5] != 0xffU) {
        wr_u32(bn, 0x0cU, bone_ptr32_arr[desc[5]]);
      }
      bn[0x980] = desc[6];
      CL_Vec4_Copy(bn + 0x8c8U, desc + 0x10U);
      if (desc[6] == 0xffU) {
        CL_Vec4_Copy(bn + 0x20U, desc + 0x10U);
      }
    }
    desc += 0x20U;
  }
  return n_bones;
}

// 0x004efa60 FUN_004efa60 (CL_BoneNode_ResetChannel)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_BoneNode_ResetChannel(void* ch) {
  uint8_t* p = static_cast<uint8_t*>(ch);
  wr_u16(p, 0U, 0xffffU);
  wr_u16(p, 4U, 0U);
  wr_u32(p, 8U, 0U);
  wr_u16(p, 12U, 0U);
  wr_u16(p, 2U, 0U);
  p[0x0e] = 0U;
  p[0x0f] = 2U;
  p[0x14] = 0U;
  wr_u32(p, 0x18U, 0U);
  wr_u32(p, 0x1cU, 0U);
}

// 0x004efa90 FUN_004efa90 (CL_BoneNode_InitZero3)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_BoneNode_InitZero3(void* v3) {
  memset(v3, 0, 12U);
}

// 0x004efab0 FUN_004efab0 (CL_BoneNode_InitRestTRS)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_BoneNode_InitRestTRS(void* trs) {
  uint32_t* p = static_cast<uint32_t*>(trs);
  p[0] = 0U; p[1] = 0U; p[2] = 0U; p[3] = 0U;
  p[5] = 0U; p[6] = 0U; p[7] = 0U; p[8] = 0x3f800000U;
  p[9] = 0U; p[10] = 0U; p[11] = 0U; p[12] = 0x3f800000U;
  p[13] = 0x3f800000U; p[14] = 0x3f800000U; p[15] = 0x3f800000U; p[16] = 0x3f800000U;
  p[0x11] = 0U; p[0x12] = 0U; p[0x13] = 0U; p[0x14] = 0x3f800000U;
  p[0x15] = 0U; p[0x16] = 0U; p[0x17] = 0U; p[0x18] = 0x3f800000U;
  p[0x19] = 0x3f800000U; p[0x1a] = 0x3f800000U; p[0x1b] = 0x3f800000U; p[0x1c] = 0x3f800000U;
  p[0x1d] = 0U; p[0x1e] = 0U; p[0x1f] = 0U; p[0x20] = 0x3f800000U;
  reinterpret_cast<uint8_t*>(p)[0x94] = 0U;
}

// 0x004ef990 FUN_004ef990 (CL_Skeleton_ResetAll)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Skeleton_ResetAll(uint32_t* skel_block) {
  uint8_t* blk = reinterpret_cast<uint8_t*>(skel_block);
  blk[0x432] = 0U;
  wr_u16(blk, 0x430U, 100U);
  blk[0x43b] = 0U;
  const uint8_t n_ch = blk[0x433];
  for (int32_t i = 0; i < static_cast<int32_t>(n_ch); ++i) {
    CL_BoneNode_ResetChannel(blk + 0x3c0U + static_cast<size_t>(i) * 0x30U);
  }
  const uint32_t n_bones = blk[0x438];
  for (uint32_t i = 0; i < n_bones; ++i) {
    CL_BoneNode_InitZero3(blk + 0xc0U + static_cast<size_t>(i) * 0x10U);
    uint8_t* bn = cl_ptr32_decode<uint8_t>(skel_block[i]);
    if (bn) {
      CL_BoneNode_InitRestTRS(bn + 0x8e8U);
    }
  }
  uint32_t* aux = skel_block + 0x30U;
  for (uint32_t i = 0; i < n_bones; ++i) {
    uint8_t* bn = cl_ptr32_decode<uint8_t>(skel_block[i]);
    if (bn) {
      wr_u32(bn, 0x8e8U, cl_ptr32_encode(aux + static_cast<size_t>(i) * 4U));
    }
  }
  for (uint32_t i = 0; i < n_bones; ++i) {
    uint8_t* bn = cl_ptr32_decode<uint8_t>(skel_block[i]);
    if (bn) {
      uint8_t* mir = cl_ptr32_decode<uint8_t>(rd_u32(bn, 0x0cU));
      if (mir) {
        wr_u32(bn, 0x8ecU, rd_u32(mir, 0x8e8U));
      }
    }
  }
}

// 0x004ef750 FUN_004ef750 (CL_Cpc_FindKeyframe)
// @verified: emu_ab
// @vita: yes
extern "C" void* CL_CDECL CL_Cpc_FindKeyframe(
    void* cur_kf, float time_f, const uint32_t* kf_hdr32, int32_t ch) {
  if (ch < 0 || ch >= 2) return cur_kf;
  const uint16_t* cnt_tbl = cl_ptr32_decode<uint16_t>(kf_hdr32[0]);
  uint8_t* base_arr = cl_ptr32_decode<uint8_t>(kf_hdr32[ch + 1]);
  const uint32_t max_k = cnt_tbl[ch];
  uint8_t* p = static_cast<uint8_t*>(cur_kf);
  const intptr_t diff = p - base_arr;
  uint32_t idx = static_cast<uint32_t>(diff >> 6) + 1U;
  if (max_k <= idx) return p;
  if (time_f < rd_f32(p, 0x0cU)) return p;
  while (idx <= max_k && rd_f32(p, 0x0cU) <= time_f) {
    p += 0x40U;
    ++idx;
  }
  return p - 0x40U;
}

// 0x004f0c20 FUN_004f0c20 (CL_Cpc_EnableLayer)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Cpc_EnableLayer(void* skel_block, uint32_t layer) {
  static_cast<uint8_t*>(skel_block)[(layer & 0xffU) * 0x30U + 0x3ceU] = 1U;
}

// 0x004f0c40 FUN_004f0c40 (CL_Cpc_DisableLayer)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Cpc_DisableLayer(void* skel_block, uint32_t layer) {
  uint8_t* slot = static_cast<uint8_t*>(skel_block) + (layer & 0xffU) * 0x30U;
  slot[0x3ce] = 0U;
  wr_u16(slot, 0x3c4U, 0xffffU);
  return 1U;
}

// 0x004f1620 FUN_004f1620 (CL_Cpc_EvalLayerKeyframes)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Cpc_EvalLayerKeyframes(uint32_t* skel_block, int8_t layer) {
  const uint8_t* blk = reinterpret_cast<const uint8_t*>(skel_block);
  const uint32_t n_bones = blk[0x438];
  for (uint32_t i = 0; i < n_bones; ++i) {
    uint8_t* bn = cl_ptr32_decode<uint8_t>(skel_block[i]);
    if (static_cast<int8_t>(bn[0x980]) != layer) continue;
    const int8_t active_slot = static_cast<int8_t>(bn[0x97c]);
    const uint32_t* slot_ptr32 = cl_ptr32_decode<uint32_t>(rd_u32(bn, 0x8e8U + static_cast<size_t>(active_slot) * 4U));
    const uint16_t* cnt_tbl = cl_ptr32_decode<uint16_t>(slot_ptr32[0]);

    const float time_f = rd_f32(blk, static_cast<size_t>(static_cast<uint8_t>(bn[0x980])) * 0x30U + 0x3c8U);
    for (int ch = 0; ch < 2; ++ch) {
      if (cnt_tbl[ch] == 0U) continue;
      const uint8_t* kf = cl_ptr32_decode<uint8_t>(rd_u32(bn, 0x8f0U + static_cast<size_t>(ch) * 4U));
      const float t0 = rd_f32(kf, 0x0cU);
      const float t1 = rd_f32(kf, 0x4cU);
      const float u = (fabsf(t1 - t0) > 1e-12f) ? ((time_f - t0) / (t1 - t0)) : 0.0f;
      float* out_v = reinterpret_cast<float*>(bn + 0x8fcU + static_cast<size_t>(ch) * 0x10U);
      out_v[0] = u * u * u;
      out_v[1] = u * u;
      out_v[2] = u;
      out_v[3] = 1.0f;
      CL_Vec3_TransformCoordMatFirst(out_v, reinterpret_cast<const float*>(kf), out_v);
    }
  }
}

// 0x004f1730 FUN_004f1730 (CL_Cpc_EvalAllKeyframes)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Cpc_EvalAllKeyframes(uint32_t* skel_block) {
  const uint8_t* blk = reinterpret_cast<const uint8_t*>(skel_block);
  const uint32_t n_bones = blk[0x438];
  for (uint32_t i = 0; i < n_bones; ++i) {
    uint8_t* bn = cl_ptr32_decode<uint8_t>(skel_block[i]);
    if (bn[0x980] == 0xffU) continue;
    const int8_t active_slot = static_cast<int8_t>(bn[0x97c]);
    const uint32_t* slot_ptr32 = cl_ptr32_decode<uint32_t>(rd_u32(bn, 0x8e8U + static_cast<size_t>(active_slot) * 4U));
    const uint16_t* cnt_tbl = cl_ptr32_decode<uint16_t>(slot_ptr32[0]);

    const float time_f = rd_f32(blk, static_cast<size_t>(bn[0x980]) * 0x30U + 0x3c8U);
    for (int ch = 0; ch < 2; ++ch) {
      if (cnt_tbl[ch] == 0U) continue;
      const uint8_t* kf = cl_ptr32_decode<uint8_t>(rd_u32(bn, 0x8f0U + static_cast<size_t>(ch) * 4U));
      const float t0 = rd_f32(kf, 0x0cU);
      const float t1 = rd_f32(kf, 0x4cU);
      const float u = (fabsf(t1 - t0) > 1e-12f) ? ((time_f - t0) / (t1 - t0)) : 0.0f;
      float* out_v = reinterpret_cast<float*>(bn + 0x8fcU + static_cast<size_t>(ch) * 0x10U);
      out_v[0] = u * u * u;
      out_v[1] = u * u;
      out_v[2] = u;
      out_v[3] = 1.0f;
      CL_Vec3_TransformCoordMatFirst(out_v, reinterpret_cast<const float*>(kf), out_v);
    }
  }
}

// 0x004f0d00 FUN_004f0d00 (CL_Cpc_EvalTrackQuaternion)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t CL_CDECL CL_Cpc_EvalTrackQuaternion(void* actor_obj, uint32_t layer) {
  uint8_t* act = static_cast<uint8_t*>(actor_obj);
  uint32_t* bones32 = reinterpret_cast<uint32_t*>(act + 0x2e4U);
  const float mirror_sign = (act[0x1e13] != 0U) ? -1.0f : 1.0f;

  uint8_t* b0 = cl_ptr32_decode<uint8_t>(bones32[0]);
  if (b0 && b0[0x980] == static_cast<uint8_t>(layer)) {
    wr_f32(b0, 0x8fcU, rd_f32(b0, 0x8fcU) * mirror_sign);
    wr_f32(b0, 0x910U, rd_f32(b0, 0x910U) * mirror_sign);
    wr_f32(b0, 0x914U, rd_f32(b0, 0x914U) * mirror_sign);

    float m_euler[16];
    CL_Mat4_Identity(m_euler);
    CL_Mat4_ApplyEulerYXZ(m_euler, m_euler, reinterpret_cast<const float*>(act + 0x740U));
    float root_off[4]{};
    CL_Vec3_TransformCoord(root_off, reinterpret_cast<const float*>(b0 + 0x8fcU), m_euler);
    float pos4[4] = {
      rd_f32(act, 0x750U) + root_off[0],
      rd_f32(act, 0x754U) + root_off[1],
      rd_f32(act, 0x758U) + root_off[2],
      1.0f
    };
    memcpy(act + 0x750U, pos4, 16U);

    CL_Vec4_Copy(b0 + 0x10U, b0 + 0x90cU);
    CL_Vec4_Mul(reinterpret_cast<float*>(b0 + 0x30U),
                reinterpret_cast<const float*>(b0 + 0x91cU),
                reinterpret_cast<const float*>(b0 + 0x8d8U));
  }

  const int32_t n_bones = static_cast<int32_t>(act[0x71c]);
  for (int32_t i = 1; i < n_bones; ++i) {
    uint8_t* bi = cl_ptr32_decode<uint8_t>(bones32[i]);
    if (bi[0x980] != static_cast<uint8_t>(layer)) continue;
    CL_Vec4_Add(reinterpret_cast<float*>(bi + 0x20U),
                reinterpret_cast<const float*>(bi + 0x8fcU),
                reinterpret_cast<const float*>(bi + 0x8c8U));
    wr_f32(bi, 0x2cU, 1.0f);
    CL_Vec4_Copy(bi + 0x10U, bi + 0x90cU);
    CL_Vec4_Mul(reinterpret_cast<float*>(bi + 0x30U),
                reinterpret_cast<const float*>(bi + 0x91cU),
                reinterpret_cast<const float*>(bi + 0x8d8U));
  }
  return 1U;
}

// 0x004f0eb0 FUN_004f0eb0 (CL_Cpc_EvalTrackEuler)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t CL_CDECL CL_Cpc_EvalTrackEuler(void* actor_obj, uint32_t layer) {
  uint8_t* act = static_cast<uint8_t*>(actor_obj);
  uint32_t* bones32 = reinterpret_cast<uint32_t*>(act + 0x2e4U);
  const uint32_t idx = layer & 0xffU;
  const int8_t blend_mode = static_cast<int8_t>(act[idx * 0x30U + 0x6b3U]);
  const float w_in = rd_f32(act, 0x2e4U + idx * 0x30U + 0x3dcU);
  const float half_pi = 1.57079637f;
  const float pi = 3.14159274f;
  float w = 0.0f;
  switch (blend_mode) {
    case 1: w = sinf(w_in * half_pi - half_pi) + 1.0f; break;
    case 2: w = cosf(half_pi - w_in * half_pi); break;
    case 3: w = (cosf(pi - w_in * pi) + 1.0f) * 0.5f; break;
    case 4:
    case 0:
    case 5: w = w_in; break;
    default: break;
  }

  const float mirror_sign = (act[0x1e13] != 0U) ? -1.0f : 1.0f;
  uint8_t* b0 = cl_ptr32_decode<uint8_t>(bones32[0]);
  if (b0 && b0[0x980] == static_cast<uint8_t>(layer)) {
    wr_f32(b0, 0x8fcU, rd_f32(b0, 0x8fcU) * mirror_sign);
    wr_f32(b0, 0x910U, rd_f32(b0, 0x910U) * mirror_sign);
    wr_f32(b0, 0x914U, rd_f32(b0, 0x914U) * mirror_sign);

    float m_euler[16];
    CL_Mat4_Identity(m_euler);
    CL_Mat4_ApplyEulerYXZ(m_euler, m_euler, reinterpret_cast<const float*>(act + 0x740U));
    float root_off[4]{};
    CL_Vec3_TransformCoord(root_off, reinterpret_cast<const float*>(b0 + 0x8fcU), m_euler);
    float pos4[4] = {
      rd_f32(act, 0x750U) + root_off[0],
      rd_f32(act, 0x754U) + root_off[1],
      rd_f32(act, 0x758U) + root_off[2],
      1.0f
    };
    memcpy(act + 0x750U, pos4, 16U);
    CL_Vec4_Copy(b0 + 0x10U, b0 + 0x90cU);
    CL_Vec4_Mul(reinterpret_cast<float*>(b0 + 0x30U),
                reinterpret_cast<const float*>(b0 + 0x91cU),
                reinterpret_cast<const float*>(b0 + 0x8d8U));
  }

  const int32_t n_bones = static_cast<int32_t>(act[0x71c]);
  for (int32_t i = 1; i < n_bones; ++i) {
    uint8_t* bi = cl_ptr32_decode<uint8_t>(bones32[i]);
    if (bi[0x980] != static_cast<uint8_t>(layer)) continue;

    float dpos[4], drot[4];
    CL_Vec4_Sub(dpos, reinterpret_cast<const float*>(bi + 0x8fcU), reinterpret_cast<const float*>(bi + 0x92cU));
    CL_Vec4_Scale(dpos, dpos, w);
    CL_Vec4_Add(dpos, dpos, reinterpret_cast<const float*>(bi + 0x92cU));
    CL_Vec4_Add(reinterpret_cast<float*>(bi + 0x20U), dpos, reinterpret_cast<const float*>(bi + 0x8c8U));
    wr_f32(bi, 0x2cU, 1.0f);

    CL_Vec4_Sub(drot, reinterpret_cast<const float*>(bi + 0x90cU), reinterpret_cast<const float*>(bi + 0x93cU));
    CL_Vec4_Scale(drot, drot, w);
    CL_Vec4_Add(reinterpret_cast<float*>(bi + 0x10U), drot, reinterpret_cast<const float*>(bi + 0x93cU));

    CL_Vec4_Mul(reinterpret_cast<float*>(bi + 0x30U),
                reinterpret_cast<const float*>(bi + 0x91cU),
                reinterpret_cast<const float*>(bi + 0x8d8U));
  }
  return 1U;
}

// 0x004f0cc0 FUN_004f0cc0 (CL_Cpc_EvalLayerPose)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Cpc_EvalLayerPose(void* actor_obj, uint32_t layer) {
  uint8_t* act = static_cast<uint8_t*>(actor_obj);
  CL_Cpc_EvalLayerKeyframes(reinterpret_cast<uint32_t*>(act + 0x2e4U), static_cast<int8_t>(layer));
  const int8_t fn_idx = static_cast<int8_t>(act[static_cast<size_t>(layer & 0xffU) * 0x30U + 0x6b8U]);
  if (fn_idx == 0) CL_Cpc_EvalTrackQuaternion(actor_obj, layer);
  else if (fn_idx == 1) CL_Cpc_EvalTrackEuler(actor_obj, layer);
  return 0U;
}

// 0x004f0c70 FUN_004f0c70 (CL_Cpc_EvalTrackPose)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Cpc_EvalTrackPose(void* actor_obj) {
  uint8_t* act = static_cast<uint8_t*>(actor_obj);
  CL_Cpc_EvalAllKeyframes(reinterpret_cast<uint32_t*>(act + 0x2e4U));
  const uint8_t n_layers = act[0x717];
  for (uint8_t i = 0; i < n_layers; ++i) {
    const int8_t fn_idx = static_cast<int8_t>(act[0x6b8U + static_cast<size_t>(i) * 0x30U]);
    if (fn_idx == 0) CL_Cpc_EvalTrackQuaternion(actor_obj, i);
    else if (fn_idx == 1) CL_Cpc_EvalTrackEuler(actor_obj, i);
  }
  return 0U;
}

extern "C" void CL_CDECL CL_Hitbox_EnableAtkSlot(void* actor_obj, const uint32_t* entry, int32_t slot, int32_t has_trail);
extern "C" void CL_CDECL CL_Hitbox_DisableAtkSlot(void* actor_obj, int32_t slot);
extern "C" void CL_CDECL CL_Hitbox_EnableHurtSlot(void* actor_obj, const uint32_t* entry, int32_t slot);
extern "C" void CL_CDECL CL_Hitbox_DisableHurtSlot(void* actor_obj, int32_t slot);

// 0x004f08d0 FUN_004f08d0 (CL_Cpc_StepMotionTime)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Cpc_StepMotionTime(
    void* actor_obj, uint8_t layer, float delta, int8_t mode) {
  uint8_t* act = static_cast<uint8_t*>(actor_obj);
  const size_t loff = static_cast<size_t>(layer) * 0x30U;
  if (mode == 1) {
    delta += rd_f32(act, 0x2e4U + loff + 0x3c8U);
  } else if (mode == 2) {
    delta += static_cast<float>(static_cast<int32_t>(rd_u16(act, 0x2e4U + loff + 0x3ccU)) - 1);
  }
  wr_f32(act, 0x2e4U + loff + 0x3c8U, delta);
  const int16_t iframe = static_cast<int16_t>(delta);
  wr_u16(act, 0x2e4U + loff + 0x3c4U, static_cast<uint16_t>(iframe));
  if (static_cast<int32_t>(rd_u16(act, 0x2e4U + loff + 0x3ccU)) <= static_cast<int32_t>(iframe)) {
    act[0x2e4U + loff + 0x3ceU] = 0U;
    return 1U;
  }

  const uint8_t n_bones = act[0x71c];
  uint32_t* bones32 = reinterpret_cast<uint32_t*>(act + 0x2e4U);
  for (uint8_t bi = 0; bi < n_bones; ++bi) {
    uint8_t* bn = cl_ptr32_decode<uint8_t>(bones32[bi]);
    if (bn[0x980] != layer) continue;
    const int8_t slot_id = static_cast<int8_t>(bn[0x97c]);
    uint32_t* kf_hdr32 = cl_ptr32_decode<uint32_t>(rd_u32(bn, 0x8e8U + static_cast<size_t>(slot_id) * 4U));
    const uint16_t* cnt_tbl = cl_ptr32_decode<uint16_t>(kf_hdr32[0]);
    for (int32_t ch = 0; ch < 2; ++ch) {
      if (cnt_tbl[ch] != 0U) {
        void* next_kf = CL_Cpc_FindKeyframe(
            cl_ptr32_decode<void>(kf_hdr32[ch + 1]), delta, kf_hdr32, ch);
        wr_u32(bn, 0x8f0U + static_cast<size_t>(ch) * 4U, cl_ptr32_encode(next_kf));
      }
    }
  }
  const uint32_t ev_base_h = rd_u32(act, 0x2e4U + loff + 0x3e0U);
  wr_u32(act, 0x2e4U + loff + 0x3e4U, ev_base_h);
  const int32_t base_slot = static_cast<int32_t>(layer) * 4;
  for (int32_t k = 0; k < 4; ++k) {
    CL_Hitbox_DisableHurtSlot(act, base_slot + k);
    CL_Hitbox_DisableAtkSlot(act, base_slot + k);
  }
  const uint8_t* ev = cl_ptr32_decode<uint8_t>(ev_base_h);
  const uint8_t* hb_base = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x73cU));
  if (ev != nullptr) {
    int guard = 0;
    while (guard++ < 64 && static_cast<int32_t>(rd_u16(ev, 0U)) <= static_cast<int32_t>(iframe)) {
      const uint8_t op = ev[2];
      if (op == 1U) {
        uint32_t entry[2];
        entry[0] = hb_base ? cl_ptr32_encode(hb_base + static_cast<size_t>(ev[3]) * 0x20U) : 0U;
        entry[1] = static_cast<uint32_t>(ev[5]) | (static_cast<uint32_t>(ev[6]) << 16U) |
                   (static_cast<uint32_t>(ev[4]) << 24U);
        CL_Hitbox_EnableAtkSlot(act, entry, static_cast<int8_t>(ev[7]), static_cast<int8_t>(ev[8]));
        ev += 0x0cU;
      } else if (op == 2U) {
        CL_Hitbox_DisableAtkSlot(act, static_cast<int8_t>(ev[3]));
        ev += 4U;
      } else if (op == 3U) {
        uint32_t entry[2];
        entry[0] = hb_base ? cl_ptr32_encode(hb_base + static_cast<size_t>(ev[3]) * 0x20U) : 0U;
        entry[1] = static_cast<uint32_t>(ev[5]) | (static_cast<uint32_t>(ev[6]) << 16U) |
                   (static_cast<uint32_t>(ev[4]) << 24U);
        CL_Hitbox_EnableHurtSlot(act, entry, static_cast<int8_t>(ev[7]));
        ev += 0x0cU;
      } else if (op == 4U) {
        CL_Hitbox_DisableHurtSlot(act, static_cast<int8_t>(ev[3]));
        ev += 4U;
      } else if (op == 5U) {
        act[0x1e14] ^= 1U;
        ev += 4U;
      } else if (op == 6U) {
        ev += 8U;
      } else if (op == 7U) {
        act[0x1e27] = 1U;
        wr_u16(act, 0x1dfeU, 0U);
        wr_u16(act, 0x1e00U, rd_u16(ev, 4U));
        ev += 8U;
      } else if (op == 8U) {
        act[0x1e27] = 0U;
        wr_u16(act, 0x1dfeU, 0U);
        const uint8_t* st = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x1e2cU));
        wr_u16(act, 0x1e00U, st ? rd_u16(st, 2U) : 0U);
        ev += 4U;
      } else if (op == 9U) {
        CL_NoOpLog();
        ev += 4U;
      } else {
        break;
      }
      wr_u32(act, 0x2e4U + loff + 0x3e4U, cl_ptr32_encode(ev));
    }
  }
  return 1U;
}

// 0x004f04d0 FUN_004f04d0 (CL_Cpc_SetLayerMotionClip)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Cpc_SetLayerMotionClip(
    void* actor_obj, uint32_t layer, uint32_t motion_id, uint16_t blend_frames) {
  uint8_t* act = static_cast<uint8_t*>(actor_obj);
  uint8_t* skel = act + 0x2e4U;
  const uint32_t bank_idx = (motion_id & 0xffffU) >> 8U;
  const uint32_t clip_idx = motion_id & 0xffU;
  const uint32_t li = layer & 0xffU;
  const uint8_t* bank_tbl = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x704U + static_cast<size_t>(bank_idx) * 4U));
  const uint32_t clip_off = bank_tbl ? rd_u32(bank_tbl, static_cast<size_t>(clip_idx) * 4U) : 0U;
  if (clip_off == 0U) {
    wr_u16(skel, static_cast<size_t>(li) * 0x30U + 0x3c0U, static_cast<uint16_t>(motion_id));
    skel[static_cast<size_t>(li) * 0x30U + 0x3ceU] = 0U;
    act[0x716] |= static_cast<uint8_t>(1U << (li & 0x1fU));
    return 0U;
  }

  const uint8_t* clip = bank_tbl + clip_off;
  wr_u16(skel, static_cast<size_t>(li) * 0x30U + 0x3c0U, static_cast<uint16_t>(motion_id));
  wr_u16(skel, static_cast<size_t>(li) * 0x30U + 0x3ccU, rd_u16(clip, 0U));
  wr_u16(skel, static_cast<size_t>(li) * 0x30U + 0x3c2U, rd_u16(clip, 0U));
  wr_u32(skel, static_cast<size_t>(li) * 0x30U + 0x3d0U, rd_u32(clip, 4U));
  act[0x720] = 1U;
  act[0x716] &= static_cast<uint8_t>(~(1U << (li & 0x1fU)));
  skel[static_cast<size_t>(li) * 0x30U + 0x3d4U] = 1U;
  const float denom = static_cast<float>(blend_frames) * 0.01f * static_cast<float>(rd_i32(clip, 0U));
  const float rate = (denom != 0.0f) ? (1.0f / denom) : 1.0f;
  wr_f32(skel, static_cast<size_t>(li) * 0x30U + 0x3d8U, rate);
  wr_f32(skel, static_cast<size_t>(li) * 0x30U + 0x3dcU,
         static_cast<float>(rd_u16(act, 0x714U)) * 0.01f * rate);

  const uint32_t n_bones = act[0x71c];
  uint32_t* bones32 = reinterpret_cast<uint32_t*>(skel);
  uint32_t cur = 0U;
  for (uint32_t bi = 0; bi < n_bones; ++bi) {
    uint8_t* bn = cl_ptr32_decode<uint8_t>(bones32[bi]);
    if (bn && bn[0x980] == static_cast<uint8_t>(li)) {
      const uint8_t* trk = clip + 0x10U + rd_i32(clip, 0x10U + static_cast<size_t>(cur) * 4U);
      const uint16_t* hdr = reinterpret_cast<const uint16_t*>(trk);
      const uint8_t* kf = trk + 0x10U;
      uint32_t* slot32 = reinterpret_cast<uint32_t*>(act + 0x3a8U + static_cast<size_t>(bi) * 0x10U);
      slot32[-1] = cl_ptr32_encode(trk);
      for (int ch = 0; ch < 2; ++ch) {
        slot32[ch] = cl_ptr32_encode(kf);
        kf += static_cast<size_t>(hdr[ch]) * 0x40U;
      }
      ++cur;
    }
  }
  for (uint32_t bi = 0; bi < n_bones; ++bi) {
    uint8_t* bn = cl_ptr32_decode<uint8_t>(bones32[bi]);
    if (bn && bn[0x980] == static_cast<uint8_t>(li)) {
      if (act[0x1e14] == 0U) {
        CL_Vec4_Copy(bn + 0x92cU, bn + 0x8fcU);
        CL_Vec4_Copy(bn + 0x93cU, bn + 0x90cU);
      } else {
        uint8_t* mir = cl_ptr32_decode<uint8_t>(rd_u32(bn, 0x0cU));
        if (mir) {
          CL_Vec4_Copy(bn + 0x92cU, mir + 0x8fcU);
          CL_Vec4_Copy(bn + 0x93cU, mir + 0x90cU);
          wr_f32(bn, 0x92cU, rd_f32(bn, 0x92cU) * -1.0f);
          wr_f32(bn, 0x940U, rd_f32(bn, 0x940U) * -1.0f);
          wr_f32(bn, 0x944U, rd_f32(bn, 0x944U) * -1.0f);
        }
      }
      wr_f32(bn, 0x8fcU, 0.0f); wr_f32(bn, 0x900U, 0.0f); wr_f32(bn, 0x904U, 0.0f); wr_f32(bn, 0x908U, 1.0f);
      wr_f32(bn, 0x90cU, 0.0f); wr_f32(bn, 0x910U, 0.0f); wr_f32(bn, 0x914U, 0.0f); wr_f32(bn, 0x918U, 1.0f);
      wr_f32(bn, 0x91cU, 0.0f); wr_f32(bn, 0x920U, 0.0f); wr_f32(bn, 0x924U, 0.0f); wr_f32(bn, 0x928U, 1.0f);
    }
  }

  const uint8_t* ev = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x724U + static_cast<size_t>(bank_idx) * 4U));
  if (ev) {
    wr_u32(skel, static_cast<size_t>(li) * 0x30U + 0x3e0U,
           cl_ptr32_encode(ev + rd_i32(ev, static_cast<size_t>(clip_idx) * 4U)));
  }
  const int32_t base_slot = static_cast<int32_t>(li) * 4;
  for (int32_t k = 0; k < 4; ++k) {
    CL_Hitbox_DisableAtkSlot(act, base_slot + k);
    CL_Hitbox_DisableHurtSlot(act, base_slot + k);
  }
  CL_Cpc_StepMotionTime(actor_obj, static_cast<uint8_t>(li), 0.0f, 0);
  CL_Cpc_EnableLayer(skel, li);
  if (act[0x1e14] != 0U) {
    act[0x1e14] = 0U;
    act[0x1e13] ^= 1U;
  }
  return 1U;
}

// 0x004efb60 FUN_004efb60 (CL_Cpc_SetMotionClip)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Cpc_SetMotionClip(void* actor_obj, uint32_t motion_id) {
  uint8_t* act = static_cast<uint8_t*>(actor_obj);
  const uint32_t bank_idx = (motion_id & 0xffffU) >> 8U;
  const uint32_t clip_idx = motion_id & 0xffU;
  const uint8_t* bank_tbl = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x704U + static_cast<size_t>(bank_idx) * 4U));
  const uint32_t clip_off = bank_tbl ? rd_u32(bank_tbl, static_cast<size_t>(clip_idx) * 4U) : 0U;
  if (clip_off == 0U) {
    wr_u16(act, 0x6a4U, static_cast<uint16_t>(motion_id));
    wr_u16(act, 0x6d4U, static_cast<uint16_t>(motion_id + 1U));
    act[0x6b2] = 0U;
    act[0x6e2] = 0U;
    act[0x716] |= 3U;
    return motion_id & 0xff00U;
  }

  const uint8_t* clip0 = bank_tbl + clip_off;
  const uint32_t next_id = (motion_id & 0xffffU) + 1U;
  const uint8_t* bank_tbl1 = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x704U + static_cast<size_t>(next_id >> 8U) * 4U));
  const uint32_t clip_off1 = bank_tbl1 ? rd_u32(bank_tbl1, static_cast<size_t>(next_id & 0xffU) * 4U) : 0U;
  const uint8_t* clip1 = (bank_tbl1 && clip_off1 != 0U) ? (bank_tbl1 + clip_off1) : clip0;

  wr_u16(act, 0x6a4U, static_cast<uint16_t>(motion_id));
  wr_u16(act, 0x6b0U, rd_u16(clip0, 0U));
  wr_u16(act, 0x6a6U, rd_u16(clip0, 0U));
  wr_u32(act, 0x6b4U, rd_u32(clip0, 4U));
  act[0x6b8] = 0U;

  wr_u16(act, 0x6d4U, static_cast<uint16_t>(motion_id + 1U));
  wr_u16(act, 0x6e0U, rd_u16(clip1, 0U));
  wr_u16(act, 0x6d6U, rd_u16(clip1, 0U));
  wr_u32(act, 0x6e4U, rd_u32(clip1, 4U));
  act[0x6e8] = 0U;

  act[0x716] &= 0xfcU;
  act[0x720] = 1U;

  const uint8_t* clips[2] = { clip0, clip1 };
  int32_t curs[2] = { 0, 0 };
  const uint32_t n_bones = act[0x71c];
  uint32_t* bones32 = reinterpret_cast<uint32_t*>(act + 0x2e4U);
  for (uint32_t bi = 0; bi < n_bones; ++bi) {
    uint8_t* bn = cl_ptr32_decode<uint8_t>(bones32[bi]);
    const uint8_t layer = bn[0x980];
    if (layer != 0xffU && layer < 2U) {
      const uint8_t* trk = clips[layer] + rd_i32(clips[layer], static_cast<size_t>(curs[layer]) * 4U + 0x10U) + 0x10U;
      const uint16_t* hdr = reinterpret_cast<const uint16_t*>(trk);
      const uint8_t* kf = trk + 0x10U;
      uint32_t* slot32 = reinterpret_cast<uint32_t*>(act + 0x3a8U + static_cast<size_t>(bi) * 0x10U);
      slot32[-1] = cl_ptr32_encode(trk);
      for (int ch = 0; ch < 2; ++ch) {
        slot32[ch] = cl_ptr32_encode(kf);
        kf += static_cast<size_t>(hdr[ch]) * 0x40U;
      }
      ++curs[layer];
      wr_f32(bn, 0x8fcU, 0.0f); wr_f32(bn, 0x900U, 0.0f); wr_f32(bn, 0x904U, 0.0f); wr_f32(bn, 0x908U, 1.0f);
      wr_f32(bn, 0x90cU, 0.0f); wr_f32(bn, 0x910U, 0.0f); wr_f32(bn, 0x914U, 0.0f); wr_f32(bn, 0x918U, 1.0f);
      wr_f32(bn, 0x91cU, 0.0f); wr_f32(bn, 0x920U, 0.0f); wr_f32(bn, 0x924U, 0.0f); wr_f32(bn, 0x928U, 1.0f);
    }
  }

  const uint8_t* ev0 = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x724U + static_cast<size_t>(bank_idx) * 4U));
  if (ev0) {
    wr_u32(act, 0x6c4U, cl_ptr32_encode(ev0 + rd_i32(ev0, static_cast<size_t>(clip_idx) * 4U)));
  }
  const uint8_t* ev1 = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x724U + static_cast<size_t>(next_id >> 8U) * 4U));
  if (ev1) {
    wr_u32(act, 0x6f4U, cl_ptr32_encode(ev1 + rd_i32(ev1, static_cast<size_t>(next_id & 0xffU) * 4U)));
  }

  CL_Cpc_ClearEventTrackA(actor_obj);
  CL_Cpc_ClearEventTrackB(actor_obj);

  const uint8_t n_layers = act[0x717];
  for (uint8_t li = 0; li < n_layers; ++li) {
    CL_Cpc_StepMotionTime(actor_obj, li, 0.0f, 0);
    CL_Cpc_EnableLayer(act + 0x2e4U, li);
  }
  if (act[0x1e14] != 0U) {
    act[0x1e14] = 0U;
    act[0x1e13] ^= 1U;
  }
  return 1U;
}

// 0x004efb30 FUN_004efb30 (CL_Cpc_SetMotionAndEval)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Cpc_SetMotionAndEval(void* actor_obj, uint32_t motion_id) {
  if (CL_Cpc_SetMotionClip(actor_obj, motion_id) == 1U) {
    CL_Cpc_EvalTrackPose(actor_obj);
    return 1U;
  }
  return 0U;
}

// 0x004f11a0 FUN_004f11a0 (CL_Cpc_AdvanceMotionBlend)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Cpc_AdvanceMotionBlend(void* actor_obj) {
  uint8_t* act = static_cast<uint8_t*>(actor_obj);
  uint32_t* skel_blk = reinterpret_cast<uint32_t*>(act + 0x2e4U);
  if (act[0x720] == 0U) {
    const uint8_t n_layers = act[0x717];
    const float dt = static_cast<float>(rd_u16(act, 0x714U)) * 0.01f;
    for (uint8_t li = 0; li < n_layers; ++li) {
      uint8_t* layer_p = act + 0x6a4U + static_cast<size_t>(li) * 0x30U;
      if (layer_p[0x0e] == 1U) {
        const float cur_t = rd_f32(layer_p, 8U) + dt;
        wr_f32(layer_p, 8U, cur_t);
        const int16_t cur_i = static_cast<int16_t>(cur_t);
        wr_u16(layer_p, 4U, static_cast<uint16_t>(cur_i));
        const uint16_t len_k = rd_u16(layer_p, 0x0cU);
        if (static_cast<float>(len_k) <= cur_t + dt) {
          act[0x716] |= static_cast<uint8_t>(1U << (li & 0x1fU));
        }
        if (static_cast<int32_t>(len_k) <= static_cast<int32_t>(cur_i)) {
          const float back_t = cur_t - dt;
          wr_f32(layer_p, 8U, back_t);
          wr_u16(layer_p, 4U, static_cast<uint16_t>(static_cast<int16_t>(back_t)));
          layer_p[0x0e] = 0U;
          const uint32_t flags = rd_u32(layer_p, 0x10U);
          switch (flags & 0xffffU) {
            case 1U:
              CL_Cpc_StepMotionTime(actor_obj, li, 0.0f, 0);
              CL_Cpc_EnableLayer(skel_blk, li);
              act[0x716] &= static_cast<uint8_t>(~(1U << (li & 0x1fU)));
              break;
            case 2U:
              CL_Cpc_SetLayerMotionClip(actor_obj, li, flags >> 16U, 0x14U);
              break;
            case 3U:
              act[0x1e14] = 1U;
              /* fallthrough */
            case 0U:
              CL_Cpc_DisableLayer(skel_blk, li);
              break;
            case 4U:
              act[0x1e13] ^= 1U;
              CL_Cpc_StepMotionTime(actor_obj, li, 0.0f, 0);
              CL_Cpc_EnableLayer(skel_blk, li);
              break;
            case 5U:
              act[0x1e14] = 1U;
              CL_Cpc_SetLayerMotionClip(actor_obj, li, flags >> 16U, 0x14U);
              act[0x720] = 0U;
              break;
            default:
              break;
          }
        }
      }
    }

    const uint8_t n_bones = act[0x71c];
    for (uint8_t bi = 0; bi < n_bones; ++bi) {
      uint8_t* bn = cl_ptr32_decode<uint8_t>(skel_blk[bi]);
      if (static_cast<int8_t>(bn[0x980]) == -1) continue;
      const int8_t slot_id = static_cast<int8_t>(bn[0x97c]);
      uint32_t* kf_hdr32 = cl_ptr32_decode<uint32_t>(rd_u32(bn, 0x8e8U + static_cast<size_t>(slot_id) * 4U));
      const uint16_t* cnt_tbl = cl_ptr32_decode<uint16_t>(kf_hdr32[0]);
      if (!cnt_tbl) continue; // 0x4f1382: test %ecx,%ecx; je 0x4f13ba
      const float layer_t = rd_f32(skel_blk, static_cast<size_t>(bn[0x980]) * 0x30U + 0x3c8U);
      for (int32_t ch = 0; ch < 2; ++ch) {
        if (cnt_tbl[ch] != 0U) {
          void* next_kf = CL_Cpc_FindKeyframe(
              cl_ptr32_decode<void>(rd_u32(bn, 0x8f0U + static_cast<size_t>(ch) * 4U)),
              layer_t, kf_hdr32, ch);
          wr_u32(bn, 0x8f0U + static_cast<size_t>(ch) * 4U, cl_ptr32_encode(next_kf));
        }
      }
    }

    for (uint8_t li = 0; li < n_layers; ++li) {
      uint8_t* layer_p = act + 0x6a4U + static_cast<size_t>(li) * 0x30U;
      if (layer_p[0x14] != 0U) {
        const float w = rd_f32(layer_p, 0x1cU) + dt * rd_f32(layer_p, 0x18U);
        wr_f32(layer_p, 0x1cU, w);
        if (w > 1.0f) {
          layer_p[0x14] = 0U;
        }
      }
    }
  } else {
    act[0x720] = 0U;
  }

  const uint8_t n_layers = act[0x717];
  for (uint8_t li = 0; li < n_layers; ++li) {
    if (act[0x6b2U + static_cast<size_t>(li) * 0x30U] != 0U) {
      CL_Cpc_EvalLayerPose(actor_obj, li);
    }
  }

  // 0x004f148a..0x004f15d0: CPC motion event track dispatch (hitbox enable/disable, armor, mirror)
  const uint8_t* hb_base = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x73cU));
  for (uint8_t li = 0; li < n_layers; ++li) {
    const size_t loff = static_cast<size_t>(li) * 0x30U;
    const uint8_t* ev = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x6c8U + loff));
    if (ev == nullptr) continue;
    const int16_t cur_frm = static_cast<int16_t>(rd_u16(act, 0x6a8U + loff));
    int guard = 0;
    while (guard++ < 64 && static_cast<int32_t>(rd_u16(ev, 0U)) == static_cast<int32_t>(cur_frm)) {
      const uint8_t op = ev[2];
      if (op == 1U) {
        uint32_t entry[2];
        entry[0] = hb_base ? cl_ptr32_encode(hb_base + static_cast<size_t>(ev[3]) * 0x20U) : 0U;
        entry[1] = static_cast<uint32_t>(ev[5]) | (static_cast<uint32_t>(ev[6]) << 16U) |
                   (static_cast<uint32_t>(ev[4]) << 24U);
        CL_Hitbox_EnableAtkSlot(act, entry, static_cast<int8_t>(ev[7]), static_cast<int8_t>(ev[8]));
        ev += 0x0cU;
      } else if (op == 2U) {
        CL_Hitbox_DisableAtkSlot(act, static_cast<int8_t>(ev[3]));
        ev += 4U;
      } else if (op == 3U) {
        uint32_t entry[2];
        entry[0] = hb_base ? cl_ptr32_encode(hb_base + static_cast<size_t>(ev[3]) * 0x20U) : 0U;
        entry[1] = static_cast<uint32_t>(ev[5]) | (static_cast<uint32_t>(ev[6]) << 16U) |
                   (static_cast<uint32_t>(ev[4]) << 24U);
        CL_Hitbox_EnableHurtSlot(act, entry, static_cast<int8_t>(ev[7]));
        ev += 0x0cU;
      } else if (op == 4U) {
        CL_Hitbox_DisableHurtSlot(act, static_cast<int8_t>(ev[3]));
        ev += 4U;
      } else if (op == 5U) {
        act[0x1e14] ^= 1U;
        ev += 4U;
      } else if (op == 6U) {
        ev += 8U;
      } else if (op == 7U) {
        act[0x1e27] = 1U;
        wr_u16(act, 0x1dfeU, 0U);
        wr_u16(act, 0x1e00U, rd_u16(ev, 4U));
        ev += 8U;
      } else if (op == 8U) {
        act[0x1e27] = 0U;
        wr_u16(act, 0x1dfeU, 0U);
        const uint8_t* st = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x1e2cU));
        wr_u16(act, 0x1e00U, st ? rd_u16(st, 2U) : 0U);
        ev += 4U;
      } else if (op == 9U) {
        CL_NoOpLog();
        ev += 4U;
      } else {
        break;
      }
      wr_u32(act, 0x6c8U + loff, cl_ptr32_encode(ev));
    }
  }
}

// 0x004f1b60 FUN_004f1b60 (CL_Cpc_SecMotionEnable)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Cpc_SecMotionEnable(void* sec_block) {
  if (sec_block) static_cast<uint8_t*>(sec_block)[0x22] = 1U;
}

// 0x004f1b70 FUN_004f1b70 (CL_Cpc_SecMotionDisable)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Cpc_SecMotionDisable(void* sec_block) {
  if (sec_block) static_cast<uint8_t*>(sec_block)[0x22] = 0U;
  return 1U;
}

// 0x004f1d90 FUN_004f1d90 (CL_Cpc_EvalSecondaryKeyframes)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Cpc_EvalSecondaryKeyframes(uint32_t* sec_block) {
  const uint8_t* sb = reinterpret_cast<const uint8_t*>(sec_block);
  const uint8_t n_bones = sb[0x4b];
  const float cur_t = rd_f32(sb, 0x1cU);
  for (uint8_t i = 0; i < n_bones; ++i) {
    uint8_t* bn = cl_ptr32_decode<uint8_t>(sec_block[i]);
    const int8_t slot_id = static_cast<int8_t>(bn[0x97c]);
    const uint32_t* slot_ptr32 = cl_ptr32_decode<uint32_t>(rd_u32(bn, 0x8e8U + static_cast<size_t>(slot_id) * 4U));
    const uint16_t* cnt_tbl = cl_ptr32_decode<uint16_t>(slot_ptr32[0]);
    for (int ch = 0; ch < 2; ++ch) {
      if (cnt_tbl[ch] == 0U) continue;
      const uint8_t* kf = cl_ptr32_decode<uint8_t>(rd_u32(bn, 0x8f0U + static_cast<size_t>(ch) * 4U));
      const float t0 = rd_f32(kf, 0x0cU);
      const float t1 = rd_f32(kf, 0x4cU);
      const float u = (fabsf(t1 - t0) > 1e-12f) ? ((cur_t - t0) / (t1 - t0)) : 0.0f;
      float* out_v = reinterpret_cast<float*>(bn + 0x8fcU + static_cast<size_t>(ch) * 0x10U);
      out_v[0] = u * u * u;
      out_v[1] = u * u;
      out_v[2] = u;
      out_v[3] = 1.0f;
      CL_Vec3_TransformCoordMatFirst(out_v, reinterpret_cast<const float*>(kf), out_v);
    }
  }
}

// 0x004f1d10 FUN_004f1d10 (CL_Cpc_ApplyRootPose)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Cpc_ApplyRootPose(void* actor_obj) {
  uint8_t* act = static_cast<uint8_t*>(actor_obj);
  uint32_t* sec_blk = reinterpret_cast<uint32_t*>(act + 0x9d0U);
  CL_Cpc_EvalSecondaryKeyframes(sec_blk);
  const uint8_t n_bones = act[0xa1b];
  for (uint8_t i = 0; i < n_bones; ++i) {
    uint8_t* bn = cl_ptr32_decode<uint8_t>(sec_blk[i]);
    CL_Vec4_Add(reinterpret_cast<float*>(bn + 0x20U),
                reinterpret_cast<const float*>(bn + 0x8fcU),
                reinterpret_cast<const float*>(bn + 0x8c8U));
    wr_f32(bn, 0x2cU, 1.0f);
    CL_Vec4_Copy(bn + 0x10U, bn + 0x90cU);
    CL_Vec4_Mul(reinterpret_cast<float*>(bn + 0x30U),
                reinterpret_cast<const float*>(bn + 0x91cU),
                reinterpret_cast<const float*>(bn + 0x8d8U));
  }
  return 1U;
}

// 0x004f1e60 FUN_004f1e60 (CL_Cpc_ComputeRootWorldMatrix)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Cpc_ComputeRootWorldMatrix(void* actor_obj) {
  uint8_t* act = static_cast<uint8_t*>(actor_obj);
  uint8_t* root_bn = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x9d0U));
  const float flip = (act[0xc68] != 0U) ? -1.0f : 1.0f;
  wr_f32(root_bn, 0x20U, flip * rd_f32(root_bn, 0x20U));
  wr_f32(root_bn, 0x14U, flip * rd_f32(root_bn, 0x14U));
  wr_f32(root_bn, 0x18U, flip * rd_f32(root_bn, 0x18U));

  CL_TempMat_Identity();
  CL_TempMat_MulEulerYXZ(reinterpret_cast<const float*>(act));
  CL_TempMat_AddTranslation(reinterpret_cast<const float*>(act + 0x10U));
  CL_TempMat_Store(act + 0xb0U);

  CL_TempMat_Identity();
  CL_TempMat_MulEulerYXZ(reinterpret_cast<const float*>(root_bn + 0x10U));
  CL_TempMat_AddTranslation(reinterpret_cast<const float*>(root_bn + 0x20U));
  CL_TempMat_Store(root_bn + 0xc0U);

  float* root_mat = reinterpret_cast<float*>(root_bn + 0xc0U);
  CL_Mat4_MulRev(root_mat, reinterpret_cast<const float*>(act + 0xb0U), root_mat);
  CL_Mat4_InvRigid(reinterpret_cast<float*>(act + 0xbe4U), root_mat);
  CL_Vec4_Copy(act + 0xa44U, root_bn + 0xf0U);
}

// 0x004f1a60 FUN_004f1a60 (CL_CamCpc_StepMotionTime)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_CamCpc_StepMotionTime(void* cam_cpc, float delta, int8_t mode) {
  uint8_t* act = static_cast<uint8_t*>(cam_cpc);
  if (mode == 1) {
    delta += rd_f32(act, 0x9ecU);
  } else if (mode == 2) {
    delta += static_cast<float>(static_cast<int32_t>(rd_u16(act, 0x9f0U)) - 1);
  }
  wr_f32(act, 0x9ecU, delta);
  const int16_t iframe = static_cast<int16_t>(delta);
  wr_u16(act, 0x9e8U, static_cast<uint16_t>(iframe));
  if (static_cast<int32_t>(rd_u16(act, 0x9f0U)) <= static_cast<int32_t>(iframe)) {
    act[0x9f2] = 0U;
    return 1U;
  }
  const uint32_t n_bones = act[0xa1b];
  uint32_t* bones32 = reinterpret_cast<uint32_t*>(act + 0x9d0U);
  for (uint32_t bi = 0; bi < n_bones; ++bi) {
    uint8_t* bn = cl_ptr32_decode<uint8_t>(bones32[bi]);
    if (static_cast<int8_t>(bn[0x980]) == -1) continue;
    const int8_t slot_id = static_cast<int8_t>(bn[0x97c]);
    uint32_t* kf_hdr32 = cl_ptr32_decode<uint32_t>(rd_u32(bn, 0x8e8U + static_cast<size_t>(slot_id) * 4U));
    const uint16_t* cnt_tbl = cl_ptr32_decode<uint16_t>(kf_hdr32[0]);
    for (int32_t ch = 0; ch < 2; ++ch) {
      if (cnt_tbl[ch] != 0U) {
        void* next_kf = CL_Cpc_FindKeyframe(
            cl_ptr32_decode<void>(kf_hdr32[ch + 1]), delta, kf_hdr32, ch);
        wr_u32(bn, 0x8f0U + static_cast<size_t>(ch) * 4U, cl_ptr32_encode(next_kf));
      }
    }
  }
  wr_u32(act, 0xa08U, rd_u32(act, 0xa04U));
  return 1U;
}

// 0x004f1920 FUN_004f1920 (CL_CamCpc_SetMotionClipInner)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t CL_CDECL CL_CamCpc_SetMotionClipInner(void* cam_cpc, uint32_t motion_id) {
  uint8_t* act = static_cast<uint8_t*>(cam_cpc);
  const uint32_t bank = (motion_id & 0xffffU) >> 8U;
  const uint32_t idx = motion_id & 0xffU;
  wr_u16(act, 0x9e4U, static_cast<uint16_t>(motion_id));
  const uint8_t* bank_tbl = (bank < 4U) ? cl_ptr32_decode<uint8_t>(rd_u32(act, 0xa14U + bank * 4U)) : nullptr;
  const uint32_t clip_off = bank_tbl ? rd_u32(bank_tbl, idx * 4U) : 0U;
  if (clip_off == 0U) {
    act[0x9f2] = 0U;
    act[0xa1a] = 1U;
    return 0U;
  }
  const uint8_t* clip = bank_tbl + clip_off;
  wr_u16(act, 0x9f0U, rd_u16(clip, 0U));
  wr_u16(act, 0x9e6U, rd_u16(clip, 0U));
  wr_u32(act, 0x9f4U, rd_u32(clip, 4U));
  act[0x9f8] = 0U;
  act[0xa1a] = 0U;
  act[0xa1d] = 1U;
  const uint32_t n_bones = act[0xa1b];
  uint32_t* bones32 = reinterpret_cast<uint32_t*>(act + 0x9d0U);
  uint32_t cur = 0U;
  for (uint32_t bi = 0; bi < n_bones; ++bi) {
    uint8_t* bn = cl_ptr32_decode<uint8_t>(bones32[bi]);
    if (bn && static_cast<int8_t>(bn[0x980]) != -1) {
      const uint8_t* trk = clip + 0x10U + rd_i32(clip, 0x10U + static_cast<size_t>(cur) * 4U);
      const uint16_t* hdr = reinterpret_cast<const uint16_t*>(trk);
      const uint8_t* kf = trk + 0x10U;
      uint32_t* slot32 = reinterpret_cast<uint32_t*>(act + 0x9d8U + static_cast<size_t>(bi) * 0x10U);
      slot32[-1] = cl_ptr32_encode(trk);
      for (int ch = 0; ch < 2; ++ch) {
        slot32[ch] = cl_ptr32_encode(kf);
        kf += static_cast<size_t>(hdr[ch]) * 0x40U;
      }
      ++cur;
    }
  }
  const uint8_t* ev = cl_ptr32_decode<uint8_t>(rd_u32(act, 0xa24U + bank * 4U));
  if (ev) {
    wr_u32(act, 0xa04U, cl_ptr32_encode(ev + rd_i32(ev, idx * 4U)));
  }
  CL_CamCpc_StepMotionTime(cam_cpc, 0.0f, 0);
  CL_Cpc_SecMotionEnable(act + 0x9d0U);
  act[0xc68] = 0U;
  return 1U;
}

// 0x004f18f0 FUN_004f18f0 (CL_CamCpc_SetMotionClip)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t CL_CDECL CL_CamCpc_SetMotionClip(void* cam_cpc, uint32_t motion_id) {
  if (CL_CamCpc_SetMotionClipInner(cam_cpc, motion_id) == 1U) {
    CL_Cpc_ApplyRootPose(cam_cpc);
    return 1U;
  }
  return 0U;
}

// 0x004f1b80 FUN_004f1b80 (CL_CamCpc_AdvanceMotion)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_CamCpc_AdvanceMotion(void* cam_cpc) {
  uint8_t* act = static_cast<uint8_t*>(cam_cpc);
  uint32_t* sec_blk = reinterpret_cast<uint32_t*>(act + 0x9d0U);
  if (act[0xa1d] == 0U) {
    if (act[0x9f2] == 1U) {
      const double step_d = static_cast<double>(rd_u16(act, 0xa18U)) * static_cast<double>(0.01f);
      const double next_d = static_cast<double>(rd_f32(act, 0x9ecU)) + step_d;
      const float next_f = static_cast<float>(next_d);
      wr_f32(act, 0x9ecU, next_f);
      const int16_t cur_i = static_cast<int16_t>(next_d);
      wr_u16(act, 0x9e8U, static_cast<uint16_t>(cur_i));
      const uint16_t len_k = rd_u16(act, 0x9f0U);
      if (static_cast<double>(len_k) <= static_cast<double>(next_f) + step_d) {
        act[0xa1a] = 1U;
      }
      if (static_cast<int32_t>(len_k) <= static_cast<int32_t>(cur_i)) {
        const double back_d = static_cast<double>(next_f) - step_d;
        wr_f32(act, 0x9ecU, static_cast<float>(back_d));
        wr_u16(act, 0x9e8U, static_cast<uint16_t>(static_cast<int16_t>(back_d)));
        act[0x9f2] = 0U;
        const uint32_t flags = rd_u32(act, 0x9f4U);
        const uint32_t mode = flags & 0xffffU;
        if (mode == 0U) {
          CL_Cpc_SecMotionDisable(sec_blk);
        } else if (mode == 1U) {
          CL_CamCpc_StepMotionTime(cam_cpc, 0.0f, 0);
          CL_Cpc_SecMotionEnable(sec_blk);
          act[0xa1a] = 0U;
        } else if (mode == 2U) {
          CL_Cpc_SetMotionClip(cam_cpc, flags >> 16U);
        }
      }
      const uint32_t n_bones = act[0xa1b];
      for (uint32_t bi = 0; bi < n_bones; ++bi) {
        uint8_t* bn = cl_ptr32_decode<uint8_t>(sec_blk[bi]);
        if (static_cast<int8_t>(bn[0x980]) == -1) continue;
        const int8_t slot_id = static_cast<int8_t>(bn[0x97c]);
        uint32_t* kf_hdr32 = cl_ptr32_decode<uint32_t>(rd_u32(bn, 0x8e8U + static_cast<size_t>(slot_id) * 4U));
        const uint16_t* cnt_tbl = cl_ptr32_decode<uint16_t>(kf_hdr32[0]);
        for (int32_t ch = 0; ch < 2; ++ch) {
          if (cnt_tbl[ch] != 0U) {
            void* next_kf = CL_Cpc_FindKeyframe(
                cl_ptr32_decode<void>(rd_u32(bn, 0x8f0U + static_cast<size_t>(ch) * 4U)),
                rd_f32(act, 0x9ecU), kf_hdr32, ch);
            wr_u32(bn, 0x8f0U + static_cast<size_t>(ch) * 4U, cl_ptr32_encode(next_kf));
          }
        }
      }
    }
  } else {
    act[0xa1d] = 0U;
  }
  CL_Cpc_ApplyRootPose(cam_cpc);
}

// 0x005038b0 FUN_005038b0 (CL_Cpc_ClearEventTrackA)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Cpc_ClearEventTrackA(void* actor_obj) {
  uint8_t* act = static_cast<uint8_t*>(actor_obj);
  for (int32_t i = 8; i > 0; --i) {
    act[0x15b + i] = static_cast<uint8_t>(i);
    wr_u32(act, 0x184U - static_cast<size_t>(9 - i) * 4U, 0U);
    wr_u32(act, 0x114U - static_cast<size_t>(9 - i) * 8U, 0U);
  }
  act[0x184] = 0U;
}

// 0x005038f0 FUN_005038f0 (CL_Cpc_ClearEventTrackB)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Cpc_ClearEventTrackB(void* actor_obj) {
  uint8_t* act = static_cast<uint8_t*>(actor_obj);
  for (int32_t i = 8; i > 0; --i) {
    wr_u32(act, 0x14cU - static_cast<size_t>(8 - i) * 8U, 0U);
  }
}

// 0x004f00e0 FUN_004f00e0 (CL_Cpc_SetMotionClipBlend)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t CL_CDECL CL_Cpc_SetMotionClipBlend(void* actor_obj, uint32_t motion_id, uint32_t blend_frames) {
  uint8_t* act = static_cast<uint8_t*>(actor_obj);
  uint8_t* esi = act + 0x2e4U;
  const uint32_t mid0 = motion_id & 0xffffU;
  const uint32_t bank0 = (mid0 >> 8U) & 0xffU;
  const uint32_t idx0 = (mid0 & 0xffU);
  const uint32_t* bank_tbl0 = cl_ptr32_decode<uint32_t>(rd_u32(esi, 0x420U + bank0 * 4U));
  const uint32_t off0 = bank_tbl0 ? bank_tbl0[idx0] : 0U;
  if (off0 == 0U) {
    wr_u16(esi, 0x3c0U, static_cast<uint16_t>(mid0));
    wr_u16(esi, 0x3f0U, static_cast<uint16_t>(mid0 + 1U));
    esi[0x3ce] = 0U;
    esi[0x3fe] = 0U;
    esi[0x432] = static_cast<uint8_t>(esi[0x432] | 0x03U);
    return 0U;
  }

  const uint8_t* clip0 = reinterpret_cast<const uint8_t*>(bank_tbl0) + off0;
  const uint32_t mid1 = mid0 + 1U;
  const uint32_t bank1 = (mid1 >> 8U) & 0xffU;
  const uint32_t idx1 = (mid1 & 0xffU);
  const uint32_t* bank_tbl1 = cl_ptr32_decode<uint32_t>(rd_u32(esi, 0x420U + bank1 * 4U));
  const uint32_t off1 = bank_tbl1 ? bank_tbl1[idx1] : 0U;
  const uint8_t* clip1 = reinterpret_cast<const uint8_t*>(bank_tbl1) + off1;

  wr_u16(esi, 0x3c0U, static_cast<uint16_t>(mid0));
  wr_u16(esi, 0x3ccU, rd_u16(clip0, 0U));
  wr_u16(esi, 0x3c2U, rd_u16(clip0, 0U));
  wr_u32(esi, 0x3d0U, rd_u32(clip0, 4U));

  wr_u16(esi, 0x3f0U, static_cast<uint16_t>(mid1));
  wr_u16(esi, 0x3fcU, rd_u16(clip1, 0U));
  wr_u16(esi, 0x3f2U, rd_u16(clip1, 0U));
  wr_u32(esi, 0x400U, rd_u32(clip1, 4U));

  esi[0x432] = static_cast<uint8_t>(esi[0x432] & 0xfcU);
  esi[0x43c] = 1U;
  esi[0x3d4] = 1U;
  esi[0x404] = 1U;

  const float b01 = static_cast<float>(blend_frames & 0xffffU) * 0.01f;
  const float len0 = static_cast<float>(rd_i32(clip0, 0U));
  const float len1 = static_cast<float>(rd_i32(clip1, 0U));
  const float step0 = 1.0f / (len0 * b01);
  const float step1 = 1.0f / (len1 * b01);
  const float spd01 = static_cast<float>(rd_u16(esi, 0x430U)) * 0.01f;
  wr_f32(esi, 0x3d8U, step0);
  wr_f32(esi, 0x3dcU, step0 * spd01);
  wr_f32(esi, 0x408U, step1);
  wr_f32(esi, 0x40cU, step1 * spd01);

  const uint8_t n_bones = esi[0x438];
  if (n_bones > 0U) {
    const uint8_t* clips[2] = { clip0, clip1 };
    int32_t curs[2] = { 0, 0 };
    uint32_t* bones32 = reinterpret_cast<uint32_t*>(esi);
    for (uint8_t bi = 0U; bi < n_bones; ++bi) {
      uint8_t* bn = cl_ptr32_decode<uint8_t>(bones32[bi]);
      const uint8_t layer = bn[0x980];
      if (layer != 0xffU && layer < 2U) {
        const uint8_t* trk = clips[layer] +
            rd_i32(clips[layer], static_cast<size_t>(curs[layer]) * 4U + 0x10U) + 0x10U;
        const uint16_t* hdr = reinterpret_cast<const uint16_t*>(trk);
        const uint8_t* kf = trk + 0x10U;
        uint32_t* slot32 = reinterpret_cast<uint32_t*>(
            act + 0x3a8U + static_cast<size_t>(bi) * 0x10U);
        slot32[-1] = cl_ptr32_encode(trk);
        for (int ch = 0; ch < 2; ++ch) {
          slot32[ch] = cl_ptr32_encode(kf);
          kf += static_cast<size_t>(hdr[ch]) * 0x40U;
        }
        ++curs[layer];
      }
    }

    const uint8_t mirror = act[0x1e14];
    for (uint8_t bi = 0U; bi < n_bones; ++bi) {
      uint8_t* bn = cl_ptr32_decode<uint8_t>(bones32[bi]);
      if (mirror != 0U) {
        const uint8_t* mir_bn = cl_ptr32_decode<uint8_t>(rd_u32(bn, 0x0cU));
        if (mir_bn) {
          CL_Vec4_Copy(bn + 0x92cU, mir_bn + 0x8fcU);
          CL_Vec4_Copy(bn + 0x93cU, mir_bn + 0x90cU);
          wr_f32(bn, 0x92cU, -rd_f32(bn, 0x92cU));
          wr_f32(bn, 0x940U, -rd_f32(bn, 0x940U));
          wr_f32(bn, 0x944U, -rd_f32(bn, 0x944U));
        }
      } else {
        CL_Vec4_Copy(bn + 0x92cU, bn + 0x8fcU);
        CL_Vec4_Copy(bn + 0x93cU, bn + 0x90cU);
      }
      wr_f32(bn, 0x8fcU, 0.0f); wr_f32(bn, 0x900U, 0.0f); wr_f32(bn, 0x904U, 0.0f); wr_f32(bn, 0x908U, 1.0f);
      wr_f32(bn, 0x90cU, 0.0f); wr_f32(bn, 0x910U, 0.0f); wr_f32(bn, 0x914U, 0.0f); wr_f32(bn, 0x918U, 1.0f);
      wr_f32(bn, 0x91cU, 0.0f); wr_f32(bn, 0x920U, 0.0f); wr_f32(bn, 0x924U, 0.0f); wr_f32(bn, 0x928U, 1.0f);
    }
  }

  const uint8_t* ev0 = cl_ptr32_decode<uint8_t>(rd_u32(esi, 0x440U + bank0 * 4U));
  const uint8_t* ev1 = cl_ptr32_decode<uint8_t>(rd_u32(esi, 0x440U + bank1 * 4U));
  if (ev0) {
    wr_u32(esi, 0x3e0U, cl_ptr32_encode(ev0 + rd_i32(ev0, static_cast<size_t>(idx0) * 4U)));
  }
  if (ev1) {
    wr_u32(esi, 0x410U, cl_ptr32_encode(ev1 + rd_i32(ev1, static_cast<size_t>(idx1) * 4U)));
  }
  CL_Cpc_ClearEventTrackA(actor_obj);
  CL_Cpc_ClearEventTrackB(actor_obj);
  const uint8_t n_layers = esi[0x433];
  for (uint8_t li = 0U; li < n_layers; ++li) {
    CL_Cpc_StepMotionTime(actor_obj, li, 0.0f, 0);
    CL_Cpc_EnableLayer(esi, li);
  }
  if (act[0x1e14] != 0U) {
    act[0x1e14] = 0U;
    act[0x1e13] ^= 1U;
  }
  return 1U;
}

// 0x004fcb60 FUN_004fcb60 (CL_Vec4_FromYawXZ)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Vec4_FromYawXZ(float* out4, float yaw) {
  out4[0] = sinf(yaw);
  out4[1] = 0.0f;
  out4[2] = cosf(yaw);
  out4[3] = 0.0f;
}

// 0x004fcb80 FUN_004fcb80 (CL_Vec2_Atan2YX)
// @verified: emu_ab
// @vita: yes
extern "C" float CL_CDECL CL_Vec2_Atan2YX(const float* v) {
  return v ? atan2f(v[1], v[0]) : 0.0f;
}

// 0x004fcb90 FUN_004fcb90 (CL_Vec3_Atan2XZ)
// @verified: emu_ab
// @vita: yes
extern "C" float CL_CDECL CL_Vec3_Atan2XZ(const float* v) {
  return v ? atan2f(v[0], v[2]) : 0.0f;
}

// 0x004fcba0 FUN_004fcba0 (CL_Vec3_Atan2DeltaXZ)
// @verified: emu_ab
// @vita: yes
extern "C" float CL_CDECL CL_Vec3_Atan2DeltaXZ(const float* from, const float* to) {
  return atan2f(to[0] - from[0], -(to[2] - from[2]));
}

// 0x004fcbd0 FUN_004fcbd0 (CL_Vec3_SetLen)
// @verified: emu_ab
// @vita: yes
extern "C" float CL_CDECL CL_Vec3_SetLen(float* out4, const float* in4, float target_len) {
  const float len = sqrtf(in4[0] * in4[0] + in4[1] * in4[1] + in4[2] * in4[2]);
  if (len > 0.0f) {
    const float k = (1.0f / len) * target_len;
    out4[0] = in4[0] * k;
    out4[1] = in4[1] * k;
    out4[2] = in4[2] * k;
    out4[3] = in4[3];
  }
  return len;
}

// 0x004fcc90 FUN_004fcc90 (CL_Vec3_LenXZ)
// @verified: emu_ab
// @vita: yes
extern "C" float CL_CDECL CL_Vec3_LenXZ(const float* v) {
  return v ? sqrtf(v[0] * v[0] + v[2] * v[2]) : 0.0f;
}

// 0x004fccb0 FUN_004fccb0 (CL_Vec3_LenYZ)
// @verified: emu_ab
// @vita: yes
extern "C" float CL_CDECL CL_Vec3_LenYZ(const float* v) {
  return v ? sqrtf(v[1] * v[1] + v[2] * v[2]) : 0.0f;
}

// 0x004fccd0 FUN_004fccd0 (CL_Vec3_ClampXZ)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Vec3_ClampXZ(float* out4, const float* in4, float lo, float hi) {
  float x = in4[0], y = in4[1], z = in4[2], w = in4[3];
  if (x < lo) x = lo;
  if (x > hi) x = hi;
  if (z < lo) z = lo;
  if (z > hi) z = hi;
  out4[0] = x; out4[1] = y; out4[2] = z; out4[3] = w;
}

// 0x004fd000 FUN_004fd000 (CL_Vec4_ScaleProxy)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Vec4_ScaleProxy(float* out, const float* v, float scale) {
  CL_Vec4_Scale(out, v, scale);
}

// 0x004fd020 FUN_004fd020 (CL_Vec4_AddProxy)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Vec4_AddProxy(float* out, const float* a, const float* b) {
  CL_Vec4_Add(out, a, b);
}

// 0x004fd040 FUN_004fd040 (CL_Vec4_SubProxy)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Vec4_SubProxy(float* out, const float* a, const float* b) {
  CL_Vec4_Sub(out, a, b);
}

// 0x004fd060 FUN_004fd060 (CL_Vec4_MulProxy)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Vec4_MulProxy(float* out, const float* a, const float* b) {
  CL_Vec4_Mul(out, a, b);
}

// 0x004fd080 FUN_004fd080 (CL_TempMat_TransformVec4W)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_TempMat_TransformVec4W(float* out4, const float* v4) {
  CL_Vec3_TransformCoordMatFirst(out4, CL_GLOBAL_PTR(float, g_TempMatrix, 0x00ad02dc), v4);
}

// 0x004fd0a0 FUN_004fd0a0 (CL_TempMat_TransformVec3Mat)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_TempMat_TransformVec3Mat(float* out4, const float* in3) {
  float tmp[4];
  CL_Vec3_Copy(reinterpret_cast<uint32_t*>(tmp), reinterpret_cast<const uint32_t*>(in3));
  tmp[3] = 1.0f;
  CL_Vec3_TransformCoordMatFirst(out4, CL_GLOBAL_PTR(float, g_TempMatrix, 0x00ad02dc), tmp);
}

// 0x004fd0e0 FUN_004fd0e0 (CL_TempMat_TransformVec4Array)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_TempMat_TransformVec4Array(float* dst, const float* src, int32_t count) {
  for (int32_t i = 0; i < count; ++i) {
    CL_Vec3_TransformCoordMatFirst(dst + i * 4, CL_GLOBAL_PTR(float, g_TempMatrix, 0x00ad02dc), src + i * 4);
  }
}

// 0x004fd1b0 FUN_004fd1b0 (CL_Vec4_Abs)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Vec4_Abs(float* out, const float* in) {
  out[0] = fabsf(in[0]);
  out[1] = fabsf(in[1]);
  out[2] = fabsf(in[2]);
  out[3] = fabsf(in[3]);
}

// 0x004fd4b0 FUN_004fd4b0 (CL_Math_Fabs)
// @verified: emu_ab
// @vita: yes
extern "C" float CL_CDECL CL_Math_Fabs(float x) {
  return fabsf(x);
}

// 0x004fd4c0 FUN_004fd4c0 (CL_Math_Fmax)
// @verified: emu_ab
// @vita: yes
extern "C" float CL_CDECL CL_Math_Fmax(float a, float b) {
  return (a <= b) ? b : a;
}

// 0x004fd4e0 FUN_004fd4e0 (CL_Math_Fmin)
// @verified: emu_ab
// @vita: yes
extern "C" float CL_CDECL CL_Math_Fmin(float a, float b) {
  return (a < b) ? a : b;
}

// 0x004ebd20 FUN_004ebd20 (CL_Vec3_LengthProxy)
// @verified: emu_ab
// @vita: yes
extern "C" float CL_CDECL CL_Vec3_LengthProxy(const float* v) {
  return CL_Vec3_Length(v);
}

// 0x004ebd50 FUN_004ebd50 (CL_Vec3_Dist)
// @verified: emu_ab
// @vita: yes
extern "C" float CL_CDECL CL_Vec3_Dist(const float* a, const float* b) {
  float va[4], vb[4], diff[4];
  CL_Vec4_Copy(va, a);
  CL_Vec4_Copy(vb, b);
  va[1] = 0.0f;
  vb[1] = 0.0f;
  CL_Vec4_Sub(diff, va, vb);
  return CL_Vec3_Length(diff);
}

// 0x004f6c30 FUN_004f6c30 (CL_Vec3_ScaleKeepW)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Vec3_ScaleKeepW(float* out4, const float* in4, float s) {
  const float w = in4[3];
  CL_Vec3_ScaleRaw(out4, in4, s);
  out4[3] = w;
}

// 0x004eb110 FUN_004eb110 (CL_Mat4_BuildCameraInvPose)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Mat4_BuildCameraInvPose(uint8_t* obj) {
  float* mat50 = reinterpret_cast<float*>(obj + 0x50U);
  CL_Mat4_Identity(mat50);
  CL_Mat4_ApplyEulerZXY(mat50, mat50, reinterpret_cast<const float*>(obj + 0x20U));
  CL_Mat4_SetRowsAddPos(mat50, mat50, reinterpret_cast<const float*>(obj + 0x30U));
  CL_Mat4_Copy(obj + 0x90U, mat50);
  const uint32_t cam_h = CL_GLOBAL_VAR(uint32_t, g_ActiveCameraPtr, 0x00ad6408);
  const uint8_t* cam = cl_ptr32_decode<uint8_t>(cam_h);
  if (cam) {
    CL_Mat4_MulRev(mat50, reinterpret_cast<const float*>(cam + 0xf0U), mat50);
  }
}

// 0x004eb240 FUN_004eb240 (CL_Mat4_MulRotYProxy)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Mat4_MulRotYProxy(float* out, const float* in, float angle) {
  CL_Mat4_MulRotY(out, in, angle);
}

// 0x004eb260 FUN_004eb260 (CL_Mat4_MulRotZProxy)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Mat4_MulRotZProxy(float* out, const float* in, float angle) {
  CL_Mat4_MulRotZ(out, in, angle);
}

// 0x004eb2c0 FUN_004eb2c0 (CL_Mat4_SetRowsAddPosProxy)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Mat4_SetRowsAddPosProxy(float* out, const float* m_in, const float* pos4) {
  CL_Mat4_SetRowsAddPos(out, m_in, pos4);
}

// 0x004eb2e0 FUN_004eb2e0 (CL_Mat4_MulRevProxy)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Mat4_MulRevProxy(float* out, const float* a, const float* b) {
  CL_Mat4_MulRev(out, a, b);
}

// 0x00543f80 FUN_00543f80 (CL_Vec3_MulElem)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Vec3_MulElem(float* out, const float* a, const float* b) {
  out[0] = a[0] * b[0];
  out[1] = a[1] * b[1];
  out[2] = a[2] * b[2];
}

} // namespace cl_decomp
