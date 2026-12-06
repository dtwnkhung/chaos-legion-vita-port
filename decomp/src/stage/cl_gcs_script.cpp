// Clean C++ decompilation of Chaos Legion stage GCS bytecode VM, group commands,
// wave spawners, item pickups, stage doors, and battle cutscene/BGM/event triggers.
// @file cl_gcs_script.cpp

#include "cl_types.h"
#include "cl_globals.h"

#include <cmath>
#include <cstdint>
#include <cstdio>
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
extern "C" uint32_t CL_CDECL CL_VfsGetFileSize(const char* path);
extern "C" int32_t  CL_CDECL CL_VfsReadFile(const char* path, void* dst_buf);
extern "C" void*    CL_CDECL CL_VfsPool_Alloc(uint32_t size, int32_t list_idx);
extern "C" void     CL_CDECL CL_VfsPool_Free(void* ptr, int32_t list_idx);
extern "C" uint32_t CL_CDECL CL_Handle_Alloc(void* obj);
extern "C" void*    CL_CDECL CL_Handle_Resolve(uint32_t handle);
extern "C" void     CL_CDECL CL_Handle_Free(uint32_t handle);
extern "C" uint32_t CL_CDECL CL_Cpc_LoadSlot(int16_t slot_id);
extern "C" void*    CL_CDECL CL_Cpc_GetSlot(int32_t slot_id);
extern "C" void     CL_CDECL CL_Actor_BindCpcModels(uint8_t* actor, int16_t slot_id);
extern "C" void     CL_CDECL CL_Stage_BindActorSlot(uint8_t* actor, const float* pos);
extern "C" void     CL_CDECL CL_Stage_UnbindActorSlot(uint8_t* actor);
extern "C" uint64_t CL_CDECL CL_Stage_EvalFloor(float* floor_out, const float* pos);
extern "C" void     CL_CDECL CL_LightRig_UpdateDir(uint8_t* rig, int32_t light_idx);
extern "C" void     CL_CDECL CL_LightRig_SyncSceneLights(uint8_t* rig);
extern "C" void     CL_CDECL CL_Camera_SetDepthFadeRange(float z_far, float z_near);
extern "C" const uint8_t* CL_CDECL CL_Gcs_CmdAmbient(const uint8_t* cmd);
extern "C" const uint8_t* CL_CDECL CL_Gcs_CmdDirLight(const uint8_t* cmd);
extern "C" void     CL_CDECL CL_Gs_ResetAndInitDrawEnv(void);
extern "C" void     CL_CDECL CL_Scene_SetFog(
    uint32_t enable, float fog_start, float fog_end, uint32_t r, uint32_t g, uint32_t b);
extern "C" uint32_t CL_CDECL CL_Rand16(void);
extern "C" void     CL_CDECL CL_Actor_SetState(void* actor_obj, uint8_t new_state);
extern "C" uint32_t CL_CDECL CL_Cpc_SetMotionClip(void* actor_obj, uint32_t motion_id);
extern "C" void     CL_CDECL CL_Player_SpawnAt(void* actor_obj, const float* pos4, const float* rot4);
extern "C" void*    CL_CDECL CL_CameraSlot_Alloc(void);
extern "C" void     CL_CDECL CL_CameraSlot_Activate(void* slot_ptr);
extern "C" void     CL_CDECL CL_CameraSlot_Free(void* slot_ptr);
extern "C" uint8_t  CL_CDECL CL_CamCpc_SetMotionClip(void* cam_cpc, uint32_t motion_id);
extern "C" void     CL_CDECL CL_CamCpc_AdvanceMotion(void* cam_cpc);
extern "C" void     CL_CDECL CL_Cpc_ComputeRootWorldMatrix(void* actor_obj);
extern "C" void*    CL_CDECL CL_Alg_LoadP00(int32_t alg_idx);
extern "C" void*    CL_CDECL CL_Cpc_GetSlot(int32_t slot_id);
extern "C" void     CL_CDECL CL_Alg_SetGroup(void* actor, uint32_t grp_idx);
extern "C" uint32_t CL_CDECL CL_Alg_SelectState(void* actor, uint32_t alg_state);
extern "C" void*    CL_CDECL CL_Enemy_Spawn(void* spawner, int32_t team, const void* ent16);
extern "C" void     CL_CDECL CL_Stage_MarkEnemySoundBank(uint32_t slot_id);
extern "C" void     CL_CDECL CL_Enemy_FreeAndDrop(void* actor);
extern "C" void     CL_CDECL CL_Vec4_Scale(float* out, const float* v, float scale);
extern "C" void     CL_CDECL CL_StageCutscene_PausePlayerHook(int32_t paused);
extern "C" void     CL_CDECL CL_Legion_SquadTick(void* squad_ptr);
extern "C" void     CL_CDECL CL_Legion_EnsurePlayerSquadron(void* player_obj);
extern "C" float    CL_CDECL CL_Vec3_SetLen(float* out4, const float* in4, float len);
extern "C" float    CL_CDECL CL_Vec3_DistXZSq(const float* a, const float* b);
extern "C" void     CL_CDECL CL_2DTex_FreeHandle(void* handle);
extern "C" void     CL_CDECL CL_StageDoor_SetHudFlag(uint32_t id, uint8_t val);
extern "C" void     CL_CDECL CL_Gcs_StartSubScript(int32_t slot, const uint8_t* ptr);
extern "C" void     CL_CDECL CL_WaveSpawner_SetGroupClearMode(uint32_t group_id, int32_t mode);
extern "C" int32_t  CL_CDECL CL_Stage_ChooseAssistWave(int32_t spec_idx);
extern "C" void     CL_CDECL CL_Unk0040f120(int32_t flag);
extern "C" void     CL_CDECL CL_NoOpLog(void);
extern "C" void     CL_CDECL CL_Vec4_SubProxy(float* out, const float* a, const float* b);
extern "C" void     CL_CDECL CL_Camera_SnapToTarget(const float* target_pos);
extern "C" uint8_t* CL_CDECL CL_GcsOp_CallSub(uint32_t* thread_state, uint8_t* cmd);
extern "C" uint32_t CL_CDECL CL_GcsWait_CounterReached(void* thread_state);
extern "C" uint32_t CL_CDECL CL_GcsWait_DelayFrames(void* thread_state);
extern "C" uint32_t CL_CDECL CL_GcsWait_ByteFlagCond(void* thread_state);
extern "C" uint8_t* CL_CDECL CL_GcsOp_BranchVar16(void* thread_state, uint8_t* cmd);
extern "C" uint8_t* CL_CDECL CL_GcsOp_BranchFlag8(void* thread_state, uint8_t* cmd);
extern "C" uint8_t* CL_CDECL CL_GcsOp_SetWaveGroupMode(void* thread_state, uint8_t* cmd);
extern "C" uint32_t CL_CDECL CL_GcsWait_WaveGroupClear(void* thread_state);
extern "C" uint8_t* CL_CDECL CL_GcsOp_StartCutsceneAbort(void* thread_state, uint8_t* cmd);
extern "C" uint32_t CL_CDECL CL_GcsWait_CutsceneEnd(void* thread_state);
extern "C" uint32_t CL_CDECL CL_GcsWait_HudEventDone(void* thread_state);
extern "C" uint32_t CL_CDECL CL_GcsWait_Flag6377Clear(void* thread_state);
extern "C" uint8_t* CL_CDECL CL_GcsOp_PostEvent(void* thread_state, uint8_t* cmd);
extern "C" uint32_t CL_CDECL CL_GcsWait_DoorCutscene(void* thread_state);
extern "C" uint8_t* CL_CDECL CL_GcsOp_Unk40f120(void* thread_state, uint8_t* cmd);
extern "C" uint8_t* CL_CDECL CL_GcsOp_BgmControl(void* thread_state, uint8_t* cmd);
extern "C" uint32_t CL_CDECL CL_GcsWait_TimerLe(void* thread_state);
extern "C" uint8_t* CL_CDECL CL_GcsOp_PushMsg(void* thread_state, uint8_t* cmd);
extern "C" const uint8_t* CL_CDECL CL_Gcs_RunGroup(uint8_t* stg_base, uint32_t group_idx);
extern "C" void     CL_CDECL CL_StageDoor_CleanupWork(void);
extern "C" void     CL_CDECL CL_WaveSpawner_ReleaseSlot(void* spawner);
extern "C" uint32_t CL_CDECL CL_Gcs_DispatchCmd(void* thread_state);
extern "C" void     CL_CDECL CL_Gcs_StartScript(void);
extern "C" void     CL_CDECL CL_Gcs_Tick(void);
extern "C" void*    CL_CDECL CL_StageObj_Alloc(uint32_t payload_sz);
extern "C" uint32_t CL_CDECL CL_Cpc_SetMotionAndEval(void* actor_obj, uint32_t motion_id);
extern "C" void     CL_CDECL CL_Cpc_AdvanceMotionBlend(void* actor_obj);
extern "C" void     CL_CDECL CL_Sound_TickActorAnimSe(void* actor_obj);
extern "C" void     CL_CDECL CL_Unk005063f0(void* actor_obj, int32_t seq_slot, int32_t cmd);
extern "C" void     CL_CDECL CL_StageDoor_TickSimple(void* actor_obj);
extern "C" void     CL_CDECL CL_StageDoor_TickAnimated(void* actor_obj);
extern "C" void     CL_CDECL CL_Actor_UpdateDynamicLighting(void* actor_obj);
extern "C" void     CL_CDECL CL_Actor_UpdateOpacityByDist(uint8_t* actor);
extern "C" void     CL_CDECL CL_BoneNode_ComputeRenderMatFull(void* bn_p10, const void* parent_p10, const void* light_rig);
extern "C" void     CL_CDECL CL_Actor_UpdateBoneMatrices(void* actor_obj);
extern "C" uint32_t CL_CDECL CL_Actor_FrustumTest(const void* actor_obj);
extern "C" void     CL_CDECL CL_BoneTree_UpdateWorld(void* root_bone_node, const void* parent_p10);
extern "C" void     CL_CDECL CL_BoneTree_UpdateRenderFast(void* root_bone_node, const void* parent_p10, const void* light_rig);
extern "C" void     CL_CDECL CL_BoneTree_UpdateRenderFull(void* root_bone_node, const void* parent_p10, const void* light_rig);
extern "C" void     CL_CDECL CL_BoneTree_UpdateRenderSimple(void* root_bone_node, const void* parent_p10, const void* light_rig, uint32_t mode_byte);
extern "C" uint32_t CL_CDECL CL_Actor_PushRenderQueue(uint8_t* actor, int32_t pass_flag, int32_t lod_mode);
extern "C" void     CL_CDECL CL_ShadowQueue_PushActor(void* actor_obj);
extern "C" void     CL_CDECL CL_WaveSpawner_CheckRelease(void* spawner);
extern "C" uint32_t CL_CDECL CL_WaveSpawner_TrySpawnStep(void* spawner);
extern "C" uint32_t CL_CDECL CL_SceneModel_CreateAndAttach(void* obj_ptr, void* cpc0, void* cpc1, void* cpc2, void* cpc3, int32_t anim_idx, uint16_t slot_tag);
extern "C" void     CL_CDECL CL_StageTex_ReleasePair(void* scene_node);
extern "C" uint32_t CL_CDECL CL_StageTex_CreateBumpOnly(void* scene_node, const void* mem_ptr, uint32_t mem_size, int32_t use_bump, uint32_t mip_param);
extern "C" uint32_t CL_CDECL CL_StageTex_CreatePair(void* scene_node, const void* mem_ptr, uint32_t mem_size, int32_t use_bump, uint32_t mip_param);
extern "C" void     CL_CDECL CL_Sound_PlaySe3DOpt(int32_t se_id, const float* pos, uint32_t flags_arg);
extern "C" void     CL_CDECL CL_Sound_PlaySe(int32_t se_id, int32_t p1, int32_t p2, int32_t p3);
extern "C" void     CL_CDECL CL_Sound_PlayActorCatSe(uint32_t cat, int32_t idx, const float* pos, void* actor_obj);
extern "C" uint32_t CL_CDECL CL_Unk004881e0(void);
extern "C" void     CL_CDECL CL_Unk00488200(int32_t slot);
extern "C" void     CL_CDECL CL_Fx_PushTrailSample(int32_t idx, uint32_t unused, const uint32_t* pos4, float val, uint8_t b5, uint8_t b6);
extern "C" uint8_t* CL_CDECL CL_HudSpritePoolA_Alloc(void);
extern "C" void     CL_CDECL CL_HudSpritePoolA_Free(uint8_t* ent);
extern "C" void     CL_CDECL CL_Gs_InvalidateRegCache(void);
extern "C" void     CL_CDECL CL_Gs_CacheReg(uint32_t val, int32_t idx);
extern "C" int32_t  CL_CDECL CL_Gs_WriteReg(uint32_t reg, int32_t ctx, uint32_t lo, uint32_t hi, uintptr_t out_pkt);
extern "C" uint32_t CL_CDECL CL_DrawQueue1_Push(uint32_t item_h, int32_t flag);
extern "C" void     CL_CDECL CL_WrapAnglePi(float* ang);
extern "C" void     CL_CDECL CL_Vec4_Sub(float* out, const float* a, const float* b);
extern "C" void     CL_CDECL CL_Vec4_Add(float* out, const float* a, const float* b);
extern "C" void     CL_CDECL CL_Vec3_NormalizeScaleCopyW(float* out4, const float* in4, float scale);
extern "C" int32_t  CL_CDECL CL_Fx_RandMod(int32_t max_val);
extern "C" void     CL_CDECL CL_Mat4_SetRowsAddPosProxy(float* out, const float* m_in, const float* pos4);
extern "C" void     CL_CDECL CL_Mat4_MulRevProxy(float* out, const float* a, const float* b);
extern "C" uint32_t CL_CDECL CL_Fx_DrawProjectedLine(const float* mvp, const float* pts2, const uint32_t* uvs2, const int32_t* rgba, float z_bias, uint32_t blend_preset);
extern "C" uint32_t CL_CDECL CL_D3D_PrepareAdditiveRenderState(void);
extern "C" void     CL_CDECL CL_GameMode_DummyIdle(void);
extern "C" void     CL_CDECL CL_StageItem_Free(void* item_ptr);

namespace {

// helper: convert signed 8-bit GCS angle byte to radians (2*pi/256)
static inline float gcs_byte_to_rad(uint8_t b) {
  return static_cast<float>(static_cast<int8_t>(b)) * 0.024543693f;
}
static const float kLegionWallRadius5cc878[11] = {
  5.0f, 8.0f, 8.0f, 6.0f, 8.0f, 5.0f, 5.0f, 5.0f, 6.0f, 13.0f, 13.0f
};

// helper: portable global work-buffer byte accessor
inline uint8_t* menu_slot_u8(uint32_t va) {
  if (va >= 0x00ad9b30U && va < 0x00ad9cf0U) {
    return reinterpret_cast<uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_MissionConfigWork, 0x00ad9b30)) + (va - 0x00ad9b30U);
  }
  if (va >= 0x00ad9f28U && va < 0x00adc030U) {
    return reinterpret_cast<uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_Player0Buf, 0x00ad9f28)) + (va - 0x00ad9f28U);
  }
  return reinterpret_cast<uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_MenuSlotData, 0x00ad2a38)) + (va - 0x00ad2a38U);
}
// helper: typed global work-buffer reference accessor
template <typename T>
inline T& menu_ref(uint32_t va) {
  return *reinterpret_cast<T*>(menu_slot_u8(va));
}
// helper: mission config buffer accessor
inline uint8_t* mc_u8() {
  return reinterpret_cast<uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_MissionConfigWork, 0x00ad9b30));
}
// helper: player 0 buffer accessor
inline uint8_t* p0_u8(uint32_t va = 0x00ad9f28U) {
  return reinterpret_cast<uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_Player0Buf, 0x00ad9f28)) + (va - 0x00ad9f28U);
}
// helper: wave enemy target pool accessor
inline uint8_t* wave_pool_u8(uint32_t va) {
  if (va < 0x00b1e710U) {
    return CL_GLOBAL_PTR(uint8_t, g_WaveSpawnerPool, 0x00b1dbd0) + (va - 0x00b1dbd0U);
  }
  return CL_GLOBAL_PTR(uint8_t, g_EnemyTargetSlotWork, 0x00b1e710) + (va - 0x00b1e710U);
}
// helper: stage item CPC work buffer accessor
inline uint8_t* item_work_u8(uint32_t va) {
  return CL_GLOBAL_PTR(uint8_t, g_StageItemCpcWork, 0x00b1e820) + (va - 0x00b1e820U);
}
// helper: stage GCS script buffer accessor
inline uint8_t* gcs_buf_u8() {
  return CL_GLOBAL_PTR(uint8_t, g_StageGcsFileBuf, 0x00b1e92c);
}

// helper: read uint8_t at offset
inline uint8_t  rd_u8(const void* p, size_t off)  { return reinterpret_cast<const uint8_t*>(p)[off]; }
// helper: unaligned read uint16_t
inline uint16_t rd_u16(const void* p, size_t off) { uint16_t v; std::memcpy(&v, reinterpret_cast<const uint8_t*>(p) + off, 2); return v; }
// helper: unaligned read int16_t
inline int16_t  rd_i16(const void* p, size_t off) { int16_t v;  std::memcpy(&v, reinterpret_cast<const uint8_t*>(p) + off, 2); return v; }
// helper: unaligned read uint32_t
inline uint32_t rd_u32(const void* p, size_t off) { uint32_t v; std::memcpy(&v, reinterpret_cast<const uint8_t*>(p) + off, 4); return v; }
// helper: unaligned read int32_t
inline int32_t  rd_i32(const void* p, size_t off) { int32_t v;  std::memcpy(&v, reinterpret_cast<const uint8_t*>(p) + off, 4); return v; }
// helper: unaligned read float
inline float    rd_f32(const void* p, size_t off) { float v;    std::memcpy(&v, reinterpret_cast<const uint8_t*>(p) + off, 4); return v; }

// helper: write uint8_t at offset
inline void wr_u8(void* p, size_t off, uint8_t v)   { reinterpret_cast<uint8_t*>(p)[off] = v; }
// helper: unaligned write uint16_t
inline void wr_u16(void* p, size_t off, uint16_t v) { std::memcpy(reinterpret_cast<uint8_t*>(p) + off, &v, 2); }
// helper: unaligned write int16_t
inline void wr_i16(void* p, size_t off, int16_t v)  { std::memcpy(reinterpret_cast<uint8_t*>(p) + off, &v, 2); }
// helper: unaligned write uint32_t
inline void wr_u32(void* p, size_t off, uint32_t v) { std::memcpy(reinterpret_cast<uint8_t*>(p) + off, &v, 4); }
// helper: unaligned write float
inline void wr_f32(void* p, size_t off, float v)    { std::memcpy(reinterpret_cast<uint8_t*>(p) + off, &v, 4); }

#include "cl_gcs_tables.inc"

// helper: GCS VM integer comparison operator dispatcher
static bool eval_cmp_i32(uint32_t cmp_op, int32_t lhs, int32_t rhs) {
  switch (cmp_op) {
    case 0U: return lhs == rhs;
    case 1U: return lhs != rhs;
    case 2U: return lhs < rhs;
    case 3U: return lhs <= rhs;
    case 4U: return lhs > rhs;
    case 5U: return lhs >= rhs;
    default: return false;
  }
}

// helper: adapt 1-arg CL_Gcs_CmdAmbient to 2-arg GCS opcode signature
static uint8_t* CL_CDECL gcs_op_ambient_thunk(void*, uint8_t* cmd) {
  return const_cast<uint8_t*>(CL_Gcs_CmdAmbient(cmd));
}
// helper: adapt 1-arg CL_Gcs_CmdDirLight to 2-arg GCS opcode signature
static uint8_t* CL_CDECL gcs_op_dirlight_thunk(void*, uint8_t* cmd) {
  return const_cast<uint8_t*>(CL_Gcs_CmdDirLight(cmd));
}
// helper: adapt CL_GcsOp_CallSub to void* thread_state signature
static uint8_t* CL_CDECL gcs_op_callsub_thunk(void* st, uint8_t* cmd) {
  return CL_GcsOp_CallSub(reinterpret_cast<uint32_t*>(st), cmd);
}

}  // namespace

// ============================================================================
// HUD Message Queue & Door Cutscene Helpers (0x004f8e90, 0x0042e1f0, 0x0042f120)
// ============================================================================

// 0x004f8f30 FUN_004f8f30 (CL_MsgQueue_EnqueueEntry)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_MsgQueue_EnqueueEntry(
    uint32_t id, uint32_t duration_bits, uint16_t arg2, uint16_t arg3) {
  uint8_t* q = CL_GLOBAL_PTR(uint8_t, g_MsgQueueWork, 0x00acaea8);
  const int16_t head = rd_i16(q, 0U);
  const size_t off = 4U + static_cast<size_t>(head & 0x0f) * 0x14U;
  wr_u32(q, off + 0U, id);
  wr_u32(q, off + 4U, duration_bits);
  wr_u16(q, off + 8U, arg2);
  wr_u16(q, off + 10U, arg3);
  wr_u16(q, off + 12U, 0xffffU);
  wr_u16(q, off + 14U, 0U);
  wr_u16(q, off + 16U, 0x80U);
  wr_u16(q, off + 18U, 0U);
  const uint16_t next_head = static_cast<uint16_t>((head + 1) & 0x0f);
  uint16_t cnt = rd_u16(q, 2U);
  if (cnt < 0x10U) ++cnt;
  wr_u16(q, 0U, next_head);
  wr_u16(q, 2U, cnt);
}

// 0x004f8e90 FUN_004f8e90 (CL_MsgQueue_Push)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_MsgQueue_Push(uint32_t id, float duration, uint32_t arg2, uint32_t arg3) {
  uint32_t dur_bits = 0U;
  std::memcpy(&dur_bits, &duration, 4U);
  if (arg3 == 0U) {
    arg2 &= 0x1fU;
    if (arg2 < 4U) {
      uint8_t* q = CL_GLOBAL_PTR(uint8_t, g_MsgQueueWork, 0x00acaea8);
      wr_u32(q, 0x16cU, 0U);
      wr_u32(q, 0x170U, 0U);
      wr_u16(q, 0x174U, static_cast<uint16_t>(arg2));
      wr_u16(q, 0x176U, 0U);
      wr_u16(q, 0x178U, 0xffffU);
      wr_u16(q, 0x17aU, 0U);
      wr_u16(q, 0x17cU, 0x80U);
      wr_u16(q, 0x17eU, 1U);
      wr_u16(q, 0x154U, 0U);
      wr_u16(q, 0x156U, 1U);
    }
  } else if (arg3 == 1U) {
    arg2 &= 0x0fU;
  }
  CL_MsgQueue_EnqueueEntry(id, dur_bits, static_cast<uint16_t>(arg2), static_cast<uint16_t>(arg3));
}

// 0x00506140 FUN_00506140 (CL_StageDoor_SetState)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_StageDoor_SetState(int32_t door_idx, uint32_t mode) {
  if (door_idx < 0 || door_idx >= 16) return;
  const uint32_t h = menu_ref<uint32_t>(0x00ad6310U + static_cast<uint32_t>(door_idx) * 4U);
  uint8_t* act = reinterpret_cast<uint8_t*>(cl_ptr32_decode(h));
  if (act) {
    if (act[0x1e06] != static_cast<uint8_t>(mode & 1U)) {
      act[0x1e8] = static_cast<uint8_t>(mode);
      act[0x1e5] = 1U;
      act[0x1e06] = static_cast<uint8_t>(mode & 1U);
    }
    CL_StageDoor_SetHudFlag(door_idx, mode);
    return;
  }
  const uint16_t mask = static_cast<uint16_t>(0x10U << (door_idx & 0x1f));
  if ((mode & 1U) == 0U) {
    menu_ref<uint16_t>(0x00ad6138U) |= mask;
  } else {
    menu_ref<uint16_t>(0x00ad6138U) &= static_cast<uint16_t>(~mask);
  }
}

extern "C" void CL_CDECL CL_Player_AddExp(uint32_t exp_add);       // 0x005083a0
extern "C" uint32_t CL_CDECL CL_Player_CooldownClear(void);        // 0x0047f820
extern "C" void CL_CDECL CL_Gcs_QueueBanner(uint32_t banner_id);   // 0x0042f120
extern "C" void CL_CDECL CL_MsgQueue_PushDefault(int32_t id);      // 0x0042d370

// 0x00508400 FUN_00508400 (CL_Item_Pickup)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Item_Pickup(int32_t item_id, int32_t mode) {
  if (item_id < 0 || item_id >= 64) {
    return 0U;
  }
  const uint8_t* cfg_base = cl_ptr32_decode<uint8_t>(menu_ref<uint32_t>(0x00ad62b8U));
  const uint8_t* item_tbl = cfg_base ? cl_ptr32_decode<uint8_t>(rd_u32(cfg_base, 0x38U)) : nullptr;
  const uint8_t* entry = item_tbl ? (item_tbl + static_cast<ptrdiff_t>(item_id) * 0x20) : nullptr;
  if (mode == 0) {
    if (menu_ref<int16_t>(0x00adbd34U) < 1) {
      return 0U;
    }
    CL_MsgQueue_PushDefault(item_id);
  }
  const int16_t ent_c = entry ? rd_i16(entry, 0x0cU) : 0;
  const int16_t ent_e = entry ? rd_i16(entry, 0x0eU) : 0;
  const uint32_t ent_10 = entry ? rd_u32(entry, 0x10U) : 0U;
  const int16_t ent_14 = entry ? rd_i16(entry, 0x14U) : 0;
  const int16_t ent_16 = entry ? rd_i16(entry, 0x16U) : 0;
  const int16_t ent_18 = entry ? rd_i16(entry, 0x18U) : 0;
  const int16_t ent_1a = entry ? rd_i16(entry, 0x1aU) : 0;
  const uint32_t stg_idx = static_cast<uint32_t>(menu_ref<uint8_t>(0x00ad9b40U));
  const uint32_t char_idx = static_cast<uint32_t>(menu_ref<uint8_t>(0x00ad9b3eU));

  auto give_exp = [&]() {
    CL_Player_AddExp(ent_10);
  };
  auto finish = [&]() -> uint32_t {
    CL_Player_CooldownClear();
    if (mode == 0) {
      uint8_t& cnt = menu_ref<uint8_t>(0x00ad9c0cU + static_cast<uint32_t>(item_id));
      cnt = static_cast<uint8_t>(cnt + 1U);
      if (cnt == 0U) {
        cnt = 0xffU;
      }
    }
    return 1U;
  };

  switch (item_id) {
    case 1:
    case 2: {
      CL_Gcs_QueueBanner(1U);
      int32_t rate = 0;
      int32_t bonus = 0;
      if (cfg_base) {
        // 0x0050847a/0x005084a5/0x005084d0 load the full index word.
        const uint32_t off = (static_cast<uint32_t>(menu_ref<uint16_t>(0x00ada0f6U)) * 3U +
                              static_cast<uint32_t>(menu_ref<uint8_t>(0x00ad9b39U))) * 0x10U;
        if (menu_ref<uint8_t>(0x00ad9b34U) == 0U) {
          rate = static_cast<int32_t>(rd_i16(cfg_base, off + 0x3716U));
        } else if (menu_ref<uint8_t>(0x00ad2e91U) == 0U) {
          rate = static_cast<int32_t>(rd_i16(cfg_base, off + 0x3718U));
        } else {
          rate = static_cast<int32_t>(rd_i16(cfg_base, off + 0x371aU));
        }
        bonus = static_cast<int32_t>(rd_i16(cfg_base, off + 0x371cU));
      }
      const int32_t max_hp = static_cast<int32_t>(menu_ref<int16_t>(0x00ad9b8aU + char_idx * 0x18U));
      const int32_t cur_hp = static_cast<int32_t>(menu_ref<int16_t>(0x00adbd34U));
      const int32_t scale = (max_hp != 0) ? (((max_hp - cur_hp) * bonus * 0x1000) / max_hp) : 0;
      const int64_t m1 = (static_cast<int64_t>(scale + 0x1000) * static_cast<int64_t>(rate)) >> 12;
      const int16_t add_sp = static_cast<int16_t>((m1 * static_cast<int64_t>(ent_c)) >> 12);
      int16_t sp = static_cast<int16_t>(menu_ref<int16_t>(0x00ad9b44U) + add_sp);
      const int16_t sp_max = menu_ref<int16_t>(0x00ad9b46U);
      if (sp < 0) sp = 0;
      else if (sp > sp_max) sp = sp_max;
      menu_ref<int16_t>(0x00ad9b44U) = sp;
      give_exp();
      return finish();
    }
    case 3:
    case 4:
    case 0x25:
    case 0x26:
    case 0x2c:
    case 0x2f: {
      CL_Gcs_QueueBanner((item_id == 3 || item_id == 4) ? 2U : 0x1cU);
      const int16_t max_hp = menu_ref<int16_t>(0x00ad9b8aU + char_idx * 0x18U);
      if (menu_ref<int16_t>(0x00adbd34U) < max_hp) {
        int16_t hp = static_cast<int16_t>(menu_ref<int16_t>(0x00adbd34U) + ent_e);
        if (hp < 0) hp = 0;
        else if (hp > max_hp) hp = max_hp;
        menu_ref<int16_t>(0x00adbd34U) = hp;
      }
      give_exp();
      return finish();
    }
    case 5:
    case 6:
    case 0xc:
      if (mode != 2) {
        CL_Gcs_QueueBanner(6U);
        return finish();
      }
      break;
    case 7:
    case 0xd:
    case 0x27:
    case 0x2d:
      if (mode != 1) {
        CL_Gcs_QueueBanner(4U);
        return finish();
      }
      {
        const int16_t max_hp = menu_ref<int16_t>(0x00ad9b8aU + char_idx * 0x18U);
        if (menu_ref<int16_t>(0x00adbd34U) < max_hp) {
          int16_t hp = static_cast<int16_t>(menu_ref<int16_t>(0x00adbd34U) + ent_e);
          if (hp < 0) hp = 0;
          else if (hp > max_hp) hp = max_hp;
          menu_ref<int16_t>(0x00adbd34U) = hp;
          menu_ref<uint8_t>(0x00ad9bc0U) |= 1U;
          return finish();
        }
      }
      break;
    case 8:
    case 0xe:
      if (mode != 1) {
        CL_Gcs_QueueBanner(5U);
        return finish();
      }
      if (menu_ref<int16_t>(0x00ad9b44U) < menu_ref<int16_t>(0x00ad9b46U)) {
        int16_t sp = static_cast<int16_t>(menu_ref<int16_t>(0x00ad9b44U) + ent_c);
        const int16_t sp_max = menu_ref<int16_t>(0x00ad9b46U);
        if (sp < 0) sp = 0;
        else if (sp > sp_max) sp = sp_max;
        menu_ref<int16_t>(0x00ad9b44U) = sp;
        menu_ref<uint8_t>(0x00ad9bc0U) |= 2U;
        return finish();
      }
      give_exp();
      return finish();
    case 9:
    case 0x19:
    case 0x29:
    case 0x39:
      if ((item_id == 0x19 || item_id == 0x39) && mode == 0) {
        menu_ref<uint8_t>(0x00ad9c8cU + stg_idx) |= 0x10U;
      }
      CL_Gcs_QueueBanner(0x17U);
      if (menu_ref<int16_t>(0x00ad9b88U + char_idx * 0x18U) < 1000) {
        int16_t v0 = static_cast<int16_t>(menu_ref<int16_t>(0x00ad9b88U + char_idx * 0x18U) + ent_16);
        int16_t v1 = static_cast<int16_t>(menu_ref<int16_t>(0x00ad9b8aU + char_idx * 0x18U) + ent_16);
        if (v0 < 0) v0 = 0; else if (v0 > 1000) v0 = 1000;
        if (v1 < 0) v1 = 0; else if (v1 > 1000) v1 = 1000;
        menu_ref<int16_t>(0x00ad9b88U + char_idx * 0x18U) = v0;
        menu_ref<int16_t>(0x00ad9b8aU + char_idx * 0x18U) = v1;
        uint16_t* hp_max_ptr = cl_ptr32_decode<uint16_t>(menu_ref<uint32_t>(0x00adbd54U));
        if (hp_max_ptr) *hp_max_ptr = static_cast<uint16_t>(v1);
        if (menu_ref<int16_t>(0x00adbd34U) < v1) {
          int16_t hp = static_cast<int16_t>(menu_ref<int16_t>(0x00adbd34U) + ent_e);
          if (hp < 0) hp = 0; else if (hp > v1) hp = v1;
          menu_ref<int16_t>(0x00adbd34U) = hp;
        }
        return finish();
      }
      break;
    case 10:
    case 0x1a:
      if (mode == 0) {
        menu_ref<uint8_t>(0x00ad9c8cU + stg_idx) |= (item_id == 0x1a) ? 0x20U : 0x0aU;
      }
      CL_Gcs_QueueBanner(0x18U);
      if (menu_ref<int16_t>(0x00ad9b48U) < 0x5dc) {
        int16_t m0 = static_cast<int16_t>(menu_ref<int16_t>(0x00ad9b48U) + ent_14);
        int16_t m1 = static_cast<int16_t>(menu_ref<int16_t>(0x00ad9b46U) + ent_14);
        if (m0 < 0) m0 = 0; else if (m0 > 0x5dc) m0 = 0x5dc;
        if (m1 < 0) m1 = 0; else if (m1 > 0x5dc) m1 = 0x5dc;
        menu_ref<int16_t>(0x00ad9b48U) = m0;
        menu_ref<int16_t>(0x00ad9b46U) = m1;
        if (menu_ref<int16_t>(0x00ad9b44U) < m1) {
          int16_t sp = static_cast<int16_t>(menu_ref<int16_t>(0x00ad9b44U) + ent_c);
          if (sp < 0) sp = 0; else if (sp > m1) sp = m1;
          menu_ref<int16_t>(0x00ad9b44U) = sp;
        }
        return finish();
      }
      break;
    case 0xb:
    case 0x1b:
    case 0x2b:
    case 0x3b:
      if ((item_id == 0x1b || item_id == 0x3b) && mode == 0) {
        menu_ref<uint8_t>(0x00ad9c8cU + stg_idx) |= 0x40U;
      }
      CL_Gcs_QueueBanner(0x19U);
      if (menu_ref<int16_t>(0x00ad9b8cU + char_idx * 0x18U) < 0x5000) {
        int16_t a0 = static_cast<int16_t>(menu_ref<int16_t>(0x00ad9b8cU + char_idx * 0x18U) + ent_18);
        int16_t a1 = static_cast<int16_t>(menu_ref<int16_t>(0x00ad9b8eU + char_idx * 0x18U) + ent_18);
        if (a0 < 0) a0 = 0; else if (a0 > 0x5000) a0 = 0x5000;
        if (a1 < 0) a1 = 0; else if (a1 > 0x5000) a1 = 0x5000;
        menu_ref<int16_t>(0x00ad9b8cU + char_idx * 0x18U) = a0;
        menu_ref<int16_t>(0x00ad9b8eU + char_idx * 0x18U) = a1;
        return finish();
      }
      break;
    case 0xf:
      if (mode == 0) {
        menu_ref<uint8_t>(0x00ad9c8cU + stg_idx) |= 2U;
        CL_Gcs_QueueBanner(6U);
        return finish();
      }
      if (mode != 2) {
        CL_Gcs_QueueBanner(6U);
        return finish();
      }
      break;
    case 0x10:
    case 0x11:
    case 0x12:
    case 0x14:
    case 0x15:
    case 0x16:
    case 0x17: {
      const uint32_t banner = (item_id == 0x17) ? 0x20U : 0x1fU;
      if (item_id == 0x17 && mode == 0) {
        menu_ref<uint8_t>(0x00ad9c8cU + stg_idx) |= 1U;
      }
      CL_Gcs_QueueBanner(banner);
      menu_ref<uint8_t>(0x00ad9b35U) |= static_cast<uint8_t>(1U << ((item_id - 0x10) & 0x1f));
      if (item_id == 0x17 && menu_ref<uint8_t>(0x00ad9c23U) < 8U) {
        menu_ref<uint8_t>(0x00ad9b35U) &= 0x7fU;
      }
      return finish();
    }
    case 0x1c:
    case 0x1d:
    case 0x3c:
    case 0x3d:
      if ((item_id == 0x1d || item_id == 0x3d) && mode == 0) {
        menu_ref<uint8_t>(0x00ad9c8cU + stg_idx) |= 0x80U;
      }
      CL_Gcs_QueueBanner(0x1aU);
      if (menu_ref<int16_t>(0x00ad9b90U + char_idx * 0x18U) > 0x333) {
        int16_t d0 = static_cast<int16_t>(menu_ref<int16_t>(0x00ad9b90U + char_idx * 0x18U) - ent_1a);
        int16_t d1 = static_cast<int16_t>(menu_ref<int16_t>(0x00ad9b92U + char_idx * 0x18U) - ent_1a);
        if (d0 < 0x333) d0 = 0x333; else if (d0 > 0x1000) d0 = 0x1000;
        if (d1 < 0x333) d1 = 0x333; else if (d1 > 0x1000) d1 = 0x1000;
        menu_ref<int16_t>(0x00ad9b90U + char_idx * 0x18U) = d0;
        menu_ref<int16_t>(0x00ad9b92U + char_idx * 0x18U) = d1;
        return finish();
      }
      break;
    case 0x1e:
    case 0x3e:
      give_exp();
      return finish();
    case 0x1f:
      if (mode == 0) {
        menu_ref<uint8_t>(0x00ad9c8cU + stg_idx) |= 4U;
        CL_Gcs_QueueBanner(0x1bU);
      }
      return finish();
    case 0x28:
    case 0x2e:
      if (mode != 1) {
        CL_Gcs_QueueBanner(0x1dU);
        return finish();
      }
      if (menu_ref<uint8_t>(0x00ad9b42U) < menu_ref<uint8_t>(0x00ad9b43U)) {
        uint8_t v = static_cast<uint8_t>(menu_ref<uint8_t>(0x00ad9b42U) + static_cast<uint8_t>(ent_c));
        const uint8_t vmax = menu_ref<uint8_t>(0x00ad9b43U);
        if (v > vmax) v = vmax;
        menu_ref<uint8_t>(0x00ad9b42U) = v;
        menu_ref<uint8_t>(0x00ad9bc0U) |= 4U;
        return finish();
      }
      give_exp();
      return finish();
    case 0x2a:
    case 0x3a:
      if (mode == 0) {
        menu_ref<uint8_t>(0x00ad9c8cU + stg_idx) |= (item_id == 0x3a) ? 0x20U : 0x0aU;
        CL_Gcs_QueueBanner(0x1eU);
      }
      if (menu_ref<uint8_t>(0x00ad9b43U) < 10U) {
        uint8_t vmax = static_cast<uint8_t>(menu_ref<uint8_t>(0x00ad9b43U) + static_cast<uint8_t>(ent_14));
        if (vmax > 10U) vmax = 10U;
        uint8_t v = static_cast<uint8_t>(menu_ref<uint8_t>(0x00ad9b42U) + static_cast<uint8_t>(ent_c));
        if (v > vmax) v = vmax;
        menu_ref<uint8_t>(0x00ad9b42U) = v;
        menu_ref<uint8_t>(0x00ad9b43U) = vmax;
        return finish();
      }
      give_exp();
      return finish();
    default:
      return finish();
  }
  give_exp();
  return finish();
}

// 0x0042e1f0 FUN_0042e1f0 (CL_Gcs_PostEvent)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Gcs_PostEvent(uint32_t event_id) {
  const uint32_t cmd = event_id & 0xffU;
  const uint8_t arg = static_cast<uint8_t>((event_id >> 8U) & 0xffU);
  const int32_t sarg = static_cast<int8_t>(arg);
  switch (cmd) {
    case 1U:  // Clear flag
      menu_ref<uint8_t>(0x00ad63aeU + arg) = 0U;
      break;
    case 2U:  // Set flag = 1
      menu_ref<uint8_t>(0x00ad63aeU + arg) = 1U;
      break;
    case 3U:  // Inc flag
      menu_ref<uint8_t>(0x00ad63aeU + arg) = static_cast<uint8_t>(menu_ref<uint8_t>(0x00ad63aeU + arg) + 1U);
      break;
    case 4U: {  // Dec flag if > 0
      uint8_t& f = menu_ref<uint8_t>(0x00ad63aeU + arg);
      if (f > 0U) --f;
      break;
    }
    case 5U:  // Stage clear / exit
      menu_ref<uint8_t>(0x00ad61c2U) = 1U;
      menu_ref<uint8_t>(0x00ad63ebU) = arg & 0x3fU;
      menu_ref<uint8_t>(0x00ad63eeU) |= 1U;
      menu_ref<uint16_t>(0x00ad614cU) = 0xffffU;
      menu_ref<uint16_t>(0x00ad2e2cU) = 0U;
      menu_ref<uint16_t>(0x00ad9b4aU) = menu_ref<uint16_t>(0x00adbd34U);
      menu_ref<uint8_t>(0x00ad9b41U) = static_cast<uint8_t>(arg >> 6U);
      break;
    case 6U: CL_StageDoor_SetState(sarg, 0U); break;
    case 7U: CL_StageDoor_SetState(sarg, 1U); break;
    case 8U: CL_StageDoor_SetState(sarg, 2U); break;
    case 9U: CL_StageDoor_SetState(sarg, 3U); break;
    case 10U: CL_Item_Pickup(sarg, 0); break;
    case 0x0bU:  // Run STG group
      menu_ref<uint8_t>(0x00ad6136U) = arg;
      CL_Gcs_RunGroup(cl_ptr32_decode<uint8_t>(menu_ref<uint32_t>(0x00ad61c8U)), static_cast<uint32_t>(sarg));
      break;
    case 0x0cU:
      CL_WaveSpawner_SetGroupClearMode(static_cast<uint32_t>(sarg), 0);
      break;
    case 0x0dU:
      CL_WaveSpawner_SetGroupClearMode(static_cast<uint32_t>(sarg), 1);
      break;
    case 0x0eU: {  // Start registered subscript (0x0050b170)
      const uint8_t slot = menu_ref<uint8_t>(0x00ad62bcU + static_cast<uint32_t>(sarg));
      const uint8_t* ptr = cl_ptr32_decode<const uint8_t>(
          menu_ref<uint32_t>(0x00ad62d0U + static_cast<uint32_t>(sarg) * 4U));
      CL_Gcs_StartSubScript(slot, ptr);
      break;
    }
    default:
      break;
  }
}

// 0x0042e890 FUN_0042e890 (CL_Gcs_TickRegionTriggers)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Gcs_TickRegionTriggers(void) {
  const uint8_t reg = p0_u8()[0x1e24U];  // 0x00adbd4c
  if (reg == 0U || reg >= 16U) {
    menu_ref<uint8_t>(0x00ad61c0U) = 0U;
    menu_ref<uint16_t>(0x00ad61beU) = 0U;
    return;
  }
  const uint8_t* entry = menu_slot_u8(0x00ad6228U) + static_cast<size_t>(reg) * 8U;
  const uint8_t flags = entry[0];
  const uint8_t cond_idx = entry[1];
  const uint8_t max_trig = entry[2];
  const uint16_t hold_req = rd_u16(entry, 4U);
  const uint16_t ev = rd_u16(entry, 6U);
  if (ev == 0U) {
    menu_ref<uint8_t>(0x00ad61c0U) = 0U;
    menu_ref<uint16_t>(0x00ad61beU) = 0U;
    return;
  }
  if (cond_idx != 0U) {
    const uint8_t fval = menu_ref<uint8_t>(0x00ad63aeU + cond_idx);
    if ((flags & 2U) != 0U) {
      if (fval == 0U) {
        menu_ref<uint8_t>(0x00ad61c0U) = 0U;
        menu_ref<uint16_t>(0x00ad61beU) = 0U;
        return;
      }
    } else if (fval != 0U) {
      menu_ref<uint8_t>(0x00ad61c0U) = 0U;
      menu_ref<uint16_t>(0x00ad61beU) = 0U;
      return;
    }
  }
  if ((flags & 4U) != 0U && p0_u8()[0x1df6] != 0U) {
    menu_ref<uint8_t>(0x00ad61c0U) = 0U;
    menu_ref<uint16_t>(0x00ad61beU) = 0U;
    return;
  }
  if (max_trig != 0U && menu_ref<uint8_t>(0x00ad62a8U + reg) >= max_trig) {
    menu_ref<uint8_t>(0x00ad61c0U) = 0U;
    menu_ref<uint16_t>(0x00ad61beU) = 0U;
    return;
  }
  const uint8_t prev_reg = menu_ref<uint8_t>(0x00ad61c0U);
  menu_ref<uint8_t>(0x00ad61c0U) = reg;
  if (hold_req != 0U) {
    uint16_t cnt = (prev_reg == reg) ? menu_ref<uint16_t>(0x00ad61beU) : 0U;
    if (cnt != 0xffffU) ++cnt;
    menu_ref<uint16_t>(0x00ad61beU) = cnt;
    if (cnt < hold_req) return;
  } else if (prev_reg == reg) {
    menu_ref<uint16_t>(0x00ad61beU) = 0U;
    return;
  }
  menu_ref<uint16_t>(0x00ad61beU) = 0U;
  uint8_t& fired = menu_ref<uint8_t>(0x00ad62a8U + reg);
  fired = (fired == 0xfeU || fired == 0xffU) ? 0xffU : static_cast<uint8_t>(fired + 1U);
  CL_Gcs_PostEvent(ev);
}

namespace {
struct ClTutMetaEntry {
  uint8_t excl;
  uint8_t req_stage;
};
// 0x00591600 (65 entries: excl byte +0, req_stage byte +1)
static const ClTutMetaEntry kTutMeta_00591600[65] = {
    { 0U,  0U}, { 0U,  0U}, { 0U,  0U}, { 0U,  0U}, { 0U,  0U},
    { 0U,  0U}, { 0U,  0U}, { 8U,  0U}, { 0U,  1U}, {10U,  0U},
    { 0U,  0U}, { 0U,  0U}, { 0U,  0U}, { 0U,  0U}, { 0U,  0U},
    { 0U,  0U}, { 0U,  0U}, { 0U,  0U}, { 0U,  0U}, { 0U,  0U},
    { 0U,  0U}, { 0U,  0U}, {16U,  0U}, { 0U,  0U}, { 0U,  0U},
    { 0U,  0U}, { 0U,  0U}, { 0U, 17U}, { 0U,  0U}, { 0U,  0U},
    { 0U,  0U}, { 0U,  3U}, { 0U,  4U}, {34U,  4U}, { 0U,  0U},
    { 0U,  0U}, { 0U,  0U}, { 0U,  0U}, { 0U,  0U}, { 0U,  0U},
    { 0U,  0U}, { 0U,  0U}, { 0U,  0U}, { 0U,  0U}, { 0U,  0U},
    { 0U,  0U}, { 0U,  0U}, { 0U,  0U}, { 0U,  0U}, { 0U,  0U},
    { 0U,  0U}, { 0U,  0U}, { 0U,  0U}, { 0U,  0U}, { 0U,  0U},
    { 0U,  0U}, { 0U,  0U}, { 0U,  0U}, { 0U,  0U}, { 0U,  0U},
    { 0U,  0U}, { 0U,  0U}, { 0U,  0U}, { 0U,  0U}, { 0U,  0U},
};
}  // namespace

// 0x0042f120 FUN_0042f120 (CL_Gcs_QueueBanner)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Gcs_QueueBanner(uint32_t banner_id) {
  if (menu_ref<uint8_t>(0x00ad63d5U) == 0U || banner_id == 0U || banner_id >= 0x41U) return;
  uint8_t* unlock = reinterpret_cast<uint8_t*>(
      CL_GLOBAL_PTR(uint32_t, g_StageUnlockSlot, 0x00afd8c0));
  if (unlock[0x34U + banner_id] != 0U) return;
  const uint8_t excl = kTutMeta_00591600[banner_id].excl;
  if (unlock[0x34U + excl] != 0U) return;
  const uint8_t qcnt = menu_ref<uint8_t>(0x00ad63d9U);
  if (qcnt >= 0x10U) return;
  const uint8_t req_stage = kTutMeta_00591600[banner_id].req_stage;
  if (req_stage != 0U) {
    const uint8_t* mc = reinterpret_cast<const uint8_t*>(
        CL_GLOBAL_PTR(uint32_t, g_MissionConfigWork, 0x00ad9b30));
    if (mc[0x10U] != req_stage) return;
  }
  const uint8_t qhead = menu_ref<uint8_t>(0x00ad63d8U);
  unlock[0x34U + banner_id] = 1U;
  menu_ref<uint8_t>(0x00ad63daU + ((qhead + qcnt) & 0x0fU)) = static_cast<uint8_t>(banner_id);
  menu_ref<uint8_t>(0x00ad63d9U) = static_cast<uint8_t>(qcnt + 1U);
}

// 0x0042d370 FUN_0042d370 (CL_MsgQueue_PushDefault)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_MsgQueue_PushDefault(int32_t id) {
  if (id <= 0 || id > 4) {
    CL_MsgQueue_Push(0U, 288.0f, static_cast<uint32_t>(id), 0U);
  }
}

// 0x004fc900 FUN_004fc900 (CL_StageDoor_TickSimple)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_StageDoor_TickSimple(void* actor_obj) {
  const uint32_t phase = CL_GLOBAL_VAR(uint32_t, g_GameUpdatePhase, 0x00acad58);
  if (phase != 0U && phase != 1U) return;
  uint8_t* act = reinterpret_cast<uint8_t*>(actor_obj);
  uint8_t* rig = act + 0x1ae0U;
  uint8_t* root_prs = act + 0x740U;
  CL_BoneNode_ComputeRenderMatFull(
      root_prs, reinterpret_cast<const void*>(static_cast<uintptr_t>(act[0x1e13U])), rig);
  if (act[0x90cU] == 0U) {
    if (rd_i32(act, 0x8fcU) > 0) {
      CL_Actor_UpdateBoneMatrices(act);
      return;
    }
    act[0x90cU] = 0xffU;
  }
  uint8_t* sub_prs = act + 0x1110U;
  CL_BoneNode_ComputeRenderMatFull(sub_prs, root_prs, rig);
  uint8_t* bone0 = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x2e4U));
  CL_BoneNode_ComputeRenderMatFull(bone0 + 0x10U, sub_prs, rig);
  if (CL_GLOBAL_VAR(uint32_t, g_GameUpdatePhase, 0x00acad58) != 1U) return;
  const uint32_t vis = CL_Actor_FrustumTest(act);
  if (vis == 0U) {
    uint8_t* b0 = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x2e4U));
    act[0x90eU] = 0U;
    act[0x12deU] = 0U;
    b0[0x1deU] = 0U;
    uint8_t* b1 = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x2e8U));
    if (b1 != nullptr) { // 0x4fca5a: test %eax,%eax; je 0x4fca70
      uint8_t* par = cl_ptr32_decode<uint8_t>(rd_u32(b1, 0U));
      CL_BoneTree_UpdateRenderSimple(b1, par + 0x10U, rig, 0U);
    }
    const int32_t pass_flag = (act[0x900U] == 0x80U && (act[0x1e47U] & 2U) == 0U) ? 0 : 1;
    CL_Actor_PushRenderQueue(act, pass_flag, 0);
  } else if (vis == 1U) {
    uint8_t* b0 = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x2e4U));
    act[0x90eU] = 2U;
    act[0x12deU] = 2U;
    b0[0x1deU] = 2U;
    uint8_t* b1 = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x2e8U));
    if (b1 != nullptr) { // 0x4fc9f2: test %eax,%eax; je 0x4fca07
      uint8_t* par = cl_ptr32_decode<uint8_t>(rd_u32(b1, 0U));
      CL_BoneTree_UpdateRenderSimple(b1, par + 0x10U, rig, 2U);
    }
    const int32_t pass_flag = (act[0x900U] == 0x80U && (act[0x1e47U] & 2U) == 0U) ? 0 : 1;
    CL_Actor_PushRenderQueue(act, pass_flag, 2);
  } else if (vis == 2U) {
    uint8_t* b1 = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x2e8U));
    if (b1 != nullptr) { // 0x4fc9b4: test %esi,%esi; je 0x4fcaa0
      uint8_t* par = cl_ptr32_decode<uint8_t>(rd_u32(b1, 0U));
      CL_BoneTree_UpdateWorld(b1, par + 0x10U);
    }
  }
}

// 0x004fc740 FUN_004fc740 (CL_StageDoor_TickAnimated)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_StageDoor_TickAnimated(void* actor_obj) {
  uint8_t* act = reinterpret_cast<uint8_t*>(actor_obj);
  uint32_t phase = CL_GLOBAL_VAR(uint32_t, g_GameUpdatePhase, 0x00acad58);
  if (phase == 0U || phase == 1U) {
    CL_GLOBAL_VAR(uint8_t, g_ActorMirrorByte, 0x00afc1d8) = act[0x1e13U];
    if (rd_u16(act, 0x1ceU) < 0x100U) {
      CL_Actor_UpdateDynamicLighting(act);
    }
    CL_Actor_UpdateOpacityByDist(act);
    const int32_t a_prod =
        static_cast<int32_t>(act[0x902U]) *
        static_cast<int32_t>(act[0x901U]) *
        static_cast<int32_t>(act[0x900U]);
    act[0x903U] = static_cast<uint8_t>(a_prod >> 14);
    uint8_t* rig = act + 0x1ae0U;
    uint8_t* root_prs = act + 0x740U;
    CL_BoneNode_ComputeRenderMatFull(
        root_prs, reinterpret_cast<const void*>(static_cast<uintptr_t>(act[0x1e13U])), rig);
    if (act[0x90cU] == 0U) {
      if (rd_i32(act, 0x8fcU) > 0) {
        CL_Actor_UpdateBoneMatrices(act);
        return;
      }
      act[0x90cU] = 0xffU;
    }
    uint8_t* sub_prs = act + 0x1110U;
    CL_BoneNode_ComputeRenderMatFull(sub_prs, root_prs, rig);
    uint8_t* bone0 = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x2e4U));
    CL_BoneNode_ComputeRenderMatFull(bone0 + 0x10U, sub_prs, rig);
    phase = CL_GLOBAL_VAR(uint32_t, g_GameUpdatePhase, 0x00acad58);
    if (phase == 1U) {
      const uint32_t vis = CL_Actor_FrustumTest(act);
      if (vis == 0U) {
        uint8_t* b1 = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x2e8U));
        uint8_t* par = cl_ptr32_decode<uint8_t>(rd_u32(b1, 0U));
        CL_BoneTree_UpdateRenderFast(b1, par + 0x10U, rig);
        const int32_t pass_flag = (act[0x903U] == 0x80U && (act[0x1e47U] & 2U) == 0U) ? 0 : 1;
        CL_Actor_PushRenderQueue(act, pass_flag, 0);
      } else if (vis == 1U) {
        uint8_t* b1 = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x2e8U));
        uint8_t* par = cl_ptr32_decode<uint8_t>(rd_u32(b1, 0U));
        CL_BoneTree_UpdateRenderFull(b1, par + 0x10U, rig);
        const int32_t pass_flag = (act[0x903U] == 0x80U && (act[0x1e47U] & 2U) == 0U) ? 0 : 1;
        CL_Actor_PushRenderQueue(act, pass_flag, 1);
      } else if (vis == 2U) {
        uint8_t* b1 = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x2e8U));
        uint8_t* par = cl_ptr32_decode<uint8_t>(rd_u32(b1, 0U));
        CL_BoneTree_UpdateWorld(b1, par + 0x10U);
      }
      CL_ShadowQueue_PushActor(act);
      phase = CL_GLOBAL_VAR(uint32_t, g_GameUpdatePhase, 0x00acad58);
    }
  }
  if (phase == 0U || phase == 1U) {
    const uint32_t cb_slot_h = rd_u32(act, 0x1e54U);
    if (cb_slot_h != 0U) { // 0x4fc8d9: test %eax,%eax; je 0x4fc8ed
      const uint32_t cb_fn_h = rd_u32(cl_ptr32_decode<const uint8_t>(cb_slot_h), 0U);
      if (cb_fn_h != 0U) { // 0x4fc8df: test %eax,%eax; je 0x4fc8ed
        typedef void (CL_CDECL* ExtraCb)(void*, uint32_t, uint32_t);
        reinterpret_cast<ExtraCb>(cl_ptr32_decode<void>(cb_fn_h))(act, 0U, 0U);
      }
    }
  }
}

// 0x00416730 FUN_00416730 (CL_StageDoor_SetHudFlag)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_StageDoor_SetHudFlag(uint32_t id, uint8_t val) {
  uint8_t* base = CL_GLOBAL_PTR(uint8_t, g_StageDoorFlags, 0x0067354c);
  const size_t off = static_cast<size_t>(id) * 2U;
  switch (val) {
    case 0U:
    case 2U: {
      wr_u16(base, off, 0U);
      wr_u16(base, 0x20U + off, 0U);
      break;
    }
    case 1U: {
      wr_u16(base, off, 0x0100U);
      wr_u16(base, 0x20U + off, 0x0100U);
      break;
    }
    case 3U: {
      wr_u16(base, off, 1U);
      wr_u16(base, 0x20U + off, 1U);
      wr_u16(base, 0x40U + off, static_cast<uint16_t>(rd_u16(base, 0x40U + off) ^ 1U));
      break;
    }
    default:
      break;
  }
}

// ============================================================================
// Wave Spawner Pool & Ticks (0x00506d70..0x00507980)
// Exact 0xc0-byte slot layout: +0x50/+0x54=magic, +0x58..+0x97=actors[16],
// +0x98=prev, +0x9c=next, +0xa0=tick_fn_id/ptr, +0xac=count, +0xad=kind, +0xaf=group_id
// ============================================================================

// 0x00506da0 FUN_00506da0 (CL_WaveSpawner_InitPool)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_WaveSpawner_InitPool(void) {
  wr_u8(wave_pool_u8(0x00b1e819U), 0U, 0U);
  wr_u8(wave_pool_u8(0x00b1e81aU), 0U, 0U);
  wr_u32(wave_pool_u8(0x00b1e7d0U), 0U, 0U);
  wr_u32(wave_pool_u8(0x00b1e7d4U), 0U, 0U);
  wr_u8(wave_pool_u8(0x00b1e818U), 0U, 16U);

  for (uint32_t i = 0U; i < 16U; ++i) {
    const uint32_t slot_va = 0x00b1dbd0U + (15U - i) * 0xc0U;
    wr_u32(wave_pool_u8(0x00b1e7d8U), i * 4U, cl_ptr32_encode(wave_pool_u8(slot_va)));
  }
}

// 0x00506d70 FUN_00506d70 (CL_WaveSpawner_ResetGlobalState)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_WaveSpawner_ResetGlobalState(void) {
  menu_ref<uint8_t>(0x00ad614bU) = 1U;
  menu_ref<uint8_t>(0x00ad6389U) = 0U;
  menu_ref<uint8_t>(0x00ad6388U) = 0U;
  menu_ref<uint8_t>(0x00ad6384U) = 0U;
  menu_ref<uint32_t>(0x00ad6378U) = 0U;
  menu_ref<uint16_t>(0x00ad614cU) = 0U;
  menu_ref<uint8_t>(0x00ad63eeU) &= 0xfdU;
}

// 0x00506e20 FUN_00506e20 (CL_WaveSpawner_Alloc)
// @verified: emu_ab
// @vita: yes
extern "C" void* CL_CDECL CL_WaveSpawner_Alloc(void) {
  uint8_t avail = rd_u8(wave_pool_u8(0x00b1e818U), 0U);
  if (avail == 0U) return nullptr;
  --avail;
  wr_u8(wave_pool_u8(0x00b1e818U), 0U, avail);
  const uint32_t tok = rd_u32(wave_pool_u8(0x00b1e7d8U), static_cast<size_t>(avail) * 4U);
  uint8_t* sp = reinterpret_cast<uint8_t*>(cl_ptr32_decode(tok));
  if (!sp) return nullptr; /* 0x506e4b: cmp %ebx,%edx; je 0x506ee9 */
  std::memset(sp, 0, 0xc0U);

  const uint32_t head_tok = rd_u32(wave_pool_u8(0x00b1e7d0U), 0U);
  if (head_tok != 0U) {
    uint8_t* head = reinterpret_cast<uint8_t*>(cl_ptr32_decode(head_tok));
    if (head) wr_u32(head, 0x98U, tok);
  }
  wr_u32(sp, 0x9cU, head_tok);
  wr_u32(sp, 0x98U, 0U);
  wr_u8(sp, 0xadU, 0U);
  wr_u8(sp, 0xaeU, 0U);
  wr_u8(sp, 0xafU, 0xffU);
  wr_u32(wave_pool_u8(0x00b1e7d0U), 0U, tok);
  wr_u8(wave_pool_u8(0x00b1e819U), 0U, static_cast<uint8_t>(rd_u8(wave_pool_u8(0x00b1e819U), 0U) + 1U));
  wr_u32(sp, 0x50U, 0x76543210U);
  wr_u32(sp, 0x54U, 0xfedcba98U);
  wr_f32(sp, 0x3cU, 1.0f);
  wr_f32(sp, 0x40U, 1024.0f);
  wr_f32(sp, 0x44U, 1024.0f);
  wr_f32(sp, 0x48U, 1024.0f);
  return sp;
}

// 0x00506ef0 FUN_00506ef0 (CL_WaveSpawner_ReleaseSlot)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_WaveSpawner_ReleaseSlot(void* spawner) {
  uint8_t* sp = reinterpret_cast<uint8_t*>(spawner);
  wr_u8(sp, 0xafU, 0U);
  const uint32_t sp_tok = cl_ptr32_encode(sp);
  const uint32_t next_tok = rd_u32(sp, 0x9cU);
  const uint32_t prev_tok = rd_u32(sp, 0x98U);

  if (rd_u32(wave_pool_u8(0x00b1e7d4U), 0U) == sp_tok) {
    wr_u32(wave_pool_u8(0x00b1e7d4U), 0U, next_tok);
  }
  if (prev_tok != 0U) {
    uint8_t* prev = reinterpret_cast<uint8_t*>(cl_ptr32_decode(prev_tok));
    if (prev) wr_u32(prev, 0x9cU, next_tok);
  } else {
    wr_u32(wave_pool_u8(0x00b1e7d0U), 0U, next_tok);
  }
  if (next_tok != 0U) {
    uint8_t* next = reinterpret_cast<uint8_t*>(cl_ptr32_decode(next_tok));
    if (next) wr_u32(next, 0x98U, prev_tok);
  }
  const uint8_t cur_cnt = rd_u8(wave_pool_u8(0x00b1e819U), 0U);
  if (cur_cnt > 0U) {
    const uint8_t next_cnt = static_cast<uint8_t>(cur_cnt - 1U);
    wr_u8(wave_pool_u8(0x00b1e819U), 0U, next_cnt);
    if (next_cnt == 0U) {
      extern void CL_CDECL CL_Bgm_SwitchCalmBattle(int32_t dir);
      CL_Bgm_SwitchCalmBattle(-1);
    }
  }
  const uint8_t avail = rd_u8(wave_pool_u8(0x00b1e818U), 0U);
  if (avail < 16U) {
    wr_u32(wave_pool_u8(0x00b1e7d8U), static_cast<size_t>(avail) * 4U, sp_tok);
    wr_u8(wave_pool_u8(0x00b1e818U), 0U, static_cast<uint8_t>(avail + 1U));
  }
}

// 0x00507780 FUN_00507780 (CL_WaveSpawner_CheckEmpty)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_WaveSpawner_CheckEmpty(uint8_t* sp) {
  std::memcpy(sp + 0x10U, sp, 16U);
  if (rd_u8(sp, 0xacU) == 0U) {
    CL_WaveSpawner_ReleaseSlot(sp);
  }
}

// 0x005077c0 FUN_005077c0 (CL_WaveSpawner_CountAlive)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_WaveSpawner_CountAlive(uint8_t* sp) {
  const uint32_t cnt = rd_u8(sp, 0xacU);
  int32_t sum_hp = 0;
  for (uint32_t i = 0U; i < cnt; ++i) {
    const uint32_t tok = rd_u32(sp, 0x58U + i * 4U);
    if (tok != 0U) {
      const uint8_t* act = reinterpret_cast<const uint8_t*>(cl_ptr32_decode(tok));
      if (act) sum_hp += rd_i16(act, 0x1e0cU);
    }
  }
  if (sum_hp != 0) {
    menu_ref<uint8_t>(0x00ad6148U) = 2U;
  } else {
    menu_ref<uint8_t>(0x00ad6148U) = 0U;
    menu_ref<uint8_t>(0x00ad614aU) = 1U;
  }
  menu_ref<int16_t>(0x00ad6150U) = static_cast<int16_t>(sum_hp);
  menu_ref<uint32_t>(0x00ad6144U) = 0U;
  CL_WaveSpawner_CheckEmpty(sp);
}

// 0x00507240 FUN_00507240 (CL_WaveSpawner_RecordWaypoint)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_WaveSpawner_RecordWaypoint(float min_dist_sq) {
  uint8_t idx = menu_ref<uint8_t>(0x00ad2e9cU);
  const float* cur_pos = reinterpret_cast<const float*>(menu_slot_u8(0x00ada678U));
  const float* prev_wp = reinterpret_cast<const float*>(menu_slot_u8(0x00ad30fcU + static_cast<uint32_t>(idx) * 16U));
  if (CL_Vec3_DistXZSq(cur_pos, prev_wp) <= min_dist_sq) {
    return 0U;
  }
  idx = static_cast<uint8_t>(idx + 1U);
  float* dst = reinterpret_cast<float*>(menu_slot_u8(0x00ad30fcU + static_cast<uint32_t>(idx) * 16U));
  std::memcpy(dst, cur_pos, 16U);
  menu_ref<uint8_t>(0x00ad2e9cU) = idx;
  const uint8_t total = menu_ref<uint8_t>(0x00ad2eaeU);
  if (total < 255U) {
    menu_ref<uint8_t>(0x00ad2eaeU) = static_cast<uint8_t>(total + 1U);
  }
  return 1U;
}

// 0x00507030 FUN_00507030 (CL_WaveSpawner_ClearForceKill)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_WaveSpawner_ClearForceKill(uint8_t* sp) {
  uint32_t rem = rd_u8(sp, 0xacU);
  size_t off = 0x58U;
  while (rem != 0U && off < 0x98U) {
    const uint32_t act_tok = rd_u32(sp, off);
    if (act_tok != 0U) {
      uint8_t* act = reinterpret_cast<uint8_t*>(cl_ptr32_decode(act_tok));
      if (rd_u32(act, 0U) != 0U &&
          !(act[0x1df7U] == 0x11U && rd_u16(act, 0x1e0cU) == 0U) &&
          act[0x1dfbU] != 6U) {
        act[0x1dfbU] = 6U;
        wr_u16(act, 0x1e42U, 0U);
        act[0x1e45U] = 0U;
        CL_Actor_SetState(act, 0x11U);
      }
      --rem;
    }
    off += 4U;
  }
  if (rd_u8(sp, 0xacU) == 0U) {
    if ((rd_u8(sp, 0xadU) & 0x80U) != 0U) {
      wr_u8(wave_pool_u8(0x00b1e81aU), 0U,
            static_cast<uint8_t>(rd_u8(wave_pool_u8(0x00b1e81aU), 0U) - 1U));
    }
    CL_WaveSpawner_ReleaseSlot(sp);
  }
}

// 0x005070c0 FUN_005070c0 (CL_WaveSpawner_ClearForceKillNoDrop)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_WaveSpawner_ClearForceKillNoDrop(uint8_t* sp) {
  uint32_t rem = rd_u8(sp, 0xacU);
  size_t off = 0x58U;
  while (rem != 0U && off < 0x98U) {
    const uint32_t act_tok = rd_u32(sp, off);
    if (act_tok != 0U) {
      uint8_t* act = reinterpret_cast<uint8_t*>(cl_ptr32_decode(act_tok));
      if (rd_u32(act, 0U) != 0U &&
          !(act[0x1df7U] == 0x11U && rd_u16(act, 0x1e0cU) == 0U) &&
          act[0x1dfbU] != 6U) {
        act[0x1dfbU] = 6U;
        wr_u16(act, 0x1e42U, 0U);
        act[0x1e45U] = 0U;
        CL_Actor_SetState(act, 0x11U);
        act[0x1e48U] = 0U;
      }
      --rem;
    }
    off += 4U;
  }
  if (rd_u8(sp, 0xacU) == 0U) {
    if ((rd_u8(sp, 0xadU) & 0x80U) != 0U) {
      wr_u8(wave_pool_u8(0x00b1e81aU), 0U,
            static_cast<uint8_t>(rd_u8(wave_pool_u8(0x00b1e81aU), 0U) - 1U));
    }
    CL_WaveSpawner_ReleaseSlot(sp);
  }
}

// 0x00507160 FUN_00507160 (CL_WaveSpawner_ClearImmediate)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_WaveSpawner_ClearImmediate(uint8_t* sp) {
  uint32_t rem = rd_u8(sp, 0xacU);
  size_t off = 0x58U;
  while (rem != 0U && off < 0x98U) {
    const uint32_t act_tok = rd_u32(sp, off);
    if (act_tok != 0U) {
      uint8_t* act = reinterpret_cast<uint8_t*>(cl_ptr32_decode(act_tok));
      if (rd_u32(act, 0U) != 0U) {
        wr_u16(act, 0x1e42U, 0U);
        act[0x1e45U] = 0U;
        CL_Enemy_FreeAndDrop(act);
      }
      --rem;
    }
    off += 4U;
  }
  if (rd_u8(sp, 0xacU) == 0U) {
    if ((rd_u8(sp, 0xadU) & 0x80U) != 0U) {
      wr_u8(wave_pool_u8(0x00b1e81aU), 0U,
            static_cast<uint8_t>(rd_u8(wave_pool_u8(0x00b1e81aU), 0U) - 1U));
    }
    CL_WaveSpawner_ReleaseSlot(sp);
  }
}

// 0x00507a60 FUN_00507a60 (CL_WaveSpawner_TickSpawnStep)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_WaveSpawner_TickSpawnStep(uint8_t* sp) {
  CL_WaveSpawner_TrySpawnStep(sp);
}

// 0x005071d0 FUN_005071d0 (CL_WaveSpawner_SetGroupClearMode)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_WaveSpawner_SetGroupClearMode(uint32_t group_id, int32_t mode) {
  typedef void (CL_CDECL* ClearFn)(uint8_t*);
  static const ClearFn kClearFns[3] = {
    &CL_WaveSpawner_ClearImmediate,
    &CL_WaveSpawner_ClearForceKill,
    &CL_WaveSpawner_ClearForceKillNoDrop
  };
  uint32_t tok = rd_u32(wave_pool_u8(0x00b1e7d0U), 0U);
  while (tok != 0U) {
    uint8_t* sp = reinterpret_cast<uint8_t*>(cl_ptr32_decode(tok));
    const uint32_t next_tok = rd_u32(sp, 0x9cU);
    if (rd_u8(sp, 0xafU) == static_cast<uint8_t>(group_id)) {
      wr_u8(sp, 0xafU, 0xffU);
      const uint32_t fn_tok = cl_ptr32_encode(
          reinterpret_cast<const void*>(kClearFns[static_cast<uint32_t>(mode)]));
      wr_u32(sp, 0xa0U, fn_tok);
      const uint8_t flg = rd_u8(sp, 0xadU);
      if ((flg & 0x80U) == 0U) {
        wr_u8(sp, 0xadU, flg | 0x80U);
        wr_u8(wave_pool_u8(0x00b1e81aU), 0U,
              static_cast<uint8_t>(rd_u8(wave_pool_u8(0x00b1e81aU), 0U) + 1U));
      }
    }
    tok = next_tok;
  }
}

// 0x00507860 FUN_00507860 (CL_WaveSpawner_CanSpawnNext)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_WaveSpawner_CanSpawnNext(uint8_t* sp) {
  std::memcpy(sp + 0x10U, sp, 16U);
  std::memcpy(sp + 0x30U, sp, 16U);
  if (rd_u8(sp, 0xbbU) == 0U) return 0U;
  const uint8_t* cfg = reinterpret_cast<const uint8_t*>(cl_ptr32_decode(rd_u32(sp, 0xb4U)));
  if (rd_u8(cfg, 0x16U) != 0U) {
    const uint8_t cond_idx = rd_u8(cfg, 0x16U);
    if (menu_ref<uint8_t>(0x00ad63aeU + cond_idx) == 0U) return 0U;
  }
  const uint8_t max_waves = rd_u8(cfg, 0x1aU);
  if (max_waves != 0U && rd_u8(sp, 0xbaU) >= max_waves) return 0U;
  const int32_t live = static_cast<int32_t>(rd_u8(sp, 0xacU)) - static_cast<int32_t>(rd_u8(sp, 0xb0U));
  return (live < static_cast<int32_t>(rd_u8(cfg, 0x19U))) ? 1U : 0U;
}

// 0x00506de0 FUN_00506de0 (CL_WaveSpawner_TickAll)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_WaveSpawner_TickAll(void) {
  if (CL_GLOBAL_VAR(uint32_t, g_GameUpdatePhase, 0x00acad58) != 0U) return;
  uint32_t cur_tok = rd_u32(wave_pool_u8(0x00b1e7d0U), 0U);
  while (cur_tok != 0U) {
    uint8_t* sp = reinterpret_cast<uint8_t*>(cl_ptr32_decode(cur_tok));
    const uint32_t next_tok = rd_u32(sp, 0x9cU);
    wr_u32(wave_pool_u8(0x00b1e7d4U), 0U, next_tok);
    const uint32_t fn_tok = rd_u32(sp, 0xa0U);
    if (fn_tok != 0U) { // 0x506e04: test %ecx,%ecx; je 0x506e0e
      typedef void (CL_CDECL* SpawnerFn)(void*);
      reinterpret_cast<SpawnerFn>(cl_ptr32_decode<void>(fn_tok))(sp);
    }
    cur_tok = rd_u32(wave_pool_u8(0x00b1e7d4U), 0U);
  }
}

// ============================================================================
// Stage Items / Soul Gems / Pickups (0x00507fe0..0x00508ee0)
// ============================================================================

// 0x005080a0 FUN_005080a0 (CL_StageItem_Free)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_StageItem_Free(void* item_ptr) {
  extern uint32_t CL_CDECL CL_Actor_ReleaseRenderHandles(void* actor_sub);
  uint8_t* item = reinterpret_cast<uint8_t*>(item_ptr);
  CL_Actor_ReleaseRenderHandles(item + 0x30U);
  CL_Stage_UnbindActorSlot(item);
  const uint32_t tok = cl_ptr32_encode(item);
  const uint32_t prev_tok = rd_u32(item, 0x08U);
  const uint32_t next_tok = rd_u32(item, 0x0cU);
  if (menu_ref<uint32_t>(0x00ad619cU) == tok) {
    menu_ref<uint32_t>(0x00ad619cU) = next_tok;
  }
  if (next_tok == 0U) {
    menu_ref<uint32_t>(0x00ad6198U) = prev_tok;
    if (prev_tok == 0U) {
      menu_ref<uint32_t>(0x00ad6194U) = 0U;
    } else {
      uint8_t* p = reinterpret_cast<uint8_t*>(cl_ptr32_decode(prev_tok));
      if (p) wr_u32(p, 0x0cU, 0U);
    }
  } else if (prev_tok == 0U) {
    menu_ref<uint32_t>(0x00ad6194U) = next_tok;
    uint8_t* n = reinterpret_cast<uint8_t*>(cl_ptr32_decode(next_tok));
    if (n) wr_u32(n, 0x08U, 0U);
  } else {
    uint8_t* p = reinterpret_cast<uint8_t*>(cl_ptr32_decode(prev_tok));
    uint8_t* n = reinterpret_cast<uint8_t*>(cl_ptr32_decode(next_tok));
    if (p) wr_u32(p, 0x0cU, next_tok);
    if (n) wr_u32(n, 0x08U, prev_tok);
  }
  if (menu_ref<uint16_t>(0x00ad61b6U) > 0U) {
    menu_ref<uint16_t>(0x00ad61b6U) = static_cast<uint16_t>(menu_ref<uint16_t>(0x00ad61b6U) - 1U);
  }
  CL_VfsPool_Free(item, 1);
}

// 0x005082d0 FUN_005082d0 (CL_StageItems_ReleaseCpcCache)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_StageItems_ReleaseCpcCache(void) {
  while (menu_ref<uint32_t>(0x00ad6194U) != 0U && menu_ref<uint16_t>(0x00ad61b6U) != 0U) {
    CL_StageItem_Free(cl_ptr32_decode(menu_ref<uint32_t>(0x00ad6194U)));
  }
}

// 0x00508300 FUN_00508300 (CL_StageItems_ReleaseTexCache)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_StageItems_ReleaseTexCache(void) {
  const uint32_t tok = rd_u32(item_work_u8(0x00b1e928U), 0U);
  if (tok != 0U) {
    CL_VfsPool_Free(cl_ptr32_decode(tok), 0);
    wr_u32(item_work_u8(0x00b1e928U), 0U, 0U);
  }
  const uint32_t tex = rd_u32(item_work_u8(0x00b1e924U), 0U);
  if (tex != 0U) {
    CL_2DTex_FreeHandle(cl_ptr32_decode(tex));
    wr_u32(item_work_u8(0x00b1e924U), 0U, 0U);
  }
}

// 0x004ea350 FUN_004ea350 (CL_StageItem_InitOrbGlow)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_StageItem_InitOrbGlow(void* item_ptr) {
  static const uint32_t kOrbGlowColors597ab0[64] = {
    0x80ffffffU, 0x80ffffffU, 0x80ffffffU, 0x80ffffffU, 0x80ffffffU, 0x80202860U, 0x80202880U, 0x80508030U,
    0x80805030U, 0x80508030U, 0x80805030U, 0x80306090U, 0x802028a0U, 0x8060c040U, 0x80c06040U, 0x802028c0U,
    0x80ffffffU, 0x80ffffffU, 0x80ffffffU, 0x80ffffffU, 0x80ffffffU, 0x80ffffffU, 0x80ffffffU, 0x80ffffffU,
    0x80ffffffU, 0x8060c040U, 0x80c06040U, 0x804070b0U, 0x80806030U, 0x80a07040U, 0x80202860U, 0x80ffffffU,
    0x80ffffffU, 0x80ffffffU, 0x80ffffffU, 0x80ffffffU, 0x80ffffffU, 0x80406030U, 0x80508038U, 0x80508030U,
    0x80806030U, 0x80508030U, 0x80306090U, 0x80306090U, 0x8064a040U, 0x8060c040U, 0x80a07040U, 0x8078c048U,
    0x80ffffffU, 0x80ffffffU, 0x80ffffffU, 0x80ffffffU, 0x80ffffffU, 0x80ffffffU, 0x80ffffffU, 0x80ffffffU,
    0x80ffffffU, 0x8060c040U, 0x804070b0U, 0x804070b0U, 0x80806030U, 0x80a07040U, 0x80508038U, 0x80ffffffU,
  };
  uint8_t* item = reinterpret_cast<uint8_t*>(item_ptr);
  wr_u32(item, 0x8f8U, CL_Unk004881e0());
  uint8_t* sp = CL_HudSpritePoolA_Alloc();
  wr_u32(item, 0x8fcU, cl_ptr32_encode(sp));
  if (sp != nullptr) { // 0x4ea370: cmp %ecx,%eax; je 0x4ea47f
    wr_f32(sp, 8U, 25.0f);
    std::memcpy(sp + 0x20U, item + 0x40U, 16U);
    wr_f32(sp, 0x2cU, 1.0f);
    wr_f32(sp, 0x24U, rd_f32(sp, 0x24U) - 2.0f);
    const uint32_t col = kOrbGlowColors597ab0[static_cast<uint8_t>(item[0x21U]) & 0x3fU];
    wr_f32(sp, 0x30U, static_cast<float>(col & 0xffU) * 0.0078125f);
    wr_f32(sp, 0x34U, static_cast<float>((col >> 8U) & 0xffU) * 0.0078125f);
    wr_f32(sp, 0x38U, static_cast<float>((col >> 16U) & 0xffU) * 0.0078125f);
    wr_f32(sp, 0x3cU, static_cast<float>((col >> 24U) & 0xffU) * 0.0078125f);
  }
  wr_u32(item, 0x900U, 0U);
}

// 0x004eaa90 FUN_004eaa90 (CL_StageItem_FreeOrbGlow)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_StageItem_FreeOrbGlow(void* item_ptr) {
  uint8_t* item = reinterpret_cast<uint8_t*>(item_ptr);
  CL_Unk00488200(static_cast<int32_t>(rd_u32(item, 0x8f8U)));
  CL_HudSpritePoolA_Free(cl_ptr32_decode<uint8_t>(rd_u32(item, 0x8fcU)));
}

// 0x004e9080 FUN_004e9080 (CL_StageItem_UpdateFadeByDist)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_StageItem_UpdateFadeByDist(void* item_ptr) {
  uint8_t* item = reinterpret_cast<uint8_t*>(item_ptr);
  const uint8_t* cam = cl_ptr32_decode<const uint8_t>(
      CL_GLOBAL_VAR(uint32_t, g_ActiveCameraPtr, 0x00ad6408));
  const float ratio = static_cast<float>(rd_i32(item, 0x1ecU)) / rd_f32(cam, 8U);
  if (ratio < 0.30000001192092896f && item[0x1f2U] != 0U) {
    wr_u16(item, 0x8f6U, static_cast<uint16_t>((rd_u16(item, 0x8f6U) & 0xfff7U) | 4U));
  }
  if (ratio > 0.4000000059604645f && item[0x1f2U] != 0x80U) {
    wr_u16(item, 0x8f6U, static_cast<uint16_t>((rd_u16(item, 0x8f6U) & 0xfffbU) | 8U));
  }
  uint16_t flg = rd_u16(item, 0x8f6U);
  if ((flg & 8U) != 0U) {
    if (item[0x1f2U] < 0x70U) {
      item[0x1f2U] = static_cast<uint8_t>(item[0x1f2U] + 0x10U);
    } else {
      item[0x1f2U] = 0x80U;
      wr_u16(item, 0x8f6U, static_cast<uint16_t>(flg & 0xfff3U));
    }
  }
  flg = rd_u16(item, 0x8f6U);
  if ((flg & 4U) != 0U) {
    if (item[0x1f2U] > 0x10U) {
      item[0x1f2U] = static_cast<uint8_t>(item[0x1f2U] - 0x10U);
    } else {
      item[0x1f2U] = 0U;
      wr_u16(item, 0x8f6U, static_cast<uint16_t>(flg & 0xfff3U));
    }
  }
}

// 0x004e7d20 FUN_004e7d20 (CL_DrawQueue1_PushFlag1)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_DrawQueue1_PushFlag1(uint8_t* node_p30, int32_t flag) {
  node_p30[0x1ceU] = 1U;
  CL_DrawQueue1_Push(cl_ptr32_encode(node_p30), flag);
}

// 0x004ea710 FUN_004ea710 (CL_StageItem_EmitOrbGlowPkt)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_StageItem_EmitOrbGlowPkt(void* item_ptr, uintptr_t out_pkt) {
  static const uint32_t kOrbGlowColors597ab0[64] = {
    0x80ffffffU, 0x80ffffffU, 0x80ffffffU, 0x80ffffffU, 0x80ffffffU, 0x80202860U, 0x80202880U, 0x80508030U,
    0x80805030U, 0x80508030U, 0x80805030U, 0x80306090U, 0x802028a0U, 0x8060c040U, 0x80c06040U, 0x802028c0U,
    0x80ffffffU, 0x80ffffffU, 0x80ffffffU, 0x80ffffffU, 0x80ffffffU, 0x80ffffffU, 0x80ffffffU, 0x80ffffffU,
    0x80ffffffU, 0x8060c040U, 0x80c06040U, 0x804070b0U, 0x80806030U, 0x80a07040U, 0x80202860U, 0x80ffffffU,
    0x80ffffffU, 0x80ffffffU, 0x80ffffffU, 0x80ffffffU, 0x80ffffffU, 0x80406030U, 0x80508038U, 0x80508030U,
    0x80806030U, 0x80508030U, 0x80306090U, 0x80306090U, 0x8064a040U, 0x8060c040U, 0x80a07040U, 0x8078c048U,
    0x80ffffffU, 0x80ffffffU, 0x80ffffffU, 0x80ffffffU, 0x80ffffffU, 0x80ffffffU, 0x80ffffffU, 0x80ffffffU,
    0x80ffffffU, 0x8060c040U, 0x804070b0U, 0x804070b0U, 0x80806030U, 0x80a07040U, 0x80508038U, 0x80ffffffU,
  };
  uint8_t* item = reinterpret_cast<uint8_t*>(item_ptr);
  int32_t qwc = 0;
  qwc += CL_Gs_WriteReg(6U, 0, 0xe9343700U, 0x2006a701U, out_pkt + static_cast<uintptr_t>(qwc) * 0x10U);
  qwc += CL_Gs_WriteReg(8U, 0, 0x005fd60aU, 0x7cU, out_pkt + static_cast<uintptr_t>(qwc) * 0x10U);
  qwc += CL_Gs_WriteReg(0x42U, 0, 0x48U, 0x80U, out_pkt + static_cast<uintptr_t>(qwc) * 0x10U);
  qwc += CL_Gs_WriteReg(0x47U, 0, 0x00071001U, 0U, out_pkt + static_cast<uintptr_t>(qwc) * 0x10U);

  float pos[4];
  std::memcpy(pos, item + 0x40U, 16U);
  pos[1] -= 6.0f;
  pos[3] = 1.0f;
  const float segs[4][8] = {
    { -12.0f, -12.0f, 0.0f, 1.0f,   0.0f,   0.0f, 0.0f, 1.0f },
    {  12.0f, -12.0f, 0.0f, 1.0f,   0.0f,   0.0f, 0.0f, 1.0f },
    { -12.0f,  12.0f, 0.0f, 1.0f,   0.0f,   0.0f, 0.0f, 1.0f },
    {  12.0f,  12.0f, 0.0f, 1.0f,   0.0f,   0.0f, 0.0f, 1.0f },
  };
  const uint32_t uvs[8] = {
    0x3eb04000U, 0x3b800000U, 0x3f800000U, 0x00000000U,
    0x3ebfc000U, 0x3e7c0000U, 0x3f800000U, 0x00000000U,
  };
  const uint32_t col = kOrbGlowColors597ab0[static_cast<uint8_t>(item[0x21U]) & 0x3fU];
  const int32_t pulse = static_cast<int32_t>(std::sin(rd_f32(item, 0x900U)) * 4.0f + 30.0f) + CL_Fx_RandMod(3);
  const int32_t alpha = (((pulse * static_cast<int32_t>(item[0x1fcU])) / 255) * static_cast<int32_t>(item[0x1f3U])) >> 7;
  const int32_t rgba[8] = {
    static_cast<int32_t>(col & 0xffU),
    static_cast<int32_t>((col >> 8U) & 0xffU),
    static_cast<int32_t>((col >> 16U) & 0xffU),
    alpha,
    static_cast<int32_t>(col & 0xffU),
    static_cast<int32_t>((col >> 8U) & 0xffU),
    static_cast<int32_t>((col >> 16U) & 0xffU),
    alpha,
  };
  const uint8_t* cam = cl_ptr32_decode<const uint8_t>(
      CL_GLOBAL_VAR(uint32_t, g_ActiveCameraPtr, 0x00ad6408));
  float world[16];
  float mvp[16];
  CL_Mat4_SetRowsAddPosProxy(world, reinterpret_cast<const float*>(cam + 0x1f0U), pos);
  CL_Mat4_MulRevProxy(mvp, reinterpret_cast<const float*>(cam + 0xf0U), world);
  for (int32_t i = 0; i < 4; ++i) {
    qwc += static_cast<int32_t>(CL_Fx_DrawProjectedLine(mvp, segs[i], uvs, rgba, -10.0f, 0x56U));
  }
  qwc += static_cast<int32_t>(CL_D3D_PrepareAdditiveRenderState());
  return qwc;
}

// 0x004ea5d0 FUN_004ea5d0 (CL_StageItem_DrawOrbTrail)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_StageItem_DrawOrbTrail(void* item_ptr) {
  uint8_t* item = reinterpret_cast<uint8_t*>(item_ptr);
  if (item[0x1fcU] == 0U) return;
  float ang = rd_f32(item, 0x900U) + 0.06981316953897476f;
  wr_f32(item, 0x900U, ang);
  CL_WrapAnglePi(reinterpret_cast<float*>(item + 0x900U));

  uintptr_t& cmd_ptr = CL_GLOBAL_VAR(uintptr_t, g_RenderCmdPtr, 0x007b4180);
  const uintptr_t base = cmd_ptr;
  const uintptr_t buf_end =
      reinterpret_cast<uintptr_t>(CL_GLOBAL_PTR(uint8_t, g_RenderCmdPool, 0x007b4188)) + 0xc0000U +
      static_cast<uintptr_t>(CL_GLOBAL_VAR(uint32_t, g_GpuActiveBufIdx, 0x00ad9d30)) * 0xc0000U;
  if (static_cast<int32_t>(static_cast<uint32_t>(buf_end - base) & 0xfffffff0U) > 0x800) {
    const int32_t qwc = CL_StageItem_EmitOrbGlowPkt(item, base + 0x10U);
    if (qwc != 0) {
      CL_NoOpLog();
    }
    cmd_ptr += static_cast<uintptr_t>(qwc + 2) * 0x10U;
  }
  float pos[4];
  std::memcpy(pos, item + 0x40U, 16U);
  pos[1] -= 6.0f;
  const uint8_t* cam = cl_ptr32_decode<const uint8_t>(
      CL_GLOBAL_VAR(uint32_t, g_ActiveCameraPtr, 0x00ad6408));
  float diff[4];
  float scaled[4];
  float sample[4];
  CL_Vec4_Sub(diff, reinterpret_cast<const float*>(cam + 0x10U), pos);
  CL_Vec3_NormalizeScaleCopyW(scaled, diff, 4.0f);
  CL_Vec4_Add(sample, pos, scaled);
  const uint8_t b5 = static_cast<uint8_t>((static_cast<int32_t>(item[0x1fcU]) * 48) / 255);
  CL_Fx_PushTrailSample(static_cast<int32_t>(rd_u32(item, 0x8f8U)), 0U,
                        reinterpret_cast<const uint32_t*>(sample), 0.1f, b5, 0x80U);
}

// 0x00507b90 FUN_00507b90 (CL_StageItem_RenderOrb)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_StageItem_RenderOrb(void* item_ptr) {
  uint8_t* item = reinterpret_cast<uint8_t*>(item_ptr);
  const uint8_t* tile = cl_ptr32_decode<const uint8_t>(rd_u32(item, 0x18U));
  if (tile[0x52U] == 4U) return;
  const uint32_t phase = CL_GLOBAL_VAR(uint32_t, g_GameUpdatePhase, 0x00acad58);
  if (phase == 1U) {
    uint8_t* node_p30 = item + 0x30U;
    CL_BoneNode_ComputeRenderMatFull(
        node_p30, nullptr, CL_GLOBAL_PTR(uint32_t, g_StageLightRig, 0x00af5f28));
    CL_StageItem_UpdateFadeByDist(item);
    const int32_t a =
        (static_cast<int32_t>(item[0x1f2U]) *
         static_cast<int32_t>(item[0x1f1U]) *
         static_cast<int32_t>(item[0x1f0U])) >> 14;
    item[0x1f3U] = static_cast<uint8_t>(a);
    const int32_t blend_flag = (item[0x1f3U] != 0x80U) ? 1 : 0;
    CL_Gs_InvalidateRegCache();
    CL_Gs_CacheReg(0U, blend_flag);
    if (item[0x1fcU] != 0U) {
      CL_DrawQueue1_PushFlag1(node_p30, blend_flag);
    }
  } else if (phase == 2U) {
    CL_StageItem_DrawOrbTrail(item);
  }
}

// 0x00507d70 FUN_00507d70 (CL_StageItem_FadeOutFree)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_StageItem_FadeOutFree(void* item_ptr) {
  uint8_t* item = reinterpret_cast<uint8_t*>(item_ptr);
  const int16_t st = rd_i16(item, 0x8e8U);
  if (st == 0) {
    CL_StageItem_FreeOrbGlow(item);
    wr_u32(item, 0x2cU, 0U);
    wr_i16(item, 0x8e8U, static_cast<int16_t>(st + 1));
  } else if (st == 1 || st == 2) {
    wr_i16(item, 0x8e8U, static_cast<int16_t>(st + 1));
  } else if (st == 3) {
    CL_StageItem_Free(item);
  }
}

// 0x00507c30 FUN_00507c30 (CL_StageItem_TickOrb)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_StageItem_TickOrb(void* item_ptr) {
  uint8_t* item = reinterpret_cast<uint8_t*>(item_ptr);
  if (CL_GLOBAL_VAR(uint32_t, g_GameUpdatePhase, 0x00acad58) == 0U) {
    float yaw = rd_f32(item, 0x34U) + 0.01f;
    if (yaw > 3.1415927410125732f) {
      yaw -= 6.2831854820251465f;
    } else if (yaw < -3.1415927410125732f) {
      yaw += 6.2831854820251465f;
    }
    wr_f32(item, 0x34U, yaw);
    const float vy = rd_f32(item, 0x908U) + rd_f32(item, 0x904U);
    wr_f32(item, 0x908U, vy);
    const float ny = rd_f32(item, 0x44U) + vy;
    wr_f32(item, 0x44U, ny);
    const float floor_y = rd_f32(item, 0x90cU);
    if (vy > 0.0f && ny > floor_y) {
      wr_f32(item, 0x44U, floor_y);
      const float bounce = vy * -0.5640000104904175f;
      wr_f32(item, 0x908U, bounce);
      if (bounce > -rd_f32(item, 0x904U)) {
        wr_u32(item, 0x904U, 0U);
        wr_u32(item, 0x908U, 0U);
      }
    }
    if (menu_ref<uint8_t>(0x00ad6384U) == 0U) {
      uint16_t life = rd_u16(item, 0x8f0U);
      if (life != 0U) {
        --life;
        wr_u16(item, 0x8f0U, life);
        if (life == 0U) {
          const int32_t idx = static_cast<int8_t>(item[0x21U]);
          uint8_t& cnt = menu_ref<uint8_t>(0x00ad9bccU + static_cast<uint32_t>(idx));
          if (cnt != 0U) --cnt;
          wr_u16(item, 0x8ecU, 0U);
          wr_u16(item, 0x8e8U, 0U);
          wr_u32(item, 0x28U, cl_ptr32_encode(reinterpret_cast<const void*>(&CL_StageItem_FadeOutFree)));
        }
      }
    }
    return;
  }
  if (menu_ref<uint8_t>(0x00ad6384U) == 0U) {
    const uint16_t life = rd_u16(item, 0x8f0U);
    if (life < 0x3cU && (life & 1U) != 0U) return;
    if (life < 0x78U && (life & 4U) != 0U) return;
  }
  typedef void (CL_CDECL* RenderFn)(void*);
  RenderFn rfn = reinterpret_cast<RenderFn>(cl_ptr32_decode<void>(rd_u32(item, 0x2cU)));
  if (rfn != nullptr) {
    rfn(item);
  }
}

// 0x00507e20 FUN_00507e20 (CL_StageItem_CollectRiseAnim)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_StageItem_CollectRiseAnim(void* item_ptr) {
  uint8_t* item = reinterpret_cast<uint8_t*>(item_ptr);
  const int16_t st = rd_i16(item, 0x8e8U);
  if (st == 0) {
    wr_f32(item, 0x908U, -1.399999976158142f);
    wr_i16(item, 0x8e8U, 1);
  }
  if (st == 0 || st == 1) {
    const float vy = rd_f32(item, 0x908U);
    if (vy < 0.0f) {
      wr_f32(item, 0x44U, rd_f32(item, 0x44U) + vy);
      wr_f32(item, 0x908U, vy + 0.08f);
    } else {
      wr_u16(item, 0x8ecU, 0U);
      wr_u16(item, 0x8e8U, 0U);
      wr_u32(item, 0x28U, cl_ptr32_encode(reinterpret_cast<const void*>(&CL_StageItem_FadeOutFree)));
    }
  }
  float yaw = rd_f32(item, 0x34U) + 0.5f;
  if (yaw > 3.1415927410125732f) {
    yaw -= 6.2831854820251465f;
  } else if (yaw < -3.1415927410125732f) {
    yaw += 6.2831854820251465f;
  }
  wr_f32(item, 0x34U, yaw);
  typedef void (CL_CDECL* RenderFn)(void*);
  RenderFn rfn = reinterpret_cast<RenderFn>(cl_ptr32_decode<void>(rd_u32(item, 0x2cU)));
  if (rfn != nullptr) {
    rfn(item);
  }
}

// 0x00507dc0 FUN_00507dc0 (CL_StageItem_OnCollectOrb)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_StageItem_OnCollectOrb(void* item_ptr, uint32_t mode) {
  uint8_t* item = reinterpret_cast<uint8_t*>(item_ptr);
  if (mode == 0U) {
    CL_Sound_PlayActorCatSe(0x22U, 0, reinterpret_cast<const float*>(menu_slot_u8(0x00ada678U)), p0_u8());
    wr_u16(item, 0x8ecU, 0U);
    wr_u16(item, 0x8e8U, 0U);
    wr_u32(item, 0x28U, cl_ptr32_encode(reinterpret_cast<const void*>(&CL_StageItem_CollectRiseAnim)));
  } else if (mode == 1U) {
    wr_u16(item, 0x8ecU, 0U);
    wr_u16(item, 0x8e8U, 0U);
    wr_u32(item, 0x28U, cl_ptr32_encode(reinterpret_cast<const void*>(&CL_StageItem_FadeOutFree)));
  }
}

// 0x00507a70 FUN_00507a70 (CL_StageItem_InitOrb)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_StageItem_InitOrb(void* item_ptr) {
  uint8_t* item = reinterpret_cast<uint8_t*>(item_ptr);
  const int16_t item_id = rd_i16(item, 0x8ecU);
  wr_u32(item, 0x1f0U, 0x80808080U);
  void* cpc = cl_ptr32_decode<void>(rd_u32(item_work_u8(0x00b1e820U), static_cast<size_t>(item_id) * 4U));
  CL_SceneModel_CreateAndAttach(item + 0x30U, cpc, nullptr, nullptr, nullptr, 0, 0U);
  uint8_t* scene_node = cl_ptr32_decode<uint8_t>(rd_u32(item, 0x714U));
  if (scene_node != nullptr) { // 0x507aae: test %edi,%edi; je 0x507b08
    CL_StageTex_ReleasePair(scene_node);
    const uint32_t tga_sz = rd_u32(item_work_u8(0x00b1e920U), 0U);
    const void* tga_ptr = cl_ptr32_decode<const void>(rd_u32(item_work_u8(0x00b1e928U), 0U));
    if (CL_GLOBAL_VAR(uint32_t, g_ConfigDrawMode, 0x00a5d148) == 1U) {
      CL_StageTex_CreateBumpOnly(scene_node, tga_ptr, tga_sz, 1, 1U);
      uint8_t* mod = cl_ptr32_decode<uint8_t>(rd_u32(scene_node, 4U));
      uint8_t* mat = cl_ptr32_decode<uint8_t>(rd_u32(mod, 0x30U));
      wr_f32(mat, 0xb4U, 0.6000000238418579f);
    } else {
      CL_StageTex_CreatePair(scene_node, tga_ptr, tga_sz, 1, 1U);
    }
  }
  if ((item[0x22U] & 0x10U) != 0U) {
    wr_u32(item, 0x908U, 0U);
  } else {
    wr_f32(item, 0x908U, -2.3809518814086914f);
    CL_Sound_PlaySe3DOpt(0xd00, reinterpret_cast<const float*>(item + 0x40U), 0U);
  }
  wr_f32(item, 0x904U, 0.11904799938201904f);
  float floor_hit[4] = {};
  CL_Stage_EvalFloor(floor_hit, reinterpret_cast<const float*>(item + 0x40U));
  wr_f32(item, 0x90cU, floor_hit[3]);
  if (rd_f32(item, 0x44U) > floor_hit[3]) {
    wr_f32(item, 0x44U, floor_hit[3]);
  }
  wr_u32(item, 0x28U, cl_ptr32_encode(reinterpret_cast<const void*>(&CL_StageItem_TickOrb)));
  wr_u32(item, 0x2cU, cl_ptr32_encode(reinterpret_cast<const void*>(&CL_StageItem_RenderOrb)));
  CL_StageItem_InitOrbGlow(item);
}

// 0x00507ee0 FUN_00507ee0 (CL_StageItem_InitChest)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_StageItem_InitChest(void* item_ptr) {
  uint8_t* item = reinterpret_cast<uint8_t*>(item_ptr);
  uint8_t ent16[16] = {};
  wr_i16(ent16, 0U, static_cast<int16_t>(rd_f32(item, 0x40U)));
  wr_i16(ent16, 2U, static_cast<int16_t>(rd_f32(item, 0x44U)));
  wr_i16(ent16, 4U, static_cast<int16_t>(rd_f32(item, 0x48U)));
  const uint8_t* spec = cl_ptr32_decode<const uint8_t>(rd_u32(item, 0x24U));
  wr_u16(ent16, 6U, rd_u16(spec, 0x0cU));
  ent16[0x0cU] = static_cast<uint8_t>(static_cast<int32_t>(rd_f32(item, 0x34U) * 40.7436637878418f));
  ent16[0x0dU] = 0x47U;
  void* p0_sq = cl_ptr32_decode<void>(menu_ref<uint32_t>(0x00ada1b0U));
  uint8_t* act = reinterpret_cast<uint8_t*>(CL_Enemy_Spawn(p0_sq, 0, ent16));
  wr_u32(item, 0x8f8U, cl_ptr32_encode(act));
  act[0x1d6U] = 0x20U;
  act[0x1d0U] = 5U;
  act[0x1d7U] = 0xffU;
  const uint32_t dummy_h = cl_ptr32_encode(reinterpret_cast<const void*>(&CL_GameMode_DummyIdle));
  wr_u32(item, 0x2cU, dummy_h);
  wr_u32(item, 0x28U, dummy_h);
}

// 0x00507fa0 FUN_00507fa0 (CL_StageItem_OnCollectChest)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_StageItem_OnCollectChest(void* item_ptr, uint32_t mode) {
  uint8_t* item = reinterpret_cast<uint8_t*>(item_ptr);
  if (mode == 0U) {
    CL_Sound_PlaySe(0xc00, -1, -1, -1);
  }
  CL_Enemy_FreeAndDrop(cl_ptr32_decode<void>(rd_u32(item, 0x8f8U)));
  CL_StageItem_Free(item);
}

// 0x00507fe0 FUN_00507fe0 (CL_StageItems_LoadBinfAndTbl)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_StageItems_LoadBinfAndTbl(void) {
  static const char* const kItmBinPaths[2] = {
    "MODEL\\CLUSTER\\ITM00.BIN",
    "MODEL\\CLUSTER\\ITM01.BIN"
  };
  const uint32_t tga_sz = CL_VfsGetFileSize("MODEL\\CLUSTER\\ITEM.tga");
  wr_u32(item_work_u8(0x00b1e920U), 0U, tga_sz);
  void* tga_buf = CL_VfsPool_Alloc(tga_sz, 0);
  wr_u32(item_work_u8(0x00b1e928U), 0U, cl_ptr32_encode(tga_buf));
  CL_VfsReadFile("MODEL\\CLUSTER\\ITEM.tga", tga_buf);

  const uint32_t cid = (mc_u8()[0x0eU] < 2U) ? static_cast<uint32_t>(mc_u8()[0x0eU]) : 0U;
  const char* bin_path = kItmBinPaths[cid];
  const uint32_t bin_sz = CL_VfsGetFileSize(bin_path);
  uint8_t* bin_buf = reinterpret_cast<uint8_t*>(CL_VfsPool_Alloc(bin_sz, 0));
  if (bin_buf != nullptr) { // 0x50802a: test %ebx,%ebx; je 0x508047
    CL_VfsReadFile(bin_path, bin_buf);
  }

  std::memset(item_work_u8(0x00b1e820U), 0, 0x100U);
  uint8_t* out_tbl = item_work_u8(0x00b1e820U) + static_cast<size_t>(cid) * 0x80U;
  for (uint32_t i = 0U; i < 0x20U; ++i) {
    const uint32_t idx = kStageItemSpecs[cid * 0x20U + i].u1c;
    if (idx != 0U && bin_buf != nullptr) {
      const uint32_t rel = rd_u32(bin_buf, static_cast<size_t>(idx) * 4U);
      wr_u32(out_tbl, static_cast<size_t>(i) * 4U, cl_ptr32_encode(bin_buf + rel));
    }
  }
  return 1U;
}

// 0x00508160 FUN_00508160 (CL_StageItem_Spawn)
// @verified: emu_ab
// @vita: yes
extern "C" void* CL_CDECL CL_StageItem_Spawn(const uint8_t* ent_desc, int32_t item_id, uint16_t lifetime) {
  static ClStageItemSpec s_specs_rt[64] = {};
  static int32_t s_specs_init = 0;
  if (s_specs_init == 0) {
    const uint32_t fn_orb_init = cl_ptr32_encode(reinterpret_cast<const void*>(&CL_StageItem_InitOrb));
    const uint32_t fn_orb_col  = cl_ptr32_encode(reinterpret_cast<const void*>(&CL_StageItem_OnCollectOrb));
    const uint32_t fn_chs_init = cl_ptr32_encode(reinterpret_cast<const void*>(&CL_StageItem_InitChest));
    const uint32_t fn_chs_col  = cl_ptr32_encode(reinterpret_cast<const void*>(&CL_StageItem_OnCollectChest));
    for (size_t i = 0U; i < 64U; ++i) {
      s_specs_rt[i] = kStageItemSpecs[i];
      if (kStageItemSpecs[i].flag_or_id == 0x910U) {
        s_specs_rt[i].s14 = static_cast<int32_t>(fn_orb_init);
        s_specs_rt[i].u18 = fn_orb_col;
      } else if (kStageItemSpecs[i].flag_or_id == 0x8fcU) {
        s_specs_rt[i].s14 = static_cast<int32_t>(fn_chs_init);
        s_specs_rt[i].u18 = fn_chs_col;
      }
    }
    s_specs_init = 1;
  }

  if (menu_ref<uint16_t>(0x00ad61b6U) >= 0x40U) return nullptr;
  const int32_t resolved = CL_Stage_ChooseAssistWave(item_id);
  if (resolved == 0) return nullptr;
  const ClStageItemSpec& spec = s_specs_rt[resolved];
  uint8_t* item = reinterpret_cast<uint8_t*>(CL_VfsPool_Alloc(spec.flag_or_id, 1));
  if (!item) return nullptr; /* 0x5081a5: cmp %ebp,%esi; je 0x5082b8 */
  item[0x21U] = static_cast<uint8_t>(resolved);
  wr_i16(item, 0x8ecU, static_cast<int16_t>(resolved));
  wr_u16(item, 0x8eeU, rd_u16(ent_desc, 6U));
  wr_u32(item, 0x24U, cl_ptr32_encode(&spec));
  const uint32_t init_fn_h = static_cast<uint32_t>(spec.s14);
  wr_u32(item, 0x28U, init_fn_h);
  wr_u16(item, 0x8f0U, lifetime);
  wr_u16(item, 0x8f2U, 0U);
  wr_u16(item, 0x8f4U, 0x1eU);
  std::memset(item + 0x30U, 0, 0x22eU * 4U);

  wr_f32(item, 0x40U, static_cast<float>(rd_i16(ent_desc, 0U)));
  wr_f32(item, 0x44U, static_cast<float>(rd_i16(ent_desc, 2U)));
  wr_f32(item, 0x48U, static_cast<float>(rd_i16(ent_desc, 4U)));
  wr_f32(item, 0x4cU, 1.0f);
  wr_f32(item, 0x34U, static_cast<float>(static_cast<int8_t>(ent_desc[0x0aU])) * 0.024543693f);

  const uint32_t tok = cl_ptr32_encode(item);
  if (menu_ref<uint32_t>(0x00ad619cU) == 0U) {
    menu_ref<uint32_t>(0x00ad619cU) = tok;
  }
  const uint32_t tail = menu_ref<uint32_t>(0x00ad6198U);
  if (tail == 0U) {
    menu_ref<uint32_t>(0x00ad6194U) = tok;
    wr_u32(item, 0x08U, 0U);
  } else {
    wr_u32(item, 0x08U, tail);
    uint8_t* t = reinterpret_cast<uint8_t*>(cl_ptr32_decode(tail));
    wr_u32(t, 0x0cU, tok);
  }
  wr_u32(item, 0x0cU, 0U);
  menu_ref<uint16_t>(0x00ad61b6U) = static_cast<uint16_t>(menu_ref<uint16_t>(0x00ad61b6U) + 1U);
  menu_ref<uint32_t>(0x00ad6198U) = tok;
  item[0x1eU] = 2U;
  item[0x22U] = ent_desc[0x0bU];
  item[0x1cU] = 5U;
  wr_u32(item, 0x18U, 0U);
  CL_Stage_BindActorSlot(item, reinterpret_cast<const float*>(item + 0x40U));
  const uint32_t fn_h = rd_u32(item, 0x28U);
  if (fn_h != 0U) { // 0x50829e: cmp %ebp,%eax; je 0x5082a8
    typedef void (CL_CDECL* InitFn)(void*);
    reinterpret_cast<InitFn>(cl_ptr32_decode<void>(fn_h))(item);
  }
  if ((item[0x22U] & 0x10U) == 0U) {
    CL_Gcs_QueueBanner(3U);
  }
  return item;
}

// 0x00508340 FUN_00508340 (CL_StageItems_TickAll)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_StageItems_TickAll(void) {
  uint32_t cur_tok = menu_ref<uint32_t>(0x00ad6194U);
  while (cur_tok != 0U) { // 0x508345: test %eax,%eax; je 0x508378; 0x508374: test %eax,%eax; jne 0x508349
    uint8_t* item = reinterpret_cast<uint8_t*>(cl_ptr32_decode(cur_tok));
    menu_ref<uint32_t>(0x00ad619cU) = rd_u32(item, 0x0cU);
    typedef void (CL_CDECL* ItemFn)(void*);
    if (menu_ref<uint8_t>(0x00ad63ecU) != 0U) {
      const uint32_t rfn = rd_u32(item, 0x2cU);
      if (rfn != 0U) { // 0x50835f: test %ecx,%ecx; je 0x50836f
        reinterpret_cast<ItemFn>(cl_ptr32_decode<void>(rfn))(item);
      }
    } else {
      const uint32_t tfn = rd_u32(item, 0x28U);
      ItemFn fn = reinterpret_cast<ItemFn>(cl_ptr32_decode<void>(tfn));
      if (fn != nullptr) {
        fn(item);
      }
    }
    cur_tok = menu_ref<uint32_t>(0x00ad619cU);
  }
}

// 0x00508d30 FUN_00508d30 (CL_Stage_ChooseAssistWave)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_Stage_ChooseAssistWave(int32_t spec_idx) {
  if (spec_idx == 0) return 0;
  uint8_t* mc = mc_u8();
  if (spec_idx < 0x20 && mc[0x0eU] == 1U) {
    spec_idx += 0x20;
  }
  if (spec_idx == 0) return 0;
  const uint8_t* alg = cl_ptr32_decode<uint8_t>(menu_ref<uint32_t>(0x00ad62b8U));
  if (!alg) return 0;
  const uint8_t* tbl = cl_ptr32_decode<uint8_t>(rd_u32(alg, 0x38U));
  if (!tbl) return 0;
  const uint32_t edi = rd_u32(mc, 0x10U);
  const uint8_t bl = mc[0x09U];
  uint32_t esi = static_cast<uint32_t>(spec_idx);
  static const uint8_t kIdx[0x34] = {
      0, 9, 9, 9, 9, 1, 9, 9, 9, 9, 9, 9, 9, 2, 9, 3, 4, 5, 9, 6, 9, 7, 8, 9, 9, 9,
      9, 9, 9, 9, 9, 9, 0, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 3, 4, 5, 9, 6,
  };
  static const uint8_t kMask[8] = {
      0x08U, 0x02U, 0x01U, 0x10U, 0x20U, 0x40U, 0x80U, 0x04U,
  };
  uint32_t iters = 0U;
  while (esi != 0U) {
    if (iters++ >= 64U || esi >= 64U) return 0;
    const uint8_t* entry = tbl + esi * 0x20U;
    const uint32_t a = esi - 0x0aU;
    if (a <= 0x33U) {
      const uint8_t c = kIdx[a];
      if (c == 8U) return 0;
      if (c < 8U && (mc[0x15cU + (edi & 0xffU)] & kMask[c]) != 0U) {
        esi = entry[0x0aU];
        continue;
      }
    }
    const uint8_t b2 = entry[2U + bl];
    if (b2 != 0xffU && b2 <= mc[0x9cU + esi]) {
      esi = entry[0x0aU];
      continue;
    }
    const uint8_t b6 = entry[6U + bl];
    if (b6 != 0xffU && (b6 <= mc[0xdcU + esi] || b6 <= mc[0x9cU + esi])) {
      esi = entry[0x0aU];
      continue;
    }
    const uint8_t nxt = static_cast<uint8_t>(mc[0x9cU + esi] + 1U);
    mc[0x9cU + esi] = (nxt == 0U) ? 0xffU : nxt;
    return static_cast<int32_t>(esi);
  }
  return 0;
}

// ============================================================================
// Stage Door & Cutscene Controllers (0x00506140..0x00506d60)
// ============================================================================

// 0x00506ce0 FUN_00506ce0 (CL_StageDoor_CleanupWork)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_StageDoor_CleanupWork(void) {
  const uint32_t cam_h = menu_ref<uint32_t>(0x00ad6130U);
  if (cam_h != 0U) {
    CL_CameraSlot_Free(cl_ptr32_decode(cam_h));
    menu_ref<uint32_t>(0x00ad6130U) = 0U;
  }
}

// 0x00506900 FUN_00506900 (CL_StageCutscene_StartCam)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_StageCutscene_StartCam(const float* pos4, const float* rot4, uint32_t clip_id) {
  std::memcpy(menu_slot_u8(0x00ad54d0U), pos4, 16U);
  std::memcpy(menu_slot_u8(0x00ad54c0U), rot4, 16U);
  if (menu_ref<uint32_t>(0x00ad6130U) == 0U) {
    menu_ref<uint8_t>(0x00ad6128U) = 0U;
    void* slot = CL_CameraSlot_Alloc();
    menu_ref<uint32_t>(0x00ad6130U) = cl_ptr32_encode(slot);
    wr_u32(slot, 0x20U, cl_ptr32_encode(menu_slot_u8(0x00ad5ef4U)));
    CL_CameraSlot_Activate(cl_ptr32_decode(menu_ref<uint32_t>(0x00ad6130U)));
  }
  CL_CamCpc_SetMotionClip(menu_slot_u8(0x00ad54c0U), clip_id);
}

// 0x00506990 FUN_00506990 (CL_StageCutscene_TickCam)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_StageCutscene_TickCam(void) {
  if (menu_ref<uint32_t>(0x00ad6130U) == 0U) return 1U;
  uint8_t* cam_cpc = menu_slot_u8(0x00ad54c0U);
  CL_CamCpc_AdvanceMotion(cam_cpc);
  CL_Cpc_ComputeRootWorldMatrix(cam_cpc);
  menu_ref<uint8_t>(0x00ad63c7U) = 1U;
  return static_cast<uint32_t>(menu_ref<uint8_t>(0x00ad5edaU));
}

extern "C" void CL_CDECL CL_StageCutscene_Start(uint32_t mode, int32_t param1, uint32_t param2);

// 0x005067d0 FUN_005067d0 (CL_StageCutscene_Mode1)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_StageCutscene_Mode1(void) {
  if (mc_u8()[0x0cU] == 0U && mc_u8()[0x10U] != 0U &&
      menu_ref<uint8_t>(0x00ad6388U) == menu_ref<uint8_t>(0x00ad6389U)) {
    switch (menu_ref<uint8_t>(0x00ad6387U)) {
      case 0U:
        menu_ref<uint8_t>(0x00ad6387U) = 1U;
        [[fallthrough]];
      case 1U: {
        const float zpos[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
        const float zrot[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
        CL_StageCutscene_StartCam(zpos, zrot, 0U);
        menu_ref<uint8_t>(0x00ad6387U) = 2U;
        [[fallthrough]];
      }
      case 2U:
        if (CL_StageCutscene_TickCam() != 0U) {
          CL_StageCutscene_StartCam(reinterpret_cast<const float*>(menu_slot_u8(0x00ada678U)),
                                    reinterpret_cast<const float*>(menu_slot_u8(0x00ada668U)), 1U);
          CL_Actor_SetState(p0_u8(), 0x0eU);
          menu_ref<uint8_t>(0x00ad6387U) = 3U;
        }
        return;
      case 3U:
        if (CL_StageCutscene_TickCam() == 0U) return;
        break;
      default:
        return;
    }
  }
  menu_ref<uint16_t>(0x00ad2e1aU) = static_cast<uint16_t>(menu_ref<uint16_t>(0x00ad2e1aU) + 1U);
  CL_Actor_SetState(p0_u8(), 0U);
  CL_StageCutscene_Start(0U, 0, 0U);
  CL_Unk0040f120(1);
}

// 0x00506a70 FUN_00506a70 (CL_StageCutscene_Mode2)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_StageCutscene_Mode2(void) {
  if (menu_ref<uint8_t>(0x00ad6387U) == 0U) {
    CL_StageCutscene_StartCam(reinterpret_cast<const float*>(menu_slot_u8(0x00ad2ab8U)),
                              reinterpret_cast<const float*>(menu_slot_u8(0x00ad2ac8U)),
                              menu_ref<uint32_t>(0x00ad6380U));
    CL_Unk0040f120(0);
    const uint8_t skip_tick = menu_ref<uint8_t>(0x00ad614bU);
    menu_ref<uint8_t>(0x00ad6387U) = 1U;
    if (skip_tick != 0U) return;
  }
  if (CL_StageCutscene_TickCam() != 0U) {
    CL_StageCutscene_Start(0U, 0, 0U);
    CL_Unk0040f120(1);
  }
}

// 0x005069d0 FUN_005069d0 (CL_StageCutscene_Mode3)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_StageCutscene_Mode3(void) {
  if (menu_ref<uint8_t>(0x00ad6387U) == 0U) {
    const float zpos[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    const float zrot[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
    CL_StageCutscene_StartCam(zpos, zrot, menu_ref<uint32_t>(0x00ad6380U));
    CL_Unk0040f120(0);
    const uint8_t skip_tick = menu_ref<uint8_t>(0x00ad614bU);
    menu_ref<uint8_t>(0x00ad6387U) = 1U;
    if (skip_tick != 0U) return;
  }
  if (CL_StageCutscene_TickCam() != 0U) {
    CL_StageCutscene_Start(0U, 0, 0U);
    CL_Unk0040f120(1);
  }
}

// 0x00506ad0 FUN_00506ad0 (CL_StageCutscene_Mode4)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_StageCutscene_Mode4(void) {
  const int32_t p1 = menu_ref<int32_t>(0x00ad637cU);
  const uint32_t node_tok = menu_ref<uint32_t>(0x00ad6310U + static_cast<uint32_t>(p1) * 4U);
  uint8_t* node = cl_ptr32_decode<uint8_t>(node_tok);
  uint8_t* door = node ? (node + 0x10U) : nullptr;
  if (!door) { /* 0x506add: add $0x10,%esi; jne 0x506af7 */
    CL_StageCutscene_Start(0U, 0, 0U);
    CL_Unk0040f120(1);
  }
  if (menu_ref<uint8_t>(0x00ad6387U) == 0U) {
    CL_StageCutscene_StartCam(reinterpret_cast<const float*>(door + 0x750U),
                              reinterpret_cast<const float*>(door + 0x740U),
                              menu_ref<uint32_t>(0x00ad6380U));
    CL_Unk0040f120(0);
    const uint8_t skip_tick = menu_ref<uint8_t>(0x00ad614bU);
    menu_ref<uint8_t>(0x00ad6387U) = 1U;
    if (skip_tick != 0U) return;
  }
  if (CL_StageCutscene_TickCam() != 0U) {
    CL_StageCutscene_Start(0U, 0, 0U);
    CL_Unk0040f120(1);
  }
}

// 0x00506b60 FUN_00506b60 (CL_StageCutscene_Mode5)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_StageCutscene_Mode5(void) {
  if (menu_ref<uint8_t>(0x00ad6387U) == 0U) {
    CL_StageCutscene_StartCam(reinterpret_cast<const float*>(menu_slot_u8(0x00ada678U)),
                              reinterpret_cast<const float*>(menu_slot_u8(0x00ada668U)),
                              menu_ref<uint32_t>(0x00ad6380U));
    CL_Unk0040f120(0);
    const uint8_t skip_tick = menu_ref<uint8_t>(0x00ad614bU);
    menu_ref<uint8_t>(0x00ad6387U) = 1U;
    if (skip_tick != 0U) return;
  }
  if (CL_StageCutscene_TickCam() != 0U) {
    CL_StageCutscene_Start(0U, 0, 0U);
    CL_Unk0040f120(1);
  }
}

// 0x00506bc0 FUN_00506bc0 (CL_StageCutscene_Mode6)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_StageCutscene_Mode6(void) {
  uint8_t* boss = reinterpret_cast<uint8_t*>(CL_Handle_Resolve(menu_ref<uint32_t>(0x00ad6144U)));
  if (!boss) { /* 0x506bd1: test %esi,%esi; jne 0x506be7 */
    CL_StageCutscene_Start(0U, 0, 0U);
    CL_Unk0040f120(1);
  }
  if (menu_ref<uint8_t>(0x00ad6387U) == 0U) {
    CL_StageCutscene_StartCam(reinterpret_cast<const float*>(boss + 0x750U),
                              reinterpret_cast<const float*>(boss + 0x740U), 0x20U);
    menu_ref<uint8_t>(0x00ad6128U) = boss[0x1e13U];
    CL_Unk0040f120(0);
    const uint8_t skip_tick = menu_ref<uint8_t>(0x00ad614bU);
    menu_ref<uint8_t>(0x00ad6387U) = 1U;
    if (skip_tick != 0U) return;
  }
  if (CL_StageCutscene_TickCam() != 0U) {
    CL_StageCutscene_Start(0U, 0, 0U);
    CL_Unk0040f120(1);
  }
}

using ClCutsceneFn = void (CL_CDECL *)(void);
static const ClCutsceneFn kCutsceneModeTable_006036c0[7] = {
  nullptr,
  &CL_StageCutscene_Mode1,
  &CL_StageCutscene_Mode2,
  &CL_StageCutscene_Mode3,
  &CL_StageCutscene_Mode4,
  &CL_StageCutscene_Mode5,
  &CL_StageCutscene_Mode6,
};

// 0x00506c50 FUN_00506c50 (CL_StageCutscene_Start)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_StageCutscene_Start(uint32_t mode, int32_t param1, uint32_t param2) {
  CL_StageDoor_CleanupWork();
  if (mode == 0U) {
    menu_ref<uint8_t>(0x00ad6384U) = 0U;
    menu_ref<uint8_t>(0x00ad6386U) = 0U;
    menu_ref<uint8_t>(0x00ad63eeU) &= 0xfdU;
    return;
  }
  menu_ref<uint8_t>(0x00ad6387U) = 0U;
  menu_ref<uint8_t>(0x00ad6386U) = static_cast<uint8_t>(mode);
  menu_ref<uint8_t>(0x00ad6384U) = static_cast<uint8_t>((mode & 0x81U) | 1U);
  menu_ref<int32_t>(0x00ad637cU) = param1;
  menu_ref<uint8_t>(0x00ad6388U) = menu_ref<uint8_t>(0x00ad6389U);
  menu_ref<uint8_t>(0x00ad63eeU) |= 2U;
  menu_ref<uint32_t>(0x00ad6380U) = param2;
  const uint32_t mode_idx = mode & 0x7fU;
  ClCutsceneFn fn = (mode_idx < 7U) ? kCutsceneModeTable_006036c0[mode_idx] : nullptr;
  menu_ref<uint32_t>(0x00ad6378U) = cl_ptr32_encode(reinterpret_cast<const void*>(fn));
  if (fn) fn();
}

// 0x00506d00 FUN_00506d00 (CL_StageCutscene_Tick)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_StageCutscene_Tick(void) {
  if (CL_GLOBAL_VAR(uint32_t, g_GameUpdatePhase, 0x00acad58) != 0U) return;
  menu_ref<uint8_t>(0x00ad614bU) = 0U;
  const uint8_t st = menu_ref<uint8_t>(0x00ad6384U);
  if (st == 0U) return;
  // 0x00506d19..0x00506d47: START button (0x800) skips skippable (st & 0x80) cutscenes
  if ((st & 0x80U) != 0U &&
      (CL_GLOBAL_PTR(uint32_t, g_PadBtnTrigArr, 0x00ad9cf8)[0] & 0x800U) != 0U) {
    CL_NoOpLog();
    menu_ref<uint8_t>(0x00ad63eeU) |= 8U;
    menu_ref<uint8_t>(0x00ad6389U) = static_cast<uint8_t>(menu_ref<uint8_t>(0x00ad6389U) + 1U);
  }
  const uint32_t fn_tok = menu_ref<uint32_t>(0x00ad6378U);
  if (fn_tok != 0U) {
    menu_ref<uint16_t>(0x00ad614cU) = 0x78U;
    ClCutsceneFn fn = reinterpret_cast<ClCutsceneFn>(cl_ptr32_decode(fn_tok));
    if (fn) fn();
  }
}

// 0x005061e0 FUN_005061e0 (CL_StageDoor_Tick)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_StageDoor_Tick(void* obj_ptr) {
  uint8_t* act = reinterpret_cast<uint8_t*>(obj_ptr) + 0x10U;
  const uint32_t phase = CL_GLOBAL_VAR(uint32_t, g_GameUpdatePhase, 0x00acad58);
  if (phase == 0U) {
    if (menu_ref<uint8_t>(0x00ad63ecU) == 0U) {
      switch (act[0x1d8U]) {
        case 0U:
          CL_Cpc_SetMotionClip(act, 0U);
          act[0x1d5U] = 0U;
          menu_ref<uint16_t>(0x00ad6138U) |= static_cast<uint16_t>(0x10U << act[0x1d7U]);
          CL_Unk005063f0(act, 1, 2);
          act[0x1d8U] = 5U;
          break;
        case 1U:
          CL_Cpc_SetMotionClip(act, 1U);
          act[0x1d5U] = 0U;
          menu_ref<uint16_t>(0x00ad6138U) &= static_cast<uint16_t>(~(0x10U << act[0x1d7U]));
          CL_Unk005063f0(act, 0, 2);
          act[0x1d8U] = 4U;
          break;
        case 2U:
          menu_ref<uint16_t>(0x00ad6138U) |= static_cast<uint16_t>(0x10U << act[0x1d7U]);
          if (rd_u16(act, 0x1ceU) == 0U) {
            act[0x1d8U] = 0U;
            break;
          }
          CL_Cpc_SetMotionClip(act, 2U);
          CL_Unk005063f0(act, 1, 0);
          act[0x1d8U] = 6U;
          [[fallthrough]];
        case 6U:
          CL_Unk005063f0(act, 1, 1);
          if (act[0x716U] != 0U) {
            CL_NoOpLog();
            act[0x1d8U] = 0U;
          }
          break;
        case 3U:
          if (rd_u16(act, 0x1ceU) == 0U) {
            act[0x1d8U] = 1U;
            break;
          }
          CL_Cpc_SetMotionClip(act, 3U);
          CL_Unk005063f0(act, 0, 0);
          {
            const uint32_t mlen = static_cast<uint32_t>(rd_u16(act, 0x6a6U));
            const int32_t half = static_cast<int32_t>((mlen * 179U) >> 8U);
            wr_i16(act, 0x1dcU, static_cast<int16_t>(half));
          }
          act[0x1d8U] = 7U;
          [[fallthrough]];
        case 7U:
          CL_Unk005063f0(act, 0, 1);
          if (rd_i16(act, 0x6a8U) >= rd_i16(act, 0x1dcU)) {
            menu_ref<uint16_t>(0x00ad6138U) &= static_cast<uint16_t>(~(0x10U << act[0x1d7U]));
          }
          if (act[0x716U] != 0U) {
            act[0x1d8U] = 1U;
          }
          break;
        case 4U:
        case 5U:
        default:
          break;
      }
    }
    if (rd_u16(act, 0x1ceU) != 0U) {
      if (menu_ref<uint8_t>(0x00ad63ecU) == 0U) {
        CL_Cpc_AdvanceMotionBlend(act);
      }
      CL_Sound_TickActorAnimSe(act);
    }
  } else if (phase == 1U) {
    if (rd_u16(act, 0x1ceU) != 0U) {
      const uint8_t* desc = cl_ptr32_decode<const uint8_t>(rd_u32(act, 0x1dc8U));
      typedef void (CL_CDECL* RenderFn)(void*);
      RenderFn fn = desc ? reinterpret_cast<RenderFn>(cl_ptr32_decode<void>(rd_u32(desc, 0x68U))) : nullptr;
      if (fn) fn(act);
    }
  }
}

// 0x00506600 FUN_00506600 (CL_StageDoor_SpawnDoor)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_StageDoor_SpawnDoor(const uint8_t* ent) {
  static uint32_t s_door_descs_rt[27][28] = {};
  static int32_t s_door_descs_init = 0;
  if (s_door_descs_init == 0) {
    const uint32_t fn_simple = cl_ptr32_encode(reinterpret_cast<const void*>(&CL_StageDoor_TickSimple));
    const uint32_t fn_anim   = cl_ptr32_encode(reinterpret_cast<const void*>(&CL_StageDoor_TickAnimated));
    for (size_t i = 0U; i < 27U; ++i) {
      std::memcpy(s_door_descs_rt[i], kDoorDescRaw[i], sizeof(s_door_descs_rt[i]));
      const uint32_t box_va = kDoorDescRaw[i][19];
      if (box_va >= kDoorBoxBaseVa) {
        const size_t idx = (box_va - kDoorBoxBaseVa) / 4U;
        s_door_descs_rt[i][19] = cl_ptr32_encode(&kDoorBoxDwords[idx]);
      }
      s_door_descs_rt[i][26] = (i >= 2U && i <= 5U) ? fn_anim : fn_simple;
    }
    s_door_descs_init = 1;
  }

  uint8_t* obj = reinterpret_cast<uint8_t*>(CL_StageObj_Alloc(0x2108U));
  if (!obj) return 0U; // 0x506612: test %eax,%eax; je 0x5067bf
  wr_u32(obj, 0x08U, cl_ptr32_encode(reinterpret_cast<const void*>(&CL_StageDoor_Tick)));
  uint8_t* act = obj + 0x10U;
  std::memset(act, 0, 0x2108U);

  const uint16_t cid = rd_u16(ent, 6U);
  act[0x1d0U] = 4U;
  wr_u16(act, 0x1ceU, cid);
  wr_u16(act, 0x1df2U, cid);
  act[0x1d7U] = ent[0x0bU];
  act[0x22U] = ent[0x09U];

  float* pos750 = reinterpret_cast<float*>(act + 0x750U);
  float* pos234 = reinterpret_cast<float*>(act + 0x234U);
  pos750[0] = static_cast<float>(rd_i16(ent, 0U));
  pos750[1] = static_cast<float>(rd_i16(ent, 2U));
  pos750[2] = static_cast<float>(rd_i16(ent, 4U));
  pos750[3] = 1.0f;
  const float yaw = static_cast<float>(static_cast<int8_t>(ent[0x0aU])) * 0.024543693f;
  wr_f32(act, 0x744U, yaw);

  const uint64_t flr = CL_Stage_EvalFloor(pos234, pos750);
  wr_u32(act, 0x1de8U, static_cast<uint32_t>(flr & 0xffffffffULL));
  wr_u32(act, 0x1decU, static_cast<uint32_t>((flr >> 32U) & 0xffffffffULL));
  CL_Vec3_SetLen(pos234, pos234, 1.0f);
  std::memcpy(act + 0x224U, pos750, 16U);
  wr_u32(act, 0x740U, 0U);
  wr_u32(act, 0x748U, 0U);
  wr_u32(act, 0x74cU, 0U);
  wr_f32(act, 0x744U, yaw);

  if (cid != 0U) {
    act[0x1e13U] = 0U;
    act[0x1e14U] = 0U;
    const size_t didx = (cid >= 0x101U && cid <= 0x11bU) ? static_cast<size_t>(cid - 0x101U) : 0U;
    wr_u32(act, 0x1dc8U, cl_ptr32_encode(s_door_descs_rt[didx]));
    const uint8_t* slot = reinterpret_cast<const uint8_t*>(CL_Cpc_GetSlot(static_cast<int32_t>(cid)));
    act[0x1e10U] = slot[8];
    std::memcpy(act + 0x1ae0U, CL_GLOBAL_PTR(uint32_t, g_StageLightRig, 0x00af5f28), 0xb9U * 4U);
    wr_u32(act, 0x1dc4U, cl_ptr32_encode(CL_GLOBAL_PTR(uint32_t, g_StageLightRig, 0x00af5f28)));
    CL_Cpc_LoadSlot(static_cast<int16_t>(cid));
    CL_Actor_BindCpcModels(act, static_cast<int16_t>(cid));
    CL_Cpc_SetMotionAndEval(act, 0U);
  }
  const uint32_t obj_h = cl_ptr32_encode(obj);
  menu_ref<uint32_t>(0x00ad6310U + static_cast<size_t>(ent[0x0bU]) * 4U) = obj_h;
  return obj_h;
}

// 0x005061c0 FUN_005061c0 (CL_StageDoor_CheckCutscene)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_StageDoor_CheckCutscene(int32_t cutscene_id, uint32_t flags) {
  (void)flags;
  const uint32_t h = menu_ref<uint32_t>(0x00ad6310U + static_cast<uint32_t>(cutscene_id) * 4U);
  if (h == 0U) return 0U;
  const uint8_t* act = reinterpret_cast<const uint8_t*>(cl_ptr32_decode(h));
  return act ? static_cast<uint32_t>(act[0x1e5U]) : 0U;
}

// ============================================================================
// GCS Group Commands (0x005095f0..0x00509dd3)
// ============================================================================

// 0x005095f0 FUN_005095f0 (CL_Gcs_CmdSpawnGroup)
// @verified: emu_ab
// @vita: yes
extern "C" const uint8_t* CL_CDECL CL_Gcs_CmdSpawnGroup(const uint8_t* cmd) {
  const uint8_t cnt_byte = cmd[0x12U];
  const uint8_t* end_ptr = cmd + 0x16U + static_cast<size_t>(cnt_byte) * 0x10U;
  if ((cmd[0x14U] & menu_ref<uint8_t>(0x00ad6137U)) == 0U) {
    return end_ptr;
  }

  uint8_t* sp = reinterpret_cast<uint8_t*>(CL_WaveSpawner_Alloc());
  if (!sp) return end_ptr; // 0x50960e: test %esi,%esi; je 0x5097f7
  if ((cmd[0x15U] & 1U) != 0U) {
    wr_u32(sp, 0xa0U, cl_ptr32_encode(reinterpret_cast<const void*>(&CL_WaveSpawner_CountAlive)));
  } else {
    wr_u32(sp, 0xa0U, cl_ptr32_encode(reinterpret_cast<const void*>(&CL_WaveSpawner_CheckEmpty)));
  }
  wr_u8(sp, 0xafU, menu_ref<uint8_t>(0x00ad6136U));
  const float base_pos[4] = {
    static_cast<float>(rd_i16(cmd, 2U)),
    static_cast<float>(rd_i16(cmd, 4U)),
    static_cast<float>(rd_i16(cmd, 6U)),
    1.0f
  };
  std::memcpy(sp, base_pos, 16U);
  std::memcpy(sp + 0x10U, base_pos, 16U);
  std::memcpy(sp + 0x30U, base_pos, 16U);
  float floor_hit[4] = {};
  CL_Stage_EvalFloor(floor_hit, reinterpret_cast<const float*>(sp + 0x30U));
  wr_f32(sp, 0x40U, static_cast<float>(rd_i16(cmd, 0x0aU)));
  wr_f32(sp, 0x44U, static_cast<float>(rd_i16(cmd, 0x0cU)));
  wr_f32(sp, 0x48U, static_cast<float>(rd_i16(cmd, 0x0eU)));
  wr_u32(sp, 0x4cU, 0U);

  int32_t total_hp = 0;
  const uint8_t* ent = cmd + 0x16U;
  uint32_t rem = cnt_byte;
  while (rem != 0U) {
    if ((ent[0x0dU] & menu_ref<uint8_t>(0x00ad6137U)) != 0U) {
      uint8_t* act = reinterpret_cast<uint8_t*>(CL_Enemy_Spawn(sp, 1, ent));
      act[0x1d6U] = 2U;
      act[0x1d0U] = 1U;
      act[0x1d7U] = 0U;
      if ((cmd[0x15U] & 1U) != 0U) {
        const uint8_t* stat = cl_ptr32_decode<const uint8_t>(rd_u32(act, 0x1e2cU));
        total_hp += static_cast<int32_t>(rd_i16(stat, 0U));
      }
      const uint8_t* desc = cl_ptr32_decode<const uint8_t>(rd_u32(act, 0x1dc8U));
      if (desc[4U] != 0U) {
        menu_ref<uint32_t>(0x00ad9bbcU) = 0U;
        menu_ref<uint8_t>(0x00ad6148U) = 1U;
        menu_ref<uint8_t>(0x00ad614aU) = 0U;
        menu_ref<uint32_t>(0x00ad6144U) = rd_u32(act, 0U);
        const uint8_t* stat = cl_ptr32_decode<const uint8_t>(rd_u32(act, 0x1e2cU));
        const uint16_t hp = rd_u16(stat, 0U);
        menu_ref<uint16_t>(0x00ad6150U) = hp;
        menu_ref<uint16_t>(0x00ad614eU) = hp;
        act[0x1e15U] = 1U;
        act[0x2bcU] = 1U;
        wr_u32(act, 0x284U, menu_ref<uint32_t>(0x00ad9f28U));
        menu_ref<uint8_t>(0x00ada1e3U) = static_cast<uint8_t>(menu_ref<uint8_t>(0x00ada1e3U) + 1U);
      }
    }
    ent += 0x10U;
    --rem;
  }
  if ((cmd[0x15U] & 1U) != 0U) {
    const int16_t hp16 = static_cast<int16_t>(total_hp);
    const int16_t div16 = menu_ref<int16_t>(0x00ad6152U);
    menu_ref<int16_t>(0x00ad614eU) = hp16;
    menu_ref<int16_t>(0x00ad6150U) = hp16;
    const int32_t denom = (div16 != 0) ? static_cast<int32_t>(div16) : 2;
    menu_ref<int16_t>(0x00ad6152U) = static_cast<int16_t>(static_cast<int32_t>(hp16) / denom);
  }
  return end_ptr;
}

// 0x00509810 FUN_00509810 (CL_Gcs_CmdSpawnWaveSpawner)
// @verified: emu_ab
// @vita: yes
extern "C" const uint8_t* CL_CDECL CL_Gcs_CmdSpawnWaveSpawner(const uint8_t* cmd) {
  const uint8_t* edi = cmd + 2U;
  const uint8_t cnt = rd_u8(edi, 0x11U);
  const uint8_t* end_ptr = cmd + 0x2eU + static_cast<size_t>(cnt) * 0x10U;
  if ((rd_u8(edi, 0x1bU) & menu_ref<uint8_t>(0x00ad6137U)) == 0U) {
    return end_ptr;
  }
  uint8_t* sp = reinterpret_cast<uint8_t*>(CL_WaveSpawner_Alloc());
  if (!sp) return end_ptr; /* 0x509834: cmp %ebx,%esi; je 0x509958 */

  const float base_pos[4] = {
    static_cast<float>(rd_i16(edi, 0U)),
    static_cast<float>(rd_i16(edi, 2U)),
    static_cast<float>(rd_i16(edi, 4U)),
    1.0f
  };
  std::memcpy(sp, base_pos, 16U);
  std::memcpy(sp + 0x10U, base_pos, 16U);
  std::memcpy(sp + 0x30U, base_pos, 16U);
  wr_f32(sp, 0x40U, static_cast<float>(rd_i16(edi, 0x08U)));
  wr_f32(sp, 0x44U, static_cast<float>(rd_i16(edi, 0x0aU)));
  wr_f32(sp, 0x48U, static_cast<float>(rd_i16(edi, 0x0cU)));
  wr_u32(sp, 0x4cU, 0U);
  wr_u32(sp, 0xb4U, cl_ptr32_encode(const_cast<uint8_t*>(edi)));
  wr_u8(sp, 0xbbU, 1U);
  wr_u8(sp, 0xbaU, 0U);
  wr_i16(sp, 0xb8U, rd_i16(edi, 0x14U));

  if (rd_i16(edi, 0x22U) != 0) {
    uint8_t* gen = reinterpret_cast<uint8_t*>(CL_Enemy_Spawn(sp, 1, edi + 0x1cU));
    gen[0x1d6U] = 8U;
    gen[0x1d0U] = 3U;
    gen[0x1d7U] = 0U;
    wr_u32(sp, 0xa0U, cl_ptr32_encode(reinterpret_cast<const void*>(&CL_WaveSpawner_CheckRelease)));
    wr_u8(sp, 0xb0U, 1U);
    wr_u32(sp, 0xa4U, rd_u32(gen, 0U));
  } else {
    wr_u32(sp, 0xa0U, cl_ptr32_encode(reinterpret_cast<const void*>(&CL_WaveSpawner_TickSpawnStep)));
    wr_u8(sp, 0xb0U, 0U);
    wr_u32(sp, 0xa4U, 0U);
  }
  wr_u8(sp, 0xafU, menu_ref<uint8_t>(0x00ad6136U));
  return end_ptr;
}

// 0x00509970 FUN_00509970 (CL_Gcs_CmdSpawnPlayer0)
// @verified: emu_ab
// @vita: yes
extern "C" const uint8_t* CL_CDECL CL_Gcs_CmdSpawnPlayer0(const uint8_t* cmd) {
  uint8_t* p0 = p0_u8();
  float* pos750 = reinterpret_cast<float*>(p0 + 0x750U);  // 0x00ada678
  float* pos234 = reinterpret_cast<float*>(p0 + 0x234U);  // 0x00ada15c
  pos750[0] = static_cast<float>(rd_i16(cmd, 2U));
  pos750[1] = static_cast<float>(rd_i16(cmd, 4U));
  pos750[2] = static_cast<float>(rd_i16(cmd, 6U));
  pos750[3] = 1.0f;

  const uint64_t floor_res = CL_Stage_EvalFloor(pos234, pos750);  // 0x00505570 -> _DAT_00adbd10..14
  wr_u32(p0, 0x1de8U, static_cast<uint32_t>(floor_res & 0xffffffffULL));
  wr_u32(p0, 0x1decU, static_cast<uint32_t>((floor_res >> 32U) & 0xffffffffULL));
  CL_Vec3_SetLen(pos234, pos234, 1.0f);                           // 0x004fcbd0
  std::memcpy(p0 + 0x224U, pos750, 16U);                          // 0x00ada14c..0x00ada158
  wr_u32(p0, 0x740U, 0U);
  wr_u32(p0, 0x748U, 0U);
  wr_u32(p0, 0x74cU, 0U);
  wr_u32(p0, 0x1120U, 0U);                                        // 0x00adb048
  wr_u32(p0, 0x1124U, 0U);                                        // 0x00adb04c
  // 0x00509a20: movsx ecx, BYTE PTR [ebx+0xe]; fmul ds:0x00592dcc (2*pi/256)
  const float yaw = static_cast<float>(static_cast<int8_t>(cmd[0x0eU])) * 0.024543693f;
  wr_f32(p0, 0x744U, yaw);                                        // 0x00ada66c
  wr_f32(p0, 0x1dd4U, yaw);                                       // 0x00adbcfc
  wr_u32(p0, 0x1128U, 0U);                                        // 0x00adb050
  wr_f32(p0, 0x112cU, 1.0f);                                      // 0x00adb054
  wr_u32(p0, 0x1110U, 0U);                                        // 0x00adb038
  wr_u32(p0, 0x1114U, 0U);                                        // 0x00adb03c
  wr_u32(p0, 0x1118U, 0U);                                        // 0x00adb040
  wr_f32(p0, 0x111cU, 1.0f);                                      // 0x00adb044

  CL_Stage_BindActorSlot(p0, pos750);                             // 0x004e3bd0
  std::memcpy(p0 + 0x1ae0U,
              CL_GLOBAL_PTR(uint32_t, g_StageLightRig, 0x00af5f28),
              0xb9U * 4U);                                        // 0x00af5f28 -> 0x00adba08
  std::memcpy(menu_slot_u8(0x00ad2e58U), pos750, 16U);            // 0x00ad2e58..0x00ad2e64

  const uint8_t* p0_desc = cl_ptr32_decode<uint8_t>(rd_u32(p0, 0x1dc8U));  // DAT_00adbcf0
  std::memcpy(menu_slot_u8(0x00ad2e68U), p0_desc + 0x90U, 8U * 4U);
  float max_r = rd_f32(p0_desc, 0x9cU);
  for (size_t i = 0U; i < 11U; ++i) {
    if (max_r <= kLegionWallRadius5cc878[i]) {
      max_r = kLegionWallRadius5cc878[i];
    }
  }
  max_r += 0.05f;
  wr_f32(menu_slot_u8(0x00ad2e74U), 0U, max_r);
  wr_f32(menu_slot_u8(0x00ad2e6cU), 0U, -max_r);

  uint8_t* sq = reinterpret_cast<uint8_t*>(CL_WaveSpawner_Alloc());  // 0x00506e20
  // 0x00509c7d: cmp %ecx,%eax; je 0x509cb5
  if (sq) {
    p0[0x1d6U] = 1U;                                              // DAT_00ada0fe
    p0[0x1d0U] = 0U;                                              // DAT_00ada0f8
    p0[0x1d7U] = 0U;                                              // DAT_00ada0ff
    wr_u32(p0, 0x288U, cl_ptr32_encode(sq));                      // DAT_00ada1b0
    sq[0xafU] = 0U;
    wr_u32(sq, 0xa0U, cl_ptr32_encode(reinterpret_cast<const void*>(&CL_Legion_SquadTick)));  // 0x005072e0
    wr_u32(sq, 0xa4U, rd_u32(p0, 0U));                            // DAT_00ad9f28 (Player0 handle)
  }
  return cmd + 0x12U;
}

// 0x00509cc0 FUN_00509cc0 (CL_Gcs_CmdSetFlag)
// @verified: emu_ab
// @vita: yes
extern "C" const uint8_t* CL_CDECL CL_Gcs_CmdSetFlag(const uint8_t* cmd) {
  const uint8_t idx = cmd[2];
  menu_ref<uint16_t>(0x00ad638eU + static_cast<uint32_t>(idx) * 2U) = static_cast<uint16_t>(cmd[3]);
  return cmd + 4U;
}

// 0x00509ce0 FUN_00509ce0 (CL_Gcs_CmdPreloadCpc)
// @verified: emu_ab
// @vita: yes
extern "C" const uint8_t* CL_CDECL CL_Gcs_CmdPreloadCpc(const uint8_t* cmd) {
  const int16_t slot_id = rd_i16(cmd, 2U);
  if (slot_id < 0x100) {
    // 0x509cf7: slot 0/1 (Sieg/Arcia) use preloaded P00.ALG (0x00ad62b8) and skip slot 0 overwrite
    if (slot_id < 0 || slot_id > 1) {
      CL_Cpc_LoadSlot(slot_id);
      const uint8_t* slot = reinterpret_cast<const uint8_t*>(CL_Cpc_GetSlot(static_cast<int32_t>(slot_id)));
      uint32_t cpc_h = 0U;
      if (slot) std::memcpy(&cpc_h, slot + 4U, 4U);
      const uint8_t* cpc_buf = cl_ptr32_decode<uint8_t>(cpc_h);
      if (cpc_buf && cpc_buf[3] != 0U) {
        CL_Alg_LoadP00(static_cast<int32_t>(slot_id));
      }
    }
    CL_Stage_MarkEnemySoundBank(static_cast<uint32_t>(slot_id));
  }
  return cmd + 4U;
}

// 0x00509d30 FUN_00509d30 (CL_Gcs_CmdSpawnItem)
// @verified: emu_ab
// @vita: yes
extern "C" const uint8_t* CL_CDECL CL_Gcs_CmdSpawnItem(const uint8_t* cmd) {
  if ((cmd[0x0dU] & menu_ref<uint8_t>(0x00ad6137U)) != 0U) {
    const uint8_t* p = cmd + 2U;
    CL_StageItem_Spawn(p, static_cast<int32_t>(p[8U]), 0U);
  }
  return cmd + 0x0eU;
}

// 0x00509d60 FUN_00509d60 (CL_Gcs_CmdSpawnDoor)
// @verified: emu_ab
// @vita: yes
extern "C" const uint8_t* CL_CDECL CL_Gcs_CmdSpawnDoor(const uint8_t* cmd) {
  CL_StageDoor_SpawnDoor(cmd + 2U);
  return cmd + 0x0eU;
}

// 0x00509da0 FUN_00509da0 (CL_Gcs_RunGroup)
// @verified: emu_ab
// @vita: yes
extern "C" const uint8_t* CL_CDECL CL_Gcs_RunGroup(uint8_t* stg_base, uint32_t group_idx) {
  const uint32_t grp_entry = rd_u32(stg_base, 8U + static_cast<size_t>(group_idx) * 4U);
  if (grp_entry == 0U) return nullptr;
  menu_ref<uint8_t>(0x00ad6135U) = static_cast<uint8_t>(group_idx);

  const uint8_t* p = ((grp_entry & 0x80000000U) != 0U)
                         ? cl_ptr32_decode<const uint8_t>(grp_entry)
                         : (stg_base + grp_entry);
  while (p) {
    const uint16_t hdr = rd_u16(p, 0U);
    if (hdr == 0U) break;
    const uint32_t cid = hdr & 0xffU;
    switch (cid) {
      case 1U: p = CL_Gcs_CmdSpawnGroup(p); break;
      case 2U: p = CL_Gcs_CmdSpawnWaveSpawner(p); break;
      case 3U: p = CL_Gcs_CmdSpawnPlayer0(p); break;
      case 4U: p = CL_Gcs_CmdSetFlag(p); break;
      case 5U: p = CL_Gcs_CmdPreloadCpc(p); break;
      case 6U: p = CL_Gcs_CmdSpawnItem(p); break;
      case 7U: p = CL_Gcs_CmdSpawnDoor(p); break;
      case 8U: p += 0x0aU; break;
      case 9U: p += 0x42U; break;
      default: return p;
    }
  }
  return p;
}

// 0x00509e30 FUN_00509e30 (CL_Gcs_Relocate)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Gcs_Relocate(uint8_t* stg_base) {
  if (stg_base[3] != 0U) {
    const uint16_t cnt = rd_u16(stg_base, 4U);
    uint8_t* p = stg_base + 8U;
    for (uint32_t i = 0U; i < static_cast<uint32_t>(cnt); ++i) {
      const uint32_t off = rd_u32(p, 0U);
      wr_u32(p, 0U, cl_ptr32_encode(stg_base + off));
      p += 4U;
    }
    stg_base[3] = 0U;
  }
}

// ============================================================================
// GCS Bytecode VM (0x00509e60..0x0050b217)
// Exact opcode table from 0x0060388c[0..0x43]
// ============================================================================

// 0x00509e60 FUN_00509e60 (CL_GcsOp_Nop4)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL CL_GcsOp_Nop4(void* thread_state, uint8_t* cmd) {
  (void)thread_state;
  return cmd + 4U;
}

// 0x00509e70 FUN_00509e70 (CL_GcsOp_Halt)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL CL_GcsOp_Halt(void* thread_state, uint8_t* cmd) {
  (void)cmd;
  wr_u32(thread_state, 8U, 0U);
  return nullptr;
}

// 0x00509eb0 FUN_00509eb0 (CL_GcsOp_StageClear)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL CL_GcsOp_StageClear(void* thread_state, uint8_t* cmd) {
  (void)thread_state;
  CL_Gcs_PostEvent((static_cast<uint32_t>(cmd[1]) << 8U) | 5U);
  return nullptr;
}

// 0x00509ed0 FUN_00509ed0 (CL_GcsOp_JumpRel16)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL CL_GcsOp_JumpRel16(void* thread_state, uint8_t* cmd) {
  (void)thread_state;
  return cmd + rd_i16(cmd, 2U);
}

// 0x00509ee0 FUN_00509ee0 (CL_GcsOp_WaitCounter)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL CL_GcsOp_WaitCounter(void* thread_state, uint8_t* cmd) {
  wr_u32(thread_state, 8U, cl_ptr32_encode(cmd + 4U));
  wr_u16(thread_state, 0x12U, rd_u16(cmd, 2U));
  wr_u32(thread_state, 0x0cU, cl_ptr32_encode(reinterpret_cast<const void*>(&CL_GcsWait_CounterReached)));
  if (CL_GcsWait_CounterReached(thread_state) != 0U) {
    return cl_ptr32_decode<uint8_t>(rd_u32(thread_state, 8U));
  }
  return nullptr;
}

// 0x00509f40 FUN_00509f40 (CL_GcsOp_DelayFrames)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL CL_GcsOp_DelayFrames(void* thread_state, uint8_t* cmd) {
  wr_u32(thread_state, 8U, cl_ptr32_encode(cmd + 4U));
  wr_u16(thread_state, 0x12U, rd_u16(cmd, 2U));
  wr_u32(thread_state, 0x0cU, cl_ptr32_encode(reinterpret_cast<const void*>(&CL_GcsWait_DelayFrames)));
  if (CL_GcsWait_DelayFrames(thread_state) != 0U) {
    return cl_ptr32_decode<uint8_t>(rd_u32(thread_state, 8U));
  }
  return nullptr;
}

// 0x00509fb0 FUN_00509fb0 (CL_GcsOp_SetFlag8)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL CL_GcsOp_SetFlag8(void* thread_state, uint8_t* cmd) {
  (void)thread_state;
  const uint8_t flg = cmd[1];
  if ((flg & 0xf0U) != 0U) {
    menu_ref<uint8_t>(0x00ad63aeU + (flg & 0x0fU)) = menu_ref<uint8_t>(0x00ad63aeU + (flg >> 4U));
  } else {
    menu_ref<uint8_t>(0x00ad63aeU + flg) = cmd[2];
  }
  return cmd + 4U;
}

// 0x0050a000 FUN_0050a000 (CL_GcsOp_AddFlag8)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL CL_GcsOp_AddFlag8(void* thread_state, uint8_t* cmd) {
  (void)thread_state;
  menu_ref<uint8_t>(0x00ad63aeU + cmd[1]) =
      static_cast<uint8_t>(menu_ref<uint8_t>(0x00ad63aeU + cmd[1]) + cmd[2]);
  return cmd + 4U;
}

// 0x0050a020 FUN_0050a020 (CL_GcsOp_SetVar16)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL CL_GcsOp_SetVar16(void* thread_state, uint8_t* cmd) {
  (void)thread_state;
  menu_ref<uint16_t>(0x00ad638eU + static_cast<uint32_t>(cmd[1]) * 2U) = rd_u16(cmd, 2U);
  return cmd + 4U;
}

// 0x0050a040 FUN_0050a040 (CL_GcsOp_AddVar16)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL CL_GcsOp_AddVar16(void* thread_state, uint8_t* cmd) {
  (void)thread_state;
  uint16_t& slot = menu_ref<uint16_t>(0x00ad638eU + static_cast<uint32_t>(cmd[1]) * 2U);
  slot = static_cast<uint16_t>(slot + rd_u16(cmd, 2U));
  return cmd + 4U;
}

// 0x0050a060 FUN_0050a060 (CL_GcsOp_BranchFlagByte)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL CL_GcsOp_BranchFlagByte(void* thread_state, uint8_t* cmd) {
  (void)thread_state;
  const int32_t lhs = static_cast<int32_t>(menu_ref<uint8_t>(0x00ad63aeU + cmd[2]));
  int32_t rhs = static_cast<int32_t>(rd_i16(cmd, 4U));
  if (cmd[3] != 0U) {
    rhs = static_cast<int32_t>(menu_ref<uint8_t>(0x00ad63aeU + static_cast<uint32_t>(rhs)));
  }
  return eval_cmp_i32(cmd[1], lhs, rhs) ? (cmd + rd_i16(cmd, 6U)) : (cmd + 8U);
}

// 0x0050a100 FUN_0050a100 (CL_GcsOp_WaitFlagByte)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL CL_GcsOp_WaitFlagByte(void* thread_state, uint8_t* cmd) {
  wr_u32(thread_state, 0x14U, static_cast<uint32_t>(cmd[1]));
  wr_u32(thread_state, 0x18U, static_cast<uint32_t>(cmd[2]));
  wr_u32(thread_state, 0x1cU, static_cast<uint32_t>(static_cast<int32_t>(rd_i16(cmd, 4U))));
  wr_u16(thread_state, 0x12U, rd_u16(cmd, 6U));
  wr_u32(thread_state, 8U, cl_ptr32_encode(cmd + 8U));
  wr_u32(thread_state, 0x0cU, cl_ptr32_encode(reinterpret_cast<const void*>(&CL_GcsWait_ByteFlagCond)));
  if (CL_GcsWait_ByteFlagCond(thread_state) != 0U) {
    return cl_ptr32_decode<uint8_t>(rd_u32(thread_state, 8U));
  }
  return nullptr;
}

// 0x0050a220 FUN_0050a220 (CL_GcsOp_WaitFlagByteReuse)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL CL_GcsOp_WaitFlagByteReuse(void* thread_state, uint8_t* cmd) {
  wr_u32(thread_state, 8U, cl_ptr32_encode(cmd + 4U));
  wr_u32(thread_state, 0x14U, static_cast<uint32_t>(cmd[1]));
  wr_u32(thread_state, 0x0cU, cl_ptr32_encode(reinterpret_cast<const void*>(&CL_GcsWait_ByteFlagCond)));
  if (CL_GcsWait_ByteFlagCond(thread_state) != 0U) {
    return cl_ptr32_decode<uint8_t>(rd_u32(thread_state, 8U));
  }
  return nullptr;
}

// 0x0050a260 FUN_0050a260 (CL_GcsOp_WaitFlagByteReuseTimed)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL CL_GcsOp_WaitFlagByteReuseTimed(void* thread_state, uint8_t* cmd) {
  wr_u32(thread_state, 8U, cl_ptr32_encode(cmd + 4U));
  wr_u32(thread_state, 0x14U, static_cast<uint32_t>(cmd[1]));
  wr_u16(thread_state, 0x12U, rd_u16(cmd, 2U));
  wr_u32(thread_state, 0x0cU, cl_ptr32_encode(reinterpret_cast<const void*>(&CL_GcsWait_ByteFlagCond)));
  if (CL_GcsWait_ByteFlagCond(thread_state) != 0U) {
    return cl_ptr32_decode<uint8_t>(rd_u32(thread_state, 8U));
  }
  return nullptr;
}

// 0x0050a3c0 FUN_0050a3c0 (CL_GcsOp_BranchChar)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL CL_GcsOp_BranchChar(void* thread_state, uint8_t* cmd) {
  (void)thread_state;
  const uint8_t mode = cmd[1];
  if (mode == 0U) {
    if (mc_u8()[0x0eU] == 0U) return cmd + rd_i16(cmd, 2U);
  } else if (mode == 1U) {
    if (mc_u8()[0x0eU] == 1U) return cmd + rd_i16(cmd, 2U);
  }
  return cmd + 4U;
}

// 0x0050a400 FUN_0050a400 (CL_GcsOp_BranchLegionMask)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL CL_GcsOp_BranchLegionMask(void* thread_state, uint8_t* cmd) {
  (void)thread_state;
  uint32_t cnt = mc_u8()[0x04U];
  const uint32_t mask = rd_u16(cmd, 2U);
  uint32_t hit = 0U;
  while (cnt != 0U) {
    const uint8_t id = mc_u8()[0x05U + cnt];
    --cnt;
    if (id != 0xffU && (mask & (1U << (id & 0x1fU))) != 0U) {
      hit = 1U;
    }
  }
  if (cmd[1] != 0U) {
    hit = (hit == 0U) ? 1U : 0U;
  }
  return (hit != 0U) ? (cmd + rd_i16(cmd, 6U)) : (cmd + 8U);
}

// 0x0050a470 FUN_0050a470 (CL_GcsOp_BranchBossState)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL CL_GcsOp_BranchBossState(void* thread_state, uint8_t* cmd) {
  (void)thread_state;
  const uint8_t* boss = reinterpret_cast<const uint8_t*>(
      CL_Handle_Resolve(menu_ref<uint32_t>(0x00ad6144U)));
  switch (cmd[1]) {
    case 0U:
      if (menu_ref<uint8_t>(0x00ad6148U) != 0U) return cmd + rd_i16(cmd, 2U);
      break;
    case 1U:
      if (menu_ref<uint8_t>(0x00ad6148U) == 0U) return cmd + rd_i16(cmd, 2U);
      break;
    case 2U:
      if (menu_ref<uint8_t>(0x00ad6148U) != 0U && menu_ref<uint16_t>(0x00ad6150U) != 0U) {
        return cmd + rd_i16(cmd, 2U);
      }
      break;
    case 3U: {
      const uint8_t st = menu_ref<uint8_t>(0x00ad6148U);
      if (st != 0U) {
        if (st == 1U) {
          if (boss[0x1d3U] == 0U && menu_ref<uint16_t>(0x00ad6150U) == 0U) {
            return cmd + rd_i16(cmd, 2U);
          }
        } else if (menu_ref<uint16_t>(0x00ad6150U) == 0U) {
          return cmd + rd_i16(cmd, 2U);
        }
      }
      break;
    }
    default:
      break;
  }
  return cmd + 4U;
}

// 0x0050a520 FUN_0050a520 (CL_GcsOp_RegisterSub)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL CL_GcsOp_RegisterSub(void* thread_state, uint8_t* cmd) {
  (void)thread_state;
  const uint8_t idx = cmd[2];
  menu_ref<uint8_t>(0x00ad62bcU + idx) = cmd[1];
  uint8_t* base = cl_ptr32_decode<uint8_t>(menu_ref<uint32_t>(0x00ad61c4U));
  menu_ref<uint32_t>(0x00ad62d0U + static_cast<uint32_t>(idx) * 4U) =
      cl_ptr32_encode(base + rd_u32(cmd, 4U));
  return cmd + 8U;
}

// 0x0050a550 FUN_0050a550 (CL_GcsOp_RunGroup)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL CL_GcsOp_RunGroup(void* thread_state, uint8_t* cmd) {
  menu_ref<uint8_t>(0x00ad6136U) = cmd[1];
  const uint32_t stg_tok = rd_u32(thread_state, 4U);
  uint8_t* stg = cl_ptr32_decode<uint8_t>(stg_tok);
  CL_Gcs_RunGroup(stg, static_cast<uint32_t>(cmd[1]));
  return cmd + 4U;
}

// 0x0050a5a0 FUN_0050a5a0 (CL_GcsOp_WaitWaveGroup)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL CL_GcsOp_WaitWaveGroup(void* thread_state, uint8_t* cmd) {
  wr_u32(thread_state, 0x14U, static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(cmd[1]))));
  wr_u32(thread_state, 0x0cU, cl_ptr32_encode(reinterpret_cast<const void*>(&CL_GcsWait_WaveGroupClear)));
  wr_u32(thread_state, 8U, cl_ptr32_encode(cmd + 4U));
  if (CL_GcsWait_WaveGroupClear(thread_state) != 0U) {
    return cl_ptr32_decode<uint8_t>(rd_u32(thread_state, 8U));
  }
  return nullptr;
}

// 0x0050a660 FUN_0050a660 (CL_GcsOp_WaitCutsceneEnd)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL CL_GcsOp_WaitCutsceneEnd(void* thread_state, uint8_t* cmd) {
  wr_u32(thread_state, 8U, cl_ptr32_encode(cmd + 4U));
  wr_u32(thread_state, 0x0cU, cl_ptr32_encode(reinterpret_cast<const void*>(&CL_GcsWait_CutsceneEnd)));
  if (CL_GcsWait_CutsceneEnd(thread_state) != 0U) {
    return cl_ptr32_decode<uint8_t>(rd_u32(thread_state, 8U));
  }
  return nullptr;
}

// 0x0050a6e0 FUN_0050a6e0 (CL_GcsOp_WaitHudEvent)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL CL_GcsOp_WaitHudEvent(void* thread_state, uint8_t* cmd) {
  wr_u32(thread_state, 8U, cl_ptr32_encode(cmd + 4U));
  wr_u32(thread_state, 0x0cU, cl_ptr32_encode(reinterpret_cast<const void*>(&CL_GcsWait_HudEventDone)));
  if (CL_GcsWait_HudEventDone(thread_state) != 0U) {
    return cl_ptr32_decode<uint8_t>(rd_u32(thread_state, 8U));
  }
  return nullptr;
}

// 0x0050a750 FUN_0050a750 (CL_GcsOp_WaitFlag6377)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL CL_GcsOp_WaitFlag6377(void* thread_state, uint8_t* cmd) {
  wr_u32(thread_state, 8U, cl_ptr32_encode(cmd + 4U));
  wr_u32(thread_state, 0x0cU, cl_ptr32_encode(reinterpret_cast<const void*>(&CL_GcsWait_Flag6377Clear)));
  if (CL_GcsWait_Flag6377Clear(thread_state) != 0U) {
    return cl_ptr32_decode<uint8_t>(rd_u32(thread_state, 8U));
  }
  return nullptr;
}

// 0x0050a7c0 FUN_0050a7c0 (CL_GcsOp_WaitDoorCutscene)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL CL_GcsOp_WaitDoorCutscene(void* thread_state, uint8_t* cmd) {
  wr_u32(thread_state, 8U, cl_ptr32_encode(cmd + 4U));
  wr_u32(thread_state, 0x14U, static_cast<uint32_t>(cmd[1]));
  wr_u32(thread_state, 0x0cU, cl_ptr32_encode(reinterpret_cast<const void*>(&CL_GcsWait_DoorCutscene)));
  if (CL_GcsWait_DoorCutscene(thread_state) != 0U) {
    return cl_ptr32_decode<uint8_t>(rd_u32(thread_state, 8U));
  }
  return nullptr;
}

// 0x0050a830 FUN_0050a830 (CL_GcsOp_SetInputEnable)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL CL_GcsOp_SetInputEnable(void* thread_state, uint8_t* cmd) {
  (void)thread_state;
  menu_ref<uint8_t>(0x00ad63eaU) = cmd[1];
  return cmd + 4U;
}

// 0x0050a850 FUN_0050a850 (CL_GcsOp_SetProgressFlag)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL CL_GcsOp_SetProgressFlag(void* thread_state, uint8_t* cmd) {
  (void)thread_state;
  menu_ref<uint8_t>(0x00ad9cbcU + cmd[1]) = cmd[2];
  return cmd + 4U;
}

// 0x0050a870 FUN_0050a870 (CL_GcsOp_TeleportPlayer)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL CL_GcsOp_TeleportPlayer(void* thread_state, uint8_t* cmd) {
  (void)thread_state;
  const float pos[4] = {
    static_cast<float>(rd_i16(cmd, 2U)),
    static_cast<float>(rd_i16(cmd, 4U)),
    static_cast<float>(rd_i16(cmd, 6U)),
    1.0f
  };
  const float rot[4] = { 0.0f, gcs_byte_to_rad(cmd[1]), 0.0f, 0.0f };
  CL_Player_SpawnAt(p0_u8(), pos, rot);
  return cmd + 8U;
}

// 0x0050a900 FUN_0050a900 (CL_GcsOp_SetRegionTrigger)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL CL_GcsOp_SetRegionTrigger(void* thread_state, uint8_t* cmd) {
  (void)thread_state;
  const uint8_t idx = cmd[1];
  std::memcpy(menu_slot_u8(0x00ad6228U) + static_cast<size_t>(idx) * 8U, cmd + 4U, 8U);
  menu_ref<uint8_t>(0x00ad62a8U + idx) = 0U;
  return cmd + 12U;
}

// 0x0050a940 FUN_0050a940 (CL_GcsOp_SetDoorTrigger)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL CL_GcsOp_SetDoorTrigger(void* thread_state, uint8_t* cmd) {
  (void)thread_state;
  menu_ref<uint32_t>(0x00ad61e8U + static_cast<uint32_t>(cmd[1]) * 4U) = cl_ptr32_encode(cmd + 4U);
  return cmd + 8U;
}

// 0x0050a960 FUN_0050a960 (CL_GcsOp_SetFog)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL CL_GcsOp_SetFog(void* thread_state, uint8_t* cmd) {
  (void)thread_state;
  const uint64_t fc = (static_cast<uint64_t>(cmd[3]) << 16U) |
                      (static_cast<uint64_t>(cmd[2]) << 8U) |
                      static_cast<uint64_t>(cmd[1]);
  CL_GLOBAL_VAR(uint32_t, g_FogColorCur, 0x00ad03e0) = static_cast<uint32_t>(fc & 0xffffffffULL);
  CL_GLOBAL_VAR(uint32_t, g_FogColorAlt, 0x00ad03e4) = static_cast<uint32_t>(fc >> 32U);
  const float f4 = rd_f32(cmd, 4U);
  const float f8 = rd_f32(cmd, 8U);
  CL_Camera_SetDepthFadeRange(f8, f4);
  CL_Scene_SetFog(1U, f4, f8, cmd[1], cmd[2], cmd[3]);
  return cmd + 12U;
}

// 0x0050ab10 FUN_0050ab10 (CL_GcsOp_SetScreenFade)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL CL_GcsOp_SetScreenFade(void* thread_state, uint8_t* cmd) {
  (void)thread_state;
  const uint16_t frames = rd_u16(cmd, 2U);
  const uint32_t target_col = rd_u32(cmd, 4U);
  menu_ref<uint16_t>(0x00ad61b0U) = frames;
  menu_ref<uint32_t>(0x00ad61acU) = target_col;
  if (frames == 0U) {
    menu_ref<uint32_t>(0x00ad61a8U) = target_col;
  }
  menu_ref<uint8_t>(0x00ad63eeU) |= 0x20U;
  return cmd + 8U;
}

// 0x0050aba0 FUN_0050aba0 (CL_GcsOp_WaitFadeTimer)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL CL_GcsOp_WaitFadeTimer(void* thread_state, uint8_t* cmd) {
  wr_u32(thread_state, 0x14U, static_cast<uint32_t>(rd_u16(cmd, 2U)));
  wr_u32(thread_state, 8U, cl_ptr32_encode(cmd + 4U));
  wr_u32(thread_state, 0x0cU, cl_ptr32_encode(reinterpret_cast<const void*>(&CL_GcsWait_TimerLe)));
  if (CL_GcsWait_TimerLe(thread_state) != 0U) {
    return cl_ptr32_decode<uint8_t>(rd_u32(thread_state, 8U));
  }
  return nullptr;
}

// 0x0050ac10 FUN_0050ac10 (CL_GcsOp_SetFloatPair)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL CL_GcsOp_SetFloatPair(void* thread_state, uint8_t* cmd) {
  (void)thread_state;
  menu_ref<float>(0x00ad61a0U) = rd_f32(cmd, 4U);
  menu_ref<float>(0x00ad61a4U) = rd_f32(cmd, 8U);
  return cmd + 12U;
}

// 0x0050ac30 FUN_0050ac30 (CL_GcsOp_SetVecSlot)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL CL_GcsOp_SetVecSlot(void* thread_state, uint8_t* cmd) {
  (void)thread_state;
  std::memcpy(menu_slot_u8(0x00ad5470U) + static_cast<size_t>(cmd[1]) * 16U, cmd + 4U, 16U);
  return cmd + 20U;
}

// 0x0050ac70 FUN_0050ac70 (CL_GcsOp_SetCutsceneAnchor)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL CL_GcsOp_SetCutsceneAnchor(void* thread_state, uint8_t* cmd) {
  (void)thread_state;
  const float cpos[4] = {
    static_cast<float>(rd_i16(cmd, 2U)),
    static_cast<float>(rd_i16(cmd, 4U)),
    static_cast<float>(rd_i16(cmd, 6U)),
    1.0f
  };
  const float crot[4] = { 0.0f, gcs_byte_to_rad(cmd[1]), 0.0f, 0.0f };
  std::memcpy(menu_slot_u8(0x00ad2ab8U), cpos, 16U);
  std::memcpy(menu_slot_u8(0x00ad2ac8U), crot, 16U);
  return cmd + 8U;
}

// 0x0050acf0 FUN_0050acf0 (CL_GcsOp_SnapCamera)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL CL_GcsOp_SnapCamera(void* thread_state, uint8_t* cmd) {
  (void)thread_state;
  float tmp[4] = {};
  const float* target = nullptr;
  switch (cmd[1]) {
    case 2U:
      target = reinterpret_cast<const float*>(menu_slot_u8(0x00ad2ab8U));
      break;
    case 3U:
      target = tmp;
      break;
    case 4U: {
      const int32_t idx = static_cast<int8_t>(cmd[2]);
      uint8_t* node = cl_ptr32_decode<uint8_t>(
          menu_ref<uint32_t>(0x00ad6310U + static_cast<uint32_t>(idx) * 4U));
      if (!node) return cmd + 4U; /* 0x50ad44: add $0x10,%eax; je 0x50ad71 */
      target = reinterpret_cast<const float*>(node + 0x10U + 0x750U);
      break;
    }
    case 5U:
      CL_Vec4_SubProxy(tmp, reinterpret_cast<const float*>(menu_slot_u8(0x00ada678U)),
                       reinterpret_cast<const float*>(menu_slot_u8(0x00ada738U)));
      target = tmp;
      break;
    case 6U: {
      const uint8_t* boss = reinterpret_cast<const uint8_t*>(
          CL_Handle_Resolve(menu_ref<uint32_t>(0x00ad6144U)));
      if (!boss) return cmd + 4U; /* 0x50ad5a: test %eax,%eax; je 0x50ad71 */
      target = reinterpret_cast<const float*>(boss + 0x750U);
      break;
    }
    default:
      return cmd + 4U;
  }
  if (target != nullptr) { /* 0x50ad64: test %esi,%esi; je 0x50ad71 */
    CL_Camera_SnapToTarget(target);
  }
  return cmd + 4U;
}

// 0x0050ad90 FUN_0050ad90 (CL_GcsOp_SetTimerWord)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL CL_GcsOp_SetTimerWord(void* thread_state, uint8_t* cmd) {
  (void)thread_state;
  const uint16_t val = rd_u16(cmd, 2U);
  if (cmd[1] != 0U) {
    menu_ref<uint16_t>(0x00ad63c2U) = val;
  } else {
    menu_ref<uint16_t>(0x00ad63c4U) = val;
  }
  return cmd + 4U;
}

// 0x0050adc0 FUN_0050adc0 (CL_GcsOp_CommitBattleStats)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL CL_GcsOp_CommitBattleStats(void* thread_state, uint8_t* cmd) {
  (void)thread_state;
  if (cmd[1] == 1U) {
    std::memcpy(menu_slot_u8(0x00ad6364U), menu_slot_u8(0x00ad6354U), 16U);
    menu_ref<uint8_t>(0x00ad6377U) = 1U;
  } else if (cmd[1] == 2U) {
    menu_ref<uint8_t>(0x00ad6377U) = 2U;
  }
  std::memset(menu_slot_u8(0x00ad6354U), 0, 14U);
  return cmd + 4U;
}

// 0x0050ae30 FUN_0050ae30 (CL_GcsOp_SetBannerParam)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL CL_GcsOp_SetBannerParam(void* thread_state, uint8_t* cmd) {
  (void)thread_state;
  menu_ref<uint8_t>(0x00ad63d4U) = cmd[1];
  menu_ref<uint16_t>(0x00ad63d0U) = rd_u16(cmd, 2U);
  return cmd + 4U;
}

// 0x0050ae50 FUN_0050ae50 (CL_GcsOp_ResetDrawAndHeal)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL CL_GcsOp_ResetDrawAndHeal(void* thread_state, uint8_t* cmd) {
  (void)thread_state;
  CL_Gs_ResetAndInitDrawEnv();
  menu_ref<uint16_t>(0x00ad614cU) = 0xffffU;
  if (menu_ref<uint16_t>(0x00adbd34U) == 0U) {
    menu_ref<uint16_t>(0x00adbd34U) = 1U;
  }
  menu_ref<uint16_t>(0x00adbd30U) = 0xffffU;
  menu_ref<uint32_t>(0x00adbd40U) = 0U;
  menu_ref<uint8_t>(0x00ada0adU) &= 0xfeU;
  return cmd + 4U;
}

// 0x0050aea0 FUN_0050aea0 (CL_GcsOp_SetPlayerEventState)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL CL_GcsOp_SetPlayerEventState(void* thread_state, uint8_t* cmd) {
  (void)thread_state;
  menu_ref<uint8_t>(0x00adbd21U) = cmd[1];
  CL_Actor_SetState(p0_u8(), 0x10U);
  return cmd + 4U;
}

// 0x0050aed0 FUN_0050aed0 (CL_GcsOp_SetFlag6376)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL CL_GcsOp_SetFlag6376(void* thread_state, uint8_t* cmd) {
  (void)thread_state;
  menu_ref<uint8_t>(0x00ad6376U) = cmd[1];
  return cmd + 4U;
}

// 0x0050aef0 FUN_0050aef0 (CL_GcsOp_SetBossDiv)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL CL_GcsOp_SetBossDiv(void* thread_state, uint8_t* cmd) {
  (void)thread_state;
  menu_ref<uint16_t>(0x00ad6152U) = static_cast<uint16_t>(cmd[1]);
  return cmd + 4U;
}

// 0x0050af50 FUN_0050af50 (CL_GcsOp_SetStageSlotParam)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL CL_GcsOp_SetStageSlotParam(void* thread_state, uint8_t* cmd) {
  (void)thread_state;
  uint8_t* stage = reinterpret_cast<uint8_t*>(CL_GLOBAL_VAR(uintptr_t, g_StageSlotPtr, 0x00ad0404));
  const uint32_t idx = (static_cast<uint32_t>(cmd[3]) << 4U) + static_cast<uint32_t>(cmd[2]);
  wr_u32(stage, static_cast<size_t>(idx) * 0xa0U + 0x58U, rd_u32(cmd, 4U));
  return cmd + 8U;
}

// 0x0050af80 FUN_0050af80 (CL_GcsOp_SetRankDelta)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL CL_GcsOp_SetRankDelta(void* thread_state, uint8_t* cmd) {
  (void)thread_state;
  uint8_t* su = reinterpret_cast<uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_StageUnlockSlot, 0x00afd8c0));
  const int8_t base_rank = static_cast<int8_t>(su[0x00afd8f3U - 0x00afd8c0U]);
  const uint8_t diff = mc_u8()[0x09U];
  const int8_t delta = static_cast<int8_t>(cmd[1U + diff]);
  mc_u8()[0x0aU] = static_cast<uint8_t>(delta);
  int8_t v = static_cast<int8_t>(base_rank + delta);
  menu_ref<uint8_t>(0x00ad6374U) = static_cast<uint8_t>(v);
  if (diff == 0U) {
    if (v < 0) {
      menu_ref<uint8_t>(0x00ad6374U) = 0U;
    } else if (v > 7) {
      menu_ref<uint8_t>(0x00ad6374U) = 7U;
    } else {
      menu_ref<uint8_t>(0x00ad6374U) = static_cast<uint8_t>(v);
    }
  } else if (diff == 1U) {
    if (v < 4) {
      menu_ref<uint8_t>(0x00ad6374U) = 4U;
    } else if (v > 11) {
      menu_ref<uint8_t>(0x00ad6374U) = 11U;
    } else {
      menu_ref<uint8_t>(0x00ad6374U) = static_cast<uint8_t>(v);
    }
  } else if (diff == 2U) {
    if (v < 8) {
      menu_ref<uint8_t>(0x00ad6374U) = 8U;
    } else if (v > 15) {
      menu_ref<uint8_t>(0x00ad6374U) = 15U;
    } else {
      menu_ref<uint8_t>(0x00ad6374U) = static_cast<uint8_t>(v);
    }
  }
  return cmd + 4U;
}

// 0x0050b020 FUN_0050b020 (CL_GcsOp_SetMissionByte0b)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL CL_GcsOp_SetMissionByte0b(void* thread_state, uint8_t* cmd) {
  (void)thread_state;
  mc_u8()[0x0bU] = cmd[2];
  return cmd + 4U;
}

// 0x0050b040 FUN_0050b040 (CL_GcsOp_SetStagePar0)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL CL_GcsOp_SetStagePar0(void* thread_state, uint8_t* cmd) {
  (void)thread_state;
  if (cmd[1] == mc_u8()[0x0eU]) {
    CL_GLOBAL_PTR(uint32_t, g_StageUnlockSlot, 0x00afd8c0)[0] =
        rd_u32(cmd, 4U + static_cast<size_t>(mc_u8()[0x09U]) * 4U);
  }
  return cmd + 0x10U;
}

// 0x0050b070 FUN_0050b070 (CL_GcsOp_SetStagePar1)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL CL_GcsOp_SetStagePar1(void* thread_state, uint8_t* cmd) {
  (void)thread_state;
  if (cmd[1] == mc_u8()[0x0eU]) {
    CL_GLOBAL_PTR(uint32_t, g_StageUnlockSlot, 0x00afd8c0)[1] =
        rd_u32(cmd, 4U + static_cast<size_t>(mc_u8()[0x09U]) * 4U);
  }
  return cmd + 0x10U;
}

// 0x0050b0a0 FUN_0050b0a0 (CL_GcsOp_SetStageParW0)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL CL_GcsOp_SetStageParW0(void* thread_state, uint8_t* cmd) {
  (void)thread_state;
  if (cmd[1] == mc_u8()[0x0eU]) {
    uint8_t* su = reinterpret_cast<uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_StageUnlockSlot, 0x00afd8c0));
    wr_u16(su, 0x10U, rd_u16(cmd, 2U + static_cast<size_t>(mc_u8()[0x09U]) * 2U));
  }
  return cmd + 8U;
}

// 0x0050b0d0 FUN_0050b0d0 (CL_GcsOp_SetStageParW1)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL CL_GcsOp_SetStageParW1(void* thread_state, uint8_t* cmd) {
  (void)thread_state;
  if (cmd[1] == mc_u8()[0x0eU]) {
    uint8_t* su = reinterpret_cast<uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_StageUnlockSlot, 0x00afd8c0));
    wr_u16(su, 0x12U, rd_u16(cmd, 2U + static_cast<size_t>(mc_u8()[0x09U]) * 2U));
  }
  return cmd + 8U;
}

using ClGcsOpFn = uint8_t* (CL_CDECL *)(void*, uint8_t*);
using ClGcsWaitFn = uint32_t (CL_CDECL *)(void*);

static const ClGcsOpFn kGcsOpTable_0060388c[68] = {
  &CL_GcsOp_Nop4,                  // 0x00 0x00509e60
  &CL_GcsOp_StageClear,            // 0x01 0x00509eb0
  &CL_GcsOp_JumpRel16,             // 0x02 0x00509ed0
  &CL_GcsOp_Nop4,                  // 0x03 0x00509e60
  &CL_GcsOp_WaitCounter,           // 0x04 0x00509ee0
  &CL_GcsOp_DelayFrames,           // 0x05 0x00509f40
  &CL_GcsOp_SetFlag8,              // 0x06 0x00509fb0
  &CL_GcsOp_AddFlag8,              // 0x07 0x0050a000
  &CL_GcsOp_BranchFlagByte,        // 0x08 0x0050a060
  &CL_GcsOp_WaitFlagByte,          // 0x09 0x0050a100
  &CL_GcsOp_Halt,                  // 0x0a 0x00509e70
  &gcs_op_callsub_thunk,           // 0x0b 0x00509e80
  &CL_GcsOp_Nop4,                  // 0x0c 0x00509e60
  &CL_GcsOp_Nop4,                  // 0x0d 0x00509e60
  &CL_GcsOp_Nop4,                  // 0x0e 0x00509e60
  &CL_GcsOp_Nop4,                  // 0x0f 0x00509e60
  &CL_GcsOp_SetVar16,              // 0x10 0x0050a020
  &CL_GcsOp_AddVar16,              // 0x11 0x0050a040
  &CL_GcsOp_BranchVar16,           // 0x12 0x0050a2a0
  &CL_GcsOp_WaitFlagByteReuse,     // 0x13 0x0050a220
  &CL_GcsOp_WaitFlagByteReuseTimed,// 0x14 0x0050a260
  &CL_GcsOp_RegisterSub,           // 0x15 0x0050a520
  &CL_GcsOp_Nop4,                  // 0x16 0x00509e60
  &CL_GcsOp_WaitWaveGroup,         // 0x17 0x0050a5a0
  &CL_GcsOp_RunGroup,              // 0x18 0x0050a550
  &CL_GcsOp_SetWaveGroupMode,      // 0x19 0x0050a580
  &CL_GcsOp_PostEvent,             // 0x1a 0x0050a7a0
  &CL_GcsOp_WaitDoorCutscene,      // 0x1b 0x0050a7c0
  &CL_GcsOp_StartCutsceneAbort,    // 0x1c 0x0050a630
  &CL_GcsOp_WaitCutsceneEnd,       // 0x1d 0x0050a660
  &CL_GcsOp_TeleportPlayer,        // 0x1e 0x0050a870
  &CL_GcsOp_SetInputEnable,        // 0x1f 0x0050a830
  &CL_GcsOp_SetRegionTrigger,      // 0x20 0x0050a900
  &CL_GcsOp_SetProgressFlag,       // 0x21 0x0050a850
  &CL_GcsOp_BranchFlag8,           // 0x22 0x0050a330
  &CL_GcsOp_SetDoorTrigger,        // 0x23 0x0050a940
  &CL_GcsOp_SetFog,                // 0x24 0x0050a960
  &gcs_op_ambient_thunk,           // 0x25 0x0050a9f0
  &gcs_op_dirlight_thunk,          // 0x26 0x0050aa30
  &CL_GcsOp_Unk40f120,             // 0x27 0x0050aaf0
  &CL_GcsOp_SetScreenFade,         // 0x28 0x0050ab10
  &CL_GcsOp_WaitFadeTimer,         // 0x29 0x0050aba0
  &CL_GcsOp_BgmControl,            // 0x2a 0x0050ab50
  &CL_GcsOp_BranchBossState,       // 0x2b 0x0050a470
  &CL_GcsOp_SetFloatPair,          // 0x2c 0x0050ac10
  &CL_GcsOp_SetVecSlot,            // 0x2d 0x0050ac30
  &CL_GcsOp_SetCutsceneAnchor,     // 0x2e 0x0050ac70
  &CL_GcsOp_SnapCamera,            // 0x2f 0x0050acf0
  &CL_GcsOp_Nop4,                  // 0x30 0x00509e60
  &CL_GcsOp_SetTimerWord,          // 0x31 0x0050ad90
  &CL_GcsOp_CommitBattleStats,     // 0x32 0x0050adc0
  &CL_GcsOp_WaitHudEvent,          // 0x33 0x0050a6e0
  &CL_GcsOp_SetBannerParam,        // 0x34 0x0050ae30
  &CL_GcsOp_ResetDrawAndHeal,      // 0x35 0x0050ae50
  &CL_GcsOp_SetPlayerEventState,   // 0x36 0x0050aea0
  &CL_GcsOp_WaitFlag6377,          // 0x37 0x0050a750
  &CL_GcsOp_SetMissionByte0b,      // 0x38 0x0050b020
  &CL_GcsOp_SetStagePar0,          // 0x39 0x0050b040
  &CL_GcsOp_SetStagePar1,          // 0x3a 0x0050b070
  &CL_GcsOp_SetStageParW0,         // 0x3b 0x0050b0a0
  &CL_GcsOp_SetStageParW1,         // 0x3c 0x0050b0d0
  &CL_GcsOp_SetFlag6376,           // 0x3d 0x0050aed0
  &CL_GcsOp_PushMsg,               // 0x3e 0x0050af10
  &CL_GcsOp_SetBossDiv,            // 0x3f 0x0050aef0
  &CL_GcsOp_SetStageSlotParam,     // 0x40 0x0050af50
  &CL_GcsOp_SetRankDelta,          // 0x41 0x0050af80
  &CL_GcsOp_BranchChar,            // 0x42 0x0050a3c0
  &CL_GcsOp_BranchLegionMask,      // 0x43 0x0050a400
};

// 0x0050b100 FUN_0050b100 (CL_Gcs_DispatchCmd)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Gcs_DispatchCmd(void* thread_state) {
  uint8_t* pc = cl_ptr32_decode<uint8_t>(rd_u32(thread_state, 8U));
  while (pc != nullptr) { /* 0x50b108: test %eax,%eax; je 0x50b120 */
    pc = kGcsOpTable_0060388c[pc[0]](thread_state, pc);
  }
  return 0U;
}

// 0x0050b170 FUN_0050b170 (CL_Gcs_StartSubScript)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Gcs_StartSubScript(int32_t slot, const uint8_t* ptr) {
  if (!ptr) return; /* 0x50b177: test %eax,%eax; je 0x50b1d6 */
  uint8_t* main_st = menu_slot_u8(0x00ad61c4U);
  if (slot == 0) {
    wr_u32(main_st, 8U, cl_ptr32_encode(ptr));
    wr_u32(main_st, 0x0cU, cl_ptr32_encode(reinterpret_cast<const void*>(&CL_Gcs_DispatchCmd)));
    return;
  }
  uint8_t tmp[0x24] = {};
  wr_u32(tmp, 0U, rd_u32(main_st, 0U));
  wr_u32(tmp, 4U, rd_u32(main_st, 4U));
  wr_u32(tmp, 8U, cl_ptr32_encode(ptr));
  wr_u32(tmp, 0x0cU, cl_ptr32_encode(reinterpret_cast<const void*>(&CL_Gcs_DispatchCmd)));
  if (CL_Gcs_DispatchCmd(tmp) != 0U) {
    for (;;) {
      ClGcsWaitFn fn = reinterpret_cast<ClGcsWaitFn>(cl_ptr32_decode(rd_u32(tmp, 0x0cU)));
      if (fn(tmp) == 0U) break;
    }
  }
}

// 0x0050b1e0 FUN_0050b1e0 (CL_Gcs_StartScript)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Gcs_StartScript(void) {
  uint8_t* main_st = menu_slot_u8(0x00ad61c4U);
  uint8_t* base = cl_ptr32_decode<uint8_t>(rd_u32(main_st, 0U));
  wr_u16(main_st, 0x10U, 0U);
  wr_u32(main_st, 4U, cl_ptr32_encode(base + rd_u32(base, 8U)));
  wr_u32(main_st, 8U, cl_ptr32_encode(base + 0x10U));
  wr_u32(main_st, 0x0cU, cl_ptr32_encode(reinterpret_cast<const void*>(&CL_Gcs_DispatchCmd)));
  menu_ref<uint8_t>(0x00ad63aeU) = mc_u8()[0x11U];
}

// 0x0050b130 FUN_0050b130 (CL_Gcs_Tick)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Gcs_Tick(void) {
  uint8_t* main_st = menu_slot_u8(0x00ad61c4U);
  for (;;) {
    ClGcsWaitFn fn = reinterpret_cast<ClGcsWaitFn>(cl_ptr32_decode(rd_u32(main_st, 0x0cU)));
    if (fn(main_st) == 0U) break;
  }
  if (CL_GLOBAL_VAR(uint32_t, g_GameUpdatePhase, 0x00acad58) == 0U) {
    wr_u16(main_st, 0x10U, static_cast<uint16_t>(rd_u16(main_st, 0x10U) + 1U));
  }
}

// 0x00509de0 FUN_00509de0 (CL_Gcs_LoadAndStart)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Gcs_LoadAndStart(void) {
  uint8_t* gcs = gcs_buf_u8();
  const uint32_t stg_off = rd_u32(gcs, 8U);
  gcs[3] = 0U;
  CL_Gcs_Relocate(gcs + stg_off);
  menu_ref<uint8_t>(0x00ad6136U) = 0U;
  wr_u32(menu_slot_u8(0x00ad61c4U), 0U, cl_ptr32_encode(gcs));
  CL_Gcs_StartScript();
  *reinterpret_cast<uint8_t*>(&CL_GLOBAL_VAR(uint32_t, g_GcsInitPassFlag, 0x00b2292c)) = 1U;
  CL_Gcs_Tick();
  *reinterpret_cast<uint8_t*>(&CL_GLOBAL_VAR(uint32_t, g_GcsInitPassFlag, 0x00b2292c)) = 0U;
}

// helper: unit-test GCS VM debug telemetry accessor
extern "C" void CL_CDECL CL_Gcs_GetDebugInfo(uint32_t* pc_off, uint32_t* wait_id, int32_t* timer_s16) {
  uint8_t* main_st = menu_slot_u8(0x00ad61c4U);
  const uint8_t* base = cl_ptr32_decode<const uint8_t>(rd_u32(main_st, 0U));
  const uint8_t* pc = cl_ptr32_decode<const uint8_t>(rd_u32(main_st, 8U));
  if (pc_off) {
    *pc_off = (pc && base) ? static_cast<uint32_t>(pc - base) : 0U;
  }
  if (wait_id) {
    const uint32_t fn_tok = rd_u32(main_st, 0x0cU);
    *wait_id = (fn_tok == cl_ptr32_encode(reinterpret_cast<const void*>(&CL_Gcs_DispatchCmd))) ? 0U : fn_tok;
  }
  if (timer_s16) {
    *timer_s16 = rd_i16(main_st, 0x12U);
  }
}
