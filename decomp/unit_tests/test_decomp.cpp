#include "cl_host_data.h"
#include "cl_trace.h"
#include <cstdarg>
#include "cl_types.h"
#include "cl_globals.h"
#include "cl_platform.h"
#include "../platform/vita/vita_pad_map.h"
#include "../platform/vita/vita_fs_cache.h"
#include "../platform/vita/vita_cpu_placement.h"
#include "../platform/vita/cl_trainer.h"
#include "../platform/vita/d3d8_shim.h"
#include "../src/config_save/cl_udconf_tables.h"
#include "../../src/renderer/d3d8_vita.h"
#include "../../src/renderer/cl_shaders.h"
#include "../../src/audio/dsound_vita.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/resource.h>
#include <sys/wait.h>
#include <signal.h>
#include <unistd.h>
#include <vector>

namespace cl_globals { extern uint8_t g_ShadowAuraAndQueue_00a80df8[0x518]; }

namespace cl_decomp {
extern "C" void CL_CDECL CL_Alg_RunVm(void* actor);
extern "C" void CL_CDECL CL_Alg_CbPickNext(void* actor);
extern "C" void CL_CDECL CL_Alg_CbWait(void* actor);
extern "C" void CL_CDECL CL_Alg_CbWaitSpChain(void* actor);
extern "C" void CL_CDECL CL_Alg_CbWaitSignal(void* actor);
extern "C" void CL_CDECL CL_Alg_CbWaitTurnTimeout(void* actor);
extern "C" void CL_CDECL CL_Alg_CbPatrolScan(void* actor);
extern "C" void CL_CDECL CL_Alg_CbStrafePoint(void* actor);
extern "C" void CL_CDECL CL_Alg_CbSeekTarget(void* actor);
extern "C" void CL_CDECL CL_Alg_CbSeekPos(void* actor);
extern "C" void CL_CDECL CL_Alg_CbSeekPos3D(void* actor);
extern "C" void CL_CDECL CL_Alg_CbWatchTarget(void* actor);
extern "C" uint8_t* CL_CDECL alg_op_35_hp_phase(uint8_t*, uint8_t*);
extern "C" uint8_t* CL_CDECL alg_op_13_self_hp_jump(uint8_t*, uint8_t*);
extern "C" uint8_t* CL_CDECL alg_op_14_tgt_hp_jump(uint8_t*, uint8_t*);
extern "C" uint8_t* CL_CDECL alg_op_2e_hp_group(uint8_t*, uint8_t*);
extern "C" uint8_t* CL_CDECL alg_op_2b_seek_world_pos(uint8_t*, uint8_t*);
extern "C" uint8_t* CL_CDECL alg_op_1f_home_anchor(uint8_t*, uint8_t*);
extern "C" uint8_t* CL_CDECL alg_op_38_gen_check(uint8_t*, uint8_t*);
extern "C" uint8_t* CL_CDECL alg_op_3a_send_signal(uint8_t*, uint8_t*);
extern "C" void CL_CDECL CL_Enemy_State1_TurnTick_B(void*);
extern "C" void CL_CDECL CL_Enemy_TickCore_004779e0(void*);
extern "C" void CL_CDECL CL_Enemy_State3_RunTick(void*);
extern "C" uint8_t* CL_CDECL alg_op_42_timed_orbit(uint8_t*, uint8_t*);
extern "C" uint8_t* CL_CDECL alg_op_43_target_ctrl(uint8_t*, uint8_t*);
extern "C" uint8_t* CL_CDECL alg_op_4a_move_gen(uint8_t*, uint8_t*);
extern "C" uint8_t* CL_CDECL alg_op_17_18_dist_jump(uint8_t*, uint8_t*);
extern "C" uint8_t* CL_CDECL alg_op_1c_rand_orbit(uint8_t*, uint8_t*);
extern "C" uint8_t* CL_CDECL alg_op_20_rand_wait(uint8_t*, uint8_t*);
extern "C" uint8_t* CL_CDECL alg_op_04_seek_band(uint8_t*, uint8_t*);
extern "C" uint8_t* CL_CDECL alg_op_06_seek_rand_pos(uint8_t*, uint8_t*);
extern "C" uint8_t* CL_CDECL alg_op_07_patrol_seek(uint8_t*, uint8_t*);
extern "C" uint8_t* CL_CDECL alg_op_0b_jump(uint8_t*, uint8_t*);
extern "C" void CL_CDECL CL_Unk00434360(void);
extern "C" void CL_CDECL CL_Unk00434370(void);
extern "C" void CL_CDECL CL_Player_TickStateAndIframes(void* actor);
extern "C" void CL_CDECL CL_Cloth_SelectNormalPairs_004f2620(int32_t, int32_t, int32_t, int32_t, int32_t*);
extern "C" void CL_CDECL CL_Cloth_BuildGrid_004f2620(void*, void*, const void*, const void*, const void*);
extern "C" void CL_CDECL CL_Cloth_InitArcia_00434270(void*);
extern "C" void CL_CDECL CL_Cloth_GetDebugState(void**, void**, void**);
extern "C" uint32_t CL_CDECL CL_Cloth_CapsuleSweep_004f3ec0(const float*, const float*, float, float, const float*, const float*, float*);
extern "C" void CL_CDECL CL_Cloth_CollideCapsules_004f3d40(void*, void*, float);
extern "C" void CL_CDECL CL_Cloth_StepArcia_00434380(void*);
extern "C" void CL_CDECL CL_Cloth_RenderArcia_00434640(void*, int32_t);
extern "C" void CL_CDECL CL_Cloth_HookArcia_004344f0(void*, int32_t, int32_t);
extern "C" void CL_CDECL CL_Cloth_SnapToPose(void*, void*, const void*, const void*, const void*, int32_t);
extern "C" uint32_t CL_CDECL CL_Cloth_SetConstraintLength_004f2550(void*, int32_t, int32_t, float);
extern "C" uint32_t CL_CDECL CL_Fx_InitParticleList255And8Slots(void* task);
extern "C" void CL_CDECL CL_Unk0048c390(int16_t* arr, int16_t delta);
extern "C" void CL_CDECL CL_Unk004537d0(void*, int32_t);
extern "C" void CL_CDECL CL_ArciaProjectile_Tick_004aa220(void* actor);
extern "C" float CL_CDECL CL_ArciaProjectile_Height_004aa290(void* actor);
extern "C" void CL_CDECL CL_ArciaProjectile_Unbind_004aa2a0(void* actor);
extern "C" void CL_CDECL CL_ArciaProjectile_Spawn_004aa120(const void* owner, const float* direction,
                                                            const float* pos);
extern "C" void CL_CDECL CL_Arcia_IdleTick_00453d80(void* actor);
extern "C" void CL_CDECL CL_Player_IdleRegenTick_0047bbe0(uint8_t* actor);
extern "C" void CL_CDECL CL_Legion_SteerYaw(uint8_t* actor, int32_t mode);
extern "C" void CL_CDECL CL_Arcia_State11Tick_00455bd0(void* actor);
extern "C" void CL_CDECL CL_Arcia_State9Enter_00455a60(void* actor);
extern "C" void CL_CDECL CL_Arcia_State8Enter_004559a0(void* actor);
extern "C" void CL_CDECL CL_Arcia_State8Tick_00455530(void* actor);
extern "C" void CL_CDECL CL_Arcia_State4Enter_00455390(void* actor);
extern "C" void CL_CDECL CL_Arcia_State4Tick_00454e30(void* actor);
extern "C" void CL_CDECL CL_Actor_SpWaitAnimEnd00455da0(void* actor);
extern "C" void CL_CDECL CL_Player_StateEmoteClip2Init(void* actor);
extern "C" void CL_CDECL CL_Player_StateFallInit(void* actor);
extern "C" void CL_CDECL CL_Player_ToggleLegionAssistMode00455c90(void* actor);
extern "C" void CL_CDECL CL_Unk00456900(void* actor);
extern "C" void CL_CDECL CL_Player_StateSkill20cTick(void* actor);
extern "C" void CL_CDECL CL_Player_StateCustomClipTick(void* actor);
extern "C" void CL_CDECL CL_Enemy_TickAirRecovery00456bb0(void* actor);
extern "C" void CL_CDECL CL_EnsureUdConfTablesInit(void);
extern "C" void CL_CDECL CL_ApplyInputBindings(const void* conf_buf);
extern "C" void CL_CDECL CL_Input_ReinitGamepad00420c10(void);
extern "C" uint32_t CL_CDECL CL_KeyConfig_BindKeyCode00420780(int32_t key_code);
extern "C" void CL_CDECL CL_Movie_SelectCaptionTable00404600(int32_t clip_idx, uint32_t param_2, int32_t enable);
extern "C" void CL_CDECL CL_Movie_TickCaptionAtTicks(int64_t ticks);
extern "C" void CL_CDECL CL_Sound_ApplyOptVolumes00480b30(int32_t se_opt, int32_t bgm_opt);
extern "C" float CL_CDECL CL_Sound_GetSeOptGainForTest(void);
extern "C" float CL_CDECL CL_Sound_GetBgmOptGainForTest(void);
extern "C" uint32_t CL_CDECL CL_Sound_SetMaxChannels00405e40(int32_t max_ch);
extern "C" int32_t CL_CDECL CL_Sound_GetMaxChannelsForTest(void);
extern "C" void CL_CDECL CL_Bgm_SetDuckMode(int32_t full_vol);
extern "C" int32_t CL_CDECL CL_Bgm_SetStreamVol(int32_t stream_idx, int32_t vol);
extern "C" int32_t CL_CDECL CL_Bgm_SetMasterVol(int32_t vol);
extern "C" void CL_CDECL CL_Display_ApplyRenderOpts00405b10(void);
extern "C" int32_t CL_CDECL CL_Option_DrawMainPage0041fb90(const void* ui_state, void* menu_ptr, int32_t sel, int32_t show_msg);
extern "C" void CL_CDECL CL_Option_TickGamePage0041db80(uint8_t* state);
extern "C" void CL_CDECL CL_Option_TickCaptionPage0041f910(uint8_t* state);
extern "C" void CL_CDECL CL_Arcia_Attack10_004567b0(void* actor);
extern "C" void CL_CDECL CL_Arcia_Attack16_00456c60(void* actor);
extern "C" void CL_CDECL CL_Arcia_Attack4Cleanup_00456690(void* actor);
extern "C" void CL_CDECL CL_Arcia_Attack2Cleanup_00456470(void* actor);
extern "C" void CL_CDECL CL_Arcia_Attack2_00455f80(void* actor);
extern "C" void CL_CDECL CL_Enemy_TickLeapAttack00457010(void* actor);
extern "C" uint32_t CL_CDECL CL_Arcia_CheckAirAttack_00455280(void* actor);
extern "C" void CL_CDECL CL_Enemy_TickComboSwing004566a0(void* actor);
extern "C" uint32_t CL_CDECL CL_Player_CheckEvadeOrGuardInput(void* actor);
extern "C" void CL_CDECL CL_Player_State3_RunTick(void* actor);
extern "C" void CL_CDECL CL_Player_State2_WalkTick(void* actor);
extern "C" uint32_t CL_CDECL CL_Player_CheckSwordHit(void* actor);
extern "C" uint32_t CL_CDECL CL_Player_CheckLockOnTurn(void* actor, const void* work_pos);
extern "C" void CL_CDECL CL_Player_ResetAttackSubstateAndInvokeHook(void* actor);
extern "C" void CL_CDECL CL_Player_TickCapeMotionLayer(void* actor);
extern "C" void CL_CDECL CL_Player_TickInputAndLockOnCursor(void* actor);
extern "C" void CL_CDECL CL_Player_Tick(void* actor);
static void CL_CDECL ArciaTickOrderProbe(void* actor) {
  uint8_t* a = static_cast<uint8_t*>(actor);
  a[0x1ed0] = a[0x1e11];
  a[0x1ecc] = 0U;
}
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
extern "C" void     CL_CDECL CL_ScreenFlash_Draw004404e0(float intensity);
extern "C" void     CL_CDECL CL_StageResult_LoadBgSprite(void);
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
extern "C" void CL_CDECL CL_Enemy_Hit1_Init(void*);
extern "C" void CL_CDECL CL_Enemy_Hit1_Tick(void*);
extern "C" void CL_CDECL CL_Enemy_Hit2_Tick(void*);
extern "C" void      CL_CDECL CL_Enemy_EnsureActorDescs(void);
extern "C" uint32_t  CL_CDECL CL_Enemy_CountUnresolvedHandlers(uint16_t slot);
extern "C" void      CL_CDECL CL_Unk004a9290(void* obj);
extern "C" uint32_t  CL_CDECL CL_Player_UpdateDashAndCharge(void* actor_obj);
extern "C" uint32_t  CL_CDECL CL_Player_CheckMoveTransition(void* actor_obj);
extern "C" uint32_t CL_CDECL CL_Player_CheckDirPad(void* actor_obj);
extern "C" uint32_t CL_CDECL CL_Player_CheckQuickTurn(void* actor_obj);
extern "C" uint32_t  CL_CDECL CL_Player_CheckRunSteer(void* actor_obj);
extern "C" void      CL_CDECL CL_Stage_SelectSlot(int32_t slot_idx);
extern "C" void      CL_CDECL CL_Stage_ResetTileVisibility(void);
extern "C" uint32_t  CL_CDECL CL_AllocStaticArena(void);
extern "C" void      CL_CDECL CL_FreeStaticArena(void);
extern "C" void      CL_CDECL CL_Engine_BootSubsystems(void);
extern "C" void      CL_CDECL CL_Combat_CheckExitOrRetry(void);
extern "C" void      CL_CDECL CL_ActorList_Reset(void);
extern "C" void*     CL_CDECL CL_Enemy_Spawn(void* spawner, int32_t team, const void* ent16);
extern "C" void      CL_CDECL CL_Actor_SetState(void* actor, uint8_t state);
extern "C" void      CL_CDECL CL_E009_State16_SpDispatch(void* actor);
extern "C" void      CL_CDECL CL_Actors_SyncPrevPos(void);
extern "C" uint32_t  CL_Alg_CheckMoveAbort(uint8_t* act);
extern "C" void      CL_CDECL CL_Legion_StepMoveToGoal(uint8_t* actor, float accel, float speed, float damp);
extern "C" uint32_t  CL_CDECL CL_Legion_CheckFollowTrigger(uint8_t* actor);
extern "C" uint32_t  CL_CDECL CL_Legion_CheckTeleportToPlayer(uint8_t* actor);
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
extern "C" void      CL_CDECL CL_Stage_DrawResultHintMsg(int32_t stage_idx);
extern "C" void      CL_CDECL CL_ItemIcon_Unload(void);
extern "C" void      CL_CDECL CL_ItemIcon_Draw(int32_t item_id);
extern "C" void      CL_CDECL CL_Bgm_PlayStageTrack(int32_t stage_idx);
extern "C" uint32_t  CL_CDECL CL_2DSprite_LoadFile(void* spr_ptr, const char* path);
extern "C" uint32_t  CL_CDECL CL_Item_Pickup(int32_t item_id, int32_t mode);
extern "C" void      CL_CDECL CL_Msg_InitCache(void);
extern "C" void      CL_CDECL CL_Title_UnloadSubSprite(void);
extern "C" void      CL_CDECL CL_Combat_PauseTick(void);
extern "C" void      CL_CDECL CL_Combat_GameOverTick(void);
extern "C" int32_t   CL_CDECL CL_Option_Tick(void);
extern "C" void      CL_CDECL CL_WaveSpawner_InitPool(void);
extern "C" void*     CL_CDECL CL_WaveSpawner_Alloc(void);
extern "C" void      CL_CDECL CL_WaveSpawner_ReleaseSlot(void* spawner);
extern "C" void      CL_CDECL CL_WaveSpawner_ClearForceKill(uint8_t* sp);
extern "C" void      CL_CDECL CL_Squad_AttachActor(void* squad_ptr, void* actor_obj);
extern "C" void      CL_CDECL CL_Spawner_UnlinkEnemy(void* actor);
extern "C" uint32_t  CL_CDECL CL_Cpc_StepMotionTime(void* actor_obj, uint8_t layer, float delta, int8_t mode);
extern "C" void      CL_CDECL CL_Gcs_QueueBanner(uint32_t banner_id);
extern "C" void      CL_CDECL CL_Save_PackConfig(void);
extern "C" uint32_t  CL_CDECL CL_Save_WriteAllFiles(void);
extern "C" uint32_t  CL_CDECL CL_Save_ReadKind(int32_t kind);
extern "C" void      CL_CDECL CL_Save_ClearBuffers(void);
extern "C" void      CL_CDECL CL_Save_CommitWorkToLive(void);
extern "C" void      CL_CDECL CL_Save_ApplyLoadedToGame(void);
extern "C" void*     CL_CDECL CL_McCheck_ResetPtr(void);
extern "C" void      CL_CDECL CL_McCheck_SetResultMsg(int32_t kind, int32_t mode);
extern "C" void      CL_CDECL CL_McSaveCheck_ClearAll(void);
extern "C" void      CL_CDECL CL_McCheck_ResetState(void);
extern "C" void      CL_CDECL CL_McCheck_ResetAndInitMsgCacheA(void);
extern "C" void      CL_CDECL CL_McCheck_ResetAndInitMsgCacheB(void);
extern "C" uint32_t  CL_CDECL CL_Continue_ResetAndLoadSprites(void);
extern "C" void      CL_CDECL CL_Mc_ResetState00429cb0(void);
extern "C" uint32_t  CL_CDECL CL_Mc_ResetStateRet0_0042a800(void);
extern "C" void      CL_CDECL CL_Unk0042aef0(void);
extern "C" void      CL_CDECL CL_Stage_RestoreSaveAndEnterCombat(void);
extern "C" int32_t   CL_CDECL CL_McCheck_LoadSlotAndUnpack(int32_t slot);
extern "C" void      CL_CDECL CL_NewGame_Launch(void);
extern "C" void      CL_CDECL CL_TutMsg_TickQueue0042f1a0(void);
extern "C" void      CL_CDECL CL_NoOp_00405ba0(void);
extern "C" void      CL_CDECL CL_Enemy_TickMain(void* actor);

void* cl_plat_create_mutex(const char* name, bool* out_already_exists) {
  (void)name;
  if (out_already_exists) *out_already_exists = false;
  return reinterpret_cast<void*>(static_cast<uintptr_t>(0x1234));
}
void cl_plat_close_handle(void* handle) { (void)handle; }
int cl_plat_message_box(void*, const char*, const char*, uint32_t) { return 1; }
uint32_t cl_plat_get_ticks_ms(void) { return 0; }
static unsigned g_missing_chain_script_logs = 0;
static unsigned g_missing_watch_desc_logs = 0;
static unsigned g_missing_orbit_script_logs = 0;
static unsigned g_missing_turn_script_logs = 0;
static unsigned g_seek_target_radius_logs = 0;
void cl_plat_log(const char* fmt, ...) {
  va_list ap; va_start(ap, fmt);
  va_list copy; va_copy(copy, ap);
  char message[512]; vsnprintf(message, sizeof(message), fmt, copy); va_end(copy);
  if (strstr(message, "ALG special chain missing script")) ++g_missing_chain_script_logs;
  if (strstr(message, "ALG watch target missing descriptor")) ++g_missing_watch_desc_logs;
  if (strstr(message, "ALG timed orbit missing script")) ++g_missing_orbit_script_logs;
  if (strstr(message, "ALG timed turn missing script")) ++g_missing_turn_script_logs;
  if (strstr(message, "ALG seek target missing")) ++g_seek_target_radius_logs;
  vfprintf(stderr, fmt, ap); va_end(ap);
}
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
  // These tests deliberately own synthetic local saves/config, independently
  // of the installation used for assets. CLDIP is enabled by its own fixture.
  const std::string fixture_name = std::filesystem::path(cl_host::normalized(path)).filename().string();
  const bool local_fixture = fixture_name.compare(0, 5U, "CL_UD") == 0 ||
      (!g_mock_cldip_enable && strcmp(path, "CLDIP.DAT") == 0);
  FILE* f = local_fixture ? fopen(path, "rb") : cl_host::open_data(path);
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
extern "C" void     CL_CDECL CL_Title_HideMenu(void);
extern "C" uint32_t CL_CDECL CL_Title_IsMenuVisible(void);
extern "C" void     CL_CDECL CL_Title_DrawMenu(void);
extern "C" void     CL_CDECL CL_Title_DrawSprites(void);
extern "C" void     CL_CDECL CL_Hud_Draw(void);
extern "C" void     CL_CDECL CL_Title_NoticeInit(void);
extern "C" void     CL_CDECL CL_Title_MenuState(void);
extern "C" void     CL_CDECL CL_Title_UpdateFrame(void);
extern "C" void     CL_CDECL CL_Fade_AccelerateEnd(void);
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
static int g_mock_vb_live = 0;
static int g_mock_ib_live = 0;
static int32_t CL_STDCALL mock_buf_stub(void*) { return 0; }
static uint32_t CL_STDCALL mock_vb_release(void* self) {
  auto* b = reinterpret_cast<MockBufferObj*>(self);
  if (b) {
    --g_mock_vb_live;
    delete b;
  }
  return 0U;
}
static uint32_t CL_STDCALL mock_ib_release(void* self) {
  auto* b = reinterpret_cast<MockBufferObj*>(self);
  if (b) {
    --g_mock_ib_live;
    delete b;
  }
  return 0U;
}
static int32_t CL_STDCALL mock_buf_lock(void* self, uint32_t, uint32_t, void** out_ptr, uint32_t) {
  auto* b = reinterpret_cast<MockBufferObj*>(self);
  if (out_ptr) *out_ptr = b->data.data();
  return 0;
}
static int32_t CL_STDCALL mock_buf_unlock(void*) { return 0; }
static void* g_mock_vb_vtbl[20] = {};
static void* g_mock_ib_vtbl[20] = {};
static int32_t CL_STDCALL mock_dev_create_vb(
    void*, uint32_t length, uint32_t, uint32_t, uint32_t, void** out_vb) {
  if (g_mock_vb_vtbl[11] == nullptr) {
    for (int i = 0; i < 20; ++i) g_mock_vb_vtbl[i] = reinterpret_cast<void*>(&mock_buf_stub);
    g_mock_vb_vtbl[2] = reinterpret_cast<void*>(&mock_vb_release);
    g_mock_vb_vtbl[11] = reinterpret_cast<void*>(&mock_buf_lock);
    g_mock_vb_vtbl[12] = reinterpret_cast<void*>(&mock_buf_unlock);
  }
  auto* vb = new MockBufferObj{ g_mock_vb_vtbl, std::vector<uint8_t>(length > 0 ? length : 4U, 0U) };
  if (out_vb) *out_vb = vb;
  ++g_mock_vb_count;
  ++g_mock_vb_live;
  return 0;
}
static int32_t CL_STDCALL mock_dev_create_ib(
    void*, uint32_t length, uint32_t, uint32_t, uint32_t, void** out_ib) {
  if (g_mock_ib_vtbl[11] == nullptr) {
    for (int i = 0; i < 20; ++i) g_mock_ib_vtbl[i] = reinterpret_cast<void*>(&mock_buf_stub);
    g_mock_ib_vtbl[2] = reinterpret_cast<void*>(&mock_ib_release);
    g_mock_ib_vtbl[11] = reinterpret_cast<void*>(&mock_buf_lock);
    g_mock_ib_vtbl[12] = reinterpret_cast<void*>(&mock_buf_unlock);
  }
  auto* ib = new MockBufferObj{ g_mock_ib_vtbl, std::vector<uint8_t>(length > 0 ? length : 4U, 0U) };
  if (out_ib) *out_ib = ib;
  ++g_mock_ib_count;
  ++g_mock_ib_live;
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
extern "C" void CL_CDECL CL_Unk0040d3b0(uint32_t unused, uint8_t* p);
extern "C" void CL_CDECL CL_Actors_SyncDesc6C(void);
extern "C" void* CL_CDECL CL_Enemy_GetRelocatedDescByVa(uint32_t va);
extern "C" void CL_CDECL CL_Enemy_SetAnimTables00460240(uint8_t* actor, int32_t mode);
extern "C" void CL_CDECL CL_Legion_GrabExecState0045d160(void* actor_v);
extern "C" void CL_CDECL CL_Legion_MaliceSp8_0045f9d0(void* actor_v);
extern "C" void CL_CDECL CL_Legion_MaliceSp2_0045ed40(void* actor_v);
extern "C" void CL_CDECL CL_Legion_MaliceSp1_0045e780(void* actor_v);
extern "C" void CL_CDECL CL_Legion_GuiltSp1_004586b0(void* actor_v);
extern "C" void CL_CDECL CL_Legion_GuiltSp7_00459310(void* actor_v);
extern "C" void CL_CDECL CL_Legion_HatredSpDisp0045dfa0(void* actor_v);
extern "C" void CL_CDECL CL_Legion_HatredSp9_0045d870(void* actor_v);
extern "C" void CL_CDECL CL_Legion_FlawedSp1_00460590(void* actor_v);
extern "C" void CL_CDECL CL_Legion_BlasphemySp2_00461c10(void* actor_v);
extern "C" void CL_CDECL CL_Legion_ClawSp1_00463610(void* actor_v);
extern "C" void CL_CDECL CL_Legion_FollowTick(void* actor_obj);
extern "C" void CL_CDECL CL_Player_SubstateTickDispatch(void* actor_obj);
extern "C" uint32_t CL_CDECL CL_Handle_Alloc(void* obj);
extern "C" void* CL_CDECL CL_Handle_Resolve(uint32_t handle);
extern "C" void CL_CDECL CL_Handle_Free(uint32_t handle);
extern "C" float CL_CDECL CL_Player_GetStickYawDiff(const void*, int32_t);

#include "test_ch2_regressions.inc"
#include "test_r2_dispatch.inc"
#include "test_bombfx_vertices.inc"
#if __has_include("test_agy_fidelity.inc")
#include "test_agy_fidelity.inc"
#define CL_HAS_AGY_FIDELITY 1
#endif

extern "C" void CL_CDECL CL_ArciaBeam_AdjustMotion0048c550(void* work, const void* actor);
extern "C" void CL_CDECL CL_ArciaBeam_TriggerBurst0048c550(void* work, const void* actor);
extern "C" void CL_CDECL CL_ArciaBeam_EmitParticles0048c550(void* work, const void* actor);
extern "C" bool CL_CDECL CL_ArciaBeam_FinishIfEmpty0048c550(void*, const void*, int32_t, int32_t);
extern "C" void CL_CDECL CL_ArciaBeam_AdvanceTimer0048c550(void* task, void* work, void* actor);
extern "C" void CL_CDECL CL_ArciaBeam_UpdateLight0048c550(void* work);
extern "C" bool CL_CDECL CL_ArciaBeam_Simulate0048c550(void* task, void* work);
extern "C" int32_t CL_CDECL CL_ArciaBeam_AdvanceSegments0048c550(void* work);

extern "C" void CL_CDECL CL_ArciaBeam_Update0048c550(void* task);

extern "C" void CL_CDECL CL_ArciaBeam_Spawn0048c3d0(void* actor);

extern "C" void CL_CDECL CL_Arcia_Attack4_00456490(void* actor);
extern "C" uint32_t CL_CDECL CL_Arcia_BeamChargeSound0045659c(uint16_t counter);

extern "C" void CL_CDECL CL_Arcia_AttackDispatch_00457170(void*);
extern "C" void CL_CDECL CL_Arcia_AttackEnter_00457190(void*);
extern "C" void CL_CDECL CL_Arcia_Attack4Cleanup_00456690(void*);

extern "C" void CL_CDECL CL_Arcia_IdleTick_00453d80(void*);
extern "C" void CL_CDECL CL_Arcia_State4Enter_00455390(void*);

static void CL_CDECL test_clear_run_descriptor(void* actor) {
  *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(actor) + 0x1dc8) = 0;
}

static void CL_CDECL test_extended_state_tick(void* actor) {
  static_cast<uint8_t*>(actor)[0x1d9] = 0x7b;
}

int main(int argc, char** argv) {
  if (argc == 2 && strcmp(argv[1], "--bombfx-vertices") == 0) {
    test_bombfx_vertices();
    return 0;
  }

  {
    // 0x00477a93..0x00477a9d indexes the tick table with the full state byte.
    alignas(16) uint8_t actor[0x2000] = {};
    alignas(4) uint8_t desc[0x80] = {};
    uint32_t ticks[19] = {};
    ticks[18] = cl_decomp::cl_ptr32_encode(reinterpret_cast<const void*>(test_extended_state_tick));
    *reinterpret_cast<uint32_t*>(desc + 0x5c) = cl_decomp::cl_ptr32_encode(ticks);
    *reinterpret_cast<uint32_t*>(actor + 0x1dc8) = cl_decomp::cl_ptr32_encode(desc);
    actor[0x1df7] = 18;
    cl_decomp::CL_Enemy_TickCore_004779e0(actor);
    assert(actor[0x1d9] == 0x7b);
  }
  {
    // 0x0047829f..0x004782bd divides by the descriptor byte, including zero.
    alignas(16) uint8_t actor[0x2000] = {};
    alignas(4) uint8_t desc[0x80] = {};
    uint32_t enter[4] = {};
    enter[1] = cl_decomp::cl_ptr32_encode(reinterpret_cast<const void*>(cl_decomp::CL_NoOp_00405ba0));
    *reinterpret_cast<uint32_t*>(desc + 0x58) = cl_decomp::cl_ptr32_encode(enter);
    *reinterpret_cast<uint32_t*>(actor + 0x1dc8) = cl_decomp::cl_ptr32_encode(desc);
    *reinterpret_cast<float*>(actor + 0x1e60) = 2.0f;
    cl_decomp::CL_Enemy_State3_RunTick(actor);
    assert(*reinterpret_cast<uint16_t*>(actor + 0x1dc) == 0U);
    assert(std::isinf(*reinterpret_cast<float*>(actor + 0x1dd8)));
    // Port-only missing-descriptor recovery retains a finite turn rate.
    memset(actor, 0, sizeof(actor));
    enter[1] = cl_decomp::cl_ptr32_encode(reinterpret_cast<const void*>(test_clear_run_descriptor));
    *reinterpret_cast<uint32_t*>(actor + 0x1dc8) = cl_decomp::cl_ptr32_encode(desc);
    *reinterpret_cast<float*>(actor + 0x1e60) = 2.0f;
    cl_decomp::CL_Enemy_State3_RunTick(actor);
    assert(*reinterpret_cast<uint16_t*>(actor + 0x1dc) == 10U);
    assert(std::isfinite(*reinterpret_cast<float*>(actor + 0x1dd8)));
  }
  {
    // 0x00477d1f..0x00477d4a clamps the turn to descriptor +0xc.
    alignas(16) uint8_t actor[0x2000] = {};
    alignas(4) uint8_t desc[0x40] = {};
    *reinterpret_cast<float*>(actor + 0x1e60) = 1.0f;
    *reinterpret_cast<float*>(desc + 0x0c) = 0.25f;
    *reinterpret_cast<uint32_t*>(actor + 0x1dc8) = cl_decomp::cl_ptr32_encode(desc);
    cl_decomp::CL_Enemy_State1_TurnTick_B(actor);
    assert(*reinterpret_cast<float*>(actor + 0x744) == 0.25f);
    // Missing port data logs and allows the next tick to finish the turn.
    *reinterpret_cast<uint32_t*>(actor + 0x1dc8) = 0;
    cl_decomp::CL_Enemy_State1_TurnTick_B(actor);
    assert(*reinterpret_cast<float*>(actor + 0x744) == 1.0f);
  }
  {
    // 0x005000d7..0x00500104 saves the prior state and loads the ALG entry.
    alignas(16) uint8_t actor[0x2000] = {};
    alignas(4) uint8_t table[0x20] = {};
    uint8_t script[2] = {0x0b, 2};
    uint8_t destination[2] = {};
    actor[0x29b] = 3;
    assert(cl_decomp::alg_op_0b_jump(actor, script) == nullptr);
    assert(actor[0x29a] == 3 && actor[0x29b] == 2);
    *reinterpret_cast<uint32_t*>(actor + 0x2b0) = cl_decomp::cl_ptr32_encode(table);
    *reinterpret_cast<uint32_t*>(table + 0x18) = cl_decomp::cl_ptr32_encode(destination);
    actor[0x2c4] = 9;
    assert(cl_decomp::alg_op_0b_jump(actor, script) == destination);
    assert(actor[0x2c4] == 0);
  }
  {
    // 0x004ffe56..0x004ffeb2 uses descriptor byte 5 and installs both callbacks.
    alignas(16) uint8_t actor[0x2000] = {};
    uint8_t desc[8] = {};
    uint8_t script[2] = {7, 3};
    // Port-only missing-data recovery must still install the seek callback.
    assert(cl_decomp::alg_op_07_patrol_seek(actor, script) == nullptr);
    assert(*reinterpret_cast<float*>(actor + 0x27c) == 1.0f);
    assert(actor[0x296] == 1 && actor[0x2b9] == 3);
    assert(*reinterpret_cast<uint32_t*>(actor + 0x28c) != 0);
    assert(*reinterpret_cast<uint32_t*>(actor + 0x28c) == *reinterpret_cast<uint32_t*>(actor + 0x290));
    assert(*reinterpret_cast<uint32_t*>(actor + 0x29c) == cl_decomp::cl_ptr32_encode(script + 2));
    desc[5] = 200;
    *reinterpret_cast<uint32_t*>(actor + 0x1dc8) = cl_decomp::cl_ptr32_encode(desc);
    assert(cl_decomp::alg_op_07_patrol_seek(actor, script) == nullptr);
    assert(*reinterpret_cast<float*>(actor + 0x27c) == 200.0f);
    assert(actor[0x296] == 1 && actor[0x2b9] == 3);
    assert(*reinterpret_cast<uint32_t*>(actor + 0x28c) == *reinterpret_cast<uint32_t*>(actor + 0x290));
    assert(*reinterpret_cast<uint32_t*>(actor + 0x29c) == cl_decomp::cl_ptr32_encode(script + 2));
  }
  {
    // 0x004ff032 and 0x004ff0e4 require generator and descriptor data.
    alignas(16) uint8_t actor[0x2000] = {};
    uint8_t desc[8] = {};
    uint8_t script[8] = {6, 0, 0, 0, 1, 0, 1, 0};
    assert(cl_decomp::alg_op_06_seek_rand_pos(actor, script) == script + 8);
    // 0x004feff3..0x004ff081 stores X before the Y generator access.
    script[2] = 1;
    script[4] = 0;
    *reinterpret_cast<float*>(actor + 0x750) = 17.0f;
    assert(cl_decomp::alg_op_06_seek_rand_pos(actor, script) == script + 8);
    assert(*reinterpret_cast<float*>(actor + 0x254) == 17.0f);
    script[4] = 1;
    script[2] = 1;
    // Missing port descriptor must not discard the seek setup at 0x004ff0d6..0x004ff12b.
    assert(cl_decomp::alg_op_06_seek_rand_pos(actor, script) == nullptr);
    assert(*reinterpret_cast<float*>(actor + 0x27c) == 1.0f);
    assert(*reinterpret_cast<uint32_t*>(actor + 0x29c) == cl_decomp::cl_ptr32_encode(script + 8));
    desc[5] = 7;
    *reinterpret_cast<uint32_t*>(actor + 0x1dc8) = cl_decomp::cl_ptr32_encode(desc);
    assert(cl_decomp::alg_op_06_seek_rand_pos(actor, script) == nullptr);
    assert(*reinterpret_cast<float*>(actor + 0x27c) == 7.0f);
    assert(*reinterpret_cast<uint32_t*>(actor + 0x29c) == cl_decomp::cl_ptr32_encode(script + 8));
  }
  {
    // 0x004fe602/0x004fe680 use a signed band index; -1 reads before the header.
    alignas(16) uint8_t actor[0x2000] = {};
    alignas(16) uint8_t target[0x2000] = {};
    float bands[2] = {-20.0f, 50.0f};
    uint8_t script[4] = {4, 0, 0xff, 0};
    uint8_t* pool = reinterpret_cast<uint8_t*>(cl_globals::g_HudSpritePoolB);
    uint8_t saved_entry[8]; memcpy(saved_entry, pool + 12U, sizeof(saved_entry));
    *reinterpret_cast<uint32_t*>(pool + 12U) = 0x101U;
    *reinterpret_cast<uint32_t*>(pool + 16U) = cl_decomp::cl_ptr32_encode(target);
    *reinterpret_cast<uint32_t*>(actor + 0x284) = 0x101U;
    script[2] = 1;
    const uint32_t seed_before_lower = cl_decomp::g_test_crt_rand_seed;
    assert(cl_decomp::alg_op_04_seek_band(actor, script) == script + 4);
    assert(actor[0x296] == 0 && cl_decomp::g_test_crt_rand_seed == seed_before_lower);
    script[2] = 0xff;
    // 0x004fe625..0x004fe680 sets the mode and consumes RNG before the
    // missing upper-band read when the signed band is negative.
    script[1] = 7;
    script[3] = 9;
    const uint32_t seed_before = cl_decomp::g_test_crt_rand_seed;
    assert(cl_decomp::alg_op_04_seek_band(actor, script) == script + 4);
    assert(actor[0x2b9] == 7 && actor[0x296] == 1);
    assert(*reinterpret_cast<float*>(actor + 0x280) == 9.0f);
    assert(cl_decomp::g_test_crt_rand_seed == seed_before * 0x343fdU + 0x269ec3U);
    *reinterpret_cast<uint32_t*>(actor + 0x2b4) = cl_decomp::cl_ptr32_encode(&bands[1]);
    assert(cl_decomp::alg_op_04_seek_band(actor, script) == nullptr);
    const float radius = *reinterpret_cast<float*>(actor + 0x27c);
    assert(radius <= 0.0f && radius >= -20.0f);
    memcpy(pool + 12U, saved_entry, sizeof(saved_entry));
  }
  {
    // 0x004fde11..0x004fde46 divides by span and stores base plus remainder.
    alignas(16) uint8_t actor[0x2000] = {};
    uint8_t script[6] = {0x20, 0, 7, 0, 0, 0};
    assert(cl_decomp::alg_op_20_rand_wait(actor, script) == script + 6);
    assert(*reinterpret_cast<uint32_t*>(actor + 0x28c) == 0);
    script[4] = 1;
    assert(cl_decomp::alg_op_20_rand_wait(actor, script) == nullptr);
    assert(*reinterpret_cast<uint16_t*>(actor + 0x298) == 7);
    assert(*reinterpret_cast<uint32_t*>(actor + 0x29c) == cl_decomp::cl_ptr32_encode(script + 6));
  }
  {
    // 0x004fee37..0x004fee47 divides by the script's unsigned 16-bit span.
    alignas(16) uint8_t actor[0x2000] = {};
    alignas(16) uint8_t target[0x2000] = {};
    uint8_t script[6] = {0x1c, 6, 3, 0, 0, 0};
    uint8_t* pool = reinterpret_cast<uint8_t*>(cl_globals::g_HudSpritePoolB);
    uint8_t saved_entry[8]; memcpy(saved_entry, pool + 12U, sizeof(saved_entry));
    *reinterpret_cast<uint32_t*>(pool + 12U) = 0x101U;
    *reinterpret_cast<uint32_t*>(pool + 16U) = cl_decomp::cl_ptr32_encode(target);
    *reinterpret_cast<uint32_t*>(actor + 0x284) = 0x101U;
    assert(cl_decomp::alg_op_1c_rand_orbit(actor, script) == script + 6);
    assert(actor[0x296] == 0);
    memcpy(pool + 12U, saved_entry, sizeof(saved_entry));
  }
  {
    // 0x0050131a..0x0050132c reads both radius descriptors before comparing distance.
    alignas(16) uint8_t actor[0x2000] = {};
    alignas(16) uint8_t target[0x2000] = {};
    float radius = 2.0f;
    uint8_t script[4] = {0x17, 0, 10, 0};
    uint8_t* pool = reinterpret_cast<uint8_t*>(cl_globals::g_HudSpritePoolB);
    uint8_t saved_entry[8]; memcpy(saved_entry, pool + 12U, sizeof(saved_entry));
    *reinterpret_cast<uint32_t*>(pool + 12U) = 0x101U;
    *reinterpret_cast<uint32_t*>(pool + 16U) = cl_decomp::cl_ptr32_encode(target);
    *reinterpret_cast<uint32_t*>(actor + 0x284) = 0x101U;
    assert(cl_decomp::alg_op_17_18_dist_jump(actor, script) == script + 4);
    *reinterpret_cast<uint32_t*>(target + 0x1e28) = cl_decomp::cl_ptr32_encode(&radius);
    assert(cl_decomp::alg_op_17_18_dist_jump(actor, script) == script + 4);
    *reinterpret_cast<uint32_t*>(actor + 0x1e28) = cl_decomp::cl_ptr32_encode(&radius);
    assert(cl_decomp::alg_op_17_18_dist_jump(actor, script) == nullptr);
    script[0] = 0x18;
    assert(cl_decomp::alg_op_17_18_dist_jump(actor, script) == script + 4);
    // 0x0050133d..0x00501346 treats an unordered x87 comparison as below.
    radius = NAN;
    script[0] = 0x17;
    assert(cl_decomp::alg_op_17_18_dist_jump(actor, script) == nullptr);
    script[0] = 0x18;
    assert(cl_decomp::alg_op_17_18_dist_jump(actor, script) == script + 4);
    memcpy(pool + 12U, saved_entry, sizeof(saved_entry));
  }
  {
    // 0x005004af..0x005004f1 reads signed target HP and divides by signed max HP.
    alignas(16) uint8_t actor[0x2000] = {};
    alignas(16) uint8_t target[0x2000] = {};
    int16_t max_hp = 100;
    uint8_t script[4] = {0x14, 0, 0, 4};
    uint8_t* pool = reinterpret_cast<uint8_t*>(cl_globals::g_HudSpritePoolB);
    uint8_t saved_entry[8]; memcpy(saved_entry, pool + 12U, sizeof(saved_entry));
    *reinterpret_cast<uint32_t*>(pool + 12U) = 0x101U;
    *reinterpret_cast<uint32_t*>(pool + 16U) = cl_decomp::cl_ptr32_encode(target);
    *reinterpret_cast<uint32_t*>(actor + 0x284) = 0x101U;
    *reinterpret_cast<uint32_t*>(target + 0x1e2c) = cl_decomp::cl_ptr32_encode(&max_hp);
    *reinterpret_cast<int16_t*>(target + 0x1e0c) = 50;
    assert(cl_decomp::alg_op_14_tgt_hp_jump(actor, script) == nullptr);
    *reinterpret_cast<int16_t*>(target + 0x1e0c) = -10;
    assert(cl_decomp::alg_op_14_tgt_hp_jump(actor, script) == script + 4);
    *reinterpret_cast<uint32_t*>(target + 0x1e2c) = 0;
    *reinterpret_cast<int16_t*>(target + 0x1e0c) = 1;
    script[2] = script[3] = 0;
    assert(cl_decomp::alg_op_14_tgt_hp_jump(actor, script) == script + 4);
    *reinterpret_cast<uint32_t*>(target + 0x1e2c) = cl_decomp::cl_ptr32_encode(&max_hp);
    max_hp = 0;
    script[2] = script[3] = 0xff;
    assert(cl_decomp::alg_op_14_tgt_hp_jump(actor, script) == script + 4);
    memcpy(pool + 12U, saved_entry, sizeof(saved_entry));
  }
  {
    // 0x005003f2..0x00500428 uses signed HP and signed threshold comparisons.
    alignas(16) uint8_t actor[0x2000] = {};
    int16_t max_hp = 100;
    uint8_t script[4] = {0x13, 0, 0, 4}; // threshold 1024
    *reinterpret_cast<uint32_t*>(actor + 0x1e2c) = cl_decomp::cl_ptr32_encode(&max_hp);
    *reinterpret_cast<int16_t*>(actor + 0x1e0c) = 50;
    assert(cl_decomp::alg_op_13_self_hp_jump(actor, script) == nullptr);
    *reinterpret_cast<int16_t*>(actor + 0x1e0c) = -10;
    assert(cl_decomp::alg_op_13_self_hp_jump(actor, script) == script + 4);
    *reinterpret_cast<uint32_t*>(actor + 0x1e2c) = 0;
    *reinterpret_cast<int16_t*>(actor + 0x1e0c) = 1;
    script[2] = script[3] = 0;
    assert(cl_decomp::alg_op_13_self_hp_jump(actor, script) == script + 4);
    *reinterpret_cast<uint32_t*>(actor + 0x1e2c) = cl_decomp::cl_ptr32_encode(&max_hp);
    max_hp = 0;
    script[2] = 0xff; script[3] = 0xff;
    assert(cl_decomp::alg_op_13_self_hp_jump(actor, script) == script + 4);
  }
  {
    // 0x00501856..0x005018e6 copies the offset origin to three generator vectors.
    alignas(16) uint8_t actor[0x2000] = {};
    alignas(4) uint8_t gen[0x40] = {};
    uint8_t script[8] = {0x4a, 0, 0xfe, 0xff, 3, 0, 4, 0};
    *reinterpret_cast<float*>(actor + 0x750) = 10.0f;
    *reinterpret_cast<float*>(actor + 0x754) = 20.0f;
    *reinterpret_cast<float*>(actor + 0x758) = 30.0f;
    *reinterpret_cast<float*>(actor + 0x75c) = 40.0f;
    assert(cl_decomp::alg_op_4a_move_gen(actor, script) == script + 8);
    *reinterpret_cast<uint32_t*>(actor + 0x288) = cl_decomp::cl_ptr32_encode(gen);
    assert(cl_decomp::alg_op_4a_move_gen(actor, script) == script + 8);
    for (size_t off : {size_t(0), size_t(0x10), size_t(0x30)}) {
      assert(*reinterpret_cast<float*>(gen + off) == 8.0f);
      assert(*reinterpret_cast<float*>(gen + off + 4) == 23.0f);
      assert(*reinterpret_cast<float*>(gen + off + 8) == 34.0f);
      assert(*reinterpret_cast<float*>(gen + off + 12) == 40.0f);
    }
  }
  {
    // 0x0050165b..0x00501666 reads the header for target acquisition.
    alignas(16) uint8_t actor[0x2000] = {};
    uint8_t script[2] = {0x43, 5};
    assert(cl_decomp::alg_op_43_target_ctrl(actor, script) == script + 2);
    script[1] = 4;
    assert(cl_decomp::alg_op_43_target_ctrl(actor, script) == script + 2);
    script[1] = 0;
    actor[0x2bc] = 1;
    assert(cl_decomp::alg_op_43_target_ctrl(actor, script) == script + 2);
    assert(actor[0x2bc] == 0);
  }
  {
    // 0x00501559..0x0050159f updates target counts through descriptor byte 3.
    alignas(16) uint8_t actor[0x2000] = {};
    alignas(16) uint8_t old_target[0x2000] = {};
    uint8_t desc[8] = {};
    uint8_t script[2] = {0x43, 2};
    uint8_t* pool = reinterpret_cast<uint8_t*>(cl_globals::g_HudSpritePoolB);
    uint8_t saved_entry[8]; memcpy(saved_entry, pool + 12U, sizeof(saved_entry));
    uint8_t* player = reinterpret_cast<uint8_t*>(cl_globals::g_Player0Buf);
    uint32_t player_id; memcpy(&player_id, player, sizeof(player_id));
    const uint8_t player_count = player[0x2bb];
    *reinterpret_cast<uint32_t*>(pool + 12U) = 0x101U;
    *reinterpret_cast<uint32_t*>(pool + 16U) = cl_decomp::cl_ptr32_encode(old_target);
    *reinterpret_cast<uint32_t*>(player) = 0x202U;
    *reinterpret_cast<uint32_t*>(actor + 0x284) = 0x101U;
    old_target[0x2bb] = 4;
    player[0x2bb] = 7;
    assert(cl_decomp::alg_op_43_target_ctrl(actor, script) == script + 2);
    assert(old_target[0x2bb] == 4 && player[0x2bb] == 7);
    assert(*reinterpret_cast<uint32_t*>(actor + 0x284) == 0x202U);
    desc[3] = 1;
    *reinterpret_cast<uint32_t*>(actor + 0x1dc8) = cl_decomp::cl_ptr32_encode(desc);
    *reinterpret_cast<uint32_t*>(actor + 0x284) = 0x101U;
    assert(cl_decomp::alg_op_43_target_ctrl(actor, script) == script + 2);
    assert(old_target[0x2bb] == 3 && player[0x2bb] == 8);
    memcpy(pool + 12U, saved_entry, sizeof(saved_entry));
    memcpy(player, &player_id, sizeof(player_id));
    player[0x2bb] = player_count;
  }
  {
    // 0x004ff5e1..0x004ff678 consumes RNG before division and reads desc+5.
    alignas(16) uint8_t actor[0x2000] = {};
    alignas(4) uint8_t desc[8] = {};
    uint8_t script[12] = {0x42, 3, 0, 0, 1, 0, 1, 0, 1, 0, 0, 0};
    cl_globals::g_PrngSeed = 1U;
    assert(cl_decomp::alg_op_42_timed_orbit(actor, script) == script + 12);
    assert(cl_globals::g_PrngSeed == 0x10dceU);
    script[2] = 1;
    assert(cl_decomp::alg_op_42_timed_orbit(actor, script) == script + 12);
    *reinterpret_cast<uint32_t*>(actor + 0x1dc8) = cl_decomp::cl_ptr32_encode(desc);
    desc[5] = 12;
    *reinterpret_cast<uint16_t*>(actor + 0x1e02) = 31;
    actor[0x2d0] = 1;
    assert(cl_decomp::alg_op_42_timed_orbit(actor, script) == nullptr);
    assert(*reinterpret_cast<float*>(actor + 0x27c) == 12.0f);
    assert(actor[0x2b9] == 3);
  }
  {
    // 0x00500020..0x00500025 branches on x87 C0 for unordered as well as below.
    alignas(16) uint8_t actor[0x2000] = {};
    alignas(16) uint8_t cells[48 * 0xa0] = {};
    const uint32_t resume = cl_decomp::cl_ptr32_encode(reinterpret_cast<void*>(&cl_decomp::CL_Alg_CbWait));
    *reinterpret_cast<uint32_t*>(actor + 0x18) = cl_decomp::cl_ptr32_encode(cells + 20 * 0xa0);
    *reinterpret_cast<uint32_t*>(actor + 0x290) = resume;
    *reinterpret_cast<float*>(actor + 0x27c) = NAN;
    cl_decomp::CL_Alg_CbPatrolScan(actor);
    assert(*reinterpret_cast<uint16_t*>(actor + 0x1e5c) == 0xffffU);
    assert(*reinterpret_cast<uint32_t*>(actor + 0x28c) == resume);
  }
  {
    // 0x004fe77f..0x004fe78c and 0x004fe7de..0x004fe803 test x87 C0.
    alignas(16) uint8_t actor[0x2000] = {};
    alignas(16) uint8_t target[0x2000] = {};
    float radius = 0.0f;
    uint8_t* pool = reinterpret_cast<uint8_t*>(cl_globals::g_HudSpritePoolB);
    uint8_t saved_entry[8]; memcpy(saved_entry, pool + 12U, sizeof(saved_entry));
    *reinterpret_cast<uint32_t*>(pool + 12U) = 0x101U;
    *reinterpret_cast<uint32_t*>(pool + 16U) = cl_decomp::cl_ptr32_encode(target);
    *reinterpret_cast<uint32_t*>(actor + 0x284) = 0x101U;
    *reinterpret_cast<uint32_t*>(actor + 0x1e28) = cl_decomp::cl_ptr32_encode(&radius);
    *reinterpret_cast<uint32_t*>(target + 0x1e28) = cl_decomp::cl_ptr32_encode(&radius);
    const uint32_t resume = cl_decomp::cl_ptr32_encode(reinterpret_cast<void*>(&cl_decomp::CL_Alg_CbWait));
    *reinterpret_cast<uint32_t*>(actor + 0x290) = resume;
    *reinterpret_cast<float*>(actor + 0x750) = NAN;
    *reinterpret_cast<float*>(actor + 0x280) = 100.0f;
    *reinterpret_cast<float*>(actor + 0x27c) = NAN;
    cl_decomp::CL_Alg_CbSeekTarget(actor);
    assert(*reinterpret_cast<float*>(actor + 0x274) == 0.01f);
    assert(*reinterpret_cast<uint16_t*>(actor + 0x1e5c) == 0xffffU);
    assert(*reinterpret_cast<uint32_t*>(actor + 0x28c) == resume);
    // 0x004fe753..0x004fe755 requires both radius pointers; recover without stalling.
    *reinterpret_cast<uint32_t*>(actor + 0x1e28) = 0;
    *reinterpret_cast<uint32_t*>(target + 0x1e28) = 0;
    *reinterpret_cast<float*>(actor + 0x750) = 10.0f;
    *reinterpret_cast<float*>(actor + 0x27c) = 0.0f;
    cl_decomp::CL_Alg_CbSeekTarget(actor);
    assert(cl_decomp::g_seek_target_radius_logs == 2U);
    cl_decomp::CL_Alg_CbSeekTarget(actor);
    assert(cl_decomp::g_seek_target_radius_logs == 2U);
    assert(*reinterpret_cast<float*>(actor + 0x274) == 10.0f);
    assert(*reinterpret_cast<uint16_t*>(actor + 0x1e5c) == 0U);
    memcpy(pool + 12U, saved_entry, sizeof(saved_entry));
  }
  {
    // 0x004ff190..0x004ff1b8 tests x87 C0 for clamp and arrival.
    alignas(16) uint8_t actor[0x2000] = {};
    const uint32_t resume = cl_decomp::cl_ptr32_encode(reinterpret_cast<void*>(&cl_decomp::CL_Alg_CbWait));
    *reinterpret_cast<uint32_t*>(actor + 0x290) = resume;
    *reinterpret_cast<float*>(actor + 0x750) = NAN;
    *reinterpret_cast<float*>(actor + 0x27c) = 1.0f;
    cl_decomp::CL_Alg_CbSeekPos(actor);
    assert(*reinterpret_cast<float*>(actor + 0x274) == 0.01f);
    assert(*reinterpret_cast<uint32_t*>(actor + 0x28c) == resume);
    *reinterpret_cast<float*>(actor + 0x750) = 1.0f;
    *reinterpret_cast<float*>(actor + 0x27c) = NAN;
    *reinterpret_cast<uint32_t*>(actor + 0x28c) = 0;
    cl_decomp::CL_Alg_CbSeekPos(actor);
    assert(*reinterpret_cast<uint32_t*>(actor + 0x28c) == resume);
  }
  {
    // 0x004ff4c5..0x004ff58a tests x87 C0 in 3D seek comparisons.
    alignas(16) uint8_t actor[0x2000] = {};
    const uint32_t resume = cl_decomp::cl_ptr32_encode(reinterpret_cast<void*>(&cl_decomp::CL_Alg_CbWait));
    *reinterpret_cast<uint32_t*>(actor + 0x290) = resume;
    *reinterpret_cast<float*>(actor + 0x750) = NAN;
    cl_decomp::CL_Alg_CbSeekPos3D(actor);
    assert(*reinterpret_cast<uint16_t*>(actor + 0x1e5c) == 0xffffU);
    assert(*reinterpret_cast<uint32_t*>(actor + 0x28c) == resume);
    *reinterpret_cast<float*>(actor + 0x750) = 4.0f;
    *reinterpret_cast<float*>(actor + 0x754) = NAN;
    *reinterpret_cast<float*>(actor + 0x27c) = 1.0f;
    *reinterpret_cast<uint16_t*>(actor + 0x1e68) = 7;
    cl_decomp::CL_Alg_CbSeekPos3D(actor);
    assert(*reinterpret_cast<uint16_t*>(actor + 0x1e68) == 0);
    *reinterpret_cast<uint32_t*>(actor + 0x290) = 0;
    *reinterpret_cast<float*>(actor + 0x27c) = NAN;
    cl_decomp::CL_Alg_CbSeekPos3D(actor);
    assert(*reinterpret_cast<uint16_t*>(actor + 0x1e5c) == 0xffffU);
    assert(*reinterpret_cast<uint32_t*>(actor + 0x28c) == 0);
  }
  {
    // 0x004ff7d1..0x004ff7d6 tests x87 C0, including unordered distances.
    alignas(16) uint8_t actor[0x2000] = {};
    alignas(16) uint8_t target[0x2000] = {};
    uint8_t* pool = reinterpret_cast<uint8_t*>(cl_globals::g_HudSpritePoolB);
    uint8_t saved_entry[8]; memcpy(saved_entry, pool + 12U, sizeof(saved_entry));
    *reinterpret_cast<uint32_t*>(pool + 12U) = 0x101U;
    *reinterpret_cast<uint32_t*>(pool + 16U) = cl_decomp::cl_ptr32_encode(target);
    *reinterpret_cast<uint32_t*>(actor + 0x284) = 0x101U;
    *reinterpret_cast<int16_t*>(actor + 0x298) = 2;
    *reinterpret_cast<float*>(actor + 0x27c) = NAN;
    const uint32_t resume = cl_decomp::cl_ptr32_encode(reinterpret_cast<void*>(&cl_decomp::CL_Alg_CbWait));
    *reinterpret_cast<uint32_t*>(actor + 0x290) = resume;
    cl_decomp::CL_Alg_CbStrafePoint(actor);
    assert(*reinterpret_cast<uint16_t*>(actor + 0x1e5c) == 0xffffU);
    assert(*reinterpret_cast<uint32_t*>(actor + 0x28c) == resume);
    memcpy(pool + 12U, saved_entry, sizeof(saved_entry));
  }
  {
    // 0x004ffa45..0x004ffa54 reads script byte 10 when the orbit expires.
    alignas(16) uint8_t actor[0x2000] = {};
    uint8_t script[12] = {};
    *reinterpret_cast<uint32_t*>(actor + 0x2a4) = cl_decomp::cl_ptr32_encode(script);
    const unsigned before = cl_decomp::g_missing_orbit_script_logs;
    cl_decomp::CL_Alg_CbStrafePoint(actor);
    assert(cl_decomp::g_missing_orbit_script_logs == before);
    const uint32_t wait = *reinterpret_cast<uint32_t*>(actor + 0x28c);
    assert(wait != 0U);
    *reinterpret_cast<uint16_t*>(actor + 0x298) = 0;
    *reinterpret_cast<uint32_t*>(actor + 0x2a4) = 0;
    cl_decomp::CL_Alg_CbStrafePoint(actor);
    assert(*reinterpret_cast<uint32_t*>(actor + 0x28c) == wait);
    assert(cl_decomp::g_missing_orbit_script_logs == before + 1);
    *reinterpret_cast<uint16_t*>(actor + 0x298) = 0;
    cl_decomp::CL_Alg_CbStrafePoint(actor);
    assert(cl_decomp::g_missing_orbit_script_logs == before + 1);
  }
  {
    // 0x004fe5af..0x004fe5db reads script byte 4 and picks the next state.
    alignas(16) uint8_t actor[0x2000] = {};
    uint8_t script[6] = {};
    actor[0x1df7] = 1;
    *reinterpret_cast<uint32_t*>(actor + 0x2a4) = cl_decomp::cl_ptr32_encode(script);
    const unsigned before = cl_decomp::g_missing_turn_script_logs;
    cl_decomp::CL_Alg_CbWaitTurnTimeout(actor);
    const uint32_t wait = *reinterpret_cast<uint32_t*>(actor + 0x28c);
    assert(wait != 0U && cl_decomp::g_missing_turn_script_logs == before);
    *reinterpret_cast<uint16_t*>(actor + 0x298) = 0;
    *reinterpret_cast<uint32_t*>(actor + 0x2a4) = 0;
    cl_decomp::CL_Alg_CbWaitTurnTimeout(actor);
    assert(*reinterpret_cast<uint32_t*>(actor + 0x28c) == wait);
    assert(cl_decomp::g_missing_turn_script_logs == before + 1);
    *reinterpret_cast<uint16_t*>(actor + 0x298) = 0;
    cl_decomp::CL_Alg_CbWaitTurnTimeout(actor);
    assert(cl_decomp::g_missing_turn_script_logs == before + 1);
  }
  {
    // 0x004fdfc7..0x004fdfe6 assigns the target and uses descriptor byte 3.
    alignas(16) uint8_t actor[0x2000] = {};
    alignas(16) uint8_t candidate[0x2000] = {};
    alignas(16) uint8_t cells[48 * 0xa0] = {};
    uint8_t desc[8] = {};
    uint8_t* cell = cells + 20 * 0xa0;
    actor[0x1df0] = reinterpret_cast<uint8_t*>(cl_globals::g_MenuSlotData)[0x00ad61c3U - 0x00ad2a38U];
    *reinterpret_cast<uint32_t*>(actor + 0x18) = cl_decomp::cl_ptr32_encode(cell);
    *reinterpret_cast<uint32_t*>(cell + 0x64) = cl_decomp::cl_ptr32_encode(candidate);
    *reinterpret_cast<int16_t*>(candidate + 0x1e0c) = 1;
    *reinterpret_cast<float*>(candidate + 0x750) = 10.0f;
    *reinterpret_cast<float*>(actor + 0x2a8) = 100.0f;
    *reinterpret_cast<float*>(actor + 0x274) = 100.0f;
    *reinterpret_cast<uint32_t*>(candidate) = 0x1234U;
    const uint32_t resume = cl_decomp::cl_ptr32_encode(reinterpret_cast<void*>(&cl_decomp::CL_Alg_CbWait));
    *reinterpret_cast<uint32_t*>(actor + 0x290) = resume;
    desc[3] = 1;
    *reinterpret_cast<uint32_t*>(actor + 0x1dc8) = cl_decomp::cl_ptr32_encode(desc);
    cl_decomp::CL_Alg_CbWatchTarget(actor);
    assert(candidate[0x2bb] == 1 && *reinterpret_cast<uint32_t*>(actor + 0x284) == 0x1234U);
    *reinterpret_cast<uint32_t*>(actor + 0x284) = 0;
    *reinterpret_cast<uint32_t*>(actor + 0x1dc8) = 0;
    const unsigned before = cl_decomp::g_missing_watch_desc_logs;
    cl_decomp::CL_Alg_CbWatchTarget(actor);
    assert(candidate[0x2bb] == 1 && *reinterpret_cast<uint32_t*>(actor + 0x284) == 0x1234U);
    assert(*reinterpret_cast<uint32_t*>(actor + 0x28c) == resume);
    assert(cl_decomp::g_missing_watch_desc_logs == before + 1);
  }
  {
    // 0x004ffe0e..0x004ffe14 reads the saved script; a missing port script
    // logs and resumes the regular callback at 0x004ffe39.
    alignas(16) uint8_t actor[0x2000] = {};
    uint8_t script[4] = {0x15, 0, 1, 0};
    const uint32_t resume = cl_decomp::cl_ptr32_encode(reinterpret_cast<void*>(&cl_decomp::CL_Alg_CbWait));
    *reinterpret_cast<uint32_t*>(actor + 0x290) = resume;
    *reinterpret_cast<uint32_t*>(actor + 0x2a4) = cl_decomp::cl_ptr32_encode(script);
    const unsigned before = cl_decomp::g_missing_chain_script_logs;
    cl_decomp::CL_Alg_CbWaitSpChain(actor);
    assert(*reinterpret_cast<uint32_t*>(actor + 0x28c) == resume);
    assert(cl_decomp::g_missing_chain_script_logs == before);
    *reinterpret_cast<uint32_t*>(actor + 0x28c) = 0;
    *reinterpret_cast<uint32_t*>(actor + 0x2a4) = 0;
    cl_decomp::CL_Alg_CbWaitSpChain(actor);
    assert(*reinterpret_cast<uint32_t*>(actor + 0x28c) == resume);
    assert(cl_decomp::g_missing_chain_script_logs == before + 1);
    cl_decomp::CL_Alg_CbWaitSpChain(actor);
    assert(cl_decomp::g_missing_chain_script_logs == before + 1);
  }
  {
    // 0x004fe092..0x004fe0bc reads the saved script and consumes a signal.
    alignas(16) uint8_t actor[0x2000] = {};
    uint8_t script[8] = {0x3b, 0, 0, 0, 0, 0, 0, 0};
    const uint32_t resume = cl_decomp::cl_ptr32_encode(reinterpret_cast<void*>(&cl_decomp::CL_Alg_CbWait));
    *reinterpret_cast<uint32_t*>(actor + 0x290) = resume;
    *reinterpret_cast<uint32_t*>(actor + 0x2a4) = cl_decomp::cl_ptr32_encode(script);
    actor[0x2c5] = 1;
    cl_decomp::CL_Alg_CbWaitSignal(actor);
    assert(actor[0x2c5] == 0 && *reinterpret_cast<uint32_t*>(actor + 0x28c) == 0);
    *reinterpret_cast<uint32_t*>(actor + 0x2a4) = 0;
    cl_decomp::CL_Alg_CbWaitSignal(actor);
    assert(*reinterpret_cast<uint32_t*>(actor + 0x28c) == resume);
  }
  {
    // 0x004fe2b3..0x004fe2c5 continues past empty generator slots.
    alignas(16) uint8_t actor[0x2000] = {};
    alignas(4) uint8_t gen[0x100] = {};
    alignas(16) uint8_t member[0x300] = {};
    uint8_t script[4] = {0x3a, 0xff, 7, 0};
    assert(cl_decomp::alg_op_3a_send_signal(actor, script) == script + 4);
    *reinterpret_cast<uint32_t*>(actor + 0x288) = cl_decomp::cl_ptr32_encode(gen);
    *reinterpret_cast<uint32_t*>(gen + 0x98) = cl_decomp::cl_ptr32_encode(member);
    gen[0xac] = 1;
    assert(cl_decomp::alg_op_3a_send_signal(actor, script) == script + 4);
    assert(member[0x2c5] == 7);
    // Incomplete port data: count exceeds populated slots; stop before +0xac.
    gen[0xac] = 2;
    script[2] = 8;
    assert(cl_decomp::alg_op_3a_send_signal(actor, script) == script + 4);
    assert(member[0x2c5] == 8);
    script[1] = 16;
    script[2] = 9;
    assert(cl_decomp::alg_op_3a_send_signal(actor, script) == script + 4);
    assert(member[0x2c5] == 9);
  }
  {
    // 0x00501058..0x005010a8 checks a generator only for selectors 0..3.
    alignas(16) uint8_t actor[0x2000] = {};
    alignas(4) uint8_t gen[0x460] = {};
    uint8_t script[4] = {0x38, 0, 5, 0};
    for (uint8_t selector = 0; selector < 5; ++selector) {
      script[1] = selector;
      assert(cl_decomp::alg_op_38_gen_check(actor, script) == script + 4);
    }
    *reinterpret_cast<uint32_t*>(actor + 0x288) = cl_decomp::cl_ptr32_encode(gen);
    gen[0xac] = 5;
    script[1] = 0;
    assert(cl_decomp::alg_op_38_gen_check(actor, script) == nullptr);
    gen[0xac] = 6;
    assert(cl_decomp::alg_op_38_gen_check(actor, script) == script + 4);
    script[1] = 2;
    *reinterpret_cast<uint32_t*>(gen + 0x58 + 5 * 4) = 1;
    assert(cl_decomp::alg_op_38_gen_check(actor, script) == nullptr);
    script[1] = 3;
    assert(cl_decomp::alg_op_38_gen_check(actor, script) == script + 4);
  }
  {
    // 0x004fd9e5 and 0x004fd9ec..0x004fda0f dereference these inputs.
    alignas(16) uint8_t actor[0x2000] = {};
    uint8_t hdr[0x200] = {};
    float radius = 1.0f;
    uint8_t desc[8] = {};
    uint8_t* player = reinterpret_cast<uint8_t*>(cl_globals::g_Player0Buf);
    const uint32_t saved_radius = *reinterpret_cast<uint32_t*>(player + 0x1e28);
    actor[0x2bc] = 1;
    *reinterpret_cast<uint32_t*>(actor + 0x28c) = cl_decomp::cl_ptr32_encode(reinterpret_cast<void*>(&cl_decomp::CL_Alg_CbPickNext));
    *reinterpret_cast<uint16_t*>(actor + 0x298) = 1;
    cl_decomp::CL_Alg_CbPickNext(actor);
    assert(*reinterpret_cast<uint16_t*>(actor + 0x298) == 0);
    hdr[0x2c] = 1;
    *reinterpret_cast<uint32_t*>(actor + 0x2b4) = cl_decomp::cl_ptr32_encode(hdr);
    *reinterpret_cast<uint32_t*>(actor + 0x28c) = cl_decomp::cl_ptr32_encode(reinterpret_cast<void*>(&cl_decomp::CL_Alg_CbPickNext));
    *reinterpret_cast<uint16_t*>(actor + 0x298) = 1;
    // 0x004fdad4..0x004fdae6 require both radius descriptors.
    *reinterpret_cast<uint32_t*>(player + 0x1e28) = cl_decomp::cl_ptr32_encode(&radius);
    cl_decomp::CL_Alg_CbPickNext(actor);
    assert(*reinterpret_cast<uint16_t*>(actor + 0x298) == 0);
    *reinterpret_cast<uint16_t*>(actor + 0x298) = 1;
    *reinterpret_cast<uint32_t*>(actor + 0x28c) = cl_decomp::cl_ptr32_encode(reinterpret_cast<void*>(&cl_decomp::CL_Alg_CbPickNext));
    *reinterpret_cast<uint32_t*>(actor + 0x1e28) = cl_decomp::cl_ptr32_encode(&radius);
    *reinterpret_cast<uint32_t*>(actor + 0x1dc8) = cl_decomp::cl_ptr32_encode(desc);
    *reinterpret_cast<uint32_t*>(player + 0x1e28) = 0;
    cl_decomp::CL_Alg_CbPickNext(actor);
    assert(*reinterpret_cast<uint16_t*>(actor + 0x298) == 0);
    *reinterpret_cast<uint16_t*>(actor + 0x298) = 1;
    *reinterpret_cast<uint32_t*>(player + 0x1e28) = cl_decomp::cl_ptr32_encode(&radius);
    // 0x004fdb27..0x004fdb49 reads the target-count descriptor; a missing
    // port descriptor must log and still advance instead of recursing.
    *reinterpret_cast<uint32_t*>(actor + 0x284) = 0;
    *reinterpret_cast<uint32_t*>(actor + 0x1dc8) = 0;
    *reinterpret_cast<uint16_t*>(actor + 0x298) = 1;
    *reinterpret_cast<uint32_t*>(actor + 0x28c) = cl_decomp::cl_ptr32_encode(reinterpret_cast<void*>(&cl_decomp::CL_Alg_CbPickNext));
    cl_decomp::CL_Alg_CbPickNext(actor);
    assert(*reinterpret_cast<uint16_t*>(actor + 0x298) == 0);
    assert(*reinterpret_cast<uint32_t*>(actor + 0x284) == *reinterpret_cast<uint32_t*>(player));
    *reinterpret_cast<uint32_t*>(actor + 0x1dc8) = cl_decomp::cl_ptr32_encode(desc);
    *reinterpret_cast<uint32_t*>(actor + 0x28c) = cl_decomp::cl_ptr32_encode(reinterpret_cast<void*>(&cl_decomp::CL_Alg_CbWait));
    cl_decomp::CL_Alg_CbPickNext(actor);
    // 0x004fda3c continues selection after the port-only missing-generator guard.
    assert(*reinterpret_cast<uint16_t*>(actor + 0x298) == 0);
    *reinterpret_cast<uint32_t*>(player + 0x1e28) = saved_radius;
  }
  {
    // 0x004fdc89..0x004fdc99 sign-extends the personality for the probability read.
    alignas(16) uint8_t actor[0x2000] = {};
    alignas(16) uint8_t hdr_storage[0x2400] = {};
    uint8_t* hdr = hdr_storage + 0x100;
    uint8_t p00[0x400] = {};
    uint8_t desc[8] = {};
    float radius = 1.0f;
    uint8_t* player = reinterpret_cast<uint8_t*>(cl_globals::g_Player0Buf);
    uint8_t* menu = reinterpret_cast<uint8_t*>(cl_globals::g_MenuSlotData);
    uint8_t* mission = reinterpret_cast<uint8_t*>(cl_globals::g_MissionConfigWork);
    const uint32_t old_p00 = *reinterpret_cast<uint32_t*>(menu + 0x00ad62b8U - 0x00ad2a38U);
    const uint32_t old_radius = *reinterpret_cast<uint32_t*>(player + 0x1e28);
    const uint8_t old_f6 = player[0x1df6], old_f7 = player[0x1df7];
    const uint8_t old_diff = mission[0x00ad9b39U - 0x00ad9b30U];
    *reinterpret_cast<uint32_t*>(menu + 0x00ad62b8U - 0x00ad2a38U) = cl_decomp::cl_ptr32_encode(p00);
    mission[0x00ad9b39U - 0x00ad9b30U] = 0;
    *reinterpret_cast<uint32_t*>(player + 0x1e28) = cl_decomp::cl_ptr32_encode(&radius);
    player[0x1df6] = player[0x1df7] = 0;
    *reinterpret_cast<uint32_t*>(actor + 0x2b4) = cl_decomp::cl_ptr32_encode(hdr);
    *reinterpret_cast<uint32_t*>(actor + 0x1e28) = cl_decomp::cl_ptr32_encode(&radius);
    *reinterpret_cast<uint32_t*>(actor + 0x1dc8) = cl_decomp::cl_ptr32_encode(desc);
    actor[0x2bc] = 1;
    for (unsigned band = 0; band < 4; ++band) {
      hdr[0x40 + band * 8] = 7;
      hdr[0x140 + band * 8] = 8;
    }
    for (int personality : {8, -1}) {
      actor[0x295] = static_cast<uint8_t>(personality);
      actor[0x29b] = 0;
      *reinterpret_cast<uint32_t*>(actor + 0x284) = 0;
      *reinterpret_cast<uint16_t*>(hdr + 0x10 + personality * 2) = 0xffff;
      cl_decomp::CL_Alg_CbPickNext(actor);
      assert(actor[0x29b] == 7);
    }
    // 0x004fdca4..0x004fdcb5 uses a linear byte index, even across table rows.
    actor[0x295] = 0;
    *reinterpret_cast<uint16_t*>(hdr + 0x10) = 0xffff;
    for (unsigned band = 0; band < 4; ++band) {
      hdr[0x60 + band * 8] = 9;      // rx = 1, index 18
      hdr[0x2020 + band * 8] = 10;   // rx = 255, index 72
    }
    for (unsigned i = 0; i < 2; ++i) {
      player[0x1df6] = i == 0 ? 0 : 4;
      player[0x1df7] = i == 0 ? 18 : 0;
      actor[0x29b] = 0;
      *reinterpret_cast<uint32_t*>(actor + 0x284) = 0;
      cl_decomp::CL_Alg_CbPickNext(actor);
      assert(actor[0x29b] == (i == 0 ? 9 : 10));
    }
    *reinterpret_cast<uint32_t*>(menu + 0x00ad62b8U - 0x00ad2a38U) = old_p00;
    *reinterpret_cast<uint32_t*>(player + 0x1e28) = old_radius;
    player[0x1df6] = old_f6; player[0x1df7] = old_f7;
    mission[0x00ad9b39U - 0x00ad9b30U] = old_diff;
  }
  {
    // 0x004fe455..0x004fe45a treats unordered yaw tolerance as within range.
    alignas(16) uint8_t actor[0x2000] = {};
    uint8_t script[2] = {0x1f, 4};
    *reinterpret_cast<float*>(actor + 0x270) = NAN;
    assert(cl_decomp::alg_op_1f_home_anchor(actor, script) == script + 2);
    assert(*reinterpret_cast<uint32_t*>(actor + 0x28c) == 0);
  }
  {
    // 0x004ffb61..0x004ffb6f dereferences the descriptor only when seeking home.
    alignas(16) uint8_t actor[0x2000] = {};
    uint8_t desc[8] = {};
    uint8_t script[2] = {0x1f, 0};
    *reinterpret_cast<float*>(actor + 0x264) = 100.0f;
    // Missing port descriptor must still install the home-seek callback.
    assert(cl_decomp::alg_op_1f_home_anchor(actor, script) == nullptr);
    assert(*reinterpret_cast<uint32_t*>(actor + 0x28c) == cl_decomp::cl_ptr32_encode(reinterpret_cast<void*>(&cl_decomp::CL_Alg_CbSeekPos)));
    assert(*reinterpret_cast<float*>(actor + 0x254) == 100.0f);
    assert(*reinterpret_cast<float*>(actor + 0x27c) == 1.0f);
    assert(*reinterpret_cast<uint32_t*>(actor + 0x29c) == cl_decomp::cl_ptr32_encode(script + 2));
    *reinterpret_cast<uint32_t*>(actor + 0x290) = cl_decomp::cl_ptr32_encode(reinterpret_cast<void*>(&cl_decomp::CL_Alg_CbWait));
    *reinterpret_cast<float*>(actor + 0x750) = 100.0f;
    cl_decomp::CL_Alg_CbSeekPos(actor);
    assert(*reinterpret_cast<uint32_t*>(actor + 0x28c) == *reinterpret_cast<uint32_t*>(actor + 0x290));
    *reinterpret_cast<float*>(actor + 0x750) = 0.0f;
    *reinterpret_cast<uint32_t*>(actor + 0x28c) = 0;
    desc[5] = 17;
    *reinterpret_cast<uint32_t*>(actor + 0x1dc8) = cl_decomp::cl_ptr32_encode(desc);
    // 0x004ffbf6..0x004ffbfb treats unordered distance as below the limit.
    *reinterpret_cast<float*>(actor + 0x264) = NAN;
    assert(cl_decomp::alg_op_1f_home_anchor(actor, script) == script + 2);
    assert(*reinterpret_cast<uint32_t*>(actor + 0x28c) == 0);
    *reinterpret_cast<float*>(actor + 0x264) = 100.0f;
    assert(cl_decomp::alg_op_1f_home_anchor(actor, script) == nullptr);
    assert(*reinterpret_cast<float*>(actor + 0x27c) == 17.0f);
    assert(*reinterpret_cast<uint32_t*>(actor + 0x29c) == cl_decomp::cl_ptr32_encode(script + 2));
  }
  {
    // 0x004ff3eb..0x004ff43e reads descriptor byte 5 before installing the callback.
    alignas(16) uint8_t actor[0x2000] = {};
    uint8_t desc[8] = {};
    uint8_t script[8] = {0x2b, 3, 1, 0, 2, 0, 3, 0};
    // Missing port data must not skip the move; preserve the existing radius.
    *reinterpret_cast<float*>(actor + 0x27c) = 0.5f;
    assert(cl_decomp::alg_op_2b_seek_world_pos(actor, script) == nullptr);
    assert(*reinterpret_cast<float*>(actor + 0x27c) == 0.5f);
    assert(*reinterpret_cast<uint32_t*>(actor + 0x28c) == cl_decomp::cl_ptr32_encode(reinterpret_cast<void*>(&cl_decomp::CL_Alg_CbSeekPos3D)));
    assert(*reinterpret_cast<uint32_t*>(actor + 0x29c) == cl_decomp::cl_ptr32_encode(script + 8));
    desc[5] = 17;
    *reinterpret_cast<uint32_t*>(actor + 0x1dc8) = cl_decomp::cl_ptr32_encode(desc);
    assert(cl_decomp::alg_op_2b_seek_world_pos(actor, script) == nullptr);
    assert(*reinterpret_cast<float*>(actor + 0x27c) == 17.0f);
    assert(*reinterpret_cast<uint32_t*>(actor + 0x29c) == cl_decomp::cl_ptr32_encode(script + 8));
  }
  {
    // 0x004fe2f5..0x004fe320 uses signed HP division before setting the group.
    alignas(16) uint8_t actor[0x2000] = {};
    alignas(4) uint8_t alg[16] = {};
    alignas(4) uint8_t groups[0x2c0] = {};
    int16_t max_hp = 100;
    uint8_t script[4] = {0x2e, 1, 0, 4};
    *reinterpret_cast<uint32_t*>(alg + 0x0c) = cl_decomp::cl_ptr32_encode(groups);
    *reinterpret_cast<uint32_t*>(actor + 0x2b0) = cl_decomp::cl_ptr32_encode(alg);
    *reinterpret_cast<uint32_t*>(actor + 0x1e2c) = cl_decomp::cl_ptr32_encode(&max_hp);
    *reinterpret_cast<int16_t*>(actor + 0x1e0c) = -10;
    assert(cl_decomp::alg_op_2e_hp_group(actor, script) == script + 4);
    assert(actor[0x2bd] == 0);
    *reinterpret_cast<int16_t*>(actor + 0x1e0c) = 50;
    assert(cl_decomp::alg_op_2e_hp_group(actor, script) == script + 4);
    assert(actor[0x2bd] == 1);
    actor[0x2bd] = 0;
    *reinterpret_cast<uint32_t*>(actor + 0x1e2c) = 0;
    assert(cl_decomp::alg_op_2e_hp_group(actor, script) == script + 4);
    assert(actor[0x2bd] == 0);
    max_hp = 0;
    *reinterpret_cast<uint32_t*>(actor + 0x1e2c) = cl_decomp::cl_ptr32_encode(&max_hp);
    assert(cl_decomp::alg_op_2e_hp_group(actor, script) == script + 4);
    assert(actor[0x2bd] == 0);
  }
  {
    // 0x0050075d reads the health descriptor directly; normal HP selects phase 4.
    alignas(16) uint8_t actor[0x2000] = {};
    alignas(4) int16_t health_desc = 99;
    uint8_t script[12] = {0x35};
    *reinterpret_cast<uint32_t*>(actor + 0x1e2c) = cl_decomp::cl_ptr32_encode(&health_desc);
    *reinterpret_cast<int16_t*>(actor + 0x1e0c) = 50;
    assert(cl_decomp::alg_op_35_hp_phase(actor, script) == script + 12);
    assert(actor[0x2c3] == 4);
    *reinterpret_cast<uint32_t*>(actor + 0x1e2c) = 0;
    assert(cl_decomp::alg_op_35_hp_phase(actor, script) == script + 12);
    assert(actor[0x2c3] == 4);
    health_desc = -1;
    *reinterpret_cast<uint32_t*>(actor + 0x1e2c) = cl_decomp::cl_ptr32_encode(&health_desc);
    assert(cl_decomp::alg_op_35_hp_phase(actor, script) == script + 12);
    assert(actor[0x2c3] == 4);
  }
  {
    // 0x005019c0..0x005019dd keeps dispatching until an opcode returns null.
    alignas(16) uint8_t actor[0x300] = {};
    uint8_t script[257 * 2 + 4] = {};
    script[257 * 2] = 2U; // wait, following 257 two-byte NOPs
    script[257 * 2 + 2] = 42U;
    *reinterpret_cast<uint32_t*>(actor + 0x29cU) = cl_decomp::cl_ptr32_encode(script);
    cl_decomp::CL_Alg_RunVm(actor);
    assert(*reinterpret_cast<const uint16_t*>(actor + 0x298U) == 42U);
    assert(cl_decomp::cl_ptr32_decode<uint8_t>(*reinterpret_cast<const uint32_t*>(actor + 0x29cU)) == script + sizeof(script));
  }
  {
    // 0x0047fbae..0x0047fbe2 dispatches on the low byte of the shifted angle.
    alignas(16) uint8_t actor[0x2000] = {};
    const uint32_t saved_jump = cl_globals::g_GameConfig[1];
    const uint32_t saved_lock = cl_globals::g_GameConfig[3];
    cl_globals::g_GameConfig[1] = 1U;
    cl_globals::g_GameConfig[3] = 2U;
    *reinterpret_cast<int16_t*>(actor + 0x1e5cU) = 8192;
    *reinterpret_cast<uint32_t*>(actor + 0x1e6cU) = 0x1002U;
    *reinterpret_cast<uint32_t*>(actor + 0x1e74U) = 1U;
    assert(cl_decomp::CL_Player_CheckDirPad(actor) == 1U);
    assert(*reinterpret_cast<uint16_t*>(actor + 0x1e0U) == 1U);
    alignas(4) uint8_t desc[0x60] = {};
    uint32_t entries[9] = {};
    const auto no_op_entry = +[](void*) {};
    entries[8] = cl_decomp::cl_ptr32_encode(reinterpret_cast<const void*>(no_op_entry));
    *reinterpret_cast<uint32_t*>(desc + 0x58U) = cl_decomp::cl_ptr32_encode(entries);
    *reinterpret_cast<uint32_t*>(actor + 0x1dc8U) = cl_decomp::cl_ptr32_encode(desc);
    assert(cl_decomp::CL_Player_CheckQuickTurn(actor) == 1U);
    assert(actor[0x1df7U] == 8U && actor[0x1e1cU] == 1U);
    cl_globals::g_GameConfig[1] = saved_jump;
    cl_globals::g_GameConfig[3] = saved_lock;
  }

  {
    alignas(16) uint8_t actor[0x2000] = {};
    // 0x0047daf0..0x0047db85 performs a second signed correction if
    // the once-wrapped difference still lies outside [-pi, pi].
    *reinterpret_cast<float*>(actor + 0x1e60) = 10.0f;
    assert(fabsf(CL_Player_GetStickYawDiff(actor, 0) - (10.0f - 12.5663706f)) < 0.00001f);
    *reinterpret_cast<float*>(actor + 0x1e60) = -10.0f;
    assert(fabsf(CL_Player_GetStickYawDiff(actor, 0) - (-10.0f + 12.5663706f)) < 0.00001f);
    assert(fabsf(CL_Player_GetStickYawDiff(actor, 1) - (12.5663706f - 10.0f)) < 0.00001f);
  }
  {
    const uint32_t saved = cl_globals::g_Unk0067d9b4;
    cl_globals::g_Unk0067d9b4 = 0xa55a1234U;
    cl_decomp::CL_Unk00434360();
    assert(cl_globals::g_Unk0067d9b4 == 0xa55a0001U);
    cl_globals::g_Unk0067d9b4 = 0xa55a1234U;
    cl_decomp::CL_Unk00434370(); // 0x00434370 writes only the low word.
    assert(cl_globals::g_Unk0067d9b4 == 0xa55a0002U);
    cl_globals::g_Unk0067d9b4 = saved;
  }
  {
    using namespace cl_decomp;
    alignas(16) uint8_t actor[0x2400] = {}, bone[0x100] = {}, templ[0x40] = {}, model[0x140] = {}, sub[0x40] = {}, p4[0x40] = {};
    uint32_t textures[1] = {}, array[2] = {};
    cl_decomp::CL_Mat4_Identity(reinterpret_cast<float*>(bone + 0xc0));
    for (int index : {5, 9, 13}) *reinterpret_cast<uint32_t*>(actor + 0x2e4 + index * 4) = cl_decomp::cl_ptr32_encode(bone);
    *reinterpret_cast<uint32_t*>(actor + 0x1f88) = cl_decomp::cl_ptr32_encode(templ);
    *reinterpret_cast<uint32_t*>(templ + 0x38) = cl_decomp::cl_ptr32_encode(textures);
    *reinterpret_cast<uint32_t*>(actor + 0x2008) = cl_decomp::cl_ptr32_encode(model);
    *reinterpret_cast<uint32_t*>(model + 8) = cl_decomp::cl_ptr32_encode(sub);
    *reinterpret_cast<uint32_t*>(sub + 4) = cl_decomp::cl_ptr32_encode(p4);
    *reinterpret_cast<uint32_t*>(sub + 0x38) = cl_decomp::cl_ptr32_encode(array);
    for (void*& fn : g_mock_dev_vtbl) fn = reinterpret_cast<void*>(&mock_dev_stub);
    g_mock_dev_vtbl[37] = reinterpret_cast<void*>(&mock_dev_set_xform);
    g_mock_dev_vtbl[61] = reinterpret_cast<void*>(&mock_dev_set_tex);
    g_mock_dev_vtbl[72] = reinterpret_cast<void*>(&mock_dev_draw_up);
    g_mock_dev_vtbl[76] = reinterpret_cast<void*>(&mock_dev_set_fvf);
    const uintptr_t old_dev = cl_globals::g_D3DDeviceGlobal;
    const uintptr_t old_cmd = cl_globals::g_RenderCmdPtr;
    cl_globals::g_D3DDeviceGlobal = reinterpret_cast<uintptr_t>(&g_mock_dev);
    auto* menu = reinterpret_cast<uint8_t*>(cl_globals::g_MenuSlotData);
    uint8_t& paused = menu[0x00ad63ecU - 0x00ad2a38U]; const uint8_t old_pause = paused; paused = 1;
    cl_decomp::CL_Cloth_InitArcia_00434270(actor);
    g_mock_draw_calls = 0;
    *reinterpret_cast<uint16_t*>(actor + 0x1e46) = 0x0801U;
    cl_decomp::CL_Cloth_HookArcia_004344f0(actor, 1, 0);
    assert(*reinterpret_cast<uint16_t*>(actor + 0x1e46) == 1U && g_mock_draw_calls == 0);
    *reinterpret_cast<uint16_t*>(actor + 0x1e46) = 0x0801U;
    cl_decomp::CL_Cloth_HookArcia_004344f0(actor, 3, 1);
    assert(*reinterpret_cast<uint16_t*>(actor + 0x1e46) == 1U && g_mock_draw_calls == 0);
    paused = old_pause; cl_globals::g_D3DDeviceGlobal = old_dev; cl_globals::g_RenderCmdPtr = old_cmd;
  }
  {
    struct Node { float pos[4], prev[4], vel[4]; uint8_t pinned, pad[7]; int16_t nbr[8]; float len[8]; };
    alignas(16) uint8_t actor[0x2000] = {}, bone[0x100] = {};
    cl_decomp::CL_Mat4_Identity(reinterpret_cast<float*>(bone + 0xc0));
    for (int index : {5, 9, 13}) *reinterpret_cast<uint32_t*>(actor + 0x2e4 + index * 4) = cl_decomp::cl_ptr32_encode(bone);
    *reinterpret_cast<float*>(actor + 0x240) = 10000.0f;
    auto simulate = [&](uint8_t state) {
      cl_decomp::CL_Cloth_InitArcia_00434270(actor);
      cl_globals::g_Unk0067d9b4 = 0;
      actor[0x1df7] = state;
      void* nodes_v; cl_decomp::CL_Cloth_GetDebugState(nullptr, &nodes_v, nullptr);
      auto* nodes = static_cast<Node*>(nodes_v);
      for (int i = 0; i < 50; ++i) { nodes[i].nbr[0] = -1; nodes[i].pinned = 1; }
      nodes[1].pinned = 0; nodes[1].nbr[0] = 2; nodes[1].nbr[1] = -1; nodes[1].len[0] = 0.625f;
      nodes[1].pos[0] = 100.0f; nodes[1].prev[0] = 99.0f; nodes[1].vel[0] = 98.0f;
      nodes[2].pos[0] = 100.625f;
      cl_decomp::CL_Cloth_StepArcia_00434380(actor);
      return nodes[1].pos[0];
    };
    const float idle = simulate(0), idle5 = simulate(5), other = simulate(1);
    assert(idle == idle5 && other > idle);
  }
  {
    struct Node { float pos[4], prev[4], vel[4]; uint8_t pinned, pad[7]; int16_t nbr[8]; float len[8]; };
    struct Grid { uint16_t count; uint8_t iterations, pad; float width; Node* nodes; void* uvs; void* aux; };
    struct Def { uint8_t flag; int8_t bone; uint8_t pad, last; float radius, length, a[4], b[4]; };
    struct Rt { const float* matrix; float old[16]; int32_t bone; };
    struct Rig { const float* actor; int32_t count; Def* defs; Rt rt[3]; };
    Node nodes[3]{};
    for (auto& n : nodes) { n.pos[0] = n.prev[0] = 0.5f; n.pos[1] = n.prev[1] = 1.0f; n.pos[3] = n.prev[3] = 1.0f; n.nbr[0] = 0; }
    nodes[1].pinned = 1; nodes[2].nbr[0] = -1;
    Grid grid{3, 0, 0, 0, nodes, nullptr, nullptr};
    Def def{0, 0, 0, 1, 1.0f, 2.0f, {0, 0, 0, 1}, {0, 2, 0, 1}};
    float matrix[16]; cl_decomp::CL_Mat4_Identity(matrix);
    Rig rig{}; rig.count = 1; rig.defs = &def; rig.rt[0].matrix = matrix;
    cl_decomp::CL_Mat4_Identity(rig.rt[0].old);
    cl_decomp::CL_Cloth_CollideCapsules_004f3d40(&grid, &rig, 0.0f);
    assert(nodes[0].pos[0] == 1.0f && nodes[1].pos[0] == 0.5f && nodes[2].pos[0] == 0.5f);
    assert(memcmp(rig.rt[0].old, matrix, sizeof(matrix)) == 0);
  }
  {
    const float a[4] = {0, 0, 0, 1}, b[4] = {0, 2, 0, 1};
    const float previous_short[4] = {-3, 1, 0, 1}, previous_long[4] = {-4, 1, 0, 1};
    const float current[4] = {1, 1, 0, 1};
    float out[4]{};
    assert(cl_decomp::CL_Cloth_CapsuleSweep_004f3ec0(a, b, 2.0f, 2.0f, previous_short, current, out) == 1U);
    assert(out[0] == -2.0f); // distance equals radius squared: midpoint is tested
    const float previous_under[4] = {-2.5f, 1, 0, 1};
    assert(cl_decomp::CL_Cloth_CapsuleSweep_004f3ec0(a, b, 2.0f, 2.0f, previous_under, current, out) == 1U);
    assert(out[0] == 2.0f);
    assert(cl_decomp::CL_Cloth_CapsuleSweep_004f3ec0(a, b, 2.0f, 2.0f, previous_long, current, out) == 1U);
    assert(out[0] == -2.0f);
  }
  {
    struct Node { float pos[4], prev[4], vel[4]; uint8_t pinned, pad[7]; int16_t nbr[8]; float len[8]; };
    struct Grid { uint16_t count; uint8_t iterations, pad; float width; Node* nodes; void* uvs; void* aux; };
    alignas(16) uint8_t actor[0x400] = {}, bone[0x100] = {};
    cl_decomp::CL_Mat4_Identity(reinterpret_cast<float*>(bone + 0xc0));
    for (int index : {5, 9, 13}) *reinterpret_cast<uint32_t*>(actor + 0x2e4 + index * 4) = cl_decomp::cl_ptr32_encode(bone);
    cl_decomp::CL_Cloth_InitArcia_00434270(actor);
    void* grid_v; void* nodes_v;
    cl_decomp::CL_Cloth_GetDebugState(&grid_v, &nodes_v, nullptr);
    auto* grid = static_cast<Grid*>(grid_v); auto* nodes = static_cast<Node*>(nodes_v);
    assert(grid->count == 50 && grid->nodes == nodes);
    auto length = [&](int a, int b) { for (int i = 0; i < 8 && nodes[a].nbr[i] >= 0; ++i) if (nodes[a].nbr[i] == b) return nodes[a].len[i]; assert(false); return -1.0f; };
    assert(length(0x0c, 0x1d) == 0x1.333332p-1f && length(0x1d, 0x0c) == 0x1.333332p-1f);
    assert(length(0x2e, 0x1d) == 0x1.333332p-1f && length(0x1d, 0x2e) == 0x1.333332p-1f);
    assert(length(0x0c, 0x2e) == 0x1.ccccccp-1f && length(0x2e, 0x0c) == 0x1.ccccccp-1f);
    assert(nodes[0].nbr[0] == 1 && nodes[0].nbr[1] == -1);
  }
  {
    struct Node { float pos[4], prev[4], vel[4]; uint8_t pinned, pad[7]; int16_t nbr[8]; float len[8]; };
    struct UV { float u, v, w; uint32_t pad; int32_t pairs[4]; };
    struct Grid { uint16_t count; uint8_t iterations, pad; float width; Node* nodes; UV* uvs; void* aux; };
    struct Cfg { int8_t count; uint8_t wrap; int8_t segs; uint8_t pad; float length, width, u, v; };
    struct Def { float pos[4], normal[4], u, v; uint16_t a, b; uint32_t bone; };
    struct Runtime { const float* matrix; uint16_t index, pad; };
    struct Anchors { const Cfg* cfg; const Def* defs; Runtime rt[13]; };
    Node nodes[51]{}; UV uvs[51]{}; Anchors anchors{};
    Grid grid{0, 4, 0, 2.0f, nodes, uvs, nullptr};
    Cfg cfg{3, 1, 16, 0, 10.0f, 3.2f, 0.99609375f, 0.0f};
    Def defs[3]{};
    for (int i = 0; i < 3; ++i) { defs[i].pos[0] = static_cast<float>(i); defs[i].pos[3] = 1.0f; defs[i].u = 0.25f; defs[i].v = 0.5f; }
    alignas(16) uint8_t actor[0x300] = {}, bone[0x100] = {};
    cl_decomp::CL_Mat4_Identity(reinterpret_cast<float*>(bone + 0xc0));
    *reinterpret_cast<uint32_t*>(actor + 0x2e4) = cl_decomp::cl_ptr32_encode(bone);
    cl_decomp::CL_Cloth_BuildGrid_004f2620(&grid, &anchors, &cfg, defs, actor);
    assert(grid.count == 51 && anchors.rt[2].index == 34 && anchors.cfg == &cfg);
    assert(nodes[0].nbr[0] == 1 && nodes[0].nbr[1] == -1);
    assert(nodes[1].nbr[0] == 0 && nodes[1].nbr[1] == 2 && nodes[1].nbr[2] == 35 && nodes[1].nbr[3] == 18 && nodes[1].nbr[4] == -1);
    assert(nodes[16].nbr[0] == 15 && nodes[16].nbr[1] == 50 && nodes[16].nbr[2] == 33);
    assert(nodes[50].pos[0] == 2.0f && nodes[50].pos[1] == 10.0f);
    assert(uvs[16].u == cfg.u && uvs[16].v == 0.5f);
    assert(uvs[18].pairs[0] == 17 && uvs[18].pairs[1] == 1);
    grid.count = 50;
    nodes[50].pos[0] = nodes[50].prev[0] = nodes[50].vel[0] = -100.0f;
    cl_decomp::CL_Cloth_SnapToPose(&grid, &anchors, &cfg, defs, actor, 1);
    assert(nodes[50].pos[0] != -100.0f && nodes[50].prev[0] != -100.0f);
  }
  {
    int32_t pairs[4] = {};
    cl_decomp::CL_Cloth_SelectNormalPairs_004f2620(3, 16, 1, 1, pairs);
    assert(pairs[0] == 17 && pairs[1] == 1 && pairs[2] == 19 && pairs[3] == 35);
    cl_decomp::CL_Cloth_SelectNormalPairs_004f2620(3, 16, 0, 0, pairs);
    assert(pairs[0] == 1 && pairs[1] == 17 && pairs[2] == 1 && pairs[3] == 17);
    cl_decomp::CL_Cloth_SelectNormalPairs_004f2620(3, 16, 2, 16, pairs);
    assert(pairs[0] == 49 && pairs[1] == 33 && pairs[2] == 49 && pairs[3] == 33);
  }
  {
    struct Node { float pos[4], prev[4], vel[4]; uint8_t pinned, pad[7]; int16_t nbr[8]; float len[8]; };
    struct Grid { uint16_t count; uint8_t iterations, pad; float width; Node* nodes; void* uvs; void* aux; };
    Node nodes[2]{};
    for (auto& node : nodes) for (auto& n : node.nbr) n = -1;
    nodes[0].nbr[2] = 1;
    nodes[1].nbr[5] = 0;
    nodes[1].pos[0] = 3.0f;
    nodes[1].pos[1] = 4.0f;
    Grid grid{2, 0, 0, 0.0f, nodes, nullptr, nullptr};
    assert(cl_decomp::CL_Cloth_SetConstraintLength_004f2550(&grid, 0, 1, 0.6f) == 0x00050002U);
    assert(nodes[0].len[2] == 0.6f && nodes[1].len[5] == 0.6f);
    assert(cl_decomp::CL_Cloth_SetConstraintLength_004f2550(&grid, 0, 1, -1.0f) == 0x00050002U);
    assert(nodes[0].len[2] == 5.0f && nodes[1].len[5] == 5.0f);
    nodes[1].nbr[5] = -1;
    assert(cl_decomp::CL_Cloth_SetConstraintLength_004f2550(&grid, 0, 1, 0.6f) == 0x999a0002U);
    assert(nodes[1].nbr[5] == -1);
  }
  using namespace cl_decomp;
  // 0x00456581..0x004565d8: frames outside the charge cadence do not toggle it.
  assert(CL_Arcia_BeamChargeSound0045659c(0U) == 0x42100U);
  assert(CL_Arcia_BeamChargeSound0045659c(1U) == 0x42000U);
  assert(CL_Arcia_BeamChargeSound0045659c(0x100U) == 0x42000U);
  {
    alignas(16) uint8_t actor[0x2000] = {};
    actor[0x1d9] = 1U;
    *reinterpret_cast<int16_t*>(actor + 0x6a8) = 17;
    actor[0x1df9] = 4U;
    CL_Arcia_AttackDispatch_00457170(actor);
    assert(*reinterpret_cast<uint16_t*>(actor + 0x1de) == 0U);
    *reinterpret_cast<uint16_t*>(actor + 0x1ec4) = 0U;
    *reinterpret_cast<int16_t*>(actor + 0x6a8) = -1;
    CL_Arcia_Attack4_00456490(actor);
    assert(*reinterpret_cast<uint16_t*>(actor + 0x1de) == 0U);
  }


  // 0x00457195..0x004571aa resets the hook before dispatching attack 3 (ret).
  {
    alignas(16) uint8_t actor[0x2000] = {};
    actor[0x1df9] = 3U;
    actor[0x1df4] = 0x42U;
    actor[0x1ec7] = 0xffU;
    *reinterpret_cast<uint16_t*>(actor + 0x1ec4) = 0xffffU;
    *reinterpret_cast<uint32_t*>(actor + 0x1c8) =
        cl_ptr32_encode(reinterpret_cast<void*>(CL_Arcia_Attack4Cleanup_00456690));
    CL_Arcia_AttackEnter_00457190(actor);
    assert(actor[0x1e46] == 0x80U);
    assert(*reinterpret_cast<uint32_t*>(actor + 0x1c8) == 0U);
    assert(*reinterpret_cast<uint16_t*>(actor + 0x1ec4) == 0U);
    assert(actor[0x1ec6] == 0x42U && actor[0x1ec7] == 0x13U);
  }

  // 0x0048c3e8..0x0048c4e7: task exhaustion and successful allocation without a light.
  {
    alignas(16) uint8_t actor[0x2000] = {};
    alignas(16) uint8_t task[0xf0] = {};
    uint8_t* pool = CL_GLOBAL_PTR(uint8_t, g_ActorRenderPool, 0x00a64200);
    uint8_t* lights = CL_GLOBAL_PTR(uint8_t, g_HudSpritePoolA, 0x00a67180);
    uint8_t saved_links[0x30];
    memcpy(saved_links, pool + 0x2d08, sizeof(saved_links));
    int32_t& free_count = *reinterpret_cast<int32_t*>(pool + 0x2d38);
    uint32_t& slot = *reinterpret_cast<uint32_t*>(pool + 0x2ec0 + 16 * 4);
    uint32_t& light_count = *reinterpret_cast<uint32_t*>(lights + 0x820);
    const int32_t old_count = free_count;
    const uint32_t old_slot = slot, old_lights = light_count;
    actor[0x1e46] = 0x80U;
    free_count = 0;
    CL_ArciaBeam_Spawn0048c3d0(actor);
    assert(actor[0x1e46] == 0x80U && free_count == 0);
    memset(pool + 0x2d08, 0, 0x30);
    free_count = 17; slot = cl_ptr32_encode(task); light_count = 0U;
    CL_ArciaBeam_Spawn0048c3d0(actor);
    void* work = cl_ptr32_decode<void>(*reinterpret_cast<uint32_t*>(task + 0xec));
    assert(work != nullptr && free_count == 16);
    assert(actor[0x1e46] == 0x10U);
    assert(cl_ptr32_decode<void>(*reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(work) + 0x48c)) == actor);
    assert(*reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(work) + 0x488) == 0U);
    CL_VfsPool_Free(work, 2);
    memcpy(pool + 0x2d08, saved_links, sizeof(saved_links));
    free_count = old_count; slot = old_slot; light_count = old_lights;
  }

  // 0x0048c568..0x0048c58e: stop is honored before the pause gate, only in phase zero.
  {
    alignas(16) uint8_t work[0x24fc] = {};
    alignas(16) uint8_t actor[0x2000] = {};
    uint8_t task[0xf0] = {};
    *reinterpret_cast<uint32_t*>(task + 0xec) = cl_ptr32_encode(work);
    *reinterpret_cast<uint32_t*>(work + 0x48c) = cl_ptr32_encode(actor);
    uint8_t& paused = reinterpret_cast<uint8_t*>(cl_globals::g_MenuSlotData)[0x00ad63ecU - 0x00ad2a38U];
    const uint8_t saved_pause = paused;
    const uint32_t saved_phase = cl_globals::g_GameUpdatePhase;
    paused = 1U; actor[0x1e46] = 0x80U;
    *reinterpret_cast<uint16_t*>(work + 0x480) = 90U;
    cl_globals::g_GameUpdatePhase = 1U;
    CL_ArciaBeam_Update0048c550(task);
    assert(*reinterpret_cast<uint16_t*>(work + 0x480) == 90U);
    cl_globals::g_GameUpdatePhase = 0U;
    CL_ArciaBeam_Update0048c550(task);
    assert(*reinterpret_cast<uint16_t*>(work + 0x480) == 0U);
    assert(actor[0x1e46] == 0x80U);
    paused = saved_pause; cl_globals::g_GameUpdatePhase = saved_phase;
  }

  // 0x0048c570..0x0048c9c7: stopped, empty effect reaches task state 3.
  {
    alignas(16) uint8_t work[0x24fc] = {};
    alignas(16) uint8_t actor[0x2000] = {};
    uint8_t task[0xf0] = {};
    task[0x14] = 1U;
    *reinterpret_cast<uint32_t*>(work + 0x48c) = cl_ptr32_encode(actor);
    *reinterpret_cast<uint16_t*>(work + 0x480) = 90U;
    actor[0x1e46] = 0x80U;
    assert(CL_ArciaBeam_Simulate0048c550(task, work));
    assert(task[0x14] == 3U);
    assert(*reinterpret_cast<uint16_t*>(work + 0x480) == 0U);
    assert(actor[0x1e46] == 0x90U);
  }

  // 0x0048ca9c..0x0048cc32: inactive timers clear both light colors.
  {
    alignas(16) uint8_t work[0x500] = {};
    alignas(16) uint8_t actor[0x2000] = {};
    alignas(16) uint8_t light[0x40] = {};
    *reinterpret_cast<uint32_t*>(work + 0x48c) = cl_ptr32_encode(actor);
    *reinterpret_cast<uint32_t*>(work + 0x488) = cl_ptr32_encode(light);
    memset(actor + 0x1cc4, 0xff, 16);
    memset(light + 0x30, 0xff, 16);
    *reinterpret_cast<int16_t*>(work + 0x480) = 70;
    CL_ArciaBeam_UpdateLight0048c550(work);
    for (int i = 0; i < 16; ++i) {
      assert(actor[0x1cc4 + i] == 0U);
      assert(light[0x30 + i] == 0U);
    }
    *reinterpret_cast<uint32_t*>(work + 0x488) = 0U;
    *reinterpret_cast<int16_t*>(work + 0x480) = 0;
    memset(actor + 0x1cc4, 0xff, 16);
    CL_ArciaBeam_UpdateLight0048c550(work);
    assert(*reinterpret_cast<uint32_t*>(actor + 0x1cc4) == 0U);
  }

  // 0x0048c570..0x0048c603: stop flag clears the timer; countdown retains 16-bit behavior.
  {
    alignas(16) uint8_t work[0x500] = {};
    alignas(16) uint8_t actor[0x2000] = {};
    uint8_t task[0xf0] = {};
    *reinterpret_cast<uint16_t*>(work + 0x480) = 90U;
    actor[0x1e46] = 0x80U;
    CL_ArciaBeam_AdvanceTimer0048c550(task, work, actor);
    assert(*reinterpret_cast<uint16_t*>(work + 0x480) == 0U);
    assert(actor[0x1e46] == 0x90U);
    actor[0x1e46] = 0U;
    *reinterpret_cast<uint16_t*>(work + 0x480) = 70U;
    CL_ArciaBeam_AdvanceTimer0048c550(task, work, actor);
    assert(*reinterpret_cast<uint16_t*>(work + 0x480) == 69U);
    assert(actor[0x1e46] == 0x10U);
  }

  // 0x0048c603..0x0048c77d: both hands emit on the first iteration.
  {
    alignas(16) uint8_t work[0x24fc] = {};
    alignas(16) uint8_t actor[0x2000] = {};
    alignas(16) float bone[0x200 / sizeof(float)] = {};
    float* matrix = bone + 0xc0 / sizeof(float);
    matrix[0] = matrix[5] = matrix[10] = matrix[15] = 1.0f;
    *reinterpret_cast<uint32_t*>(actor + 0x320) = cl_ptr32_encode(bone);
    *reinterpret_cast<uint32_t*>(actor + 0x310) = cl_ptr32_encode(bone);
    *reinterpret_cast<int16_t*>(work + 0x4fc) = 0xff;
    *reinterpret_cast<int16_t*>(work + 0x480) = 70;
    CL_ArciaBeam_EmitParticles0048c550(work, actor);
    assert(*reinterpret_cast<int16_t*>(work + 0x4fe) == 0);
    *reinterpret_cast<int16_t*>(work + 0x480) = 69;
    CL_ArciaBeam_EmitParticles0048c550(work, actor);
    const int16_t count = *reinterpret_cast<int16_t*>(work + 0x4fe);
    assert(count >= 2 && count <= 6);
    assert(*reinterpret_cast<float*>(work + 0x51c) < -4.0f);
    assert(*reinterpret_cast<float*>(work + 0x53c) > 4.0f);
    const int16_t life = *reinterpret_cast<int16_t*>(work + 0x538);
    assert(life >= 107 && life <= 116);
  }

  // 0x0048c7c2..0x0048c86d: burst only at the specified animation frame.
  {
    alignas(16) uint8_t work[0x520] = {};
    alignas(16) uint8_t actor[0x2000] = {};
    alignas(16) float bone[0x200 / sizeof(float)] = {};
    float* matrix = bone + 0xc0 / sizeof(float);
    matrix[0] = matrix[5] = matrix[10] = matrix[15] = 1.0f;
    *reinterpret_cast<uint32_t*>(actor + 0x320) = cl_ptr32_encode(bone);
    *reinterpret_cast<int16_t*>(actor + 0x6a4) = 0x226;
    *reinterpret_cast<int16_t*>(actor + 0x6a8) = 1;
    CL_ArciaBeam_TriggerBurst0048c550(work, actor);
    assert(*reinterpret_cast<uint16_t*>(work + 0x486) == 0);
    *reinterpret_cast<int16_t*>(actor + 0x6a8) = 0;
    actor[0x1e46] = 0x80U;
    CL_ArciaBeam_TriggerBurst0048c550(work, actor);
    assert(*reinterpret_cast<uint16_t*>(work + 0x486) == 0);
    actor[0x1e46] = 0;
    CL_ArciaBeam_TriggerBurst0048c550(work, actor);
    assert(*reinterpret_cast<uint16_t*>(work + 0x486) == 4);
    assert(*reinterpret_cast<uint32_t*>(work + 0x4b0) == 0x3f47ae14U);
    assert(*reinterpret_cast<uint32_t*>(work + 0x4bc) == 0x3f800000U);
  }

  // 0x0048c7c2, 0x0048c86d..0x0048c8d6: flag gate, timer and yaw impulse.
  {
    alignas(16) uint8_t work[0x500] = {};
    alignas(16) uint8_t actor[0x2000] = {};
    *reinterpret_cast<int16_t*>(work + 0x480) = 20;
    *reinterpret_cast<uint16_t*>(work + 0x486) = 2;
    actor[0x1e46] = 0x80U;
    CL_ArciaBeam_AdjustMotion0048c550(work, actor);
    assert(*reinterpret_cast<uint16_t*>(work + 0x486) == 2);
    assert(*reinterpret_cast<uint32_t*>(work + 0x4c0) == 0U);
    actor[0x1e46] = 0U;
    CL_ArciaBeam_AdjustMotion0048c550(work, actor);
    assert(*reinterpret_cast<uint16_t*>(work + 0x486) == 1);
    assert(*reinterpret_cast<uint32_t*>(work + 0x4c0) == 0x3b449ba6U);
    assert(*reinterpret_cast<uint32_t*>(work + 0x4c4) == 0xbba3d70aU);
    assert(*reinterpret_cast<uint32_t*>(work + 0x4c8) == 0x3b03126fU);
    CL_ArciaBeam_AdjustMotion0048c550(work, actor);
    assert(*reinterpret_cast<uint16_t*>(work + 0x486) == 0);
    assert(*reinterpret_cast<float*>(work + 0x4c8) > 1.19f);
  }

  // 0x0048c8d6..0x0048c99b: active, expired and negative-age segments.
  {
    alignas(16) uint8_t work[8 * 0x90] = {};
    *reinterpret_cast<int16_t*>(work + 0x80) = 1;
    *reinterpret_cast<float*>(work + 0x20) = 10.0f;
    *reinterpret_cast<float*>(work + 0x30) = 10.0f;
    *reinterpret_cast<float*>(work + 0x8c) = 10.0f;
    *reinterpret_cast<int16_t*>(work + 0x90 + 0x80) = 1;
    *reinterpret_cast<int16_t*>(work + 0x90 + 0x82) = 9;
    *reinterpret_cast<int16_t*>(work + 2 * 0x90 + 0x80) = 1;
    *reinterpret_cast<int16_t*>(work + 2 * 0x90 + 0x82) = -2;
    assert(CL_ArciaBeam_AdvanceSegments0048c550(work) == 1);
    assert(*reinterpret_cast<int16_t*>(work + 0x82) == 1);
    assert(*reinterpret_cast<float*>(work + 0x20) == 9.0f);
    assert(*reinterpret_cast<float*>(work + 0x30) == 6.0f);
    assert(*reinterpret_cast<float*>(work + 0x8c) == 6.0f);
    assert(*reinterpret_cast<int16_t*>(work + 0x90 + 0x80) == 0);
    assert(*reinterpret_cast<int16_t*>(work + 2 * 0x90 + 0x82) == -1);
  }
  test_r2_dispatch();

  // 0x00453add..0x00453aec: byte-sized unsigned hold counter.
  {
    alignas(16) uint8_t actor[0x2000] = {};
    uint8_t* menu = reinterpret_cast<uint8_t*>(cl_globals::g_MenuSlotData);
    uint8_t& form = menu[0x00ad2e91U - 0x00ad2a38U];
    uint8_t& hold = menu[0x00ad2eb0U - 0x00ad2a38U];
    uint8_t& adjacent = menu[0x00ad2eb1U - 0x00ad2a38U];
    const uint8_t old_form = form, old_hold = hold, old_adjacent = adjacent;
    form = 1U; adjacent = 0x80U;
    hold = 0x28U; assert(CL_Player_CheckEvadeOrGuardInput(actor) == 0U);
    hold = 0x29U; assert(CL_Player_CheckEvadeOrGuardInput(actor) == 0x42U);
    hold = 0xffU; assert(CL_Player_CheckEvadeOrGuardInput(actor) == 0x42U);
    form = 0U; actor[0x1df6] = 1U;
    CL_Player_CheckEvadeOrGuardInput(actor);
    assert(hold == 0U && adjacent == 0x80U);
    form = old_form; hold = old_hold; adjacent = old_adjacent;
  }

  // 0x00453afd..0x00453bc9: normal-form attack and guard input paths.
  {
    alignas(16) uint8_t actor[0x2000] = {};
    uint8_t* menu = reinterpret_cast<uint8_t*>(cl_globals::g_MenuSlotData);
    uint8_t& form = menu[0x00ad2e91U - 0x00ad2a38U];
    uint8_t& targeting = menu[0x00ad2e98U - 0x00ad2a38U];
    uint8_t& hold = menu[0x00ad2eb0U - 0x00ad2a38U];
    const uint8_t old_form = form, old_targeting = targeting, old_hold = hold;
    const uint32_t old_cfg0 = cl_globals::g_GameConfig[0];
    const uint32_t old_cfg2 = cl_globals::g_GameConfig[2];
    const uint32_t old_trig = cl_globals::g_PadBtnTrigArr[0];
    form = 0U; targeting = 0U;
    cl_globals::g_GameConfig[0] = 1U;
    cl_globals::g_GameConfig[2] = 2U;
    cl_globals::g_PadBtnTrigArr[0] = 0x13U;
    *reinterpret_cast<uint32_t*>(actor + 0x1e74) = 0x12U;
    assert(CL_Player_CheckEvadeOrGuardInput(actor) == 0x0cU);
    assert(*reinterpret_cast<uint32_t*>(actor + 0x1e74) == 0x10U);
    assert(cl_globals::g_PadBtnTrigArr[0] == 0x11U);
    actor[0x1df7] = 0x0cU;
    *reinterpret_cast<uint32_t*>(actor + 0x1e74) = 2U;
    assert(CL_Player_CheckEvadeOrGuardInput(actor) == 0U);
    *reinterpret_cast<uint32_t*>(actor + 0x1e74) = 3U;
    assert(CL_Player_CheckEvadeOrGuardInput(actor) == 0x46U);
    targeting = 1U;
    *reinterpret_cast<int16_t*>(actor + 0x1e5c) = 0;
    *reinterpret_cast<float*>(actor + 0x1e60) = 0.0f;
    *reinterpret_cast<float*>(actor + 0x744) = 0.0f;
    assert(CL_Player_CheckEvadeOrGuardInput(actor) == 0x4cU);
    *reinterpret_cast<float*>(actor + 0x1e60) = 3.1415927f;
    assert(CL_Player_CheckEvadeOrGuardInput(actor) == 0x4aU);
    form = old_form; targeting = old_targeting; hold = old_hold;
    cl_globals::g_GameConfig[0] = old_cfg0;
    cl_globals::g_GameConfig[2] = old_cfg2;
    cl_globals::g_PadBtnTrigArr[0] = old_trig;
  }

  // 0x0045383c..0x004538d7: input gating and byte-sized saturating counters.
  {
    alignas(16) uint8_t actor[0x2000] = {};
    uint8_t* menu = reinterpret_cast<uint8_t*>(cl_globals::g_MenuSlotData);
    uint8_t& gate = menu[0x00ad6384U - 0x00ad2a38U];
    uint8_t& cursor = menu[0x00ad2e9fU - 0x00ad2a38U];
    uint8_t& stick = menu[0x00ad2e99U - 0x00ad2a38U];
    uint8_t& pulse = menu[0x00ad2e98U - 0x00ad2a38U];
    uint8_t& hold = menu[0x00ad2eb0U - 0x00ad2a38U];
    const uint8_t saved_gate = gate, saved_cursor = cursor, saved_stick = stick;
    const uint8_t saved_pulse = pulse, saved_hold = hold;
    const uint32_t saved_cfg0 = cl_globals::g_GameConfig[0];
    const uint32_t saved_cfg3 = cl_globals::g_GameConfig[3];
    gate = 1U; cursor = 0U; stick = 6U; pulse = 9U; hold = 0xfeU;
    *reinterpret_cast<int16_t*>(actor + 0x1e0c) = 1;
    CL_Player_TickInputAndLockOnCursor(actor);
    assert(stick == 6U && pulse == 9U && hold == 0xfeU);
    gate = 0U; cl_globals::g_GameConfig[0] = 1U; cl_globals::g_GameConfig[3] = 2U;
    *reinterpret_cast<uint32_t*>(actor + 0x1e6c) = 3U;
    CL_Player_TickInputAndLockOnCursor(actor);
    assert(stick == 7U && pulse == 1U && hold == 0xffU && actor[0x1e11] == 1U);
    CL_Player_TickInputAndLockOnCursor(actor);
    assert(stick == 8U && pulse == 0U && hold == 0xffU);
    *reinterpret_cast<int16_t*>(actor + 0x1e5c) = -1;
    *reinterpret_cast<uint32_t*>(actor + 0x1e6c) = 0U;
    CL_Player_TickInputAndLockOnCursor(actor);
    assert(stick == 0U && pulse == 0U && hold == 0U && actor[0x1e11] == 0U);
    gate = saved_gate; cursor = saved_cursor; stick = saved_stick; pulse = saved_pulse; hold = saved_hold;
    cl_globals::g_GameConfig[0] = saved_cfg0; cl_globals::g_GameConfig[3] = saved_cfg3;
  }

  // 0x0045394f..0x00453967 queues 0x00453ac0's input result; the
  // attack decoder at 0x004537dc..0x00453811 masks it to six bits.
  {
    alignas(16) uint8_t actor[0x2000] = {};
    uint8_t* menu = reinterpret_cast<uint8_t*>(cl_globals::g_MenuSlotData);
    uint8_t* mission = reinterpret_cast<uint8_t*>(cl_globals::g_MissionConfigWork);
    uint8_t& form = menu[0x00ad2e91U - 0x00ad2a38U];
    uint8_t& pulse = menu[0x00ad2e98U - 0x00ad2a38U];
    uint8_t& stick = menu[0x00ad2e99U - 0x00ad2a38U];
    uint8_t& cursor = menu[0x00ad2e9fU - 0x00ad2a38U];
    uint8_t& hold = menu[0x00ad2eb0U - 0x00ad2a38U];
    uint8_t& gate = menu[0x00ad6384U - 0x00ad2a38U];
    const uint8_t saved[] = {form, pulse, stick, cursor, hold, gate, mission[0x12U]};
    const uint32_t cfg0 = cl_globals::g_GameConfig[0], cfg2 = cl_globals::g_GameConfig[2];
    const uint32_t cfg3 = cl_globals::g_GameConfig[3], trig = cl_globals::g_PadBtnTrigArr[0];
    cl_globals::g_GameConfig[0] = 1U; cl_globals::g_GameConfig[2] = 2U;
    cl_globals::g_GameConfig[3] = 0U;
    gate = 0U; cursor = 0U; mission[0x12U] = 0U;
    *reinterpret_cast<int16_t*>(actor + 0x1e0cU) = 1;
    actor[0x1e1fU] = 1U; actor[0x1d3U] = 1U;
    for (uint8_t scenario = 0U; scenario < 5U; ++scenario) {
      form = scenario == 4U ? 1U : 0U;
      hold = scenario == 4U ? 0x29U : 0U;
      stick = scenario >= 2U && scenario <= 3U ? 0U : 8U;
      *reinterpret_cast<int16_t*>(actor + 0x1e5cU) = scenario >= 2U && scenario <= 3U ? 0 : -1;
      *reinterpret_cast<float*>(actor + 0x1e60U) = scenario == 3U ? 3.1415927f : 0.0f;
      *reinterpret_cast<float*>(actor + 0x744U) = 0.0f;
      *reinterpret_cast<uint32_t*>(actor + 0x1e6cU) = scenario == 4U ? 1U : 0U;
      *reinterpret_cast<uint32_t*>(actor + 0x1e74U) = scenario == 0U ? 2U : 1U;
      actor[0x1ec8U] = 0U;
      CL_Player_TickInputAndLockOnCursor(actor);
      const uint8_t expected[] = {0x0cU, 0x46U, 0x4cU, 0x4aU, 0x42U};
      assert(actor[0x1ec8U] == expected[scenario]);
      assert((actor[0x1ec8U] & 0x3fU) < 48U);
    }
    form = saved[0]; pulse = saved[1]; stick = saved[2]; cursor = saved[3];
    hold = saved[4]; gate = saved[5]; mission[0x12U] = saved[6];
    cl_globals::g_GameConfig[0] = cfg0; cl_globals::g_GameConfig[2] = cfg2;
    cl_globals::g_GameConfig[3] = cfg3; cl_globals::g_PadBtnTrigArr[0] = trig;
  }

  // 0x0047b118..0x0047b125: input precedes state tick, which precedes cape.
  {
    alignas(16) uint8_t actor[0x2000] = {};
    alignas(16) uint8_t cape[0x920] = {};
    uint32_t desc[24] = {};
    uint32_t tick[1] = {cl_ptr32_encode(reinterpret_cast<void*>(ArciaTickOrderProbe))};
    uint8_t* mc = reinterpret_cast<uint8_t*>(cl_globals::g_MissionConfigWork);
    uint8_t* menu = reinterpret_cast<uint8_t*>(cl_globals::g_MenuSlotData);
    const uint8_t saved_ai = mc[0x0d], saved_gate = menu[0x394c], saved_demo = menu[0x39b2];
    const uint8_t saved_stick = menu[0x461], saved_pulse = menu[0x460], saved_hold = menu[0x478];
    const uint32_t saved_config = cl_globals::g_GameConfig[3];
    const uint32_t saved_held = cl_globals::g_PadButtonsHeld;
    mc[0x0d] = 1U; menu[0x394c] = 0U; menu[0x39b2] = 0U;
    cl_globals::g_PadButtonsHeld = 0U; cl_globals::g_GameConfig[3] = 1U;
    *reinterpret_cast<uint16_t*>(actor + 0x1ce) = 1U;
    *reinterpret_cast<int16_t*>(actor + 0x1e0c) = 1;
    *reinterpret_cast<int16_t*>(actor + 0x1e5c) = -1;
    *reinterpret_cast<uint32_t*>(actor + 0x1e6c) = 1U;
    *reinterpret_cast<uint32_t*>(actor + 0x2ec) = cl_ptr32_encode(cape);
    *reinterpret_cast<uint32_t*>(actor + 0x1dc8) = cl_ptr32_encode(desc);
    desc[0x5c / 4] = cl_ptr32_encode(tick);
    actor[0x1ecc] = 2U;
    *reinterpret_cast<uint32_t*>(cape + 0x10) = 42U;
    CL_Player_Tick(actor);
    assert(actor[0x1ed0] == 1U);
    assert(*reinterpret_cast<uint32_t*>(cape + 0x10) == 0U);
    mc[0x0d] = saved_ai; menu[0x394c] = saved_gate; menu[0x39b2] = saved_demo;
    menu[0x461] = saved_stick; menu[0x460] = saved_pulse; menu[0x478] = saved_hold;
    cl_globals::g_GameConfig[3] = saved_config; cl_globals::g_PadButtonsHeld = saved_held;
  }

  // 0x0048c390: update the nonzero particle words, preserving zero slots.
  {
    int16_t particles[0x50] = {};
    particles[0] = 3;
    particles[0x1e] = 4;
    particles[0x2e] = 0;
    particles[0x3e] = 0x7fff;
    particles[0x4e] = 7;
    CL_Unk0048c390(particles, 1);
    assert(particles[0x1e] == 5 && particles[0x2e] == 0);
    assert(particles[0x3e] == -32768 && particles[0x4e] == 7);
    particles[0] = -1;
    CL_Unk0048c390(particles, -1);
    assert(particles[0x1e] == 5);
    particles[0] = 1;
    CL_Unk0048c390(particles, -1);
    assert(particles[0x1e] == 4 && particles[0x3e] == -32768);
  }

  // 0x004aa220..0x004aa24b: phase gates precede the post-decrement test.
  {
    alignas(16) uint8_t actor[0x300] = {};
    uint8_t* menu = reinterpret_cast<uint8_t*>(cl_globals::g_MenuSlotData);
    uint8_t& paused = menu[0x00ad63ecU - 0x00ad2a38U];
    const uint8_t saved_pause = paused;
    const uint32_t saved_phase = cl_globals::g_GameUpdatePhase;
    uint16_t& timer = *reinterpret_cast<uint16_t*>(actor + 0x1dc);
    timer = 2U; paused = 0U; cl_globals::g_GameUpdatePhase = 1U;
    CL_ArciaProjectile_Tick_004aa220(actor);
    assert(timer == 2U);
    cl_globals::g_GameUpdatePhase = 0U; paused = 1U;
    CL_ArciaProjectile_Tick_004aa220(actor);
    assert(timer == 2U);
    paused = 0U;
    CL_ArciaProjectile_Tick_004aa220(actor);
    CL_ArciaProjectile_Tick_004aa220(actor);
    assert(timer == 0U);
    *reinterpret_cast<float*>(actor + 0x240) = -3.5f;
    assert(CL_ArciaProjectile_Height_004aa290(actor) == -3.5f);
    CL_ArciaProjectile_Unbind_004aa2a0(actor);
    // 0x004aa127..0x004aa132 rejects an out-of-stage position before
    // accessing the owner or direction.
    const float outside[4] = {-4096.0f, 0.0f, -4096.0f, 1.0f};
    CL_ArciaProjectile_Spawn_004aa120(nullptr, nullptr, outside);
    cl_globals::g_GameUpdatePhase = saved_phase; paused = saved_pause;
  }

  // 0x00453fa6 zero-extends the queued action before 0x004537d0 decodes it.
  {
    alignas(16) uint8_t actor[0x2000] = {};
    alignas(4) uint8_t desc[0x60] = {};
    // The original state transition directly calls descriptor +0x58.
    const auto no_op_entry = +[](void*) {};
    uint32_t entries[18] = {};
    entries[17] = cl_ptr32_encode(reinterpret_cast<const void*>(no_op_entry));
    entries[16] = cl_ptr32_encode(reinterpret_cast<const void*>(no_op_entry));
    *reinterpret_cast<uint32_t*>(desc + 0x58U) = cl_ptr32_encode(entries);
    *reinterpret_cast<uint32_t*>(actor + 0x1dc8) = cl_ptr32_encode(desc);
    // 0x004537dc..0x00453811 masks action codes to six bits.  This
    // exercises the decoder independently of the real attack table: the
    // upper decoded values still require a producer-reachability audit.
    for (int32_t code = 0x40; code <= 0x7f; ++code) {
      actor[0x1df7] = 0U;
      CL_Unk004537d0(actor, code);
      assert(actor[0x1df7] == 16U);
      assert(actor[0x1df9] == static_cast<uint8_t>(code & 0x3f));
    }
    for (uint8_t code : {uint8_t{0x80}, uint8_t{0xbf}}) {
      actor[0x1df7] = 16U;
      actor[0x1ec7] = 16U;
      actor[0x1ec8] = code;
      *reinterpret_cast<uint16_t*>(actor + 0x1ec4) = 1U;
      assert(CL_Player_CheckSwordHit(actor) == 1U);
      assert(actor[0x1df7] == 17U);
      assert(actor[0x1dfb] == (code & 0x3fU));
    }
    actor[0x1df7] = 16U;
    actor[0x1ec8] = 0xffU;
    *reinterpret_cast<uint16_t*>(actor + 0x1ec4) = 1U;
    assert(CL_Player_CheckSwordHit(actor) == 1U);
    assert(actor[0x1df7] == 16U);
  }

  // 0x00454992..0x00454a47: all four stick quadrants update yaw and move.
  {
    for (uint16_t stick = 0U; stick < 256U; stick += 64U) {
      alignas(16) uint8_t actor[0x2000] = {};
      *reinterpret_cast<uint16_t*>(actor + 0x1e5c) = stick;
      actor[0x1e11] = 1U;
      actor[0x1e1c] = static_cast<uint8_t>(stick >> 6);
      *reinterpret_cast<float*>(actor + 0x200) = 1.0f;
      CL_Player_State2_WalkTick(actor);
      const float x = *reinterpret_cast<float*>(actor + 0x750);
      const float z = *reinterpret_cast<float*>(actor + 0x758);
      assert(fabsf(x * x + z * z - 1.0f) < 0.0001f);
      assert(actor[0x1e1c] == stick >> 6);
    }
  }

  // 0x00454bf5..0x00454bf6: an unhandled run substate returns without
  // dereferencing the run configuration at 0x00681378.
  {
    alignas(16) uint8_t actor[0x2000] = {};
    uint32_t* config = reinterpret_cast<uint32_t*>(cl_globals::g_PlayerWorkVars + 0x58U);
    const uint32_t saved = *config;
    *config = 0U;
    actor[0x1d9] = 3U;
    CL_Player_State3_RunTick(actor);
    assert(actor[0x1d9] == 3U);
    *config = saved;
  }

  // 0x0048dac0..0x0048db62: the attack effect initializes eight slots,
  // 255 particles and its countdown before advancing the task to phase 1.
  {
    alignas(16) uint8_t task[0xf0] = {};
    alignas(16) uint8_t work[0x24fc];
    memset(work, 0xa5, sizeof(work));
    *reinterpret_cast<uint32_t*>(task + 0xec) = cl_ptr32_encode(work);
    assert(CL_Fx_InitParticleList255And8Slots(task) == 0U);
    assert(task[0x14] == 1U);
    for (unsigned i = 0; i < 8; ++i) {
      assert(*reinterpret_cast<uint16_t*>(work + 0x80 + i * 0x90) == 0U);
      assert(work[0x82 + i * 0x90] == 0xa5U);
    }
    assert(*reinterpret_cast<uint16_t*>(work + 0x480) == 90U);
    assert(*reinterpret_cast<uint16_t*>(work + 0x482) == 90U);
    assert(*reinterpret_cast<uint16_t*>(work + 0x484) == 0U);
    assert(*reinterpret_cast<uint16_t*>(work + 0x486) == 0U);
    assert(*reinterpret_cast<uint32_t*>(work + 0x4b0) == 0x3f70a3d7U);
    assert(*reinterpret_cast<uint32_t*>(work + 0x4c4) == 0xbba3d70aU);
    assert(*reinterpret_cast<uint16_t*>(work + 0x4fc) == 255U);
    assert(*reinterpret_cast<uint16_t*>(work + 0x4fe) == 0U);
    assert(*reinterpret_cast<uint32_t*>(work + 0x4fc + 255 * 0x20 + 0x1c) == 0U);
  }

  // 0x004566a8..0x00456716: attack entries 6..9 select EXE rows at
  // 0x00592fc0..0x00592fdf, then fall through to the active phase.
  {
    alignas(16) uint8_t bank[0x200] = {};
    for (uint32_t i = 0; i < 8U; ++i)
      *reinterpret_cast<uint32_t*>(bank + i * 4U) = 0x100U;
    for (uint8_t index = 6U; index <= 9U; ++index) {
      alignas(16) uint8_t actor[0x2000] = {};
      *reinterpret_cast<uint32_t*>(actor + 0x70c) = cl_ptr32_encode(bank);
      *reinterpret_cast<int16_t*>(actor + 0x1e5c) = -1;
      actor[0x1df9] = index;
      CL_Enemy_TickComboSwing004566a0(actor);
      assert(*reinterpret_cast<uint16_t*>(actor + 0x6a4) == 0x200U + 2U * (index - 6U));
      assert(actor[0x1d9] == 1U && actor[0x1ec9] == 1U && actor[0x1df6] == 0U);
    }
  }

  // 0x00453f76..0x00453f95 chains 6..9; 0x00453d57 clears the
  // chain flag on entry, and only 0x004566fb sets it again. Entry 10
  // therefore terminates this particular increment path.
  {
    alignas(16) uint8_t actor[0x2000] = {};
    alignas(4) uint8_t desc[0x60] = {};
    alignas(16) uint8_t bank[0x200] = {};
    uint32_t entries[18] = {};
    for (uint32_t i = 0; i < 8U; ++i)
      *reinterpret_cast<uint32_t*>(bank + i * 4U) = 0x100U;
    entries[16] = cl_ptr32_encode(reinterpret_cast<const void*>(CL_Arcia_AttackEnter_00457190));
    *reinterpret_cast<uint32_t*>(desc + 0x58U) = cl_ptr32_encode(entries);
    *reinterpret_cast<uint32_t*>(actor + 0x1dc8U) = cl_ptr32_encode(desc);
    *reinterpret_cast<uint32_t*>(actor + 0x70cU) = cl_ptr32_encode(bank);
    *reinterpret_cast<int16_t*>(actor + 0x1e5cU) = -1;
    actor[0x1df9U] = 6U;
    CL_Actor_SetState(actor, 16U);
    for (uint8_t index = 6U; index <= 9U; ++index) {
      assert(actor[0x1df9U] == index && actor[0x1ec9U] == 1U);
      actor[0x1ec8U] = 0x46U;
      actor[0x716U] = 2U;
      *reinterpret_cast<uint16_t*>(actor + 0x1ec4U) = 1U;
      assert(CL_Player_CheckSwordHit(actor) == 1U);
      assert(actor[0x1df9U] == index + 1U);
      assert(actor[0x1ec7U] == index + 17U);
    }
    assert(actor[0x1df9U] == 10U && actor[0x1ec9U] == 0U);
  }

  // 0x00454f8f..0x00455038: launch waits for motion bit 1 and selects
  // the form-specific clip and vertical configuration.
  {
    alignas(16) uint8_t actor[0x2000] = {};
    uint8_t* menu = reinterpret_cast<uint8_t*>(cl_globals::g_MenuSlotData);
    uint8_t& form = menu[0x00ad2e91U - 0x00ad2a38U];
    const uint8_t saved_form = form;
    uint32_t* jump = reinterpret_cast<uint32_t*>(menu + (0x00ad53c8U - 0x00ad2a38U));
    uint32_t* alt_jump = reinterpret_cast<uint32_t*>(menu + (0x00ad5430U - 0x00ad2a38U));
    const uint32_t saved_jump[2] = {jump[0], jump[1]};
    const uint32_t saved_alt[2] = {alt_jump[0], alt_jump[1]};
    jump[0] = 0x3f000000U; jump[1] = 0x3e800000U;
    alt_jump[0] = 0x40000000U; alt_jump[1] = 0x3f800000U;
    form = 0U;
    *reinterpret_cast<float*>(actor + 0x1dd0) = 1.0f;
    CL_Arcia_State4Tick_00454e30(actor);
    assert(actor[0x1d9] == 0U);
    assert(fabsf(*reinterpret_cast<float*>(actor + 0x744) - 0.092f) < 0.00001f);
    actor[0x716] = 2U;
    CL_Arcia_State4Tick_00454e30(actor);
    assert(actor[0x1d9] == 1U && actor[0x1df6] == 1U && actor[0x1e1d] == 5U);
    assert(*reinterpret_cast<uint16_t*>(actor + 0x6a4) == 0x14U);
    assert(*reinterpret_cast<uint32_t*>(actor + 0x1f8) == jump[0]);
    assert(*reinterpret_cast<uint32_t*>(actor + 0x208) == jump[1]);
    actor[0x1d9] = 0U; form = 1U;
    CL_Arcia_State4Tick_00454e30(actor);
    assert(*reinterpret_cast<uint16_t*>(actor + 0x6a4) == 0x22cU);
    assert(*reinterpret_cast<uint32_t*>(actor + 0x1e8) == alt_jump[0]);
    assert(*reinterpret_cast<uint32_t*>(actor + 0x208) == alt_jump[1]);
    // 0x0045504a..0x0045508d: while ascending, latch jump input.
    const uint32_t saved_cfg0 = cl_globals::g_GameConfig[0];
    const uint32_t saved_cfg1 = cl_globals::g_GameConfig[1];
    cl_globals::g_GameConfig[0] = 0U;
    cl_globals::g_GameConfig[1] = 4U;
    *reinterpret_cast<uint32_t*>(actor + 0x1e74) = 4U;
    *reinterpret_cast<int16_t*>(actor + 0x1e5c) = -1;
    *reinterpret_cast<float*>(actor + 0x1f8) = -1.0f;
    CL_Arcia_State4Tick_00454e30(actor);
    assert(actor[0x1d9] == 1U && actor[0x1e1e] == 1U);
    cl_globals::g_GameConfig[0] = saved_cfg0;
    cl_globals::g_GameConfig[1] = saved_cfg1;
    jump[0] = saved_jump[0]; jump[1] = saved_jump[1];
    alt_jump[0] = saved_alt[0]; alt_jump[1] = saved_alt[1]; form = saved_form;
  }

  // 0x00455280..0x004552e6: form selects attack 13 or 14 only when
  // the airborne flag and the low-half configured input are both set.
  {
    alignas(16) uint8_t actor[0x2000] = {};
    alignas(16) uint8_t descriptor[0x60] = {};
    const auto no_op_entry = +[](void*) {};
    uint32_t entries[18] = {};
    entries[16] = cl_ptr32_encode(reinterpret_cast<const void*>(no_op_entry));
    *reinterpret_cast<uint32_t*>(descriptor + 0x58U) = cl_ptr32_encode(entries);
    *reinterpret_cast<uint32_t*>(actor + 0x1dc8) = cl_ptr32_encode(descriptor);
    uint8_t* menu = reinterpret_cast<uint8_t*>(cl_globals::g_MenuSlotData);
    uint8_t& form = menu[0x00ad2e91U - 0x00ad2a38U];
    const uint8_t saved_form = form;
    const uint32_t saved_config = cl_globals::g_GameConfig[0];
    cl_globals::g_GameConfig[0] = 0x00010002U;
    *reinterpret_cast<uint32_t*>(actor + 0x1e74) = 2U;
    assert(CL_Arcia_CheckAirAttack_00455280(actor) == 0U);
    actor[0x1df6] = 1U;
    *reinterpret_cast<uint32_t*>(actor + 0x1e74) = 0x10000U;
    assert(CL_Arcia_CheckAirAttack_00455280(actor) == 0U);
    *reinterpret_cast<uint32_t*>(actor + 0x1e74) = 2U;
    form = 0U;
    assert(CL_Arcia_CheckAirAttack_00455280(actor) == 1U);
    assert(actor[0x1df9] == 13U && actor[0x1df7] == 16U);
    form = 1U;
    assert(CL_Arcia_CheckAirAttack_00455280(actor) == 1U);
    assert(actor[0x1df9] == 14U && actor[0x1df7] == 16U);
    form = saved_form;
    cl_globals::g_GameConfig[0] = saved_config;
  }

  // 0x00457079..0x004570de: the leap begins at signed frame 30 and
  // stores the exact EXE acceleration word at +0x208.
  {
    alignas(16) uint8_t actor[0x2000] = {};
    alignas(16) uint8_t bone[0x200] = {};
    alignas(16) uint8_t camera[0x300] = {};
    const uint32_t saved_camera = cl_globals::g_ActiveCameraPtr;
    cl_globals::g_ActiveCameraPtr = cl_ptr32_encode(camera);
    *reinterpret_cast<uint32_t*>(actor + 0x2e4) = cl_ptr32_encode(bone);
    actor[0x1d9] = 1U;
    *reinterpret_cast<int16_t*>(actor + 0x6d8) = 29;
    CL_Enemy_TickLeapAttack00457010(actor);
    assert(actor[0x1d9] == 1U);
    *reinterpret_cast<uint16_t*>(actor + 0x1ec4) = 0U;
    *reinterpret_cast<int16_t*>(actor + 0x6d8) = 30;
    CL_Enemy_TickLeapAttack00457010(actor);
    assert(actor[0x1d9] == 2U && actor[0x1df6] == 1U);
    assert(*reinterpret_cast<uint32_t*>(actor + 0x208) == 0x3d430c24U);
    cl_globals::g_ActiveCameraPtr = saved_camera;
  }

  // 0x0048c9a1..0x0048c9c7: completion requires all three counts to be zero.
  {
    alignas(16) uint8_t work[0x500] = {};
    uint8_t task[0x20] = {};
    task[0x14] = 1U;
    assert(!CL_ArciaBeam_FinishIfEmpty0048c550(task, work, 1, 0));
    *reinterpret_cast<int16_t*>(work + 0x480) = -1;
    assert(!CL_ArciaBeam_FinishIfEmpty0048c550(task, work, 0, 0));
    *reinterpret_cast<int16_t*>(work + 0x480) = 0;
    assert(!CL_ArciaBeam_FinishIfEmpty0048c550(task, work, 0, 1));
    assert(task[0x14] == 1U);
    assert(CL_ArciaBeam_FinishIfEmpty0048c550(task, work, 0, 0));
    assert(task[0x14] == 3U);
  }

  // 0x00455fc6..0x00456032: entry falls through to the motion gate.
  {
    alignas(16) uint8_t actor[0x2000] = {};
    alignas(16) uint8_t bank[0x500] = {};
    *reinterpret_cast<uint32_t*>(bank + 0x36U * 4U) = 0x400U;
    *reinterpret_cast<uint32_t*>(bank + 0x37U * 4U) = 0x400U;
    *reinterpret_cast<uint32_t*>(bank + 0x400U) = 30U;
    *reinterpret_cast<uint32_t*>(actor + 0x70cU) = cl_ptr32_encode(bank);
    uint8_t* menu = reinterpret_cast<uint8_t*>(cl_globals::g_MenuSlotData);
    uint8_t& cursor = menu[0x00ad2e9fU - 0x00ad2a38U];
    const uint8_t saved_cursor = cursor;
    actor[0x1e47] = 0x81U;
    actor[0x1df6] = 9U;
    actor[0x1e1c] = 7U;
    CL_Arcia_Attack2_00455f80(actor);
    assert(actor[0x1e47] == 0x85U && actor[0x1df6] == 0U && actor[0x1e1c] == 0U);
    assert(actor[0x1d9] == 1U && actor[0x1e11] == 1U && cursor == 1U);
    assert(*reinterpret_cast<uint16_t*>(actor + 0x6a4) == 0x236U);
    assert(*reinterpret_cast<float*>(actor + 0x1e88) == 256.0f);
    assert(*reinterpret_cast<float*>(actor + 0x1e8c) == 140.0f);
    assert(cl_ptr32_decode<void>(*reinterpret_cast<uint32_t*>(actor + 0x1c8)) ==
           reinterpret_cast<void*>(CL_Arcia_Attack2Cleanup_00456470));
    uint8_t& held = menu[0x00ad2eb0U - 0x00ad2a38U];
    uint8_t& form = menu[0x00ad2e91U - 0x00ad2a38U];
    const uint8_t saved_held = held, saved_form = form;
    actor[0x1d9] = 2U;
    held = 0U; form = 0U;
    CL_Arcia_Attack2_00455f80(actor);
    assert(actor[0x1d9] == 3U && cursor == 0U);
    assert(*reinterpret_cast<uint16_t*>(actor + 0x6a4) == 0x23aU);
    actor[0x1d9] = 2U; form = 1U;
    CL_Arcia_Attack2_00455f80(actor);
    assert(*reinterpret_cast<uint16_t*>(actor + 0x6a4) == 0x23cU);
    held = saved_held; form = saved_form;
    cursor = saved_cursor;
  }

  // 0x00456470..0x00456484: cleanup clears bit 10 and the cursor byte.
  {
    alignas(16) uint8_t actor[0x2000] = {};
    uint8_t* menu = reinterpret_cast<uint8_t*>(cl_globals::g_MenuSlotData);
    uint8_t& cursor = menu[0x00ad2e9fU - 0x00ad2a38U];
    const uint8_t saved_cursor = cursor;
    cursor = 2U;
    *reinterpret_cast<uint16_t*>(actor + 0x1e46) = 0xffffU;
    *reinterpret_cast<uint32_t*>(actor + 0x1c8) =
        cl_ptr32_encode(reinterpret_cast<void*>(CL_Arcia_Attack2Cleanup_00456470));
    CL_Player_ResetAttackSubstateAndInvokeHook(actor);
    assert(*reinterpret_cast<uint16_t*>(actor + 0x1e46) == 0xfbffU);
    assert(cursor == 0U && *reinterpret_cast<uint32_t*>(actor + 0x1c8) == 0U);
    cursor = saved_cursor;
  }

  // 0x00456690..0x0045669b: cleanup preserves other combat flag bits.
  {
    alignas(16) uint8_t actor[0x2000] = {};
    actor[0x1e46] = 0x25U;
    *reinterpret_cast<uint32_t*>(actor + 0x1c8) =
        cl_ptr32_encode(reinterpret_cast<void*>(CL_Arcia_Attack4Cleanup_00456690));
    CL_Player_ResetAttackSubstateAndInvokeHook(actor);
    assert(actor[0x1e46] == 0xa5U);
    assert(*reinterpret_cast<uint32_t*>(actor + 0x1c8) == 0U);
  }

  // 0x00456d3a..0x00456d6f: direction wraps before selecting the combo.
  {
    alignas(16) uint8_t actor[0x2000] = {};
    alignas(16) uint8_t descriptor[0x60] = {};
    const auto no_op_entry = +[](void*) {};
    uint32_t entries[18] = {};
    entries[16] = cl_ptr32_encode(reinterpret_cast<const void*>(no_op_entry));
    *reinterpret_cast<uint32_t*>(descriptor + 0x58U) = cl_ptr32_encode(entries);
    *reinterpret_cast<uint32_t*>(actor + 0x1dc8) = cl_ptr32_encode(descriptor);
    actor[0x1d9] = 1U;
    *reinterpret_cast<float*>(actor + 0x1e60) = 0.0f;
    CL_Arcia_Attack16_00456c60(actor);
    assert(actor[0x1df7] == 16U && actor[0x1df9] == 0x13U);
    assert(*reinterpret_cast<uint16_t*>(actor + 0x1e1c) == 0x21cU);
    actor[0x1d9] = 1U;
    *reinterpret_cast<float*>(actor + 0x1e60) = 1.57079637f;
    CL_Arcia_Attack16_00456c60(actor);
    assert(actor[0x1df9] == 0x12U);
    assert(*reinterpret_cast<uint16_t*>(actor + 0x1e1c) == 0x218U);
    actor[0x1d9] = 1U; actor[0x1ecc] = 1U;
    actor[0x1df9] = 9U;
    CL_Arcia_Attack16_00456c60(actor);
    assert(actor[0x1df9] == 9U && actor[0x1d9] == 1U);
  }

  // 0x00456c3f..0x00456c50: recovery waits while the unsigned counter is
  // at most 40 and returns to idle when it exceeds 40.
  {
    alignas(16) uint8_t actor[0x2000] = {};
    alignas(16) uint8_t desc[0x60] = {};
    const auto no_op_entry = +[](void*) {};
    uint32_t entries[18] = {};
    entries[0] = cl_ptr32_encode(reinterpret_cast<const void*>(no_op_entry));
    *reinterpret_cast<uint32_t*>(desc + 0x58U) = cl_ptr32_encode(entries);
    *reinterpret_cast<uint32_t*>(actor + 0x1dc8) = cl_ptr32_encode(desc);
    actor[0x1d9] = 2U;
    actor[0x1df7] = 16U;
    actor[0x1ecd] = 40U;
    CL_Enemy_TickAirRecovery00456bb0(actor);
    assert(actor[0x1df7] == 16U);
    *reinterpret_cast<uint16_t*>(actor + 0x1ec4) = 0U;
    actor[0x1ecd] = 41U;
    CL_Enemy_TickAirRecovery00456bb0(actor);
    assert(actor[0x1df7] == 0U);
  }

  // 0x00456e70..0x00456e8b returns immediately after initializing attack 17;
  // 0x00456e49..0x00456e6e accepts any nonzero completion flag.
  {
    alignas(16) uint8_t actor[0x2000] = {};
    alignas(16) uint8_t desc[0x60] = {};
    const auto no_op_entry = +[](void*) {};
    uint32_t entries[18] = {};
    entries[0] = cl_ptr32_encode(reinterpret_cast<const void*>(no_op_entry));
    *reinterpret_cast<uint32_t*>(desc + 0x58U) = cl_ptr32_encode(entries);
    *reinterpret_cast<uint32_t*>(actor + 0x1dc8) = cl_ptr32_encode(desc);
    uint8_t* menu = reinterpret_cast<uint8_t*>(cl_globals::g_MenuSlotData);
    uint8_t& form = menu[0x00ad2e91U - 0x00ad2a38U];
    const uint8_t saved_form = form;
    form = 1U; actor[0x1ecc] = 1U;
    CL_Player_StateSkill20cTick(actor);
    assert(form == 0U && actor[0x1d9] == 1U);
    assert(*reinterpret_cast<uint16_t*>(actor + 0x6a4) == 0x20cU);
    actor[0x1df7] = 16U;
    actor[0x716] = 1U;
    CL_Player_StateSkill20cTick(actor);
    assert(actor[0x1ecc] == 0U && actor[0x1df7] == 0U);
    assert(*reinterpret_cast<uint16_t*>(actor + 0x1ec0) == 0x222U);
    form = saved_form;
  }

  // 0x00456ff2..0x00457009 selects the requested clip; 0x00456fd5
  // tests completion bit 1, not just a nonzero completion byte.
  {
    alignas(16) uint8_t actor[0x2000] = {};
    alignas(16) uint8_t desc[0x60] = {};
    const auto no_op_entry = +[](void*) {};
    uint32_t entries[18] = {};
    entries[0] = cl_ptr32_encode(reinterpret_cast<const void*>(no_op_entry));
    *reinterpret_cast<uint32_t*>(desc + 0x58U) = cl_ptr32_encode(entries);
    *reinterpret_cast<uint32_t*>(actor + 0x1dc8) = cl_ptr32_encode(desc);
    *reinterpret_cast<uint16_t*>(actor + 0x1e1c) = 0x21eU;
    actor[0x1ecc] = 1U;
    CL_Player_StateCustomClipTick(actor);
    assert(actor[0x1d9] == 1U);
    assert(*reinterpret_cast<uint16_t*>(actor + 0x6a4) == 0x21eU);
    actor[0x1df7] = 16U; actor[0x716] = 1U;
    CL_Player_StateCustomClipTick(actor);
    assert(actor[0x1ecc] == 1U && actor[0x1df7] == 16U);
    *reinterpret_cast<uint16_t*>(actor + 0x1ec4) = 0U;
    actor[0x716] = 2U;
    CL_Player_StateCustomClipTick(actor);
    assert(actor[0x1ecc] == 0U && actor[0x1df7] == 0U);
  }

  // 0x0045693b..0x00456974: attack 11 initializes clip 0x20c and
  // falls through to the animation-end transition in the same tick.
  {
    alignas(16) uint8_t actor[0x2000] = {};
    alignas(16) uint8_t desc[0x60] = {};
    const auto no_op_entry = +[](void*) {};
    uint32_t entries[18] = {};
    entries[0] = cl_ptr32_encode(reinterpret_cast<const void*>(no_op_entry));
    *reinterpret_cast<uint32_t*>(desc + 0x58U) = cl_ptr32_encode(entries);
    alignas(16) uint8_t bank[0x200] = {};
    for (uint32_t i = 0; i < 14U; ++i)
      *reinterpret_cast<uint32_t*>(bank + i * 4U) = 0x100U;
    *reinterpret_cast<uint32_t*>(actor + 0x1dc8) = cl_ptr32_encode(desc);
    *reinterpret_cast<uint32_t*>(actor + 0x70c) = cl_ptr32_encode(bank);
    actor[0x1df6] = 1U;
    actor[0x1ecc] = 1U;
    CL_Unk00456900(actor);
    assert(actor[0x1df6] == 0U && actor[0x1d9] == 1U);
    assert(*reinterpret_cast<uint16_t*>(actor + 0x6a4) == 0x20cU);
    assert(actor[0x1ecc] == 1U);
    actor[0x1d9] = 0U;
    *reinterpret_cast<uint32_t*>(actor + 0x70c) = 0U;
    actor[0x1df7] = 16U;
    CL_Unk00456900(actor);
    assert(actor[0x1ecc] == 0U && actor[0x1df7] == 0U);
    assert(*reinterpret_cast<uint16_t*>(actor + 0x1ec0) == 0x222U);
  }

  // 0x0045682c..0x0045688f: attack 10 has unsigned and signed frame checks.
  {
    alignas(16) uint8_t actor[0x2000] = {};
    actor[0x1d9] = 1U;
    *reinterpret_cast<uint16_t*>(actor + 0x6d8) = 49U;
    CL_Arcia_Attack10_004567b0(actor);
    assert(actor[0x1d9] == 1U);
    *reinterpret_cast<uint16_t*>(actor + 0x6d8) = 50U;
    *reinterpret_cast<uint16_t*>(actor + 0x1ec4) = 0U;
    CL_Arcia_Attack10_004567b0(actor);
    assert(actor[0x1d9] == 6U);
    actor[0x1d9] = 1U;
    *reinterpret_cast<uint16_t*>(actor + 0x6d8) = 0xffffU;
    *reinterpret_cast<uint16_t*>(actor + 0x1ec4) = 0U;
    CL_Arcia_Attack10_004567b0(actor);
    assert(actor[0x1d9] == 1U);
  }

  // 0x0045572c and 0x0045580e: signed frame thresholds differ by direction.
  {
    alignas(16) uint8_t actor[0x2000] = {};
    uint8_t* menu = reinterpret_cast<uint8_t*>(cl_globals::g_MenuSlotData);
    uint8_t& form = menu[0x00ad2e91U - 0x00ad2a38U];
    const uint8_t saved_form = form;
    form = 0U; actor[0x1d9] = 1U; actor[0x1df6] = 1U;
    *reinterpret_cast<int16_t*>(actor + 0x6d8) = 3;
    CL_Arcia_State8Tick_00455530(actor);
    assert(actor[0x1d9] == 1U);
    *reinterpret_cast<int16_t*>(actor + 0x6d8) = 4;
    CL_Arcia_State8Tick_00455530(actor);
    assert(actor[0x1d9] == 2U && actor[0x1df6] == 1U);
    actor[0x1e1c] = 1U; actor[0x1d9] = 1U;
    *reinterpret_cast<int16_t*>(actor + 0x6d8) = -1;
    CL_Arcia_State8Tick_00455530(actor);
    assert(actor[0x1d9] == 1U);
    *reinterpret_cast<int16_t*>(actor + 0x6d8) = 3;
    CL_Arcia_State8Tick_00455530(actor);
    assert(actor[0x1d9] == 2U);
    form = 1U; actor[0x1e1c] = 0U; actor[0x1d9] = 1U; actor[0x1df6] = 1U;
    *reinterpret_cast<int16_t*>(actor + 0x6d8) = 27;
    CL_Arcia_State8Tick_00455530(actor);
    assert(actor[0x1df6] == 1U);
    *reinterpret_cast<int16_t*>(actor + 0x6d8) = 29;
    CL_Arcia_State8Tick_00455530(actor);
    assert(actor[0x1df6] == 3U);
    form = saved_form;
  }

  // 0x004553c3..0x00455425: state 4 chooses standing or directed launch.
  {
    alignas(16) uint8_t actor[0x2000] = {};
    uint8_t* menu = reinterpret_cast<uint8_t*>(cl_globals::g_MenuSlotData);
    const uint8_t saved_form = menu[0x00ad2e91U - 0x00ad2a38U];
    uint32_t* forward = reinterpret_cast<uint32_t*>(menu + (0x00ad5438U - 0x00ad2a38U));
    uint32_t* turn = reinterpret_cast<uint32_t*>(menu + (0x00ad543cU - 0x00ad2a38U));
    const uint32_t saved_forward = *forward, saved_turn = *turn;
    *forward = 0x3f000000U; *turn = 0x40000000U;
    menu[0x00ad2e91U - 0x00ad2a38U] = 1U;
    *reinterpret_cast<int16_t*>(actor + 0x1ce) = -1;
    *reinterpret_cast<uint16_t*>(actor + 0x1e5c) = 0xffffU;
    *reinterpret_cast<uint32_t*>(actor + 0x744) = 0x3f400000U;
    CL_Arcia_State4Enter_00455390(actor);
    assert(actor[0x1e1c] == 0U && *reinterpret_cast<uint32_t*>(actor + 0x1dd0) == 0x3f400000U);
    *reinterpret_cast<uint16_t*>(actor + 0x1e5c) = 2U;
    *reinterpret_cast<uint32_t*>(actor + 0x1e60) = 0x40400000U;
    CL_Arcia_State4Enter_00455390(actor);
    assert(actor[0x1e1c] == 1U && *reinterpret_cast<uint32_t*>(actor + 0x1dd4) == 0x40400000U);
    assert(*reinterpret_cast<uint32_t*>(actor + 0x200) == 0x3f000000U);
    assert(*reinterpret_cast<uint32_t*>(actor + 0x210) == 0x40000000U);
    assert(*reinterpret_cast<uint16_t*>(actor + 0x6a4) == 0x12U);
    menu[0x00ad2e91U - 0x00ad2a38U] = saved_form;
    *forward = saved_forward; *turn = saved_turn;
  }

  // 0x00455c90..0x00455cc8: toggle form and choose its transition clip.
  {
    alignas(16) uint8_t actor[0x2000] = {};
    alignas(16) uint8_t bank[0x200] = {};
    alignas(16) uint8_t bone[0x200] = {};
    alignas(16) uint8_t camera[0x300] = {};
    const uint32_t saved_camera = cl_globals::g_ActiveCameraPtr;
    cl_globals::g_ActiveCameraPtr = cl_ptr32_encode(camera);
    *reinterpret_cast<uint32_t*>(actor + 0x2e4) = cl_ptr32_encode(bone);
    for (uint32_t i = 0; i < 8U; ++i)
      *reinterpret_cast<uint32_t*>(bank + i * 4U) = 0x100U;
    *reinterpret_cast<uint32_t*>(actor + 0x70c) = cl_ptr32_encode(bank);
    uint8_t* menu = reinterpret_cast<uint8_t*>(cl_globals::g_MenuSlotData);
    uint8_t& form = menu[0x00ad2e91U - 0x00ad2a38U];
    const uint8_t saved_form = form;
    form = 0U;
    actor[0x1df6] = 3U; actor[0x1ecc] = 2U;
    CL_Player_ToggleLegionAssistMode00455c90(actor);
    assert(form == 1U && actor[0x1df6] == 0U && actor[0x1ecc] == 0U);
    assert(*reinterpret_cast<uint16_t*>(actor + 0x6a4) == 0x28U);
    CL_Player_ToggleLegionAssistMode00455c90(actor);
    assert(form == 0U && *reinterpret_cast<uint16_t*>(actor + 0x6a4) == 0x2cU);
    form = saved_form;
    cl_globals::g_ActiveCameraPtr = saved_camera;
  }

  // 0x00455d5b..0x00455d89: falling copies all four velocity words.
  {
    alignas(16) uint8_t actor[0x2000] = {};
    for (uint32_t i = 0; i < 4U; ++i)
      *reinterpret_cast<uint32_t*>(actor + 0x1e4U + i * 4U) = 0x3f000000U + i;
    CL_Player_StateFallInit(actor);
    for (uint32_t i = 0; i < 4U; ++i)
      assert(*reinterpret_cast<uint32_t*>(actor + 0x1f4U + i * 4U) == 0x3f000000U + i);
    assert(actor[0x1df6] == 1U);
    assert(*reinterpret_cast<uint16_t*>(actor + 0x6a4) == 0x16U);
  }

  // 0x004559a0..0x00455a1a: state 8 selects row 2 and retains previous yaw.
  {
    alignas(16) uint8_t actor[0x2000] = {};
    uint8_t* menu = reinterpret_cast<uint8_t*>(cl_globals::g_MenuSlotData);
    const uint8_t saved_form = menu[0x00ad2e91U - 0x00ad2a38U];
    menu[0x00ad2e91U - 0x00ad2a38U] = 1U;
    actor[0x1e1c] = 2U;
    actor[0x1df8] = 1U;
    *reinterpret_cast<uint32_t*>(actor + 0x1dd0) = 0x3f800000U;
    CL_Arcia_State8Enter_004559a0(actor);
    assert(actor[0x1ec7] == 58U);
    assert(*reinterpret_cast<uint16_t*>(actor + 0x6a4) == 574U);
    assert(*reinterpret_cast<uint32_t*>(actor + 0x1dd4) == 0x3f800000U);
    assert(*reinterpret_cast<uint32_t*>(actor + 0x744) == 0x3f800000U);
    assert(*reinterpret_cast<uint32_t*>(actor + 0x208) == 0x3dc8b439U);
    menu[0x00ad2e91U - 0x00ad2a38U] = saved_form;
  }

  // 0x00455a60..0x00455af2: state 9 preserves scaled knockback and selects the form clip.
  {
    alignas(16) uint8_t actor[0x2000] = {};
    uint8_t* menu = reinterpret_cast<uint8_t*>(cl_globals::g_MenuSlotData);
    const uint8_t saved_form = menu[0x00ad2e91U - 0x00ad2a38U];
    const uint32_t saved_gravity = *reinterpret_cast<uint32_t*>(menu + (0x00ad53ccU - 0x00ad2a38U));
    *reinterpret_cast<uint32_t*>(menu + (0x00ad53ccU - 0x00ad2a38U)) = 0x3f400000U;
    *reinterpret_cast<float*>(actor + 0x1e4) = 2.0f;
    *reinterpret_cast<float*>(actor + 0x1ec) = -4.0f;
    menu[0x00ad2e91U - 0x00ad2a38U] = 0U;
    CL_Arcia_State9Enter_00455a60(actor);
    assert(actor[0x1df6] == 1U && actor[0x1ecc] == 0U);
    assert(*reinterpret_cast<float*>(actor + 0x1f4) == 2.0f * 1.000499963760376f);
    assert(*reinterpret_cast<float*>(actor + 0x1fc) == -4.0f * 1.000499963760376f);
    assert(*reinterpret_cast<uint32_t*>(actor + 0x208) == 0x3f400000U);
    assert(*reinterpret_cast<uint16_t*>(actor + 0x6a4) == 0x16U);
    menu[0x00ad2e91U - 0x00ad2a38U] = 1U;
    CL_Arcia_State9Enter_00455a60(actor);
    assert(*reinterpret_cast<uint16_t*>(actor + 0x6a4) == 0x22eU);
    menu[0x00ad2e91U - 0x00ad2a38U] = saved_form;
    *reinterpret_cast<uint32_t*>(menu + (0x00ad53ccU - 0x00ad2a38U)) = saved_gravity;
  }

  // 0x00453bed..0x00453cb7: attack row 30 selects cape clips 602/604.
  {
    alignas(16) uint8_t actor[0x2000] = {};
    alignas(16) uint8_t bank[0x400] = {};
    *reinterpret_cast<uint32_t*>(actor + 0x70c) = cl_ptr32_encode(bank);
    actor[0x1ec7] = 30U;
    actor[0x1ecc] = 1U;
    CL_Player_TickCapeMotionLayer(actor);
    assert(*reinterpret_cast<uint16_t*>(actor + 0x6a4) == 602U);
    assert(actor[0x1ecc] == 2U);
    actor[0x1ecb] = 1U;
    actor[0x1ecc] = 1U;
    CL_Player_TickCapeMotionLayer(actor);
    assert(*reinterpret_cast<uint16_t*>(actor + 0x6a4) == 604U);
  }

  // 0x00453c11..0x00453c73 and 0x00453cc7..0x00453ceb: cape reset,
  // unsigned 23-frame decay threshold, and saturating byte counter.
  {
    alignas(16) uint8_t actor[0x2000] = {};
    alignas(16) uint8_t cape[0x920] = {};
    *reinterpret_cast<uint32_t*>(actor + 0x2ec) = cl_ptr32_encode(cape);
    *reinterpret_cast<float*>(cape + 0x10) = 1.0f;
    *reinterpret_cast<float*>(cape + 0x14) = 2.0f;
    *reinterpret_cast<float*>(cape + 0x90c) = 4.0f;
    *reinterpret_cast<float*>(cape + 0x910) = -8.0f;
    CL_Player_TickCapeMotionLayer(actor);
    assert(*reinterpret_cast<uint32_t*>(cape + 0x10) == 0U);
    assert(*reinterpret_cast<uint32_t*>(cape + 0x14) == 0U);
    assert(*reinterpret_cast<uint32_t*>(cape + 0x90c) == 0U);
    assert(*reinterpret_cast<uint32_t*>(cape + 0x910) == 0U);
    *reinterpret_cast<float*>(cape + 0x90c) = 4.0f;
    *reinterpret_cast<float*>(cape + 0x910) = -8.0f;
    actor[0x1ecc] = 2U;
    actor[0x1ecd] = 21U;
    CL_Player_TickCapeMotionLayer(actor);
    assert(actor[0x1ecd] == 22U);
    assert(*reinterpret_cast<float*>(cape + 0x90c) == 4.0f);
    CL_Player_TickCapeMotionLayer(actor);
    assert(actor[0x1ecd] == 23U);
    assert(*reinterpret_cast<float*>(cape + 0x10) == 4.0f * 0.88f);
    assert(*reinterpret_cast<float*>(cape + 0x90c) == 4.0f * 0.88f);
    assert(*reinterpret_cast<float*>(cape + 0x14) == -8.0f * 0.88f);
    assert(*reinterpret_cast<float*>(cape + 0x910) == -8.0f * 0.88f);
    actor[0x1ecd] = 0xffU;
    CL_Player_TickCapeMotionLayer(actor);
    assert(actor[0x1ecd] == 0xffU);
  }

  // 0x00455da0..0x00455db9: state 14 waits for motion completion.
  {
    alignas(16) uint8_t actor[0x2000] = {};
    alignas(4) uint8_t desc[0x60] = {};
    const auto no_op_entry = +[](void*) {};
    uint32_t entries[1] = {cl_ptr32_encode(reinterpret_cast<const void*>(no_op_entry))};
    *reinterpret_cast<uint32_t*>(desc + 0x58U) = cl_ptr32_encode(entries);
    *reinterpret_cast<uint32_t*>(actor + 0x1dc8) = cl_ptr32_encode(desc);
    actor[0x1df7] = 14U;
    CL_Actor_SpWaitAnimEnd00455da0(actor);
    assert(actor[0x1df7] == 14U);
    actor[0x716] = 1U;
    CL_Actor_SpWaitAnimEnd00455da0(actor);
    assert(actor[0x1df7] == 0U);
  }

  // 0x00455dc5..0x00455ddb: state 14 entry resets the attack,
  // clears airborne movement and selects clip 2.
  {
    alignas(16) uint8_t actor[0x2000] = {};
    actor[0x1df6] = 1U;
    *reinterpret_cast<uint16_t*>(actor + 0x1ec4) = 17U;
    for (size_t off = 0x1f4U; off <= 0x210U; off += 4U)
      *reinterpret_cast<uint32_t*>(actor + off) = 0x3f800000U;
    CL_Player_StateEmoteClip2Init(actor);
    assert(actor[0x1df6] == 0U);
    assert(*reinterpret_cast<uint16_t*>(actor + 0x1ec4) == 0U);
    assert(*reinterpret_cast<uint16_t*>(actor + 0x6a4) == 2U);
    for (size_t off = 0x1f4U; off <= 0x210U; off += 4U)
      assert(*reinterpret_cast<uint32_t*>(actor + off) == 0U);
  }

  // 0x00455bd4..0x00455bf6: the state 11 timer is gated and 16-bit.
  {
    alignas(16) uint8_t actor[0x2000] = {};
    alignas(4) uint8_t desc[0x60] = {};
    const auto no_op_entry = +[](void*) {};
    uint32_t entries[11] = {};
    entries[10] = cl_ptr32_encode(reinterpret_cast<const void*>(no_op_entry));
    *reinterpret_cast<uint32_t*>(desc + 0x58U) = cl_ptr32_encode(entries);
    *reinterpret_cast<uint32_t*>(actor + 0x1dc8) = cl_ptr32_encode(desc);
    *reinterpret_cast<uint16_t*>(actor + 0x1e0a) = 2U;
    CL_Arcia_State11Tick_00455bd0(actor);
    assert(*reinterpret_cast<uint16_t*>(actor + 0x1e08) == 0xffffU);
    assert(*reinterpret_cast<uint16_t*>(actor + 0x1e0a) == 2U);
    *reinterpret_cast<uint16_t*>(actor + 0x1e0c) = 1U;
    CL_Arcia_State11Tick_00455bd0(actor);
    assert(*reinterpret_cast<uint16_t*>(actor + 0x1e0a) == 1U);
    CL_Arcia_State11Tick_00455bd0(actor);
    assert(*reinterpret_cast<uint16_t*>(actor + 0x1e0a) == 0U);
    assert(actor[0x1df7] == 10U);
    actor[0x1df7] = 11U;
    CL_Arcia_State11Tick_00455bd0(actor);
    assert(*reinterpret_cast<uint16_t*>(actor + 0x1e0a) == 0xffffU);
    assert(actor[0x1df7] == 10U);
  }

  // 0x0047b8c7..0x0047b8f0 divides by the descriptor byte even when it is zero.
  {
    alignas(16) uint8_t actor[0x2000] = {}, target[0x2000] = {}, desc[0x70] = {}, work[0x50] = {};
    uint32_t entries[13] = {};
    auto entry = +[](void*) {};
    entries[12] = cl_ptr32_encode(reinterpret_cast<const void*>(entry));
    *reinterpret_cast<uint32_t*>(desc + 0x58) = cl_ptr32_encode(entries);
    *reinterpret_cast<uint32_t*>(actor + 0x1dc8) = cl_ptr32_encode(desc);
    actor[0x1e11] = 1U;
    *reinterpret_cast<float*>(target + 0x750) = 100.0f;
    uint8_t* pool = reinterpret_cast<uint8_t*>(cl_globals::g_HudSpritePoolB);
    uint8_t saved[8]; memcpy(saved, pool + 12U, sizeof(saved));
    const uint32_t handle = 0x101U;
    *reinterpret_cast<uint32_t*>(pool + 12U) = handle;
    *reinterpret_cast<uint32_t*>(pool + 16U) = cl_ptr32_encode(target);
    *reinterpret_cast<uint32_t*>(work + 0x48) = handle;
    uint8_t* player_work = reinterpret_cast<uint8_t*>(cl_globals::g_PlayerWorkVars);
    uint8_t saved_turn[4]; memcpy(saved_turn, player_work + 0x21cU, 4U);
    uint8_t saved_duration[2]; memcpy(saved_duration, player_work + 0x234U, 2U);
    assert(CL_Player_CheckLockOnTurn(actor, work) == 1U);
    assert(std::isinf(*reinterpret_cast<float*>(player_work + 0x21cU)));
    assert(*reinterpret_cast<uint16_t*>(player_work + 0x234U) == 0U);
    // 0x0047b90a..0x0047b935 synchronizes all three yaw fields.
    alignas(16) uint8_t model[0xac] = {};
    *reinterpret_cast<uint32_t*>(actor + 0x288U) = cl_ptr32_encode(model);
    *reinterpret_cast<float*>(actor + 0x744U) = -1.5707963f;
    actor[0x1df7] = 0U;
    assert(CL_Player_CheckLockOnTurn(actor, work) == 0U);
    assert(*reinterpret_cast<float*>(model + 0xa8U) == *reinterpret_cast<float*>(actor + 0x744U));
    assert(*reinterpret_cast<float*>(actor + 0x1dd4U) == *reinterpret_cast<float*>(actor + 0x744U));
    memcpy(player_work + 0x21cU, saved_turn, 4U);
    memcpy(player_work + 0x234U, saved_duration, 2U);
    memcpy(pool + 12U, saved, sizeof(saved));
  }

  // 0x0047e636 and 0x0047e64d use the target directly in both steering modes.
  {
    for (int mode = 0; mode < 2; ++mode) {
      const pid_t child = fork();
      assert(child >= 0);
      if (child == 0) {
        const struct rlimit no_core = {0, 0};
        setrlimit(RLIMIT_CORE, &no_core);
        alignas(16) uint8_t actor[0x800] = {};
        CL_Legion_SteerYaw(actor, mode);
        _exit(0);
      }
      int status = 0;
      assert(waitpid(child, &status, 0) == child);
      assert(WIFSIGNALED(status));
      assert(WTERMSIG(status) == SIGSEGV || WTERMSIG(status) == SIGBUS);
    }
  }

  // 0x0047bc76..0x0047bc87 increments in 32 bits before clamping.
  {
    alignas(16) uint8_t actor[0x2000] = {};
    int16_t max_hp = 32767;
    *reinterpret_cast<uint32_t*>(actor + 0x1e2cU) = cl_ptr32_encode(&max_hp);
    *reinterpret_cast<int16_t*>(actor + 0x1e0cU) = 32767;
    actor[0x1dbU] = 1U;
    uint8_t* menu = reinterpret_cast<uint8_t*>(cl_globals::g_MenuSlotData);
    uint8_t saved_boss[4]; memcpy(saved_boss, menu + (0x00ad6144U - 0x00ad2a38U), 4U);
    const uint8_t saved_cutscene = menu[0x00ad6384U - 0x00ad2a38U];
    memset(menu + (0x00ad6144U - 0x00ad2a38U), 0, 4U);
    menu[0x00ad6384U - 0x00ad2a38U] = 0U;
    uint8_t* timer = reinterpret_cast<uint8_t*>(cl_globals::g_PlayerWorkVars) + 0x238U;
    uint8_t saved_timer[4]; memcpy(saved_timer, timer, 4U);
    *reinterpret_cast<int32_t*>(timer) = 2;
    CL_Player_IdleRegenTick_0047bbe0(actor);
    assert(*reinterpret_cast<int16_t*>(actor + 0x1e0cU) == 32767);
    // 0x0047bc95 phase 2 does not read the descriptor; phase 1 does.
    *reinterpret_cast<uint32_t*>(actor + 0x1e2cU) = 0U;
    actor[0x1dbU] = 2U;
    *reinterpret_cast<int32_t*>(timer) = 2;
    CL_Player_IdleRegenTick_0047bbe0(actor);
    assert(*reinterpret_cast<int32_t*>(timer) == 1);
    const pid_t child = fork();
    assert(child >= 0);
    if (child == 0) {
      const struct rlimit no_core = {0, 0};
      setrlimit(RLIMIT_CORE, &no_core);
      actor[0x1dbU] = 1U;
      CL_Player_IdleRegenTick_0047bbe0(actor);
      _exit(0);
    }
    int child_status = 0;
    assert(waitpid(child, &child_status, 0) == child);
    assert(WIFSIGNALED(child_status));
    assert(WTERMSIG(child_status) == SIGSEGV || WTERMSIG(child_status) == SIGBUS);
    memcpy(timer, saved_timer, 4U);
    memcpy(menu + (0x00ad6144U - 0x00ad2a38U), saved_boss, 4U);
    menu[0x00ad6384U - 0x00ad2a38U] = saved_cutscene;
  }

  // 0x00453dd8..0x00453df3: Arcia idle cancels its fidget for a
  // pending layer motion, otherwise decrements the 16-bit timer.
  {
    alignas(16) uint8_t actor[0x2000] = {};
    actor[0x1d9] = 1U;
    actor[0x1ecc] = 1U;
    *reinterpret_cast<uint16_t*>(actor + 0x1e0a) = 2U;
    CL_Arcia_IdleTick_00453d80(actor);
    assert(actor[0x1d9] == 0U);
    assert(*reinterpret_cast<uint16_t*>(actor + 0x1e0a) == 2U);
    actor[0x1d9] = 1U;
    actor[0x1ecc] = 0U;
    *reinterpret_cast<uint16_t*>(actor + 0x1ec4) = 0U;
    CL_Arcia_IdleTick_00453d80(actor);
    assert(actor[0x1d9] == 1U);
    assert(*reinterpret_cast<uint16_t*>(actor + 0x1e0a) == 1U);
  }

  if (argc == 2 && strcmp(argv[1], "--regression-7") == 0) {
    test_ch2_regressions();
#ifdef CL_HAS_AGY_FIDELITY
  test_agy_fidelity();
#endif
    return 0;
  }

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
  FILE* cpc_f = cl_host::open_data("model/cpc/y002.cpc");
  if (!cpc_f) cpc_f = cl_host::open_data("model/cpc/y002.cpc");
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
  if (FILE* gcs_probe = cl_host::open_data("BG/G01.GCS")) {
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
    FILE* cf = cl_host::open_data("model/cpc/y002.cpc");
    if (!cf) cf = cl_host::open_data("model/cpc/y002.cpc");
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
        CL_Cloth_InitArcia_00434270(act);
        void* arcia_nodes_v = nullptr;
        CL_Cloth_GetDebugState(nullptr, &arcia_nodes_v, nullptr);
        auto* arcia_nodes = static_cast<uint8_t*>(arcia_nodes_v);
        float seam_before[4]; memcpy(seam_before, arcia_nodes + 50 * 0x68, sizeof(seam_before));
        g_mock_draw_calls = 0;
        CL_Cloth_RenderArcia_00434640(act, 0);
        assert(g_mock_draw_calls == 2);
        assert(memcmp(seam_before, arcia_nodes + 50 * 0x68, sizeof(seam_before)) == 0);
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
        uint8_t cam_bak[sizeof(cl_globals::g_CameraWorkBuf)]{}, p0_bak[0x2000]{};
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

        // 0x004e44fc..0x004e450d: Arcia camera lock uses slot stride 0x12a4.
        // Put opposite flags at the EXE and old-port addresses to detect aliasing.
        {
          setup_cam19(-15.0f, -145.0f, -474.5f, 1.57f, -0.84f);
          const uint8_t old_preset = cam19[0xeaU];
          const uint16_t old_cid = *reinterpret_cast<uint16_t*>(p0_mut + 0x1ceU);
          const uint8_t old_slot = p0_mut[0x20U], old_lock = p0_mut[0x1e11U];
          const uint32_t old_buttons = *reinterpret_cast<uint32_t*>(p0_mut + 0x1e6cU);
          uint8_t& right = menu_u8[(0x00ad2e9fU - 0x00ad2a38U) + 0x12a4U];
          uint8_t& wrong = menu_u8[(0x00ad2e9fU - 0x00ad2a38U) + 0x450U];
          uint8_t& base = menu_u8[0x00ad2e9fU - 0x00ad2a38U];
          uint8_t& base_form = menu_u8[0x00ad2e91U - 0x00ad2a38U];
          uint8_t& slot_form = menu_u8[(0x00ad2e91U - 0x00ad2a38U) + 0x12a4U];
          const uint8_t old_right = right, old_wrong = wrong;
          const uint8_t old_base = base, old_base_form = base_form, old_slot_form = slot_form;
          uint16_t effect; memcpy(&effect, cl_globals::g_EffectMgrWork + 0x0cU, 2U);
          const uint16_t zero = 0U, arcia = 1U;
          memcpy(cl_globals::g_EffectMgrWork + 0x0cU, &zero, 2U);
          memcpy(p0_mut + 0x1ceU, &arcia, 2U);
          p0_mut[0x1e11U] = 1U;
          memset(p0_mut + 0x1e6cU, 0, 4U);
          cam19[0xeaU] = 0xffU;
          p0_mut[0x20U] = 0U; base = 1U; base_form = 0U;
          CL_Camera_UpdateFollow();
          float expected11; memcpy(&expected11, cam19 + 0x110U, 4U);
          base = 0U;
          CL_Camera_UpdateFollow();
          float expected9; memcpy(&expected9, cam19 + 0x110U, 4U);
          assert(expected11 != expected9);
          p0_mut[0x20U] = 1U; slot_form = 0U;
          right = 1U; wrong = 0U;
          CL_Camera_UpdateFollow();
          assert(cam19[0xd8U] == 1U);
          float preset11; memcpy(&preset11, cam19 + 0x110U, 4U);
          right = 0U; wrong = 1U;
          CL_Camera_UpdateFollow();
          assert(cam19[0xd8U] == 0U);
          float preset9; memcpy(&preset9, cam19 + 0x110U, 4U);
          assert(preset11 == expected11 && preset9 == expected9);
          // 0x004e4529..0x004e4537: an effect override clears Arcia's
          // cursor lock even when the configured lock button is held.
          const uint16_t one = 1U;
          const uint32_t lock_button = cl_globals::g_GameConfig[3] & 0xffffU;
          assert(lock_button != 0U);
          memcpy(p0_mut + 0x1e6cU, &lock_button, 4U);
          right = 1U;
          memcpy(cl_globals::g_EffectMgrWork + 0x0cU, &one, 2U);
          CL_Camera_UpdateFollow();
          assert(cam19[0xd8U] == 0U);
          memcpy(cl_globals::g_EffectMgrWork + 0x0cU, &zero, 2U);
          CL_Camera_UpdateFollow();
          assert(cam19[0xd8U] == 1U);
          // 0x004e4456..0x004e446e uses character-specific target height;
          // 0x004e4821..0x004e486c selects Arcia form preset per slot.
          p0_mut[0x20U] = 0U; base = 0U; base_form = 1U;
          CL_Camera_UpdateFollow();
          float expected10; memcpy(&expected10, cam19 + 0x110U, 4U);
          float target_y; memcpy(&target_y, cam19 + 0x04U, 4U);
          assert(target_y == -155.0f);
          assert(expected10 != expected9 && expected10 != expected11);
          p0_mut[0x20U] = 1U; right = 0U; slot_form = 1U;
          base_form = 0U;
          CL_Camera_UpdateFollow();
          float preset10; memcpy(&preset10, cam19 + 0x110U, 4U);
          assert(preset10 == expected10);
          const uint16_t sieg = 0U;
          memcpy(p0_mut + 0x1ceU, &sieg, 2U);
          CL_Camera_UpdateFollow();
          memcpy(&target_y, cam19 + 0x04U, 4U);
          assert(target_y == -158.0f);
          right = old_right; wrong = old_wrong; base = old_base;
          base_form = old_base_form; slot_form = old_slot_form; cam19[0xeaU] = old_preset;
          memcpy(cl_globals::g_EffectMgrWork + 0x0cU, &effect, 2U);
          memcpy(p0_mut + 0x1ceU, &old_cid, 2U);
          p0_mut[0x20U] = old_slot; p0_mut[0x1e11U] = old_lock;
          memcpy(p0_mut + 0x1e6cU, &old_buttons, 4U);
        }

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
        float max_idle_goal_dist = 0.0f;
        // 0x0047e3c3 compares horizontal goal distance with 64.0f [0x005915a4];
        // 0x0047e3d3..0x0047e3e5 sets this unit's follow bit in [0x00ad2eaf].
        // 0x0047e242..0x0047e276 consumes it and enters state 16/substate 5.
        const uint8_t follow_bit = static_cast<uint8_t>(1U << (th0[0x21] & 0x1fU));
        const auto follow_pending = [&]() {
          return (menu_u8[0x00ad2eafU - 0x00ad2a38U] & follow_bit) != 0U;
        };
        constexpr float goal_leash = 64.0f;
        // 0x0047e1f7 compares distance to Sieg with [0x005c76c0 + model*4].
        // Thanatos slot 0x29 maps to model 0 (checked above): [0x005c76c0] = 256.0f.
        constexpr float teleport_distance = 256.0f;
        // Exercise the actual producer and consumer separately: 00465db0 calls
        // both in one idle tick, so the bit need not survive to the frame boundary.
        // Scratch actor uses a no-op entry to isolate state selection from
        // species animation callbacks; the live actor/combat fixture is untouched.
        {
          alignas(16) uint8_t probe[0x2000] = {};
          uint32_t desc[24] = {};
          uint32_t enter[32] = {};
          const auto no_op_entry = +[](void*) {};
          enter[16] = cl_decomp::cl_ptr32_encode(reinterpret_cast<const void*>(no_op_entry));
          desc[22] = cl_decomp::cl_ptr32_encode(enter);
          const uint32_t desc_h = cl_decomp::cl_ptr32_encode(desc);
          memcpy(probe + 0x1dc8U, &desc_h, 4U);
          memcpy(probe + 0x1ceU, &th_slot, 2U);
          probe[0x21] = th0[0x21];
          uint8_t& flags = menu_u8[0x00ad2eafU - 0x00ad2a38U];
          const uint8_t saved_flags = flags;
          for (float distance : {64.0f, 65.0f}) {
            flags = static_cast<uint8_t>(saved_flags & ~follow_bit);
            memcpy(probe + 0x254U, &distance, 4U);
            CL_Legion_StepMoveToGoal(probe, 0.0008f, 0.9f, 0.9f);
            assert(follow_pending() == (distance > goal_leash));
            // Next consuming tick: 0047e242..276 clears the bit and selects 16/5.
            assert(CL_Legion_CheckFollowTrigger(probe) == (distance > goal_leash ? 1U : 0U));
            assert(!follow_pending());
            if (distance > goal_leash) {
              assert(probe[0x1df7] == 16U && probe[0x1df9] == 5U);
            }
          }
          // 0047e1af skips actors already in state16. 0047e206 branches on
          // strictly >256; 0047e20b..212 starts the teleport/return state (16/5),
          // rather than changing position immediately in this helper.
          for (float distance : {teleport_distance, teleport_distance + 1.0f}) {
            probe[0x1df7] = 0U;
            probe[0x1df9] = 0U;
            const float x = *reinterpret_cast<const float*>(p0_u8 + 0x750U) + distance;
            memcpy(probe + 0x750U, &x, 4U);
            memcpy(probe + 0x758U, p0_u8 + 0x758U, 4U);
            const bool over = distance > teleport_distance;
            assert(CL_Legion_CheckTeleportToPlayer(probe) == (over ? 1U : 0U));
            assert((probe[0x1df7] == 16U && probe[0x1df9] == 5U) == over);
          }
          flags = saved_flags;
        }
        float min_origin_dist = 1e9f;
        int strike_cycles = 0;
        int idle_frames = 0;
        int sub5_frames = 0;
        bool in_strike = false;
        bool goal_updated = false;
        bool return_due = false;
        int follow_returns = 0;
        for (int f = 0; f < 460; ++f) {
          CL_SelectRenderCmdPtr(); CL_ClearDrawQueuesFront();
          CL_Combat_UpdateActive();
          if (return_due) {
            assert(th0[0x1df7] == 16U && th0[0x1df9] == 5U);
            assert(!follow_pending());
            ++follow_returns;
          }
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
            const float d_goal = sqrtf((tx - gx) * (tx - gx) + (tz - gz) * (tz - gz));
            if (d_goal > max_idle_goal_dist) max_idle_goal_dist = d_goal;
            // Collision can move an idle unit beyond 64 after its AI tick.
            // Its next idle tick runs 00465db0: 0047e390 sets the follow bit,
            // then 0047e230 consumes it in that same tick and enters 16/5.
            return_due = d_goal > goal_leash || follow_pending();
          }
          if (st != 0U) return_due = follow_pending();
          // No unhandled >256 excursion: the original selects return/teleport
          // state 16/5 at the next consuming tick, not an immediate position snap.
          if (d_sieg > teleport_distance && st != 16U) return_due = true;
          if (st == 16U && sub == 5U) {
            ++sub5_frames;
          }
        }
        assert(!return_due); // do not leave the last frame's obligation unchecked
        assert(follow_returns > 0);
        assert(strike_cycles >= 2);
        assert(idle_frames >= 60);
        assert(goal_updated);
        // 0047dd00 transforms formation coordinates relative to Sieg and resolves
        // walls; it supplies no 150-unit exclusion circle around world origin.
        // Retain the actual regression (no snap to world origin).
        assert(min_origin_dist > 0.0f);
        assert(max_dist_sieg <= teleport_distance);
        assert(sub5_frames > 0);
        printf("[test] Task (E) Thanatos multi-enemy leash OK (strikes=%d idle_f=%d sub5=%d max_d=%.1f idle_d=%.1f idle_goal_d=%.1f follow_returns=%d min_orig=%.1f)!\n",
               strike_cycles, idle_frames, sub5_frames, max_dist_sieg, max_idle_dist, max_idle_goal_dist, follow_returns, min_origin_dist);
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
              // 0x00502550: 0xff is only a no-init sentinel for native AI.
              // ALG actors pass it to 0x004fd730, which installs a null PC.
              p[10] = (sid == 0x10U) ? 0xffU : 0U;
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
            // Descriptor +0x70 contains one pushbox, including boss descriptors.
            assert(boss0[0x1e21] == 1U && boss9[0x1e21] == 1U);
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

          // Regression 4: cid 0x31 (E004.CPC) sp_disp + AI handlers non-NoOp, drop-in clip, bone matrices & movement
          {
            const uintptr_t saved_dev = cl_globals::g_D3DDeviceGlobal;
            cl_globals::g_D3DDeviceGlobal = reinterpret_cast<uintptr_t>(&g_mock_dev);
            std::vector<uint8_t> saved_mc(sizeof(cl_globals::g_MissionConfigWork));
            std::vector<uint8_t> saved_desc(sizeof(cl_globals::g_Unk005cc7f8));
            std::vector<uint8_t> saved_menu(sizeof(cl_globals::g_MenuSlotData));
            memcpy(saved_mc.data(), cl_globals::g_MissionConfigWork, saved_mc.size());
            memcpy(saved_desc.data(), cl_globals::g_Unk005cc7f8, saved_desc.size());
            memcpy(saved_menu.data(), cl_globals::g_MenuSlotData, saved_menu.size());
            const uint32_t saved_phase = cl_globals::g_GameUpdatePhase;
            cl_globals::g_GameUpdatePhase = 0U;

            CL_ActorList_Reset();
            uint8_t* mc = reinterpret_cast<uint8_t*>(cl_globals::g_MissionConfigWork);
            memset(mc, 0, 0x1c0U);
            mc[0x0e] = 0U;   // Sieg
            mc[0x10] = 39U;  // Valid arena with flat ground collision
            mc[0x13] = 100U;
            const uint16_t hp200 = 200U;
            memcpy(mc + 0x58U, &hp200, 2U);
            memcpy(mc + 0x5aU, &hp200, 2U);
            memcpy(mc + 0x1aU, &hp200, 2U);
            *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(cl_globals::g_MenuSlotData) + 0x3e0U) = 0U;
            *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(cl_globals::g_MenuSlotData) + 0x3e2U) = 0U;
            for (int i = 0; i < 3; ++i) {
              CL_Combat_InitArenaState();
            }
            *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(cl_globals::g_MenuSlotData) + 0x3e4U) = 0U;
            *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(cl_globals::g_MenuSlotData) + 0x3e6U) = 0U;
            for (int stp = 0; stp < 16; ++stp) {
              if (CL_Combat_LoadPhaseStep() != 0U) break;
            }

            CL_Enemy_EnsureActorDescs();
            const uint32_t noop_va = cl_decomp::cl_ptr32_encode(reinterpret_cast<const void*>(CL_NoOp_00405ba0));
            const uint8_t* desc31 = cl_decomp::cl_ptr32_decode<const uint8_t>(cl_globals::g_Unk005cc7f8[0x31U]);
            assert(desc31 != nullptr);
            uint32_t sp_disp31 = 0U, init_ptr31 = 0U, tick_ptr31 = 0U;
            memcpy(&init_ptr31, desc31 + 0x58U, 4U);
            memcpy(&tick_ptr31, desc31 + 0x5cU, 4U);
            memcpy(&sp_disp31, desc31 + 0x68U, 4U);
            assert(sp_disp31 != 0U && sp_disp31 != noop_va);
            const uint32_t* init31 = cl_decomp::cl_ptr32_decode<const uint32_t>(init_ptr31);
            const uint32_t* tick31 = cl_decomp::cl_ptr32_decode<const uint32_t>(tick_ptr31);
            assert(init31 != nullptr && tick31 != nullptr);
            for (int idx : {0, 1, 2, 3, 8, 16}) {
              assert(init31[idx] != 0U && init31[idx] != noop_va);
              assert(tick31[idx] != 0U && tick31[idx] != noop_va);
            }

            assert(CL_Cpc_LoadSlot(0x31) != 0U);
            uint8_t test_spawner[0xc0] = {};
            const uint32_t qlo = 0x76543210U, qhi = 0xfedcba98U;
            memcpy(test_spawner + 0x50U, &qlo, 4U);
            memcpy(test_spawner + 0x54U, &qhi, 4U);
            uint8_t ent16[16] = {};
            ent16[6] = 0x31U;
            ent16[10] = 0U;  // ALG: keep the callback installed at initialization.
            ent16[13] = 7U;

            uint8_t* act = reinterpret_cast<uint8_t*>(CL_Enemy_Spawn(test_spawner, 1, ent16));
            assert(act != nullptr);
            uint8_t* p0 = reinterpret_cast<uint8_t*>(cl_globals::g_Player0Buf);
            float px = 0.0f, py = 0.0f, pz = 0.0f;
            memcpy(&px, p0 + 0x750U, 4U);
            memcpy(&py, p0 + 0x754U, 4U);
            memcpy(&pz, p0 + 0x758U, 4U);
            float ez = pz - 90.0f;
            memcpy(act + 0x750U, &px, 4U);
            memcpy(act + 0x754U, &py, 4U);
            memcpy(act + 0x758U, &ez, 4U);

            act[0x1df9] = 0U;  // substate = 0 (DropInAndLand)
            CL_Actor_SetState(act, 0x10U);
            CL_Enemy_TickMain(act);
            CL_Cpc_AdvanceMotionBlend(act);
            CL_Actor_UpdateBoneMatrices(act);

            uint16_t mid = 0xffffU;
            memcpy(&mid, act + 0x6a4U, 2U);
            uint32_t ev_p = 0U;
            memcpy(&ev_p, act + 0x6c8U, 4U);
            assert(mid == 0x0224U);
            assert(act[0x6b2] == 1U);
            assert(ev_p != 0U);
            assert(act[0x71c] == 21U);

            const uint32_t* bone_nodes32 = reinterpret_cast<const uint32_t*>(act + 0x2e4U);
            float bone_norm = 0.0f;
            for (uint8_t bi = 0; bi < act[0x71c]; ++bi) {
              const uint8_t* bn = cl_decomp::cl_ptr32_decode<const uint8_t>(bone_nodes32[bi]);
              assert(bn != nullptr);
              float mat[16]{};
              memcpy(mat, bn + 0xc0U, 64U);
              for (int k = 0; k < 16; ++k) {
                assert(std::isfinite(mat[k]));
                bone_norm += fabsf(mat[k]);
              }
            }
            assert(bone_norm > 1.0f);

            bool exited_state16 = false;
            for (int f = 0; f < 240; ++f) {
              CL_Enemy_TickMain(act);
              CL_Cpc_AdvanceMotionBlend(act);
              CL_Actor_UpdateBoneMatrices(act);
              if (act[0x1df7] != 0x10U) {
                exited_state16 = true;
                break;
              }
            }
            assert(exited_state16 && act[0x1df7] == 0U);

            for (uint8_t st : {2U, 3U}) {
              CL_Actor_SetState(act, st);
              CL_Enemy_TickMain(act);
              CL_Cpc_AdvanceMotionBlend(act);
              CL_Actor_UpdateBoneMatrices(act);
              uint16_t st_mid = 0xffffU;
              memcpy(&st_mid, act + 0x6a4U, 2U);
              assert(st_mid != 0xffffU && act[0x6b2] == 1U);
            }

            // sub = 10 (0x004677a0, used by G02.GCS waves [2]/[3] via P31.ALG states 0x95/0x96)
            act[0x1df9] = 10U;
            CL_Actor_SetState(act, 0x10U);
            CL_Enemy_TickMain(act);
            CL_Cpc_AdvanceMotionBlend(act);
            CL_Actor_UpdateBoneMatrices(act);
            uint16_t mid10 = 0xffffU;
            memcpy(&mid10, act + 0x6a4U, 2U);
            uint32_t ev10 = 0U;
            memcpy(&ev10, act + 0x6c8U, 4U);
            assert(mid10 == 0x021cU && act[0x6b2] == 1U && ev10 != 0U);
            bool exited_sub10 = false;
            for (int f = 0; f < 240; ++f) {
              CL_Enemy_TickMain(act);
              CL_Cpc_AdvanceMotionBlend(act);
              CL_Actor_UpdateBoneMatrices(act);
              if (act[0x1df7] == 0U) {
                exited_sub10 = true;
                break;
              }
            }
            assert(exited_sub10 && act[0x1df7] == 0U);

            // sub = 15 (0x004681a0, used by P31.ALG states 0x7a/0x8b)
            act[0x1df9] = 15U;
            CL_Actor_SetState(act, 0x10U);
            bool ok_sub15 = false;
            for (int f = 0; f < 240; ++f) {
              CL_Enemy_TickMain(act);
              CL_Cpc_AdvanceMotionBlend(act);
              CL_Actor_UpdateBoneMatrices(act);
              if (act[0x1df7] == 0U) {
                ok_sub15 = true;
                break;
              }
            }
            if (!ok_sub15) {
              uint16_t mid15 = 0xffffU;
              memcpy(&mid15, act + 0x6a4U, 2U);
              ok_sub15 = (act[0x1da] > 0U && mid15 != 0xffffU);
            }
            assert(ok_sub15);

            // Render E004.CPC LOD0 scene model and confirm draw calls are submitted
            uint32_t cur_mdl_h = 0U;
            memcpy(&cur_mdl_h, act + 0x2008U, 4U);
            assert(cur_mdl_h != 0U);
            void* e004_sm = cl_decomp::cl_ptr32_decode<void>(cur_mdl_h);
            assert(e004_sm != nullptr);
            g_mock_dip_calls = 0;
            CL_Scene_RenderModel(e004_sm);
            CL_Scene_ClearRenderFlags(e004_sm);
            assert(g_mock_dip_calls > 0);

            CL_Stage_ClearRenderLists(2);
            CL_ActorList_Reset();
            CL_Hud_Shutdown();
            cl_globals::g_D3DDeviceGlobal = saved_dev;
            cl_globals::g_GameUpdatePhase = saved_phase;
            memcpy(cl_globals::g_MenuSlotData, saved_menu.data(), saved_menu.size());
            memcpy(cl_globals::g_Unk005cc7f8, saved_desc.data(), saved_desc.size());
            memcpy(cl_globals::g_MissionConfigWork, saved_mc.data(), saved_mc.size());
            printf("[test] Regression 4 (cid 0x31 E004 sp_disp, drop-in clip 0x0224, FK bones & movement) OK!\n");
            fflush(stdout);
          }

          // Regression 5: all 50 active stage cids have 0 unresolved handlers + 5 late-stage boss/enemy smoke ticks
          {
            const uintptr_t saved_dev = cl_globals::g_D3DDeviceGlobal;
            cl_globals::g_D3DDeviceGlobal = reinterpret_cast<uintptr_t>(&g_mock_dev);
            std::vector<uint8_t> saved_mc(sizeof(cl_globals::g_MissionConfigWork));
            std::vector<uint8_t> saved_desc(sizeof(cl_globals::g_Unk005cc7f8));
            std::vector<uint8_t> saved_menu(sizeof(cl_globals::g_MenuSlotData));
            memcpy(saved_mc.data(), cl_globals::g_MissionConfigWork, saved_mc.size());
            memcpy(saved_desc.data(), cl_globals::g_Unk005cc7f8, saved_desc.size());
            memcpy(saved_menu.data(), cl_globals::g_MenuSlotData, saved_menu.size());
            const uint32_t saved_phase = cl_globals::g_GameUpdatePhase;
            cl_globals::g_GameUpdatePhase = 0U;

            CL_Enemy_EnsureActorDescs();
            for (uint16_t slot = 0x03U; slot < 0x80U; ++slot) {
              if (cl_globals::g_Unk005cc7f8[slot] != 0U) {
                const uint8_t* desc = cl_decomp::cl_ptr32_decode<const uint8_t>(cl_globals::g_Unk005cc7f8[slot]);
                assert(desc != nullptr);
                uint32_t w27 = 0U;
                memcpy(&w27, desc + 0x6cU, 4U);
                if (slot == 0x18U) {
                  assert(w27 != 0U);
                  const uint32_t* hooks = cl_decomp::cl_ptr32_decode<const uint32_t>(w27);
                  assert(hooks != nullptr);
                  assert(hooks[3] != 0U);
                  assert(cl_decomp::cl_ptr32_decode<void>(hooks[3]) != nullptr);
                } else {
                  assert(w27 == 0U);
                }
              }
            }
            static const uint16_t kStageCids[50] = {
              0x10U, 0x11U, 0x12U, 0x13U, 0x14U, 0x15U, 0x16U, 0x17U, 0x18U, 0x19U,
              0x1aU, 0x1cU, 0x1eU, 0x31U, 0x32U, 0x33U, 0x34U, 0x35U, 0x37U, 0x38U,
              0x39U, 0x3aU, 0x3bU, 0x3cU, 0x3fU, 0x41U, 0x42U, 0x43U, 0x45U, 0x4aU,
              0x4cU, 0x4dU, 0x4eU, 0x4fU, 0x50U, 0x51U, 0x52U, 0x59U, 0x5bU, 0x5cU,
              0x5dU, 0x5eU, 0x6cU, 0x6dU, 0x6eU, 0x6fU, 0x72U, 0x74U, 0x76U, 0x7aU
            };
            for (uint16_t cid : kStageCids) {
              assert(cl_globals::g_Unk005cc7f8[cid] != 0U);
              assert(CL_Enemy_CountUnresolvedHandlers(cid) == 0U);
            }
            static const uint32_t kPhaseVas[7] = {
              0x005c8ee8U, 0x005caa68U, 0x005ca9b8U, 0x005c8cd8U, 0x005c8d88U, 0x005c9a98U, 0x005c9938U
            };
            for (uint32_t pva : kPhaseVas) {
              const uint32_t* dw = reinterpret_cast<const uint32_t*>(CL_Enemy_GetRelocatedDescByVa(pva));
              assert(dw != nullptr);
              for (int wi : { 17, 19, 20, 21, 22, 23, 24, 25, 26, 27 }) {
                assert(dw[wi] < 0x00401000U || dw[wi] > 0x005e2000U);
              }
              assert(dw[27] == 0U);
              assert(cl_decomp::cl_ptr32_decode<const void>(dw[22]) != nullptr);
              assert(cl_decomp::cl_ptr32_decode<const void>(dw[23]) != nullptr);
            }

            // 0x00460240 switches Flawed between 0x005c8cd8 and 0x005c8d88.
            // EXE descriptor bytes agree except +0x7c: 3000.0f versus 10.0f.
            const auto* flawed_active = static_cast<const uint32_t*>(CL_Enemy_GetRelocatedDescByVa(0x005c8cd8U));
            const auto* flawed_passive = static_cast<const uint32_t*>(CL_Enemy_GetRelocatedDescByVa(0x005c8d88U));
            assert(flawed_active != flawed_passive);
            for (size_t i = 0; i < 44U; ++i) {
              if (i == 22U || i == 23U || i == 24U || i == 25U || i == 31U) continue;
              assert(flawed_active[i] == flawed_passive[i]);
            }
            assert(flawed_active[31] == 0x453b8000U && flawed_passive[31] == 0x41200000U);
            // 0x0046024d..0x00460276 installs both the descriptor and its
            // +0x70 collision data pointer on each transition.
            alignas(4) uint8_t flawed_actor[0x1e2c] = {};
            for (int mode : {1, 0, 1}) {
              CL_Enemy_SetAnimTables00460240(flawed_actor, mode);
              const auto* expected = mode == 1 ? flawed_active : flawed_passive;
              const uint32_t desc_handle = *reinterpret_cast<uint32_t*>(flawed_actor + 0x1dc8);
              const uint32_t sphere_handle = *reinterpret_cast<uint32_t*>(flawed_actor + 0x1e28);
              assert(cl_decomp::cl_ptr32_decode<const void>(desc_handle) == expected);
              assert(cl_decomp::cl_ptr32_decode<const void>(sphere_handle) ==
                     reinterpret_cast<const uint8_t*>(expected) + 0x70U);
            }
            for (size_t i : {22U, 23U, 24U, 25U}) {
              const auto* a = cl_decomp::cl_ptr32_decode<const uint32_t>(flawed_active[i]);
              const auto* b = cl_decomp::cl_ptr32_decode<const uint32_t>(flawed_passive[i]);
              const size_t count = i < 24U ? 18U : 10U;
              for (size_t j = 0; j < count; ++j) assert(a[j] == b[j]);
            }

            CL_ActorList_Reset();
            uint8_t* mc = reinterpret_cast<uint8_t*>(cl_globals::g_MissionConfigWork);
            memset(mc, 0, 0x1c0U);
            mc[0x0e] = 0U;   // Sieg
            mc[0x10] = 39U;  // Valid arena with flat ground collision
            mc[0x13] = 100U;
            const uint16_t hp200 = 200U;
            memcpy(mc + 0x58U, &hp200, 2U);
            memcpy(mc + 0x5aU, &hp200, 2U);
            memcpy(mc + 0x1aU, &hp200, 2U);
            *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(cl_globals::g_MenuSlotData) + 0x3e0U) = 0U;
            *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(cl_globals::g_MenuSlotData) + 0x3e2U) = 0U;
            for (int i = 0; i < 3; ++i) {
              CL_Combat_InitArenaState();
            }
            *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(cl_globals::g_MenuSlotData) + 0x3e4U) = 0U;
            *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(cl_globals::g_MenuSlotData) + 0x3e6U) = 0U;
            for (int stp = 0; stp < 16; ++stp) {
              if (CL_Combat_LoadPhaseStep() != 0U) break;
            }

            uint8_t* p0 = reinterpret_cast<uint8_t*>(cl_globals::g_Player0Buf);
            float px = 0.0f, py = 0.0f, pz = 0.0f;
            memcpy(&px, p0 + 0x750U, 4U);
            memcpy(&py, p0 + 0x754U, 4U);
            memcpy(&pz, p0 + 0x758U, 4U);

            static const uint16_t kSmokeCids[7] = { 0x19U, 0x14U, 0x17U, 0x18U, 0x50U, 0x0bU, 0x12U };
            for (uint16_t cid : kSmokeCids) {
              assert(CL_Cpc_LoadSlot(cid) != 0U);
              if (cid == 0x0bU) continue; // Preloaded for B002 (0x12) sub-actor spawn.
              uint8_t test_spawner[0xc0] = {};
              const uint32_t qlo = 0x76543210U, qhi = 0xfedcba98U;
              memcpy(test_spawner + 0x50U, &qlo, 4U);
              memcpy(test_spawner + 0x54U, &qhi, 4U);
              uint8_t ent16[16] = {};
              ent16[6] = static_cast<uint8_t>(cid);
              ent16[10] = 0U;  // Valid for ALG and native actors.
              ent16[13] = 7U;

              uint8_t* act = reinterpret_cast<uint8_t*>(CL_Enemy_Spawn(test_spawner, 1, ent16));
              assert(act != nullptr);
              float ez = pz - 120.0f;
              memcpy(act + 0x750U, &px, 4U);
              memcpy(act + 0x754U, &py, 4U);
              memcpy(act + 0x758U, &ez, 4U);

              act[0x1df9] = 0U;
              CL_Actor_SetState(act, 0x10U);
              for (int f = 0; f < 30; ++f) {
                CL_Enemy_TickMain(act);
                CL_Actors_SyncDesc6C();
                CL_Cpc_AdvanceMotionBlend(act);
                CL_Actor_UpdateBoneMatrices(act);
              }
              assert(act[0x71c] > 0U);
              const uint32_t* bone_nodes32 = reinterpret_cast<const uint32_t*>(act + 0x2e4U);
              float bone_norm = 0.0f;
              for (uint8_t bi = 0; bi < act[0x71c]; ++bi) {
                const uint8_t* bn = cl_decomp::cl_ptr32_decode<const uint8_t>(bone_nodes32[bi]);
                assert(bn != nullptr);
                float mat[16]{};
                memcpy(mat, bn + 0xc0U, 64U);
                for (int k = 0; k < 16; ++k) {
                  assert(std::isfinite(mat[k]));
                  bone_norm += fabsf(mat[k]);
                }
              }
              assert(bone_norm > 1.0f);
              if (cid == 0x12U) {
                // Regression: B002 (Final Boss body) sp_disp 0x0043aaa0 must call
                // CL_Cpc_SetMotionClip(act, 0) unconditionally so bn[2..9] receive their
                // clip-0 skeletal offsets (~ -143 Y) and the body towers above the floor
                // instead of sitting 143 units underground.
                assert(act[0x71c] >= 4U);
                const uint8_t* bn2 = cl_decomp::cl_ptr32_decode<const uint8_t>(bone_nodes32[2]);
                const uint8_t* bn3 = cl_decomp::cl_ptr32_decode<const uint8_t>(bone_nodes32[3]);
                float bn2_local_y = 0.0f, bn2_world_y = 0.0f, bn3_world_y = 0.0f;
                memcpy(&bn2_local_y, bn2 + 0x24U, 4U);
                memcpy(&bn2_world_y, bn2 + 0xf4U, 4U);
                memcpy(&bn3_world_y, bn3 + 0xf4U, 4U);
                assert(bn2_local_y < -100.0f);
                assert(bn2_world_y < 0.0f);
                assert(bn3_world_y < -20.0f);
              }
              if (cid == 0x50U) {
                // Verify Hatred grab state safely aborts on OOB (>=128) or ungrabbable targets, starts on 0x7aU, and aborts on null callback
                std::vector<uint8_t> grab_actor(0x2100U, 0U);
                std::vector<uint8_t> dummy_tgt(0x2100U, 0U);
                uint8_t* pw = reinterpret_cast<uint8_t*>(cl_globals::g_PlayerWorkVars);
                uint32_t saved_grab_h = 0U;
                memcpy(&saved_grab_h, pw + (0x006814c0U - 0x00681320U), 4U);

                const uint32_t h_dummy = CL_Handle_Alloc(dummy_tgt.data());
                memcpy(grab_actor.data() + 0x284U, &h_dummy, 4U);

                const uint16_t c80 = 0x80U;
                memcpy(dummy_tgt.data() + 0x1ceU, &c80, 2U);
                grab_actor[0x1daU] = 0U;
                CL_Legion_GrabExecState0045d160(grab_actor.data());
                assert(grab_actor[0x1daU] == 3U);

                const uint16_t c7c = 0x7cU;
                memcpy(dummy_tgt.data() + 0x1ceU, &c7c, 2U);
                grab_actor[0x1daU] = 0U;
                CL_Legion_GrabExecState0045d160(grab_actor.data());
                assert(grab_actor[0x1daU] == 3U);

                const uint16_t c7a = 0x7aU;
                memcpy(dummy_tgt.data() + 0x1ceU, &c7a, 2U);
                grab_actor[0x1daU] = 0U;
                CL_Legion_GrabExecState0045d160(grab_actor.data());
                assert(grab_actor[0x1daU] == 1U);
                CL_Handle_Free(h_dummy);

                const uint32_t h50 = CL_Handle_Alloc(act);
                memcpy(grab_actor.data() + 0x284U, &h50, 4U);
                grab_actor[0x1daU] = 2U;
                memset(pw + (0x006814c0U - 0x00681320U), 0, 4U);
                CL_Legion_GrabExecState0045d160(grab_actor.data());
                assert(grab_actor[0x1daU] == 3U);
                memcpy(pw + (0x006814c0U - 0x00681320U), &saved_grab_h, 4U);
                CL_Handle_Free(h50);
              }
            }

            CL_Stage_ClearRenderLists(2);
            CL_ActorList_Reset();
            CL_Hud_Shutdown();
            cl_globals::g_D3DDeviceGlobal = saved_dev;
            cl_globals::g_GameUpdatePhase = saved_phase;
            memcpy(cl_globals::g_MenuSlotData, saved_menu.data(), saved_menu.size());
            memcpy(cl_globals::g_Unk005cc7f8, saved_desc.data(), saved_desc.size());
            memcpy(cl_globals::g_MissionConfigWork, saved_mc.data(), saved_mc.size());
            printf("[test] Regression 5 (all 50 stage cids resolved + 5 late-stage boss/enemy smoke ticks) OK!\n");
            fflush(stdout);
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
            // Optional isolated capture of the 2000-frame Bug #21 sweep.
            const char* sweep_trace = getenv("CL_SWEEP_TRACE");
            uint8_t* mc21 = reinterpret_cast<uint8_t*>(cl_globals::g_MissionConfigWork);
            memset(mc21, 0, 0x1c0U);
            mc21[0x0e] = 0U;  // Sieg
            mc21[0x10] = 1U;  // ST01
            mc21[0x06] = 0U;
            mc21[0x07] = 6U;
            uint8_t* msd21 = reinterpret_cast<uint8_t*>(cl_globals::g_MenuSlotData);
            *reinterpret_cast<uint16_t*>(msd21 + 0x3e0U) = 0U;
            *reinterpret_cast<uint16_t*>(msd21 + 0x3e2U) = 0U;
            // 00422090: sub0/1 only increment and return (004220a1).
            // Tick through both before the sub2 reset at 004220a9.
            for (int init = 0; init < 3; ++init) CL_Combat_InitArenaState();
            *reinterpret_cast<uint16_t*>(msd21 + 0x3e4U) = 0U;
            *reinterpret_cast<uint16_t*>(msd21 + 0x3e6U) = 0U;
            // Drive 00421200 through its real loading transition. Calling
            // 00421430 directly leaves state0, which resets the step and loads
            // a second time with cached P00 but the ALG cursor reset to its base.
            for (int stp = 0; stp < 64 &&
                 *reinterpret_cast<uint16_t*>(msd21 + 0x3e2U) == 0U; ++stp) {
              CL_SelectRenderCmdPtr(); CL_ClearDrawQueuesFront();
              CL_Combat_UpdateActive();
            }
            assert(*reinterpret_cast<uint16_t*>(msd21 + 0x3e2U) == 1U);
            if (sweep_trace) {
              CL_TraceClose();
              setenv("CL_TRACE_OUT", sweep_trace, 1);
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
              // 00506d19..00506d47: Start skips only an original skippable
              // cutscene (bit80). Keep the full movement budget for the route.
              cl_globals::g_PadBtnTrigArr[0] = (msd21[0x394cU] & 0x80U) ? 0x0800U : 0U;
              CL_SelectRenderCmdPtr(); CL_ClearDrawQueuesFront();
              CL_Combat_UpdateActive();
              float nx = rd_f(p0, 0x750U), ny = rd_f(p0, 0x754U), nz = rd_f(p0, 0x758U);
              if (getenv("CL_AUDIT_SWEEP")) fprintf(stderr,"R2 FRAME %d wp=%zu pos=%f,%f,%f st=%u->%u cutscene=%u input_mode=%u\n", f,wp_i,nx,ny,nz,pst,p0[0x1df7],msd21[0x394cU],msd21[0x39b2U]);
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
            cl_globals::g_PadBtnTrigArr[0] = 0U;
            cl_globals::g_PadStickAngle[1] = -1;
            printf("[test] Bug #21 ST01 run sweep OK (wp=%zu/7 unexpected_jumps=%d backs=%d end=(%.1f,%.1f,%.1f))!\n",
                   wp_i, unexpected_jumps, backs, rd_f(p0, 0x750U), rd_f(p0, 0x754U), rd_f(p0, 0x758U));
            if (sweep_trace) CL_TraceClose();
            assert(wp_i >= 6U && unexpected_jumps == 0 && backs == 0);
            if (sweep_trace) return 0; // Dedicated sweep process; no subsequent fixtures.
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

  // Fog-free blended effects selection: every gate must hold, including known GL states.
  {
    using cl_vita::d3d8_use_blended_no_fog_shader;
    assert(d3d8_use_blended_no_fog_shader(false, true, 0, 0.0f, 1, 0));
    assert(!d3d8_use_blended_no_fog_shader(true, true, 0, 0.0f, 1, 0));
    assert(!d3d8_use_blended_no_fog_shader(false, false, 0, 0.0f, 1, 0));
    for (int fs_kind : {1, 2, 3}) {
      assert(!d3d8_use_blended_no_fog_shader(false, true, fs_kind, 0.0f, 1, 0));
    }
    assert(!d3d8_use_blended_no_fog_shader(false, true, 0, 1.0f, 1, 0));
    assert(!d3d8_use_blended_no_fog_shader(false, true, 0, 0.001f, 1, 0));
    assert(!d3d8_use_blended_no_fog_shader(false, true, 0, NAN, 1, 0));
    assert(!d3d8_use_blended_no_fog_shader(false, true, 0, 0.0f, 0, 0));
    assert(!d3d8_use_blended_no_fog_shader(false, true, 0, 0.0f, -1, 0));
    assert(!d3d8_use_blended_no_fog_shader(false, true, 0, 0.0f, 1, 1));
    assert(!d3d8_use_blended_no_fog_shader(false, true, 0, 0.0f, 1, -1));
    assert(!d3d8_use_blended_no_fog_shader(false, true, 0, 0.0f, -1, -1));
  }

  // Real-Vita GPU Hardware Skinning regression suite:
  // Verifies CLSkinnedVertex F32 layout/alignment, native Cg shader invariants,
  // vita_parse_vs_decl, vita_sanitize_bone_vec4_index, and convert_dip_skinned_to_gpu
  // (weight compaction, normalization, NaN/negative/OOB/non-mult3 clamping, n_weights < 4, max_bone_vec4).
  {
    // 1. Struct layout & alignment (F32 bone indices, 76 B stride with UV1, zero U8 indices)
    static_assert(sizeof(cl_vita::CLVertex) == 44U, "CLVertex must be 44 B (UV0 + UV1)");
    static_assert(offsetof(cl_vita::CLVertex, u1) == 36U, "CLVertex::u1 must be at +36");
    static_assert(sizeof(cl_vita::CLSkinnedVertex) == 76U, "CLSkinnedVertex must be 76 B (F32 bi0..bi3 + UV1)");
    static_assert(offsetof(cl_vita::CLSkinnedVertex, bi0) == 52U, "bi0 must be 4-byte aligned at +52");
    static_assert(offsetof(cl_vita::CLSkinnedVertex, u1) == 68U, "CLSkinnedVertex::u1 must be at +68");
    static_assert(sizeof(cl_vita::CLSkinnedVertex::bi0) == 4U, "bi0 must be 32-bit float");
    static_assert(sizeof(cl_vita::CLSkinnedVertex::bi3) == 4U, "bi3 must be 32-bit float");

    // 2. Native Cg shader contract checks (no scalar uniforms, mul(p, u_wvp), TEXCOORD varyings, [0..69] clamp)
    assert(strstr(cl_vita::kVsStandardCg, "uniform float ") == nullptr);
    assert(strstr(cl_vita::kVsSkinnedCg,  "uniform float ") == nullptr);
    assert(strstr(cl_vita::kFsOpaqueCg,   "uniform float ") == nullptr);
    assert(strstr(cl_vita::kFsBlendedNoFogCg, "uniform float ") == nullptr);
    assert(strstr(cl_vita::kFsBlendedNoFogCg, "half4  v_color : TEXCOORD0") != nullptr);
    assert(strstr(cl_vita::kFsBlendedNoFogCg, "float2 v_uv0   : TEXCOORD1") != nullptr);
    assert(strstr(cl_vita::kFsBlendedNoFogCg, "uniform sampler2D u_tex0 : TEXUNIT0") != nullptr);
    assert(strstr(cl_vita::kFsBlendedNoFogCg, "half4 texel = (half4)tex2D(u_tex0, v_uv0)") != nullptr);
    assert(strstr(cl_vita::kFsBlendedNoFogCg,
                  "return float4(saturate(texel.rgb * v_color.rgb), texel.a * v_color.a)") != nullptr);
    assert(strstr(cl_vita::kFsBlendedNoFogCg, "v_fog") == nullptr);
    assert(strstr(cl_vita::kFsBlendedNoFogCg, "u_fog_color") == nullptr);
    assert(strstr(cl_vita::kFsBlendedNoFogCg, "discard") == nullptr);
    assert(strstr(cl_vita::kFsBlendedNoFogCg, "attribute ") == nullptr);
    assert(strstr(cl_vita::kFsBlendedNoFogCg, "gl_FragColor") == nullptr);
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
    for (int i = 0; i < 8; ++i) {
      cl_globals::g_MsgSlots[i].id = -1;
      cl_globals::g_MsgSlots[i].lru = 0;
    }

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
    for (int i = 0; i < 8; ++i) {
      cl_globals::g_MsgSlots[i].id = -1;
      cl_globals::g_MsgSlots[i].lru = 0;
    }
    CL_VfsSlot_ResetAll();
    cl_globals::g_D3DBoundTexHandle = saved_btex_pm;
    cl_globals::g_D3DDeviceGlobal = saved_dev_pm;
    printf("[test] Pause Menu / Stage Map / Yes-No input routing regression OK!\n");
    fflush(stdout);
  }

  // EXE tables 0x005c49a0/49e8 (Malice) and 0x005c4a78/4ac0
  // (Arrow) differ only at state 0; state 16 is their shared dispatcher.
  {
    struct LegionStateDesc {
      uint32_t words[44], enter[18], tick[18];
    };
    const auto* malice = static_cast<const LegionStateDesc*>(CL_Legion_GetActorDesc(0x22U));
    const auto* arrow = static_cast<const LegionStateDesc*>(CL_Legion_GetActorDesc(0x23U));
    assert(malice && arrow);
    assert(malice->enter[0] && arrow->enter[0] && malice->enter[0] != arrow->enter[0]);
    assert(malice->tick[0] && arrow->tick[0] && malice->tick[0] != arrow->tick[0]);
    for (unsigned state = 1; state < 18; ++state) {
      assert(malice->enter[state] == arrow->enter[state]);
      assert(malice->tick[state] == arrow->tick[state]);
      const bool present = state < 12 || state >= 16;
      assert((arrow->enter[state] != 0U) == present);
      assert((arrow->tick[state] != 0U) == present);
    }
    assert(malice->words[26] && arrow->words[26] && malice->words[26] != arrow->words[26]);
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
    std::vector<uint8_t> saved_unlock(sizeof(cl_globals::g_StageUnlockSlot));
    memcpy(saved_mc.data(), cl_globals::g_MissionConfigWork, saved_mc.size());
    memcpy(saved_p0.data(), cl_globals::g_Player0Buf, saved_p0.size());
    memcpy(saved_unlock.data(), cl_globals::g_StageUnlockSlot, saved_unlock.size());
    const uint8_t saved_sfp = cl_globals::g_SaveFilePresent;
    const uint8_t saved_scn = cl_globals::g_SaveClearNorm;
    const uint8_t saved_s3l = cl_globals::g_Slot3LoadedFlag;
    const uint8_t saved_muf = cl_globals::g_ModeUnlockFlag;
    const uint8_t saved_sca = cl_globals::g_SaveClearArcia;
    const uint8_t saved_ohk = cl_globals::g_TrainerOneHitKill;
    memset(cl_globals::g_MissionConfigWork, 0, sizeof(cl_globals::g_MissionConfigWork));
    memset(cl_globals::g_Player0Buf, 0, sizeof(cl_globals::g_Player0Buf));
    memset(cl_globals::g_StageUnlockSlot, 0, sizeof(cl_globals::g_StageUnlockSlot));
    cl_globals::g_SaveFilePresent = 0U;
    cl_globals::g_SaveClearNorm = 0U;
    cl_globals::g_Slot3LoadedFlag = 0U;
    cl_globals::g_ModeUnlockFlag = 0U;
    cl_globals::g_SaveClearArcia = 0U;

    uint8_t* mc = reinterpret_cast<uint8_t*>(cl_globals::g_MissionConfigWork);
    uint8_t* p0 = reinterpret_cast<uint8_t*>(cl_globals::g_Player0Buf);

    // 1. Default-OFF invariant
    cl_trainer_reset_default();
    assert(!cl_trainer_state().enabled);
    assert(!cl_trainer_state().menu_open);
    assert(!cl_trainer_state().freeze_health);
    assert(!cl_trainer_state().freeze_soul);
    assert(!cl_trainer_state().one_hit_kill);
    assert(cl_globals::g_TrainerOneHitKill == 0U);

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

    // 7b. QA tab (One-Hit Kill, Unlock All Stages, Unlock Arcia+Hard/Super, 1-Click QA Preset)
    tap(kVitaBtnR1);
    assert(cl_trainer_state().tab == kTrainerTabQa);
    assert(!cl_trainer_are_all_stages_unlocked());
    assert(!cl_trainer_are_extra_modes_unlocked());

    tap(kVitaBtnDown); // row 1: One-Hit Kill
    tap(kVitaBtnCross);
    assert(cl_trainer_state().one_hit_kill);
    assert(cl_globals::g_TrainerOneHitKill == 1U);

    tap(kVitaBtnDown); // row 2: Unlock All Stages (2..14)
    tap(kVitaBtnCross);
    assert(cl_trainer_are_all_stages_unlocked());
    {
      uint8_t stage_panel_buf[0x80] = {};
      CL_Unk0040d3b0(0U, stage_panel_buf);
      for (uint32_t u = 2U; u < 15U; ++u) {
        assert(stage_panel_buf[0x26U + u] >= 2U);
      }
    }

    tap(kVitaBtnDown); // row 3: Unlock Arcia + Hard/Super
    tap(kVitaBtnCross);
    assert(cl_trainer_are_extra_modes_unlocked());

    // Reset flags and EXP before testing row 4 (1-Click QA Preset)
    cl_trainer_state().freeze_health = false;
    cl_trainer_state().freeze_soul = false;
    cl_trainer_state().one_hit_kill = false;
    cl_trainer_apply_frame();
    assert(cl_globals::g_TrainerOneHitKill == 0U);
    cl_trainer_write_mc_u32(kTrainerExpItems[0].va, 0U);
    mc[0x05U] = 0U;
    memset(cl_globals::g_StageUnlockSlot, 0, sizeof(cl_globals::g_StageUnlockSlot));
    mc[0x10fU] = 0U;
    cl_globals::g_SaveClearArcia = 0U;

    tap(kVitaBtnDown); // row 4: QA Full Preset
    tap(kVitaBtnCross);
    assert(cl_trainer_state().freeze_health);
    assert(cl_trainer_state().freeze_soul);
    assert(cl_trainer_state().one_hit_kill);
    assert(cl_globals::g_TrainerOneHitKill == 1U);
    assert(mc[0x05U] == 0xf7U);
    for (int li = 0; li < 7; ++li) {
      assert(cl_trainer_read_mc_u32(kTrainerExpItems[li].va) == 9999999U);
    }
    assert(cl_trainer_are_all_stages_unlocked());
    assert(cl_trainer_are_extra_modes_unlocked());

    // 8. Turning TRAINER MODE back OFF disables freeze & OHK immediately, and Circle closes cleanly
    tap(kVitaBtnDown); // wraps to row 0
    assert(cl_trainer_state().cursor == 0);
    tap(kVitaBtnCross);
    assert(!cl_trainer_state().enabled);
    assert(cl_globals::g_TrainerOneHitKill == 0U);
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
    cl_globals::g_SaveFilePresent = saved_sfp;
    cl_globals::g_SaveClearNorm = saved_scn;
    cl_globals::g_Slot3LoadedFlag = saved_s3l;
    cl_globals::g_ModeUnlockFlag = saved_muf;
    cl_globals::g_SaveClearArcia = saved_sca;
    cl_globals::g_TrainerOneHitKill = saved_ohk;
    memcpy(cl_globals::g_StageUnlockSlot, saved_unlock.data(), saved_unlock.size());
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

    // 0x00441835..0x00441847 preserves velocity for slot 0x14 attack 11.
    {
      alignas(16) uint8_t actor[0x2000] = {};
      alignas(16) uint8_t bank[0x200] = {};
      for (unsigned i = 0; i < 32; ++i) reinterpret_cast<uint32_t*>(bank)[i] = 0x100U;
      *reinterpret_cast<uint32_t*>(actor + 0x704) = cl_ptr32_encode(bank);
      *reinterpret_cast<float*>(actor + 0x1f8) = 3.0f;
      actor[0x1df9] = 11U;
      const auto* desc = cl_ptr32_decode<const uint32_t>(cl_globals::g_Unk005cc7f8[0x14]);
      using SpFn = void (CL_CDECL*)(void*);
      reinterpret_cast<SpFn>(cl_ptr32_decode<void>(desc[26]))(actor);
      assert(*reinterpret_cast<float*>(actor + 0x1f8) == 3.0f);
    }

    const auto* arcia_desc = cl_decomp::cl_ptr32_decode<const uint32_t>(cl_globals::g_Unk005cc7f8[1]);
    const auto* sieg_desc = cl_decomp::cl_ptr32_decode<const uint32_t>(cl_globals::g_Unk005cc7f8[0]);
    // Descriptor 0x005c78e8 uses separate state and hit-reaction tables.
    for (unsigned i = 22; i <= 25; ++i) assert(arcia_desc[i] != sieg_desc[i]);
    assert(arcia_desc[18] == 0x060001ffU && arcia_desc[21] == 0U && arcia_desc[26] == 0U);
    assert(arcia_desc[28] == 0x40800000U && arcia_desc[30] == 0xc0e00000U);
    const auto* arcia_hook = cl_decomp::cl_ptr32_decode<const uint32_t>(arcia_desc[27]);
    assert(arcia_hook[0] == cl_decomp::cl_ptr32_encode(reinterpret_cast<const void*>(CL_Cloth_HookArcia_004344f0)));
    assert(arcia_hook[1] == 0 && arcia_hook[2] == 0 && arcia_hook[3] == arcia_hook[0]);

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

  // 0x00594550/0x00594528: Arcia's hit tables differ from Sieg's.
  {
    const uint32_t saved = cl_globals::g_Unk005cc7f8[1];
    cl_globals::g_Unk005cc7f8[1] = 0U;
    CL_Player_EnsureActorDescs();
    const uint32_t* desc = cl_ptr32_decode<const uint32_t>(cl_globals::g_Unk005cc7f8[1]);
    const uint32_t* state_enter = cl_ptr32_decode<const uint32_t>(desc[22]);
    const uint32_t* state_tick = cl_ptr32_decode<const uint32_t>(desc[23]);
    assert(cl_ptr32_decode<void>(state_tick[0]) == reinterpret_cast<void*>(CL_Arcia_IdleTick_00453d80));
    assert(cl_ptr32_decode<void>(state_enter[4]) == reinterpret_cast<void*>(CL_Arcia_State4Enter_00455390));
    assert(cl_ptr32_decode<void>(state_tick[16]) == reinterpret_cast<void*>(CL_Arcia_AttackDispatch_00457170));
    assert(state_enter[6] == 0U && state_enter[7] == 0U && state_tick[6] == 0U && state_tick[7] == 0U);
    const uint32_t* enter = cl_ptr32_decode<const uint32_t>(desc[24]);
    const uint32_t* tick = cl_ptr32_decode<const uint32_t>(desc[25]);
    assert(cl_ptr32_decode<void>(enter[1]) == reinterpret_cast<void*>(CL_Enemy_Hit1_Init));
    assert(cl_ptr32_decode<void>(tick[1]) == reinterpret_cast<void*>(CL_Enemy_Hit1_Tick));
    assert(cl_ptr32_decode<void>(tick[2]) == reinterpret_cast<void*>(CL_Enemy_Hit2_Tick));
    // The remaining entries in the ten-word rows at 0x00594550 and
    // 0x00594528 match 0x005c3f74 and 0x005c3f4c respectively.
    const uint32_t* sieg_desc = cl_ptr32_decode<const uint32_t>(cl_globals::g_Unk005cc7f8[0]);
    const uint32_t* sieg_enter = cl_ptr32_decode<const uint32_t>(sieg_desc[24]);
    const uint32_t* sieg_tick = cl_ptr32_decode<const uint32_t>(sieg_desc[25]);
    for (size_t i = 0; i < 10U; ++i) {
      if (i != 1U) assert(enter[i] == sieg_enter[i]);
      if (i != 1U && i != 2U) assert(tick[i] == sieg_tick[i]);
    }
    cl_globals::g_Unk005cc7f8[1] = saved;
  }

  // 0x0045e78d..0x0045e79f: the timer is refreshed even for an out-of-range substate.
  {
    uint8_t actor[0x2200] = {};
    actor[0x1daU] = 0xffU;
    actor[0x1e0aU] = 0xa5U;
    CL_Legion_MaliceSp1_0045e780(actor);
    assert(*reinterpret_cast<uint16_t*>(actor + 0x1e08U) == 0x3cU);
    assert(actor[0x1e0aU] == 0xa5U);
  }

  // 0x0045e7a6..0x0045e7e7: Arrow special initializes before waiting for motion.
  {
    uint8_t actor[0x2200] = {};
    auto* menu = reinterpret_cast<uint8_t*>(cl_globals::g_MenuSlotData);
    auto* player = reinterpret_cast<uint8_t*>(cl_globals::g_Player0Buf);
    const uint8_t saved_mask = menu[0x455U];
    uint32_t saved_yaw;
    memcpy(&saved_yaw, player + 0x744U, sizeof(saved_yaw));
    const uint32_t yaw = 0x3f400000U;
    memcpy(player + 0x744U, &yaw, sizeof(yaw));
    menu[0x455U] = 0x80U;
    actor[0x21U] = 2U;
    actor[0x188U] = 7U;
    memset(actor + 0x1f4U, 0x55, 0x20U);
    CL_Legion_MaliceSp1_0045e780(actor);
    assert(actor[0x1daU] == 1U && actor[0x188U] == 0U);
    assert(menu[0x455U] == 0x84U);
    assert(memcmp(actor + 0x744U, &yaw, sizeof(yaw)) == 0);
    for (size_t i = 0; i < 0x20U; ++i) assert(actor[0x1f4U + i] == 0U);
    menu[0x455U] = saved_mask;
    memcpy(player + 0x744U, &saved_yaw, sizeof(saved_yaw));
  }

  // 0x0045e7df..0x0045e7e7: substate 1 waits without updating aim.
  {
    uint8_t actor[0x2200] = {};
    actor[0x1daU] = 1U;
    const float saved_aim = 12.5f;
    memcpy(actor + 0x264U, &saved_aim, sizeof(saved_aim));
    memcpy(actor + 0x740U, &saved_aim, sizeof(saved_aim));
    CL_Legion_MaliceSp1_0045e780(actor);
    assert(actor[0x1daU] == 1U);
    assert(memcmp(actor + 0x264U, &saved_aim, sizeof(saved_aim)) == 0);
    assert(memcmp(actor + 0x740U, &saved_aim, sizeof(saved_aim)) == 0);
  }

  // 0x0045e89b..0x0045e9ed: Arrow special counts down and eases its yaw.
  {
    uint8_t actor[0x2200] = {};
    actor[0x1daU] = 2U;
    *reinterpret_cast<uint16_t*>(actor + 0x1dcU) = 2U;
    *reinterpret_cast<uint16_t*>(actor + 0x1deU) = 2U;
    *reinterpret_cast<float*>(actor + 0x744U) = 1.0f;
    *reinterpret_cast<float*>(actor + 0x278U) = 2.0f;
    CL_Legion_MaliceSp1_0045e780(actor);
    assert(*reinterpret_cast<uint16_t*>(actor + 0x1dcU) == 1U);
    assert(*reinterpret_cast<uint16_t*>(actor + 0x1deU) == 1U);
    assert(std::fabs(*reinterpret_cast<float*>(actor + 0x744U) - 1.2f) < 0.0001f);
    assert(actor[0x1daU] == 2U);
  }

  // 0x0045eb90..0x0045eb9e: a near target leaves aim pitch untouched.
  {
    uint8_t actor[0x2200] = {}, target[0x2200] = {};
    uint8_t* pool = reinterpret_cast<uint8_t*>(cl_globals::g_HudSpritePoolB);
    uint8_t saved_entry[8]; memcpy(saved_entry, pool + 12U, sizeof(saved_entry));
    *reinterpret_cast<uint32_t*>(pool + 12U) = 0x101U;
    *reinterpret_cast<uint32_t*>(pool + 16U) = cl_ptr32_encode(target);
    *reinterpret_cast<uint32_t*>(actor + 0x284U) = 0x101U;
    *reinterpret_cast<float*>(target + 0x750U) = 0.05f;
    *reinterpret_cast<float*>(actor + 0x740U) = 1.25f;
    actor[0x1daU] = 2U;
    *reinterpret_cast<uint16_t*>(actor + 0x1dcU) = 2U;
    *reinterpret_cast<uint16_t*>(actor + 0x1deU) = 2U;
    CL_Legion_MaliceSp1_0045e780(actor);
    assert(*reinterpret_cast<float*>(actor + 0x740U) == 1.25f);
    memcpy(pool + 12U, saved_entry, sizeof(saved_entry));
  }

  // 0x0045ea0a..0x0045ea55: start fading at half the motion length.
  {
    uint8_t actor[0x2200] = {};
    actor[0x1daU] = 3U;
    *reinterpret_cast<uint16_t*>(actor + 0x6a6U) = 40U;
    *reinterpret_cast<int16_t*>(actor + 0x6a8U) = 19;
    CL_Legion_MaliceSp1_0045e780(actor);
    assert(actor[0x1daU] == 3U && actor[0x900U] == 0U);
    *reinterpret_cast<int16_t*>(actor + 0x6a8U) = 20;
    CL_Legion_MaliceSp1_0045e780(actor);
    assert(actor[0x1daU] == 4U && actor[0x900U] == 116U);
    assert(*reinterpret_cast<int16_t*>(actor + 0x1deU) == 12);
    assert(*reinterpret_cast<int16_t*>(actor + 0x1e2U) == 116);
  }

  // 0x0045ea4e..0x0045ea8d: fade the Arrow special by its signed step.
  {
    uint8_t actor[0x2200] = {};
    actor[0x1daU] = 4U;
    *reinterpret_cast<int16_t*>(actor + 0x1e2U) = 10;
    *reinterpret_cast<int16_t*>(actor + 0x1deU) = 4;
    CL_Legion_MaliceSp1_0045e780(actor);
    assert(*reinterpret_cast<int16_t*>(actor + 0x1e2U) == 6);
    assert(actor[0x900U] == 6U && actor[0x1daU] == 4U);
    CL_Legion_MaliceSp1_0045e780(actor);
    CL_Legion_MaliceSp1_0045e780(actor);
    assert(*reinterpret_cast<int16_t*>(actor + 0x1e2U) == 1);
    assert(actor[0x900U] == 1U && actor[0x1daU] == 5U && actor[0x1e10U] == 2U);
  }

  // 0x0045ea8e..0x0045eaaf: cleanup the actor and clear only its unit bit.
  {
    uint8_t actor[0x2200] = {};
    auto* menu = reinterpret_cast<uint8_t*>(cl_globals::g_MenuSlotData);
    std::vector<uint8_t> saved_menu(menu, menu + sizeof(cl_globals::g_MenuSlotData));
    memset(menu, 0, saved_menu.size());
    actor[0x1daU] = 5U;
    actor[0x21U] = 2U;
    actor[0x297U] = 0xffU;
    menu[0x455U] = 0x8fU;
    CL_Legion_MaliceSp1_0045e780(actor);
    assert(menu[0x455U] == 0x8bU);
    assert(*reinterpret_cast<uint16_t*>(actor + 0x1dcU) == 1U);
    assert(*reinterpret_cast<uint32_t*>(menu + (0x00ad615cU - 0x00ad2a38U)) == cl_ptr32_encode(actor));
    memcpy(menu, saved_menu.data(), saved_menu.size());
  }

  // 0x0045ed4b..0x0045ed8f: Arrow special 2 does not advance formation.
  {
    uint8_t actor[0x2200] = {}, desc[0x100] = {}, squad[0xb0] = {};
    uint32_t enter[18] = {};
    auto* menu = reinterpret_cast<uint8_t*>(cl_globals::g_MenuSlotData);
    auto* mc = reinterpret_cast<uint8_t*>(cl_globals::g_MissionConfigWork);
    std::vector<uint8_t> saved_menu(menu, menu + sizeof(cl_globals::g_MenuSlotData));
    std::vector<uint8_t> saved_mc(mc, mc + sizeof(cl_globals::g_MissionConfigWork));
    memset(menu, 0, saved_menu.size());
    memset(mc, 0, saved_mc.size());
    mc[6] = 2U;
    menu[0x00ad2e8eU - 0x00ad2a38U] = 1U;
    menu[0x00ad2e90U - 0x00ad2a38U] = 1U;
    menu[0x00ad2e9bU - 0x00ad2a38U] = 1U;
    enter[16] = cl_decomp::cl_ptr32_encode(reinterpret_cast<const void*>(cl_decomp::CL_NoOp_00405ba0));
    enter[0] = cl_decomp::cl_ptr32_encode(reinterpret_cast<const void*>(cl_decomp::CL_NoOp_00405ba0));
    *reinterpret_cast<uint32_t*>(desc + 0x58U) = cl_decomp::cl_ptr32_encode(enter);
    *reinterpret_cast<uint32_t*>(actor + 0x1dc8U) = cl_decomp::cl_ptr32_encode(desc);
    *reinterpret_cast<uint32_t*>(actor + 0x288U) = cl_decomp::cl_ptr32_encode(squad);
    *reinterpret_cast<float*>(actor + 0x750U) = 10.0f;
    actor[0x1daU] = 7U;
    CL_Legion_MaliceSp2_0045ed40(actor);
    assert(actor[0x1df7U] != 16U);
    // 0x0045ed96..0x0045ef5b: substate 0 clears the target and
    // falls through to turn setup even when no target is found.
    actor[0x1daU] = 0U;
    *reinterpret_cast<float*>(actor + 0x750U) = -2048.0f; // outside the stage grid
    *reinterpret_cast<uint16_t*>(actor + 0x6a4U) = 0x206U;
    *reinterpret_cast<uint16_t*>(actor + 0x1e08U) = 0x1234U;
    CL_Legion_MaliceSp2_0045ed40(actor);
    assert(*reinterpret_cast<uint16_t*>(actor + 0x1e08U) == 0U);
    assert(actor[0x1daU] == 3U);
    assert(*reinterpret_cast<int16_t*>(actor + 0x1dcU) == 0);
    // 0x0045f093..0x0045f0e7: a missing target still advances the turn timer.
    actor[0x1daU] = 3U;
    *reinterpret_cast<float*>(actor + 0x740U) = 1.0f;
    *reinterpret_cast<float*>(actor + 0x744U) = 0.5f;
    *reinterpret_cast<float*>(actor + 0x1dd8U) = 0.2f;
    *reinterpret_cast<int16_t*>(actor + 0x1dcU) = 2;
    CL_Legion_MaliceSp2_0045ed40(actor);
    assert(*reinterpret_cast<float*>(actor + 0x740U) == 0.0f);
    assert(fabsf(*reinterpret_cast<float*>(actor + 0x744U) - 0.7f) < 1e-6f);
    assert(fabsf(*reinterpret_cast<float*>(actor + 0x1dd4U) - 0.7f) < 1e-6f);
    assert(*reinterpret_cast<int16_t*>(actor + 0x1dcU) == 1);
    assert(actor[0x1daU] == 3U);
    // 0x0045f11f..0x0045f194 builds the shot goal and enters state 5.
    alignas(16) uint8_t root[0x120] = {};
    uint8_t projectile_config[0x24] = {}, projectile_table[0x200] = {};
    *reinterpret_cast<uint32_t*>(projectile_config + 0x20U) = cl_decomp::cl_ptr32_encode(projectile_table);
    *reinterpret_cast<uint32_t*>(menu + (0x00ad62b8U - 0x00ad2a38U)) = cl_decomp::cl_ptr32_encode(projectile_config);
    *reinterpret_cast<uint32_t*>(actor + 0x314U) = cl_decomp::cl_ptr32_encode(root);
    *reinterpret_cast<float*>(actor + 0x750U) = -2048.0f;
    *reinterpret_cast<float*>(actor + 0x758U) = 20.0f;
    *reinterpret_cast<float*>(actor + 0x240U) = 30.0f;
    *reinterpret_cast<float*>(actor + 0x754U) = 30.0f;
    *reinterpret_cast<float*>(actor + 0x744U) = 0.0f;
    actor[0x1daU] = 4U;
    CL_Legion_MaliceSp2_0045ed40(actor);
    assert(actor[0x1daU] == 5U);
    assert(*reinterpret_cast<int16_t*>(actor + 0x1deU) == 3);
    assert(fabsf(*reinterpret_cast<float*>(actor + 0x264U) + 2048.0f) < 1e-5f);
    assert(fabsf(*reinterpret_cast<float*>(actor + 0x268U) - 14.0f) < 1e-5f);
    assert(fabsf(*reinterpret_cast<float*>(actor + 0x26cU) + 108.0f) < 1e-5f);
    assert(*reinterpret_cast<float*>(actor + 0x270U) == 1.0f);
    // 0x0045f19b..0x0045f1df decrements a signed shot delay before recovery.
    *reinterpret_cast<int16_t*>(actor + 0x1deU) = 2;
    actor[0x716U] = 0U;
    CL_Legion_MaliceSp2_0045ed40(actor);
    assert(*reinterpret_cast<int16_t*>(actor + 0x1deU) == 1);
    assert(actor[0x1daU] == 5U);
    CL_Legion_MaliceSp2_0045ed40(actor);
    assert(*reinterpret_cast<int16_t*>(actor + 0x1deU) == 4);
    assert(*reinterpret_cast<int16_t*>(actor + 0x1dcU) == 0);
    assert(actor[0x1daU] == 6U);
    // 0x0045f1e6..0x0045f1f4 waits for the recovery delay first.
    *reinterpret_cast<int16_t*>(actor + 0x1deU) = 2;
    CL_Legion_MaliceSp2_0045ed40(actor);
    assert(*reinterpret_cast<int16_t*>(actor + 0x1deU) == 1);
    assert(actor[0x1daU] == 6U);
    auto* cfg = reinterpret_cast<uint8_t*>(cl_globals::g_GameConfig);
    auto* player = reinterpret_cast<uint8_t*>(cl_globals::g_Player0Buf);
    const uint16_t saved_mask = *reinterpret_cast<uint16_t*>(cfg + 2U);
    const uint32_t saved_held = *reinterpret_cast<uint32_t*>(player + 0x1e6cU);
    const uint32_t saved_trigger = *reinterpret_cast<uint32_t*>(player + 0x1e74U);
    *reinterpret_cast<uint16_t*>(cfg + 2U) = 0x20U;
    *reinterpret_cast<uint32_t*>(player + 0x1e6cU) = 0U;
    *reinterpret_cast<uint32_t*>(player + 0x1e74U) = 0x20U;
    CL_Legion_MaliceSp2_0045ed40(actor);
    assert(actor[0x1daU] == 0U);
    actor[0x1daU] = 6U;
    *reinterpret_cast<int16_t*>(actor + 0x1deU) = 1;
    *reinterpret_cast<int16_t*>(actor + 0x1dcU) = 15;
    *reinterpret_cast<uint32_t*>(player + 0x1e6cU) = 0x20U;
    *reinterpret_cast<uint32_t*>(player + 0x1e74U) = 0U;
    CL_Legion_MaliceSp2_0045ed40(actor);
    assert(*reinterpret_cast<int16_t*>(actor + 0x1dcU) == 16);
    assert(actor[0x1df7U] == 0U);
    *reinterpret_cast<uint16_t*>(cfg + 2U) = saved_mask;
    *reinterpret_cast<uint32_t*>(player + 0x1e6cU) = saved_held;
    *reinterpret_cast<uint32_t*>(player + 0x1e74U) = saved_trigger;
    memcpy(menu, saved_menu.data(), saved_menu.size());
    memcpy(mc, saved_mc.data(), saved_mc.size());
  }

  // 0x0045fa07 passes the zero result of the fall check to formation advance.
  {
    uint8_t actor[0x2200] = {}, desc[0x100] = {}, squad[0xb0] = {};
    uint32_t enter[18] = {};
    auto* menu = reinterpret_cast<uint8_t*>(cl_globals::g_MenuSlotData);
    auto* mc = reinterpret_cast<uint8_t*>(cl_globals::g_MissionConfigWork);
    std::vector<uint8_t> saved_menu(menu, menu + sizeof(cl_globals::g_MenuSlotData));
    std::vector<uint8_t> saved_mc(mc, mc + sizeof(cl_globals::g_MissionConfigWork));
    memset(menu, 0, saved_menu.size());
    memset(mc, 0, saved_mc.size());
    mc[6] = 2U;
    menu[0x00ad2e8eU - 0x00ad2a38U] = 1U;
    menu[0x00ad2e90U - 0x00ad2a38U] = 1U;
    enter[16] = cl_decomp::cl_ptr32_encode(reinterpret_cast<const void*>(cl_decomp::CL_NoOp_00405ba0));
    *reinterpret_cast<uint32_t*>(desc + 0x58U) = cl_decomp::cl_ptr32_encode(enter);
    *reinterpret_cast<uint32_t*>(actor + 0x1dc8U) = cl_decomp::cl_ptr32_encode(desc);
    *reinterpret_cast<uint32_t*>(actor + 0x288U) = cl_decomp::cl_ptr32_encode(squad);
    *reinterpret_cast<float*>(actor + 0x750U) = 10.0f;
    CL_Legion_MaliceSp8_0045f9d0(actor);
    assert(actor[0x1df7U] == 16U && actor[0x1df9U] == 2U);
    assert(fabsf(*reinterpret_cast<float*>(actor + 0x1e60U) - 3.1415927f) < 0.0001f);
    memcpy(menu, saved_menu.data(), saved_menu.size());
    memcpy(mc, saved_mc.data(), saved_mc.size());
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

    // 0x0047ab9b..0x0047aba6 increments negative signed charge bytes.
    uint8_t* charge_cfg = reinterpret_cast<uint8_t*>(cl_globals::g_GameConfig);
    uint16_t saved_attack_mask;
    memcpy(&saved_attack_mask, charge_cfg, sizeof(saved_attack_mask));
    const uint16_t attack_mask = 1U;
    memcpy(charge_cfg, &attack_mask, sizeof(attack_mask));
    const uint32_t attack_held = 1U;
    memcpy(act + 0x1e6cU, &attack_held, sizeof(attack_held));
    uint8_t& charge = menu_u8[0x00ad2ecbU - 0x00ad2a38U];
    charge = 0x80U;
    CL_Player_UpdateDashAndCharge(act);
    assert(charge == 0x81U);
    charge = 0x1eU;
    CL_Player_UpdateDashAndCharge(act);
    assert(charge == 0x1eU);
    charge = 0U;
    memset(act + 0x1e6cU, 0, sizeof(attack_held));
    memcpy(charge_cfg, &saved_attack_mask, sizeof(saved_attack_mask));

    // 0x0047ac12 compares the full 16-bit Malice jump gate.
    uint8_t* cfg = reinterpret_cast<uint8_t*>(cl_globals::g_GameConfig);
    uint16_t saved_jump_mask;
    memcpy(&saved_jump_mask, cfg + 2U, sizeof(saved_jump_mask));
    const uint16_t jump_mask = 1U;
    memcpy(cfg + 2U, &jump_mask, sizeof(jump_mask));
    const uint32_t jump_trigger = 1U;
    memcpy(act + 0x1e74U, &jump_trigger, sizeof(jump_trigger));
    menu_u8[0x00ad2e8eU - 0x00ad2a38U] = 0U;
    menu_u8[0x00ad2e8fU - 0x00ad2a38U] = 1U;
    assert(CL_Player_UpdateDashAndCharge(act) == 0U);
    assert(menu_u8[0x00ad2e8fU - 0x00ad2a38U] == 1U);
    menu_u8[0x00ad2e8fU - 0x00ad2a38U] = 0U;
    memset(act + 0x1e74U, 0, sizeof(jump_trigger));
    memcpy(cfg + 2U, &saved_jump_mask, sizeof(saved_jump_mask));

    CL_Player_UpdateDashAndCharge(act);
    assert(act[0x1e11U] == 0U);
    assert(CL_Player_CheckMoveTransition(act) == 1U);
    assert(act[0x1df7U] == 3U); // RUN state, not walk (2U)

    // 0x0047f503..0x0047f515 divides by the turn-duration byte even when zero.
    const float turn_yaw = 2.0f;
    memcpy(act + 0x1e60U, &turn_yaw, sizeof(turn_yaw));
    menu_u8[0x00ad53a1U - 0x00ad2a38U] = 0U;
    assert(CL_Player_CheckMoveTransition(act) == 1U);
    assert(act[0x1df7U] == 1U);
    float turn_rate;
    memcpy(&turn_rate, act + 0x1dd8U, sizeof(turn_rate));
    assert(isinf(turn_rate) && turn_rate > 0.0f);

    // 0x0047f5ef..0x0047f5fd uses the descriptor duration directly.
    uint8_t* desc = cl_ptr32_decode<uint8_t>(pdesc_h);
    const uint8_t saved_duration = desc[0];
    desc[0] = 0U;
    assert(CL_Player_CheckRunSteer(act) == 1U);
    memcpy(&turn_rate, act + 0x1dd8U, sizeof(turn_rate));
    assert(isinf(turn_rate) && turn_rate > 0.0f);
    desc[0] = saved_duration;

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
    const auto no_op_entry = +[](void*) {};
    uint32_t entries[18] = {};
    entries[17] = cl_ptr32_encode(reinterpret_cast<const void*>(no_op_entry));
    *reinterpret_cast<uint32_t*>(dummy_desc.data() + 0x58U) = cl_ptr32_encode(entries);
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

  // Regression 1: Crash fix — NULL event track pointer in CL_Cpc_AdvanceMotionBlend & CL_Cpc_StepMotionTime
  {
    const uint32_t saved_phase = cl_globals::g_GameUpdatePhase;
    cl_globals::g_GameUpdatePhase = 0U;

    std::vector<uint8_t> act(0x2000U, 0U);
    const uint16_t cid = 0x0031U;
    const uint16_t mot_none = 0xffffU;
    memcpy(act.data() + 0x1ceU, &cid, 2U);
    act[0x717U] = 1U;  // n_layers = 1
    act[0x71cU] = 0U;  // n_bones = 0
    act[0x1eU] = 0U;
    act[0x1fU] = 0x81U;
    const uint16_t len_k = 10U;
    memcpy(act.data() + 0x6a4U, &mot_none, 2U);
    memcpy(act.data() + 0x6b0U, &len_k, 2U);
    act[0x6b2U] = 0U;  // active = 0
    act[0x6b3U] = 2U;  // flag = 2
    // layer[0].ev (+0x6c8) and +0x6c4 (base) intentionally 0 (NULL)

    CL_Cpc_AdvanceMotionBlend(act.data());
    assert(CL_Cpc_StepMotionTime(act.data(), 0U, 0.0f, 0) == 1U);

    // Also verify non-null event track (op == 5 mirror toggle at frame 0) still dispatches and advances ev
    uint8_t ev_track[16]{};
    // frame 0, op 5
    ev_track[2] = 5U;
    // terminator frame 0xffff
    ev_track[4] = 0xffU;
    ev_track[5] = 0xffU;
    const uint32_t ev_start_h = cl_ptr32_encode(ev_track);
    memcpy(act.data() + 0x6c4U, &ev_start_h, 4U);
    memcpy(act.data() + 0x6c8U, &ev_start_h, 4U);
    act[0x1e14U] = 0U;
    CL_Cpc_AdvanceMotionBlend(act.data());
    assert(act[0x1e14U] == 1U);
    uint32_t ev_after_h = 0U;
    memcpy(&ev_after_h, act.data() + 0x6c8U, 4U);
    assert(ev_after_h == cl_ptr32_encode(ev_track + 4U));

    act[0x1e14U] = 0U;
    assert(CL_Cpc_StepMotionTime(act.data(), 0U, 0.0f, 0) == 1U);
    assert(act[0x1e14U] == 1U);

    cl_globals::g_GameUpdatePhase = saved_phase;
    printf("[test] Regression 1 (NULL ev guard in CL_Cpc_AdvanceMotionBlend/StepMotionTime) OK!\n");
    fflush(stdout);
  }

  // Regression 2: Tutorial seen tracking, excl/req_stage, OFF toggle, and Arcia skip in CL_Gcs_QueueBanner
  {
    std::vector<uint8_t> saved_unlock(sizeof(cl_globals::g_StageUnlockSlot));
    std::vector<uint8_t> saved_mc(sizeof(cl_globals::g_MissionConfigWork));
    std::vector<uint8_t> saved_cfg(sizeof(cl_globals::g_GameConfig));
    std::vector<uint8_t> saved_gm(sizeof(cl_globals::g_GameModeWork));
    std::vector<uint8_t> saved_menu(sizeof(cl_globals::g_MenuSlotData));
    std::vector<uint8_t> saved_tasks(sizeof(cl_globals::g_TaskSlots));
    const uintptr_t saved_cur_task = cl_globals::g_CurrentTaskPtr;

    memcpy(saved_unlock.data(), cl_globals::g_StageUnlockSlot, saved_unlock.size());
    memcpy(saved_mc.data(), cl_globals::g_MissionConfigWork, saved_mc.size());
    memcpy(saved_cfg.data(), cl_globals::g_GameConfig, saved_cfg.size());
    memcpy(saved_gm.data(), cl_globals::g_GameModeWork, saved_gm.size());
    memcpy(saved_menu.data(), cl_globals::g_MenuSlotData, saved_menu.size());
    memcpy(saved_tasks.data(), cl_globals::g_TaskSlots, saved_tasks.size());

    uint8_t* unlock = reinterpret_cast<uint8_t*>(cl_globals::g_StageUnlockSlot);
    uint8_t* mc = reinterpret_cast<uint8_t*>(cl_globals::g_MissionConfigWork);
    uint8_t* cfg = reinterpret_cast<uint8_t*>(cl_globals::g_GameConfig);
    uint8_t* gm = reinterpret_cast<uint8_t*>(cl_globals::g_GameModeWork);
    uint8_t* msd = reinterpret_cast<uint8_t*>(cl_globals::g_MenuSlotData);
    auto mref = [&](uint32_t va) -> uint8_t& { return msd[va - 0x00ad2a38U]; };

    memset(unlock, 0, sizeof(cl_globals::g_StageUnlockSlot));
    memset(mc, 0, sizeof(cl_globals::g_MissionConfigWork));
    cfg[0x15U] = 0U;         // Tutorial ON
    mref(0x00ad63d5U) = 1U;  // enabled flag
    mref(0x00ad63d8U) = 0U;  // qhead
    mref(0x00ad63d9U) = 0U;  // qcnt
    mc[0x10U] = 1U;          // Stage 1

    // First queue of banner 1 succeeds & marks seen
    CL_Gcs_QueueBanner(1U);
    assert(mref(0x00ad63d9U) == 1U);
    assert(mref(0x00ad63daU) == 1U);
    assert(unlock[0x34U + 1U] == 1U);

    // Second queue of banner 1 must NOT repeat
    CL_Gcs_QueueBanner(1U);
    assert(mref(0x00ad63d9U) == 1U);

    // Mutual exclusion: banner 7 has excl=8; once 8 is seen, 7 is suppressed
    unlock[0x34U + 8U] = 1U;
    CL_Gcs_QueueBanner(7U);
    assert(mref(0x00ad63d9U) == 1U);
    assert(unlock[0x34U + 7U] == 0U);

    // Stage filter: banner 31 requires stage 3
    mc[0x10U] = 2U;
    CL_Gcs_QueueBanner(31U);
    assert(mref(0x00ad63d9U) == 1U);
    assert(unlock[0x34U + 31U] == 0U);
    mc[0x10U] = 3U;
    CL_Gcs_QueueBanner(31U);
    assert(mref(0x00ad63d9U) == 2U);
    assert(unlock[0x34U + 31U] == 1U);

    // Toggle Tutorial OFF -> clear active queue & verify banner 2 is skipped without marking seen
    cfg[0x15U] = 1U;
    mref(0x00ad63d7U) = 0U;
    CL_TutMsg_TickQueue0042f1a0();
    assert(mref(0x00ad63d5U) == 0U);
    assert(mref(0x00ad63d9U) == 0U);
    CL_Gcs_QueueBanner(2U);
    assert(mref(0x00ad63d9U) == 0U);
    assert(unlock[0x34U + 2U] == 0U);

    // Re-enable Tutorial ON: banner 1 still stays suppressed, unseen banner 2 queues once
    cfg[0x15U] = 0U;
    mref(0x00ad63d5U) = 1U;
    CL_Gcs_QueueBanner(1U);
    assert(mref(0x00ad63d9U) == 0U);
    CL_Gcs_QueueBanner(2U);
    assert(mref(0x00ad63d9U) == 1U);
    assert(unlock[0x34U + 2U] == 1U);

    // Arcia new game launch pre-populates all tutorial seen flags (unlock+0x34..0x74)
    memset(cl_globals::g_TaskSlots, 0, sizeof(cl_globals::g_TaskSlots));
    cl_globals::g_CurrentTaskPtr = reinterpret_cast<uintptr_t>(cl_globals::g_TaskSlots);
    memset(gm, 0, sizeof(cl_globals::g_GameModeWork));
    gm[0x18U] = 1U;  // Arcia
    gm[0x19U] = 1U;  // Normal
    gm[0x1aU] = 1U;
    gm[0x1bU] = 0U;  // Tutorial ON in menu
    CL_NewGame_Launch();
    for (uint32_t b = 1U; b < 0x41U; ++b) {
      assert(unlock[0x34U + b] == 1U);
    }
    mref(0x00ad63d5U) = 1U;
    mref(0x00ad63d8U) = 0U;
    mref(0x00ad63d9U) = 0U;
    CL_Gcs_QueueBanner(1U);
    assert(mref(0x00ad63d9U) == 0U);

    cl_globals::g_CurrentTaskPtr = saved_cur_task;
    memcpy(cl_globals::g_TaskSlots, saved_tasks.data(), saved_tasks.size());
    memcpy(cl_globals::g_MenuSlotData, saved_menu.data(), saved_menu.size());
    memcpy(cl_globals::g_GameModeWork, saved_gm.data(), saved_gm.size());
    memcpy(cl_globals::g_GameConfig, saved_cfg.data(), saved_cfg.size());
    memcpy(cl_globals::g_MissionConfigWork, saved_mc.data(), saved_mc.size());
    memcpy(cl_globals::g_StageUnlockSlot, saved_unlock.data(), saved_unlock.size());
    printf("[test] Regression 2 (Tutorial seen flags, excl, req_stage, ON/OFF, Arcia) OK!\n");
    fflush(stdout);
  }

  // Regression 3: Save & Continue roundtrip across simulated exit + restart + UI/cursor checks
  {
    std::vector<uint8_t> saved_sys(sizeof(cl_globals::g_SaveSysBuf));
    std::vector<uint8_t> saved_slots(sizeof(cl_globals::g_SaveSlotsBuf));
    std::vector<uint8_t> saved_unlock(sizeof(cl_globals::g_StageUnlockSlot));
    std::vector<uint8_t> saved_mc(sizeof(cl_globals::g_MissionConfigWork));
    std::vector<uint8_t> saved_mcbak(sizeof(cl_globals::g_MissionConfigBackup));
    std::vector<uint8_t> saved_cfg(sizeof(cl_globals::g_GameConfig));
    std::vector<uint8_t> saved_opt(sizeof(cl_globals::g_OptionData));
    std::vector<uint8_t> saved_gm(sizeof(cl_globals::g_GameModeWork));
    std::vector<uint8_t> saved_tasks(sizeof(cl_globals::g_TaskSlots));
    const uintptr_t saved_cur_task = cl_globals::g_CurrentTaskPtr;
    const uintptr_t saved_mc_chk_ptr = cl_globals::g_CurrentMcCheckPtr;
    const uint8_t saved_f_pres = cl_globals::g_SaveFilePresent;
    const uint8_t saved_f_arc  = cl_globals::g_SaveClearArcia;
    const uint8_t saved_f_norm = cl_globals::g_SaveClearNorm;
    const uint8_t saved_f_s3   = cl_globals::g_Slot3LoadedFlag;
    const uint8_t saved_f_mode = cl_globals::g_ModeUnlockFlag;
    const uint32_t saved_mc_st = cl_globals::g_McSaveCheckState;
    const uint32_t saved_mc_cur = cl_globals::g_McSlotCursor_00677658;
    const uint32_t saved_menu_st = cl_globals::g_Unk00677616;
    const uint32_t saved_menu_cur = cl_globals::g_McMenuCursor_00677618;
    const int32_t saved_msg_id = cl_globals::g_MsgCurId;
    const bool saved_mock_tex = g_mock_tex_enable;

    memcpy(saved_sys.data(), cl_globals::g_SaveSysBuf, saved_sys.size());
    memcpy(saved_slots.data(), cl_globals::g_SaveSlotsBuf, saved_slots.size());
    memcpy(saved_unlock.data(), cl_globals::g_StageUnlockSlot, saved_unlock.size());
    memcpy(saved_mc.data(), cl_globals::g_MissionConfigWork, saved_mc.size());
    memcpy(saved_mcbak.data(), cl_globals::g_MissionConfigBackup, saved_mcbak.size());
    memcpy(saved_cfg.data(), cl_globals::g_GameConfig, saved_cfg.size());
    memcpy(saved_opt.data(), cl_globals::g_OptionData, saved_opt.size());
    memcpy(saved_gm.data(), cl_globals::g_GameModeWork, saved_gm.size());
    memcpy(saved_tasks.data(), cl_globals::g_TaskSlots, saved_tasks.size());

    char orig_cwd[1024]{};
    assert(getcwd(orig_cwd, sizeof(orig_cwd)) != nullptr);
    const char* tmp_dir = "/tmp/cl_save_regtest";
    mkdir(tmp_dir, 0755);
    assert(chdir(tmp_dir) == 0);

    // Populate progress, config, options, resources, and seen tutorial flags
    CL_Save_ClearBuffers();
    uint8_t* sys = reinterpret_cast<uint8_t*>(cl_globals::g_SaveSysBuf);
    uint8_t* cfg = reinterpret_cast<uint8_t*>(cl_globals::g_GameConfig);
    uint8_t* opt = reinterpret_cast<uint8_t*>(cl_globals::g_OptionData);
    uint8_t* mc = reinterpret_cast<uint8_t*>(cl_globals::g_MissionConfigWork);
    uint8_t* mcbak = reinterpret_cast<uint8_t*>(cl_globals::g_MissionConfigBackup);
    uint8_t* unlock = reinterpret_cast<uint8_t*>(cl_globals::g_StageUnlockSlot);

    memset(cfg, 0, sizeof(cl_globals::g_GameConfig));
    memset(opt, 0, sizeof(cl_globals::g_OptionData));
    memset(mc, 0, sizeof(cl_globals::g_MissionConfigWork));
    memset(mcbak, 0, sizeof(cl_globals::g_MissionConfigBackup));
    memset(unlock, 0, sizeof(cl_globals::g_StageUnlockSlot));

    cfg[0x15U] = 1U;  // Tutorial OFF
    cfg[0x12U] = 0U;
    opt[0x10U] = 0x5aU;
    cl_globals::g_SaveFilePresent = 1U;
    cl_globals::g_SaveClearArcia  = 1U;
    cl_globals::g_SaveClearNorm   = 1U;
    cl_globals::g_Slot3LoadedFlag = 1U;
    cl_globals::g_ModeUnlockFlag  = 1U;

    mc[0x10U] = 4U;      // Stage 4
    mc[0x38U] = 0x2aU;   // Resource / item byte
    const uint32_t exp_val = 98765U;
    const uint16_t hp_val = 450U;
    memcpy(mc + 0x64U, &exp_val, 4U);
    memcpy(mc + 0x58U, &hp_val, 2U);
    memcpy(mcbak, mc, 0x1c0U);
    unlock[0x31U] = 4U;
    unlock[0x32U] = 0x0bU;
    unlock[0x34U + 1U] = 1U;
    unlock[0x34U + 31U] = 1U;

    const uint32_t slot_idx = 2U;
    memcpy(sys + 0x08U, &slot_idx, 4U);
    CL_Save_PackConfig();
    CL_Save_PackProgressSys();
    CL_Save_PackSlot();
    CL_Save_PackQuickContinue();
    assert(CL_Save_WriteAllFiles() == 1U);

    // Simulate closing and cold-restarting the game: wipe all RAM state
    CL_Save_ClearBuffers();
    memset(cfg, 0, sizeof(cl_globals::g_GameConfig));
    memset(opt, 0, sizeof(cl_globals::g_OptionData));
    memset(mc, 0, sizeof(cl_globals::g_MissionConfigWork));
    memset(mcbak, 0, sizeof(cl_globals::g_MissionConfigBackup));
    memset(unlock, 0, sizeof(cl_globals::g_StageUnlockSlot));
    cl_globals::g_SaveFilePresent = 0U;
    cl_globals::g_SaveClearArcia  = 0U;
    cl_globals::g_SaveClearNorm   = 0U;
    cl_globals::g_Slot3LoadedFlag = 0U;
    cl_globals::g_ModeUnlockFlag  = 0U;

    // Reload from disk and apply to live state
    assert(CL_Save_ReadKind(0) == 1U);
    assert(CL_Save_ReadKind(1) == 1U);
    CL_Save_CommitWorkToLive();
    assert(CL_Save_VerifyChecksum());
    assert(CL_Save_VerifySlotChecksum(2) == 1U);
    CL_Save_ApplyLoadedToGame();

    // Confirm config, options, all 5 progress/unlock flags, stage, resources, and tutorial flags restored
    assert(cfg[0x15U] == 1U);
    assert(opt[0x10U] == 0x5aU);
    assert(cl_globals::g_SaveFilePresent == 1U);
    assert(cl_globals::g_SaveClearArcia  == 1U);
    assert(cl_globals::g_SaveClearNorm   == 1U);
    assert(cl_globals::g_Slot3LoadedFlag == 1U);
    assert(cl_globals::g_ModeUnlockFlag  == 1U);
    assert(mc[0x10U] == 4U && mc[0x38U] == 0x2aU);
    uint32_t restored_exp = 0U;
    uint16_t restored_hp = 0U;
    memcpy(&restored_exp, mc + 0x64U, 4U);
    memcpy(&restored_hp, mc + 0x58U, 2U);
    assert(restored_exp == 98765U && restored_hp == 450U);
    assert(unlock[0x34U + 1U] == 1U && unlock[0x34U + 31U] == 1U);

    // Check Bug 3a: CL_McCheck_SetResultMsg(2, 0) must read g_SaveSysBuf+0x0c -> 0x53a (not stale 0x53b)
    cl_globals::g_CurrentMcCheckPtr = reinterpret_cast<uintptr_t>(CL_McCheck_ResetPtr());
    CL_McCheck_SetResultMsg(2, 0);
    assert(cl_globals::g_MsgCurId == 0x53a);

    // Check Bug 3b: reset functions must also clear split 16-bit MC cursor globals
    g_mock_tex_enable = true;
    cl_globals::g_McSaveCheckState = 4U;
    cl_globals::g_McSlotCursor_00677658 = 6U;
    CL_Continue_ResetAndLoadSprites();
    assert(cl_globals::g_McSaveCheckState == 0U && cl_globals::g_McSlotCursor_00677658 == 0U);

    cl_globals::g_McSlotCursor_00677658 = 5U;
    CL_McSaveCheck_ClearAll();
    assert(cl_globals::g_McSlotCursor_00677658 == 0U);

    cl_globals::g_McSlotCursor_00677658 = 4U;
    CL_McCheck_ResetState();
    assert(cl_globals::g_McSlotCursor_00677658 == 0U);

    cl_globals::g_McSlotCursor_00677658 = 3U;
    CL_McCheck_ResetAndInitMsgCacheA();
    assert(cl_globals::g_McSlotCursor_00677658 == 0U);

    cl_globals::g_McSlotCursor_00677658 = 2U;
    CL_McCheck_ResetAndInitMsgCacheB();
    assert(cl_globals::g_McSlotCursor_00677658 == 0U);

    cl_globals::g_McSlotCursor_00677658 = 6U;
    CL_Mc_ResetState00429cb0();
    assert(cl_globals::g_McSlotCursor_00677658 == 0U);

    cl_globals::g_McSlotCursor_00677658 = 6U;
    CL_Mc_ResetStateRet0_0042a800();
    assert(cl_globals::g_McSlotCursor_00677658 == 0U);

    cl_globals::g_Unk00677616 = 3U;
    cl_globals::g_McMenuCursor_00677618 = 2U;
    CL_Unk0042aef0();
    assert(cl_globals::g_Unk00677616 == 0U && cl_globals::g_McMenuCursor_00677618 == 0U);

    // Check Bug 3b/Quick Continue restore via CL_Stage_RestoreSaveAndEnterCombat (16-bit +0x0c check)
    memset(cl_globals::g_TaskSlots, 0, sizeof(cl_globals::g_TaskSlots));
    cl_globals::g_CurrentTaskPtr = reinterpret_cast<uintptr_t>(cl_globals::g_TaskSlots);
    // Corrupt live mission/unlock and ensure sys+0x0c==1 restores them cleanly
    mc[0x10U] = 99U;
    mc[0x38U] = 0U;
    unlock[0x34U + 1U] = 0U;
    CL_Stage_RestoreSaveAndEnterCombat();
    assert(mc[0x10U] == 4U && mc[0x38U] == 0x2aU && unlock[0x34U + 1U] == 1U);

    // Ensure high 16 bits (+0x0e == 1) with low 16 bits (+0x0c == 0) does NOT overwrite live state
    sys[0x0cU] = 0U;
    sys[0x0dU] = 0U;
    sys[0x0eU] = 1U;
    sys[0x0fU] = 0U;
    mc[0x10U] = 7U;
    CL_Stage_RestoreSaveAndEnterCombat();
    assert(mc[0x10U] == 7U);

    // Verify CL_McCheck_LoadSlotAndUnpack(2) returns 0 and restores slot 2 from disk
    CL_Save_UpdateChecksum();
    mc[0x10U] = 1U;
    unlock[0x34U + 31U] = 0U;
    assert(CL_McCheck_LoadSlotAndUnpack(2) == 0);
    assert(mc[0x10U] == 4U && unlock[0x34U + 31U] == 1U);

    // Cleanup temp files and restore cwd + all globals
    remove("CL_UDSYS.DAT");
    for (int s = 0; s < 6; ++s) {
      char fn[32]{};
      snprintf(fn, sizeof(fn), "CL_UD%02d.DAT", s);
      remove(fn);
    }
    assert(chdir(orig_cwd) == 0);

    g_mock_tex_enable = saved_mock_tex;
    cl_globals::g_MsgCurId = saved_msg_id;
    cl_globals::g_McMenuCursor_00677618 = saved_menu_cur;
    cl_globals::g_Unk00677616 = saved_menu_st;
    cl_globals::g_McSlotCursor_00677658 = saved_mc_cur;
    cl_globals::g_McSaveCheckState = saved_mc_st;
    cl_globals::g_ModeUnlockFlag  = saved_f_mode;
    cl_globals::g_Slot3LoadedFlag = saved_f_s3;
    cl_globals::g_SaveClearNorm   = saved_f_norm;
    cl_globals::g_SaveClearArcia  = saved_f_arc;
    cl_globals::g_SaveFilePresent = saved_f_pres;
    cl_globals::g_CurrentMcCheckPtr = saved_mc_chk_ptr;
    cl_globals::g_CurrentTaskPtr = saved_cur_task;
    memcpy(cl_globals::g_TaskSlots, saved_tasks.data(), saved_tasks.size());
    memcpy(cl_globals::g_GameModeWork, saved_gm.data(), saved_gm.size());
    memcpy(cl_globals::g_OptionData, saved_opt.data(), saved_opt.size());
    memcpy(cl_globals::g_GameConfig, saved_cfg.data(), saved_cfg.size());
    memcpy(cl_globals::g_MissionConfigBackup, saved_mcbak.data(), saved_mcbak.size());
    memcpy(cl_globals::g_MissionConfigWork, saved_mc.data(), saved_mc.size());
    memcpy(cl_globals::g_StageUnlockSlot, saved_unlock.data(), saved_unlock.size());
    memcpy(cl_globals::g_SaveSlotsBuf, saved_slots.data(), saved_slots.size());
    memcpy(cl_globals::g_SaveSysBuf, saved_sys.data(), saved_sys.size());
    printf("[test] Regression 3 (Save/Continue/Load/Unlock/Cursor/Msg persistence) OK!\n");
    fflush(stdout);
  }

  // Regression 6: Stage Result bonus item icons 0..63 (TIM\item\ITM_00..ITM_63),
  // Stage 1 clear result flow (case 3 -> 4 -> 5 -> 6), and OOB table/NULL path guards.
  {
    const bool saved_strict = g_strict_real_tex_verify;
    const bool saved_mock_tex = g_mock_tex_enable;
    const uintptr_t saved_dev = cl_globals::g_D3DDeviceGlobal;
    const int32_t saved_direct = cl_globals::g_TexCacheUseDirectPath;
    const int32_t saved_bonus = cl_globals::g_ResultBonusItem_00675c6c;
    const int32_t saved_cur_id = cl_globals::g_ItemIconCurId_005ba9b4;
    const uint8_t saved_sub_loaded = cl_globals::g_TitleSubLoaded;
    std::vector<uint8_t> saved_gm(sizeof(cl_globals::g_GameModeWork));
    std::vector<uint8_t> saved_mc(sizeof(cl_globals::g_MissionConfigWork));
    std::vector<uint8_t> saved_trig(sizeof(cl_globals::g_PadBtnTrigArr));
    memcpy(saved_gm.data(), cl_globals::g_GameModeWork, saved_gm.size());
    memcpy(saved_mc.data(), cl_globals::g_MissionConfigWork, saved_mc.size());
    memcpy(saved_trig.data(), cl_globals::g_PadBtnTrigArr, saved_trig.size());

    g_strict_real_tex_verify = true;
    g_mock_tex_enable = true;
    cl_globals::g_D3DDeviceGlobal = reinterpret_cast<uintptr_t>(&g_mock_dev);
    cl_globals::g_TexCacheUseDirectPath = 1;

    CL_Font_Load(1);
    CL_Msg_InitCache();
    cl_globals::g_TitleSubLoaded = 0U;
    cl_globals::g_ItemIconCurId_005ba9b4 = -1;

    for (int32_t id = 0; id < 64; ++id) {
      CL_ItemIcon_Draw(id);
      assert(cl_globals::g_ItemIconSprite_00675c78.tex_handle != 0);
      assert(cl_globals::g_ItemIconCurId_005ba9b4 == id);
      assert(CL_Iht_FormatPath(id + 0x4ed) == 1U);
    }
    CL_ItemIcon_Draw(64);
    CL_ItemIcon_Draw(999);
    CL_ItemIcon_Draw(-1);
    assert(cl_globals::g_ItemIconCurId_005ba9b4 == -1);
    CL_ItemIcon_Unload();

    int16_t* gm16 = reinterpret_cast<int16_t*>(cl_globals::g_GameModeWork);
    uint32_t* trig = reinterpret_cast<uint32_t*>(cl_globals::g_PadBtnTrigArr);
    uint8_t* mc_u8 = reinterpret_cast<uint8_t*>(cl_globals::g_MissionConfigWork);
    const int32_t st1_bonus_ids[6] = { 11, 9, 13, 14, 8, 60 };
    for (int32_t bonus_id : st1_bonus_ids) {
      CL_GameMode_ResetWork();
      memset(mc_u8, 0, sizeof(cl_globals::g_MissionConfigWork));
      gm16[1] = 1;
      gm16[3] = 3;
      gm16[4] = 0;
      gm16[7] = 0;
      cl_globals::g_ResultBonusItem_00675c6c = bonus_id;
      trig[0] = 0x880U;
      CL_Stage_ResultStep();
      assert(gm16[3] == 4 && gm16[7] == bonus_id);
      assert(cl_globals::g_TitleSubLoaded == 1U);

      trig[0] = 0U;
      CL_Stage_ResultStep();
      assert(cl_globals::g_ItemIconSprite_00675c78.tex_handle != 0);
      assert(cl_globals::g_ItemIconCurId_005ba9b4 == bonus_id);

      trig[0] = 0x880U;
      CL_Stage_ResultStep();
      assert(gm16[3] == 5);

      trig[0] = 0U;
      for (int f = 0; f < 128 && gm16[3] == 5; ++f) {
        CL_Stage_ResultStep();
      }
      assert(gm16[3] == 6);
      CL_Stage_ResultStep();
    }

    // OOB / NULL safety checks
    CL_Stage_DrawResultHintMsg(-1);
    CL_Stage_DrawResultHintMsg(15);
    CL_GameMode_ResetWork();
    CL_Stage_PlotStep(-1);
    CL_GameMode_ResetWork();
    CL_Stage_PlotStep(8);
    CL_GameMode_ResetWork();
    CL_Stage_UnlockCardStep(-1);
    CL_GameMode_ResetWork();
    CL_Stage_UnlockCardStep(15);
    CL_Bgm_PlayStageTrack(-1);
    CL_Bgm_PlayStageTrack(32);
    assert(CL_2DTex_LoadFile(nullptr, 0U) == 0U);
    assert(CL_2DTex_LoadFile("", 0U) == 0U);
    assert(CL_2DSprite_LoadFile(nullptr, nullptr) == 0U);
    assert(CL_Item_Pickup(-1, 0) == 0U);
    assert(CL_Item_Pickup(64, 0) == 0U);

    // 0x0050847a/0x005084a5/0x005084d0 load the full difficulty word
    // for the transformed, normal and non-character rate branches.
    {
      std::vector<uint8_t> old_menu(sizeof(cl_globals::g_MenuSlotData));
      std::vector<uint8_t> old_mc(sizeof(cl_globals::g_MissionConfigWork));
      std::vector<uint8_t> old_p0(sizeof(cl_globals::g_Player0Buf));
      memcpy(old_menu.data(), cl_globals::g_MenuSlotData, old_menu.size());
      memcpy(old_mc.data(), cl_globals::g_MissionConfigWork, old_mc.size());
      memcpy(old_p0.data(), cl_globals::g_Player0Buf, old_p0.size());
      std::vector<uint8_t> config(0x7000U, 0U), items(0x80U, 0U);
      auto* menu = reinterpret_cast<uint8_t*>(cl_globals::g_MenuSlotData);
      auto* mc = reinterpret_cast<uint8_t*>(cl_globals::g_MissionConfigWork);
      auto* p0 = reinterpret_cast<uint8_t*>(cl_globals::g_Player0Buf);
      *reinterpret_cast<uint32_t*>(menu + 0x00ad62b8U - 0x00ad2a38U) = cl_ptr32_encode(config.data());
      *reinterpret_cast<uint32_t*>(config.data() + 0x38U) = cl_ptr32_encode(items.data());
      *reinterpret_cast<int16_t*>(items.data() + 0x20U + 0x0cU) = 100;
      *reinterpret_cast<uint16_t*>(p0 + 0x00ada0f6U - 0x00ad9f28U) = 0x100U;
      *reinterpret_cast<int16_t*>(p0 + 0x00adbd34U - 0x00ad9f28U) = 100;
      *reinterpret_cast<int16_t*>(mc + 0x00ad9b8aU - 0x00ad9b30U) = 100;
      *reinterpret_cast<int16_t*>(mc + 0x16U) = 1000;
      mc[0x09U] = 0U;
      mc[0x0eU] = 0U;
      for (unsigned branch = 0; branch < 3; ++branch) {
        *reinterpret_cast<int16_t*>(config.data() + 0x3716U + 2U * branch) = 0x1000;
        *reinterpret_cast<int16_t*>(config.data() + 0x6716U + 2U * branch) = 0x2000;
        mc[4U] = branch == 0 ? 0U : 1U;
        menu[0x00ad2e91U - 0x00ad2a38U] = branch == 2 ? 1U : 0U;
        *reinterpret_cast<int16_t*>(mc + 0x14U) = 0;
        assert(CL_Item_Pickup(1, 1) == 1U);
        assert(*reinterpret_cast<int16_t*>(mc + 0x14U) == 200);
      }
      memcpy(cl_globals::g_MenuSlotData, old_menu.data(), old_menu.size());
      memcpy(cl_globals::g_MissionConfigWork, old_mc.data(), old_mc.size());
      memcpy(cl_globals::g_Player0Buf, old_p0.data(), old_p0.size());
    }


    CL_Title_UnloadSubSprite();
    CL_ItemIcon_Unload();
    CL_Msg_InitCache();
    CL_Font_ReleaseAll();

    g_strict_real_tex_verify = saved_strict;
    g_mock_tex_enable = saved_mock_tex;
    cl_globals::g_D3DDeviceGlobal = saved_dev;
    cl_globals::g_TexCacheUseDirectPath = saved_direct;
    cl_globals::g_ResultBonusItem_00675c6c = saved_bonus;
    cl_globals::g_ItemIconCurId_005ba9b4 = saved_cur_id;
    cl_globals::g_TitleSubLoaded = saved_sub_loaded;
    memcpy(cl_globals::g_GameModeWork, saved_gm.data(), saved_gm.size());
    memcpy(cl_globals::g_MissionConfigWork, saved_mc.data(), saved_mc.size());
    memcpy(cl_globals::g_PadBtnTrigArr, saved_trig.data(), saved_trig.size());

    printf("[test] Regression 6 (Stage Result Bonus Item 0..63 + OOB table guards) OK!\n");
    fflush(stdout);
  }

  // 0x0047ba4e runs the animation sound update after the state tick.
  // An unmapped Arcia clip clears the previous cue cursor (0x00481d66).
  {
    std::vector<uint8_t> actor(0x1f00U, 0U);
    uint32_t desc[44] = {};
    const auto no_op = +[](void*) {};
    uint32_t ticks[1] = {cl_ptr32_encode(reinterpret_cast<const void*>(no_op))};
    desc[23] = cl_ptr32_encode(ticks);
    *reinterpret_cast<uint32_t*>(actor.data() + 0x1dc8U) = cl_ptr32_encode(desc);
    *reinterpret_cast<uint16_t*>(actor.data() + 0x1ceU) = 1U;
    *reinterpret_cast<uint16_t*>(actor.data() + 0x6a4U) = 0xffffU;
    actor[0x1e36U] = actor[0x1e37U] = actor[0x1e38U] = 0xffU;
    CL_Player_TickStateAndIframes(actor.data());
    assert(actor[0x1e36U] == 0U && actor[0x1e37U] == 0U && actor[0x1e38U] == 0U);
    // 0x0047ba25..0x0047ba36 tests only the low half of 0x00ad614c.
    uint8_t* menu = reinterpret_cast<uint8_t*>(cl_globals::g_MenuSlotData);
    uint32_t* gate = reinterpret_cast<uint32_t*>(menu + (0x00ad614cU - 0x00ad2a38U));
    uint8_t* cutscene = menu + (0x00ad6384U - 0x00ad2a38U);
    const uint32_t old_gate = *gate, old_pad = cl_globals::g_PadButtonsPrev;
    const uint8_t old_cutscene = *cutscene;
    *cutscene = 0U; cl_globals::g_PadButtonsPrev = 0U;
    *gate = 0x00010000U;
    CL_Player_TickStateAndIframes(actor.data());
    assert(actor[0x18aU] == 0U);
    *gate = 1U;
    CL_Player_TickStateAndIframes(actor.data());
    assert(actor[0x18aU] == 0xffU);
    *gate = old_gate; *cutscene = old_cutscene; cl_globals::g_PadButtonsPrev = old_pad;
  }

  // 0x0046aa60 (CL_E009_State16_SpDispatch) calls static kSpTbl_005c587c[sub]
  // directly (0x0046aac6), so slot 0x42 (whose descriptor has no per-desc sp_ptrs)
  // must still dispatch sub=0 (0x00477900) and sub=3 (0x0047dad0) back to state 0.
  {
    std::vector<uint8_t> actor(0x1f00U, 0U);
    uint32_t desc[44] = {};
    const auto no_op = +[](void*) {};
    uint32_t inits[18] = {};
    uint32_t ticks[18] = {};
    inits[0] = cl_ptr32_encode(reinterpret_cast<const void*>(no_op));
    ticks[0] = cl_ptr32_encode(reinterpret_cast<const void*>(no_op));
    desc[22] = cl_ptr32_encode(inits);
    desc[23] = cl_ptr32_encode(ticks);
    *reinterpret_cast<uint32_t*>(actor.data() + 0x1dc8U) = cl_ptr32_encode(desc);
    *reinterpret_cast<uint16_t*>(actor.data() + 0x1ceU) = 0x42U;
    actor[0x1df7U] = 16U;
    actor[0x1df9U] = 0U;
    actor[0x1d9U] = 1U;
    actor[0x716U] = 1U;
    CL_E009_State16_SpDispatch(actor.data());
    assert(actor[0x1df7U] == 0U);
    actor[0x1df7U] = 16U;
    actor[0x1df9U] = 3U;
    actor[0x1d9U] = 1U;
    actor[0x716U] = 0U;
    CL_E009_State16_SpDispatch(actor.data());
    assert(actor[0x1df7U] == 0U);
  }

  // 0x00502a30 (CL_Actors_SyncPrevPos): wall-stuck (+0x1e02) and push-stuck (+0x1e04)
  // counters, +0x186/+0x187 clear and +0x195 latch, +0x1e4 displacement, +0x1de0 surface,
  // +0x1d3 skip gate, and preservation of +0x1dd0 desired yaw.
  {
    uint8_t* menu = reinterpret_cast<uint8_t*>(cl_globals::g_MenuSlotData);
    uint32_t* head_p = reinterpret_cast<uint32_t*>(menu + (0x00ad6160U - 0x00ad2a38U));
    uint32_t* surf_p = reinterpret_cast<uint32_t*>(menu + (0x00ad61e8U - 0x00ad2a38U) + 3U * 4U);
    const uint32_t old_head = *head_p;
    const uint32_t old_surf = *surf_p;
    const uint32_t old_phase = cl_globals::g_GameUpdatePhase;
    cl_globals::g_GameUpdatePhase = 0U;
    *surf_p = 0x12345678U;

    std::vector<uint8_t> actor(0x1f00U, 0U);
    uint32_t tri_raw[2] = {0U, 0x0300U};  // shift=0x20 -> tag16=0x0300 -> surf_idx=3
    *reinterpret_cast<uint32_t*>(actor.data() + 0x1de8U) = cl_ptr32_encode(tri_raw);
    *reinterpret_cast<float*>(actor.data() + 0x750U) = 10.0f;
    *reinterpret_cast<float*>(actor.data() + 0x224U) = 4.0f;
    *reinterpret_cast<float*>(actor.data() + 0x744U) = 1.5f;
    *reinterpret_cast<float*>(actor.data() + 0x1dd0U) = 2.5f;
    actor[0x186U] = 1U;
    actor[0x187U] = 4U;
    *head_p = cl_ptr32_encode(actor.data());

    CL_Actors_SyncPrevPos();
    // 0x00502a4c..0x00502a7c: +0x1e4 = sub(+0x750, +0x224) = cur - prev, +0x224 = +0x750
    assert(*reinterpret_cast<const float*>(actor.data() + 0x1e4U) == 6.0f);
    assert(*reinterpret_cast<const float*>(actor.data() + 0x224U) == 10.0f);
    // +0x1dd0 must NOT be overwritten with +0x744
    assert(*reinterpret_cast<const float*>(actor.data() + 0x1dd0U) == 2.5f);
    // 0x00502ab0..0x00502ac2: +0x1e24 and +0x1de0
    assert(*reinterpret_cast<const uint16_t*>(actor.data() + 0x1e24U) == 0x0300U);
    assert(*reinterpret_cast<const uint32_t*>(actor.data() + 0x1de0U) == 0x12345678U);
    // 0x00502ad1..0x00502b34: +0x1e02=1, +0x1e04=1, +0x195|=4, +0x186=0, +0x187=0
    assert(*reinterpret_cast<const uint16_t*>(actor.data() + 0x1e02U) == 1U);
    assert(*reinterpret_cast<const uint16_t*>(actor.data() + 0x1e04U) == 1U);
    assert(actor[0x195U] == 4U && actor[0x186U] == 0U && actor[0x187U] == 0U);

    // 30 more wall-hit frames reach 0x1f -> CL_Alg_CheckMoveAbort aborts (0x004fea61)
    actor[0x2d0U] = 1U;  // branch returning 2U without needing full ALG table
    *reinterpret_cast<uint32_t*>(actor.data() + 0x290U) = 0xdeadbeefU;
    for (int i = 0; i < 30; ++i) {
      actor[0x186U] = 1U;
      CL_Actors_SyncPrevPos();
    }
    assert(*reinterpret_cast<const uint16_t*>(actor.data() + 0x1e02U) == 0x1fU);
    assert(CL_Alg_CheckMoveAbort(actor.data()) == 2U);

    // Clearing +0x186 resets +0x1e02 to 0; +0x1d3 != 0 skips the block
    CL_Actors_SyncPrevPos();
    assert(*reinterpret_cast<const uint16_t*>(actor.data() + 0x1e02U) == 0U);
    actor[0x1d3U] = 1U;
    actor[0x186U] = 1U;
    CL_Actors_SyncPrevPos();
    assert(*reinterpret_cast<const uint16_t*>(actor.data() + 0x1e02U) == 0U && actor[0x186U] == 1U);

    *head_p = old_head;
    *surf_p = old_surf;
    cl_globals::g_GameUpdatePhase = old_phase;
  }

  // R15-B2k: g_PhaseDesc_005c8ee8 (0x005c8ee8) must inherit Flawed/Claw (slot 0x26 = 0x005c8f98)
  // init/tick/sp_disp tables (0x005c4db4/0x005c4dfc/0x00464420), NOT Blasphemy (slot 0x25).
  {
    const auto* phase = static_cast<const uint32_t*>(CL_Enemy_GetRelocatedDescByVa(0x005c8ee8U));
    const auto* claw = static_cast<const uint32_t*>(CL_Legion_GetActorDesc(0x26U));
    const auto* blasp = static_cast<const uint32_t*>(CL_Legion_GetActorDesc(0x25U));
    assert(phase != nullptr && claw != nullptr && blasp != nullptr);
    assert(phase[26] == claw[26] && phase[26] != blasp[26]);
    const auto* p_init = static_cast<const uint32_t*>(cl_ptr32_decode(phase[22]));
    const auto* c_init = static_cast<const uint32_t*>(cl_ptr32_decode(claw[22]));
    const auto* b_init = static_cast<const uint32_t*>(cl_ptr32_decode(blasp[22]));
    const auto* p_tick = static_cast<const uint32_t*>(cl_ptr32_decode(phase[23]));
    const auto* c_tick = static_cast<const uint32_t*>(cl_ptr32_decode(claw[23]));
    assert(p_init != nullptr && c_init != nullptr && b_init != nullptr && p_tick != nullptr && c_tick != nullptr);
    assert(p_init[0] == c_init[0] && p_tick[0] == c_tick[0]);
    assert(p_init[16] == c_init[16] && p_tick[16] == c_tick[16]);
    assert(p_init[0] != b_init[0] || p_tick[0] != static_cast<const uint32_t*>(cl_ptr32_decode(blasp[23]))[0]);
    assert(phase[4] == 0x3fb33333U && phase[15] == 0x3d75c28fU && phase[16] == 0x00000101U);
    assert(phase[17] == claw[17] && phase[19] == claw[19]);
    assert(phase[30] == 0xc0a00000U && phase[31] == 0x460ca000U && phase[37] == 0U && phase[40] == 8U);
  }

  // Post-Final-Boss black-screen & Title menu regression tests:
  // 1) VitaD3D8FixedFuncState reset must clear stale 3D ShadowPass / AlphaBumpPass / DualTexPass
  //    TSS states so fullscreen movie quads always sample Stage 0 cleanly without Stage 1 DOT3.
  {
    VitaD3D8FixedFuncState ff{};
    // ShadowPass: TSS0 COLOROP=SELECTARG1(2), COLORARG1=DIFFUSE(0) -> stage0_uses_texture_rgb()==false
    ff.set_tss(0U, 1U, 2U);
    ff.set_tss(0U, 2U, 0U);
    assert(!ff.stage0_uses_texture_rgb());
    ff.reset();
    assert(ff.stage0_uses_texture_rgb());

    // AlphaBumpPass + DualTexPass: TSS0 COLOROP=DISABLE(1), TSS1 COLOROP=DOTPRODUCT3(24)
    ff.set_tss(0U, 1U, 1U);
    ff.set_tss(1U, 1U, 24U);
    ff.set_tss(1U, 2U, 0x12U);
    assert(!ff.stage0_uses_texture_rgb());
    ff.reset();
    assert(ff.stage0_uses_texture_rgb());
    uint32_t s1_op = 99U, s1_aop = 99U;
    bool s1_comp = true;
    ff.resolve_stage1_combiner(s1_op, s1_comp, s1_aop);
    assert(s1_op == 0U && !s1_comp && s1_aop == 0U);
    const float diff[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
    const float tex0[4] = { 0.8f, 0.4f, 0.2f, 1.0f };
    const float tex1[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    float out[4]{};
    ff.eval_combiner_rgba(diff, tex0, true, tex1, true, out);
    assert(fabsf(out[0] - 0.8f) < 1e-4f && fabsf(out[1] - 0.4f) < 1e-4f && fabsf(out[2] - 0.2f) < 1e-4f);
  }

  // 2) CL_Fade_AccelerateEnd() accelerates an active 600-frame NowLoading fade down to 2 frames.
  {
    uint16_t saved_w0 = cl_globals::g_FadeStateWords[0];
    uint16_t saved_w6 = cl_globals::g_FadeStateWords[6];
    cl_globals::g_FadeStateWords[0] = 1U;
    cl_globals::g_FadeStateWords[6] = 0x258U;
    CL_Fade_AccelerateEnd();
    assert(cl_globals::g_FadeStateWords[6] == 2U);
    cl_globals::g_FadeStateWords[0] = saved_w0;
    cl_globals::g_FadeStateWords[6] = saved_w6;
  }

  // 3) CL_Title_UpdateFrame case 12 (CL_Title_QuitConfirmState):
  //    Pressing Circle on Title (menuVis==0) or choosing QUIT GAME (menuVis==1) must enter
  //    case 12 (defaulting to NO), and cancelling/selecting NO must return to MenuState case 1
  //    (never case 0 full Title reload) while preserving menu visibility accurately.
  {
    uint8_t fake_task[0x40]{};
    const uintptr_t old_task = cl_globals::g_CurrentTaskPtr;
    const uint32_t old_vis = cl_globals::g_TitleMenuDrawFlag;
    const uint8_t old_ent = cl_globals::g_TitleEnterPressed;
    const int32_t old_cur = cl_globals::g_TitleCursorIdx;
    const int32_t old_cnt = cl_globals::g_TitleMenuCount;
    const int32_t old_scr = cl_globals::g_TitleScrollOffset;
    const uint8_t old_logo = cl_globals::g_Title3DLogoEnabled;
    const uint32_t old_trig = cl_globals::g_PadBtnTrigArr[0];
    const uint32_t old_rep = cl_globals::g_PadBtnRepeatArr[0];

    cl_globals::g_CurrentTaskPtr = reinterpret_cast<uintptr_t>(fake_task);
    cl_globals::g_Title3DLogoEnabled = 0U;
    cl_globals::g_TitleMenuCount = 6;
    cl_globals::g_TitleCursorIdx = 5;
    cl_globals::g_TitleScrollOffset = 2;
    cl_globals::g_TitleCursorPtr = reinterpret_cast<uintptr_t>(&cl_globals::g_TitleCursorIdx);
    memset(cl_globals::g_TitleItemDisabled, 0, sizeof(cl_globals::g_TitleItemDisabled));

    // Scenario A: menuVis==0 -> Circle -> case 12 -> wait 4 -> Circle cancel -> MenuState case 1 -> menuVis==0
    CL_Title_HideMenu();
    cl_globals::g_TitleEnterPressed = 0U;
    *reinterpret_cast<uint16_t*>(fake_task + 0x0a) = 2U;
    *reinterpret_cast<uint16_t*>(fake_task + 0x0c) = 3U;
    *reinterpret_cast<int16_t*>(fake_task + 0x18) = 0x708;
    cl_globals::g_PadBtnTrigArr[0] = 0x20U;
    cl_globals::g_PadBtnRepeatArr[0] = 0U;
    CL_Title_UpdateFrame();
    assert(*reinterpret_cast<uint16_t*>(fake_task + 0x0a) == 12U);
    assert(cl_globals::g_TitleEnterPressed == 1U);
    assert(CL_Title_IsMenuVisible() == 1U);

    cl_globals::g_PadBtnTrigArr[0] = 0U;
    for (int f = 0; f < 5; ++f) {
      CL_Title_UpdateFrame();
    }
    assert(*reinterpret_cast<uint16_t*>(fake_task + 0x0a) == 12U);
    assert(*reinterpret_cast<int16_t*>(fake_task + 0x1a) == 1); // Default cursor = NO
    cl_globals::g_PadBtnTrigArr[0] = 0x20U; // Cancel with Circle
    CL_Title_UpdateFrame();
    cl_globals::g_PadBtnTrigArr[0] = 0U;
    CL_Title_UpdateFrame(); // step 3 -> returns to task state 2, sub 1 (NOT sub 0!)
    assert(*reinterpret_cast<uint16_t*>(fake_task + 0x0a) == 2U);
    assert(*reinterpret_cast<uint16_t*>(fake_task + 0x0c) == 1U);
    CL_Title_UpdateFrame(); // MenuState case 1 restores hidden menu & clears g_TitleEnterPressed
    assert(*reinterpret_cast<uint16_t*>(fake_task + 0x0a) == 2U);
    assert(*reinterpret_cast<uint16_t*>(fake_task + 0x0c) == 3U);
    assert(CL_Title_IsMenuVisible() == 0U);
    assert(cl_globals::g_TitleEnterPressed == 0U);

    // Scenario B: menuVis==1 -> select QUIT GAME -> case 12 -> Cross on NO -> MenuState case 1 -> menuVis stays 1
    CL_Title_ShowMenu();
    cl_globals::g_TitleCursorIdx = 5;
    cl_globals::g_PadBtnTrigArr[0] = 0x880U;
    CL_Title_UpdateFrame();
    assert(*reinterpret_cast<uint16_t*>(fake_task + 0x0a) == 12U);
    assert(cl_globals::g_TitleEnterPressed == 0U);
    cl_globals::g_PadBtnTrigArr[0] = 0U;
    for (int f = 0; f < 5; ++f) {
      CL_Title_UpdateFrame();
    }
    assert(*reinterpret_cast<int16_t*>(fake_task + 0x1a) == 1); // Default cursor = NO
    cl_globals::g_PadBtnTrigArr[0] = 0x880U; // Confirm NO
    CL_Title_UpdateFrame();
    cl_globals::g_PadBtnTrigArr[0] = 0U;
    CL_Title_UpdateFrame(); // step 3 -> task state 2, sub 1
    assert(*reinterpret_cast<uint16_t*>(fake_task + 0x0a) == 2U);
    assert(*reinterpret_cast<uint16_t*>(fake_task + 0x0c) == 1U);
    CL_Title_UpdateFrame(); // MenuState case 1 keeps menu visible!
    assert(*reinterpret_cast<uint16_t*>(fake_task + 0x0c) == 3U);
    assert(CL_Title_IsMenuVisible() == 1U);

    cl_globals::g_CurrentTaskPtr = old_task;
    cl_globals::g_TitleMenuDrawFlag = old_vis;
    cl_globals::g_TitleEnterPressed = old_ent;
    cl_globals::g_TitleCursorIdx = old_cur;
    cl_globals::g_TitleMenuCount = old_cnt;
    cl_globals::g_TitleScrollOffset = old_scr;
    cl_globals::g_Title3DLogoEnabled = old_logo;
    cl_globals::g_PadBtnTrigArr[0] = old_trig;
    cl_globals::g_PadBtnRepeatArr[0] = old_rep;
  }

  // Regression tests for P0/P1 PS Vita porting & performance optimizations
  {
    // 1. VitaFsCache: per-dir case-insensitive lookup, negative miss cache, and write invalidation
    cl_decomp::VitaFsCache cache("ux0:data/chaos_legion");
    std::vector<std::string> root_entries = { "CLDIP.DAT", "TIM", "MOVIE" };
    std::vector<std::string> tim_entries = { "pc" };
    std::vector<std::string> pc_entries = { "PERM_CL4_AddTex00.tga" };
    std::vector<std::string> movie_entries = { "TITLE.mp4" };
    auto mock_enum = [&](const std::string& dir, std::vector<std::string>& out) -> bool {
      if (dir == "ux0:data/chaos_legion") { out = root_entries; return true; }
      if (dir == "ux0:data/chaos_legion/TIM") { out = tim_entries; return true; }
      if (dir == "ux0:data/chaos_legion/TIM/pc") { out = pc_entries; return true; }
      if (dir == "ux0:data/chaos_legion/MOVIE") { out = movie_entries; return true; }
      return false;
    };
    std::string out_path;
    assert(cache.resolve("./tim\\PC\\perm_cl4_addtex00.TGA", out_path, mock_enum));
    assert(out_path == "ux0:data/chaos_legion/TIM/pc/PERM_CL4_AddTex00.tga");
    assert(cache.stats().dir_scans == 3U);
    // Repeated lookup hits positive cache with zero extra dir scans
    assert(cache.resolve("TIM/pc/PERM_CL4_AddTex00.tga", out_path, mock_enum));
    assert(cache.stats().dir_scans == 3U);
    assert(cache.stats().positive_hits == 1U);
    // Missing movie file is negative-cached on second lookup with zero extra dir scans
    assert(!cache.resolve("MOVIE/MISSING.mp4", out_path, mock_enum));
    const uint32_t scans_after_miss = cache.stats().dir_scans;
    assert(!cache.resolve("movie\\missing.mp4", out_path, mock_enum));
    assert(cache.stats().dir_scans == scans_after_miss);
    assert(cache.stats().negative_hits == 1U);
    // Creating a new save file + invalidating cache makes it immediately visible
    assert(!cache.resolve("CL_UD00.DAT", out_path, mock_enum));
    root_entries.push_back("CL_UD00.DAT");
    cache.invalidate("CL_UD00.DAT");
    assert(cache.resolve("cl_ud00.dat", out_path, mock_enum));
    assert(out_path == "ux0:data/chaos_legion/CL_UD00.DAT");

    // 2. Runtime toggle precedence & whole-word OFF spellings (vita-port-skill runtime.md §5c)
    assert(!cl_vita::parse_flag_value_enabled(nullptr));
    assert(!cl_vita::parse_flag_value_enabled(""));
    assert(!cl_vita::parse_flag_value_enabled("0"));
    assert(!cl_vita::parse_flag_value_enabled("no"));
    assert(!cl_vita::parse_flag_value_enabled("off"));
    assert(!cl_vita::parse_flag_value_enabled("OFF"));
    assert(!cl_vita::parse_flag_value_enabled("false"));
    assert(!cl_vita::parse_flag_value_enabled("False"));
    assert(!cl_vita::parse_flag_value_enabled("disable"));
    assert(!cl_vita::parse_flag_value_enabled("disabled"));
    assert(cl_vita::parse_flag_value_enabled("1"));
    assert(cl_vita::parse_flag_value_enabled("on"));
    assert(cl_vita::parse_flag_value_enabled("true"));
    // Precedence: disable_file > disable_env > enable_env > enable_file > default
    assert(!cl_vita::resolve_runtime_toggle(true, nullptr, "1", true, true));
    assert(!cl_vita::resolve_runtime_toggle(false, "1", "1", true, true));
    assert(cl_vita::resolve_runtime_toggle(false, "0", "1", false, false));
    assert(!cl_vita::resolve_runtime_toggle(false, "off", "off", true, true));
    assert(cl_vita::resolve_runtime_toggle(false, nullptr, nullptr, true, false));
    assert(!cl_vita::resolve_runtime_toggle(false, nullptr, nullptr, false, false));

    // 3. vitaGL glDrawArrays 0xC000 vertex chunking guard
    {
      // Under limit -> single chunk
      const cl_vita::CLDrawArraysChunk c0 = cl_vita::d3d8_next_draw_arrays_chunk(4U, 0U, 1200U);
      assert(c0.start == 0U && c0.count == 1200U && c0.next_start == 1200U);
      // Triangle list over 0xC000 (49152) -> exact 3-aligned chunks covering all vertices
      uint32_t pos = 0U, draws = 0U, total = 100002U;
      while (pos < total) {
        const cl_vita::CLDrawArraysChunk ch = cl_vita::d3d8_next_draw_arrays_chunk(4U, pos, total);
        assert(ch.count > 0U && ch.count <= cl_vita::kVitaGLMaxDrawArraysVerts);
        assert((ch.count % 3U) == 0U);
        assert(ch.next_start > pos);
        pos = ch.next_start;
        ++draws;
      }
      assert(draws == 3U && pos == total);
      // Triangle strip over 0xC000 -> even advance with 2-vertex overlap preserves winding
      const cl_vita::CLDrawArraysChunk ts = cl_vita::d3d8_next_draw_arrays_chunk(5U, 0U, 60000U);
      assert(ts.count == 0xC000U && ts.next_start == 0xBFFEU && ((ts.next_start & 1U) == 0U));
    }

    // 4. Dyadic VS s0_mode bit decode (cl_shaders.h) matches bitmask across all 16 values 0..15
    for (uint32_t m = 0U; m < 16U; ++m) {
      const float s0_mode = static_cast<float>(m);
      const float b0_tmp = s0_mode * 0.5f;
      const float f0 = (b0_tmp - floorf(b0_tmp) >= 0.25f) ? 1.0f : 0.0f;
      const float b1_tmp = floorf(b0_tmp) * 0.5f;
      const float f1 = (b1_tmp - floorf(b1_tmp) >= 0.25f) ? 1.0f : 0.0f;
      const float b2_tmp = floorf(b1_tmp) * 0.5f;
      const float f2 = (b2_tmp - floorf(b2_tmp) >= 0.25f) ? 1.0f : 0.0f;
      const float f3 = (floorf(b2_tmp) >= 0.5f) ? 1.0f : 0.0f;
      assert((f0 > 0.5f) == ((m & 1U) != 0U));
      assert((f1 > 0.5f) == ((m & 2U) != 0U));
      assert((f2 > 0.5f) == ((m & 4U) != 0U));
      assert((f3 > 0.5f) == ((m & 8U) != 0U));
    }
    // Verify kFsTssOpaqueCg has NO discard instruction (preserves PowerVR SGX543 Hardware HSR)
    assert(strstr(cl_vita::kFsTssOpaqueCg, "discard") == nullptr);
    assert(strstr(cl_vita::kFsOpaqueCg, "discard") == nullptr);
    assert(strstr(cl_vita::kVsStandardCg, "fmod") == nullptr);
    assert(strstr(cl_vita::kVsSkinnedCg, "fmod") == nullptr);
    printf("[test] P0/P1 Vita optimizations (FsCache, runtime toggle, 0xC000 DrawArrays, USSE shaders) OK!\n");
  }

  // R15: Boss Siela death flash (g_Unk00ad9f18=1U) must NOT clear g_D3DRenderPrimitiveReady,
  // and CL_StageResult_LoadBgSprite must read byte mc[0x0e] (not uint32_t element 0x0e == byte 0x38).
  {
    const uint32_t saved_init = cl_globals::g_D3DInitReady;
    const uint32_t saved_prdy = cl_globals::g_D3DRenderPrimitiveReady;
    const uint32_t saved_fbp = cl_globals::g_Unk00ad9f18;
    const uintptr_t saved_cmd = cl_globals::g_RenderCmdPtr;
    cl_globals::g_CameraNearClampMode = 0U;
    cl_plat_d3d_sync_render_opts();
    assert(cl_globals::g_D3DInitReady == 0U);
    assert(cl_globals::g_Unk00ad9f18 == 1U);
    cl_globals::g_D3DRenderPrimitiveReady = 1U;
    static uint8_t s_flash_pkt[4096]{};
    cl_globals::g_RenderCmdPtr = reinterpret_cast<uintptr_t>(s_flash_pkt);
    CL_ScreenFlash_Draw004404e0(0.75f);
    assert(cl_globals::g_D3DRenderPrimitiveReady == 1U);
    cl_globals::g_RenderCmdPtr = saved_cmd;
    cl_globals::g_Unk00ad9f18 = saved_fbp;
    cl_globals::g_D3DRenderPrimitiveReady = saved_prdy;
    cl_globals::g_D3DInitReady = saved_init;

    uint8_t* mc = reinterpret_cast<uint8_t*>(cl_globals::g_MissionConfigWork);
    const uint8_t saved_0e = mc[0x0e];
    const uint8_t saved_38 = mc[0x38];
    mc[0x0e] = 0U;
    mc[0x38] = 1U; // Non-zero at uint32_t[14] must NOT trigger Arcia BG for Sieg
    CL_StageResult_LoadBgSprite();
    assert(strcmp(cl_globals::g_TitleSubPath, "TIM\\STAGE\\StageResultBG_B.tm2") == 0);
    mc[0x0e] = 1U;
    mc[0x38] = 0U;
    CL_StageResult_LoadBgSprite();
    assert(strcmp(cl_globals::g_TitleSubPath, "TIM\\STAGE\\StageResultBG_Arcia.tm2") == 0);
    mc[0x0e] = saved_0e;
    mc[0x38] = saved_38;
    printf("[test] R15 (Boss Siela death flash g_Unk00ad9f18=1U + StageResultBG byte[0x0e]) OK!\n");
  }

  // R16: Comprehensive Settings (OPTIONS) menu audit & fix verification
  // Covers GAME, MOVIE (CAPTION), CONTROL (BUTTON TYPE / Presets / Remap / Camera),
  // SOUND (SE/BGM volume, mute, ducking, SE PLAY MAX, ADPCM), GRAPHIC (CharacterQuality),
  // and TRAINER help-text clear.
  {
    using cl_decomp::CL_EnsureUdConfTablesInit;
    using cl_decomp::CL_ApplyInputBindings;
    using cl_decomp::CL_Input_ReinitGamepad00420c10;
    using cl_decomp::CL_KeyConfig_BindKeyCode00420780;
    using cl_decomp::CL_Movie_SelectCaptionTable00404600;
    using cl_decomp::CL_Movie_TickCaptionAtTicks;
    using cl_decomp::CL_Sound_ApplyOptVolumes00480b30;
    using cl_decomp::CL_Sound_GetSeOptGainForTest;
    using cl_decomp::CL_Sound_GetBgmOptGainForTest;
    using cl_decomp::CL_Sound_SetMaxChannels00405e40;
    using cl_decomp::CL_Sound_GetMaxChannelsForTest;
    using cl_decomp::CL_Bgm_SetDuckMode;
    using cl_decomp::CL_Bgm_SetStreamVol;
    using cl_decomp::CL_Bgm_SetMasterVol;
    using cl_decomp::CL_Display_ApplyRenderOpts00405b10;
    using cl_decomp::CL_Option_DrawMainPage0041fb90;
    using cl_decomp::CL_Option_TickGamePage0041db80;
    using cl_decomp::CL_Option_TickCaptionPage0041f910;

    // Save mutable globals we touch
    uint32_t saved_cfg[12];
    memcpy(saved_cfg, cl_globals::g_GameConfig, sizeof(saved_cfg));
    const uintptr_t saved_inp = cl_globals::g_InputManager;
    const uint8_t saved_snd_en = cl_globals::g_SoundEnabled;
    const uint32_t saved_duck = cl_globals::g_Unk0068242c;
    const uint32_t saved_bgm_sv = cl_globals::g_BgmSavedVol_005ce8bc;
    const uint32_t saved_se_sv = cl_globals::g_SeSavedVol_005ce8b8;
    const uint32_t saved_lang = cl_globals::g_LanguageId;
    const uint32_t saved_cap_ptr = cl_globals::g_MovieCaptionPtr_006324f8;
    const uint32_t saved_cap_cnt = cl_globals::g_Unk006324f4;
    const uint32_t saved_cap_idx = cl_globals::g_Unk005a5f50;
    const uint32_t saved_env_mode = cl_globals::g_StageEnvAlphaMode;
    const int32_t  saved_msg_id = cl_globals::g_MsgCurId;
    const uintptr_t saved_dev_r16 = cl_globals::g_D3DDeviceGlobal;
    const uintptr_t saved_cmd_r16 = cl_globals::g_RenderCmdPtr;
    static uint8_t s_r16_pkt[16384]{};
    cl_globals::g_D3DDeviceGlobal = reinterpret_cast<uintptr_t>(&g_mock_dev);
    cl_globals::g_RenderCmdPtr = reinterpret_cast<uintptr_t>(s_r16_pkt);

    // 1. g_UdConfPresetIndex MUST alias g_GameConfig byte 0x19 (EXE 0x00ad0429)
    uint8_t* cfg8 = reinterpret_cast<uint8_t*>(cl_globals::g_GameConfig);
    assert(&cl_globals::g_UdConfPresetIndex == cfg8 + 0x19U);
    cfg8[0x19] = 3U;
    assert(cl_globals::g_UdConfPresetIndex == 3U);
    cl_globals::g_UdConfPresetIndex = 2U;
    assert(cfg8[0x19] == 2U);

    // 2. Presets, Vita labels, null-safe CL_Input_ReinitGamepad00420c10, and custom button swap
    CL_EnsureUdConfTablesInit();
    assert(cl_globals::g_UdConfPresets[0] != 0U);
    std::vector<uint8_t> vita_presets(0x1600U, 0U);
    std::vector<uint8_t> vita_labels(0x171cU, 0U);
    char vita_def_lbl[64]{};
    cl_decomp::cl_init_udconf_static_tables(vita_labels.data(), vita_def_lbl, vita_presets.data(), true);
    // Verify Vita labels for 0x100..0x109 and presets 2/3 stick names
    const char* gp2_slot0 = reinterpret_cast<const char*>(vita_presets.data() + 3U * 0x580U);
    assert(strcmp(gp2_slot0, "L-STICK") == 0);
    const char* gp1_slot0 = reinterpret_cast<const char*>(vita_presets.data() + 2U * 0x580U);
    assert(strcmp(gp1_slot0, "L-STICK/D-PAD") == 0);
    bool found_tri = false, found_cross = false, found_sq = false;
    for (int i = 0; i < 87; ++i) {
      int32_t code = 0;
      memcpy(&code, vita_labels.data() + i * 0x44, 4);
      const char* nm = reinterpret_cast<const char*>(vita_labels.data() + i * 0x44 + 4);
      if (code == 0x100 && strcmp(nm, "TRIANGLE") == 0) found_tri = true;
      if (code == 0x102 && strcmp(nm, "CROSS") == 0) found_cross = true;
      if (code == 0x103 && strcmp(nm, "SQUARE") == 0) found_sq = true;
    }
    assert(found_tri && found_cross && found_sq);

    cl_globals::g_InputManager = 0U;
    CL_Input_ReinitGamepad00420c10(); // Must not crash when g_InputManager == nullptr
    assert(cl_globals::g_UdConfDevType_005b5970 == 1U);
    alignas(8) uint8_t fake_inp_r16[0x400]{};
    cl_globals::g_InputManager = reinterpret_cast<uintptr_t>(fake_inp_r16);

    // Copy Vita GAMEPAD 2 preset into g_UdConfActive and swap Attack (SQUARE=0x103) with Jump (CROSS=0x102)
    memcpy(cl_globals::g_UdConfActive, vita_presets.data() + 3U * 0x580U, 0x580U);
    memcpy(cl_globals::g_LabelTable, vita_labels.data(), 0x171cU);
    CL_ApplyInputBindings(cl_globals::g_UdConfActive);
    const int32_t orig_atk = cl_globals::g_KeyBindingTableB[8];
    const int32_t orig_jmp = cl_globals::g_KeyBindingTableB[9];
    assert(orig_atk == 3 && orig_jmp == 2); // SQUARE(3) and CROSS(2)
    uint32_t atk_slot = 0xffffffffU;
    for (uint32_t s = 0U; s < 16U; ++s) {
      int32_t act_id = -1;
      memcpy(&act_id, cl_globals::g_UdConfActive + s * 0x58U + 0x54U, 4);
      if (act_id == 8) { atk_slot = s; break; }
    }
    assert(atk_slot < 16U);
    cl_globals::g_KeyConfigSelSlot_005b596c = atk_slot;
    CL_KeyConfig_BindKeyCode00420780(0x102); // Bind CROSS to Attack -> swaps with Jump!
    CL_ApplyInputBindings(cl_globals::g_UdConfActive);
    assert(cl_globals::g_KeyBindingTableB[8] == 2 && cl_globals::g_KeyBindingTableB[9] == 3);

    // 3. VitaPadInput preset 2/3 D-Pad routing, custom bindings, and key_config_editing Cross/Square separation
    {
      uint8_t pkt[32]{};
      // GAMEPAD 1 (preset 2): D-Pad Right -> Left Stick X = 0xff, Right Stick X stays neutral (0x80)
      cl_decomp::VitaPadInput pi{};
      pi.buttons = cl_decomp::kVitaBtnRight;
      pi.lx = pi.ly = pi.rx = pi.ry = 0x80U;
      pi.menu_mode = false;
      pi.button_preset = 2U;
      cl_decomp::vita_build_cl_pad_packet(pi, pkt);
      assert(pkt[6] == 0xffU && pkt[4] == 0x80U);

      // GAMEPAD 2 (preset 3): D-Pad Right -> Right Stick X = 0xff, Left Stick X stays neutral (0x80)
      pi.button_preset = 3U;
      cl_decomp::vita_build_cl_pad_packet(pi, pkt);
      assert(pkt[4] == 0xffU && pkt[6] == 0x80U);

      // Custom pad_bindings active in gameplay: physical CROSS now triggers Attack (bit 7 = SQUARE = 0x80 clear -> ~0x80 = 0x7f)
      pi.buttons = cl_decomp::kVitaBtnCross;
      pi.pad_bindings = cl_globals::g_KeyBindingTableB;
      cl_decomp::vita_build_cl_pad_packet(pi, pkt);
      assert((pkt[3] & 0x80U) == 0U); // Attack triggered!
      assert((pkt[3] & 0x40U) != 0U); // Jump NOT triggered!

      // Menu mode keeps standard Cross->Square confirm alias; key_config_editing disables alias!
      pi.menu_mode = true;
      pi.key_config_editing = false;
      cl_decomp::vita_build_cl_pad_packet(pi, pkt);
      assert((pkt[3] & 0x40U) == 0U && (pkt[3] & 0x80U) == 0U); // Both Cross & Square in normal menu

      pi.key_config_editing = true;
      cl_decomp::vita_build_cl_pad_packet(pi, pkt);
      assert((pkt[3] & 0x40U) == 0U && (pkt[3] & 0x80U) != 0U); // ONLY Cross during key config edit!
    }

    // 4. Movie Captions (CL_Movie_SelectCaptionTable00404600 & CL_Movie_TickCaptionAtTicks)
    cl_globals::g_LanguageId = 1U; // EN
    CL_Movie_SelectCaptionTable00404600(0, 0U, 1); // PRO00 ON
    assert(cl_globals::g_MovieCaptionPtr_006324f8 != 0U);
    assert(cl_globals::g_Unk005a5f50 == 0U);
    cl_globals::g_Unk006324f4 = 30U; // 30 EN captions for PRO00
    CL_Movie_TickCaptionAtTicks(10); // Before first caption [27..90]
    assert(cl_globals::g_Unk005a5f50 == 0U);
    CL_Movie_TickCaptionAtTicks(91); // Past caption 0 end (90) -> advances to caption 1
    assert(cl_globals::g_Unk005a5f50 == 1U);
    CL_Movie_TickCaptionAtTicks(185); // Past caption 1 end (180) -> advances to caption 2
    assert(cl_globals::g_Unk005a5f50 == 2U);
    CL_Movie_SelectCaptionTable00404600(0, 0U, 0); // OFF
    assert(cl_globals::g_MovieCaptionPtr_006324f8 == 0U);
    cl_globals::g_LanguageId = 0U; // JP
    CL_Movie_SelectCaptionTable00404600(0, 0U, 1);
    assert(cl_globals::g_MovieCaptionPtr_006324f8 != 0U);

    // 5. Sound: AudioMixerCore max voices, master SE gain, ADPCM playback, BGM opt gain & ducking
    {
      cl_vita::AudioMixerCore mx;
      cl_vita::AudioClip tone{};
      tone.sample_rate = 44100U;
      tone.channels = 1U;
      tone.samples.assign(4096U, 16000);
      tone.valid = true;
      mx.set_max_voices(4);
      assert(mx.max_voices == 4);
      for (int i = 0; i < 8; ++i) {
        mx.play_clip(&tone, 1.0f, false);
      }
      assert(mx.active_count() == 4);
      mx.set_max_voices(1);
      assert(mx.active_count() == 1);

      int32_t pcm[256 * 2]{};
      mx.set_se_master_gain(0.0f);
      mx.mix_into(pcm, 256);
      for (int i = 0; i < 512; ++i) assert(pcm[i] == 0); // True mute at 0.0f!

      memset(pcm, 0, sizeof(pcm));
      mx.set_se_master_gain(0.5f);
      mx.mix_into(pcm, 256);
      assert(pcm[0] > 7000 && pcm[0] < 9000); // ~8000 at 0.5 gain!

      // Verify 4-bit IMA-ADPCM clip (empty samples, non-empty adpcm_data) plays cleanly via has_audio()
      cl_vita::AudioMixerCore mx2;
      cl_vita::AudioClip adpcm{};
      adpcm.sample_rate = 44100U;
      adpcm.channels = 1U;
      adpcm.adpcm_block_align = 36U;
      adpcm.adpcm_frames_per_block = 65U;
      adpcm.adpcm_total_frames = 65U;
      adpcm.adpcm_data.assign(36U, 0x33U);
      // Set initial predictor = 12000 (int16_t LE) and step_idx = 20
      adpcm.adpcm_data[0] = static_cast<uint8_t>(12000 & 0xff);
      adpcm.adpcm_data[1] = static_cast<uint8_t>((12000 >> 8) & 0xff);
      adpcm.adpcm_data[2] = 20U;
      adpcm.adpcm_data[3] = 0U;
      adpcm.valid = true;
      assert(adpcm.has_audio() && adpcm.samples.empty());
      mx2.set_se_master_gain(1.0f);
      assert(mx2.play_clip(&adpcm, 1.0f, false) >= 0);
      memset(pcm, 0, sizeof(pcm));
      mx2.mix_into(pcm, 64);
      int64_t adpcm_energy = 0;
      for (int i = 0; i < 128; ++i) adpcm_energy += abs(pcm[i]);
      assert(adpcm_energy > 0);
    }

    cl_globals::g_SoundEnabled = 1U;
    cl_globals::g_Unk0068242c = 0U;
    CL_Sound_ApplyOptVolumes00480b30(0, 0); // MIN/MIN -> true mute 0.0f
    assert(CL_Sound_GetSeOptGainForTest() == 0.0f);
    assert(CL_Sound_GetBgmOptGainForTest() == 0.0f);

    CL_Sound_ApplyOptVolumes00480b30(0x40, 0x40); // Mid
    assert(CL_Sound_GetSeOptGainForTest() > 0.45f && CL_Sound_GetSeOptGainForTest() < 0.56f);
    assert(CL_Sound_GetBgmOptGainForTest() > 0.45f && CL_Sound_GetBgmOptGainForTest() < 0.56f);

    // Track volume changes must NOT clobber g_BgmOptGain
    const float mid_bgm = CL_Sound_GetBgmOptGainForTest();
    CL_Bgm_SetStreamVol(0, 0x7f);
    CL_Bgm_SetMasterVol(0x7f);
    assert(fabsf(CL_Sound_GetBgmOptGainForTest() - mid_bgm) < 0.001f);

    // Ducking respects saved user volume (muted stays muted, MAX ducks to 0.25 and restores to 1.0)
    CL_Sound_ApplyOptVolumes00480b30(0x7f, 0); // BGM muted
    cl_globals::g_Unk0068242c = 1U;
    CL_Bgm_SetDuckMode(0);
    assert(CL_Sound_GetBgmOptGainForTest() == 0.0f);
    CL_Bgm_SetDuckMode(1);
    assert(CL_Sound_GetBgmOptGainForTest() == 0.0f);

    CL_Sound_ApplyOptVolumes00480b30(0x7f, 0x7f); // BGM MAX
    cl_globals::g_Unk0068242c = 1U;
    CL_Bgm_SetDuckMode(0);
    assert(CL_Sound_GetBgmOptGainForTest() > 0.20f && CL_Sound_GetBgmOptGainForTest() < 0.30f);
    CL_Bgm_SetDuckMode(1);
    assert(CL_Sound_GetBgmOptGainForTest() > 0.98f);

    // SE PLAY MAX updates all 5 channel counts cleanly
    for (int ch : {1, 4, 8, 16, 32}) {
      assert(CL_Sound_SetMaxChannels00405e40(ch) == 1U);
      assert(CL_Sound_GetMaxChannelsForTest() == ch);
    }

    // 6. GAME DEFAULT, MOVIE CAPTION 2->1->2 round-trip, GRAPHIC CharacterQuality, TRAINER help clear
    {
      uint8_t opt_st[0x40]{};
      *reinterpret_cast<uint16_t*>(opt_st + 0x12) = 2U;
      *reinterpret_cast<uint16_t*>(opt_st + 0x14) = 6U; // DEFAULT on GAME page
      cfg8[0x10] = 1U; cfg8[0x11] = 2U; cfg8[0x12] = 0U; cfg8[0x13] = 1U; cfg8[0x14] = 0U; cfg8[0x15] = 1U;
      cl_globals::g_PadBtnRepeatArr[0] = 0U;
      cl_globals::g_PadBtnTrigArr[0] = 0x880U; // Confirm
      CL_Option_TickGamePage0041db80(opt_st);
      assert(cfg8[0x10] == 0U && cfg8[0x11] == 0U && cfg8[0x12] == 1U &&
             cfg8[0x13] == 0U && cfg8[0x14] == 1U && cfg8[0x15] == 0U);

      // MOVIE CAPTION page: OFF stored as 2 -> becomes 1 on enter -> returns to 2 on exit
      memset(opt_st, 0, sizeof(opt_st));
      cfg8[0x18] = 2U;
      cl_globals::g_PadBtnTrigArr[0] = 0U;
      CL_Option_TickCaptionPage0041f910(opt_st);
      assert(cfg8[0x18] == 1U);
      *reinterpret_cast<uint16_t*>(opt_st + 0x12) = 3U; // Exiting
      CL_Option_TickCaptionPage0041f910(opt_st);
      assert(cfg8[0x18] == 2U);

      // GRAPHIC CharacterQuality (cfg[0x26] = 0 LOW vs 2 HIGH) drives g_StageEnvAlphaMode
      const uintptr_t saved_subfw = cl_globals::g_SubFrameworkMgr;
      cl_globals::g_SubFrameworkMgr = 0U;
      cfg8[0x26] = 0U;
      CL_Display_ApplyRenderOpts00405b10();
      assert(cl_globals::g_StageEnvAlphaMode == 0U);
      cfg8[0x26] = 2U;
      CL_Display_ApplyRenderOpts00405b10();
      assert(cl_globals::g_StageEnvAlphaMode == 2U);
      cl_globals::g_SubFrameworkMgr = saved_subfw;

      // TRAINER item (key == 7) clears g_MsgCurId to -1 instead of showing stale previous help text
      cl_globals::g_MsgCurId = 994;
      uint32_t tr_items[2] = { 7U, cl_decomp::cl_ptr32_encode("TRAINER") };
      int32_t tr_hdr[4] = { static_cast<int32_t>(cl_decomp::cl_ptr32_encode(tr_items)), 1, 0x80, 1 };
      CL_Option_DrawMainPage0041fb90(opt_st, tr_hdr, 0, 1);
      assert(cl_globals::g_MsgCurId == -1);
    }

    // Restore globals cleanly
    memcpy(cl_globals::g_GameConfig, saved_cfg, sizeof(saved_cfg));
    cl_globals::g_InputManager = saved_inp;
    cl_globals::g_SoundEnabled = saved_snd_en;
    cl_globals::g_Unk0068242c = saved_duck;
    cl_globals::g_BgmSavedVol_005ce8bc = saved_bgm_sv;
    cl_globals::g_SeSavedVol_005ce8b8 = saved_se_sv;
    cl_globals::g_LanguageId = saved_lang;
    cl_globals::g_MovieCaptionPtr_006324f8 = saved_cap_ptr;
    cl_globals::g_Unk006324f4 = saved_cap_cnt;
    cl_globals::g_Unk005a5f50 = saved_cap_idx;
    cl_globals::g_StageEnvAlphaMode = saved_env_mode;
    cl_globals::g_MsgCurId = saved_msg_id;
    cl_globals::g_D3DDeviceGlobal = saved_dev_r16;
    cl_globals::g_RenderCmdPtr = saved_cmd_r16;
    cl_globals::g_PadBtnRepeatArr[0] = 0U;
    cl_globals::g_PadBtnTrigArr[0] = 0U;
    printf("[test] R16 (Settings menu full audit: GAME, MOVIE captions, CONTROL presets/remap, SOUND vol/mute/duck/maxch/ADPCM, GRAPHIC, TRAINER) OK!\n");
  }

  // R17: Stage 2 Guilt Assist Attack lockup + all-Legion species PC-fidelity regressions
  {
    uint8_t* msd = reinterpret_cast<uint8_t*>(cl_globals::g_MenuSlotData);
    uint8_t* mc = reinterpret_cast<uint8_t*>(cl_globals::g_MissionConfigWork);
    uint8_t* pw = reinterpret_cast<uint8_t*>(cl_globals::g_PlayerWorkVars);
    uint8_t* p0 = reinterpret_cast<uint8_t*>(cl_globals::g_Player0Buf);
    const uint8_t saved_8d = msd[0x00ad2e8dU - 0x00ad2a38U];
    const uint8_t saved_9c = msd[0x00ad2e9cU - 0x00ad2a38U];
    const uint32_t saved_head = *reinterpret_cast<const uint32_t*>(msd + (0x00ad6160U - 0x00ad2a38U));
    const uint32_t saved_pw44 = *reinterpret_cast<const uint32_t*>(pw + 0x44U);
    uint8_t saved_mc38[0x38]{};
    memcpy(saved_mc38, mc, sizeof(saved_mc38));

    // (1) CL_Legion_GuiltSp1_004586b0: case 5 fade -> case 6 MUST free actor & clear 0x00ad2e8d lock bit
    {
      alignas(16) uint8_t act[0x2000]{};
      const uint32_t h = CL_Handle_Alloc(act);
      *reinterpret_cast<uint32_t*>(act + 0x00U) = h;
      act[0x21U] = 1U; // unit idx 1 -> bit 0x02 in 0x00ad2e8d
      act[0x1daU] = 5U; // fadeout state
      *reinterpret_cast<int16_t*>(act + 0x1e2U) = 4;
      *reinterpret_cast<int16_t*>(act + 0x1deU) = 6;
      msd[0x00ad2e8dU - 0x00ad2a38U] = 0x02U;

      // Tick 1: alpha drops below 1 -> sets alpha=1, vis=2, act[0x1da]=6
      CL_Legion_GuiltSp1_004586b0(act);
      assert(act[0x1daU] == 6U);
      assert(act[0x1e10U] == 2U);
      assert(act[0x900U] == 1U);
      assert(msd[0x00ad2e8dU - 0x00ad2a38U] == 0x02U);

      // Tick 2: case 6 (default -> 0x4589a4) MUST free actor & clear lock_8d bit!
      CL_Legion_GuiltSp1_004586b0(act);
      assert(msd[0x00ad2e8dU - 0x00ad2a38U] == 0x00U);
      assert(CL_Handle_Resolve(h) == nullptr);
    }

    // (2) CL_Legion_GuiltSp7_00459310: facing vector (act - tgt) faces target ahead along -Z (yaw ~ 0, not +-pi)
    {
      alignas(16) uint8_t act[0x2000]{};
      alignas(16) uint8_t tgt[0x2000]{};
      const uint32_t th = CL_Handle_Alloc(tgt);
      *reinterpret_cast<uint32_t*>(tgt + 0x00U) = th;
      *reinterpret_cast<uint32_t*>(act + 0x284U) = th;
      *reinterpret_cast<int16_t*>(act + 0x6a8U) = 5;
      *reinterpret_cast<float*>(act + 0x750U) = 0.0f;
      *reinterpret_cast<float*>(act + 0x758U) = 0.0f;
      *reinterpret_cast<float*>(tgt + 0x750U) = 0.0f;
      *reinterpret_cast<float*>(tgt + 0x758U) = -20.0f; // directly in front (-Z = yaw 0)
      *reinterpret_cast<float*>(act + 0x744U) = 1.5f;
      act[0x1df6U] = 1U; // skip fall check
      CL_Legion_GuiltSp7_00459310(act);
      const float new_yaw = *reinterpret_cast<const float*>(act + 0x744U);
      assert(fabsf(new_yaw) < 0.01f);
      CL_Handle_Free(th);
    }

    // (3) CL_Legion_HatredSpDisp0045dfa0: 12-entry table maps sp=1 -> HatredSp0 (sets lock_8d & fade step 0x1de=0xc)
    {
      alignas(16) uint8_t act[0x2000]{};
      act[0x21U] = 0U;
      act[0x1df9U] = 1U;
      act[0x1daU] = 0U;
      msd[0x00ad2e8dU - 0x00ad2a38U] = 0U;
      CL_Legion_HatredSpDisp0045dfa0(act);
      assert(act[0x1daU] == 1U);
      assert(*reinterpret_cast<const int16_t*>(act + 0x1deU) == 0xc);
      assert(msd[0x00ad2e8dU - 0x00ad2a38U] == 0x01U);
    }

    // (4) CL_Legion_FlawedSp1_00460590: case 2 transitions to case 3 (barrier active), then case 3 -> case 4 when timer <= 20
    {
      alignas(16) uint8_t act[0x2000]{};
      act[0x21U] = 0U;
      act[0x1daU] = 2U;
      *reinterpret_cast<int16_t*>(act + 0x1e2U) = 4;
      *reinterpret_cast<int16_t*>(act + 0x1deU) = 6;
      *reinterpret_cast<uint32_t*>(pw + 0x44U) = 100U;
      CL_Legion_FlawedSp1_00460590(act);
      assert(act[0x1daU] == 3U); // must enter barrier-active case 3, NOT premature case 5
      *reinterpret_cast<uint32_t*>(pw + 0x44U) = 10U;
      *reinterpret_cast<uint16_t*>(act + 0x6a6U) = 60U;
      CL_Legion_FlawedSp1_00460590(act);
      assert(act[0x1daU] == 4U);
    }

    // (5) CL_Legion_BlasphemySp2_00461c10: case 13 returns to idle (state 0)
    {
      alignas(16) uint8_t act[0x2000]{};
      act[0x1df7U] = 0x10U;
      act[0x1daU] = 13U;
      CL_Legion_BlasphemySp2_00461c10(act);
      assert(act[0x1df7U] == 0U);
    }

    // (6) CL_Player_SubstateTickDispatch: must NOT spuriously decrement 0x00ad2e9c
    {
      msd[0x00ad2e9cU - 0x00ad2a38U] = 7U;
      const uint8_t saved_p0_f9 = p0[0x1df9U];
      p0[0x1df9U] = 0xffU; // out-of-range substate -> safe no-op
      CL_Player_SubstateTickDispatch(p0);
      assert(msd[0x00ad2e9cU - 0x00ad2a38U] == 7U);
      p0[0x1df9U] = saved_p0_f9;
    }

    // (7) Thanatos CL_Legion_FollowTick (0x00457b80, all 4 forms 0x27..0x2a):
    // case 4 with frame != 25 MUST fall through into case 5 -> case 6 -> case 7 freeing actor & clearing 0x00ad2e8d!
    {
      alignas(16) uint8_t act[0x2000]{};
      const uint32_t h = CL_Handle_Alloc(act);
      *reinterpret_cast<uint32_t*>(act + 0x00U) = h;
      act[0x21U] = 0U;
      act[0x1daU] = 4U;
      *reinterpret_cast<int16_t*>(act + 0x6a8U) = 3; // != 25 (would hang forever before fix!)
      msd[0x00ad2e8dU - 0x00ad2a38U] = 0x01U;
      CL_Legion_FollowTick(act);
      assert(act[0x1daU] == 6U); // fell through case 4 -> case 5 -> armed fadeout case 6
      for (int i = 0; i < 40 && msd[0x00ad2e8dU - 0x00ad2a38U] != 0U; ++i) {
        CL_Legion_FollowTick(act);
      }
      assert(msd[0x00ad2e8dU - 0x00ad2a38U] == 0x00U);
      assert(CL_Handle_Resolve(h) == nullptr);
    }

    // (8) Malice CL_Legion_MaliceSp8_0045f9d0: case 3 with tgt==nullptr (target died mid-windup) MUST advance to case 4
    {
      alignas(16) uint8_t act[0x2000]{};
      act[0x1df6U] = 1U; // skip fall check
      act[0x1daU] = 3U;
      *reinterpret_cast<uint32_t*>(act + 0x284U) = 0U; // dead/cleared target
      *reinterpret_cast<int16_t*>(act + 0x1dcU) = 1;
      *reinterpret_cast<float*>(act + 0x744U) = 0.25f;
      *reinterpret_cast<float*>(act + 0x1dd8U) = 0.1f;
      msd[0x00ad2e9bU - 0x00ad2a38U] = 1U; // skip Unk0047e450
      CL_Legion_MaliceSp8_0045f9d0(act);
      assert(act[0x1daU] == 4U);
      assert(fabsf(*reinterpret_cast<const float*>(act + 0x744U) - 0.35f) < 0.01f);
      assert(fabsf(*reinterpret_cast<const float*>(act + 0x1dd4U) - 0.35f) < 0.01f);
    }

    // (9) Blasphemy/Bomb CL_Legion_ClawSp1_00463610: rising bomb hitting raised ledge (floor_y < start_y - 96) detonates (case 4)
    {
      alignas(16) uint8_t act[0x2000]{};
      const int16_t saved_p0_1e94 = *reinterpret_cast<const int16_t*>(p0 + 0x1e94U);
      *reinterpret_cast<int16_t*>(p0 + 0x1e94U) = 2; // kicked state
      act[0x1daU] = 3U;
      act[0x18eU] = 0U;
      *reinterpret_cast<uint16_t*>(act + 0x1e02U) = 0U;
      *reinterpret_cast<float*>(act + 0x1f8U) = -2.0f; // rising
      *reinterpret_cast<float*>(act + 0x268U) = 0.0f;  // start_y
      *reinterpret_cast<float*>(act + 0x240U) = -120.0f; // raised ledge (< start_y - 96)
      *reinterpret_cast<float*>(act + 0x754U) = -50.0f;
      CL_Legion_ClawSp1_00463610(act);
      assert(act[0x1daU] == 4U); // detonates immediately!
      *reinterpret_cast<int16_t*>(p0 + 0x1e94U) = saved_p0_1e94;
    }

    // (10) Hatred Assist high-mass descriptor 0x005c8a18 & Blasphemy phase descriptor 0x005c8ee8 registered
    {
      const uint32_t* d21 = static_cast<const uint32_t*>(CL_Enemy_GetRelocatedDescByVa(0x005c8a18U));
      const uint32_t* d26 = static_cast<const uint32_t*>(CL_Enemy_GetRelocatedDescByVa(0x005c8ee8U));
      assert(d21 != nullptr && d21[31] == 0x460ca000U); // 9000.0f mass
      assert(d26 != nullptr && d26[31] == 0x460ca000U && d26[40] == 8U);
    }

    // Restore globals
    msd[0x00ad2e8dU - 0x00ad2a38U] = saved_8d;
    msd[0x00ad2e9cU - 0x00ad2a38U] = saved_9c;
    *reinterpret_cast<uint32_t*>(msd + (0x00ad6160U - 0x00ad2a38U)) = saved_head;
    *reinterpret_cast<uint32_t*>(pw + 0x44U) = saved_pw44;
    memcpy(mc, saved_mc38, sizeof(saved_mc38));
    printf("[test] R17 (Guilt Sp1 case6, GuiltSp7 facing, HatredSpDisp[12]/0x5c8a18, MaliceSp8 dead-tgt, FlawedSp1 barrier, BlasphemySp2 case13, ClawSp1 cliff-detonate, Thanatos FollowTick case4) OK!\n");
  }

  test_ch2_regressions();
#ifdef CL_HAS_AGY_FIDELITY
  test_agy_fidelity();
#endif
  test_bombfx_vertices();
  printf("All decomp host tests PASSED!\n");
  for (MockD3DTex* p : g_strict_mock_tex_pool) delete p;
  g_strict_mock_tex_pool.clear();
  return 0;
}
