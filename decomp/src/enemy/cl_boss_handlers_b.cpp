// Boss B007 / B008 / B014 AI & sp_disp handlers (28 exported VAs + 3 static helpers + 1 deferred helper)
// Decompiled from ChaosLegion.exe (0x004446f0..0x004494f0).
// @file cl_boss_handlers_b.cpp

#include "cl_types.h"
#include "cl_globals.h"
#include "cl_platform.h"

#include <cmath>
#include <cstdint>
#include <cstring>

#ifndef CL_CDECL
#if defined(_WIN32) && !defined(__x86_64__)
#define CL_CDECL __cdecl
#else
#define CL_CDECL
#endif
#endif

using namespace cl_decomp;

// --- Memory read/write helpers -----------------------------------------------

static inline uint16_t rd_u16(const uint8_t* p, size_t off) {
  uint16_t v = 0;
  std::memcpy(&v, p + off, sizeof(v));
  return v;
}

static inline int16_t rd_i16(const uint8_t* p, size_t off) {
  int16_t v = 0;
  std::memcpy(&v, p + off, sizeof(v));
  return v;
}

static inline uint32_t rd_u32(const uint8_t* p, size_t off) {
  uint32_t v = 0;
  std::memcpy(&v, p + off, sizeof(v));
  return v;
}

static inline float rd_f32(const uint8_t* p, size_t off) {
  float v = 0.0f;
  std::memcpy(&v, p + off, sizeof(v));
  return v;
}

static inline void wr_u16(uint8_t* p, size_t off, uint16_t v) {
  std::memcpy(p + off, &v, sizeof(v));
}

static inline void wr_i16(uint8_t* p, size_t off, int16_t v) {
  std::memcpy(p + off, &v, sizeof(v));
}

static inline void wr_u32(uint8_t* p, size_t off, uint32_t v) {
  std::memcpy(p + off, &v, sizeof(v));
}

static inline void wr_f32(uint8_t* p, size_t off, float v) {
  std::memcpy(p + off, &v, sizeof(v));
}

static inline float bits_to_f32(uint32_t bits) {
  float v = 0.0f;
  std::memcpy(&v, &bits, sizeof(v));
  return v;
}

static inline float clamp_pi_f32(float v) {
  const float neg_pi = bits_to_f32(0xc0490fdbU);
  const float pos_pi = bits_to_f32(0x40490fdbU);
  if (v < neg_pi) {
    return neg_pi;
  }
  if (v > pos_pi) {
    return pos_pi;
  }
  return v;
}

static inline float wrap_pi_f32(float v) {
  const float neg_pi = bits_to_f32(0xc0490fdbU);
  const float pos_pi = bits_to_f32(0x40490fdbU);
  const float two_pi = bits_to_f32(0x40c90fdbU);
  if (v > pos_pi) {
    return v - two_pi;
  }
  if (v < neg_pi) {
    return v + two_pi;
  }
  return v;
}

// --- External C engine callees -----------------------------------------------

// 0x00405ba0
extern "C" void CL_CDECL CL_NoOp_00405ba0(void);
// 0x0042ed50
extern "C" void CL_CDECL CL_Deferred_QueuePush(void (*fn)(void*), void* arg);
// 0x00435170
extern "C" void CL_CDECL CL_Unk00435170(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, const void* mat_src);
// 0x00444680
extern "C" float* CL_CDECL CL_Unk00444680(float t, float* out4, const void* mat);
// 0x00444aa0
extern "C" void CL_CDECL CL_Boss_TickVibrateScript1(const void* actor);
// 0x00444c40
extern "C" float CL_CDECL CL_Unk00444c40(void* obj);
// 0x00444ca0
extern "C" float CL_CDECL CL_Actor_YawToPointClamped(const void* actor, const float* target_pos);
// 0x00444d50
extern "C" uint32_t CL_CDECL CL_Actor_StepYawSlow001(void* actor, float target_yaw);
// 0x00444e30
extern "C" void CL_CDECL CL_Enemy_SpawnPortalWaveFrom1ec8(void* actor, int32_t count);
// 0x00445af0
extern "C" uint32_t CL_CDECL CL_Unk00445af0(void* actor, void* work);
// 0x004461c0
extern "C" void CL_CDECL CL_Boss_TickVibrateScript2(const void* actor);
// 0x004462f0
extern "C" uint32_t CL_CDECL CL_Boss_BreakArmorPart004462f0(void* actor_ptr, int32_t part_idx);
// 0x00446de0
extern "C" void CL_CDECL CL_Unk00446de0(void* actor);
// 0x004478b0
extern "C" uint8_t CL_CDECL CL_Unk004478b0(void* actor);
// 0x00448060
extern "C" void CL_CDECL CL_Boss_JumpToNearestPerch(void* actor, int32_t frames, int32_t pick_far);
// 0x00448460
extern "C" void CL_CDECL CL_Boss_TickPerchLeap00448460(void* actor_ptr, int32_t pick_far);
// 0x004488b0
extern "C" void CL_CDECL CL_Unk004488b0(void* actor);
// 0x004489b0
extern "C" void CL_CDECL CL_Enemy_TickStunAnim(void* actor);
// 0x00448aa0
extern "C" int32_t CL_CDECL CL_Boss_CountLiveMinionsAndEmit(void* actor);
// 0x00448b50
extern "C" void CL_CDECL CL_Unk00448b50(void* actor);
// 0x00448ba0
extern "C" void CL_CDECL CL_Boss_TickDelayedSlotInsert(void* actor);
// 0x0047a7b0
extern "C" void CL_CDECL CL_Player_SpawnAt(void* actor_obj, const float* pos4, const float* rot4);
// 0x0047dcd0
extern "C" void CL_CDECL CL_Actor_SetTeamAndBindSlot(uint8_t* act, uint8_t team_id);
// 0x0047e810
extern "C" void CL_CDECL CL_Actor_SetState(void* actor_obj, uint8_t new_state);
// 0x0047eab0
extern "C" void CL_CDECL CL_Player_ApplyVelThunk(void* actor_obj);
// 0x0047ef50
extern "C" void CL_CDECL CL_Player_ZeroVel(void* actor_obj);
// 0x00480430
extern "C" void CL_CDECL CL_Actor_ResetMotionFields(uint8_t* act);
// 0x00480d90
extern "C" uint32_t CL_CDECL CL_Sound_PlayActorCatSe(uint32_t cat, int32_t idx, const float* pos, void* actor_obj);
// 0x00481740
extern "C" void CL_CDECL CL_Sound_TickIdleSeTimer(void* actor);
// 0x00481860
extern "C" void CL_CDECL CL_Sound_PlaySe(int32_t se_id, int32_t vol, int32_t pan, int32_t prio);
// 0x004822d0
extern "C" void CL_CDECL CL_Sound_PlayActorBoneSe(uint32_t se_id, void* actor_obj, int32_t bone_idx, uint32_t flags_arg);
// 0x00482370
extern "C" void CL_CDECL CL_Sound_PlaySe3DOpt(int32_t se_id, const float* pos, uint32_t flags_arg);
// 0x00490330
extern "C" void CL_CDECL CL_Fx_SpawnAuraSmokeTask00490330(void* actor_v, uint16_t duration);
// 0x00491e50
extern "C" void* CL_CDECL CL_Fx_SpawnDisintegrateTask00491e50(void* actor_ptr);
// 0x00494020
extern "C" void CL_CDECL CL_Fx_SpawnDustBurst00494020(const void* pos_ptr, int16_t life);
// 0x00496ab0
extern "C" void* CL_CDECL CL_Fx_SpawnE047Portal(const float* pos4, void* owner_actor);
// 0x004a1b00
extern "C" void CL_CDECL CL_Fx_CreateSoulCrest(void* actor_obj);
// 0x004a61e0
extern "C" void* CL_CDECL CL_Fx_SpawnShockwave(const float* pos4);
// 0x004b20f0
extern "C" void CL_CDECL CL_Fx_SpawnShockwaveFan5Boss(const uint32_t* owner, float speed);
// 0x004b2e60
extern "C" uint32_t CL_CDECL CL_FxTask_SpawnShockwaveDistort(const uint32_t* owner, const float* pos4, float radius, uint32_t p4, uint32_t p5, uint32_t dur);
// 0x004bd970
extern "C" uint32_t CL_CDECL CL_Fx_SpawnFallingDebrisTask(void);
// 0x004bfb80
extern "C" uint32_t CL_CDECL CL_Slot4x1c_TryInsert(void* obj, int32_t type_id, const void* vec, float val, uint16_t max_t, int32_t tag);
// 0x004d5af0
extern "C" uint32_t CL_CDECL CL_Proj_SpawnHomingLaser(const uint8_t* actor, const float* pos4, const float* dir4, uint32_t target_h, int32_t kind, uint32_t param6, uint32_t param7);
// 0x004e78a0
extern "C" void CL_CDECL CL_Camera_AddShake(int32_t slot_idx, const float* pos4, float radius, float freq, float amp, int16_t dur, float falloff);
// 0x004e7af0
extern "C" void CL_CDECL CL_Cam_AddShakeActorPos(void* actor, float amp, int32_t dur);
// 0x004eb300
extern "C" void CL_CDECL CL_Fx_Vec3TransformCoordMat(float* out4, const float* m, const float* v4);
// 0x004eb440
extern "C" void CL_CDECL CL_Fx_RandJitterPos(float* out4, const float* base4, float range);
// 0x004ebd20
extern "C" float CL_CDECL CL_Vec3_LengthProxy(const float* v);
// 0x004eecf0
extern "C" void CL_CDECL CL_Cpc_SetSlotBoneTex(void* actor_obj, int32_t bone_idx, int32_t tex_idx);
// 0x004efb60
extern "C" uint32_t CL_CDECL CL_Cpc_SetMotionClip(void* actor_obj, uint32_t motion_id);
// 0x004f00e0
extern "C" uint8_t CL_CDECL CL_Cpc_SetMotionClipBlend(void* actor_obj, uint32_t motion_id, uint32_t blend_frames);
// 0x004facd0
extern "C" uint32_t CL_CDECL CL_Rand16(void);
// 0x004fcb90
extern "C" float CL_CDECL CL_Vec3_Atan2XZ(const float* v);
// 0x004fcba0
extern "C" float CL_CDECL CL_Vec3_Atan2DeltaXZ(const float* from, const float* to);
// 0x004fcbd0
extern "C" float CL_CDECL CL_Vec3_SetLen(float* out4, const float* in4, float target_len);
// 0x004fcd50
extern "C" void CL_CDECL CL_TempMat_Load(const void* src);
// 0x004fd040
extern "C" void CL_CDECL CL_Vec4_SubProxy(float* out, const float* a, const float* b);
// 0x004fd080
extern "C" void CL_CDECL CL_TempMat_TransformVec4W(float* out4, const float* v4);
// 0x004fd0a0
extern "C" void CL_CDECL CL_TempMat_TransformVec3Mat(float* out4, const float* in3);
// 0x004fd4b0
extern "C" float CL_CDECL CL_Math_Fabs(float x);
// 0x005025e0
extern "C" void* CL_CDECL CL_Enemy_Spawn(void* spawner, int32_t team, const void* ent16);
// 0x005026e0
extern "C" void CL_CDECL CL_Enemy_FreeAndDrop(void* actor);
// 0x00503fb0
extern "C" int32_t CL_CDECL CL_Stage_CheckWall(float* out_pos, const float* pos_orig, const float* pos_target, const float* wall_params);
// 0x00505570
extern "C" uint64_t CL_CDECL CL_Stage_EvalFloor(float* floor_out, const float* pos);
// 0x00506c50
extern "C" void CL_CDECL CL_StageCutscene_Start(uint32_t mode, int32_t param1, uint32_t param2);
// 0x00507030
extern "C" void CL_CDECL CL_WaveSpawner_ClearForceKill(uint8_t* sp);
// 0x00509550
extern "C" void CL_CDECL CL_Squad_Recall(void* player_obj, uint32_t slot_filter);
// 0x004464e0
extern "C" void CL_CDECL CL_Enemy_PlayExplosionSeAndFx004464e0(const float* pos, float scale);
// 0x004779e0
extern "C" void CL_CDECL CL_Enemy_TickCore_004779e0(uint8_t* act);
// 0x00506e20
extern "C" void* CL_CDECL CL_WaveSpawner_Alloc(void);
// 0x00507a30
extern "C" void CL_CDECL CL_WaveSpawner_CheckRelease(void* spawner);
// 0x00543ba0
extern "C" void CL_CDECL CL_Mat4_Copy(void* dst, const void* src);
// 0x00543ce0
extern "C" void CL_CDECL CL_Mat4_Identity(float* out);
// 0x005440c0
extern "C" void CL_CDECL CL_Vec4_Copy(void* dst, const void* src);
// 0x005440e0
extern "C" void CL_CDECL CL_Vec4_Add(float* out, const float* a, const float* b);
// 0x00578ec0
extern "C" uint32_t CL_CDECL CL_Pad_SetVibration(int32_t, int32_t, int32_t, int32_t, int32_t);

// Forward declarations for exported handlers referenced internally
extern "C" void CL_CDECL CL_Enemy_VA_00448970(void* actor);

// --- Static .data / .rdata / .bss tables -------------------------------------

// 0x00680a08..0x00680a37: B007 bone2 dust burst positions (3 vec4s following g_BossArmorDebris_0067fe40)
static float s_BossDustPos_00680a08[3][4] = {};

// 0x005c2a98..0x005c2c17: B007 curve 0 (mutable .data; overwritten at [0] and [4] during flight)
static float s_B007Curve0_005c2a98[24][4] = {
    {  64.0f, -200.0f, 280.0f,  0.0f },
    {  35.0f, -195.0f, 275.0f, -0.52359998f },
    {  32.0f, -195.0f, 270.0f,  0.0f },
    {  32.0f, -195.0f, 220.0f,  0.130899698f },
    {  32.0f, -195.0f, 220.0f,  0.0f },
    {  32.0f, -195.0f, 250.0f, -0.52359998f },
    {  64.0f, -200.0f, 280.0f,  0.0f },
    {  64.0f, -200.0f, 280.0f,  0.0f },
    {  66.0f, -195.0f, 279.0f,  0.0f },
    { 150.0f, -150.0f, 268.0f,  0.52359998f },
    { 175.0f, -210.0f, 257.0f,  0.0f },
    { 173.0f, -195.0f, 246.0f,  0.0f },
    { 173.0f, -195.0f, 246.0f,  0.0f },
    { 110.0f, -210.0f, 257.0f,  0.52359998f },
    {  70.0f, -150.0f, 268.0f,  0.0f },
    {  66.0f, -195.0f, 279.0f,  0.0f },
    {  66.0f, -195.0f, 279.0f,  0.0f },
    {   0.0f, -150.0f, 272.0f,  0.52359998f },
    { -30.0f, -210.0f, 270.0f,  0.0f },
    { -39.0f, -195.0f, 268.0f,  0.0f },
    { -39.0f, -195.0f, 268.0f,  0.0f },
    {   0.0f, -210.0f, 270.0f,  0.52359998f },
    {  50.0f, -150.0f, 275.0f,  0.0f },
    {  66.0f, -195.0f, 279.0f,  0.0f },
};

// 0x005c2c18..0x005c2d97: B007 curve 1 (mutable .data; overwritten at [0] and [4] during flight)
static float s_B007Curve1_005c2c18[24][4] = {
    {   0.0f,  -10.0f, 280.0f,  0.0f },
    { -28.0f,  -10.0f, 275.0f, -0.52359998f },
    { -32.0f,  -20.0f, 270.0f,  0.0f },
    { -32.0f,  -20.0f, 230.0f,  0.130899698f },
    { -32.0f,  -20.0f, 230.0f,  0.0f },
    { -32.0f,  -20.0f, 250.0f, -0.52359998f },
    {   0.0f,  -10.0f, 275.0f,  0.0f },
    {   0.0f,  -10.0f, 280.0f,  0.0f },
    {  66.0f, -195.0f, 279.0f,  0.0f },
    { 150.0f, -150.0f, 268.0f,  0.52359998f },
    { 175.0f, -210.0f, 257.0f,  0.0f },
    { 173.0f, -195.0f, 246.0f,  0.0f },
    { 173.0f, -195.0f, 246.0f,  0.0f },
    { 110.0f, -210.0f, 257.0f,  0.52359998f },
    {  70.0f, -150.0f, 268.0f,  0.0f },
    {  66.0f, -195.0f, 279.0f,  0.0f },
    {  66.0f, -195.0f, 279.0f,  0.0f },
    {   0.0f, -150.0f, 272.0f,  0.52359998f },
    { -30.0f, -210.0f, 270.0f,  0.0f },
    { -39.0f, -195.0f, 268.0f,  0.0f },
    { -39.0f, -195.0f, 268.0f,  0.0f },
    {   0.0f, -210.0f, 270.0f,  0.52359998f },
    {  50.0f, -150.0f, 275.0f,  0.0f },
    {  66.0f, -195.0f, 279.0f,  0.0f },
};

// 0x005c2da0..0x005c2ddf
static const float kB007SubCurve0_005c2da0[4][4] = {
    { 32.0f, -195.0f, 220.0f,  0.130899698f },
    { 32.0f, -197.0f, 220.0f, -0.130899698f },
    { 32.0f, -195.0f, 220.0f,  0.130899698f },
    { 32.0f, -193.0f, 220.0f,  0.0f },
};

// 0x005c2de0..0x005c2e1f
static const float kB007SubCurve1_005c2de0[4][4] = {
    { -32.0f, -20.0f, 230.0f,  0.130899698f },
    { -32.0f, -20.0f, 230.0f, -0.130899698f },
    { -32.0f, -20.0f, 230.0f,  0.130899698f },
    { -32.0f, -20.0f, 230.0f,  0.0f },
};

// 0x005c2e28..0x005c2e47: B007 armor bone -> texture index table
static const int8_t kB007ArmorTexMap_005c2e28[32] = {
    -1, -1, -1, -1,  4,  5,  6,  7,  8,  9, 10, 11, 12, 13, -1, -1,
    -1, -1, -1, -1, -1, -1, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23,
};

// 0x005c2e43, 0x005c2e44 (bytes 27 & 28 of kBossArmorTexMap_005c2e28)
static const int8_t kB007ArmorTex27_005c2e43 = 0x13;
static const int8_t kB007ArmorTex28_005c2e44 = 0x14;

// 0x005c2e48..0x005c2eaf: 26 (part_idx, hp_threshold) pairs for B007 armor break sequence
struct CLB007ArmorBreakPair_005c2e48 { uint16_t part_idx; uint16_t threshold; };
static const CLB007ArmorBreakPair_005c2e48 kB007ArmorBreakPairs_005c2e48[26] = {
    {  4U,   50U }, { 10U,    5U }, {  5U,   10U }, {  6U,    2U },
    { 12U,    5U }, { 11U,   10U }, {  9U,   10U }, {  7U,    2U },
    { 24U,    5U }, { 13U,   10U }, {  8U,    2U }, {  3U,    1U },
    { 14U,   10U }, { 15U,    0U }, { 16U,    0U }, { 17U,    0U },
    { 22U,   10U }, { 23U,   15U }, { 18U,   10U }, { 19U,    0U },
    { 20U,    0U }, { 21U,    0U }, { 25U,   10U }, { 26U,   15U },
    { 27U, 2000U }, { 28U,  100U },
};

// 0x00591f50..0x0059200f: B007 hit sphere table (copied to 0x00680a88 on init)
static const uint32_t kB007HitSpheres_00591f50[48] = {
    0x42200000U, 0xc1a00000U, 0x00000000U, 0x497423f0U, 0x00000000U, 0xc25c0000U, 0x00000000U, 0x00000002U,
    0x42500000U, 0xc25c0000U, 0x00000000U, 0x497423f0U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000002U,
    0x42200000U, 0xc1a00000U, 0x00000000U, 0x497423f0U, 0x00000000U, 0x41a00000U, 0x00000000U, 0x00000002U,
    0x41e00000U, 0xc1700000U, 0x00000000U, 0x497423f0U, 0x00000000U, 0x420c0000U, 0x00000000U, 0x00000002U,
    0x41a00000U, 0x00000000U, 0x41f00000U, 0x497423f0U, 0x00000000U, 0x420c0000U, 0x00000000U, 0x00000002U,
    0x41700000U, 0x00000000U, 0x420c0000U, 0x497423f0U, 0x00000000U, 0x42820000U, 0x00000000U, 0x00000002U,
};
// 0x00680a88..0x00680b47: B007 runtime hit sphere buffer
static uint32_t s_B007HitSpheres_00680a88[48] = {};

// 0x005c2e48..0x005c2eaf: 26 armor part indices for death burst break sequence
static const uint16_t kB007ArmorBreakParts_005c2e48[26] = {
    0x0004U, 0x000aU, 0x0005U, 0x0006U, 0x000cU, 0x000bU, 0x0009U, 0x0007U,
    0x0018U, 0x000dU, 0x0008U, 0x0003U, 0x000eU, 0x000fU, 0x0010U, 0x0011U,
    0x0016U, 0x0017U, 0x0012U, 0x0013U, 0x0014U, 0x0015U, 0x0019U, 0x001aU,
    0x001bU, 0x001cU,
};

// 0x005c2eb0..0x005c2ebb
static const uint8_t kB007BoneInit_005c2eb0[12] = {
    0x00U, 0x0cU, 0x03U, 0x0cU, 0x12U, 0x07U, 0x12U, 0x18U, 0x06U, 0x18U, 0x1aU, 0x00U,
};

// 0x005c3438..0x005c343f
static const uint16_t kB014PhaseTimer_005c3438[4] = {
    0x0000U, 0x021cU, 0x021cU, 0x0168U,
};

// 0x005c348c..0x005c349b
typedef void (CL_CDECL* CLB014PhaseFn)(void*);
static const CLB014PhaseFn kB014PhaseInit_005c348c[4] = {
    &CL_Unk004488b0,
    &CL_Enemy_VA_00448970,
    &CL_Enemy_VA_00448970,
    &CL_Enemy_TickStunAnim,
};

// --- Static helpers ----------------------------------------------------------

// 0x00444b60 (STATIC_HELPER)
static void CL_CDECL cl_boss_init_bob_params_00444b60(uint8_t* work) {
  wr_u32(work, 0x44U, 0x3fc90fdbU);
  wr_u32(work, 0x48U, 0x3bab92a6U);
  wr_u32(work, 0x50U, 0x41a00000U);
  wr_u32(work, 0x54U, 0x3fc90fdbU);
  wr_u32(work, 0x58U, 0x3c916696U);
  wr_u32(work, 0x60U, 0x41700000U);
}

// 0x00447560 (STATIC_HELPER)
static void CL_CDECL cl_boss_insert_slot3_00447560(uint8_t* actor) {
  float vec[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
  void* obj = cl_ptr32_decode<void>(rd_u32(actor, 0x1ed4U));
  if (obj != nullptr) {
    (void)CL_Slot4x1c_TryInsert(obj, 3, vec, 0.0f, 1U, -1);
  }
}

// 0x00447b40 (STATIC_HELPER)
static uint32_t CL_CDECL cl_boss_check_squad_target_00447b40(uint8_t* actor) {
  if ((actor[0x1eceU] & 0x10U) != 0U) {
    return 1U;
  }
  const uint8_t* p0 = reinterpret_cast<const uint8_t*>(
      CL_GLOBAL_PTR(uint32_t, g_Player0Buf, 0x00ad9f28));
  const uint8_t* squad = cl_ptr32_decode<const uint8_t>(rd_u32(p0, 0x288U));
  if (squad == nullptr) {
    return 0U;
  }
  const uint8_t* ms = reinterpret_cast<const uint8_t*>(
      CL_GLOBAL_PTR(uint32_t, g_MenuSlotData, 0x00ad2a38));
  uint32_t rem = static_cast<uint32_t>(squad[0xacU]);
  if (ms[0x459U] != 1U || rem == 0U) {
    return 0U;
  }
  for (size_t off = 0x58U; rem != 0U && off < 0x98U; off += 4U) {
    const uint8_t* mem = cl_ptr32_decode<const uint8_t>(rd_u32(squad, off));
    if (mem == nullptr) {
      continue;
    }
    if (mem[0x1d7U] == 0U) {
      float diff[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
      CL_Vec4_SubProxy(
          diff,
          reinterpret_cast<const float*>(actor + 0x750U),
          reinterpret_cast<const float*>(mem + 0x750U));
      diff[1] = 0.0f;
      float yaw_diff;
      if (CL_Vec3_LengthProxy(diff) > 1.0f) {
        const float ang = CL_Vec3_Atan2XZ(diff) - rd_f32(actor, 0x744U);
        yaw_diff = wrap_pi_f32(ang);
      } else {
        yaw_diff = bits_to_f32(0x3fc90fdbU);
      }
      diff[0] = 0.0f;
      const float dist_z = CL_Vec3_LengthProxy(diff);
      if (CL_Math_Fabs(yaw_diff) < bits_to_f32(0x3fc90fdbU) &&
          dist_z > 16.0f &&
          dist_z < 48.0f) {
        return 1U;
      }
    }
    --rem;
  }
  return 0U;
}

// 0x004494f0 (STATIC_HELPER)
static void CL_CDECL cl_boss_set_spawners_force_kill_004494f0(uint8_t* actor) {
  for (size_t i = 0U; i < 2U; ++i) {
    uint8_t* sp = cl_ptr32_decode<uint8_t>(rd_u32(actor, 0x1ea8U + i * 4U));
    if (sp != nullptr) {
      wr_u32(sp, 0xa0U,
             cl_ptr32_encode(reinterpret_cast<const void*>(&CL_WaveSpawner_ClearForceKill)));
    }
  }
}

// 0x00449300 (deferred callback queued by 0x00448e10)
static void CL_CDECL cl_boss_deferred_sync_bone_rot_00449300(void* actor_ptr) {
  uint8_t* a = static_cast<uint8_t*>(actor_ptr);
  uint8_t* bone = cl_ptr32_decode<uint8_t>(rd_u32(a, 0x2f8U));
  if (bone != nullptr) {
    wr_u32(bone, 0x10U, rd_u32(a, 0x1eb8U));
    wr_u32(bone, 0x90cU, rd_u32(bone, 0x10U));
  }
}

// --- Exported Boss B007 / B008 / B014 Handlers (28) ---------------------------

// 0x004446f0
extern "C" void CL_CDECL CL_Enemy_VA_004446f0(void* actor) {
  uint8_t* a = static_cast<uint8_t*>(actor);
  const bool is_not_17 = (rd_u16(a, 0x1ceU) != 0x17U);
  float (* const curve_tbl)[4] = is_not_17 ? s_B007Curve1_005c2c18 : s_B007Curve0_005c2a98;
  if (a[0x1daU] > 0U) {
    CL_Boss_TickVibrateScript1(a);
    wr_u16(a, 0x1e2U, static_cast<uint16_t>(rd_u16(a, 0x1e2U) + 1U));
  }
  switch (a[0x1daU]) {
    case 0U:
      wr_f32(a, 0x750U, 0.0f);
      wr_f32(a, 0x754U, 0.0f);
      wr_f32(a, 0x758U, 0.0f);
      wr_f32(a, 0x75cU, 1.0f);
      (void)CL_Cpc_SetMotionClip(a, 0x224U);
      a[0x1df6U] = 1U;
      wr_u16(a, 0x1e08U, 0xffffU);
      wr_u16(a, 0x1e2U, 0U);
      a[0x1daU] = 1U;
      break;
    case 1U: {
      const uint8_t* bone2 = cl_ptr32_decode<const uint8_t>(rd_u32(a, 0x2e8U));
      if (bone2 != nullptr) {
        const float* mat = reinterpret_cast<const float*>(bone2 + 0xc0U);
        const float v0[4] = { -12.0f, 72.0f, -3.1f, 1.0f };
        const float v1[4] = { -10.0f, 77.0f, -3.4f, 1.0f };
        const float v2[4] = {  -8.0f, 80.0f, -1.8f, 1.0f };
        CL_Fx_Vec3TransformCoordMat(s_BossDustPos_00680a08[0], mat, v0);
        CL_Fx_Vec3TransformCoordMat(s_BossDustPos_00680a08[1], mat, v1);
        CL_Fx_Vec3TransformCoordMat(s_BossDustPos_00680a08[2], mat, v2);
      }
      const uint16_t frame = rd_u16(a, 0x6a8U);
      if (frame == 0x20eU) {
        CL_Fx_SpawnDustBurst00494020(s_BossDustPos_00680a08[0], 0x78);
      }
      if (frame == 0x222U) {
        CL_Fx_SpawnDustBurst00494020(s_BossDustPos_00680a08[1], 0x78);
      }
      if (frame == 0x22cU) {
        CL_Fx_SpawnDustBurst00494020(s_BossDustPos_00680a08[2], 0x78);
      }
      if (!is_not_17) {
        if (frame == 0x6eU) {
          CL_Sound_PlaySe(0x70a00, -1, -1, -1);
        }
        if (frame == 0x1feU) {
          CL_Sound_PlaySe(0x70600, -1, -1, -1);
        }
        if (frame == 0x280U) {
          CL_Sound_PlaySe(0x70000, -1, -1, -1);
        }
        if (frame == 0x3e8U) {
          CL_Sound_PlaySe(0x70a00, -1, -1, -1);
        }
      } else {
        if (frame == 0xc8U) {
          CL_Sound_PlaySe(0x70a00, -1, -1, -1);
        }
        if (frame == 0x104U) {
          CL_Sound_PlaySe(0x70000, -1, -1, -1);
        }
        if (frame == 0x221U) {
          CL_Sound_PlaySe(0x70800, -1, -1, -1);
        }
        if (frame == 0x2bcU) {
          CL_Sound_PlaySe(0x70800, -1, -1, -1);
        }
        if (frame == 0x37fU) {
          CL_Sound_PlaySe(0x70800, -1, -1, -1);
        }
      }
      const uint8_t* ms = reinterpret_cast<const uint8_t*>(
          CL_GLOBAL_PTR(uint32_t, g_MenuSlotData, 0x00ad2a38));
      if (ms[0x3950U] != ms[0x3951U] || a[0x716U] != 0U) {
        CL_NoOp_00405ba0();
        (void)CL_Cpc_SetMotionClip(a, 0U);
        a[0x1daU] = 2U;
      }
      break;
    }
    case 2U: {
      wr_f32(a, 0x750U, curve_tbl[7][0]);
      wr_f32(a, 0x754U, curve_tbl[7][1]);
      wr_f32(a, 0x758U, curve_tbl[7][2]);
      wr_f32(a, 0x75cU, 1.0f);
      CL_Vec4_Copy(a + 0x224U, a + 0x750U);
      const float y = rd_f32(a, 0x754U);
      a[0x188U] = 1U;
      wr_u32(a, 0x6b4U, 0U);
      a[0x6b2U] = 0U;
      wr_f32(a, 0x1ee4U, y);
      wr_f32(a, 0x1ed4U, y);
      wr_f32(a, 0x1ef0U, y);
      wr_u16(a, 0x1e08U, 0U);
      CL_Actor_SetState(a, 0U);
      wr_u16(a, 0x1f08U, static_cast<uint16_t>(kB007BoneInit_005c2eb0[0]));
      wr_u16(a, 0x1f0aU, static_cast<uint16_t>(kB007BoneInit_005c2eb0[3]));
      wr_u16(a, 0x1f0cU, static_cast<uint16_t>(kB007BoneInit_005c2eb0[6]));
      wr_u16(a, 0x1f0eU, static_cast<uint16_t>(kB007BoneInit_005c2eb0[9]));
      break;
    }
    default:
      break;
  }
}

// 0x00444b20
extern "C" void CL_CDECL CL_Enemy_VA_00444b20(void* actor) {
  uint8_t* a = static_cast<uint8_t*>(actor);
  uint8_t* work = a + 0x1e88U;
  a[0x1df6U] = 1U;
  wr_u32(work, 0x90U, 0U);
  wr_u16(work, 0x6cU, 0U);
  cl_boss_init_bob_params_00444b60(work);
  const float y = rd_f32(a, 0x754U);
  wr_f32(work, 0x5cU, y);
  wr_f32(work, 0x4cU, y);
}

// 0x00444b90
extern "C" void CL_CDECL CL_Enemy_VA_00444b90(void* actor) {
  uint8_t* a = static_cast<uint8_t*>(actor);
  uint8_t* work = a + 0x1e88U;
  wr_i16(a, 0x1ef4U, static_cast<int16_t>(rd_i16(a, 0x1ef4U) + 1));
  switch (a[0x1daU]) {
    case 0U:
      wr_f32(a, 0x754U, CL_Unk00444c40(work));
      if (rd_i16(work, 0x6cU) > 0x3c) {
        wr_i16(work, 0x6cU, 0);
        a[0x1daU] = 1U;
      }
      break;
    case 1U: {
      const float* p0_pos = reinterpret_cast<const float*>(
          reinterpret_cast<const uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_Player0Buf, 0x00ad9f28)) + 0x750U);
      const float target_yaw = CL_Actor_YawToPointClamped(a, p0_pos);
      (void)CL_Actor_StepYawSlow001(a, target_yaw);
      wr_f32(a, 0x754U, CL_Unk00444c40(work));
      if ((work[0x6cU] & 0xfU) == 0U) {
        CL_Enemy_SpawnPortalWaveFrom1ec8(a, 1);
      }
      if (rd_i16(work, 0x6cU) > 0x258) {
        a[0x1daU] = 2U;
      }
      break;
    }
    default:
      CL_Actor_SetState(a, 3U);
      break;
  }
}

// 0x00444ed0
extern "C" void CL_CDECL CL_Enemy_VA_00444ed0(void* actor) {
  uint8_t* a = static_cast<uint8_t*>(actor);
  a[0x1df6U] = 1U;
  wr_f32(a, 0x1eecU, 1.0f);
  wr_u16(a, 0x1ef4U, 0U);
}

// 0x00444ef0
extern "C" void CL_CDECL CL_Enemy_VA_00444ef0(void* actor) {
  uint8_t* a = static_cast<uint8_t*>(actor);
  uint8_t* work = a + 0x1e88U;
  const bool is_not_17 = (rd_u16(a, 0x1ceU) != 0x17U);
  float (* const curve_main)[4] = is_not_17 ? s_B007Curve1_005c2c18 : s_B007Curve0_005c2a98;
  const float (* const curve_sub)[4] = is_not_17 ? kB007SubCurve1_005c2de0 : kB007SubCurve0_005c2da0;

  wr_i16(work, 0x6cU, static_cast<int16_t>(rd_i16(work, 0x6cU) + 1));
  switch (a[0x1daU]) {
    case 0U: {
      if (rd_f32(work, 0x64U) > 0.0f) {
        const float t = rd_f32(work, 0x64U) - 0.01f;
        wr_f32(work, 0x64U, t);
        float out[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
        (void)CL_Unk00444680(t, out, curve_sub);
        wr_f32(a, 0x750U, out[0]);
        wr_f32(a, 0x754U, out[1]);
        wr_f32(a, 0x758U, out[2]);
        wr_f32(a, 0x75cU, 1.0f);
        wr_f32(a, 0x740U, clamp_pi_f32(out[3]));
      } else {
        wr_f32(a, 0x750U, curve_sub[0][0]);
        wr_f32(a, 0x754U, curve_sub[0][1]);
        wr_f32(a, 0x758U, curve_sub[0][2]);
        wr_f32(a, 0x75cU, 1.0f);
        wr_f32(a, 0x740U, curve_sub[0][3]);
        wr_f32(work, 0x64U, 0.0f);
        wr_u16(work, 0x6cU, 0U);
        curve_main[4][0] = rd_f32(a, 0x750U);
        curve_main[4][1] = rd_f32(a, 0x754U);
        curve_main[4][2] = rd_f32(a, 0x758U);
        curve_main[4][3] = rd_f32(a, 0x740U);
        a[0x1daU] = 1U;
        CL_Sound_PlaySe3DOpt(0x70000, reinterpret_cast<const float*>(a + 0x750U), 1U);
      }
      break;
    }
    case 1U: {
      if (rd_f32(work, 0x64U) < 1.0f) {
        const float t = rd_f32(work, 0x64U) + 0.01f;
        wr_f32(work, 0x64U, t);
        float out[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
        (void)CL_Unk00444680(t, out, &curve_main[4]);
        wr_f32(a, 0x750U, out[0]);
        wr_f32(a, 0x754U, out[1]);
        wr_f32(a, 0x758U, out[2]);
        wr_f32(a, 0x75cU, 1.0f);
        wr_f32(a, 0x740U, clamp_pi_f32(out[3]));
      } else {
        wr_f32(a, 0x750U, curve_main[7][0]);
        wr_f32(a, 0x754U, curve_main[7][1]);
        wr_f32(a, 0x758U, curve_main[7][2]);
        wr_f32(a, 0x75cU, 1.0f);
        wr_f32(a, 0x740U, curve_main[7][3]);
        wr_f32(work, 0x64U, 0.0f);
        wr_u16(work, 0x6cU, 0U);
        const float x = rd_f32(a, 0x750U);
        const float y = rd_f32(a, 0x754U);
        const float z = rd_f32(a, 0x758U);
        const float rx = rd_f32(a, 0x740U);
        wr_f32(work, 0x00U, x);
        wr_f32(work, 0x04U, y);
        wr_f32(work, 0x08U, z);
        wr_f32(work, 0x0cU, rx);
        wr_f32(work, 0x10U, x);
        wr_f32(work, 0x14U, y);
        wr_f32(work, 0x18U, z);
        wr_f32(work, 0x1cU, rx + 0.07f);
        wr_f32(work, 0x20U, x);
        wr_f32(work, 0x24U, y);
        wr_f32(work, 0x28U, z);
        wr_f32(work, 0x2cU, rx - 0.035f);
        wr_f32(work, 0x30U, x);
        wr_f32(work, 0x34U, y);
        wr_f32(work, 0x38U, z);
        wr_f32(work, 0x3cU, rx);
        a[0x1daU] = 2U;
      }
      break;
    }
    case 2U: {
      const float* p0_pos = reinterpret_cast<const float*>(
          reinterpret_cast<const uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_Player0Buf, 0x00ad9f28)) + 0x750U);
      const float target_yaw = CL_Actor_YawToPointClamped(a, p0_pos);
      (void)CL_Actor_StepYawSlow001(a, target_yaw);
      if (rd_f32(work, 0x64U) < 1.0f) {
        const float t = rd_f32(work, 0x64U) + 0.02f;
        wr_f32(work, 0x64U, t);
        float out[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
        (void)CL_Unk00444680(t, out, work);
        wr_f32(a, 0x750U, out[0]);
        wr_f32(a, 0x754U, out[1]);
        wr_f32(a, 0x758U, out[2]);
        wr_f32(a, 0x75cU, 1.0f);
        wr_f32(a, 0x740U, clamp_pi_f32(out[3]));
      } else {
        const int16_t cnt = static_cast<int16_t>(rd_i16(work, 0x6cU) + 1);
        wr_i16(work, 0x6cU, cnt);
        if (cnt > 0) {
          wr_i16(work, 0x6cU, 0);
          wr_f32(work, 0x64U, 0.0f);
          a[0x1daU] = 3U;
        }
      }
      break;
    }
    default:
      CL_Actor_SetState(a, 0U);
      break;
  }
}

// 0x004452a0
extern "C" void CL_CDECL CL_Enemy_VA_004452a0(void* actor) {
  uint8_t* a = static_cast<uint8_t*>(actor);
  uint8_t* work = a + 0x1e88U;
  switch (a[0x1daU]) {
    case 0U: {
      const float x = rd_f32(a, 0x750U);
      const float y = rd_f32(a, 0x754U);
      const float z = rd_f32(a, 0x758U);
      const float ry = rd_f32(a, 0x744U);
      wr_f32(work, 0x00U, x);
      wr_f32(work, 0x04U, y);
      wr_f32(work, 0x08U, z);
      wr_f32(work, 0x0cU, ry);
      wr_f32(work, 0x10U, x + 1.5f);
      wr_f32(work, 0x14U, y);
      wr_f32(work, 0x18U, z);
      wr_f32(work, 0x1cU, ry + 0.07f);
      wr_f32(work, 0x20U, x - 1.5f);
      wr_f32(work, 0x24U, y);
      wr_f32(work, 0x28U, z);
      wr_f32(work, 0x2cU, ry - 0.07f);
      wr_f32(work, 0x30U, x);
      wr_f32(work, 0x34U, y);
      wr_f32(work, 0x38U, z);
      wr_f32(work, 0x3cU, ry);
      if ((rd_u32(work, 0x70U) & 0x8000000U) == 0U) {
        a[0x1daU] = 1U;
        CL_Sound_PlaySe3DOpt(0x71b00, reinterpret_cast<const float*>(a + 0x750U), 0U);
      } else {
        a[0x1daU] = 3U;
        CL_Sound_PlaySe3DOpt(0x70600, reinterpret_cast<const float*>(a + 0x750U), 0U);
      }
      wr_u16(work, 0x6cU, 0U);
      break;
    }
    case 1U:
    case 2U: {
      if (rd_f32(work, 0x64U) < 1.0f) {
        const float t = rd_f32(work, 0x64U) + 0.05f;
        wr_f32(work, 0x64U, t);
        float out[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
        (void)CL_Unk00444680(t, out, work);
        wr_f32(a, 0x750U, out[0]);
        wr_f32(a, 0x754U, out[1]);
        wr_f32(a, 0x758U, out[2]);
        wr_f32(a, 0x75cU, 1.0f);
        wr_f32(a, 0x744U, clamp_pi_f32(out[3]));
      } else {
        const int16_t cnt = static_cast<int16_t>(rd_i16(work, 0x6cU) + 1);
        wr_i16(work, 0x6cU, cnt);
        if (cnt > 0x3c) {
          const uint8_t next_st = static_cast<uint8_t>(a[0x1daU] + 1U);
          a[0x1daU] = next_st;
          wr_u16(work, 0x6cU, 0U);
          wr_f32(work, 0x64U, 0.0f);
          const int32_t se_id = (next_st == 3U) ? 0x70600 : 0x71b00;
          CL_Sound_PlaySe3DOpt(se_id, reinterpret_cast<const float*>(a + 0x750U), 0U);
        }
      }
      break;
    }
    case 3U: {
      if (rd_f32(work, 0x64U) < 1.0f) {
        const int16_t cnt = rd_i16(work, 0x6cU);
        const float dt = (cnt >= 6) ? 0.1f : ((cnt >= 3) ? 0.2f : 0.25f);
        const float t = rd_f32(work, 0x64U) + dt;
        wr_f32(work, 0x64U, t);
        float out[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
        (void)CL_Unk00444680(t, out, work);
        wr_f32(a, 0x750U, out[0]);
        wr_f32(a, 0x754U, out[1]);
        wr_f32(a, 0x758U, out[2]);
        wr_f32(a, 0x75cU, 1.0f);
        wr_f32(a, 0x744U, clamp_pi_f32(out[3]));
      } else {
        wr_f32(work, 0x64U, 0.0f);
        const int16_t cnt = static_cast<int16_t>(rd_i16(work, 0x6cU) + 1);
        wr_i16(work, 0x6cU, cnt);
        if (cnt > 7) {
          wr_u32(a, 0x750U, rd_u32(work, 0x00U));
          wr_u32(a, 0x754U, rd_u32(work, 0x04U));
          wr_u32(a, 0x758U, rd_u32(work, 0x08U));
          wr_f32(a, 0x75cU, 1.0f);
          wr_u32(a, 0x744U, rd_u32(work, 0x0cU));
          wr_u16(work, 0x6cU, 0U);
          a[0x1daU] = 5U;
        }
      }
      break;
    }
    case 4U: {
      const int16_t cnt = static_cast<int16_t>(rd_i16(work, 0x6cU) + 1);
      wr_i16(work, 0x6cU, cnt);
      if (cnt > 0x1e) {
        a[0x1daU] = 5U;
      }
      break;
    }
    default:
      CL_Actor_SetState(a, 2U);
      break;
  }
}

// 0x00445620
extern "C" void CL_CDECL CL_Enemy_VA_00445620(void* actor) {
  uint8_t* a = static_cast<uint8_t*>(actor);
  a[0x1df6U] = 1U;
  wr_u32(a, 0x1eecU, 0U);
  wr_u16(a, 0x1ef4U, 0U);
}

// 0x00445640
extern "C" void CL_CDECL CL_Enemy_VA_00445640(void* actor) {
  uint8_t* a = static_cast<uint8_t*>(actor);
  uint8_t* work = a + 0x1e88U;
  const bool is_not_17 = (rd_u16(a, 0x1ceU) != 0x17U);
  float (* const curve_main)[4] = is_not_17 ? s_B007Curve1_005c2c18 : s_B007Curve0_005c2a98;
  const float (* const curve_sub)[4] = is_not_17 ? kB007SubCurve1_005c2de0 : kB007SubCurve0_005c2da0;

  a[0x1df6U] = 1U;
  const int16_t bx = static_cast<int16_t>(rd_i16(work, 0x6cU) + 1);
  wr_i16(work, 0x6cU, bx);

  switch (a[0x1daU]) {
    case 0U: {
      const uint32_t turned = CL_Actor_StepYawSlow001(a, bits_to_f32(0xbe32b8c2U));
      const uint32_t ready = CL_Unk00445af0(a, work);
      if (turned != 0U && ready != 0U) {
        a[0x1daU] = 1U;
        wr_f32(work, 0x64U, 0.0f);
        curve_main[0][0] = rd_f32(a, 0x750U);
        curve_main[0][1] = rd_f32(a, 0x754U);
        curve_main[0][2] = rd_f32(a, 0x758U);
        curve_main[0][3] = rd_f32(a, 0x740U);
        CL_Sound_PlaySe3DOpt(0x70000, reinterpret_cast<const float*>(a + 0x750U), 1U);
      }
      break;
    }
    case 1U: {
      if (rd_f32(work, 0x64U) < 1.0f) {
        const float t = rd_f32(work, 0x64U) + 0.04f;
        wr_f32(work, 0x64U, t);
        float out[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
        (void)CL_Unk00444680(t, out, curve_main);
        wr_f32(a, 0x750U, out[0]);
        wr_f32(a, 0x754U, out[1]);
        wr_f32(a, 0x758U, out[2]);
        wr_f32(a, 0x75cU, 1.0f);
        wr_f32(a, 0x740U, clamp_pi_f32(out[3]));
      } else {
        const float pos_pair[2][4] = {
            {  40.0f, -165.0f, 200.0f, 1.0f },
            { -16.0f,    0.0f, 200.0f, 1.0f },
        };
        const float* sel = is_not_17 ? pos_pair[1] : pos_pair[0];
        wr_f32(a, 0x750U, sel[0]);
        wr_f32(a, 0x754U, sel[1]);
        wr_f32(a, 0x758U, sel[2]);
        wr_f32(a, 0x75cU, sel[3]);
        if ((rd_u32(work, 0x70U) & 0x8000000U) == 0U) {
          CL_Fx_SpawnShockwaveFan5Boss(reinterpret_cast<const uint32_t*>(a), 2.0f);
          CL_Camera_AddShake(0, sel, 20.0f, bits_to_f32(0x3e2aaaabU), 4.0f, 0x32, 400.0f);
        } else {
          CL_Fx_SpawnShockwaveFan5Boss(reinterpret_cast<const uint32_t*>(a), 3.0f);
          CL_Camera_AddShake(0, sel, 20.0f, bits_to_f32(0x3da3d70aU), bits_to_f32(0x3f99999aU), 0x2d, 400.0f);
        }
        wr_f32(a, 0x750U, curve_main[3][0]);
        wr_f32(a, 0x754U, curve_main[3][1]);
        wr_f32(a, 0x758U, curve_main[3][2]);
        wr_f32(a, 0x75cU, 1.0f);
        wr_f32(a, 0x740U, curve_main[3][3]);
        wr_f32(work, 0x64U, 0.0f);
        wr_u16(work, 0x6cU, 0U);
        a[0x1daU] = 2U;
        const int16_t cnt = static_cast<int16_t>(rd_i16(work, 0x6eU) + 1);
        wr_i16(work, 0x6eU, cnt);
        if (cnt == 2) {
          const uint32_t flags = rd_u32(work, 0x70U);
          if ((flags & 0x8000000U) == 0U) {
            CL_Cpc_SetSlotBoneTex(a, 0x1b, static_cast<int32_t>(kB007ArmorTex27_005c2e43));
            wr_u32(work, 0x70U, flags | 0x8000000U);
          }
        } else if (cnt == 4) {
          const uint32_t flags = rd_u32(work, 0x70U);
          if ((flags & 0x10000000U) == 0U) {
            CL_Cpc_SetSlotBoneTex(a, 0x1c, static_cast<int32_t>(kB007ArmorTex28_005c2e44));
            wr_u32(work, 0x70U, flags | 0x10000000U);
          }
        }
        CL_Sound_PlaySe3DOpt(0x70500, reinterpret_cast<const float*>(a + 0x750U), 1U);
      }
      break;
    }
    case 2U: {
      if (rd_f32(work, 0x64U) < 1.0f) {
        const float t = rd_f32(work, 0x64U) + 0.1f;
        wr_f32(work, 0x64U, t);
        float out[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
        (void)CL_Unk00444680(t, out, curve_sub);
        wr_f32(a, 0x750U, out[0]);
        wr_f32(a, 0x754U, out[1]);
        wr_f32(a, 0x758U, out[2]);
        wr_f32(a, 0x75cU, 1.0f);
        wr_f32(a, 0x740U, clamp_pi_f32(out[3]));
      } else {
        wr_f32(a, 0x750U, curve_sub[3][0]);
        wr_f32(a, 0x754U, curve_sub[3][1]);
        wr_f32(a, 0x758U, curve_sub[3][2]);
        wr_f32(a, 0x75cU, 1.0f);
        wr_f32(a, 0x740U, curve_sub[3][3]);
        wr_f32(work, 0x64U, 0.0f);
        wr_u16(work, 0x6cU, 0U);
        (void)CL_Pad_SetVibration(0x1e, 0x3c, 0xff, -2, 0);
        a[0x1daU] = 3U;
      }
      break;
    }
    case 3U:
      if (bx > 0xf0) {
        a[0x1daU] = 4U;
      }
      break;
    case 5U:
      if (bx > 0xf0) {
        CL_Actor_SetState(a, 1U);
      }
      break;
    case 4U:
    default:
      if ((work[0x74U] & 8U) != 0U) {
        a[0x1df9U] = 7U;
        CL_Actor_SetState(a, 0x10U);
      } else {
        a[0x1daU] = 5U;
      }
      break;
  }
}

// 0x00445b70
extern "C" void CL_CDECL CL_Enemy_VA_00445b70(void* actor) {
  uint8_t* a = static_cast<uint8_t*>(actor);
  const uint8_t* bone4 = cl_ptr32_decode<const uint8_t>(rd_u32(a, 0x2f0U));
  float pos[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
  if (bone4 != nullptr) {
    std::memcpy(pos, bone4 + 0xf0U, sizeof(pos));
  }
  switch (a[0x1daU]) {
    case 0U: {
      wr_i16(a, 0x1dcU, 0x3c);
      wr_i16(a, 0x1deU, 8);
      const uint32_t p0_h = rd_u32(
          reinterpret_cast<const uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_Player0Buf, 0x00ad9f28)), 0U);
      const float dir[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
      (void)CL_Proj_SpawnHomingLaser(a, pos, dir, p0_h, 2, 0x3cU, 1U);
      if (bone4 != nullptr) {
        CL_TempMat_Load(bone4 + 0xc0U);
      }
      float distort_pos[4] = { 0.0f, 0.0f, -15.0f, 1.0f };
      CL_TempMat_TransformVec4W(distort_pos, distort_pos);
      (void)CL_FxTask_SpawnShockwaveDistort(
          reinterpret_cast<const uint32_t*>(a),
          distort_pos,
          2.0f,
          0U,
          0U,
          static_cast<uint32_t>(static_cast<int32_t>(rd_i16(a, 0x1dcU))));
      CL_Sound_PlaySe3DOpt(0x70200, pos, 1U);
      a[0x1daU] = 2U;
      break;
    }
    case 1U:
      break;
    case 2U: {
      const int16_t t = static_cast<int16_t>(rd_i16(a, 0x1dcU) - 1);
      wr_i16(a, 0x1dcU, t);
      if (t <= 0) {
        a[0x1daU] = 3U;
        CL_Sound_PlaySe3DOpt(0x70300, pos, 1U);
      }
      break;
    }
    case 3U: {
      const int16_t rem = static_cast<int16_t>(rd_i16(a, 0x1deU) - 1);
      wr_i16(a, 0x1deU, rem);
      if (rem <= 0) {
        a[0x1daU] = 4U;
        wr_u16(a, 0x1ef4U, 0U);
      } else {
        wr_i16(a, 0x1dcU, 0x14);
        const uint32_t p0_h = rd_u32(
            reinterpret_cast<const uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_Player0Buf, 0x00ad9f28)), 0U);
        const float dir[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
        (void)CL_Proj_SpawnHomingLaser(a, pos, dir, p0_h, 2, 0x14U, 0U);
        if (bone4 != nullptr) {
          CL_TempMat_Load(bone4 + 0xc0U);
        }
        float distort_pos[4] = { 0.0f, 0.0f, -15.0f, 1.0f };
        CL_TempMat_TransformVec4W(distort_pos, distort_pos);
        const int32_t dur = static_cast<int32_t>(rd_i16(a, 0x1dcU)) / 2;
        (void)CL_FxTask_SpawnShockwaveDistort(
            reinterpret_cast<const uint32_t*>(a),
            distort_pos,
            1.5f,
            0U,
            0U,
            static_cast<uint32_t>(dur));
        CL_Sound_PlaySe3DOpt(0x70200, pos, 1U);
        a[0x1daU] = 2U;
      }
      break;
    }
    case 4U: {
      const int16_t w = static_cast<int16_t>(rd_i16(a, 0x1ef4U) + 1);
      wr_i16(a, 0x1ef4U, w);
      if (w > 0x1a4) {
        a[0x1daU] = 5U;
      }
      break;
    }
    case 5U:
      CL_Actor_SetState(a, 1U);
      break;
    default:
      break;
  }
}

// 0x00445dd0
extern "C" void CL_CDECL CL_Enemy_VA_00445dd0(void* actor) {
  uint8_t* a = static_cast<uint8_t*>(actor);
  uint8_t* work = a + 0x1e88U;
  a[0x1df6U] = 1U;
  const uint32_t cnt = rd_u32(work, 0x90U) + 1U;
  wr_u32(work, 0x90U, cnt);
  const float jitter = ((cnt & 4U) != 0U) ? 1.0f : -1.0f;
  float* pos = reinterpret_cast<float*>(a + 0x750U);
  CL_Fx_RandJitterPos(pos, pos, jitter);
  wr_f32(a, 0x754U, CL_Unk00444c40(work));

  const float* p0_pos = reinterpret_cast<const float*>(
      reinterpret_cast<const uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_Player0Buf, 0x00ad9f28)) + 0x750U);
  float diff[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
  CL_Vec4_SubProxy(diff, pos, p0_pos);
  diff[1] = 0.0f;
  if (CL_Vec3_LengthProxy(diff) > 10.0f) {
    wr_f32(a, 0x744U, clamp_pi_f32(CL_Vec3_Atan2XZ(diff)));
  }

  CL_Enemy_SpawnPortalWaveFrom1ec8(a, 1);

  float mat[16];
  CL_Mat4_Identity(mat);
  const float base_pos[4] = {
      rd_f32(a, 0x750U),
      rd_f32(a, 0x754U),
      rd_f32(a, 0x758U),
      1.0f,
  };
  const float off[4] = { 50.0f, -50.0f, 50.0f, 0.0f };
  CL_Vec4_Add(&mat[12], base_pos, off);
  CL_Unk00435170(4U, 0U, 0x80U, 0xffU, mat);
}

// 0x00445fa0
extern "C" void CL_CDECL CL_Enemy_VA_00445fa0(void* actor) {
  uint8_t* a = static_cast<uint8_t*>(actor);
  wr_u16(a, 0x1e08U, 0xffffU);
  if (a[0x1daU] > 0U) {
    CL_Boss_TickVibrateScript2(a);
    wr_u16(a, 0x1e2U, static_cast<uint16_t>(rd_u16(a, 0x1e2U) + 1U));
  }
  switch (a[0x1daU]) {
    case 0U:
      CL_NoOp_00405ba0();
      a[0x1daU] = static_cast<uint8_t>(a[0x1daU] + 1U);
      wr_u16(a, 0x1e2U, 0U);
      break;
    case 1U: {
      const float p_pos[4] = { 64.0f, 0.0f, 112.0f, 1.0f };
      const float p_yaw = CL_Vec3_Atan2DeltaXZ(p_pos, reinterpret_cast<const float*>(a + 0x750U));
      const float p_rot[4] = { 0.0f, p_yaw, 0.0f, 0.0f };
      uint8_t* p0 = reinterpret_cast<uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_Player0Buf, 0x00ad9f28));
      CL_Player_SpawnAt(p0, p_pos, p_rot);
      CL_StageCutscene_Start(3U, 0, 0x21U);
      CL_Squad_Recall(p0, 0U);
      uint8_t* ms = reinterpret_cast<uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_MenuSlotData, 0x00ad2a38));
      ms[0x459U] = 0U;
      CL_Fx_CreateSoulCrest(p0);
      CL_Fx_SpawnAuraSmokeTask00490330(a, 0xf0U);
      (void)CL_Cpc_SetMotionClip(a, 0x226U);
      const float boss_pos[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
      const float boss_rot[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
      CL_Player_SpawnAt(a, boss_pos, boss_rot);
      wr_f32(a, 0x750U, 0.0f);
      wr_f32(a, 0x754U, 0.0f);
      wr_f32(a, 0x758U, 0.0f);
      wr_f32(a, 0x75cU, 1.0f);
      CL_Vec4_Copy(a + 0x224U, a + 0x750U);
      a[0x1daU] = static_cast<uint8_t>(a[0x1daU] + 1U);
    }
    /* fallthrough */
    case 2U: {
      const uint16_t frame = rd_u16(a, 0x6a8U);
      if (frame == 1U) {
        CL_Sound_PlaySe(0x70100, -1, -1, -1);
      }
      if (rd_u16(a, 0x1ceU) == 0x17U) {
        if (frame == 0x1a4U) {
          CL_Sound_PlaySe(0x70600, -1, -1, -1);
        }
        if (frame == 0x1eaU) {
          CL_Sound_PlaySe(0x70900, -1, -1, -1);
        }
      }
      if (a[0x716U] == 0U) {
        break;
      }
      a[0x1daU] = static_cast<uint8_t>(a[0x1daU] + 1U);
    }
    /* fallthrough */
    default:
      a[0x1e10U] = 2U;
      CL_Enemy_FreeAndDrop(a);
      break;
  }
}

// 0x00446240
extern "C" void CL_CDECL CL_Enemy_VA_00446240(void* actor) {
  uint8_t* a = static_cast<uint8_t*>(actor);
  wr_u16(a, 0x1e08U, 0xffffU);
  a[0x1df6U] = 1U;
  uint8_t* ms = reinterpret_cast<uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_MenuSlotData, 0x00ad2a38));
  CL_Actor_ResetMotionFields(ms + 0x420U);

  uint8_t* sp1 = cl_ptr32_decode<uint8_t>(rd_u32(a, 0x1ec8U));
  if (sp1 != nullptr) {
    wr_u32(sp1, 0xa0U,
           cl_ptr32_encode(reinterpret_cast<const void*>(&CL_WaveSpawner_ClearForceKill)));
  }
  uint8_t* sp2 = cl_ptr32_decode<uint8_t>(rd_u32(a, 0x288U));
  if (sp2 != nullptr) {
    wr_u32(sp2, 0xa0U,
           cl_ptr32_encode(reinterpret_cast<const void*>(&CL_WaveSpawner_ClearForceKill)));
  }

  CL_Player_ZeroVel(a);
  a[0x1e48U] = 1U;
  wr_u32(a, 0x1ef8U, 0xffffffffU);

  for (int32_t pass = 0; pass < 4; ++pass) {
    for (size_t i = 0U; i < 26U; ++i) {
      (void)CL_Boss_BreakArmorPart004462f0(
          a, static_cast<int32_t>(kB007ArmorBreakParts_005c2e48[i]));
    }
  }

  uint8_t* pool = CL_GLOBAL_PTR(uint8_t, g_BossArmorDebris_0067fe40, 0x0067fe40);
  for (size_t i = 0U; i < 26U; ++i) {
    uint8_t* ent = pool + i * 0x74U;
    if (rd_u16(ent, 0x70U) != 0U && static_cast<int8_t>(ent[0x73U]) > 0) {
      ent[0x73U] = static_cast<uint8_t>((26U - i) << 2U);
    }
  }
}

// 0x00435150 (STATIC_HELPER: clear B007 debris draw list 0x0067da18 / 0x0067da20)
static void cl_b007_clear_debris_draw_00435150(void) {
  CL_GLOBAL_VAR(int32_t, g_Unk0067da18, 0x0067da18) = 0;
  uint8_t* tbl = CL_GLOBAL_PTR(uint8_t, g_Unk0067da20, 0x0067da20);
  for (size_t off = 0U; off < 0xa00U; off += 0x50U) {  // 0x67da20..0x67e420 (32 entries)
    wr_u32(tbl, off, 0xffffffffU);
  }
}

// 0x00446790 (STATIC_HELPER: init B007 actor+0x1e88 work & debris pool 0x0067fe40)
static void cl_b007_init_work_00446790(uint8_t* a) {
  uint8_t* work = a + 0x1e88U;
  std::memset(work, 0, 0x25U * 4U);  // 0x00446796: rep stosd 0x25 dwords
  cl_boss_init_bob_params_00444b60(work);
  wr_u32(work, 0x64U, 0U);
  wr_u16(work, 0x6cU, 0U);
  wr_u16(work, 0x6eU, 0U);
  wr_u32(work, 0x70U, 0U);
  wr_u32(work, 0x74U, 0U);
  uint8_t* pool = CL_GLOBAL_PTR(uint8_t, g_BossArmorDebris_0067fe40, 0x0067fe40);
  for (size_t i = 0U; i < 26U; ++i) {  // 0x004467c3..0x004467d9: 0x67feb0..0x680a78 stride 0x74
    uint8_t* ent = pool + i * 0x74U;
    ent[0x72U] = 0xffU;
    wr_u16(ent, 0x70U, 0U);
  }
  for (size_t k = 0U; k < 4U; ++k) {  // 0x004467db..0x00446821
    wr_u16(work, 0x78U + k * 2U, 0U);
    wr_u16(work, 0x80U + k * 2U, 0xffU);
    wr_u16(work, 0x88U + k * 2U, 0U);
  }
  wr_u32(work, 0x90U, 0U);
}

// 0x00446840 (STATIC_HELPER: tick B007 armor debris entries in 0x0067fe40)
static void cl_b007_tick_debris_00446840(uint8_t* a) {
  uint8_t* pool = CL_GLOBAL_PTR(uint8_t, g_BossArmorDebris_0067fe40, 0x0067fe40);
  for (size_t i = 0U; i < 26U; ++i) {  // 0x0044684f..0x00446996
    uint8_t* ent = pool + i * 0x74U;
    if (rd_u16(ent, 0x70U) == 0U) {
      continue;
    }
    int8_t delay = static_cast<int8_t>(ent[0x73U]);
    const int8_t bone_id = static_cast<int8_t>(ent[0x72U]);
    if (delay > 0) {  // 0x00446866: jle 0x4468af
      --delay;
      ent[0x73U] = static_cast<uint8_t>(delay);
      if (delay > 0) {  // 0x0044686f: jg 0x446988
        continue;
      }
      uint8_t* bone = cl_ptr32_decode<uint8_t>(
          rd_u32(a, 0x2e4U + static_cast<size_t>(static_cast<int32_t>(bone_id)) * 4U));
      if (bone != nullptr) {
        wr_u32(bone, 0x6e0U, 0U);
        wr_u32(bone, 0x6e4U, 0U);
        wr_u32(bone, 0x6e8U, 0U);
        wr_u32(bone, 0x6ecU, 0U);
      }
    }
    const uint16_t t = static_cast<uint16_t>(rd_u16(ent, 0x70U) - 1U);
    wr_u16(ent, 0x70U, t);
    if (t == 0U) {  // 0x004468c0: jbe 0x4469a4 (returns immediately)
      CL_Enemy_PlayExplosionSeAndFx004464e0(reinterpret_cast<const float*>(ent + 0x30U), 15.0f);
      ent[0x72U] = 0xffU;
      wr_u16(ent, 0x70U, 0U);
      return;
    }
    if (t > 0x20U && (t & 7U) == 0U) {  // 0x004468c6..0x004468f2
      const float scale = ((t & 8U) != 0U) ? 30.0f : 13.0f;
      CL_Enemy_PlayExplosionSeAndFx004464e0(reinterpret_cast<const float*>(ent + 0x30U), scale);
    }
    const int8_t b2 = static_cast<int8_t>(ent[0x72U]);
    if (b2 >= 0) {  // 0x004468f9: jl 0x446988
      const uint8_t* bone = cl_ptr32_decode<const uint8_t>(
          rd_u32(a, 0x2e4U + static_cast<size_t>(static_cast<int32_t>(b2)) * 4U));
      if (bone != nullptr) {
        CL_Mat4_Copy(ent + 0x00U, bone + 0xc0U);
      }
      const int32_t tex = static_cast<int32_t>(kB007ArmorTexMap_005c2e28[b2]);
      if (tex < 0) {  // 0x0044692c: jl 0x4469d5 (returns immediately)
        return;
      }
      CL_Vec4_Add(reinterpret_cast<float*>(ent + 0x40U),
                  reinterpret_cast<const float*>(ent + 0x40U),
                  reinterpret_cast<const float*>(ent + 0x50U));
      wr_f32(ent, 0x50U, rd_f32(ent, 0x60U) * rd_f32(ent, 0x50U));
      wr_f32(ent, 0x58U, rd_f32(ent, 0x68U) * rd_f32(ent, 0x58U));
      wr_f32(ent, 0x54U, rd_f32(ent, 0x64U) + rd_f32(ent, 0x54U));
      CL_Vec4_Add(reinterpret_cast<float*>(ent + 0x30U),
                  reinterpret_cast<const float*>(ent + 0x30U),
                  reinterpret_cast<const float*>(ent + 0x40U));
      CL_Unk00435170(static_cast<uint32_t>(tex), 0U,
                     static_cast<uint32_t>(rd_u16(ent, 0x70U)) << 1U, 0xffU, ent + 0x00U);
    }
  }
}

// 0x00446510 (B007 main tick / init, desc+0x50 for slots 0x17 & 0x1e)
// Disassembly: 0x00446510..0x00446789
extern "C" void CL_CDECL CL_Enemy_VA_00446510(void* actor) {
  uint8_t* a = static_cast<uint8_t*>(actor);
  const uint8_t d8 = a[0x1d8U];
  if (d8 == 0U) {  // 0x0044668e
    a[0x1e13U] = 0U;
    a[0x194U] = 0U;
    std::memcpy(s_B007HitSpheres_00680a88, kB007HitSpheres_00591f50,
                sizeof(s_B007HitSpheres_00680a88));  // 0x0044668e..0x004466aa
    a[0x1e21U] = 6U;
    wr_u32(a, 0x1e28U, cl_ptr32_encode(s_B007HitSpheres_00680a88));
    a[0x188U] = 0U;
    cl_b007_init_work_00446790(a);  // 0x004466c3
    uint8_t* sp = static_cast<uint8_t*>(CL_WaveSpawner_Alloc());  // 0x004466c8
    wr_u32(a, 0x1ec8U, cl_ptr32_encode(sp));
    if (sp != nullptr) {
      wr_u32(sp, 0xa0U, cl_ptr32_encode(reinterpret_cast<const void*>(&CL_WaveSpawner_CheckRelease)));
      sp[0xafU] = 2U;
      wr_u32(sp, 0xa4U, rd_u32(a, 0U));
    }
    for (size_t off = 0x1a4U; off <= 0x1b6U; off += 2U) {  // 0x004466fc..0x0044673b
      wr_u16(a, off, 0U);
    }
    a[0x18cU] = 7U;
    a[0x1e34U] = 3U;
    a[0x1e33U] = 3U;
    a[0x1e30U] = 0U;
    a[0x1e31U] = 0U;
    a[0x1e32U] = 0U;
    a[0x1df9U] = 0U;
    CL_Actor_SetState(a, 0x10U);  // 0x0044676f
    a[0x1d8U] = static_cast<uint8_t>(a[0x1d8U] + 1U);
    return;
  }
  if (d8 != 1U) {  // 0x0044652b: jne 0x446785
    return;
  }
  a[0x1df6U] = 1U;
  cl_b007_clear_debris_draw_00435150();  // 0x00446538
  CL_Enemy_TickCore_004779e0(a);         // 0x0044653e
  a[0x1e20U] = 0U;
  wr_u32(a, 0x220U, 0U);
  wr_u32(a, 0x21cU, 0U);
  wr_u32(a, 0x218U, 0U);
  wr_u32(a, 0x214U, 0U);
  a[0x1d3U] = 0U;
  if ((a[0x1efcU] & 8U) != 0U) {  // 0x00446570
    a[0x1e34U] = 0U;
    a[0x18cU] = static_cast<uint8_t>(a[0x18cU] & 0xf8U);
  }
  if ((rd_u32(a, 0x1efcU) & 0x20000U) != 0U) {  // 0x00446588
    a[0x18cU] = static_cast<uint8_t>(a[0x18cU] | 0x20U);
  }
  if ((rd_u32(a, 0x1efcU) & 0x200000U) != 0U) {  // 0x0044659b
    a[0x18cU] = static_cast<uint8_t>(a[0x18cU] | 0x10U);
  }
  // 0x004465ae..0x0044663c: 4-zone armor damage accumulation & part-break check
  for (size_t z = 0U; z < 4U; ++z) {
    const uint8_t start_idx = kB007BoneInit_005c2eb0[z * 3U + 0U];
    const uint8_t end_idx = kB007BoneInit_005c2eb0[z * 3U + 1U];
    const uint8_t hit_zone = kB007BoneInit_005c2eb0[z * 3U + 2U];
    const size_t idx_off = 0x1f08U + z * 2U;
    const size_t dmg_off = 0x1f00U + z * 2U;
    if (rd_i16(a, idx_off) < static_cast<int16_t>(end_idx)) {  // 0x004465be: jge 0x446624
      const uint16_t zone_dmg = rd_u16(a, 0x1a4U + static_cast<size_t>(hit_zone) * 2U);
      const int16_t acc = static_cast<int16_t>(rd_i16(a, dmg_off) + static_cast<int16_t>(zone_dmg));
      wr_i16(a, dmg_off, acc);
      const int16_t cur_idx = rd_i16(a, idx_off);
      const uint16_t thresh = kB007ArmorBreakPairs_005c2e48[cur_idx].threshold;
      if (static_cast<int32_t>(acc) > static_cast<int32_t>(thresh)) {  // 0x004465e9: jle 0x446616
        if (CL_Boss_BreakArmorPart004462f0(
                a, static_cast<int32_t>(kB007ArmorBreakPairs_005c2e48[cur_idx].part_idx)) != 0U) {
          const int16_t now_idx = rd_i16(a, idx_off);
          wr_i16(a, dmg_off, static_cast<int16_t>(
              rd_i16(a, dmg_off) - static_cast<int16_t>(kB007ArmorBreakPairs_005c2e48[now_idx].threshold)));
          wr_i16(a, idx_off, static_cast<int16_t>(now_idx + 1));
        }
      }
      wr_u16(a, 0x1a4U + static_cast<size_t>(hit_zone) * 2U, 0U);
    } else {
      wr_u16(a, idx_off, static_cast<uint16_t>(start_idx));
      wr_u16(a, dmg_off, 0U);
    }
  }
  // 0x00446642..0x00446680
  if (rd_i16(a, 0x1f10U) >= 2) {
    if (rd_i16(a, 0x1f12U) < 2) {
      wr_i16(a, 0x1f02U, static_cast<int16_t>(rd_i16(a, 0x1f02U) + 1));
    }
    if (rd_i16(a, 0x1f14U) < 2) {
      wr_i16(a, 0x1f04U, static_cast<int16_t>(rd_i16(a, 0x1f04U) + 1));
    }
    if (rd_i16(a, 0x1f16U) < 2) {
      wr_i16(a, 0x1f06U, static_cast<int16_t>(rd_i16(a, 0x1f06U) + 1));
    }
  }
  cl_b007_tick_debris_00446840(a);  // 0x00446681
}

// 0x004469e0
extern "C" void CL_CDECL CL_Enemy_VA_004469e0(void* actor) {
  uint8_t* a = static_cast<uint8_t*>(actor);
  switch (a[0x1daU]) {
    case 0U:
      a[0x1ebcU] = 1U;
      (void)CL_Cpc_SetMotionClip(a, 0x224U);
      wr_u16(a, 0x1e08U, 0xffffU);
      wr_i16(a, 0x1dcU, 0x78);
      a[0x1daU] = 1U;
      (void)CL_Pad_SetVibration(0, 0x12c, 0x40, 0, 0);
      /* fallthrough */
    case 1U: {
      a[0x1ebcU] = 1U;
      const int16_t t = static_cast<int16_t>(rd_i16(a, 0x1dcU) - 1);
      wr_i16(a, 0x1dcU, t);
      if (t <= 0 && a[0x716U] != 0U) {
        (void)CL_Cpc_SetMotionClip(a, 0x228U);
        a[0x1daU] = 2U;
      }
      break;
    }
    case 2U:
      if (rd_u16(a, 0x6a8U) == 0x9bU) {
        a[0x1ebcU] = 0U;
        (void)CL_Pad_SetVibration(0x14, 0x28, 0xe6, -1, 0);
      }
      if (a[0x716U] != 0U) {
        (void)CL_Pad_SetVibration(0, 0xc8, 0x40, 0, 0);
        (void)CL_Cpc_SetMotionClip(a, 0x22aU);
        a[0x1daU] = 3U;
      }
      break;
    case 3U:
      a[0x1ebcU] = 0U;
      if (a[0x716U] != 0U) {
        (void)CL_Pad_SetVibration(0x28, 0x3c, 0xff, -1, 0);
        (void)CL_Cpc_SetMotionClip(a, 0x22cU);
        a[0x1daU] = 4U;
      }
      break;
    case 4U:
      a[0x1ebcU] = 0U;
      if (a[0x716U] != 0U) {
        (void)CL_Cpc_SetMotionClip(a, 0U);
        a[0x1daU] = 5U;
      }
      break;
    case 5U:
      a[0x1ebcU] = 0U;
      if (a[0x716U] != 0U) {
        wr_u16(a, 0x1e08U, 0U);
        CL_Actor_SetState(a, 0U);
      }
      break;
    default:
      break;
  }
}

// 0x00446b70
extern "C" void CL_CDECL CL_Enemy_VA_00446b70(void* actor) {
  uint8_t* a = static_cast<uint8_t*>(actor);
  if (a[0x1daU] == 0U) {
    wr_u16(a, 0x1e08U, 0xffffU);
    const uint32_t clip = (a[0x1ec0U] == 2U) ? 0x212U : 0x214U;
    (void)CL_Cpc_SetMotionClipBlend(a, clip, 0x1eU);
    if (a[0x1ec0U] == 2U) {
      wr_u16(a, 0x1ec6U, 0U);
    } else {
      wr_u16(a, 0x1ec4U, 0U);
    }
    a[0x1daU] = 1U;
    return;
  }
  if (rd_u16(a, 0x6a8U) == 0x32U) {
    CL_Cam_AddShakeActorPos(a, 0.2f, 10);
  }
  if (a[0x716U] != 0U) {
    wr_u16(a, 0x1e08U, 0U);
    a[0x1ec0U] = 0U;
    CL_Actor_SetState(a, 0U);
  }
}

// 0x00446c20
extern "C" void CL_CDECL CL_Enemy_VA_00446c20(void* actor) {
  uint8_t* a = static_cast<uint8_t*>(actor);
  a[0x18cU] |= 0x0eU;
  switch (a[0x1daU]) {
    case 0U:
      wr_u16(a, 0x1e08U, 0xffffU);
      wr_u16(a, 0x1ec2U, 0U);
      a[0x1ebcU] = 0U;
      (void)CL_Cpc_SetMotionClipBlend(a, 0x11aU, 0x1eU);
      wr_u16(a, 0x1ec4U, 0U);
      wr_u16(a, 0x1ec6U, 0U);
      a[0x1daU] = 1U;
      break;
    case 1U:
      if (a[0x716U] != 0U) {
        CL_Player_ZeroVel(a);
        wr_u32(a, 0x1f8U, 0xc0666666U);
        wr_u32(a, 0x208U, 0x3dd3c361U);
        a[0x1df6U] = 1U;
        (void)CL_Cpc_SetMotionClip(a, 0x14U);
        a[0x1daU] = 2U;
      }
      break;
    case 2U:
      CL_Player_ApplyVelThunk(a);
      if (rd_f32(a, 0x1f8U) >= 0.0f) {
        a[0x1daU] = 3U;
      }
      break;
    case 3U:
      CL_Player_ApplyVelThunk(a);
      if (rd_f32(a, 0x754U) > rd_f32(a, 0x1eb0U)) {
        wr_u32(a, 0x754U, rd_u32(a, 0x1eb0U));
      }
      if (a[0x716U] != 0U) {
        CL_Cam_AddShakeActorPos(a, 1.0f, 0x1e);
        (void)CL_Fx_SpawnFallingDebrisTask();
        CL_Player_ZeroVel(a);
        (void)CL_Pad_SetVibration(0x1e, 0x28, 0xdc, 0, 0);
        (void)CL_Cpc_SetMotionClip(a, 0x18U);
        CL_Unk00446de0(a);
        a[0x1df6U] = 0U;
        a[0x1daU] = 4U;
      }
      break;
    case 4U:
      if (a[0x716U] == 0U) {
        break;
      }
      CL_Unk00446de0(a);
      a[0x1daU] = 5U;
      /* fallthrough */
    default:
      a[0x18cU] &= 0xf1U;
      wr_u16(a, 0x1e08U, 0U);
      a[0x1ec0U] = 0U;
      CL_Actor_SetState(a, 0U);
      break;
  }
}

// 0x00446f80
extern "C" void CL_CDECL CL_Enemy_VA_00446f80(void* actor) {
  uint8_t* a = static_cast<uint8_t*>(actor);
  switch (a[0x1daU]) {
    case 0U: {
      wr_u16(a, 0x1e08U, 0xffffU);
      const uint32_t clip = (a[0x1ec0U] == 1U) ? 0x106U : 0x104U;
      (void)CL_Cpc_SetMotionClipBlend(a, clip, 0x1eU);
      CL_Cam_AddShakeActorPos(a, 0.3f, 10);
      CL_Player_ZeroVel(a);
      a[0x1ec0U] = 3U;
      CL_Actor_SetTeamAndBindSlot(a, 0U);
      a[0x1daU] = 1U;
      break;
    }
    case 1U:
      if (rd_u16(a, 0x6a8U) != 0x28U) {
        break;
      }
      wr_u32(a, 0x208U, 0x3e4ccccdU);
      a[0x1daU] = 2U;
      /* fallthrough */
    case 2U: {
      CL_Player_ApplyVelThunk(a);
      if (rd_f32(a, 0x240U) - 3.0f <= rd_f32(a, 0x754U)) {
        CL_Cam_AddShakeActorPos(a, 1.0f, 0x1e);
        (void)CL_Fx_SpawnFallingDebrisTask();
        CL_Actor_SetTeamAndBindSlot(a, 1U);
        const uint8_t* bone = cl_ptr32_decode<const uint8_t>(rd_u32(a, 0x32cU));
        const float sw_pos[4] = {
            (bone != nullptr) ? rd_f32(bone, 0xf0U) : 0.0f,
            rd_f32(a, 0x240U),
            (bone != nullptr) ? rd_f32(bone, 0xf8U) : 0.0f,
            1.0f,
        };
        (void)CL_Fx_SpawnShockwave(sw_pos);
        (void)CL_Pad_SetVibration(0x1e, 0x28, 0xf0, 0, 0);
        wr_u16(a, 0x1e08U, 0U);
        a[0x1ebcU] = 1U;
        wr_u32(a, 0x754U, rd_u32(a, 0x240U));
        CL_Player_ZeroVel(a);
        (void)CL_Cpc_SetMotionClipBlend(a, 0x108U, 10U);
        a[0x1daU] = 3U;
      }
      break;
    }
    case 3U:
      if (a[0x716U] != 0U) {
        const uint8_t* mc = reinterpret_cast<const uint8_t*>(
            CL_GLOBAL_PTR(uint32_t, g_MissionConfigWork, 0x00ad9b30));
        const uint16_t sub_val = static_cast<uint16_t>(static_cast<uint32_t>(mc[9U]) * 60U);
        const uint8_t phase = a[0x1ec0U];
        const uint16_t base_val = (phase < 4U) ? kB014PhaseTimer_005c3438[phase] : 0U;
        wr_u16(a, 0x1eccU, static_cast<uint16_t>(base_val - sub_val));
        CL_Actor_SetState(a, 0U);
      }
      break;
    default:
      break;
  }
}

// 0x00447140
extern "C" void CL_CDECL CL_Enemy_VA_00447140(void* actor) {
  uint8_t* a = static_cast<uint8_t*>(actor);
  switch (a[0x1daU]) {
    case 0U:
      wr_u16(a, 0x1e08U, 0xffffU);
      (void)CL_Cpc_SetMotionClipBlend(a, 0x10aU, 0x14U);
      CL_Player_ZeroVel(a);
      a[0x1ec0U] = 3U;
      CL_Actor_SetTeamAndBindSlot(a, 0U);
      a[0x1daU] = 1U;
      break;
    case 1U:
      if (rd_u16(a, 0x6a8U) != 0x28U) {
        break;
      }
      wr_u32(a, 0x208U, 0x3e4ccccdU);
      a[0x1daU] = 2U;
      /* fallthrough */
    case 2U: {
      CL_Player_ApplyVelThunk(a);
      if (rd_f32(a, 0x240U) - 3.0f <= rd_f32(a, 0x754U)) {
        wr_u16(a, 0x1e08U, 0U);
        CL_Actor_SetTeamAndBindSlot(a, 1U);
        const uint8_t* bone = cl_ptr32_decode<const uint8_t>(rd_u32(a, 0x32cU));
        const float sw_pos[4] = {
            (bone != nullptr) ? rd_f32(bone, 0xf0U) : 0.0f,
            rd_f32(a, 0x240U),
            (bone != nullptr) ? rd_f32(bone, 0xf8U) : 0.0f,
            1.0f,
        };
        (void)CL_Fx_SpawnShockwave(sw_pos);
        (void)CL_Pad_SetVibration(0x1e, 0x28, 0xf0, 0, 0);
        a[0x1ebcU] = 1U;
        wr_u32(a, 0x754U, rd_u32(a, 0x240U));
        CL_Player_ZeroVel(a);
        (void)CL_Cpc_SetMotionClipBlend(a, 0x108U, 10U);
        a[0x1daU] = 3U;
      }
      break;
    }
    case 3U:
      if (a[0x716U] != 0U) {
        const uint8_t* mc = reinterpret_cast<const uint8_t*>(
            CL_GLOBAL_PTR(uint32_t, g_MissionConfigWork, 0x00ad9b30));
        const uint16_t sub_val = static_cast<uint16_t>(static_cast<uint32_t>(mc[9U]) * 60U);
        const uint8_t phase = a[0x1ec0U];
        const uint16_t base_val = (phase < 4U) ? kB014PhaseTimer_005c3438[phase] : 0U;
        wr_u16(a, 0x1eccU, static_cast<uint16_t>(base_val - sub_val));
        CL_Actor_SetState(a, 0U);
      }
      break;
    default:
      break;
  }
}

// 0x004472d0
extern "C" void CL_CDECL CL_Enemy_VA_004472d0(void* actor) {
  uint8_t* a = static_cast<uint8_t*>(actor);
  uint8_t ent16[16] = {};
  wr_u16(ent16, 6U, 0x41U);

  switch (a[0x1daU]) {
    case 0U: {
      wr_u16(a, 0x1e08U, 0U);
      a[0x1ecfU] |= 1U;
      const uint32_t clip = (a[0x1ec0U] == 1U) ? 0x20aU : 0x208U;
      (void)CL_Cpc_SetMotionClipBlend(a, clip, 0x1eU);
      a[0x1daU] = 1U;
      break;
    }
    case 1U: {
      if (rd_u16(a, 0x6a8U) == 0x28U) {
        const uint8_t* bone = cl_ptr32_decode<const uint8_t>(rd_u32(a, 0x330U));
        if (bone != nullptr) {
          CL_TempMat_Load(bone + 0xc0U);
        }
        const float local_v[4] = { 0.0f, 0.0f, 22.0f, 1.0f };
        float out_v[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
        CL_TempMat_TransformVec3Mat(out_v, local_v);
        (void)CL_Fx_SpawnE047Portal(out_v, a);
        (void)CL_Sound_PlayActorCatSe(0x22U, 6, reinterpret_cast<const float*>(a + 0x750U), a);
        a[0x1daU] = 2U;
        cl_boss_insert_slot3_00447560(a);
      }
      break;
    }
    case 2U: {
      const uint8_t* bone = cl_ptr32_decode<const uint8_t>(rd_u32(a, 0x330U));
      if (bone != nullptr) {
        CL_TempMat_Load(bone + 0xc0U);
      }
      const float local_v[4] = { 0.0f, 0.0f, 23.0f, 1.0f };
      float out_v[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
      CL_TempMat_TransformVec3Mat(out_v, local_v);
      wr_i16(ent16, 0U, static_cast<int16_t>(static_cast<int32_t>(out_v[0])));
      wr_i16(ent16, 2U, static_cast<int16_t>(static_cast<int32_t>(out_v[1])));
      wr_i16(ent16, 4U, static_cast<int16_t>(static_cast<int32_t>(out_v[2])));

      for (size_t i = 0U; i < 2U; ++i) {
        uint8_t* sp = cl_ptr32_decode<uint8_t>(rd_u32(a, 0x1ea8U + i * 4U));
        if (sp != nullptr && sp[0xacU] <= 8U) {
          uint32_t n = 12U - static_cast<uint32_t>(sp[0xacU]);
          while (n != 0U) {
            uint8_t* spawned = static_cast<uint8_t*>(CL_Enemy_Spawn(sp, 1, ent16));
            if (spawned != nullptr) {
              spawned[0x1df6U] = 1U;
              wr_u32(spawned, 0x744U, rd_u32(a, 0x744U));
              spawned[0x1d6U] = 2U;
              spawned[0x1d0U] = 1U;
              spawned[0x1df9U] = 1U;
              CL_Actor_SetState(spawned, 0x10U);
            }
            --n;
          }
        }
      }
      a[0x1daU] = 3U;
      break;
    }
    case 3U:
      if (a[0x716U] != 0U) {
        const uint8_t* mc = reinterpret_cast<const uint8_t*>(
            CL_GLOBAL_PTR(uint32_t, g_MissionConfigWork, 0x00ad9b30));
        const uint16_t sub_val = static_cast<uint16_t>(static_cast<uint32_t>(mc[9U]) * 60U);
        const uint8_t phase = a[0x1ec0U];
        const uint16_t base_val = (phase < 4U) ? kB014PhaseTimer_005c3438[phase] : 0U;
        wr_u16(a, 0x1eccU, static_cast<uint16_t>(base_val - sub_val));
        wr_u16(a, 0x1e08U, 0U);
        CL_Actor_SetState(a, 0U);
      }
      break;
    default:
      break;
  }
}

// 0x004479c0
extern "C" void CL_CDECL CL_Enemy_VA_004479c0(void* actor) {
  uint8_t* a = static_cast<uint8_t*>(actor);
  uint32_t skip_counter = 1U;
  if (a[0x1daU] != 0xffU) {
    if (CL_Unk004478b0(a) != 0U) {
      return;
    }
    skip_counter = cl_boss_check_squad_target_00447b40(a);
  }
  switch (a[0x1daU]) {
    case 0U:
      if (a[0x1ec0U] != 0U) {
        CL_Actor_SetState(a, 0U);
        return;
      }
      a[0x18eU] = 0U;
      if (rd_u16(a, 0x6a4U) != 0U) {
        (void)CL_Cpc_SetMotionClipBlend(a, 0U, 0x28U);
        a[0x1daU] = 1U;
      } else {
        (void)CL_Cpc_SetMotionClipBlend(a, 0x200U, 0x28U);
        a[0x1daU] = 2U;
      }
      break;
    case 1U:
      if (a[0x716U] != 0U) {
        (void)CL_Cpc_SetMotionClipBlend(a, 0x200U, 0x28U);
        a[0x1daU] = 2U;
      }
      break;
    case 2U: {
      const int16_t frame = rd_i16(a, 0x6a8U);
      if (frame >= 0x2d && frame <= 0x46 && skip_counter == 0U &&
          (CL_Rand16() & 0xfffU) < 0x999U) {
        a[0x1daU] = 3U;
        return;
      }
      if (frame == 0x54) {
        CL_Cam_AddShakeActorPos(a, 0.5f, 0x14);
        (void)CL_Fx_SpawnFallingDebrisTask();
        (void)CL_Pad_SetVibration(0x14, 0x1e, 0xb4, 0, 0);
      }
      if (a[0x716U] != 0U) {
        a[0x1daU] = 6U;
      }
      break;
    }
    case 3U:
      a[0x189U] = 0xffU;
      (void)CL_Cpc_SetMotionClipBlend(a, 0x18U, 0x3cU);
      a[0x1daU] = 4U;
      break;
    case 4U:
      if (a[0x716U] == 0U) {
        break;
      }
      (void)CL_Cpc_SetMotionClip(a, 0U);
      a[0x1daU] = 6U;
      /* fallthrough */
    case 6U:
      CL_Actor_SetState(a, 0U);
      break;
    case 5U:
    default:
      break;
  }
}

// 0x00447cf0
extern "C" void CL_CDECL CL_Enemy_VA_00447cf0(void* actor) {
  uint8_t* a = static_cast<uint8_t*>(actor);
  a[0x1ecfU] |= 2U;
  switch (a[0x1daU]) {
    case 0U:
      if (a[0x1ec0U] != 0U) {
        CL_Actor_SetState(a, 0U);
        return;
      }
      wr_u16(a, 0x1e08U, 0xffffU);
      wr_i16(a, 0x1deU, 2);
      (void)CL_Cpc_SetMotionClipBlend(a, 0x14U, 0x1eU);
      wr_u16(a, 0x1dcU, rd_u16(a, 0x6a6U));
      a[0x1daU] = 1U;
      break;
    case 1U:
      CL_Boss_JumpToNearestPerch(a, static_cast<int32_t>(rd_i16(a, 0x1dcU)), 0);
      a[0x1df6U] = 1U;
      a[0x1daU] = 2U;
      /* fallthrough */
    case 2U: {
      const float yaw = wrap_pi_f32(rd_f32(a, 0x1dd8U) + rd_f32(a, 0x744U));
      const int16_t rem = static_cast<int16_t>(rd_i16(a, 0x1dcU) - 1);
      wr_i16(a, 0x1dcU, rem);
      wr_f32(a, 0x744U, yaw);
      if (rem <= 0) {
        CL_Cam_AddShakeActorPos(a, 0.8f, 0x14);
        (void)CL_Fx_SpawnFallingDebrisTask();
        (void)CL_Pad_SetVibration(0x14, 0x1e, 0xdc, 0, 0);
        (void)CL_Cpc_SetMotionClipBlend(a, 0x18U, 10U);
        CL_Unk00446de0(a);
        a[0x1daU] = 3U;
      } else {
        CL_Player_ApplyVelThunk(a);
        if (rd_f32(a, 0x754U) > rd_f32(a, 0x1eb0U)) {
          wr_u32(a, 0x754U, rd_u32(a, 0x1eb0U));
        }
      }
      break;
    }
    case 3U:
      CL_Unk00446de0(a);
      if (a[0x716U] != 0U) {
        (void)CL_Cpc_SetMotionClipBlend(a, 0x236U, 0x1eU);
        a[0x1daU] = 4U;
      }
      break;
    case 4U: {
      const uint16_t frame = rd_u16(a, 0x6a8U);
      if (frame == 0x12U || frame == 0x26U) {
        CL_Cam_AddShakeActorPos(a, 0.1f, 5);
      }
      if (frame == 0x30U) {
        CL_Cam_AddShakeActorPos(a, 0.4f, 10);
      }
      if (a[0x716U] == 0U) {
        break;
      }
      wr_u16(a, 0x1e08U, 0U);
      a[0x1daU] = 5U;
    }
    /* fallthrough */
    case 5U: {
      const uint32_t clip = ((CL_Rand16() & 1U) != 0U) ? 0x238U : 0x23cU;
      (void)CL_Cpc_SetMotionClipBlend(a, clip, 10U);
      a[0x1daU] = 6U;
      break;
    }
    case 6U:
      if (rd_u16(a, 0x6a8U) == 0x60U) {
        CL_Cam_AddShakeActorPos(a, 0.5f, 0x14);
        (void)CL_Fx_SpawnFallingDebrisTask();
      }
      if (a[0x716U] != 0U) {
        a[0x1daU] = 7U;
      }
      break;
    case 7U: {
      const uint32_t clip = ((CL_Rand16() & 1U) != 0U) ? 0x23aU : 0x23eU;
      (void)CL_Cpc_SetMotionClipBlend(a, clip, 10U);
      a[0x1daU] = 8U;
      break;
    }
    case 8U:
      if (rd_u16(a, 0x6a8U) == 0x60U) {
        CL_Cam_AddShakeActorPos(a, 0.5f, 0x14);
        (void)CL_Fx_SpawnFallingDebrisTask();
      }
      if (a[0x716U] != 0U) {
        const int16_t rem = static_cast<int16_t>(rd_i16(a, 0x1deU) - 1);
        wr_i16(a, 0x1deU, rem);
        a[0x1daU] = (rem > 0) ? 5U : 9U;
      }
      break;
    case 9U: {
      const uint32_t clip = ((CL_Rand16() & 1U) != 0U) ? 0x240U : 0x242U;
      (void)CL_Cpc_SetMotionClipBlend(a, clip, 10U);
      a[0x1daU] = 10U;
      break;
    }
    case 10U:
      if (rd_u16(a, 0x6a8U) == 0x7eU) {
        CL_Cam_AddShakeActorPos(a, 0.8f, 0x1e);
        (void)CL_Fx_SpawnFallingDebrisTask();
      }
      if (a[0x716U] != 0U) {
        CL_Unk00446de0(a);
        CL_Actor_SetState(a, 0U);
      }
      break;
    default:
      break;
  }
}

// 0x00448220
extern "C" void CL_CDECL CL_Enemy_VA_00448220(void* actor) {
  uint8_t* a = static_cast<uint8_t*>(actor);
  wr_u16(a, 0x1e08U, 0U);
  a[0x1ecfU] |= 2U;
  switch (a[0x1daU]) {
    case 0U:
      if (a[0x1ec0U] != 0U) {
        CL_Actor_SetState(a, 0U);
        return;
      }
      (void)CL_Cpc_SetMotionClipBlend(a, 0x20eU, 0x1eU);
      a[0x1daU] = 1U;
      break;
    case 1U:
      if (a[0x716U] != 0U) {
        (void)CL_Cpc_SetMotionClipBlend(a, 0x20eU, 0x1eU);
        wr_i16(a, 0x1dcU, 0x3c);
        wr_i16(a, 0x1deU, 4);
        CL_Sound_PlayActorBoneSe(0x71600U, a, 0, 1U);
        const uint32_t p0_h = rd_u32(
            reinterpret_cast<const uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_Player0Buf, 0x00ad9f28)), 0U);
        const uint8_t* bone5 = cl_ptr32_decode<const uint8_t>(rd_u32(a, 0x2f4U));
        float pos[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
        if (bone5 != nullptr) {
          std::memcpy(pos, bone5 + 0xf0U, sizeof(pos));
        }
        const float dir[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
        (void)CL_Proj_SpawnHomingLaser(a, pos, dir, p0_h, 0, 0x3cU, 1U);
        a[0x1daU] = 2U;
      }
      break;
    case 2U: {
      const int16_t t = static_cast<int16_t>(rd_i16(a, 0x1dcU) - 1);
      wr_i16(a, 0x1dcU, t);
      if (t <= 0) {
        CL_Sound_PlayActorBoneSe(0x71700U, a, 0, 1U);
        (void)CL_Cpc_SetMotionClip(a, 0x20cU);
        a[0x1daU] = 3U;
      }
      break;
    }
    case 3U:
      if (rd_u16(a, 0x6a8U) == 0x14U) {
        const int16_t rem = static_cast<int16_t>(rd_i16(a, 0x1deU) - 1);
        wr_i16(a, 0x1deU, rem);
        if (rem > 0) {
          wr_i16(a, 0x1dcU, 0);
          CL_Sound_PlayActorBoneSe(0x71700U, a, 0, 1U);
          const uint32_t p0_h = rd_u32(
              reinterpret_cast<const uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_Player0Buf, 0x00ad9f28)), 0U);
          const uint8_t* bone5 = cl_ptr32_decode<const uint8_t>(rd_u32(a, 0x2f4U));
          float pos[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
          if (bone5 != nullptr) {
            std::memcpy(pos, bone5 + 0xf0U, sizeof(pos));
          }
          const float dir[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
          (void)CL_Proj_SpawnHomingLaser(a, pos, dir, p0_h, 0, 1U, 0U);
          a[0x1daU] = 2U;
        } else {
          a[0x1daU] = 4U;
        }
      }
      break;
    case 4U:
      if (a[0x716U] != 0U) {
        (void)CL_Cpc_SetMotionClip(a, 0x222U);
        a[0x1daU] = 5U;
      }
      break;
    case 5U:
      if (a[0x716U] != 0U) {
        wr_u16(a, 0x1e08U, 0U);
        CL_Actor_SetState(a, 0U);
      }
      break;
    default:
      break;
  }
}

// 0x00448450
extern "C" void CL_CDECL CL_Enemy_VA_00448450(void* actor) {
  CL_Boss_TickPerchLeap00448460(actor, 0);
}

// 0x00448620
extern "C" void CL_CDECL CL_Enemy_VA_00448620(void* actor) {
  CL_Boss_TickPerchLeap00448460(actor, 1);
}

// 0x00448630
extern "C" void CL_CDECL CL_Enemy_VA_00448630(void* actor) {
  uint8_t* a = static_cast<uint8_t*>(actor);
  a[0x1ecfU] |= 2U;
  wr_u16(a, 0x1e08U, 0U);
  switch (a[0x1daU]) {
    case 0U:
      if (a[0x1ec0U] != 0U) {
        CL_Actor_SetState(a, 0U);
        return;
      }
      if (rd_u16(a, 0x6a4U) != 0U) {
        (void)CL_Cpc_SetMotionClipBlend(a, 0U, 0x3cU);
        a[0x1daU] = 1U;
      } else {
        a[0x1daU] = 2U;
      }
      break;
    case 1U:
      if (a[0x716U] == 0U) {
        break;
      }
      a[0x1daU] = 2U;
      /* fallthrough */
    case 2U:
      (void)CL_Cpc_SetMotionClipBlend(a, 0x14U, 0x1eU);
      wr_u16(a, 0x1dcU, rd_u16(a, 0x6a6U));
      a[0x1daU] = 3U;
      break;
    case 3U:
      CL_Boss_JumpToNearestPerch(a, static_cast<int32_t>(rd_i16(a, 0x1dcU)), 0);
      a[0x1df6U] = 1U;
      a[0x1daU] = 4U;
      /* fallthrough */
    case 4U: {
      const float yaw = wrap_pi_f32(rd_f32(a, 0x1dd8U) + rd_f32(a, 0x744U));
      const int16_t rem = static_cast<int16_t>(rd_i16(a, 0x1dcU) - 1);
      wr_i16(a, 0x1dcU, rem);
      wr_f32(a, 0x744U, yaw);
      if (rem <= 0) {
        CL_Cam_AddShakeActorPos(a, 0.8f, 0x14);
        (void)CL_Fx_SpawnFallingDebrisTask();
        (void)CL_Pad_SetVibration(0x14, 0x1e, 0xdc, 0, 0);
        (void)CL_Cpc_SetMotionClipBlend(a, 0x18U, 10U);
        CL_Unk00446de0(a);
        a[0x1df6U] = 0U;
        a[0x1daU] = 5U;
      } else {
        CL_Player_ApplyVelThunk(a);
        if (rd_f32(a, 0x754U) > rd_f32(a, 0x1eb0U)) {
          wr_u32(a, 0x754U, rd_u32(a, 0x1eb0U));
        }
      }
      break;
    }
    case 5U:
      if (a[0x716U] == 0U) {
        break;
      }
      a[0x1daU] = 6U;
      /* fallthrough */
    case 6U:
      a[0x1df9U] = 0xdU;
      CL_Actor_SetState(a, 0x10U);
      break;
    default:
      break;
  }
}

// 0x00448970
extern "C" void CL_CDECL CL_Enemy_VA_00448970(void* actor) {
  uint8_t* a = static_cast<uint8_t*>(actor);
  const int16_t t = static_cast<int16_t>(rd_i16(a, 0x1eccU) - 1);
  wr_i16(a, 0x1eccU, t);
  if (t <= 0) {
    wr_u16(a, 0x1e08U, 0xffffU);
    a[0x1df9U] = 1U;
    CL_Actor_SetState(a, 0x10U);
  }
}

// 0x00448a50
extern "C" void CL_CDECL CL_Enemy_VA_00448a50(void* actor) {
  const uint8_t* ms = reinterpret_cast<const uint8_t*>(
      CL_GLOBAL_PTR(uint32_t, g_MenuSlotData, 0x00ad2a38));
  if (ms[0x394cU] != 0U) {
    return;
  }
  uint8_t* a = static_cast<uint8_t*>(actor);
  CL_Sound_TickIdleSeTimer(a);
  const uint8_t phase = a[0x1ec0U];
  if (phase < 4U) {
    kB014PhaseInit_005c348c[phase](a);
  }
  const int32_t live = CL_Boss_CountLiveMinionsAndEmit(a);
  CL_Boss_TickDelayedSlotInsert(a);
  if (live == 0) {
    CL_Unk00448b50(a);
  }
}

// 0x00448e10
extern "C" void CL_CDECL CL_Enemy_VA_00448e10(void* actor) {
  uint8_t* a = static_cast<uint8_t*>(actor);
  wr_u16(a, 0x1e08U, 0xffffU);
  a[0x1ebcU] = 1U;
  CL_Deferred_QueuePush(&cl_boss_deferred_sync_bone_rot_00449300, a);

  const uint8_t vib_flag = a[0x1ebcU];
  const int32_t dir = (vib_flag == 1U) ? -1 : 1;
  float rot_ang = rd_f32(a, 0x1eb8U) + static_cast<float>(dir) * 0.02f;
  const float min_ang = bits_to_f32(0xbf490fdbU);
  if (vib_flag == 1U && rot_ang < min_ang) {
    rot_ang = min_ang;
  }
  wr_f32(a, 0x1eb8U, rot_ang);
  a[0x18bU] = 0xffU;

  switch (a[0x1daU]) {
    case 0U:
      CL_Fx_SpawnAuraSmokeTask00490330(a, 0x208U);
      CL_Unk00448b50(a);
      a[0x1daU] = (a[0x1ec0U] == 3U) ? 4U : 1U;
      break;
    case 1U:
      (void)CL_Cpc_SetMotionClipBlend(a, 0x10aU, 0x14U);
      CL_Player_ZeroVel(a);
      a[0x1daU] = 2U;
      /* fallthrough */
    case 2U:
      if (rd_u16(a, 0x6a8U) != 0x28U) {
        break;
      }
      wr_u32(a, 0x208U, 0x3e4ccccdU);
      a[0x1daU] = 3U;
      /* fallthrough */
    case 3U: {
      CL_Player_ApplyVelThunk(a);
      if (rd_f32(a, 0x240U) - 3.0f <= rd_f32(a, 0x754U)) {
        CL_Cam_AddShakeActorPos(a, 1.0f, 0x1e);
        (void)CL_Fx_SpawnFallingDebrisTask();
        (void)CL_Sound_PlayActorCatSe(2U, 0, reinterpret_cast<const float*>(a + 0x750U), a);
        const uint8_t* bone = cl_ptr32_decode<const uint8_t>(rd_u32(a, 0x32cU));
        const float sw_pos[4] = {
            (bone != nullptr) ? rd_f32(bone, 0xf0U) : 0.0f,
            rd_f32(a, 0x240U),
            (bone != nullptr) ? rd_f32(bone, 0xf8U) : 0.0f,
            1.0f,
        };
        (void)CL_Fx_SpawnShockwave(sw_pos);
        (void)CL_Pad_SetVibration(0x32, 0x3c, 0xf0, -1, 0);
        wr_u32(a, 0x754U, rd_u32(a, 0x240U));
        CL_Player_ZeroVel(a);
        a[0x1daU] = 4U;
      }
      break;
    }
    case 4U:
      (void)CL_Cpc_SetMotionClipBlend(a, 0x108U, 10U);
      cl_boss_set_spawners_force_kill_004494f0(a);
      a[0x1daU] = 5U;
      break;
    case 5U: {
      if (a[0x716U] == 0U) {
        break;
      }
      wr_f32(a, 0x750U, 64.0f);
      wr_f32(a, 0x754U, 0.0f);
      wr_f32(a, 0x758U, 0.0f);
      wr_f32(a, 0x75cU, 1.0f);
      wr_f32(a, 0x740U, 0.0f);
      wr_f32(a, 0x744U, 0.0f);
      wr_f32(a, 0x748U, 0.0f);
      wr_f32(a, 0x74cU, 1.0f);
      const uint64_t fl = CL_Stage_EvalFloor(
          reinterpret_cast<float*>(a + 0x234U),
          reinterpret_cast<const float*>(a + 0x750U));
      wr_u32(a, 0x1de8U, static_cast<uint32_t>(fl));
      wr_u32(a, 0x1decU, static_cast<uint32_t>(fl >> 32));
      (void)CL_Vec3_SetLen(
          reinterpret_cast<float*>(a + 0x234U),
          reinterpret_cast<const float*>(a + 0x234U),
          1.0f);
      wr_u32(a, 0x754U, rd_u32(a, 0x240U));
      CL_Vec4_Copy(a + 0x224U, a + 0x750U);

      uint8_t* p0 = reinterpret_cast<uint8_t*>(
          CL_GLOBAL_PTR(uint32_t, g_Player0Buf, 0x00ad9f28));
      const float p0_target[4] = { 64.0f, 0.0f, -43.0f, 1.0f };
      wr_f32(p0, 0x740U, 0.0f);
      wr_u32(p0, 0x744U, 0x40490fdbU);
      wr_f32(p0, 0x748U, 0.0f);
      wr_f32(p0, 0x74cU, 1.0f);
      const uint16_t p0_species = rd_u16(p0, 0x1ceU);
      const uint32_t* desc_tbl = CL_GLOBAL_PTR(uint32_t, g_Unk005cc7f8, 0x005cc7f8);
      const uint8_t* desc = (p0_species < 0x80U)
          ? cl_ptr32_decode<const uint8_t>(desc_tbl[p0_species])
          : nullptr;
      const float* wall_params = (desc != nullptr)
          ? reinterpret_cast<const float*>(desc + 0x90U)
          : nullptr;
      (void)CL_Stage_CheckWall(
          reinterpret_cast<float*>(p0 + 0x750U),
          reinterpret_cast<const float*>(p0 + 0x750U),
          p0_target,
          wall_params);
      const uint64_t p0_fl = CL_Stage_EvalFloor(
          reinterpret_cast<float*>(p0 + 0x234U),
          reinterpret_cast<const float*>(p0 + 0x750U));
      wr_u32(p0, 0x1de8U, static_cast<uint32_t>(p0_fl));
      wr_u32(p0, 0x1decU, static_cast<uint32_t>(p0_fl >> 32));
      (void)CL_Vec3_SetLen(
          reinterpret_cast<float*>(p0 + 0x234U),
          reinterpret_cast<const float*>(p0 + 0x234U),
          1.0f);
      wr_u32(p0, 0x754U, rd_u32(p0, 0x240U));
      CL_Vec4_Copy(p0 + 0x224U, p0 + 0x750U);
      CL_Squad_Recall(p0, 0U);
      uint8_t* ms = reinterpret_cast<uint8_t*>(
          CL_GLOBAL_PTR(uint32_t, g_MenuSlotData, 0x00ad2a38));
      ms[0x459U] = 0U; // 0x0044915e: mov byte ptr [0xad2e91], bl (ebx == 0)
      CL_Fx_CreateSoulCrest(p0);
      CL_StageCutscene_Start(3U, 0, 0x21U);
      (void)CL_Sound_PlayActorCatSe(4U, 0, reinterpret_cast<const float*>(a + 0x750U), a);
      (void)CL_Cpc_SetMotionClipBlend(a, 0x226U, 10U);
      (void)CL_Pad_SetVibration(0xf0, 0x17c, 0x46, 0, 0);
      a[0x1daU] = 6U;
      break;
    }
    case 6U: {
      if (rd_u16(a, 0x6a8U) == 0x168U) {
        const uint8_t* bone = cl_ptr32_decode<const uint8_t>(rd_u32(a, 0x32cU));
        const float sw_pos[4] = {
            (bone != nullptr) ? rd_f32(bone, 0xf0U) : 0.0f,
            rd_f32(a, 0x240U),
            (bone != nullptr) ? rd_f32(bone, 0xf8U) : 0.0f,
            1.0f,
        };
        (void)CL_Fx_SpawnShockwave(sw_pos);
        (void)CL_Pad_SetVibration(0x32, 0x3c, 0xf0, -1, 0);
      }
      if (rd_u16(a, 0x6a8U) != 0x17cU) {
        break;
      }
      (void)CL_Sound_PlayActorCatSe(3U, 0, reinterpret_cast<const float*>(a + 0x750U), a);
      a[0x900U] = 0x80U;
      wr_i16(a, 0x1e2U, 0x80);
      wr_i16(a, 0x1deU, 1);
      a[0x1e48U] = 1U;
      a[0x1daU] = 7U;
    }
    /* fallthrough */
    case 7U: {
      const int16_t rem = static_cast<int16_t>(rd_i16(a, 0x1e2U) - rd_i16(a, 0x1deU));
      wr_i16(a, 0x1e2U, rem);
      if (rem <= 0) {
        wr_i16(a, 0x1e2U, 1);
        a[0x1e10U] = 2U;
        a[0x1daU] = 8U;
      }
      a[0x900U] = static_cast<uint8_t>(rd_u16(a, 0x1e2U));
      if (a[0x20U] == 1U && a[0x1d5U] == 0U) {
        void* task = CL_Fx_SpawnDisintegrateTask00491e50(a);
        a[0x1d5U] = (task != nullptr) ? 2U : 1U;
      }
      break;
    }
    default:
      a[0x1e10U] = 2U;
      if (a[0x1d5U] == 1U) {
        CL_Enemy_FreeAndDrop(a);
      }
      break;
  }
}

// 0x00449330
extern "C" void CL_CDECL CL_Enemy_VA_00449330(void* actor) {
  uint8_t* a = static_cast<uint8_t*>(actor);
  wr_u16(a, 0x1e08U, 0xffffU);
  (void)CL_Sound_PlayActorCatSe(4U, 0, reinterpret_cast<const float*>(a + 0x750U), a);
}

// ============================================================================
// R6-A2: Main ticks 0x00444640 (slot 0x16) and 0x00449580 (slot 0x18)
// ============================================================================

extern "C" uint8_t CL_CDECL CL_Unk004478b0(void* actor);                                   // 0x004478b0
extern "C" void    CL_CDECL CL_Boss_AllocDualWaveSpawners(void* actor);                    // 0x004497e0
extern "C" void    CL_CDECL CL_FxCleanup_FreeWork2(void* task_ptr);                        // 0x004938a0
extern "C" void*   CL_CDECL CL_FxTask_AllocRaw(int32_t prio, int32_t group, uint32_t id);  // 0x004ea140
extern "C" void    CL_CDECL CL_FxTask_FreeRaw(void* task);                                    // 0x004ea290
extern "C" void*   CL_CDECL CL_Handle_Resolve(uint32_t handle);                            // 0x004eb000
extern "C" void*   CL_CDECL CL_VfsPool_Alloc(uint32_t size, int32_t pool_id);              // 0x004ef540
extern "C" void    CL_CDECL CL_Enemy_SetBoneHitFlash004789f0(uint8_t* act, const int8_t* bones, uint8_t alpha); // 0x004789f0
extern "C" void    CL_CDECL CL_Gs_CacheReg(uint32_t val, int32_t idx);                                          // 0x00483950
extern "C" int32_t CL_CDECL CL_Gs_WriteReg(uint32_t reg, int32_t ctx, uint32_t lo, uint32_t hi, uintptr_t out_pkt); // 0x00484e30
extern "C" uint32_t CL_CDECL CL_D3D_PrepareAdditiveRenderState(void);                                           // 0x00485760
extern "C" uint32_t CL_CDECL CL_Fx_SetupSceneTransformAndLights004866a0(const float* world_mat, uint32_t unused_p2, const void* lights_ctx, uint32_t flags); // 0x004866a0
extern "C" void    CL_CDECL CL_Scene_RenderShadowModelWithMat004de180(void* model_v, const uint32_t* mat_in, int32_t alpha_i); // 0x004de180
extern "C" uint32_t CL_CDECL CL_Fx_DrawProjectedLine(const float* mvp, const float* pts2, const uint32_t* uvs2, const int32_t* rgba, float z_bias, uint32_t blend_preset); // 0x004ea490
extern "C" void    CL_CDECL CL_Mat4_SetRowsAddPosProxy(float* out, const float* m_in, const float* pos4);       // 0x004eb2c0
extern "C" void    CL_CDECL CL_Mat4_MulRevProxy(float* out, const float* a, const float* b);                    // 0x004eb2e0
extern "C" int32_t CL_CDECL CL_Math_Imin(int32_t a, int32_t b);                                                 // 0x004ebfb0
extern "C" int32_t CL_CDECL CL_Math_Imax(int32_t a, int32_t b);                                                 // 0x004ebfc0

static inline uint8_t* b008_menu_u8(uint32_t va) {
  if (va >= 0x00ad9b30U && va < 0x00ad9cf0U) {
    return reinterpret_cast<uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_MissionConfigWork, 0x00ad9b30)) +
           (va - 0x00ad9b30U);
  }
  if (va >= 0x00ad9f28U && va < 0x00adc030U) {
    return reinterpret_cast<uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_Player0Buf, 0x00ad9f28)) +
           (va - 0x00ad9f28U);
  }
  return reinterpret_cast<uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_MenuSlotData, 0x00ad2a38)) +
         (va - 0x00ad2a38U);
}

// 0x004789f0 (bounds 0x004789f0..0x00478a2f)
extern "C" void CL_CDECL CL_Enemy_SetBoneHitFlash004789f0(uint8_t* act, const int8_t* bones, uint8_t alpha) {
  act[0x1e46U] = static_cast<uint8_t>(act[0x1e46U] | 2U);                // 0x004789fc
  act[0x905U]  = static_cast<uint8_t>(act[0x905U] | 0x20U);              // 0x00478a03
  act[0x907U]  = alpha;                                                  // 0x00478a0a
  for (const int8_t* p = bones; *p >= 0; ++p) {                          // 0x00478a10..0x00478a2d
    uint8_t* bone = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x2e4U + static_cast<size_t>(*p) * 4U));
    if (bone != nullptr) {
      bone[0x1d5U] = static_cast<uint8_t>(bone[0x1d5U] | 0x20U);         // 0x00478a20
    }
  }
}

// 0x00444640 (bounds 0x00444640..0x00444675, slot 0x16 main tick)
extern "C" void CL_CDECL CL_Enemy_VA_00444640(void* actor) {
  uint8_t* a = static_cast<uint8_t*>(actor);
  const uint8_t d8 = a[0x1d8U];                                          // 0x00444646
  wr_u16(a, 0x1dfeU, 0U);                                                // 0x0044464c
  wr_u16(a, 0x1e00U, 0x7530U);                                           // 0x00444658
  if (d8 > 1U) return;                                                   // 0x00444661..0x00444666
  if (d8 == 0U) {
    a[0x1d8U] = 1U;                                                      // 0x00444667
  }
  CL_Enemy_TickCore_004779e0(a);                                         // 0x0044466f
}

namespace {

// 0x00592020..0x0059225f (144 dwords = 18 spheres)
static const uint32_t kSpheres_00592020[144] = {
  0x41400000U, 0xc1f00000U, 0x00000000U, 0x497423f0U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
  0x40c00000U, 0xc0c00000U, 0x40800000U, 0x497423f0U, 0x00000000U, 0x00000000U, 0x00000000U, 0x0000000aU,
  0x40a00000U, 0xc0e00000U, 0x41000000U, 0x497423f0U, 0x00000000U, 0x00000000U, 0x00000000U, 0x0000000bU,
  0x40a00000U, 0xc1200000U, 0x40800000U, 0x497423f0U, 0xc1300000U, 0x40a00000U, 0x00000000U, 0x0000000bU,
  0x40a00000U, 0xc1000000U, 0x40000000U, 0x497423f0U, 0xc1900000U, 0x41100000U, 0x00000000U, 0x0000000bU,
  0x40c00000U, 0xc0c00000U, 0x40800000U, 0x497423f0U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000007U,
  0x40a00000U, 0xc0e00000U, 0x41000000U, 0x497423f0U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000008U,
  0x40a00000U, 0xc1200000U, 0x40800000U, 0x497423f0U, 0x41300000U, 0x40a00000U, 0x00000000U, 0x00000008U,
  0x40a00000U, 0xc1000000U, 0x40000000U, 0x497423f0U, 0x41900000U, 0x41100000U, 0x00000000U, 0x00000008U,
  0x40c00000U, 0xc0c00000U, 0x40800000U, 0x497423f0U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000010U,
  0x40a00000U, 0xc0e00000U, 0x41000000U, 0x497423f0U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000011U,
  0x40a00000U, 0xc1200000U, 0x40800000U, 0x497423f0U, 0xc1300000U, 0x40a00000U, 0x00000000U, 0x00000011U,
  0x40a00000U, 0xc1000000U, 0x40800000U, 0x497423f0U, 0xc1900000U, 0x41000000U, 0x00000000U, 0x00000011U,
  0x40c00000U, 0xc0c00000U, 0x40800000U, 0x497423f0U, 0x00000000U, 0x00000000U, 0x00000000U, 0x0000000dU,
  0x40a00000U, 0xc0e00000U, 0x41000000U, 0x497423f0U, 0x00000000U, 0x00000000U, 0x00000000U, 0x0000000eU,
  0x40a00000U, 0xc1200000U, 0x40800000U, 0x497423f0U, 0x41300000U, 0x40a00000U, 0x00000000U, 0x0000000eU,
  0x40a00000U, 0xc1000000U, 0x40800000U, 0x497423f0U, 0x41900000U, 0x41000000U, 0x00000000U, 0x0000000eU,
  0x41100000U, 0xc1200000U, 0x41000000U, 0x497423f0U, 0x00000000U, 0x00000000U, 0x41200000U, 0x00000013U,
};

// 0x00680b70..0x00680daf (18 spheres)
static uint32_t s_B008Spheres_00680b70[144] = {};
// 0x0067e704 (flag set by 0x00435270)
static uint16_t s_Unk0067e704 = 0U;
// 0x00680b6a (shake timer), 0x00680db0 (sub-hit threshold), 0x005c358c (shake sign)
static int16_t  s_Unk00680b6a = 0;
static int8_t   s_Unk00680db0 = 0;
static int32_t  s_Unk005c358c = 1;

// 0x005c3420, 0x005c3428, 0x005c3430 (difficulty-indexed B008 tuning tables)
static const int8_t kB008Hits_005c3420[8]  = { 6, 10, 14, 18, 22, 0, 0, 0 };
static const int8_t kB008Div_005c3428[8]   = { 15, 24, 30, 30, 36, 0, 0, 0 };
static const int8_t kB008Pct_005c3430[8]   = { 10, 20, 30, 30, 30, 0, 0, 0 };

// 0x00435270 (bounds 0x00435270..0x0043527d)
static void cl_b008_set_flag_00435270(int32_t v) {
  s_Unk0067e704 = static_cast<uint16_t>(v & 1);
}

// 0x004bfd00 (bounds 0x004bfd00..0x004bfd2e)
static void cl_fx_init_004bfd00(uint8_t* t) {
  (void)CL_Handle_Resolve(rd_u32(t, 0xd0U));                              // 0x004bfd13 -> 0x004eb000
  uint8_t* work = cl_ptr32_decode<uint8_t>(rd_u32(t, 0xecU));
  if (work != nullptr) {
    wr_u32(work, 0x00U, 0U);                                             // 0x004bfd1b
    wr_u32(work, 0x04U, 0U);                                             // 0x004bfd21
  }
  t[0x14U] = 1U;                                                         // 0x004bfd28
}

// 0x004bfd30 (bounds 0x004bfd30..0x004bfd78)
static void cl_fx_tick_004bfd30(uint8_t* t) {
  (void)t;
  if (CL_GLOBAL_VAR(uint32_t, g_GameUpdatePhase, 0x00acad58) == 0U) {    // 0x004bfd3a
    // 0x004bfd60 -> 0x004bfd80 (-> 0x004bfdc0 visual aura particles), 0x004bfd6f -> 0x004c23c0 (draw)
    static uint32_t s_FxCounter_0095c1a8 = 0U;
    s_FxCounter_0095c1a8 += 1U;                                          // 0x004bfd68
    (void)s_FxCounter_0095c1a8;
  }
}

// 0x004bfcb0 (FX task tick for 0x004bfc50; visual aura task)
static void CL_CDECL cl_fx_tick_004bfcb0(void* task_v) {
  uint8_t* t = static_cast<uint8_t*>(task_v);
  switch (t[0x14U]) {
    case 0U: cl_fx_init_004bfd00(t); break;                              // 0x004bfcc6 -> 0x004bfd00
    case 1U: cl_fx_tick_004bfd30(t); break;                              // 0x004bfcd0 -> 0x004bfd30
    case 2U: t[0x14U] = 3U; break;
    case 3U: CL_FxTask_FreeRaw(t); break;
    default: break;
  }
}

// 0x004bfc50 (bounds 0x004bfc50..0x004bfca7)
static void* cl_b008_spawn_fx_004bfc50(uint8_t* act) {
  uint8_t* t = static_cast<uint8_t*>(CL_FxTask_AllocRaw(-1, 1, 0x2aU));  // 0x004bfc57
  if (t == nullptr) return nullptr;
  void* work = CL_VfsPool_Alloc(0xfd40U, 2);                             // 0x004bfc6e
  wr_u32(t, 0xecU, cl_ptr32_encode(work));                               // 0x004bfc76
  if (work == nullptr) {                                                 // 0x004bfc7c
    CL_FxTask_FreeRaw(t);                                                   // 0x004bfc81
    return nullptr;
  }
  wr_u32(t, 0x00U, cl_ptr32_encode(reinterpret_cast<const void*>(&cl_fx_tick_004bfcb0)));     // 0x004bfc91
  wr_u32(t, 0x04U, cl_ptr32_encode(reinterpret_cast<const void*>(&CL_FxCleanup_FreeWork2)));  // 0x004bfc97
  wr_u32(t, 0xd0U, rd_u32(act, 0U));                                     // 0x004bfca0
  return t;
}

// 0x00449790 (bounds 0x00449790..0x004497b5)
static void cl_b008_init_fx_00449790(uint8_t* act) {
  void* t = cl_b008_spawn_fx_004bfc50(act);                              // 0x00449796
  wr_u32(act, 0x1ed4U, cl_ptr32_encode(t));                              // 0x0044979e
  wr_u16(act, 0x1ed8U, 0xffffU);                                         // 0x004497a4
  act[0x1edaU] = 0U;                                                     // 0x004497ad
}

// 0x004497c0 (bounds 0x004497c0..0x004497d5)
static void cl_b008_clear_work_004497c0(uint8_t* act) {
  std::memset(act + 0x1e88U, 0, 0x15U * 4U);                             // 0x004497c5..0x004497d2
}

// 0x00449300 (bounds 0x00449300..0x00449322, post-anim callback)
static void CL_CDECL cl_b008_post_anim_00449300(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  uint8_t* b = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x2f8U));            // 0x00449304
  if (b != nullptr) {
    const uint32_t v = rd_u32(act, 0x1eb8U);                             // 0x0044930a
    wr_u32(b, 0x10U, v);                                                 // 0x00449310
    wr_u32(b, 0x90cU, v);                                                // 0x0044931c
  }
}

// 0x00449ae0 (bounds 0x00449ae0..0x00449b87)
static void cl_b008_tick_jaw_00449ae0(uint8_t* act) {
  if (b008_menu_u8(0x00ad6384U)[0] != 0U) return;                        // 0x00449ae0..0x00449aec
  CL_Deferred_QueuePush(&cl_b008_post_anim_00449300, act);               // 0x00449af8
  const uint8_t mode = act[0x1ebcU];                                     // 0x00449afd
  const int32_t dir = (mode == 1U) ? -1 : 1;                             // 0x00449b06..0x00449b11
  float ang = rd_f32(act, 0x1eb8U) + static_cast<float>(dir) * 0.02f;    // 0x00449b19..0x00449b23
  wr_f32(act, 0x1eb8U, ang);                                             // 0x00449b29
  if (mode == 1U && ang < -0.785398185f) {                               // 0x00449b2f..0x00449b3b
    wr_u32(act, 0x1eb8U, 0xbf490fdbU);                                   // 0x00449b3d
    act[0x18cU] = static_cast<uint8_t>(act[0x18cU] & 0xeeU);             // 0x00449b4d (-0x12)
    return;
  }
  if (mode == 0U && ang > 0.0f) {                                        // 0x00449b59..0x00449b68
    wr_u32(act, 0x1eb8U, 0U);                                            // 0x00449b6a
    act[0x18cU] = static_cast<uint8_t>(act[0x18cU] | 0x11U);             // 0x00449b7a
  }
}

// 0x00449870 (bounds 0x00449870..0x00449ada)
static void cl_b008_update_sensors_00449870(uint8_t* act) {
  const float* p0_pos = reinterpret_cast<const float*>(b008_menu_u8(0x00ada678U));
  float diff[4]{};
  CL_Vec4_SubProxy(diff, reinterpret_cast<const float*>(act + 0x750U), p0_pos); // 0x0044988b
  diff[1] = 0.0f;                                                        // 0x00449894
  float dy = 1.57079637f;                                                // 0x0044994d
  if (CL_Vec3_LengthProxy(diff) > 1.0f) {                                // 0x0044989d..0x004498b0
    dy = CL_Vec3_Atan2XZ(diff) - rd_f32(act, 0x744U);
    if (dy > 3.14159274f) {
      dy -= 6.28318548f;
    } else if (dy < -3.14159274f) {
      dy += 6.28318548f;
    }
  }
  diff[0] = 0.0f;                                                        // 0x00449959
  const float dz_len = CL_Vec3_LengthProxy(diff);                        // 0x00449962
  uint8_t flags = 0U;                                                    // 0x0044996b
  if (p0_pos[2] > 178.0f || p0_pos[2] < -15.0f) {                        // 0x00449975..0x00449999
    flags = 1U;
  }
  if (dz_len > 16.0f && dz_len < 48.0f) {                                // 0x004499a2..0x004499ba
    flags |= 0x10U;
  }
  if (dz_len > 48.0f) {                                                  // 0x004499c3..0x004499ce
    flags |= 0x20U;
  }
  if (CL_Math_Fabs(dy) < 1.57079637f) {                                  // 0x004499dc..0x004499ef
    flags |= 0x02U;
  }
  if (CL_Math_Fabs(dy) >= 1.57079637f) {                                 // 0x004499f9..0x00449a0c
    flags |= 0x04U;
  }
  if (dz_len < 16.0f) {                                                  // 0x00449a15..0x00449a24
    flags |= 0x08U;
  }
  if (p0_pos[0] < 51.0f) {                                               // 0x00449a2d..0x00449a42
    flags |= (rd_f32(act, 0x744U) < -1.57079637f) ? 0x40U : 0x80U;       // 0x00449a44..0x00449a63
  }
  if (p0_pos[0] > 77.0f) {                                               // 0x00449a69..0x00449a7a
    flags |= (rd_f32(act, 0x744U) < -1.57079637f) ? 0x80U : 0x40U;       // 0x00449a7c..0x00449a9b
  }
  act[0x1eceU] = flags;
  for (uint32_t i = 0U; i < 8U; ++i) {                                   // 0x00449aae..0x00449acc
    wr_u16(act, 0x2d2U + i * 2U, ((flags & (1U << i)) != 0U) ? 1U : 0U);
  }
}

// 0x00449ea0 (bounds 0x00449ea0..0x00449f0f)
static void cl_b008_tick_shake_00449ea0(uint8_t* act) {
  if (s_Unk00680b6a <= 0 || act[0x1ec0U] == 3U) {                        // 0x00449ea0..0x00449eb5
    s_Unk00680b6a = 0;
    return;
  }
  s_Unk00680b6a = static_cast<int16_t>(s_Unk00680b6a - 1);               // 0x00449ebc
  wr_f32(act, 0x754U, rd_f32(act, 0x754U) + static_cast<float>(s_Unk005c358c * 3)); // 0x00449ec3..0x00449ed4
  s_Unk005c358c = (s_Unk005c358c == 1) ? -1 : 1;                         // 0x00449eda..0x00449ef1
  if (s_Unk00680b6a == 0) {                                              // 0x00449ef7
    wr_u32(act, 0x754U, rd_u32(act, 0x1eb0U));                           // 0x00449ef9..0x00449eff
  }
}

// 0x00449b90 (bounds 0x00449b90..0x00449e9e)
static int32_t cl_b008_tick_arms_00449b90(uint8_t* act) {
  uint8_t is_legion_atk = 0xffU;                                         // 0x00449b9b
  const int16_t hit_l = rd_i16(act, 0x1a6U);                             // 0x00449b9e
  const int16_t hit_r = rd_i16(act, 0x1a8U);                             // 0x00449bb3
  const int16_t old_l = rd_i16(act, 0x1ec4U);                            // 0x00449ba5
  const int16_t old_r = rd_i16(act, 0x1ec6U);                            // 0x00449bac
  if (hit_l != 0 || hit_r != 0) {                                        // 0x00449bba..0x00449bd0
    is_legion_atk = 0U;
    const uint8_t* atk = static_cast<const uint8_t*>(CL_Handle_Resolve(rd_u32(act, 0x158U))); // 0x00449bdf
    if (atk != nullptr && atk[0x1eU] == 1U) {                            // 0x00449be7..0x00449bef
      is_legion_atk = 1U;
    }
    CL_Sound_PlaySe(0x70a00, 0x7f, -1, -1);                           // 0x00449bfd
    s_Unk00680b6a = ((act[0x1ecfU] & 2U) != 0U) ? -1 : 8;                // 0x00449c02..0x00449c18
    if (hit_l > 0 && act[0x1ec0U] != 1U) {                               // 0x00449c21..0x00449c2d
      if (is_legion_atk != 0U) {
        act[0x1ed0U] = static_cast<uint8_t>(act[0x1ed0U] + 1U);
        if (static_cast<int32_t>(act[0x1ed0U]) > static_cast<int32_t>(s_Unk00680db0)) { // 0x00449c4f
          wr_i16(act, 0x1ec4U, static_cast<int16_t>(rd_i16(act, 0x1ec4U) + 1));
          act[0x1ed0U] = 0U;
        }
      } else {
        wr_i16(act, 0x1ec4U, static_cast<int16_t>(rd_i16(act, 0x1ec4U) + 1));
      }
    }
  }
  if (hit_r > 0 && act[0x1ec0U] != 2U) {                                 // 0x00449c6c..0x00449c78
    if (is_legion_atk != 0U) {
      act[0x1ed1U] = static_cast<uint8_t>(act[0x1ed1U] + 1U);
      if (static_cast<int32_t>(act[0x1ed1U]) > static_cast<int32_t>(s_Unk00680db0)) { // 0x00449c9a
        wr_i16(act, 0x1ec6U, static_cast<int16_t>(rd_i16(act, 0x1ec6U) + 1));
        act[0x1ed1U] = 0U;
      }
    } else {
      wr_i16(act, 0x1ec6U, static_cast<int16_t>(rd_i16(act, 0x1ec6U) + 1));
    }
  }
  const uint8_t phase = act[0x1ec0U];                                    // 0x00449cb4
  if (phase == 3U) {
    wr_u16(act, 0x1ec6U, 0U);
    wr_u16(act, 0x1ec4U, 0U);
  }
  const int8_t thr_b = static_cast<int8_t>(CL_GLOBAL_VAR(uint32_t, g_Unk00680b68, 0x00680b68));
  const int32_t thr = static_cast<int32_t>(thr_b);
  const uint8_t lock_flags = act[0x1ecfU];                               // 0x00449ccc
  if ((lock_flags & 1U) != 0U) {
    if (phase == 2U && static_cast<int32_t>(rd_u16(act, 0x1ec4U)) >= thr) {
      wr_i16(act, 0x1ec4U, static_cast<int16_t>(thr - 1));
    }
    if (phase == 1U && static_cast<int32_t>(rd_u16(act, 0x1ec6U)) >= thr) {
      wr_i16(act, 0x1ec6U, static_cast<int16_t>(thr - 1));
    }
  }
  if ((lock_flags & 2U) != 0U) {
    if (static_cast<int32_t>(rd_u16(act, 0x1ec4U)) >= thr) {
      wr_i16(act, 0x1ec4U, static_cast<int16_t>(thr - 1));
    }
    if (static_cast<int32_t>(rd_u16(act, 0x1ec6U)) >= thr) {
      wr_i16(act, 0x1ec6U, static_cast<int16_t>(thr - 1));
    }
  }
  if (hit_l != 0 && thr != 0) {                                          // 0x00449d7c..0x00449db9
    const int8_t bones_l[3] = { 0x0a, 0x0b, -1 };
    const int32_t alpha = 0xff - (static_cast<int32_t>(rd_u16(act, 0x1ec4U)) * 0xff) / thr;
    CL_Enemy_SetBoneHitFlash004789f0(act, bones_l, static_cast<uint8_t>(alpha));
  }
  if (hit_r != 0 && thr != 0) {                                          // 0x00449dc2..0x00449dff
    const int8_t bones_r[3] = { 0x07, 0x08, -1 };
    const int32_t alpha = 0xff - (static_cast<int32_t>(rd_u16(act, 0x1ec6U)) * 0xff) / thr;
    CL_Enemy_SetBoneHitFlash004789f0(act, bones_r, static_cast<uint8_t>(alpha));
  }
  const int16_t body_hit = rd_i16(act, 0x1a4U);                          // 0x00449e02
  if (body_hit > 0) {
    wr_i16(act, 0x1ec2U, static_cast<int16_t>(rd_i16(act, 0x1ec2U) + 1));
  }
  wr_i16(act, 0x1ec8U, static_cast<int16_t>(rd_i16(act, 0x1ec8U) + body_hit));
  wr_i16(act, 0x1ecaU, static_cast<int16_t>(rd_i16(act, 0x1ecaU) + rd_i16(act, 0x1aaU)));
  wr_u16(act, 0x1a6U, 0U);
  wr_u16(act, 0x1a8U, 0U);
  wr_u16(act, 0x1a4U, 0U);
  wr_u16(act, 0x1aaU, 0U);
  // 0x00449e4f: call dword ptr [4*edx + 0x5c357c] -> 0,1,2: act[0x1ebc]=0; CL_Unk004478b0(act); 3: ret
  if (act[0x1ec0U] <= 2U) {
    act[0x1ebcU] = 0U;
    (void)CL_Unk004478b0(act);
  }
  if (static_cast<int32_t>(old_l) < static_cast<int32_t>(rd_u16(act, 0x1ec4U))) return 1; // 0x00449e56..0x00449e69
  if (static_cast<int32_t>(old_r) < static_cast<int32_t>(rd_u16(act, 0x1ec6U))) return 1; // 0x00449e6b..0x00449e7b
  return 0;
}

// 0x00449f10 (bounds 0x00449f10..0x00449f7a)
static void cl_b008_try_counter_00449f10(uint8_t* act) {
  if (act[0x1ec0U] != 0U || act[0x1df7U] == 0x10U) return;               // 0x00449f15..0x00449f26
  const int32_t r = static_cast<int32_t>(CL_Rand16() & 0xfffU);          // 0x00449f29..0x00449f38
  const uint8_t diff = b008_menu_u8(0x00ad9b39U)[0];                     // 0x00449f33
  const int32_t thresh = (static_cast<int32_t>(kB008Pct_005c3430[diff & 7U]) << 12) / 100; // 0x00449f3e..0x00449f57
  if (r < thresh) {                                                      // 0x00449f59
    act[0x1df9U] = 0x10U;                                                // 0x00449f61
    CL_Actor_SetState(act, 0x10U);                                       // 0x00449f68
  }
}

}  // namespace

// 0x00449580 (bounds 0x00449580..0x0044978a, slot 0x18 B008 main tick)
extern "C" void CL_CDECL CL_Enemy_VA_00449580(void* actor) {
  uint8_t* a = static_cast<uint8_t*>(actor);
  const uint8_t d8 = a[0x1d8U];
  if (d8 == 0U) {
    a[0x1e13U] = 0U;                                                     // 0x0044967e
    a[0x1df6U] = 0U;                                                     // 0x00449685
    std::memcpy(s_B008Spheres_00680b70, kSpheres_00592020, sizeof(kSpheres_00592020)); // 0x0044966f..0x0044968d
    a[0x1e21U] = 0x12U;                                                  // 0x0044968f
    wr_u32(a, 0x1e28U, cl_ptr32_encode(s_B008Spheres_00680b70));         // 0x00449696
    cl_b008_clear_work_004497c0(a);                                      // 0x004496a0
    const uint8_t diff = b008_menu_u8(0x00ad9b39U)[0];                   // 0x004496ad
    const int8_t hits_thr = kB008Hits_005c3420[diff & 7U];               // 0x004496ba
    const int8_t div_thr  = kB008Div_005c3428[diff & 7U];                // 0x004496c0
    CL_GLOBAL_VAR(uint32_t, g_Unk00680b68, 0x00680b68) =
        (CL_GLOBAL_VAR(uint32_t, g_Unk00680b68, 0x00680b68) & 0xffffff00U) |
        static_cast<uint8_t>(hits_thr);                                  // 0x004496c6
    s_Unk00680db0 = div_thr;                                             // 0x004496cc
    const uint64_t fl = CL_Stage_EvalFloor(
        reinterpret_cast<float*>(a + 0x234U),
        reinterpret_cast<const float*>(a + 0x750U));                     // 0x004496d2
    wr_u32(a, 0x1de8U, static_cast<uint32_t>(fl & 0xffffffffULL));       // 0x004496dd
    wr_u32(a, 0x1decU, static_cast<uint32_t>(fl >> 32U));                // 0x004496e4
    (void)CL_Vec3_SetLen(reinterpret_cast<float*>(a + 0x234U),
                         reinterpret_cast<const float*>(a + 0x234U), 1.0f); // 0x004496ea
    const float y = rd_f32(a, 0x240U) - 30.0f;                           // 0x004496f1..0x004496f7
    wr_f32(a, 0x754U, y);                                                // 0x004496fe
    wr_f32(a, 0x1eb0U, y);                                               // 0x00449704
    wr_f32(a, 0x750U, 64.0f);                                            // 0x0044970a
    wr_f32(a, 0x1eb4U, 64.0f);                                           // 0x00449710
    CL_Boss_AllocDualWaveSpawners(a);                                    // 0x0044971a
    wr_u16(a, 0x1a6U, 0U);                                               // 0x00449725
    wr_u16(a, 0x1a8U, 0U);
    wr_u16(a, 0x1a4U, 0U);
    wr_u16(a, 0x1aaU, 0U);
    a[0x18cU] = static_cast<uint8_t>((a[0x18cU] & 0xf1U) | 0x11U);       // 0x0044972c..0x00449745
    const int16_t init_arm = static_cast<int16_t>(static_cast<int32_t>(hits_thr) - 2);
    wr_i16(a, 0x1ec4U, init_arm);                                        // 0x00449757
    wr_i16(a, 0x1ec6U, init_arm);                                        // 0x00449769
    cl_b008_init_fx_00449790(a);                                         // 0x00449770
    a[0x1d8U] = static_cast<uint8_t>(a[0x1d8U] + 1U);                    // 0x00449780
    return;                                                              // 0x0044978a (no fallthrough)
  }
  if (d8 != 1U) return;                                                  // 0x0044959a
  wr_u16(a, 0x1dfeU, 0U);                                                // 0x004495a2
  wr_u16(a, 0x1e00U, 0x7530U);                                           // 0x004495a9
  CL_Enemy_TickCore_004779e0(a);                                         // 0x004495b2
  uint8_t* sph_base = cl_ptr32_decode<uint8_t>(rd_u32(a, 0x1e28U));      // 0x004495b7
  const uint32_t cnt = a[0x1e21U];                                       // 0x004495bd
  const float* pos = reinterpret_cast<const float*>(a + 0x750U);         // 0x004495eb
  for (uint32_t i = 0U; i < cnt; ++i) {                                  // 0x004495ce..0x00449603
    const uint32_t bone_idx = kSpheres_00592020[i * 8U + 7U];
    const uint8_t* bone = cl_ptr32_decode<const uint8_t>(rd_u32(a, 0x2e4U + bone_idx * 4U));
    CL_TempMat_Load(bone + 0xc0U);
    float* dst = reinterpret_cast<float*>(sph_base + 0x10U + i * 0x20U);
    CL_TempMat_TransformVec3Mat(dst, reinterpret_cast<const float*>(&kSpheres_00592020[i * 8U + 4U]));
    CL_Vec4_SubProxy(dst, dst, pos);
  }
  cl_b008_set_flag_00435270(static_cast<int8_t>(a[0x1ebcU]));            // 0x0044960d
  if (a[0x1df7U] == 0x10U && a[0x1df9U] == 0U) return;                   // 0x0044961b..0x00449627
  cl_b008_tick_jaw_00449ae0(a);                                          // 0x0044962e
  if (rd_i16(a, 0x1e0cU) <= 0) return;                                   // 0x00449636..0x0044963e
  cl_b008_update_sensors_00449870(a);                                    // 0x00449645
  cl_b008_tick_shake_00449ea0(a);                                        // 0x0044964b
  if (cl_b008_tick_arms_00449b90(a) != 0) {                              // 0x00449651..0x0044965b
    cl_b008_try_counter_00449f10(a);                                     // 0x00449662
  }
}

// ============================================================================
// B008 (Final Boss Azrail, slot 0x18) custom body & core render hook
// 0x005c1854 -> { 0, 0, 0, 0x00435280 }
// Renders sub-model 4 (translucent body/torso at bone 2) + core glow rays.
// ============================================================================
static uint8_t s_B008LightsCtx_0067e420[0x2e4U] = {};
static int16_t s_Unk0067e706 = 0;

// 0x004356f0 (bounds 0x004356f0..0x0043587d)
static void cl_b008_draw_body_004356f0(
    uint8_t* act, int32_t /*alpha_in*/, int32_t bone_idx, int32_t mdl_idx,
    int32_t /*unused*/, int32_t draw_mode) {
  if ((act[0x903U] & 0xfeU) == 0U) return;
  CL_Gs_CacheReg(2U, draw_mode);
  const uint8_t* bone = cl_ptr32_decode<const uint8_t>(
      rd_u32(act, 0x2e4U + static_cast<size_t>(bone_idx) * 4U));
  void* mdl = cl_ptr32_decode<void>(
      rd_u32(act, 0x2008U + static_cast<size_t>(mdl_idx) * 4U));
  if (bone == nullptr || mdl == nullptr) return;

  CL_Fx_SetupSceneTransformAndLights004866a0(
      reinterpret_cast<const float*>(bone + 0xc0U), 0U, s_B008LightsCtx_0067e420, 0U);
  (void)CL_Gs_WriteReg(0x1aU, 0, 0U, 0U, 0U);
  (void)CL_Gs_WriteReg(0x1bU, 0, 0x7cU, 0U, 0U);
  (void)CL_Gs_WriteReg(0x47U, 0, 0x51000U, 0U, 0U);
  const uint32_t half_a = static_cast<uint32_t>(act[0x903U] >> 1);
  (void)CL_Gs_WriteReg(0x42U, 0, 0x64U, half_a, 0U);
  (void)CL_Gs_WriteReg(0x06U, 0, 0xdd30b900U, 0x20072801U, 0U);  // tbp=0x3900 -> g_EnvTexHandle
  (void)CL_Gs_WriteReg(0x3dU, 0, 0x00f0e0f0U, 0U, 0U);
  CL_Scene_RenderShadowModelWithMat004de180(
      mdl, reinterpret_cast<const uint32_t*>(bone + 0xc0U), static_cast<int32_t>(half_a));
}

// 0x00435880 (bounds 0x00435880..0x004358ca)
static void cl_b008_restore_gs_00435880(void) {
  (void)CL_D3D_PrepareAdditiveRenderState();
  (void)CL_Gs_WriteReg(0x1aU, 0, 1U, 0U, 0U);
  (void)CL_Gs_WriteReg(
      0x3dU, 0,
      CL_GLOBAL_VAR(uint32_t, g_FogColorCur, 0x00ad03e0),
      CL_GLOBAL_VAR(uint32_t, g_FogColorAlt, 0x00ad03e4),
      0U);
}

// 0x00435400 (bounds 0x00435400..0x004356e7)
static void cl_b008_draw_core_flare_00435400(
    const float* center4, int32_t alpha_in, int32_t scale_90c) {
  (void)CL_Gs_WriteReg(0x06U, 0, 0xe9343700U, 0x2006a701U, 0U);  // tbp=0x3700 -> FX atlas
  (void)CL_Gs_WriteReg(0x08U, 0, 0x005fd60aU, 0x7cU, 0U);
  (void)CL_Gs_WriteReg(0x42U, 0, 0x48U, 0x80U, 0U);
  (void)CL_Gs_WriteReg(0x47U, 0, 0x71001U, 0U, 0U);

  const uint8_t* cam = cl_ptr32_decode<const uint8_t>(
      CL_GLOBAL_VAR(uint32_t, g_ActiveCameraPtr, 0x00ad6408));
  if (cam == nullptr) {
    (void)CL_D3D_PrepareAdditiveRenderState();
    return;
  }

  static const float kPts[4][8] = {
    { -10.0f, -10.0f, 0.0f, 1.0f,  0.0f, 0.0f, 0.0f, 1.0f },
    {  10.0f, -10.0f, 0.0f, 1.0f,  0.0f, 0.0f, 0.0f, 1.0f },
    { -10.0f,  10.0f, 0.0f, 1.0f,  0.0f, 0.0f, 0.0f, 1.0f },
    {  10.0f,  10.0f, 0.0f, 1.0f,  0.0f, 0.0f, 0.0f, 1.0f },
  };
  static const uint32_t kUvs[8] = {
    0x3eb04000U, 0x3b800000U, 0x3f800000U, 0x00000000U,
    0x3ebfc000U, 0x3e7c0000U, 0x3f800000U, 0x00000000U,
  };

  const int32_t a = (((alpha_in << 7) / 255) * scale_90c) >> 7;
  const int32_t rgba[8] = { 0x40, 0x60, 0x60, a, 0x40, 0x60, 0x60, a };

  float m_world[16] = {};
  float mvp[16] = {};
  CL_Mat4_SetRowsAddPosProxy(m_world, reinterpret_cast<const float*>(cam + 0x1f0U), center4);
  CL_Mat4_MulRevProxy(mvp, reinterpret_cast<const float*>(cam + 0xf0U), m_world);

  for (int32_t i = 0; i < 4; ++i) {
    (void)CL_Fx_DrawProjectedLine(mvp, kPts[i], kUvs, rgba, -7.0f, 0x56U);
  }
  (void)CL_D3D_PrepareAdditiveRenderState();
}

// 0x00435280 FUN_00435280 (CL_B008_RenderHook_00435280)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_B008_RenderHook_00435280(
    void* actor, int32_t draw_mode, int32_t /*hook_idx*/) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  const uint8_t* bone2 = cl_ptr32_decode<const uint8_t>(rd_u32(act, 0x2ecU));
  float center4[4] = { 0.0f, -3.0f, 0.0f, 1.0f };
  if (bone2 != nullptr) {
    CL_Fx_Vec3TransformCoordMat(center4, reinterpret_cast<const float*>(bone2 + 0xc0U), center4);
  }

  if (s_Unk0067e704 != 0U) {
    s_Unk0067e706 = static_cast<int16_t>(CL_Math_Imin(0x80, static_cast<int32_t>(s_Unk0067e706) + 2));
  } else {
    s_Unk0067e706 = static_cast<int16_t>(CL_Math_Imax(0, static_cast<int32_t>(s_Unk0067e706) - 2));
  }

  int32_t si = (static_cast<int32_t>(act[0x903U]) * static_cast<int32_t>(s_Unk0067e706)) >> 7;
  if (si != 0) {
    const uint32_t fc = rd_u32(b008_menu_u8(0x00ad6140U), 0U) & 0x3fU;
    const float ang = static_cast<float>(fc) * 6.283185482f * 0.015625f;
    si = static_cast<int32_t>(std::sinf(ang) * static_cast<float>(si >> 3) + static_cast<float>(si));
  }

  cl_b008_draw_body_004356f0(act, si, 2, 4, 0, draw_mode);
  cl_b008_restore_gs_00435880();
  if (si != 0) {
    cl_b008_draw_core_flare_00435400(center4, si, static_cast<int32_t>(act[0x90cU]));
  }
}
