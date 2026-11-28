// =============================================================================
// Chaos Legion Decompilation - Legion Summon, Squadron & AI System (M3 Step 5)
// Addresses covered:
//   0x0047d950 CL_Player_SquadReset
//   0x0047da30 CL_Player_GetSquadState
//   0x0047e7d0 CL_Player_SetGuardWait
//   0x0047dd00 CL_Squad_TeleportNextToPlayer
//   0x0047f6d0 CL_Player_CheckLegionSp
//   0x0047f820 CL_Player_CooldownClear
//   0x0047f8c0 CL_Player_LegionTick
//   0x004530d0 CL_Player_TrySpecialAttack
//   0x00453160 CL_Player_AssistAndLegionDispatch
//   0x00453270 CL_Player_TryAssistBtn
//   0x00453510 CL_Player_TryAssistSummon
//   0x0044fa70 CL_Player_SubstateSummon
//   0x00450cf0 CL_Player_AssistThanatos
//   0x00450dd0 CL_Player_SubstateAssist
//   0x00451010 CL_Player_SubstateForce
//   0x00451290 CL_Player_SubstateRecall
//   0x004578b0 CL_Thanatos_TeamSubSet
//   0x00457970 CL_Thanatos_TeamRegister
//   0x00457b80 CL_Legion_FollowTick
//   0x00458620 CL_Legion_GuiltDispatcher
//   0x004597d0 CL_Legion_GuiltTick
//   0x00464650 CL_Thanatos_SpawnIdle
//   0x00465310 CL_Thanatos_TickMain
//   0x00466680 CL_Thanatos_StrikeAttack
//   0x004667d0 CL_Thanatos_AdultDispatch
//   0x004674f0 CL_Thanatos_UltDispatch
//   0x00467570 CL_Legion_RecallFadeTick
//   0x004806d0 CL_Squad_FormationAdvance
//   0x00506f80 CL_Squad_AttachActor
//   0x005072e0 CL_Legion_SquadTick
//   0x00508f50 CL_Squad_Summon
//   0x00509550 CL_Squad_Recall
// =============================================================================

#include <cmath>
#include <cstdint>
#include <cstring>

#include "cl_types.h"
#include "cl_globals.h"

using namespace cl_decomp;

#ifndef CL_CDECL
#if defined(_WIN32) || defined(__MINGW32__)
#define CL_CDECL __attribute__((cdecl))
#else
#define CL_CDECL
#endif
#endif

extern "C" {
void*    CL_CDECL CL_Handle_Resolve(uint32_t handle);
uint32_t CL_CDECL CL_Cpc_LoadSlot(int16_t slot_id);
void     CL_CDECL CL_Cpc_SetMotionClip(void* actor_obj, uint32_t clip_id);
void     CL_CDECL CL_Cpc_SetMotionClipBlend(void* actor_obj, uint32_t clip_id, uint32_t blend);
uint64_t CL_CDECL CL_Stage_EvalFloor(float* out_plane, const float* pos);
int32_t  CL_CDECL CL_Stage_CheckWall(float* out_pos, const float* pos_orig, const float* pos_target, const float* wall_params);
void     CL_CDECL CL_Stage_BindActorSlot(uint8_t* actor, const float* pos4);
void     CL_CDECL CL_Stage_UnbindActorSlot(uint8_t* actor);
void     CL_CDECL CL_Actor_SetState(void* actor_obj, uint8_t new_state);
void*    CL_CDECL CL_Enemy_Spawn(void* spawner, int32_t team, const void* ent16);
void     CL_CDECL CL_Enemy_FreeAndDrop(void* actor);
void     CL_CDECL CL_Enemy_TickMain(void* actor);
void     CL_CDECL CL_Enemy_TickCore_004779e0(void* actor);
void     CL_CDECL CL_Cpc_EnableLayer(void* skel_block, uint32_t layer);
uint32_t CL_CDECL CL_Cpc_DisableLayer(void* skel_block, uint32_t layer);
void     CL_CDECL CL_Enemy_State1_TurnInit_B(void* actor);
void     CL_CDECL CL_Enemy_State1_TurnTick_B(void* actor);
void     CL_CDECL CL_Enemy_State2_WalkInit(void* actor);
void     CL_CDECL CL_Enemy_State2_WalkTick(void* actor);
void     CL_CDECL CL_Enemy_State3_RunInit_B(void* actor);
void     CL_CDECL CL_Enemy_State3_RunTick(void* actor);
void     CL_CDECL CL_Enemy_State4_JumpInit(void* actor);
void     CL_CDECL CL_Enemy_State5_LandInit(void* actor);
void     CL_CDECL CL_Enemy_State7_Init(void* actor);
void     CL_CDECL CL_Enemy_State8_Init(void* actor);
void     CL_CDECL CL_Enemy_State9_FallInit(void* actor);
void     CL_CDECL CL_Enemy_State10_DownInit(void* actor);
void     CL_CDECL CL_Enemy_State10_DownTick(void* actor);
void     CL_CDECL CL_Enemy_State11_DownInit(void* actor);
void     CL_CDECL CL_Enemy_State16_SpInit(void* actor);
void     CL_CDECL CL_Enemy_State16_SpTick(void* actor);
void     CL_CDECL CL_Enemy_DispatchState0045ff10(void* actor_v);
void     CL_CDECL CL_Legion_DispatchSpecialSubstate(void* actor);
void     CL_CDECL CL_Enemy_StartIdleMotion00458620(void* actor);
void     CL_CDECL CL_Legion_UpdateType1(void* actor);
void     CL_CDECL CL_Hud_InitSlot3Preset1(void);
void     CL_CDECL CL_NoOpLog(void);
void     CL_CDECL CL_Boss_DeathState00457800(void* actor);
void     CL_CDECL CL_Legion_Sp0_IdleWatchThunk00466860(void* actor);
void     CL_CDECL CL_Legion_DispatchState00465d20(void* actor);
void     CL_CDECL CL_Legion_DispatchState004667d0(void* actor);
void     CL_CDECL CL_Legion_DispatchState004674f0(void* actor);
void     CL_CDECL CL_Spawner_UnlinkEnemy(void* actor);
void*    CL_CDECL CL_WaveSpawner_Alloc(void);
uint32_t CL_CDECL CL_WaveSpawner_RecordWaypoint(float min_dist_sq);
void*    CL_CDECL CL_Combat_FindTargetInCone(
    void* actor, float min_dist, float max_dist, float half_fov, int32_t check_above);
uint32_t CL_CDECL CL_Combat_ApplyDamageHit(void* target, void* attacker, const uint8_t* hit_info);
uint32_t CL_CDECL CL_Rand16(void);
void     CL_CDECL CL_Fx_CreateSoulCrest(void* actor_obj);
void     CL_CDECL CL_Fx_SpawnShockwave(const float* pos4);
void     CL_CDECL CL_SoulOrb_Spawn(const float* pos4, const float* dir4, int32_t kind);
uint32_t CL_CDECL CL_Combat_FindTargetInRangeIfTileValid(uint8_t* act, float min_range, float max_range, float half_fov);
void     CL_CDECL CL_Squad_AssignFormationSlots(const uint32_t* unit_ptrs, int32_t unit_count, const void* slot_positions, int32_t slot_count);
float    CL_CDECL CL_Math_Fabs(float x);
void     CL_CDECL CL_Sound_PlayActorCatSe(uint32_t cat, int32_t idx, const float* pos, void* actor_obj);
void     CL_CDECL CL_Sound_PlayActorBoneSe(uint32_t se_id, void* actor_obj, int32_t bone_idx, uint32_t flags_arg);
void     CL_CDECL CL_Sound_EnterPauseAudio(int32_t pause_flag);
uint32_t CL_CDECL CL_Pad_SetVibration(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e);
void     CL_CDECL CL_Overlay_SetFadeWords(uint32_t frames);
void     CL_CDECL CL_Gcs_QueueBanner(uint32_t msg_id);
void     CL_CDECL CL_Vec4_SubProxy(float* out, const float* a, const float* b);
void     CL_CDECL CL_Vec4_AddProxy(float* out, const float* a, const float* b);
void     CL_CDECL CL_Vec4_ScaleProxy(float* out, const float* v, float scale);
void     CL_CDECL CL_Vec4_FromYawXZ(float* out4, float yaw);
void     CL_CDECL CL_Vec4_Abs(float* out, const float* in);
float    CL_CDECL CL_Vec3_DotRaw(const float* a, const float* b);
float    CL_CDECL CL_Vec3_LengthProxy(const float* v);
float    CL_CDECL CL_Vec3_Atan2XZ(const float* v);
float    CL_CDECL CL_Vec3_SetLen(float* out4, const float* in4, float len);
void     CL_CDECL CL_Mat4_Copy(void* dst, const void* src);
void     CL_CDECL CL_TempMat_Identity(void);
void     CL_CDECL CL_TempMat_MulRotY(float angle);
void     CL_CDECL CL_TempMat_AddTranslation(const float* pos3);
void     CL_CDECL CL_TempMat_TransformVec4W(void* out4, const void* in4);
void     CL_CDECL CL_TempMat_Load(const float* mat);
void     CL_CDECL CL_TempMat_TransformVec3Mat(float* out4, const float* in3);
void     CL_CDECL CL_Color_UnpackSignedBytesToVec4(float* out4, uint32_t rgba);
uint32_t CL_CDECL CL_Cpc_StepMotionTime(void* actor_obj, uint8_t layer, float delta, int8_t mode);
void     CL_CDECL CL_Fx_SpawnLegionAura(uint32_t* actor_ptr);
void*    CL_CDECL CL_Fx_SpawnAssistFx(uint32_t* actor_ptr);
uint32_t CL_CDECL CL_Fx_SpawnThanatosLaser(uint32_t* owner_ptr, uint32_t p2, float p3, float p4, float p5, float p6, int32_t p7, int32_t p8);
void     CL_CDECL CL_Game_SetTimeSlow(int32_t dur);
void     CL_CDECL CL_Game_ClearTimeSlow(void);
void     CL_CDECL CL_Player_ZeroVel(void* actor_obj);
void     CL_CDECL CL_Player_ResetComboState(void* actor_obj);
void     CL_CDECL CL_Actor_ResetSubphaseFrame(void* actor_obj, int32_t frame);
uint32_t CL_CDECL CL_Player_CheckFall(void* actor_obj);
void     CL_CDECL CL_Legion_StepMoveToGoal(uint8_t* act, float accel, float max_spd, float damp);
void     CL_CDECL CL_Legion_SteerYaw(uint8_t* act, int32_t mode);
uint32_t CL_CDECL CL_Legion_CheckFollowTrigger(uint8_t* act);
uint32_t CL_CDECL CL_Legion_CheckTeleportToPlayer(uint8_t* act);
uint32_t CL_CDECL CL_Enemy_IsSpecialAerialType(const uint8_t* act);
uint32_t CL_CDECL CL_Thanatos_GetWorkPtrSlot(int32_t idx);
void     CL_CDECL CL_Thanatos_SetModeByte(uint8_t val);
void     CL_CDECL CL_Squad_ResetSlots(uint8_t legion_id);
void     CL_CDECL CL_Squad_TickVoiceTaunt(void* act, int32_t reset);
void     CL_CDECL CL_Squad_SetUnitCooldownAndClearTarget(uint8_t* unit);
void     CL_CDECL CL_Stage_MarkEnemySoundBank(uint32_t slot_id);
void     CL_CDECL CL_Squad_RegisterUnit(const uint32_t* unit_p);
int32_t  CL_CDECL CL_Combat_ScanNeighborsInGrid(void* act_p, float min_dist, float max_dist, float max_angle);
uint32_t CL_CDECL CL_Squad_AutoSelectTarget(uint8_t* unit);
void     CL_CDECL CL_Squad_SyncMotionClipMode(uint8_t* act);
void     CL_CDECL CL_NoOp_00405ba0(void);
void     CL_CDECL CL_Enemy_State1_TurnWalkInit(void* actor);
void     CL_CDECL CL_Enemy_State1_TurnTick(void* actor);
void     CL_CDECL CL_Enemy_State4_JumpInit(void* actor);
void     CL_CDECL CL_Enemy_State4_JumpTick(void* actor);
void     CL_CDECL CL_Enemy_State5_LandInit(void* actor);
void     CL_CDECL CL_Enemy_State5_LandTick(void* actor);
void     CL_CDECL CL_Enemy_State7_Init(void* actor);
void     CL_CDECL CL_Enemy_State8_Init(void* actor);
void     CL_CDECL CL_Enemy_State8_Tick(void* actor);
void     CL_CDECL CL_Enemy_State9_FallInit(void* actor);
void     CL_CDECL CL_Enemy_State9_FallTick(void* actor);
void     CL_CDECL CL_Enemy_State11_DownInit(void* actor);
void     CL_CDECL CL_Enemy_State11_DownTick(void* actor);
void     CL_CDECL CL_Enemy_State17_HitInit(void* actor);
void     CL_CDECL CL_Enemy_State17_HitTick(void* actor);
void     CL_CDECL CL_Enemy_Hit0_Init(void* actor);
void     CL_CDECL CL_Enemy_Hit0_Tick(void* actor);
void     CL_CDECL CL_Enemy_Hit1_Init(void* actor);
void     CL_CDECL CL_Enemy_Hit1_Tick(void* actor);
void     CL_CDECL CL_Enemy_Hit2_Init(void* actor);
void     CL_CDECL CL_Enemy_Hit2_Tick(void* actor);
void     CL_CDECL CL_Enemy_Hit3_Init(void* actor);
void     CL_CDECL CL_Enemy_Hit3_Tick(void* actor);
void     CL_CDECL CL_Enemy_Hit4_Init(void* actor);
void     CL_CDECL CL_Enemy_Hit4_Tick(void* actor);
void     CL_CDECL CL_Enemy_Hit5_Init(void* actor);
void     CL_CDECL CL_Enemy_Hit5_Tick(void* actor);
void     CL_CDECL CL_Enemy_Hit6_Init(void* actor);
void     CL_CDECL CL_Enemy_Hit6_Tick(void* actor);
void     CL_CDECL CL_Enemy_Hit7_Init(void* actor);
void     CL_CDECL CL_Enemy_Hit7_Tick(void* actor);
void     CL_CDECL CL_Enemy_Hit8_Init(void* actor);
void     CL_CDECL CL_Enemy_Hit8_Tick(void* actor);
void     CL_CDECL CL_Enemy_Hit9_Init(void* actor);
void     CL_CDECL CL_Enemy_Hit9_Tick(void* actor);
uint32_t CL_CDECL CL_Cpc_DisableLayer(void* skel, uint32_t layer);
void     CL_CDECL CL_Sound_PlaySe(uint32_t se_id, int32_t arg1, int32_t arg2, int32_t arg3);
void     CL_CDECL CL_Actor_ResetMotionFields(void* actor_obj);
void*    CL_CDECL CL_Fx_SpawnAssistCrest(uint32_t* actor_ptr, uint32_t mode);
void     CL_CDECL CL_Fx_SpawnForceCommandWave(void* actor_obj);
void*    CL_CDECL CL_Fx_SpawnSummonRing(void* actor_obj);
uint32_t CL_CDECL CL_Player_CheckAttackTrigger(void* actor_obj);
uint32_t CL_CDECL CL_Player_CheckJumpButton(void* actor_obj);
uint32_t CL_CDECL CL_Player_CheckMoveTransition(void* actor_obj);
void     CL_CDECL CL_Player_SwitchLegionSlotAndSummon(void* actor_obj, uint32_t mode);
void     CL_CDECL CL_Squad_SetFormationBounds(uint32_t unused, int16_t a, int16_t b, int16_t c, int16_t d);
}

namespace {

// helper: convert radians yaw to 8-bit entity spawn angle (x87 __ftol)
inline uint8_t yaw_rad_to_u8(float yaw) {
  return static_cast<uint8_t>(static_cast<int8_t>(static_cast<int32_t>(yaw * 40.7436637878418f)));
}

constexpr float kPi    = 3.1415927410125732f;
constexpr float kTwoPi = 6.2831854820251465f;

// helper: global byte accessor in g_MenuSlotData
inline uint8_t* menu_slot_u8(uint32_t va) {
  return reinterpret_cast<uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_MenuSlotData, 0x00ad2a38)) +
         (va - 0x00ad2a38U);
}

// helper: global byte accessor in g_PlayerWorkVars
inline uint8_t* pwork_u8(uint32_t va) {
  return CL_GLOBAL_PTR(uint8_t, g_PlayerWorkVars, 0x00681320) + (va - 0x00681320U);
}

// helper: mission config byte accessor
inline uint8_t* mc_u8(void) {
  return reinterpret_cast<uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_MissionConfigWork, 0x00ad9b30));
}

// helper: player 0 actor buffer accessor
inline uint8_t* p0_u8(void) {
  return reinterpret_cast<uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_Player0Buf, 0x00ad9f28));
}

// helper: unaligned uint32 read
inline uint32_t rd_u32(const void* p, size_t off) {
  uint32_t v = 0U;
  std::memcpy(&v, static_cast<const uint8_t*>(p) + off, 4U);
  return v;
}
// helper: unaligned uint16 read
inline uint16_t rd_u16(const void* p, size_t off) {
  uint16_t v = 0U;
  std::memcpy(&v, static_cast<const uint8_t*>(p) + off, 2U);
  return v;
}
// helper: unaligned int16 read
inline int16_t rd_i16(const void* p, size_t off) {
  int16_t v = 0;
  std::memcpy(&v, static_cast<const uint8_t*>(p) + off, 2U);
  return v;
}
// helper: unaligned float read
inline float rd_f32(const void* p, size_t off) {
  float v = 0.0f;
  std::memcpy(&v, static_cast<const uint8_t*>(p) + off, 4U);
  return v;
}
// helper: unaligned uint32 write
inline void wr_u32(void* p, size_t off, uint32_t v) {
  std::memcpy(static_cast<uint8_t*>(p) + off, &v, 4U);
}
// helper: unaligned uint16 write
inline void wr_u16(void* p, size_t off, uint16_t v) {
  std::memcpy(static_cast<uint8_t*>(p) + off, &v, 2U);
}
// helper: unaligned int16 write
inline void wr_i16(void* p, size_t off, int16_t v) {
  std::memcpy(static_cast<uint8_t*>(p) + off, &v, 2U);
}
// helper: unaligned float write
inline void wr_f32(void* p, size_t off, float v) {
  std::memcpy(static_cast<uint8_t*>(p) + off, &v, 4U);
}

// helper: configured button bitmask lookup
inline uint16_t cfg_btn_mask(uint32_t byte_off) {
  const uint8_t* cfg = reinterpret_cast<const uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_GameConfig, 0x00ad0410));
  return rd_u16(cfg, byte_off);
}

// helper: wrap angle into [-pi, pi]
inline float wrap_pi_local(float a) {
  while (a > kPi)  a -= kTwoPi;
  while (a < -kPi) a += kTwoPi;
  return a;
}

// ---------------------------------------------------------------------------
// Authentic lookup tables from ChaosLegion.exe
// ---------------------------------------------------------------------------
// 0x005c76e0 (uint16_t[8] guard/regen wait frames after recall/burst)
static const int16_t kGuardRegenWaitTbl[8] = {
  100, 120, -17824, 71, -16992, 71, -16608, 71
};

// 0x00603738: Legion type (0..7, plus Thanatos stages 7..10) -> CPC model slot (0x20..0x2a = Y000..Y010)
static const uint16_t kLegionCpcSlotTbl[12] = {
  32U, 33U, 34U, 35U, 36U, 37U, 38U, 39U, 40U, 41U, 42U, 0U
};

// 0x005c4590..0x005c463c: Legion target scan range / max dY / default mode / attack cooldown
static const float kLegionScan_005c4590[11][4] = {
  {  64.0f, 32.0f,  8.0f, 60.0f },
  {  64.0f, 32.0f, 10.0f, 90.0f },
  { 128.0f, 64.0f,  8.0f, 30.0f },
  {  48.0f, 32.0f,  8.0f, 60.0f },
  {  64.0f, 32.0f,  8.0f, 60.0f },
  {  64.0f, 32.0f,  8.0f, 60.0f },
  {  64.0f, 48.0f,  8.0f, 60.0f },
  {  64.0f, 96.0f,  8.0f, 40.0f },
  {  64.0f, 96.0f,  8.0f, 60.0f },
  {  80.0f, 96.0f,  8.0f, 90.0f },
  {  96.0f, 96.0f,  8.0f, 40.0f },
};

// Authentic formation vector pool 0x00598cc0..0x005999af (207 vec4s) + descriptor table 0x005999b0 (64 entries)
static const float kFormationVecs_00598cc0[207][4] = {
  {0.0f, 0.0f, 0.0f, 1.0f},   {0.0f, 0.0f, -5.0f, 1.0f},   {0.0f, 0.0f, -10.0f, 1.0f},   {0.0f, 0.0f, -5.0f, 1.0f},
  {0.0f, 0.0f, -10.0f, 1.0f},   {0.0f, 0.0f, -5.0f, 1.0f},   {0.0f, 0.0f, -10.0f, 1.0f},   {0.0f, 0.0f, -5.0f, 1.0f},
  {0.0f, 0.0f, -10.0f, 1.0f},   {0.0f, 0.0f, 0.0f, 16384.0f},   {0.0f, 0.0f, 0.0f, 0.0f},   {-14.0f, 0.0f, -10.0f, 1.0f},
  {14.0f, 0.0f, -10.0f, 1.0f},   {0.0f, 0.0f, 14.0f, 1.0f},   {-16.0f, 0.0f, -20.0f, 1.0f},   {0.0f, 0.0f, -20.0f, 1.0f},
  {16.0f, 0.0f, -20.0f, 1.0f},   {-14.0f, 0.0f, -10.0f, 1.0f},   {14.0f, 0.0f, -10.0f, 1.0f},   {-14.0f, 0.0f, 14.0f, 1.0f},
  {14.0f, 0.0f, 14.0f, 1.0f},   {-30.0f, 0.0f, -20.0f, 1.0f},   {-10.0f, 0.0f, -20.0f, 1.0f},   {10.0f, 0.0f, -20.0f, 1.0f},
  {30.0f, 0.0f, -20.0f, 1.0f},   {2.433593e-07f, 0.0f, -20.0f, 1.0f},   {19.02113f, 0.0f, -6.1803398f, 1.0f},   {11.755705f, 0.0f, 16.18034f, 1.0f},
  {-11.755705f, 0.0f, 16.18034f, 1.0f},   {-19.02113f, 0.0f, -6.1803393f, 1.0f},   {-16.0f, 0.0f, -30.0f, 1.0f},   {0.0f, 0.0f, -30.0f, 1.0f},
  {16.0f, 0.0f, -30.0f, 1.0f},   {-8.0f, 0.0f, -15.0f, 1.0f},   {8.0f, 0.0f, -15.0f, 1.0f},   {20.0f, 0.0f, 0.0f, 1.0f},
  {10.0f, 0.0f, 17.320507f, 1.0f},   {-10.0f, 0.0f, 17.320509f, 1.0f},   {-20.0f, 0.0f, 4.8671859e-07f, 1.0f},   {-10.000001f, 0.0f, -17.320507f, 1.0f},
  {9.999999f, 0.0f, -17.320509f, 1.0f},   {-28.0f, 0.0f, -24.0f, 1.0f},   {28.0f, 0.0f, -24.0f, 1.0f},   {-10.0f, 0.0f, -20.0f, 1.0f},
  {10.0f, 0.0f, -20.0f, 1.0f},   {-18.0f, 0.0f, -10.0f, 1.0f},   {18.0f, 0.0f, -10.0f, 1.0f},   {0.0f, 0.0f, 0.0f, 16384.0f},
  {0.0f, 0.0f, 0.0f, 0.0f},   {0.0f, 0.0f, -8.0f, 1.0f},   {-16.0f, 0.0f, -13.0f, 1.0f},   {16.0f, 0.0f, -13.0f, 1.0f},
  {-10.0f, 0.0f, -15.0f, 1.0f},   {10.0f, 0.0f, -15.0f, 1.0f},   {-14.0f, 0.0f, -10.0f, 1.0f},   {14.0f, 0.0f, -10.0f, 1.0f},
  {0.0f, 0.0f, 14.0f, 1.0f},   {-20.0f, 0.0f, -12.0f, 1.0f},   {0.0f, 0.0f, -12.0f, 1.0f},   {20.0f, 0.0f, -12.0f, 1.0f},
  {-14.0f, 0.0f, -10.0f, 1.0f},   {14.0f, 0.0f, -10.0f, 1.0f},   {-14.0f, 0.0f, 14.0f, 1.0f},   {14.0f, 0.0f, 14.0f, 1.0f},
  {-30.0f, 0.0f, -12.0f, 1.0f},   {-10.0f, 0.0f, -12.0f, 1.0f},   {10.0f, 0.0f, -12.0f, 1.0f},   {30.0f, 0.0f, -12.0f, 1.0f},
  {2.433593e-07f, 0.0f, -20.0f, 1.0f},   {19.02113f, 0.0f, -6.1803398f, 1.0f},   {11.755705f, 0.0f, 16.18034f, 1.0f},   {-11.755705f, 0.0f, 16.18034f, 1.0f},
  {-19.02113f, 0.0f, -6.1803393f, 1.0f},   {-16.0f, 0.0f, -30.0f, 1.0f},   {0.0f, 0.0f, -30.0f, 1.0f},   {16.0f, 0.0f, -30.0f, 1.0f},
  {-8.0f, 0.0f, -15.0f, 1.0f},   {8.0f, 0.0f, -15.0f, 1.0f},   {0.0f, 0.0f, 0.0f, 16384.0f},   {0.0f, 0.0f, 0.0f, 0.0f},
  {0.0f, 0.0f, 18.0f, 1.0f},   {0.0f, 0.0f, 18.0f, 1.0f},   {10.0f, 0.0f, 18.0f, 1.0f},   {-10.0f, 0.0f, 18.0f, 1.0f},
  {10.0f, 0.0f, 18.0f, 1.0f},   {-10.0f, 0.0f, 18.0f, 1.0f},   {-14.0f, 0.0f, -8.0f, 1.0f},   {14.0f, 0.0f, -8.0f, 1.0f},
  {-14.0f, 0.0f, -8.0f, 1.0f},   {0.0f, 0.0f, -16.0f, 1.0f},   {14.0f, 0.0f, -8.0f, 1.0f},   {-10.0f, 0.0f, -16.0f, 1.0f},
  {10.0f, 0.0f, -16.0f, 1.0f},   {-20.0f, 0.0f, -8.0f, 1.0f},   {20.0f, 0.0f, -8.0f, 1.0f},   {-12.0f, 0.0f, -20.0f, 1.0f},
  {12.0f, 0.0f, -20.0f, 1.0f},   {-20.0f, 0.0f, -8.0f, 1.0f},   {20.0f, 0.0f, -8.0f, 1.0f},   {-24.0f, 0.0f, 8.0f, 1.0f},
  {24.0f, 0.0f, 8.0f, 1.0f},   {-32.0f, 0.0f, -128.0f, 1.0f},   {32.0f, 0.0f, -128.0f, 1.0f},   {-32.0f, 0.0f, -128.0f, 1.0f},
  {0.0f, 0.0f, -96.0f, 1.0f},   {32.0f, 0.0f, -128.0f, 1.0f},   {-32.0f, 0.0f, -128.0f, 1.0f},   {32.0f, 0.0f, -128.0f, 1.0f},
  {-32.0f, 0.0f, -80.0f, 1.0f},   {32.0f, 0.0f, -80.0f, 1.0f},   {-32.0f, 0.0f, -128.0f, 1.0f},   {32.0f, 0.0f, -128.0f, 1.0f},
  {-32.0f, 0.0f, -80.0f, 1.0f},   {32.0f, 0.0f, -80.0f, 1.0f},   {-32.0f, 0.0f, -32.0f, 1.0f},   {32.0f, 0.0f, -32.0f, 1.0f},
  {0.0f, 0.0f, 0.0f, 16384.0f},   {0.0f, 0.0f, 0.0f, 0.0f},   {0.0f, -3.0f, 0.0f, 1.0f},   {-8.0f, 0.0f, -20.0f, 1.0f},
  {8.0f, 0.0f, -20.0f, 1.0f},   {-16.0f, 0.0f, -10.0f, 1.0f},   {0.0f, 0.0f, -20.0f, 1.0f},   {16.0f, 0.0f, -10.0f, 1.0f},
  {-24.0f, 0.0f, -10.0f, 1.0f},   {-8.0f, 0.0f, -20.0f, 1.0f},   {8.0f, 0.0f, -20.0f, 1.0f},   {24.0f, 0.0f, -10.0f, 1.0f},
  {-24.0f, 0.0f, -10.0f, 1.0f},   {-8.0f, 0.0f, -20.0f, 1.0f},   {8.0f, 0.0f, -20.0f, 1.0f},   {24.0f, 0.0f, -10.0f, 1.0f},
  {0.0f, 0.0f, 20.0f, 1.0f},   {0.0f, 0.0f, 0.0f, 16384.0f},   {0.0f, 0.0f, 0.0f, 0.0f},   {0.0f, 0.0f, 0.0f, 1.0f},
  {-12.0f, 0.0f, -14.0f, 1.0f},   {0.0f, 0.0f, -14.0f, 1.0f},   {12.0f, 0.0f, -14.0f, 1.0f},   {0.0f, 0.0f, -80.0f, 1.0f},
  {-40.0f, 0.0f, -32.0f, 1.0f},   {40.0f, 0.0f, -32.0f, 1.0f},   {-10.0f, 0.0f, -14.0f, 1.0f},   {10.0f, 0.0f, -14.0f, 1.0f},
  {-20.0f, 0.0f, -22.0f, 1.0f},   {20.0f, 0.0f, -22.0f, 1.0f},   {-40.0f, 0.0f, -80.0f, 1.0f},   {40.0f, 0.0f, -80.0f, 1.0f},
  {-40.0f, 0.0f, -40.0f, 1.0f},   {40.0f, 0.0f, -40.0f, 1.0f},   {-10.0f, 0.0f, -14.0f, 1.0f},   {10.0f, 0.0f, -14.0f, 1.0f},
  {-20.0f, 0.0f, -22.0f, 1.0f},   {20.0f, 0.0f, -22.0f, 1.0f},   {0.0f, 0.0f, -28.0f, 1.0f},   {4.8671859e-07f, 0.0f, -88.0f, 1.0f},
  {38.042259f, 0.0f, -60.36068f, 1.0f},   {23.51141f, 0.0f, -15.63932f, 1.0f},   {-23.51141f, 0.0f, -15.639319f, 1.0f},   {-38.042259f, 0.0f, -60.36068f, 1.0f},
  {-10.0f, 0.0f, -14.0f, 1.0f},   {10.0f, 0.0f, -14.0f, 1.0f},   {-20.0f, 0.0f, -22.0f, 1.0f},   {20.0f, 0.0f, -22.0f, 1.0f},
  {-10.0f, 0.0f, -4.0f, 1.0f},   {10.0f, 0.0f, -4.0f, 1.0f},   {40.0f, 0.0f, -48.0f, 1.0f},   {20.0f, 0.0f, -13.358984f, 1.0f},
  {-20.0f, 0.0f, -13.358984f, 1.0f},   {-40.0f, 0.0f, -48.0f, 1.0f},   {-20.000002f, 0.0f, -82.641014f, 1.0f},   {19.999998f, 0.0f, -82.641014f, 1.0f},
  {0.0f, 0.0f, 0.0f, 16384.0f},   {0.0f, 0.0f, 0.0f, 0.0f},   {0.0f, -4.0f, -14.0f, 1.0f},   {0.0f, 0.0f, -12.0f, 1.0f},
  {0.0f, 0.0f, -30.0f, 1.0f},   {-12.0f, 0.0f, -8.0f, 1.0f},   {12.0f, 0.0f, -8.0f, 1.0f},   {-8.0f, 0.0f, -30.0f, 1.0f},
  {8.0f, 0.0f, -30.0f, 1.0f},   {-10.0f, 0.0f, -12.0f, 1.0f},   {0.0f, 0.0f, 12.0f, 1.0f},   {10.0f, 0.0f, -12.0f, 1.0f},
  {-12.0f, 0.0f, -22.0f, 1.0f},   {0.0f, 0.0f, -30.0f, 1.0f},   {12.0f, 0.0f, -22.0f, 1.0f},   {-14.0f, 0.0f, -10.0f, 1.0f},
  {14.0f, 0.0f, -10.0f, 1.0f},   {-14.0f, 0.0f, 14.0f, 1.0f},   {14.0f, 0.0f, 14.0f, 1.0f},   {-20.0f, 0.0f, -10.0f, 1.0f},
  {-10.0f, 0.0f, -20.0f, 1.0f},   {10.0f, 0.0f, -20.0f, 1.0f},   {20.0f, 0.0f, -10.0f, 1.0f},   {0.0f, 0.0f, 0.0f, 4096.0f},
  {0.0f, 0.0f, 0.0f, 0.0f},   {0.0f, 0.0f, -32.0f, 1.0f},   {0.0f, 0.0f, -10.0f, 1.0f},   {0.0f, 0.0f, -9.0f, 1.0f},
  {0.0f, 0.0f, -15.0f, 1.0f},   {0.0f, 0.0f, -14.0f, 1.0f},   {0.0f, 0.0f, -30.0f, 1.0f},   {0.0f, 0.0f, -29.0f, 1.0f},
  {0.0f, 0.0f, -30.0f, 1.0f},   {0.0f, 0.0f, -29.0f, 1.0f},   {0.0f, 0.0f, 0.0f, 1.0f}
};
struct CLFormationSlot_005999b0 {
  uint8_t p0_idx, p1_idx, p2_idx, p3_idx;
  uint32_t meta;
};
static const CLFormationSlot_005999b0 kFormationTbl_005999b0[64] = {
  {0, 1, 11, 9, 0x00050302U}, {0, 3, 17, 9, 0x00010402U}, {0, 5, 25, 9, 0x00010502U}, {0, 7, 35, 9, 0x00010602U},
  {0, 1, 14, 9, 0x00040302U}, {0, 3, 21, 9, 0x00040402U}, {0, 5, 30, 9, 0x00040502U}, {0, 7, 41, 9, 0x00040602U},
  {0, 49, 50, 47, 0x00010201U}, {0, 49, 54, 47, 0x00010301U}, {0, 49, 60, 47, 0x00010401U}, {0, 49, 68, 47, 0x00010501U},
  {0, 49, 52, 47, 0x00040201U}, {0, 49, 57, 47, 0x00040301U}, {0, 49, 64, 47, 0x00040401U}, {0, 49, 73, 47, 0x00040501U},
  {0, 80, 86, 78, 0x00040201U}, {0, 81, 88, 78, 0x00040301U}, {0, 82, 91, 78, 0x00040402U}, {0, 84, 95, 78, 0x00040602U},
  {0, 80, 101, 78, 0x00040201U}, {0, 81, 103, 78, 0x00040301U}, {0, 82, 106, 78, 0x00040402U}, {0, 84, 110, 78, 0x00040602U},
  {0, 1, 11, 9, 0x00010302U}, {0, 3, 17, 9, 0x00010402U}, {0, 5, 25, 9, 0x00010502U}, {0, 7, 35, 9, 0x00010602U},
  {0, 1, 14, 9, 0x00040302U}, {0, 3, 21, 9, 0x00040402U}, {0, 5, 30, 9, 0x00040502U}, {0, 7, 41, 9, 0x00040602U},
  {0, 118, 119, 116, 0x00000201U}, {0, 118, 121, 116, 0x00000301U}, {0, 118, 124, 116, 0x00000401U}, {0, 118, 128, 116, 0x00000501U},
  {0, 118, 119, 116, 0x00040201U}, {0, 118, 121, 116, 0x00040301U}, {0, 118, 124, 116, 0x00040401U}, {0, 118, 128, 116, 0x00040501U},
  {0, 135, 136, 133, 0x00040301U}, {0, 135, 142, 133, 0x00040401U}, {0, 135, 150, 133, 0x00040501U}, {0, 135, 160, 133, 0x00040601U},
  {0, 135, 139, 133, 0x00040301U}, {0, 135, 146, 133, 0x00040401U}, {0, 135, 155, 133, 0x00040501U}, {0, 135, 166, 133, 0x00040601U},
  {0, 174, 175, 172, 0x00040101U}, {0, 174, 177, 172, 0x00040201U}, {0, 174, 181, 172, 0x00040301U}, {0, 174, 187, 172, 0x00040401U},
  {0, 174, 176, 172, 0x00040101U}, {0, 174, 179, 172, 0x00040201U}, {0, 174, 184, 172, 0x00040301U}, {0, 174, 191, 172, 0x00040401U},
  {206, 197, 198, 195, 0x00010201U}, {206, 197, 200, 195, 0x00010201U}, {206, 197, 202, 195, 0x00010201U}, {206, 197, 204, 195, 0x00010201U},
  {206, 197, 198, 195, 0x00040201U}, {206, 197, 200, 195, 0x00040201U}, {206, 197, 202, 195, 0x00040201U}, {206, 197, 204, 195, 0x00040201U}
};

// Base descriptor layout matching EnemyDescHost in cl_enemy_ai.cpp
struct LegionDescHost {
  uint32_t words[44];
  uint32_t init_ptrs[18];
  uint32_t tick_ptrs[18];
  uint32_t hit1_ptrs[10];
  uint32_t hit2_ptrs[10];
  uint32_t sp_ptrs[16];
};

static bool           g_LegionDescsInited = false;
static LegionDescHost g_LegionDescs[11] = {}; // 0x20..0x2a (Y000..Y010)

// Authentic collision/hurtbox sphere descriptors (.rdata 0x00594850..0x00594a2f)
static const uint32_t kLegionSphereDwords[120] = {
  0x00000000U, 0x0407fe00U, 0x04fefd00U, 0x08ff0002U, 0x0cf500ffU, 0x0f000300U, 0x11000300U, 0x0f000300U,
  0x11000300U, 0x03000000U, 0x00000000U, 0x06000004U, 0x090000fcU, 0x0300fd00U, 0x02fcfe00U, 0x0206fe00U,
  0x0c000400U, 0x0e000400U, 0x02000000U, 0x00000000U, 0x02070000U, 0x02090600U, 0x03fdff00U, 0x0cf7ff0dU,
  0x0cf7fff3U, 0x0cf4fc00U, 0x02070600U, 0x02000100U, 0x0000fd00U, 0x0400fd00U, 0x06020600U, 0x09000005U,
  0x090800ffU, 0x0c0000fbU, 0x0c080001U, 0x0f000300U, 0x11000300U, 0x0f000000U, 0x11000000U, 0x03000000U,
  0x0000fd00U, 0x0205ff00U, 0x08050300U, 0x08000b00U, 0x05ff00faU, 0x07ff0006U, 0x0dff00fbU, 0x0bff0005U,
  0x03fe0200U, 0x09f50800U, 0x09f80600U, 0x08020300U, 0x0000fd00U, 0x0400fd00U, 0x07ff0000U, 0x07ff0008U,
  0x0aff00f8U, 0x0aff0000U, 0x0d000500U, 0x0f000500U, 0x0d000200U, 0x0f000200U, 0x03000000U, 0x00000000U,
  0x02fff600U, 0x02040100U, 0x02fcfb00U, 0x03fe0000U, 0x05000002U, 0x070000feU, 0x0a000200U, 0x0c000200U,
  0x00000000U, 0x0200fe00U, 0x02000000U, 0x02fe0000U, 0x02020000U, 0x0200fd00U, 0x03000004U, 0x040000fcU,
  0x08000000U, 0x00000000U, 0x02000000U, 0x10000000U, 0x04fd0000U, 0x0504fb02U, 0x05050102U, 0x0604fbfeU,
  0x060501feU, 0x09000001U, 0x0c0000ffU, 0x00000000U, 0x02000000U, 0x0d000100U, 0x03070304U, 0x030703fcU,
  0x04fd0100U, 0x0505fb02U, 0x0805fbfeU, 0x0600fe00U, 0x0900fe00U, 0x07000005U, 0x0a0000fbU, 0x00000000U,
  0x03000000U, 0x00000000U, 0x07000009U, 0x0a0000f7U, 0x04fefc00U, 0x03000000U, 0x0bfdf900U, 0x0b001b06U,
  0x0bfe040aU, 0x0cfdf900U, 0x0c001bfaU, 0x0cfe04f6U, 0x0f010900U, 0x11010900U, 0x03020000U, 0x00000000U,
};
static uint32_t g_LegionSphereMem[120] = {};
static const uint16_t kLegionSphereDwordIdx[11][2] = {
  {   7U,   0U }, // 0x20 Y000
  {  16U,  10U }, // 0x21 Y001
  {  26U,  19U }, // 0x22 Y002
  {  37U,  28U }, // 0x23 Y003
  {  50U,  40U }, // 0x24 Y004
  {  60U,  52U }, // 0x25 Y005
  {  72U,  63U }, // 0x26 Y006
  {  81U,  74U }, // 0x27 Y007
  {  91U,  83U }, // 0x28 Y008
  { 103U,  93U }, // 0x29 Y009
  { 116U, 105U }, // 0x2a Y010
};

// Authentic words[28..31] (+0x70 = act+0x1e28 radius/height/center/lock-radius)
static const float kLegionHitSphereFloats[11][4] = {
  { 4.0f, -19.0f, -5.0f, 10.0f }, // 0x20 Y000
  { 6.0f, -20.0f, -3.0f, 10.0f }, // 0x21 Y001
  { 5.0f, -15.0f, -4.0f, 10.0f }, // 0x22 Y002
  { 4.0f, -16.0f, -8.0f, 10.0f }, // 0x23 Y003
  { 7.0f, -19.0f, -3.0f, 10.0f }, // 0x24 Y004
  { 4.0f, -12.0f, -3.0f, 10.0f }, // 0x25 Y005
  { 4.5f, -14.0f, -3.0f, 10.0f }, // 0x26 Y006
  { 4.0f, -20.0f, -5.0f, 10.0f }, // 0x27 Y007
  { 4.5f, -22.0f, -5.0f, 10.0f }, // 0x28 Y008
  { 9.5f, -35.0f, -5.0f, 10.0f }, // 0x29 Y009
  { 9.0f, -33.0f, -5.0f, 10.0f }, // 0x2a Y010
};

// Per-descriptor static words[0..19] exact from 0x005c8968..0x005c9258
static const uint32_t kLegionDescWords[11][20] = {
  { 0x1e0aU, 0x400U, 0x3cf5c28fU, 0x3cf5c28fU, 0x3f333333U, 0U, 0x3e4ccccdU, 0U, 0x3e4ccccdU, 0U, 0x3e4ccccdU, 0U, 0x3e4ccccdU, 0U, 0xc019999aU, 0x3dcccccdU, 0x102U, 0U, 0x70001ffU, 0U }, // 0x20 Y000
  { 0x1e0aU, 0x400U, 0x3c23d70aU, 0x3c23d70aU, 0x3fb33333U, 0U, 0x3f0ccccdU, 0U, 0x3f0ccccdU, 0U, 0x3f0ccccdU, 0U, 0x3f0ccccdU, 0U, 0xc019999aU, 0x3dcccccdU, 0x102U, 0U, 0x60001ffU, 0U }, // 0x21 Y001
  { 0x1e0aU, 0x400U, 0x3cf5c28fU, 0x3cf5c28fU, 0x3f400000U, 0U, 0x3f0ccccdU, 0U, 0x3f0ccccdU, 0U, 0x3f0ccccdU, 0U, 0x3f0ccccdU, 0U, 0xc019999aU, 0x3dcccccdU, 0x101U, 0U, 0x70001ffU, 0U }, // 0x22 Y002
  { 0x1e0aU, 0x400U, 0x3cf5c28fU, 0x3cf5c28fU, 0x3f400000U, 0U, 0x3f0ccccdU, 0U, 0x3f0ccccdU, 0U, 0x3f0ccccdU, 0U, 0x3f0ccccdU, 0U, 0xc019999aU, 0x3dcccccdU, 0x102U, 0U, 0x90001ffU, 0U }, // 0x23 Y003
  { 0x1e0aU, 0x400U, 0x3cf5c28fU, 0x3cf5c28fU, 0x3f800000U, 0U, 0x3ecccccdU, 0U, 0x3ecccccdU, 0U, 0x3ecccccdU, 0U, 0x3ecccccdU, 0U, 0xbf800000U, 0x3c23d70aU, 0x101U, 0U, 0xa0002feU, 0U }, // 0x24 Y004
  { 0x1e0aU, 0x400U, 0x3cf5c28fU, 0x3cf5c28fU, 0x3f800000U, 0U, 0x3e4ccccdU, 0U, 0x3e4ccccdU, 0U, 0x3e4ccccdU, 0U, 0x3e4ccccdU, 0U, 0xc019999aU, 0x3e0f5c29U, 0x102U, 0U, 0x80001ffU, 0U }, // 0x25 Y005
  { 0x1e0aU, 0x400U, 0x3cf5c28fU, 0x3cf5c28fU, 0x3fb33333U, 0U, 0x3e4ccccdU, 0U, 0x3e4ccccdU, 0U, 0x3e4ccccdU, 0U, 0x3e4ccccdU, 0U, 0xc019999aU, 0x3d75c28fU, 0x101U, 0U, 0x90001ffU, 0U }, // 0x26 Y006
  { 0x1e0aU, 0x400U, 0x3cf5c28fU, 0x3cf5c28fU, 0x3f400000U, 0U, 0x3f0ccccdU, 0U, 0x3f0ccccdU, 0U, 0x3f0ccccdU, 0U, 0x3f0ccccdU, 0U, 0xc019999aU, 0x3dcccccdU, 0x101U, 0U, 0x70001ffU, 0U }, // 0x27 Y007
  { 0x1e0aU, 0x400U, 0x3cf5c28fU, 0x3cf5c28fU, 0x3f400000U, 0U, 0x3f0ccccdU, 0U, 0x3f0ccccdU, 0U, 0x3f0ccccdU, 0U, 0x3f0ccccdU, 0U, 0xc019999aU, 0x3dcccccdU, 0x101U, 0U, 0x80001ffU, 0U }, // 0x28 Y008
  { 0x1e0aU, 0x400U, 0x3cf5c28fU, 0x3cf5c28fU, 0x3f400000U, 0U, 0x3f0ccccdU, 0U, 0x3f0ccccdU, 0U, 0x3f0ccccdU, 0U, 0x3f0ccccdU, 0U, 0xc019999aU, 0x3dcccccdU, 0x101U, 0U, 0xa0001ffU, 0U }, // 0x29 Y009
  { 0x1e0aU, 0x400U, 0x3cf5c28fU, 0x3cf5c28fU, 0x3f400000U, 0U, 0x3f0ccccdU, 0U, 0x3f0ccccdU, 0U, 0x3f0ccccdU, 0U, 0x3f0ccccdU, 0U, 0xc019999aU, 0x3dcccccdU, 0x102U, 0U, 0xb0001ffU, 0U }, // 0x2a Y010
};

// Per-descriptor wall_params (+0x90..+0xb0 = words[36..43]) exact from 0x005cc7f8[0x20..0x2a]+0x90
static const float kLegionWallParams[11][8] = {
  { 0.0f,  -9.0f, 0.0f,  5.0f, 0.0f, 0.0f, 0.0f, 0.0f }, // 0x20 Y000
  { 0.0f, -15.0f, 0.0f,  8.0f, 0.0f, 0.0f, 0.0f, 0.0f }, // 0x21 Y001
  { 0.0f, -12.0f, 0.0f,  8.0f, 0.0f, 0.0f, 0.0f, 0.0f }, // 0x22 Y002
  { 0.0f,  -7.0f, 0.0f,  6.0f, 0.0f, 0.0f, 0.0f, 0.0f }, // 0x23 Y003
  { 0.0f, -10.0f, 0.0f,  8.0f, 0.0f, 0.0f, 0.0f, 0.0f }, // 0x24 Y004
  { 0.0f,  -8.0f, 0.0f,  5.0f, 0.0f, 0.0f, 0.0f, 0.0f }, // 0x25 Y005
  { 0.0f, -10.0f, 0.0f,  5.0f, 0.0f, 0.0f, 0.0f, 0.0f }, // 0x26 Y006
  { 0.0f,  -6.0f, 0.0f,  5.0f, 0.0f, 0.0f, 0.0f, 0.0f }, // 0x27 Y007
  { 0.0f,  -6.0f, 0.0f,  6.0f, 0.0f, 0.0f, 0.0f, 0.0f }, // 0x28 Y008
  { 0.0f, -16.0f, 0.0f, 13.0f, 0.0f, 0.0f, 0.0f, 0.0f }, // 0x29 Y009
  { 0.0f, -18.0f, 0.0f, 13.0f, 0.0f, 0.0f, 0.0f, 0.0f }, // 0x2a Y010
};

} // namespace

// ---------------------------------------------------------------------------
// 0x004578b0 FUN_004578b0 (CL_Thanatos_TeamSubSet)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Thanatos_TeamSubSet(void* actor_obj, int32_t active) {
  (void)actor_obj;
  uint8_t* ptr = pwork_u8(0x00681410U);
  uint8_t* team = cl_ptr32_decode<uint8_t>(rd_u32(ptr, 0U));
  uint8_t* unit = cl_ptr32_decode<uint8_t>(rd_u32(team, 4U));
  if (active == 0) {
    wr_u16(team, 0x32U, 1U);
    if (unit) {
      team = cl_ptr32_decode<uint8_t>(rd_u32(ptr, 0U));
      unit[0x1e10] = 2U;
      unit[0x900] = team[0x32];
    }
    team = cl_ptr32_decode<uint8_t>(rd_u32(ptr, 0U));
    wr_u16(team, 0x3cU, rd_u16(team, 0x36U));
    team[0x34] = 0U;
  } else {
    wr_u16(team, 0x3cU, rd_u16(team, 0x36U));
    team[0x34] = 1U;
    team[0x28] = 0U;
  }
}

// ---------------------------------------------------------------------------
// 0x00457970 FUN_00457970 (CL_Thanatos_TeamRegister)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Thanatos_TeamRegister(void* actor_obj) {
  uint8_t* act = static_cast<uint8_t*>(actor_obj);
  uint8_t* team = pwork_u8(0x00681418U);
  wr_u32(pwork_u8(0x00681410U), 0U, cl_ptr32_encode(team));
  if (static_cast<int8_t>(act[0x21]) != 1) {
    wr_u32(team, 0U, cl_ptr32_encode(act));
    wr_u16(act, 0x1e08U, 0U);
    act[0x188] = 1U;
    act[0x194] = 1U;
    act[0x1da] = 0U;
  } else {
    std::memset(team, 0, 0x44U);
    wr_u32(team, 4U, cl_ptr32_encode(act));
    wr_u16(act, 0x1e08U, 0xffffU);
    act[0x188] = 0U;
    act[0x194] = 0U;
    wr_u16(team, 0x32U, 1U);
    act[0x900] = 1U;
    team[0x34] = 0U;
    CL_Cpc_DisableLayer(act + 0x2e4U, 0U);
    CL_Cpc_DisableLayer(act + 0x2e4U, 1U);
    CL_Squad_SetFormationBounds(cl_ptr32_encode(act), -1, -1, 0x3c, 0x32);
    act[0x1e10] = 2U;
    act[0x1d0] = 6U;
    act[0x22] |= 0x40U;
    act[0x1da] = 0U;
  }
}

// ---------------------------------------------------------------------------
// 0x0047e7d0 FUN_0047e7d0 (CL_Player_SetGuardWait)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Player_SetGuardWait(uint32_t idx) {
  const int16_t val = (idx < 8U) ? kGuardRegenWaitTbl[idx] : 100;
  wr_i16(menu_slot_u8(0x00ad2e94U), 0U, val);
}

// ---------------------------------------------------------------------------
// 0x0046e180 FUN_0046e180 (CL_Squad_ForceTargetSlotMgr)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" uint8_t CL_CDECL CL_Squad_ForceTargetSlotMgr(const int32_t* val_ptr, uint32_t op) {
  uint32_t* slots = reinterpret_cast<uint32_t*>(pwork_u8(0x00681500U));
  uint8_t& count = *menu_slot_u8(0x00ad2ec9U);
  switch (op) {
  case 0U:
    slots[0] = 0U;
    slots[1] = 0U;
    break;
  case 1U:
    for (int i = 0; i < 2; ++i) {
      if (slots[i] == static_cast<uint32_t>(*val_ptr)) return 1U;
    }
    return 0U;
  case 2U:
    if (count == 0U) return 0U;
    for (int i = 0; i < 2; ++i) {
      if (slots[i] == static_cast<uint32_t>(*val_ptr)) {
        slots[i] = 0U;
        count = static_cast<uint8_t>(count - 1U);
        return 1U;
      }
    }
    return 0U;
  case 3U:
    if (count >= 2U) return 0U;
    for (int i = 0; i < 2; ++i) {
      if (slots[i] == 0U) {
        slots[i] = static_cast<uint32_t>(*val_ptr);
        count = static_cast<uint8_t>(count + 1U);
        return 1U;
      }
    }
    return 0U;
  case 4U:
    return (count > 1U) ? 1U : 0U;
  default:
    break;
  }
  return 0U;
}

// ---------------------------------------------------------------------------
// 0x0047d950 FUN_0047d950 (CL_Player_SquadReset)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Player_SquadReset(int32_t slot_idx) {
  uint8_t* sq = menu_slot_u8(0x00ad2e58U + static_cast<uint32_t>(slot_idx) * 0x12a4U);
  std::memset(sq, 0, 0x12a4U);
  CL_Squad_ForceTargetSlotMgr(nullptr, 0U);
  sq[0x3a] = 0xffU; // 0x00ad2e92 active summoned slot = none
  *menu_slot_u8(0x00ad2e9bU) = 0U; // Offensive/Active stance

  const uint8_t* mc = mc_u8();
  if (mc[0x0e] != 0U) return;
  const uint8_t n_slots = mc[0x04];
  for (uint8_t i = 0U; i < n_slots; ++i) {
    const uint8_t leg_id = mc[0x06U + i];
    uint32_t cpc_slot = 0U;
    if (leg_id == 7U) {
      const uint32_t st_lv = (rd_u32(mc, 0x30U) >> 28U) & 0x0fU;
      const uint32_t idx = (7U + st_lv < 11U) ? (7U + st_lv) : 9U;
      cpc_slot = kLegionCpcSlotTbl[idx];
    } else if (leg_id != 0xffU && leg_id < 7U) {
      cpc_slot = kLegionCpcSlotTbl[leg_id];
    } else {
      continue;
    }
    CL_Cpc_LoadSlot(static_cast<int16_t>(cpc_slot));
    CL_Stage_MarkEnemySoundBank(cpc_slot);
  }
}

// ---------------------------------------------------------------------------
// 0x0047da30 FUN_0047da30 (CL_Player_GetSquadState)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" void* CL_CDECL CL_Player_GetSquadState(int32_t slot_idx) {
  return menu_slot_u8(0x00ad2e58U + static_cast<uint32_t>(slot_idx) * 0x12a4U);
}

// ---------------------------------------------------------------------------
// 0x0047f6d0 FUN_0047f6d0 (CL_Player_CheckLegionSp)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" uint32_t CL_CDECL CL_Player_CheckLegionSp(void* actor_obj, int32_t mode, uint32_t slot_id) {
  uint8_t* mc = mc_u8();
  if (mc[0x04] == 0U) return 0U;
  if (rd_i16(actor_obj, 0x1e0cU) <= 0) return 0U;

  const uint8_t* mgr = cl_ptr32_decode<uint8_t>(*reinterpret_cast<const uint32_t*>(menu_slot_u8(0x00ad62b8U)));
  const int16_t cur_sp = rd_i16(mc, 0x14U);
  const uint8_t summoned = *menu_slot_u8(0x00ad2e91U);
  const uint8_t lock_8c  = *menu_slot_u8(0x00ad2e8cU);
  const uint8_t lock_8d  = *menu_slot_u8(0x00ad2e8dU);
  uint8_t& cd_mask       = *menu_slot_u8(0x00ad2ecaU);
  const int16_t gwait    = rd_i16(menu_slot_u8(0x00ad2e94U), 0U);
  const uint8_t bit      = static_cast<uint8_t>(1U << (slot_id & 7U));

  auto sp_cost_at = [mgr, slot_id](uint32_t off) -> int16_t {
    return rd_i16(mgr, off + slot_id * 0x10U);
  };

  if (mode == 0) {
    if (summoned == 1U) return 1U;
    if (lock_8d != 0U || gwait > 0) return 0U;
    if ((cd_mask & bit) != 0U) {
      const int16_t req = sp_cost_at(0x3690U);
      if (cur_sp < req) return 0U;
      cd_mask = static_cast<uint8_t>(cd_mask & ~bit);
    }
    return 1U;
  }
  if (mode == 1) {
    if (summoned == 1U || (cd_mask & bit) != 0U || lock_8d != 0U) return 0U;
    const int16_t cost = sp_cost_at(0x3692U);
    if (cur_sp < cost) return 0U;
    wr_i16(mc, 0x14U, static_cast<int16_t>(cur_sp - cost));
    return 1U;
  }
  if (mode == 3) {
    if (lock_8c != 0U || lock_8d != 0U) return 0U;
    const int16_t cost = sp_cost_at(0x3694U);
    if (cur_sp < cost) return 0U;
    wr_i16(mc, 0x14U, static_cast<int16_t>(cur_sp - cost));
    return 1U;
  }
  return 0U;
}

// ---------------------------------------------------------------------------
// 0x0047f820 FUN_0047f820 (CL_Player_CooldownClear)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" uint32_t CL_CDECL CL_Player_CooldownClear(void) {
  const uint8_t* mc = mc_u8();
  const uint8_t n = mc[0x04];
  const uint8_t* mgr = cl_ptr32_decode<uint8_t>(*reinterpret_cast<const uint32_t*>(menu_slot_u8(0x00ad62b8U)));
  const int16_t sp = rd_i16(mc, 0x14U);
  uint8_t& cd = *menu_slot_u8(0x00ad2ecaU);
  for (uint8_t i = 0U; i < n; ++i) {
    const uint8_t leg_id = mc[0x06U + i];
    if (leg_id >= 8U) continue;
    const uint8_t bit = static_cast<uint8_t>(1U << leg_id);
    if ((cd & bit) != 0U) {
      const int16_t req = mgr ? rd_i16(mgr, 0x3690U + static_cast<uint32_t>(leg_id) * 0x10U) : 300;
      if (sp >= req) {
        cd = static_cast<uint8_t>(cd & ~bit);
        CL_Sound_PlaySe(0x1000U, -1, -1, -1);
      }
    }
  }
  return 1U;
}

// ---------------------------------------------------------------------------
// 0x00506f80 FUN_00506f80 (CL_Squad_AttachActor)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Squad_AttachActor(void* squad_ptr, void* actor_obj) {
  uint8_t* sq = static_cast<uint8_t*>(squad_ptr);
  uint8_t* act = static_cast<uint8_t*>(actor_obj);
  uint64_t free_q = static_cast<uint64_t>(rd_u32(sq, 0x50U)) |
                    (static_cast<uint64_t>(rd_u32(sq, 0x54U)) << 32U);
  const uint32_t slot_idx = static_cast<uint32_t>(free_q & 0x0fULL);
  free_q >>= 4U;
  wr_u32(sq, 0x50U, static_cast<uint32_t>(free_q & 0xffffffffULL));
  wr_u32(sq, 0x54U, static_cast<uint32_t>(free_q >> 32U));
  wr_u32(sq, 0x58U + slot_idx * 4U, cl_ptr32_encode(act));
  sq[0xac] = static_cast<uint8_t>(sq[0xac] + 1U);
  wr_u32(act, 0x288U, cl_ptr32_encode(sq));
  act[0x297] = static_cast<uint8_t>(slot_idx);
}

extern "C" void CL_CDECL CL_Legion_SquadTick(void* squad_ptr);

// ---------------------------------------------------------------------------
// helper: ensure player0->0x288 squadron container exists
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Legion_EnsurePlayerSquadron(void* player_obj) {
  uint8_t* p0 = static_cast<uint8_t*>(player_obj);
  if (!p0) return;
  if (rd_u32(p0, 0x288U) != 0U) return;
  uint8_t* sq = static_cast<uint8_t*>(CL_WaveSpawner_Alloc());
  if (!sq) return;
  wr_u32(p0, 0x288U, cl_ptr32_encode(sq));
  sq[0xaf] = 0U;
  wr_u32(sq, 0xa0U, cl_ptr32_encode(reinterpret_cast<const void*>(&CL_Legion_SquadTick)));
  wr_u32(sq, 0xa4U, rd_u32(p0, 0U));
}

// ---------------------------------------------------------------------------
// 0x0047dd00 FUN_0047dd00 (CL_Squad_TeleportNextToPlayer)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Squad_TeleportNextToPlayer(void* actor_obj) {
  uint8_t* act = static_cast<uint8_t*>(actor_obj);
  const uint8_t leg_sel = *menu_slot_u8(0x00ad2e92U);
  const uint8_t leg_id = mc_u8()[0x06U + (leg_sel & 3U)];
  const uint32_t mc30 = rd_u32(mc_u8(), 0x30U);
  const uint32_t stance = static_cast<uint32_t>(p0_u8()[0x1e11]);
  const uint32_t lv = (leg_id < 8U) ? ((mc30 >> (leg_id * 4U)) & 0x0fU) : 0U;
  const size_t f_idx = ((lv + (stance + static_cast<uint32_t>(leg_id) * 2U) * 4U) & 0x3fU);
  const int32_t u_off = static_cast<int8_t>(act[0x21]);
  const size_t v_idx = static_cast<size_t>(kFormationTbl_005999b0[f_idx].p2_idx) + static_cast<size_t>(u_off);
  const float* p0_pos = reinterpret_cast<const float*>(p0_u8() + 0x750U);

  float local_pos[4] = {};
  CL_TempMat_Identity();
  CL_TempMat_MulRotY(rd_f32(p0_u8(), 0x744U));
  CL_TempMat_AddTranslation(p0_pos);
  CL_TempMat_TransformVec4W(local_pos, kFormationVecs_00598cc0[(v_idx < 207U) ? v_idx : 0U]);

  const uint16_t slot = rd_u16(act, 0x1ceU);
  const float* wp = (slot >= 0x20U && slot <= 0x2aU) ? kLegionWallParams[slot - 0x20U] : kLegionWallParams[0];
  float* ap = reinterpret_cast<float*>(act + 0x750U);
  CL_Stage_CheckWall(ap, p0_pos, local_pos, wp);

  float* p234 = reinterpret_cast<float*>(act + 0x234U);
  const uint64_t fl = CL_Stage_EvalFloor(p234, ap);
  std::memcpy(act + 0x1de8U, &fl, 8U);
  CL_Vec3_SetLen(p234, p234, 1.0f);
  wr_f32(act, 0x754U, rd_f32(act, 0x240U));
  std::memcpy(act + 0x224U, ap, 16U);
}

// ---------------------------------------------------------------------------
// 0x004806d0 FUN_004806d0 (CL_Squad_FormationAdvance)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" uint32_t CL_CDECL CL_Squad_FormationAdvance(void* actor_obj, float max_dist_sq, uint32_t follow_flag) {
  uint8_t* act = static_cast<uint8_t*>(actor_obj);
  const uint8_t leg_sel = *menu_slot_u8(0x00ad2e92U);
  const uint8_t leg_id = mc_u8()[0x06U + (leg_sel & 3U)];
  const uint32_t mc30 = rd_u32(mc_u8(), 0x30U);
  const uint32_t stance = static_cast<uint32_t>(*menu_slot_u8(0x00ad2e97U));
  const uint32_t lv = (leg_id < 8U) ? ((mc30 >> (leg_id * 4U)) & 0x0fU) : 0U;
  const size_t f_idx = ((lv + (stance + static_cast<uint32_t>(leg_id) * 2U) * 4U) & 0x3fU);

  if (rd_u16(menu_slot_u8(0x00ad2e8eU), 0U) == 0U ||
      *menu_slot_u8(0x00ad2e90U) == act[0x1e23]) {
    return 0U;
  }
  const float* box = kFormationVecs_00598cc0[kFormationTbl_005999b0[f_idx].p3_idx];
  uint8_t* sq = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x288U));
  float yaw = rd_f32(sq, 0xa8U) + box[1];
  if (yaw > kPi) yaw -= kTwoPi;
  else if (yaw < -kPi) yaw += kTwoPi;

  float dir[4] = {};
  float tmp20[4] = {};
  float diff30[4] = {};
  CL_Vec4_FromYawXZ(dir, yaw);
  CL_Vec4_ScaleProxy(tmp20, dir, box[0]);
  CL_Vec4_AddProxy(tmp20, tmp20, reinterpret_cast<const float*>(sq));
  CL_Vec4_SubProxy(diff30, reinterpret_cast<const float*>(act + 0x750U), tmp20);

  if (static_cast<int32_t>(box[3]) == 0) {
    CL_TempMat_Identity();
    CL_TempMat_MulRotY(-yaw);
    CL_TempMat_TransformVec4W(diff30, diff30);
    CL_Vec4_Abs(diff30, diff30);
    if (diff30[0] >= box[4] || diff30[2] >= box[6]) return 0U;
    act[0x1e23] = *menu_slot_u8(0x00ad2e90U);
  } else {
    diff30[1] = 0.0f;
    if (CL_Vec3_DotRaw(diff30, diff30) >= box[3]) return 0U;
    float tgt_yaw = 0.0f;
    if (follow_flag == 0U) {
      tgt_yaw = rd_f32(sq, 0xa8U) + kPi;
      if (tgt_yaw > kPi) tgt_yaw -= kTwoPi;
      else if (tgt_yaw < -kPi) tgt_yaw += kTwoPi;
    } else {
      tgt_yaw = CL_Vec3_Atan2XZ(diff30);
    }
    wr_f32(act, 0x1e60U, tgt_yaw);
    float opp = tgt_yaw + kPi;
    if (opp > kPi) opp -= kTwoPi;
    else if (opp < -kPi) opp += kTwoPi;
    wr_f32(act, 0x278U, opp);
    act[0x1e23] = *menu_slot_u8(0x00ad2e90U);
  }
  (void)max_dist_sq;
  act[0x1df9] = 2U;
  CL_Actor_SetState(act, 0x10U);
  return 1U;
}

// ---------------------------------------------------------------------------
// 0x005072e0 FUN_005072e0 (CL_Legion_SquadTick)
// Disassembly: 0x005072e0..0x005075a3
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Legion_SquadTick(void* squad_ptr) {
  uint8_t* sq = static_cast<uint8_t*>(squad_ptr);
  uint8_t* p0 = reinterpret_cast<uint8_t*>(CL_Handle_Resolve(rd_u32(sq, 0xa4U)));
  if (!p0) return; // 0x507301: test %ebx,%ebx; je 0x50759a

  CL_WaveSpawner_RecordWaypoint(144.0f);

  const uint32_t p_off = static_cast<uint32_t>(p0[0x20]) * 0x12a4U;
  if (*menu_slot_u8(0x00ad2e92U + p_off) == 0xffU) return;

  const uint8_t leg_sel = *menu_slot_u8(0x00ad2e92U);
  uint32_t stance = static_cast<uint32_t>(p0[0x1e11]);
  const uint32_t leg_id = static_cast<uint32_t>(mc_u8()[0x06U + leg_sel]);
  if (leg_id == 2U && *menu_slot_u8(0x00ad2e9fU) != 0U) {
    stance = 0U;
  }

  const uint32_t mc30 = rd_u32(mc_u8(), 0x30U);
  const uint32_t lv = (mc30 >> ((leg_id & 0xffU) * 4U)) & 0x0fU;
  const size_t f_idx = (static_cast<size_t>(lv) +
                        (static_cast<size_t>(stance) + static_cast<size_t>(leg_id & 0xffU) * 2U) * 4U) & 0x3fU;
  const CLFormationSlot_005999b0& fslot = kFormationTbl_005999b0[f_idx];
  const uint8_t fflags = static_cast<uint8_t>((fslot.meta >> 16U) & 0xffU);

  if ((fflags & 2U) != 0U) {
    uint16_t wp_idx = *menu_slot_u8(0x00ad2e9cU);
    uint32_t rem = static_cast<uint32_t>(sq[0xac]);
    size_t off = 0x58U;
    while (rem != 0U && off < 0x98U) {
      const uint32_t tok = rd_u32(sq, off);
      if (tok != 0U) { // 0x5073b8: test %eax,%eax; je 0x507418
        uint8_t* unit = cl_ptr32_decode<uint8_t>(tok);
        if (unit[0x1d7] == 0U && unit[0x296] != 2U && unit[0x296] != 3U) {
          wp_idx = static_cast<uint16_t>((wp_idx - 1U) & 0xffU);
          if (wp_idx < static_cast<uint16_t>(*menu_slot_u8(0x00ad2eaeU))) {
            std::memcpy(unit + 0x254U,
                        menu_slot_u8(0x00ad30fcU + static_cast<uint32_t>(wp_idx) * 16U), 16U);
          }
        }
        --rem;
      }
      off += 4U;
    }
    return;
  }

  const int32_t slot_count = static_cast<int32_t>((fslot.meta >> 8U) & 0xffU);
  std::memcpy(sq + 0x10U, p0 + 0x750U, 16U);
  std::memcpy(sq + 0x00U, p0 + 0x750U, 16U);
  if ((fflags & 4U) != 0U) {
    wr_f32(sq, 0xa8U, rd_f32(p0, 0x744U));
  }

  CL_TempMat_Identity();
  CL_TempMat_MulRotY(rd_f32(sq, 0xa8U));
  CL_TempMat_AddTranslation(reinterpret_cast<const float*>(sq));
  float slot_pos[16][4] = {};
  for (int32_t i = 0; i < slot_count; ++i) {
    CL_TempMat_TransformVec3Mat(
        slot_pos[i], kFormationVecs_00598cc0[static_cast<size_t>(fslot.p2_idx) + static_cast<size_t>(i)]);
  }

  uint32_t unit_ptrs[16] = {};
  int32_t unit_count = 0;
  uint32_t rem = static_cast<uint32_t>(sq[0xac]);
  size_t off = 0x58U;
  while (rem != 0U && off < 0x98U) {
    const uint32_t tok = rd_u32(sq, off);
    if (tok != 0U) { // 0x5074e9: test %eax,%eax; je 0x507572
      uint8_t* unit = cl_ptr32_decode<uint8_t>(tok);
      const uint8_t u1d7 = unit[0x1d7];
      if (u1d7 == 0U || u1d7 == 1U) {
        const uint32_t atk_lv = (rd_u32(mc_u8(), 0x20U) >> (leg_id * 4U)) & 0x0fU;
        const uint32_t diff = static_cast<uint32_t>(mc_u8()[0x09U]);
        const uint32_t mode_e9b = static_cast<uint32_t>(*menu_slot_u8(0x00ad2e9bU));
        const uint32_t tbl_idx = (((leg_id + diff * 8U) * 2U + mode_e9b) << 5U) + atk_lv;
        const uint8_t* mgr = cl_ptr32_decode<uint8_t>(rd_u32(menu_slot_u8(0x00ad62b8U), 0U));
        wr_u16(unit, 0x192U, rd_u16(mgr, 0x2a90U + tbl_idx * 2U));
      }
      if (u1d7 == 0U && unit[0x296] != 2U && unit[0x296] != 3U) {
        unit_ptrs[unit_count++] = tok;
      }
      --rem;
    }
    off += 4U;
  }
  CL_Squad_AssignFormationSlots(unit_ptrs, unit_count, slot_pos, slot_count);
}

// ---------------------------------------------------------------------------
// 0x00509550 FUN_00509550 (CL_Squad_Recall)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Squad_Recall(void* player_obj, uint32_t slot_filter) {
  uint8_t* p0 = static_cast<uint8_t*>(player_obj);
  if (p0) {
    uint8_t* sq = cl_ptr32_decode<uint8_t>(rd_u32(p0, 0x288U));
    if (sq) {
      uint32_t rem = static_cast<uint32_t>(sq[0xac]);
      size_t off = 0x58U;
      while (rem != 0U && off < 0x98U) {
        const uint32_t tok = rd_u32(sq, off);
        if (tok != 0U) {
          uint8_t* unit = cl_ptr32_decode<uint8_t>(tok);
          if (unit) {
            if (static_cast<uint32_t>(unit[0x1d7]) == slot_filter) {
              wr_u16(unit, 0x1e08U, 0xffffU);
              unit[0x1df9] = 4U;
              CL_Actor_SetState(unit, 0x10U);
              const uint8_t cur_slot = *menu_slot_u8(0x00ad2e92U);
              if (mc_u8()[2U + cur_slot] != 7U || unit[0x21] == 0U) {
                unit[0x1e46] |= 0x80U;
              }
            }
          }
          --rem;
        }
        off += 4U;
      }
    }
  }
  *menu_slot_u8(0x00ad2e91U) = 0U;
  *menu_slot_u8(0x00ad2e93U) = 0U;
  *menu_slot_u8(0x00ad2e92U) = 0xffU;
  wr_u16(menu_slot_u8(0x00ad2e8eU), 0U, 0U);
  *menu_slot_u8(0x00ad2e9fU) = 0U;
}

// ---------------------------------------------------------------------------
// 0x00508f50 FUN_00508f50 (CL_Squad_Summon)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" uint32_t CL_CDECL CL_Squad_Summon(void* player_obj, uint32_t mode, uint32_t slot_sel) {
  static const uint8_t kBannerTbl_00599eb0[8] = {
    0x22U, 0x2eU, 0x25U, 0x00U, 0x2aU, 0x2dU, 0x28U, 0x00U
  };
  uint8_t* p0 = static_cast<uint8_t*>(player_obj);
  CL_Legion_EnsurePlayerSquadron(p0);
  uint8_t* sq = cl_ptr32_decode<uint8_t>(rd_u32(p0, 0x288U));

  uint8_t* mc = mc_u8();
  const uint8_t leg_id = mc[0x06U + (slot_sel & 3U)];
  if (leg_id >= 8U) return 0U;

  const uint32_t iVar8 = static_cast<uint32_t>(p0[0x20]) * 0x12a4U;
  const uint32_t u7 = (leg_id == 7U) ? (((rd_u32(mc, 0x30U) >> 28U) & 0x0fU) + 7U) : static_cast<uint32_t>(leg_id);
  const int16_t cpc_slot = static_cast<int16_t>(kLegionCpcSlotTbl[(u7 < 12U) ? u7 : 0U]);
  const uint32_t mc2c = rd_u32(mc, 0x2cU);
  const uint32_t mc30 = rd_u32(mc, 0x30U);
  const float* wall_wp = (cpc_slot >= 0x20 && cpc_slot <= 0x2a) ? kLegionWallParams[cpc_slot - 0x20] : kLegionWallParams[0];

  if (mode == 1U) {
    *menu_slot_u8(0x00ad2eb1U + iVar8) = leg_id;
    const size_t iVar2 = (static_cast<size_t>((mc2c >> (leg_id * 4U)) & 0x0fU) +
                          (static_cast<size_t>(p0[0x1e11]) + static_cast<size_t>(leg_id) * 2U) * 4U) & 0x3fU;
    uint32_t rem = static_cast<uint32_t>((kFormationTbl_005999b0[iVar2].meta >> 16U) & 0xffU);
    if (rem == 0U) rem = 1U;
    uint8_t spawn_ent_00603790[16] = {
      0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0xffU, 0U, 0U, 7U, 0x40U, 0U
    };
    while (rem != 0U) {
      wr_u16(spawn_ent_00603790, 6U, static_cast<uint16_t>(cpc_slot));
      spawn_ent_00603790[12] = 0x80U;
      uint8_t* unit = static_cast<uint8_t*>(
          CL_Enemy_Spawn(sq, static_cast<int32_t>(p0[0x20]), spawn_ent_00603790));
      if (unit) {
        wr_f32(unit, 0x754U, rd_f32(p0, 0x240U) + rd_f32(unit, 0x754U));
        unit[0x1d6] = 4U;
        unit[0x1d0] = 2U;
        unit[0x1d7] = 1U;
        unit[0x21] = static_cast<uint8_t>(rem - 1U);
        wr_u32(unit, 0x198U, 1U << (leg_id & 0x1fU));
        unit[0x1e13] = 0U;
        unit[0x1e14] = 0U;
        wr_u32(unit, 0x284U, rd_u32(p0, 0x284U));

        float local_pos[4] = {};
        CL_TempMat_Identity();
        CL_TempMat_MulRotY(rd_f32(p0, 0x744U));
        CL_TempMat_AddTranslation(reinterpret_cast<const float*>(p0 + 0x750U));
        const size_t vi = static_cast<size_t>(kFormationTbl_005999b0[iVar2].p1_idx) + static_cast<size_t>(static_cast<int8_t>(unit[0x21]));
        CL_TempMat_TransformVec4W(local_pos, kFormationVecs_00598cc0[(vi < 207U) ? vi : 0U]);
        CL_Stage_CheckWall(reinterpret_cast<float*>(unit + 0x750U), reinterpret_cast<const float*>(menu_slot_u8(0x00ad2e58U + iVar8)), local_pos, wall_wp);
        std::memcpy(unit + 0x224U, unit + 0x750U, 16U);
        if (leg_id == 7U) {
          CL_Thanatos_TeamRegister(unit);
        } else if (leg_id == 5U) {
          unit[0x21] = CL_GLOBAL_VAR(uint8_t, g_SpawnedUnitIdx_00959d10, 0x00959d10);
        }
        unit[0x1df9] = 1U;
        CL_Actor_SetState(unit, 0x10U);
        CL_Fx_SpawnLegionAura(reinterpret_cast<uint32_t*>(unit));
      }
      --rem;
    }
    return 1U;
  }

  if (mode == 2U) {
    uint8_t spawn_ent_00603790[16] = {
      0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0xffU, 0U, 0x80U, 7U, 0x40U, 0U
    };
    wr_u16(spawn_ent_00603790, 6U, static_cast<uint16_t>(cpc_slot));
    uint8_t* unit = static_cast<uint8_t*>(
        CL_Enemy_Spawn(sq, static_cast<int32_t>(p0[0x20]), spawn_ent_00603790));
    if (!unit) return 1U; // 0x50901e: test %esi,%esi; je 0x509518
    unit[0x1d6] = 4U;
    unit[0x1d0] = 2U;
    unit[0x1d7] = 2U;
    unit[0x1e13] = 0U;
    unit[0x1e14] = 0U;
    wr_f32(unit, 0x754U, rd_f32(p0, 0x240U) + rd_f32(unit, 0x754U));
    const size_t iVar2 = (static_cast<size_t>((mc30 >> (leg_id * 4U)) & 0x0fU) +
                          (static_cast<size_t>(p0[0x1e11]) + static_cast<size_t>(leg_id) * 2U) * 4U) & 0x3fU;
    CL_Mat4_Copy(unit + 0x750U, kFormationVecs_00598cc0[kFormationTbl_005999b0[iVar2].p0_idx]);
    unit[0x1df9] = 3U;
    std::memcpy(unit + 0x224U, unit + 0x750U, 16U);
    CL_Actor_SetState(unit, 0x10U);
    CL_Fx_SpawnAssistFx(reinterpret_cast<uint32_t*>(unit));
    return 1U;
  }

  if (mode != 0U) return 1U;

  CL_Gcs_QueueBanner(kBannerTbl_00599eb0[leg_id]);
  if (leg_id == 0U) {
    CL_Gcs_QueueBanner((*menu_slot_u8(0x00ad2e9bU) == 0U) ? 0x23U : 0x24U);
  } else if (leg_id == 2U) {
    if (*menu_slot_u8(0x00ad2e9bU) != 0U) CL_Gcs_QueueBanner(0x27U);
    CL_Gcs_QueueBanner(0x26U);
  } else if (leg_id == 4U) {
    if (*menu_slot_u8(0x00ad2e9bU) != 0U) CL_Gcs_QueueBanner(0x2cU);
  } else if (leg_id == 6U) {
    CL_Gcs_QueueBanner(0x29U);
  }

  *menu_slot_u8(0x00ad2e9fU + iVar8) = 0U;
  const size_t iVar2 = (static_cast<size_t>((mc30 >> (leg_id * 4U)) & 0x0fU) +
                        static_cast<size_t>(leg_id) * 8U) & 0x3fU;
  CL_Squad_ResetSlots(static_cast<uint8_t>(u7));
  const uint8_t n_units = static_cast<uint8_t>((kFormationTbl_005999b0[iVar2].meta >> 8U) & 0xffU);
  *menu_slot_u8(0x00ad2e92U + iVar8) = static_cast<uint8_t>(slot_sel);
  *menu_slot_u8(0x00ad2e93U + iVar8) = n_units;
  uint32_t rem = n_units;
  uint8_t spawn_ent_00603790[16] = {
    0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0xffU, 0U, 0U, 7U, 0x40U, 0U
  };
  while (rem != 0U) {
    wr_u16(spawn_ent_00603790, 6U, static_cast<uint16_t>(cpc_slot));
    spawn_ent_00603790[12] = yaw_rad_to_u8(rd_f32(p0, 0x744U));
    uint8_t* unit = static_cast<uint8_t*>(
        CL_Enemy_Spawn(sq, static_cast<int32_t>(p0[0x20]), spawn_ent_00603790));
    if (unit) {
      wr_f32(unit, 0x754U, rd_f32(p0, 0x240U) + rd_f32(unit, 0x754U));
      unit[0x1d6] = 4U;
      unit[0x1d0] = 2U;
      unit[0x1d7] = 0U;
      unit[0x21] = static_cast<uint8_t>(rem - 1U);
      wr_u32(unit, 0x198U, 1U << (leg_id & 0x1fU));
      CL_Squad_RegisterUnit(reinterpret_cast<uint32_t*>(unit));

      float local_pos[4] = {};
      CL_TempMat_Identity();
      CL_TempMat_MulRotY(rd_f32(p0, 0x744U));
      CL_TempMat_AddTranslation(reinterpret_cast<const float*>(p0 + 0x750U));
      const size_t vi = static_cast<size_t>(kFormationTbl_005999b0[iVar2].p2_idx) + static_cast<size_t>(static_cast<int8_t>(unit[0x21]));
      CL_TempMat_TransformVec4W(local_pos, kFormationVecs_00598cc0[(vi < 207U) ? vi : 0U]);
      CL_Stage_CheckWall(reinterpret_cast<float*>(unit + 0x750U), reinterpret_cast<const float*>(menu_slot_u8(0x00ad2e58U + iVar8)), local_pos, wall_wp);
      std::memcpy(unit + 0x224U, unit + 0x750U, 16U);
      std::memcpy(unit + 0x254U, unit + 0x750U, 16U);

      if ((kFormationTbl_005999b0[iVar2].meta & 1U) != 0U) {
        float dir20[4] = {};
        CL_Vec4_SubProxy(dir20, reinterpret_cast<const float*>(unit + 0x750U),
                         reinterpret_cast<const float*>(p0 + 0x750U));
        float f12 = CL_Vec3_Atan2XZ(dir20) + kPi;
        if (f12 > kPi) f12 -= 6.2831855f;
        wr_f32(unit, 0x744U, f12);
      }
      if (leg_id == 7U) {
        CL_Thanatos_TeamRegister(unit);
      }
      unit[0x1df9] = 0U;
      CL_Actor_SetState(unit, 0x10U);
      CL_Fx_SpawnLegionAura(reinterpret_cast<uint32_t*>(unit));
    }
    --rem;
  }
  wr_f32(sq, 0xa8U, rd_f32(p0, 0x744U));
  return 1U;
}

// ---------------------------------------------------------------------------
// 0x0047f8c0 FUN_0047f8c0 (CL_Player_LegionTick)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" uint32_t CL_CDECL CL_Player_LegionTick(void) {
  if (CL_GLOBAL_VAR(uint32_t, g_GameUpdatePhase, 0x00acad58) != 0U) return 0U;
  if (rd_u16(p0_u8(), 0x1ceU) != 0U) return 0U;

  CL_Player_CooldownClear();
  if (*menu_slot_u8(0x00ad2e91U) != 1U) return 0U;

  int16_t sp_wait = rd_i16(menu_slot_u8(0x00ad2e8eU), 0U);
  if (sp_wait != 0) {
    wr_i16(menu_slot_u8(0x00ad2e8eU), 0U, static_cast<int16_t>(sp_wait - 1));
  }

  if (*menu_slot_u8(0x00ad2eaaU) != 0U) {
    CL_Squad_Recall(p0_u8(), 0U);
    return 1U;
  }

  uint8_t* mc = mc_u8();
  if (mc[0x01] != 0U) return 0U;
  if (rd_i16(mc, 0x14U) >= 0) return 0U;

  wr_i16(mc, 0x14U, 0);
  CL_Gcs_QueueBanner(0x12U);
  const uint8_t sel = *menu_slot_u8(0x00ad2e92U);
  const uint8_t leg_id = mc[0x06U + sel];
  *menu_slot_u8(0x00ad2ecaU) |= static_cast<uint8_t>(1U << (leg_id & 31U));
  CL_Squad_Recall(p0_u8(), 0U);
  CL_Player_SetGuardWait(1U);
  CL_Fx_CreateSoulCrest(p0_u8());
  CL_Sound_PlaySe(0xf00, -1, -1, -1);
  CL_Pad_SetVibration(0x50, 0x5a, 0xff, -1, 0);
  CL_Overlay_SetFadeWords(0x3cU);
  *menu_slot_u8(0x00ad63cdU) = 0x3cU;
  return 1U;
}

// ---------------------------------------------------------------------------
// Player Action / Summon / Recall / Assist Dispatch & Substates
// ---------------------------------------------------------------------------

// 0x004530d0 FUN_004530d0 (CL_Player_TrySpecialAttack)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Player_TrySpecialAttack(void* actor_obj) {
  uint8_t* act = static_cast<uint8_t*>(actor_obj);
  if ((rd_u32(act, 0x1e74U) & cfg_btn_mask(0x08U)) == 0U) return 0U;
  if (act[0x1df7] == 0x10U && act[0x1df9] == 3U) return 0U;

  const uint8_t f91 = *menu_slot_u8(0x00ad2e91U);
  if (f91 == 1U) {
    if (act[0x1df6] != 0U) return 0U;
    act[0x1df9] = 4U;
    return 1U;
  }
  const uint8_t sel = mc_u8()[0x02];
  const uint8_t leg = mc_u8()[0x06U + sel];
  if (leg == 0xffU) return 0U;
  if (CL_Player_CheckLegionSp(act, 0, leg) != 0U) {
    act[0x1df9] = 0U;
    return 1U;
  }
  return 0U;
}

// 0x00453270 FUN_00453270 (CL_Player_TryAssistBtn)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Player_TryAssistBtn(void* actor_obj) {
  const uint8_t sel = mc_u8()[0x02];
  if (sel == 0xffU) return 0U;
  uint8_t* act = static_cast<uint8_t*>(actor_obj);
  if ((rd_u32(act, 0x1e74U) & cfg_btn_mask(0x02U)) == 0U) return 0U;
  if (*menu_slot_u8(0x00ad2e91U) == 1U || *menu_slot_u8(0x00ad2e8dU) != 0U) return 0U;
  const uint8_t leg = mc_u8()[0x06U + sel];
  if (leg == 0xffU) return 0U;
  if (CL_Player_CheckLegionSp(act, 1, leg) != 0U) {
    *menu_slot_u8(0x00ad2eb1U) = leg;
    act[0x1df9] = 1U;
    return 1U;
  }
  return 0U;
}

// 0x0047e320 FUN_0047e320 (CL_Player_TriggerForceAttack)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Player_TriggerForceAttack(void) {
  if (*menu_slot_u8(0x00ad2e8eU) != 0U) {
    return 0U;
  }
  *menu_slot_u8(0x00ad2e8eU) = 2U;
  *menu_slot_u8(0x00ad2e90U) = static_cast<uint8_t>(*menu_slot_u8(0x00ad2e90U) + 1U);
  *menu_slot_u8(0x00ad2e97U) = p0_u8()[0x1e11];
  const int16_t gauge = rd_i16(menu_slot_u8(0x00ad2ea4U), 0U);
  wr_i16(menu_slot_u8(0x00ad2ea6U), 0U, gauge);
  if (gauge < 0x96) {
    *menu_slot_u8(0x00ad2e96U) = (gauge > 0x4a) ? 1U : 0U;
    return 1U;
  }
  *menu_slot_u8(0x00ad2e96U) = static_cast<uint8_t>(((gauge > 299) ? 1U : 0U) + 2U);
  return 1U;
}

// 0x0044fc30 FUN_0044fc30 (CL_Player_BeginAssistCast)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Player_BeginAssistCast(void* actor_obj) {
  uint8_t* act = static_cast<uint8_t*>(actor_obj);
  *menu_slot_u8(0x00ad2e8dU) |= 0x10U;
  wr_u16(act, 0x1e08U, 6U);
  wr_u32(pwork_u8(0x00681354U), 0U, 0U);
  wr_u32(pwork_u8(0x00681320U), 0U, 0U);
  CL_Fx_SpawnAssistCrest(reinterpret_cast<uint32_t*>(act), 0U);
  act[0x18e] = 0U;
}

// 0x00453510 FUN_00453510 (CL_Player_TryAssistSummon)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Player_TryAssistSummon(void* actor_obj) {
  uint8_t* act = static_cast<uint8_t*>(actor_obj);
  const uint8_t* mc = mc_u8();
  const uint8_t sel = mc[0x02];
  if (sel != 0xffU &&
      (rd_u32(act, 0x1e74U) & cfg_btn_mask(0x02U)) != 0U &&
      *menu_slot_u8(0x00ad2e91U) != 1U &&
      *menu_slot_u8(0x00ad2e8dU) == 0U) {
    const int8_t leg_id = static_cast<int8_t>(mc[0x06U + sel]);
    if (leg_id != -1) {
      if (CL_Player_CheckLegionSp(act, 1U, static_cast<int32_t>(leg_id)) != 0U) {
        *menu_slot_u8(0x00ad2eb1U) = static_cast<uint8_t>(leg_id);
        act[0x1df9] = 1U;
        CL_Actor_SetState(act, 0x10U);
        return 1U;
      }
      CL_Gcs_QueueBanner(0x11U);
    }
  }
  return 0U;
}

// 0x00453160 FUN_00453160 (CL_Player_AssistAndLegionDispatch)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Player_AssistAndLegionDispatch(void* actor_obj) {
  uint8_t* act = static_cast<uint8_t*>(actor_obj);
  if (rd_i16(act, 0x1e0cU) <= 0) return;

  const uint32_t trig = rd_u32(act, 0x1e74U);
  if ((trig & cfg_btn_mask(0x06U)) != 0U &&
      rd_i16(act, 0x6a4U) != 0x20a &&
      rd_i16(act, 0x6a4U) != 0x20c) {
    if (CL_Handle_Resolve(rd_u32(menu_slot_u8(0x00ad2ea0U), 0U)) != nullptr && // 0x4531a7: test %eax,%eax; je 0x4531d6
        *menu_slot_u8(0x00ad2ec8U) == 0U) {
      wr_u16(pwork_u8(0x00681548U), 0U, 5U);
      CL_Actor_ResetMotionFields(menu_slot_u8(0x00ad2e58U));
      wr_u32(act, 0x1dd4U, rd_u32(act, 0x744U));
    }
  }
  if ((trig & cfg_btn_mask(0x02U)) != 0U && *menu_slot_u8(0x00ad2e91U) != 0U) {
    if (act[0x1df7] != 0x10U ||
        (act[0x1df9] != 4U &&
         (act[0x1df9] != 0U || rd_i16(act, 0x6a4U) != 0x224 || rd_i16(act, 0x6a8U) > 0x15))) {
      CL_Fx_SpawnForceCommandWave(act);
      CL_Sound_PlaySe(0x11d00U, -1, -1, -1);
      const uint8_t cur_leg = mc_u8()[0x06U + *menu_slot_u8(0x00ad2e92U)];
      if (cur_leg == 4U) {
        CL_Gcs_QueueBanner(0x2bU);
      }
      if (cur_leg != 2U) {
        CL_Player_TriggerForceAttack();
      }
    }
  }
}

// ---------------------------------------------------------------------------
// 0x0044fa70 FUN_0044fa70 (CL_Player_SubstateSummon)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Player_SubstateSummon(void* actor_obj) {
  uint8_t* act = static_cast<uint8_t*>(actor_obj);
  const int16_t frm = static_cast<int16_t>(rd_i16(act, 0x1e2U) + 1);
  wr_i16(act, 0x1e2U, frm);
  wr_i16(act, 0x1e08U, 0);
  if (CL_Player_CheckFall(act) != 0U) {
    return;
  }
  if (frm > 0x13) {
    wr_i16(act, 0x1e08U, 2);
  }

  switch (act[0x1da]) {
    case 0:
      wr_u16(act, 0x1deU, static_cast<uint16_t>(mc_u8()[0x02]));
      CL_Cpc_SetMotionClipBlend(act, 0x224U, 5U);
      *menu_slot_u8(0x00ad2eafU) = 0U;
      act[0x1da] = 1U;
      break;
    case 1:
      if (act[0x716] != 0U) {
        wr_i16(act, 0x1dcU, 0x0f);
        CL_Cpc_SetMotionClip(act, 0x226U);
        act[0x1da] = 2U;
      }
      break;
    case 2: {
      const int16_t dc = static_cast<int16_t>(rd_i16(act, 0x1dcU) - 1);
      wr_i16(act, 0x1dcU, dc);
      if (dc > 0) break;
      CL_Cpc_SetMotionClip(act, 0x228U);
      act[0x1da] = 3U;
    }
    /* fallthrough */
    case 3:
      if (static_cast<int32_t>(rd_u16(act, 0x6a6U) - 5U) < static_cast<int32_t>(rd_i16(act, 0x6a8U)) &&
          (CL_Player_CheckAttackTrigger(act) != 0U ||
           CL_Player_CheckJumpButton(act) != 0U ||
           CL_Player_CheckMoveTransition(act) != 0U)) {
        wr_i16(act, 0x1e08U, 0);
        return;
      }
      if (act[0x716] != 0U) {
        wr_i16(act, 0x1e08U, 0);
        CL_Actor_SetState(act, 0U);
        return;
      }
      break;
    default:
      break;
  }

  if (frm == 0x14) {
    CL_Fx_SpawnSummonRing(act);
    CL_Sound_PlayActorCatSe(8U, 0x22, reinterpret_cast<const float*>(act + 0x750U), act);
    CL_Fx_SpawnAssistCrest(reinterpret_cast<uint32_t*>(act), 1U);
    return;
  }
  if (frm == 0x15) {
    *menu_slot_u8(0x00ad2e91U) = 1U;
    CL_Squad_Summon(act, 0U, static_cast<uint32_t>(rd_i16(act, 0x1deU)));
    CL_Fx_CreateSoulCrest(act);
  }
}

// ---------------------------------------------------------------------------
// 0x00450cf0 / 0x00450dd0 (CL_Player_SubstateAssist)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Player_SubstateAssist(void* actor_obj) {
  uint8_t* act = static_cast<uint8_t*>(actor_obj);
  const uint8_t sub = act[0x1da];
  if (sub == 0U) {
    CL_Player_BeginAssistCast(act);
    CL_Cpc_SetMotionClip(act, 0x220U);
    CL_Player_SwitchLegionSlotAndSummon(act, 7U);
    act[0x1da] = 1U;
  } else {
    if (sub == 1U) {
      if (static_cast<int32_t>(rd_u16(act, 0x6a6U) - 0x1eU) < static_cast<int32_t>(rd_i16(act, 0x6a8U))) {
        *menu_slot_u8(0x00ad2e8dU) &= 0xefU;
        if (CL_Player_CheckAttackTrigger(act) != 0U) return;
        if (CL_Player_CheckJumpButton(act) != 0U) return;
        if (CL_Player_CheckMoveTransition(act) != 0U) return;
      }
      if (act[0x716] == 0U) goto check_fall;
      act[0x1da] = 2U;
    } else if (sub != 2U) {
      goto check_fall;
    }
    *menu_slot_u8(0x00ad2e8dU) &= 0xefU;
    CL_Actor_SetState(act, 0U);
  }
check_fall:
  if (CL_Player_CheckFall(act) != 0U) {
    *menu_slot_u8(0x00ad2e8dU) &= 0xefU;
  }
}

// ---------------------------------------------------------------------------
// 0x00451010 FUN_00451010 (CL_Player_SubstateForce)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Player_SubstateForce(void* actor_obj) {
  uint8_t* act = static_cast<uint8_t*>(actor_obj);
  wr_i16(act, 0x1e2U, static_cast<int16_t>(rd_i16(act, 0x1e2U) + 1));
  if (act[0x1da] == 0U) {
    CL_Cpc_SetMotionClip(act, 0x226U);
    act[0x1da] = 1U;
  } else if (act[0x716] != 0U || rd_i16(act, 0x1e2U) >= 0x18) {
    CL_Actor_SetState(act, 0U);
  }
}

// ---------------------------------------------------------------------------
// 0x00451290 FUN_00451290 (CL_Player_SubstateRecall)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Player_SubstateRecall(void* actor_obj) {
  static const uint16_t kRecallCancelWin_005c3d9c[12] = {
    16U, 0U, 0U, 0U, 45U, 0U, 46U, 28U, 28U, 20U, 28U, 22U
  };
  uint8_t* act = static_cast<uint8_t*>(actor_obj);
  wr_i16(act, 0x1e2U, static_cast<int16_t>(rd_i16(act, 0x1e2U) + 1));
  wr_i16(act, 0x1e08U, 2);
  if (act[0x1da] == 0U) {
    CL_Squad_Recall(act, 0U);
    CL_Player_SetGuardWait(0U);
    CL_Fx_CreateSoulCrest(act);
    act[0x1da] = 1U;
  }
  const uint8_t sub_idx = act[0x1df9];
  const uint16_t cancel_win = (sub_idx < 12U) ? kRecallCancelWin_005c3d9c[sub_idx] : 0U;
  if (static_cast<int32_t>(rd_u16(act, 0x6a6U) - cancel_win) <= static_cast<int32_t>(rd_i16(act, 0x6a8U))) {
    wr_i16(act, 0x1e08U, 0);
    if (CL_Player_CheckAttackTrigger(act) != 0U) return;
    if (CL_Player_CheckJumpButton(act) != 0U) return;
    if (CL_Player_CheckMoveTransition(act) != 0U) return;
  }
  if (act[0x716] != 0U) {
    CL_Actor_SetState(act, 0U);
  }
  if (CL_Player_CheckFall(act) != 0U) {
    wr_i16(act, 0x1e08U, 0);
  }
}

// ---------------------------------------------------------------------------
// Legion AI & State Machine (Guilt Y000..Y006 + Thanatos Y007..Y010)
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// 0x00457b80 FUN_00457b80 (CL_Legion_FollowTick)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Legion_FollowTick(void* actor_obj) {
  static const int16_t kWingsTiming_005c4650[4][5] = {
    {245,  4, 35, 25, 25},
    {335,  8, 35, 25, 25},
    {515, 16, 35, 25, 25},
    {605, 24, 35, 25, 25},
  };
  static const uint32_t kWingsDist_005c4678[4] = {
    0x40a00000U, 0x41200000U, 0x41a00000U, 0x41a00000U
  };
  uint8_t* act = static_cast<uint8_t*>(actor_obj);
  const uint32_t lv = (rd_u32(mc_u8(), 0x30U) >> 28U) & 3U;
  const uint8_t st = act[0x1da];
  if (*menu_slot_u8(0x00ad6384U) != 0U && st != 0U && st < 5U) {
    CL_Game_ClearTimeSlow();
    act[0x1da] = 8U;
  }
  switch (act[0x1da]) {
    case 0: {
      act[0x188] = 0U;
      CL_Thanatos_SetModeByte(1U);
      CL_Cpc_SetMotionClip(act, 0x212U);
      wr_f32(act, 0x744U, rd_f32(p0_u8(), 0x744U));
      wr_i16(act, 0x1e08U, -1);
      CL_Player_ZeroVel(act);
      act[0x900] = 0U;
      act[0x1df6] = 1U;
      *menu_slot_u8(0x00ad2e8dU) |= static_cast<uint8_t>(1U << (act[0x21] & 0x1fU));
      act[0x900] = 1U;
      wr_i16(act, 0x1e2U, 1);
      wr_i16(act, 0x1deU, 4);
      const size_t lv5c = static_cast<size_t>((rd_u32(mc_u8(), 0x2cU) >> 28U) & 3U);
      const int16_t dur = kWingsTiming_005c4650[lv5c][0];
      wr_i16(act, 0x1dcU, dur);
      CL_Game_SetTimeSlow(dur);
      CL_Sound_EnterPauseAudio(1);
      act[0x1da] = 1U;
      return;
    }
    case 1: {
      wr_i16(act, 0x1dcU, static_cast<int16_t>(rd_i16(act, 0x1dcU) - 1));
      int16_t a = static_cast<int16_t>(rd_i16(act, 0x1e2U) + rd_i16(act, 0x1deU));
      if (a > 0x80) a = 0x80;
      wr_i16(act, 0x1e2U, a);
      act[0x900] = static_cast<uint8_t>(a);
      if (act[0x716] != 0U) {
        CL_Cpc_SetMotionClipBlend(act, 0x214U, 0x1eU);
        wr_i16(act, 0x1e2U, 0);
        wr_i16(act, 0x1deU, kWingsTiming_005c4650[lv][2]);
        act[0x1da] = 2U;
      }
      return;
    }
    case 2: {
      wr_i16(act, 0x1dcU, static_cast<int16_t>(rd_i16(act, 0x1dcU) - 1));
      const int16_t n_nbr = static_cast<int16_t>(
          CL_Combat_ScanNeighborsInGrid(act, 0.001f, 256.0f, -1.0f));
      wr_i16(act, 0x1deU, static_cast<int16_t>(rd_i16(act, 0x1deU) - 1));
      wr_i16(act, 0x1e0U, n_nbr);
      if (rd_i16(act, 0x1deU) < 1) {
        float ang = wrap_pi_local(rd_f32(act, 0x744U) - 1.5707964f);
        const int16_t n_shots = kWingsTiming_005c4650[lv][1];
        const float back_vec[4] = {0.0f, 0.0f, -20.0f, 1.0f};
        float u9 = 0.0f;
        std::memcpy(&u9, &kWingsDist_005c4678[lv], 4U);
        int32_t seg = 0;
        for (int32_t i = 0; i < n_shots; ++i) {
          uint32_t tgt_h = 0U;
          if (n_nbr != 0) {
            tgt_h = rd_u32(pwork_u8(0x0068145cU), static_cast<size_t>(i % n_nbr) * 4U);
          }
          void* lock_tgt = CL_Handle_Resolve(rd_u32(menu_slot_u8(0x00ad2ea0U), 0U));
          if (lock_tgt) tgt_h = rd_u32(lock_tgt, 0U);
          else if (tgt_h != 0U) {
            uint8_t* tp = cl_ptr32_decode<uint8_t>(tgt_h);
            tgt_h = tp ? rd_u32(tp, 0U) : 0xffffffffU;
          } else {
            tgt_h = 0xffffffffU;
          }
          if (n_nbr == 0) tgt_h = 0xffffffffU;
          float pt10[4] = {};
          float pt20[4] = {};
          CL_TempMat_Identity();
          CL_TempMat_MulRotY(ang);
          CL_TempMat_AddTranslation(reinterpret_cast<const float*>(act + 0x750U));
          CL_TempMat_TransformVec4W(pt10, back_vec);
          CL_Stage_EvalFloor(pt20, pt10);
          CL_Vec3_SetLen(pt20, pt20, 1.0f);
          pt10[1] = pt20[3];
          ang = wrap_pi_local(ang + 3.1415927f / static_cast<float>(n_shots - 1));
          const float ang_spd = ((i & 1) != 0) ? 2.3561945f : 0.78539819f;
          const float pitch = (static_cast<float>(i) * 6.2831855f) / static_cast<float>(n_shots);
          CL_Fx_SpawnThanatosLaser(reinterpret_cast<uint32_t*>(act), tgt_h, pitch, ang_spd, u9, 0.0034906587f, seg, static_cast<int32_t>(lv));
          seg += 3;
        }
        act[0x188] = 1U;
        CL_Squad_TickVoiceTaunt(act, 1);
        act[0x1da] = 3U;
      }
      return;
    }
    case 3:
      wr_i16(act, 0x1dcU, static_cast<int16_t>(rd_i16(act, 0x1dcU) - 1));
      if (rd_i16(act, 0x1dcU) <= kWingsTiming_005c4650[lv][3]) {
        CL_Cpc_SetMotionClipBlend(act, 0x216U, 0x1eU);
        act[0x1da] = 4U;
        return;
      }
      CL_Squad_TickVoiceTaunt(act, 0);
      if (act[0x716] != 0U) {
        act[0x1da] = 2U;
        wr_i16(act, 0x1deU, kWingsTiming_005c4650[lv][2]);
      }
      return;
    case 4:
      if (rd_i16(act, 0x6a8U) != kWingsTiming_005c4650[lv][3]) return;
      act[0x1da] = 5U;
      /* fallthrough */
    case 5: {
      act[0x900] = 0x80U;
      wr_i16(act, 0x1e2U, 0x80);
      const int16_t fs = kWingsTiming_005c4650[lv][4];
      act[0x1da] = 6U;
      wr_i16(act, 0x1deU, static_cast<int16_t>(0x80 / (fs != 0 ? fs : 1)));
      return;
    }
    case 6: {
      int16_t a = static_cast<int16_t>(rd_i16(act, 0x1e2U) - rd_i16(act, 0x1deU));
      wr_i16(act, 0x1e2U, a);
      if (a < 1) {
        wr_i16(act, 0x1e2U, 1);
        act[0x1e10] = 2U;
        act[0x1da] = 7U;
      }
      act[0x900] = static_cast<uint8_t>(rd_i16(act, 0x1e2U));
      return;
    }
    case 7:
      CL_Sound_EnterPauseAudio(0);
      CL_Enemy_FreeAndDrop(act);
      *menu_slot_u8(0x00ad2e8dU) &= static_cast<uint8_t>(~(1U << (act[0x21] & 0x1fU)));
      return;
    case 8: {
      act[0x900] = 0x80U;
      wr_i16(act, 0x1e2U, 0x80);
      const int16_t fs = kWingsTiming_005c4650[lv][4];
      act[0x1da] = 6U;
      wr_i16(act, 0x1deU, static_cast<int16_t>(0x80 / (fs != 0 ? fs : 1)));
      return;
    }
  }
}

// ---------------------------------------------------------------------------
// 0x00467570 FUN_00467570 (CL_Legion_RecallFadeTick)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Legion_RecallFadeTick(void* actor_obj) {
  uint8_t* act = static_cast<uint8_t*>(actor_obj);
  wr_u16(act, 0x1e08U, 0x3cU);
  if (act[0x1da] == 0U) {
    act[0x188] = 0U;
    act[0x900] = 0U;
    act[0x1da] = 1U;
    CL_Player_ZeroVel(act);
    const uint8_t bit = static_cast<uint8_t>(1U << (act[0x21] & 0x1fU));
    *menu_slot_u8(0x00ad2e8dU) |= bit;
  } else if (act[0x1da] != 1U) {
    const uint8_t bit = static_cast<uint8_t>(1U << (act[0x21] & 0x1fU));
    CL_Enemy_FreeAndDrop(act);
    *menu_slot_u8(0x00ad2e8dU) &= static_cast<uint8_t>(~bit);
    return;
  }
  const uint8_t na = static_cast<uint8_t>(act[0x900] - 8U);
  act[0x900] = na;
  if (na == 0U) {
    act[0x900] = 1U;
    act[0x1e10] = 2U;
    act[0x1da] = static_cast<uint8_t>(act[0x1da] + 1U);
  }
}

// ---------------------------------------------------------------------------
// 0x00464650 FUN_00464650 (CL_Thanatos_SpawnIdle)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Thanatos_SpawnIdle(void* actor_obj) {
  uint8_t* act = static_cast<uint8_t*>(actor_obj);
  wr_u16(act, 0x1e08U, 0U);
  act[0x189] = 0U;
  act[0x18a] = 0U;
  CL_Player_ResetComboState(act);
  const int32_t dur = static_cast<int32_t>((CL_Rand16() & 0xffffU) % 0xb4U) + 0xb4;
  CL_Actor_ResetSubphaseFrame(act, dur);
  act[0x1df6] = 0U;
  CL_Player_ZeroVel(act);
  CL_Squad_SyncMotionClipMode(act);
  CL_Thanatos_SetModeByte(0U);
}

// ---------------------------------------------------------------------------
// 0x00466010 FUN_00466010 (CL_Thanatos_StrikeAttackSub)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Thanatos_StrikeAttackSub(void* actor_obj) {
  struct CLThAtkAnim_005c5058 { uint32_t clip; int32_t trigger_f; int32_t fade_f; };
  static const CLThAtkAnim_005c5058 kThAtk_005c5058[8] = {
    {512, 40, 40}, {514, 40, 40}, {516, 40, 40}, {518, 40, 40},
    {566, 40, 40}, {568, 40, 40}, {570, 40, 40}, {572, 40, 40},
  };
  uint8_t* act = static_cast<uint8_t*>(actor_obj);
  uint8_t* team_u = cl_ptr32_decode<uint8_t>(CL_Thanatos_GetWorkPtrSlot(1));
  uint8_t* tgt = static_cast<uint8_t*>(CL_Handle_Resolve(rd_u32(act, 0x284U)));

  switch (act[0x1db]) {
    case 0:
      act[0x1d1] = 0U;
      if (static_cast<int8_t>(*pwork_u8(0x006814ccU)) == 1) {
        act[0x1d1] = 1U;
        if (CL_Squad_FormationAdvance(act, 22500.0f, 0U) != 0U) return;
      }
      wr_i16(act, 0x1dcU, 0);
      team_u[0x1db] = 0U;
      act[0x1db] = 1U;
      /* fallthrough */
    case 1: {
      act[0x1e10] = 2U;
      wr_i16(act, 0x1e2U, rd_i16(act, 0x1dcU));
      if (act[0x1d1] != 0U) {
        wr_u16(act, 0x1e2U, static_cast<uint16_t>(CL_Rand16() & 3U));
      }
      if (!tgt) { // 0x4660d1: test %ebp,%ebp; jne 0x46613b
        act[0x1db] = 5U;
        break;
      }
      const uint32_t spec = CL_Enemy_IsSpecialAerialType(tgt);
      act[0x194] = (spec == 0U) ? 1U : 0U;
      act[0x188] = 1U;
      uint32_t d_a_ptr = rd_u32(act, 0x1e28U);
      uint32_t d_t_ptr = rd_u32(tgt, 0x1e28U);
      const float r_a = d_a_ptr ? rd_f32(cl_ptr32_decode<uint8_t>(d_a_ptr), 0U) : 0.0f;
      const float r_t = d_t_ptr ? rd_f32(cl_ptr32_decode<uint8_t>(d_t_ptr), 0U) : 0.0f;
      const float dist_r = r_t * 0.5f + r_a;

      uint32_t bone_ptr32 = rd_u32(tgt, 0x2e4U + static_cast<size_t>(tgt[0x1e33]) * 4U);
      uint8_t* bone = cl_ptr32_decode<uint8_t>(bone_ptr32);
      float tpos[4] = {};
      if (bone) CL_TempMat_Load(reinterpret_cast<const float*>(bone + 0xc0U));
      CL_Color_UnpackSignedBytesToVec4(tpos, rd_u32(tgt, 0x1e30U));
      CL_TempMat_TransformVec3Mat(tpos, tpos);

      const float deg_ang = static_cast<float>(rd_i16(act, 0x1dcU)) * 90.0f * 0.017453292f;
      float loc10[4] = { std::cos(deg_ang) * dist_r, 0.0f, std::sin(deg_ang) * dist_r, 1.0f };
      tpos[1] += 8.0f;
      CL_TempMat_Identity();
      CL_TempMat_MulRotY(rd_f32(tgt, 0x744U));
      CL_TempMat_AddTranslation(tpos);
      float w30[4] = {};
      CL_TempMat_TransformVec4W(w30, loc10);

      float* ap = reinterpret_cast<float*>(act + 0x750U);
      if (CL_Enemy_IsSpecialAerialType(tgt) == 0U) {
        const uint16_t slot = rd_u16(act, 0x1ceU);
        const float* wp = (slot >= 0x20U && slot <= 0x2aU) ? kLegionWallParams[slot - 0x20U] : kLegionWallParams[0];
        CL_Stage_CheckWall(ap, ap, w30, wp);
      } else {
        std::memcpy(ap, w30, 16U);
      }
      std::memcpy(act + 0x224U, ap, 16U);
      CL_Vec4_SubProxy(w30, ap, tpos);
      w30[1] = 0.0f;
      float ayaw = CL_Vec3_Atan2XZ(w30);
      if (ayaw < -3.1415927f) ayaw = -3.1415927f;
      else if (ayaw > 3.1415927f) ayaw = 3.1415927f;
      wr_f32(act, 0x744U, ayaw);
      wr_f32(act, 0x1dd4U, ayaw);
      act[0x900] = 1U;
      wr_i16(act, 0x1deU, 1);
      const size_t kidx = (static_cast<size_t>(rd_i16(act, 0x1e2U)) + static_cast<size_t>(act[0x1d1]) * 4U) & 7U;
      const int32_t half_f = kThAtk_005c5058[kidx].fade_f / 2;
      wr_i16(act, 0x1e0U, static_cast<int16_t>(0x80 / (half_f != 0 ? half_f : 1)));
      CL_Cpc_SetMotionClip(act, kThAtk_005c5058[kidx].clip);
      act[0x1db] = 2U;
      break;
    }
    case 2: {
      int16_t a = static_cast<int16_t>(rd_i16(act, 0x1deU) + rd_i16(act, 0x1e0U));
      wr_i16(act, 0x1deU, a);
      if (a > 0x7f) {
        wr_i16(act, 0x1deU, 0x80);
        act[0x1db] = 3U;
      }
      act[0x900] = static_cast<uint8_t>(rd_i16(act, 0x1deU));
      break;
    }
    case 3: {
      if (act[0x1d1] == 1U && CL_Squad_FormationAdvance(act, 22500.0f, 0U) != 0U) return;
      const size_t kidx = (static_cast<size_t>(rd_i16(act, 0x1e2U)) + static_cast<size_t>(act[0x1d1]) * 4U) & 7U;
      if (static_cast<int32_t>(rd_i16(act, 0x6a8U)) == kThAtk_005c5058[kidx].trigger_f) {
        act[0x194] = 0U;
        act[0x188] = 0U;
        act[0x1e10] = 2U;
        act[0x1db] = 4U;
        team_u[0x1db] = 1U;
      }
      break;
    }
    case 4: {
      const int16_t cnt = static_cast<int16_t>(rd_i16(act, 0x1dcU) + 1);
      wr_i16(act, 0x1dcU, cnt);
      act[0x1e10] = 2U;
      if (cnt < static_cast<int16_t>(rd_i16(pwork_u8(0x006814ccU), 0U)) && tgt != nullptr) { // 0x46645c: test %ebp,%ebp; je 0x4660d5
        act[0x1db] = 1U;
      } else {
        act[0x1db] = 5U;
      }
      break;
    }
    case 5:
      act[0x1e10] = 2U;
      if (team_u[0x1db] != 0U) break;
      act[0x194] = 1U;
      act[0x188] = 1U;
      CL_Squad_TeleportNextToPlayer(act);
      if (*menu_slot_u8(0x00ad2e9bU) == 0U) {
        if (rd_u16(act, 0x6a4U) != 0x2aU) CL_Cpc_SetMotionClip(act, 0x2aU);
      } else if (*menu_slot_u8(0x00ad2e9bU) == 1U && rd_u16(act, 0x6a4U) != 0U) {
        CL_Cpc_SetMotionClip(act, 0U);
      }
      act[0x900] = 1U;
      wr_i16(act, 0x1e2U, 1);
      wr_i16(act, 0x1deU, 6);
      act[0x1db] = 6U;
      break;
    case 6: {
      int16_t a = static_cast<int16_t>(rd_i16(act, 0x1e2U) + rd_i16(act, 0x1deU));
      wr_i16(act, 0x1e2U, a);
      if (a > 0x7f) {
        wr_i16(act, 0x1e2U, 0x80);
        act[0x1db] = 7U;
      }
      act[0x900] = static_cast<uint8_t>(rd_i16(act, 0x1e2U));
      break;
    }
    case 7:
      CL_Actor_SetState(act, 0U);
      return;
  }

  const uint8_t tc = team_u[0x1db];
  if (tc == 0U) {
    wr_i16(team_u, 0x1e08U, -1);
    team_u[0x188] = 0U;
    team_u[0x1f] |= 0x80U;
    team_u[0x189] = 0xffU;
    team_u[0x18a] = 0xffU;
    team_u[0x194] = 0U;
    team_u[0x1e10] = 2U;
  } else if (tc == 1U) {
    std::memcpy(team_u + 0x750U, act + 0x750U, 16U);
    std::memcpy(team_u + 0x740U, act + 0x740U, 16U);
    CL_Cpc_SetMotionClip(team_u, rd_u16(act, 0x6a4U));
    CL_Cpc_StepMotionTime(team_u, 0U, static_cast<float>(rd_i16(act, 0x6a8U)), 0);
    wr_i16(team_u, 0x1e08U, -1);
    team_u[0x900] = 0x80U;
    wr_i16(team_u, 0x1deU, 0x80);
    const size_t kidx = (static_cast<size_t>(rd_i16(act, 0x1e2U)) + static_cast<size_t>(act[0x1d1]) * 4U) & 7U;
    const int32_t fd = kThAtk_005c5058[kidx].fade_f;
    team_u[0x1db] = 2U;
    wr_i16(team_u, 0x1e0U, static_cast<int16_t>(0x80 / (fd != 0 ? fd : 1)));
  } else if (tc == 2U) {
    int16_t a = static_cast<int16_t>(rd_i16(team_u, 0x1deU) - rd_i16(team_u, 0x1e0U));
    wr_i16(team_u, 0x1deU, a);
    if (a < 1) {
      wr_i16(team_u, 0x1deU, 1);
      team_u[0x1e10] = 2U;
      team_u[0x1db] = 0U;
    }
    team_u[0x900] = static_cast<uint8_t>(rd_i16(team_u, 0x1deU));
  }
}

// ---------------------------------------------------------------------------
// 0x00466680 FUN_00466680 (CL_Thanatos_StrikeAttack)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Thanatos_StrikeAttack(void* actor_obj) {
  uint8_t* act = static_cast<uint8_t*>(actor_obj);
  uint8_t* team_u = cl_ptr32_decode<uint8_t>(CL_Thanatos_GetWorkPtrSlot(1));
  uint32_t* tgt = static_cast<uint32_t*>(CL_Handle_Resolve(rd_u32(act, 0x284U)));
  uint32_t* lock_tgt = static_cast<uint32_t*>(CL_Handle_Resolve(rd_u32(menu_slot_u8(0x00ad2ea0U), 0U)));
  if (lock_tgt) tgt = lock_tgt;

  const uint8_t st = act[0x1da];
  if (st == 0U) {
    if (!tgt) { // 0x466785: test %ebp,%ebp; jne 0x466798
      CL_Actor_SetState(act, 0U);
      return;
    }
    wr_u32(act, 0x284U, *tgt);
    act[0x1df6] = 1U;
    team_u[0x1e10] = 2U;
    CL_Thanatos_TeamSubSet(act, 0);
    CL_Thanatos_SetModeByte(1U);
    act[0x1da] = 1U;
    return;
  }
  if (st == 1U) {
    team_u[0x1e10] = 2U;
    CL_Sound_PlayActorBoneSe(0x270f00U, act, 0, 0U);
    act[0x188] = 0U;
    act[0x900] = 0x80U;
    wr_i16(act, 0x1e2U, 0x80);
    wr_i16(act, 0x1deU, 6);
    act[0x1da] = 2U;
  } else if (st != 2U) {
    CL_Thanatos_StrikeAttackSub(act);
    return;
  }
  team_u[0x1e10] = 2U;
  wr_i16(act, 0x1e2U, static_cast<int16_t>(rd_i16(act, 0x1e2U) - rd_i16(act, 0x1deU)));
  if (rd_i16(act, 0x1e2U) < 2) {
    wr_i16(act, 0x1e2U, 1);
    act[0x194] = 0U;
    act[0x188] = 0U;
    act[0x1e10] = 2U;
    act[0x1db] = 0U;
    *pwork_u8(0x006814ccU) = 1U;
    CL_Squad_SetUnitCooldownAndClearTarget(act);
    act[0x1da] = 3U;
  }
  act[0x900] = static_cast<uint8_t>(rd_i16(act, 0x1e2U));
}

// ---------------------------------------------------------------------------
// 0x00465db0 FUN_00465db0 (CL_Legion_DispatchSub)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" uint32_t CL_CDECL CL_Legion_DispatchSub(void* actor_obj) {
  uint8_t* act = static_cast<uint8_t*>(actor_obj);
  if (CL_Player_CheckFall(act) != 0U) return 1U;
  if (*menu_slot_u8(0x00ad6384U) != 0U) return 1U;
  CL_Legion_StepMoveToGoal(act, 0.0008f, 0.9f, 0.9f);
  CL_Legion_SteerYaw(act, 7);
  if (CL_Legion_CheckFollowTrigger(act) != 0U) return 1U;
  if (CL_Squad_FormationAdvance(act, 1024.0f, 1U) != 0U) return 1U;
  if (CL_Squad_AutoSelectTarget(act) != 0U) return 1U;
  if (CL_Legion_CheckTeleportToPlayer(act) != 0U) return 1U;
  CL_Squad_SyncMotionClipMode(act);
  return 0U;
}

// 0x00457610 FUN_00457610 (CL_Thanatos_CloneFadeStep_00457610)
// Disassembly: 0x00457610..0x004577ff
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Thanatos_CloneFadeStep_00457610(void* actor_obj) {
  (void)actor_obj;
  static const int16_t kCloneFrameOff_005c4640[16] = {
      -4, -4, -8, -4, -1, -1, 14, 10, 245, 4, 35, 25, 25, 335, 8, 35
  };
  uint8_t* team = cl_ptr32_decode<uint8_t>(rd_u32(pwork_u8(0x00681410U), 0U));
  uint8_t* u1 = cl_ptr32_decode<uint8_t>(rd_u32(team, 4U));
  uint8_t* u0 = cl_ptr32_decode<uint8_t>(rd_u32(team, 0U));
  wr_i16(u1, 0x1e08U, -1);
  const uint8_t step = team[0x28];
  if (step == 0U) {
    u1[0x1e10] = 2U;
    std::memcpy(u1 + 0x750U, u0 + 0x750U, 16U);
    std::memcpy(u1 + 0x224U, u1 + 0x750U, 16U);
    std::memcpy(u1 + 0x740U, u0 + 0x740U, 16U);
    u1[0x188] = 0U;
    u1[0x194] = 0U;
    const uint16_t clip = rd_u16(u0, 0x6a4U);
    if (rd_u16(u1, 0x6a4U) != clip) {
      CL_Cpc_SetMotionClip(u1, clip);
    }
    int32_t f = static_cast<int32_t>(rd_i16(u0, 0x6a8U));
    if (f < 0) f = 0;
    const uint32_t lv =
        (rd_u32(CL_GLOBAL_PTR(uint32_t, g_MissionConfigWork, 0x00ad9b30), 0x30U) >> 28U) & 0xfU;
    const int32_t max_f = static_cast<int32_t>(rd_u16(u0, 0x6a6U));
    f += static_cast<int32_t>(kCloneFrameOff_005c4640[lv]);
    if (f > max_f) {
      f += (-1 - max_f);
    }
    if (f < 0) {
      f = max_f - f;
    }
    CL_Cpc_StepMotionTime(u1, 0U, static_cast<float>(f), 0);
    CL_Cpc_EnableLayer(u1 + 0x2e4U, 0U);
    CL_Cpc_EnableLayer(u1 + 0x2e4U, 1U);
    team = cl_ptr32_decode<uint8_t>(rd_u32(pwork_u8(0x00681410U), 0U));
    wr_i16(team, 0x32U, 0x70);
    wr_i16(team, 0x2cU, static_cast<int16_t>(0x70 / static_cast<int32_t>(rd_i16(team, 0x3aU))));
    team[0x28] = 1U;
  } else if (step == 1U) {
    const int16_t rem = static_cast<int16_t>(rd_i16(team, 0x32U) - rd_i16(team, 0x2cU));
    wr_i16(team, 0x32U, rem);
    if (rem <= 1) {
      wr_i16(team, 0x32U, 1);
      team[0x28] = 2U;
    }
    u1[0x900] = static_cast<uint8_t>(rd_i16(team, 0x32U));
  } else if (step == 2U) {
    u1[0x1e10] = 2U;
    CL_Cpc_DisableLayer(u1 + 0x2e4U, 0U);
    CL_Cpc_DisableLayer(u1 + 0x2e4U, 1U);
    team = cl_ptr32_decode<uint8_t>(rd_u32(pwork_u8(0x00681410U), 0U));
    wr_i16(team, 0x3aU, rd_i16(team, 0x38U));
    wr_i16(team, 0x3cU, rd_i16(team, 0x36U));
    team[0x34] = 0U;
  }
}

// 0x00457550 FUN_00457550 (CL_Thanatos_CloneSyncTick_00457550)
// Disassembly: 0x00457550..0x00457600
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Thanatos_CloneSyncTick_00457550(void* actor_obj) {
  uint8_t* team = cl_ptr32_decode<uint8_t>(rd_u32(pwork_u8(0x00681410U), 0U));
  uint8_t* u0 = cl_ptr32_decode<uint8_t>(rd_u32(team, 0U));
  uint8_t* u1 = cl_ptr32_decode<uint8_t>(rd_u32(team, 4U));
  if (!u0 || !u1 || team[0x35] != 0U) return; // 0x45755a: test %edx,%edx; je 0x457600
  if (team[0x34] == 1U) {
    CL_Thanatos_CloneFadeStep_00457610(actor_obj);
    return;
  }
  u1[0x1e10] = 2U;
  const int16_t tgt_clip = rd_i16(team, 0x3eU);
  if (tgt_clip >= 0) {
    if (static_cast<int32_t>(tgt_clip) != static_cast<int32_t>(rd_u16(u0, 0x6a4U))) return;
    if (rd_i16(team, 0x40U) != rd_i16(u0, 0x6a8U)) return;
    team[0x34] = 1U;
    team[0x28] = 0U;
    return;
  }
  const int16_t cnt = rd_i16(team, 0x3cU);
  if (cnt > 0) {
    const int16_t next = static_cast<int16_t>(cnt - 1);
    wr_i16(team, 0x3cU, next);
    if (next == 0) {
      wr_i16(team, 0x3cU, rd_i16(team, 0x36U));
      team[0x34] = 1U;
      team[0x28] = 0U;
    }
  }
}

// 0x004652c0 FUN_004652c0 (CL_Thanatos_Slot0Tick_004652c0)
// Disassembly: 0x004652c0..0x004652d5
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Thanatos_Slot0Tick_004652c0(void* actor_obj) {
  CL_Enemy_TickCore_004779e0(actor_obj);
  CL_Thanatos_CloneSyncTick_00457550(actor_obj);
}

// 0x004652e0 FUN_004652e0 (CL_Thanatos_Slot1Hide_004652e0)
// Disassembly: 0x004652e0..0x00465304
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Thanatos_Slot1Hide_004652e0(void* actor_obj) {
  uint8_t* act = static_cast<uint8_t*>(actor_obj);
  wr_i16(act, 0x1e08U, -1);
  act[0x1f] |= 0x80U;
  act[0x189] = 0xffU;
  act[0x18a] = 0xffU;
}

// 0x00465310 FUN_00465310 (CL_Thanatos_TickMain)
// Disassembly: 0x00465310..0x00465346, dispatch table 0x005c4ed0[0..13]
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Thanatos_TickMain(void* actor_obj) {
  uint8_t* act = static_cast<uint8_t*>(actor_obj);
  const uint8_t st = act[0x1d8];
  if (st == 0U) {
    act[0x1e13] = 0U;
    act[0x1d8] = 1U;
  } else if (st != 1U) {
    return;
  }
  switch (static_cast<int8_t>(act[0x21])) {
    case 0:  CL_Thanatos_Slot0Tick_004652c0(act); break;
    case 1:  CL_Thanatos_Slot1Hide_004652e0(act); break;
    case 2:  CL_Thanatos_SpawnIdle(act); break;
    case 3:  CL_Enemy_State1_TurnInit_B(act); break;
    case 4:  CL_Enemy_State2_WalkInit(act); break;
    case 5:  CL_Enemy_State3_RunInit_B(act); break;
    case 6:  CL_Enemy_State4_JumpInit(act); break;
    case 7:  CL_Enemy_State5_LandInit(act); break;
    case 8:  CL_NoOpLog(); break;
    case 9:  CL_Enemy_State7_Init(act); break;
    case 10: CL_Enemy_State8_Init(act); break;
    case 11: CL_Enemy_State9_FallInit(act); break;
    case 12: CL_Enemy_State10_DownInit(act); break;
    case 13: CL_Enemy_State11_DownInit(act); break;
    default: break;
  }
}

// 0x00457500 FUN_00457500 (CL_Squad_ClearUnitTargetHandle)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Squad_ClearUnitTargetHandle(uint8_t* unit) {
  const int32_t slot = static_cast<int8_t>(unit[0x21]);
  wr_u32(pwork_u8(0x0068138cU), static_cast<size_t>(slot) * 0x10U, 0U);
}

// 0x004573b0 FUN_004573b0 (CL_Squad_SetUnitCooldownAndClearTarget)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Squad_SetUnitCooldownAndClearTarget(uint8_t* unit) {
  CL_Squad_ClearUnitTargetHandle(unit);
  const int32_t leg_id = static_cast<int8_t>(*pwork_u8(0x00681381U));
  const int32_t slot = static_cast<int8_t>(unit[0x21]);
  const int16_t base_cd = static_cast<int16_t>(static_cast<int32_t>(kLegionScan_005c4590[leg_id][3]));
  wr_i16(pwork_u8(0x00681390U), static_cast<size_t>(slot) * 0x10U,
         static_cast<int16_t>(base_cd + slot * 2));
}

// 0x004573f0 FUN_004573f0 (CL_Squad_ResetUnitAttackTimer)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Squad_ResetUnitAttackTimer(uint8_t* unit) {
  const int32_t slot = static_cast<int8_t>(unit[0x21]);
  wr_i16(pwork_u8(0x00681390U), static_cast<size_t>(slot) * 0x10U,
         static_cast<int16_t>(slot << 1));
}

// 0x00457410 FUN_00457410 (CL_Squad_TickUnitAttackTimer)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Squad_TickUnitAttackTimer(uint8_t* unit) {
  const size_t off = static_cast<size_t>(static_cast<int8_t>(unit[0x21])) * 0x10U;
  const int16_t cur = rd_i16(pwork_u8(0x00681390U), off);
  if (cur < 1) return 0U;
  wr_i16(pwork_u8(0x00681390U), off, static_cast<int16_t>(cur - 1));
  return 1U;
}

// 0x00457440 FUN_00457440 (CL_Squad_CanUnitTargetHandle)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t CL_CDECL CL_Squad_CanUnitTargetHandle(uint8_t* unit, uint32_t tgt_handle) {
  static const uint8_t kLegionTargetCap_005c4584[12] = {
    2U, 2U, 2U, 1U, 1U, 2U, 2U, 1U, 1U, 1U, 1U, 0U
  };
  if (CL_Handle_Resolve(tgt_handle) == nullptr) { // 0x45744e: test %eax,%eax; jne 0x457463
    CL_Squad_ClearUnitTargetHandle(unit);
    return 0U;
  }
  const int8_t leg_id = static_cast<int8_t>(*pwork_u8(0x00681381U));
  const uint32_t mc30 = rd_u32(mc_u8(), 0x30U);
  const uint32_t lv = (mc30 >> (static_cast<uint32_t>(leg_id * 4) & 0x1fU)) & 0x0fU;
  int32_t max_lock = static_cast<int32_t>(lv > 1U ? 1U : 0U) +
                     static_cast<int32_t>(kLegionTargetCap_005c4584[leg_id]);
  if (tgt_handle == rd_u32(menu_slot_u8(0x00ad2ea0U), 0U)) {
    max_lock *= 2;
  }
  const int32_t n_units = static_cast<int8_t>(*pwork_u8(0x00681380U));
  int32_t used = 0;
  for (int32_t i = 0; i < n_units; ++i) {
    if (rd_u32(pwork_u8(0x0068138cU), static_cast<size_t>(i) * 0x10U) == tgt_handle) {
      ++used;
    }
  }
  return (used < max_lock) ? 1U : 0U;
}

// 0x004574c0 FUN_004574c0 (CL_Squad_AssignUnitTargetHandle)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Squad_AssignUnitTargetHandle(uint8_t* unit, uint32_t tgt_handle) {
  if (CL_Squad_CanUnitTargetHandle(unit, tgt_handle) == 0U) {
    return 0U;
  }
  const int32_t slot = static_cast<int8_t>(unit[0x21]);
  wr_u32(pwork_u8(0x0068138cU), static_cast<size_t>(slot) * 0x10U, tgt_handle);
  return 1U;
}

// 0x00457520 FUN_00457520 (CL_Enemy_IsSpecialAerialType)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Enemy_IsSpecialAerialType(const uint8_t* act) {
  const int16_t id = rd_i16(act, 0x1ceU);
  if (id == 0x17 || id == 0x1e || id == 0x1c || id == 0x12) {
    return 1U;
  }
  return 0U;
}

// 0x00508f40 FUN_00508f40 (CL_Legion_GetModelSlotById)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Legion_GetModelSlotById(int32_t id) {
  static const uint32_t kModelSlots_00603764[15] = {
    0U, 1U, 2U, 3U, 4U, 5U, 6U, 7U, 7U, 7U, 7U, 0U, 0U, 0x00ff0000U, 0x00400700U
  };
  if (id >= 0 && id < 15) {
    return kModelSlots_00603764[id];
  }
  if (id >= 15 && id < 63) {
    uint32_t raw = 0U;
    std::memcpy(&raw, CL_GLOBAL_PTR(float, g_StageLightTemplate, 0x006037a0) + (id - 15), 4U);
    return raw;
  }
  return 0U;
}

// 0x004583e0 FUN_004583e0 (CL_Squad_SyncMotionClipMode)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Squad_SyncMotionClipMode(uint8_t* act) {
  const uint8_t mode = *menu_slot_u8(0x00ad2e9bU);
  if (mode == 0U) {
    if (rd_i16(act, 0x6a4U) != 0x2a) {
      CL_Cpc_SetMotionClipBlend(act, 0x2aU, 0x1eU);
    }
  } else if (mode == 1U && rd_i16(act, 0x6a4U) != 0) {
    CL_Cpc_SetMotionClipBlend(act, 0U, 0x1eU);
  }
}

// 0x004571e0 FUN_004571e0 (CL_Squad_AutoSelectTarget)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Squad_AutoSelectTarget(uint8_t* unit) {
  wr_u32(unit, 0x284U, 0U);
  if (*menu_slot_u8(0x00ad2e9bU) != 0U) {
    CL_Squad_ClearUnitTargetHandle(unit);
    CL_Squad_ResetUnitAttackTimer(unit);
    return 0U;
  }
  if (CL_Squad_TickUnitAttackTimer(unit) != 0U) {
    return 0U;
  }
  CL_Squad_ResetUnitAttackTimer(unit);
  CL_Squad_ClearUnitTargetHandle(unit);
  const uint32_t lock_h = rd_u32(menu_slot_u8(0x00ad2ea0U), 0U);
  wr_u32(unit, 0x284U, lock_h);
  const int8_t leg_id = static_cast<int8_t>(*pwork_u8(0x00681381U));
  if (CL_Handle_Resolve(lock_h) == nullptr && // 0x45723b: test %eax,%eax; jne 0x457293
      CL_Combat_FindTargetInRangeIfTileValid(unit, 0.01f, kLegionScan_005c4590[leg_id][0], -1.0f) != 0U) {
    const uint8_t* cand_slots = CL_GLOBAL_PTR(uint8_t, g_WallColScratch, 0x00b1db48) + 0x48U;
    for (int32_t i = 0; i < 4; ++i) {
      const uint32_t p32 = rd_u32(cand_slots, static_cast<size_t>(i) * 8U);
      if (p32 != 0U) {
        const uint8_t* cand = cl_ptr32_decode<uint8_t>(p32);
        const uint32_t ch = cand ? rd_u32(cand, 0U) : 0U;
        wr_u32(unit, 0x284U, ch);
        if (CL_Squad_CanUnitTargetHandle(unit, ch) != 0U) break;
      }
    }
  }
  const uint32_t sel_h = rd_u32(unit, 0x284U);
  uint8_t* tgt = reinterpret_cast<uint8_t*>(CL_Handle_Resolve(sel_h));
  if (tgt != nullptr) { // 0x4572a4: test %edi,%edi; je 0x457208
    if (CL_Enemy_IsSpecialAerialType(tgt) == 0U &&
        kLegionScan_005c4590[leg_id][1] < CL_Math_Fabs(rd_f32(unit, 0x754U) - rd_f32(tgt, 0x754U))) {
      return 0U;
    }
    if (CL_Squad_AssignUnitTargetHandle(unit, sel_h) != 0U) {
      unit[0x1df9] = static_cast<uint8_t>(static_cast<int32_t>(kLegionScan_005c4590[leg_id][2]));
      CL_Actor_SetState(unit, 0x10U);
      return 1U;
    }
  }
  return 0U;
}

// 0x00508380 FUN_00508380 (CL_Combat_ClearQueueSlots)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Combat_ClearQueueSlots(void) {
  wr_u32(menu_slot_u8(0x00ad619cU), 0U, 0U);
  wr_u32(menu_slot_u8(0x00ad6198U), 0U, 0U);
  wr_u32(menu_slot_u8(0x00ad6194U), 0U, 0U);
  wr_u16(menu_slot_u8(0x00ad61b6U), 0U, 0U);
}

// 0x00457a40 FUN_00457a40 (CL_Thanatos_GetWorkPtrSlot)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Thanatos_GetWorkPtrSlot(int32_t idx) {
  const uint8_t* team = cl_ptr32_decode<uint8_t>(rd_u32(pwork_u8(0x00681410U), 0U));
  return team ? rd_u32(team, static_cast<size_t>(idx) * 4U) : 0U;
}

// 0x00457a50 FUN_00457a50 (CL_Thanatos_SetModeByte)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Thanatos_SetModeByte(uint8_t val) {
  uint8_t* team = cl_ptr32_decode<uint8_t>(rd_u32(pwork_u8(0x00681410U), 0U));
  if (team) team[0x35] = val;
}

// 0x00457340 FUN_00457340 (CL_Squad_ResetSlots)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Squad_ResetSlots(uint8_t legion_id) {
  std::memset(pwork_u8(0x00681388U), 0, 0x20U * 4U);
  *pwork_u8(0x00681380U) = 0xffU;
  *pwork_u8(0x00681381U) = legion_id;
}

// 0x00457370 FUN_00457370 (CL_Squad_RegisterUnit)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Squad_RegisterUnit(const uint32_t* unit_p) {
  const uint8_t* unit = reinterpret_cast<const uint8_t*>(unit_p);
  const int32_t idx = static_cast<int8_t>(unit[0x21]);
  wr_u32(pwork_u8(0x00681388U), static_cast<size_t>(idx) * 16U, unit_p[0]);
  wr_u16(pwork_u8(0x00681390U), static_cast<size_t>(idx) * 16U, static_cast<uint16_t>(idx * 2));
  *pwork_u8(0x00681380U) = static_cast<uint8_t>(*pwork_u8(0x00681380U) + 1U);
}

// 0x00457920 FUN_00457920 (CL_Squad_SetFormationBounds)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Squad_SetFormationBounds(
    uint32_t unused, int16_t a, int16_t b, int16_t c, int16_t d) {
  (void)unused;
  uint8_t* team = cl_ptr32_decode<uint8_t>(rd_u32(pwork_u8(0x00681410U), 0U));
  wr_u16(team, 0x3eU, static_cast<uint16_t>(a));
  wr_u16(team, 0x40U, static_cast<uint16_t>(b));
  wr_u16(team, 0x3cU, static_cast<uint16_t>(c));
  wr_u16(team, 0x36U, static_cast<uint16_t>(c));
  wr_u16(team, 0x3aU, static_cast<uint16_t>(d));
  wr_u16(team, 0x38U, static_cast<uint16_t>(d));
}

// 0x00458120 FUN_00458120 (CL_Squad_TickVoiceTaunt)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Squad_TickVoiceTaunt(void* act, int32_t reset) {
  static const int16_t kTauntDelayTbl_005c4648[16] = {
    -1, -1, 14, 10, 245, 4, 35, 25, 25, 335, 8, 35, 25, 25, 515, 16
  };
  if (reset != 0) {
    wr_u32(pwork_u8(0x0068140cU), 0U, 0U);
    wr_u16(pwork_u8(0x0068140aU), 0U, 0U);
    wr_u16(pwork_u8(0x00681408U), 0U, 0U);
    wr_u16(pwork_u8(0x0068140eU), 0U, 0U);
  }
  const int16_t state = rd_i16(pwork_u8(0x0068140eU), 0U);
  const uint32_t kind_idx = rd_u32(mc_u8(), 0x30U) >> 28U;
  if (state == 0) {
    const uint16_t alt = rd_u16(pwork_u8(0x0068140aU), 0U);
    CL_Sound_PlayActorBoneSe(0x270900U + ((alt != 0U) ? 0x100U : 0U), act, 0, 0U);
    wr_u16(pwork_u8(0x0068140aU), 0U, static_cast<uint16_t>(alt ^ 1U));
    const int16_t delay = kTauntDelayTbl_005c4648[kind_idx];
    wr_u16(pwork_u8(0x00681408U), 0U, static_cast<uint16_t>(delay));
    if (delay == -1) {
      wr_u16(pwork_u8(0x0068140eU), 0U, 99U);
      return;
    }
    wr_u16(pwork_u8(0x0068140eU), 0U, static_cast<uint16_t>(state + 1));
  } else if (state == 1) {
    int16_t timer = static_cast<int16_t>(rd_i16(pwork_u8(0x00681408U), 0U) - 1);
    wr_u16(pwork_u8(0x00681408U), 0U, static_cast<uint16_t>(timer));
    if (timer < 1) {
      const uint16_t alt = rd_u16(pwork_u8(0x0068140aU), 0U);
      CL_Sound_PlayActorBoneSe(0x270900U + ((alt != 0U) ? 0x100U : 0U), act, 0, 0U);
      wr_u16(pwork_u8(0x0068140aU), 0U, static_cast<uint16_t>(alt ^ 1U));
      wr_u16(pwork_u8(0x00681408U), 0U, static_cast<uint16_t>(kTauntDelayTbl_005c4648[kind_idx]));
    }
  }
}

// 0x00458220 FUN_00458220 (CL_Combat_ScanNeighborsInGrid)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_Combat_ScanNeighborsInGrid(
    void* act_p, float min_dist, float max_dist, float max_angle) {
  static const int16_t kCellStep_005984a0[10] = { 0, 16, 1, -16, -16, -1, -1, 16, 16, 0 };
  const uint8_t* act = static_cast<const uint8_t*>(act_p);
  const uint8_t* tile = cl_ptr32_decode<const uint8_t>(rd_u32(act, 0x18U));
  const uint8_t team_byte = act[0x20];
  const float self_rad = cl_ptr32_decode<const float>(rd_u32(act, 0x1e28U))[0];
  int32_t found = 0;
  uint32_t* out_arr = reinterpret_cast<uint32_t*>(pwork_u8(0x0068145cU));
  std::memset(out_arr, 0, 0x18U * 4U);
  const uint32_t list_off = (team_byte == 0U) ? 0x64U : 0x58U;
  for (int32_t cell_i = 0; cell_i < 9; ++cell_i) {
    uint32_t cur_p32 = rd_u32(tile, list_off);
    while (cur_p32 != 0U) {
      const uint8_t* cur = cl_ptr32_decode<const uint8_t>(cur_p32);
      if (cur != act && cur[0x1e] == 0U && rd_i16(cur, 0x1e0cU) > 0) {
        float diff[4]{};
        CL_Vec4_SubProxy(diff, reinterpret_cast<const float*>(act + 0x750U),
                         reinterpret_cast<const float*>(cur + 0x750U));
        const float other_rad = cl_ptr32_decode<const float>(rd_u32(cur, 0x1e28U))[0];
        float d = CL_Vec3_LengthProxy(diff) - (self_rad + other_rad);
        if (d < 0.0f) d = 0.0f;
        if (min_dist <= d && d < max_dist) {
          bool ok = true;
          if (0.0f < max_angle) {
            float ang = CL_Vec3_Atan2XZ(diff) - rd_f32(act, 0x744U);
            if (ang > kPi) ang -= kTwoPi;
            else if (ang < -kPi) ang += kTwoPi;
            if (max_angle < CL_Math_Fabs(ang)) ok = false;
          }
          if (ok) {
            out_arr[found++] = cur_p32;
          }
        }
      }
      cur_p32 = rd_u32(cur, 0x14U);
    }
    tile += static_cast<ptrdiff_t>(kCellStep_005984a0[cell_i + 1]) * 0xa0;
  }
  return found;
}

// helper: void-return state-0 adapter for CL_Legion_DispatchSub
static void CL_CDECL legion_state0_tick(uint8_t* act) {
  CL_Legion_DispatchSub(act);
}

// helper: void-return state-0x10 substate adapter (mirrors actor descriptor substate dispatch)
static void CL_CDECL legion_sub10_tick(uint8_t* act) {
  if (!act) return;
  const uint16_t slot = rd_u16(act, 0x1ceU);
  if (slot == 0x28U) { CL_Legion_DispatchState00465d20(act); return; }
  if (slot == 0x29U) { CL_Legion_DispatchState004667d0(act); return; }
  if (slot == 0x2aU) { CL_Legion_DispatchState004674f0(act); return; }
  const uint8_t ss = act[0x1df9];
  if (ss == 4U) {
    if (slot == 0x27U) CL_Boss_DeathState00457800(act);
    else CL_Legion_RecallFadeTick(act);
  } else if (ss == 5U) {
    CL_Squad_TeleportNextToPlayer(act); CL_Actor_SetState(act, 0U);
  } else if (ss == 0U && slot == 0x27U) {
    CL_Legion_Sp0_IdleWatchThunk00466860(act);
  } else if ((ss == 2U || ss == 8U) && slot == 0x27U) {
    CL_Thanatos_StrikeAttack(act);
  } else if (ss == 1U) {
    if (act[0x1da] == 0U) { CL_Cpc_SetMotionClip(act, 0x200U); wr_u16(act, 0x1e2U, 0U); act[0x1da] = 1U; }
    else if (act[0x716] != 0U || rd_i16(act, 0x1e2U) >= 32) { act[0x1df9] = 4U; CL_Actor_SetState(act, 0x10U); }
    else wr_i16(act, 0x1e2U, static_cast<int16_t>(rd_i16(act, 0x1e2U) + 1));
  } else {
    CL_Legion_FollowTick(act);
  }
}

// ---------------------------------------------------------------------------
// 0x00478ca0 FUN_00478ca0 (CL_Legion_OnDamageDrainSp00478ca0)
// Disassembly: 0x00478ca0..0x00478d44
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" uint32_t CL_CDECL CL_Legion_OnDamageDrainSp00478ca0(void* actor_obj) {
  uint8_t* act = static_cast<uint8_t*>(actor_obj);
  const uint16_t slot = rd_u16(act, 0x1ceU);
  const int32_t dmg = static_cast<int32_t>(rd_u32(act, 0x1e18U));
  const uint32_t leg_id = (slot >= 0x20U && slot <= 0x2aU)
                              ? CL_Legion_GetModelSlotById(static_cast<int32_t>(slot) - 0x20)
                              : 0U;
  wr_i16(act, 0x1e0cU, static_cast<int16_t>(rd_i16(act, 0x1e0cU) + static_cast<int16_t>(dmg)));

  int16_t gauge = static_cast<int16_t>(rd_i16(menu_slot_u8(0x00ad2ea4U), 0U) + static_cast<int16_t>(dmg));
  if (gauge >= 0x1000) {
    gauge = 0x1000;
  }
  wr_i16(menu_slot_u8(0x00ad2ea4U), 0U, gauge);

  const uint32_t lv = (rd_u32(mc_u8(), 0x24U) >> ((leg_id * 4U) & 0x1fU)) & 0x0fU;
  const uint32_t diff = static_cast<uint32_t>(mc_u8()[0x09]);
  const uint32_t mode = static_cast<uint32_t>(*menu_slot_u8(0x00ad2e9bU));
  const uint32_t idx = lv + ((mode + (leg_id + diff * 8U) * 2U) << 5U);
  const uint8_t* p00 = cl_ptr32_decode<uint8_t>(rd_u32(menu_slot_u8(0x00ad62b8U), 0U));
  const int32_t mult = p00 ? static_cast<int32_t>(rd_i16(p00, 0x2ab0U + static_cast<size_t>(idx) * 2U)) : 0;
  const int16_t drain = static_cast<int16_t>((mult * dmg) >> 12);
  const int16_t sp = static_cast<int16_t>(rd_i16(mc_u8(), 0x14U) - drain);
  wr_i16(mc_u8(), 0x14U, sp);
  CL_Hud_InitSlot3Preset1();
  if (rd_i16(mc_u8(), 0x14U) < 0) {
    wr_i16(mc_u8(), 0x14U, -1);
  }
  return 0U;
}

// helper: descriptor table accessor for Legion slots 0x20..0x2a
extern "C" void* CL_CDECL CL_Legion_GetActorDesc(uint16_t slot_id) {
  if (slot_id < 0x20U || slot_id > 0x2aU) return nullptr;
  if (!g_LegionDescsInited) {
    g_LegionDescsInited = true;
    std::memcpy(g_LegionSphereMem, kLegionSphereDwords, sizeof(g_LegionSphereMem));
    const uint32_t cb_disp   = cl_ptr32_encode(reinterpret_cast<const void*>(legion_state0_tick));
    const uint32_t cb_sub10  = cl_ptr32_encode(reinterpret_cast<const void*>(legion_sub10_tick));
    const uint32_t cb_dmg    = cl_ptr32_encode(reinterpret_cast<const void*>(CL_Legion_OnDamageDrainSp00478ca0));

    for (size_t i = 0; i < 11U; ++i) {
      LegionDescHost& d = g_LegionDescs[i];
      std::memset(&d, 0, sizeof(d));
      std::memcpy(d.words, kLegionDescWords[i], 20U * sizeof(uint32_t));
      d.words[17] = cl_ptr32_encode(&g_LegionSphereMem[kLegionSphereDwordIdx[i][0]]);
      d.words[19] = cl_ptr32_encode(&g_LegionSphereMem[kLegionSphereDwordIdx[i][1]]);
      d.words[20] = cl_ptr32_encode(reinterpret_cast<const void*>(
          (i >= 7U) ? CL_Thanatos_TickMain : CL_Enemy_TickMain));
      d.words[21] = cb_dmg;
      for (size_t j = 0; j < 18U; ++j) {
        d.init_ptrs[j] = 0U;
        d.tick_ptrs[j] = 0U;
      }
      d.init_ptrs[0]  = cl_ptr32_encode(reinterpret_cast<const void*>(
          (i == 0U) ? CL_Enemy_StartIdleMotion00458620 : CL_Thanatos_SpawnIdle));
      d.init_ptrs[1]  = cl_ptr32_encode(reinterpret_cast<const void*>(CL_Enemy_State1_TurnInit_B));
      d.init_ptrs[2]  = cl_ptr32_encode(reinterpret_cast<const void*>(CL_Enemy_State2_WalkInit));
      d.init_ptrs[3]  = cl_ptr32_encode(reinterpret_cast<const void*>(CL_Enemy_State3_RunInit_B));
      d.init_ptrs[4]  = cl_ptr32_encode(reinterpret_cast<const void*>(CL_Enemy_State4_JumpInit));
      d.init_ptrs[5]  = cl_ptr32_encode(reinterpret_cast<const void*>(CL_Enemy_State5_LandInit));
      d.init_ptrs[6]  = cl_ptr32_encode(reinterpret_cast<const void*>(CL_NoOp_00405ba0));
      d.init_ptrs[7]  = cl_ptr32_encode(reinterpret_cast<const void*>(CL_Enemy_State7_Init));
      d.init_ptrs[8]  = cl_ptr32_encode(reinterpret_cast<const void*>(CL_Enemy_State8_Init));
      d.init_ptrs[9]  = cl_ptr32_encode(reinterpret_cast<const void*>(CL_Enemy_State9_FallInit));
      d.init_ptrs[10] = cl_ptr32_encode(reinterpret_cast<const void*>(CL_Enemy_State10_DownInit));
      d.init_ptrs[11] = cl_ptr32_encode(reinterpret_cast<const void*>(CL_Enemy_State11_DownInit));
      d.init_ptrs[16] = cl_ptr32_encode(reinterpret_cast<const void*>(CL_Enemy_State16_SpInit));
      d.init_ptrs[17] = cl_ptr32_encode(reinterpret_cast<const void*>(
          (i == 5U) ? CL_Legion_DispatchSpecialSubstate : CL_Enemy_State17_HitInit));

      d.tick_ptrs[0]  = (i == 0U)
                            ? cl_ptr32_encode(reinterpret_cast<const void*>(CL_Legion_UpdateType1))
                            : cb_disp;
      d.tick_ptrs[1]  = cl_ptr32_encode(reinterpret_cast<const void*>(CL_Enemy_State1_TurnTick_B));
      d.tick_ptrs[2]  = cl_ptr32_encode(reinterpret_cast<const void*>(CL_Enemy_State2_WalkTick));
      d.tick_ptrs[3]  = cl_ptr32_encode(reinterpret_cast<const void*>(CL_Enemy_State3_RunTick));
      d.tick_ptrs[4]  = cl_ptr32_encode(reinterpret_cast<const void*>(CL_Enemy_State4_JumpTick));
      d.tick_ptrs[5]  = cl_ptr32_encode(reinterpret_cast<const void*>(CL_Enemy_State5_LandTick));
      d.tick_ptrs[6]  = cl_ptr32_encode(reinterpret_cast<const void*>(CL_NoOp_00405ba0));
      d.tick_ptrs[7]  = cl_ptr32_encode(reinterpret_cast<const void*>(CL_Enemy_State5_LandTick));
      d.tick_ptrs[8]  = cl_ptr32_encode(reinterpret_cast<const void*>(CL_Enemy_State8_Tick));
      d.tick_ptrs[9]  = cl_ptr32_encode(reinterpret_cast<const void*>(CL_Enemy_State9_FallTick));
      d.tick_ptrs[10] = cl_ptr32_encode(reinterpret_cast<const void*>(CL_Enemy_State10_DownTick));
      d.tick_ptrs[11] = cl_ptr32_encode(reinterpret_cast<const void*>(CL_Enemy_State11_DownTick));
      d.tick_ptrs[16] = cl_ptr32_encode(reinterpret_cast<const void*>(CL_Enemy_State16_SpTick));
      d.tick_ptrs[17] = cl_ptr32_encode(reinterpret_cast<const void*>(CL_Enemy_State17_HitTick));

      d.hit1_ptrs[0] = cl_ptr32_encode(reinterpret_cast<const void*>(CL_Enemy_Hit0_Init));
      d.hit1_ptrs[1] = cl_ptr32_encode(reinterpret_cast<const void*>(CL_Enemy_Hit1_Init));
      d.hit1_ptrs[2] = cl_ptr32_encode(reinterpret_cast<const void*>(CL_Enemy_Hit2_Init));
      d.hit1_ptrs[3] = cl_ptr32_encode(reinterpret_cast<const void*>(CL_Enemy_Hit3_Init));
      d.hit1_ptrs[4] = cl_ptr32_encode(reinterpret_cast<const void*>(CL_Enemy_Hit4_Init));
      d.hit1_ptrs[5] = cl_ptr32_encode(reinterpret_cast<const void*>(CL_Enemy_Hit5_Init));
      d.hit1_ptrs[6] = cl_ptr32_encode(reinterpret_cast<const void*>(CL_Enemy_Hit6_Init));
      d.hit1_ptrs[7] = cl_ptr32_encode(reinterpret_cast<const void*>(CL_Enemy_Hit7_Init));
      d.hit1_ptrs[8] = cl_ptr32_encode(reinterpret_cast<const void*>(CL_Enemy_Hit8_Init));
      d.hit1_ptrs[9] = cl_ptr32_encode(reinterpret_cast<const void*>(CL_Enemy_Hit9_Init));

      d.hit2_ptrs[0] = cl_ptr32_encode(reinterpret_cast<const void*>(CL_Enemy_Hit0_Tick));
      d.hit2_ptrs[1] = cl_ptr32_encode(reinterpret_cast<const void*>(CL_Enemy_Hit1_Tick));
      d.hit2_ptrs[2] = cl_ptr32_encode(reinterpret_cast<const void*>(CL_Enemy_Hit2_Tick));
      d.hit2_ptrs[3] = cl_ptr32_encode(reinterpret_cast<const void*>(CL_Enemy_Hit3_Tick));
      d.hit2_ptrs[4] = cl_ptr32_encode(reinterpret_cast<const void*>(CL_Enemy_Hit4_Tick));
      d.hit2_ptrs[5] = cl_ptr32_encode(reinterpret_cast<const void*>(CL_Enemy_Hit5_Tick));
      d.hit2_ptrs[6] = cl_ptr32_encode(reinterpret_cast<const void*>(CL_Enemy_Hit6_Tick));
      d.hit2_ptrs[7] = cl_ptr32_encode(reinterpret_cast<const void*>(CL_Enemy_Hit7_Tick));
      d.hit2_ptrs[8] = cl_ptr32_encode(reinterpret_cast<const void*>(CL_Enemy_Hit8_Tick));
      d.hit2_ptrs[9] = cl_ptr32_encode(reinterpret_cast<const void*>(CL_Enemy_Hit9_Tick));

      d.words[22] = cl_ptr32_encode(d.init_ptrs);
      d.words[23] = cl_ptr32_encode(d.tick_ptrs);
      d.words[24] = cl_ptr32_encode(d.hit1_ptrs);
      d.words[25] = cl_ptr32_encode(d.hit2_ptrs);
      if (i == 3U) {
        d.words[26] = cl_ptr32_encode(reinterpret_cast<const void*>(CL_Enemy_DispatchState0045ff10));
      } else if (i == 8U) {
        d.words[26] = cl_ptr32_encode(reinterpret_cast<const void*>(CL_Legion_DispatchState00465d20));
      } else if (i == 9U) {
        d.words[26] = cl_ptr32_encode(reinterpret_cast<const void*>(CL_Legion_DispatchState004667d0));
      } else if (i == 10U) {
        d.words[26] = cl_ptr32_encode(reinterpret_cast<const void*>(CL_Legion_DispatchState004674f0));
      } else {
        d.words[26] = cb_sub10;
      }
      std::memcpy(&d.words[28], kLegionHitSphereFloats[i], sizeof(kLegionHitSphereFloats[i]));
      std::memcpy(&d.words[36], kLegionWallParams[i], sizeof(kLegionWallParams[i]));
      d.words[40] = 2U;
    }
#if !defined(CL_WIN32_HOOK)
    uint32_t* desc_tbl = CL_GLOBAL_PTR(uint32_t, g_Unk005cc7f8, 0x005cc7f8);
    for (uint32_t i = 0U; i < 11U; ++i) {
      if (desc_tbl[0x20U + i] == 0U) {
        desc_tbl[0x20U + i] = cl_ptr32_encode(&g_LegionDescs[i]);
      }
    }
#endif
  }
#if !defined(CL_WIN32_HOOK)
  uint32_t* desc_tbl = CL_GLOBAL_PTR(uint32_t, g_Unk005cc7f8, 0x005cc7f8);
  if (desc_tbl[slot_id] == 0U) {
    desc_tbl[slot_id] = cl_ptr32_encode(&g_LegionDescs[slot_id - 0x20U]);
  }
#endif
  return &g_LegionDescs[slot_id - 0x20U];
}
