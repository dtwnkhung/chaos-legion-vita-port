#include "cl_types.h"
#include "cl_globals.h"
#include "cl_platform.h"
#include <stdlib.h>
#include <string.h>

namespace cl_decomp {

extern "C" void CL_CDECL CL_EnvTex_FreeHandle(void);
extern "C" void CL_CDECL CL_StageItems_ReleaseCpcCache(void);
extern "C" void CL_CDECL CL_StageItems_ReleaseTexCache(void);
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
  for (int32_t i = 0; i < 4999; ++i) {
    if (cl_globals::g_VfsNodePool[i].buf == 0) {
      return &cl_globals::g_VfsNodePool[i];
    }
  }
  return nullptr;
#endif
}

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
      free(reinterpret_cast<void*>(node->buf));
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

// 0x004ef470 FUN_004ef470 (CL_VfsPool_InitAll)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_VfsPool_InitAll(void) {
  CL_VfsAux_Reset();
  for (int32_t i = 0; i < 3; ++i) {
    CL_VfsPool_FreeList(i);
  }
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
  if (size == 0 || list_idx < 0 || list_idx >= 4) {
    return nullptr;
  }
#if defined(CL_WIN32_HOOK)
  void* mem = CL_ORIG_CALL(void*, CL_CDECL, cl_malloc, 0x0057d6c8, uint32_t)(size);
  memset(mem, 0, size);
  uint32_t* node = reinterpret_cast<uint32_t*>(CL_VfsPool_AllocNode());
  if (node != nullptr) { /* 0x4ef572: test %eax,%eax; je 0x4ef5a0 */
    uintptr_t* heads = reinterpret_cast<uintptr_t*>(0x00a69520);
    node[0] = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(mem));
    node[1] = static_cast<uint32_t>(heads[list_idx]);
    heads[list_idx] = reinterpret_cast<uintptr_t>(node);
  }
  return mem;
#else
  void* mem = calloc(1, size);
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
  if (!ptr) { /* 0x4ef5b5: test %esi,%esi; je 0x4ef628 */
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
  free(ptr);
  auto* prev = reinterpret_cast<cl_globals::CLVfsPoolNode*>(cl_globals::g_VfsListHeads[list_idx]);
  if (!prev) { /* 0x4ef5cd: test %edx,%edx; je 0x4ef628 */
    return;
  }
  auto* next = reinterpret_cast<cl_globals::CLVfsPoolNode*>(prev->next);
  if (prev->buf == target) {
    prev->buf = 0;
    if (next) {
      cl_globals::g_VfsListHeads[list_idx] = reinterpret_cast<uintptr_t>(next);
    }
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
