#include "cl_types.h"
#include "cl_globals.h"
#include "cl_platform.h"

namespace cl_decomp {

// 0x00401000 FUN_00401000
// @verified: emu_ab, wine_ab, host_test
// @vita: yes
// Returns bit depth (32 or 16, or -1 if unknown) for a D3DFORMAT enum value.
extern "C" int32_t CL_CDECL CL_GetD3DFormatBitDepth(int32_t d3d_format) {
  static const int32_t kFormats32[] = { 0x15, 0x16, 0x14, 0 }; // A8R8G8B8, X8R8G8B8, R8G8B8
  static const int32_t kFormats16[] = { 0x1a, 0x17, 0x18, 0x19, 0x1e, 0 }; // A4R4G4B4, R5G6B5, X1R5G5B5, A1R5G5B5, A8R3G3B2

  for (int i = 0; kFormats32[i] != 0; ++i) {
    if (kFormats32[i] == d3d_format) {
      return 0x20;
    }
  }
  for (int i = 0; kFormats16[i] != 0; ++i) {
    if (kFormats16[i] == d3d_format) {
      return 0x10;
    }
  }
  return -1;
}

// 0x004026a0 FUN_004026a0
// @verified: emu_ab, wine_hook, host_test
// @vita: yes
// Clears deferred startup error state and stores the main window handle.
extern "C" void CL_CDECL CL_ResetStartupError(uintptr_t hwnd) {
  CL_GLOBAL_VAR(uint8_t, g_HasStartupError, 0x00630de8) = 0;
  CL_GLOBAL_VAR(uintptr_t, g_StartupErrorHwnd, 0x00630de4) = hwnd;
  CL_GLOBAL_PTR(char, g_StartupErrorTitle, 0x00630be4)[0] = '\0';
  CL_GLOBAL_PTR(char, g_StartupErrorMessage, 0x00630ce4)[0] = '\0';
}

// 0x004026c0 FUN_004026c0
// @verified: emu_ab, wine_hook
// @vita: yes
// Shows deferred error MessageBox if g_HasStartupError == 1.
extern "C" void CL_CDECL CL_ShowStartupError(void) {
  if (CL_GLOBAL_VAR(uint8_t, g_HasStartupError, 0x00630de8) == 1) {
    cl_plat_message_box(
        nullptr,
        CL_GLOBAL_PTR(char, g_StartupErrorMessage, 0x00630ce4),
        CL_GLOBAL_PTR(char, g_StartupErrorTitle, 0x00630be4),
        0x30);
  }
}

// 0x0050b260 FUN_0050b260
// @verified: emu_ab, wine_hook, host_test
// @vita: yes
// Acquires single-instance mutex; returns true if no previous instance exists.
extern "C" uint8_t CL_CDECL CL_AcquireSingleInstanceMutex(const char* name) {
  bool already_exists = false;
  void* h = cl_plat_create_mutex(name, &already_exists);
  CL_GLOBAL_VAR(void*, g_SingleInstanceMutex, 0x00b4ceec) = h;
  return already_exists ? 0 : 1;
}

// 0x0050b290 FUN_0050b290
// @verified: emu_ab, wine_hook, host_test
// @vita: yes
// Releases the single-instance mutex created in WinMain.
extern "C" void CL_CDECL CL_ReleaseSingleInstanceMutex(void) {
  void* h = CL_GLOBAL_VAR(void*, g_SingleInstanceMutex, 0x00b4ceec);
  if (h != nullptr) { /* 0x50b295: test %eax,%eax; je 0x50b2a0 */
    cl_plat_close_handle(h);
  }
}

// 0x00578c50 FUN_00578c50
// @verified: emu_ab, wine_ab, host_test
// @vita: yes
extern "C" uint32_t CL_CDECL CL_TimerStub(void) {
  return 1;
}

// 0x00576c90 FUN_00576c90
// @verified: emu_ab, wine_ab, host_test
// @vita: yes
extern "C" uint32_t CL_CDECL CL_SaveCheckStub(void) {
  return 0;
}

} // namespace cl_decomp
