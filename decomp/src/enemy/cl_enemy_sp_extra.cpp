// Clean C++ decompilation of 25 regular-enemy AI and sp_disp handlers
// (extracted from ChaosLegion.exe: 0x00468c10..0x00477000).
// @file cl_enemy_sp_extra.cpp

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
extern "C" void     CL_CDECL CL_Unk00436e40(void);                                                                  // 0x00436e40
extern "C" void     CL_CDECL CL_Unk004376a0(void* actor);                                                           // 0x004376a0
extern "C" float    CL_CDECL CL_Angle_StepTowards(float target, float cur, float max_step);                         // 0x00437890
extern "C" void     CL_CDECL CL_NoOp_00405ba0(void);                                                                // 0x00405ba0
extern "C" void     CL_CDECL CL_Enemy_State1_TurnInit_B(void* actor);                                               // 0x00477da0
extern "C" void     CL_CDECL CL_Enemy_State2_WalkTick(void* actor);                                                 // 0x00477de0
extern "C" void     CL_CDECL CL_Enemy_State3_RunTick(void* actor);                                                  // 0x00478200
extern "C" void     CL_CDECL CL_Enemy_SpReturnIdle(void* actor);                                                    // 0x0047dad0
extern "C" uint32_t CL_CDECL CL_Unk0046eb60(void* actor);                                                           // 0x0046eb60
extern "C" uint32_t CL_CDECL CL_Enemy_IsIdleAnimReady(const void* actor);                                           // 0x00473b20
extern "C" void     CL_CDECL CL_Sound_InitIdleSeTimer(void* actor);                                                 // 0x004816f0
extern "C" void     CL_CDECL CL_Fx_SpawnDeathAura(const void* actor_obj, uint16_t dur);                             // 0x004909d0
extern "C" uint32_t CL_CDECL CL_Camera_AreActorsOutsideRadii(const void* a, const void* b);                         // 0x004e43a0
extern "C" void     CL_CDECL CL_Vec3_ScaleKeepW(float* out4, const float* in4, float s);                            // 0x004f6c30
extern "C" float    CL_CDECL CL_Vec3_SetLen(float* out4, const float* in4, float target_len);                       // 0x004fcbd0
extern "C" void     CL_CDECL CL_Vec3_ClampXZ(float* out4, const float* in4, float lo, float hi);                    // 0x004fccd0
extern "C" uint64_t CL_CDECL CL_Stage_EvalFloor(float* floor_out, const float* pos);                                // 0x00505570
extern "C" uint32_t CL_CDECL CL_Enemy_GetPhaseDesc005c9888(void);                                                   // 0x005c9888
extern "C" void     CL_CDECL CL_Player_ResetComboState(void* actor_obj);                                            // 0x0047e8c0
extern "C" void     CL_CDECL CL_Player_StepVel(void* actor_obj);                                                    // 0x0047e8f0
extern "C" uint32_t CL_CDECL CL_Player_CheckLandingAllFeet(const void* actor_obj);                                  // 0x0047f360
extern "C" void     CL_CDECL CL_Sound_PlaySe(int32_t se_id, int32_t vol, int32_t pan, int32_t prio);                // 0x00481860
extern "C" void*    CL_CDECL CL_Fx_SpawnDisintegrateTask00491e50(void* actor_ptr);                                  // 0x00491e50
extern "C" void     CL_CDECL CL_Fx_SpawnScaledExplosion00495c20(const float* pos4, float scale);                    // 0x00495c20
extern "C" void     CL_CDECL CL_Fx_SpawnLegionAura(void* actor_ptr);                                                // 0x004a0800
extern "C" void     CL_CDECL CL_Proj_SpawnGrowOrb(const uint32_t* owner, const uint32_t* pos4, int32_t slot_id);    // 0x004a7cd0
extern "C" void     CL_CDECL CL_Fx_SpawnDebrisBurst64Task(const uint32_t* owner, const void* pos, uint32_t param_3, uint32_t param_4); // 0x004bc870
extern "C" uint8_t* CL_CDECL CL_Proj_SpawnLightningChain(const uint8_t* actor, uint8_t* parent_trail, uint32_t flag_ptr_h, int32_t param4); // 0x004d80c0
extern "C" void     CL_CDECL CL_Vec3_NormalizeScaleCopyW(float* out4, const float* in4, float scale);               // 0x004ebe10
extern "C" float    CL_CDECL CL_Vec3_Atan2DeltaXZ(const float* from, const float* to);                              // 0x004fcba0
extern "C" void     CL_CDECL CL_Vec4_ScaleProxy(float* out, const float* v, float scale);                           // 0x004fd000
extern "C" void     CL_CDECL CL_Mat4_ToEulerXYZ_004fd3f0(float* out_euler, const float* mat_in);                    // 0x004fd3f0
extern "C" void     CL_CDECL CL_Vec4_Add(float* out, const float* a, const float* b);                               // 0x005440e0
extern "C" uint32_t CL_CDECL CL_Pad_SetVibration(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e);            // 0x00578ec0
extern "C" void     CL_CDECL CL_GameMode_DummyIdle(void);                                                           // 0x0044e2c0
extern "C" void     CL_CDECL CL_Unk00469df0(void* actor, int32_t update_pos);                                       // 0x00469df0
extern "C" uint8_t  CL_CDECL CL_Squad_ForceTargetSlotMgr(const int32_t* val_ptr, uint32_t op);                      // 0x0046e180
extern "C" uint32_t CL_CDECL CL_Unk0046ea20(const void* actor);                                                     // 0x0046ea20
extern "C" void     CL_CDECL CL_Unk004722c0(void* actor);                                                           // 0x004722c0
extern "C" void     CL_CDECL CL_Unk00472300(void* actor);                                                           // 0x00472300
extern "C" float    CL_CDECL CL_Actor_GetPitchToTarget(const void* src_actor, const void* dst_actor);               // 0x004740b0
extern "C" void     CL_CDECL CL_Enemy_TurretVolleyState00474220(void* actor_v);                                      // 0x00474220
extern "C" void     CL_CDECL CL_Enemy_TickStrafeBurst004745a0(void* actor_ptr);                                     // 0x004745a0
extern "C" float    CL_CDECL CL_Unk00474c70(const void* actor);                                                     // 0x00474c70
extern "C" float    CL_CDECL CL_Unk00478920(const void* a, const void* b);                                          // 0x00478920
extern "C" float    CL_CDECL CL_Player_GetStickYawDiff(const void* actor_obj, int32_t want_abs);                    // 0x0047daf0
extern "C" float    CL_CDECL CL_Unk0047e290(const void* a, const void* b);                                          // 0x0047e290
extern "C" void     CL_CDECL CL_Actor_SetState(void* actor_obj, uint8_t new_state);                                 // 0x0047e810
extern "C" void     CL_CDECL CL_Player_ApplyVelThunk(void* actor_obj);                                              // 0x0047eab0
extern "C" void     CL_CDECL CL_Player_StepTurnVel(void* actor_obj, float frames, float dist);                      // 0x0047eac0
extern "C" void     CL_CDECL CL_Unk0047eb80(void* actor, float dur, float height, const float* target_pos);         // 0x0047eb80
extern "C" void     CL_CDECL CL_Player_ZeroVel(void* actor_obj);                                                    // 0x0047ef50
extern "C" void     CL_CDECL CL_Player_LerpYaw(void* actor_obj, float target_yaw, float step);                      // 0x0047ef90
extern "C" uint32_t CL_CDECL CL_Player_CheckFootGround(const void* actor_obj);                                      // 0x0047f210
extern "C" uint32_t CL_CDECL CL_Player_CheckFall(void* actor_obj);                                                  // 0x0047fa90
extern "C" uint32_t CL_CDECL CL_Enemy_CheckLedgeHeight(const void* actor);                                          // 0x0047fad0
extern "C" void     CL_CDECL CL_Actor_ResetMotionFields(uint8_t* act);                                               // 0x00480430
extern "C" int32_t  CL_CDECL CL_Actor_CheckYawCollisionState004809f0(void* actor);                                  // 0x004809f0
extern "C" uint32_t CL_CDECL CL_Sound_PlayActorCatSe(uint32_t cat, int32_t idx, const float* pos, void* actor_obj); // 0x00480d90
extern "C" void     CL_CDECL CL_Sound_TickIdleSeTimer(void* actor);                                                 // 0x00481740
extern "C" void     CL_CDECL CL_Unk00481780(void* actor);                                                           // 0x00481780
extern "C" void     CL_CDECL CL_Unk00481790(void* actor);                                                           // 0x00481790
extern "C" void     CL_CDECL CL_Sound_PlayActorBoneSe(uint32_t se_id, void* actor_obj, int32_t bone_idx, uint32_t flags_arg); // 0x004822d0
extern "C" void     CL_CDECL CL_Sound_PlaySe3DOpt(int32_t se_id, const float* pos, uint32_t flags_arg);             // 0x00482370
extern "C" void     CL_CDECL CL_Proj_SpawnFireball004a8800(const void* owner_v, const uint32_t* pos4, const float* dir4); // 0x004a8800
extern "C" void     CL_CDECL CL_Proj_SpawnBallisticTrailBone(uint32_t* owner);                                      // 0x004abaa0
extern "C" uint32_t CL_CDECL CL_Proj_SpawnBoltCapsule(
    const uint8_t* actor, const float* pos4, const float* dir4,
    uint32_t dur1, uint32_t dur3, uint32_t dur7, int32_t kind);                                                     // 0x004c77f0
extern "C" uint32_t CL_CDECL CL_Proj_SpawnOrb004dac70(
    const void* owner_v, const float* pos4, const float* dir4, uint32_t param_4);                                   // 0x004dac70
extern "C" void*    CL_CDECL CL_Handle_Resolve(uint32_t handle);                                                    // 0x004eb000
extern "C" void     CL_CDECL CL_Fx_Vec3TransformCoordMat(float* out4, const float* m, const float* v4);             // 0x004eb300
extern "C" int32_t  CL_CDECL CL_Fx_RandMod(int32_t max_val);                                                        // 0x004eb390
extern "C" float    CL_CDECL CL_Vec3_LengthProxy(const float* v);                                                   // 0x004ebd20
extern "C" uint32_t CL_CDECL CL_Cpc_SetMotionClip(void* actor_obj, uint32_t motion_id);                             // 0x004efb60
extern "C" uint8_t  CL_CDECL CL_Cpc_SetMotionClipBlend(void* actor_obj, uint32_t motion_id, uint32_t blend_frames); // 0x004f00e0
extern "C" uint32_t CL_CDECL CL_Cpc_StepMotionTime(void* actor_obj, uint8_t layer, float delta, int8_t mode);       // 0x004f08d0
extern "C" void     CL_CDECL CL_Cpc_EnableLayer(void* skel_block, uint32_t layer);                                  // 0x004f0c20
extern "C" uint32_t CL_CDECL CL_Cpc_DisableLayer(void* skel_block, uint32_t layer);                                 // 0x004f0c40
extern "C" uint32_t CL_CDECL CL_Rand16(void);                                                                       // 0x004facd0
extern "C" float    CL_CDECL CL_Vec3_Atan2XZ(const float* v);                                                       // 0x004fcb90
extern "C" float    CL_CDECL CL_Vec3_LenXZ(const float* v);                                                         // 0x004fcc90
extern "C" void     CL_CDECL CL_Vec4_AddProxy(float* out, const float* a, const float* b);                          // 0x004fd020
extern "C" void     CL_CDECL CL_Vec4_SubProxy(float* out, const float* a, const float* b);                          // 0x004fd040
extern "C" float    CL_CDECL CL_Math_Fabs(float x);                                                                 // 0x004fd4b0
extern "C" float    CL_CDECL CL_Vec3_Dot(const float* a, const float* b);                                           // 0x00543f50
extern "C" void     CL_CDECL CL_Vec4_Sub(float* out, const float* a, const float* b);                               // 0x00544140
extern "C" void     CL_CDECL CL_Enemy_FreeAndDrop(void* actor);                                                     // 0x005026e0
extern "C" void     CL_CDECL CL_WaveSpawner_ClearForceKill(uint8_t* sp);                                            // 0x00507030

// --- Unaligned / strict-aliasing-safe memory helpers ------------------------
namespace {

static inline uint16_t rd_u16(const void* base, size_t off) {
  uint16_t v = 0U;
  std::memcpy(&v, static_cast<const uint8_t*>(base) + off, sizeof(v));
  return v;
}

static inline int16_t rd_i16(const void* base, size_t off) {
  int16_t v = 0;
  std::memcpy(&v, static_cast<const uint8_t*>(base) + off, sizeof(v));
  return v;
}

static inline uint32_t rd_u32(const void* base, size_t off) {
  uint32_t v = 0U;
  std::memcpy(&v, static_cast<const uint8_t*>(base) + off, sizeof(v));
  return v;
}

[[maybe_unused]] static inline int32_t rd_i32(const void* base, size_t off) {
  int32_t v = 0;
  std::memcpy(&v, static_cast<const uint8_t*>(base) + off, sizeof(v));
  return v;
}

static inline float rd_f32(const void* base, size_t off) {
  float v = 0.0f;
  std::memcpy(&v, static_cast<const uint8_t*>(base) + off, sizeof(v));
  return v;
}

static inline void wr_u16(void* base, size_t off, uint16_t v) {
  std::memcpy(static_cast<uint8_t*>(base) + off, &v, sizeof(v));
}

static inline void wr_u32(void* base, size_t off, uint32_t v) {
  std::memcpy(static_cast<uint8_t*>(base) + off, &v, sizeof(v));
}

static inline void wr_f32(void* base, size_t off, float v) {
  std::memcpy(static_cast<uint8_t*>(base) + off, &v, sizeof(v));
}

static inline uint8_t* player0_ptr(void) {
  return reinterpret_cast<uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_Player0Buf, 0x00ad9f28));
}

static inline float wrap_angle_pi(float a) {
  if (a > 3.1415927f) {
    return a - 6.2831855f;
  }
  if (a < -3.1415927f) {
    return a + 6.2831855f;
  }
  return a;
}

static inline float clamp_f32(float v, float lo, float hi) {
  if (v < lo) {
    return lo;
  }
  if (v > hi) {
    return hi;
  }
  return v;
}

static inline void reset_e014_hp_timers(uint8_t* act) {
  const uint8_t* st = cl_ptr32_decode<const uint8_t>(rd_u32(act, 0x1e2cU));
  wr_u16(act, 0x1dfeU, 0U);
  wr_u16(act, 0x1e00U, (st != nullptr) ? rd_u16(st, 2U) : 0U);
}

// 0x005c54a8: pitch-band clip IDs for 0x00468c10
static const uint16_t kPitchClips_005c54a8[3] = {0x0200U, 0x0202U, 0x0204U};

// 0x005c562c: walk/strafe speed scale table
static const float kSpeedScale_005c562c[8] = {
    0.25f, 0.5f, 0.75f, 1.0f, 1.25f, 1.5f, 1.75f, 2.0f};

// 0x005c6b98: pitch-band clip IDs for 0x00474920
static const uint16_t kPitchClips_005c6b98[3] = {0x024eU, 0x0250U, 0x0252U};

// Shared helper for 0x00475a30, 0x00476430, and 0x00476da0.
static void chase_target_approach_tick(void* actor, float stop_dist, uint16_t close_clip) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  uint8_t* tgt = static_cast<uint8_t*>(CL_Handle_Resolve(rd_u32(act, 0x284U)));
  if (CL_Player_CheckFall(act) != 0U) {
    return;
  }
  const uint8_t sub = act[0x1da];
  if (sub == 0U) {
    const uint8_t* desc = cl_ptr32_decode<const uint8_t>(rd_u32(act, 0x1dc8U));
    act[0x1da] = 1U;
    if (desc != nullptr) {
      wr_u32(act, 0x200U, rd_u32(desc, 0x10U));
      wr_u32(act, 0x210U, rd_u32(desc, 0x14U));
    }
    const int32_t r = static_cast<int32_t>(CL_Rand16() & 0xffffU) % 0xb4;
    wr_u16(act, 0x1e0U, static_cast<uint16_t>(0xf0 + r));
  } else if (sub == 1U) {
    // proceed to chase tick below
  } else if (sub == 2U) {
    if (act[0x716] != 0U) {
      CL_Actor_SetState(act, 0U);
    }
    return;
  } else {
    return;
  }

  if (tgt != nullptr) {
    float diff[4];
    CL_Vec4_SubProxy(
        diff,
        reinterpret_cast<const float*>(act + 0x750U),
        reinterpret_cast<const float*>(tgt + 0x750U));
    diff[1] = 0.0f;
    const float len = CL_Vec3_LengthProxy(diff);
    const float* r_tgt = cl_ptr32_decode<const float>(rd_u32(tgt, 0x1e28U));
    const float* r_act = cl_ptr32_decode<const float>(rd_u32(act, 0x1e28U));
    const float gap = len - ((r_tgt ? *r_tgt : 0.0f) + (r_act ? *r_act : 0.0f));
    if (gap < stop_dist) {
      if (close_clip == 0U) {
        act[0x1db] = 0U;
        act[0x1da] = 0U;
        act[0x1d9] = 0U;
        act[0x1df9] = 0x0eU;
      } else {
        act[0x1da] = static_cast<uint8_t>(act[0x1da] + 1U);
        CL_Cpc_SetMotionClip(act, close_clip);
      }
      return;
    }

    const float tgt_yaw = CL_Vec3_Atan2XZ(diff);
    wr_f32(act, 0x1e60U, tgt_yaw);
    const float dyaw = wrap_angle_pi(tgt_yaw - rd_f32(act, 0x744U));
    if (CL_Math_Fabs(dyaw) <= 1.5707964f) {
      const uint8_t* desc = cl_ptr32_decode<const uint8_t>(rd_u32(act, 0x1dc8U));
      const float step = (desc != nullptr) ? rd_f32(desc, 8U) : 0.0f;
      CL_Player_LerpYaw(act, rd_f32(act, 0x1e60U), step);
      wr_u32(act, 0x744U, rd_u32(act, 0x1dd4U));
      if (CL_Actor_CheckYawCollisionState004809f0(act) != 0) {
        return;
      }
      CL_Player_ApplyVelThunk(act);
      if (rd_u16(act, 0x1e02U) <= 5U) {
        const uint16_t prev = rd_u16(act, 0x1e0U);
        wr_u16(act, 0x1e0U, static_cast<uint16_t>(prev - 1U));
        if (prev != 0U) {
          return;
        }
      }
    }
  }

  act[0x1da] = static_cast<uint8_t>(act[0x1da] + 1U);
  CL_Cpc_SetMotionClipBlend(act, 0x10U, 0x32U);
}

// Shared helper for 0x00475e00 and 0x00477000.
static void fly_approach_tick(void* actor, bool rand_bit0_only) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  uint8_t* tgt = static_cast<uint8_t*>(CL_Handle_Resolve(rd_u32(act, 0x284U)));
  if (CL_Player_CheckFall(act) != 0U) {
    return;
  }
  if (tgt == nullptr) {
    CL_Actor_SetState(act, 0U);
  }
  if (rd_u16(act, 0x1e02U) > 0x3cU) {
    CL_Actor_SetState(act, 0U);
  }
  const uint16_t hp_lim = rd_u16(act, 0x2caU);
  if ((hp_lim != 0U) && (hp_lim < rd_u16(act, 0x1e04U))) {
    CL_Actor_SetState(act, 0U);
  }

  const uint8_t sub = act[0x1da];
  if (sub == 0U) {
    act[0x1da] = static_cast<uint8_t>(sub + 1U);
    act[0x1db] = 0U;
    CL_Cpc_SetMotionClipBlend(act, 4U, 0x14U);
    const uint8_t* desc = cl_ptr32_decode<const uint8_t>(rd_u32(act, 0x1dc8U));
    if (desc != nullptr) {
      wr_u32(act, 0x200U, rd_u32(desc, 0x18U));
      wr_u32(act, 0x210U, rd_u32(desc, 0x1cU));
    }
    wr_f32(act, 0x27cU, 10.0f);
    for (int i = 0; i < 3; ++i) {
      const uint32_t r = CL_Rand16();
      const bool pos_sign = rand_bit0_only ? ((r & 1U) != 0U) : ((r & 0xffffU) != 0U);
      wr_f32(act, 0x254U + static_cast<size_t>(i) * 4U, pos_sign ? 100.0f : -100.0f);
    }
  } else if (sub != 1U) {
    return;
  }

  if (tgt == nullptr) {
    return;
  }

  float dest_pos[4];
  float diff_dest[4];
  float diff_tgt[4];
  CL_Vec4_AddProxy(
      dest_pos,
      reinterpret_cast<const float*>(tgt + 0x750U),
      reinterpret_cast<const float*>(act + 0x254U));
  CL_Vec4_SubProxy(
      diff_dest,
      reinterpret_cast<const float*>(act + 0x750U),
      dest_pos);
  const float len_xz_dest = CL_Vec3_LenXZ(diff_dest);
  const float dy_sq = diff_dest[1] * diff_dest[1];
  const float rad_dest = std::sqrt(len_xz_dest);
  wr_f32(act, 0x274U, rad_dest);

  CL_Vec4_SubProxy(
      diff_tgt,
      reinterpret_cast<const float*>(act + 0x750U),
      reinterpret_cast<const float*>(tgt + 0x750U));
  (void)CL_Vec3_LenXZ(diff_tgt);
  const float yaw_tgt = CL_Vec3_Atan2XZ(diff_tgt);

  if (len_xz_dest < 0.001f) {
    wr_u16(act, 0x1e5cU, 0xffffU);
    wr_u16(act, 0x1e68U, 0U);
    CL_Actor_SetState(act, 0U);
    return;
  }

  const float yaw_dest = CL_Vec3_Atan2XZ(diff_dest);
  wr_f32(act, 0x1e60U, yaw_dest);
  const uint8_t* desc = cl_ptr32_decode<const uint8_t>(rd_u32(act, 0x1dc8U));
  const float diff_fwd = yaw_tgt - yaw_dest;

  auto set_fly_fwd = [&]() {
    if (act[0x1db] != 0U) {
      act[0x1db] = 0U;
      CL_Cpc_SetMotionClipBlend(act, 4U, 0x14U);
      if (desc != nullptr) {
        wr_u32(act, 0x200U, rd_u32(desc, 0x18U));
        wr_u32(act, 0x210U, rd_u32(desc, 0x1cU));
      }
    }
  };
  auto set_fly_back = [&]() {
    if (act[0x1db] != 3U) {
      act[0x1db] = 3U;
      CL_Cpc_SetMotionClipBlend(act, 6U, 0x14U);
      if (desc != nullptr) {
        wr_f32(act, 0x200U, -rd_f32(desc, 0x28U));
        wr_f32(act, 0x210U, -rd_f32(desc, 0x2cU));
      }
    }
  };
  auto set_fly_strafe_pos = [&]() {
    act[0x1db] = 2U;
    CL_Cpc_SetMotionClipBlend(act, (act[0x1e13] != 0U) ? 10U : 8U, 0x14U);
    if (desc != nullptr) {
      wr_u32(act, 0x200U, rd_u32(desc, 0x28U));
      wr_u32(act, 0x210U, rd_u32(desc, 0x2cU));
    }
  };
  auto set_fly_strafe_neg = [&]() {
    act[0x1db] = 1U;
    CL_Cpc_SetMotionClipBlend(act, (act[0x1e13] != 0U) ? 8U : 10U, 0x14U);
    if (desc != nullptr) {
      wr_u32(act, 0x200U, rd_u32(desc, 0x30U));
      wr_u32(act, 0x210U, rd_u32(desc, 0x34U));
    }
  };

  if (diff_fwd >= 0.3926991f) {
    const uint8_t dir_state = act[0x1db];
    if (dir_state == 2U) {
      if (diff_fwd > 1.217367f) {
        set_fly_back();
      }
    } else if (dir_state == 3U) {
      if (diff_fwd < 1.178097f) {
        set_fly_strafe_pos();
      }
    } else if (diff_fwd <= 1.178097f) {
      if (dir_state != 2U) {
        set_fly_strafe_pos();
      }
    } else {
      set_fly_back();
    }
  } else {
    const float diff_rev = yaw_dest - yaw_tgt;
    if (diff_rev >= 0.3926991f) {
      const uint8_t dir_state = act[0x1db];
      if (dir_state == 1U) {
        if (diff_rev > 1.217367f) {
          set_fly_back();
        }
      } else if (dir_state == 3U) {
        if (diff_rev < 1.178097f) {
          set_fly_strafe_neg();
        }
      } else if (diff_rev <= 1.178097f) {
        if (dir_state != 1U) {
          set_fly_strafe_neg();
        }
      } else {
        set_fly_back();
      }
    } else {
      set_fly_fwd();
    }
  }

  wr_f32(act, 0x744U, yaw_tgt);
  wr_f32(act, 0x1dd4U, rd_f32(act, 0x1e60U));
  CL_Player_ApplyVelThunk(act);

  const float thresh = rd_f32(act, 0x27cU);
  if (dy_sq < thresh * thresh) {
    wr_u16(act, 0x1e68U, 0U);
  } else {
    const uint16_t v = (rd_f32(act, 0x754U) <= rd_f32(act, 0x258U)) ? 1U : 0xffffU;
    wr_u16(act, 0x1e68U, v);
  }

  if (rad_dest < rd_f32(act, 0x27cU)) {
    wr_u16(act, 0x1e5cU, 0xffffU);
    wr_u16(act, 0x1e68U, 0U);
    CL_Actor_SetState(act, 0U);
  }
}

} // namespace

// ---------------------------------------------------------------------------
// 1. 0x00468c10
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Enemy_VA_00468c10(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  uint8_t* tgt = static_cast<uint8_t*>(CL_Handle_Resolve(rd_u32(act, 0x284U)));
  if (CL_Player_CheckFall(act) != 0U) {
    return;
  }

  switch (act[0x1da]) {
    case 0U: {
      CL_Cpc_SetMotionClipBlend(act, 0x212U, 0x1eU);
      const int16_t frames = static_cast<int16_t>(rd_i16(act, 0x6a6U) - 10);
      wr_f32(act, 0x1dd8U, 0.0f);
      wr_u16(act, 0x1dcU, static_cast<uint16_t>(frames));
      if (tgt != nullptr) {
        float diff[4];
        CL_Vec4_SubProxy(
            diff,
            reinterpret_cast<const float*>(act + 0x750U),
            reinterpret_cast<const float*>(tgt + 0x750U));
        diff[1] = 0.0f;
        float desired_yaw = rd_f32(act, 0x744U);
        if (CL_Vec3_LengthProxy(diff) > 0.01f) {
          desired_yaw = clamp_f32(CL_Vec3_Atan2XZ(diff), -3.1415927f, 3.1415927f);
        }
        const float dyaw = wrap_angle_pi(desired_yaw - rd_f32(act, 0x744U));
        wr_f32(act, 0x1dd8U, dyaw);
        if (CL_Math_Fabs(dyaw) < 0.02f) {
          wr_f32(act, 0x1dd8U, 0.0f);
          wr_f32(act, 0x744U, desired_yaw);
          wr_f32(act, 0x1dd4U, desired_yaw);
        }
        const float cur_step = rd_f32(act, 0x1dd8U);
        if (cur_step != 0.0f) {
          wr_f32(act, 0x1dd8U, cur_step / static_cast<float>(rd_i16(act, 0x1dcU)));
        }
      }
      act[0x1da] = 1U;
      break;
    }
    case 1U: {
      const int16_t rem = static_cast<int16_t>(rd_i16(act, 0x1dcU) - 1);
      wr_u16(act, 0x1dcU, static_cast<uint16_t>(rem));
      if ((rem >= 0) && (rd_f32(act, 0x1dd8U) != 0.0f)) {
        const float next_yaw = wrap_angle_pi(rd_f32(act, 0x1dd8U) + rd_f32(act, 0x744U));
        wr_f32(act, 0x744U, next_yaw);
        wr_f32(act, 0x1dd4U, next_yaw);
      }
      if (act[0x716] == 0U) {
        return;
      }
      const float pitch = clamp_f32(CL_Actor_GetPitchToTarget(act, tgt), -0.5236f, 0.5236f);
      uint16_t idx = 0U;
      if (pitch > 0.2618f) {
        idx = 1U;
      }
      if (pitch < -0.2618f) {
        idx = 2U;
      }
      wr_u16(act, 0x1deU, idx);
      CL_Cpc_SetMotionClipBlend(act, kPitchClips_005c54a8[idx], 0x14U);
      act[0x1da] = 2U;
      break;
    }
    case 2U: {
      if (rd_i16(act, 0x6a8U) < 0x1f) {
        return;
      }
      CL_Proj_SpawnBallisticTrailBone(reinterpret_cast<uint32_t*>(act));
      CL_Sound_PlayActorCatSe(0x1bU, 4, reinterpret_cast<const float*>(act + 0x750U), act);
      act[0x1da] = 3U;
      break;
    }
    case 3U: {
      if (act[0x716] != 0U) {
        CL_Actor_SetState(act, 0U);
      }
      break;
    }
    default:
      break;
  }
}

// ---------------------------------------------------------------------------
// 2. 0x004699b0
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Enemy_VA_004699b0(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  if (CL_Player_CheckFall(act) != 0U) {
    reset_e014_hp_timers(act);
    return;
  }

  switch (act[0x1da]) {
    case 0U: {
      uint8_t* tgt = static_cast<uint8_t*>(CL_Handle_Resolve(rd_u32(act, 0x284U)));
      wr_u32(act, 0x1e88U, cl_ptr32_encode(tgt));
      if (tgt == nullptr) {
        act[0x1da] = 5U;
        return;
      }
      const float dist = CL_Unk0047e290(act, tgt);
      if ((dist < 0.0f) || (dist < 32.0f)) {
        act[0x1da] = 5U;
        return;
      }
      CL_Cpc_SetMotionClipBlend(act, 0x204U, 0x1eU);
      CL_Player_ZeroVel(act);
      wr_u32(act, 0x1e9cU, (dist <= 64.0f) ? 1U : 0U);

      float diff[4];
      CL_Vec4_SubProxy(
          diff,
          reinterpret_cast<const float*>(act + 0x750U),
          reinterpret_cast<const float*>(tgt + 0x750U));
      const float dyaw = wrap_angle_pi(CL_Vec3_Atan2XZ(diff) - rd_f32(act, 0x744U));
      wr_f32(act, 0x1e94U, dyaw);
      const float step = dyaw * 0.1f;
      wr_f32(act, 0x1dd8U, (CL_Math_Fabs(step) < 0.02f) ? 0.0f : step);
      wr_f32(act, 0x1e98U, dist);
      wr_u16(act, 0x1e02U, 0U);
      wr_u16(act, 0x1dfeU, 0U);
      wr_u16(act, 0x1e00U, 0x7530U);
      act[0x1da] = 1U;
      break;
    }
    case 1U: {
      if (rd_i16(act, 0x6a8U) <= 10) {
        const float next_yaw = wrap_angle_pi(rd_f32(act, 0x1dd8U) + rd_f32(act, 0x744U));
        wr_f32(act, 0x744U, next_yaw);
        wr_f32(act, 0x1dd4U, next_yaw);
      }
      if (act[0x716] == 0U) {
        return;
      }
      const uint32_t flag = rd_u32(act, 0x1e9cU);
      wr_u32(act, 0x1e8cU, 0U);
      wr_f32(act, 0x1e90U, -0.08f);
      wr_u32(act, 0x1ea0U, 0U);
      wr_u16(act, 0x1dcU, static_cast<uint16_t>((flag != 0U) ? 60 : 120));
      CL_Cpc_SetMotionClip(act, 0x206U);
      CL_Unk00481780(act);
      const int16_t spd_idx = rd_i16(act, 0x2d4U);
      wr_f32(act, 0x200U, (spd_idx >= 0 && spd_idx < 8) ? kSpeedScale_005c562c[spd_idx] : 0.25f);
      wr_f32(act, 0x210U, 0.0f);
      act[0x1da] = 2U;
      break;
    }
    case 2U: {
      CL_Player_ApplyVelThunk(act);
      if (rd_u32(act, 0x1e9cU) == 0U) {
        CL_Unk00469df0(act, 1);
      }
      CL_GameMode_DummyIdle();
      CL_Unk00481790(act);
      uint8_t* tgt = static_cast<uint8_t*>(CL_Handle_Resolve(rd_u32(act, 0x284U)));
      wr_u32(act, 0x1e88U, cl_ptr32_encode(tgt));
      if (tgt != nullptr) {
        const float dist = CL_Unk0047e290(act, tgt);
        if (dist < rd_f32(act, 0x1e98U)) {
          if (dist < 32.0f) {
            wr_u32(act, 0x1ea0U, 1U);
          }
        } else if ((dist > 32.0f) && (rd_u32(act, 0x1ea0U) != 0U)) {
          act[0x1da] = 3U;
          return;
        }
      }
      const int16_t rem = static_cast<int16_t>(rd_i16(act, 0x1dcU) - 1);
      wr_u16(act, 0x1dcU, static_cast<uint16_t>(rem));
      if ((rem <= 0) || (rd_u16(act, 0x1e02U) > 0x14U)) {
        act[0x1da] = 3U;
      }
      break;
    }
    case 3U: {
      if (rd_u32(act, 0x1e9cU) != 0U) {
        CL_Player_ZeroVel(act);
      } else {
        CL_Player_ApplyVelThunk(act);
        wr_u32(act, 0x744U, rd_u32(act, 0x1dd4U));
        CL_Unk00469df0(act, 1);
        if (CL_Math_Fabs(rd_f32(act, 0x748U)) > 0.1f) {
          return;
        }
        CL_Player_ZeroVel(act);
        wr_f32(act, 0x748U, 0.0f);
      }
      CL_Cpc_SetMotionClip(act, 0x208U);
      act[0x1da] = 4U;
      break;
    }
    case 4U: {
      reset_e014_hp_timers(act);
      if (act[0x716] != 0U) {
        CL_Actor_SetState(act, 0U);
      }
      break;
    }
    case 5U:
    default: {
      if (act[0x1da] == 5U) {
        reset_e014_hp_timers(act);
      }
      CL_Actor_SetState(act, 0U);
      break;
    }
  }
}

// ---------------------------------------------------------------------------
// 3. 0x0046c180
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Enemy_VA_0046c180(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  uint8_t* p0 = player0_ptr();

  switch (act[0x1da]) {
    case 0U: {
      if (CL_Unk0047e290(act, p0) < 80.0f) {
        CL_Actor_SetState(act, 0U);
        return;
      }
      CL_Player_ZeroVel(act);
      act[0x1df6] = 0U;
      CL_Cpc_SetMotionClipBlend(act, 0xcU, 0x1eU);
      const uint8_t* desc = cl_ptr32_decode<const uint8_t>(rd_u32(act, 0x1dc8U));
      if (desc != nullptr) {
        wr_u32(act, 0x200U, rd_u32(desc, 0x10U));
        wr_u32(act, 0x210U, rd_u32(desc, 0x14U));
      }
      wr_u32(act, 0x1dd4U, rd_u32(act, 0x744U));
      wr_u16(act, 0x1e02U, 0U);
      wr_u16(act, 0x1dcU, 0x12cU);
      act[0x1da] = 1U;
      // fallthrough into case 1
    }
    case 1U: {
      if (CL_Player_CheckFall(act) != 0U) {
        return;
      }
      if (rd_u16(act, 0x1e02U) <= 0x1eU) {
        const int16_t rem = static_cast<int16_t>(rd_i16(act, 0x1dcU) - 1);
        wr_u16(act, 0x1dcU, static_cast<uint16_t>(rem));
        if (rem > 0) {
          if (CL_Unk0047e290(act, p0) <= 32.0f) {
            act[0x1da] = 2U;
            return;
          }
          float diff[4];
          CL_Vec4_SubProxy(
              diff,
              reinterpret_cast<const float*>(act + 0x750U),
              reinterpret_cast<const float*>(p0 + 0x750U));
          diff[1] = 0.0f;
          const uint8_t* desc = cl_ptr32_decode<const uint8_t>(rd_u32(act, 0x1dc8U));
          const float step = (desc != nullptr) ? rd_f32(desc, 8U) : 0.0f;
          CL_Player_LerpYaw(act, CL_Vec3_Atan2XZ(diff), step);
          wr_u32(act, 0x744U, rd_u32(act, 0x1dd4U));
          CL_Player_ApplyVelThunk(act);
          return;
        }
      }
      CL_Cpc_SetMotionClipBlend(act, 0x10U, 0x1eU);
      act[0x1da] = 7U;
      break;
    }
    case 2U: {
      CL_Player_ZeroVel(act);
      act[0x1df6] = 1U;
      act[0x1da] = 3U;
      CL_Cpc_SetMotionClipBlend(act, 0x20cU, 0x14U);
      break;
    }
    case 3U: {
      if (rd_i16(act, 0x6a8U) >= 0x29) {
        act[0x1da] = 4U;
      }
      break;
    }
    case 4U: {
      if (CL_Player_CheckFootGround(act) != 0U) {
        wr_u32(act, 0x754U, rd_u32(act, 0x240U));
        act[0x1df6] = 0U;
        act[0x1da] = 6U;
        return;
      }
      if (rd_i16(act, 0x6a8U) < 0x2d) {
        return;
      }
      wr_f32(act, 0x1f8U, 0.0f);
      wr_f32(act, 0x208U, 0.4f);
      wr_f32(act, 0x1f4U, rd_f32(act, 0x1e4U) * 1.0005f);
      wr_f32(act, 0x210U, 0.0f);
      wr_f32(act, 0x20cU, 0.0f);
      wr_f32(act, 0x204U, 0.0f);
      wr_f32(act, 0x200U, 0.0f);
      wr_f32(act, 0x1fcU, rd_f32(act, 0x1ecU) * 1.0005f);
      CL_Cpc_DisableLayer(act + 0x2e4U, 0U);
      CL_Cpc_DisableLayer(act + 0x2e4U, 1U);
      CL_Player_ApplyVelThunk(act);
      act[0x1da] = 5U;
      break;
    }
    case 5U: {
      if (CL_Player_CheckFootGround(act) != 0U) {
        CL_Cpc_EnableLayer(act + 0x2e4U, 0U);
        CL_Cpc_EnableLayer(act + 0x2e4U, 1U);
        wr_u32(act, 0x754U, rd_u32(act, 0x240U));
        act[0x1df6] = 0U;
        act[0x1da] = 6U;
        return;
      }
      CL_Player_ApplyVelThunk(act);
      break;
    }
    case 6U: {
      if (CL_Player_CheckFall(act) != 0U) {
        return;
      }
      wr_u32(act, 0x754U, rd_u32(act, 0x240U));
      if (act[0x716] != 0U) {
        act[0x1da] = 8U;
      }
      break;
    }
    case 7U: {
      if (CL_Player_CheckFall(act) != 0U) {
        return;
      }
      if (act[0x716] != 0U) {
        act[0x1da] = 8U;
        CL_Actor_SetState(act, 0U);
      }
      break;
    }
    case 8U: {
      CL_Actor_SetState(act, 0U);
      break;
    }
    default:
      break;
  }
}

// ---------------------------------------------------------------------------
// 4. 0x0046e430
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Enemy_VA_0046e430(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  uint8_t* p0 = player0_ptr();

  switch (act[0x1da]) {
    case 0U: {
      if (CL_Squad_ForceTargetSlotMgr(reinterpret_cast<const int32_t*>(act), 4U) != 0U) {
        CL_Actor_SetState(act, 0U);
        return;
      }
      CL_Cpc_SetMotionClip(act, 0x200U);
      act[0x1da] = 1U;
      wr_u16(act, 0x1dcU, 2U);
      // fallthrough into case 1
    }
    case 1U: {
      act[0x1df6] = 1U;
      act[0x18b] = 0xffU;
      wr_f32(act, 0x1f8U, -1.5f);
      wr_f32(act, 0x208U, 0.06f);
      act[0x1da] = 2U;
      break;
    }
    case 2U: {
      CL_Player_ApplyVelThunk(act);
      if (rd_f32(act, 0x1f8U) >= 0.0f) {
        act[0x1da] = 3U;
      }
      break;
    }
    case 3U: {
      CL_Player_ApplyVelThunk(act);
      if (CL_Player_CheckFootGround(act) == 0U) {
        return;
      }
      wr_u32(act, 0x754U, rd_u32(act, 0x240U));
      CL_Player_ZeroVel(act);
      const int16_t rem = static_cast<int16_t>(rd_i16(act, 0x1dcU) - 1);
      wr_u16(act, 0x1dcU, static_cast<uint16_t>(rem));
      act[0x1df6] = 0U;
      act[0x1da] = (rem <= 0) ? 4U : 1U;
      break;
    }
    case 4U: {
      if (CL_Unk0046ea20(act) == 0U) {
        act[0x1da] = 0x0bU;
        return;
      }
      act[0x18e] = 0U;
      const uint8_t* p0_desc = cl_ptr32_decode<const uint8_t>(rd_u32(p0, 0x1dc8U));
      const float p0_h = (p0_desc != nullptr) ? rd_f32(p0_desc, 0x74U) : 0.0f;
      const float neg_dy = -CL_Math_Fabs(rd_f32(act, 0x754U) - ((p0_h - 2.0f) + rd_f32(p0, 0x754U)));
      CL_Unk0047eb80(act, 30.0f, neg_dy, reinterpret_cast<const float*>(p0 + 0x750U));
      act[0x188] = 0U;
      act[0x1df6] = 1U;
      act[0x1da] = 5U;
      // fallthrough into case 5
    }
    case 5U: {
      CL_Player_ApplyVelThunk(act);
      if (rd_f32(act, 0x1f8U) < 0.0f) {
        return;
      }
      if (CL_Squad_ForceTargetSlotMgr(reinterpret_cast<const int32_t*>(act), 4U) == 0U) {
        act[0x18b] = 0U;
      }
      act[0x1da] = 6U;
      break;
    }
    case 6U: {
      uint8_t* tgt154 = static_cast<uint8_t*>(CL_Handle_Resolve(rd_u32(act, 0x154U)));
      if ((act[0x18e] != 0U) &&
          (tgt154 != nullptr) &&
          (rd_u16(tgt154, 0x1ceU) == rd_u16(p0, 0x1ceU)) &&
          (tgt154[0x1e] == 0U) &&
          (rd_i16(tgt154, 0x1e0cU) > 0) &&
          (CL_Squad_ForceTargetSlotMgr(reinterpret_cast<const int32_t*>(act), 3U) != 0U)) {
        std::memcpy(act + 0x750U, p0 + 0x750U, 16U);
        CL_Cpc_SetMotionClip(act, 0x202U);
        const int32_t frame_cnt = static_cast<int32_t>(rd_i16(act, 0x6a6U));
        const float step = (frame_cnt != 0)
            ? static_cast<float>(static_cast<int32_t>(CL_Rand16() & 0xffffU) % frame_cnt)
            : 0.0f;
        CL_Cpc_StepMotionTime(act, 0U, step, 0);
        const uint32_t oct = CL_Rand16() & 7U;
        const float next_yaw = wrap_angle_pi(static_cast<float>(oct) * 0.3927f + rd_f32(act, 0x744U));
        wr_f32(act, 0x744U, next_yaw);
        act[0x18b] = 0xffU;
        wr_u16(act, 0x1dcU, 0xb4U);
        wr_u16(act, 0x1deU, 0x78U);
        act[0x1da] = 7U;
        return;
      }
      CL_Player_ApplyVelThunk(act);
      if (CL_Player_CheckFootGround(act) == 0U) {
        return;
      }
      CL_Player_ZeroVel(act);
      wr_u32(act, 0x754U, rd_u32(act, 0x240U));
      act[0x1df6] = 0U;
      act[0x188] = 1U;
      act[0x18b] = 0xffU;
      act[0x1da] = 0x0bU;
      break;
    }
    case 7U: {
      const int16_t rem = static_cast<int16_t>(rd_i16(act, 0x1dcU) - 1);
      wr_u16(act, 0x1dcU, static_cast<uint16_t>(rem));
      if (rem <= 0) {
        act[0x1da] = 8U;
        act[0x18b] = 0xffU;
        return;
      }
      const uint16_t cd = rd_u16(act, 0x1deU);
      if (cd == 0U) {
        act[0x18b] = 0U;
        wr_u16(act, 0x1deU, 0x78U);
      } else {
        act[0x18b] = 0xffU;
        wr_u16(act, 0x1deU, static_cast<uint16_t>(cd - 1U));
      }
      std::memcpy(act + 0x750U, p0 + 0x750U, 16U);
      break;
    }
    case 8U: {
      const float p0_ang = rd_f32(p0, 0x754U); // matches 0x00ada67c in disassembly
      const float vec_off[4] = {std::sin(p0_ang) * 32.0f, 0.0f, std::cos(p0_ang) * 32.0f, 1.0f};
      float dest[4];
      std::memcpy(dest, act + 0x750U, 16U);
      CL_Vec4_AddProxy(dest, dest, vec_off);
      const uint8_t* p0_desc = cl_ptr32_decode<const uint8_t>(rd_u32(p0, 0x1dc8U));
      const float p0_h = (p0_desc != nullptr) ? rd_f32(p0_desc, 0x74U) : 0.0f;
      const float neg_dy = -CL_Math_Fabs(rd_f32(act, 0x754U) - ((p0_h - 3.0f) + rd_f32(p0, 0x754U)));
      CL_Unk0047eb80(act, 30.0f, neg_dy, dest);
      CL_Cpc_SetMotionClip(act, 0x200U);
      act[0x18b] = 0xffU;
      act[0x1da] = 9U;
      // fallthrough into case 9
    }
    case 9U: {
      CL_Player_ApplyVelThunk(act);
      if (rd_f32(act, 0x1f8U) >= 0.0f) {
        act[0x1da] = 10U;
      }
      break;
    }
    case 10U: {
      CL_Player_ApplyVelThunk(act);
      if (CL_Player_CheckFootGround(act) == 0U) {
        return;
      }
      CL_Player_ZeroVel(act);
      wr_u32(act, 0x754U, rd_u32(act, 0x240U));
      act[0x1df6] = 0U;
      act[0x188] = 1U;
      act[0x18b] = 0xffU;
      act[0x1da] = 0x0bU;
      break;
    }
    case 11U: {
      CL_Squad_ForceTargetSlotMgr(reinterpret_cast<const int32_t*>(act), 2U);
      CL_Actor_SetState(act, 0U);
      break;
    }
    default:
      break;
  }
}

// ---------------------------------------------------------------------------
// 5. 0x0046f550
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Enemy_VA_0046f550(void* actor) {
  static_cast<uint8_t*>(actor)[0x1df6] = 1U;
}

// ---------------------------------------------------------------------------
// 6. 0x00470570
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Enemy_VA_00470570(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  if (CL_Player_CheckFall(act) != 0U) {
    return;
  }
  const uint8_t sub = act[0x1da];
  if (sub == 0U) {
    std::memcpy(act + 0x254U, act + 0x750U, 16U);
    CL_Cpc_SetMotionClip(act, 0x104U);
    act[0x1da] = 1U;
    const float yaw = rd_f32(act, 0x744U);
    const float dir[4] = {-std::sin(yaw), 0.0f, -std::cos(yaw), 1.0f};
    const float pos[4] = {
        dir[0] * 7.5f + rd_f32(act, 0x750U),
        rd_f32(act, 0x754U) - 13.0f,
        dir[2] * 7.5f + rd_f32(act, 0x758U),
        1.0f};
    CL_Proj_SpawnBoltCapsule(act, pos, dir, 0x1eU, 8U, 9U, 1);
    // fallthrough into case 1
  } else if (sub != 1U) {
    if (sub == 2U) {
      act[0x1da] = 3U;
    }
    if (act[0x716] != 0U) {
      CL_Actor_SetState(act, 0U);
    }
    return;
  }

  std::memcpy(act + 0x750U, act + 0x254U, 16U);
  std::memcpy(act + 0x224U, act + 0x254U, 16U);
  if (rd_i16(act, 0x6a8U) == 0x1e) {
    CL_Cpc_SetMotionClipBlend(act, 0x200U, 0x1eU);
    act[0x1da] = 2U;
  }
}

// ---------------------------------------------------------------------------
// 7. 0x004706f0
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Enemy_VA_004706f0(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  if (CL_Player_CheckFall(act) != 0U) {
    return;
  }
  if (act[0x1da] == 0U) {
    CL_Cpc_SetMotionClipBlend(act, 0x200U, 10U);
    const float yaw = rd_f32(act, 0x744U);
    const float dir[4] = {-std::sin(yaw), 0.0f, -std::cos(yaw), 1.0f};
    const float pos[4] = {
        dir[0] * 7.5f + rd_f32(act, 0x750U),
        rd_f32(act, 0x754U) - 13.0f,
        dir[2] * 7.5f + rd_f32(act, 0x758U),
        1.0f};
    CL_Proj_SpawnBoltCapsule(act, pos, dir, 0U, 8U, 9U, 1);
    act[0x1da] = 1U;
  }
  if (act[0x716] != 0U) {
    CL_Actor_SetState(act, 0U);
  }
}

// ---------------------------------------------------------------------------
// 8. 0x004707d0
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Enemy_VA_004707d0(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  if (CL_Player_CheckFall(act) != 0U) {
    return;
  }
  const uint8_t sub = act[0x1da];
  if (sub == 0U) {
    std::memcpy(act + 0x254U, act + 0x750U, 16U);
    CL_Cpc_SetMotionClipBlend(act, 0x20aU, 10U);
    act[0x1da] = 1U;
    // fallthrough into case 1
  } else if (sub != 1U) {
    if (act[0x716] != 0U) {
      CL_Actor_SetState(act, 0U);
    }
    return;
  }

  std::memcpy(act + 0x750U, act + 0x254U, 16U);
  std::memcpy(act + 0x224U, act + 0x254U, 16U);
  if (rd_i16(act, 0x6a8U) == 0x73) {
    float pos_f[4];
    std::memcpy(pos_f, act + 0x254U, 16U);
    pos_f[1] -= 20.0f;
    pos_f[3] = 1.0f;
    uint32_t pos_u[4];
    std::memcpy(pos_u, pos_f, 16U);
    const float yaw = rd_f32(act, 0x744U);
    const float dir[4] = {-std::sin(yaw), -1.2f, -std::cos(yaw), 0.0f};
    CL_Proj_SpawnFireball004a8800(act, pos_u, dir);
    act[0x1da] = 2U;
  }
}

// ---------------------------------------------------------------------------
// 9. 0x004712e0
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Enemy_VA_004712e0(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  if (CL_Player_CheckFall(act) != 0U) {
    return;
  }
  uint8_t* p0 = player0_ptr();

  switch (act[0x1da]) {
    case 0U: {
      CL_Player_ZeroVel(act);
      wr_u32(act, 0x1dd4U, rd_u32(act, 0x744U));
      CL_Cpc_SetMotionClipBlend(act, 0x200U, 0x14U);
      act[0x1da] = 1U;
      break;
    }
    case 1U: {
      if (act[0x716] == 0U) {
        return;
      }
      float diff[4];
      CL_Vec4_SubProxy(
          diff,
          reinterpret_cast<const float*>(act + 0x750U),
          reinterpret_cast<const float*>(p0 + 0x750U));
      diff[1] = 0.0f;
      const float dyaw = wrap_angle_pi(CL_Vec3_Atan2XZ(diff) - rd_f32(act, 0x744U));
      if ((CL_Vec3_LengthProxy(diff) < 32.0f) || (CL_Math_Fabs(dyaw) > 1.5707964f)) {
        CL_Cpc_SetMotionClipBlend(act, 0x10U, 3U);
        act[0x1da] = 6U;
        return;
      }
      const uint8_t* desc = cl_ptr32_decode<const uint8_t>(rd_u32(act, 0x1dc8U));
      if (desc != nullptr) {
        wr_u32(act, 0x200U, rd_u32(desc, 0x10U));
        wr_u32(act, 0x210U, rd_u32(desc, 0x14U));
      }
      act[0x18e] = 0U;
      CL_Cpc_SetMotionClipBlend(act, 0x0eU, 3U);
      const int16_t v2d2 = rd_i16(act, 0x2d2U);
      wr_u16(act, 0x1dcU, static_cast<uint16_t>((v2d2 > 2) ? (v2d2 * 60) : 120));
      wr_u16(act, 0x1deU, 0U);
      act[0x1da] = 2U;
      // fallthrough into case 2
    }
    case 2U: {
      CL_Player_ApplyVelThunk(act);
      float diff[4];
      CL_Vec4_SubProxy(
          diff,
          reinterpret_cast<const float*>(act + 0x750U),
          reinterpret_cast<const float*>(p0 + 0x750U));
      diff[1] = 0.0f;
      const float dyaw = wrap_angle_pi(CL_Vec3_Atan2XZ(diff) - rd_f32(act, 0x744U));
      if (CL_Math_Fabs(dyaw) <= 1.5707964f) {
        const uint8_t* desc = cl_ptr32_decode<const uint8_t>(rd_u32(act, 0x1dc8U));
        const float step = (desc != nullptr) ? (rd_f32(desc, 8U) * 0.8f) : 0.0f;
        CL_Player_LerpYaw(act, CL_Vec3_Atan2XZ(diff), step);
        wr_u32(act, 0x744U, rd_u32(act, 0x1dd4U));
        wr_u16(act, 0x1deU, 0U);
      } else {
        wr_u16(act, 0x1deU, static_cast<uint16_t>(rd_u16(act, 0x1deU) + 1U));
      }
      if (act[0x18e] != 0U) {
        uint8_t* tgt154 = static_cast<uint8_t*>(CL_Handle_Resolve(rd_u32(act, 0x154U)));
        const uint16_t kind = (tgt154 != nullptr) ? rd_u16(tgt154, 0x1ceU) : 0xffffU;
        if ((kind == 0U) || (kind == 1U)) {
          act[0x1da] = 5U;
        } else {
          act[0x18e] = 0U;
        }
      }
      if (rd_u16(act, 0x1e02U) > 1U) {
        act[0x1da] = 3U;
        return;
      }
      const int16_t rem = static_cast<int16_t>(rd_i16(act, 0x1dcU) - 1);
      wr_u16(act, 0x1dcU, static_cast<uint16_t>(rem));
      if ((rem <= 0) || (rd_i16(act, 0x1deU) >= 0x3c)) {
        act[0x1da] = 3U;
      }
      break;
    }
    case 3U: {
      CL_Player_ApplyVelThunk(act);
      if (act[0x716] == 0U) {
        return;
      }
      const uint8_t* desc = cl_ptr32_decode<const uint8_t>(rd_u32(act, 0x1dc8U));
      if (desc != nullptr) {
        wr_f32(act, 0x200U, rd_f32(desc, 0x10U) * 0.1f);
        wr_f32(act, 0x210U, rd_f32(desc, 0x14U) * 0.1f);
      }
      CL_Cpc_SetMotionClipBlend(act, 0x10U, 0x14U);
      act[0x1da] = 4U;
      break;
    }
    case 4U: {
      CL_Player_ApplyVelThunk(act);
      if (act[0x716] == 0U) {
        return;
      }
      CL_Player_ZeroVel(act);
      CL_Cpc_SetMotionClip(act, 2U);
      act[0x1da] = 6U;
      break;
    }
    case 5U: {
      CL_Player_ApplyVelThunk(act);
      if (act[0x716] == 0U) {
        return;
      }
      const uint8_t* desc = cl_ptr32_decode<const uint8_t>(rd_u32(act, 0x1dc8U));
      if (desc != nullptr) {
        wr_f32(act, 0x200U, rd_f32(desc, 0x10U) * 0.1f);
        wr_f32(act, 0x210U, rd_f32(desc, 0x14U) * 0.1f);
      }
      CL_Cpc_SetMotionClipBlend(act, 0x10U, 0x14U);
      act[0x1da] = 6U;
      break;
    }
    case 6U: {
      CL_Player_ApplyVelThunk(act);
      if (act[0x716] == 0U) {
        return;
      }
      CL_Player_ZeroVel(act);
      act[0x1da] = 7U;
      // fallthrough into case 7
    }
    case 7U: {
      CL_Actor_SetState(act, 0U);
      break;
    }
    default:
      break;
  }
}

// ---------------------------------------------------------------------------
// 10. 0x00472330
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Enemy_VA_00472330(void* actor) {
  // 0x0047233c: call dword ptr [4*ecx + 0x5c695c]
  typedef void (CL_CDECL *EnemyFn)(void*);
  static const EnemyFn kTable_005c695c[2] = { &CL_Unk004722c0, &CL_Unk00472300 };
  const int16_t idx = rd_i16(actor, 0x2d2U);
  kTable_005c695c[idx == 0 ? 0 : 1](actor);
}

// ---------------------------------------------------------------------------
// 11. 0x00472350
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Enemy_VA_00472350(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  if (CL_Player_CheckFall(act) != 0U) {
    return;
  }

  const uint8_t sub = act[0x1d9];
  if (sub == 0U) {
    const float dyaw = wrap_angle_pi(rd_f32(act, 0x1e60U) - rd_f32(act, 0x744U));
    const float abs_dyaw = CL_Math_Fabs(dyaw);
    if (abs_dyaw < 0.05236f) {
      act[0x1d9] = 2U;
      return;
    }
    const uint16_t neg_flag = (dyaw <= 0.0f) ? 1U : 0U;
    wr_u16(act, 0x1e0U, neg_flag);
    wr_u32(act, 0x1dd4U, rd_u32(act, 0x744U));
    float frames_f = 0.0f;
    if (rd_i16(act, 0x2d2U) != 0) {
      CL_Cpc_SetMotionClipBlend(act, (neg_flag != 0U) ? 0x1aU : 0x1cU, 0x14U);
      frames_f = abs_dyaw * 25.46479f;
      wr_f32(act, 0x1dd8U, 0.03927f);
    } else {
      CL_Cpc_SetMotionClipBlend(act, (neg_flag != 0U) ? 0x1eU : 0x20U, 0x14U);
      frames_f = abs_dyaw * 76.39437f;
      wr_f32(act, 0x1dd8U, 0.01309f);
    }
    wr_u16(act, 0x1deU, static_cast<uint16_t>(static_cast<int16_t>(static_cast<int32_t>(frames_f))));
    act[0x1d9] = 1U;
    return;
  }

  if (sub == 1U) {
    const float step = rd_f32(act, 0x1dd8U);
    const float delta = (rd_i16(act, 0x1e0U) != 0) ? -step : step;
    const float next_yaw = wrap_angle_pi(rd_f32(act, 0x744U) + delta);
    wr_f32(act, 0x744U, next_yaw);
    wr_u32(act, 0x1dd4U, rd_u32(act, 0x744U));
    const int16_t rem = static_cast<int16_t>(rd_i16(act, 0x1deU) - 1);
    wr_u16(act, 0x1deU, static_cast<uint16_t>(rem));
    if (rem > 0) {
      return;
    }
    act[0x1d9] = 2U;
  }

  CL_Actor_SetState(act, 0U);
}

// ---------------------------------------------------------------------------
// 12. 0x00472770
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Enemy_VA_00472770(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  if (CL_Player_CheckFall(act) != 0U) {
    return;
  }
  CL_Sound_TickIdleSeTimer(act);

  switch (act[0x1d9]) {
    case 0U: {
      if (rd_i16(act, 0x1e5cU) == -1) {
        act[0x1d9] = 3U;
        return;
      }
      if (CL_Player_GetStickYawDiff(act, 1) > 1.5707964f) {
        act[0x1d9] = 1U;
        return;
      }
      const uint8_t* desc = cl_ptr32_decode<const uint8_t>(rd_u32(act, 0x1dc8U));
      const float step = (desc != nullptr) ? rd_f32(desc, 8U) : 0.0f;
      CL_Player_LerpYaw(act, rd_f32(act, 0x1e60U), step);
      wr_u32(act, 0x744U, rd_u32(act, 0x1dd4U));
      if (act[0x1e0e] != 0U) {
        act[0x1d9] = 2U;
        return;
      }
      CL_Player_ApplyVelThunk(act);
      break;
    }
    case 1U: {
      if ((rd_i16(act, 0x6a8U) != 0) && (act[0x716] == 0U)) {
        return;
      }
      const float diff = CL_Player_GetStickYawDiff(act, 1);
      CL_Actor_SetState(act, 1U);
      wr_u32(act, 0x1dd4U, rd_u32(act, 0x1e60U));
      const uint8_t* desc = cl_ptr32_decode<const uint8_t>(rd_u32(act, 0x1dc8U));
      const uint8_t n = (desc != nullptr) ? desc[0] : 1U;
      wr_f32(act, 0x1dd8U, (n != 0U) ? (diff / static_cast<float>(n)) : 0.0f);
      wr_u16(act, 0x1dcU, static_cast<uint16_t>(n));
      break;
    }
    case 2U: {
      if ((rd_i16(act, 0x6a8U) == 0) || (act[0x716] != 0U)) {
        CL_Actor_SetState(act, 2U);
      }
      break;
    }
    case 3U: {
      if ((rd_i16(act, 0x6a8U) == 0) || (act[0x716] != 0U)) {
        CL_Actor_SetState(act, 0U);
      }
      break;
    }
    default:
      break;
  }
}

// ---------------------------------------------------------------------------
// 13. 0x004728e0
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Enemy_VA_004728e0(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  act[0x1df6] = 3U;
  CL_Player_ZeroVel(act);
  const uint32_t clip = (rd_i16(act, 0x2d2U) != 0) ? 0x218U : 0x11cU;
  CL_Cpc_SetMotionClipBlend(act, clip, 0x14U);
  act[0x1e1e] = 0U;
  act[0x1e1d] = 0U;
  act[0x1e1c] = 0U;
}

// ---------------------------------------------------------------------------
// 14. 0x00472b10
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Enemy_VA_00472b10(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  act[0x1df6] = 0U;
  const uint16_t mask = static_cast<uint16_t>(act[0x1e35] & 3U);
  uint16_t dir_bit = 0U;
  if (mask != 0U) {
    dir_bit = static_cast<uint16_t>(static_cast<uint16_t>(act[0x1e13]) ^ static_cast<uint16_t>(mask - 1U));
    float diff[4];
    CL_Vec4_SubProxy(
        diff,
        reinterpret_cast<const float*>(act + 0xa4U),
        reinterpret_cast<const float*>(act + 0x750U));
    if (CL_Vec3_Dot(diff, reinterpret_cast<const float*>(act + 0x810U)) > 0.0f) {
      dir_bit ^= 1U;
    }
  } else {
    dir_bit = static_cast<uint16_t>(CL_Rand16() & 1U);
  }

  if (rd_i16(act, 0x2d2U) != 0) {
    CL_Cpc_SetMotionClipBlend(act, 0x108U, 0x14U);
  } else {
    const uint32_t base = ((act[0x1e35] & 0xfcU) != 0U) ? 0x122U : 0x100U;
    const uint32_t clip = ((dir_bit != 0U) ? 2U : 0U) + base;
    CL_Cpc_SetMotionClipBlend(act, clip, 0x1eU);
  }

  CL_Player_ZeroVel(act);
  if (rd_i16(act, 0x2d2U) == 0) {
    CL_Player_StepTurnVel(act, static_cast<float>(rd_u16(act, 0x6a6U)), rd_f32(act, 0x200U));
  }
  CL_Sound_PlayActorCatSe(1U, 0, reinterpret_cast<const float*>(act + 0x750U), act);
}

// ---------------------------------------------------------------------------
// 15. 0x00474200 & 16. 0x00474560 (turret volley mode wrappers)
// ---------------------------------------------------------------------------
static inline void turret_volley_with_mode(void* actor, uint16_t mode) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  if (act[0x1da] == 0U) {
    wr_u16(act, 0x2d6U, mode);
  }
  CL_Enemy_TurretVolleyState00474220(act);
}

extern "C" void CL_CDECL CL_Enemy_VA_00474200(void* actor) {
  turret_volley_with_mode(actor, 1U);
}

extern "C" void CL_CDECL CL_Enemy_VA_00474560(void* actor) {
  turret_volley_with_mode(actor, 0U);
}

// ---------------------------------------------------------------------------
// 17. 0x00474580 & 18. 0x00474900 (strafe burst mode wrappers)
// ---------------------------------------------------------------------------
static inline void strafe_burst_with_mode(void* actor, uint16_t mode) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  if (act[0x1da] == 0U) {
    wr_u16(act, 0x2d4U, mode);
  }
  CL_Enemy_TickStrafeBurst004745a0(act);
}

extern "C" void CL_CDECL CL_Enemy_VA_00474580(void* actor) {
  strafe_burst_with_mode(actor, 0U);
}

extern "C" void CL_CDECL CL_Enemy_VA_00474900(void* actor) {
  strafe_burst_with_mode(actor, 1U);
}

// ---------------------------------------------------------------------------
// 19. 0x00474920
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Enemy_VA_00474920(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  const uint8_t sub = act[0x1da];
  if (sub == 0U) {
    void* tgt = CL_Handle_Resolve(rd_u32(act, 0x284U));
    float pitch = CL_Actor_GetPitchToTarget(act, tgt);
    if (pitch > 0.2618f) {
      if (pitch > 0.5236f) {
        pitch = 0.5236f;
      }
      act[0x1db] = 2U;
    } else if (pitch < -0.2618f) {
      if (pitch < -0.5236f) {
        pitch = -0.5236f;
      }
      act[0x1db] = 1U;
    } else {
      act[0x1db] = 0U;
    }
    wr_f32(act, 0x254U, pitch);
    const uint8_t idx = act[0x1db];
    CL_Cpc_SetMotionClip(act, (idx < 3U) ? kPitchClips_005c6b98[idx] : 0x024eU);
    act[0x1da] = 1U;
    return;
  }

  if (sub == 1U) {
    if (rd_i16(act, 0x6a8U) < 0x2e) {
      return;
    }
    const float yaw = rd_f32(act, 0x744U);
    const float dir[4] = {
        -std::sin(yaw),
        rd_f32(act, 0x254U),
        -std::cos(yaw),
        0.0f};
    float pos[4] = {-7.0f, 0.0f, 0.0f, 1.0f};
    const uint8_t* mat_blk = cl_ptr32_decode<const uint8_t>(rd_u32(act, 0x304U));
    if (mat_blk != nullptr) {
      CL_Fx_Vec3TransformCoordMat(pos, reinterpret_cast<const float*>(mat_blk + 0xc0U), pos);
    }
    CL_Proj_SpawnOrb004dac70(act, pos, dir, 8U);
    act[0x1da] = 2U;
    return;
  }

  if (sub == 2U) {
    if (CL_Enemy_CheckLedgeHeight(act) != 0U) {
      CL_Player_ApplyVelThunk(act);
    } else {
      wr_f32(act, 0x1f8U, 0.0f);
    }
    if (act[0x716] != 0U) {
      CL_Actor_SetState(act, 0U);
    }
  }
}

// ---------------------------------------------------------------------------
// 20. 0x00475020
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Enemy_VA_00475020(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  switch (act[0x1da]) {
    case 0U: {
      void* tgt = CL_Handle_Resolve(rd_u32(act, 0x284U));
      const float dyaw = CL_Unk00478920(act, tgt);
      CL_Player_ZeroVel(act);
      act[0x1da] = 1U;
      const uint16_t frames = rd_u16(act, 0x6a6U);
      wr_f32(act, 0x1dd8U, (frames != 0U) ? (dyaw / static_cast<float>(frames)) : 0.0f);
      break;
    }
    case 1U: {
      const float next_yaw = wrap_angle_pi(rd_f32(act, 0x1dd8U) + rd_f32(act, 0x744U));
      wr_f32(act, 0x744U, next_yaw);
      if (act[0x716] == 0U) {
        return;
      }
      const float dist = CL_Unk00474c70(act);
      wr_f32(act, 0x1dd4U, next_yaw);
      wr_f32(act, 0x200U, 2.0f);
      wr_f32(act, 0x210U, 0.0f);
      act[0x1da] = 2U;
      act[0x1df6] = 1U;
      wr_u16(act, 0x1dcU, static_cast<uint16_t>(static_cast<int16_t>(static_cast<int32_t>(dist * 0.5f))));
      break;
    }
    case 2U: {
      if (CL_Player_CheckFootGround(act) != 0U) {
        wr_f32(act, 0x208U, 0.0f);
        wr_u32(act, 0x754U, rd_u32(act, 0x240U));
      } else {
        const uint8_t* desc = cl_ptr32_decode<const uint8_t>(rd_u32(act, 0x1dc8U));
        if (desc != nullptr) {
          wr_u32(act, 0x208U, rd_u32(desc, 0x3cU));
        }
      }
      CL_Player_ApplyVelThunk(act);
      const int16_t rem = static_cast<int16_t>(rd_i16(act, 0x1dcU) - 1);
      wr_u16(act, 0x1dcU, static_cast<uint16_t>(rem));
      if (rem > 0) {
        return;
      }
      wr_f32(act, 0x200U, 2.0f);
      wr_f32(act, 0x210U, -0.06f);
      CL_Cpc_SetMotionClip(act, 0x20cU);
      act[0x1da] = 3U;
      break;
    }
    case 3U: {
      if (CL_Player_CheckFootGround(act) != 0U) {
        wr_f32(act, 0x208U, 0.0f);
        wr_u32(act, 0x754U, rd_u32(act, 0x240U));
      } else {
        const uint8_t* desc = cl_ptr32_decode<const uint8_t>(rd_u32(act, 0x1dc8U));
        if (desc != nullptr) {
          wr_u32(act, 0x208U, rd_u32(desc, 0x3cU));
        }
      }
      CL_Player_ApplyVelThunk(act);
      if ((rd_f32(act, 0x200U) <= 0.0f) || (act[0x716] != 0U)) {
        wr_f32(act, 0x200U, 0.0f);
        wr_f32(act, 0x210U, 0.0f);
        act[0x1df6] = 0U;
        act[0x1da] = 4U;
      }
      // fallthrough into case 4
    }
    case 4U: {
      if ((CL_Player_CheckFall(act) == 0U) && (act[0x716] != 0U)) {
        CL_Actor_SetState(act, 0U);
      }
      break;
    }
    default:
      break;
  }
}

// ---------------------------------------------------------------------------
// 21. 0x00475a30
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Enemy_VA_00475a30(void* actor) {
  chase_target_approach_tick(actor, 18.0f, 0x020eU);
}

// ---------------------------------------------------------------------------
// 22. 0x00475e00
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Enemy_VA_00475e00(void* actor) {
  fly_approach_tick(actor, true);
}

// ---------------------------------------------------------------------------
// 23. 0x00476430
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Enemy_VA_00476430(void* actor) {
  chase_target_approach_tick(actor, 30.0f, 0U);
}

// ---------------------------------------------------------------------------
// 24. 0x00476da0
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Enemy_VA_00476da0(void* actor) {
  chase_target_approach_tick(actor, 18.0f, 0x0210U);
}

// ---------------------------------------------------------------------------
// 25. 0x00477000
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Enemy_VA_00477000(void* actor) {
  fly_approach_tick(actor, false);
}

// ---------------------------------------------------------------------------
// Helper 0x0046ffc0 (called by 0x0046fe30, 0x00470000, 0x004700f0)
// ---------------------------------------------------------------------------
static void CL_CDECL cl_enemy_se_0046ffc0(const uint8_t* act, const float* pos) {
  // 0x0046ffc6: cmp word ptr [eax + 0x1ce], 0x5d
  const int32_t se_id = (rd_u16(act, 0x1ceU) == 0x5dU) ? 0x003a0900 : 0x00380900;
  CL_Sound_PlaySe3DOpt(se_id, pos, 0U);
}

// ---------------------------------------------------------------------------
// 26. 0x00436e60 (bounds 0x00436e60..0x00437060)
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Enemy_VA_00436e60(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  uint8_t* tgt = static_cast<uint8_t*>(CL_Handle_Resolve(rd_u32(act, 0x284U)));
  if (tgt != nullptr) {
    float diff[4]{};
    CL_Vec4_Sub(diff, reinterpret_cast<const float*>(tgt + 0x750U),
                reinterpret_cast<const float*>(act + 0x750U));
    // 0x00436e92..0x00436ec8: fpatan(-diff[0], -diff[2]), step towards by 0x3d8efa35
    const float desired = std::atan2(diff[0] * -1.0f, diff[2] * -1.0f);
    wr_f32(act, 0x278U, desired);
    wr_f32(act, 0x744U, CL_Angle_StepTowards(desired, rd_f32(act, 0x744U), 0.06981317f));
  }

  static constexpr uint16_t kClips0_005c1d8c[3] = { 0x0212U, 0x0218U, 0x021eU };
  static constexpr uint16_t kClips1_005c1d98[3] = { 0x0214U, 0x021aU, 0x0220U };
  static constexpr uint16_t kClips2_005c1da4[3] = { 0x0216U, 0x021cU, 0x0222U };

  switch (act[0x1da]) {
    case 0U: {
      // 0x00436ee9: pick variant 0..1, play bone SE (0x71b00 or 0x71c00), set intro clip
      const int16_t var = static_cast<int16_t>(CL_Fx_RandMod(2));
      wr_u16(act, 0x1e88U, static_cast<uint16_t>(var));
      wr_u16(act, 0x1e0cU, 2U);
      wr_u32(act, 0x744U, rd_u32(act, 0x278U));
      wr_u16(act, 0x1e8eU, 0U);
      // 0x00436f1d..0x00436f2f: (rand & 1) ? 0x71b00 : 0x71c00
      const uint32_t se_id = ((CL_Rand16() & 1U) != 0U) ? 0x00071b00U : 0x00071c00U;
      CL_Sound_PlayActorBoneSe(se_id, act, 0, 0U);
      CL_Cpc_SetMotionClip(act, kClips0_005c1d8c[rd_i16(act, 0x1e88U)]);
      act[0x1da] = 1U;
      // fallthrough into case 1 (0x00436f55)
    }
    case 1U: {
      if (act[0x716] == 0U) {
        return;
      }
      act[0x18e] = 0U;
      wr_u16(act, 0x1dcU, 0U);
      CL_Cpc_SetMotionClip(act, kClips1_005c1d98[rd_i16(act, 0x1e88U)]);
      wr_u16(act, 0x1e8aU, 8U);
      act[0x1da] = 2U;
      // fallthrough into case 2 (0x00436f9c)
    }
    case 2U: {
      if (rd_u16(act, 0x1dcU) == 0U && act[0x18e] != 0U) {
        wr_u16(act, 0x1e8aU, static_cast<uint16_t>(rd_u16(act, 0x1e8aU) + 0x1eU));
        wr_u16(act, 0x1dcU, 1U);
        // 0x00436fc6..0x00436fd8: (rand & 1) ? 0x71b00 : 0x71c00
        const uint32_t se_id = ((CL_Rand16() & 1U) != 0U) ? 0x00071b00U : 0x00071c00U;
        CL_Sound_PlayActorBoneSe(se_id, act, 0, 0U);
      }
      const uint16_t tmr = rd_u16(act, 0x1e8aU);
      if (tmr != 0U) {
        wr_u16(act, 0x1e8aU, static_cast<uint16_t>(tmr - 1U));
        return;
      }
      if (act[0x716] == 0U) {
        return;
      }
      CL_Cpc_SetMotionClipBlend(act, kClips2_005c1da4[rd_i16(act, 0x1e88U)], 0x14U);
      act[0x1da] = 3U;
      wr_u16(act, 0x1e08U, 0xffffU);
      wr_u16(act, 0x1e8eU, 1U);
      return;
    }
    case 3U: {
      if (act[0x716] == 0U) {
        return;
      }
      act[0x1da] = 4U;
      // fallthrough into case 4 (0x0043704e)
    }
    case 4U: {
      CL_Enemy_FreeAndDrop(act);
      CL_Unk00436e40();
      return;
    }
    default:
      return;
  }
}

// ---------------------------------------------------------------------------
// 27. 0x0046fe30 (bounds 0x0046fe30..0x0046ffb3)
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Enemy_VA_0046fe30(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  if (CL_Player_CheckFall(act) != 0U) {
    return;
  }
  const uint8_t sub = act[0x1da];
  if (sub == 0U) {
    std::memcpy(act + 0x254U, act + 0x750U, 16U);
    CL_Cpc_SetMotionClip(act, 0x104U);
    act[0x1da] = 1U;
    const float yaw = rd_f32(act, 0x744U);
    const float dir[4] = { -std::sin(yaw), 0.0f, -std::cos(yaw), 1.0f };
    const float pos[4] = {
        dir[0] * 7.5f + rd_f32(act, 0x750U),
        rd_f32(act, 0x754U) - 13.0f,
        dir[2] * 7.5f + rd_f32(act, 0x758U),
        1.0f };
    CL_Proj_SpawnBoltCapsule(act, pos, dir, 0x1eU, 8U, 9U, 1);
    cl_enemy_se_0046ffc0(act, pos);
    // fallthrough into case 1 (0x0046ff49)
  } else if (sub != 1U) {
    if (sub == 2U) {
      act[0x1da] = 3U;
    }
    if (act[0x716] != 0U) {
      CL_Actor_SetState(act, 0U);
    }
    return;
  }

  std::memcpy(act + 0x750U, act + 0x254U, 16U);
  std::memcpy(act + 0x224U, act + 0x254U, 16U);
  if (rd_u16(act, 0x6a8U) == 0x1eU) {
    CL_Cpc_SetMotionClipBlend(act, 0x200U, 0x1eU);
    act[0x1da] = 2U;
  }
}

// ---------------------------------------------------------------------------
// 28. 0x00470000 (bounds 0x00470000..0x004700e6)
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Enemy_VA_00470000(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  if (CL_Player_CheckFall(act) != 0U) {
    return;
  }
  if (act[0x1da] == 0U) {
    CL_Cpc_SetMotionClipBlend(act, 0x200U, 10U);
    const float yaw = rd_f32(act, 0x744U);
    const float dir[4] = { -std::sin(yaw), 0.0f, -std::cos(yaw), 1.0f };
    const float pos[4] = {
        dir[0] * 7.5f + rd_f32(act, 0x750U),
        rd_f32(act, 0x754U) - 13.0f,
        dir[2] * 7.5f + rd_f32(act, 0x758U),
        1.0f };
    CL_Proj_SpawnBoltCapsule(act, pos, dir, 0U, 8U, 9U, 1);
    cl_enemy_se_0046ffc0(act, pos);
    act[0x1da] = 1U;
  }
  if (act[0x716] != 0U) {
    CL_Actor_SetState(act, 0U);
  }
}

// ---------------------------------------------------------------------------
// 29. 0x004700f0 (bounds 0x004700f0..0x004702ef)
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Enemy_VA_004700f0(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  if (CL_Player_CheckFall(act) != 0U) {
    return;
  }
  switch (act[0x1da]) {
    case 0U: {
      CL_Cpc_SetMotionClipBlend(act, 0x202U, 10U);
      act[0x1da] = 1U;
      return;
    }
    case 1U: {
      if (act[0x716] != 0U) {
        CL_Cpc_SetMotionClipBlend(act, 0x204U, 10U);
        act[0x1da] = 2U;
        wr_u16(act, 0x1dcU, 0xdcU);
      }
      return;
    }
    case 2U: {
      uint16_t tmr = rd_u16(act, 0x1dcU);
      if (tmr == 0xc0U || tmr == 8U || tmr == 4U || tmr == 0U) {
        // 0x0047019a..0x004701a6: dur1 = (tmr == 0xc0) ? 0xb4 : 0
        const uint32_t dur1 = (tmr == 0xc0U) ? 0xb4U : 0U;
        const float yaw = rd_f32(act, 0x744U);
        const float dir[4] = { -std::sin(yaw), 0.0f, -std::cos(yaw), 1.0f };
        const float pos[4] = {
            dir[0] * 14.0f + rd_f32(act, 0x750U),
            rd_f32(act, 0x754U) - 7.0f,
            dir[2] * 14.0f + rd_f32(act, 0x758U),
            1.0f };
        CL_Proj_SpawnBoltCapsule(act, pos, dir, dur1, 8U, 9U, 1);
        if (rd_u16(act, 0x1dcU) == 0xc0U) {
          cl_enemy_se_0046ffc0(act, pos);
        }
      }
      tmr = rd_u16(act, 0x1dcU);
      wr_u16(act, 0x1dcU, static_cast<uint16_t>(tmr - 1U));
      if (tmr == 0U) {
        CL_Cpc_SetMotionClipBlend(act, 0x206U, 10U);
        act[0x1da] = 3U;
      }
      return;
    }
    case 3U: {
      if (act[0x716] != 0U) {
        CL_Cpc_SetMotionClipBlend(act, 0x204U, 10U);
        act[0x1da] = 4U;
        wr_u16(act, 0x1dcU, 0x3cU);
      }
      return;
    }
    case 4U: {
      const uint16_t tmr = rd_u16(act, 0x1dcU);
      wr_u16(act, 0x1dcU, static_cast<uint16_t>(tmr - 1U));
      if (tmr == 0U) {
        CL_Cpc_SetMotionClipBlend(act, 0x208U, 10U);
        act[0x1da] = 5U;
      }
      return;
    }
    case 5U: {
      if (act[0x716] != 0U) {
        CL_Actor_SetState(act, 0U);
      }
      return;
    }
    default:
      return;
  }
}

// ---------------------------------------------------------------------------
// 30. 0x00473050 (bounds 0x00473050..0x00473321)
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Enemy_VA_00473050(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  static constexpr float kPi    = 3.1415927410125732f;  // 0x0059144c
  static constexpr float kTwoPi = 6.2831854820251465f;  // 0x005914b4
  static constexpr float kInv46 = 0.021739130839705467f; // 0x005942c8

  switch (act[0x1da]) {
    case 0U: {
      CL_Cpc_SetMotionClipBlend(act, 0x200U, 0x14U);
      CL_Player_ZeroVel(act);
      uint8_t* tgt = static_cast<uint8_t*>(CL_Handle_Resolve(rd_u32(act, 0x284U)));
      if (tgt == nullptr) {
        act[0x1df9] = 6U;
        CL_Actor_SetState(act, 0U);
        return;
      }
      float diff[4]{};
      CL_Vec4_SubProxy(diff, reinterpret_cast<const float*>(act + 0x750U),
                       reinterpret_cast<const float*>(tgt + 0x750U));
      diff[1] = 0.0f;
      float dist = CL_Vec3_LengthProxy(diff);
      if (dist < 16.0f) {
        dist = 16.0f;
      } else if (dist > 48.0f) {
        dist = 48.0f;
      }
      wr_f32(act, 0x210U, 0.0f);
      wr_u32(act, 0x208U, 0x3d9467e2U);  // 0.072463766f
      wr_u32(act, 0x1f8U, 0xbfd55555U);  // -1.6666666f
      wr_f32(act, 0x200U, dist * kInv46);
      if (dist <= 16.0f) {
        wr_f32(act, 0x1dd8U, 0.0f);
      } else {
        float ang = CL_Vec3_Atan2XZ(diff);
        if (ang < -kPi) {
          ang = -kPi;
        } else if (ang > kPi) {
          ang = kPi;
        }
        wr_f32(act, 0x1dd4U, ang);
        float d = ang - rd_f32(act, 0x744U);
        if (d > kPi) {
          d -= kTwoPi;
        } else if (d < -kPi) {
          d += kTwoPi;
        }
        wr_f32(act, 0x1dd8U, d * kInv46);
      }
      act[0x1df6] = 1U;
      act[0x1da] = 1U;
      // fallthrough into case 1 (0x004731ed)
    }
    case 1U: {
      float ny = rd_f32(act, 0x1dd8U) + rd_f32(act, 0x744U);
      if (ny > kPi) {
        ny -= kTwoPi;
      } else if (ny < -kPi) {
        ny += kTwoPi;
      }
      wr_f32(act, 0x744U, ny);
      CL_Player_ApplyVelThunk(act);
      if (rd_f32(act, 0x1f8U) < 0.0f) {
        return;
      }
      act[0x1da] = 2U;
      return;
    }
    case 2U: {
      float ny = rd_f32(act, 0x1dd8U) + rd_f32(act, 0x744U);
      if (ny > kPi) {
        ny -= kTwoPi;
      } else if (ny < -kPi) {
        ny += kTwoPi;
      }
      wr_f32(act, 0x744U, ny);
      CL_Player_ApplyVelThunk(act);
      // 0x00473297..0x0047329f: signed cmp word [esi+0x6a8], 0x2e (jl)
      if (rd_i16(act, 0x6a8U) >= 0x2e) {
        CL_Cpc_DisableLayer(act + 0x2e4U, 0U);
        CL_Cpc_DisableLayer(act + 0x2e4U, 1U);
      }
      if (CL_Player_CheckFootGround(act) == 0U) {
        return;
      }
      CL_Player_ZeroVel(act);
      wr_u32(act, 0x754U, rd_u32(act, 0x240U));
      act[0x1df6] = 0U;
      CL_Cpc_EnableLayer(act + 0x2e4U, 0U);
      CL_Cpc_EnableLayer(act + 0x2e4U, 1U);
      act[0x1da] = 3U;
      // fallthrough into case 3 (0x00473300)
    }
    case 3U: {
      if (act[0x716] == 0U) {
        return;
      }
      act[0x1da] = 4U;
      CL_Actor_SetState(act, 0U);
      return;
    }
    default: {
      // 0x00473311: ja > 3 -> CL_Actor_SetState(act, 0)
      CL_Actor_SetState(act, 0U);
      return;
    }
  }
}

// ---------------------------------------------------------------------------
// Helper 0x00436190 (called by 0x004360f0, 0x00436500, 0x00436750)
// ---------------------------------------------------------------------------
static void CL_CDECL cl_enemy_00436190(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  act[0x1dfb] = 6U;
  CL_Actor_SetState(act, 0x11U);
  act[0x1e48] = 0U;
}

static inline uint8_t* sp_menu_slot_u8(uint32_t va) {
  return reinterpret_cast<uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_MenuSlotData, 0x00ad2a38)) + (va - 0x00ad2a38U);
}

static inline const uint8_t* sp_player0_u8(uint32_t off) {
  return reinterpret_cast<const uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_Player0Buf, 0x00ad9f28)) + off;
}

// ---------------------------------------------------------------------------
// 31. 0x004360f0 (bounds 0x004360f0..0x00436184)
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Enemy_VA_004360f0(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  uint8_t* boss = static_cast<uint8_t*>(CL_Handle_Resolve(rd_u32(sp_menu_slot_u8(0x00ad6144U), 0U)));
  if (boss == nullptr || rd_u16(boss, 0x1e0cU) == 0U) {
    cl_enemy_00436190(act);
    return;
  }
  const int32_t bone_idx = static_cast<int8_t>(act[0x21]);
  const uint8_t* bone_mat = cl_ptr32_decode<const uint8_t>(rd_u32(boss, 0x2e4U + static_cast<size_t>(bone_idx) * 4U));
  if (bone_mat != nullptr) {
    CL_Mat4_ToEulerXYZ_004fd3f0(reinterpret_cast<float*>(act + 0x740U),
                                reinterpret_cast<const float*>(bone_mat + 0xc0U));
    CL_Vec4_ScaleProxy(reinterpret_cast<float*>(act + 0x750U),
                       reinterpret_cast<const float*>(bone_mat + 0xc0U), -24.0f);  // 0xc1c00000
    CL_Vec4_AddProxy(reinterpret_cast<float*>(act + 0x750U),
                     reinterpret_cast<const float*>(act + 0x750U),
                     reinterpret_cast<const float*>(bone_mat + 0xf0U));
  }
}

// ---------------------------------------------------------------------------
// 32. 0x004361b0 (bounds 0x004361b0..0x00436205)
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Enemy_VA_004361b0(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  act[0x1e1d] = (act[0x1e1c] != 0U) ? 0x1aU : 0x14U;
  act[0x1e1c] = 0U;
  CL_Player_ResetComboState(act);
  act[0x188] = 0U;
  act[0x194] = 0U;
  CL_Cpc_SetMotionClip(act, 0U);
  act[0x900] = 0x80U;
  act[0x22] = static_cast<uint8_t>(act[0x22] & 0xbfU);
}

// ---------------------------------------------------------------------------
// Sub-handlers for 0x00436210: 0x00436260, 0x00436500, 0x00436750
// ---------------------------------------------------------------------------
// 0x00436260 (bounds 0x00436260..0x004364e1)
static void CL_CDECL cl_enemy_00436260(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  uint8_t* boss = static_cast<uint8_t*>(CL_Handle_Resolve(rd_u32(sp_menu_slot_u8(0x00ad6144U), 0U)));
  if (boss == nullptr || rd_u16(boss, 0x1e2U) == 0U) {
    CL_Actor_SetState(act, 0U);
    return;
  }
  const int16_t cnt = static_cast<int16_t>(rd_i16(act, 0x1deU) + 1);
  wr_u16(act, 0x1deU, static_cast<uint16_t>(cnt));
  switch (act[0x1d9]) {
    case 0U: {
      wr_u32(act, 0x750U, 0x427e6667U);
      wr_u32(act, 0x754U, 0xc2100000U);
      wr_u32(act, 0x758U, 0xc4460001U);
      wr_u32(act, 0x75cU, 0x3f800000U);
      std::memcpy(act + 0x224U, act + 0x750U, 16U);
      act[0x194] = 0U;
      act[0x188] = 0U;
      std::memset(act + 0x740U, 0, 16U);
      CL_Cpc_SetMotionClip(act, 0x236U);
      wr_u16(act, 0x1deU, 0U);
      wr_u16(act, 0x1e0U, 0U);
      act[0x1f1f] = 2U;
      act[0x1d9] = 1U;
      return;
    }
    case 1U: {
      const int16_t tmr = static_cast<int16_t>(rd_i16(act, 0x1e0U) - 1);
      wr_u16(act, 0x1e0U, static_cast<uint16_t>(tmr));
      if (tmr <= 0) {
        if (cnt < 0x46 || cnt > 0xa0) {
          CL_Sound_PlayActorBoneSe(0x00072000U, act, 0, 1U);
          wr_u16(act, 0x1e0U, 0x0aU);
        }
        if (rd_i16(act, 0x1deU) > 0x46) {
          CL_Sound_PlayActorBoneSe(0x00072200U, act, 0, 1U);
          wr_u16(act, 0x1e0U, (rd_i16(act, 0x1deU) == 0xa0) ? 0U : 0x14U);
        }
      }
      if (rd_i16(act, 0x1deU) >= 0xdc) {
        act[0x1f1f] = 1U;
        wr_u16(act, 0x1e0U, 0U);
        act[0x1d9] = 2U;
      }
      return;
    }
    case 2U: {
      const int16_t tmr = static_cast<int16_t>(rd_i16(act, 0x1e0U) - 1);
      wr_u16(act, 0x1e0U, static_cast<uint16_t>(tmr));
      if (tmr <= 0) {
        CL_Sound_PlayActorBoneSe(0x00072500U, nullptr, 0, 1U);
        wr_u16(act, 0x1e0U, 0x0aU);
      }
      if (rd_i16(act, 0x1deU) >= 0x14a) {
        CL_Sound_PlayActorBoneSe(0x00072300U, nullptr, 0, 1U);
        wr_u16(act, 0x1e0U, 0x0aU);
        act[0x1d9] = 3U;
      }
      return;
    }
    case 3U: {
      const int16_t tmr = static_cast<int16_t>(rd_i16(act, 0x1e0U) - 1);
      wr_u16(act, 0x1e0U, static_cast<uint16_t>(tmr));
      if (tmr <= 0) {
        CL_Sound_PlayActorBoneSe(0x00072300U, nullptr, 0, 1U);
        wr_u16(act, 0x1e0U, 0x14U);
      }
      if (rd_i16(act, 0x1deU) == 0x15e) {
        CL_Cpc_SetMotionClip(act, 0U);
        wr_u32(act, 0x750U, 0U);
        wr_u32(act, 0x754U, 0xc4800000U);
        wr_u32(act, 0x758U, 0U);
        wr_u32(act, 0x75cU, 0x3f800000U);
        std::memcpy(act + 0x224U, act + 0x750U, 16U);
      }
      if (rd_i16(act, 0x1deU) >= 0x190) {
        act[0x1e1c] = 1U;
        CL_Actor_SetState(act, 0U);
      }
      return;
    }
    default:
      return;
  }
}

// 0x00436500 (bounds 0x00436500..0x00436731)
static void CL_CDECL cl_enemy_00436500(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  uint8_t* boss = static_cast<uint8_t*>(CL_Handle_Resolve(rd_u32(sp_menu_slot_u8(0x00ad6144U), 0U)));
  if (boss == nullptr) {
    cl_enemy_00436190(act);
    return;
  }
  switch (act[0x1d9]) {
    case 0U: {
      boss[0x1e11] = 1U;
      wr_u32(act, 0x750U, 0x42840000U);
      wr_u32(act, 0x754U, 0U);
      wr_u32(act, 0x758U, 0x430c6667U);
      wr_u32(act, 0x75cU, 0U);
      std::memcpy(act + 0x224U, act + 0x750U, 16U);
      act[0x194] = 0U;
      act[0x188] = 0U;
      std::memset(act + 0x740U, 0, 16U);
      CL_Cpc_SetMotionClip(act, 0x200U);
      wr_u16(act, 0x1e0U, 0U);
      act[0x1d9] = 1U;
      return;
    }
    case 1U: {
      const int16_t tmr = static_cast<int16_t>(rd_i16(act, 0x1e0U) - 1);
      wr_u16(act, 0x1e0U, static_cast<uint16_t>(tmr));
      if (tmr <= 0) {
        CL_Sound_PlayActorBoneSe(0x00072100U, act, 0, 1U);
        wr_u16(act, 0x1e0U, 0x0aU);
      }
      if (rd_i16(act, 0x6a8U) >= 0x14) {
        act[0x1f1e] = 0U;
        act[0x1f1f] = 0U;
        CL_Proj_SpawnLightningChain(act, nullptr, cl_ptr32_encode(act + 0x1f1eU), 0);
        act[0x1d9] = 2U;
      }
      return;
    }
    case 2U: {
      const int16_t tmr = static_cast<int16_t>(rd_i16(act, 0x1e0U) - 1);
      wr_u16(act, 0x1e0U, static_cast<uint16_t>(tmr));
      if (tmr <= 0) {
        CL_Sound_PlayActorBoneSe(0x00072100U, act, 0, 1U);
        wr_u16(act, 0x1e0U, 0x0aU);
      }
      if (rd_i16(act, 0x6a8U) >= 0xc6) {
        act[0x1f1e] = 3U;
        act[0x1d9] = 3U;
      }
      return;
    }
    case 3U: {
      const int16_t tmr = static_cast<int16_t>(rd_i16(act, 0x1e0U) - 1);
      wr_u16(act, 0x1e0U, static_cast<uint16_t>(tmr));
      if (tmr <= 0) {
        CL_Sound_PlayActorBoneSe(0x00072000U, act, 0, 1U);
        wr_u16(act, 0x1e0U, 8U);
      }
      if (rd_i16(act, 0x6a8U) >= 0x1ac) {
        CL_Sound_PlayActorBoneSe(0x00071900U, act, 0, 1U);
        act[0x1f1f] = 1U;
        wr_u16(act, 0x1e08U, 0xffffU);
        wr_u16(act, 0x1deU, 0x80U);
        act[0x1d9] = 4U;
      }
      return;
    }
    case 4U: {
      int16_t alpha = static_cast<int16_t>(rd_i16(act, 0x1deU) - 4);
      wr_u16(act, 0x1deU, static_cast<uint16_t>(alpha));
      if (alpha <= 0) {
        alpha = 1;
        wr_u16(act, 0x1deU, 1U);
        if (act[0x716] != 0U) {
          act[0x22] = static_cast<uint8_t>(act[0x22] | 0x40U);
          act[0x1e10] = 2U;
          act[0x1df9] = 2U;
          CL_Actor_SetState(act, 0x10U);
        }
      }
      act[0x900] = static_cast<uint8_t>(alpha);
      return;
    }
    default:
      return;
  }
}

// 0x00436750 (bounds 0x00436750..0x004368e5)
static void CL_CDECL cl_enemy_00436750(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  uint8_t* boss = static_cast<uint8_t*>(CL_Handle_Resolve(rd_u32(sp_menu_slot_u8(0x00ad6144U), 0U)));
  if (boss == nullptr) {
    cl_enemy_00436190(act);
    return;
  }
  wr_u16(act, 0x1e08U, 0xffffU);
  static constexpr int32_t kSeCue_005c1948[9] = {
      10, 0x00072000, 20, 0x00072100, 40, 0x00072200, 140, 0x00071d00, -1
  };
  switch (act[0x1d9]) {
    case 0U: {
      act[0x189] = 0xffU;
      act[0x188] = 0U;
      act[0x194] = 0U;
      CL_Cpc_SetMotionClip(act, 0U);
      boss[0x1e11] = 2U;
      act[0x1d9] = 1U;
      // fallthrough into case 1 (0x00436832)
    }
    case 1U: {
      if (rd_u16(boss, 0x1e2U) != 0U) {
        act[0x22] = static_cast<uint8_t>(act[0x22] & 0xbfU);
        act[0x900] = 0x80U;
        CL_Cpc_SetMotionClip(act, 0x202U);
        CL_Sound_PlayActorBoneSe(0x00072000U, act, 0, 1U);
        wr_u16(act, 0x1e0U, 0U);
        act[0x1d9] = 2U;
      } else {
        act[0x1e10] = 2U;
        act[0x900] = 1U;
      }
      break;
    }
    case 2U: {
      const int16_t idx = rd_i16(act, 0x1e0U);
      if (idx >= 0 && idx < 9) {
        const int32_t frame = kSeCue_005c1948[idx];
        if (frame != -1 && static_cast<int32_t>(rd_i16(act, 0x6a8U)) == frame) {
          CL_Sound_PlayActorBoneSe(static_cast<uint32_t>(kSeCue_005c1948[idx + 1]), act, 0, 1U);
          wr_u16(act, 0x1e0U, static_cast<uint16_t>(idx + 2));
        }
      }
      if (act[0x716] != 0U) {
        boss[0x1e11] = 0U;
        wr_u16(act, 0x1e08U, 0U);
        act[0x189] = 0U;
        CL_Actor_SetState(act, 0U);
      }
      break;
    }
    default:
      break;
  }
  const int32_t bone_idx = static_cast<int8_t>(act[0x21]);
  const uint8_t* bone_mat = cl_ptr32_decode<const uint8_t>(rd_u32(boss, 0x2e4U + static_cast<size_t>(bone_idx) * 4U));
  if (bone_mat != nullptr) {
    CL_Mat4_ToEulerXYZ_004fd3f0(reinterpret_cast<float*>(act + 0x740U),
                                reinterpret_cast<const float*>(bone_mat + 0xc0U));
    CL_Vec4_ScaleProxy(reinterpret_cast<float*>(act + 0x750U),
                       reinterpret_cast<const float*>(bone_mat + 0xc0U), -24.0f);
    CL_Vec4_AddProxy(reinterpret_cast<float*>(act + 0x750U),
                     reinterpret_cast<const float*>(act + 0x750U),
                     reinterpret_cast<const float*>(bone_mat + 0xf0U));
  }
}

// ---------------------------------------------------------------------------
// 33. 0x00436210 (bounds 0x00436210..0x0043625c)
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Enemy_VA_00436210(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  typedef void (CL_CDECL* SubFn)(void*);
  static const SubFn kTbl[8] = {
      cl_enemy_00436260, cl_enemy_00436500, cl_enemy_00436750, cl_enemy_00436260,
      cl_enemy_00436260, cl_enemy_00436260, cl_enemy_00436260, cl_enemy_00436260
  };
  const uint8_t idx = act[0x1df9];
  const SubFn fn = (idx < 8U) ? kTbl[idx] : cl_enemy_00436260;
  wr_u32(act, 0x1c8U, cl_ptr32_encode(reinterpret_cast<const void*>(fn)));
  fn(act);
}

// ---------------------------------------------------------------------------
// 34. 0x00436a10 (bounds 0x00436a10..0x00436ae8)
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Enemy_VA_00436a10(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  // 0x00436a18: signed cmp word [esi+0x6a8], 8 (jge)
  act[0x900] = (rd_i16(act, 0x6a8U) < 8) ? 1U : 0x80U;
  float diff[4]{};
  CL_Vec4_Sub(diff, reinterpret_cast<const float*>(sp_player0_u8(0x750U)),
              reinterpret_cast<const float*>(act + 0x750U));
  diff[1] = 0.0f;
  CL_Vec3_NormalizeScaleCopyW(diff, diff, 0.1f);  // 0x3dcccccc
  CL_Vec4_Add(reinterpret_cast<float*>(act + 0x750U),
              reinterpret_cast<const float*>(act + 0x750U), diff);
  const uint16_t cnt = rd_u16(act, 0x1e0U);
  wr_u16(act, 0x1e0U, static_cast<uint16_t>(cnt + 1U));
  if (cnt == 0x0aU) {
    CL_Fx_SpawnDebrisBurst64Task(reinterpret_cast<const uint32_t*>(act), act + 0x750U, 0x41a00000U, 0x96U);
  }
  if (rd_u16(act, 0x6a8U) == 1U) {
    static constexpr uint32_t kSe_005c1a58[3] = { 0x00070d00U, 0x00070e00U, 0x00070f00U };
    const uint32_t se = kSe_005c1a58[(CL_Rand16() & 0xffffU) % 3U];
    CL_Sound_PlayActorBoneSe(se, act, 0, 1U);
  }
  if (act[0x716] != 0U) {
    CL_Enemy_FreeAndDrop(act);
  }
}

// ---------------------------------------------------------------------------
// 35. 0x00437740 (bounds 0x00437740..0x00437789)
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Enemy_VA_00437740(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  act[0x1df6] = 1U;
  const uint8_t phase = act[0x1d9];
  if (phase == 0U) {
    act[0x1da] = 0U;
    act[0x1d9] = static_cast<uint8_t>(phase + 1U);
    act[0x1e89] = 0U;
  } else if (phase != 1U) {
    return;
  }
  // 0x00437781: call dword ptr [4*ecx + 0x5c1f48]
  typedef void (CL_CDECL *EnemyFn)(void*);
  static const EnemyFn kTable_005c1f48[17] = {
      &CL_Unk004376a0,
      &CL_Enemy_SpReturnIdle, &CL_Enemy_SpReturnIdle, &CL_Enemy_SpReturnIdle,
      &CL_Enemy_SpReturnIdle, &CL_Enemy_SpReturnIdle, &CL_Enemy_SpReturnIdle,
      &CL_Enemy_SpReturnIdle, &CL_Enemy_SpReturnIdle, &CL_Enemy_SpReturnIdle,
      &CL_Enemy_SpReturnIdle, &CL_Enemy_SpReturnIdle, &CL_Enemy_SpReturnIdle,
      &CL_Enemy_SpReturnIdle, &CL_Enemy_SpReturnIdle,
      reinterpret_cast<EnemyFn>(&CL_NoOp_00405ba0),
      &CL_Enemy_State1_TurnInit_B,
  };
  const uint8_t sub = act[0x1df9];
  if (sub < 17U) {
    kTable_005c1f48[sub](act);
  }
}

// ---------------------------------------------------------------------------
// 36. 0x00439c00 (bounds 0x00439c00..0x00439c34)
// ---------------------------------------------------------------------------
extern "C" uint32_t CL_CDECL CL_Enemy_VA_00439c00(void* actor, const uint8_t* atk_desc, void* attacker_v) {
  (void)atk_desc;
  uint8_t* act = static_cast<uint8_t*>(actor);
  const uint8_t* attacker = static_cast<const uint8_t*>(attacker_v);
  if (attacker != nullptr && attacker[0x1e] == 0U) {
    const uint8_t add = (rd_u16(attacker, 0x1ceU) == 0U) ? 10U : 2U;
    act[0x1eb2] = static_cast<uint8_t>(act[0x1eb2] + add);
  }
  return 0U;
}

// ---------------------------------------------------------------------------
// 37. 0x0044d1f0 (bounds 0x0044d1f0..0x0044d246)
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Enemy_VA_0044d1f0(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  act[0x185] = static_cast<uint8_t>(act[0x185] & 0xfeU);
  wr_u16(act, 0x1e08U, 0xffffU);
  const int16_t alpha = static_cast<int16_t>(rd_i16(act, 0x1e2U) - 5);
  wr_u16(act, 0x1e2U, static_cast<uint16_t>(alpha));
  if (alpha <= 0) {
    act[0x900] = 1U;
    wr_u16(act, 0x1e2U, 1U);
    CL_Enemy_FreeAndDrop(act);
    return;
  }
  act[0x900] = static_cast<uint8_t>(alpha);
}

// ---------------------------------------------------------------------------
// 38. 0x0044d250 (bounds 0x0044d250..0x0044d2e0)
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Enemy_VA_0044d250(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  wr_u32(act, 0x1e88U, 0x3cU);
  CL_Fx_SpawnScaledExplosion00495c20(reinterpret_cast<const float*>(act + 0x750U), 31.0f);  // 0x41f80000
  CL_Proj_SpawnGrowOrb(reinterpret_cast<const uint32_t*>(act),
                       reinterpret_cast<const uint32_t*>(act + 0x750U), 0x31);
  act[0x189] = 0U;
  act[0x1d3] = 0U;
  act[0x900] = 0x80U;
  wr_u16(act, 0x1e2U, 0x80U);
  act[0x188] = 0U;
  act[0x194] = 0U;
  CL_Player_ZeroVel(act);
  const uint8_t* p00 = cl_ptr32_decode<const uint8_t>(rd_u32(sp_menu_slot_u8(0x00ad62b8U), 0U));
  const uint16_t cid = rd_u16(act, 0x1ceU);
  wr_u16(act, 0x1e4aU, 0U);
  if (p00 != nullptr) {
    wr_u32(act, 0x1e4cU, rd_u32(p00, 0x3778U + static_cast<size_t>(cid) * 0x10U));
  }
  act[0x1e48] = 1U;
}

// ---------------------------------------------------------------------------
// 39. 0x0044f5e0 (bounds 0x0044f5e0..0x0044f65e)
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Enemy_VA_0044f5e0(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  act[0x1df6] = 0U;
  CL_Player_ResetComboState(act);
  CL_Player_ZeroVel(act);
  act[0x188] = 0U;
  act[0x194] = 0U;
  CL_Cpc_SetMotionClip(act, 0x224U);
  if (static_cast<uint8_t>(CL_GLOBAL_VAR(uint32_t, g_GcsInitPassFlag, 0x00b2292c) & 0xffU) == 0U) {
    CL_Sound_PlaySe(0x00041800, -1, -1, -1);
  }
  if (rd_u16(act, 0x1ceU) != 0x63U) {
    CL_Fx_SpawnLegionAura(act);
  }
  act[0x1d9] = 0U;
  CL_Pad_SetVibration(0, 0x78, 0xb4, -1, 0);
}

// ---------------------------------------------------------------------------
// 40. 0x00473570 (bounds 0x00473570..0x004736e4)
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Enemy_VA_00473570(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  wr_u16(act, 0x1e08U, 0xffffU);
  switch (act[0x1da]) {
    case 0U: {
      CL_Player_StepVel(act);
      if (rd_f32(act, 0x1f8U) < 0.0f) {
        return;
      }
      act[0x1da] = 1U;
      // fallthrough into case 1 (0x004735be)
    }
    case 1U: {
      CL_Player_StepVel(act);
      if (CL_Player_CheckLandingAllFeet(act) == 0U) {
        return;
      }
      act[0x1df6] = 3U;
      wr_u32(act, 0x754U, rd_u32(act, 0x240U));
      wr_f32(act, 0x208U, 0.0f);
      wr_f32(act, 0x1f8U, 0.0f);
      CL_Cpc_SetMotionClip(act, 0x106U);
      const float* pos = reinterpret_cast<const float*>(act + 0x750U);
      CL_Sound_PlayActorCatSe(2U, 0, pos, act);
      CL_Sound_PlayActorCatSe(2U, 1, pos, act);
      act[0x1da] = 2U;
      return;
    }
    case 2U: {
      CL_Vec4_ScaleProxy(reinterpret_cast<float*>(act + 0x204U),
                         reinterpret_cast<const float*>(act + 0x204U), 0.97f);  // 0x3f7851ec
      CL_Vec4_ScaleProxy(reinterpret_cast<float*>(act + 0x1f4U),
                         reinterpret_cast<const float*>(act + 0x1f4U), 0.97f);
      CL_Player_StepVel(act);
      if (rd_i16(act, 0x6a8U) < 8) {
        return;
      }
      act[0x1da] = 3U;
      // fallthrough into case 3 (0x0047366e)
    }
    case 3U: {
      if (act[0x20] == 1U && act[0x1d5] == 0U) {
        void* task = CL_Fx_SpawnDisintegrateTask00491e50(act);
        act[0x1d5] = (task != nullptr) ? 2U : 1U;
        const float* pos = reinterpret_cast<const float*>(act + 0x750U);
        CL_Sound_PlayActorCatSe(4U, 0, pos, act);
        CL_Sound_PlayActorCatSe(3U, 0, pos, act);
        wr_u16(act, 0x1dcU, 0x1eU);
        act[0x1da] = 4U;
        // fallthrough into case 4 (0x004736bf)
      } else {
        return;
      }
    }
    case 4U: {
      const int16_t tmr = static_cast<int16_t>(rd_i16(act, 0x1dcU) - 1);
      wr_u16(act, 0x1dcU, static_cast<uint16_t>(tmr));
      if (tmr <= 0 && act[0x1d5] == 1U) {
        CL_Enemy_FreeAndDrop(act);
      }
      return;
    }
    default:
      return;
  }
}

// Shared core for 0x00475790 (pct_thresh=10) and 0x00476870 (pct_thresh=20)
static void enemy_guard_dmg_cb_core(void* actor, const uint8_t* atk_desc, void* attacker_v, int32_t pct_thresh) {
  (void)atk_desc;
  uint8_t* act = static_cast<uint8_t*>(actor);
  const uint8_t* attacker = static_cast<const uint8_t*>(attacker_v);
  if (attacker == nullptr) return;
  if (attacker[0x1e] != 0U) {
    const uint8_t* st = cl_ptr32_decode<const uint8_t>(rd_u32(act, 0x1e2cU));
    wr_u16(act, 0x1dfeU, 0U);
    if (st != nullptr) {
      wr_u16(act, 0x1e00U, rd_u16(st, 2U));
    }
    return;
  }
  const uint8_t state = act[0x1df7];
  if (state == 0x10U) {
    if (act[0x1df9] == 0x19U && act[0x1da] != 2U) {
      wr_f32(act, 0x744U,
             CL_Vec3_Atan2DeltaXZ(reinterpret_cast<const float*>(act + 0x750U),
                                  reinterpret_cast<const float*>(attacker + 0x750U)));
      return;
    }
    return;
  }
  const uint8_t air = act[0x1df6];
  if (air == 1U || air == 3U) return;

  float diff[4]{};
  CL_Vec4_SubProxy(diff, reinterpret_cast<const float*>(act + 0x750U),
                   reinterpret_cast<const float*>(attacker + 0x750U));
  diff[1] = 0.0f;
  static constexpr float kPi     = 3.1415927410125732f;  // 0x0059144c
  static constexpr float kTwoPi  = 6.2831854820251465f;  // 0x005914b4
  static constexpr float kHalfPi = 1.5707963705062866f;  // 0x00591704
  float dy = CL_Vec3_Atan2XZ(diff) - rd_f32(act, 0x744U);
  if (dy > kPi) {
    dy -= kTwoPi;
  } else if (dy < -kPi) {
    dy += kTwoPi;
  }
  if (CL_Math_Fabs(dy) > kHalfPi) return;
  const int32_t roll = static_cast<int32_t>(CL_Rand16() & 0xffffU) % 100;
  if (roll > pct_thresh && act[0x1df7] != 6U) return;
  wr_f32(act, 0x744U,
         CL_Vec3_Atan2DeltaXZ(reinterpret_cast<const float*>(act + 0x750U),
                              reinterpret_cast<const float*>(attacker + 0x750U)));
  wr_u16(act, 0x1dfeU, 0U);
  wr_u16(act, 0x1e00U, 0x64U);
  CL_Actor_SetState(act, 6U);
}

// ---------------------------------------------------------------------------
// 41. 0x00475790 (bounds 0x00475790..0x004758f4, roll <= 10 at 0x00475891)
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Enemy_VA_00475790(void* actor, const uint8_t* atk_desc, void* attacker_v) {
  enemy_guard_dmg_cb_core(actor, atk_desc, attacker_v, 10);
}

// ---------------------------------------------------------------------------
// 42. 0x00476870 (bounds 0x00476870..0x004769d4, roll <= 20 at 0x00476971)
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Enemy_VA_00476870(void* actor, const uint8_t* atk_desc, void* attacker_v) {
  enemy_guard_dmg_cb_core(actor, atk_desc, attacker_v, 20);
}

// ===========================================================================
// A3: 1:1 handlers split from former RC2 shared fallback groups
// ===========================================================================

static inline void set_actor_desc_005c9938_or_005c9a98(uint8_t* act) {
  const uint32_t* desc_tbl = CL_GLOBAL_PTR(uint32_t, g_Unk005cc7f8, 0x005cc7f8);
  const uint16_t slot = (rd_u16(act, 0x1ceU) == 0x5eU) ? 0x5eU : 0x38U;
  const uint32_t dh = desc_tbl[slot];
  if (dh != 0U) {
    const uint8_t* d = cl_ptr32_decode<const uint8_t>(dh);
    wr_u32(act, 0x1dc8U, dh);
    wr_u32(act, 0x1e28U, cl_ptr32_encode(d + 0x70U));
  }
}

// ---------------------------------------------------------------------------
// 43. 0x004741e0 (bounds 0x004741e0..0x004741fc)
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Enemy_VA_004741e0(void* actor) {
  if (CL_Actor_CheckYawCollisionState004809f0(actor) == 0) {
    CL_Enemy_State3_RunTick(actor);
  }
}

// ---------------------------------------------------------------------------
// 44. 0x004741c0 (bounds 0x004741c0..0x004741dc)
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Enemy_VA_004741c0(void* actor) {
  if (CL_Actor_CheckYawCollisionState004809f0(actor) == 0) {
    CL_Enemy_State2_WalkTick(actor);
  }
}

// ---------------------------------------------------------------------------
// 45. 0x0046da00 (bounds 0x0046da00..0x0046da0b)
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Enemy_VA_0046da00(void* actor) {
  CL_Sound_TickIdleSeTimer(actor);
}

// ---------------------------------------------------------------------------
// 46. 0x0046dda0 (bounds 0x0046dda0..0x0046ddb7)
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Enemy_VA_0046dda0(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  act[0x1df6] = 1U;
  wr_u32(act, 0x1dd0U, rd_u32(act, 0x744U));
}

// ---------------------------------------------------------------------------
// 47. 0x0046f150 (bounds 0x0046f150..0x0046f162)
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Enemy_VA_0046f150(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  act[0x1df7] = 0U;
  CL_Sound_InitIdleSeTimer(act);
}

// ---------------------------------------------------------------------------
// 48. 0x0046f8a0 (bounds 0x0046f8a0..0x0046f8c5)
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Enemy_VA_0046f8a0(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  if (act[0x716] != 0U) {
    wr_u32(act, 0x1dd4U, rd_u32(act, 0x1dccU));
    CL_Actor_SetState(act, 0U);
  }
}

// ---------------------------------------------------------------------------
// 49. 0x0046f900 (bounds 0x0046f900..0x0046fa62)
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Enemy_VA_0046f900(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  wr_u16(act, 0x1e08U, 0xffffU);
  switch (act[0x1da]) {
    case 0U: {
      if (CL_Player_CheckFootGround(act) != 0U) {
        act[0x1da] = 1U;
        CL_Player_ZeroVel(act);
        CL_Cpc_SetMotionClip(act, 0x104U);
        return;
      }
      CL_Player_StepVel(act);
      return;
    }
    case 1U: {
      if (act[0x716] == 0U) return;
      const float* pos = reinterpret_cast<const float*>(act + 0x750U);
      CL_Sound_PlayActorCatSe(2U, 0, pos, act);
      CL_Sound_PlayActorCatSe(2U, 1, pos, act);
      CL_Cpc_SetMotionClip(act, 0x11cU);
      act[0x1da] = 2U;
      // fallthrough into case 2 (0x0046f99c)
    }
    case 2U: {
      if (act[0x716] == 0U) return;
      act[0x900] = 0x80U;
      wr_u16(act, 0x1e2U, 0x80U);
      const uint32_t half_len = static_cast<uint32_t>(rd_u16(act, 0x6a6U)) >> 1U;
      const int16_t step = (half_len != 0U) ? static_cast<int16_t>(0x80 / static_cast<int32_t>(half_len)) : 0x80;
      wr_u16(act, 0x1deU, static_cast<uint16_t>(step));
      CL_Sound_PlayActorCatSe(3U, 0, reinterpret_cast<const float*>(act + 0x750U), act);
      act[0x1da] = 3U;
      // fallthrough into case 3 (0x0046f9ec)
    }
    case 3U: {
      int16_t alpha = static_cast<int16_t>(rd_i16(act, 0x1e2U) - rd_i16(act, 0x1deU));
      wr_u16(act, 0x1e2U, static_cast<uint16_t>(alpha));
      if (alpha <= 0) {
        alpha = 1;
        wr_u16(act, 0x1e2U, 1U);
        act[0x1e10] = 2U;
        act[0x1da] = 4U;
      }
      act[0x900] = static_cast<uint8_t>(alpha);
      if (act[0x20] == 1U && act[0x1d5] == 0U) {
        void* task = CL_Fx_SpawnDisintegrateTask00491e50(act);
        act[0x1d5] = (task != nullptr) ? 2U : 1U;
      }
      return;
    }
    default: {
      if (act[0x1d5] == 1U) {
        CL_Enemy_FreeAndDrop(act);
      }
      return;
    }
  }
}

// ---------------------------------------------------------------------------
// 50. 0x0046cfa0 (bounds 0x0046cfa0..0x0046cfee)
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Enemy_VA_0046cfa0(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  set_actor_desc_005c9938_or_005c9a98(act);
  const uint8_t* desc = cl_ptr32_decode<const uint8_t>(rd_u32(act, 0x1dc8U));
  if (desc == nullptr) return;
  const uint32_t* hit1_tbl = cl_ptr32_decode<const uint32_t>(rd_u32(desc, 0x60U));
  if (hit1_tbl == nullptr) return;
  typedef void (CL_CDECL* Fn)(void*);
  Fn fn = reinterpret_cast<Fn>(cl_ptr32_decode<void>(hit1_tbl[act[0x1dfb]]));
  if (fn != nullptr) {
    fn(act);
  }
}

// ---------------------------------------------------------------------------
// 51. 0x0046fa80 (bounds 0x0046fa80..0x0046fb29)
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Enemy_VA_0046fa80(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  wr_u16(act, 0x1e08U, 0xffffU);
  act[0x1df6] = 3U;
  CL_Sound_PlayActorCatSe(4U, 0, reinterpret_cast<const float*>(act + 0x750U), act);
  static constexpr float kKbScale = 1.000499963760376f;  // 0x00593048
  act[0x1df6] = 1U;
  wr_f32(act, 0x1f8U, 0.0f);
  wr_f32(act, 0x1f4U, rd_f32(act, 0x1e4U) * kKbScale);
  wr_f32(act, 0x1fcU, rd_f32(act, 0x1ecU) * kKbScale);
  wr_u32(act, 0x208U, rd_u32(sp_menu_slot_u8(0x00ad53ccU), 0U));
  wr_u32(act, 0x210U, 0U);
  wr_u32(act, 0x20cU, 0U);
  wr_u32(act, 0x204U, 0U);
  wr_u32(act, 0x200U, 0U);
  CL_Cpc_SetMotionClipBlend(act, 0x16U, 0x1eU);
  CL_Fx_SpawnDeathAura(act, 0xf0U);
  act[0x1e1e] = 0U;
  act[0x1e1d] = 0U;
  act[0x1e1c] = 0U;
}

// ---------------------------------------------------------------------------
// 52. 0x00476c00 (bounds 0x00476c00..0x00476d33)
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Enemy_VA_00476c00(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  if (CL_Player_CheckFall(act) != 0U) return;
  CL_Sound_TickIdleSeTimer(act);
  if (act[0x1d9] == 1U) {
    CL_Player_ApplyVelThunk(act);
    if (act[0x716] != 0U) {
      CL_Actor_SetState(act, 0U);
    }
    return;
  }
  if (rd_i16(act, 0x1e5cU) == -1) {
    act[0x1d9] = static_cast<uint8_t>(act[0x1d9] + 1U);
    CL_Player_ZeroVel(act);
    CL_Cpc_SetMotionClipBlend(act, 0x10U, 0x32U);
    return;
  }
  static constexpr float kHalfPi = 1.5707963705062866f;  // 0x00591704
  const float diff = CL_Player_GetStickYawDiff(act, 1);
  if (diff <= kHalfPi) {
    const uint8_t* desc = cl_ptr32_decode<const uint8_t>(rd_u32(act, 0x1dc8U));
    CL_Player_LerpYaw(act, rd_f32(act, 0x1e60U), desc ? rd_f32(desc, 8U) : 0.0f);
    wr_u32(act, 0x744U, rd_u32(act, 0x1dd4U));
  } else {
    CL_Actor_SetState(act, 1U);
    const uint8_t* desc = cl_ptr32_decode<const uint8_t>(rd_u32(act, 0x1dc8U));
    const uint8_t turn_f = desc ? desc[0] : 1U;
    wr_u32(act, 0x1dd4U, rd_u32(act, 0x1e60U));
    wr_f32(act, 0x1dd8U, (turn_f != 0U) ? (diff / static_cast<float>(turn_f)) : 0.0f);
    wr_u16(act, 0x1dcU, static_cast<uint16_t>(turn_f));
  }
  if (act[0x1e0e] != 0U) {
    CL_Actor_SetState(act, 2U);
    return;
  }
  if (CL_Actor_CheckYawCollisionState004809f0(act) == 0) {
    CL_Player_ApplyVelThunk(act);
  }
}

// ---------------------------------------------------------------------------
// 53. 0x00470480 (bounds 0x00470480..0x00470566)
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Enemy_VA_00470480(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  if (CL_Player_CheckFall(act) != 0U) return;
  CL_Sound_TickIdleSeTimer(act);
  if (rd_i16(act, 0x1e5cU) == -1) {
    CL_Actor_SetState(act, 0U);
    return;
  }
  static constexpr float kTwoThirdsPi = 2.094395160675049f;  // 0x00592f28
  const float diff = CL_Player_GetStickYawDiff(act, 1);
  if (diff < kTwoThirdsPi) {
    const uint8_t* desc = cl_ptr32_decode<const uint8_t>(rd_u32(act, 0x1dc8U));
    CL_Player_LerpYaw(act, rd_f32(act, 0x1e60U), desc ? rd_f32(desc, 8U) : 0.0f);
    wr_u32(act, 0x744U, rd_u32(act, 0x1dd4U));
  } else {
    CL_Actor_SetState(act, 1U);
    const uint8_t* desc = cl_ptr32_decode<const uint8_t>(rd_u32(act, 0x1dc8U));
    const uint8_t turn_f = desc ? desc[0] : 1U;
    wr_u32(act, 0x1dd4U, rd_u32(act, 0x1e60U));
    wr_f32(act, 0x1dd8U, (turn_f != 0U) ? (diff / static_cast<float>(turn_f)) : 0.0f);
    wr_u16(act, 0x1dcU, static_cast<uint16_t>(turn_f));
  }
  CL_Player_ApplyVelThunk(act);
  wr_u32(act, 0x1dd4U, rd_u32(act, 0x744U));
  if (act[0x1e0e] != 0U) {
    CL_Actor_SetState(act, 2U);
  }
}

// ---------------------------------------------------------------------------
// 54. 0x00473b50 (bounds 0x00473b50..0x00473d8a)
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Enemy_VA_00473b50(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  if (CL_Player_CheckFall(act) != 0U) return;
  switch (act[0x1d9]) {
    case 0U: {
      if (CL_Enemy_IsIdleAnimReady(act) == 0U) return;
      act[0x1df6] = 0U;
      CL_Player_ZeroVel(act);
      CL_Cpc_SetMotionClip(act, 0x0cU);
      act[0x1d9] = static_cast<uint8_t>(act[0x1d9] + 1U);
      // fallthrough into case 1 (0x00473bd8)
    }
    case 1U: {
      if (act[0x716] == 0U) return;
      act[0x1d9] = static_cast<uint8_t>(act[0x1d9] + 1U);
      const uint8_t* desc = cl_ptr32_decode<const uint8_t>(rd_u32(act, 0x1dc8U));
      if (desc != nullptr) {
        wr_u32(act, 0x200U, rd_u32(desc, 0x10U));
        wr_u32(act, 0x210U, rd_u32(desc, 0x14U));
      }
      // fallthrough into case 2 (0x00473c0c)
    }
    case 2U: {
      CL_Sound_TickIdleSeTimer(act);
      if (rd_i16(act, 0x1e5cU) == -1) {
        act[0x1d9] = static_cast<uint8_t>(act[0x1d9] + 1U);
        CL_Player_ZeroVel(act);
        CL_Cpc_SetMotionClipBlend(act, 0x10U, 0x32U);
        return;
      }
      static constexpr float kPi     = 3.1415927410125732f;  // 0x0059144c
      static constexpr float kTwoPi  = 6.2831854820251465f;  // 0x005914b4
      static constexpr float kHalfPi = 1.5707963705062866f;  // 0x00591704
      float d = wrap_angle_pi(rd_f32(act, 0x1e60U) - rd_f32(act, 0x744U));
      if (d <= 0.0f) {
        if (CL_Math_Fabs(d) > kPi) {
          d = kTwoPi - CL_Math_Fabs(d);
        }
      } else {
        if (CL_Math_Fabs(d) > kPi) {
          d = -(kTwoPi - CL_Math_Fabs(d));
        }
      }
      if (CL_Math_Fabs(d) < kHalfPi) {
        const uint8_t* desc = cl_ptr32_decode<const uint8_t>(rd_u32(act, 0x1dc8U));
        CL_Player_LerpYaw(act, rd_f32(act, 0x1e60U), desc ? rd_f32(desc, 8U) : 0.0f);
        wr_u32(act, 0x744U, rd_u32(act, 0x1dd4U));
      } else {
        CL_Actor_SetState(act, 1U);
        const uint8_t* desc = cl_ptr32_decode<const uint8_t>(rd_u32(act, 0x1dc8U));
        const uint8_t turn_f = desc ? desc[0] : 1U;
        wr_u32(act, 0x1dd4U, rd_u32(act, 0x1e60U));
        wr_f32(act, 0x1dd8U, (turn_f != 0U) ? (d / static_cast<float>(turn_f)) : 0.0f);
        wr_u16(act, 0x1dcU, static_cast<uint16_t>(turn_f));
      }
      if (act[0x1e0e] != 0U) {
        CL_Actor_SetState(act, 2U);
        return;
      }
      CL_Player_ApplyVelThunk(act);
      return;
    }
    default: {
      CL_Player_ApplyVelThunk(act);
      if (act[0x716] != 0U) {
        CL_Actor_SetState(act, 0U);
      }
      return;
    }
  }
}

// ---------------------------------------------------------------------------
// 55. 0x00468730 (bounds 0x00468730..0x0046892c)
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Enemy_VA_00468730(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  uint8_t* tgt = static_cast<uint8_t*>(CL_Handle_Resolve(rd_u32(act, 0x284U)));
  const float yaw = rd_f32(act, 0x744U);
  wr_f32(act, 0x1dd0U, yaw);
  wr_f32(act, 0x1dd4U, yaw);
  if (tgt != nullptr && CL_Camera_AreActorsOutsideRadii(act, tgt) != 0U) {
    float diff[4]{};
    CL_Vec4_SubProxy(diff, reinterpret_cast<const float*>(act + 0x750U),
                     reinterpret_cast<const float*>(tgt + 0x750U));
    diff[1] = 0.0f;
    static constexpr float kPi = 3.1415927410125732f;  // 0x0059144c
    float ang = CL_Vec3_Atan2XZ(diff);
    if (ang < -kPi) ang = -kPi;
    else if (ang > kPi) ang = kPi;
    const float d = wrap_angle_pi(ang - yaw);
    if (CL_Math_Fabs(d) < 0.5235999822616577f) {  // 0x005942ac
      wr_f32(act, 0x744U, ang);
      wr_f32(act, 0x1dd4U, ang);
    }
  }
  switch (act[0x1da]) {
    case 0U: {
      act[0x1df6] = 1U;
      if (rd_i16(act, 0x6a8U) >= rd_i16(act, 0x1dcU)) {
        act[0x1da] = 1U;
      }
      return;
    }
    case 1U: {
      if (CL_Player_CheckFootGround(act) != 0U) {
        act[0x1df6] = 0U;
        wr_u32(act, 0x754U, rd_u32(act, 0x240U));
        act[0x1da] = 2U;
      }
      if (rd_i16(act, 0x6a8U) >= rd_i16(act, 0x1deU)) {
        if (CL_Player_CheckFall(act) != 0U) return;
      }
      if (act[0x716] != 0U) {
        act[0x1da] = 2U;
      }
      return;
    }
    case 2U: {
      if (CL_Player_CheckFall(act) != 0U) return;
      wr_u32(act, 0x754U, rd_u32(act, 0x240U));
      if (act[0x716] != 0U) {
        act[0x1e0f] = 0x1eU;
        CL_Actor_SetState(act, 0U);
      }
      return;
    }
    default:
      return;
  }
}

// ---------------------------------------------------------------------------
// 56. 0x0046eee0 (bounds 0x0046eee0..0x0046efd8)
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Enemy_VA_0046eee0(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  if (CL_Player_CheckFall(act) != 0U) return;
  CL_Sound_TickIdleSeTimer(act);
  if (CL_Unk0046eb60(act) != 0U) {
    act[0x1dfb] = 0U;
    CL_Actor_SetState(act, 0x11U);
    return;
  }
  const uint8_t* p0 = sp_player0_u8(0U);
  if (CL_Unk0047e290(act, p0) > 16.0f) {  // 0x0059147c
    float diff[4]{};
    CL_Vec4_SubProxy(diff, reinterpret_cast<const float*>(sp_player0_u8(0x750U)),
                     reinterpret_cast<const float*>(act + 0x750U));
    diff[1] = 0.0f;
    static constexpr float kAccel = 3.0e-5f;  // 0x37fba882
    CL_Vec3_ScaleKeepW(reinterpret_cast<float*>(act + 0x204U), diff, kAccel);
    CL_Vec4_AddProxy(reinterpret_cast<float*>(act + 0x1f4U),
                     reinterpret_cast<const float*>(act + 0x1f4U),
                     reinterpret_cast<const float*>(act + 0x204U));
    CL_Vec3_ClampXZ(reinterpret_cast<float*>(act + 0x1f4U),
                    reinterpret_cast<const float*>(act + 0x1f4U), -0.3f, 0.3f);
    CL_Vec4_AddProxy(reinterpret_cast<float*>(act + 0x750U),
                     reinterpret_cast<const float*>(act + 0x750U),
                     reinterpret_cast<const float*>(act + 0x1f4U));
    return;
  }
  if (CL_Unk0046ea20(act) != 0U) {
    act[0x1df9] = 6U;
    CL_Actor_SetState(act, 0x10U);
  } else {
    CL_Actor_SetState(act, 0U);
  }
}

// ---------------------------------------------------------------------------
// 57. 0x0046cc20 (bounds 0x0046cc20..0x0046ce75)
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Enemy_VA_0046cc20(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  switch (act[0x1d9]) {
    case 0U: {
      const float d = wrap_angle_pi(rd_f32(act, 0x1e60U) - rd_f32(act, 0x744U));
      const float abs_d = CL_Math_Fabs(d);
      const uint16_t neg = (d <= 0.0f) ? 1U : 0U;
      wr_u16(act, 0x1e0U, neg);
      static constexpr float kTwoThirdsPi = 2.094395160675049f;  // 0x00592f28
      if (abs_d <= kTwoThirdsPi) {
        CL_Cpc_SetMotionClipBlend(act, neg ? 0x1eU : 0x20U, 0x14U);
      } else {
        CL_Cpc_SetMotionClipBlend(act, neg ? 0x20eU : 0x210U, 0x14U);
      }
      if (abs_d < kTwoThirdsPi) {
        act[0x1d9] = 1U;
        const int32_t denom = static_cast<int32_t>(rd_u16(act, 0x6a6U)) - 1;
        wr_f32(act, 0x1dd8U, (denom != 0) ? (abs_d / static_cast<float>(denom)) : 0.0f);
      } else {
        act[0x1d9] = 2U;
        wr_f32(act, 0x1dd8U, abs_d * 0.02777777798473835f);  // 0x005942d4
      }
      return;
    }
    case 1U: {
      if (CL_Player_CheckFall(act) != 0U) return;
      const float step = (rd_u16(act, 0x1e0U) != 0U) ? -rd_f32(act, 0x1dd8U) : rd_f32(act, 0x1dd8U);
      const float ny = wrap_angle_pi(rd_f32(act, 0x744U) + step);
      wr_f32(act, 0x744U, ny);
      wr_f32(act, 0x1dd4U, ny);
      if (act[0x716] != 0U) {
        act[0x1d9] = 3U;
      }
      return;
    }
    case 2U: {
      if (rd_i16(act, 0x6a8U) >= 0x1c && CL_Player_CheckFall(act) != 0U) return;
      if (rd_i16(act, 0x6a8U) < 0x24) {
        const float ny = wrap_angle_pi(rd_f32(act, 0x744U) - rd_f32(act, 0x1dd8U));
        wr_f32(act, 0x744U, ny);
      }
      wr_u32(act, 0x1dd4U, rd_u32(act, 0x744U));
      if (act[0x716] != 0U) {
        act[0x1d9] = 3U;
      }
      return;
    }
    default: {
      CL_Actor_SetState(act, 0U);
      return;
    }
  }
}

// ---------------------------------------------------------------------------
// 58. 0x00471a30 (bounds 0x00471a30..0x00471bb3)
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Enemy_VA_00471a30(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  switch (act[0x1d9]) {
    case 0U: {
      const float d = wrap_angle_pi(rd_f32(act, 0x1e60U) - rd_f32(act, 0x744U));
      const float abs_d = CL_Math_Fabs(d);
      const uint16_t neg = (d <= 0.0f) ? 1U : 0U;
      wr_u16(act, 0x1e0U, neg);
      CL_Cpc_SetMotionClipBlend(act, neg ? 0x1eU : 0x20U, 0x14U);
      act[0x1d9] = 1U;
      const int32_t denom = static_cast<int32_t>(rd_u16(act, 0x6a6U)) - 1;
      wr_f32(act, 0x1dd8U, (denom != 0) ? (abs_d / static_cast<float>(denom)) : 0.0f);
      return;
    }
    case 1U: {
      if (CL_Player_CheckFall(act) != 0U) return;
      const float step = (rd_u16(act, 0x1e0U) != 0U) ? -rd_f32(act, 0x1dd8U) : rd_f32(act, 0x1dd8U);
      const float ny = wrap_angle_pi(rd_f32(act, 0x744U) + step);
      wr_f32(act, 0x744U, ny);
      wr_f32(act, 0x1dd4U, ny);
      if (act[0x716] != 0U) {
        act[0x1d9] = 2U;
      }
      return;
    }
    default: {
      CL_Actor_SetState(act, 0U);
      return;
    }
  }
}

// ---------------------------------------------------------------------------
// 59. 0x0044b7b0 (bounds 0x0044b7b0..0x0044b986)
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Enemy_VA_0044b7b0(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  if (CL_Player_CheckFall(act) != 0U) return;
  switch (act[0x1d9]) {
    case 0U: {
      wr_f32(act, 0x1dd8U, 0.0f);
      wr_u32(act, 0x1e9cU, rd_u32(act, 0x1e60U));
      act[0x1d9] = 1U;
      // fallthrough into case 1 (0x0044b7fc)
    }
    case 1U: {
      const float target = rd_f32(act, 0x1e9cU);
      const float d = wrap_angle_pi(target - rd_f32(act, 0x744U));
      const float abs_d = CL_Math_Fabs(d);
      if (abs_d < 0.07999999821186066f) {  // 0x00591b24
        wr_f32(act, 0x744U, target);
        wr_f32(act, 0x1dd4U, target);
        wr_f32(act, 0x1dd8U, 0.0f);
        CL_Actor_SetState(act, 0U);
        return;
      }
      if (abs_d >= 0.7853981852531433f) {  // 0x00591b18 (pi/4)
        wr_u32(act, 0x1dd8U, 0x3ca0d97cU);
      } else {
        wr_f32(act, 0x1dd8U, abs_d * 0.02500000037252903f);  // 0x005917ac
      }
      const uint16_t neg = (d <= 0.0f) ? 1U : 0U;
      wr_u16(act, 0x1e0U, neg);
      CL_Cpc_SetMotionClip(act, neg ? 0x1eU : 0x20U);
      act[0x1d9] = 2U;
      // fallthrough into case 2 (0x0044b8e5)
    }
    case 2U: {
      const float step = (rd_u16(act, 0x1e0U) != 0U) ? -rd_f32(act, 0x1dd8U) : rd_f32(act, 0x1dd8U);
      const float ny = wrap_angle_pi(rd_f32(act, 0x744U) + step);
      wr_f32(act, 0x744U, ny);
      wr_f32(act, 0x1dd4U, ny);
      if (act[0x716] != 0U) {
        act[0x1d9] = 1U;
      }
      return;
    }
    default:
      return;
  }
}

// ---------------------------------------------------------------------------
// 60. 0x0046b450 (bounds 0x0046b450..0x0046b9e1)
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Enemy_VA_0046b450(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  uint8_t* wk = act + 0x1e88U;
  static constexpr float kPi     = 3.1415927410125732f;  // 0x0059144c
  static constexpr float kHalfPi = 1.5707963705062866f;  // 0x00591704
  static constexpr float kFourPi = 12.566370964050293f;  // 0x41490fdb

  switch (act[0x1da]) {
    case 0U: {
      CL_Player_ZeroVel(act);
      CL_Cpc_SetMotionClipBlend(act, 0x204U, 0x14U);
      std::memcpy(wk, act + 0x750U, 16U);
      wr_u32(wk, 0x10U, 0x3ca3d70aU);  // 0.02f
      wr_f32(wk, 0x18U, kPi);
      act[0x18e] = 0U;
      wr_u32(act, 0x1dd4U, rd_u32(act, 0x744U));
      act[0x1da] = 1U;
      CL_Sound_PlayActorCatSe(5U, 0, reinterpret_cast<const float*>(act + 0x750U), act);
      // fallthrough into case 1 (0x0046b4e4)
    }
    case 1U: {
      const float rx = wrap_angle_pi(rd_f32(act, 0x740U) + rd_f32(wk, 0x10U) * 0.2f);
      wr_f32(act, 0x740U, rx);
      if (act[0x716] == 0U) return;
      act[0x1df6] = 1U;
      CL_Cpc_SetMotionClip(act, 0x206U);
      wr_f32(act, 0x754U, rd_f32(act, 0x754U) - 6.0f);  // 0x005919c8
      act[0x1e10] = static_cast<uint8_t>(act[0x1e10] | 0x80U);
      act[0x1da] = 2U;
      const float* pos = reinterpret_cast<const float*>(act + 0x750U);
      CL_Sound_PlayActorCatSe(2U, 0, pos, act);
      CL_Sound_PlayActorCatSe(2U, 1, pos, act);
      CL_Sound_PlayActorCatSe(0x1fU, 3, pos, act);
      const uint32_t dh = CL_Enemy_GetPhaseDesc005c9888();
      if (dh != 0U) {
        const uint8_t* d = cl_ptr32_decode<const uint8_t>(dh);
        wr_u32(act, 0x1dc8U, dh);
        wr_u32(act, 0x1e28U, cl_ptr32_encode(d + 0x70U));
      }
      // fallthrough into case 2 (0x0046b5b4)
    }
    case 2U: {
      act[0x1e10] = static_cast<uint8_t>(act[0x1e10] | 0x80U);
      wr_f32(act, 0x740U, wrap_angle_pi(rd_f32(act, 0x740U) + rd_f32(wk, 0x10U)));
      const float spd = rd_f32(wk, 0x10U) + 0.019999999552965164f;  // 0x00591598
      wr_f32(wk, 0x10U, spd);
      const float rem = rd_f32(wk, 0x18U) - spd;
      wr_f32(wk, 0x18U, rem);
      if (rem < 0.0f) {
        wr_f32(wk, 0x18U, kFourPi);
        CL_Sound_PlayActorCatSe(0x1fU, 1, reinterpret_cast<const float*>(act + 0x750U), act);
      }
      if (spd < kHalfPi) return;
      wr_f32(wk, 0x10U, kHalfPi);
      wr_u16(act, 0x1dcU, 0x0aU);
      act[0x1da] = 3U;
      wr_f32(wk, 0x14U, CL_Math_Fabs(rd_f32(act, 0x240U) - rd_f32(act, 0x754U)));
      return;
    }
    case 3U: {
      act[0x1e10] = static_cast<uint8_t>(act[0x1e10] | 0x80U);
      wr_f32(act, 0x740U, wrap_angle_pi(rd_f32(act, 0x740U) + rd_f32(wk, 0x10U)));
      const float rem = rd_f32(wk, 0x18U) - rd_f32(wk, 0x10U);
      wr_f32(wk, 0x18U, rem);
      if (rem < 0.0f) {
        wr_f32(wk, 0x18U, kFourPi);
        CL_Sound_PlayActorCatSe(0x1fU, 1, reinterpret_cast<const float*>(act + 0x750U), act);
      }
      const int16_t tmr = static_cast<int16_t>(rd_i16(act, 0x1dcU) - 1);
      wr_u16(act, 0x1dcU, static_cast<uint16_t>(tmr));
      if (tmr > 0) return;
      wr_f32(act, 0x200U, 3.0f);  // 0x40400000
      wr_f32(act, 0x210U, 0.0f);
      wr_u16(act, 0x1dcU, 0xb4U);
      act[0x1da] = 4U;
      const float* pos = reinterpret_cast<const float*>(act + 0x750U);
      CL_Sound_PlayActorCatSe(2U, 1, pos, act);
      CL_Sound_PlayActorCatSe(5U, 0, pos, act);
      CL_Sound_PlayActorCatSe(0x1fU, 2, pos, act);
      // fallthrough into case 4 (0x0046b764)
    }
    case 4U: {
      act[0x1e10] = static_cast<uint8_t>(act[0x1e10] | 0x80U);
      wr_f32(act, 0x740U, wrap_angle_pi(rd_f32(act, 0x740U) + rd_f32(wk, 0x10U)));
      const float rem = rd_f32(wk, 0x18U) - rd_f32(wk, 0x10U);
      wr_f32(wk, 0x18U, rem);
      if (rem < 0.0f) {
        wr_f32(wk, 0x18U, kFourPi);
        CL_Sound_PlayActorCatSe(0x1fU, 1, reinterpret_cast<const float*>(act + 0x750U), act);
      }
      CL_Player_ApplyVelThunk(act);
      const uint64_t fl = CL_Stage_EvalFloor(reinterpret_cast<float*>(act + 0x234U),
                                             reinterpret_cast<const float*>(act + 0x750U));
      wr_u32(act, 0x1de8U, static_cast<uint32_t>(fl & 0xffffffffULL));
      wr_u32(act, 0x1decU, static_cast<uint32_t>(fl >> 32U));
      (void)CL_Vec3_SetLen(reinterpret_cast<float*>(act + 0x234U),
                           reinterpret_cast<const float*>(act + 0x234U), 1.0f);
      wr_f32(act, 0x754U, rd_f32(act, 0x240U) - rd_f32(wk, 0x14U));
      float dpos[4]{};
      CL_Vec4_SubProxy(dpos, reinterpret_cast<const float*>(wk),
                       reinterpret_cast<const float*>(act + 0x750U));
      dpos[1] = 0.0f;
      bool stop = (act[0x18e] != 0U) ||
                  (CL_Vec3_LengthProxy(dpos) > 64.0f) ||  // 0x005915a4
                  (rd_u16(act, 0x1e02U) >= 0x0aU);
      if (!stop) {
        const int16_t tmr = static_cast<int16_t>(rd_i16(act, 0x1dcU) - 1);
        wr_u16(act, 0x1dcU, static_cast<uint16_t>(tmr));
        if (tmr > 0) return;
      }
      set_actor_desc_005c9938_or_005c9a98(act);
      wr_f32(act, 0x740U, 0.0f);
      CL_Cpc_SetMotionClip(act, 0x208U);
      wr_f32(act, 0x210U, 0.0f);
      act[0x1da] = 5U;
      const float half_f = static_cast<float>(static_cast<int32_t>(rd_u16(act, 0x6a6U)) - 4) * 0.5f;
      if (half_f != 0.0f) {
        wr_f32(act, 0x200U, -(32.0f / (half_f + half_f)));
        const float grav = 20.0f / ((half_f + 1.0f) * half_f);
        wr_f32(act, 0x208U, grav);
        wr_f32(act, 0x1f8U, -(grav * half_f));
      }
      return;
    }
    case 5U: {
      CL_Player_ApplyVelThunk(act);
      if (rd_f32(act, 0x1f8U) < 0.0f) return;
      act[0x1da] = 6U;
      return;
    }
    case 6U: {
      CL_Player_ApplyVelThunk(act);
      if (CL_Player_CheckFootGround(act) == 0U) return;
      wr_u32(act, 0x754U, rd_u32(act, 0x240U));
      act[0x1df6] = 0U;
      CL_Cpc_SetMotionClipBlend(act, 0x18U, 0x14U);
      wr_f32(act, 0x1f8U, 0.0f);
      wr_f32(act, 0x208U, 0.0f);
      wr_u32(act, 0x210U, 0x3cf5c28fU);  // 0.03f
      act[0x1da] = 7U;
      // fallthrough into case 7 (0x0046b9a8)
    }
    case 7U: {
      CL_Player_ApplyVelThunk(act);
      if (CL_Player_CheckFall(act) != 0U) return;
      if (act[0x716] != 0U) {
        CL_Actor_SetState(act, 0U);
      }
      return;
    }
    default: {
      if (act[0x716] != 0U) {
        CL_Actor_SetState(act, 0U);
      }
      return;
    }
  }
}

// ---------------------------------------------------------------------------
// 61. 0x0046bfc0 (bounds 0x0046bfc0..0x0046c15d)
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Enemy_VA_0046bfc0(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  switch (act[0x1da]) {
    case 0U: {
      CL_Player_ZeroVel(act);
      act[0x1df6] = 1U;
      act[0x1da] = 1U;
      CL_Cpc_SetMotionClipBlend(act, 0x202U, 0x14U);
      return;
    }
    case 1U: {
      if (rd_i16(act, 0x6a8U) >= 0x29) {
        act[0x1da] = 2U;
      }
      return;
    }
    case 2U: {
      if (CL_Player_CheckFootGround(act) != 0U) {
        act[0x1df6] = 0U;
        wr_u32(act, 0x754U, rd_u32(act, 0x240U));
        act[0x1da] = 4U;
        return;
      }
      if (rd_i16(act, 0x6a8U) < 0x2d) return;
      static constexpr float kKbScale = 1.000499963760376f;  // 0x00593048
      wr_f32(act, 0x1f8U, 0.0f);
      wr_u32(act, 0x208U, 0x3ecccccdU);  // 0.4f
      wr_f32(act, 0x1f4U, rd_f32(act, 0x1e4U) * kKbScale);
      wr_f32(act, 0x1fcU, rd_f32(act, 0x1ecU) * kKbScale);
      wr_u32(act, 0x210U, 0U);
      wr_u32(act, 0x20cU, 0U);
      wr_u32(act, 0x204U, 0U);
      wr_u32(act, 0x200U, 0U);
      CL_Cpc_DisableLayer(act + 0x2e4U, 0U);
      CL_Cpc_DisableLayer(act + 0x2e4U, 1U);
      CL_Player_ApplyVelThunk(act);
      act[0x1da] = 3U;
      return;
    }
    case 3U: {
      if (CL_Player_CheckFootGround(act) != 0U) {
        CL_Cpc_EnableLayer(act + 0x2e4U, 0U);
        CL_Cpc_EnableLayer(act + 0x2e4U, 1U);
        wr_u32(act, 0x754U, rd_u32(act, 0x240U));
        act[0x1df6] = 0U;
        act[0x1da] = 4U;
        return;
      }
      CL_Player_ApplyVelThunk(act);
      return;
    }
    case 4U: {
      if (CL_Player_CheckFall(act) != 0U) return;
      wr_u32(act, 0x754U, rd_u32(act, 0x240U));
      if (act[0x716] != 0U) {
        act[0x1da] = 5U;
      }
      return;
    }
    default: {
      CL_Actor_SetState(act, 0U);
      return;
    }
  }
}

// ---------------------------------------------------------------------------
// 0x0044f2a0 (bounds 0x0044f2a0..0x0044f2e6)
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Enemy_VA_0044f2a0(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  wr_u16(act, 0x1e08U, 0xffffU);                                                         // 0x0044f2aa
  act[0x1df6] = 1U;                                                                      // 0x0044f2b3
  uint8_t* ms = reinterpret_cast<uint8_t*>(
      CL_GLOBAL_PTR(uint32_t, g_MenuSlotData, 0x00ad2a38));
  CL_Actor_ResetMotionFields(ms + (0x00ad2e58U - 0x00ad2a38U));                          // 0x0044f2ba
  const uint32_t clear_fn =
      cl_ptr32_encode(reinterpret_cast<const void*>(&CL_WaveSpawner_ClearForceKill));    // 0x0044f2c5
  uint8_t* sub0 = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x1e88U));                        // 0x0044f2bf
  wr_u32(sub0, 0xa0U, clear_fn);                                                         // 0x0044f2cb
  uint8_t* sub1 = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x1e8cU));                        // 0x0044f2d1
  wr_u32(sub1, 0xa0U, clear_fn);                                                         // 0x0044f2d7
  CL_Player_ZeroVel(act);                                                                // 0x0044f2dd
}

// ===========================================================================
// R6-A2: Main ticks 0x0046f560, 0x00472110, 0x004753a0
// ===========================================================================

extern "C" void CL_CDECL CL_Enemy_TickMain(uint8_t* act);                                // 0x004779b0
extern "C" void CL_CDECL CL_Enemy_TickCore_004779e0(uint8_t* act);                       // 0x004779e0
extern "C" void CL_CDECL CL_Enemy_SetPhase00471c80(uint8_t* param_1, int16_t param_2);   // 0x00471c80
extern "C" void CL_CDECL CL_TempMat_Load(const void* src);                               // 0x004fcd50
extern "C" void CL_CDECL CL_TempMat_TransformVec3Mat(float* out4, const float* in3);     // 0x004fd0a0

// 0x00594438..0x00594477 (16 dwords = 2 spheres)
static const uint32_t kSpheres_00594438[16] = {
  0x41200000U, 0xc2000000U, 0x00000000U, 0x47c34f80U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
  0x41000000U, 0xc1c00000U, 0x41200000U, 0x47c34f80U, 0xc0a00000U, 0x00000000U, 0x00000000U, 0x00000009U,
};

// 0x0046f560 (bounds 0x0046f560..0x0046f59e, slot 0x45 main tick)
extern "C" void CL_CDECL CL_Enemy_VA_0046f560(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  const uint8_t d8 = act[0x1d8];
  if (d8 > 1U) return;                                                   // 0x0046f571..0x0046f579
  if (d8 == 0U) {
    act[0x1df6] = 1U;                                                    // 0x0046f57c
    act[0x188]  = 0U;                                                    // 0x0046f583
    act[0x194]  = 0U;                                                    // 0x0046f58a
    act[0x1d8]  = static_cast<uint8_t>(act[0x1d8] + 1U);                 // 0x0046f591
  }
  CL_Enemy_TickCore_004779e0(act);                                       // 0x0046f598
}

// 0x00472110 (bounds 0x00472110..0x004721f8, slots 0x50..0x52 main tick)
extern "C" void CL_CDECL CL_Enemy_VA_00472110(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  if (act[0x1d8] == 0U) {                                                // 0x0047211e
    CL_Enemy_SetPhase00471c80(act, 1);                                   // 0x0047212b
    if ((act[0x2bd] & 1U) != 0U) {                                       // 0x00472135..0x00472147
      CL_Enemy_SetPhase00471c80(act, 0);                                 // 0x0047214c
    }
    if (act[0x1df7] != 0x10U) {                                          // 0x00472154
      CL_Actor_SetState(act, 0U);                                        // 0x00472160
    }
    if (rd_u16(act, 0x2d2U) != 0U) {                                     // 0x00472168
      std::memcpy(act + 0x1e88U, kSpheres_00594438, sizeof(kSpheres_00594438)); // 0x00472172..0x0047217e
      act[0x1e21] = 2U;                                                  // 0x00472180
      wr_u32(act, 0x1e28U, cl_ptr32_encode(act + 0x1e88U));              // 0x00472187
    }
    act[0x1d8] = static_cast<uint8_t>(act[0x1d8] + 1U);                  // 0x0047218d
  }
  CL_Enemy_TickCore_004779e0(act);                                       // 0x00472194
  if (rd_u16(act, 0x2d2U) != 0U) {                                       // 0x0047219c
    uint8_t* sph_base = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x1e28U));  // 0x004721a6
    const uint32_t cnt = act[0x1e21];                                    // 0x004721ae
    const float* pos = reinterpret_cast<const float*>(act + 0x750U);     // 0x004721da
    for (uint32_t i = 0U; i < cnt; ++i) {                                // 0x004721be..0x004721f2
      const uint32_t bone_idx = kSpheres_00594438[i * 8U + 7U];
      const uint8_t* bone = cl_ptr32_decode<const uint8_t>(rd_u32(act, 0x2e4U + bone_idx * 4U));
      CL_TempMat_Load(bone + 0xc0U);                                     // 0x004721ce
      float* dst = reinterpret_cast<float*>(sph_base + 0x10U + i * 0x20U);
      CL_TempMat_TransformVec3Mat(dst, reinterpret_cast<const float*>(&kSpheres_00594438[i * 8U + 4U])); // 0x004721d5
      CL_Vec4_SubProxy(dst, dst, pos);                                   // 0x004721e3
    }
  }
}

// 0x004753a0 (bounds 0x004753a0..0x004753f0, slots 0x6e..0x6f main tick)
extern "C" void CL_CDECL CL_Enemy_VA_004753a0(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  const int16_t v = rd_i16(act, 0x2d4U);                                 // 0x004753a6
  if (v > 0) {                                                           // 0x004753b0: jle
    wr_u16(act, 0x2d4U, 0U);                                             // 0x004753b5
    wr_u16(act, 0x2d6U, static_cast<uint16_t>(static_cast<int16_t>(v * 60))); // 0x004753b2..0x004753c2
  }
  int16_t t = rd_i16(act, 0x2d6U);                                       // 0x004753c9
  if (t > 0) {                                                           // 0x004753d3: jle
    t = static_cast<int16_t>(t - 1);                                     // 0x004753d5
    wr_u16(act, 0x2d6U, static_cast<uint16_t>(t));                       // 0x004753d9
    if (t == 0) {                                                        // 0x004753e0
      wr_u16(act, 0x1a4U, 0U);                                           // 0x004753e2
    }
  }
  CL_Enemy_TickMain(act);                                                // 0x004753ea
}
