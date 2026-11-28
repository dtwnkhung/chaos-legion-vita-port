#include "cl_types.h"
#include "cl_globals.h"
#include "cl_platform.h"
#include <string.h>

namespace cl_decomp {

namespace {

typedef void (CL_CDECL *PFN_TaskVoid)(void);

// helper: task slot descriptor base pointer accessor
inline uint8_t* task_slot_base(int32_t slot_idx) {
  return CL_GLOBAL_PTR(uint8_t, g_TaskSlots, 0x00632000) + slot_idx * 0x3c;
}

// helper: compute task slot index from slot pointer
inline int32_t slot_index_from_ptr(const void* slot_ptr) {
  const uint8_t* base = CL_GLOBAL_PTR(uint8_t, g_TaskSlots, 0x00632000);
  const ptrdiff_t diff = reinterpret_cast<const uint8_t*>(slot_ptr) - base;
  return static_cast<int32_t>(diff / 0x3c);
}

// helper: active task pointer global reader
inline uintptr_t get_current_task_ptr() {
#if defined(CL_WIN32_HOOK)
  return *reinterpret_cast<const uint32_t*>(0x00ad99f4);
#else
  return cl_globals::g_CurrentTaskPtr;
#endif
}

// helper: active task pointer global writer
inline void set_current_task_ptr(uint8_t* slot) {
#if defined(CL_WIN32_HOOK)
  *reinterpret_cast<uint32_t*>(0x00ad99f4) = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(slot));
#else
  cl_globals::g_CurrentTaskPtr = reinterpret_cast<uintptr_t>(slot);
#endif
}

// helper: portable task callback slot reader (+0x04/+0x30/+0x34/+0x38)
inline uintptr_t get_slot_fn(uint8_t* slot, uint32_t byte_off) {
#if defined(CL_WIN32_HOOK) || defined(CL_VITA) || UINTPTR_MAX == 0xffffffffU
  return *reinterpret_cast<const uint32_t*>(slot + byte_off);
#else
  const int32_t idx = slot_index_from_ptr(slot);
  if (idx >= 0 && idx < 3) {
    if (byte_off == 0x04) return cl_globals::g_TaskSlotFns[idx * 4 + 0];
    if (byte_off == 0x30) return cl_globals::g_TaskSlotFns[idx * 4 + 1];
    if (byte_off == 0x34) return cl_globals::g_TaskSlotFns[idx * 4 + 2];
    if (byte_off == 0x38) return cl_globals::g_TaskSlotFns[idx * 4 + 3];
  }
  return 0;
#endif
}

// helper: portable task callback slot writer (+0x04/+0x30/+0x34/+0x38)
inline void set_slot_fn(uint8_t* slot, uint32_t byte_off, uintptr_t fn) {
#if defined(CL_WIN32_HOOK) || defined(CL_VITA) || UINTPTR_MAX == 0xffffffffU
  *reinterpret_cast<uint32_t*>(slot + byte_off) = static_cast<uint32_t>(fn);
#else
  const int32_t idx = slot_index_from_ptr(slot);
  if (idx >= 0 && idx < 3) {
    if (byte_off == 0x04) cl_globals::g_TaskSlotFns[idx * 4 + 0] = fn;
    else if (byte_off == 0x30) cl_globals::g_TaskSlotFns[idx * 4 + 1] = fn;
    else if (byte_off == 0x34) cl_globals::g_TaskSlotFns[idx * 4 + 2] = fn;
    else if (byte_off == 0x38) cl_globals::g_TaskSlotFns[idx * 4 + 3] = fn;
  }
  *reinterpret_cast<uint32_t*>(slot + byte_off) = static_cast<uint32_t>(fn != 0 ? 1U : 0U);
#endif
}

} // namespace

// 0x0042b680 FUN_0042b680 (CL_TaskSys_ResetAll)
// @verified: emu_ab, wine_hook, host_test
// @vita: yes
extern "C" void CL_CDECL CL_TaskSys_ResetAll(void) {
  for (int32_t i = 0; i < 3; ++i) {
    uint8_t* slot = task_slot_base(i);
    *reinterpret_cast<int16_t*>(slot + 0x2a) = static_cast<int16_t>(i);
    *reinterpret_cast<int16_t*>(slot + 0x00) = 0;
    for (int32_t j = 0; j < 8; ++j) {
      *reinterpret_cast<int16_t*>(slot + 0x08 + j * 2) = 0;
      *reinterpret_cast<int16_t*>(slot + 0x18 + j * 2) = 0;
    }
    set_slot_fn(slot, 0x04, 0);
    set_slot_fn(slot, 0x30, 0);
    set_slot_fn(slot, 0x34, 0);
    set_slot_fn(slot, 0x38, 0);
  }
}

// 0x0042b6c0 FUN_0042b6c0 (CL_TaskSys_DestroyAll)
// @verified: emu_ab, wine_hook, host_test
// @vita: yes
extern "C" void CL_CDECL CL_TaskSys_DestroyAll(void) {
  for (int32_t i = 0; i < 3; ++i) {
    uint8_t* slot = task_slot_base(i);
    uintptr_t prev_exit = get_slot_fn(slot, 0x38);
    if (prev_exit != 0) {
      reinterpret_cast<PFN_TaskVoid>(prev_exit)();
    }
    uintptr_t enter_fn = get_slot_fn(slot, 0x30);
    uintptr_t exit_fn = get_slot_fn(slot, 0x34);
    if (enter_fn == 0 && exit_fn != 0) {
      reinterpret_cast<PFN_TaskVoid>(exit_fn)();
    }
    set_slot_fn(slot, 0x04, 0);
    set_slot_fn(slot, 0x30, 0);
    set_slot_fn(slot, 0x34, 0);
    set_slot_fn(slot, 0x38, 0);
    *reinterpret_cast<int16_t*>(slot + 0x00) = 0;
  }
}

// 0x0042b700 FUN_0042b700 (CL_TaskSys_DispatchReady)
// @verified: emu_ab, wine_hook, host_test
// @vita: yes
extern "C" void CL_CDECL CL_TaskSys_DispatchReady(void) {
  for (int32_t i = 0; i < 3; ++i) {
    uint8_t* slot = task_slot_base(i);
    set_current_task_ptr(slot);

    const int16_t state = *reinterpret_cast<int16_t*>(slot + 0x00);
    if (state == 3) {
      for (int32_t j = 0; j < 8; ++j) {
        *reinterpret_cast<int16_t*>(slot + 0x08 + j * 2) = 0;
        *reinterpret_cast<int16_t*>(slot + 0x18 + j * 2) = 0;
      }
    } else if (state != 2) {
      continue;
    }

    *reinterpret_cast<int16_t*>(slot + 0x00) = 4;

    uintptr_t prev_exit = get_slot_fn(slot, 0x38);
    if (prev_exit != 0) {
      reinterpret_cast<PFN_TaskVoid>(prev_exit)();
      uint8_t* cur = reinterpret_cast<uint8_t*>(get_current_task_ptr());
      set_slot_fn(cur, 0x38, 0);
    }

    uint8_t* cur = reinterpret_cast<uint8_t*>(get_current_task_ptr());
    uintptr_t enter_fn = get_slot_fn(cur, 0x30);
    if (enter_fn != 0) {
      reinterpret_cast<PFN_TaskVoid>(enter_fn)();
      cur = reinterpret_cast<uint8_t*>(get_current_task_ptr());
      set_slot_fn(cur, 0x30, 0);
    }

    cur = reinterpret_cast<uint8_t*>(get_current_task_ptr());
    uintptr_t tick_fn = get_slot_fn(cur, 0x04);
    if (tick_fn != 0) {
      reinterpret_cast<PFN_TaskVoid>(tick_fn)();
    }
  }
}

// 0x0042b7a0 FUN_0042b7a0 (CL_Task_StartSlot)
// @verified: emu_ab, wine_hook, host_test
// @vita: yes
extern "C" void CL_CDECL CL_Task_StartSlot(
    int32_t slot_idx, uintptr_t tick_fn, uintptr_t enter_fn, uintptr_t exit_fn) {
  uint8_t* slot = task_slot_base(slot_idx);
  for (int32_t j = 0; j < 8; ++j) {
    *reinterpret_cast<int16_t*>(slot + 0x08 + j * 2) = 0;
    *reinterpret_cast<int16_t*>(slot + 0x18 + j * 2) = 0;
  }
  if (*reinterpret_cast<int16_t*>(slot + 0x00) == 4) {
    set_slot_fn(slot, 0x38, get_slot_fn(slot, 0x34));
  }
  *reinterpret_cast<int16_t*>(slot + 0x00) = 2;
  set_slot_fn(slot, 0x04, tick_fn);
  set_slot_fn(slot, 0x30, enter_fn);
  set_slot_fn(slot, 0x34, exit_fn);
}

// 0x0042b810 FUN_0042b810 (CL_Task_Yield)
// @verified: emu_ab, wine_hook, host_test
// @vita: yes
extern "C" void CL_CDECL CL_Task_Yield(int16_t delay_frames) {
  uint8_t* cur = reinterpret_cast<uint8_t*>(get_current_task_ptr());
  if (cur && *reinterpret_cast<int16_t*>(cur + 0x00) != 3) {
    *reinterpret_cast<int16_t*>(cur + 0x00) = 1;
    *reinterpret_cast<int16_t*>(cur + 0x02) = delay_frames;
  }
}

// 0x0042b830 FUN_0042b830 (CL_Task_YieldSwitch)
// @verified: emu_ab, wine_hook, host_test
// @vita: yes
extern "C" void CL_CDECL CL_Task_YieldSwitch(
    uintptr_t tick_fn, uintptr_t enter_fn, uintptr_t exit_fn) {
  uint8_t* cur = reinterpret_cast<uint8_t*>(get_current_task_ptr());
  if (*reinterpret_cast<int16_t*>(cur + 0x00) == 4) {
    set_slot_fn(cur, 0x38, get_slot_fn(cur, 0x34));
  }
  *reinterpret_cast<int16_t*>(cur + 0x00) = 3;
  set_slot_fn(cur, 0x04, tick_fn);
  set_slot_fn(cur, 0x30, enter_fn);
  set_slot_fn(cur, 0x34, exit_fn);
}

// 0x004288e0 FUN_004288e0 (CL_TaskSys_TickTimers)
// @verified: emu_ab, wine_hook, host_test
// @vita: yes
extern "C" void CL_CDECL CL_TaskSys_TickTimers(void) {
  for (int32_t i = 0; i < 3; ++i) {
    uint8_t* slot = task_slot_base(i);
    if (*reinterpret_cast<int16_t*>(slot + 0x00) == 1) {
      int16_t* delay = reinterpret_cast<int16_t*>(slot + 0x02);
      *delay = static_cast<int16_t>(*delay - 1);
      if (*delay == 0) {
        *reinterpret_cast<int16_t*>(slot + 0x00) = 2;
      }
    }
  }
}

} // namespace cl_decomp
