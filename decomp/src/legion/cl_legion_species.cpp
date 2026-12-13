// =============================================================================
// Chaos Legion Decompilation - Legion Species Special Dispatch & Grab Handlers
// Covers all 7 playable Legions (0x20..0x2a) and Hatred grab table callbacks:
//   Grab callbacks: 0x0045b600, 0x0045b7c0, 0x0045bc20, 0x0045be10, 0x0045c030,
//                   0x0045c0b0, 0x0045c110, 0x0045c2e0, 0x0045c370, 0x0045c4e0,
//                   0x0045c950, 0x0045cc50, 0x0045ced0
//   0x20 Guilt    : 0x004586b0, 0x004589e0 (+0x00458a40), 0x00459310, 0x00459430, 0x004597d0
//   0x21 Hatred   : 0x00459b40, 0x0045d460, 0x0045d780, 0x0045d870, 0x0045dd70,
//                   0x0045dfa0, 0x0045e020, 0x0045e0a0, 0x0045e3b0
//   0x22 Malice   : 0x0045e780, 0x0045ead0, 0x0045ed40, 0x0045f2d0, 0x0045f760,
//                   0x0045f9d0, 0x0045fe40
//   0x24 Flawed   : 0x00460370, 0x00460590, 0x004613c0, 0x00461440, 0x004614e0
//   0x25 Blasphemy: 0x00461800, 0x004619d0, 0x00461c10, 0x00462db0, 0x00463280
//   0x26 Claw     : 0x00463610, 0x00463e70, 0x00463fc0, 0x00464420
//   0x27..0x2a Th.: 0x00464590, 0x00464ce0, 0x00465240, 0x00465350, 0x00465da0, 0x00466850
// =============================================================================

#include "cl_port_guard.h"
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>

#include "cl_globals.h"
#include "cl_types.h"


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
void*    CL_CDECL CL_Legion_GetActorDesc(uint16_t slot_id);
void*    CL_CDECL CL_Enemy_GetRelocatedDescByVa(uint32_t va);
void     CL_CDECL CL_Enemy_TickMain(void* actor);
void     CL_CDECL CL_Enemy_TickCore_004779e0(void* actor);
void     CL_CDECL CL_Enemy_FreeAndDrop(void* actor);
void     CL_CDECL CL_Enemy_FadeOutAndFree(void* actor);
void     CL_CDECL CL_Enemy_SpWaitAnimEnd(void* actor);
void     CL_CDECL CL_Enemy_SpReturnIdle(void* actor);
void     CL_CDECL CL_Enemy_SetAnimTables00460240(uint8_t* actor, int32_t mode);
uint32_t CL_CDECL CL_Enemy_IsSpecialAerialType(const uint8_t* act);

uint32_t CL_CDECL CL_Cpc_SetMotionClip(void* actor_obj, uint32_t motion_id);
uint8_t  CL_CDECL CL_Cpc_SetMotionClipBlend(void* actor_obj, uint32_t motion_id, uint32_t blend_frames);
uint32_t CL_CDECL CL_Cpc_StepMotionTime(void* actor_obj, uint8_t layer, float delta, int8_t mode);
void     CL_CDECL CL_Cpc_EnableLayer(void* skel_block, uint32_t layer);
uint32_t CL_CDECL CL_Cpc_DisableLayer(void* skel_block, uint32_t layer);

void     CL_CDECL CL_Actor_SetState(void* actor_obj, uint8_t new_state);
void     CL_CDECL CL_Actor_SetTeamAndBindSlot(uint8_t* act, uint8_t team_id);
uint32_t CL_CDECL CL_Actor_ApplyDamageTbl(uint8_t* act, int32_t hit_idx);
int32_t  CL_CDECL CL_Actor_OnHitEvent1(void* act);
void     CL_CDECL CL_Player_StepVel(void* actor_obj);
void     CL_CDECL CL_Player_ApplyVelThunk(void* actor_obj);
void     CL_CDECL CL_Player_ZeroVel(void* actor_obj);
uint32_t CL_CDECL CL_Player_CheckFootGround(const void* actor_obj);
uint32_t CL_CDECL CL_Player_CheckProbeGround(const void* actor_obj, const uint32_t* probe);
uint32_t CL_CDECL CL_Player_CheckFall(void* actor_obj);
uint32_t CL_CDECL CL_Enemy_CheckLedgeHeight(const void* actor);

int32_t  CL_CDECL CL_Stage_CheckWall(float* out_pos, const float* pos_orig, const float* pos_target, const float* wall_params);
uint64_t CL_CDECL CL_Stage_EvalFloor(float* floor_out, const float* pos);
uint32_t CL_CDECL CL_Squad_FormationAdvance(void* actor_obj, float max_dist_sq, uint32_t follow_flag);
uint32_t CL_CDECL CL_Squad_AutoSelectTarget(uint8_t* unit);
uint32_t CL_CDECL CL_Combat_FindTargetInRangeIfTileValid(uint8_t* act, float min_range, float max_range, float half_fov);
void     CL_CDECL CL_Squad_SetUnitCooldownAndClearTarget(uint8_t* unit);
void     CL_CDECL CL_Squad_TeleportNextToPlayer(void* actor_obj);

uint32_t CL_CDECL CL_Sound_PlayActorCatSe(uint32_t cat, int32_t idx, const float* pos, void* actor_obj);
void     CL_CDECL CL_Sound_PlaySe(int32_t se_id, int32_t vol, int32_t pan, int32_t prio);
void     CL_CDECL CL_Sound_PlayActorBoneSe(uint32_t se_id, void* actor_obj, int32_t bone_idx, uint32_t flags_arg);
void     CL_CDECL CL_Camera_AddShake(int32_t slot_idx, const float* pos4, float radius, float freq, float amp, int16_t dur, float falloff);
uint32_t CL_CDECL CL_Pad_SetVibration(int32_t, int32_t, int32_t, int32_t, int32_t);
uint32_t CL_CDECL CL_Rand16(void);

void     CL_CDECL CL_Fx_SpawnExplosionWithSeAndVib00495100(const float* pos4, int32_t level);
void     CL_CDECL CL_Fx_SpawnFlawedGuardSpark004994e0(void* actor_obj, uint16_t tier);
void     CL_CDECL CL_Fx_SpawnFinisherWave(uint32_t actor_id);
void*    CL_CDECL CL_Fx_SpawnShockwave(const float* pos4);
void     CL_CDECL CL_Fx_SpawnSlamShockwave(const float* pos4);
void     CL_CDECL CL_Proj_SpawnGrowOrb(const uint32_t* owner, const uint32_t* pos4, int32_t slot_id);
void     CL_CDECL CL_Proj_SpawnHomingTrail(uint32_t* owner, const float* aim_pos, int32_t kind);
uint32_t CL_CDECL CL_Fx_SpawnSlashShockwave(uint32_t* actor_ptr, uint32_t dur);
void     CL_CDECL CL_Unk004aa2c0(void);
void     CL_CDECL CL_Fx_Vec3TransformCoordMat(float* out4, const float* m, const float* v4);
void     CL_CDECL CL_Color_UnpackSignedBytesToVec4(float* out4, uint32_t packed);
void     CL_CDECL CL_TempMat_TransformVec3Mat(float* out4, const float* in3);

float    CL_CDECL CL_Vec3_LengthProxy(const float* v);
float    CL_CDECL CL_Unk0047e290(const void* a, const void* b);
float    CL_CDECL CL_Vec2_Atan2YX(const float* v);
float    CL_CDECL CL_Vec3_Atan2XZ(const float* v);
float    CL_CDECL CL_Vec3_SetLen(float* out4, const float* in4, float target_len);
void     CL_CDECL CL_Vec3_ScaleKeepW(float* out4, const float* in4, float s);
void     CL_CDECL CL_Vec4_FromYawXZ(float* out4, float yaw);
void     CL_CDECL CL_Vec4_SubProxy(float* out, const float* a, const float* b);
void     CL_CDECL CL_Vec4_AddProxy(float* out, const float* a, const float* b);
void     CL_CDECL CL_Vec4_Copy(void* dst, const void* src);
void     CL_CDECL CL_TempMat_Identity(void);
void     CL_CDECL CL_TempMat_Load(const void* src);
void     CL_CDECL CL_TempMat_AddTranslation(const float* pos3);
void     CL_CDECL CL_TempMat_MulRotY(float angle);
void     CL_CDECL CL_TempMat_TransformVec4W(float* out4, const float* v4);
void     CL_CDECL CL_TempMat_TransformVec3Mat(float* out4, const float* in3);
void     CL_CDECL CL_Color_UnpackSignedBytesToVec4(float* out4, uint32_t packed);
float    CL_CDECL CL_Math_Fabs(float x);
void     CL_CDECL CL_Alg_SetGroup(void* actor, uint32_t grp_idx);

void     CL_CDECL CL_Legion_SteerYaw(uint8_t* act, int32_t mode);
void     CL_CDECL CL_Unk0047e450(void* actor, float s1, float s2, float s3);
void     CL_CDECL CL_Legion_DisableBoneTextures(void* actor, uint8_t mask);
void     CL_CDECL CL_Legion_EnableBoneTextures(void* actor, uint8_t mask);
uint32_t CL_CDECL CL_Actor_CheckBoneGroundHeight(const uint8_t* act, const int8_t* spec);
void     CL_CDECL CL_Unk0045b2f0(void* actor, int32_t div);
void     CL_CDECL CL_Legion_SpawnFinishWithVibrate(void* actor);
void     CL_CDECL CL_Legion_SpawnFinishTeamSwitch(void* actor);
uint32_t CL_CDECL CL_Legion_CanCounterTarget(void* legion_actor, const void* target_actor);
void     CL_CDECL CL_Unk0045e3f0(void* actor);
void     CL_CDECL CL_Unk0045a240(void* actor);

void     CL_CDECL CL_Legion_StartMeleeChase00458a70(void* actor_v);
void     CL_CDECL CL_Enemy_BeginPursue00459110(void* actor);
void     CL_CDECL CL_Unk00458cb0(void* actor);
void     CL_CDECL CL_Enemy_EnterChase0045a3d0(void* actor_v);
void     CL_CDECL CL_Enemy_FadeOutAndClearMask(void* actor);
void     CL_CDECL CL_Legion_GrabExecState0045d160(void* actor_v);
void     CL_CDECL CL_Legion_Sp4_FadeOutThunk0045f2b0(void* actor);
void     CL_CDECL CL_Legion_Sp5_TeleportFadeThunk0045f2c0(void* actor);
void     CL_CDECL CL_Legion_SpawnHoldFloorTick1(void* actor);
void     CL_CDECL CL_Legion_SpawnHoldFloorTick2(void* actor);
void     CL_CDECL CL_Legion_BeamAttackEntry00460920(void* actor_v);
void     CL_CDECL CL_Legion_SnapPosYToBoneGround(void* actor, const int8_t* offset_desc);
void     CL_CDECL CL_Legion_SpawnBoneLandDust(void* actor, const int8_t* offset_desc);
void     CL_CDECL CL_Unk004624f0(void* actor);
void     CL_CDECL CL_Enemy_AcquireTarget00462520(void* actor_v);
void     CL_CDECL CL_Legion_ComputeJumpArcToTarget(void* actor);
void     CL_CDECL CL_Legion_TeleportDropAttack004627d0(void* actor);
uint32_t CL_CDECL CL_Legion_JumpAndLandSubTick(void* actor);
uint32_t CL_CDECL CL_Legion_IsInLockOnBox(const void* actor);
void     CL_CDECL CL_Legion_EnterBombSelfDestruct00463bb0(void* actor_v);
uint32_t CL_CDECL CL_Legion_FollowStepFast(void* actor);
uint32_t CL_CDECL CL_Legion_FollowStepSlow(void* actor);
void     CL_CDECL CL_Legion_Sp1_FollowThunk004646b0(void* actor);
void     CL_CDECL CL_Enemy_BeginCombo004646c0(void* actor_v);
void     CL_CDECL CL_Legion_Sp5_DespawnThunk00465230(void* actor);
uint32_t CL_CDECL CL_Legion_DispatchSub(void* actor_obj);
void     CL_CDECL CL_Legion_Sp4_DeathThunk00466670(void* actor);
void     CL_CDECL CL_Legion_Sp0_IdleWatchThunk00466860(void* actor);

void CL_CDECL CL_Enemy_Hit0_Init(void* actor);
void CL_CDECL CL_Enemy_Hit1_Init(void* actor);
void CL_CDECL CL_Enemy_Hit2_Init(void* actor);
void CL_CDECL CL_Enemy_Hit3_Init(void* actor);
void CL_CDECL CL_Enemy_Hit4_Init(void* actor);
void CL_CDECL CL_Enemy_Hit5_Init(void* actor);
void CL_CDECL CL_Enemy_Hit6_Init(void* actor);
void CL_CDECL CL_Enemy_Hit7_Init(void* actor);
void CL_CDECL CL_Enemy_Hit8_Init(void* actor);
void CL_CDECL CL_Enemy_Hit9_Init(void* actor);
void CL_CDECL CL_Enemy_Hit0_Tick(void* actor);
void CL_CDECL CL_Enemy_Hit1_Tick(void* actor);
void CL_CDECL CL_Enemy_Hit2_Tick(void* actor);
void CL_CDECL CL_Enemy_Hit3_Tick(void* actor);
void CL_CDECL CL_Enemy_Hit4_Tick(void* actor);
void CL_CDECL CL_Enemy_Hit5_Tick(void* actor);
void CL_CDECL CL_Enemy_Hit6_Tick(void* actor);
void CL_CDECL CL_Enemy_Hit7_Tick(void* actor);
void CL_CDECL CL_Enemy_Hit8_Tick(void* actor);
void CL_CDECL CL_Enemy_Hit9_Tick(void* actor);

void CL_CDECL CL_Thanatos_TeamSubSet(void* actor_obj, int32_t active);
uint32_t CL_CDECL CL_Thanatos_GetWorkPtrSlot(int32_t idx);
void CL_CDECL CL_Thanatos_SetModeByte(uint8_t val);
}

namespace {

constexpr float kPi = 3.1415927410125732f;
constexpr float kTwoPi = 6.2831854820251465f;

inline uint8_t* menu_slot_u8(uint32_t va) {
  return reinterpret_cast<uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_MenuSlotData, 0x00ad2a38)) +
         (va - 0x00ad2a38U);
}

inline uint8_t* pwork_u8(uint32_t va) {
  return CL_GLOBAL_PTR(uint8_t, g_PlayerWorkVars, 0x00681320) + (va - 0x00681320U);
}

inline uint8_t* mc_u8(void) {
  return reinterpret_cast<uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_MissionConfigWork, 0x00ad9b30));
}

inline uint8_t* p0_u8(void) {
  return reinterpret_cast<uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_Player0Buf, 0x00ad9f28));
}

inline uint32_t rd_u32(const void* p, size_t off) {
  uint32_t v = 0U;
  std::memcpy(&v, static_cast<const uint8_t*>(p) + off, 4U);
  return v;
}

inline uint16_t rd_u16(const void* p, size_t off) {
  uint16_t v = 0U;
  std::memcpy(&v, static_cast<const uint8_t*>(p) + off, 2U);
  return v;
}

inline int16_t rd_i16(const void* p, size_t off) {
  int16_t v = 0;
  std::memcpy(&v, static_cast<const uint8_t*>(p) + off, 2U);
  return v;
}

inline float rd_f32(const void* p, size_t off) {
  float v = 0.0f;
  std::memcpy(&v, static_cast<const uint8_t*>(p) + off, 4U);
  return v;
}

inline void wr_u32(void* p, size_t off, uint32_t v) {
  std::memcpy(static_cast<uint8_t*>(p) + off, &v, 4U);
}

inline void wr_u16(void* p, size_t off, uint16_t v) {
  std::memcpy(static_cast<uint8_t*>(p) + off, &v, 2U);
}

inline void wr_i16(void* p, size_t off, int16_t v) {
  std::memcpy(static_cast<uint8_t*>(p) + off, &v, 2U);
}

inline void wr_f32(void* p, size_t off, float v) {
  std::memcpy(static_cast<uint8_t*>(p) + off, &v, 4U);
}

inline float wrap_pi(float a) {
  if (a > kPi) return a - kTwoPi;
  if (a < -kPi) return a + kTwoPi;
  return a;
}

inline float clamp_pi_and_abs_check(const float* v_delta, float fallback_yaw) {
  float tmp[4] = { v_delta[0], v_delta[1], v_delta[2], 0.0f };
  if (CL_Vec3_LengthProxy(tmp) <= 1.0f) return fallback_yaw;
  float yaw = CL_Vec3_Atan2XZ(v_delta);
  if (yaw < -kPi) return -kPi;
  if (yaw > kPi) return kPi;
  return yaw;
}

inline void set_legion_active_mask(uint8_t* act, bool set_bit) {
  const int8_t unit_idx = static_cast<int8_t>(act[0x21]);
  const uint8_t bit = static_cast<uint8_t>(1U << (static_cast<uint8_t>(unit_idx) & 7U));
  uint8_t* mask = menu_slot_u8(0x00ad2e8dU);
  if (set_bit) {
    *mask = static_cast<uint8_t>(*mask | bit);
  } else {
    *mask = static_cast<uint8_t>(*mask & ~bit);
  }
}

inline void reset_actor_desc_handles(uint8_t* act, uint16_t slot_id) {
  const uint8_t* desc = static_cast<const uint8_t*>(CL_Legion_GetActorDesc(slot_id));
  if (!desc) return;
  wr_u32(act, 0x1dc8U, cl_ptr32_encode(desc));
  wr_u32(act, 0x1e28U, cl_ptr32_encode(desc + 0x70U));
}

inline const uint8_t* get_bone_ptr(const uint8_t* act, uint32_t bone_idx) {
  return cl_ptr32_decode<const uint8_t>(rd_u32(act, 0x2e4U + static_cast<size_t>(bone_idx) * 4U));
}

// 0x00594264: 4-byte ground probe for aerial Blasphemy hover
const uint32_t kProbe_00594264[1] = { 0x0a0000f9U };

// 0x005c4688: 8 vec4 formation offsets for Guilt spin attack
const float kGuiltAtkOffsets[8][4] = {
  { -14.0f, 0.0f, 14.0f, 1.0f },
  { 14.0f, 0.0f, 14.0f, 1.0f },
  { 14.0f, 0.0f, -14.0f, 1.0f },
  { -14.0f, 0.0f, -14.0f, 1.0f },
  { 14.0f, 0.0f, 0.0f, 1.0f },
  { 0.0f, 0.0f, -14.0f, 1.0f },
  { -14.0f, 0.0f, 14.0f, 1.0f },
  { 14.0f, 0.0f, 14.0f, 1.0f },
};

// 0x005c4714: 00459670 reads low WORD of three DWORD-spaced clips.
const uint16_t kGuiltComboClips[3] = { 0x24eU, 0x250U, 0x252U };
const uint8_t  kHatredChargeFrames[4] = { 0x1eU, 0x3cU, 0x5aU, 0x78U };
const uint16_t kHatredPunchClips[6] = { 0x24eU, 0x250U, 0x252U, 0x254U, 0x256U, 0x258U };
const uint16_t kBlasphemyInitClips[4] = { 0x212U, 0x214U, 0x216U, 0x218U };
const uint16_t kBlasphemyPoseClips[4] = { 0x236U, 0x238U, 0x23aU, 0x204U };
const uint16_t kBlasphemyComboClips[9] = { 0x24eU, 0x250U, 0x252U, 0x254U, 0x256U, 0x258U, 0x25aU, 0x25cU, 0x25eU };
const uint16_t kClawBombSpCost[4] = { 0x19U, 0x19U, 0x19U, 0x19U };
const uint16_t kClawComboClips[3] = { 0x200U, 0x202U, 0x204U };

// Flawed/Claw offset tables from 0x00599400 / 0x00599510 / 0x00599780 / 0x005998f0 (idx + 2 so unit -2..3 are valid)
const float kFlawedAnchorTblLo[6][4] = {
  {   0.0f,  0.0f,  0.0f, 16384.0f },
  {   0.0f,  0.0f,  0.0f,     0.0f },
  {   0.0f, -3.0f,  0.0f,     1.0f }, // base (unit 0)
  {  -8.0f,  0.0f, -20.0f,    1.0f },
  {   8.0f,  0.0f, -20.0f,    1.0f },
  { -16.0f,  0.0f, -10.0f,    1.0f },
};
const float kFlawedAnchorTblHi[6][4] = {
  {   0.0f,  0.0f,   0.0f, 16384.0f },
  {   0.0f,  0.0f,   0.0f,     0.0f },
  {   0.0f,  0.0f,   0.0f,     1.0f }, // base (unit 0)
  { -12.0f,  0.0f, -14.0f,     1.0f },
  {   0.0f,  0.0f, -14.0f,     1.0f },
  {  12.0f,  0.0f, -14.0f,     1.0f },
};
const float kClawAnchorTblLo[6][4] = {
  {   0.0f,  0.0f,   0.0f, 16384.0f },
  {   0.0f,  0.0f,   0.0f,     0.0f },
  {   0.0f, -4.0f, -14.0f,     1.0f }, // base (unit 0)
  {   0.0f,  0.0f, -12.0f,     1.0f },
  {   0.0f,  0.0f, -30.0f,     1.0f },
  { -12.0f,  0.0f,  -8.0f,     1.0f },
};
const float kClawAnchorTblHi[6][4] = {
  {   0.0f,  0.0f,   0.0f,  4096.0f },
  {   0.0f,  0.0f,   0.0f,     0.0f },
  {   0.0f,  0.0f, -32.0f,     1.0f }, // base (unit 0)
  {   0.0f,  0.0f, -10.0f,     1.0f },
  {   0.0f,  0.0f,  -9.0f,     1.0f },
  {   0.0f,  0.0f, -15.0f,     1.0f },
};

const float* lookup_anchor_vec4(const float tbl[6][4], int8_t unit_idx) {
  int32_t idx = static_cast<int32_t>(unit_idx) + 2;
  if (idx < 0) idx = 0;
  if (idx > 5) idx = 5;
  return tbl[idx];
}

// ---------------------------------------------------------------------------
// 0x00458a40 (Guilt melee chase callback stored in act+0x1c8)
// ---------------------------------------------------------------------------
void CL_CDECL legion_guilt_chase_00458a40(void* actor) {
  if (CL_Handle_Resolve(rd_u32(menu_slot_u8(0x00ad2ea0U), 0U)) != nullptr) {
    CL_Enemy_BeginPursue00459110(actor);
  } else {
    CL_Legion_StartMeleeChase00458a70(actor);
  }
}

// ---------------------------------------------------------------------------
// 0x0045ead0 (Malice target aim + predicted ground offset helper)
// ---------------------------------------------------------------------------
void legion_malice_aim_helper_0045ead0(uint8_t* act) {
  uint8_t* tgt = static_cast<uint8_t*>(CL_Handle_Resolve(rd_u32(act, 0x284U)));
  const float yaw = rd_f32(act, 0x744U);
  float v18[4] = { 0.0f, -0.20000000298023224f, 0.0f, 1.0f };
  wr_f32(act, 0x270U, 1.0f);
  wr_f32(act, 0x264U, rd_f32(act, 0x750U) - std::sin(yaw) * 128.0f);
  wr_f32(act, 0x268U, rd_f32(act, 0x240U) - 16.0f);
  wr_f32(act, 0x26cU, rd_f32(act, 0x758U) - std::cos(yaw) * 128.0f);
  if (!tgt) {
    wr_f32(act, 0x740U, 0.0f);
    return;
  }

  float diff[4] = {};
  CL_Vec4_SubProxy(diff, reinterpret_cast<const float*>(tgt + 0x750U),
                   reinterpret_cast<const float*>(act + 0x750U));
  diff[1] = 0.0f;
  // 0x0045eb90..0x0045eb9e: below the threshold or unordered returns
  // before either the heading or pitch calculation; equality continues.
  if (!(CL_Vec3_LengthProxy(diff) >= 0.10000000149011612f)) return;
  const float a = wrap_pi(CL_Vec3_Atan2XZ(diff) + kPi);
  wr_f32(act, 0x278U, a);
  wr_f32(act, 0x1e60U, a);

  const uint8_t* root_bn = cl_ptr32_decode<const uint8_t>(rd_u32(act, 0x314U));
  float v38[4] = {};
  if (root_bn) {
    CL_Fx_Vec3TransformCoordMat(v38, reinterpret_cast<const float*>(root_bn + 0xc0U), v18);
  }
  const uint8_t tgt_bone_idx = tgt[0x1e33];
  const uint8_t* tgt_bn = get_bone_ptr(tgt, tgt_bone_idx);
  float v48[4] = {};
  if (tgt_bn) {
    CL_TempMat_Load(tgt_bn + 0xc0U);
    float unpacked[4] = {};
    CL_Color_UnpackSignedBytesToVec4(unpacked, rd_u32(tgt, 0x1e30U));
    CL_TempMat_TransformVec3Mat(v48, unpacked);
  }
  float aim_dir[4] = {};
  CL_Vec4_SubProxy(aim_dir, v48, v38);
  float xz_len = CL_Vec3_LengthProxy(aim_dir);
  float pitch_vec[4] = { xz_len, aim_dir[1], 0.0f, 0.0f };
  wr_f32(act, 0x740U, wrap_pi(CL_Vec2_Atan2YX(pitch_vec)));
}

// ---------------------------------------------------------------------------
// Grab callback shared patterns (used by Hatred 0x00593058 table)
// ---------------------------------------------------------------------------
[[maybe_unused]] uint16_t g_Unk006814c4_val(const uint8_t* tgt) {
  uint8_t* p = pwork_u8(0x006814c4U);
  uint16_t v = rd_u16(p, 0U);
  if (v == 0U && tgt) {
    v = (rd_u16(tgt, 0x2d2U) != 0U) ? 2U : 1U;
    wr_u16(p, 0U, v);
  }
  return v;
}

typedef void (CL_CDECL *FnLegionSub)(void*);

void legion_sp_dispatch_common(
    void* actor_v, const FnLegionSub* fn_tbl, const uint16_t* clip_tbl,
    size_t tbl_count, bool clear_1db) {
  uint8_t* act = static_cast<uint8_t*>(actor_v);
  const uint8_t d9 = act[0x1d9];
  const uint8_t sp_idx = act[0x1df9];
  if (sp_idx >= tbl_count) return;

  if (d9 == 0U) {
    act[0x1d9] = static_cast<uint8_t>(d9 + 1U);
    act[0x1da] = 0U;
    if (clear_1db) act[0x1db] = 0U;
    if (act[0x1df6] != 1U) {
      CL_Player_ZeroVel(act);
    }
    const uint16_t clip = clip_tbl[sp_idx];
    if (clip != 0U) {
      CL_Cpc_SetMotionClip(act, clip);
    }
  } else if (d9 != 1U) {
    return;
  }

  fn_tbl[sp_idx](act);
}

} // namespace

// ===========================================================================
// 1. Hatred Grab Callbacks & Helpers (0x0045b600 .. 0x0045ced0)
// ===========================================================================

// 0x0045b600
extern "C" void CL_CDECL CL_Legion_Grab0045b600(void* actor_v, uint8_t* rec) {
  (void)rec;
  uint8_t* act = static_cast<uint8_t*>(actor_v);
  uint8_t* tgt = static_cast<uint8_t*>(CL_Handle_Resolve(rd_u32(act, 0x284U)));
  wr_u16(act, 0x1e08U, 0xffffU);
  switch (act[0x1db]) {
    case 0:
      act[0x1df6] = 1U;
      CL_Cpc_SetMotionClip(act, 0x216U);
      act[0x1db] = 1U;
      break;
    case 1: {
      const int16_t fr = rd_i16(act, 0x6a8U);
      if (fr >= 0 && fr <= 0x41 && tgt != nullptr) {
        wr_u32(act, 0x754U, rd_u32(tgt, 0x754U));
      }
      if (fr == static_cast<int32_t>(rd_u16(act, 0x6a6U)) - 10) {
        act[0x1db] = 2U;
      }
      break;
    }
    default:
      CL_Unk0045b2f0(act, 10);
      break;
  }
}

// 0x0045b7c0
extern "C" void CL_CDECL CL_Legion_Grab0045b7c0(void* actor_v, uint8_t* rec) {
  (void)rec;
  uint8_t* act = static_cast<uint8_t*>(actor_v);
  wr_u16(act, 0x1e08U, 0xffffU);
  switch (act[0x1db]) {
    case 0:
      act[0x1df6] = 1U;
      CL_Cpc_SetMotionClip(act, 0x220U);
      act[0x1db] = 1U;
      break;
    case 1:
      if (act[0x716] != 0U) {
        act[0x1db] = 4U;
        CL_Unk0045b2f0(act, 10);
      }
      break;
    case 4:
      CL_Unk0045b2f0(act, 10);
      break;
    default:
      break;
  }
}

// 0x0045bc20
extern "C" void CL_CDECL CL_Legion_Grab0045bc20(void* actor_v, uint8_t* rec) {
  (void)rec;
  uint8_t* act = static_cast<uint8_t*>(actor_v);
  wr_u16(act, 0x1e08U, 0xffffU);
  switch (act[0x1db]) {
    case 0:
      act[0x1df6] = 1U;
      CL_Cpc_SetMotionClip(act, 0x21eU);
      act[0x1db] = 1U;
      break;
    case 1:
      if (act[0x716] != 0U) {
        act[0x1db] = 4U;
        CL_Unk0045b2f0(act, 10);
      }
      break;
    case 4:
      CL_Unk0045b2f0(act, 10);
      break;
    default:
      break;
  }
}

// 0x0045be10
extern "C" void CL_CDECL CL_Legion_Grab0045be10(void* actor_v, uint8_t* rec) {
  (void)rec;
  uint8_t* act = static_cast<uint8_t*>(actor_v);
  CL_Handle_Resolve(rd_u32(act, 0x284U));
  wr_u16(act, 0x1e08U, 0xffffU);
  switch (act[0x1db]) {
    case 0:
      act[0x1df6] = 1U;
      CL_Cpc_SetMotionClip(act, 0x21cU);
      act[0x1db] = 1U;
      break;
    case 1:
      if (act[0x716] != 0U) {
        act[0x1db] = 4U;
        CL_Unk0045b2f0(act, 10);
      }
      break;
    case 4:
      CL_Unk0045b2f0(act, 10);
      break;
    default:
      break;
  }
}

// 0x0045c0b0
extern "C" void CL_CDECL CL_Legion_GrabHelper0045c0b0(void* actor_v, uint8_t* rec) {
  (void)rec;
  uint8_t* act = static_cast<uint8_t*>(actor_v);
  wr_u16(act, 0x1e08U, 0xffffU);
  switch (act[0x1db]) {
    case 0:
      CL_Cpc_SetMotionClip(act, 0x21aU);
      act[0x1db] = 1U;
      break;
    case 1:
      if (rd_i16(act, 0x6a8U) == 0x82) {
        act[0x1db] = 2U;
      }
      break;
    case 2:
      CL_Unk0045b2f0(act, 20);
      break;
    default:
      break;
  }
}

// 0x0045c110
extern "C" void CL_CDECL CL_Legion_GrabHelper0045c110(void* actor_v, uint8_t* rec) {
  (void)rec;
  uint8_t* act = static_cast<uint8_t*>(actor_v);
  wr_u16(act, 0x1e08U, 0xffffU);
  switch (act[0x1db]) {
    case 0:
      CL_Cpc_SetMotionClip(act, 0x21aU);
      act[0x1db] = 1U;
      break;
    case 1:
      if (rd_i16(act, 0x6a8U) == 0x32) {
        CL_Legion_EnableBoneTextures(act, 2U);
        CL_Legion_DisableBoneTextures(act, 1U);
        CL_Cpc_SetMotionClipBlend(act, 0x1eU, 0x1eU);
        act[0x1db] = 2U;
      }
      break;
    case 2:
      if (rd_i16(act, 0x6a8U) == 0x69) {
        act[0x1db] = 3U;
      }
      break;
    case 3:
      CL_Unk0045b2f0(act, 20);
      break;
    default:
      break;
  }
}

// 0x0045c030
extern "C" void CL_CDECL CL_Legion_Grab0045c030(void* actor_v, uint8_t* rec) {
  uint8_t* act = static_cast<uint8_t*>(actor_v);
  uint8_t* tgt = static_cast<uint8_t*>(CL_Handle_Resolve(rd_u32(act, 0x284U)));
  if (!tgt) {
    CL_Unk0045b2f0(act, 20);
    return;
  }
  uint8_t* p = pwork_u8(0x006814c4U);
  uint16_t mode = rd_u16(p, 0U);
  if (act[0x1db] == 0U) {
    mode = (rd_u16(tgt, 0x2d2U) != 0U) ? 2U : 1U;
    wr_u16(p, 0U, mode);
  }
  if (mode == 1U) {
    CL_Legion_GrabHelper0045c0b0(act, rec);
  } else {
    CL_Legion_GrabHelper0045c110(act, rec);
  }
}

// 0x0045c2e0
extern "C" void CL_CDECL CL_Legion_Grab0045c2e0(void* actor_v, uint8_t* rec) {
  (void)rec;
  uint8_t* act = static_cast<uint8_t*>(actor_v);
  wr_u16(act, 0x1e08U, 0xffffU);
  switch (act[0x1db]) {
    case 0:
      CL_Cpc_SetMotionClip(act, (act[0x1d1] != 0U) ? 0x24U : 0x22U);
      act[0x1db] = 1U;
      break;
    case 1:
      if (act[0x1d1] != 0U) {
        if (rd_i16(act, 0x6a8U) == 0x78) act[0x1db] = 2U;
      } else {
        if (rd_i16(act, 0x6a8U) == 0x6e) act[0x1db] = 2U;
      }
      break;
    case 2:
      CL_Unk0045b2f0(act, 20);
      break;
    default:
      break;
  }
}

// 0x0045c370
extern "C" void CL_CDECL CL_Legion_Grab0045c370(void* actor_v, uint8_t* rec) {
  (void)rec;
  uint8_t* act = static_cast<uint8_t*>(actor_v);
  wr_u16(act, 0x1e08U, 0xffffU);
  switch (act[0x1db]) {
    case 0: {
      const uint64_t f_res = CL_Stage_EvalFloor(
          reinterpret_cast<float*>(act + 0x234U), reinterpret_cast<const float*>(act + 0x750U));
      wr_u32(act, 0x1de8U, static_cast<uint32_t>(f_res & 0xffffffffULL));
      wr_u32(act, 0x1decU, static_cast<uint32_t>((f_res >> 32U) & 0xffffffffULL));
      CL_Vec3_SetLen(reinterpret_cast<float*>(act + 0x234U),
                     reinterpret_cast<const float*>(act + 0x234U), 1.0f);
      wr_u32(act, 0x754U, rd_u32(act, 0x240U));
      CL_Cpc_SetMotionClip(act, 0x252U);
      act[0x1db] = 1U;
      break;
    }
    case 1:
      if (rd_i16(act, 0x6a8U) == 10) CL_Legion_EnableBoneTextures(act, 1U);
      if (rd_i16(act, 0x6a8U) == 0x28) CL_Legion_DisableBoneTextures(act, 1U);
      if (act[0x716] != 0U) {
        CL_Cpc_SetMotionClipBlend(act, 0x250U, 20U);
        act[0x1db] = 2U;
      }
      break;
    case 2:
      if (rd_i16(act, 0x6a8U) == 1) CL_Legion_EnableBoneTextures(act, 2U);
      if (rd_i16(act, 0x6a8U) == 0x32) CL_Legion_DisableBoneTextures(act, 2U);
      if (rd_i16(act, 0x6a8U) == 0x3c) act[0x1db] = 3U;
      break;
    case 3:
      CL_Unk0045b2f0(act, 20);
      break;
    default:
      break;
  }
}

// 0x0045c4e0
extern "C" void CL_CDECL CL_Legion_Grab0045c4e0(void* actor_v, uint8_t* rec) {
  (void)rec;
  uint8_t* act = static_cast<uint8_t*>(actor_v);
  wr_u16(act, 0x1e08U, 0xffffU);
  switch (act[0x1db]) {
    case 0:
      CL_Cpc_SetMotionClip(act, 0x204U);
      CL_Cpc_StepMotionTime(act, 0U, 20.0f, 0);
      CL_Legion_EnableBoneTextures(act, 2U);
      CL_Legion_DisableBoneTextures(act, 1U);
      act[0x1db] = 1U;
      break;
    case 1:
      if (rd_i16(act, 0x6a8U) == 0x3a) {
        const uint32_t tier = (rd_u32(mc_u8(), 0x2cU) >> 4U) & 0x0fU;
        act[0x1db] = 2U;
        wr_i16(act, 0x1dcU, static_cast<int16_t>(tier + 3U));
      }
      break;
    case 2:
      CL_Legion_EnableBoneTextures(act, 2U);
      CL_Legion_EnableBoneTextures(act, 1U);
      if (rd_i16(act, 0x1dcU) == 3) {
        CL_Cpc_SetMotionClipBlend(act, 0x20eU, 20U);
      } else {
        CL_Cpc_SetMotionClip(act, 0x20eU);
      }
      act[0x1db] = 3U;
      break;
    case 3: {
      if (act[0x716] != 0U) {
        const int16_t next_cnt = static_cast<int16_t>(rd_i16(act, 0x1dcU) - 1);
        wr_i16(act, 0x1dcU, next_cnt);
        act[0x1db] = (next_cnt > 0) ? 2U : 4U;
      }
      const int32_t next_fr = static_cast<int32_t>(rd_i16(act, 0x6a8U)) + 1;
      const int32_t total_fr = static_cast<int32_t>(rd_u16(act, 0x6a6U));
      if (next_fr < total_fr) {
        CL_Cpc_StepMotionTime(act, 0U, static_cast<float>(next_fr), 0);
      } else {
        const int16_t next_cnt = static_cast<int16_t>(rd_i16(act, 0x1dcU) - 1);
        wr_i16(act, 0x1dcU, next_cnt);
        act[0x1db] = (next_cnt > 0) ? 2U : 4U;
      }
      break;
    }
    case 4:
      CL_Legion_DisableBoneTextures(act, 2U);
      CL_Legion_DisableBoneTextures(act, 1U);
      CL_Cpc_SetMotionClipBlend(act, 2U, 20U);
      act[0x1db] = 5U;
      break;
    case 5:
      if (rd_i16(act, 0x6a8U) == 0x28) {
        CL_Cpc_SetMotionClipBlend(act, 0x226U, 20U);
        act[0x1db] = 6U;
      }
      break;
    case 6:
      if (rd_i16(act, 0x6a8U) == 0x46) {
        CL_Legion_EnableBoneTextures(act, 2U);
        CL_Legion_DisableBoneTextures(act, 1U);
        CL_Cpc_SetMotionClipBlend(act, 0x1cU, 20U);
        act[0x1db] = 7U;
      }
      break;
    case 7:
      if (rd_i16(act, 0x6a8U) == 0x6e) {
        CL_Legion_EnableBoneTextures(act, 2U);
        CL_Legion_EnableBoneTextures(act, 1U);
        CL_Cpc_SetMotionClipBlend(act, 0x20U, 20U);
        act[0x1db] = 8U;
      }
      break;
    case 8:
      if (rd_i16(act, 0x6a8U) == 0x5a) {
        act[0x1db] = 9U;
        CL_Unk0045b2f0(act, 20);
      }
      break;
    case 9:
      CL_Unk0045b2f0(act, 20);
      break;
    default:
      break;
  }
}

// 0x0045c950
extern "C" void CL_CDECL CL_Legion_Grab0045c950(void* actor_v, uint8_t* rec) {
  (void)rec;
  uint8_t* act = static_cast<uint8_t*>(actor_v);
  wr_u16(act, 0x1e08U, 0xffffU);
  switch (act[0x1db]) {
    case 0:
      act[0x1df6] = 1U;
      CL_Cpc_SetMotionClip(act, 0x222U);
      CL_Legion_EnableBoneTextures(act, 2U);
      CL_Legion_EnableBoneTextures(act, 1U);
      act[0x1db] = 1U;
      break;
    case 1: {
      const int16_t fr = rd_i16(act, 0x6a8U);
      if (fr == 0x14) {
        CL_Sound_PlaySe(0x210c00, 0x7f, -1, -1);
      }
      if (fr == 0x5f) {
        const float* pos = reinterpret_cast<const float*>(act + 0x750U);
        CL_Camera_AddShake(2, pos, 20.0f, 0.1f, 4.0f, 30, 400.0f);
        const uint8_t* bn = get_bone_ptr(act, 4U);
        if (bn) {
          CL_Fx_SpawnSlamShockwave(reinterpret_cast<const float*>(bn + 0xf0U));
        }
        CL_Pad_SetVibration(10, 20, 0xb4, 0, 0);
        CL_Sound_PlaySe(0x210700, 0x7f, -1, -1);
      }
      if (static_cast<int32_t>(fr) == static_cast<int32_t>(rd_u16(act, 0x6a6U)) - 20) {
        act[0x1db] = 4U;
      }
      break;
    }
    case 4:
      CL_Unk0045b2f0(act, 20);
      break;
    default:
      break;
  }
}

// 0x0045cc50
extern "C" void CL_CDECL CL_Legion_Grab0045cc50(void* actor_v, uint8_t* rec) {
  (void)rec;
  uint8_t* act = static_cast<uint8_t*>(actor_v);
  void* tgt = CL_Handle_Resolve(rd_u32(act, 0x284U));
  wr_u16(act, 0x1e08U, 0xffffU);
  if (!tgt) {
    act[0x1db] = 4U;
  }
  switch (act[0x1db]) {
    case 0:
      act[0x1df6] = 1U;
      CL_Cpc_SetMotionClip(act, 0x22aU);
      act[0x1db] = 1U;
      break;
    case 1:
      if (static_cast<int32_t>(rd_i16(act, 0x6a8U)) == static_cast<int32_t>(rd_u16(act, 0x6a6U)) - 10) {
        act[0x1db] = 4U;
      }
      break;
    case 4:
      CL_Unk0045b2f0(act, 10);
      break;
    default:
      break;
  }
}

// 0x0045ced0
extern "C" void CL_CDECL CL_Legion_Grab0045ced0(void* actor_v, uint8_t* rec) {
  uint8_t* act = static_cast<uint8_t*>(actor_v);
  uint8_t* tgt = static_cast<uint8_t*>(CL_Handle_Resolve(rd_u32(act, 0x284U)));
  wr_u16(act, 0x1e08U, 0xffffU);
  if (!tgt) {
    act[0x1db] = 5U;
  }
  switch (act[0x1db]) {
    case 0:
      CL_Cpc_SetMotionClip(act, 0x218U);
      act[0x1db] = 1U;
      break;
    case 1:
      if (rd_i16(act, 0x6a8U) == 0x53) {
        CL_Player_ZeroVel(act);
        CL_Player_ZeroVel(tgt);
        wr_f32(act, 0x1f8U, 1.5f);
        wr_f32(act, 0x208U, 0.0f);
        wr_f32(tgt, 0x1f8U, 4.5f);
        wr_f32(tgt, 0x208U, 0.0f);
        const float y = rd_f32(act, 0x744U);
        wr_f32(tgt, 0x1f4U, -std::sin(y) * 1.5f);
        wr_f32(tgt, 0x1fcU, -std::cos(y) * 1.5f);
        act[0x1db] = 2U;
      }
      break;
    case 2:
      if (rd_i16(act, 0x6a8U) == 0x59) {
        CL_Player_ZeroVel(tgt);
        wr_f32(tgt, 0x1f8U, 1.5f);
        wr_f32(tgt, 0x208U, 0.0f);
        CL_Cpc_DisableLayer(act + 0x2e4U, 0U);
        CL_Cpc_DisableLayer(act + 0x2e4U, 1U);
        CL_Cpc_DisableLayer(tgt + 0x2e4U, 0U);
        CL_Cpc_DisableLayer(tgt + 0x2e4U, 1U);
      }
      CL_Player_StepVel(act);
      CL_Player_StepVel(tgt);
      if (rec && CL_Actor_CheckBoneGroundHeight(tgt, reinterpret_cast<const int8_t*>(rec + 0x14U)) != 0U) {
        const float* pos = reinterpret_cast<const float*>(act + 0x750U);
        CL_Camera_AddShake(2, pos, 25.0f, 0.1f, 3.2000000476837158f, 50, 120.0f);
        const uint8_t* bn4 = get_bone_ptr(tgt, 4U);
        if (bn4) {
          CL_Fx_SpawnSlamShockwave(reinterpret_cast<const float*>(bn4 + 0xf0U));
        }
        CL_Sound_PlayActorCatSe(0x13U, 6, pos, act);
        CL_Pad_SetVibration(10, 20, 0x50, 0, 0);
        const uint32_t ground_y = rd_u32(tgt, 0x240U);
        wr_u32(tgt, 0x754U, ground_y);
        wr_u32(act, 0x754U, ground_y);
        const int16_t fr = rd_i16(act, 0x6a8U);
        if (fr > 0x53 && fr < 0x59) {
          CL_Cpc_StepMotionTime(act, 0U, 89.0f, 0);
          CL_Cpc_StepMotionTime(tgt, 0U, 89.0f, 0);
        }
        CL_Cpc_EnableLayer(act + 0x2e4U, 0U);
        CL_Cpc_EnableLayer(act + 0x2e4U, 1U);
        CL_Cpc_EnableLayer(tgt + 0x2e4U, 0U);
        CL_Cpc_EnableLayer(tgt + 0x2e4U, 1U);
        act[0x1db] = 3U;
      }
      break;
    case 3:
      if (tgt && tgt[0x716] != 0U) {
        tgt[0x1db] = static_cast<uint8_t>(tgt[0x1db] + 1U);
        act[0x1db] = 4U;
      }
      break;
    case 4:
      if (static_cast<int32_t>(rd_i16(act, 0x6a8U)) >= static_cast<int32_t>(rd_u16(act, 0x6a6U)) - 20) {
        act[0x1db] = 5U;
      }
      break;
    default:
      CL_Unk0045b2f0(act, 20);
      break;
  }
}

// ===========================================================================
// 2. Malice 0x22 Handlers (0x0045e780 .. 0x0045fe40)
// ===========================================================================

// 0x0045e780
extern "C" void CL_CDECL CL_Legion_MaliceSp1_0045e780(void* actor_v) {
  uint8_t* act = static_cast<uint8_t*>(actor_v);
  // 0x0045e78d: refresh this 16-bit timer before dispatching any substate.
  wr_i16(act, 0x1e08U, 0x3c);
  switch (act[0x1da]) {
    case 0: {
      // 0x0045e7a6..0x0045e7d8: initialize velocity, unit mask and player yaw.
      CL_Player_ZeroVel(act);
      act[0x188] = 0U;
      const unsigned shift = static_cast<uint8_t>(act[0x21]) & 31U;
      *menu_slot_u8(0x00ad2e8dU) |= static_cast<uint8_t>(1U << shift);
      wr_u32(act, 0x744U, rd_u32(p0_u8(), 0x744U));
      act[0x1da] = 1U;
      [[fallthrough]];
    }
    case 1: {
      // 0x0045e7df..0x0045e827: states 0 and 1 share the ready check.
      if (act[0x716] != 0U) {
        // The 16-bit read uses a four-byte stride and can extend into adjacent
        // EXE data when the four-bit index exceeds the four duration entries.
        static const uint16_t kDurationWords[16] = {
          0x003c, 0x005a, 0x0078, 0x0096, 0xe680, 0xe780, 0xed40, 0x7900,
          0xf2b0, 0xf2c0, 0xf2d0, 0xf760, 0xf9d0, 0xdad0, 0x0224, 0x0000
        };
        const uint32_t index = (rd_u32(mc_u8(), 0x2cU) >> 8U) & 0x0fU;
        wr_i16(act, 0x1deU, 0);
        wr_i16(act, 0x1dcU, static_cast<int16_t>(kDurationWords[index]));
        CL_Cpc_SetMotionClip(act, 0x214U);
        act[0x1da] = 2U;
      }
      return;
    }
    case 2: {
      // 0x0045e828..0x0045ea08: aim, fire at eight-tick intervals,
      // steer between shots, and count down the attack duration.
      legion_malice_aim_helper_0045ead0(act);
      if (CL_Pad_SetVibration(0, 0, 0, 0, 0) == 0U) {
        const int32_t duration = rd_u16(act, 0x1dcU);
        CL_Pad_SetVibration(duration, duration, 0x40, 0, 0);
      }
      const uint16_t shot_timer = rd_u16(act, 0x1deU);
      if (shot_timer == 0U) {
        const int32_t kind = static_cast<int32_t>((rd_u32(mc_u8(), 0x2cU) >> 8U) & 0x0fU);
        CL_Proj_SpawnHomingTrail(reinterpret_cast<uint32_t*>(act),
                                 reinterpret_cast<const float*>(act + 0x264U), kind);
        CL_Sound_PlayActorCatSe(0x14U, 0, reinterpret_cast<const float*>(act + 0x750U), act);
        wr_u16(act, 0x1deU, 8U);
      } else {
        wr_u16(act, 0x1deU, static_cast<uint16_t>(shot_timer - 1U));
        const float yaw = rd_f32(act, 0x744U);
        const float delta = wrap_pi(rd_f32(act, 0x278U) - yaw);
        wr_f32(act, 0x744U, wrap_pi(yaw + delta * 0.2f));
      }
      const uint16_t duration = static_cast<uint16_t>(rd_u16(act, 0x1dcU) - 1U);
      wr_u16(act, 0x1dcU, duration);
      if (duration == 0U) {
        CL_Cpc_SetMotionClip(act, 0x216U);
        act[0x1da] = 3U;
      }
      return;
    }
    case 3: {
      // 0x0045ea0a..0x0045ea4e: begin fading at the midpoint, then
      // immediately execute the first fade step.
      const uint32_t length = rd_u16(act, 0x6a6U);
      const uint32_t half = length >> 1U;
      if (rd_i16(act, 0x6a8U) != static_cast<int32_t>(half)) return;
      act[0x900] = 0x80U;
      wr_i16(act, 0x1e2U, 0x80);
      act[0x1da] = 4U;
      const int32_t divisor = static_cast<int32_t>(length - half) - 10;
      if (CL_PORT_GUARD(divisor == 0, "Arrow special fade zero divisor")) return;
      wr_i16(act, 0x1deU, static_cast<int16_t>(128 / divisor));
      [[fallthrough]];
    }
    case 4: {
      // 0x0045ea4e..0x0045ea8d: subtract the signed 16-bit fade step.
      const uint16_t raw = static_cast<uint16_t>(rd_u16(act, 0x1e2U) - rd_u16(act, 0x1deU));
      int16_t alpha = static_cast<int16_t>(raw);
      if (alpha < 1) {
        alpha = 1;
        act[0x1e10] = 2U;
        act[0x1da] = 5U;
      }
      wr_i16(act, 0x1e2U, alpha);
      act[0x900] = static_cast<uint8_t>(alpha);
      return;
    }
    case 5: {
      // 0x0045ea8e..0x0045eaaf: retire the actor, then clear its unit bit.
      CL_Enemy_FreeAndDrop(act);
      const unsigned shift = static_cast<uint8_t>(act[0x21]) & 31U;
      *menu_slot_u8(0x00ad2e8dU) &= static_cast<uint8_t>(~(1U << shift));
      return;
    }
    default:
      return;
  }
}

// 0x0045ed40
extern "C" void CL_CDECL CL_Legion_MaliceSp2_0045ed40(void* actor_v) {
  uint8_t* act = static_cast<uint8_t*>(actor_v);
  void* tgt = CL_Handle_Resolve(rd_u32(act, 0x284U));
  void* lock_tgt = CL_Handle_Resolve(rd_u32(menu_slot_u8(0x00ad2ea0U), 0U));
  if (CL_Player_CheckFall(act) != 0U) return;
  // 0x0045ed53..0x0045ed8f: no formation advance before the substate dispatch.
  if (lock_tgt != nullptr) tgt = lock_tgt;
  if (menu_slot_u8(0x00ad2e9bU)[0] == 0U) {
    CL_Unk0047e450(act, 0.001500000013038516f, 1.0f, 0.8999999761581421f);
  }
  switch (act[0x1da]) {
    case 0: {
      // 0x0045ed96..0x0045edc6 initializes and falls through to target search.
      wr_u16(act, 0x1e08U, 0U);
      const uint16_t motion = rd_u16(act, 0x6a4U);
      if (motion != 0x206U && motion != 0x200U) {
        CL_Cpc_SetMotionClipBlend(act, 0x204U, 0x14U);
      }
      wr_u32(act, 0x284U, 0U);
      act[0x1da] = 1U;
      [[fallthrough]];
    }
    case 1: {
      // 0x0045edcd..0x0045edf0 stores the first visible actor's handle.
      if (CL_Combat_FindTargetInRangeIfTileValid(act, 0.01f, 128.0f, -1.0f) != 0U) {
        const uint8_t* vis = CL_GLOBAL_PTR(uint8_t, g_WallColScratch, 0x00b1db48);
        const uint8_t* candidate = cl_ptr32_decode<const uint8_t>(rd_u32(vis, 0x48U));
        wr_u32(act, 0x284U, rd_u32(candidate, 0U));
      }
      [[fallthrough]];
    }
    case 2: {
      // 0x0045edf6..0x0045ef5b: lock target overrides, then set up the turn.
      tgt = CL_Handle_Resolve(rd_u32(act, 0x284U));
      if (lock_tgt != nullptr) {
        tgt = lock_tgt;
        wr_u32(act, 0x284U, rd_u32(lock_tgt, 0U));
      }
      float delta = 0.0f;
      if (tgt != nullptr) {
        float diff[4] = {};
        CL_Vec4_SubProxy(diff, reinterpret_cast<const float*>(act + 0x750U),
                         reinterpret_cast<const float*>(static_cast<const uint8_t*>(tgt) + 0x750U));
        diff[1] = 0.0f;
        float yaw = rd_f32(act, 0x744U);
        if (CL_Vec3_LengthProxy(diff) > 0.01f) {
          yaw = CL_Vec3_Atan2XZ(diff);
          if (yaw < -kPi) yaw = -kPi;
          if (yaw > kPi) yaw = kPi;
        }
        delta = wrap_pi(yaw - rd_f32(act, 0x744U));
        if (std::fabs(delta) < 0.02f) delta = 0.0f;
      }
      wr_f32(act, 0x1dd8U, delta * 0.2f);
      wr_i16(act, 0x1dcU, delta == 0.0f ? 0 : 5);
      act[0x1da] = 3U;
      return;
    }
    case 3: {
      // 0x0045ef62..0x0045f093 resolves the actor's target again and aims
      // from the root bone at the target's indexed bone and packed offset.
      tgt = CL_Handle_Resolve(rd_u32(act, 0x284U));
      if (tgt != nullptr) {
        const uint8_t* target = static_cast<const uint8_t*>(tgt);
        const uint8_t* root = cl_ptr32_decode<const uint8_t>(rd_u32(act, 0x314U));
        const uint8_t* bone = cl_ptr32_decode<const uint8_t>(
            rd_u32(target, 0x2e4U + 4U * target[0x1e33U]));
        if (!CL_PORT_GUARD(root == nullptr || bone == nullptr,
                           "Arrow special missing aim bone")) {
          const float local[4] = {0.0f, -0.2f, 0.0f, 1.0f};
          float origin[4], offset[4], target_pos[4], aim[4];
          CL_Fx_Vec3TransformCoordMat(origin, reinterpret_cast<const float*>(root + 0xc0U), local);
          CL_TempMat_Load(reinterpret_cast<const float*>(bone + 0xc0U));
          CL_Color_UnpackSignedBytesToVec4(offset, rd_u32(target, 0x1e30U));
          CL_TempMat_TransformVec3Mat(target_pos, offset);
          CL_Vec4_SubProxy(aim, target_pos, origin);
          aim[0] = CL_Vec3_LengthProxy(aim);
          wr_f32(act, 0x740U, wrap_pi(CL_Vec2_Atan2YX(aim)));
        }
      } else {
        wr_f32(act, 0x740U, 0.0f);
      }
      // 0x0045f099..0x0045f0fd turns every tick and transitions when the
      // signed 16-bit countdown expires, independent of animation frame.
      const float yaw = wrap_pi(rd_f32(act, 0x744U) + rd_f32(act, 0x1dd8U));
      wr_f32(act, 0x744U, yaw);
      wr_f32(act, 0x1dd4U, yaw);
      const int16_t timer = static_cast<int16_t>(rd_u16(act, 0x1dcU) - 1U);
      wr_i16(act, 0x1dcU, timer);
      if (timer <= 0) {
        CL_Cpc_SetMotionClipBlend(act, 0x200U, 10U);
        act[0x1da] = 4U;
      }
      return;
    }
    case 4: {
      // 0x0045f104..0x0045f194: construct the shot goal and start its delay.
      if (CL_Pad_SetVibration(0, 0, 0, 0, 0) == 0U) {
        CL_Pad_SetVibration(6, 0, 0, 0, 0);
      }
      const float yaw = rd_f32(act, 0x744U);
      wr_f32(act, 0x264U, rd_f32(act, 0x750U) - 128.0f * std::sin(yaw));
      wr_f32(act, 0x268U, rd_f32(act, 0x240U) - 16.0f);
      wr_f32(act, 0x26cU, rd_f32(act, 0x758U) - 128.0f * std::cos(yaw));
      wr_f32(act, 0x270U, 1.0f);
      const int32_t kind = 6 + static_cast<int32_t>((rd_u32(mc_u8(), 0x30U) >> 8U) & 0xfU);
      CL_Proj_SpawnHomingTrail(reinterpret_cast<uint32_t*>(act),
                               reinterpret_cast<const float*>(act + 0x264U), kind);
      wr_i16(act, 0x1deU, 3);
      act[0x1da] = 5U;
      return;
    }
    case 5: {
      // 0x0045f19b..0x0045f1df: signed delay, sound and recovery motion.
      const int16_t timer = static_cast<int16_t>(rd_u16(act, 0x1deU) - 1U);
      wr_i16(act, 0x1deU, timer);
      if (timer <= 0) {
        CL_Sound_PlayActorCatSe(0x14U, 0, reinterpret_cast<const float*>(act + 0x750U), act);
        CL_Cpc_SetMotionClipBlend(act, 0x206U, 10U);
        wr_i16(act, 0x1dcU, 0);
        wr_i16(act, 0x1deU, 4);
        act[0x1da] = 6U;
      }
      return;
    }
    case 6: {
      // 0x0045f1e6..0x0045f26a: delay, held-input count, then trigger or recovery.
      const int16_t delay = static_cast<int16_t>(rd_u16(act, 0x1deU) - 1U);
      wr_i16(act, 0x1deU, delay);
      if (delay > 0) return;
      const uint8_t* cfg = reinterpret_cast<const uint8_t*>(
          CL_GLOBAL_PTR(uint32_t, g_GameConfig, 0x00ad0410));
      const uint16_t mask = rd_u16(cfg, 2U);
      const uint8_t* player = p0_u8();
      const int16_t held = (rd_u32(player, 0x1e6cU) & mask) != 0U
          ? static_cast<int16_t>(rd_u16(act, 0x1dcU) + 1U) : 0;
      wr_i16(act, 0x1dcU, held);
      if (held > 15) {
        CL_Actor_SetState(act, 0U);
      } else if ((rd_u32(player, 0x1e74U) & mask) != 0U) {
        act[0x1da] = 0U;
      } else if (act[0x716U] != 0U) {
        CL_Cpc_SetMotionClipBlend(act, 0x208U, 10U);
        act[0x1da] = 7U;
      }
      return;
    }
    case 7:
      if (act[0x716] != 0U) {
        CL_Actor_SetState(act, 0U);
      }
      return;
    default:
      return;
  }
}

// 0x0045f2d0
extern "C" void CL_CDECL CL_Legion_MaliceSp6_0045f2d0(void* actor_v) {
  uint8_t* act = static_cast<uint8_t*>(actor_v);
  if (act[0x1da] < 6U) {
    if (CL_Enemy_CheckLedgeHeight(act) != 0U) {
      act[0x1da] = 6U;
    } else if (menu_slot_u8(0x00ad2e9bU)[0] == 0U) {
      CL_Unk0047e450(act, 0.001500000013038516f, 1.0f, 0.8999999761581421f);
    }
  }
  switch (act[0x1da]) {
    case 0: {
      wr_u32(act, 0x284U, 0U);
      float diff[4] = {};
      CL_Vec4_SubProxy(diff, reinterpret_cast<const float*>(act + 0x264U),
                       reinterpret_cast<const float*>(act + 0x750U));
      if (CL_Vec3_LengthProxy(diff) > 0.009999999776482582f) {
        wr_f32(act, 0x1e60U, wrap_pi(CL_Vec3_Atan2XZ(diff) + kPi));
      } else {
        wr_f32(act, 0x1e60U, rd_f32(act, 0x744U));
      }
      const float dyaw = wrap_pi(rd_f32(act, 0x1e60U) - rd_f32(act, 0x744U));
      wr_i16(act, 0x1dcU, 5);
      if (CL_Math_Fabs(dyaw) > 0.001500000013038516f) {
        wr_f32(act, 0x1dd8U, dyaw / 5.0f);
      } else {
        const float ty = rd_f32(act, 0x1e60U);
        wr_f32(act, 0x1dd8U, 0.0f);
        wr_f32(act, 0x278U, ty);
        wr_f32(act, 0x744U, ty);
      }
      act[0x1da] = 1U;
      [[fallthrough]];
    }
    case 1: {
      const int16_t rem = static_cast<int16_t>(rd_i16(act, 0x1dcU) - 1);
      wr_i16(act, 0x1dcU, rem);
      if (rem <= 0) {
        CL_Cpc_SetMotionClipBlend(act, 0x200U, 3U);
        act[0x1da] = 2U;
        return;
      }
      const float ny = wrap_pi(rd_f32(act, 0x744U) + rd_f32(act, 0x1dd8U));
      wr_f32(act, 0x278U, ny);
      wr_f32(act, 0x744U, ny);
      const uint8_t* root_bn = cl_ptr32_decode<const uint8_t>(rd_u32(act, 0x314U));
      float v18[4] = {};
      if (root_bn) {
        const float local_v[4] = { 0.0f, -0.20000000298023224f, 0.0f, 1.0f };
        CL_Fx_Vec3TransformCoordMat(v18, reinterpret_cast<const float*>(root_bn + 0xc0U), local_v);
      }
      float dv[4] = {};
      CL_Vec4_SubProxy(dv, reinterpret_cast<const float*>(act + 0x264U), v18);
      float xz_d = CL_Vec3_LengthProxy(dv);
      float pv[4] = { xz_d, dv[1], 0.0f, 0.0f };
      wr_f32(act, 0x740U, wrap_pi(CL_Vec2_Atan2YX(pv)));
      return;
    }
    case 2:
      if (rd_i16(act, 0x6a8U) == 2) {
        if (CL_Pad_SetVibration(0, 0, 0, 0, 0) == 0U) {
          CL_Pad_SetVibration(6, 0, 0, 0, 0);
        }
        CL_Proj_SpawnHomingTrail(reinterpret_cast<uint32_t*>(act),
                                 reinterpret_cast<const float*>(act + 0x264U), 4);
        CL_Sound_PlayActorCatSe(0x14U, 0, reinterpret_cast<const float*>(act + 0x750U), act);
        act[0x1da] = 3U;
      }
      return;
    case 3:
      if (rd_i16(act, 0x6a8U) >= 10 || act[0x716] != 0U) {
        CL_Actor_SetState(act, 0U);
      }
      return;
    case 6: {
      const uint8_t* desc = cl_ptr32_decode<const uint8_t>(rd_u32(act, 0x1dc8U));
      act[0x1df6] = 1U;
      wr_f32(act, 0x740U, 0.0f);
      wr_f32(act, 0x1f8U, 0.0f);
      wr_f32(act, 0x1f4U, rd_f32(act, 0x1e4U) * 1.000499963760376f);
      wr_f32(act, 0x208U, desc ? rd_f32(desc, 0x3cU) : 0.0f);
      wr_f32(act, 0x210U, 0.0f);
      wr_f32(act, 0x20cU, 0.0f);
      wr_f32(act, 0x204U, 0.0f);
      wr_f32(act, 0x1fcU, rd_f32(act, 0x1ecU) * 1.000499963760376f);
      wr_f32(act, 0x200U, 0.0f);
      CL_Cpc_SetMotionClipBlend(act, 0x16U, 0x1eU);
      act[0x1da] = 7U;
      return;
    }
    case 7:
      if (CL_Player_CheckFootGround(act) != 0U) {
        wr_u32(act, 0x754U, rd_u32(act, 0x240U));
        act[0x1df6] = 0U;
        CL_Player_ZeroVel(act);
        act[0x1da] = 0U;
      } else {
        CL_Player_StepVel(act);
      }
      return;
    default:
      return;
  }
}

// 0x0045f760
extern "C" void CL_CDECL CL_Legion_MaliceSp7_0045f760(void* actor_v) {
  uint8_t* act = static_cast<uint8_t*>(actor_v);
  if (CL_Player_CheckFall(act) != 0U) return;
  switch (act[0x1da]) {
    case 0: {
      uint8_t* tgt = static_cast<uint8_t*>(CL_Handle_Resolve(rd_u32(act, 0x284U)));
      wr_i16(act, 0x1e0U, 0);
      wr_f32(act, 0x1dd8U, 0.0f);
      if (tgt) {
        float diff[4] = {};
        CL_Vec4_SubProxy(diff, reinterpret_cast<const float*>(act + 0x750U),
                         reinterpret_cast<const float*>(tgt + 0x750U));
        diff[1] = 0.0f;
        float aim = rd_f32(act, 0x744U);
        if (CL_Vec3_LengthProxy(diff) > 1.0f) {
          aim = CL_Vec3_Atan2XZ(diff);
          if (aim < -kPi) aim = -kPi;
          else if (aim > kPi) aim = kPi;
        }
        const float dy = wrap_pi(aim - rd_f32(act, 0x744U));
        wr_i16(act, 0x1e0U, (dy <= 0.0f) ? 1 : 0);
        wr_f32(act, 0x1dd8U, CL_Math_Fabs(dy) * 0.10000000149011612f);
      }
      act[0x1da] = 1U;
      [[fallthrough]];
    }
    case 1:
      if (rd_i16(act, 0x6a8U) >= 10) {
        wr_f32(act, 0x200U, 1.2000000476837158f);
        wr_f32(act, 0x210U, 0.0f);
        act[0x1da] = 2U;
      } else {
        const float step = rd_f32(act, 0x1dd8U);
        float y = rd_f32(act, 0x744U) + ((rd_i16(act, 0x1e0U) != 0) ? -step : step);
        y = wrap_pi(y);
        wr_f32(act, 0x744U, y);
        wr_f32(act, 0x1dd4U, y);
        uint8_t* sq = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x288U));
        if (sq) wr_f32(sq, 0xa8U, y);
        return;
      }
      [[fallthrough]];
    case 2:
      if (act[0x716] == 0U && rd_i16(act, 0x6a8U) < 20) {
        CL_Player_ApplyVelThunk(act);
        return;
      }
      act[0x1da] = 3U;
      CL_Actor_SetState(act, 0U);
      return;
    default:
      CL_Actor_SetState(act, 0U);
      return;
  }
}

// 0x0045f9d0
extern "C" void CL_CDECL CL_Legion_MaliceSp8_0045f9d0(void* actor_v) {
  uint8_t* act = static_cast<uint8_t*>(actor_v);
  uint8_t* tgt = static_cast<uint8_t*>(CL_Handle_Resolve(rd_u32(act, 0x284U)));
  uint8_t* lock_tgt = static_cast<uint8_t*>(CL_Handle_Resolve(rd_u32(menu_slot_u8(0x00ad2ea0U), 0U)));
  if (CL_Player_CheckFall(act) != 0U) return;
  // 0x0045fa07 passes the zero result of the successful fall check.
  if (CL_Squad_FormationAdvance(act, 10000.0f, 0U) != 0U) return;
  if (lock_tgt != nullptr) tgt = lock_tgt;
  if (menu_slot_u8(0x00ad2e9bU)[0] == 0U) {
    CL_Unk0047e450(act, 0.001500000013038516f, 1.0f, 0.8999999761581421f);
  }
  switch (act[0x1da]) {
    case 0:
      if (!tgt) {
        CL_Actor_SetState(act, 0U);
        return;
      }
      wr_u16(act, 0x1e08U, 0U);
      CL_Cpc_SetMotionClipBlend(act, 0x204U, 20U);
      {
        float diff[4] = {};
        CL_Vec4_SubProxy(diff, reinterpret_cast<const float*>(act + 0x750U),
                         reinterpret_cast<const float*>(tgt + 0x750U));
        diff[1] = 0.0f;
        const float tyaw = clamp_pi_and_abs_check(diff, rd_f32(act, 0x744U));
        const uint8_t* tdesc = cl_ptr32_decode<const uint8_t>(rd_u32(tgt, 0x1dc8U));
        const float aim_y = (tdesc ? rd_f32(tdesc, 0x74U) : 0.0f) * 0.5f + rd_f32(tgt, 0x754U);
        wr_f32(act, 0x270U, 1.0f);
        wr_f32(act, 0x264U, rd_f32(act, 0x750U) - std::sin(tyaw) * 128.0f);
        wr_f32(act, 0x268U, aim_y);
        wr_f32(act, 0x26cU, rd_f32(act, 0x758U) - std::cos(tyaw) * 128.0f);
        const float dy = wrap_pi(tyaw - rd_f32(act, 0x744U));
        float step = dy * 0.10000000149011612f;
        if (CL_Math_Fabs(step) < 0.019999999552965164f) step = 0.0f;
        wr_f32(act, 0x1dd8U, step);
        act[0x1da] = 2U;
      }
      [[fallthrough]];
    case 2: {
      const float step = rd_f32(act, 0x1dd8U);
      wr_i16(act, 0x1dcU, (step == 0.0f) ? 2 : 10);
      act[0x1da] = 3U;
      return;
    }
    case 3: {
      if (tgt) {
        const uint8_t* root_bn = cl_ptr32_decode<const uint8_t>(rd_u32(act, 0x314U));
        float v38[4] = {};
        if (root_bn) {
          const float v18[4] = { 0.0f, -0.20000000298023224f, 0.0f, 1.0f };
          CL_Fx_Vec3TransformCoordMat(v38, reinterpret_cast<const float*>(root_bn + 0xc0U), v18);
        }
        const uint8_t* tgt_bn = get_bone_ptr(tgt, tgt[0x1e33]);
        float v48[4] = {};
        if (tgt_bn) {
          CL_TempMat_Load(tgt_bn + 0xc0U);
          float unp[4] = {};
          CL_Color_UnpackSignedBytesToVec4(unp, rd_u32(tgt, 0x1e30U));
          CL_TempMat_TransformVec3Mat(v48, unp);
        }
        float aim[4] = {};
        CL_Vec4_SubProxy(aim, v48, v38);
        float xz_d = CL_Vec3_LengthProxy(aim);
        float pv[4] = { xz_d, aim[1], 0.0f, 0.0f };
        wr_f32(act, 0x740U, wrap_pi(CL_Vec2_Atan2YX(pv)));
      }
      // 0x0045fd1a..0x0045fd8c: always turn, count down, and advance to case 4 even if tgt died.
      const float ny = wrap_pi(rd_f32(act, 0x744U) + rd_f32(act, 0x1dd8U));
      wr_f32(act, 0x744U, ny);
      wr_f32(act, 0x1dd4U, ny);
      const int16_t t = static_cast<int16_t>(rd_i16(act, 0x1dcU) - 1);
      wr_i16(act, 0x1dcU, t);
      if (t <= 0) {
        CL_Cpc_SetMotionClipBlend(act, 0x200U, 10U);
        act[0x1da] = 4U;
      }
      return;
    }
    case 4:
      if (rd_i16(act, 0x6a8U) == 2) {
        CL_Proj_SpawnHomingTrail(reinterpret_cast<uint32_t*>(act),
                                 reinterpret_cast<const float*>(act + 0x264U), 5);
        CL_Sound_PlayActorCatSe(0x14U, 0, reinterpret_cast<const float*>(act + 0x750U), act);
        act[0x1da] = 5U;
      }
      return;
    case 5:
      if (act[0x716] != 0U) {
        CL_Cpc_SetMotionClipBlend(act, 0x208U, 10U);
        act[0x1da] = 7U;
      }
      return;
    case 7:
      if (act[0x716] != 0U) {
        CL_Squad_SetUnitCooldownAndClearTarget(act);
        CL_Actor_SetState(act, 0U);
      }
      return;
    default:
      return;
  }
}

// 0x0045fe40
extern "C" void CL_CDECL CL_Legion_MaliceSpDisp0045fe40(void* actor_v) {
  static const FnLegionSub kFns[10] = {
    CL_Legion_SpawnHoldFloorTick1,
    CL_Legion_MaliceSp1_0045e780,
    CL_Legion_MaliceSp2_0045ed40,
    CL_Enemy_SpWaitAnimEnd,
    CL_Legion_Sp4_FadeOutThunk0045f2b0,
    CL_Legion_Sp5_TeleportFadeThunk0045f2c0,
    CL_Legion_MaliceSp6_0045f2d0,
    CL_Legion_MaliceSp7_0045f760,
    CL_Legion_MaliceSp8_0045f9d0,
    CL_Enemy_SpReturnIdle,
  };
  static const uint16_t kClips[10] = {
    0x0224U, 0x0212U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0210U, 0x0000U, 0x0000U
  };
  legion_sp_dispatch_common(actor_v, kFns, kClips, 10U, false);
}

// ===========================================================================
// 3. Guilt 0x20 Handlers (0x004586b0 .. 0x004597d0)
// ===========================================================================

// 0x004586b0
extern "C" void CL_CDECL CL_Legion_GuiltSp1_004586b0(void* actor_v) {
  uint8_t* act = static_cast<uint8_t*>(actor_v);
  wr_u16(act, 0x1e08U, 0xffffU);
  switch (act[0x1da]) {
    case 0:
      act[0x1df6] = 0U;
      act[0x188] = 0U;
      CL_Player_ZeroVel(act);
      set_legion_active_mask(act, true);
      wr_i16(act, 0x1dcU, 0);
      act[0x1da] = 1U;
      wr_f32(act, 0x1dd0U, rd_f32(p0_u8(), 0x744U));
      CL_Vec4_Copy(act + 0x264U, p0_u8() + 0x750U);
      [[fallthrough]];
    case 1: {
      CL_Cpc_SetMotionClip(act, 0x212U);
      act[0x900] = 0x80U;
      uint8_t* tgt = static_cast<uint8_t*>(CL_Handle_Resolve(rd_u32(act, 0x284U)));
      const float* center = tgt ? reinterpret_cast<const float*>(tgt + 0x750U)
                                : reinterpret_cast<const float*>(act + 0x264U);
      float cpos[4] = {};
      CL_Vec4_Copy(cpos, center);
      CL_Vec4_Copy(act + 0x264U, cpos);

      CL_TempMat_Identity();
      CL_TempMat_MulRotY(rd_f32(act, 0x1dd0U));
      CL_TempMat_AddTranslation(cpos);
      const size_t oi = static_cast<size_t>(
          static_cast<int32_t>(static_cast<int8_t>(act[0x21])) +
          static_cast<int32_t>(rd_i16(act, 0x1dcU)) * 2) & 7U;
      float target_pt[4] = {};
      CL_TempMat_TransformVec4W(target_pt, kGuiltAtkOffsets[oi]);

      const uint8_t* desc = static_cast<const uint8_t*>(CL_Legion_GetActorDesc(rd_u16(act, 0x1ceU)));
      const float* wall_p = desc ? reinterpret_cast<const float*>(desc + 0x90U) : nullptr;
      float checked[4] = {};
      CL_Stage_CheckWall(checked, cpos, target_pt, wall_p);
      CL_Vec4_Copy(act + 0x750U, checked);
      CL_Vec4_Copy(act + 0x224U, checked);

      float dv[4] = {};
      CL_Vec4_SubProxy(dv, checked, cpos);
      dv[1] = 0.0f;
      if (CL_Vec3_LengthProxy(dv) > 2.0f) {
        wr_f32(act, 0x744U, clamp_pi_and_abs_check(dv, rd_f32(act, 0x744U)));
      }
      act[0x1da] = 2U;
      CL_Sound_PlayActorCatSe(0x12U, 1, reinterpret_cast<const float*>(act + 0x750U), act);
      CL_Pad_SetVibration(8, 20, 0x40, 0, 0);
      CL_Fx_SpawnSlashShockwave(reinterpret_cast<uint32_t*>(act), 0x30U);
      return;
    }
    case 2:
      if (rd_i16(act, 0x6a8U) < 0x1e) return;
      {
        const int16_t nx = static_cast<int16_t>(rd_i16(act, 0x1dcU) + 1);
        wr_i16(act, 0x1dcU, nx);
        const int16_t max_c = static_cast<int16_t>(mc_u8()[0x2cU] & 0x0fU);
        if (nx <= max_c) {
          act[0x1da] = 1U;
          return;
        }
        act[0x1da] = 3U;
      }
      [[fallthrough]];
    case 3:
      if (rd_i16(act, 0x6a8U) < 0x32) return;
      act[0x900] = 0x80U;
      wr_i16(act, 0x1deU, 6);
      wr_i16(act, 0x1e2U, 0x80);
      act[0x1da] = 5U;
      [[fallthrough]];
    case 5: {
      const int16_t alpha = static_cast<int16_t>(rd_i16(act, 0x1e2U) - rd_i16(act, 0x1deU));
      wr_i16(act, 0x1e2U, alpha);
      if (alpha < 1) {
        wr_i16(act, 0x1e2U, 1);
        act[0x1e10] = 2U;
        act[0x1da] = 6U;
      }
      act[0x900] = static_cast<uint8_t>(rd_u16(act, 0x1e2U));
      return;
    }
    case 4:
    default:
      // 0x004586c9..0x004586cc (cmp eax, 5; ja 0x4589a4) & jump table [4] = 0x4589a4:
      // both case 4 and case 6 (set by case 5 on fade completion) free the actor and clear lock_8d.
      CL_Enemy_FreeAndDrop(act);
      set_legion_active_mask(act, false);
      return;
  }
}

// 0x004589e0
extern "C" void CL_CDECL CL_Legion_GuiltSp2_004589e0(void* actor_v) {
  uint8_t* act = static_cast<uint8_t*>(actor_v);
  if (CL_Player_CheckFall(act) != 0U) return;
  if (act[0x1da] == 0U) {
    act[0x1da] = 1U;
    wr_u32(act, 0x1c8U, cl_ptr32_encode(reinterpret_cast<const void*>(legion_guilt_chase_00458a40)));
    act[0x18e] = 0U;
    const uint32_t bit0 = (~CL_Rand16()) & 1U;
    const uint32_t clip = (bit0 | 0x100U) << 1U;
    CL_Cpc_SetMotionClipBlend(act, clip, 10U);
  }
  typedef void (CL_CDECL *FnVoid)(void*);
  FnVoid cb = reinterpret_cast<FnVoid>(cl_ptr32_decode<void>(rd_u32(act, 0x1c8U)));
  if (cb) cb(act);
}

// 0x00459310
extern "C" void CL_CDECL CL_Legion_GuiltSp7_00459310(void* actor_v) {
  uint8_t* act = static_cast<uint8_t*>(actor_v);
  if (CL_Player_CheckFall(act) != 0U) return;
  const int16_t fr = rd_i16(act, 0x6a8U);
  if (fr > 0 && fr < 10) {
    uint8_t* tgt = static_cast<uint8_t*>(CL_Handle_Resolve(rd_u32(act, 0x284U)));
    if (tgt) {
      float dv[4] = {};
      CL_Vec4_SubProxy(dv, reinterpret_cast<const float*>(act + 0x750U),
                       reinterpret_cast<const float*>(tgt + 0x750U));
      dv[1] = 0.0f;
      if (CL_Vec3_LengthProxy(dv) > 1.0f) {
        const float y = clamp_pi_and_abs_check(dv, rd_f32(act, 0x744U));
        wr_f32(act, 0x744U, y);
        wr_f32(act, 0x1dd4U, y);
      } else {
        wr_f32(act, 0x1dd4U, rd_f32(act, 0x744U));
      }
    }
  }
  if (act[0x716] != 0U) {
    CL_Actor_SetState(act, 0U);
  }
}

// 0x00459430
extern "C" void CL_CDECL CL_Legion_GuiltSp8_00459430(void* actor_v) {
  uint8_t* act = static_cast<uint8_t*>(actor_v);
  uint8_t* tgt = static_cast<uint8_t*>(CL_Handle_Resolve(rd_u32(act, 0x284U)));
  uint8_t* lock_tgt = static_cast<uint8_t*>(CL_Handle_Resolve(rd_u32(menu_slot_u8(0x00ad2ea0U), 0U)));
  if (CL_Player_CheckFall(act) != 0U) return;
  if (CL_Squad_FormationAdvance(act, 1024.0f, 1U) != 0U) return;
  if (lock_tgt != nullptr) tgt = lock_tgt;

  switch (act[0x1da]) {
    case 0:
      if (!tgt) {
        CL_Actor_SetState(act, 0U);
        return;
      }
      act[0x1da] = 1U;
      wr_i16(act, 0x1dcU, lock_tgt != nullptr ? 0x64 : 0x1e);
      wr_i16(act, 0x1deU, lock_tgt != nullptr ? 1 : 0);
      return;
    case 1: {
      if (rd_i16(act, 0x1deU) == 0 && lock_tgt != nullptr) {
        wr_i16(act, 0x1dcU, 0x64);
        wr_i16(act, 0x1deU, 1);
      }
      const int16_t t = static_cast<int16_t>(rd_i16(act, 0x1dcU) - 1);
      wr_i16(act, 0x1dcU, t);
      if (t <= 0) {
        act[0x1da] = 2U;
        return;
      }
      if (!tgt) {
        act[0x1da] = 4U;
        return;
      }
      if (CL_Enemy_IsSpecialAerialType(tgt) != 0U) {
        const int16_t at = static_cast<int16_t>(rd_i16(act, 0x1e0U) - 1);
        wr_i16(act, 0x1e0U, at);
        if (at <= 0) {
          act[0x1db] = 2U;
          return;
        }
      }
      if (CL_Unk0047e290(act, tgt) <= 8.0f) {
        act[0x1da] = 2U;
        return;
      }
      float dv[4] = {};
      CL_Vec4_SubProxy(dv, reinterpret_cast<const float*>(act + 0x750U),
                       reinterpret_cast<const float*>(tgt + 0x750U));
      dv[1] = 0.0f;
      const float ty = clamp_pi_and_abs_check(dv, rd_f32(act, 0x744U));
      wr_f32(act, 0x278U, ty);
      wr_f32(act, 0x1e60U, wrap_pi(ty + kPi));
      CL_Unk00458cb0(act);
      return;
    }
    case 2: {
      wr_f32(act, 0x200U, 0.4000000059604645f);
      const uint32_t ci = (CL_Rand16() & 0xffffU) % 3U;
      CL_Cpc_SetMotionClipBlend(act, kGuiltComboClips[ci], 0x1eU);
      act[0x1da] = 3U;
      [[fallthrough]];
    }
    case 3: {
      if (rd_i16(act, 0x6a8U) < 10 && tgt != nullptr) {
        float dv[4] = {};
        CL_Vec4_SubProxy(dv, reinterpret_cast<const float*>(act + 0x750U),
                         reinterpret_cast<const float*>(tgt + 0x750U));
        dv[1] = 0.0f;
        if (CL_Vec3_LengthProxy(dv) > 1.0f) {
          const float y = clamp_pi_and_abs_check(dv, rd_f32(act, 0x744U));
          wr_f32(act, 0x744U, y);
          wr_f32(act, 0x1dd4U, y);
        } else {
          wr_f32(act, 0x1dd4U, rd_f32(act, 0x744U));
        }
      }
      const int16_t fr = rd_i16(act, 0x6a8U);
      if (fr > 0 && fr < 0x1e) {
        CL_Player_ApplyVelThunk(act);
      }
      if (act[0x716] != 0U) {
        CL_Squad_SetUnitCooldownAndClearTarget(act);
        act[0x1da] = 4U;
      }
      return;
    }
    case 4:
      CL_Player_ZeroVel(act);
      CL_Actor_SetState(act, 0U);
      return;
    default:
      return;
  }
}

// 0x004597d0
extern "C" void CL_CDECL CL_Legion_GuiltSpDisp004597d0(void* actor_v) {
  static const FnLegionSub kFns[10] = {
    CL_Legion_SpawnHoldFloorTick2,
    CL_Legion_GuiltSp1_004586b0,
    CL_Legion_GuiltSp2_004589e0,
    CL_Enemy_SpWaitAnimEnd,
    CL_Legion_Sp4_FadeOutThunk0045f2b0,
    CL_Legion_Sp5_TeleportFadeThunk0045f2c0,
    CL_Enemy_SpWaitAnimEnd,
    CL_Legion_GuiltSp7_00459310,
    CL_Legion_GuiltSp8_00459430,
    CL_Enemy_SpReturnIdle,
  };
  static const uint16_t kClips[10] = {
    0x0224U, 0x0212U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0200U, 0x0210U, 0x0000U, 0x0000U
  };
  legion_sp_dispatch_common(actor_v, kFns, kClips, 10U, false);
}

// ===========================================================================
// 4. Hatred 0x21 Handlers (0x00459b40 .. 0x0045e3b0)
// ===========================================================================

// 0x00459b40
extern "C" void CL_CDECL CL_Legion_HatredSp0_00459b40(void* actor_v) {
  uint8_t* act = static_cast<uint8_t*>(actor_v);
  switch (act[0x1da]) {
    case 0: {
      wr_u16(act, 0x1e08U, 0U);
      CL_Player_ZeroVel(act);
      act[0x900] = 0U;
      act[0x1df6] = 1U;
      set_legion_active_mask(act, true);
      CL_Legion_DisableBoneTextures(act, 3U);
      {
        uint8_t* hdesc = static_cast<uint8_t*>(CL_Enemy_GetRelocatedDescByVa(0x005c8a18U));
        if (hdesc) {
          wr_u32(act, 0x1dc8U, cl_ptr32_encode(hdesc));
          wr_u32(act, 0x1e28U, cl_ptr32_encode(hdesc + 0x70U));
        } else {
          reset_actor_desc_handles(act, 0x21U);
        }
      }
      wr_f32(act, 0x744U, rd_f32(p0_u8(), 0x744U));
      wr_i16(act, 0x190U, 0);
      act[0x900] = 1U;
      wr_i16(act, 0x1e2U, 1);
      wr_i16(act, 0x1deU, 0xc);
      wr_u32(act, 0x158U, 0U);
      wr_u32(act, 0x1b4U, 0U);
      act[0x188] = 1U;
      const uint32_t tier = (rd_u32(mc_u8(), 0x2cU) >> 4U) & 0x0fU;
      wr_i16(act, 0x1e0U, static_cast<int16_t>(kHatredChargeFrames[tier & 3U]));
      act[0x1da] = 1U;
      [[fallthrough]];
    }
    case 1: {
      int16_t alpha = static_cast<int16_t>(rd_i16(act, 0x1e2U) + rd_i16(act, 0x1deU));
      if (alpha > 0x80) alpha = 0x80;
      wr_i16(act, 0x1e2U, alpha);
      act[0x900] = static_cast<uint8_t>(alpha);
      const int16_t t = static_cast<int16_t>(rd_i16(act, 0x1e0U) - 1);
      wr_i16(act, 0x1e0U, t);
      if (t <= 0) {
        act[0x1da] = 3U;
      }
      return;
    }
    case 3:
      wr_u16(act, 0x1e08U, 0xffffU);
      act[0x188] = 0U;
      act[0x900] = 0x80U;
      wr_i16(act, 0x1e2U, 0x80);
      wr_i16(act, 0x1deU, 6);
      act[0x1da] = 4U;
      [[fallthrough]];
    case 4: {
      int16_t alpha = static_cast<int16_t>(rd_i16(act, 0x1e2U) - rd_i16(act, 0x1deU));
      if (alpha < 1) {
        alpha = 1;
        act[0x1e10] = 2U;
        act[0x1da] = 5U;
      }
      wr_i16(act, 0x1e2U, alpha);
      act[0x900] = static_cast<uint8_t>(alpha);
      return;
    }
    case 5:
      CL_Enemy_FreeAndDrop(act);
      set_legion_active_mask(act, false);
      return;
    default:
      return;
  }
}

// 0x0045d460
extern "C" void CL_CDECL CL_Legion_HatredSp6_0045d460(void* actor_v) {
  uint8_t* act = static_cast<uint8_t*>(actor_v);
  if (CL_Player_CheckFall(act) != 0U) return;
  switch (act[0x1da]) {
    case 0: {
      uint8_t* tgt = static_cast<uint8_t*>(CL_Handle_Resolve(rd_u32(act, 0x284U)));
      wr_i16(act, 0x1e0U, 0);
      wr_f32(act, 0x1dd8U, 0.0f);
      if (tgt) {
        float diff[4] = {};
        CL_Vec4_SubProxy(diff, reinterpret_cast<const float*>(act + 0x750U),
                         reinterpret_cast<const float*>(tgt + 0x750U));
        diff[1] = 0.0f;
        const float aim = clamp_pi_and_abs_check(diff, rd_f32(act, 0x744U));
        const float dy = wrap_pi(aim - rd_f32(act, 0x744U));
        wr_i16(act, 0x1e0U, (dy <= 0.0f) ? 1 : 0);
        wr_f32(act, 0x1dd8U, CL_Math_Fabs(dy) * 0.10000000149011612f);
      }
      act[0x1da] = 1U;
      [[fallthrough]];
    }
    case 1:
      if (rd_i16(act, 0x6a8U) >= 10) {
        wr_f32(act, 0x200U, 1.2000000476837158f);
        wr_f32(act, 0x210U, 0.0f);
        act[0x1da] = 2U;
      } else {
        const float step = rd_f32(act, 0x1dd8U);
        const float y = wrap_pi(rd_f32(act, 0x744U) + ((rd_i16(act, 0x1e0U) != 0) ? -step : step));
        wr_f32(act, 0x744U, y);
        wr_f32(act, 0x1dd4U, y);
        uint8_t* sq = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x288U));
        if (sq) wr_f32(sq, 0xa8U, y);
        return;
      }
      [[fallthrough]];
    case 2:
      if (act[0x716] == 0U && rd_i16(act, 0x6a8U) < 20) {
        CL_Player_ApplyVelThunk(act);
        return;
      }
      act[0x1da] = 3U;
      CL_Actor_SetState(act, 0U);
      return;
    default:
      CL_Actor_SetState(act, 0U);
      return;
  }
}

// 0x0045d780
extern "C" void CL_CDECL CL_Legion_HatredSp8_0045d780(void* actor_v) {
  uint8_t* act = static_cast<uint8_t*>(actor_v);
  switch (act[0x1da]) {
    case 0:
      act[0x188] = 0U;
      wr_u16(act, 0x1e08U, 0xffffU);
      act[0x1df6] = 1U;
      CL_Fx_SpawnFinisherWave(rd_u32(act, 0U));
      CL_Cpc_SetMotionClip(act, 0x214U);
      act[0x1da] = 1U;
      [[fallthrough]];
    case 1:
      if (static_cast<int32_t>(rd_i16(act, 0x6a8U)) != static_cast<int32_t>(rd_u16(act, 0x6a6U)) - 21) {
        return;
      }
      wr_i16(act, 0x1dcU, 0x80);
      wr_i16(act, 0x1deU, 6);
      act[0x1da] = 2U;
      [[fallthrough]];
    case 2: {
      int16_t a = static_cast<int16_t>(rd_i16(act, 0x1dcU) - rd_i16(act, 0x1deU));
      if (a <= 1) a = 1;
      wr_i16(act, 0x1dcU, a);
      act[0x900] = static_cast<uint8_t>(a);
      if (static_cast<uint8_t>(a) == 1U) {
        act[0x1e10] = 2U;
        act[0x1da] = 3U;
      }
      return;
    }
    default:
      act[0x1e10] = 2U;
      CL_Enemy_FreeAndDrop(act);
      set_legion_active_mask(act, false);
      return;
  }
}

// 0x0045d870
extern "C" void CL_CDECL CL_Legion_HatredSp9_0045d870(void* actor_v) {
  uint8_t* act = static_cast<uint8_t*>(actor_v);
  uint8_t* tgt = static_cast<uint8_t*>(CL_Handle_Resolve(rd_u32(act, 0x284U)));
  uint8_t* lock_tgt = static_cast<uint8_t*>(CL_Handle_Resolve(rd_u32(menu_slot_u8(0x00ad2ea0U), 0U)));
  if (CL_Player_CheckFall(act) != 0U) {
    return;
  }
  if (CL_Squad_FormationAdvance(act, 1024.0f, 1U) != 0U) {
    return;
  }
  if (lock_tgt != nullptr) tgt = lock_tgt;

  switch (act[0x1db]) {
    case 0:
      if (!tgt) {
        CL_Actor_SetState(act, 0U);
        return;
      }
      CL_Cpc_SetMotionClipBlend(act, 0x0cU, 0x1eU);
      wr_i16(act, 0x1e0U, 0x78);
      wr_u16(act, 0x1e02U, 0U);
      act[0x1db] = 1U;
      return;
    case 1: {
      if (!tgt) {
        act[0x1db] = 4U;
        CL_Squad_SetUnitCooldownAndClearTarget(act);
        CL_Actor_SetState(act, 0U);
        return;
      }
      int16_t rem = static_cast<int16_t>(rd_i16(act, 0x1e0U) - 1);
      wr_i16(act, 0x1e0U, rem);
      if (CL_Enemy_IsSpecialAerialType(tgt) != 0U) {
        if (rem <= 0) {
          act[0x1db] = 2U;
          return;
        }
        rem = static_cast<int16_t>(rem - 1);
        wr_i16(act, 0x1e0U, rem);
      }
      if (rem <= 0) {
        act[0x1db] = 2U;
        return;
      }
      if (CL_Unk0047e290(act, tgt) <= 16.0f || rd_u16(act, 0x1e02U) > 0x3cU) {
        act[0x1db] = 2U;
        return;
      }
      float dv[4] = {};
      CL_Vec4_SubProxy(dv, reinterpret_cast<const float*>(act + 0x750U),
                       reinterpret_cast<const float*>(tgt + 0x750U));
      dv[1] = 0.0f;
      const float ty = clamp_pi_and_abs_check(dv, rd_f32(act, 0x744U));
      wr_f32(act, 0x278U, ty);
      wr_f32(act, 0x1e60U, wrap_pi(ty + kPi));
      CL_Unk0045a240(act);
      return;
    }
    case 2: {
      CL_Player_ZeroVel(act);
      wr_f32(act, 0x200U, 0.6000000238418579f);
      wr_f32(act, 0x210U, 0.0f);
      act[0x18e] = 0U;
      wr_i16(act, 0x1deU, 0);
      const uint32_t ci = (CL_Rand16() & 0xffffU) % 6U;
      CL_Cpc_SetMotionClipBlend(act, kHatredPunchClips[ci], 0x14U);
      wr_f32(act, 0x1dd8U, 0.0f);
      wr_i16(act, 0x1e0U, 10);
      if (tgt != nullptr) {
        float dv[4] = {};
        CL_Vec4_SubProxy(dv, reinterpret_cast<const float*>(act + 0x750U),
                         reinterpret_cast<const float*>(tgt + 0x750U));
        dv[1] = 0.0f;
        const float ty = clamp_pi_and_abs_check(dv, rd_f32(act, 0x744U));
        wr_f32(act, 0x1e60U, ty);
        const float dy = wrap_pi(ty - rd_f32(act, 0x744U));
        wr_f32(act, 0x1dd8U, dy * 0.10000000149011612f);
        if (CL_Math_Fabs(dy * 0.10000000149011612f) < 0.019999999552965164f) {
          wr_f32(act, 0x1dd8U, 0.0f);
          wr_f32(act, 0x744U, rd_f32(act, 0x1e60U));
        }
      }
      act[0x1db] = 3U;
      return;
    }
    case 3: {
      const uint16_t clip_id = rd_u16(act, 0x6a4U);
      const int16_t fr = rd_i16(act, 0x6a8U);
      if (clip_id == 0x24eU) {
        if (fr == 0x14) CL_Legion_EnableBoneTextures(act, 2U);
        if (fr == 0x3c) CL_Legion_DisableBoneTextures(act, 2U);
      } else if (clip_id == 0x250U) {
        if (fr == 1) CL_Legion_EnableBoneTextures(act, 2U);
        if (fr == 0x32) CL_Legion_DisableBoneTextures(act, 2U);
      } else if (clip_id == 0x252U) {
        if (fr == 10) CL_Legion_EnableBoneTextures(act, 1U);
        if (fr == 0x28) CL_Legion_DisableBoneTextures(act, 1U);
      } else if (clip_id == 0x256U) {
        if (fr == 15) CL_Legion_EnableBoneTextures(act, 1U);
        if (fr == 0x3c) CL_Legion_DisableBoneTextures(act, 1U);
      }
      const int16_t turn_rem = rd_i16(act, 0x1e0U);
      if (turn_rem >= 0) {
        const float ny = wrap_pi(rd_f32(act, 0x744U) + rd_f32(act, 0x1dd8U));
        wr_f32(act, 0x744U, ny);
        wr_f32(act, 0x1dd4U, ny);
        wr_i16(act, 0x1e0U, static_cast<int16_t>(turn_rem - 1));
      }
      if (tgt && CL_Unk0047e290(act, tgt) >= 8.0f) {
        CL_Player_ApplyVelThunk(act);
      }
      if (act[0x716] != 0U) {
        act[0x1db] = 4U;
        CL_Squad_SetUnitCooldownAndClearTarget(act);
        CL_Actor_SetState(act, 0U);
      }
      return;
    }
    default:
      CL_Squad_SetUnitCooldownAndClearTarget(act);
      CL_Actor_SetState(act, 0U);
      return;
  }
}

// 0x0045dd70
extern "C" void CL_CDECL CL_Legion_HatredSp10_0045dd70(void* actor_v) {
  uint8_t* act = static_cast<uint8_t*>(actor_v);
  switch (act[0x1db]) {
    case 0:
      CL_Cpc_SetMotionClip(act, 0x204U);
      CL_Cpc_StepMotionTime(act, 0U, 20.0f, 0);
      CL_Legion_EnableBoneTextures(act, 2U);
      CL_Legion_DisableBoneTextures(act, 1U);
      act[0x1db] = 1U;
      break;
    case 1:
      if (rd_i16(act, 0x6a8U) == 0x3a) {
        wr_i16(act, 0x1dcU, 5);
        act[0x1db] = 2U;
      }
      break;
    case 2:
      CL_Legion_EnableBoneTextures(act, 2U);
      CL_Legion_EnableBoneTextures(act, 1U);
      if (rd_i16(act, 0x1dcU) == 5) {
        CL_Cpc_SetMotionClipBlend(act, 0x20eU, 20U);
      } else {
        CL_Cpc_SetMotionClip(act, 0x20eU);
      }
      act[0x1db] = 3U;
      break;
    case 3: {
      if (act[0x716] != 0U) {
        const int16_t nc = static_cast<int16_t>(rd_i16(act, 0x1dcU) - 1);
        wr_i16(act, 0x1dcU, nc);
        act[0x1db] = (nc > 0) ? 2U : 4U;
      }
      const int32_t next_fr = static_cast<int32_t>(rd_i16(act, 0x6a8U)) + 1;
      if (next_fr < static_cast<int32_t>(rd_u16(act, 0x6a6U))) {
        CL_Cpc_StepMotionTime(act, 0U, static_cast<float>(next_fr), 0);
      } else {
        const int16_t nc = static_cast<int16_t>(rd_i16(act, 0x1dcU) - 1);
        wr_i16(act, 0x1dcU, nc);
        act[0x1db] = (nc > 0) ? 2U : 4U;
      }
      break;
    }
    case 4:
      CL_Legion_DisableBoneTextures(act, 2U);
      CL_Legion_DisableBoneTextures(act, 1U);
      CL_Cpc_SetMotionClipBlend(act, 2U, 20U);
      act[0x1db] = 5U;
      break;
    case 5:
      if (rd_i16(act, 0x6a8U) == 0x28) {
        CL_Cpc_SetMotionClipBlend(act, 0x226U, 20U);
        act[0x1db] = 6U;
      }
      break;
    case 6:
      if (rd_i16(act, 0x6a8U) == 0x46) {
        CL_Legion_EnableBoneTextures(act, 2U);
        CL_Legion_DisableBoneTextures(act, 1U);
        CL_Cpc_SetMotionClipBlend(act, 0x1cU, 20U);
        act[0x1db] = 7U;
      }
      break;
    case 7:
      if (rd_i16(act, 0x6a8U) == 0x6e) {
        CL_Legion_DisableBoneTextures(act, 2U);
        CL_Legion_DisableBoneTextures(act, 1U);
        CL_Cpc_SetMotionClipBlend(act, 0x20U, 20U);
        act[0x1db] = 8U;
      }
      break;
    case 8:
      if (act[0x716] != 0U) {
        CL_Actor_SetState(act, 0U);
      }
      break;
    default:
      break;
  }
}

// 0x0045e020
extern "C" void CL_CDECL CL_Legion_HatredHit2_0045e020(void* actor_v) {
  uint8_t* act = static_cast<uint8_t*>(actor_v);
  if (menu_slot_u8(0x00ad2e8dU)[0] == 0U) {
    // 0x0045e037: table 0x00594528 -> CL_Enemy_Hit0..9_Tick
    static const FnLegionSub kHitTick[10] = {
      CL_Enemy_Hit0_Tick, CL_Enemy_Hit1_Tick, CL_Enemy_Hit2_Tick, CL_Enemy_Hit3_Tick,
      CL_Enemy_Hit4_Tick, CL_Enemy_Hit5_Tick, CL_Enemy_Hit6_Tick, CL_Enemy_Hit7_Tick,
      CL_Enemy_Hit8_Tick, CL_Enemy_Hit9_Tick,
    };
    const uint8_t idx = act[0x1dfb];
    if (idx < 10U) kHitTick[idx](act);
    return;
  }
  const int16_t cnt = rd_i16(act, 0x1dcU);
  if (cnt == 0) {
    CL_Fx_SpawnFinisherWave(rd_u32(act, 0x284U));
    CL_Fx_SpawnFinisherWave(rd_u32(act, 0U));
    act[0x1df9] = 6U;
    CL_Actor_SetState(act, 0x10U);
    CL_Sound_PlayActorCatSe(0x13U, 3, reinterpret_cast<const float*>(act + 0x750U), act);
  } else {
    wr_i16(act, 0x1dcU, static_cast<int16_t>(cnt - 1));
  }
}

// 0x0045e0a0
extern "C" void CL_CDECL CL_Legion_HatredHit1_0045e0a0(void* actor_v) {
  uint8_t* act = static_cast<uint8_t*>(actor_v);
  if (menu_slot_u8(0x00ad2e8dU)[0] == 0U) {
    // 0x0045e0be: table 0x00594550 -> CL_Enemy_Hit0..9_Init
    static const FnLegionSub kHitInit[10] = {
      CL_Enemy_Hit0_Init, CL_Enemy_Hit1_Init, CL_Enemy_Hit2_Init, CL_Enemy_Hit3_Init,
      CL_Enemy_Hit4_Init, CL_Enemy_Hit5_Init, CL_Enemy_Hit6_Init, CL_Enemy_Hit7_Init,
      CL_Enemy_Hit8_Init, CL_Enemy_Hit9_Init,
    };
    const uint8_t idx = act[0x1dfb];
    if (idx < 10U) kHitInit[idx](act);
    return;
  }

  const uint32_t cand_h = rd_u32(act, 0x1b4U);
  uint32_t cur_h = rd_u32(menu_slot_u8(0x00ad6160U), 0U);
  uint8_t* found = nullptr;
  while (cur_h != 0U) {
    if (cur_h == cand_h) {
      found = cl_ptr32_decode<uint8_t>(cur_h);
      break;
    }
    uint8_t* node = cl_ptr32_decode<uint8_t>(cur_h);
    cur_h = node ? rd_u32(node, 0x0cU) : 0U;
  }
  uint8_t* attacker = nullptr;
  if (found != nullptr && found[0x1e] == 0U) {
    attacker = static_cast<uint8_t*>(CL_Handle_Resolve(rd_u32(found, 0U)));
  }

  wr_u16(act, 0x1e08U, 0xffffU);
  act[0x900] = 0x80U;
  wr_u32(act, 0x284U, 0U);
  if (attacker != nullptr && attacker[0x1e] == 0U) {
    if (CL_Legion_CanCounterTarget(act, attacker) == 0U) {
      act[0x1df9] = 9U;
      CL_Actor_SetState(act, 0x10U);
      return;
    }
    act[0x188] = 0U;
    attacker[0x188] = 0U;
    act[0x194] = 0U;
    attacker[0x194] = 0U;
    attacker[0x1da] = 0xffU;
    CL_Cpc_DisableLayer(act + 0x2e4U, 0U);
    CL_Cpc_DisableLayer(act + 0x2e4U, 1U);
    CL_Cpc_DisableLayer(attacker + 0x2e4U, 0U);
    CL_Cpc_DisableLayer(attacker + 0x2e4U, 1U);
    float dv[4] = {};
    CL_Vec4_SubProxy(dv, reinterpret_cast<const float*>(act + 0x750U),
                     reinterpret_cast<const float*>(attacker + 0x750U));
    dv[1] = 0.0f;
    if (CL_Vec3_LengthProxy(dv) > 0.009999999776482582f) {
      float ay = CL_Vec3_Atan2XZ(dv);
      if (ay < -kPi) ay = -kPi;
      else if (ay > kPi) ay = kPi;
      wr_f32(act, 0x744U, ay);
      wr_f32(act, 0x1dd4U, ay);
    }
    wr_u32(attacker, 0x1b4U, cl_ptr32_encode(act));
    wr_u32(attacker, 0x158U, rd_u32(act, 0U));
    act[0x1df6] = 1U;
    attacker[0x1df6] = 1U;
    wr_u16(act, 0x1e08U, 0xffffU);
    wr_u16(attacker, 0x1e08U, 0xffffU);
    CL_Player_ZeroVel(attacker);
    wr_i16(act, 0x1dcU, 10);
    wr_u32(act, 0x284U, rd_u32(attacker, 0U));
  }
  if (rd_u32(act, 0x284U) == 0U) {
    act[0x1df9] = 9U;
    CL_Actor_SetState(act, 0x10U);
  }
}

// 0x0045e3b0
extern "C" void CL_CDECL CL_Legion_HatredTickMain0045e3b0(void* actor_v) {
  uint8_t* act = static_cast<uint8_t*>(actor_v);
  if (act[0x1d8] == 0U) {
    CL_Unk0045e3f0(act);
    act[0x1d8] = 1U;
  }
  CL_Enemy_TickMain(act);
}

// 0x0045dfa0 (fn table 0x005c481c[12], clip table 0x005c484c[12])
extern "C" void CL_CDECL CL_Legion_HatredSpDisp0045dfa0(void* actor_v) {
  static const FnLegionSub kFns[12] = {
    &CL_Legion_SpawnHoldFloorTick2,          // 0x00463500
    &CL_Legion_HatredSp0_00459b40,           // 0x00459b40
    &CL_Enemy_EnterChase0045a3d0,            // 0x0045a3d0
    &CL_Enemy_SpWaitAnimEnd,                 // 0x00477900
    &CL_Legion_Sp4_FadeOutThunk0045f2b0,     // 0x0045f2b0
    &CL_Legion_Sp5_TeleportFadeThunk0045f2c0,// 0x0045f2c0
    &CL_Legion_GrabExecState0045d160,        // 0x0045d160
    &CL_Legion_HatredSp6_0045d460,           // 0x0045d460
    &CL_Enemy_FadeOutAndClearMask,           // 0x0045d6d0
    &CL_Legion_HatredSp8_0045d780,           // 0x0045d780
    &CL_Legion_HatredSp9_0045d870,           // 0x0045d870
    &CL_Legion_HatredSp10_0045dd70,          // 0x0045dd70
  };
  static const uint16_t kClips[12] = {
    0x0224U, 0x0212U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x025eU, 0x0000U, 0x0000U, 0x0000U, 0x0000U
  };
  legion_sp_dispatch_common(actor_v, kFns, kClips, 12U, false);
}

// ===========================================================================
// 5. Flawed 0x24 Handlers (0x00460370 .. 0x004614e0)
// ===========================================================================

// 0x00460370
extern "C" void CL_CDECL CL_Legion_FlawedSp0_00460370(void* actor_v) {
  uint8_t* act = static_cast<uint8_t*>(actor_v);
  act[0x1e89] = menu_slot_u8(0x00ad2e9bU)[0];
  wr_u16(act, 0x1e08U, 0U);
  CL_Legion_SteerYaw(act, 1);
  if (CL_Squad_FormationAdvance(act, 22500.0f, 0U) != 0U) return;

  switch (act[0x1da]) {
    case 0:
      CL_Player_ZeroVel(act);
      act[0x1df6] = 1U;
      act[0x1da] = 1U;
      wr_u32(act, 0x278U, rd_u32(act, 0x744U));
      [[fallthrough]];
    case 1:
      if (menu_slot_u8(0x00ad2e9bU)[0] == 0U) {
        if (act[0x716] != 0U) {
          act[0x1da] = 5U;
          return;
        }
      } else if (rd_i16(act, 0x6a8U) > 0x32) {
        act[0x1da] = 6U;
        return;
      }
      if (rd_i16(act, 0x6a8U) <= 0x1e || CL_Player_CheckFootGround(act) != 0U) return;
      {
        const uint8_t* desc = cl_ptr32_decode<const uint8_t>(rd_u32(act, 0x1dc8U));
        wr_f32(act, 0x1f8U, 0.0f);
        wr_f32(act, 0x210U, 0.0f);
        wr_f32(act, 0x1f4U, rd_f32(act, 0x1e4U) * 1.000499963760376f);
        wr_f32(act, 0x1fcU, rd_f32(act, 0x1ecU) * 1.000499963760376f);
        wr_f32(act, 0x208U, desc ? rd_f32(desc, 0x3cU) : 0.0f);
        wr_f32(act, 0x20cU, 0.0f);
        wr_f32(act, 0x204U, 0.0f);
        wr_f32(act, 0x200U, 0.0f);
        act[0x1da] = 2U;
      }
      return;
    case 2:
      CL_Player_ApplyVelThunk(act);
      if (act[0x716] != 0U) {
        CL_Cpc_SetMotionClip(act, 0x16U);
        act[0x1da] = 4U;
        return;
      }
      if (CL_Player_CheckFootGround(act) == 0U) return;
      wr_u32(act, 0x754U, rd_u32(act, 0x240U));
      act[0x1df6] = 0U;
      CL_Player_ZeroVel(act);
      act[0x1da] = 5U;
      return;
    case 3:
      act[0x1da] = 5U;
      return;
    case 4:
      CL_Player_ApplyVelThunk(act);
      if (CL_Player_CheckFootGround(act) == 0U) return;
      wr_u32(act, 0x754U, rd_u32(act, 0x240U));
      act[0x1df6] = 0U;
      CL_Player_ZeroVel(act);
      CL_Cpc_SetMotionClip(act, 0x18U);
      CL_Sound_PlayActorCatSe(5U, 1, reinterpret_cast<const float*>(act + 0x750U), act);
      act[0x1da] = 5U;
      [[fallthrough]];
    case 5:
      if (CL_Player_CheckFall(act) != 0U) return;
      if (act[0x716] == 0U) return;
      act[0x1da] = 6U;
      [[fallthrough]];
    case 6:
      CL_Actor_SetState(act, 0U);
      return;
    default:
      return;
  }
}

// 0x00460590
extern "C" void CL_CDECL CL_Legion_FlawedSp1_00460590(void* actor_v) {
  uint8_t* act = static_cast<uint8_t*>(actor_v);
  wr_u16(act, 0x1e08U, 0xffffU);
  const uint32_t tier = (rd_u32(mc_u8(), 0x2cU) >> 16U) & 0x0fU;
  const uint32_t slot_idx = tier + static_cast<uint32_t>(act[0x1e11]) * 4U;
  const float* anchor_vec = lookup_anchor_vec4(
      (slot_idx >= 8U) ? kFlawedAnchorTblHi : kFlawedAnchorTblLo,
      static_cast<int8_t>(act[0x21]));
  CL_TempMat_Identity();
  CL_TempMat_MulRotY(rd_f32(p0_u8(), 0x744U));
  CL_TempMat_AddTranslation(reinterpret_cast<const float*>(p0_u8() + 0x750U));
  float xform[4] = {};
  CL_TempMat_TransformVec4W(xform, anchor_vec);
  CL_Vec4_Copy(act + 0x750U, xform);
  CL_Vec4_Copy(act + 0x224U, xform);

  switch (act[0x1da]) {
    case 0:
      CL_Player_ZeroVel(act);
      act[0x188] = 0U;
      act[0x194] = 0U;
      set_legion_active_mask(act, true);
      wr_u32(act, 0x744U, rd_u32(p0_u8(), 0x744U));
      act[0x1da] = 1U;
      [[fallthrough]];
    case 1:
      if (rd_i16(act, 0x6a8U) < 0x41) return;
      {
        const int32_t rem_fr = static_cast<int32_t>(rd_u16(act, 0x6a6U)) - static_cast<int32_t>(rd_i16(act, 0x6a8U));
        const int16_t fade_step = (rem_fr != 0) ? static_cast<int16_t>(0x80 / rem_fr) : 0x80;
        act[0x900] = 0x80U;
        wr_i16(act, 0x1e2U, 0x80);
        wr_i16(act, 0x1deU, fade_step);
        act[0x1da] = 2U;
      }
      [[fallthrough]];
    case 2: {
      // 0x004606c8..0x0046070b: fade down to barrier-active case 3 (NOT case 5).
      const int16_t a = static_cast<int16_t>(rd_i16(act, 0x1e2U) - rd_i16(act, 0x1deU));
      wr_i16(act, 0x1e2U, a);
      if (a <= 1) {
        wr_i16(act, 0x1e2U, 0);
        act[0x1e10] = 2U;
        act[0x1da] = 3U;
        wr_u32(p0_u8(), 0x158U, 0U);
        wr_u32(p0_u8(), 0x1b4U, 0U);
        return;
      }
      act[0x900] = static_cast<uint8_t>(a);
      return;
    }
    case 3: {
      wr_u32(act, 0x744U, rd_u32(p0_u8(), 0x744U));
      const int32_t gframe = static_cast<int32_t>(
          rd_u32(pwork_u8(0x00681364U), 0U));
      if (gframe <= 20) {
        wr_i16(act, 0x1e2U, 0x80);
        wr_i16(act, 0x1e0U, 20);
        const int16_t dc = static_cast<int16_t>(static_cast<int32_t>(rd_u16(act, 0x6a6U)) - 1);
        wr_i16(act, 0x1dcU, dc);
        wr_i16(act, 0x1deU, 3);
        act[0x900] = 0x80U;
        CL_Cpc_SetMotionClip(act, 0x212U);
        CL_Cpc_StepMotionTime(act, 0U, static_cast<float>(dc), 0);
        act[0x1da] = 4U;
        return;
      }
      if ((rd_u32(p0_u8(), 0x1b4U) | rd_u32(p0_u8(), 0x158U)) != 0U && rd_i16(act, 0x1e2U) == 0) {
        wr_i16(act, 0x1e2U, 0x40);
        wr_i16(act, 0x1deU, 6);
        wr_i16(act, 0x1e0U, 20);
      }
      if (rd_i16(act, 0x1e2U) > 0) {
        const int16_t t = static_cast<int16_t>(rd_i16(act, 0x1e0U) - 1);
        wr_i16(act, 0x1e0U, t);
        if (t >= 0) {
          act[0x900] = static_cast<uint8_t>(rd_u16(act, 0x1e2U));
          return;
        }
        const int16_t a = static_cast<int16_t>(rd_i16(act, 0x1e2U) - rd_i16(act, 0x1deU));
        wr_i16(act, 0x1e2U, a);
        if (a > 1) {
          act[0x900] = static_cast<uint8_t>(a);
          return;
        }
        wr_i16(act, 0x1e2U, 0);
        wr_u32(p0_u8(), 0x158U, 0U);
        wr_u32(p0_u8(), 0x1b4U, 0U);
      }
      act[0x1e10] = 2U;
      return;
    }
    case 4: {
      const int16_t next_c = static_cast<int16_t>(rd_i16(act, 0x1dcU) - 1);
      wr_i16(act, 0x1dcU, next_c);
      CL_Cpc_StepMotionTime(act, 0U, static_cast<float>(next_c), 0);
      const float ny = wrap_pi(rd_f32(act, 0x744U) + 0.3926999866962433f);
      wr_f32(act, 0x744U, ny);
      const int16_t t = static_cast<int16_t>(rd_i16(act, 0x1e0U) - 1);
      wr_i16(act, 0x1e0U, t);
      if (t <= 0) {
        int16_t a = static_cast<int16_t>(rd_i16(act, 0x1e2U) - rd_i16(act, 0x1deU));
        if (a <= 1) {
          a = 0;
          act[0x1e10] = 2U;
          act[0x1da] = 5U;
        }
        wr_i16(act, 0x1e2U, a);
      }
      act[0x900] = static_cast<uint8_t>(rd_u16(act, 0x1e2U));
      return;
    }
    case 5:
      CL_Enemy_FreeAndDrop(act);
      set_legion_active_mask(act, false);
      return;
    default:
      return;
  }
}

// 0x00461440
extern "C" void CL_CDECL CL_Legion_FlawedHit2_00461440(void* actor_v) {
  uint8_t* act = static_cast<uint8_t*>(actor_v);
  if (menu_slot_u8(0x00ad2e9bU)[0] == 0U) {
    const int16_t c = static_cast<int16_t>(rd_i16(act, 0x1dcU) - 1);
    wr_i16(act, 0x1dcU, c);
    if (c <= 0) CL_Enemy_SetAnimTables00460240(act, 0);
  }
  if (CL_Player_CheckFall(act) != 0U) {
    CL_Enemy_SetAnimTables00460240(act, 0);
    return;
  }
  if (menu_slot_u8(0x00ad2e9bU)[0] == 0U) {
    CL_Unk0047e450(act, 0.009999999776482582f, 1.0f, 0.8999999761581421f);
    CL_Legion_SteerYaw(act, 1);
  }
  if (CL_Squad_FormationAdvance(act, 22500.0f, 0U) == 0U && act[0x716] != 0U) {
    CL_Enemy_SetAnimTables00460240(act, 0);
    CL_Actor_SetState(act, 0U);
  }
}

// 0x004614e0
extern "C" void CL_CDECL CL_Legion_FlawedHit1_004614e0(void* actor_v) {
  uint8_t* act = static_cast<uint8_t*>(actor_v);
  act[0x1df6] = 0U;
  wr_u16(act, 0x1e08U, 0U);
  if (CL_Squad_FormationAdvance(act, 22500.0f, 0U) != 0U) return;

  const uint32_t cand_h = rd_u32(act, 0x1b4U);
  uint32_t cur_h = rd_u32(menu_slot_u8(0x00ad6160U), 0U);
  uint8_t* found = nullptr;
  while (cur_h != 0U) {
    if (cur_h == cand_h) {
      found = cl_ptr32_decode<uint8_t>(cur_h);
      break;
    }
    uint8_t* node = cl_ptr32_decode<uint8_t>(cur_h);
    cur_h = node ? rd_u32(node, 0x0cU) : 0U;
  }
  if (found != nullptr && found[0x1e] == 0U) {
    float dv[4] = {};
    CL_Vec4_SubProxy(dv, reinterpret_cast<const float*>(act + 0x750U),
                     reinterpret_cast<const float*>(found + 0x750U));
    dv[1] = 0.0f;
    if (CL_Vec3_LengthProxy(dv) > 1.0f) {
      const float y = clamp_pi_and_abs_check(dv, rd_f32(act, 0x744U));
      wr_f32(act, 0x744U, y);
      wr_f32(act, 0x1dd4U, y);
    }
  }
  const uint32_t clip = (menu_slot_u8(0x00ad2e9bU)[0] == 0U) ? 0x102U : 0x218U;
  CL_Cpc_SetMotionClip(act, clip);
  CL_Player_ZeroVel(act);
  CL_Sound_PlayActorCatSe(1U, 0, reinterpret_cast<const float*>(act + 0x750U), act);
  const uint32_t fl_id = act[0x20];
  const size_t fl_off = static_cast<size_t>(fl_id) * 0x12a4U;
  // 0x00461627: original reads word [fl_id*0x12a4 + 0x00ad2ea4] without bounds check.
  // Port g_MenuSlotData is a bounded 0xe6e-dword array, so guard OOB with CL_PORT_GUARD.
  const int16_t sp_val =
      CL_PORT_GUARD(0x46cU + fl_off + 2U > (0xe6eU * sizeof(uint32_t)),
                    "FlawedHit1 g_MenuSlotData OOB")
          ? 0
          : rd_i16(menu_slot_u8(0x00ad2ea4U), fl_off);
  uint16_t spark_lv = 0U;
  if (sp_val < 0x96) {
    spark_lv = (sp_val >= 0x4b) ? 1U : 0U;
  } else {
    spark_lv = (sp_val >= 0x12c) ? 3U : 2U;
  }
  CL_Fx_SpawnFlawedGuardSpark004994e0(act, spark_lv);
  CL_Enemy_SetAnimTables00460240(act, 1);
  wr_i16(act, 0x1dcU, 4);
}

// 0x004613c0
extern "C" void CL_CDECL CL_Legion_FlawedSpDisp004613c0(void* actor_v) {
  static const FnLegionSub kFns[7] = {
    CL_Legion_FlawedSp0_00460370,
    CL_Legion_FlawedSp1_00460590,
    CL_Legion_BeamAttackEntry00460920,
    CL_Enemy_SpWaitAnimEnd,
    CL_Legion_Sp4_FadeOutThunk0045f2b0,
    CL_Legion_Sp5_TeleportFadeThunk0045f2c0,
    CL_Enemy_SpWaitAnimEnd,
  };
  static const uint16_t kClips[7] = {
    0x0224U, 0x0212U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U
  };
  legion_sp_dispatch_common(actor_v, kFns, kClips, 7U, false);
}

// ===========================================================================
// 6. Blasphemy 0x25 Handlers (0x00461800 .. 0x00463280)
// ===========================================================================

// 0x00461800
extern "C" void CL_CDECL CL_Legion_BlasphemySp0_00461800(void* actor_v) {
  uint8_t* act = static_cast<uint8_t*>(actor_v);
  wr_u16(act, 0x1e08U, 0U);
  CL_Legion_SteerYaw(act, 1);
  if (CL_Squad_FormationAdvance(act, 22500.0f, 0U) != 0U) return;
  if (CL_Squad_AutoSelectTarget(act) != 0U) return;
  wr_u16(act, 0x1e08U, 0x3cU);
  switch (act[0x1da]) {
    case 0:
      CL_Player_ZeroVel(act);
      act[0x1df6] = 1U;
      act[0x1da] = static_cast<uint8_t>(act[0x1da] + 1U);
      wr_u32(act, 0x278U, rd_u32(act, 0x744U));
      [[fallthrough]];
    case 1:
      if (act[0x716] == 0U) {
        if (rd_i16(act, 0x6a8U) <= 0x32 || CL_Player_CheckFootGround(act) == 0U) return;
        CL_Player_ZeroVel(act);
        CL_Cpc_SetMotionClip(act, 0x18U);
        wr_u32(act, 0x754U, rd_u32(act, 0x240U));
        act[0x1df6] = 0U;
        CL_Sound_PlayActorCatSe(5U, 1, reinterpret_cast<const float*>(act + 0x750U), act);
        act[0x1da] = 3U;
        return;
      } else {
        const uint8_t* desc = cl_ptr32_decode<const uint8_t>(rd_u32(act, 0x1dc8U));
        wr_f32(act, 0x1f8U, 1.3999999761581421f);
        wr_f32(act, 0x210U, 0.0f);
        wr_f32(act, 0x1f4U, rd_f32(act, 0x1e4U) * 1.000499963760376f);
        wr_f32(act, 0x1fcU, rd_f32(act, 0x1ecU) * 1.000499963760376f);
        wr_f32(act, 0x208U, desc ? rd_f32(desc, 0x3cU) : 0.0f);
        wr_f32(act, 0x20cU, 0.0f);
        wr_f32(act, 0x204U, 0.0f);
        wr_f32(act, 0x200U, 0.0f);
        CL_Player_ApplyVelThunk(act);
        act[0x1da] = 2U;
        return;
      }
    case 2:
      CL_Player_ApplyVelThunk(act);
      if (CL_Player_CheckFootGround(act) == 0U) return;
      CL_Player_ZeroVel(act);
      CL_Cpc_SetMotionClip(act, 0x18U);
      wr_u32(act, 0x754U, rd_u32(act, 0x240U));
      act[0x1df6] = 0U;
      CL_Sound_PlayActorCatSe(5U, 1, reinterpret_cast<const float*>(act + 0x750U), act);
      act[0x1da] = 3U;
      return;
    case 3:
      wr_u16(act, 0x1e08U, 0U);
      if (CL_Player_CheckFall(act) == 0U && act[0x716] != 0U) {
        CL_Actor_SetState(act, 0U);
      }
      return;
    default:
      return;
  }
}

// 0x004619d0
extern "C" void CL_CDECL CL_Legion_BlasphemySp1_004619d0(void* actor_v) {
  uint8_t* act = static_cast<uint8_t*>(actor_v);
  wr_u16(act, 0x1e08U, 0xffffU);
  switch (act[0x1da]) {
    case 0: {
      act[0x188] = 0U;
      act[0x194] = 0U;
      uint8_t* tgt = static_cast<uint8_t*>(CL_Handle_Resolve(rd_u32(act, 0x284U)));
      if (tgt) {
        CL_Vec4_Copy(act + 0x750U, tgt + 0x750U);
        CL_Vec4_Copy(act + 0x224U, tgt + 0x750U);
        wr_u32(act, 0x744U, rd_u32(p0_u8(), 0x744U));
      }
      const uint32_t tier = (rd_u32(mc_u8(), 0x2cU) >> 20U) & 0x0fU;
      CL_Cpc_SetMotionClip(act, kBlasphemyInitClips[tier & 3U]);
      CL_Player_ZeroVel(act);
      set_legion_active_mask(act, true);
      wr_f32(act, 0x200U, 0.0f);
      wr_f32(act, 0x210U, 0.0f);
      wr_f32(act, 0x1f8U, -1.0f);
      wr_f32(act, 0x208U, 0.029999999329447746f);
      act[0x1df6] = 1U;
      act[0x1da] = 1U;
      [[fallthrough]];
    }
    case 1:
      if (rd_i16(act, 0x6a8U) < 0x0c) return;
      act[0x18e] = 0U;
      act[0x1da] = 2U;
      [[fallthrough]];
    case 2:
      CL_Player_ApplyVelThunk(act);
      if (act[0x18e] != 0U) {
        act[0x18e] = 0U;
        CL_Pad_SetVibration(10, 10, 0x40, 0, 0);
      }
      if (rd_f32(act, 0x1f8U) < 0.0f) return;
      {
        const int32_t fr = rd_i16(act, 0x6a8U);
        const int32_t rem = static_cast<int32_t>(rd_u16(act, 0x6a6U)) - fr;
        const int32_t denom = rem * 2;
        const int16_t step = (denom != 0) ? static_cast<int16_t>(0xff / denom) : 0xff;
        wr_f32(act, 0x208U, rd_f32(act, 0x208U) * 0.30000001192092896f);
        act[0x900] = 0xffU;
        wr_i16(act, 0x1e2U, 0xff);
        wr_i16(act, 0x1deU, step);
        act[0x1da] = 3U;
      }
      [[fallthrough]];
    case 3: {
      CL_Player_ApplyVelThunk(act);
      int16_t a = static_cast<int16_t>(rd_i16(act, 0x1e2U) - rd_i16(act, 0x1deU));
      if (a <= 1) {
        wr_i16(act, 0x1e2U, 1);
        act[0x1e10] = 2U;
        CL_Player_ZeroVel(act);
        act[0x900] = 1U;
        act[0x1da] = 4U;
      } else {
        wr_i16(act, 0x1e2U, a);
        act[0x900] = static_cast<uint8_t>(a);
        return;
      }
      [[fallthrough]];
    }
    case 4:
      CL_Enemy_FreeAndDrop(act);
      set_legion_active_mask(act, false);
      CL_Unk004aa2c0();
      return;
    default:
      return;
  }
}

// 0x00461c10
extern "C" void CL_CDECL CL_Legion_BlasphemySp2_00461c10(void* actor_v) {
  uint8_t* act = static_cast<uint8_t*>(actor_v);
  switch (act[0x1da]) {
    case 0:
      wr_i16(act, 0x1e3aU, 0);
      wr_i16(act, 0x1dcU, static_cast<int16_t>((CL_Rand16() & 0xffffU) % 10U + 5U));
      wr_i16(act, 0x1e0U, 0);
      wr_u16(act, 0x1e08U, 0U);
      act[0x1da] = 2U;
      [[fallthrough]];
    case 2:
      CL_Enemy_AcquireTarget00462520(act);
      {
        const int16_t t = static_cast<int16_t>(rd_i16(act, 0x1dcU) - 1);
        wr_i16(act, 0x1dcU, t);
        if (t > 0) return;
      }
      CL_Vec4_Copy(act + 0x1e88U, act + 0x750U);
      CL_Vec4_Copy(act + 0x1e98U, act + 0x740U);
      CL_Cpc_SetMotionClip(act, 0x200U);
      CL_Legion_ComputeJumpArcToTarget(act);
      act[0x1da] = 1U;
      return;
    case 1:
      if (rd_i16(act, 0x6a8U) >= 5) {
        act[0x1df6] = 1U;
        act[0x1da] = 3U;
        act[0x18e] = 0U;
        act[0x188] = 0U;
      }
      return;
    case 3:
      CL_Player_ApplyVelThunk(act);
      if (act[0x716] != 0U) {
        CL_Cpc_SetMotionClip(act, 0x202U);
        act[0x1da] = 4U;
        CL_Sound_PlayActorCatSe(0x16U, 1, reinterpret_cast<const float*>(act + 0x750U), act);
      }
      return;
    case 4:
      wr_f32(act, 0x744U, wrap_pi(rd_f32(act, 0x744U) + rd_f32(act, 0x1dd8U)));
      wr_f32(act, 0x740U, wrap_pi(rd_f32(act, 0x740U) - 0.7853981852531433f));
      CL_Player_ApplyVelThunk(act);
      if (rd_f32(act, 0x1f8U) >= 0.0f) {
        act[0x1da] = 5U;
        wr_f32(act, 0x208U, 0.07999999821186066f);
        wr_f32(act, 0x1f8U, 0.0f);
        wr_i16(act, 0x1dcU, (rd_i16(act, 0x1e0U) != 0) ? 10 : 2);
      }
      return;
    case 5: {
      wr_f32(act, 0x740U, wrap_pi(rd_f32(act, 0x740U) - 0.7853981852531433f));
      const int16_t rem = static_cast<int16_t>(rd_i16(act, 0x1dcU) - 1);
      wr_i16(act, 0x1dcU, rem);
      if (rem <= 0) {
        act[0x1da] = 6U;
        wr_f32(act, 0x740U, 0.0f);
        wr_f32(act, 0x200U, 0.0f);
        wr_f32(act, 0x210U, 0.0f);
        const uint32_t tier = (rd_u32(mc_u8(), 0x30U) >> 20U) & 0x0fU;
        CL_Cpc_SetMotionClip(act, kBlasphemyPoseClips[tier & 3U]);
      }
      return;
    }
    case 6: {
      if (rd_i16(act, 0x6a8U) > 10) {
        wr_f32(act, 0x744U, wrap_pi(rd_f32(act, 0x744U) - 0.7853981852531433f));
      }
      CL_Player_ApplyVelThunk(act);
      const int16_t probe = static_cast<int16_t>(CL_Player_CheckProbeGround(act, kProbe_00594264));
      wr_i16(act, 0x1deU, probe);
      if (act[0x18e] != 0U) {
        wr_f32(act, 0x208U, rd_f32(act, 0x208U) * 0.20000000298023224f);
        wr_i16(act, 0x1dcU, 0x1e);
        act[0x1da] = 7U;
        wr_f32(act, 0x1f8U, rd_f32(act, 0x1f8U) * 0.20000000298023224f);
      } else if (probe != 0) {
        CL_Legion_SnapPosYToBoneGround(act, reinterpret_cast<const int8_t*>(kProbe_00594264));
        CL_Legion_SpawnBoneLandDust(act, reinterpret_cast<const int8_t*>(kProbe_00594264));
        CL_Unk004624f0(act);
        wr_i16(act, 0x1dcU, -99);
        act[0x1da] = 8U;
      }
      return;
    }
    case 7: {
      wr_f32(act, 0x744U, wrap_pi(rd_f32(act, 0x744U) - 0.7853981852531433f));
      if (rd_i16(act, 0x1deU) == 0) CL_Player_ApplyVelThunk(act);
      const int16_t pr = static_cast<int16_t>(CL_Player_CheckProbeGround(act, kProbe_00594264));
      wr_i16(act, 0x1deU, pr);
      if (pr != 0) {
        CL_Legion_SnapPosYToBoneGround(act, reinterpret_cast<const int8_t*>(kProbe_00594264));
        CL_Legion_SpawnBoneLandDust(act, reinterpret_cast<const int8_t*>(kProbe_00594264));
      }
      const int16_t t = static_cast<int16_t>(rd_i16(act, 0x1dcU) - 1);
      wr_i16(act, 0x1dcU, t);
      if (t <= 0) {
        act[0x1da] = 8U;
      }
      return;
    }
    case 8: {
      wr_f32(act, 0x744U, wrap_pi(rd_f32(act, 0x744U) - 0.7853981852531433f));
      const int16_t dc = rd_i16(act, 0x1dcU);
      if (dc <= 0) {
        if (dc == -99) {
          CL_Vec4_Copy(act + 0x740U, act + 0x1e98U);
          act[0x1da] = 9U;
          wr_u32(act, 0x1dd4U, rd_u32(act, 0x744U));
          return;
        }
        float dv[4] = {};
        CL_Vec4_SubProxy(dv, reinterpret_cast<const float*>(act + 0x1e88U),
                         reinterpret_cast<const float*>(act + 0x750U));
        dv[1] = 0.0f;
        const float y = clamp_pi_and_abs_check(dv, rd_f32(act, 0x744U));
        wr_f32(act, 0x744U, y);
        wr_f32(act, 0x1dd4U, y);
        act[0x1da] = 9U;
        return;
      }
      wr_i16(act, 0x1dcU, static_cast<int16_t>(dc - 1));
      const uint32_t gframe = CL_GLOBAL_VAR(uint32_t, g_LoopFrameCounter, 0x00afc6b8) & 0xffffU;
      if ((gframe % 9U) == 0U) {
        CL_Legion_SpawnBoneLandDust(act, reinterpret_cast<const int8_t*>(kProbe_00594264));
      }
      return;
    }
    case 9: {
      const uint8_t* desc = cl_ptr32_decode<const uint8_t>(rd_u32(act, 0x1dc8U));
      wr_f32(act, 0x1f8U, 0.0f);
      wr_f32(act, 0x1f4U, rd_f32(act, 0x1e4U) * 1.000499963760376f);
      wr_f32(act, 0x1fcU, rd_f32(act, 0x1ecU) * 1.000499963760376f);
      wr_f32(act, 0x208U, desc ? rd_f32(desc, 0x3cU) : 0.0f);
      wr_f32(act, 0x210U, 0.0f);
      wr_f32(act, 0x20cU, 0.0f);
      wr_f32(act, 0x204U, 0.0f);
      wr_f32(act, 0x200U, 0.0f);
      CL_Cpc_SetMotionClip(act, 0x206U);
      act[0x1da] = 10U;
      [[fallthrough]];
    }
    case 10:
      if (rd_i16(act, 0x6a8U) > 0x1a) CL_Player_ApplyVelThunk(act);
      if (CL_Player_CheckFootGround(act) == 0U) return;
      CL_Player_ZeroVel(act);
      wr_u32(act, 0x754U, rd_u32(act, 0x240U));
      wr_u32(act, 0x1dd4U, rd_u32(act, 0x744U));
      CL_Sound_PlayActorCatSe(5U, 1, reinterpret_cast<const float*>(act + 0x750U), act);
      if (rd_i16(act, 0x1e0U) != 0) {
        act[0x1da] = 11U;
        CL_Cpc_SetMotionClip(act, 0x1aU);
      } else {
        CL_Vec4_Copy(act + 0x224U, act + 0x750U);
        act[0x188] = 1U;
        CL_Cpc_SetMotionClipBlend(act, 0x18U, 10U);
        act[0x1da] = 12U;
      }
      [[fallthrough]];
    case 11:
      if (CL_Player_CheckFootGround(act) != 0U) {
        wr_u32(act, 0x754U, rd_u32(act, 0x240U));
      }
      if (CL_Player_CheckFall(act) != 0U) {
        CL_Vec4_Copy(act + 0x224U, act + 0x750U);
        act[0x188] = 1U;
        return;
      }
      if (act[0x716] != 0U) {
        CL_Vec4_Copy(act + 0x224U, act + 0x750U);
        act[0x188] = 1U;
        act[0x1da] = 13U;
      }
      return;
    case 12:
      if (CL_Player_CheckFall(act) == 0U && act[0x716] != 0U) {
        act[0x1df6] = 0U;
        act[0x1da] = 13U;
        CL_Actor_SetState(act, 0U);
      }
      return;
    case 13:
      // 0x00462372 (jump table 0x00462384[13]): return to idle after case 11 sets act[0x1da] = 13.
      CL_Actor_SetState(act, 0U);
      return;
    default:
      return;
  }
}

// 0x00462db0
extern "C" void CL_CDECL CL_Legion_BlasphemySp8_00462db0(void* actor_v) {
  uint8_t* act = static_cast<uint8_t*>(actor_v);
  uint8_t* tgt = static_cast<uint8_t*>(CL_Handle_Resolve(rd_u32(act, 0x284U)));
  uint8_t* lock_tgt = static_cast<uint8_t*>(CL_Handle_Resolve(rd_u32(menu_slot_u8(0x00ad2ea0U), 0U)));
  if (CL_Player_CheckFall(act) != 0U) return;
  if (CL_Squad_FormationAdvance(act, 22500.0f, 0U) != 0U) return;
  if (lock_tgt != nullptr) tgt = lock_tgt;

  switch (act[0x1da]) {
    case 0:
      if (!tgt) {
        CL_Actor_SetState(act, 0U);
        return;
      }
      act[0x1df6] = 0U;
      wr_i16(act, 0x1dcU, lock_tgt != nullptr ? 0x78 : 0x3c);
      wr_i16(act, 0x1deU, lock_tgt != nullptr ? 1 : 0);
      CL_Cpc_SetMotionClipBlend(act, 0x0cU, 0x1eU);
      act[0x1da] = 1U;
      return;
    case 1: {
      if (rd_i16(act, 0x1deU) == 0 && lock_tgt != nullptr) {
        wr_i16(act, 0x1dcU, 0x78);
        wr_i16(act, 0x1deU, 1);
      }
      const int16_t t = static_cast<int16_t>(rd_i16(act, 0x1dcU) - 1);
      wr_i16(act, 0x1dcU, t);
      if (t <= 0) {
        act[0x1da] = 2U;
        return;
      }
      if (!tgt) {
        act[0x1da] = 6U;
        return;
      }
      const float d = CL_Unk0047e290(act, tgt);
      if (d < 0.0f) {
        act[0x1da] = 4U;
        return;
      }
      if (d <= 4.0f) {
        act[0x1da] = 2U;
        return;
      }
      float dv[4] = {};
      CL_Vec4_SubProxy(dv, reinterpret_cast<const float*>(act + 0x750U),
                       reinterpret_cast<const float*>(tgt + 0x750U));
      dv[1] = 0.0f;
      const float ty = clamp_pi_and_abs_check(dv, rd_f32(act, 0x744U));
      wr_f32(act, 0x278U, ty);
      const float run_y = wrap_pi(ty + kPi);
      wr_f32(act, 0x1e60U, run_y);
      float vel_v[4] = {};
      CL_Vec4_FromYawXZ(vel_v, run_y);
      const uint8_t* desc = cl_ptr32_decode<const uint8_t>(rd_u32(act, 0x1dc8U));
      CL_Vec3_ScaleKeepW(vel_v, vel_v, desc ? rd_f32(desc, 0x10U) : 0.0f);
      CL_Vec4_AddProxy(reinterpret_cast<float*>(act + 0x750U),
                       reinterpret_cast<const float*>(act + 0x750U), vel_v);
      const float cur_y = rd_f32(act, 0x744U);
      float dy = wrap_pi(ty - cur_y);
      wr_f32(act, 0x744U, wrap_pi(cur_y + dy * 0.10000000149011612f));
      return;
    }
    case 2: {
      const uint32_t ci = (CL_Rand16() & 0xffffU) % 9U;
      CL_Cpc_SetMotionClipBlend(act, kBlasphemyComboClips[ci], 20U);
      act[0x1da] = 3U;
      [[fallthrough]];
    }
    case 3:
      if (rd_i16(act, 0x6a8U) < 10 && tgt != nullptr) {
        float dv[4] = {};
        CL_Vec4_SubProxy(dv, reinterpret_cast<const float*>(act + 0x750U),
                         reinterpret_cast<const float*>(tgt + 0x750U));
        dv[1] = 0.0f;
        const float y = clamp_pi_and_abs_check(dv, rd_f32(act, 0x744U));
        wr_f32(act, 0x744U, y);
        wr_f32(act, 0x1dd4U, y);
      }
      if (act[0x716] == 0U) return;
      act[0x1da] = 4U;
      [[fallthrough]];
    case 4:
      act[0x1db] = 0U;
      act[0x1da] = 5U;
      [[fallthrough]];
    case 5:
      if (CL_Legion_JumpAndLandSubTick(act) == 0U) return;
      act[0x1da] = 6U;
      [[fallthrough]];
    case 6:
      if (act[0x716] != 0U) {
        CL_Squad_SetUnitCooldownAndClearTarget(act);
        CL_Actor_SetState(act, 0U);
      }
      return;
    default:
      return;
  }
}

// 0x00463280
extern "C" void CL_CDECL CL_Legion_BlasphemySpDisp00463280(void* actor_v) {
  static const FnLegionSub kFns[10] = {
    CL_Legion_BlasphemySp0_00461800,
    CL_Legion_BlasphemySp1_004619d0,
    CL_Legion_BlasphemySp2_00461c10,
    CL_Enemy_SpWaitAnimEnd,
    CL_Legion_Sp4_FadeOutThunk0045f2b0,
    CL_Legion_Sp5_TeleportFadeThunk0045f2c0,
    CL_Enemy_SpWaitAnimEnd,
    CL_Legion_TeleportDropAttack004627d0,
    CL_Legion_BlasphemySp8_00462db0,
    CL_Enemy_SpReturnIdle,
  };
  static const uint16_t kClips[10] = {
    0x0224U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0200U, 0x0014U, 0x0000U, 0x0000U
  };
  legion_sp_dispatch_common(actor_v, kFns, kClips, 10U, false);
}

// ===========================================================================
// 7. Claw 0x26 Handlers (0x00463610 .. 0x00464420)
// ===========================================================================

// 0x00463610
extern "C" void CL_CDECL CL_Legion_ClawSp1_00463610(void* actor_v) {
  uint8_t* act = static_cast<uint8_t*>(actor_v);
  wr_u16(act, 0x1e08U, 0xffffU);
  uint8_t* claw_h = p0_u8() + 0x1e88U;
  uint8_t* claw_st = p0_u8() + 0x1e94U;

  switch (act[0x1da]) {
    case 0: {
      wr_u32(claw_h, 0U, rd_u32(act, 0U));
      act[0x1dfa] = act[0x1df9];
      const float py = rd_f32(p0_u8(), 0x744U);
      wr_f32(act, 0x1dd4U, py);
      wr_f32(act, 0x744U, py);
      uint8_t* pdesc = static_cast<uint8_t*>(CL_Enemy_GetRelocatedDescByVa(0x005c8ee8U));
      if (pdesc) {
        wr_u32(act, 0x1dc8U, cl_ptr32_encode(pdesc));
        wr_u32(act, 0x1e28U, cl_ptr32_encode(pdesc + 0x70U));
      } else {
        reset_actor_desc_handles(act, 0x26U);
      }
      act[0x188] = 0U;
      CL_Player_ZeroVel(act);
      act[0x1df6] = 1U;
      const uint32_t tier = (rd_u32(mc_u8(), 0x2cU) >> 24U) & 0x0fU;
      const uint32_t sidx = tier + static_cast<uint32_t>(act[0x1e11]) * 4U;
      const float* avec = lookup_anchor_vec4(
          (sidx >= 8U) ? kClawAnchorTblHi : kClawAnchorTblLo,
          static_cast<int8_t>(act[0x21]));
      CL_TempMat_Identity();
      CL_TempMat_MulRotY(rd_f32(p0_u8(), 0x744U));
      CL_TempMat_AddTranslation(reinterpret_cast<const float*>(p0_u8() + 0x750U));
      float target_pt[4] = {};
      CL_TempMat_TransformVec4W(target_pt, avec);
      const uint8_t* desc = pdesc ? pdesc : static_cast<const uint8_t*>(CL_Legion_GetActorDesc(0x26U));
      const float* wall_p = desc ? reinterpret_cast<const float*>(desc + 0x90U) : nullptr;
      float checked[4] = {};
      CL_Stage_CheckWall(checked, reinterpret_cast<const float*>(p0_u8() + 0x750U), target_pt, wall_p);
      CL_Vec4_Copy(act + 0x750U, checked);
      CL_Cpc_SetMotionClip(act, 0x212U);
      set_legion_active_mask(act, true);
      act[0x900] = 0x80U;
      act[0x1da] = 1U;
      return;
    }
    case 1: {
      if (rd_i16(act, 0x6a8U) > 0x11 && rd_i16(claw_st, 0U) == 0) {
        wr_i16(claw_st, 0U, static_cast<int16_t>(CL_Legion_IsInLockOnBox(act)));
      }
      if (rd_i16(act, 0x6a8U) <= 0x14) return;
      if (rd_i16(claw_st, 0U) == 0) {
        CL_Player_ZeroVel(act);
        act[0x1da] = 4U;
        return;
      }
      act[0x1da] = 2U;
      if (CL_Pad_SetVibration(0, 0, 0, 0, 0) == 0U) {
        CL_Pad_SetVibration(10, 10, 0x80, 0, 0);
      }
      return;
    }
    case 2:
      CL_Cpc_SetMotionClip(act, 0x214U);
      CL_Sound_PlayActorCatSe(0x17U, 1, reinterpret_cast<const float*>(act + 0x750U), act);
      act[0x188] = 0U;
      act[0x194] = 1U;
      act[0x18e] = 0U;
      wr_u16(act, 0x1e02U, 0U);
      wr_u32(act, 0x268U, rd_u32(p0_u8(), 0x754U));
      act[0x1da] = 3U;
      [[fallthrough]];
    case 3: {
      const int16_t cst = rd_i16(claw_st, 0U);
      if (rd_i16(act, 0x6a8U) < 10 && cst != 2) return;
      if (cst == 2) {
        wr_f32(act, 0x740U, wrap_pi(rd_f32(act, 0x740U) + 1.5707963705062866f));
        CL_Player_ApplyVelThunk(act);
        if (act[0x18e] == 0U && rd_u16(act, 0x1e02U) < 2U) {
          if (rd_f32(act, 0x1f8U) < 0.0f) {
            // 0x004638dd..0x00463930: if floor_y >= start_y - 96.0f, clamp and keep flying;
            // otherwise (hit raised cliff/ledge), fall through to detonate (case 4).
            if (rd_f32(act, 0x240U) >= rd_f32(act, 0x268U) - 96.0f) {
              const float nx = rd_f32(act, 0x240U) - 2.0f;
              if (nx <= rd_f32(act, 0x754U)) {
                wr_f32(act, 0x754U, nx);
              }
              return;
            }
          } else {
            if (rd_f32(act, 0x240U) - 3.0f >= rd_f32(act, 0x754U)) return;
          }
        }
      }
      CL_Player_ZeroVel(act);
      act[0x1da] = 4U;
      return;
    }
    case 4: {
      const uint32_t tier = (rd_u32(mc_u8(), 0x2cU) >> 24U) & 0x0fU;
      const uint8_t* bn3 = get_bone_ptr(act, 3U);
      if (bn3) {
        const float* pos = reinterpret_cast<const float*>(bn3 + 0xf0U);
        CL_Fx_SpawnExplosionWithSeAndVib00495100(pos, static_cast<int32_t>(tier));
        static const int32_t kOrbIds[4] = { 0x3c, 0x3d, 0x3e, 0x3f };
        CL_Proj_SpawnGrowOrb(reinterpret_cast<const uint32_t*>(act),
                             reinterpret_cast<const uint32_t*>(pos),
                             kOrbIds[tier & 3U]);
      }
      act[0x1e10] = 2U;
      reset_actor_desc_handles(act, 0x26U);
      act[0x1da] = 6U;
      return;
    }
    case 5: {
      const int16_t a = static_cast<int16_t>(rd_i16(act, 0x1e2U) - rd_i16(act, 0x1deU));
      if (a <= 1) {
        wr_i16(act, 0x1e2U, 1);
        act[0x1e10] = 2U;
        CL_Player_ZeroVel(act);
        act[0x900] = 1U;
        act[0x1da] = 6U;
        act[0x1dfa] = 0xffU;
        CL_Enemy_FreeAndDrop(act);
        set_legion_active_mask(act, false);
      } else {
        wr_i16(act, 0x1e2U, a);
        act[0x900] = static_cast<uint8_t>(a);
      }
      return;
    }
    case 6:
      act[0x1e10] = 2U;
      act[0x1dfa] = 0xffU;
      CL_Enemy_FreeAndDrop(act);
      set_legion_active_mask(act, false);
      return;
    default:
      return;
  }
}

// 0x00463e70
extern "C" void CL_CDECL CL_Legion_ClawSp7_00463e70(void* actor_v) {
  uint8_t* act = static_cast<uint8_t*>(actor_v);
  wr_u16(act, 0x1e08U, 0xffffU);
  switch (act[0x1db]) {
    case 0: {
      act[0x1df6] = 1U;
      act[0x188] = 0U;
      const uint32_t ci = (CL_Rand16() & 0xffffU) % 3U;
      CL_Cpc_SetMotionClipBlend(act, kClawComboClips[ci], 10U);
      act[0x1db] = 1U;
      [[fallthrough]];
    }
    case 1:
      if (act[0x716] == 0U) return;
      act[0x1db] = 2U;
      [[fallthrough]];
    case 2: {
      const uint32_t tier = (rd_u32(mc_u8(), 0x30U) >> 24U) & 0x0fU;
      const uint8_t* bn3 = get_bone_ptr(act, 3U);
      if (bn3) {
        const float* pos = reinterpret_cast<const float*>(bn3 + 0xf0U);
        CL_Fx_SpawnExplosionWithSeAndVib00495100(pos, 0);
        CL_Proj_SpawnGrowOrb(reinterpret_cast<const uint32_t*>(act),
                             reinterpret_cast<const uint32_t*>(pos), 0x20);
      }
      const int16_t new_sp = static_cast<int16_t>(
          rd_i16(mc_u8(), 0x14U) - static_cast<int16_t>(kClawBombSpCost[tier & 3U]));
      wr_i16(mc_u8(), 0x14U, new_sp);
      act[0x1db] = 3U;
      [[fallthrough]];
    }
    case 3:
      wr_f32(act, 0x754U, rd_f32(act, 0x754U) - 500.0f);
      act[0x1df6] = 1U;
      act[0x188] = 0U;
      act[0x194] = 0U;
      act[0x900] = 1U;
      wr_i16(act, 0x1e0U, 0xb4);
      act[0x1db] = 4U;
      [[fallthrough]];
    case 4: {
      const int16_t t = static_cast<int16_t>(rd_i16(act, 0x1e0U) - 1);
      wr_i16(act, 0x1e0U, t);
      act[0x1e10] = 2U;
      if (t <= 0) {
        act[0x1df9] = 5U;
        CL_Actor_SetState(act, 0x10U);
      }
      return;
    }
    default:
      return;
  }
}

// 0x00463fc0
extern "C" void CL_CDECL CL_Legion_ClawSp8_00463fc0(void* actor_v) {
  uint8_t* act = static_cast<uint8_t*>(actor_v);
  uint8_t* tgt = static_cast<uint8_t*>(CL_Handle_Resolve(rd_u32(act, 0x284U)));
  uint8_t* lock_tgt = static_cast<uint8_t*>(CL_Handle_Resolve(rd_u32(menu_slot_u8(0x00ad2ea0U), 0U)));
  if (lock_tgt != nullptr) tgt = lock_tgt;

  auto low_sp = [&]() -> bool {
    const uint32_t tier = (rd_u32(mc_u8(), 0x30U) >> 24U) & 0x0fU;
    return rd_i16(mc_u8(), 0x14U) < static_cast<int16_t>(kClawBombSpCost[tier & 3U]);
  };

  switch (act[0x1db]) {
    case 0:
      if (CL_Squad_FormationAdvance(act, 22500.0f, 0U) != 0U) return;
      if (!tgt || low_sp()) {
        CL_Actor_SetState(act, 0U);
        return;
      }
      wr_i16(act, 0x1dcU, lock_tgt != nullptr ? 0x78 : 0x1e);
      wr_i16(act, 0x1deU, lock_tgt != nullptr ? 1 : 0);
      act[0x1db] = 1U;
      return;
    case 1: {
      if (CL_Squad_FormationAdvance(act, 22500.0f, 0U) != 0U) return;
      if (rd_f32(act, 0x240U) - rd_f32(act, 0x754U) > 3.0f) {
        wr_f32(act, 0x1f8U, 1.0f);
        CL_Player_ApplyVelThunk(act);
      } else {
        wr_u32(act, 0x754U, rd_u32(act, 0x240U));
        CL_Player_ZeroVel(act);
      }
      if (rd_i16(act, 0x1deU) == 0 && lock_tgt != nullptr) {
        wr_i16(act, 0x1dcU, 0x78);
        wr_i16(act, 0x1deU, 1);
      }
      const int16_t t = static_cast<int16_t>(rd_i16(act, 0x1dcU) - 1);
      wr_i16(act, 0x1dcU, t);
      if (t <= 0) {
        act[0x1db] = 2U;
        return;
      }
      if (!tgt) {
        CL_Actor_SetState(act, 0U);
        return;
      }
      if (CL_Unk0047e290(act, tgt) <= 4.0f) {
        act[0x1db] = 2U;
        return;
      }
      float dv[4] = {};
      CL_Vec4_SubProxy(dv, reinterpret_cast<const float*>(act + 0x750U),
                       reinterpret_cast<const float*>(tgt + 0x750U));
      dv[1] = 0.0f;
      const float ty = clamp_pi_and_abs_check(dv, rd_f32(act, 0x744U));
      wr_f32(act, 0x278U, ty);
      wr_f32(act, 0x1e60U, wrap_pi(ty + kPi));
      CL_Unk0045a240(act);
      return;
    }
    case 2:
      if (low_sp()) {
        CL_Actor_SetState(act, 0U);
        return;
      }
      wr_u16(act, 0x1e08U, 0xffffU);
      {
        uint8_t* pdesc = static_cast<uint8_t*>(CL_Enemy_GetRelocatedDescByVa(0x005c8ee8U));
        if (pdesc) {
          wr_u32(act, 0x1dc8U, cl_ptr32_encode(pdesc));
          wr_u32(act, 0x1e28U, cl_ptr32_encode(pdesc + 0x70U));
        } else {
          reset_actor_desc_handles(act, 0x26U);
        }
      }
      {
        const uint32_t ci = (CL_Rand16() & 0xffffU) % 3U;
        CL_Cpc_SetMotionClipBlend(act, kClawComboClips[ci], 10U);
      }
      act[0x1db] = 3U;
      [[fallthrough]];
    case 3:
      if (act[0x716] == 0U) {
        if (CL_Squad_FormationAdvance(act, 22500.0f, 0U) != 0U) return;
        if (act[0x716] == 0U) return;
      }
      if (low_sp()) {
        CL_Actor_SetState(act, 0U);
        return;
      }
      {
        const uint32_t tier = (rd_u32(mc_u8(), 0x30U) >> 24U) & 0x0fU;
        const uint8_t* bn3 = get_bone_ptr(act, 3U);
        if (bn3) {
          const float* pos = reinterpret_cast<const float*>(bn3 + 0xf0U);
          CL_Fx_SpawnExplosionWithSeAndVib00495100(pos, static_cast<int32_t>(tier));
          static const int32_t kBombIds[4] = { 0x20, 0x21, 0x22, 0x23 };
          CL_Proj_SpawnGrowOrb(reinterpret_cast<const uint32_t*>(act),
                               reinterpret_cast<const uint32_t*>(pos),
                               kBombIds[tier & 3U]);
        }
        int16_t sp = static_cast<int16_t>(
            rd_i16(mc_u8(), 0x14U) - static_cast<int16_t>(kClawBombSpCost[tier & 3U]));
        if (sp < 0) sp = 0;
        wr_i16(mc_u8(), 0x14U, sp);
        act[0x1db] = 4U;
      }
      [[fallthrough]];
    case 4:
      wr_f32(act, 0x754U, rd_f32(act, 0x754U) - 500.0f);
      reset_actor_desc_handles(act, 0x26U);
      act[0x1df6] = 1U;
      act[0x188] = 0U;
      act[0x194] = 0U;
      wr_i16(act, 0x1e0U, 0x78);
      act[0x1db] = 5U;
      [[fallthrough]];
    case 5: {
      const int16_t t = static_cast<int16_t>(rd_i16(act, 0x1e0U) - 1);
      wr_i16(act, 0x1e0U, t);
      act[0x1e10] = 2U;
      if (t <= 0) {
        CL_Squad_SetUnitCooldownAndClearTarget(act);
        act[0x1df9] = 5U;
        CL_Actor_SetState(act, 0x10U);
      }
      return;
    }
    default:
      return;
  }
}

// 0x00464420
extern "C" void CL_CDECL CL_Legion_ClawSpDisp00464420(void* actor_v) {
  static const FnLegionSub kFns[10] = {
    CL_Legion_SpawnHoldFloorTick2,
    CL_Legion_ClawSp1_00463610,
    CL_Legion_EnterBombSelfDestruct00463bb0,
    CL_Enemy_SpWaitAnimEnd,
    CL_Legion_Sp4_FadeOutThunk0045f2b0,
    CL_Legion_Sp5_TeleportFadeThunk0045f2c0,
    CL_Enemy_SpWaitAnimEnd,
    CL_Legion_ClawSp7_00463e70,
    CL_Legion_ClawSp8_00463fc0,
    CL_Enemy_SpReturnIdle,
  };
  static const uint16_t kClips[10] = {
    0x0224U, 0x0000U, 0x0000U, 0x0000U, 0x0234U, 0x0000U, 0x0000U, 0x0210U, 0x0000U, 0x0000U
  };
  legion_sp_dispatch_common(actor_v, kFns, kClips, 10U, true);
}

// ===========================================================================
// 8. Thanatos 0x27..0x2a Handlers (0x00464590 .. 0x00466850)
// ===========================================================================

// 0x00464590
extern "C" void CL_CDECL CL_Legion_Than0Tick0_00464590(void* actor_v) {
  (void)CL_Legion_FollowStepFast(actor_v);
}

// 0x00465350
extern "C" void CL_CDECL CL_Legion_Than1Tick0_00465350(void* actor_v) {
  (void)CL_Legion_FollowStepSlow(actor_v);
}

// 0x00465da0
extern "C" void CL_CDECL CL_Legion_Than2Tick0_00465da0(void* actor_v) {
  (void)CL_Legion_DispatchSub(actor_v);
}

// 0x00466850
extern "C" void CL_CDECL CL_Legion_Than3Tick0_00466850(void* actor_v) {
  (void)CL_Legion_DispatchSub(actor_v);
}

// 0x00464ce0
extern "C" void CL_CDECL CL_Legion_Than0Sp8_00464ce0(void* actor_v) {
  uint8_t* act = static_cast<uint8_t*>(actor_v);
  uint8_t* team_u = cl_ptr32_decode<uint8_t>(CL_Thanatos_GetWorkPtrSlot(1));
  uint8_t* tgt = static_cast<uint8_t*>(CL_Handle_Resolve(rd_u32(act, 0x284U)));
  uint8_t* lock_tgt = static_cast<uint8_t*>(CL_Handle_Resolve(rd_u32(menu_slot_u8(0x00ad2ea0U), 0U)));
  if (lock_tgt != nullptr) tgt = lock_tgt;

  switch (act[0x1da]) {
    case 0:
      if (CL_Squad_FormationAdvance(act, 22500.0f, 0U) != 0U) return;
      if (!tgt) {
        CL_Actor_SetState(act, 0U);
        return;
      }
      wr_u32(act, 0x284U, rd_u32(tgt, 0U));
      act[0x1df6] = 1U;
      if (team_u) team_u[0x1e10] = 2U;
      CL_Thanatos_TeamSubSet(act, 0);
      CL_Thanatos_SetModeByte(1U);
      act[0x1da] = 1U;
      return;
    case 1:
      if (team_u) team_u[0x1e10] = 2U;
      CL_Sound_PlayActorBoneSe(0x270f00U, act, 0, 0U);
      act[0x188] = 0U;
      act[0x900] = 0x80U;
      wr_i16(act, 0x1e2U, 0x80);
      wr_i16(act, 0x1deU, 6);
      act[0x1da] = 2U;
      [[fallthrough]];
    case 2: {
      if (team_u) team_u[0x1e10] = 2U;
      int16_t a = static_cast<int16_t>(rd_i16(act, 0x1e2U) - rd_i16(act, 0x1deU));
      if (a <= 1) {
        a = 1;
        act[0x194] = 0U;
        act[0x188] = 0U;
        act[0x1e10] = 2U;
        act[0x1da] = 3U;
      }
      wr_i16(act, 0x1e2U, a);
      act[0x900] = static_cast<uint8_t>(a);
      return;
    }
    case 3: {
      act[0x1e10] = 2U;
      if (!tgt) {
        act[0x1da] = 7U;
        return;
      }
      const uint32_t aerial = CL_Enemy_IsSpecialAerialType(tgt);
      act[0x194] = (aerial != 0U) ? 0U : 1U;
      act[0x188] = 1U;
      const float* tbox = cl_ptr32_decode<const float>(rd_u32(tgt, 0x1e28U));
      const float r = -(tbox ? tbox[0] : 0.0f) * 0.5f;
      const uint8_t* tbn = get_bone_ptr(tgt, tgt[0x1e33]);
      float bpos[4] = {};
      if (tbn) {
        CL_TempMat_Load(tbn + 0xc0U);
        float unp[4] = {};
        CL_Color_UnpackSignedBytesToVec4(unp, rd_u32(tgt, 0x1e30U));
        CL_TempMat_TransformVec3Mat(bpos, unp);
      }
      const float tyaw = rd_f32(tgt, 0x744U);
      const float offs[4] = { std::sin(tyaw) * r, 0.0f, std::cos(tyaw) * r, 1.0f };
      CL_TempMat_Identity();
      CL_TempMat_MulRotY(tyaw);
      bpos[1] += 8.0f;
      CL_TempMat_AddTranslation(bpos);
      float xform[4] = {};
      CL_TempMat_TransformVec4W(xform, offs);

      if (aerial == 0U) {
        const uint8_t* desc = static_cast<const uint8_t*>(CL_Legion_GetActorDesc(rd_u16(act, 0x1ceU)));
        const float* wall_p = desc ? reinterpret_cast<const float*>(desc + 0x90U) : nullptr;
        float checked[4] = {};
        CL_Stage_CheckWall(checked, reinterpret_cast<const float*>(act + 0x750U), xform, wall_p);
        CL_Vec4_Copy(act + 0x750U, checked);
      } else {
        CL_Vec4_Copy(act + 0x750U, xform);
      }
      CL_Vec4_Copy(act + 0x224U, act + 0x750U);

      float dv[4] = {};
      CL_Vec4_SubProxy(dv, reinterpret_cast<const float*>(act + 0x750U), bpos);
      dv[1] = 0.0f;
      const float ny = clamp_pi_and_abs_check(dv, rd_f32(act, 0x744U));
      wr_f32(act, 0x744U, ny);
      wr_f32(act, 0x1dd4U, ny);
      act[0x900] = 1U;
      wr_i16(act, 0x1deU, 1);
      wr_i16(act, 0x1e0U, 6);
      CL_Cpc_SetMotionClip(act, 0x200U);
      act[0x1da] = 4U;
      return;
    }
    case 4: {
      int16_t a = static_cast<int16_t>(rd_i16(act, 0x1deU) + rd_i16(act, 0x1e0U));
      if (a >= 0x80) {
        a = 0x80;
        act[0x1da] = 5U;
      }
      wr_i16(act, 0x1deU, a);
      act[0x900] = static_cast<uint8_t>(a);
      return;
    }
    case 5:
      if (CL_Squad_FormationAdvance(act, 22500.0f, 0U) != 0U) return;
      if (rd_i16(act, 0x6a8U) == 0x46) {
        act[0x194] = 0U;
        act[0x188] = 0U;
        act[0x900] = 0x80U;
        wr_i16(act, 0x1e2U, 0x80);
        wr_i16(act, 0x1deU, 6);
        act[0x1da] = 6U;
      }
      return;
    case 6: {
      if (team_u) team_u[0x1e10] = 2U;
      int16_t a = static_cast<int16_t>(rd_i16(act, 0x1e2U) - rd_i16(act, 0x1deU));
      if (a <= 1) {
        a = 1;
        act[0x194] = 0U;
        act[0x188] = 0U;
        act[0x1e10] = 2U;
        act[0x1da] = 7U;
      }
      wr_i16(act, 0x1e2U, a);
      act[0x900] = static_cast<uint8_t>(a);
      return;
    }
    case 7:
      CL_Squad_SetUnitCooldownAndClearTarget(act);
      act[0x1e10] = 2U;
      act[0x194] = 1U;
      act[0x188] = 1U;
      CL_Squad_TeleportNextToPlayer(act);
      {
        const uint8_t gm = menu_slot_u8(0x00ad2e9bU)[0];
        if (gm == 0U) {
          if (rd_u16(act, 0x6a4U) != 0x2aU) CL_Cpc_SetMotionClip(act, 0x2aU);
        } else if (gm == 1U) {
          if (rd_u16(act, 0x6a4U) != 0U) CL_Cpc_SetMotionClip(act, 0U);
        }
      }
      act[0x900] = 1U;
      wr_i16(act, 0x1e2U, 1);
      wr_i16(act, 0x1deU, 6);
      act[0x1da] = 8U;
      return;
    case 8: {
      int16_t a = static_cast<int16_t>(rd_i16(act, 0x1e2U) + rd_i16(act, 0x1deU));
      if (a >= 0x80) {
        a = 0x80;
        act[0x1da] = 9U;
      }
      wr_i16(act, 0x1e2U, a);
      act[0x900] = static_cast<uint8_t>(a);
      return;
    }
    case 9:
      CL_Actor_SetState(act, 0U);
      return;
    default:
      return;
  }
}

// 0x00465240
extern "C" void CL_CDECL CL_Legion_Than0SpDisp00465240(void* actor_v) {
  static const FnLegionSub kFns[10] = {
    CL_Legion_Sp0_IdleWatchThunk00466860,
    CL_Legion_Sp1_FollowThunk004646b0,
    CL_Enemy_BeginCombo004646c0,
    CL_Enemy_SpReturnIdle,
    CL_Legion_Sp4_DeathThunk00466670,
    CL_Legion_Sp5_DespawnThunk00465230,
    CL_Enemy_SpWaitAnimEnd,
    CL_Enemy_SpWaitAnimEnd,
    CL_Legion_Than0Sp8_00464ce0,
    CL_Enemy_SpReturnIdle,
  };
  static const uint16_t kClips[10] = {
    0x0224U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U
  };
  legion_sp_dispatch_common(actor_v, kFns, kClips, 10U, false);
}
