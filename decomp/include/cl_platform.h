#pragma once

#include "cl_types.h"

namespace cl_decomp {

// Platform abstraction implemented separately by:
//  - decomp/platform/win32_hook/win32_platform.cpp (for Win32 DLL hook target)
//  - decomp/platform/vita/vita_platform_shim.cpp   (for PS Vita VPK target)
//  - decomp/unit_tests/test_decomp.cpp             (for macOS/Linux unit tests)

void*    cl_plat_create_mutex(const char* name, bool* out_already_exists);
void     cl_plat_close_handle(void* handle);
int      cl_plat_message_box(void* hwnd, const char* text, const char* caption, uint32_t type);
uint32_t cl_plat_get_ticks_ms(void);
void     cl_plat_log(const char* fmt, ...);
void     cl_plat_crt_srand(uint32_t seed);
int32_t  cl_plat_crt_rand(void);

// Timer helpers (for DXUtil_Timer 0x005533a0)
bool     cl_plat_query_perf_freq(int64_t* out_freq);
bool     cl_plat_query_perf_counter(int64_t* out_count);

// File I/O helpers (Win32 CreateFileA / ReadFile / WriteFile / GetFileSize / CloseHandle)
void*    cl_plat_file_open_read(const char* path);
void*    cl_plat_file_open_write(const char* path);
void*    cl_plat_file_open_mode(const char* path, uint32_t access, uint32_t creation);
uint32_t cl_plat_file_size(void* handle);
bool     cl_plat_file_read(void* handle, void* dst, uint32_t bytes, uint32_t* out_read);
bool     cl_plat_file_write(void* handle, const void* src, uint32_t bytes, uint32_t* out_written);
bool     cl_plat_file_close(void* handle);

// Windowing / system helpers
int32_t  cl_plat_show_cursor(bool show);
int32_t  cl_plat_get_system_metrics(int32_t index);
void     cl_plat_post_quit_message(void* hwnd, int32_t exit_code);

// Input / DualShock2 pad packet poll
void     cl_plat_pad_poll(int32_t port, int32_t slot, uint8_t* out_pkt32);

// Direct3D8 / Windowing / Loop shims (for Vita & Host)
int32_t  cl_plat_d3d_create(void* fw_self, void* hInstance);
void     cl_plat_d3d_set_default_states(void* d3d_dev);
void     cl_plat_d3d_begin_frame_clear(void* d3d_dev);
void     cl_plat_d3d_begin_scene(void* d3d_dev);
void     cl_plat_d3d_end_scene(void* d3d_dev);
void     cl_plat_d3d_present(void* d3d_dev);
int32_t  cl_plat_d3d_create_texture_from_file(const char* path, void** out_d3d_tex);
int32_t  cl_plat_d3d_create_texture_from_memory(const void* data, uint32_t size, void** out_d3d_tex);
int32_t  cl_plat_d3d_assemble_shader(void* d3d_dev, const char* src_or_file, int32_t is_file,
                                     int32_t shader_type, const uint32_t* decl,
                                     uint32_t usage, uint32_t* out_handle);
bool     cl_plat_poll_events(void);
void     cl_plat_wait_vblank(void);
void     cl_plat_sleep_ms(uint32_t ms);

#if !defined(CL_VITA)
// PC-only DirectSound8 & Win32 sync hooks (used by IKSound 0x00555e70..0x00559970)
int32_t  cl_plat_dsound_create8(void** out_ds8);
uint32_t cl_plat_create_semaphore(int32_t initial_count, int32_t max_count);
uint32_t cl_plat_wait_single(uint32_t handle, uint32_t timeout_ms);
int32_t  cl_plat_release_semaphore(uint32_t handle, int32_t count);
uint32_t cl_plat_create_event(void);
int32_t  cl_plat_reset_event(uint32_t handle);
int32_t  cl_plat_pulse_event(uint32_t handle);
uint32_t cl_plat_wait_multiple(uint32_t count, const uint32_t* handles, int32_t wait_all, uint32_t timeout_ms);
int32_t  cl_plat_begin_thread(uint32_t entry_va);

// PC-only Win32 UI / GDI hooks (used by CD3DApplication & D3DUtil 0x00402110..0x00553780)
int32_t  cl_plat_get_cwd(char* buf, int32_t max_len);
void     cl_plat_delete_gdi_object(uint32_t hobj);
void     cl_plat_send_close(uint32_t hwnd);
void     cl_plat_set_window_pos(uint32_t hwnd, int32_t after, int32_t x, int32_t y,
                                int32_t cx, int32_t cy, uint32_t flags);
uint32_t cl_plat_get_class_cursor(uint32_t hwnd);
void     cl_plat_get_window_rect(uint32_t hwnd, int32_t rc[4]);
void     cl_plat_get_client_rect(uint32_t hwnd, int32_t rc[4]);
void     cl_plat_adjust_window_rect(int32_t rc[4], uint32_t style, int32_t has_menu);
void     cl_plat_move_window(uint32_t hwnd, int32_t x, int32_t y, int32_t w, int32_t h, int32_t repaint);
int32_t  cl_plat_select_device_dialog(void* self, uint32_t hwnd);
void     cl_plat_destroy_window_and_quit(uint32_t hwnd);
void     cl_plat_set_cursor(uint32_t hcur);
void     cl_plat_track_popup_menu(uint32_t hwnd, int32_t x, int32_t y);
void     cl_plat_get_client_cursor_pos(uint32_t hwnd, int32_t pt[2]);
intptr_t cl_plat_def_window_proc(uint32_t hwnd, uint32_t msg, uintptr_t wp, intptr_t lp);
int32_t  cl_plat_get_icon_info(uint32_t hcursor, uint32_t out_info5[5]);
int32_t  cl_plat_get_bitmap_dims(uint32_t hbm, int32_t* out_w, int32_t* out_h);
int32_t  cl_plat_get_dibits32(uint32_t hbm, uint32_t w, uint32_t h, uint32_t* out_pixels);
int32_t  cl_plat_d3d_create8(uint32_t sdk_ver, void** out_d3d);
void     cl_plat_create_d3d_window(void* self, void* hInstance);
void     cl_plat_setup_app_window(void* self, void* hInstance);
void     cl_plat_show_update_window(uint32_t hwnd);
void     cl_plat_co_uninit(void);
int32_t  cl_plat_peek_msg(int32_t mode, uint32_t out_msg[7]);
void     cl_plat_dispatch_msg(uint32_t hwnd, const uint32_t msg[7]);
uint32_t cl_plat_mm_timer_start(uint32_t period_ms, uintptr_t cb);
uint32_t cl_plat_mm_timer_stop(uint32_t timer_id);
int32_t  cl_plat_dinput8_create(void** out_di8, int32_t* out_hr);
void     cl_plat_post_close(uint32_t hwnd);
#endif

#if defined(CL_VITA)
void     cl_plat_trainer_open(void);
bool     cl_plat_diag_enabled(void);
void     cl_plat_diag_log(const char* fmt, ...);
#endif

} // namespace cl_decomp

#if defined(CL_VITA) || defined(CL_HOST_TEST)
#include "cl_vita_gfx_defaults.h"
#endif
