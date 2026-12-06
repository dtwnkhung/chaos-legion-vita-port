#include "cl_types.h"
#include "cl_globals.h"
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

namespace cl_decomp {

extern "C" void* CL_CDECL CL_VfsPool_Alloc(uint32_t size, int32_t list_idx);

namespace {

// On 32-bit targets (Win32 / PS Vita), Chaos Legion stores direct 32-bit pointers
// inside relocated .CPC chunks. On 64-bit host tests we store 32-bit offsets relative
// to `base` so unit tests verify the exact relocation math without pointer truncation.
// helper: portable CPC chunk pointer relocation writer
inline void reloc_write(const uint8_t* base, uint8_t* slot, const uint8_t* target) {
#if INTPTR_MAX == INT32_MAX
  (void)base;
  const uint32_t u = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(target));
  memcpy(slot, &u, sizeof(u));
#else
  const uint32_t u = target ? static_cast<uint32_t>(target - base) : 0U;
  memcpy(slot, &u, sizeof(u));
#endif
}

// helper: portable CPC chunk pointer relocation reader
inline uint8_t* reloc_read(uint8_t* base, const uint8_t* slot) {
  uint32_t off = 0U;
  memcpy(&off, slot, sizeof(off));
#if INTPTR_MAX == INT32_MAX
  (void)base;
  return reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(off));
#else
  if (off == 0U) return nullptr;
  if ((off & 0x80000000U) != 0U) {
    return cl_ptr32_decode<uint8_t>(off);
  }
  return base ? (base + off) : nullptr;
#endif
}

static uint8_t* g_active_cpc_base = nullptr;

// helper: active CPC base setter for host/loader tests
extern "C" void CL_CDECL CL_SetActiveCpcBase(const void* base) {
  g_active_cpc_base = const_cast<uint8_t*>(reinterpret_cast<const uint8_t*>(base));
}
// helper: active CPC base getter for host/loader tests
extern "C" const uint8_t* CL_CDECL CL_GetActiveCpcBase(void) {
  return g_active_cpc_base;
}

// helper: unaligned read int32_t
inline int32_t rd_i32(const uint8_t* p, size_t off) {
  int32_t v = 0;
  memcpy(&v, p + off, sizeof(v));
  return v;
}

// helper: unaligned read uint32_t
inline uint32_t rd_u32(const uint8_t* p, size_t off) {
  uint32_t v = 0;
  memcpy(&v, p + off, sizeof(v));
  return v;
}

// helper: shared portable CPC animation track relocator implementation
inline uint8_t* relocate_anim_track_impl(uint8_t* base, uint8_t* cur, uint8_t* slot) {
  reloc_write(base, slot + 0x00, cur);
  const int32_t count = rd_i32(slot, 0x04);
  cur += count * 0x24;
  for (int32_t i = 0; i < count; ++i) {
    uint8_t* entry = reloc_read(base, slot + 0x00) + static_cast<size_t>(i) * 0x24U;
    reloc_write(base, entry + 0x00, cur);
    cur += rd_i32(entry, 0x1c) * rd_i32(entry, 0x04);
    reloc_write(base, entry + 0x08, cur);
    cur += rd_i32(entry, 0x0c) * 2;
    reloc_write(base, entry + 0x10, cur);
    cur += rd_i32(entry, 0x04) * 2;
  }
  return cur;
}

} // namespace

// 0x00545950 FUN_00545950 (CL_List_Append)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_List_Append(uint32_t* head32, void* node) {
  const uint32_t node_h = cl_ptr32_encode(node);
  if (*head32 == 0U) {
    *head32 = node_h;
    return;
  }
  uint32_t* cur = cl_ptr32_decode<uint32_t>(*head32);
  while (*cur != 0U) {
    cur = cl_ptr32_decode<uint32_t>(*cur);
  }
  *cur = node_h;
}

// 0x00543db0 FUN_00543db0 (CL_Vec3_Copy)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Vec3_Copy(uint32_t* dst, const uint32_t* src) {
  memcpy(dst, src, 12U);
}

// 0x005485a0 FUN_005485a0 (CL_Cpc_FindBoneById)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_Cpc_FindBoneById(const void* model_ptr, int32_t bone_id, int32_t start_idx) {
  const uint8_t* base = reinterpret_cast<const uint8_t*>(model_ptr);
  const int32_t count = rd_i32(base, 0x2a0);
  if (start_idx < count) {
    const uint8_t* p = base + static_cast<size_t>(start_idx + 4) * 0x38U;
    int32_t idx = start_idx;
    do {
      if (rd_i32(p, 0) == bone_id) {
        return idx;
      }
      ++idx;
      p += 0x38;
    } while (idx < count);
  }
  return -1;
}

// 0x005559c0 FUN_005559c0 (CL_Cpc_RelocateAnimTrack)
// @verified: emu_ab
// @vita: yes
extern "C" void* CL_CDECL CL_Cpc_RelocateAnimTrack(void* cur_ptr, void* track_slot) {
  uint8_t* base = g_active_cpc_base ? g_active_cpc_base : reinterpret_cast<uint8_t*>(track_slot);
  return relocate_anim_track_impl(base, reinterpret_cast<uint8_t*>(cur_ptr), reinterpret_cast<uint8_t*>(track_slot));
}

// 0x00555560 FUN_00555560 (CL_Cpc_RelocatePointers)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Cpc_RelocatePointers(void* cpc_buf) {
  uint8_t* base = reinterpret_cast<uint8_t*>(cpc_buf);
  uint8_t* cur = base + 0x58;

  reloc_write(base, base + 0x00, cur);
  const uint32_t cnt_1 = rd_u32(base, 0x04);
  cur += static_cast<size_t>(cnt_1) * 0x3aU * 4U;

  reloc_write(base, base + 0x08, cur);
  cur += static_cast<size_t>(rd_i32(base, 0x0c)) * 4U;

  reloc_write(base, base + 0x18, cur);
  const int32_t cnt_7 = rd_i32(base, 0x1c);
  const uint32_t cnt_9 = rd_u32(base, 0x24);
  reloc_write(base, base + 0x20, cur + static_cast<size_t>(cnt_7) * 0x22U * 4U);
  cur += (static_cast<size_t>(cnt_7) * 0x22U + static_cast<size_t>(cnt_9) * 0x24U) * 4U;

  if (cnt_9 != 0U) {
    for (uint32_t i = 0; i < cnt_9; ++i) {
      uint8_t* item = reloc_read(base, base + 0x20) + static_cast<size_t>(i) * 0x90U;
      reloc_write(base, item + 0x80, cur);
      cur += static_cast<size_t>(rd_i32(item, 0x84)) * 2U;
    }
  }

  const uint32_t cnt_5 = rd_u32(base, 0x14);
  reloc_write(base, base + 0x10, cur);
  cur += static_cast<size_t>(cnt_5) * 7U * 4U;

  const uint32_t cnt_b = rd_u32(base, 0x2c);
  reloc_write(base, base + 0x28, cur);
  cur += static_cast<size_t>(cnt_b) * 0x60U * 4U;

  reloc_write(base, base + 0x30, cur);
  cur += static_cast<size_t>(rd_i32(base, 0x34)) * 0xa9U * 4U;

  reloc_write(base, base + 0x38, cur);
  cur += static_cast<size_t>(rd_i32(base, 0x3c)) * 0x65U * 4U;

  reloc_write(base, base + 0x40, cur);
  cur += static_cast<size_t>(rd_i32(base, 0x44)) * 0x31U * 4U;

  reloc_write(base, base + 0x48, cur);
  const int32_t cnt_13 = rd_i32(base, 0x4c);
  const int32_t cnt_15 = rd_i32(base, 0x54);
  reloc_write(base, base + 0x50, cur + static_cast<size_t>(cnt_13) * 0x3bU * 4U);
  cur += (static_cast<size_t>(cnt_13) * 0x3bU + static_cast<size_t>(cnt_15) * 0x8cU) * 4U;

  for (uint32_t idx = 0; idx < cnt_1; ++idx) {
    uint8_t* rec = reloc_read(base, base + 0x00) + static_cast<size_t>(idx) * 0xe8U;
    reloc_write(base, rec + 0x88, cur);
    const int32_t sub_cnt = rd_i32(rec, 0x8c);
    cur += static_cast<size_t>(sub_cnt) * 0x2bU * 4U;
    for (int32_t s = 0; s < sub_cnt; ++s) {
      uint8_t* sub = reloc_read(base, rec + 0x88) + static_cast<size_t>(s) * 0xacU;
      reloc_write(base, sub + 0x00, cur);
      cur += static_cast<size_t>(rd_i32(sub, 0x50)) * 4U;
      reloc_write(base, sub + 0x4c, cur);
      cur += static_cast<size_t>(rd_i32(sub, 0x50)) * 0x0eU * 4U;
      reloc_write(base, sub + 0x54, cur);
      cur += static_cast<size_t>(rd_i32(sub, 0x58)) * 0x20U * 4U;
      reloc_write(base, sub + 0x5c, cur);
      const size_t n18 = static_cast<size_t>(rd_i32(sub, 0x60));
      const size_t n1a = static_cast<size_t>(rd_i32(sub, 0x68));
      reloc_write(base, sub + 0x64, cur + n18 * 8U * 4U);
      cur += (n18 * 8U + n1a * 8U) * 4U;
    }
    reloc_write(base, rec + 0x94, cur);
    cur += static_cast<size_t>(rd_i32(rec, 0x98)) * 4U;
  }

  for (uint32_t i = 0; i < cnt_5; ++i) {
    uint8_t* tex_ent = reloc_read(base, base + 0x10) + static_cast<size_t>(i) * 0x1cU;
    reloc_write(base, tex_ent + 0x00, cur);
    const int32_t u4 = rd_i32(tex_ent, 0x04);
    const int32_t u8 = rd_i32(tex_ent, 0x08);
    cur += static_cast<size_t>(u4) * ((u8 < 0) ? 8U : 0x24U);
  }

  for (uint32_t idx = 0; idx < cnt_b; ++idx) {
    uint8_t* obj = reloc_read(base, base + 0x28) + static_cast<size_t>(idx) * 0x180U;
    reloc_write(base, obj + 0x128, cur);
    cur += static_cast<size_t>(rd_i32(obj, 0x12c)) * 3U * 4U;
    reloc_write(base, obj + 0x130, cur);
    cur += static_cast<size_t>(rd_i32(obj, 0x134)) * 3U * 4U;
    reloc_write(base, obj + 0x138, cur);
    cur += static_cast<size_t>(rd_i32(obj, 0x13c)) * 3U * 4U;
    reloc_write(base, obj + 0x120, cur);
    cur += static_cast<size_t>(rd_i32(obj, 0x124)) * 0x16U * 4U;
    reloc_write(base, obj + 0x118, cur);
    uint8_t* p104 = cur + static_cast<size_t>(rd_i32(obj, 0x11c)) * 0x4fU * 4U;
    reloc_write(base, obj + 0x104, p104);
    uint8_t* bcur = p104 + static_cast<size_t>(rd_i32(obj, 0x108)) * 2U;
    reloc_write(base, obj + 0x110, bcur);
    bcur += static_cast<size_t>(rd_i32(obj, 0x114)) * 2U;
    reloc_write(base, obj + 0x140, bcur);
    const int32_t n144 = rd_i32(obj, 0x144);
    bcur += static_cast<size_t>(n144) * 0x90U;
    for (int32_t k = 0; k < n144; ++k) {
      uint8_t* m0 = reloc_read(base, obj + 0x140) + static_cast<size_t>(k) * 0x90U;
      reloc_write(base, m0 + 0x80, bcur);
      bcur += static_cast<size_t>(rd_i32(m0, 0x84)) * 0x10U;
    }
    reloc_write(base, obj + 0x148, bcur);
    const int32_t n14c = rd_i32(obj, 0x14c);
    bcur += static_cast<size_t>(n14c) * 0x98U;
    for (int32_t k = 0; k < n14c; ++k) {
      uint8_t* m1 = reloc_read(base, obj + 0x148) + static_cast<size_t>(k) * 0x98U;
      reloc_write(base, m1 + 0x80, bcur);
      bcur += static_cast<size_t>(rd_i32(m1, 0x84)) * 2U;
      reloc_write(base, m1 + 0x88, bcur);
      bcur += static_cast<size_t>(rd_i32(m1, 0x8c)) * 0x0cU;
      reloc_write(base, m1 + 0x90, bcur);
      bcur += static_cast<size_t>(rd_i32(m1, 0x94)) * 0x0cU;
    }
    reloc_write(base, obj + 0x150, bcur);
    const int32_t n154 = rd_i32(obj, 0x154);
    bcur += static_cast<size_t>(n154) * 0xfcU;
    for (int32_t k = 0; k < n154; ++k) {
      uint8_t* m2 = reloc_read(base, obj + 0x150) + static_cast<size_t>(k) * 0xfcU;
      reloc_write(base, m2 + 0xd8, bcur);
      bcur += static_cast<size_t>(rd_i32(m2, 0xdc)) * 0x10U;
      reloc_write(base, m2 + 0xe0, bcur);
      bcur += static_cast<size_t>(rd_i32(m2, 0xe4)) * 8U;
      reloc_write(base, m2 + 0xe8, bcur);
      bcur += static_cast<size_t>(rd_i32(m2, 0xec)) * 2U;
      reloc_write(base, m2 + 0xf4, bcur);
      bcur += static_cast<size_t>(rd_i32(m2, 0xf8)) * 2U;
    }
    reloc_write(base, obj + 0x158, bcur);
    const int32_t n15c = rd_i32(obj, 0x15c);
    cur = bcur + static_cast<size_t>(n15c) * 0x30U;
    for (int32_t k = 0; k < n15c; ++k) {
      uint8_t* m3 = reloc_read(base, obj + 0x158) + static_cast<size_t>(k) * 0x30U;
      reloc_write(base, m3 + 0x14, cur);
      uint8_t* c1c = cur + static_cast<size_t>(rd_i32(m3, 0x18)) * 4U * 4U;
      reloc_write(base, m3 + 0x1c, c1c);
      uint8_t* c28 = c1c + static_cast<size_t>(rd_i32(m3, 0x20)) * 2U;
      reloc_write(base, m3 + 0x28, c28);
      cur = c28 + static_cast<size_t>(rd_i32(m3, 0x2c)) * 2U;
    }
  }
}

// 0x00555a20 FUN_00555a20 (CL_Cpc_RelocatePointersAlt)
// @verified: emu_ab
// @vita: yes
extern "C" void* CL_CDECL CL_Cpc_RelocatePointersAlt(void* cpc_buf) {
  uint8_t* base = reinterpret_cast<uint8_t*>(cpc_buf);
  uint8_t* cur = base + 0x58;

  reloc_write(base, base + 0x00, cur);
  const uint32_t cnt_1 = rd_u32(base, 0x04);
  cur += static_cast<size_t>(cnt_1) * 0x3aU * 4U;

  reloc_write(base, base + 0x08, cur);
  cur += static_cast<size_t>(rd_i32(base, 0x0c)) * 4U;

  reloc_write(base, base + 0x18, cur);
  const int32_t cnt_7 = rd_i32(base, 0x1c);
  const uint32_t cnt_9 = rd_u32(base, 0x24);
  reloc_write(base, base + 0x20, cur + static_cast<size_t>(cnt_7) * 0x22U * 4U);
  cur += (static_cast<size_t>(cnt_7) * 0x22U + static_cast<size_t>(cnt_9) * 0x24U) * 4U;

  for (uint32_t i = 0; i < cnt_9; ++i) {
    uint8_t* item = reloc_read(base, base + 0x20) + static_cast<size_t>(i) * 0x90U;
    reloc_write(base, item + 0x80, cur);
    cur += static_cast<size_t>(rd_i32(item, 0x84)) * 2U;
  }

  const uint32_t cnt_5 = rd_u32(base, 0x14);
  reloc_write(base, base + 0x10, cur);
  cur += static_cast<size_t>(cnt_5) * 7U * 4U;

  const uint32_t cnt_b = rd_u32(base, 0x2c);
  reloc_write(base, base + 0x28, cur);
  cur += static_cast<size_t>(cnt_b) * 0x60U * 4U;

  reloc_write(base, base + 0x30, cur);
  cur += static_cast<size_t>(rd_i32(base, 0x34)) * 0xa9U * 4U;

  reloc_write(base, base + 0x38, cur);
  cur += static_cast<size_t>(rd_i32(base, 0x3c)) * 0x65U * 4U;

  reloc_write(base, base + 0x40, cur);
  cur += static_cast<size_t>(rd_i32(base, 0x44)) * 0x31U * 4U;

  reloc_write(base, base + 0x48, cur);
  const int32_t cnt_13 = rd_i32(base, 0x4c);
  const int32_t cnt_15 = rd_i32(base, 0x54);
  reloc_write(base, base + 0x50, cur + static_cast<size_t>(cnt_13) * 0x3bU * 4U);
  cur += (static_cast<size_t>(cnt_13) * 0x3bU + static_cast<size_t>(cnt_15) * 0x8cU) * 4U;

  for (uint32_t idx = 0; idx < cnt_1; ++idx) {
    uint8_t* rec = reloc_read(base, base + 0x00) + static_cast<size_t>(idx) * 0xe8U;
    reloc_write(base, rec + 0x88, cur);
    const int32_t sub_cnt = rd_i32(rec, 0x8c);
    cur += static_cast<size_t>(sub_cnt) * 0x2bU * 4U;
    for (int32_t s = 0; s < sub_cnt; ++s) {
      uint8_t* sub = reloc_read(base, rec + 0x88) + static_cast<size_t>(s) * 0xacU;
      reloc_write(base, sub + 0x00, cur);
      cur += static_cast<size_t>(rd_i32(sub, 0x50)) * 4U;
      reloc_write(base, sub + 0x4c, cur);
      cur += static_cast<size_t>(rd_i32(sub, 0x50)) * 0x0eU * 4U;
      reloc_write(base, sub + 0x54, cur);
      cur += static_cast<size_t>(rd_i32(sub, 0x58)) * 0x20U * 4U;
      reloc_write(base, sub + 0x5c, cur);
      const size_t n18 = static_cast<size_t>(rd_i32(sub, 0x60));
      const size_t n1a = static_cast<size_t>(rd_i32(sub, 0x68));
      reloc_write(base, sub + 0x64, cur + n18 * 8U * 4U);
      cur += (n18 * 8U + n1a * 8U) * 4U;
    }
    reloc_write(base, rec + 0x94, cur);
    cur += static_cast<size_t>(rd_i32(rec, 0x98)) * 4U;
  }

  for (uint32_t i = 0; i < cnt_5; ++i) {
    uint8_t* tex_ent = reloc_read(base, base + 0x10) + static_cast<size_t>(i) * 0x1cU;
    reloc_write(base, tex_ent + 0x00, cur);
    const int32_t u4 = rd_i32(tex_ent, 0x04);
    const int32_t u8 = rd_i32(tex_ent, 0x08);
    cur += static_cast<size_t>(u4) * ((u8 < 0) ? 8U : 0x24U);
  }

  if (cnt_b != 0U) {
    uint8_t* prev_base = g_active_cpc_base;
    g_active_cpc_base = base;
    uint8_t* first_obj = reloc_read(base, base + 0x28);
    reloc_write(base, first_obj + 0x128, cur);
    const int32_t n300 = rd_i32(first_obj, 0x12c);
    cur += static_cast<size_t>(n300) * 0x0bU * 4U;
    for (int32_t i = 0; i < n300; ++i) {
      uint8_t* track = reloc_read(base, first_obj + 0x128) + static_cast<size_t>(i) * 0x2cU;
      cur = reinterpret_cast<uint8_t*>(CL_Cpc_RelocateAnimTrack(cur, track));
      reloc_write(base, track + 0x08, cur);
      const int32_t n0c = rd_i32(track, 0x0c);
      cur += static_cast<size_t>(n0c) * 8U;
      for (int32_t k = 0; k < n0c; ++k) {
        cur = reinterpret_cast<uint8_t*>(CL_Cpc_RelocateAnimTrack(cur, reloc_read(base, track + 0x08) + static_cast<size_t>(k) * 8U));
      }
      reloc_write(base, track + 0x10, cur);
      const int32_t n14 = rd_i32(track, 0x14);
      cur += static_cast<size_t>(n14) * 8U;
      for (int32_t k = 0; k < n14; ++k) {
        cur = reinterpret_cast<uint8_t*>(CL_Cpc_RelocateAnimTrack(cur, reloc_read(base, track + 0x10) + static_cast<size_t>(k) * 8U));
      }
    }
    g_active_cpc_base = prev_base;
  }

  for (uint32_t idx = 0; idx < cnt_b; ++idx) {
    uint8_t* obj = reloc_read(base, base + 0x28) + static_cast<size_t>(idx) * 0x180U;
    reloc_write(base, obj + 0x140, cur);
    const int32_t n144 = rd_i32(obj, 0x144);
    cur += static_cast<size_t>(n144) * 0x24U * 4U;
    for (int32_t k = 0; k < n144; ++k) {
      uint8_t* m0 = reloc_read(base, obj + 0x140) + static_cast<size_t>(k) * 0x90U;
      reloc_write(base, m0 + 0x80, cur);
      cur += static_cast<size_t>(rd_i32(m0, 0x84)) * 4U * 4U;
    }
    reloc_write(base, obj + 0x148, cur);
    const int32_t n14c = rd_i32(obj, 0x14c);
    uint8_t* p14c = cur + static_cast<size_t>(n14c) * 0x26U * 4U;
    for (int32_t k = 0; k < n14c; ++k) {
      uint8_t* m1 = reloc_read(base, obj + 0x148) + static_cast<size_t>(k) * 0x98U;
      reloc_write(base, m1 + 0x80, p14c);
      p14c += static_cast<size_t>(rd_i32(m1, 0x84)) * 2U;
      reloc_write(base, m1 + 0x88, p14c);
      p14c += static_cast<size_t>(rd_i32(m1, 0x8c)) * 0x0cU;
      reloc_write(base, m1 + 0x90, p14c);
      p14c += static_cast<size_t>(rd_i32(m1, 0x94)) * 0x0cU;
    }
    reloc_write(base, obj + 0x150, p14c);
    const int32_t n154 = rd_i32(obj, 0x154);
    const int32_t n15c = rd_i32(obj, 0x15c);
    reloc_write(base, obj + 0x158, p14c + static_cast<size_t>(n154) * 0x3fU * 4U);
    cur = p14c + (static_cast<size_t>(n154) * 0x3fU + static_cast<size_t>(n15c) * 0x0cU) * 4U;
  }

  return cpc_buf;
}

// 0x00551bd0 FUN_00551bd0 (CL_Cpc_InitFromMem)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Cpc_InitFromMem(void** out_ptr, void* cpc_buf) {
  CL_Cpc_RelocatePointers(cpc_buf);
  if (out_ptr) {
    *out_ptr = cpc_buf;
  }
  return 1U;
}

// 0x00551bf0 FUN_00551bf0 (CL_Cpc_InitAltFromMem)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Cpc_InitAltFromMem(void** out_ptr, void* cpc_buf) {
  void* res = CL_Cpc_RelocatePointersAlt(cpc_buf);
  if (out_ptr) {
    *out_ptr = res;
  }
  return 1U;
}

// 0x0050d419 FUN_0050d419 (CL_Mat4_Mul / D3DXMatrixMultiply)
// @verified: emu_ab
// @vita: yes
extern "C" float* CL_STDCALL CL_Mat4_Mul(float* out, const float* a, const float* b) {
  extern int32_t CL_CDECL CL_D3DX_CpuOptimizations(int32_t enable);
  CL_D3DX_CpuOptimizations(1);
  // Copy inputs locally so 2-byte-aligned .CPC chunks (e.g. y009.cpc sm+0x84) do not fault ARMv7 vldr.
  float ma[16], mb[16];
  memcpy(ma, a, sizeof(ma));
  memcpy(mb, b, sizeof(mb));
  float tmp[16];
  for (int r = 0; r < 4; ++r) {
    for (int c = 0; c < 4; ++c) {
      tmp[r * 4 + c] =
          ma[r * 4 + 0] * mb[0 * 4 + c] +
          ma[r * 4 + 1] * mb[1 * 4 + c] +
          ma[r * 4 + 2] * mb[2 * 4 + c] +
          ma[r * 4 + 3] * mb[3 * 4 + c];
    }
  }
  memcpy(out, tmp, sizeof(tmp));
  return out;
}

// 0x0050ddd9 FUN_0050ddd9 (CL_Mat4_RotX / D3DXMatrixRotationX)
// @verified: emu_ab
// @vita: yes
extern "C" float* CL_STDCALL CL_Mat4_RotX(float* out, float angle) {
  extern int32_t CL_CDECL CL_D3DX_CpuOptimizations(int32_t enable);
  CL_D3DX_CpuOptimizations(1);
  const float c = cosf(angle);
  const float s = sinf(angle);
  memset(out, 0, 16U * sizeof(float));
  out[0] = 1.0f;
  out[5] = c;
  out[6] = s;
  out[9] = -s;
  out[10] = c;
  out[15] = 1.0f;
  return out;
}

// 0x0050de75 FUN_0050de75 (CL_Mat4_RotY / D3DXMatrixRotationY)
// @verified: emu_ab
// @vita: yes
extern "C" float* CL_STDCALL CL_Mat4_RotY(float* out, float angle) {
  extern int32_t CL_CDECL CL_D3DX_CpuOptimizations(int32_t enable);
  CL_D3DX_CpuOptimizations(1);
  const float c = cosf(angle);
  const float s = sinf(angle);
  memset(out, 0, 16U * sizeof(float));
  out[0] = c;
  out[2] = -s;
  out[5] = 1.0f;
  out[8] = s;
  out[10] = c;
  out[15] = 1.0f;
  return out;
}

// 0x0050df12 FUN_0050df12 (CL_Mat4_RotZ / D3DXMatrixRotationZ)
// @verified: emu_ab
// @vita: yes
extern "C" float* CL_STDCALL CL_Mat4_RotZ(float* out, float angle) {
  extern int32_t CL_CDECL CL_D3DX_CpuOptimizations(int32_t enable);
  CL_D3DX_CpuOptimizations(1);
  const float c = cosf(angle);
  const float s = sinf(angle);
  memset(out, 0, 16U * sizeof(float));
  out[0] = c;
  out[1] = s;
  out[4] = -s;
  out[5] = c;
  out[10] = 1.0f;
  out[15] = 1.0f;
  return out;
}

// 0x00543d20 FUN_00543d20 (CL_Mat4_MulRotZ)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Mat4_MulRotZ(float* out, const float* in, float angle) {
  float rot[16];
  CL_Mat4_RotZ(rot, angle);
  CL_Mat4_Mul(out, in, rot);
}

// 0x00543d50 FUN_00543d50 (CL_Mat4_MulRotX)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Mat4_MulRotX(float* out, const float* in, float angle) {
  float rot[16];
  CL_Mat4_RotX(rot, angle);
  CL_Mat4_Mul(out, in, rot);
}

// 0x00543d80 FUN_00543d80 (CL_Mat4_MulRotY)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Mat4_MulRotY(float* out, const float* in, float angle) {
  float rot[16];
  CL_Mat4_RotY(rot, angle);
  CL_Mat4_Mul(out, in, rot);
}

// 0x00548540 FUN_00548540 (CL_Mat4_FromEulerYXZ)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Mat4_FromEulerYXZ(float* out, const float* euler_xyz) {
  float tmp0[16];
  float tmp1[16];
  CL_Mat4_MulRotZ(tmp0, CL_GLOBAL_PTR(float, g_IdentityMat4, 0x00607ea4), euler_xyz[2]);
  CL_Mat4_MulRotX(tmp1, tmp0, euler_xyz[0]);
  CL_Mat4_MulRotY(out, tmp1, euler_xyz[1]);
}

// 0x00541180 FUN_00541180 (CL_Scene_Malloc)
// @verified: emu_ab
// @vita: yes
extern "C" void* CL_CDECL CL_Scene_Malloc(uint32_t size) {
  return malloc(size);
}

// 0x00545950 FUN_00545950 (CL_List32_Append)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_List32_Append(uint32_t* head32, void* node) {
  const uint32_t node_h = cl_ptr32_encode(node);
  if (*head32 == 0U) {
    *head32 = node_h;
    return;
  }
  uint32_t* cur = cl_ptr32_decode<uint32_t>(*head32);
  while (*cur != 0U) {
    cur = cl_ptr32_decode<uint32_t>(*cur);
  }
  *cur = node_h;
}

// 0x00545980 FUN_00545980 (CL_List_Remove)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_List_Remove(uint32_t* head32, void* node) {
  if (*head32 == 0U) {
    *head32 = 0U;
    return;
  }
  uint32_t* prev = cl_ptr32_decode<uint32_t>(*head32);
  uint32_t* target = reinterpret_cast<uint32_t*>(node);
  if (prev == target) {
    *head32 = *target;
    *target = 0U;
    return;
  }
  while (prev && *prev != 0U) {
    uint32_t* cur = cl_ptr32_decode<uint32_t>(*prev);
    if (cur == target) {
      *prev = *target;
      *target = 0U;
      return;
    }
    prev = cur;
  }
}

// 0x00543ce0 FUN_00543ce0 (CL_Mat4_Identity)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Mat4_Identity(float* out) {
  memset(out, 0, 16U * sizeof(float));
  out[0] = 1.0f;
  out[5] = 1.0f;
  out[10] = 1.0f;
  out[15] = 1.0f;
}

// 0x00543bc0 FUN_00543bc0 (CL_Mat4_Transpose / D3DXMatrixTranspose 0x0050d662)
// @verified: emu_ab
// @vita: yes
extern "C" float* CL_CDECL CL_Mat4_Transpose(float* out, const float* in) {
  float m[16];
  memcpy(m, in, sizeof(m));
  float tmp[16];
  for (int r = 0; r < 4; ++r) {
    for (int c = 0; c < 4; ++c) {
      tmp[r * 4 + c] = m[c * 4 + r];
    }
  }
  memcpy(out, tmp, sizeof(tmp));
  return out;
}

// 0x00543dd0 FUN_00543dd0 (CL_Vec3_Add)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Vec3_Add(float* out, const float* a, const float* b) {
  const float a0 = a[0], a1 = a[1], a2 = a[2];
  const float b0 = b[0], b1 = b[1], b2 = b[2];
  out[0] = a0 + b0;
  out[1] = a1 + b1;
  out[2] = a2 + b2;
}

// 0x00543ef0 FUN_00543ef0 (CL_Vec3_Cross)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Vec3_Cross(float* out, const float* a, const float* b) {
  const float x = b[2] * a[1] - a[2] * b[1];
  const float y = a[2] * b[0] - b[2] * a[0];
  const float z = a[0] * b[1] - b[0] * a[1];
  out[0] = x;
  out[1] = y;
  out[2] = z;
}

// 0x00543f50 FUN_00543f50 (CL_Vec3_Dot)
// @verified: emu_ab
// @vita: yes
extern "C" float CL_CDECL CL_Vec3_Dot(const float* a, const float* b) {
  return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

// 0x00543f70 FUN_00543f70 (CL_Vec3_Normalize / D3DXVec3Normalize 0x0050cb10)
// @verified: emu_ab
// @vita: yes
extern "C" float* CL_CDECL CL_Vec3_Normalize(float* out, const float* in) {
  const float x = in[0], y = in[1], z = in[2];
  const float len = sqrtf(x * x + y * y + z * z);
  if (len > 1e-12f) {
    const float inv = 1.0f / len;
    out[0] = x * inv;
    out[1] = y * inv;
    out[2] = z * inv;
  } else {
    out[0] = 0.0f;
    out[1] = 0.0f;
    out[2] = 0.0f;
  }
  return out;
}

// 0x00543fb0 FUN_00543fb0 (CL_Vec3_Scale)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Vec3_Scale(float* out, const float* in, float scale) {
  const float x = in[0], y = in[1], z = in[2];
  out[0] = scale * x;
  out[1] = scale * y;
  out[2] = scale * z;
}

// 0x005484a0 FUN_005484a0 (CL_Mat4_LookAtDir)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Mat4_LookAtDir(float* out, const float* dir, const float* up) {
  float right[3] = {};
  float orth_up[3] = {};
  CL_Vec3_Cross(orth_up, dir, up);
  CL_Vec3_Normalize(orth_up, orth_up);
  CL_Vec3_Cross(right, orth_up, dir);
  CL_Vec3_Normalize(right, right);
  CL_Mat4_Identity(out);
  out[0]  = right[0];
  out[4]  = right[1];
  out[8]  = right[2];
  out[1]  = orth_up[0];
  out[5]  = orth_up[1];
  out[9]  = orth_up[2];
  out[2]  = dir[0];
  out[6]  = dir[1];
  out[10] = dir[2];
}

// 0x00542e70 FUN_00542e70 (CL_Scene_SetViewport)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Scene_SetViewport(uint32_t mode, float aspect) {
  CL_GLOBAL_VAR(uint32_t, g_ViewWidth32, 0x01b4ee5c) = mode;
  if (0.0f < aspect) {
    CL_GLOBAL_VAR(float, g_SceneViewAspect, 0x01b4ee60) = aspect;
  }
  CL_GLOBAL_VAR(float, g_ViewHalfW, 0x01b4e4d4) = 320.0f;
  CL_GLOBAL_VAR(float, g_ViewHalfH, 0x01b4e4d8) = 240.0f;
  CL_GLOBAL_VAR(uint32_t, g_ViewMode32, 0x01b4e4dc) = mode;
}

// 0x005436f0 FUN_005436f0 (CL_SceneNode_Link)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_SceneNode_Link(void* node_ptr) {
  uint8_t* node = reinterpret_cast<uint8_t*>(node_ptr);
  const uint32_t parent_h = rd_u32(node, 4);
  if (parent_h == 0U) {
    CL_List32_Append(&CL_GLOBAL_VAR(uint32_t, g_SceneNodeRoot, 0x01b4ee18), node);
  } else {
    uint8_t* parent = cl_ptr32_decode<uint8_t>(parent_h);
    if (parent) {
      CL_List32_Append(reinterpret_cast<uint32_t*>(parent + 8), node);
    }
  }
}

// 0x00543770 FUN_00543770 (CL_SceneNode_Unlink)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_SceneNode_Unlink(void* node_ptr) {
  uint8_t* node = reinterpret_cast<uint8_t*>(node_ptr);
  const uint32_t parent_h = rd_u32(node, 4);
  if (parent_h == 0U) {
    CL_List_Remove(&CL_GLOBAL_VAR(uint32_t, g_SceneNodeRoot, 0x01b4ee18), node);
  } else {
    uint8_t* parent = cl_ptr32_decode<uint8_t>(parent_h);
    if (parent) {
      CL_List_Remove(reinterpret_cast<uint32_t*>(parent + 8), node);
    }
  }
}

// 0x00544660 FUN_00544660 (CL_SceneCam_SetActive)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_SceneCam_SetActive(void* cam_ptr) {
  uint32_t cur_h = CL_GLOBAL_VAR(uint32_t, g_SceneCamRoot, 0x01b4e57c);
  const uint32_t target_h = cl_ptr32_encode(cam_ptr);
  while (cur_h != 0U) {
    uint32_t* cam = cl_ptr32_decode<uint32_t>(cur_h);
    cam[4] = (cur_h == target_h) ? 1U : 0U;
    cur_h = cam[0];
  }
}

// 0x00544690 FUN_00544690 (CL_SceneNode_Init)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_SceneNode_Init(void* node_ptr, void* parent_ptr) {
  uint8_t* node = reinterpret_cast<uint8_t*>(node_ptr);
  CL_Mat4_Identity(reinterpret_cast<float*>(node + 0x18));
  const uint32_t p_h = cl_ptr32_encode(parent_ptr);
  const uint32_t one = 1U;
  memcpy(node + 4, &p_h, 4);
  memcpy(node + 0xdc, &one, 4);
}

// 0x005449b0 FUN_005449b0 (CL_SceneNode_Attach)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_SceneNode_Attach(void* node_ptr, void* parent_ptr) {
  uint8_t* node = reinterpret_cast<uint8_t*>(node_ptr);
  CL_SceneNode_Unlink(node);
  const uint32_t p_h = cl_ptr32_encode(parent_ptr);
  memcpy(node + 4, &p_h, 4);
  CL_SceneNode_Link(node);
  const uint32_t one = 1U;
  memcpy(node + 0xdc, &one, 4);
}

// 0x00544790 FUN_00544790 (CL_SceneModel_AddRefLink)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_SceneModel_AddRefLink(void* model_ptr, void* target_ptr, uint32_t kind) {
  uint32_t* link = reinterpret_cast<uint32_t*>(malloc(0xcU));
  if (!link) return 0U; // 0x54479a: test %eax,%eax; jne 0x54479f
  link[0] = 0U;
  link[1] = cl_ptr32_encode(target_ptr);
  link[2] = kind;

  uint8_t* model = reinterpret_cast<uint8_t*>(model_ptr);
  CL_List32_Append(reinterpret_cast<uint32_t*>(model + 0xc), link);

  uint32_t* target = reinterpret_cast<uint32_t*>(target_ptr);
  const uint32_t model_h = cl_ptr32_encode(model_ptr);
  switch (kind) {
    case 1U: {
      target[1] = model_h;
      const int32_t n0 = static_cast<int32_t>(target[0x41]);
      uint32_t* a0 = cl_ptr32_decode<uint32_t>(target[0x40]);
      for (int32_t i = 0; i < n0 && a0; ++i) {
        uint8_t* child = cl_ptr32_decode<uint8_t>(a0[i]);
        if (child && rd_u32(child, 4) == 0U) {
          CL_SceneNode_Attach(child, cl_ptr32_decode(target[1]));
        }
      }
      const int32_t n1 = static_cast<int32_t>(target[0x43]);
      uint32_t* a1 = cl_ptr32_decode<uint32_t>(target[0x42]);
      for (int32_t i = 0; i < n1 && a1; ++i) {
        uint32_t* sub = cl_ptr32_decode<uint32_t>(a1[i]);
        if (sub && sub[0] == 0U) {
          CL_SceneModel_AddRefLink(cl_ptr32_decode(target[1]), sub, 2U);
        }
      }
      return 1U;
    }
    case 2U:
      target[0] = model_h;
      return 1U;
    case 3U:
    case 4U:
      target[1] = model_h;
      return 1U;
    case 9U:
      target[2] = model_h;
      return 1U;
    default:
      return 1U;
  }
}

// 0x00547170 FUN_00547170 (CL_SceneAnimObj_Init)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_SceneAnimObj_Init(void* anim_ptr, void* model_ptr) {
  uint8_t* anim = reinterpret_cast<uint8_t*>(anim_ptr);
  const uint32_t m_h = cl_ptr32_encode(model_ptr);
  memcpy(anim + 4, &m_h, 4);
  uint32_t* slots = reinterpret_cast<uint32_t*>(anim + 0xcc);
  for (int i = 0; i < 3; ++i) {
    slots[-8] = 0xffffffffU;
    slots[0] = 0xffffffffU;
    ++slots;
  }
  return 1U;
}

// 0x005485e0 FUN_005485e0 (CL_Material_FormatTexAnimName)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Material_FormatTexAnimName(void* mat_ptr, int32_t frame_offset) {
  uint8_t* mat = reinterpret_cast<uint8_t*>(mat_ptr);
  uint32_t type = 0;
  memcpy(&type, mat, 4);
  uint16_t div = 0;
  memcpy(&div, mat + 0x88, 2);
  if (type == 2U && div != 0U) {
    uint16_t base = 0;
    memcpy(&base, mat + 0x86, 2);
    const int32_t idx = (static_cast<int32_t>(base) + frame_offset) % static_cast<int32_t>(div);
    const char* prefix = reinterpret_cast<const char*>(mat + 0x8e);
    const char* suffix = reinterpret_cast<const char*>(mat + 0x10e);
    char* dst = reinterpret_cast<char*>(mat + 4);
    char formatted[128]{};
    switch (mat[0x84]) {
      case 1: snprintf(formatted, sizeof(formatted), "%s%01d%s", prefix, idx, suffix); break;
      case 2: snprintf(formatted, sizeof(formatted), "%s%02d%s", prefix, idx, suffix); break;
      case 3: snprintf(formatted, sizeof(formatted), "%s%03d%s", prefix, idx, suffix); break;
      case 4: snprintf(formatted, sizeof(formatted), "%s%04d%s", prefix, idx, suffix); break;
      default: dst[0] = '\0'; return;
    }
    memcpy(dst, formatted, sizeof(formatted));
  }
}

// 0x00554300 FUN_00554300 (CL_SceneLight_Init)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_SceneLight_Init(void* light_ptr, uint32_t light_arg) {
  uint8_t* l = reinterpret_cast<uint8_t*>(light_ptr);
  const uint32_t zero = 0U;
  const float c0 = -99999.0f;
  const float one_f = 1.0f;
  memcpy(l + 0x108, &zero, 4);
  memcpy(l + 0x110, &zero, 4);
  memcpy(l + 0x10c, &c0, 4);
  memcpy(l + 0x100, &light_arg, 4);
  memcpy(l + 0x16c, &one_f, 4);
  return 1U;
}

// 0x005543f0 FUN_005543f0 (CL_Material_Init)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Material_Init(void* mat_ptr, void* owner_ptr) {
  uint8_t* m = reinterpret_cast<uint8_t*>(mat_ptr);
  const float one_f = 1.0f;
  for (int i = 0; i < 0x14; ++i) {
    memcpy(m + 0xbc + i * 4, &one_f, 4);
  }
  auto wr_u = [m](uint32_t off, uint32_t v) { memcpy(m + off, &v, 4); };
  auto wr_f = [m](uint32_t off, float v)    { memcpy(m + off, &v, 4); };
  wr_u(0x20c, cl_ptr32_encode(owner_ptr));
  wr_u(0x204, 0U); wr_u(0x1fc, 0U); wr_u(0x200, 0U);
  wr_u(0x130, 1U); wr_u(0x07c, 1U);
  wr_u(0x1d4, 0U); wr_u(0x1d8, 0U); wr_u(0x1dc, 0U); wr_u(0x134, 0U);
  wr_f(0x148, 1.0f); wr_f(0x158, 1.0f);
  wr_u(0x1e0, 0U); wr_u(0x1e8, 0U);
  wr_f(0x0b0, 1.0f); wr_f(0x0b4, 1.0f);
  wr_f(0x1ec, 128.0f); wr_f(0x1f0, 128.0f); wr_f(0x1f4, 128.0f);
  wr_f(0x1bc, 128.0f); wr_f(0x1c0, 128.0f); wr_f(0x1c4, 128.0f);
  wr_f(0x1f8, 32.0f);  wr_f(0x080, 10.0f);  wr_f(0x1e4, -1.0f);
  wr_f(0x088, 0.5f);   wr_f(0x084, 0.98f);  wr_f(0x08c, 0.25f);
  wr_f(0x090, 100.0f); wr_f(0x094, 400.0f); wr_f(0x098, -0.1f); wr_f(0x09c, 0.1f);
  wr_f(0x0a0, 150.0f); wr_f(0x0a4, 200.0f); wr_f(0x0a8, 0.3f);  wr_f(0x0ac, 0.7f);
  wr_f(0x1c8, -0.5f);  wr_f(0x1cc, 0.5f);   wr_f(0x1d0, 0.5f);
  return 1U;
}

extern "C" void CL_CDECL CL_List_Prepend(void* list_head_pair, void* node_ptr);

// 0x00554580 FUN_00554580 (CL_Material_Alloc)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Material_Alloc(void** out_mat, void* owner_ptr) {
  void* mat = CL_Scene_Malloc(0x214U);
  if (!mat) return 0U; // 0x554590: test %esi,%esi; jne 0x554596
  memset(mat, 0, 0x214U);
  if (CL_Material_Init(mat, owner_ptr) == 0U) {
    return 0U;
  }
#if defined(CL_WIN32_HOOK)
  CL_List_Prepend(reinterpret_cast<void*>(0x01c73100), mat);
#else
  CL_List_Prepend(&cl_globals::g_SceneMatRoot, mat);
#endif
  *out_mat = mat;
  return 1U;
}

// 0x00545d20 FUN_00545d20 (CL_MeshGroup_AllocPrims)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_MeshGroup_AllocPrims(void* dst_group, const void* src_group) {
  uint32_t* dst = reinterpret_cast<uint32_t*>(dst_group);
  const uint32_t* src = reinterpret_cast<const uint32_t*>(src_group);
  const int32_t count = static_cast<int32_t>(src[1]);
  dst[1] = static_cast<uint32_t>(count);
  if (count != 0) {
    uint8_t* prims = reinterpret_cast<uint8_t*>(CL_Scene_Malloc(static_cast<uint32_t>(count) * 0x44U));
    if (!prims) return 0U; // 0x545d4a: test %edi,%edi; jne 0x545d54
    memset(prims, 0, static_cast<size_t>(count) * 0x44U);
    dst[0] = cl_ptr32_encode(prims);
    uint8_t* src_entries = reloc_read(g_active_cpc_base, reinterpret_cast<const uint8_t*>(&src[0]));
    for (int32_t i = 0; i < count; ++i) {
      const uint32_t src_e_h = src_entries ? cl_ptr32_encode(src_entries + static_cast<size_t>(i) * 0x24U) : 0U;
      memcpy(prims + static_cast<size_t>(i) * 0x44U + 0x3cU, &src_e_h, 4);
    }
  }
  return 1U;
}

// 0x00545db0 FUN_00545db0 (CL_MeshGroup_BuildFromTemplate)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_MeshGroup_BuildFromTemplate(void* dst_obj, const void* tmpl_obj) {
  if (CL_MeshGroup_AllocPrims(dst_obj, tmpl_obj) == 0U) return 0U;

  uint32_t* dst = reinterpret_cast<uint32_t*>(dst_obj);
  const uint32_t* tmpl = reinterpret_cast<const uint32_t*>(tmpl_obj);

  const int32_t cnt_c = static_cast<int32_t>(tmpl[3]);
  dst[3] = static_cast<uint32_t>(cnt_c);
  if (cnt_c != 0) {
    uint8_t* arr = reinterpret_cast<uint8_t*>(malloc(static_cast<size_t>(cnt_c) * 8U));
    if (!arr) return 0U; // 0x545de5: test %edi,%edi; jne 0x545df0
    memset(arr, 0, static_cast<size_t>(cnt_c) * 8U);
    dst[2] = cl_ptr32_encode(arr);
    uint8_t* t_arr = reloc_read(g_active_cpc_base, reinterpret_cast<const uint8_t*>(&tmpl[2]));
    for (int32_t i = 0; i < cnt_c; ++i) {
      if (CL_MeshGroup_AllocPrims(arr + static_cast<size_t>(i) * 8U,
                                  t_arr + static_cast<size_t>(i) * 8U) == 0U) {
        return 0U;
      }
    }
  }

  const int32_t cnt_14 = static_cast<int32_t>(tmpl[5]);
  dst[5] = static_cast<uint32_t>(cnt_14);
  if (cnt_14 != 0) {
    uint8_t* arr = reinterpret_cast<uint8_t*>(malloc(static_cast<size_t>(cnt_14) * 8U));
    if (!arr) return 0U; // 0x545e4e: test %edi,%edi; jne 0x545e5b
    memset(arr, 0, static_cast<size_t>(cnt_14) * 8U);
    dst[4] = cl_ptr32_encode(arr);
    uint8_t* t_arr = reloc_read(g_active_cpc_base, reinterpret_cast<const uint8_t*>(&tmpl[4]));
    for (int32_t i = 0; i < cnt_14; ++i) {
      if (CL_MeshGroup_AllocPrims(arr + static_cast<size_t>(i) * 8U,
                                  t_arr + static_cast<size_t>(i) * 8U) == 0U) {
        return 0U;
      }
    }
  }
  return 1U;
}

extern "C" void* CL_CDECL CL_TexCache_Load(const char* path, const char* aux_path, uint32_t flags);
extern "C" void  CL_CDECL CL_List_Prepend(void* list_head_pair, void* node_ptr);
extern "C" void  CL_CDECL CL_Mat4_FromEulerYXZ(float* out, const float* euler_xyz);
extern "C" void  CL_CDECL CL_Vec3_Copy(uint32_t* dst, const uint32_t* src);

// 0x005492f0 FUN_005492f0 (CL_Shader_UsingFixedFunc)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Shader_UsingFixedFunc(void) {
  return (CL_GLOBAL_VAR(uint32_t, g_SceneStageModeFlag, 0x01b888fc) == 0U) ? 1U : 0U;
}

// 0x00549300 FUN_00549300 (CL_Shader_MaxFixedMatrices)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_Shader_MaxFixedMatrices(void) {
  const int32_t n = static_cast<int32_t>(CL_GLOBAL_VAR(uint32_t, g_SceneStageAltFlag, 0x01b888f8));
  return (n - 0x18) / 3;
}

// 0x00551bb0 FUN_00551bb0 (CL_Fvf_GetTexCoordFormat)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Fvf_GetTexCoordFormat(uint32_t fvf, uint32_t slot) {
  return (fvf >> ((slot * 2U + 0x10U) & 0x1fU)) & 3U;
}

// 0x00551950 FUN_00551950 (CL_Fvf_GetVertexSize)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_Fvf_GetVertexSize(uint32_t fvf) {
  int32_t sz = 0;
  const uint32_t pos = fvf & 0xeU;
  if (pos == 2U) sz = 0x0c;
  else if (pos == 6U) sz = 0x10;
  else if (pos == 8U) sz = 0x14;
  else if (pos == 0x0aU) sz = 0x18;
  else if (pos == 0x0cU) sz = 0x1c;
  else if (pos == 0x0eU) sz = 0x2c;
  if ((fvf & 0x10U) != 0U) sz += 0x0c;
  if ((fvf & 0x20U) != 0U) sz += 4;
  if ((fvf & 0x40U) != 0U) sz += 4;
  if ((fvf & 0x80U) != 0U) sz += 4;
  const uint32_t uv_cnt = (fvf >> 8U) & 0xfU;
  for (uint32_t i = 0; i < uv_cnt; ++i) {
    sz += (CL_Fvf_GetTexCoordFormat(fvf, i) == 1U) ? 0x0c : 8;
  }
  if ((fvf & 0x2000U) != 0U) {
    sz += 0x24;
  }
  return sz;
}

// 0x00551a00 FUN_00551a00 (CL_Fvf_GetFieldPtr)
// @verified: emu_ab
// @vita: yes
extern "C" void* CL_CDECL CL_Fvf_GetFieldPtr(const void* vert, uint32_t fvf, uint32_t query_flag) {
  const uint8_t* p = reinterpret_cast<const uint8_t*>(vert);
  if ((query_flag & 0xeU) != 0U) {
    return const_cast<uint8_t*>(p);
  }
  const uint32_t pos = fvf & 0xeU;
  if (pos == 2U) p += 0x0c;
  else if (pos == 6U) p += 0x10;
  else if (pos == 8U) p += 0x14;
  else if (pos == 0x0aU) p += 0x18;
  else if (pos == 0x0cU) p += 0x1c;
  else if (pos == 0x0eU) p += 0x2c;

  if ((fvf & 0x10U) != 0U) {
    if ((query_flag & 0x10U) != 0U) return const_cast<uint8_t*>(p);
    p += 0x0c;
  }
  if ((fvf & 0x20U) != 0U) {
    if ((query_flag & 0x20U) != 0U) return const_cast<uint8_t*>(p);
    p += 4;
  }
  if ((fvf & 0x40U) != 0U) {
    if ((query_flag & 0x40U) != 0U) return const_cast<uint8_t*>(p);
    p += 4;
  }
  if ((fvf & 0x80U) != 0U) {
    if ((query_flag & 0x80U) != 0U) return const_cast<uint8_t*>(p);
    p += 4;
  }
  if ((fvf & 0xf00U) != 0U) {
    if ((query_flag & 0xf00U) != 0U) {
      if ((fvf & 0xf00U) < (query_flag & 0xf00U)) {
        return nullptr;
      }
      const uint32_t slot = (query_flag >> 8U) & 0xfU;
      for (uint32_t i = 0; i + 1U < slot; ++i) {
        p += (CL_Fvf_GetTexCoordFormat(fvf, i) == 1U) ? 0x0c : 8;
      }
      return const_cast<uint8_t*>(p);
    }
    const uint32_t uv_cnt = (fvf >> 8U) & 0xfU;
    for (uint32_t i = 0; i < uv_cnt; ++i) {
      p += (CL_Fvf_GetTexCoordFormat(fvf, i) == 1U) ? 0x0c : 8;
    }
  }
  if ((fvf & 0x2000U) == 0U || (query_flag & 0x2000U) == 0U) {
    return nullptr;
  }
  return const_cast<uint8_t*>(p);
}

// 0x00551b70 FUN_00551b70 (CL_Fvf_GetNormalPtr)
// @verified: emu_ab
// @vita: yes
extern "C" void* CL_CDECL CL_Fvf_GetNormalPtr(const void* vert, uint32_t fvf) {
  return CL_Fvf_GetFieldPtr(vert, fvf, 0x10U);
}

// 0x00551b90 FUN_00551b90 (CL_Fvf_GetTexCoordPtr)
// @verified: emu_ab
// @vita: yes
extern "C" void* CL_CDECL CL_Fvf_GetTexCoordPtr(const void* vert, uint32_t fvf, int32_t slot) {
  return CL_Fvf_GetFieldPtr(vert, fvf, static_cast<uint32_t>((slot + 1) * 0x100));
}

// 0x005517d0 FUN_005517d0 (CL_Vert_PackPosAndWeights)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Vert_PackPosAndWeights(
    void* dst_vert, uint32_t dst_fvf, const void* src_vert, uint32_t src_fvf) {
  if ((dst_fvf & 0x1000U) == 0U || (dst_fvf & 0x0eU) != 0x0eU) {
    const int32_t sz = CL_Fvf_GetVertexSize(dst_fvf & 0xeU);
    if (sz > 0) memcpy(dst_vert, src_vert, static_cast<size_t>(sz));
    return;
  }
  float* dst = reinterpret_cast<float*>(dst_vert);
  const float* src = reinterpret_cast<const float*>(src_vert);
  dst[0] = src[0];
  dst[1] = src[1];
  dst[2] = src[2];
  dst[3] = 0.0f;
  dst[4] = 0.0f;
  dst[5] = 0.0f;
  dst[6] = 0.0f;
  const uint8_t* idx_bytes = reinterpret_cast<const uint8_t*>(src + 3);
  const uint32_t pos_type = src_fvf & 0xeU;
  if (pos_type == 6U) {
    dst[3] = 1.0f;
  } else if (pos_type == 8U) {
    dst[3] = src[3];
    dst[4] = 1.0f - dst[3];
    idx_bytes = reinterpret_cast<const uint8_t*>(src + 4);
  } else if (pos_type == 0x0aU) {
    dst[3] = src[3];
    dst[4] = src[4];
    dst[5] = 1.0f - dst[3] - dst[4];
    idx_bytes = reinterpret_cast<const uint8_t*>(src + 5);
  } else if (pos_type == 0x0cU) {
    dst[3] = src[3];
    dst[4] = src[4];
    dst[5] = src[5];
    dst[6] = 1.0f - dst[3] - dst[4] - dst[5];
    idx_bytes = reinterpret_cast<const uint8_t*>(src + 6);
  } else {
    dst[3] = static_cast<float>(idx_bytes[0] * 3U);
    dst[4] = static_cast<float>(idx_bytes[1] * 3U);
    dst[5] = static_cast<float>(idx_bytes[2] * 3U);
    dst[6] = static_cast<float>(idx_bytes[3] * 3U);
    return;
  }
  dst[7]  = static_cast<float>(idx_bytes[0] * 3U);
  dst[8]  = static_cast<float>(idx_bytes[1] * 3U);
  dst[9]  = static_cast<float>(idx_bytes[2] * 3U);
  dst[10] = static_cast<float>(idx_bytes[3] * 3U);
}

// 0x00550100 FUN_00550100 (CL_SkinScratch_Alloc)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_SkinScratch_Alloc(
    int32_t max_tris, uint32_t fvf, int32_t stride,
    void* mesh_src, void* bone_weights, uint32_t extra_flag) {
  CL_GLOBAL_VAR(uint32_t, g_SkinCurFvf, 0x01c1b0d0) = fvf;
  CL_GLOBAL_VAR(uint32_t, g_SkinVtxStride, 0x01c1b0ec) = static_cast<uint32_t>(stride);
  CL_GLOBAL_VAR(int32_t,  g_SkinGroupCount, 0x01c1b0cc) = 0;
  CL_GLOBAL_VAR(uint32_t, g_SkinGroupKeysPtr, 0x01c1b0f4) =
      cl_ptr32_encode(malloc(static_cast<size_t>(max_tris) * static_cast<size_t>(stride) * 3U));
  CL_GLOBAL_VAR(int32_t,  g_SkinIdxMapCount, 0x01c1b0e4) = 0;
  CL_GLOBAL_VAR(uint32_t, g_SkinIdxMapPtr, 0x01c1b0f8) =
      cl_ptr32_encode(malloc(static_cast<size_t>(max_tris) * 6U));
  CL_GLOBAL_VAR(uint32_t, g_SkinGroupMatIdxPtr, 0x01c1b0d4) =
      cl_ptr32_encode(malloc(static_cast<size_t>(max_tris) * 6U));
  CL_GLOBAL_VAR(uint32_t, g_SkinBoneWeightTbl, 0x01c1b0e0) = cl_ptr32_encode(bone_weights);
  CL_GLOBAL_VAR(uint32_t, g_SkinMeshSrc, 0x01c1b0d8) = cl_ptr32_encode(mesh_src);
  CL_GLOBAL_VAR(uint32_t, g_SkinUvSetCount, 0x01c1b0e8) = extra_flag;
  return 1U;
}

// 0x00550190 FUN_00550190 (CL_SkinScratch_Free)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_SkinScratch_Free(void) {
  free(cl_ptr32_decode(CL_GLOBAL_VAR(uint32_t, g_SkinGroupKeysPtr, 0x01c1b0f4)));
  free(cl_ptr32_decode(CL_GLOBAL_VAR(uint32_t, g_SkinIdxMapPtr, 0x01c1b0f8)));
  free(cl_ptr32_decode(CL_GLOBAL_VAR(uint32_t, g_SkinGroupMatIdxPtr, 0x01c1b0d4)));
  CL_GLOBAL_VAR(uint32_t, g_SkinGroupKeysPtr, 0x01c1b0f4) = 0U;
  CL_GLOBAL_VAR(uint32_t, g_SkinIdxMapPtr, 0x01c1b0f8) = 0U;
  CL_GLOBAL_VAR(uint32_t, g_SkinGroupMatIdxPtr, 0x01c1b0d4) = 0U;
}

// 0x005501c0 FUN_005501c0 (CL_SkinScratch_AddVertex)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_SkinScratch_AddVertex(const void* vert_bytes, int16_t src_vtx_id) {
  const uint32_t stride = CL_GLOBAL_VAR(uint32_t, g_SkinVtxStride, 0x01c1b0ec);
  const int32_t vcnt = CL_GLOBAL_VAR(int32_t, g_SkinGroupCount, 0x01c1b0cc);
  uint8_t* vbuf = cl_ptr32_decode<uint8_t>(CL_GLOBAL_VAR(uint32_t, g_SkinGroupKeysPtr, 0x01c1b0f4));
  int16_t* id_buf = cl_ptr32_decode<int16_t>(CL_GLOBAL_VAR(uint32_t, g_SkinGroupMatIdxPtr, 0x01c1b0d4));
  uint16_t* ibuf = cl_ptr32_decode<uint16_t>(CL_GLOBAL_VAR(uint32_t, g_SkinIdxMapPtr, 0x01c1b0f8));
  int32_t& icnt = CL_GLOBAL_VAR(int32_t, g_SkinIdxMapCount, 0x01c1b0e4);

  for (int32_t i = 0; i < vcnt; ++i) {
    if (memcmp(vbuf + static_cast<size_t>(i) * stride, vert_bytes, stride) == 0 &&
        id_buf[i] == src_vtx_id) {
      ibuf[icnt++] = static_cast<uint16_t>(i);
      return;
    }
  }
  memcpy(vbuf + static_cast<size_t>(vcnt) * stride, vert_bytes, stride);
  id_buf[vcnt] = src_vtx_id;
  ibuf[icnt++] = static_cast<uint16_t>(vcnt);
  CL_GLOBAL_VAR(int32_t, g_SkinGroupCount, 0x01c1b0cc) = vcnt + 1;
}

// 0x00552ce0 FUN_00552ce0 (CL_Vec3_NotEqualEps)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Vec3_NotEqualEps(const float* a, const float* b) {
  if (fabsf(a[0] - b[0]) > 0.0005f) return 1U;
  if (fabsf(a[1] - b[1]) > 0.0005f) return 1U;
  if (fabsf(a[2] - b[2]) > 0.0005f) return 1U;
  return 0U;
}

// 0x00552c80 FUN_00552c80 (CL_Vec3_PoolFindOrAdd)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_Vec3_PoolFindOrAdd(float* pool, int32_t* count, const float* vec) {
  int32_t i = 0;
  for (; i < *count; ++i) {
    if (CL_Vec3_NotEqualEps(pool + i * 3, vec) == 0U) break;
  }
  if (i == *count) {
    CL_Vec3_Copy(reinterpret_cast<uint32_t*>(pool + (*count) * 3), reinterpret_cast<const uint32_t*>(vec));
    *count += 1;
  }
  return i;
}

// 0x00550840 FUN_00550840 (CL_Skin_BuildWeightMask)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Skin_BuildWeightMask(
    uint32_t* out_mask, int32_t* out_slot_map, const int32_t* bone_ids, int32_t bone_cnt) {
  uint32_t present[4] = {0, 0, 0, 0};
  for (int32_t i = 0; i < bone_cnt && i < 4; ++i) {
    out_slot_map[i] = i;
    present[i] = static_cast<uint32_t>(bone_ids[i] + 1);
  }
  for (int32_t i = bone_cnt; i < 4; ++i) {
    out_slot_map[i] = -1;
    present[i] = 0U;
  }
  *out_mask = ((present[3] << 8U | present[2]) << 8U | present[1]) << 8U | present[0];
}

// 0x005508e0 FUN_005508e0 (CL_MatGroup_GetTexCoordCount)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_MatGroup_GetTexCoordCount(
    uint32_t mat_id, const void* tris_ptr, int32_t tri_cnt) {
  const uint8_t* p = reinterpret_cast<const uint8_t*>(tris_ptr);
  for (int32_t i = 0; i < tri_cnt; ++i) {
    uint16_t tid = 0, uv_cnt = 0, flags = 0;
    memcpy(&uv_cnt, p + 0x3c, 2);
    memcpy(&flags,  p + 0x3e, 2);
    memcpy(&tid,    p + 0x50, 2);
    if (tid == mat_id) {
      uint32_t cnt = uv_cnt;
      if ((flags & 0x1000U) != 0U) cnt -= 1U;
      if ((flags & 0x2000U) != 0U) cnt -= 3U;
      return cnt;
    }
    p += 0x58;
  }
  return 0U;
}

// 0x00550930 FUN_00550930 (CL_MatGroup_HasDiffuseFlag)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_MatGroup_HasDiffuseFlag(
    uint32_t mat_id, const void* tris_ptr, int32_t tri_cnt) {
  const uint8_t* p = reinterpret_cast<const uint8_t*>(tris_ptr);
  for (int32_t i = 0; i < tri_cnt; ++i) {
    uint16_t tid = 0, flags = 0;
    memcpy(&flags, p + 0x3e, 2);
    memcpy(&tid,   p + 0x50, 2);
    if (tid == mat_id) {
      return (flags & 0x1000U) >> 12U;
    }
    p += 0x58;
  }
  return 0U;
}

// 0x005512b0 FUN_005512b0 (CL_Mesh_GetMaxBoneIndexCount)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_Mesh_GetMaxBoneIndexCount(
    const void* verts, int32_t vert_cnt, int32_t vert_stride, uint32_t fvf) {
  if ((fvf & 0x1000U) == 0U || verts == nullptr || vert_cnt <= 0 || vert_stride <= 0) return 0;
  const uint32_t pt = fvf & 0xeU;
  int32_t w = 0;
  if (pt == 6U) w = 1;
  else if (pt == 8U) w = 2;
  else if (pt == 0x0aU) w = 3;
  else if (pt == 0x0cU) w = 4;
  else return 0;
  uint32_t max_b = 0U;
  const uint8_t* p = reinterpret_cast<const uint8_t*>(verts) + 8 + w * 4;
  for (int32_t i = 0; i < vert_cnt; ++i) {
    uint32_t packed = 0U;
    memcpy(&packed, p, 4U);
    for (int32_t k = 0; k < w; ++k) {
      const uint32_t b = (packed >> (k * 8)) & 0xffU;
      if (max_b < b) max_b = b;
    }
    p += vert_stride;
  }
  return static_cast<int32_t>(max_b + 1U);
}

// 0x005502c0 FUN_005502c0 (CL_Skin_EmitTriangle)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Skin_EmitTriangle(
    const uint16_t* tri_ptr, uint32_t bone_mask, const int32_t* bone_slot_map) {
  const uint32_t cur_fvf = CL_GLOBAL_VAR(uint32_t, g_SkinCurFvf, 0x01c1b0d0);
  const uint32_t uv_cnt = (cur_fvf >> 8U) & 0xfU;
  const uint32_t is_skin = cur_fvf & 0x1000U;
  if (is_skin != 0U && (cur_fvf & 0xeU) == 6U && bone_mask != 0U && bone_slot_map) {
    for (int i = 0; i < 4 && bone_slot_map[i] != 0; ++i) {
      bone_mask >>= 8U;
    }
  }
  uint8_t* mesh_src = cl_ptr32_decode<uint8_t>(CL_GLOBAL_VAR(uint32_t, g_SkinMeshSrc, 0x01c1b0d8));
  const uint8_t* bone_w = cl_ptr32_decode<const uint8_t>(CL_GLOBAL_VAR(uint32_t, g_SkinBoneWeightTbl, 0x01c1b0e0));
  const uint8_t* vpos_base = reloc_read(g_active_cpc_base, mesh_src + 0x128);
  const uint8_t* vnrm_base = reloc_read(g_active_cpc_base, mesh_src + 0x130);
  const uint8_t* vuv_base  = reloc_read(g_active_cpc_base, mesh_src + 0x138);

  uint8_t vert_scratch[520]{};
  for (int corner = 0; corner < 3; ++corner) {
    const uint16_t vidx = tri_ptr[corner];
    memcpy(vert_scratch, vpos_base + static_cast<size_t>(vidx) * 12U, 12U);
    uint32_t* dst = reinterpret_cast<uint32_t*>(vert_scratch + 12);

    if (is_skin == 0U) {
      if ((cur_fvf & 0xeU) == 6U && bone_w) {
        memcpy(dst, bone_w + static_cast<size_t>(vidx) * 16U, 4U);
        dst += 1;
      } else if ((cur_fvf & 0xeU) == 0x0aU && bone_w) {
        memcpy(dst, bone_w + static_cast<size_t>(vidx) * 16U, 12U);
        dst += 3;
      }
    } else {
      const uint32_t pt = cur_fvf & 0xeU;
      if (pt == 6U) {
        *dst++ = bone_mask;
      } else if (pt == 8U) {
        if (bone_mask == 0U) *dst++ = 0x3f800000U;
        else if (bone_slot_map[0] < 0) *dst++ = 0U;
        else memcpy(dst++, bone_w + (static_cast<size_t>(vidx) * 4U + static_cast<size_t>(bone_slot_map[0])) * 4U, 4U);
        *dst++ = bone_mask;
      } else if (pt == 0x0aU) {
        if (bone_mask == 0U) {
          *dst++ = 0x3f800000U;
          *dst++ = 0U;
          *dst++ = 0U;
        } else {
          for (int k = 0; k < 2; ++k) {
            if (bone_slot_map[k] < 0) *dst++ = 0U;
            else memcpy(dst++, bone_w + (static_cast<size_t>(vidx) * 4U + static_cast<size_t>(bone_slot_map[k])) * 4U, 4U);
          }
          *dst++ = bone_mask;
        }
      } else if (pt == 0x0cU) {
        if (bone_mask == 0U) {
          *dst++ = 0x3f800000U;
          *dst++ = 0U;
          *dst++ = 0U;
          *dst++ = 0U;
        } else {
          for (int k = 0; k < 3; ++k) {
            if (bone_slot_map[k] < 0) *dst++ = 0U;
            else memcpy(dst++, bone_w + (static_cast<size_t>(vidx) * 4U + static_cast<size_t>(bone_slot_map[k])) * 4U, 4U);
          }
          *dst++ = bone_mask;
        }
      }
    }

    if ((cur_fvf & 0x10U) != 0U) {
      const uint16_t nidx = tri_ptr[3 + corner];
      float nrm[3]{};
      memcpy(nrm, vnrm_base + static_cast<size_t>(nidx) * 12U, 12U);
      CL_Vec3_Normalize(nrm, nrm);
      memcpy(dst, nrm, 12U);
      dst += 3;
    }
    if ((cur_fvf & 0x20U) != 0U) {
      *dst++ = 1U;
    }
    if ((cur_fvf & 0x40U) != 0U) {
      uint32_t col = 0xff000000U;
      for (int c = 0; c < 3; ++c) {
        float fv = 0.0f;
        memcpy(&fv, reinterpret_cast<const uint8_t*>(tri_ptr) + 0x40 + c * 4 + corner * 12, 4U);
        int32_t iv = static_cast<int32_t>(fv);
        if (iv > 255) iv = 255;
        if (iv < 0) iv = 0;
        col = (col << 8U) | static_cast<uint32_t>(iv & 0xff);
      }
      *dst++ = col;
    }
    if ((cur_fvf & 0x80U) != 0U) {
      uint32_t spec = 0xff000000U;
      for (int c = 0; c < 3; ++c) {
        float fv = 0.0f;
        memcpy(&fv, reinterpret_cast<const uint8_t*>(tri_ptr) + 0x40 + c * 4 + corner * 12, 4U);
        int32_t iv = -static_cast<int32_t>(fv) - 255;
        if (iv > 255) iv = 255;
        if (iv < 0) iv = 0;
        spec = (spec << 8U) | static_cast<uint32_t>(iv & 0xff);
      }
      *dst++ = spec;
    }
    for (uint32_t u = 0; u < uv_cnt; ++u) {
      const uint16_t uv_idx = tri_ptr[6 + u * 3 + corner];
      memcpy(dst, vuv_base + static_cast<size_t>(uv_idx) * 12U, 12U);
      dst += 3;
    }
    if ((cur_fvf & 0x2000U) != 0U) {
      const uint16_t base_uv = tri_ptr[0x1e];
      const uint16_t i0 = tri_ptr[corner + static_cast<size_t>(base_uv - 1U) * 3U];
      const uint16_t i1 = tri_ptr[corner + static_cast<size_t>(base_uv) * 3U];
      const uint16_t i2 = tri_ptr[corner + static_cast<size_t>(base_uv + 1U) * 3U];
      memcpy(dst + 0, vuv_base + static_cast<size_t>(i0) * 12U, 12U);
      memcpy(dst + 3, vuv_base + static_cast<size_t>(i1) * 12U, 12U);
      memcpy(dst + 6, vuv_base + static_cast<size_t>(i2) * 12U, 12U);
    }
    CL_SkinScratch_AddVertex(vert_scratch, static_cast<int16_t>(vidx));
  }
}

// helper: shared skinned primitive output record serializer
static void write_skin_prim_result(uint8_t* dst_prim, uint32_t fvf, uint32_t type_code, int32_t stride, uint32_t mat_id) {
  const size_t vcnt = static_cast<size_t>(CL_GLOBAL_VAR(int32_t, g_SkinGroupCount, 0x01c1b0cc));
  const size_t icnt = static_cast<size_t>(CL_GLOBAL_VAR(int32_t, g_SkinIdxMapCount, 0x01c1b0e4));
  const uint8_t* vsrc = cl_ptr32_decode<const uint8_t>(CL_GLOBAL_VAR(uint32_t, g_SkinGroupKeysPtr, 0x01c1b0f4));
  const uint8_t* isrc = cl_ptr32_decode<const uint8_t>(CL_GLOBAL_VAR(uint32_t, g_SkinIdxMapPtr, 0x01c1b0f8));
  const uint8_t* idsrc = cl_ptr32_decode<const uint8_t>(CL_GLOBAL_VAR(uint32_t, g_SkinGroupMatIdxPtr, 0x01c1b0d4));
  void* vb_copy = malloc(vcnt * static_cast<size_t>(stride));
  if (vb_copy && vsrc) memcpy(vb_copy, vsrc, vcnt * static_cast<size_t>(stride));
  void* ib_copy = malloc(icnt * 2U);
  if (ib_copy && isrc) memcpy(ib_copy, isrc, icnt * 2U);
  void* id_copy = malloc(vcnt * 2U);
  if (id_copy && idsrc) memcpy(id_copy, idsrc, vcnt * 2U);
  const uint32_t hdr[9] = {
      cl_ptr32_encode(vb_copy), static_cast<uint32_t>(vcnt), cl_ptr32_encode(ib_copy),
      static_cast<uint32_t>(icnt), cl_ptr32_encode(id_copy), fvf, type_code,
      static_cast<uint32_t>(stride), mat_id,
  };
  memcpy(dst_prim, hdr, sizeof(hdr));
}

// 0x00550970 FUN_00550970 (CL_Mesh_BuildUnskinned)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Mesh_BuildUnskinned(
    void* out_group, void* mesh_src, const void* mats, int32_t mat_cnt,
    const void* tris_ptr, int32_t tri_cnt, const uint16_t* subset_list, int32_t subset_cnt,
    int32_t force_normal, void* bone_weights, void* out_extra, int32_t merge_subtypes) {
  CL_GLOBAL_VAR(int32_t, g_SkinMeshFlagA, 0x01c1b0fc) =
      (CL_GLOBAL_VAR(int32_t, g_SkinMeshFlagA, 0x01c1b0fc) == 0) ? 1 : 0;
  int32_t* bucket = reinterpret_cast<int32_t*>(calloc(15000U, sizeof(int32_t)));

  const uint8_t* tris = reinterpret_cast<const uint8_t*>(tris_ptr);
  int32_t group_cnt = 0;
  if (!subset_list) { // 0x5509a8: cmp %ebx,%edi; je 0x550a3e
    for (int32_t i = 0; i < tri_cnt; ++i) {
      uint16_t tid = 0, sub = 0;
      memcpy(&tid, tris + static_cast<size_t>(i) * 0x58U + 0x50U, 2);
      memcpy(&sub, tris + static_cast<size_t>(i) * 0x58U + 0x54U, 2);
      if (sub != 0xffffU && static_cast<size_t>(tid) * 3U < 15000U) {
        if (bucket[tid * 3] == 0) ++group_cnt;
        bucket[tid * 3] += 1;
      }
    }
  } else {
    for (int32_t i = 0; i < subset_cnt; ++i) {
      const uint16_t t_idx = subset_list[i];
      uint16_t tid = 0, sub = 0;
      memcpy(&tid, tris + static_cast<size_t>(t_idx) * 0x58U + 0x50U, 2);
      memcpy(&sub, tris + static_cast<size_t>(t_idx) * 0x58U + 0x54U, 2);
      if (sub != 0xffffU && static_cast<size_t>(tid * 3 + sub) < 15000U) {
        const size_t k = static_cast<size_t>(tid) * 3U + sub;
        if (bucket[k] == 0) ++group_cnt;
        bucket[k] += 1;
      }
    }
    if (merge_subtypes != 0) {
      group_cnt = 0;
      for (int32_t m = 0; m < mat_cnt; ++m) {
        int32_t* b = bucket + m * 3;
        if (b[2] > 0) {
          b[2] += b[0] + b[1];
          b[1] = 0; b[0] = 0;
          ++group_cnt;
        } else if (b[1] > 0) {
          b[1] += b[0];
          b[0] = 0;
          ++group_cnt;
        } else if (b[0] > 0) {
          ++group_cnt;
        }
      }
    }
  }

  uint32_t* grp = reinterpret_cast<uint32_t*>(out_group);
  grp[1] = static_cast<uint32_t>(group_cnt);
  if (group_cnt != 0) {
    uint8_t* prims = reinterpret_cast<uint8_t*>(calloc(static_cast<size_t>(group_cnt), 0x24U));
    grp[0] = cl_ptr32_encode(prims);
    int32_t out_idx = 0;
    const uint8_t* mat_bytes = reinterpret_cast<const uint8_t*>(mats);
    for (int32_t m = 0; m < mat_cnt; ++m) {
      for (int32_t sub = 0; sub < 3; ++sub) {
        const int32_t max_t = bucket[m * 3 + sub];
        if (max_t == 0) continue;
        const int32_t uv_cnt = static_cast<int32_t>(CL_MatGroup_GetTexCoordCount(static_cast<uint32_t>(m), tris_ptr, tri_cnt));
        uint32_t fvf = static_cast<uint32_t>(uv_cnt) << 8U;
        for (int32_t u = 0; u < uv_cnt; ++u) {
          fvf |= (1U << ((0x10U + u * 2U) & 0x1fU));
        }
        const uint8_t* cur_mat = mat_bytes + static_cast<size_t>(m) * 0x2a4U;
        if (force_normal != 0 || CL_Cpc_FindBoneById(cur_mat, 4, 0) > -1) {
          fvf |= 0x10U;
        }
        uint32_t type_code = 0U;
        if (sub == 0) { type_code = 0U; fvf |= 2U; }
        else if (sub == 1) { type_code = 1U; fvf |= 6U; }
        else { type_code = 3U; fvf |= 0x0aU; }

        if (CL_MatGroup_HasDiffuseFlag(static_cast<uint32_t>(m), tris_ptr, tri_cnt) != 0U) {
          fvf |= 0x0c0U;
        }
        if (CL_Cpc_FindBoneById(cur_mat, 6, 0) > -1) {
          fvf |= 0x2000U;
        }
        const int32_t stride = CL_Fvf_GetVertexSize(fvf);
        CL_SkinScratch_Alloc(max_t, fvf, stride, mesh_src, bone_weights, 0U);
        if (!subset_list) { // 0x550c27: test %eax,%eax; je 0x550c96
          for (int32_t t = 0; t < tri_cnt; ++t) {
            const uint8_t* tr = tris + static_cast<size_t>(t) * 0x58U;
            uint16_t tid = 0; int16_t tsub = 0;
            memcpy(&tid, tr + 0x50, 2);
            memcpy(&tsub, tr + 0x54, 2);
            if (tid == static_cast<uint16_t>(m) && tsub != -1) {
              CL_Skin_EmitTriangle(reinterpret_cast<const uint16_t*>(tr), 0U, nullptr);
            }
          }
        } else {
          for (int32_t i = 0; i < subset_cnt; ++i) {
            const uint8_t* tr = tris + static_cast<size_t>(subset_list[i]) * 0x58U;
            uint16_t tid = 0; int16_t tsub = 0;
            memcpy(&tid, tr + 0x50, 2);
            memcpy(&tsub, tr + 0x54, 2);
            if (tid == static_cast<uint16_t>(m) && tsub != -1 &&
                (merge_subtypes != 0 || tsub == static_cast<int16_t>(sub))) {
              CL_Skin_EmitTriangle(reinterpret_cast<const uint16_t*>(tr), 0U, nullptr);
            }
          }
        }
        write_skin_prim_result(prims + static_cast<size_t>(out_idx) * 0x24U, fvf, type_code, stride, static_cast<uint32_t>(m));
        ++out_idx;
        CL_SkinScratch_Free();
      }
    }
  }
  (void)out_extra;
  free(bucket);
}

// 0x00550e10 FUN_00550e10 (CL_Mesh_BuildSkinned)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Mesh_BuildSkinned(
    void* out_group, void* mesh_src, const void* mats, int32_t mat_cnt,
    const void* tris_ptr, int32_t tri_cnt, int32_t force_normal, void* out_extra) {
  int32_t* mat_counts = reinterpret_cast<int32_t*>(calloc(5000U, sizeof(int32_t)));
  int32_t* mat_max_b  = reinterpret_cast<int32_t*>(calloc(5000U, sizeof(int32_t)));

  const uint8_t* tris = reinterpret_cast<const uint8_t*>(tris_ptr);
  int32_t group_cnt = 0;
  for (int32_t i = 0; i < tri_cnt; ++i) {
    uint16_t tid = 0, wcnt = 0;
    memcpy(&tid,  tris + static_cast<size_t>(i) * 0x58U + 0x50U, 2);
    memcpy(&wcnt, tris + static_cast<size_t>(i) * 0x58U + 0x54U, 2);
    if (wcnt != 0xffffU && tid < 5000U) {
      if (mat_counts[tid] == 0) ++group_cnt;
      mat_counts[tid] += 1;
      if (mat_max_b[tid] < static_cast<int32_t>(wcnt)) {
        mat_max_b[tid] = static_cast<int32_t>(wcnt);
      }
    }
  }

  uint32_t* grp = reinterpret_cast<uint32_t*>(out_group);
  grp[1] = static_cast<uint32_t>(group_cnt);
  if (group_cnt != 0) {
    uint8_t* prims = reinterpret_cast<uint8_t*>(calloc(static_cast<size_t>(group_cnt), 0x24U));
    grp[0] = cl_ptr32_encode(prims);
    int32_t out_idx = 0;
    const uint8_t* src = reinterpret_cast<const uint8_t*>(mesh_src);
    const uint8_t* mat_bytes = reinterpret_cast<const uint8_t*>(mats);
    for (int32_t m = 0; m < mat_cnt && m < 5000; ++m) {
      if (mat_counts[m] == 0) continue;
      const int32_t uv_cnt = static_cast<int32_t>(CL_MatGroup_GetTexCoordCount(static_cast<uint32_t>(m), tris_ptr, tri_cnt));
      uint32_t fvf = static_cast<uint32_t>(uv_cnt) << 8U;
      for (int32_t u = 0; u < uv_cnt; ++u) {
        fvf |= (1U << ((0x10U + u * 2U) & 0x1fU));
      }
      const uint8_t* cur_mat = mat_bytes + static_cast<size_t>(m) * 0x2a4U;
      if (force_normal != 0 || CL_Cpc_FindBoneById(cur_mat, 4, 0) > -1) {
        fvf |= 0x10U;
      }
      uint32_t type_code = 0U;
      if (mat_max_b[m] == 0) { type_code = 0U; fvf |= 0x1006U; }
      else if (mat_max_b[m] == 1) { type_code = 1U; fvf |= 0x1008U; }
      else if (mat_max_b[m] == 2) { type_code = 3U; fvf |= 0x100cU; }
      else continue;

      if (CL_Cpc_FindBoneById(cur_mat, 6, 0) > -1) {
        fvf |= 0x2000U;
      }
      const int32_t stride = CL_Fvf_GetVertexSize(fvf);
      CL_SkinScratch_Alloc(mat_counts[m], fvf, stride, mesh_src, nullptr, 0U);

      const int32_t skin_cnt0 = rd_i32(src, 0x154);
      uint8_t* skin_arr0 = reloc_read(g_active_cpc_base, src + 0x150);
      for (int32_t s = 0; s < skin_cnt0 && skin_arr0; ++s) {
        const uint8_t* blk = skin_arr0 + static_cast<size_t>(s) * 0xfcU;
        uint32_t bone_mask = 0U;
        int32_t bmap[4]{};
        CL_Skin_BuildWeightMask(&bone_mask, bmap, reinterpret_cast<const int32_t*>(blk + 0x04), rd_i32(blk, 0));
        uint8_t* bw = reloc_read(g_active_cpc_base, blk + 0xd8);
        CL_GLOBAL_VAR(uint32_t, g_SkinBoneWeightTbl, 0x01c1b0e0) = cl_ptr32_encode(bw);
        const int32_t tcnt = rd_i32(blk, 0xf8);
        const uint16_t* tlist = reinterpret_cast<const uint16_t*>(reloc_read(g_active_cpc_base, blk + 0xf4));
        for (int32_t t = 0; t < tcnt && tlist; ++t) {
          const uint8_t* tr = tris + static_cast<size_t>(tlist[t]) * 0x58U;
          uint16_t tid = 0; int16_t tsub = 0;
          memcpy(&tid, tr + 0x50, 2); memcpy(&tsub, tr + 0x54, 2);
          if (tid == static_cast<uint16_t>(m) && tsub != -1) {
            CL_Skin_EmitTriangle(reinterpret_cast<const uint16_t*>(tr), bone_mask, bmap);
          }
        }
      }

      const int32_t skin_cnt1 = rd_i32(src, 0x15c);
      uint8_t* skin_arr1 = reloc_read(g_active_cpc_base, src + 0x158);
      for (int32_t s = 0; s < skin_cnt1 && skin_arr1; ++s) {
        const uint8_t* blk = skin_arr1 + static_cast<size_t>(s) * 0x30U;
        uint32_t bone_mask = 0U;
        int32_t bmap[4]{};
        CL_Skin_BuildWeightMask(&bone_mask, bmap, reinterpret_cast<const int32_t*>(blk + 0x04), rd_i32(blk, 0));
        uint8_t* bw = reloc_read(g_active_cpc_base, blk + 0x14);
        CL_GLOBAL_VAR(uint32_t, g_SkinBoneWeightTbl, 0x01c1b0e0) = cl_ptr32_encode(bw);
        const int32_t tcnt = rd_i32(blk, 0x2c);
        const uint16_t* tlist = reinterpret_cast<const uint16_t*>(reloc_read(g_active_cpc_base, blk + 0x28));
        for (int32_t t = 0; t < tcnt && tlist; ++t) {
          const uint8_t* tr = tris + static_cast<size_t>(tlist[t]) * 0x58U;
          uint16_t tid = 0; int16_t tsub = 0;
          memcpy(&tid, tr + 0x50, 2); memcpy(&tsub, tr + 0x54, 2);
          if (tid == static_cast<uint16_t>(m) && tsub != -1) {
            CL_Skin_EmitTriangle(reinterpret_cast<const uint16_t*>(tr), bone_mask, bmap);
          }
        }
      }

      const int32_t rigid_tcnt = rd_i32(src, 0x114);
      const uint16_t* rigid_tlist = reinterpret_cast<const uint16_t*>(reloc_read(g_active_cpc_base, src + 0x110));
      for (int32_t t = 0; t < rigid_tcnt && rigid_tlist; ++t) {
        const uint8_t* tr = tris + static_cast<size_t>(rigid_tlist[t]) * 0x58U;
        uint16_t tid = 0; int16_t tsub = 0;
        memcpy(&tid, tr + 0x50, 2); memcpy(&tsub, tr + 0x54, 2);
        if (tid == static_cast<uint16_t>(m) && tsub != -1) {
          CL_Skin_EmitTriangle(reinterpret_cast<const uint16_t*>(tr), 0U, nullptr);
        }
      }

      write_skin_prim_result(prims + static_cast<size_t>(out_idx) * 0x24U, fvf, type_code, stride, static_cast<uint32_t>(m));
      ++out_idx;
      CL_SkinScratch_Free();
    }
  }
  (void)out_extra;
  free(mat_counts);
  free(mat_max_b);
}

// 0x00551e40 FUN_00551e40 (CL_Mesh_ComputeTangents)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Mesh_ComputeTangents(void* mesh_src, const void* mats_ptr) {
  uint8_t* mesh = reinterpret_cast<uint8_t*>(mesh_src);
  const uint8_t* mats = reinterpret_cast<const uint8_t*>(mats_ptr);
  const int32_t tri_cnt = rd_i32(mesh, 0x124);
  if (tri_cnt <= 0) return;
  const uint8_t* tris = reloc_read(g_active_cpc_base, mesh + 0x120);

  bool has_bump = false;
  for (int32_t i = 0; i < tri_cnt; ++i) {
    uint16_t tid = 0;
    memcpy(&tid, tris + static_cast<size_t>(i) * 0x58U + 0x50U, 2);
    if (CL_Cpc_FindBoneById(mats + static_cast<size_t>(tid) * 0x2a4U, 6, 0) > -1) {
      has_bump = true;
      break;
    }
  }
  if (!has_bump) return; // 0x551eae: cmp %eax,%edi; je 0x552c69

  const uint8_t* pos_base = reloc_read(g_active_cpc_base, mesh + 0x128);
  const uint8_t* nrm_base = reloc_read(g_active_cpc_base, mesh + 0x130);
  const uint8_t* uv_base  = reloc_read(g_active_cpc_base, mesh + 0x138);
  float* raw_tbn = reinterpret_cast<float*>(calloc(static_cast<size_t>(tri_cnt), 0x6cU));
  float* sm_tbn  = reinterpret_cast<float*>(calloc(static_cast<size_t>(tri_cnt), 0x6cU));

  int32_t uv_slot = 0;
  for (int32_t i = 0; i < tri_cnt; ++i) {
    const uint16_t* tr = reinterpret_cast<const uint16_t*>(tris + static_cast<size_t>(i) * 0x58U);
    const uint8_t* m = mats + static_cast<size_t>(tr[0x28]) * 0x2a4U;
    const int32_t bi = CL_Cpc_FindBoneById(m, 6, 0);
    if (bi > -1) {
      uv_slot = rd_i32(m, static_cast<size_t>(bi) * 0x38U + 0xe4U);
      if (uv_slot < 0 || uv_slot > 7) uv_slot = 0;
      float p0[3]{}, p1[3]{}, p2[3]{}, uv0[3]{}, uv1[3]{}, uv2[3]{};
      CL_Vec3_Copy(reinterpret_cast<uint32_t*>(p0), reinterpret_cast<const uint32_t*>(pos_base + tr[0] * 12U));
      CL_Vec3_Copy(reinterpret_cast<uint32_t*>(p1), reinterpret_cast<const uint32_t*>(pos_base + tr[1] * 12U));
      CL_Vec3_Copy(reinterpret_cast<uint32_t*>(p2), reinterpret_cast<const uint32_t*>(pos_base + tr[2] * 12U));
      CL_Vec3_Copy(reinterpret_cast<uint32_t*>(uv0), reinterpret_cast<const uint32_t*>(uv_base + tr[uv_slot * 3 + 6] * 12U));
      CL_Vec3_Copy(reinterpret_cast<uint32_t*>(uv1), reinterpret_cast<const uint32_t*>(uv_base + tr[uv_slot * 3 + 7] * 12U));
      CL_Vec3_Copy(reinterpret_cast<uint32_t*>(uv2), reinterpret_cast<const uint32_t*>(uv_base + tr[uv_slot * 3 + 8] * 12U));

      float* dst = raw_tbn + i * 27;
      for (int axis = 0; axis < 3; ++axis) {
        const float e1[3] = {p1[axis] - p0[axis], uv1[0] - uv0[0], uv1[1] - uv0[1]};
        const float e2[3] = {p2[axis] - p0[axis], uv2[0] - uv0[0], uv2[1] - uv0[1]};
        float cp[3]{};
        CL_Vec3_Cross(cp, e1, e2);
        if (fabsf(cp[0]) > 1e-12f) {
          const float du = -cp[1] / cp[0];
          const float dv = -cp[2] / cp[0];
          dst[0 + axis]  = du; dst[3 + axis]  = dv;
          dst[9 + axis]  = du; dst[12 + axis] = dv;
          dst[18 + axis] = du; dst[21 + axis] = dv;
        }
      }
    }
  }

  for (int32_t i = 0; i < tri_cnt; ++i) {
    const int16_t* tr_a = reinterpret_cast<const int16_t*>(tris + static_cast<size_t>(i) * 0x58U);
    if (CL_Cpc_FindBoneById(mats + static_cast<size_t>(static_cast<uint16_t>(tr_a[0x28])) * 0x2a4U, 6, 0) <= -1) {
      continue;
    }
    for (int c = 0; c < 3; ++c) {
      float* dst = sm_tbn + i * 27 + c * 9;
      memcpy(dst, raw_tbn + i * 27 + c * 9, 36U);
      for (int32_t j = 0; j < tri_cnt; ++j) {
        if (j == i) continue;
        const int16_t* tr_b = reinterpret_cast<const int16_t*>(tris + static_cast<size_t>(j) * 0x58U);
        if (CL_Cpc_FindBoneById(mats + static_cast<size_t>(static_cast<uint16_t>(tr_b[0x28])) * 0x2a4U, 6, 0) <= -1) {
          continue;
        }
        for (int k = 0; k < 3; ++k) {
          if (tr_a[c] == tr_b[k] && tr_a[3 + c] == tr_b[3 + k] &&
              tr_a[uv_slot * 3 + 6 + c] == tr_b[uv_slot * 3 + 6 + k]) {
            const float* add_p = raw_tbn + j * 27 + k * 9;
            for (int v = 0; v < 3; ++v) {
              if (CL_Vec3_Dot(raw_tbn + i * 27 + c * 9 + v * 3, add_p + v * 3) > 0.0f) {
                CL_Vec3_Add(dst + v * 3, dst + v * 3, add_p + v * 3);
              }
            }
          }
        }
      }
    }
  }
  free(raw_tbn);

  for (int32_t i = 0; i < tri_cnt; ++i) {
    const uint16_t* tr = reinterpret_cast<const uint16_t*>(tris + static_cast<size_t>(i) * 0x58U);
    if (CL_Cpc_FindBoneById(mats + static_cast<size_t>(tr[0x28]) * 0x2a4U, 6, 0) > -1) {
      for (int c = 0; c < 3; ++c) {
        float* t_v = sm_tbn + i * 27 + c * 9;
        float* b_v = t_v + 3;
        float* n_v = t_v + 6;
        CL_Vec3_Normalize(t_v, t_v);
        CL_Vec3_Normalize(b_v, b_v);
        float tmp_cross[3]{};
        CL_Vec3_Cross(tmp_cross, b_v, t_v);
        float tri_n[3]{};
        memcpy(tri_n, nrm_base + tr[3 + c] * 12U, 12U);
        if (CL_Vec3_Dot(tmp_cross, tri_n) < 0.0f) {
          CL_Vec3_Scale(tmp_cross, tmp_cross, -1.0f);
        }
        CL_Vec3_Normalize(n_v, tmp_cross);
      }
    }
  }

  for (int32_t i = 0; i < tri_cnt; ++i) {
    const uint16_t* tr = reinterpret_cast<const uint16_t*>(tris + static_cast<size_t>(i) * 0x58U);
    if (CL_Cpc_FindBoneById(mats + static_cast<size_t>(tr[0x28]) * 0x2a4U, 6, 0) > -1) {
      for (int c = 0; c < 3; ++c) {
        float* t_v = sm_tbn + i * 27 + c * 9;
        float* b_v = t_v + 3;
        float* n_v = t_v + 6;
        float vnorm[3]{};
        memcpy(vnorm, nrm_base + tr[3 + c] * 12U, 12U);
        CL_Vec3_Normalize(vnorm, vnorm);
        float look[16]{};
        CL_Mat4_LookAtDir(look, vnorm, t_v);
        CL_Mat4_Transpose(look, look);
        memcpy(t_v, &look[0], 12U);
        float nb[3]{};
        memcpy(nb, &look[4], 12U);
        if (CL_Vec3_Dot(nb, b_v) < 0.0f) {
          CL_Vec3_Scale(nb, nb, -1.0f);
        }
        memcpy(b_v, nb, 12U);
        memcpy(n_v, vnorm, 12U);
      }
    }
  }

  int32_t uv_cnt = rd_i32(mesh, 0x13c);
  float* pool = reinterpret_cast<float*>(malloc(static_cast<size_t>(tri_cnt * 9 + uv_cnt) * 12U));
  if (pool && uv_base) memcpy(pool, uv_base, static_cast<size_t>(uv_cnt) * 12U);
  for (int32_t i = 0; i < tri_cnt; ++i) {
    uint16_t* tr = reinterpret_cast<uint16_t*>(const_cast<uint8_t*>(tris) + static_cast<size_t>(i) * 0x58U);
    if (pool && CL_Cpc_FindBoneById(mats + static_cast<size_t>(tr[0x28]) * 0x2a4U, 6, 0) > -1) {
      const uint16_t base_u = tr[0x1e];
      for (int c = 0; c < 3; ++c) {
        const float* tbn = sm_tbn + i * 27 + c * 9;
        tr[(base_u + 2U) * 3U + c] = static_cast<uint16_t>(CL_Vec3_PoolFindOrAdd(pool, &uv_cnt, tbn + 0));
        tr[(base_u + 3U) * 3U + c] = static_cast<uint16_t>(CL_Vec3_PoolFindOrAdd(pool, &uv_cnt, tbn + 3));
        tr[(base_u + 4U) * 3U + c] = static_cast<uint16_t>(CL_Vec3_PoolFindOrAdd(pool, &uv_cnt, tbn + 6));
      }
      tr[0x1e] += 3U;
      reinterpret_cast<uint8_t*>(tr)[0x3f] |= 0x20U;
    }
  }
  free(sm_tbn);
#if defined(CL_WIN32_HOOK)
  float* final_uv = reinterpret_cast<float*>(malloc(static_cast<size_t>(uv_cnt) * 12U));
#else
  float* final_uv = (uv_cnt > 0)
      ? reinterpret_cast<float*>(CL_VfsPool_Alloc(static_cast<uint32_t>(uv_cnt) * 12U, 1))
      : nullptr;
#endif
  if (final_uv && pool) memcpy(final_uv, pool, static_cast<size_t>(uv_cnt) * 12U);
  free(pool);
  if (!final_uv) return;

  const uint32_t new_uv_h = cl_ptr32_encode(final_uv);
  const uint32_t new_uv_c = static_cast<uint32_t>(uv_cnt);
  memcpy(mesh + 0x138, &new_uv_h, 4);
  memcpy(mesh + 0x13c, &new_uv_c, 4);
}

// 0x005459d0 FUN_005459d0 (CL_List_InsertAfter)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_List_InsertAfter(void* anchor, void* node) {
  uint32_t* a = reinterpret_cast<uint32_t*>(anchor);
  uint32_t* n = reinterpret_cast<uint32_t*>(node);
  const uint32_t prev_tok = a[1];
  n[0] = cl_ptr32_encode(anchor);
  n[1] = prev_tok;
  if (prev_tok != 0U) {
    uint32_t* prev = cl_ptr32_decode<uint32_t>(prev_tok);
    if (prev) prev[0] = cl_ptr32_encode(node);
  }
  a[1] = cl_ptr32_encode(node);
}

// 0x00552e70 FUN_00552e70 (CL_SceneModel_LoadTextures)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_SceneModel_LoadTextures(void* tmpl_obj) {
  uint8_t* obj = reinterpret_cast<uint8_t*>(tmpl_obj);
  uint8_t* hdr = cl_ptr32_decode<uint8_t>(rd_u32(obj, 4));
  if (rd_u32(obj, 0x38) != 0U) return 1U;

  const uint32_t tex_cnt = rd_u32(hdr, 0x3c);
  uint32_t* tex_arr = reinterpret_cast<uint32_t*>(calloc(static_cast<size_t>(tex_cnt > 0U ? tex_cnt : 1U), sizeof(uint32_t)));
  if (!tex_arr) return 0U; // 0x552eaa: cmp %ebx,%edi; jne 0x552ebe
  const uint32_t arr_h = cl_ptr32_encode(tex_arr);
  memcpy(obj + 0x38, &arr_h, 4);

  int32_t mat_tex_idx[0x400]{};
  int32_t mat_sub_idx[0x400]{};
  uint32_t mat_flags[0x400]{};
  for (int i = 0; i < 0x400; ++i) {
    mat_tex_idx[i] = -1;
    mat_sub_idx[i] = -1;
  }

  const uint32_t mat_cnt = rd_u32(hdr, 0x34);
  uint8_t* mats = reloc_read(hdr, hdr + 0x30);
  for (uint32_t m = 0; m < mat_cnt && mats; ++m) {
    uint8_t* mat = mats + static_cast<size_t>(m) * 0x2a4U;
    if (CL_GLOBAL_VAR(uint32_t, g_D3DSpecularCap, 0x00b4dd28) != 0U) {
      CL_Cpc_FindBoneById(mat, 2, 0);
    }
    const int32_t prim_bi = CL_Cpc_FindBoneById(mat, 0, 0);
    if (prim_bi > -1) {
      const int32_t layer_cnt = rd_i32(mat, 0x2a0);
      if (layer_cnt > 0) {
        const int32_t base_ti = rd_i32(mat, static_cast<size_t>(prim_bi + 4) * 0x38U + 0x0cU);
        for (int32_t l = 0; l < layer_cnt; ++l) {
          const int32_t t_idx = rd_i32(mat, static_cast<size_t>(l) * 0x38U + 0xecU);
          if (t_idx >= 0 && t_idx < 0x400) {
            mat_sub_idx[t_idx] = base_ti;
          }
        }
      }
    }
    int32_t lcnt = rd_i32(mat, 0x2a0);
    for (int32_t l = 0; l < lcnt; ++l) {
      if (rd_i32(mat, static_cast<size_t>(l) * 0x38U + 0xecU) < 0) {
        for (int32_t k = l; k < lcnt - 1; ++k) {
          memcpy(mat + static_cast<size_t>(k + 4) * 0x38U,
                 mat + static_cast<size_t>(k + 5) * 0x38U,
                 0x38U);
        }
        lcnt -= 1;
        memcpy(mat + 0x2a0, &lcnt, 4);
        break;
      }
    }
    lcnt = rd_i32(mat, 0x2a0);
    int32_t loaded_layers = 0;
    for (int32_t l = 0; l < lcnt; ++l) {
      if (CL_GLOBAL_VAR(uint32_t, g_D3DHasMultitex, 0x00b4dd14) == 0U &&
          static_cast<int32_t>(CL_GLOBAL_VAR(uint32_t, g_D3DMaxTexStages, 0x00b4dd10)) <= loaded_layers) {
        break;
      }
      const int32_t ltype = rd_i32(mat, 0xe0U + static_cast<size_t>(l) * 0x38U);
      if (ltype != 0 && (CL_GLOBAL_VAR(uint32_t, g_D3DTexPixelMode, 0x00b4dd20) != 0U || ltype != 6)) {
        const int32_t tid = rd_i32(mat, 0xe0U + static_cast<size_t>(l) * 0x38U + 0x0cU);
        if (tid >= 0 && tid < 0x400) {
          mat_flags[tid] = static_cast<uint32_t>(ltype);
          mat_tex_idx[tid] = tid;
        }
        ++loaded_layers;
      }
    }
  }

  uint8_t* tex_defs = reloc_read(hdr, hdr + 0x38);
  for (uint32_t i = 0; i < tex_cnt && tex_defs; ++i) {
    uint8_t* td = tex_defs + static_cast<size_t>(i) * 0x194U;
    if ((CL_GLOBAL_VAR(uint32_t, g_D3DShaderCapMode, 0x00b4dd18) != 3U || rd_i32(obj, 0x2c) != 3) &&
        i < 0x400U && mat_flags[i] == 6U) {
      mat_flags[i] = 1U;
    }
    const int32_t t_type = rd_i32(td, 0);
    if (t_type == 1) {
      if (i < 0x400U && mat_tex_idx[i] > -1) {
        const char* tpath = reinterpret_cast<const char*>(td + 4);
        const char* aux = (mat_sub_idx[i] >= 0)
            ? reinterpret_cast<const char*>(tex_defs + static_cast<size_t>(mat_sub_idx[i]) * 0x194U + 4U)
            : "";
        void* handle = CL_TexCache_Load(tpath, aux, mat_flags[i]);
        tex_arr[i] = cl_ptr32_encode(handle);
      }
    } else if (t_type == 2) {
      uint16_t frames = 0;
      memcpy(&frames, td + 0x88, 2);
      void* prev = nullptr;
      for (uint16_t f = 0; f < frames; ++f) {
        CL_Material_FormatTexAnimName(td, f);
        if (i < 0x400U && mat_tex_idx[i] > -1) {
          const char* aux = "";
          if (mat_sub_idx[i] >= 0) {
            uint8_t* sub_td = tex_defs + static_cast<size_t>(mat_sub_idx[i]) * 0x194U;
            CL_Material_FormatTexAnimName(sub_td, f);
            aux = reinterpret_cast<const char*>(sub_td + 4U);
          }
          if (f == 0U) {
            void* handle = CL_TexCache_Load(reinterpret_cast<const char*>(td + 4), aux, mat_flags[i]);
            tex_arr[i] = cl_ptr32_encode(handle);
            prev = handle;
          } else if (prev != nullptr) { // 0x55316a: test %ebp,%ebp; je 0x5531fd
            void* handle = CL_TexCache_Load(reinterpret_cast<const char*>(td + 4), aux, mat_flags[i]);
            if (handle != nullptr && rd_u32(reinterpret_cast<const uint8_t*>(prev), 4) == 0U) { // 0x553191: test %edi,%edi; je 0x5531fd
              CL_List_Prepend(prev, handle);
              prev = handle;
            }
          }
        }
      }
    }
  }
  return 1U;
}

// 0x00551c60 FUN_00551c60 (CL_MeshTemplate_Init)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_MeshTemplate_Init(void* tmpl_obj, void* cpc_buf, int32_t mode) {
  uint8_t* obj = reinterpret_cast<uint8_t*>(tmpl_obj);
  void* hdr_ptr = nullptr;
  if (mode == 0) {
    if (CL_Cpc_InitFromMem(&hdr_ptr, cpc_buf) == 0U) return 0U;
  } else if (mode == 1) {
    if (CL_Cpc_InitAltFromMem(&hdr_ptr, cpc_buf) == 0U) return 0U;
  } else if (mode == 2) {
    hdr_ptr = cpc_buf;
  }
  uint8_t* hdr = reinterpret_cast<uint8_t*>(hdr_ptr);
  g_active_cpc_base = hdr;
  const uint32_t hdr_h = cl_ptr32_encode(hdr);
  memcpy(obj + 0x04, &hdr_h, 4);
  memcpy(obj + 0x08, &hdr_h, 4);
  memcpy(obj + 0x0c, &hdr_h, 4);
  memcpy(obj + 0x10, &hdr_h, 4);
  memcpy(obj + 0x14, &hdr_h, 4);
  const uint32_t v24 = 1U, v28 = 1000U, v2c = 3U;
  memcpy(obj + 0x24, &v24, 4);
  memcpy(obj + 0x28, &v28, 4);
  memcpy(obj + 0x2c, &v2c, 4);

  if (mode == 1 && hdr) {
    uint8_t* first_obj = reloc_read(hdr, hdr + 0x28);
    if (first_obj) {
      const uint32_t n_tracks = rd_u32(first_obj, 0x12c);
      const uint32_t t_arr_h = cl_ptr32_encode(reloc_read(hdr, first_obj + 0x128));
      memcpy(obj + 0x34, &n_tracks, 4);
      memcpy(obj + 0x30, &t_arr_h, 4);
    }
  } else if (hdr) {
    const int32_t mesh_cnt = rd_i32(hdr, 0x2c);
    memcpy(obj + 0x34, &mesh_cnt, 4);
    uint8_t* groups = reinterpret_cast<uint8_t*>(calloc(static_cast<size_t>(mesh_cnt > 0 ? mesh_cnt : 1), 0x2cU));
    const uint32_t grp_h = cl_ptr32_encode(groups);
    memcpy(obj + 0x30, &grp_h, 4);
    uint8_t* meshes = reloc_read(hdr, hdr + 0x28);
    uint8_t* mats   = reloc_read(hdr, hdr + 0x30);
    for (int32_t i = 0; i < mesh_cnt && meshes; ++i) {
      uint8_t* g_dst = groups + static_cast<size_t>(i) * 0x2cU;
      uint8_t* m_src = meshes + static_cast<size_t>(i) * 0x180U;
      const uint32_t one = 1U;
      memcpy(g_dst + 0x20, &one, 4);
      void* extra = calloc(1, 0x0cU);
      const uint32_t ex_h = cl_ptr32_encode(extra);
      memcpy(g_dst + 0x18, &ex_h, 4);
      CL_Mesh_ComputeTangents(m_src, mats);
      if (rd_i32(m_src, 0x154) == 0 && rd_i32(m_src, 0x15c) == 0) {
        CL_Mesh_BuildUnskinned(
            g_dst, m_src, mats, rd_i32(hdr, 0x34),
            reloc_read(hdr, m_src + 0x120), rd_i32(m_src, 0x124),
            nullptr, 0, rd_i32(g_dst, 0x20), nullptr, extra, 0);
      } else {
        CL_Mesh_BuildSkinned(
            g_dst, m_src, mats, rd_i32(hdr, 0x34),
            reloc_read(hdr, m_src + 0x120), rd_i32(m_src, 0x124),
            rd_i32(g_dst, 0x20), extra);
      }
    }
  }
  if (CL_GLOBAL_VAR(uintptr_t, g_D3DDeviceGlobal, 0x00b4dbd0) != 0U) {
    CL_SceneModel_LoadTextures(obj);
  }
  return 1U;
}

// 0x00551340 FUN_00551340 (CL_MeshPrim_CreateBuffers)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_MeshPrim_CreateBuffers(void* prim_ptr, int32_t force_static) {
  const uintptr_t dev_addr = CL_GLOBAL_VAR(uintptr_t, g_D3DDeviceGlobal, 0x00b4dbd0);
  if (dev_addr == 0U) return 0U;
  void* dev = reinterpret_cast<void*>(dev_addr);
  void** dev_vt = *reinterpret_cast<void***>(dev);

  uint32_t* prim = reinterpret_cast<uint32_t*>(prim_ptr);
  uint32_t* desc = cl_ptr32_decode<uint32_t>(prim[0x3c / 4]);

  uint32_t usage = 8U;
  if (force_static == 0 && CL_Shader_UsingFixedFunc() == 0U) {
    usage = 0x18U;
  }

  if (prim[0] == 0U) {
    prim[2] = desc[1];
    prim[3] = desc[3];
    prim[4] = desc[5] & 0xffffU;
    prim[5] = desc[6];
    for (int i = 7; i < 15; ++i) prim[i] = 0xffffffffU;

    uint32_t tangent_tail = 0U;
    prim[4] &= 0xffff1fffU;
    const uint8_t* src_verts = reloc_read(g_active_cpc_base, reinterpret_cast<const uint8_t*>(&desc[0]));
    if (CL_GLOBAL_VAR(uint32_t, g_D3DVertexBlendEnable, 0x00b4dd1c) == 1U && (desc[5] & 0xeU) != 2U) {
      const int32_t max_b = CL_Mesh_GetMaxBoneIndexCount(src_verts, static_cast<int32_t>(desc[1]), static_cast<int32_t>(desc[7]), desc[5]);
      if (CL_Shader_MaxFixedMatrices() < max_b) {
        prim[5] = 0U;
        prim[4] = (prim[4] & 0xffffeff3U) | 2U;
      } else if ((prim[4] & 0x1000U) != 0U) {
        prim[5] = 0U;
        prim[4] |= 0x100eU;
        if (CL_Shader_UsingFixedFunc() == 0U) {
          usage |= 0x10U;
        }
      }
    }
    if (CL_GLOBAL_VAR(uint32_t, g_D3DTexPixelMode, 0x00b4dd20) != 0U && (desc[5] & 0x2000U) != 0U) {
      uint32_t req_uv = 4U;
      if (CL_GLOBAL_VAR(uint32_t, g_D3DTexPixelMode, 0x00b4dd20) != 2U &&
          CL_GLOBAL_VAR(uint32_t, g_D3DTexPixelMode, 0x00b4dd20) == 1U) {
        req_uv = 2U;
      }
      if (((prim[4] >> 8U) & 0xfU) < req_uv) {
        prim[4] = (prim[4] & 0xfffff0ffU) | (req_uv << 8U);
      }
      if (CL_GLOBAL_VAR(uint32_t, g_D3DTexPixelMode, 0x00b4dd20) == 2U) {
        for (uint32_t k = 1; k < req_uv; ++k) {
          prim[4] |= (1U << ((0x12U + (k - 1U) * 2U) & 0x1fU));
        }
        tangent_tail = 1U;
      }
    }
    const uint32_t max_stages = CL_GLOBAL_VAR(uint32_t, g_D3DMaxTexStages, 0x00b4dd10);
    if (max_stages < ((prim[4] >> 8U) & 0xfU)) {
      prim[4] = (prim[4] & 0xfffff0ffU) | (max_stages << 8U);
    }
    const int32_t dst_stride = CL_Fvf_GetVertexSize(prim[4]);
    prim[6] = static_cast<uint32_t>(dst_stride);

    typedef int32_t (CL_STDCALL *PFN_CreateVB)(void*, uint32_t, uint32_t, uint32_t, uint32_t, void**);
    void* vb = nullptr;
    const int32_t hr_vb = reinterpret_cast<PFN_CreateVB>(dev_vt[0x5c / 4])(
        dev, prim[2] * prim[6], usage, 0U, 0U, &vb);
    if (hr_vb < 0) return 0U;
    prim[0] = cl_ptr32_encode(vb);

    void** vb_vt = *reinterpret_cast<void***>(vb);
    typedef int32_t (CL_STDCALL *PFN_Lock)(void*, uint32_t, uint32_t, void**, uint32_t);
    typedef int32_t (CL_STDCALL *PFN_Unlock)(void*);
    void* vb_data = nullptr;
    reinterpret_cast<PFN_Lock>(vb_vt[0x2c / 4])(vb, 0U, 0U, &vb_data, 0U);
    if (vb_data) {
      uint8_t* dst = reinterpret_cast<uint8_t*>(vb_data);
      const uint8_t* src = src_verts;
      const int32_t pos_sz = CL_Fvf_GetVertexSize(prim[4] & 0xeU);
      const int32_t uv_cnt = static_cast<int32_t>((prim[4] >> 8U) & 0xfU);
      for (uint32_t v = 0; v < prim[2]; ++v) {
        CL_Vert_PackPosAndWeights(dst, prim[4], src, desc[5]);
        dst += pos_sz;
        if ((prim[4] & 0x10U) != 0U) {
          const void* p = CL_Fvf_GetNormalPtr(src, desc[5]);
          if (p) memcpy(dst, p, 12U);
          dst += 12;
        }
        if ((prim[4] & 0x20U) != 0U) {
          const void* p = CL_Fvf_GetFieldPtr(src, desc[5], 0x20U);
          if (p) memcpy(dst, p, 4U);
          dst += 4;
        }
        if ((prim[4] & 0x40U) != 0U) {
          const void* p = CL_Fvf_GetFieldPtr(src, desc[5], 0x40U);
          if (p) memcpy(dst, p, 4U);
          dst += 4;
        }
        if ((prim[4] & 0x80U) != 0U) {
          const void* p = CL_Fvf_GetFieldPtr(src, desc[5], 0x80U);
          if (p) memcpy(dst, p, 4U);
          dst += 4;
        }
        for (int32_t u = 0; u < uv_cnt; ++u) {
          const void* p = CL_Fvf_GetTexCoordPtr(src, desc[5], u);
          const size_t u_bytes = (CL_Fvf_GetTexCoordFormat(prim[4], static_cast<uint32_t>(u)) == 1U) ? 12U : 8U;
          if (p) memcpy(dst, p, u_bytes);
          dst += u_bytes;
          prim[7 + u] = static_cast<uint32_t>(u);
        }
        if (tangent_tail != 0U) {
          const void* tp = CL_Fvf_GetFieldPtr(src, desc[5], 0x2000U);
          if (tp) memcpy(dst - 0x24, tp, 0x24U);
          prim[8] = 99U; prim[9] = 99U; prim[10] = 99U;
        }
        src += desc[7];
      }
    }
    reinterpret_cast<PFN_Unlock>(vb_vt[0x30 / 4])(vb);
  }

  if (prim[1] == 0U) {
    typedef int32_t (CL_STDCALL *PFN_CreateIB)(void*, uint32_t, uint32_t, uint32_t, uint32_t, void**);
    void* ib = nullptr;
    const int32_t hr_ib = reinterpret_cast<PFN_CreateIB>(dev_vt[0x60 / 4])(
        dev, desc[3] * 2U, usage, 0x65U, 0U, &ib);
    if (hr_ib < 0) return 0U;
    prim[1] = cl_ptr32_encode(ib);
    void** ib_vt = *reinterpret_cast<void***>(ib);
    typedef int32_t (CL_STDCALL *PFN_Lock)(void*, uint32_t, uint32_t, void**, uint32_t);
    typedef int32_t (CL_STDCALL *PFN_Unlock)(void*);
    void* ib_data = nullptr;
    reinterpret_cast<PFN_Lock>(ib_vt[0x2c / 4])(ib, 0U, 0U, &ib_data, 0U);
    const void* src_idx = reloc_read(g_active_cpc_base, reinterpret_cast<const uint8_t*>(&desc[2]));
    if (ib_data && src_idx) {
      memcpy(ib_data, src_idx, static_cast<size_t>(desc[3]) * 2U);
    }
    reinterpret_cast<PFN_Unlock>(ib_vt[0x30 / 4])(ib);
  }
  return 1U;
}

// 0x00545a40 FUN_00545a40 (CL_SceneMeshObj_CreateAllBuffers)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_SceneMeshObj_CreateAllBuffers(void* mesh_obj_ptr) {
  uint8_t* obj = reinterpret_cast<uint8_t*>(mesh_obj_ptr);
  const uint8_t* tmpl = cl_ptr32_decode<const uint8_t>(rd_u32(obj, 0xec));
  const int32_t tmpl_flag = tmpl ? rd_i32(tmpl, 0x24) : 0;

  const int32_t cnt0 = rd_i32(obj, 0xf4);
  uint8_t* arr0 = cl_ptr32_decode<uint8_t>(rd_u32(obj, 0xf0));
  for (int32_t i = 0; i < cnt0 && arr0; ++i) {
    if (CL_MeshPrim_CreateBuffers(arr0 + static_cast<size_t>(i) * 0x44U, tmpl_flag) == 0U) return 0U;
  }
  const int32_t cnt1 = rd_i32(obj, 0xfc);
  uint8_t* arr1 = cl_ptr32_decode<uint8_t>(rd_u32(obj, 0xf8));
  for (int32_t i = 0; i < cnt1 && arr1; ++i) {
    const int32_t sub_cnt = rd_i32(arr1 + static_cast<size_t>(i) * 8U, 4);
    uint8_t* sub_arr = cl_ptr32_decode<uint8_t>(rd_u32(arr1 + static_cast<size_t>(i) * 8U, 0));
    for (int32_t j = 0; j < sub_cnt && sub_arr; ++j) {
      if (CL_MeshPrim_CreateBuffers(sub_arr + static_cast<size_t>(j) * 0x44U, tmpl_flag) == 0U) return 0U;
    }
  }
  const int32_t cnt2 = rd_i32(obj, 0x104);
  uint8_t* arr2 = cl_ptr32_decode<uint8_t>(rd_u32(obj, 0x100));
  for (int32_t i = 0; i < cnt2 && arr2; ++i) {
    const int32_t sub_cnt = rd_i32(arr2 + static_cast<size_t>(i) * 8U, 4);
    uint8_t* sub_arr = cl_ptr32_decode<uint8_t>(rd_u32(arr2 + static_cast<size_t>(i) * 8U, 0));
    for (int32_t j = 0; j < sub_cnt && sub_arr; ++j) {
      if (CL_MeshPrim_CreateBuffers(sub_arr + static_cast<size_t>(j) * 0x44U, tmpl_flag) == 0U) return 0U;
    }
  }
  return 1U;
}

// 0x00545f60 FUN_00545f60 (CL_Cpc_BuildAllMeshGroups)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Cpc_BuildAllMeshGroups(void* model_ptr) {
  uint8_t* mdl = reinterpret_cast<uint8_t*>(model_ptr);
  const int32_t cnt = rd_i32(mdl, 0x10c);
  uint32_t* arr = cl_ptr32_decode<uint32_t>(rd_u32(mdl, 0x108));
  for (int32_t i = 0; i < cnt && arr; ++i) {
    uint8_t* mesh_obj = cl_ptr32_decode<uint8_t>(arr[i]);
    const uint32_t tmpl_h = mesh_obj ? rd_u32(mesh_obj, 0xec) : 0U;
    if (mesh_obj && tmpl_h != 0U) {
      if (CL_MeshGroup_BuildFromTemplate(mesh_obj + 0xf0, cl_ptr32_decode(tmpl_h)) == 0U) return 0U;
    }
  }
  return 1U;
}

// 0x00545ff0 FUN_00545ff0 (CL_Cpc_UploadAllMeshBuffers)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Cpc_UploadAllMeshBuffers(void* model_ptr) {
  uint8_t* mdl = reinterpret_cast<uint8_t*>(model_ptr);
  const int32_t cnt = rd_i32(mdl, 0x10c);
  uint32_t* arr = cl_ptr32_decode<uint32_t>(rd_u32(mdl, 0x108));
  for (int32_t i = 0; i < cnt && arr; ++i) {
    if (CL_SceneMeshObj_CreateAllBuffers(cl_ptr32_decode(arr[i])) == 0U) return 0U;
  }
  return 1U;
}

extern "C" uint32_t CL_CDECL CL_SceneObj_AllocTyped(
    void** out_obj, void* arg, uint32_t kind, uint32_t elem_size, uint32_t elem_count);

// 0x00546180 FUN_00546180 (CL_Cpc_BuildSceneModel)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Cpc_BuildSceneModel(void* model_ptr, void* tmpl_ptr) {
  uint8_t* mdl = reinterpret_cast<uint8_t*>(model_ptr);
  uint8_t* tmpl = reinterpret_cast<uint8_t*>(tmpl_ptr);
  const uint32_t tmpl_h = cl_ptr32_encode(tmpl);
  uint8_t* cpc = cl_ptr32_decode<uint8_t>(rd_u32(tmpl, 4));
  g_active_cpc_base = cpc;
  const uint32_t cpc_h = cl_ptr32_encode(cpc);
  memcpy(mdl + 0x08, &tmpl_h, 4);
  memcpy(mdl + 0x0c, &cpc_h, 4);
  const uint32_t v13c = 3U, neg1 = 0xffffffffU;
  const uint32_t mesh_cnt = rd_u32(cpc, 0x2c);
  memcpy(mdl + 0x13c, &v13c, 4);
  memcpy(mdl + 0x10c, &mesh_cnt, 4);
  memcpy(mdl + 0xb4, &neg1, 4);
  memcpy(mdl + 0xb8, &neg1, 4);

  uint8_t* node_defs = reloc_read(cpc, cpc + 0x00);
  const int32_t node_cnt = rd_i32(cpc, 0x04);
  memcpy(mdl + 0x104, &node_cnt, 4);
  uint32_t* node_ptrs = reinterpret_cast<uint32_t*>(calloc(static_cast<size_t>(node_cnt > 0 ? node_cnt : 1), 4U));
  if (!node_ptrs) return 0U; // 0x5461d8: cmp %edi,%eax; je 0x54693b
  const uint32_t node_ptrs_h = cl_ptr32_encode(node_ptrs);
  memcpy(mdl + 0x100, &node_ptrs_h, 4);

  for (int32_t i = 0; i < node_cnt && node_defs; ++i) {
    uint8_t* nd = node_defs + static_cast<size_t>(i) * 0xe8U;
    void* node_obj = nullptr;
    if (CL_SceneObj_AllocTyped(&node_obj, nullptr, 6U, 0xe0U, 1U) == 0U) return 0U;
    node_ptrs[i] = cl_ptr32_encode(node_obj);
    uint8_t* n_bytes = reinterpret_cast<uint8_t*>(node_obj);
    if (rd_i32(nd, 0x8c) > 0) {
      void* anim_obj = nullptr;
      if (CL_SceneObj_AllocTyped(&anim_obj, reloc_read(cpc, nd + 0x88), 7U, 0x178U, 1U) == 0U) return 0U;
      const uint32_t anim_h = cl_ptr32_encode(anim_obj);
      memcpy(n_bytes + 0x10, &anim_h, 4);
      const uint32_t rate = rd_u32(cpc, 0x10);
      memcpy(reinterpret_cast<uint8_t*>(anim_obj) + 0x104, &rate, 4);
      snprintf(reinterpret_cast<char*>(anim_obj), 0x80U, "%s", reinterpret_cast<const char*>(nd));
    }
    float rot[3]{};
    memcpy(&rot[0], nd + 0xa0, 4);
    memcpy(&rot[1], nd + 0x9c, 4);
    memcpy(&rot[2], nd + 0xa4, 4);
    if (rot[0] != 0.0f || rot[1] != 0.0f || rot[2] != 0.0f) {
      const uint32_t one = 1U;
      memcpy(n_bytes + 0xd8, &one, 4);
      CL_Mat4_FromEulerYXZ(reinterpret_cast<float*>(n_bytes + 0x98), rot);
    }
  }
  const uint32_t b2 = rd_u32(cpc, 0x18);
  memcpy(mdl + 0xcc, &b2, 4);
  for (int32_t i = 0; i < node_cnt && node_defs; ++i) {
    const int32_t p_idx = rd_i32(node_defs + static_cast<size_t>(i) * 0xe8U, 0x90);
    if (p_idx >= 0 && p_idx < node_cnt) {
      CL_SceneNode_Attach(cl_ptr32_decode(node_ptrs[i]), cl_ptr32_decode(node_ptrs[p_idx]));
    }
  }

  uint32_t* mesh_ptrs = reinterpret_cast<uint32_t*>(calloc(static_cast<size_t>(mesh_cnt > 0 ? mesh_cnt : 1), 4U));
  if (!mesh_ptrs) return 0U; // 0x5463c7: cmp %ebp,%eax; je 0x54693b
  const uint32_t mesh_ptrs_h = cl_ptr32_encode(mesh_ptrs);
  memcpy(mdl + 0x108, &mesh_ptrs_h, 4);
  uint8_t* mesh_defs = reloc_read(cpc, cpc + 0x28);
  uint8_t* tmpl_groups = cl_ptr32_decode<uint8_t>(rd_u32(tmpl, 0x30));
  for (uint32_t i = 0; i < mesh_cnt && mesh_defs; ++i) {
    uint8_t* md = mesh_defs + static_cast<size_t>(i) * 0x180U;
    void* mesh_obj = nullptr;
    if (CL_SceneObj_AllocTyped(&mesh_obj, md, 2U, 0x118U, 1U) == 0U) return 0U;
    mesh_ptrs[i] = cl_ptr32_encode(mesh_obj);
    uint8_t* mo = reinterpret_cast<uint8_t*>(mesh_obj);
    const uint32_t mdl_h = cl_ptr32_encode(mdl);
    memcpy(mo + 8, &mdl_h, 4);
    if (tmpl_groups) {
      const uint32_t tg_h = cl_ptr32_encode(tmpl_groups + static_cast<size_t>(i) * 0x2cU);
      memcpy(mo + 0xec, &tg_h, 4);
    }
    const int32_t attach_node = rd_i32(md, 0x80);
    if (attach_node >= 0 && attach_node < node_cnt) {
      memcpy(mo + 0, &node_ptrs[attach_node], 4);
      CL_SceneModel_AddRefLink(cl_ptr32_decode(node_ptrs[attach_node]), mo, 2U);
    }
    const char* mname = reinterpret_cast<const char*>(md);
    uint32_t mflags = 0U;
    if (strncmp(mname, "call_", 5) == 0)   mflags |= 8U;
    if (strncmp(mname, "lookat_", 7) == 0) mflags |= 1U;
    if (strncmp(mname, "nzbuf_", 6) == 0)  mflags |= 2U;
    if (strncmp(mname, "nztest_", 7) == 0) mflags |= 4U;
    if (strncmp(mname, "ln_", 3) == 0)     mflags |= 3U;
    if (strncmp(mname, "lt_", 3) == 0)     mflags |= 5U;
    if (strncmp(mname, "lnt_", 4) == 0)    mflags |= 7U;
    memcpy(mo + 0xe4, &mflags, 4);
  }

  const int32_t light_cnt = rd_i32(cpc, 0x44);
  memcpy(mdl + 0x114, &light_cnt, 4);
  uint32_t* light_ptrs = reinterpret_cast<uint32_t*>(calloc(static_cast<size_t>(light_cnt > 0 ? light_cnt : 1), 4U));
  if (!light_ptrs) return 0U; // 0x5465db: test %eax,%eax; je 0x54693b
  const uint32_t light_ptrs_h = cl_ptr32_encode(light_ptrs);
  memcpy(mdl + 0x110, &light_ptrs_h, 4);
  uint8_t* light_defs = reloc_read(cpc, cpc + 0x40);
  for (int32_t i = 0; i < light_cnt && light_defs; ++i) {
    void* l_obj = nullptr;
    if (CL_SceneObj_AllocTyped(&l_obj, nullptr, 3U, 0x34U, 1U) == 0U) return 0U;
    light_ptrs[i] = cl_ptr32_encode(l_obj);
    uint8_t* ld = light_defs + static_cast<size_t>(i) * 0xc4U;
    uint8_t* lo = reinterpret_cast<uint8_t*>(l_obj);
    const int32_t bn = rd_i32(ld, 0x80);
    if (bn >= 0 && bn < node_cnt) {
      memcpy(lo + 4, &node_ptrs[bn], 4);
      CL_SceneModel_AddRefLink(cl_ptr32_decode(node_ptrs[bn]), lo, 3U);
    }
    const uint32_t lf = rd_u32(ld, 0x84);
    uint32_t lmode = 0x100U;
    if ((lf & 0xffU) == 3U) lmode = 0x103U;
    else if ((lf & 0xffU) == 1U) lmode = 0x102U;
    else if ((lf & 0xffU) == 0U) {
      lmode = 0x101U;
      const uint32_t dir[3] = {0U, (lf & 0x8000U) ? 0xbf800000U : 0U, (lf & 0x8000U) ? 0U : 0x3f800000U};
      CL_Vec3_Copy(reinterpret_cast<uint32_t*>(lo + 0x14), dir);
    }
    memcpy(lo + 0x0c, &lmode, 4);
    const int32_t lpri = static_cast<int32_t>(lf) >> 16;
    memcpy(lo + 0x10, &lpri, 4);
  }

  const int32_t cam_cnt = rd_i32(cpc, 0x4c);
  memcpy(mdl + 0x11c, &cam_cnt, 4);
  uint32_t* cam_ptrs = reinterpret_cast<uint32_t*>(calloc(static_cast<size_t>(cam_cnt > 0 ? cam_cnt : 1), 4U));
  if (!cam_ptrs) return 0U; // 0x546739: cmp %edi,%eax; je 0x54693b
  const uint32_t cam_ptrs_h = cl_ptr32_encode(cam_ptrs);
  memcpy(mdl + 0x118, &cam_ptrs_h, 4);
  uint8_t* cam_defs = reloc_read(cpc, cpc + 0x48);
  for (int32_t i = 0; i < cam_cnt && cam_defs; ++i) {
    void* c_obj = nullptr;
    if (CL_SceneObj_AllocTyped(&c_obj, nullptr, 4U, 0x54U, 1U) == 0U) return 0U;
    cam_ptrs[i] = cl_ptr32_encode(c_obj);
    uint8_t* cd = cam_defs + static_cast<size_t>(i) * 0xecU;
    uint8_t* co = reinterpret_cast<uint8_t*>(c_obj);
    const uint32_t cd_h = cl_ptr32_encode(cd);
    memcpy(co + 0x0c, &cd_h, 4);
    const int32_t bn = rd_i32(cd, 0x80);
    if (bn >= 0 && bn < node_cnt) {
      memcpy(co + 4, &node_ptrs[bn], 4);
      CL_SceneModel_AddRefLink(cl_ptr32_decode(node_ptrs[bn]), co, 4U);
    }
    float fov = 0.0f;
    memcpy(&fov, cd + 0x9c, 4);
    CL_Scene_SetViewport(static_cast<uint32_t>(fov * 0.75f * 320.0f), -1.0f);
    const int32_t tgt = rd_i32(cd, 0x84);
    if (tgt >= 0 && tgt < node_cnt) {
      memcpy(co + 8, &node_ptrs[tgt], 4);
    }
  }

  const int32_t mat_cnt = rd_i32(cpc, 0x54);
  memcpy(mdl + 0x124, &mat_cnt, 4);
  uint32_t* mat_ptrs = reinterpret_cast<uint32_t*>(calloc(static_cast<size_t>(mat_cnt > 0 ? mat_cnt : 1), 4U));
  if (!mat_ptrs) return 0U; // 0x546839: cmp %edi,%eax; je 0x54693b
  const uint32_t mat_ptrs_h = cl_ptr32_encode(mat_ptrs);
  memcpy(mdl + 0x120, &mat_ptrs_h, 4);
  uint8_t* mat_defs = reloc_read(cpc, cpc + 0x50);
  for (int32_t i = 0; i < mat_cnt && mat_defs; ++i) {
    uint8_t* md = mat_defs + static_cast<size_t>(i) * 0x230U;
    void* mat_obj = nullptr;
    if (CL_Material_Alloc(&mat_obj, cpc) == 0U) return 0U;
    mat_ptrs[i] = cl_ptr32_encode(mat_obj);
    uint8_t* mo = reinterpret_cast<uint8_t*>(mat_obj);
    const int32_t bn = rd_i32(md, 0x80);
    if (bn >= 0 && bn < node_cnt) {
      memcpy(mo + 8, &node_ptrs[bn], 4);
      CL_SceneModel_AddRefLink(cl_ptr32_decode(node_ptrs[bn]), mo, 9U);
    }
    const uint32_t md_h = cl_ptr32_encode(md);
    const uint32_t mdl_h = cl_ptr32_encode(mdl);
    const uint32_t tmpl_val = cl_ptr32_encode(tmpl);
    memcpy(mo + 0x204, &md_h, 4);
    memcpy(mo + 0x0c,  &mdl_h, 4);
    memcpy(mo + 0x210, &tmpl_val, 4);
  }

  const int32_t bcnt = rd_i32(cpc, 0x34);
  memcpy(mdl + 0x12c, &bcnt, 4);
  const uint32_t b1_h = cl_ptr32_encode(calloc(static_cast<size_t>(bcnt > 0 ? bcnt : 1), 4U));
  const uint32_t b2_h = cl_ptr32_encode(calloc(static_cast<size_t>(bcnt > 0 ? bcnt : 1), 0x44U));
  memcpy(mdl + 0x128, &b1_h, 4);
  memcpy(mdl + 0x130, &b2_h, 4);
  memcpy(mdl + 0x134, &bcnt, 4);

  if (CL_Cpc_BuildAllMeshGroups(mdl) == 0U) return 0U;
  CL_Cpc_UploadAllMeshBuffers(mdl);
  return 1U;
}

// 0x00543360 FUN_00543360 (CL_SceneModel_AllocTemplate)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_SceneModel_AllocTemplate(void** out_obj, void* cpc_buf) {
  void* obj = calloc(1, 0x40U);
  if (CL_MeshTemplate_Init(obj, cpc_buf, 1) == 0U) {
    free(obj);
    return 0U;
  }
  CL_List32_Append(&CL_GLOBAL_VAR(uint32_t, g_SceneModelRoot, 0x01b4e610), obj);
  *out_obj = obj;
  return 1U;
}

// 0x00578c50 FUN_00578c50 (CL_SceneObj_AllocStub)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_SceneObj_AllocStub(void) {
  return 1U;
}

// 0x005433b0 FUN_005433b0 (CL_SceneObj_AllocTyped)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_SceneObj_AllocTyped(
    void** out_obj, void* arg, uint32_t kind, uint32_t elem_size, uint32_t elem_count) {
  CL_SceneObj_AllocStub();
  const uint32_t total = elem_size * elem_count;
  void* obj = calloc(1, total > 0U ? total : 4U);
  if (!obj) return 0U; // 0x5433c9: test %esi,%esi; jne 0x5433d1

  uint32_t* head = nullptr;
  switch (kind) {
    case 1U:
      if (CL_Cpc_BuildSceneModel(obj, arg) == 0U) { free(obj); return 0U; }
      if (arg) CL_List32_Append(reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(arg) + 0x20), obj);
      CL_GLOBAL_VAR(uint32_t, g_SceneObjAllocBytes, 0x01b4eeac) += elem_count;
      *out_obj = obj;
      return 1U;
    case 2U:
      if (CL_SceneAnimObj_Init(obj, arg) == 0U) { free(obj); return 0U; }
      CL_GLOBAL_VAR(uint32_t, g_SceneAnimAllocBytes, 0x01b4eeb0) += elem_count;
      *out_obj = obj;
      return 1U;
    case 3U:
      head = &CL_GLOBAL_VAR(uint32_t, g_SceneLightRoot, 0x01b4e4e4);
      break;
    case 4U: {
      CL_List32_Append(&CL_GLOBAL_VAR(uint32_t, g_SceneCamRoot, 0x01b4e57c), obj);
      uint32_t zero = 0U;
      memcpy(reinterpret_cast<uint8_t*>(obj) + 8, &zero, 4);
      CL_SceneCam_SetActive(obj);
      *out_obj = obj;
      return 1U;
    }
    case 5U:
      if (CL_MeshTemplate_Init(obj, arg, 0) == 0U) { free(obj); return 0U; }
      head = &CL_GLOBAL_VAR(uint32_t, g_SceneModelRoot, 0x01b4e610);
      break;
    case 6U:
      CL_SceneNode_Init(obj, arg);
      CL_SceneNode_Link(obj);
      CL_GLOBAL_VAR(uint32_t, g_SceneNodeAllocBytes, 0x01b4eeb4) += elem_count;
      *out_obj = obj;
      return 1U;
    case 7U:
      if (CL_SceneLight_Init(obj, cl_ptr32_encode(arg)) == 0U) { free(obj); return 0U; }
      *out_obj = obj;
      return 1U;
    default:
      *out_obj = obj;
      return 1U;
  }
  if (head) CL_List32_Append(head, obj);
  *out_obj = obj;
  return 1U;
}

extern "C" void CL_CDECL CL_List_Unlink(void* node_ptr);
extern "C" void CL_CDECL CL_StageTex_ReleasePair(void* scene_node);
extern "C" void CL_CDECL CL_NoOpLog(void);
extern "C" void CL_CDECL CL_SceneObj_FreeTyped(uint32_t* slot32, uint32_t type_id, int32_t count);

// 0x00541190 FUN_00541190 (CL_D3D_FreePtr)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3D_FreePtr(void* ptr) {
  if (ptr) {
    free(ptr);
  }
}

// 0x00554550 FUN_00554550 (CL_SceneTex_FreeList)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_SceneTex_FreeList(void* tex_obj) {
  uint8_t* p = reinterpret_cast<uint8_t*>(tex_obj);
  uint32_t cur = 0U;
  memcpy(&cur, p + 0x14, 4);
  while (cur != 0U) {
    uint8_t* node = cl_ptr32_decode<uint8_t>(cur);
    uint32_t nxt = 0U;
    memcpy(&nxt, node + 0x04, 4);
    CL_List_Unlink(node);
    CL_D3D_FreePtr(node);
    cur = nxt;
  }
}

// 0x005545e0 FUN_005545e0 (CL_SceneTex_Release)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_SceneTex_Release(uint32_t* slot32) {
  if (*slot32 == 0U) return;
  void* obj = cl_ptr32_decode<void>(*slot32);
  CL_List_Unlink(obj);
  CL_SceneTex_FreeList(obj);
  CL_D3D_FreePtr(obj);
}

// 0x00545b60 FUN_00545b60 (CL_PrimGroup_ReleaseD3DBuffers)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_PrimGroup_ReleaseD3DBuffers(void* prim_group) {
  typedef uint32_t (CL_STDCALL *PFN_Release)(void*);
  auto rel_com = [](uint32_t* slot) {
    if (slot && *slot != 0U) {
      void* obj = cl_ptr32_decode<void>(*slot);
      if (obj) {
        void** vt = *reinterpret_cast<void***>(obj);
        reinterpret_cast<PFN_Release>(vt[2])(obj);
      }
      *slot = 0U;
    }
  };
  uint8_t* pg = reinterpret_cast<uint8_t*>(prim_group);
  const int32_t n0 = rd_i32(pg, 0xf4);
  uint8_t* arr0 = cl_ptr32_decode<uint8_t>(rd_u32(pg, 0xf0));
  for (int32_t i = 0; i < n0 && arr0; ++i) {
    rel_com(reinterpret_cast<uint32_t*>(arr0 + static_cast<size_t>(i) * 0x44U));
    rel_com(reinterpret_cast<uint32_t*>(arr0 + static_cast<size_t>(i) * 0x44U + 4U));
  }
  const int32_t n1 = rd_i32(pg, 0xfc);
  uint8_t* arr1 = cl_ptr32_decode<uint8_t>(rd_u32(pg, 0xf8));
  for (int32_t i = 0; i < n1 && arr1; ++i) {
    uint8_t* sub = cl_ptr32_decode<uint8_t>(rd_u32(arr1, static_cast<size_t>(i) * 8U));
    const int32_t m = rd_i32(arr1, static_cast<size_t>(i) * 8U + 4U);
    for (int32_t j = 0; j < m && sub; ++j) {
      rel_com(reinterpret_cast<uint32_t*>(sub + static_cast<size_t>(j) * 0x44U));
      rel_com(reinterpret_cast<uint32_t*>(sub + static_cast<size_t>(j) * 0x44U + 4U));
    }
  }
  const int32_t n2 = rd_i32(pg, 0x104);
  uint8_t* arr2 = cl_ptr32_decode<uint8_t>(rd_u32(pg, 0x100));
  for (int32_t i = 0; i < n2 && arr2; ++i) {
    uint8_t* sub = cl_ptr32_decode<uint8_t>(rd_u32(arr2, static_cast<size_t>(i) * 8U));
    const int32_t m = rd_i32(arr2, static_cast<size_t>(i) * 8U + 4U);
    for (int32_t j = 0; j < m && sub; ++j) {
      rel_com(reinterpret_cast<uint32_t*>(sub + static_cast<size_t>(j) * 0x44U));
      rel_com(reinterpret_cast<uint32_t*>(sub + static_cast<size_t>(j) * 0x44U + 4U));
    }
  }
}

// 0x00545eb0 FUN_00545eb0 (CL_PrimGroup_FreeArrays)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_PrimGroup_FreeArrays(void* prim_bufs) {
  uint32_t* p = reinterpret_cast<uint32_t*>(prim_bufs);
  if (p[0] != 0U) {
    free(cl_ptr32_decode<void>(p[0]));
    p[0] = 0U;
  }
  if (p[3] != 0U) {
    uint32_t* arr = cl_ptr32_decode<uint32_t>(p[2]);
    const int32_t cnt = static_cast<int32_t>(p[3]);
    for (int32_t i = 0; i < cnt && arr; ++i) {
      if (arr[i * 2] != 0U) {
        free(cl_ptr32_decode<void>(arr[i * 2]));
        arr[i * 2] = 0U;
      }
    }
    if (p[2] != 0U) {
      free(cl_ptr32_decode<void>(p[2]));
      p[2] = 0U;
    }
  }
  if (p[5] != 0U) {
    uint32_t* arr = cl_ptr32_decode<uint32_t>(p[4]);
    const int32_t cnt = static_cast<int32_t>(p[5]);
    for (int32_t i = 0; i < cnt && arr; ++i) {
      if (arr[i * 2] != 0U) {
        free(cl_ptr32_decode<void>(arr[i * 2]));
        arr[i * 2] = 0U;
      }
    }
    if (p[4] != 0U) {
      free(cl_ptr32_decode<void>(p[4]));
      p[4] = 0U;
    }
  }
}

// 0x00546030 FUN_00546030 (CL_SceneModel_ReleaseAllBuffers)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_SceneModel_ReleaseAllBuffers(void* model_obj) {
  uint8_t* m = reinterpret_cast<uint8_t*>(model_obj);
  int32_t cnt = 0;
  uint32_t arr_tok = 0U;
  memcpy(&arr_tok, m + 0x108, 4);
  memcpy(&cnt, m + 0x10c, 4);
  uint32_t* arr = cl_ptr32_decode<uint32_t>(arr_tok);
  for (int32_t i = 0; i < cnt && arr; ++i) {
    CL_PrimGroup_ReleaseD3DBuffers(cl_ptr32_decode<void>(arr[i]));
  }
}

// 0x00545fb0 FUN_00545fb0 (CL_SceneModel_FreeAllPrimArrays)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_SceneModel_FreeAllPrimArrays(void* model_obj) {
  uint8_t* m = reinterpret_cast<uint8_t*>(model_obj);
  int32_t cnt = 0;
  uint32_t arr_tok = 0U;
  memcpy(&arr_tok, m + 0x108, 4);
  memcpy(&cnt, m + 0x10c, 4);
  uint32_t* arr = cl_ptr32_decode<uint32_t>(arr_tok);
  for (int32_t i = 0; i < cnt && arr; ++i) {
    uint8_t* pg = cl_ptr32_decode<uint8_t>(arr[i]);
    if (pg) CL_PrimGroup_FreeArrays(pg + 0xf0);
  }
}

// 0x00551c40 FUN_00551c40 (CL_StageModel_ReleaseAllBuffers)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_StageModel_ReleaseAllBuffers(void* stage_model) {
  uint32_t cur = 0U;
  memcpy(&cur, reinterpret_cast<uint8_t*>(stage_model) + 0x20, 4);
  while (cur != 0U) {
    uint32_t* node = cl_ptr32_decode<uint32_t>(cur);
    CL_SceneModel_ReleaseAllBuffers(node);
    cur = node[0];
  }
}

// 0x00553320 FUN_00553320 (CL_StageModel_ReleaseSubSlot)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_StageModel_ReleaseSubSlot(void* stage_model, int32_t idx) {
  if (idx < 0) return;
  uint8_t* p = reinterpret_cast<uint8_t*>(stage_model);
  if (idx < 4) {
    uint32_t* slot = reinterpret_cast<uint32_t*>(p + 8 + idx * 4);
    if (*slot != 0U) {
      CL_NoOpLog();
      *slot = 0U;
    }
  } else if (idx == 4) {
    uint32_t* slot = reinterpret_cast<uint32_t*>(p + 0x18);
    if (*slot != 0U) {
      CL_NoOpLog();
      *slot = 0U;
    }
  }
}

// 0x00552d90 FUN_00552d90 (CL_StageModel_Destroy)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_StageModel_Destroy(void* stage_model) {
  uint8_t* sm = reinterpret_cast<uint8_t*>(stage_model);
  uint32_t hdr_tok = 0U;
  memcpy(&hdr_tok, sm + 4, 4);
  uint8_t* hdr = cl_ptr32_decode<uint8_t>(hdr_tok);
  CL_NoOpLog();
  for (int32_t i = 0; i < 5; ++i) {
    CL_StageModel_ReleaseSubSlot(stage_model, i);
  }
  CL_StageTex_ReleasePair(stage_model);
  uint32_t cnt = 0U;
  uint32_t sub_tok = 0U;
  memcpy(&cnt, hdr + 0x2c, 4);
  memcpy(&sub_tok, sm + 0x30, 4);
  uint8_t* sub_base = cl_ptr32_decode<uint8_t>(sub_tok);
  for (uint32_t i = 0; i < cnt && sub_base; ++i) {
    uint32_t* p18_slot = reinterpret_cast<uint32_t*>(sub_base + i * 0x2c + 0x18);
    if (*p18_slot != 0U) {
      uint32_t* blk = cl_ptr32_decode<uint32_t>(*p18_slot);
      if (blk) {
        if (blk[2] != 0U) { free(cl_ptr32_decode<void>(blk[2])); blk[2] = 0U; }
        if (blk[1] != 0U) { free(cl_ptr32_decode<void>(blk[1])); blk[1] = 0U; }
        if (blk[0] != 0U) { free(cl_ptr32_decode<void>(blk[0])); blk[0] = 0U; }
        free(blk);
      }
      *p18_slot = 0U;
    }
  }
  if (sub_base) {
    uint8_t* cpc_tracks = nullptr;
    if (cnt != 0U) {
      uint8_t* first_obj = reloc_read(hdr, hdr + 0x28);
      if (first_obj) {
        cpc_tracks = reloc_read(hdr, first_obj + 0x128);
      }
    }
    if (sub_base != cpc_tracks) {
      free(sub_base);
      const uint32_t zero = 0U;
      memcpy(sm + 0x30, &zero, 4);
    }
  }
}

// 0x005448a0 FUN_005448a0 (CL_SceneNode_DetachChild)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_SceneNode_DetachChild(void* node_ptr, void* child_ptr) {
  uint8_t* n = reinterpret_cast<uint8_t*>(node_ptr);
  const uint32_t child_tok = cl_ptr32_encode(child_ptr);
  uint32_t cur = 0U;
  memcpy(&cur, n + 0x0c, 4);
  uint32_t* ent = nullptr;
  while (cur != 0U) {
    uint32_t* e = cl_ptr32_decode<uint32_t>(cur);
    if (e[1] == child_tok) {
      ent = e;
      break;
    }
    cur = e[0];
  }
  if (!ent) return; // 0x5448cc: cmp %ecx,%edi; je 0x544984
  uint8_t* obj = cl_ptr32_decode<uint8_t>(ent[1]);
  const uint32_t node_tok = cl_ptr32_encode(node_ptr);
  switch (ent[2]) {
    case 1U:
      if (obj) {
        uint32_t zero = 0U;
        memcpy(obj + 4, &zero, 4);
        int32_t n104 = 0, n10c = 0;
        uint32_t a100_tok = 0U, a108_tok = 0U;
        memcpy(&a100_tok, obj + 0x100, 4);
        memcpy(&n104, obj + 0x104, 4);
        memcpy(&a108_tok, obj + 0x108, 4);
        memcpy(&n10c, obj + 0x10c, 4);
        uint32_t* a100 = cl_ptr32_decode<uint32_t>(a100_tok);
        for (int32_t i = 0; i < n104 && a100; ++i) {
          uint8_t* sub = cl_ptr32_decode<uint8_t>(a100[i]);
          if (sub && *reinterpret_cast<uint32_t*>(sub + 4) == node_tok) {
            CL_SceneNode_Attach(sub, nullptr);
          }
        }
        uint32_t* a108 = cl_ptr32_decode<uint32_t>(a108_tok);
        for (int32_t i = 0; i < n10c && a108; ++i) {
          uint32_t* pg = cl_ptr32_decode<uint32_t>(a108[i]);
          if (pg && pg[0] == node_tok) {
            CL_SceneNode_DetachChild(node_ptr, pg);
          }
        }
      }
      break;
    case 2U:
      if (obj) *reinterpret_cast<uint32_t*>(obj) = 0U;
      break;
    case 3U:
    case 4U:
      if (obj) *reinterpret_cast<uint32_t*>(obj + 4) = 0U;
      break;
    case 9U:
      if (obj) *reinterpret_cast<uint32_t*>(obj + 8) = 0U;
      break;
    default:
      break;
  }
  CL_List_Remove(reinterpret_cast<uint32_t*>(n + 0x0c), ent);
  free(ent);
}

// 0x00543720 FUN_00543720 (CL_SceneNode_UnlinkChildren)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_SceneNode_UnlinkChildren(void* node_ptr) {
  uint8_t* n = reinterpret_cast<uint8_t*>(node_ptr);
  uint32_t cur = 0U;
  memcpy(&cur, n + 0x08, 4);
  while (cur != 0U) {
    uint32_t* child = cl_ptr32_decode<uint32_t>(cur);
    const uint32_t nxt = child[0];
    CL_SceneNode_Attach(child, nullptr);
    cur = nxt;
  }
  uint32_t parent_tok = 0U;
  memcpy(&parent_tok, n + 0x04, 4);
  if (parent_tok == 0U) {
    CL_List_Remove(&CL_GLOBAL_VAR(uint32_t, g_SceneNodeRoot, 0x01b4ee18), node_ptr);
  } else {
    uint8_t* par = cl_ptr32_decode<uint8_t>(parent_tok);
    if (par) CL_List_Remove(reinterpret_cast<uint32_t*>(par + 0x08), node_ptr);
  }
}

// 0x005446c0 FUN_005446c0 (CL_SceneNode_FreeAttachments)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_SceneNode_FreeAttachments(void* node_ptr) {
  uint8_t* n = reinterpret_cast<uint8_t*>(node_ptr);
  for (;;) {
    uint32_t head_tok = 0U;
    memcpy(&head_tok, n + 0x0c, 4);
    if (head_tok == 0U) {
      uint32_t* p10 = reinterpret_cast<uint32_t*>(n + 0x10);
      if (*p10 != 0U) {
        CL_SceneObj_FreeTyped(p10, 7U, 1);
      }
      return;
    }
    uint32_t* ent = cl_ptr32_decode<uint32_t>(head_tok);
    uint32_t child_tok = ent[1];
    const uint32_t kind = ent[2];
    CL_SceneNode_DetachChild(node_ptr, cl_ptr32_decode<void>(child_tok));
    switch (kind) {
      case 1U: CL_SceneObj_FreeTyped(&child_tok, 1U, 1); break;
      case 2U: CL_SceneObj_FreeTyped(&child_tok, 2U, 1); break;
      case 3U: CL_SceneObj_FreeTyped(&child_tok, 3U, 1); break;
      case 4U: CL_SceneObj_FreeTyped(&child_tok, 4U, 1); break;
      case 9U: CL_SceneTex_Release(&child_tok); break;
      default: break;
    }
  }
}

// 0x00546970 FUN_00546970 (CL_SceneModel_Destroy)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_SceneModel_Destroy(void* model_ptr) {
  uint32_t* m = reinterpret_cast<uint32_t*>(model_ptr);
  CL_SceneModel_ReleaseAllBuffers(model_ptr);
  CL_SceneModel_FreeAllPrimArrays(model_ptr);
  auto free_typed_list = [](uint32_t arr_tok, int32_t cnt, uint32_t parent_off_words, uint32_t kind) {
    uint32_t* arr = cl_ptr32_decode<uint32_t>(arr_tok);
    for (int32_t i = 0; i < cnt && arr; ++i) {
      uint32_t item_tok = arr[i];
      if (item_tok != 0U) {
        uint32_t* item = cl_ptr32_decode<uint32_t>(item_tok);
        if (item && item[parent_off_words] != 0U) {
          CL_SceneNode_DetachChild(cl_ptr32_decode<void>(item[parent_off_words]), item);
        }
        if (kind == 9U) {
          CL_SceneTex_Release(&item_tok);
        } else {
          CL_SceneObj_FreeTyped(&item_tok, kind, 1);
        }
      }
    }
  };
  free_typed_list(m[0x42], static_cast<int32_t>(m[0x43]), 0U, 2U);
  free_typed_list(m[0x44], static_cast<int32_t>(m[0x45]), 1U, 3U);
  free_typed_list(m[0x46], static_cast<int32_t>(m[0x47]), 1U, 4U);
  free_typed_list(m[0x48], static_cast<int32_t>(m[0x49]), 2U, 9U);
  uint32_t* arr40 = cl_ptr32_decode<uint32_t>(m[0x40]);
  const int32_t cnt41 = static_cast<int32_t>(m[0x41]);
  for (int32_t i = 0; i < cnt41 && arr40; ++i) {
    uint32_t item_tok = arr40[i];
    CL_SceneObj_FreeTyped(&item_tok, 6U, 1);
  }
  const int free_slots[7] = { 0x40, 0x42, 0x44, 0x46, 0x48, 0x4a, 0x4c };
  for (int idx : free_slots) {
    if (m[idx] != 0U) {
      free(cl_ptr32_decode<void>(m[idx]));
      m[idx] = 0U;
    }
  }
}

// 0x00543570 FUN_00543570 (CL_SceneObj_FreeTyped)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_SceneObj_FreeTyped(uint32_t* slot32, uint32_t type_id, int32_t count) {
  if (*slot32 == 0U) return;
  void* obj = cl_ptr32_decode<void>(*slot32);
  switch (type_id) {
    case 1U: {
      uint32_t cur = CL_GLOBAL_VAR(uint32_t, g_SceneModelRoot, 0x01b4e610);
      while (cur != 0U) {
        uint32_t* sm = cl_ptr32_decode<uint32_t>(cur);
        CL_List_Remove(sm + 8, obj);
        cur = sm[0];
      }
      CL_SceneModel_Destroy(obj);
      CL_GLOBAL_VAR(uint32_t, g_SceneObjAllocBytes, 0x01b4eeac) -= static_cast<uint32_t>(count);
      free(obj);
      *slot32 = 0U;
      return;
    }
    case 2U:
      CL_NoOpLog();
      CL_GLOBAL_VAR(uint32_t, g_SceneAnimAllocBytes, 0x01b4eeb0) -= static_cast<uint32_t>(count);
      free(obj);
      *slot32 = 0U;
      return;
    case 3U:
      CL_List_Remove(&CL_GLOBAL_VAR(uint32_t, g_SceneLightRoot, 0x01b4e4e4), obj);
      CL_NoOpLog();
      free(obj);
      *slot32 = 0U;
      return;
    case 4U: {
      uint32_t& cam_root = CL_GLOBAL_VAR(uint32_t, g_SceneCamRoot, 0x01b4e57c);
      CL_List_Remove(&cam_root, obj);
      if (*reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 0x10) != 0U && cam_root != 0U) {
        uint8_t* next_cam = cl_ptr32_decode<uint8_t>(cam_root);
        if (next_cam) *reinterpret_cast<uint32_t*>(next_cam + 0x10) = 1U;
      }
      CL_NoOpLog();
      break;
    }
    case 5U:
      CL_List_Remove(&CL_GLOBAL_VAR(uint32_t, g_SceneModelRoot, 0x01b4e610), obj);
      CL_StageModel_Destroy(obj);
      free(obj);
      *slot32 = 0U;
      return;
    case 6U:
      CL_SceneNode_UnlinkChildren(obj);
      CL_SceneNode_FreeAttachments(obj);
      CL_GLOBAL_VAR(uint32_t, g_SceneNodeAllocBytes, 0x01b4eeb4) -= static_cast<uint32_t>(count);
      free(obj);
      *slot32 = 0U;
      return;
    case 7U:
      CL_NoOpLog();
      break;
    default:
      break;
  }
  free(obj);
  *slot32 = 0U;
}

// 0x004ec980 FUN_004ec980 (CL_Actor_ReleaseRenderHandles)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Actor_ReleaseRenderHandles(void* actor_sub) {
  uint32_t* p = reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(actor_sub) + 0x6e4);
  for (int32_t i = 0; i < 4; ++i) {
    if (p[i] != 0U) {
      CL_SceneObj_FreeTyped(&p[i], 5U, 1);
    }
    p[i + 4] = 0U;
    if (p[i + 8] != 0U) {
      CL_SceneObj_FreeTyped(&p[i + 8], 6U, 1);
    }
  }
  return 1U;
}

} // namespace cl_decomp
