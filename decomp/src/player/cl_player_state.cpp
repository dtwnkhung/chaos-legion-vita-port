#include "cl_types.h"
#include "cl_globals.h"

#include <math.h>
#include <stdint.h>
#include <string.h>

namespace cl_decomp {

// External engine helpers from other translation units
extern "C" uint32_t CL_CDECL CL_Rand16(void);                                              // 0x004facd0
extern "C" uint16_t CL_CDECL CL_Alg_Rand16(void);                                          // 0x004fd3d0
extern "C" void CL_CDECL CL_Sound_TickActorAnimSe(void* actor); // 0x00482020
extern "C" uint32_t CL_CDECL CL_Player_CheckSwordHit(void* actor);                          // 0x00453e80
extern "C" uint32_t CL_CDECL CL_Cpc_SetLayerMotionClip(void*, uint32_t, uint32_t, uint16_t); // 0x004f04d0
extern "C" int32_t  CL_CDECL CL_ClampIntRange(int32_t val, int32_t lo, int32_t hi);        // 0x004ebf90
extern "C" float    CL_CDECL CL_WrapAnglePi(float a);                                      // 0x004eb580
extern "C" void*    CL_CDECL CL_Cpc_GetSlot(int32_t id);                                   // 0x004edc00
extern "C" uint32_t CL_CDECL CL_Cpc_LoadSlot(int16_t slot_id);                             // 0x004ee7a0
extern "C" void     CL_CDECL CL_Actor_BindCpcModels(uint8_t* actor, int16_t slot_id);      // 0x004edc80
extern "C" void     CL_CDECL CL_ActorList_Append(uint8_t* actor);                          // 0x00502910
extern "C" void     CL_CDECL CL_Stage_BindActorSlot(uint8_t* actor, const float* pos);     // 0x004e3bd0
extern "C" void     CL_CDECL CL_Stage_UnbindActorSlot(uint8_t* actor);                     // 0x004e3cb0
extern "C" uint32_t CL_CDECL CL_Enemy_OnDeath(uint8_t* act);                               // 0x00478a30
extern "C" int32_t  CL_CDECL CL_Alg_OnHitEvent(void* actor, uint16_t allow_pick);          // 0x005019f0
extern "C" uint32_t CL_CDECL CL_Squad_Summon(void* player_obj, uint32_t mode, uint32_t slot_sel); // 0x00508f50
extern "C" uint32_t CL_CDECL CL_Handle_Alloc(void* obj);                                   // 0x004eaf20
extern "C" void*    CL_CDECL CL_Handle_Resolve(uint32_t handle);                           // 0x004eb000
extern "C" void     CL_CDECL CL_Actor_ResetCombatFlags(void* actor, uint8_t keep);         // 0x00503910
extern "C" uint64_t CL_CDECL CL_Stage_EvalFloor(float* floor_out, const float* pos);       // 0x00505570
extern "C" void     CL_CDECL CL_Deferred_QueuePush(void (*fn)(void*), void* arg);          // 0x0042ed50
extern "C" uint32_t CL_CDECL CL_Cpc_SetMotionClip(void* actor, uint32_t motion_id);        // 0x004efb60
extern "C" uint32_t CL_CDECL CL_Cpc_SetMotionAndEval(void* actor, uint32_t motion_id);     // 0x004efb30
extern "C" uint8_t  CL_CDECL CL_Cpc_SetMotionClipBlend(void* actor, uint32_t id, uint32_t f); // 0x004f00e0
extern "C" uint32_t CL_CDECL CL_Cpc_StepMotionTime(void* actor, uint8_t layer, float delta, int8_t mode); // 0x004f08d0
extern "C" void     CL_CDECL CL_Cpc_EnableLayer(void* skel, uint32_t layer);               // 0x004f0c20
extern "C" uint32_t CL_CDECL CL_Cpc_DisableLayer(void* skel, uint32_t layer);              // 0x004f0c40
extern "C" void     CL_CDECL CL_Cloth_Init(void* actor);                                   // 0x00433ec0
extern "C" void     CL_CDECL CL_Actor_UpdateBoneMatrices(void* actor);                     // 0x004e89e0
extern "C" void     CL_CDECL CL_Vec4_Copy(void* dst, const void* src);                     // 0x005440c0
extern "C" void     CL_CDECL CL_Vec4_AddProxy(float* out, const float* a, const float* b); // 0x004fd020
extern "C" void     CL_CDECL CL_Vec4_SubProxy(float* out, const float* a, const float* b); // 0x004fd040
extern "C" void     CL_CDECL CL_Vec4_MulProxy(float* out, const float* a, const float* b); // 0x004fd060
extern "C" void     CL_CDECL CL_Vec4_Abs(float* out, const float* in);                     // 0x004fd1b0
extern "C" void     CL_CDECL CL_Vec4_ScaleProxy(float* out, const float* v, float s);      // 0x004fd000
extern "C" void     CL_CDECL CL_Vec4_FromYawXZ(float* out4, float yaw);                    // 0x004fcb60
extern "C" float    CL_CDECL CL_Vec2_Atan2YX(const float* v);                              // 0x004fcb80
extern "C" float    CL_CDECL CL_Vec3_Atan2XZ(const float* v);                              // 0x004fcb90
extern "C" float    CL_CDECL CL_Vec3_LenXZ(const float* v);                                // 0x004fcc90
extern "C" float    CL_CDECL CL_Vec3_LenYZ(const float* v);                                // 0x004fccb0
extern "C" void     CL_CDECL CL_TempMat_Identity(void);                                    // 0x004fcd40
extern "C" void     CL_CDECL CL_TempMat_MulRotY(float angle);                              // 0x004fcf20
extern "C" void     CL_CDECL CL_TempMat_TransformVec4W(float* out4, const float* v4);      // 0x004fd080
extern "C" void     CL_CDECL CL_Enemy_State7_Init(void* actor);                              // 0x00478520
extern "C" void     CL_CDECL CL_NoOp_00405ba0(void);                                         // 0x00405ba0
extern "C" void     CL_CDECL CL_Enemy_State10_DownTick(void* actor);                         // 0x004600c0
extern "C" void     CL_CDECL CL_Unk0047d650(void* actor);                                    // 0x0047d650
extern "C" void     CL_CDECL CL_Enemy_State17_HitInit(void* actor);                          // 0x00479720
extern "C" void     CL_CDECL CL_Enemy_Hit0_Init(void* actor);                              // 0x004797f0
extern "C" void     CL_CDECL CL_Enemy_Hit0_Tick(void* actor);                              // 0x004797c0
extern "C" void     CL_CDECL CL_Enemy_Hit1_Init(void* actor);                              // 0x00479850
extern "C" void     CL_CDECL CL_Enemy_Hit1_Tick(void* actor);                              // 0x00479810
extern "C" void     CL_CDECL CL_Enemy_Hit2_Tick(void* actor);                              // 0x00479940
extern "C" void     CL_CDECL CL_Unk00453450(void* actor);                                  // 0x00453450
extern "C" void     CL_CDECL CL_Player_WaitAttackCooldownTick(void* actor);                // 0x004536a0
extern "C" void     CL_CDECL CL_Enemy_Hit2_Init(void* actor);                              // 0x00479a30
extern "C" void     CL_CDECL CL_Enemy_Hit3_Init(void* actor);                              // 0x00479d80
extern "C" void     CL_CDECL CL_Enemy_Hit3_Tick(void* actor);                              // 0x00479a80
extern "C" void     CL_CDECL CL_Enemy_Hit4_Init(void* actor);                              // 0x0047a090
extern "C" void     CL_CDECL CL_Enemy_Hit4_Tick(void* actor);                              // 0x00479dc0
extern "C" void     CL_CDECL CL_Enemy_Hit5_Init(void* actor);                              // 0x0047a390
extern "C" void     CL_CDECL CL_Enemy_Hit5_Tick(void* actor);                              // 0x0047a110
extern "C" void     CL_CDECL CL_Enemy_Hit6_Init(void* actor);                              // 0x0047a450
extern "C" void     CL_CDECL CL_Enemy_Hit6_Tick(void* actor);                              // 0x0047a3c0
extern "C" void     CL_CDECL CL_Enemy_Hit7_Init(void* actor);                              // 0x0047a5b0
extern "C" void     CL_CDECL CL_Enemy_Hit7_Tick(void* actor);                              // 0x0047a4d0
extern "C" void     CL_CDECL CL_Enemy_Hit8_Init(void* actor);                              // 0x0047a6c0
extern "C" void     CL_CDECL CL_Enemy_Hit8_Tick(void* actor);                              // 0x0047a650
extern "C" void     CL_CDECL CL_Enemy_Hit9_Init(void* actor);                              // 0x0047a760
extern "C" void     CL_CDECL CL_Enemy_Hit9_Tick(void* actor);                              // 0x0047a6f0
extern "C" float    CL_CDECL CL_Vec3_SetLen(float* out4, const float* in4, float len);     // 0x004fcbd0
extern "C" float    CL_CDECL CL_Vec3_LengthProxy(const float* v);                          // 0x004ebd20
extern "C" float    CL_CDECL CL_Vec3_Dist(const float* a, const float* b);                 // 0x004ebd50
extern "C" float    CL_CDECL CL_Vec3_DotRaw(const float* a, const float* b);               // 0x00543f50
extern "C" void     CL_CDECL CL_Vec3_ScaleKeepW(float* out4, const float* in4, float s);   // 0x004f6c30
extern "C" float    CL_CDECL CL_Math_Fabs(float x);                                        // 0x004fd4b0
extern "C" void     CL_CDECL CL_TempMat_Load(const float* m);                              // 0x004fcd50
extern "C" void     CL_CDECL CL_TempMat_TransformVec3Mat(float* out4, const float* in3);    // 0x004fd0a0
extern "C" void     CL_CDECL CL_Color_UnpackSignedBytesToVec4(float* out4, uint32_t rgba); // 0x004fd230
extern "C" void     CL_CDECL CL_Vec3_ClampXZ(float* out4, const float* in4, float lo, float hi); // 0x004fccd0
extern "C" uint32_t CL_CDECL CL_Legion_GetModelSlotById(int32_t id);                       // 0x00508f40

extern "C" void*    CL_CDECL CL_Enemy_FindNearestTarget(void* actor, float min_range, float max_range, float half_fov); // 0x005058b0
extern "C" uint32_t CL_CDECL CL_Gs_PickScreenObject(int32_t x, int32_t y, int32_t x2, int32_t y2, uint16_t mask); // 0x004ece90
extern "C" void     CL_CDECL CL_Gs_SetPickState(uint32_t val);                                                     // 0x004ecf10
extern "C" void     CL_CDECL CL_Gs_ScreenCursorToWorld(float* out4, const float* cur2);                            // 0x004edb50
extern "C" void     CL_CDECL CL_Gs_NdcCursorToWorld(float* out4, const float* cur2);                               // 0x004fd410
extern "C" void*    CL_CDECL CL_Fx_SpawnAssistCrest(uint32_t* actor_ptr, uint32_t mode);                           // 0x0048dbb0
extern "C" uint32_t CL_CDECL CL_Fx_SpawnSlashShockwave(uint32_t* actor_ptr, uint32_t dur);                       // 0x004b68d0
extern "C" void     CL_CDECL CL_Fx_SpawnFinisherWave(uint32_t actor_id);                                           // 0x004a5dd0
extern "C" void     CL_CDECL CL_Gcs_QueueBanner(uint32_t banner_id);                                               // 0x0042f120
extern "C" void     CL_CDECL CL_Sound_PlaySe(int32_t se_id, int32_t vol, int32_t pan, int32_t prio);               // 0x00481860
extern "C" uint32_t CL_CDECL CL_Camera_AreActorsOutsideRadii(const void* a, const void* b);                        // 0x004e43a0
extern "C" uint32_t CL_CDECL CL_Player_IsAboveFloor8(const void* actor_obj);                                       // 0x00453050

namespace {

static const float kFollowMaxDist_005c76c0[8] = {
  256.0f, 256.0f, 320.0f, 256.0f, 320.0f, 256.0f, 256.0f, 256.0f
};
static const uint16_t kIdleFidget_005c74f8[3][2] = {
  { 562U, 1U }, { 564U, 1U }, { 274U, 0U }
};

constexpr float kPi     = 3.1415927410125732f;  // 0x0059144c (0x40490fdb)
constexpr float kTwoPi  = 6.2831854820251465f;  // 0x005914b4 (0x40c90fdb)
constexpr float kPi8    = 0.3926999866962433f;  // 0x00591b1c (0x3ec90ff9)
constexpr float kPi8Lo  = 0.39269909262657166f; // 0x00594490 (0x3ec90fdb)
constexpr float kPiDiv4 = 0.7853981852531433f;  // 0x00591b18 (0x3f490fdb)
constexpr float kDegStep= 0.02454369328916073f; // 0x00592dcc (0x3cc90fdb = pi/128)
constexpr float k3Pi4   = 2.356194496154785f;   // 0x00592f24 (0x4016cbe4)
constexpr float k2Pi3   = 2.094395160675049f;   // 0x00592f28 (0x40060a92)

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

// helper: unaligned uint32 read
inline uint32_t rd_u32(const void* p, size_t off) {
  uint32_t v = 0U; memcpy(&v, static_cast<const uint8_t*>(p) + off, 4U); return v;
}
// helper: unaligned uint16 read
inline uint16_t rd_u16(const void* p, size_t off) {
  uint16_t v = 0U; memcpy(&v, static_cast<const uint8_t*>(p) + off, 2U); return v;
}
// helper: unaligned int16 read
inline int16_t rd_i16(const void* p, size_t off) {
  int16_t v = 0; memcpy(&v, static_cast<const uint8_t*>(p) + off, 2U); return v;
}
// helper: unaligned float read
inline float rd_f32(const void* p, size_t off) {
  float v = 0.0f; memcpy(&v, static_cast<const uint8_t*>(p) + off, 4U); return v;
}
// helper: unaligned uint32 write
inline void wr_u32(void* p, size_t off, uint32_t v) {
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

// helper: configured button bitmask lookup
inline uint16_t cfg_btn_mask(uint32_t byte_off) {
  const uint8_t* cfg = reinterpret_cast<const uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_GameConfig, 0x00ad0410));
  return rd_u16(cfg, byte_off);
}

// helper: wrap angle into [-pi, pi]
inline float wrap_pi_local(float a) {
  if (a > kPi) return a - kTwoPi;
  if (a < -kPi) return a + kTwoPi;
  return a;
}

// Forward declarations for descriptor tables
struct CLActorDesc;
extern CLActorDesc g_Desc0;
extern CLActorDesc g_Desc1;
extern CLActorDesc g_Desc2;

typedef void (CL_CDECL *CLPlayerStateFn)(uint8_t* actor);
typedef void (CL_CDECL *CLPlayerArgFn)(uint8_t* actor, uint32_t arg);

// Data tables copied verbatim from ChaosLegion.exe .rdata/.data:
// 0x005945cc (foot probe offsets + bone id)
static const uint32_t kFootProbe0[3] = { 0x13000000U, 0x16000000U, 0x05020000U };
static const uint32_t kFootProbe1[3] = { 0x13000000U, 0x16000000U, 0x05000000U };
static const uint32_t kHurtProbe0[8] = {
  0x00000000U, 0x07fdfd00U, 0x0b000000U, 0x0f000000U,
  0x13000000U, 0x16000000U, 0x0ff40000U, 0x04000000U
};

// 0x005945d8: Arcia's six frustum probes (descriptor 0x005c78e8+0x4c).
static const uint32_t kHurtProbe1[6] = {
  0x00000000U, 0x07fdfd00U, 0x0b000000U,
  0x0f000000U, 0x13000000U, 0x16000000U
};

// 0x005c74f8 (idle fidget clips & thresholds)
static const uint16_t kIdleFidgetClip[2] = { 0x0232U, 0x0234U };
static const uint16_t kIdleFidgetFlag[2] = { 0x0001U, 0x0001U };
static const int16_t  kRunJumpWindow[4]  = { 0x001a, 0x001e, 0x001a, 0x0023 }; // 0x005c7504
static const int16_t  kRunFootMin[4]     = { 0x0006, 0x000c, 0x0006, 0x000e }; // 0x005c750c
static const uint16_t kGuardRegenWait[2] = { 0x0064U, 0x0078U };              // 0x005c76e0

// 0x005c7518 & 0x005c75e8 (26 dwords each, 2 slots of 13 vec4/param entries for g_MenuSlotData+0x2968 = 0x00ad53a0)
static const uint32_t kMoveParamSet0[52] = {
  0x00000a14U, 0x3d23d70aU, 0x3f733333U, 0x00000000U, 0x3f266666U, 0x00000000U, 0x3f266666U, 0x00000000U,
  0x3f266666U, 0x00000000U, 0xbfc66666U, 0x3d75c28fU, 0x3f4ccccdU, 0x00000000U, 0xbff33333U, 0x3d8f5c29U,
  0x3f4ccccdU, 0x00000000U, 0xbfa51eb8U, 0x3d75c28fU, 0x3f733333U, 0x00000000U, 0xbfcccccdU, 0x3d4ccccdU,
  0x3f333333U, 0x00000000U,
  0x00000a14U, 0x3d23d70aU, 0x3f333333U, 0x00000000U, 0x3f000000U, 0x00000000U, 0x3f000000U, 0x00000000U,
  0x3f000000U, 0x00000000U, 0xbfc66666U, 0x3d75c28fU, 0x3f19999aU, 0x00000000U, 0xbff33333U, 0x3d8f5c29U,
  0x3f19999aU, 0x00000000U, 0xbfa51eb8U, 0x3d75c28fU, 0x3f733333U, 0x00000000U, 0xbfcccccdU, 0x3d4ccccdU,
  0x3f333333U, 0x00000000U
};
static const uint32_t kMoveParamSet1[52] = {
  0x00000914U, 0x3d23d70aU, 0x3f4ccccdU, 0x00000000U, 0x3eb33333U, 0x00000000U, 0x3e99999aU, 0x00000000U,
  0x3ee66666U, 0x00000000U, 0xbff33333U, 0x3d8f5c29U, 0x3f4ccccdU, 0x00000000U, 0xbfa51eb8U, 0x3d75c28fU,
  0x3f733333U, 0x00000000U, 0xbfa51eb8U, 0x3d75c28fU, 0x3f733333U, 0x00000000U, 0xbfcccccdU, 0x3d4ccccdU,
  0x3f333333U, 0x00000000U,
  0x00000a14U, 0x3d23d70aU, 0x3edc28f6U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
  0x3eb33333U, 0x00000000U, 0xbfd9999aU, 0x3d8f5c29U, 0x3f19999aU, 0x00000000U, 0xbff33333U, 0x3d8f5c29U,
  0x3f19999aU, 0x00000000U, 0xbfc8f5c3U, 0x3d8f5c29U, 0x3f733333U, 0x00000000U, 0xbfcccccdU, 0x3d4ccccdU,
  0x3f333333U, 0x00000000U
};

// 0x005c3d90: 23 rows x 7 uint16_t combo/skill parameters
// [0]=clip_id, [1]=buf_min_f, [2]=buf_max_f, [3]=chain_f, [4]=fx_f, [5]=fx_dur, [6]=cancel_tail_f
static const uint16_t kComboParams[23][7] = {
  {0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0010U}, // 0: Summon
  {0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U}, // 1: Assist
  {0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U}, // 2
  {0x024eU, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U}, // 3: Force
  {0x022aU, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x002dU}, // 4: Recall
  {0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U}, // 5
  {0x0200U, 0x0008U, 0x0022U, 0x000fU, 0x0004U, 0x000cU, 0x002eU}, // 6: Ground Slash 1
  {0x0202U, 0x0008U, 0x0024U, 0x0010U, 0x0004U, 0x0010U, 0x001cU}, // 7: Ground Slash 2
  {0x0204U, 0x0008U, 0x0026U, 0x0017U, 0x0006U, 0x0014U, 0x001cU}, // 8: Ground Slash 3
  {0x0206U, 0x0000U, 0x0000U, 0x0000U, 0x0016U, 0x0010U, 0x0014U}, // 9: Ground Slash 4 (finisher)
  {0x0254U, 0x0008U, 0x0028U, 0x001aU, 0x000aU, 0x0010U, 0x001cU}, // 10: Combo Alt Slash
  {0x0256U, 0x0008U, 0x002aU, 0x0025U, 0x0009U, 0x0015U, 0x0016U}, // 11: Dash Slash
  {0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0014U, 0x0012U, 0x000fU}, // 12: Finish
  {0x020eU, 0x0000U, 0x0000U, 0x0000U, 0x0002U, 0x001aU, 0x0000U}, // 13: Air Slash (rising)
  {0x0210U, 0x0000U, 0x0000U, 0x0000U, 0x0002U, 0x012cU, 0x0000U}, // 14: Air Slash (falling)
  {0x0000U, 0x000aU, 0x0026U, 0x001eU, 0x0000U, 0x0000U, 0x001cU}, // 15: Burst/Force Slash (0x20a)
  {0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x001eU}, // 16: Air Dive
  {0x0000U, 0x000aU, 0x0028U, 0x0024U, 0x0000U, 0x0000U, 0x000aU}, // 17: Rising Slash
  {0x023aU, 0x0000U, 0x0000U, 0x0000U, 0x0016U, 0x000fU, 0x000aU}, // 18
  {0x024aU, 0x0008U, 0x002aU, 0x002aU, 0x0009U, 0x0015U, 0x0010U}, // 19
  {0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0005U}, // 20: Air Dive Smash
  {0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x001eU}, // 21
  {0x0000U, 0x0000U, 0x0000U, 0x0000U, 0x0014U, 0x0012U, 0x000fU}  // 22
};

struct CLActorDesc {
  uint32_t words[44];
  uint32_t state_enter_ptrs[22];
  uint32_t state_tick_ptrs[18];
  uint32_t substate_ptrs[23];
  uint32_t extra_enter_ptrs[10];
  uint32_t extra_tick_ptrs[10];
  uint32_t check_ground_ptrs[5];
};

static bool g_PlayerDescsInited = false;
CLActorDesc g_Desc0 = {};
CLActorDesc g_Desc1 = {};
CLActorDesc g_Desc2 = {};

} // namespace

// ---------------------------------------------------------------------------
// External audio / FX / controller calls
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Sound_PlayActorCatSe(uint32_t cat, int32_t idx, const float* pos, void* actor_obj); // 0x00480d90

// 0x00578ec0 FUN_00578ec0 (CL_Pad_SetVibration)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Pad_SetVibration(int32_t, int32_t, int32_t, int32_t, int32_t) {
  return 0U;
}

extern "C" uint32_t CL_CDECL CL_Fx_CreateSlashTrail(void* actor_obj, uint32_t dur, uint32_t fx_type);
extern "C" void     CL_CDECL CL_Fx_EndSlashTrail(uint32_t handle);
extern "C" void     CL_CDECL CL_Fx_CreateSoulCrest(void* actor_obj);
extern "C" void     CL_CDECL CL_Fx_SpawnLandDust(const float* pos4);
extern "C" void     CL_CDECL CL_Fx_SpawnShockwave(const float* pos4);

// ---------------------------------------------------------------------------
// 0x0047da30 FUN_0047da30 (CL_Actor_GetBySlot)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" uint8_t* CL_CDECL CL_Actor_GetBySlot(uint32_t slot_idx) {
  return menu_slot_u8(0x00ad2e58U) + static_cast<size_t>(slot_idx) * 0x12a4U;
}

// ---------------------------------------------------------------------------
// 0x0047d930 FUN_0047d930 (CL_Player_LoadMoveParams)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Player_LoadMoveParams(void) {
  const uint8_t alt = mc_u8()[0x0e];
  const uint32_t* src = (alt == 0U) ? kMoveParamSet0 : kMoveParamSet1;
  memcpy(menu_slot_u8(0x00ad53a0U), src, 52U * 4U);
}

// ---------------------------------------------------------------------------
// 0x0047daf0 FUN_0047daf0 (CL_Player_GetStickYawDiff)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" float CL_CDECL CL_Player_GetStickYawDiff(const void* actor_obj, int32_t want_abs) {
  const uint8_t* act = static_cast<const uint8_t*>(actor_obj);
  float d = wrap_pi_local(rd_f32(act, 0x1e60U) - rd_f32(act, 0x744U));
  // 0x0047db3b..0x0047db81 corrects either sign after the first wrap.
  const float magnitude = CL_Math_Fabs(d);
  if (magnitude > kPi) {
    d = d > 0.0f ? magnitude - kTwoPi : kTwoPi - magnitude;
  }
  return want_abs ? CL_Math_Fabs(d) : d;
}

// ---------------------------------------------------------------------------
// 0x0047dbb0 FUN_0047dbb0 (CL_Player_IsButtonEnabled)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" uint32_t CL_CDECL CL_Player_IsButtonEnabled(uint32_t btn_slot, int32_t min_level) {
  const uint32_t held = CL_GLOBAL_VAR(uint32_t, g_PadButtonsHeld, 0x00ad6414);
  if ((held & 0x00200000U) != 0U) return 1U;
  const uint8_t* mc = mc_u8();
  const uint32_t shift = (btn_slot & 7U) * 4U;
  if (((rd_u32(mc, 0x34U) >> shift) & 8U) != 0U) return 1U;
  if (static_cast<uint32_t>(mc[0x06]) == btn_slot || static_cast<uint32_t>(mc[0x07]) == btn_slot) {
    const int32_t lv = static_cast<int32_t>((rd_u32(mc, 0x28U) >> shift) & 0x0fU);
    if (lv >= min_level) return 1U;
  }
  return 0U;
}

// ---------------------------------------------------------------------------
// 0x0047ef50 FUN_0047ef50 (CL_Player_ZeroVel)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Player_ZeroVel(void* actor_obj) {
  uint8_t* act = static_cast<uint8_t*>(actor_obj);
  wr_u32(act, 0x1f4U, 0U);
  wr_u32(act, 0x1f8U, 0U);
  wr_u32(act, 0x1fcU, 0U);
  wr_u32(act, 0x204U, 0U);
  wr_u32(act, 0x208U, 0U);
  wr_u32(act, 0x20cU, 0U);
  wr_u32(act, 0x210U, 0U);
  wr_u32(act, 0x200U, 0U);
}

// ---------------------------------------------------------------------------
// 0x0047ef90 FUN_0047ef90 (CL_Player_LerpYaw)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Player_LerpYaw(void* actor_obj, float target_yaw, float step) {
  uint8_t* act = static_cast<uint8_t*>(actor_obj);
  float cur = rd_f32(act, 0x1dd4U);
  float diff = target_yaw - cur;
  if (diff <= 0.0f) {
    if (CL_Math_Fabs(diff) > kPi) {
      diff = kTwoPi - CL_Math_Fabs(diff);
    }
  } else {
    if (CL_Math_Fabs(diff) > kPi) {
      diff = -(kTwoPi - CL_Math_Fabs(diff));
    }
  }
  if (CL_Math_Fabs(diff) < step) {
    wr_f32(act, 0x1dd4U, target_yaw);
    return;
  }
  cur += (diff >= 0.0f) ? step : -step;
  wr_f32(act, 0x1dd4U, wrap_pi_local(cur));
}

// ---------------------------------------------------------------------------
// 0x0047f0d0 FUN_0047f0d0 (CL_Player_LerpFloatWrapPi)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Player_LerpFloatWrapPi(float* yaw4, float target_yaw, float step) {
  float cur = yaw4[1];
  float diff = target_yaw - cur;
  if (diff <= 0.0f) {
    if (CL_Math_Fabs(diff) > kPi) {
      diff = kTwoPi - CL_Math_Fabs(diff);
    }
  } else {
    if (CL_Math_Fabs(diff) > kPi) {
      diff = -(kTwoPi - CL_Math_Fabs(diff));
    }
  }
  if (CL_Math_Fabs(diff) < step) {
    yaw4[1] = target_yaw;
    return;
  }
  cur += (diff >= 0.0f) ? step : -step;
  yaw4[1] = wrap_pi_local(cur);
}

// ---------------------------------------------------------------------------
// 0x0047e8c0 FUN_0047e8c0 (CL_Player_ResetComboState)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Player_ResetComboState(void* actor_obj) {
  uint8_t* act = static_cast<uint8_t*>(actor_obj);
  wr_u32(act, 0x0b4U, 0U);
  wr_u32(act, 0x0b8U, 0U);
  act[0x18f]  = 0U;
  wr_u16(act, 0x1e3cU, 0U);
  act[0x1df9] = 0xffU;
  act[0x1dfb] = 0U;
}

// ---------------------------------------------------------------------------
// 0x0047e8f0 FUN_0047e8f0 (CL_Player_StepVel)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Player_StepVel(void* actor_obj) {
  uint8_t* act = static_cast<uint8_t*>(actor_obj);
  float* vel = reinterpret_cast<float*>(act + 0x1f4U);
  float* acc = reinterpret_cast<float*>(act + 0x204U);
  CL_Vec4_AddProxy(vel, vel, acc);

  float inc[4];
  if (act[0x1df6] == 1U) {
    CL_Vec4_Copy(inc, vel);
  } else {
    float av[4];
    CL_Vec4_Abs(av, vel);
    CL_Vec4_MulProxy(inc, av, reinterpret_cast<const float*>(act + 0x234U));
    CL_Vec4_ScaleProxy(inc, inc, 0.3f);
    // Original 0x0047e95a..0x0047e969: zero local_c (inc[1]) and local_4 (inc[3])
    inc[1] = 0.0f;
    inc[3] = 0.0f;
    CL_Vec4_AddProxy(inc, inc, vel);
  }
  float* pos = reinterpret_cast<float*>(act + 0x750U);
  CL_Vec4_AddProxy(pos, pos, inc);
  pos[3] = 1.0f;
}

// ---------------------------------------------------------------------------
// 0x0047e9c0 FUN_0047e9c0 (CL_Player_ApplyVelFromYaw)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Player_ApplyVelFromYaw(void* actor_obj) {
  uint8_t* act = static_cast<uint8_t*>(actor_obj);
  const uint32_t uVar1 = rd_u32(act, 0x208U);
  const uint32_t uVar2 = rd_u32(act, 0x1f8U);
  float fVar5 = rd_f32(act, 0x1dd4U) + 3.1415927f;
  const uint32_t uVar3 = rd_u32(act, 0x210U);
  const uint32_t uVar4 = rd_u32(act, 0x200U);
  if (fVar5 <= 3.1415927f) {
    if (fVar5 < -3.1415927f) {
      fVar5 = fVar5 + 3.1415927f + 3.1415927f;
    }
  } else {
    fVar5 = (fVar5 - 3.1415927f) - 3.1415927f;
  }
  float dir[4];
  CL_Vec4_FromYawXZ(dir, fVar5);
  CL_Vec3_ScaleKeepW(reinterpret_cast<float*>(act + 0x204U), dir, rd_f32(act, 0x210U));
  CL_Vec3_ScaleKeepW(reinterpret_cast<float*>(act + 0x1f4U), dir, rd_f32(act, 0x200U));
  wr_u32(act, 0x208U, uVar1);
  wr_u32(act, 0x210U, uVar3);
  wr_u32(act, 0x1f8U, uVar2);
  wr_u32(act, 0x200U, uVar4);
  CL_Player_StepVel(actor_obj);
}

// ---------------------------------------------------------------------------
// 0x0047eab0 FUN_0047eab0 (CL_Player_ApplyVelThunk)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Player_ApplyVelThunk(void* actor_obj) {
  CL_Player_ApplyVelFromYaw(actor_obj);
}

// ---------------------------------------------------------------------------
// 0x0047eac0 FUN_0047eac0 (CL_Player_StepTurnVel)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Player_StepTurnVel(void* actor_obj, float frames, float dist) {
  uint8_t* act = static_cast<uint8_t*>(actor_obj);
  const float acc_z = -((dist + dist) / ((frames + 1.0f) * frames));
  float yaw = rd_f32(act, 0x1dd4U) + 3.1415927f;
  if (yaw <= 3.1415927f) {
    if (yaw < -3.1415927f) yaw += 6.2831855f;
  } else {
    yaw -= 6.2831855f;
  }
  float dir[4];
  CL_Vec4_FromYawXZ(dir, yaw);
  CL_Vec3_ScaleKeepW(reinterpret_cast<float*>(act + 0x204U), dir, acc_z);
  CL_Vec3_ScaleKeepW(reinterpret_cast<float*>(act + 0x1f4U), dir, -(acc_z * frames));
  wr_f32(act, 0x210U, acc_z);
  wr_f32(act, 0x200U, -(acc_z * frames));
}

// ---------------------------------------------------------------------------
// 0x0047ec60 FUN_0047ec60 (CL_Player_ImpulseMoveIdx)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Player_ImpulseMoveIdx(void* actor_obj, int32_t idx) {
  uint8_t* act = static_cast<uint8_t*>(actor_obj);
  const uint8_t* mgr = cl_ptr32_decode<uint8_t>(*reinterpret_cast<const uint32_t*>(menu_slot_u8(0x00ad62b8U)));
  const uint8_t* entry = nullptr;
  if (mgr) {
    const uint8_t* tbl = cl_ptr32_decode<uint8_t>(rd_u32(mgr, 0x14U));
    if (tbl) entry = tbl + static_cast<size_t>(idx) * 0x10U;
  }
  float yaw = rd_f32(act, 0x1dd4U) + 3.1415927f;
  if (yaw <= 3.1415927f) {
    if (yaw < -3.1415927f) yaw += 6.2831855f;
  } else {
    yaw -= 6.2831855f;
  }
  float dir[4];
  CL_Vec4_FromYawXZ(dir, yaw);
  wr_u32(act, 0x204U, 0U);
  wr_u32(act, 0x208U, 0U);
  wr_u32(act, 0x20cU, 0U);
  wr_u32(act, 0x210U, 0U);
  if (entry) {
    CL_Vec3_ScaleKeepW(reinterpret_cast<float*>(act + 0x1f4U), dir, rd_f32(entry, 8U));
    wr_f32(act, 0x208U, rd_f32(entry, 0U));
    wr_f32(act, 0x1f8U, rd_f32(entry, 4U));
  }
}

// ---------------------------------------------------------------------------
// 0x0047f210 FUN_0047f210 (CL_Player_CheckFootGround)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" uint32_t CL_CDECL CL_Player_CheckFootGround(const void* actor_obj) {
  const uint8_t* act = static_cast<const uint8_t*>(actor_obj);
  const uint8_t* desc = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x1dc8U));
  const int32_t cnt = static_cast<int8_t>(desc[0x40]);
  const uint32_t* probes = cl_ptr32_decode<uint32_t>(rd_u32(desc, 0x44U));
  const float thresh = rd_f32(act, 0x240U) - 3.0f;
  for (int32_t i = 0; i < cnt; ++i) {
    const uint32_t rec = probes[i];
    const uint32_t bone_idx = (rec >> 24U) & 0xffU;
    const uint8_t* bone = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x2e4U + bone_idx * 4U));
    CL_TempMat_Load(reinterpret_cast<const float*>(bone + 0xc0U));
    float loc[4], world[4];
    CL_Color_UnpackSignedBytesToVec4(loc, rec);
    CL_TempMat_TransformVec3Mat(world, loc);
    if (world[1] > thresh) {
      return 1U;
    }
  }
  return 0U;
}

// ---------------------------------------------------------------------------
// 0x0047f2e0 FUN_0047f2e0 (CL_Player_CheckProbeGround)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" uint32_t CL_CDECL CL_Player_CheckProbeGround(const void* actor_obj, const uint32_t* probe) {
  const uint8_t* act = static_cast<const uint8_t*>(actor_obj);
  const float thresh = rd_f32(act, 0x240U) - 3.0f;
  const uint32_t bone_idx = (probe[0] >> 24U) & 0xffU;
  const uint8_t* bone = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x2e4U + bone_idx * 4U));
  CL_TempMat_Load(reinterpret_cast<const float*>(bone + 0xc0U));
  float loc[4], world[4];
  CL_Color_UnpackSignedBytesToVec4(loc, probe[0]);
  CL_TempMat_TransformVec3Mat(world, loc);
  return (world[1] > thresh) ? 1U : 0U;
}

// ---------------------------------------------------------------------------
// 0x0047f360 FUN_0047f360 (CL_Player_CheckLandingAllFeet)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" uint32_t CL_CDECL CL_Player_CheckLandingAllFeet(const void* actor_obj) {
  const uint8_t* act = static_cast<const uint8_t*>(actor_obj);
  const uint8_t* desc = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x1dc8U));
  const int32_t start_i = static_cast<int8_t>(desc[0x40]);
  const int32_t cnt = static_cast<int8_t>(desc[0x41]);
  const uint32_t* probes = cl_ptr32_decode<uint32_t>(rd_u32(desc, 0x44U));
  const float thresh = rd_f32(act, 0x240U) - 3.0f;
  if (cnt <= 0) return 0U;
  for (int32_t i = 0; i < cnt; ++i) {
    const uint32_t rec = probes[start_i + i];
    const uint32_t bone_idx = (rec >> 24U) & 0xffU;
    const uint8_t* bone = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x2e4U + bone_idx * 4U));
    CL_TempMat_Load(reinterpret_cast<const float*>(bone + 0xc0U));
    float loc[4], world[4];
    CL_Color_UnpackSignedBytesToVec4(loc, rec);
    CL_TempMat_TransformVec3Mat(world, loc);
    if (world[1] > thresh) return 1U;
  }
  return 0U;
}

// ---------------------------------------------------------------------------
// 0x0047fa90 FUN_0047fa90 (CL_Player_CheckFall)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" uint32_t CL_CDECL CL_Player_CheckFall(void* actor_obj) {
  uint8_t* act = static_cast<uint8_t*>(actor_obj);
  // 0x0047fa90: threshold 0x591730 = 3.0f, transition to state 9 (0x0047d3c0 / 0x0047d390)
  if ((rd_f32(act, 0x240U) - rd_f32(act, 0x754U)) > 3.0f) {
    extern void CL_CDECL CL_Actor_SetState(void*, uint8_t);
    CL_Actor_SetState(act, 9U);
    return 1U;
  }
  return 0U;
}

// ---------------------------------------------------------------------------
// 0x0047fa20 FUN_0047fa20 (CL_Player_CheckAttackTrigger)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" uint32_t CL_CDECL CL_Player_CheckAttackTrigger(void* actor_obj) {
  uint8_t* act = static_cast<uint8_t*>(actor_obj);
  const uint16_t cid = rd_u16(act, 0x1ceU);
  if (cid == 0U) {
    extern uint32_t CL_CDECL CL_Player_TryGroundSpecialInput(void* actor_obj);
    return CL_Player_TryGroundSpecialInput(act);
  }
  return 0U;
}

// ---------------------------------------------------------------------------
// 0x0047fb00 FUN_0047fb00 (CL_Player_IsLowHp)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" uint32_t CL_CDECL CL_Player_IsLowHp(const void* actor_obj) {
  return (rd_u16(actor_obj, 0x1e02U) > 10U) ? 1U : 0U;
}

extern "C" uint32_t CL_CDECL CL_Player_CheckDirPadOrJump(void* actor_obj);

// ---------------------------------------------------------------------------
// 0x0047fc60 FUN_0047fc60 (CL_Player_CheckQuickTurn)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" uint32_t CL_CDECL CL_Player_CheckQuickTurn(void* actor_obj) {
  uint8_t* act = static_cast<uint8_t*>(actor_obj);
  const int16_t stick = rd_i16(act, 0x1e5cU);
  if (stick == -1) return 0U;
  const uint32_t held = rd_u32(act, 0x1e6cU);
  const uint16_t lock_btn = cfg_btn_mask(0x0cU);
  if ((held & lock_btn) == 0U) return 0U;
  if (act[0x1df6] != 0U) return 0U;
  const uint32_t trig = rd_u32(act, 0x1e74U);
  const uint16_t jump_btn = cfg_btn_mask(0x04U);
  if ((trig & jump_btn) == 0U) return 0U;

  int32_t oct;
  if ((held & 0xf000U) != 0U) {
    // 0x0047fcc7..0x0047fcf7 stores and reloads the shifted byte.
    oct = static_cast<uint8_t>(static_cast<int32_t>(stick) >> 5);
  } else {
    int32_t q = ((static_cast<int32_t>(stick) + 0x10) >> 5) & 0xff;
    oct = (q % 0xff) & 7;
  }
  extern void CL_CDECL CL_Actor_SetState(void*, uint8_t);
  switch (oct) {
    case 0:
      act[0x1e1c] = 1U; act[0x1e1e] = 0U; act[0x1e1d] = 0U;
      CL_Actor_SetState(act, 8U);
      return 1U;
    case 1: case 2: case 3:
      act[0x1e1c] = 2U; act[0x1e1e] = 0U; act[0x1e1d] = 0U;
      CL_Actor_SetState(act, 8U);
      return 1U;
    case 4:
      act[0x1e1c] = 3U; act[0x1e1e] = 0U; act[0x1e1d] = 0U;
      CL_Actor_SetState(act, 8U);
      return 1U;
    case 5: case 6: case 7:
      act[0x1e1e] = 0U; act[0x1e1d] = 0U; act[0x1e1c] = 0U;
      CL_Actor_SetState(act, 8U);
      return 1U;
    default:
      CL_Actor_SetState(act, 4U);
      return 1U;
  }
}

// ---------------------------------------------------------------------------
// 0x0047fb50 FUN_0047fb50 (CL_Player_CheckDirPad)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" uint32_t CL_CDECL CL_Player_CheckDirPad(void* actor_obj) {
  uint8_t* act = static_cast<uint8_t*>(actor_obj);
  const int16_t stick = rd_i16(act, 0x1e5cU);
  if (stick == -1) return 0U;
  const uint32_t held = rd_u32(act, 0x1e6cU);
  if ((held & cfg_btn_mask(0x0cU)) == 0U) return 0U;
  if (act[0x1df6] != 0U) return 0U;
  const uint32_t trig = rd_u32(act, 0x1e74U);
  if ((trig & cfg_btn_mask(0x04U)) == 0U) return 0U;
  int32_t oct;
  if ((held & 0xf000U) != 0U) {
    // 0x0047fbd5..0x0047fbdd stores and reloads the shifted byte.
    oct = static_cast<uint8_t>(static_cast<int32_t>(stick) >> 5);
  } else {
    int32_t q = ((static_cast<int32_t>(stick) + 0x10) >> 5) & 0xff;
    oct = (q % 0xff) & 7;
  }
  switch (oct) {
    case 0:
      wr_u16(act, 0x1e0U, 1U);
      return 1U;
    case 1: case 2: case 3:
      wr_u16(act, 0x1e0U, 2U);
      return 1U;
    case 4:
      wr_u16(act, 0x1e0U, 3U);
      return 1U;
    case 5: case 6: case 7:
      wr_u16(act, 0x1e0U, 0U);
      return 1U;
    default:
      return 0U;
  }
}

// 0x0047fb20 FUN_0047fb20 (CL_Player_CheckDirPadOrJump)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Player_CheckDirPadOrJump(void* actor_obj) {
  uint8_t* act = static_cast<uint8_t*>(actor_obj);
  act[0x1e1c] = act[0x1e0];
  act[0x1e1e] = 0U;
  act[0x1e1d] = 0U;
  extern void CL_CDECL CL_Actor_SetState(void*, uint8_t);
  CL_Actor_SetState(act, 8U);
  return 1U;
}

// ---------------------------------------------------------------------------
// 0x0047f670 FUN_0047f670 (CL_Player_CheckJumpButton)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" uint32_t CL_CDECL CL_Player_CheckJumpButton(void* actor_obj) {
  uint8_t* act = static_cast<uint8_t*>(actor_obj);
  if (act[0x1df6] != 0U) return 0U;
  const uint32_t trig = rd_u32(act, 0x1e74U);
  if ((trig & cfg_btn_mask(0x04U)) == 0U) return 0U;
  if ((CL_GLOBAL_VAR(uint32_t, g_PadButtonsPrev, 0x00ad6418) & 0x08000000U) == 0U) {
    if (CL_Player_CheckQuickTurn(act) != 0U) return 1U;
  }
  extern void CL_CDECL CL_Actor_SetState(void*, uint8_t);
  CL_Actor_SetState(act, 4U);
  return 1U;
}

// ---------------------------------------------------------------------------
// 0x0047f440 FUN_0047f440 (CL_Player_CheckMoveTransition)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" uint32_t CL_CDECL CL_Player_CheckMoveTransition(void* actor_obj) {
  uint8_t* act = static_cast<uint8_t*>(actor_obj);
  memcpy(pwork_u8(0x00681578U), act + 0x224U, 16U);
  const float da = CL_Player_GetStickYawDiff(act, 0);
  if (rd_i16(act, 0x1e5cU) == -1) return 0U;
  if (act[0x1df6] != 0U) return 0U;
  extern void CL_CDECL CL_Actor_SetState(void*, uint8_t);
  if (act[0x1e11] != 0U) {
    CL_Actor_SetState(act, 2U);
    return 1U;
  }
  if (CL_Math_Fabs(da) <= kPiDiv4) {
    CL_Actor_SetState(act, 3U);
    return 1U;
  }
  CL_Actor_SetState(act, 1U);
  wr_u32(act, 0x1dd4U, rd_u32(act, 0x1e60U));
  const uint8_t n = menu_slot_u8(0x00ad53a0U)[1];
  // 0x0047f503..0x0047f515 divides by the configured byte without a fallback.
  wr_f32(act, 0x1dd8U, da / static_cast<float>(n));
  wr_u16(act, 0x1dcU, n);
  return 1U;
}

// ---------------------------------------------------------------------------
// 0x0047f540 FUN_0047f540 (CL_Player_CheckRunSteer)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" uint32_t CL_CDECL CL_Player_CheckRunSteer(void* actor_obj) {
  uint8_t* act = static_cast<uint8_t*>(actor_obj);
  if (act[0x1df6] != 0U) return 0U;
  if (rd_i16(act, 0x1e5cU) == -1) return 0U;
  float da = rd_f32(act, 0x1e60U) - rd_f32(act, 0x744U);
  if (da <= 3.1415927f) {
    if (da < -3.1415927f) da += 6.2831855f;
  } else {
    da -= 6.2831855f;
  }
  const float abs_da = CL_Math_Fabs(da);
  extern void CL_CDECL CL_Actor_SetState(void*, uint8_t);
  if (abs_da >= kPi8Lo && act[0x1e0e] != 4U) {
    if (abs_da >= 1.5707964f) {
      CL_Actor_SetState(act, 1U);
    } else {
      CL_Actor_SetState(act, 1U);
    }
    wr_f32(act, 0x1dd4U, rd_f32(act, 0x1e60U));
    const uint8_t* desc = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x1dc8U));
    // 0x0047f5ef..0x0047f5fd reads and divides by the descriptor byte directly.
    const uint8_t n = desc[0];
    wr_f32(act, 0x1dd8U, da / static_cast<float>(n));
    wr_u16(act, 0x1dcU, n);
    return 1U;
  }
  CL_Actor_SetState(act, (act[0x1e0e] != 0U) ? 2U : 3U);
  return 1U;
}

// ---------------------------------------------------------------------------
// 0x0047e810 FUN_0047e810 (CL_Actor_SetState)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Actor_SetState(void* actor_obj, uint8_t new_state) {
  uint8_t* act = static_cast<uint8_t*>(actor_obj);
  const uint8_t* desc = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x1dc8U));

  const uint16_t cid = rd_u16(act, 0x1ceU);
  if (cid == 0x35U || cid == 0x40U) {
    wr_u32(act, 0x748U, 0U);
  }
  const uint8_t old_state = act[0x1df7];
  act[0x1df8] = old_state;
  act[0x1df4] = static_cast<uint8_t>(act[0x1df4] + 1U);
  act[0x1df7] = new_state;
  act[0x1db]  = 0U;
  act[0x1da]  = 0U;
  act[0x1d9]  = 0U;
  wr_u16(act, 0x1e2U, 0U);
  wr_u16(act, 0x1e0U, 0U);
  wr_u16(act, 0x1deU, 0U);
  if (act[0x1e27] != 0U) {
    wr_u16(act, 0x1dfeU, 0U);
    const uint8_t* st = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x1e2cU));
    wr_u16(act, 0x1e00U, rd_u16(st, 2U)); // 0x0047e88d..0x0047e897
  }

  // 0x0047e89e..0x0047e8ae directly calls the state-entry table.
  const uint32_t* tbl_enter = desc ? cl_ptr32_decode<uint32_t>(rd_u32(desc, 0x58U)) : nullptr;
  if (tbl_enter && new_state < 18U) {
    CLPlayerStateFn fn = reinterpret_cast<CLPlayerStateFn>(cl_ptr32_decode<void>(tbl_enter[new_state]));
    if (fn) fn(act);
  }
}

extern "C" uint32_t CL_CDECL CL_Player_CheckLegionSp(void* actor_obj, int32_t mode, uint32_t slot_id);

// ---------------------------------------------------------------------------
// 0x0047e230 FUN_0047e230 (CL_Player_TryAutoLockOn)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" uint32_t CL_CDECL CL_Player_TryAutoLockOn(void* actor_obj) {
  uint8_t* act = static_cast<uint8_t*>(actor_obj);
  const int8_t slot = static_cast<int8_t>(act[0x21]);
  const uint8_t bit = static_cast<uint8_t>(1U << slot);
  uint8_t& flag = *menu_slot_u8(0x00ad2eafU);
  if ((flag & bit) == 0U) return 0U;
  flag &= static_cast<uint8_t>(~bit);
  wr_f32(act, 0x744U, rd_f32(CL_GLOBAL_PTR(uint32_t, g_Player0Buf, 0x00ad9f28), 0x744U));
  act[0x1df9] = 5U;
  CL_Actor_SetState(act, 0x10U);
  return 1U;
}

// ---------------------------------------------------------------------------
// 0x00452fd0 FUN_00452fd0 (CL_Player_CheckChargeRelease)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" uint32_t CL_CDECL CL_Player_CheckChargeRelease(void* actor_obj) {
  uint8_t* act = static_cast<uint8_t*>(actor_obj);
  if (rd_i16(act, 0x1e0cU) <= 0) return 0U;
  if (CL_Player_IsButtonEnabled(0, 2) == 0U) return 0U;
  if (act[0x1df6] != 0U) return 0U;
  const uint8_t st = act[0x1df7];
  if (st == 0x10U || st == 0x0fU || st == 8U) return 0U;
  if ((rd_u32(act, 0x1e6cU) & cfg_btn_mask(0x00U)) != 0U) return 0U;
  if (static_cast<int8_t>(*menu_slot_u8(0x00ad2ecbU)) < 0x1e) return 0U;
  act[0x1df9] = 0x16U;
  CL_Actor_SetState(act, 0x10U);
  return 1U;
}

// ---------------------------------------------------------------------------
// 0x0047aaf0 FUN_0047aaf0 (CL_Player_UpdateDashAndCharge)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" uint32_t CL_CDECL CL_Player_UpdateDashAndCharge(void* actor_obj) {
  uint8_t* act = static_cast<uint8_t*>(actor_obj);
  uint8_t& dash_win = *menu_slot_u8(0x00ad2e99U);
  uint8_t& dash_rel = *menu_slot_u8(0x00ad2e9aU);
  uint8_t& dash_ok  = *menu_slot_u8(0x00ad2e98U);
  if (rd_i16(act, 0x1e5cU) == -1) {
    if (dash_win < 4U) ++dash_win;
    dash_rel = 4U;
  } else {
    if (dash_rel > 0U) {
      --dash_rel;
    } else if (dash_win > 0U) {
      --dash_win;
    }
  }
  dash_ok = (dash_rel < 3U && dash_win > 0U) ? 1U : 0U;

  uint8_t& chg_jump = *menu_slot_u8(0x00ad2eb0U);
  if ((rd_u32(act, 0x1e6cU) & cfg_btn_mask(0x02U)) != 0U) {
    if (chg_jump < 0x1eU) ++chg_jump;
  } else {
    chg_jump = 0U;
  }

  uint8_t& chg_atk = *menu_slot_u8(0x00ad2ecbU);
  if ((rd_u32(act, 0x1e6cU) & cfg_btn_mask(0x00U)) != 0U) {
    // 0x0047aba0..0x0047aba2 uses signed jge on the charge byte.
    if (static_cast<int8_t>(chg_atk) < 0x1e) ++chg_atk;
  } else {
    CL_Player_CheckChargeRelease(act);
    chg_atk = 0U;
  }

  if (rd_i16(act, 0x1ceU) == 0 && mc_u8()[0x06U + *menu_slot_u8(0x00ad2e92U)] == 2U) {
    const uint8_t f9f = *menu_slot_u8(0x00ad2e9fU);
    if (f9f == 1U) act[0x1e11] = 1U;
    if (f9f == 0U) {
      const uint32_t trig = rd_u32(act, 0x1e74U);
      const uint32_t held = rd_u32(act, 0x1e6cU);
      // 0x0047ac12 compares the entire 16-bit gate.
      if ((trig & cfg_btn_mask(0x02U)) != 0U && rd_u16(menu_slot_u8(0x00ad2e8eU), 0U) == 0U) {
        *menu_slot_u8(0x00ad2e97U) = 0U;
        wr_u16(menu_slot_u8(0x00ad2e8eU), 0U, 1U);
        ++(*menu_slot_u8(0x00ad2e90U));
        return 1U;
      }
      if ((held & cfg_btn_mask(0x02U)) == 0U) return 0U;
      if (chg_jump < 0x1eU) return 0U;
      if (act[0x1df7] == 0x10U) return 0U;
      if (act[0x1df6] == 0U && rd_i16(mc_u8(), 0x14U) > 0) {
        act[0x1df9] = 2U;
        CL_Actor_SetState(act, 0x10U);
        return 1U;
      }
    }
    chg_jump = 0U;
  }
  return 0U;
}

// ---------------------------------------------------------------------------
// 0x0047b5d0 FUN_0047b5d0 (CL_Player_TickTargetAndComboBtn)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Player_TickTargetAndComboBtn(void* actor_obj, void* work_pos) {
  uint8_t* act = static_cast<uint8_t*>(actor_obj);
  if (rd_i16(act, 0x1e0cU) <= 0) return;
  if (act[0x1df7] == 0x11U && work_pos) {
    static_cast<uint8_t*>(work_pos)[0x47] = 0U;
  }
  if (work_pos) {
    int16_t t = rd_i16(work_pos, 0x3cU);
    if (t > 0) wr_i16(work_pos, 0x3cU, static_cast<int16_t>(t - 1));
  }
  float& sw1 = *reinterpret_cast<float*>(pwork_u8(0x00681560U));
  if (sw1 > 0.0f) {
    sw1 -= 1.0f;
    if (sw1 < 0.0f) sw1 = 0.0f;
  }
  const uint32_t trig = rd_u32(act, 0x1e74U);
  const uint8_t* mc = mc_u8();
  if ((trig & cfg_btn_mask(0x0eU)) != 0U && mc[0x04] > 0U) {
    if (sw1 == 0.0f) {
      *menu_slot_u8(0x00ad2e9bU) ^= 1U;
      sw1 = 10.0f;
    }
    if (work_pos && static_cast<const uint8_t*>(work_pos)[0x39] == 1U) {
      const uint8_t leg = mc[0x06U + static_cast<const uint8_t*>(work_pos)[0x3a]];
      const uint8_t stance = *menu_slot_u8(0x00ad2e9bU);
      uint32_t bid = 0U;
      if (leg == 0U) bid = (stance == 0U) ? 0x23U : 0x24U;
      else if (leg == 2U && stance != 0U) bid = 0x27U;
      else if (leg == 4U && stance != 0U) bid = 0x2cU;
      if (bid != 0U) CL_Gcs_QueueBanner(bid);
    }
  }
  float& sw2 = *reinterpret_cast<float*>(pwork_u8(0x0068155cU));
  if (sw2 > 0.0f) {
    sw2 -= 1.0f;
    if (sw2 < 0.0f) sw2 = 0.0f;
  }
  if ((trig & cfg_btn_mask(0x0aU)) != 0U && mc[0x04] >= 2U && sw2 == 0.0f) {
    mc_u8()[0x02] = static_cast<uint8_t>((mc[0x02] + 1U) & 1U);
    CL_Sound_PlaySe(0x800, -1, -1, -1);
    sw2 = 10.0f;
  }
  act[0x1e11] = ((rd_u32(act, 0x1e6cU) & cfg_btn_mask(0x0cU)) != 0U) ? 1U : 0U;
  CL_Player_UpdateDashAndCharge(act);
}

// ---------------------------------------------------------------------------
// 0x0047b7a0 FUN_0047b7a0 (CL_Player_CheckLockOnTurn)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" uint32_t CL_CDECL CL_Player_CheckLockOnTurn(void* actor_obj, const void* work_pos) {
  uint8_t* act = static_cast<uint8_t*>(actor_obj);
  uint8_t* tgt = reinterpret_cast<uint8_t*>(CL_Handle_Resolve(rd_u32(work_pos, 0x48U)));
  if (!tgt) return 0U; // 0x47b7b7: test %edi,%edi; je 0x47b93b
  if (act[0x1e11] == 0U || act[0x1df6] != 0U || act[0x1df7] > 3U) return 0U;

  if (CL_Camera_AreActorsOutsideRadii(act, tgt) == 0U) {
    return 0U;
  }
  float dvec[4];
  CL_Vec4_SubProxy(dvec, reinterpret_cast<const float*>(act + 0x750U),
                   reinterpret_cast<const float*>(tgt + 0x750U));
  dvec[1] = 0.0f;
  float aim = CL_Vec3_Atan2XZ(dvec);
  if (aim < -3.1415927f) aim = -3.1415927f;
  else if (aim > 3.1415927f) aim = 3.1415927f;

  float da = aim - rd_f32(act, 0x744U);
  if (da <= 3.1415927f) {
    if (da < -3.1415927f) da += 6.2831855f;
  } else {
    da -= 6.2831855f;
  }
  if (CL_Math_Fabs(da) <= kPi8) {
    wr_f32(pwork_u8(0x0068153cU), 0U, 0.0f);
    wr_u16(pwork_u8(0x00681554U), 0U, 0U);
    wr_f32(act, 0x744U, aim);
    wr_f32(act, 0x1dd4U, aim);
    uint8_t* m0 = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x288U));
    // 0x0047b921..0x0047b935 writes through the model pointer unconditionally.
    wr_f32(m0, 0xa8U, aim);
    return 0U;
  }
  const uint8_t* desc = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x1dc8U));
  // 0x0047b8c7..0x0047b8dc reads the descriptor byte and divides directly.
  const uint8_t n = desc[0];
  wr_f32(pwork_u8(0x0068153cU), 0U, da / static_cast<float>(n));
  wr_u16(pwork_u8(0x00681554U), 0U, n);
  CL_Actor_SetState(act, 0x0cU);
  return 1U;
}

// ---------------------------------------------------------------------------
// 0x0047b130 FUN_0047b130 (CL_Player_DeferredLockYawAdjust)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Player_DeferredLockYawAdjust(void* actor_obj) {
  uint8_t* act = static_cast<uint8_t*>(actor_obj);
  uint8_t bl = *menu_slot_u8(0x00ad2eb6U);
  uint8_t* m_pos = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x300U));
  float* cur_p = reinterpret_cast<float*>(menu_slot_u8(0x00ad2eb8U));
  float* cur_y = reinterpret_cast<float*>(menu_slot_u8(0x00ad2ebcU));
  uint8_t* flags = menu_slot_u8(0x00ad2eb3U);

  if (bl != 0U) {
    uint8_t* tgt = reinterpret_cast<uint8_t*>(CL_Handle_Resolve(rd_u32(menu_slot_u8(0x00ad2ea0U), 0U)));
    if (!tgt) { // 0x47b162: test %ebp,%ebp; je 0x47b47a
      bl = 0U;
    } else {
      uint8_t* m_dir = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x2fcU));
      const float base_yaw = CL_Vec3_Atan2XZ(reinterpret_cast<const float*>(m_dir + 0xe0U));
      float dv[4] = {};
      CL_Vec4_SubProxy(dv, reinterpret_cast<const float*>(m_pos + 0xf0U),
                       reinterpret_cast<const float*>(tgt + 0x750U));
      float dyaw = 0.0f;
      float tgt_yaw = 0.0f;
      if (CL_Vec3_LenXZ(dv) < 0.005f) {
        dyaw = *cur_y;
        tgt_yaw = 0.0f;
      } else {
        tgt_yaw = CL_Vec3_Atan2XZ(dv);
        dyaw = tgt_yaw - base_yaw;
        if (dyaw > kPi) dyaw -= kTwoPi;
        else if (dyaw < -kPi) dyaw += kTwoPi;
      }
      if ((*flags & 2U) != 0U) {
        if (dyaw >= -1.55334306f && dyaw <= 1.55334306f) {
          *flags = static_cast<uint8_t>(*flags & 0xfdU);
        }
        dyaw = rd_f32(m_pos, 0x14U);
      } else if (dyaw < -1.6406095f || dyaw > 1.6406095f) {
        *flags = static_cast<uint8_t>(*flags | 2U);
        dyaw = rd_f32(m_pos, 0x14U);
      } else {
        if (dyaw < -1.55334306f) dyaw = -1.55334306f;
        else if (dyaw > 1.55334306f) dyaw = 1.55334306f;
      }
      *cur_y = (dyaw - *cur_y) * 0.2f + *cur_y;
      wr_f32(m_pos, 0x14U, *cur_y);
      wr_f32(m_pos, 0x910U, rd_f32(m_pos, 0x14U));

      float dpitch = 0.0f;
      if (CL_Vec3_LenYZ(dv) < 0.005f) {
        dpitch = *cur_p;
      } else {
        float v1[4] = {};
        CL_TempMat_Identity();
        CL_TempMat_MulRotY(-tgt_yaw);
        CL_TempMat_TransformVec4W(v1, dv);
        const float p1v[4] = { v1[2], -v1[1], 0.0f, 0.0f };
        const float p1 = CL_Vec2_Atan2YX(p1v);
        float v2[4] = {};
        CL_TempMat_Identity();
        CL_TempMat_MulRotY(-base_yaw);
        CL_TempMat_TransformVec4W(v2, reinterpret_cast<const float*>(m_dir + 0xe0U));
        const float p0v[4] = { v2[2], -v2[1], 0.0f, 0.0f };
        const float p0 = CL_Vec2_Atan2YX(p0v);
        dpitch = p1 - p0;
        if (dpitch > kPi) dpitch -= kTwoPi;
        else if (dpitch < -kPi) dpitch += kTwoPi;
      }
      if ((*flags & 3U) != 0U) {
        if (dpitch >= -0.2617994f && dpitch <= 0.2617994f) {
          *flags = static_cast<uint8_t>(*flags & 0xfeU);
        }
        dpitch = rd_f32(m_pos, 0x10U);
      } else if (dpitch < -0.34906584f || dpitch > 0.34906584f) {
        *flags = static_cast<uint8_t>(*flags | 1U);
        dpitch = rd_f32(m_pos, 0x10U);
      } else {
        if (dpitch < -0.2617994f) dpitch = -0.2617994f;
        else if (dpitch > 0.2617994f) dpitch = 0.2617994f;
      }
      *cur_p = (dpitch - *cur_p) * 0.2f + *cur_p;
      wr_f32(m_pos, 0x10U, *cur_p);
      wr_f32(m_pos, 0x90cU, rd_f32(m_pos, 0x10U));
    }
  }

  uint8_t* prev_bl = menu_slot_u8(0x00ad2eb7U);
  uint16_t* blend_cnt = reinterpret_cast<uint16_t*>(menu_slot_u8(0x00ad2eb4U));
  if (*prev_bl != bl) {
    *prev_bl = bl;
    *blend_cnt = 10U;
  }
  if (*blend_cnt != 0U) {
    const float t = 1.0f / static_cast<float>(*blend_cnt);
    *cur_p = (rd_f32(m_pos, 0x10U) - *cur_p) * t + *cur_p;
    *cur_y = (rd_f32(m_pos, 0x14U) - *cur_y) * t + *cur_y;
    wr_f32(m_pos, 0x10U, *cur_p);
    wr_f32(m_pos, 0x90cU, rd_f32(m_pos, 0x10U));
    wr_f32(m_pos, 0x14U, *cur_y);
    wr_f32(m_pos, 0x910U, rd_f32(m_pos, 0x14U));
    *blend_cnt = static_cast<uint16_t>(*blend_cnt - 1U);
  } else if (bl == 0U) {
    *cur_p = rd_f32(m_pos, 0x10U);
    *cur_y = rd_f32(m_pos, 0x14U);
  }
  *menu_slot_u8(0x00ad2eb6U) = 0U;
}

// ---------------------------------------------------------------------------
// 0x0047b950 FUN_0047b950 (CL_Player_TickStateAndIframes)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Player_TickStateAndIframes(void* actor_obj) {
  uint8_t* act = static_cast<uint8_t*>(actor_obj);
  const uint8_t f1f = act[0x1f];
  if ((f1f & 1U) != 0U && *menu_slot_u8(0x00ad638aU) != 0U) {
    const uint32_t fc = CL_GLOBAL_VAR(uint32_t, g_LoopFrameCounter, 0x00afc6b8);
    if (((act[0x1cc] + fc) & 3U) != 0U) {
      act[0x189] = 0xffU;
      act[0x1f] = f1f & 0x7fU;
      return;
    }
  }
  if (act[0x1d3] != 0U) {
    act[0x1f] = f1f & 0x7fU;
    --act[0x1d3];
    act[0x189] = 0xffU;
    act[0x18a] = 0xffU;
    act[0x185] &= 0xfeU;
    CL_Sound_TickActorAnimSe(act);
    return;
  }
  const uint8_t* desc = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x1dc8U));
  act[0x1f] = f1f | 0x80U;
  act[0x189] = 0U;
  // 0x0047b9c5..0x0047b9e3 directly dispatches the state tick.
  const uint32_t* tbl_tick = desc ? cl_ptr32_decode<uint32_t>(rd_u32(desc, 0x5cU)) : nullptr;
  const uint8_t st = act[0x1df7];
  if (tbl_tick && st < 18U) {
    CLPlayerStateFn fn = reinterpret_cast<CLPlayerStateFn>(cl_ptr32_decode<void>(tbl_tick[st]));
    if (fn) fn(act);
  }
  if (act[0x1d4] != 0U) {
    act[0x1d3] = act[0x1d4];
    act[0x1d4] = 0U;
  }
  uint16_t inv = rd_u16(act, 0x1e08U);
  if (inv != 0U) {
    act[0x18a] = 0xffU;
    wr_u16(act, 0x1e08U, static_cast<uint16_t>(inv - 1U));
  } else {
    act[0x18a] = 0U;
  }
  // 0x0047ba25..0x0047ba36 tests AX after ORing the gate word.
  if (*menu_slot_u8(0x00ad6384U) != 0U || rd_u16(menu_slot_u8(0x00ad614cU), 0U) != 0U ||
      (CL_GLOBAL_VAR(uint32_t, g_PadButtonsPrev, 0x00ad6418) & 0x10U) != 0U) {
    act[0x18a] = 0xffU;
  }
  // 0x0047ba4d..0x0047ba4e updates animation sound cues every normal tick.
  CL_Sound_TickActorAnimSe(act);
}

// ---------------------------------------------------------------------------
// 0x0047aca0 FUN_0047aca0 (CL_Player_Tick)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Player_TickInputAndLockOnCursor(void* actor);
extern "C" void CL_CDECL CL_Player_TickCapeMotionLayer(void* actor);
extern "C" void CL_CDECL CL_Player_Tick(void* actor_obj) {
  uint8_t* act = static_cast<uint8_t*>(actor_obj);
  const uint8_t* mc = mc_u8();
  const uint32_t held_g = CL_GLOBAL_VAR(uint32_t, g_PadButtonsHeld, 0x00ad6414);
  if (mc[0x01] != 0U || (held_g & 0x00080000U) != 0U) {
    wr_u16(mc_u8(), 0x14U, rd_u16(mc, 0x16U));
  }
  if ((held_g & 0x00100000U) != 0U) {
    const uint8_t* st_rec = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x1e2cU));
    if (st_rec) wr_u16(act, 0x1e0cU, rd_u16(st_rec, 0U));
  }
  if (act[0x1d8] == 0U) {
    act[0x1d8] = 1U;
    act[0x1e1e] = 0U;
    act[0x1e1d] = 0U;
    act[0x1e1c] = 0U;
  } else if (act[0x1d8] != 1U) {
    return;
  }

  const uint8_t ai_ctrl = mc[0x0d];
  const uint32_t prev_g = CL_GLOBAL_VAR(uint32_t, g_PadButtonsPrev, 0x00ad6418);
  const uint32_t port = act[0x20];
  const uint32_t* p_cur  = CL_GLOBAL_PTR(uint32_t, g_PadBtnCur,     0x00ad9d0c);
  const uint32_t* p_hist = CL_GLOBAL_PTR(uint32_t, g_PadBtnHist1,   0x00ad9d14);
  const uint32_t* p_trig = CL_GLOBAL_PTR(uint32_t, g_PadBtnTrigArr, 0x00ad9cf8);
  const int16_t*  p_ang  = CL_GLOBAL_PTR(int16_t,  g_PadStickAngle, 0x00ad99f8);

  const bool read_pad = (ai_ctrl == 0U) && (((prev_g & 0x0100U) != 0U) || ((prev_g & 0x0200U) == 0U));
  if (read_pad) {
    uint32_t c_val = p_cur[port];
    uint32_t h_val = p_hist[port];
    uint32_t t_val = p_trig[port];
    if (act[0x1d3] != 0U) {
      c_val |= rd_u32(act, 0x1e6cU);
      h_val |= rd_u32(act, 0x1e70U);
      t_val |= rd_u32(act, 0x1e74U);
    }
    wr_u32(act, 0x1e78U, c_val); wr_u32(act, 0x1e6cU, c_val);
    wr_u32(act, 0x1e7cU, h_val); wr_u32(act, 0x1e70U, h_val);
    wr_u32(act, 0x1e80U, t_val); wr_u32(act, 0x1e74U, t_val);
    wr_u16(act, 0x1e5eU, rd_u16(act, 0x1e5cU));
    wr_u32(act, 0x1e60U, rd_u32(act, 0x1e64U));
    wr_i16(act, 0x1e5cU, p_ang[port * 2U + 1U]); // 0x00ad99fa + port*4
  }
  if (ai_ctrl == 0U && (*menu_slot_u8(0x00ad6384U) != 0U || *menu_slot_u8(0x00ad63eaU) == 0U)) {
    wr_u32(act, 0x1e78U, 0U); wr_u32(act, 0x1e6cU, 0U);
    wr_u32(act, 0x1e7cU, 0U); wr_u32(act, 0x1e70U, 0U);
    wr_u32(act, 0x1e80U, 0U); wr_u32(act, 0x1e74U, 0U);
    wr_i16(act, 0x1e5cU, -1);
  }

  // D-pad digital -> 8-way angle synthesis
  if (rd_i16(act, 0x1e5cU) == -1) {
    const uint32_t dpad = rd_u32(act, 0x1e6cU) & 0xf000U;
    switch (dpad) {
      case 0x1000U: wr_i16(act, 0x1e5cU, 0x0000); break;
      case 0x3000U: wr_i16(act, 0x1e5cU, 0x0020); break;
      case 0x2000U: wr_i16(act, 0x1e5cU, 0x0040); break;
      case 0x6000U: wr_i16(act, 0x1e5cU, 0x0060); break;
      case 0x4000U: wr_i16(act, 0x1e5cU, 0x0080); break;
      case 0xc000U: wr_i16(act, 0x1e5cU, 0x00a0); break;
      case 0x8000U: wr_i16(act, 0x1e5cU, 0x00c0); break;
      case 0x9000U: wr_i16(act, 0x1e5cU, 0x00e0); break;
      default: break;
    }
  }

  if (rd_i16(act, 0x1e5cU) != -1) {
    const uint8_t lo = static_cast<uint8_t>((rd_u16(act, 0x1e5cU) & 0xffU) - 0x80U);
    wr_i16(act, 0x1e5cU, static_cast<int16_t>(lo));
  }
  const float cam_yaw = *reinterpret_cast<const float*>(menu_slot_u8(0x00ad2e88U));
  const float world_yaw = wrap_pi_local(
      (static_cast<float>(rd_i16(act, 0x1e5cU)) * kDegStep - kPi) + cam_yaw);
  wr_f32(act, 0x1e60U, world_yaw);

  if (*menu_slot_u8(0x00ad63eaU) == 2U) {
    const uint32_t demo_btn = rd_u32(menu_slot_u8(0x00ad63c4U), 0U) & 0xffffU;
    const uint32_t cur = rd_u32(act, 0x1e6cU);
    const uint32_t hst = rd_u32(act, 0x1e70U);
    const uint32_t tr  = (demo_btn ^ cur) & demo_btn;
    wr_u32(act, 0x1e80U, tr);       wr_u32(act, 0x1e74U, tr);
    wr_u32(act, 0x1e78U, demo_btn); wr_u32(act, 0x1e6cU, demo_btn);
    wr_u32(act, 0x1e7cU, demo_btn | hst); wr_u32(act, 0x1e70U, demo_btn | hst);
    const int16_t d_ang = static_cast<int16_t>(static_cast<int8_t>(*menu_slot_u8(0x00ad63c2U)));
    wr_i16(act, 0x1e5cU, d_ang);
    wr_f32(act, 0x1e60U, static_cast<float>(d_ang) * kDegStep);
  }

  if (rd_u16(act, 0x1ceU) == 1U) {
    // 0x0047b118..0x0047b125: Arcia's input and cape wrap state dispatch.
    CL_Player_TickInputAndLockOnCursor(act);
    CL_Player_TickStateAndIframes(act);
    CL_Player_TickCapeMotionLayer(act);
    return;
  }

  if (*menu_slot_u8(0x00ad6384U) == 0U || rd_i16(act, 0x1e0cU) > 0) {
    CL_Player_TickTargetAndComboBtn(act, menu_slot_u8(0x00ad2e58U));
    CL_Player_CheckLockOnTurn(act, menu_slot_u8(0x00ad2e58U));
    int16_t& g_t = *reinterpret_cast<int16_t*>(pwork_u8(0x00681548U));
    if (g_t > 0) --g_t;

    extern void CL_CDECL CL_Player_SubstateTickDispatch(void*);
    extern void CL_CDECL CL_Player_AssistAndLegionDispatch(void*);
    CL_Player_SubstateTickDispatch(act);
    CL_Player_AssistAndLegionDispatch(act);
    CL_Deferred_QueuePush(CL_Player_DeferredLockYawAdjust, act);
  }
  CL_Player_TickStateAndIframes(act);
}

// ---------------------------------------------------------------------------
// States 0..17 Enter & Tick Handlers
// ---------------------------------------------------------------------------

extern "C" void CL_CDECL CL_Player_ResetAttackSubstateAndInvokeHook(void* actor); // 0x00453d30
extern "C" void CL_CDECL CL_Cam_AddShakeActorPos(void* actor, float amp, int32_t dur); // 0x004e7af0

extern "C" void CL_CDECL CL_Sound_PlayActorBoneSe(uint32_t se_id, void* actor, int32_t bone, uint32_t flags); // 0x004822d0
extern "C" void CL_CDECL CL_Enemy_StepTurnSpeed004552f0(void* actor); // 0x004552f0
extern "C" uint32_t CL_CDECL CL_Player_TrySwordStrike(void* actor, void* unused, uint32_t target); // 0x00454030

// 0x00455280: airborne attack input during Arcia's state 4.
extern "C" uint32_t CL_CDECL CL_Arcia_CheckAirAttack_00455280(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  if (act[0x1df6] != 1U) return 0U;
  const uint32_t* config = CL_GLOBAL_PTR(uint32_t, g_GameConfig, 0x00ad0410);
  if ((rd_u32(act, 0x1e74U) & config[0] & 0xffffU) == 0U) return 0U;
  // 0x0045528d..0x004552d6 selects the attack index by form.
  act[0x1df9] = (*menu_slot_u8(0x00ad2e91U) != 0U) ? 14U : 13U;
  CL_Actor_SetState(act, 16U);
  return 1U;
}

// 0x00454e30: Arcia airborne state tick.
extern "C" void CL_CDECL CL_Arcia_State4Tick_00454e30(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  const uint8_t form = *menu_slot_u8(0x00ad2e91U);
  // 0x00454e3c..0x00454f71 takes the short arc and wraps the resulting yaw.
  float delta = rd_f32(act, 0x1dd0U) - rd_f32(act, 0x744U);
  if (delta > kPi) delta -= kTwoPi;
  else if (delta < -kPi) delta += kTwoPi;
  float yaw = rd_f32(act, 0x744U) + delta * 0.09200000017881393f;
  if (yaw > kPi) yaw -= kTwoPi;
  else if (yaw < -kPi) yaw += kTwoPi;
  wr_f32(act, 0x744U, yaw);
  const uint32_t* config = CL_GLOBAL_PTR(uint32_t, g_GameConfig, 0x00ad0410);
  switch (act[0x1d9]) {
    case 0:
      if (CL_Player_CheckFall(act) != 0U || (act[0x716] & 2U) == 0U) return;
      act[0x1ecc] = 0U;
      CL_Cpc_SetMotionClipBlend(act, form != 0U ? 0x22cU : 0x14U, 10U);
      wr_u32(act, 0x1f8U, rd_u32(menu_slot_u8(form ? 0x00ad5430U : 0x00ad53c8U), 0));
      wr_u32(act, 0x1e8U, rd_u32(act, 0x1f8U));
      wr_u32(act, 0x208U, rd_u32(menu_slot_u8(form ? 0x00ad5434U : 0x00ad53ccU), 0));
      wr_u32(act, 0x1dccU, rd_u32(act, 0x200U));
      wr_u32(act, 0x1ddcU, 0U);
      act[0x1e1e] = 0U; act[0x1e1d] = 5U; act[0x1df6] = 1U; act[0x1d9] = 1U;
      return;
    case 1:
      if (CL_Arcia_CheckAirAttack_00455280(act) != 0U) return;
      if (rd_f32(act, 0x1f8U) < 0.0f) {
        CL_Enemy_StepTurnSpeed004552f0(act);
        CL_Player_ApplyVelFromYaw(act);
        if ((rd_u32(act, 0x1e74U) & config[1] & 0xffffU) != 0U) act[0x1e1e] = 1U;
        return;
      }
      CL_Player_StepVel(act);
      if (rd_f32(act, 0x240U) - 5.0f > rd_f32(act, 0x754U) &&
          (act[0x1e1e] != 0U || (rd_u32(act, 0x1e74U) & config[1] & 0xffffU) != 0U)) {
        act[0x1d9] = 2U;
        return;
      }
      if (CL_Player_CheckFootGround(act) != 0U) CL_Actor_SetState(act, 5U);
      return;
    case 2:
      wr_u16(act, 0x1deU, 0U);
      CL_Cpc_SetMotionClipBlend(act, form != 0U ? 0x214U : 0x228U, 25U);
      CL_Player_ZeroVel(act);
      wr_u32(act, 0x1f8U, rd_u32(menu_slot_u8(form ? 0x00ad5450U : 0x00ad53e8U), 0));
      wr_u32(act, 0x1e8U, rd_u32(act, 0x1f8U));
      wr_u32(act, 0x208U, rd_u32(menu_slot_u8(form ? 0x00ad5454U : 0x00ad53ecU), 0));
      if (rd_i16(act, 0x1e5cU) == -1) {
        wr_u32(act, 0x210U, 0U); wr_u32(act, 0x200U, 0U);
        wr_u32(act, 0x1dd0U, rd_u32(act, 0x744U));
      } else {
        wr_u32(act, 0x200U, rd_u32(menu_slot_u8(form ? 0x00ad5458U : 0x00ad53f0U), 0));
        wr_u32(act, 0x210U, rd_u32(menu_slot_u8(form ? 0x00ad545cU : 0x00ad53f4U), 0));
        wr_u32(act, 0x1dd4U, rd_u32(act, 0x1e60U));
        wr_u32(act, 0x1dd0U, rd_u32(act, 0x1e60U));
      }
      wr_u32(act, 0x1dccU, rd_u32(act, 0x200U)); wr_u32(act, 0x1ddcU, 0U);
      CL_Sound_PlayActorCatSe(5U, 2, reinterpret_cast<const float*>(act + 0x750U), act);
      act[0x1d9] = 3U;
      if (form != 0U && (rd_u32(act, 0x1e74U) & config[0] & 0xffffU) != 0U)
        (void)CL_Player_TrySwordStrike(act, nullptr, 0U);
      [[fallthrough]];
    case 3:
      if (rd_f32(act, 0x1f8U) < 0.0f) {
        CL_Enemy_StepTurnSpeed004552f0(act);
        CL_Player_ApplyVelFromYaw(act);
      } else {
        CL_Player_StepVel(act);
        if (CL_Player_CheckFootGround(act) != 0U) CL_Actor_SetState(act, 5U);
      }
      return;
    default: return;
  }
}

// 0x00456470: attack entry 2's cleanup hook clears its combat and cursor flags.
extern "C" void CL_CDECL CL_Arcia_Attack2Cleanup_00456470(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  wr_u16(act, 0x1e46U, static_cast<uint16_t>(rd_u16(act, 0x1e46U) & 0xfbffU));
  *menu_slot_u8(0x00ad2e9fU) = 0U;
}

extern "C" void CL_CDECL CL_ArciaProjectile_Spawn_004aa120(const void*, const float*, const float*);

// 0x00455f80: Arcia's aimed, repeated-fire attack.
extern "C" void CL_CDECL CL_Arcia_Attack2_00455f80(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  uint8_t* cursor = act + 0x1e88;
  if (act[0x1d9] != 0U && CL_Player_CheckFall(act) != 0U) return;
  switch (act[0x1d9]) {
    case 0:
      act[0x1e47] |= 4U;
      act[0x1df6] = 0U;
      act[0x1e1c] = 0U;
      *menu_slot_u8(0x00ad2e9fU) = 1U;
      wr_u32(act, 0x1c8U, cl_ptr32_encode(reinterpret_cast<void*>(CL_Arcia_Attack2Cleanup_00456470)));
      cursor[0x44] = 0U;
      CL_Cpc_SetMotionClipBlend(act, 0x236U, 15U);
      wr_f32(cursor, 0U, 256.0f);
      wr_f32(cursor, 4U, 140.0f);
      memset(cursor + 8, 0, 24);
      act[0x1d9] = 1U;
      [[fallthrough]];
    case 1:
      act[0x1e11] = 1U;
      if (act[0x716] == 0U) return;
      CL_Cpc_SetMotionClip(act, 0x238U);
      *menu_slot_u8(0x00ad2e9fU) = 2U;
      act[0x1d9] = 2U;
      [[fallthrough]];
    case 2: {
      // 0x00456054..0x00456066 exits aiming when either byte gates it.
      if (*menu_slot_u8(0x00ad2eb0U) == 0U || *menu_slot_u8(0x00ad6384U) != 0U) {
        CL_Cpc_SetMotionClip(act, *menu_slot_u8(0x00ad2e91U) ? 0x23cU : 0x23aU);
        *menu_slot_u8(0x00ad2e9fU) = 0U;
        cursor[0x44] = 0U;
        act[0x1d9] = 3U;
        return;
      }
      act[0x1e11] = 0U;
      float target[4];
      const bool screen_target = rd_u32(cursor, 0x28U) != 0xffffffffU;
      if (screen_target) CL_Gs_ScreenCursorToWorld(target, reinterpret_cast<float*>(cursor));
      else CL_Gs_NdcCursorToWorld(target, reinterpret_cast<float*>(cursor));
      float origin[4];
      memcpy(origin, act + 0x750U, sizeof(origin));
      origin[1] -= 14.0f;
      float delta[4];
      CL_Vec4_SubProxy(delta, origin, target);
      const float yaw = rd_f32(act, 0x744U);
      wr_f32(act, 0x744U, wrap_pi_local(yaw + wrap_pi_local(CL_Vec3_Atan2XZ(delta) - yaw) * 0.56f));
      float pitch_vec[4] = {sqrtf(delta[0] * delta[0] + delta[2] * delta[2]), -delta[1], 0.0f, 0.0f};
      uint8_t* model = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x2ecU));
      const float pitch = rd_f32(model, 0x90cU);
      const float next_pitch = wrap_pi_local(pitch + wrap_pi_local(CL_Vec2_Atan2YX(pitch_vec) - pitch) * 0.56f);
      wr_f32(model, 0x10U, next_pitch);
      wr_f32(model, 0x90cU, next_pitch);
      if ((act[0x716] & 1U) != 0U) act[0x1e1c] = 0U;
      const uint8_t shot = act[0x1e1c]++;
      // x86 masks the shift count to five bits (0x004563b3..0x004563c6).
      if (((1U << (shot & 31U)) & 0x49U) == 0U) return;
      act[0x1e33] = 15U;
      cursor[0x43] = 1U;
      if (screen_target) CL_ArciaProjectile_Spawn_004aa120(act, reinterpret_cast<float*>(act + 0x750U), target);
      CL_Player_TrySwordStrike(act, reinterpret_cast<void*>(static_cast<uintptr_t>(1U)), 0U);
      return;
    }
    case 3:
      if (act[0x716] != 0U) {
        *menu_slot_u8(0x00ad2eb0U) = 0U;
        CL_Actor_SetState(act, 0U);
      }
      return;
    default: return;
  }
}

// 0x00456690: attack entry 4's cleanup hook sets the high combat flag.
extern "C" void CL_CDECL CL_Arcia_Attack4Cleanup_00456690(void* actor) {
  static_cast<uint8_t*>(actor)[0x1e46] |= 0x80U;
}

extern "C" void CL_CDECL CL_Fx_Vec3TransformCoordMat(float*, const float*, const float*);
extern "C" uint32_t CL_CDECL CL_Proj_SpawnBeamBolt004c2e40(const void*, const float*, const float*, int32_t);

extern "C" void CL_CDECL CL_ArciaBeam_Spawn0048c3d0(void*);

// 0x0045659c..0x004565ae: neg/sbb forms -1 for a nonzero counter;
// clearing DL leaves 0xffffff00, which selects the preceding sound ID.
extern "C" uint32_t CL_CDECL CL_Arcia_BeamChargeSound0045659c(uint16_t counter) {
  return counter != 0U ? 0x42000U : 0x42100U;
}

// 0x00456490: beam attack.
extern "C" void CL_CDECL CL_Arcia_Attack4_00456490(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  if (act[0x1d9] != 0U &&
      (CL_Player_CheckFall(act) != 0U || CL_Player_CheckSwordHit(act) != 0U)) return;
  switch (act[0x1d9]) {
    case 0: {
      act[0x1df6] = act[0x1d3] = act[0x1d4] = 0U;
      CL_Cpc_SetMotionClip(act, 0x224U);
      CL_Sound_PlayActorBoneSe(0x41000U, act, 0, 0U);
      CL_ArciaBeam_Spawn0048c3d0(act);
      wr_u32(act, 0x1c8U, cl_ptr32_encode(reinterpret_cast<void*>(CL_Arcia_Attack4Cleanup_00456690)));
      uint8_t* mission = reinterpret_cast<uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_MissionConfigWork, 0x00ad9b30));
      --mission[0x12U];
      wr_u16(act, 0x1deU, 0U);
      act[0x1d9] = 1U;
      [[fallthrough]];
    }
    case 1: {
      const int16_t frame = rd_i16(act, 0x6a8U);
      // 0x00456581..0x0045659a uses signed bounds and signed remainder.
      if (frame >= 18 && frame <= 90 && frame % 9 == 0) {
        CL_Sound_PlayActorBoneSe(CL_Arcia_BeamChargeSound0045659c(rd_u16(act, 0x1deU)), act, 0, 0U);
        CL_Pad_SetVibration(3, 6, 120, 0, 0);
        wr_u16(act, 0x1deU, static_cast<uint16_t>(rd_u16(act, 0x1deU) ^ 1U));
      }
      if (act[0x716] == 0U) return;
      CL_Cpc_SetMotionClip(act, 0x226U);
      act[0x1d9] = 2U;
      const float local[4] = {-4.2f, 0.2f, -0.9f, 1.0f};
      float position[4];
      const uint8_t* bone = cl_ptr32_decode<const uint8_t>(rd_u32(act, 0x320U));
      CL_Fx_Vec3TransformCoordMat(position, reinterpret_cast<const float*>(bone + 0xc0U), local);
      const float yaw = rd_f32(act, 0x744U);
      const float direction[4] = {-sinf(yaw), 0.0f, -cosf(yaw), 1.0f};
      CL_Proj_SpawnBeamBolt004c2e40(act, position, direction, 0);
      CL_Sound_PlayActorBoneSe(0x42b00U, act, 0, 0U);
      CL_Pad_SetVibration(12, 16, 255, 0, 0);
      return;
    }
    case 2:
      if (rd_u16(act, 0x6a8U) == 28U) CL_Sound_PlayActorBoneSe(0x20a00U, act, 0, 0U);
      if (act[0x716] != 0U) {
        wr_u32(act, 0x1c8U, 0U);
        act[0x1df9] = 16U;
        CL_Actor_SetState(act, 16U);
      }
      return;
    default: return;
  }
}

// 0x004567b0 FUN_004567b0 (Arcia attack dispatch entry 10)
extern "C" void CL_CDECL CL_Arcia_Attack10_004567b0(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  if (act[0x1d9] != 0U) {
    if (CL_Player_CheckFall(act) != 0U) return;
    if (act[0x1d9] != 2U && CL_Player_CheckSwordHit(act) != 0U) return;
  }
  switch (act[0x1d9]) {
    case 0:
      act[0x1df6] = 0U;
      CL_Cpc_SetMotionClip(act, 0x208U);
      act[0x1e1c] = 0U;
      act[0x1d9] = 1U;
      [[fallthrough]];
    case 1: {
      const uint16_t frame = rd_u16(act, 0x6d8U);
      const uint32_t* cfg = CL_GLOBAL_PTR(uint32_t, g_GameConfig, 0x00ad0410);
      if (frame <= 50U && (rd_u32(act, 0x1e74U) & cfg[2] & 0xffffU) != 0U)
        act[0x1e1c] = 1U;
      // 0x0045682c uses unsigned <= 50; 0x0045684f uses signed < 29.
      if (static_cast<int16_t>(frame) < 29) return;
      if (act[0x1e1c] != 0U) {
        CL_Cpc_SetMotionClip(act, 0x20aU);
        CL_Sound_PlayActorBoneSe(0x42a00U, act, 0, 0U);
        act[0x1d9] = 2U;
      } else if (static_cast<int16_t>(frame) >= 50) {
        act[0x1d9] = 6U;
      }
      return;
    }
    case 2:
      if (rd_u16(act, 0x6a8U) == 30U) {
        act[0x1df9] = 16U;
        CL_Actor_SetState(act, 16U);
      }
      return;
    case 6:
      if (act[0x716] != 0U) {
        act[0x1ecc] = 0U;
        wr_u16(act, 0x1ec0U, 0x222U);
        CL_Actor_SetState(act, 0U);
      }
      return;
    default: return;
  }
}

// 0x00456c60 FUN_00456c60 (Arcia transformed attack dispatch entry 16)
extern "C" void CL_CDECL CL_Arcia_Attack16_00456c60(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  if (act[0x1d9] != 0U &&
      (CL_Player_CheckFall(act) != 0U || CL_Player_CheckSwordHit(act) != 0U)) return;
  switch (act[0x1d9]) {
    case 0:
      *menu_slot_u8(0x00ad2e91U) = 1U;
      CL_Cpc_SetMotionClip(act, 0x216U);
      act[0x1df6] = 3U;
      act[0x1d9] = 1U;
      return;
    case 1: {
      if (act[0x1ecc] == 1U) return;
      if (rd_i16(act, 0x1e5cU) != -1) {
        struct Direction { uint16_t clip; uint8_t attack; uint8_t pad; };
        static constexpr Direction directions[] = {
            {0x21cU, 0x13U, 0}, {0x218U, 0x12U, 0},
            {0x21eU, 0x14U, 0}, {0x21aU, 0x12U, 0}};
        // 0x00456d3a..0x00456d59 truncates, wraps to a byte, then shifts.
        const int32_t angle = static_cast<int32_t>(
            (rd_f32(act, 0x1e60U) - rd_f32(act, 0x744U)) * -40.7436637878418f);
        const uint8_t index = static_cast<uint8_t>(32U - static_cast<uint8_t>(angle)) >> 6;
        wr_u16(act, 0x1e1cU, directions[index].clip);
        act[0x1df9] = directions[index].attack;
        CL_Actor_SetState(act, 16U);
        return;
      }
      const uint32_t* config = CL_GLOBAL_PTR(uint32_t, g_GameConfig, 0x00ad0410);
      const uint32_t pressed = rd_u32(act, 0x1e74U);
      if ((pressed & config[2] & 0xffffU) != 0U) {
        act[0x1df9] = 17U;
        CL_Actor_SetState(act, 16U);
      } else if ((pressed & ((config[0] >> 16) | (config[1] & 0xffffU) |
                            (config[1] >> 16))) != 0U) {
        CL_Actor_SetState(act, 10U);
      }
      return;
    }
    case 2:
      if (act[0x716] != 0U) {
        act[0x1ecc] = 0U;
        CL_Actor_SetState(act, 0U);
      }
      return;
    default: return;
  }
}

extern "C" void CL_CDECL CL_Enemy_SpReturnIdle(void*);
extern "C" void CL_CDECL CL_GameMode_DummyIdle(void);
extern "C" void CL_CDECL CL_Enemy_TickComboSwing004566a0(void*);
extern "C" void CL_CDECL CL_Unk00456900(void*);
extern "C" void CL_CDECL CL_Player_StateAirSkill20eTick(void*);
extern "C" void CL_CDECL CL_Player_StateAirDropTick(void*);
extern "C" void CL_CDECL CL_Player_StateAirDiveTick(void*);
extern "C" void CL_CDECL CL_Enemy_TickAirRecovery00456bb0(void*);
extern "C" void CL_CDECL CL_Player_StateSkill20cTick(void*);
extern "C" void CL_CDECL CL_Player_StateSkillMultiSeTick(void*);
extern "C" void CL_CDECL CL_Player_StateCustomClipTick(void*);
extern "C" void CL_CDECL CL_Enemy_TickLeapAttack00457010(void*);
static void CL_CDECL arcia_attack_ret(void*) { CL_GameMode_DummyIdle(); }

// 0x00457170: indirect attack dispatch through 0x005c44a0.
// Table entries were checked against the EXE bytes at 0x005c44a0.
extern "C" void CL_CDECL CL_Arcia_AttackDispatch_00457170(void* actor) {
  using Fn = void (CL_CDECL *)(void*);
  static const Fn table[] = {
    CL_Enemy_SpReturnIdle, CL_Enemy_SpReturnIdle, CL_Arcia_Attack2_00455f80,
    arcia_attack_ret, CL_Arcia_Attack4_00456490, CL_Enemy_SpReturnIdle,
    CL_Enemy_TickComboSwing004566a0, CL_Enemy_TickComboSwing004566a0,
    CL_Enemy_TickComboSwing004566a0, CL_Enemy_TickComboSwing004566a0,
    CL_Arcia_Attack10_004567b0, CL_Unk00456900, CL_Player_StateAirSkill20eTick,
    CL_Player_StateAirDropTick, CL_Player_StateAirDiveTick, CL_Enemy_TickAirRecovery00456bb0,
    CL_Arcia_Attack16_00456c60, CL_Player_StateSkill20cTick,
    CL_Player_StateSkillMultiSeTick, CL_Player_StateCustomClipTick,
    CL_Enemy_TickLeapAttack00457010,
  };
  const uint8_t index = static_cast<uint8_t*>(actor)[0x1df9];
  table[index](actor);
}

// 0x00457190: reset the prior attack hook before entering the selected attack.
extern "C" void CL_CDECL CL_Arcia_AttackEnter_00457190(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  CL_Player_ResetAttackSubstateAndInvokeHook(act);
  act[0x1ec7] = static_cast<uint8_t>(act[0x1df9] + 0x10U);
  CL_Arcia_AttackDispatch_00457170(act);
}

// 0x00455390 FUN_00455390 (Arcia state 4 enter)
extern "C" void CL_CDECL CL_Arcia_State4Enter_00455390(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  const uint8_t form = *menu_slot_u8(0x00ad2e91U);
  CL_Player_ResetAttackSubstateAndInvokeHook(act);
  act[0x1df6] = 1U;
  act[0x1ecc] = 0U;
  CL_Cpc_SetMotionClipBlend(act, 0x12U, 15U);
  CL_Player_ZeroVel(act);
  if (rd_i16(act, 0x1e5cU) == -1) { // 0x004553c3..0x004553e0
    act[0x1e1c] = 0U;
    wr_u32(act, 0x1dd0U, rd_u32(act, 0x744U));
  } else {
    wr_u32(act, 0x200U, rd_u32(menu_slot_u8(form ? 0x00ad5438U : 0x00ad53d0U), 0U));
    wr_u32(act, 0x210U, rd_u32(menu_slot_u8(form ? 0x00ad543cU : 0x00ad53d4U), 0U));
    act[0x1e1c] = 1U;
    wr_u32(act, 0x1dd4U, rd_u32(act, 0x1e60U));
    wr_u32(act, 0x1dd0U, rd_u32(act, 0x1e60U));
  }
  CL_Sound_PlayActorCatSe(5U, 0, reinterpret_cast<const float*>(act + 0x750U), act);
}

// 0x00455530 FUN_00455530 (Arcia state 8 tick)
extern "C" void CL_CDECL CL_Arcia_State8Tick_00455530(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  const uint8_t form = *menu_slot_u8(0x00ad2e91U);
  const uint8_t direction = act[0x1e1c];
  const uint8_t rows[8][4] = {{2,30,32,0}, {2,30,22,0}, {2,30,32,0},
                              {2,30,22,0}, {2,30,32,0}, {2,30,32,0},
                              {2,30,32,0}, {2,30,32,0}};
  const uint8_t* row = rows[direction + 4U * form];
  if (act[0x1d9] != 0U) {
    if (act[0x1df6] != 1U) {
      if (CL_Player_CheckFall(act) != 0U) return;
    } else if (rd_f32(act, 0x754U) >= rd_f32(act, 0x240U)) {
      wr_u32(act, 0x1f8U, 0U);
      wr_u32(act, 0x754U, rd_u32(act, 0x240U));
    } else {
      CL_Player_StepVel(act);
    }
  }
  if (CL_Player_CheckSwordHit(act) != 0U) return;
  wr_u32(act, 0x1dd0U, rd_u32(act, 0x744U));
  wr_u32(act, 0x1dd4U, rd_u32(act, 0x744U));
  const int16_t frame = rd_i16(act, 0x6d8U);
  const uint8_t sub = act[0x1d9];
  if (direction == 2U) {
    if (form != 0U && frame == 15) CL_Sound_PlayActorBoneSe(0x20900U, act, 0, 0U);
    act[0x1d9] = 1U;
    act[0x1df6] = 1U;
    if ((act[0x716] & 2U) != 0U) {
      CL_Player_ZeroVel(act);
      CL_Actor_SetState(act, 0U);
    }
  } else if (direction == 0U && form != 0U) {
    if (sub == 0U) { act[0x1df6] = 0U; act[0x1d9] = 1U; }
    else if (sub == 1U) {
      if (frame == 10) CL_Sound_PlayActorBoneSe(0x20900U, act, 0, 0U);
      if (frame == 28) CL_Sound_PlayActorBoneSe(0x20a00U, act, 0, 0U);
      if (frame > 27) act[0x1df6] = 3U;
      if ((act[0x716] & 2U) != 0U) {
        act[0x1df9] = 16U;
        CL_Actor_SetState(act, 16U);
      }
    }
  } else if (direction == 0U && form == 0U) {
    if (sub == 0U) { act[0x1df6] = 0U; act[0x1d9] = 1U; }
    else if (sub == 1U && frame > 3) { act[0x1df6] = 1U; act[0x1d9] = 2U; }
    else if (sub == 2U && frame > 40) {
      if (rd_f32(act, 0x240U) - rd_f32(act, 0x754U) > 3.0f) CL_Actor_SetState(act, 13U);
      else if (CL_Player_CheckFootGround(act) != 0U) {
        CL_Sound_PlayActorCatSe(5U, 1, reinterpret_cast<const float*>(act + 0x750U), act);
        act[0x1df6] = 0U; act[0x1d9] = 3U;
      }
    } else if (sub == 3U && (act[0x716] & 2U) != 0U) CL_Actor_SetState(act, 0U);
  } else if (direction == 1U || direction == 3U) {
    if (sub == 0U) { act[0x1df6] = 0U; act[0x1d9] = 1U; }
    else if (sub == 1U && frame > row[0]) {
      if (form != 0U) CL_Sound_PlayActorBoneSe(0x20800U, act, 0, 0U);
      act[0x1df6] = 1U; act[0x1d9] = 2U;
    } else if (sub == 2U && frame > row[1]) {
      if (rd_f32(act, 0x240U) - rd_f32(act, 0x754U) > 3.0f) CL_Actor_SetState(act, 13U);
      else if (CL_Player_CheckFootGround(act) != 0U) {
        const uint16_t clip = rd_u16(act, 0x6a4U);
        if (clip != 30U && clip != 32U)
          CL_Sound_PlayActorCatSe(5U, 1, reinterpret_cast<const float*>(act + 0x750U), act);
        act[0x1df6] = 0U; act[0x1d9] = 3U;
      }
    } else if (sub == 3U) {
      if (frame > row[2]) act[0x1df6] = 0U;
      if ((act[0x716] & 2U) != 0U) {
        if (form == 0U) wr_u16(act, 0x1ec0U, 0x222U);
        CL_Actor_SetState(act, 0U);
      }
    }
  }
}

// 0x004559a0 FUN_004559a0 (Arcia state 8 enter)
extern "C" void CL_CDECL CL_Arcia_State8Enter_004559a0(void* actor) {
  struct MotionRow { uint16_t clip[2]; uint8_t sub[4]; };
  // 0x00592f70, indexed by the byte at actor +0x1e1c.
  static constexpr MotionRow rows[] = {
      {{28U, 576U}, {52U, 56U, 0U, 0U}},
      {{30U, 578U}, {53U, 57U, 0U, 0U}},
      {{26U, 574U}, {54U, 58U, 0U, 0U}},
      {{32U, 580U}, {55U, 59U, 0U, 0U}},
  };
  uint8_t* act = static_cast<uint8_t*>(actor);
  const MotionRow& row = rows[act[0x1e1c]];
  CL_Player_ResetAttackSubstateAndInvokeHook(act);
  CL_Player_ZeroVel(act);
  wr_u32(act, 0x1f8U, 0U);
  wr_u32(act, 0x208U, 0x3dc8b439U);
  if (act[0x1df8] == 1U) { // 0x004559cc..0x004559ed
    wr_u32(act, 0x1dd4U, rd_u32(act, 0x1dd0U));
    wr_u32(act, 0x744U, rd_u32(act, 0x1dd0U));
  }
  const uint8_t form = *menu_slot_u8(0x00ad2e91U);
  act[0x1ecc] = 0U;
  act[0x1ec7] = row.sub[form];
  CL_Cpc_SetMotionClipBlend(act, row.clip[form], 10U);
}

// 0x00455a60 FUN_00455a60 (Arcia state 9 enter)
extern "C" void CL_CDECL CL_Arcia_State9Enter_00455a60(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  CL_Player_ResetAttackSubstateAndInvokeHook(act);
  act[0x1df6] = 1U;
  act[0x1ecc] = 0U;
  wr_u32(act, 0x1f8U, 0U);
  // 0x00455a81..0x00455ac4 scales the two horizontal velocity components.
  constexpr float kScale = 1.000499963760376f; // 0x00593048
  wr_f32(act, 0x1f4U, rd_f32(act, 0x1e4U) * kScale);
  wr_f32(act, 0x1fcU, rd_f32(act, 0x1ecU) * kScale);
  wr_u32(act, 0x208U, rd_u32(menu_slot_u8(0x00ad53ccU), 0U));
  wr_u32(act, 0x210U, 0U);
  wr_u32(act, 0x20cU, 0U);
  wr_u32(act, 0x204U, 0U);
  wr_u32(act, 0x200U, 0U);
  act[0x1ecc] = 0U;
  CL_Cpc_SetMotionClipBlend(act, *menu_slot_u8(0x00ad2e91U) != 0U ? 0x22eU : 0x16U, 30U);
  CL_Cam_AddShakeActorPos(act, 0.0f, 0);
}

// 0x00455bd0 FUN_00455bd0 (Arcia state 11 tick)
extern "C" void CL_CDECL CL_Arcia_State11Tick_00455bd0(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  wr_u16(act, 0x1e08U, 0xffffU);
  if (rd_i16(act, 0x1e0cU) != 0) {
    wr_u16(act, 0x1e0aU, static_cast<uint16_t>(rd_u16(act, 0x1e0aU) - 1U));
    // 0x00455bee..0x00455bf6 tests the decremented word as signed.
    if (rd_i16(act, 0x1e0aU) <= 0) CL_Actor_SetState(act, 10U);
  }
}

// 0x00453d80 FUN_00453d80 (Arcia idle tick)
extern "C" void CL_CDECL CL_Arcia_IdleTick_00453d80(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  if (CL_Player_CheckFall(act) != 0U || CL_Player_CheckSwordHit(act) != 0U) return;
  const bool transformed = *menu_slot_u8(0x00ad2e91U) != 0U;
  switch (act[0x1d9]) {
    case 0:
      act[0x1d9] = 1U;
      wr_u16(act, 0x1e0aU, static_cast<uint16_t>((CL_Alg_Rand16() & 0x3fU) + 0x12cU));
      // 0x00453dd1 falls through into case 1.
      [[fallthrough]];
    case 1:
      if (act[0x1ecc] == 1U) { act[0x1d9] = 0U; return; }
      wr_u16(act, 0x1e0aU, static_cast<uint16_t>(rd_u16(act, 0x1e0aU) - 1U));
      if (rd_u16(act, 0x1e0aU) != 0U) return;
      act[0x1ecc] = 0U;
      CL_Cpc_SetMotionClipBlend(act, transformed ? 0x246U : 2U, 20U);
      act[0x1d9] = 2U;
      [[fallthrough]];
    case 2:
      if (act[0x1ecc] != 0U) {
        CL_Cpc_SetLayerMotionClip(act, 1U, transformed ? 43U : 1U, 20U);
        act[0x1d9] = 0U;
      } else if ((act[0x716] & 2U) != 0U) {
        CL_Cpc_SetMotionClipBlend(act, transformed ? 42U : 0U, 20U);
        act[0x1d9] = 0U;
      }
      return;
    default: return;
  }
}

// 0x0047bcd0 FUN_0047bcd0 (state_idle_enter)
// @verified: emu_ab
// @vita: yes
static void CL_CDECL state_idle_enter(uint8_t* act) {
  act[0x1db] = 0U;
  *reinterpret_cast<uint32_t*>(pwork_u8(0x00681558U)) = 0x3cU;
  *reinterpret_cast<uint32_t*>(pwork_u8(0x0068154cU)) = (((CL_Rand16() & 0xffffU) % 10U) + 5U) * 0x3cU;
  act[0x1df6] = 0U;
  *menu_slot_u8(0x00ad2e8dU) &= 0xefU;
  CL_Player_ZeroVel(act);
  const uint32_t y = rd_u32(act, 0x744U);
  wr_u32(act, 0x748U, 0U);
  wr_u32(act, 0x740U, 0U);
  wr_u32(act, 0x1dd4U, y);
  wr_u32(act, 0x1dd8U, 0U);
  if (rd_u16(act, 0x1ceU) == 0U) {
    if (rd_u16(act, 0x6a4U) != 0U) {
      // 0x0047bd52 selects the idle clip from the global form byte.
      CL_Cpc_SetMotionClipBlend(act, (*menu_slot_u8(0x00ad2e91U) != 0U) ? 0x2aU : 0U, 0x1eU);
    }
  } else if (rd_u16(act, 0x6a4U) != 0U) {
    CL_Cpc_SetMotionClip(act, 0U);
  }
  CL_Player_ResetComboState(act);
}

// 0x0047bad0 FUN_0047bad0 (state_idle_fidget_tick)
// @verified: emu_ab
// @vita: yes
static void CL_CDECL state_idle_fidget_tick(uint8_t* act) {
  uint32_t& tmr = *reinterpret_cast<uint32_t*>(pwork_u8(0x0068154cU));
  if (act[0x1da] == 0U) {
    if (tmr != 0U && *menu_slot_u8(0x00ad6384U) == 0U) {
      --tmr;
      return;
    }
    tmr = ((CL_Rand16() & 0xffffU) % 10U + 5U) * 0x3cU;
    uint16_t idx = static_cast<uint16_t>(CL_Rand16() & 1U);
    if (*menu_slot_u8(0x00ad6384U) != 0U) {
      idx = static_cast<uint16_t>((rd_u32(menu_slot_u8(0x00ad6144U), 0U) != 0U) ? 2U : 1U);
    }
    wr_u16(act, 0x1deU, idx);
    CL_Cpc_SetMotionClipBlend(act, kIdleFidget_005c74f8[idx][0], 0x1eU);
    act[0x1da] = 1U;
  } else if (act[0x1da] == 1U && act[0x716] != 0U &&
             kIdleFidget_005c74f8[rd_u16(act, 0x1deU) % 3U][1] != 0U) {
    CL_Cpc_SetMotionClipBlend(act, (*menu_slot_u8(0x00ad2e91U) != 0U) ? 0x2aU : 0U, 0x1eU);
    act[0x1da] = 0U;
  }
}

// 0x0047bbe0 FUN_0047bbe0 (state_idle_regen_tick)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Player_IdleRegenTick_0047bbe0(uint8_t* act) {
  int32_t& tmr = *reinterpret_cast<int32_t*>(pwork_u8(0x00681558U));
  const uint8_t* boss = reinterpret_cast<const uint8_t*>(CL_Handle_Resolve(rd_u32(menu_slot_u8(0x00ad6144U), 0U)));
  if ((boss && rd_i16(boss, 0x1e0cU) < 1) || *menu_slot_u8(0x00ad6384U) != 0U || rd_i16(act, 0x1e0cU) < 1) {
    tmr = 0x3c;
    return;
  }
  const uint8_t ph = act[0x1db];
  if (ph == 0U) {
    --tmr;
    if (tmr != 0) return;
    // 0x0047bc42..0x0047bc4f directly reads the health descriptor here.
    const uint8_t* st = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x1e2cU));
    const int16_t max_hp = rd_i16(st, 0U);
    if (max_hp <= rd_i16(act, 0x1e0cU)) {
      tmr = 0x3c;
      return;
    }
    CL_Fx_SpawnAssistCrest(reinterpret_cast<uint32_t*>(act), 3U);
    tmr = 0x1e;
    act[0x1db] = 1U;
  } else if (ph != 1U) {
    if (ph != 2U) return;
    if (--tmr == 0) {
      tmr = 0x1e;
      act[0x1db] = 1U;
    }
    return;
  }
  // 0x0047bc76..0x0047bc87 increments and clamps before the word store.
  const uint8_t* st = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x1e2cU));
  const int16_t max_hp = rd_i16(st, 0U);
  int32_t hp = static_cast<int32_t>(rd_i16(act, 0x1e0cU)) + 1;
  if (hp > max_hp) hp = max_hp;
  wr_i16(act, 0x1e0cU, static_cast<int16_t>(hp));
  act[0x1db] = 2U;
  if (--tmr == 0) {
    tmr = 0x1e;
    act[0x1db] = 1U;
  }
}

// 0x0047ba60 FUN_0047ba60 (state_idle_tick)
// @verified: emu_ab
// @vita: yes
static void CL_CDECL state_idle_tick(uint8_t* act) {
  if (rd_u16(act, 0x1ceU) == 0U) {
    if (CL_Player_IsButtonEnabled(7, 2) != 0U) {
      CL_Player_IdleRegenTick_0047bbe0(act);
    }
    state_idle_fidget_tick(act);
  }
  *menu_slot_u8(0x00ad2eb6U) = 1U;
  if (CL_Player_CheckFall(act) != 0U) return;
  if (CL_Player_CheckAttackTrigger(act) != 0U) return;
  if (CL_Player_CheckJumpButton(act) != 0U) return;
  CL_Player_CheckMoveTransition(act);
}

// 0x0047be90 FUN_0047be90 (state_turn_enter)
// @verified: emu_ab
// @vita: yes
static void CL_CDECL state_turn_enter(uint8_t* act) {
  if (CL_Player_CheckJumpButton(act) != 0U) return;
  act[0x1df6] = 0U;
  wr_u32(act, 0x1dd0U, rd_u32(act, 0x744U));
  CL_Player_ZeroVel(act);
  const uint16_t m = rd_u16(act, 0x6a4U);
  // 0x0047bed0 and 0x0047beee read the global form byte.
  const uint32_t next_clip = (*menu_slot_u8(0x00ad2e91U) != 0U) ? 0x22U : 0x0cU;
  if (m != 0x20U && m != 0x1eU) {
    CL_Cpc_SetMotionClipBlend(act, next_clip, 0x1eU);
  } else {
    CL_Cpc_SetMotionClip(act, next_clip);
    CL_Cpc_StepMotionTime(act, 0U, 4.0f, 0);
  }
}

// 0x0047bda0 FUN_0047bda0 (state_turn_tick)
// @verified: emu_ab
// @vita: yes
static void CL_CDECL state_turn_tick(uint8_t* act) {
  *menu_slot_u8(0x00ad2eb6U) = 1U;
  if (CL_Player_CheckFall(act) != 0U) return;
  if (CL_Player_CheckAttackTrigger(act) != 0U) return;
  if (CL_Player_CheckJumpButton(act) != 0U) return;
  int16_t t = rd_i16(act, 0x1dcU) - 1;
  wr_i16(act, 0x1dcU, t);
  if (t <= 0) {
    wr_u32(act, 0x744U, rd_u32(act, 0x1dd4U));
    if (rd_i16(act, 0x1e5cU) != -1) {
      CL_Actor_SetState(act, (act[0x1e11] != 0U) ? 2U : 3U);
    } else {
      CL_Actor_SetState(act, 0U);
    }
    return;
  }
  float next_y = rd_f32(act, 0x744U) + rd_f32(act, 0x1dd8U);
  if (next_y > 3.1415927f) {
    wr_f32(act, 0x744U, (next_y - 3.1415927f) - 3.1415927f);
    return;
  }
  if (next_y < -3.1415927f) {
    next_y = next_y + 3.1415927f + 3.1415927f;
  }
  wr_f32(act, 0x744U, next_y);
}

// 0x0047c660 FUN_0047c660 (state_walk_select_clip)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL state_walk_select_clip(uint8_t* act) {
  uint8_t* mv = cl_ptr32_decode<uint8_t>(rd_u32(pwork_u8(0x00681550U), 0U));
  if (*menu_slot_u8(0x00ad2e91U) == 0U) {
    wr_u32(mv, 0U, cl_ptr32_encode(menu_slot_u8(0x00ad53a0U)));
    wr_u16(mv, 4U, 0x000eU);
    wr_u16(mv, 6U, 0x0010U);
  } else {
    wr_u32(mv, 0U, cl_ptr32_encode(menu_slot_u8(0x00ad5408U)));
    wr_u16(mv, 4U, 0x0024U);
    wr_u16(mv, 6U, 0x0026U);
  }
  const uint16_t want = rd_u16(mv, 4U);
  if (rd_u16(act, 0x6a4U) != want) {
    CL_Cpc_SetMotionClipBlend(act, want, 0x1eU);
  }
}

// 0x0047c1e0 FUN_0047c1e0 (state_walk_enter)
// @verified: emu_ab
// @vita: yes
static void CL_CDECL state_walk_enter(uint8_t* act) {
  uint8_t* act_slot = CL_Actor_GetBySlot(act[0x20]);
  act[0x1e0e] = 0xffU;
  // 0x0047c1f2..0x0047c203 reads form from the slot and passes the actor to sound.
  CL_Sound_PlayActorCatSe(6U, 5, reinterpret_cast<const float*>(act + 0x750U), act);
  act[0x1df6] = 0U;
  CL_Player_ZeroVel(act);
  const int16_t stick = rd_i16(act, 0x1e5cU);
  int32_t oct;
  if ((rd_u32(act, 0x1e6cU) & 0xf000U) != 0U) {
    oct = static_cast<int32_t>(stick) >> 5;
  } else {
    // 0x0047c238..0x0047c25b: both remainders retain the dividend's sign.
    oct = (((static_cast<int32_t>(stick) + 0x10) >> 5) % 0xff) % 8;
  }
  act[0x1e0e] = static_cast<uint8_t>(oct);
  wr_u16(act, 0x1e2U, static_cast<uint16_t>(oct));
  const uint8_t lk = act_slot[0x39];
  const float* p53 = reinterpret_cast<const float*>(menu_slot_u8(0x00ad53a0U));
  switch (oct) {
    case 0:
      CL_Cpc_SetMotionClipBlend(act, lk ? 0x2eU : 0x04U, 0x1eU);
      wr_u32(act, 0x1dd4U, rd_u32(act, 0x744U));
      wr_f32(act, 0x200U, p53[lk ? 30 : 4]);
      wr_f32(act, 0x210U, p53[lk ? 31 : 5]);
      break;
    case 4:
      CL_Cpc_SetMotionClipBlend(act, lk ? 0x30U : 0x06U, 0x1eU);
      wr_f32(act, 0x1dd4U, wrap_pi_local(rd_f32(act, 0x744U) + kPi));
      wr_f32(act, 0x200U, p53[lk ? 32 : 6]);
      wr_f32(act, 0x210U, p53[lk ? 33 : 7]);
      break;
    case 1: case 2: case 3:
      CL_Cpc_SetMotionClipBlend(act, lk ? 0x32U : 0x08U, 0x1eU);
      wr_f32(act, 0x1dd4U, wrap_pi_local(rd_f32(act, 0x744U) - static_cast<float>(4 - oct) * kPiDiv4));
      wr_f32(act, 0x200U, p53[lk ? 34 : 8]);
      wr_f32(act, 0x210U, p53[lk ? 35 : 9]);
      break;
    case 5: case 6: case 7:
      CL_Cpc_SetMotionClipBlend(act, lk ? 0x34U : 0x0aU, 0x1eU);
      wr_f32(act, 0x1dd4U, wrap_pi_local(rd_f32(act, 0x744U) + static_cast<float>(oct - 4) * kPiDiv4));
      wr_f32(act, 0x200U, p53[lk ? 34 : 8]);
      wr_f32(act, 0x210U, p53[lk ? 35 : 9]);
      break;
    default:
      CL_Actor_SetState(act, 0U);
      break;
  }
}

// 0x0047bf20 FUN_0047bf20 (state_walk_tick)
// @verified: emu_ab
// @vita: yes
static void CL_CDECL state_walk_tick(uint8_t* act) {
  act[0x1e0e] = 0xffU;
  *menu_slot_u8(0x00ad2eb6U) = 1U;
  if (CL_Player_CheckFall(act) != 0U) return;
  if (CL_Player_CheckAttackTrigger(act) != 0U) return;
  const int16_t stick = rd_i16(act, 0x1e5cU);
  if (stick == -1 || act[0x1e11] == 0U) {
    CL_Actor_SetState(act, 0U);
    return;
  }
  const uint32_t held = rd_u32(act, 0x1e6cU);
  int32_t oct;
  if ((held & 0xf000U) != 0U) oct = static_cast<int32_t>(stick) >> 5;
  else oct = (((static_cast<int32_t>(stick) + 0x10) >> 5) & 0xff) % 0xff & 7;
  // 0x0047bfad..0x0047bfd3 dispatches on the stored low byte.
  oct = static_cast<uint8_t>(oct);
  act[0x1e0e] = static_cast<uint8_t>(oct);
  if (CL_Player_CheckQuickTurn(act) != 0U) return;
  if (oct == 0) {
    if (rd_u16(act, 0x1e2U) != 0U) { CL_Actor_SetState(act, 2U); return; }
    CL_Player_ApplyVelThunk(act);
  } else if (oct <= 3) {
    if (rd_u16(act, 0x1e2U) < 1U || rd_u16(act, 0x1e2U) > 3U) { CL_Actor_SetState(act, 2U); return; }
    wr_f32(act, 0x1dd4U, wrap_pi_local(rd_f32(act, 0x744U) - static_cast<float>(4 - oct) * kPiDiv4));
    CL_Player_ApplyVelThunk(act);
  } else if (oct == 4) {
    if (rd_u16(act, 0x1e2U) != 4U) { CL_Actor_SetState(act, 2U); return; }
    wr_f32(act, 0x1dd4U, wrap_pi_local(rd_f32(act, 0x744U) + kPi));
    CL_Player_ApplyVelThunk(act);
  } else if (oct <= 7) {
    if (rd_u16(act, 0x1e2U) < 5U || rd_u16(act, 0x1e2U) > 7U) { CL_Actor_SetState(act, 2U); return; }
    wr_f32(act, 0x1dd4U, wrap_pi_local(rd_f32(act, 0x744U) + static_cast<float>(oct - 4) * kPiDiv4));
    CL_Player_ApplyVelThunk(act);
  } else {
    CL_Player_ApplyVelThunk(act);
  }
}

// 0x004813e0 FUN_004813e0 (CL_Sound_ResetFootstepTimer)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Sound_ResetFootstepTimer(void* actor_obj) {
  if (actor_obj) wr_u16(actor_obj, 0x1e3aU, 0U);
}

// 0x0047c6d0 FUN_0047c6d0 (state_run_enter)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL state_run_enter(uint8_t* act) {
  CL_Sound_PlayActorCatSe(6U, 5, reinterpret_cast<const float*>(act + 0x750U), act);
  CL_Sound_ResetFootstepTimer(act);
  act[0x1df6] = 0U;
  CL_Player_ZeroVel(act);   // 0x0047ef50
  wr_u32(pwork_u8(0x00681550U), 0U, cl_ptr32_encode(pwork_u8(0x00681540U)));
}

// 0x0047cc60 FUN_0047cc60 (state_run_steer)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL state_run_steer(uint8_t* act) {
  const float mv_spd = *reinterpret_cast<const float*>(pwork_u8(0x00681538U));
  const float lo_step = (mv_spd <= 0.1f) ? -0.029999999f : -0.02f;
  const float hi_step = (mv_spd <= 0.1f) ?  0.02f :  0.0049999999f;
  float& delta = *reinterpret_cast<float*>(pwork_u8(0x00681530U));
  if (rd_i16(act, 0x1e5cU) == -1) {
    if (delta > 0.0f) delta += lo_step;
    if (delta < 0.0f) delta += hi_step;
  } else {
    const float da = CL_Player_GetStickYawDiff(act, 1);
    if (da <= kPiDiv4) {
      if (CL_Math_Fabs(delta) < 0.4f) delta += hi_step;
    } else if (da >= 2.3499999f) {
      if (CL_Math_Fabs(delta) < 0.4f) delta += lo_step;
    } else {
      if (delta > 0.0f) delta += lo_step;
      if (delta < 0.0f) delta += hi_step;
    }
  }
  wr_f32(act, 0x200U, mv_spd + delta);
}

// 0x0047c4d0 FUN_0047c4d0 (state_run_tick)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL state_run_tick(uint8_t* act) {
  *menu_slot_u8(0x00ad2eb6U) = 1U;
  if (CL_Player_CheckFall(act) != 0U) return;
  if (CL_Player_CheckAttackTrigger(act) != 0U) return;
  if (CL_Player_CheckJumpButton(act) != 0U) return;

  if (act[0x1d9] == 0U) {
    state_walk_select_clip(act);
    const uint8_t* mv = cl_ptr32_decode<uint8_t>(rd_u32(pwork_u8(0x00681550U), 0U));
    const float* p53 = cl_ptr32_decode<float>(rd_u32(mv, 0U));
    wr_f32(act, 0x200U, p53[2]);
    wr_f32(act, 0x210U, p53[3]);
    act[0x1d9] = 1U;
    return;
  }
  if (act[0x1d9] == 1U) {
    state_walk_select_clip(act);
    if (act[0x1e11] != 0U) { CL_Actor_SetState(act, 2U); return; }
    if (rd_i16(act, 0x1e5cU) == -1) {
      wr_f32(act, 0x200U, rd_f32(act, 0x200U) * 0.02f);
      wr_f32(act, 0x210U, rd_f32(act, 0x210U) * 0.02f);
      act[0x1d9] = 2U;
      const uint8_t* mv = cl_ptr32_decode<uint8_t>(rd_u32(pwork_u8(0x00681550U), 0U));
      CL_Cpc_SetMotionClipBlend(act, rd_u16(mv, 6U), 0x14U);
      return;
    }
    const float yaw_diff = CL_Player_GetStickYawDiff(act, 1);
    const uint8_t* mv = cl_ptr32_decode<uint8_t>(rd_u32(pwork_u8(0x00681550U), 0U));
    const float* p53 = cl_ptr32_decode<float>(rd_u32(mv, 0U));
    const float turn = yaw_diff * 2.5464733f * p53[1];
    CL_Player_LerpYaw(act, rd_f32(act, 0x1e60U), turn);
    wr_u32(act, 0x744U, rd_u32(act, 0x1dd4U));
    CL_Player_ApplyVelThunk(act);
    return;
  }
  if (act[0x1d9] == 2U) {
    if (CL_Player_CheckAttackTrigger(act) != 0U) return;
    if (CL_Player_CheckMoveTransition(act) != 0U) return;
    if (act[0x716] != 0U) { CL_Actor_SetState(act, 0U); return; }
    if (rd_i16(act, 0x6a8U) < 3) CL_Player_ApplyVelThunk(act);
  }
}

// 0x0047c710 FUN_0047c710 (state_jump_tick)
// @verified: emu_ab
// @vita: yes
static void CL_CDECL state_jump_tick(uint8_t* act) {
  switch (act[0x1d9]) {
    case 0: {
      if (CL_Player_CheckFall(act) != 0U) return;
      if (act[0x716] == 0U) return;
      CL_Cpc_SetMotionClipBlend(act, 0x14U, 0x0aU);
      CL_Player_ApplyVelFromYaw(act);
      if ((CL_GLOBAL_VAR(uint32_t, g_PadButtonsPrev, 0x00ad6418) & 0x40U) != 0U) {
        const uint32_t held = rd_u32(act, 0x1e6cU);
        if ((held & 4U) != 0U) wr_f32(act, 0x1f8U, rd_f32(act, 0x1f8U) * 0.5f);
        else if ((held & 1U) != 0U) wr_f32(act, 0x1f8U, rd_f32(act, 0x1f8U) * 3.0f);
      }
      *reinterpret_cast<float*>(pwork_u8(0x00681530U)) = 0.0f;
      wr_u32(pwork_u8(0x00681538U), 0U, rd_u32(act, 0x200U));
      wr_u16(act, 0x1e2U, 0U);
      wr_u16(act, 0x1deU, 0U);
      wr_u16(act, 0x1e0U, 0x0fU);
      act[0x1d9] = 1U;
      act[0x1df6] = 1U;
      break;
    }
    case 1: {
      state_run_steer(act);
      CL_Player_ApplyVelFromYaw(act);
      if (rd_f32(act, 0x1f8U) >= 0.0f) {
        if (rd_i16(act, 0x1ceU) == 0) {
          // 0x0047c808 branches straight to attack only after upward motion ends.
          if (rd_i16(act, 0x1e2U) != 0) {
            act[0x1df9] = 0x14U;
            CL_Actor_SetState(act, 0x10U);
            return;
          }
          act[0x1d9] = (rd_i16(act, 0x1deU) != 0) ? 4U : 2U;
        } else {
          act[0x1d9] = 2U;
        }
      }
      int16_t t = rd_i16(act, 0x1e0U) - 1;
      wr_i16(act, 0x1e0U, t);
      if (t <= 0) {
        if (CL_Player_IsButtonEnabled(5, 1) != 0U &&
            (rd_u32(act, 0x1e74U) & cfg_btn_mask(0x04U)) != 0U) {
          wr_u16(act, 0x1deU, 1U);
        }
        if (CL_Player_IsButtonEnabled(6, 0) != 0U && *menu_slot_u8(0x00ad2e98U) != 0U &&
            (rd_u32(act, 0x1e74U) & cfg_btn_mask(0x00U)) != 0U) {
          wr_u16(act, 0x1e2U, 1U);
        }
      }
      // 0x0047c8a5..0x0047c8ad leaves a queued attack for a later tick.
      if (rd_i16(act, 0x1e2U) != 0) return;
      CL_Player_CheckAttackTrigger(act);
      break;
    }
    case 2: {
      state_run_steer(act);
      if (CL_Player_CheckFootGround(act) != 0U) {
        act[0x1d9] = 3U;
        wr_u32(act, 0x754U, rd_u32(act, 0x240U));
        CL_Player_ZeroVel(act);
        CL_Cpc_SetMotionClip(act, 0x18U);
        CL_Sound_PlayActorCatSe(6U, 1, reinterpret_cast<const float*>(act + 0x750U), act);
        act[0x1df6] = 0U;
      } else {
        CL_Player_StepVel(act);
      }
      if (rd_i16(act, 0x1ceU) == 0 && (rd_f32(act, 0x240U) - 5.0f) < rd_f32(act, 0x754U)) {
        if (CL_Player_IsButtonEnabled(5, 1) != 0U &&
            (rd_u32(act, 0x1e74U) & cfg_btn_mask(0x04U)) != 0U) {
          act[0x1d9] = 4U;
          return;
        }
        if (CL_Player_IsButtonEnabled(6, 0) != 0U && *menu_slot_u8(0x00ad2e98U) != 0U &&
            (rd_u32(act, 0x1e74U) & cfg_btn_mask(0x00U)) != 0U) {
          act[0x1df9] = 0x14U;
          CL_Actor_SetState(act, 0x10U);
          return;
        }
      }
      CL_Player_CheckAttackTrigger(act);
      break;
    }
    case 3:
      if (CL_Player_CheckFall(act) != 0U) return;
      if (rd_i16(act, 0x6a8U) > 2) {
        if (CL_Player_CheckAttackTrigger(act) != 0U) return;
        if (CL_Player_CheckJumpButton(act) != 0U) return;
        if (CL_Player_CheckMoveTransition(act) != 0U) return;
      }
      if (act[0x716] != 0U) CL_Actor_SetState(act, 0U);
      break;
    case 4: { // Double jump
      *reinterpret_cast<uint32_t*>(pwork_u8(0x00681564U)) = 0U;
      wr_u16(act, 0x1deU, 0U);
      act[0x1df6] = 1U;
      CL_Cpc_SetMotionClipBlend(act, 0x23eU, 4U);
      CL_Player_ZeroVel(act);
      const float* p = reinterpret_cast<const float*>(menu_slot_u8(0x00ad53a0U));
      wr_f32(act, 0x1f8U, p[18]);
      wr_f32(act, 0x208U, p[19]);
      CL_Sound_PlayActorCatSe(6U, 2, reinterpret_cast<const float*>(act + 0x750U), act);
      CL_Fx_SpawnAssistCrest(reinterpret_cast<uint32_t*>(act), 3U);
      if (rd_i16(act, 0x1e5cU) != -1) {
        wr_f32(act, 0x200U, p[20]);
        wr_f32(act, 0x210U, p[21]);
        wr_u32(act, 0x1dd4U, rd_u32(act, 0x1e60U));
        wr_u32(act, 0x744U, rd_u32(act, 0x1e60U));
      } else {
        *reinterpret_cast<float*>(pwork_u8(0x00681538U)) = 0.0f;
        wr_f32(act, 0x210U, 0.0f);
        wr_f32(act, 0x200U, 0.0f);
      }
      *reinterpret_cast<float*>(pwork_u8(0x00681530U)) = 0.0f;
      wr_u32(pwork_u8(0x00681538U), 0U, rd_u32(act, 0x200U));
      act[0x1d9] = 5U;
      state_run_steer(act);
      CL_Player_ApplyVelThunk(act);
      if (rd_f32(act, 0x1f8U) >= 0.0f) act[0x1d9] = 6U;
      break;
    }
    case 5:
      state_run_steer(act);
      CL_Player_ApplyVelThunk(act);
      if (rd_f32(act, 0x1f8U) >= 0.0f) act[0x1d9] = 6U;
      break;
    case 6: {
      state_run_steer(act);
      uint32_t& air_atk = *reinterpret_cast<uint32_t*>(pwork_u8(0x00681564U));
      if (air_atk == 0U) {
        if ((rd_u32(act, 0x1e74U) & cfg_btn_mask(0x00U)) != 0U && CL_Player_IsAboveFloor8(act) != 0U) {
          air_atk = 1U;
        }
      } else if (rd_i16(act, 0x6a8U) > 0x22) {
        act[0x1df9] = 6U;
        CL_Actor_SetState(act, 0x10U);
        return;
      }
      if (CL_Player_CheckFootGround(act) != 0U) {
        act[0x1d9] = 3U;
        wr_u32(act, 0x754U, rd_u32(act, 0x240U));
        CL_Player_ZeroVel(act);
        CL_Cpc_SetMotionClip(act, 0x18U);
        act[0x1df6] = 0U;
        CL_Sound_PlayActorCatSe(6U, 3, reinterpret_cast<const float*>(act + 0x750U), act);
      } else {
        CL_Player_ApplyVelThunk(act);
      }
      break;
    }
    default: break;
  }
}

// 0x0047cd80 FUN_0047cd80 (state_jump_run_enter)
// @verified: emu_ab
// @vita: yes
static void CL_CDECL state_jump_run_enter(uint8_t* act) {
  CL_Actor_GetBySlot(act[0x20]);
  CL_Cpc_SetMotionClipBlend(act, 0x12U, 0x14U);
  act[0x1df9] = 0xffU;
  act[0x1df6] = 0U;
  CL_Player_ZeroVel(act);
  const float* p = reinterpret_cast<const float*>(menu_slot_u8(0x00ad53a0U));
  const uint32_t off = (CL_Player_IsButtonEnabled(5, 0) != 0U) ? 14U : 10U;
  wr_f32(act, 0x1f8U, p[off]);
  wr_f32(act, 0x208U, p[off + 1U]);
  if (rd_i16(act, 0x1e5cU) != -1) {
    wr_f32(act, 0x200U, p[off + 2U]);
    wr_f32(act, 0x210U, p[off + 3U]);
    wr_u32(act, 0x744U, rd_u32(act, 0x1e60U));
    wr_u32(act, 0x1dd4U, rd_u32(act, 0x1e60U));
  }
  CL_Sound_PlayActorCatSe(5U, 0, reinterpret_cast<const float*>(act + 0x750U), act);
}

// 0x0047ce70 FUN_0047ce70 (state_jump_run_tick)
// @verified: emu_ab
// @vita: yes
static void CL_CDECL state_jump_run_tick(uint8_t* act) {
  if (CL_Player_CheckFall(act) != 0U) return;
  if (rd_i16(act, 0x6a8U) > 2) {
    if (CL_Player_CheckAttackTrigger(act) != 0U) return;
    if (CL_Player_CheckJumpButton(act) != 0U) return;
    if (CL_Player_CheckMoveTransition(act) != 0U) return;
  }
  if (act[0x716] != 0U) CL_Actor_SetState(act, 0U);
}

// 0x0047ced0 FUN_0047ced0 (state_land_enter)
// @verified: emu_ab
// @vita: yes
static void CL_CDECL state_land_enter(uint8_t* act) {
  act[0x1df6] = 0U;
  CL_Player_ZeroVel(act);
  wr_u32(act, 0x754U, rd_u32(act, 0x240U));
  wr_u32(act, 0x1dd4U, rd_u32(act, 0x744U));
  CL_Cpc_SetMotionClip(act, 0x18U);
  CL_Sound_PlayActorCatSe(5U, 1, reinterpret_cast<const float*>(act + 0x750U), act);
}

// 0x0047cf20 FUN_0047cf20 (state_land_tick)
// @verified: emu_ab
// @vita: yes
static void CL_CDECL state_land_tick(uint8_t* act) {
  if (CL_Player_CheckFall(act) != 0U) return;
  if (CL_Player_CheckAttackTrigger(act) != 0U) return;
  if (CL_Player_CheckJumpButton(act) != 0U) return;
  if (CL_Player_CheckMoveTransition(act) != 0U) return;
  if (act[0x716] != 0U) CL_Actor_SetState(act, 0U);
}

// 0x0047d3c0 FUN_0047d3c0 (state_ledge_fall_enter)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL state_ledge_fall_enter(uint8_t* act) {
  act[0x1df6] = 1U;
  wr_f32(act, 0x1f8U, 0.0f);
  wr_u32(act, 0x208U, rd_u32(menu_slot_u8(0x00ad53ccU), 0U));
  wr_f32(act, 0x1f4U, rd_f32(act, 0x1e4U) * 1.00049996f);
  wr_f32(act, 0x1fcU, rd_f32(act, 0x1ecU) * 1.00049996f);
  wr_f32(act, 0x200U, 0.0f);
  wr_f32(act, 0x204U, 0.0f);
  wr_f32(act, 0x20cU, 0.0f);
  wr_f32(act, 0x210U, 0.0f);
  CL_Cpc_SetMotionClipBlend(act, 0x16U, 0x1eU);
  act[0x1e1e] = 0U;
  act[0x1e1d] = 0U;
  act[0x1e1c] = 0U;
}

// 0x0047d390 FUN_0047d390 (state_ledge_fall_tick)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL state_ledge_fall_tick(uint8_t* act) {
  CL_Player_StepVel(act);
  if (CL_Player_CheckFootGround(act) != 0U) {
    CL_Actor_SetState(act, 5U);
  }
}

// 0x0047d2e0 FUN_0047d2e0 (state_dodge_enter)
// @verified: emu_ab
// @vita: yes
static void CL_CDECL state_dodge_enter(uint8_t* act) {
  act[0x1df6] = 0U;
  CL_Player_ZeroVel(act);
  wr_f32(act, 0x1f8U, 0.0f);
  wr_f32(act, 0x208U, (*reinterpret_cast<const float*>(menu_slot_u8(0x00ad53ccU))) * 0.6f);
  act[0x1e1d] = 0U;
  if (act[0x1df8] == 1U) {
    wr_u32(act, 0x1dd4U, rd_u32(act, 0x1dd0U));
    wr_u32(act, 0x744U, rd_u32(act, 0x1dd0U));
  }
  const uint8_t d = act[0x1e1c];
  const uint32_t m = (d == 1U) ? 0x1cU : (d == 2U) ? 0x1eU : (d == 3U) ? 0x1aU : 0x20U;
  CL_Cpc_SetMotionClip(act, m);
  if (d == 1U) act[0x1df6] = 1U;
}

// 0x0047cf70 FUN_0047cf70 (state_dodge_tick)
// @verified: emu_ab
// @vita: yes
static void CL_CDECL state_dodge_tick(uint8_t* act) {
  const uint8_t d = act[0x1e1c];
  const int16_t f = rd_i16(act, 0x6a8U);
  wr_u32(act, 0x1dd0U, rd_u32(act, 0x744U));
  wr_u32(act, 0x1dd4U, rd_u32(act, 0x744U));
  if (d < 2U && f > kRunJumpWindow[d]) {
    if ((rd_f32(act, 0x240U) - rd_f32(act, 0x754U)) > 3.0f) {
      CL_Actor_SetState(act, 0x0dU);
      return;
    }
  }
  if (d == 1U) {
    if ((rd_f32(act, 0x240U) - rd_f32(act, 0x754U)) > 3.0f) {
      wr_u32(act, 0x754U, rd_u32(act, 0x240U));
    }
    if (f >= 0x19 && (rd_f32(act, 0x240U) - rd_f32(act, 0x754U)) < 3.0f && act[0x1df6] == 1U) {
      act[0x1df6] = 0U;
      wr_u32(act, 0x754U, rd_u32(act, 0x240U));
      CL_Sound_PlayActorCatSe(5U, 1, reinterpret_cast<const float*>(act + 0x750U), act);
    }
  }
  CL_Player_ApplyVelThunk(act);
  if (rd_i16(act, 0x6a6U) - kRunFootMin[d] < f) {
    if (CL_Player_IsButtonEnabled(0, 0) != 0U) {} // fallthrough to 0x47d1f0 check omitted when ok
  }
  if (act[0x716] != 0U) {
    CL_Player_ZeroVel(act);
    const uint8_t* m_ptr = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x2e4U));
    if (m_ptr) {
      wr_u32(act, 0x750U, rd_u32(m_ptr, 0xf0U));
      wr_u32(act, 0x758U, rd_u32(m_ptr, 0xf8U));
    }
    CL_Actor_SetState(act, 0U);
  }
}

// 0x0047d480 FUN_0047d480 (state_st10_enter / knockdown get-up enter)
// Disassembly: 0x0047d480..0x0047d4b5
// @verified: emu_ab
// @vita: yes
static void CL_CDECL state_st10_enter(uint8_t* act) {
  act[0x1df6] = 3U;                       // 0x0047d486: mov byte ptr [esi+0x1df6], 0x3
  CL_Player_ZeroVel(act);                 // 0x0047d48d: call 0x47ef50
  CL_Cpc_SetMotionClip(act, 0x11aU);      // 0x0047d492..0x0047d498: push 0x11a; call 0x4efb60
  act[0x1e1e] = 0U;                       // 0x0047d4a2
  act[0x1e1d] = 0U;                       // 0x0047d4a8
  act[0x1e1c] = 0U;                       // 0x0047d4ae
}

// 0x0047d440 FUN_0047d440 (state_st10_tick)
// @verified: emu_ab
// @vita: yes
static void CL_CDECL state_st10_tick(uint8_t* act) {
  wr_i16(act, 0x1e08U, 0x14);
  if (CL_Player_CheckFall(act) == 0U && act[0x716] != 0U) {
    CL_Actor_SetState(act, 0U);
  }
}

// 0x0047d620 FUN_0047d620 (state_lock_turn_enter)
// @verified: emu_ab
// @vita: yes
static void CL_CDECL state_lock_turn_enter(uint8_t* act) {
  act[0x1df6] = 0U;
  CL_Player_ZeroVel(act);
  // 0x0047d632 selects the clip from the global form byte.
  CL_Cpc_SetMotionClip(act, (*menu_slot_u8(0x00ad2e91U) != 0U) ? 0x22U : 0x0cU);
}

// 0x0047d550 FUN_0047d550 (state_lock_turn_tick)
// @verified: emu_ab
// @vita: yes
static void CL_CDECL state_lock_turn_tick(uint8_t* act) {
  uint8_t* tgt = reinterpret_cast<uint8_t*>(CL_Handle_Resolve(rd_u32(menu_slot_u8(0x00ad2ea0U), 0U)));
  if (CL_Player_CheckFall(act) != 0U) return;
  if (act[0x1d9] != 0U) { CL_Actor_SetState(act, 0U); return; }
  if (!tgt || act[0x1e11] == 0U || act[0x1df6] != 0U) { // 0x47d58c: test %edi,%edi; je 0x47d60b
    act[0x1d9] = 1U;
    return;
  }
  const float ny = wrap_pi_local(rd_f32(act, 0x744U) + rd_f32(pwork_u8(0x0068153cU), 0U));
  wr_f32(act, 0x744U, ny);
  int16_t& cnt = *reinterpret_cast<int16_t*>(pwork_u8(0x00681554U));
  --cnt;
  if (cnt <= 0) act[0x1d9] = 1U;
}

// 0x0047d500 FUN_0047d500 (state_hit_air_enter)
// @verified: emu_ab
// @vita: yes
static void CL_CDECL state_hit_air_enter(uint8_t* act) {
  act[0x1df6] = 3U;
  CL_Player_ZeroVel(act);
  CL_Cpc_SetMotionClip(act, 0x11cU);
  act[0x1da] = 0U;
  wr_i16(act, 0x1e08U, -1);
  act[0x1e1e] = 0U; act[0x1e1d] = 0U; act[0x1e1c] = 0U;
}

// 0x0047d4c0 FUN_0047d4c0 (state_hit_air_tick)
// @verified: emu_ab
// @vita: yes
static void CL_CDECL state_hit_air_tick(uint8_t* act) {
  wr_u16(act, 0x1e08U, 0xffffU);
  if (rd_i16(act, 0x1e0cU) > 0) {
    const int16_t t = static_cast<int16_t>(rd_i16(act, 0x1e0aU) - 1);
    wr_i16(act, 0x1e0aU, t);
    if (t <= 0) {
      CL_Actor_SetState(act, 0x0aU);
    }
  }
}

// 0x004535b0 FUN_004535b0 (CL_Player_Hit1_Init)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Player_Hit1_Init(uint8_t* act) {
  wr_u32(pwork_u8(0x0068135cU), 0U, 0x14U);
  act[0x1df6] = 0U;
  const uint16_t mode = static_cast<uint16_t>(act[0x1e35] & 3U);
  uint16_t side = 0U;
  if (mode == 0U) {
    side = static_cast<uint16_t>(CL_Rand16() & 1U);
  } else {
    side = static_cast<uint16_t>(static_cast<uint16_t>(act[0x1e13]) ^ static_cast<uint16_t>(mode - 1U));
    float diff[4]{};
    CL_Vec4_SubProxy(diff, reinterpret_cast<const float*>(act + 0xa4U),
                     reinterpret_cast<const float*>(act + 0x750U));
    const float d = CL_Vec3_DotRaw(diff, reinterpret_cast<const float*>(act + 0x810U));
    if (d > 0.0f) {
      side ^= 1U;
    }
  }
  const uint32_t clip = ((act[0x1e35] & 0xfcU) != 0U)
      ? ((side != 0U) ? 0x124U : 0x122U)
      : ((side != 0U) ? 0x102U : 0x100U);
  CL_Cpc_SetMotionClip(act, clip);
  const float frames = static_cast<float>(static_cast<uint32_t>(rd_u16(act, 0x6a6U)));
  CL_Player_StepTurnVel(act, frames, rd_f32(act, 0x200U));
  CL_Sound_PlayActorCatSe(1U, 0, reinterpret_cast<const float*>(act + 0x750U), act);
}

// 0x0047e7f0 FUN_0047e7f0 (CL_Player_State17_HitEnter)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Player_State17_HitEnter(uint8_t* act) {
  *menu_slot_u8(0x00ad2e8dU) &= 0xefU;
  CL_Enemy_State17_HitInit(act);
}

// 0x004796a0 FUN_004796a0 (state_hit_stagger_tick)
// @verified: emu_ab
// @vita: yes
static void CL_CDECL state_hit_stagger_tick(uint8_t* act) {
  if (act[0x1d9] == 0U) {
    wr_u32(act, 0x740U, 0U);
    act[0x1d9] = 1U;
  } else if (act[0x1d9] != 1U) {
    return;
  }
  if (act[0x186] != 0U) {
    wr_f32(act, 0x200U, rd_f32(act, 0x200U) * 0.9f);
    wr_f32(act, 0x210U, rd_f32(act, 0x210U) * 0.9f);
  }
  // 0x004796fb..0x0047970d dispatches the selected hit reaction directly.
  const uint8_t* desc = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x1dc8U));
  const uint32_t* hit_tbl = desc ? cl_ptr32_decode<uint32_t>(rd_u32(desc, 0x64U)) : nullptr;
  const uint8_t sub = act[0x1dfb];
  if (hit_tbl && sub < 10U) {
    CLPlayerStateFn fn = reinterpret_cast<CLPlayerStateFn>(cl_ptr32_decode<void>(hit_tbl[sub]));
    if (fn) fn(act);
  }
}

// 0x0047d690 FUN_0047d690 (state_fall_enter)
// @verified: emu_ab
// @vita: yes
static void CL_CDECL state_fall_enter(uint8_t* act) {
  act[0x1df6] = 1U;
  wr_u32(act, 0x210U, 0U);
  wr_u32(act, 0x20cU, 0U);
  wr_u32(act, 0x204U, 0U);
  wr_u32(act, 0x200U, 0U);
  wr_f32(act, 0x1f8U, rd_f32(act, 0x1f8U) * 1.5f);
  wr_f32(act, 0x1f4U, rd_f32(act, 0x1e4U) * 1.0007f);
  wr_f32(act, 0x1fcU, rd_f32(act, 0x1ecU) * 1.0007f);
  CL_Cpc_SetMotionClipBlend(act, 0x16U, 0x32U);
  CL_Player_StepVel(act);
  act[0x1e1e] = 0U;
  act[0x1e1d] = 0U;
  act[0x1e1c] = 0U;
}

// 0x0047d720 FUN_0047d720 (state_land_heavy_enter)
// @verified: emu_ab
// @vita: yes
static void CL_CDECL state_land_heavy_enter(uint8_t* act) {
  act[0x1df6] = 0U;
  CL_Player_ZeroVel(act);
  CL_Cpc_SetMotionClip(act, 2U);
}

// 0x0047d740 FUN_0047d740 (state_land_heavy_tick)
// @verified: emu_ab
// @vita: yes
static void CL_CDECL state_land_heavy_tick(uint8_t* act) {
  wr_i16(act, 0x1e08U, 0x14);
  if (CL_Player_CheckFall(act) != 0U) return;
  CL_Player_StepVel(act);
  if (rd_i16(act, 0x6a8U) == 0x18) CL_Fx_SpawnLandDust(reinterpret_cast<const float*>(act + 0x750U));
  if (act[0x716] != 0U) {
    CL_Player_ZeroVel(act);
    const uint8_t* m0 = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x2e4U));
    if (m0) {
      wr_u32(act, 0x750U, rd_u32(m0, 0xf0U));
      wr_u32(act, 0x758U, rd_u32(m0, 0xf8U));
    }
    CL_Actor_SetState(act, 0U);
    return;
  }
  if (rd_i16(act, 0x6a8U) >= 0x23) {
    if (CL_Player_CheckAttackTrigger(act) != 0U) return;
    if (CL_Player_CheckJumpButton(act) != 0U) return;
    CL_Player_CheckMoveTransition(act);
  }
}

// 0x0047d7f0 FUN_0047d7f0 (state_knockback_enter)
// @verified: emu_ab
// @vita: yes
static void CL_CDECL state_knockback_enter(uint8_t* act) {
  act[0x1df6] = 0U;
  wr_u32(act, 0x1f8U, 0U);
  wr_f32(act, 0x208U, *reinterpret_cast<const float*>(menu_slot_u8(0x00ad53ccU)) * 0.6f);
  wr_f32(act, 0x1f4U, rd_f32(act, 0x1f4U) * 0.4f); // 0x0047d816..0x0047d822
  wr_f32(act, 0x1fcU, rd_f32(act, 0x1fcU) * 0.4f); // 0x0047d828..0x0047d834
  wr_f32(act, 0x200U, rd_f32(act, 0x200U) * 0.4f);
  wr_f32(act, 0x204U, -(rd_f32(act, 0x204U) * 0.3f));
  wr_f32(act, 0x20cU, -(rd_f32(act, 0x20cU) * 0.3f));
  wr_f32(act, 0x210U, -(rd_f32(act, 0x210U) * 0.3f));
  const float ny = wrap_pi_local(rd_f32(act, 0x1dd4U) + kPi);
  wr_f32(act, 0x1dd4U, ny);
  wr_f32(act, 0x744U, ny);
  CL_Cpc_SetMotionClipBlend(act, 0x110U, 0x0aU);
  act[0x1e1e] = 0U; act[0x1e1d] = 0U; act[0x1e1c] = 0U;
}

// 0x0047d900 FUN_0047d900 (state_substate_enter)
// @verified: emu_ab
// @vita: yes
static void CL_CDECL state_substate_enter(uint8_t* act) {
  if (act[0x1df6] != 1U) CL_Player_ZeroVel(act);
  const uint8_t* desc = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x1dc8U));
  if (desc) {
    CLPlayerStateFn fn = reinterpret_cast<CLPlayerStateFn>(cl_ptr32_decode<void>(rd_u32(desc, 0x68U)));
    if (fn) fn(act);
  }
}

// 0x00478810 FUN_00478810 (state_substate_tick)
// @verified: emu_ab
// @vita: yes
static void CL_CDECL state_substate_tick(uint8_t* act) {
  const uint8_t* desc = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x1dc8U));
  if (desc) {
    CLPlayerStateFn fn = reinterpret_cast<CLPlayerStateFn>(cl_ptr32_decode<void>(rd_u32(desc, 0x68U)));
    if (fn) fn(act);
  }
}

// Substates 0..22 (combo slashes 6..15, aerial slash 20, dodge 21, skill 22, etc.)
extern "C" void CL_CDECL CL_Player_CheckGroundSlashInput(uint8_t* act);
extern "C" uint32_t CL_CDECL CL_Player_CheckSwordHit(void* actor);

// 0x00451460 FUN_00451460 (substate_combo_tick)
// @verified: emu_ab
// @vita: yes
static void CL_CDECL substate_combo_tick(uint8_t* act) {
  CL_Player_CheckSwordHit(act);
  uint8_t sub = act[0x1da];
  wr_i16(act, 0x1e2U, rd_i16(act, 0x1e2U) + 1);
  if (sub == 0U) {
    // End lock-on / mirror combo reset (0x4519b0)
    act[0x18e] = 0U;
    wr_u16(pwork_u8(0x0068134cU), 0U, 0U);
    wr_u32(pwork_u8(0x00681348U), 0U, 0U);
    if (act[0x1df9] == 6U) wr_u16(act, 0x1e68U, 0U);
    if (act[0x1df9] == 0x0cU) {
      CL_Cpc_SetMotionClipBlend(act, (CL_Player_IsButtonEnabled(2, 3) != 0U) ? 0x258U : 0x236U, 0x1eU);
    }
    act[0x1da] = (act[0x1df6] == 1U) ? 2U : 1U;
  } else if (sub == 1U) {
    if (act[0x1df9] == 0x0cU && rd_i16(act, 0x6a8U) == 10) {
      CL_Pad_SetVibration(10, 30, 100, 2, 0);
    }
    const uint8_t ss = act[0x1df9];
    if (rd_i16(act, 0x1e2U) == static_cast<int16_t>(kComboParams[ss][4])) {
      wr_u32(pwork_u8(0x00681358U), 0U, CL_Fx_CreateSlashTrail(act, kComboParams[ss][5], 0U));
    }
    if (rd_i16(act, 0x1e2U) == static_cast<int16_t>(kComboParams[ss][4]) + 10 &&
        ss == 0x0cU && rd_u16(act, 0x1e68U) == 0U) {
      CL_Fx_SpawnShockwave(reinterpret_cast<const float*>(act + 0x750U));
    }
    if (ss == 0x0aU && rd_i16(act, 0x1e2U) == 2) CL_Fx_SpawnAssistCrest(reinterpret_cast<uint32_t*>(act), 3U);
    if (ss == 0x0bU && rd_i16(act, 0x1e2U) == 10 && rd_u16(act, 0x1e68U) != 0U) CL_Fx_SpawnAssistCrest(reinterpret_cast<uint32_t*>(act), 3U);
    if (rd_i16(act, 0x6a8U) >= static_cast<int32_t>(rd_u16(act, 0x6a6U)) - static_cast<int32_t>(kComboParams[ss][6])) {
      if (CL_Player_CheckJumpButton(act) != 0U || CL_Player_CheckMoveTransition(act) != 0U) {
        act[0x1df9] = 0xffU;
        return;
      }
    }
  } else if (sub == 2U) {
    const uint8_t ss = act[0x1df9];
    if (rd_i16(act, 0x1e2U) == static_cast<int16_t>(kComboParams[ss][4])) {
      wr_u32(pwork_u8(0x00681358U), 0U, CL_Fx_CreateSlashTrail(act, kComboParams[ss][5], 0U));
    }
    if (rd_f32(act, 0x1f8U) >= 0.0f && CL_Player_CheckFootGround(act) != 0U) {
      CL_Fx_EndSlashTrail(rd_u32(pwork_u8(0x00681358U), 0U));
      wr_u32(pwork_u8(0x00681358U), 0U, 0U);
      wr_u32(act, 0x1dd4U, rd_u32(act, 0x744U));
      wr_u32(act, 0x754U, rd_u32(act, 0x240U));
      CL_Player_ZeroVel(act);
      act[0x1df6] = 0U;
      CL_Actor_SetState(act, 5U);
      return;
    }
    CL_Player_StepVel(act);
    if (rd_u16(act, 0x6a4U) == 0x20eU && rd_i16(act, 0x6a8U) >= 0x24) {
      CL_Fx_EndSlashTrail(rd_u32(pwork_u8(0x00681358U), 0U));
      wr_u32(pwork_u8(0x00681358U), 0U, 0U);
      CL_Cpc_SetMotionClipBlend(act, 0x14U, 0x32U);
      return;
    }
  }

  // Chain window to next combo hit
  if (act[0x1e11] == 0U && rd_i16(act, 0x1e2U) <= 0x14 && rd_i16(act, 0x1e5cU) != -1 &&
      rd_u16(act, 0x1e68U) == 0U && CL_Player_GetStickYawDiff(act, 1) < k3Pi4) {
    CL_Player_LerpYaw(act, rd_f32(act, 0x1e60U), *reinterpret_cast<const float*>(menu_slot_u8(0x00ad53a4U)));
    wr_u32(act, 0x744U, rd_u32(act, 0x1dd4U));
  }
  const uint8_t ss = act[0x1df9];
  const uint8_t buf = act[0x1db];
  if (buf != 0U && rd_i16(act, 0x1deU) <= rd_i16(act, 0x6a8U)) {
    if (buf == 0xffU) { CL_Player_CheckDirPadOrJump(act); return; }
    if (rd_u16(act, 0x1e0U) == 0x0bU) {
      act[0x1df9] = 0x0bU;
      CL_Actor_SetState(act, 0x10U);
      return;
    }
    if (rd_u16(act, 0x1e0U) == 6U) {
      ++act[0x1df9];
      if (act[0x1df9] == 9U && CL_Player_IsButtonEnabled(0, 0) != 0U) {
        act[0x1df9] = 0x0aU;
        CL_Actor_SetState(act, 0x10U);
        return;
      }
      CL_Actor_SetState(act, 0x10U);
      return;
    }
    act[0x1df9] = static_cast<uint8_t>(rd_u16(act, 0x1e0U));
    CL_Actor_SetState(act, 0x10U);
    return;
  }
  if (act[0x716] != 0U) CL_Actor_SetState(act, 0U);
  (void)ss;
}

// 0x00452510 FUN_00452510 (substate_air_slash_tick)
// @verified: emu_ab
// @vita: yes
static void CL_CDECL substate_air_slash_tick(uint8_t* act) {
  if (act[0x1da] == 0U) {
    CL_Cpc_SetMotionClipBlend(act, 0x240U, 0x1eU);
    act[0x1df6] = 1U;
    CL_Player_ZeroVel(act);
    wr_f32(act, 0x1f8U, 1.0f);
    wr_f32(act, 0x208U, *reinterpret_cast<const float*>(menu_slot_u8(0x00ad53ccU)) * 2.0f);
    wr_u32(pwork_u8(0x00681358U), 0U, CL_Fx_CreateSlashTrail(act, 16U, 0U));
    act[0x1da] = 1U;
    return;
  }
  if (act[0x1da] == 1U) {
    CL_Player_CheckSwordHit(act);
    if (CL_Player_CheckFootGround(act) != 0U) {
      CL_Fx_EndSlashTrail(rd_u32(pwork_u8(0x00681358U), 0U));
      wr_u32(pwork_u8(0x00681358U), 0U, 0U);
      CL_Fx_SpawnShockwave(reinterpret_cast<const float*>(act + 0x750U));
      CL_Fx_SpawnLandDust(reinterpret_cast<const float*>(act + 0x750U));
      wr_u32(act, 0x754U, rd_u32(act, 0x240U));
      act[0x1df6] = 0U;
      act[0x1da] = 2U;
      CL_Cpc_SetMotionClipBlend(act, (CL_Player_IsButtonEnabled(6, 2) != 0U) ? 0x248U : 0x242U, 0x1eU);
    }
    const int16_t f = rd_i16(act, 0x6a8U);
    if (f == -1 || f >= 0x23) CL_Player_ApplyVelThunk(act);
    return;
  }
  if (act[0x1da] == 2U) {
    if (rd_i16(act, 0x6a8U) == 0x2d) {
      act[0x1df6] = 1U;
      CL_Player_ZeroVel(act);
      wr_f32(act, 0x1f8U, 0.8f);
      wr_f32(act, 0x208U, *reinterpret_cast<const float*>(menu_slot_u8(0x00ad53ccU)));
      act[0x1da] = 3U;
    }
    return;
  }
  if (act[0x1da] == 3U) {
    if (rd_i16(act, 0x6a8U) >= 0x37 && CL_Player_CheckFootGround(act) != 0U) {
      wr_u32(act, 0x754U, rd_u32(act, 0x240U));
      act[0x1df6] = 0U;
      act[0x1da] = 5U;
      return;
    }
    if (rd_i16(act, 0x6a8U) >= 0x3c) {
      CL_Cpc_DisableLayer(act + 0x2e4U, 0U);
      CL_Cpc_DisableLayer(act + 0x2e4U, 1U);
      act[0x1da] = 4U;
      CL_Player_StepVel(act);
      if (CL_Player_CheckFootGround(act) != 0U) {
        CL_Cpc_EnableLayer(act + 0x2e4U, 0U);
        CL_Cpc_EnableLayer(act + 0x2e4U, 1U);
        act[0x1df6] = 0U;
        wr_u32(act, 0x754U, rd_u32(act, 0x240U));
        act[0x1da] = 5U;
      }
    }
    return;
  }
  if (act[0x1da] == 4U) {
    CL_Player_StepVel(act);
    if (CL_Player_CheckFootGround(act) != 0U) {
      CL_Cpc_EnableLayer(act + 0x2e4U, 0U);
      CL_Cpc_EnableLayer(act + 0x2e4U, 1U);
      act[0x1df6] = 0U;
      wr_u32(act, 0x754U, rd_u32(act, 0x240U));
      act[0x1da] = 5U;
    }
    return;
  }
  if (act[0x1da] == 5U) {
    if (CL_Player_CheckFall(act) != 0U) return;
    act[0x1df6] = 0U;
    wr_u32(act, 0x754U, rd_u32(act, 0x240U));
    const uint8_t ss = act[0x1df9];
    if (rd_i16(act, 0x6a8U) >= static_cast<int32_t>(rd_u16(act, 0x6a6U)) - static_cast<int32_t>(kComboParams[ss][6])) {
      if (CL_Player_CheckJumpButton(act) != 0U || CL_Player_CheckMoveTransition(act) != 0U) return;
    }
    if (act[0x716] != 0U) CL_Actor_SetState(act, 0U);
  }
}

// 0x00451f20 FUN_00451f20 (substate_air_dive_tick)
// @verified: emu_ab
// @vita: yes
static void CL_CDECL substate_air_dive_tick(uint8_t* act) {
  const uint8_t da = act[0x1da];
  wr_i16(act, 0x1e2U, static_cast<int16_t>(rd_i16(act, 0x1e2U) + 1));
  switch (da) {
    case 0U: {
      CL_Player_ZeroVel(act);
      if (CL_Player_IsButtonEnabled(5, 0) == 0U) {
        CL_Actor_SetState(act, 4U);
        return;
      }
      const uint32_t cid = (CL_Player_IsButtonEnabled(5, 2) != 0U) ? 0x238U : 0x23cU;
      CL_Cpc_SetMotionClipBlend(act, cid, 3U);
      act[0x1da] = 1U;
    }
    /* fallthrough */
    case 1U:
      if (rd_i16(act, 0x6a8U) < 5) return;
      wr_u16(act, 0x1dcU, 0U);
      wr_f32(act, 0x1dd8U, wrap_pi_local(rd_f32(act, 0x744U) + kPi));
      wr_f32(act, 0x1dd4U, rd_f32(act, 0x1dd8U));
      {
        const float* p = reinterpret_cast<const float*>(menu_slot_u8(0x00ad53a0U));
        wr_f32(act, 0x1f8U, p[22]);
        wr_f32(act, 0x208U, p[23]);
        wr_f32(act, 0x200U, p[24]);
        wr_f32(act, 0x210U, p[25]);
      }
      act[0x1df6] = 1U;
      act[0x1da] = 2U;
      CL_Sound_PlayActorCatSe(5U, 0, reinterpret_cast<const float*>(act + 0x750U), act);
      CL_Fx_SpawnAssistCrest(reinterpret_cast<uint32_t*>(act), 3U);
      /* fallthrough */
    case 2U:
      wr_u32(act, 0x1dd4U, rd_u32(act, 0x1dd8U));
      CL_Player_ApplyVelThunk(act);
      if (rd_f32(act, 0x1f8U) >= 0.0f) act[0x1da] = 3U;
      return;
    case 3U:
      wr_u32(act, 0x1dd4U, rd_u32(act, 0x1dd8U));
      CL_Player_ApplyVelThunk(act);
      if (CL_Player_CheckFootGround(act) == 0U) return;
      wr_u32(act, 0x1dd4U, rd_u32(act, 0x744U));
      wr_u32(act, 0x754U, rd_u32(act, 0x240U));
      CL_Player_ZeroVel(act);
      act[0x1df6] = 0U;
      CL_Cpc_SetMotionClip(act, 0x18U);
      act[0x1da] = 4U;
      CL_Sound_PlayActorCatSe(5U, 1, reinterpret_cast<const float*>(act + 0x750U), act);
      /* fallthrough */
    case 4U: {
      if (CL_Player_CheckFall(act) != 0U) return;
      const uint8_t ss = act[0x1df9];
      if (rd_i16(act, 0x6a8U) >= static_cast<int32_t>(rd_u16(act, 0x6a6U)) - static_cast<int32_t>(kComboParams[ss][6])) {
        if (CL_Player_CheckAttackTrigger(act) != 0U) return;
        if (CL_Player_CheckJumpButton(act) != 0U) return;
        if (CL_Player_CheckMoveTransition(act) != 0U) return;
      }
      if (act[0x716] != 0U) CL_Actor_SetState(act, 0U);
      return;
    }
    default:
      return;
  }
}

// 0x00480180 FUN_00480180 (CL_Player_FindTargetableUnit)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Player_FindTargetableUnit(void* actor_obj) {
  uint8_t* act = static_cast<uint8_t*>(actor_obj);
  uint8_t* squad = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x288U));
  uint32_t rem = squad[0xac];
  for (uint32_t off = 0x58U; rem != 0U; off += 4U) {
    const uint32_t u32 = rd_u32(squad, off);
    if (u32 != 0U) {
      uint8_t* u = cl_ptr32_decode<uint8_t>(u32);
      if (u && u[0x1d7] == 0U && u[0x1df7] != 0x10U && u[0x1df7] != 0x11U && u[0x1df7] != 0x0bU) {
        return u32;
      }
      --rem;
    }
  }
  return 0U;
}

// 0x004801d0 FUN_004801d0 (CL_Player_ResetLockCursor)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Player_ResetLockCursor(void) {
  float* cur = CL_GLOBAL_PTR(float, g_LockCursorVec_005c7778, 0x005c7778);
  cur[0] = 256.0f;
  cur[1] = 140.0f;
  cur[2] = 0.0f;
  cur[3] = 0.0f;
  *menu_slot_u8(0x00ad2e9eU) = 1U;
}

// 0x00480200 FUN_00480200 (CL_Player_MoveLockCursor)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Player_MoveLockCursor(void* actor_obj, int32_t* out4) {
  uint8_t* act = static_cast<uint8_t*>(actor_obj);
  float* cur = CL_GLOBAL_PTR(float, g_LockCursorVec_005c7778, 0x005c7778);
  uint32_t ret = 2U;
  if (rd_i16(act, 0x1e5cU) != -1) {
    float dir[4] = {};
    CL_Vec4_FromYawXZ(dir, static_cast<float>(static_cast<int8_t>(act[0x1e5c])) * kDegStep);
    CL_Vec4_ScaleProxy(dir, dir, 6.0f);
    cur[0] -= dir[0];
    cur[1] += dir[2];
    if (cur[0] < 84.0f) cur[0] = 84.0f;
    else if (cur[0] > 428.0f) cur[0] = 428.0f;
    if (cur[1] < 84.0f) cur[1] = 84.0f;
    else if (cur[1] > 364.0f) cur[1] = 364.0f;
  }
  const int32_t ix = static_cast<int32_t>(cur[0] - 84.0f);
  wr_u32(pwork_u8(0x00681568U), 0U, static_cast<uint32_t>(ix));
  const int32_t iy = static_cast<int32_t>(cur[1] - 84.0f);
  wr_u32(pwork_u8(0x0068156cU), 0U, static_cast<uint32_t>(iy));
  const uint32_t pick = CL_Gs_PickScreenObject(
      ix, iy, ix + 168, iy + 168, 1U);
  wr_u32(pwork_u8(0x00681570U), 0U, pick);
  cur[2] = static_cast<float>(static_cast<int32_t>(pick));
  if (*menu_slot_u8(0x00ad2e9dU) != 0U &&
      CL_Handle_Resolve(rd_u32(menu_slot_u8(0x00ad2eccU), 0U)) != nullptr) { // 0x48038c: test %eax,%eax; je 0x480395
    ret = 1U;
  }
  CL_Gs_SetPickState(ret);
  out4[0] = static_cast<int32_t>(rd_u32(pwork_u8(0x00681568U), 0U));
  out4[1] = static_cast<int32_t>(rd_u32(pwork_u8(0x0068156cU), 0U));
  out4[2] = static_cast<int32_t>(rd_u32(pwork_u8(0x00681570U), 0U));
  out4[3] = static_cast<int32_t>(rd_u32(pwork_u8(0x00681574U), 0U));
  return ret;
}

// 0x004803d0 FUN_004803d0 (CL_Player_ConfirmLockTarget)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Player_ConfirmLockTarget(void* actor_obj) {
  const uint32_t u32 = CL_Player_FindTargetableUnit(actor_obj);
  uint8_t* unit = cl_ptr32_decode<uint8_t>(u32);
  if (!unit) return; // 0x4803e0: test %esi,%esi; je 0x48042c
  wr_u32(unit, 0x284U, 0U);
  if (static_cast<int32_t>(rd_u32(pwork_u8(0x00681570U), 0U)) == -1) {
    CL_Gs_NdcCursorToWorld(reinterpret_cast<float*>(unit + 0x264U),
                           CL_GLOBAL_PTR(float, g_LockCursorVec_005c7778, 0x005c7778));
  } else {
    CL_Gs_ScreenCursorToWorld(reinterpret_cast<float*>(unit + 0x264U),
                              CL_GLOBAL_PTR(float, g_LockCursorVec_005c7778, 0x005c7778));
  }
  unit[0x1df9] = 6U;
  CL_Actor_SetState(unit, 0x10U);
}

// 0x00450e00 FUN_00450e00 (CL_Player_Substate2Tick)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Player_Substate2Tick(void* actor_obj) {
  uint8_t* act = static_cast<uint8_t*>(actor_obj);
  if (CL_Player_CheckFall(act) != 0U) {
    *menu_slot_u8(0x00ad2e9fU) = 0U;
    return;
  }
  const uint8_t st = act[0x1da];
  if (st == 0U) {
    const uint16_t clip = rd_u16(act, 0x6a4U);
    if (clip != 0x22cU && clip != 0x22eU) {
      CL_Cpc_SetMotionClipBlend(act, 0x22cU, 0x28U);
    }
    CL_Player_ResetLockCursor();
    *menu_slot_u8(0x00ad2e9fU) = 1U;
    act[0x1e11] = 1U;
    uint8_t* sq = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x288U));
    if (sq) wr_u32(sq, 0xa8U, rd_u32(act, 0x744U));
    wr_i16(act, 0x1dcU, 0x1e);
    wr_i16(act, 0x1deU, 0x1e);
    act[0x1da] = 1U;
  } else if (st == 1U) {
    *menu_slot_u8(0x00ad2e9fU) = 1U;
    const int16_t t = static_cast<int16_t>(rd_i16(act, 0x1dcU) - 1);
    wr_i16(act, 0x1dcU, t);
    act[0x1e11] = 1U;
    if (t <= 0) act[0x1da] = 2U;
  } else if (st == 2U) {
    act[0x1e11] = 0U;
    *menu_slot_u8(0x00ad2e9fU) = 2U;
    if (*menu_slot_u8(0x00ad6384U) != 0U || (*menu_slot_u8(0x00ad2ecaU) & 4U) != 0U) {
      *menu_slot_u8(0x00ad2eb0U) = 0U;
      act[0x1da] = 3U;
      return;
    }
    if ((rd_u32(act, 0x1e74U) & static_cast<uint32_t>(cfg_btn_mask(0x08U))) != 0U) {
      *menu_slot_u8(0x00ad2e9fU) = 0U;
      act[0x1df9] = 4U;
      CL_Actor_SetState(act, 0x10U);
      return;
    }
    int16_t t = static_cast<int16_t>(rd_i16(act, 0x1deU) - 1);
    wr_i16(act, 0x1deU, t);
    if (t <= 0) {
      wr_i16(act, 0x1deU, 0x1e);
      int16_t sp = static_cast<int16_t>(rd_i16(mc_u8(), 0x14U) - 5);
      if (sp < 0) sp = 0;
      wr_i16(mc_u8(), 0x14U, sp);
    }
    if (*menu_slot_u8(0x00ad2e91U) != 1U ||
        (rd_u32(act, 0x1e6cU) & static_cast<uint32_t>(cfg_btn_mask(0x02U))) == 0U ||
        rd_i16(mc_u8(), 0x14U) <= 0) {
      *menu_slot_u8(0x00ad2eb0U) = 0U;
      act[0x1da] = 3U;
      return;
    }
    int32_t cur_out[4] = {};
    CL_Player_MoveLockCursor(act, cur_out);
    CL_Player_ConfirmLockTarget(act);
  } else if (st == 3U) {
    *menu_slot_u8(0x00ad2e9fU) = 3U;
    CL_Cpc_SetMotionClip(act, 0x230U);
    act[0x1da] = 4U;
  } else if (st == 4U) {
    if (act[0x716] != 0U) {
      *menu_slot_u8(0x00ad2e9fU) = 0U;
      CL_Actor_SetState(act, 0U);
    }
  }
}

// 0x00450df0 FUN_00450df0 (CL_Player_Substate2Entry)
// @verified: emu_ab
// @vita: yes
static void CL_CDECL substate2_tick(uint8_t* act) {
  CL_Player_Substate2Tick(act);
}

// 0x00451370 FUN_00451370 (CL_Legion_SummonCommand)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Legion_SummonCommand(void* actor_obj) {
  uint8_t* act = static_cast<uint8_t*>(actor_obj);
  uint8_t* squad = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x288U));
  uint32_t rem = squad[0xac];
  for (uint32_t off = 0x58U; rem != 0U; off += 4U) {
    const uint32_t u32 = rd_u32(squad, off);
    if (u32 != 0U) {
      uint8_t* u = cl_ptr32_decode<uint8_t>(u32);
      if (u && u[0x1d7] == 0U) {
        u[0x1df9] = 8U;
        CL_Actor_SetState(u, 0x10U);
      }
      --rem;
    }
  }
}

// 0x004513c0 FUN_004513c0 (CL_Player_Substate5Tick)
// @verified: emu_ab
// @vita: yes
static void CL_CDECL substate5_tick(uint8_t* act) {
  wr_i16(act, 0x1e08U, -1);
  if (act[0x1da] == 0U) {
    CL_Cpc_SetMotionClipBlend(act, 0x250U, 0x1eU);
    CL_Legion_SummonCommand(act);
    act[0x1da] = static_cast<uint8_t>(act[0x1da] + 1U);
  } else if (act[0x1da] == 1U && act[0x716] != 0U) {
    wr_i16(act, 0x1e08U, 0);
    CL_Actor_SetState(act, 0U);
  }
}

// 0x004528b0 FUN_004528b0 (CL_Player_Substate21Tick)
// @verified: emu_ab
// @vita: yes
static void CL_CDECL substate21_tick(uint8_t* act) {
  const uint8_t st = act[0x1da];
  if (st == 0U) {
    wr_u32(act, 0x1dd4U, rd_u32(act, 0x744U));
    wr_u32(act, 0x284U, 0U);
    const uint32_t th = rd_u32(act, 0x1b4U);
    uint8_t* cur = cl_ptr32_decode<uint8_t>(rd_u32(menu_slot_u8(0x00ad6160U), 0U));
    bool in_list = false;
    while (cur != nullptr) { // 0x4528f0: cmp %ebx,%eax; je 0x4529c2
      if (cl_ptr32_encode(cur) == th) { in_list = true; break; }
      cur = cl_ptr32_decode<uint8_t>(rd_u32(cur, 0x0cU));
    }
    if (in_list && th != 0U) {
      uint8_t* target = static_cast<uint8_t*>(CL_Handle_Resolve(rd_u32(cl_ptr32_decode<uint8_t>(th), 0U)));
      if (target && target[0x1e] == 0U) {
        float diff[4] = {};
        CL_Vec4_SubProxy(diff, reinterpret_cast<const float*>(target + 0x750U),
                         reinterpret_cast<const float*>(act + 0x750U));
        diff[1] = 0.0f;
        if (CL_Vec3_LengthProxy(diff) > 0.0f) {
          float y = CL_Vec3_Atan2XZ(diff);
          if (y < -kPi) y = -kPi;
          else if (y > kPi) y = kPi;
          wr_f32(act, 0x744U, y);
          wr_f32(act, 0x1dd4U, y);
        }
      }
    }
    CL_Fx_SpawnAssistCrest(reinterpret_cast<uint32_t*>(act), 3U);
    wr_i16(act, 0x1dcU, 0);
    wr_i16(act, 0x1deU, 0x14);
    wr_i16(act, 0x1e0U, 0);
    act[0x1da] = 1U;
  } else if (st == 1U) {
    const int16_t d = rd_i16(act, 0x1deU);
    wr_i16(act, 0x1e08U, -1);
    wr_i16(act, 0x1e0U, d);
    if (rd_i16(act, 0x1dcU) != 0) {
      uint8_t* target = static_cast<uint8_t*>(CL_Handle_Resolve(rd_u32(act, 0x284U)));
      if (target && target[0x1e] == 0U) {
        float diff[4] = {};
        CL_Vec4_SubProxy(diff, reinterpret_cast<const float*>(target + 0x750U),
                         reinterpret_cast<const float*>(act + 0x750U));
        diff[1] = 0.0f;
        if (CL_Vec3_LengthProxy(diff) > 0.0f) {
          float y = CL_Vec3_Atan2XZ(diff);
          if (y < -kPi) y = -kPi;
          else if (y > kPi) y = kPi;
          wr_f32(act, 0x744U, y);
          wr_f32(act, 0x1dd4U, y);
        }
      }
    }
    const int16_t c1dc = rd_i16(act, 0x1dcU);
    act[0x1d3] = (c1dc != 0) ? 0x0fU : 0x08U;
    wr_u32(act, 0x284U, 0U);
    act[0x18e] = 0U;
    wr_i16(act, 0x1e08U, 0x0f);
    CL_Cpc_SetMotionClip(act, 0x252U);
    CL_Pad_SetVibration(10, 0x14, 0x50, 0, 0);
    act[0x188] = 0U;
    CL_Fx_SpawnFinisherWave(rd_u32(act, 0U));
    act[0x1da] = 2U;
  } else if (st == 2U) {
    if (act[0x18e] != 0U) {
      uint8_t* t = static_cast<uint8_t*>(CL_Handle_Resolve(rd_u32(act, 0x154U)));
      if (t && t[0x1e] == 0U) wr_u32(act, 0x284U, rd_u32(t, 0U));
    }
    if (rd_i16(act, 0x6a8U) == 3) {
      CL_Fx_SpawnSlashShockwave(reinterpret_cast<uint32_t*>(act), 0x2dU);
    }
    if (rd_i16(act, 0x6a8U) >= 0x14) {
      act[0x188] = 1U;
      wr_i16(act, 0x1e08U, 0);
      act[0x1da] = 5U;
      if (CL_Player_IsButtonEnabled(4U, 2U) != 0U && rd_u32(act, 0x284U) != 0U) {
        if (CL_Enemy_FindNearestTarget(act, 0.01f, 48.0f, -1.0f) != nullptr) { // 0x452bc5: test %eax,%eax; je 0x452c04
          const uint32_t cur_t = rd_u32(act, 0x284U);
          wr_u32(act, 0x284U, 0U);
          for (int16_t i = 0; i < 4; ++i) {
            const uint8_t* wcs = CL_GLOBAL_PTR(uint8_t, g_WallColScratch, 0x00b1db48);
            const uint32_t vis_u32 = rd_u32(wcs + 0x48U, static_cast<size_t>(i) * 8U);
            uint8_t* ve = cl_ptr32_decode<uint8_t>(vis_u32);
            if (ve && rd_u32(ve, 0U) != cur_t) {
              wr_u32(act, 0x284U, rd_u32(ve, 0U));
              break;
            }
          }
        }
        if (rd_u32(act, 0x284U) != 0U) act[0x1da] = 3U;
      }
    }
  } else if (st == 3U) {
    const uint32_t cur = CL_GLOBAL_PTR(uint32_t, g_PadBtnCur, 0x00ad9d0c)[0];
    if ((cur & static_cast<uint32_t>(cfg_btn_mask(0U))) != 0U) {
      act[0x1da] = 5U;
    } else if (rd_i16(act, 0x6a8U) > 0x17) {
      act[0x1da] = (rd_u32(act, 0x284U) == 0U) ? 5U : 4U;
    }
  } else if (st == 4U) {
    const int16_t rem = static_cast<int16_t>(rd_i16(act, 0x1e0U) - 1);
    wr_i16(act, 0x1e0U, rem);
    if (rem <= 0) {
      act[0x1da] = 5U;
    } else {
      const uint32_t cur = CL_GLOBAL_PTR(uint32_t, g_PadBtnTrigArr, 0x00ad9cf8)[0];
      if ((cur & static_cast<uint32_t>(cfg_btn_mask(0U))) != 0U) {
        int16_t d = rd_i16(act, 0x1deU);
        if (d > 4) d = static_cast<int16_t>(d - 2);
        if (d < 4) d = 4;
        wr_i16(act, 0x1deU, d);
        wr_i16(act, 0x1dcU, static_cast<int16_t>(rd_i16(act, 0x1dcU) + 1));
        act[0x1da] = 1U;
      }
    }
  } else if (st == 5U) {
    if (rd_i16(act, 0x6a8U) > static_cast<int32_t>(rd_u16(act, 0x6a6U)) - 0x14) {
      wr_i16(act, 0x1e08U, 0);
      act[0x188] = 1U;
      if (CL_Player_CheckAttackTrigger(act) != 0U ||
          CL_Player_CheckJumpButton(act) != 0U ||
          CL_Player_CheckMoveTransition(act) != 0U) {
        return;
      }
    }
    if (act[0x716] != 0U) {
      act[0x1da] = 6U;
      wr_i16(act, 0x1e08U, 0);
      act[0x188] = 1U;
      CL_Actor_SetState(act, 0U);
    }
  } else if (st == 6U) {
    wr_i16(act, 0x1e08U, 0);
    act[0x188] = 1U;
    CL_Actor_SetState(act, 0U);
  }
  if (rd_i16(act, 0x6a8U) > 0x10 && CL_Player_CheckFall(act) != 0U) {
    wr_i16(act, 0x1e08U, 0);
    act[0x188] = 1U;
  }
}

// 0x00452d90 FUN_00452d90 (CL_Player_Substate22Tick)
// @verified: emu_ab
// @vita: yes
static void CL_CDECL substate22_tick(uint8_t* act) {
  if (CL_Player_CheckFall(act) != 0U) {
    act[0x1df9] = 0xffU;
    return;
  }
  const uint8_t st = act[0x1da];
  if (st == 0U) {
    const uint32_t clip = (CL_Player_IsButtonEnabled(0U, 2U) != 0U) ? 0x236U : 0x258U;
    CL_Cpc_SetMotionClip(act, clip);
    CL_Fx_SpawnAssistCrest(reinterpret_cast<uint32_t*>(act), 3U);
    wr_i16(act, 0x1e2U, 0);
    act[0x1da] = 1U;
  } else if (st == 1U) {
    const int16_t frm = static_cast<int16_t>(rd_i16(act, 0x1e2U) + 1);
    wr_i16(act, 0x1e2U, frm);
    const uint8_t ss = act[0x1df9];
    if (static_cast<int32_t>(frm) == static_cast<int32_t>(kComboParams[ss][4])) {
      wr_u32(pwork_u8(0x00681358U), 0U, CL_Fx_CreateSlashTrail(act, kComboParams[ss][5], 0U));
    }
    if (rd_i16(act, 0x6a8U) == 10) {
      CL_Pad_SetVibration(10, 0x1e, 100, 2, 0);
    }
    if (rd_i16(act, 0x6a8U) >= static_cast<int32_t>(rd_u16(act, 0x6a6U)) - static_cast<int32_t>(kComboParams[act[0x1df9]][6])) {
      if (CL_Player_CheckJumpButton(act) != 0U || CL_Player_CheckMoveTransition(act) != 0U) {
        act[0x1df9] = 0xffU;
        return;
      }
    }
    if (act[0x716] != 0U) {
      act[0x1da] = 2U;
      CL_Actor_SetState(act, 0U);
    }
  } else if (st == 2U) {
    CL_Actor_SetState(act, 0U);
  }
}

extern "C" uint32_t CL_CDECL CL_Player_IsButtonEnabled(uint32_t btn_slot, int32_t min_level);       // 0x0047dbb0
extern "C" void*    CL_CDECL CL_Fx_SpawnAssistCrest(uint32_t* actor_ptr, uint32_t mode);            // 0x0048dbb0
extern "C" void     CL_CDECL CL_Proj_SpawnLockOnStrike(const uint32_t* owner, int32_t mode);        // 0x004acdb0
extern "C" void     CL_CDECL CL_Proj_SpawnBeamLock(const uint32_t* owner);                          // 0x004ad1d0

// 0x00451b40 FUN_00451b40 (CL_Player_SubstateBurstSlash - substate 0x0f / Circle button)
// @verified: emu_ab
// @vita: yes
static void CL_CDECL substate_burst_slash_tick(uint8_t* act) {
  uint16_t& burst_flag = *reinterpret_cast<uint16_t*>(pwork_u8(0x00681368U));
  int16_t&  burst_win  = *reinterpret_cast<int16_t*>(pwork_u8(0x0068136aU));
  if (CL_Player_CheckFall(act) != 0U) {
    return;
  }
  wr_i16(act, 0x1e2U, static_cast<int16_t>(rd_i16(act, 0x1e2U) + 1));
  const uint32_t btn_mask = static_cast<uint32_t>(cfg_btn_mask(0x06U));
  switch (act[0x1da]) {
    case 0:
      CL_Gcs_QueueBanner(0x0cU);
      burst_flag = 1U;
      CL_Cpc_SetMotionClipBlend(act, 0x20aU, 5U);
      act[0x1da] = 1U;
      CL_Proj_SpawnBeamLock(reinterpret_cast<const uint32_t*>(act));
      *menu_slot_u8(0x00ad2e9eU) = 0U;
      act[0x18e] = 0U;
      return;
    case 1:
      if (burst_flag == 1U) {
        if ((btn_mask & rd_u32(act, 0x1e6cU)) == 0U) {
          if (rd_i16(act, 0x6a8U) < 0x14) {
            burst_flag = 0U;
            goto check_combo_cancel;
          }
          burst_flag = 2U;
        }
      check_phase2_enter:
        if (rd_i16(act, 0x6a8U) == 0x1d &&
            CL_Handle_Resolve(rd_u32(menu_slot_u8(0x00ad2ea0U), 0U)) != nullptr && // 0x451c0e: test %eax,%eax; je 0x451c39
            CL_Player_IsButtonEnabled(2U, 0) != 0U) {
          burst_flag = 0U;
          burst_win = 0x0c;
        enter_phase2:
          CL_Cpc_SetMotionClipBlend(act, 0x20cU, 10U);
          act[0x1da] = 2U;
          return;
        }
        if (burst_flag == 0U) {
          goto check_combo_cancel;
        }
      } else {
        if (burst_flag != 0U) {
          goto check_phase2_enter;
        }
      check_combo_cancel:
        if (act[0x1db] != 0U && rd_i16(act, 0x1deU) <= rd_i16(act, 0x6a8U)) {
          if (static_cast<int8_t>(act[0x1db]) == -1) {
            CL_Player_CheckDirPadOrJump(act);
            return;
          }
          act[0x1df9] = act[0x1e0];
          CL_Actor_SetState(act, 0x10U);
          return;
        }
      }
      {
        const int32_t win = static_cast<int32_t>(rd_u16(act, 0x6a6U)) -
                            static_cast<int32_t>(kComboParams[act[0x1df9]][6]);
        if (win <= rd_i16(act, 0x6a8U)) {
          goto check_cancel_actions;
        }
      }
      break;
    case 2:
      if ((btn_mask & rd_u32(act, 0x1e74U)) != 0U &&
          (0x1f - static_cast<int32_t>(burst_win)) < static_cast<int32_t>(rd_i16(act, 0x6a8U))) {
        burst_flag = 1U;
      }
      if (rd_i16(act, 0x6a8U) == 0x20) {
        if (CL_Player_IsButtonEnabled(2U, 2) == 0U || burst_flag == 0U) {
          CL_Proj_SpawnLockOnStrike(reinterpret_cast<const uint32_t*>(act), 0);
        } else {
          if (2 < burst_win) {
            burst_win = static_cast<int16_t>(burst_win - 3);
          }
          burst_flag = 0U;
          CL_Fx_SpawnAssistCrest(reinterpret_cast<uint32_t*>(act), 3U);
          CL_Proj_SpawnLockOnStrike(reinterpret_cast<const uint32_t*>(act), 1);
          act[0x1da] = 3U;
        }
      }
      if (act[0x716] == 0U) {
        const int32_t win = static_cast<int32_t>(rd_u16(act, 0x6a6U)) - 0x28;
        if (win <= rd_i16(act, 0x6a8U)) {
          goto check_cancel_actions;
        }
        break;
      }
    check_cancel_actions:
      if (CL_Player_CheckAttackTrigger(act) != 0U) return;
      if (CL_Player_CheckJumpButton(act) != 0U) return;
      if (CL_Player_CheckMoveTransition(act) != 0U) return;
      break;
    case 3:
      if ((btn_mask & rd_u32(act, 0x1e6cU)) == 0U) {
        burst_flag = 1U;
      }
      if (rd_i16(act, 0x6a8U) == 0x24) {
        CL_Cpc_SetMotionClipBlend(act, 0U, 0x28U);
        act[0x1da] = 4U;
      }
      return;
    case 4:
      if ((btn_mask & rd_u32(act, 0x1e6cU)) == 0U) {
        burst_flag = 1U;
      }
      if (rd_i16(act, 0x6a8U) != 10) {
        return;
      }
      if (CL_Handle_Resolve(rd_u32(menu_slot_u8(0x00ad2ea0U), 0U)) != nullptr && // 0x451e25: test %eax,%eax; je 0x451eec
          burst_flag == 0U) {
        CL_Cpc_SetMotionClipBlend(act, 0x25aU, 0x1eU);
        act[0x1da] = 5U;
        return;
      }
      act[0x1da] = 7U;
      return;
    case 5:
      if ((btn_mask & rd_u32(act, 0x1e6cU)) == 0U) {
        burst_flag = 1U;
      }
      if (rd_i16(act, 0x6a8U) == 0x12) {
        burst_flag = 0U;
        CL_Proj_SpawnLockOnStrike(reinterpret_cast<const uint32_t*>(act), 2);
      }
      if (rd_i16(act, 0x6a8U) != 0x1f) {
        return;
      }
      if (CL_Handle_Resolve(rd_u32(menu_slot_u8(0x00ad2ea0U), 0U)) == nullptr || // 0x451ea6: test %eax,%eax; je 0x451eec
          burst_flag != 0U) {
        act[0x1da] = 7U;
        return;
      }
      goto enter_phase2;
    case 6:
      if (rd_i16(act, 0x6a8U) == 0x20) {
        CL_Proj_SpawnLockOnStrike(reinterpret_cast<const uint32_t*>(act), 0);
      }
      break;
    default:
      CL_Actor_SetState(act, 0U);
      return;
  }
  if (act[0x716] == 0U) {
    return;
  }
  act[0x1da] = 7U;
}



// ---------------------------------------------------------------------------
// 0x0044f660 FUN_0044f660 (CL_Player_ResetAttackFlags)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Player_ResetAttackFlags(void) {
  wr_u32(CL_GLOBAL_PTR(uint8_t, g_PlayerWorkVars, 0x00681320), 0x00681358U - 0x00681320U, 0U);
}

// ---------------------------------------------------------------------------
// 0x0044f670 FUN_0044f670 (CL_Player_AttackCooldownUpdate)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Player_AttackCooldownUpdate(uint8_t* act) {
  if (act[0x1d9] != 0U) {
    if (act[0x1df9] < 23U) {
      CLPlayerStateFn fn = reinterpret_cast<CLPlayerStateFn>(
          cl_ptr32_decode<void>(g_Desc0.substate_ptrs[act[0x1df9]]));
      if (fn) fn(act);
    }
    return;
  }
  const uint8_t ss = act[0x1df9];
  act[0x1d9] = 1U;
  wr_u16(act, 0x1e2U, 0U);
  wr_u16(act, 0x1e0U, 0U);
  wr_u16(act, 0x1deU, 0U);
  wr_u16(act, 0x1dcU, 0U);
  act[0x1db] = 0U;
  act[0x1da] = 0U;
  wr_u32(act, 0x1dd4U, rd_u32(act, 0x744U));
  if (ss == 5U) return;
  if (act[0x1df6] == 1U && ss == 6U) {
    act[0x1df9] = (rd_f32(act, 0x1f8U) < 0.0f) ? 0x0dU : 0x0eU;
    if (act[0x1df9] < 23U) {
      CL_Cpc_SetMotionClip(act, kComboParams[act[0x1df9]][0]);
    }
  }
  const uint8_t ss2 = act[0x1df9];
  if (ss2 < 23U && kComboParams[ss2][0] != 0U) {
    CL_Cpc_SetMotionClipBlend(act, kComboParams[ss2][0], 3U);
  }
}

extern "C" uint32_t CL_CDECL CL_Player_CanRisingSlash(void* actor_obj);
extern "C" uint32_t CL_CDECL CL_Player_CanDashSlash(const void* actor_obj);

// ---------------------------------------------------------------------------
// 0x0044f760 FUN_0044f760 (CL_Player_SubstateTickDispatch)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Player_SubstateTickDispatch(void* actor_obj) {
  uint8_t* act = static_cast<uint8_t*>(actor_obj);
  uint8_t& cool = *menu_slot_u8(0x00ad2e9cU);
  if (cool > 0U) --cool;
  if (act[0x1df7] != 0x10U) return;
  const uint8_t ss = act[0x1df9];
  if (ss > 0x16U || ss == 0xffU) return;
  const int32_t min_f = static_cast<int32_t>(kComboParams[ss][1]);
  if (min_f == 0) return;
  if (act[0x1df6] != 0U || act[0x1db] != 0U) return;
  const int32_t frm = rd_i16(act, 0x1e2U);
  if (frm < min_f || frm > static_cast<int32_t>(kComboParams[ss][2])) return;

  const uint32_t trig = rd_u32(act, 0x1e74U);
  const uint8_t* mc = mc_u8();
  bool buffered = false;
  if ((trig & cfg_btn_mask(0x08U)) != 0U) {
    const uint8_t leg_id = mc[0x06U + mc[0x02U]];
    if (CL_Player_CheckLegionSp(act, 0, leg_id) != 0U) {
      act[0x1db] = 1U;
      wr_u16(act, 0x1e0U, (*menu_slot_u8(0x00ad2e91U) == 1U) ? 4U : 0U);
      buffered = true;
    }
  }
  if (!buffered && (trig & cfg_btn_mask(0x02U)) != 0U && // 0x44f869: test %eax,%ecx; je 0x44f8c8
      *menu_slot_u8(0x00ad2e91U) == 0U && *menu_slot_u8(0x00ad2e8dU) == 0U &&
      mc[0x02U] != 0xffU) {
    const uint8_t leg_id = mc[0x06U + mc[0x02U]];
    if (CL_Player_CheckLegionSp(act, 1, leg_id) != 0U) {
      *menu_slot_u8(0x00ad2eb1U) = leg_id;
      act[0x1db] = 1U;
      wr_u16(act, 0x1e0U, 1U);
      buffered = true;
    }
  }
  if (!buffered && (trig & cfg_btn_mask(0x06U)) != 0U) { // 0x44f8d6: test %eax,%ecx; je 0x44f90a
    if (CL_Handle_Resolve(rd_u32(menu_slot_u8(0x00ad2ea0U), 0U)) == nullptr && // 0x44f8e9: test %eax,%eax; jne 0x44f90a
        *menu_slot_u8(0x00ad2ec8U) == 0U) {
      act[0x1db] = 1U;
      wr_u16(act, 0x1e0U, 0x0fU);
      buffered = true;
    }
  }
  if (!buffered && (trig & cfg_btn_mask(0x00U)) != 0U) { // 0x44f91a: test %eax,%ecx; je 0x44f9b0
    if (CL_Player_IsButtonEnabled(0, 0) != 0U && CL_Player_CanDashSlash(act) != 0U &&
        ss != 0x0bU && ss != 0x13U) {
      wr_u16(act, 0x1e68U, 0U);
      act[0x1db] = 1U;
      wr_u16(act, 0x1e0U, 0x0bU);
    } else if (CL_Player_IsButtonEnabled(1, 0) != 0U && ss != 0x11U &&
               CL_Player_CanRisingSlash(act) != 0U) {
      act[0x1db] = 1U;
      wr_u16(act, 0x1e0U, 0x11U);
    } else {
      act[0x1db] = 1U;
      wr_u16(act, 0x1e0U, 6U);
    }
    buffered = true;
  }
  if (!buffered && (trig & cfg_btn_mask(0x04U)) != 0U) { // 0x44f9bd: test %edx,%ecx; je 0x44fa16
    if (CL_Player_CheckDirPad(act) != 0U) {
      act[0x1db] = 0xffU;
    } else {
      act[0x1db] = 1U;
      wr_u16(act, 0x1e0U, 0x10U);
    }
    buffered = true;
  }
  if (buffered) {
    const uint8_t cur_ss = act[0x1df9];
    const int16_t win = (cur_ss < 23U) ? static_cast<int16_t>(kComboParams[cur_ss][3]) : 0;
    const int16_t f = rd_i16(act, 0x6a8U);
    wr_i16(act, 0x1deU, (f >= win) ? f : win);
  }
}

// ---------------------------------------------------------------------------
// 0x00453050 FUN_00453050 (CL_Player_IsAboveFloor8)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" uint32_t CL_CDECL CL_Player_IsAboveFloor8(const void* actor_obj) {
  const uint8_t* act = static_cast<const uint8_t*>(actor_obj);
  return (rd_f32(act, 0x240U) - 8.0f < rd_f32(act, 0x754U)) ? 0U : 1U;
}

// ---------------------------------------------------------------------------
// 0x00452ee0 FUN_00452ee0 (CL_Player_CanRisingSlash)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" uint32_t CL_CDECL CL_Player_CanRisingSlash(void* actor_obj) {
  uint8_t* act = static_cast<uint8_t*>(actor_obj);
  if (act[0x1df6] != 0U || *menu_slot_u8(0x00ad2e98U) == 0U || rd_i16(act, 0x1e5cU) == -1) return 0U;
  if (act[0x1e11] != 0U) {
    if (CL_Player_GetStickYawDiff(act, 1) < k2Pi3) return 1U;
  }
  if (CL_Player_GetStickYawDiff(act, 1) < k2Pi3) {
    CL_Player_LerpFloatWrapPi(reinterpret_cast<float*>(act + 0x740U), rd_f32(act, 0x1e60U), 0.78539819f);
    wr_u32(act, 0x1dd4U, rd_u32(act, 0x744U));
    return 1U;
  }
  return 0U;
}

// ---------------------------------------------------------------------------
// 0x00452f80 FUN_00452f80 (CL_Player_CanDashSlash)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" uint32_t CL_CDECL CL_Player_CanDashSlash(const void* actor_obj) {
  const uint8_t* act = static_cast<const uint8_t*>(actor_obj);
  if (act[0x1df6] != 0U || *menu_slot_u8(0x00ad2e98U) == 0U || rd_i16(act, 0x1e5cU) == -1) return 0U;
  return (CL_Player_GetStickYawDiff(act, 1) >= k2Pi3) ? 1U : 0U;
}

// ---------------------------------------------------------------------------
// 0x00453300 FUN_00453300 (CL_Player_TryGroundSlash)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" uint32_t CL_CDECL CL_Player_TryGroundSlash(void* actor_obj) {
  uint8_t* act = static_cast<uint8_t*>(actor_obj);
  if ((rd_u32(act, 0x1e74U) & cfg_btn_mask(0x00U)) == 0U) return 0U;
  if (CL_Player_CanDashSlash(act) != 0U && CL_Player_IsButtonEnabled(0, 1) != 0U) {
    wr_u16(act, 0x1e68U, 1U);
    act[0x1df9] = 0x0bU;
    return 1U;
  }
  if (CL_Player_IsButtonEnabled(1, 0) != 0U && CL_Player_CanRisingSlash(act) != 0U) {
    act[0x1df9] = 0x11U;
    return 1U;
  }
  act[0x1df9] = 6U;
  return 1U;
}

// ---------------------------------------------------------------------------
// 0x00453390 FUN_00453390 (CL_Player_TryBurstSlash)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" uint32_t CL_CDECL CL_Player_TryBurstSlash(void* actor_obj) {
  uint8_t* act = static_cast<uint8_t*>(actor_obj);
  if ((rd_u32(act, 0x1e74U) & cfg_btn_mask(0x06U)) == 0U) return 0U;
  if (CL_Handle_Resolve(rd_u32(menu_slot_u8(0x00ad2ea0U), 0U)) != nullptr) return 0U; // 0x4533b6: test %eax,%eax; jne 0x4533db
  if (*menu_slot_u8(0x00ad2ec8U) != 0U) return 0U;
  if (*reinterpret_cast<const int16_t*>(pwork_u8(0x00681548U)) != 0) return 0U;
  act[0x1df9] = 0x0fU;
  return 1U;
}

extern "C" uint32_t CL_CDECL CL_Player_TrySpecialAttack(void* actor_obj);
extern "C" uint32_t CL_CDECL CL_Player_TryAssistBtn(void* actor_obj);
extern "C" void CL_CDECL CL_Player_AssistAndLegionDispatch(void* actor_obj);
extern "C" void CL_CDECL CL_Player_SubstateSummon(void* actor_obj);
extern "C" void CL_CDECL CL_Player_SubstateAssist(void* actor_obj);
extern "C" void CL_CDECL CL_Player_SubstateForce(void* actor_obj);
extern "C" void CL_CDECL CL_Player_SubstateRecall(void* actor_obj);
extern "C" void CL_CDECL CL_Player_SquadReset(int32_t mode);

// ---------------------------------------------------------------------------
// 0x00453080 FUN_00453080 (CL_Player_TryAirSlash)
// Disassembly: 0x00453080..0x004530cf
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" uint32_t CL_CDECL CL_Player_TryAirSlash(void* actor_obj) {
  uint8_t* act = static_cast<uint8_t*>(actor_obj);
  if ((rd_u32(act, 0x1e74U) & cfg_btn_mask(0x00U)) == 0U) return 0U;
  act[0x1df9] = 0xffU;
  if (rd_f32(act, 0x1f8U) < 0.0f || CL_Player_IsAboveFloor8(act) != 0U) {
    act[0x1df9] = 6U;
    return 1U;
  }
  return 0U;
}

// ---------------------------------------------------------------------------
// 0x004533e0 FUN_004533e0 (CL_Player_TryGroundSpecialInput)
// Disassembly: 0x004533e0..0x00453440
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" uint32_t CL_CDECL CL_Player_TryGroundSpecialInput(void* actor_obj) {
  uint8_t* act = static_cast<uint8_t*>(actor_obj);
  if (rd_i16(act, 0x1e0cU) <= 0) return 0U;
  if (act[0x1df6] == 1U) {
    if (act[0x1df9] == 0x10U) return 0U;
    if (CL_Player_TryAirSlash(act) == 0U) return 0U;
    CL_Actor_SetState(act, 0x10U);
    return 1U;
  }
  if (CL_Player_TrySpecialAttack(act) != 0U ||
      CL_Player_TryAssistBtn(act) != 0U ||
      CL_Player_TryGroundSlash(act) != 0U ||
      CL_Player_TryBurstSlash(act) != 0U) {
    CL_Actor_SetState(act, 0x10U);
    return 1U;
  }
  return 0U;
}

// ---------------------------------------------------------------------------
// 0x00451430 FUN_00451430 (CL_Player_SetupTrailPos)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Player_SetupTrailPos(const float* pos) {
  memcpy(pwork_u8(0x00681328U), pos, 16U);
}

// ---------------------------------------------------------------------------
// 0x004537a0 FUN_004537a0 (CL_Player_InitArciaState)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Player_InitArciaState(void* actor_obj) {
  uint8_t* act = static_cast<uint8_t*>(actor_obj);
  wr_u16(act, 0x1ec0U, 0U);
  wr_u16(act, 0x1ec2U, 0U);
  act[0x1ecc] = 0U;
  wr_u16(act, 0x1e08U, 0x3cU);
  CL_Actor_SetState(act, 0U);
}

extern "C" void CL_CDECL CL_Unk00432ff0(void);  // 0x00432ff0
extern "C" void CL_CDECL CL_Unk00434360(void);  // 0x00434360
extern "C" void CL_CDECL CL_Unk00434850(void);  // 0x00434850

// ---------------------------------------------------------------------------
// 0x004f4db0 FUN_004f4db0 (CL_Actor_InitClothOrWing)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Actor_InitClothOrWing(void* actor_obj) {
  uint8_t* act = static_cast<uint8_t*>(actor_obj);
  switch (rd_u16(act, 0x1ceU)) {
    case 0U:
      CL_Unk00432ff0();
      return;
    case 1U:
      CL_Unk00434360();
      return;
    case 0x10U:
    case 0x11U:
      CL_Unk00434850();
      return;
    default:
      return;
  }
}

// ---------------------------------------------------------------------------
// 0x0047a7b0 FUN_0047a7b0 (CL_Player_SpawnAt)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Player_SpawnAt(void* actor_obj, const float* pos4, const float* rot4) {
  uint8_t* act = static_cast<uint8_t*>(actor_obj);
  float* p750 = reinterpret_cast<float*>(act + 0x750U);
  float* p234 = reinterpret_cast<float*>(act + 0x234U);
  float* p224 = reinterpret_cast<float*>(act + 0x224U);
  memcpy(p750, pos4, 16U);
  const uint64_t fl = CL_Stage_EvalFloor(p234, p750);
  wr_u32(act, 0x1de8U, static_cast<uint32_t>(fl & 0xffffffffULL));
  wr_u32(act, 0x1decU, static_cast<uint32_t>((fl >> 32U) & 0xffffffffULL));
  p750[1] = p234[3];
  memcpy(p224, p750, 16U);

  if (act == reinterpret_cast<const uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_Player0Buf, 0x00ad9f28))) {
    memcpy(menu_slot_u8(0x00ad2e58U), p750, 16U);
    if (rd_u16(act, 0x1ceU) == 1U) {
      CL_Player_InitArciaState(act);
    } else {
      CL_Player_SetupTrailPos(pos4);
    }
  }
  CL_Vec3_SetLen(p234, p234, 1.0f);
  if (rot4) {
    memcpy(act + 0x740U, rot4, 16U);
  }
  wr_f32(act, 0x112cU, 1.0f);
  wr_f32(act, 0x1dd4U, rd_f32(act, 0x744U));
  wr_u32(act, 0x1120U, 0U); wr_u32(act, 0x1124U, 0U); wr_u32(act, 0x1128U, 0U);
  wr_u32(act, 0x1110U, 0U); wr_u32(act, 0x1114U, 0U); wr_u32(act, 0x1118U, 0U); wr_f32(act, 0x111cU, 1.0f);

  CL_Actor_InitClothOrWing(act);
  CL_Stage_BindActorSlot(act, p750);
}

extern "C" void CL_CDECL CL_Cloth_Step(void* actor_obj); // 0x00433190
extern "C" void CL_CDECL CL_Cloth_Hook_00433fd0(void* actor_v, int32_t pass_mode, int32_t stage); // 0x00433fd0
extern "C" void CL_CDECL CL_Cloth_HookArcia_004344f0(void* actor_v, int32_t pass_mode, int32_t stage); // 0x004344f0

// helper: initialize host/Vita 32-bit encoded CLActorDesc vtables
// 0x0047b560 (bounds 0x0047b560..0x0047b5c0, Sieg desc+0x54 / words[21] damage callback)
extern "C" uint32_t CL_CDECL CL_Player_DmgCb_0047b560(void* actor) {
  if (CL_Pad_SetVibration(0, 0, 0, 0, 0) == 0U) {                        // 0x0047b562..0x0047b56c
    (void)CL_Pad_SetVibration(6, 10, 0x50, -1, 0);                       // 0x0047b56e..0x0047b577
  }
  uint8_t* act = static_cast<uint8_t*>(actor);
  const int16_t hp = rd_i16(act, 0x1e0cU);                               // 0x0047b584
  const int32_t dmg = static_cast<int32_t>(rd_u32(act, 0x1e18U));        // 0x0047b58b
  const int32_t rem = static_cast<int32_t>(hp) - dmg;                    // 0x0047b591..0x0047b594
  if (rem > 0) {                                                         // 0x0047b597..0x0047b599
    act[0x23U] = 0U;                                                     // 0x0047b59b
    return 0U;
  }
  if (act[0x23U] == 0U && rem >= -0x29) {                                // 0x0047b5a3..0x0047b5ae
    act[0x23U] = 1U;                                                     // 0x0047b5b2
    wr_i16(act, 0x1e0cU, static_cast<int16_t>(static_cast<int32_t>(hp) - rem - 1)); // 0x0047b5b0..0x0047b5b7
  }
  return 0U;                                                             // 0x0047b5be
}

extern "C" void CL_CDECL CL_Player_State0_IdleInit(void*);
extern "C" void CL_CDECL CL_Player_State1_TurnInit(void*);
extern "C" void CL_CDECL CL_Player_State2_WalkInit(void*);
extern "C" void CL_CDECL CL_Player_State3_RunInit(void*);
extern "C" void CL_CDECL CL_Player_State5_LandInit(void*);
extern "C" void CL_CDECL CL_Player_StateKnockbackBlendInit(void*);
extern "C" void CL_CDECL CL_Player_StateDeathClip11cInit(void*);
extern "C" void CL_CDECL CL_Player_ToggleLegionAssistMode00455c90(void*);
extern "C" void CL_CDECL CL_Player_StateFallInit(void*);
extern "C" void CL_CDECL CL_Player_StateEmoteClip2Init(void*);
extern "C" void CL_CDECL CL_Player_StateGuardBreakInit(void*);
extern "C" void CL_CDECL CL_Player_State17_HitInit(void*);
extern "C" void CL_CDECL CL_Player_TurnYawStepTick(void*);
extern "C" void CL_CDECL CL_Player_State2_WalkTick(void*);
extern "C" void CL_CDECL CL_Player_State3_RunTick(void*);
extern "C" void CL_CDECL CL_Unk00455450(void*);
extern "C" void CL_CDECL CL_Unk00455a30(void*);
extern "C" void CL_CDECL CL_Player_StateAttackRecoveryTick(void*);
extern "C" void CL_CDECL CL_Unk00455c50(void*);
extern "C" void CL_CDECL CL_Unk00455d10(void*);
extern "C" void CL_CDECL CL_Actor_SpWaitAnimEnd00455da0(void*);
extern "C" void CL_CDECL CL_Player_StateRollOrStepTick(void*);

static void ensure_descs_init(void) {
  if (g_PlayerDescsInited) return;
  g_PlayerDescsInited = true;

  static const uint32_t kWords0[44] = {
    0x0000140aU, 0x00000400U, 0x3cf5c28fU, 0x3cf5c28fU, 0x3f400000U, 0x00000000U, 0x3f0ccccdU, 0x00000000U,
    0x3f0ccccdU, 0x00000000U, 0x3f0ccccdU, 0x00000000U, 0x3f0ccccdU, 0x00000000U, 0xbfc00000U, 0x3d8f5c29U,
    0x00000102U, 0x00000000U, 0x080002feU, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x40600000U, 0xc1880000U, 0xc0c00000U, 0x43160000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0xc0e33333U, 0x00000000U, 0x40b00000U,
    0x00000002U, 0x00000000U, 0x00000000U, 0x00000000U
  };
  memcpy(g_Desc0.words, kWords0, sizeof(kWords0));
  g_Desc0.words[17] = cl_ptr32_encode(kFootProbe0);
  g_Desc0.words[19] = cl_ptr32_encode(kHurtProbe0);
  g_Desc0.words[20] = cl_ptr32_encode(reinterpret_cast<const void*>(CL_Player_Tick));
  g_Desc0.words[21] = cl_ptr32_encode(reinterpret_cast<const void*>(CL_Player_DmgCb_0047b560));  // 0x0047b560 (0x005c7838+0x54)
  g_Desc0.words[22] = cl_ptr32_encode(g_Desc0.state_enter_ptrs);
  g_Desc0.words[23] = cl_ptr32_encode(g_Desc0.state_tick_ptrs);
  g_Desc0.words[24] = cl_ptr32_encode(g_Desc0.extra_enter_ptrs); // 0x005c3f74 hit enter table
  g_Desc0.words[25] = cl_ptr32_encode(g_Desc0.extra_tick_ptrs);  // 0x005c3f4c hit reaction table
  g_Desc0.words[26] = cl_ptr32_encode(reinterpret_cast<const void*>(CL_Player_AttackCooldownUpdate));
  const uint32_t he_fn[10] = {
    cl_ptr32_encode(reinterpret_cast<const void*>(CL_Enemy_Hit0_Init)),
    cl_ptr32_encode(reinterpret_cast<const void*>(CL_Player_Hit1_Init)),
    cl_ptr32_encode(reinterpret_cast<const void*>(CL_Enemy_Hit2_Init)),
    cl_ptr32_encode(reinterpret_cast<const void*>(CL_Enemy_Hit3_Init)),
    cl_ptr32_encode(reinterpret_cast<const void*>(CL_Enemy_Hit4_Init)),
    cl_ptr32_encode(reinterpret_cast<const void*>(CL_Enemy_Hit5_Init)),
    cl_ptr32_encode(reinterpret_cast<const void*>(CL_Enemy_Hit6_Init)),
    cl_ptr32_encode(reinterpret_cast<const void*>(CL_Enemy_Hit7_Init)),
    cl_ptr32_encode(reinterpret_cast<const void*>(CL_Enemy_Hit8_Init)),
    cl_ptr32_encode(reinterpret_cast<const void*>(CL_Enemy_Hit9_Init))
  };
  memcpy(g_Desc0.extra_enter_ptrs, he_fn, sizeof(he_fn));
  const uint32_t h_fn[10] = {
    cl_ptr32_encode(reinterpret_cast<const void*>(CL_Enemy_Hit0_Tick)),
    cl_ptr32_encode(reinterpret_cast<const void*>(CL_Unk00453450)),
    cl_ptr32_encode(reinterpret_cast<const void*>(CL_Player_WaitAttackCooldownTick)),
    cl_ptr32_encode(reinterpret_cast<const void*>(CL_Enemy_Hit3_Tick)),
    cl_ptr32_encode(reinterpret_cast<const void*>(CL_Enemy_Hit4_Tick)),
    cl_ptr32_encode(reinterpret_cast<const void*>(CL_Enemy_Hit5_Tick)),
    cl_ptr32_encode(reinterpret_cast<const void*>(CL_Enemy_Hit6_Tick)),
    cl_ptr32_encode(reinterpret_cast<const void*>(CL_Enemy_Hit7_Tick)),
    cl_ptr32_encode(reinterpret_cast<const void*>(CL_Enemy_Hit8_Tick)),
    cl_ptr32_encode(reinterpret_cast<const void*>(CL_Enemy_Hit9_Tick))
  };
  memcpy(g_Desc0.extra_tick_ptrs, h_fn, sizeof(h_fn));

  const uint32_t e_fn[22] = {
    cl_ptr32_encode(reinterpret_cast<const void*>(state_idle_enter)),
    cl_ptr32_encode(reinterpret_cast<const void*>(state_turn_enter)),
    cl_ptr32_encode(reinterpret_cast<const void*>(state_walk_enter)),
    cl_ptr32_encode(reinterpret_cast<const void*>(state_run_enter)),
    cl_ptr32_encode(reinterpret_cast<const void*>(state_jump_run_enter)),
    cl_ptr32_encode(reinterpret_cast<const void*>(state_land_enter)),
    cl_ptr32_encode(reinterpret_cast<const void*>(CL_Enemy_State7_Init)),
    cl_ptr32_encode(reinterpret_cast<const void*>(CL_Enemy_State7_Init)),
    cl_ptr32_encode(reinterpret_cast<const void*>(state_dodge_enter)),
    cl_ptr32_encode(reinterpret_cast<const void*>(state_ledge_fall_enter)),
    cl_ptr32_encode(reinterpret_cast<const void*>(state_st10_enter)),
    cl_ptr32_encode(reinterpret_cast<const void*>(state_hit_air_enter)),
    cl_ptr32_encode(reinterpret_cast<const void*>(state_lock_turn_enter)),
    cl_ptr32_encode(reinterpret_cast<const void*>(state_fall_enter)),
    cl_ptr32_encode(reinterpret_cast<const void*>(state_land_heavy_enter)),
    cl_ptr32_encode(reinterpret_cast<const void*>(state_knockback_enter)),
    cl_ptr32_encode(reinterpret_cast<const void*>(state_substate_enter)),
    cl_ptr32_encode(reinterpret_cast<const void*>(state_idle_enter)),
    cl_ptr32_encode(reinterpret_cast<const void*>(state_idle_enter)),
    0U, 0U, 0U
  };
  memcpy(g_Desc0.state_enter_ptrs, e_fn, sizeof(e_fn));

  const uint32_t t_fn[18] = {
    cl_ptr32_encode(reinterpret_cast<const void*>(state_idle_tick)),
    cl_ptr32_encode(reinterpret_cast<const void*>(state_turn_tick)),
    cl_ptr32_encode(reinterpret_cast<const void*>(state_walk_tick)),
    cl_ptr32_encode(reinterpret_cast<const void*>(state_run_tick)),
    cl_ptr32_encode(reinterpret_cast<const void*>(state_jump_tick)),
    cl_ptr32_encode(reinterpret_cast<const void*>(state_jump_run_tick)),
    0U,
    cl_ptr32_encode(reinterpret_cast<const void*>(state_land_tick)),
    cl_ptr32_encode(reinterpret_cast<const void*>(state_dodge_tick)),
    cl_ptr32_encode(reinterpret_cast<const void*>(state_ledge_fall_tick)),
    cl_ptr32_encode(reinterpret_cast<const void*>(state_lock_turn_tick)),
    cl_ptr32_encode(reinterpret_cast<const void*>(state_hit_air_tick)),
    cl_ptr32_encode(reinterpret_cast<const void*>(state_land_heavy_tick)),
    cl_ptr32_encode(reinterpret_cast<const void*>(state_idle_tick)),
    0U,
    cl_ptr32_encode(reinterpret_cast<const void*>(state_substate_tick)),
    cl_ptr32_encode(reinterpret_cast<const void*>(state_substate_tick)),
    cl_ptr32_encode(reinterpret_cast<const void*>(state_idle_tick))
  };
  // Map indices accurately against 0x005c76e4:
  // 0:47ba60(idle), 1:47bda0(turn), 2:47bf20(walk), 3:47c4d0(run), 4:47c710(jump), 5:47ce70(land),
  // 6:405ba0(noop), 7:47cf20(fall), 8:47cf70(dodge), 9:47d390(ledge_fall), 10:47d440(st10), 11:47d4c0(timer),
  // 12:47d550(lock_turn), 13:47d650(fall_tick), 14:4600c0(emote_wait), 15:47d740(land_heavy), 16:478810(substate), 17:4796a0(hit_stagger)
  g_Desc0.state_tick_ptrs[5]  = cl_ptr32_encode(reinterpret_cast<const void*>(state_jump_run_tick));
  g_Desc0.state_tick_ptrs[6]  = cl_ptr32_encode(reinterpret_cast<const void*>(CL_NoOp_00405ba0));
  g_Desc0.state_tick_ptrs[10] = cl_ptr32_encode(reinterpret_cast<const void*>(state_st10_tick));
  g_Desc0.state_tick_ptrs[12] = cl_ptr32_encode(reinterpret_cast<const void*>(state_lock_turn_tick));
  g_Desc0.state_tick_ptrs[13] = cl_ptr32_encode(reinterpret_cast<const void*>(CL_Unk0047d650));
  g_Desc0.state_tick_ptrs[14] = cl_ptr32_encode(reinterpret_cast<const void*>(CL_Enemy_State10_DownTick));
  g_Desc0.state_tick_ptrs[15] = cl_ptr32_encode(reinterpret_cast<const void*>(state_land_heavy_tick));
  g_Desc0.state_enter_ptrs[17] = cl_ptr32_encode(reinterpret_cast<const void*>(CL_Player_State17_HitEnter));
  g_Desc0.state_tick_ptrs[16] = cl_ptr32_encode(reinterpret_cast<const void*>(state_substate_tick));
  g_Desc0.state_tick_ptrs[17] = cl_ptr32_encode(reinterpret_cast<const void*>(state_hit_stagger_tick));
  for (int i = 0; i <= 4; ++i) g_Desc0.state_tick_ptrs[i] = t_fn[i];
  g_Desc0.state_enter_ptrs[7] = cl_ptr32_encode(reinterpret_cast<const void*>(CL_Enemy_State7_Init));
  g_Desc0.state_enter_ptrs[9] = cl_ptr32_encode(reinterpret_cast<const void*>(state_ledge_fall_enter));
  g_Desc0.state_tick_ptrs[7] = cl_ptr32_encode(reinterpret_cast<const void*>(state_land_tick));
  g_Desc0.state_tick_ptrs[8] = cl_ptr32_encode(reinterpret_cast<const void*>(state_dodge_tick));
  g_Desc0.state_tick_ptrs[9] = cl_ptr32_encode(reinterpret_cast<const void*>(state_ledge_fall_tick));
  g_Desc0.state_tick_ptrs[11] = cl_ptr32_encode(reinterpret_cast<const void*>(state_hit_air_tick));

  // Substates 0..22 (0x005c3d34)
  const uint32_t s_fn[23] = {
    cl_ptr32_encode(reinterpret_cast<const void*>(CL_Player_SubstateSummon)),
    cl_ptr32_encode(reinterpret_cast<const void*>(CL_Player_SubstateAssist)),
    cl_ptr32_encode(reinterpret_cast<const void*>(substate2_tick)),
    cl_ptr32_encode(reinterpret_cast<const void*>(CL_Player_SubstateForce)),
    cl_ptr32_encode(reinterpret_cast<const void*>(CL_Player_SubstateRecall)),
    cl_ptr32_encode(reinterpret_cast<const void*>(substate5_tick)),
    cl_ptr32_encode(reinterpret_cast<const void*>(substate_combo_tick)),
    cl_ptr32_encode(reinterpret_cast<const void*>(substate_combo_tick)),
    cl_ptr32_encode(reinterpret_cast<const void*>(substate_combo_tick)),
    cl_ptr32_encode(reinterpret_cast<const void*>(substate_combo_tick)),
    cl_ptr32_encode(reinterpret_cast<const void*>(substate_combo_tick)),
    cl_ptr32_encode(reinterpret_cast<const void*>(substate_combo_tick)),
    cl_ptr32_encode(reinterpret_cast<const void*>(substate_combo_tick)),
    cl_ptr32_encode(reinterpret_cast<const void*>(substate_combo_tick)),
    cl_ptr32_encode(reinterpret_cast<const void*>(substate_combo_tick)),
    cl_ptr32_encode(reinterpret_cast<const void*>(substate_burst_slash_tick)),
    cl_ptr32_encode(reinterpret_cast<const void*>(substate_air_dive_tick)),
    cl_ptr32_encode(reinterpret_cast<const void*>(substate_combo_tick)),
    cl_ptr32_encode(reinterpret_cast<const void*>(substate_combo_tick)),
    cl_ptr32_encode(reinterpret_cast<const void*>(substate_combo_tick)),
    cl_ptr32_encode(reinterpret_cast<const void*>(substate_air_slash_tick)),
    cl_ptr32_encode(reinterpret_cast<const void*>(substate21_tick)),
    cl_ptr32_encode(reinterpret_cast<const void*>(substate22_tick)),
  };
  memcpy(g_Desc0.substate_ptrs, s_fn, sizeof(s_fn));

  // 0x005c78e8 shares the scalar defaults and generic hit tables with Sieg.
  memcpy(g_Desc1.words, g_Desc0.words, sizeof(g_Desc1.words));
  memcpy(g_Desc1.extra_enter_ptrs, g_Desc0.extra_enter_ptrs, sizeof(g_Desc1.extra_enter_ptrs));
  memcpy(g_Desc1.extra_tick_ptrs, g_Desc0.extra_tick_ptrs, sizeof(g_Desc1.extra_tick_ptrs));
  // 0x005c453c and 0x005c44f4: Arcia state tables, including the two null slots.
  const uint32_t arcia_enter[18] = {
    cl_ptr32_encode(reinterpret_cast<const void*>(CL_Player_State0_IdleInit)),
    cl_ptr32_encode(reinterpret_cast<const void*>(CL_Player_State1_TurnInit)),
    cl_ptr32_encode(reinterpret_cast<const void*>(CL_Player_State2_WalkInit)),
    cl_ptr32_encode(reinterpret_cast<const void*>(CL_Player_State3_RunInit)),
    cl_ptr32_encode(reinterpret_cast<const void*>(CL_Arcia_State4Enter_00455390)),
    cl_ptr32_encode(reinterpret_cast<const void*>(CL_Player_State5_LandInit)),
    0U,
    0U,
    cl_ptr32_encode(reinterpret_cast<const void*>(CL_Arcia_State8Enter_004559a0)),
    cl_ptr32_encode(reinterpret_cast<const void*>(CL_Arcia_State9Enter_00455a60)),
    cl_ptr32_encode(reinterpret_cast<const void*>(CL_Player_StateKnockbackBlendInit)),
    cl_ptr32_encode(reinterpret_cast<const void*>(CL_Player_StateDeathClip11cInit)),
    cl_ptr32_encode(reinterpret_cast<const void*>(CL_Player_ToggleLegionAssistMode00455c90)),
    cl_ptr32_encode(reinterpret_cast<const void*>(CL_Player_StateFallInit)),
    cl_ptr32_encode(reinterpret_cast<const void*>(CL_Player_StateEmoteClip2Init)),
    cl_ptr32_encode(reinterpret_cast<const void*>(CL_Player_StateGuardBreakInit)),
    cl_ptr32_encode(reinterpret_cast<const void*>(CL_Arcia_AttackEnter_00457190)),
    cl_ptr32_encode(reinterpret_cast<const void*>(CL_Player_State17_HitInit)),
  };
  const uint32_t arcia_tick[18] = {
    cl_ptr32_encode(reinterpret_cast<const void*>(CL_Arcia_IdleTick_00453d80)),
    cl_ptr32_encode(reinterpret_cast<const void*>(CL_Player_TurnYawStepTick)),
    cl_ptr32_encode(reinterpret_cast<const void*>(CL_Player_State2_WalkTick)),
    cl_ptr32_encode(reinterpret_cast<const void*>(CL_Player_State3_RunTick)),
    cl_ptr32_encode(reinterpret_cast<const void*>(CL_Arcia_State4Tick_00454e30)),
    cl_ptr32_encode(reinterpret_cast<const void*>(CL_Unk00455450)),
    0U,
    0U,
    cl_ptr32_encode(reinterpret_cast<const void*>(CL_Arcia_State8Tick_00455530)),
    cl_ptr32_encode(reinterpret_cast<const void*>(CL_Unk00455a30)),
    cl_ptr32_encode(reinterpret_cast<const void*>(CL_Player_StateAttackRecoveryTick)),
    cl_ptr32_encode(reinterpret_cast<const void*>(CL_Arcia_State11Tick_00455bd0)),
    cl_ptr32_encode(reinterpret_cast<const void*>(CL_Unk00455c50)),
    cl_ptr32_encode(reinterpret_cast<const void*>(CL_Unk00455d10)),
    cl_ptr32_encode(reinterpret_cast<const void*>(CL_Actor_SpWaitAnimEnd00455da0)),
    cl_ptr32_encode(reinterpret_cast<const void*>(CL_Player_StateRollOrStepTick)),
    cl_ptr32_encode(reinterpret_cast<const void*>(CL_Arcia_AttackDispatch_00457170)),
    cl_ptr32_encode(reinterpret_cast<const void*>(state_hit_stagger_tick)),
  };
  memcpy(g_Desc1.state_enter_ptrs, arcia_enter, sizeof(arcia_enter));
  memcpy(g_Desc1.state_tick_ptrs, arcia_tick, sizeof(arcia_tick));
  g_Desc1.words[22] = cl_ptr32_encode(g_Desc1.state_enter_ptrs);
  g_Desc1.words[23] = cl_ptr32_encode(g_Desc1.state_tick_ptrs);
  // 0x005c78e8 +0x60/+0x64: Arcia uses the generic hit reactions,
  // whereas Sieg overrides enter 1 and tick 1/2 (0x0047970a, 0x00479733).
  g_Desc1.extra_enter_ptrs[1] = cl_ptr32_encode(reinterpret_cast<const void*>(CL_Enemy_Hit1_Init));
  g_Desc1.extra_tick_ptrs[1] = cl_ptr32_encode(reinterpret_cast<const void*>(CL_Enemy_Hit1_Tick));
  g_Desc1.extra_tick_ptrs[2] = cl_ptr32_encode(reinterpret_cast<const void*>(CL_Enemy_Hit2_Tick));
  g_Desc1.words[24] = cl_ptr32_encode(g_Desc1.extra_enter_ptrs);
  g_Desc1.words[25] = cl_ptr32_encode(g_Desc1.extra_tick_ptrs);
  g_Desc1.words[17] = cl_ptr32_encode(kFootProbe1);
  g_Desc1.words[18] = 0x060001ffU;  // 0x005c78e8+0x48
  g_Desc1.words[19] = cl_ptr32_encode(kHurtProbe1); // 0x005945d8
  g_Desc1.words[21] = 0U;           // 0x005c78e8+0x54 (Arcia has no dmg_cb)
  g_Desc1.words[26] = 0U;           // 0x005c78e8+0x68 (Arcia has no sp_disp)
  g_Desc1.words[28] = 0x40800000U;  // 0x005c78e8+0x70
  g_Desc1.words[30] = 0xc0e00000U;  // 0x005c78e8+0x78
  g_Desc2 = g_Desc0;
  // 0x005c7838 + 0x6c -> 0x005c1228 { 0x00433190, 0x00433fd0, 0x00433fd0, 0x00433fd0 }
  static uint32_t s_sieg_hook_005c1228[4] = {};
  s_sieg_hook_005c1228[0] = cl_ptr32_encode(reinterpret_cast<const void*>(CL_Cloth_Step));
  s_sieg_hook_005c1228[1] = cl_ptr32_encode(reinterpret_cast<const void*>(CL_Cloth_Hook_00433fd0));
  s_sieg_hook_005c1228[2] = cl_ptr32_encode(reinterpret_cast<const void*>(CL_Cloth_Hook_00433fd0));
  s_sieg_hook_005c1228[3] = cl_ptr32_encode(reinterpret_cast<const void*>(CL_Cloth_Hook_00433fd0));
  g_Desc0.words[27] = cl_ptr32_encode(s_sieg_hook_005c1228);
  // 0x005c78e8+0x6c -> 0x005c1548 { 0x004344f0, 0, 0, 0x004344f0 }.
  static uint32_t s_arcia_hook_005c1548[4] = {};
  s_arcia_hook_005c1548[0] = cl_ptr32_encode(reinterpret_cast<const void*>(CL_Cloth_HookArcia_004344f0));
  s_arcia_hook_005c1548[3] = s_arcia_hook_005c1548[0];
  g_Desc1.words[27] = cl_ptr32_encode(s_arcia_hook_005c1548);
  (void)kIdleFidgetClip; (void)kIdleFidgetFlag; (void)kGuardRegenWait;
  (void)state_hit_air_enter; (void)state_knockback_enter;
#if !defined(CL_WIN32_HOOK)
  uint32_t* desc_tbl = CL_GLOBAL_PTR(uint32_t, g_Unk005cc7f8, 0x005cc7f8);
  if (desc_tbl[0] == 0U) desc_tbl[0] = cl_ptr32_encode(&g_Desc0);
  if (desc_tbl[1] == 0U) desc_tbl[1] = cl_ptr32_encode(&g_Desc1);
  if (desc_tbl[2] == 0U) desc_tbl[2] = cl_ptr32_encode(&g_Desc2);
#endif
}

// helper: populate player actor descriptors (slots 0..2) in g_Unk005cc7f8
extern "C" void CL_CDECL CL_Player_EnsureActorDescs(void) {
  ensure_descs_init();
#if !defined(CL_WIN32_HOOK)
  uint32_t* desc_tbl = CL_GLOBAL_PTR(uint32_t, g_Unk005cc7f8, 0x005cc7f8);
  if (desc_tbl[0] == 0U) desc_tbl[0] = cl_ptr32_encode(&g_Desc0);
  if (desc_tbl[1] == 0U) desc_tbl[1] = cl_ptr32_encode(&g_Desc1);
  if (desc_tbl[2] == 0U) desc_tbl[2] = cl_ptr32_encode(&g_Desc2);
#endif
}

extern "C" void CL_CDECL CL_Player_ResetAttackSubstateAndInvokeHook(void* actor_v); // 0x00453d30
extern "C" void CL_CDECL CL_Cloth_InitArcia_00434270(void* actor_obj);              // 0x00434270

// ---------------------------------------------------------------------------
// 0x00453d00 FUN_00453d00 (CL_Arcia_InitState_00453d00)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Arcia_InitState_00453d00(void* actor_obj) {
  CL_Player_ResetAttackSubstateAndInvokeHook(actor_obj);
  uint8_t* act = static_cast<uint8_t*>(actor_obj);
  act[0x1e33] = 0x0fU;
  act[0x1ecb] = 0U;
  wr_u32(act, 0x1ebcU, 0U);
}

// ---------------------------------------------------------------------------
// 0x0047a8f0 FUN_0047a8f0 (CL_Player_Setup)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Player_Setup(void* actor_obj, uint8_t d7, int32_t char_id) {
  ensure_descs_init();
  uint8_t* act = static_cast<uint8_t*>(actor_obj);
  wr_u32(pwork_u8(0x00681364U), 0U, 0U);
  wr_u16(pwork_u8(0x00681548U), 0U, 0U);
  wr_u16(pwork_u8(0x00681554U), 0U, 0U);
  wr_u32(pwork_u8(0x0068153cU), 0U, 0U);

  const uint8_t* mgr = cl_ptr32_decode<uint8_t>(*reinterpret_cast<const uint32_t*>(menu_slot_u8(0x00ad62b8U)));
  if (mgr) {
    const uint32_t st_off = static_cast<uint32_t>(static_cast<uint16_t>(rd_i16(act, 0x1ceU)) + 0x377U) * 0x10U;
    wr_u32(act, 0x1e2cU, cl_ptr32_encode(mgr + st_off));
  } else {
    wr_u32(act, 0x1e2cU, 0U);
  }

  const CLActorDesc* descs[3] = { &g_Desc0, &g_Desc1, &g_Desc2 };
  const CLActorDesc* chosen = descs[(char_id >= 0 && char_id < 3) ? char_id : 0];
  wr_u32(act, 0x1dc8U, cl_ptr32_encode(chosen));
  CL_ActorList_Append(act);

  act[0x1d1] = 1U;
  act[0x1e]  = 0U;
  wr_u32(act, 0x1c4U, rd_u32(chosen->words, 0x50U));
  act[0x1d6] = 1U;
  act[0x1d0] = 0U;
  act[0x1d7] = d7;
  wr_i16(act, 0x1df2U, static_cast<int16_t>(char_id));
  wr_i16(act, 0x1ceU, static_cast<int16_t>(char_id));
  wr_u32(act, 0U, CL_Handle_Alloc(act));
  act[0x1c]   = d7;
  act[0x20]   = 0U;
  act[0x1df1] = 0U;

  CL_Player_LoadMoveParams();
  uint8_t* rig = CL_GLOBAL_PTR(uint8_t, g_StageLightRig, 0x00af5f28);
  wr_u32(act, 0x1dc4U, cl_ptr32_encode(rig));
  memcpy(act + 0x1ae0U, rig, 0x2e4U);
  act[0x900] = 0x80U;

  CL_Cpc_LoadSlot(static_cast<int16_t>(char_id));
  CL_Actor_BindCpcModels(act, static_cast<int16_t>(rd_i16(act, 0x1ceU)));
  const uint8_t* slot = reinterpret_cast<const uint8_t*>(CL_Cpc_GetSlot(static_cast<int32_t>(rd_i16(act, 0x1df2U))));
  act[0x1e13] = 0U;
  if (slot) act[0x1e10] = slot[8];

  uint8_t* mc = mc_u8();
  if (mc[0x08] != 0U) mc[0x08] = 0U;
  wr_u16(act, 0x1e0cU, rd_u16(mc, 0x1aU));
  const uint32_t st_h = rd_u32(act, 0x1e2cU);
  if (st_h != 0U) {
    uint8_t* st = cl_ptr32_decode<uint8_t>(st_h);
    if (st) wr_u16(st, 0U, rd_u16(mc, 0x5aU + static_cast<size_t>(mc[0x0e]) * 24U));
  }
  act[0x1df7] = 0U;
  CL_Actor_SetState(act, 0U);
  wr_u32(act, 0x1120U, 0U); wr_u32(act, 0x1124U, 0U); wr_u32(act, 0x1128U, 0U); wr_f32(act, 0x112cU, 1.0f);
  wr_u32(act, 0x1110U, 0U); wr_u32(act, 0x1114U, 0U); wr_u32(act, 0x1118U, 0U); wr_f32(act, 0x111cU, 1.0f);
  CL_Cpc_SetMotionAndEval(act, 0U);
  CL_Actor_ResetCombatFlags(act, 0U);
  wr_u32(act, 0x198U, 0x8000U);
  act[0x1e21] = 1U;
  wr_u32(act, 0x1e28U, cl_ptr32_encode(reinterpret_cast<const uint8_t*>(chosen->words) + 0x70U));

  if (rd_i16(act, 0x1ceU) == 0) {
    CL_Player_ResetAttackFlags();
    CL_Cloth_Init(act);
    CL_Fx_CreateSoulCrest(act);
    return;
  }
  CL_Arcia_InitState_00453d00(act);
  CL_Cloth_InitArcia_00434270(act);
}

// ---------------------------------------------------------------------------
// 0x0047f9c0 FUN_0047f9c0 (CL_Player_SyncTargetHud)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Player_SyncTargetHud(void) {
  if (CL_GLOBAL_VAR(uint32_t, g_GameUpdatePhase, 0x00acad58) != 0U) return;
  if (*menu_slot_u8(0x00ad6148U) != 1U) return;
  uint8_t* tgt = reinterpret_cast<uint8_t*>(
      CL_Handle_Resolve(rd_u32(menu_slot_u8(0x00ad6144U), 0U)));
  if (tgt) {
    const uint8_t* st = cl_ptr32_decode<uint8_t>(rd_u32(tgt, 0x1e2cU));
    wr_u16(menu_slot_u8(0x00ad614eU), 0U, st ? rd_u16(st, 0U) : 0U);
    wr_u16(menu_slot_u8(0x00ad6150U), 0U, rd_u16(tgt, 0x1e0cU));
  } else {
    *menu_slot_u8(0x00ad6148U) = 0U;
    wr_u32(menu_slot_u8(0x00ad6144U), 0U, 0U);
    *menu_slot_u8(0x00ad614aU) = 1U;
  }
}

// 0x0047dcd0 FUN_0047dcd0 (CL_Actor_SetTeamAndBindSlot)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Actor_SetTeamAndBindSlot(uint8_t* act, uint8_t team_id) {
  CL_Stage_UnbindActorSlot(act);
  act[0x1c] = team_id;
  CL_Stage_BindActorSlot(act, reinterpret_cast<const float*>(act + 0x750U));
}

// 0x0047fa40 FUN_0047fa40 (CL_Actor_ResetSubphaseFrame)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Actor_ResetSubphaseFrame(uint8_t* act, int16_t frame_val) {
  act[0x1da] = 0U;
  wr_i16(act, 0x1e2U, frame_val);
  return 1U;
}

// 0x004795e0 FUN_004795e0 (CL_Actor_OnHitEvent1)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_Actor_OnHitEvent1(void* act) {
  return CL_Alg_OnHitEvent(act, 1U);
}

// 0x004794d0 FUN_004794d0 (CL_Actor_ApplyDamageTbl)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Actor_ApplyDamageTbl(uint8_t* act, int32_t hit_idx) {
  uint8_t* p00 = cl_ptr32_decode<uint8_t>(rd_u32(menu_slot_u8(0x00ad62b8U), 0U));
  const uint8_t* tbl18 = p00 ? cl_ptr32_decode<uint8_t>(rd_u32(p00, 0x18U)) : nullptr;
  int32_t base_dmg = tbl18 ? static_cast<int32_t>(rd_i16(tbl18, 2U + static_cast<size_t>(hit_idx) * 4U)) : 0;
  if (base_dmg != 0) {
    const uint8_t* ps = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x738U)) + static_cast<size_t>(act[0x118]) * 8U;
    const uint8_t atk_attr = tbl18[static_cast<size_t>(hit_idx) * 4U + 1U];
    const size_t idx_a90 = static_cast<size_t>(atk_attr) * 0x40U + static_cast<size_t>(ps[2]);
    int32_t dmg = (static_cast<int32_t>(rd_i16(p00, 0xa90U + idx_a90 * 2U)) * static_cast<int32_t>(rd_i16(act, 400U))) >> 12;
    if (dmg != 0) {
      int16_t s_var = rd_i16(ps, 0U);
      const uint32_t mc32 = rd_u32(mc_u8(), 0x20U);
      const size_t idx_2b10 = ((static_cast<size_t>(mc_u8()[9]) * 0x10U + static_cast<size_t>(*menu_slot_u8(0x00ad2e9bU))) * 0x20U +
                               static_cast<size_t>((mc32 >> 4U) & 0xfU));
      dmg = (static_cast<int32_t>(rd_i16(p00, 0x2b10U + idx_2b10 * 2U)) * dmg) >> 12;
      if (s_var != 0) {
        dmg = (static_cast<int32_t>(s_var) * dmg) >> 12;
      }
      int32_t final_dmg = (dmg * base_dmg) >> 12;
      if (final_dmg == 0) final_dmg = 1;
      if (s_var != 0) {
        wr_u32(act, 0x1e18U, static_cast<uint32_t>(static_cast<int32_t>(rd_u32(act, 0x1e18U)) + final_dmg));
      }
      wr_i16(act, 0x1a4U, static_cast<int16_t>(rd_i16(act, 0x1a4U) + static_cast<int16_t>(final_dmg)));
      if (mc_u8()[1] != 0U) {
        wr_u32(act, 0x1e18U, 0x7fffU);
      }
      const int16_t taken = rd_i16(act, 0x1e18U);
      wr_u32(act, 0x1e18U, 0U);
      wr_i16(act, 0x1e0cU, static_cast<int16_t>(rd_i16(act, 0x1e0cU) - taken));
    }
    wr_u32(act, 0x19cU, rd_u32(act, 0x19cU) | 2U);
  }
  return CL_Enemy_OnDeath(act);
}

// 0x00480430 FUN_00480430 (CL_Actor_ResetMotionFields)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Actor_ResetMotionFields(uint8_t* act) {
  wr_u32(act, 0x74U, 0U);
  wr_u32(act, 0x7cU, 0U);
  wr_u32(act, 0x48U, 0U);
  act[0x45] = 0U;
  wr_u32(act, 0x78U, 0U);
  wr_u32(act, 0x80U, 0U);
}

// 0x0044fc70 FUN_0044fc70 (CL_Player_SwitchLegionSlotAndSummon)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Player_SwitchLegionSlotAndSummon(void* act, uint32_t legion_id) {
  uint32_t slot = static_cast<uint32_t>(mc_u8()[2]);
  if (legion_id != static_cast<uint32_t>(mc_u8()[6U + slot])) {
    slot ^= 1U;
  }
  CL_Squad_Summon(act, 1U, slot);
  return 1U;
}

// 0x0047e230 FUN_0047e230 (CL_Legion_CheckFollowTrigger)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Legion_CheckFollowTrigger(uint8_t* act) {
  uint8_t* flag = menu_slot_u8(0x00ad2eafU);
  const uint8_t bit = static_cast<uint8_t>(1U << (act[0x21] & 0x1fU));
  if ((*flag & bit) == 0U) return 0U;
  *flag = static_cast<uint8_t>(*flag & ~bit);
  wr_f32(act, 0x744U, rd_f32(CL_GLOBAL_PTR(uint32_t, g_Player0Buf, 0x00ad9f28), 0x744U));
  act[0x1df9] = 5U;
  CL_Actor_SetState(act, 0x10U);
  return 1U;
}

// 0x0047e190 FUN_0047e190 (CL_Legion_CheckTeleportToPlayer)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Legion_CheckTeleportToPlayer(uint8_t* act) {
  if (CL_Legion_CheckFollowTrigger(act) != 0U) return 1U;
  if (act[0x1df7] != 0x10U) {
    float delta[4] = {};
    const uint8_t* p0 = reinterpret_cast<const uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_Player0Buf, 0x00ad9f28));
    CL_Vec4_SubProxy(delta,
                     reinterpret_cast<const float*>(p0 + 0x750U),
                     reinterpret_cast<const float*>(act + 0x750U));
    delta[1] = 0.0f;
    const float dist = CL_Vec3_LengthProxy(delta);
    const uint32_t m_idx = CL_Legion_GetModelSlotById(static_cast<int32_t>(rd_i16(act, 0x1ceU)));
    if (kFollowMaxDist_005c76c0[m_idx] < dist) {
      act[0x1df9] = 5U;
      CL_Actor_SetState(act, 0x10U);
      return 1U;
    }
  }
  return 0U;
}

// 0x0047e390 FUN_0047e390 (CL_Legion_StepMoveToGoal)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Legion_StepMoveToGoal(uint8_t* act, float accel, float max_spd, float damp) {
  float* pos = reinterpret_cast<float*>(act + 0x750U);
  float delta[4] = {};
  CL_Vec4_SubProxy(delta, reinterpret_cast<const float*>(act + 0x254U), pos);
  delta[1] = 0.0f;
  if (CL_Vec3_LengthProxy(delta) > 64.0f) {
    *menu_slot_u8(0x00ad2eafU) = static_cast<uint8_t>(*menu_slot_u8(0x00ad2eafU) | (1U << (act[0x21] & 0x1fU)));
    return;
  }
  float* vel204 = reinterpret_cast<float*>(act + 0x204U);
  float* vel1f4 = reinterpret_cast<float*>(act + 500U);
  CL_Vec3_ScaleKeepW(vel204, delta, accel);
  CL_Vec4_AddProxy(vel1f4, vel1f4, vel204);
  CL_Vec3_ClampXZ(vel1f4, vel1f4, -max_spd, max_spd);
  CL_Vec4_AddProxy(pos, pos, vel1f4);
  CL_Vec3_ScaleKeepW(vel1f4, vel1f4, damp);
}

// 0x0047e560 FUN_0047e560 (CL_Legion_SteerYaw)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Legion_SteerYaw(uint8_t* act, int32_t mode) {
  if (mode == 7) {
    const float target_yaw = rd_f32(CL_GLOBAL_PTR(uint32_t, g_Player0Buf, 0x00ad9f28), 0x744U);
    wr_f32(act, 0x278U, target_yaw);
    float diff = target_yaw - rd_f32(act, 0x744U);
    if (diff > 3.1415927f) diff -= 6.2831855f;
    else if (diff < -3.1415927f) diff += 6.2831855f;
    if (CL_Math_Fabs(diff) <= 0.02f) {
      wr_f32(act, 0x744U, rd_f32(act, 0x278U));
      return;
    }
    float ny = diff * 0.02f + rd_f32(act, 0x744U);
    if (ny > 3.1415927f) ny -= 6.2831855f;
    else if (ny < -3.1415927f) ny += 6.2831855f;
    wr_f32(act, 0x744U, ny);
    return;
  }
  if (mode == 0) {
    const float* tgt_pos = cl_ptr32_decode<float>(rd_u32(act, 0x288U));
    // 0x0047e64d..0x0047e660 passes actor+0x288 directly to the vector helper.
    float delta[4] = {};
    CL_Vec4_SubProxy(delta, reinterpret_cast<const float*>(act + 0x750U), tgt_pos);
    if (CL_Vec3_LengthProxy(delta) > 0.1f) {
      float ang = CL_Vec3_Atan2XZ(delta) + 3.1415927f;
      if (ang > 3.1415927f) ang -= 6.2831855f;
      else if (ang < -3.1415927f) ang += 6.2831855f;
      wr_f32(act, 0x278U, ang);
    }
  } else {
    const uint8_t* tgt = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x288U));
    // 0x0047e636..0x0047e642 reads target+0xa8 unconditionally.
    wr_f32(act, 0x278U, rd_f32(tgt, 0xa8U));
  }
  float diff = rd_f32(act, 0x278U) - rd_f32(act, 0x744U);
  if (diff > 3.1415927f) diff -= 6.2831855f;
  else if (diff < -3.1415927f) diff += 6.2831855f;
  if (CL_Math_Fabs(diff) <= 0.02f) {
    wr_f32(act, 0x744U, rd_f32(act, 0x278U));
    return;
  }
  float ny = diff * 0.02f + rd_f32(act, 0x744U);
  if (ny > 3.1415927f) ny -= 6.2831855f;
  else if (ny < -3.1415927f) ny += 6.2831855f;
  wr_f32(act, 0x744U, ny);
}

// 0x0045b250 FUN_0045b250 (CL_Actor_CheckBoneGroundHeight)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Actor_CheckBoneGroundHeight(const uint8_t* act, const int8_t* spec) {
  const float ground_y = rd_f32(act, 0x240U);
  const uint32_t bone_ptr = rd_u32(act, 0x2e4U + static_cast<size_t>(static_cast<uint8_t>(spec[3])) * 4U);
  const float* mat = cl_ptr32_decode<float>(bone_ptr);
  if (mat) CL_TempMat_Load(mat + (0xc0U / 4U));
  float in_v[4] = {
    static_cast<float>(spec[0]),
    static_cast<float>(spec[1]),
    static_cast<float>(spec[2]),
    1.0f
  };
  float out_v[4] = {};
  CL_TempMat_TransformVec3Mat(out_v, in_v);
  return (ground_y - 3.0f < out_v[1]) ? 1U : 0U;
}

// 0x00450df0, 0x004513c0, 0x00451460, 0x00451b40, 0x00451f20:
// Exported entry points for slot 0x60 (player/clone) actor descriptor table resolution.
extern "C" void CL_CDECL CL_Player_VA_00450df0(void* actor) { substate2_tick(static_cast<uint8_t*>(actor)); }
extern "C" void CL_CDECL CL_Player_VA_004513c0(void* actor) { substate5_tick(static_cast<uint8_t*>(actor)); }
extern "C" void CL_CDECL CL_Player_VA_00451460(void* actor) { substate_combo_tick(static_cast<uint8_t*>(actor)); }
extern "C" void CL_CDECL CL_Player_VA_00451b40(void* actor) { substate_burst_slash_tick(static_cast<uint8_t*>(actor)); }
extern "C" void CL_CDECL CL_Player_VA_00451f20(void* actor) { substate_air_dive_tick(static_cast<uint8_t*>(actor)); }

} // namespace cl_decomp
