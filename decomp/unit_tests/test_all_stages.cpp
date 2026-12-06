#include "cl_host_data.h"
#include <cstdarg>
#include "cl_types.h"
#include "cl_globals.h"
#include "cl_platform.h"
#include "cl_resolve_miss.h"
#include <unordered_map>

#include <assert.h>
#include <execinfo.h>
#include <errno.h>
#include <sys/wait.h>
#include <math.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <vector>

static void segv_backtrace_handler(int sig) {
  void* frames[48];
  const int n = backtrace(frames, 48);
  fprintf(stderr, "\n[ALL-STAGES] FATAL SIGNAL %d, backtrace (%d frames):\n", sig, n);
  backtrace_symbols_fd(frames, n, STDERR_FILENO);
  _exit(128 + sig);
}

namespace cl_decomp {

extern "C" uint32_t CL_CDECL CL_MainGameInit(void);
extern "C" void     CL_CDECL CL_MainGameShutdown(void);
extern "C" void CL_CDECL CL_Gcs_GetDebugInfo(uint32_t*, uint32_t*, int32_t*);
extern "C" void     CL_CDECL CL_GameConfig_InitDefaults(void);
extern "C" void     CL_CDECL CL_NewGame_InitSaveParams(uint8_t char_id);
extern "C" void     CL_CDECL CL_D3D_InitShaders(void);
extern "C" void     CL_CDECL CL_Combat_InitArenaState(void);
extern "C" uint32_t CL_CDECL CL_Combat_LoadPhaseStep(void);
extern "C" void     CL_CDECL CL_Combat_UpdateActive(void);
extern "C" void     CL_CDECL CL_SelectRenderCmdPtr(void);
extern "C" void     CL_CDECL CL_ClearDrawQueuesFront(void);
extern "C" void     CL_CDECL CL_Stage_ClearRenderLists(int32_t mode);
extern "C" void     CL_CDECL CL_ActorList_Reset(void);
extern "C" void     CL_CDECL CL_Actor_SetState(void* actor_obj, uint8_t new_state);
extern "C" void     CL_CDECL CL_Arcia_AttackDispatch_00457170(void* actor_obj);
extern "C" uint32_t CL_CDECL CL_Player_CheckSwordHit(void* actor_obj);
extern "C" void     CL_CDECL CL_Actors_SyncDesc6C(void);
extern "C" void     CL_CDECL CL_Actor_UpdateBoneMatrices(void* actor_obj);
extern "C" void     CL_CDECL CL_Hud_LoadStageCockpitAndMinimap0040ee10(void);
extern "C" void     CL_CDECL CL_Hud_Update0040efc0(void* player0);
extern "C" void     CL_CDECL CL_Hud_Draw(void);
extern "C" void     CL_CDECL CL_Hud_Shutdown(void);
extern "C" void     CL_CDECL CL_Player_EnsureActorDescs(void);
extern "C" void     CL_CDECL CL_Enemy_EnsureActorDescs(void);
extern "C" void     CL_CDECL CL_GameMode_ResetWork(void);
extern "C" void     CL_CDECL CL_GameMode_Stage08Dispatch(void);
extern "C" void     CL_CDECL CL_GameMode_Stage09Dispatch(void);
extern "C" void     CL_CDECL CL_Stage_ResultStep(void);
extern "C" void     CL_CDECL CL_ItemIcon_Draw(int32_t item_id);
extern "C" void     CL_CDECL CL_ItemIcon_Unload(void);
extern "C" void     CL_CDECL CL_Stage_IntermissionStep(void);
extern "C" void     CL_CDECL CL_Stage_BonusUnlockPrompt(void);
extern "C" void     CL_CDECL CL_Stage_CreditsStep(void);
extern "C" void     CL_CDECL CL_PadSys_Init(void);
extern "C" uint32_t CL_CDECL CL_Pad_VblankUpdate(void);
extern "C" int32_t CL_CDECL CL_Pad_StateMachine(void*);

// Minimal host platform shims (matching test_decomp.cpp)
void* cl_plat_create_mutex(const char* name, bool* out_already_exists) {
  (void)name;
  if (out_already_exists) *out_already_exists = false;
  return reinterpret_cast<void*>(static_cast<uintptr_t>(0x1234));
}
void     cl_plat_close_handle(void*) {}
int      cl_plat_message_box(void*, const char*, const char*, uint32_t) { return 1; }
uint32_t cl_plat_get_ticks_ms(void) { return 0U; }
void cl_plat_log(const char* fmt, ...) {
  va_list ap; va_start(ap, fmt); vfprintf(stderr, fmt, ap); va_end(ap);
}

static uint32_t g_rand_seed = 1U;
void cl_plat_crt_srand(uint32_t seed) { g_rand_seed = seed; }
int32_t cl_plat_crt_rand(void) {
  g_rand_seed = g_rand_seed * 0x343fdU + 0x269ec3U;
  return static_cast<int32_t>((g_rand_seed >> 16U) & 0x7fffU);
}

static int64_t g_perf_counter = 1000000;
bool cl_plat_query_perf_freq(int64_t* f) { if (f) *f = 1000000; return true; }
bool cl_plat_query_perf_counter(int64_t* c) { if (c) *c = g_perf_counter; return true; }

void* cl_plat_file_open_read(const char* path) {
  if (!path) return nullptr;
  FILE* f = cl_host::open_data(path);
  return reinterpret_cast<void*>(f);
}
void* cl_plat_file_open_write(const char* path) {
  return path ? reinterpret_cast<void*>(fopen(path, "wb")) : nullptr;
}
void* cl_plat_file_open_mode(const char* path, uint32_t access, uint32_t creation) {
  if (!path) return reinterpret_cast<void*>(static_cast<uintptr_t>(-1));
  const char* mode = "rb";
  if ((access & 0x40000000U) != 0U) {
    mode = (creation == 1U) ? "w+b" : "r+b";
  }
  FILE* f = fopen(path, mode);
  return f ? reinterpret_cast<void*>(f) : reinterpret_cast<void*>(static_cast<uintptr_t>(-1));
}
uint32_t cl_plat_file_size(void* handle) {
  FILE* f = static_cast<FILE*>(handle);
  if (!f) return 0xFFFFFFFFU;
  long cur = ftell(f);
  fseek(f, 0, SEEK_END);
  long sz = ftell(f);
  fseek(f, cur, SEEK_SET);
  return sz >= 0 ? static_cast<uint32_t>(sz) : 0xFFFFFFFFU;
}
bool cl_plat_file_read(void* handle, void* dst, uint32_t bytes, uint32_t* out_read) {
  FILE* f = static_cast<FILE*>(handle);
  if (!f) return false;
  size_t rd = fread(dst, 1, bytes, f);
  if (out_read) *out_read = static_cast<uint32_t>(rd);
  return rd == bytes;
}
bool cl_plat_file_write(void* handle, const void* src, uint32_t bytes, uint32_t* out_written) {
  FILE* f = static_cast<FILE*>(handle);
  if (!f) return false;
  size_t wr = fwrite(src, 1, bytes, f);
  if (out_written) *out_written = static_cast<uint32_t>(wr);
  return wr == bytes;
}
bool cl_plat_file_close(void* handle) {
  if (!handle || handle == reinterpret_cast<void*>(static_cast<intptr_t>(-1))) return false;
  return fclose(static_cast<FILE*>(handle)) == 0;
}

int32_t  cl_plat_show_cursor(bool) { return 1; }
int32_t  cl_plat_get_system_metrics(int32_t index) { return index == 0x33 ? 0 : 960; }
void     cl_plat_post_quit_message(void*, int32_t) {}

static uint8_t g_pad_b2 = 0xffU;
static uint8_t g_pad_b3 = 0xffU;
static uint8_t g_pad_lx = 0x80U;
static uint8_t g_pad_ly = 0x80U;

void cl_plat_pad_poll(int32_t port, int32_t slot, uint8_t* out_pkt32) {
  (void)slot;
  if (port == 0 && out_pkt32) {
    out_pkt32[0] = 0x00U;
    out_pkt32[1] = 0x74U;
    out_pkt32[2] = g_pad_b2;
    out_pkt32[3] = g_pad_b3;
    out_pkt32[4] = 0x80U;
    out_pkt32[5] = 0x80U;
    out_pkt32[6] = g_pad_lx;
    out_pkt32[7] = g_pad_ly;
  }
}

struct MockBufferObj {
  void** vtbl;
  std::vector<uint8_t> data;
};
static int32_t CL_STDCALL mock_buf_stub(void*) { return 0; }
static uint32_t CL_STDCALL mock_buf_release(void* self) {
  delete reinterpret_cast<MockBufferObj*>(self);
  return 0U;
}
static int32_t CL_STDCALL mock_buf_lock(void* self, uint32_t, uint32_t, void** out_ptr, uint32_t) {
  auto* b = reinterpret_cast<MockBufferObj*>(self);
  if (out_ptr) *out_ptr = b->data.data();
  return 0;
}
static void* g_mock_buf_vtbl[20] = {};
static int32_t CL_STDCALL mock_dev_create_vb(void*, uint32_t length, uint32_t, uint32_t, uint32_t, void** out_vb) {
  if (g_mock_buf_vtbl[11] == nullptr) {
    for (int i = 0; i < 20; ++i) g_mock_buf_vtbl[i] = reinterpret_cast<void*>(&mock_buf_stub);
    g_mock_buf_vtbl[2] = reinterpret_cast<void*>(&mock_buf_release);
    g_mock_buf_vtbl[11] = reinterpret_cast<void*>(&mock_buf_lock);
  }
  if (out_vb) *out_vb = new MockBufferObj{ g_mock_buf_vtbl, std::vector<uint8_t>(length > 0 ? length : 4U, 0U) };
  return 0;
}
#include <utility>
#include "cl_port_guard.h"

static uint64_t g_mock_dev_slot_calls[100] = {};
static constexpr const char* kMockDev8Names[100] = {
  "QueryInterface","AddRef","Release","TestCooperativeLevel","GetAvailableTextureMem",
  "ResourceManagerDiscardBytes","GetDirect3D","GetDeviceCaps","GetDisplayMode","GetCreationParameters",
  "SetCursorProperties","SetCursorPosition","ShowCursor","CreateAdditionalSwapChain","Reset",
  "Present","GetBackBuffer","GetRasterStatus","SetGammaRamp","GetGammaRamp",
  "CreateTexture","CreateVolumeTexture","CreateCubeTexture","CreateVertexBuffer","CreateIndexBuffer",
  "CreateRenderTarget","CreateDepthStencilSurface","CreateImageSurface","CopyRects","UpdateTexture",
  "GetFrontBuffer","SetRenderTarget","GetRenderTarget","GetDepthStencilSurface","BeginScene",
  "EndScene","Clear","SetTransform","GetTransform","MultiplyTransform",
  "SetViewport","GetViewport","SetMaterial","GetMaterial","SetLight",
  "GetLight","LightEnable","GetLightEnable","SetClipPlane","GetClipPlane",
  "SetRenderState","GetRenderState","BeginStateBlock","EndStateBlock","ApplyStateBlock",
  "CaptureStateBlock","DeleteStateBlock","CreateStateBlock","SetClipStatus","GetClipStatus",
  "GetTexture","SetTexture","GetTextureStageState","SetTextureStageState","ValidateDevice",
  "GetInfo","SetPaletteEntries","GetPaletteEntries","SetCurrentTexturePalette","GetCurrentTexturePalette",
  "DrawPrimitive","DrawIndexedPrimitive","DrawPrimitiveUP","DrawIndexedPrimitiveUP","ProcessVertices",
  "CreateVertexShader","SetVertexShader","GetVertexShader","DeleteVertexShader","SetVertexShaderConstant",
  "GetVertexShaderConstant","GetVertexShaderDeclaration","GetVertexShaderFunction","SetStreamSource","GetStreamSource",
  "SetIndices","GetIndices","CreatePixelShader","SetPixelShader","GetPixelShader",
  "DeletePixelShader","SetPixelShaderConstant","GetPixelShaderConstant","GetPixelShaderFunction","DrawRectPatch",
  "DrawTriPatch","DeletePatch","Slot97","Slot98","Slot99"
};
template <size_t Slot>
static int32_t CL_STDCALL mock_dev_slot(void*, uintptr_t, uintptr_t, uintptr_t, uintptr_t) {
  ++g_mock_dev_slot_calls[Slot];
  return 0;
}
template <size_t... Is>
static void fill_mock_dev_vtbl(void** vt, std::index_sequence<Is...>) {
  ((vt[Is] = reinterpret_cast<void*>(&mock_dev_slot<Is>)), ...);
}
static int32_t CL_STDCALL mock_dev_create_vs(void*, const uint32_t*, const void*, uint32_t* out_h, uint32_t) {
  ++g_mock_dev_slot_calls[75];
  if (out_h) *out_h = 0x101U;
  return 0;
}
static int32_t CL_STDCALL mock_dev_create_ps(void*, const void*, uint32_t* out_h) {
  ++g_mock_dev_slot_calls[87];
  if (out_h) *out_h = 0x201U;
  return 0;
}
static int32_t CL_STDCALL mock_dev_fail_surf(void*, void**) { return -1; }
static int32_t CL_STDCALL mock_dev_fail_rt(void*, void**) { ++g_mock_dev_slot_calls[32]; return -1; }
static int32_t CL_STDCALL mock_dev_fail_ds(void*, void**) { ++g_mock_dev_slot_calls[33]; return -1; }
static void* g_mock_dev_vtbl[100] = {};
struct MockD3DDevice8 { void** vtbl; };
static MockD3DDevice8 g_mock_dev = { g_mock_dev_vtbl };

struct MockD3DTex { void** vtbl; uint32_t w; uint32_t h; };
static uint32_t CL_STDCALL mock_tex_addref(void*) { return 2U; }
static uint32_t CL_STDCALL mock_tex_release(void*) { return 0U; }
static int32_t  CL_STDCALL mock_tex_desc(void*, uint32_t, uint32_t* d) {
  if (d) { d[6] = 256U; d[7] = 256U; }
  return 0;
}
static void* g_mock_tex_vtbl[18] = {
  nullptr,
  reinterpret_cast<void*>(&mock_tex_addref),
  reinterpret_cast<void*>(&mock_tex_release),
  nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr,
  reinterpret_cast<void*>(&mock_tex_desc),
  nullptr, nullptr, nullptr
};
static MockD3DTex g_mock_tex = { g_mock_tex_vtbl, 256U, 256U };

int32_t cl_plat_d3d_create(void* fw_self, void*) {
  (void)&mock_dev_fail_surf;
  fill_mock_dev_vtbl(g_mock_dev_vtbl, std::make_index_sequence<100>{});
  g_mock_dev_vtbl[23] = reinterpret_cast<void*>(&mock_dev_create_vb);
  g_mock_dev_vtbl[24] = reinterpret_cast<void*>(&mock_dev_create_vb);
  g_mock_dev_vtbl[32] = reinterpret_cast<void*>(&mock_dev_fail_rt);
  g_mock_dev_vtbl[33] = reinterpret_cast<void*>(&mock_dev_fail_ds);
  g_mock_dev_vtbl[75] = reinterpret_cast<void*>(&mock_dev_create_vs);
  g_mock_dev_vtbl[87] = reinterpret_cast<void*>(&mock_dev_create_ps);
  cl_globals::g_D3DDeviceGlobal = reinterpret_cast<uintptr_t>(&g_mock_dev);
  if (fw_self) {
    uint8_t* p = reinterpret_cast<uint8_t*>(fw_self);
    *reinterpret_cast<uint32_t*>(p + 0x2a388) = 1U;
    *reinterpret_cast<uint32_t*>(p + 0x2a3d8) = 1U;
  }
  return 0;
}
void cl_plat_d3d_set_default_states(void*) {}
void cl_plat_d3d_begin_frame_clear(void*) {}
void cl_plat_d3d_begin_scene(void*) {}
void cl_plat_d3d_end_scene(void*) {}
void cl_plat_d3d_present(void*) {}
int32_t cl_plat_d3d_create_texture_from_file(const char*, void** out_tex) {
  if (out_tex) *out_tex = &g_mock_tex;
  return 0;
}
int32_t cl_plat_d3d_create_texture_from_memory(const void* d, uint32_t sz, void** out_tex) {
  if (d && sz > 0U && out_tex) {
    *out_tex = &g_mock_tex;
    return 0;
  }
  if (out_tex) *out_tex = nullptr;
  return -1;
}
int32_t cl_plat_d3d_assemble_shader(void*, const char* s, int32_t is_file, int32_t, const uint32_t*, uint32_t, uint32_t* out_h) {
  if (!out_h || !s || s[0] == '\0' || is_file) return -1;
  *out_h = 0x101U;
  return 0;
}
bool     cl_plat_poll_events(void) { return false; }
void     cl_plat_wait_vblank(void) {}
void     cl_plat_sleep_ms(uint32_t) {}
int32_t  cl_plat_dsound_create8(void** out_ds8) { if (out_ds8) *out_ds8 = nullptr; return -1; }
uint32_t cl_plat_create_semaphore(int32_t, int32_t) { return 0U; }
uint32_t cl_plat_wait_single(uint32_t, uint32_t) { return 0U; }
int32_t  cl_plat_release_semaphore(uint32_t, int32_t) { return 1; }
uint32_t cl_plat_create_event(void) { return 0U; }
int32_t  cl_plat_reset_event(uint32_t) { return 1; }
int32_t  cl_plat_pulse_event(uint32_t) { return 1; }
uint32_t cl_plat_wait_multiple(uint32_t, const uint32_t*, int32_t, uint32_t) { return 0U; }
int32_t  cl_plat_begin_thread(uint32_t) { return -1; }
int32_t  cl_plat_get_cwd(char*, int32_t) { return 0; }
void     cl_plat_delete_gdi_object(uint32_t) {}
void     cl_plat_send_close(uint32_t) {}
void     cl_plat_set_window_pos(uint32_t, int32_t, int32_t, int32_t, int32_t, int32_t, uint32_t) {}
uint32_t cl_plat_get_class_cursor(uint32_t) { return 0U; }
void     cl_plat_get_window_rect(uint32_t, int32_t rc[4]) { if (rc) memset(rc, 0, 16U); }
void     cl_plat_get_client_rect(uint32_t, int32_t rc[4]) { if (rc) memset(rc, 0, 16U); }
void     cl_plat_adjust_window_rect(int32_t*, uint32_t, int32_t) {}
void     cl_plat_move_window(uint32_t, int32_t, int32_t, int32_t, int32_t, int32_t) {}
int32_t  cl_plat_select_device_dialog(void*, uint32_t) { return 0; }
void     cl_plat_destroy_window_and_quit(uint32_t) {}
void     cl_plat_set_cursor(uint32_t) {}
void     cl_plat_track_popup_menu(uint32_t, int32_t, int32_t) {}
void     cl_plat_get_client_cursor_pos(uint32_t, int32_t pt[2]) { if (pt) { pt[0] = 0; pt[1] = 0; } }
intptr_t cl_plat_def_window_proc(uint32_t, uint32_t, uintptr_t, intptr_t) { return 0; }
int32_t  cl_plat_get_icon_info(uint32_t, uint32_t*) { return 0; }
int32_t  cl_plat_get_bitmap_dims(uint32_t, int32_t*, int32_t*) { return 0; }
int32_t  cl_plat_get_dibits32(uint32_t, uint32_t, uint32_t, uint32_t*) { return 0; }
int32_t  cl_plat_d3d_create8(uint32_t, void** out_d3d) { if (out_d3d) *out_d3d = nullptr; return 0; }
void     cl_plat_create_d3d_window(void*, void*) {}
void     cl_plat_setup_app_window(void*, void*) {}
void     cl_plat_show_update_window(uint32_t) {}
void     cl_plat_co_uninit(void) {}
int32_t  cl_plat_peek_msg(int32_t, uint32_t*) { return -1; }
void     cl_plat_dispatch_msg(uint32_t, const uint32_t*) {}
uint32_t cl_plat_mm_timer_start(uint32_t, uintptr_t) { return 1U; }
uint32_t cl_plat_mm_timer_stop(uint32_t) { return 0U; }
int32_t  cl_plat_dinput8_create(void** out_di8, int32_t* out_hr) {
  if (out_di8) *out_di8 = nullptr;
  if (out_hr) *out_hr = 0;
  return 0;
}
void     cl_plat_post_close(uint32_t) {}

} // namespace cl_decomp

extern "C" uint32_t CL_CDECL CL_Alg_PickNextState(void*);
extern "C" void CL_CDECL CL_Alg_CbPickNext(void*);

// Test policy, not a translated game function. Original 0x00502555..60 tests
// descriptor byte +3 (ALG id, high byte of dw[0]); +0x5c holds state ticks.
struct OriginalStateTick { uint16_t slot; uint8_t state; uint32_t va; };
static const OriginalStateTick original_state_ticks[] = {
#include "cl_trace_dispatch.inc"
};
static bool actor_has_ai(const uint8_t* actor, uint16_t slot, uint32_t* first_tick) {
  using namespace cl_decomp;
  uint32_t desc_handle = 0;
  memcpy(&desc_handle, actor + 0x1dc8, 4);
  const auto* desc = cl_ptr32_decode<const uint8_t>(desc_handle);
  assert(desc);
  bool has_ai = desc[3] != 0U;
  *first_tick = 0;
  // Use original VAs: the host resolver replaces original NULL entries with
  // no-op handles, losing the populated-prefix boundary. The extracted trace
  // table contains that prefix, excluding the common hit-recovery tick[17]
  // after NULL holes. Slot 0x5b / desc 0x005cac78: ALG=0, tick[0]=0044e2c0
  // (ret), tick[1..16]=0, tick[17]=004796a0 (shared hit recovery).
  for (const auto& tick : original_state_ticks) {
    if (tick.slot != slot) continue;
    if (tick.state == 0) *first_tick = tick.va;
    if (tick.va && !CL_IsOriginalNoOpVA(tick.va)) has_ai = true;
  }
  return has_ai;
}

// Fixture input policy: press Start once when an original consumer is ready.
// Tutorial 004177b9..004177e8 tests trigger 0x800 and 00673bf8 in phase 3;
// cutscene 00506d19..00506d47 tests 00ad6384 bit 0x80. Never send Start
// merely because 00ad63ec is nonzero: that can spill into the pause handler.
struct PromptStartInput {
  bool tutorial_sent = false;
  bool cutscene_sent = false;
  uint8_t cutscene_generation = 0;
  bool pressed_last_frame = false;

  void update(const uint8_t* msd) {
    using namespace cl_decomp;
    const auto* tutorial = reinterpret_cast<const uint8_t*>(
        cl_globals::g_HudMsgBannerState_00673b60);
    const bool tutorial_ready = tutorial[1] != 0U && tutorial[2] == 3U &&
        cl_globals::g_TutMsgKeyReady_00673bf8 != 0U;
    uint16_t combat_sub = 0;
    memcpy(&combat_sub, msd + 0x3e2U, 2);
    const bool cutscene_ready = combat_sub >= 1U &&
        msd[0x00ad63edU - 0x00ad2a38U] == 0U &&
        (msd[0x00ad6384U - 0x00ad2a38U] & 0x80U) != 0U;
    // 00506c50 snapshots the skip counter in 00ad6388 on cutscene start.
    // GCS can start the next cutscene in the same tick the prior one ends.
    const uint8_t generation = msd[0x00ad6388U - 0x00ad2a38U];
    if (!tutorial_ready) tutorial_sent = false;
    if (!cutscene_ready || generation != cutscene_generation) cutscene_sent = false;
    cutscene_generation = generation;
    bool press = false;
    if (!pressed_last_frame) {
      if (tutorial_ready && !tutorial_sent) {
        tutorial_sent = true;
        press = true;
      } else if (tutorial[1] == 0U && cutscene_ready && !cutscene_sent) {
        cutscene_sent = true;
        press = true;
      }
    }
    cl_globals::g_PadBtnTrigArr[0] = (cl_globals::g_PadBtnTrigArr[0] & ~0x0800U) |
        (press ? 0x0800U : 0U);
    if (getenv("CL_AUDIT_ACTIVITY") && press)
      fprintf(stderr, "[START-PULSE] tutorial=%u cutscene=%u generation=%u sub=%u\n",
              tutorial_ready, cutscene_ready, generation, combat_sub);
    pressed_last_frame = press;
  }
};

static int run_stages(int argc, char** argv) {
  (void)argc; (void)argv;
  using namespace cl_decomp;
  signal(SIGSEGV, segv_backtrace_handler);
  signal(SIGBUS, segv_backtrace_handler);

  cl_plat_d3d_create(cl_globals::g_MainFrameworkBuf, nullptr);
  cl_globals::g_D3DShaderCapMode = 1U;
  cl_globals::g_D3DMaxTexStages = 2U;
  cl_globals::g_D3DHasMultitex = 1U;
  cl_globals::g_D3DVertexBlendEnable = 1U;
  cl_globals::g_SceneStageAltFlag = 96U;
  assert(CL_MainGameInit() == 1U);
  CL_D3D_InitShaders();
  CL_Player_EnsureActorDescs();
  CL_Enemy_EnsureActorDescs();
  CL_GameConfig_InitDefaults(); // 0x0041fc60: original configured button masks
  CL_NewGame_InitSaveParams(0U);
  for (int i = 0; i < 4; ++i) cl_globals::g_PadStickAngle[i] = -1;
  for (int i = 0; i < 8; ++i) cl_globals::g_PadAxisRaw[i] = 0x80U;
  cl_globals::g_InputEnabledA = 1U;
  cl_globals::g_InputEnabledB = 1U;
  cl_globals::g_InputActivePort = 0;
  uint8_t fake_inp[0x400]{};
  cl_globals::g_InputManager = reinterpret_cast<uintptr_t>(fake_inp);

  uint8_t* mc = reinterpret_cast<uint8_t*>(cl_globals::g_MissionConfigWork);
  uint8_t* msd = reinterpret_cast<uint8_t*>(cl_globals::g_MenuSlotData);
  uint8_t* p0 = reinterpret_cast<uint8_t*>(cl_globals::g_Player0Buf);

#ifdef CL_TRACE_RUNNER
  const unsigned selected = argc > 1 ? static_cast<unsigned>(strtoul(argv[1], nullptr, 10)) : 3U;
  const int trace_frames = argc > 2 ? atoi(argv[2]) : 180;
  if (selected < 1 || selected > 39 || trace_frames < 1) return 2;
#endif
  const char* jump_fixture = getenv("CL_ARCIA_JUMP_FIXTURE");
  const char* damage_fixture = getenv("CL_ARCIA_DAMAGE_FIXTURE");
  const char* beam_fixture = getenv("CL_ARCIA_BEAM_FIXTURE");
  const bool switchback_fixture = getenv("CL_ARCIA_SWITCHBACK_FIXTURE") != nullptr;
  const bool audit_activity = getenv("CL_AUDIT_ACTIVITY") != nullptr;
  const char* follow_fixture = getenv("CL_LEGION_FOLLOW_TRACE");
  unsigned audit_stage = 0U;
  if (const char* requested = getenv("CL_AUDIT_STAGE")) {
    char* end = nullptr;
    const unsigned long value = strtoul(requested, &end, 10);
    if (!*requested || *end || value < 1 || value > 39) return 2;
    audit_stage = static_cast<unsigned>(value);
#ifdef CL_TRACE_RUNNER
    if (audit_stage != selected) return 2;
#endif
  }
  for (uint8_t st = 1U; st <= 39U; ++st) {
    if (audit_stage && st != audit_stage && !(switchback_fixture && st == 25U)) continue;
#ifdef CL_TRACE_RUNNER
    if (st != selected) continue;
#endif
    // Story mission 9 loads ST22 after the switch at 0x004246d4
    // (see 0x0042474e..0x00424750). ST09 is only an optional synthetic fixture.
    const bool synthetic_arcia = st == 9U && getenv("CL_ARCIA_SYNTHETIC") != nullptr;
    const bool arcia_behavior = synthetic_arcia || st == 22U;
    const uint8_t char_id = (synthetic_arcia || (st >= 22U && st <= 24U)) ? 1U : 0U;
    cl_globals::g_FadeReqType = 0U;
    if (!(switchback_fixture && st == 25U)) {
      memset(mc, 0, 0x1c0U);
      mc[0x0e] = char_id;
      mc[0x0f] = char_id;
    } else {
      assert(mc[0x0e] == 0U && mc[0x0f] == 0U);
    }
    if (switchback_fixture && st == 22U) {
      // 0x004246d4..0x004246f0 switches the story character to Arcia.
      mc[0] = 0U; mc[0x0e] = 0U; mc[0x0f] = 0U;
      reinterpret_cast<int16_t*>(cl_globals::g_GameModeWork)[2] = 7;
      CL_GameMode_Stage08Dispatch();
      assert(mc[0x0e] == 1U && mc[0x0f] == 0U);
    }
    mc[0x10] = st;
    mc[0x04] = 2U; // Two equipped/unlocked Legions; checked at 0x0047f6d0.
    const int16_t soul = 1000;
    memcpy(mc + 0x14U, &soul, 2U);
    mc[0x06] = follow_fixture ? static_cast<uint8_t>(atoi(follow_fixture)) : 0U;   // Guilt by default
    mc[0x07] = 6U;   // Thanatos
    mc[0x12] = 0x7fU;
    mc[0x13] = 100U;
    // The ordinary fixture leaves this character damage scale at zero.
    // 0x004792a0 uses it in the incoming-hit calculation.
    if (damage_fixture) *reinterpret_cast<uint16_t*>(mc + 0x7aU) = 0x1000U;
    const uint16_t hp200 = 200U;
    memcpy(mc + 0x58U, &hp200, 2U);
    memcpy(mc + 0x5aU, &hp200, 2U);
    memcpy(mc + 0x1aU, &hp200, 2U);

    *reinterpret_cast<uint16_t*>(msd + 0x3e0U) = 0U;
    *reinterpret_cast<uint16_t*>(msd + 0x3e2U) = 0U;
    for (int init_i = 0; init_i < 3; ++init_i) {
      CL_Combat_InitArenaState();
    }
    *reinterpret_cast<uint16_t*>(msd + 0x3e4U) = 0U;
    *reinterpret_cast<uint16_t*>(msd + 0x3e6U) = 0U;

    PromptStartInput prompt_start;
    int load_steps = 0;
    for (; load_steps < 64; ++load_steps) {
      const uint16_t sub = *reinterpret_cast<uint16_t*>(msd + 0x3e2U);
      const uint16_t st_state = *reinterpret_cast<uint16_t*>(msd + 0x3e4U);
      if (sub >= 1U) break;
      if (st_state == 10U) break;
      CL_SelectRenderCmdPtr();
      CL_ClearDrawQueuesFront();
      prompt_start.update(msd);
      CL_Combat_UpdateActive();
    }
    const uint16_t final_sub = *reinterpret_cast<uint16_t*>(msd + 0x3e2U);
    const uint16_t final_state = *reinterpret_cast<uint16_t*>(msd + 0x3e4U);
    assert(final_sub >= 1U && final_state != 10U);
    if (synthetic_arcia || st == 22U) {
      assert(*reinterpret_cast<const uint16_t*>(p0 + 0x1ceU) == 1U);
      // 0x005c78e8+0x48/+0x4c describes six frustum probes at
      // 0x005945d8; 0x004ec9ed..0x004eca38 reads their count and words.
      const uint32_t* desc = cl_decomp::cl_ptr32_decode<const uint32_t>(
          *reinterpret_cast<const uint32_t*>(p0 + 0x1dc8U));
      // Scalar descriptor words at 0x005c78e8, read through +0xac.
      // Pointer words are relocated by the port and checked separately.
      static const uint32_t descriptor[] = {
        0x0000140aU, 0x00000400U, 0x3cf5c28fU, 0x3cf5c28fU, 0x3f400000U, 0U, 0x3f0ccccdU, 0U,
        0x3f0ccccdU, 0U, 0x3f0ccccdU, 0U, 0x3f0ccccdU, 0U, 0xbfc00000U, 0x3d8f5c29U,
        0x00000102U, 0x005945f0U, 0x060001ffU, 0x005945d8U, 0x0047aca0U, 0U, 0x005c453cU, 0x005c44f4U,
        0x00594550U, 0x00594528U, 0U, 0x005c1548U, 0x40800000U, 0xc1880000U, 0xc0e00000U, 0x43160000U,
        0U, 0U, 0U, 0U, 0U, 0xc0e33333U, 0U, 0x40b00000U,
        2U, 0U, 0U, 0U,
      };
      for (size_t i = 0; i < sizeof(descriptor) / sizeof(descriptor[0]); ++i) {
        if (i == 17U || i == 19U || i == 20U || (i >= 22U && i <= 25U) || i == 27U) continue;
        assert(desc[i] == descriptor[i]);
      }
      // 0x005945f0 contains the complete three-word foot-probe row.
      const uint32_t* feet = cl_decomp::cl_ptr32_decode<const uint32_t>(desc[17]);
      static const uint32_t expected_feet[] = {0x13000000U, 0x16000000U, 0x05000000U};
      assert(memcmp(feet, expected_feet, sizeof(expected_feet)) == 0);
      const uint32_t* probes = cl_decomp::cl_ptr32_decode<const uint32_t>(desc[19]);
      static const uint32_t expected[] = {
        0x00000000U, 0x07fdfd00U, 0x0b000000U,
        0x0f000000U, 0x13000000U, 0x16000000U,
      };
      assert(desc[18] == 0x060001ffU);
      assert(memcmp(probes, expected, sizeof(expected)) == 0);
      // Sieg's descriptor points to a different eight-word table at
      // 0x005945ac, despite sharing the first six words with Arcia.
      const uint32_t* desc_table = reinterpret_cast<const uint32_t*>(cl_globals::g_Unk005cc7f8);
      const uint32_t* sieg_desc = cl_decomp::cl_ptr32_decode<const uint32_t>(desc_table[0]);
      assert(desc[19] != sieg_desc[19]);
    }
    if (st == 36U) {
      // Original G36.GCS command 3 at +ae4 (also +f7c): signed XYZ.
      float spawn[3]; memcpy(spawn, p0 + 0x750U, sizeof(spawn));
      assert(spawn[0] == -16.0f && spawn[1] == 25.0f && spawn[2] == -296.0f);
      if (audit_activity)
        fprintf(stderr, "[SPAWN-FIXTURE] ST36 G36.GCS+ae4 XYZ=(%.1f,%.1f,%.1f)\n",
                spawn[0], spawn[1], spawn[2]);
    }

    // Offer Start only to an original ready prompt on these first two frames.
    for (int f = 0; f < 2; ++f) {
      CL_SelectRenderCmdPtr();
      CL_ClearDrawQueuesFront();
      prompt_start.update(msd);
      CL_Combat_UpdateActive();
    }
    cl_globals::g_PadBtnTrigArr[0] = 0U;
#ifndef CL_TRACE_RUNNER
    // A stage intro may still own input after two skip frames. Advance the
    // original cutscene pipeline with Start; never clear its flags by hand.
    int intro_frames=0;
    while (intro_frames < 600 &&
           (msd[0x00ad6384U-0x00ad2a38U] != 0 || msd[0x00ad63eaU-0x00ad2a38U] == 0)) {
      CL_Pad_VblankUpdate();
      CL_SelectRenderCmdPtr();
      CL_ClearDrawQueuesFront();
      prompt_start.update(msd);
      CL_Combat_UpdateActive();
      ++intro_frames;
    }
    if (msd[0x00ad6384U-0x00ad2a38U] != 0 || msd[0x00ad63eaU-0x00ad2a38U] == 0) {
      fprintf(stderr,"[ALL-STAGES] FAIL ST%02u intro still owns input after %d frames (cutscene=%u input_mode=%u)\n",
              st,intro_frames,msd[0x00ad6384U-0x00ad2a38U],msd[0x00ad63eaU-0x00ad2a38U]);
      uint32_t pc = 0, wait = 0; int32_t timer = 0;
      CL_Gcs_GetDebugInfo(&pc, &wait, &timer);
      fprintf(stderr, "[INTRO-FIXTURE] ST%02u char=%u player_state=%u/%u gcs_pc=%x wait=%x timer=%d load_steps=%d\n",
              st,char_id,p0[0x1df7],p0[0x1df9],pc,wait,timer,load_steps);
      return 1;
    }
#endif

    // Observe actual runtime state transitions; a stage-clear smoke test alone
    // cannot demonstrate that summoned actors or enemy AI are functioning.
    const uint64_t misses_before = CL_ResolveMissCount();
    std::unordered_map<uint32_t, uint16_t> legion_first_state;
    struct BossActivity { uint8_t sequence; uint16_t orbit_tick; };
    std::unordered_map<uint32_t, BossActivity> boss_first_activity;
    bool legion_changed = false, enemy_seen = false, enemy_left_idle = false;
#ifdef CL_TRACE_RUNNER
    const int kActivityFrames = trace_frames;
#else
    const int kActivityFrames = follow_fixture ? 600 : beam_fixture ? 250 : (jump_fixture ? 14 : (damage_fixture && damage_fixture[0] >= '6' ? 1600 : (arcia_behavior ? 1150 : 180)));
#endif
    bool arcia_ran = false, arcia_attacked = false, arcia_jumped = false;
    bool story_arcia_ran = false, story_arcia_attacked = false;
    uint8_t arcia_run_directions = 0U, arcia_walk_directions = 0U;
    uint16_t arcia_displaced = 0U;
    uint8_t transformed_run = 0U, transformed_walk = 0U;
    bool transformed_attack = false;
    bool arcia_hit = false, arcia_recovered = false;
    bool swing_finished = false, swing_returned_idle = false;
    bool aim_active = false, aim_released = false, aim_returned_idle = false;
    bool form_switch = false, form_switch_recovered = false;
    bool lethal_hit = false, nonlethal_hit = false, nonlethal_recovered = false;
    bool evade_entered = false, evade_recovered = false;
    bool air_hit = false, knocked_down = false, getting_up = false, knockdown_recovered = false;
    bool sieg_ran = false, sieg_attacked = false, sieg_jumped = false;
    const uint8_t saved_form = msd[0x459];
    float phase_start[2] = {};
    float arcia_start[3]; memcpy(arcia_start, p0 + 0x750U, sizeof(arcia_start));
    if (jump_fixture) msd[0x459] = static_cast<uint8_t>(jump_fixture[0] - '0');
    if (beam_fixture) msd[0x459] = static_cast<uint8_t>(beam_fixture[0] - '0');
    // 0x0042f1a0 uses config+0x15 to disable tutorial banners; this
    // isolated fixture must let the full charge animation run uninterrupted.
    if (beam_fixture || follow_fixture) reinterpret_cast<uint8_t*>(cl_globals::g_GameConfig)[0x15U] = 1U;
    bool beam_started = false, beam_fired = false, beam_finished = false;
    bool cast_started = false, interrupted_cast = false;
    bool recovering_cast = false;
    int summon_press_end = 93;
    for (int f = 0; f < kActivityFrames; ++f) {
      // 0044fa7d leaves frames 1..19 interruptible; retry only after the
      // observed state16 -> hit-stagger17 transition and natural recovery.
      if (interrupted_cast && p0[0x1df7] <= 3U && p0[0x1df6] == 0U && !recovering_cast) {
        summon_press_end = f + 3;
        recovering_cast = true;
        interrupted_cast = false;
        cast_started = false;
        fprintf(stderr, "[SUMMON-RETRY] ST%02u frame=%d recovered_state=%u\n", st,f,p0[0x1df7]);
      }
      g_pad_b2 = 0xffU;
      g_pad_b3 = 0xffU;
      g_pad_lx = (f < 25) ? 0xc0U : ((f < 45) ? 0x40U : 0x80U);
      // G36.GCS +ae4/+f7c command 3 spawns (-16,25,-296), matching
      // 00509977..005099bb. Walk forward toward enemies at z=-104;
      // keep the original ALG range, spawn and 180-frame budget intact.
      g_pad_ly = (f < (st == 36U ? 80 : 30)) ? 0x20U : 0x80U;
      if (st == 36U) g_pad_lx = 0x80U;
      if (follow_fixture) {
        g_pad_lx = 0x80U;
        g_pad_ly = (f >= 220 && f < 500) ? 0x20U : 0x80U;
      }
      // 0x004538d7 derives lock-on from config[3]; 0x004545a0
      // selects walk while locked on and run/turn otherwise.
      // Exercise both values of the form byte used at 0x00453dff.
      if (arcia_behavior && f == 500) msd[0x459] = 1U; // 0x00ad2e91
      // 0x00453b13..0x00453b25 accepts config[2] in the normal form;
      // 0x00455cb6 toggles the form on entering state 12.
      if (arcia_behavior && f == 990 && !(damage_fixture && damage_fixture[0] >= '6')) msd[0x459] = 0U;
      if (arcia_behavior && f >= 1000 && f <= 1003 && !(damage_fixture && damage_fixture[0] >= '6')) {
        const uint16_t evade_mask = static_cast<uint16_t>(cl_globals::g_GameConfig[2]);
        g_pad_b2 &= static_cast<uint8_t>(~(evade_mask >> 8));
        g_pad_b3 &= static_cast<uint8_t>(~evade_mask);
      }
      if (arcia_behavior && f >= 180 && f < 820) {
        const int phase = ((f - 180) / 40) % 8;
        static const uint8_t xs[] = {0x80U, 0xe0U, 0x80U, 0x20U};
        static const uint8_t ys[] = {0x20U, 0x80U, 0xe0U, 0x80U};
        g_pad_lx = xs[phase % 4]; g_pad_ly = ys[phase % 4];
        if (phase >= 4) {
          const uint16_t walk_mask = static_cast<uint16_t>(cl_globals::g_GameConfig[3]);
          g_pad_b2 &= static_cast<uint8_t>(~(walk_mask >> 8));
          g_pad_b3 &= static_cast<uint8_t>(~walk_mask);
        }
      }
      // 0x00453add..0x00453ae4 requires over 40 held frames in the transformed form.
      if ((arcia_behavior ? ((f >= 60 && f <= 63) || (f >= 830 && f <= 950)) : (st == 22U ? f >= 60 && f <= 63 : f >= 10 && f <= 13))) g_pad_b3 &= 0x7fU; // Square (attack)
      if ((arcia_behavior ? (jump_fixture ? (f >= 10 && f <= 13) : ((f >= 130 && f <= 133) || (f >= 1100 && f <= 1103 && !(damage_fixture && damage_fixture[0] >= '6')))) : (st != 22U && f >= 20 && f <= 23))) g_pad_b3 &= 0xbfU; // Cross (jump)
      // Exercise the directional state-8 action near the enemy; its
      // tick at 0x00455530 returns to idle after the motion completes.
      // A later jump meets a real enemy strike while airborne on ST22.
      const int try_jump = damage_fixture && damage_fixture[0] >= '6' ? 1010 : 700;
      if (damage_fixture && damage_fixture[0] >= '4' && f >= try_jump && f <= try_jump + 3) g_pad_b3 &= 0xbfU;
      if (beam_fixture && f >= 20 && f <= 23) {
        const uint16_t mask = static_cast<uint16_t>(cl_globals::g_GameConfig[1] >> 16);
        g_pad_b2 &= static_cast<uint8_t>(~(mask >> 8));
        g_pad_b3 &= static_cast<uint8_t>(~mask);
      }
      if (follow_fixture && !getenv("CL_LEGION_FOLLOW_ACTIVE") && f == 160) {
        uint16_t stance_mask = 0;
        memcpy(&stance_mask, reinterpret_cast<const uint8_t*>(cl_globals::g_GameConfig) + 0x0eU, 2U);
        g_pad_b2 &= static_cast<uint8_t>(~(stance_mask >> 8));
        g_pad_b3 &= static_cast<uint8_t>(~stance_mask);
      }
      // Original summon checks configured mask +8 (default L1=0x0004),
      // not Triangle (default +2=0x0010 is assist). Wait for jump to land.
      if (char_id == 0U && f >= 90 && f <= summon_press_end &&
          (f <= 93 || recovering_cast)) {
        uint16_t summon_mask=0;
        memcpy(&summon_mask,reinterpret_cast<const uint8_t*>(cl_globals::g_GameConfig)+8,2);
        g_pad_b2 &= static_cast<uint8_t>(~(summon_mask>>8));
        g_pad_b3 &= static_cast<uint8_t>(~summon_mask);
      }

      // The optional synthetic ST09 control fixture shares the arena with
      // enemies; keep their hits from interrupting the scripted controls.
      if (synthetic_arcia) *reinterpret_cast<uint16_t*>(p0 + 0x1e08U) = 2U;
      cl_globals::g_PadInputFlagA = 0U;
      cl_globals::g_PadHoldTickCnt = 0U;
      CL_Pad_VblankUpdate();
      // The outer game loop (00419120) normally runs 00432370 after polling;
      // this direct combat fixture must do so for its ST09 and ST36 stick routes.
      if (st == 36U || st == 22U || synthetic_arcia || follow_fixture || (switchback_fixture && st == 25U)) CL_Pad_StateMachine(cl_globals::g_PadStructs);
      if (follow_fixture) {
        *reinterpret_cast<uint16_t*>(p0 + 0x1e08U) = 2U;
        uint32_t unit = 0;
        memcpy(&unit, msd + (0x00ad6160U - 0x00ad2a38U), 4);
        for (int n = 0; unit && n < 256; ++n) {
          auto* a = cl_ptr32_decode<uint8_t>(unit);
          uint16_t slot = 0; memcpy(&slot, a + 0x1ceU, 2);
          if (slot >= 0x20U && slot <= 0x2aU) *reinterpret_cast<uint16_t*>(a + 0x1e08U) = 2U;
          memcpy(&unit, a + 0x0cU, 4);
        }
      }
      if (damage_fixture && f >= 700) {
        if (f == 700) {
          *reinterpret_cast<uint16_t*>(p0 + 0x1e0cU) = damage_fixture[0] >= '2' ? 200U : 1U;
          msd[0x459] = static_cast<uint8_t>((damage_fixture[0] - '0') & 1);
        }
      } else memcpy(p0 + 0x1e0cU, &hp200, 2U);

      CL_SelectRenderCmdPtr();
      CL_ClearDrawQueuesFront();
      prompt_start.update(msd);
      CL_Combat_UpdateActive();
      if (beam_fixture) {
        beam_started |= p0[0x1df7] == 16U && p0[0x1df9] == 4U && p0[0x1d9] == 1U;
        beam_fired |= beam_started && p0[0x1df7] == 16U && p0[0x1df9] == 4U && p0[0x1d9] == 2U;
        beam_finished |= beam_fired && p0[0x1df9] == 16U;
      }
      if (switchback_fixture && st == 25U) {
        sieg_ran |= f < 10 && p0[0x1df7] == 3U;
        sieg_attacked |= f >= 10 && f <= 13 && p0[0x1df7] == 16U && p0[0x1df9] == 6U;
        sieg_jumped |= f >= 20 && f < 45 && p0[0x1df7] == 4U;
      }
      if (st == 22U) {
        story_arcia_ran |= f < 45 && p0[0x1df7] == 3U;
        story_arcia_attacked |= f >= 60 && f <= 63 && p0[0x1df7] == 16U && p0[0x1df9] == 6U;
      }
      if (arcia_behavior) {
        if (damage_fixture && damage_fixture[0] >= '4' && f >= 700 && f < 820) {
          if (p0[0x1df7] == 8U) evade_entered = true;
          if (evade_entered && p0[0x1df7] <= 3U) evade_recovered = true;
        }
        if (f >= 1000 && f < 1040 && p0[0x1df7] == 12U && msd[0x459] == 1U) form_switch = true;
        if (form_switch && f < 1040 && p0[0x1df7] == 0U) form_switch_recovered = true;
        // 0x00456032..0x00456086 enters aim and leaves it on release;
        // 0x0045643d..0x00456452 returns to idle after the exit motion.
        if (f >= 830 && f < 1050 && p0[0x1df7] == 16U && p0[0x1df9] == 2U) {
          if (p0[0x1d9] == 2U) aim_active = true;
          if (aim_active && p0[0x1d9] == 3U) aim_released = true;
        }
        if (aim_released && f < 1050 && p0[0x1df7] == 0U) aim_returned_idle = true;
        // 0x00456782 tests the motion completion byte before the
        // swing handler returns the player to idle on its next tick.
        if (f >= 60 && f < 130 && p0[0x1df7] == 16U &&
            p0[0x1df9] == 6U && p0[0x716] != 0U) swing_finished = true;
        if (swing_finished && f < 130 && p0[0x1df7] == 0U) swing_returned_idle = true;
        if (damage_fixture && damage_fixture[0] >= '2' && f >= 700 && f < 820) {
          const int16_t hp = *reinterpret_cast<const int16_t*>(p0 + 0x1e0cU);
          if (hp > 0 && hp < 200 && p0[0x1df7] == 17U && p0[0x1dfb] == 1U) nonlethal_hit = true;
          if (nonlethal_hit && hp > 0 && p0[0x1df7] <= 3U) nonlethal_recovered = true;
        }
        if (damage_fixture && f >= 700 && p0[0x1df7] == 17U &&
            *reinterpret_cast<const int16_t*>(p0 + 0x1e0cU) == 0 && p0[0x1dfb] == 7U) {
          // 0x0047a5b0 selects the death reaction clip for hit type 7.
          const uint16_t clip = *reinterpret_cast<const uint16_t*>(p0 + 0x6a4U);
          lethal_hit |= clip == 0x11eU || clip == 0x12aU;
        }
        // 0x00479c98..0x00479cf6 enters state 11 after hit 3;
        // 0x00455bd0..0x00455c03 and 0x00455b00 handle get-up.
        if (damage_fixture && damage_fixture[0] >= '6' && f >= 1000) {
          const int16_t hp = *reinterpret_cast<const int16_t*>(p0 + 0x1e0cU);
          if (hp > 0 && p0[0x1df7] == 17U && p0[0x1dfb] == 3U &&
              msd[0x459] == static_cast<uint8_t>((damage_fixture[0] - '0') & 1)) air_hit = true;
          if (air_hit && hp > 0 && p0[0x1df7] == 11U &&
              *reinterpret_cast<const uint16_t*>(p0 + 0x6a4U) == 0x11cU) knocked_down = true;
          if (knocked_down && hp > 0 && p0[0x1df7] == 10U &&
              *reinterpret_cast<const uint16_t*>(p0 + 0x6a4U) == 0x11aU) getting_up = true;
          if (getting_up && hp > 0 && p0[0x1df7] == 0U) knockdown_recovered = true;
        }
        if (p0[0x1df7] == 17U) arcia_hit = true;
        else if (arcia_hit && p0[0x1df7] <= 3U) arcia_recovered = true;
        arcia_ran |= f < 45 && p0[0x1df7] == 3U;
        arcia_attacked |= f >= 60 && f <= 63 && p0[0x1df7] == 16U && p0[0x1df9] == 6U;
        arcia_jumped |= jump_fixture && f >= 10 && f <= 13 && p0[0x1df7] == 4U;
        if (f >= 500 && f < 820) {
          const int phase = (f - 500) / 40;
          if (phase < 4 && p0[0x1df7] == 3U) transformed_run |= 1U << phase;
          if (phase >= 4 && p0[0x1df7] == 2U) transformed_walk |= 1U << (phase - 4);
        }
        transformed_attack |= f >= 830 && f <= 880 && p0[0x1df7] == 16U && p0[0x1df9] == 2U;
        if (f >= 180 && f < 820) {
          const int phase = (f - 180) / 40;
          const float* pos = reinterpret_cast<const float*>(p0 + 0x750U);
          if ((f - 180) % 40 == 0) { phase_start[0] = pos[0]; phase_start[1] = pos[2]; }
          if (pos[0] != phase_start[0] || pos[2] != phase_start[1]) arcia_displaced |= 1U << phase;
          if (phase < 4 && p0[0x1df7] == 3U) arcia_run_directions |= 1U << phase;
          if (phase >= 4 && phase < 8 && p0[0x1df7] == 2U) arcia_walk_directions |= 1U << (phase - 4);
        }
      }
      if (char_id == 0U && f >= 90) {
        if (p0[0x1df7] == 16U && p0[0x1df9] == 0U) cast_started = true;
        if (cast_started && p0[0x1df7] == 17U) {
          interrupted_cast = true;
          recovering_cast = false;
          cast_started = false;
        }
      }
      CL_Hud_Update0040efc0(p0);
      CL_Hud_Draw();
      if (char_id == 0 && f == 90) {
        int16_t soul_now=0, wait=0; uint32_t actor_trigger=0; uint16_t mask=0;
        memcpy(&soul_now,mc+0x14,2);
        memcpy(&wait,msd+(0x00ad2e94U-0x00ad2a38U),2);
        memcpy(&actor_trigger,p0+0x1e74,4);
        memcpy(&mask,reinterpret_cast<const uint8_t*>(cl_globals::g_GameConfig)+8,2);
        fprintf(stderr,"[SUMMON-FIXTURE] ST%02u unlocked=%u selected=%u legion=%u soul=%d mask=%04x actor_trig=%08x state=%u air=%u lock8d=%u wait=%d cutscene=%u input_mode=%u prevflags=%08x (checks 0047f6d0,004530d0,004533e0)\n",
                st,mc[4],mc[2],mc[6+mc[2]],soul_now,mask,actor_trigger,p0[0x1df7],p0[0x1df6],
                msd[0x00ad2e8dU-0x00ad2a38U],wait,msd[0x00ad6384U-0x00ad2a38U],msd[0x00ad63eaU-0x00ad2a38U],cl_globals::g_PadButtonsPrev);
      }
      uint32_t head = 0;
      memcpy(&head, msd + (0x00ad6160U - 0x00ad2a38U), 4);
      for (int n=0; head && n<256; ++n) {
        const uint8_t* a = cl_ptr32_decode<uint8_t>(head);
        assert(a);
        uint16_t slot = 0;
        memcpy(&slot, a+0x1ce, 2);
        if (slot >= 0x20 && slot <= 0x2a && f >= 90) {
          if (follow_fixture && f % 30 == 0) {
            float pos[3], player[3], goal[3];
            uint32_t callback, desc, header, generator, target, collision;
            uint16_t flags5c, flags68;
            memcpy(pos, a + 0x750U, 12); memcpy(player, p0 + 0x750U, 12);
            memcpy(goal, a + 0x254U, 12); memcpy(&callback, a + 0x28cU, 4);
            memcpy(&desc, a + 0x1dc8U, 4); memcpy(&header, a + 0x2b4U, 4);
            memcpy(&generator, a + 0x288U, 4); memcpy(&target, a + 0x284U, 4);
            memcpy(&collision, a + 0x1e28U, 4);
            memcpy(&flags5c, a + 0x1e5cU, 2); memcpy(&flags68, a + 0x1e68U, 2);
            const float dx = pos[0] - player[0], dz = pos[2] - player[2];
            fprintf(stderr, "[FOLLOW] id=%s frame=%d slot=%x mode=%u pstate=%u/%u state=%u/%u alg=%u cb=%08x dist=%.1f player=(%.1f,%.1f) pos=(%.1f,%.1f) goal=(%.1f,%.1f,%.1f) flags=%04x/%04x handles=%08x/%08x/%08x/%08x/%08x\n",
                    follow_fixture, f, slot, msd[0x00ad2e9bU-0x00ad2a38U], p0[0x1df7], p0[0x1df9], a[0x1df7], a[0x1df9], a[0x29b], callback,
                    sqrtf(dx*dx+dz*dz), player[0], player[2], pos[0], pos[2], goal[0], goal[1], goal[2], flags5c, flags68, desc, header, generator, target, collision);
          }
          const uint16_t state_id=static_cast<uint16_t>((a[0x1df7]<<8)|a[0x1df9]);
          // Legion species dispatch primarily through state 0x10 substate IDs.
          // Count primary OR substate transitions, never timer/position changes.
          auto entry = legion_first_state.emplace(head, state_id);
          if (!entry.second && entry.first->second != state_id) legion_changed = true;
        } else if (a != p0 && a[0x1d0] == 1U) {
          uint32_t tick0 = 0, desc_handle = 0;
          const bool has_ai = actor_has_ai(a, slot, &tick0);
          memcpy(&desc_handle, a + 0x1dc8, 4);
          const auto* actor_desc = cl_ptr32_decode<const uint8_t>(desc_handle);
          if (has_ai) enemy_seen = true;
          if (audit_activity && (f == 0 || f == 90 || f == kActivityFrames - 1)) {
            if (tick0 == 0x0043b830U) {
              uint16_t orbit_tick = 0; memcpy(&orbit_tick, a + 0x1f14, 2);
              fprintf(stderr,"[B003-FIELDS] frame=%d sequence=%u orbit_phase=%u orbit_tick=%u\n",
                      f,a[0x1f0c],a[0x1f0f],orbit_tick);
            }
            float player[3], enemy[3]; uint32_t flags198=0, flags19c=0, desc=0; int16_t boss_timer=0;
            memcpy(&boss_timer,a+0x1ef4,2);
            memcpy(player,p0+0x750,12); memcpy(enemy,a+0x750,12);
            memcpy(&flags198,a+0x198,4); memcpy(&flags19c,a+0x19c,4); memcpy(&desc,a+0x1dc8,4);
            uint32_t pc=0, wait=0; int32_t timer=0;
            CL_Gcs_GetDebugInfo(&pc,&wait,&timer);
            uint32_t alg_handle = 0, alg_entry = 0;
            memcpy(&alg_handle, a + 0x2b0, 4);
            const auto* alg_data = cl_ptr32_decode<const uint8_t>(alg_handle);
            if (alg_data) memcpy(&alg_entry, alg_data + 0x10 + static_cast<size_t>(a[0x29b]) * 4, 4);
            fprintf(stderr, "[ALG-FIXTURE] ST%02u frame=%d slot=%04x state=%u table=%s entry=%s\n",
                    st, f, slot, a[0x29b], alg_data ? "present" : "null",
                    alg_entry ? "present" : "null");
            if (st == 7U && slot == 0x14U && alg_entry) {
              const auto* script = cl_ptr32_decode<const uint8_t>(alg_entry);
              if (script) {
                int16_t clip = 0, anim_frame = 0;
                memcpy(&clip, a + 0x6a4, 2);
                memcpy(&anim_frame, a + 0x6a8, 2);
                fprintf(stderr, "[ALG-SCRIPT] frame=%d clip=%d anim_frame=%d ended=%u entry=", f, clip, anim_frame, a[0x716]);
                for (unsigned i = 0; i < 12; ++i) fprintf(stderr, "%02x%s", script[i], i == 11 ? "\n" : " ");
              }
            }
            fprintf(stderr,"[ENEMY-FIXTURE] ST%02u frame=%d slot=%04x state=%u/%u alg=%u tick0_va=%08x has_ai=%u phase1da=%u timer1ef4=%d desc=%08x flags=%08x/%08x enemy=(%.3f,%.3f,%.3f) player=(%.3f,%.3f,%.3f) rangeXZ=%.3f deltaY=%.3f cutscene=%u input_mode=%u gcs_pc=%x wait=%x timer=%d\n",
                    st,f,slot,a[0x1df7],a[0x1df9],actor_desc[3],tick0,has_ai,a[0x1da],boss_timer,desc,flags198,flags19c,
                    enemy[0],enemy[1],enemy[2],player[0],player[1],player[2],
                    hypotf(enemy[0]-player[0],enemy[2]-player[2]),enemy[1]-player[1],
                    msd[0x00ad6384U-0x00ad2a38U],msd[0x00ad63eaU-0x00ad2a38U],pc,wait,timer);
          }
          // 0043b870 dispatches B003's +1f0c sequence while primary
          // state remains zero. Sequence 0x20 calls 0043ec40, whose orbit
          // counter advances at 0043eedb (+1f14) for 256 ticks before the
          // next sequence. Observe that specific counter, not animation time.
          if (has_ai && tick0 == 0x0043b830U) {
            uint16_t orbit_tick = 0; memcpy(&orbit_tick, a + 0x1f14, 2);
            auto entry = boss_first_activity.emplace(head, BossActivity{a[0x1f0c], orbit_tick});
            const bool sequence_changed = !entry.second && entry.first->second.sequence != a[0x1f0c];
            const bool orbit_advanced = !entry.second && a[0x1f0c] == 0x20U &&
                a[0x1f0f] == 1U && orbit_tick > entry.first->second.orbit_tick;
            if (sequence_changed || orbit_advanced) {
              if (audit_activity && !enemy_left_idle)
                fprintf(stderr, "[B003-ACTIVITY] ST%02u frame=%d sequence=%u->%u orbit_tick=%u->%u primary=%u\n",
                        st, f, entry.first->second.sequence, a[0x1f0c],
                        entry.first->second.orbit_tick, orbit_tick, a[0x1df7]);
              enemy_left_idle = true;
            }
          }
          // Ordinary descriptor state 1 is idle.
          if (has_ai && a[0x1df7] > 1U) enemy_left_idle = true;
        }
        memcpy(&head, a+0x0c, 4);
      }
    }
    if (follow_fixture) return 0; // Diagnostic trace, not a follow verdict.
    assert(CL_ResolveMissCount() == misses_before);
    if (beam_fixture) {
      assert(beam_started && beam_fired && beam_finished);
      fprintf(stderr, "[ARCIA-BEAM] ST%02u form=%c passed\n", st, beam_fixture[0]);
      return 0;
    }
    if (damage_fixture) {
      if (damage_fixture[0] < '2') assert(lethal_hit);
      else if (damage_fixture[0] < '4') assert(nonlethal_hit && nonlethal_recovered);
      else if (damage_fixture[0] < '6') assert(evade_entered && evade_recovered);
      else assert(air_hit && knocked_down && getting_up && knockdown_recovered);
      fprintf(stderr, "[ARCIA-DAMAGE] ST%02u fixture=%c passed\n", st, damage_fixture[0]);
      return 0;
    }
    if (jump_fixture) {
      assert(arcia_jumped);
      fprintf(stderr, "[ARCIA-JUMP] ST%02u form=%c passed\n", st, jump_fixture[0]);
      return 0;
    }
#ifndef CL_TRACE_RUNNER
    if (st == 22U) {
      assert(story_arcia_ran && story_arcia_attacked);
      assert(swing_finished && swing_returned_idle);
      assert(aim_active && aim_released && aim_returned_idle);
      assert(form_switch && form_switch_recovered);
      // 0x005c4538 selects 0x004796a0 for Arcia state 17;
      // observe a stage hit followed by an ordinary controllable state.
      assert(arcia_hit && arcia_recovered);
    }
    if (arcia_behavior) {
      float end[3]; memcpy(end, p0 + 0x750U, sizeof(end));
      fprintf(stderr, "[ARCIA-DIRECTIONS] run=%x walk=%x displaced=%x transformed=%x/%x attack=%d\n", arcia_run_directions, arcia_walk_directions, arcia_displaced, transformed_run, transformed_walk, transformed_attack);
      msd[0x459] = saved_form;
      assert(arcia_ran && arcia_attacked);
      assert(arcia_run_directions == 15U && arcia_walk_directions == 15U && arcia_displaced == 0xffffU);
      assert(transformed_run == 15U && transformed_walk == 15U && transformed_attack);
      // Direct dispatch checks start on the current floor in synthetic ST09.
      if (synthetic_arcia) *reinterpret_cast<float*>(p0 + 0x240U) = *reinterpret_cast<const float*>(p0 + 0x754U);
      // 0x005c44a0 has 21 entries; 0x00457190 enters via 0x00457170.
      // Index 3 is the EXE return at 0x0044e2c0; 0/1/5 use 0x0047dad0.
      // The remaining entries advance phase at 0x0045601c, 0x00456573,
      // 0x0045670f, 0x0045681e, 0x00456950..0x0045705f.
      for (uint8_t form = 0; form < 2; ++form) {
        msd[0x459] = form;
        // 0x00454b50..0x00454b5d selects the form-specific byte in
        // each walk row; 0x00454e15..0x00454e20 selects the run row.
        for (uint8_t direction = 0; direction < 4; ++direction) {
          p0[0x1e5c] = static_cast<uint8_t>(direction * 64U);
          CL_Actor_SetState(p0, 2U);
          assert(p0[0x1ec7] == (form ? 48U + direction : 0U));
          assert(p0[0x1ec7] < 64U);
        }
        CL_Actor_SetState(p0, 3U);
        assert(p0[0x1ec7] == 0U);
        for (uint8_t attack = 0; attack <= 20; ++attack) {
          msd[0x459] = form;
          p0[0x1df9] = attack;
          const uint16_t previous_clip = *reinterpret_cast<const uint16_t*>(p0 + 0x6a4U);
          CL_Actor_SetState(p0, 16U);
          if (attack == 0 || attack == 1 || attack == 5) {
            assert(p0[0x1df7] != 16U);
          } else if (attack == 3) {
            assert(p0[0x1df7] == 16U && p0[0x1d9] == 0U);
            assert(*reinterpret_cast<const uint16_t*>(p0 + 0x6a4U) == previous_clip);
          } else {
            assert(p0[0x1df7] == 16U && p0[0x1d9] == 1U);
          }
          if (p0[0x1df7] == 16U) {
            // 0x0045719b..0x004571a4 assigns the combat row before dispatch.
            assert(p0[0x1ec7] == static_cast<uint8_t>(attack + 0x10U));
            assert(p0[0x1ec7] < 64U);
          }
          if (attack == 10U) {
            // 0x0045682c..0x00456880 accepts the combo input and
            // 0x00456898..0x004568ac chains it to entry 16.
            *reinterpret_cast<uint16_t*>(p0 + 0x6d8U) = 29U;
            *reinterpret_cast<uint32_t*>(p0 + 0x1e74U) = cl_globals::g_GameConfig[2] & 0xffffU;
            CL_Arcia_AttackDispatch_00457170(p0);
            assert(p0[0x1d9] == 2U && *reinterpret_cast<const uint16_t*>(p0 + 0x6a4U) == 0x20aU);
            *reinterpret_cast<uint16_t*>(p0 + 0x6a8U) = 30U;
            CL_Arcia_AttackDispatch_00457170(p0);
            assert(p0[0x1df7] == 16U && p0[0x1df9] == 16U && p0[0x1d9] == 1U);
            *reinterpret_cast<uint32_t*>(p0 + 0x1e74U) = 0U;
            // 0x00456889..0x004568d3: without a buffered input,
            // frame 50 enters recovery; its motion event returns to idle.
            p0[0x1df9] = 10U;
            CL_Actor_SetState(p0, 16U);
            *reinterpret_cast<int16_t*>(p0 + 0x6d8U) = 49;
            CL_Arcia_AttackDispatch_00457170(p0);
            assert(p0[0x1df7] == 16U && p0[0x1d9] == 1U);
            *reinterpret_cast<int16_t*>(p0 + 0x6d8U) = 50;
            CL_Arcia_AttackDispatch_00457170(p0);
            assert(p0[0x1df7] == 16U && p0[0x1d9] == 6U);
            p0[0x1ecc] = 1U;
            p0[0x716] = 0U;
            CL_Arcia_AttackDispatch_00457170(p0);
            assert(p0[0x1df7] == 16U && p0[0x1ecc] == 1U);
            p0[0x716] = 1U;
            CL_Arcia_AttackDispatch_00457170(p0);
            assert(p0[0x1df7] == 0U && p0[0x1ecc] == 0U);
            p0[0x716] = 0U;
          }
          if (attack == 18U) {
            // 0x00456f49..0x00456f5c chains entry 18 to entry 16.
            p0[0x716] = 2U;
            CL_Arcia_AttackDispatch_00457170(p0);
            assert(p0[0x1df7] == 16U && p0[0x1df9] == 16U && p0[0x1d9] == 1U);
            assert(msd[0x459] == 1U && *reinterpret_cast<const uint16_t*>(p0 + 0x6a4U) == 0x216U);
            p0[0x716] = 0U;
          }
          if (attack == 12U) {
            // 0x00456a19..0x00456a72 clamps to the floor and returns
            // to idle on motion completion when the fall check is clear.
            *reinterpret_cast<float*>(p0 + 0x240U) = *reinterpret_cast<const float*>(p0 + 0x754U);
            *reinterpret_cast<float*>(p0 + 0x1f8U) = 0.0f;
            *reinterpret_cast<float*>(p0 + 0x208U) = 0.0f;
            p0[0x716] = 1U;
            CL_Arcia_AttackDispatch_00457170(p0);
            assert(p0[0x1df7] == 0U && p0[0x1ecc] == 0U);
            p0[0x716] = 0U;
          }
          if (attack == 13U) {
            // 0x00456a98..0x00456aaa returns phase 2 to idle on the
            // motion event; a missing event leaves the attack active.
            // 0x00456aab..0x00456ae0 steps the drop while airborne
            // and enters landing state 5 only when the foot probe hits.
            const float drop_y = *reinterpret_cast<const float*>(p0 + 0x754U);
            *reinterpret_cast<float*>(p0 + 0x1f8U) = -0.5f;
            *reinterpret_cast<float*>(p0 + 0x208U) = 0.0f;
            CL_Arcia_AttackDispatch_00457170(p0);
            assert(p0[0x1df7] == 16U && p0[0x1d9] == 1U);
            assert(*reinterpret_cast<const float*>(p0 + 0x754U) == drop_y - 0.5f);
            *reinterpret_cast<float*>(p0 + 0x1f8U) = 0.0f;
            *reinterpret_cast<float*>(p0 + 0x240U) = drop_y - 100.0f;
            CL_Arcia_AttackDispatch_00457170(p0);
            assert(p0[0x1df7] == 5U);
            p0[0x1df9] = 13U;
            CL_Actor_SetState(p0, 16U);
            p0[0x1d9] = 2U;
            p0[0x716] = 0U;
            CL_Arcia_AttackDispatch_00457170(p0);
            assert(p0[0x1df7] == 16U && p0[0x1d9] == 2U);
            p0[0x716] = 1U;
            CL_Arcia_AttackDispatch_00457170(p0);
            assert(p0[0x1df7] == 0U);
            p0[0x716] = 0U;
          }
          if (attack == 14U) {
            // 0x00456b77..0x00456b9e steps velocity, and only checks
            // for landing once the vertical velocity is nonnegative.
            const float start_y = *reinterpret_cast<const float*>(p0 + 0x754U);
            *reinterpret_cast<float*>(p0 + 0x1f8U) = -0.5f;
            *reinterpret_cast<float*>(p0 + 0x208U) = 0.0f;
            CL_Arcia_AttackDispatch_00457170(p0);
            assert(p0[0x1df7] == 16U && p0[0x1d9] == 1U);
            assert(*reinterpret_cast<const float*>(p0 + 0x754U) == start_y - 0.5f);
            // 0x00456b93..0x00456ba8 enters landing state 5 once
            // descending and a foot probe reaches the floor.
            *reinterpret_cast<float*>(p0 + 0x1f8U) = 0.0f;
            *reinterpret_cast<float*>(p0 + 0x240U) = start_y - 100.0f;
            CL_Arcia_AttackDispatch_00457170(p0);
            assert(p0[0x1df7] == 5U);
          }
          if (attack == 15U) {
            // 0x00456c17..0x00456c4b: the motion event starts the
            // recovery phase, which returns to idle only above 0x28.
            p0[0x716] = 1U;
            p0[0x1ecd] = 0x28U;
            *reinterpret_cast<uint16_t*>(p0 + 0x1ec4U) = 0U;
            CL_Arcia_AttackDispatch_00457170(p0);
            assert(p0[0x1df7] == 16U && p0[0x1d9] == 2U);
            p0[0x1ecd] = 0x29U;
            *reinterpret_cast<uint16_t*>(p0 + 0x1ec4U) = 0U;
            CL_Arcia_AttackDispatch_00457170(p0);
            assert(p0[0x1df7] == 0U);
            p0[0x716] = 0U;
          }
          if (attack == 20U) {
            // 0x00457079..0x004570de starts the leap at signed frame 30.
            *reinterpret_cast<float*>(p0 + 0x240U) = *reinterpret_cast<const float*>(p0 + 0x754U);
            *reinterpret_cast<int16_t*>(p0 + 0x6d8U) = 29;
            CL_Arcia_AttackDispatch_00457170(p0);
            assert(p0[0x1df7] == 16U && p0[0x1d9] == 1U);
            *reinterpret_cast<int16_t*>(p0 + 0x6d8U) = 30;
            CL_Arcia_AttackDispatch_00457170(p0);
            assert(p0[0x1df7] == 16U && p0[0x1d9] == 2U && p0[0x1df6] == 1U);
            assert(*reinterpret_cast<const float*>(p0 + 0x208U) == 0.04761900007724762f);
            // 0x0045710e..0x0045712f selects clip 0x25a only after
            // signed frame 60 while airborne; phase 3 lands at 0x00457138.
            *reinterpret_cast<float*>(p0 + 0x1f8U) = -1.0f;
            *reinterpret_cast<float*>(p0 + 0x208U) = 0.0f;
            *reinterpret_cast<int16_t*>(p0 + 0x6d8U) = 60;
            p0[0x1ecc] = 1U;
            CL_Arcia_AttackDispatch_00457170(p0);
            assert(p0[0x1df7] == 16U && p0[0x1d9] == 2U && p0[0x1ecc] == 1U);
            *reinterpret_cast<int16_t*>(p0 + 0x6d8U) = 61;
            CL_Arcia_AttackDispatch_00457170(p0);
            assert(p0[0x1df7] == 16U && p0[0x1d9] == 3U && p0[0x1ecc] == 0U);
            assert(*reinterpret_cast<const uint16_t*>(p0 + 0x6a4U) == 0x25aU);
            *reinterpret_cast<float*>(p0 + 0x1f8U) = 0.0f;
            *reinterpret_cast<float*>(p0 + 0x240U) = *reinterpret_cast<const float*>(p0 + 0x754U) - 100.0f;
            CL_Arcia_AttackDispatch_00457170(p0);
            assert(p0[0x1df7] == 5U);
          }
          if ((attack >= 6U && attack <= 9U) || attack == 11U || attack == 17U || attack == 19U) {
            // Motion completion returns these attacks to idle at
            // 0x00456782, 0x00456957, 0x00456e49 and 0x00456fd5.
            if (attack == 17U) assert(msd[0x459] == 0U); // 0x00456e76
            p0[0x716] = 2U;
            CL_Arcia_AttackDispatch_00457170(p0);
            assert(p0[0x1df7] == 0U && p0[0x1ecc] == 0U);
            p0[0x716] = 0U;
          }
        }
        // 0x00456d3a..0x00456d74 chooses a follow-up from the stick yaw.
        static const float combo_yaw[] = {0.0f, 1.5707964f, 3.1415927f, -1.5707964f};
        static const uint8_t combo_attack[] = {19U, 18U, 20U, 18U};
        static const uint16_t combo_clip[] = {0x21cU, 0x218U, 0x21eU, 0x21aU};
        for (uint8_t direction = 0; direction < 4; ++direction) {
          msd[0x459] = form;
          p0[0x1df9] = 16U;
          CL_Actor_SetState(p0, 16U);
          p0[0x1ecc] = 0U;
          *reinterpret_cast<int16_t*>(p0 + 0x1e5cU) = 0;
          *reinterpret_cast<float*>(p0 + 0x744U) = 0.0f;
          *reinterpret_cast<float*>(p0 + 0x1e60U) = combo_yaw[direction];
          CL_Arcia_AttackDispatch_00457170(p0);
          assert(p0[0x1df7] == 16U && p0[0x1df9] == combo_attack[direction]);
          assert(*reinterpret_cast<const uint16_t*>(p0 + 0x1e1cU) == combo_clip[direction]);
        }
        // 0x00456d7b..0x00456da4 chains the attack button without a
        // stick direction to entry 17; 0x00456caf..0x00456cc7 holds
        // phase 2 until its motion event and then clears the combo latch.
        msd[0x459] = form;
        p0[0x1df9] = 16U;
        CL_Actor_SetState(p0, 16U);
        p0[0x1ecc] = 0U;
        *reinterpret_cast<int16_t*>(p0 + 0x1e5cU) = -1;
        *reinterpret_cast<uint32_t*>(p0 + 0x1e74U) = cl_globals::g_GameConfig[2] & 0xffffU;
        CL_Arcia_AttackDispatch_00457170(p0);
        assert(p0[0x1df7] == 16U && p0[0x1df9] == 17U && p0[0x1d9] == 1U);
        *reinterpret_cast<uint32_t*>(p0 + 0x1e74U) = 0U;
        p0[0x1df9] = 16U;
        CL_Actor_SetState(p0, 16U);
        p0[0x1d9] = 2U;
        p0[0x1ecc] = 1U;
        p0[0x716] = 0U;
        CL_Arcia_AttackDispatch_00457170(p0);
        assert(p0[0x1df7] == 16U && p0[0x1ecc] == 1U);
        p0[0x716] = 1U;
        CL_Arcia_AttackDispatch_00457170(p0);
        assert(p0[0x1df7] == 0U && p0[0x1ecc] == 0U);
        p0[0x716] = 0U;
        // 0x00453d30 clears the chain latch at every entry; 0x004566fb
        // sets it only for swings 6..9. 0x00453f76..0x00453fa5
        // increments those attacks, so the chain reaches 10 but not 11.
        p0[0x1df9] = 6U;
        CL_Actor_SetState(p0, 16U);
        for (uint8_t attack = 6U; attack <= 9U; ++attack) {
          assert(p0[0x1df9] == attack && p0[0x1ec9] == 1U);
          p0[0x1ec8] = 0x46U;
          *reinterpret_cast<uint16_t*>(p0 + 0x1ec4U) = 1U;
          p0[0x716] = 2U;
          *reinterpret_cast<uint32_t*>(p0 + 0x1e74U) = 0U;
          assert(CL_Player_CheckSwordHit(p0) == 1U);
          assert(p0[0x1df9] == attack + 1U && p0[0x1ec7] == attack + 0x11U);
        }
        assert(p0[0x1df9] == 10U && p0[0x1ec9] == 0U);
        p0[0x716] = 0U;
        // 0x004559a0 indexes the four 8-byte rows at 0x00592f70;
        // 0x004559f3..0x00455a1a selects a form-specific clip and submode.
        static const uint16_t evade_clips[4][2] = {{28U, 576U}, {30U, 578U}, {26U, 574U}, {32U, 580U}};
        for (uint8_t direction = 0; direction < 4; ++direction) {
          msd[0x459] = form;
          p0[0x1e1c] = direction;
          CL_Actor_SetState(p0, 8U);
          assert(*reinterpret_cast<const uint16_t*>(p0 + 0x6a4U) == evade_clips[direction][form]);
          assert(p0[0x1ec7] == static_cast<uint8_t>(52U + direction + 4U * form));
          assert(p0[0x1ec7] < 64U);
        }
        // 0x00455c10 enters the downed/death clip. At 0x00455bd0,
        // zero HP stays down; otherwise the timer leads to state 10's
        // get-up clip (0x00455b90), then 0x00455b00 returns to idle.
        using StateTick = void (CL_CDECL *)(void*);
        const uint32_t* desc = cl_ptr32_decode<const uint32_t>(
            *reinterpret_cast<const uint32_t*>(p0 + 0x1dc8U));
        const uint32_t* ticks = cl_ptr32_decode<const uint32_t>(desc[23]);
        auto down_tick = reinterpret_cast<StateTick>(cl_ptr32_decode<void>(ticks[11]));
        auto recovery_tick = reinterpret_cast<StateTick>(cl_ptr32_decode<void>(ticks[10]));
        *reinterpret_cast<uint16_t*>(p0 + 0x1e0cU) = 0U;
        CL_Actor_SetState(p0, 11U);
        assert(p0[0x1df7] == 11U && *reinterpret_cast<const uint16_t*>(p0 + 0x6a4U) == 0x11cU);
        *reinterpret_cast<uint16_t*>(p0 + 0x1e0aU) = 1U;
        down_tick(p0);
        assert(p0[0x1df7] == 11U && *reinterpret_cast<const uint16_t*>(p0 + 0x1e0aU) == 1U);
        *reinterpret_cast<uint16_t*>(p0 + 0x1e0cU) = hp200;
        down_tick(p0);
        assert(p0[0x1df7] == 10U && *reinterpret_cast<const uint16_t*>(p0 + 0x6a4U) == 0x11aU);
        p0[0x716] = 1U;
        recovery_tick(p0);
        assert(p0[0x1df7] == 0U);
      }
      msd[0x459] = saved_form;

      assert(end[0] != arcia_start[0] || end[2] != arcia_start[2]);
    }
    if (enemy_seen && !enemy_left_idle) {
      fprintf(stderr, "[ALL-STAGES] FAIL ST%02u enemies stayed idle for %d frames\n", st, kActivityFrames);
      return 1;
    }
    if (char_id == 0 && (legion_first_state.empty() || !legion_changed)) {
      fprintf(stderr, "[ALL-STAGES] FAIL ST%02u summon observed=%zu state_change=%d after %d frames\n",
              st, legion_first_state.size(), legion_changed, kActivityFrames);
      int16_t cast_timer=0, cast_clip=0;
      memcpy(&cast_timer,p0+0x1dc,2); memcpy(&cast_clip,p0+0x6a4,2);
      fprintf(stderr,"[SUMMON-CAST] state=%u substate=%u phase=%u event716=%u timer1dc=%d clip=%04x summoned=%u\n",
              p0[0x1df7],p0[0x1df9],p0[0x1da],p0[0x716],cast_timer,static_cast<uint16_t>(cast_clip),
              msd[0x00ad2e91U-0x00ad2a38U]);
      return 1;
    }
#else
    (void)enemy_seen; (void)enemy_left_idle; (void)legion_changed;
    (void)arcia_ran; (void)arcia_attacked; (void)story_arcia_ran; (void)story_arcia_attacked;
    (void)arcia_run_directions; (void)arcia_walk_directions; (void)arcia_displaced;
    (void)transformed_run; (void)transformed_walk; (void)transformed_attack;
    (void)arcia_recovered; (void)swing_returned_idle; (void)aim_returned_idle;
    (void)form_switch_recovered; (void)saved_form;
    return 0; // A trace run captures evidence; it is not an activity-test pass.
#endif
    g_pad_b2 = 0xffU;
    g_pad_b3 = 0xffU;
    g_pad_lx = 0x80U;
    g_pad_ly = 0x80U;

    // Verify descriptor 0x6c sync + bone matrix update on all active actors in linked list
    CL_Actors_SyncDesc6C();
    int actor_cnt = 0;
    int ch2_aggro_count = 0;
    uint32_t cur_h = 0U;
    memcpy(&cur_h, msd + (0x00ad6160U - 0x00ad2a38U), 4U);
    while (cur_h != 0U && actor_cnt < 256) {
      uint8_t* act = cl_ptr32_decode<uint8_t>(cur_h);
      assert(act != nullptr);
      if (st == 2U && act != p0) {
        uint32_t target = 0U, player_handle = 0U;
        memcpy(&target, act + 0x284U, 4U);
        memcpy(&player_handle, p0, 4U);
        if (target != 0U && target == player_handle) {
          ++ch2_aggro_count;
          // Exercise release and natural spatial-query reacquisition with the
          // loaded Chapter 2 ALG data, descriptors, actor cells and handles.
          const auto* desc = cl_ptr32_decode<const uint8_t>(
              *reinterpret_cast<const uint32_t*>(act + 0x1dc8U));
          const uint8_t before = p0[0x2bb];
          CL_Alg_PickNextState(act);
          memcpy(&target, act + 0x284U, 4U);
          assert(target == 0U);
          assert(p0[0x2bb] == (desc[3] != 0U && before > 0U ? before - 1U : before));
          // An existing target may have left sensing range; place Sieg in
          // range before requiring a fresh, unforced acquisition.
          float saved_player_pos[4];
          memcpy(saved_player_pos, p0 + 0x750U, sizeof(saved_player_pos));
          memcpy(p0 + 0x750U, act + 0x750U, sizeof(saved_player_pos));
          *reinterpret_cast<float*>(p0 + 0x750U) += 20.0f;
          CL_Alg_CbPickNext(act);
          memcpy(&target, act + 0x284U, 4U);
          memcpy(p0 + 0x750U, saved_player_pos, sizeof(saved_player_pos));
          assert(target == player_handle);
          assert(p0[0x2bb] == before);
        }
      }
      CL_Actor_UpdateBoneMatrices(act);
      ++actor_cnt;
      memcpy(&cur_h, act + 0x0cU, 4U);
    }

    if (st == 2U) {
      assert(ch2_aggro_count > 0);
      printf("[ALL-STAGES] ST02 aggro release/reacquire OK (enemies=%d)\n", ch2_aggro_count);
    }
    if (st == 5U) {
      auto find_b009 = [&]() -> uint8_t* {
        uint32_t eh = 0U;
        memcpy(&eh, msd + (0x00ad6160U - 0x00ad2a38U), 4U);
        int guard = 0;
        while (eh != 0U && guard < 256) {
          uint8_t* e = cl_ptr32_decode<uint8_t>(eh);
          if (!e) break;
          uint16_t slot = 0U;
          memcpy(&slot, e + 0x1ceU, 2U);
          if (slot == 0x19U) return e;
          memcpy(&eh, e + 0x0cU, 4U);
          ++guard;
        }
        return nullptr;
      };

      uint8_t* boss = find_b009();
      for (int intro_f = 0;
           intro_f < 600 && (boss == nullptr || msd[0x00ad63afU - 0x00ad2a38U] != 1U);
           ++intro_f) {
        cl_globals::g_PadInputFlagA = 0U;
        cl_globals::g_PadHoldTickCnt = 0U;
        CL_Pad_VblankUpdate();
        memcpy(p0 + 0x1e0cU, &hp200, 2U);
        CL_SelectRenderCmdPtr();
        CL_ClearDrawQueuesFront();
        prompt_start.update(msd);
        CL_Combat_UpdateActive();
        CL_Hud_Update0040efc0(p0);
        CL_Hud_Draw();
        boss = find_b009();
      }
      assert(boss != nullptr);
      assert(msd[0x00ad63afU - 0x00ad2a38U] == 1U);

      uint16_t zero_hp = 0U;
      memcpy(boss + 0x1e0cU, &zero_hp, 2U);
      CL_Actor_SetState(boss, 0x0bU);

      bool saw_boss_freed = false;
      bool saw_flag1_cleared = false;
      bool saw_crest_spawned = false;
      int clear_frames = 0;
      for (; clear_frames < 2000; ++clear_frames) {
        cl_globals::g_PadInputFlagA = 0U;
        cl_globals::g_PadHoldTickCnt = 0U;
        CL_Pad_VblankUpdate();
        memcpy(p0 + 0x1e0cU, &hp200, 2U);
        CL_SelectRenderCmdPtr();
        CL_ClearDrawQueuesFront();
        prompt_start.update(msd);
        CL_Combat_UpdateActive();
        CL_Hud_Update0040efc0(p0);
        CL_Hud_Draw();

        if (find_b009() == nullptr) saw_boss_freed = true;
        if (msd[0x00ad63afU - 0x00ad2a38U] == 0U) saw_flag1_cleared = true;
        uint32_t item_head = 0U;
        memcpy(&item_head, msd + (0x00ad6194U - 0x00ad2a38U), 4U);
        if (item_head != 0U) saw_crest_spawned = true;

        if (saw_boss_freed && saw_crest_spawned &&
            msd[0x00ad6384U - 0x00ad2a38U] == 0U &&
            msd[0x00ad63afU - 0x00ad2a38U] == 1U) {
          break;
        }
      }
      if (!saw_boss_freed || !saw_flag1_cleared || !saw_crest_spawned ||
          msd[0x00ad6384U - 0x00ad2a38U] != 0U || msd[0x00ad63afU - 0x00ad2a38U] != 1U) {
        uint32_t pc = 0, wait = 0; int32_t timer = 0;
        CL_Gcs_GetDebugInfo(&pc, &wait, &timer);
        const uint8_t* remaining = find_b009();
        fprintf(stderr, "[B009-FIXTURE] ST05 frames=%d freed=%u flag1_cleared=%u crest=%u cutscene=%u flag1=%u state=%u/%u phase=%u gcs_pc=%x wait=%x timer=%d\n",
                clear_frames,saw_boss_freed,saw_flag1_cleared,saw_crest_spawned,
                msd[0x00ad6384U - 0x00ad2a38U],msd[0x00ad63afU - 0x00ad2a38U],
                remaining ? remaining[0x1df7] : 255U,remaining ? remaining[0x1df9] : 255U,
                remaining ? remaining[0x1da] : 255U,pc,wait,timer);
      }
      assert(saw_boss_freed);
      assert(saw_flag1_cleared);
      assert(saw_crest_spawned);
      assert(msd[0x00ad6384U - 0x00ad2a38U] == 0U);
      assert(msd[0x00ad63afU - 0x00ad2a38U] == 1U);
      printf("[ALL-STAGES] ST05 B009 boss death -> GCS unblock -> Crest spawn OK (frames=%d)\n",
             clear_frames + 1);
    }
    if (switchback_fixture && st == 25U) {
      // 0x0047bd52..0x0047bd63 selects Sieg's idle clip from 0x00ad2e91,
      // independently of the actor's lock-on byte at +0x1e11.
      const uint8_t saved_form = msd[0x459U], saved_lock = p0[0x1e11U];
      for (uint8_t form = 0; form != 2; ++form) {
        msd[0x459U] = form;
        p0[0x1e11U] = static_cast<uint8_t>(1U - form);
        *reinterpret_cast<uint16_t*>(p0 + 0x6a4U) = 2U;
        CL_Actor_SetState(p0, 0U);
        assert(*reinterpret_cast<const uint16_t*>(p0 + 0x6a4U) == (form ? 0x2aU : 0U));
        // 0x0047bed0..0x0047bf00 uses the same global for both turn paths.
        for (const uint16_t prior_clip : {uint16_t(2U), uint16_t(30U)}) {
          *reinterpret_cast<uint32_t*>(p0 + 0x1e74U) = 0U;
          *reinterpret_cast<uint16_t*>(p0 + 0x6a4U) = prior_clip;
          CL_Actor_SetState(p0, 1U);
          assert(*reinterpret_cast<const uint16_t*>(p0 + 0x6a4U) == (form ? 0x22U : 0x0cU));
        }
        // 0x0047c1f2..0x0047c203 reads the player slot form, not lock-on.
        *reinterpret_cast<int16_t*>(p0 + 0x1e5cU) = 0;
        *reinterpret_cast<uint32_t*>(p0 + 0x1e6cU) = 0U;
        CL_Actor_SetState(p0, 2U);
        assert(*reinterpret_cast<const uint16_t*>(p0 + 0x6a4U) == (form ? 0x2eU : 4U));
        // 0x0047c238..0x0047c26c uses signed remainder for walk entry.
        *reinterpret_cast<int16_t*>(p0 + 0x1e5cU) = -32;
        CL_Actor_SetState(p0, 2U);
        assert(p0[0x1e0eU] == 0xffU);
        assert(p0[0x1df7U] == 0U);
        // 0x0047d632..0x0047d643 selects the lock-turn clip the same way.
        CL_Actor_SetState(p0, 12U);
        assert(*reinterpret_cast<const uint16_t*>(p0 + 0x6a4U) == (form ? 0x22U : 0x0cU));
      }
      // 0x0047bf81..0x0047bfd3 dispatches on the truncated direction byte.
      *reinterpret_cast<int16_t*>(p0 + 0x1e5cU) = 0;
      *reinterpret_cast<uint32_t*>(p0 + 0x1e6cU) = 0U;
      p0[0x1e11U] = 1U;
      CL_Actor_SetState(p0, 2U);
      *reinterpret_cast<int16_t*>(p0 + 0x1e5cU) = -32;
      *reinterpret_cast<uint32_t*>(p0 + 0x1e6cU) = 0x1000U;
      const auto* walk_desc = cl_ptr32_decode<const uint32_t>(
          *reinterpret_cast<const uint32_t*>(p0 + 0x1dc8U));
      const auto* walk_ticks = cl_ptr32_decode<const uint32_t>(walk_desc[23]);
      auto walk_tick = reinterpret_cast<void (*)(void*)>(cl_ptr32_decode<void>(walk_ticks[2]));
      walk_tick(p0);
      assert(p0[0x1e0eU] == 0xffU && p0[0x1df7U] == 2U);
      // 0x0047c8a5..0x0047c8ad keeps a queued attack while rising;
      // 0x0047c7f6..0x0047c808 dispatches it once vertical speed is nonnegative.
      CL_Actor_SetState(p0, 4U);
      p0[0x1d9U] = 1U;
      *reinterpret_cast<int16_t*>(p0 + 0x1e2U) = 1;
      *reinterpret_cast<int16_t*>(p0 + 0x1e0U) = 10;
      *reinterpret_cast<float*>(p0 + 0x1f8U) = -1.0f;
      const auto* jump_desc = cl_ptr32_decode<const uint32_t>(
          *reinterpret_cast<const uint32_t*>(p0 + 0x1dc8U));
      const auto* jump_ticks = cl_ptr32_decode<const uint32_t>(jump_desc[23]);
      using JumpTick = void (*)(void*);
      auto jump_tick = reinterpret_cast<JumpTick>(cl_ptr32_decode<void>(jump_ticks[4]));
      jump_tick(p0);
      assert(p0[0x1df7U] == 4U && *reinterpret_cast<const int16_t*>(p0 + 0x1e2U) == 1);
      *reinterpret_cast<float*>(p0 + 0x1f8U) = 1.0f;
      jump_tick(p0);
      assert(p0[0x1df7U] == 16U && p0[0x1df9U] == 20U);
      msd[0x459U] = saved_form;
      p0[0x1e11U] = saved_lock;
    }
    printf("[ALL-STAGES] ST%02u (char=%u) OK (load_steps=%d actors=%d)\n",
           static_cast<unsigned>(st), static_cast<unsigned>(char_id), load_steps, actor_cnt);
    fflush(stdout);

    CL_Stage_ClearRenderLists(2);
    CL_ActorList_Reset();
    CL_Hud_Shutdown();
    if (switchback_fixture && st == 22U) {
      // 0x00424776..0x00424789 restores the saved story character.
      mc[0] = 0U;
      mc[0x0f] = 0U;
      reinterpret_cast<int16_t*>(cl_globals::g_GameModeWork)[2] = 7;
      CL_GameMode_Stage09Dispatch();
      assert(mc[0x0e] == 0U);
    }
    if (switchback_fixture && st == 25U) {
      assert(*reinterpret_cast<const uint16_t*>(p0 + 0x1ceU) == 0U);
      assert(sieg_ran && sieg_attacked && sieg_jumped);
      const float* end = reinterpret_cast<const float*>(p0 + 0x750U);
      assert(end[0] != arcia_start[0] || end[2] != arcia_start[2]);
      fprintf(stderr, "[ARCIA-SWITCHBACK] ST22 -> ST25 restored Sieg\n");
      return 0;
    }
  }

  // Post-stage UI/Credits/Bonus smoke verification
  {
    int16_t* gm16 = reinterpret_cast<int16_t*>(cl_globals::g_GameModeWork);
    uint32_t* trig = reinterpret_cast<uint32_t*>(cl_globals::g_PadBtnTrigArr);
    CL_GameMode_ResetWork();
    gm16[1] = 2; gm16[2] = 6; gm16[3] = 5; gm16[4] = 0;
    trig[0] = 0x880U;
    CL_Stage_ResultStep();
    mc[0] = 1U;
    CL_Stage_IntermissionStep();
    mc[0] = 0U;
    CL_Stage_BonusUnlockPrompt();
    for (int f = 0; f < 10; ++f) {
      trig[0] = (f == 5) ? 0x0800U : 0U;
      CL_Stage_CreditsStep();
    }
    trig[0] = 0U;
    for (int32_t item_id = 0; item_id < 64; ++item_id) {
      CL_ItemIcon_Draw(item_id);
    }
    CL_ItemIcon_Draw(64);
    CL_ItemIcon_Draw(-1);
    CL_ItemIcon_Unload();
    printf("[ALL-STAGES] Post-stage Result/Intermission/Bonus/Credits OK!\n");
  }

  if (audit_stage) {
    printf("[ALL-STAGES] SELECTED ST%02u + ENDGAME PASSED (single-stage audit)!\n", audit_stage);
  } else {
    printf("[ALL-STAGES] ALL 39 PLAYABLE STAGES (ST01..ST39) + ENDGAME PASSED!\n");
  }
  CL_MainGameShutdown();
  if (getenv("CL_LOG_D3D_SLOTS")) {
    printf("[D3D8-SLOTS] Called IDirect3DDevice8 slots (stage=%u):\n", audit_stage);
    for (size_t s = 0; s < 100U; ++s) {
      if (g_mock_dev_slot_calls[s] > 0U) {
        printf("  slot %2zu (+0x%03zx) %-28s count=%llu\n",
               s, s * 4U, kMockDev8Names[s],
               static_cast<unsigned long long>(g_mock_dev_slot_calls[s]));
      }
    }
  }
  return 0;
}

#ifndef CL_TRACE_RUNNER
static int run_stage_with_arcia_jumps(int argc, char** argv) {
  const char* selected = getenv("CL_AUDIT_STAGE");
  if (!getenv("CL_ARCIA_BEAM_FIXTURE") && !getenv("CL_ARCIA_DAMAGE_FIXTURE") && !getenv("CL_ARCIA_SWITCHBACK_FIXTURE") && selected && (strcmp(selected, "22") == 0 ||
      (strcmp(selected, "9") == 0 && getenv("CL_ARCIA_SYNTHETIC")))) {
    const int fixture_count = strcmp(selected, "22") == 0 ? 4 : 1;
    for (int fixture = 0; fixture < fixture_count; ++fixture) {
      const int variants = fixture == 2 ? 1 : (fixture == 1 ? 8 : 2);
      for (int form = 0; form < variants; ++form) {
        fflush(nullptr);
        const pid_t child = fork();
        if (child == 0) {
          const char* name = fixture == 0 ? "CL_ARCIA_JUMP_FIXTURE" :
              (fixture == 1 ? "CL_ARCIA_DAMAGE_FIXTURE" :
               (fixture == 2 ? "CL_ARCIA_SWITCHBACK_FIXTURE" : "CL_ARCIA_BEAM_FIXTURE"));
          const char value[] = {static_cast<char>('0' + form), '\0'};
          if (setenv(name, value, 1) != 0) _exit(2);
          const int result = run_stages(argc, argv);
          fflush(nullptr);
          _exit(result);
        }
        int status = 0;
        pid_t waited;
        do { waited = child > 0 ? waitpid(child, &status, 0) : -1; } while (waited < 0 && errno == EINTR);
        if (waited < 0 || !WIFEXITED(status) || WEXITSTATUS(status) != 0) return 1;
      }
    }
  }
  return run_stages(argc, argv);
}
#endif

int main(int argc, char** argv) {
#ifdef CL_TRACE_RUNNER
  return run_stages(argc, argv);
#else
  if (getenv("CL_AUDIT_STAGE")) return run_stage_with_arcia_jumps(argc, argv);

  // Keep strict assertions/abort semantics in each stage. A failed child cannot
  // prevent the other 38 stages from running or contaminate their global state.
  int results[39]{};
  unsigned failures = 0;
  for (unsigned stage = 1; stage <= 39; ++stage) {
    fflush(nullptr);
    const pid_t child = fork();
    if (child == 0) {
      char selected[4];
      snprintf(selected, sizeof(selected), "%u", stage);
      if (setenv("CL_AUDIT_STAGE", selected, 1) != 0) _exit(2);
      const int result = run_stage_with_arcia_jumps(argc, argv);
      fflush(nullptr);
      _exit(result);
    }
    int status = 0;
    pid_t waited = -1;
    if (child > 0) {
      do { waited = waitpid(child, &status, 0); } while (waited < 0 && errno == EINTR);
    }
    const int result = waited < 0 ? 2 :
        (WIFEXITED(status) ? WEXITSTATUS(status) : 128 + WTERMSIG(status));
    results[stage - 1] = result;
    if (result) ++failures;
    fprintf(stderr, "[ALL-STAGES] RESULT ST%02u %s (exit=%d)\n",
            stage, result ? "FAIL" : "PASS", result);
  }
  printf("[ALL-STAGES] SUMMARY (each stage includes endgame smoke checks)\n");
  printf("Stage  Result  Exit\n");
  for (unsigned stage = 1; stage <= 39; ++stage) {
    printf("ST%02u   %-4s    %d\n", stage,
           results[stage - 1] ? "FAIL" : "PASS", results[stage - 1]);
  }
  printf("[ALL-STAGES] %u/39 passed; %u/39 failed\n", 39 - failures, failures);
  return failures ? 1 : 0;
#endif
}
