#include "cl_types.h"
#include "cl_globals.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

namespace cl_decomp {

extern "C" int32_t CL_CDECL CL_VfsReadFile(const char* path, void* dst_buf);

namespace {

// helper: encode pointer to portable 32-bit slot handle or base-relative offset
inline uint32_t to_slot32(uintptr_t ptr, uintptr_t base) {
#if INTPTR_MAX == INT32_MAX
  (void)base;
  return static_cast<uint32_t>(ptr);
#else
  if (ptr == 0U) return 0U;
  if (base != 0U && ptr >= base && ptr < base + 0x08000000U) {
    return static_cast<uint32_t>(ptr - base);
  }
  return cl_ptr32_encode(reinterpret_cast<const void*>(ptr));
#endif
}

} // namespace

// 0x004e3d80 FUN_004e3d80 (CL_Stage_SelectSlot)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Stage_SelectSlot(int32_t slot_idx) {
  CL_GLOBAL_VAR(int32_t, g_StageSlotIdx, 0x00afa7c0) = slot_idx;
  uint8_t* base = reinterpret_cast<uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_StageDataArray, 0x00aded38));
  CL_GLOBAL_VAR(uintptr_t, g_StageSlotPtr, 0x00ad0404) =
      reinterpret_cast<uintptr_t>(base + static_cast<size_t>(slot_idx) * 0xb8f0U);
}

// 0x004e3d60 FUN_004e3d60 (CL_Stage_ResetWork)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Stage_ResetWork(void) {
  memset(CL_GLOBAL_PTR(uint32_t, g_StageDataArray, 0x00aded38), 0, 0x5c78U * sizeof(uint32_t));
  CL_Stage_SelectSlot(0);
}

// 0x004eed90 FUN_004eed90 (CL_Stage_UnpackTileHeader)
// @verified: emu_ab
// @vita: yes
extern "C" uintptr_t* CL_CDECL CL_Stage_UnpackTileHeader(int32_t tile_id) {
  uintptr_t* work = CL_GLOBAL_PTR(uintptr_t, g_StageTileWork, 0x00a694d0);
  memset(work, 0, 11U * sizeof(uintptr_t));

  if (tile_id == 0xff) {
    work[1] = CL_GLOBAL_VAR(uintptr_t, g_StageGcsHeader, 0x00a69500);
    work[0] = reinterpret_cast<uintptr_t>(CL_GLOBAL_PTR(uint32_t, g_StageTileClear, 0x00a690b8));
    work[2] = 0;
    for (int i = 3; i < 11; ++i) {
      work[i] = 0;
    }
    return work;
  }

  const uintptr_t pac_hdr = CL_GLOBAL_VAR(uintptr_t, g_StagePacHeader, 0x00a69504);
  const uintptr_t pac_base = CL_GLOBAL_VAR(uintptr_t, g_StagePacPtr, 0x00a694c0);
  int32_t& cursor = CL_GLOBAL_VAR(int32_t, g_StageTileCursor, 0x00a694bc);

  const uint32_t* hdr32 = reinterpret_cast<const uint32_t*>(pac_hdr);
  const uint32_t off0 = hdr32[cursor];
  work[0] = (off0 == 0U)
      ? reinterpret_cast<uintptr_t>(CL_GLOBAL_PTR(uint32_t, g_StageTileClear, 0x00a690b8))
      : (pac_base + off0);
  cursor += 1;

  const uint32_t off1 = hdr32[cursor];
  if (off1 == 0U) {
    work[1] = CL_GLOBAL_VAR(uintptr_t, g_StageGcsHeader, 0x00a69500);
  } else {
    uint8_t* gcs = reinterpret_cast<uint8_t*>(pac_base + off1);
    work[1] = reinterpret_cast<uintptr_t>(gcs);
    if (gcs[3] != 0U) {
      gcs[3] = 0U;
      for (int off = 0x10; off <= 0x1c; off += 4) {
        uint32_t rel = 0;
        memcpy(&rel, gcs + off, 4U);
#if INTPTR_MAX == INT32_MAX
        const uint32_t abs_p = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(gcs) + rel);
        memcpy(gcs + off, &abs_p, 4U);
#else
        memcpy(gcs + off, &rel, 4U);
#endif
      }
    }
  }

  const uint32_t off2 = hdr32[cursor + 1];
  work[2] = (off2 == 0U) ? 0U : (pac_base + off2);
  cursor += 2;

  for (int i = 3; i < 11; ++i) {
    work[i] = 0U;
    const uint32_t raw = hdr32[cursor];
    if ((raw & 0x80000000U) == 0U) {
      return work;
    }
    cursor += 1;
  }
  return work;
}

// 0x004eeec0 FUN_004eeec0 (CL_Stage_SetupTileSlot)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Stage_SetupTileSlot(void* tile_ptr, int32_t tile_id) {
  uint8_t* p = reinterpret_cast<uint8_t*>(tile_ptr);
  const uintptr_t pac_base = CL_GLOBAL_VAR(uintptr_t, g_StagePacPtr, 0x00a694c0);
  p[0x53] = static_cast<uint8_t>(tile_id);
  p[0x50] = 0U;
  uintptr_t* info = CL_Stage_UnpackTileHeader(tile_id);
  const uint32_t s0 = to_slot32(info[0], pac_base);
  const uint32_t s1 = to_slot32(info[1], pac_base);
  const uint32_t s2 = to_slot32(info[2], pac_base);
  memcpy(p + 0x48, &s0, 4U);
  memcpy(p + 0x4c, &s1, 4U);
  memset(p + 0x58, 0, 6U * 3U * 4U);
  p[0x52] = 4U;
  memcpy(p + 0x24, &s2, 4U);
  for (int i = 0; i < 8; ++i) {
    const uint32_t val = to_slot32(info[3 + i], pac_base);
    const uint32_t zero = 0U;
    memcpy(p + 0x28 + i * 4, &zero, 4U);
    if (info[3 + i] != 0U) {
      memcpy(p + 0x28 + i * 4, &val, 4U);
      p[0x50] = static_cast<uint8_t>(p[0x50] + 1U);
    }
  }
  return 1U;
}

extern "C" void CL_CDECL CL_Stage_ApplyGcsLightingFromBuf(const uint8_t* gcs_buf, uint32_t gcs_size);
extern "C" uint32_t CL_CDECL CL_Stage_LoadPacMeshes(void* stage_ptr, int32_t stage_idx);

// 0x004ef300 FUN_004ef300 (CL_Stage_LoadGcsAndInit)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t CL_CDECL CL_Stage_LoadGcsAndInit(int32_t stage_idx) {
  char path[64];
  snprintf(path, sizeof(path), "BG\\G%02d.GCS", stage_idx);
  const int32_t bytes = CL_VfsReadFile(path, CL_GLOBAL_PTR(uint8_t, g_StageGcsFileBuf, 0x00b1e92c));
  if (bytes < 1) {
    return 0U;
  }
  CL_Stage_ResetWork();
  uint8_t* gcs = CL_GLOBAL_PTR(uint8_t, g_StageGcsBuf, 0x005ff808);
  CL_GLOBAL_VAR(uintptr_t, g_StageGcsHeader, 0x00a69500) = reinterpret_cast<uintptr_t>(gcs);
  if (gcs[3] != 0U) {
    for (int off = 0x10; off <= 0x1c; off += 4) {
      uint32_t rel = 0;
      memcpy(&rel, gcs + off, 4U);
#if INTPTR_MAX == INT32_MAX
      const uint32_t val = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(gcs) + rel);
#else
      const uint32_t val = rel;
#endif
      memcpy(gcs + off, &val, 4U);
    }
    gcs[3] = 0U;
  }
  const uint32_t ok = CL_Stage_LoadPacMeshes(
      CL_GLOBAL_PTR(uint32_t, g_StageDataArray, 0x00aded38), stage_idx);
  return (ok != 0U) ? 1U : 0U;
}

// 0x005053d0 FUN_005053d0 (CL_Pac_Relocate)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Pac_Relocate(void* pac_buf) {
  if (!pac_buf) return; /* 0x5053d4: test %ecx,%ecx; je 0x50543d */
  uint8_t* base = reinterpret_cast<uint8_t*>(pac_buf);
  if (base[3] == 0) return;

  uint32_t sub_off = 0;
  memcpy(&sub_off, base + 0x18, 4);
  uint32_t p1c_off = 0;
  memcpy(&p1c_off, base + 0x1c, 4);
  uint16_t group_cnt = 0;
  memcpy(&group_cnt, base + 6, 2);

  uint8_t* group = base + sub_off;
  uint32_t rel_18 = cl_ptr32_encode(group);
  uint32_t rel_1c = cl_ptr32_encode(base + p1c_off);
  memcpy(base + 0x18, &rel_18, 4);
  memcpy(base + 0x1c, &rel_1c, 4);

  uint32_t rem = group_cnt;
  while (rem != 0U) {
    uint8_t* next_group = group + 0x20;
    uint8_t* item = group;
    while (item != nullptr) { /* 0x505431: test %eax,%eax; jne 0x5053fe */
      uint32_t o_c = 0, o_14 = 0, o_18 = 0, o_1c = 0;
      memcpy(&o_c, item + 0x0c, 4);
      memcpy(&o_1c, item + 0x1c, 4);
      memcpy(&o_18, item + 0x18, 4);
      memcpy(&o_14, item + 0x14, 4);
      uint8_t* next_item = o_c ? (base + o_c) : nullptr;
      if (o_c) {
        uint32_t r = cl_ptr32_encode(next_item);
        memcpy(item + 0x0c, &r, 4);
      }
      if (o_1c) {
        uint32_t r = cl_ptr32_encode(base + o_1c);
        memcpy(item + 0x1c, &r, 4);
      }
      if (o_18) {
        uint32_t r = cl_ptr32_encode(base + o_18);
        memcpy(item + 0x18, &r, 4);
      }
      if (o_14) {
        uint32_t r = cl_ptr32_encode(base + o_14);
        memcpy(item + 0x14, &r, 4);
      }
      item = next_item;
    }
    group = next_group;
    rem -= 1U;
  }
  base[3] = 0;
}

extern "C" void* CL_CDECL CL_TexCache_FindOrCreateMem(
    const void* mem_ptr, uint32_t mem_size,
    uint32_t tag0, uint32_t tag1, uint32_t flags, uint32_t mip_param);
extern "C" void CL_CDECL CL_TexCache_ReleaseByHandle(void* tex_data, uint16_t dec);

// 0x004dea20 FUN_004dea20 (CL_StageTex_CreatePair)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_StageTex_CreatePair(
    void* scene_node, const void* mem_ptr, uint32_t mem_size,
    int32_t use_bump, uint32_t mip_param) {
  uint8_t* node = reinterpret_cast<uint8_t*>(scene_node);
  uint32_t* pair = reinterpret_cast<uint32_t*>(malloc(8U));
  const uint32_t pair_h = cl_ptr32_encode(pair);
  memcpy(node + 0x38, &pair_h, 4);
  void* t0 = CL_TexCache_FindOrCreateMem(mem_ptr, mem_size, 0U, 0U, 1U, 1U);
  pair[0] = cl_ptr32_encode(t0);
  if (use_bump == 0 || CL_GLOBAL_VAR(uint32_t, g_BumpOrDualTexMode, 0x005d6368) != 2U) {
    pair[1] = 0U;
  } else {
    void* t1 = CL_TexCache_FindOrCreateMem(mem_ptr, mem_size, 0U, 0U, 6U, mip_param);
    pair[1] = cl_ptr32_encode(t1);
  }
  const uint32_t cnt = 2U;
  memcpy(node + 0x3c, &cnt, 4);
  return 1U;
}

// 0x004deab0 FUN_004deab0 (CL_StageTex_CreateBumpOnly)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_StageTex_CreateBumpOnly(
    void* scene_node, const void* mem_ptr, uint32_t mem_size,
    int32_t use_bump, uint32_t mip_param) {
  uint8_t* node = reinterpret_cast<uint8_t*>(scene_node);
  uint32_t* pair = reinterpret_cast<uint32_t*>(malloc(8U));
  const uint32_t pair_h = cl_ptr32_encode(pair);
  memcpy(node + 0x38, &pair_h, 4);
  pair[0] = 0U;
  if (use_bump == 0 || CL_GLOBAL_VAR(uint32_t, g_BumpOrDualTexMode, 0x005d6368) != 2U) {
    pair[1] = 0U;
  } else {
    void* t1 = CL_TexCache_FindOrCreateMem(mem_ptr, mem_size, 0U, 0U, 6U, mip_param);
    pair[1] = cl_ptr32_encode(t1);
  }
  const uint32_t cnt = 2U;
  memcpy(node + 0x3c, &cnt, 4);
  return 1U;
}

// helper: decode PAC-relative offset or cl_ptr32 handle
static inline uint8_t* pac_ptr_at(uint8_t* base, uint32_t raw_or_h) {
  if (raw_or_h == 0U) return nullptr;
#if INTPTR_MAX == INT32_MAX
  (void)base;
  return reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(raw_or_h));
#else
  if ((raw_or_h & 0x80000000U) != 0U) return cl_ptr32_decode<uint8_t>(raw_or_h);
  return base ? (base + raw_or_h) : nullptr;
#endif
}

// 0x005532a0 FUN_005532a0 (CL_StageTex_ReleasePair)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_StageTex_ReleasePair(void* scene_node) {
  uint8_t* node = reinterpret_cast<uint8_t*>(scene_node);
  uint32_t mesh_h = 0, tex_arr_h = 0;
  memcpy(&mesh_h, node + 4, 4);
  memcpy(&tex_arr_h, node + 0x38, 4);
  if (tex_arr_h == 0U) return;

  uint8_t* mesh = cl_ptr32_decode<uint8_t>(mesh_h);
  uint32_t* tex_arr = cl_ptr32_decode<uint32_t>(tex_arr_h);
  if (mesh && tex_arr) {
    uint32_t mat_cnt = 0, mat_arr_h = 0;
    memcpy(&mat_cnt, mesh + 0x3c, 4);
    memcpy(&mat_arr_h, mesh + 0x38, 4);
    uint8_t* mat_arr = pac_ptr_at(mesh, mat_arr_h);
    if (mat_arr) {
      for (uint32_t i = 0; i < mat_cnt; ++i) {
        const uint8_t* mat = mat_arr + i * 0x194U;
        uint32_t mat_type = 0;
        memcpy(&mat_type, mat, 4);
        if (mat_type == 1U) {
          CL_TexCache_ReleaseByHandle(cl_ptr32_decode(tex_arr[i]), 1U);
        } else if (mat_type == 2U) {
          uint16_t dec = 0;
          memcpy(&dec, mat + 0x88, 2);
          CL_TexCache_ReleaseByHandle(cl_ptr32_decode(tex_arr[i]), dec);
        }
      }
    }
  }
  free(tex_arr);
  const uint32_t zero = 0U;
  memcpy(node + 0x38, &zero, 4);
}

// 0x004e3a70 FUN_004e3a70 (CL_Stage_LoadAndInitBounds)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Stage_LoadAndInitBounds(int32_t stage_idx) {
  if (CL_Stage_LoadGcsAndInit(stage_idx) == 0U) {
    return 0U;
  }
  uint8_t* slot = reinterpret_cast<uint8_t*>(CL_GLOBAL_VAR(uintptr_t, g_StageSlotPtr, 0x00ad0404));
  const float k_bound = 1024.0f;
  for (uint32_t col = 0; col < 0xa00U; col += 0xa0U) {
    uint32_t off = col;
    for (int row = 0; row < 0x10; ++row) {
      memcpy(slot + off + 0x58U, &k_bound, 4U);
      off += 0xa00U;
    }
  }
  return 1U;
}

extern "C" uint32_t CL_CDECL CL_VfsGetFileSize(const char* path);
extern "C" void*    CL_CDECL CL_VfsPool_Alloc(uint32_t size, int32_t list_idx);
extern "C" void     CL_CDECL CL_VfsPool_Free(void* ptr, int32_t list_idx);
extern "C" uint32_t CL_CDECL CL_SceneModel_AllocTemplate(void** out_obj, void* cpc_buf);
extern "C" uint32_t CL_CDECL CL_SceneObj_AllocTyped(void** out_obj, void* arg, uint32_t kind, uint32_t elem_size, uint32_t elem_count);
extern "C" uint32_t CL_CDECL CL_SceneModel_AddRefLink(void* model_ptr, void* target_ptr, uint32_t kind);
extern "C" void     CL_CDECL CL_Vec3_Copy(uint32_t* dst, const uint32_t* src);
extern "C" void     CL_CDECL CL_Vec4_Copy(void* dst, const void* src);
extern "C" float*   CL_STDCALL CL_Mat4_Mul(float* out, const float* a, const float* b);
extern "C" float*   CL_STDCALL CL_Mat4_RotX(float* out, float angle);
extern "C" float*   CL_STDCALL CL_Mat4_RotY(float* out, float angle);
extern "C" float*   CL_STDCALL CL_Mat4_RotZ(float* out, float angle);
extern "C" void     CL_CDECL CL_Mat4_Identity(float* out);
extern "C" void     CL_CDECL CL_Vec3_TransformCoordMatFirst(float* out, const float* m, const float* v);
extern "C" void     CL_CDECL CL_List_Remove(uint32_t* head32, void* node);
extern "C" void     CL_CDECL CL_Mat4_MulRotX(float* out, const float* in, float angle);
extern "C" void     CL_CDECL CL_Mat4_MulRotY(float* out, const float* in, float angle);
extern "C" void     CL_CDECL CL_Mat4_MulRotZ(float* out, const float* in, float angle);
extern "C" void     CL_CDECL CL_Mat4_LoadBasisCols(float* out16, const uint32_t* c0, const uint32_t* c1, const uint32_t* c2);
extern "C" void     CL_CDECL CL_Mat4_InitFromVec3RowsScaled(float* out16, const float* r0, const float* r1, const float* r2, const float* r3);
extern "C" void     CL_CDECL CL_Vec4_Scale(float* out, const float* v, float s);
extern "C" void*    CL_CDECL CL_Fvf_GetFieldPtr(void* base_ptr, uint32_t fvf, uint32_t mask);

namespace {

// helper: intrusive cl_ptr32 singly-linked list append
inline void list32_append(uint32_t* head32, void* node) {
  if (!head32 || !node) return;
  const uint32_t node_h = cl_ptr32_encode(node);
  if (*head32 == 0U) {
    *head32 = node_h;
    return;
  }
  uint32_t* cur = cl_ptr32_decode<uint32_t>(*head32);
  while (cur && *cur != 0U) {
    cur = cl_ptr32_decode<uint32_t>(*cur);
  }
  if (cur) *cur = node_h;
}

// helper: clamp normalized float to 0..255 uint8
inline uint8_t clamp_u8_255(float v) {
  int32_t iv = static_cast<int32_t>(v * 255.0f);
  if (iv < 0) iv = 0;
  if (iv > 255) iv = 255;
  return static_cast<uint8_t>(iv);
}

// helper: reset static host stage light template buffer to default values
inline void reset_light_template_defaults() {
  static const float kDefaults[48] = {
    3752.0f, 3336.0f, 0.0f, 0.0f,
    1816.0f, 3304.0f, 0.0f, 0.0f,
    0.0f, 0.0f, 0.0f, 0.0f,
    0.0f, 0.0f, 0.0f, 0.0f,
    0.0f, 0.0f, 0.0f, 0.0f,
    0.0f, 0.0f, 0.0f, 0.0f,
    0.0f, 0.0f, 0.0f, 0.0f,
    0.0f, 0.0f, 0.0f, 0.0f,
    1.0f, 0.99f, 0.86f, 1.0f,
    0.0f, 0.0f, 0.0f, 1.0f,
    0.0f, 0.0f, 0.0f, 1.0f,
    0.26f, 0.28f, 0.29f, 0.0f,
  };
  memcpy(CL_GLOBAL_PTR(float, g_StageLightTemplate, 0x006037a0), kDefaults, sizeof(kDefaults));
}

} // namespace

// 0x004fb260 FUN_004fb260 (CL_Mat4_ApplyEulerZXY)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Mat4_ApplyEulerZXY(float* out, const float* in, const float* euler_xyz) {
  CL_Mat4_MulRotZ(out, in, euler_xyz[2]);
  CL_Mat4_MulRotX(out, out, euler_xyz[0]);
  CL_Mat4_MulRotY(out, out, euler_xyz[1]);
}

// 0x00543af0 FUN_00543af0 (CL_Scene_SetAmbient)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Scene_SetAmbient(const float* rgb3) {
  float* dst = CL_GLOBAL_PTR(float, g_SceneAmbientBase, 0x01b4e580);
  CL_Vec3_Copy(reinterpret_cast<uint32_t*>(dst), reinterpret_cast<const uint32_t*>(rgb3));
  void* dev = reinterpret_cast<void*>(CL_GLOBAL_VAR(uintptr_t, g_D3DDeviceGlobal, 0x00b4dbd0));
  if (!dev) return; /* 0x543b07: test %eax,%eax; je 0x543b75 */
  void** vt = *reinterpret_cast<void***>(dev);
  typedef int32_t (CL_STDCALL *PFN_RS)(void*, uint32_t, uint32_t);
  reinterpret_cast<PFN_RS>(vt[0xc8 / 4])(dev, 0x8bU, 0U);
  const uint32_t r = clamp_u8_255(dst[0]);
  const uint32_t g = clamp_u8_255(dst[1]);
  const uint32_t b = clamp_u8_255(dst[2]);
  const uint32_t argb = (r << 16U) | (g << 8U) | b;
  reinterpret_cast<PFN_RS>(vt[0xc8 / 4])(dev, 0x8bU, argb);
}

// 0x004fb610 FUN_004fb610 (CL_LightRig_UpdateDir)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_LightRig_UpdateDir(uint8_t* rig, int32_t light_idx) {
  if (light_idx >= 3 || light_idx < 0) {
    CL_LightRig_UpdateDir(rig, 0);
    CL_LightRig_UpdateDir(rig, 1);
    CL_LightRig_UpdateDir(rig, 2);
    return;
  }
  const float kRadScale = 0.0015f;
  const float kPi = 3.14159274f;
  const float kTwoPi = 6.28318548f;
  float* raw = reinterpret_cast<float*>(rig + 0x154U + static_cast<size_t>(light_idx) * 0x10U);
  float ax = raw[0] * kRadScale;
  float ay = raw[1] * kRadScale;
  if (ax >= kPi) ax -= kTwoPi;
  if (ax < -kPi) ax += kTwoPi;
  if (ay >= kPi) ay -= kTwoPi;
  if (ay < -kPi) ay += kTwoPi;
  float id[16], rot[16];
  CL_Mat4_Identity(id);
  const float euler[3] = { ax, ay, 0.0f };
  CL_Mat4_ApplyEulerZXY(rot, id, euler);
  const float kFwd[4] = { 0.0f, 0.0f, 1.0f, 0.0f };
  float* dst_dir = reinterpret_cast<float*>(rig + 0x194U + static_cast<size_t>(light_idx) * 0x10U);
  CL_Vec3_TransformCoordMatFirst(dst_dir, rot, kFwd);
}

// 0x004f6f60 FUN_004f6f60 (CL_Mat4_BuildShadowProj)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Mat4_BuildShadowProj(
    float* out16, const float* light_dir, float px, float py, float pz, int32_t mode) {
  const float lx = light_dir[0];
  const float ly = light_dir[1];
  const float lz = light_dir[2];
  if (mode == 0) {
    out16[3] = 0.0f;
    out16[7] = 0.0f;
    out16[11] = 0.0f;
    const float d = lz * pz + ly * py + lx * px;
    const float inv = (d != 0.0f) ? (-1.0f / d) : 0.0f;
    out16[0]  = (lx * px - d) * inv;
    out16[4]  = lx * py * inv;
    out16[8]  = lx * pz * inv;
    out16[12] = -lx * inv;
    out16[1]  = ly * px * inv;
    out16[5]  = (ly * py - d) * inv;
    out16[9]  = ly * pz * inv;
    out16[13] = -ly * inv;
    out16[2]  = lz * px * inv;
    out16[6]  = lz * py * inv;
    out16[10] = (lz * pz - d) * inv;
    out16[14] = -lz * inv;
    out16[15] = -d * inv;
    return;
  }
  out16[3] = px;
  out16[7] = py;
  out16[11] = pz;
  const float d = 1.0f - (lz * pz + ly * py + lx * px);
  out16[0]  = lx * px + d;
  out16[4]  = lx * py;
  out16[8]  = lx * pz;
  out16[12] = -lx;
  out16[1]  = ly * px;
  out16[5]  = ly * py + d;
  out16[9]  = ly * pz;
  out16[13] = -ly;
  out16[2]  = lz * px;
  out16[6]  = lz * py;
  out16[10] = lz * pz + d;
  out16[14] = -lz;
  out16[15] = d - 1.0f;
}

// 0x004fb760 FUN_004fb760 (CL_LightRig_SyncSceneLights)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_LightRig_SyncSceneLights(uint8_t* rig) {
  CL_Mat4_LoadBasisCols(
      reinterpret_cast<float*>(rig + 0x14U),
      reinterpret_cast<const uint32_t*>(rig + 0x194U),
      reinterpret_cast<const uint32_t*>(rig + 0x1a4U),
      reinterpret_cast<const uint32_t*>(rig + 0x1b4U));
  const float* c0 = reinterpret_cast<const float*>(rig + 0x1d4U);
  const float* c1 = reinterpret_cast<const float*>(rig + 0x1e4U);
  const float* c2 = reinterpret_cast<const float*>(rig + 0x1f4U);
  const float* c3 = reinterpret_cast<const float*>(rig + 0x204U);
  CL_Mat4_InitFromVec3RowsScaled(reinterpret_cast<float*>(rig + 0x94U), c0, c1, c2, c3);
  float l40[4]{}, l30[4]{}, l20[4]{}, l10[4]{}, l50[4]{};
  CL_Vec4_Scale(l40, c0, 2.0f);
  CL_Vec4_Scale(l30, c1, 2.0f);
  CL_Vec4_Scale(l20, c2, 2.0f);
  CL_Vec4_Scale(l10, c3, 0.0f);
  CL_Mat4_InitFromVec3RowsScaled(reinterpret_cast<float*>(rig + 0xd4U), l40, l30, l20, l10);
  CL_Vec4_Scale(l50, reinterpret_cast<const float*>(rig + 0x194U), -1.0f);
  CL_Mat4_BuildShadowProj(reinterpret_cast<float*>(rig + 0x114U), l50, 0.0f, 1.0f, 0.0f, 0);
  memset(rig + 0x214U, 0, 3U * 0x34U);
  for (int32_t i = 0; i < 3; ++i) {
    uint8_t* node = rig + 0x214U + static_cast<size_t>(i) * 0x34U;
    const uint32_t type_dir = 1U;
    memcpy(node + 0x0cU, &type_dir, 4U);
    CL_Vec3_Copy(reinterpret_cast<uint32_t*>(node + 0x14U),
                 reinterpret_cast<const uint32_t*>(rig + 0x194U + static_cast<size_t>(i) * 0x10U));
    CL_Vec3_Copy(reinterpret_cast<uint32_t*>(node + 0x20U),
                 reinterpret_cast<const uint32_t*>(rig + 0x1d4U + static_cast<size_t>(i) * 0x10U));
  }
}

// 0x004fb560 FUN_004fb560 (CL_LightRig_InitFromTemplate)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_LightRig_InitFromTemplate(uint8_t* rig, const float* tmpl) {
  memset(rig, 0, 16U);
  rig[6] |= 1U;
  const float one = 1.0f;
  memcpy(rig + 0x0cU, &one, 4U);
  memcpy(rig + 0x10U, &one, 4U);
  for (int32_t i = 0; i < 3; ++i) {
    CL_Vec4_Copy(rig + 0x154U + static_cast<size_t>(i) * 0x10U, tmpl + i * 4);
    CL_Vec4_Copy(rig + 0x194U + static_cast<size_t>(i) * 0x10U, tmpl + (4 + i) * 4);
    CL_Vec4_Copy(rig + 0x1d4U + static_cast<size_t>(i) * 0x10U, tmpl + (8 + i) * 4);
  }
  CL_Vec4_Copy(rig + 0x204U, tmpl + 11 * 4);
  CL_LightRig_SyncSceneLights(rig);
}

// 0x0050a9f0 FUN_0050a9f0 (CL_Gcs_CmdAmbient)
// @verified: emu_ab
// @vita: yes
extern "C" const uint8_t* CL_CDECL CL_Gcs_CmdAmbient(const uint8_t* cmd) {
  float* tmpl = CL_GLOBAL_PTR(float, g_StageLightTemplate, 0x006037a0);
  uint8_t* rig = CL_GLOBAL_PTR(uint8_t, g_StageLightRig, 0x00af5f28);
  memcpy(tmpl + 0x2cU, cmd + 4U, 12U);
  CL_Vec4_Copy(rig + 0x204U, tmpl + 0x2cU);
  CL_LightRig_SyncSceneLights(rig);
  return cmd + 0x10U;
}

// 0x0050aa30 FUN_0050aa30 (CL_Gcs_CmdDirLight)
// @verified: emu_ab
// @vita: yes
extern "C" const uint8_t* CL_CDECL CL_Gcs_CmdDirLight(const uint8_t* cmd) {
  float* tmpl = CL_GLOBAL_PTR(float, g_StageLightTemplate, 0x006037a0);
  uint8_t* rig = CL_GLOBAL_PTR(uint8_t, g_StageLightRig, 0x00af5f28);
  int16_t raw[3]{};
  memcpy(raw, cmd + 2U, 6U);
  tmpl[0] = static_cast<float>(raw[0]);
  tmpl[1] = static_cast<float>(raw[1]);
  tmpl[2] = static_cast<float>(raw[2]);
  memcpy(tmpl + 0x20U, cmd + 8U, 12U);
  CL_Vec4_Copy(rig + 0x154U, tmpl);
  CL_Vec4_Copy(rig + 0x1d4U, tmpl + 0x20U);
  CL_LightRig_UpdateDir(rig, 0);
  CL_LightRig_SyncSceneLights(rig);
  return cmd + 0x14U;
}

// helper: apply stage light rig ambient and 3 directional lights to scene
extern "C" void CL_CDECL CL_Scene_ApplyStageLighting(void) {
  uint8_t* rig = CL_GLOBAL_PTR(uint8_t, g_StageLightRig, 0x00af5f28);
  CL_Scene_SetAmbient(reinterpret_cast<const float*>(rig + 0x204U));
  uint32_t* head = &CL_GLOBAL_VAR(uint32_t, g_SceneLightRoot, 0x01b4e4e4);
  for (int32_t i = 0; i < 3; ++i) {
    uint8_t* node = rig + 0x214U + static_cast<size_t>(i) * 0x34U;
    CL_List_Remove(head, node);
    list32_append(head, node);
  }
}

// helper: apply ambient/directional light blocks from raw GCS buffer (host/stage load helper)
extern "C" void CL_CDECL CL_Stage_ApplyGcsLightingFromBuf(const uint8_t* gcs_buf, uint32_t gcs_size) {
  reset_light_template_defaults();
  uint8_t* rig = CL_GLOBAL_PTR(uint8_t, g_StageLightRig, 0x00af5f28);
  CL_LightRig_InitFromTemplate(rig, CL_GLOBAL_PTR(float, g_StageLightTemplate, 0x006037a0));
  CL_LightRig_UpdateDir(rig, 3);
  CL_LightRig_SyncSceneLights(rig);
  if (gcs_buf && gcs_size >= 0x20U) {
    uint32_t off1 = 0U;
    memcpy(&off1, gcs_buf + 8U, 4U);
    if (off1 > gcs_size || off1 < 0x10U) off1 = gcs_size;
    const uint8_t* p = gcs_buf + 0x10U;
    const uint8_t* end = gcs_buf + off1;
    while (p < end) {
      if (p[0] == 0x25U && p + 0x10U <= end) p = CL_Gcs_CmdAmbient(p);
      else if (p[0] == 0x26U && p + 0x14U <= end) p = CL_Gcs_CmdDirLight(p);
      else break;
    }
  }
  CL_Scene_ApplyStageLighting();
}

// 0x004ec650 FUN_004ec650 (CL_SceneModel_CreateAndAttach)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_SceneModel_CreateAndAttach(
    void* obj_ptr, void* cpc0, void* cpc1, void* cpc2, void* cpc3,
    int32_t anim_idx, uint16_t slot_tag) {
  uint8_t* obj = reinterpret_cast<uint8_t*>(obj_ptr);
  memcpy(obj + 0x1c4, &slot_tag, 2);
  void* cpc_arr[4] = { cpc0, cpc1, cpc2, cpc3 };
  uint32_t zero = 0U;
  memcpy(obj + 0x6e0, &zero, 4);

  for (int i = 0; i < 4; ++i) {
    uint8_t* cp = reinterpret_cast<uint8_t*>(cpc_arr[i]);
    uint32_t val_h = 0U;
    if (!cp) { /* 0x4ec6a0: cmp %esi,%ecx; jne 0x4ec6ac */
      memcpy(&val_h, obj + 0x6d0, 4);
    } else if (anim_idx != 0xff) {
      uint32_t anim_off = 0U;
      memcpy(&anim_off, cp + anim_idx * 4, 4);
      if (anim_off != 0U) {
        if (i == 0) {
          const uint32_t p7e4 = cl_ptr32_encode(obj + 0x7e4);
          memcpy(obj + 0x6e0, &p7e4, 4);
        }
        val_h = cl_ptr32_encode(cp + anim_off + 0xd0U);
      }
    }
    memcpy(obj + 0x6d0 + i * 4, &val_h, 4);
  }

  for (int i = 0; i < 4; ++i) {
    if (!cpc_arr[i]) continue; /* 0x4ec6ea: cmp %esi,%eax; je 0x4ec963 */
    void* tmpl = nullptr;
    if (CL_SceneModel_AllocTemplate(&tmpl, cpc_arr[i]) == 0U) continue;
    const uint32_t tmpl_h = cl_ptr32_encode(tmpl);
    memcpy(obj + 0x6e4 + i * 4, &tmpl_h, 4);

    uint8_t* t = reinterpret_cast<uint8_t*>(tmpl);
    uint32_t gcnt = 0U, garr_h = 0U;
    memcpy(&gcnt, t + 0x34, 4);
    memcpy(&garr_h, t + 0x30, 4);
    uint8_t* garr = cl_ptr32_decode<uint8_t>(garr_h);
    const uint32_t one = 1U;
    for (uint32_t g = 0; g < gcnt && garr; ++g) {
      memcpy(garr + g * 0x2cU + 0x24U, &one, 4);
    }

    uint8_t* hdr = cl_ptr32_decode<uint8_t>(*reinterpret_cast<const uint32_t*>(t + 4));
    uint32_t mesh_off = 0U;
    if (hdr) memcpy(&mesh_off, hdr + 0x28, 4);
    uint8_t* mesh_defs = pac_ptr_at(hdr, mesh_off);

    bool has_vcol = false;
    float vcol_scale = 1.0f;
    memcpy(&vcol_scale, &CL_GLOBAL_VAR(uint32_t, g_D3DRenderMode, 0x005d75ec), 4);
    for (uint32_t g = 0; g < gcnt && garr; ++g) {
      uint8_t* grp = garr + g * 0x2cU;
      uint32_t pc = 0U, ph = 0U;
      memcpy(&pc, grp + 4, 4);
      memcpy(&ph, grp + 0, 4);
      uint8_t* p_arr = pac_ptr_at(hdr, ph);
      for (uint32_t p = 0; p < pc && p_arr; ++p) {
        uint8_t* desc = p_arr + p * 0x24U;
        uint32_t d_vcnt = 0U, d_fvf = 0U, d_stride = 0U, d_vh = 0U;
        memcpy(&d_vh, desc + 0x00, 4);
        memcpy(&d_vcnt, desc + 0x04, 4);
        memcpy(&d_fvf, desc + 0x14, 4);
        memcpy(&d_stride, desc + 0x1c, 4);
        if ((d_fvf & 0x40U) != 0U) {
          has_vcol = true;
          uint8_t* vp = pac_ptr_at(hdr, d_vh);
          for (uint32_t v = 0; v < d_vcnt && vp; ++v) {
            uint8_t* cptr = reinterpret_cast<uint8_t*>(
                CL_Fvf_GetFieldPtr(vp + v * d_stride, d_fvf, 0x40U));
            if (cptr) {
              for (int ch = 0; ch < 3; ++ch) {
                const float scaled = static_cast<float>(cptr[ch]) * vcol_scale;
                const int32_t iv = static_cast<int32_t>(scaled);
                cptr[ch] = static_cast<uint8_t>(iv > 255 ? 255 : iv);
              }
            }
          }
        }
      }
    }

    void* mdl = nullptr;
    CL_SceneObj_AllocTyped(&mdl, tmpl, 1U, 0x148U, 1U);
    const uint32_t mdl_h = cl_ptr32_encode(mdl);
    memcpy(obj + 0x6f4 + i * 4, &mdl_h, 4);
    if (has_vcol && mdl) {
      const uint32_t ones[4] = {0x3f800000U, 0x3f800000U, 0x3f800000U, 0x3f800000U};
      CL_Vec3_Copy(reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(mdl) + 0xa0), ones);
    }
    void* node = nullptr;
    CL_SceneObj_AllocTyped(&node, nullptr, 6U, 0xe0U, 1U);
    const uint32_t node_h = cl_ptr32_encode(node);
    memcpy(obj + 0x704 + i * 4, &node_h, 4);
    CL_SceneModel_AddRefLink(node, mdl, 1U);

    if (i == 0 && mesh_defs) {
      memset(obj + 0x7e4, 0, 0xd0U);
      const uint8_t* ix = CL_GLOBAL_PTR(uint8_t, g_SceneStageBboxIdxX, 0x005d75f0);
      const uint8_t* iy = CL_GLOBAL_PTR(uint8_t, g_SceneStageBboxIdxY, 0x005d75f8);
      const uint8_t* iz = CL_GLOBAL_PTR(uint8_t, g_SceneStageBboxIdxZ, 0x005d7600);
      uint32_t* dst_b = reinterpret_cast<uint32_t*>(obj + 0x7e4);
      for (int c = 0; c < 8; ++c) {
        memcpy(&dst_b[0], mesh_defs + 0x160U + static_cast<size_t>(ix[c]) * 12U, 4);
        memcpy(&dst_b[1], mesh_defs + 0x164U + static_cast<size_t>(iy[c]) * 12U, 4);
        memcpy(&dst_b[2], mesh_defs + (static_cast<size_t>(iz[c]) + 0x1eU) * 12U, 4);
        dst_b[3] = 0x3f800000U;
        dst_b += 4;
      }
    }
  }
  return 1U;
}

// 0x004eef40 FUN_004eef40 (CL_StageTile_InitTileMesh)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_StageTile_InitTileMesh(void* obj_ptr, void* mesh_ptr, int32_t col, int32_t row) {
  uint32_t* p = reinterpret_cast<uint32_t*>(obj_ptr);
  const float x = static_cast<float>(col) * 128.0f - 1024.0f;
  const float z = static_cast<float>(row) * 128.0f - 1024.0f;
  p[0] = 0U; p[1] = 0U; p[2] = 0U;
  p[3] = 0x3f800000U;
  memcpy(&p[4], &x, 4);
  p[5] = 0U;
  memcpy(&p[6], &z, 4);
  p[7] = 0x3f800000U;
  p[0x70] = 0x80808080U;
  CL_SceneModel_CreateAndAttach(obj_ptr, mesh_ptr, nullptr, nullptr, nullptr, 0, 0x10U);
  uint8_t* b = reinterpret_cast<uint8_t*>(obj_ptr);
  b[0x1cd] = 0U;
  b[0x1cc] = 0xf0U;
}

// 0x004eefc0 FUN_004eefc0 (CL_Stage_LoadPacMeshes)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Stage_LoadPacMeshes(void* stage_ptr, int32_t stage_idx) {
  char pac_path[64]{};
  snprintf(pac_path, sizeof(pac_path), "BG\\ST%02d.PAC", stage_idx);
  const uint32_t fsz = CL_VfsGetFileSize(pac_path);
  void* pac_buf = CL_VfsPool_Alloc(fsz, 0);
  if (pac_buf && CL_VfsReadFile(pac_path, pac_buf) == -1) {
    CL_VfsPool_Free(pac_buf, 0);
    pac_buf = nullptr;
  }
  if (!pac_buf) return 0U; /* 0x4ef026: test %eax,%eax; jne 0x4ef034 */

  uint8_t* pac = reinterpret_cast<uint8_t*>(pac_buf);
  uint8_t* stage = reinterpret_cast<uint8_t*>(stage_ptr);
  const uint32_t pac_h = cl_ptr32_encode(pac);
  memcpy(stage + 0x2907 * 4, &pac_h, 4);
  memcpy(stage + 0x2908 * 4, &pac_h, 4);
  CL_GLOBAL_VAR(uintptr_t, g_StagePacPtr, 0x00a694c0) = reinterpret_cast<uintptr_t>(pac);
  CL_GLOBAL_VAR(uintptr_t, g_StagePacHeader, 0x00a69504) = reinterpret_cast<uintptr_t>(pac);

  uint32_t p04 = 0U, p08 = 0U, p30 = 0U, p34 = 0U, p38 = 0U;
  memcpy(&p04, pac + 0x04, 4);
  memcpy(&p08, pac + 0x08, 4);
  memcpy(&p30, pac + 0x30, 4);
  memcpy(&p34, pac + 0x34, 4);
  memcpy(&p38, pac + 0x38, 4);
  const uint32_t gcs_sub_h = cl_ptr32_encode(pac + p04);
  memcpy(stage + 0, &gcs_sub_h, 4);

  const uint32_t tex0_sz = p34 - p30;
  uint8_t* tex0_ptr = (tex0_sz != 0U) ? (pac + p30) : nullptr;
  CL_GLOBAL_VAR(uint32_t, g_ScenePacStageSlot, 0x00a69514) = cl_ptr32_encode(tex0_ptr);
  CL_GLOBAL_VAR(uint32_t, g_ScenePacTexCount, 0x00a69518) = tex0_sz;

  const uint32_t tex1_sz = p38 - p34;
  uint8_t* tex1_ptr = (tex1_sz != 0U) ? (pac + p34) : nullptr;

  if (p38 != 0U) {
    uint8_t* sky = stage + 0x290a * 4;
    memset(sky, 0, 0x22e * 4);
    sky[0x297b * 4 - 0x290a * 4] |= 8U;
    uint32_t c_m = 0x80808080U, f_1 = 0x3f800000U, f_0 = 0U;
    memcpy(stage + 0x297a * 4, &c_m, 4);
    for (int k = 0; k < 4; ++k) memcpy(stage + (0x2912 + k) * 4, &f_1, 4);
    memcpy(stage + 0x290e * 4, &f_0, 4);
    memcpy(stage + 0x290f * 4, &f_0, 4);
    memcpy(stage + 0x2910 * 4, &f_0, 4);
    memcpy(stage + 0x2911 * 4, &f_1, 4);

    if (stage_idx == 0x12 || stage_idx == 0x13 || stage_idx == 0x14 || stage_idx == 0x1e || stage_idx == 0x24) {
      CL_GLOBAL_VAR(uint32_t, g_D3DRenderMode, 0x005d75ec) = 0U;
    } else {
      CL_GLOBAL_VAR(uint32_t, g_D3DRenderMode, 0x005d75ec) = 0x3f800000U;
    }
    CL_SceneModel_CreateAndAttach(sky, pac + p38, nullptr, nullptr, nullptr, 0, 8U);
    CL_GLOBAL_VAR(uint32_t, g_D3DRenderMode, 0x005d75ec) = 0x3f800000U;
    uint32_t tmpl_h = 0U;
    memcpy(&tmpl_h, stage + 0x2ac3 * 4, 4);
    void* tmpl_p = cl_ptr32_decode(tmpl_h);
    CL_StageTex_ReleasePair(tmpl_p);
    CL_StageTex_CreatePair(tmpl_p, tex1_ptr, tex1_sz, 0, 1U);
  }

  memset(CL_GLOBAL_PTR(uint32_t, g_StageTileClear, 0x00a690b8), 0, 0x100U * sizeof(uint32_t));
  {
    const float f_neg512 = -512.0f;
    memcpy(&CL_GLOBAL_VAR(uint32_t, g_StageTileBaseTag, 0x00a694b8), &f_neg512, 4U);
  }
  CL_GLOBAL_VAR(int32_t, g_StageTileCursor, 0x00a694bc) = 0xf;

  uint8_t* tile_ids = (pac + p04) + 0xf4;
  uint8_t* grid_row = stage + 0x2581 * 4;
  for (int32_t row = 0xf; row >= 0; --row) {
    uint8_t* tile = grid_row;
    for (int32_t col = 0; col < 0x10; ++col) {
      CL_Stage_SetupTileSlot(tile, tile_ids[col]);
      uint32_t mesh0_slot = 0U;
      memcpy(&mesh0_slot, tile + 9 * 4, 4);
      if (mesh0_slot != 0U) {
        void* tile_obj = CL_VfsPool_Alloc(0x8b8U, 0);
        if (!tile_obj) return 0U; /* 0x4ef1cc: test %eax,%eax; je 0x4ef02a */
        const uint32_t to_h = cl_ptr32_encode(tile_obj);
        memcpy(tile, &to_h, 4);
        {
          const float f_rm = (CL_GLOBAL_VAR(uint32_t, g_ConfigDrawMode, 0x00a5d148) == 1U) ? 0.6f : 1.0f;
          memcpy(&CL_GLOBAL_VAR(uint32_t, g_D3DRenderMode, 0x005d75ec), &f_rm, 4U);
        }
        CL_StageTile_InitTileMesh(tile_obj, pac_ptr_at(pac, mesh0_slot), col, row);
        uint32_t tmpl_h = 0U;
        memcpy(&tmpl_h, reinterpret_cast<uint8_t*>(tile_obj) + 0x6e4, 4);
        void* tmpl_p = cl_ptr32_decode(tmpl_h);
        CL_StageTex_ReleasePair(tmpl_p);
        if (CL_GLOBAL_VAR(uint32_t, g_ConfigDrawMode, 0x00a5d148) == 1U) {
          CL_StageTex_CreateBumpOnly(tmpl_p, tex0_ptr, tex0_sz, 1, 8U);
        } else {
          CL_StageTex_CreatePair(tmpl_p, tex0_ptr, tex0_sz, 1, 8U);
        }
        const uint8_t sub_cnt = tile[0x14 * 4];
        for (uint8_t s = 0; s < sub_cnt; ++s) {
          uint32_t sub_slot = 0U;
          memcpy(&sub_slot, tile + (10 + s) * 4, 4);
          if (sub_slot != 0U) {
            void* sub_obj = CL_VfsPool_Alloc(0x8b8U, 0);
            if (!sub_obj) return 0U; /* 0x4ef269: test %eax,%eax; je 0x4ef02a */
            const uint32_t so_h = cl_ptr32_encode(sub_obj);
            memcpy(tile + (1 + s) * 4, &so_h, 4);
            CL_StageTile_InitTileMesh(sub_obj, pac_ptr_at(pac, sub_slot), col, row);
          }
        }
      }
      tile += 0x28 * 4;
    }
    grid_row -= 0xa00;
    tile_ids -= 0x10;
  }

  void* reloc_hdr = pac + p08;
  const uint32_t rh = cl_ptr32_encode(reloc_hdr);
  memcpy(stage + 0x2901 * 4, &rh, 4);
  CL_Pac_Relocate(reloc_hdr);
  return 1U;
}

} // namespace cl_decomp
