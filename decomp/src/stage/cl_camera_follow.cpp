#include "cl_types.h"
#include "cl_globals.h"

#include <math.h>
#include <stdint.h>
#include <string.h>
#ifdef __vita__
#include <psp2/kernel/clib.h>
#endif

namespace cl_decomp {

extern "C" void*    CL_CDECL CL_Handle_Resolve(uint32_t handle);                                    // 0x004eb000
extern "C" void     CL_CDECL CL_WrapAnglePi(float* angle_ptr);                                      // 0x004eb580
extern "C" float    CL_CDECL CL_Vec3_Dist(const float* a, const float* b);                          // 0x004ebd50
extern "C" void     CL_CDECL CL_Mat4_Identity(float* m);                                            // 0x00543ce0
extern "C" float    CL_CDECL CL_Vec3_DotRaw(const float* a, const float* b);                        // 0x00543f50
extern "C" void     CL_CDECL CL_Vec4_Copy(void* dst, const void* src);                              // 0x005440c0
extern "C" void     CL_CDECL CL_Vec4_Add(float* out, const float* a, const float* b);               // 0x005440e0
extern "C" void     CL_CDECL CL_Vec4_Sub(float* out, const float* a, const float* b);               // 0x00544140
extern "C" void     CL_CDECL CL_Vec3_TransformCoordMatFirst(float* out, const float* m, const float* v); // 0x005441a0
extern "C" void     CL_CDECL CL_Fx_Vec3TransformCoordMat(float* out, const float* m, const float* v); // 0x004eb300
extern "C" float    CL_CDECL CL_Vec3_Length(const float* v);                                        // 0x00544310
extern "C" void     CL_CDECL CL_Vec4_Scale(float* out, const float* v, float scale);                // 0x00544380
extern "C" void     CL_CDECL CL_Color_LerpRgba(float* out, const float* c0, const float* c1, float t); // 0x004f6c60
extern "C" void     CL_CDECL CL_Camera_BuildWorldFromEyeAt(void* cam_sub);                          // 0x004fb130
extern "C" int32_t  CL_CDECL CL_Stage_CheckWall(float* out_pos, const float* pos_orig, const float* pos_target, const float* wall_params); // 0x00503fb0
extern "C" uint64_t CL_CDECL CL_Stage_EvalFloor(float* floor_out, const float* pos);                // 0x00505570
extern "C" void     CL_CDECL CL_TempMat_Load(const void* m);                                        // 0x004fcd50
extern "C" void     CL_CDECL CL_TempMat_MulRotY(float angle);                                       // 0x004fcf20
extern "C" void     CL_CDECL CL_TempMat_MulRotX(float angle);                                       // 0x004fced0
extern "C" void     CL_CDECL CL_TempMat_MulRotZ(float angle);                                       // 0x004fcf70
extern "C" void     CL_CDECL CL_TempMat_Store(void* out);                                           // 0x004fcd90

namespace {

// helper: global byte accessor in g_MenuSlotData
inline uint8_t* menu_slot_u8(uint32_t va) {
  return reinterpret_cast<uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_MenuSlotData, 0x00ad2a38)) +
         (va - 0x00ad2a38U);
}

// helper: decode camera controller pointer
inline uint8_t* cam_ctrl_ptr(void) {
  return cl_ptr32_decode<uint8_t>(CL_GLOBAL_VAR(uint32_t, g_CameraCtrlPtr, 0x005d63a8));
}
struct CamWallParams {
  float push[4];
  uint16_t mask;
  uint16_t pad[7];
};
static const CamWallParams kCamWallParams = { { 0.0f, 0.0f, 0.0f, -3.0f }, 8U, {} };

// helper: camera work buffer accessor
inline uint8_t* cam_work_u8(void) {
  return reinterpret_cast<uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_CameraWorkBuf, 0x00a5e7f8));
}

// helper: decode relocated CPC ptr32 field
inline uint8_t* cpc_reloc_read(const uint8_t* field_ptr) {
  uint32_t raw = 0U;
  memcpy(&raw, field_ptr, 4U);
  return cl_ptr32_decode<uint8_t>(raw);
}

// helper: unaligned uint32 read
inline uint32_t rd_u32(const void* p, size_t off) {
  uint32_t v = 0U;
  memcpy(&v, static_cast<const uint8_t*>(p) + off, 4U);
  return v;
}
// helper: unaligned int32 read
inline int32_t rd_i32(const void* p, size_t off) {
  int32_t v = 0;
  memcpy(&v, static_cast<const uint8_t*>(p) + off, 4U);
  return v;
}
// helper: unaligned uint16 read
inline uint16_t rd_u16(const void* p, size_t off) {
  uint16_t v = 0U;
  memcpy(&v, static_cast<const uint8_t*>(p) + off, 2U);
  return v;
}
// helper: unaligned int16 read
inline int16_t rd_i16(const void* p, size_t off) {
  int16_t v = 0;
  memcpy(&v, static_cast<const uint8_t*>(p) + off, 2U);
  return v;
}
// helper: unaligned float read
inline float rd_f32(const void* p, size_t off) {
  float v = 0.0f;
  memcpy(&v, static_cast<const uint8_t*>(p) + off, 4U);
  return v;
}

// helper: unaligned uint32 write
inline void wr_u32(void* p, size_t off, uint32_t v) {
  memcpy(static_cast<uint8_t*>(p) + off, &v, 4U);
}
// helper: unaligned int32 write
inline void wr_i32(void* p, size_t off, int32_t v) {
  memcpy(static_cast<uint8_t*>(p) + off, &v, 4U);
}
// helper: unaligned uint16 write
inline void wr_u16(void* p, size_t off, uint16_t v) {
  memcpy(static_cast<uint8_t*>(p) + off, &v, 2U);
}
// helper: unaligned int16 write
inline void wr_i16(void* p, size_t off, int16_t v) {
  memcpy(static_cast<uint8_t*>(p) + off, &v, 2U);
}
// helper: unaligned float write
inline void wr_f32(void* p, size_t off, float v) {
  memcpy(static_cast<uint8_t*>(p) + off, &v, 4U);
}
// helper: float pointer offset cast
inline float* f32_p(void* p, size_t off) {
  return reinterpret_cast<float*>(static_cast<uint8_t*>(p) + off);
}
// helper: const float pointer offset cast
inline const float* cf32_p(const void* p, size_t off) {
  return reinterpret_cast<const float*>(static_cast<const uint8_t*>(p) + off);
}

// Stage fixed-camera trigger zone entry (0x44 bytes, .rdata 0x00597720/0x005977a8).
struct StageCamZone {
  float v0[4];
  float v1[4];
  float cam_eye[4];
  float param;
  float radius;
  uint32_t blend_flag;
  uint32_t pad;
};

static const StageCamZone kStage1CamZones[2] = {
  {
    { -96.0f, -154.0f, -500.0f, 0.0f },
    { -96.0f, -154.0f, -490.0f, 0.0f },
    {   0.0f, 3.14159274f, 0.0f, 0.0f },
    2.8025969e-45f, 40.0f, 1U, 0U
  },
  {
    {   0.0f, -170.0f, -145.0f, 0.0f },
    {   0.0f, -165.0f, -190.0f, 0.0f },
    {   0.0f, 3.14159274f, 0.0f, 0.0f },
    2.8025969e-45f, 40.0f, 1U, 0U
  }
};

static const StageCamZone kStage2CamZones[2] = {
  {
    { -12.0f, -122.0f, 540.0f, 0.0f },
    { -12.0f, -122.0f, 640.0f, 0.0f },
    {   0.0f, 3.14159274f, 0.0f, 0.0f },
    2.8025969e-45f, 40.0f, 1U, 0U
  },
  {
    {   0.0f,  -26.0f,  -3.0f, 0.0f },
    {   0.0f,  -30.0f,   3.0f, 0.0f },
    {   0.0f, 3.14159274f, 0.0f, 0.0f },
    2.8025969e-45f, 40.0f, 1U, 0U
  }
};

// helper: stage camera trigger zone table lookup
inline void stage_cam_zones_for(uint8_t stage_id, const StageCamZone** out_ptr, int32_t* out_cnt) {
  if (stage_id == 1U) {
    *out_ptr = kStage1CamZones;
    *out_cnt = 2;
  } else if (stage_id == 2U) {
    *out_ptr = kStage2CamZones;
    *out_cnt = 2;
  } else {
    *out_ptr = nullptr;
    *out_cnt = 0;
  }
}

// helper: ALG camera preset table helper (alg+0x24 -> pair of floats {dist, pitch_deg})
inline void alg_cam_preset_get(int32_t idx, float* out_dist, float* out_pitch_rad) {
  float dist = 32.0f;
  float pitch_deg = 12.0f;
  const uint32_t alg_h = *reinterpret_cast<const uint32_t*>(menu_slot_u8(0x00ad62b8U));
  const uint8_t* alg = alg_h ? cl_ptr32_decode<uint8_t>(alg_h) : nullptr;
  if (alg) {
    const uint8_t* tbl = cpc_reloc_read(alg + 0x24);
    if (tbl) {
      dist = rd_f32(tbl, static_cast<size_t>(idx) * 8U);
      pitch_deg = rd_f32(tbl, static_cast<size_t>(idx) * 8U + 4U);
    }
  }
  if (out_dist) *out_dist = dist;
  if (out_pitch_rad) *out_pitch_rad = pitch_deg * 6.2831855f * 0.0027777778f;
}

} // namespace

// 0x004eb280 FUN_004eb280 (CL_TempMat_ApplyEuler)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL temp_mat_apply_euler(float* out_m, const float* base_m, const float* rot_xyz) {
  CL_TempMat_Load(base_m);
  CL_TempMat_MulRotX(rot_xyz[0]);
  CL_TempMat_MulRotY(rot_xyz[1]);
  CL_TempMat_MulRotZ(rot_xyz[2]);
  CL_TempMat_Store(out_m);
}

// 0x004ebf20 FUN_004ebf20 (CL_ClampFloatRange)
// @verified: emu_ab
// @vita: yes
extern "C" float CL_CDECL CL_ClampFloatRange(float lo, float hi, float val) {
  float v = val;
  if (v > hi) v = hi;
  if (v < lo) return lo;
  return v;
}

// 0x004ebf50 FUN_004ebf50 (CL_FloatMin)
// @verified: emu_ab
// @vita: yes
extern "C" float CL_CDECL CL_FloatMin(float a, float b) {
  return (b <= a) ? b : a;
}

// 0x004ebf70 FUN_004ebf70 (CL_FloatMax)
// @verified: emu_ab
// @vita: yes
extern "C" float CL_CDECL CL_FloatMax(float a, float b) {
  return (b < a) ? a : b;
}

// 0x004eb1b0 FUN_004eb1b0 (CL_Vec3_Dist3D)
// @verified: emu_ab
// @vita: yes
extern "C" float CL_CDECL CL_Vec3_Dist3D(const float* a, const float* b) {
  float diff[4] = {};
  CL_Vec4_Sub(diff, a, b);
  return CL_Vec3_Length(diff);
}

// 0x004eb4d0 FUN_004eb4d0 (CL_Vec4_FromNegYawXZ)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Vec4_FromNegYawXZ(float* out4, float yaw) {
  out4[0] = -sinf(yaw);
  out4[1] = 0.0f;
  out4[2] = -cosf(yaw);
  out4[3] = 0.0f;
}

// 0x004eb500 FUN_004eb500 (CL_Vec3_NegXZAtan2)
// @verified: emu_ab
// @vita: yes
extern "C" float CL_CDECL CL_Vec3_NegXZAtan2(const float* v) {
  return atan2f(-v[0], -v[2]);
}

// 0x004eb850 FUN_004eb850 (CL_Camera_GetLockOnAimPos)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Camera_GetLockOnAimPos(float* out4, const void* actor_ptr) {
  const uint8_t* act = reinterpret_cast<const uint8_t*>(actor_ptr);
  CL_Vec4_Copy(out4, act + 0x750U);
  out4[3] = 1.0f;
  const uint32_t pb_h = rd_u32(act, 0x1e28U);
  const float* pb = pb_h ? cl_ptr32_decode<float>(pb_h) : nullptr;
  if (pb) {
    out4[1] += (pb[2] + pb[1]) * 0.5f + pb[5];
  }
}

// 0x004e79b0 FUN_004e79b0 (CL_Camera_ShakeSlotEval)
// @verified: emu_ab
// @vita: yes
extern "C" float CL_CDECL CL_Camera_ShakeSlotEval(const void* slot_ptr, const float* cam_eye) {
  const uint8_t* slot = reinterpret_cast<const uint8_t*>(slot_ptr);
  const float d = CL_Vec3_Dist3D(cam_eye, reinterpret_cast<const float*>(slot));
  const float tick_dt = rd_f32(slot, 0x10U);
  const float timer_t = static_cast<float>(rd_i16(slot, 0x1eU)) * tick_dt;
  if (d > timer_t) {
    return 0.0f;
  }
  const float R = rd_f32(slot, 0x0cU);
  const float amp = rd_f32(slot, 0x18U);
  const float att = (R - d) * amp / R;
  const float dt = timer_t - d;
  const float fade_t = static_cast<float>(rd_i16(slot, 0x1cU)) * tick_dt;
  const float env = att - (att * dt) / fade_t;
  if (env < 0.0f) {
    return 0.0f;
  }
  const float freq = rd_f32(slot, 0x14U);
  double ipart = 0.0;
  const float phase = static_cast<float>(
      modf(static_cast<double>(dt * freq / tick_dt), &ipart));
  return sinf(phase * 6.2831855f) * env;
}

// 0x004e78a0 FUN_004e78a0 (CL_Camera_AddShake)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Camera_AddShake(
    int32_t slot_idx, const float* pos4, float radius, float freq, float amp,
    int16_t dur, float falloff) {
  uint8_t* p = CL_GLOBAL_PTR(uint8_t, g_ParticleWorkBuf, 0x00a5ebd0);
  uint8_t* slot = p + 0x08U + static_cast<size_t>(slot_idx) * 0x20U;
  wr_f32(slot, 0x00U, pos4[0]);
  wr_f32(slot, 0x04U, pos4[1]);
  wr_f32(slot, 0x08U, pos4[2]);
  wr_f32(slot, 0x0cU, falloff);
  wr_f32(slot, 0x10U, radius);
  wr_f32(slot, 0x14U, freq);
  wr_f32(slot, 0x18U, amp);
  wr_i16(slot, 0x1cU, dur);
  wr_i16(slot, 0x1eU, 0);
}

// 0x004e7970 FUN_004e7970 (CL_Camera_CalcShakeAmp)
// @verified: emu_ab
// @vita: yes
extern "C" float CL_CDECL CL_Camera_CalcShakeAmp(const float* cam_eye) {
  const uint8_t* p = CL_GLOBAL_PTR(uint8_t, g_ParticleWorkBuf, 0x00a5ebd0);
  float total = 0.0f;
  for (int i = 0; i < 4; ++i) {
    const uint8_t* slot = p + 0x08U + static_cast<size_t>(i) * 0x20U;
    if (rd_i16(slot, 0x1eU) >= 0) {
      total += CL_Camera_ShakeSlotEval(slot, cam_eye);
    }
  }
  return total;
}

// 0x004e7a70 FUN_004e7a70 (CL_Camera_FadeTimerTick)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Camera_FadeTimerTick(void) {
  if (*menu_slot_u8(0x00ad63ecU) != 0U) return;
  const uint8_t freeze = *menu_slot_u8(0x00ad638aU);
  const uint8_t fc = static_cast<uint8_t>(CL_GLOBAL_VAR(uint32_t, g_LoopFrameCounter, 0x00afc6b8) & 0xffU);
  uint8_t* p = CL_GLOBAL_PTR(uint8_t, g_ParticleWorkBuf, 0x00a5ebd0);
  for (int i = 0; i < 4; ++i) {
    uint8_t* slot = p + 0x08U + static_cast<size_t>(i) * 0x20U;
    int16_t timer = rd_i16(slot, 0x1eU);
    if (timer >= 0) {
      if (freeze == 0U || (fc & 3U) == 0U) {
        ++timer;
        wr_i16(slot, 0x1eU, timer);
      }
      if (timer > 0x258) {
        timer = -1;
        wr_i16(slot, 0x1eU, timer);
      }
      const int16_t fade_start = rd_i16(slot, 0x1cU);
      const float dt = static_cast<float>(timer - fade_start) * rd_f32(slot, 0x10U);
      if (dt > rd_f32(slot, 0x0cU)) {
        wr_i16(slot, 0x1eU, -1);
      }
    }
  }
}

// 0x004ecc10 FUN_004ecc10 (CL_Camera_GetEffectOverride)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Camera_GetEffectOverride(float* out4) {
  uint8_t* ef = CL_GLOBAL_PTR(uint8_t, g_EffectMgrWork, 0x00a68b50);
  if (rd_u16(ef, 0x0cU) == 0U) { // 0x00a68b5c
    return 0U;
  }
  if (out4) {
    memcpy(out4, ef + 0x4cU, 16U); // 0x00a68b9c..0x00a68ba8
  }
  return 1U;
}

// 0x004e6fe0 FUN_004e6fe0 (CL_Camera_ClearTargetOverride)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Camera_ClearTargetOverride(void) {
  CL_GLOBAL_VAR(uint16_t, g_CamTargetOverrideFlag, 0x00a5e7f0) = 0U;
}

// 0x004e6ff0 FUN_004e6ff0 (CL_Camera_GetTargetOverride)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Camera_GetTargetOverride(float* out4) {
  if (CL_GLOBAL_VAR(uint16_t, g_CamTargetOverrideFlag, 0x00a5e7f0) == 0U) {
    return 0U;
  }
  if (out4) {
    memcpy(out4, cam_work_u8() + 0x380U, 16U); // 0x00a5eb78..0x00a5eb87
    out4[3] = 1.0f;
  }
  return 1U;
}

// 0x004e67d0 FUN_004e67d0 (CL_Camera_ApproachVec)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Camera_ApproachVec(
    float* out, const float* target, const float* cur, float rate, float min_step) {
  const float dist = CL_Vec3_Dist3D(target, cur);
  if (dist < min_step) {
    CL_Vec4_Copy(out, target);
    return;
  }
  float diff[4] = {};
  float scaled[4] = {};
  CL_Vec4_Sub(diff, target, cur);
  CL_Vec4_Scale(scaled, diff, rate);
  CL_Vec4_Add(out, cur, scaled);
}

// 0x004e43a0 FUN_004e43a0 (CL_Camera_AreActorsOutsideRadii)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Camera_AreActorsOutsideRadii(const void* a_ptr, const void* b_ptr) {
  const uint8_t* a = reinterpret_cast<const uint8_t*>(a_ptr);
  const uint8_t* b = reinterpret_cast<const uint8_t*>(b_ptr);
  const uint32_t pb_a_h = rd_u32(a, 0x1e28U);
  const uint32_t pb_b_h = rd_u32(b, 0x1e28U);
  if (pb_a_h == 0U || pb_b_h == 0U) return 1U;
  const float* pb_a = cl_ptr32_decode<float>(pb_a_h);
  const float* pb_b = cl_ptr32_decode<float>(pb_b_h);
  const float half_sum = (pb_a[0] + pb_b[0]) * 0.5f;
  const float d = CL_Vec3_Dist(reinterpret_cast<const float*>(a + 0x750U),
                               reinterpret_cast<const float*>(b + 0x750U));
  return (d < half_sum) ? 0U : 1U;
}

// 0x004e5e40 FUN_004e5e40 (CL_Camera_BuildOrbitEulerTest)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Camera_BuildOrbitEulerTest(float* out_rot4, const float* base_rot4) {
  uint8_t* cam = cam_ctrl_ptr();
  const float raw_sum = rd_f32(cam, 0x104U) + rd_f32(cam, 0x100U) + rd_f32(cam, 0x0f0U);
  const float clamped = CL_ClampFloatRange(0.0f, 1.0f, (raw_sum + rd_f32(cam, 0x070U)) * 1.7904931f);
  const float w_remain = 1.0f - clamped * 0.5f;
  CL_Vec4_Copy(out_rot4, base_rot4);
  out_rot4[1] += rd_f32(cam, 0x11cU);
  out_rot4[0] += raw_sum * w_remain;
  CL_WrapAnglePi(out_rot4 + 0);
  CL_WrapAnglePi(out_rot4 + 1);
}

// 0x004e5db0 FUN_004e5db0 (CL_Camera_ComputeOrbitEyeTest)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Camera_ComputeOrbitEyeTest(
    float* out_eye, const float* target_pos, const float* base_rot4, float dist) {
  float rot[4] = {};
  CL_Camera_BuildOrbitEulerTest(rot, base_rot4);
  float m_id[16] = {}, m_rot[16] = {};
  CL_Mat4_Identity(m_id);
  temp_mat_apply_euler(m_rot, m_id, rot);
  const float local_z[4] = { 0.0f, 0.0f, dist, 1.0f };
  float offset[4] = {};
  CL_Fx_Vec3TransformCoordMat(offset, m_rot, local_z);
  CL_Vec4_Sub(out_eye, target_pos, offset);
}

// 0x004e5f70 FUN_004e5f70 (CL_Camera_BuildOrbitEulerSmooth)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Camera_BuildOrbitEulerSmooth(float* out_rot4, const float* base_rot4) {
  uint8_t* cam = cam_ctrl_ptr();
  const float raw_sum = rd_f32(cam, 0x108U) + rd_f32(cam, 0x0f4U);
  const float clamped = CL_ClampFloatRange(0.0f, 1.0f, (raw_sum + rd_f32(cam, 0x070U)) * 1.7904931f);
  const float w_remain = 1.0f - clamped * 0.5f;
  CL_Vec4_Copy(out_rot4, base_rot4);
  out_rot4[1] += rd_f32(cam, 0x11cU);
  out_rot4[0] += raw_sum * w_remain;
  CL_WrapAnglePi(out_rot4 + 0);
  CL_WrapAnglePi(out_rot4 + 1);
}

// 0x004e5ee0 FUN_004e5ee0 (CL_Camera_ComputeOrbitEyeSmooth)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Camera_ComputeOrbitEyeSmooth(
    float* out_eye, const float* target_pos, const float* base_rot4, float dist) {
  float rot[4] = {};
  CL_Camera_BuildOrbitEulerSmooth(rot, base_rot4);
  float m_id[16] = {}, m_rot[16] = {};
  CL_Mat4_Identity(m_id);
  temp_mat_apply_euler(m_rot, m_id, rot);
  const float local_z[4] = { 0.0f, 0.0f, dist, 1.0f };
  float offset[4] = {};
  CL_Fx_Vec3TransformCoordMat(offset, m_rot, local_z);
  CL_Vec4_Sub(out_eye, target_pos, offset);
}

// 0x004e5cd0 FUN_004e5cd0 (CL_Camera_ApplyTargetRotOffset)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Camera_ApplyTargetRotOffset(
    float* out_at, const float* in_at, const float* rot_xyz, float dist) {
  float m_id[16] = {}, m_rot[16] = {};
  CL_Mat4_Identity(m_id);
  temp_mat_apply_euler(m_rot, m_id, rot_xyz);
  const float local_z[4] = { 0.0f, 0.0f, dist, 1.0f };
  float offset[4] = {};
  CL_Fx_Vec3TransformCoordMat(offset, m_rot, local_z);
  CL_Vec4_Sub(out_at, in_at, offset);
}

// 0x004e5d40 FUN_004e5d40 (CL_Camera_ApplyEyeRotOffset)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Camera_ApplyEyeRotOffset(
    const float* in_eye, float* out_at, const float* rot_xyz, float dist) {
  float m_id[16] = {}, m_rot[16] = {};
  CL_Mat4_Identity(m_id);
  temp_mat_apply_euler(m_rot, m_id, rot_xyz);
  const float local_z[4] = { 0.0f, 0.0f, dist, 1.0f };
  float offset[4] = {};
  CL_Fx_Vec3TransformCoordMat(offset, m_rot, local_z);
  CL_Vec4_Add(out_at, in_eye, offset);
}

// 0x004e6d70 FUN_004e6d70 (CL_Camera_ZoneCheck)
// @verified: emu_ab
// @vita: yes
extern "C" float CL_CDECL CL_Camera_ZoneCheck(
    float* out_proj, const float* pt, const float* seg_a, const float* seg_b, float radius) {
  const float len = CL_Vec3_Dist3D(seg_a, seg_b);
  float diff_ab[4] = {};
  CL_Vec4_Sub(diff_ab, seg_b, seg_a);
  float dir[4] = {};
  CL_Vec4_Scale(dir, diff_ab, (len > 1e-6f) ? (1.0f / len) : 0.0f);

  float diff_pa[4] = {};
  CL_Vec4_Sub(diff_pa, pt, seg_a);
  const float proj_t = CL_Vec3_DotRaw(diff_pa, dir);
  float scaled_dir[4] = {};
  CL_Vec4_Scale(scaled_dir, dir, proj_t);
  float proj[4] = {};
  CL_Vec4_Add(proj, seg_a, scaled_dir);

  if (proj_t >= -30.0f && proj_t <= len + 30.0f) {
    float perp[4] = {};
    CL_Vec4_Sub(perp, pt, proj);
    const float perp_sq = CL_Vec3_DotRaw(perp, perp);
    if (perp_sq <= radius * radius) {
      float weight = 1.0f;
      if (proj_t > len) {
        weight = (30.0f - (proj_t - len)) * 0.033333335f;
      } else if (proj_t < 0.0f) {
        weight = (proj_t + 30.0f) * 0.033333335f;
      }
      CL_Vec4_Copy(out_proj, proj);
      return weight;
    }
  }
  CL_Vec4_Copy(out_proj, seg_b);
  return 0.0f;
}

// 0x004e6f10 FUN_004e6f10 (CL_Camera_NearestYaw)
// @verified: emu_ab
// @vita: yes
extern "C" float CL_CDECL CL_Camera_NearestYaw(float ref_yaw, const float* candidates, int32_t count) {
  int32_t best = 0;
  float min_diff = 6.2831855f;
  for (int32_t i = 0; i < count; ++i) {
    float diff = ref_yaw - candidates[i];
    CL_WrapAnglePi(&diff);
    const float ad = fabsf(diff);
    if (ad < min_diff) {
      min_diff = ad;
      best = i;
    }
  }
  return candidates[best];
}

// 0x004e6010 FUN_004e6010 (CL_Camera_CalcBehindStickSteer)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Camera_CalcBehindStickSteer(
    int32_t stick_angle, float* out_accel, float* out_rate) {
  const int32_t mod = stick_angle & 0x7f;
  const int32_t sector = (mod + 0x10) >> 5;
  float rate = *out_rate;
  switch (sector) {
    case 0:
    case 4:
      return 0U;
    case 1:
      rate = static_cast<float>(mod - 0x10) * 0.017453292f * 0.03125f;
      break;
    case 2:
      rate = 0.017453292f;
      break;
    case 3:
      rate = static_cast<float>(0x70 - mod) * 0.017453292f * 0.03125f;
      break;
    default:
      break;
  }
  if (stick_angle > 0x80) {
    *out_accel = 8.0f;
    *out_rate = rate;
  } else {
    *out_accel = -8.0f;
    *out_rate = -rate;
  }
  return 1U;
}

// 0x004e60c0 FUN_004e60c0 (CL_Camera_SelectResetYaw)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Camera_SelectResetYaw(float* rot_out) {
  uint8_t* cam = cam_ctrl_ptr();
  if (cam[0x374U] == 2U) {
    rot_out[1] = rd_f32(cam, 0xdcU);
    return;
  }
  const uint32_t tgt_h = *reinterpret_cast<const uint32_t*>(menu_slot_u8(0x00ad2ea0U));
  if (tgt_h != 0U && cam[0x377U] != 0U) {
    void* tgt = CL_Handle_Resolve(tgt_h);
    if (tgt) {
      const uint8_t* p0 = cl_ptr32_decode<uint8_t>(rd_u32(cam, 0xd4U));
      const float* tpos = reinterpret_cast<const float*>(reinterpret_cast<const uint8_t*>(tgt) + 0x750U);
      const float* ppos = reinterpret_cast<const float*>(p0 + 0x750U);
      float diff[4] = {};
      CL_Vec4_Sub(diff, tpos, ppos);
      rot_out[1] = atan2f(diff[0], diff[2]);
      CL_WrapAnglePi(rot_out + 1);
      return;
    }
  }
  const uint8_t* p0 = cl_ptr32_decode<uint8_t>(rd_u32(cam, 0xd4U));
  rot_out[1] = rd_f32(p0, 0x744U) + 3.1415927f;
  CL_WrapAnglePi(rot_out + 1);
}

// 0x004e6850 FUN_004e6850 (CL_Camera_OrbitFree)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Camera_OrbitFree(void* cam_ptr) {
  uint8_t* cam = reinterpret_cast<uint8_t*>(cam_ptr);
  const uint8_t* p0 = cl_ptr32_decode<uint8_t>(rd_u32(cam, 0xd4U));
  if (p0[0x1df6U] == 1U) {
    wr_f32(cam, 0x60U, rd_f32(cam, 0x60U) + rd_f32(cam, 0x13cU));
    return;
  }
  const float yaw = rd_f32(cam, 0x64U);
  const float fwd[4] = { sinf(yaw) * 16.0f, 0.0f, cosf(yaw) * 16.0f, 0.0f };
  float probe[4] = {};
  CL_Vec4_Add(probe, reinterpret_cast<const float*>(p0 + 0x750U), fwd);
  float floor_out[4] = {};
  CL_Stage_EvalFloor(floor_out, probe);
  const float dy = rd_f32(p0, 0x240U) - floor_out[0];
  if (dy < -20.0f && dy > -100.0f) {
    const float pitch_adj = CL_ClampFloatRange(
        -0.34906587f, 0.0f, dy * 0.025f * 0.17453294f - 0.13962634f);
    wr_f32(cam, 0x13cU, pitch_adj);
  } else {
    wr_f32(cam, 0x13cU, 0.0f);
  }
  wr_f32(cam, 0x60U, rd_f32(cam, 0x60U) + rd_f32(cam, 0x13cU));
}

// 0x004e6950 FUN_004e6950 (CL_Camera_LockOnAdjustType0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL cam_lockon_type0(uint8_t* cam) {
  const uint32_t tgt_h = *reinterpret_cast<const uint32_t*>(menu_slot_u8(0x00ad6144U));
  const uint8_t* tgt = reinterpret_cast<const uint8_t*>(CL_Handle_Resolve(tgt_h));
  if (!tgt) return; // 0x4e695f: test %eax,%eax; je 0x4e69dc
  const uint8_t* p0 = cl_ptr32_decode<uint8_t>(rd_u32(cam, 0xd4U));
  float d = CL_Vec3_Dist(reinterpret_cast<const float*>(p0 + 0x750U),
                         reinterpret_cast<const float*>(tgt + 0x750U));
  d = CL_FloatMax(10.0f, d);
  if (d < 60.0f) {
    const float s = (60.0f - d) * 0.016666668f;
    const float f = (s * s + s) * 0.5f;
    wr_f32(cam, 0x60U, rd_f32(cam, 0x60U) + f * 0.41887903f);
    wr_f32(cam, 0x124U, rd_f32(cam, 0x124U) - f * 20.0f);
  }
}

// 0x004e69e0 FUN_004e69e0 (CL_Camera_LockOnAdjustType1)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL cam_lockon_type1(uint8_t* cam) {
  const uint32_t tgt_h = *reinterpret_cast<const uint32_t*>(menu_slot_u8(0x00ad6144U));
  const uint8_t* tgt = reinterpret_cast<const uint8_t*>(CL_Handle_Resolve(tgt_h));
  if (!tgt) return; // 0x4e69f4: test %esi,%esi; je 0x4e6b09
  float fwd[4] = {};
  CL_Vec4_FromNegYawXZ(fwd, rd_f32(tgt, 0x744U));
  CL_Vec4_Scale(fwd, fwd, 20.0f);
  float pt[4] = {};
  CL_Vec4_Add(pt, reinterpret_cast<const float*>(tgt + 0x750U), fwd);
  const float clamped_y = CL_ClampFloatRange(-5.0f, 20.0f, -5.0f - rd_f32(tgt, 0x754U));
  const uint8_t* p0 = cl_ptr32_decode<uint8_t>(rd_u32(cam, 0xd4U));
  const float d = CL_Vec3_Dist(reinterpret_cast<const float*>(p0 + 0x750U), pt);
  if (d < 40.0f) {
    const float t = (40.0f - d) * 0.025f * (clamped_y * 0.05f);
    if (t > 0.0f) {
      const float u = t * t + t;
      wr_f32(cam, 0x60U, rd_f32(cam, 0x60U) + u * 0.27925268f);
      wr_f32(cam, 0x124U, rd_f32(cam, 0x124U) - u * 10.0f);
      wr_f32(cam, 0x04U, rd_f32(cam, 0x04U) - (u + u));
    } else {
      wr_f32(cam, 0x60U, rd_f32(cam, 0x60U) + t * 1.1170107f);
      wr_f32(cam, 0x124U, rd_f32(cam, 0x124U) - t * 28.0f);
    }
  }
}

// 0x004e6b10 FUN_004e6b10 (CL_Camera_LockOnAdjustType2)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL cam_lockon_type2(uint8_t* cam) {
  const uint32_t tgt_h = *reinterpret_cast<const uint32_t*>(menu_slot_u8(0x00ad6144U));
  const uint8_t* tgt = reinterpret_cast<const uint8_t*>(CL_Handle_Resolve(tgt_h));
  if (!tgt) return; // 0x4e6b1f: test %eax,%eax; je 0x4e6ba7
  const uint8_t* p0 = cl_ptr32_decode<uint8_t>(rd_u32(cam, 0xd4U));
  const float d = CL_Vec3_Dist(reinterpret_cast<const float*>(p0 + 0x750U),
                               reinterpret_cast<const float*>(tgt + 0x750U));
  wr_f32(cam, 0x60U, rd_f32(cam, 0x60U) + 0.13962634f);
  if (d < 170.0f) {
    const float clamped = CL_FloatMax(0.0f, d - 50.0f);
    const float f = (120.0f - clamped) * 0.0083333338f;
    const float f2 = f * f;
    wr_f32(cam, 0x60U, rd_f32(cam, 0x60U) + f2 * 0.38397244f);
    wr_f32(cam, 0x124U, rd_f32(cam, 0x124U) - f2 * 20.0f);
  }
}

// 0x004e6bb0 FUN_004e6bb0 (CL_Camera_LockOnAdjustType3)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL cam_lockon_type3(uint8_t* cam) {
  const uint32_t tgt_h = *reinterpret_cast<const uint32_t*>(menu_slot_u8(0x00ad6144U));
  const uint8_t* tgt = reinterpret_cast<const uint8_t*>(CL_Handle_Resolve(tgt_h));
  if (!tgt) return; // 0x4e6bbf: test %eax,%eax; je 0x4e6c37
  const uint8_t* p0 = cl_ptr32_decode<uint8_t>(rd_u32(cam, 0xd4U));
  const float d = CL_Vec3_Dist(reinterpret_cast<const float*>(p0 + 0x750U),
                               reinterpret_cast<const float*>(tgt + 0x750U));
  if (d < 110.0f) {
    const float clamped = CL_FloatMax(0.0f, d - 30.0f);
    const float f = (80.0f - clamped) * 0.0125f;
    const float f2 = f * f;
    wr_f32(cam, 0x60U, rd_f32(cam, 0x60U) + f2 * 0.41887903f);
    wr_f32(cam, 0x124U, rd_f32(cam, 0x124U) - f2 * 15.0f);
  }
}

// 0x004e6c40 FUN_004e6c40 (CL_Camera_LockOnAdjustType4)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL cam_lockon_type4(uint8_t* cam) {
  const uint32_t tgt_h = *reinterpret_cast<const uint32_t*>(menu_slot_u8(0x00ad6144U));
  const uint8_t* tgt = reinterpret_cast<const uint8_t*>(CL_Handle_Resolve(tgt_h));
  if (!tgt) { // 0x4e6c53: test %eax,%eax; je 0x4e6d59
    return;
  }
  const uint8_t* p0 = cl_ptr32_decode<uint8_t>(rd_u32(cam, 0xd4U));
  const float dz = fabsf(rd_f32(p0, 0x758U) - rd_f32(tgt, 0x758U));
  if (dz < 100.0f) {
    const float base_p = rd_f32(cam, 0x60U) - 0.20943952f;
    wr_f32(cam, 0x60U, base_p);
    if (dz < 50.0f) {
      const float x = dz * 0.02f;
      const float w = 1.0f - (2.0f * x - x * x);
      wr_f32(cam, 0x60U, base_p - (-0.10471976f) * w);
      wr_f32(cam, 0x124U, rd_f32(cam, 0x124U) + (35.0f - w * 10.0f));
      return;
    }
    wr_f32(cam, 0x124U, rd_f32(cam, 0x124U) + 35.0f);
  } else {
    float rem = 200.0f - dz;
    if (rem < 0.0f) rem = 0.0f;
    const float u = rem * 0.01f;
    const float w = 2.0f * u - u * u;
    wr_f32(cam, 0x60U, rd_f32(cam, 0x60U) + (-0.20943952f) * w);
    wr_f32(cam, 0x124U, rd_f32(cam, 0x124U) + w * 35.0f);
  }
}

// 0x004e6190 FUN_004e6190 (CL_Camera_ClampAndTurn)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Camera_ClampAndTurn(void) {
  uint8_t* cam = cam_ctrl_ptr();
  float rate_step = 0.0f;
  float accel_max = 0.0f;
  float eff_rate = 0.0f;
  uint8_t boost_flag = 0U;
  uint16_t behind_id = 0U;

  if (cam[0x374U] != 0U) {
    CL_Camera_SelectResetYaw(reinterpret_cast<float*>(cam + 0x60U));

    if (cam[0x376U] != 0U ||
        ((cam[0x374U] & 0x02U) != 0U && (cam[0x374U] & 0x01U) == 0U && (cam[0x375U] & 0x01U) != 0U)) {
      float test_eye[4] = {};
      CL_Camera_ComputeOrbitEyeTest(test_eye, cf32_p(cam, 0U), cf32_p(cam, 0x60U), rd_f32(cam, 0x124U));
      float dummy[4] = {};
      float local_wp[8] = { 0.0f, -3.0f, 0.0f, 2.0f, 0.0f, 0.0f, 0.0f, 0.0f };
      if (CL_Stage_CheckWall(dummy, reinterpret_cast<const float*>(cam), test_eye, local_wp) != 0) {
        wr_f32(cam, 0x138U, CL_Vec3_Dist3D(cf32_p(cam, 0U), dummy) - 0.1f);
      } else {
        wr_f32(cam, 0x138U, rd_f32(cam, 0x124U));
      }
    }

    if ((cam[0x374U] & 0x01U) == 0U && cam[0xdaU] != 1U) {
      float dy = rd_f32(cam, 0x64U) - rd_f32(cam, 0x74U);
      CL_WrapAnglePi(&dy);
      accel_max = fabsf(dy) * 0.0034906587f * 0.31830987f;
    } else {
      accel_max = 0.02443461f;
    }
    wr_u16(cam, 0xe6U, 0U);
    wr_u16(cam, 0xe8U, 0U);
  } else {
    if (cam[0x375U] != 0U) {
      float dy = rd_f32(cam, 0x74U) - rd_f32(cam, 0x84U);
      CL_WrapAnglePi(&dy);
      if (fabsf(dy) > 0.017453292f) {
        float ny = dy * 2.0f + rd_f32(cam, 0x74U);
        CL_WrapAnglePi(&ny);
        wr_f32(cam, 0x64U, ny);
      }
    }
    const uint8_t* p0 = cl_ptr32_decode<uint8_t>(rd_u32(cam, 0xd4U));
    const int16_t turn_cnt = rd_i16(cam, 0xe8U);
    const int16_t stick_ang = rd_i16(p0, 0x1e5cU);
    if (turn_cnt == 0 &&
        ((static_cast<uint16_t>(stick_ang + 0x20)) & 0xc0U) != 0U &&
        rd_f32(cam, 0x130U) > rd_f32(cam, 0x12cU) &&
        p0[0x1df7U] == 3U &&
        (rd_f32(cam, 0x130U) - rd_f32(cam, 0x12cU)) > 12.0f) {
      float ny = rd_f32(p0, 0x744U) + 3.1415927f;
      CL_WrapAnglePi(&ny);
      wr_f32(cam, 0x64U, ny);
      wr_u16(cam, 0xe8U, 1U);
      float test_eye[4] = {};
      CL_Camera_ComputeOrbitEyeTest(test_eye, cf32_p(cam, 0U), cf32_p(cam, 0x60U), rd_f32(cam, 0x124U));
      float dummy[4] = {};
      if (CL_Stage_CheckWall(dummy, reinterpret_cast<const float*>(cam), test_eye,
                             reinterpret_cast<const float*>(&kCamWallParams)) != 0) {
        wr_f32(cam, 0x138U, CL_Vec3_Dist3D(cf32_p(cam, 0U), dummy) - 0.1f);
      } else {
        wr_f32(cam, 0x138U, rd_f32(cam, 0x124U));
      }
      wr_f32(cam, 0x12cU, rd_f32(cam, 0x138U));
    }

    if (rd_u16(cam, 0xe8U) == 0U) {
      wr_f32(cam, 0x138U, rd_f32(cam, 0x124U));
      if (p0[0x1df7U] == 3U && stick_ang >= 0) {
        behind_id = static_cast<uint16_t>(
            CL_Camera_CalcBehindStickSteer(static_cast<int32_t>(stick_ang), &rate_step, &eff_rate));
        const float pitch_acc = rd_f32(cam, 0x108U) + rd_f32(cam, 0x0f4U) + rd_f32(cam, 0x70U);
        if (pitch_acc < 0.0f) {
          float w = CL_FloatMax(0.0f, fabsf(pitch_acc * 1.7904931f) - 0.30000001f) * 0.71428567f;
          w = CL_FloatMin(w, 1.0f);
          const float scale = 1.0f - w;
          rate_step *= scale;
          eff_rate *= scale;
        }
        if (behind_id != 0U && behind_id == rd_u16(cam, 0xe4U)) {
          const int16_t hold = rd_i16(cam, 0xe6U);
          wr_i16(cam, 0xe6U, static_cast<int16_t>(hold + 1));
          if (hold > 4) {
            float ny = rd_f32(cam, 0x74U) + rate_step * rd_f32(cam, 0xa4U);
            CL_WrapAnglePi(&ny);
            wr_f32(cam, 0x64U, ny);
            boost_flag = 1U;
            accel_max = 0.00034906584f;
          } else {
            accel_max = 0.00034906584f;
          }
        } else {
          wr_u16(cam, 0xe6U, 0U);
          accel_max = 0.00034906584f;
        }
      } else {
        wr_u16(cam, 0xe6U, 0U);
        accel_max = 0.00034906584f;
      }
    } else {
      wr_u16(cam, 0xe8U, static_cast<uint16_t>(rd_u16(cam, 0xe8U) + 1U));
      accel_max = 0.0034906587f;
    }
  }

  wr_u16(cam, 0xe4U, behind_id);
  wr_f32(cam, 0x84U, rd_f32(cam, 0x74U));

  float diff_yaw = rd_f32(cam, 0x64U) - rd_f32(cam, 0x74U);
  CL_WrapAnglePi(&diff_yaw);
  if (fabsf(diff_yaw) < 0.05235988f && rd_u16(cam, 0xe8U) != 0U) {
    wr_f32(cam, 0x138U, rd_f32(cam, 0x124U));
    wr_u16(cam, 0xe8U, 0U);
  }
  if (fabsf(diff_yaw) < 1.7453294e-05f) {
    wr_f32(cam, 0x138U, rd_f32(cam, 0x124U));
  }

  float yaw_delta = diff_yaw * 0.14f;
  if (boost_flag != 0U) {
    yaw_delta = eff_rate;
  }

  float cur_vel = rd_f32(cam, 0xa4U) + accel_max;
  if (fabsf(yaw_delta) <= cur_vel) {
    wr_f32(cam, 0xa4U, fabsf(yaw_delta));
  } else {
    wr_f32(cam, 0xa4U, cur_vel);
    yaw_delta = (yaw_delta < 0.0f) ? (-cur_vel) : cur_vel;
  }

  float new_y = rd_f32(cam, 0x74U) + yaw_delta;
  CL_WrapAnglePi(&new_y);
  wr_f32(cam, 0x74U, new_y);

  // 0x004e678e..0x004e679a: cam+0x94 = WrapAnglePi(cam+0x74 + yaw_delta)
  float new_y2 = rd_f32(cam, 0x74U) + yaw_delta;
  CL_WrapAnglePi(&new_y2);
  wr_f32(cam, 0x94U, new_y2);
}

// 0x004e43f0 FUN_004e43f0 (CL_Camera_UpdateFollow)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Camera_UpdateFollow(void) {
  uint8_t* cam = cam_ctrl_ptr();
  uint8_t* p0 = cl_ptr32_decode<uint8_t>(rd_u32(cam, 0xd4U));

  if (*menu_slot_u8(0x00ad63ecU) != 0U) {
    return;
  }

  const uint16_t char_id = rd_u16(p0, 0x1ceU);
  const float y_off = (char_id == 0U) ? 13.0f : 10.0f;

  // Target center slightly above player feet (p0 + 0x750)
  float local_target[4] = {};
  memcpy(local_target, p0 + 0x750U, 16U);
  local_target[3] = 1.0f;
  local_target[1] -= y_off;
  memcpy(cam + 0x00U, local_target, 16U);

  CL_Camera_ApproachVec(f32_p(cam, 0x30U), local_target, cf32_p(cam, 0x30U), 0.14f, 0.01f);

  const uint8_t ctrl_mode = *menu_slot_u8(0x00ad63eaU);
  const uint32_t btn_cur = (ctrl_mode != 0U) ? rd_u32(p0, 0x1e6cU) : 0U;

  // Reset/Lock-on hold state (cam + 0xd8 / 0x374 / 0x377 / 0x378)
  if (char_id == 0U) {
    const uint32_t rst_mask = CL_GLOBAL_PTR(uint32_t, g_GameConfig, 0x00ad0410)[3] & 0xffffU;
    if ((rst_mask & btn_cur) != 0U) {
      cam[0xd8U] = p0[0x1e11U] & 1U;
    } else {
      cam[0xd8U] = 0U;
    }
  } else {
    // 0x004e44fc..0x004e450d: 4 * (1 + 8 * 149) = 0x12a4 per slot.
    const uint32_t slot_off = static_cast<uint32_t>(p0[0x20U]) * 0x12a4U;
    float dummy[4] = {};
    if (*menu_slot_u8(0x00ad2e9fU + slot_off) != 0U) {
      // 0x004e4529..0x004e4537 clears lock while an effect overrides the camera.
      cam[0xd8U] = (CL_Camera_GetEffectOverride(dummy) == 0U) ? (p0[0x1e11U] & 1U) : 0U;
    } else {
      const uint32_t rst_mask = CL_GLOBAL_PTR(uint32_t, g_GameConfig, 0x00ad0410)[3] & 0xffffU;
      if ((rst_mask & btn_cur) != 0U) {
        cam[0xd8U] = p0[0x1e11U] & 1U;
      } else {
        cam[0xd8U] = 0U;
      }
    }
  }

  cam[0x375U] = cam[0x374U];
  cam[0x378U] = cam[0x377U];
  cam[0x377U] = 0U;
  cam[0x374U] = 0U;
  if (cam[0xd8U] != 0U) {
    cam[0x374U] |= 0x01U;
    cam[0x377U] |= 0x01U;
    cam[0xdaU] = 1U;
  }

  const uint32_t tgt_h = *reinterpret_cast<const uint32_t*>(menu_slot_u8(0x00ad2ea0U));
  void* tgt = tgt_h ? CL_Handle_Resolve(tgt_h) : nullptr;
  if (tgt && CL_Camera_AreActorsOutsideRadii(p0, tgt) == 0U) {
    cam[0x377U] = 0U;
  }

  // Stage fixed-camera trigger zones
  float zone_weight = 0.0f;
  float zone_center[4] = {};
  {
    const uint8_t* mc = reinterpret_cast<const uint8_t*>(
        CL_GLOBAL_PTR(uint32_t, g_MissionConfigWork, 0x00ad9b30));
    const StageCamZone* zones = nullptr;
    int32_t zcnt = 0;
    stage_cam_zones_for(mc[0x10], &zones, &zcnt);
    for (int32_t i = 0; i < zcnt; ++i) {
      zone_weight = CL_Camera_ZoneCheck(
          zone_center, local_target, zones[i].v0, zones[i].v1, zones[i].radius);
      if (zone_weight > 0.0f) {
        cam[0x374U] |= 0x02U;
        if ((cam[0x374U] & 0x01U) == 0U && cam[0xdbU] == 0U) {
          zone_center[1] = rd_f32(cam, 0x04U);
          wr_f32(cam, 0x00U, rd_f32(cam, 0x00U) + (zone_center[0] - rd_f32(cam, 0x00U)) * zone_weight * 0.80000001f);
          wr_f32(cam, 0x08U, rd_f32(cam, 0x08U) + (zone_center[2] - rd_f32(cam, 0x08U)) * zone_weight * 0.80000001f);
          wr_f32(cam, 0xdcU, CL_Camera_NearestYaw(rd_f32(cam, 0x74U), zones[i].cam_eye, static_cast<int32_t>(zones[i].blend_flag)));
        } else {
          cam[0xdbU] = static_cast<uint8_t>(zones[i].pad & 0xffU);
          zone_weight = 0.0f;
        }
        break;
      }
    }
  }

  if ((cam[0x374U] & 0x02U) == 0U) {
    cam[0xdbU] = 0U;
  }
  if (cam[0xdbU] != 0U) {
    cam[0x374U] &= 0xfdU;
  }
  cam[0x376U] = static_cast<uint8_t>((~cam[0x375U]) & cam[0x374U]);
  if ((cam[0x376U] & 0x02U) != 0U) {
    cam[0xdaU] = 0U;
  }

  // 0x004e47a9..0x004e480c: smooth cam+0x10 toward cam+0x00, lerp local_target vs cam+0x00, smooth cam+0x20
  CL_Camera_ApproachVec(f32_p(cam, 0x10U), cf32_p(cam, 0x00U), cf32_p(cam, 0x10U), 0.14f, 0.01f);
  float lerp_target[4] = {};
  CL_Color_LerpRgba(lerp_target, local_target, cf32_p(cam, 0x00U), zone_weight * 0.5f);
  CL_Camera_ApproachVec(f32_p(cam, 0x20U), lerp_target, cf32_p(cam, 0x20U), 0.14f, 0.01f);

  const int32_t prev_preset = static_cast<int32_t>(cam[0xeaU]);
  int32_t cur_preset = 9;
  {
    // 0x004e4821..0x004e486c computes the same 0x12a4-byte stride.
    const uint32_t slot_off = static_cast<uint32_t>(p0[0x20]) * 0x12a4U;
    if (rd_u16(p0, 0x1ceU) == 0U) {
      if (*menu_slot_u8(0x00ad2e91U + slot_off) != 0U) {
        const uint8_t mode = *menu_slot_u8(0x00ad2e92U + slot_off);
        const uint8_t* mc = reinterpret_cast<const uint8_t*>(
            CL_GLOBAL_PTR(uint32_t, g_MissionConfigWork, 0x00ad9b30));
        cur_preset = static_cast<int32_t>(mc[0x06U + mode]) + 1;
      } else {
        cur_preset = 0;
      }
    } else if (*menu_slot_u8(0x00ad2e9fU + slot_off) != 0U) {
      cur_preset = 11;
    } else if (*menu_slot_u8(0x00ad2e91U + slot_off) != 0U) {
      cur_preset = 10;
    }
  }
  if (cur_preset != prev_preset) {
    float p_dist = 32.0f, p_pitch = 0.20943952f;
    alg_cam_preset_get(cur_preset, &p_dist, &p_pitch);
    wr_f32(cam, 0x110U, p_dist);
    wr_f32(cam, 0x10cU, p_pitch);
    int16_t blend_t = rd_i16(cam, 0x37cU);
    if (blend_t < 0x28) {
      wr_i16(cam, 0x37cU, static_cast<int16_t>(blend_t + 1));
    }
  } else {
    int16_t blend_t = rd_i16(cam, 0x37cU);
    if (blend_t > 0) {
      wr_i16(cam, 0x37cU, static_cast<int16_t>(blend_t - 1));
    }
  }

  const float c_blend = (cosf(static_cast<float>(rd_i16(cam, 0x37cU)) * 0.025f * 3.1415927f) - 1.0f) * -0.5f;
  float prev_dist = 32.0f, prev_pitch = 0.20943952f;
  alg_cam_preset_get(prev_preset, &prev_dist, &prev_pitch);
  wr_f32(cam, 0x124U, (rd_f32(cam, 0x110U) - prev_dist) * c_blend + prev_dist);
  wr_f32(cam, 0x60U, (rd_f32(cam, 0x10cU) - prev_pitch) * c_blend + prev_pitch);
  wr_f32(cam, 0x70U, rd_f32(cam, 0x70U) + (rd_f32(cam, 0x60U) - rd_f32(cam, 0x134U)) * 0.80000001f);
  wr_f32(cam, 0x134U, rd_f32(cam, 0x60U));

  // Lock-on camera offset adjustments by monster ID
  if (*menu_slot_u8(0x00ad6148U) != 0U &&
      CL_Handle_Resolve(*reinterpret_cast<const uint32_t*>(menu_slot_u8(0x00ad6144U))) != nullptr && // 0x4e49bc: test %eax,%eax; je 0x4e4a18
      char_id == 0U) {
    const uint8_t* lock_act = reinterpret_cast<const uint8_t*>(
        CL_Handle_Resolve(*reinterpret_cast<const uint32_t*>(menu_slot_u8(0x00ad6144U))));
    const int32_t eid = static_cast<int32_t>(rd_u16(lock_act, 0x1ceU));
    switch (eid) {
      case 7:
      case 0x16:
        cam_lockon_type0(cam);
        break;
      case 0x11:
      case 0x12:
      case 0x13:
        cam_lockon_type1(cam);
        break;
      case 0x17:
        cam_lockon_type2(cam);
        break;
      case 0x18:
      case 0x1d:
      case 0x1e:
        cam_lockon_type3(cam);
        break;
      case 0x19:
        cam_lockon_type4(cam);
        break;
      default:
        CL_Camera_OrbitFree(cam);
        break;
    }
  } else {
    CL_Camera_OrbitFree(cam);
  }

  wr_f32(cam, 0x60U, CL_ClampFloatRange(-0.45378563f, 0.45378563f, rd_f32(cam, 0x60U)));
  wr_f32(cam, 0x80U, rd_f32(cam, 0x70U));
  wr_f32(cam, 0x88U, rd_f32(cam, 0x78U));

  float rot_delta[4] = {};
  CL_Vec4_Sub(rot_delta, cf32_p(cam, 0x60U), cf32_p(cam, 0x70U));
  CL_WrapAnglePi(rot_delta + 0);
  CL_WrapAnglePi(rot_delta + 1);
  CL_Vec4_Scale(rot_delta, rot_delta, 0.14f);
  // 0x004e4aae..0x004e4b21: clamp pitch (0xa0, idx 0) and roll (0xa8, idx 2) velocity; leave yaw (0xa4, idx 1) to ClampAndTurn
  for (int i = 0; i < 2; ++i) {
    const uint32_t vel_off = 0xa0U + static_cast<uint32_t>(i) * 8U;
    const int idx = i * 2;
    const float max_v = rd_f32(cam, vel_off) + 0.00034906584f;
    if (fabsf(rot_delta[idx]) > max_v) {
      wr_f32(cam, vel_off, max_v);
      rot_delta[idx] = (rot_delta[idx] < 0.0f) ? (-max_v) : max_v;
    } else {
      wr_f32(cam, vel_off, fabsf(rot_delta[idx]));
    }
  }
  {
    float dummy_zero[4] = { rot_delta[0], 0.0f, rot_delta[2], rot_delta[3] };
    CL_Vec4_Add(f32_p(cam, 0x70U), cf32_p(cam, 0x70U), dummy_zero);
  }
  CL_Vec4_Add(f32_p(cam, 0x90U), cf32_p(cam, 0x70U), rot_delta);
  CL_WrapAnglePi(reinterpret_cast<float*>(cam + 0x70U));
  CL_WrapAnglePi(reinterpret_cast<float*>(cam + 0x78U));
  CL_WrapAnglePi(reinterpret_cast<float*>(cam + 0x90U));
  CL_WrapAnglePi(reinterpret_cast<float*>(cam + 0x98U));
  wr_u32(cam, 0xf8U, rd_u32(cam, 0xf4U));

  // Lock-on yaw/pitch steering toward locked enemy
  tgt = tgt_h ? CL_Handle_Resolve(tgt_h) : nullptr;
  if (tgt && cam[0x377U] != 0U) {
    float aim_pos[4] = {};
    CL_Camera_GetLockOnAimPos(aim_pos, tgt);
    if (cam[0x378U] == 0U) {
      float lock_rot[4] = {};
      memcpy(lock_rot, cam + 0x60U, 16U);
      CL_Camera_SelectResetYaw(lock_rot);
      float wall_d = rd_f32(cam, 0x124U);
      float test_eye[4] = {};
      CL_Camera_ComputeOrbitEyeTest(test_eye, cf32_p(cam, 0U), lock_rot, wall_d);
      float hit[4] = {};
      if (CL_Stage_CheckWall(hit, reinterpret_cast<const float*>(cam), test_eye,
                             reinterpret_cast<const float*>(&kCamWallParams)) != 0) {
        wall_d = CL_Vec3_Dist3D(cf32_p(cam, 0U), hit);
      }
      float eye_pt[4] = {};
      // 0x004e4cda..0x004e4ceb: pass cam+0x00 (eax=ds:0x5d63a8), not cam+0x20
      CL_Camera_ComputeOrbitEyeSmooth(eye_pt, cf32_p(cam, 0x00U), lock_rot, wall_d);
      const float xz_d = CL_Vec3_Dist(eye_pt, aim_pos);
      float pitch_err = atan2f(aim_pos[1] - eye_pt[1], xz_d) - rd_f32(cam, 0x60U);
      if (fabsf(pitch_err) < 0.34906587f) {
        pitch_err = 0.0f;
      }
      wr_f32(cam, 0xf0U, pitch_err);
      wr_i32(cam, 0xfcU, 12);
      cam[0xecU] = 0U;
    } else {
      const float xz_d = CL_Vec3_Dist(cf32_p(cam, 0x40U), aim_pos);
      const float target_pitch = atan2f(aim_pos[1] - rd_f32(cam, 0x44U), xz_d) - rd_f32(cam, 0x60U);
      const int32_t wait_t = rd_i32(cam, 0xfcU);
      if (wait_t != 0) {
        wr_i32(cam, 0xfcU, wait_t - 1);
      } else if (cam[0xecU] != 0U) {
        float dp = target_pitch;
        if (fabsf(dp) < 0.34906587f) dp = 0.0f;
        const float cur_f0 = rd_f32(cam, 0xf0U);
        if (fabsf(dp - cur_f0) <= 0.087266468f && fabsf(dp) > 0.0f) {
          cam[0xecU] = 0U;
        } else if (dp > 0.0087266462f) {
          if (dp < cur_f0) wr_f32(cam, 0xf0U, cur_f0 - 0.0087266462f);
          if (dp > rd_f32(cam, 0xf0U)) wr_f32(cam, 0xf0U, rd_f32(cam, 0xf0U) + 0.0087266462f);
        } else {
          wr_f32(cam, 0xf0U, dp);
        }
      } else {
        const float cur_f0 = rd_f32(cam, 0xf0U);
        if (fabsf(target_pitch - cur_f0) > 0.31415927f && fabsf(cur_f0) > 0.20943952f) {
          cam[0xecU] = 1U;
        }
      }
    }
  } else {
    wr_f32(cam, 0xf0U, 0.0f);
  }

  // Smooth pitch offset cam+0xf4
  {
    float p_err = rd_f32(cam, 0xf0U) - rd_f32(cam, 0xf4U);
    CL_WrapAnglePi(&p_err);
    wr_f32(cam, 0xf4U, rd_f32(cam, 0xf4U) + p_err * 0.14f);
  }

  // Right stick orbit: 0x00ad9a00 (di -> yaw 0x11c), 0x00ad9a02 (si -> pitch 0x104)
  int16_t di_yaw = 0x80;
  int16_t si_pitch = 0x80;
  if (ctrl_mode != 0U) {
    const uint16_t* raw = CL_GLOBAL_PTR(uint16_t, g_PadAxisRaw, 0x00ad9a00);
    di_yaw = static_cast<int16_t>(raw[0]);
    si_pitch = static_cast<int16_t>(raw[1]);
  }

  const float cur_pitch = rd_f32(cam, 0x70U) + rd_f32(cam, 0xf4U);
  // 0x004e4f13..0x004e4f2a: pitch_room_lo = 0.55850536f - cur_pitch, pitch_room_hi = cur_pitch + 0.55850536f
  float pitch_room_lo = 0.55850536f - cur_pitch;
  float pitch_room_hi = cur_pitch + 0.55850536f;
  wr_f32(cam, 0x104U, 0.0f);
  wr_f32(cam, 0x11cU, 0.0f);

  float eff_pos[4] = {};
  if (CL_Camera_GetEffectOverride(eff_pos) != 0U) {
    const int32_t avg_x = (static_cast<int32_t>(eff_pos[1]) + static_cast<int32_t>(eff_pos[3])) >> 1;
    if (rd_i16(p0, 0x1e5cU) >= 0) {
      const int32_t sector = ((rd_i32(p0, 0x1e5cU) + 0x20) >> 6) & 3;
      float s0 = rd_f32(cam, 0x100U);
      if (sector == 2) {
        if (avg_x < 0x7900) s0 += 0.017453292f;
      } else if (sector == 0) {
        if (avg_x > 0x8700) s0 -= 0.017453292f;
      }
      wr_f32(cam, 0x100U, CL_ClampFloatRange(-pitch_room_hi, pitch_room_hi, s0));
    }
  } else {
    float s0 = rd_f32(cam, 0x100U) * 0.89999998f;
    if (s0 < 0.00017453292f) s0 = 0.0f;
    wr_f32(cam, 0x100U, s0);
  }

  const float s0 = rd_f32(cam, 0x100U);
  pitch_room_lo -= s0;
  pitch_room_hi += s0;

  const uint8_t* cfg8 = reinterpret_cast<const uint8_t*>(
      CL_GLOBAL_PTR(uint32_t, g_GameConfig, 0x00ad0410));
  const uint8_t inv_rx = cfg8[0x00ad042bU - 0x00ad0410U];
  const uint8_t inv_ry = cfg8[0x00ad042cU - 0x00ad0410U];

  if (inv_rx == 0U) {
    if (si_pitch > 0xc0) {
      wr_f32(cam, 0x104U, static_cast<float>(si_pitch - 0xbf) * pitch_room_hi * -0.015625f);
      cam[0xeeU] = 0U;
    }
    if (si_pitch < 0x40) {
      wr_f32(cam, 0x104U, static_cast<float>(si_pitch - 0x40) * pitch_room_lo * -0.015625f);
      cam[0xeeU] = 0U;
    }
  } else {
    if (si_pitch > 0xc0) {
      wr_f32(cam, 0x104U, static_cast<float>(si_pitch - 0xbf) * pitch_room_lo * 0.015625f);
      cam[0xeeU] = 0U;
    }
    if (si_pitch < 0x40) {
      wr_f32(cam, 0x104U, static_cast<float>(si_pitch - 0x40) * pitch_room_hi * 0.015625f);
      cam[0xeeU] = 0U;
    }
  }

  if (inv_ry == 0U) {
    if (di_yaw > 0xc0) {
      wr_f32(cam, 0x11cU, static_cast<float>(di_yaw - 0xbf) * 0.016362462f);
    }
    if (di_yaw < 0x40) {
      wr_f32(cam, 0x11cU, static_cast<float>(di_yaw - 0x40) * 0.016362462f);
    }
  } else {
    float cur_v = rd_f32(cam, 0xc0U) * 0.85000002f;
    float impulse = 0.0f;
    if (di_yaw > 0xc0) impulse = 0.015707964f;
    if (di_yaw < 0x40) impulse = -0.015707964f;
    cur_v = CL_ClampFloatRange(-0.034906587f, 0.034906587f, cur_v + impulse);
    wr_f32(cam, 0xc0U, cur_v);

    const float yaw_acc = rd_f32(cam, 0x120U);
    wr_f32(cam, 0x74U, rd_f32(cam, 0x74U) + yaw_acc);
    wr_f32(cam, 0x64U, rd_f32(cam, 0x64U) + yaw_acc);
    CL_WrapAnglePi(reinterpret_cast<float*>(cam + 0x74U));
    CL_WrapAnglePi(reinterpret_cast<float*>(cam + 0x64U));
    wr_f32(cam, 0x120U, cur_v);
    wr_f32(cam, 0x11cU, cur_v);
    CL_WrapAnglePi(reinterpret_cast<float*>(cam + 0x120U));
    CL_WrapAnglePi(reinterpret_cast<float*>(cam + 0x11cU));
  }

  // 0x004e5269..0x004e539c: eye orbit from cam+0x00 + stage wall collision clamp
  float wall_eye[4] = {};
  CL_Camera_ComputeOrbitEyeSmooth(wall_eye, cf32_p(cam, 0x00U), cf32_p(cam, 0x70U), rd_f32(cam, 0x124U));
  float wall_hit[4] = {};
  if (CL_Stage_CheckWall(wall_hit, reinterpret_cast<const float*>(cam), wall_eye,
                         reinterpret_cast<const float*>(&kCamWallParams)) != 0) {
    wr_f32(cam, 0x12cU, CL_Vec3_Dist3D(cf32_p(cam, 0U), wall_hit) - 0.1f);
  } else {
    wr_f32(cam, 0x12cU, rd_f32(cam, 0x124U));
  }
  if (rd_u16(cam, 0xe8U) != 0U) {
    wr_f32(cam, 0x12cU, rd_f32(cam, 0x138U));
  } else if (rd_f32(cam, 0x138U) > 0.0f && rd_f32(cam, 0x12cU) > rd_f32(cam, 0x138U)) {
    wr_f32(cam, 0x12cU, rd_f32(cam, 0x138U));
  }

  CL_Camera_ClampAndTurn();

  // Blend pitch offset cam+0x108 & yaw offset cam+0x120
  {
    const float p_cur_sum = rd_f32(cam, 0xf4U) + rd_f32(cam, 0x70U);
    const float p_prev_sum = rd_f32(cam, 0xf8U) + rd_f32(cam, 0x80U);
    wr_f32(cam, 0x108U, rd_f32(cam, 0x108U) - (p_cur_sum - p_prev_sum));
    float dp = (rd_f32(cam, 0x100U) + rd_f32(cam, 0x104U)) - rd_f32(cam, 0x108U);
    if (fabsf(dp) < 0.0017453294f) {
      wr_f32(cam, 0x108U, rd_f32(cam, 0x100U) + rd_f32(cam, 0x104U));
    } else {
      CL_WrapAnglePi(&dp);
      wr_f32(cam, 0x108U, rd_f32(cam, 0x108U) + dp * 0.14f);
    }

    float dy = rd_f32(cam, 0x11cU) - rd_f32(cam, 0x120U);
    if (fabsf(dy) < 0.0017453294f) {
      wr_f32(cam, 0x120U, rd_f32(cam, 0x11cU));
    } else {
      CL_WrapAnglePi(&dy);
      wr_f32(cam, 0x120U, rd_f32(cam, 0x120U) + dy * 0.14f);
    }
    CL_WrapAnglePi(reinterpret_cast<float*>(cam + 0x120U));
  }

  // Distance approach (pull-in fast at 0.3, ease-out slower at 0.14)
  if (rd_f32(cam, 0x12cU) < 9.5999994f) {
    wr_f32(cam, 0x12cU, 9.5999994f);
  }
  {
    const float target_d = rd_f32(cam, 0x12cU);
    const float cur_d = rd_f32(cam, 0x130U);
    float d_step = (target_d - cur_d) * ((target_d <= cur_d) ? 0.30000001f : 0.14f);
    if (d_step > 1.1999999f) d_step = 1.1999999f;
    if (fabsf(d_step) < 0.001f) {
      wr_f32(cam, 0x130U, target_d);
      d_step = 0.0f;
    }
    wr_f32(cam, 0x130U, cur_d + d_step);
  }

  // Final orbit eye + optional low-angle pullback compensation
  float at_out[4] = {};
  memcpy(at_out, cam + 0x10U, 16U);
  {
    float base_dist = 32.0f;
    alg_cam_preset_get(cur_preset, &base_dist, nullptr);
    if (rd_f32(cam, 0x130U) < base_dist) {
      at_out[1] -= (base_dist - rd_f32(cam, 0x130U)) * 0.15000001f;
    }
  }

  const float base_p70 = rd_f32(cam, 0x70U);
  const float off_pitch = rd_f32(cam, 0x108U) + rd_f32(cam, 0x0f4U);
  float orbit_rot[4] = {};
  memcpy(orbit_rot, cam + 0x70U, 16U);
  orbit_rot[1] = rd_f32(cam, 0x74U) + rd_f32(cam, 0x120U);
  CL_WrapAnglePi(orbit_rot + 1);

  const float tilt_w = CL_ClampFloatRange(0.0f, 1.0f, (off_pitch + base_p70) * 1.7904931f);
  float dist_use = rd_f32(cam, 0x130U);
  if (tilt_w > 0.0f) {
    dist_use = CL_FloatMax(9.5999994f, dist_use - (rd_f32(cam, 0x124U) - 9.5999994f) * tilt_w * 0.5f);
  }
  const float tilt_s = -0.13962634f;
  const float p_span = off_pitch - (-0.13962634f - base_p70);
  orbit_rot[0] = (1.0f - tilt_w * 0.5f) * p_span + tilt_s;

  float eye_pos[4] = {};
  CL_Camera_ApplyTargetRotOffset(eye_pos, at_out, orbit_rot, dist_use);
  // 0x4e56df..0x4e570b: vertical target lift when tilted up near ground
  if (tilt_w > 0.0f) {
    float rot2[4] = { orbit_rot[0] + tilt_w * p_span * 0.5f, orbit_rot[1], orbit_rot[2], orbit_rot[3] };
    CL_Camera_ApplyEyeRotOffset(eye_pos, at_out, rot2, dist_use);
  }
  wr_f32(cam, 0x24U, at_out[1]);
  memcpy(cam + 0x40U, eye_pos, 16U);
  memcpy(cam + 0x50U, eye_pos, 16U);
  memcpy(cam + 0x150U, cam + 0x40U, 16U);
  memcpy(cam + 0x160U, cam + 0x20U, 16U);

  // Pullback damping when locked close to enemy (not in zone 0xb)
  if (cur_preset != 0xb) {
    float damp_goal = 0.0f;
    const float d_from_pos = CL_Vec3_Dist3D(reinterpret_cast<const float*>(cam + 0x40U), at_out);
    if (d_from_pos < 23.1f) {
      // 0x004e57d5..0x004e57f9: (23.1f - d_from_pos) * 0.043290041f * (1.0f - tilt_w)
      damp_goal = (23.1f - d_from_pos) * 0.043290041f * (1.0f - tilt_w);
      if ((cam[0x376U] & 1U) != 0U) {
        cam[0xd9U] = 1U;
      }
    } else {
      cam[0xd9U] = 0U;
    }
    if (cam[0x374U] != 0U) {
      cam[0xd9U] = 0U;
    }
    // 0x004e44fc..0x004e450d: 4 * (1 + 8 * 149) = 0x12a4 per slot.
    const uint32_t slot_off = static_cast<uint32_t>(p0[0x20U]) * 0x12a4U;
    float& damp = *reinterpret_cast<float*>(cam_work_u8() + (0x00a5eb8cU - 0x00a5e7f8U));
    if (cam[0x374U] == 0U && *menu_slot_u8(0x00ad2e91U + slot_off) == 0U) {
      damp += (damp_goal - damp) * 0.1f;
    } else {
      damp *= 0.89999998f;
    }
    float tmp_at[4] = {};
    CL_Color_LerpRgba(tmp_at, reinterpret_cast<const float*>(cam + 0x30U), reinterpret_cast<const float*>(cam + 0x160U), damp);
    memcpy(cam + 0x160U, tmp_at, 16U);
  }

  // Apply camera shake offset
  {
    const float shake_s = rd_f32(cam, 0x130U) * 0.02f;
    const float shake_amp = CL_Camera_CalcShakeAmp(reinterpret_cast<const float*>(cam + 0x40U)) * shake_s;
    const float base_y = rd_f32(cam, 0x164U);
    wr_f32(cam, 0x164U, base_y + shake_amp);
    float shake_scaled[4] = {};
    CL_Vec4_Scale(shake_scaled, reinterpret_cast<const float*>(cam + 0xb0U), shake_s);
    CL_Vec4_Add(reinterpret_cast<float*>(cam + 0x160U),
                reinterpret_cast<const float*>(cam + 0x160U), shake_scaled);
    CL_Vec4_Scale(reinterpret_cast<float*>(cam + 0xb0U),
                  reinterpret_cast<const float*>(cam + 0xb0U), 0.5f);
  }

  CL_Camera_BuildWorldFromEyeAt(cam + 0x140U);

  // Store camera facing yaw -> player cam_yaw slot (0x00ad2e88 + char_slot * 0x450)
  {
    float look_vec[4] = {};
    CL_Vec4_Sub(look_vec, reinterpret_cast<const float*>(cam + 0x40U),
                reinterpret_cast<const float*>(cam + 0x20U));
    const float look_yaw = CL_Vec3_NegXZAtan2(look_vec);
    // 0x004e44fc..0x004e450d: 4 * (1 + 8 * 149) = 0x12a4 per slot.
    const uint32_t slot_off = static_cast<uint32_t>(p0[0x20U]) * 0x12a4U;
    float* cam_yaw_slot = reinterpret_cast<float*>(menu_slot_u8(0x00ad2e88U + slot_off));
    *cam_yaw_slot = look_yaw - (rd_f32(cam, 0x120U) + 3.1415927f);
    CL_WrapAnglePi(cam_yaw_slot);
  }

  // Right-stick tilt adjustment when stick-tilt override active
  if ((cam[0x374U] & 0x01U) == 0U) {
    float eff[4] = {};
    if (CL_Camera_GetEffectOverride(eff) != 0U) {
      float rs = 0.0f, rrate = 0.0f;
      if (CL_Camera_CalcBehindStickSteer(rd_i16(p0, 0x1e5cU), &rs, &rrate) != 0U) {
        const int32_t avg_x = (static_cast<int32_t>(eff[0]) + static_cast<int32_t>(eff[2])) >> 1;
        uint8_t hit_limit = 0U;
        if (avg_x < 0x79c0 && rrate < 0.0f) {
          float c8 = rd_f32(cam, 0xc8U) - 0.0069813174f;
          if (c8 < -0.017453292f) {
            c8 = -0.017453292f;
            hit_limit = 1U;
          }
          wr_f32(cam, 0xc8U, c8);
        }
        if (avg_x > 0x8640 && rrate >= 0.0f) {
          float c8 = rd_f32(cam, 0xc8U) + 0.0069813174f;
          if (c8 >= 0.017453292f) c8 = 0.017453292f;
          wr_f32(cam, 0xc8U, c8);
        } else if (hit_limit == 0U) {
          wr_f32(cam, 0xc8U, rd_f32(cam, 0xc8U) * 0.85000002f);
        }
      } else {
        wr_f32(cam, 0xc8U, rd_f32(cam, 0xc8U) * 0.85000002f);
      }
    } else {
      float ov_pos[4] = {};
      if (CL_Camera_GetTargetOverride(ov_pos) != 0U &&
          CL_Vec3_Dist3D(ov_pos, reinterpret_cast<const float*>(p0 + 0x750U)) <= 0.0f) {
        wr_f32(cam, 0xc8U, rd_f32(cam, 0xc8U) * 0.85000002f);
      } else {
        wr_f32(cam, 0xc8U, rd_f32(cam, 0xc8U) * 0.85000002f);
      }
    }
  } else {
    wr_f32(cam, 0xc8U, rd_f32(cam, 0xc8U) * 0.85000002f);
  }

  wr_f32(cam, 0x74U, rd_f32(cam, 0x74U) + rd_f32(cam, 0xc8U));
  wr_f32(cam, 0x64U, rd_f32(cam, 0x64U) + rd_f32(cam, 0xc8U));
  CL_WrapAnglePi(reinterpret_cast<float*>(cam + 0x74U));
  CL_WrapAnglePi(reinterpret_cast<float*>(cam + 0x64U));
  CL_Camera_ClearTargetOverride();
}

} // namespace cl_decomp
