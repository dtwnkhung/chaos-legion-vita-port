// Clean C++ decompilation of Chaos Legion enemy work pool, lifecycle,
// .ALG AI VM interpreter (0x004fd6f0..0x00501ca4), target search/cone,
// Prologue species state handlers (E007/E044, E009, E014, E047),
// enemy hit/knockback/death resolution, and Sieg sword hit detection.
// @file cl_enemy_ai.cpp

#include "cl_resolve_miss.h"
#include "cl_port_guard.h"
#include "cl_types.h"
#include "cl_globals.h"
#include "cl_platform.h"
#include "cl_enemy_tables.inc"
#include "cl_all_actor_tables.inc"
#include "cl_enemy_sp_tables.inc"

#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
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
extern "C" void*          CL_CDECL CL_VfsPool_Alloc(uint32_t size, int32_t list_idx);
extern "C" void           CL_CDECL CL_VfsPool_Free(void* ptr, int32_t list_idx);
extern "C" uint32_t       CL_CDECL CL_Handle_Alloc(void* obj);
extern "C" void           CL_CDECL CL_Handle_Free(uint32_t handle);
extern "C" void*          CL_CDECL CL_Handle_Resolve(uint32_t handle);
extern "C" uint32_t       CL_CDECL CL_Rand16(void);                                                                  // 0x004facd0
extern "C" void           CL_CDECL CL_Boss_TickGrabThrowA0045ade0(void* actor);                                        // 0x0045ade0
extern "C" void*          CL_CDECL CL_Fx_SpawnE047Portal(const float* pos4, void* owner_actor);                      // 0x00496ab0
extern "C" void           CL_CDECL CL_Sound_PlayActorCatSe(uint32_t cat, int32_t idx, const float* pos, void* act);  // 0x00480d90
extern "C" void*          CL_CDECL CL_Enemy_Spawn(void* spawner, int32_t team, const void* ent16);                   // 0x005025e0
extern "C" uint32_t       CL_CDECL CL_Cpc_LoadSlot(int16_t slot_id);
extern "C" void*          CL_CDECL CL_Cpc_GetSlot(int32_t slot_id);
extern "C" void           CL_CDECL CL_Actor_BindCpcModels(uint8_t* actor, int16_t slot_id);
extern "C" void           CL_CDECL CL_ActorList_Append(uint8_t* actor);
extern "C" void           CL_CDECL CL_Stage_BindActorSlot(uint8_t* actor, const float* pos);
extern "C" void           CL_CDECL CL_Stage_UnbindActorSlot(uint8_t* actor);
extern "C" uint64_t       CL_CDECL CL_Stage_EvalFloor(float* floor_out, const float* pos);
extern "C" uint32_t       CL_CDECL CL_Cpc_SetMotionClip(void* actor, uint32_t motion_id);
extern "C" uint32_t       CL_CDECL CL_Cpc_SetMotionAndEval(void* actor, uint32_t motion_id);
extern "C" uint32_t       CL_CDECL CL_Cpc_SetMotionClipBlend(void* actor, uint32_t motion_id, uint32_t blend);
extern "C" void           CL_CDECL CL_Cpc_EnableLayer(void* skel, uint32_t layer);
extern "C" uint32_t       CL_CDECL CL_Cpc_DisableLayer(void* skel, uint32_t layer);
extern "C" void*          CL_CDECL CL_Alg_LoadP00(int32_t idx);
extern "C" void           CL_CDECL CL_Actor_SetState(void* actor_obj, uint8_t new_state);
extern "C" uint32_t       CL_CDECL CL_Rand16(void);
extern "C" void*          CL_CDECL CL_Legion_GetActorDesc(uint16_t slot_id);
extern "C" float          CL_CDECL CL_Vec3_DotRaw(const float* a, const float* b);
extern "C" float          CL_CDECL CL_Vec3_Atan2XZ(const float* v);
extern "C" float          CL_CDECL CL_Vec3_Atan2DeltaXZ(const float* a, const float* b);
extern "C" float          CL_CDECL CL_Vec3_LenXZ(const float* v);
extern "C" float          CL_CDECL CL_Vec3_SetLen(float* out4, const float* in4, float len);
extern "C" float          CL_CDECL CL_Vec3_LengthProxy(const float* v);
extern "C" void           CL_CDECL CL_Vec4_FromYawXZ(float* out4, float yaw);
extern "C" void           CL_CDECL CL_Vec4_AddProxy(float* out, const float* a, const float* b);
extern "C" void           CL_CDECL CL_Vec4_SubProxy(float* out, const float* a, const float* b);
extern "C" void           CL_CDECL CL_Vec4_ScaleProxy(float* out, const float* v, float s);
extern "C" void           CL_CDECL CL_Vec4_Sub(float* out, const float* a, const float* b);
extern "C" void           CL_CDECL CL_Vec4_Scale(float* out, const float* v, float scale);
extern "C" void           CL_CDECL CL_TempMat_Load(const float* m);
extern "C" void           CL_CDECL CL_TempMat_TransformVec3Mat(float* out4, const float* in3);
extern "C" void           CL_CDECL CL_Color_UnpackSignedBytesToVec4(float* out4, uint32_t packed);
extern "C" float          CL_CDECL CL_Math_Fabs(float x);
extern "C" void           CL_CDECL CL_Camera_GetLockOnAimPos(float* out4, const void* actor);
extern "C" uint32_t       CL_CDECL CL_Camera_AreActorsOutsideRadii(const void* a, const void* b);
extern "C" void           CL_CDECL CL_StageCutscene_Start(uint8_t arg1, uint8_t arg2, uint8_t arg3);
extern "C" uint32_t       CL_CDECL CL_Actors_CheckAttackOverlap(void* act_a, void* act_b);
extern "C" void           CL_CDECL CL_StageDoor_TickSimple(void* actor_obj);
extern "C" void           CL_CDECL CL_Actor_SetHitFlashFlag400(void* actor);
extern "C" void           CL_CDECL CL_Actor_SetHitFlashFlag800(void* actor);
extern "C" void           CL_CDECL CL_Actor_ResetCombatFlags(void* actor, uint8_t keep);
extern "C" void           CL_CDECL CL_Squad_AttachActor(void* squad_ptr, void* actor_obj);
extern "C" void           CL_CDECL CL_Fx_DispatchHitSpark(const float* pos4, const float* dir4, void* actor_obj, uint32_t flags);
extern "C" void           CL_CDECL CL_SoulOrb_Spawn(const float* pos4, const float* dir4, int32_t kind);
extern "C" void           CL_CDECL CL_Gcs_PostEvent(uint32_t event_id);
extern "C" void           CL_CDECL CL_Player_StepVel(void* actor_obj);
extern "C" void           CL_CDECL CL_Player_ApplyVelThunk(void* actor_obj);
extern "C" void           CL_CDECL CL_Player_ZeroVel(void* actor_obj);
extern "C" void           CL_CDECL CL_Player_ResetComboState(void* actor_obj);
extern "C" void           CL_CDECL CL_Player_LerpYaw(void* actor_obj, float target_yaw, float step);
extern "C" uint32_t       CL_CDECL CL_Player_CheckFootGround(const void* actor_obj);
extern "C" uint32_t       CL_CDECL CL_Player_CheckLandingAllFeet(const void* actor_obj);
extern "C" uint32_t       CL_CDECL CL_Player_CheckRunSteer(void* actor_obj);
extern "C" uint32_t       CL_CDECL CL_Player_CheckFall(void* actor_obj);
extern "C" void           CL_CDECL CL_Player_StepTurnVel(void* actor_obj, float frames, float dist);
extern "C" void           CL_CDECL CL_Player_ImpulseMoveIdx(void* actor_obj, int32_t idx);
extern "C" int32_t        CL_CDECL CL_Sound_ActorSlotToTableIdx(uint16_t slot_id);
extern "C" void           CL_CDECL CL_Sound_PlayActorCatSe(uint32_t cat, int32_t idx, const float* pos, void* actor_obj);
extern "C" void           CL_CDECL CL_Vec4_Copy(void* dst, const void* src);
extern "C" float          CL_CDECL CL_Vec3_Length(const float* v);
extern "C" void           CL_CDECL CL_FxActor_ClearTrailWork(uint8_t* actor);
extern "C" void           CL_CDECL CL_Fx_SpawnLandDust(const float* pos4);
extern "C" void           CL_CDECL CL_Fx_SpawnSlamShockwave(const float* pos4);
extern "C" void           CL_CDECL CL_Fx_SpawnDeathAura(const void* actor_obj, uint16_t dur);
extern "C" void*          CL_CDECL CL_Fx_SpawnDisintegrateTask00491e50(void* actor_ptr);
extern "C" void*          CL_CDECL CL_StageItem_Spawn(const uint8_t* ent_desc, int32_t item_id, uint16_t lifetime);
extern "C" void           CL_CDECL CL_Gcs_QueueBanner(uint32_t banner_id);
extern "C" uint32_t       CL_CDECL CL_Fx_RandVec3Range(float* out4, float range);          // 0x004fd350
extern "C" void           CL_CDECL CL_Enemy_CheckAreaFreezeTarget(void* actor);            // 0x004805b0
extern "C" void           CL_CDECL CL_Sound_TickActorAnimSe(void* actor_obj);              // 0x00482020
extern "C" void           CL_CDECL CL_Enemy_TickOrbDrop_0047ed40(void* actor, uint32_t interval);
extern "C" void           CL_CDECL CL_Enemy_TickCore_004779e0(void* actor);
extern "C" void           CL_CDECL CL_NoOp_00405ba0(void);
extern "C" uint32_t       CL_CDECL CL_Unk004546a0(void* actor);                       // 0x004546a0
extern "C" uint32_t       CL_CDECL CL_Unk004544f0(void* actor);                       // 0x004544f0
extern "C" uint32_t       CL_CDECL CL_Player_TryEvadeOrGuardTransition(void* actor);  // 0x004544c0
extern "C" uint32_t       CL_CDECL CL_Unk00454530(void* actor);                       // 0x00454530
extern "C" uint32_t       CL_CDECL CL_Player_CheckMoveOrTurnStart(void* actor);       // 0x004545a0
extern "C" void           CL_CDECL CL_Unk004537d0(void* actor, int32_t code);         // 0x004537d0
extern "C" int32_t        CL_CDECL CL_Actor_FindNearest4Enemies(
    void* actor, float min_dist, float max_dist, float max_yaw_diff, int32_t check_above); // 0x00505e20
extern "C" int32_t        CL_CDECL CL_Stage_CheckWall(
    float* out_pos, const float* pos_orig, const float* pos_target, const float* wall_params); // 0x00503fb0
extern "C" float          CL_CDECL CL_Unk0047e290(const void* a, const void* b);         // 0x0047e290
extern "C" void           CL_CDECL CL_Unk0047eb80(
    void* actor, float dur, float height, const float* target_pos);                       // 0x0047eb80

#define g_StageRunKills_00afd8e0      CL_GLOBAL_VAR(uint32_t, g_StageRunKills_00afd8e0, 0x00afd8e0)
#define g_StageAssistDropCnt_00afd8e8 CL_GLOBAL_VAR(uint32_t, g_StageAssistDropCnt_00afd8e8, 0x00afd8e8)

// --- Forward declarations in this translation unit -------------------------
extern "C" uint32_t CL_CDECL CL_Rand16_B(void);
extern "C" uint32_t CL_CDECL CL_Enemy_IsIdleAnimReady(const void* actor);
extern "C" void     CL_CDECL CL_Sound_InitIdleSeTimer(void* actor);
extern "C" void     CL_CDECL CL_Sound_TickIdleSeTimer(void* actor);
extern "C" void     CL_CDECL CL_Enemy_TickInvuln(void* actor);
extern "C" void     CL_CDECL CL_Enemy_State0_IdleInit(void* actor);
extern "C" void     CL_CDECL CL_Enemy_State0_IdleTick(void* actor);
extern "C" void     CL_CDECL CL_Enemy_State1_TurnWalkInit(void* actor);
extern "C" void     CL_CDECL CL_Enemy_State1_TurnTick(void* actor);
extern "C" void     CL_CDECL CL_Enemy_State3_RunInit(void* actor);
extern "C" void     CL_CDECL CL_E009_State2_WalkTick(void* actor);
extern "C" void     CL_CDECL CL_E009_State3_RunTick(void* actor);
extern "C" void     CL_CDECL CL_Enemy_State4_JumpInit(void* actor);
extern "C" void     CL_CDECL CL_Enemy_State4_JumpTick(void* actor);
extern "C" void     CL_CDECL CL_Enemy_State5_LandInit(void* actor);
extern "C" void     CL_CDECL CL_Enemy_State5_LandTick(void* actor);
extern "C" void     CL_CDECL CL_Enemy_State7_Init(void* actor);
extern "C" void     CL_CDECL CL_Enemy_State8_Init(void* actor);
extern "C" void     CL_CDECL CL_Enemy_State8_Tick(void* actor);
extern "C" void     CL_CDECL CL_Enemy_State9_FallInit(void* actor);
extern "C" void     CL_CDECL CL_Enemy_State9_FallTick(void* actor);
extern "C" void     CL_CDECL CL_Enemy_State10_DownInit(void* actor);
extern "C" void     CL_CDECL CL_Enemy_State10_DownTick(void* actor);
extern "C" void     CL_CDECL CL_B008_RenderHook_00435280(void* actor, int32_t draw_mode, int32_t hook_idx); // 0x00435280
extern "C" void     CL_CDECL CL_Enemy_State11_DownInit(void* actor);
extern "C" void     CL_CDECL CL_Enemy_State11_DownTick(void* actor);
extern "C" void     CL_CDECL CL_E009_State12_WaitInit(void* actor);
extern "C" void     CL_CDECL CL_E009_State12_WaitTick(void* actor);
extern "C" void     CL_CDECL CL_Enemy_State16_SpInit(void* actor);
extern "C" void     CL_CDECL CL_Enemy_State16_SpTick(void* actor);
extern "C" void     CL_CDECL CL_Enemy_State17_HitInit(void* actor);
extern "C" void     CL_CDECL CL_Enemy_State17_HitTick(void* actor);
extern "C" void     CL_CDECL CL_E009_State16_SpDispatch(void* actor);
extern "C" void     CL_CDECL CL_Enemy_SpWaitAnimEnd(void* actor);
extern "C" void     CL_CDECL CL_Enemy_SpReturnIdle(void* actor);
extern "C" void     CL_CDECL CL_Enemy_SpGrabSlam(void* actor);
extern "C" void     CL_CDECL CL_E009_Sp5_GrabSlam(void* actor);
extern "C" void     CL_CDECL CL_E009_Sp6_LeapAttack(void* actor);
extern "C" void     CL_CDECL CL_E009_Sp7_AimedLeapAttack(void* actor);
extern "C" void     CL_CDECL CL_E009_Sp8_Backhop(void* actor);
extern "C" uint32_t CL_CDECL CL_Enemy_CheckLedgeHeight(const void* actor);
extern "C" uint32_t CL_CDECL CL_Player_CheckUkemiRecovery(void* actor);
extern "C" void     CL_CDECL CL_Enemy_TriggerDeathFx(void* actor);
extern "C" uint32_t CL_CDECL CL_Enemy_CheckDeathFree(void* actor);
extern "C" void     CL_CDECL CL_Enemy_ReapplyQueuedHit(void* actor);
extern "C" void     CL_CDECL CL_Enemy_Hit0_Init(void* actor);
extern "C" void     CL_CDECL CL_Enemy_Hit0_Tick(void* actor);
extern "C" void     CL_CDECL CL_Enemy_Hit1_Init(void* actor);
extern "C" void     CL_CDECL CL_Enemy_Hit1_Tick(void* actor);
extern "C" void     CL_CDECL CL_Enemy_Hit2_Init(void* actor);
extern "C" void     CL_CDECL CL_Enemy_Hit2_Tick(void* actor);
extern "C" void     CL_CDECL CL_Enemy_Hit3_Init(void* actor);
extern "C" void     CL_CDECL CL_Enemy_Hit3_Tick(void* actor);
extern "C" void     CL_CDECL CL_Enemy_Hit4_Init(void* actor);
extern "C" void     CL_CDECL CL_Enemy_Hit4_Tick(void* actor);
extern "C" void     CL_CDECL CL_Enemy_Hit5_Init(void* actor);
extern "C" void     CL_CDECL CL_Enemy_Hit5_Tick(void* actor);
extern "C" void     CL_CDECL CL_Enemy_Hit6_Init(void* actor);
extern "C" void     CL_CDECL CL_Enemy_Hit6_Tick(void* actor);
extern "C" void     CL_CDECL CL_Enemy_Hit7_Init(void* actor);
extern "C" void     CL_CDECL CL_Enemy_Hit7_Tick(void* actor);
extern "C" void     CL_CDECL CL_Enemy_Hit8_Init(void* actor);
extern "C" void     CL_CDECL CL_Enemy_Hit8_Tick(void* actor);
extern "C" void     CL_CDECL CL_Enemy_Hit9_Init(void* actor);
extern "C" void     CL_CDECL CL_Enemy_Hit9_Tick(void* actor);
extern "C" void     CL_CDECL CL_Enemy_TickMain(void* actor);
extern "C" void     CL_CDECL CL_Enemy_FreeAndDrop(void* actor);
extern "C" void     CL_CDECL CL_Alg_RunVm(void* actor);
extern "C" uint32_t CL_CDECL CL_Alg_SelectState(void* actor, uint32_t alg_state);
extern "C" uint32_t CL_CDECL CL_Alg_PickNextState(void* actor);
extern "C" void     CL_CDECL CL_Enemy_AiStep(void* actor);
extern "C" uint32_t CL_CDECL CL_Enemy_PickAlgBand(const uint8_t* hdr, float dist);
extern "C" uint32_t CL_CDECL CL_Combat_ResolveHitAndTrigger(void* actor);
extern "C" uint32_t CL_CDECL CL_Combat_ApplyDamageHit(void* target, void* attacker, const uint8_t* hit_info);
extern "C" void*    CL_CDECL CL_Player_FindSwordHitTarget(void* actor);
extern "C" uint32_t CL_CDECL CL_Player_TrySwordStrike(void* actor, void* unused_b, uint32_t target_h);
extern "C" void     CL_CDECL CL_Spawner_UnlinkEnemy(void* actor);
extern "C" void     CL_CDECL CL_Alg_ClearTarget(void* actor);
extern "C" void     CL_CDECL CL_Enemy_Sp5_GrabSlamThunk0046cff0(void* actor);
extern "C" void     CL_CDECL CL_Enemy_FireballVolleyState0046ba10(void* actor);
extern "C" void     CL_CDECL CL_Enemy_JumpLandStateTick(void* actor);
extern "C" void     CL_CDECL CL_Enemy_SpinJumpAttackTick(void* actor);
extern "C" void     CL_CDECL CL_Enemy_HopAttackTick(void* actor);
extern "C" void     CL_CDECL CL_Enemy_DropInAndLandTick(void* actor);
extern "C" void     CL_CDECL CL_Unk00467740(void* actor);
extern "C" void     CL_CDECL CL_Unk0046ddc0(void* actor);
extern "C" void     CL_CDECL CL_Enemy_TickDashAttack0046de00(void* actor);
extern "C" void     CL_CDECL CL_Enemy_Sp0_StandUp(void* actor);
extern "C" void CL_CDECL CL_Enemy_TickDebrisDeath00436980(void* actor_ptr); // 0x00436980
extern "C" void CL_CDECL CL_Unk00436d80(void* actor); // 0x00436d80
extern "C" void CL_CDECL CL_Unk00436dd0(void* actor); // 0x00436dd0
extern "C" void CL_CDECL CL_Enemy_FadeOutTriggerFxAndFree(void* actor); // 0x004370f0
extern "C" void CL_CDECL CL_Boss_HitReactClipAndSe(void* actor); // 0x004371a0
extern "C" void CL_CDECL CL_Boss_TickSpinningBlade004371f0(uint8_t* actor); // 0x004371f0
extern "C" void CL_CDECL CL_Enemy_TickMeteorTarget00437fd0(void* actor_ptr); // 0x00437fd0
extern "C" void CL_CDECL CL_Boss_AttackSubState00438450(void* actor); // 0x00438450
extern "C" void CL_CDECL CL_Enemy_TickBossRoarFan00440a90(void* actor_ptr); // 0x00440a90
extern "C" void CL_CDECL CL_Enemy_TickBossRoarWave00440ba0(void* actor_ptr); // 0x00440ba0
extern "C" void CL_CDECL CL_Boss_StompShakeShockwaveTick(void* actor); // 0x00440cd0
extern "C" void CL_CDECL CL_Enemy_TickSlamShockwave00440dc0(void* actor_ptr); // 0x00440dc0
extern "C" void CL_CDECL CL_Unk00441880(void* actor); // 0x00441880
extern "C" void CL_CDECL CL_Unk00441a90(void* actor); // 0x00441a90
extern "C" void CL_CDECL CL_Unk00441ec0(void* actor); // 0x00441ec0
extern "C" void CL_CDECL CL_Unk004445a0(void* actor); // 0x004445a0
extern "C" void CL_CDECL CL_Boss_PlayPhaseClipAndAdvance(void* actor); // 0x00446e70
extern "C" void CL_CDECL CL_Unk00446f10(void* actor); // 0x00446f10
extern "C" void CL_CDECL CL_Boss_TickMultiSlamAttack004475b0(void* actor_ptr); // 0x004475b0
extern "C" void CL_CDECL CL_Unk004488b0(void* actor); // 0x004488b0
extern "C" void CL_CDECL CL_Enemy_TickStunAnim(void* actor); // 0x004489b0
extern "C" void CL_CDECL CL_Unk00448c50(void* actor); // 0x00448c50
extern "C" void CL_CDECL CL_Boss_TickFootstepMove00448cb0(void* actor); // 0x00448cb0
extern "C" void CL_CDECL CL_Enemy_MoveInitOrIdle(void* actor); // 0x00448d60
extern "C" void CL_CDECL CL_Enemy_TickSpinDebrisSlam00449360(void* actor_ptr); // 0x00449360
extern "C" void CL_CDECL CL_Unk004494c0(void* actor); // 0x004494c0
extern "C" void CL_CDECL CL_Unk00449f80(void* actor); // 0x00449f80
extern "C" void CL_CDECL CL_Boss_TickGroundPound0044a590(void* actor); // 0x0044a590
extern "C" void CL_CDECL CL_Boss_TriggerChildAndSeTick(void* actor); // 0x0044a6d0
extern "C" void CL_CDECL CL_Boss_TickSlamRecover0044a780(void* actor); // 0x0044a780
extern "C" void CL_CDECL CL_Boss_SlashTrailAndShockwaveTick(void* actor); // 0x0044a8a0
extern "C" void CL_CDECL CL_Enemy_BossBeamComboA0044a9e0(void* actor_ptr); // 0x0044a9e0
extern "C" void CL_CDECL CL_Enemy_BossBeamComboB0044ac10(void* actor_ptr); // 0x0044ac10
extern "C" void CL_CDECL CL_Boss_DoubleSlamAndTurnTick(void* actor); // 0x0044af00
extern "C" void CL_CDECL CL_Enemy_TickSpawnWavePreset0044b300(void* actor_ptr); // 0x0044b300
extern "C" void CL_CDECL CL_Boss_TickSummonPartner0044b370(void* actor); // 0x0044b370
extern "C" void CL_CDECL CL_Enemy_MoveInitSwitch(void* actor); // 0x0044bd20
extern "C" void CL_CDECL CL_Boss_ChargeAttackTick(void* actor); // 0x0044bde0
extern "C" void CL_CDECL CL_Unk0044bff0(void* actor); // 0x0044bff0
extern "C" void CL_CDECL CL_Unk0044c290(void* actor); // 0x0044c290
extern "C" void CL_CDECL CL_Unk0044c720(void* actor); // 0x0044c720
extern "C" void CL_CDECL CL_Unk0044d0b0(void* actor); // 0x0044d0b0
extern "C" void CL_CDECL CL_Enemy_TickDieAndExplode0044d2f0(void* actor_ptr); // 0x0044d2f0
extern "C" void CL_CDECL CL_Unk0044d330(void* actor); // 0x0044d330
extern "C" void CL_CDECL CL_Unk0044f5b0(void* actor); // 0x0044f5b0
extern "C" void CL_CDECL CL_Player_AttackCooldownUpdate(uint8_t* act); // 0x0044f670
extern "C" void CL_CDECL CL_Player_SubstateSummon(void* actor_obj); // 0x0044fa70
extern "C" void CL_CDECL CL_Player_SubstateForce(void* actor_obj); // 0x00451010
extern "C" void CL_CDECL CL_Player_SubstateRecall(void* actor_obj); // 0x00451290
extern "C" void CL_CDECL CL_Enemy_StartDirectionalHit00468930(void* actor); // 0x00468930
extern "C" void CL_CDECL CL_Enemy_DispatchState00468b90(void* actor_v); // 0x00468b90
extern "C" void CL_CDECL CL_Enemy_RollChargeAttackTick(void* actor); // 0x00469ed0
extern "C" void CL_CDECL CL_Enemy_TurnInitOrTick(void* actor); // 0x0046a160
extern "C" void CL_CDECL CL_Enemy_MoveInitSpeedTable(void* actor); // 0x0046a1d0
extern "C" void CL_CDECL CL_Enemy_DispatchState0046a220(void* actor_v); // 0x0046a220
extern "C" void CL_CDECL CL_Unk0046a2a0(void* actor); // 0x0046a2a0
extern "C" void CL_CDECL CL_Unk0046a330(void* actor); // 0x0046a330
extern "C" void CL_CDECL CL_Unk0046a3a0(void* actor); // 0x0046a3a0
extern "C" void CL_CDECL CL_Unk0046a400(void* actor); // 0x0046a400
extern "C" void CL_CDECL CL_Enemy_StrafeAdvanceTick0046c550(void* actor); // 0x0046c550
extern "C" void CL_CDECL CL_Enemy_StrafeMoveInit(void* actor); // 0x0046cb10
extern "C" void CL_CDECL CL_Unk0046ce80(void* actor); // 0x0046ce80
extern "C" void CL_CDECL CL_Unk0046ceb0(void* actor); // 0x0046ceb0
extern "C" void CL_CDECL CL_Enemy_ResetIdleDesc0046cee0(void* actor_v); // 0x0046cee0
extern "C" void CL_CDECL CL_Unk0046da10(void* actor); // 0x0046da10
extern "C" void CL_CDECL CL_Unk0046da90(void* actor); // 0x0046da90
extern "C" void CL_CDECL CL_Unk0046e270(void* actor); // 0x0046e270
extern "C" void CL_CDECL CL_Enemy_SpawnScatterHopTick(void* actor); // 0x0046e2c0
extern "C" void CL_CDECL CL_Unk0046eb10(void* actor); // 0x0046eb10
extern "C" void CL_CDECL CL_Unk0046ebd0(void* actor); // 0x0046ebd0
extern "C" void CL_CDECL CL_Enemy_ChaseMoveTick(void* actor); // 0x0046ec50
extern "C" void CL_CDECL CL_Enemy_MoveInitNoBlend(void* actor); // 0x0046ed20
extern "C" void CL_CDECL CL_Unk0046ee20(void* actor); // 0x0046ee20
extern "C" void CL_CDECL CL_Unk0046eea0(void* actor); // 0x0046eea0
extern "C" void CL_CDECL CL_Unk0046efe0(void* actor); // 0x0046efe0
extern "C" void CL_CDECL CL_Unk0046f020(void* actor); // 0x0046f020
extern "C" void CL_CDECL CL_Unk0046f070(void* actor); // 0x0046f070
extern "C" void CL_CDECL CL_Unk0046f0d0(void* actor); // 0x0046f0d0
extern "C" void CL_CDECL CL_Enemy_FlyAwayAndDespawnTick(void* actor); // 0x0046f170
extern "C" void CL_CDECL CL_Enemy_DeathFadeAlphaTick(void* actor); // 0x0046f4b0
extern "C" void CL_CDECL CL_Enemy_DispatchState0046fca0(void* actor_v); // 0x0046fca0
extern "C" void CL_CDECL CL_Enemy_DeathFadeOnFrameTick(void* actor); // 0x0046fd20
extern "C" void CL_CDECL CL_Unk0046fdf0(void* actor); // 0x0046fdf0
extern "C" void CL_CDECL CL_Enemy_TickStrafeMove00470390(void* actor); // 0x00470390
extern "C" void CL_CDECL CL_Unk004709a0(void* actor); // 0x004709a0
extern "C" void CL_CDECL CL_Enemy_DispatchPatrol4Way00470c80(void* actor); // 0x00470c80
extern "C" void CL_CDECL CL_Unk00470d00(void* actor); // 0x00470d00
extern "C" void CL_CDECL CL_Enemy_StrafeMoveTick(void* actor); // 0x00470d50
extern "C" void CL_CDECL CL_Enemy_StrafeVelInit(void* actor); // 0x00470e60
extern "C" void CL_CDECL CL_Unk00470f50(void* actor); // 0x00470f50
extern "C" void CL_CDECL CL_Unk00470fe0(void* actor); // 0x00470fe0
extern "C" void CL_CDECL CL_Enemy_DispatchPatrol00471260(void* actor); // 0x00471260
extern "C" void CL_CDECL CL_Unk004717d0(void* actor); // 0x004717d0
extern "C" void CL_CDECL CL_Enemy_WalkYawTrackTick(void* actor); // 0x00471800
extern "C" void CL_CDECL CL_Unk004719f0(void* actor); // 0x004719f0
extern "C" void CL_CDECL CL_Enemy_DispatchState004720b0(void* actor_v); // 0x004720b0
extern "C" void CL_CDECL CL_Enemy_IdleInitClipTable(void* actor); // 0x00472200
extern "C" void CL_CDECL CL_Unk004722c0(void* actor); // 0x004722c0
extern "C" void CL_CDECL CL_Enemy_MoveInitVariant2a(void* actor); // 0x00472540
extern "C" void CL_CDECL CL_Unk00472720(void* actor); // 0x00472720
extern "C" void CL_CDECL CL_Unk00472930(void* actor); // 0x00472930
extern "C" void CL_CDECL CL_Enemy_DeathAnimAndFreeTick(void* actor); // 0x00472980
extern "C" void CL_CDECL CL_Enemy_AttackCooldownTick(void* actor); // 0x00472c20
extern "C" void CL_CDECL CL_Enemy_StartAttackCooldown(void* actor); // 0x00472d30
extern "C" void CL_CDECL CL_Unk00472dd0(void* actor); // 0x00472dd0
extern "C" void CL_CDECL CL_Unk00472e50(void* actor); // 0x00472e50
extern "C" void CL_CDECL CL_Unk00472ee0(void* actor); // 0x00472ee0
extern "C" void CL_CDECL CL_Enemy_LeapAndLandTick(void* actor); // 0x00472f10
extern "C" void CL_CDECL CL_Enemy_MultiBackHopTick(void* actor); // 0x00473340
extern "C" void CL_CDECL CL_Unk00473700(void* actor); // 0x00473700
extern "C" void CL_CDECL CL_Enemy_StrafeMoveTick00473750(void* actor); // 0x00473750
extern "C" void CL_CDECL CL_Unk00473ff0(void* actor); // 0x00473ff0
extern "C" void CL_CDECL CL_Unk00474080(void* actor); // 0x00474080
extern "C" void CL_CDECL CL_Enemy_IdleWithRandomClip2(void* actor); // 0x00474130
extern "C" void CL_CDECL CL_Unk00474ad0(void* actor); // 0x00474ad0
extern "C" void CL_CDECL CL_Unk00474b60(void* actor); // 0x00474b60
extern "C" void CL_CDECL CL_Enemy_LoopClip210Then204Tick(void* actor); // 0x00474ce0
extern "C" void CL_CDECL CL_Enemy_DashAttackAndDriftTick(void* actor); // 0x00474d90
extern "C" void CL_CDECL CL_Unk004752e0(void* actor); // 0x004752e0
extern "C" void CL_CDECL CL_Unk00475350(void* actor); // 0x00475350
extern "C" void CL_CDECL CL_Unk00475370(void* actor); // 0x00475370
extern "C" void CL_CDECL CL_Unk00475400(void* actor); // 0x00475400
extern "C" void CL_CDECL CL_Enemy_HighJumpLandTick1(void* actor); // 0x00475440
extern "C" void CL_CDECL CL_Unk004755d0(void* actor); // 0x004755d0
extern "C" void CL_CDECL CL_Enemy_TickSidestep00475620(void* actor); // 0x00475620
extern "C" void CL_CDECL CL_Enemy_TimedIdleOrSpecialTick(void* actor); // 0x00475900
extern "C" void CL_CDECL CL_Unk004759d0(void* actor); // 0x004759d0
extern "C" void CL_CDECL CL_Unk00476270(void* actor); // 0x00476270
extern "C" void CL_CDECL CL_Unk00476390(void* actor); // 0x00476390
extern "C" void CL_CDECL CL_Unk004763f0(void* actor); // 0x004763f0
extern "C" void CL_CDECL CL_Enemy_HighJumpLandTick3(void* actor); // 0x00476630
extern "C" void CL_CDECL CL_Unk004769e0(void* actor); // 0x004769e0
extern "C" void CL_CDECL CL_Enemy_TimedIdleOrSpecialTickB4(void* actor); // 0x00476a20
extern "C" void CL_CDECL CL_Unk00476b80(void* actor); // 0x00476b80
extern "C" void CL_CDECL CL_Unk00476d40(void* actor); // 0x00476d40
extern "C" void CL_CDECL CL_Unk00476fa0(void* actor); // 0x00476fa0
extern "C" void CL_CDECL CL_Enemy_Play214HoldThen216Tick(void* actor); // 0x00477480
extern "C" void CL_CDECL CL_Enemy_TickStrafeTrack00477520(void* actor); // 0x00477520
extern "C" void CL_CDECL CL_Unk004777d0(void* actor); // 0x004777d0
extern "C" void CL_CDECL CL_Unk00477810(void* actor); // 0x00477810
extern "C" void CL_CDECL CL_Unk004778a0(void* actor); // 0x004778a0
extern "C" void CL_CDECL CL_Unk00477c00(void* actor); // 0x00477c00
extern "C" void CL_CDECL CL_Boss_TickGrabThrowB0045cce0(void* actor); // 0x0045cce0
extern "C" uint32_t CL_CDECL CL_Actor_ResetSubphaseFrame(uint8_t* act, int16_t frame_val); // 0x0047fa40
extern "C" void CL_CDECL CL_GameMode_DummyIdle(void); // 0x0044e2c0
extern "C" void CL_CDECL CL_Enemy_TickFootworkAttach00436af0(void* actor_ptr); // 0x00436af0
extern "C" void CL_CDECL CL_Enemy_VA_0044f2a0(void* actor); // 0x0044f2a0
extern "C" void CL_CDECL CL_Enemy_TickDebrisSlamIntro0045c1b0(void* actor); // 0x0045c1b0
extern "C" void CL_CDECL CL_Boss_TickRoarShockwave0045b690(void* actor); // 0x0045b690
extern "C" void CL_CDECL CL_Boss_TickDoubleQuake0045bc90(void* actor); // 0x0045bc90
extern "C" void CL_CDECL CL_Boss_TickGroundSlam0045ca90(void* actor); // 0x0045ca90
extern "C" void CL_CDECL CL_Boss_TickGrabThrowC0045c730(void* actor); // 0x0045c730
extern "C" void CL_CDECL CL_Enemy_Sp5_GrabThunk00476af0(void* actor); // 0x00476af0
// G1 regular enemy handlers (cl_enemy_sp_extra.cpp)
extern "C" void CL_CDECL CL_Enemy_VA_00468c10(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_004699b0(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_0046c180(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_0046e430(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_0046f550(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_00470570(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_004706f0(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_004707d0(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_004712e0(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_00472330(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_00472350(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_00472770(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_004728e0(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_00472b10(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_00474200(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_00474560(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_00474580(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_00474900(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_00474920(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_00475020(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_00475a30(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_00475e00(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_00476430(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_00476da0(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_00477000(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_00436e60(void* actor);  // 0x00436e60
extern "C" void CL_CDECL CL_Enemy_VA_0046fe30(void* actor);  // 0x0046fe30
extern "C" void CL_CDECL CL_Enemy_VA_00470000(void* actor);  // 0x00470000
extern "C" void CL_CDECL CL_Enemy_VA_004700f0(void* actor);  // 0x004700f0
extern "C" void CL_CDECL CL_Enemy_VA_00473050(void* actor);  // 0x00473050
extern "C" void CL_CDECL CL_Enemy_VA_004360f0(void* actor);  // 0x004360f0
extern "C" void CL_CDECL CL_Enemy_VA_004361b0(void* actor);  // 0x004361b0
extern "C" void CL_CDECL CL_Enemy_VA_00436210(void* actor);  // 0x00436210
extern "C" void CL_CDECL CL_Enemy_VA_00436a10(void* actor);  // 0x00436a10
extern "C" void CL_CDECL CL_Enemy_VA_00437740(void* actor);  // 0x00437740
extern "C" uint32_t CL_CDECL CL_Enemy_VA_00439c00(void* actor, const uint8_t* atk_desc, void* attacker_v);  // 0x00439c00
extern "C" void CL_CDECL CL_Enemy_VA_0044d1f0(void* actor);  // 0x0044d1f0
extern "C" void CL_CDECL CL_Enemy_VA_0044d250(void* actor);  // 0x0044d250
extern "C" void CL_CDECL CL_Enemy_VA_0044f5e0(void* actor);  // 0x0044f5e0
extern "C" void CL_CDECL CL_Player_SubstateAssist(void* actor_obj);  // 0x00450dd0
extern "C" void CL_CDECL CL_Player_VA_00450df0(void* actor); // 0x00450df0
extern "C" void CL_CDECL CL_Player_VA_004513c0(void* actor); // 0x004513c0
extern "C" void CL_CDECL CL_Player_VA_00451460(void* actor); // 0x00451460
extern "C" void CL_CDECL CL_Player_VA_00451b40(void* actor); // 0x00451b40
extern "C" void CL_CDECL CL_Player_VA_00451f20(void* actor); // 0x00451f20
extern "C" void CL_CDECL CL_Enemy_VA_00473570(void* actor);  // 0x00473570
extern "C" void CL_CDECL CL_Enemy_VA_00475790(void* actor, const uint8_t* atk_desc, void* attacker_v);      // 0x00475790
extern "C" void CL_CDECL CL_Enemy_VA_00476870(void* actor, const uint8_t* atk_desc, void* attacker_v);      // 0x00476870
// A3: 1:1 handlers split from former RC2 shared fallback groups (cl_enemy_sp_extra.cpp)
extern "C" void CL_CDECL CL_Enemy_VA_004741e0(void* actor);  // 0x004741e0
extern "C" void CL_CDECL CL_Enemy_VA_004741c0(void* actor);  // 0x004741c0
extern "C" void CL_CDECL CL_Enemy_VA_0046da00(void* actor);  // 0x0046da00
extern "C" void CL_CDECL CL_Enemy_VA_0046dda0(void* actor);  // 0x0046dda0
extern "C" void CL_CDECL CL_Enemy_VA_0046f150(void* actor);  // 0x0046f150
extern "C" void CL_CDECL CL_Enemy_VA_0046f8a0(void* actor);  // 0x0046f8a0
extern "C" void CL_CDECL CL_Enemy_VA_0046f900(void* actor);  // 0x0046f900
extern "C" void CL_CDECL CL_Enemy_VA_0046cfa0(void* actor);  // 0x0046cfa0
extern "C" void CL_CDECL CL_Enemy_VA_0046fa80(void* actor);  // 0x0046fa80
extern "C" void CL_CDECL CL_Enemy_VA_00476c00(void* actor);  // 0x00476c00
extern "C" void CL_CDECL CL_Enemy_VA_00470480(void* actor);  // 0x00470480
extern "C" void CL_CDECL CL_Enemy_VA_00473b50(void* actor);  // 0x00473b50
extern "C" void CL_CDECL CL_Enemy_VA_00468730(void* actor);  // 0x00468730
extern "C" void CL_CDECL CL_Enemy_VA_0046eee0(void* actor);  // 0x0046eee0
extern "C" void CL_CDECL CL_Enemy_VA_0046cc20(void* actor);  // 0x0046cc20
extern "C" void CL_CDECL CL_Enemy_VA_00471a30(void* actor);  // 0x00471a30
extern "C" void CL_CDECL CL_Enemy_VA_0044b7b0(void* actor);  // 0x0044b7b0
extern "C" void CL_CDECL CL_Enemy_VA_0046b450(void* actor);  // 0x0046b450
extern "C" void CL_CDECL CL_Enemy_VA_0046bfc0(void* actor);  // 0x0046bfc0
// G2 Boss B000..B006 + E013 handlers (cl_boss_handlers_a.cpp)
extern "C" void CL_CDECL CL_Enemy_VA_00437960(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_00437c00(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_00438160(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_004385c0(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_00438830(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_00438d20(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_00439480(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_00439600(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_004398c0(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_004399e0(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_00439bd0(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_0043a850(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_0043a8e0(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_0043a900(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_0043a9b0(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_0043ab10(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_0043ab50(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_0043b510(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_0043b630(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_0043b830(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_00440600(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_00440840(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_00440e60(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_004410e0(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_004415a0(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_004418c0(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_00441b10(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_004420a0(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_00442bf0(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_00442c80(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_00442ef0(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_00444080(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_004440b0(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_004441d0(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_00444340(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_004444b0(void* actor);
// G3 Boss B007/B008/B014 handlers (cl_boss_handlers_b.cpp)
extern "C" void CL_CDECL CL_Enemy_VA_004446f0(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_00444b20(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_00444b90(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_00444ed0(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_00444ef0(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_004452a0(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_00445620(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_00445640(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_00445b70(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_00445dd0(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_00445fa0(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_00446240(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_00436950(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_00436c40(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_00437790(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_00439e00(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_0043ac60(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_00440300(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_00441f00(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_00443080(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_00444640(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_00446510(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_00449580(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_0044c2e0(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_0044d1a0(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_0044d350(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_0044d7d0(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_0044f590(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_0046f560(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_00472110(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_004753a0(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_004469e0(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_00446b70(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_00446c20(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_00446f80(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_00447140(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_004472d0(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_004479c0(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_00447cf0(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_00448220(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_00448450(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_00448620(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_00448630(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_00448970(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_00448a50(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_00448e10(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_00449330(void* actor);
// G4 Boss B009/B010/B012 + E046 handlers (cl_boss_handlers_c.cpp)
extern "C" void CL_CDECL CL_Enemy_VA_00449fd0(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_0044a1f0(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_0044adc0(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_0044b050(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_0044b190(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_0044b500(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_0044b9b0(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_0044c020(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_0044d080(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_0044d090(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_0044d130(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_0044d470(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_0044d550(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_0044d770(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_0044f4d0(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_0044f510(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_0044f520(void* actor);
extern "C" void CL_CDECL CL_Enemy_VA_0044f540(void* actor);

namespace {

constexpr float kPi     = 3.14159274f;
constexpr float kTwoPi  = 6.28318548f;

// 0x004fdca4..0x004fdcb5: both operands are bytes; the EXE indexes
// contiguous read-only image data without limiting either operand.
constexpr uint8_t kAlgTgtStateImage59842c[18U * 255U + 255U + 1U] = {
#include "cl_alg_reaction_image.inc"
};

// helper: portable global work-buffer slot accessor
inline uint8_t* menu_slot_u8(uint32_t va) {
  if (va >= 0x00ad9b30U && va < 0x00ad9cf0U) {
    return reinterpret_cast<uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_MissionConfigWork, 0x00ad9b30)) + (va - 0x00ad9b30U);
  }
  if (va >= 0x00ad9f28U && va < 0x00adc030U) {
    return reinterpret_cast<uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_Player0Buf, 0x00ad9f28)) + (va - 0x00ad9f28U);
  }
  return reinterpret_cast<uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_MenuSlotData, 0x00ad2a38)) + (va - 0x00ad2a38U);
}
// helper: typed reference accessor into global slot buffer
template <typename T>
inline T& menu_ref(uint32_t va) {
  return *reinterpret_cast<T*>(menu_slot_u8(va));
}
// helper: portable wall-collision/visibility scratch buffer accessor
inline uint8_t* enemy_vis_u8(uint32_t va) {
  return reinterpret_cast<uint8_t*>(CL_GLOBAL_PTR(uint8_t, g_WallColScratch, 0x00b1db48)) + (va - 0x00b1db48U);
}
// helper: read signed byte at offset
inline int8_t rd_i8(const void* p, size_t off) {
  return static_cast<int8_t>(reinterpret_cast<const uint8_t*>(p)[off]);
}
// helper: unaligned read uint16_t
inline uint16_t rd_u16(const void* p, size_t off) {
  uint16_t v = 0;
  std::memcpy(&v, reinterpret_cast<const uint8_t*>(p) + off, 2U);
  return v;
}
// helper: unaligned read int16_t
inline int16_t rd_i16(const void* p, size_t off) {
  int16_t v = 0;
  std::memcpy(&v, reinterpret_cast<const uint8_t*>(p) + off, 2U);
  return v;
}
// helper: unaligned read uint32_t
inline uint32_t rd_u32(const void* p, size_t off) {
  uint32_t v = 0;
  std::memcpy(&v, reinterpret_cast<const uint8_t*>(p) + off, 4U);
  return v;
}
// helper: unaligned read float
inline float rd_f32(const void* p, size_t off) {
  float v = 0.0f;
  std::memcpy(&v, reinterpret_cast<const uint8_t*>(p) + off, 4U);
  return v;
}
// helper: unaligned write uint16_t
inline void wr_u16(void* p, size_t off, uint16_t v) {
  std::memcpy(reinterpret_cast<uint8_t*>(p) + off, &v, 2U);
}
// helper: unaligned write int16_t
inline void wr_i16(void* p, size_t off, int16_t v) {
  std::memcpy(reinterpret_cast<uint8_t*>(p) + off, &v, 2U);
}
// helper: unaligned write uint32_t
inline void wr_u32(void* p, size_t off, uint32_t v) {
  std::memcpy(reinterpret_cast<uint8_t*>(p) + off, &v, 4U);
}
// helper: unaligned write float
inline void wr_f32(void* p, size_t off, float v) {
  std::memcpy(reinterpret_cast<uint8_t*>(p) + off, &v, 4U);
}

// ---------------------------------------------------------------------------
// Portable descriptor & function-pointer table host storage
// Mirrors 0x005cc7f8[slot] so cl_stage_collision / cl_actor_setstate / AI tick
// work natively on both 32-bit and 64-bit hosts without raw PE VAs.
// ---------------------------------------------------------------------------
struct EnemyDescHost {
  uint32_t words[44];
  uint32_t init_ptrs[18];
  uint32_t tick_ptrs[18];
  uint32_t hit1_ptrs[10];
  uint32_t hit2_ptrs[10];
  uint32_t sp_ptrs[16];
};

static bool          g_EnemyTablesInited = false;
static uint32_t      g_EnemySphereMem[141] = {};
static uint32_t      g_EnemyCommonSphereMem[sizeof(kEnemyCommonSphereDwords) / 4] = {};
static uint32_t      g_AllSphereMem[sizeof(kAllSphereWords) / 4] = {};
static EnemyDescHost g_PrologueDescs[5] = {};
static EnemyDescHost g_AllEnemyDescs[sizeof(kAllActorDescs) / sizeof(kAllActorDescs[0])] = {};
static int16_t       g_SlotToAllDescIdx[0x80] = {};
static EnemyDescHost g_DoorDesc = {};
static EnemyDescHost g_PhaseDesc_005caa68 = {};
static EnemyDescHost g_PhaseDesc_005c8a18 = {};
static EnemyDescHost g_PhaseDesc_005c8cd8 = {};
static EnemyDescHost g_PhaseDesc_005c8ee8 = {};
static EnemyDescHost g_PhaseDesc_005c9888 = {};
static const uint32_t kSpheres_00594d04[6] = {
  0x00000000U, 0x0304fd00U, 0x0600fc03U, 0x0900fcfdU, 0x02080000U, 0x11f80000U
};

// helper: encode static collision sphere VA into portable cl_ptr32 handle
static uint32_t resolve_sphere_va(uint32_t va) {
  if (va >= kEnemySphereBaseVa &&
      va < kEnemySphereBaseVa + sizeof(g_EnemySphereMem)) {
    const size_t idx = (va - kEnemySphereBaseVa) / 4U;
    return cl_ptr32_encode(&g_EnemySphereMem[idx]);
  }
  if (va >= kEnemyCommonSphereBaseVa &&
      va < kEnemyCommonSphereBaseVa + sizeof(g_EnemyCommonSphereMem)) {
    const size_t idx = (va - kEnemyCommonSphereBaseVa) / 4U;
    return cl_ptr32_encode(&g_EnemyCommonSphereMem[idx]);
  }
  const size_t map_cnt = sizeof(kAllSphereMap) / sizeof(kAllSphereMap[0]);
  for (size_t i = 0; i < map_cnt; ++i) {
    if (kAllSphereMap[i].va == va) {
      return cl_ptr32_encode(&g_AllSphereMem[kAllSphereMap[i].offset]);
    }
  }
  return 0U;
}

static uint32_t resolve_va_fn(uint32_t va, const char* table, uint32_t ctx, bool allow_null = false);  // defined after species handlers

// helper: initialize portable host enemy descriptor & callback tables once
static void ensure_enemy_tables_init(void) {
  if (g_EnemyTablesInited) return;
  g_EnemyTablesInited = true;

  std::memcpy(g_EnemySphereMem, kEnemySphereDwords, sizeof(g_EnemySphereMem));
  std::memcpy(g_EnemyCommonSphereMem, kEnemyCommonSphereDwords, sizeof(g_EnemyCommonSphereMem));
  std::memcpy(g_AllSphereMem, kAllSphereWords, sizeof(g_AllSphereMem));
  for (size_t i = 0; i < 0x80U; ++i) g_SlotToAllDescIdx[i] = -1;

  struct SpeciesSpec {
    const uint32_t* init;
    const uint32_t* tick;
    const uint32_t* hit1;
    const uint32_t* hit2;
    const uint32_t* sp;
    size_t          sp_cnt;
  };
  const SpeciesSpec specs[5] = {
    { kInitFns_E007_E044, kTickFns_E007_E044, kHit1Fns_E007_E044, kHit2Fns_E007_E044, kSpFns_E007_E044, 15U }, // 0x34
    { kInitFns_E009,      kTickFns_E009,      kHit1Fns_E009,      kHit2Fns_E009,      kSpFns_E009,      13U }, // 0x37
    { kInitFns_E014,      kTickFns_E014,      kHit1Fns_E014,      kHit2Fns_E014,      kSpFns_E014,      15U }, // 0x3b
    { kInitFns_E047,      kTickFns_E047,      kHit1Fns_E047,      kHit2Fns_E047,      kSpFns_E047,      12U }, // 0x47
    { kInitFns_E007_E044, kTickFns_E007_E044, kHit1Fns_E007_E044, kHit2Fns_E007_E044, kSpFns_E007_E044, 15U }, // 0x59
  };

  static constexpr uint32_t kPrologueSlots[5] = { 0x34U, 0x37U, 0x3bU, 0x47U, 0x59U };
  for (size_t i = 0; i < 5U; ++i) {
    EnemyDescHost& dst = g_PrologueDescs[i];
    const uint32_t slot = kPrologueSlots[i];
    std::memcpy(dst.words, kPrologueEnemyDescs[i].dw, sizeof(dst.words));
    for (size_t j = 0; j < 18U; ++j) {
      dst.init_ptrs[j] = resolve_va_fn(specs[i].init[j], "prologue_init", slot);
      dst.tick_ptrs[j] = resolve_va_fn(specs[i].tick[j], "prologue_tick", slot);
    }
    for (size_t j = 0; j < 10U; ++j) {
      dst.hit1_ptrs[j] = resolve_va_fn(specs[i].hit1[j], "prologue_hit1", slot);
      dst.hit2_ptrs[j] = resolve_va_fn(specs[i].hit2[j], "prologue_hit2", slot);
    }
    for (size_t j = 0; j < specs[i].sp_cnt; ++j) {
      dst.sp_ptrs[j] = resolve_va_fn(specs[i].sp[j], "prologue_sp", slot);
    }
    dst.words[17] = resolve_sphere_va(kPrologueEnemyDescs[i].dw[17]);  // +0x44
    dst.words[19] = resolve_sphere_va(kPrologueEnemyDescs[i].dw[19]);  // +0x4c
    dst.words[20] = resolve_va_fn(kPrologueEnemyDescs[i].dw[20], "prologue_main", slot);  // +0x50
    dst.words[21] = resolve_va_fn(kPrologueEnemyDescs[i].dw[21], "prologue_dmg_cb", slot, true);  // +0x54 (NULL-checked at 0x00478e4a)
    dst.words[22] = cl_ptr32_encode(dst.init_ptrs);                    // +0x58
    dst.words[23] = cl_ptr32_encode(dst.tick_ptrs);                    // +0x5c
    dst.words[24] = cl_ptr32_encode(dst.hit1_ptrs);                    // +0x60
    dst.words[25] = cl_ptr32_encode(dst.hit2_ptrs);                    // +0x64
    dst.words[26] = resolve_va_fn(kPrologueEnemyDescs[i].dw[26], "prologue_sp_disp", slot);      // +0x68
    dst.words[27] = 0U;  // +0x6c (optional PS2 GS render-hook table)
  }

  const size_t all_cnt = sizeof(kAllActorDescs) / sizeof(kAllActorDescs[0]);
  for (size_t i = 0; i < all_cnt; ++i) {
    EnemyDescHost& dst = g_AllEnemyDescs[i];
    const uint32_t slot = kAllActorDescs[i].slot;
    std::memcpy(dst.words, kAllActorDescs[i].dw, sizeof(dst.words));
    for (size_t j = 0; j < 18U; ++j) {
      dst.init_ptrs[j] = resolve_va_fn(kAllActorDescs[i].init[j], "actor_init", slot);
      dst.tick_ptrs[j] = resolve_va_fn(kAllActorDescs[i].tick[j], "actor_tick", slot);
    }
    for (size_t j = 0; j < 10U; ++j) {
      dst.hit1_ptrs[j] = resolve_va_fn(kAllActorDescs[i].hit1[j], "actor_hit1", slot);
      dst.hit2_ptrs[j] = resolve_va_fn(kAllActorDescs[i].hit2[j], "actor_hit2", slot);
    }
    dst.words[17] = resolve_sphere_va(kAllActorDescs[i].dw[17]);
    dst.words[19] = resolve_sphere_va(kAllActorDescs[i].dw[19]);
    dst.words[20] = resolve_va_fn(kAllActorDescs[i].dw[20], "actor_main", slot);  // +0x50
    dst.words[21] = resolve_va_fn(kAllActorDescs[i].dw[21], "actor_dmg_cb", slot, true);  // +0x54 (NULL-checked at 0x00478e4a)
    dst.words[22] = cl_ptr32_encode(dst.init_ptrs);
    dst.words[23] = cl_ptr32_encode(dst.tick_ptrs);
    dst.words[24] = cl_ptr32_encode(dst.hit1_ptrs);
    dst.words[25] = cl_ptr32_encode(dst.hit2_ptrs);
    dst.words[26] = resolve_va_fn(kAllActorDescs[i].dw[26], "actor_sp_disp", slot);
    if (slot == 0x18U) {
      // 0x005c1854: B008 (Azrail Final Boss) render hook table { 0, 0, 0, 0x00435280 }
      static uint32_t s_b008_hook_005c1854[4] = {};
      s_b008_hook_005c1854[3] = cl_ptr32_encode(reinterpret_cast<const void*>(CL_B008_RenderHook_00435280));
      dst.words[27] = cl_ptr32_encode(s_b008_hook_005c1854);
    } else {
      dst.words[27] = 0U;  // +0x6c (prevent raw PC VA 0x005c1xxx in actor+0x1e54)
    }
    if (kAllActorDescs[i].slot < 0x80U) {
      g_SlotToAllDescIdx[kAllActorDescs[i].slot] = static_cast<int16_t>(i);
    }
  }

  if (g_SlotToAllDescIdx[0x50U] >= 0) {
    g_PhaseDesc_005caa68 = g_AllEnemyDescs[static_cast<size_t>(g_SlotToAllDescIdx[0x50U])];
    g_PhaseDesc_005caa68.words[19] = cl_ptr32_encode(kSpheres_00594d04);
    g_PhaseDesc_005caa68.words[22] = cl_ptr32_encode(g_PhaseDesc_005caa68.init_ptrs);
    g_PhaseDesc_005caa68.words[23] = cl_ptr32_encode(g_PhaseDesc_005caa68.tick_ptrs);
    g_PhaseDesc_005caa68.words[24] = cl_ptr32_encode(g_PhaseDesc_005caa68.hit1_ptrs);
    g_PhaseDesc_005caa68.words[25] = cl_ptr32_encode(g_PhaseDesc_005caa68.hit2_ptrs);
    g_PhaseDesc_005caa68.words[31] = 0x45bb8000U;  // 6000.0f (0x005caa68 +0x7c)
  }
  const void* ld24 = CL_Legion_GetActorDesc(0x24U);
  if (ld24 != nullptr) {
    std::memcpy(&g_PhaseDesc_005c8cd8, ld24, sizeof(EnemyDescHost));
    g_PhaseDesc_005c8cd8.words[22] = cl_ptr32_encode(g_PhaseDesc_005c8cd8.init_ptrs);
    g_PhaseDesc_005c8cd8.words[23] = cl_ptr32_encode(g_PhaseDesc_005c8cd8.tick_ptrs);
    g_PhaseDesc_005c8cd8.words[24] = cl_ptr32_encode(g_PhaseDesc_005c8cd8.hit1_ptrs);
    g_PhaseDesc_005c8cd8.words[25] = cl_ptr32_encode(g_PhaseDesc_005c8cd8.hit2_ptrs);
    g_PhaseDesc_005c8cd8.words[31] = 0x453b8000U;  // 3000.0f (0x005c8cd8 +0x7c)
  }
  // 0x005c8a18: Hatred (slot 0x21 = 0x005c8ac8) Assist counter-stance phase descriptor.
  // Identical to 0x005c8ac8 except words[31] (+0x7c) = 9000.0f mass (immovable).
  const void* ld21 = CL_Legion_GetActorDesc(0x21U);
  if (ld21 != nullptr) {
    std::memcpy(&g_PhaseDesc_005c8a18, ld21, sizeof(EnemyDescHost));
    g_PhaseDesc_005c8a18.words[22] = cl_ptr32_encode(g_PhaseDesc_005c8a18.init_ptrs);
    g_PhaseDesc_005c8a18.words[23] = cl_ptr32_encode(g_PhaseDesc_005c8a18.tick_ptrs);
    g_PhaseDesc_005c8a18.words[24] = cl_ptr32_encode(g_PhaseDesc_005c8a18.hit1_ptrs);
    g_PhaseDesc_005c8a18.words[25] = cl_ptr32_encode(g_PhaseDesc_005c8a18.hit2_ptrs);
    g_PhaseDesc_005c8a18.words[31] = 0x460ca000U;  // 0x005c8a18 +0x7c (9000.0f)
  }
  // 0x005c8ee8: Flawed (Claw, slot 0x26 = 0x005c8f98) special-attack phase descriptor.
  // Differs from 0x005c8f98 only in words[30,31,37,40]; init/tick/sp_disp belong to slot 0x26
  // (NOT slot 0x25 Blasphemy).
  const void* ld26 = CL_Legion_GetActorDesc(0x26U);
  if (ld26 != nullptr) {
    std::memcpy(&g_PhaseDesc_005c8ee8, ld26, sizeof(EnemyDescHost));
    g_PhaseDesc_005c8ee8.words[22] = cl_ptr32_encode(g_PhaseDesc_005c8ee8.init_ptrs);
    g_PhaseDesc_005c8ee8.words[23] = cl_ptr32_encode(g_PhaseDesc_005c8ee8.tick_ptrs);
    g_PhaseDesc_005c8ee8.words[24] = cl_ptr32_encode(g_PhaseDesc_005c8ee8.hit1_ptrs);
    g_PhaseDesc_005c8ee8.words[25] = cl_ptr32_encode(g_PhaseDesc_005c8ee8.hit2_ptrs);
    g_PhaseDesc_005c8ee8.words[27] = 0U;
    g_PhaseDesc_005c8ee8.words[30] = 0xc0a00000U;  // 0x005c8ee8 +0x78 (-5.0f)
    g_PhaseDesc_005c8ee8.words[31] = 0x460ca000U;  // 0x005c8ee8 +0x7c (9000.0f)
    g_PhaseDesc_005c8ee8.words[37] = 0x00000000U;  // 0x005c8ee8 +0x94 (0.0f)
    g_PhaseDesc_005c8ee8.words[40] = 0x00000008U;  // 0x005c8ee8 +0xa0 (8)
  }

  if (g_SlotToAllDescIdx[0x38U] >= 0) {
    g_PhaseDesc_005c9888 = g_AllEnemyDescs[static_cast<size_t>(g_SlotToAllDescIdx[0x38U])];
    g_PhaseDesc_005c9888.words[22] = cl_ptr32_encode(g_PhaseDesc_005c9888.init_ptrs);
    g_PhaseDesc_005c9888.words[23] = cl_ptr32_encode(g_PhaseDesc_005c9888.tick_ptrs);
    g_PhaseDesc_005c9888.words[24] = cl_ptr32_encode(g_PhaseDesc_005c9888.hit1_ptrs);
    g_PhaseDesc_005c9888.words[25] = cl_ptr32_encode(g_PhaseDesc_005c9888.hit2_ptrs);
    g_PhaseDesc_005c9888.words[28] = 0x40a00000U;  // 0x005c9888 +0x70
    g_PhaseDesc_005c9888.words[29] = 0xc0800000U;  // 0x005c9888 +0x74
    g_PhaseDesc_005c9888.words[30] = 0x40a00000U;  // 0x005c9888 +0x78
    g_PhaseDesc_005c9888.words[37] = 0xc0800000U;  // 0x005c9888 +0x94
  }

  std::memset(&g_DoorDesc, 0, sizeof(g_DoorDesc));
  g_DoorDesc.words[0] = 0x0000140aU;  // desc[3] = 0 (no .ALG AI)
  g_DoorDesc.words[1] = 0x00000400U;
  g_DoorDesc.words[17] = resolve_sphere_va(0x00594c30U);
  g_DoorDesc.words[19] = resolve_sphere_va(0x00594c1cU);
  g_DoorDesc.words[20] = cl_ptr32_encode(reinterpret_cast<const void*>(CL_StageDoor_TickSimple));
#if !defined(CL_WIN32_HOOK)
  for (uint16_t slot = 0x20U; slot <= 0x2aU; ++slot) {
    (void)CL_Legion_GetActorDesc(slot);
  }
  uint32_t* desc_tbl = CL_GLOBAL_PTR(uint32_t, g_Unk005cc7f8, 0x005cc7f8);
  for (size_t i = 0; i < 5U; ++i) {
    const uint16_t slot = kPrologueEnemyDescs[i].slot;
    if (slot < 0x80U && desc_tbl[slot] == 0U) {
      desc_tbl[slot] = cl_ptr32_encode(&g_PrologueDescs[i]);
    }
  }
  for (size_t i = 0; i < all_cnt; ++i) {
    const uint16_t slot = kAllActorDescs[i].slot;
    if (slot < 0x80U && desc_tbl[slot] == 0U) {
      desc_tbl[slot] = cl_ptr32_encode(&g_AllEnemyDescs[i]);
    }
  }
#endif
}

// helper: populate enemy and legion actor descriptors in g_Unk005cc7f8
extern "C" uint32_t CL_CDECL CL_Enemy_GetPhaseDesc005c9888(void) {
  ensure_enemy_tables_init();
  return cl_ptr32_encode(&g_PhaseDesc_005c9888);
}

extern "C" void CL_CDECL CL_Enemy_EnsureActorDescs(void) {
  ensure_enemy_tables_init();
#if !defined(CL_WIN32_HOOK)
  for (uint16_t slot = 0x20U; slot <= 0x2aU; ++slot) {
    (void)CL_Legion_GetActorDesc(slot);
  }
  uint32_t* desc_tbl = CL_GLOBAL_PTR(uint32_t, g_Unk005cc7f8, 0x005cc7f8);
  for (size_t i = 0; i < 5U; ++i) {
    const uint16_t slot = kPrologueEnemyDescs[i].slot;
    if (slot < 0x80U && desc_tbl[slot] == 0U) {
      desc_tbl[slot] = cl_ptr32_encode(&g_PrologueDescs[i]);
    }
  }
  const size_t all_cnt = sizeof(kAllActorDescs) / sizeof(kAllActorDescs[0]);
  for (size_t i = 0; i < all_cnt; ++i) {
    const uint16_t slot = kAllActorDescs[i].slot;
    if (slot < 0x80U && desc_tbl[slot] == 0U) {
      desc_tbl[slot] = cl_ptr32_encode(&g_AllEnemyDescs[i]);
    }
  }
#endif
}

// helper: resolve alternate/phase static descriptor VA to relocated host EnemyDescHost
extern "C" void* CL_CDECL CL_Enemy_GetRelocatedDescByVa(uint32_t va) {
  ensure_enemy_tables_init();
  if (va == 0x005caa68U && g_SlotToAllDescIdx[0x50U] >= 0) {
    return &g_PhaseDesc_005caa68;
  }
  if (va == 0x005c8a18U) {
    return &g_PhaseDesc_005c8a18;
  }
  if (va == 0x005c8cd8U) {
    return &g_PhaseDesc_005c8cd8;
  }
  if (va == 0x005c8d88U) {
    return CL_Legion_GetActorDesc(0x24U);
  }
  if (va == 0x005c8ee8U) {
    return &g_PhaseDesc_005c8ee8;
  }
  const size_t all_cnt = sizeof(kAllActorDescs) / sizeof(kAllActorDescs[0]);
  for (size_t i = 0; i < all_cnt; ++i) {
    if (kAllActorDescs[i].va == va) {
      return &g_AllEnemyDescs[i];
    }
  }
  return nullptr;
}

// helper: look up host EnemyDescHost descriptor for actor slot id
static EnemyDescHost* find_desc_for_slot(uint16_t slot) {
  ensure_enemy_tables_init();
  if (slot >= 0x100U) {
    return &g_DoorDesc;
  }
  if (slot >= 0x20U && slot <= 0x2aU) {
    void* ld = CL_Legion_GetActorDesc(slot);
    if (ld) return static_cast<EnemyDescHost*>(ld);
  }
  for (size_t i = 0; i < 5U; ++i) {
    if (kPrologueEnemyDescs[i].slot == slot) {
      return &g_PrologueDescs[i];
    }
  }
  if (slot < 0x80U && g_SlotToAllDescIdx[slot] >= 0) {
    return &g_AllEnemyDescs[static_cast<size_t>(g_SlotToAllDescIdx[slot])];
  }
  return &g_PrologueDescs[0];
}

// ---------------------------------------------------------------------------
// Authentic ALG AI Engine State & Original act+0x28c / act+0x290 Callbacks
// Decompiled verbatim from ChaosLegion.exe (Ghidra + x86 objdump)
// ---------------------------------------------------------------------------
// Shared ALG VM globals mapped to cl_globals.h (no file-local shadow globals):
//   0x006029d8 -> cl_globals::g_AlgAttackHitFlag
//   0x00b1db40 -> cl_globals::g_AlgHitTmp (int16 at +0, uint8 at +2)
//   0x00683aff -> cl_globals::g_Unk00683aff
#define g_AlgAllowPick_006029d8   (*reinterpret_cast<uint16_t*>(&CL_GLOBAL_VAR(uint32_t, g_AlgAttackHitFlag, 0x006029d8)))
#define g_AlgActionFlag_00b1db40  (*reinterpret_cast<int16_t*>(CL_GLOBAL_PTR(uint32_t, g_AlgHitTmp, 0x00b1db40)))
#define g_AlgInHitEvent_00b1db42  (*(reinterpret_cast<uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_AlgHitTmp, 0x00b1db40)) + 2U))
#define g_AlgCutsceneByte_00683aff CL_GLOBAL_VAR(uint8_t, g_Unk00683aff, 0x00683aff)

extern "C" uint32_t CL_CDECL CL_Enemy_FindNearestTarget(
    void* actor, float min_range, float max_range, float half_fov); // 0x005058b0
extern "C" void CL_CDECL CL_Alg_SetGroup(void* actor, uint32_t grp_idx); // 0x004fd960
extern "C" void CL_CDECL CL_Alg_ResetActor(void* actor);            // 0x00501cb0

// 0x004fd3d0 FUN_004fd3d0 (CL_Alg_Rand16)
// Disassembly: 0x004fd3d0..0x004fd3e8
// @verified: emu_ab
// @vita: yes
extern "C" uint16_t CL_CDECL CL_Alg_Rand16(void) {
  return static_cast<uint16_t>(cl_plat_crt_rand() & 0xffff);
}

// 0x004fcc30 FUN_004fcc30 (CL_Vec3_LenXZRaw)
// Ghidra: analysis/decompiled_io_dx/functions/0x4fcc30.c
// @verified: emu_ab
// @vita: yes
extern "C" float CL_CDECL CL_Vec3_LenXZRaw(const float* v) {
  float tmp[4];
  CL_Vec4_Copy(tmp, v);
  tmp[1] = 0.0f;
  return CL_Vec3_Length(tmp);
}

// 0x004fcc60 FUN_004fcc60 (CL_Vec3_DistXZSq)
// Disassembly: 0x004fcc60..0x004fcc80
// @verified: emu_ab
// @vita: yes
extern "C" float CL_CDECL CL_Vec3_DistXZSq(const float* a, const float* b) {
  const float dx = b[0] - a[0];
  const float dz = b[2] - a[2];
  return dx * dx + dz * dz;
}

// 0x004fd1e0 FUN_004fd1e0 (CL_Vec3_BoxExceedsMask)
// Ghidra: analysis/decompiled_io_dx/functions/0x4fd1e0.c
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_Vec3_BoxExceedsMask(const float* v, const float* half_ext) {
  uint32_t mask = 0U;
  if (half_ext[0] < CL_Math_Fabs(v[0])) mask |= 0x3000U;
  if (half_ext[1] < CL_Math_Fabs(v[1])) mask |= 0x0300U;
  if (half_ext[2] < CL_Math_Fabs(v[2])) mask |= 0x0030U;
  return mask;
}

// 0x004fe410 FUN_004fe410 (CL_Alg_YawWithinTol)
// Ghidra: analysis/decompiled_io_dx/functions/0x4fe410.c
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_Alg_YawWithinTol(float cur_yaw, float target_yaw, float tol) {
  float d = target_yaw - cur_yaw;
  if (d > kPi) d -= kTwoPi;
  else if (d < -kPi) d += kTwoPi;
  const float magnitude = CL_Math_Fabs(d);
  // 0x004fe455..0x004fe45a tests x87 C0, set for below or unordered.
  return (magnitude < tol || std::isunordered(magnitude, tol)) ? 1U : 0U;
}

// 0x004ffbe0 FUN_004ffbe0 (CL_Alg_DistXZSqLt)
// Ghidra: analysis/decompiled_io_dx/functions/0x4ffbe0.c
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_Alg_DistXZSqLt(const float* a, const float* b, float max_d2) {
  const float distance = CL_Vec3_DistXZSq(a, b);
  // 0x004ffbf6..0x004ffbfb tests x87 C0, set for below or unordered.
  return (distance < max_d2 || std::isunordered(distance, max_d2)) ? 1U : 0U;
}

// 0x004fea20 FUN_004fea20 (CL_Alg_CheckMoveAbort)
// Ghidra: analysis/decompiled_io_dx/functions/0x4fea20.c
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_Alg_CheckMoveAbort(uint8_t* act) {
  const int16_t t = rd_i16(act, 0x298U);
  if (t != 0) {
    const int16_t nt = static_cast<int16_t>(t - 1);
    wr_i16(act, 0x298U, nt);
    if (nt == 0) {
      if ((act[0x2d0] & 2U) != 0U) {
        wr_u16(act, 0x1e5cU, 0xffffU);
        wr_u32(act, 0x28cU, rd_u32(act, 0x290U));
        return 2U;
      }
      CL_Alg_PickNextState(act);
      return 1U;
    }
  }
  if (rd_u16(act, 0x1e02U) < 0x1fU) {
    const uint16_t lim = rd_u16(act, 0x2caU);
    if (lim == 0U || rd_u16(act, 0x1e04U) <= lim) {
      return 0U;
    }
  } else if ((act[0x2d0] & 1U) != 0U) {
    wr_u16(act, 0x1e5cU, 0xffffU);
    wr_u32(act, 0x28cU, rd_u32(act, 0x290U));
    return 2U;
  }
  CL_Alg_PickNextState(act);
  return 1U;
}

// 0x004fd9a0 LAB_004fd9a0 (CL_Alg_CbWait)
// Disassembly: 0x004fd9a0..0x004fd9c5
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Alg_CbWait(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  const uint16_t t = rd_u16(act, 0x298U);
  if (t != 0U) {
    wr_u16(act, 0x298U, static_cast<uint16_t>(t - 1U));
    return;
  }
  wr_u32(act, 0x28cU, rd_u32(act, 0x290U));
}

// 0x004fd9d0 LAB_004fd9d0 (CL_Alg_CbPickNext)
// Disassembly: 0x004fd9d0..0x004fdd8f
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Alg_CbPickNext(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  const uint8_t* hdr = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x2b4U));
  // 0x004fd9db..0x004fd9e5 dereferences the ALG header.
  if (CL_PORT_GUARD(!hdr, "ALG pick next missing header")) {
    // Port-only recovery: wait instead of recursively calling this callback.
    // 0x004fd8ef..0x004fd91d installs the same wait/pick callback pair.
    wr_u32(act, 0x28cU, cl_ptr32_encode(reinterpret_cast<void*>(&CL_Alg_CbWait)));
    wr_u32(act, 0x290U, cl_ptr32_encode(reinterpret_cast<void*>(&CL_Alg_CbPickNext)));
    CL_Alg_CbWait(act);
  } else {

    // 0x004fd9e5..0x004fda3b: Out-of-territory leash check
    if (hdr[0x2c] != 0U) {
      uint8_t* sp = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x288U));
      // 0x004fd9ec..0x004fda0f reads the generator without a null check.
      if (!CL_PORT_GUARD(!sp, "ALG pick next missing territory generator")) {
        float diff[4];
        CL_Vec4_SubProxy(diff, reinterpret_cast<const float*>(act + 0x750U),
                         reinterpret_cast<const float*>(sp + 0x30U));
        if ((CL_Vec3_BoxExceedsMask(diff, reinterpret_cast<const float*>(sp + 0x40U)) & 0x3330U) != 0U) {
          CL_Alg_SelectState(act, hdr[0x2c]);
          return;
        }
      }
    }

    // 0x004fda3c..0x004fdc24: Resolve existing target or acquire new target
    uint8_t* tgt = nullptr;
    float dist = 0.0f;
    bool have_target = false;
    bool missing_data = false;

    const uint32_t cur_h = rd_u32(act, 0x284U);
    if (cur_h != 0U) {
      tgt = reinterpret_cast<uint8_t*>(CL_Handle_Resolve(cur_h));
      if (!tgt) { // 0x4fda53: cmp %ebp,%edi; jne 0x4fda62
        wr_u32(act, 0x284U, 0U);
      } else {
        const float* rt = cl_ptr32_decode<float>(rd_u32(tgt, 0x1e28U));
        const float* ra = cl_ptr32_decode<float>(rd_u32(act, 0x1e28U));
        // 0x004fda77..0x004fda8a dereferences both radius descriptors.
        missing_data = CL_PORT_GUARD(!rt || !ra, "ALG pick next missing target radius");
        dist = std::sqrt(CL_Vec3_DistXZSq(reinterpret_cast<const float*>(tgt + 0x750U),
                                          reinterpret_cast<const float*>(act + 0x750U))) -
               ((rt ? rt[0] : 0.0f) + (ra ? ra[0] : 0.0f));
        if (dist < 0.0f) dist = 0.0f;
        have_target = true;
      }
    } else if (act[0x2bc] != 0U) {
      // 0x004fdabc..0x004fdb53: Force target Player0
      uint8_t* p0 = reinterpret_cast<uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_Player0Buf, 0x00ad9f28));
      tgt = p0;
      const float* rp0 = cl_ptr32_decode<float>(rd_u32(p0, 0x1e28U));
      const float* ra = cl_ptr32_decode<float>(rd_u32(act, 0x1e28U));
      // 0x004fdad4..0x004fdae6 dereferences both radius descriptors.
      missing_data = CL_PORT_GUARD(!rp0 || !ra, "ALG pick next missing player radius");
      dist = std::sqrt(CL_Vec3_DistXZSq(reinterpret_cast<const float*>(p0 + 0x750U),
                                        reinterpret_cast<const float*>(act + 0x750U))) -
             ((rp0 ? rp0[0] : 0.0f) + (ra ? ra[0] : 0.0f));
      if (dist < 0.0f) dist = 0.0f;
      CL_Alg_ClearTarget(act);
      wr_u32(act, 0x284U, rd_u32(p0, 0U));
      const uint8_t* desc = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x1dc8U));
      // 0x004fdb27..0x004fdb49 reads descriptor byte 3 after assigning the target.
      const bool missing_desc = CL_PORT_GUARD(!desc, "ALG pick next missing target descriptor");
      missing_data |= missing_desc;
      if (!missing_desc && desc[3] != 0U) ++p0[0x2bb];
      have_target = true;
    } else {
      // 0x004fdb54..0x004fdc24: Query nearest enemies/players via 0x005058b0
      const int32_t cnt = static_cast<int32_t>(
          CL_Enemy_FindNearestTarget(act, 0.0f, rd_f32(hdr, 0x0cU), -1.0f));
      for (int32_t i = 0; i < cnt; ++i) {
        const uint8_t* entry = enemy_vis_u8(0x00b1db90U) + static_cast<size_t>(i) * 8U;
        uint8_t* cand = cl_ptr32_decode<uint8_t>(rd_u32(entry, 0U));
        const uint32_t lo = hdr[0x20U + static_cast<size_t>(i) * 2U];
        const uint32_t hi = hdr[0x21U + static_cast<size_t>(i) * 2U];
        const uint32_t cur_att = cand[0x2bb];
        if ((cur_att - lo) <= (hi - lo)) {
          dist = rd_f32(entry, 4U);
          CL_Alg_ClearTarget(act);
          wr_u32(act, 0x284U, rd_u32(cand, 0U));
          const uint8_t* desc = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x1dc8U));
          // 0x004fdbf1..0x004fdc10 reads the same descriptor for a found target.
          const bool missing_desc = CL_PORT_GUARD(!desc, "ALG pick next missing target descriptor");
          missing_data |= missing_desc;
          if (!missing_desc && desc[3] != 0U) ++cand[0x2bb];
          tgt = cand;
          have_target = true;
          break;
        }
      }
    }

    const uint8_t* p00 = cl_ptr32_decode<uint8_t>(menu_ref<uint32_t>(0x00ad62b8U));
    const uint8_t diff_idx = menu_ref<uint8_t>(0x00ad9b39U);
    uint8_t next_st = 0U;

    if (have_target && tgt && p00) {
      // 0x004fdc2a..0x004fdd01: Pick state from P00.ALG combat matrix
      const uint32_t band = CL_Enemy_PickAlgBand(hdr, dist);
      const uint8_t pers = act[0x295];
      const uint8_t row = p00[0x130U + static_cast<size_t>(pers) + static_cast<size_t>(diff_idx) * 8U];
      const uint8_t col = p00[0x150U + static_cast<size_t>(row) * 32U + (CL_Alg_Rand16() & 0x1fU)];
      // 0x004fdc89..0x004fdc99 sign-extends the byte before indexing the word table.
      const int32_t pers_s = static_cast<int8_t>(act[0x295]);
      const uint16_t prob = rd_u16(hdr + 0x10 + pers_s * 2, 0U);
      if ((CL_Rand16() & 0xfffU) < prob) {
        const size_t reaction_index = static_cast<size_t>(tgt[0x1df6]) * 18U + tgt[0x1df7];
        const uint8_t rx = kAlgTgtStateImage59842c[reaction_index];
        next_st = hdr[static_cast<size_t>(col) + static_cast<size_t>(8U + band + rx * 4U) * 8U];
      } else {
        next_st = hdr[0x140U + static_cast<size_t>(col) + static_cast<size_t>(band) * 8U];
      }
    }

    // 0x004fdd03..0x004fdd74: Fallback idle/patrol table hdr[0x38 + col]
    if (next_st == 0U && p00) {
      const uint8_t pers = act[0x295];
      const uint8_t row = p00[0x130U + static_cast<size_t>(pers) + static_cast<size_t>(diff_idx) * 8U];
      const uint8_t col = p00[0x150U + static_cast<size_t>(row) * 32U + (CL_Alg_Rand16() & 0x1fU)];
      next_st = hdr[0x38U + static_cast<size_t>(col)];
    }
    if (missing_data && next_st == 0U) {
      // Port-only recovery: 0x004fd730 calls the current callback for state 0.
      wr_u32(act, 0x28cU, cl_ptr32_encode(reinterpret_cast<void*>(&CL_Alg_CbWait)));
      wr_u32(act, 0x290U, cl_ptr32_encode(reinterpret_cast<void*>(&CL_Alg_CbPickNext)));
    }
    CL_Alg_SelectState(act, next_st);
  }
}

// 0x004fdf20 LAB_004fdf20 (CL_Alg_CbWatchTarget)
// Disassembly: 0x004fdf20..0x004fe014
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Alg_CbWatchTarget(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  uint8_t mode = act[0x2b9];
  uint16_t t = rd_u16(act, 0x298U);
  if (t != 0U) {
    --t;
    wr_u16(act, 0x298U, t);
    if (t == 0U) {
      mode = (mode == 0U) ? 1U : 0U;
      if (mode != 0U) {
        CL_Alg_SelectState(act, static_cast<uint32_t>(static_cast<int32_t>(rd_i8(act, 0x2baU))));
      } else {
        wr_u32(act, 0x28cU, rd_u32(act, 0x290U));
      }
      return;
    }
  }
  if (act[0x1df0] != menu_ref<uint8_t>(0x00ad61c3U)) return;
  if (CL_Enemy_FindNearestTarget(act, 0.001f, rd_f32(act, 0x2a8U), rd_f32(act, 0x2acU)) == 0U) {
    return;
  }
  const float d = rd_f32(enemy_vis_u8(0x00b1db94U), 0U);
  if (d > rd_f32(act, 0x274U)) return;
  uint8_t* cand = cl_ptr32_decode<uint8_t>(rd_u32(enemy_vis_u8(0x00b1db90U), 0U));
  // 0x004fdfd7 dereferences the selected candidate; recover without stalling
  // if port data lacks it. 0x004fdfdf reads the target-count descriptor.
  if (!CL_PORT_GUARD(!cand, "ALG watch target missing candidate")) {
    CL_Alg_ClearTarget(act);
    wr_u32(act, 0x284U, rd_u32(cand, 0U));
    const uint8_t* desc = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x1dc8U));
    if (!CL_PORT_GUARD(!desc, "ALG watch target missing descriptor") && desc[3] != 0U) ++cand[0x2bb];
  }
  if (mode != 0U) {
    CL_Alg_SelectState(act, static_cast<uint32_t>(static_cast<int32_t>(rd_i8(act, 0x2baU))));
  } else {
    wr_u32(act, 0x28cU, rd_u32(act, 0x290U));
  }
}

// 0x004fe060 LAB_004fe060 (CL_Alg_CbWaitSignal)
// Disassembly: 0x004fe060..0x004fe0d3
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Alg_CbWaitSignal(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  const uint8_t* op = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x2a4U));
  uint16_t t = rd_u16(act, 0x298U);
  if (t != 0U) {
    --t;
    wr_u16(act, 0x298U, t);
    if (t == 0U) {
      wr_u32(act, 0x28cU, rd_u32(act, 0x290U));
      return;
    }
  }
  // 0x004fe0a2 reads the saved script even when the signal is zero.
  if (CL_PORT_GUARD(!op, "ALG signal wait missing saved script")) {
    wr_u32(act, 0x28cU, rd_u32(act, 0x290U));
    return;
  }
  const uint8_t sig = act[0x2c5];
  if (sig != 0U) {
    const uint8_t st = op[2U + static_cast<size_t>(sig)];
    if (op[1] == 0U) act[0x2c5] = 0U;
    if (st != 0U) {
      CL_Alg_SelectState(act, st);
    }
  }
}

// 0x004fe130 LAB_004fe130 (CL_Alg_CbWaitCutscene)
// Disassembly: 0x004fe130..0x004fe187
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Alg_CbWaitCutscene(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  uint16_t t = rd_u16(act, 0x298U);
  if (t != 0U) {
    --t;
    wr_u16(act, 0x298U, t);
    if (t == 0U || menu_ref<uint8_t>(0x00ad6384U) == 0U ||
        menu_ref<uint8_t>(0x00ad6388U) != menu_ref<uint8_t>(0x00ad6389U)) {
      wr_u32(act, 0x28cU, rd_u32(act, 0x290U));
    }
    return;
  }
  if (menu_ref<uint8_t>(0x00ad6384U) == 0U) {
    wr_u32(act, 0x28cU, rd_u32(act, 0x290U));
  }
}

// 0x004fe1f0 LAB_004fe1f0 (CL_Alg_CbWaitAirFlag)
// Disassembly: 0x004fe1f0..0x004fe219
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Alg_CbWaitAirFlag(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  const uint32_t is_air = (act[0x1df6] == 1U) ? 1U : 0U;
  if ((is_air ^ static_cast<uint32_t>(rd_u16(act, 0x298U))) == 0U) {
    wr_u32(act, 0x28cU, rd_u32(act, 0x290U));
  }
}

// 0x004fe470 LAB_004fe470 (CL_Alg_CbWaitTurn)
// Disassembly: 0x004fe470..0x004fe489
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Alg_CbWaitTurn(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  if (act[0x1df7] != 1U) {
    wr_u32(act, 0x28cU, rd_u32(act, 0x290U));
  }
}

// 0x004fe580 LAB_004fe580 (CL_Alg_CbWaitTurnTimeout)
// Disassembly: 0x004fe580..0x004fe5dc
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Alg_CbWaitTurnTimeout(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  if (act[0x1df7] != 1U) {
    wr_u32(act, 0x28cU, rd_u32(act, 0x290U));
    return;
  }
  const uint16_t t = rd_u16(act, 0x298U);
  if (t != 0U) {
    wr_u16(act, 0x298U, static_cast<uint16_t>(t - 1U));
    return;
  }
  const uint8_t* op = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x2a4U));
  // 0x004fe5af..0x004fe5b5 dereferences the saved script unconditionally.
  if (!CL_PORT_GUARD(!op, "ALG timed turn missing script") && op[4] != 0U) {
    CL_Alg_SelectState(act, op[4]);
  } else {
    CL_Alg_PickNextState(act);
  }
}

// 0x004fe6d0 FUN_004fe6d0 (CL_Alg_CbSeekTarget)
// Ghidra: analysis/decompiled_io_dx/functions/0x4fe6d0.c
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Alg_CbSeekTarget(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  uint8_t* tgt = reinterpret_cast<uint8_t*>(CL_Handle_Resolve(rd_u32(act, 0x284U)));
  if (!tgt) { // 0x4fe6ee: cmp %ebx,%edi; jne 0x4fe709
    wr_u32(act, 0x284U, 0U);
    CL_Alg_PickNextState(act);
    return;
  }
  if (CL_Alg_CheckMoveAbort(act) != 0U) return;

  float diff[4];
  CL_Vec4_SubProxy(diff, reinterpret_cast<const float*>(act + 0x750U),
                   reinterpret_cast<const float*>(tgt + 0x750U));
  diff[1] = 0.0f;
  const float* rt = cl_ptr32_decode<float>(rd_u32(tgt, 0x1e28U));
  const float* ra = cl_ptr32_decode<float>(rd_u32(act, 0x1e28U));
  // 0x004fe744..0x004fe755 dereferences both radius descriptors; missing
  // port data is logged and treated as zero so the per-tick seek continues.
  const float target_radius = CL_PORT_GUARD(!rt, "ALG seek target missing target radius") ? 0.0f : rt[0];
  const float actor_radius = CL_PORT_GUARD(!ra, "ALG seek target missing actor radius") ? 0.0f : ra[0];
  float dist = CL_Vec3_LengthProxy(diff) - (target_radius + actor_radius);
  if (dist > rd_f32(act, 0x280U)) {
    CL_Alg_PickNextState(act);
    return;
  }
  // 0x004fe77f..0x004fe78c tests x87 C0, also set for unordered.
  if (dist < 0.1f || std::isnan(dist)) dist = 0.01f;
  CL_Vec3_SetLen(diff, diff, dist);
  CL_Vec4_AddProxy(reinterpret_cast<float*>(act + 0x254U),
                   reinterpret_cast<const float*>(tgt + 0x750U), diff);

  const float delta = dist - rd_f32(act, 0x27cU);
  wr_f32(act, 0x274U, dist);
  // 0x004fe7de..0x004fe7ec likewise accepts unordered as arrival.
  if (CL_Math_Fabs(delta) < 4.0f || std::isnan(delta)) {
    wr_u16(act, 0x1e5cU, 0xffffU);
    wr_u32(act, 0x28cU, rd_u32(act, 0x290U));
    return;
  }
  float yaw = CL_Vec3_Atan2XZ(diff);
  wr_f32(act, 0x278U, yaw);
  wr_u16(act, 0x1e5cU, 0U);
  switch (act[0x2b9]) {
    case 0U:
      if (dist < 20.0f) act[0x1e0e] = 1U;
      else if (dist > 24.0f) act[0x1e0e] = 0U;
      if (delta < 0.0f) {
        yaw = yaw + 3.1415927f;
        if (yaw > 3.1415927f) yaw -= 6.2831855f;
        else if (yaw < -3.1415927f) yaw += 6.2831855f;
        wr_f32(act, 0x278U, yaw);
      }
      wr_f32(act, 0x1e60U, rd_f32(act, 0x278U));
      return;
    case 1U:
      if (delta < 0.0f) {
        yaw = yaw + 3.1415927f;
        if (yaw > 3.1415927f) yaw -= 6.2831855f;
        else if (yaw < -3.1415927f) yaw += 6.2831855f;
        wr_f32(act, 0x278U, yaw);
      }
      act[0x1e0e] = 1U;
      wr_f32(act, 0x1e60U, rd_f32(act, 0x278U));
      return;
    case 2U:
      if (delta < 0.0f) {
        yaw = yaw + 3.1415927f;
        if (yaw > 3.1415927f) yaw -= 6.2831855f;
        else if (yaw < -3.1415927f) yaw += 6.2831855f;
        wr_f32(act, 0x278U, yaw);
      }
      act[0x1e0e] = 0U;
      wr_f32(act, 0x1e60U, rd_f32(act, 0x278U));
      return;
    case 3U:
      act[0x1e0e] = (delta < 0.0f) ? 4U : 1U;
      wr_f32(act, 0x1e60U, rd_f32(act, 0x278U));
      return;
    default:
      wr_f32(act, 0x1e60U, rd_f32(act, 0x278U));
      return;
  }
}

// 0x004febb0 FUN_004febb0 (CL_Alg_CbWallAvoid)
// Ghidra: analysis/decompiled_io_dx/functions/0x4febb0.c + disasm 0x004febb0..0x004fec00
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Alg_CbWallAvoid(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  uint64_t wall_bits = 0ULL;
  std::memcpy(&wall_bits, act + 0x1de8U, 8U);
  const uint8_t b = static_cast<uint8_t>((wall_bits >> 34U) & 0xffU);
  if (b == 0U) {
    CL_Alg_PickNextState(act);
    return;
  }
  if (b == 0x55U) return;
  float yaw = 0.0f;
  if      ((b & 0x01U) != 0U) yaw = 0.0f;
  else if ((b & 0x02U) != 0U) yaw = 0.78539819f;
  else if ((b & 0x04U) != 0U) yaw = 1.5707964f;
  else if ((b & 0x08U) != 0U) yaw = 2.3561945f;
  else if ((b & 0x10U) != 0U) yaw = -3.1415927f;
  else if ((b & 0x20U) != 0U) yaw = -2.3561945f;
  else if ((b & 0x40U) != 0U) yaw = -1.5707964f;
  else if ((b & 0x80U) != 0U) yaw = -0.78539819f;
  wr_f32(act, 0x1e60U, yaw);
  wr_f32(act, 0x278U, yaw);
  act[0x1e0e] = 1U;
  wr_u16(act, 0x1e5cU, 0U);
}

// 0x004fecf0 FUN_004fecf0 (CL_Alg_CbOrbitTarget)
// Ghidra: analysis/decompiled_io_dx/functions/0x4fecf0.c
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Alg_CbOrbitTarget(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  uint8_t* tgt = reinterpret_cast<uint8_t*>(CL_Handle_Resolve(rd_u32(act, 0x284U)));
  if (!tgt) { // 0x4fed07: test %eax,%eax; jne 0x4fed1f
    wr_u32(act, 0x284U, 0U);
    CL_Alg_PickNextState(act);
    return;
  }
  if (rd_u16(act, 0x1e02U) < 0x1fU) {
    const uint16_t lim = rd_u16(act, 0x2caU);
    if (lim == 0U || rd_u16(act, 0x1e04U) <= lim) {
      const int16_t t = rd_i16(act, 0x298U);
      if (t == 0) {
        wr_u16(act, 0x1e5cU, 0xffffU);
        wr_u32(act, 0x28cU, rd_u32(act, 0x290U));
        return;
      }
      float diff[4];
      CL_Vec4_SubProxy(diff, reinterpret_cast<const float*>(act + 0x750U),
                       reinterpret_cast<const float*>(tgt + 0x750U));
      const float yaw = CL_Vec3_Atan2XZ(diff);
      wr_i16(act, 0x298U, static_cast<int16_t>(t - 1));
      wr_u16(act, 0x1e5cU, 0U);
      wr_f32(act, 0x278U, yaw);
      wr_f32(act, 0x1e60U, yaw);
      act[0x1e0e] = (act[0x2b9] == 0U) ? 3U : 2U;
      return;
    }
  } else if ((act[0x2d0] & 1U) != 0U) {
    wr_u16(act, 0x1e5cU, 0xffffU);
    wr_u32(act, 0x28cU, rd_u32(act, 0x290U));
    return;
  }
  CL_Alg_PickNextState(act);
}

// 0x004fef30 FUN_004fef30 (CL_Alg_CbMoveFixedYaw)
// Ghidra: analysis/decompiled_io_dx/functions/0x4fef30.c
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Alg_CbMoveFixedYaw(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  if (rd_u16(act, 0x1e02U) < 0x1fU) {
    const uint16_t lim = rd_u16(act, 0x2caU);
    if (lim == 0U || rd_u16(act, 0x1e04U) <= lim) {
      const int16_t t = rd_i16(act, 0x298U);
      if (t == 0) {
        wr_u16(act, 0x1e5cU, 0xffffU);
        wr_u32(act, 0x28cU, rd_u32(act, 0x290U));
        return;
      }
      wr_u16(act, 0x1e5cU, 0U);
      wr_i16(act, 0x298U, static_cast<int16_t>(t - 1));
      wr_u32(act, 0x1e60U, rd_u32(act, 0x278U));
      act[0x1e0e] = (act[0x2b9] == 2U) ? 0U : 1U;
      return;
    }
  } else if ((act[0x2d0] & 1U) != 0U) {
    wr_u16(act, 0x1e5cU, 0xffffU);
    wr_u32(act, 0x28cU, rd_u32(act, 0x290U));
    return;
  }
  CL_Alg_PickNextState(act);
}

// 0x004ff140 FUN_004ff140 (CL_Alg_CbSeekPos)
// Ghidra: analysis/decompiled_io_dx/functions/0x4ff140.c
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Alg_CbSeekPos(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  if (CL_Alg_CheckMoveAbort(act) != 0U) return;

  float diff[4];
  CL_Vec4_SubProxy(diff, reinterpret_cast<const float*>(act + 0x750U),
                   reinterpret_cast<const float*>(act + 0x254U));
  diff[1] = 0.0f;
  float dist = CL_Vec3_LengthProxy(diff);
  // 0x004ff190..0x004ff1b8 tests x87 C0, also set for unordered.
  if (!(dist >= 0.01f)) dist = 0.01f;
  wr_f32(act, 0x274U, dist);
  if (!(dist >= rd_f32(act, 0x27cU))) {
    wr_u16(act, 0x1e5cU, 0xffffU);
    wr_u32(act, 0x28cU, rd_u32(act, 0x290U));
    return;
  }
  float yaw = CL_Vec3_Atan2XZ(diff);
  wr_f32(act, 0x278U, yaw);
  wr_u16(act, 0x1e5cU, 0U);
  switch (act[0x2b9]) {
    case 0U:
      if (dist < 20.0f) act[0x1e0e] = 1U;
      else if (dist > 24.0f) act[0x1e0e] = 0U;
      if (dist < 0.0f) {
        yaw = yaw + 3.1415927f;
        if (yaw > 3.1415927f) yaw -= 6.2831855f;
        else if (yaw < -3.1415927f) yaw += 6.2831855f;
        wr_f32(act, 0x278U, yaw);
      }
      break;
    case 1U:
    case 3U:
      if (dist < 0.0f) {
        yaw = yaw + 3.1415927f;
        if (yaw > 3.1415927f) yaw -= 6.2831855f;
        else if (yaw < -3.1415927f) yaw += 6.2831855f;
        wr_f32(act, 0x278U, yaw);
      }
      act[0x1e0e] = 1U;
      break;
    case 2U:
      if (dist < 0.0f) {
        yaw = yaw + 3.1415927f;
        if (yaw > 3.1415927f) yaw -= 6.2831855f;
        else if (yaw < -3.1415927f) yaw += 6.2831855f;
        wr_f32(act, 0x278U, yaw);
      }
      act[0x1e0e] = 0U;
      break;
    default:
      break;
  }
  wr_u32(act, 0x1e60U, rd_u32(act, 0x278U));
}

// 0x004ff460 FUN_004ff460 (CL_Alg_CbSeekPos3D)
// Ghidra: analysis/decompiled_io_dx/functions/0x4ff460.c
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Alg_CbSeekPos3D(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  if (CL_Alg_CheckMoveAbort(act) != 0U) return;

  float diff[4];
  CL_Vec4_SubProxy(diff, reinterpret_cast<const float*>(act + 0x750U),
                   reinterpret_cast<const float*>(act + 0x254U));
  const float raw_len = CL_Vec3_LenXZ(diff);
  const float dist = std::sqrt(raw_len);
  wr_f32(act, 0x274U, dist);
  // 0x004ff4c5..0x004ff4ca tests x87 C0, including unordered.
  if (!(raw_len >= 0.001f)) {
    wr_u16(act, 0x1e5cU, 0xffffU);
  } else {
    wr_f32(act, 0x1e60U, CL_Vec3_Atan2XZ(diff));
    wr_u16(act, 0x1e5cU, 0U);
    switch (act[0x2b9]) {
      case 0U:
        if (dist < 20.0f) act[0x1e0e] = 1U;
        else if (dist > 24.0f) act[0x1e0e] = 0U;
        break;
      case 1U:
      case 3U:
        act[0x1e0e] = 1U;
        break;
      case 2U:
        act[0x1e0e] = 0U;
        break;
      default:
        break;
    }
  }
  const float r = rd_f32(act, 0x27cU);
  // 0x004ff543..0x004ff568 clears vertical motion on unordered squares.
  if (diff[1] * diff[1] >= r * r) {
    wr_u16(act, 0x1e68U, !(rd_f32(act, 0x754U) > rd_f32(act, 0x258U)) ? 1U : 0xffffU);
  } else {
    wr_u16(act, 0x1e68U, 0U);
  }
  // 0x004ff585..0x004ff58a also treats unordered as arrival.
  if (!(dist >= r)) {
    wr_u16(act, 0x1e5cU, 0xffffU);
    wr_u16(act, 0x1e68U, 0U);
    const uint32_t next_fn = rd_u32(act, 0x290U);
    wr_u32(act, 0x28cU, next_fn);
    typedef void (CL_CDECL* Fn)(void*);
    // 0x004ff5a9 calls the continuation without a null check.
    if (!CL_PORT_GUARD(next_fn == 0U, "ALG 3D seek missing continuation"))
      reinterpret_cast<Fn>(cl_ptr32_decode<void>(next_fn))(act);
  }
}

// 0x004ff6c0 FUN_004ff6c0 (CL_Alg_CbStrafePoint)
// Ghidra: analysis/decompiled_io_dx/functions/0x4ff6c0.c
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Alg_CbStrafePoint(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  const int16_t t = rd_i16(act, 0x298U);
  if (t == 0) {
    const uint8_t* op = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x2a4U));
    // 0x004ffa45..0x004ffa4e reads the saved script without a null check.
    if (!CL_PORT_GUARD(!op, "ALG timed orbit missing script") && op[10] != 0U) {
      CL_Alg_SelectState(act, op[10]);
      return;
    }
    CL_Alg_PickNextState(act);
    return;
  }
  wr_i16(act, 0x298U, static_cast<int16_t>(t - 1));
  if (rd_u16(act, 0x1e02U) > 0x1eU) {
    if ((act[0x2d0] & 1U) != 0U) {
      wr_u16(act, 0x1e5cU, 0xffffU);
      wr_u32(act, 0x28cU, rd_u32(act, 0x290U));
      return;
    }
    CL_Alg_PickNextState(act);
    return;
  }
  const uint16_t lim = rd_u16(act, 0x2caU);
  if (lim != 0U && rd_u16(act, 0x1e04U) > lim) {
    CL_Alg_PickNextState(act);
    return;
  }
  uint8_t* tgt = reinterpret_cast<uint8_t*>(CL_Handle_Resolve(rd_u32(act, 0x284U)));
  if (!tgt) { // 0x4ff737: test %ebx,%ebx; jne 0x4ff751
    wr_u32(act, 0x284U, 0U);
    CL_Alg_PickNextState(act);
    return;
  }
  float goal[4] = {};
  const int8_t ref_mode = static_cast<int8_t>(rd_i8(act, 0x2b9U) >> 4);
  if (ref_mode == 0) {
    CL_Vec4_AddProxy(goal, reinterpret_cast<const float*>(tgt + 0x750U),
                     reinterpret_cast<const float*>(act + 0x254U));
  } else if (ref_mode == 1) {
    CL_Vec4_AddProxy(goal, reinterpret_cast<const float*>(act + 0x264U),
                     reinterpret_cast<const float*>(act + 0x254U));
  } else if (ref_mode == 2) {
    const uint8_t* p0 = reinterpret_cast<const uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_Player0Buf, 0x00ad9f28));
    CL_Vec4_AddProxy(goal, reinterpret_cast<const float*>(p0 + 0x750U),
                     reinterpret_cast<const float*>(act + 0x254U));
  }
  float diff[4];
  CL_Vec4_SubProxy(diff, reinterpret_cast<const float*>(act + 0x750U), goal);
  const float d_goal = CL_Vec3_LenXZRaw(diff);
  wr_f32(act, 0x274U, d_goal);
  // 0x004ff7d1..0x004ff7d6 tests x87 C0, set for below and unordered.
  if (!(d_goal >= rd_f32(act, 0x27cU))) {
    wr_u16(act, 0x1e5cU, 0xffffU);
    wr_u16(act, 0x1e68U, 0U);
    const uint32_t next_fn = rd_u32(act, 0x290U);
    wr_u32(act, 0x28cU, next_fn);
    typedef void (CL_CDECL* Fn)(void*);
    if (next_fn != 0U) reinterpret_cast<Fn>(cl_ptr32_decode<void>(next_fn))(act);
    return;
  }
  const float yaw_goal = CL_Vec3_Atan2XZ(diff);
  wr_f32(act, 0x1e60U, yaw_goal);
  wr_u16(act, 0x1e5cU, 0U);

  const uint8_t face_mode = act[0x2b9] & 4U;
  if (face_mode == 0U) {
    CL_Vec4_SubProxy(diff, reinterpret_cast<const float*>(act + 0x750U),
                     reinterpret_cast<const float*>(tgt + 0x750U));
  }
  const float d_face = CL_Vec3_LenXZRaw(diff);
  const float yaw_face = CL_Vec3_Atan2XZ(diff);
  const int8_t a_goal = static_cast<int8_t>(static_cast<int32_t>(
      yaw_goal * (static_cast<float>(40743664) / static_cast<float>(1000000))));
  const int8_t a_face = static_cast<int8_t>(static_cast<int32_t>(
      yaw_face * (static_cast<float>(40743664) / static_cast<float>(1000000))));
  const uint8_t quad = static_cast<uint8_t>(static_cast<uint8_t>((a_face - a_goal) + 0x20U) >> 6U);
  switch (quad) {
    case 0U:
      act[0x1e0e] = (d_goal > 30.0f && d_face > 30.0f) ? 0U : 1U;
      return;
    case 1U: {
      float ny = rd_f32(act, 0x1e60U) + 1.5707964f;
      if (ny > 3.1415927f) ny -= 6.2831855f;
      else if (ny < -3.1415927f) ny += 6.2831855f;
      wr_f32(act, 0x1e60U, ny);
      act[0x1e0e] = 3U;
      return;
    }
    case 2U: {
      if (d_goal > 30.0f && d_face > 30.0f) {
        act[0x1e1c] = 1U;
        CL_Actor_SetState(act, 8U);
        wr_u16(act, 0x1e5cU, 0xffffU);
        return;
      }
      float ny = rd_f32(act, 0x1e60U) + 3.1415927f;
      if (ny > 3.1415927f) ny -= 6.2831855f;
      else if (ny < -3.1415927f) ny += 6.2831855f;
      wr_f32(act, 0x1e60U, ny);
      act[0x1e0e] = 5U;
      return;
    }
    case 3U: {
      float ny = rd_f32(act, 0x1e60U) - 1.5707964f;
      if (ny > 3.1415927f) ny -= 6.2831855f;
      else if (ny < -3.1415927f) ny += 6.2831855f;
      wr_f32(act, 0x1e60U, ny);
      act[0x1e0e] = 2U;
      return;
    }
    default:
      return;
  }
}

// 0x004ffd70 LAB_004ffd70 (CL_Alg_CbWaitSpEnd)
// Disassembly: 0x004ffd70..0x004ffd89
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Alg_CbWaitSpEnd(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  if (act[0x1df7] != 0x10U) {
    wr_u32(act, 0x28cU, rd_u32(act, 0x290U));
  }
}

// 0x004ffe00 LAB_004ffe00 (CL_Alg_CbWaitSpChain)
// Disassembly: 0x004ffe00..0x004ffe46
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Alg_CbWaitSpChain(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  if (act[0x1df7] == 0x10U) return;
  const uint8_t* op = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x2a4U));
  // 0x004ffe0e..0x004ffe14 directly reads the saved script pointer.
  if (!CL_PORT_GUARD(!op, "ALG special chain missing script")) {
    uint8_t cond = act[0x18e];
    if (op[2] == 0U) cond = (cond == 0U) ? 1U : 0U;
    if (cond != 0U) {
      CL_Alg_SelectState(act, op[3]);
    }
  }
  wr_u32(act, 0x28cU, rd_u32(act, 0x290U));
}

// 0x004fffa0 LAB_004fffa0 (CL_Alg_CbPatrolScan)
// Disassembly: 0x004fffa0..0x005000ac
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Alg_CbPatrolScan(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  if (CL_Enemy_FindNearestTarget(act, 0.001f, rd_f32(act, 0x2a8U), rd_f32(act, 0x2acU)) != 0U) {
    uint8_t* cand = cl_ptr32_decode<uint8_t>(rd_u32(enemy_vis_u8(0x00b1db90U), 0U));
    if (cand) wr_u32(act, 0x284U, rd_u32(cand, 0U));
    wr_u32(act, 0x28cU, rd_u32(act, 0x290U));
    return;
  }
  float diff[4];
  CL_Vec4_SubProxy(diff, reinterpret_cast<const float*>(act + 0x750U),
                   reinterpret_cast<const float*>(act + 0x254U));
  diff[1] = 0.0f;
  const float dist = CL_Vec3_LengthProxy(diff);
  wr_f32(act, 0x274U, dist);
  const float arrival = rd_f32(act, 0x27cU);
  // 0x00500020..0x00500025 tests x87 C0, set for below or unordered.
  if (dist < arrival || std::isunordered(dist, arrival)) {
    wr_u16(act, 0x1e5cU, 0xffffU);
    wr_u32(act, 0x28cU, rd_u32(act, 0x290U));
    return;
  }
  const float yaw = CL_Vec3_Atan2XZ(diff);
  wr_f32(act, 0x278U, yaw);
  if (dist < 16.0f) {
    act[0x1e0e] = 1U;
  } else if (dist > 24.0f) {
    act[0x1e0e] = 0U;
  }
  wr_f32(act, 0x1e60U, yaw);
  wr_u16(act, 0x1e5cU, 0U);
}

// 0x00501830 LAB_00501830 (CL_Alg_CbWaitState8)
// Disassembly: 0x00501830..0x00501849
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Alg_CbWaitState8(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  if (act[0x1df7] != 8U) {
    wr_u32(act, 0x28cU, rd_u32(act, 0x290U));
  }
}

// ---------------------------------------------------------------------------
// Real Decompiled Shared & Prologue Enemy Handlers (Bug #24)
// ---------------------------------------------------------------------------
extern "C" float    CL_CDECL CL_Player_GetStickYawDiff(const void* actor_obj, int32_t want_abs);
extern "C" void     CL_CDECL CL_Cpc_StepMotionTime(void* actor_obj, uint32_t mode, float delta, int32_t flag);
extern "C" uint32_t CL_CDECL CL_WaveSpawner_CanSpawnNext(void* sp);
// helper: single-step angle wrap into [-pi, pi]
static inline float wrap_pi_local(float a) {
  if (a > 3.1415927f) return a - 6.2831855f;
  if (a < -3.1415927f) return a + 6.2831855f;
  return a;
}

// 0x00477da0 FUN_00477da0 (CL_Enemy_State1_TurnInit_B)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Enemy_State1_TurnInit_B(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  act[0x1df6] = 0U;
  wr_u32(act, 0x1dd0U, rd_u32(act, 0x744U));
  CL_Player_ZeroVel(act);
  wr_u32(act, 0x1dd4U, rd_u32(act, 0x744U));
  CL_Cpc_SetMotionClip(act, 0x0cU);
}

// 0x00477c60 FUN_00477c60 (CL_Enemy_State1_TurnTick_B)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Enemy_State1_TurnTick_B(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  if (CL_Player_CheckFall(act) != 0U) return;
  CL_Player_ZeroVel(act);
  float diff = rd_f32(act, 0x1e60U) - rd_f32(act, 0x744U);
  if (diff > 3.1415927f) diff -= 6.2831855f;
  else if (diff < -3.1415927f) diff += 6.2831855f;
  float step = diff;
  if (CL_Math_Fabs(diff) >= 0.02f) {
    const uint8_t* desc = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x1dc8U));
    // 0x00477d1f..0x00477d25 dereferences the turn descriptor. If port
    // data is missing, log and finish the turn so the actor can progress.
    const float turn_spd = CL_PORT_GUARD(!desc, "enemy turn missing descriptor")
                               ? CL_Math_Fabs(diff) : rd_f32(desc, 0x0cU);
    if (diff < -turn_spd) step = -turn_spd;
    else if (diff > turn_spd) step = turn_spd;
  } else {
    wr_u32(act, 0x744U, rd_u32(act, 0x1e60U));
    if (rd_i16(act, 0x1e5cU) == -1) {
      act[0x1e0f] = 0x1eU;
      CL_Actor_SetState(act, 0U);
    } else if (act[0x1e0e] == 0U) {
      CL_Actor_SetState(act, 3U);
    } else {
      CL_Actor_SetState(act, 2U);
    }
  }
  float ny = rd_f32(act, 0x744U) + step;
  if (ny > 3.1415927f) ny -= 6.2831855f;
  else if (ny < -3.1415927f) ny += 6.2831855f;
  wr_f32(act, 0x744U, ny);
  wr_f32(act, 0x1dd4U, ny);
}

// 0x004780a0 FUN_004780a0 (CL_Enemy_State2_WalkInit)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Enemy_State2_WalkInit(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  act[0x1df6] = 0U;
  CL_Player_ZeroVel(act);
  const uint8_t* desc = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x1dc8U));
  const int8_t mode = static_cast<int8_t>(act[0x1e0e]);
  switch (mode) {
    case 1:
      CL_Cpc_SetMotionClipBlend(act, 4U, 0x14U);
      if (desc) { wr_u32(act, 0x200U, rd_u32(desc, 0x18U)); wr_u32(act, 0x210U, rd_u32(desc, 0x1cU)); }
      break;
    case 2:
      CL_Cpc_SetMotionClipBlend(act, act[0x1e13] ? 8U : 10U, 0x14U);
      if (desc) { wr_u32(act, 0x200U, rd_u32(desc, 0x30U)); wr_u32(act, 0x210U, rd_u32(desc, 0x34U)); }
      break;
    case 3:
      CL_Cpc_SetMotionClipBlend(act, act[0x1e13] ? 10U : 8U, 0x14U);
      if (desc) { wr_u32(act, 0x200U, rd_u32(desc, 0x28U)); wr_u32(act, 0x210U, rd_u32(desc, 0x2cU)); }
      break;
    case 4:
      CL_Cpc_SetMotionClipBlend(act, 6U, 0x14U);
      if (desc) { wr_f32(act, 0x200U, -rd_f32(desc, 0x20U)); wr_f32(act, 0x210U, -rd_f32(desc, 0x24U)); }
      break;
    case 5:
      CL_Cpc_SetMotionClipBlend(act, 6U, 0x14U);
      if (desc) { wr_u32(act, 0x200U, rd_u32(desc, 0x20U)); wr_u32(act, 0x210U, rd_u32(desc, 0x24U)); }
      break;
    default:
      break;
  }
  CL_Sound_InitIdleSeTimer(act);
}

// 0x00477de0 FUN_00477de0 (CL_Enemy_State2_WalkTick)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Enemy_State2_WalkTick(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  if (CL_Player_CheckFall(act) != 0U) return;
  if (rd_i16(act, 0x1e5cU) == -1) {
    act[0x1e0f] = 0x1eU;
    CL_Actor_SetState(act, 0U);
    return;
  }
  if (act[0x1e0e] == 0U) {
    CL_Actor_SetState(act, 3U);
    return;
  }
  CL_Sound_TickIdleSeTimer(act);
  float diff = rd_f32(act, 0x1e60U) - rd_f32(act, 0x744U);
  if (diff > 3.1415927f) diff -= 6.2831855f;
  else if (diff < -3.1415927f) diff += 6.2831855f;
  if (CL_Math_Fabs(diff) > 1.5707964f) {
    CL_Actor_SetState(act, 1U);
    wr_u32(act, 0x1dd4U, rd_u32(act, 0x1e60U));
    wr_u16(act, 0x1dcU, 0x10U);
    wr_f32(act, 0x1dd8U, diff * 0.0625f);
    return;
  }
  if (CL_Math_Fabs(diff) > 0.02f) {
    const float step = (diff >= 0.0f) ? 0.02f : -0.02f;
    float ny = rd_f32(act, 0x744U) + step;
    if (ny > 3.1415927f) ny -= 6.2831855f;
    else if (ny < -3.1415927f) ny += 6.2831855f;
    wr_f32(act, 0x744U, ny);
  } else {
    wr_u32(act, 0x744U, rd_u32(act, 0x1e60U));
  }
  const uint8_t m = act[0x1e0e];
  const float y = rd_f32(act, 0x744U);
  float mv = y;
  if (m == 2U) mv = y + 1.5707964f;
  else if (m == 3U) mv = y - 1.5707964f;
  else if (m == 5U) mv = y + 3.1415927f;
  if (mv > 3.1415927f) mv -= 6.2831855f;
  else if (mv < -3.1415927f) mv += 6.2831855f;
  wr_f32(act, 0x1dd4U, mv);
  CL_Player_ApplyVelThunk(act);
  wr_u32(act, 0x1dd4U, rd_u32(act, 0x744U));
}

// 0x00478330 FUN_00478330 (CL_Enemy_State3_RunInit_B)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Enemy_State3_RunInit_B(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  act[0x1df6] = 0U;
  CL_Player_ZeroVel(act);
  CL_Cpc_SetMotionClip(act, 0x0cU);
  const uint8_t* desc = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x1dc8U));
  if (desc) {
    wr_u32(act, 0x200U, rd_u32(desc, 0x10U));
    wr_u32(act, 0x210U, rd_u32(desc, 0x14U));
  }
  CL_Sound_InitIdleSeTimer(act);
}

// 0x00478200 FUN_00478200 (CL_Enemy_State3_RunTick)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Enemy_State3_RunTick(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  if (CL_Player_CheckFall(act) != 0U) return;
  CL_Sound_TickIdleSeTimer(act);
  if (act[0x1d9] != 1U) {
    if (rd_i16(act, 0x1e5cU) == -1) {
      act[0x1d9] = static_cast<uint8_t>(act[0x1d9] + 1U);
      CL_Player_ZeroVel(act);
      CL_Cpc_SetMotionClipBlend(act, 0x10U, 0x32U);
      return;
    }
    const float da = CL_Player_GetStickYawDiff(act, 1);
    if (da > 1.5707964f) {
      CL_Actor_SetState(act, 1U);
      wr_u32(act, 0x1dd4U, rd_u32(act, 0x1e60U));
      // 0x00478294 reloads the descriptor after state entry; 0x0047829f..
      // 0x004782bd uses its byte even when it is zero.
      const uint8_t* desc = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x1dc8U));
      const uint8_t n = CL_PORT_GUARD(!desc, "enemy run turn missing descriptor") ? 10U : desc[0];
      wr_f32(act, 0x1dd8U, da / static_cast<float>(n));
      wr_u16(act, 0x1dcU, n);
    } else {
      // 0x0047825e..0x0047826d reads descriptor +8 directly.
      const uint8_t* desc = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x1dc8U));
      const float turn_rate = CL_PORT_GUARD(!desc, "enemy run steering missing descriptor") ? 0.0f : rd_f32(desc, 8U);
      CL_Player_LerpYaw(act, rd_f32(act, 0x1e60U), turn_rate);
      wr_u32(act, 0x744U, rd_u32(act, 0x1dd4U));
    }
    if (act[0x1e0e] == 0U) {
      CL_Player_ApplyVelThunk(act);
      return;
    }
    CL_Actor_SetState(act, 2U);
    return;
  }
  CL_Player_ApplyVelThunk(act);
  if (act[0x716] != 0U) CL_Actor_SetState(act, 0U);
}

// 0x004697b0 FUN_004697b0 (CL_E007_State3_RunInit)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_E007_State3_RunInit(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  act[0x1df6] = 0U;
  CL_Player_ZeroVel(act);
  CL_Cpc_SetMotionClipBlend(act, 0x0eU, 0x1eU);
  const uint8_t* desc = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x1dc8U));
  if (desc) {
    wr_f32(act, 0x200U, rd_f32(desc, 0x10U) * 0.7f);
    wr_f32(act, 0x210U, rd_f32(desc, 0x14U) * 0.7f);
  }
  act[0x1da] = 0U;
  act[0x1d9] = 0U;
  CL_Sound_InitIdleSeTimer(act);
}

// 0x00469620 FUN_00469620 (CL_E007_State3_RunTick)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_E007_State3_RunTick(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  if (CL_Player_CheckFall(act) != 0U) return;
  CL_Sound_TickIdleSeTimer(act);
  if (act[0x1da] == 0U) {
    const float da = CL_Player_GetStickYawDiff(act, 1);
    if (rd_i16(act, 0x1e5cU) == -1) {
      act[0x1da] = 2U;
    } else if (da <= 1.57079637f) {
      const uint8_t* desc = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x1dc8U));
      CL_Player_LerpYaw(act, rd_f32(act, 0x1e60U), rd_f32(desc, 8U));
      wr_u32(act, 0x744U, rd_u32(act, 0x1dd4U));
      if (act[0x1e0e] == 0U) {
        CL_Player_ApplyVelThunk(act);
        return;
      }
      act[0x1da] = 4U;
    } else {
      act[0x1da] = 3U;
    }
  }
  switch (act[0x1d9]) {
    case 0U:
      wr_f32(act, 0x200U, rd_f32(act, 0x200U) * 0.1f);
      act[0x1d9] = 1U;
      wr_f32(act, 0x210U, rd_f32(act, 0x210U) * 0.1f);
      [[fallthrough]];
    case 1U:
      CL_Player_ApplyVelThunk(act);
      if (act[0x716] != 0U || rd_u16(act, 0x6a8U) == 0U) {
        act[0x1d9] = act[0x1da];
      }
      return;
    case 2U:
      CL_Actor_SetState(act, 0U);
      return;
    case 3U: {
      CL_Actor_SetState(act, 1U);
      const float da = CL_Player_GetStickYawDiff(act, 1);
      const uint8_t* desc = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x1dc8U));
      wr_u32(act, 0x1dd4U, rd_u32(act, 0x1e60U));
      const uint32_t n = static_cast<uint32_t>(desc[0]);
      wr_f32(act, 0x1dd8U, da / static_cast<float>(static_cast<int32_t>(n)));
      wr_u16(act, 0x1dcU, static_cast<uint16_t>(n));
      return;
    }
    case 4U:
      CL_Actor_SetState(act, 2U);
      return;
    default:
      return;
  }
}

// 0x00469810 FUN_00469810 (CL_E007_State1_TurnTick)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_E007_State1_TurnTick(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  if (CL_Player_CheckFall(act) != 0U) return;
  if (act[0x1d9] == 0U) {
    float diff = rd_f32(act, 0x1e60U) - rd_f32(act, 0x744U);
    if (diff > kPi) diff -= kTwoPi;
    else if (diff < -kPi) diff += kTwoPi;
    const float abs_d = CL_Math_Fabs(diff);
    const uint16_t is_neg = (diff <= 0.0f) ? 1U : 0U;
    wr_u16(act, 0x1e0U, is_neg);
    CL_Cpc_SetMotionClipBlend(act, (is_neg != 0U) ? 0x1eU : 0x20U, 0x14U);
    wr_u32(act, 0x1dd4U, rd_u32(act, 0x744U));
    act[0x1d9] = 1U;
    wr_f32(act, 0x1dd8U, abs_d * 0.0125f);
    return;
  }
  if (act[0x1d9] == 1U) {
    const float d = (rd_i16(act, 0x1e0U) != 0) ? -rd_f32(act, 0x1dd8U) : rd_f32(act, 0x1dd8U);
    float ny = rd_f32(act, 0x744U) + d;
    if (ny > kPi) ny = (ny - kPi) - kPi;
    else if (ny < -kPi) ny = (ny + kPi) + kPi;
    wr_f32(act, 0x744U, ny);
    wr_f32(act, 0x1dd4U, ny);
    if (act[0x716] != 0U) act[0x1d9] = 2U;
    return;
  }
  CL_Actor_SetState(act, 0U);
}

// 0x00468fd0 FUN_00468fd0 (CL_E007_Sp6_Attack)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_E007_Sp6_Attack(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  if (CL_Player_CheckFall(act) != 0U) return;
  if (act[0x1da] == 0U) act[0x1da] = 1U;
  if (act[0x716] != 0U) CL_Actor_SetState(act, 0U);
}

// 0x00469010 FUN_00469010 (CL_E007_Sp8_SlamAttack)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_E007_Sp8_SlamAttack(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  if (CL_Player_CheckFall(act) != 0U) return;
  if (act[0x1da] == 0U) {
    CL_Fx_SpawnSlamShockwave(reinterpret_cast<const float*>(act + 0x750U));
    act[0x1da] = 1U;
  }
  if (act[0x716] != 0U) CL_Actor_SetState(act, 0U);
}

// 0x00469080 FUN_00469080 (CL_E007_Sp10_ChargeAttack)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_E007_Sp10_ChargeAttack(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  if (CL_Player_CheckFall(act) != 0U) return;
  const float* p0_pos = reinterpret_cast<const float*>(menu_slot_u8(0x00ada678U));
  switch (act[0x1da]) {
    case 0U:
      CL_Player_ZeroVel(act);
      wr_u32(act, 0x1dd4U, rd_u32(act, 0x744U));
      CL_Cpc_SetMotionClipBlend(act, 0x20aU, 0x14U);
      act[0x1da] = 1U;
      return;
    case 1U: {
      if (act[0x716] == 0U) return;
      float diff[4];
      CL_Vec4_SubProxy(diff, reinterpret_cast<const float*>(act + 0x750U), p0_pos);
      diff[1] = 0.0f;
      if (CL_Vec3_LengthProxy(diff) < 32.0f) {
        act[0x1da] = 3U;
        return;
      }
      float dy = CL_Vec3_Atan2XZ(diff) - rd_f32(act, 0x744U);
      if (dy > kPi) dy = (CL_Vec3_Atan2XZ(diff) - rd_f32(act, 0x744U)) - kTwoPi;
      else if (dy < -kPi) dy = (CL_Vec3_Atan2XZ(diff) - rd_f32(act, 0x744U)) + kTwoPi;
      if (CL_Math_Fabs(dy) > 0.52359998f) {
        act[0x1da] = 3U;
        return;
      }
      const uint8_t* desc = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x1dc8U));
      wr_f32(act, 0x200U, rd_f32(desc, 0x10U) * 0.6f);
      act[0x18e] = 0U;
      wr_u32(act, 0x210U, rd_u32(desc, 0x14U));
      CL_Cpc_SetMotionClipBlend(act, 0x208U, 3U);
      wr_u16(act, 0x1e02U, 0U);
      const int16_t v2d2 = rd_i16(act, 0x2d2U);
      wr_u16(act, 0x1dcU, (v2d2 > 1) ? static_cast<uint16_t>(v2d2 * 60) : 0x3cU);
      wr_u16(act, 0x1deU, 0U);
      act[0x1da] = 2U;
      [[fallthrough]];
    }
    case 2U: {
      CL_Player_ApplyVelThunk(act);
      float diff[4];
      CL_Vec4_SubProxy(diff, reinterpret_cast<const float*>(act + 0x750U), p0_pos);
      diff[1] = 0.0f;
      float dy = CL_Vec3_Atan2XZ(diff) - rd_f32(act, 0x744U);
      if (dy > kPi) dy = (CL_Vec3_Atan2XZ(diff) - rd_f32(act, 0x744U)) - kTwoPi;
      else if (dy < -kPi) dy = (CL_Vec3_Atan2XZ(diff) - rd_f32(act, 0x744U)) + kTwoPi;
      if (CL_Math_Fabs(dy) <= 0.78539819f) {
        const uint8_t* desc = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x1dc8U));
        CL_Player_LerpYaw(act, CL_Vec3_Atan2XZ(diff), rd_f32(desc, 8U) * 0.5f);
        wr_u32(act, 0x744U, rd_u32(act, 0x1dd4U));
        wr_u16(act, 0x1deU, 0U);
      } else {
        wr_u16(act, 0x1deU, static_cast<uint16_t>(rd_u16(act, 0x1deU) + 1U));
      }
      if (act[0x18e] != 0U) {
        const uint8_t* ht = reinterpret_cast<const uint8_t*>(CL_Handle_Resolve(rd_u32(act, 0x154U)));
        const uint16_t k = rd_u16(ht, 0x1ceU);
        if (k == 0U || k == 1U) act[0x1da] = 3U;
        else act[0x18e] = 0U;
      }
      if (rd_u16(act, 0x1e02U) > 1U) {
        act[0x1da] = 3U;
        return;
      }
      const int16_t rem = static_cast<int16_t>(rd_i16(act, 0x1dcU) - 1);
      wr_i16(act, 0x1dcU, rem);
      if (rem <= 0 || rd_i16(act, 0x1deU) >= 0x3c) {
        act[0x1da] = 3U;
      }
      return;
    }
    case 3U: {
      CL_Player_ApplyVelThunk(act);
      const uint8_t* desc = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x1dc8U));
      wr_f32(act, 0x200U, rd_f32(desc, 0x10U) * 0.1f);
      wr_f32(act, 0x210U, rd_f32(desc, 0x14U) * 0.1f);
      CL_Cpc_SetMotionClipBlend(act, 0x20cU, 0x0aU);
      act[0x1da] = 4U;
      return;
    }
    case 4U:
      CL_Player_ApplyVelThunk(act);
      if (act[0x716] == 0U) return;
      CL_Player_ZeroVel(act);
      act[0x1da] = 6U;
      CL_Actor_SetState(act, 0U);
      return;
    case 5U:
      return;
    case 6U:
      CL_Actor_SetState(act, 0U);
      return;
    default:
      return;
  }
}

// 0x00469470 FUN_00469470 (CL_E007_State16_SpDispatch)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_E007_State16_SpDispatch(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  if (act[0x1d9] == 0U) {
    act[0x1d9] = 1U;
    act[0x1da] = 0U;
    if (act[0x1df6] != 1U) CL_Player_ZeroVel(act);
    const uint16_t mot = kMots_E007_E044[act[0x1df9]];
    if (mot != 0U) CL_Cpc_SetMotionClipBlend(act, mot, 0x1eU);
  } else if (act[0x1d9] != 1U) {
    return;
  }
  typedef void (CL_CDECL* SpFn)(void*);
  // 0x005c54f0: 15-entry E007 sp dispatch table
  static const SpFn kSpTbl_005c54f0[15] = {
    CL_Enemy_Sp0_StandUp,              // 0: 0x0046b340
    CL_Enemy_SpWaitAnimEnd,            // 1: 0x00477900
    CL_Enemy_SpReturnIdle,             // 2: 0x0047dad0
    CL_Enemy_SpReturnIdle,             // 3: 0x0047dad0
    CL_Enemy_SpReturnIdle,             // 4: 0x0047dad0
    CL_Enemy_Sp5_GrabSlamThunk0046cff0,// 5: 0x0046cff0
    CL_E007_Sp6_Attack,                // 6: 0x00468fd0
    CL_E007_Sp6_Attack,                // 7: 0x00468fd0
    CL_E007_Sp8_SlamAttack,            // 8: 0x00469010
    CL_Enemy_SpReturnIdle,             // 9: 0x0047dad0
    CL_E007_Sp10_ChargeAttack,         // 10: 0x00469080
    CL_Enemy_SpReturnIdle,             // 11: 0x0047dad0
    CL_Enemy_SpReturnIdle,             // 12: 0x0047dad0
    CL_Enemy_SpReturnIdle,             // 13: 0x0047dad0
    CL_Enemy_SpReturnIdle,             // 14: 0x0047dad0
  };
  kSpTbl_005c54f0[act[0x1df9]](act);
}

// 0x00472ac0 FUN_00472ac0 (CL_E007_Hit7_Init)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_E007_Hit7_Init(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  const uint32_t mot = (act[0x1df6] == 0U) ? (((CL_Rand16() & 1U) != 0U) ? 0x11eU : 0x12aU) : 0x120U;
  CL_Cpc_SetMotionClipBlend(act, mot, 0x1eU);
  CL_Sound_PlayActorCatSe(4U, 1, reinterpret_cast<const float*>(act + 0x750U), act);
}

// 0x004694f0 FUN_004694f0 (CL_E007_Hit7_DeathTick)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_E007_Hit7_DeathTick(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  wr_u16(act, 0x1e08U, 0xffffU);
  switch (act[0x1da]) {
    case 0:
      wr_u16(act, 0x1deU, 0U);
      wr_u16(act, 0x1e2U, 0x80U);
      act[0x900] = 0x80U;
      if (rd_u16(act, 0x6a4U) == 0x11eU) { act[0x1da] = 1U; return; }
      if (rd_u16(act, 0x6a4U) == 0x12aU && rd_i16(act, 0x6a8U) == 0x50) {
        CL_Sound_PlayActorCatSe(2U, 0, reinterpret_cast<const float*>(act + 0x750U), act);
      }
      if (act[0x716] != 0U) { CL_Cpc_SetMotionClip(act, 0x11cU); act[0x1da] = 2U; }
      break;
    case 1:
      if (rd_i16(act, 0x6a8U) > 0x4f) act[0x1da] = 3U;
      break;
    case 2:
      if (rd_i16(act, 0x6a8U) > 0x1d) act[0x1da] = 3U;
      break;
    case 3:
      act[0x1df6] = 3U;
      act[0x188] = 0U;
      act[0x1da] = 4U;
      // fall through
    case 4:
      CL_Enemy_TriggerDeathFx(act);
      CL_Sound_PlayActorCatSe(3U, 0, reinterpret_cast<const float*>(act + 0x750U), act);
      act[0x1da] = 5U;
      break;
    default:
      if (act[0x1d5] == 1U || act[0x716] != 0U) {
        act[0x1d5] = 1U;
        CL_Enemy_FreeAndDrop(act);
      }
      break;
  }
}

// 0x0046dd30 FUN_0046dd30 (CL_E014_IdleInit)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_E014_IdleInit(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  CL_Player_ResetComboState(act);
  act[0x1df6] = 1U;
  CL_Cpc_SetMotionClip(act, 0U);
  if (act[0x1d1] == 0U) {
    act[0x1d1] = 1U;
    const uint16_t tot = rd_u16(act, 0x6a6U);
    if (tot > 0U) {
      CL_Cpc_StepMotionTime(act, 0U, static_cast<float>((CL_Rand16() & 0xffffU) % tot), 0);
    }
  }
  CL_Sound_InitIdleSeTimer(act);
}

// 0x0046dad0 FUN_0046dad0 (CL_E014_FloatMoveTick)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_E014_FloatMoveTick(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  if (act[0x1df7] == 1U || rd_i16(act, 0x1e5cU) != -1) {
    float diff = rd_f32(act, 0x1e60U) - rd_f32(act, 0x744U);
    if (diff > 3.1415927f) diff -= 6.2831855f;
    else if (diff < -3.1415927f) diff += 6.2831855f;
    if (CL_Math_Fabs(diff) >= 0.04f) {
      diff = (diff >= 0.0f) ? 0.04f : -0.04f;
    } else {
      act[0x1df7] = 0U;
    }
    wr_f32(act, 0x1dd8U, diff);
    if (rd_i16(act, 0x1e5cU) != -1) {
      const uint8_t* desc = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x1dc8U));
      if (desc) {
        const size_t off = (act[0x1e0e] == 0U) ? 0x10U : 0x18U;
        wr_u32(act, 0x200U, rd_u32(desc, off));
        wr_u32(act, 0x210U, rd_u32(desc, off + 4U));
      }
      const float dist = rd_f32(act, 0x274U);
      if (dist < 30.0f) {
        wr_f32(act, 0x200U, rd_f32(act, 0x200U) * dist * 0.033333335f);
        wr_f32(act, 0x210U, rd_f32(act, 0x210U) * dist * 0.033333335f);
      }
    }
  }
  const float fl_ceil = rd_f32(act, 0x240U) - 3.0f;
  float tgt_y = rd_f32(act, 0x1ddcU);
  if (fl_ceil < tgt_y) tgt_y = fl_ceil;
  const float dy = tgt_y - rd_f32(act, 0x754U);
  if (CL_Math_Fabs(dy) > 5.0f) {
    const uint8_t* desc = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x1dc8U));
    if (desc) {
      const float spd = rd_f32(desc, 0x10U);
      const float acc = rd_f32(desc, 0x14U);
      wr_f32(act, 0x1f8U, (dy >= 0.0f) ? spd : -spd);
      wr_f32(act, 0x208U, (dy >= 0.0f) ? acc : -acc);
    }
  }
  const float ny = wrap_pi_local(rd_f32(act, 0x1dd4U) + rd_f32(act, 0x1dd8U));
  wr_f32(act, 0x1dd4U, ny);
  wr_f32(act, 0x744U, ny);
  CL_Player_ApplyVelThunk(act);
  wr_f32(act, 0x1f8U, rd_f32(act, 0x1f8U) * 0.9f);
  wr_f32(act, 0x208U, rd_f32(act, 0x208U) * 0.9f);
  wr_f32(act, 0x200U, rd_f32(act, 0x200U) * 0.9f);
  wr_f32(act, 0x210U, rd_f32(act, 0x210U) * 0.9f);
  wr_f32(act, 0x1dd8U, rd_f32(act, 0x1dd8U) * 0.9f);
  CL_Sound_TickIdleSeTimer(act);
}

// 0x00455da0 FUN_00455da0 (CL_Actor_SpWaitAnimEnd00455da0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Actor_SpWaitAnimEnd00455da0(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  if (act[0x716] != 0U) {
    CL_Actor_SetState(act, 0U);
  }
}

// 0x0046df00 FUN_0046df00 (CL_E014_State16_SpDispatch)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_E014_State16_SpDispatch(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  if (act[0x1d9] == 0U) {
    act[0x1d9] = 1U;
    act[0x1da] = 0U;
    if (act[0x1df6] != 1U) CL_Player_ZeroVel(act);
    const uint16_t mot = kMots_E014[act[0x1df9]];
    if (mot != 0U) CL_Cpc_SetMotionClip(act, mot);
  } else if (act[0x1d9] != 1U) {
    return;
  }
  typedef void (CL_CDECL* SpFn)(void*);
  // 0x005c5c78: 15-entry E014 sp dispatch table
  static const SpFn kSpTbl_005c5c78[15] = {
    CL_Actor_SpWaitAnimEnd00455da0,    // 0: 0x00455da0
    CL_Enemy_SpReturnIdle,             // 1: 0x0047dad0
    CL_Enemy_SpReturnIdle,             // 2: 0x0047dad0
    CL_Enemy_SpReturnIdle,             // 3: 0x0047dad0
    CL_Enemy_SpReturnIdle,             // 4: 0x0047dad0
    CL_E009_Sp5_GrabSlam,              // 5: 0x004699a0
    CL_Unk0046ddc0,                    // 6: 0x0046ddc0
    CL_Enemy_TickDashAttack0046de00,   // 7: 0x0046de00
    CL_Unk0046ddc0,                    // 8: 0x0046ddc0
    CL_Unk0046ddc0,                    // 9: 0x0046ddc0
    CL_Unk0046ddc0,                    // 10: 0x0046ddc0
    CL_Unk0046ddc0,                    // 11: 0x0046ddc0
    CL_Unk0046ddc0,                    // 12: 0x0046ddc0
    CL_Unk0046ddc0,                    // 13: 0x0046ddc0
    CL_Unk0046ddc0,                    // 14: 0x0046ddc0
  };
  kSpTbl_005c5c78[act[0x1df9]](act);
}

// 0x0046df80 FUN_0046df80 (CL_E014_Hit_Init)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_E014_Hit_Init(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  act[0x1df6] = 1U;
  CL_Cpc_SetMotionClip(act, 0x100U);
  CL_Player_StepTurnVel(act, static_cast<float>(rd_u16(act, 0x6a6U)), rd_f32(act, 0x200U));
}

// 0x00472d90 FUN_00472d90 (CL_E014_Hit_Tick)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_E014_Hit_Tick(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  CL_Player_StepVel(act);
  if (act[0x716] != 0U) {
    wr_u32(act, 0x1dd4U, rd_u32(act, 0x1dccU));
    CL_Actor_SetState(act, 0U);
  }
}

// 0x0046b340 FUN_0046b340 (CL_Enemy_Sp0_StandUp)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Enemy_Sp0_StandUp(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  if (act[0x1da] == 0U) {
    CL_Cpc_SetMotionClip(act, 0x224U);
    act[0x1da] = 1U;
  }
  if (CL_Player_CheckFall(act) == 0U && act[0x716] != 0U) {
    CL_Actor_SetState(act, 0U);
  }
}

// 0x0046b390 FUN_0046b390 (CL_E014_Sp2_Hover)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_E014_Sp2_Hover(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  if (CL_Player_CheckFall(act) != 0U) return;
  if (act[0x1da] == 0U) {
    if (act[0x716] != 0U) {
      CL_Cpc_SetMotionClip(act, 0x230U);
      act[0x1da] = 1U;
    }
  } else if (act[0x716] != 0U) {
    CL_Actor_SetState(act, 0U);
  }
}

// 0x0046b400 FUN_0046b400 (CL_E014_Sp6_Attack)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_E014_Sp6_Attack(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  if (CL_Player_CheckFall(act) != 0U) return;
  if (act[0x1da] == 0U) {
    CL_Cpc_SetMotionClipBlend(act, 0x200U, 0x14U);
    act[0x1da] = 1U;
  }
  if (act[0x716] != 0U) CL_Actor_SetState(act, 0U);
}

// 0x00507830 FUN_00507830 (CL_WaveSpawner_IsExhausted)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_WaveSpawner_IsExhausted(uint32_t sp_h) {
  const uint8_t* sp = cl_ptr32_decode<uint8_t>(sp_h);
  const uint8_t* cfg = cl_ptr32_decode<uint8_t>(rd_u32(sp, 0xb4U));
  if (cfg[0x1a] == 0U) return 0U;
  return (sp[0xba] >= cfg[0x1a]) ? 1U : 0U;
}

// 0x00478820 FUN_00478820 (CL_E047_CheckGenExhausted)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_E047_CheckGenExhausted(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  if (CL_WaveSpawner_IsExhausted(rd_u32(act, 0x288U)) == 0U) {
    wr_u16(act, 0x190U, 0x1000U);
    if (rd_u16(act, 0x6a4U) != 0U) CL_Cpc_SetMotionClipBlend(act, 0U, 0x32U);
    return 0U;
  }
  wr_u16(act, 0x190U, 0x7fffU);
  if ((act[0x1d1] & 0x80U) == 0U) {
    if (act[0x716] != 0U) {
      CL_Sound_PlayActorCatSe(3U, 0, reinterpret_cast<const float*>(act + 0x750U), act);
      CL_Cpc_SetMotionClipBlend(act, 0x106U, 0x1eU);
      act[0x1d1] |= 0x80U;
    }
    return 1U;
  }
  if (rd_u16(act, 0x6a4U) == 0x106U && act[0x716] == 0U) return 1U;
  if (rd_u16(act, 0x6a4U) != 0x108U) CL_Cpc_SetMotionClipBlend(act, 0x108U, 0x32U);
  return 1U;
}

// 0x0046f6a0 FUN_0046f6a0 (CL_E047_IdleInit)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_E047_IdleInit(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  CL_Player_ResetComboState(act);
  act[0x1df6] = 0U;
  CL_Player_ZeroVel(act);
  CL_E047_CheckGenExhausted(act);
}

// 0x0046f660 FUN_0046f660 (CL_E047_IdleTick)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_E047_IdleTick(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  if (CL_E047_CheckGenExhausted(act) != 0U) return;
  void* sp = cl_ptr32_decode<void>(rd_u32(act, 0x288U));
  if (sp && CL_WaveSpawner_CanSpawnNext(sp) != 0U) {
    act[0x1df9] = 6U;
    CL_Actor_SetState(act, 0x10U);
  }
}

// 0x00507900 FUN_00507900 (CL_WaveSpawner_TrySpawnStep)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_WaveSpawner_TrySpawnStep(void* spawner) {
  if (CL_WaveSpawner_CanSpawnNext(spawner) == 0U) {
    return 0U;
  }
  uint8_t* sp = static_cast<uint8_t*>(spawner);
  const uint8_t* cfg = cl_ptr32_decode<const uint8_t>(rd_u32(sp, 0xb4U));
  int16_t timer = 0;
  std::memcpy(&timer, sp + 0xb8U, 2U);
  if (timer == 0) {
    const uint32_t r = CL_Rand16();
    const uint8_t span = cfg[0x18];
    int16_t base_cd = 0;
    std::memcpy(&base_cd, cfg + 0x12U, 2U);
    sp[0xba] = static_cast<uint8_t>(sp[0xba] + 1U);
    const int16_t next_cd = static_cast<int16_t>((static_cast<uint64_t>(r & 0xffU) %
        static_cast<uint64_t>(static_cast<uint32_t>(span) + 1U)) + static_cast<uint64_t>(base_cd));
    std::memcpy(sp + 0xb8U, &next_cd, 2U);

    const uint32_t slot_n = rd_u32(sp, 0x50U) & 0xfU;
    const uint32_t spawned = sp[0xb0];
    const uint64_t diff = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(slot_n - spawned)));
    const uint32_t mod_n = cfg[0x11];
    const int32_t idx = (mod_n != 0U) ? static_cast<int32_t>(diff % static_cast<uint64_t>(mod_n)) : 0;
    uint8_t* enemy = static_cast<uint8_t*>(CL_Enemy_Spawn(sp, 1, cfg + 0x2cU + static_cast<size_t>(idx) * 0x10U));
    enemy[0x1d6] = 2U;
    enemy[0x1d0] = 1U;
    enemy[0x1df9] = 0U;
    CL_Actor_SetState(enemy, 0x10U);
    const float* epos = reinterpret_cast<const float*>(enemy + 0x750U);
    if (sp[0xb0] != 0U) {
      void* owner = CL_Handle_Resolve(rd_u32(sp, 0xa4U));
      CL_Fx_SpawnE047Portal(epos, owner);
      CL_Sound_PlayActorCatSe(0x22U, 6, epos, enemy);
      return 1U;
    }
    CL_Fx_SpawnE047Portal(epos, nullptr);
    CL_Sound_PlayActorCatSe(0x22U, 6, epos, enemy);
  } else if (menu_ref<uint8_t>(0x00ad2e8cU) == 0U) {
    timer = static_cast<int16_t>(timer - 1);
    std::memcpy(sp + 0xb8U, &timer, 2U);
    return 1U;
  }
  return 1U;
}

// 0x0046f5a0 FUN_0046f5a0 (CL_E047_Sp6_Spawn)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_E047_Sp6_Spawn(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  if (act[0x1da] == 0U) {
    void* sp = cl_ptr32_decode<void>(rd_u32(act, 0x288U));
    if (CL_WaveSpawner_TrySpawnStep(sp) != 0U) {
      return;
    }
    act[0x1da] = static_cast<uint8_t>(act[0x1da] + 1U);
  } else if (act[0x1da] != 1U) {
    return;
  }
  if (act[0x716] != 0U) {
    CL_Actor_SetState(act, 0U);
  }
}

// 0x0046f5f0 FUN_0046f5f0 (CL_E047_State16_SpDispatch)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_E047_State16_SpDispatch(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  const uint8_t sub = act[0x1df9];
  if (act[0x1d9] == 0U) {
    act[0x1da] = 0U;
    act[0x1d9] = 1U;
    const uint16_t mot = (sub < 12U) ? kMots_E047[sub] : 0U;
    if (mot != 0U) CL_Cpc_SetMotionClipBlend(act, mot, 0x14U);
  } else if (act[0x1d9] != 1U) {
    return;
  }
  if (sub == 6U) CL_E047_Sp6_Spawn(act);
  else CL_Enemy_SpReturnIdle(act);
}

// 0x0046f850 FUN_0046f850 (CL_E047_HitDeathInit)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_E047_HitDeathInit(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  wr_u16(act, 0x1e08U, 0xffffU);
  CL_Player_ZeroVel(act);
  CL_Cpc_SetMotionClip(act, 0x104U);
  act[0x1df6] = 3U;
  CL_Fx_SpawnDeathAura(act, 0x1eU);
  CL_Sound_PlayActorCatSe(4U, 0, reinterpret_cast<const float*>(act + 0x750U), act);
}

// 0x0046f8d0 FUN_0046f8d0 (CL_E047_HitStaggerInit)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_E047_HitStaggerInit(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  act[0x1df6] = 0U;
  CL_Cpc_SetMotionClip(act, 0x100U);
  CL_Sound_PlayActorCatSe(1U, 0, reinterpret_cast<const float*>(act + 0x750U), act);
}

// 0x0046f6d0 FUN_0046f6d0 (CL_E047_HitStaggerTick)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_E047_HitStaggerTick(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  if (CL_Player_CheckFall(act) == 0U && act[0x716] != 0U) {
    wr_u32(act, 0x1dd4U, rd_u32(act, 0x1dccU));
    CL_Actor_SetState(act, 0U);
  }
}

// 0x0046f710 FUN_0046f710 (CL_E047_HitDeathTick)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_E047_HitDeathTick(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  wr_u16(act, 0x1e08U, 0xffffU);
  switch (act[0x1da]) {
    case 0U:
      if (act[0x716] == 0U) return;
      CL_Sound_PlayActorCatSe(2U, 0, reinterpret_cast<const float*>(act + 0x750U), act);
      CL_Sound_PlayActorCatSe(2U, 1, reinterpret_cast<const float*>(act + 0x750U), act);
      CL_Cpc_SetMotionClip(act, 0x11cU);
      act[0x1da] = 1U;
      [[fallthrough]];
    case 1U: {
      if (act[0x716] == 0U) return;
      act[0x900] = 0x80U;
      wr_u16(act, 0x1e2U, 0x80U);
      const uint32_t half = static_cast<uint32_t>(rd_u16(act, 0x6a6U)) >> 1U;
      wr_u16(act, 0x1deU, static_cast<uint16_t>(0x80 / static_cast<int32_t>(half)));
      CL_Sound_PlayActorCatSe(3U, 0, reinterpret_cast<const float*>(act + 0x750U), act);
      act[0x1da] = 2U;
      [[fallthrough]];
    }
    case 2U: {
      int16_t a = static_cast<int16_t>(rd_i16(act, 0x1e2U) - rd_i16(act, 0x1deU));
      wr_i16(act, 0x1e2U, a);
      if (a <= 0) {
        wr_i16(act, 0x1e2U, 1);
        act[0x1e10] = 2U;
        act[0x1da] = 3U;
      }
      act[0x900] = act[0x1e2];
      if (act[0x20] == 1U && act[0x1d5] == 0U) {
        act[0x1d5] = CL_Fx_SpawnDisintegrateTask00491e50(act) ? 2U : 1U; // 0x46f833: test %eax,%eax; setne %dl; inc %edx
      }
      return;
    }
    default:
      if (act[0x1d5] == 1U) {
        CL_Enemy_FreeAndDrop(act);
      }
      return;
  }
}

// 0x00437950 FUN_00437950 (CL_Boss0_State0_Tick)
// Disassembly: 0x00437950..0x0043795f
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Boss0_State0_Tick(void* actor) {
  CL_Actor_SetState(actor, 4U);
}

// 0x00438c00 FUN_00438c00 (CL_Boss0_State4_Init)
// Disassembly: 0x00438c00..0x00438c16
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Boss0_State4_Init(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  act[0x1df6] = 1U;
  CL_Cpc_SetMotionAndEval(act, 0U);
}

static void* resolve_va_fn_ptr(uint32_t va);

// Verbatim lightweight enemy state handlers & thunks
static void CL_CDECL CL_E004_State0_IdleInit(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  CL_Actor_ResetSubphaseFrame(act, static_cast<int16_t>(180U + (CL_Rand16() & 0xffffU) % 180U));
  CL_Enemy_State0_IdleInit(act);
}

static void CL_CDECL CL_Enemy_State12_IdleInitThunk(void* actor) {
  CL_Enemy_State0_IdleInit(actor);
}

static void CL_CDECL CL_Enemy_State12_IdleTickThunk(void* actor) {
  CL_Enemy_State0_IdleTick(actor);
}

static void CL_CDECL CL_Enemy_State1_ZeroVelYawInit(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  act[0x1df6] = 0U;
  wr_u32(act, 0x1dd0U, rd_u32(act, 0x744U));
  CL_Player_ZeroVel(act);
}

static void CL_CDECL CL_E004_Sp5_GrabThrowThunk(void* actor) {
  CL_Boss_TickGrabThrowB0045cce0(actor);
}

static void CL_CDECL CL_E011_State0_IdleInit(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  const uint8_t* st = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x1e2cU));
  wr_u16(act, 0x1dfeU, 0U);
  wr_u16(act, 0x1e00U, st ? rd_u16(st, 2U) : 0U);
  CL_Enemy_State0_IdleInit(act);
}

static void CL_CDECL CL_E021_State1_InitToWalk(void* actor) {
  CL_Actor_SetState(actor, 2U);
}

static void CL_CDECL CL_E024_State2_WalkTickThunk(void* actor) {
  CL_Enemy_State2_WalkTick(actor);
}

static inline float e004_wrap_angle(float a) {
  constexpr float kPi = 3.1415927f;
  constexpr float kTwoPi = 6.2831855f;
  if (a > kPi) a -= kTwoPi;
  else if (a < -kPi) a += kTwoPi;
  return a;
}

// 0x00467e40 FUN_00467e40
static int32_t e004_check_bone_below_floor_00467e40(const uint8_t* act) {
  const uint8_t* bn = cl_ptr32_decode<const uint8_t>(rd_u32(act, 0x2e4U + 7U * 4U));
  if (!bn) return 0;
  CL_TempMat_Load(reinterpret_cast<const float*>(bn + 0xc0U));
  float v[4]{};
  CL_Color_UnpackSignedBytesToVec4(v, 0x0700000cU);
  CL_TempMat_TransformVec3Mat(v, v);
  return (v[1] > (rd_f32(act, 0x240U) - 3.0f)) ? 1 : 0;
}

// 0x00467ec0 FUN_00467ec0
static int32_t e004_check_target_bad_00467ec0(const uint8_t* act, const uint8_t* target) {
  if (!target) return 1;
  const float d = CL_Unk0047e290(act, target);
  if (d < 48.0f || d > 112.0f) return 1;
  const float ay = rd_f32(act, 0x754U);
  const float ty = rd_f32(target, 0x754U);
  if (ay <= ty) return 0;
  return (CL_Math_Fabs(ay - ty) > 32.0f) ? 1 : 0;
}

// 0x004677a0 FUN_004677a0 (CL_E004_Sp10_LeapLand004677a0)
extern "C" void CL_CDECL CL_E004_Sp10_LeapLand004677a0(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  switch (act[0x1da]) {
    case 0U:
      if (CL_Player_CheckFall(act) != 0U) return;
      CL_Player_ZeroVel(act);
      CL_Cpc_SetMotionClip(act, 0x21cU);
      act[0x1df6] = 1U;
      act[0x1da] = 1U;
      return;
    case 1U:
      if (rd_i16(act, 0x6a8U) >= 0x19) {
        act[0x1da] = 2U;
      }
      return;
    case 2U:
      if (rd_i16(act, 0x6a8U) == 0x37) {
        const uint8_t* desc = cl_ptr32_decode<const uint8_t>(rd_u32(act, 0x1dc8U));
        wr_f32(act, 0x1f4U, rd_f32(act, 0x1e4U) * 1.0005f);
        wr_f32(act, 0x1f8U, 0.0f);
        wr_f32(act, 0x1fcU, rd_f32(act, 0x1ecU) * 1.0005f);
        wr_u32(act, 0x200U, 0U);
        wr_u32(act, 0x204U, 0U);
        wr_u32(act, 0x208U, desc ? rd_u32(desc, 0x3cU) : 0U);
        wr_u32(act, 0x20cU, 0U);
        wr_u32(act, 0x210U, 0U);
        CL_Player_StepVel(act);
        act[0x1da] = 3U;
        return;
      }
      if (CL_Player_CheckFootGround(act) != 0U) {
        wr_u32(act, 0x754U, rd_u32(act, 0x240U));
        CL_Cpc_SetMotionClipBlend(act, 0x18U, 0x14U);
        act[0x1da] = 4U;
      }
      return;
    case 3U:
      CL_Player_StepVel(act);
      if (CL_Player_CheckFootGround(act) != 0U) {
        wr_u32(act, 0x754U, rd_u32(act, 0x240U));
        CL_Cpc_SetMotionClipBlend(act, 0x18U, 0x14U);
        act[0x1da] = 4U;
      }
      return;
    case 4U:
      CL_Player_ZeroVel(act);
      act[0x1df6] = 0U;
      wr_u32(act, 0x754U, rd_u32(act, 0x240U));
      act[0x1da] = 5U;
      // fallthrough
    case 5U:
      if (act[0x716] != 0U) {
        CL_Actor_SetState(act, 0U);
      }
      return;
  }
}

// 0x00467940 FUN_00467940 (CL_E004_Sp11_DiveSlash00467940)
extern "C" void CL_CDECL CL_E004_Sp11_DiveSlash00467940(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  uint8_t* target = static_cast<uint8_t*>(CL_Handle_Resolve(rd_u32(act, 0x284U)));
  switch (act[0x1da]) {
    case 0U:
      if (e004_check_target_bad_00467ec0(act, target) != 0) {
        act[0x1da] = 11U;
        return;
      }
      CL_Player_ZeroVel(act);
      CL_Cpc_SetMotionClip(act, 0x28U);
      act[0x1df6] = 1U;
      wr_u16(act, 0x1deU, 10U);
      act[0x1da] = 1U;
      return;
    case 1U:
      if (rd_i16(act, 0x6a8U) >= 0x1f && e004_check_bone_below_floor_00467e40(act) == 0) {
        CL_Cpc_DisableLayer(act + 0x2e4U, 0U);
        CL_Cpc_DisableLayer(act + 0x2e4U, 1U);
        const uint8_t* desc = cl_ptr32_decode<const uint8_t>(rd_u32(act, 0x1dc8U));
        wr_f32(act, 0x1f8U, 0.0f);
        wr_u16(act, 0x1dcU, 0U);
        wr_u32(act, 0x208U, desc ? rd_u32(desc, 0x3cU) : 0U);
        act[0x1da] = 2U;
        return;
      }
      if (act[0x716] != 0U) {
        act[0x1da] = 6U;
      }
      return;
    case 2U:
      CL_Player_ApplyVelThunk(act);
      wr_u16(act, 0x1dcU, static_cast<uint16_t>(rd_u16(act, 0x1dcU) + 1U));
      if (e004_check_bone_below_floor_00467e40(act) != 0) {
        CL_Player_ZeroVel(act);
        CL_Cpc_EnableLayer(act + 0x2e4U, 0U);
        CL_Cpc_EnableLayer(act + 0x2e4U, 1U);
        act[0x1da] = 3U;
      }
      return;
    case 3U:
      if (act[0x716] != 0U) {
        wr_u32(act, 0x754U, rd_u32(act, 0x240U));
        act[0x1da] = (rd_i16(act, 0x1dcU) < 0x14) ? 6U : 4U;
      }
      return;
    case 4U:
      CL_Cpc_SetMotionClipBlend(act, 0x2cU, 0x14U);
      act[0x1da] = 5U;
      return;
    case 5U:
      if (rd_i16(act, 0x6a8U) >= 0x22 && CL_Player_CheckFall(act) != 0U) return;
      if (act[0x716] != 0U) {
        act[0x1da] = 11U;
      }
      return;
    case 6U: {
      if (e004_check_target_bad_00467ec0(act, target) != 0) {
        act[0x1da] = 4U;
        return;
      }
      const int16_t t = static_cast<int16_t>(rd_i16(act, 0x1deU) - 1);
      wr_u16(act, 0x1deU, static_cast<uint16_t>(t));
      if (t > 0) return;
      CL_Cpc_SetMotionClip(act, 0x212U);
      const float half_dur = static_cast<float>(rd_u16(act, 0x6a6U)) * 0.5f;
      CL_Unk0047eb80(act, half_dur, -32.0f, reinterpret_cast<const float*>(target + 0x750U));
      float diff[4]{};
      CL_Vec4_SubProxy(diff, reinterpret_cast<const float*>(act + 0x750U),
                       reinterpret_cast<const float*>(target + 0x750U));
      diff[1] = 0.0f;
      const float yaw_t = e004_wrap_angle(CL_Vec3_Atan2XZ(diff));
      const float dy = e004_wrap_angle(yaw_t - rd_f32(act, 0x744U));
      wr_f32(act, 0x1dd8U, (half_dur != 0.0f) ? (dy / half_dur) : 0.0f);
      act[0x1da] = 7U;
      return;
    }
    case 7U: {
      const float yaw = e004_wrap_angle(rd_f32(act, 0x744U) + rd_f32(act, 0x1dd8U));
      wr_f32(act, 0x744U, yaw);
      CL_Player_ApplyVelThunk(act);
      if (rd_f32(act, 0x1f8U) >= 0.0f) {
        act[0x1da] = 8U;
      }
      return;
    }
    case 8U:
      CL_Player_ApplyVelThunk(act);
      if (e004_check_bone_below_floor_00467e40(act) != 0) {
        const float floor_y = rd_f32(act, 0x240U);
        const uint8_t* b7 = cl_ptr32_decode<const uint8_t>(rd_u32(act, 0x300U));
        if (b7) {
          CL_TempMat_Load(reinterpret_cast<const float*>(b7 + 0xc0U));
          float p[4] = { 9.0f, 0.0f, 0.0f, 1.0f };
          CL_TempMat_TransformVec3Mat(p, p);
          p[1] = floor_y;
          CL_Fx_SpawnLandDust(p);
        }
        const uint8_t* b10 = cl_ptr32_decode<const uint8_t>(rd_u32(act, 0x30cU));
        if (b10) {
          CL_TempMat_Load(reinterpret_cast<const float*>(b10 + 0xc0U));
          float p[4] = { -9.0f, 0.0f, 0.0f, 1.0f };
          CL_TempMat_TransformVec3Mat(p, p);
          p[1] = floor_y;
          CL_Fx_SpawnLandDust(p);
        }
        CL_Player_ZeroVel(act);
        CL_Cpc_SetMotionClipBlend(act, 0x214U, 0x1eU);
        act[0x1da] = 9U;
      }
      return;
    case 9U:
      if (act[0x716] != 0U) {
        CL_Cpc_SetMotionClip(act, 0x216U);
        act[0x1da] = 10U;
      }
      return;
    case 10U: {
      const int16_t cur = rd_i16(act, 0x6a8U);
      if (cur > 0x11 && CL_Player_CheckFootGround(act) != 0U) {
        if (cur < 0x1a) {
          CL_Cpc_StepMotionTime(act, 0U, 26.0f, 0);
        }
        act[0x1df6] = 0U;
        wr_u32(act, 0x754U, rd_u32(act, 0x240U));
      }
      if (rd_i16(act, 0x6a8U) >= 0x1a && CL_Player_CheckFall(act) != 0U) return;
      if (act[0x716] != 0U) {
        act[0x1da] = 11U;
      }
      return;
    }
    case 11U:
      act[0x1df6] = 0U;
      CL_Actor_SetState(act, 0U);
      return;
  }
}

// 0x00467f40 FUN_00467f40 (CL_E004_Sp12_TeleportDrop00467f40)
extern "C" void CL_CDECL CL_E004_Sp12_TeleportDrop00467f40(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  switch (act[0x1da]) {
    case 0U:
      act[0x1df6] = 0U;
      CL_Player_ZeroVel(act);
      CL_Cpc_SetMotionClip(act, 0x228U);
      wr_u16(act, 0x1dcU, 0x1eU);
      act[0x1da] = 1U;
      return;
    case 1U: {
      if (rd_i16(act, 0x6a8U) == 0x1e) {
        act[0x188] = 0U;
        wr_u16(act, 0x1e08U, 0xffffU);
      }
      if (act[0x716] == 0U) return;
      const int16_t t = static_cast<int16_t>(rd_i16(act, 0x1dcU) - 1);
      wr_u16(act, 0x1dcU, static_cast<uint16_t>(t));
      if (t > 0) return;
      uint8_t* p0 = reinterpret_cast<uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_Player0Buf, 0x00ad9f28));
      if (p0[0x1df6] != 0U) return;
      std::memcpy(act + 0x750U, p0 + 0x750U, 16U);
      const uint32_t* desc_tbl = CL_GLOBAL_PTR(uint32_t, g_Unk005cc7f8, 0x005cc7f8);
      const uint16_t slot = rd_u16(act, 0x1ceU);
      const uint8_t* d = (slot < 0x80U) ? cl_ptr32_decode<const uint8_t>(desc_tbl[slot]) : nullptr;
      const float* wall_params = d ? reinterpret_cast<const float*>(d + 0x90U) : nullptr;
      CL_Stage_CheckWall(
          reinterpret_cast<float*>(act + 0x750U),
          reinterpret_cast<const float*>(act + 0x750U),
          reinterpret_cast<const float*>(act + 0x750U),
          wall_params);
      const uint64_t fl = CL_Stage_EvalFloor(
          reinterpret_cast<float*>(act + 0x234U),
          reinterpret_cast<const float*>(act + 0x750U));
      wr_u32(act, 0x1de8U, static_cast<uint32_t>(fl));
      wr_u32(act, 0x1decU, static_cast<uint32_t>(fl >> 32U));
      CL_Vec3_SetLen(
          reinterpret_cast<float*>(act + 0x234U),
          reinterpret_cast<const float*>(act + 0x234U),
          1.0f);
      wr_u32(act, 0x754U, rd_u32(act, 0x240U));
      std::memcpy(act + 0x224U, act + 0x750U, 16U);
      CL_Cpc_SetMotionClip(act, 0x22aU);
      act[0x1da] = 2U;
      return;
    }
    case 2U:
      if (act[0x716] != 0U) {
        act[0x188] = 1U;
        act[0x1df6] = 1U;
        CL_Cpc_SetMotionClip(act, 0x22cU);
        act[0x1da] = 3U;
      }
      return;
    case 3U:
      if (rd_i16(act, 0x6a8U) == 0x3c) {
        const uint8_t* desc = cl_ptr32_decode<const uint8_t>(rd_u32(act, 0x1dc8U));
        wr_u16(act, 0x1e08U, 0U);
        wr_f32(act, 0x1f8U, 0.0f);
        wr_u32(act, 0x208U, desc ? rd_u32(desc, 0x3cU) : 0U);
        act[0x1da] = 4U;
      }
      return;
    case 4U:
      if (CL_Player_CheckFootGround(act) != 0U) {
        CL_Cpc_SetMotionClipBlend(act, 0x226U, 0x1eU);
        act[0x1df6] = 0U;
        wr_u32(act, 0x754U, rd_u32(act, 0x240U));
        act[0x1da] = 5U;
      } else if (act[0x716] != 0U) {
        CL_Player_ApplyVelThunk(act);
      }
      return;
    case 5U:
      if (act[0x716] == 0U) return;
      CL_Cpc_SetMotionClipBlend(act, 2U, 0x1eU);
      act[0x1da] = 6U;
      // fallthrough
    case 6U:
      if (act[0x716] == 0U) return;
      act[0x1da] = 7U;
      // fallthrough
    case 7U:
      act[0x1df6] = 0U;
      CL_Actor_SetState(act, 0U);
      return;
  }
}

// 0x004681a0 FUN_004681a0 (CL_E004_Sp15_VaultAttack004681a0)
extern "C" void CL_CDECL CL_E004_Sp15_VaultAttack004681a0(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  uint8_t* p0 = reinterpret_cast<uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_Player0Buf, 0x00ad9f28));
  switch (act[0x1da]) {
    case 0U: {
      if (CL_Player_CheckFall(act) != 0U) return;
      act[0x1df6] = 0U;
      CL_Player_ZeroVel(act);
      if (CL_Math_Fabs(rd_f32(act, 0x754U) - rd_f32(p0, 0x754U)) > 32.0f) {
        act[0x1da] = 8U;
        return;
      }
      if (CL_Unk0047e290(act, p0) < 32.0f) {
        act[0x1da] = 3U;
        return;
      }
      const uint8_t* desc = cl_ptr32_decode<const uint8_t>(rd_u32(act, 0x1dc8U));
      wr_u32(act, 0x1dd4U, rd_u32(act, 0x744U));
      wr_u32(act, 0x200U, desc ? rd_u32(desc, 0x10U) : 0U);
      wr_u32(act, 0x210U, desc ? rd_u32(desc, 0x14U) : 0U);
      act[0x18e] = 0U;
      CL_Cpc_SetMotionClipBlend(act, 0x0cU, 0x14U);
      wr_u16(act, 0x1dcU, 0xb4U);
      act[0x1da] = 1U;
      return;
    }
    case 1U: {
      if (CL_Player_CheckFall(act) != 0U) return;
      CL_Player_ApplyVelThunk(act);
      float diff[4]{};
      CL_Vec4_SubProxy(diff, reinterpret_cast<const float*>(act + 0x750U),
                       reinterpret_cast<const float*>(p0 + 0x750U));
      diff[1] = 0.0f;
      const uint8_t* desc = cl_ptr32_decode<const uint8_t>(rd_u32(act, 0x1dc8U));
      CL_Player_LerpYaw(act, CL_Vec3_Atan2XZ(diff), (desc ? rd_f32(desc, 0x08U) : 0.0f) * 1.5f);
      wr_u32(act, 0x744U, rd_u32(act, 0x1dd4U));
      if (CL_Unk0047e290(act, p0) <= 32.0f) {
        act[0x1da] = 3U;
        return;
      }
      if (rd_u16(act, 0x1e02U) <= 10U) {
        const int16_t t = static_cast<int16_t>(rd_i16(act, 0x1dcU) - 1);
        wr_u16(act, 0x1dcU, static_cast<uint16_t>(t));
        if (t > 0) return;
      }
      CL_Cpc_SetMotionClipBlend(act, 0x10U, 0x14U);
      act[0x1da] = 2U;
      return;
    }
    case 2U:
      if (CL_Player_CheckFall(act) == 0U && act[0x716] != 0U) {
        act[0x1da] = 8U;
      }
      return;
    case 3U: {
      act[0x1df6] = 1U;
      CL_Cpc_SetMotionClipBlend(act, 0x218U, 0x14U);
      float diff[4]{};
      CL_Vec4_SubProxy(diff, reinterpret_cast<const float*>(act + 0x750U),
                       reinterpret_cast<const float*>(p0 + 0x750U));
      diff[1] = 0.0f;
      const float dy = e004_wrap_angle(CL_Vec3_Atan2XZ(diff) - rd_f32(act, 0x744U));
      wr_f32(act, 0x1dd8U, dy * 0.05f);
      act[0x1da] = 4U;
      return;
    }
    case 4U: {
      const float yaw = e004_wrap_angle(rd_f32(act, 0x744U) + rd_f32(act, 0x1dd8U));
      wr_f32(act, 0x744U, yaw);
      wr_f32(act, 0x1dd4U, yaw);
      if (act[0x716] == 0U) return;
      CL_Player_ZeroVel(act);
      CL_Cpc_SetMotionClip(act, 0x21aU);
      float tgt[4] = {
        rd_f32(p0, 0x750U) - sinf(yaw) * 32.0f,
        rd_f32(p0, 0x754U),
        rd_f32(p0, 0x758U) - cosf(yaw) * 32.0f,
        1.0f
      };
      float fl_out[4]{};
      CL_Stage_EvalFloor(fl_out, tgt);
      CL_Vec3_SetLen(fl_out, fl_out, 1.0f);
      tgt[1] = fl_out[3];
      const float dur = static_cast<float>(rd_u16(act, 0x6a6U)) * 0.5f - 2.0f;
      CL_Unk0047eb80(act, dur, -28.8f, tgt);
      act[0x1da] = 5U;
      return;
    }
    case 5U:
      CL_Player_ApplyVelThunk(act);
      if (rd_f32(act, 0x1f8U) >= 0.0f) {
        act[0x1da] = 6U;
      }
      return;
    case 6U:
      CL_Player_ApplyVelThunk(act);
      if (CL_Player_CheckFootGround(act) != 0U) {
        constexpr float kPi = 3.1415927f;
        const float yaw = e004_wrap_angle(rd_f32(act, 0x744U) + kPi);
        wr_f32(act, 0x744U, yaw);
        wr_f32(act, 0x1dd4U, yaw);
        wr_u32(act, 0x754U, rd_u32(act, 0x240U));
        CL_Player_ZeroVel(act);
        act[0x1df6] = 0U;
        CL_Cpc_SetMotionClip(act, 0x18U);
        act[0x1da] = 7U;
      }
      return;
    case 7U:
      if (CL_Player_CheckFall(act) != 0U || act[0x716] == 0U) return;
      CL_Cpc_SetMotionClip(act, 0U);
      act[0x1da] = 8U;
      // fallthrough
    case 8U:
      act[0x1df6] = 0U;
      CL_Actor_SetState(act, 0U);
      return;
  }
}

static void dispatch_sp_table_entry(void* actor, const EnemySpDispSpec& spec) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  const uint8_t sub = act[0x1df9];
  if (spec.mode == 1U) {
    if (act[0x1d9] == 0U) {
      act[0x1d9] = 1U;
      act[0x1da] = 0U;
      wr_u16(act, 0x1deU, 0U);
      wr_u16(act, 0x1e0U, 0U);
      return;
    }
    if (act[0x1d9] != 1U) {
      return;
    }
  } else {
    if (act[0x1d9] == 0U) {
      act[0x1d9] = 1U;
      act[0x1da] = 0U;
      if (spec.clear_1db != 0U) {
        act[0x1db] = 0U;
      }
      // 0x00441835..0x00441847 exempts substate 11 from velocity reset.
      if (act[0x1df6] != 1U && !(spec.disp_va == 0x00441800U && sub == 11U)) {
        CL_Player_ZeroVel(act);
      }
      if (sub < spec.count) {
        const uint16_t clip = spec.clips[sub];
        if (spec.mode == 2U) {
          if (clip != 0xffffU) {
            if (spec.blends[sub] == 0U) {
              CL_Cpc_SetMotionClip(act, clip);
            } else {
              CL_Cpc_SetMotionClipBlend(act, clip, spec.blends[sub]);
            }
          }
        } else if (spec.mode == 3U) {
          // 0x00437630 (slot 0x0d), 0x0043aaa0 (B002 final boss), and 0x00442f10 (B005)
          // invoke CL_Cpc_SetMotionClip unconditionally (including clip 0, which initializes
          // the actor's default skeletal pose above the arena floor).
          CL_Cpc_SetMotionClip(act, clip);
        } else if (clip != 0U) {
          if (spec.blend_frames == 0U) {
            CL_Cpc_SetMotionClip(act, clip);
          } else {
            CL_Cpc_SetMotionClipBlend(act, clip, spec.blend_frames);
          }
        }
      }
    } else if (act[0x1d9] != 1U) {
      return;
    }
  }

  // Original sp_disp (e.g. 0x00437080 at 0x004370d9) calls fn_table[sub](act) directly with no fallback.
  // All kEnemySpDispSpecs entries within 0..count-1 have non-zero VAs.
  if (sub < spec.count) {
    const uint32_t va = spec.fn_vas[sub];
    void* fn = resolve_va_fn_ptr(va);
    if (fn == nullptr) {
      fn = CL_IsOriginalNoOpVA(va)
               ? reinterpret_cast<void*>(CL_NoOp_00405ba0)
               : CL_ResolveMiss(va, "enemy_sp_disp", static_cast<uint32_t>(rd_u16(act, 0x0eU)));
    }
    typedef void (CL_CDECL* Fn)(void*);
    reinterpret_cast<Fn>(fn)(act);
  }
}

template <size_t Idx>
static void CL_CDECL cl_sp_disp_fn(void* actor) {
  dispatch_sp_table_entry(actor, kEnemySpDispSpecs[Idx]);
}

// helper: map original 32-bit function VA to host callback pointer (nullptr if unmapped)
static void* resolve_va_fn_ptr(uint32_t va) {
  void* ptr = nullptr;
  switch (va) {
    // Real decompiled E009 & shared state init/tick functions
    case 0x00437950U: ptr = reinterpret_cast<void*>(CL_Boss0_State0_Tick); break;
    case 0x00438c00U: ptr = reinterpret_cast<void*>(CL_Boss0_State4_Init); break;
    case 0x00477b70U: ptr = reinterpret_cast<void*>(CL_Enemy_State0_IdleInit); break;
    case 0x00477b30U: ptr = reinterpret_cast<void*>(CL_Enemy_State0_IdleTick); break;
    case 0x00473fd0U: ptr = reinterpret_cast<void*>(CL_Enemy_State1_TurnWalkInit); break;
    case 0x00473da0U: ptr = reinterpret_cast<void*>(CL_Enemy_State1_TurnTick); break;
    case 0x00473d90U: ptr = reinterpret_cast<void*>(CL_Enemy_State3_RunInit); break;
    case 0x0046ac70U: ptr = reinterpret_cast<void*>(CL_E009_State2_WalkTick); break;
    case 0x0046b040U: ptr = reinterpret_cast<void*>(CL_E009_State3_RunTick); break;
    case 0x004784a0U: ptr = reinterpret_cast<void*>(CL_Enemy_State4_JumpInit); break;
    case 0x00478370U: ptr = reinterpret_cast<void*>(CL_Enemy_State4_JumpTick); break;
    case 0x004784c0U: ptr = reinterpret_cast<void*>(CL_Enemy_State5_LandInit); break;
    case 0x004784f0U: ptr = reinterpret_cast<void*>(CL_Enemy_State5_LandTick); break;
    case 0x00478520U: ptr = reinterpret_cast<void*>(CL_Enemy_State7_Init); break;
    case 0x00478580U: ptr = reinterpret_cast<void*>(CL_Enemy_State8_Init); break;
    case 0x00478530U: ptr = reinterpret_cast<void*>(CL_Enemy_State8_Tick); break;
    case 0x00478640U: ptr = reinterpret_cast<void*>(CL_Enemy_State9_FallInit); break;
    case 0x004785f0U: ptr = reinterpret_cast<void*>(CL_Enemy_State9_FallTick); break;
    case 0x0047d480U: ptr = reinterpret_cast<void*>(CL_Enemy_State10_DownInit); break;
    case 0x004600c0U: ptr = reinterpret_cast<void*>(CL_Enemy_State10_DownTick); break;
    case 0x004787b0U: ptr = reinterpret_cast<void*>(CL_Enemy_State11_DownInit); break;
    case 0x004786d0U: ptr = reinterpret_cast<void*>(CL_Enemy_State11_DownTick); break;
    case 0x0046b2f0U: ptr = reinterpret_cast<void*>(CL_E009_State12_WaitInit); break;
    case 0x0046b280U: ptr = reinterpret_cast<void*>(CL_E009_State12_WaitTick); break;
    case 0x0047d900U: ptr = reinterpret_cast<void*>(CL_Enemy_State16_SpInit); break;
    case 0x00478810U: ptr = reinterpret_cast<void*>(CL_Enemy_State16_SpTick); break;
    case 0x00479720U: ptr = reinterpret_cast<void*>(CL_Enemy_State17_HitInit); break;
    case 0x004796a0U: ptr = reinterpret_cast<void*>(CL_Enemy_State17_HitTick); break;
    case 0x0046aa60U: ptr = reinterpret_cast<void*>(CL_E009_State16_SpDispatch); break;
    case 0x00477900U: ptr = reinterpret_cast<void*>(CL_Enemy_SpWaitAnimEnd); break;
    case 0x0047dad0U: ptr = reinterpret_cast<void*>(CL_Enemy_SpReturnIdle); break;
    case 0x004699a0U: ptr = reinterpret_cast<void*>(CL_E009_Sp5_GrabSlam); break;
    case 0x0046a440U: ptr = reinterpret_cast<void*>(CL_E009_Sp6_LeapAttack); break;
    case 0x0046a580U: ptr = reinterpret_cast<void*>(CL_E009_Sp7_AimedLeapAttack); break;
    case 0x0046a8b0U: ptr = reinterpret_cast<void*>(CL_E009_Sp8_Backhop); break;
    case 0x004797f0U: ptr = reinterpret_cast<void*>(CL_Enemy_Hit0_Init); break;
    case 0x004797c0U: ptr = reinterpret_cast<void*>(CL_Enemy_Hit0_Tick); break;
    case 0x00479850U: ptr = reinterpret_cast<void*>(CL_Enemy_Hit1_Init); break;
    case 0x00479810U: ptr = reinterpret_cast<void*>(CL_Enemy_Hit1_Tick); break;
    case 0x00479a30U: ptr = reinterpret_cast<void*>(CL_Enemy_Hit2_Init); break;
    case 0x00479940U: ptr = reinterpret_cast<void*>(CL_Enemy_Hit2_Tick); break;
    case 0x00479d80U: ptr = reinterpret_cast<void*>(CL_Enemy_Hit3_Init); break;
    case 0x00479a80U: ptr = reinterpret_cast<void*>(CL_Enemy_Hit3_Tick); break;
    case 0x0047a090U: ptr = reinterpret_cast<void*>(CL_Enemy_Hit4_Init); break;
    case 0x00479dc0U: ptr = reinterpret_cast<void*>(CL_Enemy_Hit4_Tick); break;
    case 0x0047a390U: ptr = reinterpret_cast<void*>(CL_Enemy_Hit5_Init); break;
    case 0x0047a110U: ptr = reinterpret_cast<void*>(CL_Enemy_Hit5_Tick); break;
    case 0x0047a450U: ptr = reinterpret_cast<void*>(CL_Enemy_Hit6_Init); break;
    case 0x0047a3c0U: ptr = reinterpret_cast<void*>(CL_Enemy_Hit6_Tick); break;
    case 0x0047a5b0U: ptr = reinterpret_cast<void*>(CL_Enemy_Hit7_Init); break;
    case 0x0047a4d0U: ptr = reinterpret_cast<void*>(CL_Enemy_Hit7_Tick); break;
    case 0x0047a6c0U: ptr = reinterpret_cast<void*>(CL_Enemy_Hit8_Init); break;
    case 0x0047a650U: ptr = reinterpret_cast<void*>(CL_Enemy_Hit8_Tick); break;
    case 0x0047a760U: ptr = reinterpret_cast<void*>(CL_Enemy_Hit9_Init); break;
    case 0x0047a6f0U: ptr = reinterpret_cast<void*>(CL_Enemy_Hit9_Tick); break;
    case 0x00405ba0U: ptr = reinterpret_cast<void*>(CL_NoOp_00405ba0); break;

    // Real decompiled shared & Prologue species (E007/E044, E014, E047) handlers (Bug #24)
    case 0x00477da0U: ptr = reinterpret_cast<void*>(CL_Enemy_State1_TurnInit_B); break;
    case 0x00477c60U: ptr = reinterpret_cast<void*>(CL_Enemy_State1_TurnTick_B); break;
    case 0x004780a0U: ptr = reinterpret_cast<void*>(CL_Enemy_State2_WalkInit); break;
    case 0x00477de0U: ptr = reinterpret_cast<void*>(CL_Enemy_State2_WalkTick); break;
    case 0x00478330U: ptr = reinterpret_cast<void*>(CL_Enemy_State3_RunInit_B); break;
    case 0x00478200U: ptr = reinterpret_cast<void*>(CL_Enemy_State3_RunTick); break;
    case 0x004697b0U: ptr = reinterpret_cast<void*>(CL_E007_State3_RunInit); break;
    case 0x00469620U: ptr = reinterpret_cast<void*>(CL_E007_State3_RunTick); break;
    case 0x00469810U: ptr = reinterpret_cast<void*>(CL_E007_State1_TurnTick); break;
    case 0x00469470U: ptr = reinterpret_cast<void*>(CL_E007_State16_SpDispatch); break;
    case 0x00468fd0U: ptr = reinterpret_cast<void*>(CL_E007_Sp6_Attack); break;
    case 0x00469010U: ptr = reinterpret_cast<void*>(CL_E007_Sp8_SlamAttack); break;
    case 0x00469080U: ptr = reinterpret_cast<void*>(CL_E007_Sp10_ChargeAttack); break;
    case 0x00472ac0U: ptr = reinterpret_cast<void*>(CL_E007_Hit7_Init); break;
    case 0x004694f0U: ptr = reinterpret_cast<void*>(CL_E007_Hit7_DeathTick); break;
    case 0x0046dd30U: ptr = reinterpret_cast<void*>(CL_E014_IdleInit); break;
    case 0x0046dda0U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_0046dda0); break;
    case 0x0046f150U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_0046f150); break;
    case 0x0046dad0U: ptr = reinterpret_cast<void*>(CL_E014_FloatMoveTick); break;
    case 0x0046df00U: ptr = reinterpret_cast<void*>(CL_E014_State16_SpDispatch); break;
    case 0x0046df80U: ptr = reinterpret_cast<void*>(CL_E014_Hit_Init); break;
    case 0x00472d90U: ptr = reinterpret_cast<void*>(CL_E014_Hit_Tick); break;
    case 0x0046b340U: ptr = reinterpret_cast<void*>(CL_Enemy_Sp0_StandUp); break;
    case 0x0046b390U: ptr = reinterpret_cast<void*>(CL_E014_Sp2_Hover); break;
    case 0x0046b400U: ptr = reinterpret_cast<void*>(CL_E014_Sp6_Attack); break;
    case 0x0046f6a0U: ptr = reinterpret_cast<void*>(CL_E047_IdleInit); break;
    case 0x0046f660U: ptr = reinterpret_cast<void*>(CL_E047_IdleTick); break;
    case 0x0046f5f0U: ptr = reinterpret_cast<void*>(CL_E047_State16_SpDispatch); break;
    case 0x0046f5a0U: ptr = reinterpret_cast<void*>(CL_E047_Sp6_Spawn); break;
    case 0x0046f850U: ptr = reinterpret_cast<void*>(CL_E047_HitDeathInit); break;
    case 0x0046f8d0U: ptr = reinterpret_cast<void*>(CL_E047_HitStaggerInit); break;
    case 0x0046f6d0U: ptr = reinterpret_cast<void*>(CL_E047_HitStaggerTick); break;
    case 0x0046f8a0U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_0046f8a0); break;
    case 0x0046f900U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_0046f900); break;
    case 0x0046f710U: ptr = reinterpret_cast<void*>(CL_E047_HitDeathTick); break;

    // Decompiled special-attack handlers in cl_gameplay_w2/w3
    case 0x0046cff0U: ptr = reinterpret_cast<void*>(CL_Enemy_Sp5_GrabSlamThunk0046cff0); break;
    case 0x0046ba10U: ptr = reinterpret_cast<void*>(CL_Enemy_FireballVolleyState0046ba10); break;
    case 0x0046bbd0U: ptr = reinterpret_cast<void*>(CL_Enemy_JumpLandStateTick); break;
    case 0x0046bc80U: ptr = reinterpret_cast<void*>(CL_Enemy_SpinJumpAttackTick); break;
    case 0x0046be10U: ptr = reinterpret_cast<void*>(CL_Enemy_HopAttackTick); break;
    case 0x00467620U: ptr = reinterpret_cast<void*>(CL_Enemy_DropInAndLandTick); break;
    case 0x00467740U: ptr = reinterpret_cast<void*>(CL_Unk00467740); break;

    // All 143 already-decompiled actor/boss/sp_disp handlers across decomp/src
    case 0x00436980U: ptr = reinterpret_cast<void*>(CL_Enemy_TickDebrisDeath00436980); break;
    case 0x00436d80U: ptr = reinterpret_cast<void*>(CL_Unk00436d80); break;
    case 0x00436dd0U: ptr = reinterpret_cast<void*>(CL_Unk00436dd0); break;
    case 0x004370f0U: ptr = reinterpret_cast<void*>(CL_Enemy_FadeOutTriggerFxAndFree); break;
    case 0x004371a0U: ptr = reinterpret_cast<void*>(CL_Boss_HitReactClipAndSe); break;
    case 0x004371f0U: ptr = reinterpret_cast<void*>(CL_Boss_TickSpinningBlade004371f0); break;
    case 0x00437fd0U: ptr = reinterpret_cast<void*>(CL_Enemy_TickMeteorTarget00437fd0); break;
    case 0x00438450U: ptr = reinterpret_cast<void*>(CL_Boss_AttackSubState00438450); break;
    case 0x00440a90U: ptr = reinterpret_cast<void*>(CL_Enemy_TickBossRoarFan00440a90); break;
    case 0x00440ba0U: ptr = reinterpret_cast<void*>(CL_Enemy_TickBossRoarWave00440ba0); break;
    case 0x00440cd0U: ptr = reinterpret_cast<void*>(CL_Boss_StompShakeShockwaveTick); break;
    case 0x00440dc0U: ptr = reinterpret_cast<void*>(CL_Enemy_TickSlamShockwave00440dc0); break;
    case 0x00441880U: ptr = reinterpret_cast<void*>(CL_Unk00441880); break;
    case 0x00441a90U: ptr = reinterpret_cast<void*>(CL_Unk00441a90); break;
    case 0x00441ec0U: ptr = reinterpret_cast<void*>(CL_Unk00441ec0); break;
    case 0x004445a0U: ptr = reinterpret_cast<void*>(CL_Unk004445a0); break;
    case 0x00446e70U: ptr = reinterpret_cast<void*>(CL_Boss_PlayPhaseClipAndAdvance); break;
    case 0x00446f10U: ptr = reinterpret_cast<void*>(CL_Unk00446f10); break;
    case 0x004475b0U: ptr = reinterpret_cast<void*>(CL_Boss_TickMultiSlamAttack004475b0); break;
    case 0x004488b0U: ptr = reinterpret_cast<void*>(CL_Unk004488b0); break;
    case 0x004489b0U: ptr = reinterpret_cast<void*>(CL_Enemy_TickStunAnim); break;
    case 0x00448c50U: ptr = reinterpret_cast<void*>(CL_Unk00448c50); break;
    case 0x00448cb0U: ptr = reinterpret_cast<void*>(CL_Boss_TickFootstepMove00448cb0); break;
    case 0x00448d60U: ptr = reinterpret_cast<void*>(CL_Enemy_MoveInitOrIdle); break;
    case 0x00449360U: ptr = reinterpret_cast<void*>(CL_Enemy_TickSpinDebrisSlam00449360); break;
    case 0x004494c0U: ptr = reinterpret_cast<void*>(CL_Unk004494c0); break;
    case 0x00449f80U: ptr = reinterpret_cast<void*>(CL_Unk00449f80); break;
    case 0x0044a590U: ptr = reinterpret_cast<void*>(CL_Boss_TickGroundPound0044a590); break;
    case 0x0044a6d0U: ptr = reinterpret_cast<void*>(CL_Boss_TriggerChildAndSeTick); break;
    case 0x0044a780U: ptr = reinterpret_cast<void*>(CL_Boss_TickSlamRecover0044a780); break;
    case 0x0044a8a0U: ptr = reinterpret_cast<void*>(CL_Boss_SlashTrailAndShockwaveTick); break;
    case 0x0044a9e0U: ptr = reinterpret_cast<void*>(CL_Enemy_BossBeamComboA0044a9e0); break;
    case 0x0044ac10U: ptr = reinterpret_cast<void*>(CL_Enemy_BossBeamComboB0044ac10); break;
    case 0x0044af00U: ptr = reinterpret_cast<void*>(CL_Boss_DoubleSlamAndTurnTick); break;
    case 0x0044b300U: ptr = reinterpret_cast<void*>(CL_Enemy_TickSpawnWavePreset0044b300); break;
    case 0x0044b370U: ptr = reinterpret_cast<void*>(CL_Boss_TickSummonPartner0044b370); break;
    case 0x0044bd20U: ptr = reinterpret_cast<void*>(CL_Enemy_MoveInitSwitch); break;
    case 0x0044bde0U: ptr = reinterpret_cast<void*>(CL_Boss_ChargeAttackTick); break;
    case 0x0044bff0U: ptr = reinterpret_cast<void*>(CL_Unk0044bff0); break;
    case 0x0044c290U: ptr = reinterpret_cast<void*>(CL_Unk0044c290); break;
    case 0x0044c720U: ptr = reinterpret_cast<void*>(CL_Unk0044c720); break;
    case 0x0044d0b0U: ptr = reinterpret_cast<void*>(CL_Unk0044d0b0); break;
    case 0x0044d2f0U: ptr = reinterpret_cast<void*>(CL_Enemy_TickDieAndExplode0044d2f0); break;
    case 0x0044d330U: ptr = reinterpret_cast<void*>(CL_Unk0044d330); break;
    case 0x00436af0U: ptr = reinterpret_cast<void*>(&CL_Enemy_TickFootworkAttach00436af0); break;
    case 0x0044e2c0U: ptr = reinterpret_cast<void*>(CL_GameMode_DummyIdle); break;
    case 0x0044f2a0U: ptr = reinterpret_cast<void*>(&CL_Enemy_VA_0044f2a0); break;
    case 0x0044f5b0U: ptr = reinterpret_cast<void*>(CL_Unk0044f5b0); break;
    case 0x0044f670U: ptr = reinterpret_cast<void*>(CL_Player_AttackCooldownUpdate); break;
    case 0x0044fa70U: ptr = reinterpret_cast<void*>(CL_Player_SubstateSummon); break;
    case 0x00451010U: ptr = reinterpret_cast<void*>(CL_Player_SubstateForce); break;
    case 0x00451290U: ptr = reinterpret_cast<void*>(CL_Player_SubstateRecall); break;
    case 0x00468930U: ptr = reinterpret_cast<void*>(CL_Enemy_StartDirectionalHit00468930); break;
    case 0x00468b90U: ptr = reinterpret_cast<void*>(CL_Enemy_DispatchState00468b90); break;
    case 0x00469ed0U: ptr = reinterpret_cast<void*>(CL_Enemy_RollChargeAttackTick); break;
    case 0x0046a160U: ptr = reinterpret_cast<void*>(CL_Enemy_TurnInitOrTick); break;
    case 0x0046a1d0U: ptr = reinterpret_cast<void*>(CL_Enemy_MoveInitSpeedTable); break;
    case 0x0046a220U: ptr = reinterpret_cast<void*>(CL_Enemy_DispatchState0046a220); break;
    case 0x0046a2a0U: ptr = reinterpret_cast<void*>(CL_Unk0046a2a0); break;
    case 0x0046a330U: ptr = reinterpret_cast<void*>(CL_Unk0046a330); break;
    case 0x0046a3a0U: ptr = reinterpret_cast<void*>(CL_Unk0046a3a0); break;
    case 0x0046a400U: ptr = reinterpret_cast<void*>(CL_Unk0046a400); break;
    case 0x0046c550U: ptr = reinterpret_cast<void*>(CL_Enemy_StrafeAdvanceTick0046c550); break;
    case 0x0046cb10U: ptr = reinterpret_cast<void*>(CL_Enemy_StrafeMoveInit); break;
    case 0x0046ce80U: ptr = reinterpret_cast<void*>(CL_Unk0046ce80); break;
    case 0x0046ceb0U: ptr = reinterpret_cast<void*>(CL_Unk0046ceb0); break;
    case 0x0046cee0U: ptr = reinterpret_cast<void*>(CL_Enemy_ResetIdleDesc0046cee0); break;
    case 0x0046da10U: ptr = reinterpret_cast<void*>(CL_Unk0046da10); break;
    case 0x0046da90U: ptr = reinterpret_cast<void*>(CL_Unk0046da90); break;
    case 0x0046e270U: ptr = reinterpret_cast<void*>(CL_Unk0046e270); break;
    case 0x0046e2c0U: ptr = reinterpret_cast<void*>(CL_Enemy_SpawnScatterHopTick); break;
    case 0x0046eb10U: ptr = reinterpret_cast<void*>(CL_Unk0046eb10); break;
    case 0x0046ebd0U: ptr = reinterpret_cast<void*>(CL_Unk0046ebd0); break;
    case 0x0046ec50U: ptr = reinterpret_cast<void*>(CL_Enemy_ChaseMoveTick); break;
    case 0x0046ed20U: ptr = reinterpret_cast<void*>(CL_Enemy_MoveInitNoBlend); break;
    case 0x0046ee20U: ptr = reinterpret_cast<void*>(CL_Unk0046ee20); break;
    case 0x0046eea0U: ptr = reinterpret_cast<void*>(CL_Unk0046eea0); break;
    case 0x0046efe0U: ptr = reinterpret_cast<void*>(CL_Unk0046efe0); break;
    case 0x0046f020U: ptr = reinterpret_cast<void*>(CL_Unk0046f020); break;
    case 0x0046f070U: ptr = reinterpret_cast<void*>(CL_Unk0046f070); break;
    case 0x0046f0d0U: ptr = reinterpret_cast<void*>(CL_Unk0046f0d0); break;
    case 0x0046f170U: ptr = reinterpret_cast<void*>(CL_Enemy_FlyAwayAndDespawnTick); break;
    case 0x0046f4b0U: ptr = reinterpret_cast<void*>(CL_Enemy_DeathFadeAlphaTick); break;
    case 0x0046fca0U: ptr = reinterpret_cast<void*>(CL_Enemy_DispatchState0046fca0); break;
    case 0x0046fd20U: ptr = reinterpret_cast<void*>(CL_Enemy_DeathFadeOnFrameTick); break;
    case 0x0046fdf0U: ptr = reinterpret_cast<void*>(CL_Unk0046fdf0); break;
    case 0x00470390U: ptr = reinterpret_cast<void*>(CL_Enemy_TickStrafeMove00470390); break;
    case 0x004709a0U: ptr = reinterpret_cast<void*>(CL_Unk004709a0); break;
    case 0x00470c80U: ptr = reinterpret_cast<void*>(CL_Enemy_DispatchPatrol4Way00470c80); break;
    case 0x00470d00U: ptr = reinterpret_cast<void*>(CL_Unk00470d00); break;
    case 0x00470d50U: ptr = reinterpret_cast<void*>(CL_Enemy_StrafeMoveTick); break;
    case 0x00470e60U: ptr = reinterpret_cast<void*>(CL_Enemy_StrafeVelInit); break;
    case 0x00470f50U: ptr = reinterpret_cast<void*>(CL_Unk00470f50); break;
    case 0x00470fe0U: ptr = reinterpret_cast<void*>(CL_Unk00470fe0); break;
    case 0x00471260U: ptr = reinterpret_cast<void*>(CL_Enemy_DispatchPatrol00471260); break;
    case 0x004717d0U: ptr = reinterpret_cast<void*>(CL_Unk004717d0); break;
    case 0x00471800U: ptr = reinterpret_cast<void*>(CL_Enemy_WalkYawTrackTick); break;
    case 0x004719f0U: ptr = reinterpret_cast<void*>(CL_Unk004719f0); break;
    case 0x004720b0U: ptr = reinterpret_cast<void*>(CL_Enemy_DispatchState004720b0); break;
    case 0x00472200U: ptr = reinterpret_cast<void*>(CL_Enemy_IdleInitClipTable); break;
    case 0x004722c0U: ptr = reinterpret_cast<void*>(CL_Unk004722c0); break;
    case 0x00472540U: ptr = reinterpret_cast<void*>(CL_Enemy_MoveInitVariant2a); break;
    case 0x00472720U: ptr = reinterpret_cast<void*>(CL_Unk00472720); break;
    case 0x00472930U: ptr = reinterpret_cast<void*>(CL_Unk00472930); break;
    case 0x00472980U: ptr = reinterpret_cast<void*>(CL_Enemy_DeathAnimAndFreeTick); break;
    case 0x00472c20U: ptr = reinterpret_cast<void*>(CL_Enemy_AttackCooldownTick); break;
    case 0x00472d30U: ptr = reinterpret_cast<void*>(CL_Enemy_StartAttackCooldown); break;
    case 0x00472dd0U: ptr = reinterpret_cast<void*>(CL_Unk00472dd0); break;
    case 0x00472e50U: ptr = reinterpret_cast<void*>(CL_Unk00472e50); break;
    case 0x00472ee0U: ptr = reinterpret_cast<void*>(CL_Unk00472ee0); break;
    case 0x00472f10U: ptr = reinterpret_cast<void*>(CL_Enemy_LeapAndLandTick); break;
    case 0x00473340U: ptr = reinterpret_cast<void*>(CL_Enemy_MultiBackHopTick); break;
    case 0x00473700U: ptr = reinterpret_cast<void*>(CL_Unk00473700); break;
    case 0x00473750U: ptr = reinterpret_cast<void*>(CL_Enemy_StrafeMoveTick00473750); break;
    case 0x00473ff0U: ptr = reinterpret_cast<void*>(CL_Unk00473ff0); break;
    case 0x00474080U: ptr = reinterpret_cast<void*>(CL_Unk00474080); break;
    case 0x00474130U: ptr = reinterpret_cast<void*>(CL_Enemy_IdleWithRandomClip2); break;
    case 0x00474ad0U: ptr = reinterpret_cast<void*>(CL_Unk00474ad0); break;
    case 0x00474b60U: ptr = reinterpret_cast<void*>(CL_Unk00474b60); break;
    case 0x00474ce0U: ptr = reinterpret_cast<void*>(CL_Enemy_LoopClip210Then204Tick); break;
    case 0x00474d90U: ptr = reinterpret_cast<void*>(CL_Enemy_DashAttackAndDriftTick); break;
    case 0x004752e0U: ptr = reinterpret_cast<void*>(CL_Unk004752e0); break;
    case 0x00475350U: ptr = reinterpret_cast<void*>(CL_Unk00475350); break;
    case 0x00475370U: ptr = reinterpret_cast<void*>(CL_Unk00475370); break;
    case 0x00475400U: ptr = reinterpret_cast<void*>(CL_Unk00475400); break;
    case 0x00475440U: ptr = reinterpret_cast<void*>(CL_Enemy_HighJumpLandTick1); break;
    case 0x004755d0U: ptr = reinterpret_cast<void*>(CL_Unk004755d0); break;
    case 0x00475620U: ptr = reinterpret_cast<void*>(CL_Enemy_TickSidestep00475620); break;
    case 0x00475900U: ptr = reinterpret_cast<void*>(CL_Enemy_TimedIdleOrSpecialTick); break;
    case 0x004759d0U: ptr = reinterpret_cast<void*>(CL_Unk004759d0); break;
    case 0x00476270U: ptr = reinterpret_cast<void*>(CL_Unk00476270); break;
    case 0x00476390U: ptr = reinterpret_cast<void*>(CL_Unk00476390); break;
    case 0x004763f0U: ptr = reinterpret_cast<void*>(CL_Unk004763f0); break;
    case 0x00476630U: ptr = reinterpret_cast<void*>(CL_Enemy_HighJumpLandTick3); break;
    case 0x004769e0U: ptr = reinterpret_cast<void*>(CL_Unk004769e0); break;
    case 0x00476a20U: ptr = reinterpret_cast<void*>(CL_Enemy_TimedIdleOrSpecialTickB4); break;
    case 0x00476b80U: ptr = reinterpret_cast<void*>(CL_Unk00476b80); break;
    case 0x00476d40U: ptr = reinterpret_cast<void*>(CL_Unk00476d40); break;
    case 0x00476fa0U: ptr = reinterpret_cast<void*>(CL_Unk00476fa0); break;
    case 0x00477480U: ptr = reinterpret_cast<void*>(CL_Enemy_Play214HoldThen216Tick); break;
    case 0x00477520U: ptr = reinterpret_cast<void*>(CL_Enemy_TickStrafeTrack00477520); break;
    case 0x004777d0U: ptr = reinterpret_cast<void*>(CL_Unk004777d0); break;
    case 0x00477810U: ptr = reinterpret_cast<void*>(CL_Unk00477810); break;
    case 0x004778a0U: ptr = reinterpret_cast<void*>(CL_Unk004778a0); break;
    case 0x00477c00U: ptr = reinterpret_cast<void*>(CL_Unk00477c00); break;

    // Verbatim lightweight enemy state handlers
    case 0x00468700U: ptr = reinterpret_cast<void*>(CL_E004_State0_IdleInit); break;
    case 0x004677a0U: ptr = reinterpret_cast<void*>(CL_E004_Sp10_LeapLand004677a0); break;
    case 0x00467940U: ptr = reinterpret_cast<void*>(CL_E004_Sp11_DiveSlash00467940); break;
    case 0x00467f40U: ptr = reinterpret_cast<void*>(CL_E004_Sp12_TeleportDrop00467f40); break;
    case 0x004681a0U: ptr = reinterpret_cast<void*>(CL_E004_Sp15_VaultAttack004681a0); break;
    case 0x00478800U: ptr = reinterpret_cast<void*>(CL_Enemy_State12_IdleInitThunk); break;
    case 0x004787f0U: ptr = reinterpret_cast<void*>(CL_Enemy_State12_IdleTickThunk); break;
    case 0x0044b990U: ptr = reinterpret_cast<void*>(CL_Enemy_State1_ZeroVelYawInit); break;
    case 0x00467730U: ptr = reinterpret_cast<void*>(CL_E004_Sp5_GrabThrowThunk); break;
    case 0x0046a1a0U: ptr = reinterpret_cast<void*>(CL_E011_State0_IdleInit); break;
    case 0x00470d40U: ptr = reinterpret_cast<void*>(CL_E021_State1_InitToWalk); break;
    case 0x00472710U: ptr = reinterpret_cast<void*>(CL_E024_State2_WalkTickThunk); break;

    // 27 table-driven sp_disp dispatchers (kEnemySpDispSpecs[0..26])
    case 0x00437080U: ptr = reinterpret_cast<void*>(cl_sp_disp_fn<0>); break;
    case 0x00437630U: ptr = reinterpret_cast<void*>(cl_sp_disp_fn<1>); break;
    case 0x0043a7f0U: ptr = reinterpret_cast<void*>(cl_sp_disp_fn<2>); break;
    case 0x0043aaa0U: ptr = reinterpret_cast<void*>(cl_sp_disp_fn<3>); break;
    case 0x00441800U: ptr = reinterpret_cast<void*>(cl_sp_disp_fn<4>); break;
    case 0x00442f10U: ptr = reinterpret_cast<void*>(cl_sp_disp_fn<5>); break;
    case 0x004445f0U: ptr = reinterpret_cast<void*>(cl_sp_disp_fn<6>); break;
    case 0x00445f40U: ptr = reinterpret_cast<void*>(cl_sp_disp_fn<7>); break;
    case 0x00448830U: ptr = reinterpret_cast<void*>(cl_sp_disp_fn<8>); break;
    case 0x0044b730U: ptr = reinterpret_cast<void*>(cl_sp_disp_fn<9>); break;
    case 0x00468680U: ptr = reinterpret_cast<void*>(cl_sp_disp_fn<10>); break;
    case 0x00468f50U: ptr = reinterpret_cast<void*>(cl_sp_disp_fn<11>); break;
    case 0x0046a0e0U: ptr = reinterpret_cast<void*>(cl_sp_disp_fn<12>); break;
    case 0x0046c4d0U: ptr = reinterpret_cast<void*>(cl_sp_disp_fn<13>); break;
    case 0x0046d000U: ptr = reinterpret_cast<void*>(cl_sp_disp_fn<14>); break;
    case 0x0046ea90U: ptr = reinterpret_cast<void*>(cl_sp_disp_fn<15>); break;
    case 0x0046f430U: ptr = reinterpret_cast<void*>(cl_sp_disp_fn<16>); break;
    case 0x00470310U: ptr = reinterpret_cast<void*>(cl_sp_disp_fn<17>); break;
    case 0x00470920U: ptr = reinterpret_cast<void*>(cl_sp_disp_fn<18>); break;
    case 0x00471750U: ptr = reinterpret_cast<void*>(cl_sp_disp_fn<19>); break;
    case 0x004734f0U: ptr = reinterpret_cast<void*>(cl_sp_disp_fn<20>); break;
    case 0x00474bf0U: ptr = reinterpret_cast<void*>(cl_sp_disp_fn<21>); break;
    case 0x00475240U: ptr = reinterpret_cast<void*>(cl_sp_disp_fn<22>); break;
    case 0x00475710U: ptr = reinterpret_cast<void*>(cl_sp_disp_fn<23>); break;
    case 0x004767f0U: ptr = reinterpret_cast<void*>(cl_sp_disp_fn<24>); break;
    case 0x00476b00U: ptr = reinterpret_cast<void*>(cl_sp_disp_fn<25>); break;
    case 0x00477930U: ptr = reinterpret_cast<void*>(cl_sp_disp_fn<26>); break;

    // A3: 1:1 handlers split from former RC2 shared fallback groups (cl_enemy_sp_extra.cpp)
    case 0x00476c00U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_00476c00); break;
    case 0x00470480U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_00470480); break;
    case 0x00473b50U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_00473b50); break;
    case 0x004741e0U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_004741e0); break;
    case 0x004741c0U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_004741c0); break;
    case 0x0046da00U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_0046da00); break;
    case 0x00468730U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_00468730); break;
    case 0x0046eee0U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_0046eee0); break;
    case 0x0046cc20U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_0046cc20); break;
    case 0x00471a30U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_00471a30); break;
    case 0x0044b7b0U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_0044b7b0); break;
    case 0x0046cfa0U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_0046cfa0); break;
    case 0x0046fa80U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_0046fa80); break;

    // Exact Chapter 2 E014 / enemy thunks + remaining sp attacks
    case 0x0046b3f0U: ptr = reinterpret_cast<void*>(CL_Boss_TickGrabThrowA0045ade0); break;
    case 0x0046bc70U: ptr = reinterpret_cast<void*>(CL_Enemy_JumpLandStateTick); break;
    case 0x0046bfb0U: ptr = reinterpret_cast<void*>(CL_Enemy_HopAttackTick); break;
    case 0x0046b450U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_0046b450); break;
    case 0x0046bfc0U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_0046bfc0); break;

    // 6 direct thunks to existing grab-throw/slam handlers
    case 0x00446f00U: ptr = reinterpret_cast<void*>(CL_Enemy_TickDebrisSlamIntro0045c1b0); break;
    case 0x0044a890U: ptr = reinterpret_cast<void*>(CL_Boss_TickRoarShockwave0045b690); break;
    case 0x0046d170U: ptr = reinterpret_cast<void*>(CL_Boss_TickDoubleQuake0045bc90); break;
    case 0x00474cd0U: ptr = reinterpret_cast<void*>(CL_Boss_TickGroundSlam0045ca90); break;
    case 0x00476380U: ptr = reinterpret_cast<void*>(CL_Boss_TickGrabThrowC0045c730); break;
    case 0x00476af0U: ptr = reinterpret_cast<void*>(CL_Enemy_Sp5_GrabThunk00476af0); break;

    // G1 regular enemy handlers (cl_enemy_sp_extra.cpp)
    case 0x00468c10U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_00468c10); break;
    case 0x004699b0U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_004699b0); break;
    case 0x0046c180U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_0046c180); break;
    case 0x0046e430U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_0046e430); break;
    case 0x0046f550U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_0046f550); break;
    case 0x00470570U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_00470570); break;
    case 0x004706f0U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_004706f0); break;
    case 0x004707d0U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_004707d0); break;
    case 0x004712e0U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_004712e0); break;
    case 0x00472330U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_00472330); break;
    case 0x00472350U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_00472350); break;
    case 0x00472770U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_00472770); break;
    case 0x004728e0U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_004728e0); break;
    case 0x00472b10U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_00472b10); break;
    case 0x00474200U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_00474200); break;
    case 0x00474560U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_00474560); break;
    case 0x00474580U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_00474580); break;
    case 0x00474900U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_00474900); break;
    case 0x00474920U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_00474920); break;
    case 0x00475020U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_00475020); break;
    case 0x00475a30U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_00475a30); break;
    case 0x00475e00U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_00475e00); break;
    case 0x00476430U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_00476430); break;
    case 0x00476da0U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_00476da0); break;
    case 0x00477000U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_00477000); break;
    // A2: previously never-decompiled enemy VAs (cl_enemy_sp_extra.cpp / cl_enemy_ai.cpp)
    case 0x00436e60U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_00436e60); break;
    case 0x0046fe30U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_0046fe30); break;
    case 0x00470000U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_00470000); break;
    case 0x004700f0U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_004700f0); break;
    case 0x00473050U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_00473050); break;
    case 0x004779b0U: ptr = reinterpret_cast<void*>(CL_Enemy_TickMain); break;
    // A2: 18 exposed VA-MISS enemy & slot-0x60 handlers
    case 0x004360f0U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_004360f0); break;
    case 0x004361b0U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_004361b0); break;
    case 0x00436210U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_00436210); break;
    case 0x00436a10U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_00436a10); break;
    case 0x00437740U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_00437740); break;
    case 0x00439c00U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_00439c00); break;
    case 0x0044d1f0U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_0044d1f0); break;
    case 0x0044d250U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_0044d250); break;
    case 0x0044f5e0U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_0044f5e0); break;
    case 0x00450dd0U: ptr = reinterpret_cast<void*>(CL_Player_SubstateAssist); break;
    case 0x00450df0U: ptr = reinterpret_cast<void*>(CL_Player_VA_00450df0); break;
    case 0x004513c0U: ptr = reinterpret_cast<void*>(CL_Player_VA_004513c0); break;
    case 0x00451460U: ptr = reinterpret_cast<void*>(CL_Player_VA_00451460); break;
    case 0x00451b40U: ptr = reinterpret_cast<void*>(CL_Player_VA_00451b40); break;
    case 0x00451f20U: ptr = reinterpret_cast<void*>(CL_Player_VA_00451f20); break;
    case 0x00473570U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_00473570); break;
    case 0x00475790U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_00475790); break;
    case 0x00476870U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_00476870); break;

    // G2 Boss B000..B006 + E013 handlers (cl_boss_handlers_a.cpp)
    case 0x00437960U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_00437960); break;
    case 0x00437c00U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_00437c00); break;
    case 0x00438160U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_00438160); break;
    case 0x004385c0U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_004385c0); break;
    case 0x00438830U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_00438830); break;
    case 0x00438d20U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_00438d20); break;
    case 0x00439480U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_00439480); break;
    case 0x00439600U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_00439600); break;
    case 0x004398c0U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_004398c0); break;
    case 0x004399e0U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_004399e0); break;
    case 0x00439bd0U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_00439bd0); break;
    case 0x0043a850U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_0043a850); break;
    case 0x0043a8e0U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_0043a8e0); break;
    case 0x0043a900U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_0043a900); break;
    case 0x0043a9b0U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_0043a9b0); break;
    case 0x0043ab10U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_0043ab10); break;
    case 0x0043ab50U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_0043ab50); break;
    case 0x0043b510U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_0043b510); break;
    case 0x0043b630U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_0043b630); break;
    case 0x0043b830U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_0043b830); break;
    case 0x00440600U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_00440600); break;
    case 0x00440840U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_00440840); break;
    case 0x00440e60U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_00440e60); break;
    case 0x004410e0U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_004410e0); break;
    case 0x004415a0U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_004415a0); break;
    case 0x004418c0U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_004418c0); break;
    case 0x00441b10U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_00441b10); break;
    case 0x004420a0U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_004420a0); break;
    case 0x00442bf0U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_00442bf0); break;
    case 0x00442c80U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_00442c80); break;
    case 0x00442ef0U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_00442ef0); break;
    case 0x00444080U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_00444080); break;
    case 0x004440b0U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_004440b0); break;
    case 0x004441d0U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_004441d0); break;
    case 0x00444340U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_00444340); break;
    case 0x004444b0U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_004444b0); break;

    // G3 Boss B007/B008/B014 handlers (cl_boss_handlers_b.cpp)
    case 0x004446f0U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_004446f0); break;
    case 0x00444b20U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_00444b20); break;
    case 0x00444b90U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_00444b90); break;
    case 0x00444ed0U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_00444ed0); break;
    case 0x00444ef0U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_00444ef0); break;
    case 0x004452a0U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_004452a0); break;
    case 0x00445620U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_00445620); break;
    case 0x00445640U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_00445640); break;
    case 0x00445b70U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_00445b70); break;
    case 0x00445dd0U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_00445dd0); break;
    case 0x00445fa0U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_00445fa0); break;
    case 0x00446240U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_00446240); break;
    case 0x00436950U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_00436950); break;
    case 0x00436c40U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_00436c40); break;
    case 0x00437790U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_00437790); break;
    case 0x00439e00U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_00439e00); break;
    case 0x0043ac60U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_0043ac60); break;
    case 0x00440300U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_00440300); break;
    case 0x00441f00U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_00441f00); break;
    case 0x00443080U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_00443080); break;
    case 0x00444640U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_00444640); break;
    case 0x00446510U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_00446510); break;
    case 0x00449580U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_00449580); break;
    case 0x0044c2e0U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_0044c2e0); break;
    case 0x0044d1a0U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_0044d1a0); break;
    case 0x0044d350U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_0044d350); break;
    case 0x0044d7d0U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_0044d7d0); break;
    case 0x0044f590U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_0044f590); break;
    case 0x0046f560U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_0046f560); break;
    case 0x00472110U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_00472110); break;
    case 0x004753a0U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_004753a0); break;
    case 0x004469e0U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_004469e0); break;
    case 0x00446b70U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_00446b70); break;
    case 0x00446c20U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_00446c20); break;
    case 0x00446f80U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_00446f80); break;
    case 0x00447140U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_00447140); break;
    case 0x004472d0U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_004472d0); break;
    case 0x004479c0U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_004479c0); break;
    case 0x00447cf0U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_00447cf0); break;
    case 0x00448220U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_00448220); break;
    case 0x00448450U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_00448450); break;
    case 0x00448620U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_00448620); break;
    case 0x00448630U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_00448630); break;
    case 0x00448970U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_00448970); break;
    case 0x00448a50U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_00448a50); break;
    case 0x00448e10U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_00448e10); break;
    case 0x00449330U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_00449330); break;

    // G4 Boss B009/B010/B012 + E046 handlers (cl_boss_handlers_c.cpp)
    case 0x00449fd0U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_00449fd0); break;
    case 0x0044a1f0U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_0044a1f0); break;
    case 0x0044adc0U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_0044adc0); break;
    case 0x0044b050U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_0044b050); break;
    case 0x0044b190U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_0044b190); break;
    case 0x0044b500U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_0044b500); break;
    case 0x0044b9b0U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_0044b9b0); break;
    case 0x0044c020U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_0044c020); break;
    case 0x0044d080U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_0044d080); break;
    case 0x0044d090U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_0044d090); break;
    case 0x0044d130U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_0044d130); break;
    case 0x0044d470U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_0044d470); break;
    case 0x0044d550U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_0044d550); break;
    case 0x0044d770U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_0044d770); break;
    case 0x0044f4d0U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_0044f4d0); break;
    case 0x0044f510U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_0044f510); break;
    case 0x0044f520U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_0044f520); break;
    case 0x0044f540U: ptr = reinterpret_cast<void*>(CL_Enemy_VA_0044f540); break;

    default:
      break;
  }
  return ptr;
}

// helper: map original 32-bit function VA to portable host callback pointer.
// Unconditional dispatch tables (init/tick/hit1/hit2/sp/sp_disp: 0x00477a9d, 0x0047d91e,
// 0x0047881b, 0x0047970d) keep no-op for original 0 slots; NULL-checked callbacks
// (desc+0x54 dmg_cb: 0x00478e4a test eax,eax; je) pass allow_null=true and receive 0U.
static uint32_t resolve_va_fn(uint32_t va, const char* table, uint32_t ctx, bool allow_null) {
  if (va == 0U) {
    return allow_null ? 0U : cl_ptr32_encode(reinterpret_cast<const void*>(CL_NoOp_00405ba0));
  }
  if (CL_IsOriginalNoOpVA(va)) {
    return cl_ptr32_encode(reinterpret_cast<const void*>(CL_NoOp_00405ba0));
  }
  void* ptr = resolve_va_fn_ptr(va);
  if (ptr == nullptr) {
    ptr = CL_ResolveMiss(va, table, ctx);
  }
  return cl_ptr32_encode(ptr);
}

// 0x005d214e / 0x005d2150: actor sound-bank idle timer tables (stride 10 bytes, 50 entries)
constexpr uint16_t kSoundIdleTimerMin_005d214e[50] = {
  0, 0, 0, 0, 0, 0, 0, 0, 0, 60, 180, 180, 180, 180, 10, 100, 180, 180, 240, 0,
  0, 0, 0, 0, 0, 180, 180, 60, 60, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};
constexpr uint16_t kSoundIdleTimerMax_005d2150[50] = {
  0, 0, 0, 0, 0, 0, 0, 0, 0, 120, 180, 180, 180, 180, 180, 200, 180, 180, 240, 0,
  0, 0, 0, 0, 0, 180, 180, 300, 780, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};

}  // namespace

extern "C" uint32_t CL_CDECL CL_Enemy_CountUnresolvedHandlers(uint16_t slot) {
  ensure_enemy_tables_init();
  const size_t all_cnt = sizeof(kAllActorDescs) / sizeof(kAllActorDescs[0]);
  for (size_t i = 0; i < all_cnt; ++i) {
    if (kAllActorDescs[i].slot != slot) continue;
    uint32_t missing = 0U;
    auto check_va = [&](uint32_t va) {
      if (va != 0U && resolve_va_fn_ptr(va) == nullptr) ++missing;
    };
    const uint32_t sp_disp = kAllActorDescs[i].dw[26];
    check_va(kAllActorDescs[i].dw[20]);
    check_va(kAllActorDescs[i].dw[21]);
    check_va(sp_disp);
    for (size_t j = 0; j < 18U; ++j) {
      check_va(kAllActorDescs[i].init[j]);
      check_va(kAllActorDescs[i].tick[j]);
    }
    for (size_t j = 0; j < 10U; ++j) {
      check_va(kAllActorDescs[i].hit1[j]);
      check_va(kAllActorDescs[i].hit2[j]);
    }
    if (sp_disp != 0U) {
      const size_t sp_cnt = sizeof(kEnemySpDispSpecs) / sizeof(kEnemySpDispSpecs[0]);
      for (size_t s = 0; s < sp_cnt; ++s) {
        if (kEnemySpDispSpecs[s].disp_va == sp_disp) {
          for (uint8_t k = 0; k < kEnemySpDispSpecs[s].count && k < 26U; ++k) {
            check_va(kEnemySpDispSpecs[s].fn_vas[k]);
          }
          break;
        }
      }
    }
    return missing;
  }
  return 0xFFFFFFFFU;
}

// ============================================================================
// Shared Enemy State Callees & E009 State Init/Tick Functions
// Decompiled verbatim from ChaosLegion.exe (Ghidra + x86 disassembly)
// ============================================================================

// 0x004fad00 FUN_004fad00 (CL_Rand16_B)
// Disassembly: 0x004fad00..0x004fad20 (seed at 0x00ad9f24, LCG * 0x10dcd + 1)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Rand16_B(void) {
  uint32_t& seed = CL_GLOBAL_VAR(uint32_t, g_SoundPrngSeed, 0x00ad9f24);
  seed = seed * 0x10dcdU + 1U;
  return seed >> 16;
}

// 0x00473b20 FUN_00473b20 (CL_Enemy_IsIdleAnimReady)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Enemy_IsIdleAnimReady(const void* actor) {
  const uint8_t* act = static_cast<const uint8_t*>(actor);
  if (rd_i16(act, 0x6a4U) == 0 && rd_i16(act, 0x6a8U) != 0 && rd_i16(act, 0x6a8U) != 0x1d) {
    return 0U;
  }
  return 1U;
}

// 0x004816f0 FUN_004816f0 (CL_Sound_InitIdleSeTimer)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Sound_InitIdleSeTimer(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  const int32_t idx = CL_Sound_ActorSlotToTableIdx(rd_u16(act, 0x1ceU));
  const uint16_t base = (idx >= 0 && idx < 50) ? kSoundIdleTimerMin_005d214e[idx] : 0U;
  const uint16_t r = static_cast<uint16_t>(CL_Rand16_B());
  wr_i16(act, 0x1e3aU, static_cast<int16_t>(base + ((r & 3U) * 0x3cU)));
}

// 0x00481740 FUN_00481740 (CL_Sound_TickIdleSeTimer)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Sound_TickIdleSeTimer(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  const int16_t t = static_cast<int16_t>(rd_i16(act, 0x1e3aU) - 1);
  wr_i16(act, 0x1e3aU, t);
  if (t == 0) {
    const int32_t idx = CL_Sound_ActorSlotToTableIdx(rd_u16(act, 0x1ceU));
    const uint16_t next = (idx >= 0 && idx < 50) ? kSoundIdleTimerMax_005d2150[idx] : 0U;
    wr_u16(act, 0x1e3aU, next);
  }
}

// 0x00477b70 FUN_00477b70 (CL_Enemy_State0_IdleInit)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Enemy_State0_IdleInit(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  CL_Player_ResetComboState(act);
  act[0x1df6] = 0U;
  CL_Player_ZeroVel(act);
  CL_Sound_InitIdleSeTimer(act);
  act[0x1e0f] = 0U;
  if (rd_i16(act, 0x6a4U) != 0) {
    switch (act[0x1df8]) {
      case 1U:
      case 2U:
      case 0x10U:
      case 0x11U:
        CL_Cpc_SetMotionClipBlend(act, 0U, 0x1eU);
        return;
      default:
        CL_Cpc_SetMotionClip(act, 0U);
        break;
    }
  }
}

// 0x00477b30 FUN_00477b30 (CL_Enemy_State0_IdleTick)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Enemy_State0_IdleTick(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  if (CL_Player_CheckFall(act) == 0U) {
    if (CL_Player_CheckRunSteer(act) == 0U && rd_i16(act, 0x6a4U) == 0) {
      CL_Sound_TickIdleSeTimer(act);
    }
  }
}

// 0x00473fd0 FUN_00473fd0 (CL_Enemy_State1_TurnWalkInit)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Enemy_State1_TurnWalkInit(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  act[0x1df6] = 0U;
  CL_Player_ZeroVel(act);
  act[0x1d9] = 0U;
}

// 0x00473da0 FUN_00473da0 (CL_Enemy_State1_TurnTick)
// Disassembly: 0x00473da0..0x00473fc5
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Enemy_State1_TurnTick(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  if (CL_Player_CheckFall(act) != 0U) return;

  const uint8_t sub = act[0x1d9];
  if (sub == 0U) {
    float diff = rd_f32(act, 0x1e60U) - rd_f32(act, 0x744U);
    if (diff > kPi) {
      diff -= kTwoPi;
    } else if (diff < -kPi) {
      diff += kTwoPi;
    }
    const float ad = CL_Math_Fabs(diff);
    if (ad <= 0.02f) {
      act[0x1d9] = 2U;
      const float tyaw = rd_f32(act, 0x1e60U);
      wr_f32(act, 0x744U, tyaw);
      wr_f32(act, 0x1dd4U, tyaw);
      return;
    }
    const uint16_t dir = (diff <= 0.0f) ? 1U : 0U;
    wr_u16(act, 0x1e0U, dir);
    if (ad <= 0.3927f) {
      CL_Cpc_SetMotionClipBlend(act, 0x0cU, 0x14U);
      wr_f32(act, 0x1dd8U, ad * 0.05f);
      wr_i16(act, 0x1deU, 0x14);
      act[0x1d9] = 1U;
      return;
    }
    CL_Cpc_SetMotionClipBlend(act, (dir != 0U) ? 0x1eU : 0x20U, 0x14U);
    if (ad >= 0.785398185f) {
      wr_u32(act, 0x1dd8U, 0x3c20d97cU);  // pi / 320
      wr_i16(act, 0x1deU, 0x50);
      act[0x1d9] = 1U;
      return;
    }
    wr_f32(act, 0x1dd8U, ad * 0.0125f);
    wr_i16(act, 0x1deU, 0x50);
    act[0x1d9] = 1U;
    return;
  }

  if (sub == 1U) {
    float step = rd_f32(act, 0x1dd8U);
    if (rd_u16(act, 0x1e0U) != 0U) step = -step;
    float yaw = rd_f32(act, 0x744U) + step;
    if (yaw > kPi) {
      yaw = (yaw - kPi) - kPi;
    } else if (yaw < -kPi) {
      yaw = (yaw + kPi) + kPi;
    }
    wr_f32(act, 0x744U, yaw);
    wr_f32(act, 0x1dd4U, yaw);
    const int16_t cnt = static_cast<int16_t>(rd_i16(act, 0x1deU) - 1);
    wr_i16(act, 0x1deU, cnt);
    if (cnt <= 0) {
      act[0x1d9] = 0U;
    }
    return;
  }

  if (sub == 2U) {
    CL_Actor_SetState(act, 0U);
  }
}

// 0x00473d90 FUN_00473d90 (CL_Enemy_State3_RunInit)
// Disassembly: 0x00473d90..0x00473d9b
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Enemy_State3_RunInit(void* actor) {
  CL_Sound_InitIdleSeTimer(actor);
}

// 0x0046ac70 FUN_0046ac70 (CL_E009_State2_WalkTick)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_E009_State2_WalkTick(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  const uint8_t sub = act[0x1d9];
  if (sub == 0U) {
    if (CL_Enemy_IsIdleAnimReady(act) == 0U) return;
    CL_Cpc_SetMotionClip(act, 0x0cU);
    act[0x1d9] = static_cast<uint8_t>(act[0x1d9] + 1U);
  }
  if (sub <= 1U) {
    if (act[0x716] == 0U) return;
    act[0x1d9] = static_cast<uint8_t>(act[0x1d9] + 1U);
  }
  if (sub <= 2U) {
    act[0x1df6] = 0U;
    CL_Player_ZeroVel(act);
    const uint8_t* desc = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x1dc8U));
    switch (act[0x1e0e]) {
      case 1U:
        CL_Cpc_SetMotionClip(act, 4U);
        wr_u32(act, 0x200U, rd_u32(desc, 0x18U));
        wr_u32(act, 0x210U, rd_u32(desc, 0x1cU));
        break;
      case 2U:
        CL_Cpc_SetMotionClip(act, 10U);
        wr_u32(act, 0x200U, rd_u32(desc, 0x30U));
        wr_u32(act, 0x210U, rd_u32(desc, 0x34U));
        break;
      case 3U:
        CL_Cpc_SetMotionClip(act, 8U);
        wr_u32(act, 0x200U, rd_u32(desc, 0x28U));
        wr_u32(act, 0x210U, rd_u32(desc, 0x2cU));
        break;
      case 4U:
        CL_Cpc_SetMotionClip(act, 6U);
        wr_f32(act, 0x200U, -rd_f32(desc, 0x28U));
        wr_f32(act, 0x210U, -rd_f32(desc, 0x2cU));
        break;
      default:
        break;
    }
    CL_NoOp_00405ba0();
    act[0x1d9] = static_cast<uint8_t>(act[0x1d9] + 1U);
  }

  if (CL_Player_CheckFall(act) != 0U) return;
  if (rd_i16(act, 0x1e5cU) == -1) {
    if (act[0x716] != 0U) {
      CL_Actor_SetState(act, 0U);
    }
    return;
  }
  if (act[0x1e0e] == 0U) {
    CL_Actor_SetState(act, 3U);
    return;
  }

  float diff = rd_f32(act, 0x1e60U) - rd_f32(act, 0x744U);
  if (diff > kPi) {
    diff -= kTwoPi;
  } else if (diff < -kPi) {
    diff += kTwoPi;
  }
  if (CL_Math_Fabs(diff) > 1.5707964f) {
    CL_Actor_SetState(act, 1U);
    wr_u32(act, 0x1dd4U, rd_u32(act, 0x1e60U));
    wr_u16(act, 0x1dcU, 0x10U);
    wr_f32(act, 0x1dd8U, diff * 0.0625f);
    return;
  }
  if (CL_Math_Fabs(diff) > 0.01f) {
    const float step = (diff >= 0.0f) ? 0.01f : -0.01f;
    float nyaw = rd_f32(act, 0x744U) + step;
    if (nyaw > kPi) nyaw -= kTwoPi;
    else if (nyaw < -kPi) nyaw += kTwoPi;
    wr_f32(act, 0x744U, nyaw);
  } else {
    wr_u32(act, 0x744U, rd_u32(act, 0x1e60U));
  }

  const uint8_t mode = act[0x1e0e];
  if (mode == 2U) {
    float myaw = rd_f32(act, 0x744U) + 1.5707964f;
    if (myaw > kPi) myaw -= kTwoPi;
    else if (myaw < -kPi) myaw += kTwoPi;
    wr_f32(act, 0x1dd4U, myaw);
  } else if (mode == 3U) {
    float myaw = rd_f32(act, 0x744U) - 1.5707964f;
    if (myaw > kPi) myaw -= kTwoPi;
    else if (myaw < -kPi) myaw += kTwoPi;
    wr_f32(act, 0x1dd4U, myaw);
  } else {
    wr_u32(act, 0x1dd4U, rd_u32(act, 0x744U));
  }
  CL_Player_ApplyVelThunk(act);
  wr_u32(act, 0x1dd4U, rd_u32(act, 0x744U));
}

// 0x0046b040 FUN_0046b040 (CL_E009_State3_RunTick)
// Disassembly: 0x0046b040..0x0046b27a
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_E009_State3_RunTick(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  if (CL_Player_CheckFall(act) != 0U) return;

  const uint8_t sub = act[0x1d9];
  if (sub == 0U) {
    if (CL_Enemy_IsIdleAnimReady(act) == 0U) return;
    act[0x1df6] = 0U;
    CL_Player_ZeroVel(act);
    CL_Cpc_SetMotionClip(act, 0x0cU);
    act[0x1d9] = static_cast<uint8_t>(act[0x1d9] + 1U);
  }
  if (sub <= 1U) {
    if (act[0x716] == 0U) return;
    act[0x1d9] = static_cast<uint8_t>(act[0x1d9] + 1U);
    const uint8_t* desc = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x1dc8U));
    wr_u32(act, 0x200U, rd_u32(desc, 0x10U));
    wr_u32(act, 0x210U, rd_u32(desc, 0x14U));
  }
  if (sub <= 2U) {
    CL_Sound_TickIdleSeTimer(act);
    if (rd_i16(act, 0x1e5cU) == -1) {
      act[0x1d9] = static_cast<uint8_t>(act[0x1d9] + 1U);
      CL_Player_ZeroVel(act);
      CL_Cpc_SetMotionClipBlend(act, 0x10U, 0x32U);
      return;
    }
    float diff = rd_f32(act, 0x1e60U) - rd_f32(act, 0x744U);
    if (diff > kPi) {
      diff -= kTwoPi;
    } else if (diff < -kPi) {
      diff += kTwoPi;
    }
    const float raw_diff = diff;
    if (diff <= 0.0f) {
      if (CL_Math_Fabs(diff) > kPi) {
        diff = kTwoPi - CL_Math_Fabs(diff);
      }
    } else {
      if (CL_Math_Fabs(diff) > kPi) {
        diff = -(kTwoPi - CL_Math_Fabs(diff));
      }
    }
    const uint8_t* desc = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x1dc8U));
    if (CL_Math_Fabs(diff) < 1.5707964f) {
      CL_Player_LerpYaw(act, rd_f32(act, 0x1e60U), rd_f32(desc, 0x08U));
      wr_u32(act, 0x744U, rd_u32(act, 0x1dd4U));
    } else {
      CL_Actor_SetState(act, 1U);
      wr_u32(act, 0x1dd4U, rd_u32(act, 0x1e60U));
      const uint8_t n = desc[0];
      wr_f32(act, 0x1dd8U, raw_diff / static_cast<float>(n ? n : 1U));
      wr_u16(act, 0x1dcU, n);
    }
    if (act[0x1e0e] != 0U) {
      CL_Actor_SetState(act, 2U);
      return;
    }
    CL_Player_ApplyVelThunk(act);
    return;
  }

  // sub >= 3: braking/stop motion 0x10
  CL_Player_ApplyVelThunk(act);
  if (act[0x716] != 0U) {
    CL_Actor_SetState(act, 0U);
  }
}

// 0x004784a0 FUN_004784a0 (CL_Enemy_State4_JumpInit)
// Disassembly: 0x004784a0..0x004784b8
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Enemy_State4_JumpInit(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  act[0x1df6] = 0U;
  CL_Cpc_SetMotionClipBlend(act, 0x12U, 10U);
}

// 0x00478370 FUN_00478370 (CL_Enemy_State4_JumpTick)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Enemy_State4_JumpTick(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  switch (act[0x1d9]) {
    case 0U:
      act[0x1df6] = 0U;
      if (CL_Player_CheckFall(act) == 0U && act[0x716] != 0U) {
        CL_Cpc_SetMotionClip(act, 0x14U);
        const uint8_t* desc = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x1dc8U));
        wr_u32(act, 0x1f8U, rd_u32(desc, 0x38U));
        wr_u32(act, 0x208U, rd_u32(desc, 0x3cU));
        act[0x1df6] = 1U;
        act[0x1d9] = 1U;
      }
      break;
    case 1U:
      CL_Player_ApplyVelThunk(act);
      if (rd_f32(act, 0x1f8U) <= 0.0f) {
        act[0x1d9] = 2U;
      }
      break;
    case 2U:
      if (CL_Player_CheckFootGround(act) == 0U) {
        CL_Player_ApplyVelThunk(act);
        return;
      }
      wr_u32(act, 0x754U, rd_u32(act, 0x240U));
      CL_Player_ZeroVel(act);
      CL_Cpc_SetMotionClipBlend(act, 0x18U, 10U);
      act[0x1df6] = 0U;
      CL_Sound_PlayActorCatSe(5U, 1, reinterpret_cast<const float*>(act + 0x750U), act);
      act[0x1d9] = 3U;
      break;
    case 3U:
      if (CL_Player_CheckFall(act) == 0U && act[0x716] != 0U) {
        CL_Actor_SetState(act, 0U);
      }
      break;
    default:
      break;
  }
}

// 0x004784c0 FUN_004784c0 (CL_Enemy_State5_LandInit)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Enemy_State5_LandInit(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  act[0x1df6] = 0U;
  CL_Cpc_SetMotionClip(act, 0x18U);
  CL_Sound_PlayActorCatSe(5U, 1, reinterpret_cast<const float*>(act + 0x750U), act);
}

// 0x004784f0 FUN_004784f0 (CL_Enemy_State5_LandTick)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Enemy_State5_LandTick(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  if (CL_Player_CheckFall(act) == 0U && act[0x716] != 0U) {
    CL_Actor_SetState(act, 0U);
  }
}

// 0x00478520 FUN_00478520 (CL_Enemy_State7_Init)
// Disassembly: 0x00478520..0x0047852b
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Enemy_State7_Init(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  act[0x1df6] = 0U;
}

// 0x00478580 FUN_00478580 (CL_Enemy_State8_Init)
// Disassembly: 0x00478580..0x004785e8
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Enemy_State8_Init(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  act[0x1df6] = 0U;
  CL_Player_ZeroVel(act);
  if (act[0x1df8] == 1U) {
    const float y = rd_f32(act, 0x1dd0U);
    wr_f32(act, 0x1dd4U, y);
    wr_f32(act, 0x744U, y);
  }
  uint32_t mot = 0x20U;
  if (act[0x1e1c] == 1U) mot = 0x1cU;
  else if (act[0x1e1c] == 2U) mot = 0x1eU;
  CL_Cpc_SetMotionClip(act, mot);
  act[0x1e1e] = 0U;
  act[0x1e1d] = 0U;
  act[0x1e1c] = 0U;
}

// 0x00478530 FUN_00478530 (CL_Enemy_State8_Tick)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Enemy_State8_Tick(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  if (CL_Player_CheckFall(act) == 0U && act[0x716] != 0U) {
    const uint8_t* skel = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x2e4U));
    if (skel) {
      wr_u32(act, 0x750U, rd_u32(skel, 0xf0U));
      wr_u32(act, 0x758U, rd_u32(skel, 0xf8U));
    }
    CL_Actor_SetState(act, 0U);
  }
}

// 0x00478640 FUN_00478640 (CL_Enemy_State9_FallInit)
// Disassembly: 0x00478640..0x004786c7
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Enemy_State9_FallInit(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  const uint8_t* desc = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x1dc8U));
  act[0x1df6] = 1U;
  wr_u32(act, 0x740U, 0U);
  wr_u32(act, 0x1f8U, 0U);
  wr_f32(act, 0x1f4U, rd_f32(act, 0x1e4U) * 1.0005f);
  wr_f32(act, 0x1fcU, rd_f32(act, 0x1ecU) * 1.0005f);
  wr_u32(act, 0x208U, rd_u32(desc, 0x3cU));
  wr_u32(act, 0x210U, 0U);
  wr_u32(act, 0x20cU, 0U);
  wr_u32(act, 0x204U, 0U);
  wr_u32(act, 0x200U, 0U);
  CL_Cpc_SetMotionClipBlend(act, 0x16U, 0x1eU);
  act[0x1e1e] = 0U;
  act[0x1e1d] = 0U;
  act[0x1e1c] = 0U;
}

// 0x004785f0 FUN_004785f0 (CL_Enemy_State9_FallTick)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Enemy_State9_FallTick(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  if (CL_Player_CheckFootGround(act) == 0U) {
    CL_Player_StepVel(act);
    return;
  }
  act[0x1d9] = static_cast<uint8_t>(act[0x1d9] + 1U);
  wr_u32(act, 0x754U, rd_u32(act, 0x240U));
  CL_Player_ZeroVel(act);
  CL_Actor_SetState(act, 5U);
}

// 0x0047d480 FUN_0047d480 (CL_Enemy_State10_DownInit)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Enemy_State10_DownInit(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  act[0x1df6] = 3U;
  CL_Player_ZeroVel(act);
  CL_Cpc_SetMotionClip(act, 0x11aU);
  act[0x1e1e] = 0U;
  act[0x1e1d] = 0U;
  act[0x1e1c] = 0U;
}

// 0x004600c0 FUN_004600c0 (CL_Enemy_State10_DownTick)
// Disassembly: 0x004600c0..0x004600d9
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Enemy_State10_DownTick(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  if (act[0x716] != 0U) {
    CL_Actor_SetState(act, 0U);
  }
}

// 0x004787b0 FUN_004787b0 (CL_Enemy_State11_DownInit)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Enemy_State11_DownInit(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  act[0x1df6] = 3U;
  CL_Player_ZeroVel(act);
  CL_Cpc_SetMotionClip(act, 0x11cU);
  act[0x1e1e] = 0U;
  act[0x1e1d] = 0U;
  act[0x1e1c] = 0U;
}

// 0x004786d0 FUN_004786d0 (CL_Enemy_State11_DownTick)
// Disassembly: 0x004786d0..0x004787a4
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Enemy_State11_DownTick(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  const uint8_t sub = act[0x1d9];
  if (sub == 0U) {
    if (rd_u16(act, 0x1e0cU) != 0U) {
      const int16_t t = static_cast<int16_t>(rd_i16(act, 0x1e0aU) - 1);
      wr_i16(act, 0x1e0aU, t);
      if (t <= 0) {
        CL_Actor_SetState(act, 0x0aU);
      }
      return;
    }
    if (act[0x20] == 1U) {
      if (act[0x1d5] == 0U) {
        act[0x1d5] = 1U;
      }
      act[0x1d9] = static_cast<uint8_t>(sub + 1U);
      return;
    }
    if (act[0x1d0] == 2U) {
      act[0x1d9] = 2U;
    }
    return;
  }
  if (sub == 1U) {
    if (act[0x1d5] == 1U) {
      CL_Enemy_FreeAndDrop(act);
    }
    return;
  }
  if (sub == 2U) {
    const uint8_t a = static_cast<uint8_t>(act[0x900] - 8U);
    act[0x900] = a;
    if (a < 1U) {
      act[0x900] = 1U;
      act[0x1e10] = 2U;
      uint8_t& legion_cnt = menu_ref<uint8_t>(0x00ad2e93U);
      --legion_cnt;
      if (legion_cnt == 0U) {
        menu_ref<uint8_t>(0x00ad2e91U) = 0U;
      }
      CL_Enemy_FreeAndDrop(act);
    }
  }
}

// 0x0046b2f0 FUN_0046b2f0 (CL_E009_State12_WaitInit)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_E009_State12_WaitInit(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  CL_Player_ResetComboState(act);
  CL_Player_ZeroVel(act);
  act[0x1df6] = 0U;
  CL_Cpc_SetMotionClip(act, 0x226U);
  wr_u32(act, 0x254U, rd_u32(act, 0x750U));
  wr_u32(act, 0x258U, rd_u32(act, 0x754U));
  wr_u32(act, 0x25cU, rd_u32(act, 0x758U));
  wr_u32(act, 0x260U, rd_u32(act, 0x75cU));
  CL_Sound_InitIdleSeTimer(act);
}

// 0x0046b280 FUN_0046b280 (CL_E009_State12_WaitTick)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_E009_State12_WaitTick(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  wr_u32(act, 0x750U, rd_u32(act, 0x254U));
  wr_u32(act, 0x754U, rd_u32(act, 0x258U));
  wr_u32(act, 0x758U, rd_u32(act, 0x25cU));
  wr_u32(act, 0x75cU, rd_u32(act, 0x260U));
  wr_u32(act, 0x224U, rd_u32(act, 0x254U));
  wr_u32(act, 0x228U, rd_u32(act, 0x258U));
  wr_u32(act, 0x22cU, rd_u32(act, 0x25cU));
  wr_u32(act, 0x230U, rd_u32(act, 0x260U));
  if (menu_ref<uint8_t>(0x00ad6384U) == 0U) {
    if (CL_Player_CheckFall(act) == 0U) {
      CL_Player_CheckRunSteer(act);
    }
  }
}

// 0x0047d900 FUN_0047d900 (CL_Enemy_State16_SpInit)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Enemy_State16_SpInit(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  if (act[0x1df6] != 1U) {
    CL_Player_ZeroVel(act);
  }
  const uint8_t* desc = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x1dc8U));
  const uint32_t sp_cb = desc ? rd_u32(desc, 0x68U) : 0U;
  if (sp_cb != 0U) {
    typedef void (CL_CDECL* Fn)(void*);
    reinterpret_cast<Fn>(cl_ptr32_decode<void>(sp_cb))(act);
  }
}

// 0x00478810 FUN_00478810 (CL_Enemy_State16_SpTick)
// Disassembly: 0x00478810..0x0047881f
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Enemy_State16_SpTick(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  const uint8_t* desc = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x1dc8U));
  const uint32_t sp_cb = desc ? rd_u32(desc, 0x68U) : 0U;
  if (sp_cb != 0U) {
    typedef void (CL_CDECL* Fn)(void*);
    reinterpret_cast<Fn>(cl_ptr32_decode<void>(sp_cb))(act);
  }
}

// 0x00479720 FUN_00479720 (CL_Enemy_State17_HitInit)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Enemy_State17_HitInit(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  // 0x00479720..0x00479736 directly calls the descriptor's hit-entry table.
  const uint8_t* desc = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x1dc8U));
  const uint32_t* hit1 = desc ? cl_ptr32_decode<uint32_t>(rd_u32(desc, 0x60U)) : nullptr;
  const uint8_t sub = act[0x1dfb];
  if (hit1 && sub < 10U && hit1[sub] != 0U) {
    typedef void (CL_CDECL* Fn)(void*);
    reinterpret_cast<Fn>(cl_ptr32_decode<void>(hit1[sub]))(act);
  }
}

// 0x004796a0 FUN_004796a0 (CL_Enemy_State17_HitTick)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Enemy_State17_HitTick(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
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
  const uint8_t* desc = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x1dc8U));
  const uint32_t* hit2 = desc ? cl_ptr32_decode<uint32_t>(rd_u32(desc, 0x64U)) : nullptr;
  const uint8_t sub = act[0x1dfb];
  if (hit2 && sub < 10U && hit2[sub] != 0U) {
    typedef void (CL_CDECL* Fn)(void*);
    reinterpret_cast<Fn>(cl_ptr32_decode<void>(hit2[sub]))(act);
  }
}

// ============================================================================
// E009 State 16 (Sp) Dispatch, kSpFns_E009, kHit1Fns_E009, kHit2Fns_E009
// Decompiled verbatim from ChaosLegion.exe (Ghidra + x86 disassembly)
// ============================================================================

// 0x0046aa60 FUN_0046aa60 (CL_E009_State16_SpDispatch)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_E009_State16_SpDispatch(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  if (act[0x1d9] == 0U) {
    act[0x1d9] = 1U;
    act[0x1da] = 0U;
    if (act[0x1df6] != 1U) {
      CL_Player_ZeroVel(act);
    }
    const uint8_t sub = act[0x1df9];
    // 0x0046aaa6: mov ax, word ptr [2*eax + 0x5c58b0]
    if (!CL_PORT_GUARD(sub >= 14U, "CL_E009_State16_SpDispatch clip index >= 14")) {
      const uint16_t mot = kMots_E009[sub];
      if (mot != 0U) {
        CL_Cpc_SetMotionClip(act, mot);
      }
    }
  } else if (act[0x1d9] != 1U) {
    return;
  }
  // 0x0046aac6: call dword ptr [4*ecx + 0x5c587c] (static table shared by slots 0x37 and 0x42)
  typedef void (CL_CDECL* SpFn)(void*);
  static const SpFn kSpTbl_005c587c[13] = {
    CL_Enemy_SpWaitAnimEnd,      // 0:  0x00477900
    CL_Enemy_SpWaitAnimEnd,      // 1:  0x00477900
    CL_Enemy_SpWaitAnimEnd,      // 2:  0x00477900
    CL_Enemy_SpReturnIdle,       // 3:  0x0047dad0
    CL_Enemy_SpReturnIdle,       // 4:  0x0047dad0
    CL_E009_Sp5_GrabSlam,        // 5:  0x004699a0
    CL_E009_Sp6_LeapAttack,      // 6:  0x0046a440
    CL_E009_Sp7_AimedLeapAttack, // 7:  0x0046a580
    CL_E009_Sp8_Backhop,         // 8:  0x0046a8b0
    CL_Enemy_SpWaitAnimEnd,      // 9:  0x00477900
    CL_Enemy_SpWaitAnimEnd,      // 10: 0x00477900
    CL_Enemy_SpWaitAnimEnd,      // 11: 0x00477900
    CL_Enemy_SpReturnIdle,       // 12: 0x0047dad0
  };
  const uint8_t sub = act[0x1df9];
  if (CL_PORT_GUARD(sub >= 13U, "CL_E009_State16_SpDispatch sub >= 13")) return;
  kSpTbl_005c587c[sub](act);
}

// 0x00477900 FUN_00477900 (CL_Enemy_SpWaitAnimEnd)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Enemy_SpWaitAnimEnd(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  if (CL_Player_CheckFall(act) == 0U && act[0x716] != 0U) {
    CL_Actor_SetState(act, 0U);
  }
}

// 0x0047dad0 FUN_0047dad0 (CL_Enemy_SpReturnIdle)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Enemy_SpReturnIdle(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  if (CL_Player_CheckFall(act) == 0U) {
    CL_Actor_SetState(act, 0U);
  }
}

extern "C" uint32_t CL_CDECL CL_Actor_CheckBoneGroundHeight(const uint8_t* act, const int8_t* spec); // 0x0045b250
extern "C" void     CL_CDECL CL_Actor_SetTeamAndBindSlot(uint8_t* act, uint8_t team_id);              // 0x0047dcd0
extern "C" void     CL_CDECL CL_Camera_AddShake(int32_t mode, const float* pos4, float a, float b, float c, int32_t dur, float rad); // 0x004e78a0
extern "C" void     CL_CDECL CL_Fx_SpawnSlamShockwave(const float* pos4);                             // 0x004a6840
extern "C" uint32_t CL_CDECL CL_Pad_SetVibration(int32_t, int32_t, int32_t, int32_t, int32_t);        // 0x00578ec0
extern "C" void     CL_CDECL CL_Vec3_ScaleKeepW(float* out4, const float* in4, float s);              // 0x004f6c30
extern "C" uint32_t CL_CDECL CL_Actor_ApplyDamageTbl(uint8_t* act, int32_t hit_idx);                  // 0x004794d0
extern "C" int32_t  CL_CDECL CL_Actor_OnHitEvent1(void* act);                                         // 0x004795e0
static const int8_t kGrabSlamBoneSpec_0059306c[0x60][4] = {
  {0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},
  {0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},
  {0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},
  {0,27,-27,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},
  {0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},
  {0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},
  {0,0,0,0},{0,0,0,4},{0,0,0,0},{0,0,0,0},{0,-10,0,3},{0,0,0,0},{0,0,0,0},{0,-2,0,2},
  {0,-2,0,4},{0,-10,0,3},{0,0,0,0},{0,-2,0,4},{0,-2,0,4},{0,0,0,0},{0,0,0,0},{0,-10,0,3},
  {0,0,0,0},{0,0,0,0},{0,-2,0,2},{0,-2,0,4},{0,-2,0,4},{0,0,0,0},{0,0,0,0},{0,0,0,0},
  {0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},
  {0,0,0,0},{0,0,0,0},{0,0,0,0},{0,-2,0,4},{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0},
  {0,0,0,0},{0,-10,0,3},{0,0,0,0},{0,0,0,0},{0,-2,0,4},{0,0,0,0},{0,-2,0,4},{0,-2,0,2},
};

// 0x0045b320 FUN_0045b320 (CL_Enemy_SpGrabSlam)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Enemy_SpGrabSlam(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  const uint16_t slot = rd_u16(act, 0x1ceU);
  const int8_t* spec = (slot < 0x60U) ? kGrabSlamBoneSpec_0059306c[slot] : kGrabSlamBoneSpec_0059306c[0];
  switch (act[0x1db]) {
    case 0U:
      wr_u16(act, 0x1e08U, 0xffffU);
      act[0x1df6] = 1U;
      CL_Cpc_SetMotionClip(act, 0x110U);
      CL_Actor_SetTeamAndBindSlot(act, 0U);
      act[0x1db] = 1U;
      return;
    case 1U:
      if (rd_i16(act, 0x6a8U) == 0x41) {
        wr_f32(act, 0x1f8U, 2.0f);
        wr_f32(act, 0x208U, 0.05f);
        act[0x188] = 1U;
        act[0x194] = 1U;
        act[0x1db] = 2U;
      }
      return;
    case 2U: {
      if (CL_Actor_CheckBoneGroundHeight(act, spec) == 0U) {
        CL_Player_ApplyVelThunk(act);
        return;
      }
      wr_u32(act, 0x754U, rd_u32(act, 0x240U));
      CL_Actor_SetTeamAndBindSlot(act, 1U);
      CL_Sound_PlayActorCatSe(0x13U, 6, reinterpret_cast<const float*>(act + 0x750U), act);
      CL_Camera_AddShake(2, reinterpret_cast<const float*>(act + 0x750U), 20.0f, 0.1f, 4.0f, 0x1e, 400.0f);
      const uint8_t* bone = cl_ptr32_decode<uint8_t>(
          rd_u32(act, 0x2e4U + static_cast<size_t>(static_cast<uint8_t>(spec[3])) * 4U));
      CL_Fx_SpawnSlamShockwave(reinterpret_cast<const float*>(bone + 0xf0U));
      CL_Pad_SetVibration(10, 0x14, 0x50, 0, 0);
      CL_Player_ZeroVel(act);
      act[0x1df6] = 3U;
      wr_u16(act, 0x1e0aU, 0x78U);
      act[0x1db] = 3U;
      return;
    }
    case 3U: {
      wr_u16(act, 0x1e08U, 0U);
      CL_Cpc_SetMotionClip(act, 0x120U);
      float yaw = rd_f32(act, 0x1dd4U) + 3.1415927f;
      if (yaw > 3.1415927f) {
        yaw -= 6.2831855f;
      } else if (yaw < -3.1415927f) {
        yaw += 6.2831855f;
      }
      float dir[4];
      CL_Vec4_FromYawXZ(dir, yaw);
      wr_u32(act, 0x204U, 0U);
      wr_u32(act, 0x208U, 0U);
      wr_u32(act, 0x20cU, 0U);
      wr_u32(act, 0x210U, 0U);
      CL_Vec3_ScaleKeepW(reinterpret_cast<float*>(act + 0x1f4U), dir, -0.4f);
      wr_f32(act, 0x1f8U, -1.0f);
      wr_f32(act, 0x208U, 0.09f);
      CL_Sound_PlayActorCatSe(1U, 0, reinterpret_cast<const float*>(act + 0x750U), act);
      act[0x1df6] = 1U;
      const uint32_t mc5c = menu_ref<uint32_t>(0x00ad9b5cU);
      if (CL_Actor_ApplyDamageTbl(act, static_cast<int32_t>(((mc5c >> 4U) & 0xfU) + 5U)) != 0U) {
        wr_u16(act, 0x1e08U, 0xffffU);
        wr_u16(act, 0x1e0U, 1U);
        wr_u16(act, 0x1e0aU, 0x78U);
        act[0x1da] = 0U;
        act[0x1db] = 5U;
        return;
      }
      const int32_t ev = CL_Actor_OnHitEvent1(act);
      act[0x1db] = 4U;
      if (ev != 0) return;
      CL_Enemy_Hit3_Tick(act);
      return;
    }
    case 4U:
      CL_Enemy_Hit3_Tick(act);
      return;
    case 5U:
      CL_Enemy_Hit4_Tick(act);
      return;
    default:
      return;
  }
}

// 0x004699a0 FUN_004699a0 (CL_E009_Sp5_GrabSlam)
// Disassembly: 0x004699a0..0x004699ab
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_E009_Sp5_GrabSlam(void* actor) {
  CL_Enemy_SpGrabSlam(actor);
}

// 0x0046a440 FUN_0046a440 (CL_E009_Sp6_LeapAttack)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_E009_Sp6_LeapAttack(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  switch (act[0x1da]) {
    case 0U:
      CL_Cpc_SetMotionClipBlend(act, 0x200U, 0x14U);
      CL_Player_ZeroVel(act);
      wr_f32(act, 0x200U, 1.0f);
      wr_u32(act, 0x210U, 0U);
      wr_f32(act, 0x1f8U, -2.0f);
      wr_f32(act, 0x208U, 0.08f);
      act[0x1df6] = 1U;
      act[0x1da] = 1U;
      /* fallthrough */
    case 1U:
      CL_Player_ApplyVelThunk(act);
      if (rd_f32(act, 0x1f8U) < 0.0f) return;
      act[0x1da] = 2U;
      return;
    case 2U:
      CL_Player_ApplyVelThunk(act);
      if (rd_i16(act, 0x6a8U) > 0x2d) {
        CL_Cpc_DisableLayer(act + 0x2e4U, 0U);
        CL_Cpc_DisableLayer(act + 0x2e4U, 1U);
      }
      if (CL_Player_CheckFootGround(act) == 0U) return;
      CL_Player_ZeroVel(act);
      wr_u32(act, 0x754U, rd_u32(act, 0x240U));
      act[0x1df6] = 0U;
      CL_Cpc_EnableLayer(act + 0x2e4U, 0U);
      CL_Cpc_EnableLayer(act + 0x2e4U, 1U);
      act[0x1da] = 3U;
      /* fallthrough */
    case 3U:
      if (act[0x716] != 0U) {
        act[0x1da] = 4U;
        CL_Actor_SetState(act, 0U);
      }
      return;
    default:
      CL_Actor_SetState(act, 0U);
      return;
  }
}

// 0x0046a580 FUN_0046a580 (CL_E009_Sp7_AimedLeapAttack)
// Disassembly: 0x0046a580..0x0046a88f
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_E009_Sp7_AimedLeapAttack(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  switch (act[0x1da]) {
    case 0U:
      CL_Cpc_SetMotionClipBlend(act, 0x208U, 0x14U);
      act[0x1da] = 1U;
      /* fallthrough */
    case 1U: {
      if (act[0x716] == 0U) return;
      CL_Cpc_SetMotionClipBlend(act, 0x200U, 0x14U);
      CL_Player_ZeroVel(act);
      wr_u32(act, 0x1dd4U, rd_u32(act, 0x744U));
      uint8_t* tgt = reinterpret_cast<uint8_t*>(CL_Handle_Resolve(rd_u32(act, 0x284U)));
      if (!tgt) { // 0x46a5f4: test %eax,%eax; jne 0x46a610
        act[0x1df9] = 6U;
        CL_Actor_SetState(act, 0x10U);
        return;
      }
      float diff[4];
      CL_Vec4_SubProxy(diff, reinterpret_cast<const float*>(act + 0x750U),
                       reinterpret_cast<const float*>(tgt + 0x750U));
      diff[1] = 0.0f;
      float dist = CL_Vec3_LengthProxy(diff);
      if (dist < 16.0f) dist = 16.0f;
      else if (dist > 48.0f) dist = 48.0f;
      wr_f32(act, 0x200U, dist * 0.0217391308f);  // 0x5942c8 = 1/46
      wr_u32(act, 0x210U, 0U);
      wr_u32(act, 0x208U, 0x3d9467e2U);  // 0.072463766f
      wr_u32(act, 0x1f8U, 0xbfd55555U);  // -1.6666666f
      if (dist <= 16.0f) {
        wr_u32(act, 0x1dd8U, 0U);
      } else {
        float tyaw = CL_Vec3_Atan2XZ(diff);
        if (tyaw < -kPi) tyaw = -kPi;
        else if (tyaw > kPi) tyaw = kPi;
        wr_f32(act, 0x1dd4U, tyaw);
        float dy = tyaw - rd_f32(act, 0x744U);
        if (dy > kPi) dy -= kTwoPi;
        else if (dy < -kPi) dy += kTwoPi;
        wr_f32(act, 0x1dd8U, dy * 0.0217391308f);
      }
      act[0x1df6] = 1U;
      act[0x1da] = 2U;
    }
    /* fall through */
    case 2U: {
      float yaw = rd_f32(act, 0x744U) + rd_f32(act, 0x1dd8U);
      if (yaw > kPi) yaw -= kTwoPi;
      else if (yaw < -kPi) yaw += kTwoPi;
      wr_f32(act, 0x744U, yaw);
      CL_Player_ApplyVelThunk(act);
      if (rd_f32(act, 0x1f8U) < 0.0f) return;
      act[0x1da] = 3U;
      return;
    }
    case 3U: {
      float yaw = rd_f32(act, 0x744U) + rd_f32(act, 0x1dd8U);
      if (yaw > kPi) yaw -= kTwoPi;
      else if (yaw < -kPi) yaw += kTwoPi;
      wr_f32(act, 0x744U, yaw);
      CL_Player_ApplyVelThunk(act);
      if (rd_i16(act, 0x6a8U) >= 0x2e) {
        CL_Cpc_DisableLayer(act + 0x2e4U, 0U);
        CL_Cpc_DisableLayer(act + 0x2e4U, 1U);
      }
      if (CL_Player_CheckFootGround(act) == 0U) return;
      CL_Player_ZeroVel(act);
      wr_u32(act, 0x754U, rd_u32(act, 0x240U));
      wr_u32(act, 0x1dd4U, rd_u32(act, 0x744U));
      act[0x1df6] = 0U;
      CL_Cpc_EnableLayer(act + 0x2e4U, 0U);
      CL_Cpc_EnableLayer(act + 0x2e4U, 1U);
      act[0x1da] = 4U;
    }
    /* fall through */
    case 4U:
      if (act[0x716] != 0U) {
        act[0x1da] = 5U;
        CL_Actor_SetState(act, 0U);
      }
      return;
    default:
      CL_Actor_SetState(act, 0U);
      return;
  }
}

// 0x0046a8b0 FUN_0046a8b0 (CL_E009_Sp8_Backhop)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_E009_Sp8_Backhop(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  switch (act[0x1da]) {
    case 0U:
      act[0x1da] = 1U;
      wr_u16(act, 0x1dcU, rd_u16(act, 0x2d2U));
      /* fallthrough */
    case 1U:
      CL_Cpc_SetMotionClip(act, 0x202U);
      CL_Player_ZeroVel(act);
      wr_f32(act, 0x200U, -0.7f);
      wr_u32(act, 0x210U, 0U);
      wr_f32(act, 0x1f8U, -1.2f);
      wr_f32(act, 0x208U, 0.092f);
      act[0x1df6] = 1U;
      wr_u16(act, 0x1deU, 0U);
      act[0x1da] = 2U;
      /* fallthrough */
    case 2U:
      CL_Player_ApplyVelThunk(act);
      if (rd_f32(act, 0x1f8U) < 0.0f) return;
      act[0x1da] = 3U;
      return;
    case 3U: {
      CL_Player_ApplyVelThunk(act);
      if (rd_i16(act, 0x6a8U) > 0x13) {
        CL_Cpc_DisableLayer(act + 0x2e4U, 0U);
        CL_Cpc_DisableLayer(act + 0x2e4U, 1U);
        wr_i16(act, 0x1deU, static_cast<int16_t>(rd_i16(act, 0x1deU) + 1));
      }
      if (rd_i16(act, 0x1deU) > 10) {
        CL_Cpc_EnableLayer(act + 0x2e4U, 0U);
        CL_Cpc_EnableLayer(act + 0x2e4U, 1U);
        CL_Actor_SetState(act, 9U);
        return;
      }
      if (CL_Player_CheckFootGround(act) == 0U) return;
      CL_Player_ZeroVel(act);
      wr_u32(act, 0x754U, rd_u32(act, 0x240U));
      act[0x1df6] = 0U;
      CL_Cpc_EnableLayer(act + 0x2e4U, 0U);
      CL_Cpc_EnableLayer(act + 0x2e4U, 1U);
      const int16_t rem = static_cast<int16_t>(rd_i16(act, 0x1dcU) - 1);
      wr_i16(act, 0x1dcU, rem);
      if (rem > 0) {
        act[0x1da] = 1U;
        return;
      }
      act[0x1da] = 4U;
    }
    /* fall through */
    case 4U:
      if (act[0x716] != 0U) {
        act[0x1da] = 5U;
        CL_Actor_SetState(act, 0U);
      }
      return;
    default:
      CL_Actor_SetState(act, 0U);
      return;
  }
}

// 0x0047fad0 FUN_0047fad0 (CL_Enemy_CheckLedgeHeight)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Enemy_CheckLedgeHeight(const void* actor) {
  const uint8_t* act = static_cast<const uint8_t*>(actor);
  return ((rd_f32(act, 0x240U) - rd_f32(act, 0x754U)) > 3.0f) ? 1U : 0U;
}

// 0x00479d20 FUN_00479d20 (CL_Player_CheckUkemiRecovery)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Player_CheckUkemiRecovery(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  if (rd_i16(act, 0x1e0cU) < 1 || rd_u16(act, 0x1ceU) > 1U || rd_i16(act, 0x1dcU) < 1) {
    return 0U;
  }
  wr_i16(act, 0x1dcU, static_cast<int16_t>(rd_i16(act, 0x1dcU) - 1));
  const uint32_t jmp_mask = CL_GLOBAL_PTR(uint32_t, g_GameConfig, 0x00ad0410)[1] & 0xffffU;
  if ((jmp_mask & rd_u32(act, 0x1e74U)) == 0U) {
    return 0U;
  }
  wr_u16(act, 0x1dcU, 0U);
  CL_Actor_SetState(act, 0x0fU);
  return 1U;
}

// 0x004795f0 FUN_004795f0 (CL_Enemy_TriggerDeathFx)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Enemy_TriggerDeathFx(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  wr_u16(act, 0x1e08U, 0xffffU);
  if (act[0x1e48] == 0U) {
    act[0x1e48] = 1U;
    act[0x188] = 0U;
    if (act[0x1d5] == 0U) {
      if (act[0x20] == 1U) {
        void* fx = CL_Fx_SpawnDisintegrateTask00491e50(act);
        act[0x1d5] = fx ? 2U : 1U; // 0x479628: test %eax,%eax; setne %al; inc %eax
      }
      CL_Sound_PlayActorCatSe(4U, 0, reinterpret_cast<const float*>(act + 0x750U), act);
      CL_Sound_PlayActorCatSe(3U, 0, reinterpret_cast<const float*>(act + 0x750U), act);
    }
  }
}

// 0x00479660 FUN_00479660 (CL_Enemy_CheckDeathFree)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Enemy_CheckDeathFree(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  if (act[0x1d5] == 1U) {
    CL_Enemy_FreeAndDrop(act);
    return 1U;
  }
  if (rd_u16(act, 0x1e06U) == 0U) {
    CL_Enemy_TriggerDeathFx(act);
  }
  return 0U;
}

// 0x00479740 FUN_00479740 (CL_Enemy_ReapplyQueuedHit)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Enemy_ReapplyQueuedHit(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  act[0x188] = 1U;
  act[0x18d] = 0U;
  act[0x1f] |= 0x80U;
  const uint8_t b = act[0xd0];
  act[0x185] |= 1U;
  if ((b & 0x80U) != 0U) {
    const uint8_t* p00 = cl_ptr32_decode<uint8_t>(menu_ref<uint32_t>(0x00ad62b8U));
    const uint8_t* tbl = p00 ? cl_ptr32_decode<uint8_t>(rd_u32(p00, 0x1cU)) : nullptr;
    if (tbl) {
      wr_u32(act, 0x1e18U, static_cast<uint32_t>(static_cast<int32_t>(
          rd_i16(tbl, static_cast<size_t>(b & 0x7fU) * 0x18U + 2U))));
    }
  }
  CL_Combat_ResolveHitAndTrigger(act);
}

// 0x004797f0 FUN_004797f0 (CL_Enemy_Hit0_Init)
// Disassembly: 0x004797f0..0x0047980f
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Enemy_Hit0_Init(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  act[0x1df6] = 0U;
  wr_u16(act, 0x1e08U, 0xffffU);
  CL_Cpc_SetMotionAndEval(act, 0U);
}

// 0x004797c0 FUN_004797c0 (CL_Enemy_Hit0_Tick)
// Disassembly: 0x004797c0..0x004797e9
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Enemy_Hit0_Tick(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  const uint16_t t = rd_u16(act, 0x1e0aU);
  if (t != 0U) {
    wr_u16(act, 0x1e0aU, static_cast<uint16_t>(t - 1U));
    act[0x1f] &= 0x7fU;
    return;
  }
  CL_Enemy_ReapplyQueuedHit(act);
}

// 0x00479850 FUN_00479850 (CL_Enemy_Hit1_Init)
// Disassembly: 0x00479850..0x00479931
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Enemy_Hit1_Init(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  act[0x1df6] = 0U;
  const uint8_t kind = act[0x1e35] & 3U;
  uint16_t side = 0U;
  if (kind != 0U) {
    side = static_cast<uint16_t>(act[0x1e13] ^ (kind - 1U));
    float diff[4];
    CL_Vec4_SubProxy(diff, reinterpret_cast<const float*>(act + 0xa4U),
                     reinterpret_cast<const float*>(act + 0x750U));
    if (CL_Vec3_DotRaw(diff, reinterpret_cast<const float*>(act + 0x810U)) > 0.0f) {
      side ^= 1U;
    }
  } else {
    side = static_cast<uint16_t>(CL_Rand16() & 1U);
  }
  uint32_t mot = 0U;
  if ((act[0x1e35] & 0xfcU) != 0U) {
    mot = (side != 0U) ? 0x124U : 0x122U;
  } else {
    mot = (side != 0U) ? 0x102U : 0x100U;
  }
  CL_Cpc_SetMotionClip(act, mot);
  CL_Player_StepTurnVel(act, static_cast<float>(rd_u16(act, 0x6a6U)), rd_f32(act, 0x200U));
  CL_Sound_PlayActorCatSe(1U, 0, reinterpret_cast<const float*>(act + 0x750U), act);
}

// 0x00479810 FUN_00479810 (CL_Enemy_Hit1_Tick)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Enemy_Hit1_Tick(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  if (CL_Player_CheckFall(act) == 0U) {
    CL_Player_StepVel(act);
    if (act[0x716] != 0U) {
      wr_u32(act, 0x1dd4U, rd_u32(act, 0x1dccU));
      CL_Actor_SetState(act, 0U);
    }
  }
}

// 0x00479a30 FUN_00479a30 (CL_Enemy_Hit2_Init)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Enemy_Hit2_Init(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  act[0x1df6] = 2U;
  CL_Cpc_SetMotionClip(act, 0x10cU);
  const uint8_t* p00 = cl_ptr32_decode<uint8_t>(menu_ref<uint32_t>(0x00ad62b8U));
  const uint8_t* tbl = p00 ? cl_ptr32_decode<uint8_t>(rd_u32(p00, 0x2cU)) : nullptr;
  if (tbl) {
    const uint8_t* row = tbl + static_cast<size_t>(act[0x1e35]) * 8U;
    const uint16_t mask = static_cast<uint16_t>((1U << (row[4] & 0x1fU)) - 1U);
    wr_u16(act, 0x1e0aU, static_cast<uint16_t>((CL_Rand16() & mask) + rd_u16(row, 0U)));
  }
}

// 0x00479940 FUN_00479940 (CL_Enemy_Hit2_Tick)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Enemy_Hit2_Tick(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  if (act[0x1da] == 0U) {
    if (CL_Player_CheckFall(act) != 0U) return;
    const int16_t t = rd_i16(act, 0x1e0aU);
    if (t != 0) {
      wr_i16(act, 0x1e0aU, static_cast<int16_t>(t - 1));
      return;
    }
    const uint8_t* p00 = cl_ptr32_decode<uint8_t>(menu_ref<uint32_t>(0x00ad62b8U));
    const uint8_t* tbl = p00 ? cl_ptr32_decode<uint8_t>(rd_u32(p00, 0x2cU)) : nullptr;
    const uint8_t* row = tbl ? (tbl + static_cast<size_t>(act[0x1e35]) * 8U) : nullptr;
    if (row[5] == 0U && rd_i16(row, 2U) == 0) {
      CL_Actor_SetState(act, 0U);
      return;
    }
    act[0x1da] = 1U;
    CL_Cpc_SetMotionClip(act, 0x10eU);
    CL_Sound_PlayActorCatSe(4U, 1, reinterpret_cast<const float*>(act + 0x750U), act);
  } else if (act[0x1da] != 1U) {
    return;
  }
  if (act[0x716] == 0U) return;
  const uint8_t* p00 = cl_ptr32_decode<uint8_t>(menu_ref<uint32_t>(0x00ad62b8U));
  const uint8_t* tbl = p00 ? cl_ptr32_decode<uint8_t>(rd_u32(p00, 0x2cU)) : nullptr;
  if (tbl) {
    const uint8_t* row = tbl + static_cast<size_t>(act[0x1e35]) * 8U;
    const uint16_t mask = static_cast<uint16_t>((1U << (row[5] & 0x1fU)) - 1U);
    wr_u16(act, 0x1e0aU, static_cast<uint16_t>((CL_Rand16() & mask) + rd_u16(row, 2U)));
  }
  wr_u32(act, 0x1dd4U, rd_u32(act, 0x1dccU));
  CL_Actor_SetState(act, 0x0bU);
}

// 0x00479d80 FUN_00479d80 (CL_Enemy_Hit3_Init)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Enemy_Hit3_Init(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  act[0x1df6] = 1U;
  CL_Cpc_SetMotionClip(act, 0x104U);
  CL_Player_ImpulseMoveIdx(act, static_cast<int32_t>(act[0x1e35]));
  CL_Sound_PlayActorCatSe(1U, 0, reinterpret_cast<const float*>(act + 0x750U), act);
}

// 0x00479a80 FUN_00479a80 (CL_Enemy_Hit3_Tick)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Enemy_Hit3_Tick(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  switch (act[0x1da]) {
    case 0U:
    case 2U:
      act[0x1da] = 3U;
      /* fallthrough */
    case 3U:
      CL_Player_StepVel(act);
      if (rd_f32(act, 0x1f8U) >= 0.0f && CL_Player_CheckLandingAllFeet(act) != 0U) {
        wr_u32(act, 0x208U, 0U);
        wr_u32(act, 0x1f8U, 0U);
        wr_u32(act, 0x754U, rd_u32(act, 0x240U));
        act[0x1da] = 1U;
        wr_u16(act, 0x1dcU, (rd_u16(act, 0x1ceU) < 2U && rd_i16(act, 0x1e0cU) > 0) ? 10U : 0U);
        CL_Cpc_SetMotionClip(act, 0x106U);
        CL_Sound_PlayActorCatSe(2U, 0, reinterpret_cast<const float*>(act + 0x750U), act);
        CL_Sound_PlayActorCatSe(2U, 1, reinterpret_cast<const float*>(act + 0x750U), act);
      }
      break;
    case 1U:
      if (CL_Player_CheckUkemiRecovery(act) == 0U) {
        if (CL_Vec3_DotRaw(reinterpret_cast<const float*>(act + 0x1f4U),
                           reinterpret_cast<const float*>(act + 0x1f4U)) > 0.05f &&
            (menu_ref<uint32_t>(0x00ad6140U) % 6U) == 0U) {
          CL_Fx_SpawnLandDust(reinterpret_cast<const float*>(act + 0x750U));
        }
        CL_Vec4_ScaleProxy(reinterpret_cast<float*>(act + 0x204U),
                           reinterpret_cast<const float*>(act + 0x204U), 0.975f);
        CL_Vec4_ScaleProxy(reinterpret_cast<float*>(act + 0x1f4U),
                           reinterpret_cast<const float*>(act + 0x1f4U), 0.975f);
        CL_Player_StepVel(act);
        if (CL_Player_CheckLandingAllFeet(act) != 0U) {
          wr_u32(act, 0x754U, rd_u32(act, 0x240U));
        }
        if (CL_Enemy_CheckLedgeHeight(act) != 0U) {
          act[0x1df6] = 1U;
          wr_u32(act, 0x1f8U, 0U);
          wr_f32(act, 0x208U, 0.1f);
          act[0x1da] = 2U;
          return;
        }
        if (act[0x716] != 0U) {
          wr_u32(act, 0x1dd4U, rd_u32(act, 0x1dccU));
          wr_u32(act, 0x754U, rd_u32(act, 0x240U));
          if (act[0x1d0] != 0U) {
            const uint8_t* desc = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x1dc8U));
            const uint16_t d1 = desc ? static_cast<uint16_t>(desc[1]) : 0U;
            wr_u16(act, 0x1e0aU, (act[0x1d0] == 2U) ? d1 : static_cast<uint16_t>((CL_Rand16() & 0x7fU) + d1));
            CL_Actor_SetState(act, 0x0bU);
            return;
          }
          const uint8_t b = (menu_ref<uint8_t>(0x00ad2e91U) == 0U)
              ? menu_ref<uint8_t>(0x00ad53a0U) : menu_ref<uint8_t>(0x00ad5408U);
          wr_u16(act, 0x1e0aU, b);
          CL_Actor_SetState(act, 0x0bU);
        }
      }
      break;
    default:
      break;
  }
}

// 0x0047a090 FUN_0047a090 (CL_Enemy_Hit4_Init)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Enemy_Hit4_Init(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  act[0x1df6] = 1U;
  CL_Cpc_SetMotionClip(act, 0x104U);
  CL_Player_ImpulseMoveIdx(act, static_cast<int32_t>(act[0x1e35]));
  if (rd_u16(act, 0x1ceU) < 2U) {
    CL_Sound_PlayActorCatSe(8U, 0x15, reinterpret_cast<const float*>(act + 0x750U), act);
    return;
  }
  CL_Sound_PlayActorCatSe(4U, 0, reinterpret_cast<const float*>(act + 0x750U), act);
  CL_Sound_PlayActorCatSe(3U, 0, reinterpret_cast<const float*>(act + 0x750U), act);
}

// 0x00479dc0 FUN_00479dc0 (CL_Enemy_Hit4_Tick)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Enemy_Hit4_Tick(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  if (CL_Enemy_CheckDeathFree(act) != 0U) return;
  switch (act[0x1da]) {
    case 0U:
      CL_Player_StepVel(act);
      if (rd_f32(act, 0x1f8U) >= 0.0f) {
        act[0x1da] = 1U;
      }
      break;
    case 1U:
      CL_Player_StepVel(act);
      if (CL_Player_CheckLandingAllFeet(act) != 0U) {
        act[0x1df6] = 3U;
        act[0x1da] = 2U;
        wr_u32(act, 0x754U, rd_u32(act, 0x240U));
        wr_u32(act, 0x208U, 0U);
        wr_u32(act, 0x1f8U, 0U);
        CL_Cpc_SetMotionClip(act, 0x106U);
        CL_Sound_PlayActorCatSe(2U, 0, reinterpret_cast<const float*>(act + 0x750U), act);
        CL_Sound_PlayActorCatSe(2U, 1, reinterpret_cast<const float*>(act + 0x750U), act);
        if (rd_u16(act, 0x1ceU) <= 1U) {
          CL_Sound_PlayActorCatSe(8U, 0x16, reinterpret_cast<const float*>(act + 0x750U), act);
        }
      }
      break;
    case 2U:
      if (CL_Vec3_DotRaw(reinterpret_cast<const float*>(act + 0x1f4U),
                         reinterpret_cast<const float*>(act + 0x1f4U)) > 0.05f &&
          (menu_ref<uint32_t>(0x00ad6140U) % 6U) == 0U) {
        CL_Fx_SpawnLandDust(reinterpret_cast<const float*>(act + 0x750U));
      }
      CL_Vec4_ScaleProxy(reinterpret_cast<float*>(act + 0x204U),
                         reinterpret_cast<const float*>(act + 0x204U), 0.97f);
      CL_Vec4_ScaleProxy(reinterpret_cast<float*>(act + 0x1f4U),
                         reinterpret_cast<const float*>(act + 0x1f4U), 0.97f);
      CL_Player_StepVel(act);
      if (CL_Enemy_CheckLedgeHeight(act) != 0U) {
        act[0x1da] = 3U;
        act[0x1df6] = 1U;
        wr_u32(act, 0x1f8U, 0U);
        wr_f32(act, 0x208U, 0.1f);
        return;
      }
      if (act[0x716] != 0U) {
        act[0x1da] = 4U;
        wr_u32(act, 0x1dd4U, rd_u32(act, 0x1dccU));
      }
      break;
    case 3U:
      CL_Player_StepVel(act);
      if (CL_Player_CheckLandingAllFeet(act) != 0U) {
        wr_u32(act, 0x754U, rd_u32(act, 0x240U));
        CL_Player_ZeroVel(act);
        act[0x1df6] = 3U;
        act[0x1da] = 2U;
        CL_Cpc_SetMotionClip(act, 0x11cU);
      }
      break;
    case 4U:
      CL_Player_ZeroVel(act);
      CL_Cpc_SetMotionClip(act, 0x11cU);
      act[0x1da] = 5U;
      /* fallthrough */
    case 5U:
      if (act[0x716] != 0U) {
        act[0x1da] = 6U;
      }
      break;
    default:
      break;
  }
}

// 0x0047a390 FUN_0047a390 (CL_Enemy_Hit5_Init)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Enemy_Hit5_Init(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  act[0x1df6] = 1U;
  CL_Cpc_SetMotionClip(act, 0x108U);
  CL_Player_ImpulseMoveIdx(act, static_cast<int32_t>(act[0x1e35]));
}

// 0x0047a110 FUN_0047a110 (CL_Enemy_Hit5_Tick)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Enemy_Hit5_Tick(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  switch (act[0x1da]) {
    case 0U:
    case 2U:
      act[0x1da] = 3U;
      /* fallthrough */
    case 3U:
      CL_Player_StepVel(act);
      if (rd_f32(act, 0x1f8U) >= 0.0f && CL_Player_CheckLandingAllFeet(act) != 0U) {
        wr_u32(act, 0x208U, 0U);
        wr_u32(act, 0x1f8U, 0U);
        wr_u32(act, 0x754U, rd_u32(act, 0x240U));
        act[0x1da] = 1U;
        wr_u16(act, 0x1dcU, (rd_u16(act, 0x1ceU) < 2U && rd_i16(act, 0x1e0cU) > 0) ? 10U : 0U);
        CL_Cpc_SetMotionClip(act, 0x10aU);
        CL_Sound_PlayActorCatSe(2U, 0, reinterpret_cast<const float*>(act + 0x750U), act);
        CL_Sound_PlayActorCatSe(2U, 1, reinterpret_cast<const float*>(act + 0x750U), act);
      }
      break;
    case 1U:
      if (CL_Player_CheckUkemiRecovery(act) == 0U) {
        if (CL_Vec3_DotRaw(reinterpret_cast<const float*>(act + 0x1f4U),
                           reinterpret_cast<const float*>(act + 0x1f4U)) > 0.05f &&
            (menu_ref<uint32_t>(0x00ad6140U) % 6U) == 0U) {
          CL_Fx_SpawnLandDust(reinterpret_cast<const float*>(act + 0x750U));
        }
        CL_Vec4_ScaleProxy(reinterpret_cast<float*>(act + 0x204U),
                           reinterpret_cast<const float*>(act + 0x204U), 0.975f);
        CL_Vec4_ScaleProxy(reinterpret_cast<float*>(act + 0x1f4U),
                           reinterpret_cast<const float*>(act + 0x1f4U), 0.975f);
        CL_Player_StepVel(act);
        if (CL_Enemy_CheckLedgeHeight(act) != 0U) {
          act[0x1df6] = 1U;
          wr_u32(act, 0x1f8U, 0U);
          wr_f32(act, 0x208U, 0.1f);
          act[0x1da] = 2U;
          return;
        }
        if (act[0x716] != 0U) {
          wr_u32(act, 0x1dd4U, rd_u32(act, 0x1dccU));
          wr_u32(act, 0x754U, rd_u32(act, 0x240U));
          if (act[0x1d0] != 0U) {
            const uint8_t* desc = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x1dc8U));
            const uint16_t d1 = desc ? static_cast<uint16_t>(desc[1]) : 0U;
            wr_u16(act, 0x1e0aU, (act[0x1d0] == 2U) ? d1 : static_cast<uint16_t>((CL_Rand16() & 0x7fU) + d1));
            CL_Actor_SetState(act, 0x0bU);
            return;
          }
          const uint8_t b = (menu_ref<uint8_t>(0x00ad2e91U) == 0U)
              ? menu_ref<uint8_t>(0x00ad53a0U) : menu_ref<uint8_t>(0x00ad5408U);
          wr_u16(act, 0x1e0aU, b);
          CL_Actor_SetState(act, 0x0bU);
        }
      }
      break;
    default:
      break;
  }
}

// 0x0047a450 FUN_0047a450 (CL_Enemy_Hit6_Init)
// Disassembly: 0x0047a450..0x0047a4c5
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Enemy_Hit6_Init(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  act[0x1d3] = 0U;
  act[0x900] = 0x80U;
  wr_u16(act, 0x1e2U, 0x80U);
  act[0x188] = 0U;
  act[0x194] = 0U;
  CL_Player_ZeroVel(act);
  if ((CL_GLOBAL_VAR(uint32_t, g_CombatAssistFlags, 0x00ad641c) & 0x200U) != 0U) {
    const uint8_t* p00 = cl_ptr32_decode<uint8_t>(menu_ref<uint32_t>(0x00ad62b8U));
    if (p00) {
      const uint32_t cid = rd_u16(act, 0x1ceU);
      wr_u32(act, 0x1e4cU, rd_u32(p00, 0x3778U + static_cast<size_t>(cid) * 0x10U));
    }
    wr_u16(act, 0x1e4aU, 0U);
    act[0x1e49] = 1U;
    act[0x1e48] = 1U;
  }
}

// 0x0047a3c0 FUN_0047a3c0 (CL_Enemy_Hit6_Tick)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Enemy_Hit6_Tick(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  const int16_t v = static_cast<int16_t>(rd_i16(act, 0x1e2U) - 5);
  wr_i16(act, 0x1e2U, v);
  act[0x185] &= 0xfeU;
  wr_u16(act, 0x1e08U, 0xffffU);
  act[0x189] = 0xffU;
  act[0x1f] &= 0x7fU;
  if (v > 0) {
    act[0x900] = static_cast<uint8_t>(v);
    return;
  }
  act[0x900] = 1U;
  wr_u16(act, 0x1e2U, 1U);
  if (act[0x1e48] == 0U) {
    CL_Enemy_FreeAndDrop(act);
  }
  act[0x900] = static_cast<uint8_t>(rd_u16(act, 0x1e2U));
}

// 0x0047a5b0 FUN_0047a5b0 (CL_Enemy_Hit7_Init)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Enemy_Hit7_Init(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  CL_Player_ZeroVel(act);
  if (act[0x1df6] == 3U) {
    wr_u16(act, 0x1e0U, 1U);
    wr_u16(act, 0x1e0aU, 0x78U);
    CL_Cpc_SetMotionClip(act, 0x120U);
    return;
  }
  act[0x1df6] = 0U;
  uint32_t mot = 0x11eU;
  if ((CL_Alg_Rand16() & 1U) == 0U) {
    wr_u16(act, 0x1e0U, 0U);
    wr_u16(act, 0x1e0aU, 0x51U);
    mot = 0x11eU;
  } else {
    wr_u16(act, 0x1e0U, 1U);
    wr_u16(act, 0x1e0aU, 0x51U);
    mot = 0x12aU;
  }
  CL_Cpc_SetMotionClip(act, mot);
  act[0x189] = 0xffU;
  act[0x18b] = 0xffU;
}

// 0x0047a4d0 FUN_0047a4d0 (CL_Enemy_Hit7_Tick)
// Disassembly: 0x0047a4d0..0x0047a58c
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Enemy_Hit7_Tick(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  if (CL_Enemy_CheckDeathFree(act) != 0U) return;
  switch (act[0x1da]) {
    case 0U:
      act[0x1da] = (rd_u16(act, 0x1e0U) != 0U) ? 3U : 1U;
      CL_Sound_PlayActorCatSe(4U, 1, reinterpret_cast<const float*>(act + 0x750U), act);
      return;
    case 1U: {
      const int16_t t = static_cast<int16_t>(rd_i16(act, 0x1e0aU) - 1);
      wr_i16(act, 0x1e0aU, t);
      if (t == 0) {
        act[0x1da] = 5U;
      }
      return;
    }
    case 2U:
      return;
    case 3U:
      if (act[0x716] == 0U) return;
      act[0x1df6] = 3U;
      CL_Cpc_SetMotionClip(act, 0x11cU);
      act[0x1da] = 4U;
      /* fallthrough */
    case 4U:
      if (act[0x716] != 0U) {
        act[0x1da] = 5U;
      }
      return;
    case 5U:
      CL_Enemy_TriggerDeathFx(act);
      act[0x1da] = 6U;
      return;
    default:
      return;
  }
}

// 0x0047a6c0 FUN_0047a6c0 (CL_Enemy_Hit8_Init)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Enemy_Hit8_Init(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  act[0x1df6] = 0U;
  CL_Player_ZeroVel(act);
  CL_Cpc_SetMotionClip(act, 0x12aU);
}

// 0x0047a650 FUN_0047a650 (CL_Enemy_Hit8_Tick)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Enemy_Hit8_Tick(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  if (CL_Player_CheckFall(act) == 0U && act[0x716] != 0U) {
    const uint8_t* p00 = cl_ptr32_decode<uint8_t>(menu_ref<uint32_t>(0x00ad62b8U));
    const uint8_t* tbl = p00 ? cl_ptr32_decode<uint8_t>(rd_u32(p00, 0x2cU)) : nullptr;
    if (tbl) {
      const uint8_t* row = tbl + static_cast<size_t>(act[0x1e35]) * 8U;
      const uint16_t mask = static_cast<uint16_t>((1U << (row[5] & 0x1fU)) - 1U);
      wr_u16(act, 0x1e0aU, static_cast<uint16_t>((CL_Rand16() & mask) + rd_u16(row, 2U)));
    }
    wr_u32(act, 0x1dd4U, rd_u32(act, 0x1dccU));
    CL_Actor_SetState(act, 0x0bU);
  }
}

// 0x0047a760 FUN_0047a760 (CL_Enemy_Hit9_Init)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Enemy_Hit9_Init(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  act[0x1df6] = 3U;
  CL_Cpc_SetMotionClip(act, 0x120U);
  CL_Player_StepTurnVel(act, static_cast<float>(rd_u16(act, 0x6a6U)), rd_f32(act, 0x200U));
}

// 0x0047a6f0 FUN_0047a6f0 (CL_Enemy_Hit9_Tick)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Enemy_Hit9_Tick(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  if (CL_Player_CheckFall(act) != 0U) return;
  if (act[0x1da] == 0U) {
    CL_Player_StepVel(act);
    if (act[0x716] == 0U) return;
    CL_Player_ZeroVel(act);
    CL_Cpc_SetMotionClip(act, 0x11aU);
    act[0x1df6] = 0U;
    act[0x1da] = 1U;
  } else if (act[0x1da] != 1U) {
    return;
  }
  if (act[0x716] != 0U) {
    CL_Actor_SetState(act, 0U);
  }
}

// 0x00477ae0 FUN_00477ae0 (CL_Enemy_TickInvuln)
// Disassembly: 0x00477ae0..0x00477b2a
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Enemy_TickInvuln(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  const uint16_t inv = rd_u16(act, 0x1e08U);
  if (inv != 0U) {
    wr_u16(act, 0x1e08U, static_cast<uint16_t>(inv - 1U));
    act[0x18a] = 0xffU;
  } else {
    act[0x18a] = 0U;
  }
  if (menu_ref<uint8_t>(0x00ad6384U) != 0U ||
      (act[0x20] == 0U && menu_ref<uint16_t>(0x00ad614cU) != 0U)) {
    act[0x18a] = 0xffU;
  }
}

// ============================================================================
// Enemy Work Pool (0x004ef660, 0x004ef690)
// ============================================================================

// 0x004ef660 FUN_004ef660 (CL_Enemy_AllocWork)
// @verified: emu_ab
// @vita: yes
extern "C" void* CL_CDECL CL_Enemy_AllocWork(void) {
  return CL_VfsPool_Alloc(0x2108U, 1);
}

// 0x004ef690 FUN_004ef690 (CL_Enemy_FreeWork)
// Disassembly: 0x004ef690..0x004ef6e2
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Enemy_FreeWork(void* ptr) {
  if (!ptr) return;
  uint8_t* act = static_cast<uint8_t*>(ptr);
  uint8_t bone_cnt = act[0x71cU]; // 0x004ef699: mov al, byte ptr [ebp+0x71c]
  for (int32_t i = 0; i < static_cast<int32_t>(bone_cnt); ++i) {
    const size_t off = 0x2e4U + static_cast<size_t>(i) * 4U;
    const uint32_t b_h = rd_u32(act, off);
    if (b_h != 0U) { // 0x004ef6ae: test eax, eax; je 0x4ef6bd
      CL_VfsPool_Free(cl_ptr32_decode<void>(b_h), 1); // 0x004ef6b5: call 0x4ef5b0
    }
    wr_u32(act, off, 0U); // 0x004ef6bf: mov dword ptr [esi], 0
    bone_cnt = act[0x71cU]; // 0x004ef6c5: mov al, byte ptr [ebx+0x438]
  }
  CL_VfsPool_Free(ptr, 1); // 0x004ef6d7: call 0x4ef5b0
}

// ============================================================================
// Enemy Actor List / Cleanup / Stage Obj (0x00501df0..0x005029a0)
// ============================================================================

// 0x00502620 FUN_00502620 (CL_Enemy_ResetList)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Enemy_ResetList(void) {
  menu_ref<uint32_t>(0x00ad615cU) = 0U;
  menu_ref<uint16_t>(0x00ad61b8U) = 0U;
  menu_ref<uint32_t>(0x00ad6158U) = 0U;
  menu_ref<uint32_t>(0x00ad6154U) = 0U;
  menu_ref<uint16_t>(0x00ad61bcU) = 0U;
}

// 0x005028f0 FUN_005028f0 (CL_ActorList_Reset)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_ActorList_Reset(void) {
  menu_ref<uint32_t>(0x00ad6168U) = 0U;
  menu_ref<uint32_t>(0x00ad6164U) = 0U;
  menu_ref<uint32_t>(0x00ad6160U) = 0U;
  menu_ref<uint16_t>(0x00ad61b4U) = 0U;
}

// 0x00501e70 FUN_00501e70 (CL_StageSubList_Reset)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_StageSubList_Reset(void) {
  for (int i = 0; i < 2; ++i) {
    menu_ref<uint32_t>(0x00ad6170U + static_cast<uint32_t>(i) * 12U) = 0U;
    menu_ref<uint32_t>(0x00ad6174U + static_cast<uint32_t>(i) * 12U) = 0U;
    menu_ref<uint16_t>(0x00ad6178U + static_cast<uint32_t>(i) * 12U) = 0U;
  }
  menu_ref<uint32_t>(0x00ad616cU) = 0U;
}

// 0x005020c0 FUN_005020c0 (CL_StageObj_ResetList)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_StageObj_ResetList(void) {
  menu_ref<uint32_t>(0x00ad6190U) = 0U;
  menu_ref<uint32_t>(0x00ad618cU) = 0U;
  menu_ref<uint32_t>(0x00ad6188U) = 0U;
  menu_ref<uint16_t>(0x00ad61baU) = 0U;
}

// 0x005029a0 FUN_005029a0 (CL_ActorList_Remove)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_ActorList_Remove(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  const uint32_t act_h  = cl_ptr32_encode(act);
  const uint32_t prev_h = rd_u32(act, 0x08U);
  const uint32_t next_h = rd_u32(act, 0x0cU);
  uint32_t& iter_h = menu_ref<uint32_t>(0x00ad6168U);
  if (iter_h == act_h) iter_h = next_h;

  if (next_h != 0U) {
    uint8_t* next_p = cl_ptr32_decode<uint8_t>(next_h);
    if (prev_h != 0U) {
      wr_u32(cl_ptr32_decode<uint8_t>(prev_h), 0x0cU, next_h);
      if (next_p) wr_u32(next_p, 0x08U, prev_h);
    } else {
      menu_ref<uint32_t>(0x00ad6160U) = next_h;
      if (next_p) wr_u32(next_p, 0x08U, 0U);
    }
  } else if (prev_h != 0U) {
    wr_u32(cl_ptr32_decode<uint8_t>(prev_h), 0x0cU, 0U);
    menu_ref<uint32_t>(0x00ad6164U) = prev_h;
  } else {
    menu_ref<uint32_t>(0x00ad6160U) = 0U;
    menu_ref<uint32_t>(0x00ad6164U) = 0U;
  }
  uint16_t& cnt = menu_ref<uint16_t>(0x00ad61b4U);
  if (cnt > 0U) --cnt;
  uint32_t cur_h = menu_ref<uint32_t>(0x00ad6160U);
  while (cur_h != 0U) {
    uint8_t* a = cl_ptr32_decode<uint8_t>(cur_h);
    if (rd_u32(a, 0x1b4U) == act_h) {
      wr_u32(a, 0x158U, 0U);
      wr_u32(a, 0x1b4U, 0U);
    }
    cur_h = rd_u32(a, 0x0cU);
  }
}

// 0x00506fd0 FUN_00506fd0 (CL_Spawner_UnlinkEnemy)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Spawner_UnlinkEnemy(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  const uint8_t slot = act[0x297];
  if (slot == 0xffU) return;
  uint8_t* sp = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x288U));
  if (sp && slot < 16U) {
    uint64_t free_q = static_cast<uint64_t>(rd_u32(sp, 0x50U)) |
                      (static_cast<uint64_t>(rd_u32(sp, 0x54U)) << 32U);
    free_q = (free_q << 4U) | static_cast<uint64_t>(slot & 0x0fU);
    wr_u32(sp, 0x50U, static_cast<uint32_t>(free_q & 0xffffffffULL));
    wr_u32(sp, 0x54U, static_cast<uint32_t>(free_q >> 32U));
    wr_u32(sp, 0x58U + static_cast<size_t>(slot) * 4U, 0U);
    if (sp[0xac] > 0U) --sp[0xac];
  }
  wr_u32(act, 0x288U, 0U);
  act[0x297] = 0xffU;
}

// 0x00502640 FUN_00502640 (CL_Enemy_CheckCleanup)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Enemy_CheckCleanup(void) {
  uint32_t cur_h = menu_ref<uint32_t>(0x00ad615cU);
  while (cur_h != 0U) {
    uint8_t* act = cl_ptr32_decode<uint8_t>(cur_h);
    const uint32_t next_h = rd_u32(act, 0x0cU);
    const uint16_t timer = rd_u16(act, 0x1dcU);
    if (timer != 0U) {
      wr_u16(act, 0x1dcU, static_cast<uint16_t>(timer - 1U));
    } else if (act[0x1d2] == 0U) {
      const uint32_t prev_h = rd_u32(act, 0x08U);
      if (prev_h != 0U) wr_u32(cl_ptr32_decode<uint8_t>(prev_h), 0x0cU, next_h);
      else menu_ref<uint32_t>(0x00ad615cU) = next_h;
      if (next_h != 0U) wr_u32(cl_ptr32_decode<uint8_t>(next_h), 0x08U, prev_h);
      uint16_t& cnt = menu_ref<uint16_t>(0x00ad61b8U);
      if (cnt > 0U) --cnt;
      CL_Stage_UnbindActorSlot(act);
      // 0x005026a2..0x005026c8: clear any dangling target refs (eax+0x1b4 == act) in active actor list 0x00ad6160
      uint32_t scan_h = menu_ref<uint32_t>(0x00ad6160U);
      while (scan_h != 0U) {
        uint8_t* other = cl_ptr32_decode<uint8_t>(scan_h);
        if (!other) break;
        if (rd_u32(other, 0x1b4U) == cur_h) {
          wr_u32(other, 0x158U, 0U);
          wr_u32(other, 0x1b4U, 0U);
        }
        scan_h = rd_u32(other, 0x0cU);
      }
      CL_Enemy_FreeWork(act);
    }
    cur_h = next_h;
  }
}

// helper: convert radians yaw to signed 8-bit GCS angle byte (256 / 2*pi = 0x5950dc)
static inline uint8_t yaw_rad_to_gcs_byte(float yaw) {
  return static_cast<uint8_t>(static_cast<int32_t>(yaw * 40.7436637878418f));
}

// 0x005026e0 FUN_005026e0 (CL_Enemy_FreeAndDrop)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Enemy_FreeAndDrop(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  CL_FxActor_ClearTrailWork(act);
  CL_Alg_ClearTarget(act);
  const uint32_t h = rd_u32(act, 0U);
  if (h != 0U) CL_Handle_Free(h);
  wr_u32(act, 0U, 0U);
  CL_Stage_UnbindActorSlot(act);
  CL_ActorList_Remove(act);
  const uint8_t drop_id = act[0x1e45];
  if (drop_id != 0U) {
    uint8_t ent12[12] = {};
    wr_i16(ent12, 0U, static_cast<int16_t>(rd_f32(act, 0x750U)));
    wr_i16(ent12, 2U, static_cast<int16_t>(rd_f32(act, 0x754U)));
    wr_i16(ent12, 4U, static_cast<int16_t>(rd_f32(act, 0x758U)));
    wr_u16(ent12, 6U, 0U);
    ent12[8U] = 0U;
    ent12[9U] = 0U;
    ent12[10U] = yaw_rad_to_gcs_byte(rd_f32(act, 0x744U));
    ent12[11U] = 0x07U;
    CL_StageItem_Spawn(ent12, static_cast<int32_t>(drop_id), 0x708U);
    act[0x1e45] = 0U;
  }
  const uint16_t death_ev = rd_u16(act, 0x1e42U);
  CL_Gcs_PostEvent(death_ev);
  wr_u16(act, 0x1e42U, 0U);
  CL_Spawner_UnlinkEnemy(act);

  // Push onto corpse fadeout cleanup list 0x00ad615c (0x5027b3..0x5027e6)
  const uint32_t cur_head = menu_ref<uint32_t>(0x00ad615cU);
  const uint32_t act_h = cl_ptr32_encode(act);
  if (cur_head != 0U) wr_u32(cl_ptr32_decode<uint8_t>(cur_head), 0x08U, act_h);
  wr_u32(act, 0x08U, 0U);
  wr_u32(act, 0x0cU, cur_head);
  wr_u16(act, 0x1dcU, 1U);
  menu_ref<uint16_t>(0x00ad61b8U) = static_cast<uint16_t>(menu_ref<uint16_t>(0x00ad61b8U) + 1U);
  menu_ref<uint32_t>(0x00ad615cU) = act_h;
}

// 0x00501df0 FUN_00501df0 (CL_Enemy_TickAll)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Enemy_TickAll(void) {
  const uint8_t m = menu_ref<uint8_t>(0x00ad2e8cU);
  const uint32_t base_va = (m == 2U) ? 0x00ad617cU : 0x00ad6170U;
  uint32_t cur_h = menu_ref<uint32_t>(base_va);
  uint16_t seq = 0U;
  while (cur_h != 0U) {
    uint8_t* act = cl_ptr32_decode<uint8_t>(cur_h);
    menu_ref<uint32_t>(0x00ad616cU) = rd_u32(act, 0x0cU);
    ++seq;
    wr_u16(act, 4U, seq);
    typedef void (CL_CDECL* TickFn)(void*);
    TickFn fn = reinterpret_cast<TickFn>(cl_ptr32_decode<void>(rd_u32(act, 0x1c4U)));
    if (fn) fn(act);
    cur_h = menu_ref<uint32_t>(0x00ad616cU);
  }
}

// 0x00502090 FUN_00502090 (CL_StageObj_TickAll)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_StageObj_TickAll(void) {
  uint32_t cur_h = menu_ref<uint32_t>(0x00ad6188U);
  while (cur_h != 0U) {
    uint8_t* obj = cl_ptr32_decode<uint8_t>(cur_h);
    menu_ref<uint32_t>(0x00ad6190U) = rd_u32(obj, 0x04U);
    typedef void (CL_CDECL* Fn)(void*);
    Fn fn = reinterpret_cast<Fn>(cl_ptr32_decode<void>(rd_u32(obj, 0x08U)));
    if (fn) fn(obj);
    cur_h = menu_ref<uint32_t>(0x00ad6190U);
  }
}

// 0x005020e0 FUN_005020e0 (CL_StageObj_Alloc)
// @verified: emu_ab
// @vita: yes
extern "C" void* CL_CDECL CL_StageObj_Alloc(uint32_t payload_sz) {
  extern void* CL_CDECL CL_Mem_AllocZeroTracked(uint32_t size, int32_t pool_id);
  uint8_t* obj = static_cast<uint8_t*>(CL_Mem_AllocZeroTracked(payload_sz + 0x10U, 1));
  if (!obj) return nullptr; // 0x5020f4: cmp %edx,%eax; je 0x50213f
  obj[0x0dU] = 0U;
  const uint32_t obj_h = cl_ptr32_encode(obj);
  if (menu_ref<uint32_t>(0x00ad6190U) == 0U) {
    menu_ref<uint32_t>(0x00ad6190U) = obj_h;
  }
  const uint32_t tail_h = menu_ref<uint32_t>(0x00ad618cU);
  if (tail_h != 0U) {
    uint8_t* tail = cl_ptr32_decode<uint8_t>(tail_h);
    wr_u32(obj, 0x00U, tail_h);
    wr_u32(tail, 0x04U, obj_h);
    wr_u32(obj, 0x04U, 0U);
  } else {
    menu_ref<uint32_t>(0x00ad6188U) = obj_h;
    wr_u32(obj, 0x00U, 0U);
    wr_u32(obj, 0x04U, 0U);
  }
  menu_ref<uint16_t>(0x00ad61baU) = static_cast<uint16_t>(menu_ref<uint16_t>(0x00ad61baU) + 1U);
  menu_ref<uint32_t>(0x00ad618cU) = obj_h;
  return obj;
}

// 0x00502140 FUN_00502140 (CL_Enemy_InitActor)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Enemy_InitActor(
    void* actor, void* spawner, int32_t team, const uint8_t* ent) {
  if (!actor) return; // 0x502145: test %ebp,%ebp; je 0x50254b
  uint8_t* act = static_cast<uint8_t*>(actor);
  std::memset(act, 0, 0x2108U);

  wr_u32(act, 0U, CL_Handle_Alloc(act));
  act[0x1e] = 0U;
  act[0x1e13] = 0U;
  const uint32_t seq_idx = menu_ref<uint32_t>(0x00ad613cU);
  act[0x1df0] = static_cast<uint8_t>(seq_idx & 3U);
  menu_ref<uint32_t>(0x00ad613cU) = seq_idx + 1U;
  act[0x1df1] = 1U;
  wr_u16(act, 0x1e5cU, 0xffffU);
  const int16_t s_slot = rd_i16(ent, 6U);
  const uint16_t slot_id = static_cast<uint16_t>(s_slot);
  wr_i16(act, 0x1df2U, s_slot);
  wr_i16(act, 0x1ceU, s_slot);
  act[0x1d5] = 0U;
  act[0x1d2] = 0U;

  uint16_t& uid = menu_ref<uint16_t>(0x00ad613aU);
  ++uid;
  wr_u16(act, 0x1ccU, uid);

  const uint8_t* cpc_slot_s = static_cast<const uint8_t*>(CL_Cpc_GetSlot(slot_id));
  act[0x1e10] = cpc_slot_s ? cpc_slot_s[8] : 0U;
  act[0x20] = static_cast<uint8_t>(team);
  act[0x1c] = static_cast<uint8_t>(team);
  act[0x22] = ent[0x0d];
  act[0x1f] = (team == 0) ? 0x80U : 0x81U;

  uint8_t* p00 = cl_ptr32_decode<uint8_t>(menu_ref<uint32_t>(0x00ad62b8U));
  const uint8_t* st_entry = p00 ? (p00 + ((static_cast<size_t>(slot_id) + 0x377U) << 4)) : nullptr;
  wr_u32(act, 0x1e2cU, st_entry ? cl_ptr32_encode(st_entry) : 0U);

  EnemyDescHost* dh = find_desc_for_slot(slot_id);
  wr_u32(act, 0x1dc8U, cl_ptr32_encode(dh));
  wr_u32(act, 0x1c4U, dh->words[20]);
  wr_u16(act, 0x1e40U, 0U);
  wr_i16(act, 0x1e42U, rd_i16(ent, 8U));
  act[0x1e45] = ent[0x0f];

  const uint8_t* stage_rig = CL_GLOBAL_PTR(uint8_t, g_StageLightRig, 0x00af5f28);
  wr_u32(act, 0x1dc4U, cl_ptr32_encode(stage_rig));
  std::memcpy(act + 0x1ae0U, stage_rig, 0x2e4U);

  CL_Cpc_LoadSlot(s_slot);
  CL_Actor_BindCpcModels(act, s_slot);

  if (st_entry) {
    uint16_t hp = rd_u16(st_entry, 0U);
    uint16_t mhp = rd_u16(st_entry, 2U);
    if (hp == 0U && slot_id >= 0x07U && slot_id <= 0x1fU) {
      hp = 1000U;
      mhp = 1000U;
    }
    wr_u16(act, 0x1e0cU, hp);
    wr_u16(act, 0x1dfeU, 0U);
    wr_u16(act, 0x1e00U, (mhp != 0U) ? mhp : hp);
  } else {
    const uint16_t def_hp = (slot_id >= 0x07U && slot_id <= 0x1fU) ? 1000U : 100U;
    wr_u16(act, 0x1e0cU, def_hp);
    wr_u16(act, 0x1dfeU, 0U);
    wr_u16(act, 0x1e00U, def_hp);
  }

  CL_Actor_ResetCombatFlags(act, static_cast<uint8_t>(team));
  act[0x1e21] = 1U;  // 0x005022e4: unconditional mov byte ptr [ebp+0x1e21], 1
  act[0x1e33] = 2U;  // 0x005022f4: mov byte ptr [ebp+0x1e33], 2
  wr_u32(act, 0x1e28U, cl_ptr32_encode(reinterpret_cast<uint8_t*>(dh) + 0x70U));

  float* pos750 = reinterpret_cast<float*>(act + 0x750U);
  float* fl234  = reinterpret_cast<float*>(act + 0x234U);
  pos750[0] = static_cast<float>(rd_i16(ent, 0U));
  pos750[1] = static_cast<float>(rd_i16(ent, 2U));
  pos750[2] = static_cast<float>(rd_i16(ent, 4U));
  pos750[3] = 1.0f;
  const uint64_t fl_res = CL_Stage_EvalFloor(fl234, pos750);
  if (fl_res != 0ULL && fl234[3] > -static_cast<float>(499) && (slot_id < 0x20U || slot_id > 0x2aU)) {
    pos750[1] = fl234[3];
  }
  std::memcpy(act + 0x1de8U, &fl_res, 8U);
  CL_Vec3_SetLen(fl234, fl234, 1.0f);

  wr_f32(act, 0x740U, 0.0f);
  wr_f32(act, 0x748U, 0.0f);
  wr_f32(act, 0x74cU, 0.0f);
  const float yaw = static_cast<float>(static_cast<int8_t>(ent[0x0c])) * 0.024543693f;
  wr_f32(act, 0x744U, yaw);
  float adj_yaw = yaw - 3.1415927f;
  if (adj_yaw > 3.1415927f) {
    adj_yaw -= 6.2831855f;
  } else if (adj_yaw < -3.1415927f) {
    adj_yaw += 6.2831855f;
  }
  wr_f32(act, 0x1dd4U, yaw);
  wr_f32(act, 0x1e60U, adj_yaw);

  wr_f32(act, 0x112cU, 1.0f);
  wr_f32(act, 0x111cU, 1.0f);
  std::memcpy(act + 0x224U, pos750, 16U);
  wr_f32(act, 0x1120U, 0.0f);
  wr_f32(act, 0x1124U, 0.0f);
  wr_f32(act, 0x1128U, 0.0f);
  wr_f32(act, 0x1110U, 0.0f);
  wr_f32(act, 0x1114U, 0.0f);
  wr_f32(act, 0x1118U, 0.0f);

  if (menu_ref<uint8_t>(0x00ad638cU) != 0U && (act[0x1f] & 1U) != 0U) {
    wr_u16(act, 0x1e46U, static_cast<uint16_t>(rd_u16(act, 0x1e46U) & 0xfffeU));
  }
  if (slot_id == 0x39U || slot_id == 0x44U || slot_id == 0x5dU ||
      slot_id == 0x5eU || slot_id == 0x5fU) {
    CL_Actor_SetHitFlashFlag800(act);
  }
  if (slot_id == 0x1bU) {
    CL_Actor_SetHitFlashFlag400(act);
  }

  CL_Alg_ResetActor(act);
  act[0x2c2] = ent[0x0b];
  std::memcpy(act + 0x264U, pos750, 12U);
  wr_f32(act, 0x270U, yaw);
  wr_f32(act, 0x1ddcU, pos750[1]);

  const uint8_t has_alg = static_cast<uint8_t>((dh->words[0] >> 24U) & 0xffU);
  if (has_alg == 0U) {
    wr_u32(act, 0x28cU, 0U);
    wr_u32(act, 0x2b4U, 0U);
    wr_u32(act, 0x2b0U, 0U);
  } else {
    uint8_t* alg_buf = static_cast<uint8_t*>(CL_Alg_LoadP00(static_cast<int32_t>(slot_id)));
    wr_u32(act, 0x2b0U, cl_ptr32_encode(alg_buf));
    wr_u32(act, 0x2b4U, alg_buf ? rd_u32(alg_buf, 0x0cU) : 0U);
    if (alg_buf) {
      CL_Alg_SetGroup(act, ent[0x0e] & 0x1fU);
    }
    act[0x295] = static_cast<uint8_t>(ent[0x0e] >> 5U);
  }

  CL_Squad_AttachActor(spawner, act);
  CL_Stage_BindActorSlot(act, pos750);
  CL_ActorList_Append(act);
}

// 0x00502040 FUN_00502040 (CL_Actor_LinkSlotTail)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Actor_LinkSlotTail(void* actor_obj, int32_t team) {
  uint8_t* act = static_cast<uint8_t*>(actor_obj);
  const size_t base_off = static_cast<size_t>(team) * 12U;
  const uint32_t act_h = cl_ptr32_encode(act);
  if (menu_ref<uint32_t>(0x00ad616cU) == 0U) {
    menu_ref<uint32_t>(0x00ad616cU) = act_h;
  }
  const uint32_t tail_h = rd_u32(menu_slot_u8(0x00ad6174U), base_off);
  if (tail_h == 0U) {
    wr_u32(menu_slot_u8(0x00ad6170U), base_off, act_h);
    wr_u32(act, 0x08U, 0U);
  } else {
    wr_u32(act, 0x08U, tail_h);
    uint8_t* tail = cl_ptr32_decode<uint8_t>(tail_h);
    if (tail) wr_u32(tail, 0x0cU, act_h);
  }
  wr_u32(act, 0x0cU, 0U);
  act[0x1d7] = static_cast<uint8_t>(team);
  const int16_t cnt = rd_i16(menu_slot_u8(0x00ad6178U), base_off);
  wr_i16(menu_slot_u8(0x00ad6178U), base_off, static_cast<int16_t>(cnt + 1));
  wr_u32(menu_slot_u8(0x00ad6174U), base_off, act_h);
}

// 0x00501f90 FUN_00501f90 (CL_Actor_AllocProjectile)
// @verified: emu_ab
// @vita: yes
extern "C" void* CL_CDECL CL_Actor_AllocProjectile(
    uint32_t owner_h, uint8_t grp, int32_t extra_sz, int32_t team, uint16_t slot_id) {
  extern void* CL_CDECL CL_Mem_AllocZeroTracked(uint32_t size, int32_t bucket);
  extern void  CL_CDECL CL_GameMode_DummyIdle(void);
  uint8_t* act = static_cast<uint8_t*>(
      CL_Mem_AllocZeroTracked(static_cast<uint32_t>(extra_sz + 500), 1));
  if (!act) return nullptr; // 0x501fa7: test %esi,%esi; je 0x50202f
  std::memset(act, 0, 500U);
  act[0x1e] = 1U;
  wr_u32(act, 0x1c4U, cl_ptr32_encode(reinterpret_cast<const void*>(CL_GameMode_DummyIdle)));
  wr_u16(act, 0x1ceU, slot_id);
  const uint16_t next_id = static_cast<uint16_t>(rd_u16(menu_slot_u8(0x00ad6138U), 2U) + 1U);
  wr_u16(menu_slot_u8(0x00ad6138U), 2U, next_id);
  wr_u16(act, 0x1ccU, next_id);
  act[0x1d6] = 0x80U;
  wr_u32(act, 0x1d0U, 7U);
  wr_u32(act, 0x00U, owner_h);
  uint8_t* owner = static_cast<uint8_t*>(CL_Handle_Resolve(owner_h));
  act[0x1ec] = owner ? owner[0x1cc] : 0U;
  act[0x20] = grp;
  act[0x1c] = static_cast<uint8_t>(grp + 2U);
  CL_Actor_LinkSlotTail(act, team);
  return act;
}

// 0x00502550 FUN_00502550 (CL_Enemy_PostSpawnInit)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Enemy_PostSpawnInit(void* actor, uint32_t init_param) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  const uint8_t* dh = cl_ptr32_decode<const uint8_t>(rd_u32(act, 0x1dc8U));
  if (dh && dh[3] == 0U) {
    if (init_param == 0xffU) return;
    const int32_t mode = static_cast<int32_t>(init_param) >> 6U;
    const uint8_t val = static_cast<uint8_t>(init_param & 0x3fU);
    if (mode == 0) {
      CL_Actor_SetState(act, val);
    } else if (mode == 1) {
      act[0x1df9] = val;
      CL_Actor_SetState(act, 0x10U);
    } else if (mode == 2) {
      act[0x1dfb] = val;
      CL_Actor_SetState(act, 0x11U);
    }
  } else {
    CL_Actor_SetState(act, 0U);
    if (init_param != 0U) {
      CL_Alg_SelectState(act, init_param);
    }
  }
}

// 0x005025e0 FUN_005025e0 (CL_Enemy_Spawn)
// @verified: emu_ab
// @vita: yes
extern "C" void* CL_CDECL CL_Enemy_Spawn(void* spawner, int32_t team, const void* ent16) {
  void* mem = CL_Enemy_AllocWork();
  const uint8_t* ent = static_cast<const uint8_t*>(ent16);
  CL_Enemy_InitActor(mem, spawner, team, ent);
  CL_Enemy_PostSpawnInit(mem, ent ? static_cast<uint32_t>(ent[10]) : 0xffU);
  return mem;
}

extern "C" void CL_CDECL CL_Stage_MarkEnemySoundBank(uint32_t slot_id);

// ============================================================================
// Enemy Target Search & Cone Queries (0x005058b0, 0x00505bc0)
// ============================================================================

// 0x005058b0 FUN_005058b0 (CL_Enemy_FindNearestTarget)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Enemy_FindNearestTarget(
    void* actor, float min_range, float max_range, float half_fov) {
  static const int16_t kCellStep_005984a0[10] = {
    0, 16, 1, -16, -16, -1, -1, 16, 16, 0
  };
  uint8_t* act = static_cast<uint8_t*>(actor);
  uint8_t* vis = enemy_vis_u8(0x00b1db90U);
  wr_u32(vis, 0x00U, 0U);
  wr_f32(vis, 0x04U, 3.40282347e+38f);
  wr_u32(vis, 0x08U, 0U);
  wr_f32(vis, 0x0cU, 3.40282347e+38f);
  wr_u32(vis, 0x10U, 0U);
  wr_f32(vis, 0x14U, 3.40282347e+38f);
  wr_u32(vis, 0x18U, 0U);
  wr_f32(vis, 0x1cU, 3.40282347e+38f);

  uint8_t* cell = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x18U));

  const float* ra_ptr = reinterpret_cast<const float*>(cl_ptr32_decode<uint8_t>(rd_u32(act, 0x1e28U)));
  const float r_act = ra_ptr ? ra_ptr[0] : 0.0f;
  const size_t list_off = (act[0x20] == 0U) ? 0x64U : 0x58U;
  float cur_max = max_range;
  int32_t count = 0;

  for (int i = 0; i < 9; ++i) {
      uint32_t cand_h = rd_u32(cell, list_off);
      while (cand_h != 0U) {
        uint8_t* cand = cl_ptr32_decode<uint8_t>(cand_h);
        const uint32_t next_h = rd_u32(cand, 0x14U);
        if (cand != act && rd_i16(cand, 0x1e0cU) > 0 && (cand[0x22] & 0x40U) == 0U) {
          float diff[4];
          CL_Vec4_SubProxy(diff, reinterpret_cast<const float*>(act + 0x750U),
                           reinterpret_cast<const float*>(cand + 0x750U));
          const float* rc_ptr = reinterpret_cast<const float*>(cl_ptr32_decode<uint8_t>(rd_u32(cand, 0x1e28U)));
          float d = CL_Vec3_LengthProxy(diff) - (r_act + (rc_ptr ? rc_ptr[0] : 0.0f));
          if (d < 0.0f) d = 0.0f;
          if (d >= min_range && d < cur_max) {
            bool in_fov = true;
            if (half_fov > 0.0f) {
              float dy = CL_Vec3_Atan2XZ(diff) - rd_f32(act, 0x744U);
              if (dy > 3.1415927f) dy -= 6.2831855f;
              else if (dy < -3.1415927f) dy += 6.2831855f;
              if (CL_Math_Fabs(dy) > half_fov) in_fov = false;
            }
            if (in_fov) {
              const uint32_t cand_enc = cl_ptr32_encode(cand);
              if (rd_f32(vis, 0x0cU) <= d) {
                if (rd_f32(vis, 0x14U) <= d) {
                  wr_u32(vis, 0x18U, cand_enc);
                  wr_f32(vis, 0x1cU, d);
                } else {
                  wr_u32(vis, 0x18U, rd_u32(vis, 0x10U));
                  wr_f32(vis, 0x1cU, rd_f32(vis, 0x14U));
                  wr_u32(vis, 0x10U, cand_enc);
                  wr_f32(vis, 0x14U, d);
                }
              } else if (rd_f32(vis, 0x04U) <= d) {
                wr_u32(vis, 0x18U, rd_u32(vis, 0x10U));
                wr_f32(vis, 0x1cU, rd_f32(vis, 0x14U));
                wr_u32(vis, 0x10U, rd_u32(vis, 0x08U));
                wr_f32(vis, 0x14U, rd_f32(vis, 0x0cU));
                wr_u32(vis, 0x08U, cand_enc);
                wr_f32(vis, 0x0cU, d);
              } else {
                wr_u32(vis, 0x18U, rd_u32(vis, 0x10U));
                wr_f32(vis, 0x1cU, rd_f32(vis, 0x14U));
                wr_u32(vis, 0x10U, rd_u32(vis, 0x08U));
                wr_f32(vis, 0x14U, rd_f32(vis, 0x0cU));
                wr_u32(vis, 0x08U, rd_u32(vis, 0x00U));
                wr_f32(vis, 0x0cU, rd_f32(vis, 0x04U));
                wr_u32(vis, 0x00U, cand_enc);
                wr_f32(vis, 0x04U, d);
              }
              cur_max = rd_f32(vis, 0x1cU);
              ++count;
            }
          }
        }
        cand_h = next_h;
      }
    cell += static_cast<ptrdiff_t>(kCellStep_005984a0[i + 1]) * 0xa0;
  }
  if (count > 4) count = 4;
  return static_cast<uint32_t>(count);
}

// 0x00505bc0 FUN_00505bc0 (CL_Combat_FindTargetInCone)
// @verified: emu_ab
// @vita: yes
extern "C" void* CL_CDECL CL_Combat_FindTargetInCone(
    void* actor, float min_dist, float max_dist, float half_fov, int32_t check_above) {
  uint8_t* src = static_cast<uint8_t*>(actor);
  int32_t count = CL_Actor_FindNearest4Enemies(src, min_dist, max_dist, half_fov, check_above);
  uint8_t* vis = enemy_vis_u8(0x00b1db90U);
  if (CL_GLOBAL_PTR(uint8_t, g_MissionConfigWork, 0x00ad9b30)[0x10U] == 0x18U && count == 0) {
    uint8_t* boss = static_cast<uint8_t*>(CL_Handle_Resolve(menu_ref<uint32_t>(0x00ad6144U)));
    if (boss != nullptr && rd_i16(boss, 0x1e0cU) != 0 && rd_i16(boss, 0x1ceU) == 0x1c) { // 0x505c10: test %edi,%edi; je 0x505cf3
      float diff[4];
      CL_Vec4_SubProxy(diff, reinterpret_cast<const float*>(src + 0x750U),
                       reinterpret_cast<const float*>(boss + 0x750U));
      diff[1] = 0.0f;
      const float* rs = cl_ptr32_decode<const float>(rd_u32(src, 0x1e28U));
      const float* rb = cl_ptr32_decode<const float>(rd_u32(boss, 0x1e28U));
      wr_f32(vis, 4U, CL_Vec3_LengthProxy(diff) - (rb[0] + rs[0]));
      if (0.0f < half_fov) {
        float dyaw = CL_Vec3_Atan2XZ(diff) - rd_f32(src, 0x744U);
        if (dyaw <= 3.1415927f) {
          if (dyaw < -3.1415927f) {
            dyaw = dyaw + 6.2831855f;
          }
        } else {
          dyaw = dyaw - 6.2831855f;
        }
        if (CL_Math_Fabs(dyaw) < half_fov) {
          count = 1;
          wr_u32(vis, 0U, cl_ptr32_encode(boss));
        }
      }
    }
  }
  const uint8_t* src_bone = cl_ptr32_decode<const uint8_t>(
      rd_u32(src, 0x2e4U + static_cast<size_t>(src[0x1e33]) * 4U));
  float src_pt[4];
  CL_TempMat_Load(reinterpret_cast<const float*>(src_bone + 0xc0U));
  CL_Color_UnpackSignedBytesToVec4(src_pt, rd_u32(src, 0x1e30U));
  CL_TempMat_TransformVec3Mat(src_pt, src_pt);
  for (int32_t i = 0; i < count; ++i) {
    uint8_t* cand = cl_ptr32_decode<uint8_t>(rd_u32(vis, static_cast<size_t>(i) * 8U));
    const uint8_t* cand_bone = cl_ptr32_decode<const uint8_t>(
        rd_u32(cand, 0x2e4U + static_cast<size_t>(cand[0x1e33]) * 4U));
    float cand_pt[4];
    CL_TempMat_Load(reinterpret_cast<const float*>(cand_bone + 0xc0U));
    CL_Color_UnpackSignedBytesToVec4(cand_pt, rd_u32(cand, 0x1e30U));
    CL_TempMat_TransformVec3Mat(cand_pt, cand_pt);
    float wall_out[4];
    float wall_params[8] = { 0.0f, 0.0f, 0.0f, -0.1f, 0.0f, 0.0f, 0.0f, 0.0f };
    const uint16_t mask8 = 8U;
    std::memcpy(reinterpret_cast<uint8_t*>(wall_params) + 0x10U, &mask8, 2U);
    if (CL_Stage_CheckWall(wall_out, cand_pt, src_pt, wall_params) == 0 &&
        CL_Stage_CheckWall(wall_out, src_pt, cand_pt, wall_params) == 0) {
      return cand;
    }
  }
  return nullptr;
}

// ============================================================================
// .ALG VM Engine (0x004fd6f0..0x00501ca4)
// ============================================================================

// 0x004fd500 FUN_004fd500 (CL_Enemy_PickAlgBand)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Enemy_PickAlgBand(const uint8_t* hdr, float dist) {
  if (dist < rd_f32(hdr, 4U)) {
    return (dist < rd_f32(hdr, 0U)) ? 0U : 1U;
  }
  return (dist < rd_f32(hdr, 8U)) ? 2U : 3U;
}

// 0x004fd6f0 FUN_004fd6f0 (CL_Alg_ClearTarget)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Alg_ClearTarget(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  uint8_t* tgt = reinterpret_cast<uint8_t*>(CL_Handle_Resolve(rd_u32(act, 0x284U)));
  if (tgt != nullptr) { // 0x4fd706: cmp %ecx,%eax; je 0x4fd71f
    const uint8_t* desc = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x1dc8U));
    // 0x004fd70a..0x004fd714 reads descriptor byte 3 without a null check.
    if (!CL_PORT_GUARD(!desc, "ALG clear target missing descriptor") && desc[0x03] != 0U) {
      --tgt[0x2bb]; // 0x4fd719: dec byte ptr [eax+0x2bb] (unconditional 8-bit dec)
    }
  }
  wr_u32(act, 0x284U, 0U);
}

// 0x004fd960 FUN_004fd960 (CL_Alg_SetGroup)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Alg_SetGroup(void* actor, uint32_t grp_idx) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  const uint8_t* alg = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x2b0U));
  act[0x2bd] = static_cast<uint8_t>(grp_idx);
  const uint8_t* tbl = cl_ptr32_decode<uint8_t>(rd_u32(alg, 0x0cU));
  const uint8_t* hdr = tbl + static_cast<size_t>(grp_idx) * 0x160U;
  wr_u32(act, 0x2b4U, cl_ptr32_encode(hdr));
  act[0x2c6] = hdr[0x2a];
}

// 0x004fd7b0 FUN_004fd7b0 (CL_Alg_PickNextState)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Alg_PickNextState(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  if (g_AlgAllowPick_006029d8 != 0U) {
    const uint8_t forced = act[0x2c7];
    if (forced != 0U) {
      if (act[0x2c8] != 0U) {
        --act[0x2c8];
        if (act[0x2c8] == 0U) act[0x2c7] = 0U;
      }
      uint32_t next_pc = 0U;
      if (forced == 0xffU) {
        CL_Alg_PickNextState(act);
      } else {
        act[0x29a] = act[0x29b];
        act[0x29b] = forced;
        act[0x2c4] = 0U;
        const uint8_t* alg = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x2b0U));
        if (alg) next_pc = rd_u32(alg, 0x10U + static_cast<size_t>(forced) * 4U);
      }
      wr_u32(act, 0x29cU, next_pc);
      const uint32_t vm_fn = cl_ptr32_encode(reinterpret_cast<void*>(&CL_Alg_RunVm));
      wr_u32(act, 0x290U, vm_fn);
      wr_u32(act, 0x28cU, vm_fn);
      return 0U;
    }

    const uint8_t* hdr = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x2b4U));
    if (hdr) {
      const uint8_t end_st = hdr[0x2d];
      if (end_st != 0U && end_st != act[0x29b]) {
        g_AlgAllowPick_006029d8 = 0U;
        CL_Alg_SelectState(act, end_st);
        g_AlgAllowPick_006029d8 = 1U;
      }
    }
    wr_u16(act, 0x1e5cU, 0xffffU);
    uint8_t* prev_tgt = reinterpret_cast<uint8_t*>(CL_Handle_Resolve(rd_u32(act, 0x284U)));
    if (prev_tgt) { // 0x4fd89d: cmp eax,ebx; je 0x4fd8b2
      const uint8_t* desc = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x1dc8U));
      if (desc && desc[3] != 0U) --prev_tgt[0x2bb]; // 0x4fd8ac: dec byte ptr [eax+0x2bb] (unconditional 8-bit dec)
    }
    wr_u32(act, 0x284U, 0U);
    act[0x29b] = 0U;

    const uint32_t r1 = CL_Alg_Rand16();
    uint32_t wait_idx = 0U;
    const uint8_t* p00 = cl_ptr32_decode<uint8_t>(menu_ref<uint32_t>(0x00ad62b8U));
    if (p00) {
      const uint8_t row = p00[0x130U + static_cast<size_t>(menu_ref<uint8_t>(0x00ad9b39U)) * 8U + act[0x295]];
      wait_idx = p00[0x150U + static_cast<size_t>(row) * 0x20U + (r1 & 0x1fU)];
    }
    const uint16_t r2 = CL_Alg_Rand16();
    const uint8_t base_wait = hdr ? hdr[0x30U + wait_idx] : 0U;
    act[0x296] = 0U;
    wr_u16(act, 0x298U, static_cast<uint16_t>((r2 & 0x3fU) + base_wait));
    wr_u32(act, 0x28cU, cl_ptr32_encode(reinterpret_cast<void*>(&CL_Alg_CbWait)));
    wr_u32(act, 0x290U, cl_ptr32_encode(reinterpret_cast<void*>(&CL_Alg_CbPickNext)));
  }
  return 0U;
}

// 0x004fd730 FUN_004fd730 (CL_Alg_SelectState)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Alg_SelectState(void* actor, uint32_t alg_state) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  if (alg_state != 0U) {
    const uint8_t s = static_cast<uint8_t>(alg_state);
    uint32_t next_pc = 0U;
    if (s == 0U) {
      next_pc = 0U;
    } else if (s == 0xffU) {
      CL_Alg_PickNextState(act);
      next_pc = 0U;
    } else {
      act[0x29a] = act[0x29b];
      act[0x29b] = s;
      act[0x2c4] = 0U;
      const uint8_t* alg = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x2b0U));
      if (alg) next_pc = rd_u32(alg, 0x10U + static_cast<size_t>(s) * 4U);
    }
    wr_u32(act, 0x29cU, next_pc);
    const uint32_t vm_fn = cl_ptr32_encode(reinterpret_cast<void*>(&CL_Alg_RunVm));
    wr_u32(act, 0x290U, vm_fn);
    wr_u32(act, 0x28cU, vm_fn);
  }
  typedef void (CL_CDECL* Fn)(void*);
  Fn fn = reinterpret_cast<Fn>(cl_ptr32_decode<void>(rd_u32(act, 0x28cU)));
  if (fn) fn(act);
  return 0U;
}

// --- Authentic .ALG VM Opcode Handlers (table 0x00602bdc[0x00..0x4e]) ------
typedef uint8_t* (CL_CDECL* AlgOpFn)(uint8_t* act, uint8_t* pc);

// helper: shared inline .ALG state-jump pattern across conditional branch opcodes
static inline uint8_t* alg_jump_state(uint8_t* act, uint8_t st) {
  if (st == 0U) return nullptr;
  if (st == 0xffU) {
    CL_Alg_PickNextState(act);
    return nullptr;
  }
  act[0x29a] = act[0x29b];
  act[0x29b] = st;
  act[0x2c4] = 0U;
  const uint8_t* alg = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x2b0U));
  // 0x005000f1..0x00500104 dereferences the ALG table for a state jump.
  if (CL_PORT_GUARD(!alg, "ALG state jump missing table")) return nullptr;
  return cl_ptr32_decode<uint8_t>(rd_u32(alg, 0x10U + static_cast<size_t>(st) * 4U));
}

// 0x004fdd90 (op 0x00, 0x3e) - NOP (2 bytes)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL alg_op_00_nop(uint8_t* /*act*/, uint8_t* pc) {
  return pc + 2U;
}

// 0x004fddc0 (op 0x01) - End state & pick next
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL alg_op_01_end(uint8_t* act, uint8_t* /*pc*/) {
  CL_Alg_PickNextState(act);
  return nullptr;
}

// 0x004fddd0 (op 0x02) - Wait fixed frames (4 bytes)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL alg_op_02_wait(uint8_t* act, uint8_t* pc) {
  wr_u16(act, 0x298U, rd_u16(pc, 2U));
  act[0x296] = 0U;
  wr_u32(act, 0x28cU, cl_ptr32_encode(reinterpret_cast<void*>(&CL_Alg_CbWait)));
  wr_u32(act, 0x29cU, cl_ptr32_encode(pc + 4U));
  g_AlgActionFlag_00b1db40 = 1U;
  return nullptr;
}

// 0x004fe220 (op 0x03) - Set ALG group (2 bytes)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL alg_op_03_set_group(uint8_t* act, uint8_t* pc) {
  CL_Alg_SetGroup(act, pc[1]);
  return pc + 2U;
}

// 0x004fe5e0 (op 0x04) - Seek target to band radius (4 bytes)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL alg_op_04_seek_band(uint8_t* act, uint8_t* pc) {
  if (!CL_Handle_Resolve(rd_u32(act, 0x284U))) { // 0x4fe5f4: test %eax,%eax; je 0x4fe6c1
    CL_Alg_PickNextState(act);
    return nullptr;
  }
  const int32_t band = static_cast<int8_t>(pc[2]);
  const uint8_t* hdr = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x2b4U));
  // 0x004fe61d reads the lower band only when the signed index is positive.
  if (band >= 1 && CL_PORT_GUARD(!hdr, "ALG seek band missing header")) return pc + 4U;
  const float lo = band < 1 ? 0.0f : rd_f32(hdr + (band - 1) * 4, 0U);
  act[0x2b9] = pc[1];
  wr_f32(act, 0x280U, (pc[3] == 0U) ? 3.40282347e+38f : static_cast<float>(pc[3]));
  act[0x296] = 1U;
  const uint16_t r = CL_Alg_Rand16();
  // 0x004fe657..0x004fe680 calls RNG before the upper-band read.
  if (CL_PORT_GUARD(!hdr, "ALG seek band missing header")) return pc + 4U;
  // 0x004fe602 sign-extends the band, including for the upper bound.
  const float hi = rd_f32(hdr + band * 4, 0U);
  wr_u16(act, 0x298U, rd_u16(act, 0x2ceU));
  wr_u32(act, 0x28cU, cl_ptr32_encode(reinterpret_cast<void*>(&CL_Alg_CbSeekTarget)));
  wr_u32(act, 0x29cU, cl_ptr32_encode(pc + 4U));
  wr_f32(act, 0x27cU, (hi - lo) * static_cast<float>(r) * 1.5259022e-05f + lo);
  CL_Alg_CbSeekTarget(act);
  g_AlgActionFlag_00b1db40 = 1U;
  return nullptr;
}

// 0x004ffd20 (op 0x05) - Start special attack (2 bytes)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL alg_op_05_attack(uint8_t* act, uint8_t* pc) {
  g_AlgActionFlag_00b1db40 = 1U;
  act[0x1df9] = pc[1];
  CL_Actor_SetState(act, 0x10U);
  wr_u32(act, 0x29cU, cl_ptr32_encode(pc + 2U));
  act[0x2b8] = 0U;
  act[0x296] = 2U;
  wr_u32(act, 0x28cU, cl_ptr32_encode(reinterpret_cast<void*>(&CL_Alg_CbWaitSpEnd)));
  return nullptr;
}

// 0x004fefe0 (op 0x06) - Move to random point around self or generator (8 bytes)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL alg_op_06_seek_rand_pos(uint8_t* act, uint8_t* pc) {
  const uint8_t* gen = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x288U));
  auto axis_coord = [&](size_t pc_off, size_t gen_ext, size_t gen_org, size_t pos_off, size_t dest_off) -> bool {
    if (pc[pc_off] == 0U) {
      const int16_t r = static_cast<int16_t>(CL_Alg_Rand16());
      // 0x004ff01c/0x004ff06b/0x004ff0ba call RNG before the generator read.
      if (CL_PORT_GUARD(!gen, "ALG random position missing generator")) return false;
      wr_f32(act, dest_off, static_cast<float>(static_cast<int32_t>(r)) * 3.051851e-05f * rd_f32(gen, gen_ext) + rd_f32(gen, gen_org));
      return true;
    }
    const int16_t r = static_cast<int16_t>(CL_Rand16());
    wr_f32(act, dest_off, static_cast<float>(static_cast<int32_t>(r) % static_cast<int32_t>(pc[pc_off])) + rd_f32(act, pos_off));
    return true;
  };
  if (!axis_coord(2U, 0x40U, 0x30U, 0x750U, 0x254U)) return pc + 8U;
  if (!axis_coord(4U, 0x44U, 0x34U, 0x754U, 0x258U)) return pc + 8U;
  if (!axis_coord(6U, 0x48U, 0x38U, 0x758U, 0x25cU)) return pc + 8U;
  const uint8_t* desc = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x1dc8U));
  // 0x004ff0d6..0x004ff0e4 reads descriptor byte 5 unconditionally.
  // Port-only recovery uses the home proximity threshold at 0x004ffb41.
  const float radius = CL_PORT_GUARD(!desc, "ALG random position missing descriptor")
                           ? 1.0f : static_cast<float>(desc[5]);
  wr_f32(act, 0x27cU, radius);
  act[0x296] = 1U;
  act[0x2b9] = pc[1];
  wr_u16(act, 0x298U, rd_u16(act, 0x2ceU));
  wr_u32(act, 0x28cU, cl_ptr32_encode(reinterpret_cast<void*>(&CL_Alg_CbSeekPos)));
  wr_u32(act, 0x29cU, cl_ptr32_encode(pc + 8U));
  CL_Alg_CbSeekPos(act);
  g_AlgActionFlag_00b1db40 = 1U;
  return nullptr;
}

// 0x004ffe50 (op 0x07) - Patrol seek to current act+0x254 (2 bytes)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL alg_op_07_patrol_seek(uint8_t* act, uint8_t* pc) {
  const uint8_t* desc = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x1dc8U));
  // 0x004ffe56..0x004ffe5c reads descriptor byte 5 before changing state.
  // Port-only recovery uses the home seek proximity threshold (0x004ffb41).
  const float radius = CL_PORT_GUARD(!desc, "ALG patrol seek missing descriptor")
                           ? 1.0f : static_cast<float>(desc[5]);
  act[0x296] = 1U;
  wr_f32(act, 0x27cU, radius);
  act[0x2b9] = pc[1];
  wr_u32(act, 0x29cU, cl_ptr32_encode(pc + 2U));
  wr_u16(act, 0x298U, rd_u16(act, 0x2ceU));
  const uint32_t cb = cl_ptr32_encode(reinterpret_cast<void*>(&CL_Alg_CbSeekPos));
  wr_u32(act, 0x28cU, cb);
  wr_u32(act, 0x290U, cb);
  g_AlgActionFlag_00b1db40 = 1U;
  return nullptr;
}

// 0x004fff70 (op 0x08) - Scan for target while moving to act+0x254 (3 bytes)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL alg_op_08_scan_target(uint8_t* act, uint8_t* pc) {
  act[0x296] = 1U;
  wr_u32(act, 0x28cU, cl_ptr32_encode(reinterpret_cast<void*>(&CL_Alg_CbPatrolScan)));
  wr_u32(act, 0x29cU, cl_ptr32_encode(pc + 3U));
  g_AlgActionFlag_00b1db40 = 1U;
  return nullptr;
}

// 0x004fff00 (op 0x09) - Set target yaw byte (2 bytes)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL alg_op_09_set_yaw(uint8_t* act, uint8_t* pc) {
  wr_f32(act, 0x278U, static_cast<float>(static_cast<uint32_t>(pc[1])) * 0.02454369328916073f);
  return pc + 2U;
}

// 0x004fe330 (op 0x0a) - Face target via turn state 1 (2 bytes)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL alg_op_0a_face_target(uint8_t* act, uint8_t* pc) {
  uint8_t* tgt = reinterpret_cast<uint8_t*>(CL_Handle_Resolve(rd_u32(act, 0x284U)));
  if (!tgt) { // 0x4fe348: test %eax,%eax; je 0x4fe3fb
    CL_Alg_PickNextState(act);
    return nullptr;
  }
  float diff[4];
  CL_Vec4_SubProxy(diff, reinterpret_cast<const float*>(act + 0x750U),
                   reinterpret_cast<const float*>(tgt + 0x750U));
  const float yaw = CL_Vec3_Atan2XZ(diff);
  const float tol = static_cast<float>(static_cast<int8_t>(pc[1])) * 0.02454369328916073f;
  if (CL_Alg_YawWithinTol(rd_f32(act, 0x744U), yaw, tol) != 0U) {
    return pc + 2U;
  }
  wr_u16(act, 0x1e5cU, 0xffffU);
  wr_f32(act, 0x1e60U, yaw);
  CL_Actor_SetState(act, 1U);
  wr_u32(act, 0x29cU, cl_ptr32_encode(pc + 2U));
  act[0x296] = 1U;
  wr_u32(act, 0x28cU, cl_ptr32_encode(reinterpret_cast<void*>(&CL_Alg_CbWaitTurn)));
  g_AlgActionFlag_00b1db40 = 1U;
  return nullptr;
}

// 0x005000b0 (op 0x0b) - Unconditional jump to ALG state (2 bytes)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL alg_op_0b_jump(uint8_t* act, uint8_t* pc) {
  return alg_jump_state(act, pc[1]);
}

// 0x00500140 (op 0x0c) - Global flag byte arithmetic at 0x00ad63ae (6 bytes)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL alg_op_0c_flag_add(uint8_t* /*act*/, uint8_t* pc) {
  const uint8_t mode = pc[1];
  int32_t a = rd_i16(pc, 2U);
  int32_t b = rd_i16(pc, 4U);
  if ((mode & 0x10U) != 0U) a = menu_ref<uint8_t>(0x00ad63aeU + static_cast<uint32_t>(a));
  if ((mode & 0x20U) != 0U) b = menu_ref<uint8_t>(0x00ad63aeU + static_cast<uint32_t>(b));
  menu_ref<uint8_t>(0x00ad63aeU + (mode & 0x0fU)) = static_cast<uint8_t>((b + a) & 0xff);
  return pc + 6U;
}

// 0x00500110 (op 0x0d) - Set actor state directly (2 bytes)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL alg_op_0d_set_state(uint8_t* act, uint8_t* pc) {
  g_AlgActionFlag_00b1db40 = 1U;
  CL_Actor_SetState(act, pc[1]);
  return pc + 2U;
}

// 0x005001a0 (op 0x0e) - Enter hit/react state 0x11 (2 bytes)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL alg_op_0e_hit_state(uint8_t* act, uint8_t* pc) {
  g_AlgActionFlag_00b1db40 = 1U;
  act[0x1dfb] = pc[1];
  CL_Actor_SetState(act, 0x11U);
  wr_u32(act, 0x29cU, cl_ptr32_encode(pc + 2U));
  return nullptr;
}

// 0x005001e0 (op 0x0f) - Adjust aggression level act+0x295 in [0..7] (2 bytes)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL alg_op_0f_add_aggro(uint8_t* act, uint8_t* pc) {
  int8_t v = static_cast<int8_t>(static_cast<int8_t>(pc[1]) + static_cast<int8_t>(act[0x295]));
  if (v < 0) v = 0;
  else if (v > 7) v = 7;
  act[0x295] = static_cast<uint8_t>(v);
  return pc + 2U;
}

// 0x005002d0 (op 0x10) - Random branch (CL_Rand16() & 0xfff) < u16(pc+2) (4 bytes)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL alg_op_10_rand_jump(uint8_t* act, uint8_t* pc) {
  if ((static_cast<uint16_t>(CL_Rand16()) & 0x0fffU) < rd_u16(pc, 2U)) {
    return alg_jump_state(act, pc[1]);
  }
  return pc + 4U;
}

// 0x005008d0 (op 0x11) - Angle + XZ distance cone check (6 bytes)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL alg_op_11_cone_jump(uint8_t* act, uint8_t* pc) {
  const uint8_t flags = pc[1];
  uint32_t cond = 0U;
  uint8_t* tgt = reinterpret_cast<uint8_t*>(CL_Handle_Resolve(rd_u32(act, 0x284U)));
  if (tgt) {
    float diff[4];
    float rel = 0.0f;
    if ((flags & 0xfeU) != 0U) {
      CL_Vec4_SubProxy(diff, reinterpret_cast<const float*>(tgt + 0x750U),
                       reinterpret_cast<const float*>(act + 0x750U));
      rel = CL_Vec3_Atan2XZ(diff) - rd_f32(tgt, 0x744U);
    } else {
      CL_Vec4_SubProxy(diff, reinterpret_cast<const float*>(act + 0x750U),
                       reinterpret_cast<const float*>(tgt + 0x750U));
      rel = CL_Vec3_Atan2XZ(diff) - rd_f32(act, 0x744U);
    }
    if (rel > 3.1415927f) rel -= 6.2831855f;
    else if (rel < -3.1415927f) rel += 6.2831855f;
    const int8_t ang_b = static_cast<int8_t>(static_cast<int32_t>(rel * 40.7436637878418f));
    const int32_t abs_ang = (ang_b < 0) ? -static_cast<int32_t>(ang_b) : static_cast<int32_t>(ang_b);
    if (abs_ang < static_cast<int32_t>(pc[2])) {
      if (CL_Vec3_LenXZ(diff) < static_cast<float>(pc[3])) {
        cond = 1U;
      }
    }
  }
  if ((flags & 1U) != 0U) cond = (cond == 0U) ? 1U : 0U;
  if (cond != 0U) return alg_jump_state(act, pc[4]);
  return pc + 6U;
}

// 0x00500230 (op 0x12) - Target height delta check (4 bytes)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL alg_op_12_height_jump(uint8_t* act, uint8_t* pc) {
  uint8_t* tgt = reinterpret_cast<uint8_t*>(CL_Handle_Resolve(rd_u32(act, 0x284U)));
  if (tgt) {
    const int32_t dy = static_cast<int32_t>(rd_f32(tgt, 0x754U) - rd_f32(act, 0x754U));
    const uint32_t lo = rd_u32(pc, 2U);
    const uint32_t hi = rd_u32(pc, 3U);
    if (static_cast<uint32_t>(dy) - lo <= hi - lo) {
      return alg_jump_state(act, pc[1]);
    }
  }
  return pc + 4U;
}

// 0x005003e0 (op 0x13) - Self HP ratio branch (4 bytes)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL alg_op_13_self_hp_jump(uint8_t* act, uint8_t* pc) {
  const uint8_t* st = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x1e2cU));
  // 0x005003e7..0x00500407 reads the descriptor and performs signed division.
  if (CL_PORT_GUARD(st == nullptr, "ALG op 0x13 missing health descriptor")) return pc + 4U;
  const int32_t max_hp = rd_i16(st, 0U);
  if (CL_PORT_GUARD(max_hp == 0, "ALG op 0x13 zero maximum health")) return pc + 4U;
  const int32_t ratio = (static_cast<int32_t>(rd_i16(act, 0x1e0cU)) * 4096) / max_hp;
  const int16_t thresh = rd_i16(pc, 2U);
  const bool hit = (thresh < 0) ? (ratio < -static_cast<int32_t>(thresh))
                                : (ratio > static_cast<int32_t>(thresh));
  return hit ? alg_jump_state(act, pc[1]) : (pc + 4U);
}

// 0x00500490 (op 0x14) - Target HP ratio branch (4 bytes)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL alg_op_14_tgt_hp_jump(uint8_t* act, uint8_t* pc) {
  uint8_t* tgt = reinterpret_cast<uint8_t*>(CL_Handle_Resolve(rd_u32(act, 0x284U)));
  if (!tgt) { // 0x5004a7: test %eax,%eax; je 0x500535
    CL_Alg_PickNextState(act);
    return nullptr;
  }
  const uint8_t* st = cl_ptr32_decode<uint8_t>(rd_u32(tgt, 0x1e2cU));
  // 0x005004af..0x005004ce dereferences the descriptor and divides signed HP.
  if (CL_PORT_GUARD(st == nullptr, "ALG op 0x14 missing health descriptor")) return pc + 4U;
  const int32_t max_hp = rd_i16(st, 0U);
  if (CL_PORT_GUARD(max_hp == 0, "ALG op 0x14 zero maximum health")) return pc + 4U;
  const int32_t ratio = (static_cast<int32_t>(rd_i16(tgt, 0x1e0cU)) * 4096) / max_hp;
  const int16_t thresh = rd_i16(pc, 2U);
  const bool hit = (thresh < 0) ? (ratio < -static_cast<int32_t>(thresh))
                                : (ratio > static_cast<int32_t>(thresh));
  return hit ? alg_jump_state(act, pc[1]) : (pc + 4U);
}

// 0x004ffd90 (op 0x15) - Start chained special attack (4 bytes)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL alg_op_15_attack_chain(uint8_t* act, uint8_t* pc) {
  g_AlgActionFlag_00b1db40 = 1U;
  act[0x1df9] = pc[1];
  CL_Actor_SetState(act, 0x10U);
  wr_u32(act, 0x2a4U, cl_ptr32_encode(pc));
  wr_u32(act, 0x29cU, cl_ptr32_encode(pc + 4U));
  act[0x296] = 2U;
  act[0x2b8] = 0U;
  wr_u32(act, 0x28cU, cl_ptr32_encode(reinterpret_cast<void*>(&CL_Alg_CbWaitSpChain)));
  act[0x18e] = 0U;
  g_AlgActionFlag_00b1db40 = 1U;
  return nullptr;
}

// 0x004fec80 (op 0x16) - Orbit target for fixed frames (4 bytes)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL alg_op_16_orbit(uint8_t* act, uint8_t* pc) {
  if (!CL_Handle_Resolve(rd_u32(act, 0x284U))) { // 0x4fec94: test %eax,%eax; je 0x4fece3
    CL_Alg_PickNextState(act);
    return nullptr;
  }
  act[0x2b9] = static_cast<uint8_t>(static_cast<int8_t>(pc[1]) - 6);
  wr_u16(act, 0x298U, rd_u16(pc, 2U));
  act[0x296] = 1U;
  wr_u32(act, 0x28cU, cl_ptr32_encode(reinterpret_cast<void*>(&CL_Alg_CbOrbitTarget)));
  wr_u32(act, 0x29cU, cl_ptr32_encode(pc + 4U));
  CL_Alg_CbOrbitTarget(act);
  g_AlgActionFlag_00b1db40 = 1U;
  return nullptr;
}

// 0x005012c0 (op 0x17, 0x18) - Branch on target XZ distance < / >= i16(pc+2) (4 bytes)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL alg_op_17_18_dist_jump(uint8_t* act, uint8_t* pc) {
  uint8_t* tgt = reinterpret_cast<uint8_t*>(CL_Handle_Resolve(rd_u32(act, 0x284U)));
  if (!tgt) return pc + 4U; // 0x5012df: test %edi,%edi; je 0x5013ba
  const uint32_t mode = static_cast<uint32_t>(static_cast<uint8_t>(pc[0] - 0x17U));
  float diff[4];
  CL_Vec4_SubProxy(diff, reinterpret_cast<const float*>(tgt + 0x750U),
                   reinterpret_cast<const float*>(act + 0x750U));
  diff[1] = 0.0f;
  const float* rt = reinterpret_cast<const float*>(cl_ptr32_decode<uint8_t>(rd_u32(tgt, 0x1e28U)));
  const float* ra = reinterpret_cast<const float*>(cl_ptr32_decode<uint8_t>(rd_u32(act, 0x1e28U)));
  // 0x0050131a..0x0050132c dereferences both radius descriptors directly.
  if (CL_PORT_GUARD(!rt || !ra, "ALG distance jump missing radius descriptor")) return pc + 4U;
  const float d = CL_Vec3_LengthProxy(diff) - (rt[0] + ra[0]);
  const float thresh = static_cast<float>(rd_i16(pc, 2U));
  // 0x0050133d..0x00501346 tests x87 C0, set for both below and unordered.
  const uint32_t is_less = (d < thresh || std::isunordered(d, thresh)) ? 1U : 0U;
  if ((mode ^ is_less) != 0U) {
    return alg_jump_state(act, pc[1]);
  }
  return pc + 4U;
}

// 0x00500f30 (op 0x19, 0x1a) - Branch on has/no target (2 bytes)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL alg_op_19_1a_has_tgt_jump(uint8_t* act, uint8_t* pc) {
  const void* tgt = CL_Handle_Resolve(rd_u32(act, 0x284U));
  const bool want_null = (pc[0] != 0x19U);
  if (want_null == (tgt == nullptr)) { // 0x500f56: test %eax,%eax; sete %dl; xor %edx,%ecx; je 0x500fb1
    return pc + 2U;
  }
  const uint8_t st = pc[1];
  if (st == 0U) return nullptr;
  if (st == 0xffU) { CL_Alg_PickNextState(act); return nullptr; }
  return alg_jump_state(act, st);
}

// 0x004fee90 (op 0x1b) - Move along relative yaw for frames (6 bytes)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL alg_op_1b_hold_yaw(uint8_t* act, uint8_t* pc) {
  act[0x2b9] = pc[1];
  wr_u16(act, 0x298U, rd_u16(pc, 4U));
  act[0x296] = 1U;
  float yaw = static_cast<float>(static_cast<int8_t>(pc[2])) * 0.02454369328916073f + rd_f32(act, 0x744U);
  if (yaw > 3.1415927f) yaw -= 6.2831855f;
  else if (yaw < -3.1415927f) yaw += 6.2831855f;
  wr_f32(act, 0x278U, yaw);
  wr_u32(act, 0x28cU, cl_ptr32_encode(reinterpret_cast<void*>(&CL_Alg_CbMoveFixedYaw)));
  wr_u32(act, 0x29cU, cl_ptr32_encode(pc + 6U));
  CL_Alg_CbMoveFixedYaw(act);
  g_AlgActionFlag_00b1db40 = 1U;
  return nullptr;
}

// 0x004fee00 (op 0x1c) - Random-duration orbit target (6 bytes)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL alg_op_1c_rand_orbit(uint8_t* act, uint8_t* pc) {
  if (!CL_Handle_Resolve(rd_u32(act, 0x284U))) { // 0x4fee14: test %eax,%eax; je 0x4fee81
    CL_Alg_PickNextState(act);
    return nullptr;
  }
  int8_t mode = static_cast<int8_t>(static_cast<int8_t>(pc[1]) - 6);
  if (mode < 0) mode = static_cast<int8_t>(CL_Alg_Rand16() & 1U);
  act[0x2b9] = static_cast<uint8_t>(mode);
  const uint16_t span = rd_u16(pc, 4U);
  const int16_t base = rd_i16(pc, 2U);
  const uint16_t random = CL_Alg_Rand16();
  // 0x004fee37..0x004fee47 calls the RNG and divides by the unguarded span.
  if (CL_PORT_GUARD(span == 0U, "ALG random orbit zero span")) return pc + 6U;
  const uint16_t extra = static_cast<uint16_t>(random % span);
  act[0x296] = 1U;
  wr_u32(act, 0x28cU, cl_ptr32_encode(reinterpret_cast<void*>(&CL_Alg_CbOrbitTarget)));
  wr_u32(act, 0x29cU, cl_ptr32_encode(pc + 6U));
  wr_u16(act, 0x298U, static_cast<uint16_t>(extra + static_cast<uint16_t>(base)));
  CL_Alg_CbOrbitTarget(act);
  g_AlgActionFlag_00b1db40 = 1U;
  return nullptr;
}

// 0x004fdec0 (op 0x1d) - Wait until target within distance or timer expires (8 bytes)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL alg_op_1d_wait_near(uint8_t* act, uint8_t* pc) {
  act[0x2b9] = pc[1];
  act[0x2ba] = pc[6];
  wr_f32(act, 0x274U, static_cast<float>(rd_u16(pc, 2U)));
  act[0x296] = 0U;
  wr_u16(act, 0x298U, rd_u16(pc, 4U));
  wr_u32(act, 0x28cU, cl_ptr32_encode(reinterpret_cast<void*>(&CL_Alg_CbWatchTarget)));
  wr_u32(act, 0x29cU, cl_ptr32_encode(pc + 8U));
  return nullptr;
}

// 0x004fdda0 (op 0x1e) - Yield 1 frame at current PC
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL alg_op_1e_yield(uint8_t* act, uint8_t* pc) {
  wr_u32(act, 0x29cU, cl_ptr32_encode(pc));
  return nullptr;
}

// 0x004ffa90 (op 0x1f) - Save/return-to/face home anchor act+0x264 (2 bytes)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL alg_op_1f_home_anchor(uint8_t* act, uint8_t* pc) {
  const uint8_t mode = pc[1];
  if (mode == 3U) {
    std::memcpy(act + 0x264U, act + 0x750U, 16U);
    wr_f32(act, 0x270U, rd_f32(act, 0x744U));
    return pc + 2U;
  }
  if (mode == 4U) {
    if (CL_Alg_YawWithinTol(rd_f32(act, 0x744U), rd_f32(act, 0x270U), 0.098174773f) != 0U) {
      return pc + 2U;
    }
    wr_u16(act, 0x1e5cU, 0xffffU);
    wr_f32(act, 0x1e60U, rd_f32(act, 0x270U));
    CL_Actor_SetState(act, 1U);
    act[0x296] = 1U;
    wr_u32(act, 0x28cU, cl_ptr32_encode(reinterpret_cast<void*>(&CL_Alg_CbWaitTurn)));
  } else {
    if (CL_Alg_DistXZSqLt(reinterpret_cast<const float*>(act + 0x750U),
                              reinterpret_cast<const float*>(act + 0x264U), 1.0f) != 0U) {
      return pc + 2U;
    }
    const uint8_t* desc = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x1dc8U));
    // 0x004ffb61..0x004ffb6f reads descriptor byte 5 before copying the anchor.
    // With missing port data, use the home proximity threshold from 0x004ffb41.
    const float radius = CL_PORT_GUARD(!desc, "ALG home seek missing movement descriptor")
                             ? 1.0f : static_cast<float>(desc[5]);
    std::memcpy(act + 0x254U, act + 0x264U, 16U);
    wr_f32(act, 0x27cU, radius);
    act[0x2b9] = mode;
    act[0x296] = 1U;
    wr_u16(act, 0x298U, rd_u16(act, 0x2ceU));
    wr_u32(act, 0x28cU, cl_ptr32_encode(reinterpret_cast<void*>(&CL_Alg_CbSeekPos)));
  }
  g_AlgActionFlag_00b1db40 = 1U;
  wr_u32(act, 0x29cU, cl_ptr32_encode(pc + 2U));
  typedef void (CL_CDECL* Fn)(void*);
  Fn fn = reinterpret_cast<Fn>(cl_ptr32_decode<void>(rd_u32(act, 0x28cU)));
  if (fn) fn(act);
  return nullptr;
}

// 0x004fde10 (op 0x20) - Random wait frames (6 bytes)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL alg_op_20_rand_wait(uint8_t* act, uint8_t* pc) {
  const uint16_t span = rd_u16(pc, 4U);
  const uint16_t random = CL_Alg_Rand16();
  // 0x004fde11..0x004fde24 calls the RNG and divides by the script span.
  if (CL_PORT_GUARD(span == 0U, "ALG random wait zero span")) return pc + 6U;
  const uint16_t r = static_cast<uint16_t>(random % span);
  act[0x296] = 0U;
  wr_u32(act, 0x28cU, cl_ptr32_encode(reinterpret_cast<void*>(&CL_Alg_CbWait)));
  wr_u32(act, 0x29cU, cl_ptr32_encode(pc + 6U));
  wr_u16(act, 0x298U, static_cast<uint16_t>(r + rd_u16(pc, 2U)));
  return nullptr;
}

// 0x004ffc10 (op 0x21) - Offset home anchor pos & yaw (8 bytes)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL alg_op_21_offset_home(uint8_t* act, uint8_t* pc) {
  wr_f32(act, 0x264U, rd_f32(act, 0x264U) + static_cast<float>(rd_i16(pc, 2U)));
  wr_f32(act, 0x268U, rd_f32(act, 0x268U) + static_cast<float>(rd_i16(pc, 4U)));
  wr_f32(act, 0x26cU, rd_f32(act, 0x26cU) + static_cast<float>(rd_i16(pc, 6U)));
  float yaw = rd_f32(act, 0x270U) + static_cast<float>(static_cast<int8_t>(pc[1])) * 0.02454369328916073f;
  if (yaw > 3.1415927f) yaw -= 6.2831855f;
  else if (yaw < -3.1415927f) yaw += 6.2831855f;
  wr_f32(act, 0x270U, yaw);
  return pc + 8U;
}

// 0x005011a0 (op 0x22) - Jump table indexed by act+0x2c2 (2 + pc[1] bytes)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL alg_op_22_switch_2c2(uint8_t* act, uint8_t* pc) {
  if (act[0x2c2] < pc[1]) {
    const uint8_t s = pc[2U + act[0x2c2]];
    if (s == 0xffU) { CL_Alg_PickNextState(act); return nullptr; }
    if (s != 0U) return alg_jump_state(act, s);
  }
  return pc + 2U + pc[1];
}

// 0x00501230 (op 0x23) - Jump table indexed by difficulty DAT_00ad9b40 (2 + pc[1] bytes)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL alg_op_23_switch_diff(uint8_t* act, uint8_t* pc) {
  const uint8_t diff = menu_ref<uint8_t>(0x00ad9b40U);
  if (diff < pc[1]) {
    const uint8_t s = pc[2U + diff];
    if (s == 0xffU) { CL_Alg_PickNextState(act); return nullptr; }
    if (s != 0U) return alg_jump_state(act, s);
  }
  return pc + 2U + pc[1];
}

// 0x004fde50 (op 0x24) - Wait frames indexed by act+0x2c2 (2 + pc[1]*2 bytes)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL alg_op_24_wait_2c2(uint8_t* act, uint8_t* pc) {
  uint8_t* next = pc + 2U + static_cast<size_t>(pc[1]) * 2U;
  if (act[0x2c2] < pc[1]) {
    const uint16_t frames = rd_u16(pc, 2U + static_cast<size_t>(act[0x2c2]) * 2U);
    if (frames != 0U) {
      wr_u32(act, 0x29cU, cl_ptr32_encode(next));
      wr_u16(act, 0x298U, frames);
      act[0x296] = 0U;
      wr_u32(act, 0x28cU, cl_ptr32_encode(reinterpret_cast<void*>(&CL_Alg_CbWait)));
      return nullptr;
    }
  }
  return next;
}

// 0x004feac0 (op 0x25) - Seek target to byte radius (4 bytes)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL alg_op_25_seek_radius(uint8_t* act, uint8_t* pc) {
  if (!CL_Handle_Resolve(rd_u32(act, 0x284U))) { // 0x4fead4: test %eax,%eax; je 0x4feb5d
    CL_Alg_PickNextState(act);
    return nullptr;
  }
  act[0x2b9] = pc[1];
  wr_f32(act, 0x280U, (pc[3] == 0U) ? 3.40282347e+38f : static_cast<float>(pc[3]));
  act[0x296] = 1U;
  wr_u16(act, 0x298U, rd_u16(act, 0x2ceU));
  wr_u32(act, 0x28cU, cl_ptr32_encode(reinterpret_cast<void*>(&CL_Alg_CbSeekTarget)));
  wr_u32(act, 0x29cU, cl_ptr32_encode(pc + 4U));
  wr_f32(act, 0x27cU, static_cast<float>(pc[2]));
  CL_Alg_CbSeekTarget(act);
  g_AlgActionFlag_00b1db40 = 1U;
  return nullptr;
}

// 0x00501760 (op 0x26) - Start stage cutscene (4 bytes)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL alg_op_26_cutscene(uint8_t* /*act*/, uint8_t* pc) {
  CL_StageCutscene_Start(pc[1], pc[2], pc[3]);
  return pc + 4U;
}

// 0x005017b0 (op 0x27) - Set DAT_00683aff (2 bytes)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL alg_op_27_set_683aff(uint8_t* /*act*/, uint8_t* pc) {
  g_AlgCutsceneByte_00683aff = pc[1];
  return pc + 2U;
}

// 0x005013d0 (op 0x28) - Branch on target attacker count tgt+0x2bb (4 bytes)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL alg_op_28_attacker_cnt(uint8_t* act, uint8_t* pc) {
  uint8_t* tgt = reinterpret_cast<uint8_t*>(CL_Handle_Resolve(rd_u32(act, 0x284U)));
  const uint8_t cnt = tgt ? tgt[0x2bb] : 0U;
  const bool cond = (pc[1] == 0U) ? (cnt < pc[2]) : (cnt >= pc[2]);
  if (!cond) return pc + 4U; // 0x50140f: test %eax,%eax; je 0x501462
  if (pc[3] == 0xffU) { CL_Alg_PickNextState(act); return nullptr; }
  return alg_jump_state(act, pc[3]);
}

// 0x004feb70 (op 0x29) - Seek target inside generator radius (2 bytes)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL alg_op_29_seek_gen(uint8_t* act, uint8_t* pc) {
  act[0x2b9] = pc[1];
  act[0x296] = 1U;
  wr_u32(act, 0x28cU, cl_ptr32_encode(reinterpret_cast<void*>(&CL_Alg_CbWallAvoid)));
  wr_u32(act, 0x29cU, cl_ptr32_encode(pc + 2U));
  CL_Alg_CbWallAvoid(act);
  return nullptr;
}

// 0x004ffcc0 (op 0x2a) - Set home anchor absolute pos & yaw (8 bytes)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL alg_op_2a_set_home(uint8_t* act, uint8_t* pc) {
  wr_f32(act, 0x264U, static_cast<float>(rd_i16(pc, 2U)));
  wr_f32(act, 0x268U, static_cast<float>(rd_i16(pc, 4U)));
  wr_f32(act, 0x26cU, static_cast<float>(rd_i16(pc, 6U)));
  wr_f32(act, 0x270U, static_cast<float>(static_cast<int8_t>(pc[1])) * 0.02454369328916073f);
  return pc + 8U;
}

// 0x004ff3b0 (op 0x2b) - Seek absolute world position (8 bytes)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL alg_op_2b_seek_world_pos(uint8_t* act, uint8_t* pc) {
  wr_f32(act, 0x254U, static_cast<float>(rd_i16(pc, 2U)));
  wr_f32(act, 0x258U, static_cast<float>(rd_i16(pc, 4U)));
  wr_f32(act, 0x25cU, static_cast<float>(rd_i16(pc, 6U)));
  const uint8_t* desc = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x1dc8U));
  // 0x004ff3eb..0x004ff43e reads the descriptor and installs the seek.
  // If port data is missing, retain the previous radius and still set up the move.
  if (!CL_PORT_GUARD(!desc, "ALG world seek missing movement descriptor"))
    wr_f32(act, 0x27cU, static_cast<float>(desc[5]));
  act[0x296] = 1U;
  act[0x2b9] = pc[1];
  wr_u16(act, 0x298U, rd_u16(act, 0x2ceU));
  wr_u32(act, 0x28cU, cl_ptr32_encode(reinterpret_cast<void*>(&CL_Alg_CbSeekPos3D)));
  wr_u32(act, 0x29cU, cl_ptr32_encode(pc + 8U));
  CL_Alg_CbSeekPos3D(act);
  g_AlgActionFlag_00b1db40 = 1U;
  return nullptr;
}

// 0x00501740 (op 0x2c) - Save/clear resume PC at act+0x2a0 (2 bytes)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL alg_op_2c_save_resume(uint8_t* act, uint8_t* pc) {
  wr_u32(act, 0x2a0U, (pc[1] != 0U) ? cl_ptr32_encode(pc) : 0U);
  return pc + 2U;
}

// 0x00501470 (op 0x2d) - Branch on global flag byte 0x00ad63ae[pc[2]] != 0 (4 bytes)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL alg_op_2d_flag_jump(uint8_t* act, uint8_t* pc) {
  const uint32_t nz = (menu_ref<uint8_t>(0x00ad63aeU + pc[2]) != 0U) ? 1U : 0U;
  if (nz == static_cast<uint32_t>(pc[1])) return alg_jump_state(act, pc[3]);
  return pc + 4U;
}

// 0x004fe2f0 (op 0x2e) - Conditional set group if self HP ratio > u16(pc+2) (4 bytes)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL alg_op_2e_hp_group(uint8_t* act, uint8_t* pc) {
  const uint8_t* st = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x1e2cU));
  // 0x004fe2f5..0x004fe309 dereferences the descriptor and uses signed idiv.
  if (CL_PORT_GUARD(!st, "ALG HP group missing health descriptor")) return pc + 4U;
  const int32_t max_hp = rd_i16(st, 0U);
  if (CL_PORT_GUARD(max_hp == 0, "ALG HP group zero max HP")) return pc + 4U;
  const int32_t ratio = (static_cast<int32_t>(rd_i16(act, 0x1e0cU)) * 4096) / max_hp;
  if (ratio > static_cast<int32_t>(rd_u16(pc, 2U))) {
    CL_Alg_SetGroup(act, pc[1]);
  }
  return pc + 4U;
}

// 0x00500550 (op 0x2f) - Branch on attack result act+0x2b8 (4 bytes)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL alg_op_2f_atk_result(uint8_t* act, uint8_t* pc) {
  const uint8_t v = act[0x2b8];
  bool cond = false;
  switch (pc[1]) {
    case 0U: cond = (v == 0U); break;
    case 1U: cond = (v == 1U); break;
    case 2U: cond = (v == 2U); break;
    case 3U: cond = ((v & 3U) != 0U); break;
    default: break;
  }
  return cond ? alg_jump_state(act, pc[2]) : (pc + 4U);
}

// 0x005006a0 (op 0x30) - Branch on hit counter act+0x1a4[pc[1]] (6 bytes)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL alg_op_30_hit_cnt(uint8_t* act, uint8_t* pc) {
  const size_t idx = pc[1];
  const int32_t cur = static_cast<int32_t>(rd_u16(act, 0x1a4U + idx * 2U));
  const int32_t thresh = static_cast<int32_t>(rd_u16(pc, 4U));
  const bool cond = (thresh < 0) ? (cur < -thresh) : (cur >= thresh);
  if (cond) {
    wr_u16(act, 0x1a4U + idx * 2U, 0U);
    return alg_jump_state(act, pc[2]);
  }
  return pc + 6U;
}

// 0x004fe240 (op 0x31) - Store local u16 var act+0x2d2[pc[1]] (4 bytes)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL alg_op_31_set_var(uint8_t* act, uint8_t* pc) {
  wr_u16(act, 0x2d2U + static_cast<size_t>(pc[1]) * 2U, rd_u16(pc, 2U));
  return pc + 4U;
}

// 0x00500800 (op 0x32) - Compare local i16 var act+0x2d2[pc[2]] (6 bytes)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL alg_op_32_cmp_var(uint8_t* act, uint8_t* pc) {
  const int32_t lhs = static_cast<int32_t>(rd_i16(act, 0x2d2U + static_cast<size_t>(pc[2]) * 2U));
  const int32_t rhs = static_cast<int32_t>(rd_i16(pc, 4U));
  bool cond = false;
  switch (pc[1]) {
    case 0U: cond = (lhs == rhs); break;
    case 1U: cond = (lhs != rhs); break;
    case 2U: cond = (lhs < rhs); break;
    case 3U: cond = (lhs <= rhs); break;
    case 4U: cond = (lhs > rhs); break;
    case 5U: cond = (lhs >= rhs); break;
    default: break;
  }
  return cond ? alg_jump_state(act, pc[3]) : (pc + 6U);
}

// 0x004fe490 (op 0x33) - Timed face target via turn state 1 (6 bytes)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL alg_op_33_timed_face(uint8_t* act, uint8_t* pc) {
  uint8_t* tgt = reinterpret_cast<uint8_t*>(CL_Handle_Resolve(rd_u32(act, 0x284U)));
  if (!tgt) { // 0x4fe4a8: test %eax,%eax; je 0x4fe56c
    CL_Alg_PickNextState(act);
    return nullptr;
  }
  float diff[4];
  CL_Vec4_SubProxy(diff, reinterpret_cast<const float*>(act + 0x750U),
                   reinterpret_cast<const float*>(tgt + 0x750U));
  const float yaw = CL_Vec3_Atan2XZ(diff);
  const float tol = static_cast<float>(static_cast<int8_t>(pc[1])) * 0.02454369328916073f;
  if (CL_Alg_YawWithinTol(rd_f32(act, 0x744U), yaw, tol) != 0U) {
    return pc + 6U;
  }
  wr_u16(act, 0x1e5cU, 0xffffU);
  wr_f32(act, 0x1e60U, yaw);
  CL_Actor_SetState(act, 1U);
  act[0x296] = 1U;
  wr_u32(act, 0x2a4U, cl_ptr32_encode(pc));
  wr_u16(act, 0x298U, rd_u16(pc, 2U));
  wr_u32(act, 0x29cU, cl_ptr32_encode(pc + 6U));
  wr_u32(act, 0x28cU, cl_ptr32_encode(reinterpret_cast<void*>(&CL_Alg_CbWaitTurnTimeout)));
  g_AlgActionFlag_00b1db40 = 1U;
  return nullptr;
}

// 0x004fff50 (op 0x34) - Clear hit counter act+0x1a4[pc[1]] (2 bytes)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL alg_op_34_clr_hit_cnt(uint8_t* act, uint8_t* pc) {
  wr_u16(act, 0x1a4U + static_cast<size_t>(pc[1]) * 2U, 0U);
  return pc + 2U;
}

// 0x00500750 (op 0x35) - HP decile phase jump (12 bytes)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL alg_op_35_hp_phase(uint8_t* act, uint8_t* pc) {
  const uint8_t* st = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x1e2cU));
  // 0x0050075d..0x0050076d directly reads the descriptor and divides.
  if (CL_PORT_GUARD(st == nullptr, "ALG health phase missing descriptor")) return pc + 12U;
  const uint32_t denom = static_cast<uint32_t>(static_cast<int32_t>(rd_i16(st, 0U)) + 1);
  if (CL_PORT_GUARD(denom == 0U, "ALG health phase zero divisor")) return pc + 12U;
  const uint32_t hp = static_cast<uint32_t>(static_cast<int32_t>(rd_i16(act, 0x1e0cU)));
  const uint8_t phase = static_cast<uint8_t>(9U - ((hp * 10U) / denom));
  if (act[0x2c3] != phase) {
    act[0x2c3] = phase;
  } else if (pc[1] == 0U) {
    return pc + 12U;
  }
  const uint8_t target_st = pc[2U + phase];
  if (target_st == 0U) return pc + 12U;
  return alg_jump_state(act, target_st);
}

// 0x004fe260 (op 0x36) - Mark state uninterruptible act+0x2c4 = act+0x29b (2 bytes)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL alg_op_36_lock_state(uint8_t* act, uint8_t* pc) {
  act[0x2c4] = act[0x29b];
  return pc + 2U;
}

// 0x00500fc0 (op 0x37) - Branch on act+0x1e44 flag (4 bytes)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL alg_op_37_flag_1e44(uint8_t* act, uint8_t* pc) {
  uint32_t v = act[0x1e44];
  if (pc[1] != 0U) v = (v == 0U) ? 1U : 0U;
  if (v != 0U) return pc + 4U;
  return alg_jump_state(act, pc[2]);
}

// 0x00501040 (op 0x38) - Branch on generator live count / slot (4 bytes)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL alg_op_38_gen_check(uint8_t* act, uint8_t* pc) {
  const uint8_t* gen = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x288U));
  const uint8_t arg = pc[2];
  // 0x0050106c..0x005010a2 dereferences the generator only for selectors 0..3.
  if (pc[1] <= 3U && CL_PORT_GUARD(!gen, "ALG generator check missing generator")) return pc + 4U;
  bool cond = false;
  switch (pc[1]) {
    case 0U: cond = (gen[0xac] <= arg); break;
    case 1U: cond = (gen[0xac] >= arg); break;
    case 2U: cond = (rd_u32(gen, 0x58U + static_cast<size_t>(arg) * 4U) != 0U); break;
    case 3U: cond = (rd_u32(gen, 0x58U + static_cast<size_t>(arg) * 4U) == 0U); break;
    default: break;
  }
  return cond ? alg_jump_state(act, pc[3]) : (pc + 4U);
}

// 0x00501120 (op 0x39) - Branch on squad signal act+0x2c5 (6 bytes)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL alg_op_39_signal_jump(uint8_t* act, uint8_t* pc) {
  const uint8_t sig = act[0x2c5];
  const uint8_t target_st = pc[2U + sig];
  if (sig != 0U && pc[1] == 0U) act[0x2c5] = 0U;
  if (target_st == 0U) return pc + 6U;
  return alg_jump_state(act, target_st);
}

// 0x004fe280 (op 0x3a) - Broadcast/send squad signal act+0x2c5 (4 bytes)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL alg_op_3a_send_signal(uint8_t* act, uint8_t* pc) {
  const uint8_t* gen = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x288U));
  // 0x004fe2a3/0x004fe2cd dereference the generator for either selector.
  if (CL_PORT_GUARD(!gen, "ALG send signal missing generator")) return pc + 4U;
  const uint8_t idx = pc[1];
  const uint8_t val = pc[2];
  if (idx == 0xffU) {
    uint32_t rem = gen[0xac];
    size_t off = 0x58U;
    // 0x004fe2b3..0x004fe2c5 scans until the recorded member count is reached.
    while (rem != 0U) {
      // Port-data guard: +0xac is the count byte, not another pointer slot
      // (spawner initialization 0x00506e20); never interpret it as a handle.
      if (CL_PORT_GUARD(off >= 0xacU, "ALG send signal member scan overrun")) break;
      uint8_t* member = cl_ptr32_decode<uint8_t>(rd_u32(gen, off));
      off += 4U;
      if (member) {
        member[0x2c5] = val;
        --rem;
      }
    }
  } else {
    uint8_t* member = cl_ptr32_decode<uint8_t>(rd_u32(gen, 0x58U + static_cast<size_t>(idx) * 4U));
    if (member) member[0x2c5] = val;
  }
  return pc + 4U;
}

// 0x004fe020 (op 0x3b) - Wait for sequence jump (8 bytes)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL alg_op_3b_seq_jump(uint8_t* act, uint8_t* pc) {
  wr_u32(act, 0x2a4U, cl_ptr32_encode(pc));
  wr_u16(act, 0x298U, rd_u16(pc, 6U));
  act[0x296] = 0U;
  wr_u32(act, 0x28cU, cl_ptr32_encode(reinterpret_cast<void*>(&CL_Alg_CbWaitSignal)));
  wr_u32(act, 0x29cU, cl_ptr32_encode(pc + 8U));
  return nullptr;
}

// 0x004ffec0 (op 0x3c) - Set forced next state & count (4 bytes)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL alg_op_3c_force_next(uint8_t* act, uint8_t* pc) {
  act[0x2c8] = pc[1];
  act[0x2c7] = pc[2];
  return pc + 4U;
}

// 0x004ffee0 (op 0x3d) - Set hit-interrupt state act+0x2c6 (2 bytes)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL alg_op_3d_set_hit_st(uint8_t* act, uint8_t* pc) {
  act[0x2c6] = pc[1];
  return pc + 2U;
}

// 0x00501790 (op 0x3f) - Set seek timeout act+0x2ca (4 bytes)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL alg_op_3f_set_2ca(uint8_t* act, uint8_t* pc) {
  wr_u16(act, 0x2caU, rd_u16(pc, 2U));
  return pc + 4U;
}

// 0x00500350 (op 0x40) - Branch on idle timer act+0x2be (4 bytes)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL alg_op_40_timer_jump(uint8_t* act, uint8_t* pc) {
  const uint32_t t = rd_u16(act, 0x2beU);
  const int16_t thresh = rd_i16(pc, 2U);
  const bool cond = (thresh < 0) ? (t < static_cast<uint32_t>(-static_cast<int32_t>(thresh)))
                                 : (t > static_cast<uint32_t>(thresh));
  return cond ? alg_jump_state(act, pc[1]) : (pc + 4U);
}

// 0x00500620 (op 0x41) - Branch on bitmask act+0x197 & pc[2] (4 bytes)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL alg_op_41_mask_197(uint8_t* act, uint8_t* pc) {
  uint8_t match = ((act[0x197] & pc[2]) != 0U) ? 1U : 0U;
  if (pc[1] != 0U) match = (match == 0U) ? 1U : 0U;
  return (match != 0U) ? alg_jump_state(act, pc[3]) : (pc + 4U);
}

// 0x004ff5d0 (op 0x42) - Timed orbit around target with random offset (12 bytes)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL alg_op_42_timed_orbit(uint8_t* act, uint8_t* pc) {
  auto rand_sym = [&](size_t off, float* out) -> bool {
    const uint32_t span = rd_u16(pc, off);
    const uint32_t r = CL_Rand16() & 0xffffU;
    // 0x004ff5e1..0x004ff647 calls RNG before each signed division.
    if (CL_PORT_GUARD(span == 0U, "ALG timed orbit zero span")) return false;
    *out = static_cast<float>(static_cast<int32_t>(r % (span * 2U)) - static_cast<int32_t>(span));
    return true;
  };
  for (size_t i = 0; i < 3U; ++i) {
    float offset;
    if (!rand_sym(2U + i * 2U, &offset)) return pc + 12U;
    wr_f32(act, 0x254U + i * 4U, offset);
  }
  wr_u32(act, 0x2a4U, cl_ptr32_encode(pc));
  wr_u16(act, 0x298U, rd_u16(pc, 8U));
  const uint8_t* desc = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x1dc8U));
  // 0x004ff649..0x004ff678 directly reads descriptor byte +5.
  if (CL_PORT_GUARD(!desc, "ALG timed orbit missing descriptor")) return pc + 12U;
  wr_f32(act, 0x27cU, static_cast<float>(desc[5]));
  act[0x296] = 1U;
  act[0x2b9] = pc[1];
  wr_u32(act, 0x28cU, cl_ptr32_encode(reinterpret_cast<void*>(&CL_Alg_CbStrafePoint)));
  wr_u32(act, 0x29cU, cl_ptr32_encode(pc + 12U));
  CL_Alg_CbStrafePoint(act);
  g_AlgActionFlag_00b1db40 = 1U;
  return nullptr;
}

// 0x005014f0 (op 0x43) - Target acquisition & pause control (2 bytes)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL alg_op_43_target_ctrl(uint8_t* act, uint8_t* pc) {
  auto set_target = [&](uint8_t* new_tgt) {
    CL_Alg_ClearTarget(act);
    if (!new_tgt) return; // 0x5015cd: test %edi,%edi; je 0x501712
    wr_u32(act, 0x284U, rd_u32(new_tgt, 0U));
    const uint8_t* desc = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x1dc8U));
    // 0x00501587/0x0050161e/0x00501705 read descriptor byte 3.
    if (!CL_PORT_GUARD(!desc, "ALG assign target missing descriptor") && desc[3] != 0U) ++new_tgt[0x2bb];
  };
  switch (pc[1]) {
    case 0U: act[0x2bc] = 0U; break;
    case 1U: act[0x2bc] = 1U; break;
    case 2U: {
      uint8_t* p0 = reinterpret_cast<uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_Player0Buf, 0x00ad9f28));
      set_target(p0);
      break;
    }
    case 3U: {
      if (g_AlgInHitEvent_00b1db42 != 0U) {
        uint8_t* att = reinterpret_cast<uint8_t*>(CL_Handle_Resolve(rd_u32(act, 0x158U)));
        if (att && att[0x1e] == 0U) set_target(att);
      }
      break;
    }
    case 4U:
      if (CL_Handle_Resolve(rd_u32(act, 0x284U)) != nullptr) break; // 0x501653: test %eax,%eax; jne 0x501712
      [[fallthrough]];
    case 5U: {
      const uint8_t* hdr = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x2b4U));
      // 0x0050165b..0x00501666 dereferences the ALG header directly.
      if (CL_PORT_GUARD(!hdr, "ALG target acquisition missing header")) return pc + 2U;
      const uint32_t n = CL_Enemy_FindNearestTarget(act, 0.0f, rd_f32(hdr, 0x0cU), -1.0f);
      const uint8_t* vis = enemy_vis_u8(0x00b1db90U);
      for (uint32_t i = 0U; i < n; ++i) {
        uint8_t* cand = cl_ptr32_decode<uint8_t>(rd_u32(vis, static_cast<size_t>(i) * 8U));
        const uint8_t lo = hdr[0x20U + i * 2U];
        const uint8_t hi = hdr[0x21U + i * 2U];
        if (static_cast<uint32_t>(cand[0x2bb]) - lo <= static_cast<uint32_t>(hi) - lo) {
          set_target(cand);
          break;
        }
      }
      break;
    }
    default: break;
  }
  return pc + 2U;
}

// 0x004fff30 (op 0x44) - Set timeout jump state act+0x2d0 & timeout act+0x2ce (4 bytes)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL alg_op_44_set_timeout(uint8_t* act, uint8_t* pc) {
  act[0x2d0] = pc[1];
  wr_u16(act, 0x2ceU, rd_u16(pc, 2U));
  return pc + 4U;
}

// 0x00500b20 (op 0x45) - 3-way directional cone jump (8 bytes)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL alg_op_45_dir_cone_jump(uint8_t* act, uint8_t* pc) {
  const uint8_t flags = pc[1];
  uint32_t sector = 0U;
  uint8_t* tgt = reinterpret_cast<uint8_t*>(CL_Handle_Resolve(rd_u32(act, 0x284U)));
  if (tgt) {
    float diff[4];
    float rel = 0.0f;
    if ((flags & 0xfeU) != 0U) {
      CL_Vec4_SubProxy(diff, reinterpret_cast<const float*>(tgt + 0x750U),
                       reinterpret_cast<const float*>(act + 0x750U));
      rel = CL_Vec3_Atan2XZ(diff) - rd_f32(tgt, 0x744U);
    } else {
      CL_Vec4_SubProxy(diff, reinterpret_cast<const float*>(act + 0x750U),
                       reinterpret_cast<const float*>(tgt + 0x750U));
      rel = CL_Vec3_Atan2XZ(diff) - rd_f32(act, 0x744U);
    }
    if (rel > 3.1415927f) rel -= 6.2831855f;
    else if (rel < -3.1415927f) rel += 6.2831855f;
    if (CL_Vec3_LenXZ(diff) <= static_cast<float>(pc[3])) {
      const int8_t ang_b = static_cast<int8_t>(static_cast<int32_t>(rel * 40.7436637878418f));
      const int32_t abs_ang = (ang_b < 0) ? -static_cast<int32_t>(ang_b) : static_cast<int32_t>(ang_b);
      if (abs_ang <= static_cast<int32_t>(pc[2])) {
        if (abs_ang < static_cast<int32_t>(pc[4])) {
          sector = 2U;
        } else {
          sector = (ang_b <= 0) ? 1U : 3U;
        }
      }
    }
  }
  if ((flags & 1U) != 0U) {
    if (sector == 0U) return alg_jump_state(act, pc[4]);
  } else {
    if (sector != 0U) return alg_jump_state(act, pc[4U + sector]);
  }
  return pc + 8U;
}

// 0x00500de0 (op 0x46) - Branch on distance from home anchor act+0x264 (4 bytes)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL alg_op_46_home_dist_jump(uint8_t* act, uint8_t* pc) {
  (void)CL_Handle_Resolve(rd_u32(act, 0x284U));
  int16_t thresh = rd_i16(pc, 2U);
  bool cond = (thresh < 0);
  if (cond) thresh = static_cast<int16_t>(-thresh);
  const float d = CL_Vec3_DistXZSq(reinterpret_cast<const float*>(act + 0x264U),
                                 reinterpret_cast<const float*>(act + 0x750U));
  if (d < static_cast<float>(static_cast<int32_t>(thresh))) cond = !cond; // 0x500e32: test $0x41,%ah; jne 0x500e40
  if (!cond) return pc + 4U; // 0x500e40: test %ebx,%ebx; je 0x500e9b
  if (pc[1] == 0xffU) { CL_Alg_PickNextState(act); return nullptr; }
  return alg_jump_state(act, pc[1]);
}

// 0x00500180 (op 0x47) - Set invulnerability timer act+0x1e08 (4 bytes)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL alg_op_47_set_invuln(uint8_t* act, uint8_t* pc) {
  wr_u16(act, 0x1e08U, rd_u16(pc, 2U));
  return pc + 4U;
}

// 0x00500eb0 (op 0x48) - Branch on DAT_00ad2e91 == 1 (4 bytes)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL alg_op_48_flag_ad2e91(uint8_t* act, uint8_t* pc) {
  uint32_t v = (menu_ref<uint8_t>(0x00ad2e91U) == 1U) ? 1U : 0U;
  if (pc[1] != 0U) v = (v == 0U) ? 1U : 0U;
  return (v != 0U) ? alg_jump_state(act, pc[2]) : (pc + 4U);
}

// 0x005017d0 (op 0x49) - Enter dodge/dash state 8 (2 bytes)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL alg_op_49_dodge(uint8_t* act, uint8_t* pc) {
  g_AlgActionFlag_00b1db40 = 1U;
  const uint8_t dir = pc[1];
  act[0x1e1d] = dir;
  act[0x1e1c] = static_cast<uint8_t>(static_cast<uint8_t>(dir + 0x20U) >> 6U);
  CL_Actor_SetState(act, 8U);
  wr_u32(act, 0x29cU, cl_ptr32_encode(pc + 2U));
  act[0x296] = 1U;
  wr_u32(act, 0x28cU, cl_ptr32_encode(reinterpret_cast<void*>(&CL_Alg_CbWaitState8)));
  return nullptr;
}

// 0x00501850 (op 0x4a) - Move generator origin to act+0x750 + offset (8 bytes)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL alg_op_4a_move_gen(uint8_t* act, uint8_t* pc) {
  uint8_t* gen = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x288U));
  // 0x00501856..0x00501879 writes through the generator unconditionally.
  if (CL_PORT_GUARD(!gen, "ALG move generator missing generator")) return pc + 8U;
  std::memcpy(gen + 0x00U, act + 0x750U, 16U);
  wr_f32(gen, 0x00U, rd_f32(gen, 0x00U) + static_cast<float>(rd_i16(pc, 2U)));
  wr_f32(gen, 0x04U, rd_f32(gen, 0x04U) + static_cast<float>(rd_i16(pc, 4U)));
  wr_f32(gen, 0x08U, rd_f32(gen, 0x08U) + static_cast<float>(rd_i16(pc, 6U)));
  std::memcpy(gen + 0x10U, gen + 0x00U, 16U);
  std::memcpy(gen + 0x30U, gen + 0x00U, 16U);
  return pc + 8U;
}

// 0x005018f0 (op 0x4b) - Mask/set actor flags byte act+0x22 (4 bytes)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL alg_op_4b_flag_22(uint8_t* act, uint8_t* pc) {
  uint8_t v = static_cast<uint8_t>(act[0x22] & pc[2]);
  act[0x22] = v;
  if (pc[1] != 0U) {
    act[0x22] = static_cast<uint8_t>(v | pc[2]);
  }
  return pc + 4U;
}

// 0x004fe0e0 (op 0x4c) - Wait while DAT_00ad6384 != 0 (4 bytes)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL alg_op_4c_wait_ad6384(uint8_t* act, uint8_t* pc) {
  if (menu_ref<uint8_t>(0x00ad6384U) == 0U) return pc + 4U;
  act[0x296] = 0U;
  wr_u32(act, 0x28cU, cl_ptr32_encode(reinterpret_cast<void*>(&CL_Alg_CbWaitCutscene)));
  wr_u16(act, 0x298U, rd_u16(pc, 2U));
  wr_u32(act, 0x29cU, cl_ptr32_encode(pc + 4U));
  return nullptr;
}

// 0x00501920 (op 0x4d) - Self-despawn / die (2 bytes)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL alg_op_4d_despawn(uint8_t* act, uint8_t* pc) {
  const uint8_t mode = pc[1];
  wr_u16(act, 0x1e42U, 0U);
  act[0x1e45] = 0U;
  if (mode == 1U) {
    act[0x1dfb] = 6U;
    CL_Actor_SetState(act, 0x11U);
  } else if (mode == 2U) {
    act[0x1dfb] = 6U;
    CL_Actor_SetState(act, 0x11U);
    act[0x1e48] = 0U;
  } else {
    CL_Enemy_FreeAndDrop(act);
  }
  wr_u32(act, 0x2b0U, 0U);
  return nullptr;
}

// 0x004fe190 (op 0x4e) - Wait until act+0x1df6 == pc[1] (2 bytes)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL alg_op_4e_wait_1df6(uint8_t* act, uint8_t* pc) {
  const uint32_t is_one = (act[0x1df6] == 1U) ? 1U : 0U;
  const uint32_t want = static_cast<uint32_t>(pc[1]);
  if ((is_one ^ want) == 0U) return pc + 2U;
  wr_u32(act, 0x2a4U, cl_ptr32_encode(pc));
  wr_u32(act, 0x29cU, cl_ptr32_encode(pc + 2U));
  wr_u16(act, 0x298U, static_cast<uint16_t>(pc[1]));
  act[0x296] = 0U;
  wr_u32(act, 0x28cU, cl_ptr32_encode(reinterpret_cast<void*>(&CL_Alg_CbWaitAirFlag)));
  return nullptr;
}

// 0x00602bdc - Complete 79-entry .ALG opcode dispatch table (op 0x00..0x4e)
static const AlgOpFn kAlgOpTable_00602bdc[0x4f] = {
  alg_op_00_nop,            // 0x00 -> 0x004fdd90
  alg_op_01_end,            // 0x01 -> 0x004fddc0
  alg_op_02_wait,           // 0x02 -> 0x004fddd0
  alg_op_03_set_group,      // 0x03 -> 0x004fe220
  alg_op_04_seek_band,      // 0x04 -> 0x004fe5e0
  alg_op_05_attack,         // 0x05 -> 0x004ffd20
  alg_op_06_seek_rand_pos,  // 0x06 -> 0x004fefe0
  alg_op_07_patrol_seek,    // 0x07 -> 0x004ffe50
  alg_op_08_scan_target,    // 0x08 -> 0x004fff70
  alg_op_09_set_yaw,        // 0x09 -> 0x004fff00
  alg_op_0a_face_target,    // 0x0a -> 0x004fe330
  alg_op_0b_jump,           // 0x0b -> 0x005000b0
  alg_op_0c_flag_add,       // 0x0c -> 0x00500140
  alg_op_0d_set_state,      // 0x0d -> 0x00500110
  alg_op_0e_hit_state,      // 0x0e -> 0x005001a0
  alg_op_0f_add_aggro,      // 0x0f -> 0x005001e0
  alg_op_10_rand_jump,      // 0x10 -> 0x005002d0
  alg_op_11_cone_jump,      // 0x11 -> 0x005008d0
  alg_op_12_height_jump,    // 0x12 -> 0x00500230
  alg_op_13_self_hp_jump,   // 0x13 -> 0x005003e0
  alg_op_14_tgt_hp_jump,    // 0x14 -> 0x00500490
  alg_op_15_attack_chain,   // 0x15 -> 0x004ffd90
  alg_op_16_orbit,          // 0x16 -> 0x004fec80
  alg_op_17_18_dist_jump,   // 0x17 -> 0x005012c0
  alg_op_17_18_dist_jump,   // 0x18 -> 0x005012c0
  alg_op_19_1a_has_tgt_jump,// 0x19 -> 0x00500f30
  alg_op_19_1a_has_tgt_jump,// 0x1a -> 0x00500f30
  alg_op_1b_hold_yaw,       // 0x1b -> 0x004fee90
  alg_op_1c_rand_orbit,     // 0x1c -> 0x004fee00
  alg_op_1d_wait_near,      // 0x1d -> 0x004fdec0
  alg_op_1e_yield,          // 0x1e -> 0x004fdda0
  alg_op_1f_home_anchor,    // 0x1f -> 0x004ffa90
  alg_op_20_rand_wait,      // 0x20 -> 0x004fde10
  alg_op_21_offset_home,    // 0x21 -> 0x004ffc10
  alg_op_22_switch_2c2,     // 0x22 -> 0x005011a0
  alg_op_23_switch_diff,    // 0x23 -> 0x00501230
  alg_op_24_wait_2c2,       // 0x24 -> 0x004fde50
  alg_op_25_seek_radius,    // 0x25 -> 0x004feac0
  alg_op_26_cutscene,       // 0x26 -> 0x00501760
  alg_op_27_set_683aff,     // 0x27 -> 0x005017b0
  alg_op_28_attacker_cnt,   // 0x28 -> 0x005013d0
  alg_op_29_seek_gen,       // 0x29 -> 0x004feb70
  alg_op_2a_set_home,       // 0x2a -> 0x004ffcc0
  alg_op_2b_seek_world_pos, // 0x2b -> 0x004ff3b0
  alg_op_2c_save_resume,    // 0x2c -> 0x00501740
  alg_op_2d_flag_jump,      // 0x2d -> 0x00501470
  alg_op_2e_hp_group,       // 0x2e -> 0x004fe2f0
  alg_op_2f_atk_result,     // 0x2f -> 0x00500550
  alg_op_30_hit_cnt,        // 0x30 -> 0x005006a0
  alg_op_31_set_var,        // 0x31 -> 0x004fe240
  alg_op_32_cmp_var,        // 0x32 -> 0x00500800
  alg_op_33_timed_face,     // 0x33 -> 0x004fe490
  alg_op_34_clr_hit_cnt,    // 0x34 -> 0x004fff50
  alg_op_35_hp_phase,       // 0x35 -> 0x00500750
  alg_op_36_lock_state,     // 0x36 -> 0x004fe260
  alg_op_37_flag_1e44,      // 0x37 -> 0x00500fc0
  alg_op_38_gen_check,      // 0x38 -> 0x00501040
  alg_op_39_signal_jump,    // 0x39 -> 0x00501120
  alg_op_3a_send_signal,    // 0x3a -> 0x004fe280
  alg_op_3b_seq_jump,       // 0x3b -> 0x004fe020
  alg_op_3c_force_next,     // 0x3c -> 0x004ffec0
  alg_op_3d_set_hit_st,     // 0x3d -> 0x004ffee0
  alg_op_00_nop,            // 0x3e -> 0x004fdd90
  alg_op_3f_set_2ca,        // 0x3f -> 0x00501790
  alg_op_40_timer_jump,     // 0x40 -> 0x00500350
  alg_op_41_mask_197,       // 0x41 -> 0x00500620
  alg_op_42_timed_orbit,    // 0x42 -> 0x004ff5d0
  alg_op_43_target_ctrl,    // 0x43 -> 0x005014f0
  alg_op_44_set_timeout,    // 0x44 -> 0x004fff30
  alg_op_45_dir_cone_jump,  // 0x45 -> 0x00500b20
  alg_op_46_home_dist_jump, // 0x46 -> 0x00500de0
  alg_op_47_set_invuln,     // 0x47 -> 0x00500180
  alg_op_48_flag_ad2e91,    // 0x48 -> 0x00500eb0
  alg_op_49_dodge,          // 0x49 -> 0x005017d0
  alg_op_4a_move_gen,       // 0x4a -> 0x00501850
  alg_op_4b_flag_22,        // 0x4b -> 0x005018f0
  alg_op_4c_wait_ad6384,    // 0x4c -> 0x004fe0e0
  alg_op_4d_despawn,        // 0x4d -> 0x00501920
  alg_op_4e_wait_1df6,      // 0x4e -> 0x004fe190
};

// 0x005019c0 FUN_005019c0 (CL_Alg_RunVm)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Alg_RunVm(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  uint8_t* pc = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x29cU));
  if (CL_PORT_GUARD(pc == nullptr, "ALG VM received a null script pointer")) return;
  do { // 0x005019cb..0x005019dd: dispatch until the handler returns null.
    const uint8_t op = pc[0];
    if (CL_PORT_GUARD(op >= 0x4fU, "ALG VM opcode outside translated dispatch table")) return;
    pc = kAlgOpTable_00602bdc[op](act, pc);
  } while (pc != nullptr);
}

// 0x00501ba0 FUN_00501ba0 (CL_Alg_ResumeOrPick)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Alg_ResumeOrPick(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  const uint32_t saved = rd_u32(act, 0x2a0U);
  if (saved == 0U) {
    CL_Alg_PickNextState(act);
    return;
  }
  wr_u32(act, 0x29cU, saved);
  wr_u32(act, 0x2a0U, 0U);
  const uint32_t vm_fn = cl_ptr32_encode(reinterpret_cast<void*>(&CL_Alg_RunVm));
  wr_u32(act, 0x290U, vm_fn);
  wr_u32(act, 0x28cU, vm_fn);
}

// 0x00501be0 FUN_00501be0 (CL_Alg_RunInterruptState)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Alg_RunInterruptState(void* actor, uint8_t alg_state) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  const uint32_t saved_pc = rd_u32(act, 0x29cU);
  const uint8_t saved_prev = act[0x29a];
  const uint32_t saved_28c = rd_u32(act, 0x28cU);
  const uint32_t saved_290 = rd_u32(act, 0x290U);
  g_AlgActionFlag_00b1db40 = 0U;
  uint32_t next_pc = 0U;
  if (alg_state == 0U) {
    next_pc = 0U;
  } else if (alg_state == 0xffU) {
    CL_Alg_PickNextState(act);
    next_pc = 0U;
  } else {
    act[0x29a] = act[0x29b];
    act[0x29b] = alg_state;
    act[0x2c4] = 0U;
    const uint8_t* alg = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x2b0U));
    if (alg) next_pc = rd_u32(alg, 0x10U + static_cast<size_t>(alg_state) * 4U);
  }
  wr_u32(act, 0x29cU, next_pc);
  const uint32_t vm_fn = cl_ptr32_encode(reinterpret_cast<void*>(&CL_Alg_RunVm));
  wr_u32(act, 0x290U, vm_fn);
  wr_u32(act, 0x28cU, vm_fn);
  CL_Alg_RunVm(act);
  if (g_AlgActionFlag_00b1db40 == 0U) {
    act[0x29b] = saved_prev;
    wr_u32(act, 0x28cU, saved_28c);
    wr_u32(act, 0x290U, saved_290);
    wr_u32(act, 0x29cU, saved_pc);
  }
}

// 0x005019f0 FUN_005019f0 (CL_Alg_OnHitEvent)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_Alg_OnHitEvent(void* actor, uint16_t allow_pick) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  g_AlgAllowPick_006029d8 = allow_pick;
  g_AlgActionFlag_00b1db40 = 0U;
  g_AlgInHitEvent_00b1db42 = 1U;
  auto retarget_attacker = [&]() {
    uint8_t* att = reinterpret_cast<uint8_t*>(CL_Handle_Resolve(rd_u32(act, 0x158U)));
    if (att && att[0x1e] == 0U) {
      CL_Alg_ClearTarget(act);
      wr_u32(act, 0x284U, rd_u32(att, 0U));
      const uint8_t* desc = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x1dc8U));
      if (desc && desc[3] != 0U) ++att[0x2bb];
    }
  };
  if (rd_u32(act, 0x2b0U) == 0U) {
    retarget_attacker();
  } else {
    wr_u16(act, 0x2beU, 0U);
    const uint8_t* hdr = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x2b4U));
    if (rd_i16(act, 0x1e0cU) < 1) {
      if (hdr && hdr[0x2b] != 0U) {
        CL_Alg_RunInterruptState(act, hdr[0x2b]);
        g_AlgInHitEvent_00b1db42 = 0U;
        return static_cast<int32_t>(g_AlgActionFlag_00b1db40);
      }
    } else if (act[0x2c4] == 0U) {
      if (act[0x2c6] != 0U) {
        CL_Alg_RunInterruptState(act, act[0x2c6]);
        g_AlgInHitEvent_00b1db42 = 0U;
        return static_cast<int32_t>(g_AlgActionFlag_00b1db40);
      }
      if (hdr && (static_cast<uint16_t>(CL_Rand16()) & 0x0fffU) < rd_u16(hdr, 0x28U)) {
        retarget_attacker();
      }
      CL_Alg_ResumeOrPick(act);
      g_AlgInHitEvent_00b1db42 = 0U;
      return static_cast<int32_t>(g_AlgActionFlag_00b1db40);
    }
  }
  g_AlgInHitEvent_00b1db42 = 0U;
  return 0;
}

// 0x00501cb0 FUN_00501cb0 (CL_Alg_ResetActor)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Alg_ResetActor(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  act[0x2bc] = 0U;
  wr_u32(act, 0x284U, 0U);
  wr_u32(act, 0x2a0U, 0U);
  act[0x2d0] = 0U;
  act[0x2bb] = 0U;
  wr_u16(act, 0x298U, 0U);
  const uint32_t pick_fn = cl_ptr32_encode(reinterpret_cast<void*>(&CL_Alg_CbPickNext));
  wr_u32(act, 0x290U, pick_fn);
  wr_u32(act, 0x28cU, pick_fn);
  act[0x2c3] = 0U;
  wr_u16(act, 0x2caU, 0xf0U);
  wr_f32(act, 0x2a8U, 999.0f);
  wr_u32(act, 0x2acU, 0U);
  act[0x2c6] = 0U;
}

// 0x00501d20 FUN_00501d20 (CL_Enemy_AiStep)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Enemy_AiStep(void* actor) {
  static const uint8_t kActiveMask[18] = {
    1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0
  };
  if (menu_ref<uint8_t>(0x00ad2e8cU) != 0U) return;
  uint8_t* act = static_cast<uint8_t*>(actor);
  if (rd_u32(act, 0x2b0U) == 0U || act[0x2cc] != 0U || rd_i16(act, 0x1e0cU) == 0) return;

  const uint16_t timer = rd_u16(act, 0x2beU);
  if (timer != 0xffffU) wr_u16(act, 0x2beU, static_cast<uint16_t>(timer + 1U));
  const uint8_t state = act[0x1df7];
  if (state < 18U && kActiveMask[state] != 0U) {
    g_AlgAllowPick_006029d8 = 1U;
    g_AlgActionFlag_00b1db40 = 0U;
    typedef void (CL_CDECL* Fn)(void*);
    Fn fn = reinterpret_cast<Fn>(cl_ptr32_decode<void>(rd_u32(act, 0x28cU)));
    if (fn) fn(act);
  }
}

// ============================================================================
// Shared Enemy AI Tick & Combat Damage/Hit/Death (0x004779b0..0x004797c0)
// ============================================================================

// 0x0047ed40 FUN_0047ed40 (CL_Enemy_TickOrbDrop_0047ed40)
// Disassembly: 0x0047ed40..0x0047ef47
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Enemy_TickOrbDrop_0047ed40(void* actor, uint32_t interval) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  if (act[0x1e48] == 0U) return;
  if (menu_ref<uint8_t>(0x00ad9b3eU) == 1U) {
    wr_u32(act, 0x1e4cU, 0U);
    act[0x1e48] = 0U;
  }
  const uint16_t timer = rd_u16(act, 0x1e4aU);
  if (timer != 0U) {
    wr_u16(act, 0x1e4aU, static_cast<uint16_t>(timer - 1U));
    return;
  }
  if (rd_u32(act, 0x1e4cU) == 0U) {
    act[0x1e48] = 0U;
    return;
  }
  wr_u16(act, 0x1e4aU, static_cast<uint16_t>(interval));
  int32_t kind = 0;
  int32_t sub_val = 0;
  if (act[0x1e49] != 0U) {
    kind = 3;
    const uint32_t r = CL_Rand16() & 0xfffU;
    const uint8_t* p00 = cl_ptr32_decode<const uint8_t>(menu_ref<uint32_t>(0x00ad62b8U));
    const uint8_t* tbl = cl_ptr32_decode<const uint8_t>(rd_u32(p00, 0x38U));
    if (r < 0xc00U) {
      const int32_t thresh = static_cast<int32_t>(rd_i16(tbl, 0x8eU));
      if (static_cast<int32_t>(rd_u32(act, 0x1e4cU)) >= thresh) kind = 4;
    } else {
      const int32_t thresh = static_cast<int32_t>(rd_i16(tbl, 0x6eU));
      if (static_cast<int32_t>(rd_u32(act, 0x1e4cU)) >= thresh) {
        kind = 3;
      } else {
        wr_u32(act, 0x1e4cU, static_cast<uint32_t>(thresh));
      }
    }
    const uint8_t* p00b = cl_ptr32_decode<const uint8_t>(menu_ref<uint32_t>(0x00ad62b8U));
    const uint8_t* tblb = cl_ptr32_decode<const uint8_t>(rd_u32(p00b, 0x38U));
    sub_val = static_cast<int32_t>(rd_i16(tblb, static_cast<size_t>(kind << 5) + 0x0eU));
  } else {
    kind = 1;
    const uint32_t r = CL_Rand16() & 0xfffU;
    const uint8_t* p00 = cl_ptr32_decode<const uint8_t>(menu_ref<uint32_t>(0x00ad62b8U));
    const uint8_t* tbl = cl_ptr32_decode<const uint8_t>(rd_u32(p00, 0x38U));
    if (r < 0xc00U) {
      const int32_t thresh = static_cast<int32_t>(rd_i16(tbl, 0x4cU));
      if (static_cast<int32_t>(rd_u32(act, 0x1e4cU)) >= thresh) kind = 2;
    } else {
      const int32_t thresh = static_cast<int32_t>(rd_i16(tbl, 0x2cU));
      if (static_cast<int32_t>(rd_u32(act, 0x1e4cU)) >= thresh) {
        kind = 1;
      } else {
        wr_u32(act, 0x1e4cU, static_cast<uint32_t>(thresh));
      }
    }
    const uint8_t* p00b = cl_ptr32_decode<const uint8_t>(menu_ref<uint32_t>(0x00ad62b8U));
    const uint8_t* tblb = cl_ptr32_decode<const uint8_t>(rd_u32(p00b, 0x38U));
    sub_val = static_cast<int32_t>(rd_i16(tblb, static_cast<size_t>(kind << 5) + 0x0cU));
  }
  wr_u32(act, 0x1e4cU, static_cast<uint32_t>(static_cast<int32_t>(rd_u32(act, 0x1e4cU)) - sub_val));
  const uint32_t nbones = static_cast<uint32_t>(act[0x71c]);
  uint32_t idx = (CL_Alg_Rand16() & 0xffU) % nbones;
  uint32_t tries = nbones;
  float dir[4];
  CL_Fx_RandVec3Range(dir, 1.0f);
  dir[3] = 0.0f;
  const uint8_t* bone = cl_ptr32_decode<const uint8_t>(rd_u32(act, 0x2e4U + idx * 4U));
  while (rd_u32(bone, 0x6e0U) == 0U) {
    ++idx;
    if (idx >= nbones) idx = 0U;
    --tries;
    if (tries == 0U) {
      CL_SoulOrb_Spawn(reinterpret_cast<const float*>(act + 0x750U), dir, kind);
      return;
    }
    bone = cl_ptr32_decode<const uint8_t>(rd_u32(act, 0x2e4U + idx * 4U));
  }
  CL_SoulOrb_Spawn(reinterpret_cast<const float*>(bone + 0xf0U), dir, kind);
}

// 0x004779e0 FUN_004779e0 (CL_Enemy_TickCore_004779e0)
// Ghidra: analysis/decompiled_mid/functions/0x4779e0.c
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Enemy_TickCore_004779e0(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  if (((act[0x1f] & 1U) != 0U) && (menu_ref<uint8_t>(0x00ad638aU) != 0U) &&
      (((static_cast<uint32_t>(act[0x1cc]) +
         CL_GLOBAL_VAR(uint32_t, g_LoopFrameCounter, 0x00afc6b8)) & 3U) != 0U)) {
    CL_Enemy_TickInvuln(act);
    act[0x189] = 0xffU;
    act[0x1f] &= 0x7fU;
    return;
  }
  CL_Enemy_CheckAreaFreezeTarget(act);
  if (menu_ref<uint8_t>(0x00ad2e8cU) == 0U) {
    CL_Enemy_TickOrbDrop_0047ed40(act, 2U);
  }
  if (act[0x1d3] == 0U) {
    act[0x189] = 0U;
    act[0x1f] |= 0x80U;
    CL_Enemy_AiStep(act);
    const uint8_t* desc = cl_ptr32_decode<const uint8_t>(rd_u32(act, 0x1dc8U));
    // 0x00477a8b..0x00477a9d indexes the descriptor tick table with the
    // complete unsigned state byte; the original has no 18-state limit.
    if (!CL_PORT_GUARD(!desc, "enemy tick missing descriptor")) {
      const uint32_t* ticks = cl_ptr32_decode<const uint32_t>(rd_u32(desc, 0x5cU));
      if (!CL_PORT_GUARD(!ticks, "enemy tick missing state table")) {
        typedef void (CL_CDECL* StateFn)(void*);
        StateFn fn = reinterpret_cast<StateFn>(cl_ptr32_decode<void>(ticks[act[0x1df7]]));
        if (!CL_PORT_GUARD(!fn, "enemy tick missing state callback")) fn(act);
      }
    }
    if (act[0x1d4] != 0U) {
      act[0x1d3] = act[0x1d4];
      act[0x1d4] = 0U;
    }
    CL_Enemy_TickInvuln(act);
  } else {
    --act[0x1d3];
    act[0x189] = 0xffU;
    act[0x18a] = 0xffU;
    act[0x1f] &= 0x7fU;
    act[0x185] &= 0xfeU;
  }
  if (rd_u32(act, 0U) != 0U) {
    CL_Sound_TickActorAnimSe(act);
  }
}

// 0x004779b0 FUN_004779b0 (CL_Enemy_TickMain)
// Disassembly: 0x004779b0..0x004779d3
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Enemy_TickMain(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  const uint8_t st = act[0x1d8];
  if (st == 0U) {
    act[0x1d8] = 1U;
  } else if (st != 1U) {
    return;
  }
  CL_Enemy_TickCore_004779e0(act);
}

// 0x00478a30 FUN_00478a30 (CL_Enemy_OnDeath)
// Ghidra: analysis/decompiled_mid/functions/0x478a30.c
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Enemy_OnDeath(uint8_t* act) {
  if (rd_i16(act, 0x1e0cU) > 0) return 0U;
  const uint8_t* p00 = cl_ptr32_decode<uint8_t>(menu_ref<uint32_t>(0x00ad62b8U));
  const uint8_t* st_entry = p00 ? (p00 + ((static_cast<size_t>(rd_u16(act, 0x1ceU)) + 0x377U) << 4))
                                : cl_ptr32_decode<uint8_t>(rd_u32(act, 0x1e2cU));
  wr_u16(act, 0x1e0cU, 0U);
  if (rd_u16(act, 0x1e06U) == 0U) {
    const uint32_t flags = rd_u32(act, 0x19cU);
    wr_u16(act, 0x1e06U, 0x51U);
    if ((flags & 0x4000U) == 0U) {
      uint32_t exp_val = st_entry ? rd_u32(st_entry, 4U) : 10U;
      if ((flags & 0x1ffU) == 0U) {
        if ((flags & 0x8000U) != 0U && (menu_ref<uint8_t>(0x00ad63cfU) & 0x80U) != 0U) {
          exp_val <<= 2U;
        }
      } else {
        exp_val *= 2U;
      }
      const uint8_t slot_mode = menu_ref<uint8_t>(0x00ad9b3eU);
      const uint32_t exp_va = 0x00ad9b94U + static_cast<uint32_t>(slot_mode) * 0x18U;
      menu_ref<uint32_t>(exp_va) += exp_val;
      if (menu_ref<uint32_t>(exp_va) < exp_val) menu_ref<uint32_t>(exp_va) = 0xffffffffU;
      menu_ref<uint32_t>(0x00ad6358U) += exp_val;
      if (menu_ref<uint32_t>(0x00ad6358U) < exp_val) menu_ref<uint32_t>(0x00ad6358U) = 0xffffffffU;
    }
    if (act[0x1d0] == 1U && st_entry) {
      const uint32_t assist_flags = CL_GLOBAL_VAR(uint32_t, g_CombatAssistFlags, 0x00ad641c);
      const uint32_t mask = (st_entry[0x0c] == 0U) ? (assist_flags & 1U)
                                                   : (assist_flags & 0x100U);
      if (mask != 0U) {
        wr_u16(act, 0x1e4aU, 0U);
        wr_u32(act, 0x1e4cU, rd_u32(st_entry, 8U));
        act[0x1e49] = st_entry[0x0c];
      }
    }
    if ((act[0x22] & 8U) != 0U) {
      uint16_t& hi_k = menu_ref<uint16_t>(0x00ad9bcaU);
      hi_k = static_cast<uint16_t>(hi_k + 1U);
      if (hi_k == 0U) hi_k = 0xffffU;
    }
    if (act[0x20] == 1U && (rd_u32(act, 0x19cU) & 0x4000U) == 0U) {
      uint32_t& tot_k = menu_ref<uint32_t>(0x00ad6354U);
      ++tot_k;
      if (tot_k == 0U) tot_k = 0xffffffffU;
      const uint8_t slot_mode = menu_ref<uint8_t>(0x00ad9b3eU);
      const uint32_t kill_va = 0x00ad9b98U + static_cast<uint32_t>(slot_mode) * 0x18U;
      ++menu_ref<uint32_t>(kill_va);
      if (menu_ref<uint32_t>(kill_va) == 0U) menu_ref<uint32_t>(kill_va) = 0xffffffffU;
      uint32_t& run_k = g_StageRunKills_00afd8e0;
      ++run_k;
      if (run_k == 0U) run_k = 0xffffffffU;
      uint16_t& st_kills = menu_ref<uint16_t>(0x00ad9bc8U);
      st_kills = static_cast<uint16_t>(st_kills + 1U);
      if (st_kills == 0U) st_kills = 0xffffU;
    }
    if ((rd_u32(act, 0x19cU) & 0x8000U) != 0U) {
      const uint8_t slot_mode = menu_ref<uint8_t>(0x00ad9b3eU);
      const uint32_t ak_va = 0x00ad9b9cU + static_cast<uint32_t>(slot_mode) * 0x18U;
      ++menu_ref<uint32_t>(ak_va);
      if (menu_ref<uint32_t>(ak_va) == 0U) menu_ref<uint32_t>(ak_va) = 0xffffffffU;
      const uint8_t* desc = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x1dc8U));
      if (desc && desc[4] == 0U && act[0x1e45] == 0U) {
        uint32_t& assist_cnt = g_StageAssistDropCnt_00afd8e8;
        ++assist_cnt;
        if (assist_cnt > 99U) {
          assist_cnt = 0U;
          const uint16_t combo = menu_ref<uint16_t>(0x00ad9bc6U);
          const uint32_t tier = (combo < 0x15U) ? 0U : ((combo > 100U) ? 2U : 1U);
          const uint32_t r = CL_Alg_Rand16();
          if (p00) {
            act[0x1e45] = p00[(static_cast<size_t>(slot_mode) * 3U + 2U + tier) * 0x20U + (r & 0x1fU)];
          }
          CL_Gcs_QueueBanner(0x30U);
        }
      }
    }
  }
  return 1U;
}

extern "C" uint32_t CL_CDECL CL_Enemy_ApplyHitAndReact00478d90(void* actor_ptr);

// 0x00478d50 FUN_00478d50 (CL_Combat_ResolveHitAndTrigger)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Combat_ResolveHitAndTrigger(void* actor) {
  const uint32_t hit = CL_Enemy_ApplyHitAndReact00478d90(actor);
  if (hit == 0U) {
    CL_Alg_OnHitEvent(actor, 0U);
  } else if (CL_Alg_OnHitEvent(actor, 1U) == 0) {
    CL_Actor_SetState(actor, 0x11U);
  }
  return hit;
}

// 0x004792a0 FUN_004792a0 (CL_Combat_ApplyDamageHit)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Combat_ApplyDamageHit(
    void* target, void* attacker, const uint8_t* hit_info) {
  uint8_t* tgt = static_cast<uint8_t*>(target);
  uint8_t* atk = static_cast<uint8_t*>(attacker);

  const uint32_t part = tgt[0x1e34];
  if (rd_u32(tgt, 0x114U + static_cast<size_t>(part) * 8U) == 0U) {
    return 0U;
  }
  if (((tgt[0x18c] | tgt[0x18a]) & (1U << (part & 31U))) != 0U) {
    return 0U;
  }

  // Record hit count (+1 EXP counter per ChaosLegion.exe 0x004792f6, saturating at 0xffffffff)
  const uint8_t slot_mode = menu_ref<uint8_t>(0x00ad9b3eU);
  const uint32_t exp_va = 0x00ad9b94U + static_cast<uint32_t>(slot_mode) * 0x18U;
  uint32_t& exp_s = menu_ref<uint32_t>(exp_va);
  if (++exp_s == 0U) {
    exp_s = 0xffffffffU;
  }
  uint32_t& exp_g = menu_ref<uint32_t>(0x00ad6358U);
  if (++exp_g == 0U) {
    exp_g = 0xffffffffU;
  }

  const uint8_t* p00 = cl_ptr32_decode<uint8_t>(menu_ref<uint32_t>(0x00ad62b8U));
  const uint8_t* atk_tbl = cl_ptr32_decode<uint8_t>(rd_u32(p00, 0x1cU));
  const uint8_t* atk_row = atk_tbl + static_cast<size_t>(hit_info[4] & 0x7fU) * 24U;
  const int32_t base_dmg = rd_i16(atk_row, 2U);
  if (base_dmg != 0) {
    const uint8_t* hurt_tbl = cl_ptr32_decode<uint8_t>(rd_u32(tgt, 0x738U));
    const uint8_t h_idx = tgt[0x118U + static_cast<size_t>(part) * 8U];
    const uint8_t* hurt_row = hurt_tbl + static_cast<size_t>(h_idx) * 8U;
    const uint32_t ea = atk_row[1];
    const uint32_t ed = hurt_row[2];
    const int32_t aff = rd_i16(p00, 0xa90U + static_cast<size_t>((ea << 6U) + ed) * 2U);
    int32_t dmg = (aff * rd_i16(tgt, 0x190U)) >> 12;
    if (dmg != 0) {
      dmg = (dmg * rd_i16(atk, 0x192U)) >> 12;
      const int16_t hurt_scale = rd_i16(hurt_row, 0U);
      if (hurt_scale != 0) {
        dmg = (dmg * hurt_scale) >> 12;
      }
      dmg = (dmg * base_dmg) >> 12;
      if (dmg == 0) {
        dmg = 1;
      }
      if (hurt_scale != 0) {
        wr_u32(tgt, 0x1e18U, static_cast<uint32_t>(static_cast<int32_t>(rd_u32(tgt, 0x1e18U)) + dmg));
      }
      const size_t part_off = 0x1a4U + static_cast<size_t>(part) * 2U;
      wr_u16(tgt, part_off, static_cast<uint16_t>(rd_u16(tgt, part_off) + static_cast<uint16_t>(dmg)));
    }
  }

  if ((tgt[0x185] & 1U) == 0U || tgt[0xd2] < hit_info[6]) {
    tgt[0x185] |= 1U;
    wr_u32(tgt, 0xccU, rd_u32(hit_info, 0U));
    wr_u32(tgt, 0xd0U, rd_u32(hit_info, 4U));
    tgt[0x18d] = tgt[0x118U + static_cast<size_t>(part) * 8U];
    wr_u32(tgt, 0x158U, rd_u32(atk, 0U));
    wr_u32(tgt, 0x1b4U, cl_ptr32_encode(atk));
    const uint8_t bone_i = tgt[0x1e33];
    const uint8_t* bone = cl_ptr32_decode<uint8_t>(rd_u32(tgt, 0x2e4U + static_cast<size_t>(bone_i) * 4U));
    CL_TempMat_Load(reinterpret_cast<const float*>(bone + 0xc0U));
    float* hit_v = reinterpret_cast<float*>(tgt + 0xa4U);
    CL_Color_UnpackSignedBytesToVec4(hit_v, rd_u32(tgt, 0x1e30U));
    CL_TempMat_TransformVec3Mat(hit_v, hit_v);
  }

  wr_u32(tgt, 0x19cU, rd_u32(tgt, 0x19cU) | rd_u32(atk, 0x198U));
  wr_u32(atk, 0x1a0U, rd_u32(atk, 0x1a0U) | rd_u32(tgt, 0x198U));
  atk[0x185] |= 2U;
  wr_u32(atk, 0xc4U, rd_u32(tgt, 0x114U + static_cast<size_t>(part) * 8U));
  wr_u32(atk, 0xc8U, rd_u32(tgt, 0x118U + static_cast<size_t>(part) * 8U));
  wr_u32(atk, 0x154U, rd_u32(tgt, 0U));
  return 1U;
}

// ============================================================================
// Sieg Sword Hit Detection (0x00453e80, 0x00454030, 0x00454450)
// ============================================================================

// 0x00454450 FUN_00454450 (CL_Player_FindSwordHitTarget)
// @verified: emu_ab
// @vita: yes
extern "C" void* CL_CDECL CL_Player_FindSwordHitTarget(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  uint8_t st = act[0x1ec7];
  if (st == 0U) st = act[0x1df7];
  const bool short_range = (st == 0U);
  const float max_dist = short_range ? 128.0f : 512.0f;
  void* hit = CL_Combat_FindTargetInCone(act, 0.0f, max_dist, 0.5235988f, short_range ? 1 : 0);
  wr_u32(act, 0x1eb8U, hit ? rd_u32(hit, 0U) : 0U);
  return hit;
}

extern "C" {
void  CL_CDECL CL_Color_UnpackSignedBytesToVec4(float* out4, uint32_t packed);
void  CL_CDECL CL_TempMat_TransformVec3Mat(float* out4, const float* in3);
void  CL_CDECL CL_Mat4_TransposeProxy(float* out, const float* m);
void  CL_CDECL CL_Vec4_SubProxy(float* out, const float* a, const float* b);
float CL_CDECL CL_Vec2_Atan2YX(const float* v);
float CL_CDECL CL_Vec3_Atan2XZ(const float* v);
void  CL_CDECL CL_Fx_Vec3TransformCoordMat(float* out4, const float* m, const float* v4);
void  CL_CDECL CL_Vec4_Scale(float* out, const float* v, float scale);
void  CL_CDECL CL_Vec4_Add(float* out, const float* a, const float* b);
void  CL_CDECL CL_Sound_PlayActorBoneSe(uint32_t se_id, void* actor_obj, int32_t bone_idx, uint32_t flags_arg);
void  CL_CDECL CL_Fx_SpawnMuzzleBlast00498150(void* actor_ptr, int32_t hand_idx);
void* CL_CDECL CL_Fx_SpawnTubeBurst004b3990(const uint32_t* owner_box, const float* pos4);
void  CL_CDECL CL_Vec4_FromYawXZ(float* out4, float yaw);
void  CL_CDECL CL_Vec4_AddProxy(float* out, const float* a, const float* b);
}

static uint8_t combo_hit_id_005c3fa1(uint8_t idx);

// 0x00454030 FUN_00454030 (CL_Player_TrySwordStrike)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Player_TrySwordStrike(
    void* actor, void* mode_arg, uint32_t target_h) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  uint8_t* tgt = (mode_arg == nullptr) // 0x454049: cmp %ebx,%ebp; je 0x45405d
                     ? reinterpret_cast<uint8_t*>(CL_Player_FindSwordHitTarget(act))
                     : reinterpret_cast<uint8_t*>(CL_Handle_Resolve(target_h));
  uint8_t state_idx = act[0x1ec7];
  if (state_idx == 0U) {
    state_idx = act[0x1df7];
  }
  const uint8_t hit_id = (state_idx < 64U) ? combo_hit_id_005c3fa1(state_idx) : 0U;
  uint32_t hit_res = 0U;
  uint8_t* bone_2ec = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x2ecU));
  if (tgt == nullptr || hit_id == 0U) { // 0x45407d: cmp %ebx,%edi; je 0x45424c
    if (mode_arg == nullptr) { // 0x45424c: cmp %ebx,%ebp; jne 0x454292
      const float rx = rd_f32(bone_2ec, 0x90cU) * 0.63f;
      wr_f32(bone_2ec, 0x10U, rx);
      wr_f32(bone_2ec, 0x90cU, rx);
      const float ry = rd_f32(bone_2ec, 0x910U) * 0.63f;
      wr_f32(bone_2ec, 0x14U, ry);
      wr_f32(bone_2ec, 0x910U, ry);
    }
  } else {
    uint8_t hit_info[16] = {};
    hit_info[4] = hit_id;
    hit_res = CL_Combat_ApplyDamageHit(tgt, act, hit_info);
    uint8_t* tgt_bone = cl_ptr32_decode<uint8_t>(rd_u32(tgt, 0x2e4U + static_cast<size_t>(tgt[0x1e33]) * 4U));
    uint8_t* bone_2e8 = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x2e8U));
      float local_60[4]{};
      float local_40[16]{};
      float local_70[4]{};
      CL_TempMat_Load(reinterpret_cast<const float*>(tgt_bone + 0xc0U));
      CL_Color_UnpackSignedBytesToVec4(local_60, rd_u32(tgt, 0x1e30U));
      CL_TempMat_TransformVec3Mat(local_60, local_60);
      CL_Mat4_TransposeProxy(local_40, reinterpret_cast<const float*>(bone_2e8 + 0xc0U));
      local_40[3]  = rd_f32(bone_2ec, 0xf0U);
      local_40[7]  = rd_f32(bone_2ec, 0xf4U);
      local_40[11] = rd_f32(bone_2ec, 0xf8U);
      CL_TempMat_Load(local_40);
      CL_Vec4_SubProxy(local_70, reinterpret_cast<const float*>(bone_2ec + 0xf0U), local_60);
      CL_TempMat_TransformVec3Mat(local_70, local_70);
      float v98[4] = { std::sqrt(local_70[0] * local_70[0] + local_70[2] * local_70[2]), -local_70[1], 0.0f, 0.0f };
      float pitch = CL_Vec2_Atan2YX(v98);
      if (pitch < -0.34906584f) pitch = -0.34906584f;
      else if (pitch > 0.34906584f) pitch = 0.34906584f;
      wr_f32(bone_2ec, 0x10U, pitch);
      wr_f32(bone_2ec, 0x90cU, pitch);
      float yaw = CL_Vec3_Atan2XZ(local_70);
      if (yaw < -0.2617994f) yaw = -0.2617994f;
      else if (yaw > 0.2617994f) yaw = 0.2617994f;
      wr_f32(bone_2ec, 0x14U, yaw);
      wr_f32(bone_2ec, 0x910U, yaw);
  }
  act[0x1ecc] = 1U;
  float local_50[4]{};
  float local_80[4]{};
  float local_98[4]{};
  if (act[0x1ecb] == 0U) {
    local_98[0] = 4.2f; local_98[1] = 0.2f; local_98[2] = -0.9f; local_98[3] = 1.0f;
    uint8_t* b310 = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x310U));
    uint8_t* b30c = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x30cU));
    if (b310) CL_Fx_Vec3TransformCoordMat(local_50, reinterpret_cast<const float*>(b310 + 0xc0U), local_98);
    if (b30c) std::memcpy(local_80, b30c + 0xc0U, 16U);
  } else {
    local_98[0] = -4.2f; local_98[1] = 0.2f; local_98[2] = -0.9f; local_98[3] = 1.0f;
    uint8_t* b320 = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x320U));
    uint8_t* b31c = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x31cU));
    if (b320) CL_Fx_Vec3TransformCoordMat(local_50, reinterpret_cast<const float*>(b320 + 0xc0U), local_98);
    if (b31c) CL_Vec4_Scale(local_80, reinterpret_cast<const float*>(b31c + 0xc0U), -1.0f);
  }
  const uint32_t se_id = (act[0x1ecb] != 0U) ? 0x42000U : 0x42100U;
  CL_Sound_PlayActorBoneSe(se_id, act, 0, 0U);
  CL_Fx_SpawnMuzzleBlast00498150(act, static_cast<int32_t>(act[0x1ecb]));
  CL_Pad_SetVibration(0, 2, 0x46, 0, 0);
  CL_Vec4_Scale(local_98, local_80, -5.0f);
  CL_Vec4_Add(local_98, local_98, local_50);
  local_98[3] = 1.0f;
  CL_Fx_SpawnTubeBurst004b3990(reinterpret_cast<const uint32_t*>(act), local_98);
  CL_Vec4_FromYawXZ(local_80, rd_f32(act, 0x1dd4U));
  CL_Vec3_ScaleKeepW(local_80, local_80, 0.07f);
  CL_Vec4_AddProxy(reinterpret_cast<float*>(act + 0x750U), reinterpret_cast<const float*>(act + 0x750U), local_80);
  const uint8_t next_hand = (act[0x1ecb] == 0U) ? 1U : 0U;
  act[0x1ecb] = next_hand;
  act[0x1e33] = (next_hand != 0U) ? 0x0fU : 0x0bU;
  return hit_res;
}

namespace {
struct CLComboStateRow_005c3fa0 {
  uint8_t  flags;
  uint8_t  hit_id;
  uint16_t cancel_mask;
  uint16_t chain_frame;
  uint16_t active_start;
  uint16_t active_end;
  uint16_t cancel_frame;
  uint16_t strike_start;
  uint16_t strike_end;
  uint16_t clip0;
  uint16_t clip1;
};

static const CLComboStateRow_005c3fa0 kComboTable_005c3fa0[64] = {
  {1U, 152U, 31U, 0U, 0U, 0U, 1U, 1U, 65535U, 590U, 592U},
  {0U, 152U, 30U, 0U, 0U, 0U, 0U, 1U, 65535U, 590U, 592U},
  {0U, 152U, 30U, 0U, 0U, 0U, 1U, 1U, 65535U, 0U, 0U},
  {0U, 152U, 30U, 0U, 0U, 0U, 1U, 1U, 65535U, 590U, 592U},
  {0U, 152U, 29U, 0U, 0U, 0U, 1U, 0U, 0U, 602U, 604U},
  {0U, 152U, 31U, 0U, 0U, 0U, 2U, 0U, 0U, 590U, 592U},
  {0U, 0U, 31U, 8U, 8U, 30U, 31U, 31U, 65535U, 0U, 0U},
  {0U, 0U, 31U, 8U, 8U, 30U, 40U, 40U, 65535U, 0U, 0U},
  {0U, 152U, 31U, 8U, 8U, 40U, 51U, 51U, 65535U, 590U, 592U},
  {0U, 152U, 31U, 0U, 0U, 0U, 65U, 65U, 65535U, 602U, 604U},
  {0U, 152U, 31U, 0U, 0U, 0U, 68U, 65535U, 0U, 590U, 592U},
  {0U, 152U, 31U, 0U, 0U, 0U, 1U, 65535U, 0U, 594U, 596U},
  {0U, 0U, 31U, 0U, 0U, 0U, 1U, 65535U, 0U, 0U, 0U},
  {0U, 152U, 31U, 0U, 0U, 0U, 1U, 65535U, 0U, 0U, 0U},
  {0U, 0U, 31U, 0U, 0U, 0U, 1U, 65535U, 0U, 0U, 0U},
  {0U, 0U, 31U, 0U, 0U, 0U, 40U, 65535U, 0U, 0U, 0U},
  {0U, 152U, 0U, 0U, 0U, 0U, 0U, 65535U, 0U, 0U, 0U},
  {0U, 152U, 0U, 0U, 0U, 0U, 0U, 65535U, 0U, 0U, 0U},
  {0U, 181U, 31U, 0U, 65535U, 0U, 1U, 65535U, 0U, 0U, 0U},
  {0U, 152U, 31U, 0U, 0U, 0U, 1U, 65535U, 0U, 0U, 0U},
  {0U, 0U, 0U, 0U, 65535U, 0U, 65535U, 65535U, 0U, 0U, 0U},
  {0U, 152U, 31U, 0U, 0U, 0U, 0U, 65535U, 0U, 0U, 0U},
  {0U, 0U, 31U, 14U, 7U, 30U, 31U, 65535U, 0U, 0U, 0U},
  {0U, 0U, 31U, 24U, 7U, 35U, 40U, 65535U, 0U, 0U, 0U},
  {0U, 0U, 31U, 41U, 7U, 40U, 70U, 65535U, 0U, 0U, 0U},
  {0U, 0U, 31U, 0U, 0U, 0U, 56U, 65535U, 0U, 0U, 0U},
  {0U, 0U, 27U, 0U, 0U, 0U, 53U, 65535U, 0U, 0U, 0U},
  {0U, 152U, 31U, 0U, 0U, 0U, 47U, 65535U, 0U, 0U, 0U},
  {0U, 152U, 31U, 0U, 0U, 0U, 75U, 65535U, 0U, 0U, 0U},
  {0U, 152U, 31U, 0U, 0U, 0U, 1U, 65535U, 0U, 0U, 0U},
  {2U, 152U, 0U, 0U, 0U, 0U, 1U, 1U, 65535U, 602U, 604U},
  {0U, 152U, 31U, 0U, 0U, 0U, 1U, 1U, 65535U, 590U, 592U},
  {0U, 0U, 31U, 0U, 0U, 0U, 65535U, 1U, 65535U, 594U, 596U},
  {0U, 0U, 31U, 0U, 0U, 0U, 65535U, 65535U, 0U, 0U, 0U},
  {0U, 0U, 31U, 0U, 0U, 0U, 65535U, 35U, 65535U, 594U, 596U},
  {0U, 152U, 31U, 0U, 0U, 0U, 65535U, 47U, 65535U, 590U, 592U},
  {0U, 152U, 31U, 0U, 0U, 0U, 65535U, 75U, 65535U, 590U, 592U},
  {0U, 152U, 31U, 0U, 0U, 0U, 1U, 65535U, 0U, 0U, 0U},
  {0U, 152U, 31U, 0U, 0U, 0U, 1U, 65535U, 0U, 0U, 0U},
  {0U, 152U, 31U, 0U, 0U, 0U, 1U, 65535U, 0U, 0U, 0U},
  {0U, 152U, 31U, 0U, 0U, 0U, 1U, 65535U, 0U, 0U, 0U},
  {0U, 152U, 31U, 0U, 0U, 0U, 1U, 65535U, 0U, 0U, 0U},
  {0U, 152U, 31U, 0U, 0U, 0U, 1U, 65535U, 0U, 0U, 0U},
  {0U, 152U, 31U, 0U, 0U, 0U, 1U, 65535U, 0U, 0U, 0U},
  {0U, 152U, 31U, 0U, 0U, 0U, 1U, 65535U, 0U, 0U, 0U},
  {0U, 152U, 31U, 0U, 0U, 0U, 1U, 65535U, 0U, 0U, 0U},
  {0U, 152U, 31U, 0U, 0U, 0U, 1U, 65535U, 0U, 0U, 0U},
  {0U, 152U, 31U, 0U, 0U, 0U, 1U, 65535U, 0U, 0U, 0U},
  {0U, 152U, 28U, 0U, 1U, 0U, 1U, 1U, 65535U, 278U, 280U},
  {0U, 152U, 28U, 0U, 1U, 0U, 1U, 1U, 65535U, 278U, 280U},
  {0U, 152U, 28U, 0U, 1U, 0U, 1U, 1U, 65535U, 278U, 280U},
  {0U, 152U, 28U, 0U, 1U, 0U, 1U, 1U, 65535U, 274U, 276U},
  {0U, 152U, 30U, 0U, 1U, 0U, 31U, 65535U, 0U, 0U, 0U},
  {0U, 152U, 30U, 0U, 1U, 0U, 22U, 65535U, 0U, 0U, 0U},
  {0U, 152U, 30U, 0U, 1U, 0U, 0U, 65535U, 0U, 0U, 0U},
  {0U, 152U, 30U, 0U, 1U, 0U, 22U, 65535U, 0U, 0U, 0U},
  {0U, 152U, 30U, 12U, 1U, 0U, 65535U, 31U, 65535U, 594U, 596U},
  {0U, 152U, 30U, 34U, 34U, 0U, 29U, 7U, 65535U, 590U, 592U},
  {0U, 152U, 30U, 14U, 1U, 0U, 1U, 42U, 65535U, 590U, 592U},
  {0U, 152U, 30U, 34U, 34U, 0U, 29U, 7U, 65535U, 590U, 592U},
  {0U, 152U, 0U, 0U, 0U, 0U, 1U, 65535U, 0U, 0U, 0U},
  {0U, 152U, 0U, 0U, 0U, 0U, 1U, 65535U, 0U, 0U, 0U},
  {0U, 152U, 0U, 0U, 0U, 0U, 1U, 65535U, 0U, 0U, 0U},
  {0U, 152U, 0U, 0U, 0U, 0U, 1U, 65535U, 0U, 0U, 0U},
};
} // namespace

// helper: combo table hit_id accessor
static uint8_t combo_hit_id_005c3fa1(uint8_t idx) {
  return kComboTable_005c3fa0[idx < 64U ? idx : 0U].hit_id;
}

// 0x00453e80 FUN_00453e80 (CL_Player_CheckSwordHit)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Player_CheckSwordHit(void* actor) {
  uint8_t* act = static_cast<uint8_t*>(actor);
  const uint16_t frm = rd_u16(act, 0x1ec4U);
  wr_u16(act, 0x1ec4U, static_cast<uint16_t>(frm + 1U));
  uint8_t st = act[0x1ec7];
  if (st == 0U) {
    st = act[0x1df7];
  }
  const CLComboStateRow_005c3fa0& row = kComboTable_005c3fa0[st < 64U ? st : 0U];
  if (frm != 0U) {
    if (row.cancel_frame <= frm) {
      if ((row.cancel_mask & 8U) != 0U && CL_Unk004546a0(act) != 0U) {
        return 1U;
      }
      if ((row.cancel_mask & 2U) != 0U && CL_Unk004544f0(act) != 0U) {
        return 1U;
      }
      if ((row.cancel_mask & 0x10U) != 0U && CL_Player_TryEvadeOrGuardTransition(act) != 0U) {
        return 1U;
      }
      if ((row.cancel_mask & 4U) != 0U && CL_Unk00454530(act) != 0U) {
        return 1U;
      }
      if ((row.cancel_mask & 1U) != 0U && CL_Player_CheckMoveOrTurnStart(act) != 0U) {
        return 1U;
      }
    }
    const uint8_t next_act = act[0x1ec8];
    if (next_act == 0U) {
      act[0x1e1f] = (static_cast<uint32_t>(frm) - static_cast<uint32_t>(row.active_start) <=
                     static_cast<uint32_t>(row.active_end) - static_cast<uint32_t>(row.active_start))
                        ? 1U
                        : 0U;
    } else if (row.chain_frame <= rd_u16(act, 0x1ec4U) || (act[0x716] & 2U) != 0U) {
      if (next_act == 0x46U && act[0x1ec9] != 0U) {
        act[0x1df9] = static_cast<uint8_t>(act[0x1df9] + 1U);
        CL_Actor_SetState(act, 0x10U);
        return 1U;
      }
      // 0x00453fa6 masks EAX to 0xff before passing the queued action.
      CL_Unk004537d0(act, static_cast<int32_t>(next_act));
      return 1U;
    }
    if ((static_cast<uint32_t>(frm) - static_cast<uint32_t>(row.strike_start) <=
         static_cast<uint32_t>(row.strike_end) - static_cast<uint32_t>(row.strike_start)) &&
        menu_ref<uint8_t>(0x00ad2e91U) != 0U &&
        ((CL_GLOBAL_PTR(uint32_t, g_GameConfig, 0x00ad0410)[0] & 0xffffU & rd_u32(act, 0x1e74U)) != 0U)) {
      CL_Player_TrySwordStrike(act, nullptr, 0U);
    }
  }
  return 0U;
}
