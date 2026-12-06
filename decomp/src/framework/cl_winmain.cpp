#include "cl_types.h"
#include "cl_globals.h"
#include "cl_platform.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

namespace cl_decomp {

extern "C" int32_t  CL_CDECL CL_GetD3DFormatBitDepth(int32_t d3d_format);
extern "C" void     CL_CDECL CL_ShowStartupError(void);
extern "C" uint8_t  CL_CDECL CL_AcquireSingleInstanceMutex(const char* name);
extern "C" void     CL_CDECL CL_ReleaseSingleInstanceMutex(void);
extern "C" uint32_t CL_CDECL CL_TimerStub(void);
extern "C" void*    CL_CDECL CL_CreateWriteFile(const char* path);
extern "C" uint8_t  CL_CDECL CL_WriteFileExact(void* handle, const void* buf, uint32_t bytes);
extern "C" void     CL_CDECL CL_CloseFileHandle(void* handle);
extern "C" uint8_t  CL_CDECL CL_HasPrologueMovie(void);
extern "C" int32_t  CL_THISCALL CD3DApplication_Create(void* self, void* hInstance);
extern "C" int32_t  CL_THISCALL MT_MAIN_FRAMEWORK_PostDeviceFrameworkInit(void* self, void* hInstance);
extern "C" void     CL_THISCALL MT_MAIN_FRAMEWORK_FinalCleanup(void* self);
extern "C" uint32_t CL_THISCALL CD3DApplication_Run(void* self);
extern "C" uint32_t CL_CDECL CL_MainGameInit(void);
extern "C" void     CL_CDECL CL_MainGameShutdown(void);

// 0x00402580 FUN_00402580
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_PostQuitIfNoError(void) {
  if (CL_GLOBAL_VAR(uint8_t, g_HasStartupError, 0x00630de8) == 0) {
    void* hwnd = reinterpret_cast<void*>(
        CL_GLOBAL_VAR(uintptr_t, g_StartupErrorHwnd, 0x00630de4));
    cl_plat_post_quit_message(hwnd, 0);
  }
}

// 0x004025a0 FUN_004025a0
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_RecordStartupError(const char* title, const char* msg) {
  char* dst_title = CL_GLOBAL_PTR(char, g_StartupErrorTitle, 0x00630be4);
  char* dst_msg = CL_GLOBAL_PTR(char, g_StartupErrorMessage, 0x00630ce4);

  size_t tlen = title ? strlen(title) : 0;
  if (tlen > 0xff) tlen = 0xff;
  if (tlen > 0) memcpy(dst_title, title, tlen);
  dst_title[tlen] = '\0';

  size_t mlen = msg ? strlen(msg) : 0;
  if (mlen > 0xff) mlen = 0xff;
  if (mlen > 0) memcpy(dst_msg, msg, mlen);
  dst_msg[mlen] = '\0';

  char buf[1024]{};
  snprintf(buf, sizeof(buf), "%s%s", dst_title, dst_msg);
  void* f = CL_CreateWriteFile(".\\debug_error.txt");
  CL_WriteFileExact(f, buf, static_cast<uint32_t>(strlen(buf) + 1));
  CL_CloseFileHandle(f);
}

// 0x004026e0 FUN_004026e0
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_SetStartupError(const char* title, const char* msg) {
  CL_RecordStartupError(title, msg);
  CL_PostQuitIfNoError();
  CL_GLOBAL_VAR(uint8_t, g_HasStartupError, 0x00630de8) = 1;
}

// 0x00402760 FUN_00402760
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_ReportFileError(const char* title, const char* path) {
  char title_buf[256]{};
  char msg_buf[256]{};
  if (title == nullptr) { /* 0x40276e: test %edi,%edi; je 0x402797 */
    snprintf(title_buf, sizeof(title_buf), "File Error");
  } else {
    snprintf(title_buf, sizeof(title_buf), "%s", title);
  }
  snprintf(msg_buf, sizeof(msg_buf), "Cannot access file [%s].", path ? path : "(null)");
  CL_SetStartupError(title_buf, msg_buf);
}

// 0x004012a0 FUN_004012a0
// @verified: emu_ab, wine_ab, host_test
// @vita: yes
extern "C" int32_t CL_CDECL CL_QueryCleanBoot(void) {
  return cl_plat_get_system_metrics(0x33); // SM_CLEANBOOT
}

// 0x00401390 FUN_00401390
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_ShowCursorOnce(void) {
  if (CL_GLOBAL_VAR(int32_t, g_CursorShownFlag, 0x005a52d0) == 0) {
    cl_plat_show_cursor(true);
    CL_GLOBAL_VAR(int32_t, g_CursorShownFlag, 0x005a52d0) = 1;
  }
}

// 0x00402440 FUN_00402440 (CL_MainFw_MemberGetWindowed)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_THISCALL CL_MainFw_MemberGetWindowed(void* self) {
  return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(self) + 0x2a384);
}

// 0x00402450 FUN_00402450 (CL_MainFw_MemberGetActiveFlag)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t CL_THISCALL CL_MainFw_MemberGetActiveFlag(void* self) {
  return *(reinterpret_cast<const uint8_t*>(self) + 0x2a5b9);
}

// 0x00402460 FUN_00402460 (CL_MainFw_MemberGetWidth)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_THISCALL CL_MainFw_MemberGetWidth(void* self) {
  return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(self) + 0x2a398);
}

// 0x00402470 FUN_00402470 (CL_MainFw_MemberGetHeight)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_THISCALL CL_MainFw_MemberGetHeight(void* self) {
  return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(self) + 0x2a39c);
}

// 0x00402480 FUN_00402480 (CL_MainFw_MemberGetAdapterInfo)
// @verified: emu_ab
// @vita: yes
extern "C" uintptr_t CL_THISCALL CL_MainFw_MemberGetAdapterInfo(void* self) {
  const uint32_t adapter = *reinterpret_cast<const uint32_t*>(
      reinterpret_cast<const uint8_t*>(self) + 0x2a380);
  return reinterpret_cast<uintptr_t>(self) + 4 + adapter * 0x438c;
}

// 0x004012b0 FUN_004012b0
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_MainFw_GetWindowed(void) {
  void* fw = reinterpret_cast<void*>(
      CL_GLOBAL_VAR(uintptr_t, g_SubFrameworkMgr, 0x00630bd0));
  if (!fw) return 0; // 0x4012b6: test %ecx,%ecx; je 0x4012bf
  return CL_MainFw_MemberGetWindowed(fw);
}

// 0x004012d0 FUN_004012d0
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t CL_CDECL CL_MainFw_GetActiveFlag(void) {
  void* fw = reinterpret_cast<void*>(
      CL_GLOBAL_VAR(uintptr_t, g_SubFrameworkMgr, 0x00630bd0));
  if (!fw) return 0; // 0x4012d6: test %ecx,%ecx; je 0x4012df
  return CL_MainFw_MemberGetActiveFlag(fw);
}

// 0x004012f0 FUN_004012f0
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_MainFw_GetWidth(void) {
  void* fw = reinterpret_cast<void*>(
      CL_GLOBAL_VAR(uintptr_t, g_SubFrameworkMgr, 0x00630bd0));
  if (!fw) return 0; // 0x4012f6: test %ecx,%ecx; je 0x4012ff
  return CL_MainFw_MemberGetWidth(fw);
}

// 0x00401310 FUN_00401310
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_MainFw_GetHeight(void) {
  void* fw = reinterpret_cast<void*>(
      CL_GLOBAL_VAR(uintptr_t, g_SubFrameworkMgr, 0x00630bd0));
  if (!fw) return 0; // 0x401316: test %ecx,%ecx; je 0x40131f
  return CL_MainFw_MemberGetHeight(fw);
}

// 0x00401330 FUN_00401330
// @verified: emu_ab
// @vita: yes
extern "C" uintptr_t CL_CDECL CL_MainFw_GetAdapterInfo(void) {
  void* fw = reinterpret_cast<void*>(
      CL_GLOBAL_VAR(uintptr_t, g_SubFrameworkMgr, 0x00630bd0));
  if (!fw) return 0; // 0x401336: test %ecx,%ecx; je 0x40133f
  return CL_MainFw_MemberGetAdapterInfo(fw);
}

// 0x00401350 FUN_00401350
// @verified: emu_ab, wine_ab, host_test
// @vita: yes
extern "C" int32_t CL_CDECL CL_MainFw_GetBackBufferBitDepth(void) {
  const uintptr_t adapter = CL_MainFw_GetAdapterInfo();
  if (adapter == 0) return -1;
  const int32_t fmt = *reinterpret_cast<const int32_t*>(adapter + 0x438);
  return CL_GetD3DFormatBitDepth(fmt);
}

#if !defined(CL_WIN32_HOOK)
extern "C" void CL_CDECL CL_App_ShutdownIfActive00402c30(void* app);
extern "C" uint32_t CL_CDECL CL_SubFramework0_Tick(void);

// 0x00402c00 CL_SubFramework0::Init (portable vtable adapter)
static int32_t CL_THISCALL subfw0_vt_init(void* self, uint32_t) {
  uint8_t* p = static_cast<uint8_t*>(self);
  uint32_t vt_h = 0U;
  memcpy(&vt_h, p, 4U);
  void** vt = cl_ptr32_decode<void*>(vt_h);
  typedef void (CL_THISCALL *PFN_V1)(void*);
  reinterpret_cast<PFN_V1>(vt[1])(self);
  p[4] = 1U;
  return (static_cast<uint8_t>(CL_MainGameInit()) != 0U) ? 0 : static_cast<int32_t>(0x80004005U);
}
// 0x00402c30 CL_SubFramework0::Shutdown ABI adapter; body in gameplay_w2.
static void CL_THISCALL subfw0_vt_shutdown(void* self) {
  CL_App_ShutdownIfActive00402c30(self);
}
// helper: portable CL_SubFramework0::Tick vtable adapter
static uint32_t CL_THISCALL subfw0_vt_tick(void*) {
  return CL_SubFramework0_Tick();
}
// helper: portable CL_SubFramework0 default vtable slot returning 0
static uint32_t CL_THISCALL subfw0_vt_def0(void*) { return 0U; }
// helper: portable CL_SubFramework0 scalar deleting destructor adapter
static void* CL_THISCALL subfw0_vt_del(void* self, uint32_t flags) {
  CL_App_ShutdownIfActive00402c30(self);
  if ((flags & 1U) != 0U) free(self);
  return self;
}
// helper: portable CL_SubFramework0 1-arg default vtable slot returning 0
static uint32_t CL_THISCALL subfw0_vt_def1(void*, uint32_t) { return 0U; }

static void* g_subfw0_portable_vtbl[10] = {
  reinterpret_cast<void*>(&subfw0_vt_init),
  reinterpret_cast<void*>(&subfw0_vt_shutdown),
  reinterpret_cast<void*>(&subfw0_vt_tick),
  reinterpret_cast<void*>(&subfw0_vt_def0),
  reinterpret_cast<void*>(&subfw0_vt_def0),
  reinterpret_cast<void*>(&subfw0_vt_def0),
  reinterpret_cast<void*>(&subfw0_vt_def0),
  reinterpret_cast<void*>(&subfw0_vt_def0),
  reinterpret_cast<void*>(&subfw0_vt_del),
  reinterpret_cast<void*>(&subfw0_vt_def1),
};
#endif

// 0x00401d80 FUN_00401d80 (CL_SubFw_DestroySlot)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_THISCALL CL_SubFw_DestroySlot(void* fw, int32_t slot) {
  if (slot < 0 || slot >= 2) {
    return;
  }
  uint8_t* p = reinterpret_cast<uint8_t*>(fw);
  uint32_t obj_h = 0U;
  memcpy(&obj_h, p + 0x2a5b0U + static_cast<size_t>(slot) * 4U, 4U);
  if (obj_h != 0U) {
    void* obj = cl_ptr32_decode<void>(obj_h);
    uint32_t vt_h = 0U;
    memcpy(&vt_h, obj, 4U);
    void** vt = ((vt_h & 0x80000000U) != 0U)
        ? cl_ptr32_decode<void*>(vt_h)
        : *reinterpret_cast<void***>(obj);
    typedef void (CL_THISCALL *PFN_V1)(void*);
    reinterpret_cast<PFN_V1>(vt[1])(obj);
    memcpy(&obj_h, p + 0x2a5b0U + static_cast<size_t>(slot) * 4U, 4U);
    if (obj_h != 0U) {
      obj = cl_ptr32_decode<void>(obj_h);
      memcpy(&vt_h, obj, 4U);
      vt = ((vt_h & 0x80000000U) != 0U)
          ? cl_ptr32_decode<void*>(vt_h)
          : *reinterpret_cast<void***>(obj);
      typedef void* (CL_THISCALL *PFN_Del)(void*, uint32_t);
      reinterpret_cast<PFN_Del>(vt[8])(obj, 1U);
    }
    const uint32_t zero = 0U;
    memcpy(p + 0x2a5b0U + static_cast<size_t>(slot) * 4U, &zero, 4U);
  }
#if defined(CL_WIN32_HOOK)
#else
  if (slot == 1 && cl_globals::g_SubSlot1Active != 0) {
    cl_globals::g_SubSlot1Active = 0;
  }
#endif
}

// 0x00402af0 FUN_00402af0 (CL_SubFw0_Ctor)
// @verified: emu_ab
// @vita: yes
extern "C" void* CL_THISCALL CL_SubFw0_Ctor(void* self) {
  extern void CL_CDECL CL_NoOpLog(void);
  uint32_t* p = reinterpret_cast<uint32_t*>(self);
  reinterpret_cast<uint8_t*>(p + 1)[0] = 0U;
#if defined(CL_WIN32_HOOK)
  p[0] = 0x005913b8U;
#else
  p[0] = cl_ptr32_encode(g_subfw0_portable_vtbl);
#endif
  CL_NoOpLog();
  return self;
}

// 0x004010a0 FUN_004010a0 (CL_SubFw_AllocBySlot)
// @verified: emu_ab
// @vita: yes
extern "C" void* CL_CDECL CL_SubFw_AllocBySlot(int32_t slot) {
  if (slot == 1) {
#if defined(CL_WIN32_HOOK)
    void* mem = CL_ORIG_CALL(void*, CL_CDECL, op_new, 0x0057c865, uint32_t)(8U);
#else
    void* mem = calloc(1U, 8U);
#endif
    if (mem) {
      return CL_SubFw0_Ctor(mem);
    }
  }
  return nullptr;
}

// 0x00402700 FUN_00402700 (CL_SetStartupErrorFmt)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_SetStartupErrorFmt(const char* detail) {
  extern void CL_CDECL CL_SetStartupError(const char* title, const char* msg);
  char title_buf[256]{};
  char msg_buf[256]{};
  if (detail == nullptr) { /* 0x40270a: test %eax,%eax; je 0x402723 */
    snprintf(title_buf, sizeof(title_buf), "\x83\x81\x83\x82\x83\x8a\x95\x73\x91\xab");
  } else {
    snprintf(title_buf, sizeof(title_buf), "%s\x82\xcc\x83\x81\x83\x82\x83\x8a\x8a\x6d\x95\xdb", detail);
  }
  snprintf(msg_buf, sizeof(msg_buf),
           "\x83\x81\x83\x82\x83\x8a\x82\xdc\x82\xbd\x82\xcd\x83\x6e\x81\x5b\x83\x68\x83\x66\x83\x42\x83\x58\x83\x4e"
           "\x82\xcc\x8b\xf3\x82\xab\x97\x65\x97\xca\x82\xaa\x95\x73\x91\xab\x82\xb5\x82\xc4\x82\xa2"
           "\x82\xdc\x82\xb7\x81\x42");
  CL_SetStartupError(title_buf, msg_buf);
}

// 0x00401d10 FUN_00401d10 (CL_SubFw_CreateSlot)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t CL_THISCALL CL_SubFw_CreateSlot(void* fw, int32_t slot) {
  if (slot < 0 || slot >= 2) {
    return 0U;
  }
  CL_SubFw_DestroySlot(fw, slot);
  void* obj = CL_SubFw_AllocBySlot(slot);
  uint8_t* p = reinterpret_cast<uint8_t*>(fw);
  const uint32_t obj_h = cl_ptr32_encode(obj);
  memcpy(p + 0x2a5b0U + static_cast<size_t>(slot) * 4U, &obj_h, 4U);
  if (obj != nullptr) { /* 0x401d2f: test %eax,%eax; jne 0x401d4e */
    uint32_t vt_h = 0U;
    memcpy(&vt_h, obj, 4U);
    void** vt = ((vt_h & 0x80000000U) != 0U)
        ? cl_ptr32_decode<void*>(vt_h)
        : *reinterpret_cast<void***>(obj);
    typedef int32_t (CL_THISCALL *PFN_Init)(void*, uint32_t);
    const uint32_t hwnd = *reinterpret_cast<const uint32_t*>(p + 0x2a3cc);
    if (reinterpret_cast<PFN_Init>(vt[0])(obj, hwnd) < 0) {
      CL_SubFw_DestroySlot(fw, slot);
      return 0U;
    }
#if defined(CL_WIN32_HOOK)
#else
    if (slot == 1) {
      cl_globals::g_SubSlot1Active = 1;
    }
#endif
    return 1U;
  }
  CL_SetStartupErrorFmt("CreateFrameWork");
  return 0U;
}

// 0x00401210 FUN_00401210
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_DestroySubFrameworkSlot(int32_t slot) {
  void* fw = reinterpret_cast<void*>(
      CL_GLOBAL_VAR(uintptr_t, g_SubFrameworkMgr, 0x00630bd0));
  if (fw != nullptr) { /* 0x401216: test %ecx,%ecx; je 0x401224 */
    CL_SubFw_DestroySlot(fw, slot);
  }
}

// 0x00402ae0 FUN_00402ae0
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_DestroySubFrameworkSlot1(void) {
  CL_DestroySubFrameworkSlot(1);
}

// 0x004011f0 FUN_004011f0
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t CL_CDECL CL_CreateSubFrameworkSlot(int32_t slot) {
  void* fw = reinterpret_cast<void*>(
      CL_GLOBAL_VAR(uintptr_t, g_SubFrameworkMgr, 0x00630bd0));
  if (fw == nullptr) { /* 0x4011f6: test %ecx,%ecx; je 0x401205 */
    return 0;
  }
  return CL_SubFw_CreateSlot(fw, slot);
}

// 0x00402ab0 FUN_00402ab0
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t CL_CDECL Init_CL_MainFrameWork(void) {
  CL_DestroySubFrameworkSlot1();
  if (CL_CreateSubFrameworkSlot(1) == 0) {
    CL_DestroySubFrameworkSlot1();
    CL_SetStartupError("Init_CL_MainFrameWork()",
                       "\x83\x81\x83\x43\x83\x93\x83\x74\x83\x8c\x81\x5b\x83\x80\x83\x8f\x81\x5b\x83\x4e\x8f\x89\x8a\xfa\x89\xbb\x8e\xb8\x94\x73");
    return 0;
  }
  return 1;
}

// 0x00402960 FUN_00402960 (CL_MediaCheck_Inner)
// Note: 0x00402960 in PC release is a 1-byte `ret` that preserves EAX=1.
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t CL_CDECL CL_MediaCheck_Inner(void) {
  return 1;
}

// 0x00402c60 FUN_00402c60
// @verified: emu_ab
// @vita: yes
// Checks installation media (or bypasses if cab check returns non-zero).
extern "C" uint8_t CL_CDECL CL_MediaCheck(void) {
  uint8_t ok = CL_MediaCheck_Inner();
  if (ok == 0) {
    ok = CL_HasPrologueMovie();
  }
  CL_GLOBAL_VAR(uint32_t, g_MediaCheckOk, 0x00630ef0) = ok;
  return ok;
}

// helper: host/Vita teardown after CD3DApplication_Run exits (non-Win32 fallback loop only)
static void host_final_cleanup(void* fw) {
#if defined(CL_VITA)
  MT_MAIN_FRAMEWORK_FinalCleanup(fw);
#elif !defined(CL_WIN32_HOOK)
  uint32_t dummy[7] = {};
  if (cl_plat_peek_msg(0, dummy) < 0) {
    MT_MAIN_FRAMEWORK_FinalCleanup(fw);
  }
#else
  (void)fw;
#endif
}

// 0x0050b2b0 FUN_0050b2b0
// @verified: emu_ab, wine_hook
// @vita: yes
// Original WinMain entry point of ChaosLegion.exe.
extern "C" int32_t CL_STDCALL CL_WinMain(void* hInstance, void* hPrevInstance, char* lpCmdLine, int32_t nCmdShow) {
  (void)hPrevInstance;
  (void)lpCmdLine;
  (void)nCmdShow;

  if (CL_AcquireSingleInstanceMutex("Chaos Legion") == 0) {
    return 0;
  }
  if (CL_MediaCheck() == 0) {
    return 0;
  }
  CL_TimerStub();

#if defined(CL_WIN32_HOOK)
  void* fw = reinterpret_cast<void*>(static_cast<uintptr_t>(0x00b22930));
#else
  void* fw = CL_GLOBAL_PTR(uint8_t, g_MainFrameworkBuf, 0x00b22930);
#endif
  const int32_t created = CD3DApplication_Create(fw, hInstance);
  if (created < 0) {
    return 0;
  }
  int32_t res = static_cast<int32_t>(reinterpret_cast<uintptr_t>(hInstance));
  if (MT_MAIN_FRAMEWORK_PostDeviceFrameworkInit(fw, hInstance) == 0) {
    res = static_cast<int32_t>(CD3DApplication_Run(fw));
  }
  host_final_cleanup(fw);

  CL_TimerStub();
  CL_ShowStartupError();
  CL_ReleaseSingleInstanceMutex();
  return res;
}

} // namespace cl_decomp
