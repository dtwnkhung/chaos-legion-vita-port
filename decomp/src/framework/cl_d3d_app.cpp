#include "cl_types.h"
#include "cl_globals.h"
#include "cl_platform.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#if defined(CL_WIN32_HOOK)
#include <windows.h>
#include <objbase.h>
#endif

namespace cl_decomp {

extern "C" void     CL_CDECL CL_ResetStartupError(uintptr_t hwnd);
extern "C" void     CL_CDECL CL_ShowCursorOnce(void);
extern "C" int32_t  CL_CDECL CL_QueryCleanBoot(void);
extern "C" void     CL_CDECL CL_DestroySubFrameworkSlot1(void);
extern "C" uint8_t  CL_CDECL Init_CL_MainFrameWork(void);
extern "C" void*    CL_THISCALL CL_InputMgr_Ctor(void* self);
extern "C" void     CL_THISCALL CL_InputMgr_Dtor(void* self);
extern "C" uint8_t  CL_THISCALL CL_InputMgr_Init(void* self, uint32_t hwnd, uint32_t flags, const char* map_name);
extern "C" void     CL_CDECL CL_MainGameTick(void);
extern "C" uint32_t CL_CDECL CL_LoadConfigTxt(void);
extern "C" void     CL_CDECL CL_D3D_InitShaders(void);

// 0x005533a0 FUN_005533a0 (DXUtil_Timer)
// @verified: emu_ab, wine_hook, host_test
// @vita: yes
// DirectX 8.1 SDK DXUtil_Timer(__stdcall).
// Commands: 0=RESET, 1=START, 2=STOP, 3=ADVANCE, 4=GETABSOLUTETIME, 5=GETAPPTIME, 6=GETELAPSEDTIME.
extern "C" float CL_STDCALL DXUtil_Timer(int32_t command) {
  int32_t& qpf_checked = CL_GLOBAL_VAR(int32_t, g_TimerQpfChecked, 0x01c1b208);
  int32_t& using_qpf = CL_GLOBAL_VAR(int32_t, g_TimerUsingQpf, 0x01c1b20c);
  int64_t& qpf_freq = CL_GLOBAL_VAR(int64_t, g_TimerQpfFreq, 0x01c1b210);
  int64_t& stop_time = CL_GLOBAL_VAR(int64_t, g_TimerStopTime, 0x01c1b218);
  int64_t& last_elapsed = CL_GLOBAL_VAR(int64_t, g_TimerLastElapsed, 0x01c1b220);
  int64_t& base_time = CL_GLOBAL_VAR(int64_t, g_TimerBaseTime, 0x01c1b228);

  if (qpf_checked == 0) {
    qpf_checked = 1;
    int64_t freq = 0;
    using_qpf = cl_plat_query_perf_freq(&freq) ? 1 : 0;
    if (using_qpf != 0) {
      qpf_freq = freq;
    }
  }

  if (using_qpf != 0) {
    int64_t now = 0;
    if (stop_time != 0 && command != 1 && command != 4) {
      now = stop_time;
    } else {
      cl_plat_query_perf_counter(&now);
    }

    if (command == 6) { // TIMER_GETELAPSEDTIME
      const double elapsed = static_cast<double>(now - last_elapsed) / static_cast<double>(qpf_freq);
      last_elapsed = now;
      return static_cast<float>(elapsed);
    }
    if (command == 5) { // TIMER_GETAPPTIME
      return static_cast<float>(static_cast<double>(now - base_time) / static_cast<double>(qpf_freq));
    }
    if (command == 0) { // TIMER_RESET
      base_time = now;
      last_elapsed = now;
      return 0.0f;
    }
    if (command == 1) { // TIMER_START
      base_time += (now - stop_time);
      stop_time = 0;
      last_elapsed = now;
      return 0.0f;
    }
    if (command == 2) { // TIMER_STOP
      stop_time = now;
      last_elapsed = now;
      return 0.0f;
    }
    if (command == 3) { // TIMER_ADVANCE
      stop_time += qpf_freq / 10;
      return 0.0f;
    }
    if (command == 4) { // TIMER_GETABSOLUTETIME
      return static_cast<float>(static_cast<double>(now) / static_cast<double>(qpf_freq));
    }
    return -1.0f;
  }

  // Fallback path using millisecond ticks (timeGetTime)
  double& d_last = CL_GLOBAL_VAR(double, g_TimerDwordLastElapsed, 0x01c1b230);
  double& d_base = CL_GLOBAL_VAR(double, g_TimerDwordBaseTime, 0x01c1b238);
  double& d_stop = CL_GLOBAL_VAR(double, g_TimerDwordStopTime, 0x01c1b240);

  double now_s = 0.0;
  if (d_stop == 0.0 || command == 1 || command == 4) {
    now_s = static_cast<double>(cl_plat_get_ticks_ms()) * 0.001;
  } else {
    now_s = d_stop;
  }

  if (command == 6) {
    const double elapsed = now_s - d_last;
    d_last = now_s;
    return static_cast<float>(elapsed);
  }
  if (command == 5) {
    return static_cast<float>(now_s - d_base);
  }
  if (command == 0) {
    d_base = now_s;
    d_last = now_s;
    return 0.0f;
  }
  if (command == 1) {
    d_base += (now_s - d_stop);
    d_stop = 0.0;
    d_last = now_s;
    return 0.0f;
  }
  if (command == 2) {
    d_stop = now_s;
    return 0.0f;
  }
  if (command == 3) {
    d_stop += 0.1;
    return 0.0f;
  }
  if (command == 4) {
    return static_cast<float>(now_s);
  }
  return -1.0f;
}

// 0x004014b0 FUN_004014b0 (MT_MAIN_FRAMEWORK::ResetFlags)
// @verified: emu_ab, wine_hook, host_test
// @vita: yes
extern "C" void CL_THISCALL MT_MAIN_FRAMEWORK_ResetFlags(void* self) {
  uint8_t* p = reinterpret_cast<uint8_t*>(self);
  p[0x2a5a4] = 0;
  p[0x2a5a5] = 0;
  *reinterpret_cast<uint32_t*>(p + 0x2a5ac) = 0;
  *reinterpret_cast<uint32_t*>(p + 0x2a5b0) = 0;
  *reinterpret_cast<uint32_t*>(p + 0x2a5b4) = 0;
}

// 0x0042f350 FUN_0042f350 (CL_SceneWrapper::ZeroFlags)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_THISCALL CL_SceneWrapper_ZeroFlags(void* self) {
  uint8_t* p = reinterpret_cast<uint8_t*>(self);
  p[0] = 0U;
  p[1] = 0U;
}

// 0x0042f510 FUN_0042f510 (CL_SceneWrapper::ClearRenderTargets)
// @verified: emu_ab, wine_hook, host_test
// @vita: yes
extern "C" void CL_THISCALL CL_SceneWrapper_ClearRenderTargets(void* self) {
  extern void CL_CDECL CL_SceneObj_FreeTyped(uint32_t* slot32, uint32_t type_id, int32_t count);
  uint8_t* p = reinterpret_cast<uint8_t*>(self);
  if (p[0] == 0) {
    return;
  }
  uint32_t& tex0 = CL_GLOBAL_VAR(uint32_t, g_SceneWrapNode0_00678980, 0x00678980);
  uint32_t& tex1 = CL_GLOBAL_VAR(uint32_t, g_SceneWrapNode1_00678984, 0x00678984);
  if (tex0 != 0U) {
    CL_SceneObj_FreeTyped(&tex0, 6U, 1);
    tex0 = 0U;
  }
  if (tex1 != 0U) {
    CL_SceneObj_FreeTyped(&tex1, 6U, 1);
    tex1 = 0U;
  }
  CL_SceneWrapper_ZeroFlags(self);
  p[0] = 0;
}

// 0x0042f500 FUN_0042f500 (CL_SceneWrapper::Init)
// @verified: emu_ab, wine_hook, host_test
// @vita: yes
extern "C" uint32_t CL_THISCALL CL_SceneWrapper_Init(void* self) {
  CL_SceneWrapper_ClearRenderTargets(self);
  *reinterpret_cast<uint8_t*>(self) = 1;
  return 0;
}

// 0x00540bf0 FUN_00540bf0 (CL_D3D_ResetAllStates)
// @verified: emu_ab, wine_hook, host_test
// @vita: yes
extern "C" void CL_CDECL CL_D3D_ResetAllStates(void) {
  uintptr_t d3d_dev = CL_GLOBAL_VAR(uintptr_t, g_D3DDeviceGlobal, 0x00b4dbd0);
  if (d3d_dev == 0U) {
    return;
  }
#if !defined(CL_VITA)
  void* dev = reinterpret_cast<void*>(d3d_dev);
  void** vt = *reinterpret_cast<void***>(dev);
  typedef int32_t (CL_STDCALL *PFN_SetRS)(void*, uint32_t, uint32_t);
  typedef int32_t (CL_STDCALL *PFN_SetPS)(void*, uint32_t);
  typedef int32_t (CL_STDCALL *PFN_SetTSS)(void*, uint32_t, uint32_t, uint32_t);
  typedef int32_t (CL_STDCALL *PFN_SetTex)(void*, uint32_t, void*);
  auto set_rs = reinterpret_cast<PFN_SetRS>(vt[200 / 4]);
  static const uint32_t kInitRS[][2] = {
      { 0x07U, 1U }, { 0x08U, 3U }, { 0x09U, 2U }, { 0x0aU, 0U }, { 0x0eU, 1U },
      { 0x0fU, 0U }, { 0x10U, 1U }, { 0x13U, 2U }, { 0x14U, 1U }, { 0x16U, 3U },
      { 0x17U, 4U }, { 0x19U, 8U }, { 0x1aU, 1U }, { 0x1bU, 0U }, { 0x1dU, 0U },
      { 0x1cU, 0U }, { 0x22U, 0U }, { 0x28U, 0U }, { 0x2fU, 0U }, { 0x30U, 0U },
      { 0x34U, 0U }, { 0x35U, 1U }, { 0x36U, 1U }, { 0x37U, 1U }, { 0x38U, 8U },
      { 0x39U, 0U }, { 0x3aU, 0xffffffffU }, { 0x3bU, 0xffffffffU },
      { 0x80U, 0U }, { 0x81U, 0U }, { 0x82U, 0U }, { 0x83U, 0U }, { 0x84U, 0U },
      { 0x85U, 0U }, { 0x86U, 0U }, { 0x87U, 0U }, { 0x88U, 1U }, { 0x89U, 1U },
      { 0x8bU, 0U }, { 0x8cU, 0U }, { 0x8dU, 1U }, { 0x8eU, 1U }, { 0x8fU, 0U },
      { 0x91U, 1U }, { 0x92U, 2U }, { 0x93U, 2U }, { 0x94U, 0U }, { 0x97U, 0U },
      { 0x98U, 0U }, { 0xabU, 1U },
  };
  for (size_t i = 0; i < sizeof(kInitRS) / sizeof(kInitRS[0]); ++i) {
    set_rs(dev, kInitRS[i][0], kInitRS[i][1]);
  }
  reinterpret_cast<PFN_SetPS>(vt[0x160 / 4])(dev, 0U);
  auto set_tss = reinterpret_cast<PFN_SetTSS>(vt[0xfc / 4]);
  auto set_tex = reinterpret_cast<PFN_SetTex>(vt[0xf4 / 4]);
  for (uint32_t st = 0U; st < 4U; ++st) {
    if (st == 0U) {
      set_tss(dev, 0U, 1U, 4U);
      set_tss(dev, 0U, 4U, 2U);
    } else {
      set_tss(dev, st, 1U, 1U);
      set_tss(dev, st, 4U, 1U);
    }
    set_tss(dev, st, 2U, 2U);
    set_tss(dev, st, 3U, 1U);
    set_tss(dev, st, 5U, 2U);
    set_tss(dev, st, 6U, 0U);
    set_tss(dev, st, 0x0bU, st);
    set_tss(dev, st, 0x0dU, 1U);
    set_tss(dev, st, 0x0eU, 1U);
    set_tss(dev, st, 0x0fU, 0U);
    set_tss(dev, st, 0x10U, 1U);
    set_tss(dev, st, 0x11U, 1U);
    set_tss(dev, st, 0x12U, 0U);
    set_tss(dev, st, 0x13U, 0U);
    set_tss(dev, st, 0x14U, 0U);
    set_tss(dev, st, 0x15U, 1U);
    set_tss(dev, st, 0x18U, 0U);
    set_tss(dev, st, 0x19U, 1U);
    set_tex(dev, st, nullptr);
  }
  set_rs(dev, 0x99U, 0U);
#else
  cl_plat_d3d_set_default_states(reinterpret_cast<void*>(d3d_dev));
#endif
}

// 0x00543270 FUN_00543270 (CL_D3D_ClearBackBuffer)
// @verified: emu_ab, wine_hook, host_test
// @vita: yes
extern "C" void CL_CDECL CL_D3D_ClearBackBuffer(void) {
  uintptr_t d3d_dev = CL_GLOBAL_VAR(uintptr_t, g_D3DDeviceGlobal, 0x00b4dbd0);
#if !defined(CL_VITA)
  void* dev = reinterpret_cast<void*>(d3d_dev);
  void** vt = *reinterpret_cast<void***>(dev);
  void* ds = nullptr;
  typedef int32_t (CL_STDCALL *PFN_GetDS)(void*, void**);
  typedef int32_t (CL_STDCALL *PFN_GetDesc)(void*, void*);
  typedef uint32_t (CL_STDCALL *PFN_Rel)(void*);
  typedef int32_t (CL_STDCALL *PFN_Clear)(void*, uint32_t, const void*, uint32_t, uint32_t, float, uint32_t);
  if (reinterpret_cast<PFN_GetDS>(vt[0x84 / 4])(dev, &ds) >= 0) {
    uint32_t desc[8] = {};
    void** ds_vt = *reinterpret_cast<void***>(ds);
    if (reinterpret_cast<PFN_GetDesc>(ds_vt[0x20 / 4])(ds, desc) >= 0) {
      const float* rgb = reinterpret_cast<const float*>(
          CL_GLOBAL_PTR(uint32_t, g_SceneClearRgb_01b4e568, 0x01b4e568));
      const float scale = static_cast<float>(0xff);
      const uint32_t cr = static_cast<uint32_t>(static_cast<int32_t>(rgb[0] * scale));
      const uint32_t cg = static_cast<uint32_t>(static_cast<int32_t>(rgb[1] * scale));
      const uint32_t cb = static_cast<uint32_t>(static_cast<int32_t>(rgb[2] * scale));
      const uint32_t color = ((((cr | 0xffffff00U) << 8U) | cg) << 8U) | cb;
      const uint32_t flags = (desc[0] == 0x4bU || desc[0] == 0x49U || desc[0] == 0x4fU) ? 7U : 3U;
      reinterpret_cast<PFN_Clear>(vt[0x90 / 4])(dev, 0U, nullptr, flags, color, 1.0f, 0U);
    }
  }
  if (ds != nullptr) { /* 0x543345: test %eax,%eax; je 0x54334f */
    reinterpret_cast<PFN_Rel>((*reinterpret_cast<void***>(ds))[2])(ds);
  }
#else
  if (d3d_dev != 0) {
    cl_plat_d3d_begin_frame_clear(reinterpret_cast<void*>(d3d_dev));
  }
#endif
}

// 0x0042f570 FUN_0042f570 (CL_SceneWrapper::Begin)
// @verified: emu_ab, wine_hook, host_test
// @vita: yes
extern "C" int32_t CL_THISCALL CL_SceneWrapper_Begin(void* self) {
  if (*reinterpret_cast<const uint8_t*>(self) == 0) {
    return static_cast<int32_t>(0x80004005);
  }
  uintptr_t d3d_dev = CL_GLOBAL_VAR(uintptr_t, g_D3DDeviceGlobal, 0x00b4dbd0);
  if (d3d_dev == 0) {
    return static_cast<int32_t>(0x80004005);
  }
  CL_D3D_ResetAllStates();
  if (CL_GLOBAL_VAR(uint8_t, g_LoopActiveFlag, 0x005bc818) == 1) {
    CL_D3D_ClearBackBuffer();
  }
  return 0;
}

// 0x0042f5a0 FUN_0042f5a0 (CL_SceneWrapper::BeginScene)
// @verified: emu_ab, wine_hook, host_test
// @vita: yes
extern "C" int32_t CL_THISCALL CL_SceneWrapper_BeginScene(void* self) {
  uint8_t* p = reinterpret_cast<uint8_t*>(self);
  if (p[0] == 0) {
    return static_cast<int32_t>(0x80004005);
  }
  uintptr_t d3d_dev = CL_GLOBAL_VAR(uintptr_t, g_D3DDeviceGlobal, 0x00b4dbd0);
  int32_t hr = 0;
#if !defined(CL_VITA)
  typedef int32_t (CL_STDCALL *PFN_BeginScene)(void*);
  void* dev = reinterpret_cast<void*>(d3d_dev);
  void** vt = *reinterpret_cast<void***>(dev);
  hr = reinterpret_cast<PFN_BeginScene>(vt[0x88 / 4])(dev);
#else
  cl_plat_d3d_begin_scene(reinterpret_cast<void*>(d3d_dev));
#endif
  p[1] = 1;
  return hr;
}

// 0x0042f5d0 FUN_0042f5d0 (CL_SceneWrapper::EndScene)
// @verified: emu_ab, wine_hook, host_test
// @vita: yes
extern "C" int32_t CL_THISCALL CL_SceneWrapper_EndScene(void* self) {
  uint8_t* p = reinterpret_cast<uint8_t*>(self);
  if (p[0] == 0) {
    return static_cast<int32_t>(0x80004005);
  }
  uintptr_t d3d_dev = CL_GLOBAL_VAR(uintptr_t, g_D3DDeviceGlobal, 0x00b4dbd0);
#if !defined(CL_VITA)
  typedef int32_t (CL_STDCALL *PFN_EndScene)(void*);
  void* dev = reinterpret_cast<void*>(d3d_dev);
  void** vt = *reinterpret_cast<void***>(dev);
  reinterpret_cast<PFN_EndScene>(vt[0x8c / 4])(dev);
#else
  cl_plat_d3d_end_scene(reinterpret_cast<void*>(d3d_dev));
#endif
  p[1] = 0;
  return 0;
}

// 0x004013b0 FUN_004013b0
// @verified: emu_ab, wine_hook, host_test
// @vita: yes
extern "C" int32_t CL_CDECL CL_BeginFrameD3D(void) {
  uintptr_t fw = CL_GLOBAL_VAR(uintptr_t, g_SubFrameworkMgr, 0x00630bd0);
  if (fw == 0) {
    return static_cast<int32_t>(0x80004005);
  }
  return CL_SceneWrapper_BeginScene(reinterpret_cast<uint8_t*>(fw) + 0x2a5b8);
}

// 0x004013d0 FUN_004013d0
// @verified: emu_ab, wine_hook, host_test
// @vita: yes
extern "C" int32_t CL_CDECL CL_EndFrameD3D(void) {
  uintptr_t fw = CL_GLOBAL_VAR(uintptr_t, g_SubFrameworkMgr, 0x00630bd0);
  if (fw == 0) {
    return static_cast<int32_t>(0x80004005);
  }
  return CL_SceneWrapper_EndScene(reinterpret_cast<uint8_t*>(fw) + 0x2a5b8);
}

// 0x0042f600 FUN_0042f600
// @verified: emu_ab, wine_hook
// @vita: yes
extern "C" int32_t CL_THISCALL CL_SceneWrapper_End(void* self) {
  return (*reinterpret_cast<const uint8_t*>(self) != 0) ? 0 : static_cast<int32_t>(0x80004005);
}

// 0x00402c50 FUN_00402c50
// @verified: emu_ab, wine_hook
// @vita: yes
extern "C" uint32_t CL_CDECL CL_SubFramework0_Tick(void) {
  CL_MainGameTick();
  return 0;
}

// 0x00432820 FUN_00432820 (CL_DebugOverlay_TickTimers00432820)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_THISCALL CL_DebugOverlay_TickTimers00432820(void* self, float dt) {
  uint8_t* p = static_cast<uint8_t*>(self) + 0x10U;
  for (int32_t i = 0; i < 0x10; ++i, p += 8U) {
    float t = 0.0f;
    memcpy(&t, p, 4U);
    if (t != -1.0f) {
      t -= dt;
      memcpy(p, &t, 4U);
      if (t < 0.0f) {
        const float neg1 = -1.0f;
        memcpy(p, &neg1, 4U);
        uint32_t obj_h = 0U;
        memcpy(&obj_h, p + 4U, 4U);
        if (obj_h != 0U) {
#if !defined(CL_VITA)
          void* obj = cl_ptr32_decode<void>(obj_h);
          typedef uint32_t (CL_STDCALL *PFN_Rel)(void*);
          reinterpret_cast<PFN_Rel>((*reinterpret_cast<void***>(obj))[2])(obj);
#endif
          const uint32_t zero = 0U;
          memcpy(p + 4U, &zero, 4U);
        }
      }
    }
  }
}

// 0x00401750 FUN_00401750 (MT_MAIN_FRAMEWORK::FrameMove)
// @verified: emu_ab, wine_hook
// @vita: yes
extern "C" int32_t CL_THISCALL MT_MAIN_FRAMEWORK_FrameMove(void* self) {
  extern void CL_THISCALL CL_SubFw_DestroySlot(void* fw, int32_t slot);
  extern void CL_THISCALL CL_DebugOverlay_FlushD3D00432870(void* self);
  uint8_t* p = reinterpret_cast<uint8_t*>(self);
#if !defined(CL_VITA)
  uint32_t sub0_h = 0U;
  memcpy(&sub0_h, p + 0x2a5acU, 4U);
  if (sub0_h != 0U) {
    void* sub0 = cl_ptr32_decode<void>(sub0_h);
    typedef void (CL_THISCALL *PFN_Slot2)(void*);
    void** vt = *reinterpret_cast<void***>(sub0);
    reinterpret_cast<PFN_Slot2>(vt[2])(sub0);
  }
#endif
  if (p[0x2a5a5] == 0) {
    return 0;
  }

  uintptr_t snd = CL_GLOBAL_VAR(uintptr_t, g_SoundManager, 0x00630bcc);
  if (snd != 0) {
    CL_DebugOverlay_TickTimers00432820(reinterpret_cast<void*>(snd), 2.0f);
  }
  void* scene_wrap = p + 0x2a5b8;
  CL_SceneWrapper_Begin(scene_wrap);
#if !defined(CL_VITA)
  bool ran_slot = false;
  for (int i = 0; i < 2; ++i) {
    uint32_t sh = 0U;
    memcpy(&sh, p + 0x2a5b0U + static_cast<size_t>(i) * 4U, 4U);
    if (sh != 0U) {
      ran_slot = true;
      void* slot_obj = cl_ptr32_decode<void>(sh);
      typedef int32_t (CL_THISCALL *PFN_SubUpdate)(void*);
      uint32_t svt_h = 0U;
      memcpy(&svt_h, slot_obj, 4U);
      void** vt = ((svt_h & 0x80000000U) != 0U)
          ? cl_ptr32_decode<void*>(svt_h)
          : *reinterpret_cast<void***>(slot_obj);
      if (reinterpret_cast<PFN_SubUpdate>(vt[2])(slot_obj) == 1) {
        CL_SubFw_DestroySlot(self, i);
      }
    }
  }
#if defined(CL_WIN32_HOOK)
  (void)ran_slot;
#else
  if (ran_slot == false && cl_globals::g_SubSlot1Active != 0) {
    CL_SubFramework0_Tick();
  }
#endif
#else
  CL_SubFramework0_Tick();
#endif
  snd = CL_GLOBAL_VAR(uintptr_t, g_SoundManager, 0x00630bcc);
  if (snd != 0) {
    CL_DebugOverlay_FlushD3D00432870(reinterpret_cast<void*>(snd));
  }
  CL_SceneWrapper_End(scene_wrap);
  return 0;
}

// 0x004017e0 FUN_004017e0 (MT_MAIN_FRAMEWORK::Render)
// @verified: emu_ab, wine_hook
// @vita: yes
extern "C" int32_t CL_THISCALL MT_MAIN_FRAMEWORK_Render(void* self) {
  uint8_t* p = reinterpret_cast<uint8_t*>(self);
#if !defined(CL_VITA)
  uint32_t sub0_h = 0U;
  memcpy(&sub0_h, p + 0x2a5acU, 4U);
  if (sub0_h != 0U) {
    void* sub0 = cl_ptr32_decode<void>(sub0_h);
    typedef void (CL_THISCALL *PFN_Void)(void*);
    void** vt = *reinterpret_cast<void***>(sub0);
    reinterpret_cast<PFN_Void>(vt[3])(sub0);
    memcpy(&sub0_h, p + 0x2a5acU, 4U);
    sub0 = cl_ptr32_decode<void>(sub0_h);
    vt = *reinterpret_cast<void***>(sub0);
    reinterpret_cast<PFN_Void>(vt[6])(sub0);
  }
  for (int i = 0; i < 2; ++i) {
    uint32_t sh = 0U;
    memcpy(&sh, p + 0x2a5b0U + static_cast<size_t>(i) * 4U, 4U);
    if (sh != 0U) {
      void* slot = cl_ptr32_decode<void>(sh);
      typedef void (CL_THISCALL *PFN_SubRender)(void*);
      uint32_t svt_h = 0U;
      memcpy(&svt_h, slot, 4U);
      void** vt = ((svt_h & 0x80000000U) != 0U)
          ? cl_ptr32_decode<void*>(svt_h)
          : *reinterpret_cast<void***>(slot);
      reinterpret_cast<PFN_SubRender>(vt[3])(slot);
    }
  }
#else
  (void)p;
#endif
  return 0;
}

// 0x00405f20 FUN_00405f20 (CL_Sound_StopStreamSlot00405f20)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Sound_StopStreamSlot00405f20(int32_t group, int32_t slot) {
  extern void*   CL_CDECL CL_IKSound_GetInstance(void);
  extern int32_t CL_CDECL CL_Bgm_TrackToBankId(uint32_t track_code);
  if (CL_GLOBAL_VAR(uint8_t, g_SoundEnabled, 0x00670971) == 0U ||
      group < 0 || group >= 2 || slot < 0 || slot >= 2) {
    return;
  }
  const int32_t idx = slot + group * 2;
  uint32_t* bgm_pause = CL_GLOBAL_PTR(uint32_t, g_BgmPausedFlag, 0x006327a4);
  if (bgm_pause[idx] == 0U) {
    return;
  }
  uint32_t* ch_st = CL_GLOBAL_PTR(uint32_t, g_Unk0066ff78, 0x0066ff78);
  uint32_t* bgm_trk = CL_GLOBAL_PTR(uint32_t, g_BgmCurrentTrack, 0x00670960);
  uint8_t* bank_flags = reinterpret_cast<uint8_t*>(
      &CL_GLOBAL_VAR(uint32_t, g_Unk006700a8, 0x006700a8));
#if !defined(CL_VITA)
  void* st = cl_ptr32_decode<void>(ch_st[idx]);
  void** st_vt = *reinterpret_cast<void***>(st);
  typedef void (CL_THISCALL *PFN_StopStream)(void*);
  reinterpret_cast<PFN_StopStream>(st_vt[0x24 / 4])(st);
  cl_plat_sleep_ms(100U);
  void* mgr = CL_IKSound_GetInstance();
  void** mgr_vt = *reinterpret_cast<void***>(mgr);
  typedef void (CL_THISCALL *PFN_MgrU32)(void*, uint32_t);
  reinterpret_cast<PFN_MgrU32>(mgr_vt[0x28 / 4])(mgr, bgm_pause[idx]);
  if (bank_flags[idx] == 1U) {
    const int32_t bank = CL_Bgm_TrackToBankId(bgm_trk[idx]);
    if (bank != -1) {
      void* mgr2 = CL_IKSound_GetInstance();
      void** mgr2_vt = *reinterpret_cast<void***>(mgr2);
      reinterpret_cast<PFN_MgrU32>(mgr2_vt[0x68 / 4])(mgr2, static_cast<uint32_t>(bank));
    }
    bank_flags[idx] = 0U;
  }
#else
  (void)CL_IKSound_GetInstance();
  if (bank_flags[idx] == 1U) {
    const int32_t bank = CL_Bgm_TrackToBankId(bgm_trk[idx]);
    if (bank != -1) {
      (void)CL_IKSound_GetInstance();
    }
    bank_flags[idx] = 0U;
  }
#endif
  ch_st[idx] = 0U;
  bgm_pause[idx] = 0U;
  bgm_trk[idx] = 0U;
}

// 0x00405ef0 FUN_00405ef0 (CL_Sound_StopAllStreams00405ef0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Sound_StopAllStreams00405ef0(void) {
  if (CL_GLOBAL_VAR(uint8_t, g_SoundEnabled, 0x00670971) != 0U) {
    for (int32_t g = 0; g < 2; ++g) {
      for (int32_t s = 0; s < 2; ++s) {
        CL_Sound_StopStreamSlot00405f20(g, s);
      }
    }
  }
}

// 0x00405d00 FUN_00405d00 (CL_Sound_Shutdown00405d00)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Sound_Shutdown00405d00(void) {
#if !defined(CL_VITA)
  extern void     CL_CDECL CL_SoundObj_ResetWrap_00556570(void);
  extern uint32_t CL_CDECL CL_IKSound_Shutdown_00556490(void);
#endif
  if (CL_GLOBAL_VAR(uint8_t, g_SoundEnabled, 0x00670971) != 0U) {
    CL_Sound_StopAllStreams00405ef0();
#if !defined(CL_VITA)
    if (CL_GLOBAL_VAR(uint8_t, g_Sound3DMode_00670972, 0x00670972) == 1U) {
      CL_SoundObj_ResetWrap_00556570();
    }
    CL_IKSound_Shutdown_00556490();
#endif
    CL_GLOBAL_VAR(uint8_t, g_SoundEnabled, 0x00670971) = 0U;
  }
}

// 0x00405cc0 FUN_00405cc0 (CL_Sound_ProbeDirectSound00405cc0)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Sound_ProbeDirectSound00405cc0(void) {
#if !defined(CL_VITA)
  void* ds = nullptr;
  const int32_t hr = cl_plat_dsound_create8(&ds);
  if (hr < 0 || ds == nullptr) { /* 0x405cd7: test/jge; 0x405ce3: test %eax,%eax; jne 0x405ceb */
    return 0U;
  }
  void** vt = *reinterpret_cast<void***>(ds);
  typedef uint32_t (CL_STDCALL *PFN_Rel)(void*);
  reinterpret_cast<PFN_Rel>(vt[2])(ds);
  return 1U;
#else
  return 1U;
#endif
}

// 0x00405bb0 FUN_00405bb0 (CL_Sound_Init00405bb0)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t CL_CDECL CL_Sound_Init00405bb0(uint32_t hwnd_val) {
#if !defined(CL_VITA)
  extern uint8_t  CL_CDECL CL_IKSound_Init_005561a0(const uint32_t* init_cfg);
  extern void     CL_CDECL CL_IKSound_Set3DListener_00556560(const uint32_t* params);
  extern uint32_t CL_CDECL CL_SndMgr_GetField00_00556080(void);
#endif
  uint32_t* cfg = CL_GLOBAL_PTR(uint32_t, g_SoundInitCfg_0066ff88, 0x0066ff88);
  cfg[3] = hwnd_val;
  cfg[5] = (CL_GLOBAL_VAR(uint8_t, g_Sound3DMode_00670972, 0x00670972) == 1U) ? 1U : 0U;
  cfg[1] = 0x40U;
  cfg[2] = 0x20U;
  CL_GLOBAL_VAR(int32_t, g_SoundMaxChCap_0066ff90, 0x0066ff90) = 0x20;
  cfg[4] = 1U;
  if (CL_Sound_ProbeDirectSound00405cc0() == 0U) {
    CL_GLOBAL_VAR(uint8_t, g_SoundEnabled, 0x00670971) = 0U;
    cl_plat_message_box(nullptr, "There is No SoundCard. Errors may occur.", "Chaos Legion", 0U);
    return 0U;
  }
#if !defined(CL_VITA)
  const uint8_t ok = CL_IKSound_Init_005561a0(cfg);
  if (ok == 0U) {
    CL_GLOBAL_VAR(uint8_t, g_SoundEnabled, 0x00670971) = 0U;
    return 0U;
  }
  CL_GLOBAL_VAR(uint8_t, g_SoundEnabled, 0x00670971) = 1U;
  if (CL_GLOBAL_VAR(uint8_t, g_Sound3DMode_00670972, 0x00670972) == 1U) {
    const uint32_t lparams[4] = { 0x44160000U, 0x3c23d70aU, 0x3f800000U, 0x3f800000U };
    CL_IKSound_Set3DListener_00556560(lparams);
  }
  const uint32_t ds_h = CL_SndMgr_GetField00_00556080();
  void* ds = cl_ptr32_decode<void>(ds_h);
  uint32_t caps[24] = {};
  caps[0] = 0x60U;
  CL_GLOBAL_VAR(uint8_t, g_SoundEaxCaps_00670970, 0x00670970) = 0U;
  void** ds_vt = *reinterpret_cast<void***>(ds);
  typedef int32_t (CL_STDCALL *PFN_GetCaps)(void*, void*);
  if (reinterpret_cast<PFN_GetCaps>(ds_vt[0x10 / 4])(ds, caps) == 0 && (caps[1] & 0x40U) != 0U) {
    CL_GLOBAL_VAR(uint8_t, g_SoundEaxCaps_00670970, 0x00670970) = 1U;
  }
  return ok;
#else
  CL_GLOBAL_VAR(uint8_t, g_SoundEnabled, 0x00670971) = 1U;
  CL_GLOBAL_VAR(uint8_t, g_SoundEaxCaps_00670970, 0x00670970) = 0U;
  return 1U;
#endif
}

// 0x00403a30 FUN_00403a30 (CL_Movie_Shutdown00403a30)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Movie_Shutdown00403a30(void) {
  CL_GLOBAL_VAR(uint8_t, g_Title3DLogoEnabled, 0x006324d8) = 0U;
}

// 0x004039b0 FUN_004039b0 (CL_Movie_InitInner004039b0)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t CL_CDECL CL_Movie_InitInner004039b0(uint32_t pd3d_dev, uint32_t hwnd_val) {
#if !defined(CL_VITA)
  extern uint32_t CL_CDECL CL_VorbisMgr_Shutdown_0056fd70(void);
  extern uint32_t CL_CDECL CL_VorbisMgr_Call0C_0056fdb0(uint32_t arg);
  extern uint8_t  CL_CDECL CL_HetimaMovie_Init_0056fc70(const void* init_params);
  const uint32_t params[2] = { pd3d_dev, hwnd_val };
  CL_VorbisMgr_Shutdown_0056fd70();
  const uint8_t ok = CL_HetimaMovie_Init_0056fc70(params);
  if (ok == 0U) {
    CL_GLOBAL_VAR(uint8_t, g_Title3DLogoEnabled, 0x006324d8) = 0U;
    return 0U;
  }
  CL_GLOBAL_VAR(uint8_t, g_Title3DLogoEnabled, 0x006324d8) = 1U;
  char cwd[256] = {};
  if (cl_plat_get_cwd(cwd, 0x100) != 0) {
    CL_VorbisMgr_Call0C_0056fdb0(cl_ptr32_encode(cwd));
  }
  return 1U;
#else
  (void)pd3d_dev;
  (void)hwnd_val;
  CL_GLOBAL_VAR(uint8_t, g_Title3DLogoEnabled, 0x006324d8) = 1U;
  return 1U;
#endif
}

// 0x00403a40 FUN_00403a40 (CL_Movie_Init00403a40)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Movie_Init00403a40(uint32_t pd3d_dev, uint32_t hwnd_val) {
  CL_Movie_InitInner004039b0(pd3d_dev, hwnd_val);
}

// 0x00432710 FUN_00432710 (CL_DebugOverlaySlot_Dtor00432710)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_THISCALL CL_DebugOverlaySlot_Dtor00432710(void* self) {
  uint32_t* p = static_cast<uint32_t*>(self);
  p[0] = 0xbf800000U;
  p[1] = 0U;
}

// 0x004327c0 FUN_004327c0 (CL_DebugOverlay_ReleaseRes004327c0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_THISCALL CL_DebugOverlay_ReleaseRes004327c0(void* self) {
  uint8_t* p = static_cast<uint8_t*>(self);
  if (p[0x0c] != 0U) {
#if !defined(CL_VITA)
    typedef uint32_t (CL_STDCALL *PFN_Rel)(void*);
    uint32_t h90 = 0U;
    memcpy(&h90, p + 0x90U, 4U);
    if (h90 != 0U) {
      void* o = cl_ptr32_decode<void>(h90);
      reinterpret_cast<PFN_Rel>((*reinterpret_cast<void***>(o))[2])(o);
      const uint32_t zero = 0U;
      memcpy(p + 0x90U, &zero, 4U);
    }
    uint32_t h2718 = 0U;
    memcpy(&h2718, p + 0x2718U, 4U);
    if (h2718 != 0U) {
      void* o = cl_ptr32_decode<void>(h2718);
      reinterpret_cast<PFN_Rel>((*reinterpret_cast<void***>(o))[2])(o);
      const uint32_t zero = 0U;
      memcpy(p + 0x2718U, &zero, 4U);
    }
    uint32_t h8 = 0U;
    memcpy(&h8, p + 8U, 4U);
    if (h8 != 0U) {
      cl_plat_delete_gdi_object(h8);
    }
#else
    const uint32_t zero = 0U;
    memcpy(p + 0x90U, &zero, 4U);
    memcpy(p + 0x2718U, &zero, 4U);
#endif
    p[0x0c] = 0U;
  }
}

// 0x00432730 FUN_00432730 (CL_DebugOverlay_Dtor00432730)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_THISCALL CL_DebugOverlay_Dtor00432730(void* self) {
  extern void CL_CDECL CL_Movie_ResetBuf00432790(uint8_t* self);
  CL_DebugOverlay_ReleaseRes004327c0(self);
  CL_Movie_ResetBuf00432790(static_cast<uint8_t*>(self));
  uint8_t* slot = static_cast<uint8_t*>(self) + 0x10U;
  for (int32_t i = 0; i < 0x10; ++i, slot += 8U) {
    CL_DebugOverlaySlot_Dtor00432710(slot);
  }
}

extern "C" uint32_t CL_THISCALL CL_D3D_ApplyWindowRect00402110(void* self, const int32_t* size_wh);

// 0x00401b00 FUN_00401b00 (MT_MAIN_FRAMEWORK::PostDeviceFrameworkInit)
// @verified: emu_ab, wine_hook
// @vita: yes
extern "C" int32_t CL_THISCALL MT_MAIN_FRAMEWORK_PostDeviceFrameworkInit(void* self, void* hInstance) {
  uint8_t* p = reinterpret_cast<uint8_t*>(self);
  CL_GLOBAL_VAR(uintptr_t, g_AppHInstance, 0x00630bb4) = reinterpret_cast<uintptr_t>(hInstance);

  uintptr_t hwnd_val = *reinterpret_cast<const uint32_t*>(p + 0x2a3cc);
  CL_ResetStartupError(hwnd_val);

#if !defined(CL_VITA)
  cl_plat_setup_app_window(self, hInstance);
  CL_Sound_Init00405bb0(static_cast<uint32_t>(hwnd_val));
  cl_plat_show_update_window(static_cast<uint32_t>(hwnd_val));
#endif
  CL_SceneWrapper_Init(p + 0x2a5b8);
#if !defined(CL_VITA)
  if (*reinterpret_cast<int32_t*>(p + 0x2a384) == 1) {
    CL_GLOBAL_VAR(uint32_t, g_ScreenSaverDisabledFlag, 0x00630bd4) = static_cast<uint32_t>(CL_QueryCleanBoot());
    int32_t sz[2] = {
      static_cast<int32_t>(CL_GLOBAL_VAR(uint32_t, g_ScreenW, 0x00630ba0)),
      static_cast<int32_t>(CL_GLOBAL_VAR(uint32_t, g_ScreenH, 0x00630ba4))
    };
    CL_D3D_ApplyWindowRect00402110(self, sz);
  } else {
    CL_GLOBAL_VAR(uint32_t, g_ScreenSaverDisabledFlag, 0x00630bd4) = 0;
  }
#endif

  uintptr_t old_input = CL_GLOBAL_VAR(uintptr_t, g_InputManager, 0x00630bc8);
  if (old_input != 0) {
    CL_InputMgr_Dtor(reinterpret_cast<void*>(old_input));
#if defined(CL_WIN32_HOOK)
    CL_ORIG_CALL(void, CL_CDECL, cl_free, 0x0057c85a, void*)(reinterpret_cast<void*>(old_input));
#else
    free(reinterpret_cast<void*>(old_input));
#endif
    CL_GLOBAL_VAR(uintptr_t, g_InputManager, 0x00630bc8) = 0;
  }

#if defined(CL_WIN32_HOOK)
  void* mem = CL_ORIG_CALL(void*, CL_CDECL, cl_new, 0x0057c865, uint32_t)(0x340);
#else
  void* mem = calloc(1, 0x360);
#endif
  void* input_mgr = mem ? CL_InputMgr_Ctor(mem) : nullptr;
  CL_GLOBAL_VAR(uintptr_t, g_InputManager, 0x00630bc8) = reinterpret_cast<uintptr_t>(input_mgr);

  const uint8_t ok = CL_InputMgr_Init(
      input_mgr, static_cast<uint32_t>(hwnd_val), 3, "Chaos Legion Map");
  if (ok == 0) {
    return static_cast<int32_t>(0x80004005);
  }

#if !defined(CL_VITA)
  uint32_t pd3d_dev = *reinterpret_cast<uint32_t*>(p + 0x2a3d8);
  CL_Movie_Init00403a40(pd3d_dev, static_cast<uint32_t>(hwnd_val));
#endif

  p[0x2a5a4] = 1;
  Init_CL_MainFrameWork();
  return 0;
}

// 0x00401a40 FUN_00401a40 (MT_MAIN_FRAMEWORK::FinalCleanup)
// @verified: emu_ab, wine_hook
// @vita: yes
extern "C" void CL_THISCALL MT_MAIN_FRAMEWORK_FinalCleanup(void* self) {
  extern void CL_THISCALL CL_SubFw_DestroySlot(void* fw, int32_t slot);
  extern void CL_CDECL    CL_D3DApp_ReleaseSubObj00401cc0(void* app_ptr, int32_t slot);
  extern uint32_t CL_CDECL CL_Pad_SetVibration(int32_t, int32_t, int32_t, int32_t, int32_t);
  uint8_t* p = reinterpret_cast<uint8_t*>(self);
  CL_DestroySubFrameworkSlot1();
  CL_SceneWrapper_ClearRenderTargets(p + 0x2a5b8);
  for (int32_t i = 0; i < 2; ++i) {
    CL_SubFw_DestroySlot(self, i);
  }
  CL_D3DApp_ReleaseSubObj00401cc0(self, 0);
  CL_Movie_Shutdown00403a30(); // 0x00401a6d calls 0x00403a60 (jmp 0x00403a30)
  CL_Sound_Shutdown00405d00();

  uintptr_t snd = CL_GLOBAL_VAR(uintptr_t, g_SoundManager, 0x00630bcc);
  if (snd != 0) {
    CL_DebugOverlay_Dtor00432730(reinterpret_cast<void*>(snd));
#if defined(CL_WIN32_HOOK)
    CL_ORIG_CALL(void, CL_CDECL, cl_free, 0x0057c85a, void*)(reinterpret_cast<void*>(snd));
#else
    free(reinterpret_cast<void*>(snd));
#endif
    CL_GLOBAL_VAR(uintptr_t, g_SoundManager, 0x00630bcc) = 0;
  }
  uintptr_t inp = CL_GLOBAL_VAR(uintptr_t, g_InputManager, 0x00630bc8);
  if (inp != 0) {
    CL_InputMgr_Dtor(reinterpret_cast<void*>(inp));
#if defined(CL_WIN32_HOOK)
    CL_ORIG_CALL(void, CL_CDECL, cl_free, 0x0057c85a, void*)(reinterpret_cast<void*>(inp));
#else
    free(reinterpret_cast<void*>(inp));
#endif
    CL_GLOBAL_VAR(uintptr_t, g_InputManager, 0x00630bc8) = 0;
  }
  CL_ShowCursorOnce();
  MT_MAIN_FRAMEWORK_ResetFlags(self);
#if !defined(CL_VITA)
  cl_plat_co_uninit();
  (void)CL_Pad_SetVibration(0, 0, 0, 0, 0);
#endif
}

// 0x00553780 FUN_00553780 (D3DUtil_SetDeviceCursor)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL D3DUtil_SetDeviceCursor(void* pd3d_dev, void* hcursor) {
#if !defined(CL_VITA)
  uint32_t info[5] = {};
  int32_t hr = static_cast<int32_t>(0x80004005U);
  void* surf = nullptr;
  uint32_t* mask_px = nullptr;
  uint32_t* color_px = nullptr;
  const uint32_t hcur_u32 = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(hcursor));

  if (cl_plat_get_icon_info(hcur_u32, info) != 0) {
    int32_t bw = 0;
    int32_t bh = 0;
    if (cl_plat_get_bitmap_dims(info[3], &bw, &bh) != 0) {
      const int32_t is_bw = (info[4] == 0U) ? 1 : 0;
      const int32_t h = is_bw ? static_cast<int32_t>(static_cast<uint32_t>(bh) >> 1) : bh;
      void** dev_vt = *reinterpret_cast<void***>(pd3d_dev);
      typedef int32_t (CL_STDCALL *PFN_CreateImgSurf)(void*, uint32_t, uint32_t, uint32_t, void**);
      hr = reinterpret_cast<PFN_CreateImgSurf>(dev_vt[0x6c / 4])(
          pd3d_dev, static_cast<uint32_t>(bw), static_cast<uint32_t>(h), 0x15U, &surf);
      if (hr >= 0) {
        mask_px = static_cast<uint32_t*>(malloc(static_cast<size_t>(bw * bh) * 4U));
        cl_plat_get_dibits32(info[3], static_cast<uint32_t>(bw), static_cast<uint32_t>(bh), mask_px);
        if (is_bw == 0) {
          color_px = static_cast<uint32_t*>(malloc(static_cast<size_t>(bw * h) * 4U));
          cl_plat_get_dibits32(info[4], static_cast<uint32_t>(bw), static_cast<uint32_t>(h), color_px);
        }
        struct CL_LockedRect {
          int32_t pitch;
          void*   bits;
        } lr = {};
        void** surf_vt = *reinterpret_cast<void***>(surf);
        typedef int32_t (CL_STDCALL *PFN_Lock)(void*, void*, const void*, uint32_t);
        typedef int32_t (CL_STDCALL *PFN_Unlock)(void*);
        reinterpret_cast<PFN_Lock>(surf_vt[0x24 / 4])(surf, &lr, nullptr, 0U);
        uint32_t* dst = static_cast<uint32_t*>(lr.bits);
        int32_t src_row = (h - 1) * bw;
        int32_t msk_row = (bh - 1) * bw;
        int32_t dst_row = 0;
        for (int32_t y = 0; y < h; ++y) {
          for (int32_t x = 0; x < bw; ++x) {
            uint32_t col_val = 0U;
            uint32_t msk_val = 0U;
            if (is_bw != 0) {
              col_val = mask_px[src_row + x];
              msk_val = mask_px[msk_row + x];
            } else {
              col_val = color_px[src_row + x];
              msk_val = mask_px[src_row + x];
            }
            dst[dst_row + x] = (msk_val == 0U) ? (col_val | 0xff000000U) : 0U;
          }
          src_row -= bw;
          msk_row -= bw;
          dst_row += bw;
        }
        reinterpret_cast<PFN_Unlock>(surf_vt[0x28 / 4])(surf);
        typedef int32_t (CL_STDCALL *PFN_SetCurProps)(void*, uint32_t, uint32_t, void*);
        hr = reinterpret_cast<PFN_SetCurProps>(dev_vt[0x28 / 4])(pd3d_dev, info[1], info[2], surf);
        if (hr >= 0) {
          hr = 0;
        }
      }
    }
  }
  if (info[3] != 0U) {
    cl_plat_delete_gdi_object(info[3]);
  }
  if (info[4] != 0U) {
    cl_plat_delete_gdi_object(info[4]);
  }
  if (color_px != nullptr) { /* 0x553a7f: test %eax,%eax; je 0x553a8c */
    free(color_px);
  }
  if (mask_px != nullptr) { /* 0x553a90: test %eax,%eax; je 0x553a9d */
    free(mask_px);
  }
  if (surf != nullptr) { /* 0x553aa1: test %eax,%eax; je 0x553aab */
    typedef uint32_t (CL_STDCALL *PFN_Rel)(void*);
    reinterpret_cast<PFN_Rel>((*reinterpret_cast<void***>(surf))[2])(surf);
  }
  return hr;
#else
  (void)pd3d_dev;
  (void)hcursor;
  return 0;
#endif
}

// 0x0053efe0 FUN_0053efe0 (CD3DApplication::Resize3DEnvironment)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_THISCALL CD3DApplication_Resize3DEnvironment(void* self) {
#if defined(CL_VITA)
  (void)self;
  cl_plat_d3d_sync_render_opts();
  return 0;
#else
  uint8_t* p = reinterpret_cast<uint8_t*>(self);
  typedef int32_t (CL_THISCALL *PFN_VCall)(void*);
  uint32_t self_vt_h = 0U;
  memcpy(&self_vt_h, self, sizeof(self_vt_h));
  void** self_vt = cl_ptr32_decode<void*>(self_vt_h);
  int32_t hr = reinterpret_cast<PFN_VCall>(self_vt[7])(self); // InvalidateDeviceObjects (+0x1c)
  if (hr < 0) return hr;
  uint32_t dev_h = 0U;
  memcpy(&dev_h, p + 0x2a3d8, sizeof(dev_h));
  void* pd3d_dev = cl_ptr32_decode<void>(dev_h);
  typedef int32_t (CL_STDCALL *PFN_Reset)(void*, void*);
  void** dev_vt = *reinterpret_cast<void***>(pd3d_dev);
  hr = reinterpret_cast<PFN_Reset>(dev_vt[14])(pd3d_dev, p + 0x2a398);
  if (hr < 0) return hr;
  void* back_buf = nullptr;
  typedef int32_t (CL_STDCALL *PFN_GetBackBuffer)(void*, uint32_t, uint32_t, void**);
  reinterpret_cast<PFN_GetBackBuffer>(dev_vt[16])(pd3d_dev, 0U, 0U, &back_buf);
  typedef int32_t (CL_STDCALL *PFN_GetDesc)(void*, void*);
  typedef uint32_t (CL_STDCALL *PFN_Release)(void*);
  void** bb_vt = *reinterpret_cast<void***>(back_buf);
  reinterpret_cast<PFN_GetDesc>(bb_vt[8])(back_buf, p + 0x2a4b0);
  reinterpret_cast<PFN_Release>(bb_vt[2])(back_buf);
  if (*reinterpret_cast<int32_t*>(p + 0x2a5a0) != 0 &&
      *reinterpret_cast<int32_t*>(p + 0x2a384) == 0) {
    const uint32_t hwnd = *reinterpret_cast<const uint32_t*>(p + 0x2a3cc);
    const uint32_t hcur = cl_plat_get_class_cursor(hwnd);
    D3DUtil_SetDeviceCursor(pd3d_dev, reinterpret_cast<void*>(static_cast<uintptr_t>(hcur)));
    typedef int32_t (CL_STDCALL *PFN_ShowCursor)(void*, int32_t);
    reinterpret_cast<PFN_ShowCursor>(dev_vt[12])(pd3d_dev, 1);
  }
  hr = reinterpret_cast<PFN_VCall>(self_vt[4])(self); // RestoreDeviceObjects (+0x10)
  if (hr < 0) return hr;
  if (*reinterpret_cast<int32_t*>(p + 0x2a390) == 0) {
    *reinterpret_cast<int32_t*>(p + 0x2a394) = 1;
    DXUtil_Timer(1);
    DXUtil_Timer(2);
  }
  return 0;
#endif
}

// 0x0053fcb0 FUN_0053fcb0 (CD3DApplication::Render3DEnvironment)
// @verified: emu_ab, wine_hook, host_test
// @vita: yes
extern "C" int32_t CL_THISCALL CD3DApplication_Render3DEnvironment(void* self) {
  uint8_t* p = reinterpret_cast<uint8_t*>(self);
#if !defined(CL_VITA)
  uint32_t dev_h = 0U;
  memcpy(&dev_h, p + 0x2a3d8U, 4U);
  const bool has_com_dev = (dev_h > 1U);
  if (has_com_dev) {
    void* pd3d_dev = cl_ptr32_decode<void>(dev_h);
    typedef int32_t (CL_STDCALL *PFN_TestCooperativeLevel)(void*);
    void** dev_vt = *reinterpret_cast<void***>(pd3d_dev);
    const int32_t hr = reinterpret_cast<PFN_TestCooperativeLevel>(dev_vt[3])(pd3d_dev);
    if (hr < 0) {
      if (static_cast<uint32_t>(hr) == 0x88760868U) { // D3DERR_DEVICELOST
        return 0;
      }
      if (static_cast<uint32_t>(hr) != 0x88760869U) { // D3DERR_DEVICENOTRESET
        return hr;
      }
      if (*reinterpret_cast<int32_t*>(p + 0x2a384) != 0) {
        uint32_t d3d_h = 0U;
        memcpy(&d3d_h, p + 0x2a3d4U, 4U);
        void* pd3d = cl_ptr32_decode<void>(d3d_h);
        const uint32_t adapter = *reinterpret_cast<uint32_t*>(p + 0x2a380);
        typedef int32_t (CL_STDCALL *PFN_GetDisplayMode)(void*, uint32_t, void*);
        void** d3d_vt = *reinterpret_cast<void***>(pd3d);
        uint32_t* ad_mode = reinterpret_cast<uint32_t*>(p + 4U + adapter * 0x438cU + 0x42cU);
        reinterpret_cast<PFN_GetDisplayMode>(d3d_vt[8])(pd3d, adapter, ad_mode);
        *reinterpret_cast<uint32_t*>(p + 0x2a3a0) = ad_mode[3];
      }
      return CD3DApplication_Resize3DEnvironment(self);
    }
  }
#else
  const bool has_com_dev = false;
  if (*reinterpret_cast<int32_t*>(p + 0x2a380) == -999) {
    return CD3DApplication_Resize3DEnvironment(self);
  }
#endif

  const float fAppTime = DXUtil_Timer(5);
  const float fElapsedTime = DXUtil_Timer(6);

  const uint32_t frame_moving = *reinterpret_cast<uint32_t*>(p + 0x2a390);
  const uint32_t single_step = *reinterpret_cast<uint32_t*>(p + 0x2a394);
  if (fElapsedTime == 0.0f && frame_moving != 0U) {
    return 0;
  }
  if (frame_moving != 0U || single_step != 0U) {
    *reinterpret_cast<float*>(p + 0x2a4fc) = fElapsedTime;
    *reinterpret_cast<float*>(p + 0x2a4f8) = fAppTime;
    int32_t hr = 0;
#if !defined(CL_VITA)
    if (has_com_dev) {
      typedef int32_t (CL_THISCALL *PFN_VCall)(void*);
      uint32_t svt_h = 0U;
      memcpy(&svt_h, self, 4U);
      void** self_vt = cl_ptr32_decode<void*>(svt_h);
      hr = reinterpret_cast<PFN_VCall>(self_vt[5])(self); // FrameMove (+0x14)
    } else {
      hr = MT_MAIN_FRAMEWORK_FrameMove(self);
    }
#else
    hr = MT_MAIN_FRAMEWORK_FrameMove(self);
#endif
    if (hr < 0) return hr;
    *reinterpret_cast<uint32_t*>(p + 0x2a394) = 0;
  }

  int32_t rhr = 0;
#if !defined(CL_VITA)
  if (has_com_dev) {
    typedef int32_t (CL_THISCALL *PFN_VCall)(void*);
    uint32_t svt_h = 0U;
    memcpy(&svt_h, self, 4U);
    void** self_vt = cl_ptr32_decode<void*>(svt_h);
    rhr = reinterpret_cast<PFN_VCall>(self_vt[6])(self); // Render (+0x18)
  } else {
    rhr = MT_MAIN_FRAMEWORK_Render(self);
  }
#else
  rhr = MT_MAIN_FRAMEWORK_Render(self);
#endif
  if (rhr < 0) {
    return rhr;
  }

  const float fTime = DXUtil_Timer(4);
  uint32_t& dwFrames = CL_GLOBAL_VAR(uint32_t, g_D3DFpsFrames, 0x00b4db5c);
  float& fLastTime = CL_GLOBAL_VAR(float, g_D3DLastFpsTime, 0x00b4db58);
  ++dwFrames;
  if (fTime - fLastTime > 1.0f) {
    const float fps = static_cast<float>(dwFrames) / (fTime - fLastTime);
    *reinterpret_cast<float*>(p + 0x2a500) = fps;
    dwFrames = 0;
    fLastTime = fTime;
#if !defined(CL_VITA)
    if (has_com_dev) {
      uint32_t d3d_h = 0U;
      memcpy(&d3d_h, p + 0x2a3d4U, 4U);
      void* pd3d = cl_ptr32_decode<void>(d3d_h);
      const uint32_t adapter = *reinterpret_cast<uint32_t*>(p + 0x2a380);
      uint32_t mode[4] = {};
      typedef int32_t (CL_STDCALL *PFN_GetDisplayMode)(void*, uint32_t, void*);
      void** d3d_vt = *reinterpret_cast<void***>(pd3d);
      reinterpret_cast<PFN_GetDisplayMode>(d3d_vt[8])(pd3d, adapter, mode);
      const int bpp = (mode[3] == 0x16U) ? 32 : 16;
      char* stats = reinterpret_cast<char*>(p + 0x2a55e);
      snprintf(stats, 90, "%.02f fps (%dx%dx%d)",
               static_cast<double>(fps),
               *reinterpret_cast<int32_t*>(p + 0x2a4c8),
               *reinterpret_cast<int32_t*>(p + 0x2a4cc),
               bpp);
      if (*reinterpret_cast<uint32_t*>(p + 0x2a58c) != 0U) {
        uint32_t* s = static_cast<uint32_t*>(self);
        const uint32_t dv = s[adapter * 0x10e3U + 0x10e3U];
        const uint32_t base = adapter * 0x10e3U + dv * 0x32aU;
        const uint32_t ds_fmt = s[base + s[base + 0x438U] * 5U + 0x14eU];
        switch (ds_fmt) {
          case 0x47U: strcat(stats, " (D32)"); break;
          case 0x49U: strcat(stats, " (D15S1)"); break;
          case 0x4bU: strcat(stats, " (D24S8)"); break;
          case 0x4dU: strcat(stats, " (D24X8)"); break;
          case 0x4fU: strcat(stats, " (D24X4S4)"); break;
          case 0x50U: strcat(stats, " (D16)"); break;
          default: break;
        }
      }
    }
#endif
  }
  return 0;
}

// 0x00540040 FUN_00540040 (CD3DApplication::DisplayErrorMsg)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_THISCALL CD3DApplication_DisplayErrorMsg(void* self, int32_t hr, int32_t msg_type) {
  const char* msg = "Generic application error. Enable\ndebug output for detailed information.";
  switch (static_cast<uint32_t>(hr)) {
    case 0x82000001U:
      msg = "Could not initialize Direct3D. You may\nwant to check that the latest version of\nDirectX is correctly installed on your\nsystem.  Also make sure that this program\nwas compiled with header files that match\nthe installed DirectX DLLs.";
      break;
    case 0x82000003U:
      msg = "Could not find any compatible Direct3D\ndevices.";
      break;
    case 0x82000004U:
      msg = "This sample cannot run in a desktop\nwindow with the current display settings.\nPlease change your desktop settings to a\n16- or 32-bit display mode and re-run this\nsample.";
      break;
    case 0x82000005U:
      msg = "No hardware-accelerated Direct3D devices\nwere found.";
      break;
    case 0x82000006U:
      msg = "This sample requires functionality that is\nnot available on your Direct3D hardware\naccelerator.";
      break;
    case 0x82000007U:
      msg = "Your Direct3D hardware accelerator cannot\nrender into a window.\nPress F2 while the app is running to see a\nlist of available devices and modes.";
      break;
    case 0x82000008U:
      msg = "Your Direct3D hardware accelerator cannot\nrender into a window with the current\ndesktop display settings.\nPress F2 while the app is running to see a\nlist of available devices and modes.";
      break;
    case 0x82000009U:
      msg = "This sample requires functionality that is\nnot available on your Direct3D hardware\naccelerator with the current desktop display\nsettings.\nPress F2 while the app is running to see a\nlist of available devices and modes.";
      break;
    case 0x8200000aU:
      msg = "A D3D object has a non-zero reference\ncount (meaning things were not properly\ncleaned up).";
      break;
    case 0x8200000bU:
      msg = "Could not load required media.";
      break;
    case 0x8200000cU:
      msg = "Could not reset the Direct3D device.";
      break;
    case 0x8007000eU:
      msg = "Not enough memory.";
      break;
    case 0x8876017cU:
      msg = "Not enough video memory.";
      break;
    default: break;
  }
  char buf[512];
  snprintf(buf, sizeof(buf), "%s", msg);
  uint8_t* p = reinterpret_cast<uint8_t*>(self);
#if !defined(CL_VITA)
  uint32_t title_h = 0U;
  memcpy(&title_h, p + 0x2a588U, 4U);
  const char* caption = cl_ptr32_decode<const char>(title_h);
  if (msg_type == 1) {
    strncat(buf, "\n\nThis sample will now exit.", sizeof(buf) - strlen(buf) - 1U);
    cl_plat_message_box(nullptr, buf, caption, 0x10U);
    uint32_t hwnd = 0U;
    memcpy(&hwnd, p + 0x2a3ccU, 4U);
    if (hwnd != 0U) {
      cl_plat_send_close(hwnd);
    }
  } else {
    if (msg_type == 2) {
      strncat(buf,
              "\n\nSwitching to the reference rasterizer,\na software device that implements the entire\nDirect3D feature set, but runs very slowly.",
              sizeof(buf) - strlen(buf) - 1U);
    }
    cl_plat_message_box(nullptr, buf, caption, 0x30U);
  }
#else
  (void)p;
  if (msg_type == 1) {
    strncat(buf, "\n\nThis sample will now exit.", sizeof(buf) - strlen(buf) - 1U);
  } else if (msg_type == 2) {
    strncat(buf,
            "\n\nSwitching to the reference rasterizer,\na software device that implements the entire\nDirect3D feature set, but runs very slowly.",
            sizeof(buf) - strlen(buf) - 1U);
  }
#endif
  return hr;
}

// 0x0053e440 FUN_0053e440 (CD3DApplication::FindDepthStencilFormat)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_THISCALL CD3DApplication_FindDepthStencilFormat(
    void* self, uint32_t adapter, uint32_t dev_type, uint32_t target_fmt, uint32_t* out_fmt) {
  uint8_t* p = reinterpret_cast<uint8_t*>(self);
  const uint32_t min_depth = *reinterpret_cast<const uint32_t*>(p + 0x2a590);
  const uint32_t min_stencil = *reinterpret_cast<const uint32_t*>(p + 0x2a594);
#if !defined(CL_VITA)
  uint32_t d3d_h = 0U;
  memcpy(&d3d_h, p + 0x2a3d4U, 4U);
  if (d3d_h != 0U) {
    void* d3d = cl_ptr32_decode<void>(d3d_h);
    void** vt = *reinterpret_cast<void***>(d3d);
    typedef int32_t (CL_STDCALL *PFN_CheckDevFmt)(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
    typedef int32_t (CL_STDCALL *PFN_CheckDSMatch)(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
    auto check_fmt = reinterpret_cast<PFN_CheckDevFmt>(vt[10]);
    auto check_ds = reinterpret_cast<PFN_CheckDSMatch>(vt[12]);
    const uint32_t cands[6][3] = {
        { 0x11U, 1U, 0x50U }, // D3DFMT_D16
        { 0x10U, 2U, 0x49U }, // D3DFMT_D15S1
        { 0x19U, 1U, 0x4dU }, // D3DFMT_D24X8
        { 0x19U, 9U, 0x4bU }, // D3DFMT_D24S8
        { 0x19U, 5U, 0x4fU }, // D3DFMT_D24X4S4
        { 0x21U, 1U, 0x47U }, // D3DFMT_D32
    };
    for (int i = 0; i < 6; ++i) {
      if (min_depth < cands[i][0] && min_stencil < cands[i][1]) {
        if (check_fmt(d3d, adapter, dev_type, target_fmt, 2U, 1U, cands[i][2]) >= 0 &&
            check_ds(d3d, adapter, dev_type, target_fmt, target_fmt, cands[i][2]) >= 0) {
          *out_fmt = cands[i][2];
          return 1U;
        }
      }
    }
    return 0U;
  }
#endif
  (void)adapter;
  (void)dev_type;
  (void)target_fmt;
  *out_fmt = (min_depth < 0x11U && min_stencil == 0U) ? 0x50U : 0x4bU;
  return 1U;
}

#if !defined(CL_VITA)
// helper: D3DDISPLAYMODE qsort comparator for BuildDeviceList
static int cl_d3d_cmp_disp_mode(const void* a_v, const void* b_v) {
  const uint32_t* a = static_cast<const uint32_t*>(a_v);
  const uint32_t* b = static_cast<const uint32_t*>(b_v);
  if (static_cast<int32_t>(a[3]) > static_cast<int32_t>(b[3])) return -1;
  if (static_cast<int32_t>(a[3]) < static_cast<int32_t>(b[3])) return 1;
  if (a[0] < b[0]) return -1;
  if (a[0] > b[0]) return 1;
  if (a[1] < b[1]) return -1;
  if (a[1] > b[1]) return 1;
  return 0;
}
#endif

// 0x0053dd30 FUN_0053dd30 (CD3DApplication::BuildDeviceList)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_THISCALL CD3DApplication_BuildDeviceList(void* self) {
  uint8_t* p = reinterpret_cast<uint8_t*>(self);
#if !defined(CL_VITA)
  uint32_t d3d_h = 0U;
  memcpy(&d3d_h, p + 0x2a3d4U, 4U);
  if (d3d_h != 0U) {
    uint32_t* s = static_cast<uint32_t*>(self);
    void* d3d = cl_ptr32_decode<void>(d3d_h);
    void** d3d_vt = *reinterpret_cast<void***>(d3d);
    uint32_t self_vt_h = 0U;
    memcpy(&self_vt_h, self, 4U);
    void** self_vt = cl_ptr32_decode<void*>(self_vt_h);

    typedef uint32_t (CL_STDCALL *PFN_GetAdapterCount)(void*);
    typedef int32_t (CL_STDCALL *PFN_GetAdapterId)(void*, uint32_t, uint32_t, void*);
    typedef uint32_t (CL_STDCALL *PFN_GetModeCnt)(void*, uint32_t);
    typedef int32_t (CL_STDCALL *PFN_EnumMode)(void*, uint32_t, uint32_t, void*);
    typedef int32_t (CL_STDCALL *PFN_GetDispMode)(void*, uint32_t, void*);
    typedef int32_t (CL_STDCALL *PFN_CheckDevType)(void*, uint32_t, uint32_t, uint32_t, uint32_t, int32_t);
    typedef int32_t (CL_STDCALL *PFN_GetDevCaps)(void*, uint32_t, uint32_t, void*);
    typedef int32_t (CL_THISCALL *PFN_ConfirmDev)(void*, void*, uint32_t, uint32_t);

    static const uint32_t kDevTypes[2] = { 1U, 2U };
    static const char* kDevNames[2] = { "HAL", "REF" };
    int32_t bHALExists = 0;
    int32_t bHALIsWindowedCompatible = 0;
    int32_t bHALIsDesktopCompatible = 0;
    int32_t bHALIsSampleCompatible = 0;

    const uint32_t n_adapters = reinterpret_cast<PFN_GetAdapterCount>(d3d_vt[4])(d3d);
    for (uint32_t ad = 0U; ad < n_adapters; ++ad) {
      uint32_t* ad_ptr = s + s[0xa8df] * 0x10e3U + 1U;
      reinterpret_cast<PFN_GetAdapterId>(d3d_vt[5])(d3d, ad, 0U, ad_ptr);
      reinterpret_cast<PFN_GetDispMode>(d3d_vt[8])(d3d, ad, ad_ptr + 0x10bU);
      ad_ptr[0x10f] = 0U;
      ad_ptr[0x10e2] = 0U;

      uint32_t formats[20] = {};
      uint32_t modes[100][4] = {};
      formats[0] = ad_ptr[0x10e];
      uint32_t num_fmts = 1U;
      uint32_t num_modes = 0U;
      const uint32_t raw_modes = reinterpret_cast<PFN_GetModeCnt>(d3d_vt[6])(d3d, ad);
      for (uint32_t m = 0U; m < raw_modes; ++m) {
        uint32_t dm[4] = {};
        reinterpret_cast<PFN_EnumMode>(d3d_vt[7])(d3d, ad, m, dm);
        if (dm[0] >= 640U && dm[1] >= 400U) {
          uint32_t k = 0U;
          for (; k < num_modes; ++k) {
            if (modes[k][0] == dm[0] && modes[k][1] == dm[1] && modes[k][3] == dm[3]) break;
          }
          if (k == num_modes && num_modes < 100U) {
            modes[num_modes][0] = dm[0];
            modes[num_modes][1] = dm[1];
            modes[num_modes][2] = 0U;
            modes[num_modes][3] = dm[3];
            ++num_modes;
            uint32_t f = 0U;
            for (; f < num_fmts; ++f) {
              if (formats[f] == dm[3]) break;
            }
            if (f == num_fmts && num_fmts < 20U) {
              formats[num_fmts++] = dm[3];
            }
          }
        }
      }
      qsort(modes, num_modes, sizeof(modes[0]), cl_d3d_cmp_disp_mode);

      for (uint32_t d = 0U; d < 2U; ++d) {
        uint32_t* dev = ad_ptr + 0x110U + ad_ptr[0x10f] * 0x32aU;
        dev[0] = kDevTypes[d];
        reinterpret_cast<PFN_GetDevCaps>(d3d_vt[13])(d3d, ad, dev[0], dev + 1);
        dev[0x36] = cl_ptr32_encode(kDevNames[d]);
        dev[0x38] = 0U;
        dev[0x327] = 0U;
        dev[0x37] = 0U;
        dev[0x328] = 0U;
        dev[0x329] = 0U;

        int32_t confirmed[20] = {};
        uint32_t beh[20] = {};
        uint32_t ds_fmts[20] = {};
        for (uint32_t f = 0U; f < num_fmts; ++f) {
          ds_fmts[f] = 0U;
          confirmed[f] = 0;
          if (reinterpret_cast<PFN_CheckDevType>(d3d_vt[9])(d3d, ad, dev[0], formats[f], formats[f], 0) >= 0) {
            if (dev[0] == 1U) {
              bHALExists = 1;
              if ((dev[4] & 0x80000U) != 0U) {
                bHALIsWindowedCompatible = 1;
                if (f == 0U) bHALIsDesktopCompatible = 1;
              }
            }
            if ((dev[8] & 0x10000U) != 0U) {
              if ((dev[8] & 0x100000U) != 0U) {
                beh[f] = 0x50U;
                if (reinterpret_cast<PFN_ConfirmDev>(self_vt[1])(self, dev + 1, 0x50U, formats[f]) >= 0) {
                  confirmed[f] = 1;
                }
              }
              if (confirmed[f] == 0) {
                beh[f] = 0x40U;
                if (reinterpret_cast<PFN_ConfirmDev>(self_vt[1])(self, dev + 1, 0x40U, formats[f]) >= 0) {
                  confirmed[f] = 1;
                }
              }
              if (confirmed[f] == 0) {
                beh[f] = 0x80U;
                if (reinterpret_cast<PFN_ConfirmDev>(self_vt[1])(self, dev + 1, 0x80U, formats[f]) >= 0) {
                  confirmed[f] = 1;
                }
              }
            }
            if (confirmed[f] == 0) {
              beh[f] = 0x20U;
              if (reinterpret_cast<PFN_ConfirmDev>(self_vt[1])(self, dev + 1, 0x20U, formats[f]) >= 0) {
                confirmed[f] = 1;
              }
            }
            if (confirmed[f] != 0 && s[0xa963] != 0U) {
              if (CD3DApplication_FindDepthStencilFormat(self, ad, dev[0], formats[f], &ds_fmts[f]) == 0U) {
                confirmed[f] = 0;
              }
            }
          }
        }
        for (uint32_t m = 0U; m < num_modes; ++m) {
          for (uint32_t f = 0U; f < num_fmts; ++f) {
            if (modes[m][3] == formats[f] && confirmed[f] == 1) {
              const uint32_t idx = dev[0x38];
              dev[idx * 5U + 0x39U] = modes[m][0];
              dev[idx * 5U + 0x3aU] = modes[m][1];
              dev[idx * 5U + 0x3bU] = modes[m][3];
              dev[idx * 5U + 0x3cU] = beh[f];
              dev[idx * 5U + 0x3dU] = ds_fmts[f];
              dev[0x38] = idx + 1U;
              if (dev[0] == 1U) bHALIsSampleCompatible = 1;
            }
          }
        }
        for (uint32_t m = 0U; m < dev[0x38]; ++m) {
          if (dev[m * 5U + 0x39U] == 640U && dev[m * 5U + 0x3aU] == 480U) {
            dev[0x327] = m;
            const uint32_t mf = dev[m * 5U + 0x3bU];
            if (mf == 0x17U || mf == 0x18U || mf == 0x19U) break;
          }
        }
        if (confirmed[0] != 0 && (dev[4] & 0x80000U) != 0U) {
          dev[0x37] = 1U;
          dev[0x328] = 1U;
        }
        if (dev[0x38] != 0U) {
          ad_ptr[0x10f] += 1U;
        }
      }
      if (ad_ptr[0x10f] != 0U) {
        s[0xa8df] += 1U;
      }
    }
    if (s[0xa8df] == 0U) {
      return static_cast<int32_t>(0x82000003U);
    }
    for (uint32_t a = 0U; a < s[0xa8df]; ++a) {
      uint32_t* ad_ptr = s + a * 0x10e3U + 1U;
      for (uint32_t d = 0U; d < ad_ptr[0x10f]; ++d) {
        uint32_t* dev = ad_ptr + 0x110U + d * 0x32aU;
        if (dev[0x328] != 0U) {
          ad_ptr[0x10e2] = d;
          s[0xa8e0] = a;
          s[0xa8e1] = 1U;
          if (dev[0] == 2U) {
            if (bHALExists == 0) {
              CD3DApplication_DisplayErrorMsg(self, static_cast<int32_t>(0x82000005U), 2);
            } else if (bHALIsSampleCompatible == 0) {
              CD3DApplication_DisplayErrorMsg(self, static_cast<int32_t>(0x82000006U), 2);
            } else if (bHALIsWindowedCompatible == 0) {
              CD3DApplication_DisplayErrorMsg(self, static_cast<int32_t>(0x82000007U), 2);
            } else if (bHALIsDesktopCompatible == 0) {
              CD3DApplication_DisplayErrorMsg(self, static_cast<int32_t>(0x82000008U), 2);
            } else {
              CD3DApplication_DisplayErrorMsg(self, static_cast<int32_t>(0x82000009U), 2);
            }
          }
          return 0;
        }
      }
    }
    for (uint32_t a = 0U; a < s[0xa8df]; ++a) {
      uint32_t* ad_ptr = s + a * 0x10e3U + 1U;
      if (ad_ptr[0x10f] != 0U) {
        ad_ptr[0x10e2] = 0U;
        s[0xa8e0] = a;
        s[0xa8e1] = 0U;
        return 0;
      }
    }
    return static_cast<int32_t>(0x82000004U);
  }
#endif
  uint32_t ds_fmt = 0U;
  if (CD3DApplication_FindDepthStencilFormat(self, 0U, 1U, 0x16U, &ds_fmt) == 0U) {
    return CD3DApplication_DisplayErrorMsg(self, static_cast<int32_t>(0x82000003U), 2);
  }
  *reinterpret_cast<uint32_t*>(p + 0x2a37c) = 1U; // m_dwNumAdapters
  *reinterpret_cast<uint32_t*>(p + 0x2a380) = 0U; // m_dwAdapter
  *reinterpret_cast<uint32_t*>(p + 0x2a384) = 1U; // m_bWindowed
  return 0;
}

// 0x0053ec10 FUN_0053ec10 (CD3DApplication::Initialize3DEnvironment)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_THISCALL CD3DApplication_Initialize3DEnvironment(void* self) {
  uint8_t* p = reinterpret_cast<uint8_t*>(self);
#if !defined(CL_VITA)
  uint32_t d3d_h = 0U;
  memcpy(&d3d_h, p + 0x2a3d4U, 4U);
  if (d3d_h != 0U) {
    uint32_t* s = static_cast<uint32_t*>(self);
    const uint32_t ad = s[0xa8e0];
    uint8_t* ad_info = p + 4U + ad * 0x438cU;
    const uint32_t dv = *reinterpret_cast<uint32_t*>(ad_info + 0x4388U);
    uint32_t* dev_info = reinterpret_cast<uint32_t*>(ad_info + 0x440U + dv * 0xca8U);
    const uint32_t cur_mode = dev_info[0x327];
    uint32_t* mode = dev_info + cur_mode * 5U + 0x39U;

    uint32_t self_vt_h = 0U;
    memcpy(&self_vt_h, self, 4U);
    void** self_vt = cl_ptr32_decode<void*>(self_vt_h);
    typedef int32_t (CL_THISCALL *PFN_V0)(void*);
    reinterpret_cast<PFN_V0>(self_vt[0])(self); // AdjustWindowForChange

    memset(s + 0xa8e6, 0, 0x0dU * 4U);
    s[0xa8ed] = dev_info[0x328];
    s[0xa8e9] = 1U;
    s[0xa8ea] = dev_info[0x329];
    s[0xa8eb] = 1U;
    s[0xa8ee] = s[0xa963];
    s[0xa8ec] = s[0xa8f3];
    s[0xa8ef] = mode[4];
    if (s[0xa8e1] != 0U) {
      s[0xa8e6] = s[0xa93c] - s[0xa93a];
      s[0xa8e7] = s[0xa93d] - s[0xa93b];
      s[0xa8e8] = *reinterpret_cast<uint32_t*>(ad_info + 0x438U);
    } else {
      s[0xa8e6] = mode[0];
      s[0xa8e7] = mode[1];
      s[0xa8e8] = mode[2];
    }

    mode[3] |= 4U;
    void* d3d = cl_ptr32_decode<void>(d3d_h);
    void** d3d_vt = *reinterpret_cast<void***>(d3d);
    typedef int32_t (CL_STDCALL *PFN_CreateDev)(void*, uint32_t, uint32_t, uint32_t, uint32_t, void*, void**);
    void* created_dev = nullptr;
    int32_t hr = reinterpret_cast<PFN_CreateDev>(d3d_vt[0x3c / 4])(
        d3d, s[0xa8e0], dev_info[0], s[0xa8f4], mode[3], s + 0xa8e6, &created_dev);
    if (hr >= 0) {
      s[0xa8f6] = cl_ptr32_encode(created_dev);
      if (s[0xa8e1] != 0U) {
        cl_plat_set_window_pos(
            s[0xa8f3], -2,
            static_cast<int32_t>(s[0xa936]), static_cast<int32_t>(s[0xa937]),
            static_cast<int32_t>(s[0xa938] - s[0xa936]),
            static_cast<int32_t>(s[0xa939] - s[0xa937]), 0x40U);
      }
      void* dev = cl_ptr32_decode<void>(s[0xa8f6]);
      void** dev_vt = *reinterpret_cast<void***>(dev);
      typedef int32_t (CL_STDCALL *PFN_GetCaps)(void*, void*);
      reinterpret_cast<PFN_GetCaps>(dev_vt[0x1c / 4])(dev, s + 0xa8f7);
      s[0xa934] = mode[3];

      char* stats = reinterpret_cast<char*>(s + 0xa941);
      if (dev_info[0] == 2U) {
        strcpy(stats, "REF");
      } else if (dev_info[0] == 1U) {
        strcpy(stats, "HAL");
      } else if (dev_info[0] == 3U) {
        strcpy(stats, "SW");
      }
      const uint32_t beh = mode[3];
      if ((beh & 0x40U) != 0U && (beh & 0x10U) != 0U) {
        strcat(stats, (dev_info[0] == 1U) ? " (pure hw vp)" : " (simulated pure hw vp)");
      } else if ((beh & 0x40U) != 0U) {
        strcat(stats, (dev_info[0] == 1U) ? " (hw vp)" : " (simulated hw vp)");
      } else if ((beh & 0x80U) != 0U) {
        strcat(stats, (dev_info[0] == 1U) ? " (mixed vp)" : " (simulated mixed vp)");
      } else if ((beh & 0x20U) != 0U) {
        strcat(stats, " (sw vp)");
      }
      if (dev_info[0] == 1U) {
        strcat(stats, ": ");
        strcat(stats, reinterpret_cast<const char*>(ad_info + 0x200U));
      }

      void* back_buf = nullptr;
      typedef int32_t (CL_STDCALL *PFN_GetBB)(void*, uint32_t, uint32_t, void**);
      reinterpret_cast<PFN_GetBB>(dev_vt[0x40 / 4])(dev, 0U, 0U, &back_buf);
      void** bb_vt = *reinterpret_cast<void***>(back_buf);
      typedef int32_t (CL_STDCALL *PFN_GetDesc)(void*, void*);
      typedef uint32_t (CL_STDCALL *PFN_Rel)(void*);
      reinterpret_cast<PFN_GetDesc>(bb_vt[0x20 / 4])(back_buf, s + 0xa92c);
      reinterpret_cast<PFN_Rel>(bb_vt[2])(back_buf);

      if (s[0xa968] != 0U && s[0xa8e1] == 0U) {
        const uint32_t hcur = cl_plat_get_class_cursor(s[0xa8f3]);
        D3DUtil_SetDeviceCursor(dev, reinterpret_cast<void*>(static_cast<uintptr_t>(hcur)));
        typedef int32_t (CL_STDCALL *PFN_ShowCur)(void*, int32_t);
        reinterpret_cast<PFN_ShowCur>(dev_vt[0x30 / 4])(dev, 1);
      }

      hr = reinterpret_cast<PFN_V0>(self_vt[3])(self); // InitDeviceObjects (+0x0c)
      if (hr >= 0) {
        hr = reinterpret_cast<PFN_V0>(self_vt[4])(self); // RestoreDeviceObjects (+0x10)
        if (hr >= 0) {
          s[0xa8e2] = 1U;
          return 0;
        }
      }
      reinterpret_cast<PFN_V0>(self_vt[7])(self); // InvalidateDeviceObjects (+0x1c)
      reinterpret_cast<PFN_V0>(self_vt[8])(self); // DeleteDeviceObjects (+0x20)
      if (s[0xa8f6] != 0U) {
        void* rel_dev = cl_ptr32_decode<void>(s[0xa8f6]);
        reinterpret_cast<PFN_Rel>((*reinterpret_cast<void***>(rel_dev))[2])(rel_dev);
        s[0xa8f6] = 0U;
      }
    }

    if (dev_info[0] == 1U) {
      CD3DApplication_DisplayErrorMsg(self, hr, 2);
      s[0xa8e0] = 0U;
      for (uint32_t i = 0U; i < s[0x110]; ++i) {
        if (s[i * 0x32aU + 0x111U] == 2U) {
          s[0x10e3] = i;
          s[0xa8e1] = s[i * 0x32aU + 0x439U];
          break;
        }
      }
      if (s[s[0x10e3] * 0x32aU + 0x111U] == 2U) {
        hr = CD3DApplication_Initialize3DEnvironment(self);
      }
    }
    return hr;
  }
#endif
  if (*reinterpret_cast<uint32_t*>(p + 0x2a5a0) != 0U && *reinterpret_cast<uint32_t*>(p + 0x2a384) == 0U) {
    void* dev = nullptr;
    memcpy(&dev, p + 0x2a3d8, sizeof(dev));
    (void)D3DUtil_SetDeviceCursor(dev, nullptr);
  }
  const int32_t hr = cl_plat_d3d_create(self, nullptr);
  if (hr < 0) {
    return CD3DApplication_DisplayErrorMsg(self, hr, 2);
  }
  CL_LoadConfigTxt();
  CL_GLOBAL_VAR(uint32_t, g_D3DShaderCapMode, 0x00b4dd18) = 1U;
  CL_GLOBAL_VAR(uint32_t, g_D3DMaxTexStages, 0x00b4dd10) = 2U;
  CL_GLOBAL_VAR(uint32_t, g_D3DHasMultitex, 0x00b4dd14) = 1U;
  CL_GLOBAL_VAR(uint32_t, g_D3DVertexBlendEnable, 0x00b4dd1c) = 1U;
#if defined(CL_VITA)
  cl_plat_init_vita_low_gfx_state();
#else
  CL_GLOBAL_VAR(uint32_t, g_D3DTexPixelMode, 0x00b4dd20) = 1U;
#endif
  CL_D3D_InitShaders();
  *reinterpret_cast<uint32_t*>(p + 0x2a388) = 1U; // m_bActive
  *reinterpret_cast<uint32_t*>(p + 0x2a390) = 1U; // m_bFrameMoving (static ctor default)
  return 0;
}

// 0x0053dad0 FUN_0053dad0 (CD3DApplication::Create)
// @verified: emu_ab, wine_hook
// @vita: yes
extern "C" int32_t CL_THISCALL CD3DApplication_Create(void* self, void* hInstance) {
  uint8_t* p = reinterpret_cast<uint8_t*>(self);
#if !defined(CL_VITA)
  void* pd3d_obj = nullptr;
  const bool has_d3d8 = (cl_plat_d3d_create8(0xdcU, &pd3d_obj) != 0);
  if (has_d3d8) {
    const uint32_t d3d_h = cl_ptr32_encode(pd3d_obj);
    memcpy(p + 0x2a3d4U, &d3d_h, 4U);
    if (d3d_h == 0U) {
      return CD3DApplication_DisplayErrorMsg(self, static_cast<int32_t>(0x82000001U), 1);
    }
  }
#else
  const bool has_d3d8 = false;
#endif

  int32_t hr = CD3DApplication_BuildDeviceList(self);
  if (hr < 0) {
#if !defined(CL_VITA)
    uint32_t d3d_h = 0U;
    memcpy(&d3d_h, p + 0x2a3d4U, 4U);
    if (d3d_h != 0U) {
      void* d3d = cl_ptr32_decode<void>(d3d_h);
      typedef uint32_t (CL_STDCALL *PFN_Rel)(void*);
      reinterpret_cast<PFN_Rel>((*reinterpret_cast<void***>(d3d))[2])(d3d);
      const uint32_t z = 0U;
      memcpy(p + 0x2a3d4U, &z, 4U);
    }
#endif
    return CD3DApplication_DisplayErrorMsg(self, hr, 1);
  }

#if !defined(CL_VITA)
  if (has_d3d8) {
    cl_plat_create_d3d_window(self, hInstance);
    uint32_t svt_h = 0U;
    memcpy(&svt_h, self, 4U);
    void** self_vt = cl_ptr32_decode<void*>(svt_h);
    typedef int32_t (CL_THISCALL *PFN_OneTime)(void*);
    hr = reinterpret_cast<PFN_OneTime>(self_vt[2])(self); // OneTimeSceneInit (+0x08)
    if (hr < 0) {
      uint32_t d3d_h = 0U;
      memcpy(&d3d_h, p + 0x2a3d4U, 4U);
      if (d3d_h != 0U) {
        void* d3d = cl_ptr32_decode<void>(d3d_h);
        typedef uint32_t (CL_STDCALL *PFN_Rel)(void*);
        reinterpret_cast<PFN_Rel>((*reinterpret_cast<void***>(d3d))[2])(d3d);
        const uint32_t z = 0U;
        memcpy(p + 0x2a3d4U, &z, 4U);
      }
      return CD3DApplication_DisplayErrorMsg(self, hr, 1);
    }
  }
#else
  (void)hInstance;
#endif

  hr = CD3DApplication_Initialize3DEnvironment(self);
  if (hr < 0) {
#if !defined(CL_VITA)
    uint32_t d3d_h = 0U;
    memcpy(&d3d_h, p + 0x2a3d4U, 4U);
    if (d3d_h != 0U) {
      void* d3d = cl_ptr32_decode<void>(d3d_h);
      typedef uint32_t (CL_STDCALL *PFN_Rel)(void*);
      reinterpret_cast<PFN_Rel>((*reinterpret_cast<void***>(d3d))[2])(d3d);
      const uint32_t z = 0U;
      memcpy(p + 0x2a3d4U, &z, 4U);
    }
#endif
    return CD3DApplication_DisplayErrorMsg(self, hr, 1);
  }

  (void)DXUtil_Timer(1); // TIMER_START
  *reinterpret_cast<uint32_t*>(p + 0x2a38c) = 1; // m_bReady
  return 0;
}

// 0x0053fbc0 FUN_0053fbc0 (CD3DApplication::Run)
// @verified: emu_ab, wine_hook
// @vita: yes
extern "C" uint32_t CL_THISCALL CD3DApplication_Run(void* self) {
  uint8_t* p = reinterpret_cast<uint8_t*>(self);
#if !defined(CL_VITA)
  uint32_t msg[7] = {};
  const int32_t peek0 = cl_plat_peek_msg(0, msg);
  if (peek0 >= 0) {
    while (msg[1] != 0x12U) {
      const uint32_t active = *reinterpret_cast<uint32_t*>(p + 0x2a388);
      const int32_t got = cl_plat_peek_msg(active ? 1 : 2, msg);
      if (got != 0) {
        const uint32_t hwnd = *reinterpret_cast<uint32_t*>(p + 0x2a3cc);
        cl_plat_dispatch_msg(hwnd, msg);
      } else {
        const uint32_t ready = *reinterpret_cast<uint32_t*>(p + 0x2a38c);
        if (active != 0U && ready != 0U) {
          if (CD3DApplication_Render3DEnvironment(self) < 0) {
            const uint32_t hwnd = *reinterpret_cast<uint32_t*>(p + 0x2a3cc);
            cl_plat_send_close(hwnd);
          }
        }
      }
    }
    return msg[2];
  }
#endif
  while (cl_plat_poll_events()) {
    const uint32_t active = *reinterpret_cast<uint32_t*>(p + 0x2a388);
    const uint32_t ready = *reinterpret_cast<uint32_t*>(p + 0x2a38c);
    if (active != 0 && ready != 0) {
      if (CD3DApplication_Render3DEnvironment(self) < 0) {
        break;
      }
    }
  }
  return 0;
}

// 0x00402060 FUN_00402060 (CL_D3D_CheckModeDepth00402060)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_THISCALL CL_D3D_CheckModeDepth00402060(void* self) {
#if !defined(CL_VITA)
  uint8_t* p = reinterpret_cast<uint8_t*>(self);
  const uint32_t ad = *reinterpret_cast<const uint32_t*>(p + 0x2a380U);
  const uint32_t dv = *reinterpret_cast<const uint32_t*>(p + 0x438cU + ad * 0x438cU);
  uint32_t* dev = reinterpret_cast<uint32_t*>(p + 4U + ad * 0x438cU + 0x440U + dv * 0xca8U);
  const uint32_t mi = dev[0x327];
  uint32_t d3d_h = 0U;
  memcpy(&d3d_h, p + 0x2a3d4U, 4U);
  void* d3d = cl_ptr32_decode<void>(d3d_h);
  void** vt = *reinterpret_cast<void***>(d3d);
  typedef int32_t (CL_STDCALL *PFN_CheckDevFmt)(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
  typedef int32_t (CL_STDCALL *PFN_CheckDSMatch)(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
  const uint32_t fmt = dev[mi * 5U + 0x3bU];
  if (reinterpret_cast<PFN_CheckDevFmt>(vt[0x28 / 4])(d3d, ad, dev[0], fmt, 2U, 1U, 0x4bU) >= 0) {
    const uint32_t ad2 = *reinterpret_cast<const uint32_t*>(p + 0x2a380U);
    if (reinterpret_cast<PFN_CheckDSMatch>(vt[0x30 / 4])(d3d, ad2, dev[0], fmt, fmt, 0x4bU) >= 0) {
      dev[mi * 5U + 0x3dU] = 0x4bU;
      return 1U;
    }
  }
  return 0U;
#else
  (void)self;
  return 0U;
#endif
}

// 0x00401dd0 FUN_00401dd0 (CL_D3D_FindDisplayMode00401dd0)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_THISCALL CL_D3D_FindDisplayMode00401dd0(
    void* self, int32_t w, int32_t h, int32_t fmt, int32_t ds_fmt, int32_t* out_mode) {
  uint8_t* p = reinterpret_cast<uint8_t*>(self);
  const int32_t adapter = *reinterpret_cast<int32_t*>(p + 0x2a380);
  uint8_t* ad_base = p + 4 + adapter * 0x438c;
  const int32_t dev_idx = *reinterpret_cast<int32_t*>(p + 0x438c + adapter * 0x438c);
  uint8_t* dev = ad_base + 0x440 + dev_idx * 0xca8;
  const uint32_t saved_mode = *reinterpret_cast<uint32_t*>(dev + 0xc9c);
  const uint32_t num_modes = *reinterpret_cast<uint32_t*>(dev + 0xe0);
  int32_t* pi = reinterpret_cast<int32_t*>(dev + 0xec);
  for (uint32_t i = 0U; i < num_modes; ++i, pi += 5) {
    *reinterpret_cast<uint32_t*>(dev + 0xc9c) = i;
    CL_D3D_CheckModeDepth00402060(self);
    if (pi[-2] == w && pi[-1] == h) {
      if (fmt == 0) {
        *reinterpret_cast<uint32_t*>(dev + 0xc9c) = saved_mode;
        return 0xffffffffU;
      }
      if (pi[0] == fmt && pi[2] == ds_fmt) {
        if (out_mode != nullptr) { /* 0x401ed5: test %edi,%edi; je 0x401ee2 */
          memcpy(out_mode, pi - 2, 5U * sizeof(int32_t));
        }
        *reinterpret_cast<uint32_t*>(dev + 0xc9c) = saved_mode;
        return i;
      }
    }
  }
  *reinterpret_cast<uint32_t*>(dev + 0xc9c) = saved_mode;
  return 0xffffffffU;
}

// 0x00402110 FUN_00402110 (CL_D3D_ApplyWindowRect00402110)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_THISCALL CL_D3D_ApplyWindowRect00402110(void* self, const int32_t* size_xy) {
  uint8_t* p = reinterpret_cast<uint8_t*>(self);
  if (*reinterpret_cast<int32_t*>(p + 0x2a384) == 1) {
#if !defined(CL_VITA)
    int32_t rc_cur[4] = {};
    int32_t rc_new[4] = { 0, 0, size_xy[0], size_xy[1] };
    const uint32_t hwnd = *reinterpret_cast<const uint32_t*>(p + 0x2a3ccU);
    cl_plat_get_window_rect(hwnd, rc_cur);
    cl_plat_adjust_window_rect(rc_new, *reinterpret_cast<const uint32_t*>(p + 0x2a4d4U), 0);
    if (rc_new[0] < 0) {
      const int32_t d = -rc_new[0];
      rc_new[0] += d;
      rc_new[2] += d;
    }
    if (rc_new[1] < 0) {
      const int32_t d = -rc_new[1];
      rc_new[1] += d;
      rc_new[3] += d;
    }
    int32_t ox = CL_GLOBAL_VAR(int32_t, g_DesktopW_00630bbc, 0x00630bbc) / 2 - (rc_new[2] - rc_new[0]) / 2;
    int32_t oy = CL_GLOBAL_VAR(int32_t, g_DesktopH_00630bb8, 0x00630bb8) / 2 - (rc_new[3] - rc_new[1]) / 2;
    if (ox < 0) ox = 0;
    if (oy < 0) oy = 0;
    rc_new[0] += ox;
    rc_new[2] += ox;
    rc_new[1] += oy;
    rc_new[3] += oy;
    cl_plat_move_window(hwnd, rc_new[0], rc_new[1], rc_new[2] - rc_new[0], rc_new[3] - rc_new[1], 1);
    int32_t* client_rc = reinterpret_cast<int32_t*>(p + 0x2a4e8U);
    const int32_t old_w = client_rc[2] - client_rc[0];
    const int32_t old_h = client_rc[3] - client_rc[1];
    cl_plat_get_window_rect(hwnd, reinterpret_cast<int32_t*>(p + 0x2a4d8U));
    cl_plat_get_client_rect(hwnd, client_rc);
    const int32_t new_w = client_rc[2] - client_rc[0];
    const int32_t new_h = client_rc[3] - client_rc[1];
    if (old_w != new_w || old_h != new_h) {
      *reinterpret_cast<int32_t*>(p + 0x2a398U) = new_w;
      *reinterpret_cast<uint32_t*>(p + 0x2a38cU) = 0U;
      *reinterpret_cast<int32_t*>(p + 0x2a39cU) = new_h;
      CD3DApplication_Resize3DEnvironment(self);
      *reinterpret_cast<uint32_t*>(p + 0x2a38cU) = 1U;
    }
#else
    const int32_t new_w = size_xy[0];
    const int32_t new_h = size_xy[1];
    if (*reinterpret_cast<int32_t*>(p + 0x2a398) != new_w ||
        *reinterpret_cast<int32_t*>(p + 0x2a39c) != new_h) {
      *reinterpret_cast<int32_t*>(p + 0x2a398) = new_w;
      *reinterpret_cast<uint32_t*>(p + 0x2a38c) = 0U;
      *reinterpret_cast<int32_t*>(p + 0x2a39c) = new_h;
      CD3DApplication_Resize3DEnvironment(self);
      *reinterpret_cast<uint32_t*>(p + 0x2a38c) = 1U;
    }
#endif
  }
  return 0U;
}

// 0x004022d0 FUN_004022d0 (CL_D3D_SwitchDisplayMode004022d0)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_THISCALL CL_D3D_SwitchDisplayMode004022d0(
    void* self, int32_t w, int32_t h, int32_t fmt, int32_t ds_fmt, int8_t windowed, int32_t* out_mode) {
  extern int32_t CL_THISCALL CD3DApplication_ToggleFullscreen(void* self);
  uint8_t* p = reinterpret_cast<uint8_t*>(self);
  const int32_t adapter = *reinterpret_cast<int32_t*>(p + 0x2a380);
  uint8_t* ad_base = p + 4 + adapter * 0x438c;
  const int32_t dev_idx = *reinterpret_cast<int32_t*>(p + 0x438c + adapter * 0x438c);
  uint8_t* dev = ad_base + 0x440 + dev_idx * 0xca8;
  const uint32_t prev_win = *reinterpret_cast<uint32_t*>(dev + 0xca0);
  *reinterpret_cast<uint32_t*>(dev + 0xca0) = (windowed == 1) ? 1U : 0U;
  int32_t local_mode[5] = {};
  const uint32_t found = CL_D3D_FindDisplayMode00401dd0(self, w, h, fmt, ds_fmt, local_mode);
  *reinterpret_cast<uint32_t*>(dev + 0xc9c) = found;
  if (found == 0xffffffffU) {
    *reinterpret_cast<uint32_t*>(dev + 0xc9c) = 0U;
    if (out_mode != nullptr) { /* 0x402354: test %eax,%eax; je 0x402373 */
      memcpy(local_mode, dev + 0xe4, 5U * sizeof(int32_t));
    }
  }
  const int32_t cur_win = *reinterpret_cast<int32_t*>(p + 0x2a384);
  const bool same_win = ((windowed == 1 && cur_win == 1) || (windowed == 0 && cur_win == 0));
  if (same_win &&
      static_cast<int32_t>(CL_GLOBAL_VAR(uint32_t, g_ScreenW, 0x00630ba0)) == local_mode[0] &&
      static_cast<int32_t>(CL_GLOBAL_VAR(uint32_t, g_ScreenH, 0x00630ba4)) == local_mode[1] &&
      static_cast<int32_t>(CL_GLOBAL_VAR(uint32_t, g_Unk00630ba8, 0x00630ba8)) == local_mode[2] &&
      static_cast<int32_t>(CL_GLOBAL_VAR(uint32_t, g_Unk00630bb0, 0x00630bb0)) == local_mode[4]) {
    if (out_mode != nullptr) { /* 0x4023ed: test %eax,%eax; je 0x4023fe */
      memcpy(out_mode, local_mode, 5U * sizeof(int32_t));
    }
    *reinterpret_cast<uint32_t*>(dev + 0xca0) = prev_win;
    return 0U;
  }
  if (out_mode != nullptr) { /* 0x402385: test %eax,%eax; je 0x402396 */
    memcpy(out_mode, local_mode, 5U * sizeof(int32_t));
  }
  *reinterpret_cast<uint32_t*>(p + 0x2a384) = (windowed == 1) ? 1U : 0U;
  CD3DApplication_ToggleFullscreen(self);
  CL_D3D_ApplyWindowRect00402110(self, local_mode);
  return 0U;
}

// 0x00401190 FUN_00401190 (CL_MainFw_Resize3DEnv00401190)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_MainFw_Resize3DEnv00401190(void) {
  const uintptr_t fw = CL_GLOBAL_VAR(uintptr_t, g_SubFrameworkMgr, 0x00630bd0);
  if (fw == 0U) {
    return 0;
  }
  return CD3DApplication_Resize3DEnvironment(reinterpret_cast<void*>(fw));
}

// 0x00401230 FUN_00401230 (CL_MainFw_FindDisplayMode00401230)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_MainFw_FindDisplayMode00401230(
    int32_t w, int32_t h, int32_t fmt, int32_t ds_fmt, int32_t* out_mode) {
  const uintptr_t fw = CL_GLOBAL_VAR(uintptr_t, g_SubFrameworkMgr, 0x00630bd0);
  if (fw == 0U) {
    return 0xffffffffU;
  }
  return CL_D3D_FindDisplayMode00401dd0(reinterpret_cast<void*>(fw), w, h, fmt, ds_fmt, out_mode);
}

// 0x00401260 FUN_00401260 (CL_MainFw_SwitchDisplayMode00401260)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_MainFw_SwitchDisplayMode00401260(
    int32_t w, int32_t h, int32_t fmt, int32_t ds_fmt, int8_t windowed, int32_t* out_mode) {
  const uintptr_t fw = CL_GLOBAL_VAR(uintptr_t, g_SubFrameworkMgr, 0x00630bd0);
  if (fw == 0U) {
    return 0xffffffffU;
  }
  return CL_D3D_SwitchDisplayMode004022d0(
      reinterpret_cast<void*>(fw), w, h, fmt, ds_fmt, windowed, out_mode);
}

// 0x0053f240 FUN_0053f240 (CD3DApplication::ForceWindowed)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_THISCALL CD3DApplication_ForceWindowed(void* self) {
  uint32_t* s = static_cast<uint32_t*>(self);
  const uint32_t ad = s[0xa8e0];
  const uint32_t dv = s[ad * 0x10e3U + 0x10e3U];
  uint32_t* dev = s + ad * 0x10e3U + dv * 0x32aU + 0x111U;
  bool found = (dev[0x37] != 0U);
  if (!found) { /* 0x53f27c: test %eax,%eax; jne 0x53f2d2 */
    for (uint32_t a = 0U; a < s[0xa8df] && !found; ++a) {
      uint32_t* ad_ptr = s + a * 0x10e3U + 0x111U;
      const uint32_t ndev = ad_ptr[-1];
      for (uint32_t d = 0U; d < ndev; ++d) {
        uint32_t* cand = ad_ptr + d * 0x32aU;
        if (cand[0x37] != 0U) {
          s[0xa8e0] = a;
          ad_ptr[0xfd2] = d;
          dev = cand;
          found = true;
          break;
        }
      }
    }
  }
  if (!found) { /* 0x53f2a7: test %ebp,%ebp; jne 0x53f2c6 */
    return static_cast<int32_t>(0x80004005U);
  }
  dev[0x328] = 1U;
  s[0xa8e1] = 1U;
  s[0xa8e3] = 0U;
#if !defined(CL_VITA)
  void** self_vt = cl_ptr32_decode<void*>(s[0]);
  typedef int32_t (CL_THISCALL *PFN_V0)(void*);
  reinterpret_cast<PFN_V0>(self_vt[0x1c / 4])(self);
  reinterpret_cast<PFN_V0>(self_vt[0x20 / 4])(self);
  void* d3d_dev = cl_ptr32_decode<void>(s[0xa8f6]);
  typedef uint32_t (CL_STDCALL *PFN_Rel)(void*);
  if (reinterpret_cast<PFN_Rel>((*reinterpret_cast<void***>(d3d_dev))[2])(d3d_dev) != 0U) {
    return CD3DApplication_DisplayErrorMsg(self, static_cast<int32_t>(0x8200000aU), 1);
  }
#endif
  const int32_t hr = CD3DApplication_Initialize3DEnvironment(self);
  if (hr < 0) {
    return CD3DApplication_DisplayErrorMsg(self, hr, 1);
  }
  s[0xa8e3] = 1U;
  return 0;
}

// 0x0053f0c0 FUN_0053f0c0 (CD3DApplication::ToggleFullscreen)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_THISCALL CD3DApplication_ToggleFullscreen0053f0c0(void* self) {
  uint32_t* s = static_cast<uint32_t*>(self);
  const uint32_t ad = s[0xa8e0];
  const uint32_t dv = s[ad * 0x10e3U + 0x10e3U];
  const uint32_t base = ad * 0x10e3U + dv * 0x32aU;
  uint32_t* mode = s + base + s[base + 0x438U] * 5U + 0x14aU;
  if (s[0xa8e1] == 0U && s[base + 0x148U] == 0U) {
    return CD3DApplication_ForceWindowed(self);
  }
  s[0xa8e3] = 0U;
  const uint32_t new_win = (s[0xa8e1] == 0U) ? 1U : 0U;
  s[0xa8e1] = new_win;
  s[base + 0x439U] = new_win;
#if !defined(CL_VITA)
  void** self_vt = cl_ptr32_decode<void*>(s[0]);
  typedef int32_t (CL_THISCALL *PFN_V0)(void*);
  reinterpret_cast<PFN_V0>(self_vt[0])(self);
#endif
  s[0xa8ed] = s[base + 0x439U];
  s[0xa8ea] = s[base + 0x43aU];
  s[0xa8ec] = s[0xa8f3];
  s[0xa8ef] = mode[4];
  if (s[0xa8e1] == 0U) {
    s[0xa8e6] = mode[0];
    s[0xa8e7] = mode[1];
    s[0xa8e8] = mode[2];
  } else {
    s[0xa8e6] = s[0xa93c] - s[0xa93a];
    s[0xa8e7] = s[0xa93d] - s[0xa93b];
    s[0xa8e8] = s[ad * 0x10e3U + 0x10fU];
  }
  const int32_t hr = CD3DApplication_Resize3DEnvironment(self);
  if (hr < 0) {
    if (s[0xa8e1] == 0U) {
      return static_cast<int32_t>(0x80004005U);
    }
    return CD3DApplication_ForceWindowed(self);
  }
#if !defined(CL_VITA)
  if (s[0xa8e1] != 0U) {
    cl_plat_set_window_pos(
        s[0xa8f3], -2,
        static_cast<int32_t>(s[0xa936]), static_cast<int32_t>(s[0xa937]),
        static_cast<int32_t>(s[0xa938] - s[0xa936]),
        static_cast<int32_t>(s[0xa939] - s[0xa937]), 0x40U);
  }
#endif
  s[0xa8e3] = 1U;
  return 0;
}

// 0x0053f390 FUN_0053f390 (CD3DApplication::UserSelectNewDevice)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_THISCALL CD3DApplication_UserSelectNewDevice(void* self) {
  uint32_t* s = static_cast<uint32_t*>(self);
  if (s[0xa8e1] == 0U) {
    if (CD3DApplication_ToggleFullscreen0053f0c0(self) < 0) {
      CD3DApplication_DisplayErrorMsg(self, static_cast<int32_t>(0x8200000cU), 1);
      return static_cast<int32_t>(0x80004005U);
    }
  }
#if !defined(CL_VITA)
  if (cl_plat_select_device_dialog(self, s[0xa8f3]) == 1) {
    const uint32_t ad = s[0xa8e0];
    s[0xa8e1] = s[ad * 0x10e3U + s[(ad + 1U) * 0x10e3U] * 0x32aU + 0x439U];
    void** self_vt = cl_ptr32_decode<void*>(s[0]);
    typedef int32_t (CL_THISCALL *PFN_V0)(void*);
    reinterpret_cast<PFN_V0>(self_vt[0x1c / 4])(self);
    reinterpret_cast<PFN_V0>(self_vt[0x20 / 4])(self);
    void* d3d_dev = cl_ptr32_decode<void>(s[0xa8f6]);
    typedef uint32_t (CL_STDCALL *PFN_Rel)(void*);
    if (reinterpret_cast<PFN_Rel>((*reinterpret_cast<void***>(d3d_dev))[2])(d3d_dev) != 0U) {
      return CD3DApplication_DisplayErrorMsg(self, static_cast<int32_t>(0x8200000aU), 1);
    }
    const int32_t hr = CD3DApplication_Initialize3DEnvironment(self);
    if (hr < 0) {
      return CD3DApplication_DisplayErrorMsg(self, hr, 1);
    }
    if (s[0xa8e4] == 0U) {
      s[0xa8e5] = 1U;
      DXUtil_Timer(1U);
      DXUtil_Timer(2U);
    }
  }
#else
  if (s[0xa8e4] == 0U) {
    s[0xa8e5] = 1U;
    DXUtil_Timer(1U);
    DXUtil_Timer(2U);
  }
  (void)CD3DApplication_Initialize3DEnvironment;
#endif
  return 0;
}

// 0x0053e670 FUN_0053e670 (CD3DApplication::MsgProc)
// @verified: emu_ab
// @vita: yes
extern "C" intptr_t CL_THISCALL CD3DApplication_MsgProc(
    void* self, uintptr_t hwnd, uint32_t msg, uintptr_t wparam, intptr_t lparam) {
#if !defined(CL_VITA)
  extern void CL_CDECL CL_CD3DApplication_Cleanup3D_0053ffe0(void* self_v);
  typedef void (CL_THISCALL *PFN_Pause)(void*, uint32_t);
  const uint32_t hwnd32 = static_cast<uint32_t>(hwnd);
#endif
  uint32_t* s = static_cast<uint32_t*>(self);
  if (msg == 0x111U) {
    switch (wparam & 0xffffU) {
      case 0x9c42U:
        if (s[0xa8e2] != 0U && s[0xa8e3] != 0U) {
#if !defined(CL_VITA)
          void** self_vt = cl_ptr32_decode<void*>(s[0]);
          reinterpret_cast<PFN_Pause>(self_vt[0x34 / 4])(self, 1U);
#endif
          if (CD3DApplication_UserSelectNewDevice(self) < 0) {
            return 0;
          }
#if !defined(CL_VITA)
          void** self_vt2 = cl_ptr32_decode<void*>(s[0]);
          reinterpret_cast<PFN_Pause>(self_vt2[0x34 / 4])(self, 0U);
#endif
        }
        return 0;
      case 0x9c43U:
        if (s[0xa8e2] == 0U || s[0xa8e3] == 0U) {
          return 0;
        }
        if (CD3DApplication_ToggleFullscreen0053f0c0(self) < 0) {
          CD3DApplication_DisplayErrorMsg(self, static_cast<int32_t>(0x8200000cU), 1);
        }
        return 0;
      case 0x9c44U: {
        const uint32_t was_zero = (s[0xa8e4] == 0U) ? 1U : 0U;
        s[0xa8e4] = was_zero;
        DXUtil_Timer(2U - was_zero);
        break;
      }
      case 0x9c45U:
        DXUtil_Timer((s[0xa8e4] == 0U) ? 3U : 2U);
        s[0xa8e4] = 0U;
        s[0xa8e5] = 1U;
        break;
      case 0x9c46U:
#if !defined(CL_VITA)
        cl_plat_send_close(hwnd32);
#endif
        return 0;
      default:
        break;
    }
  } else if (msg < 0x111U) {
    switch (msg) {
      case 0x05U:
        s[0xa8e2] = (wparam == 4U || wparam == 1U) ? 0U : 1U;
        break;
      case 0x0fU:
#if !defined(CL_VITA)
        if (s[0xa8f6] != 0U && s[0xa8e3] == 0U && s[0xa8e1] != 0U) {
          void* dev = cl_ptr32_decode<void>(s[0xa8f6]);
          typedef int32_t (CL_STDCALL *PFN_Present)(void*, void*, void*, void*, void*);
          reinterpret_cast<PFN_Present>((*reinterpret_cast<void***>(dev))[0x3c / 4])(
              dev, nullptr, nullptr, nullptr, nullptr);
        }
#endif
        break;
      case 0x10U:
#if !defined(CL_VITA)
        CL_CD3DApplication_Cleanup3D_0053ffe0(self);
        cl_plat_destroy_window_and_quit(hwnd32);
#endif
        return 0;
      case 0x20U:
        if (s[0xa8e2] != 0U && s[0xa8e3] != 0U && s[0xa8e1] == 0U) {
#if !defined(CL_VITA)
          cl_plat_set_cursor(0U);
          if (s[0xa968] != 0U) {
            void* dev = cl_ptr32_decode<void>(s[0xa8f6]);
            typedef int32_t (CL_STDCALL *PFN_ShowCur)(void*, int32_t);
            reinterpret_cast<PFN_ShowCur>((*reinterpret_cast<void***>(dev))[0x30 / 4])(dev, 1);
          }
#endif
          return 1;
        }
        break;
      case 0x24U:
        if (lparam != 0) {
          uint32_t* mmi = reinterpret_cast<uint32_t*>(lparam);
          mmi[6] = 100U;
          mmi[7] = 100U;
        }
        break;
      case 0x7bU:
#if !defined(CL_VITA)
        if (s[0xa8e1] != 0U) {
          const int32_t mx = static_cast<int32_t>(static_cast<uint32_t>(lparam) & 0xffffU);
          const int32_t my = static_cast<int32_t>((static_cast<uint32_t>(lparam) >> 16U) & 0xffffU);
          cl_plat_track_popup_menu(hwnd32, mx, my);
        }
#endif
        break;
      case 0x84U:
        if (s[0xa8e1] == 0U) {
          return 1;
        }
        break;
      default:
        break;
    }
  } else {
    if (msg > 0x212U) {
      if (msg == 0x218U) {
        if (wparam == 0U || wparam == 7U) {
          return 1;
        }
      } else if (msg == 0x231U) {
        if (s[0xa8e4] != 0U) {
          DXUtil_Timer(2U);
        }
      } else if (msg == 0x232U) {
        if (s[0xa8e4] != 0U) {
          DXUtil_Timer(1U);
        }
        if (s[0xa8e2] != 0U && s[0xa8e1] != 0U) {
#if !defined(CL_VITA)
          // 0053ea63/0053ea84: s is DWORD-based; byte offsets +2a4e8/+2a4d8.
          int32_t* cli = reinterpret_cast<int32_t*>(s + 0xa93a);
          const int32_t old_w = cli[2] - cli[0];
          const int32_t old_h = cli[3] - cli[1];
          cl_plat_get_window_rect(s[0xa8f3], reinterpret_cast<int32_t*>(s + 0xa936));
          cl_plat_get_client_rect(s[0xa8f3], cli);
          const int32_t new_w = cli[2] - cli[0];
          const int32_t new_h = cli[3] - cli[1];
          if (old_w != new_w || old_h != new_h) {
            s[0xa8e3] = 0U;
            s[0xa8e6] = static_cast<uint32_t>(new_w);
            s[0xa8e7] = static_cast<uint32_t>(new_h);
            if (CD3DApplication_Resize3DEnvironment(self) < 0) {
              CD3DApplication_DisplayErrorMsg(self, static_cast<int32_t>(0x8200000cU), 1);
              return 0;
            }
            s[0xa8e3] = 1U;
          }
#else
          if (CD3DApplication_Resize3DEnvironment(self) < 0) {
            CD3DApplication_DisplayErrorMsg(self, static_cast<int32_t>(0x8200000cU), 1);
            return 0;
          }
#endif
        }
      }
    } else if (msg == 0x212U) {
#if !defined(CL_VITA)
      void** self_vt = cl_ptr32_decode<void*>(s[0]);
      reinterpret_cast<PFN_Pause>(self_vt[0x34 / 4])(self, 0U);
#endif
    } else if (msg == 0x112U) {
      if (wparam == 0xf030U || wparam == 0xf000U || wparam == 0xf010U ||
          wparam == 0xf100U || wparam == 0xf170U) {
        if (s[0xa8e1] == 0U) {
          return 1;
        }
      }
    } else if (msg == 0x200U) {
#if !defined(CL_VITA)
      if (s[0xa8e2] != 0U && s[0xa8e3] != 0U && s[0xa8f6] != 0U) {
        int32_t pt[2] = {};
        cl_plat_get_client_cursor_pos(s[0xa8f3], pt);
        void* dev = cl_ptr32_decode<void>(s[0xa8f6]);
        typedef void (CL_STDCALL *PFN_SetCurPos)(void*, int32_t, int32_t, uint32_t);
        reinterpret_cast<PFN_SetCurPos>((*reinterpret_cast<void***>(dev))[0x2c / 4])(
            dev, pt[0], pt[1], 0U);
      }
#endif
    } else if (msg == 0x211U) {
#if !defined(CL_VITA)
      void** self_vt = cl_ptr32_decode<void*>(s[0]);
      reinterpret_cast<PFN_Pause>(self_vt[0x34 / 4])(self, 1U);
#endif
    }
  }
#if !defined(CL_VITA)
  return cl_plat_def_window_proc(hwnd32, msg, wparam, lparam);
#else
  (void)hwnd;
  (void)lparam;
  return 0;
#endif
}

} // namespace cl_decomp
