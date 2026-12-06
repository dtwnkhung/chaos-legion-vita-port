#include "cl_types.h"
#include "cl_globals.h"
#include "cl_platform.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

namespace cl_decomp {

// 0x00453ab0 FUN_00453ab0 (no-op input helper)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL FUN_00453ab0_nop(void* pad) {
  (void)pad;
  return 0;
}
extern "C" void CL_CDECL CL_TaskSys_TickTimers(void);

namespace {

// helper: portable DirectInput enumeration storage getter
inline uintptr_t get_enum_storage(const uint8_t* mgr) {
  uint32_t h = 0U;
  memcpy(&h, mgr + 0x33c, 4U);
  if (h == 0U) return 0U;
#if defined(CL_WIN32_HOOK)
  return static_cast<uintptr_t>(h);
#else
  return reinterpret_cast<uintptr_t>(cl_ptr32_decode<void>(h));
#endif
}

// helper: portable DirectInput enumeration storage setter
inline void set_enum_storage(uint8_t* mgr, uintptr_t ptr) {
#if defined(CL_WIN32_HOOK)
  const uint32_t h = static_cast<uint32_t>(ptr);
#else
  cl_globals::g_InputEnumStorage = ptr;
  const uint32_t h = cl_ptr32_encode(reinterpret_cast<void*>(ptr));
#endif
  memcpy(mgr + 0x33c, &h, 4U);
}

} // namespace

// 0x0042f7d0 FUN_0042f7d0 (CL_InputMgr::ResetDevices)
// @verified: emu_ab, wine_hook, host_test
// @vita: yes
extern "C" void CL_THISCALL CL_InputMgr_ResetDevices(void* self) {
  uint8_t* p = reinterpret_cast<uint8_t*>(self);
  *reinterpret_cast<uint32_t*>(p + 0x330) = 0xbf800000U; // -1.0f
  *reinterpret_cast<uint32_t*>(p + 0x334) = 0;
  *reinterpret_cast<uint32_t*>(p + 0x338) = 0;
  p[0] = 0;
  *reinterpret_cast<uint32_t*>(p + 0x14) = 0; // IDirectInput8A*
  *reinterpret_cast<uint32_t*>(p + 0x24) = 0; // Mouse device*
  memset(p + 0x28, 0, 0x10);                // DIMOUSESTATE current
  set_enum_storage(p, 0);
}

// 0x00430c60 FUN_00430c60 (CL_PadEnumStorage::Zero)
// @verified: emu_ab, wine_hook, host_test
// @vita: yes
extern "C" void CL_THISCALL CL_PadEnumStorage_Zero(void* self) {
  uint32_t* d = reinterpret_cast<uint32_t*>(self);
  for (int i = 0; i < 0x53; ++i) {
    d[i] = 0;
  }
  d[0x53] = 0;
  for (int i = 0; i < 0x40; ++i) {
    d[0x54 + i] = 0;
  }
  d[0x14e] = 0;
  for (int i = 0; i < 10; ++i) {
    d[0x14f + i] = 0;
  }
}

// 0x0042f810 FUN_0042f810 (CL_InputMgr::EnsureDeviceStorage)
// @verified: emu_ab, wine_hook, host_test
// @vita: yes
extern "C" void CL_THISCALL CL_InputMgr_EnsureDeviceStorage(void* self) {
  uint8_t* p = reinterpret_cast<uint8_t*>(self);
  if (p[0] == 1) {
    return;
  }
  uintptr_t cur = get_enum_storage(p);
  if (cur != 0) {
#if defined(CL_WIN32_HOOK)
    CL_ORIG_CALL(void, CL_CDECL, cl_free_42f810, 0x0057c85a, void*)(reinterpret_cast<void*>(cur));
#else
    free(reinterpret_cast<void*>(cur));
#endif
    set_enum_storage(p, 0);
  }
#if defined(CL_WIN32_HOOK)
  void* mem = CL_ORIG_CALL(void*, CL_CDECL, cl_new_42f810, 0x0057c865, uint32_t)(0x564);
#else
  void* mem = calloc(1, 0x564);
#endif
  if (mem) {
    CL_PadEnumStorage_Zero(mem);
  }
  set_enum_storage(p, reinterpret_cast<uintptr_t>(mem));
  p[0] = 1;
}

// 0x0042f890 FUN_0042f890 (CL_InputMgr::ReleaseAll)
// @verified: emu_ab, wine_hook, host_test
// @vita: yes
extern "C" void CL_THISCALL CL_InputMgr_ReleaseAll(void* self) {
  uint8_t* p = reinterpret_cast<uint8_t*>(self);
  if (p[0] == 0) {
    return;
  }
#if !defined(CL_VITA)
  typedef uint32_t (CL_STDCALL *PFN_Com)(void*);
  uint32_t beg_h = 0U, end_h = 0U;
  memcpy(&beg_h, p + 0x08U, 4U);
  memcpy(&end_h, p + 0x0cU, 4U);
  if (beg_h != 0U && end_h != 0U) {
    uint8_t* vec_cur = cl_ptr32_decode<uint8_t>(beg_h);
    uint8_t* vec_end = cl_ptr32_decode<uint8_t>(end_h);
    while (vec_cur < vec_end) {
      uint32_t dev_h = 0U;
      memcpy(&dev_h, vec_cur, 4U);
      if (dev_h != 0U) {
        void* dev = cl_ptr32_decode<void>(dev_h);
        void** vt = *reinterpret_cast<void***>(dev);
        reinterpret_cast<PFN_Com>(vt[0x20 / 4])(dev);
        reinterpret_cast<PFN_Com>(vt[0x08 / 4])(dev);
        const uint32_t z = 0U;
        memcpy(vec_cur, &z, 4U);
      }
      vec_cur += 0x2054U;
    }
    memcpy(p + 0x0cU, &beg_h, 4U);
  }

  uint32_t mouse_h = 0U;
  memcpy(&mouse_h, p + 0x24U, 4U);
  if (mouse_h != 0U) {
    void* mouse = cl_ptr32_decode<void>(mouse_h);
    void** vt = *reinterpret_cast<void***>(mouse);
    reinterpret_cast<PFN_Com>(vt[0x20 / 4])(mouse);
    reinterpret_cast<PFN_Com>(vt[0x08 / 4])(mouse);
    const uint32_t z = 0U;
    memcpy(p + 0x24U, &z, 4U);
  }

  uint32_t joy_h = 0U;
  memcpy(&joy_h, p + 0x18U, 4U);
  if (joy_h != 0U) {
    void* joy = cl_ptr32_decode<void>(joy_h);
    void** vt = *reinterpret_cast<void***>(joy);
    reinterpret_cast<PFN_Com>(vt[0x20 / 4])(joy);
    reinterpret_cast<PFN_Com>(vt[0x08 / 4])(joy);
    const uint32_t z = 0U;
    memcpy(p + 0x18U, &z, 4U);
  }

  uintptr_t enum_ptr = get_enum_storage(p);
  if (enum_ptr != 0U) {
    uint8_t* ep = reinterpret_cast<uint8_t*>(enum_ptr);
    int32_t count = *reinterpret_cast<int32_t*>(ep + 0x538U);
    for (int32_t i = 0; i < count; ++i) {
      uint32_t edev_h = 0U;
      memcpy(&edev_h, ep + 0x53cU + static_cast<size_t>(i) * 4U, 4U);
      if (edev_h != 0U) {
        void* edev = cl_ptr32_decode<void>(edev_h);
        void** vt = *reinterpret_cast<void***>(edev);
        reinterpret_cast<PFN_Com>(vt[0x20 / 4])(edev);
        memcpy(&edev_h, ep + 0x53cU + static_cast<size_t>(i) * 4U, 4U);
        if (edev_h != 0U) {
          edev = cl_ptr32_decode<void>(edev_h);
          vt = *reinterpret_cast<void***>(edev);
          reinterpret_cast<PFN_Com>(vt[0x08 / 4])(edev);
          const uint32_t z = 0U;
          memcpy(ep + 0x53cU + static_cast<size_t>(i) * 4U, &z, 4U);
        }
      }
    }
#if defined(CL_WIN32_HOOK)
    CL_ORIG_CALL(void, CL_CDECL, cl_free_42f890, 0x0057c85a, void*)(reinterpret_cast<void*>(enum_ptr));
#else
    free(reinterpret_cast<void*>(enum_ptr));
#endif
    set_enum_storage(p, 0U);
  }

  uint32_t di8_h = 0U;
  memcpy(&di8_h, p + 0x14U, 4U);
  if (di8_h != 0U) {
    void* di8 = cl_ptr32_decode<void>(di8_h);
    void** vt = *reinterpret_cast<void***>(di8);
    reinterpret_cast<PFN_Com>(vt[0x08 / 4])(di8);
    const uint32_t z = 0U;
    memcpy(p + 0x14U, &z, 4U);
  }
#else
  uintptr_t enum_ptr = get_enum_storage(p);
  if (enum_ptr != 0) {
    free(reinterpret_cast<void*>(enum_ptr));
    set_enum_storage(p, 0);
  }
  *reinterpret_cast<uint32_t*>(p + 0x24) = 0;
  *reinterpret_cast<uint32_t*>(p + 0x18) = 0;
  *reinterpret_cast<uint32_t*>(p + 0x14) = 0;
#endif
  p[0] = 0;
}

// 0x0042f710 FUN_0042f710 (CL_InputMgr::Ctor)
// @verified: emu_ab, wine_hook, host_test
// @vita: yes
extern "C" void* CL_THISCALL CL_InputMgr_Ctor(void* self) {
  uint8_t* p = reinterpret_cast<uint8_t*>(self);
  p[4] = 0;
  *reinterpret_cast<uint32_t*>(p + 0x08) = 0;
  *reinterpret_cast<uint32_t*>(p + 0x0c) = 0;
  *reinterpret_cast<uint32_t*>(p + 0x10) = 0;
  *reinterpret_cast<uint32_t*>(p + 0x18) = 0;
  *reinterpret_cast<uint32_t*>(p + 0x1c) = 0;
  *reinterpret_cast<uint32_t*>(p + 0x20) = 0;
  CL_InputMgr_ResetDevices(self);
  CL_InputMgr_EnsureDeviceStorage(self);
  return self;
}

// 0x0042f770 FUN_0042f770 (CL_InputMgr::Dtor)
// @verified: emu_ab, wine_hook, host_test
// @vita: yes
extern "C" void CL_THISCALL CL_InputMgr_Dtor(void* self) {
  uint8_t* p = reinterpret_cast<uint8_t*>(self);
  CL_InputMgr_ReleaseAll(self);
  CL_InputMgr_ResetDevices(self);
  uint32_t kb_buf = *reinterpret_cast<uint32_t*>(p + 0x08);
  if (kb_buf != 0U) {
#if defined(CL_WIN32_HOOK)
    CL_ORIG_CALL(void, CL_CDECL, cl_free_42f770, 0x0057c85a, void*)(reinterpret_cast<void*>(kb_buf));
#else
    free(cl_ptr32_decode<void>(kb_buf));
#endif
  }
  *reinterpret_cast<uint32_t*>(p + 0x08) = 0;
  *reinterpret_cast<uint32_t*>(p + 0x0c) = 0;
  *reinterpret_cast<uint32_t*>(p + 0x10) = 0;
}

// 0x004309c0 FUN_004309c0 (CL_InputMgr::PollKeyboards)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_THISCALL CL_InputMgr_PollKeyboards(void* self) {
  extern void CL_CDECL CL_NoOpLog(void);
  uint8_t* p = reinterpret_cast<uint8_t*>(self);
#if !defined(CL_VITA)
  uint32_t beg_h = 0U, end_h = 0U;
  memcpy(&beg_h, p + 0x08U, 4U);
  memcpy(&end_h, p + 0x0cU, 4U);
  if (beg_h == 0U || end_h == 0U || beg_h == end_h) return;
  uint32_t* cur = cl_ptr32_decode<uint32_t>(beg_h);
  uint32_t* end = cl_ptr32_decode<uint32_t>(end_h);
  while (cur < end) {
    if (*cur != 0U) {
      void* dev = cl_ptr32_decode<void>(*cur);
      // 004309d7: cur is DWORD-based, so +81 means aligned byte offset +204.
      int32_t* cnt = reinterpret_cast<int32_t*>(cur + 0x81);
      *cnt = -1;
      typedef int32_t (CL_STDCALL *PFN_GetDevData)(void*, uint32_t, void*, int32_t*, uint32_t);
      void** vt = *reinterpret_cast<void***>(dev);
      const int32_t hr = reinterpret_cast<PFN_GetDevData>(vt[10])(dev, 0x14U, nullptr, cnt, 0U);
      CL_GLOBAL_VAR(int32_t, g_InputHResult, 0x0067899c) = hr;
      if (hr < 0 && hr != 1) {
        CL_NoOpLog();
      }
      memcpy(cur + 0x41, cur + 0x01, 0x100U);
      *cnt = 0;
      memset(cur + 0x01, 0, 0x100U);
    }
    cur += 0x815;
  }
#else
  (void)p;
  CL_NoOpLog();
#endif
}

// 0x00430a60 FUN_00430a60 (CL_InputMgr::ZeroJoyState)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_THISCALL CL_InputMgr_ZeroJoyState(void* self) {
  memset(reinterpret_cast<uint8_t*>(self) + 0x28, 0, 0x24U);
}

// 0x00430a90 FUN_00430a90 (CL_InputMgr::ZeroMouseState)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_THISCALL CL_InputMgr_ZeroMouseState(void* self) {
  uint8_t* p = reinterpret_cast<uint8_t*>(self);
  memset(p + 0x70, 0, 0x50U);
  memset(p + 0xc0, 0, 0x110U);
}

// 0x00430ab0 FUN_00430ab0 (CL_InputMgr::PollEnumDevices)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_THISCALL CL_InputMgr_PollEnumDevices(void* self) {
  extern void CL_CDECL CL_NoOpLog(void);
  uint8_t* p = reinterpret_cast<uint8_t*>(self);
  const uintptr_t ep_raw = get_enum_storage(p);
  if (ep_raw == 0U) return;
#if !defined(CL_VITA)
  uint8_t* ep = reinterpret_cast<uint8_t*>(ep_raw);
  *reinterpret_cast<int32_t*>(ep + 0x14cU) = 0;
  const int32_t dev_cnt = *reinterpret_cast<int32_t*>(ep + 0x538U);
  typedef int32_t (CL_STDCALL *PFN_V0)(void*);
  typedef int32_t (CL_STDCALL *PFN_GDD)(void*, uint32_t, void*, int32_t*, uint32_t);
  for (int32_t i = 0; i < dev_cnt; ++i) {
    uint32_t dh = *reinterpret_cast<uint32_t*>(ep + 0x53cU + static_cast<size_t>(i) * 4U);
    if (dh == 0U) continue;
    void* dev = cl_ptr32_decode<void>(dh);
    void** vt = *reinterpret_cast<void***>(dev);
    CL_GLOBAL_VAR(int32_t, g_InputHResult, 0x0067899c) = reinterpret_cast<PFN_V0>(vt[0x1c / 4])(dev);
    int32_t hr = reinterpret_cast<PFN_V0>(vt[100 / 4])(dev);
    CL_GLOBAL_VAR(int32_t, g_InputHResult, 0x0067899c) = hr;
    bool need_acq = (hr < 0);
    for (;;) {
      if (need_acq) {
        CL_GLOBAL_VAR(int32_t, g_InputHResult, 0x0067899c) = reinterpret_cast<PFN_V0>(vt[0x1c / 4])(dev);
        need_acq = false;
      }
      if (*reinterpret_cast<int32_t*>(ep + 0x14cU) > 0x31) break;
      int32_t items = -1;
      hr = reinterpret_cast<PFN_GDD>(vt[0x28 / 4])(dev, 0x14U, nullptr, &items, 0U);
      CL_GLOBAL_VAR(int32_t, g_InputHResult, 0x0067899c) = hr;
      if (hr == 1) {
        CL_NoOpLog();
      }
      if (static_cast<uint32_t>(hr) == 0x8007001eU) {
        need_acq = true;
        continue;
      }
      if (hr < 0 || items == 0) break;
    }
  }
  *reinterpret_cast<int32_t*>(ep + 0x14cU) = 0;
#else
  CL_NoOpLog();
#endif
}

// 0x004309a0 FUN_004309a0 (CL_InputMgr::PollDevices)
// @verified: emu_ab, wine_hook, host_test
// @vita: yes
extern "C" void CL_THISCALL CL_InputMgr_PollDevices(void* self) {
  CL_InputMgr_PollKeyboards(self);
  CL_InputMgr_ZeroJoyState(self);
  CL_InputMgr_ZeroMouseState(self);
  CL_InputMgr_PollEnumDevices(self);
}

extern "C" void CL_CDECL CL_NoOpLog(void); // 0x00405ba0

// 0x0042fed0 FUN_0042fed0 (CL_InputMgr_InitJoystick)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_THISCALL CL_InputMgr_InitJoystick(void* self) {
#if !defined(CL_VITA)
  uint8_t* p = reinterpret_cast<uint8_t*>(self);
  uint32_t& vec_beg = CL_GLOBAL_VAR(uint32_t, g_Unk0067898c, 0x0067898c);
  uint32_t& vec_end = CL_GLOBAL_VAR(uint32_t, g_Unk00678990, 0x00678990);
  vec_end = vec_beg;
  uint32_t di8_h = 0U;
  memcpy(&di8_h, p + 0x14U, 4U);
  void* di8 = cl_ptr32_decode<void>(di8_h);
  void** di8_vt = *reinterpret_cast<void***>(di8);
  typedef int32_t (CL_STDCALL *PFN_EnumDev)(void*, uint32_t, void*, void*, uint32_t);
  typedef int32_t (CL_STDCALL *PFN_CreateDev)(void*, const void*, void**, void*);
  typedef uint32_t (CL_STDCALL *PFN_Rel)(void*);
  typedef int32_t (CL_STDCALL *PFN_V0)(void*);
  typedef int32_t (CL_STDCALL *PFN_GetProp)(void*, uint32_t, void*);
  typedef int32_t (CL_STDCALL *PFN_SetProp)(void*, uint32_t, const void*);
  typedef int32_t (CL_STDCALL *PFN_SetDF)(void*, const void*);
  typedef int32_t (CL_STDCALL *PFN_SetCoop)(void*, uint32_t, uint32_t);
  typedef int32_t (CL_STDCALL *PFN_GetCaps)(void*, void*);
  typedef int32_t (CL_STDCALL *PFN_EnumObj)(void*, void*, void*, uint32_t);

  int32_t hr = reinterpret_cast<PFN_EnumDev>(di8_vt[0x10 / 4])(di8, 4U, nullptr, nullptr, 1U);
  CL_GLOBAL_VAR(int32_t, g_InputHResult, 0x0067899c) = hr;
  uint8_t* base = (vec_beg != 0U) ? cl_ptr32_decode<uint8_t>(vec_beg) : nullptr;
  uint8_t* base_end = (vec_end != 0U) ? cl_ptr32_decode<uint8_t>(vec_end) : nullptr;
  const int32_t n_joy = (base != nullptr && base_end != nullptr && base_end >= base) /* 0x42ff3b: cmp %ebx,%edi; je 0x4301d7 */
      ? static_cast<int32_t>((base_end - base) / 0x244)
      : 0;
  if (hr < 0 || base == nullptr || n_joy == 0) { /* 0x42ff28: cmp/jl; 0x42ff3b: cmp/je; 0x42ff60: je */
    uint32_t joy_h = 0U;
    memcpy(&joy_h, p + 0x18U, 4U);
    if (joy_h != 0U) {
      void* joy = cl_ptr32_decode<void>(joy_h);
      void** jvt = *reinterpret_cast<void***>(joy);
      reinterpret_cast<PFN_V0>(jvt[0x20 / 4])(joy);
      memcpy(&joy_h, p + 0x18U, 4U);
      if (joy_h != 0U) {
        joy = cl_ptr32_decode<void>(joy_h);
        reinterpret_cast<PFN_Rel>((*reinterpret_cast<void***>(joy))[2])(joy);
        const uint32_t z = 0U;
        memcpy(p + 0x18U, &z, 4U);
      }
    }
    return 0U;
  }
  uint32_t cur_joy_h = 0U;
  memcpy(&cur_joy_h, p + 0x18U, 4U);
  if (cur_joy_h != 0U) {
    return 1U;
  }
  int32_t best_idx = 0;
  uint8_t best_port = 0xffU;
  void* tmp_joy = nullptr;
  for (int32_t idx = 0; idx < n_joy; ++idx) {
    if (tmp_joy != nullptr) { /* 0x42ff97: test %eax,%eax; je 0x42ffa7 */
      reinterpret_cast<PFN_Rel>((*reinterpret_cast<void***>(tmp_joy))[2])(tmp_joy);
      tmp_joy = nullptr;
      const uint32_t z = 0U;
      memcpy(p + 0x18U, &z, 4U);
    }
    hr = reinterpret_cast<PFN_CreateDev>(di8_vt[0x0c / 4])(di8, base + idx * 0x244U + 4U, &tmp_joy, nullptr);
    CL_GLOBAL_VAR(int32_t, g_InputHResult, 0x0067899c) = hr;
    const uint32_t th = cl_ptr32_encode(tmp_joy);
    memcpy(p + 0x18U, &th, 4U);
    if (hr >= 0) { /* 0x42ffc0: cmp %ecx,%eax; jl 0x430008 */
      uint32_t prop[6] = { 0x14U, 0x10U, 0U, 0U, 0U, 0U };
      hr = reinterpret_cast<PFN_GetProp>((*reinterpret_cast<void***>(tmp_joy))[0x14 / 4])(tmp_joy, 0xfU, prop);
      CL_GLOBAL_VAR(int32_t, g_InputHResult, 0x0067899c) = hr;
      if (hr >= 0) {
        const uint8_t port_byte = static_cast<uint8_t>(prop[4] & 0xffU);
        if (port_byte < best_port) {
          best_port = port_byte;
          best_idx = idx;
        }
      }
    }
  }
  if (tmp_joy != nullptr) { /* 0x43002c: test %eax,%eax; je 0x430042 */
    reinterpret_cast<PFN_Rel>((*reinterpret_cast<void***>(tmp_joy))[2])(tmp_joy);
    tmp_joy = nullptr;
    const uint32_t z = 0U;
    memcpy(p + 0x18U, &z, 4U);
  }
  void* joy = nullptr;
  for (int32_t idx = 0; idx < n_joy; ++idx) {
    if (idx == best_idx) {
      hr = reinterpret_cast<PFN_CreateDev>(di8_vt[0x0c / 4])(di8, base + idx * 0x244U + 4U, &joy, nullptr);
      CL_GLOBAL_VAR(int32_t, g_InputHResult, 0x0067899c) = hr;
      const uint32_t jh = cl_ptr32_encode(joy);
      memcpy(p + 0x18U, &jh, 4U);
    }
  }
  if (joy == nullptr) { /* 0x43008f: cmp %edi,%eax; jne 0x4300d7 */
    for (int32_t idx = 0; idx < n_joy; ++idx) {
      hr = reinterpret_cast<PFN_CreateDev>(di8_vt[0x0c / 4])(di8, base + idx * 0x244U + 4U, &joy, nullptr);
      CL_GLOBAL_VAR(int32_t, g_InputHResult, 0x0067899c) = hr;
      const uint32_t jh = cl_ptr32_encode(joy);
      memcpy(p + 0x18U, &jh, 4U);
      if (hr >= 0) break;
    }
    if (joy == nullptr) { /* 0x4300cf: cmp %edi,%eax; je 0x4301f4 */
      return 0U;
    }
  }
  void** jvt = *reinterpret_cast<void***>(joy);
  hr = reinterpret_cast<PFN_SetDF>(jvt[0x2c / 4])(joy, nullptr);
  CL_GLOBAL_VAR(int32_t, g_InputHResult, 0x0067899c) = hr;
  if (hr < 0) {
    CL_NoOpLog();
    return 0U;
  }
  const uint32_t hwnd = *reinterpret_cast<const uint32_t*>(p + 0x338U);
  hr = reinterpret_cast<PFN_SetCoop>(jvt[0x34 / 4])(joy, hwnd, 6U);
  CL_GLOBAL_VAR(int32_t, g_InputHResult, 0x0067899c) = hr;
  if (hr < 0) {
    CL_NoOpLog();
    return 0U;
  }
  const uint32_t dipdw[5] = { 0x14U, 0x10U, 0U, 0U, 0U };
  hr = reinterpret_cast<PFN_SetProp>(jvt[0x18 / 4])(joy, 2U, dipdw);
  CL_GLOBAL_VAR(int32_t, g_InputHResult, 0x0067899c) = hr;
  if (hr >= 0) {
    uint32_t caps[11] = {};
    caps[0] = 0x2cU;
    CL_GLOBAL_VAR(int32_t, g_InputHResult, 0x0067899c) = reinterpret_cast<PFN_GetCaps>(jvt[0x0c / 4])(joy, caps);
    hr = reinterpret_cast<PFN_EnumObj>(jvt[0x10 / 4])(joy, nullptr, p + 0x18U, 0U);
    CL_GLOBAL_VAR(int32_t, g_InputHResult, 0x0067899c) = hr;
    if (hr < 0) {
      CL_NoOpLog();
      return 0U;
    }
    hr = reinterpret_cast<PFN_V0>(jvt[100 / 4])(joy);
    CL_GLOBAL_VAR(int32_t, g_InputHResult, 0x0067899c) = hr;
    if (hr < 0) {
      reinterpret_cast<PFN_V0>(jvt[0x1c / 4])(joy);
    }
    return 1U;
  }
  return 0U;
#else
  (void)self;
  CL_NoOpLog();
  return 0U;
#endif
}

// 0x00430200 FUN_00430200 (CL_InputMgr_InitKeyboard)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t CL_THISCALL CL_InputMgr_InitKeyboard(void* self, uint32_t entry_addr) {
#if !defined(CL_VITA)
  uint8_t* p = reinterpret_cast<uint8_t*>(self);
  uint32_t di8_h = 0U;
  memcpy(&di8_h, p + 0x14U, 4U);
  void* di8 = cl_ptr32_decode<void>(di8_h);
  void** di8_vt = *reinterpret_cast<void***>(di8);
  typedef int32_t (CL_STDCALL *PFN_CreateDev)(void*, const void*, void**, void*);
  typedef int32_t (CL_STDCALL *PFN_SetDF)(void*, const void*);
  typedef int32_t (CL_STDCALL *PFN_SetCoop)(void*, uint32_t, uint32_t);
  typedef int32_t (CL_STDCALL *PFN_SetProp)(void*, uint32_t, const void*);
  typedef int32_t (CL_STDCALL *PFN_Acq)(void*);

  void* kdev = nullptr;
  int32_t hr = reinterpret_cast<PFN_CreateDev>(di8_vt[0x0c / 4])(di8, nullptr, &kdev, nullptr);
  CL_GLOBAL_VAR(int32_t, g_InputHResult, 0x0067899c) = hr;
  uint32_t* entry = cl_ptr32_decode<uint32_t>(entry_addr);
  entry[0] = cl_ptr32_encode(kdev);
  if (hr < 0 || kdev == nullptr) { /* 0x43021c: test/jl; 0x43022b: test %esi,%esi; je 0x4302db */
    CL_NoOpLog();
    return 0U;
  }
  void** kvt = *reinterpret_cast<void***>(kdev);
  hr = reinterpret_cast<PFN_SetDF>(kvt[0x2c / 4])(kdev, nullptr);
  CL_GLOBAL_VAR(int32_t, g_InputHResult, 0x0067899c) = hr;
  if (hr < 0) {
    CL_NoOpLog();
    return 0U;
  }
  const uint32_t hwnd = *reinterpret_cast<const uint32_t*>(p + 0x338U);
  hr = reinterpret_cast<PFN_SetCoop>(kvt[0x34 / 4])(kdev, hwnd, 5U);
  CL_GLOBAL_VAR(int32_t, g_InputHResult, 0x0067899c) = hr;
  if (hr < 0) {
    CL_NoOpLog();
    return 0U;
  }
  const uint32_t dipdw[5] = { 0x14U, 0x10U, 0U, 0U, 0x100U };
  hr = reinterpret_cast<PFN_SetProp>(kvt[0x18 / 4])(kdev, 1U, dipdw);
  CL_GLOBAL_VAR(int32_t, g_InputHResult, 0x0067899c) = hr;
  if (hr >= 0) {
    reinterpret_cast<PFN_Acq>(kvt[0x1c / 4])(kdev);
    return 1U;
  }
  return 0U;
#else
  (void)self;
  (void)entry_addr;
  CL_NoOpLog();
  return 1U;
#endif
}

// 0x00430300 FUN_00430300 (CL_InputMgr_InitMouse)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t CL_THISCALL CL_InputMgr_InitMouse(void* self) {
#if !defined(CL_VITA)
  uint8_t* p = reinterpret_cast<uint8_t*>(self);
  uint32_t di8_h = 0U;
  memcpy(&di8_h, p + 0x14U, 4U);
  void* di8 = cl_ptr32_decode<void>(di8_h);
  void** di8_vt = *reinterpret_cast<void***>(di8);
  typedef int32_t (CL_STDCALL *PFN_CreateDev)(void*, const void*, void**, void*);
  typedef int32_t (CL_STDCALL *PFN_SetDF)(void*, const void*);
  typedef int32_t (CL_STDCALL *PFN_SetCoop)(void*, uint32_t, uint32_t);
  typedef int32_t (CL_STDCALL *PFN_Acq)(void*);

  void* mdev = nullptr;
  int32_t hr = reinterpret_cast<PFN_CreateDev>(di8_vt[0x0c / 4])(di8, nullptr, &mdev, nullptr);
  CL_GLOBAL_VAR(int32_t, g_InputHResult, 0x0067899c) = hr;
  const uint32_t mh = cl_ptr32_encode(mdev);
  memcpy(p + 0x24U, &mh, 4U);
  if (hr < 0 || mdev == nullptr) { /* 0x430318: test/jl; 0x430323: test %eax,%eax; je 0x430386 */
    CL_NoOpLog();
    return 0U;
  }
  void** mvt = *reinterpret_cast<void***>(mdev);
  hr = reinterpret_cast<PFN_SetDF>(mvt[0x2c / 4])(mdev, nullptr);
  CL_GLOBAL_VAR(int32_t, g_InputHResult, 0x0067899c) = hr;
  if (hr < 0) {
    CL_NoOpLog();
    return 0U;
  }
  const uint32_t hwnd = *reinterpret_cast<const uint32_t*>(p + 0x338U);
  hr = reinterpret_cast<PFN_SetCoop>(mvt[0x34 / 4])(mdev, hwnd, 5U);
  CL_GLOBAL_VAR(int32_t, g_InputHResult, 0x0067899c) = hr;
  if (hr < 0) {
    CL_NoOpLog();
    return 0U;
  }
  reinterpret_cast<PFN_Acq>(mvt[0x1c / 4])(mdev);
  return 1U;
#else
  (void)self;
  CL_NoOpLog();
  return 1U;
#endif
}

// 0x00430bd0 FUN_00430bd0 (CL_InputKbEntry_Init)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_THISCALL CL_InputKbEntry_Init(void* entry, const void* copy_src) {
  uint32_t* p = reinterpret_cast<uint32_t*>(entry);
  p[0] = 0U;
  p[0x81] = 0U;
  p[0x613] = 0U;
  p[0x714] = 0U;
  memset(p + 1, 0, 0x40U * 4U);
  memset(p + 0x41, 0, 0x40U * 4U);
  memset(p + 0x82, 0, 0x40U * 4U);
  memset(p + 0x614, 0, 0x40U * 4U);
  memset(p + 0x715, 0, 0x40U * 4U);
  if (copy_src != nullptr) { /* 0x430c3a: test %esi,%esi; je 0x430c4d */
    memcpy(p + 0x582, copy_src, 0x91U * 4U);
  }
}

// 0x00430cd0 FUN_00430cd0 (CL_InputKbVec_Insert)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_THISCALL CL_InputKbVec_Insert(void* vec, uint32_t pos, uint32_t count, const void* elem) {
  uint32_t* v = reinterpret_cast<uint32_t*>(vec);
  const size_t kElemBytes = 0x2054U;
  uint8_t* beg = (v[1] != 0U) ? cl_ptr32_decode<uint8_t>(v[1]) : nullptr;
  uint8_t* end = (v[2] != 0U) ? cl_ptr32_decode<uint8_t>(v[2]) : nullptr;
  uint8_t* cap = (v[3] != 0U) ? cl_ptr32_decode<uint8_t>(v[3]) : nullptr;
  uint8_t* ins = (pos != 0U) ? cl_ptr32_decode<uint8_t>(pos) : end;
  const size_t cur_n = (beg != nullptr) ? static_cast<size_t>((end - beg) / static_cast<ptrdiff_t>(kElemBytes)) : 0U; /* 0x430d05: test %esi,%esi; je 0x430d24 */
  const size_t cap_rem = (end != nullptr && cap != nullptr) /* 0x430d05: test %esi,%esi; je 0x430d24 */
      ? static_cast<size_t>((cap - end) / static_cast<ptrdiff_t>(kElemBytes))
      : 0U;
  const size_t ins_idx = (beg != nullptr && ins != nullptr) /* 0x430d26: test %esi,%esi; jne 0x430d2e */
      ? static_cast<size_t>((ins - beg) / static_cast<ptrdiff_t>(kElemBytes))
      : cur_n;

  if (cap_rem < count) {
    const size_t grow = (cur_n > count) ? cur_n : static_cast<size_t>(count);
    const size_t new_cap = cur_n + grow;
#if defined(CL_WIN32_HOOK)
    uint8_t* nbuf = static_cast<uint8_t*>(
        CL_ORIG_CALL(void*, CL_CDECL, cl_new_430cd0, 0x0057c865, uint32_t)(static_cast<uint32_t>(new_cap * kElemBytes)));
#else
    uint8_t* nbuf = static_cast<uint8_t*>(malloc(new_cap * kElemBytes));
#endif
    if (ins_idx > 0U) { /* 0x430d74: cmp %ebp,%eax; je 0x430d9a */
      memcpy(nbuf, beg, ins_idx * kElemBytes);
    }
    for (uint32_t i = 0U; i < count; ++i) {
      memcpy(nbuf + (ins_idx + i) * kElemBytes, elem, kElemBytes);
    }
    if (ins_idx < cur_n) { /* 0x430dda: cmp %esi,%eax; je 0x430e13 */
      memcpy(nbuf + (ins_idx + count) * kElemBytes, beg + ins_idx * kElemBytes, (cur_n - ins_idx) * kElemBytes);
    }
#if defined(CL_WIN32_HOOK)
    CL_ORIG_CALL(void, CL_CDECL, cl_free_430cd0, 0x0057c85a, void*)(beg);
#else
    free(beg);
#endif
    v[1] = cl_ptr32_encode(nbuf);
    v[2] = cl_ptr32_encode(nbuf + (cur_n + count) * kElemBytes);
    v[3] = cl_ptr32_encode(nbuf + new_cap * kElemBytes);
    return;
  }
  if (count != 0U) { /* 0x430f60: test %ebx,%ebx */
    const size_t tail_n = cur_n - ins_idx;
    if (tail_n > 0U) {
      memmove(beg + (ins_idx + count) * kElemBytes, beg + ins_idx * kElemBytes, tail_n * kElemBytes);
    }
    for (uint32_t i = 0U; i < count; ++i) {
      memcpy(beg + (ins_idx + i) * kElemBytes, elem, kElemBytes);
    }
    v[2] = cl_ptr32_encode(beg + (cur_n + count) * kElemBytes);
  }
}

// 0x0042fd40 FUN_0042fd40 (CL_InputMgr::Init)
// @verified: emu_ab, wine_hook, host_test
// @vita: yes
extern "C" uint8_t CL_THISCALL CL_InputMgr_Init(
    void* self, uint32_t hwnd, uint32_t flags, const char* map_name) {
  uint8_t* p = reinterpret_cast<uint8_t*>(self);
  (void)map_name;
  *reinterpret_cast<uint32_t*>(p + 0x338) = hwnd;

#if !defined(CL_VITA)
  void* di8_ptr = nullptr;
  int32_t hr = 0;
  if (cl_plat_dinput8_create(&di8_ptr, &hr) != 0) { // 0x0042fd75 -> 0x0050b330 (IAT DirectInput8Create)
    const uint32_t di8_h = cl_ptr32_encode(di8_ptr);
    memcpy(p + 0x14U, &di8_h, 4U);
    CL_GLOBAL_VAR(int32_t, g_InputHResult, 0x0067899c) = hr;
    if (hr < 0) {
      CL_NoOpLog();
      return 0U;
    }
    if ((flags & 2U) != 0U) {
      (void)CL_InputMgr_InitJoystick(self);
    }
    if ((flags & 1U) != 0U) {
      uint8_t kb_entry[0x2054]{};
      CL_InputKbEntry_Init(kb_entry, nullptr);
      uint32_t vec_end_h = 0U;
      memcpy(&vec_end_h, p + 0x0cU, 4U);
      CL_InputKbVec_Insert(p + 0x04, vec_end_h, 1U, kb_entry);
      uint32_t beg_h = 0U, end_h = 0U;
      memcpy(&beg_h, p + 0x08U, 4U);
      memcpy(&end_h, p + 0x0cU, 4U);
      uint8_t* it = cl_ptr32_decode<uint8_t>(beg_h);
      uint8_t* end = cl_ptr32_decode<uint8_t>(end_h);
      while (it < end) {
        const uint8_t ok = CL_InputMgr_InitKeyboard(self, cl_ptr32_encode(it));
        if (ok == 0U) {
          CL_NoOpLog();
          return 0U;
        }
        it += 0x40a8U;
        memcpy(&end_h, p + 0x0cU, 4U);
        end = cl_ptr32_decode<uint8_t>(end_h);
      }
    }
    if ((flags & 4U) != 0U) {
      const uint8_t ok = CL_InputMgr_InitMouse(self);
      if (ok == 0U) {
        CL_NoOpLog();
        return 0U;
      }
    }
    uintptr_t enum_ptr = get_enum_storage(p);
    if (enum_ptr != 0U) {
      uint8_t* ep = reinterpret_cast<uint8_t*>(enum_ptr);
      const int32_t cnt = *reinterpret_cast<int32_t*>(ep + 0x538U);
      typedef uint32_t (CL_STDCALL *PFN_Com)(void*);
      for (int32_t i = 0; i < cnt; ++i) {
        uint32_t dev_h = 0U;
        memcpy(&dev_h, ep + 0x53cU + static_cast<size_t>(i) * 4U, 4U);
        if (dev_h != 0U) {
          void* dev = cl_ptr32_decode<void>(dev_h);
          void** vt = *reinterpret_cast<void***>(dev);
          reinterpret_cast<PFN_Com>(vt[0x20 / 4])(dev);
          memcpy(&dev_h, ep + 0x53cU + static_cast<size_t>(i) * 4U, 4U);
          if (dev_h != 0U) {
            dev = cl_ptr32_decode<void>(dev_h);
            vt = *reinterpret_cast<void***>(dev);
            reinterpret_cast<PFN_Com>(vt[0x08 / 4])(dev);
            const uint32_t z = 0U;
            memcpy(ep + 0x53cU + static_cast<size_t>(i) * 4U, &z, 4U);
          }
        }
      }
#if defined(CL_WIN32_HOOK)
      CL_ORIG_CALL(void, CL_CDECL, cl_free_42fd40, 0x0057c85a, void*)(reinterpret_cast<void*>(enum_ptr));
#else
      free(reinterpret_cast<void*>(enum_ptr));
#endif
      set_enum_storage(p, 0U);
    }
    CL_InputMgr_PollDevices(self);
    return 1U;
  }
#endif
  uintptr_t enum_ptr = get_enum_storage(p);
  if (enum_ptr != 0) {
    free(reinterpret_cast<void*>(enum_ptr));
    set_enum_storage(p, 0);
  }
  CL_InputMgr_PollDevices(self);
  return 1U;
}

// 0x00432620 FUN_00432620 (CL_Pad_ClearWork)
// @verified: emu_ab, wine_hook, host_test
// @vita: yes
extern "C" void CL_CDECL CL_Pad_ClearWork(void) {
  uint32_t* work = CL_GLOBAL_PTR(uint32_t, g_PadWorkBuf, 0x006789d8);
  memset(work, 0, 0x1aU * 4U);
  // Offsets relative to 0x006789d8:
  // 0x00678a30 = +0x58 (idx 0x16), 0x006789f4 = +0x1c (idx 0x07),
  // 0x006789e0 = +0x08 (idx 0x02), 0x006789dc = +0x04 (idx 0x01),
  // 0x00678a3c = +0x64 (idx 0x19), 0x00678a38 = +0x60 (idx 0x18).
  work[0x16] = 0xFFFFFFFFU;
  work[0x07] = 0xFFFFFFFFU;
  work[0x02] = 0x80U;
  work[0x01] = 0x80U;
  work[0x19] = 0x80U;
  work[0x18] = 0x80U;
}

// 0x00432550 FUN_00432550 (CL_Pad_SetSubState)
// @verified: emu_ab, host_test
// @vita: yes
extern "C" void CL_CDECL CL_Pad_SetSubState(void* pad_ptr, int32_t mode) {
  uint8_t* p = reinterpret_cast<uint8_t*>(pad_ptr);
  if (mode == 8) {
    *reinterpret_cast<int16_t*>(p + 0x84e) = 5;
  } else if (mode == 0) {
    *reinterpret_cast<int16_t*>(p + 0x84e) = 1;
  } else if (mode == 1) {
    *reinterpret_cast<int16_t*>(p + 0x84e) = 3;
  }
}

// 0x00432590 FUN_00432590 (CL_Pad_CalcStickAngle)
// @verified: emu_ab, host_test
// @vita: yes
extern "C" int32_t CL_CDECL CL_Pad_CalcStickAngle(int32_t port, int32_t stick_idx) {
  const int32_t idx = stick_idx + port * 2;
  const uint16_t* raw = CL_GLOBAL_PTR(uint16_t, g_PadAxisRaw, 0x00ad9a00);
  const int32_t x = static_cast<int16_t>(raw[idx * 2]);
  const int32_t y = static_cast<int16_t>(raw[idx * 2 + 1]);

  int32_t in_deadzone = 0;
  if (x > 0x38 && x < 0xc8) in_deadzone += 1;
  if (y > 0x38 && y < 0xc8) in_deadzone += 1;
  if (in_deadzone == 2) {
    return -1;
  }

  const double ang = atan2(static_cast<double>(x - 0x80), static_cast<double>(y - 0x80));
  const int16_t rad100 = static_cast<int16_t>(static_cast<int32_t>(ang * static_cast<double>(100)));
  int32_t d = static_cast<int32_t>(rad100) - 0x13a;
  if (d < 0) d = -d;
  const int16_t d16 = static_cast<int16_t>(d);
  // Matches 0x00591708 float literal (0x3ed0b6a0 = 128/314 = 0.407643318f)
  return static_cast<int32_t>(static_cast<float>(d16) * (static_cast<float>(128) / static_cast<float>(314)));
}

extern "C" uintptr_t CL_CDECL CL_GetMainHwnd(void); // 0x004011b0

// 0x00430660 FUN_00430660 (CL_InputMgr_GetKeyState)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_THISCALL CL_InputMgr_GetKeyState(void* self, uint32_t key_idx, int32_t dev_idx) {
  const uint8_t* p = reinterpret_cast<const uint8_t*>(self);
  uint32_t beg_h = 0U, end_h = 0U;
  memcpy(&beg_h, p + 0x08U, 4U);
  if (beg_h == 0U) {
    return 0U;
  }
  memcpy(&end_h, p + 0x0cU, 4U);
  const uint8_t* beg = cl_ptr32_decode<uint8_t>(beg_h);
  const uint8_t* end = cl_ptr32_decode<uint8_t>(end_h);
  if (((end - beg) / 0x2054) == 0) {
    return 0U;
  }
  return static_cast<uint32_t>(beg[static_cast<size_t>(dev_idx) * 0x2054U + 4U + (key_idx & 0xffU)]);
}

// 0x004306b0 FUN_004306b0 (CL_InputMgr_GetJoyState)
// @verified: emu_ab
// @vita: yes
extern "C" void* CL_THISCALL CL_InputMgr_GetJoyState(void* self) {
  uint8_t* p = reinterpret_cast<uint8_t*>(self);
  if (*reinterpret_cast<const uint32_t*>(p + 0x18) == 0U) {
    return nullptr;
  }
  return p + 0x70;
}

// 0x004319a0 FUN_004319a0 (CL_Pad_GetJoyBtnByte)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t CL_CDECL CL_Pad_GetJoyBtnByte(const void* joy_state, int32_t btn_idx) {
  if (btn_idx < 0) {
    return 0U;
  }
  return reinterpret_cast<const uint8_t*>(joy_state)[0x30 + btn_idx];
}

// 0x00430950 FUN_00430950 (CL_InputMgr_GetJoyEventCount)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_THISCALL CL_InputMgr_GetJoyEventCount(void* self) {
  const uintptr_t ep = get_enum_storage(reinterpret_cast<const uint8_t*>(self));
  if (ep == 0U) {
    return -1;
  }
  return *reinterpret_cast<const int32_t*>(reinterpret_cast<const uint8_t*>(ep) + 0x14c);
}

// 0x00430970 FUN_00430970 (CL_InputMgr_GetJoyEvent)
// @verified: emu_ab
// @vita: yes
extern "C" void* CL_THISCALL CL_InputMgr_GetJoyEvent(void* self, int32_t idx) {
  const uintptr_t ep = get_enum_storage(reinterpret_cast<const uint8_t*>(self));
  if (ep == 0U || idx < 0 || idx > 0x31) {
    return nullptr;
  }
  return reinterpret_cast<uint8_t*>(ep) + 0x150 + idx * 0x14;
}

// 0x004303a0 FUN_004303a0 (CL_InputMgr_PollImmed)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_THISCALL CL_InputMgr_PollImmed(void* self) {
  if (CL_GLOBAL_VAR(uint8_t, g_InputEnabledB, 0x005a51cc) == 0U) {
    return;
  }
#if !defined(CL_VITA)
  uint8_t* p = reinterpret_cast<uint8_t*>(self);
  typedef int32_t (CL_STDCALL *PFN_GDD)(void*, uint32_t, void*, uint32_t*, uint32_t);
  typedef int32_t (CL_STDCALL *PFN_GDS)(void*, uint32_t, void*);
  typedef int32_t (CL_STDCALL *PFN_Acq)(void*);

  uint32_t beg_h = 0U, end_h = 0U;
  memcpy(&beg_h, p + 0x08U, 4U);
  memcpy(&end_h, p + 0x0cU, 4U);
  if (beg_h != 0U && beg_h != end_h) {
    uint32_t* cur = cl_ptr32_decode<uint32_t>(beg_h);
    uint32_t* end = cl_ptr32_decode<uint32_t>(end_h);
    while (cur != end) {
      if (cur[0] != 0U) {
        void* kdev = cl_ptr32_decode<void>(cur[0]);
        void** kvt = *reinterpret_cast<void***>(kdev);
        uint32_t* cnt_p = cur + 0x81;
        *cnt_p = 0xffffffffU;
        int32_t hr = reinterpret_cast<PFN_GDD>(kvt[0x28 / 4])(kdev, 0x14U, nullptr, cnt_p, 1U);
        CL_GLOBAL_VAR(int32_t, g_InputHResult, 0x0067899c) = hr;
        if (hr < 0) {
          do {
            hr = reinterpret_cast<PFN_Acq>(kvt[0x1c / 4])(kdev);
            CL_GLOBAL_VAR(int32_t, g_InputHResult, 0x0067899c) = hr;
          } while (static_cast<uint32_t>(hr) == 0x8007001eU);
        } else if (*cnt_p < 0x100U) {
          if (*cnt_p != 0U) {
            hr = reinterpret_cast<PFN_GDD>(kvt[0x28 / 4])(kdev, 0x14U, cnt_p + 1, cnt_p, 0U);
            CL_GLOBAL_VAR(int32_t, g_InputHResult, 0x0067899c) = hr;
          }
          if (*cnt_p == 0U || hr >= 0) {
            memcpy(cur + 0x41, cur + 0x01, 0x100U);
            uint8_t* keys = reinterpret_cast<uint8_t*>(cur + 0x01);
            const int32_t n_down = static_cast<int32_t>(cur[0x714]);
            for (int32_t i = 0; i < n_down; ++i) {
              keys[cur[0x715 + i]] = 0x40U;
            }
            const int32_t n_up = static_cast<int32_t>(cur[0x613]);
            for (int32_t i = 0; i < n_up; ++i) {
              keys[cur[0x614 + i]] = 0U;
            }
            cur[0x613] = 0U;
            cur[0x714] = 0U;
            const int32_t n_ev = static_cast<int32_t>(*cnt_p);
            for (int32_t i = 0; i < n_ev; ++i) {
              const uint32_t kcode = cnt_p[1 + i * 5];
              const uint8_t kdata = static_cast<uint8_t>(cnt_p[2 + i * 5] & 0xffU);
              if (kdata == 0x80U) {
                keys[kcode] = 0x80U;
                cur[cur[0x714] + 0x715] = kcode;
                cur[0x714] += 1U;
              } else {
                keys[kcode] = 0x20U;
                cur[cur[0x613] + 0x614] = kcode;
                cur[0x613] += 1U;
              }
            }
          } else {
            do {
              hr = reinterpret_cast<PFN_Acq>(kvt[0x1c / 4])(kdev);
              CL_GLOBAL_VAR(int32_t, g_InputHResult, 0x0067899c) = hr;
            } while (static_cast<uint32_t>(hr) == 0x8007001eU);
          }
        } else {
          CL_InputMgr_PollKeyboards(self);
        }
      }
      cur += 0x815;
    }
  }

  uint32_t mouse_h = 0U;
  memcpy(&mouse_h, p + 0x24U, 4U);
  if (mouse_h != 0U) {
    memcpy(p + 0x4cU, p + 0x28U, 0x10U);
    void* mdev = cl_ptr32_decode<void>(mouse_h);
    void** mvt = *reinterpret_cast<void***>(mdev);
    int32_t hr = reinterpret_cast<PFN_GDS>(mvt[0x24 / 4])(mdev, 0x10U, p + 0x28U);
    CL_GLOBAL_VAR(int32_t, g_InputHResult, 0x0067899c) = hr;
    if (static_cast<uint32_t>(hr) == 0x8007001eU) {
      reinterpret_cast<PFN_Acq>(mvt[0x1c / 4])(mdev);
      do {
        hr = reinterpret_cast<PFN_Acq>(mvt[0x1c / 4])(mdev);
        CL_GLOBAL_VAR(int32_t, g_InputHResult, 0x0067899c) = hr;
      } while (static_cast<uint32_t>(hr) == 0x8007001eU);
    }
  }

  uint32_t joy_h = 0U;
  memcpy(&joy_h, p + 0x18U, 4U);
  if (joy_h != 0U) {
    memcpy(p + 0x1d0U, p + 0x70U, 0x50U);
    void* jdev = cl_ptr32_decode<void>(joy_h);
    void** jvt = *reinterpret_cast<void***>(jdev);
    int32_t hr = reinterpret_cast<PFN_GDS>(jvt[0x24 / 4])(jdev, 0x50U, p + 0x70U);
    CL_GLOBAL_VAR(int32_t, g_InputHResult, 0x0067899c) = hr;
    if (static_cast<uint32_t>(hr) == 0x8007001eU) {
      reinterpret_cast<PFN_Acq>(jvt[0x1c / 4])(jdev);
      do {
        hr = reinterpret_cast<PFN_Acq>(jvt[0x1c / 4])(jdev);
        CL_GLOBAL_VAR(int32_t, g_InputHResult, 0x0067899c) = hr;
      } while (static_cast<uint32_t>(hr) == 0x8007001eU);
    }
  }
#else
  CL_InputMgr_PollKeyboards(self);
#endif
}

// 0x00430800 FUN_00430800 (CL_InputMgr_PollJoyBuffered)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t CL_THISCALL CL_InputMgr_PollJoyBuffered(void* self) {
  const uintptr_t ep_raw = get_enum_storage(reinterpret_cast<const uint8_t*>(self));
  if (ep_raw == 0U) {
    return 0U;
  }
#if !defined(CL_VITA)
  uint8_t* ep = reinterpret_cast<uint8_t*>(ep_raw);
  *reinterpret_cast<int32_t*>(ep + 0x14cU) = 0;
  const int32_t cnt = *reinterpret_cast<int32_t*>(ep + 0x538U);
  typedef int32_t (CL_STDCALL *PFN_V0)(void*);
  typedef int32_t (CL_STDCALL *PFN_GDD)(void*, uint32_t, void*, int32_t*, uint32_t);
  for (int32_t i = 0; i < cnt; ++i) {
    const uint32_t dh = *reinterpret_cast<const uint32_t*>(ep + 0x53cU + static_cast<size_t>(i) * 4U);
    void* dev = cl_ptr32_decode<void>(dh);
    void** vt = *reinterpret_cast<void***>(dev);
    CL_GLOBAL_VAR(int32_t, g_InputHResult, 0x0067899c) = reinterpret_cast<PFN_V0>(vt[0x1c / 4])(dev);
    int32_t hr = reinterpret_cast<PFN_V0>(vt[100 / 4])(dev);
    CL_GLOBAL_VAR(int32_t, g_InputHResult, 0x0067899c) = hr;
    if (hr < 0) {
      hr = reinterpret_cast<PFN_V0>(vt[0x1c / 4])(dev);
      CL_GLOBAL_VAR(int32_t, g_InputHResult, 0x0067899c) = hr;
      if (static_cast<uint32_t>(hr) == 0x8007001eU) {
        return 0U;
      }
    }
    while (*reinterpret_cast<int32_t*>(ep + 0x14cU) < 0x32) {
      const int32_t cur_ev = *reinterpret_cast<int32_t*>(ep + 0x14cU);
      int32_t req = 0x32 - cur_ev;
      hr = reinterpret_cast<PFN_GDD>(vt[0x28 / 4])(
          dev, 0x14U, ep + 0x150U + static_cast<size_t>(cur_ev) * 0x14U, &req, 0U);
      CL_GLOBAL_VAR(int32_t, g_InputHResult, 0x0067899c) = hr;
      if (hr == 1) {
        CL_NoOpLog();
        break;
      }
      if (static_cast<uint32_t>(hr) == 0x8007001eU) {
        CL_GLOBAL_VAR(int32_t, g_InputHResult, 0x0067899c) = reinterpret_cast<PFN_V0>(vt[0x1c / 4])(dev);
        break;
      }
      if (hr < 0 || req == 0) break;
      *reinterpret_cast<int32_t*>(ep + 0x14cU) = cur_ev + req;
    }
  }
  return 1U;
#else
  CL_NoOpLog();
  return 0U;
#endif
}

// 0x004317b0 FUN_004317b0 (CL_Pad_FillFromKeyboard)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Pad_FillFromKeyboard(uint8_t* out_pkt) {
  void* inp = reinterpret_cast<void*>(CL_GLOBAL_VAR(uintptr_t, g_InputManager, 0x00630bc8));
  const uint8_t lalt = static_cast<uint8_t>(CL_InputMgr_GetKeyState(inp, 0x38U, 0));
  const uint8_t ralt = static_cast<uint8_t>(CL_InputMgr_GetKeyState(inp, 0xb8U, 0));
  const uint8_t f4 = static_cast<uint8_t>(CL_InputMgr_GetKeyState(inp, 0x3eU, 0));
  if (f4 != 0U && (ralt != 0U || lalt != 0U)) {
    const uintptr_t hwnd = CL_GetMainHwnd();
#if !defined(CL_VITA)
    cl_plat_post_close(static_cast<uint32_t>(hwnd));
#else
    (void)hwnd;
#endif
  }
  if (static_cast<uint8_t>(CL_InputMgr_GetKeyState(inp, 200U, 0)) != 0U) out_pkt[2] &= 0xefU;
  if (static_cast<uint8_t>(CL_InputMgr_GetKeyState(inp, 0xd0U, 0)) != 0U) out_pkt[2] &= 0xbfU;
  if (static_cast<uint8_t>(CL_InputMgr_GetKeyState(inp, 0xcdU, 0)) != 0U) out_pkt[2] &= 0xdfU;
  if (static_cast<uint8_t>(CL_InputMgr_GetKeyState(inp, 0xcbU, 0)) != 0U) out_pkt[2] &= 0x7fU;
  if (static_cast<uint8_t>(CL_InputMgr_GetKeyState(inp, 0x21U, 0)) != 0U) out_pkt[3] &= 0x7fU;
  if (static_cast<uint8_t>(CL_InputMgr_GetKeyState(inp, 0x1cU, 0)) != 0U) out_pkt[2] &= 0xf7U;
  if (static_cast<uint8_t>(CL_InputMgr_GetKeyState(inp, 0x20U, 0)) != 0U) out_pkt[3] &= 0xdfU;
  if (static_cast<uint8_t>(CL_InputMgr_GetKeyState(inp, 1U, 0)) != 0U) out_pkt[3] &= 0xdfU;

  const int32_t* js = reinterpret_cast<const int32_t*>(CL_InputMgr_GetJoyState(inp));
  if (js != nullptr) { /* 0x4318de: test %eax,%eax; je 0x43198f */
    if (js[0] < 0x41 || js[0] > 0xbf) out_pkt[6] = static_cast<uint8_t>(js[0]);
    if (js[1] < 0x41 || js[1] > 0xbf) out_pkt[7] = static_cast<uint8_t>(js[1]);
    const uint8_t* jb = reinterpret_cast<const uint8_t*>(js);
    if (jb[0x30] != 0U) out_pkt[3] &= 0x7fU;
    if (jb[0x31] != 0U) out_pkt[3] &= 0xdfU;
    if (jb[0x32] != 0U) out_pkt[2] &= 0xf7U;
    const uint32_t pov = static_cast<uint32_t>(js[8]);
    if (pov != 0xffffffffU) {
      if (pov > 0x1193U && pov < 0x34bdU) out_pkt[6] = 0xffU;
      if (pov > 0x34bbU && pov < 0x57e5U) out_pkt[7] = 0xffU;
      if (pov > 0x57e3U && pov < 0x7b0dU) out_pkt[6] = 0U;
      if (pov > 0x7b0bU || pov < 0x1195U) out_pkt[7] = 0U;
    }
  }
}

// 0x004319c0 FUN_004319c0 (CL_Pad_FillFromJoystick)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Pad_FillFromJoystick(uint8_t* out_pkt) {
  void* inp = reinterpret_cast<void*>(CL_GLOBAL_VAR(uintptr_t, g_InputManager, 0x00630bc8));
  const uint8_t lalt = static_cast<uint8_t>(CL_InputMgr_GetKeyState(inp, 0x38U, 0));
  const uint8_t ralt = static_cast<uint8_t>(CL_InputMgr_GetKeyState(inp, 0xb8U, 0));
  const uint8_t f4 = static_cast<uint8_t>(CL_InputMgr_GetKeyState(inp, 0x3eU, 0));
  if (f4 != 0U && (ralt != 0U || lalt != 0U)) {
    const uintptr_t hwnd = CL_GetMainHwnd();
#if !defined(CL_VITA)
    cl_plat_post_close(static_cast<uint32_t>(hwnd));
#else
    (void)hwnd;
#endif
  }
  const int32_t* kb_a = CL_GLOBAL_PTR(int32_t, g_KeyBindingTableA, 0x005bd2bc);
  const int32_t* kb_b = CL_GLOBAL_PTR(int32_t, g_KeyBindingTableB, 0x005bd324);
  if (static_cast<uint8_t>(CL_InputMgr_GetKeyState(inp, static_cast<uint32_t>(kb_a[8]), 0)) > 0x3fU) out_pkt[3] &= 0x7fU;
  if (static_cast<uint8_t>(CL_InputMgr_GetKeyState(inp, static_cast<uint32_t>(kb_a[9]), 0)) > 0x3fU) out_pkt[3] &= 0xbfU;
  if (static_cast<uint8_t>(CL_InputMgr_GetKeyState(inp, static_cast<uint32_t>(kb_a[10]), 0)) > 0x3fU) out_pkt[3] &= 0xdfU;
  if (static_cast<uint8_t>(CL_InputMgr_GetKeyState(inp, static_cast<uint32_t>(kb_a[12]), 0)) > 0x3fU) out_pkt[3] &= 0xefU;
  if (static_cast<uint8_t>(CL_InputMgr_GetKeyState(inp, static_cast<uint32_t>(kb_a[11]), 0)) > 0x3fU) out_pkt[3] &= 0xfbU;
  if (static_cast<uint8_t>(CL_InputMgr_GetKeyState(inp, static_cast<uint32_t>(kb_a[13]), 0)) > 0x3fU) out_pkt[3] &= 0xf7U;
  if (static_cast<uint8_t>(CL_InputMgr_GetKeyState(inp, static_cast<uint32_t>(kb_a[14]), 0)) > 0x3fU) out_pkt[3] &= 0xfdU;
  if (static_cast<uint8_t>(CL_InputMgr_GetKeyState(inp, static_cast<uint32_t>(kb_a[15]), 0)) > 0x3fU) out_pkt[3] &= 0xfeU;
  if (static_cast<uint8_t>(CL_InputMgr_GetKeyState(inp, 0x1cU, 0)) > 0x3fU) out_pkt[2] &= 0xf7U;
  if (static_cast<uint8_t>(CL_InputMgr_GetKeyState(inp, 1U, 0)) > 0x3fU) out_pkt[2] &= 0xf7U;
  if (static_cast<uint8_t>(CL_InputMgr_GetKeyState(inp, static_cast<uint32_t>(kb_a[16]), 0)) > 0x3fU) out_pkt[2] &= 0xf7U;
  if (static_cast<uint8_t>(CL_InputMgr_GetKeyState(inp, static_cast<uint32_t>(kb_a[17]), 0)) > 0x3fU) out_pkt[2] &= 0xfeU;

  const uint8_t preset = CL_GLOBAL_VAR(uint8_t, g_UdConfPresetIndex, 0x00ad0429);
  if (static_cast<uint8_t>(CL_InputMgr_GetKeyState(inp, static_cast<uint32_t>(kb_a[23]), 0)) < 0x40U) {
    if (preset < 2U) {
      if (static_cast<uint8_t>(CL_InputMgr_GetKeyState(inp, 200U, 0)) > 0x3fU) out_pkt[2] &= 0xefU;
      if (static_cast<uint8_t>(CL_InputMgr_GetKeyState(inp, 0xd0U, 0)) > 0x3fU) out_pkt[2] &= 0xbfU;
      if (static_cast<uint8_t>(CL_InputMgr_GetKeyState(inp, 0xcbU, 0)) > 0x3fU) out_pkt[2] &= 0x7fU;
      if (static_cast<uint8_t>(CL_InputMgr_GetKeyState(inp, 0xcdU, 0)) > 0x3fU) out_pkt[2] &= 0xdfU;
    }
  } else {
    if (static_cast<uint8_t>(CL_InputMgr_GetKeyState(inp, 200U, 0)) > 0x3fU) out_pkt[5] = 0U;
    if (static_cast<uint8_t>(CL_InputMgr_GetKeyState(inp, 0xd0U, 0)) > 0x3fU) out_pkt[5] = 0xffU;
    if (static_cast<uint8_t>(CL_InputMgr_GetKeyState(inp, 0xcbU, 0)) > 0x3fU) out_pkt[4] = 0U;
    if (static_cast<uint8_t>(CL_InputMgr_GetKeyState(inp, 0xcdU, 0)) > 0x3fU) out_pkt[4] = 0xffU;
  }
  if (static_cast<uint8_t>(CL_InputMgr_GetKeyState(inp, static_cast<uint32_t>(kb_a[18]), 0)) > 0x3fU) out_pkt[5] = 0U;
  if (static_cast<uint8_t>(CL_InputMgr_GetKeyState(inp, static_cast<uint32_t>(kb_a[19]), 0)) > 0x3fU) out_pkt[5] = 0xffU;
  if (static_cast<uint8_t>(CL_InputMgr_GetKeyState(inp, static_cast<uint32_t>(kb_a[20]), 0)) > 0x3fU) out_pkt[4] = 0U;
  if (static_cast<uint8_t>(CL_InputMgr_GetKeyState(inp, static_cast<uint32_t>(kb_a[21]), 0)) > 0x3fU) out_pkt[4] = 0xffU;

  const int32_t* js = reinterpret_cast<const int32_t*>(CL_InputMgr_GetJoyState(inp));
  if (js == nullptr) { /* 0x431ccf: test %edi,%edi; je 0x431f34 */
    return;
  }
  if (preset > 1U) {
    const uint8_t shift_k = static_cast<uint8_t>(CL_InputMgr_GetKeyState(inp, static_cast<uint32_t>(kb_a[23]), 0));
    if (shift_k == 0U) {
      if (js[0] < 0x41 || js[0] > 0xbf) out_pkt[6] = static_cast<uint8_t>(js[0]);
      if (js[1] < 0x41 || js[1] > 0xbf) out_pkt[7] = static_cast<uint8_t>(js[1]);
    } else {
      if (js[0] < 0x41 || js[0] > 0xbf) out_pkt[4] = static_cast<uint8_t>(js[0]);
      if (js[1] < 0x41 || js[1] > 0xbf) out_pkt[5] = static_cast<uint8_t>(js[1]);
    }
    const uint32_t pov = static_cast<uint32_t>(js[8]);
    if (preset == 2U) {
      if (pov != 0xffffffffU) {
        if (pov > 0x1193U && pov < 0x34bdU) out_pkt[6] = 0xffU;
        if (pov > 0x34bbU && pov < 0x57e5U) out_pkt[7] = 0xffU;
        if (pov > 0x57e3U && pov < 0x7b0dU) out_pkt[6] = 0U;
        if (pov > 0x7b0bU || pov < 0x1195U) out_pkt[7] = 0U;
      }
    } else if (preset == 3U) {
      if (pov != 0xffffffffU) {
        if (pov > 0x1193U && pov < 0x34bdU) out_pkt[4] = 0xffU;
        if (pov > 0x34bbU && pov < 0x57e5U) out_pkt[5] = 0xffU;
        if (pov > 0x57e3U && pov < 0x7b0dU) out_pkt[4] = 0U;
        if (pov > 0x7b0bU || pov < 0x1195U) out_pkt[5] = 0U;
      }
      if (js[2] < 0x41 || js[2] > 0xbf) out_pkt[4] = static_cast<uint8_t>(js[2]);
      if (js[5] < 0x41 || js[5] > 0xbf) out_pkt[5] = static_cast<uint8_t>(js[5]);
    }
  }
  if (CL_Pad_GetJoyBtnByte(js, static_cast<int32_t>(kb_b[8])) > 0x3fU) out_pkt[3] &= 0x7fU;
  if (CL_Pad_GetJoyBtnByte(js, static_cast<int32_t>(kb_b[9])) > 0x3fU) out_pkt[3] &= 0xbfU;
  if (CL_Pad_GetJoyBtnByte(js, static_cast<int32_t>(kb_b[10])) > 0x3fU) out_pkt[3] &= 0xdfU;
  if (CL_Pad_GetJoyBtnByte(js, static_cast<int32_t>(kb_b[12])) > 0x3fU) out_pkt[3] &= 0xefU;
  if (CL_Pad_GetJoyBtnByte(js, static_cast<int32_t>(kb_b[11])) > 0x3fU) out_pkt[3] &= 0xfbU;
  if (CL_Pad_GetJoyBtnByte(js, static_cast<int32_t>(kb_b[13])) > 0x3fU) out_pkt[3] &= 0xf7U;
  if (CL_Pad_GetJoyBtnByte(js, static_cast<int32_t>(kb_b[14])) > 0x3fU) out_pkt[3] &= 0xfdU;
  if (CL_Pad_GetJoyBtnByte(js, static_cast<int32_t>(kb_b[15])) > 0x3fU) out_pkt[3] &= 0xfeU;
  if (CL_Pad_GetJoyBtnByte(js, static_cast<int32_t>(kb_b[16])) > 0x3fU) out_pkt[2] &= 0xf7U;
  if (CL_Pad_GetJoyBtnByte(js, static_cast<int32_t>(kb_b[17])) > 0x3fU) out_pkt[2] &= 0xfeU;
}

// 0x00431f40 FUN_00431f40 (CL_Pad_FillFromJoyBuffered)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Pad_FillFromJoyBuffered(uint8_t* out_pkt) {
  void* inp = reinterpret_cast<void*>(CL_GLOBAL_VAR(uintptr_t, g_InputManager, 0x00630bc8));
  uint32_t* w = CL_GLOBAL_PTR(uint32_t, g_PadWorkBuf, 0x006789d8);
  const int32_t cnt = CL_InputMgr_GetJoyEventCount(inp);
  for (int32_t i = 0; i < cnt; ++i) {
    const uint32_t* ev = reinterpret_cast<const uint32_t*>(CL_InputMgr_GetJoyEvent(inp, i));
    if (ev != nullptr) { /* 0x431f64: cmp %ebx,%eax; je 0x431f75 */
      w[ev[4]] = ev[1];
    }
  }
  if (w[8] == 0x80U) out_pkt[3] &= 0x7fU;
  if (w[9] == 0x80U) out_pkt[3] &= 0xbfU;
  if (w[10] == 0x80U) out_pkt[3] &= 0xdfU;
  if (w[12] == 0x80U) out_pkt[3] &= 0xefU;
  if (w[11] == 0x80U) out_pkt[3] &= 0xfbU;
  if (w[13] == 0x80U) out_pkt[3] &= 0xf7U;
  if (w[14] == 0x80U) out_pkt[3] &= 0xfdU;
  if (w[15] == 0x80U) out_pkt[3] &= 0xfeU;
  if (w[16] == 0x80U) out_pkt[2] &= 0xf7U;
  if (w[17] == 0x80U) out_pkt[2] &= 0xfeU;
  if (w[23] == 0x80U) {
    w[22] = 0xffffffffU;
    if (w[3] == 0x80U) out_pkt[5] = 0U;
    if (w[4] == 0x80U) out_pkt[5] = 0xffU;
    if (w[5] == 0x80U) out_pkt[4] = 0U;
    if (w[6] == 0x80U) out_pkt[4] = 0xffU;
  }
  if (w[18] == 0x80U) out_pkt[5] = 0U;
  if (w[19] == 0x80U) out_pkt[5] = 0xffU;
  if (w[20] == 0x80U) out_pkt[4] = 0U;
  if (w[21] == 0x80U) out_pkt[4] = 0xffU;
  if (w[22] != 0xffffffffU) {
    if (w[22] > 0x1193U && w[22] < 0x34bdU) out_pkt[4] = 0xffU;
    if (w[22] > 0x34bbU && w[22] < 0x57e5U) out_pkt[5] = 0xffU;
    if (w[22] > 0x57e3U && w[22] < 0x7b0dU) out_pkt[4] = 0U;
    if (w[22] > 0x7b0bU || w[22] < 0x1195U) out_pkt[5] = 0U;
  }
  if (w[25] != 0x80U || w[24] != 0x80U) {
    out_pkt[4] = static_cast<uint8_t>(w[25]);
    out_pkt[5] = static_cast<uint8_t>(w[24]);
  }
  if (w[1] == 0x80U && w[2] == 0x80U) {
    if (w[23] != 0x80U) {
      if (w[3] == 0x80U) out_pkt[2] &= 0xefU;
      if (w[4] == 0x80U) out_pkt[2] &= 0xbfU;
      if (w[5] == 0x80U) out_pkt[2] &= 0x7fU;
      if (w[6] == 0x80U) out_pkt[2] &= 0xdfU;
    }
  } else if (w[23] == 0x80U) {
    out_pkt[4] = static_cast<uint8_t>(w[1]);
    out_pkt[5] = static_cast<uint8_t>(w[2]);
  } else {
    out_pkt[6] = static_cast<uint8_t>(w[1]);
    out_pkt[7] = static_cast<uint8_t>(w[2]);
  }
  if (w[7] != 0xffffffffU) {
    if (w[7] > 0x1193U && w[7] < 0x34bdU) out_pkt[6] = 0xffU;
    if (w[7] > 0x34bbU && w[7] < 0x57e5U) out_pkt[7] = 0xffU;
    if (w[7] > 0x57e3U && w[7] < 0x7b0dU) out_pkt[6] = 0U;
    if (w[7] > 0x7b0bU || w[7] < 0x1195U) out_pkt[7] = 0U;
  }
}

// 0x004316b0 FUN_004316b0 (CL_Pad_BuildPacket)
// @verified: emu_ab, wine_hook, host_test
// @vita: yes
extern "C" void CL_CDECL CL_Pad_BuildPacket(uint32_t port, uint32_t slot, uint8_t* out_pkt) {
  (void)port;
  (void)slot;
  memset(out_pkt + 1, 0xff, 31);
  out_pkt[0] = 0x00;
  out_pkt[1] = 0x74;
  out_pkt[4] = 0x80;
  out_pkt[5] = 0x80;
  out_pkt[6] = 0x80;
  out_pkt[7] = 0x80;

  uintptr_t inp = CL_GLOBAL_VAR(uintptr_t, g_InputManager, 0x00630bc8);
  if (inp == 0 ||
      CL_GLOBAL_VAR(uint8_t, g_InputEnabledA, 0x005bd390) == 0 ||
      CL_GLOBAL_VAR(uint8_t, g_InputEnabledB, 0x005a51cc) == 0) {
    return;
  }

  int32_t active_port = CL_GLOBAL_VAR(int32_t, g_InputActivePort, 0x00678a44);
  int32_t& prev_port = CL_GLOBAL_VAR(int32_t, g_InputPrevActivePort, 0x00678a48);
  if (prev_port != active_port) {
    CL_InputMgr_PollDevices(reinterpret_cast<void*>(inp));
    CL_Pad_ClearWork();
    active_port = CL_GLOBAL_VAR(int32_t, g_InputActivePort, 0x00678a44);
  }
  prev_port = active_port;
  if (active_port == -1) {
    return;
  }

  void* inp_ptr = reinterpret_cast<void*>(inp);
  if (active_port == 0) {
    CL_InputMgr_PollImmed(inp_ptr);
    CL_Pad_FillFromKeyboard(out_pkt);
    CL_InputMgr_PollEnumDevices(inp_ptr);
  } else {
    const uint8_t buffered = CL_InputMgr_PollJoyBuffered(inp_ptr);
    if (buffered == 1U) {
      CL_Pad_FillFromJoyBuffered(out_pkt);
      CL_InputMgr_PollKeyboards(inp_ptr);
      CL_InputMgr_ZeroJoyState(inp_ptr);
      CL_InputMgr_ZeroMouseState(inp_ptr);
    } else {
      CL_InputMgr_PollImmed(inp_ptr);
      CL_Pad_FillFromJoystick(out_pkt);
      CL_InputMgr_PollEnumDevices(inp_ptr);
    }
  }
#if !defined(CL_WIN32_HOOK)
  cl_plat_pad_poll(static_cast<int32_t>(port), static_cast<int32_t>(slot), out_pkt);
#endif
}

// 0x00432210 FUN_00432210 (CL_Pad_InitPort)
// @verified: emu_ab, wine_hook, host_test
// @vita: yes
extern "C" void CL_CDECL CL_Pad_InitPort(int32_t port, int32_t slot) {
  (void)slot;
  uint8_t* base = CL_GLOBAL_PTR(uint8_t, g_PadStructs, 0x00ad6428);
  uint8_t* p = base + port * 0x880;

  *reinterpret_cast<int16_t*>(p + 0x846) = static_cast<int16_t>(port);
  *reinterpret_cast<int16_t*>(p + 0x848) = 0;
  *reinterpret_cast<int16_t*>(p + 0x868) = 0;
  *reinterpret_cast<int16_t*>(p + 0x866) = 0;
  *reinterpret_cast<int16_t*>(p + 0x864) = 0;
  *reinterpret_cast<int16_t*>(p + 0x862) = 0;
  *reinterpret_cast<int16_t*>(p + 0x860) = 0;
  *reinterpret_cast<int16_t*>(p + 0x85e) = 0;
  p[0x85d] = 0;
  *reinterpret_cast<int16_t*>(p + 0x852) = 0;
  *reinterpret_cast<int16_t*>(p + 0x84e) = 0;
  *reinterpret_cast<int16_t*>(p + 0x84c) = 0;
  p[0x85c] = static_cast<uint8_t>(port);
  *reinterpret_cast<int16_t*>(p + 0x84a) = 0;

  memset(p + 0x800, 0, 0x20);
  memset(p + 0x830, 0, 6);
  memset(p + 0x840, 0, 6);

  CL_GLOBAL_PTR(uint16_t, g_PadRepeatCntB, 0x00ad03fa)[port * 2] = 0;
  CL_GLOBAL_PTR(uint16_t, g_PadRepeatCntA, 0x00ad03f8)[port * 2] = 0;
  CL_GLOBAL_PTR(uint32_t, g_PadBtnRepeatArr, 0x00ad9cf0)[port] = 0;
  CL_GLOBAL_PTR(uint32_t, g_PadReplayMask, 0x00af5f20)[port] = 0;
  CL_GLOBAL_PTR(uint32_t, g_PadBtnTrigArr, 0x00ad9cf8)[port] = 0;
  CL_GLOBAL_PTR(uint32_t, g_PadBtnHist3, 0x00ad9d24)[port] = 0;
  CL_GLOBAL_PTR(uint32_t, g_PadBtnHist2, 0x00ad9d1c)[port] = 0;
  CL_GLOBAL_PTR(uint32_t, g_PadBtnHist1, 0x00ad9d14)[port] = 0;
  CL_GLOBAL_PTR(uint32_t, g_PadBtnCur, 0x00ad9d0c)[port] = 0;

  uint16_t* raw = CL_GLOBAL_PTR(uint16_t, g_PadAxisRaw, 0x00ad9a00);
  raw[port * 4 + 3] = 0x80U;
  raw[port * 4 + 2] = 0x80U;
  raw[port * 4 + 1] = 0x80U;
  raw[port * 4 + 0] = 0x80U;

  int16_t* ang = CL_GLOBAL_PTR(int16_t, g_PadStickAngle, 0x00ad99f8);
  ang[port * 2 + 1] = -1;
  ang[port * 2 + 0] = -1;

  p[0x830] = 0;
  p[0x831] = 1;
  memset(p + 0x832, 0xff, 4);
  CL_Pad_SetSubState(p, 1);
  *reinterpret_cast<int16_t*>(p + 0x84e) = 7;
  CL_GLOBAL_PTR(uint32_t, g_PadPortReady, 0x006789d0)[port] = 0;
  CL_GLOBAL_VAR(uint32_t, g_PadWorkZero, 0x006789b0) = 0;
  CL_Pad_ClearWork();
}

// 0x004321e0 FUN_004321e0 (CL_PadSys_Init)
// @verified: emu_ab, wine_hook, host_test
// @vita: yes
extern "C" void CL_CDECL CL_PadSys_Init(void) {
  CL_GLOBAL_VAR(uint32_t, g_PadInitZeroA, 0x00630dec) = 0;
  CL_GLOBAL_VAR(uint32_t, g_PadWorkZero, 0x006789b0) = 0;
  for (int32_t i = 0; i < 2; ++i) {
    CL_Pad_InitPort(i, i >> 31);
  }
  CL_Pad_ClearWork();
}

// 0x00432370 FUN_00432370 (CL_Pad_StateMachine)
// @verified: emu_ab, wine_hook, host_test
// @vita: yes
extern "C" int32_t CL_CDECL CL_Pad_StateMachine(void* pad_ptr) {
  uint8_t* p = reinterpret_cast<uint8_t*>(pad_ptr);
  if (*reinterpret_cast<int16_t*>(p + 0x84c) == 7) {
    int16_t* ang = CL_GLOBAL_PTR(int16_t, g_PadStickAngle, 0x00ad99f8);
    const int8_t port_idx = static_cast<int8_t>(p[0x85c]);
    for (int32_t i = 0; i < 2; ++i) {
      ang[port_idx * 2 + i] = static_cast<int16_t>(CL_Pad_CalcStickAngle(port_idx, i));
    }
  }

  switch (*reinterpret_cast<int16_t*>(p + 0x84e)) {
    case 0:
      if (p[0x85d] != 0) {
        FUN_00453ab0_nop(p);
        p[0x85d] = 0;
      }
      break;
    case 1:
      *reinterpret_cast<int16_t*>(p + 0x84e) = 2;
      *reinterpret_cast<int16_t*>(p + 0x852) = 0;
      break;
    case 2:
      *reinterpret_cast<int16_t*>(p + 0x84c) = 4;
      *reinterpret_cast<int16_t*>(p + 0x84e) = 0;
      break;
    case 3:
      *reinterpret_cast<int16_t*>(p + 0x84e) = 4;
      break;
    case 4:
      *reinterpret_cast<int16_t*>(p + 0x84c) = 7;
      *reinterpret_cast<int16_t*>(p + 0x84e) = 5;
      break;
    case 5:
      if (*reinterpret_cast<int16_t*>(p + 0x84c) != 7) {
        *reinterpret_cast<int16_t*>(p + 0x84e) = 3;
      } else {
        CL_Pad_BuildPacket(
            static_cast<uint16_t>(*reinterpret_cast<int16_t*>(p + 0x846)),
            static_cast<uint16_t>(*reinterpret_cast<int16_t*>(p + 0x848)),
            p + 0x800);
        for (int32_t i = 0; i < 4; ++i) {
          *reinterpret_cast<int16_t*>(p + 0x854 + i * 2) =
              static_cast<int16_t>(0x80 - static_cast<int32_t>(p[0x804 + i]));
        }
        *reinterpret_cast<int16_t*>(p + 0x84e) = 6;
      }
      break;
    case 6:
      *reinterpret_cast<int16_t*>(p + 0x852) = 1;
      *reinterpret_cast<int16_t*>(p + 0x84e) = 0;
      break;
    case 7:
      *reinterpret_cast<int16_t*>(p + 0x84e) = 8;
      break;
    default:
      break;
  }
  return 1;
}

// 0x00428660 FUN_00428660 (CL_Pad_VblankUpdate)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Pad_VblankUpdate(void) {
  uint8_t& busy = CL_GLOBAL_VAR(uint8_t, g_PadPollBusy, 0x00677358);
  if (busy == 1U) {
    return 0U;
  }
  busy = 1U;
  uint16_t& seq = CL_GLOBAL_VAR(uint16_t, g_PadPollSeq, 0x00afd8e4);
  const uint16_t next_seq = static_cast<uint16_t>(seq + 1U);
  if (next_seq != 0U) {
    seq = next_seq;
  }
  CL_GLOBAL_VAR(uint32_t, g_PadPollTicks, 0x00af6abc) += 1U;

  uint8_t* pad_base = CL_GLOBAL_PTR(uint8_t, g_PadStructs, 0x00ad6428);
  uint16_t* axis_raw = CL_GLOBAL_PTR(uint16_t, g_PadAxisRaw, 0x00ad9a00);
  const uint32_t flag_a = CL_GLOBAL_VAR(uint16_t, g_PadInputFlagA, 0x00ad998c);
  const uint32_t hold_cnt = CL_GLOBAL_VAR(uint32_t, g_PadHoldTickCnt, 0x00675574);

  for (int32_t port = 0; port < 2; ++port) {
    uint8_t* p = pad_base + port * 0x880;
    const int16_t p_idx = *reinterpret_cast<int16_t*>(p + 0x846);
    const int16_t s_idx = *reinterpret_cast<int16_t*>(p + 0x848);
    CL_Pad_BuildPacket(static_cast<uint16_t>(p_idx), static_cast<uint16_t>(s_idx), p + 0x800);

    uint32_t btn = (static_cast<uint32_t>(p[0x802]) << 8 | static_cast<uint32_t>(p[0x803])) ^ 0xffffU;
    if (btn == 0xffffU) {
      btn = 0U;
    }
    *reinterpret_cast<uint32_t*>(p + 0x820) = btn;

    if (flag_a == 0U || hold_cnt == 0U) {
      CL_GLOBAL_PTR(uint32_t, g_PadBtnHist3, 0x00ad9d24)[port] =
          CL_GLOBAL_PTR(uint32_t, g_PadBtnHist2, 0x00ad9d1c)[port];
      CL_GLOBAL_PTR(uint32_t, g_PadBtnHist2, 0x00ad9d1c)[port] =
          CL_GLOBAL_PTR(uint32_t, g_PadBtnHist1, 0x00ad9d14)[port];
      CL_GLOBAL_PTR(uint32_t, g_PadBtnHist1, 0x00ad9d14)[port] =
          CL_GLOBAL_PTR(uint32_t, g_PadBtnCur, 0x00ad9d0c)[port];

      uint32_t cur_btn = btn;
      uint32_t& latch = CL_GLOBAL_PTR(uint32_t, g_PadLatchMask, 0x005bc26c)[port];
      if (latch != 0xffffffffU) {
        cur_btn |= latch;
      }
      latch = 0xffffffffU;
      CL_GLOBAL_PTR(uint32_t, g_PadBtnCur, 0x00ad9d0c)[port] = cur_btn;

      const uint32_t prev_btn = CL_GLOBAL_PTR(uint32_t, g_PadBtnHist1, 0x00ad9d14)[port];
      CL_GLOBAL_PTR(uint32_t, g_PadBtnTrigArr, 0x00ad9cf8)[port] = (~prev_btn) & cur_btn;

      uint16_t& rep_a = CL_GLOBAL_PTR(uint16_t, g_PadRepeatCntA, 0x00ad03f8)[port * 2];
      uint16_t& rep_b = CL_GLOBAL_PTR(uint16_t, g_PadRepeatCntB, 0x00ad03fa)[port * 2];
      if (cur_btn == prev_btn) {
        if (rep_a < 0x11U) {
          rep_a = static_cast<uint16_t>(rep_a + 1U);
        } else {
          rep_b = static_cast<uint16_t>(rep_b + 1U);
        }
      } else {
        rep_a = 0U;
        rep_b = 0U;
      }
      if (rep_a == 1U || rep_b > 4U) {
        CL_GLOBAL_PTR(uint32_t, g_PadBtnRepeatArr, 0x00ad9cf0)[port] = cur_btn;
        rep_b = 0U;
      } else {
        CL_GLOBAL_PTR(uint32_t, g_PadBtnRepeatArr, 0x00ad9cf0)[port] = 0U;
      }

      const uint16_t dev_type = static_cast<uint16_t>(p[0x801] >> 4);
      if (*reinterpret_cast<uint16_t*>(p + 0x84c) != dev_type) {
        *reinterpret_cast<uint16_t*>(p + 0x84c) = dev_type;
        CL_Pad_SetSubState(p, dev_type == 7U ? 1 : 0);
      }
      if (*reinterpret_cast<int16_t*>(p + 0x84c) == 7) {
        for (int32_t a = 0; a < 4; ++a) {
          axis_raw[port * 4 + a] = p[0x804 + a];
        }
      } else {
        for (int32_t a = 0; a < 4; ++a) {
          axis_raw[port * 4 + a] = 0x80U;
        }
        CL_GLOBAL_PTR(int16_t, g_PadStickAngle, 0x00ad99f8)[port * 2 + 0] = -1;
        CL_GLOBAL_PTR(int16_t, g_PadStickAngle, 0x00ad99f8)[port * 2 + 1] = -1;
      }
    } else {
      uint32_t& latch = CL_GLOBAL_PTR(uint32_t, g_PadLatchMask, 0x005bc26c)[port];
      if (flag_a == 1U) {
        latch = 0U;
      }
      latch |= btn;
    }
  }

  extern void CL_CDECL CL_Fade_VblankStep(void);
  extern void CL_CDECL CL_NoOpLog(void);
  CL_Fade_VblankStep();
  uint32_t& trans = CL_GLOBAL_VAR(uint32_t, g_SceneTransitionFlag, 0x00af5f1c);
  trans += 1U;
  if (trans == 1U) {
    CL_TaskSys_TickTimers();
  }
  CL_GLOBAL_VAR(uint32_t, g_PadInputFlagA, 0x00ad998c) = flag_a + 1U;
  CL_GLOBAL_VAR(uint32_t, g_PadHoldTickCnt, 0x00675574) = hold_cnt + 1U;
  CL_NoOpLog();
  CL_NoOpLog();
  busy = 0U;
  return 0U;
}

// 0x00432d50 FUN_00432d50 (CL_Input_Noop)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Input_Noop(void) {
}

} // namespace cl_decomp
