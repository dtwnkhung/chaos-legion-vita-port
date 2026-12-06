// Clean C++ decompilation of Boss B009 / B010 / B012 + E046 AI / sp_disp
// handlers (packet g4_boss_c.txt) for Chaos Legion.
// @file cl_boss_handlers_c.cpp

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

// --- External engine APIs ---------------------------------------------------
extern "C" uint32_t CL_CDECL CL_Enemy_InitSmokeDebris004368f0(uint32_t handle);                 // 0x004368f0
extern "C" void     CL_CDECL CL_Boss_TickAmbientSeTimers(void* actor);                          // 0x00441fd0
extern "C" void     CL_CDECL CL_Unk00442070(int32_t val);                                       // 0x00442070
extern "C" void     CL_CDECL CL_Unk0044c6a0(void* actor, int32_t flag);                         // 0x0044c6a0
extern "C" void     CL_CDECL CL_Enemy_ExplodeAndFree0044c770(void* actor_ptr);                  // 0x0044c770
extern "C" uint32_t CL_CDECL CL_Unk0044cc50(void* actor);                                       // 0x0044cc50
extern "C" void     CL_CDECL CL_Boss_IdleState0044d3f0(uint8_t* actor);                         // 0x0044d3f0
extern "C" void     CL_CDECL CL_Enemy_ReleaseSubSlot0044d4e0(uint8_t* param_1, int32_t param_2); // 0x0044d4e0
extern "C" void     CL_CDECL CL_Unk0044d530(void* actor, uint8_t a, uint16_t b);               // 0x0044d530
extern "C" void     CL_CDECL CL_Unk0044d930(void);                                              // 0x0044d930
extern "C" void     CL_CDECL CL_Boss_AllocWaveSpawnerSlot(void* actor, int32_t slot_idx);       // 0x0044d970
extern "C" void     CL_CDECL CL_Unk0044da10(void* actor, uint8_t val);                          // 0x0044da10
extern "C" void     CL_CDECL CL_Boss_PhaseMachine0044da20(void* actor);                         // 0x0044da20
extern "C" void     CL_CDECL CL_Boss_TickPhaseController0044e050(uint8_t* actor);               // 0x0044e050
extern "C" void     CL_CDECL CL_Enemy_TickCore_004779e0(uint8_t* act);                          // 0x004779e0
extern "C" uint32_t CL_CDECL CL_FxTask_SpawnShockwaveDistort(const uint32_t* owner, const float* pos4, float radius, uint32_t p4, uint32_t p5, uint32_t dur); // 0x004b2e60
extern "C" void     CL_CDECL CL_Alg_SetGroup(void* actor, uint32_t grp_idx);                    // 0x004fd960
extern "C" void*    CL_CDECL CL_WaveSpawner_Alloc(void);                                        // 0x00506e20
extern "C" void     CL_CDECL CL_Player_SpawnAt(void* actor_obj, const float* pos4, const float* rot4); // 0x0047a7b0
extern "C" void     CL_CDECL CL_Actor_SetState(void* actor_obj, uint8_t new_state);             // 0x0047e810
extern "C" void     CL_CDECL CL_Player_ResetComboState(void* actor_obj);                        // 0x0047e8c0
extern "C" void     CL_CDECL CL_Player_StepVel(void* actor_obj);                                // 0x0047e8f0
extern "C" void     CL_CDECL CL_Player_ApplyVelFromYaw(void* actor_obj);                        // 0x0047e9c0
extern "C" void     CL_CDECL CL_Player_ApplyVelThunk(void* actor_obj);                          // 0x0047eab0
extern "C" void     CL_CDECL CL_Unk0047eb80(void* actor, float dur, float height, const float* target_pos); // 0x0047eb80
extern "C" void     CL_CDECL CL_Player_ZeroVel(void* actor_obj);                                // 0x0047ef50
extern "C" uint32_t CL_CDECL CL_Player_CheckFall(void* actor_obj);                              // 0x0047fa90
extern "C" void     CL_CDECL CL_Actor_ResetMotionFields(uint8_t* act);                          // 0x00480430
extern "C" uint32_t CL_CDECL CL_Sound_PlayActorCatSe(uint32_t cat, int32_t idx, const float* pos, void* actor_obj); // 0x00480d90
extern "C" void     CL_CDECL CL_Sound_TickIdleSeTimer(void* actor);                             // 0x00481740
extern "C" void     CL_CDECL CL_Sound_PlayActorBoneSe(uint32_t se_id, void* actor_obj, int32_t bone_idx, uint32_t flags_arg); // 0x004822d0
extern "C" void     CL_CDECL CL_Fx_SpawnAuraSmokeTask00490330(void* actor_v, uint16_t duration); // 0x00490330
extern "C" void     CL_CDECL CL_Fx_SpawnScaledExplosion00495c20(const float* pos4, float scale);  // 0x00495c20
extern "C" void*    CL_CDECL CL_Fx_SpawnE047Portal(const float* pos4, void* owner_actor);       // 0x00496ab0
extern "C" void     CL_CDECL CL_Fx_CreateSoulCrest(void* actor_obj);                            // 0x004a1b00
extern "C" void*    CL_CDECL CL_Fx_SpawnShockwave(const float* pos4);                           // 0x004a61e0
extern "C" void     CL_CDECL CL_Proj_SpawnGrowOrb(const uint32_t* owner, const uint32_t* pos4, int32_t slot_id); // 0x004a7cd0
extern "C" void     CL_CDECL CL_Enemy_SpReturnIdle(void* actor);                                // 0x0047dad0
extern "C" void     CL_CDECL CL_Camera_AddShake(int32_t slot_idx, const float* pos4, float radius, float freq, float amp, int16_t dur, float falloff); // 0x004e78a0
extern "C" void     CL_CDECL CL_Cam_AddShakeActorPos(void* actor, float amp, int32_t dur);      // 0x004e7af0
extern "C" void*    CL_CDECL CL_Handle_Resolve(uint32_t handle);                                // 0x004eb000
extern "C" uint32_t CL_CDECL CL_Cpc_SetMotionClip(void* actor_obj, uint32_t motion_id);         // 0x004efb60
extern "C" uint8_t  CL_CDECL CL_Cpc_SetMotionClipBlend(void* actor_obj, uint32_t motion_id, uint32_t blend_frames); // 0x004f00e0
extern "C" void     CL_CDECL CL_Cpc_EnableLayer(void* skel_block, uint32_t layer);              // 0x004f0c20
extern "C" uint32_t CL_CDECL CL_Cpc_DisableLayer(void* skel_block, uint32_t layer);             // 0x004f0c40
extern "C" void     CL_CDECL CL_Vec4_FromYawXZ(float* out4, float yaw);                         // 0x004fcb60
extern "C" float    CL_CDECL CL_Vec3_Atan2DeltaXZ(const float* from, const float* to);          // 0x004fcba0
extern "C" float    CL_CDECL CL_Vec3_SetLen(float* out4, const float* in4, float target_len);   // 0x004fcbd0
extern "C" float    CL_CDECL CL_Vec3_DistXZSq(const float* a, const float* b);                  // 0x004fcc60
extern "C" void     CL_CDECL CL_TempMat_Load(const void* src);                                  // 0x004fcd50
extern "C" void     CL_CDECL CL_Vec4_ScaleProxy(float* out, const float* v, float scale);       // 0x004fd000
extern "C" void     CL_CDECL CL_Vec4_AddProxy(float* out, const float* a, const float* b);      // 0x004fd020
extern "C" void     CL_CDECL CL_Vec4_SubProxy(float* out, const float* a, const float* b);      // 0x004fd040
extern "C" void     CL_CDECL CL_TempMat_TransformVec3Mat(float* out4, const float* in3);        // 0x004fd0a0
extern "C" uint16_t CL_CDECL CL_Alg_Rand16(void);                                               // 0x004fd3d0
extern "C" float    CL_CDECL CL_Math_Fabs(float x);                                             // 0x004fd4b0
extern "C" void*    CL_CDECL CL_Enemy_Spawn(void* spawner, int32_t team, const void* ent16);    // 0x005025e0
extern "C" void     CL_CDECL CL_Enemy_FreeAndDrop(void* actor);                                 // 0x005026e0
extern "C" int32_t  CL_CDECL CL_Stage_CheckWall(float* out_pos, const float* pos_orig, const float* pos_target, const float* wall_params); // 0x00503fb0
extern "C" void     CL_CDECL CL_StageCutscene_Start(uint32_t mode, int32_t param1, uint32_t param2); // 0x00506c50
extern "C" void     CL_CDECL CL_WaveSpawner_ClearForceKillNoDrop(uint8_t* sp);                  // 0x005070c0
extern "C" void     CL_CDECL CL_Squad_Recall(void* player_obj, uint32_t slot_filter);           // 0x00509550
extern "C" void     CL_CDECL CL_Vec4_Copy(void* dst, const void* src);                          // 0x005440c0
extern "C" uint32_t CL_CDECL CL_Pad_SetVibration(int32_t, int32_t, int32_t, int32_t, int32_t);  // 0x00578ec0

namespace {

constexpr float kPi     = 3.14159274f;
constexpr float kTwoPi  = 6.28318548f;
constexpr float kHalfPi = 1.57079637f;

// 0x00592520..0x0059256f: B009 arena target positions + facing yaw (5 x vec4).
constexpr float kArenaTargets_00592520[5][4] = {
  {  64.0f, 0.0f,  64.0f,  0.0f       },
  {  64.0f, 0.0f, 156.0f,  0.0f       },
  { 154.0f, 0.0f,  64.0f,  1.5707964f },
  {  64.0f, 0.0f, -27.0f, -3.1415927f },
  { -24.0f, 0.0f,  64.0f, -1.5707964f },
};

inline int8_t rd_i8(const void* p, size_t off) {
  return static_cast<int8_t>(reinterpret_cast<const uint8_t*>(p)[off]);
}

inline uint16_t rd_u16(const void* p, size_t off) {
  uint16_t v = 0;
  std::memcpy(&v, reinterpret_cast<const uint8_t*>(p) + off, 2U);
  return v;
}

inline int16_t rd_i16(const void* p, size_t off) {
  int16_t v = 0;
  std::memcpy(&v, reinterpret_cast<const uint8_t*>(p) + off, 2U);
  return v;
}

inline uint32_t rd_u32(const void* p, size_t off) {
  uint32_t v = 0;
  std::memcpy(&v, reinterpret_cast<const uint8_t*>(p) + off, 4U);
  return v;
}

inline float rd_f32(const void* p, size_t off) {
  float v = 0.0f;
  std::memcpy(&v, reinterpret_cast<const uint8_t*>(p) + off, 4U);
  return v;
}

inline void wr_u16(void* p, size_t off, uint16_t v) {
  std::memcpy(reinterpret_cast<uint8_t*>(p) + off, &v, 2U);
}

inline void wr_i16(void* p, size_t off, int16_t v) {
  std::memcpy(reinterpret_cast<uint8_t*>(p) + off, &v, 2U);
}

inline void wr_u32(void* p, size_t off, uint32_t v) {
  std::memcpy(reinterpret_cast<uint8_t*>(p) + off, &v, 4U);
}

inline void wr_f32(void* p, size_t off, float v) {
  std::memcpy(reinterpret_cast<uint8_t*>(p) + off, &v, 4U);
}

inline float bits_to_f32(uint32_t bits) {
  float v = 0.0f;
  std::memcpy(&v, &bits, 4U);
  return v;
}

inline float wrap_pi(float a) {
  if (a > kPi) {
    a -= kTwoPi;
  } else if (a < -kPi) {
    a += kTwoPi;
  }
  return a;
}

inline uint8_t* menu_slot_u8(uint32_t va) {
  if (va >= 0x00ad9f28U && va < 0x00adc030U) {
    return reinterpret_cast<uint8_t*>(
               CL_GLOBAL_PTR(uint32_t, g_Player0Buf, 0x00ad9f28)) +
           (va - 0x00ad9f28U);
  }
  return reinterpret_cast<uint8_t*>(
             CL_GLOBAL_PTR(uint32_t, g_MenuSlotData, 0x00ad2a38)) +
         (va - 0x00ad2a38U);
}

// ---------------------------------------------------------------------------
// Static unmapped sub-handlers for 0x005c3664 table (used by 0x0044d090)
// ---------------------------------------------------------------------------

// 0x0044c7e0
static void CL_CDECL cl_boss_sub_0044c7e0(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  const uint8_t* p0 = reinterpret_cast<const uint8_t*>(
      CL_GLOBAL_PTR(uint32_t, g_Player0Buf, 0x00ad9f28));
  const float player_pos[4] = {
    rd_f32(p0, 0x750U),
    rd_f32(p0, 0x240U),
    rd_f32(p0, 0x758U),
    rd_f32(p0, 0x75cU),
  };

  switch (act[0x1da]) {
    case 0U:
      act[0x1da] = 1U;
      return;

    case 1U: {
      const uint16_t t = rd_u16(act, 0x1deU);
      if (t != 0U) {
        wr_u16(act, 0x1deU, static_cast<uint16_t>(t - 1U));
        CL_Unk0044c6a0(act, 1);
        return;
      }
      CL_Unk0044c6a0(act, 0);
      wr_f32(act, 0x1e98U, 32.0f);
      const float angle = static_cast<float>(rd_i8(act, 0x21U)) * 0.02454369328916073f;
      float* pos = reinterpret_cast<float*>(act + 0x750U);
      CL_Vec4_FromYawXZ(pos, angle);
      CL_Vec4_ScaleProxy(pos, pos, rd_f32(act, 0x1e98U));
      CL_Vec4_AddProxy(pos, pos, player_pos);
      const uint8_t* desc = cl_ptr32_decode<const uint8_t>(rd_u32(act, 0x1dc8U));
      if (desc != nullptr) {
        CL_Stage_CheckWall(pos, player_pos, pos, reinterpret_cast<const float*>(desc + 0x90U));
      }
      std::memcpy(act + 0x224U, pos, 16U);
      CL_Fx_SpawnE047Portal(pos, act);
      CL_Sound_PlayActorCatSe(0x22U, 6, pos, act);
      act[0x1da] = 2U;
      // fallthrough
    }
    case 2U:
      wr_u16(act, 0x1e0U, 0xf0U);
      act[0x1da] = 3U;
      // fallthrough
    case 3U: {
      const float angle = static_cast<float>(rd_i8(act, 0x21U)) * 0.02454369328916073f;
      float target[4];
      CL_Vec4_FromYawXZ(target, angle);
      CL_Vec4_ScaleProxy(target, target, rd_f32(act, 0x1e98U));
      CL_Vec4_AddProxy(target, target, player_pos);
      if (rd_i16(act, 0x1e0U) < 0x82) {
        wr_f32(act, 0x1e98U, rd_f32(act, 0x1e98U) - 0.1230769231915474f);
      }
      float diff[4];
      CL_Vec4_SubProxy(diff, target, reinterpret_cast<const float*>(act + 0x750U));
      float* accel = reinterpret_cast<float*>(act + 0x204U);
      float* vel = reinterpret_cast<float*>(act + 0x1f4U);
      float* pos = reinterpret_cast<float*>(act + 0x750U);
      CL_Vec4_ScaleProxy(accel, diff, bits_to_f32(0x3ac49ba6U));
      CL_Vec4_AddProxy(vel, vel, accel);
      wr_f32(act, 0x1f8U, 0.0f);
      CL_Vec4_AddProxy(pos, pos, vel);
      CL_Vec4_ScaleProxy(vel, vel, bits_to_f32(0x3f7851ecU));
      const int16_t nt = static_cast<int16_t>(rd_i16(act, 0x1e0U) - 1);
      wr_i16(act, 0x1e0U, nt);
      if (nt == 0) {
        wr_u16(act, 0x1e0U, 0x96U);
        act[0x1da] = 4U;
      }
      return;
    }

    case 4U: {
      wr_f32(act, 0x204U, 0.0f);
      wr_f32(act, 0x208U, 0.0f);
      wr_f32(act, 0x20cU, 0.0f);
      wr_f32(act, 0x210U, 0.0f);
      float* vel = reinterpret_cast<float*>(act + 0x1f4U);
      float* pos = reinterpret_cast<float*>(act + 0x750U);
      CL_Vec4_ScaleProxy(vel, vel, bits_to_f32(0x3f7851ecU));
      CL_Vec4_AddProxy(pos, pos, vel);
      const int16_t nt = static_cast<int16_t>(rd_i16(act, 0x1e0U) - 1);
      wr_i16(act, 0x1e0U, nt);
      if (nt == 0) {
        CL_Cpc_SetMotionClip(act, 0x200U);
        act[0x1da] = 5U;
      }
      return;
    }

    case 5U: {
      float exp_pos[4];
      std::memcpy(exp_pos, act + 0x750U, 16U);
      exp_pos[1] -= 8.0f;
      CL_Fx_SpawnScaledExplosion00495c20(exp_pos, 24.0f);
      CL_Proj_SpawnGrowOrb(reinterpret_cast<const uint32_t*>(act),
                           reinterpret_cast<const uint32_t*>(act + 0x750U), 0x31);
      act[0x1da] = 6U;
      return;
    }

    case 6U:
      CL_Enemy_FreeAndDrop(act);
      return;

    default:
      return;
  }
}

// 0x0044cb00
static void CL_CDECL cl_boss_sub_0044cb00(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  switch (act[0x1d9]) {
    case 0U:
      CL_Cpc_SetMotionClip(act, 0U);
      CL_Player_ZeroVel(act);
      act[0x1d9] = 1U;
      return;

    case 1U: {
      const uint16_t t = rd_u16(act, 0x1deU);
      if (t != 0U) {
        wr_u16(act, 0x1deU, static_cast<uint16_t>(t - 1U));
        CL_Unk0044c6a0(act, 1);
        return;
      }
      CL_Unk0044c6a0(act, 0);
      CL_Fx_SpawnE047Portal(reinterpret_cast<const float*>(act + 0x750U), act);
      CL_Sound_PlayActorCatSe(0x22U, 6, reinterpret_cast<const float*>(act + 0x750U), act);
      act[0x1d9] = 2U;
      return;
    }

    case 2U: {
      const int16_t nt = static_cast<int16_t>(rd_i16(act, 0x1e0U) - 1);
      wr_i16(act, 0x1e0U, nt);
      if (nt != 0) {
        return;
      }
      const float offs[4] = { 0.0f, -4.0f, 0.0f, 0.0f };
      float target[4];
      CL_Vec4_AddProxy(target,
                       reinterpret_cast<const float*>(menu_slot_u8(0x00ada678U)), offs);
      float* vel = reinterpret_cast<float*>(act + 0x1f4U);
      CL_Vec4_SubProxy(vel, target, reinterpret_cast<const float*>(act + 0x750U));
      const float dist = CL_Vec3_SetLen(vel, vel, 1.2f);
      const int32_t neg_frames = static_cast<int32_t>(dist * (-0.8333333134651184f));
      wr_u16(act, 0x1deU, static_cast<uint16_t>(0x3c - neg_frames));
      act[0x1d9] = 3U;
      // fallthrough
    }
    case 3U:
      if (CL_Unk0044cc50(act) == 0U) {
        CL_Player_StepVel(act);
      }
      return;

    default:
      return;
  }
}

// 0x0044cca0
static void CL_CDECL cl_boss_sub_0044cca0(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  switch (act[0x1d9]) {
    case 0U:
      CL_Cpc_SetMotionClip(act, 0U);
      CL_Player_ZeroVel(act);
      std::memcpy(act + 0x1e88U, act + 0x750U, 16U);
      act[0x1d9] = 1U;
      return;

    case 1U: {
      const uint16_t t = rd_u16(act, 0x1deU);
      if (t != 0U) {
        wr_u16(act, 0x1deU, static_cast<uint16_t>(t - 1U));
        CL_Unk0044c6a0(act, 1);
        return;
      }
      CL_Unk0044c6a0(act, 0);
      const float offs[4] = { 0.0f, -4.0f, 0.0f, 0.0f };
      const float* p0_pos = reinterpret_cast<const float*>(menu_slot_u8(0x00ada678U));
      float target[4];
      CL_Vec4_AddProxy(target, p0_pos, offs);
      float* vel = reinterpret_cast<float*>(act + 0x1f4U);
      CL_Vec4_SubProxy(vel, target, reinterpret_cast<const float*>(act + 0x750U));
      wr_f32(act, 0x1f4U, (p0_pos[0] - rd_f32(act, 0x750U)) * 0.4f);
      const float dist = CL_Vec3_SetLen(vel, vel, 0.4f);
      wr_f32(act, 0x1e98U, 0.0f);
      wr_f32(act, 0x1e9cU, bits_to_f32(0x3d8f5c29U)); // 0.07f
      wr_f32(act, 0x1ea0U, 48.0f);
      const int32_t neg_frames = static_cast<int32_t>(dist * (-2.5f));
      wr_u16(act, 0x1deU, static_cast<uint16_t>(0x46 - neg_frames));
      CL_Fx_SpawnE047Portal(reinterpret_cast<const float*>(act + 0x750U), act);
      CL_Sound_PlayActorCatSe(0x22U, 6, reinterpret_cast<const float*>(act + 0x750U), act);
      act[0x1d9] = 2U;
      return;
    }

    case 2U: {
      if (CL_Unk0044cc50(act) != 0U) {
        return;
      }
      float* vel = reinterpret_cast<float*>(act + 0x1f4U);
      float* pos = reinterpret_cast<float*>(act + 0x750U);
      CL_Vec4_AddProxy(vel, vel, reinterpret_cast<const float*>(act + 0x204U));
      CL_Vec4_AddProxy(pos, pos, vel);
      float phase = rd_f32(act, 0x1e98U);
      pos[0] += std::sinf(phase) * rd_f32(act, 0x1ea0U) * 0.029999999329447746f;
      phase = wrap_pi(phase + rd_f32(act, 0x1e9cU));
      wr_f32(act, 0x1e98U, phase);
      return;
    }

    default:
      return;
  }
}

// 0x0044ce80
static void CL_CDECL cl_boss_sub_0044ce80(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  switch (act[0x1d9]) {
    case 0U:
      CL_Cpc_SetMotionClip(act, 0U);
      CL_Player_ZeroVel(act);
      std::memcpy(act + 0x1e88U, act + 0x750U, 16U);
      act[0x1d9] = 1U;
      return;

    case 1U: {
      const uint16_t t = rd_u16(act, 0x1deU);
      if (t != 0U) {
        wr_u16(act, 0x1deU, static_cast<uint16_t>(t - 1U));
        CL_Unk0044c6a0(act, 1);
        return;
      }
      CL_Unk0044c6a0(act, 0);
      const float offs[4] = { 0.0f, -4.0f, 0.0f, 0.0f };
      const float* p0_pos = reinterpret_cast<const float*>(menu_slot_u8(0x00ada678U));
      float target[4];
      CL_Vec4_AddProxy(target, p0_pos, offs);
      float* vel = reinterpret_cast<float*>(act + 0x1f4U);
      CL_Vec4_SubProxy(vel, target, reinterpret_cast<const float*>(act + 0x750U));
      wr_f32(act, 0x1f8U, rd_f32(act, 0x1f8U) * 0.0055555556900799274f);
      wr_f32(act, 0x1f4U, 0.0f);
      wr_f32(act, 0x1fcU, (p0_pos[2] < rd_f32(act, 0x758U)) ? -0.4f : 0.4f);
      wr_f32(act, 0x1e98U, 0.0f);
      wr_f32(act, 0x1e9cU, bits_to_f32(0x3d99999aU)); // 0.075f
      wr_f32(act, 0x1ea0U, 48.0f);
      wr_u16(act, 0x1deU, 0x104U);
      CL_Fx_SpawnE047Portal(reinterpret_cast<const float*>(act + 0x750U), act);
      CL_Sound_PlayActorCatSe(0x22U, 6, reinterpret_cast<const float*>(act + 0x750U), act);
      act[0x1d9] = 2U;
      return;
    }

    case 2U: {
      if (CL_Unk0044cc50(act) != 0U) {
        return;
      }
      float* vel = reinterpret_cast<float*>(act + 0x1f4U);
      float* pos = reinterpret_cast<float*>(act + 0x750U);
      CL_Vec4_AddProxy(vel, vel, reinterpret_cast<const float*>(act + 0x204U));
      CL_Vec4_AddProxy(pos, pos, vel);
      float phase = rd_f32(act, 0x1e98U);
      pos[0] += std::sinf(phase) * rd_f32(act, 0x1ea0U) * 0.026000000536441803f;
      phase = wrap_pi(phase + rd_f32(act, 0x1e9cU));
      wr_f32(act, 0x1e98U, phase);
      return;
    }

    default:
      return;
  }
}

} // namespace

// ============================================================================
// Exported handlers (18 VAs from packet g4_boss_c.txt)
// ============================================================================

// 0x00449fd0
extern "C" void CL_CDECL CL_Enemy_VA_00449fd0(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  menu_slot_u8(0x00adbd39U)[0] = 1U;
  switch (act[0x1da]) {
    case 0U:
      CL_Cpc_SetMotionClip(act, 2U);
      wr_i16(act, 0x1e08U, -1);
      act[0x1df6] = 0U;
      CL_Player_ZeroVel(act);
      wr_u32(act, 0x200U, 0x3fc7ae14U); // 1.56f
      wr_f32(act, 0x210U, 0.0f);
      act[0x1da] = 1U;
      // fallthrough
    case 1U:
      CL_Player_ApplyVelThunk(act);
      if (rd_i16(act, 0x6a8U) == 0x50) {
        wr_f32(act, 0x200U, rd_f32(act, 0x200U) * 0.75f);
        wr_u32(act, 0x1f8U, 0xc0266666U); // -2.6f
        wr_u32(act, 0x208U, 0x3d810625U); // 0.063f
        act[0x1df6] = 1U;
        act[0x1da] = 2U;
        wr_f32(act, 0x210U, rd_f32(act, 0x210U) * 0.75f);
      }
      return;

    case 2U:
      CL_Player_ApplyVelThunk(act);
      if (rd_f32(act, 0x1f8U) >= 0.0f) {
        act[0x1da] = 3U;
        wr_f32(act, 0x1f8U, rd_f32(act, 0x1f8U) * 0.75f);
        wr_f32(act, 0x208U, rd_f32(act, 0x208U) * 0.75f);
      }
      return;

    case 3U:
      CL_Player_ApplyVelThunk(act);
      if (rd_i16(act, 0x6a8U) != 0xbe) {
        return;
      }
      wr_f32(act, 0x200U, rd_f32(act, 0x200U) * 0.4f);
      wr_u32(act, 0x754U, rd_u32(act, 0x240U));
      act[0x1df6] = 0U;
      wr_f32(act, 0x210U, rd_f32(act, 0x210U) * 0.4f);
      wr_f32(act, 0x208U, 0.0f);
      wr_f32(act, 0x1f8U, 0.0f);
      CL_Fx_SpawnShockwave(reinterpret_cast<const float*>(act + 0x750U));
      CL_Pad_SetVibration(0x1e, 0x28, 0xff, -1, 0);
      act[0x1da] = 4U;
      // fallthrough
    case 4U:
      CL_Player_ApplyVelThunk(act);
      if (rd_i16(act, 0x6a8U) == 0xee) {
        CL_Player_ZeroVel(act);
        act[0x1da] = 5U;
      }
      return;

    case 5U:
      if (rd_i16(act, 0x6a8U) == 0x18e) {
        CL_Fx_SpawnShockwave(reinterpret_cast<const float*>(act + 0x750U));
        CL_Pad_SetVibration(0x1e, 0x28, 0xff, -1, 0);
      }
      if (act[0x716] != 0U) {
        wr_u16(act, 0x1e08U, 0U);
        CL_Actor_SetState(act, 0U);
      }
      return;

    default:
      return;
  }
}

// 0x0044a1f0
extern "C" void CL_CDECL CL_Enemy_VA_0044a1f0(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  switch (act[0x1da]) {
    case 0U: {
      const uint8_t idx = act[0x2d4];
      if (idx < 5U) {
        const float dist_sq = CL_Vec3_DistXZSq(
            kArenaTargets_00592520[idx],
            reinterpret_cast<const float*>(act + 0x750U));
        if (dist_sq < 100.0f) {
          const float dy = wrap_pi(kArenaTargets_00592520[idx][3] - rd_f32(act, 0x744U));
          if (CL_Math_Fabs(dy) < bits_to_f32(0x3e490fdbU)) {
            CL_Actor_SetState(act, 0U);
            return;
          }
        }
      }
      CL_Cpc_SetMotionClipBlend(act, 0x12U, 0x14U);
      act[0x1da] = 1U;
      return;
    }

    case 1U: {
      if (act[0x716] == 0U) {
        return;
      }
      CL_Cpc_SetMotionClip(act, 0x14U);
      const uint8_t idx = act[0x2d4];
      const float dur = static_cast<float>(rd_u16(act, 0x6a6U));
      const float half_dur = dur * 0.5f;
      if (idx < 5U) {
        CL_Unk0047eb80(act, half_dur, -60.0f, kArenaTargets_00592520[idx]);
      }
      act[0x1e1c] = idx;
      if (idx != 0U && idx < 5U) {
        const float dy = wrap_pi(kArenaTargets_00592520[idx][3] - rd_f32(act, 0x744U));
        wr_f32(act, 0x1dd8U, dy / dur);
      }
      act[0x1df6] = 1U;
      act[0x1da] = 2U;
      // fallthrough
    }
    case 2U: {
      if (rd_f32(act, 0x1f8U) > 0.0f && rd_f32(act, 0x754U) >= rd_f32(act, 0x240U)) {
        CL_Player_ZeroVel(act);
        const int16_t idx = rd_i16(act, 0x2d4U);
        if (idx >= 0 && idx < 5) {
          std::memcpy(act + 0x750U, kArenaTargets_00592520[idx], 16U);
        }
        act[0x1df6] = 0U;
        wr_u32(act, 0x754U, rd_u32(act, 0x240U));
        const float yaw = rd_f32(act, 0x744U);
        wr_f32(act, 0x1dd4U, yaw);
        wr_i16(act, 0x1e5cU, -1);
        wr_f32(act, 0x1dd8U, 0.0f);
        wr_f32(act, 0x1e60U, yaw);
        std::memcpy(act + 0x224U, act + 0x750U, 16U);
        CL_Cpc_SetMotionClip(act, 0x18U);
        CL_Cam_AddShakeActorPos(act, 0.8f, 0x1e);
        CL_Fx_SpawnShockwave(reinterpret_cast<const float*>(act + 0x750U));
        CL_Pad_SetVibration(0x14, 0x1e, 0xc8, -1, 0);
        act[0x1da] = 3U;
        // fallthrough to case 3 below
      } else {
        CL_Player_ApplyVelFromYaw(act);
        if (act[0x1e1c] != 0U) {
          wr_f32(act, 0x744U, wrap_pi(rd_f32(act, 0x1dd8U) + rd_f32(act, 0x744U)));
          return;
        }
        const float aim = CL_Vec3_Atan2DeltaXZ(
            reinterpret_cast<const float*>(act + 0x750U),
            reinterpret_cast<const float*>(menu_slot_u8(0x00ada678U)));
        float dy = wrap_pi(aim - rd_f32(act, 0x744U));
        const uint8_t* desc = cl_ptr32_decode<const uint8_t>(rd_u32(act, 0x1dc8U));
        const float max_turn = desc ? rd_f32(desc, 0xcU) : 0.0f;
        if (dy < -max_turn) {
          dy = -max_turn;
        } else if (dy > max_turn) {
          dy = max_turn;
        }
        wr_f32(act, 0x744U, wrap_pi(dy + rd_f32(act, 0x744U)));
        return;
      }
    }
    case 3U:
      if (act[0x716] != 0U) {
        CL_Actor_SetState(act, 0U);
      }
      return;

    default:
      return;
  }
}

// 0x0044adc0
extern "C" void CL_CDECL CL_Enemy_VA_0044adc0(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  const uint8_t* ms = reinterpret_cast<const uint8_t*>(
      CL_GLOBAL_PTR(uint32_t, g_MenuSlotData, 0x00ad2a38));
  const uint8_t* stage_tbl = cl_ptr32_decode<const uint8_t>(
      rd_u32(ms, 0x00ad61c8U - 0x00ad2a38U));
  const uint8_t* wave_raw = stage_tbl ? cl_ptr32_decode<const uint8_t>(rd_u32(stage_tbl, 0x10U)) : nullptr;
  const uint8_t* wave_desc = wave_raw ? (wave_raw + 2U) : nullptr;
  uint8_t* spawner = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x1e90U));

  switch (act[0x1da]) {
    case 0U: {
      const uint8_t half_lim = wave_desc ? static_cast<uint8_t>(wave_desc[0x10] >> 1U) : 0U;
      const uint8_t cur_cnt = spawner ? spawner[0xac] : 0U;
      if (cur_cnt > half_lim) {
        act[0x1df9] = 0xaU;
        CL_Actor_SetState(act, 0x10U);
        return;
      }
      CL_Cpc_SetMotionClipBlend(act, 0x208U, 0x1eU);
      act[0x1da] = 1U;
      return;
    }

    case 1U: {
      if (rd_i16(act, 0x6a8U) != 0x60 || !spawner || !wave_desc) {
        return;
      }
      int32_t count = static_cast<int32_t>(wave_desc[0x10]) - static_cast<int32_t>(spawner[0xac]);
      while (count > 0) {
        const uint32_t ent_idx = rd_u32(spawner, 0x50U) & 0xfU;
        uint8_t* spawned = static_cast<uint8_t*>(
            CL_Enemy_Spawn(spawner, 1, wave_desc + 0x14U + ent_idx * 0x10U));
        if (spawned != nullptr) {
          spawned[0x1d6] = 2U;
          spawned[0x1d0] = 1U;
          spawned[0x1df9] = 0U;
          CL_Actor_SetState(spawned, 0x10U);
          CL_Fx_SpawnE047Portal(reinterpret_cast<const float*>(spawned + 0x750U), act);
          CL_Sound_PlayActorCatSe(0x22U, 6, reinterpret_cast<const float*>(spawned + 0x750U), spawned);
        }
        --count;
      }
      act[0x1da] = 2U;
      return;
    }

    case 2U:
      if (rd_i16(act, 0x6a8U) == 0x7c) {
        CL_Cam_AddShakeActorPos(act, 0.4f, 0xc);
      }
      if (act[0x716] != 0U) {
        CL_Actor_SetState(act, 0U);
      }
      return;

    default:
      return;
  }
}

// 0x0044b050
extern "C" void CL_CDECL CL_Enemy_VA_0044b050(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  CL_Sound_TickIdleSeTimer(act);
  switch (act[0x1da]) {
    case 0U:
      CL_Pad_SetVibration(0xa, 0x14, 100, 0, 0);
      wr_i16(act, 0x1e08U, -1);
      act[0x189] = 0xffU;
      act[0x18b] = 0xffU;
      wr_i16(act, 0x1dcU, 3);
      act[0x1da] = 1U;
      // fallthrough
    case 1U: {
      const int16_t t = static_cast<int16_t>(rd_i16(act, 0x1dcU) - 1);
      wr_i16(act, 0x1dcU, t);
      act[0x189] = 0xffU;
      act[0x18b] = 0xffU;
      if (t > 0) {
        return;
      }
      CL_Cpc_DisableLayer(act + 0x2e4U, 0U);
      CL_Cpc_DisableLayer(act + 0x2e4U, 1U);
      wr_i16(act, 0x1dcU, 10);
      act[0x1da] = 2U;
      // fallthrough
    }
    case 2U: {
      const int16_t t = static_cast<int16_t>(rd_i16(act, 0x1dcU) - 1);
      wr_i16(act, 0x1dcU, t);
      act[0x189] = 0xffU;
      act[0x18b] = 0xffU;
      if (t > 0) {
        return;
      }
      wr_i16(act, 0x1e08U, 0);
      act[0x189] = 0U;
      act[0x18b] = 0U;
      CL_Cpc_EnableLayer(act + 0x2e4U, 0U);
      CL_Cpc_EnableLayer(act + 0x2e4U, 1U);
      act[0x1da] = 3U;
      // fallthrough
    }
    case 3U:
      CL_Cpc_SetMotionClipBlend(act, 0U, 0x28U);
      act[0x1da] = 4U;
      // fallthrough
    case 4U:
      if (act[0x716] != 0U) {
        CL_Actor_SetState(act, 0U);
      }
      return;

    default:
      return;
  }
}

// 0x0044b190
extern "C" void CL_CDECL CL_Enemy_VA_0044b190(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  switch (act[0x1da]) {
    case 0U: {
      const uint8_t* sp = cl_ptr32_decode<const uint8_t>(rd_u32(act, 0x1e94U));
      if (sp == nullptr || sp[0xac] >= 4U) {
        CL_Actor_SetState(act, 0U);
        return;
      }
      // fallthrough
    }
    case 1U:
      CL_Cpc_SetMotionClipBlend(act, 0x206U, 0x1eU);
      act[0x1da] = 2U;
      // fallthrough
    case 2U: {
      if (rd_i16(act, 0x6a8U) < 0x1e) {
        return;
      }
      uint8_t* sp = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x1e94U));
      if (sp == nullptr) {
        CL_Actor_SetState(act, 0U);
        return;
      }
      uint32_t rem = (sp[0xac] < 4U) ? (4U - static_cast<uint32_t>(sp[0xac])) : 0U;
      uint16_t delay = 0U;
      while (rem > 0U) {
        --rem;
        uint8_t ent16[16] = {};
        wr_i16(ent16, 0x0U, static_cast<int16_t>(rd_f32(act, 0x750U)));
        wr_i16(ent16, 0x2U, static_cast<int16_t>(rd_f32(act, 0x754U)));
        wr_i16(ent16, 0x4U, static_cast<int16_t>(rd_f32(act, 0x758U)));
        wr_u16(ent16, 0x6U, 0x001aU);
        wr_u16(ent16, 0x8U, 0x0000U);
        ent16[0xa] = 0x41U;
        ent16[0xb] = 0x00U;
        ent16[0xc] = 0x00U;
        ent16[0xd] = 0x07U;
        ent16[0xe] = 0x40U;
        ent16[0xf] = 0x00U;
        uint8_t* spawned = static_cast<uint8_t*>(CL_Enemy_Spawn(sp, 1, ent16));
        if (spawned == nullptr) {
          CL_Actor_SetState(act, 0U);
          return;
        }
        spawned[0x1d6] = 2U;
        spawned[0x1d0] = 1U;
        wr_u16(spawned, 0x1deU, delay);
        delay = static_cast<uint16_t>(delay + 0xcU);
        spawned[0x21] = static_cast<uint8_t>((static_cast<uint8_t>(rem) << 6U) + act[0x1ea1]);
      }
      act[0x1da] = 3U;
      act[0x1ea1] = static_cast<uint8_t>(CL_Alg_Rand16() & 0xffU);
      // fallthrough
    }
    case 3U:
      if (act[0x716] != 0U) {
        CL_Actor_SetState(act, 0U);
      }
      return;

    default:
      return;
  }
}

// 0x0044b500
extern "C" void CL_CDECL CL_Enemy_VA_0044b500(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  void* resolved = CL_Handle_Resolve(rd_u32(act, 0x1e8cU));
  switch (act[0x1da]) {
    case 0U: {
      act[0x1da] = 1U;
      if (resolved != nullptr && act[0x1e1c] == 0U) {
        if (act[0x1e11] == 0U) {
          CL_Actor_SetState(act, 0U);
          return;
        }
        if (rd_u16(act, 0x6a4U) == 0U) {
          return;
        }
        CL_Cpc_SetMotionClipBlend(act, 0U, 0x14U);
        return;
      }
      void* spawner = cl_ptr32_decode<void>(rd_u32(act, 0x288U));
      uint8_t ent16[16] = {};
      wr_u16(ent16, 0x0U, 0U);
      wr_u16(ent16, 0x2U, 0U);
      wr_u16(ent16, 0x4U, 0U);
      wr_u16(ent16, 0x6U, 8U);
      wr_u16(ent16, 0x8U, 0U);
      ent16[0xa] = 0x42U;
      ent16[0xb] = 0x00U;
      ent16[0xc] = 0x00U;
      ent16[0xd] = 0x07U;
      ent16[0xe] = 0x40U;
      ent16[0xf] = 0x00U;
      uint8_t* spawned = static_cast<uint8_t*>(CL_Enemy_Spawn(spawner, 1, ent16));
      if (spawned != nullptr) {
        spawned[0x1d6] = 2U;
        spawned[0x1d0] = 1U;
        spawned[0x21] = 8U;
        const uint32_t handle = rd_u32(spawned, 0U);
        wr_u32(act, 0x1e8cU, handle);
        CL_Enemy_InitSmokeDebris004368f0(handle);
      }
      return;
    }

    case 1U:
      if (act[0x1e11] != 2U) {
        return;
      }
      CL_Cpc_SetMotionClipBlend(act, 0x216U, 0xaU);
      act[0x1da] = 2U;
      return;

    case 2U: {
      if (rd_i16(act, 0x6a8U) <= 0x2b) {
        return;
      }
      uint8_t* child = static_cast<uint8_t*>(CL_Handle_Resolve(rd_u32(act, 0x1e8cU)));
      if (child != nullptr && rd_u16(child, 0x1e0cU) != 0U) {
        const uint8_t* bone = cl_ptr32_decode<const uint8_t>(rd_u32(child, 0x2ecU));
        if (bone != nullptr) {
          const float in3[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
          float pos[4] = {};
          CL_TempMat_Load(bone + 0xc0U);
          CL_TempMat_TransformVec3Mat(pos, in3);
          CL_Fx_SpawnE047Portal(pos, child);
        }
        CL_Sound_PlayActorCatSe(0x22U, 6, reinterpret_cast<const float*>(child + 0x750U), child);
        CL_Sound_PlayActorBoneSe(0x70400U, act, 0, 1U);
        CL_Sound_PlayActorBoneSe(0x71700U, act, 0, 1U);
      }
      wr_u16(act, 0x1e2U, 1U);
      act[0x1da] = 3U;
      // fallthrough
    }
    case 3U:
      wr_u16(act, 0x1e08U, 3U);
      if (act[0x1e11] != 0U) {
        return;
      }
      act[0x1da] = 4U;
      return;

    case 4U:
      wr_u16(act, 0x1e08U, 3U);
      if (act[0x716] != 0U) {
        CL_Actor_SetState(act, 0U);
      }
      return;

    default:
      return;
  }
}

// 0x0044b9b0
extern "C" void CL_CDECL CL_Enemy_VA_0044b9b0(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  if (CL_Player_CheckFall(act) != 0U) {
    return;
  }

  auto check_stomp_shake = [act]() {
    const int16_t f = rd_i16(act, 0x6a8U);
    if (f == 0x28 || f == 0x3c || f == 0x64 || f == 0x77) {
      CL_Cam_AddShakeActorPos(act, 0.1f, 5);
    }
  };

  switch (act[0x1d9]) {
    case 0U: {
      if (act[0x1e0e] == 0U) {
        act[0x1d9] = 1U;
        CL_Sound_TickIdleSeTimer(act);
        return;
      }
      check_stomp_shake();
      if (rd_u16(act, 0x1e02U) <= 4U && rd_i16(act, 0x1e5cU) != -1) {
        const float dy = wrap_pi(rd_f32(act, 0x1e60U) - rd_f32(act, 0x744U));
        if (CL_Math_Fabs(dy) > kHalfPi) {
          act[0x1d9] = 2U;
          CL_Sound_TickIdleSeTimer(act);
          return;
        }
        const uint8_t* desc = cl_ptr32_decode<const uint8_t>(rd_u32(act, 0x1dc8U));
        const float turn_spd = desc ? rd_f32(desc, 0xcU) : 0.0f;
        if (CL_Math_Fabs(dy) <= turn_spd) {
          wr_f32(act, 0x744U, rd_f32(act, 0x1e60U));
        } else {
          const float step = (dy < 0.0f) ? -turn_spd : turn_spd;
          wr_f32(act, 0x744U, wrap_pi(rd_f32(act, 0x744U) + step));
        }
        wr_f32(act, 0x1dd4U, rd_f32(act, 0x744U));
        CL_Player_ApplyVelThunk(act);
        wr_f32(act, 0x1dd4U, rd_f32(act, 0x744U));
        CL_Sound_TickIdleSeTimer(act);
        return;
      }
      act[0x1d9] = 3U;
      CL_Sound_TickIdleSeTimer(act);
      return;
    }

    case 1U:
      CL_Player_ApplyVelThunk(act);
      check_stomp_shake();
      if (act[0x716] != 0U) {
        CL_Actor_SetState(act, 3U);
      }
      CL_Sound_TickIdleSeTimer(act);
      return;

    case 2U:
      CL_Player_ApplyVelThunk(act);
      check_stomp_shake();
      if (act[0x716] != 0U) {
        CL_Actor_SetState(act, 1U);
      }
      CL_Sound_TickIdleSeTimer(act);
      return;

    case 3U:
      CL_Player_ApplyVelThunk(act);
      check_stomp_shake();
      if (act[0x716] == 0U) {
        CL_Sound_TickIdleSeTimer(act);
        return;
      }
      CL_Player_ZeroVel(act);
      if (act[0x1e0e] == 1U) {
        CL_Cpc_SetMotionClipBlend(act, 0x26U, 0xaU);
      }
      if (act[0x1e0e] == 4U) {
        CL_Cpc_SetMotionClipBlend(act, 0x2cU, 0xaU);
      }
      act[0x1d9] = 4U;
      // fallthrough
    case 4U:
      if (act[0x716] != 0U) {
        CL_Actor_SetState(act, 0U);
      }
      CL_Sound_TickIdleSeTimer(act);
      return;

    default:
      CL_Sound_TickIdleSeTimer(act);
      return;
  }
}

// 0x0044c020
extern "C" void CL_CDECL CL_Enemy_VA_0044c020(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  wr_i16(act, 0x1e08U, -1);
  switch (act[0x1da]) {
    case 0U:
      act[0x1da] = static_cast<uint8_t>(act[0x1da] + 1U);
      return;

    case 1U:
      CL_StageCutscene_Start(3U, 0, 0x21U);
      CL_Pad_SetVibration(0xf0, 0x17c, 0x46, 0, 0);
      act[0x1da] = static_cast<uint8_t>(act[0x1da] + 1U);
      // fallthrough
    case 2U: {
      const float boss_pos[4] = { 64.0f, 0.0f, 64.0f, 1.0f };
      const float boss_rot[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
      const float p0_pos[4]   = { 50.0f, 0.0f, 40.0f, 1.0f };
      CL_Player_SpawnAt(act, boss_pos, boss_rot);
      float p0_rot[4] = {
        0.0f,
        CL_Vec3_Atan2DeltaXZ(p0_pos, reinterpret_cast<const float*>(act + 0x750U)),
        0.0f,
        0.0f,
      };
      void* p0 = CL_GLOBAL_PTR(uint32_t, g_Player0Buf, 0x00ad9f28);
      CL_Player_SpawnAt(p0, p0_pos, p0_rot);
      CL_Squad_Recall(p0, 0U);
      menu_slot_u8(0x00ad2e91U)[0] = 0U;
      CL_Fx_CreateSoulCrest(p0);
      CL_Fx_SpawnAuraSmokeTask00490330(act, 0xf0U);
      CL_Cpc_SetMotionClip(act, 0x10aU);
      act[0x1da] = static_cast<uint8_t>(act[0x1da] + 1U);
      return;
    }

    case 3U:
      if (rd_i16(act, 0x6a8U) == 0x140) {
        const uint8_t* bone = cl_ptr32_decode<const uint8_t>(rd_u32(act, 0x2ecU));
        if (bone != nullptr) {
          const float pos[4] = {
            rd_f32(bone, 0xf0U),
            rd_f32(act, 0x240U),
            rd_f32(bone, 0xf8U),
            1.0f,
          };
          CL_Fx_SpawnShockwave(pos);
        }
        CL_Pad_SetVibration(0x28, 0x32, 0xe6, -1, 0);
      }
      if (act[0x716] == 0U) {
        return;
      }
      act[0x1da] = static_cast<uint8_t>(act[0x1da] + 1U);
      act[0x1e48] = 1U;
      wr_i16(act, 0x1dcU, 0x80);
      wr_i16(act, 0x1deU, 1);
      // fallthrough
    case 4U: {
      menu_slot_u8(0x00adbd39U)[0] = 1U;
      int16_t fade = static_cast<int16_t>(rd_i16(act, 0x1dcU) - rd_i16(act, 0x1deU));
      if (fade <= 1) {
        fade = 1;
      }
      wr_i16(act, 0x1dcU, fade);
      const uint8_t fade_b = static_cast<uint8_t>(fade & 0xff);
      act[0x900] = fade_b;
      if (fade_b == 1U) {
        act[0x1e10] = 2U;
        act[0x1da] = static_cast<uint8_t>(act[0x1da] + 1U);
      }
      return;
    }

    default:
      act[0x1e10] = 2U;
      CL_Enemy_FreeAndDrop(act);
      return;
  }
}

// 0x0044d080
extern "C" void CL_CDECL CL_Enemy_VA_0044d080(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  typedef void (CL_CDECL* ActCb)(void*);
  ActCb cb = reinterpret_cast<ActCb>(cl_ptr32_decode<void>(rd_u32(act, 0x1c8U)));
  if (cb != nullptr) {
    cb(act);
  }
}

// 0x0044d090
extern "C" void CL_CDECL CL_Enemy_VA_0044d090(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  typedef void (CL_CDECL* ActCb)(void*);
  ActCb cb = nullptr;
  switch (act[0x1df9]) {
    case 0U: cb = &CL_Enemy_ExplodeAndFree0044c770; break;
    case 1U: cb = &cl_boss_sub_0044c7e0; break;
    case 2U:
    case 3U:
    case 4U:
    case 5U: cb = &CL_Enemy_SpReturnIdle; break;
    case 6U: cb = &cl_boss_sub_0044cb00; break;
    case 7U: cb = &cl_boss_sub_0044cca0; break;
    case 8U: cb = &cl_boss_sub_0044ce80; break;
    default: break;
  }
  if (cb != nullptr) {
    wr_u32(act, 0x1c8U, cl_ptr32_encode(reinterpret_cast<const void*>(cb)));
    cb(act);
  } else {
    wr_u32(act, 0x1c8U, 0U);
  }
}

// 0x0044d130
extern "C" void CL_CDECL CL_Enemy_VA_0044d130(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  act[0x1d3] = 0U;
  act[0x900] = 0x80U;
  wr_u16(act, 0x1e2U, 0x80U);
  act[0x188] = 0U;
  act[0x194] = 0U;
  CL_Player_ZeroVel(act);
  CL_Cpc_SetMotionClip(act, 0x104U);
  const uint8_t* p00 = cl_ptr32_decode<const uint8_t>(rd_u32(menu_slot_u8(0x00ad62b8U), 0U));
  const uint32_t slot = static_cast<uint32_t>(rd_u16(act, 0x1ceU));
  const uint32_t val = p00 ? rd_u32(p00, slot * 0x10U + 0x3778U) : 0U;
  wr_u16(act, 0x1e4aU, 0U);
  wr_u32(act, 0x1e4cU, val);
  act[0x1e48] = 1U;
}

// 0x0044d470
extern "C" void CL_CDECL CL_Enemy_VA_0044d470(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  const uint8_t* p0 = reinterpret_cast<const uint8_t*>(
      CL_GLOBAL_PTR(uint32_t, g_Player0Buf, 0x00ad9f28));
  if (rd_u16(p0, 0x1ceU) == 0U) {
    CL_Actor_ResetMotionFields(menu_slot_u8(0x00ad2e58U));
  }
  CL_Unk0044d530(act, 0U, 0xffffU);
  for (int32_t i = 0; i < 5; ++i) {
    CL_Enemy_ReleaseSubSlot0044d4e0(act, i);
  }
  uint8_t* sub = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x1e9cU));
  if (sub != nullptr) {
    wr_u32(sub, 0xa0U,
           cl_ptr32_encode(reinterpret_cast<const void*>(&CL_WaveSpawner_ClearForceKillNoDrop)));
  }
  uint8_t* bone = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x2f0U));
  if (bone != nullptr) {
    CL_Vec4_Copy(bone + 0x8c8U, act + 0x1ea0U);
  }
}

// 0x0044d550
extern "C" void CL_CDECL CL_Enemy_VA_0044d550(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  const uint16_t cnt = static_cast<uint16_t>(rd_u16(act, 0x1dcU) + 1U);
  wr_u16(act, 0x1dcU, cnt);

  switch (act[0x1da]) {
    case 0U:
      wr_u16(act, 0x1dcU, 0U);
      act[0x1da] = 1U;
      return;

    case 1U:
      CL_StageCutscene_Start(3U, 0, 0x21U);
      CL_Fx_SpawnAuraSmokeTask00490330(act, 0x26cU);
      act[0x1da] = 2U;
      // fallthrough
    case 2U: {
      const float p0_pos[4] = { 50.0f, 0.0f, 40.0f, 1.0f };
      float p0_rot[4] = {
        0.0f,
        CL_Vec3_Atan2DeltaXZ(p0_pos, reinterpret_cast<const float*>(act + 0x750U)),
        0.0f,
        0.0f,
      };
      void* p0 = CL_GLOBAL_PTR(uint32_t, g_Player0Buf, 0x00ad9f28);
      CL_Player_SpawnAt(p0, p0_pos, p0_rot);
      CL_Squad_Recall(p0, 0U);
      menu_slot_u8(0x00ad2e91U)[0] = 0U;
      if (rd_u16(p0, 0x1ceU) == 0U) {
        CL_Fx_CreateSoulCrest(p0);
      }
      CL_Cpc_SetMotionClip(act, 0x10aU);
      act[0x1da] = 3U;
      return;
    }

    case 3U:
      if (cnt == 0x3cU) {
        CL_Sound_PlayActorBoneSe(0x70300U, nullptr, 0, 1U);
      }
      if (rd_u16(act, 0x1dcU) == 0x64U) {
        CL_Pad_SetVibration(0x109, 0x212, 0x46, 0, 0);
        CL_Sound_PlayActorBoneSe(0x70400U, nullptr, 0, 1U);
      }
      if (rd_i16(act, 0x1dcU) > 0x212) {
        CL_Sound_PlayActorBoneSe(0x70500U, nullptr, 0, 1U);
        act[0x1da] = 4U;
      }
      return;

    case 4U:
      wr_u16(act, 0x1deU, 0x80U);
      wr_u16(act, 0x1e0U, 2U);
      act[0x1da] = 5U;
      // fallthrough
    case 5U: {
      menu_slot_u8(0x00adbd39U)[0] = 1U;
      int16_t fade = static_cast<int16_t>(rd_i16(act, 0x1deU) - rd_i16(act, 0x1e0U));
      if (fade <= 1) {
        fade = 1;
      }
      wr_i16(act, 0x1deU, fade);
      const uint8_t fade_b = static_cast<uint8_t>(fade & 0xff);
      act[0x900] = fade_b;
      if (fade_b == 1U) {
        act[0x1e10] = 2U;
        act[0x1da] = 6U;
      }
      return;
    }

    default:
      act[0x1e10] = 2U;
      CL_Enemy_FreeAndDrop(act);
      return;
  }
}

// 0x0044d770
extern "C" void CL_CDECL CL_Enemy_VA_0044d770(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  const uint8_t st = act[0x1d9];
  if (st != 0U && st != 1U) {
    return;
  }
  if (st == 0U) {
    act[0x1d9] = static_cast<uint8_t>(st + 1U);
    act[0x1da] = 0U;
    if (act[0x1df6] != 1U) {
      CL_Player_ZeroVel(act);
    }
    act[0x1f1d] = 0U;
  }
  const uint8_t sub = act[0x1df9];
  if (sub == 0U) {
    CL_Boss_IdleState0044d3f0(act);
  } else if (sub < 15U) {
    CL_Enemy_SpReturnIdle(act);
  }
}

// 0x0044f4d0
extern "C" void CL_CDECL CL_Enemy_VA_0044f4d0(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  act[0x1df6] = 0U;
  CL_Player_ResetComboState(act);
  CL_Player_ZeroVel(act);
  act[0x188] = 0U;
  act[0x194] = 0U;
  act[0x22] = static_cast<uint8_t>(act[0x22] | 0x10U);
  CL_Cpc_SetMotionClip(act, 0U);
}

// 0x0044f510
extern "C" void CL_CDECL CL_Enemy_VA_0044f510(void* actor) {
  CL_Actor_SetState(actor, 0U);
}

// 0x0044f520
extern "C" void CL_CDECL CL_Enemy_VA_0044f520(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  if (act[0x716] != 0U) {
    CL_Enemy_FreeAndDrop(act);
  }
}

// 0x0044f540
extern "C" void CL_CDECL CL_Enemy_VA_0044f540(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  CL_Pad_SetVibration(0x14, 0x1e, 0xc8, 0, 0);
  CL_Camera_AddShake(3, reinterpret_cast<const float*>(act + 0x750U),
                     30.0f, 0.1f, 1.2f, 0x32, 150.0f);
  CL_Cpc_SetMotionClip(act, 0x11cU);
}

// ============================================================================
// R6-A2: Boss/Actor Main Ticks (0x0044c2e0, 0x0044d1a0, 0x0044d350, 0x0044d7d0, 0x0044f590)
// ============================================================================

// 0x005922a0..0x005924bf (136 dwords = 17 spheres)
static const uint32_t kSpheres_005922a0[136] = {
  0x41500000U, 0xc1c80000U, 0x41200000U, 0x461c3c00U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
  0x40eccccdU, 0xc1000000U, 0x41000000U, 0x461c3c00U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000003U,
  0x40c00000U, 0xc0a00000U, 0x40a00000U, 0x461c3c00U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000005U,
  0x40c00000U, 0xc0a00000U, 0x40a00000U, 0x461c3c00U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000007U,
  0x40c00000U, 0xc0400000U, 0x41100000U, 0x461c3c00U, 0x00000000U, 0x402ccccdU, 0xc0800000U, 0x0000000aU,
  0x40c00000U, 0xc0400000U, 0x41100000U, 0x461c3c00U, 0x00000000U, 0x402ccccdU, 0x40800000U, 0x0000000dU,
  0x40c00000U, 0xc0400000U, 0x41100000U, 0x461c3c00U, 0x00000000U, 0x402ccccdU, 0xc0800000U, 0x00000010U,
  0x40c00000U, 0xc0400000U, 0x41100000U, 0x461c3c00U, 0x00000000U, 0x402ccccdU, 0x40800000U, 0x00000013U,
  0x40e00000U, 0xc1200000U, 0x40800000U, 0x461c3c00U, 0x00000000U, 0x00000000U, 0x3f800000U, 0x0000000cU,
  0x40e00000U, 0xc1200000U, 0x40800000U, 0x461c3c00U, 0x00000000U, 0x00000000U, 0xbf800000U, 0x0000000fU,
  0x40e00000U, 0xc1200000U, 0x40800000U, 0x461c3c00U, 0x00000000U, 0x00000000U, 0x3f800000U, 0x00000012U,
  0x40e00000U, 0xc1200000U, 0x40800000U, 0x461c3c00U, 0x00000000U, 0x00000000U, 0xbf800000U, 0x00000015U,
  0x40800000U, 0xc0a00000U, 0x40a00000U, 0x461c3c00U, 0x40c00000U, 0x00000000U, 0x00000000U, 0x00000006U,
  0x40800000U, 0xc0a00000U, 0x40800000U, 0x461c3c00U, 0x41880000U, 0x00000000U, 0x00000000U, 0x00000006U,
  0x40800000U, 0xc0a00000U, 0x40400000U, 0x461c3c00U, 0x41e00000U, 0x00000000U, 0x00000000U, 0x00000006U,
  0x404ccccdU, 0xc0a00000U, 0x40000000U, 0x461c3c00U, 0x42180000U, 0x00000000U, 0x00000000U, 0x00000006U,
  0x40400000U, 0xc0a00000U, 0x40000000U, 0x461c3c00U, 0x42340000U, 0x00000000U, 0x00000000U, 0x00000006U,
};

// 0x005924c0..0x0059251f (24 dwords = 3 spheres)
static const uint32_t kSpheres_005924c0[24] = {
  0x41400000U, 0xc1900000U, 0x41900000U, 0x461c3c00U, 0xc1900000U, 0x00000000U, 0x40000000U, 0x00000008U,
  0x40e00000U, 0xc1980000U, 0x41980000U, 0x461c3c00U, 0xc1980000U, 0x00000000U, 0x41600000U, 0x00000008U,
  0x40e00000U, 0xc1980000U, 0x41980000U, 0x461c3c00U, 0xc1980000U, 0x00000000U, 0xc1600000U, 0x00000008U,
};

// 0x00680dd8..0x00681057 (17 + 3 = 20 spheres, contiguous)
static uint32_t s_B009Spheres_00680dd8[160] = {};

// 0x0044c2e0 (bounds 0x0044c2e0..0x0044c592, B009 slots 0x07 / 0x19 main tick)
extern "C" void CL_CDECL CL_Enemy_VA_0044c2e0(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  const uint8_t d8 = act[0x1d8];
  if (d8 > 1U) return;                                                   // 0x0044c2f5..0x0044c307
  if (d8 == 0U) {
    std::memcpy(s_B009Spheres_00680dd8, kSpheres_005922a0, sizeof(kSpheres_005922a0));       // 0x0044c308..0x0044c317
    std::memcpy(s_B009Spheres_00680dd8 + 136, kSpheres_005924c0, sizeof(kSpheres_005924c0)); // 0x0044c319..0x0044c328
    wr_u32(act, 0x1e28U, cl_ptr32_encode(s_B009Spheres_00680dd8));       // 0x0044c32a
    act[0x1e21] = 0x11U;                                                 // 0x0044c334
    act[0x1e13] = 0U;                                                    // 0x0044c33b
    uint8_t* sp0 = static_cast<uint8_t*>(CL_WaveSpawner_Alloc());        // 0x0044c342
    wr_u32(act, 0x1e90U, cl_ptr32_encode(sp0));                          // 0x0044c347
    wr_u32(sp0, 0xa0U, 0U);                                              // 0x0044c34d
    sp0[0xaf] = 2U;                                                      // 0x0044c359
    uint8_t* sp1 = static_cast<uint8_t*>(CL_WaveSpawner_Alloc());        // 0x0044c360
    wr_u32(act, 0x1e94U, cl_ptr32_encode(sp1));                          // 0x0044c365
    wr_u32(sp1, 0xa0U, 0U);                                              // 0x0044c36b
    sp1[0xaf] = 2U;                                                      // 0x0044c377
    act[0x1e11] = 0U;                                                    // 0x0044c37e
    wr_u32(act, 0x1e8cU, 0U);                                            // 0x0044c385
    if (rd_u16(act, 0x1ceU) == 7U) {                                     // 0x0044c38b
      uint8_t ent16[16]{};
      wr_i16(ent16, 0U, static_cast<int16_t>(static_cast<int32_t>(rd_f32(act, 0x750U)))); // 0x0044c399
      wr_i16(ent16, 2U, static_cast<int16_t>(static_cast<int32_t>(rd_f32(act, 0x754U)))); // 0x0044c3a4
      wr_i16(ent16, 4U, static_cast<int16_t>(static_cast<int32_t>(rd_f32(act, 0x758U)))); // 0x0044c3b4
      wr_u16(ent16, 6U, 8U);                                             // 0x0044c3d7
      wr_u16(ent16, 8U, 0U);                                             // 0x0044c3de
      ent16[10] = 0U;
      ent16[11] = 0U;
      ent16[12] = 0U;
      ent16[13] = 7U;                                                    // 0x0044c3f2
      ent16[14] = 0x40U;                                                 // 0x0044c3f7
      ent16[15] = 0U;
      uint8_t* sub = static_cast<uint8_t*>(
          CL_Enemy_Spawn(cl_ptr32_decode<void>(rd_u32(act, 0x288U)), 1, ent16)); // 0x0044c401
      sub[0x1d6] = 2U;                                                   // 0x0044c406
      sub[0x1d0] = 1U;                                                   // 0x0044c40d
      sub[0x21]  = 8U;                                                   // 0x0044c414
      const uint32_t sub_h = rd_u32(sub, 0U);                            // 0x0044c418
      wr_u32(act, 0x1e8cU, sub_h);                                       // 0x0044c41b
      CL_Enemy_InitSmokeDebris004368f0(sub_h);                           // 0x0044c421
    }
    act[0x1d8] = static_cast<uint8_t>(act[0x1d8] + 1U);                  // 0x0044c429
  }
  CL_Enemy_TickCore_004779e0(act);                                       // 0x0044c430
  int32_t extra_spheres = 0;                                             // 0x0044c440
  if (rd_u16(act, 0x1ceU) == 7U) {                                       // 0x0044c438
    void* sub = CL_Handle_Resolve(rd_u32(act, 0x1e8cU));                 // 0x0044c451
    if (sub != nullptr && act[0x1e11] == 0U) {                           // 0x0044c45e..0x0044c46a
      if (act[0x2bd] != 0U) {                                            // 0x0044c472
        CL_Alg_SetGroup(act, 0U);                                        // 0x0044c478
      }
      wr_u16(act, 0x190U, 0x400U);                                       // 0x0044c480
      extra_spheres = 1;                                                 // 0x0044c489
    } else {
      if (act[0x2bd] != 1U) {                                            // 0x0044c493
        CL_Alg_SetGroup(act, 1U);                                        // 0x0044c49f
      }
      wr_u16(act, 0x190U, 0x1000U);                                      // 0x0044c4a7
    }
    if (act[0x1df7] == 0x10U && (act[0x1df9] == 8U || act[0x1df9] == 7U)) { // 0x0044c4ae..0x0044c4c3
      wr_u16(act, 0x190U, 0x1000U);                                      // 0x0044c4c5
    }
  }
  uint8_t* sph_base = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x1e28U));    // 0x0044c4cc
  const float* pos = reinterpret_cast<const float*>(act + 0x750U);       // 0x0044c4d2
  for (uint32_t i = 0U; i < 0x11U; ++i) {                                // 0x0044c4f1..0x0044c527
    const uint32_t bone_idx = kSpheres_005922a0[i * 8U + 7U];
    const uint8_t* bone = cl_ptr32_decode<const uint8_t>(rd_u32(act, 0x2e4U + bone_idx * 4U));
    CL_TempMat_Load(bone + 0xc0U);                                       // 0x0044c501
    float* dst = reinterpret_cast<float*>(sph_base + 0x10U + i * 0x20U);
    CL_TempMat_TransformVec3Mat(dst, reinterpret_cast<const float*>(&kSpheres_005922a0[i * 8U + 4U])); // 0x0044c508
    CL_Vec4_SubProxy(dst, dst, pos);                                     // 0x0044c510
  }
  act[0x1e21] = 0x11U;                                                   // 0x0044c52d
  if (extra_spheres != 0) {                                              // 0x0044c534
    act[0x1e21] = 0x14U;                                                 // 0x0044c53c
    for (uint32_t i = 0U; i < 3U; ++i) {                                 // 0x0044c553..0x0044c589
      const uint32_t bone_idx = kSpheres_005924c0[i * 8U + 7U];
      const uint8_t* bone = cl_ptr32_decode<const uint8_t>(rd_u32(act, 0x2e4U + bone_idx * 4U));
      CL_TempMat_Load(bone + 0xc0U);                                     // 0x0044c563
      float* dst = reinterpret_cast<float*>(sph_base + 0x220U + 0x10U + i * 0x20U);
      CL_TempMat_TransformVec3Mat(dst, reinterpret_cast<const float*>(&kSpheres_005924c0[i * 8U + 4U])); // 0x0044c56a
      CL_Vec4_SubProxy(dst, dst, pos);                                   // 0x0044c572
    }
  }
}

// 0x0044d1a0 (bounds 0x0044d1a0..0x0044d1e8, slot 0x1a main tick)
extern "C" void CL_CDECL CL_Enemy_VA_0044d1a0(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  const uint8_t d8 = act[0x1d8];
  if (d8 > 1U) return;                                                   // 0x0044d1ad..0x0044d1b6
  if (d8 == 0U) {
    CL_Cpc_SetMotionClip(act, 0U);                                       // 0x0044d1ba
    act[0x1df6] = 1U;                                                    // 0x0044d1ca
    act[0x1e13] = 0U;                                                    // 0x0044d1d1
    act[0x1d8] = static_cast<uint8_t>(act[0x1d8] + 1U);                  // 0x0044d1d8
  }
  CL_Enemy_TickCore_004779e0(act);                                       // 0x0044d1df
}

// 0x0044d350 (bounds 0x0044d350..0x0044d3e3, slot 0x1b main tick)
extern "C" void CL_CDECL CL_Enemy_VA_0044d350(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  const uint8_t d8 = act[0x1d8];
  if (d8 == 0U) {
    act[0x1e13] = 0U;                                                    // 0x0044d39e
    wr_u32(act, 0x1e88U, 0U);                                            // 0x0044d3a5
    act[0x189] = 0xffU;                                                  // 0x0044d3ba
    act[0x18b] = 0xffU;                                                  // 0x0044d3c0
    act[0x1d8] = static_cast<uint8_t>(act[0x1d8] + 1U);                  // 0x0044d3c6
    if (CL_Player_CheckFall(act) == 0U) {                                // 0x0044d3cc..0x0044d3d6
      CL_Cpc_SetMotionClip(act, 0U);                                     // 0x0044d3da
    }
    return;
  }
  if (d8 != 1U) return;                                                  // 0x0044d362
  const uint32_t cnt = rd_u32(act, 0x1e88U);                             // 0x0044d365
  wr_u32(act, 0x1e88U, cnt + 1U);                                        // 0x0044d370
  if ((cnt & 0x3fU) == 0U) {                                             // 0x0044d36b
    CL_FxTask_SpawnShockwaveDistort(
        reinterpret_cast<const uint32_t*>(act),
        reinterpret_cast<const float*>(act + 0x750U),
        3.0f, 0U, 0U, 0x10U);                                            // 0x0044d38b
  }
  CL_Enemy_TickCore_004779e0(act);                                       // 0x0044d394
}

// 0x0044d7d0 (bounds 0x0044d7d0..0x0044d929, slot 0x1c main tick)
extern "C" void CL_CDECL CL_Enemy_VA_0044d7d0(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  const uint8_t d8 = act[0x1d8];
  if (d8 > 1U) return;                                                   // 0x0044d7e7..0x0044d7f5
  if (d8 == 0U) {
    std::memset(act + 0x1e88U, 0, 0x100U);                               // 0x0044d7f7..0x0044d800
    act[0x1e13] = 0U;                                                    // 0x0044d807
    wr_u32(act, 0x1fcU, 0U);                                             // 0x0044d80d
    wr_u32(act, 0x1f8U, 0U);
    wr_u32(act, 0x1f4U, 0U);
    wr_u32(act, 0x200U, 0x3f800000U);                                    // 0x0044d81f
    wr_u32(act, 0x20cU, 0U);                                             // 0x0044d826
    wr_u32(act, 0x208U, 0U);
    wr_u32(act, 0x204U, 0U);
    wr_u32(act, 0x210U, 0x3f800000U);                                    // 0x0044d838
    act[0x1db] = 0U;                                                     // 0x0044d83f
    act[0x1da] = 0U;
    act[0x1d9] = 0U;
    wr_u16(act, 0x1e2U, 0U);                                             // 0x0044d851
    wr_u16(act, 0x1e0U, 0U);
    wr_u16(act, 0x1deU, 0U);
    wr_u16(act, 0x1a4U, 0U);                                             // 0x0044d866
    act[0x1e30] = 0U;                                                    // 0x0044d86d
    act[0x1e31] = 0xe4U;                                                 // 0x0044d873 (-0x1c)
    act[0x1e32] = 0U;                                                    // 0x0044d87a
    act[0x1e33] = 0U;                                                    // 0x0044d880
    CL_Unk0044da10(act, 0U);                                             // 0x0044d886
    uint8_t* bone = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x2f0U));       // 0x0044d88b
    CL_Vec4_Copy(act + 0x1ea0U, bone + 0x8c8U);                          // 0x0044d89b
    wr_u32(act, 0x1eb4U, rd_u32(bone, 0x8ccU));                          // 0x0044d8ad
    CL_Unk0044d930();                                                    // 0x0044d8b0
    CL_Unk0044d530(act, 0U, 0xffffU);                                    // 0x0044d8b9
    for (int32_t i = 0; i < 5; ++i) {                                    // 0x0044d8c1..0x0044d8d1
      CL_Boss_AllocWaveSpawnerSlot(act, i);                              // 0x0044d8c5
    }
    act[0x1f1c] = 0U;                                                    // 0x0044d8d5 (ebp+0x94)
    CL_Unk00442070(-1);                                                  // 0x0044d8db
    act[0x1d8] = static_cast<uint8_t>(act[0x1d8] + 1U);                  // 0x0044d8ea
    act[0x1df9] = 0U;                                                    // 0x0044d8f0
    CL_Actor_SetState(act, 0U);                                          // 0x0044d8f6
  }
  CL_Enemy_TickCore_004779e0(act);                                       // 0x0044d900
  CL_Boss_TickAmbientSeTimers(act);                                      // 0x0044d906
  if (menu_slot_u8(0x00ad6384U)[0] == 0U) {                              // 0x0044d90b..0x0044d915
    CL_Boss_PhaseMachine0044da20(act);                                   // 0x0044d918
    CL_Boss_TickPhaseController0044e050(act);                            // 0x0044d91e
  }
}

// 0x0044f590 (bounds 0x0044f590..0x0044f5aa, slots 0x60..0x67 main tick)
extern "C" void CL_CDECL CL_Enemy_VA_0044f590(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  const uint8_t* desc = cl_ptr32_decode<const uint8_t>(rd_u32(act, 0x1dc8U));  // 0x0044f597
  const uint32_t* tick_tbl = desc ? cl_ptr32_decode<const uint32_t>(rd_u32(desc, 0x5cU)) : nullptr; // 0x0044f5a3
  const uint8_t st = act[0x1df7];
  if (tick_tbl && st < 18U && tick_tbl[st] != 0U) {
    using TickFn = void(CL_CDECL*)(void*);
    reinterpret_cast<TickFn>(cl_ptr32_decode<void>(tick_tbl[st]))(act); // 0x0044f5a6
  }
}
