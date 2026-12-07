#include "cl_types.h"
#include "cl_globals.h"
#include "cl_platform.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#if defined(CL_WIN32_HOOK)
#include <windows.h>
#endif

namespace cl_decomp {

extern "C" uint32_t CL_CDECL CL_GetFileSize(const char* path);
extern "C" void     CL_CDECL CL_SetStartupError(const char* title, const char* msg);
extern "C" int32_t  CL_CDECL CL_BeginFrameD3D(void);
extern "C" int32_t  CL_CDECL CL_EndFrameD3D(void);
extern "C" void     CL_CDECL CL_PadSys_Init(void);
extern "C" int32_t  CL_CDECL CL_Pad_StateMachine(void* pad_ptr);
extern "C" void     CL_CDECL CL_TaskSys_ResetAll(void);
extern "C" void     CL_CDECL CL_TaskSys_DestroyAll(void);
extern "C" void     CL_CDECL CL_TaskSys_DispatchReady(void);
extern "C" void     CL_CDECL CL_Task_StartSlot(int32_t slot_idx, uintptr_t tick_fn, uintptr_t enter_fn, uintptr_t exit_fn);
extern "C" void     CL_CDECL CL_TaskSys_TickTimers(void);
extern "C" uint32_t CL_CDECL CL_Pad_VblankUpdate(void);
extern "C" void     CL_CDECL CL_ClearVfsEntries(void);
extern "C" void     CL_CDECL CL_BootTask(void);
extern "C" void     CL_CDECL CL_Font_ReleaseAll(void);
extern "C" void     CL_CDECL CL_NowLoading_FreeTex(void);
extern "C" void*    CL_CDECL CL_Mem_AllocZeroBucket3(uint32_t size); // 0x004ef530

namespace {

// helper: draw queue 0 slot accessor
inline uint8_t* get_draw_q0(int32_t buf_idx, int32_t q_idx) {
  return reinterpret_cast<uint8_t*>(
      CL_GLOBAL_PTR(uint32_t, g_DrawQueue0, 0x00a63638) + (q_idx + buf_idx * 5) * 4);
}
// helper: draw queue 1 slot accessor
inline uint8_t* get_draw_q1(int32_t buf_idx, int32_t flag) {
  return reinterpret_cast<uint8_t*>(
      CL_GLOBAL_PTR(uint32_t, g_DrawQueue1, 0x00a636d8) + ((flag != 0 ? 1 : 0) + buf_idx * 2) * 4);
}
// helper: draw queue 2 slot accessor
inline uint8_t* get_draw_q2(int32_t buf_idx, int32_t flag) {
  return reinterpret_cast<uint8_t*>(
      CL_GLOBAL_PTR(uint32_t, g_DrawQueue2, 0x00a63718) + ((flag != 0 ? 1 : 0) + buf_idx * 2) * 4);
}

// helper: portable draw queue backing buffer reader
inline uint32_t* get_queue_backing_ptr(uint32_t* q_entry, int32_t q_slot_0_to_9) {
#if defined(CL_WIN32_HOOK)
  (void)q_slot_0_to_9;
  return reinterpret_cast<uint32_t*>(static_cast<uintptr_t>(q_entry[3]));
#else
  (void)q_entry;
  return reinterpret_cast<uint32_t*>(cl_globals::g_DrawQueuePtrs[q_slot_0_to_9]);
#endif
}

// helper: portable draw queue backing buffer writer
inline void set_queue_backing_ptr(uint32_t* q_entry, int32_t q_slot_0_to_9, void* ptr) {
#if defined(CL_WIN32_HOOK)
  (void)q_slot_0_to_9;
  q_entry[3] = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(ptr));
#else
  cl_globals::g_DrawQueuePtrs[q_slot_0_to_9] = reinterpret_cast<uintptr_t>(ptr);
  q_entry[3] = static_cast<uint32_t>(ptr != nullptr ? 1U : 0U);
#endif
}

} // namespace

// 0x00405ba0 FUN_00405ba0 (CL_NoOpLog)
// @verified: emu_ab, wine_hook, host_test
// @vita: yes
extern "C" void CL_CDECL CL_NoOpLog(void) {
}

// 0x00403930 FUN_00403930 (CL_ClearTransientFlags)
// @verified: emu_ab, wine_hook, host_test
// @vita: yes
extern "C" void CL_CDECL CL_ClearTransientFlags(void) {
  CL_GLOBAL_VAR(uint32_t, g_PadUiTrigCur, 0x00632104) &= 0xff000000U;
  CL_GLOBAL_VAR(uint8_t, g_TransientFlag1, 0x00632105) = 0;
  CL_GLOBAL_VAR(uint8_t, g_TransientFlag2, 0x00632106) = 0;
}

// 0x00403760 FUN_00403760 (CL_PostTickCopyAndClear)
// @verified: emu_ab, wine_hook, host_test
// @vita: yes
extern "C" void CL_CDECL CL_PostTickCopyAndClear(void) {
  uint32_t* dst = CL_GLOBAL_PTR(uint32_t, g_TransientCopyDst, 0x00632108);
  dst[0] = CL_GLOBAL_VAR(uint32_t, g_PadUiAxisCur, 0x006320f8);
  dst[1] = CL_GLOBAL_VAR(uint32_t, g_PadUiButtonCur, 0x006320fc);
  CL_ClearTransientFlags();
}

// 0x00419110 FUN_00419110 (CL_ToggleFrameBufferIdx)
// @verified: emu_ab, wine_hook, host_test
// @vita: yes
extern "C" void CL_CDECL CL_ToggleFrameBufferIdx(void) {
  CL_GLOBAL_VAR(uint32_t, g_GpuActiveBufIdx, 0x00ad9d30) ^= 1U;
}

// 0x004874f0 FUN_004874f0 (CL_RotateRenderSlotIndices)
// @verified: emu_ab, wine_hook, host_test
// @vita: yes
extern "C" void CL_CDECL CL_RotateRenderSlotIndices(void) {
  uint32_t tmp = CL_GLOBAL_VAR(uint32_t, g_SlotRotateA, 0x00696e3c);
  CL_GLOBAL_VAR(uint32_t, g_SlotRotateA, 0x00696e3c) = CL_GLOBAL_VAR(uint32_t, g_SlotRotateB, 0x0069ce44);
  CL_GLOBAL_VAR(uint32_t, g_SlotRotateB, 0x0069ce44) = CL_GLOBAL_VAR(uint32_t, g_SlotRotateC, 0x0069ce40);
  CL_GLOBAL_VAR(uint32_t, g_SlotRotateC, 0x0069ce40) = tmp;
}

// 0x004e8f00 FUN_004e8f00 (CL_GetDrawQueue0)
// @verified: emu_ab, wine_hook, host_test
// @vita: yes
extern "C" uint32_t* CL_CDECL CL_GetDrawQueue0(int32_t buf_idx, int32_t q_idx) {
  return reinterpret_cast<uint32_t*>(get_draw_q0(buf_idx, q_idx));
}

// 0x004e8f20 FUN_004e8f20 (CL_GetDrawQueue1)
// @verified: emu_ab, wine_hook, host_test
// @vita: yes
extern "C" uint32_t* CL_CDECL CL_GetDrawQueue1(int32_t buf_idx, int32_t flag) {
  return reinterpret_cast<uint32_t*>(get_draw_q1(buf_idx, flag));
}

// 0x004e8f40 FUN_004e8f40 (CL_GetDrawQueue2)
// @verified: emu_ab, wine_hook, host_test
// @vita: yes
extern "C" uint32_t* CL_CDECL CL_GetDrawQueue2(int32_t buf_idx, int32_t flag) {
  return reinterpret_cast<uint32_t*>(get_draw_q2(buf_idx, flag));
}

// 0x004e7b40 FUN_004e7b40 (CL_DrawQueues_AllocAll)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_DrawQueues_AllocAll(void) {
  CL_GLOBAL_VAR(int32_t, g_DrawSlotTagB, 0x00a6375c) = -1;
  CL_GLOBAL_VAR(int32_t, g_DrawSlotTagA, 0x00a63758) = -3;
  for (int32_t b = 0; b < 2; ++b) {
    for (int32_t i = 0; i < 5; ++i) {
      uint32_t* q = reinterpret_cast<uint32_t*>(get_draw_q0(b, i));
      uint32_t* buf0 = reinterpret_cast<uint32_t*>(CL_Mem_AllocZeroBucket3(0x6000U));
      set_queue_backing_ptr(q, b * 5 + i, buf0);
      if (buf0) {
        buf0[0] = 0U;
        buf0[1] = 0U;
      }
      q[0] = 0U;
      q[1] = 0U;
    }
    for (int32_t i = 0; i < 2; ++i) {
      uint32_t* q1 = reinterpret_cast<uint32_t*>(get_draw_q1(b, i));
      void* buf1 = CL_Mem_AllocZeroBucket3(0x800U);
      q1[3] = cl_ptr32_encode(buf1);
      q1[0] = 0U;
      q1[1] = 0U;

      uint32_t* q2 = reinterpret_cast<uint32_t*>(get_draw_q2(b, i));
      void* buf2 = CL_Mem_AllocZeroBucket3(0x200U);
      q2[3] = cl_ptr32_encode(buf2);
      q2[0] = 0U;
      q2[1] = 0U;
    }
  }
  uint32_t* def_cmd = CL_GLOBAL_PTR(uint32_t, g_DrawDefaultCmd, 0x00a63760);
  def_cmd[0] = 0x80000002U;
  CL_GLOBAL_VAR(int32_t, g_DrawSlotTagB, 0x00a6375c) = -1;
}

// 0x0048c110 FUN_0048c110 (CL_ResetGpuSlotFlag)
// @verified: emu_ab, wine_hook, host_test
// @vita: yes
extern "C" void CL_CDECL CL_ResetGpuSlotFlag(void) {
  CL_GLOBAL_VAR(int32_t, g_GpuSlotFlag, 0x00934190) = 0;
}

// 0x004e8e80 FUN_004e8e80 (CL_ResetDrawQueuesBack)
// @verified: emu_ab, wine_hook, host_test
// @vita: yes
extern "C" uint32_t CL_CDECL CL_ResetDrawQueuesBack(void) {
  CL_ResetGpuSlotFlag();
  const int32_t back_buf = static_cast<int32_t>(CL_GLOBAL_VAR(uint32_t, g_GpuActiveBufIdx, 0x00ad9d30) ^ 1U);
  const uint32_t* def_cmd = CL_GLOBAL_PTR(uint32_t, g_DrawDefaultCmd, 0x00a63760);
  for (int32_t i = 0; i < 5; ++i) {
    uint32_t* q = CL_GetDrawQueue0(back_buf, i);
    uint32_t* backing = get_queue_backing_ptr(q, back_buf * 5 + i);
    uint32_t* dst = backing + (*q) * 4U;
    dst[0] = def_cmd[0];
    dst[1] = def_cmd[1];
    dst[2] = def_cmd[2];
    dst[3] = def_cmd[3];
    *q = *q + 1U;
  }
  CL_GLOBAL_VAR(int32_t, g_DrawSlotTagA, 0x00a63758) = -1;
  CL_NoOpLog();
  return 0;
}

// 0x0048bfa0 FUN_0048bfa0 (CL_SelectRenderCmdPtr)
// @verified: emu_ab, wine_hook, host_test
// @vita: yes
extern "C" void CL_CDECL CL_SelectRenderCmdPtr(void) {
  const uint32_t buf_idx = CL_GLOBAL_VAR(uint32_t, g_GpuActiveBufIdx, 0x00ad9d30);
  const uint32_t slot_idx = CL_GLOBAL_VAR(uint32_t, g_RenderQueueSlotIdx, 0x00934188);
  uint8_t* pool = CL_GLOBAL_PTR(uint8_t, g_RenderCmdPool, 0x007b4188);
  uintptr_t ptr = reinterpret_cast<uintptr_t>(pool + (buf_idx * 0xc000U + slot_idx) * 0x10U);
  CL_GLOBAL_VAR(uintptr_t, g_RenderCmdPtr, 0x007b4180) = ptr;
}

// 0x004e7c70 FUN_004e7c70 (CL_ClearDrawQueuesFront)
// @verified: emu_ab, wine_hook, host_test
// @vita: yes
extern "C" void CL_CDECL CL_ClearDrawQueuesFront(void) {
  const int32_t front_buf = static_cast<int32_t>(CL_GLOBAL_VAR(uint32_t, g_GpuActiveBufIdx, 0x00ad9d30));
  for (int32_t i = 0; i < 5; ++i) {
    uint32_t* q = CL_GetDrawQueue0(front_buf, i);
    uint32_t* backing = get_queue_backing_ptr(q, front_buf * 5 + i);
    backing[0] = 0;
    backing[1] = 0;
    q[0] = 0;
    q[1] = 0;
  }
  for (int32_t i = 0; i < 2; ++i) {
    uint32_t* q = CL_GetDrawQueue1(front_buf, i);
    q[0] = 0;
    q[1] = 0;
  }
  for (int32_t i = 0; i < 2; ++i) {
    uint32_t* q = CL_GetDrawQueue2(front_buf, i);
    q[0] = 0;
    q[1] = 0;
  }
  CL_NoOpLog();
  CL_GLOBAL_VAR(int32_t, g_DrawSlotTagB, 0x00a6375c) = -1;
}

// 0x0048c120 FUN_0048c120 (CL_ResetDrawLists)
// @verified: emu_ab, wine_hook, host_test
// @vita: yes
extern "C" void CL_CDECL CL_ResetDrawLists(void) {
  const uint32_t buf_idx = CL_GLOBAL_VAR(uint32_t, g_GpuActiveBufIdx, 0x00ad9d30);
  CL_GLOBAL_PTR(uint32_t, g_GpuListCounts, 0x00934198)[buf_idx] = 8U;
  uint8_t* flags = CL_GLOBAL_PTR(uint8_t, g_GpuListFlags, 0x009353b0);
  for (int32_t i = 0; i < 8; ++i) {
    flags[buf_idx * 8U + i] = 0;
  }
  uint8_t* indices = CL_GLOBAL_PTR(uint8_t, g_GpuListIndices, 0x009351af);
  for (int32_t j = 2; j <= 0x100; j += 2) {
    indices[buf_idx * 0x100U + j] = 0xffU;
  }
}

// 0x00484840 FUN_00484840 (CL_CaptureOrDrawTransitionQuad)
// @verified: emu_ab, wine_hook, host_test
// @vita: yes
extern "C" void CL_CDECL CL_CaptureOrDrawTransitionQuad(void) {
  extern void CL_CDECL CL_NowLoading_DrawQuad(void);
  extern int32_t CL_CDECL CL_Transition_CaptureBackBuffer(uint32_t src_slot, uint32_t dst_slot);
  if (CL_GLOBAL_VAR(uint8_t, g_FadeCaptureReq, 0x00694d89) == 1) {
    if (CL_GLOBAL_VAR(uint8_t, g_ScreenSaverMode, 0x005d30a4) != 1) {
      CL_NowLoading_DrawQuad();
      return;
    }
    const int32_t res = CL_Transition_CaptureBackBuffer(4U, 2U);
    if (res == 1) {
      CL_GLOBAL_VAR(uint8_t, g_FadeCaptureDone, 0x00694d8a) = 1;
      CL_GLOBAL_VAR(uint8_t, g_FadeCaptureReq, 0x00694d89) = 0;
    }
  }
}

// 0x004e8ef0 FUN_004e8ef0 (CL_Fade_VblankCheckReady)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Fade_VblankCheckReady(void) {
  return 0xffffffffU;
}

// 0x00484a20 FUN_00484a20 (CL_Fade_FinishAndFreeTex)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Fade_FinishAndFreeTex(void) {
  extern void CL_CDECL CL_NowLoading_FreeTex(void);
  uint8_t& active = CL_GLOBAL_VAR(uint8_t, g_NowLoadingActive_00694d88, 0x00694d88);
  if (active == 1U) {
    CL_GLOBAL_VAR(uint8_t, g_LoopActiveFlag, 0x005bc818) =
        CL_GLOBAL_VAR(uint8_t, g_SavedLoopActive_00693d38, 0x00693d38);
    active = 0U;
    CL_GLOBAL_VAR(uint8_t, g_FadeCaptureReq, 0x00694d89) = 0U;
    CL_GLOBAL_VAR(uint8_t, g_FadeCaptureDone, 0x00694d8a) = 0U;
    CL_NowLoading_FreeTex();
    CL_GLOBAL_VAR(uint8_t, g_NowLoadingSkip_00694d90, 0x00694d90) = 0U;
  }
}

// 0x00483b40 FUN_00483b40 (CL_Fade_StepAngleAndAlpha)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Fade_StepAngleAndAlpha(void) {
  extern void CL_CDECL CL_WrapAnglePi(float* angle);
  uint16_t* w = CL_GLOBAL_PTR(uint16_t, g_FadeStateWords, 0x00694d64);
  if (w[6] == 1U) return;
  if (w[7] == w[6]) {
    w[10] = 0x154U;
  }
  float ang = 0.0f;
  memcpy(&ang, w + 8, 4);
  if (ang < 2.0943952f) {
    ang += 0.00069813174f;
    CL_WrapAnglePi(&ang);
    memcpy(w + 8, &ang, 4);
  }
  const int32_t cur = static_cast<int32_t>(static_cast<int16_t>(w[6]));
  const int32_t lim = static_cast<int32_t>(static_cast<int16_t>(w[7]));
  if (w[2] == 0U) {
    if (cur < lim - 0x78 && static_cast<int16_t>(w[11]) > 0x400) {
      w[11] = static_cast<uint16_t>(w[11] - 1U);
    }
  } else if (cur > lim - 0xe6 && cur < lim - 0x78) {
    w[11] = static_cast<uint16_t>(w[11] + 1U);
  }
}

// 0x00484a80 FUN_00484a80 (CL_Fade_RunCallbackInScene)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Fade_RunCallbackInScene(void (*cb)(void)) {
  extern uint8_t CL_CDECL CL_MainFw_GetActiveFlag(void);
  extern uint32_t CL_CDECL CL_Offscreen_BeginScene(void);
  extern uint32_t CL_CDECL CL_Offscreen_ClearZ(void);
  extern uint32_t CL_CDECL CL_Offscreen_EndScene(void);
  extern uint32_t CL_CDECL CL_Offscreen_CompositeToScreen(void);
  extern int32_t CL_CDECL CL_Transition_CaptureBackBuffer(uint32_t src_slot, uint32_t dst_slot);
  if (CL_GLOBAL_VAR(uint8_t, g_FadeCaptureDone, 0x00694d8a) == 0U) return;
  if (CL_MainFw_GetActiveFlag() == 0U) return;
  CL_Offscreen_BeginScene();
  CL_Offscreen_ClearZ();
  if (cb) cb();
  CL_Offscreen_EndScene();
  CL_Transition_CaptureBackBuffer(2U, 4U);
  CL_Offscreen_CompositeToScreen();
}

// 0x00484a60 FUN_00484a60 (CL_Fade_IdleSceneStep)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Fade_IdleSceneStep(void) {
  extern void CL_CDECL CL_GameMode_DummyIdle(void);
  if (CL_GLOBAL_VAR(uint8_t, g_ScreenSaverMode, 0x005d30a4) == 1U) {
    CL_Fade_RunCallbackInScene(CL_GameMode_DummyIdle);
  }
}

// 0x00483c50 FUN_00483c50 (CL_Fade_RunOverlayCallback)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Fade_RunOverlayCallback(void) {
  uint16_t* w = CL_GLOBAL_PTR(uint16_t, g_FadeStateWords, 0x00694d64);
  if (w[0] != 0U) {
    CL_Fade_RunCallbackInScene(nullptr);
  }
  CL_GLOBAL_VAR(uint8_t, g_FadeOverlayBusy_00694d82, 0x00694d82) = 0U;
}

// 0x00483c30 FUN_00483c30 (CL_Fade_TriggerOverlayStep)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Fade_TriggerOverlayStep(uint32_t arg) {
  (void)arg;
  if (CL_GLOBAL_VAR(uint8_t, g_ScreenSaverMode, 0x005d30a4) == 1U) {
    CL_Fade_RunOverlayCallback();
  }
  CL_GLOBAL_VAR(uint8_t, g_FadeOverlayBusy_00694d82, 0x00694d82) = 0U;
}

// 0x00483a60 FUN_00483a60 (CL_Fade_VblankStep)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Fade_VblankStep(void) {
  uint16_t* w = CL_GLOBAL_PTR(uint16_t, g_FadeStateWords, 0x00694d64);
  const uint8_t active = CL_GLOBAL_VAR(uint8_t, g_NowLoadingActive_00694d88, 0x00694d88);
  if (active == 0U || w[0] == 0U || w[1] != 0U) {
    return;
  }
  if (w[3] != 0U) {
    const uint32_t trig = CL_GLOBAL_PTR(uint32_t, g_PadBtnTrigArr, 0x00ad9cf8)[0];
    if ((trig & static_cast<uint32_t>(w[4])) == 0U) {
      w[3] = static_cast<uint16_t>(w[3] - 1U);
    } else {
      w[3] = 0U;
      w[4] = 0U;
    }
    CL_Fade_IdleSceneStep();
    return;
  }
  if (CL_Fade_VblankCheckReady() != 0U) {
    w[6] = static_cast<uint16_t>(w[6] - 1U);
    if (w[6] == 0U) {
      w[0] = 0U;
      CL_NoOpLog();
      CL_Fade_FinishAndFreeTex();
      return;
    }
    CL_Fade_StepAngleAndAlpha();
    uint8_t& overlay_busy = CL_GLOBAL_VAR(uint8_t, g_FadeOverlayBusy_00694d82, 0x00694d82);
    int16_t& overlay_cd = CL_GLOBAL_VAR(int16_t, g_FadeOverlayCd_00694d84, 0x00694d84);
    if (overlay_cd < 1) {
      if (overlay_busy == 0U) {
        overlay_busy = 1U;
        CL_Fade_TriggerOverlayStep(0U);
        overlay_cd = 1;
      }
    } else {
      overlay_cd = static_cast<int16_t>(overlay_cd - 1);
    }
  }
}

// 0x00480a90 FUN_00480a90 (CL_EndFrameSyncStub)
// @verified: emu_ab, wine_hook, host_test
// @vita: yes
extern "C" uint32_t CL_CDECL CL_EndFrameSyncStub(void) {
#if defined(CL_WIN32_HOOK)
  CL_ORIG_CALL(uint32_t, CL_CDECL, stub_578ec0, 0x00578ec0, uint32_t)(1);
#endif
  return 1;
}

// 0x00483970 FUN_00483970 (CL_ClearFadeState)
// @verified: emu_ab, wine_hook, host_test
// @vita: yes
extern "C" void CL_CDECL CL_ClearFadeState(void) {
  uint16_t* w = CL_GLOBAL_PTR(uint16_t, g_FadeStateWords, 0x00694d64);
  for (int32_t i = 0; i < 12; ++i) {
    w[i] = 0;
  }
}

// 0x0048bf90 FUN_0048bf90 (CL_ResetRenderQueueIndex)
// @verified: emu_ab, wine_hook, host_test
// @vita: yes
extern "C" void CL_CDECL CL_ResetRenderQueueIndex(void) {
  CL_GLOBAL_VAR(uint32_t, g_RenderQueueSlotIdx, 0x00934188) = 0;
}

// 0x004e9220 FUN_004e9220 (CL_ClearPerfCounters)
// @verified: emu_ab, wine_hook, host_test
// @vita: yes
extern "C" void CL_CDECL CL_ClearPerfCounters(void) {
  uint32_t* p = CL_GLOBAL_PTR(uint32_t, g_PerfCounterBuf, 0x00a63adc);
  memset(p, 0, 16U * 4U);
}

// 0x00402d70 FUN_00402d70 (CL_FreeStaticArena)
// @verified: emu_ab, wine_hook, host_test
// @vita: yes
extern "C" void CL_CDECL CL_FreeStaticArena(void) {
  uintptr_t& base = CL_GLOBAL_VAR(uintptr_t, g_StaticArenaBase, 0x006320ec);
  if (base != 0) {
#if defined(CL_WIN32_HOOK)
    CL_ORIG_CALL(void, CL_CDECL, cl_free_arena, 0x0057c85a, void*)(reinterpret_cast<void*>(base));
#else
    free(reinterpret_cast<void*>(base));
#endif
    base = 0;
  }
  CL_GLOBAL_VAR(uintptr_t, g_ArenaCurPtr, 0x00630efc) = 0;
  CL_GLOBAL_VAR(uintptr_t, g_ArenaTopPtr, 0x00630ef8) = 0;
  CL_GLOBAL_VAR(uintptr_t, g_ArenaHeadPtr, 0x006320e8) = 0;
}

// 0x00402da0 FUN_00402da0 (CL_AllocStaticArena)
// @verified: emu_ab, wine_hook, host_test
// @vita: yes
extern "C" uint32_t CL_CDECL CL_AllocStaticArena(void) {
  CL_FreeStaticArena();
#if defined(CL_WIN32_HOOK)
  void* mem = CL_ORIG_CALL(void*, CL_CDECL, cl_new_arena, 0x0057c865, uint32_t)(0x10a000U);
#else
  void* mem = calloc(1, 0x10a000U);
#endif
  CL_GLOBAL_VAR(uintptr_t, g_StaticArenaBase, 0x006320ec) = reinterpret_cast<uintptr_t>(mem);
  if (mem == nullptr) { /* 0x402db7: test %eax,%eax; jne 0x402dbe */
    return 0;
  }
  CL_GLOBAL_VAR(uintptr_t, g_ArenaCurPtr, 0x00630efc) = reinterpret_cast<uintptr_t>(mem);
  CL_GLOBAL_VAR(uintptr_t, g_ArenaTopPtr, 0x00630ef8) = reinterpret_cast<uintptr_t>(mem);
  CL_GLOBAL_VAR(uintptr_t, g_ArenaHeadPtr, 0x006320e8) = reinterpret_cast<uintptr_t>(mem);
  return 1;
}

// 0x00403500 FUN_00403500 (CL_DetectLanguage)
// @verified: emu_ab, wine_hook, host_test
// @vita: yes
extern "C" void CL_CDECL CL_DetectLanguage(void) {
  static const struct {
    uint32_t id;
    const char* filename;
  } kLangs[2] = {
    { 0, "JP_LAN.dat" },
    { 1, "ENG_LAN.dat" },
  };
  char path[256]{};
  for (int32_t i = 0; i < 2; ++i) {
    snprintf(path, sizeof(path), ".\\%s", kLangs[i].filename);
    if (static_cast<int32_t>(CL_GetFileSize(path)) > 0) {
      CL_GLOBAL_VAR(uint32_t, g_LanguageId, 0x006320f0) = kLangs[i].id;
      return;
    }
  }
  CL_GLOBAL_VAR(uint32_t, g_LanguageId, 0x006320f0) = 1U;
}

extern "C" void CL_CDECL CL_2DTex_FreeHandle(uintptr_t handle);  // 0x00406fe0
extern "C" void CL_CDECL CL_Hud_Shutdown(void);                 // 0x004174e0
extern "C" void CL_CDECL CL_McSys_UnloadSprites(void);          // 0x00428930
extern "C" void CL_CDECL CL_Msg_FreeAllTextures(void);          // 0x0040e530
extern "C" void CL_CDECL CL_Movie_FreeAllTexSlots(void);        // 0x00404500
extern "C" void CL_CDECL CL_VfsPool_FreeAllNodes(void);         // 0x004ef440

// 0x0040af80 FUN_0040af80 (CL_HudTex_ClearSlots)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_HudTex_ClearSlots(void) {
  memset(CL_GLOBAL_PTR(uint32_t, g_Unk00672730, 0x00672730), 0, 0x280U * 4U);
  CL_GLOBAL_VAR(uint32_t, g_Unk006731f0, 0x006731f0) = 0U;
}

// 0x0040afa0 FUN_0040afa0 (CL_HudTex_FreeAll)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_HudTex_FreeAll(void) {
  uint32_t* slots = CL_GLOBAL_PTR(uint32_t, g_Unk00672730, 0x00672730);
  for (size_t i = 0; i < 0x280U; ++i) {
    if (slots[i] != 0U) {
      CL_2DTex_FreeHandle(reinterpret_cast<uintptr_t>(cl_ptr32_decode<void>(slots[i])));
      slots[i] = 0U;
    }
  }
  uint32_t& extra = CL_GLOBAL_VAR(uint32_t, g_Unk006731f0, 0x006731f0);
  if (extra != 0U) {
    CL_2DTex_FreeHandle(reinterpret_cast<uintptr_t>(cl_ptr32_decode<void>(extra)));
    extra = 0U;
  }
}

// 0x0040dc10 FUN_0040dc10 (CL_InterConfirmTex_FreeAll)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_InterConfirmTex_FreeAll(void) {
  uintptr_t& t0 = CL_GLOBAL_VAR(uintptr_t, g_InterConfirmTex0_0067322c, 0x0067322c);
  if (t0 != 0U) {
    CL_2DTex_FreeHandle(t0);
    t0 = 0U;
  }
  uintptr_t& t1 = CL_GLOBAL_VAR(uintptr_t, g_InterConfirmTex1_00673230, 0x00673230);
  if (t1 != 0U) {
    CL_2DTex_FreeHandle(t1);
    t1 = 0U;
  }
  uintptr_t& t2 = CL_GLOBAL_VAR(uintptr_t, g_Unk00673234, 0x00673234);
  if (t2 != 0U) {
    CL_2DTex_FreeHandle(t2);
    t2 = 0U;
  }
}

// 0x0040dda0 FUN_0040dda0 (CL_ResultTex_ClearSlots)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_ResultTex_ClearSlots(void) {
  memset(CL_GLOBAL_PTR(uintptr_t, g_Unk00673238, 0x00673238), 0, 0x19U * sizeof(uintptr_t));
}

// 0x0040ddc0 FUN_0040ddc0 (CL_ResultTex_FreeAll)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_ResultTex_FreeAll(void) {
  uintptr_t* slots = CL_GLOBAL_PTR(uintptr_t, g_Unk00673238, 0x00673238);
  for (size_t i = 0; i < 0x19U; ++i) {
    if (slots[i] != 0U) {
      CL_2DTex_FreeHandle(slots[i]);
      slots[i] = 0U;
    }
  }
}

// 0x0040e510 FUN_0040e510 (CL_MsgSlotTex_Clear)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_MsgSlotTex_Clear(void) {
  uintptr_t* slots = CL_GLOBAL_PTR(uintptr_t, g_MsgSlotTex, 0x00673308);
  memset(slots, 0, 8U * sizeof(uintptr_t));
}

// 0x0040ecb0 FUN_0040ecb0 (CL_PermTex_FreeAll)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_PermTex_FreeAll(void) {
  uintptr_t* handles = CL_GLOBAL_PTR(uintptr_t, g_PermTexHandles, 0x005b2270);
  for (int i = 0; i < 12; ++i) {
    if (handles[i] != 0U) {
      CL_2DTex_FreeHandle(handles[i]);
      handles[i] = 0U;
    }
  }
}

// 0x004036a0 FUN_004036a0 (CL_UiTex_FreeAllGroups)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_UiTex_FreeAllGroups(void) {
  CL_HudTex_FreeAll();
  CL_InterConfirmTex_FreeAll();
  CL_ResultTex_FreeAll();
  CL_Msg_FreeAllTextures();
  CL_PermTex_FreeAll();
}

// 0x00428910 FUN_00428910 (CL_McYesNo_ClearBuf)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_McYesNo_ClearBuf(void) {
#if defined(CL_WIN32_HOOK)
  memset(reinterpret_cast<void*>(0x00677360), 0, 0xa8U * 4U);
#else
  CL_GLOBAL_VAR(uint16_t, g_McYesNoState, 0x00677360) = 0U;
  CL_GLOBAL_VAR(int16_t, g_McYesNoTimer, 0x0067736c) = 0;
  memset(CL_GLOBAL_PTR(CL2DSprite, g_McSysSprites, 0x00677378), 0, 3U * sizeof(CL2DSprite));
  CL_GLOBAL_VAR(uint32_t, g_McSelectedSlot, 0x006775ec) = 0U;
  CL_GLOBAL_VAR(int32_t, g_McModalResult, 0x006775f0) = 0;
  CL_GLOBAL_VAR(int32_t, g_McMode, 0x006775f8) = 0;
  CL_GLOBAL_VAR(uint32_t, g_Unk006775fc, 0x006775fc) = 0U;
#endif
}

// 0x004f8390 FUN_004f8390 (CL_StageTex_ClearSlots)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_StageTex_ClearSlots(void) {
  memset(CL_GLOBAL_PTR(uint32_t, g_Unk00acb02c, 0x00acb02c), 0, 0x20U * 4U);
}

// 0x0041aaa0 FUN_0041aaa0 (CL_TitleUiSprites_Clear)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_TitleUiSprites_Clear(void) {
  CL2DSprite* bg = CL_GLOBAL_PTR(CL2DSprite, g_OptionBgSprites_00674458, 0x00674458);
  for (int i = 0; i < 24; ++i) {
    bg[i].tex_handle = 0U;
  }
  CL2DSprite* fg = CL_GLOBAL_PTR(CL2DSprite, g_OptionFgSprites_00674e18, 0x00674e18);
  for (int i = 0; i < 13; ++i) {
    fg[i].tex_handle = 0U;
  }
  CL_GLOBAL_VAR(uintptr_t, g_TotalResArTex_006754bc, 0x006754bc) = 0U;
}

// 0x0041ab20 FUN_0041ab20 (CL_TitleUiSprites_FreeAll)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_TitleUiSprites_FreeAll(void) {
  CL2DSprite* bg = CL_GLOBAL_PTR(CL2DSprite, g_OptionBgSprites_00674458, 0x00674458);
  for (int i = 0; i < 24; ++i) {
    if (bg[i].tex_handle != 0U) {
      CL_2DTex_FreeHandle(bg[i].tex_handle);
      bg[i].tex_handle = 0U;
    }
  }
  CL2DSprite* fg = CL_GLOBAL_PTR(CL2DSprite, g_OptionFgSprites_00674e18, 0x00674e18);
  for (int i = 0; i < 13; ++i) {
    if (fg[i].tex_handle != 0U) {
      CL_2DTex_FreeHandle(fg[i].tex_handle);
      fg[i].tex_handle = 0U;
    }
  }
  uintptr_t& total_res = CL_GLOBAL_VAR(uintptr_t, g_TotalResArTex_006754bc, 0x006754bc);
  if (total_res != 0U) {
    CL_2DTex_FreeHandle(total_res);
    total_res = 0U;
  }
}

// 0x004174c0 FUN_004174c0 (CL_HudOverlay_ClearSlots)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_HudOverlay_ClearSlots(void) {
  uint8_t* base = CL_GLOBAL_PTR(uint8_t, g_HudMsgBannerState_00673b60, 0x00673b60);
  const uint32_t z = 0U;
  memcpy(base + 0x38U, &z, sizeof(z));
  memcpy(base + 0x50U, &z, sizeof(z));
  memcpy(base + 0x68U, &z, sizeof(z));
  memcpy(base + 0x80U, &z, sizeof(z));
}

// 0x004044e0 FUN_004044e0 (CL_MovieTex_ClearSlots)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_MovieTex_ClearSlots(void) {
  memset(CL_GLOBAL_PTR(uint32_t, g_Unk0063211c, 0x0063211c), 0, 100U * 4U);
  CL_GLOBAL_VAR(uint32_t, g_Unk005a5f50, 0x005a5f50) = 0xffffffffU;
  CL_GLOBAL_VAR(uint32_t, g_Unk006324f4, 0x006324f4) = 0U;
}

// 0x00403610 FUN_00403610 (CL_AppStartInit)
// @verified: emu_ab, wine_hook, host_test
// @vita: yes
extern "C" uint8_t CL_CDECL CL_AppStartInit(void) {
  CL_DetectLanguage();
  CL_ClearVfsEntries();
  if (static_cast<uint8_t>(CL_AllocStaticArena() & 0xffU) == 0) {
    CL_SetStartupError("mt_init_App_Start()", "LD_ADDR_Memory_Init_Error");
    return 0;
  }
  CL_HudTex_ClearSlots();
  CL_ResultTex_ClearSlots();
  CL_MsgSlotTex_Clear();
  CL_McYesNo_ClearBuf();
  CL_StageTex_ClearSlots();
  CL_TitleUiSprites_Clear();
  CL_HudOverlay_ClearSlots();
  CL_MovieTex_ClearSlots();
  return 1;
}

// 0x00403670 FUN_00403670 (CL_AppStartShutdown)
// @verified: emu_ab, wine_hook, host_test
// @vita: yes
extern "C" void CL_CDECL CL_AppStartShutdown(void) {
  CL_NowLoading_FreeTex();
  CL_Hud_Shutdown();
  CL_TitleUiSprites_FreeAll();
  CL_McSys_UnloadSprites();
  CL_Msg_FreeAllTextures();
  CL_UiTex_FreeAllGroups();
  CL_Movie_FreeAllTexSlots();
  CL_FreeStaticArena();
  CL_VfsPool_FreeAllNodes();
}

// 0x00405060 FUN_00405060 (CL_DisplayConfig_SetDefaults)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_DisplayConfig_SetDefaults(void) {
  uint8_t* cfg8 = reinterpret_cast<uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_GameConfig, 0x00ad0410));
  cfg8[0x26] = 2U;
  cfg8[0x23] = 1U;
  cfg8[0x24] = 1U;
  cfg8[0x25] = 1U;
  cfg8[0x28] = 0U;
#if defined(CL_VITA)
  cl_plat_apply_vita_low_gfx_defaults(cfg8);
#endif
}

// 0x00405b70 FUN_00405b70 (CL_DisplayConfig_Init)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_DisplayConfig_Init(void) {
  extern int32_t CL_CDECL CL_MainFw_GetBackBufferBitDepth(void);
  uint8_t* cfg8 = reinterpret_cast<uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_GameConfig, 0x00ad0410));
  cfg8[0x22] = 0U;
  cfg8[0x23] = 0U;
  cfg8[0x24] = 0U;
  cfg8[0x25] = 0U;
  cfg8[0x26] = 0U;
  cfg8[0x27] = 0U;
  cfg8[0x28] = 0U;
  (void)CL_MainFw_GetBackBufferBitDepth();
  cfg8[0x22] = 2U;
  CL_DisplayConfig_SetDefaults();
  cfg8[0x27] = 4U;
}

// 0x0041fc60 FUN_0041fc60 (CL_GameConfig_InitDefaults)
// @verified: emu_ab, host_test
// @vita: yes
extern "C" void CL_CDECL CL_GameConfig_InitDefaults(void) {
#if defined(CL_WIN32_HOOK)
  *reinterpret_cast<uint32_t*>(0x00ad03e8) = 0U;
  *reinterpret_cast<uint32_t*>(0x00ad03ec) = 0U;
#else
  CL_GLOBAL_VAR(uint8_t, g_SaveFilePresent, 0x00ad03e8) = 0U;
  CL_GLOBAL_VAR(uint8_t, g_SaveClearArcia, 0x00ad03e9) = 0U;
  CL_GLOBAL_VAR(uint8_t, g_SaveClearNorm, 0x00ad03ea) = 0U;
  CL_GLOBAL_VAR(uint8_t, g_Slot3LoadedFlag, 0x00ad03eb) = 0U;
  CL_GLOBAL_VAR(uint8_t, g_ModeUnlockFlag, 0x00ad03ec) = 0U;
  CL_GLOBAL_VAR(uint8_t, g_Unk00ad03ed, 0x00ad03ed) = 0U;
  CL_GLOBAL_VAR(uint8_t, g_Unk00ad03ee, 0x00ad03ee) = 0U;
  CL_GLOBAL_VAR(uint8_t, g_Unk00ad03ef, 0x00ad03ef) = 0U;
#endif
  memset(CL_GLOBAL_PTR(uint32_t, g_OptionData, 0x00afc6c0), 0, 0x480U * 4U);
  uint32_t* cfg32 = CL_GLOBAL_PTR(uint32_t, g_GameConfig, 0x00ad0410);
  memset(cfg32, 0, 0x30U);
  cfg32[0] = 0x00100080U; // 0x005b5a78
  cfg32[1] = 0x00200040U; // 0x005b5a7c
  cfg32[2] = 0x00010004U; // 0x005b5a80
  cfg32[3] = 0x00020008U; // 0x005b5a84
  uint8_t* cfg8 = reinterpret_cast<uint8_t*>(cfg32);
  cfg8[0x12] = 1U;  // 0x00ad0422
  cfg8[0x14] = 1U;  // 0x00ad0424
#if defined(CL_VITA)
  cfg8[0x19] = 3U;  // 0x00ad0429: Vita default BUTTON TYPE = GAMEPAD 2 (dual-stick)
#endif
  cfg8[0x1b] = 1U;  // 0x00ad042b
  cfg8[0x1c] = 1U;  // 0x00ad042c
  cfg8[0x1e] = 0x7fU; // 0x00ad042e
  cfg8[0x1f] = 0x7fU; // 0x00ad042f
  CL_DisplayConfig_Init();
}

extern "C" uint32_t CL_CDECL CL_TimerStub(void);                                     // 0x00578c50
extern "C" uint32_t CL_CDECL CL_Pad_SetVibration(int32_t, int32_t, int32_t, int32_t, int32_t); // 0x00578ec0
extern "C" void     CL_CDECL CL_Save_ClearBuffers(void);                             // 0x00407aa0
extern "C" void     CL_CDECL CL_Unk00481820(void);                                   // 0x00481820
extern "C" void     CL_CDECL CL_Sound_LoadBankChecked(int32_t bank_idx);             // 0x00481a60
extern "C" void*    CL_CDECL CL_IKSound_GetInstance(void);                           // 0x00556550
extern "C" void     CL_CDECL CL_Sound_ResetGroupState(void);                         // 0x004069f0
extern "C" void     CL_CDECL CL_VfsPool_InitAll(void);                               // 0x004ef470
extern "C" int32_t  CL_CDECL CL_VfsReadFile(const char* path, void* dst_buf);        // 0x004ef700
extern "C" void     CL_CDECL CL_Version_Load(void);                                  // 0x004fad30
extern "C" void     CL_CDECL CL_Stage_InitActorRenderPool(void);                     // 0x004ea010
extern "C" void     CL_CDECL CL_Camera_SetDepthFadeRange(float z_far, float z_near); // 0x00489840

// 0x00401ca0 FUN_00401ca0 (CL_MainFw_GetHwnd)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_THISCALL CL_MainFw_GetHwnd(void* self) {
  uint32_t h = 0U;
  memcpy(&h, reinterpret_cast<const uint8_t*>(self) + 0x2a3ccU, 4U);
  return h;
}

// 0x004011b0 FUN_004011b0 (CL_GetMainHwnd)
// @verified: emu_ab
// @vita: yes
extern "C" uintptr_t CL_CDECL CL_GetMainHwnd(void) {
  const uintptr_t mgr = CL_GLOBAL_VAR(uintptr_t, g_SubFrameworkMgr, 0x00630bd0);
  if (mgr == 0U) {
    return 0U;
  }
  return static_cast<uintptr_t>(CL_MainFw_GetHwnd(reinterpret_cast<void*>(mgr)));
}

// 0x00418e10 FUN_00418e10 (CL_Win_LoadGameCursor)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Win_LoadGameCursor(const char* cur_path) {
  (void)cur_path;
  (void)CL_GetMainHwnd();
  return 0U;
}

// 0x00407680 FUN_00407680 (CL_Pad_ClearStatusBuf)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Pad_ClearStatusBuf(void) {
  (void)CL_Pad_SetVibration(0, 0, 0, 0, 0);
  memset(CL_GLOBAL_PTR(int32_t, g_McCheckData, 0x00671798), 0, 8U * 4U);
}

// 0x00407660 FUN_00407660 (CL_Save_ClearHeaderBuf)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Save_ClearHeaderBuf(void) {
  uint8_t* mc = reinterpret_cast<uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_MissionConfigWork, 0x00ad9b30));
  memset(mc + 0x38U, 0, 8U * 4U);
}

// 0x0042b880 FUN_0042b880 (CL_Task_ResetCounters)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Task_ResetCounters(void) {
  uintptr_t* h = CL_GLOBAL_PTR(uintptr_t, g_FontTexHandles, 0x006776d4);
  h[0] = 0U;
  h[1] = 0U;
}

// 0x00402550 FUN_00402550 (CL_MmTimer_Stop)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_MmTimer_Stop(void) {
  uint8_t& active = CL_GLOBAL_VAR(uint8_t, g_MmTimerActive_00630be0, 0x00630be0);
  if (active == 0U) {
    return 1U;
  }
#if !defined(CL_VITA)
  const uint32_t id = CL_GLOBAL_VAR(uint32_t, g_MmTimerId_00630bdc, 0x00630bdc);
  if (cl_plat_mm_timer_stop(id) != 0U) {
    return 0U;
  }
#endif
  active = 0U;
  return 1U;
}

// 0x004024d0 FUN_004024d0 (CL_MmTimer_Start)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_MmTimer_Start(uint32_t period_ms, uintptr_t cb) {
  uint8_t& active = CL_GLOBAL_VAR(uint8_t, g_MmTimerActive_00630be0, 0x00630be0);
  if (active == 1U) {
    (void)CL_MmTimer_Stop();
  }
#if !defined(CL_VITA)
  const uint32_t id = cl_plat_mm_timer_start(period_ms, cb);
  CL_GLOBAL_VAR(uint32_t, g_MmTimerId_00630bdc, 0x00630bdc) = id;
  if (id == 0U) {
    return 0U;
  }
  active = 1U;
  return id;
#else
  (void)period_ms;
  (void)cb;
  uint32_t& id = CL_GLOBAL_VAR(uint32_t, g_MmTimerId_00630bdc, 0x00630bdc);
  id = 1U;
  active = 1U;
  return id;
#endif
}

// 0x00481800 FUN_00481800 (CL_Sound_InitOnce)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Sound_InitOnce(void) {
  uint32_t& flag = CL_GLOBAL_VAR(uint32_t, g_Unk00683454, 0x00683454);
  if (flag == 0U) {
    CL_Unk00481820();
    flag = 1U;
  }
  return 0U;
}

// 0x00405e80 FUN_00405e80 (CL_Sound_ClearStreamVars)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Sound_ClearStreamVars(void) {
  if (CL_GLOBAL_VAR(uint8_t, g_SoundEnabled, 0x00670971) != 0U) {
    uint32_t* st = CL_GLOBAL_PTR(uint32_t, g_Unk0066ff78, 0x0066ff78);
    uint32_t* pf = CL_GLOBAL_PTR(uint32_t, g_BgmPausedFlag, 0x006327a4);
    uint32_t* tr = CL_GLOBAL_PTR(uint32_t, g_BgmCurrentTrack, 0x00670960);
    for (int i = 0; i < 4; ++i) {
      st[i] = 0U;
      pf[i] = 0U;
      tr[i] = 0U;
    }
    CL_GLOBAL_VAR(uint32_t, g_Unk006700a8, 0x006700a8) = 0U;
    CL_GLOBAL_VAR(uint32_t, g_BgmMasterVol, 0x0066ffa0) = 0x100U;
  }
}

// 0x00556700 FUN_00556700 (CL_Sound_SetBaseDir)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Sound_SetBaseDir(const char* path) {
  char* dst = CL_GLOBAL_PTR(char, g_SoundBaseDir_01c733ac, 0x01c733ac);
  memset(dst, 0, 260U);
  if (path) {
    size_t len = 0U;
    while (path[len] != '\0' && len < 258U) {
      dst[len] = path[len];
      ++len;
    }
    if (len > 0U && dst[len - 1U] != '/' && dst[len - 1U] != '\\') {
      dst[len] = '\\';
      dst[len + 1U] = '\0';
    }
  }
  return 1U;
}

// 0x00405d30 FUN_00405d30 (CL_Sound_InitTables)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Sound_InitTables(void) {
  if (CL_GLOBAL_VAR(uint8_t, g_SoundEnabled, 0x00670971) != 0U) {
    char cwd[256]{};
    cwd[0] = '.';
    cwd[1] = '\0';
    (void)CL_Sound_SetBaseDir(cwd);
    (void)CL_IKSound_GetInstance();
    CL_Sound_ClearStreamVars();
    CL_Sound_ResetGroupState();
  }
  return 1U;
}

// 0x00480a60 FUN_00480a60 (CL_Sound_BootInit)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Sound_BootInit(void) {
  (void)CL_Sound_InitOnce();
  (void)CL_Sound_InitTables();
  CL_Sound_LoadBankChecked(0);
  CL_Sound_LoadBankChecked(1);
  CL_Sound_LoadBankChecked(2);
  CL_Sound_LoadBankChecked(3);
  return 1U;
}

// 0x0048c0b0 FUN_0048c0b0 (CL_FxQueue_InitSlots)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_FxQueue_InitSlots(void) {
  uint32_t* cnts = CL_GLOBAL_PTR(uint32_t, g_GpuListCounts, 0x00934198);
  cnts[0] = 8U;
  cnts[1] = 8U;
  uint8_t* flags = CL_GLOBAL_PTR(uint8_t, g_GpuListFlags, 0x009353b0);
  for (int32_t i = 0; i < 8; ++i) {
    flags[i] = 0U;
    flags[8 + i] = 0U;
  }
  uint8_t* indices = CL_GLOBAL_PTR(uint8_t, g_GpuListIndices, 0x009351af);
  for (int32_t j = 2; j <= 0x100; j += 2) {
    indices[j] = 0xffU;
    indices[0x100 + j] = 0xffU;
  }
  CL_GLOBAL_VAR(int32_t, g_GpuSlotFlag, 0x00934190) = -1;
  CL_GLOBAL_VAR(uint32_t, g_GpuSlotInitFlag_00934194, 0x00934194) = 1U;
}

// 0x004e7b30 FUN_004e7b30 (CL_RenderQueues_BootInit)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_RenderQueues_BootInit(void) {
  CL_DrawQueues_AllocAll();
  CL_FxQueue_InitSlots();
}

// 0x004fab80 FUN_004fab80 (CL_Engine_BootSubsystems)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Engine_BootSubsystems(void) {
  (void)CL_Sound_BootInit();
  CL_RenderQueues_BootInit();
  while (CL_TimerStub() == 0U) {
  }
  CL_VfsPool_InitAll();
  CL_NoOpLog();
  CL_GLOBAL_VAR(uint32_t, g_PadButtonsHeld, 0x00ad6414) = 0U;
  CL_GLOBAL_VAR(uint32_t, g_PadButtonsPrev, 0x00ad6418) = 0U;
  CL_GLOBAL_VAR(uint32_t, g_CombatAssistFlags, 0x00ad641c) = 0U;
  uint32_t dip[4]{};
  if (CL_VfsReadFile("CLDIP.DAT", dip) == -1) {
    CL_GLOBAL_VAR(uint32_t, g_PadButtonsHeld, 0x00ad6414) = 0U;
    CL_GLOBAL_VAR(uint32_t, g_PadButtonsPrev, 0x00ad6418) = 0U;
    CL_GLOBAL_VAR(uint32_t, g_CombatAssistFlags, 0x00ad641c) = 0U;
  } else {
    CL_GLOBAL_VAR(uint32_t, g_PadButtonsHeld, 0x00ad6414) = dip[0];
    CL_GLOBAL_VAR(uint32_t, g_PadButtonsPrev, 0x00ad6418) = dip[1];
    CL_GLOBAL_VAR(uint32_t, g_CombatAssistFlags, 0x00ad641c) = dip[2];
  }
  CL_NoOpLog();
  CL_Version_Load();
  CL_NoOpLog();
  CL_NoOpLog();
  CL_Stage_InitActorRenderPool();
  CL_NoOpLog();
  CL_Camera_SetDepthFadeRange(0.0f, 0.0f);
}

// 0x00418e60 FUN_00418e60 (CL_MainGameInit)
// @verified: emu_ab, wine_hook, host_test
// @vita: yes
extern "C" uint32_t CL_CDECL CL_MainGameInit(void) {
  (void)CL_Win_LoadGameCursor(".\\Mouse\\CL.cur");
  if (CL_AppStartInit() == 0) {
    return 0;
  }

  CL_GLOBAL_VAR(uint32_t, g_TitleInitFlag, 0x00673c08) = 0;
  CL_GLOBAL_VAR(uint32_t, g_StageReadyFlag, 0x00673c10) = 0;
  CL_GLOBAL_VAR(uint32_t, g_SceneTransitionFlag, 0x00af5f1c) = 0;
  CL_GLOBAL_VAR(uint32_t, g_PadInputFlagA, 0x00ad998c) = 0;
  CL_GLOBAL_VAR(uint32_t, g_GpuActiveBufIdx, 0x00ad9d30) = 0;

  CL_Engine_BootSubsystems();
  CL_PadSys_Init();
  if ((CL_GLOBAL_VAR(uint32_t, g_PadButtonsPrev, 0x00ad6418) & 0x4000000U) != 0U) {
    CL_NoOpLog();
  }
  CL_Pad_ClearStatusBuf();
  CL_Save_ClearBuffers();
  CL_GameConfig_InitDefaults();
  CL_Save_ClearHeaderBuf();
  CL_GLOBAL_VAR(uint32_t, g_FpsOverlayPtr, 0x00678a60) = 0;
  CL_Task_ResetCounters();
  CL_TaskSys_ResetAll();
#if defined(CL_WIN32_HOOK)
  CL_Task_StartSlot(0, 0x004284a0U, 0, 0);
#else
  CL_Task_StartSlot(0, reinterpret_cast<uintptr_t>(&CL_BootTask), 0, 0);
#endif
  CL_ClearFadeState();
  CL_ResetRenderQueueIndex();
  CL_ClearPerfCounters();
  if (CL_MmTimer_Start(0x10U, 0x00418dd0U) == 0U) {
    CL_SetStartupError("Init_CL_MainFrameWork()", "SetTimerError");
    return 0U;
  }
  const int32_t chk = static_cast<int32_t>(CL_Pad_SetVibration(0, 0, 0, 0, 0));

  const uint32_t init_flag = (chk == 0) ? 1U : 0U;
  CL_GLOBAL_VAR(uint32_t, g_ExitFlag3c24, 0x00673c24) = init_flag;
  CL_GLOBAL_VAR(uint32_t, g_GpuActiveBufIdx, 0x00ad9d30) = init_flag;
  CL_GLOBAL_VAR(uint8_t, g_GameExitRequest, 0x00afc6ba) = 0;
  CL_GLOBAL_VAR(uint32_t, g_SceneStateFlag, 0x00673c48) = 0;
  CL_GLOBAL_VAR(uint32_t, g_ScenePrevStateFlag, 0x00673c4c) = 0;
  CL_GLOBAL_VAR(uint32_t, g_GameQuitFlag, 0x00673c18) = 0;
  CL_GLOBAL_VAR(uint32_t, g_LoopFrameCounter, 0x00afc6b8) = 0;
  return 1;
}

// 0x00418f70 FUN_00418f70 (CL_MainGameShutdown)
// @verified: emu_ab, wine_hook, host_test
// @vita: yes
extern "C" void CL_CDECL CL_MainGameShutdown(void) {
  (void)CL_MmTimer_Stop();
  CL_TaskSys_DestroyAll();
  CL_Font_ReleaseAll();
#if defined(CL_WIN32_HOOK)
#else
  for (int32_t idx = 0; idx < 10; ++idx) {
    cl_globals::g_DrawQueuePtrs[idx] = 0;
  }
#endif
  CL_AppStartShutdown();
}

// 0x00418f90 FUN_00418f90 (CL_GameLoop_WaitAndPresent)
// @verified: emu_ab, wine_hook, host_test
// @vita: yes
extern "C" void CL_CDECL CL_GameLoop_WaitAndPresent(void) {
  if (CL_GLOBAL_VAR(int32_t, g_PerfChecked, 0x00673c60) == 0) {
    CL_GLOBAL_VAR(int32_t, g_PerfChecked, 0x00673c60) = 1;
    cl_plat_query_perf_freq(&CL_GLOBAL_VAR(int64_t, g_PerfFreq, 0x00673c58));
  }

  int64_t qpc_before = 0;
  cl_plat_query_perf_counter(&qpc_before);

  uint8_t& skip_present = CL_GLOBAL_VAR(uint8_t, g_GameInitPresentFlag, 0x00673c2c);
  if (skip_present == 0) {
    uintptr_t d3d_dev = CL_GLOBAL_VAR(uintptr_t, g_D3DDeviceGlobal, 0x00b4dbd0);
    if (d3d_dev != 0) {
#if !defined(CL_VITA)
      typedef int32_t (CL_STDCALL *PFN_Present)(void*, void*, void*, void*, void*);
      void* dev = reinterpret_cast<void*>(d3d_dev);
      void** vt = *reinterpret_cast<void***>(dev);
      reinterpret_cast<PFN_Present>(vt[0x3c / 4])(dev, nullptr, nullptr, nullptr, nullptr);
#else
      cl_plat_d3d_present(reinterpret_cast<void*>(d3d_dev));
#endif
    }
  }
  skip_present = 0;

  int64_t qpc_after = 0;
  cl_plat_query_perf_counter(&qpc_after);

  uint32_t sub_val = (CL_GLOBAL_VAR(uint16_t, g_PadInputFlagA, 0x00ad998c) & 0xffffU) + 1U;
  if (CL_GLOBAL_VAR(uint8_t, g_LoopPaused, 0x00673c2d) == 1) {
    CL_TaskSys_TickTimers();
    CL_NoOpLog();
  } else {
    if (sub_val < 5U) {
      if (CL_GLOBAL_VAR(uint16_t, g_PadInputFlagA, 0x00ad998c) != 0) {
        CL_GLOBAL_VAR(uint16_t, g_SceneTransitionFlag, 0x00af5f1c) = 0;
      }
      CL_NoOpLog();
#if defined(CL_WIN32_HOOK)
      while (*reinterpret_cast<volatile uint16_t*>(0x00af5f1c) == 0) {
        // Paced by 16ms multimedia timer callback (0x00418dd0)
      }
#else
      if (CL_GLOBAL_VAR(uint16_t, g_SceneTransitionFlag, 0x00af5f1c) == 0U) {
        cl_plat_wait_vblank();
        CL_Pad_VblankUpdate();
      }
#endif
    } else {
      CL_TaskSys_TickTimers();
      sub_val = 4U;
      CL_NoOpLog();
    }
  }
  CL_GLOBAL_VAR(int32_t, g_FadeStepCount, 0x005b57a8) = static_cast<int32_t>(sub_val);

  if (CL_GLOBAL_VAR(uint32_t, g_ConfigOutputFps, 0x00a5d14c) != 0) {
    int64_t& last_qpc = CL_GLOBAL_VAR(int64_t, g_PerfLastQpc, 0x00673c50);
    const int64_t freq = CL_GLOBAL_VAR(int64_t, g_PerfFreq, 0x00673c58);
    const int64_t dt_after = qpc_after - last_qpc;
    const int64_t dt_before = qpc_before - last_qpc;
    if (dt_after != 0) {
      CL_GLOBAL_VAR(float, g_GameFpsA, 0x00673c20) = static_cast<float>(static_cast<double>(freq) / static_cast<double>(dt_after));
    }
    if (dt_before != 0) {
      CL_GLOBAL_VAR(float, g_GameFpsB, 0x00673c04) = static_cast<float>(static_cast<double>(freq) / static_cast<double>(dt_before));
    }
    int64_t now_qpc = 0;
    cl_plat_query_perf_counter(&now_qpc);
    last_qpc = now_qpc;
  }

  if (CL_GLOBAL_VAR(uint32_t, g_StageReadyFlag, 0x00673c10) != 0 &&
      (CL_GLOBAL_VAR(uint32_t, g_PadButtonsPrev, 0x00ad6418) & 0x800U) == 0) {
    CL_NoOpLog();
  }
  CL_NoOpLog();
}

// 0x00418df0 FUN_00418df0
// @verified: emu_ab, host_test
// @vita: yes
extern "C" void CL_CDECL CL_PauseGameLoop(void) {
  CL_GLOBAL_VAR(uint8_t, g_LoopPaused, 0x00673c2d) = 1;
  CL_GLOBAL_VAR(uint8_t, g_LoopActiveFlag, 0x005bc818) = 0;
}

// 0x00418e00 FUN_00418e00
// @verified: emu_ab, host_test
// @vita: yes
extern "C" void CL_CDECL CL_ResumeGameLoop(void) {
  CL_GLOBAL_VAR(uint8_t, g_LoopPaused, 0x00673c2d) = 0;
  CL_GLOBAL_VAR(uint8_t, g_LoopActiveFlag, 0x005bc818) = 1;
}

// 0x00432b40 FUN_00432b40 (CL_DebugOverlay_SetupD3DStates00432b40)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_DebugOverlay_SetupD3DStates00432b40(void) {
  void* dev = reinterpret_cast<void*>(CL_GLOBAL_VAR(uintptr_t, g_D3DDeviceGlobal, 0x00b4dbd0));
  if (!dev) return; /* 0x432b45: test %eax,%eax; je 0x432d4d */
  void** vt = *reinterpret_cast<void***>(dev);
  typedef int32_t (CL_STDCALL *PFN_SetRS)(void*, uint32_t, uint32_t);
  typedef int32_t (CL_STDCALL *PFN_SetTSS)(void*, uint32_t, uint32_t, uint32_t);
  auto set_rs = reinterpret_cast<PFN_SetRS>(vt[200 / 4]);
  auto set_tss = reinterpret_cast<PFN_SetTSS>(vt[0xfc / 4]);
  set_rs(dev, 7U, 1U); set_rs(dev, 8U, 3U); set_rs(dev, 9U, 1U); set_rs(dev, 0xeU, 1U);
  set_rs(dev, 0x10U, 1U); set_rs(dev, 0x13U, 2U); set_rs(dev, 0x14U, 2U); set_rs(dev, 0x16U, 1U);
  set_rs(dev, 0x1aU, 0U); set_rs(dev, 0x1bU, 1U); set_rs(dev, 0x1cU, 0U); set_rs(dev, 0x1dU, 0U);
  set_rs(dev, 0x89U, 0U);
  set_tss(dev, 0U, 1U, 4U); set_tss(dev, 0U, 2U, 2U); set_tss(dev, 0U, 3U, 1U);
  set_tss(dev, 0U, 4U, 4U); set_tss(dev, 0U, 5U, 2U); set_tss(dev, 0U, 6U, 1U);
  set_tss(dev, 0U, 0xbU, 0U); set_tss(dev, 0U, 0xdU, 3U); set_tss(dev, 0U, 0xeU, 3U);
  set_tss(dev, 0U, 0x10U, 1U); set_tss(dev, 0U, 0x11U, 1U); set_tss(dev, 0U, 0x12U, 0U);
  set_tss(dev, 1U, 1U, 1U); set_tss(dev, 1U, 4U, 1U);
}

// 0x00432870 FUN_00432870 (CL_DebugOverlay_FlushD3D00432870)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_THISCALL CL_DebugOverlay_FlushD3D00432870(void* self) {
  void* dev = reinterpret_cast<void*>(CL_GLOBAL_VAR(uintptr_t, g_D3DDeviceGlobal, 0x00b4dbd0));
  if (!dev) return; /* 0x432885: test %eax,%eax; je 0x432b28 */
  CL_DebugOverlay_SetupD3DStates00432b40();
  uint8_t* p = reinterpret_cast<uint8_t*>(self);
#if !defined(CL_VITA)
  void** dev_vt = *reinterpret_cast<void***>(dev);
  typedef int32_t (CL_STDCALL *PFN_SetSS)(void*, uint32_t, void*, uint32_t);
  typedef int32_t (CL_STDCALL *PFN_SetVS)(void*, uint32_t);
  typedef int32_t (CL_STDCALL *PFN_DrawPrim)(void*, uint32_t, uint32_t, uint32_t);
  typedef int32_t (CL_STDCALL *PFN_CreateVB)(void*, uint32_t, uint32_t, uint32_t, uint32_t, void**);
  typedef uint32_t (CL_STDCALL *PFN_Rel)(void*);
  typedef int32_t (CL_STDCALL *PFN_Lock)(void*, uint32_t, uint32_t, void**, uint32_t);
  typedef int32_t (CL_STDCALL *PFN_Unlock)(void*);

  for (int32_t i = 0; i < 0x10; ++i) {
    uint32_t t_bits = 0U;
    uint32_t vb_h = 0U;
    memcpy(&t_bits, p + 0x10U + static_cast<size_t>(i) * 8U, 4U);
    memcpy(&vb_h, p + 0x14U + static_cast<size_t>(i) * 8U, 4U);
    if (static_cast<int32_t>(t_bits) != -0x40800000 && vb_h != 0U) {
      void* vb = cl_ptr32_decode<void>(vb_h);
      reinterpret_cast<PFN_SetSS>(dev_vt[0x14c / 4])(dev, 0U, vb, 0x10U);
      reinterpret_cast<PFN_SetVS>(dev_vt[0x130 / 4])(dev, 0x42U);
      reinterpret_cast<PFN_DrawPrim>(dev_vt[0x118 / 4])(dev, 4U, 0U, 2U);
    }
  }
  int32_t cnt = 0;
  memcpy(&cnt, p + 0x2714U, 4U);
  if (cnt <= 0) return;

  uint32_t old_vb_h = 0U;
  memcpy(&old_vb_h, p + 0x90U, 4U);
  if (old_vb_h != 0U) {
    void* old_vb = cl_ptr32_decode<void>(old_vb_h);
    reinterpret_cast<PFN_Rel>((*reinterpret_cast<void***>(old_vb))[2])(old_vb);
    const uint32_t zero = 0U;
    memcpy(p + 0x90U, &zero, 4U);
  }

  uint32_t vbuf[0x3000 / 4] = {};
  for (int32_t i = 0; i < cnt; ++i) {
    const float* col = reinterpret_cast<const float*>(p + 0x1e94U + static_cast<size_t>(i) * 0x10U);
    const uint32_t a = static_cast<uint32_t>(static_cast<int32_t>(col[3])) & 0xffffU;
    const uint32_t r = static_cast<uint32_t>(static_cast<int32_t>(col[0])) & 0xffU;
    const uint32_t g = static_cast<uint32_t>(static_cast<int32_t>(col[1])) & 0xffU;
    const uint32_t b = static_cast<uint32_t>(static_cast<int32_t>(col[2])) & 0xffU;
    const uint32_t argb = (((((a << 8U) | r) << 8U) | g) << 8U) | b;

    const uint32_t* p0 = reinterpret_cast<const uint32_t*>(p + 0x0094U + static_cast<size_t>(i) * 0x0cU);
    const uint32_t* p1 = reinterpret_cast<const uint32_t*>(p + 0x0694U + static_cast<size_t>(i) * 0x0cU);
    const uint32_t* p2 = reinterpret_cast<const uint32_t*>(p + 0x0c94U + static_cast<size_t>(i) * 0x0cU);
    const uint32_t* p3 = reinterpret_cast<const uint32_t*>(p + 0x1294U + static_cast<size_t>(i) * 0x0cU);
    const uint32_t* p4 = reinterpret_cast<const uint32_t*>(p + 0x1894U + static_cast<size_t>(i) * 0x0cU);

    uint32_t* dst = vbuf + static_cast<size_t>(i) * 24U;
    dst[0] = p0[0]; dst[1] = p0[1]; dst[2] = p0[2]; dst[3] = argb;
    dst[4] = p1[0]; dst[5] = p1[1]; dst[6] = p1[2]; dst[7] = argb;
    dst[8] = p2[0]; dst[9] = p2[1]; dst[10] = p2[2]; dst[11] = argb;
    dst[12] = p0[0]; dst[13] = p0[1]; dst[14] = p0[2]; dst[15] = argb;
    dst[16] = p3[0]; dst[17] = p3[1]; dst[18] = p3[2]; dst[19] = argb;
    dst[20] = p4[0]; dst[21] = p4[1]; dst[22] = p4[2]; dst[23] = argb;
  }

  void* new_vb = nullptr;
  const uint32_t vb_bytes = static_cast<uint32_t>(cnt) * 96U;
  const int32_t hr = reinterpret_cast<PFN_CreateVB>(dev_vt[0x5c / 4])(dev, vb_bytes, 0U, 0x42U, 0U, &new_vb);
  const uint32_t new_vb_h = cl_ptr32_encode(new_vb);
  memcpy(p + 0x90U, &new_vb_h, 4U);
  if (hr < 0 || new_vb == nullptr) return; /* 0x432a69: test/jl; 0x432a73: test %eax,%eax; je 0x432b28 */

  void** vb_vt = *reinterpret_cast<void***>(new_vb);
  void* locked = nullptr;
  if (reinterpret_cast<PFN_Lock>(vb_vt[0x2c / 4])(new_vb, 0U, 0x3000U, &locked, 0U) < 0) return;
  memcpy(locked, vbuf, vb_bytes);
  reinterpret_cast<PFN_Unlock>(vb_vt[0x30 / 4])(new_vb);

  reinterpret_cast<PFN_SetSS>(dev_vt[0x14c / 4])(dev, 0U, new_vb, 0x10U);
  reinterpret_cast<PFN_SetVS>(dev_vt[0x130 / 4])(dev, 0x42U);
  reinterpret_cast<PFN_DrawPrim>(dev_vt[0x118 / 4])(dev, 4U, 0U, static_cast<uint32_t>(cnt) * 2U);

  uint32_t cur_vb_h = 0U;
  memcpy(&cur_vb_h, p + 0x90U, 4U);
  if (cur_vb_h != 0U) {
    void* cur_vb = cl_ptr32_decode<void>(cur_vb_h);
    reinterpret_cast<PFN_Rel>((*reinterpret_cast<void***>(cur_vb))[2])(cur_vb);
    const uint32_t zero = 0U;
    memcpy(p + 0x90U, &zero, 4U);
  }
  memset(p + 0x2694U, 0, 0x80U);
  const int32_t zero_cnt = 0;
  memcpy(p + 0x2714U, &zero_cnt, 4U);
#else
  int32_t cnt = 0;
  memcpy(&cnt, p + 0x2714U, 4U);
  if (cnt > 0) {
    memset(p + 0x2694U, 0, 0x80U);
    const int32_t zero = 0;
    memcpy(p + 0x2714U, &zero, 4U);
  }
#endif
}

// 0x00419120 FUN_00419120
// @verified: emu_ab, wine_hook, host_test
// @vita: yes
// Core per-frame game heartbeat called from CL_SubFramework0_Tick (0x00402c50).
extern "C" void CL_CDECL CL_MainGameTick(void) {
  extern void CL_CDECL CL_D3D_ClearBackBuffer(void);
  if (CL_GLOBAL_VAR(uint8_t, g_LoopPaused, 0x00673c2d) == 1) {
    if (CL_GLOBAL_VAR(uint32_t, g_SceneTransitionFlag, 0x00af5f1c) == 0) {
      return;
    }
    CL_D3D_ClearBackBuffer();
  }

  const uint32_t now_ms = cl_plat_get_ticks_ms();
  uint32_t& last_ms = CL_GLOBAL_VAR(uint32_t, g_LoopLastTimeMs, 0x00673c64);
  uint32_t& delta_ms = CL_GLOBAL_VAR(uint32_t, g_LoopDeltaMs, 0x01c734bc);
  if (now_ms < last_ms) {
    delta_ms = 0;
  } else {
    delta_ms = 0x10;
    if (now_ms - last_ms > 0xfU) {
      delta_ms = now_ms - last_ms;
    }
  }

  CL_GLOBAL_VAR(uint32_t, g_SceneTransitionFlag, 0x00af5f1c) = 0;
  CL_GLOBAL_VAR(uint32_t, g_PadInputFlagA, 0x00ad998c) = 0;
  CL_GLOBAL_VAR(uint32_t, g_PadHoldTickCnt, 0x00675574) = 0;
  last_ms = now_ms;

  uint8_t* pads = CL_GLOBAL_PTR(uint8_t, g_PadStructs, 0x00ad6428);
  CL_Pad_StateMachine(pads);
  CL_Pad_StateMachine(pads + 0x880);

  uint32_t& frame_cnt = CL_GLOBAL_VAR(uint32_t, g_LoopFrameCounter, 0x00afc6b8);
  frame_cnt += 1;
  CL_GLOBAL_VAR(uint32_t, g_LoopFrameMod4, 0x00afa7c4) = frame_cnt & 3U;

  uint32_t& prev_state = CL_GLOBAL_VAR(uint32_t, g_ScenePrevStateFlag, 0x00673c4c);
  const uint32_t cur_state = CL_GLOBAL_VAR(uint32_t, g_SceneStateFlag, 0x00673c48);
  prev_state = cur_state;

  if (CL_GLOBAL_VAR(uint8_t, g_GameExitRequest, 0x00afc6ba) == 0 && cur_state == 0) {
    CL_ToggleFrameBufferIdx();
    CL_RotateRenderSlotIndices();
    CL_GLOBAL_VAR(uint32_t, g_DebugFlag, 0x00673c00) = 0;
    CL_ResetDrawQueuesBack();
  }
  CL_SelectRenderCmdPtr();
  CL_ClearDrawQueuesFront();
  CL_ResetDrawLists();
  CL_BeginFrameD3D();
  CL_TaskSys_DispatchReady();

  if (CL_GLOBAL_VAR(uint8_t, g_LoopPaused, 0x00673c2d) == 1 &&
      CL_GLOBAL_VAR(uint32_t, g_PadInputFlagA, 0x00ad998c) != 0) {
    CL_GLOBAL_VAR(uint32_t, g_SceneTransitionFlag, 0x00af5f1c) = 0;
  }

  CL_CaptureOrDrawTransitionQuad();
  uintptr_t snd = CL_GLOBAL_VAR(uintptr_t, g_SoundManager, 0x00630bcc);
  if (snd != 0) {
    CL_DebugOverlay_FlushD3D00432870(reinterpret_cast<void*>(snd));
  }
  CL_EndFrameD3D();
  CL_EndFrameSyncStub();

  if ((CL_GLOBAL_VAR(uint32_t, g_PadButtonsPrev, 0x00ad6418) & 0x800U) == 0 &&
      (CL_GLOBAL_VAR(uint32_t, g_PadButtonsHeld, 0x00ad6414) & 0x400U) != 0 &&
      CL_GLOBAL_VAR(uint32_t, g_TitleInitFlag, 0x00673c08) == 0 &&
      CL_GLOBAL_VAR(uint32_t, g_StageReadyFlag, 0x00673c10) == 0 &&
      (CL_GLOBAL_VAR(uint8_t, g_PadButtonsTrig, 0x00ad9cfc) & 0x20U) != 0) {
    CL_GLOBAL_VAR(uint32_t, g_StageReadyFlag, 0x00673c10) = 1;
  }
  if (CL_GLOBAL_VAR(uint32_t, g_SubLoopReadyFlag, 0x00673c1c) != 0) {
    CL_GameLoop_WaitAndPresent();
  }
  CL_GLOBAL_VAR(uint32_t, g_SubLoopReadyFlag, 0x00673c1c) = 1;
  CL_NoOpLog();
  CL_PostTickCopyAndClear();
}

} // namespace cl_decomp
