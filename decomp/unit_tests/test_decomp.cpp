#include "cl_types.h"
#include "cl_globals.h"
#include "cl_platform.h"
#include "../platform/vita/vita_pad_map.h"
#include "../platform/vita/cl_trainer.h"
#include "../platform/vita/d3d8_shim.h"
#include "../../src/renderer/cl_shaders.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <vector>

namespace cl_globals { extern uint8_t g_ShadowAuraAndQueue_00a80df8[0x518]; }

namespace cl_decomp {
extern "C" int32_t  CL_CDECL CL_GetD3DFormatBitDepth(int32_t d3d_format);
extern "C" void     CL_CDECL CL_ResetStartupError(uintptr_t hwnd);
extern "C" uint8_t  CL_CDECL CL_AcquireSingleInstanceMutex(const char* name);
extern "C" void     CL_CDECL CL_ReleaseSingleInstanceMutex(void);
extern "C" uint32_t CL_CDECL CL_TimerStub(void);
extern "C" uint32_t CL_CDECL CL_SaveCheckStub(void);
extern "C" void     CL_CDECL CL_CopyLabelById(char* dst, int32_t id);
extern "C" int32_t  CL_CDECL CL_Bgm_PrepareStage(int32_t stage_id, int32_t flag);
extern "C" int32_t  CL_CDECL CL_Bgm_StartStage(int32_t stage_id, int32_t flag);
extern "C" void     CL_CDECL CL_Bgm_SwitchCalmBattle(int32_t dir);
extern "C" int32_t  CL_CDECL CL_Bgm_PlayTrack(int32_t track_id);
extern "C" int32_t  CL_CDECL CL_Bgm_Stop(void);
extern "C" uint8_t  CL_CDECL CL_Bgm_TrackHasAlt(int32_t track_id);
extern "C" int32_t  CL_CDECL CL_Bgm_CalcScaledVol(int32_t vol);
extern "C" int32_t  CL_CDECL CL_Bgm_SetStreamVol(int32_t stream_idx, int32_t vol);
extern "C" void     CL_CDECL CL_Bgm_TestMixSamples(int32_t*, int32_t*, int32_t*, uint32_t*, uint32_t*, uint32_t*);
extern "C" float    CL_CDECL CL_Bgm_TestGetGain(int32_t slot);
extern "C" const void*     CL_CDECL CL_Sound_FindAnimCueTable(uint32_t actor_id, uint32_t motion_id);
extern "C" const uint16_t* CL_CDECL CL_Sound_GetAnimSeTable(uint32_t actor_id);
extern "C" uint32_t CL_CDECL CL_Movie_HasPlayableMask(uint32_t seq_id);
extern "C" uint32_t CL_CDECL CL_Movie_GetSeqMask(uint32_t seq_id);
extern "C" const char* CL_CDECL CL_Movie_GetClipPath(int32_t clip_idx);
extern "C" void     CL_CDECL CL_Title_StopMovie(void);
extern "C" int32_t  CL_CDECL CL_Title_Movie_Tick(int32_t state);
extern "C" uint8_t  CL_CDECL CL_Movie_TryPlaySequenceStep(uint8_t seq_id, uint32_t trig_buttons);
extern "C" void     CL_CDECL CL_GameMode_Tick(void);
extern "C" void     CL_CDECL CL_CaptureOrDrawTransitionQuad(void);
extern "C" void     CL_CDECL CL_Fade_VblankStep(void);
extern "C" void     CL_CDECL CL_GameMode_ResetWork(void);
extern "C" void     CL_CDECL CL_StageFlow_EnterCombat(uint8_t stage_id);
extern "C" void     CL_CDECL CL_Combat_InitArenaState(void);
extern "C" uint32_t CL_CDECL CL_Combat_LoadPhaseStep(void);

extern "C" uint32_t CL_CDECL CL_GetFileSize(const char* path);
extern "C" uint32_t CL_CDECL CL_ReadEntireFile(const char* path, void* dst_buf);
extern "C" uint8_t  CL_CDECL CL_ValidateStaticBufferFit(uintptr_t dst_addr, uint32_t size);
extern "C" int32_t  CL_CDECL CL_QueryCleanBoot(void);
extern "C" uint32_t CL_CDECL CL_MainFw_GetWindowed(void);
extern "C" int32_t  CL_CDECL CL_MainFw_GetBackBufferBitDepth(void);
extern "C" void     CL_CDECL CL_ShowCursorOnce(void);
extern "C" uint32_t CL_CDECL CL_Cpc_ReleaseSlotModels(int16_t slot_id);
extern "C" uint32_t CL_CDECL CL_StageGrid_ReleaseAll(void);
extern "C" void*    CL_CDECL CL_VfsPool_Alloc(uint32_t size, int32_t list_idx);
extern "C" void     CL_CDECL CL_VfsSlot_ResetAll(void);
extern "C" void*    CL_CDECL CL_TexCache_FindOrCreateMem(
    const void* mem_ptr, uint32_t mem_size,
    uint32_t tag0, uint32_t tag1, uint32_t flags, uint32_t mip_param);
extern "C" void     CL_CDECL CL_TexCache_ReleaseByHandle(void* tex_handle, int32_t dec_count);
extern "C" uint32_t CL_CDECL CL_SceneObj_AllocTyped(
    void** out_obj, void* arg, uint32_t kind, uint32_t elem_size, uint32_t elem_count);
extern "C" void     CL_CDECL CL_SceneObj_FreeTyped(uint32_t* slot32, uint32_t type_id, int32_t count);

extern "C" float    CL_STDCALL DXUtil_Timer(int32_t command);
extern "C" void     CL_THISCALL MT_MAIN_FRAMEWORK_ResetFlags(void* self);
extern "C" int32_t  CL_THISCALL CL_SceneWrapper_End(void* self);
extern "C" int32_t  CL_THISCALL MT_MAIN_FRAMEWORK_FrameMove(void* self);
extern "C" int32_t  CL_THISCALL MT_MAIN_FRAMEWORK_Render(void* self);
extern "C" int32_t  CL_THISCALL CD3DApplication_Render3DEnvironment(void* self);
extern "C" uint32_t CL_CDECL CL_LoadConfigTxt(void);
extern "C" void     CL_CDECL CL_ApplyInputBindings(const void* conf_buf);
extern "C" uint8_t  CL_CDECL CL_WriteUDConf2File(const char* path, const void* conf_buf, uint8_t is_gamepad, uint32_t dev_type);
extern "C" uint8_t  CL_CDECL CL_ReadUDConf2File(const char* path, void* conf_buf, uint8_t* out_gamepad, int32_t* out_dev_type);
extern "C" void     CL_CDECL CL_PauseGameLoop(void);
extern "C" void     CL_CDECL CL_ResumeGameLoop(void);
extern "C" void     CL_CDECL CL_MainGameTick(void);

extern "C" void*    CL_THISCALL CL_InputMgr_Ctor(void* self);
extern "C" void     CL_THISCALL CL_InputMgr_Dtor(void* self);
extern "C" uint8_t  CL_THISCALL CL_InputMgr_Init(void* self, uint32_t hwnd, uint32_t flags, const char* map_name);
extern "C" void     CL_CDECL CL_PadSys_Init(void);
extern "C" int32_t  CL_CDECL CL_Pad_CalcStickAngle(int32_t port, int32_t stick_idx);
extern "C" void     CL_CDECL CL_Pad_BuildPacket(uint32_t port, uint32_t slot, uint8_t* out_pkt);
extern "C" int32_t  CL_CDECL CL_Pad_StateMachine(void* pad_ptr);
extern "C" uint32_t CL_CDECL CL_MainGameInit(void);
extern "C" void     CL_CDECL CL_MainGameShutdown(void);
extern "C" int32_t  CL_THISCALL CD3DApplication_Create(void* self, void* hInstance);
extern "C" void     CL_CDECL CL_Task_Yield(int16_t delay_frames);
extern "C" void     CL_CDECL CL_Task_StartSlot(int32_t slot_idx, uintptr_t tick_fn, uintptr_t enter_fn, uintptr_t exit_fn);
extern "C" void     CL_CDECL CL_TaskSys_DispatchReady(void);
extern "C" void     CL_CDECL CL_TaskSys_TickTimers(void);
extern "C" int32_t  CL_STDCALL CL_WinMain(void* hInstance, void* hPrevInstance, char* lpCmdLine, int32_t nCmdShow);

// M2.1 VFS Pool & D3D8 2D / TexCache
extern "C" void     CL_CDECL CL_VfsSlot_ResetAll(void);
extern "C" void     CL_CDECL CL_VfsPool_InitAll(void);
extern "C" void*    CL_CDECL CL_VfsPool_Alloc(uint32_t size, int32_t list_idx);
extern "C" float    CL_CDECL CL_Sound_VolToFloat(int32_t vol);
extern "C" float    CL_CDECL CL_Sound_PanToFloat(int32_t pan);
extern "C" void     CL_CDECL CL_Sound_ResetGroupState(void);
extern "C" int32_t  CL_CDECL CL_Sound_SetGroupVol(uint8_t group, uint16_t vol);
extern "C" float    CL_CDECL CL_Sound_GroupVolToFloat(int32_t group);
extern "C" uint64_t CL_CDECL CL_Sound_StageAmMask(uint32_t stage_id);
extern "C" int32_t  CL_CDECL CL_Sound_ActorSlotToTableIdx(int32_t slot_id);
extern "C" uint32_t CL_CDECL CL_Bgm_StageHasAltTrack(uint32_t stage_id, int32_t flag);
extern "C" void     CL_CDECL CL_Sound_LoadStageBanks(int32_t char_id, int32_t stage_id);
extern "C" uint32_t CL_CDECL CL_Fx_DrawGridMeshAlpha0048bcc0(
    uint32_t unused_p1, const float* mat, const float* pos_verts, const int32_t* uv_verts,
    const int32_t* col_verts, const int32_t* alpha_ptr, int32_t rows, int32_t cols, int32_t wrap);
extern "C" uint32_t CL_CDECL CL_Fade_TickOption(uint32_t arg, uint8_t cond, int32_t opt_idx);
extern "C" uint32_t CL_CDECL CL_Title_NoticeFadeStep(int32_t delay_param);
extern "C" void     CL_CDECL CL_GameMode_TryMovieOrAdvance(uint8_t movie_id, int32_t reinit_gs);
extern "C" uint32_t CL_CDECL CL_VfsGetFileSize(const char* path);
extern "C" void     CL_CDECL CL_Sound_PlaySe(int32_t se_id, int32_t vol, int32_t pan, int32_t prio);
extern "C" void     CL_CDECL CL_Sound_PlayActorCatSe(uint32_t cat, int32_t idx, const float* pos, void* actor_obj);
extern "C" void     CL_CDECL CL_Sound_TestGetStats(uint32_t* out_loaded_banks, uint32_t* out_play_count,
                                               int32_t* out_last_se_id, int32_t* out_last_wave_samples);
extern "C" void     CL_CDECL CL_VfsPool_FreeList(int32_t list_idx);
extern "C" void     CL_CDECL CL_VfsPool_Free(void* ptr, int32_t list_idx);
extern "C" float    CL_CDECL CL_ConvertDepthIndexToZ(int32_t z_idx);
extern "C" int32_t  CL_CDECL CL_D3D_CalcPrimCount(uint32_t prim_type, int32_t vert_count);
extern "C" void     CL_CDECL CL_Path_BasenameInPlace(char* path);
extern "C" uint32_t CL_CDECL CL_Cpc_LoadSlot(int16_t slot_id);
extern "C" void     CL_CDECL CL_Path_ReplaceTm2WithTga(char* path);
extern "C" uintptr_t CL_CDECL CL_2DTex_LoadFile(const char* path, uint32_t flags);
extern "C" void      CL_CDECL CL_2DTex_FreeHandle(uintptr_t tex_handle);
extern "C" uint32_t  CL_CDECL CL_2DTex_GetSize(uintptr_t tex_handle, int32_t* out_wh);
extern "C" uint32_t  CL_CDECL CL_Rand16(void);
extern "C" uint32_t  CL_CDECL CL_Iht_FormatPath(int32_t iht_id);
extern "C" void      CL_CDECL CL_Save_UpdateChecksum(void);
extern "C" bool      CL_CDECL CL_Save_VerifyChecksum(void);
extern "C" uint64_t  CL_CDECL CL_Stage_EvalFloor(float* floor_out, const float* pos);
extern "C" void      CL_CDECL CL_NewGame_InitSaveParams(uint8_t char_id);
extern "C" uint32_t  CL_CDECL CL_Fx_GetActiveCount(void);
extern "C" uint32_t  CL_CDECL CL_Fx_GetDrawCount(void);
extern "C" void      CL_CDECL CL_Fx_CreateSoulCrest(void* actor_obj);
extern "C" void      CL_CDECL CL_Fx_DispatchHitSpark(const float* pos4, const float* dir4, void* actor_obj, uint32_t flags);
extern "C" void      CL_CDECL CL_Fx_SpawnLandDust(const float* pos4);
extern "C" void      CL_CDECL CL_Fx_SpawnShockwave(const float* pos4);
extern "C" void      CL_CDECL CL_SoulOrb_Spawn(const float* pos4, const float* dir4, int32_t kind);
extern "C" void      CL_CDECL CL_Fx_HermiteEval(float* out4, const float* p0, const float* d0,
                                                const float* p1, const float* d1, float t);
extern "C" int32_t   CL_CDECL CL_Hud_ApproachI32(int32_t cur, int32_t target, int32_t step);
extern "C" uint8_t   CL_CDECL CL_Hud_IsStageClear(void);
extern "C" void      CL_CDECL CL_Camera_UpdateFollow(void);
extern "C" void      CL_CDECL CL_Hud_ClearAnimSlot(uint8_t* slot3);
extern "C" void      CL_CDECL CL_Hud_SetAnimPreset(uint8_t* slot3, int32_t idx);
extern "C" void      CL_CDECL CL_Hud_TickAnimSlot(uint8_t* slot3);
extern "C" void      CL_CDECL CL_Hud_LoadStageCockpitAndMinimap0040ee10(void);
extern "C" void      CL_CDECL CL_Hud_Shutdown(void);
extern "C" void      CL_CDECL CL_Hud_Update0040efc0(void* player0);
extern "C" void      CL_CDECL CL_Minimap_ComputeBounds00414440(void* mm_v);
extern "C" void      CL_CDECL CL_Minimap_DrawAllActors(void* mm_v, const void* player0);
extern "C" void      CL_CDECL CL_Gcs_PostEvent(uint32_t event_id);
extern "C" void      CL_CDECL CL_Player_EnsureActorDescs(void);
extern "C" void      CL_CDECL CL_Enemy_EnsureActorDescs(void);
extern "C" void      CL_CDECL CL_Unk004a9290(void* obj);
extern "C" uint32_t  CL_CDECL CL_Player_UpdateDashAndCharge(void* actor_obj);
extern "C" uint32_t  CL_CDECL CL_Player_CheckMoveTransition(void* actor_obj);
extern "C" void      CL_CDECL CL_Stage_SelectSlot(int32_t slot_idx);
extern "C" void      CL_CDECL CL_Stage_ResetTileVisibility(void);
extern "C" uint32_t  CL_CDECL CL_AllocStaticArena(void);
extern "C" void      CL_CDECL CL_FreeStaticArena(void);
extern "C" void      CL_CDECL CL_Engine_BootSubsystems(void);
extern "C" void      CL_CDECL CL_Combat_CheckExitOrRetry(void);
extern "C" void      CL_CDECL CL_ActorList_Reset(void);
extern "C" void*     CL_CDECL CL_Enemy_Spawn(void* spawner, int32_t team, const void* ent16);
extern "C" void      CL_CDECL CL_Actor_SetState(void* actor, uint8_t state);
extern "C" void      CL_CDECL CL_Enemy_State17_HitTick(void* actor);
extern "C" void*     CL_CDECL CL_Legion_GetActorDesc(uint16_t slot_id);
extern "C" uint32_t  CL_CDECL CL_Legion_OnDamageDrainSp00478ca0(void* actor);
extern "C" uint32_t  CL_CDECL CL_Combat_ApplyDamageHit(void* target, void* attacker, const uint8_t* hit_info);
extern "C" uint32_t  CL_CDECL CL_Combat_ResolveHitAndTrigger(void* actor);
extern "C" uint32_t  CL_CDECL CL_Enemy_TickSlotCallback(void* actor);
extern "C" void      CL_CDECL CL_Save_UpdateSlotChecksum(int32_t slot);
extern "C" uint8_t   CL_CDECL CL_Save_VerifySlotChecksum(int32_t slot);
extern "C" void      CL_CDECL CL_Save_PackQuickContinue(void);
extern "C" void      CL_CDECL CL_Save_PackSlot(void);
extern "C" void      CL_CDECL CL_Save_UnpackSlot(void);
extern "C" void      CL_CDECL CL_Save_PackProgressSys(void);
extern "C" void      CL_CDECL CL_Result_DrawText(void);
extern "C" void      CL_CDECL CL_Stage_PlotStep(int32_t plot_id);
extern "C" void      CL_CDECL CL_Stage_IntermissionStep(void);
extern "C" void      CL_CDECL CL_Stage_ResultStep(void);
extern "C" void      CL_CDECL CL_Stage_UnlockCardStep(int32_t card_id);
extern "C" void      CL_CDECL CL_Combat_PauseTick(void);
extern "C" void      CL_CDECL CL_Combat_GameOverTick(void);
extern "C" int32_t   CL_CDECL CL_Option_Tick(void);
extern "C" void      CL_CDECL CL_WaveSpawner_InitPool(void);
extern "C" void*     CL_CDECL CL_WaveSpawner_Alloc(void);
extern "C" void      CL_CDECL CL_WaveSpawner_ReleaseSlot(void* spawner);
extern "C" void      CL_CDECL CL_WaveSpawner_ClearForceKill(uint8_t* sp);
extern "C" void      CL_CDECL CL_Squad_AttachActor(void* squad_ptr, void* actor_obj);
extern "C" void      CL_CDECL CL_Spawner_UnlinkEnemy(void* actor);

void* cl_plat_create_mutex(const char* name, bool* out_already_exists) {
  (void)name;
  if (out_already_exists) *out_already_exists = false;
  return reinterpret_cast<void*>(static_cast<uintptr_t>(0x1234));
}
void cl_plat_close_handle(void* handle) { (void)handle; }
int cl_plat_message_box(void*, const char*, const char*, uint32_t) { return 1; }
uint32_t cl_plat_get_ticks_ms(void) { return 0; }
void cl_plat_log(const char*, ...) {}
static uint32_t g_test_crt_rand_seed = 1U;
void cl_plat_crt_srand(uint32_t seed) { g_test_crt_rand_seed = seed; }
int32_t cl_plat_crt_rand(void) {
  g_test_crt_rand_seed = g_test_crt_rand_seed * 0x343fdU + 0x269ec3U;
  return static_cast<int32_t>((g_test_crt_rand_seed >> 16U) & 0x7fffU);
}
static int64_t g_fake_perf_counter = 1000000;
bool cl_plat_query_perf_freq(int64_t* f) { if (f) *f = 1000000; return true; }
bool cl_plat_query_perf_counter(int64_t* c) { if (c) *c = g_fake_perf_counter; return true; }

static bool g_mock_tex_enable = false;
static bool g_strict_real_tex_verify = false;
static const char* g_mock_udsys_path = nullptr;
static bool g_mock_cldip_enable = false;
static bool g_bug31_pad_override = false;
static uint8_t g_bug31_pkt3 = 0xffU;

void* cl_plat_file_open_read(const char* path) {
  if (!path) return nullptr;
  if (g_mock_udsys_path && strstr(path, "CL_UDSYS.DAT") != nullptr) {
    return reinterpret_cast<void*>(fopen(g_mock_udsys_path, "rb"));
  }
  if (g_mock_cldip_enable && strcmp(path, "CLDIP.DAT") == 0) {
    FILE* cf = fopen("../Chaos_Legion_(ran setup)/CLDIP.DAT", "rb");
    if (!cf) cf = fopen("Chaos_Legion_(ran setup)/CLDIP.DAT", "rb");
    if (cf) return reinterpret_cast<void*>(cf);
  }
  FILE* f = fopen(path, "rb");
  if (!f && strchr(path, '\\')) {
    char norm[512];
    snprintf(norm, sizeof(norm), "../Chaos_Legion_(ran setup)/%s", path);
    for (char* q = norm; *q; ++q) {
      if (*q == '\\') *q = '/';
    }
    f = fopen(norm, "rb");
    if (!f) {
      const char* prefix = "../Chaos_Legion_(ran setup)/";
      f = fopen(norm + strlen(prefix), "rb");
    }
  }
  if (!f && g_mock_tex_enable && !g_strict_real_tex_verify) {
    f = fopen("/tmp/cl_test_tex.tga", "rb");
  }
  return reinterpret_cast<void*>(f);
}
void* cl_plat_file_open_write(const char* path) {
  return path ? reinterpret_cast<void*>(fopen(path, "wb")) : nullptr;
}
void* cl_plat_file_open_mode(const char* path, uint32_t access, uint32_t creation) {
  if (!path) return reinterpret_cast<void*>(static_cast<uintptr_t>(-1));
  const char* mode = "rb";
  if ((access & 0x40000000U) != 0) {
    mode = (creation == 1) ? "w+b" : "r+b";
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
int32_t cl_plat_show_cursor(bool) { return 1; }
int32_t cl_plat_get_system_metrics(int32_t index) { return index == 0x33 ? 0 : 960; }
void cl_plat_post_quit_message(void*, int32_t) {}
void cl_plat_pad_poll(int32_t port, int32_t slot, uint8_t* out_pkt32) {
  (void)slot;
  if (port == 0 && out_pkt32) {
    if (g_bug31_pad_override) {
      out_pkt32[0] = 0x00U;
      out_pkt32[1] = 0x74U;
      out_pkt32[2] = 0xffU;
      out_pkt32[3] = g_bug31_pkt3;
      out_pkt32[4] = 0x80U;
      out_pkt32[5] = 0x80U;
      out_pkt32[6] = 0x80U;
      out_pkt32[7] = 0x80U;
      return;
    }
    out_pkt32[3] &= 0xbf; // Cross pressed
    out_pkt32[6] = 0xff;  // Left stick full right
  }
}
extern "C" void     CL_CDECL CL_Font_Load(int32_t font_id);
extern "C" void     CL_CDECL CL_Font_ReleaseAll(void);
extern "C" void     CL_CDECL CL_TitlePic_LoadAll(void);
extern "C" void     CL_CDECL CL_TitlePic_FreeAll(void);
extern "C" void     CL_CDECL CL_Title_ShowMenu(void);
extern "C" uint32_t CL_CDECL CL_Title_IsMenuVisible(void);
extern "C" void     CL_CDECL CL_Title_DrawMenu(void);
extern "C" void     CL_CDECL CL_Title_DrawSprites(void);
extern "C" void     CL_CDECL CL_Hud_Draw(void);
extern "C" void     CL_CDECL CL_Title_NoticeInit(void);
extern "C" void     CL_CDECL CL_Title_MenuState(void);
extern "C" uint32_t CL_CDECL CL_Pad_VblankUpdate(void);
extern "C" void     CL_CDECL CL_List_Append(uint32_t* head32, void* node);
extern "C" void     CL_CDECL CL_GameMode_ResetWork(void);
extern "C" void     CL_CDECL CL_GameMode_SetupMissionVars(void);
extern "C" void     CL_CDECL CL_GameConfig_InitDefaults(void);
extern "C" void     CL_CDECL CL_DisplayConfig_SetDefaults(void);
extern "C" int32_t  CL_CDECL CL_Unk00404f30(const void* obj);
extern "C" void     CL_CDECL CL_ShadowQueue_RenderAndClear(void);
extern "C" void     CL_CDECL CL_Player_DrawWeaponAura_00432e40(void* actor_v, int32_t bone_idx, int32_t slot_idx, int32_t mat_idx, int32_t pass_mode);
extern "C" void     CL_CDECL CL_Combat_InitArenaState(void);
extern "C" void     CL_CDECL CL_Combat_UpdateActive(void);
extern "C" void     CL_CDECL CL_Combat_RunTick(void);
extern "C" void     CL_CDECL CL_List_Unlink(void* node);
extern "C" void     CL_CDECL CL_Vec3_Copy(uint32_t* dst, const uint32_t* src);
extern "C" int32_t  CL_CDECL CL_Cpc_FindBoneById(const void* model_ptr, int32_t bone_id, int32_t start_idx);
extern "C" uint32_t CL_CDECL CL_Cpc_InitFromMem(void** out_ptr, void* cpc_buf);
extern "C" uint32_t CL_CDECL CL_Cpc_InitAltFromMem(void** out_ptr, void* cpc_buf);
extern "C" void     CL_CDECL CL_Stage_SelectSlot(int32_t slot_idx);
extern "C" void     CL_CDECL CL_Stage_ResetWork(void);
extern "C" uintptr_t* CL_CDECL CL_Stage_UnpackTileHeader(int32_t tile_id);
extern "C" uint32_t CL_CDECL CL_Stage_SetupTileSlot(void* tile_ptr, int32_t tile_id);
extern "C" float*   CL_STDCALL CL_Mat4_Mul(float* out, const float* a, const float* b);
extern "C" void     CL_CDECL CL_Mat4_MulRev(float* out, const float* a, const float* b);
extern "C" float*   CL_STDCALL CL_Vec3_TransformCoord(float* out, const float* v, const float* m);
extern "C" void     CL_CDECL CL_Vec3_TransformPoint4x3(float* out, const float* m, const float* v);
extern "C" void     CL_CDECL CL_Mat4_InvRigid(float* out, const float* m);
extern "C" int32_t  CL_CDECL CL_SceneMeshObj_BuildBonePalette(const void* mesh_obj, uint32_t* out_palette_ptr32);
extern "C" void     CL_CDECL CL_SceneMeshObj_Render(void* mesh_obj);
extern "C" void*    CL_CDECL CL_Cpc_GetSlot(int32_t slot_id);
extern "C" float*   CL_STDCALL CL_Mat4_RotX(float* out, float angle);
extern "C" float*   CL_STDCALL CL_Mat4_RotY(float* out, float angle);
extern "C" float*   CL_STDCALL CL_Mat4_RotZ(float* out, float angle);
extern "C" void     CL_CDECL CL_Mat4_FromEulerYXZ(float* out, const float* euler_xyz);
extern "C" uint8_t  CL_CDECL CL_Stage_LoadGcsAndInit(int32_t stage_idx);
extern "C" void     CL_CDECL CL_Stage_ApplyGcsLightingFromBuf(const uint8_t* gcs_buf, uint32_t gcs_size);
extern "C" uint32_t CL_CDECL CL_Stage_LoadAndInitBounds(int32_t stage_idx);
extern "C" void     CL_CDECL CL_Pac_Relocate(void* pac_buf);
extern "C" float*   CL_CDECL CL_Mat4_Transpose(float* out, const float* in);
extern "C" void     CL_CDECL CL_Vec3_Cross(float* out, const float* a, const float* b);
extern "C" float*   CL_CDECL CL_Vec3_Normalize(float* out, const float* in);
extern "C" void     CL_CDECL CL_Mat4_LookAtDir(float* out, const float* dir, const float* up);
extern "C" void     CL_CDECL CL_SceneNode_Init(void* node_ptr, void* parent_ptr);
extern "C" void     CL_CDECL CL_SceneNode_Attach(void* node_ptr, void* parent_ptr);
extern "C" void     CL_CDECL CL_SceneNode_Unlink(void* node_ptr);
extern "C" uint32_t CL_CDECL CL_SceneModel_AddRefLink(void* model_ptr, void* target_ptr, uint32_t kind);
extern "C" void     CL_CDECL CL_Material_FormatTexAnimName(void* mat_ptr, int32_t frame_offset);
extern "C" uint32_t CL_CDECL CL_Material_Alloc(void** out_mat, void* owner_ptr);
extern "C" uint32_t CL_CDECL CL_MeshGroup_BuildFromTemplate(void* dst_obj, const void* tmpl_obj);
extern "C" uint32_t CL_CDECL CL_SceneModel_AllocTemplate(void** out_obj, void* cpc_buf);
extern "C" uint32_t CL_CDECL CL_SceneObj_AllocTyped(void** out_obj, void* arg, uint32_t kind, uint32_t elem_size, uint32_t elem_count);
extern "C" void     CL_CDECL CL_StageTile_InitTileMesh(void* obj_ptr, void* mesh_ptr, int32_t col, int32_t row);
extern "C" uint32_t CL_CDECL CL_Stage_LoadPacMeshes(void* stage_ptr, int32_t stage_idx);
extern "C" uint32_t CL_CDECL CL_Legion_GetModelSlotById(int32_t id);
extern "C" void     CL_CDECL CL_AnimCurve_HermiteBasis(float t, float* h00, float* h01, float* h10, float* h11);
extern "C" float    CL_CDECL CL_AnimCurve_EvalFloat(void* curve_ptr, float time);
extern "C" float    CL_CDECL CL_AnimCurve_EvalIntTime(void* curve_ptr, int32_t time_i);
extern "C" void     CL_CDECL CL_Scene_RenderModel(void* scene_model);
extern "C" void     CL_CDECL CL_Scene_ClearRenderFlags(void* scene_model);
extern "C" int32_t  CL_CDECL CL_Cpc_BuildSkeletonNodes(uint32_t* bone_ptr32_arr, const void* skel_hdr);
extern "C" void     CL_CDECL CL_Skeleton_ResetAll(uint32_t* skel_block);
extern "C" uint32_t CL_CDECL CL_Cpc_SetMotionAndEval(void* actor_obj, uint32_t motion_id);
extern "C" void     CL_CDECL CL_Cpc_AdvanceMotionBlend(void* actor_obj);
extern "C" void     CL_CDECL CL_Actor_UpdateBoneMatrices(void* actor_obj);
extern "C" void     CL_CDECL CL_Cloth_Init(void* actor_obj);
extern "C" void     CL_CDECL CL_Cloth_Step(void* actor_obj);
extern "C" uint32_t CL_CDECL CL_Cloth_RenderWrap(void* actor_tex_obj);
extern "C" void     CL_CDECL CL_Mat4_Identity(float* out);
extern "C" void     CL_CDECL CL_Mat4_ApplyEulerYXZ(float* out, const float* in, const float* euler_xyz);
extern "C" uint32_t CL_CDECL CL_D3D_SubmitVertices(uint32_t prim_type, uint32_t fvf_mode, const void* verts, int32_t count);
extern "C" uint32_t CL_CDECL CL_D3D_SetVertexShader(uint32_t shader_handle);
extern "C" void     CL_CDECL CL_D3D_ApplyStageClampModes(const void* mat_ent, uint32_t stage);
extern "C" uint32_t CL_CDECL CL_D3D_DrawMeshEnvPass(void* mesh_prim, const void* src_mesh, const void* mat_ent, const float* light_mat_colors, void* tex2, const float* light_dir, const float* cam_dir, const float* c9_color, uint32_t has_spec, int32_t shader_idx);
extern "C" uint32_t CL_CDECL CL_D3D_DrawMeshBasicPass(void* mesh_prim, const void* mat_ent, const float* light_dir, const float* light_col, const void* unused_4, uint32_t has_spec, int32_t shader_idx);
extern "C" void     CL_CDECL CL_D3D_InitShaders(void);
extern "C" uint32_t CL_CDECL CL_Actor_FrustumTest(const void* actor_obj);
extern "C" void     CL_CDECL CL_D3D_ClearFogVertexShaderConst(void);
extern "C" void     CL_CDECL CL_D3D_TransformLightsToObjectSpace(float* out_cam_fwd_world, float* out_cam_fwd_local, float* out_eye_pos_world, float* out_eye_pos_local, float* out_light_dirs_world, float* out_light_dirs_local, float* out_light_colors, int32_t* out_n_lights, const float* world_mat, const float* unused_m, int32_t lighting_enable);
extern "C" void     CL_CDECL CL_D3D_SetupFogParams(float* out_fog_dist, float* out_fog_color, int32_t fog_enable);
extern "C" void     CL_CDECL CL_D3D_SoftwareSkinAndXform(void* dst_vb, uint32_t dst_fvf, uint32_t dst_stride, const void* src_vb, uint32_t src_fvf, uint32_t src_stride, int32_t n_verts, const float* bone_mats, const uint16_t* idx_map, const uint32_t* blend_tracks, const float* blend_weights, int32_t n_blends, uint32_t tangent_flag);
extern "C" void     CL_CDECL CL_Scene_DrawPrimGroup(void* dev, void* prim_group, const void* ctrl_blk, const void* mat_arr, const float* mat_anim_out, const void* tex_entries, const void* tex_cache_ptrs, const float* bone_mats, int32_t n_bones, const uint32_t* blend_tracks, const float* blend_weights, int32_t n_blends, float shader_alpha, uint32_t bump_mode, uint32_t vis_flags, uint32_t env_cull_override);
extern "C" void     CL_CDECL CL_DrawQueues_AllocAll(void);
extern "C" void     CL_CDECL CL_SelectRenderCmdPtr(void);
extern "C" void     CL_CDECL CL_ClearDrawQueuesFront(void);
extern "C" void     CL_CDECL CL_FxTask_ResetAll(void);
extern "C" void     CL_CDECL CL_Stage_ClearRenderLists(int32_t mode);
extern "C" void     CL_CDECL CL_Inter_InitUiSlots0040ddf0(uint8_t* ctx);
extern "C" void     CL_CDECL CL_MsgBox_Open(int32_t mode);
extern "C" void     CL_CDECL CL_Inter_TickBgCrossfade0040de50(uint8_t* p);
extern "C" void     CL_CDECL CL_Unk004081c0(void* obj);
extern "C" void     CL_CDECL CL_Inter_TickInit004260d0(uint8_t* ctx);
extern "C" void     CL_CDECL CL_Inter_TickMainMenu00426240(uint8_t* ctx);
extern "C" uint8_t  CL_CDECL CL_Inter_UpdateConfirmYesNo004278e0(void* ctx_ptr);
extern "C" void     CL_CDECL CL_Ui_TickBannerInput0040d910(void* ctx, void* ui_obj);
extern "C" void*    CL_CDECL CL_StageItem_Spawn(const uint8_t* ent_desc, int32_t item_id, uint16_t lifetime);
extern "C" void     CL_CDECL CL_StageItems_TickAll(void);
extern "C" uint32_t* CL_CDECL CL_GetDrawQueue1(int32_t buf_idx, int32_t flag);
extern "C" uint32_t CL_CDECL CL_Stage_DrawTileObj(uintptr_t tile_addr);
extern "C" void     CL_CDECL CL_Stage_CheckItemPickups00505440(void);
extern "C" void     CL_CDECL CL_Minimap_DrawAllMarkers00415130(void* mm_v, const void* player0);

struct MockBufferObj {
  void** vtbl;
  std::vector<uint8_t> data;
};
static int g_mock_vb_count = 0;
static int g_mock_ib_count = 0;
static int32_t CL_STDCALL mock_buf_stub(void*) { return 0; }
static int32_t CL_STDCALL mock_buf_lock(void* self, uint32_t, uint32_t, void** out_ptr, uint32_t) {
  auto* b = reinterpret_cast<MockBufferObj*>(self);
  if (out_ptr) *out_ptr = b->data.data();
  return 0;
}
static int32_t CL_STDCALL mock_buf_unlock(void*) { return 0; }
static void* g_mock_buf_vtbl[20] = {};
static int32_t CL_STDCALL mock_dev_create_vb(
    void*, uint32_t length, uint32_t, uint32_t, uint32_t, void** out_vb) {
  if (g_mock_buf_vtbl[11] == nullptr) {
    for (int i = 0; i < 20; ++i) g_mock_buf_vtbl[i] = reinterpret_cast<void*>(&mock_buf_stub);
    g_mock_buf_vtbl[11] = reinterpret_cast<void*>(&mock_buf_lock);
    g_mock_buf_vtbl[12] = reinterpret_cast<void*>(&mock_buf_unlock);
  }
  auto* vb = new MockBufferObj{ g_mock_buf_vtbl, std::vector<uint8_t>(length > 0 ? length : 4U, 0U) };
  if (out_vb) *out_vb = vb;
  ++g_mock_vb_count;
  return 0;
}
static int32_t CL_STDCALL mock_dev_create_ib(
    void*, uint32_t length, uint32_t, uint32_t, uint32_t, void** out_ib) {
  if (g_mock_buf_vtbl[11] == nullptr) {
    for (int i = 0; i < 20; ++i) g_mock_buf_vtbl[i] = reinterpret_cast<void*>(&mock_buf_stub);
    g_mock_buf_vtbl[11] = reinterpret_cast<void*>(&mock_buf_lock);
    g_mock_buf_vtbl[12] = reinterpret_cast<void*>(&mock_buf_unlock);
  }
  auto* ib = new MockBufferObj{ g_mock_buf_vtbl, std::vector<uint8_t>(length > 0 ? length : 4U, 0U) };
  if (out_ib) *out_ib = ib;
  ++g_mock_ib_count;
  return 0;
}

static int32_t CL_STDCALL mock_dev_stub(
    void*, uintptr_t, uintptr_t, uintptr_t, uintptr_t) {
  return 0;
}
static uint32_t g_mock_last_fvf = 0;
static bool     g_mock_saw_fvf_112 = false;
static float g_mock_last_up_vmin = 999.0f;
static float g_mock_last_up_vmax = -999.0f;
static float g_mock_last_up_xmin = 99999.0f;
static float g_mock_last_up_xmax = -99999.0f;
static float g_mock_last_up_ymin = 99999.0f;
static float g_mock_last_up_ymax = -99999.0f;
static float g_mock_last_up_zmin = 99999.0f;
static float g_mock_last_up_zmax = -99999.0f;
static int g_mock_draw_calls = 0;
static int g_mock_dip_calls = 0;
static int g_mock_tss_calls = 0;
static int g_mock_vs_const_calls = 0;
static int g_mock_vs_create_calls = 0;
static int g_mock_ps_create_calls = 0;
static int g_mock_xform_calls = 0;
static int g_mock_bound_tex_cnt = 0;
static int g_mock_colorop0_5_calls = 0;
static void* g_mock_cur_tex0 = nullptr;
static int g_mock_draw_up_with_tex_cnt = 0;
static int g_mock_draw_dip_with_tex_cnt = 0;
static int g_mock_tex_file_created_cnt = 0;
static int g_mock_tex_mem_created_cnt = 0;
static std::vector<void*> g_mock_unique_bound_tex;
static void* g_mock_last_stream_vb = nullptr;
static void* g_mock_last_ib = nullptr;
static int32_t CL_STDCALL mock_dev_set_xform(void*, uint32_t, const void*) {
  ++g_mock_xform_calls;
  return 0;
}
static int32_t CL_STDCALL mock_dev_create_vs(void*, const uint32_t*, const void*, uint32_t* out_h, uint32_t) {
  if (!out_h) return -1;
  *out_h = 0x100U + static_cast<uint32_t>(++g_mock_vs_create_calls);
  return 0;
}
static int32_t CL_STDCALL mock_dev_create_ps(void*, const void*, uint32_t* out_h) {
  if (!out_h) return -1;
  *out_h = 0x200U + static_cast<uint32_t>(++g_mock_ps_create_calls);
  return 0;
}
static int32_t CL_STDCALL mock_dev_set_tex(void*, uint32_t stage, void* tex) {
  if (stage == 0) {
    g_mock_cur_tex0 = tex;
    if (tex != nullptr) {
      ++g_mock_bound_tex_cnt;
      if (g_strict_real_tex_verify) {
        bool seen = false;
        for (void* p : g_mock_unique_bound_tex) {
          if (p == tex) { seen = true; break; }
        }
        if (!seen) g_mock_unique_bound_tex.push_back(tex);
      }
    }
  }
  return 0;
}
static int32_t CL_STDCALL mock_dev_set_tss(void*, uint32_t stage, uint32_t type, uint32_t value) {
  ++g_mock_tss_calls;
  if (stage == 0U && type == 1U && value == 5U) {
    ++g_mock_colorop0_5_calls;
  }
  return 0;
}
static int32_t CL_STDCALL mock_dev_set_fvf(void*, uint32_t fvf) {
  g_mock_last_fvf = fvf;
  return 0;
}
static int32_t CL_STDCALL mock_dev_set_vs_const(void*, uint32_t, const void*, uint32_t) {
  ++g_mock_vs_const_calls;
  return 0;
}
static int32_t CL_STDCALL mock_dev_set_stream(void*, uint32_t, void* vb, uint32_t) {
  g_mock_last_stream_vb = vb;
  return 0;
}
static int32_t CL_STDCALL mock_dev_set_indices(void*, void* ib, uint32_t) {
  g_mock_last_ib = ib;
  return 0;
}
static int32_t CL_STDCALL mock_dev_draw_dip(
    void*, uint32_t prim_type, uint32_t, uint32_t, uint32_t, uint32_t prim_count) {
  if (prim_type == 4U && prim_count > 0U && g_mock_last_stream_vb && g_mock_last_ib) {
    ++g_mock_dip_calls;
    if (g_mock_cur_tex0 != nullptr) ++g_mock_draw_dip_with_tex_cnt;
  }
  return 0;
}
struct MockDrawUpRecord {
  uint32_t fvf;
  uint32_t prim_type;
  uint32_t prim_count;
  uint32_t stride;
  bool     all_finite;
  float    min_rhw;
  float    max_rhw;
};
static bool g_mock_record_up = false;
static std::vector<MockDrawUpRecord> g_mock_up_log;
static int32_t CL_STDCALL mock_dev_draw_up(
    void*, uint32_t prim_type, uint32_t prim_count, const void* verts, uint32_t stride) {
  if (g_mock_record_up) {
    bool all_fin = (verts != nullptr);
    float min_r = 1e30f;
    float max_r = -1e30f;
    if (verts != nullptr && stride == 0x20U && g_mock_last_fvf == 0x1c4U) {
      const uint32_t vc = (prim_type == 4U) ? (prim_count * 3U)
                                            : ((prim_type == 5U || prim_type == 6U) ? (prim_count + 2U) : 0U);
      const uint8_t* vb = reinterpret_cast<const uint8_t*>(verts);
      for (uint32_t i = 0; i < vc; ++i) {
        const float* fp = reinterpret_cast<const float*>(vb + static_cast<size_t>(i) * stride);
        const float vals[6] = { fp[0], fp[1], fp[2], fp[3], fp[6], fp[7] };
        for (int k = 0; k < 6; ++k) {
          if (vals[k] != vals[k] || fabsf(vals[k]) > 1e20f) all_fin = false;
        }
        if (fp[3] < min_r) min_r = fp[3];
        if (fp[3] > max_r) max_r = fp[3];
      }
    }
    g_mock_up_log.push_back({ g_mock_last_fvf, prim_type, prim_count, stride, all_fin, min_r, max_r });
  }
  if (verts != nullptr && prim_count > 0 &&
      (stride == 0x20U || stride == 0x28U || stride == 0x1cU) &&
      (prim_type == 4U || prim_type == 5U || prim_type == 6U)) {
    ++g_mock_draw_calls;
    if (g_mock_cur_tex0 != nullptr) ++g_mock_draw_up_with_tex_cnt;
    if (g_mock_last_fvf == 0x112U && stride == 0x20U) {
      g_mock_saw_fvf_112 = true;
      const float* vf = reinterpret_cast<const float*>(verts);
      const uint32_t vc = prim_count + 2U;
      for (uint32_t i = 0; i < vc; ++i) {
        const float x = vf[i * 8U + 0U];
        const float y = vf[i * 8U + 1U];
        const float z = vf[i * 8U + 2U];
        const float v = vf[i * 8U + 7U];
        if (x < g_mock_last_up_xmin) g_mock_last_up_xmin = x;
        if (x > g_mock_last_up_xmax) g_mock_last_up_xmax = x;
        if (y < g_mock_last_up_ymin) g_mock_last_up_ymin = y;
        if (y > g_mock_last_up_ymax) g_mock_last_up_ymax = y;
        if (z < g_mock_last_up_zmin) g_mock_last_up_zmin = z;
        if (z > g_mock_last_up_zmax) g_mock_last_up_zmax = z;
        if (v < g_mock_last_up_vmin) g_mock_last_up_vmin = v;
        if (v > g_mock_last_up_vmax) g_mock_last_up_vmax = v;
      }
    }
  }
  return 0;
}
struct MockD3DDevice8 { void** vtbl; };
static void* g_mock_dev_vtbl[100] = {};
static MockD3DDevice8 g_mock_dev = { g_mock_dev_vtbl };

static int32_t CL_STDCALL mock_dev_fail_surf(void*, void**) { return -1; }

static int32_t CL_STDCALL mock_dev_present(void* dev, void*, void*, void*, void*) {
  cl_plat_d3d_present(dev);
  return 0;
}
int32_t cl_plat_d3d_create(void* fw_self, void*) {
  for (int i = 0; i < 100; ++i) {
    g_mock_dev_vtbl[i] = reinterpret_cast<void*>(&mock_dev_stub);
  }
  g_mock_dev_vtbl[15] = reinterpret_cast<void*>(&mock_dev_present);
  g_mock_dev_vtbl[23] = reinterpret_cast<void*>(&mock_dev_create_vb);
  g_mock_dev_vtbl[24] = reinterpret_cast<void*>(&mock_dev_create_ib);
  g_mock_dev_vtbl[32] = reinterpret_cast<void*>(&mock_dev_fail_surf);
  g_mock_dev_vtbl[33] = reinterpret_cast<void*>(&mock_dev_fail_surf);
  g_mock_dev_vtbl[37] = reinterpret_cast<void*>(&mock_dev_set_xform);
  g_mock_dev_vtbl[61] = reinterpret_cast<void*>(&mock_dev_set_tex);
  g_mock_dev_vtbl[63] = reinterpret_cast<void*>(&mock_dev_set_tss);
  g_mock_dev_vtbl[71] = reinterpret_cast<void*>(&mock_dev_draw_dip);
  g_mock_dev_vtbl[72] = reinterpret_cast<void*>(&mock_dev_draw_up);
  g_mock_dev_vtbl[75] = reinterpret_cast<void*>(&mock_dev_create_vs);
  g_mock_dev_vtbl[76] = reinterpret_cast<void*>(&mock_dev_set_fvf);
  g_mock_dev_vtbl[79] = reinterpret_cast<void*>(&mock_dev_set_vs_const);
  g_mock_dev_vtbl[83] = reinterpret_cast<void*>(&mock_dev_set_stream);
  g_mock_dev_vtbl[85] = reinterpret_cast<void*>(&mock_dev_set_indices);
  g_mock_dev_vtbl[87] = reinterpret_cast<void*>(&mock_dev_create_ps);
  cl_globals::g_D3DDeviceGlobal = reinterpret_cast<uintptr_t>(&g_mock_dev);
  uint8_t* p = reinterpret_cast<uint8_t*>(fw_self);
  *reinterpret_cast<uint32_t*>(p + 0x2a388) = 1U;
  *reinterpret_cast<uint32_t*>(p + 0x2a3d8) = 1U;
  return 0;
}
void cl_plat_d3d_set_default_states(void*) {}
void cl_plat_d3d_begin_frame_clear(void*) {}
void cl_plat_d3d_begin_scene(void*) {}
void cl_plat_d3d_end_scene(void*) {}
static int g_test_present_calls = 0;
void cl_plat_d3d_present(void*) { ++g_test_present_calls; }
uint32_t cl_plat_mm_timer_start(uint32_t, uintptr_t) { return 1U; }
uint32_t cl_plat_mm_timer_stop(uint32_t) { return 0U; }
int32_t  cl_plat_dinput8_create(void** out_di8, int32_t* out_hr) {
  if (out_di8) *out_di8 = nullptr;
  if (out_hr) *out_hr = 0;
  return 0;
}
void cl_plat_post_close(uint32_t) {}
static int g_test_poll_budget = 0;
bool cl_plat_poll_events(void) {
  if (g_test_poll_budget-- > 0) {
    g_fake_perf_counter += 16667;
    return true;
  }
  return false;
}
void cl_plat_wait_vblank(void) {}

struct MockD3DTex {
  void** vtbl;
  uint32_t width;
  uint32_t height;
};
static int g_mock_tex_release_calls = 0;
static uint32_t CL_STDCALL mock_tex_addref(void*) { return 2; }
static uint32_t CL_STDCALL mock_tex_release(void*) { ++g_mock_tex_release_calls; return 0; }
static int32_t CL_STDCALL mock_tex_get_level_desc(void* self, uint32_t, uint32_t* out_desc) {
  if (out_desc) {
    const auto* t = reinterpret_cast<const MockD3DTex*>(self);
    out_desc[6] = (t && t->width > 0U) ? t->width : 512U;
    out_desc[7] = (t && t->height > 0U) ? t->height : 256U;
  }
  return 0;
}
static void* g_mock_tex_vtbl[18] = {
  nullptr,
  reinterpret_cast<void*>(&mock_tex_addref),
  reinterpret_cast<void*>(&mock_tex_release),
  nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr,
  reinterpret_cast<void*>(&mock_tex_get_level_desc),
  nullptr, nullptr, nullptr
};
static MockD3DTex g_mock_tex = { g_mock_tex_vtbl, 512U, 256U };
static std::vector<MockD3DTex*> g_strict_mock_tex_pool;

static bool validate_real_tex_header(const uint8_t* raw, size_t sz, uint32_t* out_w, uint32_t* out_h) {
  if (!raw || sz < 18U) return false;
  if (sz >= 64U && memcmp(raw, "TIM2", 4U) == 0) {
    const uint16_t w = static_cast<uint16_t>(raw[16 + 20] | (raw[16 + 21] << 8));
    const uint16_t h = static_cast<uint16_t>(raw[16 + 22] | (raw[16 + 23] << 8));
    if (w > 0U && w <= 4096U && h > 0U && h <= 4096U) {
      if (out_w) *out_w = w;
      if (out_h) *out_h = h;
      return true;
    }
  }
  if (sz >= 54U && raw[0] == 'B' && raw[1] == 'M') {
    int32_t w = 0, h = 0;
    memcpy(&w, raw + 18U, 4U);
    memcpy(&h, raw + 22U, 4U);
    if (h < 0) h = -h;
    if (w > 0 && w <= 4096 && h > 0 && h <= 4096) {
      if (out_w) *out_w = static_cast<uint32_t>(w);
      if (out_h) *out_h = static_cast<uint32_t>(h);
      return true;
    }
  }
  if (sz >= 128U && memcmp(raw, "DDS ", 4U) == 0) {
    uint32_t h = 0U, w = 0U;
    memcpy(&h, raw + 12U, 4U);
    memcpy(&w, raw + 16U, 4U);
    if (w > 0U && w <= 4096U && h > 0U && h <= 4096U) {
      if (out_w) *out_w = w;
      if (out_h) *out_h = h;
      return true;
    }
  }
  const uint8_t img_type = raw[2];
  const uint16_t w = static_cast<uint16_t>(raw[12] | (raw[13] << 8));
  const uint16_t h = static_cast<uint16_t>(raw[14] | (raw[15] << 8));
  const uint8_t bpp = raw[16];
  if ((img_type == 1U || img_type == 2U || img_type == 3U ||
       img_type == 9U || img_type == 10U || img_type == 11U) &&
      w > 0U && w <= 4096U && h > 0U && h <= 4096U &&
      (bpp == 8U || bpp == 15U || bpp == 16U || bpp == 24U || bpp == 32U)) {
    if (out_w) *out_w = w;
    if (out_h) *out_h = h;
    return true;
  }
  return false;
}

int32_t cl_plat_d3d_create_texture_from_file(const char* path, void** out_d3d_tex) {
  if (g_strict_real_tex_verify) {
    if (!path || !out_d3d_tex) return -1;
    *out_d3d_tex = nullptr;
    void* fh = cl_plat_file_open_read(path);
    if (!fh) return -1;
    const uint32_t fsz = cl_plat_file_size(fh);
    if (fsz < 18U || fsz == 0xffffffffU) {
      cl_plat_file_close(fh);
      return -1;
    }
    std::vector<uint8_t> raw(fsz);
    uint32_t rd = 0U;
    const bool ok = cl_plat_file_read(fh, raw.data(), fsz, &rd);
    cl_plat_file_close(fh);
    uint32_t w = 0U, h = 0U;
    if (!ok || rd != fsz || !validate_real_tex_header(raw.data(), raw.size(), &w, &h)) {
      return -1;
    }
    auto* t = new MockD3DTex{ g_mock_tex_vtbl, w, h };
    g_strict_mock_tex_pool.push_back(t);
    ++g_mock_tex_file_created_cnt;
    *out_d3d_tex = t;
    return 0;
  }
  (void)path;
  if (g_mock_tex_enable && out_d3d_tex) {
    *out_d3d_tex = &g_mock_tex;
    return 0;
  }
  if (out_d3d_tex) *out_d3d_tex = nullptr;
  return -1;
}

int32_t cl_plat_d3d_create_texture_from_memory(const void* data, uint32_t size, void** out_d3d_tex) {
  if (g_strict_real_tex_verify) {
    if (!data || size < 18U || !out_d3d_tex) return -1;
    *out_d3d_tex = nullptr;
    uint32_t w = 0U, h = 0U;
    if (!validate_real_tex_header(reinterpret_cast<const uint8_t*>(data), size, &w, &h)) {
      return -1;
    }
    auto* t = new MockD3DTex{ g_mock_tex_vtbl, w, h };
    g_strict_mock_tex_pool.push_back(t);
    ++g_mock_tex_mem_created_cnt;
    *out_d3d_tex = t;
    return 0;
  }
  if (g_mock_tex_enable && data && size > 0U && out_d3d_tex) {
    *out_d3d_tex = &g_mock_tex;
    return 0;
  }
  if (out_d3d_tex) *out_d3d_tex = nullptr;
  return -1;
}

int32_t cl_plat_d3d_assemble_shader(void* d3d_dev, const char* src_or_file, int32_t is_file,
                                    int32_t shader_type, const uint32_t* decl,
                                    uint32_t usage, uint32_t* out_handle) {
  (void)d3d_dev; (void)decl;
  if (!out_handle || !src_or_file || src_or_file[0] == '\0' || is_file) return -1;
  if (shader_type == 0) return mock_dev_create_vs(d3d_dev, decl, src_or_file, out_handle, usage);
  return mock_dev_create_ps(d3d_dev, src_or_file, out_handle);
}

int32_t  cl_plat_dsound_create8(void** out_ds8) { if (out_ds8) *out_ds8 = nullptr; return -1; }
uint32_t cl_plat_create_semaphore(int32_t, int32_t) { return 0U; }
uint32_t cl_plat_wait_single(uint32_t, uint32_t) { return 0U; }
int32_t  cl_plat_release_semaphore(uint32_t, int32_t) { return 1; }
uint32_t cl_plat_create_event(void) { return 0U; }
int32_t  cl_plat_reset_event(uint32_t) { return 1; }
int32_t  cl_plat_pulse_event(uint32_t) { return 1; }
uint32_t cl_plat_wait_multiple(uint32_t, const uint32_t*, int32_t, uint32_t) { return 0U; }
void     cl_plat_sleep_ms(uint32_t) {}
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

} // namespace cl_decomp

static int g_test_task_calls = 0;
static void CL_CDECL host_test_task_tick(void) {
  ++g_test_task_calls;
  cl_decomp::CL_Task_Yield(1);
}

extern "C" void CL_CDECL CL_Gcs_GetDebugInfo(uint32_t* pc_off, uint32_t* wait_id, int32_t* timer_s16);

int main() {
  using namespace cl_decomp;

  assert(CL_GetD3DFormatBitDepth(0x15) == 32);
  assert(CL_GetD3DFormatBitDepth(0x16) == 32);
  assert(CL_GetD3DFormatBitDepth(0x17) == 16);
  assert(CL_GetD3DFormatBitDepth(0x00) == -1);

  assert(CL_AcquireSingleInstanceMutex("Chaos Legion") == 1);
  CL_ReleaseSingleInstanceMutex();

  CL_ResetStartupError(0xCAFEBABE);
  assert(cl_globals::g_StartupErrorHwnd == 0xCAFEBABE);

  assert(CL_TimerStub() == 1);
  assert(CL_SaveCheckStub() == 0);

  memset(cl_globals::g_LabelTable, 0, sizeof(cl_globals::g_LabelTable));
  *reinterpret_cast<int32_t*>(cl_globals::g_LabelTable + 2 * 0x44) = 42;
  strcpy(reinterpret_cast<char*>(cl_globals::g_LabelTable + 2 * 0x44 + 4), "TEST_KEY");
  strcpy(cl_globals::g_DefaultLabel, "UNKNOWN");
  char out[64]{};
  CL_CopyLabelById(out, 42);
  assert(strcmp(out, "TEST_KEY") == 0);
  CL_CopyLabelById(out, 999);
  assert(strcmp(out, "UNKNOWN") == 0);

  // M1.1 tests
  cl_globals::g_StaticArenaBase = 0x10000000;
  assert(CL_ValidateStaticBufferFit(0x10000100, 128) == 1);
  assert(CL_ValidateStaticBufferFit(0x10000100, 0x10a001) == 0);
  assert(CL_ValidateStaticBufferFit(0x20000000, 128) == 1);
  cl_globals::g_StaticArenaBase = 0;

  assert(CL_QueryCleanBoot() == 0);
  CL_ShowCursorOnce();
  assert(cl_globals::g_CursorShownFlag == 1);

  // Test MainFramework accessors
  cl_globals::g_SubFrameworkMgr = reinterpret_cast<uintptr_t>(cl_globals::g_MainFrameworkBuf);
  *reinterpret_cast<uint32_t*>(cl_globals::g_MainFrameworkBuf + 0x2a384) = 1;
  *reinterpret_cast<uint32_t*>(cl_globals::g_MainFrameworkBuf + 0x2a380) = 0;
  *reinterpret_cast<int32_t*>(cl_globals::g_MainFrameworkBuf + 4 + 0x438) = 0x16;
  assert(CL_MainFw_GetWindowed() == 1);
  assert(CL_MainFw_GetBackBufferBitDepth() == 32);

  // M1.2 DXUtil_Timer & CD3DApplication tests
  g_fake_perf_counter = 1000000;
  assert(DXUtil_Timer(0) == 0.0f); // RESET
  g_fake_perf_counter = 1500000;   // +0.5s
  float app_t = DXUtil_Timer(5);
  float el_t = DXUtil_Timer(6);
  assert(app_t > 0.49f && app_t < 0.51f);
  assert(el_t > 0.49f && el_t < 0.51f);
  DXUtil_Timer(2); // STOP at 1.5s
  g_fake_perf_counter = 2500000;
  assert(DXUtil_Timer(6) == 0.0f); // stopped -> elapsed=0
  DXUtil_Timer(1); // START at 2.5s (1s paused removed from base)
  g_fake_perf_counter = 2750000; // +0.25s
  app_t = DXUtil_Timer(5);
  assert(app_t > 0.74f && app_t < 0.76f);

  MT_MAIN_FRAMEWORK_ResetFlags(cl_globals::g_MainFrameworkBuf);
  assert(cl_globals::g_MainFrameworkBuf[0x2a5a4] == 0);
  assert(cl_globals::g_MainFrameworkBuf[0x2a5a5] == 0);
  assert(CD3DApplication_Render3DEnvironment(cl_globals::g_MainFrameworkBuf) == 0);

  // M1.3 CL_ApplyInputBindings + UDCONF2 roundtrip + Pause/Resume + MainGameTick
  cl_globals::g_InputManager = 1;
  uint8_t conf[0x580]{};
  *reinterpret_cast<uint32_t*>(conf + 0x50 + 0 * 0x58) = 0x105; // pad btn 5
  *reinterpret_cast<int32_t*>(conf + 0x54 + 0 * 0x58) = 3;      // action 3
  *reinterpret_cast<uint32_t*>(conf + 0x50 + 1 * 0x58) = 0x20;  // kb key 0x20
  *reinterpret_cast<int32_t*>(conf + 0x54 + 1 * 0x58) = 4;      // action 4
  CL_ApplyInputBindings(conf);
  assert(cl_globals::g_KeyBindingTableB[3] == 5);
  assert(cl_globals::g_KeyBindingTableA[4] == 0x20);

  const char* tmp_conf = "/tmp/cl_test_udconf2.dat";
  remove(tmp_conf);
  assert(CL_WriteUDConf2File(tmp_conf, conf, 1, 7) == 1);
  uint8_t conf_read[0x580]{};
  uint8_t gp = 0;
  int32_t dev = 0;
  assert(CL_ReadUDConf2File(tmp_conf, conf_read, &gp, &dev) == 1);
  assert(gp == 1 && dev == 7);
  assert(memcmp(conf, conf_read, sizeof(conf)) == 0);
  remove(tmp_conf);

  CL_PauseGameLoop();
  assert(cl_globals::g_LoopPaused == 1 && cl_globals::g_LoopActiveFlag == 0);
  CL_ResumeGameLoop();
  assert(cl_globals::g_LoopPaused == 0 && cl_globals::g_LoopActiveFlag == 1);
  CL_DrawQueues_AllocAll();
  CL_MainGameTick();
  assert(cl_globals::g_LoopFrameCounter == 1);
  CL_VfsPool_FreeList(3);

  // M1.4a Input Manager & Pad State Machine tests
  uint8_t mgr_buf[0x360]{};
  void* mgr = CL_InputMgr_Ctor(mgr_buf);
  assert(mgr == mgr_buf);
  assert(mgr_buf[0] == 1);
  assert(CL_InputMgr_Init(mgr, 0x1234, 3, "Chaos Legion Map") == 1);
  cl_globals::g_InputManager = reinterpret_cast<uintptr_t>(mgr);

  CL_PadSys_Init();
  assert(*reinterpret_cast<int16_t*>(cl_globals::g_PadStructs + 0x84e) == 7);
  assert(CL_Pad_CalcStickAngle(0, 0) == -1); // center 0x80, 0x80 -> deadzone -1

  uint8_t* p0 = cl_globals::g_PadStructs;
  *reinterpret_cast<int16_t*>(p0 + 0x84c) = 7;
  *reinterpret_cast<int16_t*>(p0 + 0x84e) = 5;
  CL_Pad_StateMachine(p0);
  assert(*reinterpret_cast<int16_t*>(p0 + 0x84e) == 6);
  assert(p0[0x800] == 0x00 && p0[0x801] == 0x74);
  assert(p0[0x803] == 0xbf && p0[0x806] == 0xff);

  cl_globals::g_InputManager = 0;
  CL_InputMgr_Dtor(mgr);
  assert(mgr_buf[0] == 0);

  // M1.4b CD3DApplication::Create + CL_MainGameInit + TaskSys + Tick callees
  assert(CD3DApplication_Create(cl_globals::g_MainFrameworkBuf, nullptr) == 0);
  assert(*reinterpret_cast<uint32_t*>(cl_globals::g_MainFrameworkBuf + 0x2a38c) == 1);
  assert(CL_MainGameInit() == 1);
  assert(cl_globals::g_StaticArenaBase != 0);
  assert(cl_globals::g_GpuActiveBufIdx == 1);

  CL_Task_StartSlot(1, reinterpret_cast<uintptr_t>(&host_test_task_tick), 0, 0);
  CL_TaskSys_DispatchReady();
  assert(g_test_task_calls == 1);
  CL_TaskSys_TickTimers();
  CL_MainGameTick();
  assert(g_test_task_calls == 2);
  CL_MainGameShutdown();
  assert(cl_globals::g_StaticArenaBase == 0);

  // M1.4c CL_WinMain full boot -> 2-frame Render3DEnvironment -> shutdown lifecycle
  memset(cl_globals::g_MainFrameworkBuf, 0, sizeof(cl_globals::g_MainFrameworkBuf));
  cl_globals::g_MainFrameworkBuf[0x2a5a5] = 1;
  cl_globals::g_SubFrameworkMgr = reinterpret_cast<uintptr_t>(cl_globals::g_MainFrameworkBuf);
  cl_globals::g_SubSlot1Active = 0;
  cl_globals::g_LoopFrameCounter = 0;
  g_test_present_calls = 0;
  g_test_poll_budget = 25;
  cl_globals::g_TitleCheckNoticeFlag = 0; // fast-path direct to Title Menu in host test (no TGA dir in cwd)
  char empty_cmd[] = "";
  assert(CL_WinMain(nullptr, nullptr, empty_cmd, 1) == 0);
  assert(g_test_present_calls == 25);
  assert(cl_globals::g_LoopFrameCounter == 25);
  assert(cl_globals::g_StaticArenaBase == 0);

  // Regression: CL_Engine_BootSubsystems loads all 3 words from CLDIP.DAT (dip[0..2])
  {
    assert(CL_AllocStaticArena() == 1U);
    g_mock_cldip_enable = true;
    cl_globals::g_PadButtonsHeld = 0U;
    cl_globals::g_PadButtonsPrev = 0U;
    cl_globals::g_CombatAssistFlags = 0U;
    CL_Engine_BootSubsystems();
    g_mock_cldip_enable = false;
    assert(cl_globals::g_PadButtonsHeld == 0x00001800U);
    assert(cl_globals::g_PadButtonsPrev == 0x24000001U);
    assert(cl_globals::g_CombatAssistFlags == 0x00000723U);
    CL_FreeStaticArena();
    CL_VfsSlot_ResetAll();
    cl_globals::g_PadButtonsHeld = 0U;
    cl_globals::g_PadButtonsPrev = 0U;
    cl_globals::g_CombatAssistFlags = 0U;
    printf("[test] CLDIP.DAT full 3-word load (held=0x1800 prev=0x24000001 assist=0x723) OK!\n");
    fflush(stdout);
  }

  // M2.1 VFS pool, D3D8 2D math, Texture Cache
  CL_VfsPool_InitAll();
  void* vptr = CL_VfsPool_Alloc(64, 0);
  assert(vptr != nullptr);
  auto* head_node = reinterpret_cast<cl_globals::CLVfsPoolNode*>(cl_globals::g_VfsListHeads[0]);
  assert(head_node != nullptr && head_node->buf == reinterpret_cast<uintptr_t>(vptr));
  CL_VfsPool_Free(vptr, 0);
  assert(head_node->buf == 0);
  CL_VfsPool_FreeList(0);
  assert(cl_globals::g_VfsListHeads[0] == 0);
  CL_VfsSlot_ResetAll();

  char pbuf1[64] = "TIM\\TITLE\\TitleBG.tm2";
  CL_Path_ReplaceTm2WithTga(pbuf1);
  assert(strcmp(pbuf1, "TIM\\TITLE\\TitleBG.tga") == 0);
  CL_Path_BasenameInPlace(pbuf1);
  assert(strcmp(pbuf1, "TitleBG.tga") == 0);

  assert(CL_D3D_CalcPrimCount(4, 6) == 2);
  assert(CL_D3D_CalcPrimCount(5, 4) == 2);
  assert(CL_D3D_CalcPrimCount(6, 4) == 2);
  assert(CL_ConvertDepthIndexToZ(0) > 0.99f);
  assert(CL_ConvertDepthIndexToZ(0xffffff) < 0.0001f);

  g_mock_tex_enable = true;
  g_mock_tex_release_calls = 0;
  cl_globals::g_D3DDeviceGlobal = 1;
  cl_globals::g_TexCacheUseDirectPath = 1;
  {
    FILE* tf = fopen("/tmp/cl_test_tex.tga", "wb");
    assert(tf != nullptr);
    const uint8_t dummy_tga[18] = {0};
    fwrite(dummy_tga, 1, sizeof(dummy_tga), tf);
    fclose(tf);
  }
  uintptr_t th = CL_2DTex_LoadFile("/tmp/cl_test_tex.tm2", 0x33U);
  assert(th != 0);
  int32_t wh[2] = {0, 0};
  assert(CL_2DTex_GetSize(th, wh) == 1);
  assert(wh[0] == 512 && wh[1] == 256);
  CL_2DTex_FreeHandle(th);
  assert(g_mock_tex_release_calls >= 1);
  remove("/tmp/cl_test_tex.tga");
  cl_globals::g_D3DDeviceGlobal = 0;
  g_mock_tex_enable = false;

  assert(CL_Iht_FormatPath(0x3cf) == 1U);
  assert(strstr(cl_globals::g_IhtPathBuf, "Mc_") != nullptr);
  assert(CL_Rand16() == 0U || cl_globals::g_PrngSeed != 1U);
  cl_globals::g_SaveSysBuf[10] = 0x42U;
  CL_Save_UpdateChecksum();
  assert(CL_Save_VerifyChecksum());

  // M2.2 Title sprites & 2D DrawPrimitiveUP verification
  {
    FILE* tf = fopen("/tmp/cl_test_tex.tga", "wb");
    assert(tf != nullptr);
    const uint8_t dummy[18] = {0};
    fwrite(dummy, 1, sizeof(dummy), tf);
    fclose(tf);
  }
  g_mock_tex_enable = true;
  g_mock_draw_calls = 0;
  g_mock_bound_tex_cnt = 0;
  g_mock_last_fvf = 0;
  cl_globals::g_D3DDeviceGlobal = reinterpret_cast<uintptr_t>(&g_mock_dev);
  for (int i = 0; i < 100; ++i) {
    g_mock_dev_vtbl[i] = reinterpret_cast<void*>(&mock_dev_stub);
  }
  g_mock_dev_vtbl[15] = reinterpret_cast<void*>(&mock_dev_present);
  g_mock_dev_vtbl[23] = reinterpret_cast<void*>(&mock_dev_create_vb);
  g_mock_dev_vtbl[24] = reinterpret_cast<void*>(&mock_dev_create_ib);
  g_mock_dev_vtbl[61] = reinterpret_cast<void*>(&mock_dev_set_tex);
  g_mock_dev_vtbl[72] = reinterpret_cast<void*>(&mock_dev_draw_up);
  g_mock_dev_vtbl[76] = reinterpret_cast<void*>(&mock_dev_set_fvf);
  CL_Font_Load(1);
  CL_TitlePic_LoadAll();
  assert(CL_Title_IsMenuVisible() == 0U);
  CL_Title_ShowMenu();
  assert(CL_Title_IsMenuVisible() == 1U);
  cl_globals::g_TitleMenuCount = 5;
  cl_globals::g_TitleCursorIdx = 0;
  cl_globals::g_TitleScrollOffset = 0;
  memset(cl_globals::g_TitleItemDisabled, 0, sizeof(cl_globals::g_TitleItemDisabled));
  CL_Title_DrawMenu();
  assert(g_mock_bound_tex_cnt >= 3);
  assert(g_mock_last_fvf == 0x1c4U);
  assert(g_mock_draw_calls >= 4); // TitShadow, TitLights, + NEW GAME / LOAD GAME font batches
  CL_TitlePic_FreeAll();
  CL_Font_ReleaseAll();
  remove("/tmp/cl_test_tex.tga");
  cl_globals::g_D3DDeviceGlobal = 0;
  g_mock_tex_enable = false;

  // M2.3 CPC & Stage loader tests
  uint32_t nodes32[3][2] = {};
  uint32_t list_head = 0U;
  CL_List_Append(&list_head, &nodes32[0]);
  CL_List_Append(&list_head, &nodes32[1]);
  assert(list_head == cl_ptr32_encode(&nodes32[0]));
  assert(nodes32[0][0] == cl_ptr32_encode(&nodes32[1]));
  uint32_t nodes[3][2] = {};
  nodes[0][0] = cl_ptr32_encode(&nodes[1]);
  nodes[1][1] = cl_ptr32_encode(&nodes[0]);
  CL_List_Unlink(nodes[1]);
  assert(nodes[0][0] == 0U);

  uint32_t vsrc[3] = { 0x3f800000U, 0x40000000U, 0x40400000U }, vdst[3] = {};
  CL_Vec3_Copy(vdst, vsrc);
  assert(vdst[0] == vsrc[0] && vdst[2] == vsrc[2]);

  uint8_t bone_mdl[0x300] = {};
  *reinterpret_cast<int32_t*>(bone_mdl + 0x2a0) = 3;
  *reinterpret_cast<int32_t*>(bone_mdl + 4 * 0x38) = 10;
  *reinterpret_cast<int32_t*>(bone_mdl + 5 * 0x38) = 20;
  *reinterpret_cast<int32_t*>(bone_mdl + 6 * 0x38) = 30;
  assert(CL_Cpc_FindBoneById(bone_mdl, 20, 0) == 1);
  assert(CL_Cpc_FindBoneById(bone_mdl, 99, 0) == -1);

  // Test CL_Cpc_InitFromMem on real PC .CPC file if available from repo root
  FILE* cpc_f = fopen("../Chaos_Legion_(ran setup)/model/cpc/y002.cpc", "rb");
  if (!cpc_f) cpc_f = fopen("Chaos_Legion_(ran setup)/model/cpc/y002.cpc", "rb");
  if (cpc_f) {
    fseek(cpc_f, 0, SEEK_END);
    const long fsz = ftell(cpc_f);
    fseek(cpc_f, 0, SEEK_SET);
    assert(fsz > 0x100);
    std::vector<uint8_t> cpc_buf(static_cast<size_t>(fsz));
    assert(fread(cpc_buf.data(), 1, cpc_buf.size(), cpc_f) == cpc_buf.size());
    fclose(cpc_f);
    uint32_t n_anim = 0;
    memcpy(&n_anim, cpc_buf.data() + 0x04, 4U);
    uint32_t rel_model = 0;
    memcpy(&rel_model, cpc_buf.data() + 0x18 + static_cast<size_t>(n_anim) * 4U, 4U);
    const size_t model_off = 0x10U + static_cast<size_t>(rel_model);
    assert(model_off + 0x58U < cpc_buf.size());
    void* out_cpc = nullptr;
    assert(CL_Cpc_InitFromMem(&out_cpc, cpc_buf.data() + model_off) == 1U);
    assert(out_cpc == cpc_buf.data() + model_off);
    uint32_t off0 = 0;
    memcpy(&off0, cpc_buf.data() + model_off, 4U);
    assert(off0 >= 0x58U && off0 < cpc_buf.size() - model_off);
  }

  CL_Stage_ResetWork();
  CL_Stage_SelectSlot(1);
  assert(cl_globals::g_StageSlotIdx == 1);
  assert(cl_globals::g_StageSlotPtr ==
         reinterpret_cast<uintptr_t>(reinterpret_cast<uint8_t*>(cl_globals::g_StageDataArray) + 0xb8f0U));
  uintptr_t* tile_info = CL_Stage_UnpackTileHeader(0xff);
  assert(tile_info == cl_globals::g_StageTileWork);
  uint8_t tile_slot[0xa0] = {};
  assert(CL_Stage_SetupTileSlot(tile_slot, 0xff) == 1U);
  assert(tile_slot[0x53] == 0xffU && tile_slot[0x52] == 4U);

  // M2.4 Euler/Matrix & Stage .GCS loader tests
  float rx[16], ry[16], rz[16], prod[16], euler_m[16];
  const float ang_x = 0.3f, ang_y = -0.5f, ang_z = 0.7f;
  const float euler[3] = { ang_x, ang_y, ang_z };
  CL_Mat4_RotZ(rz, ang_z);
  CL_Mat4_RotX(rx, ang_x);
  CL_Mat4_RotY(ry, ang_y);
  CL_Mat4_Mul(prod, rz, rx);
  CL_Mat4_Mul(prod, prod, ry);
  CL_Mat4_FromEulerYXZ(euler_m, euler);
  for (int i = 0; i < 16; ++i) {
    assert(fabsf(prod[i] - euler_m[i]) < 1e-6f);
  }
  if (FILE* gcs_probe = fopen("../Chaos_Legion_(ran setup)/BG/G01.GCS", "rb")) {
    fclose(gcs_probe);
    assert(CL_Stage_LoadAndInitBounds(1) == 1U);
    assert(cl_globals::g_StageGcsFileBuf[0] == 'G' && cl_globals::g_StageGcsFileBuf[1] == 'C');
    assert(cl_globals::g_StageGcsHeader == reinterpret_cast<uintptr_t>(cl_globals::g_StageGcsBuf));
    assert(cl_globals::g_StageGcsBuf[3] == 0U);
    uint32_t bval = 0;
    memcpy(&bval, reinterpret_cast<uint8_t*>(cl_globals::g_StageSlotPtr) + 0x58, 4U);
    assert(bval == 0x44800000U);
  }

  // Verify M2.5b Scene Node Attach/Unlink, Material Alloc, PAC Relocate & Math (0x005449b0, 0x005053d0, 0x00554580, 0x00545db0)
  {
    uint8_t parent_node[0xe0]{};
    uint8_t child_node[0xe0]{};
    cl_globals::g_SceneNodeRoot = 0U;
    CL_SceneNode_Init(parent_node, nullptr);
    CL_SceneNode_Init(child_node, nullptr);
    CL_SceneNode_Attach(parent_node, nullptr);
    CL_SceneNode_Attach(child_node, parent_node);
    assert(cl_globals::g_SceneNodeRoot != 0U);
    uint32_t child_head = 0U;
    memcpy(&child_head, parent_node + 8, 4);
    assert(child_head != 0U);
    CL_SceneNode_Unlink(child_node);
    memcpy(&child_head, parent_node + 8, 4);
    assert(child_head == 0U);
    CL_SceneNode_Unlink(parent_node);
    assert(cl_globals::g_SceneNodeRoot == 0U);

    // 0x005053d0 CL_Pac_Relocate
    uint8_t pac[128]{};
    pac[3] = 1;
    uint16_t grp_cnt = 1;
    memcpy(pac + 6, &grp_cnt, 2);
    uint32_t off18 = 0x20U, off1c = 0x60U;
    memcpy(pac + 0x18, &off18, 4);
    memcpy(pac + 0x1c, &off1c, 4);
    uint32_t next_off = 0x40U, item_data = 0x50U;
    memcpy(pac + 0x20 + 0x0c, &next_off, 4);
    memcpy(pac + 0x20 + 0x14, &item_data, 4);
    CL_Pac_Relocate(pac);
    assert(pac[3] == 0);
    uint32_t rel18 = 0U, rel14 = 0U;
    memcpy(&rel18, pac + 0x18, 4);
    memcpy(&rel14, pac + 0x20 + 0x14, 4);
    assert(cl_decomp::cl_ptr32_decode<uint8_t>(rel18) == pac + 0x20);
    assert(cl_decomp::cl_ptr32_decode<uint8_t>(rel14) == pac + 0x50);

    // 0x00554580 CL_Material_Alloc + 0x005485e0 CL_Material_FormatTexAnimName
    void* mat = nullptr;
    assert(CL_Material_Alloc(&mat, parent_node) == 1U && mat != nullptr);
    uint8_t* m = reinterpret_cast<uint8_t*>(mat);
    uint32_t mat_type = 2U;
    uint16_t base_idx = 3U, div_cnt = 5U;
    memcpy(m, &mat_type, 4);
    m[0x84] = 3;
    memcpy(m + 0x86, &base_idx, 2);
    memcpy(m + 0x88, &div_cnt, 2);
    snprintf(reinterpret_cast<char*>(m + 0x8e), 64, "fire_");
    snprintf(reinterpret_cast<char*>(m + 0x10e), 64, ".tga");
    CL_Material_FormatTexAnimName(mat, 4); // (3 + 4) % 5 = 2 -> fire_002.tga
    assert(strcmp(reinterpret_cast<char*>(m + 4), "fire_002.tga") == 0);
    free(mat);

    // 0x00545db0 CL_MeshGroup_BuildFromTemplate
    uint8_t src_entries[2 * 0x24]{};
    uint32_t tmpl_buf[6]{};
    tmpl_buf[0] = cl_decomp::cl_ptr32_encode(src_entries);
    tmpl_buf[1] = 2U;
    uint32_t dst_buf[6]{};
    assert(CL_MeshGroup_BuildFromTemplate(dst_buf, tmpl_buf) == 1U);
    assert(dst_buf[1] == 2U && dst_buf[0] != 0U);
    uint8_t* prims = cl_decomp::cl_ptr32_decode<uint8_t>(dst_buf[0]);
    uint32_t p1_src = 0U;
    memcpy(&p1_src, prims + 0x44 + 0x3c, 4);
    assert(cl_decomp::cl_ptr32_decode<uint8_t>(p1_src) == src_entries + 0x24);
    free(prims);

    // 0x005484a0 CL_Mat4_LookAtDir + 0x00543bc0 CL_Mat4_Transpose
    float dir[3] = {0.0f, 0.0f, 1.0f};
    float up[3] = {0.0f, 1.0f, 0.0f};
    float look[16]{}, transp[16]{};
    CL_Mat4_LookAtDir(look, dir, up);
    assert(look[10] > 0.99f && look[15] > 0.99f);
    look[3] = 7.0f;
    CL_Mat4_Transpose(transp, look);
    assert(transp[12] > 6.99f);
    printf("[test] M2.5b scene/node/pac/material/math OK!\n");
  }

  // Verify M2.5c real .CPC -> SceneModel -> VB/IB build & real BG\ST01.PAC stage mesh load
  {
    FILE* cf = fopen("../Chaos_Legion_(ran setup)/model/cpc/y002.cpc", "rb");
    if (!cf) cf = fopen("Chaos_Legion_(ran setup)/model/cpc/y002.cpc", "rb");
    if (cf) {
      fseek(cf, 0, SEEK_END);
      const long csz = ftell(cf);
      fseek(cf, 0, SEEK_SET);
      std::vector<uint8_t> cbuf(static_cast<size_t>(csz));
      fread(cbuf.data(), 1, cbuf.size(), cf);
      fclose(cf);
      int32_t n_anim = 0;
      memcpy(&n_anim, cbuf.data() + 0x04, 4U);
      uint32_t rel_model = 0U;
      memcpy(&rel_model, cbuf.data() + 0x18 + static_cast<size_t>(n_anim) * 4U, 4U);
      void* model_chunk = cbuf.data() + 0x10U + rel_model;

      cl_plat_d3d_create(cl_globals::g_MainFrameworkBuf, nullptr);
      g_mock_vb_count = 0;
      g_mock_ib_count = 0;
      void* tmpl_obj = nullptr;
      assert(CL_SceneModel_AllocTemplate(&tmpl_obj, model_chunk) == 1U && tmpl_obj != nullptr);
      void* scene_model = nullptr;
      assert(CL_SceneObj_AllocTyped(&scene_model, tmpl_obj, 1U, 0x148U, 1U) == 1U && scene_model != nullptr);
      printf("[test] y002.cpc CL_Cpc_BuildSceneModel OK (VB=%d, IB=%d)\n", g_mock_vb_count, g_mock_ib_count);
      assert(g_mock_vb_count > 0 && g_mock_ib_count > 0);
    }

    // Real BG/ST01.PAC stage mesh load (0x004eefc0 -> 0x004ec650 -> 0x00551c60 -> 0x00551340)
    const char* pac_probe = "BG\\ST01.PAC";
    if (CL_GetFileSize(pac_probe) != 0xFFFFFFFFU) {
      g_mock_vb_count = 0;
      g_mock_ib_count = 0;
      std::vector<uint8_t> stage_obj(0xc000U, 0U);
      assert(CL_Stage_LoadPacMeshes(stage_obj.data(), 1) == 1U);
      printf("[test] BG\\ST01.PAC CL_Stage_LoadPacMeshes OK (VB=%d, IB=%d)\n", g_mock_vb_count, g_mock_ib_count);
      assert(g_mock_vb_count > 0 && g_mock_ib_count > 0);
    }
  }

  // Verify M2.5d 3D DrawType1/2, ClampModes, MeshBasicPass & MeshEnvPass
  {
    g_mock_draw_calls = 0;
    g_mock_dip_calls = 0;
    g_mock_tss_calls = 0;
    g_mock_vs_const_calls = 0;

    float v1[3 * 14]{};
    for (int i = 0; i < 3; ++i) {
      float* p = v1 + i * 14;
      p[0] = static_cast<float>(i);
      p[4] = 0.0f; p[5] = 1.0f; p[6] = 0.0f;
      p[7] = 1.0f; p[8] = 0.5f; p[9] = 0.25f; p[10] = 1.0f;
      p[11] = 0.25f; p[12] = 0.75f;
    }
    assert(CL_D3D_SubmitVertices(1U, 1U, v1, 3) == 1U);
    assert(g_mock_last_fvf == 0x1d2U && g_mock_draw_calls == 1);

    float v2[3 * 11]{};
    for (int i = 0; i < 3; ++i) {
      float* p = v2 + i * 11;
      p[0] = static_cast<float>(i);
      p[4] = 0.2f; p[5] = 0.4f; p[6] = 0.6f; p[7] = 1.0f;
      p[8] = 0.5f; p[9] = 0.5f;
    }
    assert(CL_D3D_SubmitVertices(1U, 2U, v2, 3) == 1U);
    assert(g_mock_last_fvf == 0x1c2U && g_mock_draw_calls == 2);

    uint8_t mat[0x38]{};
    mat[8] = 8U;
    CL_D3D_ApplyStageClampModes(mat, 0U);
    assert(g_mock_tss_calls == 5);

    void* dummy_vb = nullptr;
    void* dummy_ib = nullptr;
    mock_dev_create_vb(nullptr, 128U, 0U, 0x112U, 0U, &dummy_vb);
    mock_dev_create_ib(nullptr, 12U, 0U, 0U, 0U, &dummy_ib);
    uint32_t prim[12]{};
    prim[0] = cl_ptr32_encode(dummy_vb);
    prim[1] = cl_ptr32_encode(dummy_ib);
    prim[2] = 3U;
    prim[3] = 3U;
    prim[4] = 0x112U;
    prim[6] = 32U;
    const float vec4_id[16] = {1,1,1,1, 0,0,0,0, 1,0.5f,0.25f,1, 0,0,0,0};
    assert(CL_D3D_DrawMeshBasicPass(prim, mat, vec4_id, vec4_id, nullptr, 0U, 0) == 1U);
    assert(CL_D3D_DrawMeshEnvPass(prim, nullptr, mat, vec4_id, &g_mock_tex, vec4_id, nullptr, vec4_id, 0U, 0) == 1U);
    assert(g_mock_dip_calls == 2 && g_mock_vs_const_calls >= 5);
    printf("[test] M2.5d 3D DrawType1/2, ClampModes, MeshBasicPass & MeshEnvPass OK!\n");
  }

  // Verify M2.6a Shader Init & CL_Scene_DrawPrimGroup (0x005489e0, 0x0054d260)
  {
    cl_globals::g_D3DVSShadowVolume = 0U;
    memset(cl_globals::g_D3DShadowShaderIds, 0, sizeof(cl_globals::g_D3DShadowShaderIds));
    memset(cl_globals::g_D3DShadowSpecShaderIds, 0, sizeof(cl_globals::g_D3DShadowSpecShaderIds));
    memset(cl_globals::g_D3DBasicShaderIds, 0, sizeof(cl_globals::g_D3DBasicShaderIds));
    memset(cl_globals::g_D3DBasicSpecShaderIds, 0, sizeof(cl_globals::g_D3DBasicSpecShaderIds));
    memset(cl_globals::g_D3DBumpShaderIds, 0, sizeof(cl_globals::g_D3DBumpShaderIds));
    memset(cl_globals::g_D3DBumpSpecShaderIds, 0, sizeof(cl_globals::g_D3DBumpSpecShaderIds));
    memset(cl_globals::g_D3DBumpDiffuseShaderIds, 0, sizeof(cl_globals::g_D3DBumpDiffuseShaderIds));
    memset(cl_globals::g_D3DEnvShaderIds, 0, sizeof(cl_globals::g_D3DEnvShaderIds));
    memset(cl_globals::g_D3DEnvSpecShaderIds, 0, sizeof(cl_globals::g_D3DEnvSpecShaderIds));
    memset(cl_globals::g_D3DSpecBumpShaderIds, 0, sizeof(cl_globals::g_D3DSpecBumpShaderIds));
    memset(cl_globals::g_D3DShader8888, 0, sizeof(cl_globals::g_D3DShader8888));
    memset(cl_globals::g_D3DShader8890, 0, sizeof(cl_globals::g_D3DShader8890));
    memset(cl_globals::g_D3DShader8898, 0, sizeof(cl_globals::g_D3DShader8898));
    memset(cl_globals::g_D3DShader88a0, 0, sizeof(cl_globals::g_D3DShader88a0));
    memset(cl_globals::g_D3DShader88a8, 0, sizeof(cl_globals::g_D3DShader88a8));
    memset(cl_globals::g_D3DShader88b0, 0, sizeof(cl_globals::g_D3DShader88b0));
    memset(cl_globals::g_D3DShader88b8, 0, sizeof(cl_globals::g_D3DShader88b8));
    memset(cl_globals::g_D3DShader88c0, 0, sizeof(cl_globals::g_D3DShader88c0));
    cl_globals::g_D3DPSBumpPow16 = 0U;
    cl_globals::g_D3DPSBumpSpec = 0U;
    cl_globals::g_D3DPSBumpNoSpec = 0U;
    cl_globals::g_D3DPSBump = 0U;
    cl_globals::g_D3DPSDiffuse3LightBump = 0U;
    cl_globals::g_D3DPSDiffuse3Light = 0U;
    cl_globals::g_D3DPSEnvBump = 0U;
    cl_globals::g_D3DPSShadowMap = 0U;
    cl_globals::g_D3DPSShadowClear = 0U;
    g_mock_vs_create_calls = 0;
    g_mock_ps_create_calls = 0;
    cl_globals::g_SceneStageModeFlag = 1U;
    CL_D3D_InitShaders();
    assert(g_mock_vs_create_calls == 31 && g_mock_ps_create_calls == 8);
    assert(cl_globals::g_D3DBasicShaderIds[0] != 0U && cl_globals::g_D3DBumpShaderIds[1] != 0U);
    assert(cl_globals::g_D3DPSBump != 0U && cl_globals::g_D3DPSShadowClear != 0U);
    assert(cl_globals::g_D3DShaderIsCustom[cl_globals::g_D3DBasicShaderIds[0]] == 1U);
    cl_globals::g_SceneStageModeFlag = 0U;

    // Test light transform & fog params
    cl_globals::g_SceneLightEnabled[0] = 1;
    float* l0 = reinterpret_cast<float*>(cl_globals::g_SceneLights);
    *reinterpret_cast<int32_t*>(l0 + 0) = 3; // directional
    l0[1] = 1.0f; l0[2] = 0.8f; l0[3] = 0.6f;
    l0[16] = 0.0f; l0[17] = -1.0f; l0[18] = 0.0f;
    float ldirs_w[9]{}, ldirs[9]{}, lcols[9]{}, cam_w[4]{}, leye[4]{}, epos_w[4]{}, epos_l[4]{}, fdist[4]{}, fcol[4]{};
    int32_t nl = 0;
    const float wmat[16] = {1,0,0,0, 0,1,0,0, 0,0,1,0, 0,0,0,1};
    CL_D3D_TransformLightsToObjectSpace(cam_w, leye, epos_w, epos_l, ldirs_w, ldirs, lcols, &nl, wmat, nullptr, 1);
    assert(nl == 1 && fabsf(ldirs[1] - 1.0f) < 1e-4f);
    cl_globals::g_FogColorR = 255; cl_globals::g_FogColorG = 128; cl_globals::g_FogColorB = 0;
    CL_D3D_SetupFogParams(fdist, fcol, 1);
    assert(fabsf(fcol[0] - 1.0f) < 1e-3f && fabsf(fcol[3] - 1.0f) < 1e-5f);

    // Draw real y002.cpc mesh_obj prim group through CL_Scene_DrawPrimGroup
    const char* y002_probe = "model\\cpc\\y002.cpc";
    if (CL_GetFileSize(y002_probe) != 0xFFFFFFFFU) {
      const uint32_t sz = CL_GetFileSize(y002_probe);
      std::vector<uint8_t> cpc_buf(sz);
      assert(CL_ReadEntireFile(y002_probe, cpc_buf.data()) == 1U);
      int32_t n_anim = 0;
      memcpy(&n_anim, cpc_buf.data() + 0x04, 4U);
      uint32_t rel_model = 0U;
      memcpy(&rel_model, cpc_buf.data() + 0x18 + static_cast<size_t>(n_anim) * 4U, 4U);
      void* model_chunk = cpc_buf.data() + 0x10U + rel_model;
      void* tmpl_obj = nullptr;
      assert(CL_SceneModel_AllocTemplate(&tmpl_obj, model_chunk) == 1U && tmpl_obj != nullptr);
      void* scene_model = nullptr;
      assert(CL_SceneObj_AllocTyped(&scene_model, tmpl_obj, 1U, 0x148U, 1U) == 1U && scene_model != nullptr);
      uint8_t* sm_bytes = reinterpret_cast<uint8_t*>(scene_model);
      uint8_t* cpc_bytes = cl_decomp::cl_ptr32_decode<uint8_t>(*reinterpret_cast<uint32_t*>(sm_bytes + 0x0c));
      const uint32_t mat_off_or_h = cpc_bytes ? *reinterpret_cast<uint32_t*>(cpc_bytes + 0x30) : 0U;
      const void* mat_arr = (mat_off_or_h == 0U) ? nullptr :
          ((mat_off_or_h & 0x80000000U)
              ? cl_decomp::cl_ptr32_decode<void>(mat_off_or_h)
              : static_cast<const void*>(cpc_bytes + mat_off_or_h));
      std::vector<float> fallback_anim(64 * 17, 1.0f);
      const float* mat_anim = fallback_anim.data();
      std::vector<float> bones(64 * 16, 0.0f);
      for (int b = 0; b < 64; ++b) {
        bones[b * 16 + 0] = bones[b * 16 + 5] = bones[b * 16 + 10] = bones[b * 16 + 15] = 1.0f;
      }
      uint32_t ctrl[16]{};
      uint32_t fallback_tex_ptrs[64]{};
      std::vector<uint8_t> fallback_tex_ents(64 * 0x194U, 0U);
      g_mock_dip_calls = 0;
      g_mock_xform_calls = 0;
      g_mock_vs_const_calls = 0;
      const int32_t mesh_cnt = *reinterpret_cast<int32_t*>(sm_bytes + 0x10c);
      uint32_t* mesh_arr = cl_decomp::cl_ptr32_decode<uint32_t>(*reinterpret_cast<uint32_t*>(sm_bytes + 0x108));
      for (int32_t mi = 0; mi < mesh_cnt && mesh_arr; ++mi) {
        uint8_t* mobj = cl_decomp::cl_ptr32_decode<uint8_t>(mesh_arr[mi]);
        if (!mobj) continue;
        if (*reinterpret_cast<int32_t*>(mobj + 0xf4) > 0) {
          CL_Scene_DrawPrimGroup(
              &g_mock_dev, mobj + 0xf0, ctrl, mat_arr, mat_anim,
              fallback_tex_ents.data(), fallback_tex_ptrs,
              bones.data(), 32, nullptr, nullptr, 0, 0.0f, 0U, 0U, 0U);
        }
        const int32_t split_cnt = *reinterpret_cast<int32_t*>(mobj + 0xfc);
        uint8_t* split_arr = cl_decomp::cl_ptr32_decode<uint8_t>(*reinterpret_cast<uint32_t*>(mobj + 0xf8));
        for (int32_t si = 0; si < split_cnt && split_arr; ++si) {
          uint8_t* pg = split_arr + static_cast<size_t>(si) * 8U;
          if (*reinterpret_cast<int32_t*>(pg + 4) > 0) {
            CL_Scene_DrawPrimGroup(
                &g_mock_dev, pg, ctrl, mat_arr, mat_anim,
                fallback_tex_ents.data(), fallback_tex_ptrs,
                bones.data(), 16, nullptr, nullptr, 0, 0.0f, 0U, 0U, 0U);
          }
        }
      }
      assert(g_mock_dip_calls > 0);
      assert(g_mock_xform_calls > 0 || g_mock_vs_const_calls > 0);
      printf("[test] M2.6a InitShaders(vs=%d,ps=%d) + y002.cpc CL_Scene_DrawPrimGroup (DIP=%d, xform=%d, vsc=%d) OK!\n",
             g_mock_vs_create_calls, g_mock_ps_create_calls, g_mock_dip_calls, g_mock_xform_calls, g_mock_vs_const_calls);
    }
  }

  // Verify M2.6b Hermite Curves, Skeleton Nodes, and Full CL_Scene_RenderModel (p000.cpc Sieg + Cloak)
  {
    float h00 = 0.0f, h01 = 0.0f, h10 = 0.0f, h11 = 0.0f;
    CL_AnimCurve_HermiteBasis(0.5f, &h00, &h01, &h10, &h11);
    assert(fabsf(h00 - 0.5f) < 1e-5f && fabsf(h01 - 0.5f) < 1e-5f);

    float keys_f[2 * 9]{};
    keys_f[0] = 10.0f; keys_f[1] = 0.0f;
    keys_f[9] = 20.0f; keys_f[10] = 2.0f;
    uint32_t linear_mode = 3U;
    memcpy(&keys_f[11], &linear_mode, 4U);
    uint32_t curve_f[7]{};
    curve_f[0] = cl_ptr32_encode(keys_f);
    curve_f[1] = 2U;
    curve_f[3] = 1U; // pre clamp
    curve_f[4] = 2U; // post loop
    assert(fabsf(CL_AnimCurve_EvalFloat(curve_f, 1.0f) - 15.0f) < 1e-4f);
    assert(fabsf(CL_AnimCurve_EvalFloat(curve_f, 2.5f) - 12.5f) < 1e-4f);

    uint8_t keys_i[2 * 8]{};
    float vi0 = 2.0f, vi1 = 6.0f;
    uint16_t ti0 = 0U, ti1 = 4U, mode3 = 3U;
    memcpy(keys_i + 0, &vi0, 4U); memcpy(keys_i + 4, &ti0, 2U);
    memcpy(keys_i + 8, &vi1, 4U); memcpy(keys_i + 12, &ti1, 2U); memcpy(keys_i + 14, &mode3, 2U);
    uint32_t curve_i[7]{};
    curve_i[0] = cl_ptr32_encode(keys_i);
    curve_i[1] = 2U; curve_i[2] = 0xffffffffU; curve_i[3] = 1U; curve_i[4] = 1U;
    assert(fabsf(CL_AnimCurve_EvalIntTime(curve_i, 2) - 4.0f) < 1e-4f);

    const char* p000_probe = "model\\cpc\\p000.cpc";
    if (CL_GetFileSize(p000_probe) != 0xFFFFFFFFU) {
      const uint32_t sz = CL_GetFileSize(p000_probe);
      std::vector<uint8_t> p000_buf(sz);
      assert(CL_ReadEntireFile(p000_probe, p000_buf.data()) == 1U);

      uint32_t hdr[16]{};
      memcpy(hdr, p000_buf.data(), 64U);
      const uint8_t* skel_hdr = p000_buf.data() + 0x10U + hdr[4];
      uint32_t bone_nodes32[32]{};
      const int32_t n_skel = CL_Cpc_BuildSkeletonNodes(bone_nodes32, skel_hdr);
      assert(n_skel == 23);

      // Build FK world matrices for 23 bones (verify non-identity rest offsets propagate)
      std::vector<float> fk_mats(static_cast<size_t>(n_skel) * 16U, 0.0f);
      const uint8_t* desc = skel_hdr + 0x10U;
      for (int32_t bi = 0; bi < n_skel; ++bi) {
        const uint8_t* bdesc = desc + static_cast<size_t>(bi) * 0x20U;
        const int32_t parent = static_cast<int8_t>(bdesc[1]);
        float local[16]{};
        CL_Mat4_Identity(local);
        if (bi == 2) {
          const float e[3] = { 0.1f, 0.25f, 0.0f };
          CL_Mat4_ApplyEulerYXZ(local, local, e);
        }
        memcpy(local + 12, bdesc + 0x10U, 12U);
        if (parent >= 0 && parent < bi) {
          CL_Mat4_Mul(&fk_mats[static_cast<size_t>(bi) * 16U], local, &fk_mats[static_cast<size_t>(parent) * 16U]);
        } else {
          memcpy(&fk_mats[static_cast<size_t>(bi) * 16U], local, 64U);
        }
      }
      assert(fabsf(fk_mats[2 * 16 + 13]) > 1.0f); // hip/torso translation propagated

      // Setup orthographic-friendly identity View & ViewProj so CullAABB passes at origin
      CL_Mat4_Identity(cl_globals::g_ViewMat);
      CL_Mat4_Identity(cl_globals::g_ViewProjOnlyMat);
      CL_Mat4_Identity(cl_globals::g_ViewProjMat);
      cl_globals::g_ViewProjMat[0] = 0.02f;
      cl_globals::g_ViewProjMat[5] = 0.02f;
      cl_globals::g_ViewProjMat[10] = 0.02f;

      int total_body_dip = 0, total_cloak_dip = 0;
      cl_globals::g_D3DVertexBlendEnable = 1U;
      for (int pass = 0; pass < 2; ++pass) {
        const size_t chunk_hdr_idx = (pass == 0) ? 9U : 13U;
        void* mchunk = p000_buf.data() + 0x10U + hdr[chunk_hdr_idx];
        void* tmpl_obj = nullptr;
        assert(CL_SceneModel_AllocTemplate(&tmpl_obj, mchunk) == 1U && tmpl_obj != nullptr);
        void* scene_model = nullptr;
        assert(CL_SceneObj_AllocTyped(&scene_model, tmpl_obj, 1U, 0x148U, 1U) == 1U && scene_model != nullptr);
        uint8_t* sm_bytes = reinterpret_cast<uint8_t*>(scene_model);
        uint8_t* root_node = reinterpret_cast<uint8_t*>(calloc(1U, 0xe0U));
        assert(root_node != nullptr);
        CL_Mat4_Identity(reinterpret_cast<float*>(root_node + 0x58U));
        *reinterpret_cast<uint32_t*>(sm_bytes + 0x04U) = cl_ptr32_encode(root_node);

        uint32_t* node_ptrs = cl_ptr32_decode<uint32_t>(*reinterpret_cast<uint32_t*>(sm_bytes + 0x100U));
        const int32_t node_cnt = *reinterpret_cast<int32_t*>(sm_bytes + 0x104U);
        for (int32_t ni = 0; ni < node_cnt && ni < n_skel && node_ptrs; ++ni) {
          uint8_t* nd = cl_ptr32_decode<uint8_t>(node_ptrs[ni]);
          if (nd) {
            memcpy(nd + 0x58U, &fk_mats[static_cast<size_t>(ni) * 16U], 64U);
          }
        }
        const int32_t mc = *reinterpret_cast<int32_t*>(sm_bytes + 0x10cU);
        uint32_t* ma = cl_ptr32_decode<uint32_t>(*reinterpret_cast<uint32_t*>(sm_bytes + 0x108U));
        for (int32_t mi = 0; mi < mc && ma; ++mi) {
          uint8_t* mo = cl_ptr32_decode<uint8_t>(ma[mi]);
          if (mo) {
            const float zero_alpha = 0.0f;
            memcpy(mo + 0x18U, &zero_alpha, 4U);
          }
        }

        g_mock_dip_calls = 0;
        CL_Scene_ClearRenderFlags(scene_model);
        CL_Scene_RenderModel(scene_model);
        if (pass == 0) total_body_dip = g_mock_dip_calls;
        else total_cloak_dip = g_mock_dip_calls;

        free(root_node);
      }
      cl_globals::g_D3DVertexBlendEnable = 0U;

      // Test animated bone FK pipeline (CL_Skeleton_ResetAll + CL_Cpc_SetMotionAndEval + CL_Cpc_AdvanceMotionBlend + CL_Actor_UpdateBoneMatrices)
      {
        std::vector<uint8_t> act_buf(0x2200U, 0U);
        uint8_t* act = act_buf.data();
        // Copy built skeleton node pointers into actor+0x2e4 and initialize layer count + scale
        memcpy(act + 0x2e4U, bone_nodes32, static_cast<size_t>(n_skel) * 4U);
        act[0x71c] = static_cast<uint8_t>(n_skel);
        uint8_t max_layer = 0U;
        for (int32_t bi = 0; bi < n_skel; ++bi) {
          uint8_t* bn = cl_decomp::cl_ptr32_decode<uint8_t>(bone_nodes32[bi]);
          if (bn) {
            bn[0x1d4] |= 0x78U;
            const float one = 1.0f;
            memcpy(bn + 0x8d8U, &one, 4U);
            memcpy(bn + 0x8dcU, &one, 4U);
            memcpy(bn + 0x8e0U, &one, 4U);
            memcpy(bn + 0x8e4U, &one, 4U);
            if (bn[0x980] != 0xffU && bn[0x980] > max_layer) {
              max_layer = bn[0x980];
            }
          }
        }
        act[0x717] = static_cast<uint8_t>(max_layer + 1U);
        CL_Skeleton_ResetAll(reinterpret_cast<uint32_t*>(act + 0x2e4U));
        // Point motion bank tables (act+0x704..0x70c) to p000.cpc hdr[6..8]
        // and event bank tables (act+0x724..0x72c) to sentinel event table (matches 0x004f0a78 contract).
        std::vector<uint8_t> ev_blob(1024U + 128U, 0U);
        for (size_t ei = 0; ei < 256U; ++ei) {
          const int32_t off = 1024;
          memcpy(ev_blob.data() + ei * 4U, &off, 4U);
        }
        for (size_t si = 0; si < 64U; ++si) {
          const uint16_t term = 0x7fffU;
          memcpy(ev_blob.data() + 1024U + si * 2U, &term, 2U);
        }
        const uint32_t ev_h = cl_decomp::cl_ptr32_encode(ev_blob.data());
        for (int bk = 0; bk < 3; ++bk) {
          const uint32_t bh = cl_decomp::cl_ptr32_encode(p000_buf.data() + 0x10U + hdr[6 + bk]);
          memcpy(act + 0x704U + static_cast<size_t>(bk) * 4U, &bh, 4U);
          memcpy(act + 0x724U + static_cast<size_t>(bk) * 4U, &ev_h, 4U);
        }
        // Set actor sub-root scale = 1, w = 1
        const float one = 1.0f;
        memcpy(act + 0x76cU, &one, 4U);
        memcpy(act + 0x770U, &one, 4U);
        memcpy(act + 0x774U, &one, 4U);
        memcpy(act + 0x778U, &one, 4U);
        memcpy(act + 0x77cU, &one, 4U);
        memcpy(act + 0x113cU, &one, 4U);
        memcpy(act + 0x1140U, &one, 4U);
        memcpy(act + 0x1144U, &one, 4U);
        memcpy(act + 0x1148U, &one, 4U);
        memcpy(act + 0x114cU, &one, 4U);

        assert(CL_Cpc_SetMotionAndEval(act, 0x000U) == 1U);
        CL_Actor_UpdateBoneMatrices(act);
        uint8_t* arm_r = cl_decomp::cl_ptr32_decode<uint8_t>(bone_nodes32[9]);
        uint8_t* arm_l = cl_decomp::cl_ptr32_decode<uint8_t>(bone_nodes32[13]);
        float arm_t0[16]{};
        memcpy(arm_t0, arm_r + 0xc0U, 64U);
        // Verify non-T-pose at frame 0 (upper arm rotated ~74 deg down from T-pose)
        assert(fabsf(arm_t0[0] - 1.0f) > 0.5f);

        for (int f = 0; f < 30; ++f) {
          CL_Cpc_AdvanceMotionBlend(act);
        }
        CL_Actor_UpdateBoneMatrices(act);
        float arm_t30[16]{};
        memcpy(arm_t30, arm_r + 0xc0U, 64U);
        float diff = 0.0f;
        for (int k = 0; k < 16; ++k) diff += fabsf(arm_t30[k] - arm_t0[k]);
        assert(diff > 1e-4f);
        printf("[test] M2.6b p000.cpc Idle(0x000) FK frame0->30 diff=%.4f armL_y=%.3f OK!\n",
               diff, *reinterpret_cast<float*>(arm_l + 0xf4U));

        // Verify G01.GCS lighting rig (cmd 0x25 ambient + 0x26 dir light)
        cl_globals::g_SceneLightRoot = 0U;
        assert(CL_Stage_LoadGcsAndInit(1) == 1U);
        CL_Stage_ApplyGcsLightingFromBuf(
            cl_globals::g_StageGcsFileBuf, sizeof(cl_globals::g_StageGcsFileBuf));
        assert(fabsf(cl_globals::g_SceneAmbientBase[0] - 0.32f) < 0.01f);
        assert(fabsf(cl_globals::g_SceneAmbientBase[1] - 0.32f) < 0.01f);
        assert(fabsf(cl_globals::g_SceneAmbientBase[2] - 0.33f) < 0.01f);
        int light_cnt = 0;
        for (uint32_t lh = cl_globals::g_SceneLightRoot; lh != 0U && light_cnt < 8; ) {
          const uint32_t* lptr = cl_decomp::cl_ptr32_decode<uint32_t>(lh);
          if (!lptr) break;
          ++light_cnt;
          lh = lptr[0];
        }
        assert(light_cnt == 3);
        printf("[test] M2.6b BG\\G01.GCS LightRig amb=(%.2f,%.2f,%.2f) lights=%d OK!\n",
               cl_globals::g_SceneAmbientBase[0], cl_globals::g_SceneAmbientBase[1],
               cl_globals::g_SceneAmbientBase[2], light_cnt);

        // Verify Sieg Cloth Init + Step + RenderWrap (12 TRIANGLESTRIP strips, FVF=0x112)
        CL_Cloth_Init(act);
        for (int f = 0; f < 5; ++f) {
          CL_Cloth_Step(act);
        }
        g_mock_draw_calls = 0;
        g_mock_last_fvf = 0U;
        g_mock_last_up_vmin = 999.0f;
        g_mock_last_up_vmax = -999.0f;
        g_mock_last_up_ymin = 99999.0f;
        g_mock_last_up_ymax = -99999.0f;
        const uint32_t strips = CL_Cloth_RenderWrap(nullptr);
        assert(strips == 12U && g_mock_draw_calls == 12 && g_mock_last_fvf == 0x112U);
        assert(g_mock_last_up_vmin >= 0.5f && g_mock_last_up_vmax <= 1.02f);
        assert((g_mock_last_up_ymax - g_mock_last_up_ymin) > 5.0f);
        printf("[test] M2.6b Sieg Cloth (strips=%u, FVF=0x%x, v=[%.3f..%.3f], spanY=%.2f) OK!\n",
               strips, g_mock_last_fvf, g_mock_last_up_vmin, g_mock_last_up_vmax,
               g_mock_last_up_ymax - g_mock_last_up_ymin);
      }

      CL_VfsPool_FreeList(1);
      for (int32_t ni = 0; ni < n_skel; ++ni) {
        bone_nodes32[ni] = 0U;
      }
      assert(total_body_dip > 0 && total_cloak_dip > 0);
      printf("[test] M2.6b Hermite Curves + p000.cpc 23-bone FK + CL_Scene_RenderModel (body_DIP=%d, cloak_DIP=%d) OK!\n",
             total_body_dip, total_cloak_dip);
    }

    // M3 Step 1: GameMode SetupMissionVars -> Combat InitArenaState -> LoadPhaseStep 0..9 (ST01) -> Combat_RunTick
    {
      const bool prev_m3_mock_tex = g_mock_tex_enable;
      g_mock_tex_enable = true;
      CL_DrawQueues_AllocAll();
      cl_globals::g_SceneLightRoot = 0U;
      cl_globals::g_SceneModelRoot = 0U;
      cl_globals::g_SceneNodeRoot = 0U;
      cl_globals::g_SceneCamRoot = 0U;
      cl_globals::g_SceneMatRoot = 0U;
      cl_globals::g_FadeReqType = 0U;
      memset(cl_globals::g_MenuSlotData, 0, sizeof(cl_globals::g_MenuSlotData));
      memset(cl_globals::g_MissionConfigWork, 0, sizeof(cl_globals::g_MissionConfigWork));
      memset(cl_globals::g_StageUnlockSlot, 0, sizeof(cl_globals::g_StageUnlockSlot));
      cl_globals::g_PadButtonsHeld = 0U;
      cl_globals::g_PadButtonsPrev = 0U;
      memset(cl_globals::g_PadBtnCur, 0, sizeof(cl_globals::g_PadBtnCur));
      memset(cl_globals::g_PadBtnHist2, 0, sizeof(cl_globals::g_PadBtnHist2));
      memset(cl_globals::g_PadBtnTrigArr, 0, sizeof(cl_globals::g_PadBtnTrigArr));
      for (int i = 0; i < 4; ++i) cl_globals::g_PadStickAngle[i] = -1;
      for (int i = 0; i < 8; ++i) cl_globals::g_PadAxisRaw[i] = 0x80U;
      CL_GameMode_ResetWork();
      CL_NewGame_InitSaveParams(0U);
      uint8_t* mc = reinterpret_cast<uint8_t*>(cl_globals::g_MissionConfigWork);
      mc[0x0e] = 0U; // Sieg
      // Keep authentic Prologue loadout from CL_NewGame_InitSaveParams(0U) (mc[0x04]=1, Thanatos)
      // so authentic 0x0042e3a0 doesn't apply Stage-1 no-Legion 0.25x sword handicap.
      uint16_t* gm16 = reinterpret_cast<uint16_t*>(cl_globals::g_GameModeWork);
      gm16[1] = 1U; // Prologue (stage_id = 1)
      CL_GameMode_SetupMissionVars();
      mc[0x10] = 1U; // ST01

      for (int i = 0; i < 3; ++i) {
        CL_Combat_InitArenaState();
      }
      // Step Combat loading phases 0..9 -> enters active render tick (ST01 + Sieg + Cloth)
      int total_dip = 0;
      for (int f = 0; f < 24; ++f) {
        CL_SelectRenderCmdPtr(); CL_ClearDrawQueuesFront();
        g_mock_dip_calls = 0;
        g_mock_draw_calls = 0;
        g_mock_last_fvf = 0;
        g_mock_saw_fvf_112 = false;
        g_mock_last_up_ymin = 99999.0f;
        g_mock_last_up_ymax = -99999.0f;
        CL_Combat_UpdateActive();
        total_dip += g_mock_dip_calls;
      }
      const uint8_t* p0_u8 = reinterpret_cast<const uint8_t*>(cl_globals::g_Player0Buf);
      float p0_pos[4]{}, p0_floor[4]{};
      memcpy(p0_pos, p0_u8 + 0x750U, 16U);
      memcpy(p0_floor, p0_u8 + 0x234U, 16U);
      printf("[test] M3 p0_pos=(%.2f,%.2f,%.2f) floor=(%.2f,%.2f,%.2f,%.2f) state=%u f1e44=%u\n",
             p0_pos[0], p0_pos[1], p0_pos[2],
             p0_floor[0], p0_floor[1], p0_floor[2], p0_floor[3],
             static_cast<unsigned>(p0_u8[0x1df6]), static_cast<unsigned>(p0_u8[0x1e44]));
      uint32_t bn13_h = 0U;
      memcpy(&bn13_h, p0_u8 + 0x2e4U + 13U * 4U, 4U);
      const uint8_t* bn13 = cl_decomp::cl_ptr32_decode<uint8_t>(bn13_h);
      assert(bn13 != nullptr);
      float bn13_m[16]{};
      memcpy(bn13_m, bn13 + 0xc0U, 64U);
      assert(fabsf(bn13_m[0] - 1.0f) + fabsf(bn13_m[1]) + fabsf(bn13_m[2]) > 0.5f);
      assert(cl_globals::g_D3DShader88c0[1] != 0U);
      printf("[test] M3 Step 1/2a last frame: bones=%u total_DIP=%d frame_DIP=%d strips=%d fvf=0x%x armL_m0=%.3f cam=0x%x frustum=%u\n",
             static_cast<unsigned>(p0_u8[0x71c]), total_dip, g_mock_dip_calls, g_mock_draw_calls,
             g_mock_last_fvf, bn13_m[0], cl_globals::g_ActiveCameraPtr, CL_Actor_FrustumTest(p0_u8));
      assert(p0_u8[0x71c] > 0U);
      assert(total_dip > 16);
      assert(g_mock_dip_calls >= 1);
      // During BG\G01.GCS Mode 1 intro flyover (C001.CPC Shot 0 frames 0..7), original ChaosLegion.exe
      // culls Sieg because all 8 probe points are offscreen left (ndc_x in [-1.30,-1.18], verified in Unicorn).
      // Sieg + 12-strip Cloth render assertions are verified immediately below once START exits Shot 0.
      assert(CL_Actor_FrustumTest(p0_u8) == 2U);
      assert(cl_globals::g_ActiveCameraPtr != 0U);
      printf("[test] M3 Step 1/2a GameMode -> ST01 + Shot 0 authentic frustum cull OK!\n");

      // Bug #16 host verify: initial ST01 Sieg & camera yaw from BG\G01.GCS op 0x03 (-120 * 2pi/256)
      {
        float p0_yaw0 = 0.0f, cam_64 = 0.0f, cam_74 = 0.0f, ad2e88 = 0.0f;
        float cam_eye0[4]{}, cam_at0[4]{};
        const uint8_t* cam_u8 = reinterpret_cast<const uint8_t*>(cl_globals::g_CameraWorkBuf);
        memcpy(&p0_yaw0, p0_u8 + 0x744U, 4U);
        memcpy(&cam_64, cam_u8 + 0x64U, 4U);
        memcpy(&cam_74, cam_u8 + 0x74U, 4U);
        memcpy(cam_eye0, cam_u8 + 0x150U, 16U);
        memcpy(cam_at0, cam_u8 + 0x160U, 16U);
        memcpy(&ad2e88,
               reinterpret_cast<const uint8_t*>(cl_globals::g_MenuSlotData) + (0x00ad2e88U - 0x00ad2a38U),
               4U);
        const float expected_pyaw = -120.0f * 0.024543693f;
        const float expected_cyaw = expected_pyaw + 3.1415927f;
        const float look_dx = cam_at0[0] - cam_eye0[0];
        const float look_dz = cam_at0[2] - cam_eye0[2];
        const float look_len = sqrtf(look_dx * look_dx + look_dz * look_dz);
        const float dot_fwd = (look_dx * (-sinf(p0_yaw0)) + look_dz * (-cosf(p0_yaw0))) / look_len;
        printf("[test] Bug #16 ST01 init: p0_yaw=%.4f cam_64=%.4f cam_74=%.4f ad2e88=%.4f look=(%.1f,%.1f) dot=%.4f\n",
               p0_yaw0, cam_64, cam_74, ad2e88, look_dx, look_dz, dot_fwd);
        float ad2e74 = 0.0f, ad2e6c = 0.0f;
        uint32_t p0_sq_tok = 0U;
        memcpy(&ad2e74, reinterpret_cast<const uint8_t*>(cl_globals::g_MenuSlotData) + (0x00ad2e74U - 0x00ad2a38U), 4U);
        memcpy(&ad2e6c, reinterpret_cast<const uint8_t*>(cl_globals::g_MenuSlotData) + (0x00ad2e6cU - 0x00ad2a38U), 4U);
        memcpy(&p0_sq_tok, p0_u8 + 0x288U, 4U);
        assert(fabsf(ad2e74 - 13.05f) < 0.01f && fabsf(ad2e6c - (-13.05f)) < 0.01f);
        assert(p0_sq_tok != 0U);
        assert(fabsf(p0_yaw0 - expected_pyaw) < 0.01f);
        assert(fabsf(cam_64 - expected_cyaw) < 0.01f);
        assert(fabsf(cam_74 - expected_cyaw) < 0.01f);
        assert(fabsf(ad2e88 - expected_pyaw) < 0.01f);
        assert(look_dz > 20.0f && dot_fwd > 0.99f);
      }

      // M3 Step 2b: Skip Prologue skippable Mode 1 intro cutscene (START = 0x800, 0x00506d19..0x00506d47)
      // so BG\G01.GCS advances past op 0x1d (WaitCutsceneEnd) to op 0x1f (SetInputEnable=1),
      // then drive Sieg live input -> Walk/Run on ST01.PAC floor -> Slash combo -> Jump & Land
      CL_GameConfig_InitDefaults();
      // Options -> Tutorial: OFF (0x00ad0425 = 1) so Prologue tutorial popups don't pause automated inputs
      reinterpret_cast<uint8_t*>(cl_globals::g_GameConfig)[0x15U] = 1U;
      {
        uint8_t* menu_u8_cs = reinterpret_cast<uint8_t*>(cl_globals::g_MenuSlotData);
        assert((menu_u8_cs[0x00ad6384U - 0x00ad2a38U] & 0x81U) == 0x81U);
        cl_globals::g_PadBtnTrigArr[0] = 0x0800U;
        CL_SelectRenderCmdPtr(); CL_ClearDrawQueuesFront();
        CL_Combat_UpdateActive();
        cl_globals::g_PadBtnTrigArr[0] = 0U;
        CL_SelectRenderCmdPtr(); CL_ClearDrawQueuesFront();
        g_mock_dip_calls = 0;
        g_mock_draw_calls = 0;
        g_mock_last_fvf = 0;
        g_mock_saw_fvf_112 = false;
        g_mock_last_up_ymin = 99999.0f;
        g_mock_last_up_ymax = -99999.0f;
        CL_Combat_UpdateActive();
        assert(menu_u8_cs[0x00ad6384U - 0x00ad2a38U] == 0U);
        assert(menu_u8_cs[0x00ad63eaU - 0x00ad2a38U] == 1U);
        // Once Mode 1 Shot 0 is skipped and follow-cam snaps behind Sieg, Sieg is inside frustum
        // and renders body + 12-strip Cloth coat (exact M3 Step 1/2a Sieg+Cloth assertions).
        assert(CL_Actor_FrustumTest(p0_u8) < 2U);
        assert(g_mock_dip_calls >= 1);
        assert(g_mock_draw_calls >= 12);
        assert(g_mock_saw_fvf_112);
        assert((g_mock_last_up_ymax - g_mock_last_up_ymin) > 5.0f &&
               (g_mock_last_up_ymax - g_mock_last_up_ymin) < 25.0f);
        assert(g_mock_last_up_ymax < -130.0f);
        assert(g_mock_last_fvf == 0x1c2U || g_mock_last_fvf == 0x1c4U || g_mock_last_fvf == 0x112U);
        printf("[test] M3 Step 1/2a post-cutscene Sieg + Cloth render (DIP=%d strips=%d fvf=0x%x spanY=%.2f ymax=%.2f frustum=%u) OK!\n",
               g_mock_dip_calls, g_mock_draw_calls, g_mock_last_fvf,
               g_mock_last_up_ymax - g_mock_last_up_ymin, g_mock_last_up_ymax, CL_Actor_FrustumTest(p0_u8));
      }
      cl_globals::g_PadButtonsPrev = 0x0100U;
      cl_globals::g_PadBtnCur[0] = 0U;
      cl_globals::g_PadBtnHist2[0] = 0U;
      cl_globals::g_PadBtnTrigArr[0] = 0U;
      cl_globals::g_PadStickAngle[1] = 0x0000; // forward (up on stick = 0x0000 per CL_Pad_CalcStickAngle)
      bool saw_move_state = false;
      for (int f = 0; f < 22; ++f) {
        CL_SelectRenderCmdPtr(); CL_ClearDrawQueuesFront();
        CL_Combat_UpdateActive();
        if (p0_u8[0x1df7] == 2U || p0_u8[0x1df7] == 3U) {
          saw_move_state = true;
        }
      }
      float pos_moved[4]{}, fl_moved[4]{};
      memcpy(pos_moved, p0_u8 + 0x750U, 16U);
      memcpy(fl_moved, p0_u8 + 0x234U, 16U);
      const float move_dist = sqrtf(
          (pos_moved[0] - p0_pos[0]) * (pos_moved[0] - p0_pos[0]) +
          (pos_moved[2] - p0_pos[2]) * (pos_moved[2] - p0_pos[2]));
      uint16_t clip_move = 0U;
      memcpy(&clip_move, p0_u8 + 0x6a4U, 2U);
      assert(saw_move_state);
      assert(move_dist > 5.0f);
      assert(fabsf(pos_moved[1] - fl_moved[3]) < 1.0f);

      // Pulse Square Attack (0x0080) -> Slash Combo
      cl_globals::g_PadStickAngle[1] = -1;
      cl_globals::g_PadBtnCur[0] = 0x0080U;
      cl_globals::g_PadBtnTrigArr[0] = 0x0080U;
      CL_SelectRenderCmdPtr(); CL_ClearDrawQueuesFront();
      CL_Combat_UpdateActive();
      cl_globals::g_PadBtnTrigArr[0] = 0U;
      uint16_t clip_atk = 0U;
      memcpy(&clip_atk, p0_u8 + 0x6a4U, 2U);
      const uint8_t state_atk = p0_u8[0x1df7];
      const uint8_t sub_atk = p0_u8[0x1df9];
      assert(state_atk == 0x10U);
      assert(clip_atk == 0x0200U);
      cl_globals::g_PadBtnCur[0] = 0U;
      // Bug #12 check: holding stick cancels slash recovery at clip_len(79) - cancel_tail(46) = frame 33 (not 110+ frames)
      cl_globals::g_PadStickAngle[1] = 0x0000;
      int slash_exit_f = -1;
      for (int f = 0; f < 48; ++f) {
        CL_SelectRenderCmdPtr(); CL_ClearDrawQueuesFront();
        CL_Combat_UpdateActive();
        if (p0_u8[0x1df7] != 0x10U && slash_exit_f < 0) {
          slash_exit_f = f;
        }
      }
      assert(slash_exit_f >= 28 && slash_exit_f <= 40);
      cl_globals::g_PadStickAngle[1] = -1;

      // Pulse Cross Jump (0x0040) while holding forward -> Jump then Land on ST01 floor (also checks Bug #11 cloth stretch)
      cl_globals::g_PadStickAngle[1] = 0x0000;
      cl_globals::g_PadBtnCur[0] = 0x0040U;
      cl_globals::g_PadBtnTrigArr[0] = 0x0040U;
      bool saw_jump = false;
      float max_cloth_span = 0.0f;
      for (int f = 0; f < 6; ++f) {
        CL_SelectRenderCmdPtr(); CL_ClearDrawQueuesFront();
        CL_Combat_UpdateActive();
        cl_globals::g_PadBtnTrigArr[0] = 0U;
        if (p0_u8[0x1df7] == 4U) saw_jump = true;
      }
      cl_globals::g_PadBtnCur[0] = 0U;
      float jump_peak_y = 0.0f;
      memcpy(&jump_peak_y, p0_u8 + 0x754U, 4U);
      float min_cloth_span = 9999.0f;
      float max_cloth_xz = 0.0f;
      for (int f = 0; f < 55; ++f) {
        CL_SelectRenderCmdPtr(); CL_ClearDrawQueuesFront();
        CL_Combat_UpdateActive();
        g_mock_last_up_xmin = 99999.0f; g_mock_last_up_xmax = -99999.0f;
        g_mock_last_up_ymin = 99999.0f; g_mock_last_up_ymax = -99999.0f;
        g_mock_last_up_zmin = 99999.0f; g_mock_last_up_zmax = -99999.0f;
        CL_Cloth_RenderWrap(nullptr);
        const float sx = g_mock_last_up_xmax - g_mock_last_up_xmin;
        const float sy = g_mock_last_up_ymax - g_mock_last_up_ymin;
        const float sz = g_mock_last_up_zmax - g_mock_last_up_zmin;
        const float xz = (sx > sz) ? sx : sz;
        float py = 0.0f; memcpy(&py, p0_u8 + 0x754U, 4U);
        if (py < jump_peak_y) jump_peak_y = py;
        if (sy > max_cloth_span) max_cloth_span = sy;
        if (sy < min_cloth_span) min_cloth_span = sy;
        if (xz > max_cloth_xz) max_cloth_xz = xz;
      }
      cl_globals::g_PadStickAngle[1] = -1;
      float pos_landed[4]{};
      memcpy(pos_landed, p0_u8 + 0x750U, 16U);
      printf("[test] M3 Step 2b jump cloth spanY=[%.2f .. %.2f] maxXZ=%.2f peakY=%.1f\n",
             min_cloth_span, max_cloth_span, max_cloth_xz, jump_peak_y);
      assert(saw_jump);
      assert(max_cloth_span > 5.0f && max_cloth_span < 18.0f);
      assert(max_cloth_xz > 2.0f && max_cloth_xz < 15.0f);
      assert(fabsf(pos_landed[1] - fl_moved[3]) < 5.0f);
      printf("[test] M3 Step 2b Sieg Move(dist=%.1f clip=%u) -> Slash(st=0x%x sub=0x%x clip=%u) -> Jump(peakY=%.1f landY=%.1f) OK!\n",
             move_dist, static_cast<unsigned>(clip_move),
             static_cast<unsigned>(state_atk), static_cast<unsigned>(sub_atk),
             static_cast<unsigned>(clip_atk), jump_peak_y, pos_landed[1]);

      // M3 Step 3: Behind-the-back follow camera -> Right-stick orbit -> CamYaw sync -> R2 Reset
      float eye_before[4]{}, at_before[4]{};
      memcpy(eye_before, reinterpret_cast<const uint8_t*>(cl_globals::g_CameraWorkBuf) + 0x150U, 16U);
      memcpy(at_before, reinterpret_cast<const uint8_t*>(cl_globals::g_CameraWorkBuf) + 0x160U, 16U);
      const float dist_before = sqrtf(
          (eye_before[0] - at_before[0]) * (eye_before[0] - at_before[0]) +
          (eye_before[1] - at_before[1]) * (eye_before[1] - at_before[1]) +
          (eye_before[2] - at_before[2]) * (eye_before[2] - at_before[2]));
      assert(dist_before >= 9.0f && dist_before <= 45.0f);

      float cyaw_before = 0.0f;
      memcpy(&cyaw_before, reinterpret_cast<const uint8_t*>(cl_globals::g_MenuSlotData) + (0x00ad2e88U - 0x00ad2a38U), 4U);

      // Orbit right stick left (raw[0] = 0x10) for 20 frames -> eye + yaw must orbit
      cl_globals::g_PadAxisRaw[0] = 0x10U;
      for (int f = 0; f < 20; ++f) {
        CL_SelectRenderCmdPtr(); CL_ClearDrawQueuesFront();
        CL_Combat_UpdateActive();
      }
      cl_globals::g_PadAxisRaw[0] = 0x80U;

      float eye_orb[4]{}, cyaw_orb = 0.0f;
      memcpy(eye_orb, reinterpret_cast<const uint8_t*>(cl_globals::g_CameraWorkBuf) + 0x150U, 16U);
      memcpy(&cyaw_orb, reinterpret_cast<const uint8_t*>(cl_globals::g_MenuSlotData) + (0x00ad2e88U - 0x00ad2a38U), 4U);
      const float orb_shift = sqrtf(
          (eye_orb[0] - eye_before[0]) * (eye_orb[0] - eye_before[0]) +
          (eye_orb[2] - eye_before[2]) * (eye_orb[2] - eye_before[2]));
      assert(orb_shift > 1.5f);

      // Hold camera reset (R2 mask = g_GameConfig[3] & 0xffff = 0x0008) for 25 frames -> re-centers behind Sieg
      const uint32_t rst_mask = cl_globals::g_GameConfig[3] & 0xffffU;
      cl_globals::g_PadBtnCur[0] = rst_mask;
      cl_globals::g_PadBtnTrigArr[0] = rst_mask;
      for (int f = 0; f < 25; ++f) {
        CL_SelectRenderCmdPtr(); CL_ClearDrawQueuesFront();
        CL_Combat_UpdateActive();
        cl_globals::g_PadBtnTrigArr[0] = 0U;
      }
      cl_globals::g_PadBtnCur[0] = 0U;
      float eye_rst[4]{}, at_rst[4]{}, p_yaw_now = 0.0f;
      memcpy(eye_rst, reinterpret_cast<const uint8_t*>(cl_globals::g_CameraWorkBuf) + 0x150U, 16U);
      memcpy(at_rst, reinterpret_cast<const uint8_t*>(cl_globals::g_CameraWorkBuf) + 0x160U, 16U);
      memcpy(&p_yaw_now, p0_u8 + 0x744U, 4U);
      const float fwd_dot =
          (at_rst[0] - eye_rst[0]) * (-sinf(p_yaw_now)) +
          (at_rst[2] - eye_rst[2]) * (-cosf(p_yaw_now));
      assert(fwd_dot > 0.0f);
      printf("[test] M3 Step 3 FollowCam(dist=%.1f orbShift=%.1f cyaw=%.2f->%.2f fwdDot=%.1f) OK!\n",
             dist_before, orb_shift, cyaw_before, cyaw_orb, fwd_dot);

      // M3 Step 4: GCS script + Wave spawner + Enemy .CPC/.ALG + AI tick + Sieg sword hit/kill
      // Clear any cutscene lock and walk forward along ST01 to ensure GCS/wave spawner triggers
      uint8_t* menu_u8 = reinterpret_cast<uint8_t*>(cl_globals::g_MenuSlotData);
      uint32_t enemy_cnt = 0U;
      uint8_t* first_enemy = nullptr;
      uint8_t* first_alg_enemy = nullptr;
      auto count_enemies = [&]() {
        uint32_t head_h = 0U;
        memcpy(&head_h, menu_u8 + (0x00ad6160U - 0x00ad2a38U), 4U);
        uint32_t cnt = 0U;
        uint8_t* first = nullptr;
        uint8_t* first_alg = nullptr;
        while (head_h != 0U) {
          uint8_t* a = cl_decomp::cl_ptr32_decode<uint8_t>(head_h);
          if (!a) break;
          if (a != p0_u8 && a[0x20] == 1U) {
            if (!first) first = a;
            uint32_t alg_v = 0U;
            memcpy(&alg_v, a + 0x2b0U, 4U);
            if (!first_alg && alg_v != 0U) first_alg = a;
            ++cnt;
          }
          memcpy(&head_h, a + 0x0cU, 4U);
        }
        enemy_cnt = cnt;
        first_enemy = first;
        first_alg_enemy = first_alg;
      };
      count_enemies();
      uint32_t gcs_pc_off = 0U, gcs_wait = 0U;
      int32_t gcs_tmr = 0;
      CL_Gcs_GetDebugInfo(&gcs_pc_off, &gcs_wait, &gcs_tmr);
      printf("[test] M3 Step 4 initial enemy_cnt=%u gcsPc=0x%x wait=%u tmr=%d ad6137=0x%x ad63ea=%u p0_reg=%u waveActive=%u\n",
             static_cast<unsigned>(enemy_cnt),
             static_cast<unsigned>(gcs_pc_off),
             static_cast<unsigned>(gcs_wait),
             gcs_tmr,
             static_cast<unsigned>(menu_u8[0x00ad6137U - 0x00ad2a38U]),
             static_cast<unsigned>(menu_u8[0x00ad63eaU - 0x00ad2a38U]),
             static_cast<unsigned>(p0_u8[0x1e24U]),
             static_cast<unsigned>(cl_globals::g_EnemyTargetSlotWork[0x00b1e819U - 0x00b1e710U]));
      // Scan ST01 floor blocks for region 9 trigger tile and advance Sieg onto it so BG\G01.GCS op 0x20 wakes Wave 1
      uint8_t* p0_mut = const_cast<uint8_t*>(p0_u8);
      // Verify turning in state_run_tick works (state_walk_select_clip must not clobber kMoveParamSet0+4)
      for (int df = 0; df < 60; ++df) {
        cl_globals::g_PadStickAngle[1] = 0x0000;
        CL_SelectRenderCmdPtr(); CL_ClearDrawQueuesFront();
        CL_Combat_UpdateActive();
      }
      cl_globals::g_PadStickAngle[1] = -1;
      {
        float y_cur = 0.0f, y_tgt = 0.0f;
        memcpy(&y_cur, p0_u8 + 0x744U, 4U);
        memcpy(&y_tgt, p0_u8 + 0x1e60U, 4U);
        assert(std::fabs(y_cur - y_tgt) < 0.05f);
      }
      bool found_reg9 = false;
      for (float probe_z = -900.0f; probe_z <= 900.0f && !found_reg9; probe_z += 16.0f) {
        for (float probe_x = -600.0f; probe_x <= 600.0f && !found_reg9; probe_x += 16.0f) {
          float fl_probe[4]{};
          float pt[4] = { probe_x, -144.0f, probe_z, 1.0f };
          uint64_t f_res = CL_Stage_EvalFloor(fl_probe, pt);
          const uint8_t* tri = cl_decomp::cl_ptr32_decode<uint8_t>(static_cast<uint32_t>(f_res & 0xffffffffU));
          if (!tri) continue;
          uint32_t tw0 = 0U, tw1 = 0U;
          memcpy(&tw0, tri, 4U);
          memcpy(&tw1, tri + 4U, 4U);
          uint64_t f64 = (static_cast<uint64_t>(tw1) << 32) | tw0;
          uint8_t r = static_cast<uint8_t>((f64 >> (((f_res >> 32) & 2U) ? 0x30U : 0x20U)) & 0xffU);
          if (r == 9U) {
            found_reg9 = true;
            pt[1] = fl_probe[3];
            memcpy(p0_mut + 0x750U, pt, 16U);
            memcpy(p0_mut + 0x224U, pt, 16U);
            memcpy(p0_mut + 0x234U, fl_probe, 16U);
            p0_mut[0x1df7U] = 0U;
            p0_mut[0x1df6U] = 0U;
            for (int f = 0; f < 10; ++f) {
              CL_SelectRenderCmdPtr(); CL_ClearDrawQueuesFront();
              CL_Combat_UpdateActive();
            }
            count_enemies();
          }
        }
      }
      assert(found_reg9);
      CL_Gcs_GetDebugInfo(&gcs_pc_off, &gcs_wait, &gcs_tmr);
      // Locate a spawned mobile .ALG wave enemy (slot != 0x47 generator) if present
      uint8_t* wave_enemy = nullptr;
      {
        uint32_t hh = 0U;
        memcpy(&hh, menu_u8 + (0x00ad6160U - 0x00ad2a38U), 4U);
        while (hh != 0U) {
          uint8_t* a = cl_decomp::cl_ptr32_decode<uint8_t>(hh);
          if (!a) break;
          if (a != p0_u8 && a[0x20] == 1U) {
            uint16_t s = 0U;
            memcpy(&s, a + 0x1ceU, 2U);
            if (s != 0x47U) { wave_enemy = a; break; }
          }
          memcpy(&hh, a + 0x0cU, 4U);
        }
      }
      printf("[test] M3 Step 4 after region-9 trigger: enemy_cnt=%u waveEnemy=%p gcsPc=0x%x p0_reg=%u waveActive=%u\n",
             static_cast<unsigned>(enemy_cnt), static_cast<void*>(wave_enemy),
             static_cast<unsigned>(gcs_pc_off),
             static_cast<unsigned>(p0_u8[0x1e24U]),
             static_cast<unsigned>(cl_globals::g_EnemyTargetSlotWork[0x00b1e819U - 0x00b1e710U]));
      assert(enemy_cnt >= 2U && gcs_pc_off > 0x1d4U && wave_enemy != nullptr);
      first_enemy = wave_enemy;
      uint16_t e_slot = 0U;
      int16_t e_hp0 = 0;
      uint32_t e_alg = 0U;
      memcpy(&e_slot, first_enemy + 0x1ceU, 2U);
      memcpy(&e_hp0, first_enemy + 0x1e0cU, 2U);
      memcpy(&e_alg, first_enemy + 0x2b0U, 4U);
      assert(first_enemy[0x71c] > 0U);
      assert(e_hp0 > 0);
      assert(e_alg != 0U);
      printf("[test] M3 Step 4 GCS spawned %u enemies (wave slot=0x%x bones=%u hp=%d alg=0x%x pos=(%.1f,%.1f,%.1f))\n",
             static_cast<unsigned>(enemy_cnt), static_cast<unsigned>(e_slot),
             static_cast<unsigned>(first_enemy[0x71c]), static_cast<int>(e_hp0),
             static_cast<unsigned>(e_alg),
             *reinterpret_cast<const float*>(first_enemy + 0x750U),
             *reinterpret_cast<const float*>(first_enemy + 0x754U),
             *reinterpret_cast<const float*>(first_enemy + 0x758U));

      // Snapshot all wave enemies' initial positions so we verify active .ALG movement across the wave
      struct EnSnap { uint8_t* ptr; float x, y, z; uint32_t pc; };
      std::vector<EnSnap> snaps;
      {
        uint32_t hh = 0U;
        memcpy(&hh, menu_u8 + (0x00ad6160U - 0x00ad2a38U), 4U);
        while (hh != 0U) {
          uint8_t* a = cl_decomp::cl_ptr32_decode<uint8_t>(hh);
          if (!a) break;
          if (a != p0_u8 && a[0x20] == 1U) {
            uint16_t s = 0U;
            memcpy(&s, a + 0x1ceU, 2U);
            if (s != 0x47U) {
              uint32_t apc = 0U;
              memcpy(&apc, a + 0x29cU, 4U);
              snaps.push_back({ a,
                                *reinterpret_cast<const float*>(a + 0x750U),
                                *reinterpret_cast<const float*>(a + 0x754U),
                                *reinterpret_cast<const float*>(a + 0x758U),
                                apc });
            }
          }
          memcpy(&hh, a + 0x0cU, 4U);
        }
      }
      int total_dip_enemy = 0;
      bool saw_enemy_move = false;
      bool saw_alg_step = false;
      float max_enemy_move = 0.0f;
      int16_t p0_hp_before_enemy = 200;
      memcpy(p0_mut + 0x1e0cU, &p0_hp_before_enemy, 2U);
      {
        uint16_t zero16 = 0U;
        memcpy(p0_mut + 0x1e08U, &zero16, 2U);
        p0_mut[0x18aU] = 0U;
      }
      // Place Sieg on valid courtyard floor near the courtyard spiders (same floor y=-152 as en[4]/en[5])
      {
        float p_near[4] = { 24.0f, -152.0f, -310.0f, 1.0f };
        float fl_near[4]{};
        CL_Stage_EvalFloor(fl_near, p_near);
        if (fl_near[3] > -499.0f) {
          p_near[1] = fl_near[3];
          memcpy(p0_mut + 0x750U, p_near, 16U);
          memcpy(p0_mut + 0x224U, p_near, 16U);
          memcpy(p0_mut + 0x234U, fl_near, 16U);
        }
      }
      int16_t p0_hp_after_enemy = p0_hp_before_enemy;
      for (int f = 0; f < 1500; ++f) {
        CL_SelectRenderCmdPtr(); CL_ClearDrawQueuesFront();
        g_mock_dip_calls = 0;
        CL_Combat_UpdateActive();
        total_dip_enemy += g_mock_dip_calls;
        for (const auto& sn : snaps) {
          const float dx = *reinterpret_cast<const float*>(sn.ptr + 0x750U) - sn.x;
          const float dz = *reinterpret_cast<const float*>(sn.ptr + 0x758U) - sn.z;
          const float d = std::sqrt(dx * dx + dz * dz);
          if (d > max_enemy_move) max_enemy_move = d;
          if (d > 20.0f) saw_enemy_move = true;
          uint32_t apc = 0U;
          memcpy(&apc, sn.ptr + 0x29cU, 4U);
          if (apc != sn.pc || sn.ptr[0x1df7U] != 0U) saw_alg_step = true;
        }
        memcpy(&p0_hp_after_enemy, p0_u8 + 0x1e0cU, 2U);
        if (saw_enemy_move && saw_alg_step && p0_hp_after_enemy < p0_hp_before_enemy && f >= 60) {
          break;
        }
      }
      printf("[test] Bug #15 host verify: max_enemy_move=%.2f p0_hp=%d->%d (snaps=%zu) p0_pos=(%.1f,%.1f,%.1f) p0_18a=0x%x p0_18c=0x%x\n",
             max_enemy_move, static_cast<int>(p0_hp_before_enemy),
             static_cast<int>(p0_hp_after_enemy), snaps.size(),
             *reinterpret_cast<const float*>(p0_u8 + 0x750U),
             *reinterpret_cast<const float*>(p0_u8 + 0x754U),
             *reinterpret_cast<const float*>(p0_u8 + 0x758U),
             p0_u8[0x18aU], p0_u8[0x18cU]);
      if (p0_hp_after_enemy == p0_hp_before_enemy) {
        for (size_t i = 0; i < snaps.size() && i < 6U; ++i) {
          const uint8_t* a = snaps[i].ptr;
          printf("  en[%zu] st=%u sub=%u algSt=%u e0e=%u pos=(%.1f,%.1f,%.1f)->(%.1f,%.1f,%.1f) 1e2=%u 1db=%u\n",
                 i, a[0x1df7U], a[0x1df9U], a[0x29bU], a[0x1e0eU],
                 snaps[i].x, snaps[i].y, snaps[i].z,
                 *reinterpret_cast<const float*>(a + 0x750U),
                 *reinterpret_cast<const float*>(a + 0x754U),
                 *reinterpret_cast<const float*>(a + 0x758U),
                 *reinterpret_cast<const uint16_t*>(a + 0x1e2U), a[0x1dbU]);
        }
      }
      assert(total_dip_enemy > 10);
      assert(saw_enemy_move && saw_alg_step);
      assert(p0_hp_after_enemy < p0_hp_before_enemy);
      // Restore Sieg HP and grant brief invulnerability for subsequent sword kill test
      memcpy(p0_mut + 0x1e0cU, &p0_hp_before_enemy, 2U);
      {
        uint16_t inv16 = 600U;
        memcpy(p0_mut + 0x1e08U, &inv16, 2U);
      }
      p0_mut[0x185U] = 0U;
      p0_mut[0x18aU] = 0U;
      CL_Actor_SetState(p0_mut, 0U);
      p0_mut[0x1df6U] = 0U;

      // Bug #17 regression: stepping off the ST01 upper ledge (y=-168 -> floor y=-152) must fall under gravity (state 9 -> 5 -> 0) and remain movable
      {
        float ledge_pos[4] = { 10.0f, -168.0f, -405.0f, 1.0f };
        float fl_low[4]{};
        CL_Stage_EvalFloor(fl_low, ledge_pos);
        // Ensure we are hovering 16u above courtyard floor (-152) just like stepping off the brick ledge
        assert(fl_low[3] > -160.0f && fl_low[3] < -145.0f);
        memcpy(p0_mut + 0x750U, ledge_pos, 16U);
        memcpy(p0_mut + 0x224U, ledge_pos, 16U);
        memcpy(p0_mut + 0x234U, fl_low, 16U);
        p0_mut[0x1df7U] = 0U; p0_mut[0x1df6U] = 0U;
        bool saw_fall9 = false, saw_landed = false;
        for (int f = 0; f < 60; ++f) {
          CL_SelectRenderCmdPtr(); CL_ClearDrawQueuesFront();
          CL_Combat_UpdateActive();
          if (p0_u8[0x1df7U] == 9U) saw_fall9 = true;
          float py_now = 0.0f; memcpy(&py_now, p0_u8 + 0x754U, 4U);
          if (saw_fall9 && p0_u8[0x1df6U] == 0U && std::fabs(py_now - fl_low[3]) < 2.0f) {
            saw_landed = true;
            break;
          }
        }
        float x0 = 0.0f, y0 = 0.0f, z0 = 0.0f;
        memcpy(&x0, p0_u8 + 0x750U, 4U); memcpy(&y0, p0_u8 + 0x754U, 4U); memcpy(&z0, p0_u8 + 0x758U, 4U);
        // Now hold stick forward for 30 frames and verify Sieg walks freely (not softlocked)
        for (int f = 0; f < 30; ++f) {
          cl_globals::g_PadStickAngle[1] = 0x0000;
          CL_SelectRenderCmdPtr(); CL_ClearDrawQueuesFront();
          CL_Combat_UpdateActive();
        }
        cl_globals::g_PadStickAngle[1] = -1;
        float x1 = 0.0f, z1 = 0.0f;
        memcpy(&x1, p0_u8 + 0x750U, 4U); memcpy(&z1, p0_u8 + 0x758U, 4U);
        const float walk_d = std::sqrt((x1 - x0) * (x1 - x0) + (z1 - z0) * (z1 - z0));
        float cy17 = 0.0f; memcpy(&cy17, menu_u8 + (0x00ad2e88U - 0x00ad2a38U), 4U);
        printf("[test] Bug #17 host verify: saw_fall9=%d saw_landed=%d land_y=%.1f walk_after_land=%.2f st=%u (%.1f,%.1f)->(%.1f,%.1f) cyaw=%.2f p18a=0x%x\n",
               static_cast<int>(saw_fall9), static_cast<int>(saw_landed), y0, walk_d,
               static_cast<unsigned>(p0_u8[0x1df7U]), x0, z0, x1, z1, cy17,
               static_cast<unsigned>(p0_u8[0x18aU]));
        fflush(stdout);
        assert(saw_fall9 && saw_landed && walk_d > 10.0f);
      }

      // Bug #19 regression: camera follow wall collision & corner orbit on ST01 must use cam+0x00,
      // preserve cam+0xa4 yaw velocity across UpdateFollow, and avoid false 9.6f corner slam.
      {
        const uint32_t cam_h19 = cl_globals::g_CameraCtrlPtr;
        uint8_t* cam19 = cl_decomp::cl_ptr32_decode<uint8_t>(cam_h19);
        assert(cam19 != nullptr);
        uint8_t cam_bak[0x400]{}, p0_bak[0x2000]{};
        memcpy(cam_bak, cam19, sizeof(cam_bak));
        memcpy(p0_bak, p0_u8, sizeof(p0_bak));
        const uint16_t raw_bak0 = cl_globals::g_PadAxisRaw[0];
        const uint16_t raw_bak1 = cl_globals::g_PadAxisRaw[1];

        auto setup_cam19 = [&](float sx, float sy, float sz, float syaw, float cyaw) {
          float ppos[4] = { sx, sy, sz, 1.0f };
          memcpy(p0_mut + 0x750U, ppos, 16U);
          memcpy(p0_mut + 0x224U, ppos, 16U);
          memcpy(p0_mut + 0x744U, &syaw, 4U);
          memcpy(p0_mut + 0x240U, &sy, 4U);
          const int16_t sa = -1;
          memcpy(p0_mut + 0x1e5cU, &sa, 2U);
          p0_mut[0x1df7U] = 3U;
          float init_at[4] = { sx, sy - 13.0f, sz, 1.0f };
          for (uint32_t o : { 0x00U, 0x10U, 0x20U, 0x30U }) memcpy(cam19 + o, init_at, 16U);
          const float d32 = 32.0f, p21 = 0.21f;
          for (uint32_t o : { 0x124U, 0x128U, 0x12cU, 0x130U, 0x138U }) memcpy(cam19 + o, &d32, 4U);
          for (uint32_t o : { 0x60U, 0x70U, 0x134U }) memcpy(cam19 + o, &p21, 4U);
          memcpy(cam19 + 0x64U, &cyaw, 4U);
          memcpy(cam19 + 0x74U, &cyaw, 4U);
          float z = 0.0f;
          for (uint32_t o : { 0xa0U, 0xa4U, 0xa8U, 0xc0U, 0xc8U, 0xf0U, 0xf4U, 0xf8U, 0x100U, 0x104U, 0x108U, 0x11cU, 0x120U }) {
            memcpy(cam19 + o, &z, 4U);
          }
          uint16_t uz = 0U;
          memcpy(cam19 + 0xe4U, &uz, 2U); memcpy(cam19 + 0xe6U, &uz, 2U); memcpy(cam19 + 0xe8U, &uz, 2U);
          cam19[0xd8U] = cam19[0xd9U] = cam19[0xdaU] = cam19[0xecU] = cam19[0xeeU] = 0U;
          cam19[0x374U] = cam19[0x375U] = cam19[0x376U] = cam19[0x377U] = cam19[0x378U] = 0U;
          cl_globals::g_PadAxisRaw[0] = 0x80U;
          cl_globals::g_PadAxisRaw[1] = 0x80U;
        };

        // Case A: walk along ST01 west wall (-105, -152, -450) with camera behind toward -X wall -> wall check clamps cam+0x12c < 40.5 and cam+0x20 tracks cam+0x00
        setup_cam19(-105.0f, -152.0f, -450.0f, -1.57f, 1.57f);
        float px_w = -105.0f;
        for (int f = 0; f < 8; ++f) {
          px_w -= 0.7f;
          memcpy(p0_mut + 0x750U, &px_w, 4U);
          CL_Camera_UpdateFollow();
        }
        float d12c_west = 0.0f, d124_west = 0.0f, at20_x = 0.0f, pos00_x = 0.0f, ex_w = 0.0f;
        memcpy(&d12c_west, cam19 + 0x12cU, 4U);
        memcpy(&d124_west, cam19 + 0x124U, 4U);
        memcpy(&at20_x, cam19 + 0x20U, 4U);
        memcpy(&pos00_x, cam19 + 0x00U, 4U);
        memcpy(&ex_w, cam19 + 0x40U, 4U);
        printf("[test] Bug #19 CaseA: d12c=%.2f d124=%.2f at20_x=%.2f pos00_x=%.2f eye_x=%.2f\n",
               d12c_west, d124_west, at20_x, pos00_x, ex_w);
        assert(d12c_west >= 9.6f && d12c_west < 40.5f);
        assert(at20_x < -106.5f && std::fabs(at20_x - pos00_x) < 3.5f);

        // Case B: walk & orbit at ST01 corner (-102, -152, -455) with right stick 0x20 -> must NOT false-clamp dist to 9.6f
        setup_cam19(-102.0f, -152.0f, -455.0f, -0.8f, -0.8f + 3.14159265f);
        cl_globals::g_PadAxisRaw[0] = 0x20U;
        float corner_min_d = 999.0f;
        for (int f = 0; f < 15; ++f) {
          float px_c = -102.0f + static_cast<float>(f + 1) * 0.3f;
          float pz_c = -455.0f + static_cast<float>(f + 1) * 0.4f;
          memcpy(p0_mut + 0x750U, &px_c, 4U);
          memcpy(p0_mut + 0x758U, &pz_c, 4U);
          CL_Camera_UpdateFollow();
          float dnow = 0.0f; memcpy(&dnow, cam19 + 0x12cU, 4U);
          if (dnow < corner_min_d) corner_min_d = dnow;
        }
        printf("[test] Bug #19 CaseB: corner_min_d=%.2f\n", corner_min_d);
        fflush(stdout);
        assert(corner_min_d > 15.0f && corner_min_d < 42.5f);

        // Case C: hold stick_ang=0x40 > 5 frames -> cam+0xa4 yaw velocity accelerates smoothly (not clobbered by 0xa0+i*4 loop)
        setup_cam19(-15.0f, -145.0f, -474.5f, 1.57f, -0.84f);
        const int16_t stick_r = 0x40;
        memcpy(p0_mut + 0x1e5cU, &stick_r, 2U);
        for (int f = 0; f < 8; ++f) {
          float px_a = -15.0f + static_cast<float>(f + 1) * 0.5f;
          memcpy(p0_mut + 0x750U, &px_a, 4U);
          CL_Camera_UpdateFollow();
        }
        float ca4_now = 0.0f, c64_now = 0.0f;
        memcpy(&ca4_now, cam19 + 0xa4U, 4U);
        memcpy(&c64_now, cam19 + 0x64U, 4U);
        assert(std::fabs(ca4_now - 0.00069813f) < 1e-4f);
        printf("[test] Bug #19 host verify: west_d=%.2f corner_min_d=%.2f ca4=%.6f c64=%.4f OK!\n",
               d12c_west, corner_min_d, ca4_now, c64_now);

        cl_globals::g_PadAxisRaw[0] = raw_bak0;
        cl_globals::g_PadAxisRaw[1] = raw_bak1;
        memcpy(cam19, cam_bak, sizeof(cam_bak));
        memcpy(p0_mut, p0_bak, sizeof(p0_bak));
      }

      auto is_actor_alive_in_list = [&](const uint8_t* target) -> bool {
        uint32_t hh = 0U;
        memcpy(&hh, menu_u8 + (0x00ad6160U - 0x00ad2a38U), 4U);
        while (hh != 0U) {
          const uint8_t* a = cl_decomp::cl_ptr32_decode<uint8_t>(hh);
          if (!a) break;
          if (a == target) return true;
          memcpy(&hh, a + 0x0cU, 4U);
        }
        return false;
      };

      // Pulse Square Attack keeping Sieg in range until enemy takes damage, dies, disintegrates, emits Soul Orbs, and awards EXP
      const uint32_t saved_assist_m3 = cl_globals::g_CombatAssistFlags;
      cl_globals::g_CombatAssistFlags = 0x00000723U;
      float e_pos0[4]{}, fl_en[4]{};
      p0_mut[0x1df7U] = 0U; p0_mut[0x1df9U] = 0U; p0_mut[0x1df6U] = 0U; p0_mut[0x1daU] = 0U;
      int16_t e_hp_after = e_hp0;
      bool saw_damage = false;
      bool saw_kill = false;
      bool saw_disintegrate_d5_2 = false;
      bool saw_orb_budget = false;
      int max_active_orbs = 0;
      bool saw_orb_homing = false;
      bool saw_orb_collect_flash = false;
      auto sample_orbs_and_enemy = [&]() -> int {
        if (is_actor_alive_in_list(first_enemy)) {
          if (first_enemy[0x1d5U] == 2U) saw_disintegrate_d5_2 = true;
          uint32_t orb_rem = 0U;
          memcpy(&orb_rem, first_enemy + 0x1e4cU, 4U);
          if (orb_rem > 0U) saw_orb_budget = true;
        }
        int active_orbs = 0;
        for (int oi = 0; oi < 64; ++oi) {
          const uint8_t* o = cl_globals::g_Unk00ace1c8 + static_cast<size_t>(oi) * 0x40U;
          if (static_cast<int8_t>(o[0]) >= 0) {
            ++active_orbs;
            if (o[0] >= 0x30U) saw_orb_homing = true;
          }
        }
        if (active_orbs > max_active_orbs) max_active_orbs = active_orbs;
        for (int fi = 0; fi < 16; ++fi) {
          int16_t flife = 0;
          memcpy(&flife, cl_globals::g_Unk00acb0b8 + static_cast<size_t>(fi) * 0x10U + 0x0cU, 2U);
          if (flife > 0) saw_orb_collect_flash = true;
        }
        return active_orbs;
      };
      for (int swing = 0; swing < 18 && !saw_kill; ++swing) {
        if (!is_actor_alive_in_list(first_enemy)) { saw_damage = true; saw_kill = true; break; }
        memcpy(e_pos0, first_enemy + 0x750U, 16U);
        float p_step[4] = { e_pos0[0], e_pos0[1], e_pos0[2] + 10.0f, 1.0f };
        CL_Stage_EvalFloor(fl_en, p_step);
        if (fl_en[3] > -499.0f) p_step[1] = fl_en[3];
        else memcpy(fl_en, first_enemy + 0x234U, 16U);
        memcpy(p0_mut + 0x750U, p_step, 16U);
        memcpy(p0_mut + 0x224U, p_step, 16U);
        memcpy(p0_mut + 0x234U, fl_en, 16U);
        float dx = e_pos0[0] - p_step[0];
        float dz = e_pos0[2] - p_step[2];
        float yaw_to = atan2f(-dx, -dz);
        memcpy(p0_mut + 0x744U, &yaw_to, 4U);
        memcpy(p0_mut + 0x1dd4U, &yaw_to, 4U);
        // Let Sieg return to idle between swings if still recovering so next slash starts cleanly
        for (int wait_f = 0; wait_f < 25 && p0_u8[0x1df7U] != 0U; ++wait_f) {
          CL_SelectRenderCmdPtr(); CL_ClearDrawQueuesFront();
          CL_Combat_UpdateActive();
          (void)sample_orbs_and_enemy();
        }
        if (!is_actor_alive_in_list(first_enemy)) { saw_damage = true; saw_kill = true; e_hp_after = 0; break; }
        cl_globals::g_PadBtnCur[0] = 0x0080U;
        cl_globals::g_PadBtnTrigArr[0] = 0x0080U;
        for (int f = 0; f < 28; ++f) {
          CL_SelectRenderCmdPtr(); CL_ClearDrawQueuesFront();
          CL_Combat_UpdateActive();
          cl_globals::g_PadBtnTrigArr[0] = 0U;
          (void)sample_orbs_and_enemy();
          if (!is_actor_alive_in_list(first_enemy)) {
            saw_damage = true;
            saw_kill = true;
            e_hp_after = 0;
            break;
          }
          memcpy(&e_hp_after, first_enemy + 0x1e0cU, 2U);
          if (e_hp_after < e_hp0) saw_damage = true;
          if (e_hp_after <= 0) saw_kill = true;
        }
        cl_globals::g_PadBtnCur[0] = 0U;
      }
      // Run ticks after fatal blow so death disintegration completes, Soul Orbs home in & collect, and enemy frees cleanly
      for (int f = 0; f < 180; ++f) {
        CL_SelectRenderCmdPtr(); CL_ClearDrawQueuesFront();
        CL_Combat_UpdateActive();
        const int active_orbs = sample_orbs_and_enemy();
        if (!is_actor_alive_in_list(first_enemy) && saw_orb_collect_flash && active_orbs == 0) {
          break;
        }
      }
      cl_globals::g_CombatAssistFlags = saved_assist_m3;
      uint32_t exp_after_kill = 0U, kill_cnt = 0U, exp_global = 0U;
      memcpy(&exp_after_kill, mc + 0x64U, 4U);
      memcpy(&kill_cnt, menu_u8 + (0x00ad6354U - 0x00ad2a38U), 4U);
      memcpy(&exp_global, menu_u8 + (0x00ad6358U - 0x00ad2a38U), 4U);
      if (!(saw_damage && saw_kill && exp_after_kill > 0U && saw_disintegrate_d5_2 &&
            saw_orb_budget && max_active_orbs > 0 && saw_orb_homing && saw_orb_collect_flash)) {
        printf("[DBG-KILL] hp=%d->%d alive=%d saw_dmg=%d saw_kill=%d d5_2=%d orb_bud=%d max_orbs=%d homing=%d flash=%d exp_mc64=%u exp_glob=%u kills=%u slot_mode=%u en_st=%u en_inv=%u p0_st=%u\n",
               static_cast<int>(e_hp0), static_cast<int>(e_hp_after),
               is_actor_alive_in_list(first_enemy) ? 1 : 0,
               saw_damage ? 1 : 0, saw_kill ? 1 : 0,
               saw_disintegrate_d5_2 ? 1 : 0, saw_orb_budget ? 1 : 0,
               max_active_orbs, saw_orb_homing ? 1 : 0, saw_orb_collect_flash ? 1 : 0,
               static_cast<unsigned>(exp_after_kill), static_cast<unsigned>(exp_global),
               static_cast<unsigned>(kill_cnt), static_cast<unsigned>(mc[0x0eU]),
               is_actor_alive_in_list(first_enemy) ? first_enemy[0x1df7] : 99U,
               is_actor_alive_in_list(first_enemy) ? *reinterpret_cast<const uint16_t*>(first_enemy + 0x1e08U) : 99U,
               static_cast<unsigned>(p0_u8[0x1df7U]));
      }
      assert(saw_damage && saw_kill && exp_after_kill > 0U);
      assert(saw_disintegrate_d5_2 && saw_orb_budget && max_active_orbs > 0 && saw_orb_homing && saw_orb_collect_flash);
      printf("[test] M3 Step 4 Sword Hit + Disintegrate(0x491e50) + SoulOrbs(max=%d,homing=1,collect=1) + Enemy AI/Kill OK (hp %d -> %d, killed=%d, exp=%u, moved=%d, enemy_DIP=%d)!\n",
             max_active_orbs, static_cast<int>(e_hp0), static_cast<int>(e_hp_after),
             saw_kill ? 1 : 0, static_cast<unsigned>(exp_after_kill),
             saw_enemy_move ? 1 : 0, total_dip_enemy);

      // Step 5: Legion summon (Thanatos 0x29), AI combat, Recall, and Guilt (0x20) summon
      p0_mut[0x1df7U] = 0U; p0_mut[0x1df6U] = 0U; p0_mut[0x1d3U] = 0U;
      p0_mut[0x18cU] = 0xffU; // prevent wandering spider from interrupting summon cast frames 1..19
      mc[0x04] = 1U;
      mc[0x06] = 7U; // Thanatos
      mc[0x02] = 0U;
      cl_globals::g_PadBtnCur[0] = 0x0004U;
      cl_globals::g_PadBtnTrigArr[0] = 0x0004U;
      uint8_t* thanatos = nullptr;
      int legion_dip = 0;
      for (int f = 0; f < 45; ++f) {
        CL_SelectRenderCmdPtr(); CL_ClearDrawQueuesFront();
        g_mock_dip_calls = 0;
        CL_Combat_UpdateActive();
        cl_globals::g_PadBtnTrigArr[0] = 0U;
        if (f >= 4) cl_globals::g_PadBtnCur[0] = 0U;
        legion_dip += g_mock_dip_calls;
        if (!thanatos) {
          uint32_t hh = 0U;
          memcpy(&hh, menu_u8 + (0x00ad6160U - 0x00ad2a38U), 4U);
          while (hh != 0U) {
            uint8_t* a = cl_decomp::cl_ptr32_decode<uint8_t>(hh);
            if (!a) break;
            uint16_t s = 0U;
            memcpy(&s, a + 0x1ceU, 2U);
            if (a != p0_u8 && s >= 0x20U && s <= 0x2aU) {
              thanatos = a;
              break;
            }
            memcpy(&hh, a + 0x0cU, 4U);
          }
        }
      }
      assert(menu_u8[0x00ad2e91U - 0x00ad2a38U] == 1U);
      assert(thanatos != nullptr);
      assert(thanatos[0x71c] > 0U);
      assert(legion_dip > 40);
      uint16_t th_slot = 0U;
      memcpy(&th_slot, thanatos + 0x1ceU, 2U);
      assert(th_slot == 0x29U);
      printf("[test] M3 Step 5 Thanatos Summon OK (slot=0x%x bones=%u state=%u dip=%d pos=(%.1f,%.1f,%.1f))!\n",
             static_cast<unsigned>(th_slot), static_cast<unsigned>(thanatos[0x71c]),
             static_cast<unsigned>(thanatos[0x1df7]), legion_dip,
             *reinterpret_cast<const float*>(thanatos + 0x750U),
             *reinterpret_cast<const float*>(thanatos + 0x754U),
             *reinterpret_cast<const float*>(thanatos + 0x758U));

      // Task (E) regression: Thanatos (0x29) must stay leashed to Sieg across multiple enemy
      // strikes/returns and Sieg movement (no teleport-to-origin or infinite sub=5 loop).
      {
        // (1) CL_Legion_GetModelSlotById(0x20..0x2a) must return 0 (no OOB read)
        for (int32_t cid = 0x20; cid <= 0x2a; ++cid) {
          assert(CL_Legion_GetModelSlotById(cid) == 0U);
        }
        // (2) Find primary Thanatos unit u0 (act[0x21] == 0)
        uint8_t* th0 = nullptr;
        {
          uint32_t hh = 0U;
          memcpy(&hh, menu_u8 + (0x00ad6160U - 0x00ad2a38U), 4U);
          while (hh != 0U) {
            uint8_t* a = cl_decomp::cl_ptr32_decode<uint8_t>(hh);
            if (!a) break;
            uint16_t s = 0U;
            memcpy(&s, a + 0x1ceU, 2U);
            if (a != p0_u8 && s == 0x29U && a[0x21] == 0U) {
              th0 = a;
              break;
            }
            memcpy(&hh, a + 0x0cU, 4U);
          }
        }
        assert(th0 != nullptr);
        const float init_gx = *reinterpret_cast<const float*>(th0 + 0x254U);
        const float init_gz = *reinterpret_cast<const float*>(th0 + 0x25cU);
        float max_dist_sieg = 0.0f;
        float max_idle_dist = 0.0f;
        float min_origin_dist = 1e9f;
        int strike_cycles = 0;
        int idle_frames = 0;
        int sub5_frames = 0;
        bool in_strike = false;
        bool goal_updated = false;
        for (int f = 0; f < 460; ++f) {
          CL_SelectRenderCmdPtr(); CL_ClearDrawQueuesFront();
          CL_Combat_UpdateActive();
          const float px = *reinterpret_cast<const float*>(p0_u8 + 0x750U);
          const float pz = *reinterpret_cast<const float*>(p0_u8 + 0x758U);
          const float tx = *reinterpret_cast<const float*>(th0 + 0x750U);
          const float tz = *reinterpret_cast<const float*>(th0 + 0x758U);
          const float gx = *reinterpret_cast<const float*>(th0 + 0x254U);
          const float gz = *reinterpret_cast<const float*>(th0 + 0x25cU);
          const float d_sieg = sqrtf((tx - px) * (tx - px) + (tz - pz) * (tz - pz));
          const float d_orig = sqrtf(tx * tx + tz * tz);
          if (d_sieg > max_dist_sieg) max_dist_sieg = d_sieg;
          if (d_orig < min_origin_dist) min_origin_dist = d_orig;
          if (fabsf(gx - init_gx) > 0.5f || fabsf(gz - init_gz) > 0.5f) goal_updated = true;
          const uint8_t st = th0[0x1df7];
          const uint8_t sub = th0[0x1df9];
          if (st == 16U && sub == 8U) {
            if (!in_strike) { in_strike = true; ++strike_cycles; }
          } else {
            in_strike = false;
          }
          if (st == 0U) {
            ++idle_frames;
            if (d_sieg > max_idle_dist) max_idle_dist = d_sieg;
          }
          if (st == 16U && sub == 5U) {
            ++sub5_frames;
          }
        }
        assert(strike_cycles >= 2);
        assert(idle_frames >= 60);
        assert(goal_updated);
        assert(min_origin_dist > 150.0f);
        assert(max_idle_dist < 45.0f);
        assert(max_dist_sieg < 120.0f);
        assert(sub5_frames == 0);
        printf("[test] Task (E) Thanatos multi-enemy leash OK (strikes=%d idle_f=%d sub5=%d max_d=%.1f idle_d=%.1f min_orig=%.1f)!\n",
               strike_cycles, idle_frames, sub5_frames, max_dist_sieg, max_idle_dist, min_origin_dist);
      }

      // Recall Thanatos via L1 trigger and let 100-frame guard wait (0xad2e94) count down
      p0_mut[0x1df7U] = 0U;
      p0_mut[0x1df6U] = 0U;
      cl_globals::g_PadBtnCur[0] = 0x0004U;
      cl_globals::g_PadBtnTrigArr[0] = 0x0004U;
      for (int f = 0; f < 105; ++f) {
        CL_SelectRenderCmdPtr(); CL_ClearDrawQueuesFront();
        CL_Combat_UpdateActive();
        cl_globals::g_PadBtnTrigArr[0] = 0U;
        if (f >= 4) cl_globals::g_PadBtnCur[0] = 0U;
      }
      assert(menu_u8[0x00ad2e91U - 0x00ad2a38U] == 0U);
      assert(menu_u8[0x00ad2e94U - 0x00ad2a38U] == 0U && menu_u8[0x00ad2e95U - 0x00ad2a38U] == 0U);

      // Verify Guilt (leg_id=0 -> slot 0x20) squadron summon
      mc[0x06] = 0U;
      CL_Cpc_LoadSlot(0x20);
      p0_mut[0x1df7U] = 0U;
      p0_mut[0x1df6U] = 0U;
      cl_globals::g_PadBtnCur[0] = 0x0004U;
      cl_globals::g_PadBtnTrigArr[0] = 0x0004U;
      uint8_t* guilt = nullptr;
      for (int f = 0; f < 25; ++f) {
        CL_SelectRenderCmdPtr(); CL_ClearDrawQueuesFront();
        CL_Combat_UpdateActive();
        cl_globals::g_PadBtnTrigArr[0] = 0U;
        if (f >= 4) cl_globals::g_PadBtnCur[0] = 0U;
        if (!guilt) {
          uint32_t hh = 0U;
          memcpy(&hh, menu_u8 + (0x00ad6160U - 0x00ad2a38U), 4U);
          while (hh != 0U) {
            uint8_t* a = cl_decomp::cl_ptr32_decode<uint8_t>(hh);
            if (!a) break;
            uint16_t s = 0U;
            memcpy(&s, a + 0x1ceU, 2U);
            if (a != p0_u8 && s == 0x20U) {
              guilt = a;
              break;
            }
            memcpy(&hh, a + 0x0cU, 4U);
          }
        }
      }
      p0_mut[0x18cU] = 0U;
      assert(menu_u8[0x00ad2e91U - 0x00ad2a38U] == 1U);
      assert(guilt != nullptr && guilt[0x71c] > 0U);
      printf("[test] M3 Step 5 Guilt Squad Summon OK (slot=0x20 bones=%u summoned=%u)!\n",
             static_cast<unsigned>(guilt[0x71c]),
             static_cast<unsigned>(menu_u8[0x00ad2e9cU - 0x00ad2a38U]));

      // =====================================================================
      // M3 Step 6: Original FX (Slash Ribbon, Soul Crest, Sparks, Dust, Shockwave)
      // + Combo chain (6->7->8->9) & Jump / Double-Jump / Air-Slash verification
      // =====================================================================
      {
        // Recall Guilt and reset FX cleanly (let summon/crit freeze-frame 0xad63cd/0xad63ed finish first)
        p0_mut[0x1df7U] = 0U;
        p0_mut[0x1df6U] = 0U;
        p0_mut[0x1d3U] = 0U;
        p0_mut[0x1d4U] = 0U;
        p0_mut[0x18cU] = 0xffU; // prevent wandering spider from interrupting recall cast (same as line 2255)
        for (int f = 0; f < 65 && (menu_u8[0x00ad63cdU - 0x00ad2a38U] != 0U || menu_u8[0x00ad63edU - 0x00ad2a38U] != 0U); ++f) {
          CL_SelectRenderCmdPtr(); CL_ClearDrawQueuesFront();
          CL_Combat_UpdateActive();
        }
        p0_mut[0x1df7U] = 0U;
        p0_mut[0x1df6U] = 0U;
        cl_globals::g_PadBtnCur[0] = 0x0004U;
        cl_globals::g_PadBtnTrigArr[0] = 0x0004U;
        for (int f = 0; f < 105; ++f) {
          CL_SelectRenderCmdPtr(); CL_ClearDrawQueuesFront();
          CL_Combat_UpdateActive();
          cl_globals::g_PadBtnTrigArr[0] = 0U;
          if (f >= 4) cl_globals::g_PadBtnCur[0] = 0U;
        }
        p0_mut[0x18cU] = 0U;

        // Verify ground slash combo chain (Square pulses) spawns slash trail & draws FX
        float h_out[4]{};
        const float hp0[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
        const float hp1[4] = { 10.0f, 4.0f, 2.0f, 1.0f };
        const float hd0[4] = { 0.0f, 2.0f, 0.0f, 0.0f };
        const float hd1[4] = { 0.0f, -2.0f, 0.0f, 0.0f };
        CL_Fx_HermiteEval(h_out, hp0, hd0, hp1, hd1, 0.5f);
        assert(h_out[0] > 4.9f && h_out[0] < 5.1f);

        p0_mut[0x1df7U] = 0U;
        p0_mut[0x1df6U] = 0U;
        {
          uint16_t inv16 = 120U; // prevent wandering Step-4 spiders from interrupting combo test (same as line 2321)
          memcpy(p0_mut + 0x1e08U, &inv16, 2U);
        }
        CL_FxTask_ResetAll();
        CL_Fx_CreateSoulCrest(p0_mut);
        uint8_t max_combo_sub = 0U;
        bool saw_slash_trail_fx = false;
        const uint32_t fx_draws_before = CL_Fx_GetDrawCount();
        for (int f = 0; f < 100; ++f) {
          if (f == 2 || f == 20 || f == 40 || f == 60) {
            cl_globals::g_PadBtnCur[0] = 0x0080U; // Square attack
            cl_globals::g_PadBtnTrigArr[0] = 0x0080U;
          } else {
            cl_globals::g_PadBtnTrigArr[0] = 0U;
            if ((f % 20) > 6) cl_globals::g_PadBtnCur[0] = 0U;
          }
          g_mock_draw_calls = 0;
          CL_SelectRenderCmdPtr(); CL_ClearDrawQueuesFront();
          CL_Combat_RunTick();
          if (p0_u8[0x1df7] == 0x10U && p0_u8[0x1df9] >= 6U && p0_u8[0x1df9] <= 10U) {
            if (p0_u8[0x1df9] > max_combo_sub) max_combo_sub = p0_u8[0x1df9];
          }
          if (*reinterpret_cast<const uint32_t*>(cl_globals::g_PlayerWorkVars + (0x00681358U - 0x00681320U)) != 0U) {
            saw_slash_trail_fx = true;
          }
        }
        const uint32_t fx_draw_calls = CL_Fx_GetDrawCount() - fx_draws_before;
        assert(max_combo_sub >= 7U);
        assert(saw_slash_trail_fx);
        assert(fx_draw_calls > 0U);

        // Verify original Hit Spark (0x0049b990), Land Dust (0x00494a90), Shockwave (0x004a61e0), Soul Orb (0x004faa10)
        const uint32_t fx_before = CL_Fx_GetActiveCount();
        const float fx_pos[4] = { 10.0f, -144.0f, -440.0f, 1.0f };
        const float fx_dir[4] = { 0.0f, 0.0f, 1.0f, 0.0f };
        CL_Fx_DispatchHitSpark(fx_pos, fx_dir, p0_mut, 1U);
        CL_Fx_SpawnLandDust(fx_pos);
        CL_Fx_SpawnShockwave(fx_pos);
        CL_SoulOrb_Spawn(fx_pos, nullptr, 1);
        assert(CL_Fx_GetActiveCount() >= fx_before + 3U);

        const uint32_t fx_d0 = CL_Fx_GetDrawCount();
        const int colorop2x_before = g_mock_colorop0_5_calls;
        const int bound_tex_before = g_mock_bound_tex_cnt;
        CL_SelectRenderCmdPtr(); CL_ClearDrawQueuesFront();
        CL_Combat_RunTick();
        assert(CL_Fx_GetDrawCount() >= fx_d0 + 4U);
        assert(g_mock_colorop0_5_calls > colorop2x_before); // skybox/stage tiles with FVF 0x40 use MODULATE2X
        assert(g_mock_bound_tex_cnt > bound_tex_before);    // FX slash/burst bind PERM_CL8/AddTex instead of white fallback
        g_mock_tex_enable = prev_m3_mock_tex;

        // Let bursts retire cleanly
        for (int f = 0; f < 32; ++f) {
          CL_SelectRenderCmdPtr(); CL_ClearDrawQueuesFront();
          CL_Combat_UpdateActive();
        }
        assert(CL_Fx_GetActiveCount() >= 1U); // persistent Soul Crest remains

        // Verify Jump -> Air Slash, and (with Hatred Assist Crest) Double Jump (0x23e)
        {
          uint16_t inv16 = 600U;
          memcpy(p0_mut + 0x1e08U, &inv16, 2U);
          float p_gnd[4] = { 10.0f, -152.0f, -380.0f, 1.0f };
          float fl_gnd[4]{};
          CL_Stage_EvalFloor(fl_gnd, p_gnd);
          if (fl_gnd[3] > -499.0f) {
            p_gnd[1] = fl_gnd[3];
            memcpy(p0_mut + 0x750U, p_gnd, 16U);
            memcpy(p0_mut + 0x224U, p_gnd, 16U);
            memcpy(p0_mut + 0x234U, fl_gnd, 16U);
          }
        }
        CL_Actor_SetState(p0_mut, 0U);
        p0_mut[0x1df6U] = 0U;
        cl_globals::g_PadBtnCur[0] = 0U;
        cl_globals::g_PadBtnTrigArr[0] = 0U;
        bool saw_jump = false, saw_air_slash = false;
        for (int f = 0; f < 80; ++f) {
          if (f == 1) {
            cl_globals::g_PadBtnCur[0] = 0x0040U; // Cross jump
            cl_globals::g_PadBtnTrigArr[0] = 0x0040U;
          } else if (f == 14) {
            cl_globals::g_PadBtnCur[0] = 0x0080U; // Square mid-air slash
            cl_globals::g_PadBtnTrigArr[0] = 0x0080U;
          } else {
            cl_globals::g_PadBtnTrigArr[0] = 0U;
            cl_globals::g_PadBtnCur[0] = 0U;
          }
          CL_SelectRenderCmdPtr(); CL_ClearDrawQueuesFront();
          CL_Combat_RunTick();
          if (p0_u8[0x1df7] == 4U) saw_jump = true;
          if (p0_u8[0x1df7] == 0x10U && (p0_u8[0x1df9] == 0x0dU || p0_u8[0x1df9] == 0x0eU)) {
            saw_air_slash = true;
          }
        }
        assert(saw_jump && saw_air_slash);

        // Enable Hatred assist crest (bit 5 -> shift 20, mask 8) and test Double Jump (clip 0x23e)
        uint32_t saved_mc34 = 0U;
        memcpy(&saved_mc34, mc + 0x34, 4U);
        const uint32_t djump_mc34 = saved_mc34 | (8U << (5U * 4U));
        memcpy(mc + 0x34, &djump_mc34, 4U);
        p0_mut[0x1df7U] = 0U;
        p0_mut[0x1df6U] = 0U;
        bool saw_double_jump = false;
        for (int f = 0; f < 90; ++f) {
          if (f == 1 || f == 22) {
            cl_globals::g_PadBtnCur[0] = 0x0040U;
            cl_globals::g_PadBtnTrigArr[0] = 0x0040U;
          } else {
            cl_globals::g_PadBtnTrigArr[0] = 0U;
            cl_globals::g_PadBtnCur[0] = 0U;
          }
          CL_SelectRenderCmdPtr(); CL_ClearDrawQueuesFront();
          CL_Combat_RunTick();
          uint16_t cur_clip = 0U;
          memcpy(&cur_clip, p0_u8 + 0x6a4U, 2U);
          if (p0_u8[0x1df7] == 4U && cur_clip == 0x23eU) saw_double_jump = true;
        }
        memcpy(mc + 0x34, &saved_mc34, 4U);
        assert(saw_double_jump);
        printf("[test] M3 Step 6 FX & Combo/DoubleJump/AirSlash OK (max_combo_sub=%u fx_draws=%u)!\n",
               static_cast<unsigned>(max_combo_sub), static_cast<unsigned>(fx_draw_calls));

        // Step 7: HUD (LIFE/SOUL/EXP/SMASH + Circular Minimap RMAP01.BIN)
        assert(CL_Hud_ApproachI32(100, 150, 20) == 120);
        assert(CL_Hud_ApproachI32(145, 150, 20) == 150);
        assert(CL_Hud_ApproachI32(100, 85, 20) == 85);
        {
          uint8_t anim_slot[3]{};
          CL_Hud_SetAnimPreset(anim_slot, 2);
          assert(anim_slot[0] == 2U && anim_slot[1] == 16U && anim_slot[2] == 64U);
          cl_globals::g_LoopFrameCounter = 0U;
          CL_Hud_TickAnimSlot(anim_slot);
          assert(anim_slot[1] == 15U && anim_slot[2] == 61U);
          CL_Hud_ClearAnimSlot(anim_slot);
          assert(anim_slot[0] == 0U && anim_slot[1] == 0U && anim_slot[2] == 0U);

          assert(cl_globals::g_MinimapRmapBin_006736b0[27 * 32 + 13] == 0x2fU);
          assert(cl_globals::g_MinimapRmapBin_006736b0[27 * 32 + 14] == 0x30U);

          // Verify exact minimap coords against ChaosLegion.exe (0x00414090 + 0x00414440 + 0x00415470)
          // for ST01 start pos (-96, -144, -744): px=232.0, py=442.0.
          float saved_p0_pos[4]{};
          memcpy(saved_p0_pos, p0_mut + 0x750U, 16U);
          const float mm_ref_pos[4] = { -96.0f, -144.0f, -744.0f, 1.0f };
          memcpy(p0_mut + 0x750U, mm_ref_pos, 16U);
          CL_SelectRenderCmdPtr(); CL_ClearDrawQueuesFront();
          cl_globals::g_HudDrawActive_00673400 = 0U;
          CL_Hud_Update0040efc0(cl_globals::g_Player0Buf);
          assert(cl_globals::g_HudDrawActive_00673400 == 1U);
          CL_Minimap_ComputeBounds00414440(cl_globals::g_MinimapWorkBuf_00673410);
          CL_Minimap_DrawAllActors(cl_globals::g_MinimapWorkBuf_00673410, p0_u8);
          float mm_px = 0.0f, mm_py = 0.0f;
          memcpy(&mm_px, reinterpret_cast<const uint8_t*>(cl_globals::g_MinimapWorkBuf_00673410) + 0x3cU, 4U);
          memcpy(&mm_py, reinterpret_cast<const uint8_t*>(cl_globals::g_MinimapWorkBuf_00673410) + 0x40U, 4U);
          assert(fabsf(mm_px - 232.0f) < 0.01f && fabsf(mm_py - 442.0f) < 0.01f);
          memcpy(p0_mut + 0x750U, saved_p0_pos, 16U);
          CL_Hud_Update0040efc0(cl_globals::g_Player0Buf);

          uint32_t exp_val = 0U;
          memcpy(&exp_val, mc + 0x64U, 4U);
          if (saw_kill) assert(exp_val > 0U);
          printf("[test] M3 Step 7 HUD & Minimap OK (mm=(%.1f,%.1f) rmap_27_13=0x%02x exp=%u)!\n",
                 mm_px, mm_py,
                 static_cast<unsigned>(cl_globals::g_MinimapRmapBin_006736b0[27 * 32 + 13]),
                 static_cast<unsigned>(exp_val));
        }

        // Step 8: Stage Clear / Exit Transition (CL_Gcs_PostEvent cmd 5 + CL_Combat_CheckExitOrRetry -> CL_GameMode_Advance)
        {
          uint8_t* menu_b = reinterpret_cast<uint8_t*>(cl_globals::g_MenuSlotData);
          uint16_t* gm16 = reinterpret_cast<uint16_t*>(cl_globals::g_GameModeWork);
          const uint16_t gm_before = gm16[2];
          menu_b[0x00ad63ecU - 0x00ad2a38U] = 0U;
          // cmd=5, arg=0x40 => stage clear exit with top 2 bits saved to mc[0x11], ad63eb=0 -> advance GameMode
          CL_Gcs_PostEvent(0x4005U);
          assert(menu_b[0x00ad61c2U - 0x00ad2a38U] == 1U);
          assert(menu_b[0x00ad63ebU - 0x00ad2a38U] == 0U);
          assert(mc[0x11] == 1U);
          uint16_t saved_hp = 0U, cur_hp = 0U;
          memcpy(&saved_hp, mc + 0x1aU, 2U);
          memcpy(&cur_hp, p0_u8 + 0x1e0cU, 2U);
          assert(saved_hp == cur_hp);

          CL_Combat_CheckExitOrRetry();
          assert(gm16[2] == static_cast<uint16_t>(gm_before + 1U));
          assert(gm16[3] == 0U && gm16[4] == 0U);

          // Also verify stage-switch branch (arg = 3 -> mc[0x10] = 3, saved into g_MissionConfigSaved)
          CL_Gcs_PostEvent(0x0305U);
          assert(menu_b[0x00ad63ebU - 0x00ad2a38U] == 3U);
          CL_Combat_CheckExitOrRetry();
          assert(mc[0x10] == 3U);
          assert(reinterpret_cast<const uint8_t*>(cl_globals::g_MissionConfigSaved)[0x10] == 3U);
          assert(cl_globals::g_LoadNowLoadingFlag == 0U);
          menu_b[0x00ad61c2U - 0x00ad2a38U] = 0U;
          menu_b[0x00ad63ebU - 0x00ad2a38U] = 0U;
          CL_Hud_Shutdown();
          printf("[test] M3 Step 8 Stage Clear & Exit Transition OK (gm %u -> %u, stage=%u)!\n",
                 static_cast<unsigned>(gm_before), static_cast<unsigned>(gm16[2]),
                 static_cast<unsigned>(mc[0x10]));
        }

        // M4 Step 1: GSD Sound Banks + SE Mixer Dispatch
        {
          assert(fabsf(CL_Sound_VolToFloat(255) - (255.0f / 256.0f)) < 1e-4f);
          assert(fabsf(CL_Sound_VolToFloat(-1) - 1.0f) < 1e-6f);
          assert(fabsf(CL_Sound_PanToFloat(64)) < 1e-6f);
          assert(fabsf(CL_Sound_PanToFloat(0) + 1.0f) < 1e-5f);
          assert(fabsf(CL_Sound_PanToFloat(127) - 1.0f) < 1e-4f);
          assert(CL_Sound_StageAmMask(1U) == (1ULL << 3U));
          assert(CL_Sound_ActorSlotToTableIdx(0) == 0);
          assert(CL_Bgm_StageHasAltTrack(1U, 0) == 1U);

          cl_globals::g_SoundEnabled = 1U;
          CL_Sound_ResetGroupState();
          assert(CL_Sound_SetGroupVol(0U, 200U) == 0);
          assert(fabsf(CL_Sound_GroupVolToFloat(0) - (200.0f / 256.0f)) < 1e-5f);

          CL_Sound_LoadStageBanks(0, 1);
          CL_Sound_PlaySe(0x00000100, -1, -1, -1); // sy_com.gsd cue 1 (confirm)
          CL_Sound_PlayActorCatSe(5U, 0, reinterpret_cast<const float*>(p0_mut + 0x750U), p0_mut); // st_base jump/dodge SE
          CL_Sound_PlayActorCatSe(6U, 0, reinterpret_cast<const float*>(p0_mut + 0x750U), p0_mut); // st_base footstep SE

          uint32_t n_banks = 0U, n_plays = 0U;
          int32_t last_se = -1, last_smp = 0;
          CL_Sound_TestGetStats(&n_banks, &n_plays, &last_se, &last_smp);
          assert(n_banks >= 6U);
          assert(n_plays >= 3U);
          assert(last_se == 0x00020200);
          assert(last_smp > 1000);
          printf("[test] M4 Step 1 GSD/SE OK (banks=%u plays=%u last_se=0x%x samples=%d)!\n",
                 static_cast<unsigned>(n_banks), static_cast<unsigned>(n_plays),
                 static_cast<unsigned>(last_se), last_smp);
        }

        // M4 Step 2: BGM (.ikm OggS / .ogg) Vorbis Dual-Stream Decoder & Stage/Battle Crossfade
        {
          assert(CL_Bgm_TrackHasAlt(0) == 1U);   // st01-1.ikm + st01-2.ikm
          assert(CL_Bgm_TrackHasAlt(19) == 0U);  // maintitle.ikm
          assert(CL_Bgm_CalcScaledVol(55) == 110);

          // 1) Intact Ogg Vorbis stream decode test (bo15demo.ogg / na_00_e.ogg)
          assert(CL_Bgm_PlayTrack(0x27) == 0);   // bo15demo.ogg
          int32_t a0 = 0, a1 = 0, sr = 0;
          uint32_t ls = 0U, le = 0U, spos = 0U;
          for (int g = 0; g < 8; ++g) {
            CL_Bgm_TestMixSamples(&a0, &a1, &sr, &ls, &le, &spos);
          }
          assert(a0 == 1 && a1 == 0 && sr == 48000 && spos >= 8000U);

          // 2) .ikm header/loop/dual-stream test (maintitle.ikm & st01-1/st01-2.ikm)
          assert(CL_Bgm_PlayTrack(0x13) == 0);   // maintitle.ikm
          CL_Bgm_TestMixSamples(&a0, &a1, &sr, &ls, &le, &spos);
          assert(a0 == 1 && a1 == 0 && sr == 48000 && le > ls);

          assert(CL_Bgm_PrepareStage(1, 0) == 1); // st01-1.ikm + st01-2.ikm
          assert(CL_Bgm_StartStage(1, 0) == 1);
          CL_Bgm_TestMixSamples(&a0, &a1, &sr, &ls, &le, &spos);
          assert(a0 == 1 && a1 == 1 && sr == 48000 && le > ls);

          CL_Bgm_SwitchCalmBattle(1);
          assert(cl_globals::g_SoundActiveCh == 1);
          CL_Bgm_SwitchCalmBattle(-1);
          assert(cl_globals::g_SoundActiveCh == 0);
          CL_Bgm_Stop();
          printf("[test] M4 Step 2 BGM Vorbis/IKM OK (sr=%d loop=%u..%u dec_smp=%u dual=%d/%d)!\n",
                 sr, static_cast<unsigned>(ls), static_cast<unsigned>(le),
                 static_cast<unsigned>(spos), a0, a1);
        }

        // M4 Step 3: Movie Cutscene Subsystem & Bitmask Tables
        {
          const uint8_t saved_logo = cl_globals::g_Title3DLogoEnabled;
          cl_globals::g_Title3DLogoEnabled = 0U;
          assert(CL_Movie_HasPlayableMask(0U) == 0U);
          assert(CL_Title_Movie_Tick(8) == 10);
          cl_globals::g_Title3DLogoEnabled = 1U;
          assert(CL_Title_Movie_Tick(8) == 10);
          assert(CL_Movie_HasPlayableMask(0U) == 1U);   // PROLOGUE
          assert(CL_Movie_HasPlayableMask(19U) == 1U);  // TITLE
          assert(CL_Movie_HasPlayableMask(99U) == 0U);
          assert(CL_Movie_GetSeqMask(0U) == 0x0001U);
          assert(CL_Movie_GetSeqMask(19U) == 0x8000U);
          assert(strcmp(CL_Movie_GetClipPath(0), "MOVIE\\PROLOGUE.MPG") == 0);
          assert(strcmp(CL_Movie_GetClipPath(15), "MOVIE\\TITLE.M1V") == 0);
          assert(strcmp(CL_Movie_GetClipPath(14), "MOVIE\\CAPROGO.MPG") == 0);
          assert(CL_Movie_TryPlaySequenceStep(0U, 0U) == 0U);
          CL_Title_StopMovie();
          assert(cl_globals::g_MoviePlayedFlag == 0U);
          cl_globals::g_Title3DLogoEnabled = saved_logo;
          printf("[test] M4 Step 3 Movie Tables/Masks/Dispatch OK (seq0=%s seq15=%s)!\n",
                 CL_Movie_GetClipPath(0), CL_Movie_GetClipPath(15));
        }

        // M5 Step 1: Full 15-Stage Progression & Multi-Stage Asset Load (ST04/ST10/ST22 Arcia/ST39)
        {
          CL_GameMode_ResetWork();
          int16_t* gm16 = reinterpret_cast<int16_t*>(cl_globals::g_GameModeWork);
          uint8_t* mc = reinterpret_cast<uint8_t*>(cl_globals::g_MissionConfigWork);
          memset(mc, 0, 0x1c0U);
          cl_globals::g_Title3DLogoEnabled = 0U;
          assert(gm16[1] == 0);
          // Step through gm16[1] == 0 .. 14 via CL_GameMode_Tick (advancing combat & intermission steps directly)
          uint32_t seen_stages = 0U;
          for (int iter = 0; iter < 15000; ++iter) {
            if (gm16[0] == 2 && gm16[1] >= 1 && gm16[1] <= 14) {
              seen_stages |= (1U << static_cast<uint32_t>(gm16[1]));
              // When on an intermission step (s1 >= 2, s2 == 0), use verbatim skip-intermission flag
              const int16_t s1 = gm16[1], s2 = gm16[2];
              if (s1 >= 2 && s2 == 0) {
                mc[0] = 1U;
                CL_GameMode_Tick();
                mc[0] = 0U;
                continue;
              }
              // When on a combat step, verify stage_id and advance past combat cleanly
              if ((s1 == 1 && s2 == 2) || (s1 == 2 && s2 == 3) || (s1 == 3 && s2 == 2) ||
                  (s1 == 4 && s2 == 3) || (s1 == 5 && s2 == 2) || (s1 == 6 && s2 == 3) ||
                  (s1 == 7 && s2 == 3) || (s1 == 8 && s2 == 3) || (s1 == 9 && s2 == 3) ||
                  (s1 == 10 && s2 == 3) || (s1 == 11 && (s2 == 2 || s2 == 4)) ||
                  (s1 == 12 && s2 == 3) || (s1 == 13 && s2 == 2) ||
                  (s1 == 14 && (s2 == 3 || s2 == 5 || s2 == 7))) {
                CL_GameMode_Tick();
                // Combat task launched -> advance gm16[2] as stage clear does
                gm16[2] = s2 + 1;
                gm16[3] = 0; gm16[4] = 0; gm16[5] = 0; gm16[6] = 0;
                continue;
              }
              if (s1 == 14 && s2 == 12) {
                break; // Reached EndingExit cleanly
              }
            }
            cl_globals::g_PadBtnTrigArr[0] = 0x880U;
            CL_GameMode_Tick();
            // Mirror original main loop (0x00419120:59 & 0x00428660:122): run per-frame transition
            // capture (0x00484840) and vblank fade step (0x00483a60) so verbatim 0x00422f30 case 6
            // completes the DAT_00694d89/DAT_00694d8a handshake.
            CL_CaptureOrDrawTransitionQuad();
            CL_Fade_VblankStep();
          }
          cl_globals::g_PadBtnTrigArr[0] = 0U;
          if (seen_stages != 0x7ffeU) {
            printf("[test-dbg] seen_stages=0x%x gm=(%d,%d,%d,%d)\n",
                   seen_stages, gm16[0], gm16[1], gm16[2], gm16[3]);
          }
          assert(seen_stages == 0x7ffeU); // All stages 1..14 visited!
          assert(cl_globals::g_SaveClearNorm == 1U);
          mc[0] = 0U;

          // Verify real multi-stage loading: ST04 (Sieg), ST22 (Arcia p001.cpc), ST39 (Final Boss arena)
          const struct { uint8_t stage; uint8_t cid; } kTestStages[3] = {
            { 4U, 0U }, { 22U, 1U }, { 39U, 0U }
          };
          for (int k = 0; k < 3; ++k) {
            memset(mc, 0, 0x1c0U);
            mc[0x0e] = kTestStages[k].cid;
            mc[0x10] = kTestStages[k].stage;
            mc[0x13] = 100U;
            uint16_t hp100 = 200U;
            memcpy(mc + 0x58U + kTestStages[k].cid * 0x18U, &hp100, 2U);
            memcpy(mc + 0x5aU + kTestStages[k].cid * 0x18U, &hp100, 2U);
            memcpy(mc + 0x1aU, &hp100, 2U);
            *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(cl_globals::g_MenuSlotData) + 0x3e0U) = 0U;
            *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(cl_globals::g_MenuSlotData) + 0x3e2U) = 0U;
            for (int init_i = 0; init_i < 3; ++init_i) {
              CL_Combat_InitArenaState();
            }
            *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(cl_globals::g_MenuSlotData) + 0x3e4U) = 0U;
            *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(cl_globals::g_MenuSlotData) + 0x3e6U) = 0U;
            uint32_t done = 0U;
            for (int stp = 0; stp < 16 && done == 0U; ++stp) {
              done = CL_Combat_LoadPhaseStep();
            }
            assert(done == 1U);
            const uint8_t* p0 = reinterpret_cast<const uint8_t*>(cl_globals::g_Player0Buf);
            int16_t loaded_cid = -1;
            memcpy(&loaded_cid, p0 + 0x1ceU, 2U);
            assert(loaded_cid == static_cast<int16_t>(kTestStages[k].cid));
            assert(p0[0x71cU] >= 15U);

            // M5 Step 2 check: stage-aware HUD minimap reload per stage/char
            CL_Hud_LoadStageCockpitAndMinimap0040ee10();
            CL_Hud_Update0040efc0(cl_globals::g_Player0Buf);
          }
          printf("[test] M5 Step 1 Full 15-Stage Progression & ST04/ST22(Arcia)/ST39 Load OK!\n");

          // M5 Step 2: All 87 Boss/Enemy Descriptors, Boss AI (.ALG + native), & Boss Target HP HUD
          {
            CL_ActorList_Reset();
            memset(mc, 0, 0x1c0U);
            mc[0x0e] = 0U;  // Sieg
            mc[0x10] = 39U; // ST39 (Azrail arena)
            mc[0x13] = 100U;
            uint16_t hp200 = 200U;
            memcpy(mc + 0x58U, &hp200, 2U);
            memcpy(mc + 0x5aU, &hp200, 2U);
            memcpy(mc + 0x1aU, &hp200, 2U);
            *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(cl_globals::g_MenuSlotData) + 0x3e0U) = 0U;
            *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(cl_globals::g_MenuSlotData) + 0x3e2U) = 0U;
            for (int init_i = 0; init_i < 3; ++init_i) {
              CL_Combat_InitArenaState();
            }
            *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(cl_globals::g_MenuSlotData) + 0x3e4U) = 0U;
            *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(cl_globals::g_MenuSlotData) + 0x3e6U) = 0U;
            for (int stp = 0; stp < 16; ++stp) {
              if (CL_Combat_LoadPhaseStep() != 0U) break;
            }
            CL_Hud_LoadStageCockpitAndMinimap0040ee10();
            *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(cl_globals::g_MenuSlotData) + 0x3710U) = 0U;
            *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(cl_globals::g_MenuSlotData) + 0x370cU) = 0U;

            // 1) Spawn native boss 0x10 (B000), .ALG boss 0x19 (B009), and late-stage enemy 0x4a
            uint8_t* p0 = reinterpret_cast<uint8_t*>(cl_globals::g_Player0Buf);
            auto mk_ent = [](uint16_t sid) {
              static uint8_t e[3][16] = {};
              static int idx = 0;
              uint8_t* p = e[idx++ % 3];
              std::memset(p, 0, 16);
              p[6] = static_cast<uint8_t>(sid & 0xffU);
              p[7] = static_cast<uint8_t>(sid >> 8U);
              p[10] = 0xffU;
              p[13] = 7U;
              return p;
            };
            CL_Cpc_LoadSlot(0x10);
            uint8_t test_spawner[0xc0] = {};
            const uint32_t qlo = 0x76543210U, qhi = 0xfedcba98U;
            std::memcpy(test_spawner + 0x50U, &qlo, 4U);
            std::memcpy(test_spawner + 0x54U, &qhi, 4U);
            uint8_t* boss0 = reinterpret_cast<uint8_t*>(CL_Enemy_Spawn(test_spawner, 1, mk_ent(0x10)));
            uint8_t* boss9 = reinterpret_cast<uint8_t*>(CL_Enemy_Spawn(test_spawner, 1, mk_ent(0x19)));
            uint8_t* enem  = reinterpret_cast<uint8_t*>(CL_Enemy_Spawn(test_spawner, 1, mk_ent(0x4a)));
            assert(boss0 != nullptr && boss9 != nullptr && enem != nullptr);
            assert(boss0[0x1e21] == 0x11U && boss9[0x1e21] == 0x11U);
            assert(enem[0x1e21] == 1U);

            // Position boss0 nearby so native Boss AI chases & syncs Boss HUD gauge
            float bx = 0.0f, by = 0.0f, bz = 0.0f;
            memcpy(&bx, p0 + 0x750U, 4U);
            memcpy(&by, p0 + 0x754U, 4U);
            memcpy(&bz, p0 + 0x758U, 4U);
            float b0_z = bz - 90.0f;
            memcpy(boss0 + 0x750U, &bx, 4U);
            memcpy(boss0 + 0x754U, &by, 4U);
            memcpy(boss0 + 0x758U, &b0_z, 4U);

            for (int tk = 0; tk < 12; ++tk) {
              typedef void (CL_CDECL* TickFn)(void*);
              uint32_t tick_ptr0 = 0U, tick_ptr9 = 0U, tick_ptre = 0U;
              memcpy(&tick_ptr0, boss0 + 0x1c4U, 4U);
              memcpy(&tick_ptr9, boss9 + 0x1c4U, 4U);
              memcpy(&tick_ptre, enem  + 0x1c4U, 4U);
              if (tick_ptr0) reinterpret_cast<TickFn>(cl_ptr32_decode<void>(tick_ptr0))(boss0);
              if (tick_ptr9) reinterpret_cast<TickFn>(cl_ptr32_decode<void>(tick_ptr9))(boss9);
              if (tick_ptre) reinterpret_cast<TickFn>(cl_ptr32_decode<void>(tick_ptre))(enem);
            }
            // Register boss0 as HUD target (mirrors GCS boss-spawn opcode 0x0050a494)
            uint32_t boss0_h = 0U;
            memcpy(&boss0_h, boss0, 4U);
            *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(cl_globals::g_MenuSlotData) + 0x3710U) = 1U;
            *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(cl_globals::g_MenuSlotData) + 0x370cU) = boss0_h;
            const uint8_t tgt_on = *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(cl_globals::g_MenuSlotData) + 0x3710U);
            const uint32_t tgt_h = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(cl_globals::g_MenuSlotData) + 0x370cU);
            assert(tgt_on == 1U && tgt_h != 0U);

            // Damage boss0 via sword strike & verify HUD Boss HP bar draw runs without error
            // (Clear any ALG op 0x47 intro invulnerability timer before synthetic strike test)
            uint16_t zero16 = 0U;
            memcpy(boss0 + 0x1e08U, &zero16, 2U);
            boss0[0x18a] = 0U;
            int16_t hp_before = 0;
            memcpy(&hp_before, boss0 + 0x1e0cU, 2U);
            uint8_t hinfo[16] = {};
            hinfo[4] = 2U;
            hinfo[6] = 1U;
            assert(CL_Combat_ApplyDamageHit(boss0, p0, hinfo) == 1U);
            CL_Combat_ResolveHitAndTrigger(boss0);
            int16_t hp_after = 0;
            memcpy(&hp_after, boss0 + 0x1e0cU, 2U);
            assert(hp_after < hp_before);
            CL_Hud_Update0040efc0(p0);
            CL_ActorList_Reset();
            CL_Hud_Shutdown();
            printf("[test] M5 Step 2 Boss/Enemy 87-Slot Descs + Boss AI + Boss HP HUD OK (hp=%d->%d)!\n",
                   static_cast<int>(hp_before), static_cast<int>(hp_after));
          }

          // M5 Step 3: Intermission Upgrade/Equip/StageSelect, Result/Plot/Unlock/Option, Pause/GameOver, Save/Load
          {
            uint8_t* mc3 = reinterpret_cast<uint8_t*>(cl_globals::g_MissionConfigWork);
            memset(mc3, 0, 0x1c0U);
            mc3[0x0e] = 0U;   // Sieg
            mc3[0x10] = 4U;   // ST02
            mc3[0x06] = 0U;   // Guilt
            mc3[0x07] = 6U;   // Thanatos
            mc3[0x12] = 0x7fU;
            const uint32_t init_exp = 5000U;
            memcpy(mc3 + 0x64U, &init_exp, 4U);

            // 1) Verbatim progress pack (0x00407b00) & result text draw (0x00423d10)
            cl_globals::g_SaveFilePresent = 1U;
            CL_Save_PackProgressSys();
            assert(reinterpret_cast<uint8_t*>(cl_globals::g_SaveSysBuf)[0x440U] == 1U);
            CL_Result_DrawText();
            mc3[0x38U] = 1U;

            // 3) Save Slot Pack / Checksum / Disk Write / Read / Unpack roundtrip in temp dir safety
            uint8_t* slot2 = reinterpret_cast<uint8_t*>(cl_globals::g_SaveSlotsBuf) + 2 * 0x250;
            uint8_t* sys   = reinterpret_cast<uint8_t*>(cl_globals::g_SaveSysBuf);
            uint32_t s2 = 2U;
            memcpy(sys + 0x08U, &s2, 4U);
            CL_Save_PackQuickContinue();
            CL_Save_PackSlot();
            assert(CL_Save_VerifySlotChecksum(2) == 1U);
            assert(slot2[0x10U + 0x10U] == 4U);
            assert(slot2[0x10U + 0x38U] == 1U);

            // Corrupt mission work, unpack slot 2 and confirm exact restoration
            mc3[0x10] = 99U;
            mc3[0x38U] = 99U;
            CL_Save_UnpackSlot();
            assert(mc3[0x10] == 4U && mc3[0x38U] == 1U);

            // 4) Interactive UI screen ticks with D3D device active + confirm button (0x880)
            int16_t* gm16_3 = reinterpret_cast<int16_t*>(cl_globals::g_GameModeWork);
            uint32_t* trig3 = reinterpret_cast<uint32_t*>(cl_globals::g_PadBtnTrigArr);
            CL_GameMode_ResetWork();
            gm16_3[1] = 2; gm16_3[2] = 0; gm16_3[3] = 5;
            trig3[0] = 0x880U;
            CL_Stage_PlotStep(0);
            assert(gm16_3[2] == 1);
            gm16_3[4] = 5;
            CL_Stage_UnlockCardStep(3);
            assert(gm16_3[2] == 2);
            gm16_3[3] = 6; gm16_3[4] = 0;
            CL_Stage_ResultStep();
            assert(gm16_3[2] == 3);
            uint8_t* mc_3 = reinterpret_cast<uint8_t*>(cl_globals::g_MissionConfigWork);
            mc_3[0] = 1U; // Skip-intermission flag (0x00ad9b30 != 0 -> CL_GameMode_Advance)
            CL_Stage_IntermissionStep();
            mc_3[0] = 0U;
            assert(gm16_3[2] == 4);

            // Pause BG draw (0x00422480) & GameOver FSM (0x00422690) verbatim verification
            cl_globals::g_CameraNearClampMode = 0U;
            cl_globals::g_Unk00675568 = 0U;
            CL_Combat_PauseTick();
            assert(cl_globals::g_Unk00675568 != 0U);

            *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(cl_globals::g_MenuSlotData) + 0x3e2U) = 0U;
            trig3[0] = 0U;
            CL_Combat_GameOverTick();
            assert(*reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(cl_globals::g_MenuSlotData) + 0x3e2U) == 1U);
            trig3[0] = 0x880U;
            CL_Combat_GameOverTick();
            assert(*reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(cl_globals::g_MenuSlotData) + 0x3e2U) == 2U);
            trig3[0] = 0x20U;
            assert(CL_Option_Tick() == 1);
            trig3[0] = 0U;

            printf("[test] M5 Step 3 Intermission/Result/Plot/Unlock/Pause/GameOver/Option/SaveSlot OK!\n");
          }

          // Bug #21 regression: run Sieg across ST01 (corridor -> ramp -> courtyard -> walls)
          // and assert zero backward rubber-band frames & zero unexpected >5u jumps while running.
          {
            uint8_t* mc21 = reinterpret_cast<uint8_t*>(cl_globals::g_MissionConfigWork);
            memset(mc21, 0, 0x1c0U);
            mc21[0x0e] = 0U;  // Sieg
            mc21[0x10] = 1U;  // ST01
            mc21[0x06] = 0U;
            mc21[0x07] = 6U;
            uint8_t* msd21 = reinterpret_cast<uint8_t*>(cl_globals::g_MenuSlotData);
            *reinterpret_cast<uint16_t*>(msd21 + 0x3e0U) = 0U;
            *reinterpret_cast<uint16_t*>(msd21 + 0x3e2U) = 0U;
            CL_Combat_InitArenaState();
            *reinterpret_cast<uint16_t*>(msd21 + 0x3e4U) = 0U;
            *reinterpret_cast<uint16_t*>(msd21 + 0x3e6U) = 0U;
            for (int stp = 0; stp < 32; ++stp) {
              if (CL_Combat_LoadPhaseStep() != 0U) break;
            }
            uint8_t* p0 = reinterpret_cast<uint8_t*>(cl_globals::g_Player0Buf);
            auto rd_f = [](const uint8_t* b, size_t o) -> float {
              float v = 0.0f; memcpy(&v, b + o, 4U); return v;
            };
            int unexpected_jumps = 0, backs = 0;
            const float waypoints[][2] = {
              { -96.0f, -575.0f }, { -88.0f, -500.0f }, { -45.0f, -450.0f }, { 10.0f, -310.0f },
              { -40.0f, -310.0f }, { 30.0f, -310.0f }, { 30.0f, -350.0f }, { -40.0f, -350.0f }
            };
            size_t wp_i = 0;
            for (int f = 0; f < 2000; ++f) {
              float px = rd_f(p0, 0x750U), py = rd_f(p0, 0x754U), pz = rd_f(p0, 0x758U);
              float tx = waypoints[wp_i][0], tz = waypoints[wp_i][1];
              if (hypot(tx - px, tz - pz) < 25.0f && wp_i + 1 < 8) ++wp_i;
              float want_yaw = atan2f(-(waypoints[wp_i][0] - px), -(waypoints[wp_i][1] - pz));
              float cam_yaw = rd_f(msd21, 0x00ad2e88U - 0x00ad2a38U);
              float rel = want_yaw - cam_yaw;
              while (rel > 3.1415927f) rel -= 6.2831855f;
              while (rel < -3.1415927f) rel += 6.2831855f;
              int ang_i = static_cast<int>(rel * (128.0f / 3.1415927f)) & 255;
              cl_globals::g_PadStickAngle[1] = static_cast<int16_t>(ang_i);
              int16_t hp = 200; memcpy(p0 + 0x1e0cU, &hp, 2U);
              uint8_t pst = p0[0x1df7];
              CL_SelectRenderCmdPtr(); CL_ClearDrawQueuesFront();
              CL_Combat_UpdateActive();
              float nx = rd_f(p0, 0x750U), ny = rd_f(p0, 0x754U), nz = rd_f(p0, 0x758U);
              float dx = nx - px, dy = ny - py, dz = nz - pz;
              float dxz = sqrtf(dx * dx + dz * dz);
              float d3 = sqrtf(dx * dx + dy * dy + dz * dz);
              // Exclude scripted G01.GCS cutscene 0x1e reposition to (-88,-144,-575) and enemy hit-stun st=17
              const bool is_gcs_cutscene_pos = (fabsf(nx - (-88.0f)) < 2.0f && fabsf(nz - (-575.0f)) < 2.0f);
              if (d3 > 5.0f && p0[0x1df7] != 17U && pst != 17U && !is_gcs_cutscene_pos) {
                ++unexpected_jumps;
              }
              if (pst == 3U && p0[0x1df7] == 3U && !is_gcs_cutscene_pos) {
                assert(dxz <= 4.0f); // Bug #22: run speed (0.95) + single-frame actor pushout, no unbounded acceleration
                if (dxz > 0.5f) {
                  float yaw = rd_f(p0, 0x744U);
                  float dot = dx * (-sinf(yaw)) + dz * (-cosf(yaw));
                  if (dot < -0.5f) ++backs;
                }
              }
            }
            cl_globals::g_PadStickAngle[1] = -1;
            printf("[test] Bug #21 ST01 run sweep OK (wp=%zu/7 unexpected_jumps=%d backs=%d end=(%.1f,%.1f,%.1f))!\n",
                   wp_i, unexpected_jumps, backs, rd_f(p0, 0x750U), rd_f(p0, 0x754U), rd_f(p0, 0x758U));
            assert(wp_i >= 6U && unexpected_jumps == 0 && backs == 0);
            CL_Stage_ClearRenderLists(2);
            CL_ActorList_Reset();
          }

          // Bug #31 regression: real boot -> Title NoticeInit (MC load CL_UDSYS.DAT with zeroed
          // config + CL_Title_ApplyBootConfig 0x0041f400) -> Title MenuState (0x004194f0) -> ST01,
          // then simulate Cross (jump) and Square (slash) through CL_Pad_VblankUpdate.
          {
            const char* tmp_sys = "/tmp/cl_bug31_udsys.dat";
            {
              std::vector<uint8_t> sys_img(0x1650U, 0U);
              const uint32_t csum = 0x00011803U;
              memcpy(sys_img.data(), &csum, 4U);
              FILE* fp = fopen(tmp_sys, "wb");
              assert(fp != nullptr);
              assert(fwrite(sys_img.data(), 1U, sys_img.size(), fp) == sys_img.size());
              fclose(fp);
            }
            g_mock_udsys_path = tmp_sys;
            const uintptr_t saved_task = cl_globals::g_CurrentTaskPtr;
            uint8_t fake_task[0x40]{};
            cl_globals::g_CurrentTaskPtr = reinterpret_cast<uintptr_t>(fake_task);
            cl_globals::g_TitleCheckNoticeFlag = 1U;
            CL_GameConfig_InitDefaults();
            reinterpret_cast<uint8_t*>(cl_globals::g_GameConfig)[0x15U] = 1U;
            for (int f = 0; f < 200; ++f) {
              uint16_t st_a = 0U;
              memcpy(&st_a, fake_task + 0x0aU, 2U);
              if (st_a >= 1U) break;
              CL_Title_NoticeInit();
            }
            {
              uint16_t st_a = 2U, sub0 = 0U;
              memcpy(fake_task + 0x0aU, &st_a, 2U);
              memcpy(fake_task + 0x0cU, &sub0, 2U);
              CL_Title_MenuState();
            }
            cl_globals::g_CurrentTaskPtr = saved_task;
            g_mock_udsys_path = nullptr;
            remove(tmp_sys);

            // Enter ST01 as NEW GAME (without manually calling CL_GameConfig_InitDefaults again)
            CL_NewGame_InitSaveParams(0U);
            uint8_t* msd31 = reinterpret_cast<uint8_t*>(cl_globals::g_MenuSlotData);
            *reinterpret_cast<uint16_t*>(msd31 + 0x3e0U) = 0U;
            *reinterpret_cast<uint16_t*>(msd31 + 0x3e2U) = 0U;
            CL_Combat_InitArenaState();
            *reinterpret_cast<uint16_t*>(msd31 + 0x3e4U) = 0U;
            *reinterpret_cast<uint16_t*>(msd31 + 0x3e6U) = 0U;
            for (int stp = 0; stp < 32; ++stp) {
              if (CL_Combat_LoadPhaseStep() != 0U) break;
            }

            // Simulate Cross (jump) & Square (slash) through real CL_Pad_VblankUpdate -> CL_Combat_UpdateActive
            CL_PadSys_Init();
            cl_globals::g_InputEnabledA = 1U;
            cl_globals::g_InputEnabledB = 1U;
            cl_globals::g_InputActivePort = 0;
            uint8_t fake_inp[0x400]{};
            const uintptr_t saved_inp = cl_globals::g_InputManager;
            if (cl_globals::g_InputManager == 0U) {
              cl_globals::g_InputManager = reinterpret_cast<uintptr_t>(fake_inp);
            }
            g_bug31_pad_override = true;
            g_bug31_pkt3 = 0xffU;
            uint8_t* p0 = reinterpret_cast<uint8_t*>(cl_globals::g_Player0Buf);
            bool saw_jump = false, saw_slash = false;
            uint8_t max_jump_st = 0U, max_slash_st = 0U, max_slash_sub = 0U;

            // Skip ST01 Mode 1 skippable intro cutscene (START = 0x0800) so live player input is enabled
            {
              cl_globals::g_PadBtnTrigArr[0] = 0x0800U;
              CL_SelectRenderCmdPtr(); CL_ClearDrawQueuesFront();
              CL_Combat_UpdateActive();
              cl_globals::g_PadBtnTrigArr[0] = 0U;
              CL_SelectRenderCmdPtr(); CL_ClearDrawQueuesFront();
              CL_Combat_UpdateActive();
            }

            // 5 neutral frames + Cross pulse (0xbf -> bit 6 = 0x0040)
            for (int f = 0; f < 80; ++f) {
              g_bug31_pkt3 = (f >= 5 && f <= 8) ? 0xbfU : 0xffU;
              cl_globals::g_PadInputFlagA = 0U;
              cl_globals::g_PadHoldTickCnt = 0U;
              CL_Pad_VblankUpdate();
              CL_SelectRenderCmdPtr(); CL_ClearDrawQueuesFront();
              CL_Combat_UpdateActive();
              if (p0[0x1df7U] == 4U) { saw_jump = true; max_jump_st = 4U; }
              if (saw_jump && f > 20 && p0[0x1df7U] == 0U && p0[0x1df6U] == 0U) break;
            }
            // Neutral settle + Square pulse (0x7f -> bit 7 = 0x0080)
            for (int f = 0; f < 35; ++f) {
              g_bug31_pkt3 = (f >= 5 && f <= 8) ? 0x7fU : 0xffU;
              cl_globals::g_PadInputFlagA = 0U;
              cl_globals::g_PadHoldTickCnt = 0U;
              CL_Pad_VblankUpdate();
              CL_SelectRenderCmdPtr(); CL_ClearDrawQueuesFront();
              CL_Combat_UpdateActive();
              if (p0[0x1df7U] == 0x10U) {
                saw_slash = true;
                max_slash_st = p0[0x1df7U];
                if (p0[0x1df9U] > max_slash_sub) max_slash_sub = p0[0x1df9U];
              }
            }
            g_bug31_pad_override = false;
            g_bug31_pkt3 = 0xffU;
            cl_globals::g_InputManager = saved_inp;
            printf("[test] Bug #31 ST01 Jump/Slash after Title boot: cfg=(0x%08x,0x%08x) jump=%d(st=%u) slash=%d(st=0x%x sub=0x%x)\n",
                   cl_globals::g_GameConfig[0], cl_globals::g_GameConfig[1],
                   saw_jump ? 1 : 0, static_cast<unsigned>(max_jump_st),
                   saw_slash ? 1 : 0, static_cast<unsigned>(max_slash_st),
                   static_cast<unsigned>(max_slash_sub));
            fflush(stdout);
            assert(saw_jump && saw_slash);
            CL_Stage_ClearRenderLists(2);
            CL_ActorList_Reset();
          }

          // Bug #87 regression: verify real textures are decoded, created (>0), and bound via
          // SetTexture(0, tex != NULL) during both Title (2D TGA) and ST01 (3D PAC/CPC + 2D HUD/minimap).
          float bug88_cam_vp[16]{};
          float bug88_sieg_pos[3]{};
          bool  bug88_have_cam = false;
          {
            const bool prev_mock_tex = g_mock_tex_enable;
            g_strict_real_tex_verify = true;
            g_mock_tex_enable = true;
            cl_globals::g_D3DDeviceGlobal = reinterpret_cast<uintptr_t>(&g_mock_dev);
            cl_globals::g_TexCacheUseDirectPath = 1;

            // (A) Title screen real TGA load + bind + DrawPrimitiveUP
            g_mock_tex_file_created_cnt = 0;
            g_mock_tex_mem_created_cnt = 0;
            g_mock_bound_tex_cnt = 0;
            g_mock_draw_up_with_tex_cnt = 0;
            g_mock_draw_dip_with_tex_cnt = 0;
            g_mock_cur_tex0 = nullptr;
            g_mock_unique_bound_tex.clear();

            CL_Font_Load(1);
            CL_TitlePic_LoadAll();
            CL_Title_ShowMenu();
            cl_globals::g_TitleMenuCount = 5;
            cl_globals::g_TitleCursorIdx = 0;
            cl_globals::g_TitleScrollOffset = 0;
            memset(cl_globals::g_TitleItemDisabled, 0, sizeof(cl_globals::g_TitleItemDisabled));
            CL_Title_DrawSprites();
            CL_Title_DrawMenu();

            const int title_file_tex = g_mock_tex_file_created_cnt;
            const int title_bound = g_mock_bound_tex_cnt;
            const int title_up_tex = g_mock_draw_up_with_tex_cnt;
            const size_t title_uniq = g_mock_unique_bound_tex.size();
            printf("[test] Bug #87 Title real textures: file_created=%d bound=%d drawUP_with_tex=%d unique_bound=%zu\n",
                   title_file_tex, title_bound, title_up_tex, title_uniq);
            assert(title_file_tex >= 5);
            assert(title_bound >= 4);
            assert(title_up_tex >= 4);
            assert(title_uniq >= 3U);

            CL_TitlePic_FreeAll();
            CL_Font_ReleaseAll();

            // (B) ST01 3D stage/actor embedded textures + 2D HUD/minimap TGA textures
            g_mock_tex_file_created_cnt = 0;
            g_mock_tex_mem_created_cnt = 0;
            g_mock_bound_tex_cnt = 0;
            g_mock_draw_up_with_tex_cnt = 0;
            g_mock_draw_dip_with_tex_cnt = 0;
            g_mock_cur_tex0 = nullptr;
            g_mock_unique_bound_tex.clear();

            CL_NewGame_InitSaveParams(0U);
            uint8_t* msd87 = reinterpret_cast<uint8_t*>(cl_globals::g_MenuSlotData);
            *reinterpret_cast<uint16_t*>(msd87 + 0x3e0U) = 0U;
            *reinterpret_cast<uint16_t*>(msd87 + 0x3e2U) = 0U;
            CL_Combat_InitArenaState();
            *reinterpret_cast<uint16_t*>(msd87 + 0x3e4U) = 0U;
            *reinterpret_cast<uint16_t*>(msd87 + 0x3e6U) = 0U;
            for (int stp = 0; stp < 32; ++stp) {
              if (CL_Combat_LoadPhaseStep() != 0U) break;
            }
            CL_Hud_LoadStageCockpitAndMinimap0040ee10();

            // Skip ST01 intro cutscene and run active combat + HUD draw frame
            cl_globals::g_PadBtnTrigArr[0] = 0x0800U;
            CL_SelectRenderCmdPtr(); CL_ClearDrawQueuesFront();
            CL_Combat_UpdateActive();
            cl_globals::g_PadBtnTrigArr[0] = 0U;
            for (int f = 0; f < 4; ++f) {
              CL_SelectRenderCmdPtr(); CL_ClearDrawQueuesFront();
              CL_Combat_UpdateActive();
              CL_Hud_Update0040efc0(cl_globals::g_Player0Buf);
              CL_Hud_Draw();
            }

            const int st01_file_tex = g_mock_tex_file_created_cnt;
            const int st01_mem_tex = g_mock_tex_mem_created_cnt;
            const int st01_bound = g_mock_bound_tex_cnt;
            const int st01_dip_tex = g_mock_draw_dip_with_tex_cnt;
            const int st01_up_tex = g_mock_draw_up_with_tex_cnt;
            const size_t st01_uniq = g_mock_unique_bound_tex.size();
            printf("[test] Bug #87 ST01 real textures: file_created=%d mem_created=%d bound=%d drawDIP_with_tex=%d drawUP_with_tex=%d unique_bound=%zu\n",
                   st01_file_tex, st01_mem_tex, st01_bound, st01_dip_tex, st01_up_tex, st01_uniq);
            fflush(stdout);
            assert(st01_file_tex > 0);
            assert(st01_mem_tex > 0);
            assert(st01_bound > 0);
            assert(st01_dip_tex > 0);
            assert(st01_up_tex > 0);
            assert(st01_uniq >= 5U);

            const uint8_t* cam87 = cl_ptr32_decode<uint8_t>(cl_globals::g_ActiveCameraPtr);
            if (cam87 != nullptr) {
              memcpy(bug88_cam_vp, cam87 + 0xf0U, sizeof(bug88_cam_vp));
              memcpy(bug88_sieg_pos, cl_globals::g_Player0Buf + 0x750U, sizeof(bug88_sieg_pos));
              bug88_have_cam = true;
            }

            // Task (F) regression: Minimap yellow square dots (StageItems, act[0x1e]==2, color 0x8000ffff)
            // must update in Phase 0, push 3D ITM00.BIN mesh + ITEM.tga draw calls in Phase 1, emit
            // additive glow quads + trail samples in Phase 2, keep rendering when paused, and collect cleanly.
            {
              uint8_t* msd_f_it = reinterpret_cast<uint8_t*>(cl_globals::g_MenuSlotData);
              const uint16_t item_cnt_before = *reinterpret_cast<const uint16_t*>(msd_f_it + (0x00ad61b6U - 0x00ad2a38U));

              // Spawn a StageItem orb (item_id=7, Life Recovery Gem S — same as G01.GCS grp 16 / enemy drops)
              // directly ahead of Sieg along the ST01 bridge (+Z, x=-90, y=-144, z=-710).
              uint8_t ent12[12] = {};
              const int16_t ix = -90, iy = -144, iz = -710;
              const uint16_t ev = 0U;
              memcpy(ent12 + 0U, &ix, 2U);
              memcpy(ent12 + 2U, &iy, 2U);
              memcpy(ent12 + 4U, &iz, 2U);
              memcpy(ent12 + 6U, &ev, 2U);
              ent12[8U] = 7U;
              ent12[11U] = 0x10U; // grounded item (no pop sound/jump), same flag bit as GCS items
              uint8_t* itm = reinterpret_cast<uint8_t*>(CL_StageItem_Spawn(ent12, 7, 0x708U));
              assert(itm != nullptr);
              assert(itm[0x1eU] == 2U); // minimap marker class 5 (yellow square dot 0x8000ffff)
              assert(itm[0x1cU] == 5U); // spatial grid list 5
              const uint16_t item_cnt_after_spawn = *reinterpret_cast<const uint16_t*>(msd_f_it + (0x00ad61b6U - 0x00ad2a38U));
              assert(item_cnt_after_spawn == item_cnt_before + 1U);

              // Verify minimap emits a yellow square dot for this item
              CL_Hud_Update0040efc0(cl_globals::g_Player0Buf);
              g_mock_up_log.clear();
              g_mock_record_up = true;
              CL_Minimap_DrawAllMarkers00415130(cl_globals::g_MinimapWorkBuf_00673410, cl_globals::g_Player0Buf);
              g_mock_record_up = false;
              const size_t mm_draws = g_mock_up_log.size();

              // Verify Phase 0 update + Phase 1 3D mesh enqueue & draw + Phase 2 orb glow draw
              float yaw0 = 0.0f;
              memcpy(&yaw0, itm + 0x34U, 4U);
              uint16_t life0 = 0U;
              memcpy(&life0, itm + 0x8f0U, 2U);
              float glow_ang0 = 0.0f;
              memcpy(&glow_ang0, itm + 0x900U, 4U);

              CL_SelectRenderCmdPtr();
              CL_ClearDrawQueuesFront();
              cl_globals::g_GameUpdatePhase = 0U;
              CL_StageItems_TickAll();

              float yaw1 = 0.0f;
              memcpy(&yaw1, itm + 0x34U, 4U);
              uint16_t life1 = 0U;
              memcpy(&life1, itm + 0x8f0U, 2U);

              // Phase 1: push node_p30 into DrawQueue1 and render it via CL_Stage_DrawTileObj
              const int32_t buf_idx = static_cast<int32_t>(cl_globals::g_GpuActiveBufIdx);
              uint32_t* q0 = CL_GetDrawQueue1(buf_idx, 0);
              uint32_t* q1 = CL_GetDrawQueue1(buf_idx, 1);
              const uint32_t q0_before = q0[0];
              const uint32_t q1_before = q1[0];
              cl_globals::g_GameUpdatePhase = 1U;
              CL_StageItems_TickAll();
              const uint32_t q0_after = q0[0];
              const uint32_t q1_after = q1[0];
              const uint32_t node_h = cl_decomp::cl_ptr32_encode(itm + 0x30U);
              bool queued_in_dq1 = false;
              for (int flg = 0; flg < 2; ++flg) {
                uint32_t* qq = (flg == 0) ? q0 : q1;
                uint32_t* arr = cl_decomp::cl_ptr32_decode<uint32_t>(qq[3]);
                for (uint32_t qi = 0; qi < qq[0]; ++qi) {
                  if (arr[qi] == node_h) queued_in_dq1 = true;
                }
              }

              // Draw the item node directly via CL_Stage_DrawTileObj and verify valid 3D DIP + ITEM.tga texture
              g_mock_dip_calls = 0;
              g_mock_draw_dip_with_tex_cnt = 0;
              g_mock_cur_tex0 = nullptr;
              if (queued_in_dq1) {
                CL_Stage_DrawTileObj(reinterpret_cast<uintptr_t>(itm + 0x30U));
              }
              const int item_dip = g_mock_dip_calls;
              const int item_dip_tex = g_mock_draw_dip_with_tex_cnt;
              const uint32_t item_mesh_fvf = g_mock_last_fvf;
              const MockD3DTex* bound_item_tex = reinterpret_cast<const MockD3DTex*>(g_mock_cur_tex0);
              const uint32_t item_tex_w = bound_item_tex ? bound_item_tex->width : 0U;
              const uint32_t item_tex_h = bound_item_tex ? bound_item_tex->height : 0U;

              // Phase 2: orb glow quads + trail sample
              g_mock_up_log.clear();
              g_mock_record_up = true;
              cl_globals::g_GameUpdatePhase = 2U;
              CL_StageItems_TickAll();
              g_mock_record_up = false;
              const size_t glow_up_cnt = g_mock_up_log.size();
              float glow_ang1 = 0.0f;
              memcpy(&glow_ang1, itm + 0x900U, 4U);

              // Verify world matrix translation matches minimap coordinates
              float wmat_tx = 0.0f, wmat_ty = 0.0f, wmat_tz = 0.0f;
              memcpy(&wmat_tx, itm + 0x30U + 0xe0U, 4U);
              memcpy(&wmat_ty, itm + 0x30U + 0xe4U, 4U);
              memcpy(&wmat_tz, itm + 0x30U + 0xe8U, 4U);

              printf("[test] Task (F) StageItem yellow-dot verify: mm_draws=%zu yaw=%.4f->%.4f life=%u->%u "
                     "dq1=(%u->%u,%u->%u queued=%d) alpha=0x%02x clip=0x%02x dip=%d dip_tex=%d tex=%ux%u "
                     "glow_up=%zu glow_ang=%.4f->%.4f wpos=(%.1f,%.1f,%.1f)\n",
                     mm_draws, yaw0, yaw1, static_cast<unsigned>(life0), static_cast<unsigned>(life1),
                     static_cast<unsigned>(q0_before), static_cast<unsigned>(q0_after),
                     static_cast<unsigned>(q1_before), static_cast<unsigned>(q1_after),
                     queued_in_dq1 ? 1 : 0,
                     static_cast<unsigned>(itm[0x1f3U]), static_cast<unsigned>(itm[0x1fcU]),
                     item_dip, item_dip_tex,
                     static_cast<unsigned>(item_tex_w), static_cast<unsigned>(item_tex_h),
                     glow_up_cnt, glow_ang0, glow_ang1, wmat_tx, wmat_ty, wmat_tz);
              fflush(stdout);

              assert(mm_draws > 0U);
              assert(fabsf((yaw1 - yaw0) - 0.01f) < 1e-4f);
              assert(life1 == life0 - 1U);
              assert(queued_in_dq1);
              assert(itm[0x1f3U] == 0x80U);
              assert(itm[0x1fcU] != 0U);
              assert(item_dip > 0);
              assert(item_dip_tex == item_dip);
              assert(item_tex_w == 128U && item_tex_h == 64U);
              assert(glow_up_cnt >= 4U);
              assert(fabsf((glow_ang1 - glow_ang0) - 0.06981317f) < 1e-4f);
              assert(fabsf(wmat_tx - static_cast<float>(ix)) < 0.5f);
              assert(fabsf(wmat_tz - static_cast<float>(iz)) < 0.5f);
              for (const auto& rec : g_mock_up_log) {
                assert(rec.fvf == 0x1c4U && rec.prim_count == 2U && rec.all_finite && rec.min_rhw > 0.0f);
              }

              // Verify paused mode (0x00ad63ec != 0): Phase 0 does not spin/decrement life, Phase 1 still queues render
              uint8_t* msd_pause = reinterpret_cast<uint8_t*>(cl_globals::g_MenuSlotData);
              msd_pause[0x00ad63ecU - 0x00ad2a38U] = 1U;
              cl_globals::g_GameUpdatePhase = 0U;
              CL_StageItems_TickAll();
              float yaw_paused = 0.0f;
              memcpy(&yaw_paused, itm + 0x34U, 4U);
              assert(yaw_paused == yaw1);
              CL_ClearDrawQueuesFront();
              cl_globals::g_GameUpdatePhase = 1U;
              CL_StageItems_TickAll();
              const uint32_t q_paused_cnt = CL_GetDrawQueue1(buf_idx, 0)[0] + CL_GetDrawQueue1(buf_idx, 1)[0];
              assert(q_paused_cnt >= 1U);
              msd_pause[0x00ad63ecU - 0x00ad2a38U] = 0U;

              // Verify pickup -> CL_Item_Pickup(7, 0) increments Life Recovery Gem S stock +
              // CL_StageItem_OnCollectOrb -> CL_StageItem_CollectRiseAnim -> CL_StageItem_FadeOutFree -> CL_StageItem_Free
              uint8_t* p0_u8_f = reinterpret_cast<uint8_t*>(cl_globals::g_Player0Buf);
              uint8_t* mc_f = reinterpret_cast<uint8_t*>(cl_globals::g_MissionConfigWork);
              const uint8_t inv7_before = mc_f[(0x00ad9c0cU - 0x00ad9b30U) + 7U];
              float* p0_pos_f = reinterpret_cast<float*>(p0_u8_f + 0x750U);
              p0_pos_f[0] = static_cast<float>(ix);
              p0_pos_f[1] = static_cast<float>(iy);
              p0_pos_f[2] = static_cast<float>(iz);
              CL_Stage_CheckItemPickups00505440();
              const uint8_t inv7_after = mc_f[(0x00ad9c0cU - 0x00ad9b30U) + 7U];
              assert(inv7_after == inv7_before + 1U); // Life Recovery Gem S collected into inventory
              // Item is now in CollectRiseAnim -> FadeOutFree; tick Phase 0 until freed cleanly
              cl_globals::g_GameUpdatePhase = 0U;
              for (int f = 0; f < 40; ++f) {
                CL_StageItems_TickAll();
                if (*reinterpret_cast<uint16_t*>(msd_pause + (0x00ad61b6U - 0x00ad2a38U)) == item_cnt_before) break;
              }
              assert(*reinterpret_cast<uint16_t*>(msd_pause + (0x00ad61b6U - 0x00ad2a38U)) == item_cnt_before);

              printf("[test] Task (F) StageItem yellow-dot 3D render + glow + pause + pickup lifecycle OK (mesh_fvf=0x%x glow_fvf=0x%x inv7=%u->%u cnt=%u->%u->%u)!\n",
                     static_cast<unsigned>(item_mesh_fvf), static_cast<unsigned>(g_mock_last_fvf),
                     static_cast<unsigned>(inv7_before), static_cast<unsigned>(inv7_after),
                     static_cast<unsigned>(item_cnt_before), static_cast<unsigned>(item_cnt_after_spawn),
                     static_cast<unsigned>(*reinterpret_cast<uint16_t*>(msd_pause + (0x00ad61b6U - 0x00ad2a38U))));
              fflush(stdout);
            }
            CL_Hud_Shutdown();
            CL_Stage_ClearRenderLists(2);
            CL_ActorList_Reset();
            g_strict_real_tex_verify = false;
            g_mock_tex_enable = prev_mock_tex;
            for (MockD3DTex* p : g_strict_mock_tex_pool) delete p;
            g_strict_mock_tex_pool.clear();
          }

          // Bug #88 regression (ASLR-corrected root cause: RX +0x24000 delta):
          // (A) Real-data DrawPrimitiveUP parameter verification for CL_Fx_DrawGridMeshAlpha0048bcc0 (0x0048bcc0)
          //     and g_2DVertBuf3[0x2c*2048] .bss fidelity (originally mis-symbolized before ASLR correction)
          // (B) 0x0041b4c0 / 0x0041b490 / 0x00422ef0 movie-wait return value (prevents entering ST01 with SceAvPlayer alive)
          // (C) ST01 sound bank CL_Sound_LoadBank(4) pl_00_e.gsd (0x19cce8 B) — exact ASLR-corrected std::bad_alloc site
          {
            assert(bug88_have_cam);
            cl_globals::g_D3DDeviceGlobal = reinterpret_cast<uintptr_t>(&g_mock_dev);
            cl_globals::g_D3DRenderPrimitiveReady = 1U;
            cl_globals::g_D3DTexCurW_005d30c8 = 256;
            cl_globals::g_D3DTexCurH_005d30cc = 256;
            g_mock_up_log.clear();
            g_mock_record_up = true;

            struct GridCase { int32_t rows; int32_t cols; int32_t wrap; bool with_uv; };
            const GridCase cases[4] = {
              { 12,  3, 1, false }, // real caller cl_gameplay_w3.cpp:26778
              { 16,  3, 1, false }, // real caller cl_gameplay_w3.cpp:27018 / 27366
              { 12,  3, 0, true  }, // non-wrapped with UVs + vertex colors
              { 20, 16, 1, false }, // stress: up to 1800 verts (>1024, verifies g_2DVertBuf3[0x2c*2048])
            };
            const int32_t alpha_val = 0x1000;
            for (int ci = 0; ci < 4; ++ci) {
              const int32_t R = cases[ci].rows;
              const int32_t C = cases[ci].cols;
              std::vector<float> pos_v(static_cast<size_t>(R * C) * 4U, 0.0f);
              std::vector<int32_t> uv_v(static_cast<size_t>(R * C) * 4U, 0);
              std::vector<int32_t> col_v(static_cast<size_t>(R * C) * 4U, 0x80);
              for (int32_t c = 0; c < C; ++c) {
                for (int32_t r = 0; r < R; ++r) {
                  const int32_t idx = c * R + r;
                  const float ang = (6.2831853f * static_cast<float>(r)) / static_cast<float>(R);
                  const float rad = 3.0f + static_cast<float>(c) * 1.5f;
                  pos_v[idx * 4 + 0] = bug88_sieg_pos[0] + cosf(ang) * rad;
                  pos_v[idx * 4 + 1] = bug88_sieg_pos[1] - 5.0f - static_cast<float>(c) * 0.5f;
                  pos_v[idx * 4 + 2] = bug88_sieg_pos[2] + sinf(ang) * rad;
                  pos_v[idx * 4 + 3] = 1.0f;
                  uv_v[idx * 4 + 0] = (r * 256 * 16) / R;
                  uv_v[idx * 4 + 1] = (c * 256 * 16) / C;
                }
              }
              CL_Fx_DrawGridMeshAlpha0048bcc0(
                  0U, bug88_cam_vp, pos_v.data(),
                  cases[ci].with_uv ? uv_v.data() : nullptr,
                  cases[ci].with_uv ? col_v.data() : nullptr,
                  &alpha_val, R, C, cases[ci].wrap);
            }
            g_mock_record_up = false;

            assert(g_mock_up_log.size() == 4U);
            uint32_t max_grid_prims = 0U;
            for (size_t i = 0; i < g_mock_up_log.size(); ++i) {
              const MockDrawUpRecord& rec = g_mock_up_log[i];
              assert(rec.fvf == 0x1c4U);
              assert(rec.prim_type == 4U);
              assert(rec.stride == 0x20U);
              assert(rec.prim_count > 0U && rec.prim_count * 3U <= 2048U);
              assert(rec.all_finite);
              assert(rec.min_rhw > 0.0f && rec.max_rhw < 1e6f);
              if (rec.prim_count > max_grid_prims) max_grid_prims = rec.prim_count;
            }
            assert(max_grid_prims > 341U); // 20x16 wrap emits >1024 verts (needs g_2DVertBuf3[0x2c*2048])

            // (B) Verify 0x0041b4c0 / 0x0041b490 / 0x00422ef0 return 1 while movie step < 10
            //     and only advance GameMode once movie finishes (step >= 10 -> reset step = 0).
            const uint8_t saved_logo88 = cl_globals::g_Title3DLogoEnabled;
            const int32_t saved_cur88 = cl_globals::g_ConfirmYesNoCursor;
            cl_globals::g_Title3DLogoEnabled = 1U;
            cl_globals::g_ConfirmYesNoCursor = 0;
            uint8_t* cfg88 = reinterpret_cast<uint8_t*>(cl_globals::g_GameConfig);
            const uint8_t saved_c17 = cfg88[0x17];
            const uint8_t saved_c18 = cfg88[0x18];
            cfg88[0x17] = 0U;
            cfg88[0x18] = 0U;

            assert(CL_Fade_TickOption(0U, 0U, 0) == 1U);
            assert(cl_globals::g_ConfirmYesNoCursor == 1);
            int movie_ticks = 1;
            while (CL_Fade_TickOption(0U, 0U, 0) != 0U && movie_ticks < 20) {
              ++movie_ticks;
            }
            assert(movie_ticks >= 3 && movie_ticks < 20);
            assert(cl_globals::g_ConfirmYesNoCursor == 0);

            CL_GameMode_ResetWork();
            uint16_t* gm88 = reinterpret_cast<uint16_t*>(cl_globals::g_GameModeWork);
            uint8_t* mc88 = reinterpret_cast<uint8_t*>(cl_globals::g_MissionConfigWork);
            memset(mc88, 0, 0x20U);
            gm88[2] = 0U;
            CL_GameMode_TryMovieOrAdvance(0U, 0);
            assert(gm88[2] == 0U); // Must NOT advance while PROLOGUE movie is active!
            int adv_ticks = 1;
            while (gm88[2] == 0U && adv_ticks < 20) {
              CL_GameMode_TryMovieOrAdvance(0U, 0);
              ++adv_ticks;
            }
            assert(gm88[2] == 1U && adv_ticks >= 3 && adv_ticks < 20);
            assert(cl_globals::g_ConfirmYesNoCursor == 0);

            cfg88[0x17] = saved_c17;
            cfg88[0x18] = saved_c18;
            cl_globals::g_ConfirmYesNoCursor = saved_cur88;
            cl_globals::g_Title3DLogoEnabled = saved_logo88;

            // (C) Verify ST01 CL_Sound_LoadBank(4) pl_00_e.gsd (0x19cce8 B): exact ASLR-corrected
            //     allocation that threw std::bad_alloc when unstopped SceAvPlayer exhausted 128 MiB Newlib heap on Vita HW.
            const uint32_t pl00_sz = CL_VfsGetFileSize("sound\\se\\pl_00_e.gsd");
            assert(pl00_sz == 0x0019cce8U);
            cl_globals::g_SoundEnabled = 1U;
            CL_Sound_LoadStageBanks(0, 1);
            assert(cl_globals::g_SoundGroupLoaded[4] == 4 || cl_globals::g_SoundGroupLoaded[4] == 5);

            printf("[test] Bug #88 GridMesh0048bcc0(draws=%zu max_prims=%u) + MovieWait(ticks=%d) + pl_00_e.gsd(%u B) OK!\n",
                   g_mock_up_log.size(), static_cast<unsigned>(max_grid_prims),
                   adv_ticks, static_cast<unsigned>(pl00_sz));
            fflush(stdout);
          }

          // PS Vita HW Test 2 Thanatos Summon crash regression:
          // Real y009.cpc (slot 0x29) CL_Cpc_RelocatePointersAlt places tmpl+0x150 (sm_arr)
          // at a 2-byte-aligned offset (% 4 == 2), so CL_SceneMeshObj_BuildBonePalette passes
          // 2-byte-aligned inv_bind = sm+0x84 to CL_Mat4_MulRev -> CL_Mat4_Mul (ARMv7 vldr fault).
          {
            // (A) Direct misaligned-pointer verification for matrix/vec helpers
            const float ref_a[16] = {
              1.0f, 0.25f, -0.5f, 0.0f,
              -0.25f, 1.0f, 0.75f, 0.0f,
              0.5f, -0.75f, 1.0f, 0.0f,
              -2.12f, 36.107f, 3.537f, 1.0f
            };
            const float ref_b[16] = {
              0.866f, 0.5f, 0.0f, 0.0f,
              -0.5f, 0.866f, 0.0f, 0.0f,
              0.0f, 0.0f, 1.0f, 0.0f,
              10.0f, -20.0f, 30.0f, 1.0f
            };
            float ref_mul[16]{}, ref_rev[16]{}, ref_tr[16]{}, ref_inv[16]{};
            float ref_tc[4]{}, ref_tp[3]{};
            const float v4_in[4] = { 1.5f, -2.5f, 3.25f, 1.0f };
            CL_Mat4_Mul(ref_mul, ref_a, ref_b);
            CL_Mat4_MulRev(ref_rev, ref_b, ref_a);
            CL_Mat4_Transpose(ref_tr, ref_a);
            CL_Mat4_InvRigid(ref_inv, ref_b);
            CL_Vec3_TransformCoord(ref_tc, v4_in, ref_a);
            CL_Vec3_TransformPoint4x3(ref_tp, ref_a, v4_in);

            for (size_t mis = 1U; mis <= 3U; ++mis) {
              std::vector<uint8_t> ba(64U + 4U, 0U), bb(64U + 4U, 0U), bo(64U + 4U, 0U), bv(16U + 4U, 0U);
              memcpy(ba.data() + mis, ref_a, 64U);
              memcpy(bb.data() + mis, ref_b, 64U);
              memcpy(bv.data() + mis, v4_in, 16U);
              const float* ua = reinterpret_cast<const float*>(ba.data() + mis);
              const float* ub = reinterpret_cast<const float*>(bb.data() + mis);
              const float* uv = reinterpret_cast<const float*>(bv.data() + mis);
              float* uo = reinterpret_cast<float*>(bo.data() + mis);

              CL_Mat4_Mul(uo, ua, ub);
              assert(memcmp(uo, ref_mul, 64U) == 0);
              CL_Mat4_MulRev(uo, ub, ua);
              assert(memcmp(uo, ref_rev, 64U) == 0);
              CL_Mat4_Transpose(uo, ua);
              assert(memcmp(uo, ref_tr, 64U) == 0);
              CL_Mat4_InvRigid(uo, ub);
              assert(memcmp(uo, ref_inv, 64U) == 0);
              CL_Vec3_TransformCoord(uo, uv, ua);
              assert(memcmp(uo, ref_tc, 16U) == 0);
              CL_Vec3_TransformPoint4x3(uo, ua, uv);
              assert(memcmp(uo, ref_tp, 12U) == 0);
            }

            // (B) Real y009.cpc (Thanatos slot 0x29) misaligned sm_arr + BuildBonePalette + Render
            assert(CL_Cpc_LoadSlot(0x29) == 1U);
            uint8_t* slot29 = static_cast<uint8_t*>(CL_Cpc_GetSlot(0x29));
            assert(slot29 != nullptr);
            uint32_t mdl_h = 0U;
            memcpy(&mdl_h, slot29 + 0x190U, 4U);
            uint8_t* th_mdl = cl_decomp::cl_ptr32_decode<uint8_t>(mdl_h);
            assert(th_mdl != nullptr);
            uint32_t cpc_h = 0U, meshes_h = 0U;
            memcpy(&cpc_h, th_mdl + 0x0cU, 4U);
            memcpy(&meshes_h, th_mdl + 0x108U, 4U);
            const uint8_t* th_cpc = cl_decomp::cl_ptr32_decode<const uint8_t>(cpc_h);
            const uint32_t* th_meshes = cl_decomp::cl_ptr32_decode<const uint32_t>(meshes_h);
            assert(th_cpc != nullptr && th_meshes != nullptr);
            uint8_t* th_mo = cl_decomp::cl_ptr32_decode<uint8_t>(th_meshes[0]);
            assert(th_mo != nullptr);
            uint32_t tmpl_h = 0U;
            memcpy(&tmpl_h, th_mo + 4U, 4U);
            const uint8_t* th_tmpl = cl_decomp::cl_ptr32_decode<const uint8_t>(tmpl_h);
            assert(th_tmpl != nullptr);

            uint32_t sm_off32 = 0U;
            int32_t n_pal = 0;
            memcpy(&sm_off32, th_tmpl + 0x150U, 4U);
            memcpy(&n_pal, th_tmpl + 0x154U, 4U);
            assert(n_pal == 11);
            assert((sm_off32 & 3U) == 2U); // exact 2-byte unaligned offset in y009.cpc (0x59966)

            uint32_t pal_h = 0U;
            const int32_t n_bones = CL_SceneMeshObj_BuildBonePalette(th_mo, &pal_h);
            assert(n_bones == 12);
            float* pal = cl_decomp::cl_ptr32_decode<float>(pal_h);
            assert(pal != nullptr);

            // Verify each bone palette entry matches aligned CL_Mat4_MulRev with sm+0x84 copied to aligned buffer
            uint32_t mnodes_h = 0U;
            memcpy(&mnodes_h, th_mdl + 0x100U, 4U);
            const uint32_t* mnodes = cl_decomp::cl_ptr32_decode<const uint32_t>(mnodes_h);
            const uint8_t* sm_arr = th_cpc + sm_off32;
            for (int32_t bi = 0; bi < n_pal; ++bi) {
              const uint8_t* sm = sm_arr + static_cast<size_t>(bi) * 0xfcU;
              int32_t b_idx = -1;
              memcpy(&b_idx, sm + 0x80U, 4U);
              assert(b_idx >= 0);
              const uint8_t* b_node = cl_decomp::cl_ptr32_decode<const uint8_t>(mnodes[b_idx]);
              float aligned_inv[16]{};
              float expected[16]{};
              memcpy(aligned_inv, sm + 0x84U, 64U);
              CL_Mat4_MulRev(expected, reinterpret_cast<const float*>(b_node + 0x58U), aligned_inv);
              assert(memcmp(pal + static_cast<size_t>(bi + 1) * 16U, expected, 64U) == 0);
            }
            free(pal);

            // Render Thanatos mesh_obj through CL_SceneMeshObj_Render with mock D3D device
            cl_globals::g_D3DDeviceGlobal = reinterpret_cast<uintptr_t>(&g_mock_dev);
            g_mock_dip_calls = 0;
            CL_SceneMeshObj_Render(th_mo);
            assert(g_mock_dip_calls > 0);
            printf("[test] Thanatos (y009.cpc) unaligned BuildBonePalette OK (sm_off=0x%x mod4=%u bones=%d dip=%d)!\n",
                   static_cast<unsigned>(sm_off32), static_cast<unsigned>(sm_off32 & 3U),
                   n_bones, g_mock_dip_calls);
            fflush(stdout);
            // Verify CL_Cpc_ReleaseSlotModels(0x29) exercises CL_StageModel_Destroy cleanly
            // on mode==1 (interior t_arr pointer must not be freed).
            assert(CL_Cpc_ReleaseSlotModels(0x29) == 1U);

            // Verify Task (D) audit fixes:
            // (1) CL_StageGrid_ReleaseAll frees both tile[0] and sub_obj slots tile[1..sub_cnt].
            {
              std::vector<uint8_t> mock_grid(0xb000U, 0U);
              void* t0 = CL_VfsPool_Alloc(0x8b8U, 0);
              void* s0 = CL_VfsPool_Alloc(0x8b8U, 0);
              void* s1 = CL_VfsPool_Alloc(0x8b8U, 0);
              assert(t0 && s0 && s1);
              uint32_t* tile0 = reinterpret_cast<uint32_t*>(mock_grid.data() + 4U);
              tile0[0] = cl_decomp::cl_ptr32_encode(t0);
              tile0[1] = cl_decomp::cl_ptr32_encode(s0);
              tile0[2] = cl_decomp::cl_ptr32_encode(s1);
              mock_grid[4U + 0x50U] = 2U; // sub_cnt = 2
              const uintptr_t saved_grid = cl_globals::g_StageSlotPtr;
              cl_globals::g_StageSlotPtr = reinterpret_cast<uintptr_t>(mock_grid.data());
              assert(CL_StageGrid_ReleaseAll() == 1U);
              assert(tile0[0] == 0U && tile0[1] == 0U && tile0[2] == 0U);
              cl_globals::g_StageSlotPtr = saved_grid;
              CL_VfsSlot_ResetAll();
            }

            // (2) CL_TexCache_ReleaseByHandle stops before walking onto g_TexCacheRoot_01b4e068
            //     when dec_count exceeds the list length to head.
            {
              const uintptr_t saved_dev_tc = cl_globals::g_D3DDeviceGlobal;
              cl_globals::g_D3DDeviceGlobal = 0U;
              static const uint8_t kDummyTex[16] = { 1, 2, 3, 4 };
              const uint32_t cnt_before = cl_globals::g_TexCacheCount;
              void* th = CL_TexCache_FindOrCreateMem(kDummyTex, sizeof(kDummyTex), 0xdeadbeefU, 0U, 0U, 1U);
              assert(th != nullptr);
              assert(cl_globals::g_TexCacheCount == cnt_before + 1U);
              CL_TexCache_ReleaseByHandle(th, 4); // dec_count > 1 crosses sentinel without fix
              assert(cl_globals::g_TexCacheCount == cnt_before);
              cl_globals::g_D3DDeviceGlobal = saved_dev_tc;
            }

            // (3) CL_StageModel_Destroy frees heap-allocated groups on mode==0 cleanly.
            {
              const uintptr_t saved_dev_sm = cl_globals::g_D3DDeviceGlobal;
              cl_globals::g_D3DDeviceGlobal = 0U;
              alignas(16) uint8_t fake_mode0_cpc[0x80]{};
              void* sm_obj = nullptr;
              assert(CL_SceneObj_AllocTyped(&sm_obj, fake_mode0_cpc, 5U, 0x40U, 1U) == 1U);
              assert(sm_obj != nullptr);
              uint32_t sm_h = cl_decomp::cl_ptr32_encode(sm_obj);
              CL_SceneObj_FreeTyped(&sm_h, 5U, 1);
              assert(sm_h == 0U);
              cl_globals::g_D3DDeviceGlobal = saved_dev_sm;
            }

            printf("[test] Task (D) StageGrid sub_obj + TexCache sentinel + StageModel_Destroy OK!\n");
            fflush(stdout);

            // Verify Task (B) menu BG regression: Intermission/Options/Load IBG texture table + MsgWinWork sync
            {
              const uintptr_t saved_dev_bg = cl_globals::g_D3DDeviceGlobal;
              cl_globals::g_D3DDeviceGlobal = reinterpret_cast<uintptr_t>(&g_mock_dev);
              CL_VfsSlot_ResetAll();
              uint8_t* mw = reinterpret_cast<uint8_t*>(cl_globals::g_MsgWinWork);
              memset(mw, 0, sizeof(cl_globals::g_MsgWinWork));
              CL_Inter_InitUiSlots0040ddf0(mw);
              for (int i = 0; i < 25; ++i) {
                assert(cl_globals::g_Unk00673238[i] != 0U);
              }
              CL_MsgBox_Open(0x0f); // OPTIONS (IBG30_08.TM2, tex_idx=15)
              assert(cl_globals::g_MsgBoxType == 0x0f && mw[0x68] == 0x0f);
              assert(cl_globals::g_MsgBoxOpen == 1U && mw[0x6e] == 1U);
              CL_Inter_TickBgCrossfade0040de50(mw);
              assert(mw[0x6a + mw[0x6e] * 2] == 15U);
              CL_VfsSlot_ResetAll();
              cl_globals::g_D3DDeviceGlobal = saved_dev_bg;
              printf("[test] Task (B) menu BG IBG table (25/25) + MsgWinWork sync OK!\n");
              fflush(stdout);
            }

            // Verify Task (C) PS Vita Low default graphics quality profile & option mapping
            {
              // 1. Original PC Ghidra defaults remain verbatim on Host (!CL_VITA)
              CL_GameConfig_InitDefaults();
              uint8_t* cfg8 = reinterpret_cast<uint8_t*>(cl_globals::g_GameConfig);
              assert(cfg8[0x23] == 1U); // PC Shadow = MID
              assert(cfg8[0x24] == 1U); // PC Effect = ON
              assert(cfg8[0x25] == 1U); // PC Focus Blur = ON
              assert(cfg8[0x26] == 2U); // PC CharacterQuality = HIGH
              assert(cfg8[0x28] == 0U); // PC Lighting Model = LOW

              // 2. PS Vita Low default profile sets all 5 OPTIONS -> GRAPHIC fields + runtime globals to Low/Off
              cl_decomp::cl_plat_apply_vita_low_gfx_defaults(cfg8);
              assert(cfg8[0x23] == 0U); // Shadow = LOW
              assert(cfg8[0x24] == 0U); // Effect = OFF
              assert(cfg8[0x25] == 0U); // Focus Blur = OFF
              assert(cfg8[0x26] == 0U); // CharacterQuality = LOW
              assert(cfg8[0x28] == 0U); // Lighting Model = LOW
              assert(cl_globals::g_D3DShadowMapCap_005d6364 == 0);
              assert(cl_globals::g_CameraNearClampMode == 0U);
              assert(cl_globals::g_D3DSoftShadowCap_005d6360 == 0);
              assert(cl_globals::g_StageEnvAlphaMode == 0U);
              assert(cl_globals::g_BumpOrDualTexMode == 0U);
              assert(cl_globals::g_D3DInitReady == 0U);
              assert(cl_globals::g_D3DTexPixelMode == 0U);
              assert(cl_globals::g_D3DShaderCapMode == 1U);

              // 3. In-game OPTIONS -> GRAPHIC choice lookup (0x00404f30) resolves all 5 rows to LOW / OFF
              static const uint32_t kGfxRows[5][8] = {
                  {0U, 2U, 4U, 2U, 0U, 0U, 0U, 0U}, // CharacterQuality (cfg[0x26]): [0]=HIGH(2), [1]=LOW(0)
                  {0U, 2U, 6U, 2U, 0U, 0U, 0U, 0U}, // Lighting Model   (cfg[0x28]): [0]=HIGH(2), [1]=LOW(0)
                  {0U, 2U, 2U, 1U, 0U, 0U, 0U, 0U}, // Effect           (cfg[0x24]): [0]=ON(1),   [1]=OFF(0)
                  {0U, 3U, 1U, 2U, 1U, 0U, 0U, 0U}, // Shadow           (cfg[0x23]): [0]=HIGH(2), [1]=MID(1), [2]=LOW(0)
                  {0U, 2U, 3U, 1U, 0U, 0U, 0U, 0U}, // Focus Blur       (cfg[0x25]): [0]=ON(1),   [1]=OFF(0)
              };
              assert(CL_Unk00404f30(kGfxRows[0]) == 1); // CharacterQuality -> LOW
              assert(CL_Unk00404f30(kGfxRows[1]) == 1); // Lighting Model   -> LOW
              assert(CL_Unk00404f30(kGfxRows[2]) == 1); // Effect           -> OFF
              assert(CL_Unk00404f30(kGfxRows[3]) == 2); // Shadow           -> LOW
              assert(CL_Unk00404f30(kGfxRows[4]) == 1); // Focus Blur       -> OFF

              // 4. Heavy passes early-exit cleanly under Low settings:
              //    (a) Shadow = LOW (0) clears shadow queue without touching D3D
              uint32_t* sq = reinterpret_cast<uint32_t*>(cl_globals::g_ShadowAuraAndQueue_00a80df8 + 0x180U);
              sq[0] = 3U;
              CL_ShadowQueue_RenderAndClear();
              assert(sq[0] == 0U);
              //    (b) CharacterQuality = LOW (0) skips CL_Player_DrawWeaponAura_00432e40 safely
              CL_Player_DrawWeaponAura_00432e40(nullptr, 0, 0, 0, 0);

              // 5. cl_plat_d3d_sync_render_opts mirrors CL_Unk004e2df0 (0x004e2df0) & 0x004e2050
              cl_globals::g_BumpOrDualTexMode = 2U;
              cl_globals::g_CameraNearClampMode = 1U;
              cl_decomp::cl_plat_d3d_sync_render_opts();
              assert(cl_globals::g_D3DTexPixelMode == 2U && cl_globals::g_D3DShaderCapMode == 3U && cl_globals::g_D3DInitReady == 1U);
              cl_decomp::cl_plat_init_vita_low_gfx_state();
              assert(cl_globals::g_D3DTexPixelMode == 0U && cl_globals::g_D3DShaderCapMode == 1U && cl_globals::g_D3DInitReady == 0U);

              // 6. config.txt default drawmode=0 (normal) and outputfps=0 (none)
              cl_globals::g_ConfigDrawMode = 0U;
              cl_globals::g_ConfigOutputFps = 0U;
              assert(CL_LoadConfigTxt() == 1U);
              assert(cl_globals::g_ConfigDrawMode == 0U && cl_globals::g_ConfigOutputFps == 0U);

              printf("[test] Task (C) PS Vita Low default graphics quality profile OK!\n");
              fflush(stdout);
            }
          }
        }
      }
    }
  }

  // Task (A) regression: PS Vita pad & analog stick mapping verification
  {
    auto decode_btn = [](const uint8_t pkt[32]) -> uint32_t {
      uint32_t btn = ((static_cast<uint32_t>(pkt[2]) << 8U) | static_cast<uint32_t>(pkt[3])) ^ 0xffffU;
      return (btn == 0xffffU) ? 0U : btn;
    };

    // 1. Neutral packet header, active-low button idle state, and center analog axes
    {
      cl_decomp::VitaPadInput in{};
      in.is_ext2 = true;
      in.lx = 0x80U; in.ly = 0x80U; in.rx = 0x80U; in.ry = 0x80U;
      uint8_t pkt[32]{};
      cl_decomp::vita_build_cl_pad_packet(in, pkt);
      assert(pkt[0] == 0x00U && pkt[1] == 0x74U);
      assert(pkt[2] == 0xffU && pkt[3] == 0xffU);
      assert(pkt[4] == 0x80U && pkt[5] == 0x80U && pkt[6] == 0x80U && pkt[7] == 0x80U);
      for (int i = 8; i < 32; ++i) assert(pkt[i] == 0xffU);
      assert(decode_btn(pkt) == 0U);
    }

    // 2. Every button bit in Ext2 mode vs ChaosLegion.exe DualShock 2 masks & g_GameConfig defaults
    CL_GameConfig_InitDefaults();
    const uint16_t* cfg16 = reinterpret_cast<const uint16_t*>(cl_globals::g_GameConfig);
    assert(cfg16[0] == 0x0080U); // Square   -> Attack
    assert(cfg16[1] == 0x0010U); // Triangle -> Attack Orders / Assist
    assert(cfg16[2] == 0x0040U); // Cross    -> Jump / Evade
    assert(cfg16[3] == 0x0020U); // Circle   -> Lock-On Shot / Switch Target
    assert(cfg16[4] == 0x0004U); // L1       -> Mode Change (Summon/Recall Legion)
    assert(cfg16[5] == 0x0001U); // L2       -> Switch Crests
    assert(cfg16[6] == 0x0008U); // R1       -> Parallel Movement / Lock-On / Dodge
    assert(cfg16[7] == 0x0002U); // R2       -> Force Styles (Active/Passive)

    struct BtnCase {
      uint32_t vita_btn;
      uint32_t expect_cl_mask;
      uint8_t expect_pkt2;
      uint8_t expect_pkt3;
    };
    const BtnCase ext2_cases[] = {
      { cl_decomp::kVitaBtnSelect,   0x0100U, 0xfeU, 0xffU },
      { cl_decomp::kVitaBtnL3,       0x0200U, 0xfdU, 0xffU },
      { cl_decomp::kVitaBtnR3,       0x0400U, 0xfbU, 0xffU },
      { cl_decomp::kVitaBtnStart,    0x0800U, 0xf7U, 0xffU },
      { cl_decomp::kVitaBtnUp,       0x1000U, 0xefU, 0xffU },
      { cl_decomp::kVitaBtnRight,    0x2000U, 0xdfU, 0xffU },
      { cl_decomp::kVitaBtnDown,     0x4000U, 0xbfU, 0xffU },
      { cl_decomp::kVitaBtnLeft,     0x8000U, 0x7fU, 0xffU },
      { cl_decomp::kVitaBtnLTrigger, 0x0001U, 0xffU, 0xfeU }, // Ext2 L2 -> Switch Crests
      { cl_decomp::kVitaBtnRTrigger, 0x0002U, 0xffU, 0xfdU }, // Ext2 R2 -> Force Styles
      { cl_decomp::kVitaBtnL1,       0x0004U, 0xffU, 0xfbU }, // Ext2 L1 -> Mode Change
      { cl_decomp::kVitaBtnR1,       0x0008U, 0xffU, 0xf7U }, // Ext2 R1 -> Parallel Movement
      { cl_decomp::kVitaBtnTriangle, 0x0010U, 0xffU, 0xefU }, // Triangle -> Attack Orders
      { cl_decomp::kVitaBtnCircle,   0x0020U, 0xffU, 0xdfU }, // Circle   -> Lock-On Shot
      { cl_decomp::kVitaBtnCross,    0x0040U, 0xffU, 0xbfU }, // Cross    -> Jump
      { cl_decomp::kVitaBtnSquare,   0x0080U, 0xffU, 0x7fU }, // Square   -> Attack
    };
    for (const BtnCase& tc : ext2_cases) {
      cl_decomp::VitaPadInput in{};
      in.buttons = tc.vita_btn;
      in.is_ext2 = true;
      in.lx = 0x80U; in.ly = 0x80U; in.rx = 0x80U; in.ry = 0x80U;
      in.menu_mode = false;
      uint8_t pkt[32]{};
      cl_decomp::vita_build_cl_pad_packet(in, pkt);
      assert(pkt[2] == tc.expect_pkt2);
      assert(pkt[3] == tc.expect_pkt3);
      assert(decode_btn(pkt) == tc.expect_cl_mask);
    }

    // 3. Legacy sceCtrlPeekBufferPositive fallback: LTRIGGER->L1 (0x0004), RTRIGGER->R1 (0x0008)
    {
      cl_decomp::VitaPadInput in{};
      in.is_ext2 = false;
      in.lx = 0x80U; in.ly = 0x80U; in.rx = 0x80U; in.ry = 0x80U;
      uint8_t pkt[32]{};
      in.buttons = cl_decomp::kVitaBtnLTrigger;
      cl_decomp::vita_build_cl_pad_packet(in, pkt);
      assert(decode_btn(pkt) == 0x0004U);
      in.buttons = cl_decomp::kVitaBtnRTrigger;
      cl_decomp::vita_build_cl_pad_packet(in, pkt);
      assert(decode_btn(pkt) == 0x0008U);
    }

    // 4. Rear touchpad safe zones for L2 (Switch Crests) / R2 (Force Styles) & palm/grip rejection
    {
      uint8_t pkt[32]{};
      cl_decomp::VitaPadInput in{};
      in.is_ext2 = true;
      in.lx = 0x80U; in.ly = 0x80U; in.rx = 0x80U; in.ry = 0x80U;

      // Upper-left safe zone triggers L2 (0x0001)
      const cl_decomp::VitaRearTouchPoint l2_ok = { 450, 260 };
      in.rear_touches = &l2_ok; in.rear_touch_count = 1U;
      cl_decomp::vita_build_cl_pad_packet(in, pkt);
      assert(decode_btn(pkt) == 0x0001U);

      // Upper-right safe zone triggers R2 (0x0002)
      const cl_decomp::VitaRearTouchPoint r2_ok = { 1450, 260 };
      in.rear_touches = &r2_ok; in.rear_touch_count = 1U;
      cl_decomp::vita_build_cl_pad_packet(in, pkt);
      assert(decode_btn(pkt) == 0x0002U);

      // Both upper zones simultaneously trigger L2 | R2 (0x0003)
      const cl_decomp::VitaRearTouchPoint both_ok[2] = { { 450, 300 }, { 1450, 300 } };
      in.rear_touches = both_ok; in.rear_touch_count = 2U;
      cl_decomp::vita_build_cl_pad_packet(in, pkt);
      assert(decode_btn(pkt) == 0x0003U);

      // Grip fingers on bottom half, outer bezels, top bezel, and center dead-gap MUST be ignored
      const cl_decomp::VitaRearTouchPoint rejected[] = {
        { 450, 600 },   // lower-left grip
        { 1450, 600 },  // lower-right grip
        { 960, 260 },   // center dead-gap
        { 80, 260 },    // left outer bezel
        { 1840, 260 },  // right outer bezel
        { 450, 108 },   // top outer bezel
      };
      for (const auto& pt : rejected) {
        in.rear_touches = &pt; in.rear_touch_count = 1U;
        cl_decomp::vita_build_cl_pad_packet(in, pkt);
        assert(decode_btn(pkt) == 0U);
      }
    }

    // 5. Menu mode (g_InputActivePort == 0): Cross confirms (0x0080) without causing a
    //    spurious rising-edge Jump (0x0040) when transitioning into combat while releasing Cross
    {
      cl_decomp::VitaPadInput in{};
      in.buttons = cl_decomp::kVitaBtnCross;
      in.is_ext2 = true;
      in.lx = 0x80U; in.ly = 0x80U; in.rx = 0x80U; in.ry = 0x80U;
      in.menu_mode = true;
      uint8_t pkt_menu[32]{};
      cl_decomp::vita_build_cl_pad_packet(in, pkt_menu);
      const uint32_t btn_menu = decode_btn(pkt_menu);
      assert((btn_menu & 0x0880U) != 0U); // confirms menus
      assert((btn_menu & 0x0020U) == 0U); // never cancels
      assert((btn_menu & 0x0040U) != 0U); // holds 0x0040 so transition has no rising edge

      in.menu_mode = false;
      uint8_t pkt_combat[32]{};
      cl_decomp::vita_build_cl_pad_packet(in, pkt_combat);
      const uint32_t btn_combat = decode_btn(pkt_combat);
      assert(btn_combat == 0x0040U);
      const uint32_t trig_on_transition = (~btn_menu) & btn_combat;
      assert(trig_on_transition == 0U); // ZERO spurious Jump or Attack on menu->combat exit!
    }

    // 6. Left Stick radial deadzone & 8-way angle accuracy via CL_Pad_CalcStickAngle (0x00432590)
    {
      struct StickCase { uint8_t lx, ly; int32_t expect_ang; int32_t tol; };
      const StickCase lcases[] = {
        { 128, 128,   -1, 0 }, // center
        { 140, 118,   -1, 0 }, // Vita drift inside r<=22
        { 128,  96, 0x00, 1 }, // mild UP (~25%) clears CL ±72 deadzone
        { 128,   0, 0x00, 1 }, // full UP
        { 154, 102, 0x20, 2 }, // mild UP-RIGHT diagonal
        { 255,   0, 0x20, 2 }, // full UP-RIGHT
        { 160, 128, 0x40, 1 }, // mild RIGHT
        { 255, 128, 0x40, 1 }, // full RIGHT
        { 154, 154, 0x60, 2 }, // mild DOWN-RIGHT
        { 255, 255, 0x60, 2 }, // full DOWN-RIGHT
        { 128, 160, 0x80, 1 }, // mild DOWN
        { 128, 255, 0x80, 1 }, // full DOWN
        { 102, 154, 0xa0, 2 }, // mild DOWN-LEFT
        {   0, 255, 0xa0, 2 }, // full DOWN-LEFT
        {  96, 128, 0xc0, 1 }, // mild LEFT
        {   0, 128, 0xc0, 1 }, // full LEFT
        { 102, 102, 0xe0, 2 }, // mild UP-LEFT
        {   0,   0, 0xe0, 2 }, // full UP-LEFT
      };
      for (const StickCase& sc : lcases) {
        cl_decomp::VitaPadInput in{};
        in.is_ext2 = true;
        in.lx = sc.lx; in.ly = sc.ly; in.rx = 0x80U; in.ry = 0x80U;
        uint8_t pkt[32]{};
        cl_decomp::vita_build_cl_pad_packet(in, pkt);
        cl_globals::g_PadAxisRaw[2] = pkt[6];
        cl_globals::g_PadAxisRaw[3] = pkt[7];
        const int32_t ang = CL_Pad_CalcStickAngle(0, 1);
        if (sc.expect_ang == -1) {
          assert(ang == -1);
          assert(pkt[6] == 0x80U && pkt[7] == 0x80U);
        } else {
          assert(ang >= 0);
          assert(abs(ang - sc.expect_ang) <= sc.tol);
        }
      }
    }

    // 7. Right Stick (Camera Orbit) deadzone, linear scaling & non-inverted orientation
    {
      // Inside deadzone (±22) -> strictly centered 0x80
      assert(cl_decomp::vita_map_right_axis(128) == 0x80U);
      assert(cl_decomp::vita_map_right_axis(106) == 0x80U);
      assert(cl_decomp::vita_map_right_axis(150) == 0x80U);

      // Left / Up (< 128 - 22) -> maps monotonically into [0x00..0x3f] (< 0x40 camera threshold)
      const uint8_t mild_neg = cl_decomp::vita_map_right_axis(100);
      const uint8_t half_neg = cl_decomp::vita_map_right_axis(57);
      const uint8_t full_neg = cl_decomp::vita_map_right_axis(0);
      assert(mild_neg < 0x40U && half_neg < mild_neg && full_neg == 0x00U);

      // Right / Down (> 128 + 22) -> maps monotonically into [0xc1..0xff] (> 0xc0 camera threshold)
      const uint8_t mild_pos = cl_decomp::vita_map_right_axis(156);
      const uint8_t half_pos = cl_decomp::vita_map_right_axis(199);
      const uint8_t full_pos = cl_decomp::vita_map_right_axis(255);
      assert(mild_pos > 0xc0U && half_pos > mild_pos && full_pos == 0xffU);

      // Verify packet byte placement: pkt[4]=RX, pkt[5]=RY
      cl_decomp::VitaPadInput in{};
      in.is_ext2 = true;
      in.lx = 0x80U; in.ly = 0x80U; in.rx = 0U; in.ry = 255U;
      uint8_t pkt[32]{};
      cl_decomp::vita_build_cl_pad_packet(in, pkt);
      assert(pkt[4] == 0x00U && pkt[5] == 0xffU);
    }

    printf("[test] Task (A) PS Vita keymap (16 buttons, Ext2/fallback, rear safe zones, menu Cross, L/R sticks) OK!\n");
    fflush(stdout);
  }

  // Real-Vita GPU Hardware Skinning regression suite:
  // Verifies CLSkinnedVertex F32 layout/alignment, native Cg shader invariants,
  // vita_parse_vs_decl, vita_sanitize_bone_vec4_index, and convert_dip_skinned_to_gpu
  // (weight compaction, normalization, NaN/negative/OOB/non-mult3 clamping, n_weights < 4, max_bone_vec4).
  {
    // 1. Struct layout & alignment (F32 bone indices, 68 B stride, zero U8 indices)
    static_assert(sizeof(cl_vita::CLVertex) == 36U, "CLVertex must stay 36 B");
    static_assert(sizeof(cl_vita::CLSkinnedVertex) == 68U, "CLSkinnedVertex must be 68 B (F32 bi0..bi3)");
    static_assert(offsetof(cl_vita::CLSkinnedVertex, bi0) == 52U, "bi0 must be 4-byte aligned at +52");
    static_assert(sizeof(cl_vita::CLSkinnedVertex::bi0) == 4U, "bi0 must be 32-bit float");
    static_assert(sizeof(cl_vita::CLSkinnedVertex::bi3) == 4U, "bi3 must be 32-bit float");

    // 2. Native Cg shader contract checks (no scalar uniforms, mul(p, u_wvp), TEXCOORD varyings, [0..69] clamp)
    assert(strstr(cl_vita::kVsStandardCg, "uniform float ") == nullptr);
    assert(strstr(cl_vita::kVsSkinnedCg,  "uniform float ") == nullptr);
    assert(strstr(cl_vita::kFsOpaqueCg,   "uniform float ") == nullptr);
    assert(strstr(cl_vita::kFsAlphaGreaterCg, "uniform float ") == nullptr);
    assert(strstr(cl_vita::kFsStandardCg, "uniform float ") == nullptr);
    assert(strstr(cl_vita::kVsStandardCg, "uniform float4   u_vtx_flags") != nullptr);
    assert(strstr(cl_vita::kVsSkinnedCg,  "uniform float4   u_vtx_flags") != nullptr);
    assert(strstr(cl_vita::kVsStandardCg, "mul(float4(in_pos, 1.0f), u_wvp)") != nullptr);
    assert(strstr(cl_vita::kVsSkinnedCg,  "mul(float4(spos, 1.0f), u_wvp)") != nullptr);
    assert(strstr(cl_vita::kVsSkinnedCg,  "clamp(floor(in_bone_idx.x + 0.5f), 0.0f, 69.0f)") != nullptr);
    assert(strstr(cl_vita::kVsStandardCg, "out float4 v_color : TEXCOORD0") != nullptr);
    assert(strstr(cl_vita::kVsSkinnedCg,  "out float4 v_color : TEXCOORD0") != nullptr);
    assert(strstr(cl_vita::kFsOpaqueCg,   "float4 v_color : TEXCOORD0") != nullptr);
    assert(strstr(cl_vita::kFsAlphaGreaterCg, "float4 v_color : TEXCOORD0") != nullptr);
    assert(strstr(cl_vita::kFsStandardCg, "float4 v_color : TEXCOORD0") != nullptr);
    assert(strstr(cl_vita::kVsSkinnedCg,  "attribute ") == nullptr);
    assert(strstr(cl_vita::kVsSkinnedCg,  "gl_Position") == nullptr);
    // All 4 lanes of u_vtx_flags, u_fog_color, and u_alpha_test must be live (prevents SceShaccCg sub-16B shrinking)
    assert(strstr(cl_vita::kVsStandardCg, "u_vtx_flags.x") != nullptr &&
           strstr(cl_vita::kVsStandardCg, "u_vtx_flags.y") != nullptr &&
           strstr(cl_vita::kVsStandardCg, "u_vtx_flags.z") != nullptr &&
           strstr(cl_vita::kVsStandardCg, "u_vtx_flags.w") != nullptr);
    assert(strstr(cl_vita::kVsSkinnedCg,  "u_vtx_flags.x") != nullptr &&
           strstr(cl_vita::kVsSkinnedCg,  "u_vtx_flags.y") != nullptr &&
           strstr(cl_vita::kVsSkinnedCg,  "u_vtx_flags.z") != nullptr &&
           strstr(cl_vita::kVsSkinnedCg,  "u_vtx_flags.w") != nullptr);
    assert(strstr(cl_vita::kFsOpaqueCg,       "u_fog_color.w") != nullptr);
    assert(strstr(cl_vita::kFsAlphaGreaterCg, "u_fog_color.w") != nullptr);
    assert(strstr(cl_vita::kFsStandardCg,     "u_fog_color.w") != nullptr &&
           strstr(cl_vita::kFsStandardCg,     "u_alpha_test.w") != nullptr);

    // 3. D3D8 vertex shader decl parsing (matches CL g_D3DShader88b8[1] / g_D3DShader88c0[1] & unskinned)
    const uint32_t decl_skin4[] = {
      0x20000000U, 0x40020000U, 0x40030001U, 0x40030002U, 0x40020003U, 0x40010004U, 0xffffffffU
    };
    cl_decomp::VitaVSDeclInfo info4{};
    cl_decomp::vita_parse_vs_decl(info4, decl_skin4);
    assert(info4.valid && info4.skinned && info4.n_weights == 4U);
    assert(info4.pos_off == 0U && info4.w_off == 12U && info4.idx_off == 28U);
    assert(info4.has_norm && info4.norm_off == 44U && info4.has_uv && info4.uv_off == 56U);
    assert(!info4.has_diff && info4.min_stride == 64U);

    // Also verify n_weights < 4 decl (2-weight FLOAT2 + FLOAT2) and unskinned reg1 FLOAT3 normal
    const uint32_t decl_skin2[] = {
      0x20000000U, 0x40020000U, 0x40010001U, 0x40010002U, 0x40020003U, 0x40010004U, 0xffffffffU
    };
    cl_decomp::VitaVSDeclInfo info2{};
    cl_decomp::vita_parse_vs_decl(info2, decl_skin2);
    assert(info2.valid && info2.skinned && info2.n_weights == 2U);
    assert(info2.w_off == 12U && info2.idx_off == 20U && info2.norm_off == 28U && info2.uv_off == 40U);

    const uint32_t decl_rigid[] = {
      0x20000000U, 0x40020000U, 0x40020001U, 0x40010002U, 0xffffffffU
    };
    cl_decomp::VitaVSDeclInfo info_r{};
    cl_decomp::vita_parse_vs_decl(info_r, decl_rigid);
    assert(info_r.valid && !info_r.skinned && info_r.has_norm && info_r.norm_off == 12U && info_r.has_uv && info_r.uv_off == 24U);

    // 4. Bone index sanitization (valid mult-of-3, non-mult-of-3 snap, OOB, negative, NaN/Inf)
    assert(cl_decomp::vita_sanitize_bone_vec4_index(0.0f) == 0);
    assert(cl_decomp::vita_sanitize_bone_vec4_index(3.0f) == 3);
    assert(cl_decomp::vita_sanitize_bone_vec4_index(69.0f) == 69);
    assert(cl_decomp::vita_sanitize_bone_vec4_index(68.9f) == 69);
    assert(cl_decomp::vita_sanitize_bone_vec4_index(5.0f) == 3);   // non-multiple-of-3 snapped down to valid matrix row 0
    assert(cl_decomp::vita_sanitize_bone_vec4_index(70.0f) == -1); // would read u_bones[72] OOB!
    assert(cl_decomp::vita_sanitize_bone_vec4_index(72.0f) == -1);
    assert(cl_decomp::vita_sanitize_bone_vec4_index(765.0f) == -1);
    assert(cl_decomp::vita_sanitize_bone_vec4_index(-3.0f) == -1);
    assert(cl_decomp::vita_sanitize_bone_vec4_index(NAN) == -1);
    assert(cl_decomp::vita_sanitize_bone_vec4_index(INFINITY) == -1);

    // 5. End-to-end convert_dip_skinned_to_gpu parity & edge cases
    struct RawSkinVert64 {
      float x, y, z;
      float w[4];
      float bi[4];
      float nx, ny, nz;
      float u, v;
    };
    static_assert(sizeof(RawSkinVert64) == 64U, "RawSkinVert64 matches CL 0x111e stride");

    RawSkinVert64 src_verts[5]{};
    // v0: sparse non-zero weights (slots 1 & 3 active, bones 4 (12) and 15 (45)) -> compacted to front
    src_verts[0] = { 1.0f, 2.0f, 3.0f, { 0.0f, 0.25f, 0.0f, 0.75f }, { 765.0f, 12.0f, 765.0f, 45.0f }, 0.0f, 1.0f, 0.0f, 0.5f, 0.25f };
    // v1: one valid bone (w=0.4, bone 6 -> 18) + one OOB bone (w=0.6, idx=72) -> OOB dropped, valid renormalized to 1.0
    src_verts[1] = { -4.0f, 5.0f, 6.0f, { 0.4f, 0.6f, 0.0f, 0.0f }, { 18.0f, 72.0f, 0.0f, 0.0f }, 1.0f, 0.0f, 0.0f, 0.1f, 0.9f };
    // v2: all invalid (negative, NaN, OOB) -> safe fallback to w=(1,0,0,0), bi=(0,0,0,0)
    src_verts[2] = { 7.0f, 8.0f, 9.0f, { -0.5f, NAN, 0.5f, 0.0f }, { 3.0f, 6.0f, 70.0f, 0.0f }, 0.0f, 0.0f, 1.0f, 0.2f, 0.8f };
    // v3: max valid bone 23 (idx=69) + non-multiple-of-3 (idx=7 -> snapped to 6) -> max_bone_vec4 must become 72
    src_verts[3] = { 10.0f, 11.0f, 12.0f, { 0.5f, 0.5f, 0.0f, 0.0f }, { 69.0f, 7.0f, 0.0f, 0.0f }, 0.0f, -1.0f, 0.0f, 0.3f, 0.7f };
    // v4: 4-bone blend summing to 1.0
    src_verts[4] = { 13.0f, 14.0f, 15.0f, { 0.1f, 0.2f, 0.3f, 0.4f }, { 0.0f, 3.0f, 6.0f, 9.0f }, 0.0f, 1.0f, 0.0f, 0.4f, 0.6f };

    cl_vita::CLSkinnedVertex gpu_verts[5]{};
    const uint32_t max_b = cl_decomp::convert_dip_skinned_to_gpu(
        gpu_verts, reinterpret_cast<const uint8_t*>(src_verts), 5U, sizeof(RawSkinVert64),
        &info4, true, info4.norm_off, false, 0U, true, info4.uv_off);
    assert(max_b == 72U);

    // Check v0 compaction & exact float indices
    assert(fabsf(gpu_verts[0].w0 - 0.25f) < 1e-6f && fabsf(gpu_verts[0].w1 - 0.75f) < 1e-6f);
    assert(gpu_verts[0].w2 == 0.0f && gpu_verts[0].w3 == 0.0f);
    assert(gpu_verts[0].bi0 == 12.0f && gpu_verts[0].bi1 == 45.0f && gpu_verts[0].bi2 == 0.0f && gpu_verts[0].bi3 == 0.0f);
    assert(gpu_verts[0].diffuse_abgr == 0xffffffffU);

    // Check v1 renormalization when OOB bone dropped
    assert(fabsf(gpu_verts[1].w0 - 1.0f) < 1e-5f && gpu_verts[1].w1 == 0.0f);
    assert(gpu_verts[1].bi0 == 18.0f && gpu_verts[1].bi1 == 0.0f);

    // Check v2 NaN/negative/OOB safe fallback
    assert(gpu_verts[2].w0 == 1.0f && gpu_verts[2].w1 == 0.0f && gpu_verts[2].w2 == 0.0f && gpu_verts[2].w3 == 0.0f);
    assert(gpu_verts[2].bi0 == 0.0f && gpu_verts[2].bi1 == 0.0f && gpu_verts[2].bi2 == 0.0f && gpu_verts[2].bi3 == 0.0f);

    // Check v3 max bone 69 + non-mult3 snap 7 -> 6
    assert(gpu_verts[3].bi0 == 69.0f && gpu_verts[3].bi1 == 6.0f);
    assert(fabsf(gpu_verts[3].w0 - 0.5f) < 1e-6f && fabsf(gpu_verts[3].w1 - 0.5f) < 1e-6f);

    // Check v4 4-bone blend + exact GPU-shader linear blend parity against bone matrices
    assert(gpu_verts[4].bi0 == 0.0f && gpu_verts[4].bi1 == 3.0f && gpu_verts[4].bi2 == 6.0f && gpu_verts[4].bi3 == 9.0f);
    float test_bones[72][4]{};
    for (int b = 0; b < 24; ++b) {
      test_bones[b * 3 + 0][0] = 1.0f; test_bones[b * 3 + 0][3] = static_cast<float>(b * 10);
      test_bones[b * 3 + 1][1] = 1.0f; test_bones[b * 3 + 1][3] = static_cast<float>(-b * 2);
      test_bones[b * 3 + 2][2] = 1.0f; test_bones[b * 3 + 2][3] = static_cast<float>(b * 5);
    }
    // Verify blended-row matrix dot equals weighted sum of per-bone transforms
    const cl_vita::CLSkinnedVertex& gv = gpu_verts[4];
    float b0[4]{}, b1[4]{}, b2[4]{};
    const float gw[4] = { gv.w0, gv.w1, gv.w2, gv.w3 };
    const float gi[4] = { gv.bi0, gv.bi1, gv.bi2, gv.bi3 };
    float ref_pos[3]{};
    for (int k = 0; k < 4; ++k) {
      const int idx = static_cast<int>(floorf(gi[k] + 0.5f));
      for (int c = 0; c < 4; ++c) {
        b0[c] += test_bones[idx + 0][c] * gw[k];
        b1[c] += test_bones[idx + 1][c] * gw[k];
        b2[c] += test_bones[idx + 2][c] * gw[k];
      }
      ref_pos[0] += gw[k] * (gv.x * test_bones[idx + 0][0] + gv.y * test_bones[idx + 0][1] + gv.z * test_bones[idx + 0][2] + test_bones[idx + 0][3]);
      ref_pos[1] += gw[k] * (gv.x * test_bones[idx + 1][0] + gv.y * test_bones[idx + 1][1] + gv.z * test_bones[idx + 1][2] + test_bones[idx + 1][3]);
      ref_pos[2] += gw[k] * (gv.x * test_bones[idx + 2][0] + gv.y * test_bones[idx + 2][1] + gv.z * test_bones[idx + 2][2] + test_bones[idx + 2][3]);
    }
    const float gpu_pos[3] = {
      gv.x * b0[0] + gv.y * b0[1] + gv.z * b0[2] + b0[3],
      gv.x * b1[0] + gv.y * b1[1] + gv.z * b1[2] + b1[3],
      gv.x * b2[0] + gv.y * b2[1] + gv.z * b2[2] + b2[3],
    };
    assert(fabsf(gpu_pos[0] - ref_pos[0]) < 1e-4f);
    assert(fabsf(gpu_pos[1] - ref_pos[1]) < 1e-4f);
    assert(fabsf(gpu_pos[2] - ref_pos[2]) < 1e-4f);

    // Check max_bone_vec4 tracking for low-bone mesh (only bone 2 -> idx 6 -> end 9)
    const uint32_t max_b_low = cl_decomp::convert_dip_skinned_to_gpu(
        gpu_verts, reinterpret_cast<const uint8_t*>(&src_verts[4]), 1U, sizeof(RawSkinVert64),
        &info4, true, info4.norm_off, false, 0U, true, info4.uv_off);
    assert(max_b_low == 12U); // max idx=9 (bone 3) -> end = 12

    printf("[test] Real-Vita GPU skinning regression (CLSkinnedVertex 68B F32, Cg invariants, bone clamping/max_bone_vec4, weight handling) OK!\n");
    fflush(stdout);
  }

  // Pause Menu / Stage Map / Yes-No input routing regression (Bug #100: g_Unk006717f8 -> g_MsgWinWork[4])
  {
    using namespace cl_decomp;
    const uintptr_t saved_dev_pm = cl_globals::g_D3DDeviceGlobal;
    const uintptr_t saved_btex_pm = cl_globals::g_D3DBoundTexHandle;
    cl_globals::g_D3DDeviceGlobal = reinterpret_cast<uintptr_t>(&g_mock_dev);
    cl_globals::g_D3DBoundTexHandle = 0U;
    CL_VfsSlot_ResetAll();
    memset(cl_globals::g_PermTexHandles, 0, sizeof(cl_globals::g_PermTexHandles));
    cl_globals::g_InterConfirmTex0_0067322c = 0U;
    cl_globals::g_InterConfirmTex1_00673230 = 0U;
    cl_globals::g_Unk00673234 = 0U;
    memset(cl_globals::g_MsgSlotTex, 0, sizeof(cl_globals::g_MsgSlotTex));
    memset(cl_globals::g_MsgSlotLru, 0, sizeof(cl_globals::g_MsgSlotLru));
    for (int i = 0; i < 8; ++i) cl_globals::g_MsgSlotIds[i] = -1;

    uint8_t* mw = reinterpret_cast<uint8_t*>(cl_globals::g_MsgWinWork);
    memset(mw, 0, sizeof(cl_globals::g_MsgWinWork));
    memset(cl_globals::g_PadBtnRepeatArr, 0, sizeof(cl_globals::g_PadBtnRepeatArr));
    memset(cl_globals::g_PadBtnTrigArr, 0, sizeof(cl_globals::g_PadBtnTrigArr));
    memset(cl_globals::g_PadBtnCur, 0, sizeof(cl_globals::g_PadBtnCur));
    cl_globals::g_Unk006726a8 = 0;

    // Enter Pause Menu (mode=2: PLAYER, LEGION, ITEM, MAP, OPTIONS, INTERMISSION, TITLE, EXIT)
    mw[0] = 2U;
    mw[1] = 0U;
    CL_Inter_TickInit004260d0(mw);
    assert(mw[0x18] == 1U);
    assert(mw[0x4c] == 7U); // starts on bottom entry ("EXIT")
    uint8_t* s1c = cl_ptr32_decode<uint8_t>(*reinterpret_cast<const uint32_t*>(mw + 0x1c));
    assert(s1c != nullptr);
    s1c[3] = 2U; // slot open finished
    CL_Inter_TickMainMenu00426240(mw);
    assert(mw[0x19] == 1U); // active main menu input loop

    // D-Pad UP: moves cursor 7 -> 6 ("TITLE") -> 5 ("INTERMISSION")
    cl_globals::g_PadBtnRepeatArr[0] = 0x1000U;
    cl_globals::g_PadBtnTrigArr[0] = 0x1000U;
    CL_Unk004081c0(mw);
    assert(cl_globals::g_MsgWinWork[4] == 0x1000U);
    CL_Inter_TickMainMenu00426240(mw);
    assert(mw[0x4c] == 6U);

    CL_Unk004081c0(mw);
    CL_Inter_TickMainMenu00426240(mw);
    assert(mw[0x4c] == 5U);

    // D-Pad DOWN: moves cursor 5 -> 6 ("TITLE")
    cl_globals::g_PadBtnRepeatArr[0] = 0x4000U;
    cl_globals::g_PadBtnTrigArr[0] = 0x4000U;
    CL_Unk004081c0(mw);
    assert(cl_globals::g_MsgWinWork[4] == 0x4000U);
    CL_Inter_TickMainMenu00426240(mw);
    assert(mw[0x4c] == 6U);

    // Confirm ("TITLE") -> transitions to Yes/No dialog (state 0x10 -> 0x11)
    cl_globals::g_PadBtnRepeatArr[0] = 0U;
    cl_globals::g_PadBtnTrigArr[0] = 0x0080U;
    CL_Unk004081c0(mw);
    assert(cl_globals::g_MsgWinWork[4] == 0x0080U);
    CL_Inter_TickMainMenu00426240(mw);
    assert(mw[0x19] == 0x10U);
    assert(mw[0x1a] == 0U);

    // Advance into state 0x11 (Yes/No poll), then navigate Left/Right and Cancel back to main menu
    cl_globals::g_PadBtnTrigArr[0] = 0U;
    CL_Unk004081c0(mw);
    mw[0x55] = 1U;
    CL_Inter_TickMainMenu00426240(mw);
    assert(mw[0x19] == 0x11U);

    // Left (0x8000): NO (1) -> YES (0); Right (0x2000): YES (0) -> NO (1)
    cl_globals::g_PadBtnRepeatArr[0] = 0x8000U;
    CL_Unk004081c0(mw);
    assert(CL_Inter_UpdateConfirmYesNo004278e0(mw) == 0xfeU);
    assert(mw[0x55] == 0U);
    cl_globals::g_PadBtnRepeatArr[0] = 0x2000U;
    CL_Unk004081c0(mw);
    assert(CL_Inter_UpdateConfirmYesNo004278e0(mw) == 0xfeU);
    assert(mw[0x55] == 1U);

    // Cancel (0x0020): returns from Yes/No dialog back to Pause main menu (state 1)
    cl_globals::g_PadBtnRepeatArr[0] = 0U;
    cl_globals::g_PadBtnTrigArr[0] = 0x0020U;
    CL_Unk004081c0(mw);
    CL_Inter_TickMainMenu00426240(mw);
    assert(mw[0x19] == 1U);

    // SELECT / Circle on Stage Map banner (CL_Ui_TickBannerInput0040d910)
    uint8_t banner_ui[0x40]{};
    banner_ui[5] = 1U;
    banner_ui[3] = 2U;
    banner_ui[2] = 1U;
    mw[1] = 1U; // Stage Map mode (accepts SELECT 0x100 or Circle 0x020 to close)
    cl_globals::g_PadBtnTrigArr[0] = 0x0100U;
    CL_Unk004081c0(mw);
    assert(cl_globals::g_MsgWinWork[4] == 0x0100U);
    CL_Ui_TickBannerInput0040d910(mw, banner_ui);
    assert(banner_ui[3] == 1U && banner_ui[2] == 0U);

    memset(cl_globals::g_PadBtnRepeatArr, 0, sizeof(cl_globals::g_PadBtnRepeatArr));
    memset(cl_globals::g_PadBtnTrigArr, 0, sizeof(cl_globals::g_PadBtnTrigArr));
    memset(mw, 0, sizeof(cl_globals::g_MsgWinWork));
    memset(cl_globals::g_MsgSlotTex, 0, sizeof(cl_globals::g_MsgSlotTex));
    memset(cl_globals::g_MsgSlotLru, 0, sizeof(cl_globals::g_MsgSlotLru));
    for (int i = 0; i < 8; ++i) cl_globals::g_MsgSlotIds[i] = -1;
    CL_VfsSlot_ResetAll();
    cl_globals::g_D3DBoundTexHandle = saved_btex_pm;
    cl_globals::g_D3DDeviceGlobal = saved_dev_pm;
    printf("[test] Pause Menu / Stage Map / Yes-No input routing regression OK!\n");
    fflush(stdout);
  }

  // Thanatos 0x29 descriptor, damage SP-drain handler, and State 17 hit recovery regression
  {
    struct DescView {
      uint32_t words[44];
      uint32_t init_ptrs[18];
      uint32_t tick_ptrs[18];
      uint32_t hit1_ptrs[10];
      uint32_t hit2_ptrs[10];
      uint32_t sp_ptrs[16];
    };
    const DescView* desc = static_cast<const DescView*>(CL_Legion_GetActorDesc(0x29U));
    assert(desc != nullptr);
    assert(desc->words[21] != 0U);
    assert(desc->words[26] != 0U);
    assert(desc->words[40] == 2U);
    float hs[4]{};
    memcpy(hs, &desc->words[28], sizeof(hs));
    assert(fabsf(hs[0] - 9.5f) < 1e-5f);
    assert(fabsf(hs[1] + 35.0f) < 1e-5f);
    assert(fabsf(hs[2] + 5.0f) < 1e-5f);
    assert(fabsf(hs[3] - 10.0f) < 1e-5f);
    for (int st : {0, 1, 2, 3, 10, 16, 17}) {
      assert(desc->init_ptrs[st] != 0U);
      assert(desc->tick_ptrs[st] != 0U);
    }
    for (int hi = 0; hi < 10; ++hi) {
      assert(desc->hit1_ptrs[hi] != 0U);
      assert(desc->hit2_ptrs[hi] != 0U);
    }

    // Verify CL_Legion_OnDamageDrainSp00478ca0 keeps hp = 1, drains SP, and boosts Force gauge
    std::vector<uint8_t> saved_mc(sizeof(cl_globals::g_MissionConfigWork));
    memcpy(saved_mc.data(), cl_globals::g_MissionConfigWork, saved_mc.size());
    std::vector<uint8_t> saved_menu(sizeof(cl_globals::g_MenuSlotData));
    memcpy(saved_menu.data(), cl_globals::g_MenuSlotData, saved_menu.size());

    std::vector<uint8_t> fake_p00(0x5000U, 0U);
    for (size_t off = 0x2AB0U; off < fake_p00.size(); off += 2U) {
      const int16_t v = static_cast<int16_t>(((off / 2U) * 137U + 512U) & 0x1FFFU);
      memcpy(fake_p00.data() + off, &v, 2U);
    }
    uint8_t* menu_u8 = reinterpret_cast<uint8_t*>(cl_globals::g_MenuSlotData);
    uint8_t* mc_u8 = reinterpret_cast<uint8_t*>(cl_globals::g_MissionConfigWork);
    const uint32_t p00_h = cl_decomp::cl_ptr32_encode(fake_p00.data());
    memcpy(menu_u8 + (0x00ad62b8U - 0x00ad2a38U), &p00_h, 4U);
    menu_u8[0x00ad2e9bU - 0x00ad2a38U] = 0U;
    int16_t force_val = 500;
    memcpy(menu_u8 + (0x00ad2ea4U - 0x00ad2a38U), &force_val, 2U);
    mc_u8[0x00ad9b39U - 0x00ad9b30U] = 1U;
    int16_t sp_val = 1200;
    memcpy(mc_u8 + 0x14U, &sp_val, 2U);
    const uint32_t mc24 = 0x20000000U;
    memcpy(mc_u8 + 0x24U, &mc24, 4U);

    std::vector<uint8_t> act(0x2200U, 0U);
    const uint16_t slot = 0x29U;
    const int32_t dmg = 50;
    int16_t hp = static_cast<int16_t>(1 - dmg); // ApplyHitAndReact subtracted dmg before words[21] callback
    memcpy(act.data() + 0x1ceU, &slot, 2U);
    memcpy(act.data() + 0x1e0cU, &hp, 2U);
    memcpy(act.data() + 0x1e18U, &dmg, 4U);
    CL_Legion_OnDamageDrainSp00478ca0(act.data());

    int16_t hp_after = 0, sp_after = 0, force_after = 0;
    memcpy(&hp_after, act.data() + 0x1e0cU, 2U);
    memcpy(&sp_after, mc_u8 + 0x14U, 2U);
    memcpy(&force_after, menu_u8 + (0x00ad2ea4U - 0x00ad2a38U), 2U);
    assert(hp_after == 1);
    assert(sp_after < 1200);
    assert(force_after > 500);

    // Forced State 17 (0x11) entry and recovery back to State 0
    const uint32_t desc_h = cl_decomp::cl_ptr32_encode(desc);
    memcpy(act.data() + 0x1dc8U, &desc_h, 4U);
    const float floor_v[4] = {0.0f, -1.0f, 0.0f, -144.0f};
    const float pos_v[4] = {0.0f, -144.0f, 0.0f, 1.0f};
    const float scale1 = 1.0f;
    memcpy(act.data() + 0x234U, floor_v, sizeof(floor_v));
    memcpy(act.data() + 0x750U, pos_v, sizeof(pos_v));
    memcpy(act.data() + 0x1dccU, &scale1, sizeof(scale1));
    act[0x1dfbU] = 1U; // Hit1 substate
    CL_Actor_SetState(act.data(), 0x11U);
    assert(act[0x1df7U] == 0x11U);
    act[0x716U] = 1U;  // anim end flag
    for (int t = 0; t < 4 && act[0x1df7U] == 0x11U; ++t) {
      CL_Enemy_State17_HitTick(act.data());
    }
    assert(act[0x1df7U] == 0U);

    memcpy(cl_globals::g_MissionConfigWork, saved_mc.data(), saved_mc.size());
    memcpy(cl_globals::g_MenuSlotData, saved_menu.data(), saved_menu.size());
    printf("[test] Thanatos 0x29 desc, SP drain & State 17 recovery regression OK!\n");
    fflush(stdout);
  }

  // Audio ROM SE cue tables & BGM master volume 0x100 regression
  {
    assert(CL_Sound_GetAnimSeTable(0U) != nullptr);
    assert(CL_Sound_GetAnimSeTable(0x29U) != nullptr);
    assert(CL_Sound_FindAnimCueTable(0x29U, 0x212U) != nullptr);
    assert(CL_Sound_FindAnimCueTable(0x2aU, 0x200U) != nullptr);
    assert(CL_Sound_FindAnimCueTable(0x101U, 2U) != nullptr);
    assert(CL_Sound_FindAnimCueTable(9999U, 0U) == nullptr);

    const uint32_t saved_master = cl_globals::g_BgmMasterVol;
    cl_globals::g_BgmMasterVol = 0x100U;
    assert(CL_Bgm_PlayTrack(0x27) == 0);
    assert(CL_Bgm_SetStreamVol(0, 0x7f) == 0);
    assert(CL_Bgm_TestGetGain(0) > 0.4f);
    int32_t s_vol[2]{};
    memcpy(s_vol, reinterpret_cast<const void*>(cl_globals::g_BgmStreamVol), sizeof(s_vol));
    assert(s_vol[0] > 0);
    int32_t a0 = 0, a1 = 0, sr = 0;
    uint32_t ls = 0U, le = 0U, spos = 0U;
    CL_Bgm_TestMixSamples(&a0, &a1, &sr, &ls, &le, &spos);
    assert(a0 == 1 && sr == 48000 && spos > 0U);
    CL_Bgm_Stop();
    cl_globals::g_BgmMasterVol = saved_master;
    printf("[test] Anim SE ROM cue tables & BGM 0x100 master vol regression OK!\n");
    fflush(stdout);
  }

  // ChaosLegion Trainer (Dark_XIII) integration & strict default-OFF regression
  {
    std::vector<uint8_t> saved_mc(sizeof(cl_globals::g_MissionConfigWork));
    std::vector<uint8_t> saved_p0(sizeof(cl_globals::g_Player0Buf));
    memcpy(saved_mc.data(), cl_globals::g_MissionConfigWork, saved_mc.size());
    memcpy(saved_p0.data(), cl_globals::g_Player0Buf, saved_p0.size());
    memset(cl_globals::g_MissionConfigWork, 0, sizeof(cl_globals::g_MissionConfigWork));
    memset(cl_globals::g_Player0Buf, 0, sizeof(cl_globals::g_Player0Buf));

    uint8_t* mc = reinterpret_cast<uint8_t*>(cl_globals::g_MissionConfigWork);
    uint8_t* p0 = reinterpret_cast<uint8_t*>(cl_globals::g_Player0Buf);

    // 1. Default-OFF invariant
    cl_trainer_reset_default();
    assert(!cl_trainer_state().enabled);
    assert(!cl_trainer_state().menu_open);
    assert(!cl_trainer_state().freeze_health);
    assert(!cl_trainer_state().freeze_soul);

    mc[0x00ad9b3eU - 0x00ad9b30U] = 0U; // Sieg
    mc[0x04U] = 1U;
    int16_t max_hp_sieg = 200, max_hp_arcia = 150, cur_hp = 50, sp_cur = 100, sp_max = 500;
    memcpy(mc + (0x00ad9b8aU - 0x00ad9b30U), &max_hp_sieg, 2U);
    memcpy(mc + (0x00ad9b8aU - 0x00ad9b30U) + 0x18U, &max_hp_arcia, 2U);
    memcpy(p0 + (0x00adbd34U - 0x00ad9f28U), &cur_hp, 2U);
    memcpy(mc + (0x00ad9b44U - 0x00ad9b30U), &sp_cur, 2U);
    memcpy(mc + (0x00ad9b46U - 0x00ad9b30U), &sp_max, 2U);
    cl_trainer_apply_frame();
    int16_t check_hp = 0, check_sp = 0;
    memcpy(&check_hp, p0 + (0x00adbd34U - 0x00ad9f28U), 2U);
    memcpy(&check_sp, mc + (0x00ad9b44U - 0x00ad9b30U), 2U);
    assert(check_hp == 50 && check_sp == 100);

    // 2. Open combo L+R+SELECT works for both Ext2 and standard Peek (L+R+START must NOT open),
    //    Circle closes cleanly, and cl_trainer_open_from_menu() opens without Cross leak
    uint32_t fid = 0U;
    const uint32_t kStartComboStd  = kVitaBtnLTrigger | kVitaBtnRTrigger | kVitaBtnStart;
    const uint32_t kStartComboExt2 = kVitaBtnL1 | kVitaBtnR1 | kVitaBtnStart;
    const uint32_t kOpenStd  = kVitaBtnLTrigger | kVitaBtnRTrigger | kVitaBtnSelect;
    const uint32_t kOpenExt2 = kVitaBtnL1 | kVitaBtnR1 | kVitaBtnSelect;

    assert(!cl_trainer_step_input(0U, false, ++fid));
    assert(!cl_trainer_step_input(kStartComboStd, false, ++fid));
    assert(!cl_trainer_state().menu_open);
    assert(!cl_trainer_step_input(0U, false, ++fid));
    assert(!cl_trainer_step_input(kStartComboExt2, true, ++fid));
    assert(!cl_trainer_state().menu_open);
    assert(!cl_trainer_step_input(0U, true, ++fid));

    assert(cl_trainer_step_input(kOpenStd, false, ++fid));
    assert(cl_trainer_state().menu_open);
    assert(cl_trainer_step_input(0U, false, ++fid));
    assert(cl_trainer_step_input(kVitaBtnCircle, false, ++fid));
    assert(!cl_trainer_state().menu_open);
    // Suppressed while Circle stays held, then released cleanly
    assert(cl_trainer_step_input(kVitaBtnCircle, false, ++fid));
    assert(!cl_trainer_step_input(0U, false, ++fid));

    cl_trainer_open_from_menu();
    assert(cl_trainer_state().menu_open);
    assert(cl_trainer_state().suppress_game_pad);
    assert(!cl_trainer_state().enabled);
    assert(cl_trainer_step_input(kVitaBtnCross, true, ++fid));
    assert(cl_trainer_state().menu_open);
    assert(!cl_trainer_state().enabled);
    assert(cl_trainer_step_input(0U, true, ++fid));
    assert(cl_trainer_step_input(kVitaBtnCircle, true, ++fid));
    assert(!cl_trainer_state().menu_open);
    assert(cl_trainer_step_input(kVitaBtnCircle, true, ++fid));
    assert(!cl_trainer_step_input(0U, true, ++fid));

    assert(cl_trainer_step_input(kOpenExt2, true, ++fid));
    assert(cl_trainer_state().menu_open);
    assert(cl_trainer_step_input(0U, true, ++fid)); // menu stays open and captures pad

    // 3. Attempting actions while TRAINER MODE == OFF must NOT mutate memory
    assert(cl_trainer_step_input(kVitaBtnDown, true, ++fid));
    assert(cl_trainer_state().cursor == 1);
    assert(cl_trainer_step_input(kVitaBtnCross, true, ++fid));
    assert(!cl_trainer_state().freeze_health);
    assert(strcmp(cl_trainer_state().toast_msg, "ENABLE TRAINER MODE FIRST") == 0);
    assert(cl_trainer_step_input(kVitaBtnUp, true, ++fid));
    assert(cl_trainer_state().cursor == 0);

    // 4. Enable TRAINER MODE -> Freeze Health & Freeze Soul (Sieg & Arcia)
    assert(cl_trainer_step_input(kVitaBtnCross, true, ++fid));
    assert(cl_trainer_state().enabled);
    assert(cl_trainer_step_input(kVitaBtnDown, true, ++fid)); // row 1: Freeze Health
    assert(cl_trainer_step_input(kVitaBtnCross, true, ++fid));
    assert(cl_trainer_state().freeze_health);
    assert(cl_trainer_step_input(kVitaBtnDown, true, ++fid)); // row 2: Freeze Soul
    assert(cl_trainer_step_input(kVitaBtnCross, true, ++fid));
    assert(cl_trainer_state().freeze_soul);
    memcpy(&check_hp, p0 + (0x00adbd34U - 0x00ad9f28U), 2U);
    memcpy(&check_sp, mc + (0x00ad9b44U - 0x00ad9b30U), 2U);
    assert(check_hp == 200 && check_sp == 500);

    // Arcia HP test (char_idx = 1)
    mc[0x00ad9b3eU - 0x00ad9b30U] = 1U;
    cur_hp = 20;
    sp_cur = 10;
    memcpy(p0 + (0x00adbd34U - 0x00ad9f28U), &cur_hp, 2U);
    memcpy(mc + (0x00ad9b44U - 0x00ad9b30U), &sp_cur, 2U);
    cl_trainer_apply_frame();
    memcpy(&check_hp, p0 + (0x00adbd34U - 0x00ad9f28U), 2U);
    memcpy(&check_sp, mc + (0x00ad9b44U - 0x00ad9b30U), 2U);
    assert(check_hp == 150 && check_sp == 500);
    mc[0x00ad9b3eU - 0x00ad9b30U] = 0U;

    // 5. All Legion, All Sieg Items, Crest 1 / Crest 2
    assert(cl_trainer_step_input(kVitaBtnDown, true, ++fid)); // row 3: All Legion
    assert(cl_trainer_step_input(kVitaBtnCross, true, ++fid));
    assert(mc[0x00ad9b35U - 0x00ad9b30U] == 0xf7U);

    // Sentinel non-item bytes (Crest pickup counters 0x00ad9c1c..0x00ad9c22,
    // Extra stage flag 0x00ad9c24, gap byte 0x00ad9c2a) must NOT be touched.
    for (uint32_t va = 0x00ad9c1cU; va <= 0x00ad9c22U; ++va) {
      mc[va - 0x00ad9b30U] = 0x33U;
    }
    mc[0x00ad9c24U - 0x00ad9b30U] = 0x77U;
    mc[0x00ad9c2aU - 0x00ad9b30U] = 0x5aU;
    assert(cl_trainer_step_input(kVitaBtnDown, true, ++fid)); // row 4: All Sieg Items
    assert(cl_trainer_step_input(kVitaBtnCross, true, ++fid));
    for (size_t i = 0; i < sizeof(kTrainerSieg1Items) / sizeof(kTrainerSieg1Items[0]); ++i) {
      assert(mc[kTrainerSieg1Items[i].va - 0x00ad9b30U] == 1U);
    }
    for (size_t i = 0; i < sizeof(kTrainerSieg2Items) / sizeof(kTrainerSieg2Items[0]); ++i) {
      assert(mc[kTrainerSieg2Items[i].va - 0x00ad9b30U] == 1U);
    }
    for (uint32_t va = 0x00ad9c1cU; va <= 0x00ad9c22U; ++va) {
      assert(mc[va - 0x00ad9b30U] == 0x33U);
    }
    assert(mc[0x00ad9c24U - 0x00ad9b30U] == 0x77U);
    assert(mc[0x00ad9c2aU - 0x00ad9b30U] == 0x5aU);

    auto tap = [&](uint32_t btn) {
      assert(cl_trainer_step_input(btn, true, ++fid));
      assert(cl_trainer_step_input(0U, true, ++fid));
    };

    mc[0x04U] = 0U;
    tap(kVitaBtnDown); // row 5: Crest 1 (0 -> HATRED=1 -> MALICE=2, bumps mc[0x04] to >= 1)
    tap(kVitaBtnRight);
    assert(mc[0x00ad9b36U - 0x00ad9b30U] == 1U);
    assert(mc[0x04U] >= 1U);
    tap(kVitaBtnRight);
    assert(mc[0x00ad9b36U - 0x00ad9b30U] == 2U);
    tap(kVitaBtnDown); // row 6: Crest 2 -> THANATOS (prev index 0 wrap -1 -> 7)
    tap(kVitaBtnLeft);
    assert(mc[0x00ad9b37U - 0x00ad9b30U] == 7U);
    assert(mc[0x04U] >= 2U);

    // Duplicate prevention: Crest 2 is THANATOS (7), Crest 1 is MALICE (2);
    // stepping Crest 1 backward (2 -> 1 -> 0 -> skip 7 -> 6) must not collide.
    mc[0x00ad9b36U - 0x00ad9b30U] = 0U;
    cl_trainer_cycle_crest(0, -1);
    assert(mc[0x00ad9b36U - 0x00ad9b30U] == 6U);
    mc[0x00ad9b36U - 0x00ad9b30U] = 2U;

    // Active-summon guard: cannot replace Crest 1 while slot 0 is summoned, Crest 2 still allowed
    uint8_t* menu_u8 = reinterpret_cast<uint8_t*>(cl_globals::g_MenuSlotData);
    const uint8_t prev_sum = menu_u8[0x00ad2e91U - 0x00ad2a38U];
    const uint8_t prev_act = menu_u8[0x00ad2e92U - 0x00ad2a38U];
    menu_u8[0x00ad2e91U - 0x00ad2a38U] = 1U;
    menu_u8[0x00ad2e92U - 0x00ad2a38U] = 0U;
    cl_trainer_cycle_crest(0, 1);
    assert(mc[0x00ad9b36U - 0x00ad9b30U] == 2U);
    assert(strcmp(cl_trainer_state().toast_msg, "RECALL LEGION FIRST") == 0);
    cl_trainer_cycle_crest(1, -1);
    assert(mc[0x00ad9b37U - 0x00ad9b30U] == 6U);
    menu_u8[0x00ad2e91U - 0x00ad2a38U] = prev_sum;
    menu_u8[0x00ad2e92U - 0x00ad2a38U] = prev_act;

    // 6. EXP tab (all 7 Legions + clamp 0..9,999,999)
    tap(kVitaBtnR1);
    assert(cl_trainer_state().tab == kTrainerTabExp);
    for (int li = 0; li < 7; ++li) {
      tap(kVitaBtnDown);
      tap(kVitaBtnCross);
      assert(cl_trainer_read_mc_u32(kTrainerExpItems[li].va) == 100000U);
      tap(kVitaBtnLeft);
      assert(cl_trainer_read_mc_u32(kTrainerExpItems[li].va) == 90000U);
      tap(kVitaBtnTriangle);
      assert(cl_trainer_read_mc_u32(kTrainerExpItems[li].va) == 9999999U);
      tap(kVitaBtnRight);
      assert(cl_trainer_read_mc_u32(kTrainerExpItems[li].va) == 9999999U);
    }

    // 7. SIEG 1 (9 items), SIEG 2 (9 items), ARCIA (2 items)
    tap(kVitaBtnR1);
    assert(cl_trainer_state().tab == kTrainerTabSieg1);
    for (int i = 0; i < 9; ++i) {
      tap(kVitaBtnDown);
      tap(kVitaBtnRight);
      assert(mc[kTrainerSieg1Items[i].va - 0x00ad9b30U] == 2U);
      tap(kVitaBtnTriangle);
      assert(mc[kTrainerSieg1Items[i].va - 0x00ad9b30U] == 99U);
    }
    tap(kVitaBtnR1);
    assert(cl_trainer_state().tab == kTrainerTabSieg2);
    for (int i = 0; i < 9; ++i) {
      tap(kVitaBtnDown);
      tap(kVitaBtnCross);
      if (kTrainerSieg2Items[i].va == kTrainerThanatosChipVa) {
        assert(mc[kTrainerSieg2Items[i].va - 0x00ad9b30U] == kTrainerMaxThanatosChip);
        tap(kVitaBtnTriangle);
        assert(mc[kTrainerSieg2Items[i].va - 0x00ad9b30U] == kTrainerMaxThanatosChip);
      } else {
        assert(mc[kTrainerSieg2Items[i].va - 0x00ad9b30U] == 11U);
      }
    }
    // used_tbl floor test (item 0x00ad9c11 -> used at 0x00ad9c51)
    mc[0x00ad9c51U - 0x00ad9b30U] = 5U;
    cl_trainer_adjust_byte_item(0x00ad9c11U, -99, false);
    assert(mc[0x00ad9c11U - 0x00ad9b30U] == 5U);
    mc[0x00ad9c51U - 0x00ad9b30U] = 0U;
    tap(kVitaBtnR1);
    assert(cl_trainer_state().tab == kTrainerTabArcia);
    for (int i = 0; i < 2; ++i) {
      tap(kVitaBtnDown);
      tap(kVitaBtnRight | kVitaBtnSquare);
      assert(mc[kTrainerArciaItems[i].va - 0x00ad9b30U] == 10U);
      tap(kVitaBtnTriangle);
      assert(mc[kTrainerArciaItems[i].va - 0x00ad9b30U] == 99U);
    }

    // 8. Turning TRAINER MODE back OFF disables freeze immediately, and Circle closes cleanly
    tap(kVitaBtnDown); // wraps to row 0
    assert(cl_trainer_state().cursor == 0);
    tap(kVitaBtnCross);
    assert(!cl_trainer_state().enabled);
    cur_hp = 77;
    sp_cur = 88;
    memcpy(p0 + (0x00adbd34U - 0x00ad9f28U), &cur_hp, 2U);
    memcpy(mc + (0x00ad9b44U - 0x00ad9b30U), &sp_cur, 2U);
    cl_trainer_apply_frame();
    memcpy(&check_hp, p0 + (0x00adbd34U - 0x00ad9f28U), 2U);
    memcpy(&check_sp, mc + (0x00ad9b44U - 0x00ad9b30U), 2U);
    assert(check_hp == 77 && check_sp == 88);

    assert(cl_trainer_step_input(kVitaBtnCircle, true, ++fid));
    assert(!cl_trainer_state().menu_open);
    assert(cl_trainer_step_input(kVitaBtnCircle, true, ++fid));
    assert(!cl_trainer_step_input(0U, true, ++fid));

    cl_trainer_reset_default();
    memcpy(cl_globals::g_MissionConfigWork, saved_mc.data(), saved_mc.size());
    memcpy(cl_globals::g_Player0Buf, saved_p0.data(), saved_p0.size());
    printf("[test] ChaosLegion Trainer (Dark_XIII) integration & default-OFF regression OK!\n");
    fflush(stdout);
  }

  // Regression: g_Unk005cc7f8 descriptor table population & CL_Unk004a9290 / CL_Unk004a9300 follow-projectile crash fix
  {
    std::vector<uint32_t> saved_desc_tbl(0x80U, 0U);
    memcpy(saved_desc_tbl.data(), cl_globals::g_Unk005cc7f8, sizeof(cl_globals::g_Unk005cc7f8));
    std::vector<uint8_t> saved_hpool(sizeof(cl_globals::g_HudSpritePoolB));
    memcpy(saved_hpool.data(), cl_globals::g_HudSpritePoolB, saved_hpool.size());
    const uint32_t saved_phase = cl_globals::g_GameUpdatePhase;
    std::vector<uint8_t> saved_stage(sizeof(cl_globals::g_StageDataArray));
    memcpy(saved_stage.data(), cl_globals::g_StageDataArray, saved_stage.size());

    memset(cl_globals::g_Unk005cc7f8, 0, sizeof(cl_globals::g_Unk005cc7f8));
    CL_Player_EnsureActorDescs();
    CL_Enemy_EnsureActorDescs();

    for (uint32_t s : {0U, 1U, 2U, 0x20U, 0x24U, 0x27U, 0x2aU, 0x34U, 0x37U, 0x3bU, 0x47U, 0x59U}) {
      assert(cl_globals::g_Unk005cc7f8[s] != 0U);
      assert(cl_decomp::cl_ptr32_decode<const uint8_t>(cl_globals::g_Unk005cc7f8[s]) != nullptr);
    }

    cl_globals::g_GameUpdatePhase = 0U;
    CL_Stage_SelectSlot(0);
    CL_Stage_ResetTileVisibility();

    std::vector<uint8_t> enemy_act(0x2000U, 0U);
    const uint16_t enemy_slot = 0x37U;
    memcpy(enemy_act.data() + 0x1ceU, &enemy_slot, 2U);
    enemy_act[0x1df7U] = 0x11U;
    const float epos[4] = {10.0f, 20.0f, 30.0f, 1.0f};
    memcpy(enemy_act.data() + 0x750U, epos, sizeof(epos));

    uint8_t* hpool = reinterpret_cast<uint8_t*>(cl_globals::g_HudSpritePoolB);
    const uint32_t test_handle = 0x00000101U;
    const uint32_t enc_enemy = cl_decomp::cl_ptr32_encode(enemy_act.data());
    memcpy(hpool + 4U + 1U * 8U, &test_handle, 4U);
    memcpy(hpool + 4U + 1U * 8U + 4U, &enc_enemy, 4U);

    std::vector<uint8_t> proj(0x400U, 0U);
    proj[0x1cU] = 0U;
    proj[0x1d8U] = 1U;
    const int16_t timer16 = 10;
    memcpy(proj.data() + 0x260U, &timer16, 2U);
    memcpy(proj.data() + 0x264U, &test_handle, 4U);

    CL_Unk004a9290(proj.data());

    int16_t bound16 = 0;
    memcpy(&bound16, proj.data() + 0x262U, 2U);
    assert(bound16 == 1);
    const uint8_t* desc37 = cl_decomp::cl_ptr32_decode<const uint8_t>(cl_globals::g_Unk005cc7f8[0x37U]);
    float ofs37[4]{};
    float out_pos[4]{};
    memcpy(ofs37, desc37 + 0x90U, 16U);
    memcpy(out_pos, proj.data() + 0x26cU, 16U);
    for (int k = 0; k < 3; ++k) {
      assert(fabsf(out_pos[k] - (epos[k] + ofs37[k])) < 1e-4f);
    }

    memcpy(cl_globals::g_StageDataArray, saved_stage.data(), saved_stage.size());
    cl_globals::g_GameUpdatePhase = saved_phase;
    memcpy(cl_globals::g_HudSpritePoolB, saved_hpool.data(), saved_hpool.size());
    memcpy(cl_globals::g_Unk005cc7f8, saved_desc_tbl.data(), sizeof(cl_globals::g_Unk005cc7f8));
    printf("[test] g_Unk005cc7f8 population & CL_Unk004a9290 slot 0x37 crash regression OK!\n");
    fflush(stdout);
  }

  // Regression: CL_Gcs_PostEvent must not corrupt 0x00ad2e8e / 0x00ad2e9f (Malice walk-only lock bug)
  {
    std::vector<uint8_t> saved_menu(sizeof(cl_globals::g_MenuSlotData));
    memcpy(saved_menu.data(), cl_globals::g_MenuSlotData, saved_menu.size());
    std::vector<uint8_t> saved_mc(sizeof(cl_globals::g_MissionConfigWork));
    memcpy(saved_mc.data(), cl_globals::g_MissionConfigWork, saved_mc.size());
    std::vector<uint8_t> saved_p0(sizeof(cl_globals::g_Player0Buf));
    memcpy(saved_p0.data(), cl_globals::g_Player0Buf, saved_p0.size());

    CL_Player_EnsureActorDescs();
    memset(cl_globals::g_MenuSlotData, 0, sizeof(cl_globals::g_MenuSlotData));
    memset(cl_globals::g_MissionConfigWork, 0, sizeof(cl_globals::g_MissionConfigWork));
    uint8_t* menu_u8 = reinterpret_cast<uint8_t*>(cl_globals::g_MenuSlotData);
    uint8_t* mc_u8 = reinterpret_cast<uint8_t*>(cl_globals::g_MissionConfigWork);

    // Equip Malice (ID 2) in Crest slot 0 and ensure 0x00ad2e9f starts clear
    mc_u8[0x06U] = 2U;
    menu_u8[0x00ad2e92U - 0x00ad2a38U] = 0U;
    menu_u8[0x00ad2e91U - 0x00ad2a38U] = 0U;

    CL_Gcs_PostEvent(0x0202U);
    CL_Gcs_PostEvent(0x0503U);

    uint16_t sp_wait = 0xdeadU;
    memcpy(&sp_wait, menu_u8 + (0x00ad2e8eU - 0x00ad2a38U), 2U);
    assert(sp_wait == 0U);
    assert(menu_u8[0x00ad2e9fU - 0x00ad2a38U] == 0U);
    assert(menu_u8[(0x00ad63aeU + 2U) - 0x00ad2a38U] == 1U);
    assert(menu_u8[(0x00ad63aeU + 5U) - 0x00ad2a38U] == 1U);

    // Verify Sieg is NOT locked to walk-only after stage events with Malice equipped
    uint8_t* act = reinterpret_cast<uint8_t*>(cl_globals::g_Player0Buf);
    memset(act, 0, sizeof(cl_globals::g_Player0Buf));
    const uint32_t pdesc_h = cl_globals::g_Unk005cc7f8[0];
    memcpy(act + 0x1dc8U, &pdesc_h, 4U);
    const uint16_t sieg_slot = 0U;
    memcpy(act + 0x1ceU, &sieg_slot, 2U);
    const int16_t stick_mag = 100;
    memcpy(act + 0x1e5cU, &stick_mag, 2U);

    CL_Player_UpdateDashAndCharge(act);
    assert(act[0x1e11U] == 0U);
    assert(CL_Player_CheckMoveTransition(act) == 1U);
    assert(act[0x1df7U] == 3U); // RUN state, not walk (2U)

    // Also verify cl_trainer_cycle_crest clears stale Malice aim flag 0x00ad2e9f
    menu_u8[0x00ad2e9fU - 0x00ad2a38U] = 1U;
    cl_trainer_state().enabled = true;
    cl_trainer_cycle_crest(0, 1);
    assert(menu_u8[0x00ad2e9fU - 0x00ad2a38U] == 0U);
    cl_trainer_reset_default();

    memcpy(cl_globals::g_Player0Buf, saved_p0.data(), saved_p0.size());
    memcpy(cl_globals::g_MissionConfigWork, saved_mc.data(), saved_mc.size());
    memcpy(cl_globals::g_MenuSlotData, saved_menu.data(), saved_menu.size());
    printf("[test] CL_Gcs_PostEvent + Malice walk-only lock regression OK!\n");
    fflush(stdout);
  }

  // Test: WaveSpawner free-slot stack pushback (>16 spawns) & ReleaseSlot avail==16
  {
    std::vector<uint8_t> saved_pool(sizeof(cl_globals::g_WaveSpawnerPool));
    memcpy(saved_pool.data(), cl_globals::g_WaveSpawnerPool, saved_pool.size());
    std::vector<uint8_t> saved_meta(sizeof(cl_globals::g_EnemyTargetSlotWork));
    memcpy(saved_meta.data(), cl_globals::g_EnemyTargetSlotWork, saved_meta.size());

    CL_WaveSpawner_InitPool();
    assert(cl_globals::g_EnemyTargetSlotWork[0x00b1e818U - 0x00b1e710U] == 16U);

    // Verify single alloc + release returns avail back to 16 (no leak)
    void* sp_tmp = CL_WaveSpawner_Alloc();
    assert(sp_tmp != nullptr);
    assert(cl_globals::g_EnemyTargetSlotWork[0x00b1e818U - 0x00b1e710U] == 15U);
    CL_WaveSpawner_ReleaseSlot(sp_tmp);
    assert(cl_globals::g_EnemyTargetSlotWork[0x00b1e818U - 0x00b1e710U] == 16U);

    // Allocate sp_next then sp so sp + 0x9c links to sp_next (matches crash topology)
    uint8_t* sp_next = reinterpret_cast<uint8_t*>(CL_WaveSpawner_Alloc());
    uint8_t* sp = reinterpret_cast<uint8_t*>(CL_WaveSpawner_Alloc());
    assert(sp != nullptr && sp_next != nullptr);
    const std::vector<uint8_t> sp_next_snapshot(sp_next, sp_next + 0xc0U);

    // Prepare 4 live actor buffers + 1 rotating actor buffer
    std::vector<uint8_t> dummy_desc(0x80U, 0U);
    const uint32_t dummy_desc_h = cl_ptr32_encode(dummy_desc.data());

    std::vector<std::vector<uint8_t>> actors(5, std::vector<uint8_t>(0x1f00U, 0U));
    for (int i = 0; i < 4; ++i) {
      CL_Squad_AttachActor(sp, actors[i].data());
    }

    auto verify_spawner_slots = [&]() {
      int non_zero = 0;
      uint32_t seen[16]{};
      for (int s = 0; s < 16; ++s) {
        uint32_t tok = 0U;
        memcpy(&tok, sp + 0x58U + static_cast<size_t>(s) * 4U, 4U);
        if (tok != 0U) {
          for (int k = 0; k < non_zero; ++k) {
            assert(seen[k] != tok);
          }
          seen[non_zero++] = tok;
        }
      }
      assert(sp[0xac] == static_cast<uint8_t>(non_zero));
    };
    verify_spawner_slots();

    // Cycle 32 cumulative attaches/unlinks while keeping 4 concurrent actors alive
    for (int cycle = 0; cycle < 32; ++cycle) {
      const int idx = cycle % 4;
      CL_Spawner_UnlinkEnemy(actors[idx].data());
      verify_spawner_slots();
      memset(actors[idx].data(), 0, actors[idx].size());
      CL_Squad_AttachActor(sp, actors[idx].data());
      verify_spawner_slots();
    }

    // Arm remaining 4 live actors and invoke CL_WaveSpawner_ClearForceKill(sp)
    for (int i = 0; i < 4; ++i) {
      uint8_t* a = actors[i].data();
      const uint32_t fake_h = static_cast<uint32_t>(0x100U + i);
      memcpy(a + 0x00U, &fake_h, 4U);
      memcpy(a + 0x1dc8U, &dummy_desc_h, 4U);
      const uint16_t hp = 100U;
      memcpy(a + 0x1e0cU, &hp, 2U);
      a[0x1e27U] = 0U;
    }
    CL_WaveSpawner_ClearForceKill(sp);
    for (int i = 0; i < 4; ++i) {
      assert(actors[i][0x1df7U] == 0x11U);
    }
    assert(memcmp(sp_next, sp_next_snapshot.data(), 0xc0U) == 0);

    CL_WaveSpawner_ReleaseSlot(sp);
    CL_WaveSpawner_ReleaseSlot(sp_next);
    assert(cl_globals::g_EnemyTargetSlotWork[0x00b1e818U - 0x00b1e710U] == 16U);

    memcpy(cl_globals::g_WaveSpawnerPool, saved_pool.data(), saved_pool.size());
    memcpy(cl_globals::g_EnemyTargetSlotWork, saved_meta.data(), saved_meta.size());
    printf("[test] WaveSpawner >16 spawn unlink + ReleaseSlot + ClearForceKill regression OK!\n");
    fflush(stdout);
  }

  printf("All decomp host tests PASSED!\n");
  return 0;
}
