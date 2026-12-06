#include "cl_port_guard.h"
#include "cl_types.h"
#include "cl_globals.h"
#include "cl_platform.h"
#include <stdlib.h>
#include <string.h>
#if defined(CL_VITA)
#include <psp2/kernel/clib.h>
#include <psp2/kernel/sysmem.h>
#endif
#ifdef CL_HOST_TEST
#include <stdio.h>
#include <unordered_map>
#endif

namespace cl_decomp {

extern "C" void CL_CDECL CL_EnvTex_FreeHandle(void);
extern "C" void CL_CDECL CL_StageItems_ReleaseCpcCache(void);
extern "C" void CL_CDECL CL_StageItems_ReleaseTexCache(void);
extern "C" void CL_CDECL CL_Sound_ReleaseStageBanks(void);
extern "C" void* CL_CDECL CL_Cpc_GetSlot(int32_t slot_id);
extern "C" void CL_CDECL CL_StageTex_ReleasePair(void* scene_node);
extern "C" void CL_CDECL CL_StageModel_ReleaseAllBuffers(void* stage_model);
extern "C" void CL_CDECL CL_SceneObj_FreeTyped(uint32_t* slot32, uint32_t type_id, int32_t count);
extern "C" uint32_t CL_CDECL CL_Actor_ReleaseRenderHandles(void* actor_sub);
extern "C" void CL_CDECL CL_VfsPool_Free(void* ptr, int32_t list_idx);

// 0x004eebf0 FUN_004eebf0 (CL_Cpc_ReleaseSlotModels)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Cpc_ReleaseSlotModels(int16_t slot_id) {
  uint8_t* slot = reinterpret_cast<uint8_t*>(CL_Cpc_GetSlot(static_cast<int32_t>(slot_id)));
  if (!slot) return 0U; /* 0x4eec06: test %ebp,%ebp; jne 0x4eec0d */
  uint32_t buf_tok = 0U;
  memcpy(&buf_tok, slot + 4, 4);
  if (buf_tok == 0U) return 0U;
  uint8_t* buf = cl_ptr32_decode<uint8_t>(buf_tok);
  if (buf) {
    uint32_t cnt = 0U;
    memcpy(&cnt, buf + 8, 4);
    uint32_t* arr = reinterpret_cast<uint32_t*>(slot + 0x110);
    for (uint32_t i = 0; i < cnt; ++i) {
      if (arr[i + 0x40] != 0U) {
        CL_SceneObj_FreeTyped(&arr[i + 0x40], 6U, 1);
      }
      if (arr[i] != 0U) {
        void* sm = cl_ptr32_decode<void>(arr[i]);
        CL_StageTex_ReleasePair(sm);
        CL_StageModel_ReleaseAllBuffers(sm);
        CL_SceneObj_FreeTyped(&arr[i], 5U, 1);
      }
    }
    CL_VfsPool_Free(buf, 0);
  }
  uint32_t zero = 0U;
  memcpy(slot + 4, &zero, 4);
  return 1U;
}

// 0x004eeca0 FUN_004eeca0 (CL_Cpc_ReleaseAllSlots)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Cpc_ReleaseAllSlots(void) {
  for (int32_t i = 0; i < 0x237; ++i) {
    CL_Cpc_ReleaseSlotModels(static_cast<int16_t>(i));
  }
}

// 0x004e3ac0 FUN_004e3ac0 (CL_StageGrid_ReleaseAll)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_StageGrid_ReleaseAll(void) {
  uintptr_t grid_raw = CL_GLOBAL_VAR(uintptr_t, g_StageSlotPtr, 0x00ad0404);
  if (grid_raw == 0U) return 1U;
  uint8_t* grid = reinterpret_cast<uint8_t*>(grid_raw);
  CL_Actor_ReleaseRenderHandles(grid + 0xa428);
  for (int32_t off = 0; off < 0xa000; off += 0xa0) {
    uint32_t* cell = reinterpret_cast<uint32_t*>(grid + off + 4);
    if (*cell != 0U) {
      void* p = cl_ptr32_decode<void>(*cell);
      CL_Actor_ReleaseRenderHandles(p);
      CL_VfsPool_Free(p, 0);
      *cell = 0U;
    }
    const uint8_t sub_cnt = grid[off + 4 + 0x50];
    for (uint8_t s = 0U; s < sub_cnt && s < 8U; ++s) {
      uint32_t* sub = cell + 1 + s;
      if (*sub != 0U) {
        void* sp = cl_ptr32_decode<void>(*sub);
        CL_Actor_ReleaseRenderHandles(sp);
        CL_VfsPool_Free(sp, 0);
        *sub = 0U;
      }
    }
  }
  return 1U;
}

// 0x004ef3a0 FUN_004ef3a0 (CL_VfsSlot_ResetAll)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_VfsSlot_ResetAll(void) {
#if defined(CL_WIN32_HOOK)
  memset(reinterpret_cast<void*>(0x00a69520), 0, 0x9c54U);
#else
  memset(cl_globals::g_VfsListHeads, 0, sizeof(cl_globals::g_VfsListHeads));
  memset(cl_globals::g_VfsNodePool, 0, sizeof(cl_globals::g_VfsNodePool));
#endif
}

// 0x004ef3d0 thunk_FUN_004ef3a0 (CL_ClearVfsEntries)
// @verified: emu_ab, wine_hook, host_test
// @vita: yes
extern "C" void CL_CDECL CL_ClearVfsEntries(void) {
  CL_VfsSlot_ResetAll();
}

// 0x004ef420 FUN_004ef420 (CL_VfsAux_Reset)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_VfsAux_Reset(void) {
  CL_Cpc_ReleaseAllSlots();
  CL_StageGrid_ReleaseAll();
  CL_StageItems_ReleaseCpcCache();
  CL_StageItems_ReleaseTexCache();
  CL_EnvTex_FreeHandle();
  CL_Sound_ReleaseStageBanks();
}

#if !defined(CL_WIN32_HOOK)
static int32_t g_vfs_node_alloc_hint = 0;
#endif

#if defined(CL_VITA)
// Big-allocation isolation arena (vita-port-skill runtime.md §4 & §12):
// Routing stage/CPC/asset allocations >= 256 KiB into a dedicated 48 MiB USER_RW mspace
// prevents large stage buffers from fragmenting the 144 MiB newlib heap over multi-chapter play.
namespace {
constexpr uint32_t kVitaVfsBigAllocThreshold = 256U * 1024U;
constexpr uint32_t kVitaVfsBigArenaBytes = 48U * 1024U * 1024U;

SceUID g_vfs_big_uid = -1;
uintptr_t g_vfs_big_base = 0U;
uintptr_t g_vfs_big_end = 0U;
SceClibMspace g_vfs_big_mspace = nullptr;
bool g_vfs_big_tried = false;
uint32_t g_vfs_big_allocs = 0U;
uint32_t g_vfs_big_frees = 0U;
uint32_t g_vfs_big_fallbacks = 0U;

void ensure_vfs_big_arena() {
  if (g_vfs_big_tried) return;
  g_vfs_big_tried = true;
  SceUID uid = sceKernelAllocMemBlock("cl_vfs_bigalloc", SCE_KERNEL_MEMBLOCK_TYPE_USER_RW,
                                      kVitaVfsBigArenaBytes, nullptr);
  if (uid < 0) {
    sceClibPrintf("[CL-VFS] bigalloc memblock (%u MiB) unavailable (rc=0x%08x); using newlib heap\n",
                  static_cast<unsigned>(kVitaVfsBigArenaBytes >> 20), static_cast<unsigned>(uid));
    return;
  }
  void* base = nullptr;
  if (sceKernelGetMemBlockBase(uid, &base) < 0 || !base) {
    sceKernelFreeMemBlock(uid);
    return;
  }
  SceClibMspace ms = sceClibMspaceCreate(base, kVitaVfsBigArenaBytes);
  if (!ms) {
    sceKernelFreeMemBlock(uid);
    return;
  }
  g_vfs_big_uid = uid;
  g_vfs_big_base = reinterpret_cast<uintptr_t>(base);
  g_vfs_big_end = g_vfs_big_base + kVitaVfsBigArenaBytes;
  g_vfs_big_mspace = ms;
  sceClibPrintf("[CL-VFS] bigalloc arena ready: %u MiB @ 0x%08x (threshold=%u KiB)\n",
                static_cast<unsigned>(kVitaVfsBigArenaBytes >> 20),
                static_cast<unsigned>(g_vfs_big_base),
                static_cast<unsigned>(kVitaVfsBigAllocThreshold >> 10));
}

inline void* vfs_alloc_zeroed(uint32_t size) {
  if (size >= kVitaVfsBigAllocThreshold) {
    ensure_vfs_big_arena();
    if (g_vfs_big_mspace) {
      void* p = sceClibMspaceCalloc(g_vfs_big_mspace, 1U, size);
      if (p) {
        ++g_vfs_big_allocs;
        return p;
      }
      ++g_vfs_big_fallbacks;
    }
  }
  return calloc(1, size);
}

inline void vfs_free_raw(void* ptr) {
  if (!ptr) return;
  const uintptr_t addr = reinterpret_cast<uintptr_t>(ptr);
  if (g_vfs_big_mspace && addr >= g_vfs_big_base && addr < g_vfs_big_end) {
    sceClibMspaceFree(g_vfs_big_mspace, ptr);
    ++g_vfs_big_frees;
    return;
  }
  free(ptr);
}
} // namespace

void cl_vita_vfs_bigalloc_init(void) {
  ensure_vfs_big_arena();
}

void cl_vita_vfs_bigalloc_log_stats(void) {
  if (!g_vfs_big_mspace) return;
  SceClibMspaceStats st{};
  sceClibMspaceMallocStatsFast(g_vfs_big_mspace, &st);
  sceClibPrintf("[CL-VFS] bigalloc stats: used=%u KiB peak=%u KiB cap=%u KiB allocs=%u frees=%u live=%d fallbacks=%u\n",
                static_cast<unsigned>(st.current_in_use >> 10),
                static_cast<unsigned>(st.peak_in_use >> 10),
                static_cast<unsigned>(st.capacity >> 10),
                static_cast<unsigned>(g_vfs_big_allocs),
                static_cast<unsigned>(g_vfs_big_frees),
                static_cast<int>(g_vfs_big_allocs) - static_cast<int>(g_vfs_big_frees),
                static_cast<unsigned>(g_vfs_big_fallbacks));
}
#endif

extern "C" void CL_CDECL CL_VfsPool_FreeRaw(void* ptr) {
  if (!ptr) return;
#if defined(CL_WIN32_HOOK)
  CL_ORIG_CALL(void, CL_CDECL, cl_free, 0x0057d6c2, void*)(ptr);
#elif defined(CL_VITA)
  vfs_free_raw(ptr);
#else
  free(ptr);
#endif
}

// 0x004ef450 FUN_004ef450 (CL_VfsPool_AllocNode)
// @verified: emu_ab
// @vita: yes
extern "C" void* CL_CDECL CL_VfsPool_AllocNode(void) {
#if defined(CL_WIN32_HOOK)
  uint32_t* node = reinterpret_cast<uint32_t*>(0x00a69530);
  for (int32_t i = 0; i < 4999; ++i) {
    if (node[0] == 0) {
      return node;
    }
    node += 2;
  }
  return nullptr;
#else
  for (int32_t n = 0; n < 4999; ++n) {
    const int32_t idx = (g_vfs_node_alloc_hint + n) % 4999;
    if (cl_globals::g_VfsNodePool[idx].buf == 0) {
      g_vfs_node_alloc_hint = (idx + 1) % 4999;
      return &cl_globals::g_VfsNodePool[idx];
    }
  }
  return nullptr;
#endif
}

#ifdef CL_HOST_TEST
namespace {
struct HostVfsTrackRec {
  uint32_t size;
  int32_t bucket;
};
struct HostVfsBucketStats {
  uint64_t alloc_cnt = 0;
  uint64_t free_cnt = 0;
  uint64_t live_bytes = 0;
};
std::unordered_map<uintptr_t, HostVfsTrackRec>& host_vfs_live_map() {
  static std::unordered_map<uintptr_t, HostVfsTrackRec> m;
  return m;
}
HostVfsBucketStats g_host_vfs_stats[4];
} // namespace

extern "C" void CL_CDECL CL_VfsPool_TrackHostAlloc(void* ptr, uint32_t size, int32_t bucket) {
  if (!ptr || bucket < 0 || bucket >= 4) return;
  auto& m = host_vfs_live_map();
  const uintptr_t k = reinterpret_cast<uintptr_t>(ptr);
  m[k] = { size, bucket };
  g_host_vfs_stats[bucket].alloc_cnt++;
  g_host_vfs_stats[bucket].live_bytes += size;
}

extern "C" void CL_CDECL CL_VfsPool_TrackHostFree(void* ptr, int32_t bucket) {
  if (!ptr || bucket < 0 || bucket >= 4) return;
  auto& m = host_vfs_live_map();
  const uintptr_t k = reinterpret_cast<uintptr_t>(ptr);
  auto it = m.find(k);
  if (it != m.end()) {
    const int32_t b = it->second.bucket;
    if (b >= 0 && b < 4) {
      g_host_vfs_stats[b].free_cnt++;
      if (g_host_vfs_stats[b].live_bytes >= it->second.size) {
        g_host_vfs_stats[b].live_bytes -= it->second.size;
      } else {
        g_host_vfs_stats[b].live_bytes = 0;
      }
    }
    m.erase(it);
  }
}

extern "C" void CL_CDECL CL_VfsPool_ResetHostStats(void) {
  host_vfs_live_map().clear();
  memset(g_host_vfs_stats, 0, sizeof(g_host_vfs_stats));
}

extern "C" void CL_CDECL CL_VfsPool_GetHostStats(
    int32_t bucket, uint64_t* out_allocs, uint64_t* out_frees, uint64_t* out_live_bytes) {
  if (bucket < 0 || bucket >= 4) return;
  if (out_allocs) *out_allocs = g_host_vfs_stats[bucket].alloc_cnt;
  if (out_frees) *out_frees = g_host_vfs_stats[bucket].free_cnt;
  if (out_live_bytes) *out_live_bytes = g_host_vfs_stats[bucket].live_bytes;
}

extern "C" void CL_CDECL CL_VfsPool_DumpHostLiveSizes(int32_t bucket) {
  std::unordered_map<uint32_t, uint32_t> by_sz;
  for (const auto& kv : host_vfs_live_map()) {
    if (kv.second.bucket == bucket) {
      by_sz[kv.second.size]++;
    }
  }
  for (const auto& kv : by_sz) {
    if (kv.second >= 2U || kv.first >= 4096U) {
      fprintf(stderr, "  [VFS-LIVE b=%d] size=0x%x (%u B) count=%u total=%u B\n",
              bucket, kv.first, kv.first, kv.second, kv.first * kv.second);
    }
  }
}
#endif

// 0x004ef4d0 FUN_004ef4d0 (CL_VfsPool_FreeList)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_VfsPool_FreeList(int32_t list_idx) {
  if (list_idx < 0 || list_idx >= 4) {
    return;
  }
#if defined(CL_WIN32_HOOK)
  uintptr_t* heads = reinterpret_cast<uintptr_t*>(0x00a69520);
  uint32_t* node = reinterpret_cast<uint32_t*>(heads[list_idx]);
  if (node == nullptr) { /* 0x4ef4e6: test %esi,%esi; je 0x4ef526 */
    return;
  }
  if (list_idx == 1) {
    CL_ORIG_CALL(void, CL_CDECL, f_5082d0, 0x005082d0, void)();
  }
  while (true) {
    if (node[0] != 0) {
      CL_ORIG_CALL(void, CL_CDECL, cl_free, 0x0057d6c2, void*)(reinterpret_cast<void*>(node[0]));
      node[0] = 0;
    }
    uint32_t* nxt = reinterpret_cast<uint32_t*>(node[1]);
    if (nxt == nullptr) { /* 0x4ef50c: test %eax,%eax; je 0x4ef51b */
      break;
    }
    node[1] = 0;
    node = nxt;
  }
  heads[list_idx] = 0;
#else
  cl_globals::CLVfsPoolNode* node =
      reinterpret_cast<cl_globals::CLVfsPoolNode*>(cl_globals::g_VfsListHeads[list_idx]);
  if (node == nullptr) { /* 0x4ef4e6: test %esi,%esi; je 0x4ef526 */
    return;
  }
  if (list_idx == 1) {
    CL_StageItems_ReleaseCpcCache();
  }
  while (true) {
    if (node->buf != 0) {
#ifdef CL_HOST_TEST
      CL_VfsPool_TrackHostFree(reinterpret_cast<void*>(node->buf), list_idx);
#endif
#if defined(CL_VITA)
      vfs_free_raw(reinterpret_cast<void*>(node->buf));
#else
      free(reinterpret_cast<void*>(node->buf));
#endif
      node->buf = 0;
    }
    cl_globals::CLVfsPoolNode* nxt = reinterpret_cast<cl_globals::CLVfsPoolNode*>(node->next);
    if (nxt == nullptr) { /* 0x4ef50c: test %eax,%eax; je 0x4ef51b */
      break;
    }
    node->next = 0;
    node = nxt;
  }
  cl_globals::g_VfsListHeads[list_idx] = 0;
#endif
}

// 0x004ef4c0 FUN_004ef4c0
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_VfsPool_ReleaseSlot(int32_t list_idx) {
  CL_VfsPool_FreeList(list_idx);
}

#if defined(CL_VITA)
extern void cl_plat_on_stage_cleanup(void);
#endif

// 0x004ef470 FUN_004ef470 (CL_VfsPool_InitAll)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_VfsPool_InitAll(void) {
  CL_VfsAux_Reset();
  for (int32_t i = 0; i < 3; ++i) {
    CL_VfsPool_FreeList(i);
  }
#if !defined(CL_WIN32_HOOK)
  g_vfs_node_alloc_hint = 0;
#endif
#if defined(CL_VITA)
  cl_plat_on_stage_cleanup();
#endif
}

extern "C" void CL_CDECL CL_Vfs_ShutdownAll(void);

// 0x004ef440 FUN_004ef440 (CL_VfsPool_FreeAllNodes)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_VfsPool_FreeAllNodes(void) {
  CL_Vfs_ShutdownAll();
}

// 0x004ef540 FUN_004ef540 (CL_VfsPool_Alloc)
// @verified: emu_ab
// @vita: yes
extern "C" void* CL_CDECL CL_VfsPool_Alloc(uint32_t size, int32_t list_idx) {
  if (size == 0) {
    return nullptr;
  }
  if (CL_PORT_GUARD(list_idx < 0 || list_idx >= 4, "VFS allocation bucket outside port storage")) return nullptr;
#if defined(CL_WIN32_HOOK)
  void* mem = CL_ORIG_CALL(void*, CL_CDECL, cl_malloc, 0x0057d516, uint32_t)(size);
  memset(mem, 0, size); // 0x004ef564/0x004ef56b: rep stosd / rep stosb
  uint32_t* node = reinterpret_cast<uint32_t*>(CL_VfsPool_AllocNode());
  if (node != nullptr) { /* 0x4ef572: test %eax,%eax; je 0x4ef5a0 */
    uintptr_t* heads = reinterpret_cast<uintptr_t*>(0x00a69520);
    node[0] = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(mem));
    node[1] = static_cast<uint32_t>(heads[list_idx]);
    heads[list_idx] = reinterpret_cast<uintptr_t>(node);
  }
  return mem;
#else
#if defined(CL_VITA)
  void* mem = vfs_alloc_zeroed(size);
#else
  void* mem = calloc(1, size);
#endif
  if (!mem) {
    return nullptr;
  }
#ifdef CL_HOST_TEST
  CL_VfsPool_TrackHostAlloc(mem, size, list_idx);
#endif
  auto* node = reinterpret_cast<cl_globals::CLVfsPoolNode*>(CL_VfsPool_AllocNode());
  if (node != nullptr) { /* 0x4ef572: test %eax,%eax; je 0x4ef5a0 */
    node->buf = reinterpret_cast<uintptr_t>(mem);
    node->next = cl_globals::g_VfsListHeads[list_idx];
    cl_globals::g_VfsListHeads[list_idx] = reinterpret_cast<uintptr_t>(node);
  }
  return mem;
#endif
}

// 0x004ef5b0 FUN_004ef5b0 (CL_VfsPool_Free)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_VfsPool_Free(void* ptr, int32_t list_idx) {
  if (!ptr || list_idx < 0 || list_idx >= 4) { /* 0x4ef5b5: test %esi,%esi; je 0x4ef628 */
    return;
  }
  const uintptr_t target = reinterpret_cast<uintptr_t>(ptr);
#if defined(CL_WIN32_HOOK)
  CL_ORIG_CALL(void, CL_CDECL, cl_free, 0x0057d6c2, void*)(ptr);
  uint32_t* heads = reinterpret_cast<uint32_t*>(0x00a69520);
  uint32_t* prev = reinterpret_cast<uint32_t*>(heads[list_idx]);
  if (!prev) { /* 0x4ef5cd: test %edx,%edx; je 0x4ef628 */
    return;
  }
  uint32_t* next = reinterpret_cast<uint32_t*>(prev[1]);
  if (prev[0] == static_cast<uint32_t>(target)) {
    prev[0] = 0;
    if (next) {
      heads[list_idx] = reinterpret_cast<uintptr_t>(next);
    }
    prev[1] = 0;
    return;
  }
  while (next && next[0] != static_cast<uint32_t>(target)) {
    uint32_t* nn = reinterpret_cast<uint32_t*>(next[1]);
    if (!nn || nn == next) { /* 0x4ef601: test %ecx,%ecx; je 0x4ef628 */
      return;
    }
    prev = next;
    next = nn;
  }
  if (next && next[0] == static_cast<uint32_t>(target)) {
    next[0] = 0;
    if (next[1] != 0) {
      prev[1] = next[1];
      next[1] = 0;
    }
  }
#else
#ifdef CL_HOST_TEST
  CL_VfsPool_TrackHostFree(ptr, list_idx);
#endif
#if defined(CL_VITA)
  vfs_free_raw(ptr);
#else
  free(ptr);
#endif
  auto* prev = reinterpret_cast<cl_globals::CLVfsPoolNode*>(cl_globals::g_VfsListHeads[list_idx]);
  if (!prev) { /* 0x4ef5cd: test %edx,%edx; je 0x4ef628 */
    return;
  }
  auto* next = reinterpret_cast<cl_globals::CLVfsPoolNode*>(prev->next);
  if (prev->buf == target) {
    prev->buf = 0;
    cl_globals::g_VfsListHeads[list_idx] = reinterpret_cast<uintptr_t>(next);
    prev->next = 0;
    return;
  }
  while (next && next->buf != target) {
    auto* nn = reinterpret_cast<cl_globals::CLVfsPoolNode*>(next->next);
    if (!nn || nn == next) { /* 0x4ef601: test %ecx,%ecx; je 0x4ef628 */
      return;
    }
    prev = next;
    next = nn;
  }
  if (next && next->buf == target) {
    next->buf = 0;
    if (next->next != 0) {
      prev->next = next->next;
      next->next = 0;
    }
  }
#endif
}

} // namespace cl_decomp
