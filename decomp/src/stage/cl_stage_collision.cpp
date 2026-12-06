#include "cl_port_guard.h"
#include "cl_types.h"
#include "cl_globals.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

namespace cl_decomp {

// Vector & math helpers (cl_cpc_anim.cpp)
extern "C" void CL_CDECL CL_Vec3_Add(float* out, const float* a, const float* b);
extern "C" void CL_CDECL CL_Vec3_Sub(float* out, const float* a, const float* b);
extern "C" void CL_CDECL CL_Vec3_Copy(float* dst, const float* src);
extern "C" void CL_CDECL CL_Vec3_ScaleRaw(float* out, const float* v, float scale);
extern "C" float* CL_CDECL CL_Vec3_Normalize(float* out, const float* in);
extern "C" float CL_CDECL CL_Vec3_Length(const float* v);
extern "C" void CL_CDECL CL_Vec3_CrossVec4(float* out, const float* a, const float* b);
extern "C" void CL_CDECL CL_Vec4_Copy(void* dst, const void* src);
extern "C" void CL_CDECL CL_Vec4_Add(float* out, const float* a, const float* b);
extern "C" void CL_CDECL CL_Vec4_Sub(float* out, const float* a, const float* b);
extern "C" void CL_CDECL CL_Vec4_Scale(float* out, const float* v, float scale);
extern "C" void CL_CDECL CL_Vec4_AddProxy(float* out, const float* a, const float* b);
extern "C" void CL_CDECL CL_Vec4_SubProxy(float* out, const float* a, const float* b);
extern "C" uint32_t CL_CDECL CL_Fx_RandVec3Range(float* out4, float range); // 0x004fd350
extern "C" void CL_CDECL CL_Vec3_ScaleKeepW(float* out4, const float* in4, float s);
extern "C" float CL_CDECL CL_Vec3_SetLen(float* out4, const float* in4, float target_len);
extern "C" float CL_CDECL CL_Math_Fmin(float a, float b);
extern "C" float CL_CDECL CL_Math_Fmax(float a, float b);
extern "C" void CL_CDECL CL_TempMat_Identity(void);
extern "C" void CL_CDECL CL_TempMat_Load(const float* m);
extern "C" void CL_CDECL CL_TempMat_TransformVec3Mat(float* out4, const float* in3);
extern "C" void CL_CDECL CL_Mat4_InvRigid(float* out16, const float* in16);
extern "C" void CL_CDECL CL_Mat4_MulRev(float* out16, const float* a16, const float* b16);
extern "C" void CL_CDECL CL_Vec3_TransformPoint4x3(float* out4, const float* mat16, const float* in3);
extern "C" float CL_CDECL CL_Vec3_DotRaw(const float* a, const float* b);
extern "C" void CL_CDECL CL_Vec3_NormalizeThunk(float* out4, const float* in4);
extern "C" void CL_CDECL CL_Cpc_ClearEventTrackA(void* actor_obj);
extern "C" void CL_CDECL CL_Cpc_ClearEventTrackB(void* actor_obj);
extern "C" void CL_CDECL CL_Cpc_AdvanceMotionBlend(void* actor_obj);
extern "C" uint32_t CL_CDECL CL_Combat_ResolveHitAndTrigger(void* actor);
extern "C" uint32_t CL_CDECL CL_Enemy_FindNearestTarget(void* actor, float min_range, float max_range, float half_fov);

namespace {

// helper: portable global work-buffer slot accessor
inline uint8_t* menu_slot_u8(uint32_t va) {
  return reinterpret_cast<uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_MenuSlotData, 0x00ad2a38)) +
         (va - 0x00ad2a38U);
}

// helper: decode cl_ptr32 handle or PAC-relative offset into pointer
inline uint8_t* decode_slot_or_ptr32(uint32_t raw_or_h) {
  if (raw_or_h == 0U) return nullptr;
#if INTPTR_MAX == INT32_MAX
  return reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(raw_or_h));
#else
  if ((raw_or_h & 0x80000000U) != 0U) {
    return cl_ptr32_decode<uint8_t>(raw_or_h);
  }
  const uintptr_t pac_base = CL_GLOBAL_VAR(uintptr_t, g_StagePacPtr, 0x00a694c0);
  return (pac_base != 0U)
      ? reinterpret_cast<uint8_t*>(pac_base + static_cast<uintptr_t>(raw_or_h))
      : cl_ptr32_decode<uint8_t>(raw_or_h);
#endif
}

// helper: unaligned read uint32_t
inline uint32_t rd_u32(const void* p, size_t off) {
  uint32_t v = 0U;
  memcpy(&v, static_cast<const uint8_t*>(p) + off, 4U);
  return v;
}
// helper: unaligned read uint16_t
inline uint16_t rd_u16(const void* p, size_t off) {
  uint16_t v = 0U;
  memcpy(&v, static_cast<const uint8_t*>(p) + off, 2U);
  return v;
}
// helper: unaligned read int16_t
inline int16_t rd_i16(const void* p, size_t off) {
  return static_cast<int16_t>(rd_u16(p, off));
}
// helper: unaligned read float
inline float rd_f32(const void* p, size_t off) {
  float v = 0.0f;
  memcpy(&v, static_cast<const uint8_t*>(p) + off, 4U);
  return v;
}
// helper: unaligned write uint32_t
inline void wr_u32(void* p, size_t off, uint32_t v) {
  memcpy(static_cast<uint8_t*>(p) + off, &v, 4U);
}
// helper: unaligned write uint16_t
inline void wr_u16(void* p, size_t off, uint16_t v) {
  memcpy(static_cast<uint8_t*>(p) + off, &v, 2U);
}
// helper: unaligned write float
inline void wr_f32(void* p, size_t off, float v) {
  memcpy(static_cast<uint8_t*>(p) + off, &v, 4U);
}

// helper: 3D vector dot product
inline float vec3_dot(const float* a, const float* b) {
  return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

// helper: scale 3D vector into output
inline void vec3_scale(float* out, const float* v, float s) {
  const float x = v[0] * s;
  const float y = v[1] * s;
  const float z = v[2] * s;
  out[0] = x;
  out[1] = y;
  out[2] = z;
}

// helper: convert world X/Z coordinate to 128-unit stage tile index (x87 __ftol + 1024.0f >> 7)
inline int32_t world_coord_to_tile(float c) {
  return static_cast<int32_t>(c + 1024.0f) >> 7;
}

// helper: decode portable cl_ptr32 handle
inline void* decode_fn_or_obj(uint32_t h) {
  return cl_ptr32_decode<void>(h);
}

} // namespace

// 0x0042ed00 FUN_0042ed00 (CL_Deferred_LinkNode)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Deferred_LinkNode(void* node) {
  uint32_t* head32 = reinterpret_cast<uint32_t*>(menu_slot_u8(0x00ad6350U));
  wr_u32(node, 0U, *head32);
  *head32 = cl_ptr32_encode(node);
}

// 0x0042ed20 FUN_0042ed20 (CL_Deferred_FlushCallbacks)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Deferred_FlushCallbacks(void) {
  const uint32_t paused = CL_GLOBAL_VAR(uint32_t, g_GameUpdatePhase, 0x00acad58);
  if (paused != 0U) return;
  uint32_t cur_h = *reinterpret_cast<const uint32_t*>(menu_slot_u8(0x00ad6350U));
  while (cur_h != 0U) {
    uint8_t* node = cl_ptr32_decode<uint8_t>(cur_h);
    typedef void (*CLDeferredFn)(void*);
    CLDeferredFn fn = reinterpret_cast<CLDeferredFn>(decode_fn_or_obj(rd_u32(node, 4U)));
    void* arg = cl_ptr32_decode<void>(rd_u32(node, 8U));
    if (fn) fn(arg);
    cur_h = rd_u32(node, 0U);
  }
}

// 0x0042ed50 FUN_0042ed50 (CL_Deferred_QueuePush)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Deferred_QueuePush(void (*fn)(void*), void* arg) {
  int32_t& cnt = CL_GLOBAL_VAR(int32_t, g_DeferredCallCount, 0x00678978);
  if (cnt >= 0xfa) return;
  uint32_t* pool = CL_GLOBAL_PTR(uint32_t, g_DeferredCallPool, 0x006779d8);
  uint32_t* slot = pool + static_cast<size_t>(cnt) * 4U;
  slot[1] = cl_ptr32_encode(reinterpret_cast<const void*>(fn));
  slot[2] = cl_ptr32_encode(arg);
  CL_Deferred_LinkNode(slot);
  ++cnt;
}

// 0x004eaf20 FUN_004eaf20 (CL_Handle_Alloc)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Handle_Alloc(void* obj) {
  uint8_t* pool = CL_GLOBAL_PTR(uint8_t, g_HudSpritePoolB, 0x00a679a8);
  const uint16_t free_cnt = rd_u16(pool, 0xa08U); // 0x00a683b0
  if (free_cnt == 0U) {
    typedef void (*CLOverflowFn)(void);
    CLOverflowFn cb = reinterpret_cast<CLOverflowFn>(decode_fn_or_obj(rd_u32(pool, 0U)));
    if (cb) cb();
    return 0U;
  }
  uint8_t head_idx = static_cast<uint8_t>(rd_u16(pool, 0xa04U)); // 0x00a683ac
  const uint16_t slot_idx = rd_u16(pool, 0x804U + static_cast<size_t>(head_idx) * 2U); // 0x00a681ac
  head_idx = static_cast<uint8_t>(head_idx + 1U);
  wr_u16(pool, 0xa04U, head_idx);
  uint8_t* entry = pool + 4U + static_cast<size_t>(slot_idx) * 8U; // 0x00a679ac + idx*8
  wr_u32(entry, 4U, cl_ptr32_encode(obj));
  wr_u16(pool, 0xa08U, static_cast<uint16_t>(free_cnt - 1U));
  return rd_u32(entry, 0U);
}

// 0x004eaf80 FUN_004eaf80 (CL_Handle_Free)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Handle_Free(uint32_t handle) {
  if (handle == 0U) return;
  uint8_t* pool = CL_GLOBAL_PTR(uint8_t, g_HudSpritePoolB, 0x00a679a8);
  const uint16_t slot_idx = static_cast<uint16_t>(handle & 0xffU);
  const uint32_t next_gen = handle + 0x100U;
  wr_u32(pool, 4U + static_cast<size_t>(slot_idx) * 8U, next_gen);
  if ((next_gen & 0xffffff00U) != 0U) {
    const uint8_t head_prev = static_cast<uint8_t>(rd_u16(pool, 0xa04U) - 1U);
    wr_u16(pool, 0xa04U, head_prev);
    wr_u16(pool, 0x804U + static_cast<size_t>(head_prev) * 2U, slot_idx);
  } else {
    const uint8_t tail_next = static_cast<uint8_t>(rd_u16(pool, 0xa06U) + 1U);
    wr_u16(pool, 0xa06U, tail_next);
    wr_u16(pool, 0x804U + static_cast<size_t>(tail_next) * 2U, slot_idx);
  }
  wr_u16(pool, 0xa08U, static_cast<uint16_t>(rd_u16(pool, 0xa08U) + 1U));
}

// 0x004eb000 FUN_004eb000 (CL_Handle_Resolve)
// @verified: emu_ab
// @vita: yes
extern "C" void* CL_CDECL CL_Handle_Resolve(uint32_t handle) {
  const uint8_t* pool = CL_GLOBAL_PTR(uint8_t, g_HudSpritePoolB, 0x00a679a8);
  const uint32_t slot_idx = handle & 0xffU;
  const uint8_t* entry = pool + 4U + static_cast<size_t>(slot_idx) * 8U;
  if (rd_u32(entry, 0U) == handle) {
    return cl_ptr32_decode<void>(rd_u32(entry, 4U));
  }
  return nullptr;
}

// 0x00502a30 FUN_00502a30 (CL_Actors_SyncPrevPos)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Actors_SyncPrevPos(void) {
  if (CL_GLOBAL_VAR(uint32_t, g_GameUpdatePhase, 0x00acad58) != 0U) return;
  uint32_t cur_h = *reinterpret_cast<const uint32_t*>(menu_slot_u8(0x00ad6160U));
  while (cur_h != 0U) {
    uint8_t* act = cl_ptr32_decode<uint8_t>(cur_h);
    // 0x00502a4c..0x00502a7c: compute frame displacement +0x1e4 = sub(+0x750, +0x224), then copy +0x750 -> +0x224
    CL_Vec4_SubProxy(reinterpret_cast<float*>(act + 0x1e4U),
                     reinterpret_cast<const float*>(act + 0x750U),
                     reinterpret_cast<const float*>(act + 0x224U));
    CL_Vec4_Copy(act + 0x224U, act + 0x750U);
    // 0x00502a7d..0x00502ac2: extract floor surface tag16 (+0x1e24) and lookup surface table (+0x1de0)
    const uint32_t fl_h = rd_u32(act, 0x1de8U);
    if (fl_h != 0U) {
      const uint8_t* tri = cl_ptr32_decode<uint8_t>(fl_h);
      if (tri) {
        const uint64_t f64 = (static_cast<uint64_t>(rd_u32(tri, 4U)) << 32) | rd_u32(tri, 0U);
        const uint32_t shift = ((rd_u32(act, 0x1decU) & 2U) != 0U) ? 0x30U : 0x20U;
        const uint16_t tag16 = static_cast<uint16_t>((f64 >> shift) & 0xffffU);
        wr_u16(act, 0x1e24U, tag16);
        const uint32_t surf_idx = (static_cast<uint32_t>(tag16) >> 8U) & 0xfU;
        uint32_t surf_val = 0U;
        memcpy(&surf_val, menu_slot_u8(0x00ad61e8U + surf_idx * 4U), 4U);
        wr_u32(act, 0x1de0U, surf_val);
      }
    }
    // 0x00502ac3..0x00502acb: skip collision-counter/hit/timer updates when act[0x1d3] != 0
    if (act[0x1d3] == 0U) {
      // 0x00502ad1..0x00502ae7: wall-contact stuck counter (+0x1e02) driven by wall-hit byte (+0x186)
      if (act[0x186] != 0U) {
        wr_u16(act, 0x1e02U, static_cast<uint16_t>(rd_u16(act, 0x1e02U) + 1U));
      } else {
        wr_u16(act, 0x1e02U, 0U);
      }
      // 0x00502aee..0x00502b12: actor-push stuck counter (+0x1e04) driven by (+0x187)
      if (act[0x187] != 0U) {
        wr_u16(act, 0x1e04U, static_cast<uint16_t>(rd_u16(act, 0x1e04U) + 1U));
      } else {
        wr_u16(act, 0x1e04U, 0U);
      }
      // 0x00502b06..0x00502b34: latch +0x187 into +0x195 and clear +0x186, +0x187
      act[0x195] = static_cast<uint8_t>(act[0x195] | act[0x187]);
      act[0x186] = 0U;
      act[0x187] = 0U;
      // 0x00502b35..0x00502b50
      if ((act[0x185] & 2U) != 0U) {
        act[0x185] = static_cast<uint8_t>(act[0x185] & 0xfdU);
        act[0x18e] = static_cast<uint8_t>(act[0x18e] + 1U);
      }
      // 0x00502b50..0x00502b85
      if ((act[0x185] & 1U) != 0U) {
        act[0x185] = static_cast<uint8_t>(act[0x185] & 0xfeU);
        CL_Combat_ResolveHitAndTrigger(act);
        wr_u32(act, 0x19cU, 0U);
        const uint8_t* hit_tbl = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x1e2cU));
        if (hit_tbl) {
          wr_u16(act, 0x1e3eU, rd_u16(hit_tbl, 0x0eU));
        }
      }
      // 0x00502b85..0x00502bab
      wr_u32(act, 0x1e18U, 0U);
      uint16_t t_flash = rd_u16(act, 0x1e3eU);
      if (t_flash != 0U) {
        --t_flash;
        wr_u16(act, 0x1e3eU, t_flash);
        if (t_flash == 0U) wr_u16(act, 0x1dfeU, 0U);
      }
      // 0x00502bab..0x00502bcd
      uint16_t t_1e06 = rd_u16(act, 0x1e06U);
      if (t_1e06 != 0U) {
        --t_1e06;
        wr_u16(act, 0x1e06U, t_1e06);
        if (t_1e06 == 0U) wr_u16(act, 0x1e08U, 0xffffU);
      }
    }
    // 0x00502bcd..0x00502c36: hit-shake offset (+0x214) via CL_Fx_RandVec3Range(0.55f)
    if (act[0x1e20] != 0U) {
      act[0x1e20] = static_cast<uint8_t>(act[0x1e20] - 1U);
      CL_Fx_RandVec3Range(reinterpret_cast<float*>(act + 0x214U), 0.55f);
    } else {
      memset(act + 0x214U, 0, 16U);
    }
    cur_h = rd_u32(act, 0x0cU);
  }
}

// 0x00502c50 FUN_00502c50 (CL_Actors_SyncDesc6C)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Actors_SyncDesc6C(void) {
  uint32_t cur_h = *reinterpret_cast<const uint32_t*>(menu_slot_u8(0x00ad6160U));
  while (cur_h != 0U) {
    uint8_t* act = cl_ptr32_decode<uint8_t>(cur_h);
    const uint8_t* desc = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x1dc8U));
    if (desc) {
      wr_u32(act, 0x1e54U, rd_u32(desc, 0x6cU));
    }
    cur_h = rd_u32(act, 0x0cU);
  }
}

// 0x00502c70 FUN_00502c70 (CL_Actors_TickAll)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Actors_TickAll(void) {
  if (CL_GLOBAL_VAR(uint32_t, g_GameUpdatePhase, 0x00acad58) != 0U) return;
  uint32_t cur_h = *reinterpret_cast<const uint32_t*>(menu_slot_u8(0x00ad6160U));
  uint16_t seq = 0U;
  while (cur_h != 0U) {
    uint8_t* act = cl_ptr32_decode<uint8_t>(cur_h);
    const uint32_t next_h = rd_u32(act, 0x0cU);
    *reinterpret_cast<uint32_t*>(menu_slot_u8(0x00ad6168U)) = next_h;
    ++seq;
    wr_u16(act, 4U, seq);
    typedef void (*CLActorTickFn)(void*);
    CLActorTickFn tick_fn = reinterpret_cast<CLActorTickFn>(decode_fn_or_obj(rd_u32(act, 0x1c4U)));
    if (tick_fn) {
      tick_fn(act);
    }
    cur_h = *reinterpret_cast<const uint32_t*>(menu_slot_u8(0x00ad6168U));
  }
}

// 0x00502cb0 FUN_00502cb0 (CL_Actors_AdvanceMotionAll)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Actors_AdvanceMotionAll(void) {
  if (CL_GLOBAL_VAR(uint32_t, g_GameUpdatePhase, 0x00acad58) != 0U) return;
  uint32_t cur_h = *reinterpret_cast<const uint32_t*>(menu_slot_u8(0x00ad6160U));
  while (cur_h != 0U) {
    uint8_t* act = cl_ptr32_decode<uint8_t>(cur_h);
    if (act[0x1e] == 0U && (act[0x1f] & 0x80U) != 0U) {
      CL_Cpc_AdvanceMotionBlend(act);
    }
    cur_h = rd_u32(act, 0x0cU);
  }
}

// 0x00502d40 FUN_00502d40 (CL_Stage_RaySegPlaneTest)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_Stage_RaySegPlaneTest(
    float* out_hit, float* out_t, const float* p0, const float* dir, const float* plane4) {
  const float denom = CL_Vec3_DotRaw(plane4, dir);
  if (denom == 0.0f) return 0;
  const float num = CL_Vec3_DotRaw(plane4, p0) + plane4[3];
  const float t = -(num / denom);
  *out_t = t;
  float hit[4];
  CL_Vec4_Scale(hit, dir, t);
  CL_Vec4_Add(hit, hit, p0);
  hit[3] = 1.0f;
  CL_Vec4_Copy(out_hit, hit);
  return 1;
}

// 0x00502de0 FUN_00502de0 (CL_Stage_PointInConvexPoly)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_Stage_PointInConvexPoly(
    const float* pt, const float* poly_normal, const float* verts, int32_t n_verts) {
  int32_t prev_idx = n_verts - 1;
  for (int32_t i = 0; i < n_verts; ++i) {
    const float* v_cur = verts + static_cast<size_t>(i) * 4U;
    const float* v_prev = verts + static_cast<size_t>(prev_idx) * 4U;
    float edge[4], to_pt[4], cr[4];
    CL_Vec3_Sub(edge, v_cur, v_prev);
    CL_Vec3_Sub(to_pt, pt, v_prev);
    CL_Vec3_CrossVec4(cr, edge, to_pt);
    if (CL_Vec3_DotRaw(cr, poly_normal) > 0.0f) {
      return 0;
    }
    prev_idx = i;
  }
  return 1;
}

// 0x00503430 FUN_00503430 (CL_Actors_CheckAttackOverlap)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_Actors_CheckAttackOverlap(void* act_a, void* act_b) {
  uint8_t* a = static_cast<uint8_t*>(act_a);
  uint8_t* b = static_cast<uint8_t*>(act_b);
  int32_t any_hit = 0;
  const uint8_t na = a[0x1e21];
  const uint8_t nb = b[0x1e21];
  for (uint8_t ia = 0U; ia < na; ++ia) {
    const uint8_t* sa = cl_ptr32_decode<uint8_t>(rd_u32(a, 0x1e28U)) + static_cast<size_t>(ia) * 0x20U;
    const float* pos_a = reinterpret_cast<const float*>(a + 0x750U);
    for (uint8_t ib = 0U; ib < nb; ++ib) {
      const uint8_t* sb = cl_ptr32_decode<uint8_t>(rd_u32(b, 0x1e28U)) + static_cast<size_t>(ib) * 0x20U;
      float ca[3], cb[3], diff[4];
      const float* pos_b = reinterpret_cast<const float*>(b + 0x750U);
      CL_Vec3_Copy(ca, pos_a);
      ca[0] += rd_f32(sa, 0x10U);
      ca[1] += rd_f32(sa, 0x14U);
      ca[2] += rd_f32(sa, 0x18U);
      CL_Vec3_Copy(cb, pos_b);
      cb[0] += rd_f32(sb, 0x10U);
      cb[1] += rd_f32(sb, 0x14U);
      cb[2] += rd_f32(sb, 0x18U);
      CL_Vec3_Sub(diff, ca, cb);
      float xz_vec[3] = { diff[0], 0.0f, diff[2] };
      const float xz_dist = CL_Vec3_Length(xz_vec);
      const float sum_r = rd_f32(sa, 0U) + rd_f32(sb, 0U);
      if (sum_r < xz_dist) continue;
      if ((cb[1] + rd_f32(sb, 4U)) > (ca[1] + rd_f32(sa, 8U))) continue;
      if ((ca[1] + rd_f32(sa, 4U)) > (cb[1] + rd_f32(sb, 8U))) continue;

      const float pen = sum_r - xz_dist;
      // 0x0050358e..0x005035a4: no penetration/distance epsilon branch;
      // original always normalizes the full XYZ difference, then clears Y.
      float dir[4] = {};
      CL_Vec3_Normalize(dir, diff); // 0x005035a4 -> 0x00543f70
      dir[1] = 0.0f;             // 0x005035a9
      const float wa = rd_f32(sa, 0x0cU);
      const float wb = rd_f32(sb, 0x0cU);
      const float wsum = wb + wa;
      // Port-only: prevent zero-denominator NaNs reaching the GPU. Original
      // 0x005035b4..0x005035c5 divides directly; never substitute sphere radii.
      if (CL_PORT_GUARD(wsum == 0.0f, "overlap zero weight sum would produce nonfinite geometry")) continue;
      const float push_a = (wb / wsum) * pen;
      const float push_b = (wa / wsum) * pen;
      float va[4];
      CL_Vec3_ScaleRaw(va, dir, push_a);
      CL_Vec3_Add(reinterpret_cast<float*>(a + 0x750U), reinterpret_cast<const float*>(a + 0x750U), va);
      CL_Vec3_ScaleRaw(va, dir, push_b);
      CL_Vec3_Sub(reinterpret_cast<float*>(b + 0x750U), reinterpret_cast<const float*>(b + 0x750U), va);
#if defined(CL_HOST_TEST)
      if (getenv("CL_AUDIT_SWEEP") && (a == reinterpret_cast<uint8_t*>(cl_globals::g_Player0Buf) || b == reinterpret_cast<uint8_t*>(cl_globals::g_Player0Buf))) {
        uint8_t* other = a == reinterpret_cast<uint8_t*>(cl_globals::g_Player0Buf) ? b : a;
        fprintf(stderr, "R2 PUSH other_slot=%u state=%u sub=%u desc=%08x pen=%f dir=%f,%f,%f a=%f,%f b=%f,%f\n", rd_u16(other,0x1ce),other[0x1df7],other[0x1df9],rd_u32(other,0x1dc8),pen,dir[0],dir[1],dir[2],pos_a[0],pos_a[2],pos_b[0],pos_b[2]);
      }
#endif
      any_hit = 1;
    }
  }
  return any_hit;
}

// 0x00503910 FUN_00503910 (CL_Actor_ResetCombatFlags)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Actor_ResetCombatFlags(void* actor_obj, int32_t load_preset) {
  uint8_t* act = static_cast<uint8_t*>(actor_obj);
  act[0x188] = 1U;
  act[0x194] = 1U;
  wr_u32(act, 0xb4U, 0U);
  act[0x186] = 0U;
  act[0x187] = 0U;
  act[0x185] = 0U;
  act[0x189] = 0U;
  act[0x18b] = 0U;
  act[0x18a] = 0U;
  act[0x18c] = 0U;
  wr_u32(act, 0x198U, 0U);
  wr_u16(act, 0x192U, 0x1000U);
  wr_u16(act, 0x190U, 0x1000U);
  wr_u32(act, 0xb8U, 0U);
  act[0x18f] = 0U;
  CL_Cpc_ClearEventTrackB(act);
  CL_Cpc_ClearEventTrackA(act);
  act[0x18e] = 0U;
  wr_u32(act, 0x1a0U, 0U);
  wr_u32(act, 0x19cU, 0U);
  if (load_preset != 0) {
    const int8_t slot_c = static_cast<int8_t>(*menu_slot_u8(0x00ad6374U));
    const uint8_t* tbl_base = cl_ptr32_decode<uint8_t>(*reinterpret_cast<const uint32_t*>(menu_slot_u8(0x00ad62b8U)));
    if (tbl_base) {
      wr_u16(act, 0x192U, rd_u16(tbl_base, 0x100U + static_cast<size_t>(slot_c) * 2U));
    }
  }
  if (act[0x20] == 2U) {
    wr_u32(act, 0x198U, 0x4000U);
  }
}

// 0x005039e0 FUN_005039e0 (CL_Stage_WallTriCheck)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_Stage_WallTriCheck(const uint16_t* data, const float* verts) {
  uint8_t* wc = CL_GLOBAL_PTR(uint8_t, g_WallColScratch, 0x00b1db48);
  float* pos0 = reinterpret_cast<float*>(wc + 0x08U); // 0x00b1db50
  float* pos1 = reinterpret_cast<float*>(wc + 0x18U); // 0x00b1db60
  float* delta = reinterpret_cast<float*>(wc + 0x28U); // 0x00b1db70
  float radius = rd_f32(wc, 0x14U); // 0x00b1db5c
  int32_t any_hit = 0;

  while (data && data[0] != 0U) {
    const uint16_t n_verts = data[0];
    float plane[4];
    CL_Vec4_Copy(plane, verts + static_cast<size_t>(data[1]) * 4U);
    float poly_v[256 * 4];
    for (uint16_t i = 0; i < n_verts && i < 256U; ++i) {
      CL_Vec4_Copy(poly_v + static_cast<size_t>(i) * 4U, verts + static_cast<size_t>(data[2U + i]) * 4U);
    }
    data += 2U + n_verts;

    const float d0 = CL_Vec3_DotRaw(pos0, plane) + plane[3];
    const float d1 = CL_Vec3_DotRaw(pos1, plane) + plane[3];
    if (d0 * d1 >= 0.0f && fabsf(d1) >= radius) {
      continue;
    }

    float hit[4] = {};
    if (rd_u32(wc, 0x68U) /* 0x00b1dbb0 */ != 0U) {
      float push_v[4];
      CL_Vec3_ScaleRaw(push_v, plane, -d1);
      CL_Vec3_Add(hit, push_v, pos1);
    } else {
      float seg_dir[4], t = 0.0f;
      CL_Vec3_Sub(seg_dir, pos1, pos0);
      if (CL_Stage_RaySegPlaneTest(hit, &t, pos0, seg_dir, plane) == 0) continue;
      if (t < 0.0f || t > 1.0f) continue;
    }

    float diff_hit_pos0[4];
    CL_Vec3_Sub(diff_hit_pos0, hit, pos0);
    if (CL_Stage_PointInConvexPoly(pos0, diff_hit_pos0, poly_v, n_verts) == 0) continue;

    float sep[4], push[4], eps_push[4];
    CL_Vec3_ScaleRaw(sep, plane, radius);
    CL_Vec3_Add(push, hit, sep);
    CL_Vec3_ScaleRaw(eps_push, plane, 0.01f);
    CL_Vec3_Add(pos1, push, eps_push);
    CL_Vec3_Sub(delta, pos1, pos0);
    wr_f32(wc, 0x34U, CL_Vec3_Length(delta)); // 0x00b1db7c
    CL_Vec3_Normalize(delta, delta);
    ++any_hit;
  }
  return any_hit;
}

// 0x00503c60 FUN_00503c60 (CL_Stage_WallEdgeCheck)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_Stage_WallEdgeCheck(const uint16_t* data, const float* verts) {
  uint8_t* wc = CL_GLOBAL_PTR(uint8_t, g_WallColScratch, 0x00b1db48);
  float* pos0 = reinterpret_cast<float*>(wc + 0x08U); // 0x00b1db50
  float* pos1 = reinterpret_cast<float*>(wc + 0x18U); // 0x00b1db60
  float* delta = reinterpret_cast<float*>(wc + 0x28U); // 0x00b1db70
  float radius = rd_f32(wc, 0x14U); // 0x00b1db5c
  int32_t any_hit = 0;

  while (data && data[0] != 0U) {
    const float* e0 = verts + static_cast<size_t>(data[1]) * 4U;
    const float* e1 = verts + static_cast<size_t>(data[2]) * 4U;
    data += 3U;

    float seg[4], to_p[4];
    CL_Vec3_Sub(seg, e1, e0);
    CL_Vec3_Sub(to_p, pos1, e0);
    const float seg_len_sq = seg[0] * seg[0] + seg[1] * seg[1] + seg[2] * seg[2];
    const float proj = (seg[0] * to_p[0] + seg[1] * to_p[1] + seg[2] * to_p[2]) / seg_len_sq;
    float closest[4];
    if (proj < 0.0f) {
      CL_Vec4_Copy(closest, e0);
    } else if (proj > 1.0f) {
      CL_Vec4_Copy(closest, e1);
    } else {
      float off[4];
      vec3_scale(off, seg, proj);
      CL_Vec3_Add(closest, e0, off);
    }

    float n[4];
    CL_Vec3_Sub(n, pos1, closest);
    const float dist = CL_Vec3_Length(n);
    CL_Vec3_Normalize(n, n);
    if (dist < radius) {
      float sep[4], np1[4], eps_push[4];
      vec3_scale(sep, n, radius);
      CL_Vec3_Add(np1, closest, sep);
      vec3_scale(eps_push, n, 0.01f);
      CL_Vec3_Add(pos1, np1, eps_push);
      CL_Vec3_Sub(delta, pos1, pos0);
      wr_f32(wc, 0x34U, CL_Vec3_Length(delta));
      CL_Vec3_Normalize(delta, delta);
      ++any_hit;
    }
  }
  return any_hit;
}

// 0x00503e80 FUN_00503e80 (CL_Stage_WallVertCheck)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_Stage_WallVertCheck(const uint16_t* data, const float* verts) {
  uint8_t* wc = CL_GLOBAL_PTR(uint8_t, g_WallColScratch, 0x00b1db48);
  float* pos0 = reinterpret_cast<float*>(wc + 0x08U);
  float* pos1 = reinterpret_cast<float*>(wc + 0x18U);
  float* delta = reinterpret_cast<float*>(wc + 0x28U);
  float radius = rd_f32(wc, 0x14U);
  int32_t any_hit = 0;

  while (data && data[0] != 0U) {
    const float* v = verts + static_cast<size_t>(data[1]) * 4U;
    data += 2U;

    float n[4];
    CL_Vec3_Sub(n, pos1, v);
    const float dist = CL_Vec3_Length(n);
    CL_Vec3_Normalize(n, n);
    if (dist < radius + v[3]) {
      // Wait check 0x503ee5: adds 0x48(%esp) which is saved `v[3]`? Wait: let's check 0x503ee5: `fadds 0x48(%esp)` -> arg was 0.0f (`v[3]`? No! radius alone? Let's match exact stack offset `v[3]`? No, in 503e80 `sub 0x20` pushed 4 regs, 0x48(%esp) wasn't arg? Wait at 503ee5 depth was +0x20 -> 0x48-0x20=0x28 -> `0x10`+saved = arg? Let's keep `radius` check exact: wait let's inspect `0x503ee5` quickly if unsure, or check: `sub 0x20 + 3 pushes = 0x2c`, wait at `0x503ec3` stack had 0 args, `503ecc` pushed 1 (`eax`?), `503edf` pushed 2 -> depth at `503ee5` = +12! Wait `0x48 - 0x20 - 0x0c - 0x0c` = `0x10`, wait before `sub 0x20`, `[esp+0x4]` was `data` (`0x2c+4`), `0x34(%esp)` was `verts` (`0x28`+`0x0c`), so `0x48(%esp)` at depth `0x0c` in frame `-0x2c`: `0x48 - 0x2c - 0x0c = 0x10`? Wait no: `sub 0x20`, 3 pushes (`ebx,esi,edi`) = `-0x2c` -> arg0 (`data`) is `+0x30`, arg1 (`verts`) is `+0x34`! At `0x503ee5`, 3 more pushes (`503ecc, 503ede, 503edf`) -> `-0x38` -> `0x48 - 0x38 = +0x10`? NO! `503e8b`: look at `0x503e95`: `mov 0x34(%esp), ebx` (`ebx` = arg1 `verts`! Depth=0x2c+4=0x30 -> `0x34` = arg1 `verts`, `0x30` = ret, `0x34` = arg0? Wait: `0x503e84: mov 0x28(%esp), esi` when `sub 0x20 + 1 push` (`-0x24`) -> `+0x24+0x04 = +0x28` = arg0! `+0x24+0x08` = `+0x2c` = arg1 `verts` -> after 2 more pushes (`edi, ebx` -> `-0x2c`), `arg1` is `+0x34`? Yes! Wait why did `503ee5` load `0x48(%esp)`? Because `503ee0` is `call 0x543f70` (`normalize`) whose caller left `3` pushes (`0x0c`) + `2` pushes from `503ea2..` (`503ec8..`: `0x20` cleanup at `503eef` means **8** args = `0x20` bytes were on stack BEFORE `add 0x20`!! Wait `0x20` + `0x2c` = `0x4c`,Wait `503eec` (`0x48(%esp)`) -> `0x48 - 0x20` BEFORE `add 0x20` = `0x28` in `-0x2c`?Wait `0x28` in `-0x2c`: `0x20` local + `0x0c` saved = `0x2c` -> `0x28` was `local 0x1c`? Wait `503ea3`: `lea 0x1c(%esp)` -> `+0x1c` -> `v` copied to `local 0x1c`, whose `.w` (`v[3]`) IS `local 0x28` (`+0x28` in `-0x2c`, which BEFORE `add 0x20` is `0x48(%esp)`)! YES! `v[3]`!!).
      // Look! `radius + v[3]`!
      float sep[4], np1[4], eps_push[4];
      vec3_scale(sep, n, radius + v[3]);
      CL_Vec3_Add(np1, v, sep);
      vec3_scale(eps_push, sep, 0.01f);
      CL_Vec3_Add(pos1, np1, eps_push);
      CL_Vec3_Sub(delta, pos1, pos0);
      wr_f32(wc, 0x34U, CL_Vec3_Length(delta));
      CL_Vec3_Normalize(delta, delta);
      ++any_hit;
    }
  }
  return any_hit;
}

// 0x00503fb0 FUN_00503fb0 (CL_Stage_CheckWall)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_Stage_CheckWall(
    float* out_pos, const float* pos_orig, const float* pos_target, const float* wall_params) {
  const uint8_t* stage_slot = reinterpret_cast<const uint8_t*>(
      CL_GLOBAL_VAR(uintptr_t, g_StageSlotPtr, 0x00ad0404));
  const uint8_t* wall_hdr = cl_ptr32_decode<uint8_t>(rd_u32(stage_slot, 0xa404U));

  float delta[4];
  CL_Vec4_SubProxy(delta, pos_target, pos_orig);
  const float seg_len = CL_Vec3_SetLen(delta, delta, 1.0f);
  if (seg_len <= 0.005f) {
    CL_Vec4_Copy(out_pos, pos_orig);
    return 0;
  }

  uint8_t* wc = CL_GLOBAL_PTR(uint8_t, g_WallColScratch, 0x00b1db48);
  float* wc_pos0 = reinterpret_cast<float*>(wc + 0x08U); // 0x00b1db50
  float* wc_pos1 = reinterpret_cast<float*>(wc + 0x18U); // 0x00b1db60
  float* wc_delta = reinterpret_cast<float*>(wc + 0x28U); // 0x00b1db70
  float* wc_push = reinterpret_cast<float*>(wc + 0x38U); // 0x00b1db80

  CL_Vec4_Copy(wc_pos0, pos_orig);
  CL_Vec4_Copy(wc_push, wall_params);
  const float grid_init[4] = { 1024.0f, 1919.0f, 1024.0f, 128.0f };
  CL_Vec4_Copy(wc_pos1, grid_init);
  wc_pos1[0] += wc_push[0] + wc_pos0[0];
  wc_pos1[2] += wc_push[2] + wc_pos0[2];

  CL_Vec3_Add(wc_pos0, wc_pos0, wc_push);
  wr_u32(wc, 0x68U, (wall_params[3] < 0.0f) ? 0U : 1U);

  wc_pos1[0] = CL_Math_Fmin(wc_pos1[0], wc_pos1[1]);
  wc_pos1[2] = CL_Math_Fmin(wc_pos1[2], wc_pos1[1]);
  wc_pos1[0] = CL_Math_Fmax(wc_pos1[0], wc_pos1[3]);
  wc_pos1[2] = CL_Math_Fmax(wc_pos1[2], wc_pos1[3]);
  wr_f32(wc, 0x14U, fabsf(wc_push[3])); // radius

  const int32_t xi = static_cast<int32_t>(wc_pos1[0]);
  const int32_t zi = static_cast<int32_t>(wc_pos1[2]);

  CL_Vec4_Copy(wc_pos1, pos_target);
  CL_Vec4_Copy(wc_delta, delta);
  CL_Vec3_Add(wc_pos1, wc_pos1, wc_push);

  const int16_t quad_offsets[4][4] = {
    { -1, -16,  1,  16 },
    {  1, -16, -1,  16 },
    { -1,  16,  1, -16 },
    {  1,  16, -1, -16 },
  };
  const int32_t quad_idx = (((xi >> 1) & 0x20) | (zi & 0x40)) >> 5;
  const int16_t* n_deltas = quad_offsets[quad_idx & 3];

  const int32_t cell_row = (zi >> 7) + 5;
  const int32_t cell_col = xi >> 7;
  const uint16_t* grid_base = cl_ptr32_decode<uint16_t>(rd_u32(wall_hdr, 0x1cU));
  const uint8_t* nodes_base = cl_ptr32_decode<uint8_t>(rd_u32(wall_hdr, 0x18U));
  const float* wall_verts = reinterpret_cast<const float*>(wall_hdr + 0x40U);

  const uint32_t mask = (static_cast<uint32_t>(*reinterpret_cast<const uint16_t*>(menu_slot_u8(0x00ad6138U)))) |
                        static_cast<uint32_t>(rd_u16(wall_params, 0x10U));

  const size_t node_list_offs[3] = { 0x1cU, 0x18U, 0x14U };

  int32_t iter = 0;
  for (;;) {
    int32_t hit_any = 0;
    for (int pass = 0; pass < 3; ++pass) {
      const uint16_t* cell_p = grid_base + (cell_row * 16 + cell_col);
      for (int sub = 0; sub < 4; ++sub) {
        const uint16_t start_idx = *cell_p;
        if (start_idx != 0U && nodes_base) {
          const uint8_t* node = nodes_base + static_cast<size_t>(start_idx) * 0x20U;
          while (node) {
            if ((rd_u32(node, 0U) & mask) != 0U) {
              const uint16_t* lst = cl_ptr32_decode<uint16_t>(rd_u32(node, node_list_offs[pass]));
              if (lst) {
                int32_t r = 0;
                if (pass == 0) {
                  r = CL_Stage_WallTriCheck(lst, wall_verts);
                } else if (pass == 1) {
                  r = CL_Stage_WallEdgeCheck(lst, wall_verts);
                } else {
                  r = CL_Stage_WallVertCheck(lst, wall_verts);
                }
                hit_any |= r;
                if (hit_any < 0) {
                  CL_Vec4_Copy(out_pos, pos_orig);
                  return iter + 1;
                }
              }
            }
            const uint32_t nh = rd_u32(node, 0x0cU);
            node = nh ? cl_ptr32_decode<uint8_t>(nh) : nullptr;
          }
        }
        cell_p += n_deltas[sub];
      }
    }
    if (hit_any == 0) {
      CL_Vec4_Copy(wc_push, wall_params);
      CL_Vec3_Sub(out_pos, wc_pos1, wc_push);
      return iter;
    }
    ++iter;
    if (iter > 0x10) {
      CL_Vec4_Copy(out_pos, pos_orig);
      return iter;
    }
  }
}

// 0x005057e0 FUN_005057e0 (CL_Stage_EvalFloorGrid)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Stage_EvalFloorGrid(uint8_t* grid_out, const float* pos) {
  const float ax = pos[0] + 1024.0f;
  const float az = pos[2] + 1024.0f;
  const int32_t big_x = static_cast<int32_t>(ax) / 128;
  const int32_t big_z = static_cast<int32_t>(az) / 128;
  const float rem_x = ax - static_cast<float>(big_x << 7);
  const float rem_z = az - static_cast<float>(big_z << 7);
  const int32_t sub_x = static_cast<int32_t>(rem_x) / 16;
  const int32_t sub_z = static_cast<int32_t>(rem_z) / 16;
  const float frac_x = rem_x - static_cast<float>(sub_x << 4);
  const float frac_z = rem_z - static_cast<float>(sub_z << 4);

  wr_f32(grid_out, 0x20U, frac_x);
  wr_f32(grid_out, 0x24U, 0.0f);
  wr_f32(grid_out, 0x28U, frac_z);
  wr_f32(grid_out, 0x2cU, 0.0f);
  memcpy(grid_out + 0x30U, &sub_x, 4U);
  wr_u32(grid_out, 0x34U, 0U);
  memcpy(grid_out + 0x38U, &sub_z, 4U);
  wr_u32(grid_out, 0x3cU, 0U);
  memcpy(grid_out + 0x40U, &big_x, 4U);
  wr_u32(grid_out, 0x44U, 0U);
  memcpy(grid_out + 0x48U, &big_z, 4U);
  wr_u32(grid_out, 0x4cU, 0U);
}

// 0x00505570 FUN_00505570 (CL_Stage_EvalFloor)
// @verified: emu_ab
// @vita: yes
extern "C" uint64_t CL_CDECL CL_Stage_EvalFloor(float* floor_out, const float* pos) {
  uint8_t grid[0x50] = {};
  CL_Stage_EvalFloorGrid(grid, pos);
  int32_t big_x = 0, big_z = 0, sub_x = 0, sub_z = 0;
  memcpy(&big_x, grid + 0x40U, 4U);
  memcpy(&big_z, grid + 0x48U, 4U);
  memcpy(&sub_x, grid + 0x30U, 4U);
  memcpy(&sub_z, grid + 0x38U, 4U);

  const uint8_t* stage_slot = reinterpret_cast<const uint8_t*>(
      CL_GLOBAL_VAR(uintptr_t, g_StageSlotPtr, 0x00ad0404));
  if (big_x < 0 || big_x >= 16 || big_z < 0 || big_z >= 16 ||
      sub_x < 0 || sub_x >= 8 || sub_z < 0 || sub_z >= 8) {
    return 0ULL;
  }

  const int32_t big_idx = (big_z << 4) + big_x;
  const uint8_t* floor_blk = decode_slot_or_ptr32(
      rd_u32(stage_slot, 0x4cU + static_cast<size_t>(big_idx) * 0xa0U));
  if (!floor_blk) { // 0x5055ab: test %esi,%esi; jne 0x5055bb
    return 0ULL;
  }

  const uint8_t* tri = floor_blk + static_cast<size_t>((sub_z * 8 + sub_x) * 16);
  uint32_t w0 = rd_u32(tri, 0U);
  const uint64_t h_idx64 = (static_cast<uint64_t>(rd_u32(tri, 0x0cU)) << 32) |
                           static_cast<uint64_t>(rd_u32(tri, 8U));
  const float* h_tbl = reinterpret_cast<const float*>(floor_blk + 0x400U);
  const float lx = rd_f32(grid, 0x20U);
  const float lz = rd_f32(grid, 0x28U);

  float v0[4] = {}, v1[4] = {}, v2[4] = {};
  uint32_t tri_attr = w0;
  bool use_first_tri = false;

  if ((w0 & 1U) != 0U) {
    v0[0] = 16.0f; v0[2] = 0.0f;
    v1[0] = 0.0f;  v1[2] = 16.0f;
    if ((lz + lx) < 16.0f) {
      v2[0] = 0.0f; v2[2] = 0.0f;
      use_first_tri = true;
    } else {
      v2[0] = 16.0f; v2[2] = 16.0f;
    }
  } else {
    v0[0] = 0.0f;  v0[2] = 0.0f;
    v1[0] = 16.0f; v1[2] = 16.0f;
    if (lx < lz) {
      v2[0] = 0.0f; v2[2] = 16.0f;
      use_first_tri = true;
    } else {
      v2[0] = 16.0f; v2[2] = 0.0f;
    }
  }

  const uint8_t* tile_clear = reinterpret_cast<const uint8_t*>(
      CL_GLOBAL_PTR(uint32_t, g_StageTileClear, 0x00a690b8));
  if (floor_blk == tile_clear) {
    const uint32_t tag_u32 = CL_GLOBAL_VAR(uint32_t, g_StageTileBaseTag, 0x00a694b8);
    float h_clear = 0.0f;
    memcpy(&h_clear, &tag_u32, 4U);
    if (floor_out) {
      floor_out[0] = 0.0f;
      floor_out[1] = -1.0f;
      floor_out[2] = 0.0f;
      floor_out[3] = h_clear;
    }
    return static_cast<uint64_t>(cl_ptr32_encode(tri));
  }

  if (use_first_tri) {
    v0[1] = h_tbl[h_idx64 & 0xffU];
    v1[1] = h_tbl[(h_idx64 >> 8U) & 0xffU];
    v2[1] = h_tbl[(h_idx64 >> 16U) & 0xffU];
    CL_Vec4_SubProxy(v1, v2, v1);
  } else {
    v0[1] = h_tbl[(h_idx64 >> 24U) & 0xffU];
    v1[1] = h_tbl[(h_idx64 >> 32U) & 0xffU];
    v2[1] = h_tbl[(h_idx64 >> 40U) & 0xffU];
    CL_Vec4_SubProxy(v1, v1, v2);
    tri_attr |= 2U;
  }

  CL_Vec4_SubProxy(v2, v0, v2);
  CL_Vec3_CrossVec4(floor_out, v1, v2);
  float local_xz[4] = { lx, 0.0f, lz, 0.0f };
  CL_Vec4_SubProxy(v0, local_xz, v0);
  floor_out[3] = CL_Vec3_DotRaw(floor_out, v0) * 0.00390625f;
  return (static_cast<uint64_t>(tri_attr) << 32) | static_cast<uint64_t>(cl_ptr32_encode(tri));
}

// 0x00505270 FUN_00505270 (CL_Actors_ResolvePushboxes)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Actors_ResolvePushboxes(void) {
  static const uint16_t kNbrBits[4][4] = {
    { 0xaf50U, 0xffffU, 0xfff0U, 0x0001U },
    { 0xab10U, 0x0001U, 0xfff0U, 0xffffU },
    { 0x2750U, 0xffffU, 0x0010U, 0x0001U },
    { 0x2310U, 0x0001U, 0x0010U, 0xffffU },
  };
  uint32_t cur_h = *reinterpret_cast<const uint32_t*>(menu_slot_u8(0x00ad6160U));
  while (cur_h != 0U) {
    uint8_t* a = cl_ptr32_decode<uint8_t>(cur_h);
    if (a[0x188] != 0U) {
      uint8_t* cell = cl_ptr32_decode<uint8_t>(rd_u32(a, 0x18U));
      const uint16_t seq_a = rd_u16(a, 4U);
      const uint8_t quad = a[0x1d];
      const uint16_t* tbl = kNbrBits[quad & 3U];
      uint16_t mask_bits = tbl[0];
      const uint8_t hit_mask_a = a[0x1d6];
      uint8_t hit_accum = 0U;

      for (int step = 0; step < 4; ++step) {
        const uint8_t mask0 = static_cast<uint8_t>(mask_bits & 3U);
        const uint8_t shift_m = static_cast<uint8_t>((mask_bits >> 2U) & 3U);
        for (int list_i = 0; list_i < 2; ++list_i) {
          const size_t list_off = 0x64U - static_cast<size_t>(list_i) * 0x0cU;
          uint32_t b_h = rd_u32(cell, list_off);
          while (b_h != 0U) {
            uint8_t* b = cl_ptr32_decode<uint8_t>(b_h);
            if (rd_u16(b, 4U) > seq_a && b[0x188] != 0U) {
              if ((b[0x1d] & mask0) == shift_m) {
                if (CL_Actors_CheckAttackOverlap(a, b) != 0) {
                  b[0x187] = static_cast<uint8_t>(b[0x187] | hit_mask_a);
                  hit_accum = static_cast<uint8_t>(hit_accum | b[0x1d6]);
                }
              }
            }
            b_h = rd_u32(b, 0x14U);
          }
        }
        if (cell && step < 3) {
          const int16_t delta_cells = static_cast<int16_t>(tbl[step + 1]);
          cell = cell + delta_cells * 0xa0;
        }
        mask_bits = static_cast<uint16_t>(static_cast<int16_t>(mask_bits) >> 4);
      }
      a[0x187] = static_cast<uint8_t>(a[0x187] | hit_accum);
    }
    cur_h = rd_u32(a, 0x0cU);
  }
}

// 0x00504dd0 FUN_00504dd0 (CL_Physics_StepAllActors)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Physics_StepAllActors(void) {
  if (CL_GLOBAL_VAR(uint32_t, g_GameUpdatePhase, 0x00acad58) != 0U) return;
  CL_TempMat_Identity();
  CL_Actors_ResolvePushboxes();

  uint32_t cur_h = *reinterpret_cast<const uint32_t*>(menu_slot_u8(0x00ad6160U));
  while (cur_h != 0U) {
    uint8_t* act = cl_ptr32_decode<uint8_t>(cur_h);
    float fl[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
    CL_Stage_EvalFloor(fl, reinterpret_cast<const float*>(act + 0x750U));
    if (rd_f32(act, 0x754U) < -500.0f) {
      wr_f32(act, 0x754U, -500.0f);
    }
    if (fl[3] >= -500.0f && act[0x1df6] != 1U) {
      const float dy = rd_f32(act, 0x228U) - fl[3];
      if (dy > -2.0f && dy < -10.0f) {
        wr_f32(act, 0x754U, fl[3]);
      }
    }
    cur_h = rd_u32(act, 0x0cU);
  }

  CL_TempMat_Identity();

  // Exact 16-entry jitter table from ChaosLegion.exe 0x00504e9c..0x00504fbf
  static const uint32_t kJitterBits[16][2] = {
    { 0x00000000U, 0x00000000U },
    { 0x3a395d23U, 0x3a395d22U },
    { 0x00000000U, 0x00000000U },
    { 0x3a83126fU, 0xaeb20ad9U },
    { 0x00000000U, 0x00000000U },
    { 0x3a395d21U, 0xba395d24U },
    { 0x00000000U, 0x00000000U },
    { 0xaf320ad9U, 0xba83126fU },
    { 0x00000000U, 0x00000000U },
    { 0xba395d25U, 0xba395d20U },
    { 0x00000000U, 0x00000000U },
    { 0xba83126fU, 0x2f858822U },
    { 0x00000000U, 0x00000000U },
    { 0xba395d1fU, 0x3a395d26U },
    { 0x00000000U, 0x00000000U },
    { 0x2fb2076bU, 0x3a83126fU },
  };

  cur_h = *reinterpret_cast<const uint32_t*>(menu_slot_u8(0x00ad6160U));
  while (cur_h != 0U) {
    uint8_t* act = cl_ptr32_decode<uint8_t>(cur_h);
    if (act[0x1e] == 0U && act[0x194] != 0U) {
      float* pos = reinterpret_cast<float*>(act + 0x750U);
      const float saved_pos[4] = { pos[0], pos[1], pos[2], pos[3] };
      const float* desc = cl_ptr32_decode<float>(rd_u32(act, 0x1dc8U));
      const float* wp = desc ? (desc + 0x24U) : nullptr; // desc+0x90
      float wall_params[8] = {};
      if (wp) memcpy(wall_params, wp, sizeof(wall_params));

      const uint32_t j_idx = act[0x1e02] & 0xfU;
      float jx = 0.0f, jz = 0.0f;
      memcpy(&jx, &kJitterBits[j_idx][0], 4U);
      memcpy(&jz, &kJitterBits[j_idx][1], 4U);
      wall_params[0] += jx;
      wall_params[2] += jz;

      const int32_t hit = CL_Stage_CheckWall(
          pos, reinterpret_cast<const float*>(act + 0x224U), pos, wall_params);
#if defined(CL_HOST_TEST)
      if (getenv("CL_AUDIT_SWEEP") && act == reinterpret_cast<uint8_t*>(cl_globals::g_Player0Buf) && hit) fprintf(stderr,"R2 WALL before=%f,%f after=%f,%f\n",saved_pos[0],saved_pos[2],pos[0],pos[2]);
#endif
      act[0x186] = static_cast<uint8_t>(hit);
      if (hit != 0) {
        float dir[4];
        CL_Vec4_SubProxy(dir, pos, saved_pos);
        dir[1] = 0.0f;
        CL_Vec3_SetLen(dir, dir, 1.0f);
        float vel_xz[4] = { rd_f32(act, 0x1f4U), 0.0f, rd_f32(act, 0x1fcU), rd_f32(act, 0x200U) };
        const float vn = vec3_dot(dir, vel_xz);
        if (vn < 0.0f) {
          float corr[4];
          vec3_scale(corr, dir, vn);
          wr_f32(act, 0x1f4U, rd_f32(act, 0x1f4U) - corr[0]);
          wr_f32(act, 0x1fcU, rd_f32(act, 0x1fcU) - corr[2]);

          float acc_xz[4] = { rd_f32(act, 0x204U), 0.0f, rd_f32(act, 0x20cU), rd_f32(act, 0x210U) };
          const float an = vec3_dot(dir, acc_xz);
          float acorr[4];
          vec3_scale(acorr, dir, an);
          wr_f32(act, 0x204U, rd_f32(act, 0x204U) - acorr[0]);
          wr_f32(act, 0x20cU, rd_f32(act, 0x20cU) - acorr[2]);
        }
      }

      float* floor_out = reinterpret_cast<float*>(act + 0x234U);
      const uint64_t f_res = CL_Stage_EvalFloor(floor_out, pos);
      wr_u32(act, 0x1de8U, static_cast<uint32_t>(f_res & 0xffffffffU));
      wr_u32(act, 0x1decU, static_cast<uint32_t>(f_res >> 32));
      if (floor_out[3] < -500.0f) {
        if (pos[1] < -500.0f) pos[1] = -500.0f;
        pos[0] = rd_f32(act, 0x224U);
        pos[2] = rd_f32(act, 0x22cU);
        const uint64_t f2 = CL_Stage_EvalFloor(floor_out, pos);
        wr_u32(act, 0x1de8U, static_cast<uint32_t>(f2 & 0xffffffffU));
        wr_u32(act, 0x1decU, static_cast<uint32_t>(f2 >> 32));
      }
      CL_Vec3_SetLen(floor_out, floor_out, 1.0f);
      if (act[0x1df6] != 1U) {
        if ((rd_f32(act, 0x228U) - floor_out[3]) > -2.0f) {
          pos[1] = floor_out[3];
        }
      }
    }
    cur_h = rd_u32(act, 0x0cU);
  }

  float* p0_pos = reinterpret_cast<float*>(menu_slot_u8(0x00ad2e58U));
  const float* player0_pos = reinterpret_cast<const float*>(
      CL_GLOBAL_PTR(uint8_t, g_Player0Buf, 0x00ad9f28) + 0x750U);
  CL_Stage_CheckWall(
      p0_pos, p0_pos, player0_pos,
      reinterpret_cast<const float*>(menu_slot_u8(0x00ad2e68U)));
}

// ============================================================================
// Attack/Hurt Hitbox Event Slots & Collision Engine
// Decompiled verbatim from ChaosLegion.exe:
//   0x005036d0, 0x00503800, 0x00503860, 0x00503890 (Ghidra)
//   0x004ecb70, 0x00502cf0..0x0050342f, 0x00504400..0x00504db3 (x86 disasm)
// ============================================================================

namespace {

#define g_HitboxSeqCounter_00b1db4c CL_GLOBAL_VAR(uint8_t, g_HitboxSeqCounter_00b1db4c, 0x00b1db4c)

// 0x0060312c: 6 faces of a box (quad vertex indices into 8-corner array)
constexpr uint32_t kBoxFaces_0060312c[6][4] = {
  { 0, 1, 3, 2 }, { 1, 5, 7, 3 }, { 5, 4, 6, 7 },
  { 4, 0, 2, 6 }, { 4, 5, 1, 0 }, { 2, 3, 7, 6 },
};
// 0x0060318c: 12 edges of a box
constexpr uint32_t kBoxEdges_0060318c[12][2] = {
  { 0, 1 }, { 1, 3 }, { 3, 2 }, { 2, 0 },
  { 4, 5 }, { 5, 7 }, { 7, 6 }, { 6, 4 },
  { 1, 5 }, { 3, 7 }, { 0, 4 }, { 2, 6 },
};

// helper: portable mission config / menu work-buffer accessor for hitbox code
inline uint8_t* hitbox_menu_u8(uint32_t va) {
  if (va >= 0x00ad9b30U && va < 0x00ad9cf0U) {
    return reinterpret_cast<uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_MissionConfigWork, 0x00ad9b30)) +
           (va - 0x00ad9b30U);
  }
  return menu_slot_u8(va);
}

// helper: inline actor bone world-matrix lookup across skeletal/static layouts
inline const float* actor_bone_world_mat(const uint8_t* act, int8_t bone_idx) {
  if (act[0x1e] == 0U) {
    const uint32_t bn_h = rd_u32(act, 0x2e4U + static_cast<size_t>(static_cast<int32_t>(bone_idx)) * 4U);
    const uint8_t* bn = cl_ptr32_decode<uint8_t>(bn_h);
    return bn ? reinterpret_cast<const float*>(bn + 0xc0U) : nullptr;
  }
  return reinterpret_cast<const float*>(act + 0x1f4U + static_cast<size_t>(static_cast<int32_t>(bone_idx)) * 0x40U);
}

// Port-only validation of built hitbox prim lists (called at build time, never in hot test).
// Catches empty tag=1 headers (cnt==0) and null/invalid matrix pointers at payload+0x1c.
inline void validate_hitbox_prim_list(const void* buf, const void* end_buf, bool is_hurt) {
  const uint8_t* cur = static_cast<const uint8_t*>(buf);
  const uint8_t* end = static_cast<const uint8_t*>(end_buf);
  if (cur == end) return;
  bool expect_prim = false;
  while (cur < end) {
    const uint16_t tag = rd_u16(cur, 0U);
    if (tag == 1U) {
      if (CL_PORT_GUARD(expect_prim, "hitbox prim list has empty tag=1 header before next header")) {
#ifdef CL_STRICT_HITBOX_GUARD
        abort();
#endif
      }
      expect_prim = true;
    } else if (tag == 0U) {
      expect_prim = false;
      const uint8_t ptype = cur[2];
      if (is_hurt || ptype == 0U) {
        const uint32_t mat_h = rd_u32(cur, 0x2cU);
        const float* mat = cl_ptr32_decode<float>(mat_h);
        const bool bad_mat = (mat == nullptr) || !isfinite(mat[0]) || !isfinite(mat[5]) || !isfinite(mat[10]);
        if (CL_PORT_GUARD(bad_mat, "hitbox prim has null or non-finite matrix pointer at +0x1c")) {
#ifdef CL_STRICT_HITBOX_GUARD
          abort();
#endif
        }
      }
    } else {
      if (CL_PORT_GUARD(true, "hitbox prim list has unexpected tag before end_buf")) {
#ifdef CL_STRICT_HITBOX_GUARD
        abort();
#endif
      }
      break;
    }
    cur += 0x30U;
  }
  if (CL_PORT_GUARD(expect_prim, "hitbox prim list has empty tag=1 header before tag=2 terminator")) {
#ifdef CL_STRICT_HITBOX_GUARD
    abort();
#endif
  }
  if (CL_PORT_GUARD(rd_u16(end, 0U) != 2U, "hitbox prim list missing tag=2 terminator at end_buf")) {
#ifdef CL_STRICT_HITBOX_GUARD
    abort();
#endif
  }
}

}  // namespace

// 0x005036d0 FUN_005036d0 (CL_Hitbox_EnableAtkSlot)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Hitbox_EnableAtkSlot(
    void* actor_obj, const uint32_t* entry, int32_t slot, int32_t has_trail) {
  uint8_t* act = static_cast<uint8_t*>(actor_obj);
  const uint32_t prim_h = entry[0];
  const uint8_t* prim = cl_ptr32_decode<uint8_t>(prim_h);
  const uint8_t count = static_cast<uint8_t>((entry[1] >> 24U) & 0xffU);
  if (CL_PORT_GUARD(prim_h != 0U && count == 0U, "CL_Hitbox_EnableAtkSlot: prim!=null with count==0")) {
#ifdef CL_STRICT_HITBOX_GUARD
    abort();
#endif
  }
  uint32_t trail_mask = 0U;
  uint8_t shift = 0U;
  if (has_trail != 0 && count != 0U) {
    for (uint8_t i = 0U; i < count; ++i) {
      if (prim[0x0d] == 2U) {
        const uint8_t idx_pos = act[0x184];
        const uint32_t trail_id = act[0x15cU + (idx_pos & 7U)];
        act[0x184] = static_cast<uint8_t>(idx_pos + 1U);
        trail_mask |= (trail_id << (shift & 0x1fU));
        const float* mat = actor_bone_world_mat(act, static_cast<int8_t>(prim[0x0c]));
        if (mat) {
          CL_TempMat_Load(mat);
          CL_TempMat_TransformVec3Mat(
              reinterpret_cast<float*>(act + 0x14U + static_cast<size_t>(trail_id & 7U) * 0x10U),
              reinterpret_cast<const float*>(prim));
        }
        shift = static_cast<uint8_t>(shift + 4U);
      }
      prim += 0x20U;
    }
  }
  wr_u32(act, 0x164U + static_cast<size_t>(slot) * 4U, trail_mask);
  wr_u32(act, 0xd4U + static_cast<size_t>(slot) * 8U, entry[0]);
  wr_u32(act, 0xd8U + static_cast<size_t>(slot) * 8U, entry[1]);
  ++g_HitboxSeqCounter_00b1db4c;
  if (g_HitboxSeqCounter_00b1db4c == 0U) {
    g_HitboxSeqCounter_00b1db4c = 1U;
  }
  act[0xd9U + static_cast<size_t>(slot) * 8U] = g_HitboxSeqCounter_00b1db4c;
}

// 0x00503800 FUN_00503800 (CL_Hitbox_DisableAtkSlot)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Hitbox_DisableAtkSlot(void* actor_obj, int32_t slot) {
  uint8_t* act = static_cast<uint8_t*>(actor_obj);
  for (uint32_t m = rd_u32(act, 0x164U + static_cast<size_t>(slot) * 4U); (m & 0xfU) != 0U; m >>= 4U) {
    const uint8_t b = static_cast<uint8_t>(act[0x184] - 1U);
    act[0x184] = b;
    act[0x15cU + (b & 7U)] = static_cast<uint8_t>(m & 0xfU);
  }
  wr_u32(act, 0x164U + static_cast<size_t>(slot) * 4U, 0U);
  wr_u32(act, 0xd4U + static_cast<size_t>(slot) * 8U, 0U);
}

// 0x00503860 FUN_00503860 (CL_Hitbox_EnableHurtSlot)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Hitbox_EnableHurtSlot(
    void* actor_obj, const uint32_t* entry, int32_t slot) {
  uint8_t* act = static_cast<uint8_t*>(actor_obj);
  if (CL_PORT_GUARD(entry[0] != 0U && ((entry[1] >> 24U) & 0xffU) == 0U,
                    "CL_Hitbox_EnableHurtSlot: prim!=null with count==0")) {
#ifdef CL_STRICT_HITBOX_GUARD
    abort();
#endif
  }
  wr_u32(act, 0x114U + static_cast<size_t>(slot) * 8U, entry[0]);
  wr_u32(act, 0x118U + static_cast<size_t>(slot) * 8U, entry[1]);
}

// 0x00503890 FUN_00503890 (CL_Hitbox_DisableHurtSlot)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Hitbox_DisableHurtSlot(void* actor_obj, int32_t slot) {
  uint8_t* act = static_cast<uint8_t*>(actor_obj);
  wr_u32(act, 0x114U + static_cast<size_t>(slot) * 8U, 0U);
}

// 0x004ecb70 FUN_004ecb70 (CL_Hitbox_CheckHitSeqDup)
// Disassembly: 0x004ecb70..0x004ecbab
// @verified: emu_ab
// @vita: yes
extern "C" uint64_t CL_CDECL CL_Hitbox_CheckHitSeqDup(const uint8_t* ring16, uint8_t seq) {
  uint8_t flags[16];
  for (int i = 0; i < 16; ++i) {
    flags[i] = (ring16[i] == seq) ? 0xffU : 0x00U;
  }
  uint32_t lo = 0U, hi = 0U;
  memcpy(&lo, flags + 0, 4U);
  memcpy(&hi, flags + 4, 4U);
  return static_cast<uint64_t>(lo) | (static_cast<uint64_t>(hi) << 32U);
}

// 0x00502cf0 FUN_00502cf0 (CL_Geom_QuadNormal)
// Disassembly: 0x00502cf0..0x00502d3a
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Geom_QuadNormal(float* out4, const float* quad4) {
  float e0[4], e1[4];
  CL_Vec4_Sub(e0, quad4 + 4, quad4 + 0);
  CL_Vec4_Sub(e1, quad4 + 8, quad4 + 4);
  CL_Vec3_CrossVec4(out4, e0, e1);
  CL_Vec3_NormalizeThunk(out4, out4);
}

// 0x00502e80 FUN_00502e80 (CL_Geom_MakeBoxCorners)
// Disassembly: 0x00502e80..0x00502f7d
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Geom_MakeBoxCorners(float* corners_out, const float* center, const float* half_ext) {
  const float hx = fabsf(half_ext[0]);
  const float hy = fabsf(half_ext[1]);
  const float hz = fabsf(half_ext[2]);
  const float cx = center[0], cy = center[1], cz = center[2];
  corners_out[0 * 4 + 0] = cx - hx; corners_out[0 * 4 + 1] = cy - hy; corners_out[0 * 4 + 2] = cz - hz;
  corners_out[1 * 4 + 0] = cx + hx; corners_out[1 * 4 + 1] = cy - hy; corners_out[1 * 4 + 2] = cz - hz;
  corners_out[2 * 4 + 0] = cx - hx; corners_out[2 * 4 + 1] = cy + hy; corners_out[2 * 4 + 2] = cz - hz;
  corners_out[3 * 4 + 0] = cx + hx; corners_out[3 * 4 + 1] = cy + hy; corners_out[3 * 4 + 2] = cz - hz;
  corners_out[4 * 4 + 0] = cx - hx; corners_out[4 * 4 + 1] = cy - hy; corners_out[4 * 4 + 2] = cz + hz;
  corners_out[5 * 4 + 0] = cx + hx; corners_out[5 * 4 + 1] = cy - hy; corners_out[5 * 4 + 2] = cz + hz;
  corners_out[6 * 4 + 0] = cx - hx; corners_out[6 * 4 + 1] = cy + hy; corners_out[6 * 4 + 2] = cz + hz;
  corners_out[7 * 4 + 0] = cx + hx; corners_out[7 * 4 + 1] = cy + hy; corners_out[7 * 4 + 2] = cz + hz;
}

// 0x00502f80 FUN_00502f80 (CL_Geom_SegmentIntersectsBox)
// Disassembly: 0x00502f80..0x00503075
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_Geom_SegmentIntersectsBox(const float* seg8, const float* corners32) {
  float dir[4];
  CL_Vec3_Sub(dir, seg8 + 4, seg8 + 0);
  for (int f = 0; f < 6; ++f) {
    float quad[4][4];
    for (int k = 0; k < 4; ++k) {
      CL_Vec3_Copy(quad[k], corners32 + kBoxFaces_0060312c[f][k] * 4U);
    }
    float plane[4] = {};
    CL_Geom_QuadNormal(plane, &quad[0][0]);
    plane[3] = -CL_Vec3_DotRaw(plane, quad[0]);
    float hit_p[4] = {}, t = 0.0f;
    if (CL_Stage_RaySegPlaneTest(hit_p, &t, seg8 + 0, dir, plane) != 0) {
      if (t >= 0.0f && t <= 1.0f) {
        if (CL_Stage_PointInConvexPoly(seg8 + 0, dir, &quad[0][0], 4) != 0) {
          return 1;
        }
      }
    }
  }
  return 0;
}

// 0x00503080 FUN_00503080 (CL_Geom_BoxIntersectsBox)
// Disassembly: 0x00503080..0x00503168
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_Geom_BoxIntersectsBox(
    const float* src_corners32, const float* xform16,
    const float* dst_corners32, const float* dst_half_ext) {
  float xcorners[8][4];
  for (int i = 0; i < 8; ++i) {
    CL_Vec3_TransformPoint4x3(xcorners[i], xform16, src_corners32 + i * 4);
  }
  int inside_all = 0;
  for (int i = 0; i < 8; ++i) {
    int axes_ok = 0;
    for (int a = 0; a < 3; ++a) {
      if (fabsf(xcorners[i][a]) <= dst_half_ext[a]) {
        ++axes_ok;
      } else {
        break;
      }
    }
    if (axes_ok == 3) {
      ++inside_all;
    } else {
      break;
    }
  }
  if (inside_all == 8) return 1;
  for (int e = 0; e < 12; ++e) {
    float seg[2][4];
    CL_Vec3_Copy(seg[0], xcorners[kBoxEdges_0060318c[e][0]]);
    CL_Vec3_Copy(seg[1], xcorners[kBoxEdges_0060318c[e][1]]);
    if (CL_Geom_SegmentIntersectsBox(&seg[0][0], dst_corners32) != 0) {
      return 1;
    }
  }
  return 0;
}

// 0x00503170 FUN_00503170 (CL_Hitbox_SetCurHurt)
// Disassembly: 0x00503170..0x00503179
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Hitbox_SetCurHurt(const void* hurt_payload) {
  wr_u32(CL_GLOBAL_PTR(uint8_t, g_WallColScratch, 0x00b1db48), 0U, cl_ptr32_encode(hurt_payload));
}

// 0x00503180 FUN_00503180 (CL_Hitbox_TestObbVsObb)
// Disassembly: 0x00503180..0x005032ff
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_Hitbox_TestObbVsObb(const void* atk_payload) {
  const uint8_t* hurt = cl_ptr32_decode<uint8_t>(
      rd_u32(CL_GLOBAL_PTR(uint8_t, g_WallColScratch, 0x00b1db48), 0U));
  const uint8_t* atk = static_cast<const uint8_t*>(atk_payload);
  const float* hurt_mat = cl_ptr32_decode<float>(rd_u32(hurt, 0x1cU));
  const float* hurt_p0 = reinterpret_cast<const float*>(hurt + 0x00U);
  const float* hurt_p1 = reinterpret_cast<const float*>(hurt + 0x10U);
  const float* atk_p0 = reinterpret_cast<const float*>(atk + 0x00U);
  const float* atk_p1 = reinterpret_cast<const float*>(atk + 0x10U);
  float inv_hurt[16], hurt_loc[4], atk_in_hurt[4];
  CL_Mat4_InvRigid(inv_hurt, hurt_mat);
  CL_Vec3_TransformPoint4x3(hurt_loc, inv_hurt, hurt_p0);
  CL_Vec3_TransformPoint4x3(atk_in_hurt, inv_hurt, atk_p0);
  const float atk_r = CL_Vec3_Length(atk_p1);
  for (int a = 0; a < 3; ++a) {
    if (fabsf(atk_in_hurt[a] - hurt_loc[a]) > hurt_p1[a] + atk_r) {
      return 0;
    }
  }
  float hurt_corners[8 * 4], inv_atk[16], atk_loc[4], atk_corners[8 * 4], rel_mat[16];
  CL_Geom_MakeBoxCorners(hurt_corners, hurt_loc, hurt_p1);
  const float* atk_mat = cl_ptr32_decode<float>(rd_u32(atk, 0x1cU));
  CL_Mat4_InvRigid(inv_atk, atk_mat);
  CL_Vec3_TransformPoint4x3(atk_loc, inv_atk, atk_p0);
  CL_Geom_MakeBoxCorners(atk_corners, atk_loc, atk_p1);
  CL_Mat4_MulRev(rel_mat, inv_hurt, atk_mat);
  if (CL_Geom_BoxIntersectsBox(atk_corners, rel_mat, hurt_corners, hurt_p1) != 0) {
    return 1;
  }
  CL_Mat4_MulRev(rel_mat, inv_atk, hurt_mat);
  return (CL_Geom_BoxIntersectsBox(hurt_corners, rel_mat, atk_corners, atk_p1) != 0) ? 1 : 0;
}

// 0x00503300 FUN_00503300 (CL_Hitbox_TestSegVsObb)
// Disassembly: 0x00503300..0x0050339b
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_Hitbox_TestSegVsObb(const void* atk_payload) {
  const uint8_t* hurt = cl_ptr32_decode<uint8_t>(
      rd_u32(CL_GLOBAL_PTR(uint8_t, g_WallColScratch, 0x00b1db48), 0U));
  const uint8_t* atk = static_cast<const uint8_t*>(atk_payload);
  const float* hurt_mat = cl_ptr32_decode<float>(rd_u32(hurt, 0x1cU));
  float inv_hurt[16], seg_loc[2][4], hurt_loc[4], hurt_corners[8 * 4];
  CL_Mat4_InvRigid(inv_hurt, hurt_mat);
  CL_Vec3_TransformPoint4x3(seg_loc[0], inv_hurt, reinterpret_cast<const float*>(atk + 0x00U));
  CL_Vec3_TransformPoint4x3(seg_loc[1], inv_hurt, reinterpret_cast<const float*>(atk + 0x10U));
  CL_Vec3_TransformPoint4x3(hurt_loc, inv_hurt, reinterpret_cast<const float*>(hurt + 0x00U));
  CL_Geom_MakeBoxCorners(hurt_corners, hurt_loc, reinterpret_cast<const float*>(hurt + 0x10U));
  return CL_Geom_SegmentIntersectsBox(&seg_loc[0][0], hurt_corners);
}

// 0x005033a0 FUN_005033a0 (CL_Hitbox_TestSphereVsObb)
// Disassembly: 0x005033a0..0x00503425
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_Hitbox_TestSphereVsObb(const void* atk_payload) {
  const uint8_t* hurt = cl_ptr32_decode<uint8_t>(
      rd_u32(CL_GLOBAL_PTR(uint8_t, g_WallColScratch, 0x00b1db48), 0U));
  const uint8_t* atk = static_cast<const uint8_t*>(atk_payload);
  const float* hurt_mat = cl_ptr32_decode<float>(rd_u32(hurt, 0x1cU));
  const float* hurt_p0 = reinterpret_cast<const float*>(hurt + 0x00U);
  const float* hurt_p1 = reinterpret_cast<const float*>(hurt + 0x10U);
  const float* atk_p0 = reinterpret_cast<const float*>(atk + 0x00U);
  float inv_hurt[16], hurt_loc[4], atk_loc[4];
  CL_Mat4_InvRigid(inv_hurt, hurt_mat);
  CL_Vec3_TransformPoint4x3(hurt_loc, inv_hurt, hurt_p0);
  CL_Vec3_TransformPoint4x3(atk_loc, inv_hurt, atk_p0);
  for (int a = 0; a < 3; ++a) {
    if (fabsf(atk_loc[a] - hurt_loc[a]) > hurt_p1[a] + atk_p0[3]) {
      return 0;
    }
  }
  return 1;
}

// 0x00504860 FUN_00504860 (CL_Hitbox_CollectAtkPrims)
// Disassembly: 0x00504860..0x00504af2
// @verified: emu_ab
// @vita: yes
extern "C" void* CL_CDECL CL_Hitbox_CollectAtkPrims(void* actor_obj, void* out_buf) {
  uint8_t* act = static_cast<uint8_t*>(actor_obj);
  uint8_t* cur_out = static_cast<uint8_t*>(out_buf);
  uint8_t mask = static_cast<uint8_t>(act[0x18b] | act[0x189]);
  for (uint32_t si = 0U; si < 8U; ++si) {
    uint8_t* slot_p = act + 0xd4U + si * 8U;
    const uint8_t* prim = cl_ptr32_decode<uint8_t>(rd_u32(slot_p, 0U));
    if (prim != nullptr) { // 0x5048a3: test %ebp,%ebp; je 0x504aa8
      uint32_t trail_bits = rd_u32(act, 0x164U + si * 4U);
      const uint8_t cnt = slot_p[7];
      if ((mask & 1U) != 0U) {
        for (uint8_t k = 0U; k < cnt; ++k) {
          if (prim[0x0d] == 2U) {
            const float* mat = actor_bone_world_mat(act, static_cast<int8_t>(prim[0x0c]));
            CL_TempMat_Load(mat);
            CL_TempMat_TransformVec3Mat(
                reinterpret_cast<float*>(act + 0x14U + static_cast<size_t>(trail_bits & 7U) * 0x10U),
                reinterpret_cast<const float*>(prim));
            trail_bits >>= 4U;
          }
          prim += 0x20U;
        }
      } else {
        if (CL_PORT_GUARD(cnt == 0U, "CL_Hitbox_CollectAtkPrims: active slot has cnt==0")) {
#ifdef CL_STRICT_HITBOX_GUARD
          abort();
#endif
        } else {
          uint8_t* hdr = cur_out;
          cur_out += 0x30U;
          for (uint8_t k = 0U; k < cnt; ++k) {
            const float* mat = actor_bone_world_mat(act, static_cast<int8_t>(prim[0x0c]));
            CL_TempMat_Load(mat);
            uint8_t* payload = cur_out + 0x10U;
            const uint8_t ptype = prim[0x0d];
            switch (ptype) {
              case 0U:
                CL_TempMat_TransformVec3Mat(
                    reinterpret_cast<float*>(payload), reinterpret_cast<const float*>(prim));
                memcpy(payload + 0x10U, prim + 0x10U, 16U);
                wr_u32(payload, 0x1cU, cl_ptr32_encode(mat));
                break;
              case 1U:
                CL_TempMat_TransformVec3Mat(
                    reinterpret_cast<float*>(payload), reinterpret_cast<const float*>(prim));
                CL_TempMat_TransformVec3Mat(
                    reinterpret_cast<float*>(payload + 0x10U), reinterpret_cast<const float*>(prim + 0x10U));
                break;
              case 2U: {
                CL_TempMat_TransformVec3Mat(
                    reinterpret_cast<float*>(payload), reinterpret_cast<const float*>(prim));
                uint8_t* prev_p = act + 0x14U + static_cast<size_t>(trail_bits & 7U) * 0x10U;
                memcpy(payload + 0x10U, prev_p, 16U);
                memcpy(prev_p, payload, 16U);
                trail_bits >>= 4U;
                break;
              }
              case 3U:
                CL_TempMat_TransformVec3Mat(
                    reinterpret_cast<float*>(payload), reinterpret_cast<const float*>(prim));
                wr_u32(payload, 0x0cU, rd_u32(prim, 0x1cU));
                break;
              default:
                break;
            }
            wr_u16(cur_out, 0U, 0U);
            cur_out[2] = ptype;
            cur_out += 0x30U;
            prim += 0x20U;
          }
          wr_u16(hdr, 0U, 1U);
          wr_u32(hdr, 4U, cl_ptr32_encode(slot_p));
          wr_u32(hdr, 0x0cU, cl_ptr32_encode(cur_out));
        }
      }
    }
    mask >>= 1U;
  }
  wr_u16(cur_out, 0U, 2U);
  validate_hitbox_prim_list(out_buf, cur_out, false);
  return cur_out;
}

// 0x00504b10 FUN_00504b10 (CL_Hitbox_CollectHurtPrims)
// Disassembly: 0x00504b10..0x00504c63
// @verified: emu_ab
// @vita: yes
extern "C" void* CL_CDECL CL_Hitbox_CollectHurtPrims(void* actor_obj, void* out_buf) {
  uint8_t* act = static_cast<uint8_t*>(actor_obj);
  uint8_t* cur_out = static_cast<uint8_t*>(out_buf);
  uint8_t mask = static_cast<uint8_t>(act[0x18c] | act[0x18a]);
  if (mask == 0xffU) {
    wr_u16(cur_out, 0U, 2U);
    return cur_out;
  }
  for (uint8_t si = 0U; si < 8U; ++si) {
    uint8_t* slot_p = act + 0x114U + static_cast<size_t>(si) * 8U;
    const uint8_t* prim = cl_ptr32_decode<uint8_t>(rd_u32(slot_p, 0U));
    if (prim != nullptr && (mask & 1U) == 0U) { // 0x504b5a: test %edi,%edi; je 0x504c20
      const uint8_t cnt = slot_p[7];
      if (CL_PORT_GUARD(cnt == 0U, "CL_Hitbox_CollectHurtPrims: active slot has cnt==0")) {
#ifdef CL_STRICT_HITBOX_GUARD
        abort();
#endif
      } else {
        uint8_t* hdr = cur_out;
        cur_out += 0x30U;
        for (uint8_t k = 0U; k < cnt; ++k) {
          const float* mat = actor_bone_world_mat(act, static_cast<int8_t>(prim[0x0c]));
          CL_TempMat_Load(mat);
          uint8_t* payload = cur_out + 0x10U;
          CL_TempMat_TransformVec3Mat(
              reinterpret_cast<float*>(payload), reinterpret_cast<const float*>(prim));
          memcpy(payload + 0x10U, prim + 0x10U, 16U);
          wr_u32(payload, 0x1cU, cl_ptr32_encode(mat));
          wr_u16(cur_out, 0U, 0U);
          cur_out += 0x30U;
          prim += 0x20U;
        }
        wr_u16(hdr, 0U, 1U);
        hdr[3] = si;
        wr_u32(hdr, 4U, cl_ptr32_encode(slot_p));
        wr_u32(hdr, 0x0cU, cl_ptr32_encode(cur_out));
      }
    }
    mask >>= 1U;
  }
  wr_u16(cur_out, 0U, 2U);
  validate_hitbox_prim_list(out_buf, cur_out, true);
  return cur_out;
}

// 0x00504c70 FUN_00504c70 (CL_Hitbox_TestPrimLists)
// Disassembly: 0x00504c70..0x00504db3
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Hitbox_TestPrimLists(
    void* def_buf, void* atk_buf, uint32_t* out_pair2, float* hit_pos) {
  uint8_t* def_cur = static_cast<uint8_t*>(def_buf);
  uint8_t* cur_def_hdr = nullptr;
  uint8_t* cur_atk_hdr = nullptr;
  for (;;) {
    const uint16_t dtag = rd_u16(def_cur, 0U);
    if (dtag == 1U) {
      cur_def_hdr = def_cur;
      def_cur += 0x30U;
    } else if (dtag == 2U) {
      return 0U;
    }
    CL_Hitbox_SetCurHurt(def_cur + 0x10U);
    uint8_t* atk_cur = static_cast<uint8_t*>(atk_buf);
    for (;;) {
      const uint16_t atag = rd_u16(atk_cur, 0U);
      if (atag == 1U) {
        cur_atk_hdr = atk_cur;
        atk_cur += 0x30U;
      } else if (atag == 2U) {
        break;
      }
      int32_t hit = 0;
      switch (atk_cur[2]) {
        case 0U: hit = CL_Hitbox_TestObbVsObb(atk_cur + 0x10U); break;
        case 1U:
        case 2U: hit = CL_Hitbox_TestSegVsObb(atk_cur + 0x10U); break;
        case 3U: hit = CL_Hitbox_TestSphereVsObb(atk_cur + 0x10U); break;
        default: break;
      }
      if (hit != 0) {
        float atk_mid[4] = {};
        const uint8_t ptype = atk_cur[2];
        if (ptype == 1U || ptype == 2U) {
          CL_Vec4_AddProxy(atk_mid,
                           reinterpret_cast<const float*>(atk_cur + 0x20U),
                           reinterpret_cast<const float*>(atk_cur + 0x10U));
          CL_Vec3_ScaleKeepW(atk_mid, atk_mid, 0.5f);
        } else if (ptype == 0U || ptype == 3U) {
          memcpy(atk_mid, atk_cur + 0x10U, 16U);
        }
        CL_Vec4_AddProxy(atk_mid, atk_mid, reinterpret_cast<const float*>(def_cur + 0x10U));
        CL_Vec3_ScaleKeepW(hit_pos, atk_mid, 0.5f);
        wr_u32(cur_atk_hdr, 8U, rd_u32(cur_def_hdr, 4U));
        out_pair2[0] = cl_ptr32_encode(cur_atk_hdr);
        out_pair2[1] = cl_ptr32_encode(cur_def_hdr);
        return 1U;
      }
      atk_cur += 0x30U;
    }
    def_cur += 0x30U;
  }
}

// 0x00504410 FUN_00504410 (CL_Combat_ResolveAttackHitboxes)
// Disassembly: 0x00504410..0x0050485b
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Combat_ResolveAttackHitboxes(void) {
  static const int16_t kNbrDelta_00598480[4][3] = {
    { -1, -16,  1 },
    {  1, -16, -1 },
    { -1,  16,  1 },
    {  1,  16, -1 },
  };
  uint8_t* stage = reinterpret_cast<uint8_t*>(
      CL_GLOBAL_VAR(uintptr_t, g_StageSlotPtr, 0x00ad0404));
  const int16_t cell_cnt = rd_i16(stage, 0xa418U);
  if (cell_cnt <= 0) return;

  uint8_t atk_buf[64 * 0x30];
  uint8_t def_buf[64 * 0x30];

  for (int32_t ci = static_cast<int32_t>(cell_cnt) - 1; ci >= 0; --ci) {
    uint8_t* base_cell = cl_ptr32_decode<uint8_t>(
        rd_u32(stage, 0xa004U + static_cast<size_t>(ci) * 4U));

    uint32_t atk_mask = 0x2408bU;
    uint32_t def_mask = 0x8240U;
    for (int pair = 0; pair < 6; ++pair) {
      const uint32_t atk_f = atk_mask & 7U;
      const uint32_t def_f = def_mask & 7U;
      uint32_t atk_h = rd_u32(base_cell, 0x58U + static_cast<size_t>(atk_f) * 12U);
      while (atk_h != 0U) {
        uint8_t* atk = cl_ptr32_decode<uint8_t>(atk_h);
        void* atk_end = CL_Hitbox_CollectAtkPrims(atk, atk_buf);
        if (atk_end != atk_buf) {
          const uint8_t quad = atk[0x1d] & 3U;
          uint8_t* cur_cell = base_cell;
          for (int step = 0; step < 4; ++step) {
            if (cur_cell >= stage + 0x40U && cur_cell < stage + 0xa040U) {
              uint32_t def_h = rd_u32(cur_cell, 0x58U + static_cast<size_t>(def_f) * 12U);
              while (def_h != 0U) {
                uint8_t* def = cl_ptr32_decode<uint8_t>(def_h);
                void* def_end = CL_Hitbox_CollectHurtPrims(def, def_buf);
                if (def_end != def_buf) {
                  uint32_t m_pair[2] = {};
                  float hit_pos[4] = {};
                  if (CL_Hitbox_TestPrimLists(def_buf, atk_buf, m_pair, hit_pos) != 0U) {
                    const uint8_t* m_atk = cl_ptr32_decode<uint8_t>(m_pair[0]);
                    const uint8_t* m_def = cl_ptr32_decode<uint8_t>(m_pair[1]);
                    const uint8_t* atk_slot = cl_ptr32_decode<uint8_t>(rd_u32(m_atk, 4U));
                    const uint8_t* hurt_slot = cl_ptr32_decode<uint8_t>(rd_u32(m_atk, 8U));
                    const uint8_t seq = atk_slot[5];
                    if (CL_Hitbox_CheckHitSeqDup(def + 0xb4U, seq) == 0ULL) {
                      const uint8_t ring_i = static_cast<uint8_t>((def[0x18f] + 1U) & 0x0fU);
                      def[0x18f] = ring_i;
                      def[0xb4U + ring_i] = seq;

                      const uint8_t hit_idx = atk_slot[4];
                      const uint8_t* p00 = cl_ptr32_decode<uint8_t>(
                          rd_u32(hitbox_menu_u8(0x00ad62b8U), 0U));
                      const uint8_t* atk_row = nullptr;
                      if ((hit_idx & 0x80U) != 0U) {
                        if (p00 && rd_u32(p00, 0x1cU) != 0U) {
                          const uint8_t* tbl = cl_ptr32_decode<uint8_t>(rd_u32(p00, 0x1cU));
                          if (tbl) atk_row = tbl + static_cast<size_t>(hit_idx & 0x7fU) * 24U;
                        }
                      } else {
                        const uint8_t* tbl = cl_ptr32_decode<uint8_t>(rd_u32(atk, 0x734U));
                        if (tbl) atk_row = tbl + static_cast<size_t>(hit_idx) * 24U;
                      }

                      // 0x005045b4: Player/Legion hit EXP (+1 Sieg, +2 Legion)
                      if (atk[0x20] == 0U) {
                        const uint32_t add_exp = (atk[0x1d0] != 0U) ? 2U : 1U;
                        const uint8_t slot_mode = *hitbox_menu_u8(0x00ad9b3eU);
                        const uint32_t exp_va = 0x00ad9b94U + static_cast<uint32_t>(slot_mode) * 0x18U;
                        uint32_t v = rd_u32(hitbox_menu_u8(exp_va), 0U);
                        v = (v + add_exp < add_exp) ? 0xffffffffU : (v + add_exp);
                        wr_u32(hitbox_menu_u8(exp_va), 0U, v);
                        uint32_t v2 = rd_u32(hitbox_menu_u8(0x00ad6358U), 0U);
                        v2 = (v2 + add_exp < add_exp) ? 0xffffffffU : (v2 + add_exp);
                        wr_u32(hitbox_menu_u8(0x00ad6358U), 0U, v2);
                      }

                      // 0x0050461f: Damage calculation
                      if (atk_row) {
                        const int32_t base_dmg = rd_i16(atk_row, 2U);
                        if (base_dmg != 0) {
                          const uint8_t h_idx = hurt_slot[4];
                          const uint8_t* hurt_row = nullptr;
                          if ((h_idx & 0x80U) != 0U) {
                            if (p00 && rd_u32(p00, 0x1cU) != 0U) {
                              const uint8_t* tbl = cl_ptr32_decode<uint8_t>(rd_u32(p00, 0x1cU));
                              if (tbl) hurt_row = tbl + static_cast<size_t>(h_idx & 0x7fU) * 8U;
                            }
                          } else {
                            const uint8_t* tbl = cl_ptr32_decode<uint8_t>(rd_u32(def, 0x738U));
                            if (tbl) hurt_row = tbl + static_cast<size_t>(h_idx) * 8U;
                          }
                          int32_t mul = 0x1000;
                          int16_t hurt_scale = 0x1000;
                          if (hurt_row && p00) {
                            const uint32_t ea = atk_row[1];
                            const uint32_t ed = hurt_row[2];
                            mul = rd_i16(p00, 0xa90U + static_cast<size_t>((ea << 6U) + ed) * 2U);
                            hurt_scale = rd_i16(hurt_row, 0U);
                          }
                          int32_t dmg = (mul * rd_i16(def, 0x190U)) >> 12;
                          if (dmg != 0) {
                            dmg = (dmg * rd_i16(atk, 0x192U)) >> 12;
                            if (hurt_scale != 0) {
                              dmg = (dmg * hurt_scale) >> 12;
                            }
                            dmg = (dmg * base_dmg) >> 12;
                            if (dmg == 0) dmg = 1;
                            if (hurt_scale != 0) {
                              wr_u32(def, 0x1e18U, static_cast<uint32_t>(
                                  static_cast<int32_t>(rd_u32(def, 0x1e18U)) + dmg));
                            }
                            const size_t part_off = 0x1a4U + static_cast<size_t>(m_def[3] & 7U) * 2U;
                            wr_u16(def, part_off, static_cast<uint16_t>(rd_u16(def, part_off) + dmg));
                          }
                        }
                      }

                      // 0x005046e2: Store hit info onto defender
                      if ((def[0x185] & 1U) == 0U || def[0xd2] < atk_slot[6]) {
                        def[0x185] = static_cast<uint8_t>(def[0x185] | 1U);
                        wr_u32(def, 0xccU, rd_u32(atk_slot, 0U));
                        wr_u32(def, 0xd0U, rd_u32(atk_slot, 4U));
                        def[0x18d] = hurt_slot[4];
                        wr_u32(def, 0x158U, rd_u32(atk, 0U));
                        wr_u32(def, 0x1b4U, cl_ptr32_encode(atk));
                        memcpy(def + 0xa4U, hit_pos, 16U);
                      }

                      // 0x00504756: Propagate flags & attacker hit confirmation
                      wr_u32(def, 0x19cU, rd_u32(def, 0x19cU) | rd_u32(atk, 0x198U));
                      wr_u32(atk, 0x1a0U, rd_u32(atk, 0x1a0U) | rd_u32(def, 0x198U));
                      atk[0x185] = static_cast<uint8_t>(atk[0x185] | 2U);
                      wr_u32(atk, 0xc4U, rd_u32(hurt_slot, 0U));
                      wr_u32(atk, 0xc8U, rd_u32(hurt_slot, 4U));
                      wr_u32(atk, 0x154U, rd_u32(def, 0U));
                    }
                  }
                }
                def_h = rd_u32(def, 0x14U);
              }
            }
            if (step < 3) {
              cur_cell = cur_cell + kNbrDelta_00598480[quad][step] * 0xa0;
            }
          }
        }
        atk_h = rd_u32(atk, 0x14U);
      }
      atk_mask >>= 3U;
      def_mask >>= 3U;
    }
  }
}

// 0x00504400 FUN_00504400 (CL_Combat_HitboxPass)
// Disassembly: 0x00504400..0x0050440e
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Combat_HitboxPass(void) {
  if (CL_GLOBAL_VAR(uint32_t, g_GameUpdatePhase, 0x00acad58) == 0U) {
    CL_Combat_ResolveAttackHitboxes();
  }
}

// 0x005053c0 FUN_005053c0 (CL_WallCol_ResetCount)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_WallCol_ResetCount(void) {
  uint32_t z = 0U;
  memcpy(CL_GLOBAL_PTR(uint8_t, g_WallColScratch, 0x00b1db48) + 4U, &z, 4U);
}

// 0x004f7ce0 FUN_004f7ce0 (CL_Stage_IsTileWalkable)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t CL_CDECL CL_Stage_IsTileWalkable(const float* pos) {
  const int32_t gx = world_coord_to_tile(pos[0]);
  const int32_t gz = world_coord_to_tile(pos[2]);
  if (gx >= 1 && gx < 0xf && gz >= 1 && gz < 0xf) {
    const uint8_t* slot = reinterpret_cast<const uint8_t*>(
        CL_GLOBAL_VAR(uintptr_t, g_StageSlotPtr, 0x00ad0404));
    return (rd_u32(slot, static_cast<size_t>((gz * 0x10 + gx) * 0xa0 + 0x28)) != 0U) ? 1U : 0U;
  }
  return 0U;
}

// 0x00458430 FUN_00458430 (CL_Combat_FindTargetInRangeIfTileValid)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Combat_FindTargetInRangeIfTileValid(
    uint8_t* act, float min_range, float max_range, float half_fov) {
  if (CL_Stage_IsTileWalkable(reinterpret_cast<const float*>(act + 0x750U)) == 0U) {
    return 0U;
  }
  return CL_Enemy_FindNearestTarget(act, min_range, max_range, half_fov);
}

} // namespace cl_decomp
