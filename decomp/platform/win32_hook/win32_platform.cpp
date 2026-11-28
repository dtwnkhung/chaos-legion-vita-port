#include "cl_platform.h"
#include "hook_engine.h"
#include <stdarg.h>
#include <stdio.h>
#include <windows.h>

namespace cl_decomp {

void* cl_plat_create_mutex(const char* name, bool* out_already_exists) {
  HANDLE h = CreateMutexA(nullptr, FALSE, name);
  if (out_already_exists) {
    *out_already_exists = (GetLastError() == ERROR_ALREADY_EXISTS);
  }
  return reinterpret_cast<void*>(h);
}

void cl_plat_close_handle(void* handle) {
  if (handle) {
    CloseHandle(reinterpret_cast<HANDLE>(handle));
  }
}

int cl_plat_message_box(void* hwnd, const char* text, const char* caption, uint32_t type) {
  return MessageBoxA(reinterpret_cast<HWND>(hwnd), text, caption, type);
}

uint32_t cl_plat_get_ticks_ms(void) {
  return GetTickCount();
}

void cl_plat_log(const char* fmt, ...) {
  char buf[1024]{};
  va_list ap;
  va_start(ap, fmt);
  vsnprintf(buf, sizeof(buf), fmt, ap);
  va_end(ap);
  cl_hook::hook_log("%s", buf);
}

void cl_plat_crt_srand(uint32_t seed) { srand(seed); }
int32_t cl_plat_crt_rand(void) { return rand(); }

bool cl_plat_query_perf_freq(int64_t* out_freq) {
  LARGE_INTEGER li{};
  BOOL ok = QueryPerformanceFrequency(&li);
  if (out_freq) *out_freq = li.QuadPart;
  return ok != FALSE;
}

bool cl_plat_query_perf_counter(int64_t* out_count) {
  LARGE_INTEGER li{};
  BOOL ok = QueryPerformanceCounter(&li);
  if (out_count) *out_count = li.QuadPart;
  return ok != FALSE;
}

void* cl_plat_file_open_read(const char* path) {
  HANDLE h = CreateFileA(path, GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
  return (h == INVALID_HANDLE_VALUE) ? nullptr : reinterpret_cast<void*>(h);
}

void* cl_plat_file_open_write(const char* path) {
  HANDLE h = CreateFileA(path, GENERIC_WRITE, FILE_SHARE_WRITE, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
  return (h == INVALID_HANDLE_VALUE) ? nullptr : reinterpret_cast<void*>(h);
}

void* cl_plat_file_open_mode(const char* path, uint32_t access, uint32_t creation) {
  HANDLE h = CreateFileA(path, access, 0, nullptr, creation, FILE_ATTRIBUTE_NORMAL, nullptr);
  return (h == INVALID_HANDLE_VALUE) ? reinterpret_cast<void*>(static_cast<uintptr_t>(0xFFFFFFFFU))
                                     : reinterpret_cast<void*>(h);
}

uint32_t cl_plat_file_size(void* handle) {
  if (!handle) return 0xFFFFFFFFU;
  return GetFileSize(reinterpret_cast<HANDLE>(handle), nullptr);
}

bool cl_plat_file_read(void* handle, void* dst, uint32_t bytes, uint32_t* out_read) {
  DWORD rd = 0;
  BOOL ok = ReadFile(reinterpret_cast<HANDLE>(handle), dst, bytes, &rd, nullptr);
  if (out_read) *out_read = rd;
  return ok != FALSE;
}

bool cl_plat_file_write(void* handle, const void* src, uint32_t bytes, uint32_t* out_written) {
  DWORD wr = 0;
  BOOL ok = WriteFile(reinterpret_cast<HANDLE>(handle), src, bytes, &wr, nullptr);
  if (out_written) *out_written = wr;
  return ok != FALSE;
}

bool cl_plat_file_close(void* handle) {
  if (!handle) return false;
  return CloseHandle(reinterpret_cast<HANDLE>(handle)) != FALSE;
}

int32_t cl_plat_show_cursor(bool show) {
  return ShowCursor(show ? TRUE : FALSE);
}

int32_t cl_plat_get_system_metrics(int32_t index) {
  return GetSystemMetrics(index);
}

void cl_plat_post_quit_message(void* hwnd, int32_t exit_code) {
  (void)exit_code;
  PostMessageA(reinterpret_cast<HWND>(hwnd), WM_CLOSE, 0, 0);
}

void cl_plat_pad_poll(int32_t port, int32_t slot, uint8_t* out_pkt32) {
  (void)port;
  (void)slot;
  (void)out_pkt32;
}

int32_t cl_plat_d3d_create(void* fw_self, void* hInstance) {
  (void)fw_self;
  (void)hInstance;
  return 0;
}
void cl_plat_d3d_set_default_states(void* d3d_dev) { (void)d3d_dev; }
void cl_plat_d3d_begin_frame_clear(void* d3d_dev) { (void)d3d_dev; }
void cl_plat_d3d_begin_scene(void* d3d_dev) { (void)d3d_dev; }
void cl_plat_d3d_end_scene(void* d3d_dev) { (void)d3d_dev; }
void cl_plat_d3d_present(void* d3d_dev) { (void)d3d_dev; }
bool cl_plat_poll_events(void) { return false; }
void cl_plat_wait_vblank(void) {}
int32_t cl_plat_d3d_create_texture_from_file(const char* path, void** out_d3d_tex) {
  (void)path;
  if (out_d3d_tex) *out_d3d_tex = nullptr;
  return -1;
}

int32_t cl_plat_d3d_create_texture_from_memory(const void* data, uint32_t size, void** out_d3d_tex) {
  (void)data;
  (void)size;
  if (out_d3d_tex) *out_d3d_tex = nullptr;
  return -1;
}

int32_t cl_plat_d3d_assemble_shader(void* d3d_dev, const char* src_or_file, int32_t is_file,
                                    int32_t shader_type, const uint32_t* decl,
                                    uint32_t usage, uint32_t* out_handle) {
  if (!d3d_dev || !src_or_file || !out_handle || src_or_file[0] == '\0') return -1;
  void* compiled = nullptr;
  int32_t hr = -1;
  if (is_file) {
    typedef int32_t (CL_STDCALL *PFN_AsmFile)(const char*, uint32_t, void*, void**, void**);
    hr = reinterpret_cast<PFN_AsmFile>(0x0050c6a8)(src_or_file, 0U, nullptr, &compiled, nullptr);
  } else {
    typedef int32_t (CL_STDCALL *PFN_AsmMem)(const void*, uint32_t, uint32_t, void*, void**, void**);
    uint32_t len = 0U;
    while (src_or_file[len] != '\0') ++len;
    hr = reinterpret_cast<PFN_AsmMem>(0x0050c734)(src_or_file, len, 0U, nullptr, &compiled, nullptr);
  }
  if (hr < 0 || !compiled) return hr;

  void** cvt = *reinterpret_cast<void***>(compiled);
  typedef void* (CL_STDCALL *PFN_GetPtr)(void*);
  typedef uint32_t (CL_STDCALL *PFN_Rel)(void*);
  void* buf_ptr = reinterpret_cast<PFN_GetPtr>(cvt[3])(compiled);

  void** dvt = *reinterpret_cast<void***>(d3d_dev);
  if (shader_type == 0) {
    typedef int32_t (CL_STDCALL *PFN_CreateVS)(void*, const uint32_t*, const void*, uint32_t*, uint32_t);
    hr = reinterpret_cast<PFN_CreateVS>(dvt[75])(d3d_dev, decl, buf_ptr, out_handle, usage);
  } else {
    typedef int32_t (CL_STDCALL *PFN_CreatePS)(void*, const void*, uint32_t*);
    hr = reinterpret_cast<PFN_CreatePS>(dvt[87])(d3d_dev, buf_ptr, out_handle);
  }
  reinterpret_cast<PFN_Rel>(cvt[2])(compiled);
  return hr;
}

int32_t cl_plat_dsound_create8(void** out_ds8) {
  typedef int32_t (WINAPI *PFN_DSCreate8)(const void*, void**, void*);
  return reinterpret_cast<PFN_DSCreate8>(0x00555e00)(nullptr, out_ds8, nullptr);
}
uint32_t cl_plat_create_semaphore(int32_t initial_count, int32_t max_count) {
  return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(CreateSemaphoreA(nullptr, initial_count, max_count, nullptr)));
}
uint32_t cl_plat_wait_single(uint32_t handle, uint32_t timeout_ms) {
  return static_cast<uint32_t>(WaitForSingleObject(reinterpret_cast<HANDLE>(static_cast<uintptr_t>(handle)), timeout_ms));
}
int32_t cl_plat_release_semaphore(uint32_t handle, int32_t count) {
  return ReleaseSemaphore(reinterpret_cast<HANDLE>(static_cast<uintptr_t>(handle)), count, nullptr) ? 1 : 0;
}
uint32_t cl_plat_create_event(void) {
  return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(CreateEventA(nullptr, FALSE, FALSE, nullptr)));
}
int32_t cl_plat_reset_event(uint32_t handle) {
  return ResetEvent(reinterpret_cast<HANDLE>(static_cast<uintptr_t>(handle))) ? 1 : 0;
}
int32_t cl_plat_pulse_event(uint32_t handle) {
  return PulseEvent(reinterpret_cast<HANDLE>(static_cast<uintptr_t>(handle))) ? 1 : 0;
}
uint32_t cl_plat_wait_multiple(uint32_t count, const uint32_t* handles, int32_t wait_all, uint32_t timeout_ms) {
  HANDLE h = reinterpret_cast<HANDLE>(static_cast<uintptr_t>(handles ? handles[0] : 0U));
  return static_cast<uint32_t>(WaitForMultipleObjects(count, &h, wait_all ? TRUE : FALSE, timeout_ms));
}
void cl_plat_sleep_ms(uint32_t ms) { Sleep(ms); }
int32_t cl_plat_begin_thread(uint32_t entry_va) {
  typedef int32_t (__cdecl *PFN_BeginThread)(uint32_t, uint32_t, uint32_t);
  return reinterpret_cast<PFN_BeginThread>(0x0057f1cb)(entry_va, 0U, 0U);
}

int32_t cl_plat_get_cwd(char* buf, int32_t max_len) {
  if (!buf || max_len <= 0) return 0;
  DWORD n = GetCurrentDirectoryA(static_cast<DWORD>(max_len), buf);
  return (n > 0U && n < static_cast<DWORD>(max_len)) ? 1 : 0;
}
void cl_plat_delete_gdi_object(uint32_t hobj) {
  if (hobj) DeleteObject(reinterpret_cast<HGDIOBJ>(static_cast<uintptr_t>(hobj)));
}
void cl_plat_send_close(uint32_t hwnd) {
  SendMessageA(reinterpret_cast<HWND>(static_cast<uintptr_t>(hwnd)), WM_CLOSE, 0, 0);
}
void cl_plat_set_window_pos(uint32_t hwnd, int32_t after, int32_t x, int32_t y,
                            int32_t cx, int32_t cy, uint32_t flags) {
  SetWindowPos(reinterpret_cast<HWND>(static_cast<uintptr_t>(hwnd)),
               reinterpret_cast<HWND>(static_cast<intptr_t>(after)), x, y, cx, cy, flags);
}
uint32_t cl_plat_get_class_cursor(uint32_t hwnd) {
  return static_cast<uint32_t>(GetClassLongA(reinterpret_cast<HWND>(static_cast<uintptr_t>(hwnd)), -12));
}
void cl_plat_get_window_rect(uint32_t hwnd, int32_t rc[4]) {
  RECT r{};
  GetWindowRect(reinterpret_cast<HWND>(static_cast<uintptr_t>(hwnd)), &r);
  if (rc) { rc[0] = r.left; rc[1] = r.top; rc[2] = r.right; rc[3] = r.bottom; }
}
void cl_plat_get_client_rect(uint32_t hwnd, int32_t rc[4]) {
  RECT r{};
  GetClientRect(reinterpret_cast<HWND>(static_cast<uintptr_t>(hwnd)), &r);
  if (rc) { rc[0] = r.left; rc[1] = r.top; rc[2] = r.right; rc[3] = r.bottom; }
}
void cl_plat_adjust_window_rect(int32_t rc[4], uint32_t style, int32_t has_menu) {
  if (!rc) return;
  RECT r{ rc[0], rc[1], rc[2], rc[3] };
  AdjustWindowRect(&r, style, has_menu ? TRUE : FALSE);
  rc[0] = r.left; rc[1] = r.top; rc[2] = r.right; rc[3] = r.bottom;
}
void cl_plat_move_window(uint32_t hwnd, int32_t x, int32_t y, int32_t w, int32_t h, int32_t repaint) {
  MoveWindow(reinterpret_cast<HWND>(static_cast<uintptr_t>(hwnd)), x, y, w, h, repaint ? TRUE : FALSE);
}
int32_t cl_plat_select_device_dialog(void* self, uint32_t hwnd) {
  return static_cast<int32_t>(DialogBoxParamA(
      GetModuleHandleA(nullptr), MAKEINTRESOURCEA(0x90),
      reinterpret_cast<HWND>(static_cast<uintptr_t>(hwnd)),
      reinterpret_cast<DLGPROC>(0x0053f4a0), reinterpret_cast<LPARAM>(self)));
}
void cl_plat_destroy_window_and_quit(uint32_t hwnd) {
  HWND h = reinterpret_cast<HWND>(static_cast<uintptr_t>(hwnd));
  HMENU m = GetMenu(h);
  DestroyMenu(m);
  DestroyWindow(h);
  PostQuitMessage(0);
}
void cl_plat_set_cursor(uint32_t hcur) {
  SetCursor(reinterpret_cast<HCURSOR>(static_cast<uintptr_t>(hcur)));
}
void cl_plat_track_popup_menu(uint32_t hwnd, int32_t x, int32_t y) {
  HMENU m = LoadMenuA(nullptr, MAKEINTRESOURCEA(0x8e));
  HMENU sub = GetSubMenu(m, 0);
  TrackPopupMenuEx(sub, 0x40U, x, y, reinterpret_cast<HWND>(static_cast<uintptr_t>(hwnd)), nullptr);
}
void cl_plat_get_client_cursor_pos(uint32_t hwnd, int32_t pt[2]) {
  POINT p{};
  GetCursorPos(&p);
  ScreenToClient(reinterpret_cast<HWND>(static_cast<uintptr_t>(hwnd)), &p);
  if (pt) { pt[0] = p.x; pt[1] = p.y; }
}
intptr_t cl_plat_def_window_proc(uint32_t hwnd, uint32_t msg, uintptr_t wp, intptr_t lp) {
  return DefWindowProcA(reinterpret_cast<HWND>(static_cast<uintptr_t>(hwnd)), msg, wp, lp);
}
int32_t cl_plat_get_icon_info(uint32_t hcursor, uint32_t out_info5[5]) {
  ICONINFO ii{};
  if (!GetIconInfo(reinterpret_cast<HICON>(static_cast<uintptr_t>(hcursor)), &ii)) return 0;
  if (out_info5) {
    out_info5[0] = static_cast<uint32_t>(ii.fIcon);
    out_info5[1] = ii.xHotspot;
    out_info5[2] = ii.yHotspot;
    out_info5[3] = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(ii.hbmMask));
    out_info5[4] = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(ii.hbmColor));
  }
  return 1;
}
int32_t cl_plat_get_bitmap_dims(uint32_t hbm, int32_t* out_w, int32_t* out_h) {
  BITMAP bm{};
  if (!GetObjectA(reinterpret_cast<HGDIOBJ>(static_cast<uintptr_t>(hbm)), sizeof(bm), &bm)) return 0;
  if (out_w) *out_w = bm.bmWidth;
  if (out_h) *out_h = bm.bmHeight;
  return 1;
}
int32_t cl_plat_get_dibits32(uint32_t hbm, uint32_t w, uint32_t h, uint32_t* out_pixels) {
  HDC hdc_scr = GetDC(nullptr);
  HDC hdc = CreateCompatibleDC(hdc_scr);
  if (!hdc) {
    if (hdc_scr) ReleaseDC(nullptr, hdc_scr);
    return 0;
  }
  BITMAPINFO bmi{};
  bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
  bmi.bmiHeader.biWidth = static_cast<LONG>(w);
  bmi.bmiHeader.biHeight = static_cast<LONG>(h);
  bmi.bmiHeader.biPlanes = 1;
  bmi.bmiHeader.biBitCount = 32;
  bmi.bmiHeader.biCompression = BI_RGB;
  HGDIOBJ old = SelectObject(hdc, reinterpret_cast<HGDIOBJ>(static_cast<uintptr_t>(hbm)));
  GetDIBits(hdc, reinterpret_cast<HBITMAP>(static_cast<uintptr_t>(hbm)), 0U, h, out_pixels, &bmi, DIB_RGB_COLORS);
  SelectObject(hdc, old);
  DeleteDC(hdc);
  if (hdc_scr) ReleaseDC(nullptr, hdc_scr);
  return 1;
}
int32_t cl_plat_d3d_create8(uint32_t sdk_ver, void** out_d3d) {
  typedef void* (WINAPI *PFN_Direct3DCreate8)(uint32_t);
  void* d3d = reinterpret_cast<PFN_Direct3DCreate8>(0x0058e044)(sdk_ver);
  if (out_d3d) *out_d3d = d3d;
  return 1;
}
void cl_plat_create_d3d_window(void* self, void* hInstance) {
  uint8_t* p = reinterpret_cast<uint8_t*>(self);
  if (*reinterpret_cast<HWND*>(p + 0x2a3cc) == nullptr) {
    HINSTANCE hinst = reinterpret_cast<HINSTANCE>(hInstance);
    WNDCLASSA wc{};
    wc.style = 0;
    wc.lpfnWndProc = reinterpret_cast<WNDPROC>(0x0053daa0);
    wc.hInstance = hinst;
    wc.hIcon = LoadIconA(hinst, MAKEINTRESOURCEA(0x65));
    wc.hCursor = LoadCursorA(nullptr, IDC_ARROW);
    wc.hbrBackground = static_cast<HBRUSH>(GetStockObject(0));
    wc.lpszClassName = reinterpret_cast<const char*>(0x00607590);
    RegisterClassA(&wc);
    RECT rc{};
    const uint32_t style = 0x90ce0000U;
    *reinterpret_cast<uint32_t*>(p + 0x2a4d4) = style;
    SetRect(&rc, 0, 0, *reinterpret_cast<int32_t*>(p + 0x2a598), *reinterpret_cast<int32_t*>(p + 0x2a59c));
    AdjustWindowRect(&rc, style, TRUE);
    HWND hwnd = CreateWindowExA(
        0, reinterpret_cast<const char*>(0x00607590), *reinterpret_cast<const char**>(p + 0x2a588),
        style, static_cast<int>(0x80000000U), static_cast<int>(0x80000000U),
        rc.right - rc.left, rc.bottom - rc.top, nullptr, LoadMenuA(hinst, MAKEINTRESOURCEA(0x8d)),
        hinst, nullptr);
    *reinterpret_cast<HWND*>(p + 0x2a3cc) = hwnd;
  }
  if (*reinterpret_cast<HWND*>(p + 0x2a3d0) == nullptr) {
    *reinterpret_cast<HWND*>(p + 0x2a3d0) = *reinterpret_cast<HWND*>(p + 0x2a3cc);
  }
  HWND hwnd = *reinterpret_cast<HWND*>(p + 0x2a3cc);
  *reinterpret_cast<uint32_t*>(p + 0x2a4d4) = static_cast<uint32_t>(GetWindowLongA(hwnd, GWL_STYLE));
  GetWindowRect(hwnd, reinterpret_cast<LPRECT>(p + 0x2a4d8));
  GetClientRect(hwnd, reinterpret_cast<LPRECT>(p + 0x2a4e8));
}
void cl_plat_setup_app_window(void* self, void* hInstance) {
  uint8_t* p = reinterpret_cast<uint8_t*>(self);
  HWND hwnd = *reinterpret_cast<HWND*>(p + 0x2a3cc);
  HICON hIcon = LoadIconA(reinterpret_cast<HINSTANCE>(hInstance), MAKEINTRESOURCEA(2));
  SetClassLongA(hwnd, GCL_HICON, reinterpret_cast<LONG>(hIcon));
  HCURSOR hCur = LoadCursorA(nullptr, IDC_ARROW);
  *reinterpret_cast<HCURSOR*>(p + 0x2a5a8) = hCur;
  SetCursor(hCur);
}
void cl_plat_show_update_window(uint32_t hwnd) {
  HWND h = reinterpret_cast<HWND>(static_cast<uintptr_t>(hwnd));
  ShowWindow(h, SW_SHOWDEFAULT);
  UpdateWindow(h);
}
void cl_plat_co_uninit(void) { CoUninitialize(); }
static HACCEL g_win32_accel = nullptr;
int32_t cl_plat_peek_msg(int32_t mode, uint32_t out_msg[7]) {
  if (!g_win32_accel) g_win32_accel = LoadAcceleratorsA(nullptr, MAKEINTRESOURCEA(0x71));
  MSG msg{};
  BOOL got = (mode == 0) ? PeekMessageA(&msg, nullptr, 0, 0, PM_NOREMOVE)
           : (mode == 1) ? PeekMessageA(&msg, nullptr, 0, 0, PM_REMOVE)
                         : GetMessageA(&msg, nullptr, 0, 0);
  if (out_msg) {
    out_msg[0] = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(msg.hwnd));
    out_msg[1] = msg.message;
    out_msg[2] = static_cast<uint32_t>(msg.wParam);
    out_msg[3] = static_cast<uint32_t>(msg.lParam);
    out_msg[4] = msg.time;
    out_msg[5] = static_cast<uint32_t>(msg.pt.x);
    out_msg[6] = static_cast<uint32_t>(msg.pt.y);
  }
  return got ? 1 : 0;
}
void cl_plat_dispatch_msg(uint32_t hwnd, const uint32_t m[7]) {
  MSG msg{};
  msg.hwnd = reinterpret_cast<HWND>(static_cast<uintptr_t>(m[0]));
  msg.message = m[1];
  msg.wParam = m[2];
  msg.lParam = static_cast<LPARAM>(m[3]);
  msg.time = m[4];
  msg.pt.x = static_cast<LONG>(m[5]);
  msg.pt.y = static_cast<LONG>(m[6]);
  if (!TranslateAcceleratorA(reinterpret_cast<HWND>(static_cast<uintptr_t>(hwnd)), g_win32_accel, &msg)) {
    TranslateMessage(&msg);
    DispatchMessageA(&msg);
  }
}
uint32_t cl_plat_mm_timer_start(uint32_t period_ms, uintptr_t cb) {
  TIMECAPS tc{};
  if (timeGetDevCaps(&tc, sizeof(tc)) != 0U) return 0U;
  uint32_t p = period_ms;
  if (p < tc.wPeriodMin || p > tc.wPeriodMax) p = tc.wPeriodMin;
  if (timeBeginPeriod(p) != 0U) return 0U;
  return static_cast<uint32_t>(timeSetEvent(p, p, reinterpret_cast<LPTIMECALLBACK>(cb), 0U, TIME_PERIODIC));
}
uint32_t cl_plat_mm_timer_stop(uint32_t timer_id) {
  return static_cast<uint32_t>(timeKillEvent(timer_id));
}
int32_t cl_plat_dinput8_create(void** out_di8, int32_t* out_hr) {
  typedef int32_t (CL_STDCALL *PFN_DI8Create)(void*, uint32_t, const void*, void**, void*);
  auto fn_di8 = reinterpret_cast<PFN_DI8Create>(0x0050b330);
  void* hmod = GetModuleHandleA(nullptr);
  const int32_t hr = fn_di8(hmod, 0x800U, reinterpret_cast<const void*>(0x0059e610), out_di8, nullptr);
  if (out_hr) *out_hr = hr;
  return 1;
}
void cl_plat_post_close(uint32_t hwnd) {
  PostMessageA(reinterpret_cast<HWND>(static_cast<uintptr_t>(hwnd)), WM_CLOSE, 0, 0);
}

} // namespace cl_decomp
