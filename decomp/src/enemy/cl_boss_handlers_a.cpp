// Clean C++ decompilation of Boss B000..B006 + E013 AI / sp_disp handlers (packet g2_boss_a).
// @file cl_boss_handlers_a.cpp

#include "cl_types.h"
#include "cl_globals.h"
#include "cl_platform.h"
#include "cl_port_guard.h"
#include "cl_cpc_reloc.h"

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
extern "C" void     CL_CDECL CL_NoOp_00405ba0(void);                                                           // 0x00405ba0
extern "C" float    CL_CDECL CL_Angle_StepTowards(float target, float cur, float max_step);                  // 0x00437890
extern "C" int32_t  CL_CDECL CL_Unk00437be0(const void* actor);                                              // 0x00437be0
extern "C" void     CL_CDECL CL_Unk00437f90(void* actor, uint32_t motion_id);                               // 0x00437f90
extern "C" uint32_t CL_CDECL CL_Actor_TurnTowardPosClamped(void* actor, const float* target_pos);            // 0x00438b60
extern "C" void     CL_CDECL CL_Boss_UpdateMoveAnim00438c20(void* actor);                                    // 0x00438c20
extern "C" void     CL_CDECL CL_Unk00438da0(void* actor);                                                    // 0x00438da0
extern "C" float    CL_CDECL CL_Stage_EvalHeightByCenterDist(const void* unused, const float* pos);          // 0x00439300
extern "C" uint32_t CL_CDECL CL_Enemy_TryScreenBoundsAttack00439380(void* actor);                             // 0x00439380
extern "C" void     CL_CDECL CL_Unk0043a940(void* actor, void* osc);                                         // 0x0043a940
extern "C" uint32_t CL_CDECL CL_Boss_CleanupOnExit0043b560(void* actor);                                     // 0x0043b560
extern "C" void     CL_CDECL CL_Enemy_ReleaseSubSlot0043b5f0(uint8_t* param_1, int32_t param_2);             // 0x0043b5f0
extern "C" void     CL_CDECL CL_Unk0043bfc0(const int32_t* arg);                                             // 0x0043bfc0
extern "C" void     CL_CDECL CL_Unk0043c250(void* actor);                                                    // 0x0043c250
extern "C" void     CL_CDECL CL_Unk0043c260(void* actor);                                                    // 0x0043c260
extern "C" void     CL_CDECL CL_Unk0043c280(void* actor);                                                    // 0x0043c280
extern "C" int32_t  CL_CDECL CL_Unk0043c2b0(const void* actor);                                              // 0x0043c2b0
extern "C" int32_t  CL_CDECL CL_Unk0043c2c0(const void* actor);                                              // 0x0043c2c0
extern "C" void     CL_CDECL CL_Boss_RefreshFlkSpawners(void* actor);                                        // 0x0043c2d0
extern "C" uint32_t CL_CDECL CL_Unk0043c3d0(const void* actor);                                              // 0x0043c3d0
extern "C" void     CL_CDECL CL_Actor_SetSequenceNo(void* actor, int8_t seq);                                // 0x0043c400
extern "C" uint32_t CL_CDECL CL_Boss_TickOrbitArc0043c430(void* actor);                                      // 0x0043c430
extern "C" uint32_t CL_CDECL CL_Boss_FlyToWaypointTick(void* actor);                                         // 0x0043c9d0
extern "C" uint32_t CL_CDECL CL_Boss_TickHomingLaserBarrage0043cd90(void* actor_ptr);                        // 0x0043cd90
extern "C" uint32_t CL_CDECL CL_Unk0043d070(void* actor);                                                    // 0x0043d070
extern "C" uint32_t CL_CDECL CL_Boss_TeleportOppositeRingPoint(void* actor);                                 // 0x0043d0e0
extern "C" uint32_t CL_CDECL CL_Boss_TickTriSummon0043d350(void* actor);                                     // 0x0043d350
extern "C" uint32_t CL_CDECL CL_Boss_SpawnPillarRings0043d580(void* actor);                                  // 0x0043d580
extern "C" uint32_t CL_CDECL CL_Boss_TeleportCenterReturn1(void* actor);                                     // 0x0043d890
extern "C" uint32_t CL_CDECL CL_Enemy_TickChargeSweep0043da00(uint8_t* actor);                               // 0x0043da00
extern "C" uint32_t CL_CDECL CL_Enemy_TickHoverBurstAttack0043dfe0(uint8_t* actor);                          // 0x0043dfe0
extern "C" uint32_t CL_CDECL CL_Boss_TickGlideDecel0043e270(void* actor);                                    // 0x0043e270
extern "C" uint32_t CL_CDECL CL_Boss_SpawnFlankersAndRush0043e400(void* actor);                              // 0x0043e400
extern "C" uint32_t CL_CDECL CL_Enemy_TickSummonSubActor0043e7f0(void* actor_ptr);                           // 0x0043e7f0
extern "C" uint32_t CL_CDECL CL_Boss_TickRingSummon0043e980(void* actor);                                    // 0x0043e980
extern "C" uint32_t CL_CDECL CL_Enemy_TickTrackTarget0043eb50(void* actor);                                   // 0x0043eb50
extern "C" uint32_t CL_CDECL CL_Boss_TickOrbitCircle0043ec40(void* actor);                                   // 0x0043ec40
extern "C" uint32_t CL_CDECL CL_Boss_TickWarpCenter0043f190(void* actor);                                    // 0x0043f190
extern "C" uint32_t CL_CDECL CL_Boss_TeleportCenterReturn2(void* actor);                                     // 0x0043f380
extern "C" uint32_t CL_CDECL CL_Boss_TickDeathFade0043f550(void* actor);                                     // 0x0043f550
extern "C" uint32_t CL_CDECL CL_Boss_RoarPhaseSequenceTick(void* actor);                                     // 0x0043f660
extern "C" uint32_t CL_CDECL CL_Boss_SpawnMeteorVolley0043f760(void* actor);                                 // 0x0043f760
extern "C" uint32_t CL_CDECL CL_Enemy_TickWhipAttack0043fa90(void* actor_ptr);                               // 0x0043fa90
extern "C" uint32_t CL_CDECL CL_Boss_SummonWavePattern0043fbb0(void* actor);                                 // 0x0043fbb0
extern "C" uint32_t CL_CDECL CL_Boss_HealAndPlayPhaseClip(void* actor);                                      // 0x00440260
extern "C" void     CL_CDECL CL_Boss_TickPhaseShift00440620(void* actor);                                    // 0x00440620
extern "C" uint32_t CL_CDECL CL_Boss_IdleRandomTauntTick(void* actor);                                       // 0x00440750
extern "C" uint32_t CL_CDECL CL_Boss_SelectNextPhase00442270(void* actor);                                   // 0x00442270
extern "C" int32_t  CL_CDECL CL_Boss_StepMinionSpawnOrder(void* actor);                                      // 0x004425a0
extern "C" int32_t  CL_CDECL CL_Boss_CheckMinionPhaseTransition(void* actor);                                // 0x00442920
extern "C" int32_t  CL_CDECL CL_Unk00442ab0(void* actor);                                                    // 0x00442ab0
extern "C" int32_t  CL_CDECL CL_Boss_StepFormationOrderA(void* actor);                                       // 0x00442b00
extern "C" int32_t  CL_CDECL CL_Boss_StepFormationOrderB(void* actor);                                       // 0x00442b70
extern "C" void     CL_CDECL CL_Unk00442e90(void* actor);                                                    // 0x00442e90
extern "C" void     CL_CDECL CL_GameMode_DummyIdle(void);                                                    // 0x0044e2c0
extern "C" void     CL_CDECL CL_Enemy_SpawnPortalWaveFrom1e88(void* actor, int32_t count);                   // 0x0044ec20
extern "C" void     CL_CDECL CL_Player_SpawnAt(void* actor_obj, const float* pos4, const float* rot4);       // 0x0047a7b0
extern "C" void     CL_CDECL CL_Actor_SetState(void* actor_obj, uint8_t new_state);                          // 0x0047e810
extern "C" void     CL_CDECL CL_Player_ApplyVelThunk(void* actor_obj);                                       // 0x0047eab0
extern "C" void     CL_CDECL CL_Unk0047eb80(void* actor, float dur, float height, const float* target_pos);  // 0x0047eb80
extern "C" void     CL_CDECL CL_Player_ZeroVel(void* actor_obj);                                             // 0x0047ef50
extern "C" void     CL_CDECL CL_Player_LerpYaw(void* actor_obj, float target_yaw, float step);               // 0x0047ef90
extern "C" uint32_t CL_CDECL CL_Player_CheckFootGround(const void* actor_obj);                               // 0x0047f210
extern "C" uint32_t CL_CDECL CL_Player_CheckFall(void* actor_obj);                                           // 0x0047fa90
extern "C" void     CL_CDECL CL_Actor_ResetMotionFields(uint8_t* act);                                       // 0x00480430
extern "C" uint32_t CL_CDECL CL_Sound_PlayActorCatSe(
    uint32_t cat, int32_t idx, const float* pos, void* actor_obj);                                           // 0x00480d90
extern "C" void     CL_CDECL CL_Sound_PlayActorBoneSe(
    uint32_t se_id, void* actor_obj, int32_t bone_idx, uint32_t flags_arg);                                  // 0x004822d0
extern "C" void     CL_CDECL CL_Bgm_SwitchCalmBattle(int32_t dir);                                           // 0x004826a0
extern "C" int32_t  CL_CDECL CL_Gs_WriteReg(
    uint32_t reg, int32_t ctx, uint32_t lo, uint32_t hi, uintptr_t out_pkt);                                 // 0x00484e30
extern "C" uint32_t CL_CDECL CL_ScreenVerts_PushTrisStruct48(
    const float* mat16, const uint8_t* vbuf48, uint32_t flags, int32_t vert_count);                          // 0x00485810
extern "C" void     CL_CDECL CL_Fx_SpawnAuraSmokeTask00490330(void* actor_v, uint16_t duration);             // 0x00490330
extern "C" void     CL_CDECL CL_Fx_SpawnDeathAura(const void* actor_obj, uint16_t dur);                      // 0x004909d0
extern "C" void*    CL_CDECL CL_Fx_SpawnDisintegrateTask00491e50(void* actor_ptr);                           // 0x00491e50
extern "C" void     CL_CDECL CL_FxCleanup_FreeWork2(void* task_ptr);                                         // 0x004938a0
extern "C" void*    CL_CDECL CL_Fx_SpawnE047Portal(const float* pos4, void* owner_actor);                   // 0x00496ab0
extern "C" void     CL_CDECL CL_D3D_PrepareAdditive814(uint32_t);                                            // 0x00499f20
extern "C" void     CL_CDECL CL_FxTask_SpawnExpandRing(
    const uint8_t* actor, uint32_t param_2, uint32_t param_3);                                               // 0x004a0200
extern "C" void     CL_CDECL CL_Fx_CreateSoulCrest(void* actor_obj);                                         // 0x004a1b00
extern "C" void*    CL_CDECL CL_Fx_SpawnShockwave(const float* pos4);                                        // 0x004a61e0
extern "C" int32_t  CL_CDECL CL_Unk004aa000(uintptr_t pkt);                                                 // 0x004aa000
extern "C" void     CL_CDECL CL_Proj_SpawnBallisticTrailTarget(uint32_t* owner, int32_t slot_id);            // 0x004ac880
extern "C" void     CL_CDECL CL_Proj_SpawnBallisticTrailDir(
    uint32_t* owner, int32_t slot_id, const uint32_t* pos4, const uint32_t* dir4);                           // 0x004acb40
extern "C" int32_t  CL_CDECL CL_Fx_DrawShockwavePair(
    const void* pts, int32_t count_a, int32_t count_b, const int32_t* rgba, uintptr_t out_pkt);              // 0x004afa60
extern "C" void     CL_CDECL CL_D3D_PrepareAdditive854(uint32_t);                                            // 0x004b0600
extern "C" uint32_t CL_CDECL CL_FxTask_SpawnRedRing(
    const uint32_t* owner, const float* pos4, float radius, uint32_t dur_in, uint32_t dur_out);              // 0x004b6510
extern "C" void     CL_CDECL CL_Unk004ca920(void* obj, const float* p2, const float* p3, int32_t flag);      // 0x004ca920
extern "C" void     CL_CDECL CL_BeamCharge_StepB(uint8_t* task);                                             // 0x004cdb80
extern "C" void     CL_CDECL CL_BeamCharge_StepA(uint8_t* task);                                             // 0x004d0150
extern "C" uint32_t CL_CDECL CL_Fx_SpawnFireballTask(
    const uint32_t* owner, uint32_t target_h, const void* src_pos, const void* dst_pos,
    uint32_t speed_bits, uint32_t flags, int32_t kind);                                                      // 0x004d0d10
extern "C" uint32_t CL_CDECL CL_Proj_SpawnPillarBeam(
    const uint32_t* owner, const float* pos4, float ring_rad,
    uint32_t dur_in, uint32_t dur_hold, uint32_t dur_out);                                                   // 0x004d9c00
extern "C" void     CL_CDECL CL_2DPrimFlush_Thunk(void);                                                     // 0x004e1120
extern "C" void     CL_CDECL CL_2DPrim_ResetBatchZProxy(uint32_t flags);                                    // 0x004e1400
extern "C" uint32_t CL_CDECL CL_Fx_DrawRibbonFromStruct(
    const void* ribbon_obj, const float* mvp, const float* uv_rect,
    const float* col_rect, uint8_t blend_mode, uint32_t arg6);                                               // 0x004e1410
extern "C" void     CL_CDECL CL_Stage_BindActorSlot(uint8_t* actor, const float* pos);                       // 0x004e3bd0
extern "C" void     CL_CDECL CL_Stage_UnbindActorSlot(uint8_t* actor);                                       // 0x004e3cb0
extern "C" void     CL_CDECL CL_Cam_AddRandomJitter(float scale);                                            // 0x004e6f80
extern "C" void     CL_CDECL CL_Camera_AddShake(
    int32_t slot_idx, const float* pos4, float radius, float freq,
    float amp, int16_t dur, float falloff);                                                                  // 0x004e78a0
extern "C" void*    CL_CDECL CL_FxTask_AllocRaw(int32_t group, int32_t prio, uint16_t type_id);              // 0x004ea140
extern "C" void     CL_CDECL CL_FxTask_FreeRaw(void* task_ptr);                                              // 0x004ea290
extern "C" void*    CL_CDECL CL_Handle_Resolve(uint32_t handle);                                             // 0x004eb000
extern "C" int32_t  CL_CDECL CL_Stage_CheckCellWalkable(const float* pos);                                   // 0x004eb090
extern "C" float    CL_CDECL CL_Vec3_Dist3D(const float* a, const float* b);                                 // 0x004eb1b0
extern "C" void     CL_CDECL CL_Mat4_SetRowsAddPosProxy(float* out, const float* m_in, const float* pos4);   // 0x004eb2c0
extern "C" void     CL_CDECL CL_Mat4_MulRevProxy(float* out, const float* a, const float* b);                // 0x004eb2e0
extern "C" void     CL_CDECL CL_Fx_Vec3TransformCoordMat(float* out4, const float* m, const float* v4);      // 0x004eb300
extern "C" float    CL_CDECL CL_Fx_RandScale(float scale);                                                   // 0x004eb370
extern "C" int32_t  CL_CDECL CL_Fx_RandMod(int32_t max_val);                                                 // 0x004eb390
extern "C" void     CL_CDECL CL_Fx_RandJitterPos(float* out4, const float* base4, float range);              // 0x004eb440
extern "C" int32_t  CL_CDECL CL_Fx_Log2Pow2RoundUp(int32_t v);                                               // 0x004eb4b0
extern "C" void     CL_CDECL CL_Vec4_FromNegYawXZ(float* out4, float yaw);                                   // 0x004eb4d0
extern "C" void     CL_CDECL CL_WrapAnglePi(float* ang);                                                     // 0x004eb580
extern "C" void     CL_CDECL CL_Camera_GetLockOnAimPos(float* out4, const void* actor_ptr);                  // 0x004eb850
extern "C" void     CL_CDECL CL_Fx_StepParticles(void* pts_void, const float acc4[4], int32_t count);        // 0x004ebaa0
extern "C" void     CL_CDECL CL_Mat4_MulElem4(float* out, const float* a, const float* b);                   // 0x004ebca0
extern "C" float    CL_CDECL CL_Vec3_LengthProxy(const float* v);                                            // 0x004ebd20
extern "C" float    CL_CDECL CL_Vec3_Dist(const float* a, const float* b);                                   // 0x004ebd50
extern "C" void     CL_CDECL CL_Vec3_ClampLen(float* out, const float* in, float max_len);                   // 0x004ebdb0
extern "C" void     CL_CDECL CL_Vec3_NormalizeScaleCopyW(float* out4, const float* in4, float scale);        // 0x004ebe10
extern "C" float    CL_CDECL CL_ClampFloatRange(float lo, float hi, float val);                              // 0x004ebf20
extern "C" float    CL_CDECL CL_FloatMin(float a, float b);                                                  // 0x004ebf50
extern "C" int32_t  CL_CDECL CL_ClampIntRange(int32_t lo, int32_t hi, int32_t val);                          // 0x004ebf90
extern "C" int32_t  CL_CDECL CL_Math_Imin(int32_t a, int32_t b);                                             // 0x004ebfb0
extern "C" void     CL_CDECL CL_RingVec4_Push(uint8_t* ring, const uint32_t* vec4);                          // 0x004ec530
extern "C" void*    CL_CDECL CL_VfsPool_Alloc(uint32_t size, int32_t list_idx);                              // 0x004ef540
extern "C" uint32_t CL_CDECL CL_Cpc_SetMotionClip(void* actor_obj, uint32_t motion_id);                    // 0x004efb60
extern "C" uint8_t  CL_CDECL CL_Cpc_SetMotionClipBlend(
    void* actor_obj, uint32_t motion_id, uint32_t blend_frames);                                             // 0x004f00e0
extern "C" void     CL_CDECL CL_Vec3_ScaleKeepW(float* out4, const float* in4, float s);                     // 0x004f6c30
extern "C" void     CL_CDECL CL_Color_LerpRgba(float* out, const float* c0, const float* c1, float t);       // 0x004f6c60
extern "C" void     CL_CDECL CL_Actor_ResetOrbBuf(uint32_t* buf);                                            // 0x004f7fe0
extern "C" uint32_t CL_CDECL CL_Rand16(void);                                                                // 0x004facd0
extern "C" float    CL_CDECL CL_Vec3_Atan2XZ(const float* v);                                                // 0x004fcb90
extern "C" float    CL_CDECL CL_Vec3_Atan2DeltaXZ(const float* from, const float* to);                       // 0x004fcba0
extern "C" float    CL_CDECL CL_Vec3_SetLen(float* out4, const float* in4, float target_len);                // 0x004fcbd0
extern "C" void     CL_CDECL CL_Vec4_AddProxy(float* out, const float* a, const float* b);                   // 0x004fd020
extern "C" void     CL_CDECL CL_Vec4_SubProxy(float* out, const float* a, const float* b);                   // 0x004fd040
extern "C" float    CL_CDECL CL_Math_Fabs(float x);                                                          // 0x004fd4b0
extern "C" void     CL_CDECL CL_ActorList_DestroyAndFree(void* obj);                                         // 0x00501ea0
extern "C" void*    CL_CDECL CL_Actor_AllocProjectile(
    uint32_t owner_h, uint8_t grp, int32_t extra_sz, int32_t team, uint16_t slot_id);                        // 0x00501f90
extern "C" void*    CL_CDECL CL_Enemy_Spawn(void* spawner, int32_t team, const void* ent16);                 // 0x005025e0
extern "C" void     CL_CDECL CL_Enemy_FreeAndDrop(void* actor);                                              // 0x005026e0
extern "C" void     CL_CDECL CL_Hitbox_EnableAtkSlot(
    void* actor_obj, const uint32_t* entry, int32_t slot, int32_t has_trail);                                // 0x005036d0
extern "C" void     CL_CDECL CL_Actor_ResetCombatFlags(void* actor_obj, int32_t load_preset);                // 0x00503910
extern "C" int32_t  CL_CDECL CL_Stage_CheckWall(
    float* out_pos, const float* pos_orig, const float* pos_target, const float* wall_params);               // 0x00503fb0
extern "C" uint64_t CL_CDECL CL_Stage_EvalFloor(float* floor_out, const float* pos);                         // 0x00505570
extern "C" void     CL_CDECL CL_StageCutscene_Start(uint32_t mode, int32_t param1, uint32_t param2);         // 0x00506c50
extern "C" void     CL_CDECL CL_WaveSpawner_ClearForceKill(uint8_t* sp);                                     // 0x00507030
extern "C" void     CL_CDECL CL_WaveSpawner_SetGroupClearMode(uint32_t group_id, int32_t mode);              // 0x005071d0
extern "C" void     CL_CDECL CL_Squad_Recall(void* player_obj, uint32_t slot_filter);                        // 0x00509550
extern "C" void     CL_CDECL CL_Mat4_Identity(float* out);                                                   // 0x00543ce0
extern "C" void     CL_CDECL CL_Vec3_Sub(float* out, const float* a, const float* b);                        // 0x00543e20
extern "C" float    CL_CDECL CL_Vec3_Dot(const float* a, const float* b);                                    // 0x00543f50
extern "C" void     CL_CDECL CL_Vec3_Scale(float* out, const float* in, float scale);                        // 0x00543fb0
extern "C" void     CL_CDECL CL_Vec4_Copy(void* dst, const void* src);                                       // 0x005440c0
extern "C" void     CL_CDECL CL_Vec4_Add(float* out, const float* a, const float* b);                        // 0x005440e0
extern "C" void     CL_CDECL CL_Vec4_Sub(float* out, const float* a, const float* b);                        // 0x00544140
extern "C" void     CL_CDECL CL_Vec3_CrossVec4(float* out, const float* a, const float* b);                  // 0x00544280
extern "C" void     CL_CDECL CL_Vec3_NormalizeVec4(float* out, const float* in);                             // 0x005442f0
extern "C" float    CL_CDECL CL_Vec3_Length(const float* v);                                                 // 0x00544310
extern "C" void     CL_CDECL CL_Vec4_Scale(float* out, const float* v, float scale);                         // 0x00544380
extern "C" uint32_t CL_CDECL CL_Pad_SetVibration(int32_t, int32_t, int32_t, int32_t, int32_t);               // 0x00578ec0

namespace {

static inline int8_t rd_i8(const void* p, size_t off) {
  int8_t v = 0;
  std::memcpy(&v, reinterpret_cast<const uint8_t*>(p) + off, 1U);
  return v;
}

static inline uint16_t rd_u16(const void* p, size_t off) {
  uint16_t v = 0;
  std::memcpy(&v, reinterpret_cast<const uint8_t*>(p) + off, 2U);
  return v;
}

static inline int16_t rd_i16(const void* p, size_t off) {
  int16_t v = 0;
  std::memcpy(&v, reinterpret_cast<const uint8_t*>(p) + off, 2U);
  return v;
}

static inline uint32_t rd_u32(const void* p, size_t off) {
  uint32_t v = 0;
  std::memcpy(&v, reinterpret_cast<const uint8_t*>(p) + off, 4U);
  return v;
}

static inline float rd_f32(const void* p, size_t off) {
  float v = 0.0f;
  std::memcpy(&v, reinterpret_cast<const uint8_t*>(p) + off, 4U);
  return v;
}

static inline void wr_u16(void* p, size_t off, uint16_t v) {
  std::memcpy(reinterpret_cast<uint8_t*>(p) + off, &v, 2U);
}

static inline void wr_i16(void* p, size_t off, int16_t v) {
  std::memcpy(reinterpret_cast<uint8_t*>(p) + off, &v, 2U);
}

static inline void wr_u32(void* p, size_t off, uint32_t v) {
  std::memcpy(reinterpret_cast<uint8_t*>(p) + off, &v, 4U);
}

static inline void wr_f32(void* p, size_t off, float v) {
  std::memcpy(reinterpret_cast<uint8_t*>(p) + off, &v, 4U);
}

static inline uint32_t f32_bits(float v) {
  uint32_t b = 0U;
  std::memcpy(&b, &v, 4U);
  return b;
}

static inline float u32_to_f32(uint32_t b) {
  float v = 0.0f;
  std::memcpy(&v, &b, 4U);
  return v;
}

static inline uint8_t* menu_slot_u8(uint32_t va) {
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

static inline uint8_t* unk67da20_u8(uint32_t va) {
  return reinterpret_cast<uint8_t*>(CL_GLOBAL_PTR(uint8_t, g_Unk0067da20, 0x0067da20)) +
         (va - 0x0067da20U);
}

// --- Constants & file-local BSS storage (absent from cl_globals.h) --------
constexpr float kPi    = 3.14159274f;
constexpr float kTwoPi = 6.28318548f;

// 0x005c2014..0x005c2023 (mutable .data; initialized by 0x00439e00 per stage)
static float kCenter5c2014[4] = { 64.0f, -48.0f, 64.0f, 0.0f };
// 0x005918b8..0x005918c7
static const float kCenter5918b8[4] = { 64.0f, 0.0f, 64.0f, 1.0f };
// 0x005c2064 (BSS/data countdown in 0x00438330; absent from cl_globals.h)
static int32_t s_Unk005c2064 = 0x78;
// 0x005c2068..0x005c20a7 (arena corner points mutated in 0x00438830; absent from cl_globals.h)
static float s_Unk005c2068[4][4] = {
  { 204.0f, -56.0f, 204.0f, 1.0f },
  { 204.0f, -56.0f, -76.0f, 1.0f },
  { -76.0f, -56.0f, -76.0f, 1.0f },
  { -76.0f, -56.0f, 204.0f, 1.0f },
};
// 0x005c20a8..0x005c20b7
static const float kCornerYaw5c20a8[4] = {
  0.785398185f, 2.35619450f, -2.35619450f, -0.785398185f
};
// 0x0067fda8, 0x0067fe30 (boss phase history bytes/u16 in 0x00442bf0; absent from cl_globals.h)
static uint16_t s_Unk0067fda8 = 0U;
static uint16_t s_Unk0067fe30 = 0U;
// 0x0067fc78, 0x0067fc7a (minion spawn wave timer/index in 0x00442750; absent from cl_globals.h)
static uint16_t s_Unk0067fc78 = 0U;
static uint16_t s_Unk0067fc7a = 0U;
// 0x00936170..0x0093682f (17-segment double-ring vertex buffer in 0x004931c0/0x004936d0; absent from cl_globals.h)
alignas(16) static uint8_t s_Vbuf_00936170[0x6c0]{};
// 0x005c27b0..0x005c27cb (phase transition table for 0x00442750)
static const int8_t kBossNext_005c27b0[28] = {
  1, 2, 3, 4, 5, 3, 7, 8, 9, 10, 11, 9, 13, 14,
  15, 16, 17, 15, 19, 20, 21, 22, 23, 21, 25, 26, 18, 0
};

// --- Static helper subroutines ----------------------------------------------

// 0x00438330 (STATIC_HELPER)
static uint32_t CL_CDECL helper_00438330(void* actor, const float* target_pos) {
  const int32_t cnt = s_Unk005c2064 - 1;
  s_Unk005c2064 = cnt;
  if (cnt < 0) {
    return 1U;
  }
  uint8_t* act = static_cast<uint8_t*>(actor);
  float* pos = reinterpret_cast<float*>(act + 0x750U);
  float diff[4];
  CL_Vec4_Sub(diff, target_pos, pos);
  const float target_yaw = std::atan2(-diff[0], -diff[2]);
  wr_f32(act, 0x744U, CL_Angle_StepTowards(target_yaw, rd_f32(act, 0x744U), 0.0698131695f));
  const float len = CL_Vec3_LengthProxy(diff);
  if (len > 1.0f) {
    const float spd = CL_ClampFloatRange(0.099999994f, 2.0f, len * 0.100000001f);
    float* vel = reinterpret_cast<float*>(act + 0x1f4U);
    CL_Vec3_NormalizeScaleCopyW(vel, diff, spd);
    CL_Vec4_Add(pos, pos, vel);
    CL_Boss_UpdateMoveAnim00438c20(act);
    return 0U;
  }
  CL_Vec4_Copy(act + 0x1f4U, diff);
  CL_Vec4_Add(pos, pos, diff);
  CL_Boss_UpdateMoveAnim00438c20(act);
  s_Unk005c2064 = 0;
  return 1U;
}

// 0x00488290 (STATIC_HELPER)
static void CL_CDECL helper_00488290(int16_t param_1, int16_t param_2, float param_3) {
  uint8_t* p = CL_GLOBAL_PTR(uint8_t, g_FxBlurParams_0069d270, 0x0069d270);
  wr_u16(&CL_GLOBAL_VAR(uint32_t, g_FxBlurActive_0079e0a4, 0x0079e0a4), 0U, 1U);
  p[0] = (p[1] != 0U) ? 1U : 0U;
  p[1] = 2U;
  wr_i16(p, 4U, param_1);
  wr_i16(p, 6U, param_2);
  wr_f32(p, 8U, param_3);
}

// 0x004883a0 (STATIC_HELPER)
static void CL_CDECL helper_004883a0(void) {
  if (rd_u16(&CL_GLOBAL_VAR(uint32_t, g_FxBlurActive_0079e0a4, 0x0079e0a4), 0U) == 0U) {
    helper_00488290(0x3c, 0x70, 0.400000006f);
  }
}

// 0x004883c0 (STATIC_HELPER)
static void CL_CDECL helper_004883c0(void) {
  if (rd_u16(&CL_GLOBAL_VAR(uint32_t, g_FxBlurActive_0079e0a4, 0x0079e0a4), 0U) == 0U) {
    helper_00488290(0x1e, 0x70, 0.400000006f);
  }
}

// 0x004404a0 (STATIC_HELPER)
static void CL_CDECL helper_004404a0(float intensity) {
  CL_GLOBAL_VAR(uint8_t, g_ScreenFlashPending_0067fc74, 0x0067fc74) = 1U;
  CL_GLOBAL_VAR(float, g_ScreenFlashIntensity_0067fb68, 0x0067fb68) = intensity;
}

// 0x00493830 (STATIC_HELPER)
static int32_t CL_CDECL sub_00493830(void* task_ptr) {
  uint8_t* task = static_cast<uint8_t*>(task_ptr);
  uint8_t* work = cl_ptr32_decode<uint8_t>(rd_u32(task, 0xecU));
  if (work == nullptr) {
    return -1;
  }
  task[0x14U] = 1U;
  work[2U] = 0U;
  wr_u32(work, 8U, 0U);
  wr_u32(work, 0x0cU, 0U);
  for (int32_t i = 0; i < 16; ++i) {
    uint8_t* ring_tail = work + 0x24U + static_cast<size_t>(i) * 0x14U;
    uint8_t* vbuf = work + 0x160U + static_cast<size_t>(i) * 0x40U;
    wr_u16(ring_tail, 2U, 0U);
    wr_u16(ring_tail, 0U, 0U);
    ring_tail[0x0aU] = 4U;
    ring_tail[0x0bU] = static_cast<uint8_t>(CL_Fx_Log2Pow2RoundUp(4));
    wr_f32(ring_tail, 4U, u32_to_f32(0x3eccccccU));
    wr_u32(ring_tail, 0x0cU, cl_ptr32_encode(vbuf));
  }
  work[3U] = 1U;
  return 0;
}

// 0x004931c0 (STATIC_HELPER)
static void CL_CDECL sub_004931c0(float radius, uint32_t tex_row) {
  static const uint32_t kUvPairs[12][4] = {
    { 0x3f102000U, 0x3ea10000U, 0x3f800000U, 0U },
    { 0x3f1be000U, 0x3ea10000U, 0x3f800000U, 0U },
    { 0x3f102000U, 0x3ed05555U, 0x3f800000U, 0U },
    { 0x3f1be000U, 0x3ed05555U, 0x3f800000U, 0U },
    { 0x3f102000U, 0x3ed05555U, 0x3f800000U, 0U },
    { 0x3f1be000U, 0x3ed05555U, 0x3f800000U, 0U },
    { 0x3f102000U, 0x3effaaabU, 0x3f800000U, 0U },
    { 0x3f1be000U, 0x3effaaabU, 0x3f800000U, 0U },
    { 0x3f102000U, 0x3effaaabU, 0x3f800000U, 0U },
    { 0x3f1be000U, 0x3effaaabU, 0x3f800000U, 0U },
    { 0x3f102000U, 0x3f178000U, 0x3f800000U, 0U },
    { 0x3f1be000U, 0x3f178000U, 0x3f800000U, 0U },
  };
  const int32_t scaled_n = static_cast<int32_t>(radius * u32_to_f32(0x3f666666U));
  const int32_t min_n = CL_Math_Imin(0x18, scaled_n);
  const float r_inner = radius - static_cast<float>(min_n);
  float ang = 0.0f;
  for (int32_t i = 0; i < 17; ++i) {
    uint8_t* v = s_Vbuf_00936170 + 0x50U + static_cast<size_t>(i) * 0x60U;
    const size_t pair = (static_cast<size_t>(tex_row) * 2U + static_cast<size_t>(i & 1)) * 2U;
    const float s = std::sinf(ang);
    const float c = std::cosf(ang);

    std::memcpy(v - 0x50U, kUvPairs[pair], 16U);
    wr_u32(v - 0x40U, 0U, 0U);
    wr_u32(v - 0x40U, 4U, 0U);
    wr_u32(v - 0x40U, 8U, 0U);
    wr_u32(v - 0x40U, 12U, 0U);
    wr_f32(v - 0x30U, 0U, s * r_inner);
    wr_f32(v - 0x30U, 4U, -2.0f);
    wr_f32(v - 0x30U, 8U, c * r_inner);
    wr_f32(v - 0x30U, 12U, 1.0f);

    std::memcpy(v - 0x20U, kUvPairs[pair + 1U], 16U);
    wr_u32(v - 0x10U, 0U, 0x80U);
    wr_u32(v - 0x10U, 4U, 0x80U);
    wr_u32(v - 0x10U, 8U, 0x80U);
    wr_u32(v - 0x10U, 12U, 0x80U);
    wr_f32(v, 0U, s * radius);
    wr_f32(v, 4U, 0.0f);
    wr_f32(v, 8U, c * radius);
    wr_f32(v, 12U, 1.0f);

    ang += u32_to_f32(0x3ec90fdbU);
  }
}

// 0x004934c0 (STATIC_HELPER)
static int32_t CL_CDECL sub_004934c0(uintptr_t out_pkt) {
  const int32_t n = CL_Gs_WriteReg(8U, 0, 5U, 0U, out_pkt);
  return n + CL_Gs_WriteReg(
      0x47U, 0, 0x71001U, 0U, out_pkt + static_cast<uintptr_t>(n) * 0x10U);
}

// 0x00493500 (STATIC_HELPER)
static int32_t CL_CDECL sub_00493500(const uint8_t* work, uintptr_t out_pkt) {
  static const uint32_t kUvRectBits[4][4] = {
    { 0x3f07e000U, 0x3e020000U, 0x3f800000U, 0U },
    { 0x3f07e000U, 0x3e3e0000U, 0x3f800000U, 0U },
    { 0x3ef04000U, 0x3e020000U, 0x3f800000U, 0U },
    { 0x3ef04000U, 0x3e3e0000U, 0x3f800000U, 0U },
  };
  float uv_rect[16];
  std::memcpy(uv_rect, kUvRectBits, sizeof(uv_rect));
  const float col_rect[16] = {
    192.0f, 128.0f, 128.0f, 98.0f,
    192.0f, 128.0f, 128.0f, 98.0f,
    192.0f, 128.0f, 128.0f, 98.0f,
    192.0f, 128.0f, 128.0f, 98.0f,
  };
  int32_t qwc = CL_Gs_WriteReg(6U, 0, 0x29443a00U, 0x2006b7c6U, out_pkt);
  qwc += CL_Gs_WriteReg(
      0x42U, 0, 0x68U, 0x40U, out_pkt + static_cast<uintptr_t>(qwc) * 0x10U);
  CL_2DPrim_ResetBatchZProxy(0x5cU);

  const uint8_t* cam = cl_ptr32_decode<const uint8_t>(
      CL_GLOBAL_VAR(uint32_t, g_ActiveCameraPtr, 0x00ad6408));
  if (cam != nullptr) {
    const float* mvp = reinterpret_cast<const float*>(cam + 0xf0U);
    const int32_t n_ribs = static_cast<int32_t>(work[3U]);
    const uint8_t* rib = work + 0x20U;
    for (int32_t i = 0; i < n_ribs; ++i) {
      qwc += static_cast<int32_t>(CL_Fx_DrawRibbonFromStruct(
          rib, mvp, uv_rect, col_rect, 0x5cU,
          static_cast<uint32_t>(out_pkt + static_cast<uintptr_t>(qwc) * 0x10U)));
      rib += 0x14U;
    }
  }
  CL_2DPrimFlush_Thunk();
  return qwc;
}

// 0x004936d0 (STATIC_HELPER)
static int32_t CL_CDECL sub_004936d0(const uint8_t* work, uintptr_t out_pkt) {
  const uint32_t c0 = static_cast<uint32_t>(work[0U]);
  const uint32_t c1 = static_cast<uint32_t>(work[1U]);
  const int32_t diff = static_cast<int32_t>(c0) - static_cast<int32_t>(c1);
  const int32_t qtr = static_cast<int32_t>(c0 >> 2U);
  int32_t alpha = 0;
  if (diff < qtr) {
    alpha = (qtr != 0) ? ((diff << 7) / qtr) : 0;
  } else {
    alpha = (c0 != 0U) ? ((static_cast<int32_t>(c1) << 7) / static_cast<int32_t>(c0)) : 0;
  }

  int32_t qwc = CL_Gs_WriteReg(6U, 0, 0x29443a00U, 0x2006b962U, out_pkt);
  qwc += CL_Gs_WriteReg(
      0x42U, 0, 0x68U, static_cast<uint32_t>(alpha),
      out_pkt + static_cast<uintptr_t>(qwc) * 0x10U);

  const uint8_t* cam = cl_ptr32_decode<const uint8_t>(
      CL_GLOBAL_VAR(uint32_t, g_ActiveCameraPtr, 0x00ad6408));
  if (cam == nullptr) {
    return qwc;
  }
  const float* mvp = reinterpret_cast<const float*>(cam + 0xf0U);
  const float* pos4 = reinterpret_cast<const float*>(work + 0x10U);

  float mat1[16];
  CL_Mat4_Identity(mat1);
  CL_Mat4_SetRowsAddPosProxy(mat1, mat1, pos4);
  CL_Mat4_MulRevProxy(mat1, mvp, mat1);
  qwc += static_cast<int32_t>(
      CL_ScreenVerts_PushTrisStruct48(mat1, s_Vbuf_00936170, 0x5cU, 0x22));

  float mat2[16];
  CL_Mat4_Identity(mat2);
  CL_Mat4_SetRowsAddPosProxy(mat2, mat2, pos4);
  const float flip_y[4] = { 1.0f, -1.0f, 1.0f, 1.0f };
  CL_Mat4_MulElem4(mat2, mat2, flip_y);
  CL_Mat4_MulRevProxy(mat2, mvp, mat2);
  qwc += static_cast<int32_t>(
      CL_ScreenVerts_PushTrisStruct48(mat2, s_Vbuf_00936170, 0x5cU, 0x22));
  return qwc;
}

// 0x00492f40 (STATIC_HELPER)
static void CL_CDECL sub_00492f40(uint8_t* task) {
  uint8_t* work = cl_ptr32_decode<uint8_t>(rd_u32(task, 0xecU));
  if (work == nullptr) {
    return;
  }
  const uint32_t phase = CL_GLOBAL_VAR(uint32_t, g_GameUpdatePhase, 0x00acad58);
  if (phase == 0U) {
    if (menu_slot_u8(0x00ad63ecU)[0U] != 0U) {
      return;
    }
    const uint8_t rem = static_cast<uint8_t>(work[1U] - 1U);
    work[1U] = rem;
    if (rem == 0U) {
      task[0x14U] = 3U;
      return;
    }
    const int32_t n_act = CL_Math_Imin(16, static_cast<int32_t>(static_cast<uint8_t>(work[3U] + 1U)));
    work[3U] = static_cast<uint8_t>(n_act);

    float spd = rd_f32(work, 8U);
    if (rd_f32(work, 4U) < 70.0f) {
      spd += u32_to_f32(0x3dccccccU);
    } else {
      spd *= u32_to_f32(0x3f4ccccdU);
    }
    wr_f32(work, 8U, spd);
    wr_f32(work, 4U, rd_f32(work, 4U) + spd);

    if ((menu_slot_u8(0x00ad6140U)[0U] & 1U) == 0U) {
      const uint8_t row = static_cast<uint8_t>(work[2U] + 1U);
      work[2U] = (row > 2U) ? 0U : row;
    }

    const float r_cur = rd_f32(work, 4U);
    const float r_ring = r_cur - 10.0f;
    for (int32_t i = 0; i < n_act; ++i) {
      const float ang = CL_Fx_RandScale(kTwoPi) - kPi;
      const float off[4] = { std::sinf(ang) * r_ring, 0.0f, std::cosf(ang) * r_ring, 0.0f };
      float pos4[4];
      CL_Vec4_Add(pos4, off, reinterpret_cast<const float*>(work + 0x10U));
      const float range1 = CL_FloatMin(r_cur * 0.5f, 30.0f);
      CL_Fx_RandJitterPos(pos4, pos4, range1);
      const float range2 = CL_FloatMin(r_cur * 0.5f, 30.0f);
      float tgt4[4];
      CL_Fx_RandJitterPos(tgt4, pos4, range2);
      uint8_t* ring = work + 0x20U + static_cast<size_t>(i) * 0x14U;
      for (int32_t j = 0; j < 4; ++j) {
        float lerp4[4];
        CL_Color_LerpRgba(lerp4, pos4, tgt4, static_cast<float>(j) * 0.25f);
        CL_Fx_RandJitterPos(lerp4, lerp4, 2.0f);
        CL_RingVec4_Push(ring, reinterpret_cast<const uint32_t*>(lerp4));
      }
    }
  }
  if (CL_GLOBAL_VAR(uint32_t, g_GameUpdatePhase, 0x00acad58) == 2U) {
    sub_004931c0(rd_f32(work, 4U), static_cast<uint32_t>(work[2U]));
    uintptr_t& cmd_ptr = CL_GLOBAL_VAR(uintptr_t, g_RenderCmdPtr, 0x007b4180);
    const uintptr_t base = cmd_ptr;
    const uintptr_t buf_end =
        reinterpret_cast<uintptr_t>(CL_GLOBAL_PTR(uint8_t, g_RenderCmdPool, 0x007b4188)) + 0xc0000U +
        static_cast<uintptr_t>(CL_GLOBAL_VAR(uint32_t, g_GpuActiveBufIdx, 0x00ad9d30)) * 0xc0000U;
    const int32_t avail = static_cast<int32_t>(static_cast<uint32_t>(buf_end - base) & 0xfffffff0U);
    if (0x4000 < avail) {
      int32_t qwc = sub_004934c0(base + 0x10U);
      qwc += sub_00493500(work, base + static_cast<uintptr_t>(qwc + 1) * 0x10U);
      qwc += sub_004936d0(work, base + static_cast<uintptr_t>(qwc + 1) * 0x10U);
      CL_D3D_PrepareAdditive814(
          static_cast<uint32_t>(base + static_cast<uintptr_t>(qwc + 1) * 0x10U));
      if (qwc != 0) {
        CL_NoOp_00405ba0();
      }
      cmd_ptr += static_cast<uintptr_t>(qwc + 2) * 0x10U;
    }
  }
}

// 0x00492ef0 (STATIC_HELPER callback)
static void CL_CDECL cl_fx_00492ef0(void* task_ptr) {
  uint8_t* task = static_cast<uint8_t*>(task_ptr);
  switch (task[0x14U]) {
    case 0U:
      if (sub_00493830(task) == 0) {
        sub_00492f40(task);
      }
      break;
    case 1U:
      sub_00492f40(task);
      break;
    case 2U:
      task[0x14U] = 3U;
      break;
    case 3U:
      CL_FxTask_FreeRaw(task);
      break;
    default:
      break;
  }
}

// 0x00492e80 (STATIC_HELPER)
static void CL_CDECL helper_00492e80(void* actor) {
  uint8_t* task = static_cast<uint8_t*>(CL_FxTask_AllocRaw(-1, 1, 0x24U));
  if (task == nullptr) {
    return;
  }
  wr_u32(task, 0x00U, cl_ptr32_encode(reinterpret_cast<const void*>(cl_fx_00492ef0)));
  wr_u32(task, 0x04U, cl_ptr32_encode(reinterpret_cast<const void*>(CL_FxCleanup_FreeWork2)));
  uint8_t* work = static_cast<uint8_t*>(CL_VfsPool_Alloc(0x560U, 2));
  wr_u32(task, 0xecU, cl_ptr32_encode(work));
  if (work == nullptr) {
    CL_FxTask_FreeRaw(task);
    return;
  }
  CL_Camera_GetLockOnAimPos(reinterpret_cast<float*>(work + 0x10U), actor);
  work[1] = 0x28U;
  work[0] = 0x28U;
  wr_f32(work, 4U, 10.0f);
}

// 0x004aa040 (STATIC_HELPER)
static int32_t CL_CDECL sub_004aa040(uint8_t* act) {
  wr_u16(act, 0x12c2U, 0x26U);
  wr_u16(act, 0x12c0U, 0x26U);
  wr_u16(act, 0x12d4U, 1U);
  wr_u32(act, 0x12d0U, 0U);
  wr_f32(act, 0x128cU, 1.0f);
  wr_f32(act, 0x127cU, 0.0f);
  wr_u16(act, 0x12c6U, 0U);
  wr_u16(act, 0x12b8U, 0U);
  wr_u16(act, 0x12baU, 0U);
  wr_u16(act, 0x12c4U, 8U);
  wr_f32(act, 0x12c8U, CL_Vec3_LengthProxy(reinterpret_cast<const float*>(act + 0x1270U)));
  wr_u16(act, 0x12daU, 0U);
  wr_u16(act, 0x12d8U, 0U);
  for (size_t i = 0; i < 0x80U; ++i) {
    uint8_t* pt = act + 0x278U + i * 0x20U;
    wr_u16(pt, 0U, 0U);
    wr_u16(pt, 2U, 0U);
  }
  wr_u16(act, 0x12dcU, 4U);
  act[0x1d8U] = 1U;
  return 0;
}

// 0x004a9910 (STATIC_HELPER)
static void CL_CDECL sub_004a9910(uint8_t* act) {
  if (rd_u16(act, 0x12d4U) != 1U) {
    return;
  }
  const float acc4[4] = { 0.0f, u32_to_f32(0xbdcccccdU), 0.0f, u32_to_f32(0x3f6b851fU) };
  CL_Fx_StepParticles(act + 0x25cU, acc4, 0x80);
  int32_t alive = 0;
  for (size_t i = 0; i < 0x80U; ++i) {
    if (rd_u16(act + 0x278U + i * 0x20U, 0U) != 0U) {
      ++alive;
    }
  }
  if (alive == 0 && rd_u16(act, 0x12d4U) == 1U) {
    wr_u16(act, 0x12d4U, 2U);
  }
}

// 0x004a9d40 (STATIC_HELPER)
static void CL_CDECL sub_004a9d40(uint8_t* act) {
  const float base_yaw = std::atan2f(rd_f32(act, 0x1278U), rd_f32(act, 0x1270U));
  const float r_spread = rd_f32(act, 0x12b0U);
  const float r_dist = rd_f32(act, 0x12b4U);
  const float prod = r_spread * r_dist;
  const int32_t raw_cnt = static_cast<int32_t>((prod + prod) * 0.5f * 0.100000001f) * 2;
  const int32_t count = CL_ClampIntRange(2, 8, raw_cnt);

  for (int32_t i = 0; i < count; ++i) {
    if (rd_i16(act, 0x12daU) >= 0x80) {
      wr_u16(act, 0x12daU, 0U);
    }
    const int16_t idx = rd_i16(act, 0x12daU);
    wr_u16(act, 0x12daU, static_cast<uint16_t>(idx + 1));
    uint8_t* p = act + 0x1f4U + static_cast<size_t>(idx) * 0x20U;
    wr_f32(p, 0x78U, CL_Fx_RandScale(1.0f) - 0.5f);
    wr_f32(p, 0x7cU, CL_Fx_RandScale(u32_to_f32(0xbf999999U)) - u32_to_f32(0x3f666666U));
    wr_f32(act + 0x1f4U + static_cast<size_t>(idx + 4) * 0x20U, 0U, CL_Fx_RandScale(1.0f) - 0.5f);

    float ang = CL_Fx_RandScale(r_spread) - r_spread * 0.5f + base_yaw;
    CL_WrapAnglePi(&ang);
    float pos4[4] = { std::cosf(ang) * r_dist, 0.0f, std::sinf(ang) * r_dist, 0.0f };
    CL_Vec4_Add(pos4, pos4, reinterpret_cast<const float*>(act + 0x12a0U));
    pos4[1] -= u32_to_f32(0x3e4cccccU);
    std::memcpy(p + 0x68U, pos4, 16U);

    const uint16_t life = static_cast<uint16_t>(CL_Fx_RandMod(10) + 7);
    wr_u16(p, 0x86U, life);
    wr_u16(p, 0x84U, life);
  }
  wr_u16(act, 0x12d4U, 1U);
}

// 0x004a99a0 (STATIC_HELPER)
static void CL_CDECL sub_004a99a0(uint8_t* act) {
  uint8_t* esi = act + 0x1f4U;
  if (rd_u16(act, 0x12bcU) != 0U) {
    wr_u16(esi, 0x10c8U, 0U);
    CL_Stage_UnbindActorSlot(act);
  }
  const int16_t life = static_cast<int16_t>(rd_i16(esi, 0x10ccU) - 1);
  wr_i16(esi, 0x10ccU, life);
  if (life > 0x14) {
    return;
  }
  if (life <= 0 && rd_u16(esi, 0x10c6U) == 0U) {
    wr_u16(esi, 0x10c6U, 1U);
  }

  float* pos4 = reinterpret_cast<float*>(esi + 0x108cU);
  if (CL_Stage_CheckCellWalkable(pos4) != 0) {
    act[0x1d8U] = 2U;
    return;
  }

  if (rd_u16(esi, 0x10d2U) == 0U) {
    float floor_out[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
    if (CL_Stage_EvalFloor(floor_out, pos4) == 0ULL) {
      std::memset(esi + 0x106cU, 0, 32U);
      if (rd_u16(esi, 0x10c6U) == 0U) {
        wr_u16(esi, 0x10c6U, 1U);
      }
    } else {
      wr_f32(esi, 0x1090U, floor_out[3]);
      wr_f32(esi, 0x10b0U, floor_out[3]);
      if (std::fabs(0.0) > 10.0) {
        std::memset(esi + 0x106cU, 0, 32U);
        wr_u16(esi, 0x10d2U, 1U);
        if (rd_u16(esi, 0x10c6U) == 0U) {
          wr_u16(esi, 0x10c6U, 1U);
        }
      } else {
        uint8_t wall_params[32]{};
        wr_f32(wall_params, 0x0cU, u32_to_f32(0xb8d1b717U));
        wr_u16(wall_params, 0x10U, 8U);
        if (CL_Stage_CheckWall(
                pos4, reinterpret_cast<const float*>(esi + 0x109cU), pos4,
                reinterpret_cast<const float*>(wall_params)) != 0) {
          std::memset(esi + 0x106cU, 0, 32U);
          wr_u16(esi, 0x10d2U, 1U);
          if (rd_u16(esi, 0x10c6U) == 0U) {
            wr_u16(esi, 0x10c6U, 1U);
          }
        }
      }
    }
  }

  wr_f32(esi, 0x1098U, 1.0f);
  if (rd_u16(esi, 0x10d2U) != 0U) {
    wr_u16(esi, 0x10d2U, 3U);
    return;
  }

  std::memcpy(esi + 0x109cU, pos4, 16U);
  float* vel = reinterpret_cast<float*>(esi + 0x107cU);
  const float* acc = reinterpret_cast<const float*>(esi + 0x106cU);
  CL_Vec4_Add(vel, vel, acc);
  CL_Vec4_Add(pos4, pos4, vel);
  wr_f32(esi, 0x10c0U, CL_Vec3_Dist(reinterpret_cast<const float*>(esi + 0x10acU), pos4));
  sub_004a9d40(act);

  if (rd_u16(esi, 0x10eaU) == 2U) {
    const uint16_t t = static_cast<uint16_t>(rd_u16(esi, 0x10e8U) - 1U);
    wr_u16(esi, 0x10e8U, (t == 0U) ? 6U : t);
  }

  std::memcpy(esi + 0x30U, pos4, 16U);
  wr_f32(esi, 0x50U, std::sinf(rd_f32(esi, 0x10bcU) * 0.5f) * rd_f32(esi, 0x10c0U));

  float fwd[4];
  CL_Vec3_NormalizeVec4(fwd, vel);
  fwd[3] = 0.0f;
  float* row2 = reinterpret_cast<float*>(esi + 0x20U);
  CL_Vec4_Scale(row2, fwd, -1.0f);

  float* row0 = reinterpret_cast<float*>(esi + 0x00U);
  float* row1 = reinterpret_cast<float*>(esi + 0x10U);
  row1[0] = 0.0f;
  row1[1] = 1.0f;
  row1[2] = 0.0f;
  row1[3] = 0.0f;
  CL_Vec3_CrossVec4(row0, row2, row1);
  CL_Vec3_CrossVec4(row1, row2, row0);
  CL_Vec3_NormalizeVec4(row0, row0);
  wr_u32(esi, 0x0cU, 0U);
  CL_Vec3_NormalizeVec4(row1, row1);
  wr_u32(esi, 0x1cU, 0U);

  if (rd_u16(esi, 0x10c6U) == 1U) {
    const int16_t c = rd_i16(esi, 0x10d0U);
    if (c > 0) {
      wr_i16(esi, 0x10d0U, static_cast<int16_t>(c - 1));
    } else {
      wr_u16(esi, 0x10d2U, 3U);
      wr_u16(esi, 0x10c6U, 2U);
    }
  }
  if (rd_u16(esi, 0x10d2U) == 0U && rd_i16(esi, 0x10d0U) > 2) {
    wr_u16(esi, 0x10c8U, 1U);
    CL_Stage_BindActorSlot(act, pos4);
  }
}

// 0x004a9ec0 (STATIC_HELPER)
static void CL_CDECL sub_004a9ec0(uint8_t* act) {
  if (CL_GLOBAL_VAR(uint32_t, g_GameUpdatePhase, 0x00acad58) != 2U) {
    return;
  }
  static const int32_t kColors[5][4] = {
    { 0x70, 0x60, 0x60, 0x38 },
    { 0x70, 0x60, 0x60, 0x40 },
    { 0x68, 0x68, 0x68, 0x38 },
    { 0x00, 0x00, 0x00, 0x20 },
    { 0x30, 0x10, 0x10, 0x20 },
  };
  const int32_t idx = (CL_Fx_RandMod(0xc) >= 0xb) ? 4 : 3;
  uintptr_t& cmd_ptr = CL_GLOBAL_VAR(uintptr_t, g_RenderCmdPtr, 0x007b4180);
  const uintptr_t base = cmd_ptr;
  const uintptr_t buf_end =
      reinterpret_cast<uintptr_t>(CL_GLOBAL_PTR(uint8_t, g_RenderCmdPool, 0x007b4188)) + 0xc0000U +
      static_cast<uintptr_t>(CL_GLOBAL_VAR(uint32_t, g_GpuActiveBufIdx, 0x00ad9d30)) * 0xc0000U;
  const int32_t avail = static_cast<int32_t>(static_cast<uint32_t>(buf_end - base) & 0xfffffff0U);
  if (0x6400 < avail) {
    int32_t qwc = CL_Unk004aa000(base + 0x10U);
    qwc += CL_Fx_DrawShockwavePair(
        act + 0x25cU, 0, 0x80, kColors[idx],
        base + static_cast<uintptr_t>(qwc + 1) * 0x10U);
    CL_D3D_PrepareAdditive854(
        static_cast<uint32_t>(base + static_cast<uintptr_t>(qwc + 1) * 0x10U));
    if (qwc != 0) {
      CL_NoOp_00405ba0();
    }
    cmd_ptr += static_cast<uintptr_t>(qwc + 2) * 0x10U;
  }
}

// 0x004a9890 (STATIC_HELPER)
static void CL_CDECL sub_004a9890(uint8_t* act) {
  if (CL_GLOBAL_VAR(uint32_t, g_GameUpdatePhase, 0x00acad58) == 0U) {
    sub_004a99a0(act);
    sub_004a9910(act);
    if (rd_u16(act, 0x12b8U) == 0U && rd_u16(act, 0x12c6U) == 1U) {
      wr_u16(act, 0x12b8U, 1U);
    }
    if (rd_u16(act, 0x12c6U) == 3U && rd_u16(act, 0x12d4U) == 2U) {
      act[0x1d8U] = static_cast<uint8_t>(act[0x1d8U] + 1U);
    }
    return;
  }
  if (CL_GLOBAL_VAR(uint32_t, g_GameUpdatePhase, 0x00acad58) == 2U) {
    sub_004a9ec0(act);
  }
}

// 0x004a9790 (STATIC_HELPER callback)
static float CL_CDECL cl_proj_004a9790(void* actor_obj, void* target_obj) {
  const uint8_t* proj = static_cast<const uint8_t*>(actor_obj);
  uint8_t* tgt = static_cast<uint8_t*>(target_obj);
  float* aim = reinterpret_cast<float*>(tgt + 0xa4U);
  CL_Camera_GetLockOnAimPos(aim, tgt);
  if (std::fabsf(rd_f32(proj, 0x1284U) - rd_f32(tgt, 0xa8U)) > 20.0f) {
    float diff[4];
    CL_Vec4_Sub(diff, aim, reinterpret_cast<const float*>(proj + 0x1280U));
    CL_Vec3_NormalizeScaleCopyW(diff, diff, 20.0f);
    CL_Vec4_Add(aim, diff, reinterpret_cast<const float*>(proj + 0x1280U));
  }
  return std::atan2f(-rd_f32(proj, 0x1270U), -rd_f32(proj, 0x1278U));
}

// 0x004a9820 (STATIC_HELPER callback)
static void CL_CDECL cl_proj_004a9820(void* actor_obj) {
  uint8_t* act = static_cast<uint8_t*>(actor_obj);
  switch (act[0x1d8U]) {
    case 0U:
      if (sub_004aa040(act) == 0) {
        sub_004a9890(act);
      }
      break;
    case 1U:
      sub_004a9890(act);
      break;
    case 2U:
      wr_u16(act, 0x12bcU, 0U);
      CL_Stage_UnbindActorSlot(act);
      act[0x1d8U] = 3U;
      break;
    case 3U:
      CL_ActorList_DestroyAndFree(act);
      break;
    default:
      break;
  }
}

// 0x004aa0f0 (STATIC_HELPER callback)
static void CL_CDECL cl_proj_004aa0f0(void* actor_obj) {
  uint8_t* act = static_cast<uint8_t*>(actor_obj);
  switch (act[0x1d8U]) {
    case 0U:
      if (sub_004aa040(act) == 0) {
        sub_004a9ec0(act);
      }
      break;
    case 1U:
      sub_004a9ec0(act);
      break;
    default:
      break;
  }
}

// 0x004a94b0 (STATIC_HELPER)
static void CL_CDECL helper_004a94b0(void* actor, float scale) {
  static const float kAngles[8] = {
    0.0f, 0.785398185f, 1.57079637f, 2.35619450f,
    3.14159274f, -2.35619450f, -1.57079637f, -0.785398185f
  };
  static const float kHitData005d5460[8] = {
    0.0f, 8.0f, 15.0f, 0.0f, 5.0f, 18.0f, 20.0f, 1.0f
  };
  uint8_t* act = static_cast<uint8_t*>(actor);
  float base_pos[4] = {
    rd_f32(act, 0x750U), rd_f32(act, 0x754U), rd_f32(act, 0x758U), 1.0f
  };
  helper_00492e80(act);

  for (int32_t i = 0; i < 8; ++i) {
    uint8_t* proj = static_cast<uint8_t*>(
        CL_Actor_AllocProjectile(rd_u32(act, 0U), act[0x20], 0x10ec, 0, 0x49U));
    if (proj == nullptr) {
      continue;
    }
    uint8_t* ebx = proj + 0x1f4U;
    wr_u32(proj, 0x1c4U, cl_ptr32_encode(reinterpret_cast<const void*>(cl_proj_004a9820)));
    wr_u32(proj, 0x1e8U, cl_ptr32_encode(reinterpret_cast<const void*>(cl_proj_004aa0f0)));
    wr_u32(proj, 0x1c8U, 0U);
    wr_u32(proj, 0x1e4U, cl_ptr32_encode(reinterpret_cast<const void*>(cl_proj_004a9790)));

    wr_u32(ebx, 0x64U, 0x010000c9U);
    std::memcpy(ebx + 0x40U, kHitData005d5460, 8U * 4U);
    wr_u32(ebx, 0x60U, cl_ptr32_encode(ebx + 0x40U));

    CL_Actor_ResetCombatFlags(proj, act[0x20]);
    CL_Hitbox_EnableAtkSlot(proj, reinterpret_cast<const uint32_t*>(ebx + 0x60U), 0, 0);

    const float* ppos = reinterpret_cast<const float*>(menu_slot_u8(0x00ada678U));
    CL_Vec4_Sub(reinterpret_cast<float*>(ebx + 0x107cU), ppos, base_pos);

    float dir_ang = rd_f32(act, 0x744U) + kAngles[i];
    CL_WrapAnglePi(&dir_ang);
    float dir_vec[4] = { -std::sinf(dir_ang), 0.0f, -std::cosf(dir_ang), 0.0f };
    CL_Vec4_Scale(reinterpret_cast<float*>(ebx + 0x107cU), dir_vec, scale);
    float offset_vec[4];
    CL_Vec4_Scale(offset_vec, dir_vec, 20.0f);
    CL_Vec4_Add(reinterpret_cast<float*>(ebx + 0x108cU), base_pos, offset_vec);
    wr_f32(ebx, 0x1098U, 1.0f);

    float ang2 = dir_ang + 0.174532920f;
    CL_WrapAnglePi(&ang2);
    float vec2[4] = { -std::sinf(ang2), 0.0f, -std::cosf(ang2), 0.0f };
    CL_Vec4_Scale(reinterpret_cast<float*>(ebx + 0x106cU), vec2, 0.049999997f);

    std::memcpy(ebx + 0x10acU, base_pos, 16U);
    std::memcpy(ebx + 0x109cU, base_pos, 16U);

    float floor_out[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
    CL_Stage_EvalFloor(floor_out, reinterpret_cast<const float*>(ebx + 0x108cU));
    wr_f32(ebx, 0x1090U, floor_out[3]);
    wr_f32(ebx, 0x10b0U, floor_out[3]);
    wr_f32(ebx, 0x10bcU, 0.785398185f);
    uint16_t lo16 = 0U;
    std::memcpy(&lo16, &dir_ang, 2U);
    wr_u16(ebx, 0x10eaU, lo16);
    wr_u16(ebx, 0x10c8U, 0U);
    CL_Mat4_Identity(reinterpret_cast<float*>(ebx));
  }
}

// 0x004cdad0 (STATIC_HELPER callback)
static float CL_CDECL cl_proj_004cdad0(void* task, void* target_obj) {
  const uint8_t* proj = static_cast<const uint8_t*>(task);
  const uint8_t* tgt = static_cast<const uint8_t*>(target_obj);
  float diff[4];
  CL_Vec3_Sub(diff, reinterpret_cast<const float*>(tgt + 0x750U), reinterpret_cast<const float*>(proj + 0x624U));
  diff[1] = 0.0f;
  diff[3] = rd_f32(tgt, 0x75cU);
  CL_Vec3_NormalizeVec4(diff, diff);
  const float* axis = reinterpret_cast<const float*>(proj + 0x614U);
  const float dot = CL_Vec3_Dot(diff, axis);
  const float sign_val = (dot < 0.0f) ? -1.0f : 1.0f;
  float scaled[4];
  CL_Vec3_Scale(scaled, axis, sign_val);
  return std::atan2f(-scaled[0], -scaled[2]);
}

// 0x004cd970 (STATIC_HELPER)
static uint32_t CL_CDECL helper_004cd970(
    const uint32_t* owner, const float* pos_a, const float* dir_b,
    int32_t param4, float param5, int32_t kind) {
  static const uint32_t kHit005962a8[2][2] = {
    { 0x00000000U, 0x100000b6U },
    { 0x00000000U, 0x100000b7U },
  };
  const uint8_t grp = reinterpret_cast<const uint8_t*>(owner)[0x20];
  uint8_t* proj = static_cast<uint8_t*>(
      CL_Actor_AllocProjectile(owner[0], grp, 0x8e50, 0, 0U));
  if (proj == nullptr) {
    return 0U;
  }
  uint8_t* esi = proj + 0x1f4U;
  wr_u32(proj, 0x1c4U, cl_ptr32_encode(reinterpret_cast<const void*>(CL_BeamCharge_StepB)));
  wr_u32(proj, 0x1e8U, cl_ptr32_encode(reinterpret_cast<const void*>(CL_BeamCharge_StepA)));
  proj[0x1d8] = 0U;
  wr_u32(proj, 0x1e4U, cl_ptr32_encode(reinterpret_cast<const void*>(cl_proj_004cdad0)));

  for (size_t i = 0; i < 16U; ++i) {
    CL_Mat4_Identity(reinterpret_cast<float*>(esi + i * 0x40U));
    CL_Actor_ResetOrbBuf(reinterpret_cast<uint32_t*>(esi + 0x8c48U + i * 0x20U));
  }
  const size_t ki = static_cast<size_t>(kind & 1);
  uint8_t* ebp = esi + 0x8e48U;
  wr_u32(ebp, 0U, kHit005962a8[ki][0]);
  wr_u32(ebp, 4U, kHit005962a8[ki][1]);
  wr_u32(ebp, 0U, cl_ptr32_encode(esi + 0x8c48U));

  CL_Actor_ResetCombatFlags(proj, grp);
  CL_Hitbox_EnableAtkSlot(proj, reinterpret_cast<const uint32_t*>(ebp), 1, 0);

  wr_u32(esi, 0x440U, owner[0]);
  wr_u32(esi, 0x444U, 0U);
  wr_u32(esi, 0x44cU, 0U);
  wr_u32(esi, 0x450U, 0U);
  wr_u32(esi, 0x454U, static_cast<uint32_t>(param4));
  wr_u32(esi, 0x458U, 0x78U);
  wr_f32(esi, 0x47cU, param5);
  wr_f32(esi, 0x480U, 10.0f * 0.100000001f);
  wr_f32(esi, 0x484U, 10.0f * 0.5f);
  CL_Vec4_Copy(esi + 0x45cU, pos_a);
  CL_Vec4_Copy(esi + 0x46cU, dir_b);
  return 1U;
}

// 0x0043bfe0 (STATIC_HELPER)
static void CL_CDECL helper_0043bfe0(void* actor) {
  uint8_t* base = CL_GLOBAL_PTR(uint8_t, g_Unk0067f268, 0x0067f268);
  for (int32_t i = 0; i < 64; ++i) {
    uint8_t* ent = base + static_cast<size_t>(i) * 0x24U;
    const int16_t st = rd_i16(ent, 0x14U);
    switch (st) {
      case 0:
        wr_i16(ent, 0x16U, rd_i16(ent, 0x18U));
        wr_i16(ent, 0x14U, 1);
        // fallthrough
      case 1: {
        const int16_t t = static_cast<int16_t>(rd_i16(ent, 0x16U) - 1);
        wr_i16(ent, 0x16U, t);
        if (t <= 0) {
          wr_i16(ent, 0x14U, 2);
        }
        break;
      }
      case 2: {
        wr_i16(ent, 0x16U, rd_i16(ent, 0x1aU));
        wr_i16(ent, 0x14U, 3);
        float diff[4];
        CL_Vec4_Sub(diff, reinterpret_cast<const float*>(ent), kCenter5918b8);
        diff[1] = 0.0f;
        if (CL_Vec3_Length(diff) <= 105.0f) {
          CL_Sound_PlayActorBoneSe(0x71b00U, actor, 0, 1U);
          const uint32_t half_dur = static_cast<uint32_t>(
              static_cast<int32_t>(static_cast<float>(rd_i16(ent, 0x16U)) * 0.5f));
          CL_FxTask_SpawnRedRing(
              reinterpret_cast<const uint32_t*>(actor),
              reinterpret_cast<const float*>(ent),
              rd_f32(ent, 0x10U), half_dur, half_dur);
        }
        // fallthrough
      }
      case 3: {
        const int16_t t = static_cast<int16_t>(rd_i16(ent, 0x16U) - 1);
        wr_i16(ent, 0x16U, t);
        if (t <= 0) {
          wr_i16(ent, 0x14U, 4);
        }
        break;
      }
      case 4:
        wr_i16(ent, 0x16U, rd_i16(ent, 0x1cU));
        wr_i16(ent, 0x14U, 5);
        // fallthrough
      case 5: {
        const int16_t t = static_cast<int16_t>(rd_i16(ent, 0x16U) - 1);
        wr_i16(ent, 0x16U, t);
        if (t <= 0) {
          wr_i16(ent, 0x14U, 6);
        }
        break;
      }
      case 6: {
        wr_i16(ent, 0x16U, rd_i16(ent, 0x1eU));
        wr_i16(ent, 0x14U, 7);
        float diff[4];
        CL_Vec4_Sub(diff, reinterpret_cast<const float*>(ent), kCenter5918b8);
        diff[1] = 0.0f;
        if (CL_Vec3_Length(diff) <= 105.0f) {
          CL_Proj_SpawnPillarBeam(
              reinterpret_cast<const uint32_t*>(actor),
              reinterpret_cast<const float*>(ent),
              rd_f32(ent, 0x10U),
              static_cast<uint32_t>(static_cast<int32_t>(rd_i16(ent, 0x1eU))),
              static_cast<uint32_t>(static_cast<int32_t>(rd_i16(ent, 0x20U))),
              static_cast<uint32_t>(static_cast<int32_t>(rd_i16(ent, 0x22U))));
        }
        // fallthrough
      }
      case 7: {
        const int16_t t = static_cast<int16_t>(rd_i16(ent, 0x16U) - 1);
        wr_i16(ent, 0x16U, t);
        if (t <= 0) {
          if (i == 0) {
            CL_Sound_PlayActorBoneSe(0x71c00U, nullptr, 0, 1U);
            CL_Sound_PlayActorBoneSe(0x71d00U, nullptr, 0, 1U);
          }
          helper_00488290(0x0a, 0x79, 2.0f);
          CL_Cam_AddRandomJitter(6.0f);
          wr_i16(ent, 0x14U, 8);
        }
        break;
      }
      case 8:
        wr_i16(ent, 0x16U, 0);
        wr_i16(ent, 0x14U, 9);
        break;
      default:
        break;
    }
  }
}

static inline float wrap_angle_pm_pi(float a) {
  if (a > kPi) {
    return a - kTwoPi;
  }
  if (a < -kPi) {
    return a + kTwoPi;
  }
  return a;
}

static inline void compute_jittered_arena_spawn_pos(float pos[4], const float* ppos) {
  pos[0] = kCenter5c2014[0] + (CL_Fx_RandScale(60.0f) - 30.0f);
  pos[1] = kCenter5c2014[1];
  pos[2] = kCenter5c2014[2] + (CL_Fx_RandScale(60.0f) - 30.0f);
  pos[3] = kCenter5c2014[3];
  if (CL_Vec3_Dist3D(pos, ppos) < 20.0f) {
    CL_Vec4_Sub(pos, kCenter5c2014, ppos);
    CL_Vec3_NormalizeScaleCopyW(pos, pos, 20.0f);
    CL_Vec4_Add(pos, pos, ppos);
  }
}

static inline void add_boss_cam_shake_type_a(const uint8_t* act) {
  const float* pos4 = reinterpret_cast<const float*>(act + 0x750U);
  if (rd_u16(act, 0x1ceU) == 0x14U) {
    CL_Camera_AddShake(0, pos4, 20.0f, 0.0799999982f, 1.20000005f, 0x2d, 400.0f);
  } else {
    CL_Camera_AddShake(3, pos4, 30.0f, 0.119999997f, 0.800000012f, 0x28, 150.0f);
  }
}

static int32_t CL_CDECL step_00442be0(void* actor) {
  (void)actor;
  return 1;
}

} // namespace

// --- 36 Exported Boss / E013 Handlers --------------------------------------

// 0x00437960
extern "C" void CL_CDECL CL_Enemy_VA_00437960(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  uint8_t ent16[16] = {};
  wr_u16(ent16, 6U, 0x72U);

  switch (act[0x1da]) {
    case 0U:
      act[0x1eb0] = 0U;
      CL_Cpc_SetMotionClip(act, 0x224U);
      act[0x1da] = 1U;
      wr_u16(act, 0x1e94U, 0U);
      wr_u16(act, 0x1e96U, 8U);
      // fallthrough
    case 1U: {
      const uint16_t frm = static_cast<uint16_t>(rd_u16(act, 0x1e94U) + 1U);
      wr_u16(act, 0x1e94U, frm);
      if ((frm & 0xfU) == 0U && frm > 0x50U) {
        const uint16_t rem = rd_u16(act, 0x1e96U);
        if (rem != 0U) {
          wr_u16(act, 0x1e96U, static_cast<uint16_t>(rem - 1U));
          float pos[4];
          const float* ppos = reinterpret_cast<const float*>(menu_slot_u8(0x00ada678U));
          compute_jittered_arena_spawn_pos(pos, ppos);
          wr_i16(ent16, 0U, static_cast<int16_t>(static_cast<int32_t>(pos[0])));
          wr_i16(ent16, 2U, static_cast<int16_t>(static_cast<int32_t>(kCenter5c2014[1])));
          wr_i16(ent16, 4U, static_cast<int16_t>(static_cast<int32_t>(pos[2])));
          ent16[0x0a] = 1U;
          ent16[0x0e] = 0x81U;
          const int16_t slot16 = static_cast<int16_t>(CL_Unk00437be0(act));
          if (slot16 < 0) {
            wr_u16(act, 0x1e96U, 0U);
            return;
          }
          const uint32_t spawner_h = (slot16 < 8) ? rd_u32(act, 0x1e88U) : rd_u32(act, 0x1e8cU);
          void* spawner = cl_ptr32_decode(spawner_h);
          uint8_t* spawned = static_cast<uint8_t*>(CL_Enemy_Spawn(spawner, 1, ent16));
          if (spawned != nullptr) {
            wr_u32(act, 0x1ed4U + static_cast<size_t>(static_cast<int32_t>(slot16)) * 4U,
                   rd_u32(spawned, 0U));
            spawned[0x1d6] = 2U;
            spawned[0x1d0] = 1U;
            float* sp_pos = reinterpret_cast<float*>(spawned + 0x750U);
            CL_Fx_SpawnE047Portal(sp_pos, act);
            CL_Sound_PlayActorCatSe(0x22U, 6, sp_pos, spawned);
          }
        }
      }
      if (rd_u16(act, 0x1e96U) == 0U && rd_u16(act, 0x6a8U) == 0U) {
        CL_Cpc_SetMotionClip(act, 0x228U);
        act[0x1da] = 2U;
        wr_u16(act, 0x1e94U, 0U);
      }
      return;
    }
    case 2U:
      if (act[0x716] != 0U) {
        act[0x1ea4] = 1U;
        CL_Actor_SetState(act, 4U);
      }
      return;
    default:
      return;
  }
}

// 0x00437c00
extern "C" void CL_CDECL CL_Enemy_VA_00437c00(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  uint8_t ent16[16] = {};
  wr_u16(ent16, 6U, 0x0dU);

  switch (act[0x1da]) {
    case 0U:
      act[0x1eb0] = 0U;
      CL_Cpc_SetMotionClip(act, 0x230U);
      act[0x1da] = 1U;
      wr_u16(act, 0x1e94U, 0U);
      // fallthrough
    case 1U: {
      const uint16_t frm = static_cast<uint16_t>(rd_u16(act, 0x1e94U) + 1U);
      wr_u16(act, 0x1e94U, frm);
      if (frm == 0x28U || frm == 0x3cU || frm == 0x50U) {
        float pos[4];
        const float* ppos = reinterpret_cast<const float*>(menu_slot_u8(0x00ada678U));
        compute_jittered_arena_spawn_pos(pos, ppos);
        wr_i16(ent16, 0U, static_cast<int16_t>(static_cast<int32_t>(pos[0])));
        wr_i16(ent16, 2U, static_cast<int16_t>(static_cast<int32_t>(kCenter5c2014[1] - 7.0f)));
        wr_i16(ent16, 4U, static_cast<int16_t>(static_cast<int32_t>(pos[2])));
        void* spawner = cl_ptr32_decode(rd_u32(act, 0x288U));
        uint8_t* spawned = static_cast<uint8_t*>(CL_Enemy_Spawn(spawner, 1, ent16));
        if (spawned != nullptr) {
          spawned[0x1d6] = 2U;
          spawned[0x1d0] = 1U;
          spawned[0x1df9] = 6U;
          CL_Actor_SetState(spawned, 0x10U);
        }
      }
      if (rd_u16(act, 0x1e94U) > 0xf0U) {
        act[0x1da] = 2U;
        wr_u16(act, 0x1e94U, 0U);
      }
      return;
    }
    case 2U: {
      const uint16_t frm = static_cast<uint16_t>(rd_u16(act, 0x1e94U) + 1U);
      wr_u16(act, 0x1e94U, frm);
      if (frm == 0x28U || frm == 0x3cU || frm == 0x50U) {
        float pos[4];
        const float* ppos = reinterpret_cast<const float*>(menu_slot_u8(0x00ada678U));
        compute_jittered_arena_spawn_pos(pos, ppos);
        wr_i16(ent16, 0U, static_cast<int16_t>(static_cast<int32_t>(pos[0])));
        wr_i16(ent16, 2U, static_cast<int16_t>(static_cast<int32_t>(kCenter5c2014[1] - 5.0f)));
        wr_i16(ent16, 4U, static_cast<int16_t>(static_cast<int32_t>(pos[2])));
        void* spawner = cl_ptr32_decode(rd_u32(act, 0x288U));
        uint8_t* spawned = static_cast<uint8_t*>(CL_Enemy_Spawn(spawner, 1, ent16));
        if (spawned != nullptr) {
          spawned[0x1d6] = 2U;
          spawned[0x1d0] = 1U;
          spawned[0x1df9] = 6U;
          CL_Actor_SetState(spawned, 0x10U);
        }
      }
      if (rd_u16(act, 0x1e94U) > 0xf0U && rd_u16(act, 0x6a8U) == 0U) {
        CL_Cpc_SetMotionClip(act, 0x234U);
        act[0x1da] = 3U;
        wr_u16(act, 0x1e94U, 0U);
      }
      return;
    }
    case 3U:
      if (act[0x716] != 0U) {
        act[0x1ea4] = 1U;
        CL_Actor_SetState(act, 4U);
      }
      return;
    default:
      return;
  }
}

// 0x00438160
extern "C" void CL_CDECL CL_Enemy_VA_00438160(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  float diff[4];
  CL_Vec4_Sub(diff, reinterpret_cast<const float*>(menu_slot_u8(0x00ada678U)),
              reinterpret_cast<const float*>(act + 0x750U));
  wr_f32(act, 0x278U, std::atan2(-diff[0], -diff[2]));

  switch (act[0x1da]) {
    case 0U:
      act[0x1eb0] = 1U;
      if (helper_00438330(act, reinterpret_cast<const float*>(unk67da20_u8(0x0067e798U))) != 0U) {
        act[0x1da] = 2U;
      }
      return;
    case 1U:
      return;
    case 2U:
      act[0x1eb0] = 0U;
      CL_Cpc_SetMotionClip(act, 0x212U);
      act[0x1da] = 3U;
      wr_u16(act, 0x1e96U, 1U);
      // fallthrough
    case 3U:
      wr_f32(act, 0x744U,
             CL_Angle_StepTowards(rd_f32(act, 0x278U), rd_f32(act, 0x744U), 0.0698131695f));
      if (act[0x716] != 0U) {
        wr_u16(act, 0x1e96U, static_cast<uint16_t>(rd_u16(act, 0x1e96U) - 1U));
      }
      if (rd_u16(act, 0x1e96U) == 1U) {
        CL_Cam_AddRandomJitter(0.200000003f);
      }
      if (rd_u16(act, 0x1e96U) == 0U) {
        CL_Cpc_SetMotionClip(act, 0x216U);
        act[0x1da] = 4U;
      }
      return;
    case 4U: {
      const float amp = static_cast<float>(rd_i16(act, 0x6a8U)) * 0.699999988f * 0.0250000004f +
                        0.200000003f;
      CL_Cam_AddRandomJitter(amp);
      if (rd_u16(act, 0x6a8U) == 0x28U) {
        helper_004a94b0(act, 0.899999976f);
        helper_004883c0();
        CL_Camera_AddShake(0, reinterpret_cast<const float*>(act), 20.0f,
                           0.0799999982f, 1.20000005f, 0x2d, 400.0f);
        act[0x1da] = 5U;
      }
      return;
    }
    case 5U:
      if (act[0x716] != 0U) {
        act[0x1ea4] = 1U;
        CL_Actor_SetState(act, 4U);
      }
      return;
    default:
      return;
  }
}

// 0x004385c0
extern "C" void CL_CDECL CL_Enemy_VA_004385c0(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  const float* ppos = reinterpret_cast<const float*>(menu_slot_u8(0x00ada678U));
  float* pos = reinterpret_cast<float*>(act + 0x750U);
  float diff[4];
  CL_Vec4_Sub(diff, ppos, pos);
  wr_f32(act, 0x278U, std::atan2(-diff[0], -diff[2]));
  const float target_y = static_cast<float>(
      static_cast<double>(CL_FloatMin(kCenter5c2014[1], rd_f32(act, 0x240U))) - 4.999999888241291);

  switch (act[0x1da]) {
    case 0U: {
      const float dist = CL_Vec3_Dist3D(pos, ppos);
      if (dist > 40.0f) {
        helper_00438330(act, ppos);
      }
      const float dy = target_y - pos[1];
      if (std::fabs(dy) > 7.0f) {
        pos[1] += CL_ClampFloatRange(0.049999997f, 0.099999994f, dy * 0.100000001f);
        break;
      }
      if (dist < 50.0f) {
        act[0x1da] = 1U;
      }
      break;
    }
    case 1U:
      act[0x1eb0] = 0U;
      CL_Cpc_SetMotionClip(act, 0x24eU);
      act[0x1da] = 2U;
      wr_i16(act, 0x1e0U, 0x10);
      wr_f32(act, 0x744U, rd_f32(act, 0x278U));
      // fallthrough
    case 2U: {
      const int16_t t = rd_i16(act, 0x1e0U);
      wr_i16(act, 0x1e0U, static_cast<int16_t>(t - 1));
      if (t <= 0) {
        CL_Unk00437f90(act, 0x250U);
        act[0x1da] = 3U;
        wr_i16(act, 0x1e0U, 0x1a);
      }
      break;
    }
    case 3U: {
      const int16_t t = rd_i16(act, 0x1e0U);
      wr_i16(act, 0x1e0U, static_cast<int16_t>(t - 1));
      if (t <= 0) {
        CL_Unk00437f90(act, 0x252U);
        act[0x1da] = 4U;
        wr_i16(act, 0x1e0U, 0x20);
        wr_f32(act, 0x744U, rd_f32(act, 0x278U));
      }
      break;
    }
    case 4U: {
      const int16_t t = rd_i16(act, 0x1e0U);
      wr_i16(act, 0x1e0U, static_cast<int16_t>(t - 1));
      if (t <= 0) {
        CL_Unk00437f90(act, 0x254U);
        act[0x1da] = 5U;
        wr_f32(act, 0x744U, rd_f32(act, 0x278U));
      }
      break;
    }
    case 5U:
      if (act[0x716] != 0U) {
        act[0x1ea4] = 1U;
        CL_Actor_SetState(act, 4U);
      }
      break;
    default:
      break;
  }

  pos[1] += CL_FloatMin(0.399999976f, (target_y - pos[1]) * 0.200000003f);
}

// 0x00438830
extern "C" void CL_CDECL CL_Enemy_VA_00438830(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  if (menu_slot_u8(0x00ad9b40U)[0] == 0x25U) {
    s_Unk005c2068[0][1] = -1.0f;
    s_Unk005c2068[1][1] = -1.0f;
    s_Unk005c2068[2][1] = -1.0f;
    s_Unk005c2068[3][1] = -1.0f;
  }

  switch (act[0x1da]) {
    case 0U: {
      float best_dist = 500000.0f;
      int32_t best_idx = 0;
      const float* pos = reinterpret_cast<const float*>(act + 0x750U);
      for (int32_t i = 0; i < 4; ++i) {
        const float d = CL_Vec3_Dist3D(pos, s_Unk005c2068[i]);
        if (d < best_dist) {
          best_dist = d;
          best_idx = i;
        }
      }
      std::memcpy(act + 0x254U, s_Unk005c2068[best_idx], 16U);
      wr_f32(act, 0x1e9cU, kCornerYaw5c20a8[best_idx]);
      wr_u32(unk67da20_u8(0x0067e78cU), 0U, 0U);
      wr_f32(unk67da20_u8(0x0067e7ccU), 0U, 40.0f);
      wr_f32(unk67da20_u8(0x0067e7d0U), 0U, 4.0f);
      wr_f32(unk67da20_u8(0x0067e7a8U), 0U, kCornerYaw5c20a8[best_idx]);
      act[0x1da] = 1U;
      wr_u16(act, 0x1e94U, 0U);
      // fallthrough
    }
    case 1U:
      if (helper_00438330(act, reinterpret_cast<const float*>(act + 0x254U)) != 0U) {
        act[0x1da] = 2U;
      }
      return;
    case 2U:
      if (CL_Actor_TurnTowardPosClamped(act, kCenter5c2014) != 0U) {
        CL_Cpc_SetMotionClip(act, 0x218U);
        act[0x1da] = 3U;
      }
      return;
    case 3U:
      if (rd_u16(act, 0x6a4U) == 0x21aU) {
        float src_pos[4] = { 0.0f, 0.0f, -13.0f, 1.0f };
        float dir_vec[4];
        CL_Vec4_FromNegYawXZ(dir_vec, rd_f32(act, 0x744U));
        const uint8_t* bone = cl_ptr32_decode<const uint8_t>(rd_u32(act, 0x348U));
        if (bone != nullptr) {
          CL_Fx_Vec3TransformCoordMat(src_pos, reinterpret_cast<const float*>(bone + 0xc0U), src_pos);
        }
        src_pos[1] += 5.0f;
        helper_004cd970(reinterpret_cast<const uint32_t*>(act), src_pos, dir_vec, 10, 340.0f, 0);
        act[0x1da] = 4U;
        wr_f32(unk67da20_u8(0x0067e7d0U), 0U, rd_f32(unk67da20_u8(0x0067e7d0U), 0U) - 1.0f);
        wr_f32(unk67da20_u8(0x0067e794U), 0U, 30.0f);
      }
      return;
    case 4U: {
      const float t = rd_f32(unk67da20_u8(0x0067e794U), 0U) - 1.0f;
      wr_f32(unk67da20_u8(0x0067e794U), 0U, t);
      if (t <= 0.0f) {
        if (rd_f32(unk67da20_u8(0x0067e7d0U), 0U) == 0.0f) {
          act[0x1ea4] = 1U;
          CL_Actor_SetState(act, 4U);
          return;
        }
        wr_f32(unk67da20_u8(0x0067e7ccU), 0U, 60.0f);
        act[0x1da] = 5U;
      }
      return;
    }
    case 5U: {
      const float t = rd_f32(unk67da20_u8(0x0067e7ccU), 0U) - 1.0f;
      wr_f32(unk67da20_u8(0x0067e7ccU), 0U, t);
      if (t <= 0.0f) {
        act[0x1da] = 3U;
        return;
      }
      const float ang = rd_f32(unk67da20_u8(0x0067e7a8U), 0U) + 0.0261799395f;
      wr_f32(unk67da20_u8(0x0067e7a8U), 0U, ang);
      wr_f32(act, 0x750U, std::sinf(ang) * 197.0f + kCenter5c2014[0]);
      wr_f32(act, 0x758U, std::cosf(ang) * 197.0f + kCenter5c2014[2]);
      CL_Actor_TurnTowardPosClamped(act, kCenter5c2014);
      return;
    }
    default:
      act[0x1ea4] = 1U;
      CL_Actor_SetState(act, 4U);
      return;
  }
}

// 0x00438de0 (STATIC_HELPER)
static void CL_CDECL helper_00438de0(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  uint8_t* tgt = static_cast<uint8_t*>(CL_Handle_Resolve(rd_u32(act, 0x284U)));
  if (tgt != nullptr) {
    float delta[4];
    CL_Vec4_Sub(delta, reinterpret_cast<const float*>(tgt + 0x750U),
                reinterpret_cast<const float*>(act + 0x750U));
    wr_f32(act, 0x278U, std::atan2f(-delta[0], -delta[2]));
  }
  wr_f32(act, 0x744U,
         CL_Angle_StepTowards(rd_f32(act, 0x278U), rd_f32(act, 0x744U), u32_to_f32(0x3d8efa35U)));

  float move_d[4];
  CL_Vec4_Sub(move_d, reinterpret_cast<const float*>(act + 0x254U),
              reinterpret_cast<const float*>(act + 0x750U));
  const float len = CL_Vec3_LengthProxy(move_d);
  if (len < 0.100000001f) {
    std::memset(act + 0x204U, 0, 16U);
  }
  float* vel = reinterpret_cast<float*>(act + 0x1f4U);
  if (len > 10.0f) {
    float* acc = reinterpret_cast<float*>(act + 0x204U);
    CL_Vec3_NormalizeScaleCopyW(acc, move_d, 0.100000001f);
    CL_Vec4_Add(vel, vel, acc);
  }
  CL_Vec3_ClampLen(vel, vel, 2.5f);
  float* pos = reinterpret_cast<float*>(act + 0x750U);
  CL_Vec4_Add(pos, pos, vel);
  CL_Vec4_Scale(vel, vel, u32_to_f32(0x3f733333U));
}

// 0x00438f10 (STATIC_HELPER)
static void CL_CDECL helper_00438f10(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  uint8_t* tgt = static_cast<uint8_t*>(CL_Handle_Resolve(rd_u32(act, 0x284U)));
  float* tgt_pos = reinterpret_cast<float*>(act + 0x254U);
  if (tgt != nullptr) {
    std::memcpy(tgt_pos, tgt + 0x750U, 16U);
    tgt_pos[3] = 1.0f;
  }

  float* self_pos = reinterpret_cast<float*>(act + 0x750U);
  float delta[4];
  CL_Vec4_Sub(delta, tgt_pos, self_pos);
  const float desired_yaw = std::atan2f(-delta[0], -delta[2]);
  delta[1] = 0.0f;
  delta[3] = 0.0f;
  wr_f32(act, 0x278U, desired_yaw);
  wr_f32(act, 0x744U,
         CL_Angle_StepTowards(desired_yaw, rd_f32(act, 0x744U), u32_to_f32(0x3d8efa35U)));

  const float dist = CL_Vec3_Dist(tgt_pos, self_pos);
  if (dist < 25.0f) {
    static const uint8_t kCloseStates[8] = {
      0x0cU, 0x0dU, 0x0bU, 0x0dU, 0x0bU, 0x0eU, 0x0cU, 0x0eU
    };
    float wrap_d = desired_yaw - rd_f32(act, 0x744U);
    CL_WrapAnglePi(&wrap_d);
    const int32_t q = static_cast<int32_t>((wrap_d + kPi) * u32_to_f32(0x3f22f983U));
    const int32_t q_idx = (q - 2) & 3;
    const int32_t idx = CL_Fx_RandMod(1) + q_idx * 2;
    act[0x1df9U] = kCloseStates[idx];
    CL_Actor_SetState(act, 0x10U);
    return;
  }

  if (CL_Enemy_TryScreenBoundsAttack00439380(act) != 0U) {
    return;
  }

  float* acc = reinterpret_cast<float*>(act + 0x204U);
  std::memset(acc, 0, 16U);
  float clamp_limit = 0.200000003f;
  if (dist < 35.0f) {
    CL_Vec3_ClampLen(acc, delta, u32_to_f32(0x3d75c290U));
    CL_Vec4_Scale(acc, acc, -1.0f);
    clamp_limit = u32_to_f32(0x3f8ccccdU);
  } else if (dist > 45.0f) {
    if (dist > 60.0f && rd_f32(act, 0x744U) == desired_yaw) {
      act[0x1df9U] = 0x0bU;
      CL_Actor_SetState(act, 0x10U);
      return;
    }
    CL_Vec3_ClampLen(acc, delta, 0.100000001f);
    const float excess = dist - 45.0f;
    clamp_limit = (excess < 1.0f) ? (excess + 0.100000001f) : 1.0f;
  } else {
    if ((rd_u16(act, 0x1deU) & 0x7fffU) == 0U) {
      wr_u16(act, 0x1deU, 0U);
    }
    float ang = desired_yaw;
    if ((act[0x1dfU] & 0x80U) != 0U) {
      ang += u32_to_f32(0x3d0efa35U);
    } else {
      ang -= u32_to_f32(0x3d0efa35U);
    }
    float orbit[4] = { std::sinf(ang), 0.0f, std::cosf(-ang), 0.0f };
    CL_Vec4_Scale(orbit, orbit, dist);
    CL_Vec4_Add(orbit, orbit, tgt_pos);
    orbit[1] = CL_Stage_EvalHeightByCenterDist(act, orbit);
    CL_Vec4_Sub(delta, orbit, self_pos);
    CL_Vec3_ClampLen(acc, delta, u32_to_f32(0x3ca3d70aU));
    clamp_limit = u32_to_f32(0x3e4cccccU);
  }

  wr_f32(act, 0x208U,
         CL_ClampFloatRange(u32_to_f32(0xbca3d70aU), u32_to_f32(0x3ca3d70aU),
                            rd_f32(act, 0x1ea0U) - rd_f32(act, 0x754U)));
  float* vel = reinterpret_cast<float*>(act + 0x1f4U);
  CL_Vec4_Add(vel, vel, acc);
  const float dy_lim = std::fabsf(rd_f32(act, 0x1ea0U) - rd_f32(act, 0x754U)) * 0.100000001f;
  float vy = CL_ClampFloatRange(-dy_lim, dy_lim, rd_f32(act, 0x1f8U));
  vy = CL_ClampFloatRange(u32_to_f32(0xbeccccccU), u32_to_f32(0x3eccccccU), vy);
  wr_f32(act, 0x1f8U, vy);
  CL_Vec3_ClampLen(vel, vel, clamp_limit);
  CL_Vec4_Add(self_pos, self_pos, vel);
  CL_Vec4_Scale(vel, vel, u32_to_f32(0x3f733333U));
  const uint16_t rem = rd_u16(act, 0x1deU) & 0x7fU;
  if (rem != 0U) {
    wr_u16(act, 0x1deU, static_cast<uint16_t>(rem - 1U));
  }
}

// 0x00438d20
extern "C" void CL_CDECL CL_Enemy_VA_00438d20(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  act[0x1eb0] = 1U;
  const uint8_t st = act[0x1d9];
  if (st <= 2U) {
    act[0x1ea6] = 0U;
    act[0x1ea7] = 0U;
    wr_u16(act, 0x1eaaU, 0U);
    act[0x1d9] = 3U;
  } else if (st != 3U) {
    return;
  }

  switch (act[0x1ea4]) {
    case 0U:
      CL_Unk00438da0(act);
      break;
    case 1U:
      helper_00438f10(act);
      break;
    case 2U:
      helper_00438de0(act);
      break;
    case 3U:
      CL_GameMode_DummyIdle();
      break;
    default:
      break;
  }
  CL_Boss_UpdateMoveAnim00438c20(act);
}

// 0x00439480
extern "C" void CL_CDECL CL_Enemy_VA_00439480(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  static const uint16_t kClips[4] = { 0x1aU, 0x1cU, 0x1eU, 0x20U };
  act[0x1df6] = 1U;
  if (act[0x1da] == 0U) {
    act[0x1da] = 1U;
    CL_Unk00437f90(act, kClips[act[0x1df9] & 3U]);
    wr_u16(act, 0x1eacU, 1U);
    wr_u16(act, 0x1eaeU, 0x78U);
    wr_u16(act, 0x1e08U, 0x1eU);
  }
  float vy = rd_f32(act, 0x1f8U) * 0.899999976f;
  wr_f32(act, 0x1f8U, vy);
  const float max_step = std::fabs(rd_f32(act, 0x1ea0U) - rd_f32(act, 0x754U)) * 0.100000001f;
  vy = CL_ClampFloatRange(-max_step, max_step, vy);
  vy = CL_ClampFloatRange(-0.399999976f, 0.399999976f, vy);
  wr_f32(act, 0x1f8U, vy);
  wr_f32(act, 0x754U, rd_f32(act, 0x754U) + vy);

  float diff[4];
  CL_Vec4_Sub(diff, reinterpret_cast<const float*>(act + 0x254U),
              reinterpret_cast<const float*>(act + 0x750U));
  const float target_yaw = std::atan2(-diff[0], -diff[2]);
  wr_f32(act, 0x278U, target_yaw);
  wr_f32(act, 0x744U, CL_Angle_StepTowards(target_yaw, rd_f32(act, 0x744U), 0.0698131695f));

  if (act[0x716] != 0U) {
    wr_u16(act, 0x1eaeU, 0U);
    act[0x1ea4] = 1U;
    CL_Actor_SetState(act, 4U);
    act[0x1d9] = 3U;
  }
}

// 0x00439600
extern "C" void CL_CDECL CL_Enemy_VA_00439600(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  act[0x1df6] = 1U;
  act[0x1eb0] = 2U;

  switch (act[0x1da]) {
    case 0U: {
      wr_u16(act, 0x1e08U, 0xffffU);
      CL_Cpc_SetMotionClip(act, 0x104U);
      float* vel = reinterpret_cast<float*>(act + 0x1f4U);
      CL_Vec4_FromNegYawXZ(vel, rd_f32(act, 0x1e50U));
      CL_Vec3_NormalizeScaleCopyW(vel, vel, 2.79999995f);
      float yaw = rd_f32(act, 0x1e50U) + kPi;
      CL_WrapAnglePi(&yaw);
      wr_f32(act, 0x744U, yaw);
      wr_u16(act, 0x1eacU, 2U);
      wr_u16(act, 0x1eaeU, 0x78U);
      act[0x1da] = 1U;
      // fallthrough
    }
    case 1U:
      if (act[0x716] != 0U) {
        CL_Cpc_SetMotionClip(act, 0x106U);
        act[0x1da] = 2U;
      }
      break;
    case 2U:
      if (act[0x716] != 0U) {
        wr_u16(act, 0x1e08U, 0U);
        CL_Cpc_SetMotionClip(act, 0x11cU);
        act[0x1da] = 3U;
      }
      break;
    case 3U:
      if (act[0x716] != 0U) {
        act[0x1da] = 4U;
        CL_Cpc_SetMotionClip(act, 0x11aU);
      }
      break;
    case 4U:
      act[0x1eb0] = 1U;
      if (act[0x716] != 0U) {
        act[0x1ea4] = 1U;
        CL_Actor_SetState(act, 4U);
        wr_u16(act, 0x1eaeU, 0U);
      }
      break;
    default:
      break;
  }

  const uint16_t t = rd_u16(act, 0x1e0U);
  float* vel = reinterpret_cast<float*>(act + 0x1f4U);
  if (t != 0U) {
    wr_u16(act, 0x1e0U, static_cast<uint16_t>(t - 1U));
  } else {
    CL_Vec4_Scale(vel, vel, 0.959999979f);
  }
  float* pos = reinterpret_cast<float*>(act + 0x750U);
  CL_Vec4_Add(pos, pos, vel);
}

// 0x004398c0
extern "C" void CL_CDECL CL_Enemy_VA_004398c0(void* actor) {
  static const uint32_t kSe5c20b8[3] = { 0x00070300U, 0x00070400U, 0x00070500U };
  uint8_t* act = static_cast<uint8_t*>(actor);
  act[0x1df6] = 1U;
  if (act[0x1da] == 0U) {
    float diff[4];
    CL_Vec4_Sub(diff, reinterpret_cast<const float*>(act + 0xa4U),
                reinterpret_cast<const float*>(act + 0x750U));
    const float d = CL_Vec3_Dot(diff, reinterpret_cast<const float*>(act + 0x7f0U));
    CL_Unk00437f90(act, (d < 0.0f) ? 0x100U : 0x102U);
    const uint32_t r = CL_Rand16() & 0xffffU;
    CL_Sound_PlayActorBoneSe(kSe5c20b8[r % 3U], act, 0, 1U);
    float* vel = reinterpret_cast<float*>(act + 0x1f4U);
    CL_Vec4_FromNegYawXZ(vel, rd_f32(act, 0x1e50U));
    CL_Vec3_NormalizeScaleCopyW(vel, vel, 0.199999988f);
    wr_u16(act, 0x1e08U, 2U);
    act[0x1da] = 1U;
  } else if (act[0x1da] == 1U) {
    float* vel = reinterpret_cast<float*>(act + 0x1f4U);
    float* pos = reinterpret_cast<float*>(act + 0x750U);
    CL_Vec4_Scale(vel, vel, 0.949999988f);
    CL_Vec4_Add(pos, pos, vel);
    if (act[0x716] != 0U) {
      act[0x1ea4] = 1U;
      CL_Actor_SetState(act, 4U);
    }
  }
}

// 0x004399e0
extern "C" void CL_CDECL CL_Enemy_VA_004399e0(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  wr_u16(act, 0x1eaeU, 0x7530U);
  act[0x1df6] = 1U;

  switch (act[0x1da]) {
    case 0U:
    case 3U:
      act[0x1da] = static_cast<uint8_t>(act[0x1da] + 1U);
      return;
    case 1U: {
      uint8_t* p0 = menu_slot_u8(0x00ad9f28U);
      CL_Squad_Recall(p0, 0U);
      menu_slot_u8(0x00ad2e91U)[0] = 0U;
      CL_Fx_CreateSoulCrest(p0);

      const uint8_t* sp0 = cl_ptr32_decode<const uint8_t>(rd_u32(act, 0x1e90U));
      if (sp0 != nullptr) {
        CL_WaveSpawner_SetGroupClearMode(sp0[0xaf], 1);
      }
      const uint8_t* sp1 = cl_ptr32_decode<const uint8_t>(rd_u32(act, 0x1e88U));
      if (sp1 != nullptr) {
        CL_WaveSpawner_SetGroupClearMode(sp1[0xaf], 1);
      }
      const uint8_t* sp2 = cl_ptr32_decode<const uint8_t>(rd_u32(act, 0x1e8cU));
      if (sp2 != nullptr) {
        CL_WaveSpawner_SetGroupClearMode(sp2[0xaf], 1);
      }
      CL_StageCutscene_Start(3U, 0, 0x20U);
      const float zero4[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
      CL_Player_SpawnAt(act, kCenter5c2014, zero4);

      const uint8_t mission = menu_slot_u8(0x00ad9b40U)[0];
      float p_pos[4];
      float p_rot[4];
      if (mission == 0x1eU) {
        p_pos[0] = -40.0f; p_pos[1] = -58.0f; p_pos[2] = 202.0f; p_pos[3] = 1.0f;
        p_rot[0] = 0.0f;   p_rot[1] = 0.0f;   p_rot[2] = 0.0f;   p_rot[3] = 0.0f;
      } else {
        p_pos[0] = 0.0f; p_pos[1] = 0.0f; p_pos[2] = 152.0f; p_pos[3] = 1.0f;
        p_rot[0] = 0.0f; p_rot[1] = kPi;  p_rot[2] = 0.0f;   p_rot[3] = 0.0f;
      }
      CL_Player_SpawnAt(p0, p_pos, p_rot);
      const uint32_t clip = (mission == 0x1eU) ? 0x236U : 0x238U;
      CL_Cpc_SetMotionClip(act, clip);
      act[0x1da] = static_cast<uint8_t>(act[0x1da] + 1U);
      return;
    }
    case 2U:
      if (act[0x716] != 0U) {
        act[0x1da] = static_cast<uint8_t>(act[0x1da] + 1U);
        CL_Enemy_FreeAndDrop(act);
      }
      return;
    default:
      return;
  }
}

// 0x00439bd0
extern "C" void CL_CDECL CL_Enemy_VA_00439bd0(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  wr_u16(act, 0x1e08U, 0xffffU);
  act[0x1df6] = 0U;
  wr_u16(act, 0x1eaeU, 0x7530U);
  CL_Actor_ResetMotionFields(menu_slot_u8(0x00ad2e58U));
}

// 0x0043a850
extern "C" void CL_CDECL CL_Enemy_VA_0043a850(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  wr_f32(act, 0x750U, 64.0f);
  wr_f32(act, 0x754U, 103.0f);
  wr_f32(act, 0x758U, 200.0f);
  wr_f32(act, 0x75cU, 1.0f);
  wr_f32(act, 0x1ea0U, 103.0f);
  wr_f32(act, 0x1e98U, 103.0f);
  wr_f32(act, 0x1e90U, 103.0f);
  wr_u16(act, 0x1e08U, 0U);
  if (menu_slot_u8(0x00ad6384U)[0] == 0U) {
    wr_f32(act, 0x750U, 64.0f);
    wr_f32(act, 0x754U, 80.0f);
    wr_f32(act, 0x758U, 190.0f);
    wr_f32(act, 0x75cU, 1.0f);
    CL_Actor_SetState(act, 0U);
  }
}

// 0x0043a8e0
extern "C" void CL_CDECL CL_Enemy_VA_0043a8e0(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  act[0x1df6] = 1U;
  wr_u32(act, 0x1ea4U, 0U);
}

// 0x0043a900
extern "C" void CL_CDECL CL_Enemy_VA_0043a900(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  uint8_t* osc = act + 0x1e88U;
  const uint32_t cnt = rd_u32(act, 0x1ea4U) + 1U;
  wr_u32(osc, 0x1cU, cnt);
  CL_Unk0043a940(act, osc);
  if ((osc[0x1c] & 1U) == 0U) {
    CL_Enemy_SpawnPortalWaveFrom1e88(act, 1);
  }
}

// 0x0043a9b0
extern "C" void CL_CDECL CL_Enemy_VA_0043a9b0(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  uint8_t* osc = act + 0x1e88U;
  act[0x1df6] = 1U;
  float* pos = reinterpret_cast<float*>(act + 0x750U);
  const uint32_t cnt = rd_u32(osc, 0x24U) + 1U;
  wr_u32(osc, 0x24U, cnt);
  CL_Fx_RandJitterPos(pos, pos, ((cnt & 4U) != 0U) ? 1.0f : -1.0f);
  CL_Unk0043a940(act, osc);
  float diff[4];
  CL_Vec4_SubProxy(diff, pos, reinterpret_cast<const float*>(menu_slot_u8(0x00ada678U)));
  diff[1] = 0.0f;
  if (CL_Vec3_LengthProxy(diff) > 10.0f) {
    float ang = CL_Vec3_Atan2XZ(diff);
    if (ang < -kPi) {
      ang = -kPi;
    } else if (ang > kPi) {
      ang = kPi;
    }
    wr_f32(act, 0x744U, ang);
  }
  CL_Enemy_SpawnPortalWaveFrom1e88(act, 1);
}

// 0x0043ab10
extern "C" void CL_CDECL CL_Enemy_VA_0043ab10(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  wr_f32(act, 0x740U, rd_f32(act, 0x740U) - 0.00174532924f);
  wr_u16(act, 0x1e08U, 0xffffU);
  wr_f32(act, 0x754U, rd_f32(act, 0x754U) + 0.5f);
}

// 0x0043ab50
extern "C" void CL_CDECL CL_Enemy_VA_0043ab50(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  wr_u16(act, 0x1e08U, 0xffffU);
  act[0x1df6] = 1U;
  CL_Actor_ResetMotionFields(menu_slot_u8(0x00ad2e58U));
  CL_Player_ZeroVel(act);

  const uint32_t clear_fn = cl_ptr32_encode(reinterpret_cast<const void*>(CL_WaveSpawner_ClearForceKill));
  uint8_t* sp0 = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x1e88U));
  if (sp0 != nullptr) {
    wr_u32(sp0, 0xa0U, clear_fn);
  }
  uint8_t* sp1 = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x1e8cU));
  if (sp1 != nullptr) {
    wr_u32(sp1, 0xa0U, clear_fn);
  }

  uint8_t* p0 = menu_slot_u8(0x00ad9f28U);
  CL_Squad_Recall(p0, 0U);
  menu_slot_u8(0x00ad2e91U)[0] = 0U;
  CL_Fx_CreateSoulCrest(p0);
  CL_Fx_SpawnAuraSmokeTask00490330(act, 0x140U);
  CL_Pad_SetVibration(0x118, 0x17c, 0x46, 0, 0);
  CL_Sound_PlayActorBoneSe(0x70200U, act, 0, 1U);
  CL_Sound_PlayActorBoneSe(0x71100U, act, 0, 1U);
  CL_Sound_PlayActorBoneSe(0x70f00U, act, 0, 1U);
  std::memset(unk67da20_u8(0x0067e900U), 0, 0x20U * 4U);

  wr_f32(act, 0x750U, 64.0f);
  wr_f32(act, 0x754U, 103.0f);
  wr_f32(act, 0x758U, 200.0f);
  wr_f32(act, 0x75cU, 1.0f);

  void* obj = cl_ptr32_decode(rd_u32(unk67da20_u8(0x0067e8f4U), 0U));
  if (obj != nullptr) {
    float dummy_vec[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
    CL_Unk004ca920(obj, dummy_vec, dummy_vec, 1);
  }
}

// 0x0043b510
extern "C" void CL_CDECL CL_Enemy_VA_0043b510(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  wr_u16(act, 0x1e08U, 0xffffU);
  menu_slot_u8(0x00ad63eeU)[0] = static_cast<uint8_t>(menu_slot_u8(0x00ad63eeU)[0] | 2U);
  if (rd_u16(menu_slot_u8(0x00ada0f6U), 0U) == 0U) {
    CL_Actor_ResetMotionFields(menu_slot_u8(0x00ad2e58U));
  }
  CL_Player_ZeroVel(act);
  CL_Boss_CleanupOnExit0043b560(act);
  act[0x1ef9] = 1U;
}

// 0x0043b630
extern "C" void CL_CDECL CL_Enemy_VA_0043b630(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  const float pos_a[4] = { 64.0f, 0.0f, -40.0f, 1.0f };
  const float pos_b[4] = { 64.0f, 0.0f, 168.0f, 1.0f };
  wr_u16(act, 0x1e08U, 0xffffU);

  switch (act[0x1da]) {
    case 0U:
      act[0x1da] = static_cast<uint8_t>(act[0x1da] + 1U);
      return;
    case 1U: {
      float rot_a[4] = { 0.0f, CL_Vec3_Atan2DeltaXZ(pos_a, pos_b), 0.0f, 0.0f };
      uint8_t* p0 = menu_slot_u8(0x00ad9f28U);
      CL_Player_SpawnAt(p0, pos_a, rot_a);
      rot_a[1] = CL_Vec3_Atan2DeltaXZ(pos_b, pos_a);
      CL_Player_SpawnAt(act, pos_b, rot_a);
      CL_StageCutscene_Start(3U, 0, 0x20U);
      CL_Squad_Recall(p0, 0U);
      menu_slot_u8(0x00ad2e91U)[0] = 0U;
      CL_Fx_CreateSoulCrest(p0);
      CL_Cpc_SetMotionClip(act, 0x236U);
      act[0x1da] = static_cast<uint8_t>(act[0x1da] + 1U);
      wr_i16(act, 0x1e0U, 0xb4);
      // fallthrough
    }
    case 2U: {
      const int16_t t = static_cast<int16_t>(rd_i16(act, 0x1e0U) - 1);
      wr_i16(act, 0x1e0U, t);
      if (t == 0) {
        wr_i16(act, 0x1e0U, 0xdc);
        act[0x1da] = static_cast<uint8_t>(act[0x1da] + 1U);
      }
      return;
    }
    case 3U: {
      const int16_t t = static_cast<int16_t>(rd_i16(act, 0x1e0U) - 1);
      wr_i16(act, 0x1e0U, t);
      const float f = static_cast<float>(t) * 0.00454545440f;
      act[0x900] = static_cast<uint8_t>(static_cast<int32_t>(f * 128.0f));
      helper_004404a0(1.0f - f);
      if (rd_i16(act, 0x1e0U) == 0) {
        act[0x1da] = static_cast<uint8_t>(act[0x1da] + 1U);
      }
      return;
    }
    default:
      wr_u16(menu_slot_u8(0x00ad61b0U), 0U, 0U);
      wr_u32(menu_slot_u8(0x00ad61a8U), 0U, 0x80ffffffU);
      wr_u32(menu_slot_u8(0x00ad61acU), 0U, 0x80ffffffU);
      act[0x1e10] = 2U;
      CL_Enemy_FreeAndDrop(act);
      return;
  }
}

// 0x0043b830
extern "C" void CL_CDECL CL_Enemy_VA_0043b830(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  if (act[0x1ef9] != 0U) {
    return;
  }
  CL_Boss_RefreshFlkSpawners(act);
  wr_u32(act, 0x284U, rd_u32(menu_slot_u8(0x00ad9f28U), 0U));
  CL_Unk0043c280(act);
  helper_0043bfe0(act);

  const int32_t seq = static_cast<int32_t>(rd_i8(act, 0x1f0cU));
  switch (seq) {
    case 1:
      act[0x1f0c] = 2U;
      act[0x1f0d] = 0U;
      // fallthrough
    case 2:
      if (CL_Boss_TickOrbitArc0043c430(act) != 0U) {
        CL_Actor_SetSequenceNo(act, 9);
      }
      return;
    case 3: {
      std::memcpy(act + 0x1ec4U, kCenter5918b8, 16U);
      act[0x1f0c] = 4U;
      act[0x1f0d] = 0U;
      // 0x0043b8d2..0x0043b8e1: tmpl->cpc_bytes (+4) -> mat_arr (+0x30) -> +0xb4 = 1.0f.
      uint8_t* p1 = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x1f88U));
      uint8_t* p2 = p1 ? cl_ptr32_decode<uint8_t>(rd_u32(p1, 4U)) : nullptr;
      uint8_t* p3 = p2 ? static_cast<uint8_t*>(CL_Cpc_RelocPtr(p2, rd_u32(p2, 0x30U)))
                       : nullptr;
      if (!CL_PORT_GUARD(p3 == nullptr, "B003 CPC matrix missing at original 0043b8e1 store")) {
        wr_f32(p3, 0xb4U, 1.0f);
      }
      // fallthrough
    }
    case 4:
      if (CL_Boss_FlyToWaypointTick(act) != 0U) {
        if (act[0x1ed4] == 0U) {
          CL_Actor_SetSequenceNo(act, 0x17);
          act[0x1ed4] = 1U;
        } else {
          CL_Actor_SetSequenceNo(act, 0x1b);
        }
      }
      return;
    case 5:
      act[0x1f0c] = 6U;
      act[0x1f0d] = 0U;
      wr_u16(act, 0x1ed8U, 0x3cU);
      // fallthrough
    case 6:
      if (CL_Unk0043d070(act) != 0U) {
        act[0x1ed6] = static_cast<uint8_t>(act[0x1ed6] + 1U);
        CL_Actor_SetSequenceNo(act, 0x0b);
      }
      return;
    case 7:
      act[0x1f0c] = 8U;
      act[0x1f0d] = 0U;
      wr_u16(act, 0x1ed8U, 0x78U);
      // fallthrough
    case 8:
      if (CL_Unk0043d070(act) != 0U) {
        CL_Actor_SetSequenceNo(act, 0x0d);
      }
      return;
    case 9:
      act[0x1f0c] = 0x0aU;
      act[0x1f0d] = 0U;
      CL_Unk0043bfc0(reinterpret_cast<const int32_t*>(act));
      // fallthrough
    case 10:
      if (CL_Boss_TeleportOppositeRingPoint(act) != 0U) {
        CL_Actor_SetSequenceNo(act, 0x0f);
      }
      return;
    case 11:
      act[0x1f0c] = 0x0cU;
      act[0x1f0d] = 0U;
      CL_Unk0043bfc0(reinterpret_cast<const int32_t*>(act));
      // fallthrough
    case 12:
      if (CL_Boss_TeleportCenterReturn1(act) != 0U) {
        CL_Actor_SetSequenceNo(act, 0x17);
      }
      return;
    case 13:
      act[0x1f0c] = 0x0eU;
      act[0x1f0d] = 0U;
      // fallthrough
    case 14:
      if (CL_Boss_TickHomingLaserBarrage0043cd90(act) != 0U) {
        CL_Actor_SetSequenceNo(act, 0x1d);
      }
      return;
    case 15:
      act[0x1f0c] = 0x10U;
      act[0x1f0d] = 0U;
      // fallthrough
    case 16: {
      const uint32_t r = CL_Enemy_TickChargeSweep0043da00(act);
      if (r == 1U) {
        CL_Actor_SetSequenceNo(act, 0x13);
      } else if (r == 2U) {
        CL_Actor_SetSequenceNo(act, 0x15);
      }
      return;
    }
    case 17:
      act[0x1f0c] = 0x12U;
      act[0x1f0d] = 0U;
      // fallthrough
    case 18:
      if (CL_Enemy_TickHoverBurstAttack0043dfe0(act) != 0U) {
        CL_Actor_SetSequenceNo(act, 5);
      }
      return;
    case 19:
      act[0x1f0c] = 0x14U;
      act[0x1f0d] = 0U;
      // fallthrough
    case 20:
      if (CL_Boss_TickGlideDecel0043e270(act) != 0U) {
        CL_Actor_SetSequenceNo(act, 5);
      }
      return;
    case 21:
      act[0x1f0c] = 0x16U;
      act[0x1f0d] = 0U;
      CL_Enemy_ReleaseSubSlot0043b5f0(act, 3);
      // fallthrough
    case 22:
      if (CL_Boss_SpawnFlankersAndRush0043e400(act) != 0U) {
        CL_Actor_SetSequenceNo(act, 5);
      }
      return;
    case 23:
      act[0x1f0c] = 0x18U;
      act[0x1f0d] = 0U;
      CL_Enemy_ReleaseSubSlot0043b5f0(act, 0);
      CL_Enemy_ReleaseSubSlot0043b5f0(act, 1);
      CL_Enemy_ReleaseSubSlot0043b5f0(act, 3);
      CL_Unk0043c260(act);
      act[0x1ed6] = 0U;
      act[0x1ed5] = 0U;
      act[0x1eda] = 0xffU;
      CL_Unk0043bfc0(reinterpret_cast<const int32_t*>(act));
      // fallthrough
    case 24:
      if (CL_Enemy_TickSummonSubActor0043e7f0(act) != 0U) {
        CL_Actor_SetSequenceNo(act, 0x1f);
      }
      return;
    case 25:
      act[0x1f0c] = 0x1aU;
      act[0x1f0d] = 0U;
      // fallthrough
    case 26:
      if (CL_Boss_TickRingSummon0043e980(act) != 0U) {
        CL_Actor_SetSequenceNo(act, 9);
      }
      return;
    case 27:
      act[0x1f0c] = 0x1cU;
      act[0x1f0d] = 0U;
      // fallthrough
    case 28:
      if (CL_Boss_TickTriSummon0043d350(act) != 0U) {
        CL_Actor_SetSequenceNo(act, 7);
      }
      return;
    case 29:
      act[0x1f0c] = 0x1eU;
      act[0x1f0d] = 0U;
      // fallthrough
    case 30:
      if (CL_Boss_SpawnPillarRings0043d580(act) != 0U) {
        CL_Actor_SetSequenceNo(act, 9);
      }
      return;
    case 31:
      act[0x1f0c] = 0x20U;
      act[0x1f0d] = 1U;
      // fallthrough
    case 32:
      if (CL_Boss_TickOrbitCircle0043ec40(act) != 0U) {
        const int16_t* desc = cl_ptr32_decode<const int16_t>(rd_u32(act, 0x1e2cU));
        const int32_t max_hp = desc ? static_cast<int32_t>(rd_i16(desc, 0U)) : 1;
        const float pct0 = static_cast<float>(CL_Unk0043c2b0(act)) * 100.0f /
                           static_cast<float>(max_hp);
        if (pct0 >= 20.0f) {
          CL_Actor_SetSequenceNo(act, 0x23);
          return;
        }
        const float pct1 = static_cast<float>(CL_Unk0043c2c0(act)) * 100.0f /
                           static_cast<float>(max_hp);
        if (pct1 >= 5.0f) {
          CL_Unk0043c250(act);
          CL_Actor_SetSequenceNo(act, 0x29);
          return;
        }
        if (CL_Unk0043c3d0(act) != 0U) {
          CL_Actor_SetSequenceNo(act, 0x2b);
          return;
        }
        const int8_t cnt = static_cast<int8_t>(act[0x1ed6] + 1U);
        act[0x1ed6] = static_cast<uint8_t>(cnt);
        if (cnt >= 2) {
          CL_Actor_SetSequenceNo(act, 0x23);
          return;
        }
        CL_Actor_SetSequenceNo(act, 0x21);
      }
      return;
    case 33:
      act[0x1f0c] = 0x22U;
      act[0x1f0d] = 1U;
      CL_Unk0043bfc0(reinterpret_cast<const int32_t*>(act));
      // fallthrough
    case 34:
      if (CL_Boss_TickWarpCenter0043f190(act) != 0U) {
        CL_Actor_SetSequenceNo(act, 0x2d);
      }
      return;
    case 35:
      act[0x1f0c] = 0x24U;
      act[0x1f0d] = 1U;
      CL_Unk0043bfc0(reinterpret_cast<const int32_t*>(act));
      // fallthrough
    case 36:
      if (CL_Boss_TeleportCenterReturn2(act) != 0U) {
        CL_Actor_SetSequenceNo(act, 0x25);
      }
      return;
    case 37:
      act[0x1f0c] = 0x26U;
      act[0x1f0d] = 1U;
      CL_Enemy_ReleaseSubSlot0043b5f0(act, 0);
      CL_Enemy_ReleaseSubSlot0043b5f0(act, 1);
      CL_Enemy_ReleaseSubSlot0043b5f0(act, 3);
      CL_Unk0043c260(act);
      act[0x1ed6] = 0U;
      act[0x1ed5] = 0U;
      act[0x1eda] = 0xffU;
      CL_Unk0043bfc0(reinterpret_cast<const int32_t*>(act));
      // fallthrough
    case 38:
      if (CL_Boss_TickDeathFade0043f550(act) != 0U) {
        CL_Actor_SetSequenceNo(act, 0x1b);
      }
      return;
    case 39:
      act[0x1f0c] = 0x28U;
      act[0x1f0d] = 1U;
      // fallthrough
    case 40:
      if (CL_Boss_RoarPhaseSequenceTick(act) != 0U) {
        CL_Actor_SetSequenceNo(act, 0x1f);
      }
      return;
    case 41:
      act[0x1f0c] = 0x2aU;
      act[0x1f0d] = 1U;
      // fallthrough
    case 42:
      if (CL_Boss_SpawnMeteorVolley0043f760(act) != 0U) {
        CL_Actor_SetSequenceNo(act, 0x1f);
      }
      return;
    case 43:
      act[0x1f0c] = 0x2cU;
      act[0x1f0d] = 1U;
      // fallthrough
    case 44:
      if (CL_Enemy_TickWhipAttack0043fa90(act) != 0U) {
        CL_Actor_SetSequenceNo(act, 0x1f);
      }
      return;
    case 45:
      act[0x1f0c] = 0x2eU;
      act[0x1f0d] = 1U;
      // fallthrough
    case 46:
      if (CL_Boss_SummonWavePattern0043fbb0(act) != 0U) {
        CL_Actor_SetSequenceNo(act, 0x31);
      }
      return;
    case 47:
      act[0x1f0c] = 0x30U;
      act[0x1f0d] = 1U;
      // fallthrough
    case 48:
      if (CL_Boss_HealAndPlayPhaseClip(act) != 0U) {
        CL_Actor_SetSequenceNo(act, 0x23);
      }
      return;
    case 49:
      act[0x1f0c] = 0x32U;
      act[0x1f0d] = 1U;
      // fallthrough
    case 50:
      if (CL_Enemy_TickTrackTarget0043eb50(act) != 0U) {
        const int16_t* desc = cl_ptr32_decode<const int16_t>(rd_u32(act, 0x1e2cU));
        const int32_t max_hp = desc ? static_cast<int32_t>(rd_i16(desc, 0U)) : 1;
        const float pct = static_cast<float>(CL_Unk0043c2b0(act)) * 100.0f /
                          static_cast<float>(max_hp);
        if (pct >= 10.0f || rd_i8(act, 0x1e98U + static_cast<size_t>(rd_i8(act, 0x1edaU))) < 0) {
          CL_Actor_SetSequenceNo(act, 0x29);
        }
      }
      return;
    default:
      return;
  }
}

// 0x00440600
extern "C" void CL_CDECL CL_Enemy_VA_00440600(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  if (rd_u16(act, 0x1ceU) == 0x14U) {
    CL_Boss_TickPhaseShift00440620(act);
  } else {
    CL_Boss_IdleRandomTauntTick(act);
  }
}

// 0x00440840
extern "C" void CL_CDECL CL_Enemy_VA_00440840(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  switch (act[0x1da]) {
    case 0U:
      CL_Cpc_SetMotionClip(act, 0x200U);
      act[0x1da] = 1U;
      return;
    case 1U:
      if (rd_u16(act, 0x6a8U) == 0xb7U) {
        float ang = rd_f32(act, 0x744U) - 0.785398185f;
        for (int32_t i = 0; i < 3; ++i) {
          const uint8_t* bone = cl_ptr32_decode<const uint8_t>(rd_u32(act, 0x2f8U));
          float src_pos[4] = {
            bone ? rd_f32(bone, 0xf0U) : 0.0f,
            bone ? rd_f32(bone, 0xf4U) : 0.0f,
            bone ? rd_f32(bone, 0xf8U) : 0.0f,
            1.0f
          };
          float dir[4] = { -std::sinf(ang), 0.0f, -std::cosf(ang), 0.0f };
          CL_Vec3_ScaleKeepW(dir, dir, 48.0f);
          CL_Vec4_AddProxy(dir, dir, src_pos);
          float vel_dir[4];
          CL_Vec4_SubProxy(vel_dir, dir, src_pos);
          CL_Vec3_SetLen(vel_dir, vel_dir, 1.0f);

          const uint8_t* p00 = cl_ptr32_decode<const uint8_t>(
              rd_u32(menu_slot_u8(0x00ad62b8U), 0U));
          const uint8_t* tbl = p00 ? cl_ptr32_decode<const uint8_t>(rd_u32(p00, 0x20U)) : nullptr;
          const float raw_val = tbl ? rd_f32(tbl, 0x24U) : 2.0f;
          const float spd = CL_ClampFloatRange(2.0f, 30.0f, raw_val) * 10.0f;
          CL_Fx_SpawnFireballTask(
              reinterpret_cast<const uint32_t*>(act),
              rd_u32(menu_slot_u8(0x00ad9f28U), 0U),
              src_pos, vel_dir, f32_bits(spd), 0x3dcccccdU, 0);
          ang += 0.785398185f;
        }
        act[0x1da] = 2U;
      }
      return;
    case 2U:
      if (act[0x716] != 0U) {
        CL_Cpc_SetMotionClipBlend(act, 4U, 0x1eU);
        act[0x1da] = 3U;
      }
      return;
    case 3U:
      if (rd_u16(act, 0x6a8U) == 0x50U) {
        add_boss_cam_shake_type_a(act);
      }
      if (act[0x716] != 0U) {
        act[0x1da] = 4U;
        act[0x1e14] = static_cast<uint8_t>(act[0x1e14] ^ 1U);
      }
      return;
    default:
      CL_Actor_SetState(act, 0U);
      return;
  }
}

// 0x00440e60
extern "C" void CL_CDECL CL_Enemy_VA_00440e60(void* actor) {
  // 0x00591a98..0x00591b17 (8 jump target pos+yaw entries)
  static const float kJumpTargets591a98[8][4] = {
    {   0.0f, 0.0f,    0.0f,  1.57079637f },
    { 210.0f, 0.0f,  287.0f, -3.14159274f },
    { 187.0f, 0.0f,  478.0f,  0.0f        },
    { 120.0f, 0.0f,  365.0f, -1.57079637f },
    {   0.0f, 0.0f,    0.0f,  1.57079637f },
    { 128.0f, 0.0f, -512.0f, -1.57079637f },
    { 256.0f, 0.0f, -512.0f,  1.57079637f },
    { 180.0f, 0.0f, -440.0f,  0.0f        },
  };
  uint8_t* act = static_cast<uint8_t*>(actor);
  wr_u16(act, 0x1e08U, 0xffffU);

  switch (act[0x1da]) {
    case 0U: {
      if (act[0x716] == 0U) {
        return;
      }
      CL_Cpc_SetMotionClip(act, 0x14U);
      const float dur = static_cast<float>(rd_u16(act, 0x6a6U)) * 0.5f;
      const uint32_t row_off = (menu_slot_u8(0x00ad9b40U)[0] == 0x0aU) ? 4U : 0U;
      const uint32_t idx = (static_cast<uint32_t>(act[0x2bd]) + row_off) & 7U;
      CL_Unk0047eb80(act, dur, -60.0f, kJumpTargets591a98[idx]);
      const float dyaw = wrap_angle_pm_pi(kJumpTargets591a98[idx][3] - rd_f32(act, 0x744U));
      wr_f32(act, 0x1dd8U, dyaw / dur);
      act[0x1df6] = 1U;
      act[0x1da] = static_cast<uint8_t>(act[0x1da] + 1U);
      return;
    }
    case 1U:
      wr_f32(act, 0x744U, wrap_angle_pm_pi(rd_f32(act, 0x744U) + rd_f32(act, 0x1dd8U)));
      CL_Player_ApplyVelThunk(act);
      if (rd_f32(act, 0x1f8U) < 0.0f) {
        return;
      }
      act[0x1da] = static_cast<uint8_t>(act[0x1da] + 1U);
      return;
    case 2U: {
      wr_f32(act, 0x744U, wrap_angle_pm_pi(rd_f32(act, 0x744U) + rd_f32(act, 0x1dd8U)));
      CL_Player_ApplyVelThunk(act);
      if (CL_Player_CheckFootGround(act) == 0U) {
        return;
      }
      CL_Player_ZeroVel(act);
      wr_u32(act, 0x754U, rd_u32(act, 0x240U));
      act[0x1df6] = 0U;
      CL_Cpc_SetMotionClip(act, 0x18U);
      const float* pos = reinterpret_cast<const float*>(act + 0x750U);
      CL_Camera_AddShake(0, pos, 20.0f, 0.166666672f, 4.0f, 0x32, 400.0f);
      CL_Fx_SpawnShockwave(pos);
      CL_Pad_SetVibration(0x14, 0x1e, 0xdc, 0, 0);
      act[0x1da] = static_cast<uint8_t>(act[0x1da] + 1U);
      // fallthrough
    }
    case 3U:
      if (act[0x716] == 0U) {
        return;
      }
      act[0x1da] = static_cast<uint8_t>(act[0x1da] + 1U);
      // fallthrough
    default:
      wr_u32(act, 0x1dd8U, 0U);
      wr_u16(act, 0x1e08U, 0U);
      CL_Actor_SetState(act, 0U);
      return;
  }
}

// 0x004410e0
extern "C" void CL_CDECL CL_Enemy_VA_004410e0(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  switch (act[0x1da]) {
    case 0U:
      act[0x1df6] = 0U;
      wr_u16(act, 0x1e02U, 0U);
      CL_Player_ZeroVel(act);
      CL_Cpc_SetMotionClip(act, 0x23cU);
      wr_u16(act, 0x1dcU, 0U);
      wr_u16(act, 0x1deU, 0U);
      wr_u32(act, 0x1dd4U, rd_u32(act, 0x744U));
      act[0x1da] = 1U;
      return;
    case 1U:
      if (rd_u16(act, 0x6a8U) == 0xb4U) {
        const float* pos = reinterpret_cast<const float*>(act + 0x750U);
        add_boss_cam_shake_type_a(act);
        CL_Pad_SetVibration(0x14, 0x14, 0x78, 0, 0);
        CL_Fx_SpawnShockwave(pos);
      }
      if (act[0x716] != 0U) {
        add_boss_cam_shake_type_a(act);
        CL_Cpc_SetMotionClip(act, 0x222U);
        act[0x1da] = 2U;
      }
      return;
    case 2U: {
      wr_i16(act, 0x1dcU, static_cast<int16_t>(rd_i16(act, 0x1dcU) + 1));
      const float* pos = reinterpret_cast<const float*>(act + 0x750U);
      float diff[4];
      CL_Vec4_SubProxy(diff, pos, reinterpret_cast<const float*>(menu_slot_u8(0x00ada678U)));
      diff[1] = 0.0f;
      if (CL_Vec3_LengthProxy(diff) != 0.0f) {
        const float aim_yaw = CL_Vec3_Atan2XZ(diff);
        const float dyaw = wrap_angle_pm_pi(aim_yaw - rd_f32(act, 0x744U));
        if (CL_Math_Fabs(dyaw) <= 0.392699987f) {
          wr_i16(act, 0x1deU, 0);
          const uint8_t* desc = cl_ptr32_decode<const uint8_t>(rd_u32(act, 0x1dc8U));
          const float turn_spd = desc ? (rd_f32(desc, 8U) * 0.300000012f) : 0.0f;
          CL_Player_LerpYaw(act, CL_Vec3_Atan2XZ(diff), turn_spd);
          wr_u32(act, 0x744U, rd_u32(act, 0x1dd4U));
        } else {
          wr_i16(act, 0x1deU, static_cast<int16_t>(rd_i16(act, 0x1deU) + 1));
        }
      }
      if (rd_i16(act, 0x1deU) >= 0x78) {
        act[0x1da] = 7U;
        return;
      }
      if (rd_u16(act, 0x1e02U) > 5U) {
        act[0x1da] = (rd_i16(act, 0x1dcU) <= 0x3c) ? 7U : 3U;
        return;
      }
      if (rd_u16(act, 0x6a8U) == 0x0fU) {
        CL_Pad_SetVibration(0x0a, 0x14, 0x46, 0, 0);
        CL_Camera_AddShake(
            (rd_u16(act, 0x1ceU) == 0x14U) ? 0 : 3,
            pos, 20.0f, 0.100000001f, 1.60000002f, 0x0f, 400.0f);
      }
      return;
    }
    case 3U: {
      wr_u16(act, 0x1e08U, 0xffffU);
      CL_Cpc_SetMotionClip(act, 0x24eU);
      const float* pos = reinterpret_cast<const float*>(act + 0x750U);
      CL_Camera_AddShake(0, pos, 20.0f, 0.166666672f, 4.0f, 0x32, 400.0f);
      CL_Fx_SpawnShockwave(pos);
      CL_Pad_SetVibration(0x0a, 0x14, 0xc8, 0, 0);
      act[0x1da] = 4U;
      return;
    }
    case 4U: {
      if (act[0x716] == 0U) {
        return;
      }
      wr_u16(act, 0x1e08U, 0U);
      const float yaw = wrap_angle_pm_pi(rd_f32(act, 0x744U) + kPi);
      wr_f32(act, 0x744U, yaw);
      wr_f32(act, 0x1dd4U, yaw);
      const int16_t dur = rd_i16(act, 0x2d2U);
      wr_i16(act, 0x1e0U, (dur > 0) ? dur : 0xb4);
      CL_Cpc_SetMotionClip(act, 0x250U);
      act[0x1da] = 5U;
      return;
    }
    case 5U: {
      const int16_t t = static_cast<int16_t>(rd_i16(act, 0x1e0U) - 1);
      wr_i16(act, 0x1e0U, t);
      if (t <= 0 && act[0x716] != 0U) {
        CL_Cpc_SetMotionClip(act, 0x252U);
        act[0x1da] = 6U;
      }
      return;
    }
    case 6U:
      if (act[0x716] != 0U) {
        act[0x1df9] = 9U;
        CL_Actor_SetState(act, 0x10U);
      }
      return;
    default:
      if (act[0x716] != 0U) {
        CL_Actor_SetState(act, 0U);
      }
      return;
  }
}

// 0x004415a0
extern "C" void CL_CDECL CL_Enemy_VA_004415a0(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  wr_u16(act, 0x1e08U, 0xffffU);

  switch (act[0x1da]) {
    case 0U:
      if (rd_u16(act, 0x1ceU) == 0x14U) {
        std::memcpy(menu_slot_u8(0x00ad2ab8U), act + 0x750U, 16U);
        std::memcpy(menu_slot_u8(0x00ad2ac8U), act + 0x740U, 16U);
        CL_StageCutscene_Start(2U, 0, 0x22U);
      }
      act[0x1da] = static_cast<uint8_t>(act[0x1da] + 1U);
      // fallthrough
    case 1U:
      if (rd_u16(act, 0x6a8U) != 0x96U) {
        return;
      }
      CL_Fx_SpawnShockwave(reinterpret_cast<const float*>(act + 0x750U));
      CL_Camera_AddShake(0, reinterpret_cast<const float*>(act + 0x750U),
                         20.0f, 0.166666672f, 4.0f, 0x32, 400.0f);
      CL_Pad_SetVibration(0x0a, 0x14, 0xc8, 0, 0);
      act[0x1da] = static_cast<uint8_t>(act[0x1da] + 1U);
      // fallthrough
    case 2U:
      if (act[0x716] != 0U) {
        wr_i16(act, 0x1dcU, 0x78);
        act[0x1da] = static_cast<uint8_t>(act[0x1da] + 1U);
      }
      return;
    case 3U: {
      const int16_t t = static_cast<int16_t>(rd_i16(act, 0x1dcU) - 1);
      wr_i16(act, 0x1dcU, t);
      if (t <= 0) {
        CL_Sound_PlayActorCatSe(0x10U, 4, reinterpret_cast<const float*>(act + 0x750U), act);
        CL_Cpc_SetMotionClip(act, 0x212U);
        act[0x1da] = static_cast<uint8_t>(act[0x1da] + 1U);
      }
      return;
    }
    case 4U:
      if (rd_u16(act, 0x6a8U) == 0x23U) {
        CL_Camera_AddShake(
            (rd_u16(act, 0x1ceU) == 0x14U) ? 0 : 3,
            reinterpret_cast<const float*>(act + 0x750U),
            20.0f, 0.100000001f, 1.60000002f, 0x0f, 400.0f);
        act[0x1da] = static_cast<uint8_t>(act[0x1da] + 1U);
      }
      return;
    case 5U:
      if (rd_u16(act, 0x6a8U) == 0x2dU) {
        helper_004883a0();
        add_boss_cam_shake_type_a(act);
        act[0x1da] = static_cast<uint8_t>(act[0x1da] + 1U);
      }
      return;
    default:
      if (act[0x716] != 0U) {
        wr_u16(act, 0x1e08U, 0U);
        CL_Actor_SetState(act, 0U);
      }
      return;
  }
}

// 0x004418c0
extern "C" void CL_CDECL CL_Enemy_VA_004418c0(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  if (CL_Player_CheckFall(act) != 0U) {
    return;
  }
  switch (act[0x1d9]) {
    case 0U:
      wr_u32(act, 0x1dd8U, 0U);
      wr_u32(act, 0x1f48U, rd_u32(act, 0x1e60U));
      act[0x1d9] = 1U;
      // fallthrough
    case 1U: {
      const float dyaw = wrap_angle_pm_pi(rd_f32(act, 0x1f48U) - rd_f32(act, 0x744U));
      const float adyaw = CL_Math_Fabs(dyaw);
      if (adyaw < 0.0799999982f) {
        wr_f32(act, 0x744U, rd_f32(act, 0x1f48U));
        wr_f32(act, 0x1dd4U, rd_f32(act, 0x1f48U));
        wr_u32(act, 0x1dd8U, 0U);
        CL_Actor_SetState(act, 0U);
        return;
      }
      wr_f32(act, 0x1dd8U,
             (adyaw >= 0.785398185f) ? 0.0261799395f : (adyaw * 0.0333333351f));
      wr_i16(act, 0x1e0U, (dyaw <= 0.0f) ? 1 : 0);
      CL_Cpc_SetMotionClip(act, 0x20U);
      act[0x1d9] = 2U;
      // fallthrough
    }
    case 2U: {
      const float step = rd_f32(act, 0x1dd8U);
      const float raw_yaw = (rd_i16(act, 0x1e0U) != 0)
                                ? (rd_f32(act, 0x744U) - step)
                                : (rd_f32(act, 0x744U) + step);
      const float yaw = wrap_angle_pm_pi(raw_yaw);
      wr_f32(act, 0x744U, yaw);
      wr_f32(act, 0x1dd4U, yaw);
      if (act[0x716] != 0U) {
        act[0x1d9] = 1U;
      }
      return;
    }
    default:
      return;
  }
}

// 0x00441b10
extern "C" void CL_CDECL CL_Enemy_VA_00441b10(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  const float boss_pos[4] = { 253.0f, -56.0f, 392.0f, 1.0f };
  const float boss_rot[4] = { 0.0f, 1.57079637f, 0.0f, 0.0f };
  wr_u16(act, 0x1e08U, 0xffffU);

  switch (act[0x1da]) {
    case 0U:
      act[0x1e48] = 0U;
      if (rd_u16(act, 0x1ceU) == 0x14U) {
        act[0x1da] = 1U;
        return;
      }
      CL_Cpc_SetMotionClip(act, 0x108U);
      act[0x1da] = 3U;
      CL_Fx_SpawnDeathAura(act, 0xc8U);
      return;
    case 1U:
      std::memcpy(menu_slot_u8(0x00ad2ab8U), boss_pos, 16U);
      std::memcpy(menu_slot_u8(0x00ad2ac8U), boss_rot, 16U);
      CL_StageCutscene_Start(2U, 0, 0x21U);
      CL_Pad_SetVibration(0xf0, 0x17c, 0x46, 0, 0);
      act[0x1da] = 2U;
      // fallthrough
    case 2U: {
      CL_Cpc_SetMotionClip(act, 0x108U);
      CL_Player_SpawnAt(act, boss_pos, boss_rot);
      const float p_pos[4] = { 136.0f, -56.0f, 392.0f, 1.0f };
      const float p_rot[4] = { 0.0f, -1.57079637f, 0.0f, 0.0f };
      uint8_t* p0 = menu_slot_u8(0x00ad9f28U);
      CL_Player_SpawnAt(p0, p_pos, p_rot);
      CL_Squad_Recall(p0, 0U);
      menu_slot_u8(0x00ad2e91U)[0] = 0U;
      CL_Fx_CreateSoulCrest(p0);
      CL_Fx_SpawnAuraSmokeTask00490330(act, 0xf0U);
      act[0x1da] = 3U;
      return;
    }
    case 3U: {
      if (rd_u16(act, 0x6a8U) == 0x8cU) {
        add_boss_cam_shake_type_a(act);
        CL_Pad_SetVibration(0x0a, 0x14, 0xb4, 0, 0);
      }
      if (rd_u16(act, 0x6a8U) != 0x96U) {
        return;
      }
      const float* pos = reinterpret_cast<const float*>(act + 0x750U);
      CL_Fx_SpawnShockwave(pos);
      CL_Camera_AddShake(0, pos, 20.0f, 0.166666672f, 4.0f, 0x32, 400.0f);
      CL_Pad_SetVibration(0x14, 0x1e, 0xf0, -1, 0);
      CL_Sound_PlayActorCatSe(0x10U, 4, pos, act);
      act[0x1da] = 4U;
      // fallthrough
    }
    case 4U:
      if (act[0x716] != 0U) {
        CL_Cpc_SetMotionClip(act, 0x11cU);
        CL_Sound_PlayActorCatSe(3U, 0, reinterpret_cast<const float*>(act + 0x750U), act);
        act[0x900] = 0x80U;
        wr_u16(act, 0x1e2U, 0x80U);
        act[0x188] = 0U;
        wr_u16(act, 0x1deU, 1U);
        act[0x194] = 0U;
        act[0x1e48] = 1U;
        act[0x1da] = 5U;
      }
      return;
    case 5U:
      if (act[0x20] == 1U && act[0x1d5] == 0U) {
        void* task = CL_Fx_SpawnDisintegrateTask00491e50(act);
        act[0x1d5] = (task != nullptr) ? 2U : 1U;
      }
      act[0x1da] = 6U;
      return;
    case 6U:
      if (act[0x1d5] == 1U) {
        CL_Enemy_FreeAndDrop(act);
      }
      return;
    default: {
      const int16_t t = static_cast<int16_t>(rd_i16(act, 0x1dcU) - 1);
      wr_i16(act, 0x1dcU, t);
      act[0x1e10] = 2U;
      if (t <= 0 && act[0x1d5] == 1U) {
        CL_Enemy_FreeAndDrop(act);
      }
      return;
    }
  }
}

// 0x004420a0
extern "C" void CL_CDECL CL_Enemy_VA_004420a0(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  uint8_t ent16[16] = {};
  wr_u16(ent16, 6U, 0x16U);

  switch (act[0x1da]) {
    case 0U: {
      std::memset(act + 0x1eacU, 0, 0x20U);
      const int16_t x0 = static_cast<int16_t>(static_cast<int32_t>(rd_f32(act, 0x750U)) - 0x14);
      const int16_t y0 = static_cast<int16_t>(static_cast<int32_t>(rd_f32(act, 0x754U)));
      const int16_t z0 = static_cast<int16_t>(static_cast<int32_t>(rd_f32(act, 0x758U)) - 0x14);
      wr_i16(ent16, 0U, x0);
      wr_i16(ent16, 2U, y0);
      wr_i16(ent16, 4U, z0);
      void* spawner = cl_ptr32_decode(rd_u32(act, 0x288U));
      for (int32_t i = 0; i < 4; ++i) {
        uint8_t* spawned = static_cast<uint8_t*>(CL_Enemy_Spawn(spawner, 1, ent16));
        if (spawned != nullptr) {
          wr_u32(act, 0x1eacU + static_cast<size_t>(i) * 4U, rd_u32(spawned, 0U));
          spawned[0x21] = static_cast<uint8_t>(i);
          spawned[0x1d6] = 2U;
          spawned[0x1d0] = 1U;
        }
        wr_i16(ent16, 0U, static_cast<int16_t>(rd_i16(ent16, 0U) + 10));
      }
      act[0x1da] = static_cast<uint8_t>(act[0x1da] + 1U);
      return;
    }
    case 1U:
      if (menu_slot_u8(0x00ad6388U)[0] == menu_slot_u8(0x00ad6389U)[0] &&
          menu_slot_u8(0x00ad6384U)[0] != 0U) {
        if (rd_u16(act, 0x1ceU) == 0x15U) {
          const int16_t cur_bgm = rd_i16(menu_slot_u8(0x00ad5ea8U), 0U);
          if (cur_bgm == 0x190) {
            CL_Bgm_SwitchCalmBattle(1);
            return;
          }
          const int32_t target_bgm = static_cast<int32_t>(rd_u16(menu_slot_u8(0x00ad5ea6U), 0U)) - 2;
          if (static_cast<int32_t>(cur_bgm) == target_bgm) {
            CL_Bgm_SwitchCalmBattle(0);
            return;
          }
        }
        return;
      }
      if (rd_u16(act, 0x1ceU) == 0x15U) {
        CL_Bgm_SwitchCalmBattle(-1);
      }
      act[0x1da] = static_cast<uint8_t>(act[0x1da] + 1U);
      return;
    case 2U:
      act[0x1db] = 0U;
      act[0x1da] = 0U;
      act[0x1d9] = 0U;
      if (CL_Player_CheckFall(act) == 0U) {
        CL_Actor_SetState(act, 0U);
      }
      return;
    default:
      return;
  }
}

// 0x00442750 (STATIC_HELPER)
static int32_t CL_CDECL helper_00442750(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  uint8_t ent16[16]{};
  wr_u16(ent16, 6U, 0x16U);

  const int32_t ret_st = static_cast<int32_t>(rd_i8(act, 0x1ed2U));
  const int32_t sub = static_cast<int32_t>(rd_i8(act, 0x1ed3U));
  switch (sub) {
    case 0:
      act[0x1ee0U] = 1U;
      act[0x1ed3U] = 1U;
      // fallthrough
    case 1:
      if (act[0x1ee0U] == 2U) {
        s_Unk0067fc78 = 0U;
        s_Unk0067fc7a = 0U;
        act[0x1ed3U] = 2U;
      }
      break;
    case 2: {
      if (s_Unk0067fc78 != 0U) {
        s_Unk0067fc78 = static_cast<uint16_t>(s_Unk0067fc78 - 1U);
        break;
      }
      const int16_t dx = static_cast<int16_t>(s_Unk0067fc7a * 5U);
      const int16_t x_base = static_cast<int16_t>(rd_f32(act, 0x750U));
      const int16_t x_val = ((static_cast<uint8_t>(s_Unk0067fc7a) & 1U) != 0U)
          ? static_cast<int16_t>(x_base - dx)
          : static_cast<int16_t>(x_base + dx);
      const int16_t y_val = static_cast<int16_t>(rd_f32(act, 0x754U));
      const int16_t z_base = static_cast<int16_t>(rd_f32(act, 0x758U));
      const int16_t z_val = ((static_cast<uint8_t>(s_Unk0067fc7a) & 2U) != 0U)
          ? static_cast<int16_t>(z_base - 0x50)
          : static_cast<int16_t>(z_base - 0x5a);
      wr_i16(ent16, 0U, x_val);
      wr_i16(ent16, 2U, y_val);
      wr_i16(ent16, 4U, z_val);

      void* spawner = cl_ptr32_decode<void>(rd_u32(act, 0x1e88U));
      uint8_t* spawned = static_cast<uint8_t*>(CL_Enemy_Spawn(spawner, 1, ent16));
      const int16_t slot_idx = static_cast<int16_t>(s_Unk0067fc7a);
      if (spawned != nullptr) {
        CL_GLOBAL_PTR(uint32_t, g_Unk0067fd68, 0x0067fd68)[slot_idx] = rd_u32(spawned, 0U);
        spawned[0x1d6U] = 2U;
        spawned[0x1d0U] = 1U;
        CL_Fx_SpawnE047Portal(reinterpret_cast<const float*>(spawned + 0x750U), nullptr);
        CL_Sound_PlayActorCatSe(0x22U, 6, reinterpret_cast<const float*>(spawned + 0x750U), spawned);
        spawned[0x1df9U] = 0U;
        CL_Actor_SetState(spawned, 0x10U);
      }
      const int16_t next_idx = static_cast<int16_t>(slot_idx + 1);
      s_Unk0067fc7a = static_cast<uint16_t>(next_idx);
      s_Unk0067fc78 = 8U;
      if (next_idx > 0xc) {
        act[0x1ed3U] = 0U;
        return static_cast<int32_t>(kBossNext_005c27b0[ret_st]);
      }
      break;
    }
    default:
      break;
  }
  return ret_st;
}

// 0x00442bf0
extern "C" void CL_CDECL CL_Enemy_VA_00442bf0(void* actor) {
  if (menu_slot_u8(0x00ad6384U)[0] != 0U) {
    return;
  }
  uint8_t* act = static_cast<uint8_t*>(actor);
  s_Unk0067fda8 = s_Unk0067fe30;
  s_Unk0067fe30 = static_cast<uint16_t>(static_cast<int16_t>(rd_i8(act, 0x1ed2U)));

  if (act[0x1d9] == 0U) {
    wr_u16(act, 0x1ed6U, 0U);
    act[0x1ed3] = 0U;
    act[0x1ed2] = 0U;
    act[0x1d9] = 1U;
  } else if (act[0x1d9] != 1U) {
    return;
  }

  const uint16_t t = rd_u16(act, 0x1ed6U);
  if (t != 0U) {
    wr_u16(act, 0x1ed6U, static_cast<uint16_t>(t - 1U));
  }

  const int32_t st = static_cast<int32_t>(rd_i8(act, 0x1ed2U));
  int32_t next_st = st;
  switch (st) {
    case 0:
      next_st = step_00442be0(act);
      break;
    case 1: case 7: case 13: case 19:
      next_st = CL_Boss_StepFormationOrderA(act);
      break;
    case 2: case 8: case 14: case 20:
      next_st = CL_Boss_StepMinionSpawnOrder(act);
      break;
    case 3: case 4: case 5: case 9: case 10: case 11:
    case 15: case 16: case 17: case 21: case 22: case 23:
      next_st = static_cast<int32_t>(CL_Boss_SelectNextPhase00442270(act));
      break;
    case 6: case 12: case 18:
      next_st = CL_Unk00442ab0(act);
      break;
    case 24:
      next_st = CL_Boss_StepFormationOrderB(act);
      break;
    case 25:
      next_st = helper_00442750(act);
      break;
    case 26:
      next_st = CL_Boss_CheckMinionPhaseTransition(act);
      break;
    default:
      break;
  }
  act[0x1ed2] = static_cast<uint8_t>(next_st);
}

// 0x00442c80
extern "C" void CL_CDECL CL_Enemy_VA_00442c80(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  const uint16_t cx = static_cast<uint16_t>(rd_u16(act, 0x1e2U) + 1U);
  wr_u16(act, 0x1e2U, cx);

  switch (act[0x1da]) {
    case 0U:
      wr_u16(act, 0x1e2U, 0U);
      act[0x1da] = 1U;
      return;
    case 1U:
      CL_StageCutscene_Start(3U, 0, 0x21U);
      CL_Unk00442e90(act);
      CL_Fx_SpawnAuraSmokeTask00490330(act, 0x208U);
      act[0x1da] = 2U;
      // fallthrough
    case 2U: {
      const float tgt_p[4] = { 50.0f, 0.0f, 40.0f, 1.0f };
      const float rot[4] = {
        0.0f, CL_Vec3_Atan2DeltaXZ(tgt_p, reinterpret_cast<const float*>(act + 0x750U)), 0.0f, 0.0f
      };
      uint8_t* p0 = menu_slot_u8(0x00ad9f28U);
      CL_Player_SpawnAt(p0, tgt_p, rot);
      CL_Squad_Recall(p0, 0U);
      menu_slot_u8(0x00ad2e91U)[0] = 0U;
      if (rd_u16(menu_slot_u8(0x00ada0f6U), 0U) == 0U) {
        CL_Fx_CreateSoulCrest(p0);
      }
      CL_Cpc_SetMotionClip(act, 0x10aU);
      act[0x1da] = 3U;
      return;
    }
    case 3U:
      if (cx == 0x3cU) {
        CL_Sound_PlayActorBoneSe(0x70300U, nullptr, 0, 1U);
      }
      if (rd_u16(act, 0x1e2U) == 0x78U) {
        CL_Pad_SetVibration(0xcd, 0x190, 0x40, 0, 0);
        CL_Sound_PlayActorBoneSe(0x70400U, nullptr, 0, 1U);
      }
      if (rd_u16(act, 0x1e2U) == 0x212U) {
        CL_Sound_PlayActorBoneSe(0x70500U, nullptr, 0, 1U);
        wr_i16(act, 0x1deU, 0x80);
        wr_i16(act, 0x1e0U, 2);
        act[0x1da] = 4U;
      }
      return;
    case 4U: {
      menu_slot_u8(0x00adbd39U)[0] = 1U;
      int16_t fade = static_cast<int16_t>(rd_i16(act, 0x1deU) - rd_i16(act, 0x1e0U));
      if (fade <= 1) {
        fade = 1;
      }
      wr_i16(act, 0x1deU, fade);
      const uint8_t alpha = static_cast<uint8_t>(fade);
      act[0x900] = alpha;
      if (alpha == 1U) {
        act[0x1e10] = 2U;
        act[0x1da] = 5U;
      }
      return;
    }
    default:
      act[0x1e10] = 2U;
      CL_Enemy_FreeAndDrop(act);
      return;
  }
}

// 0x00442ef0
extern "C" void CL_CDECL CL_Enemy_VA_00442ef0(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  wr_u16(act, 0x1e08U, 0xffffU);
  act[0x1df6] = 0U;
  CL_Actor_ResetMotionFields(menu_slot_u8(0x00ad2e58U));
}

// 0x00444080
extern "C" void CL_CDECL CL_Enemy_VA_00444080(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  wr_u16(act, 0x1deU, 0U);
  act[0x1da] = 1U;
  act[0x1df6] = 0U;
  CL_Player_ZeroVel(act);
}

// 0x004440b0
extern "C" void CL_CDECL CL_Enemy_VA_004440b0(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  float* pos = reinterpret_cast<float*>(act + 0x750U);
  const float* tgt = reinterpret_cast<const float*>(act + 0x254U);
  float diff[4];
  CL_Vec4_Sub(diff, tgt, pos);
  diff[1] = 0.0f;
  const float len = CL_Vec3_LengthProxy(diff);
  float step = CL_ClampFloatRange(0.099999994f, 1.0f, len * 0.100000001f);
  if (step > len) {
    step = len;
  }
  float move_vec[4];
  CL_Vec3_NormalizeScaleCopyW(move_vec, diff, step);
  move_vec[1] = 0.0f;
  CL_Vec4_Add(pos, pos, move_vec);

  const float dyaw = (rd_f32(act, 0x278U) - rd_f32(act, 0x744U)) * 0.100000001f;
  wr_f32(act, 0x744U, rd_f32(act, 0x744U) + dyaw);
  if (std::fabs(dyaw) < 0.00174532924f && CL_Vec3_Dist(tgt, pos) < 0.099999994f) {
    wr_f32(act, 0x744U, rd_f32(act, 0x278U));
    CL_Vec4_Copy(pos, tgt);
    CL_Actor_SetState(act, 0U);
  }
}

static inline void tick_004441d0_common(uint8_t* act, uint16_t init_frames) {
  wr_u32(act, 0x284U, rd_u32(menu_slot_u8(0x00ad9f28U), 0U));
  switch (act[0x1da]) {
    case 0U: {
      wr_u16(act, 0x1deU, init_frames);
      act[0x1da] = 1U;
      CL_Cpc_SetMotionClipBlend(act, 0x20cU, 0x14U);
      float floor_out[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
      CL_Stage_EvalFloor(floor_out, reinterpret_cast<const float*>(act + 0x750U));
      CL_FxTask_SpawnExpandRing(act, 0x43480000U, f32_bits(floor_out[3] - 0.5f));
      CL_Sound_PlayActorBoneSe(0x71000U, act, 0, 1U);
      // fallthrough
    }
    case 1U: {
      const uint16_t t = rd_u16(act, 0x1deU);
      if (t != 0U) {
        wr_u16(act, 0x1deU, static_cast<uint16_t>(t - 1U));
        return;
      }
      wr_u16(act, 0x1deU, 0x50U);
      CL_Sound_PlayActorBoneSe(0x70800U, act, 0, 1U);
      act[0x1da] = 2U;
      // fallthrough
    }
    case 2U: {
      const uint16_t t = rd_u16(act, 0x1deU);
      wr_u32(act, 0x284U, 0U);
      if (t == 0U) {
        CL_Actor_SetState(act, 0U);
        return;
      }
      if ((t & 7U) == 0U) {
        const uint8_t* bone = cl_ptr32_decode<const uint8_t>(rd_u32(act, 0x2f0U));
        float pos[4] = { 0.0f, -2.79999995f, -18.0f, 1.0f };
        float dir[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
        if (bone != nullptr) {
          CL_Fx_Vec3TransformCoordMat(pos, reinterpret_cast<const float*>(bone + 0xc0U), pos);
          CL_Vec4_Scale(dir, reinterpret_cast<const float*>(bone + 0xe0U), -1.0f);
        }
        uint32_t pos_u32[4];
        uint32_t dir_u32[4];
        std::memcpy(pos_u32, pos, 16U);
        std::memcpy(dir_u32, dir, 16U);
        CL_Proj_SpawnBallisticTrailDir(
            reinterpret_cast<uint32_t*>(act), 0x11, pos_u32, dir_u32);
      }
      wr_u16(act, 0x1deU, static_cast<uint16_t>(t - 1U));
      return;
    }
    default:
      return;
  }
}

// 0x004441d0
extern "C" void CL_CDECL CL_Enemy_VA_004441d0(void* actor) {
  tick_004441d0_common(static_cast<uint8_t*>(actor), 0x1eU);
}

// 0x00444340
extern "C" void CL_CDECL CL_Enemy_VA_00444340(void* actor) {
  tick_004441d0_common(static_cast<uint8_t*>(actor), 0x2cU);
}

// 0x004444b0
extern "C" void CL_CDECL CL_Enemy_VA_004444b0(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  switch (act[0x1da]) {
    case 0U: {
      wr_u16(act, 0x1deU, 0x1eU);
      act[0x1da] = 1U;
      float floor_out[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
      CL_Stage_EvalFloor(floor_out, reinterpret_cast<const float*>(act + 0x750U));
      CL_FxTask_SpawnExpandRing(act, 0x43aa8000U, f32_bits(floor_out[3] - 2.0f));
      CL_Sound_PlayActorBoneSe(0x71000U, act, 0, 1U);
      // fallthrough
    }
    case 1U: {
      const uint16_t t = rd_u16(act, 0x1deU);
      if (t != 0U) {
        wr_u16(act, 0x1deU, static_cast<uint16_t>(t - 1U));
        return;
      }
      wr_u16(act, 0x1deU, 0x3cU);
      CL_Sound_PlayActorBoneSe(0x70800U, act, 0, 1U);
      act[0x1da] = 2U;
      // fallthrough
    }
    case 2U: {
      const uint16_t t = rd_u16(act, 0x1deU);
      wr_u32(act, 0x284U, 0U);
      if (t == 0U) {
        CL_Actor_SetState(act, 0U);
        return;
      }
      if ((t & 7U) == 0U) {
        CL_Proj_SpawnBallisticTrailTarget(reinterpret_cast<uint32_t*>(act), 0x33);
      }
      wr_u16(act, 0x1deU, static_cast<uint16_t>(t - 1U));
      return;
    }
    default:
      return;
  }
}

// ============================================================================
// R6-A2: Main ticks 0x00436950, 0x00436c40, 0x00437790, 0x00439e00,
//        0x0043ac60, 0x00440300, 0x00441f00, 0x00443080
// ============================================================================

extern "C" void     CL_CDECL CL_Enemy_TickFootworkAttach00436af0(void* actor_ptr);             // 0x00436af0
extern "C" void     CL_CDECL CL_Boss_AllocFlkSpawner(void* actor, int32_t slot);               // 0x0043c330
extern "C" void     CL_CDECL CL_Actor_SetSequenceNo(void* actor, int8_t seq);                  // 0x0043c400
extern "C" void     CL_CDECL CL_Unk0043c740(void* actor);                                      // 0x0043c740
extern "C" void     CL_CDECL CL_Unk0043d840(void);                                             // 0x0043d840
extern "C" void     CL_CDECL CL_Boss_TickAmbientSeTimers(void* actor);                         // 0x00441fd0
extern "C" void     CL_CDECL CL_Unk00442070(int32_t val);                                      // 0x00442070
extern "C" void     CL_CDECL CL_Enemy_TickCore_004779e0(uint8_t* act);                         // 0x004779e0
extern "C" void     CL_CDECL CL_Enemy_SetBoneHitFlash004789f0(uint8_t* act, const int8_t* bones, uint8_t alpha); // 0x004789f0
extern "C" void     CL_CDECL CL_Fx_SpawnExpandingRingTask0048e2d0(const uint32_t* pos4, uint32_t param_2); // 0x0048e2d0
extern "C" void     CL_CDECL CL_Proj_SpawnPulseRing(const uint32_t* owner);                    // 0x004adf60
extern "C" void     CL_CDECL CL_Fx_SpawnShockwaveWaveAPosVel(const uint32_t* owner, const void* pos4, const void* vel4, int16_t mode_ce); // 0x004b0e00
extern "C" void     CL_CDECL CL_Fx_SpawnShockwaveFan5(const uint32_t* owner, float speed, uint8_t grp, uint16_t slot_id); // 0x004b1290
extern "C" uint32_t CL_CDECL CL_Fx_SpawnDebrisBurst32Task(const uint32_t* owner, const void* pos, uint32_t param_3); // 0x004bb9e0
extern "C" void     CL_CDECL CL_Proj_TickFlareLaserBeam(void* proj);                           // 0x004cab40
extern "C" void     CL_CDECL CL_Proj_TickFlareLaserBeamDrawOnly(void* proj);                   // 0x004cd890
extern "C" void     CL_CDECL CL_NoOp_00405ba0(void);                                           // 0x00405ba0
extern "C" void     CL_CDECL CL_Cam_AddShakeActorPos(void* actor, float amp, int32_t dur);     // 0x004e7af0
extern "C" void     CL_CDECL CL_Fx_Vec3TransformCoordMat(float* out4, const float* m, const float* v4); // 0x004eb300
extern "C" float    CL_CDECL CL_Vec3_NegXZAtan2(const float* v);                               // 0x004eb500
extern "C" float    CL_CDECL CL_FloatMax(float a, float b);                                    // 0x004ebf70
extern "C" int32_t  CL_CDECL CL_Math_Imin(int32_t a, int32_t b);                               // 0x004ebfb0
extern "C" int32_t  CL_CDECL CL_Math_Imax(int32_t a, int32_t b);                               // 0x004ebfc0
extern "C" void*    CL_CDECL CL_VfsPool_Alloc(uint32_t size, int32_t pool_id);                 // 0x004ef540
extern "C" void     CL_CDECL CL_Color_LerpRgba(float* out, const float* c0, const float* c1, float t); // 0x004f6c60
extern "C" uint32_t CL_CDECL CL_Rand16(void);                                                  // 0x004facd0
extern "C" void     CL_CDECL CL_TempMat_Load(const void* src);                                 // 0x004fcd50
extern "C" void     CL_CDECL CL_Vec4_SubProxy(float* out, const float* a, const float* b);     // 0x004fd040
extern "C" void     CL_CDECL CL_TempMat_TransformVec3Mat(float* out4, const float* in3);       // 0x004fd0a0
extern "C" int32_t  CL_CDECL CL_Stage_CheckWall(float* out_pos, const float* pos_orig, const float* pos_target, const float* wall_params); // 0x00503fb0
extern "C" void*    CL_CDECL CL_WaveSpawner_Alloc(void);                                       // 0x00506e20
extern "C" void     CL_CDECL CL_WaveSpawner_CheckRelease(void* spawner);                       // 0x00507a30
extern "C" void     CL_CDECL CL_Mat4_Identity(float* out);                                     // 0x00543ce0
extern "C" void     CL_CDECL CL_Vec4_Copy(void* dst, const void* src);                         // 0x005440c0
extern "C" void     CL_CDECL CL_Vec4_Add(float* out, const float* a, const float* b);          // 0x005440e0

namespace {

// 0x00591820..0x0059189f (32 dwords = 4 spheres)
static const uint32_t kSpheres_00591820[32] = {
  0x41300000U, 0xc2480000U, 0x00000000U, 0x497423f0U, 0x00000000U, 0xc2480000U, 0x00000000U, 0x00000000U,
  0x41700000U, 0xc1700000U, 0x00000000U, 0x497423f0U, 0x00000000U, 0xc3160000U, 0x00000000U, 0x00000000U,
  0x41300000U, 0xc2480000U, 0x00000000U, 0x497423f0U, 0x00000000U, 0xc2c80000U, 0x00000000U, 0x00000000U,
  0x41200000U, 0xc2480000U, 0x00000000U, 0x497423f0U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

// 0x005918c8..0x00591987 (48 dwords = 6 spheres)
static const uint32_t kSpheres_005918c8[48] = {
  0x3f800000U, 0xc0400000U, 0x40400000U, 0x47c34f80U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000019U,
  0x3f800000U, 0xc0400000U, 0x40400000U, 0x47c34f80U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000015U,
  0x3f800000U, 0xc0400000U, 0x40400000U, 0x47c34f80U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000020U,
  0x3f800000U, 0xc0400000U, 0x40400000U, 0x47c34f80U, 0x00000000U, 0x00000000U, 0x00000000U, 0x0000001dU,
  0x3f800000U, 0xc0400000U, 0x40400000U, 0x47c34f80U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000005U,
  0x40400000U, 0xc0800000U, 0x40800000U, 0x47c34f80U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000003U,
};

// 0x005919d8..0x00591a97 (48 dwords = 6 spheres)
static const uint32_t kSpheres_005919d8[48] = {
  0x41800000U, 0xc2000000U, 0xc1400000U, 0x497423f0U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
  0x40800000U, 0xc1300000U, 0x40a00000U, 0x497423f0U, 0x00000000U, 0x00000000U, 0x00000000U, 0x0000000aU,
  0x40800000U, 0xc1300000U, 0x40a00000U, 0x497423f0U, 0x00000000U, 0x00000000U, 0x00000000U, 0x0000000eU,
  0x40800000U, 0xc1300000U, 0x40a00000U, 0x497423f0U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000013U,
  0x40800000U, 0xc1300000U, 0x40a00000U, 0x497423f0U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000017U,
  0x40a00000U, 0xc0c00000U, 0x40e00000U, 0x497423f0U, 0x00000000U, 0x3f19999aU, 0xc0e00000U, 0x00000005U,
};

// 0x0067f1a8..0x0067f267 (B003 hit spheres)
static uint32_t s_B003Spheres_0067f1a8[48] = {};

// 0x0067d9dc..0x0067da0b (12 saved bone draw-hook dwords in 0x00434c80)
static uint32_t s_Unk0067d9dc[12] = {};

// 0x0067e798..0x0067e8df (Delacroix boss phase state & portal queue)
static float    s_Unk0067e798[4] = {};
static int16_t  s_Unk0067e7ac[16] = {};
static int16_t  s_Unk0067e7d4 = 0;
static float    s_Unk0067e7d8[16][4] = {};
static int32_t  s_Unk0067e8d8 = 0;
static int32_t  s_Unk0067e8dc = 0;

// 0x0067e8f4..0x0067e8fb, 0x0067e980 (B002 slot 0x12 beam/SE state)
static void*    s_Unk0067e8f4 = nullptr;
static int16_t  s_Unk0067e8f8 = 0;
static uint16_t s_Unk0067e8fa = 0U;
static int32_t  s_Unk0067e980 = 0;

// 0x005c2328..0x005c23b7 (B002 laser anchor & endpoint vec4s)
static const float kB002Pt_005c2328[4] = {  64.0f,  0.0f,  64.0f, 0.0f };
static const float kB002Pt_005c2338[4] = {  80.0f, -1.0f, 164.0f, 0.0f };
static const float kB002Pt_005c2348[4] = {  80.0f, -1.0f, -36.0f, 0.0f };
static const float kB002Pt_005c2358[4] = {  48.0f, -1.0f, -36.0f, 0.0f };
static const float kB002Pt_005c2368[4] = {  48.0f, -1.0f, 164.0f, 0.0f };
static const float kB002Pt_005c2378[4] = { 134.0f, -1.0f, 134.0f, 0.0f };
static const float kB002Pt_005c2388[4] = { 134.0f, -1.0f,  -6.0f, 0.0f };
static const float kB002Pt_005c2398[4] = {  -6.0f, -1.0f,  -6.0f, 0.0f };
static const float kB002Pt_005c23a8[4] = {  -6.0f, -1.0f, 134.0f, 0.0f };

// 0x0067fc98..0x0067fd67 (4 x 0x38-byte B005 crawling-minion slots; base at 0x67fc88, pos at +0x10 = 0x67fc98)
struct B005CrawlerSlot {
  float   prev_pos[4]; // -0x10 from esi
  float   pos[4];      // +0x00 (esi)
  float   vel[4];      // +0x10
  int16_t max_life;    // +0x20
  int16_t life;        // +0x22 (0x67fcba + i*0x38)
  int16_t delay;       // +0x24
  int16_t pad;         // +0x26
};
static B005CrawlerSlot s_B005Crawlers_0067fc88[4] = {};

// 0x0067fdb0..0x0067fe2f (8 x 0x10-byte B005 portal spawn slots)
struct B005PortalSlot {
  float   pos[3];  // +0x00..+0x0b
  int16_t state;   // +0x0c (0x67fdbc + i*0x10)
  int16_t timer;   // +0x0e (0x67fdbe + i*0x10)
};
static B005PortalSlot s_B005Portals_0067fdb0[8] = {};

// 0x00436d30 (bounds 0x00436d30..0x00436d74)
static void cl_init_00436d30(uint8_t* p) {
  std::memset(p, 0, 0x1cU);                                              // 0x00436d35..0x00436d5b
  CL_Mat4_Identity(reinterpret_cast<float*>(p + 0x1cU));                 // 0x00436d62
  CL_Mat4_Identity(reinterpret_cast<float*>(p + 0x5cU));                 // 0x00436d6b
}

// 0x00437860 (bounds 0x00437860..0x0043788d)
static void cl_init_00437860(uint8_t* p) {
  std::memset(p, 0, 0x1cU);                                              // 0x00437864..0x0043788a
}

// 0x00434c80 (bounds 0x00434c80..0x00434cc0)
static void cl_b001_init_cape_00434c80(uint8_t* act) {
  // 0x00434860 initializes Delacroix's cloth rig (0x004348da -> 0x004f2380, 0x004348fb -> 0x004f2620,
  // 0x00434910 -> 0x004f2cc0) and sets [0x0067da14] = 1.
  CL_GLOBAL_VAR(uint32_t, g_Unk0067da14, 0x0067da14) = 1U;               // 0x0043492a
  for (uint32_t i = 0U; i < 12U; ++i) {                                  // 0x00434c8f..0x00434cbc
    uint8_t* bone = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x2fcU + i * 4U));
    if (bone != nullptr) {
      s_Unk0067d9dc[i] = rd_u32(bone, 0x6e0U);                           // 0x00434cad..0x00434cb3
      wr_u32(bone, 0x6e0U, 0U);                                          // 0x00434cb6
    }
  }
}

// 0x0043a420 (bounds 0x0043a420..0x0043a43f)
static void cl_b001_reset_portals_0043a420(void) {
  s_Unk0067e7d4 = 4;                                                     // 0x0043a421
  CL_GLOBAL_VAR(int32_t, g_Unk0067e748, 0x0067e748) = 0;                 // 0x00436e20
  for (int i = 0; i < 16; ++i) s_Unk0067e7ac[i] = -1;                    // 0x0043a42f..0x0043a43c
}

// 0x0043a660 (bounds 0x0043a660..0x0043a6c5)
static void cl_b001_queue_portal_0043a660(const float* pos4) {
  for (int i = 0; i < 16; ++i) {                                         // 0x0043a662..0x0043a676
    if (s_Unk0067e7ac[i] < 0) {
      if (s_Unk0067e7d4 > 0) {
        s_Unk0067e7d4 = static_cast<int16_t>(s_Unk0067e7d4 - 1);
      } else {
        s_Unk0067e7d4 = 4;
      }
      std::memcpy(s_Unk0067e7d8[i], pos4, 16U);                          // 0x0043a69f..0x0043a6c2
      s_Unk0067e7ac[i] = 0x14;                                           // 0x0043a6b7
      return;
    }
  }
}

// 0x0043a380 (bounds 0x0043a380..0x0043a3de)
static void cl_b001_clamp_height_0043a380(uint8_t* act) {
  const float min_y = CL_FloatMin(kCenter5c2014[1], rd_f32(act, 0x240U)); // 0x0043a393
  if (min_y < rd_f32(act, 0x754U)) {                                     // 0x0043a398..0x0043a3a6
    wr_f32(act, 0x754U, min_y);
  }
  if (rd_f32(act, 0x754U) - kCenter5c2014[1] > -2.0f) {                  // 0x0043a3b2..0x0043a3c9
    wr_f32(act, 0x754U, rd_f32(act, 0x754U) - 0.1f);                     // 0x0043a3cb..0x0043a3d7
  }
}

// 0x0043a3e0 (bounds 0x0043a3e0..0x0043a417)
static int32_t cl_b001_count_sub_actors_0043a3e0(uint8_t* act) {
  int32_t alive = 0;
  for (uint32_t i = 0U; i < 16U; ++i) {                                  // 0x0043a3ef..0x0043a410
    const uint32_t h = rd_u32(act, 0x1ed4U + i * 4U);
    if (CL_Handle_Resolve(h) != nullptr) {                               // 0x0043a3f7
      ++alive;
    } else {
      wr_u32(act, 0x1ed4U + i * 4U, 0U);                                 // 0x0043a406
    }
  }
  return alive;
}

// 0x00439c40 (bounds 0x00439c40..0x00439dff)
static void cl_b001_tick_hit_react_00439c40(uint8_t* act) {
  if (rd_i16(act, 0x1e0cU) <= 0) return;                                 // 0x00439c4b..0x00439c52
  const uint8_t st = act[0x1df7U];
  const uint8_t sub = act[0x1df9U];
  if (st == 0x10U && (sub == 0x18U || sub == 0x19U || sub == 0x1aU)) {   // 0x00439c60..0x00439c74
    if (static_cast<int8_t>(act[0x1eb2U]) <= 10) return;                 // 0x00439c76
    wr_i16(act, 0x1ebcU, static_cast<int16_t>(rd_i16(act, 0x1ebcU) + 1)); // 0x00439c82
  } else {
    wr_u16(act, 0x1ebcU, 0U);                                            // 0x00439c8b
  }
  if (static_cast<int8_t>(act[0x1eb2U]) <= 10) return;                   // 0x00439c92
  act[0x1eb2U] = 0U;                                                     // 0x00439c9e
  const int16_t hp = rd_i16(act, 0x1e0cU);                               // 0x00439ca4
  const int16_t prev_hp = rd_i16(act, 0x1ebaU);
  if ((hp < 0x1770 && prev_hp > 0x1770) ||
      (hp < 0x0fa0 && prev_hp > 0x0fa0) ||
      (hp < 0x07d0 && prev_hp > 0x07d0)) {                               // 0x00439cab..0x00439cdc
    act[0x1df9U] = 0x19U;                                                // 0x00439ce1
    CL_Actor_SetState(act, 0x10U);                                       // 0x00439ce8
    act[0x1eb2U] = 0U;
    return;
  }
  const int16_t hits = rd_i16(act, 0x1ebcU);                             // 0x00439cfc
  if (hits > 0x1e || (hits > 5 && CL_Fx_RandMod(4) != 0U)) {             // 0x00439d03..0x00439d1b
    if (static_cast<int8_t>(act[0x1eb0U]) == 1) {                        // 0x00439d6a..0x00439d72
      float diff[4]{};
      CL_Vec4_Sub(diff, reinterpret_cast<const float*>(menu_slot_u8(0x00ada678U)),
                  reinterpret_cast<const float*>(act + 0x750U));         // 0x00439d85
      wr_f32(act, 0x744U, CL_Vec3_NegXZAtan2(diff));                     // 0x00439d8f
      if (CL_Fx_RandMod(4) == 1U) {                                      // 0x00439d9c..0x00439da7
        act[0x1df9U] = 6U;                                               // 0x00439da9
      } else {
        static const uint8_t kSubs[3] = { 0x0cU, 0x0dU, 0x0eU };
        act[0x1df9U] = kSubs[CL_Fx_RandMod(2) & 1U];                     // 0x00439dc9..0x00439dd5
      }
      act[0x1eb5U] = 0x14U;                                              // 0x00439dde
      CL_Actor_SetState(act, 0x10U);                                     // 0x00439de5
    }
    wr_u16(act, 0x1ebcU, 0U);                                            // 0x00439ded
    act[0x1eb2U] = 0U;
    return;
  }
  const int8_t mode = static_cast<int8_t>(act[0x1eb0U]);                 // 0x00439d1d
  if (mode == 1) {
    act[0x1df9U] = 0x18U;                                                // 0x00439d4f
    CL_Actor_SetState(act, 0x10U);                                       // 0x00439d56
  } else if (mode == 2) {
    act[0x1df9U] = 0x1aU;                                                // 0x00439d31
    CL_Actor_SetState(act, 0x10U);                                       // 0x00439d38
  }
  act[0x1eb2U] = 0U;
}

// 0x0043a440 (bounds 0x0043a440..0x0043a656)
static void cl_b001_tick_portals_0043a440(uint8_t* act) {
  uint8_t ent16[16]{};
  wr_u16(ent16, 6U, 0x0cU);                                              // 0x0043a45c
  for (int i = 0; i < 16; ++i) {                                         // 0x0043a490..0x0043a535
    if (s_Unk0067e7ac[i] > 0 && CL_GLOBAL_VAR(int32_t, g_Unk0067e748, 0x0067e748) < 0x0e) { // 0x0043a499 -> 0x00436e50
      s_Unk0067e7ac[i] = static_cast<int16_t>(s_Unk0067e7ac[i] - 1);
      if (s_Unk0067e7ac[i] == 0) {
        wr_i16(ent16, 0U, static_cast<int16_t>(static_cast<int32_t>(s_Unk0067e7d8[i][0])));
        wr_i16(ent16, 2U, static_cast<int16_t>(static_cast<int32_t>(s_Unk0067e7d8[i][1])));
        wr_i16(ent16, 4U, static_cast<int16_t>(static_cast<int32_t>(s_Unk0067e7d8[i][2])));
        uint8_t* sp = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x1e90U));    // 0x0043a4d0
        uint8_t* sub = static_cast<uint8_t*>(CL_Enemy_Spawn(sp, 1, ent16)); // 0x0043a4e3
        CL_GLOBAL_VAR(int32_t, g_Unk0067e748, 0x0067e748) += 1;          // 0x00436e30
        if (sub != nullptr) {
          sub[0x1d6U]  = 2U;                                             // 0x0043a4f9
          sub[0x1d0U]  = 1U;                                             // 0x0043a500
          sub[0x1df9U] = 6U;                                             // 0x0043a507
          CL_Actor_SetState(sub, 0x10U);                                 // 0x0043a50e
          wr_u32(sub, 0x284U, rd_u32(act, 0x284U));                      // 0x0043a51c
        }
        s_Unk0067e7ac[i] = -1;                                           // 0x0043a522
      }
    }
  }
  const uint16_t t0 = rd_u16(act, 0x1ed0U);                              // 0x0043a53b
  if (t0 == 0U) return;
  wr_u16(act, 0x1ed0U, static_cast<uint16_t>(t0 - 1U));                  // 0x0043a54c
  const uint16_t t1 = rd_u16(act, 0x1ed2U);                              // 0x0043a553
  if (t1 != 0U) {
    wr_u16(act, 0x1ed2U, static_cast<uint16_t>(t1 - 1U));                // 0x0043a561
    return;
  }
  const uint8_t* tgt = static_cast<const uint8_t*>(CL_Handle_Resolve(rd_u32(act, 0x284U))); // 0x0043a576
  if (tgt == nullptr) return;
  float pos[4]{};
  std::memcpy(pos, tgt + 0x750U, 16U);                                   // 0x0043a590..0x0043a5b1
  CL_Fx_RandJitterPos(pos, pos, 8.0f);                                   // 0x0043a5b5
  const float* anchor = reinterpret_cast<const float*>(act + 0x1ec0U);
  if (CL_Vec3_Dist(pos, anchor) > 55.0f) {                               // 0x0043a5c6..0x0043a5d9
    float dir[4]{};
    CL_Vec4_Sub(dir, pos, anchor);                                       // 0x0043a5e6
    CL_Vec3_NormalizeScaleCopyW(dir, dir, 55.0f);                        // 0x0043a5fa
    CL_Vec4_Add(pos, dir, anchor);                                       // 0x0043a60a
  }
  float fl[4]{};
  (void)CL_Stage_EvalFloor(fl, pos);                                     // 0x0043a61c
  pos[1] = fl[3];                                                        // 0x0043a62a
  cl_b001_queue_portal_0043a660(pos);                                    // 0x0043a62e
  wr_u16(act, 0x1ed2U, (s_Unk0067e7d4 != 0) ? 6U : 0x14U);               // 0x0043a633..0x0043a648
}

// 0x0043a6d0 (bounds 0x0043a6d0..0x0043a7e5)
static void cl_b001_set_warp_dst_0043a6d0(uint8_t* act, int32_t mode) {
  if (mode != 0) {
    std::memcpy(s_Unk0067e798, act + 0x750U, 16U);
    s_Unk0067e798[1] = kCenter5c2014[1] - 20.0f;
    return;
  }
  if (menu_slot_u8(0x00ad9b40U)[0] == 0x1eU) {
    std::memcpy(s_Unk0067e798, kCenter5c2014, 16U);
    s_Unk0067e798[1] = kCenter5c2014[1] - 20.0f;
    return;
  }
  const float* p0_pos = reinterpret_cast<const float*>(menu_slot_u8(0x00ada678U));
  if (CL_Vec3_Dist3D(s_Unk0067e798, p0_pos) < 30.0f) {
    std::memcpy(s_Unk0067e798, act + 0x750U, 16U);
    s_Unk0067e798[1] = kCenter5c2014[1] - 20.0f;
    return;
  }
  CL_Fx_RandJitterPos(s_Unk0067e798, p0_pos, 30.0f);
  s_Unk0067e798[1] = kCenter5c2014[1] - 20.0f;
}

// 0x0043ae30 (bounds 0x0043ae30..0x0043ae87)
static void cl_b002_tick_se_0043ae30(uint8_t* act) {
  if (rd_i16(act, 0x1e0cU) <= 0) return;                                 // 0x0043ae34..0x0043ae3c
  s_Unk0067e8f8 = static_cast<int16_t>(s_Unk0067e8f8 - 1);               // 0x0043ae45
  if (s_Unk0067e8f8 > 0) return;                                         // 0x0043ae51
  const uint32_t se = (s_Unk0067e8fa != 0U) ? 0x70100U : 0x70000U;       // 0x0043ae58..0x0043ae68
  CL_Sound_PlayActorBoneSe(se, act, 0, 1U);                              // 0x0043ae6e
  s_Unk0067e8fa ^= 1U;                                                   // 0x0043ae76
  s_Unk0067e8f8 = 0x12c;                                                 // 0x0043ae7e
}

// 0x0043ae90 (bounds 0x0043ae90..0x0043ae9e)
static void cl_b002_reset_se_0043ae90(void) {
  s_Unk0067e8f8 = 0;
  s_Unk0067e8fa = 0U;
}

// 0x0043aea0 (bounds 0x0043aea0..0x0043aeca)
static void cl_b002_init_work_0043aea0(uint8_t* act) {
  uint8_t* w = act + 0x1e88U;
  std::memset(w, 0, 0x28U);                                              // 0x0043aea5..0x0043aeb4
  wr_u32(w, 0x0cU, 0x3fc90fdbU);                                         // 0x0043aebc (pi/2)
  wr_u32(w, 0x14U, 0x3fc90fdbU);                                         // 0x0043aebf (pi/2)
}

// 0x0043aed0 (bounds 0x0043aed0..0x0043aeec)
static void cl_b002_init_beam_timer_0043aed0(uint8_t* act) {
  wr_u16(act, 0x1ea8U, 0xc8U);                                           // 0x0043aed6
  wr_u16(act, 0x1eaaU, 0U);                                              // 0x0043aedf
  s_Unk0067e8f4 = nullptr;                                               // 0x0043aee6
}

// 0x004cab00 (bounds 0x004cab00..0x004cab3b)
static float CL_CDECL cl_beam_yaw_004cab00(void* proj_v, void* tgt_v) {
  uint8_t* proj = static_cast<uint8_t*>(proj_v);
  uint8_t* tgt = static_cast<uint8_t*>(tgt_v);
  float v[4]{};
  CL_Vec3_Sub(v, reinterpret_cast<const float*>(tgt + 0x750U),
              reinterpret_cast<const float*>(proj + 0xad4U));
  return std::atan2(-v[0], -v[2]);
}

// 0x004ca990 (bounds 0x004ca990..0x004caafc)
static void* cl_spawn_flare_beam_004ca990(uint8_t* owner, const float* p0, const float* p1, uint32_t p4, uint32_t p5) {
  uint8_t* t = static_cast<uint8_t*>(CL_Actor_AllocProjectile(rd_u32(owner, 0U), owner[0x20U], 0xb98U, 0U, 0U));
  if (t == nullptr) return nullptr;
  uint8_t* body = t + 0x1f4U;
  wr_u32(t, 0x1c4U, cl_ptr32_encode(reinterpret_cast<const void*>(&CL_Proj_TickFlareLaserBeam)));
  wr_u32(t, 0x1e8U, cl_ptr32_encode(reinterpret_cast<const void*>(&CL_Proj_TickFlareLaserBeamDrawOnly)));
  t[0x1d8U] = 0U;
  wr_u32(t, 0x1e4U, cl_ptr32_encode(reinterpret_cast<const void*>(&cl_beam_yaw_004cab00)));
  uint8_t* hb = body + 0xb8cU;
  wr_u32(hb, 0U, 0U);
  wr_u32(hb, 4U, 0x080000c4U);
  for (uint32_t i = 0U; i < 8U; ++i) {
    CL_Mat4_Identity(reinterpret_cast<float*>(body + i * 0x40U));
    CL_Actor_ResetOrbBuf(reinterpret_cast<uint32_t*>(body + 0xa8cU + i * 0x20U));
  }
  wr_u32(hb, 0U, cl_ptr32_encode(body + 0xa8cU));
  CL_Actor_ResetCombatFlags(t, owner[0x20U]);
  CL_Hitbox_EnableAtkSlot(t, reinterpret_cast<const uint32_t*>(hb), 1, 0);
  wr_u32(body, 0x8c0U, p4);
  CL_Vec4_Copy(body + 0x8d0U, p0);
  CL_Vec4_Copy(body + 0x8e0U, p1);
  wr_u32(body, 0x8ccU, 0U);
  wr_u16(body, 0xa70U, 0U);
  wr_u16(body, 0xa72U, 1U);
  wr_u16(body, 0xa74U, 2U);
  wr_u16(body, 0xa76U, 0U);
  wr_u16(body, 0xa78U, 0U);
  wr_u16(body, 0xa7aU, 0U);
  wr_u32(body, 0xa7cU, p5);
  wr_u32(body, 0xa80U, 8U);
  wr_u32(body, 0xa84U, 8U);
  wr_u32(body, 0x8c4U, 0U);
  wr_u32(body, 0xa88U, 0U);
  return t;
}

static void CL_CDECL cl_fx_oneshot_free_tick(void* task_v) {
  CL_FxTask_FreeRaw(task_v);
}

// 0x00490e00 (bounds 0x00490e00..0x00490e78; B005 slam shockwave pillar FX task)
static void cl_fx_spawn_00490e00(const float* pos4, uint32_t owner_h) {
  uint8_t* t = static_cast<uint8_t*>(CL_FxTask_AllocRaw(-1, 1, 0xf1U));  // 0x00490e0a
  if (t == nullptr) return;
  wr_u32(t, 0x00U, cl_ptr32_encode(reinterpret_cast<const void*>(&cl_fx_oneshot_free_tick)));
  wr_u32(t, 0x04U, cl_ptr32_encode(reinterpret_cast<const void*>(&CL_FxCleanup_FreeWork2)));
  void* work = CL_VfsPool_Alloc(0x2420U, 2);                             // 0x00490e2c
  wr_u32(t, 0xecU, cl_ptr32_encode(work));
  if (work == nullptr) {
    CL_FxTask_FreeRaw(t);
    return;
  }
  if (pos4 != nullptr) {
    std::memcpy(t + 0x30U, pos4, 16U);                                   // 0x00490e50..0x00490e6d
  }
  wr_u32(t, 0xd0U, owner_h);                                             // 0x00490e67
  wr_f32(t, 0x3cU, 1.0f);                                                // 0x00490e70
}

// 0x00494560 (bounds 0x00494560..0x004945bc; B005 crawler burst FX task)
static void cl_fx_spawn_00494560(uint32_t owner_h, uint16_t dur) {
  uint8_t* t = static_cast<uint8_t*>(CL_FxTask_AllocRaw(-1, 1, 0xf0U));  // 0x0049456a
  if (t == nullptr) return;
  wr_u32(t, 0x00U, cl_ptr32_encode(reinterpret_cast<const void*>(&cl_fx_oneshot_free_tick)));
  wr_u32(t, 0x04U, cl_ptr32_encode(reinterpret_cast<const void*>(&CL_FxCleanup_FreeWork2)));
  uint8_t* work = static_cast<uint8_t*>(CL_VfsPool_Alloc(0x2a78U, 2));   // 0x0049458c
  wr_u32(t, 0xecU, cl_ptr32_encode(work));
  if (work == nullptr) {
    CL_FxTask_FreeRaw(t);
    return;
  }
  wr_u32(work, 0x14U, owner_h);                                          // 0x004945ad
  wr_u16(work, 0x00U, dur);                                              // 0x004945b4
  wr_u16(work, 0x02U, dur);                                              // 0x004945b7
}

// 0x004a6780 (bounds 0x004a6780..0x004a6835; B005 slam ring FX task)
static void cl_fx_spawn_004a6780(const float* pos4) {
  uint8_t* t = static_cast<uint8_t*>(CL_FxTask_AllocRaw(-1, 1, 0x44U));  // 0x004a6787
  if (t == nullptr) return;
  wr_u32(t, 0x00U, cl_ptr32_encode(reinterpret_cast<const void*>(&cl_fx_oneshot_free_tick)));
  wr_u32(t, 0x04U, cl_ptr32_encode(reinterpret_cast<const void*>(&CL_FxCleanup_FreeWork2)));
  void* work = CL_VfsPool_Alloc(0x3020U, 2);
  wr_u32(t, 0xecU, cl_ptr32_encode(work));
  if (work == nullptr) {
    CL_FxTask_FreeRaw(t);
    return;
  }
  if (pos4 != nullptr) {
    std::memcpy(t + 0x30U, pos4, 16U);
  }
  wr_f32(t, 0x3cU, 1.0f);
}

// 0x004a6910 (bounds 0x004a6910..0x004a6a89; B002 beam impact FX task)
static void cl_fx_spawn_004a6910(uint8_t* act, const float* pos4, const float* dir4) {
  (void)act;
  (void)dir4;
  uint8_t* t = static_cast<uint8_t*>(CL_FxTask_AllocRaw(-1, 1, 0x44U));
  if (t == nullptr) return;
  wr_u32(t, 0x00U, cl_ptr32_encode(reinterpret_cast<const void*>(&cl_fx_oneshot_free_tick)));
  wr_u32(t, 0x04U, cl_ptr32_encode(reinterpret_cast<const void*>(&CL_FxCleanup_FreeWork2)));
  if (pos4 != nullptr) {
    std::memcpy(t + 0x30U, pos4, 16U);
  }
  wr_f32(t, 0x3cU, 1.0f);
}

// 0x0043aef0 (bounds 0x0043aef0..0x0043b4f8, B002 laser/beam pattern controller)
static void cl_b002_tick_beams_0043aef0(uint8_t* act) {
  const float* mat = reinterpret_cast<const float*>(act + 0x7f0U);
  float src_l[4]{}, src_r[4]{};
  const float off_l[4] = { -15.0f, -155.0f, -13.0f, 1.0f };
  const float off_r[4] = {  15.0f, -155.0f, -13.0f, 1.0f };
  CL_Fx_Vec3TransformCoordMat(src_l, mat, off_l);                        // 0x0043af2b
  CL_Fx_Vec3TransformCoordMat(src_r, mat, off_r);                        // 0x0043af5b

  uint16_t wait = rd_u16(act, 0x1ea8U);                                  // 0x0043af60
  if (wait != 0U) {
    wait = static_cast<uint16_t>(wait - 1U);
    wr_u16(act, 0x1ea8U, wait);
    if (wait == 0U) {
      s_Unk0067e980 = 0;                                                 // 0x0043af83
    }
    return;
  }
  const float u = static_cast<float>(s_Unk0067e980) * 0.008333333768f;   // 0x0043af8f..0x0043af9c
  const float t = u * u * u * u * u * u;                                 // 0x0043afa5..0x0043afb1
  const int16_t phase = rd_i16(act, 0x1eaaU);
  auto run_beam_phase = [&](const float* orig, const float* p_a, const float* p_b,
                            int16_t wave_mode, int16_t next_phase, uint16_t next_wait,
                            uint32_t start_se, uint32_t end_se) {
    if (s_Unk0067e980 == 0) {
      s_Unk0067e8f4 = cl_spawn_flare_beam_004ca990(act, orig, kB002Pt_005c2328, 0U, 8U);
      if (s_Unk0067e8f4 != nullptr) {
        CL_Unk004ca920(s_Unk0067e8f4, orig, kB002Pt_005c2328, 0);
      }
      s_Unk0067e980 += 1;
      CL_Sound_PlayActorBoneSe(start_se, act, 0, 1U);
      return;
    }
    float cur[4]{};
    CL_Color_LerpRgba(cur, p_a, p_b, t);
    const int32_t prev = s_Unk0067e980;
    s_Unk0067e980 = prev + 1;
    if (prev < 0x78) {
      if (s_Unk0067e8f4 != nullptr) {
        CL_Unk004ca920(s_Unk0067e8f4, orig, cur, 0);
      }
      return;
    }
    float dir[4]{};
    CL_Vec4_Sub(dir, p_a, p_b);
    CL_Vec3_NormalizeScaleCopyW(dir, dir, 9.4f);                         // 0x41166666
    cl_fx_spawn_004a6910(act, p_b, dir);                                 // 0x0043b063/0x0043b09c -> 0x004a6910
    CL_Fx_SpawnShockwaveWaveAPosVel(reinterpret_cast<const uint32_t*>(act), p_b, dir, wave_mode);
    if (s_Unk0067e8f4 != nullptr) {
      CL_Unk004ca920(s_Unk0067e8f4, orig, cur, 1);
      s_Unk0067e8f4 = nullptr;
    }
    wr_i16(act, 0x1eaaU, next_phase);
    wr_u16(act, 0x1ea8U, next_wait);
    CL_Sound_PlayActorBoneSe(end_se, act, 0, 1U);
  };
  switch (phase) {
    case 0: {                                                            // 0x0043afc4
      const int32_t prev = s_Unk0067e980;
      s_Unk0067e980 = prev + 1;
      if (prev >= 0x20) {
        wr_i16(act, 0x1eaaU, 1);
        wr_u16(act, 0x1ea8U, 0x258U);
      }
      return;
    }
    case 1:                                                              // 0x0043b0c4
      run_beam_phase(src_l, kB002Pt_005c2358, kB002Pt_005c2368, 0, 2, 1U, 0x71000U, 0x71100U);
      return;
    case 2:                                                              // 0x0043b1c3
      run_beam_phase(src_r, kB002Pt_005c2348, kB002Pt_005c2338, 1, 3, 1U, 0x70e00U, 0x70f00U);
      return;
    case 3:                                                              // 0x0043b279
      run_beam_phase(src_l, kB002Pt_005c2398, kB002Pt_005c2378, 1, 4, 1U, 0x71000U, 0x71100U);
      return;
    case 4:                                                              // 0x0043b3ba
      run_beam_phase(src_r, kB002Pt_005c2388, kB002Pt_005c23a8, 1, 0, 0x190U, 0x70e00U, 0x70f00U);
      return;
    default:
      return;
  }
}

// Forward declarations for B005 phase state machine (0x00443670/0x00443820/0x00443900/0x00443a70)
static void CL_CDECL cl_b005_phase_00443670(uint8_t* act);
static void CL_CDECL cl_b005_phase_00443820(uint8_t* act);
static void CL_CDECL cl_b005_phase_00443900(uint8_t* act);
static void CL_CDECL cl_b005_phase_00443a70(uint8_t* act);

// 0x00443000 (bounds 0x00443000..0x00443071)
static void cl_b005_tick_dmg_anim_00443000(uint8_t* act) {
  const int16_t hp = rd_i16(act, 0x1e0cU);
  if (rd_i16(act, 0x1ed4U) > hp) {                                       // 0x00443005..0x00443013
    CL_Cpc_SetMotionClip(act, 0x100U);                                   // 0x0044301b
  }
  if (rd_u16(act, 0x6a4U) != 0U && act[0x716U] != 0U) {                  // 0x00443023..0x00443035
    CL_Cpc_SetMotionClip(act, 0U);                                       // 0x0044303a
  }
  wr_i16(act, 0x1ed4U, hp);                                              // 0x00443049..0x00443069
}

// 0x00442f80 (bounds 0x00442f80..0x00442ff5)
static void cl_b005_queue_portal_00442f80(uint8_t* act, const float* pos4, int16_t timer) {
  const int8_t idx = static_cast<int8_t>(act[0x1ed1U]);
  B005PortalSlot& sl = s_B005Portals_0067fdb0[idx & 7];
  sl.pos[0] = pos4[0];
  sl.pos[1] = pos4[1];
  sl.pos[2] = pos4[2];
  sl.timer  = timer;
  sl.state  = 2;
  int8_t next = static_cast<int8_t>(idx + 1);
  if (next >= 8) next = 0;
  act[0x1ed1U] = static_cast<uint8_t>(next);
}

// 0x00443c60 (bounds 0x00443c60..0x00443de3)
static void cl_b005_spawn_portal_wave_00443c60(uint8_t* act) {
  const int32_t hp = rd_i16(act, 0x1e0cU);
  const int32_t cnt = CL_Math_Imax(0, 4 - (hp * 4) / 2500) + 1;          // 0x00443c69..0x00443ca0
  const float span = static_cast<float>(cnt) * -10.0f - 60.0f;           // 0x00443ca5..0x00443cb7
  float sign = 1.0f;
  if (cnt > 0) {
    const int16_t dur = static_cast<int16_t>(cnt * 30);                  // 0x00443cc2..0x00443cd2
    int16_t timer = 0x5a;                                                // 0x00443cc6
    for (int32_t i = 0; i < cnt; ++i) {
      float off[4] = { 0.0f, -50.0f, 0.0f, 0.0f };
      off[2] = CL_Fx_RandScale(span);                                    // 0x00443cf9
      off[0] = CL_Fx_RandScale(80.0f) * sign;                            // 0x00443d07..0x00443d13
      if (off[2] > -40.0f) {                                             // 0x00443d17..0x00443d26
        const float d = -40.0f - off[2];
        off[0] = (off[0] > 0.0f) ? (off[0] + d) : (off[0] - d);          // 0x00443d28..0x00443d4d
      }
      off[2] -= 50.0f;                                                   // 0x00443d51..0x00443d55
      float pos[4]{};
      CL_Vec4_Add(pos, off, reinterpret_cast<const float*>(act + 0x750U)); // 0x00443d70
      float fl[4]{};
      (void)CL_Stage_EvalFloor(fl, pos);                                 // 0x00443d7f
      pos[1] = fl[3] - 1.0f;                                             // 0x00443d84..0x00443d95
      cl_b005_queue_portal_00442f80(act, pos, timer);                    // 0x00443d99
      sign = -sign;                                                      // 0x00443d9e..0x00443da2
      timer = static_cast<int16_t>(timer + 0x28);                        // 0x00443daf
      wr_i16(act, 0x1ef4U, dur);                                         // 0x00443db3
    }
  }
  wr_i16(act, 0x1ed6U, static_cast<int16_t>(cnt * 30 + 0xdc));           // 0x00443dca..0x00443dd7
}

// 0x00443df0 (bounds 0x00443df0..0x00443f8e)
static void cl_b005_spawn_crawlers_00443df0(uint8_t* act) {
  static const float kPosOff[3][4] = {
    {   0.0f, 0.0f, -15.0f, 0.0f },
    {  30.0f, 0.0f, -12.0f, 0.0f },
    { -30.0f, 0.0f, -12.0f, 0.0f },
  };
  static const float kVelInit[3][4] = {
    {  0.0f, 0.0f, -0.1f, 0.0f },
    {  2.0f, 0.0f, -0.9f, 0.0f },
    { -2.0f, 0.0f, -0.9f, 0.0f },
  };
  const int32_t cnt = static_cast<int8_t>(act[0x1ed0U]);                 // 0x00443e01
  for (int32_t i = 0; i < cnt && i < 3; ++i) {                           // 0x00443edf..0x00443f8e
    B005CrawlerSlot& c = s_B005Crawlers_0067fc88[i];
    if (c.life != 0) continue;
    float pos[4]{};
    CL_Vec4_Add(pos, kPosOff[i], reinterpret_cast<const float*>(act + 0x750U));
    pos[3] = 1.0f;
    float fl[4]{};
    (void)CL_Stage_EvalFloor(fl, pos);
    pos[1] = fl[3] - 0.5f;
    std::memcpy(c.pos, pos, 16U);
    std::memcpy(c.vel, kVelInit[i], 16U);
    c.life     = 0xb4;
    c.max_life = 0xb4;
    c.delay    = static_cast<int16_t>(i * 60 + 0x5a);
  }
}

// 0x00443220 (bounds 0x00443220..0x004433d2)
static void cl_b005_tick_portals_00443220(uint8_t* act) {
  uint8_t ent16[16]{};
  wr_u16(ent16, 6U, 9U);                                                 // 0x0044322c
  wr_u16(act, 0x1ef6U, 0U);                                              // 0x0044325f
  const float* p0_pos = reinterpret_cast<const float*>(menu_slot_u8(0x00ada678U));
  for (int i = 0; i < 8; ++i) {                                          // 0x0044326b..0x004433c6
    B005PortalSlot& sl = s_B005Portals_0067fdb0[i];
    if (sl.state == 0) continue;
    wr_u16(act, 0x1ef6U, 1U);                                            // 0x00443274
    sl.timer = static_cast<int16_t>(sl.timer - 1);                       // 0x0044327d
    if (sl.timer > 0) continue;                                          // 0x00443281
    float pos[4] = { sl.pos[0], sl.pos[1], sl.pos[2], 1.0f };
    if (sl.state == 2) {                                                 // 0x0044328e
      CL_Fx_SpawnExpandingRingTask0048e2d0(reinterpret_cast<const uint32_t*>(pos), 0x42700000U); // 60.0f
      CL_Fx_SpawnDebrisBurst32Task(reinterpret_cast<const uint32_t*>(act), pos, 0x41f00000U);    // 30.0f
      CL_Cam_AddShakeActorPos(act, 0.2f, 0x1c);                          // 0x004432de
      sl.timer = rd_i16(act, 0x1ef4U);                                   // 0x004432ed
      sl.state = 1;                                                      // 0x004432f1
      continue;
    }
    if (CL_Vec3_Dist(pos, p0_pos) > 50.0f) {                             // 0x00443305..0x00443318
      float dir[4]{};
      CL_Vec4_Sub(dir, p0_pos, pos);
      dir[1] = 0.0f;
      CL_Vec3_NormalizeScaleCopyW(dir, dir, 9.0f);                       // 0x41100000
      CL_Vec4_Add(pos, pos, dir);
    }
    wr_i16(ent16, 0U, static_cast<int16_t>(static_cast<int32_t>(pos[0])));
    wr_i16(ent16, 2U, static_cast<int16_t>(static_cast<int32_t>(pos[1])));
    wr_i16(ent16, 4U, static_cast<int16_t>(static_cast<int32_t>(pos[2])));
    uint8_t* sp = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x288U));         // 0x0044338f
    uint8_t* sub = static_cast<uint8_t*>(CL_Enemy_Spawn(sp, 1, ent16));  // 0x00443399
    if (sub != nullptr) {
      sub[0x1d6U] = 2U;                                                  // 0x004433a0
      sub[0x1d0U] = 1U;                                                  // 0x004433a7
      CL_Actor_SetState(sub, 0U);                                        // 0x004433ae
    }
    sl.state = 0;                                                        // 0x004433b3
    sl.timer = 0;                                                        // 0x004433b9
  }
}

// 0x004433e0 (bounds 0x004433e0..0x00443622)
static void cl_b005_tick_crawlers_004433e0(uint8_t* act) {
  for (int i = 0; i < 4; ++i) {                                          // 0x004433ee..0x00443615
    B005CrawlerSlot& c = s_B005Crawlers_0067fc88[i];
    if (c.life == 0) continue;
    if (c.delay != 0) {
      c.delay = static_cast<int16_t>(c.delay - 1);
      if (c.delay == 0) {
        cl_fx_spawn_00494560(rd_u32(act, 0U), 0x3cU);                    // 0x0044341f -> 0x00494560
      }
      continue;
    }
    c.life = static_cast<int16_t>(c.life - 1);                           // 0x00443430
    uint8_t* best = nullptr;
    float best_d = 99990.0f;                                             // 0x47c34b00
    uint32_t head_h = 0U;
    std::memcpy(&head_h, menu_slot_u8(0x00ad6160U), 4U);
    for (uint8_t* it = cl_ptr32_decode<uint8_t>(head_h); it != nullptr;
         it = cl_ptr32_decode<uint8_t>(rd_u32(it, 0x0cU))) {             // 0x00443435..0x0044346b
      if (it[0x20U] != act[0x20U]) {
        const float d = CL_Vec3_Dist3D(c.pos, reinterpret_cast<const float*>(it + 0x750U));
        if (d < best_d) {
          best_d = d;
          best = it;
        }
      }
    }
    if (best != nullptr) {                                               // 0x0044346d
      float dir[4]{};
      CL_Vec4_Sub(dir, reinterpret_cast<const float*>(best + 0x750U), c.pos);
      dir[1] = 0.0f;
      CL_Vec3_NormalizeScaleCopyW(dir, dir, 0.9f);                       // 0x3f666666
      const float frac = (c.max_life != 0) ? (static_cast<float>(c.life) / static_cast<float>(c.max_life)) : 0.0f;
      const float blend = CL_FloatMax(0.0f, frac - 0.5f);                // 0x004434bd..0x004434c7
      CL_Color_LerpRgba(c.vel, dir, c.vel, blend);                       // 0x004434da
    }
    std::memcpy(c.prev_pos, c.pos, 16U);                                 // 0x004434e2..0x004434fc
    CL_Vec4_Add(c.pos, c.pos, c.vel);                                    // 0x00443505
    float wall_out[4]{};
    uint8_t wall_params[32]{};
    wr_u32(wall_params, 0x00U, 0U);
    wr_u32(wall_params, 0x04U, 0xc0a00000U);                             // -5.0f
    wr_u32(wall_params, 0x08U, 0U);
    wr_u32(wall_params, 0x0cU, 0x40a00000U);                             //  5.0f
    wr_u16(wall_params, 0x10U, 2U);
    if (CL_Stage_CheckWall(wall_out, c.prev_pos, c.pos, reinterpret_cast<const float*>(wall_params)) != 0) {
      c.pos[0] = wall_out[0];
      c.pos[2] = wall_out[2];
    }
    const bool reached = (c.life <= 0) ||
        (best != nullptr && CL_Vec3_Dist(c.pos, reinterpret_cast<const float*>(best + 0x750U)) < 10.0f);
    if (reached) {                                                       // 0x0044356c..0x0044358d
      uint8_t ent16[16]{};
      wr_i16(ent16, 0U, static_cast<int16_t>(static_cast<int32_t>(c.pos[0])));
      wr_i16(ent16, 2U, static_cast<int16_t>(static_cast<int32_t>(c.pos[1])));
      wr_i16(ent16, 4U, static_cast<int16_t>(static_cast<int32_t>(c.pos[2])));
      wr_u16(ent16, 6U, 9U);
      uint8_t* sp = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x288U));
      uint8_t* sub = static_cast<uint8_t*>(CL_Enemy_Spawn(sp, 1, ent16));
      if (sub != nullptr) {
        sub[0x1d6U] = 2U;
        sub[0x1d0U] = 1U;
        CL_Actor_SetState(sub, 0U);
      }
      c.life = 0;                                                        // 0x00443608
    }
  }
}

// 0x00443630 (bounds 0x00443630..0x00443666)
static void cl_b005_init_phase_00443630(uint8_t* act) {
  wr_u16(act, 0x1edcU, 0U);
  wr_u16(act, 0x1edaU, 0U);
  act[0x1edeU] = 0U;
  wr_u32(act, 0x1ee4U, 0U);
  wr_u32(act, 0x1ee8U, 0U);
  act[0x1ee1U] = 0U;
  wr_u32(act, 0x1eecU, cl_ptr32_encode(reinterpret_cast<const void*>(&cl_b005_phase_00443670)));
}

// 0x00443670 (bounds 0x00443670..0x00443810)
static void CL_CDECL cl_b005_phase_00443670(uint8_t* act) {
  act[0x18cU] = static_cast<uint8_t>((act[0x18cU] & 0xfaU) | 2U);        // 0x00443679..0x00443695
  act[0x1e34U] = 0U;
  act[0x1e30U] = 0U;
  uint8_t* bone = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x2f0U));
  act[0x1e31U] = (bone != nullptr) ? static_cast<uint8_t>(static_cast<int32_t>(rd_f32(bone, 0x8ccU))) : 0U;
  act[0x1e32U] = 0U;
  act[0x1e33U] = 0U;
  act[0x1edeU] = 0U;
  const uint16_t dmg = rd_u16(act, 0x1a4U);
  const int16_t acc = static_cast<int16_t>(rd_i16(act, 0x1edcU) + static_cast<int16_t>(dmg));
  wr_i16(act, 0x1edcU, static_cast<int16_t>(CL_Math_Imin(0x320, acc)));  // 0x004436db
  if (rd_u16(act, 0x1a8U) > 0U) {                                        // 0x004436ea
    const uint32_t se = (((~CL_Rand16()) & 1U) | 0x706U) << 8U;
    CL_Sound_PlayActorBoneSe(se, act, 0, 1U);
    wr_u16(act, 0x1a8U, 0U);
  }
  if (dmg != 0U) {                                                       // 0x00443719
    const int8_t bones[2] = { 3, -1 };
    const int32_t alpha = 0xff - (static_cast<int32_t>(rd_i16(act, 0x1edcU)) * 0xff) / 0x320;
    CL_Enemy_SetBoneHitFlash004789f0(act, bones, static_cast<uint8_t>(alpha));
    const uint32_t se = (((~CL_Rand16()) & 1U) | 0x706U) << 8U;
    CL_Sound_PlayActorBoneSe(se, act, 0, 1U);
  }
  wr_u16(act, 0x1a4U, 0U);
  const int16_t cur = rd_i16(act, 0x1edcU);
  wr_f32(act, 0x1ee4U, static_cast<float>(cur) * -4.0f * 0.00125f);      // 0x00443794..0x004437a4
  if (cur >= 0x320 && rd_u16(act, 0x1ef6U) == 0U) {                      // 0x00443790..0x004437b3
    wr_i16(act, 0x1edaU, 0x190);
    wr_u32(act, 0x1eecU, cl_ptr32_encode(reinterpret_cast<const void*>(&cl_b005_phase_00443900)));
    CL_Unk00442070(1);
    CL_Sound_PlayActorBoneSe(0x70800U, act, 0, 1U);
    wr_f32(act, 0x1ee4U, -16.0f);
  }
  if (act[0x1ee0U] == 1U) {                                              // 0x004437ea
    wr_i16(act, 0x1edaU, 0xb4);
    wr_u32(act, 0x1eecU, cl_ptr32_encode(reinterpret_cast<const void*>(&cl_b005_phase_00443820)));
    act[0x1ee0U] = 2U;
  }
}

// 0x00443820 (bounds 0x00443820..0x004438f1)
static void CL_CDECL cl_b005_phase_00443820(uint8_t* act) {
  act[0x18cU] = static_cast<uint8_t>((act[0x18cU] & 0xfdU) | 5U);
  act[0x1edeU] = 0U;
  act[0x1e34U] = 1U;
  act[0x1e30U] = 0U;
  act[0x1e31U] = 0xecU;                                                  // -0x14
  act[0x1e32U] = 0U;
  act[0x1e33U] = 0U;
  int16_t t = rd_i16(act, 0x1edaU);
  if (t != 0) {
    t = static_cast<int16_t>(t - 1);
    wr_i16(act, 0x1edaU, t);
  }
  if ((t & 0x1f) == 0) {
    wr_f32(act, 0x1ee4U, static_cast<float>(t) * 0.1666666716f - 20.0f);
  }
  if (t <= 0 || menu_slot_u8(0x00ad6384U)[0] != 0U) {
    wr_u16(act, 0x1edaU, 0x1004U);
    wr_u32(act, 0x1eecU, cl_ptr32_encode(reinterpret_cast<const void*>(&cl_b005_phase_00443a70)));
    act[0x1edeU] = 1U;
    wr_f32(act, 0x1ee8U, (menu_slot_u8(0x00ad6384U)[0] != 0U) ? 0.0f : -2.0f);
    wr_i16(act, 0x1ed6U, 0x140);
  }
}

// 0x00443900 (bounds 0x00443900..0x00443a62)
static void CL_CDECL cl_b005_phase_00443900(uint8_t* act) {
  act[0x18cU] = static_cast<uint8_t>((act[0x18cU] & 0xfdU) | 5U);
  act[0x1edeU] = 0U;
  act[0x1e34U] = 1U;
  act[0x1e30U] = 0U;
  act[0x1e31U] = 0xecU;                                                  // -0x14
  act[0x1e32U] = 0U;
  act[0x1e33U] = 0U;
  if (rd_i16(act, 0x1e0cU) > 0x7d0) {
    wr_i16(act, 0x1ed6U, 0x0a);
  }
  int16_t t = rd_i16(act, 0x1edaU);
  if (t < 0x5a) {
    const float f = 1.0f - static_cast<float>(t) * 0.01111111138f;
    const float ph = std::fmod(f * 14.137166977f, 6.2831854820251465f);
    wr_f32(act, 0x1ee4U, std::sin(ph) * f * 3.0f - 16.0f);
  }
  if (t != 0) {
    t = static_cast<int16_t>(t - 1);
    wr_i16(act, 0x1edaU, t);
  }
  if (t <= 0 || menu_slot_u8(0x00ad6384U)[0] != 0U) {
    CL_Sound_PlayActorBoneSe(0x70900U, act, 0, 1U);
    wr_u16(act, 0x1edaU, 0x1004U);
    wr_u32(act, 0x1eecU, cl_ptr32_encode(reinterpret_cast<const void*>(&cl_b005_phase_00443a70)));
    if (act[0x1ee1U] == 0U && rd_i16(act, 0x1e0cU) < 0x7d0) {
      act[0x1ee1U] = 2U;
    }
    act[0x1edeU] = 1U;
    if (menu_slot_u8(0x00ad6384U)[0] != 0U) {
      wr_f32(act, 0x1ee8U, 0.0f);
    } else {
      const int8_t e1 = static_cast<int8_t>(act[0x1ee1U]);
      wr_f32(act, 0x1ee8U, (e1 > 0 && e1 < 2) ? -0.6f : -2.0f);
    }
    wr_i16(act, 0x1ed6U, 0x140);
  }
}

// 0x00443a70 (bounds 0x00443a70..0x00443c52)
static void CL_CDECL cl_b005_phase_00443a70(uint8_t* act) {
  const uint16_t t = rd_u16(act, 0x1edaU);
  if (t != 0x1004U && (t & 0x1000U) != 0U) {                             // 0x00443a7c..0x00443a8e
    CL_Sound_PlayActorBoneSe(0x70a00U, act, 0, 1U);
    act[0x1edbU] = static_cast<uint8_t>(act[0x1edbU] & 0xefU);
    act[0x1edfU] = 1U;
    if (menu_slot_u8(0x00ad6384U)[0] == 0U) {
      if (static_cast<int8_t>(act[0x1ee1U]) > 0) {                       // 0x00443ac1..0x00443ac9
        CL_Fx_SpawnShockwave(reinterpret_cast<const float*>(act + 0x750U));
        CL_Proj_SpawnPulseRing(reinterpret_cast<const uint32_t*>(act));
        CL_Fx_SpawnShockwaveFan5(reinterpret_cast<const uint32_t*>(act), 4.8f, act[0x20U], 0x48U); // 0x00443ae3 -> 0x004b2110 -> 0x004b1290
        CL_Cam_AddShakeActorPos(act, 1.0f, 0x28);
        act[0x1ee1U] = static_cast<uint8_t>(act[0x1ee1U] - 1U);
        if (act[0x1ee1U] == 0U) act[0x1ee1U] = 0xffU;
        wr_i16(act, 0x1edaU, 0x16);
        wr_u32(act, 0x1eecU, cl_ptr32_encode(reinterpret_cast<const void*>(&cl_b005_phase_00443900)));
        CL_Unk00442070(1);
        CL_Sound_PlayActorBoneSe(0x70800U, act, 0, 1U);
        wr_f32(act, 0x1ee4U, -16.0f);
      } else {
        cl_fx_spawn_004a6780(reinterpret_cast<const float*>(act + 0x750U)); // 0x00443b54 -> 0x004a6780
        cl_fx_spawn_00490e00(reinterpret_cast<const float*>(act + 0x750U), rd_u32(act, 0U)); // 0x00443b5c -> 0x00490e00
        CL_Proj_SpawnPulseRing(reinterpret_cast<const uint32_t*>(act));
        if (act[0x1ee0U] == 2U) {
          CL_Fx_SpawnShockwaveFan5(reinterpret_cast<const uint32_t*>(act), 3.8f, 2U, 0x48U); // 0x00443b7b -> 0x004b2130 -> 0x004b1290
        } else {
          const float spd = (static_cast<int8_t>(act[0x1ee1U]) == -1) ? 1.8f : 4.8f;
          CL_Fx_SpawnShockwaveFan5(reinterpret_cast<const uint32_t*>(act), spd, act[0x20U], 0x48U); // 0x00443b98 -> 0x004b2110 -> 0x004b1290
        }
        if (static_cast<int8_t>(act[0x1ee1U]) < 0) {
          act[0x1ee1U] = 0xfeU;
        }
        CL_Cam_AddShakeActorPos(act, 1.0f, 0x28);
        if (rd_i16(act, 0x1e0cU) < 0xfa && act[0x1ee0U] == 0U) {
          wr_i16(act, 0x1ed6U, 0x1e);
        } else if (act[0x1ed0U] != 0U) {
          cl_b005_spawn_crawlers_00443df0(act);
          wr_i16(act, 0x1ed6U, 0x3c);
          act[0x1ed0U] = 0U;
        } else {
          cl_b005_spawn_portal_wave_00443c60(act);
        }
      }
    }
    act[0x18cU] = static_cast<uint8_t>((act[0x18cU] & 0xfaU) | 2U);
  }
  if (rd_i16(act, 0x1edaU) <= 0) {                                       // 0x00443c20..0x00443c28
    wr_u16(act, 0x1edcU, 0U);
    wr_u16(act, 0x1a4U, 0U);
    CL_Unk00442070(0);
    wr_u32(act, 0x1eecU, cl_ptr32_encode(reinterpret_cast<const void*>(&cl_b005_phase_00443670)));
  }
}

// 0x00443fa0 (bounds 0x00443fa0..0x0044407f)
static void cl_b005_tick_height_00443fa0(uint8_t* act) {
  uint8_t* bone = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x2f0U));
  if (bone == nullptr) return;
  const float base_y = rd_f32(act, 0x1e90U);
  const float target = rd_f32(act, 0x1ee4U) + base_y;
  float cur = rd_f32(bone, 0x8ccU);
  const int8_t mode = static_cast<int8_t>(act[0x1edeU]);
  if (mode == 0) {                                                       // 0x00444043
    float next = cur + (target - cur) * 0.1f;
    if (std::fabs(next - target) < 0.05f) {
      next = target;
    }
    act[0x1edeU] = 2U;
    wr_f32(bone, 0x8ccU, next);
  } else if (mode == 1) {                                                // 0x00443fe2
    float vy = rd_f32(act, 0x1ee8U) + 0.06f;
    wr_f32(act, 0x1ee8U, vy);
    float rel = (cur + vy) - base_y;
    if (rel > 0.0f) {
      wr_f32(act, 0x1ee8U, vy * -0.4f);
      wr_i16(act, 0x1edaU, static_cast<int16_t>(rd_i16(act, 0x1edaU) - 1));
      rel = -rel;
    }
    wr_f32(bone, 0x8ccU, rel + base_y);
  } else {                                                               // 0x00443fcf
    wr_f32(bone, 0x8ccU, target);
  }
}

}  // namespace

// 0x00436950 (bounds 0x00436950..0x00436979, slot 0x08 main tick)
extern "C" void CL_CDECL CL_Enemy_VA_00436950(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  const uint8_t d8 = act[0x1d8U];
  if (d8 > 1U) return;                                                   // 0x00436961..0x00436969
  if (d8 == 0U) {
    act[0x1d8U] = static_cast<uint8_t>(d8 + 1U);                         // 0x0043696a..0x0043696c
  }
  CL_Enemy_TickCore_004779e0(act);                                       // 0x00436973
}

// 0x00436c40 (bounds 0x00436c40..0x00436d25, slot 0x0a main tick)
extern "C" void CL_CDECL CL_Enemy_VA_00436c40(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  const uint8_t d8 = act[0x1d8U];
  if (d8 > 1U) return;                                                   // 0x00436c50..0x00436c5d
  if (d8 == 0U) {
    cl_init_00436d30(act + 0x1e88U);                                     // 0x00436c65
    act[0x1e13U] = 0U;
    wr_u32(act, 0x1fcU, 0U);
    wr_u32(act, 0x1f8U, 0U);
    wr_u32(act, 0x1f4U, 0U);
    wr_u32(act, 0x200U, 0x3f800000U);
    wr_u32(act, 0x20cU, 0U);
    wr_u32(act, 0x208U, 0U);
    wr_u32(act, 0x204U, 0U);
    wr_u32(act, 0x210U, 0x3f800000U);
    act[0x1dbU] = 0U;
    act[0x1daU] = 0U;
    act[0x1d9U] = 0U;
    wr_u16(act, 0x1e2U, 0U);
    wr_u16(act, 0x1e0U, 0U);
    wr_u16(act, 0x1deU, 0U);
    wr_u16(act, 0x1a4U, 0U);
    act[0x188U] = 0U;
    act[0x194U] = 0U;
    act[0x18aU] = 0xffU;                                                 // 0x00436ce9
    wr_u16(act, 0x1dfeU, 0U);
    wr_u16(act, 0x1e00U, 0x7530U);
    act[0x1d8U] = static_cast<uint8_t>(act[0x1d8U] + 1U);
    act[0x1df9U] = 0U;
    CL_Actor_SetState(act, 0U);                                          // 0x00436d0c
  }
  CL_Enemy_TickCore_004779e0(act);                                       // 0x00436d15
  CL_Enemy_TickFootworkAttach00436af0(act);                              // 0x00436d1b
}

// 0x00437790 (bounds 0x00437790..0x00437858, slot 0x0f main tick)
extern "C" void CL_CDECL CL_Enemy_VA_00437790(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  const uint8_t d8 = act[0x1d8U];
  if (d8 > 1U) return;                                                   // 0x004377a0..0x004377ad
  if (d8 == 0U) {
    cl_init_00437860(act + 0x1e88U);                                     // 0x004377b5
    act[0x1e13U] = 0U;
    wr_u32(act, 0x1fcU, 0U);
    wr_u32(act, 0x1f8U, 0U);
    wr_u32(act, 0x1f4U, 0U);
    wr_u32(act, 0x200U, 0x3f800000U);
    wr_u32(act, 0x20cU, 0U);
    wr_u32(act, 0x208U, 0U);
    wr_u32(act, 0x204U, 0U);
    wr_u32(act, 0x210U, 0x3f800000U);
    act[0x1dbU] = 0U;
    act[0x1daU] = 0U;
    act[0x1d9U] = 0U;
    wr_u16(act, 0x1e2U, 0U);
    wr_u16(act, 0x1e0U, 0U);
    wr_u16(act, 0x1deU, 0U);
    wr_u16(act, 0x1a4U, 0U);
    act[0x188U] = 0U;
    act[0x194U] = 0U;
    act[0x1d8U] = static_cast<uint8_t>(act[0x1d8U] + 1U);
    act[0x1df9U] = 0U;
    CL_Actor_SetState(act, 0U);                                          // 0x00437845
  }
  CL_Enemy_TickCore_004779e0(act);                                       // 0x0043784e
}

// 0x00439e00 (bounds 0x00439e00..0x0043a334, slots 0x10/0x11 Delacroix main tick)
extern "C" void CL_CDECL CL_Enemy_VA_00439e00(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  const uint8_t d8 = act[0x1d8U];
  if (d8 > 1U) return;                                                   // 0x00439e11..0x00439e1f
  if (d8 == 0U) {
    const uint32_t rel_fn = cl_ptr32_encode(reinterpret_cast<const void*>(&CL_WaveSpawner_CheckRelease));
    const uint32_t self_h = rd_u32(act, 0U);
    const uint8_t caps[3] = { 0x10U, 0x11U, 0x12U };
    for (uint32_t i = 0U; i < 3U; ++i) {                                 // 0x00439e20..0x00439ea3
      uint8_t* sp = static_cast<uint8_t*>(CL_WaveSpawner_Alloc());
      wr_u32(act, 0x1e88U + i * 4U, cl_ptr32_encode(sp));
      wr_u32(sp, 0xa0U, rel_fn);
      wr_u32(sp, 0xa4U, self_h);
      sp[0xafU] = caps[i];
    }
    cl_b001_init_cape_00434c80(act);                                     // 0x00439eaa
    cl_b001_reset_portals_0043a420();                                    // 0x00439eb0
    kCenter5c2014[0] = 64.0f;                                            // 0x00439ebf
    kCenter5c2014[1] = (menu_slot_u8(0x00ad9b40U)[0] == 0x25U) ? 0.0f : -48.0f; // 0x00439ebd..0x00439ed5
    kCenter5c2014[2] = 64.0f;                                            // 0x00439ee2
    kCenter5c2014[3] = 0.0f;                                             // 0x00439eec
    CL_Actor_SetState(act, 4U);                                          // 0x00439ef6
    s_Unk0067e8d8 = 0;                                                   // 0x00439efb
    s_Unk0067e8dc = 0;                                                   // 0x00439f01
    act[0x1eb2U] = 0U;
    wr_u16(act, 0x1eaeU, 0U);
    act[0x1eb4U] = 0xffU;
    wr_u16(act, 0x1ebaU, rd_u16(act, 0x1e0cU));
    act[0x1d8U] = static_cast<uint8_t>(act[0x1d8U] + 1U);
  }
  CL_GLOBAL_VAR(uint32_t, g_Unk0067e790, 0x0067e790) &= 0xffff0000U;     // 0x00439f48 (word [0x67e790] = 0)
  wr_u32(act, 0x284U, rd_u32(menu_slot_u8(0x00ad9f28U), 0U));            // 0x00439f3b..0x00439f50
  float h = CL_Stage_EvalHeightByCenterDist(act, reinterpret_cast<const float*>(act + 0x750U)); // 0x00439f56
  if (rd_i16(act, 0x1e0cU) > 0xbb8) {                                    // 0x00439f69
    h += 10.0f;
  }
  wr_f32(act, 0x1ea0U, h);                                               // 0x00439f5b/0x00439f78
  if (menu_slot_u8(0x00ad6384U)[0] == 0U) {                              // 0x00439f82
    cl_b001_clamp_height_0043a380(act);                                  // 0x00439f8c
    cl_b001_tick_hit_react_00439c40(act);                                // 0x00439f92
    cl_b001_tick_portals_0043a440(act);                                  // 0x00439f98
  }
  uint16_t cd = rd_u16(act, 0x1eaeU);
  if (cd != 0U) {
    cd = static_cast<uint16_t>(cd - 1U);
    wr_u16(act, 0x1eaeU, cd);
  }
  if (cd == 0U && menu_slot_u8(0x00ad6384U)[0] == 0U && rd_u16(act, 0x1e0cU) != 0U) {
    const float dist_c = CL_Vec3_Dist(kCenter5c2014, reinterpret_cast<const float*>(act + 0x750U));
    if (dist_c > 210.0f) {                                               // 0x00439fe8..0x00439ffc
      const uint8_t sub = act[0x1df9U];
      if (act[0x1df7U] != 4U && sub != 0x0bU && sub != 0x0cU && sub != 0x0eU && sub != 0x0dU) {
        act[0x1ea4U] = 1U;
        CL_Actor_SetState(act, 4U);                                      // 0x0043a036
      }
    } else if (act[0x1df7U] != 0x10U) {                                  // 0x0043a043
      const float* p0_pos = reinterpret_cast<const float*>(menu_slot_u8(0x00ada678U));
      switch (static_cast<uint32_t>(s_Unk0067e8d8)) {                    // 0x0043a059 (jt 0x43a338)
        case 0U:
          if (menu_slot_u8(0x00ad6384U)[0] == 0U) {
            s_Unk0067e8d8 = 1;
            s_Unk0067e8dc = 0x1e;
          }
          break;
        case 1U:
          if (s_Unk0067e8dc-- == 0) {
            s_Unk0067e8d8 = 2;
            s_Unk0067e8dc = 0xc8;
            act[0x1ea4U] = 1U;
          }
          break;
        case 2U:
          if (s_Unk0067e8dc-- == 0) {
            act[0x1df9U] = 0x10U;
            CL_Actor_SetState(act, 0x10U);
            s_Unk0067e8d8 += 1;
          }
          break;
        case 3U:
          act[0x1df9U] = 0x11U;
          CL_Actor_SetState(act, 0x10U);
          s_Unk0067e8d8 += 1;
          break;
        case 4U:
          s_Unk0067e8dc = (menu_slot_u8(0x00ad9b40U)[0] == 0x1eU) ? 0x78 : 0x28;
          act[0x1ea4U] = 1U;
          s_Unk0067e8d8 += 1;
          break;
        case 5U:
          if (s_Unk0067e8dc-- == 0) {
            if (rd_i16(act, 0x1e0cU) < 0xbb8 && cl_b001_count_sub_actors_0043a3e0(act) == 0) {
              act[0x1df9U] = 0x12U;
              CL_Actor_SetState(act, 0x10U);
            }
            s_Unk0067e8dc = 0xf0;
            s_Unk0067e8d8 += 1;
          }
          break;
        case 6U:
          if (s_Unk0067e8dc-- == 0) {
            s_Unk005c2064 = 0x78;
            cl_b001_set_warp_dst_0043a6d0(act, 0);
            act[0x1df9U] = 0x14U;
            CL_Actor_SetState(act, 0x10U);
            s_Unk0067e8d8 += 1;
          }
          break;
        case 7U:
          s_Unk0067e8d8 = 8;
          s_Unk0067e8dc = 0x3c;
          break;
        case 8U:
          if (CL_Vec3_Dist(reinterpret_cast<const float*>(act + 0x750U), p0_pos) < 120.0f) {
            s_Unk005c2064 = 0x78;
            act[0x1df9U] = 7U;
            CL_Actor_SetState(act, 0x10U);
            s_Unk0067e8dc = 0x3c;
            s_Unk0067e8d8 += 1;
          } else if (s_Unk0067e8dc-- == 0) {
            s_Unk0067e8dc = 0x0a;
            s_Unk0067e8d8 += 1;
          }
          break;
        case 9U:
          if (s_Unk0067e8dc-- == 0) {
            s_Unk005c2064 = 0x78;
            cl_b001_set_warp_dst_0043a6d0(act, 1);
            act[0x1df9U] = 0x14U;
            CL_Actor_SetState(act, 0x10U);
            s_Unk0067e8d8 += 1;
          }
          break;
        case 10U:
          s_Unk0067e8d8 = 0x0b;
          s_Unk0067e8dc = 0x3c;
          break;
        case 11U:
          if (CL_Vec3_Dist(reinterpret_cast<const float*>(act + 0x750U), p0_pos) < 128.0f) {
            s_Unk005c2064 = 0x78;
            act[0x1df9U] = 7U;
            CL_Actor_SetState(act, 0x10U);
            s_Unk0067e8dc = 0x3c;
            s_Unk0067e8d8 += 1;
          } else if (s_Unk0067e8dc-- == 0) {
            s_Unk0067e8dc = 0x0a;
            s_Unk0067e8d8 += 1;
          }
          break;
        case 12U:
          if (rd_i16(act, 0x1e0cU) < 0xbb8) {
            if (s_Unk0067e8dc-- != 0) break;
            s_Unk005c2064 = 0x78;
            act[0x1df9U] = 0x13U;
            CL_Actor_SetState(act, 0x10U);
          }
          s_Unk0067e8d8 += 1;
          break;
        case 13U:
          s_Unk0067e8d8 = 0x0e;
          s_Unk0067e8dc = 0x3c;
          break;
        default:                                                         // case 14 / >14 (0x0043a2ee)
          s_Unk0067e8dc = 0x78;
          s_Unk0067e8d8 = 1;
          act[0x1ea4U] = 1U;
          break;
      }
    }
  }
  wr_u16(act, 0x1dfeU, 0U);                                              // 0x0043a309
  wr_u16(act, 0x1e00U, 0x7530U);                                         // 0x0043a312
  CL_Enemy_TickCore_004779e0(act);                                       // 0x0043a31b
  wr_u16(act, 0x1ebaU, rd_u16(act, 0x1e0cU));                            // 0x0043a320..0x0043a32a
}

// 0x0043ac60 (bounds 0x0043ac60..0x0043ae2e, slot 0x12 main tick)
extern "C" void CL_CDECL CL_Enemy_VA_0043ac60(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  if (rd_u16(act, 0x1e0cU) == 0U) return;                                // 0x0043ac6b
  const uint8_t d8 = act[0x1d8U];
  if (d8 == 0U) {
    act[0x1e13U] = 0U;
    act[0x194U] = 0U;
    act[0x1d8U] = static_cast<uint8_t>(d8 + 1U);
    wr_u16(act, 0x1a4U, 0U);
    uint8_t* sph = unk67da20_u8(0x0067e900U);
    std::memcpy(sph, kSpheres_00591820, sizeof(kSpheres_00591820));      // 0x0043ace1..0x0043ad09
    act[0x1e21U] = 4U;
    wr_u32(act, 0x1e28U, cl_ptr32_encode(sph));                          // 0x0043ad13
    cl_b002_init_work_0043aea0(act);                                     // 0x0043ad1d
    const uint32_t rel_fn = cl_ptr32_encode(reinterpret_cast<const void*>(&CL_WaveSpawner_CheckRelease));
    const uint32_t self_h = rd_u32(act, 0U);
    for (uint32_t i = 0U; i < 2U; ++i) {
      uint8_t* sp = static_cast<uint8_t*>(CL_WaveSpawner_Alloc());
      wr_u32(act, 0x1e88U + i * 4U, cl_ptr32_encode(sp));
      wr_u32(sp, 0xa0U, rel_fn);
      sp[0xafU] = 2U;
      wr_u32(sp, 0xa4U, self_h);
    }
    act[0x18cU] = static_cast<uint8_t>(act[0x18cU] & 0x80U);
    act[0x1df9U] = 0U;
    CL_Actor_SetState(act, 0x10U);                                       // 0x0043ad98
    uint8_t ent16[16]{};
    wr_i16(ent16, 0U, static_cast<int16_t>(static_cast<int32_t>(rd_f32(act, 0x750U))));
    wr_i16(ent16, 2U, static_cast<int16_t>(static_cast<int32_t>(rd_f32(act, 0x754U))));
    wr_i16(ent16, 4U, static_cast<int16_t>(static_cast<int32_t>(rd_f32(act, 0x758U))));
    wr_u16(ent16, 6U, 0x0bU);                                            // 0x0043ada3
    uint8_t* sub = static_cast<uint8_t*>(
        CL_Enemy_Spawn(cl_ptr32_decode<void>(rd_u32(act, 0x288U)), 1, ent16)); // 0x0043adff
    if (sub != nullptr) {
      sub[0x1d6U] = 2U;
      sub[0x1d0U] = 1U;
      CL_Actor_SetState(sub, 0U);                                        // 0x0043ae14
    }
    cl_b002_init_beam_timer_0043aed0(act);                               // 0x0043ae1a
    cl_b002_reset_se_0043ae90();                                         // 0x0043ae22
    return;                                                              // 0x0043ae2e (no fallthrough)
  }
  if (d8 != 1U) return;                                                  // 0x0043ac8a
  act[0x1df6U] = 1U;                                                     // 0x0043ac91
  if (menu_slot_u8(0x00ad6384U)[0] == 0U) {                              // 0x0043ac98
    cl_b002_tick_beams_0043aef0(act);                                    // 0x0043aca2
  }
  CL_Enemy_TickCore_004779e0(act);                                       // 0x0043acab
  cl_b002_tick_se_0043ae30(act);                                         // 0x0043acb1
  act[0x1e20U] = 0U;                                                     // 0x0043acb9
  wr_u32(act, 0x220U, 0U);
  wr_u32(act, 0x21cU, 0U);
  wr_u32(act, 0x218U, 0U);
  wr_u32(act, 0x214U, 0U);
}

// 0x00440300 (bounds 0x00440300..0x00440495, slot 0x13 B003 main tick)
extern "C" void CL_CDECL CL_Enemy_VA_00440300(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  const uint8_t d8 = act[0x1d8U];
  if (d8 == 0U) {
    CL_NoOp_00405ba0();                                                  // 0x00440383
    std::memset(act + 0x1e88U, 0, 0x100U);                               // 0x00440388..0x00440392
    uint8_t* b338 = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x338U));       // 0x00440394
    if (b338 != nullptr) {
      wr_u32(act, 0x1e88U + 0x68U, rd_u32(b338, 0x6e0U));                // 0x0044039a..0x004403a0
    }
    CL_Unk0043c740(act);                                                 // 0x004403a3
    act[0x1e13U] = 0U;
    wr_u32(act, 0x1fcU, 0U);
    wr_u32(act, 0x1f8U, 0U);
    wr_u32(act, 0x1f4U, 0U);
    wr_u32(act, 0x200U, 0x3f800000U);
    wr_u32(act, 0x20cU, 0U);
    wr_u32(act, 0x208U, 0U);
    wr_u32(act, 0x204U, 0U);
    wr_u32(act, 0x210U, 0x3f800000U);
    act[0x1dbU] = 0U;
    act[0x1daU] = 0U;
    act[0x1d9U] = 0U;
    wr_u16(act, 0x1e2U, 0U);
    wr_u16(act, 0x1e0U, 0U);
    wr_u16(act, 0x1deU, 0U);
    CL_NoOp_00405ba0();                                                  // 0x0044040b
    wr_u16(act, 0x1a4U, 0U);
    std::memcpy(s_B003Spheres_0067f1a8, kSpheres_005918c8, sizeof(kSpheres_005918c8)); // 0x00440410..0x00440428
    act[0x1e21U] = 6U;                                                   // 0x0044042a
    wr_u32(act, 0x1e28U, cl_ptr32_encode(s_B003Spheres_0067f1a8));       // 0x00440431
    wr_u16(act, 0x1dfeU, 0U);
    wr_u16(act, 0x1e00U, 0x7530U);
    CL_Actor_SetSequenceNo(act, 0);                                      // 0x0044044b
    for (int32_t i = 0; i < 4; ++i) {                                    // 0x00440453..0x00440463
      CL_Boss_AllocFlkSpawner(act, i);
    }
    CL_Actor_SetSequenceNo(act, 3);                                      // 0x00440468
    CL_Unk0043d840();                                                    // 0x0044046d
    CL_Actor_SetState(act, 0U);                                          // 0x00440474
    act[0x1d8U] = static_cast<uint8_t>(act[0x1d8U] + 1U);
    CL_Cpc_SetMotionClip(act, 0U);                                       // 0x00440489
    return;                                                              // 0x00440495 (no fallthrough)
  }
  if (d8 != 1U) return;                                                  // 0x0044031c
  CL_Enemy_TickCore_004779e0(act);                                       // 0x00440324
  uint8_t* sph_base = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x1e28U));
  const uint32_t cnt = act[0x1e21U];
  const float* pos = reinterpret_cast<const float*>(act + 0x750U);
  for (uint32_t i = 0U; i < cnt; ++i) {                                  // 0x00440340..0x00440375
    const uint32_t bone_idx = kSpheres_005918c8[i * 8U + 7U];
    const uint8_t* bone = cl_ptr32_decode<const uint8_t>(rd_u32(act, 0x2e4U + bone_idx * 4U));
    CL_TempMat_Load(bone + 0xc0U);
    float* dst = reinterpret_cast<float*>(sph_base + 0x10U + i * 0x20U);
    CL_TempMat_TransformVec3Mat(dst, reinterpret_cast<const float*>(&kSpheres_005918c8[i * 8U + 4U]));
    CL_Vec4_SubProxy(dst, dst, pos);
  }
}

// 0x00441f00 (bounds 0x00441f00..0x00441fca, slots 0x14/0x3a main tick)
extern "C" void CL_CDECL CL_Enemy_VA_00441f00(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  const uint8_t d8 = act[0x1d8U];
  if (d8 > 1U) return;                                                   // 0x00441f15..0x00441f26
  if (d8 == 0U) {
    act[0x1e13U] = 0U;
    std::memcpy(act + 0x1e88U, kSpheres_005919d8, sizeof(kSpheres_005919d8)); // 0x00441f27..0x00441f3a
    act[0x1e21U] = 6U;                                                   // 0x00441f42
    wr_u32(act, 0x1e28U, cl_ptr32_encode(act + 0x1e88U));                // 0x00441f4b
    act[0x1d8U] = static_cast<uint8_t>(act[0x1d8U] + 1U);                // 0x00441f51
  }
  CL_Enemy_TickCore_004779e0(act);                                       // 0x00441f58
  if (rd_u16(act, 0x1e88U + 0xc6U) != 0U) {                              // 0x00441f60
    uint8_t* sph_base = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x1e28U));
    const uint32_t cnt = act[0x1e21U];
    const float* pos = reinterpret_cast<const float*>(act + 0x750U);
    for (uint32_t i = 0U; i < cnt; ++i) {                                // 0x00441f82..0x00441fb7
      const uint32_t bone_idx = kSpheres_005919d8[i * 8U + 7U];
      const uint8_t* bone = cl_ptr32_decode<const uint8_t>(rd_u32(act, 0x2e4U + bone_idx * 4U));
      CL_TempMat_Load(bone + 0xc0U);
      float* dst = reinterpret_cast<float*>(sph_base + 0x10U + i * 0x20U);
      CL_TempMat_TransformVec3Mat(dst, reinterpret_cast<const float*>(&kSpheres_005919d8[i * 8U + 4U]));
      CL_Vec4_SubProxy(dst, dst, pos);
    }
  }
  wr_u16(act, 0x1e88U + 0xc6U, 1U);                                      // 0x00441fbe
}

// 0x00443080 (bounds 0x00443080..0x00443215, slot 0x15 B005 main tick)
extern "C" void CL_CDECL CL_Enemy_VA_00443080(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  const uint8_t d8 = act[0x1d8U];
  if (d8 > 1U) return;                                                   // 0x00443090..0x0044309d
  if (d8 == 0U) {
    act[0x1e13U] = 0U;
    uint8_t* sp = static_cast<uint8_t*>(CL_WaveSpawner_Alloc());         // 0x004430a4
    wr_u32(act, 0x1e88U, cl_ptr32_encode(sp));
    wr_u32(sp, 0xa0U, cl_ptr32_encode(reinterpret_cast<const void*>(&CL_WaveSpawner_CheckRelease)));
    wr_u32(sp, 0xa4U, rd_u32(act, 0U));
    sp[0xafU] = 0x10U;
    uint8_t* bone = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x2f0U));
    if (bone != nullptr) {
      std::memcpy(act + 0x1e8cU, bone + 0x8c8U, 16U);                    // 0x004430dd..0x00443101
    }
    wr_u32(act, 0x1e9cU, 0U);
    wr_u32(act, 0x1ea0U, 0U);
    wr_u32(act, 0x1ea4U, 0U);
    wr_u32(act, 0x1ea8U, 0U);
    wr_u16(act, 0x1a4U, 0U);
    act[0x1df9U] = 0U;
    act[0x1d8U] = static_cast<uint8_t>(act[0x1d8U] + 1U);
    CL_Actor_SetState(act, 0x10U);                                       // 0x00443131
    cl_b005_init_phase_00443630(act);                                    // 0x00443137
    act[0x1ed1U] = 0U;
    wr_u16(act, 0x1ef6U, 0U);
    act[0x1eceU] = 0U;
    act[0x1ecfU] = 0U;
    act[0x1ed0U] = 0U;
    act[0x1ee0U] = 0U;
    wr_u16(act, 0x1ed8U, 0U);
    for (int i = 0; i < 8; ++i) {                                        // 0x0044316b..0x0044317f
      s_B005Portals_0067fdb0[i].state = 0;
      s_B005Portals_0067fdb0[i].timer = 0;
    }
    for (int i = 0; i < 4; ++i) {                                        // 0x00443181..0x00443191
      s_B005Crawlers_0067fc88[i].life = 0;
    }
    std::memset(CL_GLOBAL_PTR(uint32_t, g_Unk0067fd68, 0x0067fd68), 0, 16U * 4U); // 0x00443194..0x004431a0
    wr_u16(act, 0x1ed4U, rd_u16(act, 0x1e0cU));                          // 0x004431ab
    CL_Unk00442070(-1);                                                  // 0x004431b2
  }
  CL_Enemy_TickCore_004779e0(act);                                       // 0x004431bc
  CL_Boss_TickAmbientSeTimers(act);                                      // 0x004431c2
  act[0x1e20U] = 0U;
  wr_u32(act, 0x220U, 0U);
  wr_u32(act, 0x21cU, 0U);
  wr_u32(act, 0x218U, 0U);
  wr_u32(act, 0x214U, 0U);
  cl_b005_tick_dmg_anim_00443000(act);                                   // 0x004431e6
  using PhaseFn = void(CL_CDECL*)(uint8_t*);
  const uint32_t ph_h = rd_u32(act, 0x1eecU);
  if (ph_h != 0U) {
    reinterpret_cast<PhaseFn>(cl_ptr32_decode<void>(ph_h))(act);         // 0x004431ec
  }
  cl_b005_tick_height_00443fa0(act);                                     // 0x004431f3
  if (menu_slot_u8(0x00ad6384U)[0] == 0U) {                              // 0x004431f8..0x00443202
    cl_b005_tick_portals_00443220(act);                                  // 0x00443205
    cl_b005_tick_crawlers_004433e0(act);                                 // 0x0044320b
  }
}
