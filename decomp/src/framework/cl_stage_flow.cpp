#include "cl_types.h"
#include "cl_globals.h"
#include "cl_platform.h"
#include "cl_resolve_miss.h"
#include "cl_trace.h"
#ifdef __vita__
#include <psp2/kernel/clib.h>
#endif

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace cl_decomp {

// Port callback resolver: preserve native pointers/host handles. Raw original
// code VAs cannot execute in the port and must go through miss accounting.
static void* resolve_stage_callback(uint32_t value, const char* table, uint32_t ctx) {
#if !defined(CL_WIN32_HOOK)
  if (value >= 0x00401000U && value < 0x00590000U) {
    return CL_ResolveMiss(value, table, ctx);
  }
#else
  (void)table;
  (void)ctx;
#endif
  return cl_ptr32_decode<void>(value);
}

// Stage flow, GameMode sequencer, combat task, CPC asset table, ALG loader,
// and camera/stage-tile rendering pipeline (Milestone M3 Step 1).

// External helpers defined in other decomp translation units
extern "C" void      CL_CDECL CL_Task_Yield(int16_t delay_frames);
extern "C" void      CL_CDECL CL_Task_YieldSwitch(uintptr_t tick_fn, uintptr_t enter_fn, uintptr_t exit_fn);
extern "C" void      CL_CDECL CL_Task_StartSlot(int32_t slot_idx, uintptr_t tick_fn, uintptr_t enter_fn, uintptr_t exit_fn);
extern "C" uint32_t  CL_CDECL CL_Title_PollController(int32_t port);
extern "C" void      CL_CDECL CL_Title_LoadSubSprite(const char* path);
extern "C" void      CL_CDECL CL_Title_ResetBgState(void);
extern "C" void      CL_CDECL CL_GameOver_UnloadSprite(void);
extern "C" void      CL_CDECL CL_Title_DrawSubSprite(void);
extern "C" void      CL_CDECL CL_Fade_StartOut(int32_t fade_mode);
extern "C" void      CL_CDECL CL_Fade_StartIn(int32_t fade_mode);
extern "C" uint32_t  CL_CDECL CL_ScreenFade_RunOutFrame(void);
extern "C" uint32_t  CL_CDECL CL_ScreenFade_RunInFrame(uint8_t step);
extern "C" uint32_t  CL_CDECL CL_ScreenFade_InStep4(void);
extern "C" void      CL_CDECL CL_Font_Load(int32_t font_id);
extern "C" void      CL_CDECL CL_Font_ReleaseAll(void);
extern "C" void      CL_CDECL CL_Msg_FreeAllTextures(void);
extern "C" uintptr_t CL_CDECL CL_2DTex_LoadFile(const char* path, uint32_t flags);
extern "C" void      CL_CDECL CL_2DTex_FreeHandle(uintptr_t tex_handle);
extern "C" void      CL_CDECL CL_D3D_SetStateFlag(uint32_t op, int32_t val);
extern "C" void      CL_CDECL CL_BootTask(void);
extern "C" uint32_t  CL_CDECL CL_Player_LegionTick(void);
extern "C" void      CL_CDECL CL_GameConfig_InitDefaults(void);

extern "C" void      CL_CDECL CL_VfsPool_InitAll(void);
extern "C" void      CL_CDECL CL_VfsPool_FreeList(int32_t list_idx);
extern "C" uint32_t  CL_CDECL CL_VfsGetFileSize(const char* path);
extern "C" int32_t   CL_CDECL CL_VfsReadFile(const char* path, void* dst_buf);
extern "C" void*     CL_CDECL CL_Mem_AllocZeroTracked(uint32_t size, int32_t bucket);
extern "C" int32_t   CL_CDECL CL_Cpc_BuildSkeletonNodes(uint32_t* bone_ptr32_arr, const void* skel_hdr);
extern "C" void      CL_CDECL CL_Skeleton_ResetAll(uint32_t* skel_block);

extern "C" uint32_t  CL_CDECL CL_Stage_LoadAndInitBounds(int32_t stage_idx);
extern "C" void      CL_CDECL CL_Stage_SelectSlot(int32_t slot_idx);
extern "C" uint32_t  CL_CDECL CL_SceneModel_CreateAndAttach(
    void* obj_ptr, void* cpc0, void* cpc1, void* cpc2, void* cpc3,
    int32_t anim_idx, uint16_t slot_tag);
extern "C" uint32_t  CL_CDECL CL_SceneModel_AllocTemplate(void** out_obj, void* cpc_buf);
extern "C" uint32_t  CL_CDECL CL_SceneObj_AllocTyped(void** out_obj, void* arg, uint32_t kind, uint32_t elem_size, uint32_t elem_count);
extern "C" uint32_t  CL_CDECL CL_SceneModel_AddRefLink(void* model_ptr, void* target_ptr, uint32_t kind);
extern "C" uint32_t  CL_CDECL CL_StageTex_CreatePair(void* scene_node, const void* mem_ptr, uint32_t mem_size, int32_t use_bump, uint32_t mip_param);
extern "C" uint32_t  CL_CDECL CL_StageTex_CreateBumpOnly(void* scene_node, const void* mem_ptr, uint32_t mem_size, int32_t use_bump, uint32_t mip_param);
extern "C" void*     CL_CDECL CL_TexCache_FindOrCreateMemMip1(const void* mem_ptr, uint32_t mem_size, uint32_t tag0, uint32_t tag1, uint32_t flags);
extern "C" void      CL_CDECL CL_TempMat_MulToTemp1(const void* mat);
extern "C" void      CL_CDECL CL_TempMat1_Store(void* dst);
extern "C" void      CL_CDECL CL_TempMat_LeftMul(const void* mat);
extern "C" void      CL_CDECL CL_Mat4_TransformPointsFixed(int32_t* out_pts, const float* m, const float* in_pts, int32_t count, int32_t flag);
extern "C" void      CL_CDECL CL_Actor_UpdateDynamicLighting(void* actor_obj);
extern "C" void      CL_CDECL CL_BoneNode_ComputeRenderMatFast(void* bn_sub, uintptr_t parent_or_flag, const void* rig);
extern "C" void      CL_CDECL CL_BoneTree_UpdateRenderFast(void* root_bn, const void* parent_sub, const void* rig);
extern "C" void      CL_CDECL CL_ShadowQueue_PushActor(void* actor_obj);
extern "C" void      CL_CDECL CL_StageDoor_TickAnimated(void* actor_obj);
extern "C" void      CL_CDECL CL_Vec4_AddProxy(float* out, const float* a, const float* b);
extern "C" void      CL_CDECL CL_Vec4_SubProxy(float* out, const float* a, const float* b);
extern "C" void      CL_CDECL CL_StageTex_ReleasePair(void* scene_node);
extern "C" uint32_t  CL_CDECL CL_SceneModel_LoadTextures(void* tmpl_obj);
extern "C" void      CL_CDECL CL_Scene_RenderModel(void* scene_model);
extern "C" void      CL_CDECL CL_Scene_ClearRenderFlags(void* scene_model);
extern "C" void      CL_CDECL CL_Scene_SetAmbient(const float* rgb3);
extern "C" void      CL_CDECL CL_LightRig_InitFromTemplate(uint8_t* rig, const float* tmpl);
extern "C" void      CL_CDECL CL_LightRig_UpdateDir(uint8_t* rig, int32_t light_idx);
extern "C" void      CL_CDECL CL_LightRig_SyncSceneLights(uint8_t* rig);
extern "C" void      CL_CDECL CL_List_Remove(uint32_t* head32, void* node);
extern "C" void      CL_CDECL CL_List_Append(uint32_t* head32, void* node);
extern "C" float     CL_CDECL CL_ClampFloatRange(float lo, float hi, float val);
extern "C" void      CL_CDECL CL_NoOp_00405ba0(void);
extern "C" void      CL_CDECL CL_FxBlur_EnqueueParams(int16_t a, int16_t b, int16_t c);

extern "C" void      CL_CDECL CL_Mat4_Identity(float* out);
extern "C" void      CL_CDECL CL_Mat4_Copy(void* dst, const void* src);
extern "C" void      CL_CDECL CL_Mat4_MulRev(float* out, const float* a, const float* b);
extern "C" void      CL_CDECL CL_Mat4_InvRigid(float* out, const float* m);
extern "C" void      CL_CDECL CL_Vec3_Copy(uint32_t* dst, const uint32_t* src);
extern "C" void      CL_CDECL CL_Vec3_ScaleRaw(float* out, const float* v, float scale);
extern "C" void      CL_CDECL CL_Vec3_TransformVec4W(float* out, const float* m, const float* v4);
extern "C" void      CL_CDECL CL_Vec4_Copy(void* dst, const void* src);
extern "C" void      CL_CDECL CL_Vec4_Add(float* out, const float* a, const float* b);
extern "C" void      CL_CDECL CL_Vec4_Sub(float* out, const float* a, const float* b);
extern "C" void      CL_CDECL CL_Vec4_Scale(float* out, const float* v, float s);
extern "C" void      CL_CDECL CL_Vec3_TransformCoordMatFirst(float* out, const float* m, const float* v);
extern "C" void      CL_CDECL CL_Mat4_MulRotX(float* out, const float* in, float angle);
extern "C" void      CL_CDECL CL_Mat4_MulRotY(float* out, const float* in, float angle);
extern "C" void      CL_CDECL CL_Mat4_MulRotZ(float* out, const float* in, float angle);
extern "C" float*    CL_CDECL CL_Vec3_Normalize(float* out, const float* in);
extern "C" void      CL_CDECL CL_TempMat_Identity(void);
extern "C" void      CL_CDECL CL_TempMat_Store(void* dst);
extern "C" void      CL_CDECL CL_TempMat_AddTranslation(const float* pos3);
extern "C" void      CL_CDECL CL_TempMat_SetEulerZXY(const float* euler_xyz);
extern "C" void      CL_CDECL CL_BoneNode_ResetChannel(void* ch);
extern "C" void      CL_CDECL CL_BoneNode_InitZero3(void* v3);
extern "C" void      CL_CDECL CL_BoneNode_InitRestTRS(void* trs);
extern "C" void      CL_CDECL CL_Pad_StateMachine(void* pad_ptr);
extern "C" uint16_t  CL_CDECL CL_Rand16(void);

extern "C" uint32_t* CL_CDECL CL_GetDrawQueue1(int32_t buf_idx, int32_t flag);
extern "C" uint32_t* CL_CDECL CL_GetDrawQueue2(int32_t buf_idx, int32_t flag);
extern "C" uint32_t  CL_CDECL CL_ResetDrawQueuesBack(void);
extern "C" void      CL_CDECL CL_GameMode_Tick(void);
extern "C" void      CL_CDECL CL_GameMode_DummyIdle(void);
extern "C" void      CL_CDECL CL_GameMode_Exit(void);
extern "C" void      CL_CDECL CL_Stage_ClearRenderLists(int32_t flags);

extern "C" void      CL_CDECL CL_Sound_PlaySe(int32_t se_id, int32_t p1, int32_t p2, int32_t p3);
extern "C" int32_t   CL_CDECL CL_Bgm_FadeOut(int32_t fade_frames);
extern "C" uint32_t  CL_CDECL CL_Sound_ResetStreams(void);

extern "C" void      CL_CDECL CL_GameMode_ResetAndBackup(void);
extern "C" void      CL_CDECL CL_GameMode_Advance(void);
extern "C" void      CL_CDECL CL_StageFlow_EnterCombat(uint8_t stage_id);
extern "C" void      CL_CDECL CL_Combat_Tick(void);
extern "C" void      CL_CDECL CL_Combat_Enter(void);
extern "C" void      CL_CDECL CL_Combat_Exit(void);
extern "C" void      CL_CDECL CL_Stage_DrawSkybox(void);
extern "C" void      CL_CDECL CL_Stage_BuildRenderQueue(void);
extern "C" void      CL_CDECL CL_Stage_BuildTileTransform(void* node_ptr, void* rig_ptr);
extern "C" uint32_t  CL_CDECL CL_Stage_DrawTileObj(uintptr_t tile_addr);
extern "C" void      CL_CDECL CL_Camera_FadeInit(void* cam_ptr);
extern "C" void      CL_CDECL CL_Camera_SetupProjection(void* cam_ptr, float fov_scale);
extern "C" void      CL_CDECL CL_Camera_ApplyAndBuildView(void* cam_ptr);
extern "C" void      CL_CDECL CL_Scene_UpdateProjMat(const float* proj_m);
extern "C" void      CL_CDECL CL_Scene_SyncD3DTransforms(void);
extern "C" void      CL_CDECL CL_Camera_BuildWorldFromEyeAt(void* cam_sub);
extern "C" uint32_t  CL_CDECL CL_Cpc_SetMotionAndEval(void* actor_obj, uint32_t motion_id);
extern "C" void      CL_CDECL CL_Cpc_AdvanceMotionBlend(void* actor_obj);
extern "C" void      CL_CDECL CL_Actor_UpdateBoneMatrices(void* actor_obj);
extern "C" void      CL_CDECL CL_BoneNode_ComputeWorldMat(void* bn_p10, const void* parent_p10);
extern "C" void      CL_CDECL CL_BoneTree_UpdateWorld(void* root_bone_node, const void* parent_p10);
extern "C" void      CL_CDECL CL_Cloth_Init(void* actor_obj);
extern "C" void      CL_CDECL CL_Cloth_Step(void* actor_obj);
extern "C" uint32_t  CL_CDECL CL_Cloth_RenderWrap(void* actor_tex_obj);
extern "C" void*     CL_CDECL CL_TexObj_GetD3DTex(void* tex_entry);
extern "C" void      CL_CDECL CL_Actors_SyncPrevPos(void);
extern "C" void      CL_CDECL CL_Actors_SyncDesc6C(void);
extern "C" void      CL_CDECL CL_Actors_TickAll(void);
extern "C" void      CL_CDECL CL_Actors_AdvanceMotionAll(void);
extern "C" void      CL_CDECL CL_Deferred_FlushCallbacks(void);
extern "C" void      CL_CDECL CL_Physics_StepAllActors(void);
extern "C" void      CL_CDECL CL_Player_SyncTargetHud(void);
extern "C" void      CL_CDECL CL_Player_Setup(void* actor_obj, uint8_t d7, int32_t char_id);
extern "C" void      CL_CDECL CL_Player_SpawnAt(void* actor_obj, const float* pos4, const float* rot4);
extern "C" void      CL_CDECL CL_Enemy_ResetList(void);
extern "C" void      CL_CDECL CL_ActorList_Reset(void);
extern "C" void      CL_CDECL CL_StageSubList_Reset(void);
extern "C" void      CL_CDECL CL_StageObj_ResetList(void);
extern "C" void      CL_CDECL CL_Enemy_CheckCleanup(void);
extern "C" void      CL_CDECL CL_Enemy_TickAll(void);
extern "C" void      CL_CDECL CL_StageObj_TickAll(void);
extern "C" uint32_t  CL_CDECL CL_StageItems_LoadBinfAndTbl(void);
extern "C" void      CL_CDECL CL_StageItems_TickAll(void);
extern "C" void      CL_CDECL CL_WaveSpawner_ResetGlobalState(void);
extern "C" void      CL_CDECL CL_WaveSpawner_InitPool(void);
extern "C" void      CL_CDECL CL_WaveSpawner_TickAll(void);
extern "C" void      CL_CDECL CL_StageCutscene_Tick(void);
extern "C" void      CL_CDECL CL_Gcs_LoadAndStart(void);
extern "C" void      CL_CDECL CL_Gcs_Tick(void);
extern "C" void      CL_CDECL CL_Gcs_TickRegionTriggers(void);

namespace {

// helper: portable global work-buffer slot accessor
inline uint8_t* menu_slot_base(uint32_t addr) {
  return reinterpret_cast<uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_MenuSlotData, 0x00ad2a38)) +
         (addr - 0x00ad2a38U);
}

// helper: typed global work-buffer reference accessor
template <typename T>
inline T& menu_slot_ref(uint32_t addr) {
  return *reinterpret_cast<T*>(menu_slot_base(addr));
}

// helper: current stage slot buffer pointer accessor
inline uint8_t* cur_stage_ptr(void) {
  uintptr_t& p = CL_GLOBAL_VAR(uintptr_t, g_StageSlotPtr, 0x00ad0404);
  if (p == 0U) {
    CL_Stage_SelectSlot(0);
  }
  return reinterpret_cast<uint8_t*>(p);
}

// helper: camera controller work pointer accessor
inline uint8_t* cam_ctrl_ptr(void) {
  uint32_t h = CL_GLOBAL_VAR(uint32_t, g_CameraCtrlPtr, 0x005d63a8);
  if (h == 0U) {
    void* buf = CL_GLOBAL_PTR(uint32_t, g_CameraWorkBuf, 0x00a5e7f8);
    h = cl_ptr32_encode(buf);
    CL_GLOBAL_VAR(uint32_t, g_CameraCtrlPtr, 0x005d63a8) = h;
    return reinterpret_cast<uint8_t*>(buf);
  }
  return cl_ptr32_decode<uint8_t>(h);
}

// helper: active camera pointer accessor
inline uint8_t* active_cam_ptr(void) {
  uint32_t h = CL_GLOBAL_VAR(uint32_t, g_ActiveCameraPtr, 0x00ad6408);
  if (h == 0U) {
    return nullptr;
  }
  return cl_ptr32_decode<uint8_t>(h);
}

// helper: read relocated 32-bit pointer or cl_ptr32 handle
inline uint8_t* cpc_reloc_read(const uint8_t* field) {
  uint32_t v = 0;
  memcpy(&v, field, 4);
  if (v == 0U) return nullptr;
#if INTPTR_MAX == INT32_MAX
  return reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(v));
#else
  return cl_ptr32_decode<uint8_t>(v);
#endif
}

// helper: write portable cl_ptr32 handle
inline void cpc_reloc_write(uint8_t* field, const void* ptr) {
  const uint32_t v = cl_ptr32_encode(ptr);
  memcpy(field, &v, 4);
}

// helper: read relocated CPC chunk pointer or offset
inline uint8_t* cpc_chunk_read(uint8_t* base, const uint8_t* slot) {
#if INTPTR_MAX == INT32_MAX
  (void)base;
  uint32_t v = 0U;
  memcpy(&v, slot, 4);
  return reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(v));
#else
  uint32_t off = 0U;
  memcpy(&off, slot, 4);
  if (off == 0U) return nullptr;
  if ((off & 0x80000000U) != 0U) {
    return cl_ptr32_decode<uint8_t>(off);
  }
  return base ? (base + off) : nullptr;
#endif
}

struct CpcTableSeed {
  const char* path;
  uint16_t f8;
  uint16_t f10;
};

static const CpcTableSeed kCpcPathsP000[128] = {
  { "MODEL\\CPC\\P000.CPC", 0U, 1U },
  { "MODEL\\CPC\\P001.CPC", 0U, 1U },
  { "MODEL\\CPC\\P000.CPC", 0U, 0U },
  { "MODEL\\CPC\\P000.CPC", 0U, 0U },
  { "MODEL\\CPC\\P000.CPC", 0U, 0U },
  { "MODEL\\CPC\\P000.CPC", 0U, 0U },
  { "MODEL\\CPC\\P000.CPC", 0U, 0U },
  { "MODEL\\CPC\\B015.CPC", 0U, 1U },
  { "MODEL\\CPC\\B016.CPC", 0U, 1U },
  { "MODEL\\CPC\\B017.CPC", 0U, 1U },
  { "MODEL\\CPC\\B018.CPC", 0U, 1U },
  { "MODEL\\CPC\\B019.CPC", 0U, 1U },
  { "MODEL\\CPC\\B020.CPC", 0U, 1U },
  { "MODEL\\CPC\\B021.CPC", 0U, 1U },
  { "MODEL\\CPC\\B022.CPC", 0U, 1U },
  { "MODEL\\CPC\\B023.CPC", 0U, 1U },
  { "MODEL\\CPC\\B000.CPC", 0U, 1U },
  { "MODEL\\CPC\\B001.CPC", 0U, 1U },
  { "MODEL\\CPC\\B002.CPC", 0U, 1U },
  { "MODEL\\CPC\\B003.CPC", 0U, 1U },
  { "MODEL\\CPC\\B004.CPC", 0U, 1U },
  { "MODEL\\CPC\\B005.CPC", 0U, 1U },
  { "MODEL\\CPC\\B006.CPC", 0U, 1U },
  { "MODEL\\CPC\\B007.CPC", 0U, 1U },
  { "MODEL\\CPC\\B008.CPC", 0U, 1U },
  { "MODEL\\CPC\\B009.CPC", 0U, 1U },
  { "MODEL\\CPC\\B010.CPC", 0U, 1U },
  { "MODEL\\CPC\\B011.CPC", 0U, 1U },
  { "MODEL\\CPC\\B012.CPC", 0U, 1U },
  { "MODEL\\CPC\\B013.CPC", 0U, 1U },
  { "MODEL\\CPC\\B014.CPC", 0U, 1U },
  { "MODEL\\CPC\\P000.CPC", 0U, 0U },
  { "MODEL\\CPC\\Y000.CPC", 0U, 1U },
  { "MODEL\\CPC\\Y001.CPC", 0U, 1U },
  { "MODEL\\CPC\\Y002.CPC", 0U, 1U },
  { "MODEL\\CPC\\Y003.CPC", 0U, 0U },
  { "MODEL\\CPC\\Y004.CPC", 0U, 1U },
  { "MODEL\\CPC\\Y005.CPC", 0U, 1U },
  { "MODEL\\CPC\\Y006.CPC", 0U, 1U },
  { "MODEL\\CPC\\Y007.CPC", 0U, 1U },
  { "MODEL\\CPC\\Y008.CPC", 0U, 1U },
  { "MODEL\\CPC\\Y009.CPC", 0U, 1U },
  { "MODEL\\CPC\\Y010.CPC", 0U, 1U },
  { "MODEL\\CPC\\Y000.CPC", 0U, 0U },
  { "MODEL\\CPC\\Y000.CPC", 0U, 0U },
  { "MODEL\\CPC\\Y000.CPC", 0U, 0U },
  { "MODEL\\CPC\\Y000.CPC", 0U, 0U },
  { "MODEL\\CPC\\Y000.CPC", 0U, 0U },
  { "MODEL\\CPC\\E000.CPC", 1U, 1U },
  { "MODEL\\CPC\\E004.CPC", 1U, 1U },
  { "MODEL\\CPC\\E005.CPC", 1U, 1U },
  { "MODEL\\CPC\\E006.CPC", 1U, 1U },
  { "MODEL\\CPC\\E007.CPC", 1U, 1U },
  { "MODEL\\CPC\\E011.CPC", 1U, 1U },
  { "MODEL\\CPC\\E008.CPC", 0U, 1U },
  { "MODEL\\CPC\\E009.CPC", 1U, 1U },
  { "MODEL\\CPC\\E010.CPC", 1U, 1U },
  { "MODEL\\CPC\\E012.CPC", 1U, 1U },
  { "MODEL\\CPC\\E013.CPC", 1U, 1U },
  { "MODEL\\CPC\\E014.CPC", 1U, 1U },
  { "MODEL\\CPC\\E015.CPC", 1U, 1U },
  { "MODEL\\CPC\\E016.CPC", 1U, 1U },
  { "MODEL\\CPC\\E017.CPC", 1U, 1U },
  { "MODEL\\CPC\\E018.CPC", 1U, 1U },
  { "MODEL\\CPC\\E019.CPC", 1U, 1U },
  { "MODEL\\CPC\\E020.CPC", 1U, 1U },
  { "MODEL\\CPC\\E021.CPC", 1U, 1U },
  { "MODEL\\CPC\\E022.CPC", 1U, 1U },
  { "MODEL\\CPC\\E023.CPC", 1U, 1U },
  { "MODEL\\CPC\\E024.CPC", 1U, 1U },
  { "MODEL\\CPC\\E025.CPC", 1U, 1U },
  { "MODEL\\CPC\\E026.CPC", 1U, 1U },
  { "MODEL\\CPC\\E027.CPC", 1U, 1U },
  { "MODEL\\CPC\\E028.CPC", 1U, 1U },
  { "MODEL\\CPC\\E029.CPC", 1U, 1U },
  { "MODEL\\CPC\\E030.CPC", 1U, 1U },
  { "MODEL\\CPC\\E031.CPC", 1U, 1U },
  { "MODEL\\CPC\\E032.CPC", 1U, 1U },
  { "MODEL\\CPC\\E033.CPC", 1U, 1U },
  { "MODEL\\CPC\\E034.CPC", 1U, 1U },
  { "MODEL\\CPC\\E035.CPC", 1U, 1U },
  { "MODEL\\CPC\\E036.CPC", 1U, 1U },
  { "MODEL\\CPC\\E037.CPC", 1U, 1U },
  { "MODEL\\CPC\\E038.CPC", 1U, 1U },
  { "MODEL\\CPC\\E039.CPC", 1U, 0U },
  { "MODEL\\CPC\\E040.CPC", 1U, 1U },
  { "MODEL\\CPC\\E041.CPC", 1U, 0U },
  { "MODEL\\CPC\\E042.CPC", 1U, 1U },
  { "MODEL\\CPC\\E043.CPC", 1U, 0U },
  { "MODEL\\CPC\\E044.CPC", 1U, 1U },
  { "MODEL\\CPC\\E045.CPC", 1U, 1U },
  { "MODEL\\CPC\\E046.CPC", 1U, 1U },
  { "MODEL\\CPC\\E047.CPC", 1U, 1U },
  { "MODEL\\CPC\\E048.CPC", 1U, 1U },
  { "MODEL\\CPC\\E049.CPC", 1U, 1U },
  { "MODEL\\CPC\\E050.CPC", 1U, 1U },
  { "MODEL\\CPC\\CT000.CPC", 1U, 1U },
  { "MODEL\\CPC\\CT001.CPC", 1U, 1U },
  { "MODEL\\CPC\\CT002.CPC", 1U, 1U },
  { "MODEL\\CPC\\CT003.CPC", 1U, 1U },
  { "MODEL\\CPC\\CT004.CPC", 1U, 1U },
  { "MODEL\\CPC\\CT005.CPC", 1U, 1U },
  { "MODEL\\CPC\\CT006.CPC", 1U, 1U },
  { "MODEL\\CPC\\CT007.CPC", 1U, 1U },
  { "MODEL\\CPC\\E059.CPC", 1U, 0U },
  { "MODEL\\CPC\\E060.CPC", 1U, 0U },
  { "MODEL\\CPC\\E061.CPC", 1U, 0U },
  { "MODEL\\CPC\\E062.CPC", 1U, 0U },
  { "MODEL\\CPC\\E063.CPC", 1U, 1U },
  { "MODEL\\CPC\\E064.CPC", 1U, 1U },
  { "MODEL\\CPC\\E065.CPC", 1U, 1U },
  { "MODEL\\CPC\\E066.CPC", 1U, 1U },
  { "MODEL\\CPC\\E067.CPC", 1U, 0U },
  { "MODEL\\CPC\\E068.CPC", 1U, 0U },
  { "MODEL\\CPC\\E001.CPC", 1U, 1U },
  { "MODEL\\CPC\\E069.CPC", 1U, 1U },
  { "MODEL\\CPC\\E070.CPC", 1U, 1U },
  { "MODEL\\CPC\\E071.CPC", 1U, 0U },
  { "MODEL\\CPC\\E002.CPC", 1U, 1U },
  { "MODEL\\CPC\\E072.CPC", 1U, 1U },
  { "MODEL\\CPC\\E073.CPC", 1U, 1U },
  { "MODEL\\CPC\\E074.CPC", 1U, 0U },
  { "MODEL\\CPC\\E075.CPC", 1U, 1U },
  { "MODEL\\CPC\\E076.CPC", 1U, 1U },
  { "MODEL\\CPC\\E000.CPC", 1U, 0U },
  { "MODEL\\CPC\\E000.CPC", 1U, 0U },
  { "MODEL\\CPC\\E000.CPC", 1U, 0U },
  { "MODEL\\CPC\\E000.CPC", 1U, 1U },
};

static const CpcTableSeed kCpcPathsObj[28] = {
  { "MODEL\\CPC\\OBJ\\DC_2BLOCK.CPC", 1U, 0U },
  { "MODEL\\CPC\\OBJ\\D01_02.CPC", 1U, 1U },
  { "MODEL\\CPC\\OBJ\\D01_03.CPC", 1U, 1U },
  { "MODEL\\CPC\\OBJ\\DC_2BLOCK.CPC", 1U, 1U },
  { "MODEL\\CPC\\OBJ\\DC_4BLOCK.CPC", 1U, 1U },
  { "MODEL\\CPC\\OBJ\\DC_6BLOCK.CPC", 1U, 1U },
  { "MODEL\\CPC\\OBJ\\DC_8BLOCK.CPC", 1U, 1U },
  { "MODEL\\CPC\\OBJ\\D02_01.CPC", 1U, 1U },
  { "MODEL\\CPC\\OBJ\\D04_01.CPC", 1U, 1U },
  { "MODEL\\CPC\\OBJ\\D05_01.CPC", 1U, 1U },
  { "MODEL\\CPC\\OBJ\\D06_01.CPC", 1U, 1U },
  { "MODEL\\CPC\\OBJ\\D06_02.CPC", 1U, 1U },
  { "MODEL\\CPC\\OBJ\\D06_03.CPC", 1U, 1U },
  { "MODEL\\CPC\\OBJ\\D01_01.CPC", 1U, 1U },
  { "MODEL\\CPC\\OBJ\\D01_04.CPC", 1U, 1U },
  { "MODEL\\CPC\\OBJ\\D07_01.CPC", 1U, 1U },
  { "MODEL\\CPC\\OBJ\\D34_01.CPC", 1U, 1U },
  { "MODEL\\CPC\\OBJ\\D34_02.CPC", 1U, 1U },
  { "MODEL\\CPC\\OBJ\\D34_03.CPC", 1U, 1U },
  { "MODEL\\CPC\\OBJ\\D35_01.CPC", 1U, 1U },
  { "MODEL\\CPC\\OBJ\\D36_01.CPC", 1U, 1U },
  { "MODEL\\CPC\\OBJ\\D18_01.CPC", 1U, 1U },
  { "MODEL\\CPC\\OBJ\\D18_02.CPC", 1U, 1U },
  { "MODEL\\CPC\\OBJ\\D18_03.CPC", 1U, 1U },
  { "MODEL\\CPC\\OBJ\\D18_04.CPC", 1U, 1U },
  { "MODEL\\CPC\\OBJ\\D16_01.CPC", 1U, 1U },
  { "MODEL\\CPC\\OBJ\\D19_01.CPC", 1U, 1U },
  { "MODEL\\CPC\\OBJ\\D20_01.CPC", 1U, 1U },
};

static const CpcTableSeed kCpcPathsCam[56] = {
  { "MODEL\\CPC\\CAM\\C001.CPC", 1U, 1U },
  { "MODEL\\CPC\\CAM\\C001.CPC", 1U, 1U },
  { "MODEL\\CPC\\CAM\\C002.CPC", 1U, 1U },
  { "MODEL\\CPC\\CAM\\C003.CPC", 1U, 1U },
  { "MODEL\\CPC\\CAM\\C004.CPC", 1U, 1U },
  { "MODEL\\CPC\\CAM\\C005.CPC", 1U, 1U },
  { "MODEL\\CPC\\CAM\\C006.CPC", 1U, 1U },
  { "MODEL\\CPC\\CAM\\C007.CPC", 1U, 1U },
  { "MODEL\\CPC\\CAM\\C008.CPC", 1U, 1U },
  { "MODEL\\CPC\\CAM\\C009.CPC", 1U, 1U },
  { "MODEL\\CPC\\CAM\\C010.CPC", 1U, 1U },
  { "MODEL\\CPC\\CAM\\C011.CPC", 1U, 1U },
  { "MODEL\\CPC\\CAM\\C012.CPC", 1U, 1U },
  { "MODEL\\CPC\\CAM\\C013.CPC", 1U, 1U },
  { "MODEL\\CPC\\CAM\\C014.CPC", 1U, 1U },
  { "MODEL\\CPC\\CAM\\C015.CPC", 1U, 1U },
  { "MODEL\\CPC\\CAM\\C016.CPC", 1U, 1U },
  { "MODEL\\CPC\\CAM\\C017.CPC", 1U, 1U },
  { "MODEL\\CPC\\CAM\\C018.CPC", 1U, 1U },
  { "MODEL\\CPC\\CAM\\C019.CPC", 1U, 1U },
  { "MODEL\\CPC\\CAM\\C020.CPC", 1U, 1U },
  { "MODEL\\CPC\\CAM\\C021.CPC", 1U, 1U },
  { "MODEL\\CPC\\CAM\\C022.CPC", 1U, 1U },
  { "MODEL\\CPC\\CAM\\C023.CPC", 1U, 1U },
  { "MODEL\\CPC\\CAM\\C024.CPC", 1U, 1U },
  { "MODEL\\CPC\\CAM\\C025.CPC", 1U, 1U },
  { "MODEL\\CPC\\CAM\\C026.CPC", 1U, 1U },
  { "MODEL\\CPC\\CAM\\C027.CPC", 1U, 1U },
  { "MODEL\\CPC\\CAM\\C028.CPC", 1U, 1U },
  { "MODEL\\CPC\\CAM\\C029.CPC", 1U, 1U },
  { "MODEL\\CPC\\CAM\\C030.CPC", 1U, 1U },
  { "MODEL\\CPC\\CAM\\C031.CPC", 1U, 1U },
  { "MODEL\\CPC\\CAM\\C032.CPC", 1U, 1U },
  { "MODEL\\CPC\\CAM\\C033.CPC", 1U, 1U },
  { "MODEL\\CPC\\CAM\\C034.CPC", 1U, 1U },
  { "MODEL\\CPC\\CAM\\C035.CPC", 1U, 1U },
  { "MODEL\\CPC\\CAM\\C036.CPC", 1U, 1U },
  { "MODEL\\CPC\\CAM\\C037.CPC", 1U, 1U },
  { "MODEL\\CPC\\CAM\\C038.CPC", 1U, 1U },
  { "MODEL\\CPC\\CAM\\C039.CPC", 1U, 1U },
  { "MODEL\\CPC\\CAM\\C040.CPC", 1U, 1U },
  { "MODEL\\CPC\\CAM\\C041.CPC", 1U, 1U },
  { "MODEL\\CPC\\CAM\\C042.CPC", 1U, 1U },
  { "MODEL\\CPC\\CAM\\C001.CPC", 1U, 1U },
  { "MODEL\\CPC\\CAM\\C001.CPC", 1U, 1U },
  { "MODEL\\CPC\\CAM\\C001.CPC", 1U, 1U },
  { "MODEL\\CPC\\CAM\\C001.CPC", 1U, 1U },
  { "MODEL\\CPC\\CAM\\C001.CPC", 1U, 1U },
  { "MODEL\\CPC\\CAM\\C001.CPC", 1U, 1U },
  { "MODEL\\CPC\\CAM\\C001.CPC", 1U, 1U },
  { "MODEL\\CPC\\CAM\\C001.CPC", 1U, 1U },
  { "MODEL\\CPC\\CAM\\C001.CPC", 1U, 1U },
  { "MODEL\\CPC\\CAM\\C001.CPC", 1U, 1U },
  { "MODEL\\CPC\\CAM\\C001.CPC", 1U, 1U },
  { "MODEL\\CPC\\CAM\\C001.CPC", 1U, 1U },
  { nullptr, 0U, 0U },
};

static uint8_t s_cpc_p000_slots[128U * 0x290U];
static uint8_t s_cpc_obj_slots[28U * 0x290U];
static uint8_t s_cpc_cam_slots[56U * 0x290U];
static bool s_cpc_tables_seeded = false;

// helper: seed portable host CPC path descriptor slot arrays once
static void ensure_cpc_tables_seeded(void) {
  if (s_cpc_tables_seeded) return;
  s_cpc_tables_seeded = true;
  auto seed_tbl = [](uint8_t* dst, const CpcTableSeed* src, uint32_t count) {
    memset(dst, 0, static_cast<size_t>(count) * 0x290U);
    for (uint32_t i = 0U; i < count; ++i) {
      uint8_t* slot = dst + static_cast<size_t>(i) * 0x290U;
      if (src[i].path) {
        cpc_reloc_write(slot + 0x00, src[i].path);
      }
      memcpy(slot + 0x08, &src[i].f8, 2U);
      memcpy(slot + 0x0a, &src[i].f10, 2U);
    }
  };
  seed_tbl(s_cpc_p000_slots, kCpcPathsP000, 128U);
  seed_tbl(s_cpc_obj_slots, kCpcPathsObj, 28U);
  seed_tbl(s_cpc_cam_slots, kCpcPathsCam, 56U);
}

static const char* kStageCardPaths[20] = {
  nullptr,
  nullptr,
  nullptr,
  "TIM\\STAGE\\ST_T01.tm2",
  "TIM\\STAGE\\ST_T02.tm2",
  "TIM\\STAGE\\ST_T03.tm2",
  "TIM\\STAGE\\ST_T04.tm2",
  "TIM\\STAGE\\ST_T05.tm2",
  "TIM\\STAGE\\ST_T06.tm2",
  "TIM\\STAGE\\ST_T07.tm2",
  "TIM\\STAGE\\ST_T08.tm2",
  "TIM\\STAGE\\ST_T09.tm2",
  "TIM\\STAGE\\ST_T10.tm2",
  "TIM\\STAGE\\ST_T11.tm2",
  "TIM\\STAGE\\ST_T12.tm2",
  "TIM\\STAGE\\ST_T13.tm2",
  "TIM\\STAGE\\ST_T14.tm2",
  "TIM\\INTER\\OLD\\PLOT_02.TM2",
  "TIM\\INTER\\OLD\\PLOT_03.TM2",
  "TIM\\INTER\\OLD\\PLOT_04.TM2",
};

static const char* kStageEnvPaths[40] = {
  "TIM\\ENV\\ENV_ST00.TM2", "TIM\\ENV\\ENV_ST01.TM2",
  "TIM\\ENV\\ENV_ST02.TM2", "TIM\\ENV\\ENV_ST03.TM2",
  "TIM\\ENV\\ENV_ST04.TM2", "TIM\\ENV\\ENV_ST05.TM2",
  "TIM\\ENV\\ENV_ST06.TM2", "TIM\\ENV\\ENV_ST07.TM2",
  "TIM\\ENV\\ENV_ST08.TM2", "TIM\\ENV\\ENV_ST09.TM2",
  "TIM\\ENV\\ENV_ST10.TM2", "TIM\\ENV\\ENV_ST11.TM2",
  "TIM\\ENV\\ENV_ST12.TM2", "TIM\\ENV\\ENV_ST13.TM2",
  "TIM\\ENV\\ENV_ST14.TM2", "TIM\\ENV\\ENV_ST15.TM2",
  "TIM\\ENV\\ENV_ST16.TM2", "TIM\\ENV\\ENV_ST17.TM2",
  "TIM\\ENV\\ENV_ST18.TM2", "TIM\\ENV\\ENV_ST19.TM2",
  "TIM\\ENV\\ENV_ST20.TM2", "TIM\\ENV\\ENV_ST21.TM2",
  "TIM\\ENV\\ENV_ST22.TM2", "TIM\\ENV\\ENV_ST23.TM2",
  "TIM\\ENV\\ENV_ST24.TM2", "TIM\\ENV\\ENV_ST25.TM2",
  "TIM\\ENV\\ENV_ST26.TM2", "TIM\\ENV\\ENV_ST27.TM2",
  "TIM\\ENV\\ENV_ST28.TM2", "TIM\\ENV\\ENV_ST29.TM2",
  "TIM\\ENV\\ENV_ST30.TM2", "TIM\\ENV\\ENV_ST31.TM2",
  "TIM\\ENV\\ENV_ST32.TM2", "TIM\\ENV\\ENV_ST33.TM2",
  "TIM\\ENV\\ENV_ST34.TM2", "TIM\\ENV\\ENV_ST35.TM2",
  "TIM\\ENV\\ENV_ST36.TM2", "TIM\\ENV\\ENV_ST37.TM2",
  "TIM\\ENV\\ENV_ST38.TM2", "TIM\\ENV\\ENV_ST39.TM2",
};

// 0x004e8950 FUN_004e8950 (CL_Stage_TileSortCmp)
// @verified: emu_ab
// @vita: yes
static int CL_CDECL stage_tile_sort_cmp(const void* a, const void* b) {
  const uint32_t ha = *reinterpret_cast<const uint32_t*>(a);
  const uint32_t hb = *reinterpret_cast<const uint32_t*>(b);
  const uint8_t* na = cl_ptr32_decode<uint8_t>(ha);
  const uint8_t* nb = cl_ptr32_decode<uint8_t>(hb);
  int32_t ka = 0, kb = 0;
  if (na) memcpy(&ka, na + 0x1bc, 4);
  if (nb) memcpy(&kb, nb + 0x1bc, 4);
  if (CL_GLOBAL_VAR(int32_t, g_StageSortReverseFlag, 0x00a637d0) != 0) {
    if (ka < kb) return 1;
    if (ka > kb) return -1;
    return 0;
  }
  if (ka < kb) return -1;
  if (ka > kb) return 1;
  return 0;
}

} // namespace

// ============================================================================
// Small math / GS / fog / temp-matrix helpers (0x0048xxxx, 0x004exxxx, 0x004fxxxx)
// ============================================================================

// 0x00483920 FUN_00483920 (CL_Gs_SetBlendParam)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Gs_SetBlendParam(uint32_t param) {
  CL_GLOBAL_VAR(uint32_t, g_GsBlendParam, 0x00693ce0) = param;
}

// 0x00483930 FUN_00483930 (CL_Gs_InvalidateRegCache)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Gs_InvalidateRegCache(void) {
  uint32_t* cache = CL_GLOBAL_PTR(uint32_t, g_GsRegCache, 0x00693d18);
  for (int i = 0; i < 8; ++i) {
    cache[i] = 0xffffffffU;
  }
}

// 0x00483950 FUN_00483950 (CL_Gs_CacheReg)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Gs_CacheReg(uint32_t val, int32_t idx) {
  if (idx < 0 || idx >= 8) return;
  uint32_t* cache = CL_GLOBAL_PTR(uint32_t, g_GsRegCache, 0x00693d18);
  if (cache[idx] != val) {
    cache[idx] = val;
  }
}

// 0x00484880 FUN_00484880 (CL_NowLoading_DrawQuad)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_NowLoading_DrawQuad(void) {
  extern void CL_CDECL CL_D3D_Setup2DUIStates(void);
  extern void CL_CDECL CL_2DTex_Bind(uintptr_t handle);
  extern uint32_t CL_CDECL CL_2D_EmitVerticesScaled(
      int32_t prim_type, int32_t fvf_mode, const void* verts, int32_t vert_count, uint8_t half_px_bias);
  const uintptr_t h = CL_GLOBAL_VAR(uintptr_t, g_NowLoadingTexHandle_00694d8c, 0x00694d8c);
  if (h != 0U) {
    CL_D3D_Setup2DUIStates();
    CL_2DTex_Bind(h);
    const float quad[18] = {
      0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f,
      512.0f, 448.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f, 512.0f, 448.0f
    };
    CL_2D_EmitVerticesScaled(4, 4, quad, 2U, 1U);
  }
}

// 0x00484950 FUN_00484950 (CL_NowLoading_Init)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_NowLoading_Init(void) {
  extern uintptr_t CL_CDECL CL_2DTex_LoadFile(const char* path, uint32_t flags);
  extern void CL_CDECL CL_2DTex_FreeHandle(uintptr_t handle);
  uint8_t& active = CL_GLOBAL_VAR(uint8_t, g_NowLoadingActive_00694d88, 0x00694d88);
  if (active == 0U) {
    CL_GLOBAL_VAR(uint8_t, g_FadeOverlayBusy_00694d82, 0x00694d82) = 0U;
    CL_GLOBAL_VAR(uint8_t, g_SavedLoopActive_00693d38, 0x00693d38) =
        CL_GLOBAL_VAR(uint8_t, g_LoopActiveFlag, 0x005bc818);
    CL_GLOBAL_VAR(int16_t, g_FadeOverlayCd_00694d84, 0x00694d84) = 0;
    CL_GLOBAL_VAR(uint8_t, g_FadeCaptureDone, 0x00694d8a) = 0U;
    CL_GLOBAL_VAR(uint8_t, g_FadeCaptureReq, 0x00694d89) = 0U;
    CL_GLOBAL_VAR(uint8_t, g_LoopActiveFlag, 0x005bc818) = 0U;
    if (CL_GLOBAL_VAR(uint32_t, g_CameraNearClampMode, 0x005d635c) == 1U) {
      CL_GLOBAL_VAR(uint8_t, g_ScreenSaverMode, 0x005d30a4) = 1U;
      CL_GLOBAL_VAR(uint8_t, g_FadeCaptureReq, 0x00694d89) = 1U;
      active = 1U;
      return;
    }
    CL_GLOBAL_VAR(uint8_t, g_ScreenSaverMode, 0x005d30a4) = 0U;
    if (CL_GLOBAL_VAR(uint8_t, g_NowLoadingSkip_00694d90, 0x00694d90) != 1U) {
      uintptr_t& h = CL_GLOBAL_VAR(uintptr_t, g_NowLoadingTexHandle_00694d8c, 0x00694d8c);
      if (h != 0U) {
        CL_2DTex_FreeHandle(h);
        h = 0U;
      }
      h = CL_2DTex_LoadFile(".\\TIM\\pc\\NowLoading.tga", 0U);
#if defined(CL_VITA)
      cl_plat_diag_log("NowLoading_Init tex=0x%x saved_loop=%u skip=%u",
                       static_cast<unsigned>(h),
                       static_cast<unsigned>(CL_GLOBAL_VAR(uint8_t, g_SavedLoopActive_00693d38, 0x00693d38)),
                       static_cast<unsigned>(CL_GLOBAL_VAR(uint8_t, g_NowLoadingSkip_00694d90, 0x00694d90)));
#endif
      CL_GLOBAL_VAR(uint8_t, g_FadeCaptureReq, 0x00694d89) = 1U;
      CL_NowLoading_DrawQuad();
    }
    active = 1U;
  }
}

// 0x004839d0 FUN_004839d0 (CL_Gs_ResetAndInitDrawEnv)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Gs_ResetAndInitDrawEnv(void) {
  extern void CL_CDECL CL_Game_ClearTimeSlow(void);
  extern void CL_CDECL CL_Overlay_ResetFadeWords(void);
  extern void CL_CDECL CL_NoOpLog(void);
  CL_Game_ClearTimeSlow();
  CL_Overlay_ResetFadeWords();
  CL_NoOpLog();
  uint8_t* m = reinterpret_cast<uint8_t*>(
      CL_GLOBAL_PTR(uint16_t, g_FadeStateWords, 0x00694d64));
  const uint16_t z = 0U, w = 0x800U, h = 0x258U, one = 1U;
  const uint32_t z32 = 0U;
  memcpy(m + 0x10, &z32, 4);
  memcpy(m + 0x14, &z, 2);
  memcpy(m + 0x16, &w, 2);
  memcpy(m + 0x0c, &h, 2);
  memcpy(m + 0x0e, &h, 2);
  CL_NowLoading_Init();
  memcpy(m + 0x04, &z, 2);
  memcpy(m + 0x00, &one, 2);
}

// 0x00483a30 FUN_00483a30 (CL_Gs_ReinitDrawEnv)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Gs_ReinitDrawEnv(void) {
  extern void CL_CDECL CL_Game_ClearTimeSlow(void);
  extern void CL_CDECL CL_Overlay_ResetFadeWords(void);
  extern void CL_CDECL CL_NoOpLog(void);
  CL_Game_ClearTimeSlow();
  CL_Overlay_ResetFadeWords();
  CL_NoOpLog();
  uint8_t* m = reinterpret_cast<uint8_t*>(
      CL_GLOBAL_PTR(uint16_t, g_FadeStateWords, 0x00694d64));
  const uint16_t z = 0U, w = 0x800U, h = 0x258U, one = 1U;
  const uint32_t z32 = 0U;
  memcpy(m + 0x10, &z32, 4);
  memcpy(m + 0x14, &z, 2);
  memcpy(m + 0x16, &w, 2);
  memcpy(m + 0x0c, &h, 2);
  memcpy(m + 0x0e, &h, 2);
  CL_NowLoading_Init();
  memcpy(m + 0x04, &z, 2);
  memcpy(m + 0x00, &one, 2);
}

// 0x00486220 FUN_00486220 (CL_DepthFadeAlpha)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_DepthFadeAlpha(int32_t w_fix16) {
  const float a = CL_ClampFloatRange(
      0.0f, 255.0f,
      (16.0f / static_cast<float>(w_fix16)) *
          CL_GLOBAL_VAR(float, g_DepthFadeScale, 0x00ad03a4) +
          CL_GLOBAL_VAR(float, g_DepthFadeBias, 0x00ad03a0));
  return static_cast<int32_t>(a);
}

// 0x00489840 FUN_00489840 (CL_Camera_SetDepthFadeRange)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Camera_SetDepthFadeRange(float z_far, float z_near) {
  if (z_far == 0.0f && z_near == 0.0f) {
    z_far = 384.0f;
    z_near = 256.0f;
  }
  CL_GLOBAL_VAR(float, g_DepthFadeFar, 0x00ad9d34) = z_far;
  CL_GLOBAL_VAR(float, g_DepthFadeNear, 0x00ad0440) = z_near;
  const float denom = z_far - z_near;
  CL_GLOBAL_VAR(float, g_DepthFadeBias, 0x00ad03a0) =
      (255.0f - ((z_far + z_near) * 255.0f) / denom) * 0.5f;
  CL_GLOBAL_VAR(float, g_DepthFadeScale, 0x00ad03a4) =
      (z_far * z_near * 255.0f) / denom;
  const float a = z_far - 10.0f;
  const float b = z_near - 10.0f;
  CL_GLOBAL_VAR(float, g_DepthFadeAlt, 0x00694f98) =
      (255.0f - ((a + b) * 255.0f) / (a - b)) * 0.5f;
  CL_NoOp_00405ba0();
}

// 0x004f6d00 FUN_004f6d00 (CL_Mat4_TransformVec4W)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Mat4_TransformVec4W(
    int32_t* out4, const float* mat16, const float* in4, int32_t no_fix16) {
  float arr[4] = {};
  CL_Vec3_TransformVec4W(arr, mat16, in4);
  const float s = (no_fix16 == 0) ? static_cast<float>(1 << 4) : 1.0f;
  for (int i = 0; i < 4; ++i) {
    out4[i] = static_cast<int32_t>(arr[i] * s);
  }
}

// 0x004fd160 FUN_004fd160 (CL_TempMat_TransformVec4WFix16)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_TempMat_TransformVec4WFix16(int32_t* out4, const float* in4) {
  CL_Mat4_TransformVec4W(out4, CL_GLOBAL_PTR(float, g_TempMatrix, 0x00ad02dc), in4, 0);
  return CL_DepthFadeAlpha(out4[3]);
}

// 0x004ebf90 FUN_004ebf90 (CL_ClampIntRange)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_ClampIntRange(int32_t lo, int32_t hi, int32_t val) {
  if (hi < val) val = hi;
  if (val < lo) val = lo;
  return val;
}

// 0x004eb580 FUN_004eb580 (CL_WrapAnglePi)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_WrapAnglePi(float* ang) {
  if (*ang > 3.1415927f) *ang -= 6.2831855f;
  if (*ang < -3.1415927f) *ang += 6.2831855f;
}

// 0x0050e319 FUN_0050e319 (CL_Mat4_PerspectiveOffCenterLH)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Mat4_PerspectiveLH(
    float* out, float width, float height, float znear, float zfar) {
  const float two_zn = znear + znear;
  const float q = zfar / (zfar - znear);
  out[0] = two_zn / width;
  out[1] = 0.0f;
  out[2] = 0.0f;
  out[3] = 0.0f;
  out[4] = 0.0f;
  out[5] = two_zn / height;
  out[6] = 0.0f;
  out[7] = 0.0f;
  out[8] = 0.0f;
  out[9] = 0.0f;
  out[10] = q;
  out[11] = 1.0f;
  out[12] = 0.0f;
  out[13] = 0.0f;
  out[14] = -(q * znear);
  out[15] = 0.0f;
}

// 0x00543cc0 FUN_00543cc0 (CL_Scene_InvertMat4)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Scene_InvertMat4(float* dst, const float* m) {
  float inv[16];
  inv[0] = m[5] * m[10] * m[15] - m[5] * m[11] * m[14] - m[9] * m[6] * m[15] +
           m[9] * m[7] * m[14] + m[13] * m[6] * m[11] - m[13] * m[7] * m[10];
  inv[4] = -m[4] * m[10] * m[15] + m[4] * m[11] * m[14] + m[8] * m[6] * m[15] -
           m[8] * m[7] * m[14] - m[12] * m[6] * m[11] + m[12] * m[7] * m[10];
  inv[8] = m[4] * m[9] * m[15] - m[4] * m[11] * m[13] - m[8] * m[5] * m[15] +
           m[8] * m[7] * m[13] + m[12] * m[5] * m[11] - m[12] * m[7] * m[9];
  inv[12] = -m[4] * m[9] * m[14] + m[4] * m[10] * m[13] + m[8] * m[5] * m[14] -
            m[8] * m[6] * m[13] - m[12] * m[5] * m[10] + m[12] * m[6] * m[9];
  inv[1] = -m[1] * m[10] * m[15] + m[1] * m[11] * m[14] + m[9] * m[2] * m[15] -
           m[9] * m[3] * m[14] - m[13] * m[2] * m[11] + m[13] * m[3] * m[10];
  inv[5] = m[0] * m[10] * m[15] - m[0] * m[11] * m[14] - m[8] * m[2] * m[15] +
           m[8] * m[3] * m[14] + m[12] * m[2] * m[11] - m[12] * m[3] * m[10];
  inv[9] = -m[0] * m[9] * m[15] + m[0] * m[11] * m[13] + m[8] * m[1] * m[15] -
           m[8] * m[3] * m[13] - m[12] * m[1] * m[11] + m[12] * m[3] * m[9];
  inv[13] = m[0] * m[9] * m[14] - m[0] * m[10] * m[13] - m[8] * m[1] * m[14] +
            m[8] * m[2] * m[13] + m[12] * m[1] * m[10] - m[12] * m[2] * m[9];
  inv[2] = m[1] * m[6] * m[15] - m[1] * m[7] * m[14] - m[5] * m[2] * m[15] +
           m[5] * m[3] * m[14] + m[13] * m[2] * m[7] - m[13] * m[3] * m[6];
  inv[6] = -m[0] * m[6] * m[15] + m[0] * m[7] * m[14] + m[4] * m[2] * m[15] -
           m[4] * m[3] * m[14] - m[12] * m[2] * m[7] + m[12] * m[3] * m[6];
  inv[10] = m[0] * m[5] * m[15] - m[0] * m[7] * m[13] - m[4] * m[1] * m[15] +
            m[4] * m[3] * m[13] + m[12] * m[1] * m[7] - m[12] * m[3] * m[5];
  inv[14] = -m[0] * m[5] * m[14] + m[0] * m[6] * m[13] + m[4] * m[1] * m[14] -
            m[4] * m[2] * m[13] - m[12] * m[1] * m[6] + m[12] * m[2] * m[5];
  inv[3] = -m[1] * m[6] * m[11] + m[1] * m[7] * m[10] + m[5] * m[2] * m[11] -
           m[5] * m[3] * m[10] - m[9] * m[2] * m[7] + m[9] * m[3] * m[6];
  inv[7] = m[0] * m[6] * m[11] - m[0] * m[7] * m[10] - m[4] * m[2] * m[11] +
           m[4] * m[3] * m[10] + m[8] * m[2] * m[7] - m[8] * m[3] * m[6];
  inv[11] = -m[0] * m[5] * m[11] + m[0] * m[7] * m[9] + m[4] * m[1] * m[11] -
            m[4] * m[3] * m[9] - m[8] * m[1] * m[7] + m[8] * m[3] * m[5];
  inv[15] = m[0] * m[5] * m[10] - m[0] * m[6] * m[9] - m[4] * m[1] * m[10] +
            m[4] * m[2] * m[9] + m[8] * m[1] * m[6] - m[8] * m[2] * m[5];
  const float det = m[0] * inv[0] + m[1] * inv[4] + m[2] * inv[8] + m[3] * inv[12];
  if (det == 0.0f) {
    memset(dst, 0, 64U);
    dst[0] = 1.0f; dst[5] = 1.0f; dst[10] = 1.0f; dst[15] = 1.0f;
    return;
  }
  const float inv_det = 1.0f / det;
  for (int i = 0; i < 16; ++i) dst[i] = inv[i] * inv_det;
}

// 0x005431a0 FUN_005431a0 (CL_Scene_SyncD3DTransforms)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Scene_SyncD3DTransforms(void) {
  float* vp = CL_GLOBAL_PTR(float, g_ViewProjMat, 0x01b4e528);
  const float* proj = CL_GLOBAL_PTR(float, g_ViewProjOnlyMat, 0x01b4e590);
  const float* view = CL_GLOBAL_PTR(float, g_ViewMat, 0x01b4e294);
  CL_Mat4_MulRev(vp, proj, view);
  uintptr_t dev_addr = CL_GLOBAL_VAR(uintptr_t, g_D3DDeviceGlobal, 0x00b4dbd0);
  if (dev_addr != 0U) {
    void* dev = reinterpret_cast<void*>(dev_addr);
    void** vt = *reinterpret_cast<void***>(dev);
    typedef int32_t (CL_STDCALL *PFN_SetTransform)(void*, uint32_t, const float*);
    reinterpret_cast<PFN_SetTransform>(vt[0x94U / 4U])(dev, 2U, view);
    reinterpret_cast<PFN_SetTransform>(vt[0x94U / 4U])(dev, 3U, proj);
  }
}

// 0x00542fb0 FUN_00542fb0 (CL_Scene_UpdateProjMat)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Scene_UpdateProjMat(const float* proj_m) {
  float* proj = CL_GLOBAL_PTR(float, g_ViewProjOnlyMat, 0x01b4e590);
  const float* view = CL_GLOBAL_PTR(float, g_ViewMat, 0x01b4e294);
  float* vp = CL_GLOBAL_PTR(float, g_ViewProjMat, 0x01b4e528);
  CL_Mat4_Copy(proj, proj_m);
  CL_Mat4_MulRev(vp, proj, view);
}

// 0x00542fe0 FUN_00542fe0 (CL_Scene_SetViewMat)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Scene_SetViewMat(const float* view_m) {
  CL_Mat4_Copy(CL_GLOBAL_PTR(float, g_ViewMat, 0x01b4e294), view_m);
  CL_Scene_SyncD3DTransforms();
}

// 0x005454a0 FUN_005454a0 (CL_Scene_SetTransformMode)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Scene_SetTransformMode(int32_t mode, const float* mat) {
  uintptr_t dev_addr = CL_GLOBAL_VAR(uintptr_t, g_D3DDeviceGlobal, 0x00b4dbd0);
  if (dev_addr == 0U) {
    return 0U;
  }
  if (mode == 1) {
    void* dev = reinterpret_cast<void*>(dev_addr);
    void** vt = *reinterpret_cast<void***>(dev);
    typedef int32_t (CL_STDCALL *PFN_SetTransform)(void*, uint32_t, const float*);
    reinterpret_cast<PFN_SetTransform>(vt[0x94U / 4U])(dev, 0x100U, mat);
    CL_Scene_SyncD3DTransforms();
  } else if (mode == 2) {
    CL_Scene_SetViewMat(mat);
    CL_Scene_SyncD3DTransforms();
    return 1U;
  }
  return 1U;
}

// 0x00542ec0 FUN_00542ec0 (CL_Scene_SetProjection)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Scene_SetProjection(float width, float height, float znear, float zfar) {
  float m[16];
  CL_Mat4_PerspectiveLH(m, width, height, znear, zfar);
  float col_major_copy[16];
  col_major_copy[0]  = m[0];  col_major_copy[1]  = m[1];  col_major_copy[2]  = m[2];  col_major_copy[3]  = m[3];
  col_major_copy[4]  = m[4];  col_major_copy[5]  = m[5];  col_major_copy[6]  = m[6];  col_major_copy[7]  = m[7];
  col_major_copy[8]  = m[8];  col_major_copy[9]  = m[9];  col_major_copy[10] = m[10]; col_major_copy[11] = m[11];
  col_major_copy[12] = m[12]; col_major_copy[13] = m[13]; col_major_copy[14] = m[14]; col_major_copy[15] = m[15];
  CL_Scene_UpdateProjMat(col_major_copy);
}

// ============================================================================
// Bone node helpers (0x004f1850)
// ============================================================================

// 0x004f1850 FUN_004f1850 (CL_Stage_InitCamAnimNodes)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Stage_InitCamAnimNodes(uint32_t* cam_bind_u32) {
  uint8_t* raw = reinterpret_cast<uint8_t*>(cam_bind_u32);
  raw[0x4a] = 0U;
  const uint16_t hundred = 100U;
  memcpy(raw + 0x48, &hundred, 2);
  raw[0x4c] = 0U;
  CL_BoneNode_ResetChannel(cam_bind_u32 + 5);
  const uint32_t cnt = raw[0x4b];
  if (cnt == 0U) return;
  uint32_t* piVar2 = cam_bind_u32 + 1;
  uint32_t* piVar3 = cam_bind_u32;
  for (uint32_t i = 0; i < cnt; ++i) {
    CL_BoneNode_InitZero3(piVar2);
    uint8_t* node = cl_ptr32_decode<uint8_t>(*piVar3);
    CL_BoneNode_InitRestTRS(node + 0x8e8);
    piVar2 += 4;
    piVar3 += 1;
  }
  piVar2 = cam_bind_u32 + 1;
  piVar3 = cam_bind_u32;
  for (uint32_t i = 0; i < cnt; ++i) {
    uint8_t* node = cl_ptr32_decode<uint8_t>(*piVar3);
    const uint32_t enc = cl_ptr32_encode(piVar2);
    memcpy(node + 0x8e8, &enc, 4);
    piVar2 += 4;
    piVar3 += 1;
  }
  for (uint32_t i = 0; i < cnt; ++i) {
    uint8_t* node = cl_ptr32_decode<uint8_t>(cam_bind_u32[i]);
    uint32_t parent_h = 0U;
    memcpy(&parent_h, node + 0x0c, 4);
    uint8_t* parent = cl_ptr32_decode<uint8_t>(parent_h);
    memcpy(node + 0x8ec, parent + 0x8e8, 4);
  }
}

// ============================================================================
// CPC asset registry & loader (0x004edbe0 .. 0x004ee7a0, 0x00553380)
// ============================================================================

// 0x004edbe0 FUN_004edbe0 (CL_Cpc_ResetModelBind)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Cpc_ResetModelBind(void) {
  CL_GLOBAL_VAR(uint32_t, g_StageTileBaseTag, 0x00a694b8) &= 0xffff0000U;
}

// 0x004ee3b0 FUN_004ee3b0 (CL_Cpc_ResetTables)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Cpc_ResetTables(void) {
  ensure_cpc_tables_seeded();
  auto clear_loaded = [](uint8_t* tbl, uint32_t n) {
    for (uint32_t i = 0; i < n; ++i) {
      uint8_t* slot = tbl + static_cast<size_t>(i) * 0x290U;
      if (cpc_reloc_read(slot + 0x00) == nullptr) break; // 0x4ee3b7: cmp %ecx,%eax; je 0x4ee3d2
      const uint32_t z = 0U;
      memcpy(slot + 0x04, &z, 4);
    }
  };
  clear_loaded(s_cpc_p000_slots, 128U);
  clear_loaded(s_cpc_obj_slots, 28U);
  clear_loaded(s_cpc_cam_slots, 56U);
}

// 0x004edc00 FUN_004edc00 (CL_Cpc_GetSlot)
// @verified: emu_ab
// @vita: yes
extern "C" void* CL_CDECL CL_Cpc_GetSlot(int32_t slot_id) {
  ensure_cpc_tables_seeded();
  if (slot_id > 0x237) {
    return s_cpc_cam_slots;
  }
  if (slot_id > 0x1ff) {
    return s_cpc_cam_slots + static_cast<size_t>(slot_id - 0x200) * 0x290U;
  }
  if (slot_id < 0x100) {
    if (slot_id >= 0 && slot_id < 0x80) {
      return s_cpc_p000_slots + static_cast<size_t>(slot_id) * 0x290U;
    }
    return nullptr;
  }
  if (slot_id < 0x11c) {
    return s_cpc_obj_slots + static_cast<size_t>(slot_id - 0x100) * 0x290U;
  }
  return nullptr;
}

// 0x004ee420 FUN_004ee420 (CL_Cpc_InitNodeFlags)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Cpc_InitNodeFlags(uint32_t* model_h_arr, int32_t count, int32_t slot_id) {
  for (int32_t i = 0; i < count; ++i) {
    uint8_t* mdl = cl_ptr32_decode<uint8_t>(model_h_arr[i]);
    if (mdl) {
      const uint32_t flag = 99U;
      memcpy(mdl + 0xbc, &flag, 4);
    }
  }
  int32_t z_cnt = 0;
  if (slot_id >= 0 && slot_id < 2) {
    z_cnt = 3;
  } else if (slot_id >= 2 && slot_id < 0x20) {
    z_cnt = 4;
  } else if (slot_id >= 0x20 && slot_id < 0x30) {
    z_cnt = (slot_id > 0x26 && slot_id < 0x2f) ? 4 : 2;
  } else if (slot_id >= 0x30 && slot_id < 0x80 &&
             slot_id != 0x39 && slot_id != 0x44 && slot_id != 0x5d &&
             slot_id != 0x5e && slot_id != 0x5f) {
    if (slot_id == 0x6e || slot_id == 0x6f) {
      z_cnt = 3;
    } else if (slot_id != 0x34 && slot_id != 0x3f && slot_id != 0x59) {
      z_cnt = 2;
    }
  } else if (slot_id >= 0x100 && slot_id < 0x11c) {
    z_cnt = 2;
  }
  for (int32_t i = 0; i < z_cnt; ++i) {
    uint8_t* mdl = cl_ptr32_decode<uint8_t>(model_h_arr[i]);
    if (mdl) {
      const uint32_t z = 0U;
      memcpy(mdl + 0xbc, &z, 4);
    }
  }
}

// 0x004ee610 FUN_004ee610 (CL_Cpc_IsBumpSlot)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Cpc_IsBumpSlot(int32_t slot_id, int32_t sub_idx) {
  if (CL_GLOBAL_VAR(uint32_t, g_D3DShaderCapMode, 0x00b4dd18) != 3U) {
    return 0U;
  }
  if (slot_id >= 2 && slot_id < 0x20) return 1U;
  if (slot_id >= 0x100 && slot_id < 0x11c) return 1U;
  if (slot_id >= 0x30 && slot_id < 0x80) {
    if (slot_id == 0x39 || slot_id == 0x44 || slot_id == 0x5d ||
        slot_id == 0x5e || slot_id == 0x5f) {
      return 0U;
    }
    if (slot_id == 0x6e || slot_id == 0x6f) return 1U;
    if (slot_id != 0x34 && slot_id != 0x3f && slot_id != 0x59) {
      if (slot_id >= 0x60 && slot_id < 0x68) return 1U;
      if (slot_id == 0x3a) return 1U;
      if ((slot_id < 0x46 || slot_id > 0x49) &&
          (slot_id == 0x45 || slot_id == 0x41)) {
        return 0U;
      }
    }
  }
  if (sub_idx == 2 || sub_idx == 3) return 0U;
  return 1U;
}

// 0x004ee770 FUN_004ee770 (CL_Cpc_IsObjTextureSpecial)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Cpc_IsObjTextureSpecial(int32_t slot_id) {
  if (slot_id < 0x100 || slot_id > 0x11b) return 0U;
  if (slot_id > 0x102 && slot_id < 0x107) return 0U;
  return 1U;
}

// 0x004ee6f0 FUN_004ee6f0 (CL_Cpc_CreateFallbackTex)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Cpc_CreateFallbackTex(void* scene_node) {
  uint8_t* node = reinterpret_cast<uint8_t*>(scene_node);
  uint32_t* pair = reinterpret_cast<uint32_t*>(malloc(8U));
  cpc_reloc_write(node + 0x38, pair);
  const void* mem_ptr = cl_ptr32_decode<const void>(
      CL_GLOBAL_VAR(uint32_t, g_ScenePacStageSlot, 0x00a69514));
  const uint32_t mem_sz = CL_GLOBAL_VAR(uint32_t, g_ScenePacTexCount, 0x00a69518);
  void* t0 = CL_TexCache_FindOrCreateMemMip1(mem_ptr, mem_sz, 0U, 0U, 1U);
  pair[0] = cl_ptr32_encode(t0);
  if (CL_GLOBAL_VAR(uint32_t, g_BumpOrDualTexMode, 0x005d6368) == 2U) {
    const void* mem_ptr2 = cl_ptr32_decode<const void>(
        CL_GLOBAL_VAR(uint32_t, g_ScenePacStageSlot, 0x00a69514));
    const uint32_t mem_sz2 = CL_GLOBAL_VAR(uint32_t, g_ScenePacTexCount, 0x00a69518);
    void* t1 = CL_TexCache_FindOrCreateMemMip1(mem_ptr2, mem_sz2, 0U, 0U, 6U);
    pair[1] = cl_ptr32_encode(t1);
  } else {
    pair[1] = 0U;
  }
  const uint32_t cnt = 2U;
  memcpy(node + 0x3c, &cnt, 4);
  return 1U;
}

// 0x00553380 FUN_00553380 (CL_StageTex_SetMode)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_StageTex_SetMode(void* tmpl_obj, uint32_t mode) {
  CL_StageTex_ReleasePair(tmpl_obj);
  uint8_t* obj = reinterpret_cast<uint8_t*>(tmpl_obj);
  memcpy(obj + 0x2c, &mode, 4);
  CL_SceneModel_LoadTextures(tmpl_obj);
}

// 0x004eeba0 FUN_004eeba0 (CL_StageTile_AllocTexTag)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_StageTile_AllocTexTag(void) {
  return static_cast<int32_t>((CL_GLOBAL_VAR(uint32_t, g_StageTileBaseTag, 0x00a694b8) + 0x118U) * 0x20U);
}

// 0x004eebb0 FUN_004eebb0 (CL_StageTile_AllocPalTag)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_StageTile_AllocPalTag(void) {
#if defined(CL_WIN32_HOOK)
  uint32_t& pal_sub = *reinterpret_cast<uint32_t*>(0x00a69508);
  uint16_t& pal_row = *reinterpret_cast<uint16_t*>(0x00a694fc);
#else
  static uint32_t pal_sub = 0U;
  static uint16_t pal_row = 0U;
#endif
  const int32_t v0 = static_cast<int32_t>(pal_sub) + 0xaa0;
  const int32_t v1 = static_cast<int32_t>(pal_row) * 8;
  const uint8_t nxt = static_cast<uint8_t>((pal_sub & 0xffU) + 1U);
  pal_sub = (pal_sub & 0xffff0000U) | (static_cast<uint32_t>(nxt) & 7U);
  if ((nxt & 7U) == 0U) {
    pal_row = static_cast<uint16_t>(pal_row + 1U);
  }
  return (v0 + v1) * 4;
}

// 0x004ee7a0 FUN_004ee7a0 (CL_Cpc_LoadSlot)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Cpc_LoadSlot(int16_t slot_id_in) {
  const int32_t slot_id = static_cast<int32_t>(static_cast<uint16_t>(slot_id_in));
  uint8_t* slot = reinterpret_cast<uint8_t*>(CL_Cpc_GetSlot(slot_id));
  if (!slot) return 0U; // 0x4ee7d1: cmp %edi,%esi; jne 0x4ee7e4
  if (cpc_reloc_read(slot + 0x04) != nullptr) { // 0x4ee7e4: cmp %edi,0x4(%esi); je 0x4ee7f7
    return 1U;
  }
  const char* path = reinterpret_cast<const char*>(cpc_reloc_read(slot + 0x00));
  const uint32_t fsz = CL_VfsGetFileSize(path);
  if (fsz == 0U) return 0U;
  uint8_t* buf = reinterpret_cast<uint8_t*>(CL_Mem_AllocZeroTracked(fsz, 0));
  if (!buf) return 0U; // 0x4ee81f: cmp %edi,%eax; jne 0x4ee831
  cpc_reloc_write(slot + 0x04, buf);
  if (CL_VfsReadFile(path, buf) == -1) {
    return 0U;
  }

  uint32_t cnt_4 = 0, cnt_8 = 0, cnt_c = 0;
  memcpy(&cnt_4, buf + 0x04, 4);
  memcpy(&cnt_8, buf + 0x08, 4);
  memcpy(&cnt_c, buf + 0x0c, 4);

  uint8_t* base_rel = buf + 0x10;
  uint32_t total_rel = cnt_4 + cnt_8 + 2U + cnt_c;
  for (uint32_t i = 0; i < total_rel; ++i) {
    uint32_t off = 0;
    memcpy(&off, base_rel + i * 4U, 4);
    uint8_t* target = base_rel + off;
    cpc_reloc_write(base_rel + i * 4U, target);
  }

  uint8_t* extra_ptrs[4] = { nullptr, nullptr, nullptr, nullptr };
  if (cnt_c != 0U) {
    uint8_t* src_c = buf + 0x18 + (cnt_4 + cnt_8) * 4U;
    for (uint32_t i = 0; i < cnt_c && i < 3U; ++i) {
      extra_ptrs[i] = cpc_reloc_read(src_c + i * 4U);
    }
  }
  if (extra_ptrs[0] != nullptr) { // 0x4ee8ad: test %eax,%eax; jne 0x4ee8c1
    const uint16_t tag_a = static_cast<uint16_t>(CL_StageTile_AllocTexTag());
    const uint16_t tag_b = static_cast<uint16_t>(CL_StageTile_AllocPalTag());
    memcpy(slot + 0x0c, &tag_a, 2);
    memcpy(slot + 0x0e, &tag_b, 2);
  } else {
    const uint16_t z16 = 0U;
    memcpy(slot + 0x0c, &z16, 2);
    memcpy(slot + 0x0e, &z16, 2);
  }

  void* mdl_ptrs[32] = {};
  if (cnt_8 != 0U) {
    uint8_t* src_m = buf + 0x18 + cnt_4 * 4U;
    for (uint32_t i = 0; i < cnt_8 && i < 32U; ++i) {
      mdl_ptrs[i] = cpc_reloc_read(src_m + i * 4U);
    }
  }

  uint32_t* arr_tmpl = reinterpret_cast<uint32_t*>(slot + 0x110);
  uint32_t* arr_mdl  = reinterpret_cast<uint32_t*>(slot + 0x190);
  uint32_t* arr_root = reinterpret_cast<uint32_t*>(slot + 0x210);

  for (uint32_t i = 0; i < cnt_8 && i < 32U; ++i) {
    void* tmpl_obj = nullptr;
    CL_SceneModel_AllocTemplate(&tmpl_obj, mdl_ptrs[i]);
    arr_tmpl[i] = cl_ptr32_encode(tmpl_obj);
    uint32_t mesh_h = 0U;
    memcpy(&mesh_h, reinterpret_cast<uint8_t*>(tmpl_obj) + 0x04, 4);
    uint8_t* mesh = cl_ptr32_decode<uint8_t>(mesh_h);
    uint8_t* mat = cpc_chunk_read(mesh, mesh + 0x30);
    const float env_val = (CL_GLOBAL_VAR(uint32_t, g_StageEnvAlphaMode, 0x005d636c) == 0U) ? 0.0f : 0.35f;
    memcpy(mat + 0xbc, &env_val, 4);
    void* mdl_obj = nullptr;
    void* root_obj = nullptr;
    CL_SceneObj_AllocTyped(&mdl_obj, tmpl_obj, 1U, 0x148U, 1U);
    CL_SceneObj_AllocTyped(&root_obj, nullptr, 6U, 0xe0U, 1U);
    arr_mdl[i]  = cl_ptr32_encode(mdl_obj);
    arr_root[i] = cl_ptr32_encode(root_obj);
    CL_SceneModel_AddRefLink(root_obj, mdl_obj, 1U);
  }

  if ((slot_id == 0x14 || slot_id == 0x3a) && cnt_8 != 0U) {
    for (uint32_t i = 0; i < cnt_8 && i < 32U; ++i) {
      uint8_t* tmpl_obj = cl_ptr32_decode<uint8_t>(arr_tmpl[i]);
      uint32_t mesh_h = 0U;
      memcpy(&mesh_h, tmpl_obj + 0x04, 4);
      uint8_t* mesh = cl_ptr32_decode<uint8_t>(mesh_h);
      uint8_t* mat = cpc_chunk_read(mesh, mesh + 0x30);
      const uint32_t one = 1U;
      memcpy(mat + 0x88, &one, 4);
    }
  }

  CL_Cpc_InitNodeFlags(arr_root, static_cast<int32_t>(cnt_8), slot_id);

  if (extra_ptrs[0] != nullptr && cnt_8 != 0U) { // 0x4eea24: cmp %edi,%eax; je 0x4eeb87
    const uint32_t tex_mem_size = static_cast<uint32_t>(
        static_cast<ptrdiff_t>(fsz) - (extra_ptrs[0] - base_rel));
    for (uint32_t i = 0; i < cnt_8 && i < 32U; ++i) {
      void* tmpl_obj = cl_ptr32_decode<void>(arr_tmpl[i]);
      const uint32_t bump = CL_Cpc_IsBumpSlot(slot_id, static_cast<int32_t>(i));
      const uint32_t mode = (bump == 0U) ? 1U : 3U;
      CL_StageTex_SetMode(tmpl_obj, mode);
      CL_StageTex_ReleasePair(tmpl_obj);
      if (CL_Cpc_IsObjTextureSpecial(slot_id) == 0U) {
        if (CL_GLOBAL_VAR(uint32_t, g_ConfigDrawMode, 0x00a5d148) == 1U) {
          CL_StageTex_CreateBumpOnly(tmpl_obj, extra_ptrs[0], tex_mem_size, bump != 0U ? 1 : 0, 1U);
        } else {
          CL_StageTex_CreatePair(tmpl_obj, extra_ptrs[0], tex_mem_size, bump != 0U ? 1 : 0, 1U);
        }
      } else {
        CL_Cpc_CreateFallbackTex(tmpl_obj);
      }
      if (bump != 0U) {
        uint8_t* tmpl_u8 = reinterpret_cast<uint8_t*>(tmpl_obj);
        uint32_t mesh_h = 0U;
        memcpy(&mesh_h, tmpl_u8 + 0x04, 4);
        uint8_t* mesh = cl_ptr32_decode<uint8_t>(mesh_h);
        uint8_t* mat = cpc_chunk_read(mesh, mesh + 0x30);
        const float half = 0.5f;
        memcpy(mat + 0xbc, &half, 4);
      }
      if (CL_GLOBAL_VAR(uint32_t, g_ConfigDrawMode, 0x00a5d148) == 1U) {
        uint8_t* tmpl_u8 = reinterpret_cast<uint8_t*>(tmpl_obj);
        uint32_t mesh_h = 0U;
        memcpy(&mesh_h, tmpl_u8 + 0x04, 4);
        uint8_t* mesh = cl_ptr32_decode<uint8_t>(mesh_h);
        uint8_t* mat = cpc_chunk_read(mesh, mesh + 0x30);
        const float f5 = 0.5f;
        const float f7 = 0.7f;
        const float f6 = 0.6f;
        memcpy(mat + 0x98, &f5, 4);
        memcpy(mat + 0x9c, &f7, 4);
        memcpy(mat + 0xa0, &f5, 4);
        memcpy(mat + 0xb4, &f6, 4);
      }
    }
  }
  return 1U;
}

// 0x004edfd0 FUN_004edfd0 (CL_Stage_BindCamCpc)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Stage_BindCamCpc(void* cam_bind_obj, int16_t slot_id) {
  uint32_t* out = reinterpret_cast<uint32_t*>(cam_bind_obj);
  memset(out, 0, 0x31cU * 4U);

  uint8_t* cpc_slot = reinterpret_cast<uint8_t*>(
      CL_Cpc_GetSlot(static_cast<int32_t>(static_cast<uint16_t>(slot_id))));
  uint8_t* buf = cpc_reloc_read(cpc_slot + 0x04);
  uint16_t f10 = 0U;
  memcpy(&f10, cpc_slot + 0x0a, 2);
  if (!buf || f10 != 1U) return 0U; // 0x4ee01c: cmp %esi,%edx; je 0x4ee1f8

  uint32_t n4 = 0U;
  memcpy(&n4, buf + 0x04, 4);
  uint8_t* p10 = cpc_reloc_read(buf + 0x10);
  uint8_t* p14 = cpc_reloc_read(buf + 0x14);

  void* cpc_p4[4] = { nullptr, nullptr, nullptr, nullptr };
  void* cpc_p0[4] = { nullptr, nullptr, nullptr, nullptr };
  for (uint32_t i = 0; i < n4 && i < 4U; ++i) {
    cpc_p4[i] = cpc_reloc_read(buf + 0x18 + i * 4U);
  }
  uint32_t n8 = 0U;
  memcpy(&n8, buf + 0x08, 4);
  for (uint32_t i = 0; i < n8 && i < 4U; ++i) {
    cpc_p0[i] = cpc_reloc_read(buf + 0x18 + (n4 + i) * 4U);
  }

  uint32_t* bone_arr = out + 0x274;
  uint8_t* raw_out = reinterpret_cast<uint8_t*>(out);
  const int32_t node_cnt = CL_Cpc_BuildSkeletonNodes(bone_arr, p10);
  raw_out[0xa1b] = static_cast<uint8_t>(node_cnt & 0xff);

  const uint8_t* desc = p10 + 0x10;
  int32_t anim_idx = 0;
  for (int32_t i = 0; i < node_cnt; ++i) {
    uint8_t* node = cl_ptr32_decode<uint8_t>(bone_arr[i]);
    if (!node) break; // 0x4ee09d: test %eax,%eax; je 0x4ee143
    node[0x1d4] |= 0x78U;
    const uint32_t col = 0x80808080U;
    memcpy(node + 0x1d0, &col, 4);
    if (desc[0] != 0U) {
      const uint16_t tag = static_cast<uint16_t>(((desc[4] != 0xffU) ? 0x80U : 0U) + 0x78U);
      CL_SceneModel_CreateAndAttach(
          node + 0x10, cpc_p0[0], cpc_p0[1], cpc_p0[2], cpc_p0[3], anim_idx, tag);
      ++anim_idx;
    }
    desc += 0x20;
    const uint32_t one_f = 0x3f800000U;
    memcpy(node + 0x8d8, &one_f, 4);
    memcpy(node + 0x8dc, &one_f, 4);
    memcpy(node + 0x8e0, &one_f, 4);
    memcpy(node + 0x8e4, &one_f, 4);
  }

  uint8_t* first_node = cl_ptr32_decode<uint8_t>(bone_arr[0]);
  const uint32_t z = 0U;
  const uint32_t one_f = 0x3f800000U;
  memcpy(first_node + 0x8c8, &z, 4);
  memcpy(first_node + 0x8cc, &z, 4);
  memcpy(first_node + 0x8d0, &z, 4);
  memcpy(first_node + 0x8d4, &one_f, 4);
  memcpy(first_node + 0x8d8, &one_f, 4);
  memcpy(first_node + 0x8dc, &one_f, 4);
  memcpy(first_node + 0x8e0, &one_f, 4);
  memcpy(first_node + 0x8e4, &one_f, 4);
  CL_Stage_InitCamAnimNodes(bone_arr);

  int32_t clip_cnt = 0;
  for (int32_t i = 0; i < 4; ++i) {
    if (!cpc_p4[i]) break; // 0x4ee1a1: cmp %esi,%edi; je 0x4ee1b3
    out[0x285 + i] = cl_ptr32_encode(cpc_p4[i]);
    ++clip_cnt;
  }
  raw_out[0x287 * 4] = static_cast<uint8_t>(clip_cnt);
  for (int i = 0; i < 4; ++i) {
    uint32_t rel = 0U;
    memcpy(&rel, p14 + 0x10 + i * 4, 4);
    out[0x289 + i] = cl_ptr32_encode(p14 + rel);
  }
  CL_Camera_FadeInit(out + 0x28d);
  return 1U;
}

// ============================================================================
// ALG loader (0x004fd540)
// ============================================================================

// 0x004fd540 FUN_004fd540 (CL_Alg_LoadP00)
// @verified: emu_ab
// @vita: yes
extern "C" void* CL_CDECL CL_Alg_LoadP00(int32_t idx) {
  static const char* const kAlgPaths[0x80] = {
    "ALG\\P00.ALG", // 0x00
    "ALG\\P01.ALG", // 0x01
    nullptr,        // 0x02
    nullptr,        // 0x03
    nullptr,        // 0x04
    nullptr,        // 0x05
    nullptr,        // 0x06
    "ALG\\P07.ALG", // 0x07
    nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, // 0x08..0x0f
    "ALG\\P10.ALG", "ALG\\P11.ALG", "ALG\\P12.ALG", "ALG\\P13.ALG", // 0x10..0x13
    "ALG\\P14.ALG", "ALG\\P15.ALG", "ALG\\P16.ALG", "ALG\\P17.ALG", // 0x14..0x17
    "ALG\\P18.ALG", "ALG\\P19.ALG", "ALG\\P1A.ALG", "ALG\\P1B.ALG", // 0x18..0x1b
    "ALG\\P1C.ALG", "ALG\\P1D.ALG", "ALG\\P1E.ALG", nullptr,        // 0x1c..0x1f
    nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, // 0x20..0x27
    nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, // 0x28..0x2f
    nullptr,        // 0x30
    "ALG\\P31.ALG", "ALG\\P32.ALG", "ALG\\P33.ALG", "ALG\\P34.ALG", // 0x31..0x34
    "ALG\\P35.ALG", "ALG\\P36.ALG", "ALG\\P37.ALG", "ALG\\P38.ALG", // 0x35..0x38
    "ALG\\P39.ALG", "ALG\\P3A.ALG", "ALG\\P3B.ALG", "ALG\\P3C.ALG", // 0x39..0x3c
    "ALG\\P3D.ALG", "ALG\\P3E.ALG", "ALG\\P3F.ALG", "ALG\\P40.ALG", // 0x3d..0x40
    "ALG\\P41.ALG", "ALG\\P42.ALG", "ALG\\P43.ALG", "ALG\\P44.ALG", // 0x41..0x44
    "ALG\\P45.ALG", "ALG\\P46.ALG", "ALG\\P47.ALG", "ALG\\P48.ALG", // 0x45..0x48
    "ALG\\P49.ALG", "ALG\\P4A.ALG", "ALG\\P4B.ALG", "ALG\\P4C.ALG", // 0x49..0x4c
    "ALG\\P4D.ALG", "ALG\\P4E.ALG", "ALG\\P4F.ALG", "ALG\\P50.ALG", // 0x4d..0x50
    "ALG\\P51.ALG", "ALG\\P52.ALG", "ALG\\P53.ALG", "ALG\\P54.ALG", // 0x51..0x54
    "ALG\\P55.ALG", "ALG\\P56.ALG", "ALG\\P57.ALG", "ALG\\P58.ALG", // 0x55..0x58
    "ALG\\P59.ALG", "ALG\\P5A.ALG", "ALG\\P5B.ALG", "ALG\\P5C.ALG", // 0x59..0x5c
    "ALG\\P5D.ALG", "ALG\\P5E.ALG", "ALG\\P5F.ALG", "ALG\\P60.ALG", // 0x5d..0x60
    "ALG\\P61.ALG", "ALG\\P62.ALG", "ALG\\P63.ALG", "ALG\\P64.ALG", // 0x61..0x64
    "ALG\\P65.ALG", "ALG\\P66.ALG", "ALG\\P67.ALG", "ALG\\P68.ALG", // 0x65..0x68
    "ALG\\P69.ALG", "ALG\\P6A.ALG", "ALG\\P6B.ALG", "ALG\\P6C.ALG", // 0x69..0x6c
    "ALG\\P6D.ALG", "ALG\\P6E.ALG", "ALG\\P6F.ALG", nullptr,        // 0x6d..0x70
    nullptr,        // 0x71
    "ALG\\P72.ALG", "ALG\\P73.ALG", "ALG\\P74.ALG", nullptr,        // 0x72..0x75
    "ALG\\P76.ALG", "ALG\\P76.ALG", "ALG\\P76.ALG", nullptr,        // 0x76..0x79
    "ALG\\P7A.ALG", "ALG\\P7B.ALG", nullptr, nullptr,               // 0x7a..0x7d
    nullptr, nullptr                                                // 0x7e..0x7f
  };
  uint32_t* slot_ptrs = CL_GLOBAL_PTR(uint32_t, g_AlgSlotPtrs, 0x00afd940);
  uint8_t* arena = CL_GLOBAL_PTR(uint8_t, g_AlgArenaBuf, 0x00afdb40);
  uint32_t& cur_h = CL_GLOBAL_VAR(uint32_t, g_AlgCurPtr, 0x006029d4);

  if (slot_ptrs[idx] != 0U) {
    return cl_ptr32_decode<void>(slot_ptrs[idx]);
  }
  if (idx != 0) {
    const char* path = kAlgPaths[idx];
    uint8_t* cur = cl_ptr32_decode<uint8_t>(cur_h);
    slot_ptrs[idx] = cl_ptr32_encode(cur);
    const int32_t sz = CL_VfsReadFile(path, cur);
    cur_h = cl_ptr32_encode(cur + ((static_cast<uint32_t>(sz) + 3U) & 0xfffffffcU));
    uint32_t rel = 0U;
    memcpy(&rel, cur + 0x0c, 4);
    cpc_reloc_write(cur + 0x0c, cur + rel);
    uint16_t cnt = 0U;
    memcpy(&cnt, cur + 10, 2);
    uint32_t k = 0U;
    uint32_t rem = cnt;
    do {
      uint32_t r = 0U;
      memcpy(&r, cur + 0x10 + k * 4U, 4);
      cpc_reloc_write(cur + 0x10 + k * 4U, cur + r);
      ++k;
      --rem;
    } while (rem != 0U);
    return cur;
  }

  memset(slot_ptrs, 0, 0x80U * 4U);
  cur_h = cl_ptr32_encode(arena);
  uint32_t& p00_h = menu_slot_ref<uint32_t>(0x00ad62b8U);
  if (p00_h == 0U) {
    p00_h = cl_ptr32_encode(arena);
    const int32_t sz = CL_VfsReadFile(kAlgPaths[0], arena);
    cur_h = cl_ptr32_encode(arena + ((static_cast<uint32_t>(sz) + 3U) & 0xfffffffcU));
    arena[3] = 0U;
    for (int off = 0x14; off <= 0x38; off += 4) {
      uint32_t rel = 0U;
      memcpy(&rel, arena + off, 4);
      cpc_reloc_write(arena + off, arena + rel);
    }
    float* pf = reinterpret_cast<float*>(cpc_reloc_read(arena + 0x14));
    uint16_t cnt = 0U;
    memcpy(&cnt, arena + 8, 2);
    uint32_t rem = cnt;
    do {
      const float f0 = pf[0];
      const float f1 = pf[1];
      if (f1 < 0.0f) {
        const float nf0 = -((f1 + f1) / ((f0 + 1.0f) * f0));
        pf[0] = nf0;
        pf[1] = -(nf0 * f0);
        pf[2] = pf[2] / (f0 + f0);
      }
      pf += 4;
      --rem;
    } while (rem != 0U);
  }
  return nullptr;
}

// ============================================================================
// Camera, Fog & Stage-Tile Rendering (0x004e3xxx .. 0x004faxxx)
// ============================================================================

// 0x004e33e0 FUN_004e33e0 (CL_Stage_BuildVisCone)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Stage_BuildVisCone(uint8_t* out_grid, float range, float yaw, float half_fov) {
  const float c = std::cos(yaw);
  const float s = std::sin(yaw);
  const float cos_thresh = 1.0f - half_fov * 0.31830987f;
  int32_t idx = 0;
  for (int32_t row = 0; row < 0xd; ++row) {
    const int32_t dz = row - 6;
    for (int32_t col = 0; col < 0xd; ++col) {
      const int32_t dx = col - 6;
      bool visible = false;
      if (dx == 0 && dz == 0) {
        visible = true;
      } else {
        for (uint32_t u4 = 0; u4 < 4U && !visible; ++u4) {
          for (uint32_t u3 = 0; u3 < 4U && !visible; ++u3) {
            const float px = static_cast<float>(dx) * 128.0f
                + static_cast<float>(u4 & 1U) * 128.0f
                - static_cast<float>(u3 & 1U) * 128.0f;
            const float pz = static_cast<float>(dz) * 128.0f
                + static_cast<float>((u4 >> 1U) & 1U) * 128.0f
                - static_cast<float>((u3 >> 1U) & 1U) * 128.0f;
            const float dist = std::sqrt(px * px + pz * pz);
            if (dist < 0.0001f ||
                (dist <= range && ((px / dist) * c + (pz / dist) * s >= cos_thresh))) {
              visible = true;
            }
          }
        }
      }
      if (visible) {
        out_grid[idx] = static_cast<uint8_t>(static_cast<int8_t>(dx));
        out_grid[idx + 1] = static_cast<uint8_t>(static_cast<int8_t>(dz));
        idx += 2;
      }
    }
  }
  out_grid[idx] = 0x10U;
}

// 0x00543b80 FUN_00543b80 (CL_Scene_CopyClearColor)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Scene_CopyClearColor(const float* rgb3) {
  extern void CL_CDECL CL_Vec3_Copy(uint32_t* dst, const uint32_t* src);
  uint32_t* dst = CL_GLOBAL_PTR(uint32_t, g_SceneClearRgb_01b4e568, 0x01b4e568);
  if (rgb3) {
    CL_Vec3_Copy(dst, reinterpret_cast<const uint32_t*>(rgb3));
  }
}

// 0x004fac70 FUN_004fac70 (CL_Scene_SetClearColorRgb)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Scene_SetClearColorRgb(uint8_t r, uint8_t g, uint8_t b) {
  const float rgb[3] = { static_cast<float>(r), static_cast<float>(g), static_cast<float>(b) };
  CL_Scene_CopyClearColor(rgb);
}

// 0x004ecbd0 FUN_004ecbd0 (CL_Scene_ResetClearStub)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Scene_ResetClearStub(int32_t /*stage_id*/) {
  CL_Scene_SetClearColorRgb(0U, 0U, 0U);
  return 0U;
}

// 0x004e3330 FUN_004e3330 (CL_Stage_InitCamVisGrid)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Stage_InitCamVisGrid(void) {
  const uint8_t* mc = reinterpret_cast<const uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_MissionConfigWork, 0x00ad9b30));
  CL_Scene_ResetClearStub(static_cast<int32_t>(mc[0x10]));
  float yaw = 1.5707964f;
  uint32_t* ptrs = CL_GLOBAL_PTR(uint32_t, g_CombatCamVisPtrs, 0x00a5d6f0);
  uint8_t* grid  = CL_GLOBAL_PTR(uint8_t, g_CombatCamVisGrid, 0x00a5dff0);
  for (int i = 0; i < 16; ++i) {
    CL_Stage_BuildVisCone(grid + i * 0x80U, 385.0f, yaw, 1.6022123f);
    ptrs[i] = cl_ptr32_encode(grid + i * 0x80U);
    yaw -= 0.3926991f;
    if (yaw > 3.1415927f) {
      yaw -= 6.2831855f;
    } else if (yaw < -3.1415927f) {
      yaw += 6.2831855f;
    }
  }
}

// 0x004e3b30 FUN_004e3b30 (CL_Stage_ResetTileVisibility)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Stage_ResetTileVisibility(void) {
  uint8_t* st_base = reinterpret_cast<uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_StageDataArray, 0x00aded38));
  for (int s = 0; s < 2; ++s) {
    uint8_t* st = st_base + s * 0xb8f0;
    uint16_t zero16 = 0U;
    memcpy(st + 0xa418, &zero16, 2);
    for (int t = 0; t < 0x100; ++t) {
      uint8_t* tile = st + 4 + t * 0xa0;
      tile[0x51] = 0U;
      tile[0x52] = 4U;
      for (int c = 0; c < 6; ++c) {
        memset(tile + 0x58 + c * 12, 0, 12);
      }
    }
  }
}

// 0x004e3b90 FUN_004e3b90 (CL_Stage_ClearActorGridLists)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Stage_ClearActorGridLists(void) {
  uint8_t* st = cur_stage_ptr();
  for (int t = 0; t < 0x100; ++t) {
    st[t * 0xa0 + 0x55] = 0U;
    st[t * 0xa0 + 0x56] = 4U;
  }
  const uint16_t z = 0U;
  memcpy(st + 0xa418, &z, 2);
}

// 0x004e3bd0 FUN_004e3bd0 (CL_Stage_BindActorSlot)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Stage_BindActorSlot(uint8_t* actor, const float* pos) {
  uint32_t cur_tile_h = 0U;
  memcpy(&cur_tile_h, actor + 0x18, 4);
  if (cur_tile_h != 0U) return;

  const uint8_t cat = actor[0x1c];
  const float off_grid = static_cast<float>(1024);
  const int16_t ix16 = static_cast<int16_t>(pos[0] + off_grid);
  const int16_t iz16 = static_cast<int16_t>(pos[2] + off_grid);
  int32_t tx = static_cast<int32_t>(ix16) >> 7;
  int32_t tz = static_cast<int32_t>(iz16) >> 7;
  if (tx < 0) tx = 0; else if (tx > 15) tx = 15;
  if (tz < 0) tz = 0; else if (tz > 15) tz = 15;
  const int32_t cell = (tz << 4) + tx;
  uint8_t* st = cur_stage_ptr();
  uint8_t* tile_hdr = st + cell * 0xa0 + 4;

  const uint8_t quad = static_cast<uint8_t>(
      ((static_cast<int32_t>(static_cast<int8_t>(iz16 & 0xff)) >> 5) & 2) |
      ((static_cast<int32_t>(static_cast<int8_t>(ix16 & 0xff)) >> 6) & 1));
  const uint32_t tile_h = cl_ptr32_encode(tile_hdr);
  memcpy(actor + 0x18, &tile_h, 4);
  actor[0x1d] = quad;

  if (tile_hdr[0x51] == 0U) {
    tile_hdr[0x51] = 1U;
    int16_t st_n = 0;
    memcpy(&st_n, st + 0xa418, 2);
    memcpy(st + 0xa004 + static_cast<int32_t>(st_n) * 4, &tile_h, 4);
    ++st_n;
    memcpy(st + 0xa418, &st_n, 2);
  }

  uint8_t* cat_slot = tile_hdr + 0x58 + static_cast<uint32_t>(cat) * 12U;
  uint32_t tail_h = 0U;
  memcpy(&tail_h, cat_slot + 4, 4);
  const uint32_t act_h = cl_ptr32_encode(actor);
  const uint32_t zero = 0U;
  if (tail_h != 0U) {
    uint8_t* tail = cl_ptr32_decode<uint8_t>(tail_h);
    memcpy(actor + 0x10, &tail_h, 4);
    memcpy(tail + 0x14, &act_h, 4);
    memcpy(cat_slot + 4, &act_h, 4);
  } else {
    memcpy(cat_slot + 4, &act_h, 4);
    memcpy(cat_slot + 0, &act_h, 4);
    memcpy(actor + 0x10, &zero, 4);
  }
  memcpy(actor + 0x14, &zero, 4);
  uint32_t cnt = 0U;
  memcpy(&cnt, cat_slot + 8, 4);
  ++cnt;
  memcpy(cat_slot + 8, &cnt, 4);
}

// 0x004e3cb0 FUN_004e3cb0 (CL_Stage_UnbindActorSlot)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Stage_UnbindActorSlot(uint8_t* actor) {
  uint32_t tile_h = 0U;
  memcpy(&tile_h, actor + 0x18, 4);
  if (tile_h == 0U) return;
  uint8_t* tile_hdr = cl_ptr32_decode<uint8_t>(tile_h);

  const uint8_t cat = actor[0x1c];
  uint32_t prev_h = 0U, next_h = 0U;
  memcpy(&prev_h, actor + 0x10, 4);
  memcpy(&next_h, actor + 0x14, 4);
  const uint32_t zero = 0U;
  memcpy(actor + 0x18, &zero, 4);

  uint8_t* cat_slot = tile_hdr + 0x58 + static_cast<uint32_t>(cat) * 12U;
  if (next_h != 0U) {
    uint8_t* next_p = cl_ptr32_decode<uint8_t>(next_h);
    if (prev_h != 0U) {
      uint8_t* prev_p = cl_ptr32_decode<uint8_t>(prev_h);
      memcpy(prev_p + 0x14, &next_h, 4);
      memcpy(next_p + 0x10, &prev_h, 4);
    } else {
      memcpy(cat_slot + 0, &next_h, 4);
      memcpy(next_p + 0x10, &zero, 4);
    }
  } else if (prev_h != 0U) {
    uint8_t* prev_p = cl_ptr32_decode<uint8_t>(prev_h);
    memcpy(cat_slot + 4, &prev_h, 4);
    memcpy(prev_p + 0x14, &zero, 4);
  } else {
    memcpy(cat_slot + 4, &zero, 4);
    memcpy(cat_slot + 0, &zero, 4);
  }

  uint32_t cnt = 0U;
  memcpy(&cnt, cat_slot + 8, 4);
  --cnt;
  memcpy(cat_slot + 8, &cnt, 4);
  memcpy(actor + 0x14, &zero, 4);
  memcpy(actor + 0x10, &zero, 4);
}

// 0x00502910 FUN_00502910 (CL_ActorList_Append)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_ActorList_Append(uint8_t* actor) {
  const uint32_t act_h = cl_ptr32_encode(actor);
  uint32_t& iter_h = menu_slot_ref<uint32_t>(0x00ad6168U);
  if (iter_h == 0U) {
    iter_h = act_h;
  }
  uint32_t& tail_h = menu_slot_ref<uint32_t>(0x00ad6164U);
  const uint32_t zero = 0U;
  if (tail_h != 0U) {
    uint8_t* tail = cl_ptr32_decode<uint8_t>(tail_h);
    memcpy(actor + 0x08, &tail_h, 4);
    memcpy(tail + 0x0c, &act_h, 4);
    memcpy(actor + 0x0c, &zero, 4);
  } else {
    menu_slot_ref<uint32_t>(0x00ad6160U) = act_h;
    memcpy(actor + 0x08, &zero, 4);
    memcpy(actor + 0x0c, &zero, 4);
  }
  menu_slot_ref<uint16_t>(0x00ad61b4U) = static_cast<uint16_t>(menu_slot_ref<uint16_t>(0x00ad61b4U) + 1U);
  tail_h = act_h;
}

// 0x004ef7b0 FUN_004ef7b0 (CL_Cpc_SanitizeMotionFrames)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Cpc_SanitizeMotionFrames(uint8_t* actor) {
  if (actor[0x71f] == 0U) return;
  const int32_t track_cnt = static_cast<int32_t>(actor[0x71f]);
  const uint32_t node_cnt = static_cast<uint32_t>(actor[0x71c]);
  uint32_t* bone_arr = reinterpret_cast<uint32_t*>(actor + 0x2e4);
  for (int32_t t = 0; t < track_cnt; ++t) {
    uint32_t clip_idx = static_cast<uint32_t>(t) << 8U;
    for (;;) {
      const uint32_t bank = clip_idx >> 8U;
      if (bank >= 4U) break;
      uint8_t* bank_base = cl_ptr32_decode<uint8_t>(*reinterpret_cast<const uint32_t*>(actor + 0x704 + bank * 4U));
      if (!bank_base) break; // 0x4ef7f8: cmpl $0x0,(%eax,%edi,1); je 0x4ef952
      const uint32_t off0 = *reinterpret_cast<const uint32_t*>(bank_base + (clip_idx & 0xffU) * 4U);
      if (off0 == 0U) break;
      const uint32_t next_idx = clip_idx + 1U;
      const uint32_t bank1 = next_idx >> 8U;
      uint8_t* bank1_base = (bank1 < 4U) ? cl_ptr32_decode<uint8_t>(
          *reinterpret_cast<const uint32_t*>(actor + 0x704 + bank1 * 4U)) : nullptr;
      const uint32_t off1 = bank1_base ? *reinterpret_cast<const uint32_t*>(bank1_base + (next_idx & 0xffU) * 4U) : 0U;
      uint8_t* clip_bases[2] = { bank_base + off0, bank1_base ? (bank1_base + off1) : nullptr };
      uint32_t layer_idx[2] = { 0U, 0U };
      for (uint32_t n = 0; n < node_cnt; ++n) {
        uint8_t* bn = cl_ptr32_decode<uint8_t>(bone_arr[n]);
        const uint8_t layer = bn[0x980];
        if (layer == 0xffU || layer >= 2U) continue;
        uint8_t* cb = clip_bases[layer];
        const uint32_t ch_off = *reinterpret_cast<const uint32_t*>(cb + 0x10U + layer_idx[layer] * 4U);
        uint16_t* counts = reinterpret_cast<uint16_t*>(cb + 0x10U + ch_off);
        uint32_t* fptr = reinterpret_cast<uint32_t*>(counts + 8);
        for (int32_t pass = 0; pass < 2; ++pass) {
          const uint16_t nframes = counts[pass];
          for (uint16_t f = 0; f < nframes; ++f) {
            for (int32_t k = 0; k < 16; ++k) {
              const uint32_t v = fptr[k];
              if (v != 0xcdcdcdcdU && (v == 0x7f800000U || v == 0xff800000U)) {
                fptr[k] = v & 0xbfffffffU;
              }
            }
            fptr += 16;
          }
        }
        layer_idx[layer] += 1U;
      }
      clip_idx = next_idx;
    }
  }
}

// 0x004edc80 FUN_004edc80 (CL_Actor_BindCpcModels)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Actor_BindCpcModels(uint8_t* actor, int16_t slot_id) {
  uint8_t* cpc_slot = reinterpret_cast<uint8_t*>(
      CL_Cpc_GetSlot(static_cast<int32_t>(static_cast<uint16_t>(slot_id))));
  uint8_t* buf = cpc_reloc_read(cpc_slot + 0x04);
  uint16_t f10 = 0U;
  memcpy(&f10, cpc_slot + 0x0a, 2);
  if (!buf || f10 != 1U) return; // 0x4edcaf: test %edx,%edx; je 0x4edf8d

  uint32_t n4 = 0U, n8 = 0U;
  memcpy(&n4, buf + 0x04, 4);
  memcpy(&n8, buf + 0x08, 4);
  uint8_t* p10 = cpc_reloc_read(buf + 0x10);
  uint8_t* p14 = cpc_reloc_read(buf + 0x14);

  uint32_t cpc_p4[4] = { 0U, 0U, 0U, 0U };
  for (uint32_t i = 0; i < n4 && i < 4U; ++i) {
    cpc_p4[i] = cl_ptr32_encode(cpc_reloc_read(buf + 0x18 + i * 4U));
  }

  for (uint32_t i = 0; i < n8 && i < 32U; ++i) {
    memcpy(actor + 0x1f88 + i * 4U, cpc_slot + 0x110 + i * 4U, 4);
    memcpy(actor + 0x2008 + i * 4U, cpc_slot + 0x190 + i * 4U, 4);
    memcpy(actor + 0x2088 + i * 4U, cpc_slot + 0x210 + i * 4U, 4);
  }

  uint32_t* bone_arr = reinterpret_cast<uint32_t*>(actor + 0x2e4);
  const int32_t node_cnt = CL_Cpc_BuildSkeletonNodes(bone_arr, p10);
  actor[0x71c] = static_cast<uint8_t>(node_cnt & 0xff);
  int32_t max_layer = 0;
  for (int32_t i = 0; i < node_cnt; ++i) {
    uint8_t* bn = cl_ptr32_decode<uint8_t>(bone_arr[i]);
    if (bn[0x980] != 0xffU) {
      const int32_t lv = static_cast<int32_t>(bn[0x980]);
      if (lv > max_layer) max_layer = lv;
    }
  }
  actor[0x717] = static_cast<uint8_t>(max_layer + 1);

  const uint8_t* desc = p10 + 0x10;
  const uint32_t one_f = 0x3f800000U;
  const uint32_t tint = 0x80808080U;
  for (int32_t i = 0; i < node_cnt; ++i) {
    uint8_t* bn = cl_ptr32_decode<uint8_t>(bone_arr[i]);
    if (!bn) break; // 0x4edda2: test %eax,%eax; je 0x4ede62
    bn[0x1d4] |= 0x78U;
    memcpy(bn + 0x1d0, &tint, 4);
    if (desc[0] != 0U) {
      memcpy(bn + 0x6e0, actor + 0x2008, 16);
      actor[0x71d] = static_cast<uint8_t>(actor[0x71d] + 1U);
    }
    memcpy(bn + 0x8d8, &one_f, 4);
    memcpy(bn + 0x8dc, &one_f, 4);
    memcpy(bn + 0x8e0, &one_f, 4);
    memcpy(bn + 0x8e4, &one_f, 4);
    desc += 0x20;
  }

  uint8_t* bn0 = cl_ptr32_decode<uint8_t>(bone_arr[0]);
  const uint32_t z = 0U;
  memcpy(bn0 + 0x8c8, &z, 4);
  memcpy(bn0 + 0x8cc, &z, 4);
  memcpy(bn0 + 0x8d0, &z, 4);
  memcpy(bn0 + 0x8d4, &one_f, 4);
  memcpy(bn0 + 0x8d8, &one_f, 4);
  memcpy(bn0 + 0x8dc, &one_f, 4);
  memcpy(bn0 + 0x8e0, &one_f, 4);
  memcpy(bn0 + 0x8e4, &one_f, 4);
  CL_Skeleton_ResetAll(bone_arr);

  int32_t n_tracks = 0;
  for (int i = 0; i < 4; ++i) {
    if (cpc_p4[i] == 0U) break;
    memcpy(actor + 0x704 + i * 4, &cpc_p4[i], 4);
    ++n_tracks;
  }
  actor[0x71f] = static_cast<uint8_t>(n_tracks);

  auto p14_off_ptr = [p14](uint32_t off) -> uint8_t* {
    uint32_t rel = 0U;
    memcpy(&rel, p14 + off, 4);
    return p14 + rel;
  };
  cpc_reloc_write(actor + 0x724, p14_off_ptr(0x10U));
  cpc_reloc_write(actor + 0x728, p14_off_ptr(0x14U));
  cpc_reloc_write(actor + 0x72c, p14_off_ptr(0x18U));
  cpc_reloc_write(actor + 0x730, p14_off_ptr(0x1cU));
  cpc_reloc_write(actor + 0x73c, p14_off_ptr(0x00U));
  cpc_reloc_write(actor + 0x734, p14_off_ptr(0x04U));
  cpc_reloc_write(actor + 0x738, p14_off_ptr(0x08U));
  memcpy(actor + 0x900, &tint, 4);

  for (int32_t i = 0; i < node_cnt; ++i) {
    uint8_t* bn = cl_ptr32_decode<uint8_t>(bone_arr[i]);
    bn[0x1d6] = static_cast<uint8_t>(i + 2);
  }
  memcpy(actor + 0x760, &one_f, 4);
  memcpy(actor + 0x764, &one_f, 4);
  memcpy(actor + 0x768, &one_f, 4);
  memcpy(actor + 0x76c, &one_f, 4);
  CL_Cpc_SanitizeMotionFrames(actor);
}

// 0x004e9160 FUN_004e9160 (CL_Actor_ComputeLod)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Actor_ComputeLod(int32_t dist_i, uint32_t cur_lod) {
  static const float kLodThresh[3] = { 2.0f, 5.0f, 10.0f };
  uint8_t* cam = active_cam_ptr();
  float cam_s = 1.0f;
  if (cam) memcpy(&cam_s, cam + 0x08, 4);
  const float d = static_cast<float>(dist_i) / cam_s;
  if (d < kLodThresh[0] + 0.2f) {
    return (d > kLodThresh[0] - 0.2f) ? cur_lod : 0U;
  }
  if (d < kLodThresh[1] + 0.2f) {
    return (d > kLodThresh[1] - 0.2f) ? cur_lod : 1U;
  }
  if (d < kLodThresh[2] + 0.2f) {
    return (d > kLodThresh[2] - 0.2f) ? cur_lod : 2U;
  }
  return 3U;
}

// 0x00597a30 actor distance-fade flag table (256 signed bytes: <0 disables distance fade)
static const int8_t kActorDistFadeFlags_00597a30[256] = {
    -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,
    -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,   -1,
     0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
     0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
     0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
     0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
     0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
     0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,
    -1,   -1,   -1, -128,   -1,   -1,   -1, -128,   -1,   -1,   -1, -128,   -1,   -1,   -1, -128,
    -1,   -1,   -1, -128,   96,   40,   32, -128, -128,   40,   32, -128,   48, -128,   80, -128,
    48,   80, -128, -128,   48, -128,   80, -128,   48,   80, -128, -128, -112,   96,   48, -128,
   -96,   40,   32, -128,   64,  -64,   96, -128,   64,   96,  -64, -128,  -64,   40,   32, -128,
    -1,   -1,   -1, -128,   -1,   -1,   -1, -128,   -1,   -1,   -1, -128,   -1,   -1,   -1, -128,
    -1,   -1,   -1, -128,   -1,   -1,   -1, -128,   -1,   -1,   -1, -128,   -1,   -1,   -1, -128,
    -1,   -1,   -1, -128,   64,  -64,   96, -128,   64,   96,  -64, -128,  -80,  112,   64, -128,
    48,   96, -128, -128,   64,  112,  -96, -128,   96,   40,   32, -128,   -1,   -1,   -1, -128,
};

// 0x004e8f60 FUN_004e8f60 (CL_Actor_UpdateOpacityByDist)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Actor_UpdateOpacityByDist(uint8_t* actor) {
  uint16_t sid = 0U;
  memcpy(&sid, actor + 0x1ce, 2);
  if (sid >= 0x100U || kActorDistFadeFlags_00597a30[sid] < 0) {
    actor[0x902] = 0x80U;
    return;
  }
  uint32_t desc_h = 0U;
  memcpy(&desc_h, actor + 0x1dc8, 4);
  const uint8_t* desc = cl_ptr32_decode<const uint8_t>(desc_h);
  const uint8_t* cam = cl_ptr32_decode<const uint8_t>(
      CL_GLOBAL_VAR(uint32_t, g_ActiveCameraPtr, 0x00ad6408));
  int32_t dist_i = 0;
  float desc_r = 0.0f;
  float cam_scale = 1.0f;
  memcpy(&dist_i, actor + 0x8fc, 4);
  memcpy(&desc_r, desc + 0x9c, 4);
  memcpy(&cam_scale, cam + 0x08, 4);
  const float ratio = (static_cast<float>(dist_i) - desc_r * 16.0f) / cam_scale;
  uint16_t f1e46 = 0U;
  memcpy(&f1e46, actor + 0x1e46, 2);
  if (ratio < 0.30000001f && actor[0x902] != 0U) {
    f1e46 = static_cast<uint16_t>((f1e46 & 0xfff7U) | 4U);
    memcpy(actor + 0x1e46, &f1e46, 2);
  }
  if (ratio > 0.40000001f && actor[0x902] != 0x80U) {
    f1e46 = static_cast<uint16_t>((f1e46 & 0xfffbU) | 8U);
    memcpy(actor + 0x1e46, &f1e46, 2);
  }
  if ((f1e46 & 8U) != 0U) {
    if (actor[0x902] < 0x70U) {
      actor[0x902] = static_cast<uint8_t>(actor[0x902] + 0x10U);
    } else {
      actor[0x902] = 0x80U;
      f1e46 = static_cast<uint16_t>(f1e46 & 0xfff3U);
      memcpy(actor + 0x1e46, &f1e46, 2);
    }
  }
  if ((f1e46 & 4U) != 0U) {
    if (actor[0x902] > 0x10U) {
      actor[0x902] = static_cast<uint8_t>(actor[0x902] - 0x10U);
    } else {
      actor[0x902] = 0U;
      f1e46 = static_cast<uint16_t>(f1e46 & 0xfff3U);
      memcpy(actor + 0x1e46, &f1e46, 2);
    }
  }
}

// 0x004e8dc0 FUN_004e8dc0 (CL_Actor_PushRenderQueue)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Actor_PushRenderQueue(uint8_t* actor, int32_t pass_flag, int32_t /*unused*/) {
  const int32_t buf_idx = static_cast<int32_t>(CL_GLOBAL_VAR(uint32_t, g_GpuActiveBufIdx, 0x00ad9d30));
  uint32_t* q = CL_GetDrawQueue2(buf_idx, pass_flag);
  const int32_t q_flag = ((actor[0x1e47] & 1U) != 0U) ? 1 : pass_flag;
  int32_t dist_i = 0;
  memcpy(&dist_i, actor + 0x8fc, 4);
  const uint32_t lod = CL_Actor_ComputeLod(dist_i, static_cast<uint32_t>(actor[0x90d]));
  actor[0x90d] = static_cast<uint8_t>(lod & 0xffU);
  if (q && q[3] != 0U) {
    uint32_t* arr = cl_ptr32_decode<uint32_t>(q[3]);
    if (arr) {
      arr[q[0]] = cl_ptr32_encode(actor);
      q[0] += 1U;
    }
  }
  const uint8_t n_bones = actor[0x71c];
  for (uint8_t bi = 0; bi < n_bones; ++bi) {
    uint32_t bh = 0U;
    memcpy(&bh, actor + 0x2e4 + static_cast<size_t>(bi) * 4U, 4);
    uint8_t* bn = cl_ptr32_decode<uint8_t>(bh);
    uint32_t has_mdl = 0U;
    memcpy(&has_mdl, bn + 0x6e0, 4);
    if (has_mdl != 0U) {
      bn[0x1de] = static_cast<uint8_t>(q_flag & 0xff);
      bn[0x1dd] = static_cast<uint8_t>(lod & 0xffU);
    }
  }
  return 1U;
}

// 0x004fc5d0 FUN_004fc5d0 (CL_Actor_ProcessVisible)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Actor_ProcessVisible(uint8_t* actor) {
  uint32_t phase = CL_GLOBAL_VAR(uint32_t, g_GameUpdatePhase, 0x00acad58);
  if (phase == 0U || phase == 1U) {
    CL_GLOBAL_VAR(uint8_t, g_ActorMirrorByte, 0x00afc1d8) = actor[0x1e13];
    CL_Actor_UpdateDynamicLighting(actor);
    CL_Actor_UpdateOpacityByDist(actor);
    const int32_t alpha_prod =
        static_cast<int32_t>(actor[0x902]) *
        static_cast<int32_t>(actor[0x901]) *
        static_cast<int32_t>(actor[0x900]);
    actor[0x903] = static_cast<uint8_t>((alpha_prod >> 14) & 0xff);

    CL_BoneNode_ComputeRenderMatFast(
        actor + 0x740U, static_cast<uintptr_t>(actor[0x1e13]), actor + 0x1ae0U);
    if (actor[0x90c] == 0U) {
      int32_t dist_i = 0;
      memcpy(&dist_i, actor + 0x8fcU, 4U);
      if (dist_i > 0) {
        CL_Actor_UpdateBoneMatrices(actor);
        return;
      }
      actor[0x90c] = 0xffU;
    }
    CL_BoneNode_ComputeRenderMatFast(
        actor + 0x1110U, reinterpret_cast<uintptr_t>(actor + 0x740U), actor + 0x1ae0U);
    uint32_t bone0_h = 0U;
    memcpy(&bone0_h, actor + 0x2e4U, 4U);
    CL_BoneTree_UpdateRenderFast(
        cl_ptr32_decode<void>(bone0_h), actor + 0x1110U, actor + 0x1ae0U);
    phase = CL_GLOBAL_VAR(uint32_t, g_GameUpdatePhase, 0x00acad58);
    if (phase == 1U) {
      const int32_t is_alpha = (actor[0x903] == 0x80U && (actor[0x1e47] & 2U) == 0U) ? 0 : 1;
      CL_Actor_PushRenderQueue(actor, is_alpha, 0);
      CL_ShadowQueue_PushActor(actor);
      phase = CL_GLOBAL_VAR(uint32_t, g_GameUpdatePhase, 0x00acad58);
    }
  }
  if (phase == 0U || phase == 1U) {
    uint32_t cb_holder_h = 0U;
    memcpy(&cb_holder_h, actor + 0x1e54U, 4U);
    if (cb_holder_h != 0U) { // 0x4fc6db: test %eax,%eax; je 0x4fc6ef
      uint32_t fn_h = 0U;
      memcpy(&fn_h, cl_ptr32_decode<const uint8_t>(cb_holder_h), 4U);
      if (fn_h != 0U) { // 0x4fc6e1: test %eax,%eax; je 0x4fc6ef
        typedef void (CL_CDECL *ActorHookFn)(void*, int32_t, int32_t);
        reinterpret_cast<ActorHookFn>(resolve_stage_callback(fn_h, "actor+0x1e54->+0", actor[0x1d0]))(actor, 0, 0);
      }
    }
  }
}

// 0x004fc360 FUN_004fc360 (CL_Stage_ProcessVisibleActors)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Stage_ProcessVisibleActors(void) {
  uint8_t* st = cur_stage_ptr();
  int16_t n_vis = 0;
  memcpy(&n_vis, st + 0xa418, 2);
  if (CL_GLOBAL_VAR(uint32_t, g_GameUpdatePhase, 0x00acad58) == 2U) return;
  if (n_vis == 0) return;
  for (int32_t ti = static_cast<int32_t>(n_vis) - 1; ti >= 0; --ti) {
    st = cur_stage_ptr();
    uint32_t tile_h = 0U;
    memcpy(&tile_h, st + 0xa004 + ti * 4, 4);
    uint8_t* tile_hdr = cl_ptr32_decode<uint8_t>(tile_h);
    const uint8_t vis = tile_hdr[0x52];
    for (int cat = 1; cat >= 0; --cat) {
      uint8_t* cat_slot = tile_hdr + 0x58 + cat * 12;
      uint32_t cnt = 0U, cur_h = 0U;
      memcpy(&cnt, cat_slot + 8, 4);
      memcpy(&cur_h, cat_slot + 0, 4);
      uint8_t* act = cl_ptr32_decode<uint8_t>(cur_h);
      for (uint32_t i = 0; i < cnt; ++i) {
        if (act[0x1e] == 0U) {
          float* pos750 = reinterpret_cast<float*>(act + 0x750U);
          const float* off214 = reinterpret_cast<const float*>(act + 0x214U);
          if (vis == 0U) {
            CL_Vec4_AddProxy(pos750, pos750, off214);
            act[0x1e44] = 1U;
            if (act[0x1df6] == 1U) {
              CL_StageDoor_TickAnimated(act);
            } else {
              CL_Actor_ProcessVisible(act);
            }
            CL_Vec4_SubProxy(pos750, pos750, off214);
          } else if (vis == 1U || vis == 2U) {
            act[0x1e44] = 1U;
            CL_Vec4_AddProxy(pos750, pos750, off214);
            CL_StageDoor_TickAnimated(act);
            CL_Vec4_SubProxy(pos750, pos750, off214);
          } else if (vis == 3U) {
            act[0x1e44] = 0U;
            if (act[0x1df6] == 1U || act[0x1e15] != 0U) {
              CL_Vec4_AddProxy(pos750, pos750, off214);
              CL_StageDoor_TickAnimated(act);
              CL_Vec4_SubProxy(pos750, pos750, off214);
            } else {
              CL_Actor_UpdateBoneMatrices(act);
            }
          } else {
            act[0x1e44] = 0U;
            if (act[0x1e15] != 0U) {
              CL_StageDoor_TickAnimated(act);
            } else {
              CL_Actor_UpdateBoneMatrices(act);
            }
          }
        }
        uint32_t next_h = 0U;
        memcpy(&next_h, act + 0x14, 4);
        act = cl_ptr32_decode<uint8_t>(next_h);
      }
    }
  }
}

// 0x004e3db0 FUN_004e3db0 (CL_Stage_ResetActiveCamera)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Stage_ResetActiveCamera(void) {
  cam_ctrl_ptr();
  CL_GLOBAL_VAR(uint32_t, g_ActiveCameraPtr, 0x00ad6408) =
      CL_GLOBAL_VAR(uint32_t, g_CameraCtrlPtr, 0x005d63a8);
}

// 0x004e7880 FUN_004e7880 (CL_Particle_ResetPoolLinks)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Particle_ResetPoolLinks(void) {
  uint8_t* p = CL_GLOBAL_PTR(uint8_t, g_ParticleWorkBuf, 0x00a5ebd0);
  const uint16_t ffff = 0xffffU;
  for (int i = 0; i < 4; ++i) {
    memcpy(p + 0x26 + i * 0x20, &ffff, 2);
  }
}

// 0x004e77e0 FUN_004e77e0 (CL_CameraSlot_Alloc)
// @verified: emu_ab
// @vita: yes
extern "C" void* CL_CDECL CL_CameraSlot_Alloc(void) {
  uint8_t* p = CL_GLOBAL_PTR(uint8_t, g_ParticleWorkBuf, 0x00a5ebd0);
  int32_t free_cnt = 0;
  memcpy(&free_cnt, p + 0x98, 4);
  if (free_cnt < 1) return nullptr;
  const uint8_t idx = p[0x87 + free_cnt];
  --free_cnt;
  memcpy(p + 0x98, &free_cnt, 4);
  uint8_t* links = p + (0x00a63170U - 0x00a5ebd0U);
  links[idx * 2 + 0] = 0xffU;
  links[idx * 2 + 1] = 0xffU;
  uint8_t* slot = p + 0xa0 + static_cast<size_t>(idx) * 0x450U;
  const uint16_t idx16 = idx;
  const uint32_t z32 = 0U;
  memcpy(slot + 0x0a, &idx16, 2);
  slot[0x14] = 0U;
  memcpy(slot + 0x04, &z32, 4);
  return slot;
}

extern "C" void CL_CDECL CL_CameraSlot_Unlink(void* slot_ptr);

// 0x004e7840 FUN_004e7840 (CL_CameraSlot_Free)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_CameraSlot_Free(void* slot_ptr) {
  if (!slot_ptr) return; // 0x4e7845: test %esi,%esi; je 0x4e7877
  CL_CameraSlot_Unlink(slot_ptr);
  uint8_t* p = CL_GLOBAL_PTR(uint8_t, g_ParticleWorkBuf, 0x00a5ebd0);
  int32_t free_cnt = 0;
  memcpy(&free_cnt, p + 0x98, 4);
  if (free_cnt >= 0 && free_cnt < 16) {
    uint8_t* slot = reinterpret_cast<uint8_t*>(slot_ptr);
    p[0x88 + free_cnt] = slot[0x0a];
    ++free_cnt;
    memcpy(p + 0x98, &free_cnt, 4);
    const uint32_t z32 = 0U;
    const uint16_t ffff = 0xffffU;
    memcpy(slot + 0x04, &z32, 4);
    memcpy(slot + 0x0a, &ffff, 2);
  }
}

// 0x004e76c0 FUN_004e76c0 (CL_CameraSlot_Unlink)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_CameraSlot_Unlink(void* slot_ptr) {
  uint8_t* p = CL_GLOBAL_PTR(uint8_t, g_ParticleWorkBuf, 0x00a5ebd0);
  uint8_t* links = p + (0x00a63170U - 0x00a5ebd0U);
  uint16_t slot_id = 0U;
  memcpy(&slot_id, reinterpret_cast<uint8_t*>(slot_ptr) + 10, 2);
  if (slot_id >= 0x10U) return;
  int16_t cur = 0;
  memcpy(&cur, p, 2);
  if (cur == static_cast<int16_t>(slot_id)) {
    uint32_t f4 = 0U;
    memcpy(&f4, p + 4, 4);
    if (f4 == 1U) CL_FxBlur_EnqueueParams(0x28, 0x80, 0);
    const int16_t next = static_cast<int8_t>(links[slot_id * 2]);
    memcpy(p, &next, 2);
    links[slot_id * 2 + 1] = 0xffU;
  }
  const int8_t prev = static_cast<int8_t>(links[slot_id * 2 + 1]);
  const int8_t next = static_cast<int8_t>(links[slot_id * 2]);
  if (prev >= 0) links[prev * 2] = static_cast<uint8_t>(next);
  if (next >= 0) links[next * 2 + 1] = static_cast<uint8_t>(prev);
}

// 0x004e7650 FUN_004e7650 (CL_CameraSlot_Activate)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_CameraSlot_Activate(void* slot_ptr) {
  if (!slot_ptr) return; // 0x4e7656: test %esi,%esi; je 0x4e76bd
  uint8_t* p = CL_GLOBAL_PTR(uint8_t, g_ParticleWorkBuf, 0x00a5ebd0);
  uint8_t* links = p + (0x00a63170U - 0x00a5ebd0U);
  uint16_t slot_id = 0U;
  memcpy(&slot_id, reinterpret_cast<uint8_t*>(slot_ptr) + 10, 2);
  int16_t cur = 0;
  memcpy(&cur, p, 2);
  if (cur != static_cast<int16_t>(slot_id)) {
    uint32_t f4 = 0U;
    memcpy(&f4, p + 4, 4);
    if (f4 == 1U) CL_FxBlur_EnqueueParams(0x28, 0x80, 0);
    CL_CameraSlot_Unlink(slot_ptr);
    if (cur >= 0) {
      links[cur * 2 + 1] = static_cast<uint8_t>(slot_id);
    }
    links[slot_id * 2 + 0] = static_cast<uint8_t>(cur);
    links[slot_id * 2 + 1] = 0xffU;
    memcpy(p, &slot_id, 2);
  }
}

// 0x004e7750 FUN_004e7750 (CL_CameraSlot_Push)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_CameraSlot_Push(void* slot_ptr) {
  if (!slot_ptr) return; // 0x4e7769: test %esi,%esi; je 0x4e77da
  uint8_t* p = CL_GLOBAL_PTR(uint8_t, g_ParticleWorkBuf, 0x00a5ebd0);
  uint8_t* links = p + (0x00a63170U - 0x00a5ebd0U);
  int16_t cur = 0;
  memcpy(&cur, p, 2);
  if (cur < 0) {
    CL_CameraSlot_Activate(slot_ptr);
  }
  uint16_t slot_id = 0U;
  memcpy(&slot_id, reinterpret_cast<uint8_t*>(slot_ptr) + 10, 2);
  CL_CameraSlot_Unlink(slot_ptr);
  memcpy(&cur, p, 2);
  if (cur < 0) {
    memcpy(p, &slot_id, 2);
    links[slot_id * 2 + 0] = 0xffU;
    links[slot_id * 2 + 1] = 0xffU;
    return;
  }
  const uint8_t prev_next = links[cur * 2];
  links[slot_id * 2 + 0] = prev_next;
  links[slot_id * 2 + 1] = static_cast<uint8_t>(cur);
  if (static_cast<int8_t>(prev_next) >= 0) {
    links[prev_next * 2 + 1] = static_cast<uint8_t>(slot_id);
  }
  links[cur * 2] = static_cast<uint8_t>(slot_id);
}

// 0x004e7300 FUN_004e7300 (CL_CameraSlot_ResetAll)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_CameraSlot_ResetAll(void) {
  uint8_t* p = CL_GLOBAL_PTR(uint8_t, g_ParticleWorkBuf, 0x00a5ebd0);
  uint8_t* links = p + (0x00a63170U - 0x00a5ebd0U);
  for (int i = 0; i < 16; ++i) {
    uint8_t* slot = p + 0xa0 + i * 0x450;
    const uint32_t z32 = 0U;
    const uint16_t ffff = 0xffffU;
    memcpy(slot + 0x04, &z32, 4);
    memcpy(slot + 0x0a, &ffff, 2);
    p[0x88 + i] = static_cast<uint8_t>(i);
    links[i * 2 + 0] = 0xffU;
    links[i * 2 + 1] = 0xffU;
  }
  const int32_t free_cnt = 16;
  const uint16_t ffff = 0xffffU;
  const uint32_t z32 = 0U;
  memcpy(p + 0x98, &free_cnt, 4);
  memcpy(p + 0x00, &ffff, 2);
  memcpy(p + 0x04, &z32, 4);
  CL_Particle_ResetPoolLinks();
}

// 0x004fae50 FUN_004fae50 (CL_Camera_SetViewport)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Camera_SetViewport(
    float* out_screen_m, float* out_proj_m,
    float w, float h, float proj_scale,
    float sx, float sy,
    float ox, float oy,
    float z_min, float z_max,
    float zn, float zf) {
  if (out_screen_m) {
    CL_Mat4_Identity(out_screen_m);
    out_screen_m[0]  = proj_scale;
    out_screen_m[5]  = proj_scale;
    out_screen_m[10] = 0.0f;
    out_screen_m[15] = 0.0f;
    out_screen_m[14] = 1.0f;
    out_screen_m[11] = 1.0f;
    float s_mat[16];
    CL_Mat4_Identity(s_mat);
    s_mat[0]  = sx;
    s_mat[5]  = sy;
    s_mat[12] = ox;
    s_mat[13] = oy;
    s_mat[10] = ((z_max - z_min) * zn * zf) / (zf - zn);
    s_mat[14] = (z_min * zf - z_max * zn) / (zf - zn);
    CL_Mat4_MulRev(out_screen_m, s_mat, out_screen_m);
  }
  if (out_proj_m) {
    const float half_w = (w * 0.5f * zn) / proj_scale;
    const float half_h = (((h * 0.5f) / sy) * zn) / proj_scale;
    CL_Mat4_Identity(out_proj_m);
    out_proj_m[11] = 1.0f;
    out_proj_m[15] = 0.0f;
    out_proj_m[0]  = (zn + zn) / (half_w - -half_w);
    out_proj_m[5]  = (zn + zn) / (half_h - -half_h);
    out_proj_m[10] = (zn + zf) / (zf - zn);
    out_proj_m[14] = (zn * zf * -2.0f) / (zf - zn);
  }
  float* ui_proj = reinterpret_cast<float*>(CL_GLOBAL_PTR(uint32_t, g_MenuSlotData, 0x00ad2a38));
  CL_Mat4_Identity(ui_proj);
  const float uw = (zn * 256.0f) / proj_scale;
  const float uh = (zn * 224.0f) / proj_scale;
  ui_proj[11] = 1.0f;
  ui_proj[15] = 0.0f;
  ui_proj[0]  = (zn + zn) / (uw - -uw);
  ui_proj[5]  = (zn + zn) / (uh - -uh);
  ui_proj[10] = (zn + zf) / (zf - zn);
  ui_proj[14] = (zn * zf * -2.0f) / (zf - zn);
  CL_NoOp_00405ba0();
  float tmp_ui[16];
  CL_Mat4_Copy(tmp_ui, ui_proj);
}

// 0x004e7360 FUN_004e7360 (CL_Camera_SetupProjection)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Camera_SetupProjection(void* cam_ptr, float fov_scale) {
  uint8_t* cam = reinterpret_cast<uint8_t*>(cam_ptr);
  // 0x4e7361: flds 0xad9d34; fadds 0x5914dc (32.0f); call __ftol (0x57ce20)
  int32_t z_far_i = static_cast<int32_t>(
      CL_GLOBAL_VAR(float, g_DepthFadeFar, 0x00ad9d34) + static_cast<float>(0x20));
  if (static_cast<float>(z_far_i) > 1024.0f) {
    z_far_i = 1024;
  }
  const float z_clamp = (CL_GLOBAL_VAR(uint32_t, g_CameraNearClampMode, 0x005d635c) == 1U)
      ? 1024.0f
      : static_cast<float>(z_far_i);
  auto wr_f = [cam](int off, float v) { memcpy(cam + off, &v, 4); };
  wr_f(0x10, 0.0f);  wr_f(0x14, -11.0f); wr_f(0x18, 90.0f); wr_f(0x1c, 1.0f);
  wr_f(0x20, 0.0f);  wr_f(0x24, -11.0f); wr_f(0x28, 0.0f);  wr_f(0x2c, 1.0f);
  wr_f(0x30, 0.0f);  wr_f(0x34, 0.0f);   wr_f(0x38, 1.0f);  wr_f(0x3c, 1.0f);
  wr_f(0x40, 0.0f);  wr_f(0x44, 1.0f);   wr_f(0x48, 0.0f);  wr_f(0x4c, 1.0f);
  wr_f(0x50, 0.0f);  wr_f(0x54, 0.0f);   wr_f(0x58, 0.0f);  wr_f(0x5c, 1.0f);

  CL_Camera_SetViewport(
      reinterpret_cast<float*>(cam + 0x70),
      reinterpret_cast<float*>(cam + 0xb0),
      4095.0f, 4095.0f, fov_scale,
      1.0f, 1.166666f, 2048.0f, 2048.0f,
      33.0f, 65535.0f, 2.0f, 1024.0f);
  CL_Camera_SetViewport(
      nullptr,
      reinterpret_cast<float*>(cam + 0x170),
      4095.0f, 4095.0f, fov_scale,
      1.0f, 1.166666f, 2048.0f, 2048.0f,
      33.0f, 65535.0f, 7.0f, 1024.0f);
  wr_f(0x0c, 7.0f);
  wr_f(0x08, fov_scale);
  CL_Scene_SetProjection(
      (2.0f / fov_scale) * 512.0f,
      (2.0f / fov_scale) * -384.0f,
      2.0f, z_clamp);
  float* tmp_v = CL_GLOBAL_PTR(float, g_CameraViewMatTmp, 0x00a63190);
  CL_Scene_InvertMat4(tmp_v, reinterpret_cast<const float*>(cam + 0x70));
  CL_Mat4_MulRev(
      CL_GLOBAL_PTR(float, g_ViewProjCombined, 0x00a5eb90),
      CL_GLOBAL_PTR(float, g_ViewProjOnlyMat, 0x01b4e590),
      tmp_v);
}

// 0x004fade0 FUN_004fade0 (CL_Camera_FadeInit)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Camera_FadeInit(void* cam_ptr) {
  float* f = reinterpret_cast<float*>(cam_ptr);
  f[0] = 0.0f;  f[1] = 0.0f;  f[4] = 0.0f;
  f[5] = -11.0f; f[6] = 90.0f; f[7] = 1.0f;
  f[8] = 0.0f;  f[9] = -11.0f; f[10] = 0.0f; f[11] = 1.0f;
  f[12] = 0.0f; f[13] = 0.0f;  f[14] = 1.0f; f[15] = 1.0f;
  f[16] = 0.0f; f[17] = 1.0f;  f[18] = 0.0f; f[19] = 1.0f;
  f[20] = 0.0f; f[21] = 0.0f;  f[22] = 0.0f; f[23] = 1.0f;
  CL_Camera_SetupProjection(cam_ptr, 415.6922f);
}

// 0x004e74f0 FUN_004e74f0 (CL_Camera_ApplyAndBuildView)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Camera_ApplyAndBuildView(void* cam_ptr) {
  uint8_t* cam = reinterpret_cast<uint8_t*>(cam_ptr);
  const float zero_w1[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
  CL_Mat4_InvRigid(reinterpret_cast<float*>(cam + 0x1f0), reinterpret_cast<const float*>(cam + 0x1b0));
  float bx = 0.0f, bz = 0.0f;
  memcpy(&bx, cam + 0x1b8, 4);
  memcpy(&bz, cam + 0x1d8, 4);
  const float yaw = std::atan2(bx, bz);
  memcpy(cam + 0x10, cam + 0x220, 16);
  memcpy(cam + 0x220, zero_w1, 16);
  memcpy(cam + 0x54, &yaw, 4);

  CL_Mat4_MulRev(
      reinterpret_cast<float*>(cam + 0x0f0),
      reinterpret_cast<const float*>(cam + 0x070),
      reinterpret_cast<const float*>(cam + 0x1b0));
  CL_Mat4_MulRev(
      reinterpret_cast<float*>(cam + 0x130),
      reinterpret_cast<const float*>(cam + 0x0b0),
      reinterpret_cast<const float*>(cam + 0x1b0));
  CL_Mat4_MulRev(
      reinterpret_cast<float*>(menu_slot_base(0x00ad2a78U)),
      reinterpret_cast<const float*>(menu_slot_base(0x00ad2a38U)),
      reinterpret_cast<const float*>(cam + 0x1b0));
  CL_NoOp_00405ba0();
}

// 0x004e75c0 FUN_004e75c0 (CL_Camera_UpdateAll)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Camera_UpdateAll(void) {
  uint8_t* p = CL_GLOBAL_PTR(uint8_t, g_ParticleWorkBuf, 0x00a5ebd0);
  for (int i = 0; i < 16; ++i) {
    uint8_t* slot = p + 0xa0U + static_cast<size_t>(i) * 0x450U;
    if (static_cast<int8_t>(slot[0x0aU]) >= 0) {
      uint32_t cb_h = 0U;
      memcpy(&cb_h, slot + 0x04U, 4U);
      if (cb_h != 0U) { // 0x4e75cf: test %eax,%eax; je 0x4e75dc
        typedef void (CL_CDECL *CamSlotFn)(void*);
        reinterpret_cast<CamSlotFn>(cl_ptr32_decode<void>(cb_h))(slot);
      }
    }
  }
  int16_t cur = 0;
  memcpy(&cur, p, 2);
  if (cur < 0) {
    CL_Stage_ResetActiveCamera();
    return;
  }
  uint32_t slot_h = 0U;
  memcpy(&slot_h, p + 0xc0 + static_cast<size_t>(cur) * 0x450U, 4);
  CL_Camera_ApplyAndBuildView(cl_ptr32_decode<void>(slot_h));
  memcpy(&cur, p, 2);
  memcpy(&slot_h, p + 0xc0 + static_cast<size_t>(cur) * 0x450U, 4);
  CL_GLOBAL_VAR(uint32_t, g_ActiveCameraPtr, 0x00ad6408) = slot_h;
}

// 0x004e7640 FUN_004e7640 (CL_Camera_SetCutsceneFlag)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Camera_SetCutsceneFlag(uint32_t val) {
  uint8_t* p = CL_GLOBAL_PTR(uint8_t, g_ParticleWorkBuf, 0x00a5ebd0);
  memcpy(p + 0x04, &val, 4);
}

// 0x004e3dc0 FUN_004e3dc0 (CL_Stage_SetupCameraFadeObj)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Stage_SetupCameraFadeObj(void) {
  void* slot = CL_CameraSlot_Alloc();
  uint8_t* cam = cam_ctrl_ptr();
  if (!slot) return; // 0x4e3ddd: test %eax,%eax; je 0x4e3e10
  const uint32_t slot_h = cl_ptr32_encode(slot);
  memcpy(cam + 0x370, &slot_h, 4);
  const uint32_t sub_h = cl_ptr32_encode(cam + 0x140);
  memcpy(reinterpret_cast<uint8_t*>(slot) + 0x20, &sub_h, 4);
  CL_Camera_FadeInit(cam + 0x140);
  CL_CameraSlot_Push(slot);
}

// 0x004e3e20 FUN_004e3e20 (CL_Camera_Init)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Camera_Init(void) {
  uint8_t* cam = cam_ctrl_ptr();
  uint8_t* p0 = reinterpret_cast<uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_Player0Buf, 0x00ad9f28));
  const uint32_t p0_h = cl_ptr32_encode(p0);
  memcpy(cam + 0xd4, &p0_h, 4);
  memcpy(cam + 0x00, p0 + 0x750, 16);
  memcpy(cam + 0x10, cam + 0x00, 16);
  memcpy(cam + 0x20, cam + 0x00, 16);
  memset(cam + 0xa0, 0, 16);

  int16_t char_id = 0;
  memcpy(&char_id, p0 + 0x1ce, 2);
  int32_t preset_idx = 0;
  uint16_t dval = 0U;
  if (char_id == 0) {
    preset_idx = 0;
    dval = 0U;
  } else {
    preset_idx = 9;
    dval = 0x28U;
  }
  memcpy(cam + 0x37c, &dval, 2);

  uint8_t* alg = cl_ptr32_decode<uint8_t>(menu_slot_ref<uint32_t>(0x00ad62b8U));
  uint8_t* tbl = cpc_reloc_read(alg + 0x24);
  float cam_dist = 0.0f;
  float cam_pitch_deg = 0.0f;
  memcpy(&cam_dist, tbl + preset_idx * 8, 4);
  memcpy(&cam_pitch_deg, tbl + 4 + preset_idx * 8, 4);
  const float cam_pitch = cam_pitch_deg * 6.2831855f * 0.0027777778f;
  memcpy(cam + 0x110, &cam_dist, 4);
  memcpy(cam + 0x118, &cam_dist, 4);
  memcpy(cam + 0x10c, &cam_pitch, 4);
  memcpy(cam + 0x114, &cam_pitch, 4);
  cam[0xea] = static_cast<uint8_t>(preset_idx);
  cam[0xeb] = static_cast<uint8_t>(preset_idx);
  cam[0xee] = 0U; cam[0xed] = 0U;
  const uint32_t z32 = 0U;
  memcpy(cam + 0xc8, &z32, 4);
  memcpy(cam + 0xc0, &z32, 4);
  cam[0xec] = 0U; cam[0xd9] = 0U;
  memset(cam + 0xf0, 0, 8);
  memset(cam + 0x100, 0, 12);
  memset(cam + 0x11c, 0, 8);
  memcpy(cam + 0x13c, &z32, 4);

  float p_yaw = 0.0f;
  memcpy(&p_yaw, p0 + 0x744, 4);
  const float cam_yaw = p_yaw + 3.1415927f;
  memcpy(cam + 0x60, &cam_pitch, 4);
  memcpy(cam + 0x134, &cam_pitch, 4);
  memcpy(cam + 0x64, &cam_yaw, 4);
  memset(cam + 0x68, 0, 8);
  memcpy(cam + 0x124, &cam_dist, 4);
  memcpy(cam + 0x128, &cam_dist, 4);
  memcpy(cam + 0x12c, &cam_dist, 4);
  memcpy(cam + 0x130, &cam_dist, 4);
  memcpy(cam + 0x138, &cam_dist, 4);

  memcpy(cam + 0x70, cam + 0x60, 16);
  memcpy(cam + 0x80, cam + 0x60, 16);
  memcpy(cam + 0x90, cam + 0x60, 16);
  memcpy(cam + 0x370, &z32, 4);
  const uint16_t z16 = 0U, ffff = 0xffffU;
  memcpy(cam + 0xe6, &z16, 2);
  memcpy(cam + 0xe4, &ffff, 2);
  memcpy(cam + 0xe8, &z16, 2);
  memset(cam + 0xcc, 0, 8);

  const float one_f = 1.0f;
  memcpy(cam + 0x00, p0 + 0x750, 12); memcpy(cam + 0x0c, &one_f, 4);
  memcpy(cam + 0x10, p0 + 0x750, 12); memcpy(cam + 0x1c, &one_f, 4);
  memcpy(cam + 0x20, p0 + 0x750, 12); memcpy(cam + 0x2c, &one_f, 4);
  const float y_off = (char_id == 0) ? 13.0f : 10.0f;
  static const int kYOffs[3] = { 4, 0x14, 0x24 };
  for (int i = 0; i < 3; ++i) {
    const int off = kYOffs[i];
    float v = 0.0f;
    memcpy(&v, cam + off, 4);
    v -= y_off;
    memcpy(cam + off, &v, 4);
  }
  memcpy(cam + 0x40, p0 + 0x750, 12); memcpy(cam + 0x4c, &one_f, 4);
  memcpy(cam + 0x50, p0 + 0x750, 12); memcpy(cam + 0x5c, &one_f, 4);
  cam[0x374] = 0U; cam[0x375] = 0U; cam[0x377] = 0U; cam[0x378] = 0U;
  memset(cam + 0xb0, 0, 16);
  extern void CL_CDECL CL_Camera_ClearTargetOverride(void);
  CL_Camera_ClearTargetOverride();
  {
    const uint32_t slot_off = static_cast<uint32_t>(p0[0x20]) * 0x12a4U;
    float& yaw_slot = menu_slot_ref<float>(0x00ad2e88U + slot_off);
    float c74 = 0.0f;
    memcpy(&c74, cam + 0x74, 4);
    yaw_slot = c74 + 3.1415927f;
    CL_WrapAnglePi(&yaw_slot);
  }
}

// 0x004e3190 FUN_004e3190 (CL_Stage_ClearQueueSortTmp)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Stage_ClearQueueSortTmp(void) {
  CL_GLOBAL_VAR(int32_t, g_Unk00a5d3e8, 0x00a5d3e8) = 0;
  memset(CL_GLOBAL_PTR(uint32_t, g_Unk00a5d3ec, 0x00a5d3ec), 0, 0x20U * 4U);
  memset(CL_GLOBAL_PTR(uint8_t, g_Unk00a5d46c, 0x00a5d46c), 0, 0x20U * 0x14U);
}

// 0x004ea010 FUN_004ea010 (CL_Stage_InitActorRenderPool)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Stage_InitActorRenderPool(void) {
  extern void CL_CDECL CL_FxPool_Reset936eac(void);
  extern void CL_CDECL CL_FxPool_InitRing936eb8(void);
  extern void CL_CDECL CL_FxPool_Init937ca8(void);
  extern void CL_CDECL CL_FxPool_Reset959d10(void);
  uint8_t* pool = CL_GLOBAL_PTR(uint8_t, g_ActorRenderPool, 0x00a64200);
  uint32_t* free_stack = reinterpret_cast<uint32_t*>(pool + (0x00a670c0U - 0x00a64200U));
  for (uint32_t i = 0U; i < 0x30U; ++i) {
    free_stack[i] = cl_ptr32_encode(pool + 8U + i * 0xf0U);
  }
  *reinterpret_cast<int32_t*>(pool + (0x00a66f38U - 0x00a64200U)) = 0x30;
  std::memset(pool + (0x00a66f08U - 0x00a64200U), 0, 0x30U);
  std::memset(pool, 0, 8U);
  CL_FxPool_InitRing936eb8();
  CL_FxPool_Reset959d10();
  CL_FxPool_Init937ca8();
  CL_FxPool_Reset936eac();
}

// 0x004ea080 FUN_004ea080 (CL_Stage_ClearRenderLists)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Stage_ClearRenderLists(int32_t mode) {
  extern void CL_CDECL CL_FxTask_FreeRaw(void* task_ptr);
  if (mode == 2) {
    CL_Stage_ClearRenderLists(0);
    mode = 1;
  }
  uint8_t* pool = CL_GLOBAL_PTR(uint8_t, g_ActorRenderPool, 0x00a64200);
  uint32_t* heads = reinterpret_cast<uint32_t*>(pool + (0x00a66f08U - 0x00a64200U));
  for (int32_t sub = 0; sub < 3; ++sub) {
    uint32_t cur_h = heads[mode * 3 + sub];
    while (cur_h != 0U) {
      uint8_t* cur = cl_ptr32_decode<uint8_t>(cur_h);
      uint32_t nxt_h = 0U;
      std::memcpy(&nxt_h, cur + 0xe4U, 4U);
      CL_FxTask_FreeRaw(cur);
      cur_h = nxt_h;
    }
  }
}

// 0x004eae30 FUN_004eae30 (CL_Stage_InitHudSpritePoolA)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Stage_InitHudSpritePoolA(void) {
  uint8_t* p = CL_GLOBAL_PTR(uint8_t, g_HudSpritePoolA, 0x00a67180);
  for (int i = 0; i < 0x20; ++i) {
    p[i * 0x40] = 0xffU;
    p[0x800 + i] = static_cast<uint8_t>(i);
  }
  const uint32_t cnt = 0x20U;
  memcpy(p + 0x820, &cnt, 4);
}

// 0x004eaec0 FUN_004eaec0 (CL_Stage_InitHudSpritePoolB)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Stage_InitHudSpritePoolB(void) {
  uint8_t* p = CL_GLOBAL_PTR(uint8_t, g_HudSpritePoolB, 0x00a679a8);
  memset(p, 0, 0xa10U);
  const uint16_t zero16 = 0U;
  const uint16_t ff16 = 0xffU;
  for (int i = 0; i < 0x100; ++i) {
    const uint32_t v = static_cast<uint32_t>(i);
    memcpy(p + 4 + i * 8, &v, 4);
    const uint16_t rev = static_cast<uint16_t>(0xff - i);
    memcpy(p + 0x804 + i * 2, &rev, 2);
  }
  memcpy(p + 0xa04, &zero16, 2);
  memcpy(p + 0xa06, &ff16, 2);
  memcpy(p + 0xa08, &ff16, 2);
}

// 0x004ece20 FUN_004ece20 (CL_EffectMgr_Reset)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_EffectMgr_Reset(void) {
  uint8_t* ef = CL_GLOBAL_PTR(uint8_t, g_EffectMgrWork, 0x00a68b50);
  const uint32_t z32 = 0U;
  const uint16_t z16 = 0U;
  memcpy(ef + 0x44U, &z32, 4U);
  memcpy(ef + 0x00U, &z32, 4U);
  memcpy(ef + 0x48U, &z32, 4U);
  for (uint32_t off = 0x24U; off < 0x34U; off += 8U) {
    memcpy(ef + off - 0x10U, &z32, 4U);
    memcpy(ef + off, &z32, 4U);
    memcpy(ef + off + 0x10U, &z32, 4U);
  }
  memcpy(ef + 0x04U, &z16, 2U);
  memcpy(ef + 0x06U, &z16, 2U);
  memcpy(ef + 0x08U, &z16, 2U);
  memcpy(ef + 0x0cU, &z16, 2U);
}

// 0x004ece90 FUN_004ece90 (CL_Gs_PickScreenObject)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Gs_PickScreenObject(
    int32_t x, int32_t y, int32_t x2, int32_t y2, uint16_t mask) {
  uint8_t* ef = CL_GLOBAL_PTR(uint8_t, g_EffectMgrWork, 0x00a68b50);
  uint8_t* ext = CL_GLOBAL_PTR(uint8_t, g_EffectMgrWorkExt_00a68bb0, 0x00a68bb0);
  const int32_t v0 = (x + 0x700) * 0x10;
  const int32_t v1 = (y + 0x720) * 0x10;
  const int32_t v2 = (x2 + 0x700) * 0x10;
  const int32_t v3 = (y2 + 0x720) * 0x10;
  memcpy(ef + 0x4cU, &v0, 4U);
  memcpy(ef + 0x50U, &v1, 4U);
  memcpy(ef + 0x54U, &v2, 4U);
  memcpy(ef + 0x58U, &v3, 4U);
  memcpy(ef + 0x0cU, &mask, 2U);
  int16_t slot_cur = 0;
  memcpy(&slot_cur, ef + 0x0aU, 2U);
  int32_t idx = static_cast<int32_t>(slot_cur) - 2;
  if (idx < 0) idx = static_cast<int32_t>(slot_cur) + 1;
  if (idx < 0 || idx > 3) idx = 0;
  int16_t hit_flag = 0;
  memcpy(&hit_flag, ef + 0x0eU + static_cast<size_t>(idx) * 2U, 2U);
  if (hit_flag == 0) return 0xffffffffU;
  uint32_t out_val = 0U;
  memcpy(&out_val, ext + 0x480U + static_cast<size_t>(idx) * 0x20U, 4U);
  return out_val;
}

// 0x004ecf10 FUN_004ecf10 (CL_Gs_SetPickState)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Gs_SetPickState(uint32_t val) {
  uint8_t* ext = CL_GLOBAL_PTR(uint8_t, g_EffectMgrWorkExt_00a68bb0, 0x00a68bb0);
  const uint32_t one = 1U;
  memcpy(ext + 0x500U, &one, 4U);
  CL_GLOBAL_VAR(uint32_t, g_EffectMgrTargetState_00a68b48, 0x00a68b48) = val;
}

// 0x004edb50 FUN_004edb50 (CL_Gs_ScreenCursorToWorld)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Gs_ScreenCursorToWorld(float* out4, const float* cur2) {
  float inv_m[16];
  uint32_t cam_h = CL_GLOBAL_VAR(uint32_t, g_ActiveCameraPtr, 0x00ad6408);
  uint8_t* cam = cl_ptr32_decode<uint8_t>(cam_h);
  float id[16] = {1,0,0,0, 0,1,0,0, 0,0,1,0, 0,0,0,1};
  CL_Scene_InvertMat4(inv_m, cam ? reinterpret_cast<const float*>(cam + 0xf0U) : id);
  const uint8_t* ext = CL_GLOBAL_PTR(uint8_t, g_EffectMgrWorkExt_00a68bb0, 0x00a68bb0);
  float s0 = 0.0f, s1 = 0.0f;
  memcpy(&s0, ext + 0x4f8U, 4U);
  memcpy(&s1, ext + 0x4fcU, 4U);
  float pt[4];
  pt[0] = s1 * ((cur2[0] - 256.0f) + 2048.0f);
  pt[1] = s1 * ((cur2[1] - 224.0f) + 2048.0f);
  pt[2] = s1 * s0;
  pt[3] = s1;
  CL_Vec3_TransformCoordMatFirst(out4, inv_m, pt);
}

// 0x004fd410 FUN_004fd410 (CL_Gs_NdcCursorToWorld)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Gs_NdcCursorToWorld(float* out4, const float* cur2) {
  float inv_vp[16];
  CL_Scene_InvertMat4(inv_vp, CL_GLOBAL_PTR(float, g_ViewProjMat, 0x01b4e528));
  float pt[4];
  pt[0] = cur2[0] * 0.00390625f - 1.0f;
  pt[1] = -(cur2[1] * 0.004464286f - 1.0f);
  pt[2] = 1.0f;
  pt[3] = 1.0f;
  CL_Vec3_TransformCoordMatFirst(pt, inv_vp, pt);
  const float inv_w = (pt[3] != 0.0f) ? (1.0f / pt[3]) : 1.0f;
  CL_Vec4_Scale(pt, pt, inv_w);
  CL_Vec4_Copy(out4, pt);
}

// 0x004e7d60 FUN_004e7d60 (CL_Stage_ClearBackBufferQuad)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Stage_ClearBackBufferQuad(void) {
  uint32_t* q = CL_GLOBAL_PTR(uint32_t, g_ClearColorQuad, 0x00a63770);
  q[0] = 0xff9cff9cU;
  q[1] = 0xff9cff9cU;
  q[2] = 0xff9cff9cU;
  q[3] = 0xff9cff9cU;
}

// 0x004e97e0 FUN_004e97e0 (CL_Stage_SelectFogHwMode)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Stage_SelectFogHwMode(int32_t stage_id) {
  uint8_t tbl[52];
  memset(tbl, 0, sizeof(tbl));
  tbl[0x16] = 2U;
  tbl[0x1e] = 4U;
  const uint8_t b = (stage_id >= 0 && stage_id < 52) ? tbl[stage_id] : 0U;
  if ((b & 4U) != 0U) {
    CL_GLOBAL_VAR(uint32_t, g_FogHwMode, 0x005d71a8) = 2U;
  } else if ((b & 2U) != 0U) {
    CL_GLOBAL_VAR(uint32_t, g_FogHwMode, 0x005d71a8) = 0U;
  } else {
    CL_GLOBAL_VAR(uint32_t, g_FogHwMode, 0x005d71a8) = 1U;
  }
}

// 0x004e9e60 FUN_004e9e60 (CL_Stage_LoadEnvTexture)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Stage_LoadEnvTexture(int32_t stage_id) {
  uintptr_t& h = CL_GLOBAL_VAR(uintptr_t, g_EnvTexHandle, 0x00a63ad8);
  if (h != 0U) { // 0x4e9e73: test %eax,%eax; je 0x4e9fd0
    CL_2DTex_FreeHandle(h);
    h = 0U;
  }
  if (stage_id >= 0 && stage_id < 40 && kStageEnvPaths[stage_id] != nullptr) {
    h = CL_2DTex_LoadFile(kStageEnvPaths[stage_id], 0U);
  }
}

// 0x004fadc0 FUN_004fadc0 (CL_Camera_ResetAll)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Camera_ResetAll(void) {
  uint8_t* cams = reinterpret_cast<uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_CombatCameraWork, 0x00afb918));
  for (int i = 0; i < 4; ++i) {
    CL_Camera_FadeInit(cams + i * 0x230);
  }
}

// 0x004f6c60 FUN_004f6c60 (CL_Color_LerpRgba)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Color_LerpRgba(float* out, const float* c0, const float* c1, float t) {
  float diff[4];
  CL_Vec4_Sub(diff, c0, c1);
  CL_Vec4_Scale(diff, diff, t);
  CL_Vec4_Add(out, c1, diff);
}

// 0x00544280 FUN_00544280 (CL_Vec3_CrossVec4)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Vec3_CrossVec4(float* out, const float* a, const float* b) {
  const float x = a[1] * b[2] - b[1] * a[2];
  const float y = a[2] * b[0] - b[2] * a[0];
  const float z = a[0] * b[1] - b[0] * a[1];
  out[0] = x;
  out[1] = y;
  out[2] = z;
  out[3] = 0.0f;
}

// 0x005442f0 FUN_005442f0 (CL_Vec3_NormalizeVec4)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Vec3_NormalizeVec4(float* out, const float* in) {
  const float x = in[0];
  const float y = in[1];
  const float z = in[2];
  const float len = sqrtf(x * x + y * y + z * z);
  if (len == 0.0f) {
    out[0] = 0.0f;
    out[1] = 0.0f;
    out[2] = 0.0f;
  } else {
    const float inv = 1.0f / len;
    out[0] = x * inv;
    out[1] = y * inv;
    out[2] = z * inv;
  }
  out[3] = in[3];
}

// 0x004f6cb0 FUN_004f6cb0 (CL_Mat4_SetRowsAddPos)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Mat4_SetRowsAddPos(float* out, const float* m_in, const float* pos4) {
  float tmp[16];
  CL_Mat4_Copy(tmp, m_in);
  CL_Vec4_Add(tmp + 12, tmp + 12, pos4);
  tmp[15] = 1.0f;
  CL_Mat4_Copy(out, tmp);
}

// 0x004f7160 FUN_004f7160 (CL_Mat4_LookAtBasisInv)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Mat4_LookAtBasisInv(
    float* out_mat, const float* pos, const float* fwd, const float* up_in) {
  float tmp_x[4] = {};
  float m_rot[16] = {};
  CL_Mat4_Identity(m_rot);
  CL_Vec3_CrossVec4(tmp_x, up_in, fwd);
  CL_Vec3_NormalizeVec4(m_rot + 0, tmp_x);
  CL_Vec3_NormalizeVec4(m_rot + 8, fwd);
  CL_Vec3_CrossVec4(m_rot + 4, m_rot + 8, m_rot + 0);
  CL_Mat4_SetRowsAddPos(m_rot, m_rot, pos);
  CL_Mat4_InvRigid(out_mat, m_rot);
}

// 0x004fb130 FUN_004fb130 (CL_Camera_BuildWorldFromEyeAt)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Camera_BuildWorldFromEyeAt(void* cam_sub) {
  uint8_t* cs = reinterpret_cast<uint8_t*>(cam_sub);
  float eye[4] = {}, at[4] = {};
  memcpy(eye, cs + 0x10, 16);
  memcpy(at,  cs + 0x20, 16);
  const float dx = at[0] - eye[0];
  const float dy = at[1] - eye[1];
  const float dz = at[2] - eye[2];
  const float xz_len = std::sqrt(dx * dx + dz * dz);
  const float pitch = std::atan2(-dy, xz_len);
  const float yaw = std::atan2(dx, dz);
  float roll = 0.0f;
  memcpy(&roll, cs + 0x58, 4);
  memcpy(cs + 0x50, &pitch, 4);
  memcpy(cs + 0x54, &yaw, 4);

  float* rot_m = reinterpret_cast<float*>(cs + 0xf0);
  CL_Mat4_Identity(rot_m);
  CL_Mat4_MulRotZ(rot_m, rot_m, roll);
  CL_Mat4_MulRotX(rot_m, rot_m, pitch);
  CL_Mat4_MulRotY(rot_m, rot_m, yaw);

  float dir[4] = {}, up[4] = {};
  CL_Vec3_TransformCoordMatFirst(dir, rot_m, reinterpret_cast<const float*>(cs + 0x30));
  CL_Vec3_TransformCoordMatFirst(up,  rot_m, reinterpret_cast<const float*>(cs + 0x40));

  float* view_m = reinterpret_cast<float*>(cs + 0x1b0);
  float* world_m = reinterpret_cast<float*>(cs + 0x1f0);
  CL_Mat4_LookAtBasisInv(view_m, eye, dir, up);
  CL_Mat4_InvRigid(world_m, view_m);

  // Mirrors 0x4fb1fe..0x4fb221: stores {0, 0, 0, 1} + builds combined VP*World matrices.
  static const float kOriginW[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
  memcpy(cs + 0x220, kOriginW, 16);
  CL_Mat4_MulRev(
      reinterpret_cast<float*>(cs + 0x0f0),
      reinterpret_cast<const float*>(cs + 0x070),
      view_m);
  CL_Mat4_MulRev(
      reinterpret_cast<float*>(cs + 0x130),
      reinterpret_cast<const float*>(cs + 0x0b0),
      view_m);
  CL_Mat4_MulRev(
      reinterpret_cast<float*>(menu_slot_base(0x00ad2a78U)),
      reinterpret_cast<const float*>(menu_slot_base(0x00ad2a38U)),
      view_m);
}

// 0x004e89e0 FUN_004e89e0 (CL_Stage_DrawTileObj)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Stage_DrawTileObj(uintptr_t tile_addr) {
  if (tile_addr + 0x6d0U == 0U) { // 0x4e89f4: test %eax,%eax; je 0x4e8db6
    return 0U;
  }
  uint8_t* tile = reinterpret_cast<uint8_t*>(tile_addr);
  uint32_t mdl_h = 0U;
  memcpy(&mdl_h, tile + 0x6f4, 4);
  void* mdl = cl_ptr32_decode<void>(mdl_h);
  if (!mdl) return 0U; // 0x4e8a02: test %eax,%eax; je 0x4e8db6

  uint8_t* mdl_u8 = reinterpret_cast<uint8_t*>(mdl);
  uint32_t mat_ptr_arr_h = 0U;
  memcpy(&mat_ptr_arr_h, mdl_u8 + 0x100, 4);
  uint32_t* mat_ptr_arr = cl_ptr32_decode<uint32_t>(mat_ptr_arr_h);
  uint8_t* scene_node0 = cl_ptr32_decode<uint8_t>(mat_ptr_arr[0]);
  float m[16];
  CL_Mat4_Identity(m);
  CL_Vec3_Copy(reinterpret_cast<uint32_t*>(m + 0),  reinterpret_cast<const uint32_t*>(tile + 0xb0));
  CL_Vec3_Copy(reinterpret_cast<uint32_t*>(m + 4),  reinterpret_cast<const uint32_t*>(tile + 0xc0));
  CL_Vec3_Copy(reinterpret_cast<uint32_t*>(m + 8),  reinterpret_cast<const uint32_t*>(tile + 0xd0));
  CL_Vec3_Copy(reinterpret_cast<uint32_t*>(m + 12), reinterpret_cast<const uint32_t*>(tile + 0xe0));
  const uint32_t one = 1U;
  memcpy(scene_node0 + 0xdc, &one, 4);
  CL_Mat4_Copy(scene_node0 + 0x58, m);

  int32_t mat_cnt = 0;
  memcpy(&mat_cnt, mdl_u8 + 0x10c, 4);
  uint32_t mat_arr_h = 0U;
  memcpy(&mat_arr_h, mdl_u8 + 0x108, 4);
  uint32_t* mat_arr = cl_ptr32_decode<uint32_t>(mat_arr_h);
  for (int32_t i = 0; i < mat_cnt; ++i) {
    const float alpha = 1.0f - static_cast<float>(tile[0x1c3]) * 0.0078125f;
    uint8_t* mat = cl_ptr32_decode<uint8_t>(mat_arr[i]);
    memcpy(mat + 0x18, &alpha, 4);
  }

  float scale_v[3] = {};
  CL_Vec3_Copy(reinterpret_cast<uint32_t*>(scale_v), reinterpret_cast<const uint32_t*>(mdl_u8 + 0xa0));
  if (scale_v[0] == 1.0f && scale_v[1] == 1.0f && scale_v[2] == 1.0f) {
    if (CL_GLOBAL_VAR(uint32_t, g_BumpOrDualTexMode, 0x005d6368) == 2U) {
      float stage_dark[40];
      for (int k = 0; k < 40; ++k) stage_dark[k] = 0.5f;
      stage_dark[0x16] = 0.2f;
      stage_dark[0x17] = 0.2f;
      stage_dark[0x18] = 0.2f;
      const uint8_t* mc = reinterpret_cast<const uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_MissionConfigWork, 0x00ad9b30));
      const float mul = stage_dark[mc[0x10]] * 2.2857144f;

      const uint8_t* rig = CL_GLOBAL_PTR(uint8_t, g_StageLightRig, 0x00af5f28);
      uint8_t local_light[0x34];
      memcpy(local_light, rig + (0x00af613cU - 0x00af5f28U), sizeof(local_light));
      CL_Vec3_ScaleRaw(
          reinterpret_cast<float*>(local_light + 0x20),
          reinterpret_cast<const float*>(local_light + 0x20),
          mul);
      CL_List_Append(&CL_GLOBAL_VAR(uint32_t, g_SceneLightRoot, 0x01b4e4e4), local_light);
      CL_Scene_RenderModel(mdl);
      CL_List_Remove(&CL_GLOBAL_VAR(uint32_t, g_SceneLightRoot, 0x01b4e4e4), local_light);
    } else {
      uint32_t slot0_h = 0U;
      memcpy(&slot0_h, tile + 0x6e4, 4);
      uint8_t* s0 = cl_ptr32_decode<uint8_t>(slot0_h);
      const uint32_t z = 0U;
      memcpy(s0 + 0x2c, &z, 4);
      CL_Scene_RenderModel(mdl);
    }
  } else {
    uint8_t* rig = CL_GLOBAL_PTR(uint8_t, g_StageLightRig, 0x00af5f28);
    CL_Scene_SetAmbient(reinterpret_cast<const float*>(rig + (0x00af612cU - 0x00af5f28U)));
    for (int i = 0; i < 3; ++i) {
      CL_List_Append(
          &CL_GLOBAL_VAR(uint32_t, g_SceneLightRoot, 0x01b4e4e4),
          rig + (0x00af613cU - 0x00af5f28U) + i * 0x34);
    }
    CL_Scene_RenderModel(mdl);
    for (int i = 0; i < 3; ++i) {
      CL_List_Remove(
          &CL_GLOBAL_VAR(uint32_t, g_SceneLightRoot, 0x01b4e4e4),
          rig + (0x00af613cU - 0x00af5f28U) + i * 0x34);
    }
  }
  CL_Scene_ClearRenderFlags(mdl);
  return 0U;
}

// 0x004e39a0 FUN_004e39a0 (CL_Stage_BuildTileTransform)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Stage_BuildTileTransform(void* node_ptr, void* rig_ptr) {
  (void)rig_ptr;
  uint8_t* tile = reinterpret_cast<uint8_t*>(node_ptr);
  CL_TempMat_Identity();
  CL_TempMat_SetEulerZXY(reinterpret_cast<const float*>(tile));
  CL_TempMat_AddTranslation(reinterpret_cast<const float*>(tile + 0x10));
  float tmp_m[16];
  CL_TempMat_Store(tmp_m);
  CL_TempMat_Store(tile + 0xb0);
  static const float kOrigin[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
  int32_t tmp4[4] = {};
  CL_TempMat_TransformVec4WFix16(tmp4, kOrigin);
  memcpy(tile + 0x1b0, tmp4, sizeof(tmp4));
  tile[0x1c3] = 0x80U;
  tile[0x1c0] = 0x80U;
  tile[0x1cc] = 0U;
  uint32_t corners_h = 0U;
  memcpy(&corners_h, tile + 0x6e0, 4);
  const float* corners = cl_ptr32_decode<float>(corners_h);
  for (int i = 0; i < 8; ++i) {
    int32_t c_out[4] = {};
    const int32_t a = CL_TempMat_TransformVec4WFix16(c_out, corners + i * 4);
    if (c_out[3] > 0 && static_cast<int32_t>(tile[0x1cc]) < a) {
      tile[0x1cc] = static_cast<uint8_t>(a);
    }
  }
}

// 0x004fb380 FUN_004fb380 (CL_ClipFix16_TestViewport)
// @verified: emu_ab
// @vita: yes
extern "C" uint64_t CL_CDECL CL_ClipFix16_TestViewport(const uint32_t* pts4, int32_t count) {
  uint8_t out_cnt = 0U;
  for (int32_t i = 0; i < count; ++i) {
    const uint32_t* p = pts4 + static_cast<size_t>(i) * 4U;
    if (p[2] > 0xffff0U || (p[0] - 0x7000U) > 0x2000U || (p[1] - 0x7200U) > 0x1c00U) {
      out_cnt = static_cast<uint8_t>(out_cnt + 1U);
    }
  }
  if (out_cnt == 0U) return 0ULL;
  if (static_cast<int32_t>(out_cnt) == count) return 3ULL;
  for (int32_t i = 0; i < count; ++i) {
    const uint32_t* p = pts4 + static_cast<size_t>(i) * 4U;
    if (p[2] > 0xffff0U || p[0] > 0xffffU || p[1] > 0xffffU) {
      return 2ULL;
    }
  }
  return 1ULL;
}

// 0x004fd190 FUN_004fd190 (CL_TempMat_TransformPointsFixed)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_TempMat_TransformPointsFixed(
    int32_t* out_pts, const float* in_pts, int32_t count) {
  CL_Mat4_TransformPointsFixed(
      out_pts, CL_GLOBAL_PTR(float, g_TempMatrix, 0x00ad02dc), in_pts, count, 0);
}

// 0x004fc020 FUN_004fc020 (CL_Stage_BuildSkyboxTransform)
// @verified: emu_ab
// @vita: yes
extern "C" uint64_t CL_CDECL CL_Stage_BuildSkyboxTransform(void* node_ptr, void* rig_ptr) {
  (void)rig_ptr;
  uint8_t* node = reinterpret_cast<uint8_t*>(node_ptr);
  CL_TempMat_Identity();
  CL_TempMat_SetEulerZXY(reinterpret_cast<const float*>(node));
  CL_TempMat_AddTranslation(reinterpret_cast<const float*>(node + 0x10U));
  float tmp_m[16];
  CL_TempMat_Store(tmp_m);
  CL_TempMat_Store(node + 0xb0U);
  uint8_t* cam = active_cam_ptr();
  CL_TempMat_MulToTemp1(cam + 0x130U);
  CL_TempMat1_Store(node + 0x70U);
  CL_TempMat_LeftMul(cam + 0xf0U);
  CL_TempMat_Store(node + 0x30U);
  int32_t origin_fix[4] = {};
  CL_TempMat_TransformVec4WFix16(origin_fix, CL_GLOBAL_PTR(float, g_CamOriginVec, 0x00602994));
  memcpy(node + 0x1b0U, origin_fix, 16U);
  uint32_t corners_h = 0U;
  memcpy(&corners_h, node + 0x6e0U, 4U);
  const float* corners = cl_ptr32_decode<const float>(corners_h);
  int32_t pts[13 * 4] = {};
  node[0x1c3U] = 0x80U;
  CL_TempMat_TransformPointsFixed(pts, corners, 13);
  node[0x1ccU] = 0U;
  for (int32_t i = 0; i < 13; ++i) {
    const int32_t w = pts[i * 4 + 3];
    if (w > 0) {
      const int32_t a = CL_DepthFadeAlpha(w);
      if (static_cast<int32_t>(node[0x1ccU]) < a) {
        node[0x1ccU] = static_cast<uint8_t>(a);
      }
    }
  }
  return CL_ClipFix16_TestViewport(reinterpret_cast<const uint32_t*>(pts), 13);
}

// 0x004e3540 FUN_004e3540 (CL_Stage_DrawSkybox)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Stage_DrawSkybox(void) {
  uint8_t* active_cam = active_cam_ptr();
  uint8_t local_cam[0x230];
  memcpy(local_cam, active_cam, sizeof(local_cam));

  const float pos_x = menu_slot_ref<float>(0x00ad61a0U);
  const float pos_y = menu_slot_ref<float>(0x00ad61a4U);
  CL_Camera_SetViewport(
      reinterpret_cast<float*>(local_cam + 0x70U),
      reinterpret_cast<float*>(local_cam + 0xb0U),
      4095.0f, 4095.0f, 512.0f,
      1.0f, 1.166666f, 2048.0f, 2048.0f,
      1.0f, 33.0f, pos_x, pos_y);
  const float scale_x = pos_x * 0.001953125f;
  const float pw = scale_x * 512.0f;
  const float ph = static_cast<float>(static_cast<double>(scale_x) * -384.0);
  CL_Scene_SetProjection(pw, ph, pos_x, pos_y);

  CL_Camera_ApplyAndBuildView(local_cam);

  uint8_t* st = cur_stage_ptr();
  uint8_t* sky = st + 0xa428U;
  CL_GLOBAL_VAR(uint32_t, g_ActiveCameraPtr, 0x00ad6408) = cl_ptr32_encode(local_cam);
  CL_GLOBAL_VAR(uint8_t, g_ActorMirrorByte, 0x00afc1d8) = 0U;
  CL_Stage_BuildSkyboxTransform(sky, CL_GLOBAL_PTR(uint8_t, g_StageLightRig, 0x00af5f28));
  st = cur_stage_ptr();
  sky = st + 0xa428U;
  sky[0x1ceU] = 3U;
  sky[0x1c3U] = 0x80U;
  sky[0x1ccU] = 0xffU;
  const uint32_t z32 = 0U;
  memcpy(sky + 0x1bcU, &z32, 4U);

  const uint8_t* mc = reinterpret_cast<const uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_MissionConfigWork, 0x00ad9b30));
  CL_D3D_SetStateFlag(0x0aU, (mc[0x10U] == 0x0dU) ? 1 : 0);

  const int32_t saved_fog = CL_GLOBAL_VAR(int32_t, g_SceneFogEnable, 0x00607de0);
  CL_GLOBAL_VAR(int32_t, g_SceneFogEnable, 0x00607de0) = 0;

  st = cur_stage_ptr();
  sky = st + 0xa428U;
  uint32_t sky_mdl_h = 0U;
  memcpy(&sky_mdl_h, sky + 0x6f4U, 4U);
  void* sky_mdl = cl_ptr32_decode<void>(sky_mdl_h);
  if (sky_mdl != nullptr) { // 0x4e3683: cmp %ebx,%eax; je 0x4e371d
    uint8_t* sm = reinterpret_cast<uint8_t*>(sky_mdl);
    uint32_t mat_ptr_arr_h = 0U;
    memcpy(&mat_ptr_arr_h, sm + 0x100U, 4U);
    uint32_t* mat_ptr_arr = cl_ptr32_decode<uint32_t>(mat_ptr_arr_h);
    uint8_t* node0 = cl_ptr32_decode<uint8_t>(mat_ptr_arr[0]);
    float m[16];
    CL_Mat4_Identity(m);
    CL_Vec3_Copy(reinterpret_cast<uint32_t*>(m + 0),  reinterpret_cast<const uint32_t*>(sky + 0xb0U));
    CL_Vec3_Copy(reinterpret_cast<uint32_t*>(m + 4),  reinterpret_cast<const uint32_t*>(sky + 0xc0U));
    CL_Vec3_Copy(reinterpret_cast<uint32_t*>(m + 8),  reinterpret_cast<const uint32_t*>(sky + 0xd0U));
    CL_Vec3_Copy(reinterpret_cast<uint32_t*>(m + 12), reinterpret_cast<const uint32_t*>(sky + 0xe0U));
    const uint32_t one = 1U;
    memcpy(node0 + 0xdcU, &one, 4U);
    CL_Mat4_Copy(node0 + 0x58U, m);
    uint32_t s0_h = 0U;
    memcpy(&s0_h, sky + 0x6e4U, 4U);
    uint8_t* s0 = cl_ptr32_decode<uint8_t>(s0_h);
    memcpy(s0 + 0x2cU, &z32, 4U);
    CL_Scene_RenderModel(sky_mdl);
    CL_Scene_ClearRenderFlags(sky_mdl);
  }

  CL_GLOBAL_VAR(int32_t, g_SceneFogEnable, 0x00607de0) = saved_fog;
  if (mc[0x10U] == 0x0dU) {
    void* dev = reinterpret_cast<void*>(CL_GLOBAL_VAR(uintptr_t, g_D3DDeviceGlobal, 0x00b4dbd0));
    void** vt = *reinterpret_cast<void***>(dev);
    typedef int32_t (CL_STDCALL *PFN_Clear)(void*, uint32_t, const void*, uint32_t, uint32_t, float, uint32_t);
    reinterpret_cast<PFN_Clear>(vt[0x90U / 4U])(dev, 0U, nullptr, 2U, 0U, 1.0f, 0U);
  } else {
    CL_D3D_SetStateFlag(0x0aU, 1);
  }
  CL_GLOBAL_VAR(uint32_t, g_ActiveCameraPtr, 0x00ad6408) = cl_ptr32_encode(active_cam);
  CL_Camera_SetupProjection(local_cam, 415.6922f);
  CL_Camera_ApplyAndBuildView(active_cam);
}

// 0x004e7cf0 FUN_004e7cf0 (CL_DrawQueue1_Push)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_DrawQueue1_Push(uint32_t item_h, int32_t flag) {
  const int32_t buf_idx = static_cast<int32_t>(CL_GLOBAL_VAR(uint32_t, g_GpuActiveBufIdx, 0x00ad9d30));
  uint32_t* q = CL_GetDrawQueue1(buf_idx, flag);
  if (q[3] == 0U) return 0U;
  uint32_t* arr = cl_ptr32_decode<uint32_t>(q[3]);
  arr[q[0]] = item_h;
  q[0] += 1U;
  return 1U;
}

// 0x004e7d40 FUN_004e7d40 (CL_Stage_EnqueueTile)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Stage_EnqueueTile(uint8_t* tile, int32_t flag) {
  CL_DrawQueue1_Push(cl_ptr32_encode(tile), flag);
}

// 0x004e3790 FUN_004e3790 (CL_Stage_BuildRenderQueue)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Stage_BuildRenderQueue(void) {
  if (CL_GLOBAL_VAR(uint32_t, g_GameUpdatePhase, 0x00acad58) != 1U) {
    return;
  }
  CL_Stage_DrawSkybox();
  uint8_t* cam = active_cam_ptr();
  float cam_yaw = 0.0f, cam_x = 0.0f, cam_z = 0.0f;
  memcpy(&cam_yaw, cam + 0x54, 4);
  memcpy(&cam_x, cam + 0x10, 4);
  memcpy(&cam_z, cam + 0x18, 4);

  const int32_t sector = (-7 - static_cast<int32_t>((cam_yaw + 3.1415927f) * -2.546479f)) & 0x0f;
  const uint32_t* vis_ptrs = CL_GLOBAL_PTR(uint32_t, g_CombatCamVisPtrs, 0x00a5d6f0);
  const int8_t* vis = cl_ptr32_decode<int8_t>(vis_ptrs[sector]);
  const int32_t base_tx = static_cast<int32_t>(static_cast<int16_t>(cam_x + 1024.0f)) >> 7;
  const int32_t base_tz = static_cast<int32_t>(static_cast<int16_t>(cam_z + 1024.0f)) >> 7;
  uint8_t* st = cur_stage_ptr();

  while (vis[0] != 0x10) {
    const int32_t tx = base_tx + vis[0];
    const int32_t tz = base_tz + vis[1];
    if (tx >= 0 && tx <= 0xf && tz >= 0 && tz <= 0xf) {
      const int32_t cell = tz * 0x10 + tx;
      uint8_t* tile_hdr = st + cell * 0xa0 + 4;
      uint32_t mdl_slot = 0U;
      memcpy(&mdl_slot, st + cell * 0xa0 + 0x28, 4);
      if (mdl_slot != 0U) {
        uint32_t tile_obj_h = 0U;
        memcpy(&tile_obj_h, tile_hdr, 4);
        uint8_t* tile_obj = cl_ptr32_decode<uint8_t>(tile_obj_h);
        tile_hdr[0x52] = 1U;
        tile_obj[0x1ce] = 1U;
        CL_Stage_BuildTileTransform(tile_obj, CL_GLOBAL_PTR(uint8_t, g_StageLightRig, 0x00af5f28));
        if (tile_obj[0x1cc] == 0U) {
          tile_hdr[0x52] = 4U;
        } else if (CL_GLOBAL_VAR(uint32_t, g_GameUpdatePhase, 0x00acad58) == 1U) {
          CL_Stage_EnqueueTile(tile_obj, 0);
        }
      }
    }
    vis += 2;
  }

  static const float kCamNeighbors[4][4] = {
    { -12.0f, 0.0f, -12.0f, 0.0f },
    {  12.0f, 0.0f, -12.0f, 0.0f },
    {  12.0f, 0.0f,  12.0f, 0.0f },
    { -12.0f, 0.0f,  12.0f, 0.0f },
  };
  for (int i = 0; i < 4; ++i) {
    cam = active_cam_ptr();
    memcpy(&cam_x, cam + 0x10, 4);
    memcpy(&cam_z, cam + 0x18, 4);
    const int32_t tx = static_cast<int32_t>(static_cast<int16_t>(cam_x + kCamNeighbors[i][0] + 1024.0f)) >> 7;
    const int32_t tz = static_cast<int32_t>(static_cast<int16_t>(cam_z + kCamNeighbors[i][2] + 1024.0f)) >> 7;
    if (tx >= 0 && tx <= 0xf && tz >= 0 && tz <= 0xf) {
      const int32_t cell = tz * 0x10 + tx;
      uint32_t mdl_slot = 0U;
      memcpy(&mdl_slot, st + cell * 0xa0 + 0x28, 4);
      if (mdl_slot != 0U) {
        uint32_t tile_obj_h = 0U;
        memcpy(&tile_obj_h, st + cell * 0xa0 + 4, 4);
        uint8_t* tile_obj = cl_ptr32_decode<uint8_t>(tile_obj_h);
        if (tile_obj[0x1ce] == 1U) {
          tile_obj[0x1ce] = 2U;
        }
      }
    }
  }
}

// 0x004e8920 FUN_004e8920 (CL_Stage_SortQueuedTiles)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Stage_SortQueuedTiles(uint32_t* items, int32_t count, int32_t reverse_flag) {
  if (count <= 1) return;
  CL_GLOBAL_VAR(int32_t, g_StageSortReverseFlag, 0x00a637d0) = reverse_flag;
  std::qsort(items, static_cast<size_t>(count), 4U, stage_tile_sort_cmp);
}

// 0x004e89a0 FUN_004e89a0 (CL_Stage_DrawTileList)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Stage_DrawTileList(uint32_t* q, int32_t /*pass*/) {
  const uint32_t cnt = q[0];
  if (cnt == 0U || q[3] == 0U) return 1U;
  uint32_t* items = cl_ptr32_decode<uint32_t>(q[3]);
  for (uint32_t i = 0; i < cnt; ++i) {
    uint8_t* tile = cl_ptr32_decode<uint8_t>(items[i]);
    CL_Stage_DrawTileObj(reinterpret_cast<uintptr_t>(tile));
  }
  return 1U;
}

// 0x004e88a0 FUN_004e88a0 (CL_Stage_DrawQueuedTiles)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Stage_DrawQueuedTiles(void) {
  CL_GLOBAL_VAR(uint8_t, g_ActorMirrorByte, 0x00afc1d8) = 0U;
  CL_D3D_SetStateFlag(0x0bU, 1);
  const int32_t buf_idx = static_cast<int32_t>(CL_GLOBAL_VAR(uint32_t, g_GpuActiveBufIdx, 0x00ad9d30));
  uint32_t* q0 = CL_GetDrawQueue1(buf_idx, 0);
  if (q0[0] != 0U) {
    CL_Stage_SortQueuedTiles(cl_ptr32_decode<uint32_t>(q0[3]), static_cast<int32_t>(q0[0]), 0);
    CL_Stage_DrawTileList(q0, 0);
  }
  CL_D3D_SetStateFlag(0x0bU, 0);
  uint32_t* q1 = CL_GetDrawQueue1(buf_idx, 1);
  if (q1[0] != 0U) {
    CL_Stage_SortQueuedTiles(cl_ptr32_decode<uint32_t>(q1[3]), static_cast<int32_t>(q1[0]), 1);
    CL_Stage_DrawTileList(q1, 1);
  }
  return 1U;
}

extern "C" {
int32_t  CL_CDECL CL_Gs_WriteReg(uint32_t reg_id, int32_t ctxt, uint32_t val_lo, uint32_t val_hi, uintptr_t pkt_addr);
int32_t  CL_CDECL CL_Fx_DrawFullscreenMaskQuad(int32_t mask_idx, int32_t ztest_mode, uintptr_t pkt_base);
int32_t  CL_CDECL CL_Gs_EmitFadeOverlay004883e0(const uint32_t* param_1, int32_t param_2, uintptr_t param_3);
void     CL_CDECL CL_D3D_PopRenderTarget(void);
void     CL_CDECL CL_D3D_SetDefaultStates(void);
float    CL_CDECL CL_Scene_ComputeBoundRadius(const void* scene_model, const float* mat4);
void     CL_CDECL CL_Vec3_Scale(float* out, const float* in, float scale);
void     CL_CDECL CL_ShadowMap_ComputeMatrix_005487b0(
    float* tex_proj_out, float* view_mat_out, float* span_out,
    const float* target_pos, const float* light_vec,
    float radius, float half_w, float half_h, int32_t is_point_light);
void     CL_CDECL CL_D3D_PushRenderTarget(void* rt_obj, uint32_t a1, uint32_t a2);
void     CL_CDECL CL_D3D_ClearRenderTargetZ(void* rt_obj, float z_val);
void     CL_CDECL CL_D3DScene_PushProjection(float w, float h, float zn, float zf);
void     CL_CDECL CL_D3DXMatrixOrthoLH(float* out_mat, float w, float h, float zn, float zf);
void     CL_CDECL CL_D3DScene_PushViewMat(const float* new_mat);
void     CL_CDECL CL_SceneModel_RenderShadowPass(void* model_ptr, const void* pass_cfg);
void     CL_CDECL CL_Cloth_RenderShadow_00433f70(void* unused, const void* shadow_ctx);
void     CL_CDECL CL_Cloth_RenderShadowArcia_00434490(void* unused, const void* shadow_ctx);
uint32_t CL_CDECL CL_Offscreen_SwitchSlot(uint32_t slot);
void     CL_CDECL CL_D3DScene_PopProjection(void);
void     CL_CDECL CL_D3DScene_PopViewMat(void);
void     CL_CDECL CL_D3D_CopyRenderTargetTex(void* rt_obj, uint32_t* out_desc);
void     CL_CDECL CL_D3D_SetMaterialFromParams(const float* params);
uintptr_t CL_CDECL CL_D3D_SetActiveTexture(uintptr_t tex_entry_handle);
void*    CL_CDECL CL_Offscreen_GetTexDesc(uint32_t slot);
float    CL_CDECL CL_Vec3_Atan2XZ(const float* v);
void     CL_CDECL CL_TempMat_Load(const void* src);
void     CL_CDECL CL_TempMat_TransformVec3Mat(float* out4, const float* in3);
void     CL_CDECL CL_TempMat_TransformPoint(float* out4, const float* in4);
uint64_t CL_CDECL CL_Color_ClassifyOverflowBits(const uint32_t* vals);
void     CL_CDECL CL_Unk004255f0(const void* src, uint16_t tag);
void     CL_CDECL CL_Unk004dde70(void* mdl_obj, const void* pose_mat, int32_t alpha_i, void* light_rig);
void     CL_CDECL CL_Scene_RenderShadowModelWrap004de210(void* model_v, int32_t alpha_i);
void     CL_CDECL CL_Scene_RenderDepthModelWrap004de3a0(void* model_v, int32_t alpha_i);
void     CL_CDECL CL_Unk004e31b0(void* actor, uint32_t arg);
uint32_t CL_CDECL CL_Actor_TryRegisterLockTarget(void* actor);
void     CL_CDECL CL_Actor_LogIds(void* actor, uint32_t arg);
uint32_t CL_CDECL CL_Pad_SetVibration(int32_t, int32_t, int32_t, int32_t, int32_t);
}

// 0x004de3c0 FUN_004de3c0 (CL_Scene_RenderShadowMapPass004de3c0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Scene_RenderShadowMapPass004de3c0(void* model_v, void* actor_v) {
  CL_D3D_PopRenderTarget();
  CL_D3D_SetDefaultStates();
  uint8_t* model = reinterpret_cast<uint8_t*>(model_v);
  const int32_t ps_shadow = static_cast<int32_t>(CL_GLOBAL_VAR(uint32_t, g_Unk00a5d3e4, 0x00a5d3e4));
  int32_t node_cnt = 0;
  memcpy(&node_cnt, model + 0x104U, 4U);
  if (node_cnt <= 0) {
    return;
  }

  uint32_t node_arr_h = 0U;
  memcpy(&node_arr_h, model + 0x100U, 4U);
  const uint32_t* node_arr = cl_ptr32_decode<const uint32_t>(node_arr_h);
  uint8_t* node2 = cl_ptr32_decode<uint8_t>(node_arr[2]);
  float center[4] = {};
  CL_Vec4_Copy(center, node2 + 0x88U);
  const float radius = CL_Scene_ComputeBoundRadius(model_v, reinterpret_cast<const float*>(node2 + 0x58U));
  const float rad20 = radius * 20.0f;
  const float span_scale = ((rad20 - radius) / rad20) * radius;
  const float half_size = (span_scale + span_scale) * 0.800000011920929f;

  const uint8_t* rig = CL_GLOBAL_PTR(uint8_t, g_StageLightRig, 0x00af5f28);
  const float* light_dir_src = reinterpret_cast<const float*>(rig + (0x00af6150U - 0x00af5f28U));
  float neg_light[4] = {};
  CL_Vec3_Scale(neg_light, light_dir_src, -1.0f);

  float tex_proj[16] = {};
  float view_mat[16] = {};
  float span_out = 0.0f;
  if (ps_shadow != 0) {
    float light_b[4] = {};
    CL_Vec4_Scale(light_b, neg_light, -1.0f);
    CL_ShadowMap_ComputeMatrix_005487b0(
        tex_proj, view_mat, &span_out, center, light_b, radius, half_size, half_size, 0);
  } else {
    float tmp_v[4] = {};
    float light_pos[4] = {};
    CL_Vec3_NormalizeVec4(tmp_v, neg_light);
    CL_Vec4_Scale(tmp_v, tmp_v, rad20);
    CL_Vec4_Add(light_pos, tmp_v, center);
    light_pos[3] = 1.0f;
    CL_ShadowMap_ComputeMatrix_005487b0(
        tex_proj, view_mat, &span_out, center, light_pos, radius, half_size, half_size, 1);
  }

  void* rt = cl_ptr32_decode<void>(CL_GLOBAL_VAR(uint32_t, g_Unk00a5d3d8, 0x00a5d3d8));
  CL_D3D_PushRenderTarget(rt, 0U, 0U);
  CL_D3D_ClearRenderTargetZ(rt, 1.0f);
  CL_D3D_SetStateFlag(0x0aU, 1);
  CL_D3D_SetStateFlag(0x0bU, 1);
  CL_D3D_SetStateFlag(0x14U, 0);
  CL_D3D_SetStateFlag(0x1eU, 0);
  CL_D3D_SetStateFlag(0x28U, 1);
  CL_D3D_SetActiveTexture(0U);

  typedef int32_t (CL_STDCALL *PFN_SetRS)(void*, uint32_t, uint32_t);
  typedef int32_t (CL_STDCALL *PFN_SetTex)(void*, uint32_t, void*);
  typedef int32_t (CL_STDCALL *PFN_SetTSS)(void*, uint32_t, uint32_t, uint32_t);
  typedef int32_t (CL_STDCALL *PFN_SetPS)(void*, uint32_t);
  void* dev = reinterpret_cast<void*>(CL_GLOBAL_VAR(uintptr_t, g_D3DDeviceGlobal, 0x00b4dbd0));
  void** vt = *reinterpret_cast<void***>(dev);
  reinterpret_cast<PFN_SetRS>(vt[50])(dev, 0x89U, 0U);
  reinterpret_cast<PFN_SetRS>(vt[50])(dev, 0x16U, 1U);

  if (ps_shadow != 0) {
    CL_D3DScene_PushProjection(span_out, span_out, 0.0f, span_out);
    const float d2 = radius + radius;
    CL_D3DXMatrixOrthoLH(CL_GLOBAL_PTR(float, g_ViewProjOnlyMat, 0x01b4e590), d2, d2, 0.0f, d2);
  } else {
    CL_D3DScene_PushProjection(half_size, half_size, span_out, rad20 + radius);
  }

  CL_D3DScene_PushViewMat(view_mat);
  float light_vp[16] = {};
  CL_Mat4_MulRev(
      light_vp,
      CL_GLOBAL_PTR(float, g_ViewProjOnlyMat, 0x01b4e590),
      CL_GLOBAL_PTR(float, g_ViewMat, 0x01b4e294));

  uint32_t pass_cfg[32] = {};
  pass_cfg[1] = 0U;
  pass_cfg[2] = 2U;
  if (CL_GLOBAL_VAR(uint32_t, g_Unk00a5d3e4, 0x00a5d3e4) != 0U) {
    pass_cfg[0] = 1U;
  }
  CL_Vec3_Scale(reinterpret_cast<float*>(&pass_cfg[20]), light_dir_src, -1.0f);
  CL_SceneModel_RenderShadowPass(model_v, pass_cfg);

  uint8_t* act = reinterpret_cast<uint8_t*>(actor_v);
  uint16_t char_id = 0U;
  memcpy(&char_id, act + 0x1ceU, 2U);
  if (char_id == 0U) {
    CL_Cloth_RenderShadow_00433f70(actor_v, pass_cfg);
  } else if (char_id == 1U) {
    CL_Cloth_RenderShadowArcia_00434490(actor_v, pass_cfg);
  }

  CL_Offscreen_SwitchSlot(2U);
  CL_D3DScene_PopProjection();
  CL_D3DScene_PopViewMat();

  uint32_t rt_tex_desc[0x90] = {};
  rt = cl_ptr32_decode<void>(CL_GLOBAL_VAR(uint32_t, g_Unk00a5d3d8, 0x00a5d3d8));
  CL_D3D_CopyRenderTargetTex(rt, rt_tex_desc);
  CL_D3D_SetStateFlag(0x0aU, 1);
  CL_D3D_SetStateFlag(0x1eU, 1);
  CL_D3D_SetStateFlag(0x64U, 1);
  CL_D3D_SetStateFlag(0x6eU, 1);
  CL_D3D_SetStateFlag(0x6fU, 1);
  CL_D3D_SetStateFlag(0x78U, 10);

  const float mat_params[7] = { 0.5f, 0.5f, 0.5f, 0.5f, 1.0f, 0.0f, 0.0f };
  CL_D3D_SetMaterialFromParams(mat_params);

  dev = reinterpret_cast<void*>(CL_GLOBAL_VAR(uintptr_t, g_D3DDeviceGlobal, 0x00b4dbd0));
  vt = *reinterpret_cast<void***>(dev);
  reinterpret_cast<PFN_SetRS>(vt[50])(dev, 0x13U, 9U);
  reinterpret_cast<PFN_SetRS>(vt[50])(dev, 0x14U, 5U);

  float shadow_tex_mat[16] = {};
  if (CL_GLOBAL_VAR(uint32_t, g_Unk00a5d3e4, 0x00a5d3e4) != 0U) {
    uint8_t* rt_u8 = cl_ptr32_decode<uint8_t>(CL_GLOBAL_VAR(uint32_t, g_Unk00a5d3d8, 0x00a5d3d8));
    uint32_t tex18_h = 0U;
    memcpy(&tex18_h, rt_u8 + 0x18U, 4U);
    void* tex18 = cl_ptr32_decode<void>(tex18_h);
    for (uint32_t s = 0U; s < 4U; ++s) {
      reinterpret_cast<PFN_SetTex>(vt[61])(dev, s, tex18);
    }
    for (uint32_t s = 0U; s < 4U; ++s) {
      reinterpret_cast<PFN_SetTSS>(vt[63])(dev, s, 0x11U, 2U);
      reinterpret_cast<PFN_SetTSS>(vt[63])(dev, s, 0x10U, 2U);
    }
    pass_cfg[30] = 0xbc23d70aU;
    pass_cfg[24] = 0x3a800000U;
    pass_cfg[25] = 0x3a800000U;
    CL_Mat4_Copy(shadow_tex_mat, light_vp);
  } else {
    uint8_t* rt_u8 = cl_ptr32_decode<uint8_t>(CL_GLOBAL_VAR(uint32_t, g_Unk00a5d3d8, 0x00a5d3d8));
    uint32_t tex20_h = 0U;
    memcpy(&tex20_h, rt_u8 + 0x20U, 4U);
    reinterpret_cast<PFN_SetTex>(vt[61])(dev, 0U, cl_ptr32_decode<void>(tex20_h));
    int16_t rw = 0, rh = 0;
    memcpy(&rw, rt_u8 + 4U, 2U);
    memcpy(&rh, rt_u8 + 6U, 2U);
    const float ox = 0.5f / static_cast<float>(rw) + 0.5f;
    const float oy = 0.5f / static_cast<float>(rh) + 0.5f;
    float bias_m[16] = {};
    CL_Mat4_Identity(bias_m);
    bias_m[0] = 0.5f;
    bias_m[5] = -0.5f;
    const uint32_t m10_bits = 0x4b7fffffU;
    const uint32_t m14_bits = 0xc703126eU;
    memcpy(&bias_m[10], &m10_bits, 4U);
    bias_m[12] = ox;
    bias_m[13] = oy;
    memcpy(&bias_m[14], &m14_bits, 4U);
    CL_Mat4_MulRev(shadow_tex_mat, bias_m, light_vp);
  }

  uint32_t tmpl_h = 0U;
  memcpy(&tmpl_h, model + 8U, 4U);
  const uint8_t* tmpl = cl_ptr32_decode<const uint8_t>(tmpl_h);
  uint32_t tmpl_mode = 0U;
  memcpy(&tmpl_mode, tmpl + 0x2cU, 4U);
  if (tmpl_mode != 3U || CL_GLOBAL_VAR(uint32_t, g_D3DShaderCapMode, 0x00b4dd18) != 3U) {
    reinterpret_cast<PFN_SetRS>(vt[50])(dev, 0x2fU, 4U);
  }

  pass_cfg[1] = 1U;
  pass_cfg[2] = 3U;
  pass_cfg[3] = cl_ptr32_encode(rt_tex_desc);
  CL_Mat4_Copy(&pass_cfg[4], shadow_tex_mat);
  CL_SceneModel_RenderShadowPass(model_v, pass_cfg);

  memcpy(&char_id, act + 0x1ceU, 2U);
  if (char_id == 0U) {
    CL_Cloth_RenderShadow_00433f70(actor_v, pass_cfg);
  } else if (char_id == 1U) {
    CL_Cloth_RenderShadowArcia_00434490(actor_v, pass_cfg);
  }

  dev = reinterpret_cast<void*>(CL_GLOBAL_VAR(uintptr_t, g_D3DDeviceGlobal, 0x00b4dbd0));
  vt = *reinterpret_cast<void***>(dev);
  reinterpret_cast<PFN_SetRS>(vt[50])(dev, 0x2fU, 0U);
  reinterpret_cast<PFN_SetPS>(vt[88])(dev, 0U);
}

static const int16_t kHpBarHalfW_005bb338[4] = { 26, 26, 26, 26 };
static const float kEnemyHpBarCfg_005bb358[80][4] = {
  { -10.0f, -10.0f, 0.0f,  0.0f }, {  0.0f,  -3.0f, 0.0f,  4.0f },
  {   0.0f,  -3.0f, 0.0f,  4.0f }, {  0.0f,  -2.0f, 0.0f,  4.0f },
  {  -8.0f,   1.0f, 0.0f, 14.0f }, { -2.0f,   4.0f, 0.0f,  3.0f },
  {   0.0f,   0.0f, 0.0f, -1.0f }, {  0.0f,  -3.0f, 0.0f,  2.0f },
  {   0.0f,  -4.0f, 0.0f,  3.0f }, { -8.0f,   1.0f, 0.0f, 14.0f },
  {   0.0f,  -8.0f, 0.0f,  5.0f }, {  0.0f,  -2.0f, 0.0f,  4.0f },
  {   0.0f,  -3.0f, 0.0f,  4.0f }, {  0.0f,  -3.0f, 0.0f,  4.0f },
  {   0.0f,  -2.0f, 0.0f,  4.0f }, { -8.0f,   1.0f, 0.0f, 14.0f },
  {  -2.0f,   4.0f, 0.0f,  3.0f }, {  0.0f,   0.0f, 0.0f, -1.0f },
  {   0.0f,  -4.0f, 0.0f,  2.0f }, {  0.0f,  -4.0f, 0.0f,  3.0f },
  {   0.0f,  -2.0f, 0.0f,  4.0f }, {  0.0f,   0.0f, 0.0f, -1.0f },
  { -13.0f, -19.0f, 0.0f,  0.0f }, { -13.0f, -19.0f, 0.0f, 0.0f },
  {  -5.0f,  -1.0f, 0.0f,  0.0f }, { -5.0f,  -1.0f, 0.0f,  0.0f },
  {  -6.0f, -22.0f, 0.0f,  0.0f }, { -4.0f, -13.0f, 0.0f,  0.0f },
  {  -4.0f, -13.0f, 0.0f,  0.0f }, {  0.0f, -20.0f, 0.0f,  0.0f },
  {   0.0f, -12.0f, 0.0f,  0.0f }, {  0.0f, -12.0f, 0.0f,  0.0f },
  {   0.0f,  -4.0f, 0.0f,  3.0f }, {  0.0f,  -4.0f, 0.0f,  3.0f },
  {   0.0f,  -4.0f, 0.0f,  3.0f }, {  0.0f,  -3.0f, 0.0f,  4.0f },
  {   0.0f,   0.0f, 0.0f, -1.0f }, {  0.0f,  -3.0f, 0.0f,  4.0f },
  {   0.0f,   0.0f, 0.0f, -1.0f }, {  0.0f,  -2.0f, 0.0f,  4.0f },
  {   0.0f,   0.0f, 0.0f, -1.0f }, { -8.0f,   1.0f, 0.0f, 14.0f },
  {   0.0f,   0.0f, 0.0f, -1.0f }, {  0.0f,   0.0f, 0.0f, -1.0f },
  {   0.0f,  -4.0f, 0.0f,  3.0f }, { -4.0f, -13.0f, 0.0f,  0.0f },
  {   0.0f,  -4.0f, 0.0f,  3.0f }, {  0.0f,  -6.0f, 0.0f,  2.0f },
  {   0.0f,   0.0f, 0.0f, -1.0f }, {  0.0f,   0.0f, 0.0f, -1.0f },
  {   0.0f,   0.0f, 0.0f, -1.0f }, {  0.0f,   0.0f, 0.0f, -1.0f },
  {   0.0f,   0.0f, 0.0f, -1.0f }, {  0.0f,   0.0f, 0.0f, -1.0f },
  {   0.0f,   0.0f, 0.0f, -1.0f }, {  0.0f,   0.0f, 0.0f, -1.0f },
  {   0.0f,   0.0f, 0.0f, -1.0f }, {  0.0f,   0.0f, 0.0f, -1.0f },
  {   0.0f,   0.0f, 0.0f, -1.0f }, {  0.0f,   0.0f, 0.0f, -1.0f },
  {   0.0f,  -4.0f, 0.0f,  4.0f }, {  0.0f,  -4.0f, 0.0f,  4.0f },
  {   0.0f,  -4.0f, 0.0f,  3.0f }, {  0.0f,  -4.0f, 0.0f,  3.0f },
  {   0.0f,   0.0f, 0.0f,  0.0f }, {  0.0f,   0.0f, 0.0f,  0.0f },
  {   0.0f,  -3.0f, 0.0f,  5.0f }, {  0.0f,  -3.0f, 0.0f,  5.0f },
  {   0.0f,  -3.0f, 0.0f,  5.0f }, {  0.0f,   0.0f, 0.0f,  0.0f },
  {   0.0f,  -3.0f, 0.0f,  5.0f }, {  0.0f,  -3.0f, 0.0f,  5.0f },
  {   0.0f,  -3.0f, 0.0f,  5.0f }, {  0.0f,   0.0f, 0.0f,  0.0f },
  {   0.0f,  -2.0f, 0.0f,  4.0f }, {  0.0f,   0.0f, 0.0f,  0.0f },
  {   0.0f,   0.0f, 0.0f,  0.0f }, {  0.0f,   0.0f, 0.0f,  0.0f },
  {   0.0f,   0.0f, 0.0f,  0.0f }, {  0.0f,   0.0f, 0.0f,  0.0f },
};

// 0x004251a0 FUN_004251a0 (CL_Enemy_ProjectHpBar004251a0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Enemy_ProjectHpBar004251a0(void* actor_v) {
  if (menu_slot_ref<uint8_t>(0x00ad6384U) != 0U) return;
  const uint8_t* hud_w = reinterpret_cast<const uint8_t*>(
      CL_GLOBAL_PTR(uint32_t, g_HudWork00673328, 0x00673328));
  if (hud_w[0x08U] == 0U) return;
  const uint8_t* act = reinterpret_cast<const uint8_t*>(actor_v);
  if ((act[0x1e10U] & 0x82U) != 0U) return;
  if ((menu_slot_ref<uint8_t>(0x00ad63ecU) & 0x10U) != 0U) return;
  uint16_t sid = 0U;
  memcpy(&sid, act + 0x1ceU, 2U);
  if (sid < 0x30U || sid > 0x7fU) return;
  if (act[0x90dU] >= 2U) return;
  if (act[0x903U] < 0x40U) return;
  const uint8_t* mc = reinterpret_cast<const uint8_t*>(
      CL_GLOBAL_PTR(uint32_t, g_MissionConfigWork, 0x00ad9b30));
  if (mc[0x10U] == 0x27U && (sid == 0x39U || sid == 0x5dU || sid == 0x5eU)) return;

  const float* cfg = kEnemyHpBarCfg_005bb358[sid - 0x30U];
  const int16_t bone_idx = static_cast<int16_t>(cfg[3]);
  if (bone_idx < 0) return;

  uint32_t hp_cfg_h = 0U;
  memcpy(&hp_cfg_h, act + 0x1e2cU, 4U);
  const int16_t max_hp = *cl_ptr32_decode<const int16_t>(hp_cfg_h);
  int32_t tier = 3;
  if (max_hp < 3000) tier = 2;
  if (max_hp < 2000) tier = 1;
  if (max_hp < 1000) tier = 0;

  uint8_t* cam = cl_ptr32_decode<uint8_t>(
      CL_GLOBAL_VAR(uint32_t, g_ActiveCameraPtr, 0x00ad6408));
  float cam_dir[4] = {};
  CL_Vec4_SubProxy(
      cam_dir,
      reinterpret_cast<const float*>(cam + 0x20U),
      reinterpret_cast<const float*>(cam + 0x10U));
  cam_dir[1] = 0.0f;
  float yaw = 0.0f;
  if (CL_Vec3_Atan2XZ(cam_dir) < -3.1415927f) {
    yaw = -3.1415927f;
  } else if (CL_Vec3_Atan2XZ(cam_dir) > 3.1415927f) {
    yaw = 3.1415927f;
  } else {
    yaw = CL_Vec3_Atan2XZ(cam_dir);
  }

  uint32_t bn_h = 0U;
  memcpy(&bn_h, act + 0x2e4U + static_cast<size_t>(bone_idx) * 4U, 4U);
  const uint8_t* bn = cl_ptr32_decode<const uint8_t>(bn_h);
  CL_TempMat_Load(bn + 0xc0U);

  float v_tmp[4] = { 0.0f, cfg[1], 0.0f, 1.0f };
  float wp[4] = {};
  CL_TempMat_TransformVec3Mat(wp, v_tmp);
  wp[0] += std::sin(yaw) * cfg[0];
  wp[2] += std::cos(yaw) * cfg[0];

  CL_TempMat_Load(cam + 0x1b0U);
  CL_TempMat_TransformVec3Mat(wp, wp);
  CL_TempMat_Load(cam + 0x70U);
  CL_TempMat_TransformPoint(v_tmp, wp);

  uint8_t out_pkt[0xd8] = {};
  int32_t* o = reinterpret_cast<int32_t*>(out_pkt);
  o[0] = static_cast<int32_t>(v_tmp[0] * static_cast<float>(16));
  o[1] = static_cast<int32_t>(v_tmp[1] * static_cast<float>(16));
  o[2] = static_cast<int32_t>(v_tmp[2]);
  o[3] = static_cast<int32_t>(v_tmp[3]);
  if (CL_Color_ClassifyOverflowBits(reinterpret_cast<const uint32_t*>(o)) != 0ULL) return;

  float cam_scale = 1.0f;
  memcpy(&cam_scale, cam + 0x08U, 4U);
  const float w_f = static_cast<float>(o[3]);
  if (w_f / cam_scale < 0.019999999552965164f) return;

  o[0] = (o[0] >> 4) - 0x700;
  o[1] = (o[1] >> 4) - 0x720;
  float scr[4] = {
    static_cast<float>(o[0]),
    static_cast<float>(o[1]),
    static_cast<float>(o[2]),
    w_f
  };
  CL_Vec3_Scale(scr, scr, w_f);
  CL_Vec3_TransformCoordMatFirst(
      scr, CL_GLOBAL_PTR(float, g_ViewProjCombined, 0x00a5eb90), scr);
  if (w_f != 0.0f) {
    CL_Vec3_Scale(scr, scr, 1.0f / w_f);
    o[2] = static_cast<int32_t>(scr[2] * static_cast<float>(1000));
  }

  const int32_t half_w = static_cast<int32_t>(kHpBarHalfW_005bb338[tier]);
  o[4]  = o[0] - half_w;
  o[5]  = o[1] - 4;
  o[6]  = o[2];
  o[7]  = o[3];
  o[8]  = o[0] + half_w;
  o[9]  = o[1] + 4;
  o[10] = o[2];
  o[11] = o[3];
  o[12] = o[4] + 2;
  o[13] = o[5] + 2;
  o[14] = o[2];
  o[15] = o[3];
  o[16] = o[8] - 2;
  o[17] = o[9] - 2;
  o[18] = o[2];
  o[19] = o[3];

  const int16_t bar_w = static_cast<int16_t>(o[16] - o[12]);
  memcpy(out_pkt + 0xd0U, &bar_w, 2U);
  int16_t cur_hp = 0;
  memcpy(&cur_hp, act + 0x1e0cU, 2U);
  int16_t fill_w = static_cast<int16_t>(
      (static_cast<double>(cur_hp) / static_cast<double>(max_hp)) * static_cast<double>(bar_w));
  if (fill_w <= 0) fill_w = 1;
  memcpy(out_pkt + 0xd2U, &fill_w, 2U);
  CL_Unk004255f0(out_pkt, static_cast<uint16_t>(tier));
}

// 0x00486040 FUN_00486040 (CL_Gs_EmitAlphaTest00486040)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Gs_EmitAlphaTest00486040(int32_t arg) {
  (void)arg;
  uint8_t* p = CL_GLOBAL_PTR(uint8_t, g_GsPktBuf_00694e98, 0x00694e98) +
               (CL_GLOBAL_VAR(uint32_t, g_GpuActiveBufIdx, 0x00ad9d30) << 7) + 0x10U;
  const int32_t n1 = CL_Gs_WriteReg(0x4aU, 0, 0U, 0U, reinterpret_cast<uintptr_t>(p));
  (void)CL_Gs_WriteReg(0x4bU, 0, 0U, 0U, reinterpret_cast<uintptr_t>(p + static_cast<size_t>(n1) * 0x10U));
  CL_NoOp_00405ba0();
}

// 0x00486090 FUN_00486090 (CL_Gs_EmitDepthTest00486090)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Gs_EmitDepthTest00486090(int32_t arg) {
  (void)arg;
  uint8_t* p = CL_GLOBAL_PTR(uint8_t, g_GsPktBuf_00694fa0, 0x00694fa0) +
               (CL_GLOBAL_VAR(uint32_t, g_GpuActiveBufIdx, 0x00ad9d30) << 7) + 0x10U;
  const uint32_t v0 = CL_GLOBAL_VAR(uint32_t, g_Unk00ad9f18, 0x00ad9f18);
  const int32_t n1 = CL_Gs_WriteReg(0x4cU, 0, v0, 0xff000000U, reinterpret_cast<uintptr_t>(p));
  const uint32_t v1 = CL_GLOBAL_VAR(uint32_t, g_Unk00ad9f18, 0x00ad9f18);
  (void)CL_Gs_WriteReg(0x4dU, 0, v1, 0xff000000U, reinterpret_cast<uintptr_t>(p + static_cast<size_t>(n1) * 0x10U));
  CL_NoOp_00405ba0();
}

// 0x00486100 FUN_00486100 (CL_Gs_EmitDepthOff00486100)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Gs_EmitDepthOff00486100(int32_t arg) {
  (void)arg;
  uint8_t* p = CL_GLOBAL_PTR(uint8_t, g_GsPktBuf_00694d98, 0x00694d98) +
               (CL_GLOBAL_VAR(uint32_t, g_GpuActiveBufIdx, 0x00ad9d30) << 7) + 0x10U;
  const uint32_t v0 = CL_GLOBAL_VAR(uint32_t, g_Unk00ad9f18, 0x00ad9f18);
  const int32_t n1 = CL_Gs_WriteReg(0x4cU, 0, v0, 0U, reinterpret_cast<uintptr_t>(p));
  const uint32_t v1 = CL_GLOBAL_VAR(uint32_t, g_Unk00ad9f18, 0x00ad9f18);
  (void)CL_Gs_WriteReg(0x4dU, 0, v1, 0U, reinterpret_cast<uintptr_t>(p + static_cast<size_t>(n1) * 0x10U));
  CL_NoOp_00405ba0();
}

// 0x00486160 FUN_00486160 (CL_Gs_EmitZBufMask00486160)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Gs_EmitZBufMask00486160(int32_t arg) {
  (void)arg;
  uint8_t* p = CL_GLOBAL_PTR(uint8_t, g_GsPktBuf_006950a0, 0x006950a0) +
               (CL_GLOBAL_VAR(uint32_t, g_GpuActiveBufIdx, 0x00ad9d30) << 7) + 0x10U;
  const uint32_t v0 = CL_GLOBAL_VAR(uint32_t, g_Unk00ad0408, 0x00ad0408);
  const int32_t n1 = CL_Gs_WriteReg(0x4eU, 0, v0, 1U, reinterpret_cast<uintptr_t>(p));
  const uint32_t v1 = CL_GLOBAL_VAR(uint32_t, g_Unk00ad0408, 0x00ad0408);
  (void)CL_Gs_WriteReg(0x4fU, 0, v1, 1U, reinterpret_cast<uintptr_t>(p + static_cast<size_t>(n1) * 0x10U));
  CL_NoOp_00405ba0();
}

// 0x004861c0 FUN_004861c0 (CL_Gs_EmitZBufUnmask004861c0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Gs_EmitZBufUnmask004861c0(int32_t arg) {
  (void)arg;
  uint8_t* p = CL_GLOBAL_PTR(uint8_t, g_GsPktBuf_006953a0, 0x006953a0) +
               (CL_GLOBAL_VAR(uint32_t, g_GpuActiveBufIdx, 0x00ad9d30) << 7) + 0x10U;
  const uint32_t v0 = CL_GLOBAL_VAR(uint32_t, g_Unk00ad0408, 0x00ad0408);
  const int32_t n1 = CL_Gs_WriteReg(0x4eU, 0, v0, 0U, reinterpret_cast<uintptr_t>(p));
  const uint32_t v1 = CL_GLOBAL_VAR(uint32_t, g_Unk00ad0408, 0x00ad0408);
  (void)CL_Gs_WriteReg(0x4fU, 0, v1, 0U, reinterpret_cast<uintptr_t>(p + static_cast<size_t>(n1) * 0x10U));
  CL_NoOp_00405ba0();
}

// 0x004e9480 FUN_004e9480 (CL_Fog_DrawMask004e9480)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Fog_DrawMask004e9480(int32_t mask_idx, int32_t ztest_mode) {
  uintptr_t& cmd = CL_GLOBAL_VAR(uintptr_t, g_RenderCmdPtr, 0x007b4180);
  const uintptr_t p = cmd + 0x10U;
  int32_t n = CL_Gs_WriteReg(0x1aU, 0, 1U, 0U, p);
  n += CL_Fx_DrawFullscreenMaskQuad(mask_idx, ztest_mode, p + static_cast<uintptr_t>(n) * 0x10U);
  CL_NoOp_00405ba0();
  cmd += static_cast<uintptr_t>(n + 2) * 0x10U;
}

// 0x004e94e0 FUN_004e94e0 (CL_Fog_SaveColor004e94e0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Fog_SaveColor004e94e0(void) {
  CL_GLOBAL_VAR(uint32_t, g_FogSavedParam, 0x00a63b1c) =
      CL_GLOBAL_VAR(uint32_t, g_FogColorCur, 0x00ad03e0);
}

// 0x004e94f0 FUN_004e94f0 (CL_Fog_RestoreColor004e94f0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Fog_RestoreColor004e94f0(void) {
  const uint32_t saved = CL_GLOBAL_VAR(uint32_t, g_FogSavedParam, 0x00a63b1c);
  if (CL_GLOBAL_VAR(uint32_t, g_FogColorCur, 0x00ad03e0) != saved ||
      CL_GLOBAL_VAR(uint32_t, g_FogColorAlt, 0x00ad03e4) != 0U) {
    CL_GLOBAL_VAR(uint32_t, g_FogColorCur, 0x00ad03e0) = saved;
    CL_GLOBAL_VAR(uint32_t, g_FogColorAlt, 0x00ad03e4) = 0U;
    uintptr_t& cmd = CL_GLOBAL_VAR(uintptr_t, g_RenderCmdPtr, 0x007b4180);
    const int32_t n = CL_Gs_WriteReg(0x3dU, 0, saved, 0U, cmd + 0x10U);
    CL_NoOp_00405ba0();
    CL_NoOp_00405ba0();
    cmd += static_cast<uintptr_t>(n + 2) * 0x10U;
  }
}

// 0x004e9560 FUN_004e9560 (CL_Fog_InvertColor004e9560)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Fog_InvertColor004e9560(int32_t mask_idx) {
  static const uint64_t kFogMasks[8] = {
    0xffffffffULL, 0xffffff00ULL, 0xffff00ffULL, 0xffff0000ULL,
    0xff00ffffULL, 0xff00ff00ULL, 0xff0000ffULL, 0xff000000ULL,
  };
  const uint32_t lo = CL_GLOBAL_VAR(uint32_t, g_FogColorCur, 0x00ad03e0);
  const uint32_t hi = CL_GLOBAL_VAR(uint32_t, g_FogColorAlt, 0x00ad03e4);
  const uint64_t fog64 = static_cast<uint64_t>(lo) | (static_cast<uint64_t>(hi) << 32);
  const uint32_t r = 0x100U - (static_cast<uint32_t>(fog64) & 0xffU);
  const uint32_t g = 0x100U - (static_cast<uint32_t>(fog64 >> 8) & 0xffU);
  const uint32_t b = 0x100U - (static_cast<uint32_t>(fog64 >> 16) & 0xffU);
  const uint32_t inv_rgb = (((b << 8) | g) << 8) | r;
  const uint64_t m = kFogMasks[mask_idx];
  const uint32_t new_lo = (inv_rgb & ~static_cast<uint32_t>(m)) | (lo & static_cast<uint32_t>(m));
  const uint32_t new_hi = hi & static_cast<uint32_t>(m >> 32);
  CL_GLOBAL_VAR(uint32_t, g_FogColorCur, 0x00ad03e0) = new_lo;
  CL_GLOBAL_VAR(uint32_t, g_FogColorAlt, 0x00ad03e4) = new_hi;
  uintptr_t& cmd = CL_GLOBAL_VAR(uintptr_t, g_RenderCmdPtr, 0x007b4180);
  const int32_t n = CL_Gs_WriteReg(0x3dU, 0, new_lo, new_hi, cmd + 0x10U);
  CL_NoOp_00405ba0();
  CL_NoOp_00405ba0();
  cmd += static_cast<uintptr_t>(n + 2) * 0x10U;
}

// 0x004e96a0 FUN_004e96a0 (CL_Fog_Submit004e96a0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Fog_Submit004e96a0(void) {
  uint8_t* base = CL_GLOBAL_PTR(uint8_t, g_Unk00a637d8, 0x00a637d8);
  uint32_t w0 = 0U, w1 = 0U;
  memcpy(&w0, base + (0x00a63ff4U - 0x00a637d8U), 4U);
  (void)CL_Pad_SetVibration(0, static_cast<int32_t>((w0 & 0xffffffU) + 1U), -1, 0, 0);
  memcpy(&w1, base + (0x00a63c6cU - 0x00a637d8U), 4U);
  (void)CL_Pad_SetVibration(0, static_cast<int32_t>((w1 & 0xffffffU) + 1U), -1, 1, 0);
}

// 0x004e96e0 FUN_004e96e0 (CL_Fog_Submit004e96e0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Fog_Submit004e96e0(void) {
  uint8_t* base = CL_GLOBAL_PTR(uint8_t, g_Unk00a637d8, 0x00a637d8);
  uint32_t w0 = 0U, w1 = 0U;
  memcpy(&w0, base + (0x00a640f4U - 0x00a637d8U), 4U);
  (void)CL_Pad_SetVibration(0, static_cast<int32_t>((w0 & 0xffffffU) + 1U), -1, 0, 0);
  memcpy(&w1, base + (0x00a63c6cU - 0x00a637d8U), 4U);
  (void)CL_Pad_SetVibration(0, static_cast<int32_t>((w1 & 0xffffffU) + 1U), -1, 1, 0);
}

// 0x004e9720 FUN_004e9720 (CL_Fog_Submit004e9720)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Fog_Submit004e9720(void) {
  uint8_t* base = CL_GLOBAL_PTR(uint8_t, g_Unk00a637d8, 0x00a637d8);
  uint32_t w0 = 0U, w1 = 0U;
  memcpy(&w0, base + (0x00a63d6cU - 0x00a637d8U), 4U);
  (void)CL_Pad_SetVibration(0, static_cast<int32_t>((w0 & 0xffffffU) + 1U), -1, 0, 0);
  memcpy(&w1, base + (0x00a63c6cU - 0x00a637d8U), 4U);
  (void)CL_Pad_SetVibration(0, static_cast<int32_t>((w1 & 0xffffffU) + 1U), -1, 1, 0);
}

// 0x004e9760 FUN_004e9760 (CL_Fog_SubmitPass1_004e9760)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Fog_SubmitPass1_004e9760(void) {
  uint8_t* base = CL_GLOBAL_PTR(uint8_t, g_Unk00a637d8, 0x00a637d8);
  uint32_t w0 = 0U, w1 = 0U;
  memcpy(&w0, base + (0x00a639e4U - 0x00a637d8U), 4U);
  (void)CL_Pad_SetVibration(0, static_cast<int32_t>((w0 & 0xffffffU) + 1U), -1, 0, 0);
  memcpy(&w1, base + (0x00a63b6cU - 0x00a637d8U), 4U);
  (void)CL_Pad_SetVibration(0, static_cast<int32_t>((w1 & 0xffffffU) + 1U), -1, 1, 0);
}

// 0x004e97a0 FUN_004e97a0 (CL_Fog_SubmitPass2_004e97a0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Fog_SubmitPass2_004e97a0(void) {
  uint8_t* base = CL_GLOBAL_PTR(uint8_t, g_Unk00a637d8, 0x00a637d8);
  uint32_t w0 = 0U, w1 = 0U;
  memcpy(&w0, base + (0x00a63e6cU - 0x00a637d8U), 4U);
  (void)CL_Pad_SetVibration(0, static_cast<int32_t>((w0 & 0xffffffU) + 1U), -1, 0, 0);
  memcpy(&w1, base + (0x00a637e4U - 0x00a637d8U), 4U);
  (void)CL_Pad_SetVibration(0, static_cast<int32_t>((w1 & 0xffffffU) + 1U), -1, 1, 0);
}

// 0x004e9cf0 FUN_004e9cf0 (CL_Fog_TickOverlayFade004e9cf0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Fog_TickOverlayFade004e9cf0(void) {
  uint16_t* fw = CL_GLOBAL_PTR(uint16_t, g_OverlayFadeWords, 0x00a641fa);
  const int16_t cur = static_cast<int16_t>(fw[1]);
  if (cur == 0) return;
  const int16_t total = static_cast<int16_t>(fw[0]);
  uint32_t col4[4] = { 0U, 0U, 0U, 0U };
  if (cur > static_cast<int16_t>(total >> 1)) {
    col4[3] = 0x60U;
  } else {
    col4[3] = static_cast<uint32_t>((static_cast<int32_t>(cur) * 3 * 0x20) / static_cast<int32_t>(total));
  }
  const uint64_t fog64 =
      static_cast<uint64_t>(CL_GLOBAL_VAR(uint32_t, g_FogColorCur, 0x00ad03e0)) |
      (static_cast<uint64_t>(CL_GLOBAL_VAR(uint32_t, g_FogColorAlt, 0x00ad03e4)) << 32);
  const int32_t r = static_cast<int32_t>(fog64 & 0xffU);
  const int32_t g = static_cast<int32_t>((fog64 >> 8) & 0xffU);
  const int32_t b = static_cast<int32_t>((fog64 >> 16) & 0xffU);
  const int32_t sc = 0x80 - static_cast<int32_t>(col4[3]);
  const int32_t nr = (sc * r) / 128;
  const int32_t ng = (sc * g) / 128;
  const int32_t nb = (sc * b) / 128;
  const int32_t packed = (((nb << 8) | ng) << 8) | nr;
  CL_GLOBAL_VAR(uint32_t, g_FogColorCur, 0x00ad03e0) = static_cast<uint32_t>(packed);
  CL_GLOBAL_VAR(uint32_t, g_FogColorAlt, 0x00ad03e4) = static_cast<uint32_t>(packed >> 31);
  uintptr_t& cmd = CL_GLOBAL_VAR(uintptr_t, g_RenderCmdPtr, 0x007b4180);
  const uintptr_t p = cmd + 0x10U;
  int32_t n = CL_Gs_WriteReg(0x1aU, 0, 1U, 0U, p);
  n += CL_Gs_WriteReg(
      0x3dU, 0,
      CL_GLOBAL_VAR(uint32_t, g_FogColorCur, 0x00ad03e0),
      CL_GLOBAL_VAR(uint32_t, g_FogColorAlt, 0x00ad03e4),
      p + static_cast<uintptr_t>(n) * 0x10U);
  n += CL_Gs_EmitFadeOverlay004883e0(col4, 1, p + static_cast<uintptr_t>(n) * 0x10U);
  if (n > 0) {
    CL_NoOp_00405ba0();
    cmd += static_cast<uintptr_t>(n + 2) * 0x10U;
  }
  fw[1] = static_cast<uint16_t>(cur - 1);
}

// 0x004e7eb0 FUN_004e7eb0 (CL_ActorQueue_DrawPass)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_ActorQueue_DrawPass(uint32_t* q, int32_t is_alpha_pass, int32_t is_main_pass) {
  if (q[0] == 0U) return 1U;
  uint32_t* items = cl_ptr32_decode<uint32_t>(q[3]);

  typedef void (CL_CDECL *ActorDrawCb)(void*, int32_t, int32_t);
  for (uint32_t idx = 0U; idx < q[0]; ++idx) {
    uint8_t* act = cl_ptr32_decode<uint8_t>(items[idx]);
    if (is_main_pass == 0) {
      if (act[0x1d0] != 4U) continue;
    } else {
      if (act[0x1d0] == 4U) continue;
    }

    const int32_t draw_mode = ((act[0x1e47] & 4U) != 0U) ? 2 : is_alpha_pass;
    uint32_t cb1_h = 0U;
    memcpy(&cb1_h, act + 0x1e54U, 4U);
    if (cb1_h != 0U) { // 0x4e7f18: test %eax,%eax; je 0x4e7f2c
      uint32_t fn1_h = 0U;
      memcpy(&fn1_h, cl_ptr32_decode<const uint8_t>(cb1_h) + 0x04U, 4U);
      if (fn1_h != 0U) { // 0x4e7f1f: test %eax,%eax; je 0x4e7f2c
        reinterpret_cast<ActorDrawCb>(resolve_stage_callback(fn1_h, "actor+0x1e54->+4", act[0x1d0]))(act, draw_mode, 1);
      }
    }

    if ((act[0x1e10] & 2U) != 0U) {
      act[0x1e10] &= static_cast<uint8_t>(0xfdU);
      continue;
    }

    CL_Gs_CacheReg(
        static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(act[0x90f]))),
        draw_mode);
    CL_Actor_LogIds(act, static_cast<uint32_t>(draw_mode));

    uint32_t cb2_h = 0U;
    memcpy(&cb2_h, act + 0x1e54U, 4U);
    if (cb2_h != 0U) { // 0x4e7f63: cmp %eax,%edi; je 0x4e7f77
      uint32_t fn2_h = 0U;
      memcpy(&fn2_h, cl_ptr32_decode<const uint8_t>(cb2_h) + 0x08U, 4U);
      if (fn2_h != 0U) { // 0x4e7f6a: cmp %eax,%edi; je 0x4e7f77
        reinterpret_cast<ActorDrawCb>(resolve_stage_callback(fn2_h, "actor+0x1e54->+8", act[0x1d0]))(act, draw_mode, 2);
      }
    }

    int32_t lod = static_cast<int32_t>(act[0x90d]);
    int32_t saved_mat_flag = 0;
    if (CL_GLOBAL_VAR(uint32_t, g_StageEnvAlphaMode, 0x005d636c) == 0U) {
      ++lod;
    }
    if (lod > 3) lod = 3;

    uint32_t saved_mat_buf[0xa9];
    if ((act[0x1e46] & 2U) != 0U) {
      const float c0[4] = { 224.0f, 224.0f, 224.0f, 0.0f };
      const float c1[4] = { 255.0f, 64.0f, 64.0f, 0.0f };
      float t = 0.0f;
      if ((act[0x905] & 0x20U) != 0U) {
        t = static_cast<float>(static_cast<int32_t>(act[0x907])) * 0.003921568859368563f;
      } else {
        int16_t hp_cur = 0;
        int16_t hp_max = 0;
        uint32_t stat_h = 0U;
        memcpy(&hp_cur, act + 0x1e0cU, 2U);
        memcpy(&stat_h, act + 0x1e2cU, 4U);
        memcpy(&hp_max, cl_ptr32_decode<const uint8_t>(stat_h), 2U);
        t = static_cast<float>(static_cast<int32_t>(hp_cur)) /
            static_cast<float>(static_cast<int32_t>(hp_max));
      }
      float flash_col[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
      CL_Color_LerpRgba(flash_col, c0, c1, t);
      CL_Vec3_Scale(flash_col, flash_col, 0.003921568859368563f);
      saved_mat_flag = 1;

      uint32_t tmpl_h = 0U;
      memcpy(&tmpl_h, act + 0x1f88U + static_cast<size_t>(lod) * 4U, 4U);
      uint8_t* tmpl = cl_ptr32_decode<uint8_t>(tmpl_h);
      uint32_t sub_h = 0U;
      memcpy(&sub_h, tmpl + 0x04U, 4U);
      uint8_t* sub = cl_ptr32_decode<uint8_t>(sub_h);
      uint8_t* mat_blk = cpc_chunk_read(sub, sub + 0x30U);
      memcpy(saved_mat_buf, mat_blk, sizeof(saved_mat_buf));
      const float half_f = 0.5f;
      const uint32_t zero_u = 0U;
      memcpy(mat_blk + 0xb4U, &half_f, 4U);
      memcpy(mat_blk + 0xacU, &half_f, 4U);
      memcpy(mat_blk + 0x98U, &flash_col[0], 4U);
      memcpy(mat_blk + 0x9cU, &flash_col[1], 4U);
      memcpy(mat_blk + 0xa0U, &flash_col[2], 4U);
      memcpy(mat_blk + 0x2a0U, &zero_u, 4U);

      if ((act[0x905] & 0x20U) != 0U) {
        for (int32_t bi = 0; bi < static_cast<int32_t>(act[0x71c]); ++bi) {
          uint32_t bn_h = 0U;
          memcpy(&bn_h, act + 0x2e4U + static_cast<size_t>(bi) * 4U, 4U);
          uint8_t* bn = cl_ptr32_decode<uint8_t>(bn_h);
          uint32_t bn_m = 0U;
          memcpy(&bn_m, bn + 0x6e0U, 4U);
          if (bn_m != 0U) {
            if ((bn[0x1d5] & 0x20U) != 0U) {
              bn[0x1dc] = 0x40U;
              uint16_t bf = 0U;
              memcpy(&bf, bn + 0x1d4U, 2U);
              bf &= 0xdfffU;
              memcpy(bn + 0x1d4U, &bf, 2U);
            }
            CL_Stage_DrawTileObj(reinterpret_cast<uintptr_t>(bn + 0x10U));
          }
        }
        uint16_t af = 0U;
        memcpy(&af, act + 0x904U, 2U);
        af &= 0xdfffU;
        memcpy(act + 0x904U, &af, 2U);
      } else {
        for (int32_t bi = 0; bi < static_cast<int32_t>(act[0x71c]); ++bi) {
          uint32_t bn_h = 0U;
          memcpy(&bn_h, act + 0x2e4U + static_cast<size_t>(bi) * 4U, 4U);
          uint8_t* bn = cl_ptr32_decode<uint8_t>(bn_h);
          uint32_t bn_m = 0U;
          memcpy(&bn_m, bn + 0x6e0U, 4U);
          if (bn_m != 0U) {
            bn[0x1dc] = 0x40U;
            CL_Stage_DrawTileObj(reinterpret_cast<uintptr_t>(bn + 0x10U));
          }
        }
      }

      uintptr_t& cmd = CL_GLOBAL_VAR(uintptr_t, g_RenderCmdPtr, 0x007b4180);
      const int32_t nw = CL_Gs_WriteReg(
          0x3dU, 0,
          CL_GLOBAL_VAR(uint32_t, g_FogColorCur, 0x00ad03e0),
          CL_GLOBAL_VAR(uint32_t, g_FogColorAlt, 0x00ad03e4),
          cmd + 0x10U);
      if (nw > 0) {
        CL_NoOp_00405ba0();
        cmd += static_cast<uintptr_t>(nw + 2) * 0x10U;
      }
      uint16_t f1e46 = 0U;
      memcpy(&f1e46, act + 0x1e46U, 2U);
      f1e46 &= 0xfffdU;
      memcpy(act + 0x1e46U, &f1e46, 2U);
    } else {
      for (int32_t bi = 0; bi < static_cast<int32_t>(act[0x71c]); ++bi) {
        uint32_t bn_h = 0U;
        memcpy(&bn_h, act + 0x2e4U + static_cast<size_t>(bi) * 4U, 4U);
        uint8_t* bn = cl_ptr32_decode<uint8_t>(bn_h);
        uint32_t bn_m = 0U;
        memcpy(&bn_m, bn + 0x6e0U, 4U);
        if (bn_m != 0U) {
          CL_Stage_DrawTileObj(reinterpret_cast<uintptr_t>(bn + 0x10U));
        }
      }
    }

    float amb_col[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
    int32_t has_mesh = 0;
    int32_t shadow_pass = 0;
    CL_Vec4_Copy(amb_col, act + 0x1ce4U);
    if (CL_GLOBAL_VAR(int32_t, g_D3DShadowMapCap_005d6364, 0x005d6364) == 2 && is_main_pass != 0) {
      uint32_t mdl_h = 0U;
      memcpy(&mdl_h, act + 0x2008U + static_cast<size_t>(lod) * 4U, 4U);
      const uint8_t* mdl = cl_ptr32_decode<const uint8_t>(mdl_h);
      uint32_t tag_bc = 0U;
      memcpy(&tag_bc, mdl + 0xbcU, 4U);
      if (tag_bc != 0x63U && act[0x903] >= 0x7fU) {
        shadow_pass = 1;
        CL_Vec4_Scale(amb_col, amb_col, 1.25f);
      }
    }

    if (act[0x71c] == 1U) {
      has_mesh = 1;
    }

    for (int32_t bi = 0; bi < static_cast<int32_t>(act[0x71c]); ++bi) {
      uint32_t mdl_h = 0U;
      memcpy(&mdl_h, act + 0x2008U + static_cast<size_t>(lod) * 4U, 4U);
      uint8_t* mdl = cl_ptr32_decode<uint8_t>(mdl_h);
      int32_t node_cnt = 0;
      memcpy(&node_cnt, mdl + 0x104U, 4U);
      if (bi >= node_cnt) break;

      uint32_t node_arr_h = 0U;
      memcpy(&node_arr_h, mdl + 0x100U, 4U);
      uint32_t* node_ptrs = cl_ptr32_decode<uint32_t>(node_arr_h);
      uint8_t* nd = cl_ptr32_decode<uint8_t>(node_ptrs[bi]);

      uint32_t bn_h = 0U;
      memcpy(&bn_h, act + 0x2e4U + static_cast<size_t>(bi) * 4U, 4U);
      uint8_t* bn = cl_ptr32_decode<uint8_t>(bn_h);

      uint32_t sub_mdl_h = 0U;
      memcpy(&sub_mdl_h, bn + 0x6e0U + static_cast<size_t>(lod) * 4U, 4U);
      uint32_t mdl0_h = 0U;
      memcpy(&mdl0_h, act + 0x2008U, 4U);
      if (sub_mdl_h != 0U && sub_mdl_h != mdl0_h && sub_mdl_h != mdl_h) {
        int32_t k = 0;
        for (; k < 0x20; ++k) {
          uint32_t cand_h = 0U;
          memcpy(&cand_h, act + 0x2008U + static_cast<size_t>(k) * 4U, 4U);
          if (cand_h == sub_mdl_h) break;
        }
        if (k < 0x20) {
          uint32_t found_h = 0U;
          memcpy(&found_h, act + 0x2008U + static_cast<size_t>(k) * 4U, 4U);
          CL_Unk004dde70(
              cl_ptr32_decode<void>(found_h),
              bn + 0xc0U,
              static_cast<int32_t>(act[0x903]),
              act + 0x1ae0U);
        }
        sub_mdl_h = 0U;
      }

      float tmp_mat[16];
      CL_Mat4_Identity(tmp_mat);
      if (bi != 0 && sub_mdl_h == 0U) {
        tmp_mat[0] = 0.0f; tmp_mat[1] = 0.0f; tmp_mat[2] = 0.0f;
        tmp_mat[4] = 0.0f; tmp_mat[5] = 0.0f; tmp_mat[6] = 0.0f;
        tmp_mat[8] = 0.0f; tmp_mat[9] = 0.0f; tmp_mat[10] = 0.0f;
      } else {
        CL_Vec3_Copy(reinterpret_cast<uint32_t*>(&tmp_mat[0]), reinterpret_cast<const uint32_t*>(bn + 0xc0U));
        CL_Vec3_Copy(reinterpret_cast<uint32_t*>(&tmp_mat[4]), reinterpret_cast<const uint32_t*>(bn + 0xd0U));
        CL_Vec3_Copy(reinterpret_cast<uint32_t*>(&tmp_mat[8]), reinterpret_cast<const uint32_t*>(bn + 0xe0U));
        if (sub_mdl_h != 0U) {
          has_mesh = 1;
        }
      }
      CL_Vec3_Copy(reinterpret_cast<uint32_t*>(&tmp_mat[12]), reinterpret_cast<const uint32_t*>(bn + 0xf0U));
      const uint32_t one_u = 1U;
      memcpy(nd + 0xdcU, &one_u, 4U);
      CL_Mat4_Copy(nd + 0x58U, tmp_mat);
    }

    if (has_mesh != 0) {
      uint32_t mdl_h = 0U;
      memcpy(&mdl_h, act + 0x2008U + static_cast<size_t>(lod) * 4U, 4U);
      uint8_t* mdl = cl_ptr32_decode<uint8_t>(mdl_h);
      int32_t mat_cnt = 0;
      memcpy(&mat_cnt, mdl + 0x10cU, 4U);
      if (mat_cnt > 0) {
        for (int32_t mi = 0; mi < mat_cnt; ++mi) {
          uint32_t mat_arr_h = 0U;
          memcpy(&mat_arr_h, mdl + 0x108U, 4U);
          uint32_t* mat_arr = cl_ptr32_decode<uint32_t>(mat_arr_h);
          uint8_t* mat_p = cl_ptr32_decode<uint8_t>(mat_arr[mi]);
          const float alpha_f = 1.0f - static_cast<float>(static_cast<int32_t>(act[0x903])) * 0.0078125f;
          memcpy(mat_p + 0x18U, &alpha_f, 4U);
        }
      }

      CL_Scene_SetAmbient(amb_col);
      for (int32_t li = 0; li < 3; ++li) {
        uint8_t* lt = act + 0x1cf4U + static_cast<size_t>(li) * 0x34U;
        const float* rgb = reinterpret_cast<const float*>(lt + 0x20U);
        if (rgb[0] > 0.0f || rgb[1] > 0.0f || rgb[2] > 0.0f) {
          CL_List_Append(&CL_GLOBAL_VAR(uint32_t, g_SceneLightRoot, 0x01b4e4e4), lt);
        }
      }

      float alpha_scale = 1.0f;
      if (CL_GLOBAL_VAR(uint32_t, g_CameraNearClampMode, 0x005d635c) == 0U) {
        uint16_t f904 = 0U;
        memcpy(&f904, act + 0x904U, 2U);
        if ((f904 & 0x0800U) != 0U) {
          f904 |= 0x0400U;
          alpha_scale = 0.25f;
          memcpy(act + 0x904U, &f904, 2U);
        }
      }

      uint16_t f904 = 0U;
      memcpy(&f904, act + 0x904U, 2U);
      if ((f904 & 0x0400U) != 0U) {
        CL_D3D_SetActiveTexture(CL_GLOBAL_VAR(uintptr_t, g_EnvTexHandle, 0x00a63ad8));
        CL_D3D_SetStateFlag(0x1eU, 1);
        CL_D3D_SetStateFlag(0x1fU, 0);
        CL_D3D_SetStateFlag(0x78U, 0x0a);
        const int32_t alpha_i =
            static_cast<int32_t>(static_cast<float>(static_cast<int32_t>(act[0x903])) * alpha_scale);
        uint32_t cur_mdl_h = 0U;
        memcpy(&cur_mdl_h, act + 0x2008U + static_cast<size_t>(lod) * 4U, 4U);
        CL_Scene_RenderShadowModelWrap004de210(cl_ptr32_decode<void>(cur_mdl_h), alpha_i);
      } else if ((f904 & 0x0800U) != 0U || CL_GLOBAL_VAR(uint32_t, g_ConfigDrawMode, 0x00a5d148) == 2U) {
        void* tex_desc = CL_Offscreen_GetTexDesc(1U);
        CL_D3D_SetActiveTexture(reinterpret_cast<uintptr_t>(tex_desc));
        CL_D3D_SetStateFlag(0x1eU, 1);
        CL_D3D_SetStateFlag(0x1fU, 0);
        CL_D3D_SetStateFlag(0x78U, 0x0a);
        uint32_t cur_mdl_h = 0U;
        memcpy(&cur_mdl_h, act + 0x2008U + static_cast<size_t>(lod) * 4U, 4U);
        CL_Scene_RenderDepthModelWrap004de3a0(
            cl_ptr32_decode<void>(cur_mdl_h), static_cast<int32_t>(act[0x903]));
        shadow_pass = 0;
      } else {
        uint32_t cur_mdl_h = 0U;
        memcpy(&cur_mdl_h, act + 0x2008U + static_cast<size_t>(lod) * 4U, 4U);
        CL_Scene_RenderModel(cl_ptr32_decode<void>(cur_mdl_h));
      }

      for (int32_t li = 0; li < 3; ++li) {
        CL_List_Remove(
            &CL_GLOBAL_VAR(uint32_t, g_SceneLightRoot, 0x01b4e4e4),
            act + 0x1cf4U + static_cast<size_t>(li) * 0x34U);
      }
    }

    const uint8_t saved_lod_byte = act[0x90d];
    float saved_amb[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
    act[0x90d] = static_cast<uint8_t>(lod);
    CL_Vec4_Copy(saved_amb, act + 0x1ce4U);
    CL_Vec4_Copy(act + 0x1ce4U, amb_col);

    uint32_t cb3_h = 0U;
    memcpy(&cb3_h, act + 0x1e54U, 4U);
    if (cb3_h != 0U) { // 0x4e8623: test %eax,%eax; je 0x4e863b
      uint32_t fn3_h = 0U;
      memcpy(&fn3_h, cl_ptr32_decode<const uint8_t>(cb3_h) + 0x0cU, 4U);
      if (fn3_h != 0U) { // 0x4e862a: test %eax,%eax; je 0x4e863b
        reinterpret_cast<ActorDrawCb>(resolve_stage_callback(fn3_h, "actor+0x1e54->+c", act[0x1d0]))(act, draw_mode, 3);
      }
    }

    act[0x90d] = saved_lod_byte;
    CL_Vec4_Copy(act + 0x1ce4U, saved_amb);

    if (saved_mat_flag != 0) {
      uint32_t tmpl_h = 0U;
      memcpy(&tmpl_h, act + 0x1f88U + static_cast<size_t>(lod) * 4U, 4U);
      uint8_t* tmpl = cl_ptr32_decode<uint8_t>(tmpl_h);
      uint32_t sub_h = 0U;
      memcpy(&sub_h, tmpl + 0x04U, 4U);
      uint8_t* sub = cl_ptr32_decode<uint8_t>(sub_h);
      uint8_t* mat_blk = cpc_chunk_read(sub, sub + 0x30U);
      memcpy(mat_blk, saved_mat_buf, sizeof(saved_mat_buf));
    }

    if (has_mesh != 0 && shadow_pass != 0) {
      if (act[0x71c] > 2U) {
        uint32_t mdl_h = 0U;
        memcpy(&mdl_h, act + 0x2008U + static_cast<size_t>(lod) * 4U, 4U);
        uint8_t* mdl = cl_ptr32_decode<uint8_t>(mdl_h);
        uint32_t node_arr_h = 0U;
        memcpy(&node_arr_h, mdl + 0x100U, 4U);
        uint32_t* node_ptrs = cl_ptr32_decode<uint32_t>(node_arr_h);
        uint8_t* nd2 = cl_ptr32_decode<uint8_t>(node_ptrs[2]);

        uint32_t bn2_h = 0U;
        memcpy(&bn2_h, act + 0x2ecU, 4U);
        const uint8_t* bn2 = cl_ptr32_decode<const uint8_t>(bn2_h);

        float m2[16];
        CL_Mat4_Identity(m2);
        CL_Vec3_Copy(reinterpret_cast<uint32_t*>(&m2[0]), reinterpret_cast<const uint32_t*>(bn2 + 0xc0U));
        CL_Vec3_Copy(reinterpret_cast<uint32_t*>(&m2[4]), reinterpret_cast<const uint32_t*>(bn2 + 0xd0U));
        CL_Vec3_Copy(reinterpret_cast<uint32_t*>(&m2[8]), reinterpret_cast<const uint32_t*>(bn2 + 0xe0U));
        CL_Vec3_Copy(reinterpret_cast<uint32_t*>(&m2[12]), reinterpret_cast<const uint32_t*>(bn2 + 0xf0U));
        const uint32_t one_u = 1U;
        memcpy(nd2 + 0xdcU, &one_u, 4U);
        CL_Mat4_Copy(nd2 + 0x58U, m2);
      }
      uint32_t mdl_h = 0U;
      memcpy(&mdl_h, act + 0x2008U + static_cast<size_t>(lod) * 4U, 4U);
      CL_Scene_RenderShadowMapPass004de3c0(cl_ptr32_decode<void>(mdl_h), act);
    }

    uint32_t end_mdl_h = 0U;
    memcpy(&end_mdl_h, act + 0x2008U + static_cast<size_t>(lod) * 4U, 4U);
    CL_Scene_ClearRenderFlags(cl_ptr32_decode<void>(end_mdl_h));

    uint32_t sub1dc8_h = 0U;
    memcpy(&sub1dc8_h, act + 0x1dc8U, 4U);
    uint32_t arg9c = 0U;
    memcpy(&arg9c, cl_ptr32_decode<const uint8_t>(sub1dc8_h) + 0x9cU, 4U);
    CL_Unk004e31b0(act, arg9c);

    int16_t hp1e0c = 0;
    memcpy(&hp1e0c, act + 0x1e0cU, 2U);
    if (hp1e0c != 0 &&
        reinterpret_cast<const uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_GameConfig, 0x00ad0410))[0x12] == 0U) {
      CL_Enemy_ProjectHpBar004251a0(act);
    }
    CL_Actor_TryRegisterLockTarget(act);
  }
  return 1U;
}

// 0x004e87f0 (qsort comparator for 0x004e87d0: sort actor ptr32s by u16[+0x1df2] descending)
static int CL_CDECL cl_actor_queue_cmp_1df2_004e87f0(const void* lhs, const void* rhs) {
  const uint32_t ha = *reinterpret_cast<const uint32_t*>(lhs);
  const uint32_t hb = *reinterpret_cast<const uint32_t*>(rhs);
  const uint8_t* a = cl_ptr32_decode<uint8_t>(ha);
  const uint8_t* b = cl_ptr32_decode<uint8_t>(hb);
  uint16_t va = 0U, vb = 0U;
  if (a != nullptr) std::memcpy(&va, a + 0x1df2U, 2U);
  if (b != nullptr) std::memcpy(&vb, b + 0x1df2U, 2U);
  if (va < vb) return 1;
  if (va == vb) return 0;
  return -1;
}

// 0x004e87d0 (bounds 0x004e87d0..0x004e87ee)
static void cl_actor_queue_sort_prio_004e87d0(uint32_t* arr, int32_t count) {
  if (count <= 1 || arr == nullptr) return;
  std::qsort(arr, static_cast<size_t>(count), sizeof(uint32_t), &cl_actor_queue_cmp_1df2_004e87f0);
}

static int32_t g_ActorQueueSortDir_00a637d0 = 0;

// 0x004e8850 (qsort comparator for 0x004e8820: sort actor ptr32s by i32[+0x8fc])
static int CL_CDECL cl_actor_queue_cmp_8fc_004e8850(const void* lhs, const void* rhs) {
  const uint32_t ha = *reinterpret_cast<const uint32_t*>(lhs);
  const uint32_t hb = *reinterpret_cast<const uint32_t*>(rhs);
  const uint8_t* a = cl_ptr32_decode<uint8_t>(ha);
  const uint8_t* b = cl_ptr32_decode<uint8_t>(hb);
  int32_t va = 0, vb = 0;
  if (a != nullptr) std::memcpy(&va, a + 0x8fcU, 4U);
  if (b != nullptr) std::memcpy(&vb, b + 0x8fcU, 4U);
  if (g_ActorQueueSortDir_00a637d0 != 0) {
    if (va < vb) return 1;
    if (va > vb) return -1;
    return 0;
  }
  if (va < vb) return -1;
  if (va > vb) return 1;
  return 0;
}

// 0x004e8820 (bounds 0x004e8820..0x004e8848)
static void cl_actor_queue_sort_depth_004e8820(uint32_t* arr, int32_t count, int32_t desc) {
  if (count <= 1 || arr == nullptr) return;
  g_ActorQueueSortDir_00a637d0 = desc;
  std::qsort(arr, static_cast<size_t>(count), sizeof(uint32_t), &cl_actor_queue_cmp_8fc_004e8850);
}

// 0x004e7d90 FUN_004e7d90 (CL_ActorQueue_RenderAll)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_ActorQueue_RenderAll(void) {
  CL_Gs_InvalidateRegCache();
  const int32_t buf_idx = static_cast<int32_t>(CL_GLOBAL_VAR(uint32_t, g_GpuActiveBufIdx, 0x00ad9d30));
  for (int pass = 0; pass <= 1; ++pass) {
    uint32_t* q = CL_GetDrawQueue2(buf_idx, pass);
    if (q[0] == 0U) continue;
    uint32_t* entries = cl_ptr32_decode<uint32_t>(q[3]);
    cl_actor_queue_sort_depth_004e8820(entries, static_cast<int32_t>(q[0]), 0); // 0x004e7db7
    if (entries != nullptr && q[0] > 0x1eU) {                                   // 0x004e7dc1..0x004e7de8
      for (uint32_t i = 0x1eU; i < q[0]; ++i) {
        uint8_t* act = cl_ptr32_decode<uint8_t>(entries[i]);
        if (act != nullptr && (act[0x1e10U] & 1U) != 0U) {
          act[0x1e10U] = static_cast<uint8_t>(act[0x1e10U] | 2U);
        }
      }
    }
    cl_actor_queue_sort_prio_004e87d0(entries, static_cast<int32_t>(q[0]));     // 0x004e7df1
    CL_D3D_SetStateFlag(0x0bU, (pass == 0) ? 1 : 0);
    CL_ActorQueue_DrawPass(q, (pass != 0) ? 1 : 0, 0);
  }
  return 0U;
}

// 0x004e7e30 FUN_004e7e30 (CL_ActorQueue_RenderPass2)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_ActorQueue_RenderPass2(void) {
  CL_Stage_ClearBackBufferQuad();
  CL_Gs_InvalidateRegCache();
  CL_D3D_SetStateFlag(0x0bU, 1);
  const int32_t buf_idx = static_cast<int32_t>(CL_GLOBAL_VAR(uint32_t, g_GpuActiveBufIdx, 0x00ad9d30));
  for (int pass = 0; pass <= 1; ++pass) {
    uint32_t* q = CL_GetDrawQueue2(buf_idx, pass);
    if (q[0] == 0U) continue;
    CL_ActorQueue_DrawPass(q, (pass != 0) ? 1 : 0, 1);
  }
  return 0U;
}

// ============================================================================
// Combat Task, Loading & Frame Tick (0x004210b0 .. 0x00422b60)
// ============================================================================

// 0x004210b0 FUN_004210b0 (CL_Combat_RenderFrame)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Combat_RenderFrame(void) {
  const int16_t cam_dist_i = menu_slot_ref<int16_t>(0x00ad2ea4U);
  int32_t target = 0;
  if (cam_dist_i < 0x96) {
    target = (cam_dist_i >= 0x4b) ? 0x0c : 0;
  } else {
    target = (cam_dist_i >= 0x12c) ? 0x26 : 0x18;
  }
  uint16_t& cur_fog = CL_GLOBAL_VAR(uint16_t, g_RenderFogCur, 0x00675554);
  CL_GLOBAL_VAR(uint16_t, g_RenderFogTarget, 0x006754f0) = static_cast<uint16_t>(target);
  if (static_cast<uint16_t>(target) < cur_fog) --cur_fog;
  if (static_cast<uint16_t>(target) > cur_fog) ++cur_fog;
  cur_fog = static_cast<uint16_t>(CL_ClampIntRange(0, 0x26, static_cast<int32_t>(cur_fog)));

  CL_Gs_InvalidateRegCache();
  CL_Gs_CacheReg(1U, 0);
  CL_Gs_CacheReg(0U, 0);
  CL_Gs_EmitDepthTest00486090(0);
  CL_Gs_EmitAlphaTest00486040(0);
  CL_Gs_EmitZBufMask00486160(1);

  auto dispatch_fog_hw = []() {
    const uint32_t m = CL_GLOBAL_VAR(uint32_t, g_FogHwMode, 0x005d71a8);
    if (m == 0U) CL_Fog_Submit004e96a0();
    else if (m == 2U) CL_Fog_Submit004e9720();
    else CL_Fog_Submit004e96e0();
  };
  dispatch_fog_hw();

  if ((CL_GLOBAL_VAR(uint32_t, g_PadButtonsHeld, 0x00ad6414) & 0x10U) == 0U) {
    CL_Stage_DrawQueuedTiles();
    CL_ActorQueue_RenderAll();
  }

  typedef int32_t (CL_STDCALL *PFN_SetRS)(void*, uint32_t, uint32_t);
  void* dev = reinterpret_cast<void*>(CL_GLOBAL_VAR(uintptr_t, g_D3DDeviceGlobal, 0x00b4dbd0));
  void** vt = *reinterpret_cast<void***>(dev);
  reinterpret_cast<PFN_SetRS>(vt[50])(dev, 0x16U, 1U);

  dispatch_fog_hw();
  CL_Fog_SaveColor004e94e0();
  if (menu_slot_ref<uint16_t>(0x00ad638cU) != 0U) {
    CL_Fog_DrawMask004e9480(7, 0);
    CL_Fog_InvertColor004e9560(7);
  }
  CL_Fog_TickOverlayFade004e9cf0();
  CL_Fog_SubmitPass1_004e9760();
  CL_Gs_EmitDepthOff00486100(0);
  CL_Gs_EmitZBufUnmask004861c0(1);
  CL_ActorQueue_RenderPass2();

  dev = reinterpret_cast<void*>(CL_GLOBAL_VAR(uintptr_t, g_D3DDeviceGlobal, 0x00b4dbd0));
  vt = *reinterpret_cast<void***>(dev);
  reinterpret_cast<PFN_SetRS>(vt[50])(dev, 0x16U, 1U);

  CL_Fog_RestoreColor004e94f0();
  CL_Fog_SubmitPass2_004e97a0();
  CL_Gs_EmitAlphaTest00486040(0);
  CL_Stage_ClearBackBufferQuad();
}

// 0x00421e90 FUN_00421e90 (CL_Combat_PadFlags)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Combat_PadFlags(void) {
  const uint32_t p0_btn = CL_GLOBAL_PTR(uint32_t, g_PadBtnTrigArr, 0x00ad9cf8)[0];
  if ((p0_btn & 0x800U) != 0U) CL_GLOBAL_VAR(uint8_t, g_CombatPadFlag555c, 0x0067555c) = 1U;
  if ((p0_btn & 0x100U) != 0U) CL_GLOBAL_VAR(uint8_t, g_CombatPadFlag555d, 0x0067555d) = 1U;
}

extern "C" {
void CL_CDECL CL_Fx_ResetAllocCounters0042ecf0(void);
void CL_CDECL CL_Camera_UpdateFollow(void);
void CL_CDECL CL_Camera_FadeTimerTick(void);
void CL_CDECL CL_Combat_HitboxPass(void);
void CL_CDECL CL_SoulOrbs_Tick(void);
void CL_CDECL CL_Hud_Update0040efc0(void* player0);
void CL_CDECL CL_Hud_TickBannersAndMsgs00417490(void);
void CL_CDECL CL_FxTask_TickAll(void);
void CL_CDECL CL_Reticle_TickAngle004ece70(void);
void CL_CDECL CL_Reticle_UpdateLockTargets004ecc50(void);
void CL_CDECL CL_Unk00480490(void* obj);
void CL_CDECL CL_Sound_CheckActorEmitter004804e0(void* emitter_v);
void CL_CDECL CL_Combat_StageEventTick0042e3a0(void);
void CL_CDECL CL_Bgm_UpdateBattleStateThunk00480c10(void);
}

// 0x00421ec0 FUN_00421ec0 (CL_Combat_StepAndBuildQueues)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Combat_StepAndBuildQueues(void) {
  menu_slot_ref<uint8_t>(0x00ad63ecU) = menu_slot_ref<uint8_t>(0x00ad63edU);
  CL_Fx_ResetAllocCounters0042ecf0();
  if (CL_GLOBAL_VAR(uint32_t, g_GameUpdatePhase, 0x00acad58) == 0U) {
    CL_Enemy_CheckCleanup();
    CL_Actors_SyncDesc6C();
  }
  if (menu_slot_ref<uint8_t>(0x00ad63ecU) == 0U) {
    CL_StageCutscene_Tick();
    CL_Player_SyncTargetHud();
    CL_Gcs_Tick();
    CL_WaveSpawner_TickAll();
    CL_Actors_SyncPrevPos();
    CL_Player_LegionTick();
    CL_Actors_TickAll();
    CL_Actors_AdvanceMotionAll();
    CL_Deferred_FlushCallbacks();
    CL_Physics_StepAllActors();
    if (CL_GLOBAL_VAR(uint32_t, g_GameUpdatePhase, 0x00acad58) == 0U) {
      CL_Stage_ClearActorGridLists();
      uint32_t act_h = menu_slot_ref<uint32_t>(0x00ad6160U);
      while (act_h != 0U) { // 0x421f32: test %esi,%esi; je 0x421f53
        uint8_t* act = cl_ptr32_decode<uint8_t>(act_h);
        CL_Stage_UnbindActorSlot(act);
        CL_Stage_BindActorSlot(act, reinterpret_cast<const float*>(act + 0x750U));
        memcpy(&act_h, act + 0x0cU, 4U);
      }
    }
  }
  if (CL_GLOBAL_VAR(uint32_t, g_GameUpdatePhase, 0x00acad58) == 0U) {
    CL_Camera_UpdateFollow();
    CL_Camera_FadeTimerTick();
    CL_Camera_UpdateAll();
  }
  if (CL_GLOBAL_VAR(uint32_t, g_GameUpdatePhase, 0x00acad58) == 1U) {
    uint8_t* cam = cl_ptr32_decode<uint8_t>(CL_GLOBAL_VAR(uint32_t, g_ActiveCameraPtr, 0x00ad6408));
    CL_Scene_SetViewMat(reinterpret_cast<const float*>(cam + 0x1b0U));
  }
  CL_Stage_BuildRenderQueue();
  CL_Stage_ProcessVisibleActors();
  CL_Stage_ClearQueueSortTmp();
  if (CL_GLOBAL_VAR(uint32_t, g_GameUpdatePhase, 0x00acad58) != 1U) {
    CL_Enemy_TickAll();
  }
  if (menu_slot_ref<uint8_t>(0x00ad63ecU) == 0U) {
    CL_Combat_HitboxPass();
  }
  if (menu_slot_ref<uint8_t>(0x00ad2e8cU) != 2U) {
    CL_SoulOrbs_Tick();
  }
  CL_StageItems_TickAll();
  CL_StageObj_TickAll();
  if (CL_GLOBAL_VAR(uint32_t, g_GameUpdatePhase, 0x00acad58) == 0U) {
    const uint8_t* mc = reinterpret_cast<const uint8_t*>(
        CL_GLOBAL_PTR(uint32_t, g_MissionConfigWork, 0x00ad9b30));
    void* hud_player = CL_GLOBAL_PTR(uint32_t, g_Player0Buf, 0x00ad9f28);
    if (mc[0x0d] != 0U) {
      const uint8_t f = CL_GLOBAL_VAR(uint8_t, g_CoopSlotFlag_00afa7cc, 0x00afa7cc);
      hud_player = (f != 0U)
          ? static_cast<void*>(CL_GLOBAL_PTR(uint32_t, g_Player1Buf, 0x00adc030))
          : static_cast<void*>(CL_GLOBAL_PTR(uint32_t, g_Player0Buf, 0x00ad9f28));
    }
    CL_Hud_Update0040efc0(hud_player);
    CL_Hud_TickBannersAndMsgs00417490();
  }
  if (CL_GLOBAL_VAR(uint32_t, g_GameUpdatePhase, 0x00acad58) != 1U) {
    CL_FxTask_TickAll();
  }
  CL_Camera_SetCutsceneFlag(1U);
  if (CL_GLOBAL_VAR(uint32_t, g_GameUpdatePhase, 0x00acad58) == 0U) {
    CL_Reticle_TickAngle004ece70();
  }
  if (CL_GLOBAL_VAR(uint32_t, g_GameUpdatePhase, 0x00acad58) == 1U) {
    CL_Reticle_UpdateLockTargets004ecc50();
    CL_Unk00480490(menu_slot_base(0x00ad2e58U));
    CL_Sound_CheckActorEmitter004804e0(menu_slot_base(0x00ad2e58U));
  }
  CL_Combat_StageEventTick0042e3a0();
  CL_Camera_SetCutsceneFlag(0U);
  if (CL_GLOBAL_VAR(uint32_t, g_GameUpdatePhase, 0x00acad58) == 1U) {
    CL_Bgm_UpdateBattleStateThunk00480c10();
  }
  menu_slot_ref<uint8_t>(0x00ad63eeU) &= 0x7fU;
}

extern "C" {
void     CL_CDECL CL_ActorList_DestroyGroup(int32_t group_id);                           // 0x00501f60
void     CL_CDECL CL_Bgm_StopThunk(void);                                                // 0x00481970
void     CL_CDECL CL_Sound_StopAllChannelsThunk00481880(void);                           // 0x00481880
uint32_t CL_CDECL CL_Item_Pickup(int32_t item_id, int32_t mode);                         // 0x00508400
void     CL_CDECL CL_Gcs_PostEvent(uint32_t event_id);                                   // 0x0042e1f0
void     CL_CDECL CL_Unk0040f120(int32_t flag);                                          // 0x0040f120
void     CL_CDECL CL_Gcs_QueueBanner(uint32_t banner_id);                                // 0x0042f120
void     CL_CDECL CL_Squad_Recall(void* player_obj, int32_t mode);                       // 0x00509550
void     CL_CDECL CL_Bgm_FadeOutThunk(int32_t fade_frames);                              // 0x00481960
void     CL_CDECL CL_Bgm_FadeAllThunk(int32_t master_vol, int32_t fade_frames);          // 0x00481980
void     CL_CDECL CL_Bgm_SwitchBattleTrack(int32_t battle_mode);                         // 0x00482800
void     CL_CDECL CL_Actor_ResetMotionFields(uint8_t* act);                              // 0x00480430
float    CL_CDECL CL_Vec3_DistXZSq(const float* a, const float* b);                      // 0x004fcc60
float    CL_CDECL CL_Math_Fabs(float x);                                                 // 0x004fd4b0
void*    CL_CDECL CL_Handle_Resolve(uint32_t handle);                                    // 0x004eb000
void     CL_CDECL CL_Vec4_AddProxy(float* out, const float* a, const float* b);          // 0x004fd020
void     CL_CDECL CL_Vec4_SubProxy(float* out, const float* a, const float* b);          // 0x004fd040
int32_t  CL_CDECL CL_Stage_PointInConvexPoly(const float* pt, const float* nrm, const float* verts, int32_t n); // 0x00502de0
int32_t  CL_CDECL CL_Stage_CheckWall(float* out_pos, const float* p0, const float* p1, const float* params);    // 0x00503fb0
void     CL_CDECL CL_Vec3_TransformVec4W(float* out, const float* m, const float* v4);   // 0x005441c0
float    CL_CDECL CL_Vec3_Length(const float* v);                                        // 0x00544310
}

static const int16_t kGridStep_00598480[20] = {
  -20656, -1, -16,  1,
  -21744,  1, -16, -1,
   10064, -1,  16,  1,
    8976,  1,  16, -1,
       0, 16,   1,-16,
};

static const float kItemPickupBounds_005984b8[64][3] = {
  { 0.0f,   0.0f, 16.0f }, { 0.0f,   0.0f, 16.0f }, { 0.0f,   0.0f, 16.0f }, { 0.0f,   0.0f, 16.0f },
  { 0.0f,   0.0f, 16.0f }, { 0.0f, -11.0f, 64.0f }, { 0.0f, -11.0f, 64.0f }, { 0.0f, -11.0f, 64.0f },
  { 0.0f, -11.0f, 64.0f }, { 0.0f, -11.0f, 64.0f }, { 0.0f, -11.0f, 64.0f }, { 0.0f, -11.0f, 64.0f },
  { 0.0f, -11.0f, 64.0f }, { 0.0f, -11.0f, 64.0f }, { 0.0f, -11.0f, 64.0f }, { 0.0f, -11.0f, 64.0f },
  { 0.0f, -20.0f, 64.0f }, { 0.0f, -20.0f, 64.0f }, { 0.0f, -20.0f, 64.0f }, { 0.0f,   0.0f, 16.0f },
  { 0.0f, -20.0f, 64.0f }, { 0.0f, -20.0f, 64.0f }, { 0.0f, -20.0f, 64.0f }, { 0.0f, -20.0f, 64.0f },
  { 0.0f,   0.0f, 16.0f }, { 0.0f, -11.0f, 64.0f }, { 0.0f, -11.0f, 64.0f }, { 0.0f, -11.0f, 64.0f },
  { 0.0f, -11.0f, 64.0f }, { 0.0f, -11.0f, 64.0f }, { 0.0f, -11.0f, 64.0f }, { 0.0f, -11.0f, 64.0f },
  { 0.0f,   0.0f, 16.0f }, { 0.0f,   0.0f, 16.0f }, { 0.0f,   0.0f, 16.0f }, { 0.0f,   0.0f, 16.0f },
  { 0.0f,   0.0f, 16.0f }, { 0.0f, -11.0f, 64.0f }, { 0.0f, -11.0f, 64.0f }, { 0.0f, -11.0f, 64.0f },
  { 0.0f,  -6.0f, 64.0f }, { 0.0f, -11.0f, 64.0f }, { 0.0f,  -6.0f, 64.0f }, { 0.0f, -11.0f, 64.0f },
  { 0.0f,  -7.0f, 64.0f }, { 0.0f, -11.0f, 64.0f }, { 0.0f,  -6.0f, 64.0f }, { 0.0f,  -7.0f, 64.0f },
  { 0.0f,   0.0f, 16.0f }, { 0.0f,   0.0f, 16.0f }, { 0.0f,   0.0f, 16.0f }, { 0.0f, -20.0f, 64.0f },
  { 0.0f,   0.0f, 16.0f }, { 0.0f,   0.0f, 16.0f }, { 0.0f,   0.0f, 16.0f }, { 0.0f,   0.0f, 16.0f },
  { 0.0f,   0.0f, 16.0f }, { 0.0f, -11.0f, 64.0f }, { 0.0f,  -6.0f, 64.0f }, { 0.0f, -11.0f, 64.0f },
  { 0.0f, -11.0f, 64.0f }, { 0.0f, -11.0f, 64.0f }, { 0.0f, -11.0f, 64.0f }, { 0.0f,   0.0f, 16.0f },
};

static const uint16_t kTutDelay_00591602[56] = {
   0, 30, 30, 30, 30, 30, 30,  0, 60,  0, 60,  0, 60, 60,  0,  0,
  30,  0, 30,  0,  0,  0,  6, 30, 30, 30, 30, 30, 30, 30, 30, 30,
  30,  0, 60,  0,  0, 60,  0,  0, 60,  0, 60,  0,  0, 60, 60,  0,
   0,  0,  0,  0,  0,  0,  0,  0,
};

static const int32_t kCubeFaces_0060312c[24] = {
  0, 1, 3, 2,  1, 5, 7, 3,  5, 4, 6, 7,
  4, 0, 2, 6,  4, 5, 1, 0,  2, 3, 7, 6,
};

static const uint32_t kReticleWallParams_005d8288[8] = {
  0U, 0U, 0U, 0x3f800000U, 2U, 0U, 0U, 0U,
};

// 0x00424ec0 FUN_00424ec0 (CL_Combat_ReturnToGameMode00424ec0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Combat_ReturnToGameMode00424ec0(void) {
  CL_GameMode_Advance();
  CL_Task_YieldSwitch(
      reinterpret_cast<uintptr_t>(&CL_GameMode_Tick),
      reinterpret_cast<uintptr_t>(&CL_GameMode_DummyIdle),
      reinterpret_cast<uintptr_t>(&CL_GameMode_Exit));
}

// 0x00420f60 FUN_00420f60 (CL_Combat_ExitToGameMode00420f60)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Combat_ExitToGameMode00420f60(void) {
#if defined(CL_VITA)
  const uint8_t* mc_d = reinterpret_cast<const uint8_t*>(
      CL_GLOBAL_PTR(uint32_t, g_MissionConfigWork, 0x00ad9b30));
  const int16_t* gm_d = reinterpret_cast<const int16_t*>(
      CL_GLOBAL_PTR(uint32_t, g_GameModeWork, 0x00ad99a0));
  cl_plat_diag_log("Combat_ExitToGameMode stg=%u gm=(%d,%d,%d)",
                   static_cast<unsigned>(mc_d[0x10]),
                   static_cast<int>(gm_d[0]), static_cast<int>(gm_d[1]), static_cast<int>(gm_d[2]));
#endif
  CL_ActorList_DestroyGroup(0);
  CL_Stage_ClearRenderLists(2);
  CL_Bgm_StopThunk();
  CL_Sound_StopAllChannelsThunk00481880();
  CL_GLOBAL_VAR(uint32_t, g_D3DRenderPrimitiveReady, 0x005d6344) = 1U;
  CL_Combat_ReturnToGameMode00424ec0();
}

// 0x00420f80 FUN_00420f80 (CL_Combat_NextSubStage00420f80)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Combat_NextSubStage00420f80(void) {
  CL_ActorList_DestroyGroup(0);
  CL_Stage_ClearRenderLists(2);
  uint8_t* mc = reinterpret_cast<uint8_t*>(
      CL_GLOBAL_PTR(uint32_t, g_MissionConfigWork, 0x00ad9b30));
  mc[0x10U] = menu_slot_ref<uint8_t>(0x00ad63ebU);
  memcpy(CL_GLOBAL_PTR(uint32_t, g_MissionConfigSaved, 0x00ad0448), mc, 0x70U * 4U);
  CL_GLOBAL_VAR(uint8_t, g_LoadNowLoadingFlag, 0x00675552) = 0U;
  menu_slot_ref<uint16_t>(0x00ad2e18U) = 0U;
  menu_slot_ref<uint16_t>(0x00ad2e1aU) = 0U;
}

// 0x0042e370 FUN_0042e370 (CL_Combat_CheckExitOrRetry)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Combat_CheckExitOrRetry(void) {
  if (menu_slot_ref<uint8_t>(0x00ad63ecU) != 0U) return;
  if (menu_slot_ref<uint8_t>(0x00ad61c2U) == 0U) return;
  if (menu_slot_ref<uint8_t>(0x00ad63ebU) != 0U) {
    CL_Combat_NextSubStage00420f80();
  } else {
    CL_Combat_ExitToGameMode00420f60();
  }
}

// 0x00420fd0 FUN_00420fd0 (CL_Combat_EnterGameOver00420fd0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Combat_EnterGameOver00420fd0(void) {
  menu_slot_ref<uint16_t>(0x00ad2e18U) = 2U;
  menu_slot_ref<uint16_t>(0x00ad2e1aU) = 0U;
}

// 0x00505440 FUN_00505440 (CL_Stage_CheckItemPickups00505440)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Stage_CheckItemPickups00505440(void) {
  uint8_t* p0 = reinterpret_cast<uint8_t*>(
      CL_GLOBAL_PTR(uint32_t, g_Player0Buf, 0x00ad9f28));
  uint32_t cell_h = 0U;
  memcpy(&cell_h, p0 + 0x18U, 4U);
  uint8_t* cell = cl_ptr32_decode<uint8_t>(cell_h);
  const uint32_t quad = static_cast<uint32_t>(p0[0x1dU]);
  const int16_t* step_p = &kGridStep_00598480[quad * 4U];
  const float* p0_pos = reinterpret_cast<const float*>(p0 + 0x750U);
  typedef void (CL_CDECL *ItemCbFn)(void*, int32_t);

  for (int32_t pass = 0; pass < 4; ++pass) {
    uint32_t item_h = 0U;
    memcpy(&item_h, cell + 0x94U, 4U);
    while (item_h != 0U) {
      uint8_t* item = cl_ptr32_decode<uint8_t>(item_h);
      uint32_t next_h = 0U;
      memcpy(&next_h, item + 0x14U, 4U);
      int16_t item_id = 0;
      memcpy(&item_id, item + 0x8ecU, 2U);
      if (item_id != 0) {
        const float* bnd = kItemPickupBounds_005984b8[static_cast<int32_t>(item_id)];
        float item_y = 0.0f;
        memcpy(&item_y, item + 0x44U, 4U);
        if ((bnd[1] + item_y) < p0_pos[1] &&
            (item_y + bnd[0]) > (p0_pos[1] - 14.0f) &&
            CL_Vec3_DistXZSq(p0_pos, reinterpret_cast<const float*>(item + 0x40U)) < bnd[2]) {
          if (CL_Item_Pickup(static_cast<int32_t>(item_id), 0) != 0U) {
            uint16_t ev_id = 0U;
            memcpy(&ev_id, item + 0x8eeU, 2U);
            CL_Gcs_PostEvent(static_cast<uint32_t>(ev_id));
            const int16_t z16 = 0;
            memcpy(item + 0x8ecU, &z16, 2U);
            uint32_t desc_h = 0U;
            memcpy(&desc_h, item + 0x24U, 4U);
            const uint8_t* desc = cl_ptr32_decode<const uint8_t>(desc_h);
            uint32_t cb_h = 0U;
            memcpy(&cb_h, desc + 0x18U, 4U);
            if (cb_h != 0U) { // 0x505515: cmpl %ebp,0x18(%ecx); je 0x505524
              reinterpret_cast<ItemCbFn>(cl_ptr32_decode<void>(cb_h))(item, 0);
            }
          }
        }
      }
      item_h = next_h;
    }
    ++step_p;
    cell += static_cast<ptrdiff_t>(*step_p) * 0xa0;
  }
}

// 0x00488330 FUN_00488330 (CL_FxBlur_SetGameOver00488330)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_FxBlur_SetGameOver00488330(void) {
  uint8_t* bp = CL_GLOBAL_PTR(uint8_t, g_FxBlurParams_0069d270, 0x0069d270);
  uint32_t& flg = CL_GLOBAL_VAR(uint32_t, g_FxBlurActive_0079e0a4, 0x0079e0a4);
  flg = (flg & 0xffff0000U) | 1U;
  bp[0] = (bp[1] != 0U) ? 1U : 0U;
  bp[1] = 7U;
}

// 0x00416890 FUN_00416890 (CL_StageClearBanner_Init00416890)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_StageClearBanner_Init00416890(void) {
  uint8_t* b = CL_GLOBAL_PTR(uint8_t, g_BannerStageClear_00673ae8, 0x00673ae8);
  memset(b, 0, 28U);
  CL_Unk0040f120(0);
  b[0x1cU] = 0U;
}

// 0x004168f0 FUN_004168f0 (CL_StageClearBanner_Tick004168f0)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_StageClearBanner_Tick004168f0(void) {
  uint8_t* b = CL_GLOBAL_PTR(uint8_t, g_BannerStageClear_00673ae8, 0x00673ae8);
  const uint32_t* trig = CL_GLOBAL_PTR(uint32_t, g_PadBtnTrigArr, 0x00ad9cf8);
  if (((trig[0] | trig[1]) & 0x0800U) != 0U) {
    b[0x1cU] = 1U;
  }
  switch (b[0]) {
    case 0U: {
      int32_t v = 0;
      memcpy(&v, b + 0x04U, 4U);
      v += 0x0c;
      memcpy(b + 0x04U, &v, 4U);
      if (v >= 0x60) {
        v = 0x60;
        memcpy(b + 0x04U, &v, 4U);
        b[0] = static_cast<uint8_t>(b[0] + 1U);
        const int32_t z = 0, w512 = 0x200;
        memcpy(b + 0x0cU, &z, 4U);
        memcpy(b + 0x10U, &z, 4U);
        memcpy(b + 0x14U, &w512, 4U);
        memcpy(b + 0x18U, &w512, 4U);
      }
      break;
    }
    case 1U: {
      int32_t v14 = 0, v10 = 0;
      memcpy(&v14, b + 0x14U, 4U);
      memcpy(&v10, b + 0x10U, 4U);
      v14 -= 0x20;
      v10 += 0x20;
      memcpy(b + 0x14U, &v14, 4U);
      memcpy(b + 0x10U, &v10, 4U);
      if (v10 >= 0x200) {
        const int32_t w512 = 0x200, z = 0;
        memcpy(b + 0x10U, &w512, 4U);
        memcpy(b + 0x0cU, &z, 4U);
        b[0] = static_cast<uint8_t>(b[0] + 1U);
      }
      break;
    }
    case 2U: {
      uint8_t a = static_cast<uint8_t>(b[0x0aU] + 0x10U);
      b[0x0aU] = a;
      if (a >= 0x80U) {
        b[0x0aU] = 0x80U;
        const uint16_t t = 0xd2U;
        memcpy(b + 0x08U, &t, 2U);
        b[0] = static_cast<uint8_t>(b[0] + 1U);
      }
      break;
    }
    case 3U: {
      uint16_t t = 0U;
      memcpy(&t, b + 0x08U, 2U);
      --t;
      memcpy(b + 0x08U, &t, 2U);
      if (t == 0U || (((trig[0] | trig[1]) & 0x0800U) != 0U) || b[0x1cU] == 1U) {
        b[0] = static_cast<uint8_t>(b[0] + 1U);
      }
      break;
    }
    case 4U: {
      uint8_t a = static_cast<uint8_t>(b[0x0aU] - 0x10U);
      b[0x0aU] = a;
      if (a <= 0x10U) {
        b[0x0aU] = 0U;
        b[0] = static_cast<uint8_t>(b[0] + 1U);
      }
      break;
    }
    case 5U: {
      int32_t v = 0;
      memcpy(&v, b + 0x04U, 4U);
      v -= 0x0c;
      memcpy(b + 0x04U, &v, 4U);
      if (v <= 0x0c) {
        CL_Unk0040f120(1);
        return 0;
      }
      break;
    }
    default:
      break;
  }
  b[0x1dU] = 1U;
  return 1;
}

// 0x00418d40 FUN_00418d40 (CL_TutMsg_IsActive00418d40)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_TutMsg_IsActive00418d40(void) {
  const uint8_t* st = CL_GLOBAL_PTR(uint8_t, g_HudMsgBannerState_00673b60, 0x00673b60);
  return (st[1] != 0U) ? 1 : 0;
}

// 0x00418d10 FUN_00418d10 (CL_TutMsg_Trigger00418d10)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_TutMsg_Trigger00418d10(int32_t msg_id) {
  if (msg_id < 0 || msg_id >= 0x36) return 0;
  uint8_t* st = CL_GLOBAL_PTR(uint8_t, g_HudMsgBannerState_00673b60, 0x00673b60);
  if (st[1] != 0U) return 0;
  st[0] = static_cast<uint8_t>(msg_id);
  return 1;
}

// 0x0042f1a0 FUN_0042f1a0 (CL_TutMsg_TickQueue0042f1a0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_TutMsg_TickQueue0042f1a0(void) {
  const uint8_t* cfg8 = reinterpret_cast<const uint8_t*>(
      CL_GLOBAL_PTR(uint32_t, g_GameConfig, 0x00ad0410));
  uint8_t enabled = (cfg8[0x15U] == 0U) ? 1U : 0U;
  menu_slot_ref<uint8_t>(0x00ad63d5U) = enabled;
  const uint8_t st = menu_slot_ref<uint8_t>(0x00ad63d7U);
  if (st == 0U) {
    if (enabled == 0U) {
      menu_slot_ref<uint8_t>(0x00ad63d4U) = 0U;
      menu_slot_ref<uint8_t>(0x00ad63d9U) = 0U;
      menu_slot_ref<uint8_t>(0x00ad63d8U) = 0U;
      menu_slot_ref<uint16_t>(0x00ad63d2U) = 0U;
      return;
    }
    const uint8_t* p0 = reinterpret_cast<const uint8_t*>(
        CL_GLOBAL_PTR(uint32_t, g_Player0Buf, 0x00ad9f28));
    int16_t cur_hp = 0;
    memcpy(&cur_hp, p0 + 0x1e0cU, 2U);
    if (cur_hp > 0) {
      const uint8_t* mc = reinterpret_cast<const uint8_t*>(
          CL_GLOBAL_PTR(uint32_t, g_MissionConfigWork, 0x00ad9b30));
      const uint32_t char_idx = static_cast<uint32_t>(mc[0x0eU]);
      int16_t max_hp = 1;
      memcpy(&max_hp, mc + 0x5aU + char_idx * 24U, 2U);
      if (((static_cast<int32_t>(cur_hp) << 12) / static_cast<int32_t>(max_hp)) <= 0x400) {
        CL_Gcs_QueueBanner(0x10U);
        enabled = menu_slot_ref<uint8_t>(0x00ad63d5U);
      }
    }
    if (menu_slot_ref<uint8_t>(0x00ad63d9U) == 0U) {
      return;
    }
    uint8_t qhead = menu_slot_ref<uint8_t>(0x00ad63d8U);
    const uint8_t bid = menu_slot_ref<uint8_t>(0x00ad63daU + static_cast<uint32_t>(qhead));
    menu_slot_ref<uint8_t>(0x00ad63d6U) = bid;
    menu_slot_ref<uint8_t>(0x00ad63d7U) = static_cast<uint8_t>(menu_slot_ref<uint8_t>(0x00ad63d7U) + 1U);
    menu_slot_ref<uint16_t>(0x00ad63d2U) = kTutDelay_00591602[bid];
    menu_slot_ref<uint8_t>(0x00ad63d9U) = static_cast<uint8_t>(menu_slot_ref<uint8_t>(0x00ad63d9U) - 1U);
    menu_slot_ref<uint8_t>(0x00ad63d8U) = static_cast<uint8_t>((qhead + 1U) & 0x0fU);
    // Fall through into state 1 (42f2cf)
  } else if (st == 2U) {
    if (CL_TutMsg_IsActive00418d40() == 0) {
      menu_slot_ref<uint8_t>(0x00ad63d7U) = 0U;
      menu_slot_ref<uint8_t>(0x00ad63edU) &= static_cast<uint8_t>(~0x10U);
      menu_slot_ref<uint8_t>(0x00ad63eeU) &= static_cast<uint8_t>(~0x10U);
    }
    return;
  } else if (st != 1U) {
    return;
  }

  // State 1 (and fallthrough from state 0)
  if (enabled == 0U) {
    menu_slot_ref<uint8_t>(0x00ad63d7U) = 0U;
    return;
  }
  uint16_t& dly = menu_slot_ref<uint16_t>(0x00ad63d2U);
  if (dly != 0U) {
    --dly;
    return;
  }
  menu_slot_ref<uint8_t>(0x00ad63d7U) = static_cast<uint8_t>(menu_slot_ref<uint8_t>(0x00ad63d7U) + 1U);
  menu_slot_ref<uint8_t>(0x00ad63edU) |= 0x10U;
  menu_slot_ref<uint8_t>(0x00ad63eeU) |= 0x10U;
  CL_TutMsg_Trigger00418d10(static_cast<int32_t>(menu_slot_ref<uint8_t>(0x00ad63d6U)) - 1);
}

// 0x0042e3a0 FUN_0042e3a0 (CL_Combat_StageEventTick0042e3a0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Combat_StageEventTick0042e3a0(void) {
  if (CL_GLOBAL_VAR(uint32_t, g_GameUpdatePhase, 0x00acad58) != 0U) return;

  uint8_t* mc = reinterpret_cast<uint8_t*>(
      CL_GLOBAL_PTR(uint32_t, g_MissionConfigWork, 0x00ad9b30));
  uint8_t* p0 = reinterpret_cast<uint8_t*>(
      CL_GLOBAL_PTR(uint32_t, g_Player0Buf, 0x00ad9f28));

  if (menu_slot_ref<uint8_t>(0x00ad63ecU) == 0U) {
    if (menu_slot_ref<uint8_t>(0x00ad6384U) == 0U &&
        menu_slot_ref<uint8_t>(0x00ad61c2U) == 0U &&
        menu_slot_ref<uint8_t>(0x00ad6377U) != 2U) {
      if (menu_slot_ref<uint8_t>(0x00ad614aU) == 0U) {
        uint32_t& t0 = menu_slot_ref<uint32_t>(0x00ad635cU);
        if (++t0 == 0U) t0 = 0xffffffffU;
        uint32_t t1 = 0U, t2 = 0U;
        memcpy(&t1, mc + 0x1cU, 4U);
        if (++t1 == 0U) t1 = 0xffffffffU;
        memcpy(mc + 0x1cU, &t1, 4U);
        memcpy(&t2, mc + 0x88U, 4U);
        if (++t2 == 0U) t2 = 0xffffffffU;
        memcpy(mc + 0x88U, &t2, 4U);
      }
      if (menu_slot_ref<uint8_t>(0x00ad6376U) != 0U ||
          (menu_slot_ref<uint8_t>(0x00ad6148U) != 0U &&
           menu_slot_ref<int16_t>(0x00ad6150U) > 0)) {
        uint32_t t3 = 0U;
        memcpy(&t3, mc + 0x8cU, 4U);
        if (++t3 == 0U) t3 = 0xffffffffU;
        memcpy(mc + 0x8cU, &t3, 4U);
      }
    }

    uint16_t& t_be = menu_slot_ref<uint16_t>(0x00ad63beU);
    if (t_be != 0U) {
      --t_be;
    } else {
      menu_slot_ref<uint16_t>(0x00ad63c0U) = 0U;
    }
    uint16_t& t_4c = menu_slot_ref<uint16_t>(0x00ad614cU);
    if (t_4c != 0U) {
      --t_4c;
    }

    uint8_t* pwork = CL_GLOBAL_PTR(uint8_t, g_PlayerWorkVars, 0x00681320);
    uint32_t buff_tmr = 0U;
    memcpy(&buff_tmr, pwork + 0x44U, 4U);
    const uint8_t char_idx = mc[0x0eU];
    if (buff_tmr != 0U && char_idx == 0U) {
      --buff_tmr;
      memcpy(pwork + 0x44U, &buff_tmr, 4U);
      p0[0x22U] |= 0x20U;
      const uint16_t atk = 0x400U, z0 = 0U, def = 0x270fU;
      memcpy(p0 + 0x190U, &atk, 2U);
      memcpy(p0 + 0x1dfeU, &z0, 2U);
      memcpy(p0 + 0x1e00U, &def, 2U);
    } else {
      const uint16_t z0 = 0U;
      memcpy(p0 + 0x1dfeU, &z0, 2U);
      p0[0x22U] &= static_cast<uint8_t>(~0x20U);
      uint16_t base_atk = 0U;
      memcpy(&base_atk, mc + 0x62U + static_cast<size_t>(char_idx) * 24U, 2U);
      memcpy(p0 + 0x190U, &base_atk, 2U);
      uint32_t hp_cfg_h = 0U;
      memcpy(&hp_cfg_h, p0 + 0x1e2cU, 4U);
      const uint8_t* hp_cfg = cl_ptr32_decode<const uint8_t>(hp_cfg_h);
      uint16_t base_def = 0U;
      memcpy(&base_def, hp_cfg + 2U, 2U);
      memcpy(p0 + 0x1e00U, &base_def, 2U);
    }

    uint16_t p0_cid = 0U;
    memcpy(&p0_cid, p0 + 0x1ceU, 2U);
    const uint32_t diff = static_cast<uint32_t>(mc[0x09U]);
    const uint32_t row_off = (static_cast<uint32_t>(p0_cid) * 3U + diff) * 0x10U;
    const uint8_t* cfg_tbl = cl_ptr32_decode<const uint8_t>(menu_slot_ref<uint32_t>(0x00ad62b8U));
    int16_t def_scale = 0;
    if (mc[0x04U] != 0U) {
      if (menu_slot_ref<uint8_t>(0x00ad2e91U) != 0U) {
        memcpy(&def_scale, cfg_tbl + row_off + 0x3714U, 2U);
      } else {
        memcpy(&def_scale, cfg_tbl + row_off + 0x3712U, 2U);
      }
    } else {
      memcpy(&def_scale, cfg_tbl + row_off + 0x3710U, 2U);
    }
    int16_t mc_def = 0;
    memcpy(&mc_def, mc + 0x5eU + static_cast<size_t>(char_idx) * 24U, 2U);
    const uint16_t final_def = static_cast<uint16_t>(
        (static_cast<int32_t>(mc_def) * static_cast<int32_t>(def_scale)) >> 12);
    memcpy(p0 + 0x192U, &final_def, 2U);

    if (menu_slot_ref<uint8_t>(0x00ad61c2U) == 0U) {
      uint16_t p0_hp = 0U;
      memcpy(&p0_hp, p0 + 0x1e0cU, 2U);
      if (p0_hp == 0U) {
        if (menu_slot_ref<uint8_t>(0x00ad6375U) == 0U) {
          menu_slot_ref<uint8_t>(0x00ad6375U) = 1U;
          menu_slot_ref<uint8_t>(0x00ad63eeU) |= 4U;
        }
      } else {
        CL_Stage_CheckItemPickups00505440();
        CL_Gcs_TickRegionTriggers();
        const uint8_t* gcfg8 = reinterpret_cast<const uint8_t*>(
            CL_GLOBAL_PTR(uint32_t, g_GameConfig, 0x00ad0410));
        const uint8_t tut_en = (gcfg8[0x15U] == 0U) ? 1U : 0U;
        menu_slot_ref<uint8_t>(0x00ad63d5U) = tut_en;
        if (tut_en != 0U && menu_slot_ref<uint8_t>(0x00ad63d4U) != 0U) {
          uint16_t& d_tmr = menu_slot_ref<uint16_t>(0x00ad63d0U);
          if (d_tmr != 0U) {
            --d_tmr;
          } else {
            CL_Gcs_QueueBanner(static_cast<uint32_t>(menu_slot_ref<uint8_t>(0x00ad63d4U)));
            menu_slot_ref<uint8_t>(0x00ad63d4U) = 0U;
          }
        }
        uint16_t& ts_tmr = menu_slot_ref<uint16_t>(0x00ad638cU);
        if (ts_tmr != 0U) {
          --ts_tmr;
          menu_slot_ref<uint8_t>(0x00ad638aU) = 1U;
        } else {
          menu_slot_ref<uint8_t>(0x00ad638aU) = 0U;
        }
        if (menu_slot_ref<uint8_t>(0x00ad6384U) != 0U) {
          menu_slot_ref<uint8_t>(0x00ad638aU) = 0U;
        }
      }
    }

    const uint8_t d_st = menu_slot_ref<uint8_t>(0x00ad6375U);
    if (d_st == 1U) {
      CL_Squad_Recall(p0, 0);
      menu_slot_ref<uint8_t>(0x00ad63eeU) |= 4U;
      CL_FxBlur_SetGameOver00488330();
      menu_slot_ref<uint16_t>(0x00ad2e2cU) = 0xd2U;
      menu_slot_ref<uint8_t>(0x00ad6375U) = 2U;
      CL_Bgm_FadeOutThunk(0x3c0);
    } else if (d_st == 2U) {
      uint16_t& go_tmr = menu_slot_ref<uint16_t>(0x00ad2e2cU);
      if (go_tmr != 0U) {
        --go_tmr;
      } else {
        menu_slot_ref<uint8_t>(0x00ad63eeU) &= static_cast<uint8_t>(~4U);
        CL_Combat_EnterGameOver00420fd0();
        menu_slot_ref<uint8_t>(0x00ad6375U) = 3U;
        CL_Sound_StopAllChannelsThunk00481880();
      }
    }
  }

  uint16_t& fade_n = menu_slot_ref<uint16_t>(0x00ad61b0U);
  const uint8_t paused = menu_slot_ref<uint8_t>(0x00ad63ecU);
  if (fade_n != 0U) {
    if (paused == 0U) {
      const uint32_t cur_c = menu_slot_ref<uint32_t>(0x00ad61a8U);
      const uint32_t tgt_c = menu_slot_ref<uint32_t>(0x00ad61acU);
      const int32_t steps = static_cast<int32_t>(fade_n);
      const int32_t c3 = static_cast<int32_t>((cur_c >> 24) & 0xffU);
      const int32_t c2 = static_cast<int32_t>((cur_c >> 16) & 0xffU);
      const int32_t c1 = static_cast<int32_t>((cur_c >> 8) & 0xffU);
      const int32_t c0 = static_cast<int32_t>(cur_c & 0xffU);
      const uint32_t n3 = static_cast<uint32_t>((static_cast<int32_t>((tgt_c >> 24) & 0xffU) - c3) / steps + c3) & 0xffU;
      const uint32_t n2 = static_cast<uint32_t>((static_cast<int32_t>((tgt_c >> 16) & 0xffU) - c2) / steps + c2) & 0xffU;
      const uint32_t n1 = static_cast<uint32_t>((static_cast<int32_t>((tgt_c >> 8) & 0xffU) - c1) / steps + c1) & 0xffU;
      const uint32_t n0 = static_cast<uint32_t>((static_cast<int32_t>(tgt_c & 0xffU) - c0) / steps + c0) & 0xffU;
      menu_slot_ref<uint32_t>(0x00ad61a8U) = (n3 << 24) | (n2 << 16) | (n1 << 8) | n0;
      --fade_n;
      menu_slot_ref<uint8_t>(0x00ad63eeU) |= 0x20U;
    }
  } else if (paused == 0U) {
    menu_slot_ref<uint8_t>(0x00ad63eeU) &= static_cast<uint8_t>(~0x20U);
  }

  if (menu_slot_ref<uint8_t>(0x00ad6375U) == 0U &&
      menu_slot_ref<uint8_t>(0x00ad61c2U) == 0U) {
    uint8_t& cd = menu_slot_ref<uint8_t>(0x00ad63cdU);
    if (cd != 0U) {
      menu_slot_ref<uint8_t>(0x00ad63edU) |= 2U;
      --cd;
    } else {
      menu_slot_ref<uint8_t>(0x00ad63edU) &= static_cast<uint8_t>(~2U);
    }
    if (((menu_slot_ref<uint8_t>(0x00ad63edU) | menu_slot_ref<uint8_t>(0x00ad63ecU)) & 0xbfU) == 0U) {
      const uint8_t c_st = menu_slot_ref<uint8_t>(0x00ad6377U);
      if (c_st == 1U) {
        menu_slot_ref<uint8_t>(0x00ad63eeU) |= 0x40U;
        menu_slot_ref<uint8_t>(0x00ad6377U) = 2U;
        CL_StageClearBanner_Init00416890();
        if (CL_StageClearBanner_Tick004168f0() == 0) {
          menu_slot_ref<uint8_t>(0x00ad6377U) = 0U;
          menu_slot_ref<uint8_t>(0x00ad63eeU) &= static_cast<uint8_t>(~0x40U);
        }
      } else if (c_st == 2U) {
        if (CL_StageClearBanner_Tick004168f0() == 0) {
          menu_slot_ref<uint8_t>(0x00ad6377U) = 0U;
          menu_slot_ref<uint8_t>(0x00ad63eeU) &= static_cast<uint8_t>(~0x40U);
        }
      }
    }
    if (((menu_slot_ref<uint8_t>(0x00ad63edU) | menu_slot_ref<uint8_t>(0x00ad63ecU)) & 0xefU) == 0U) {
      CL_TutMsg_TickQueue0042f1a0();
    }
  }
  menu_slot_ref<uint8_t>(0x00ad63c6U) = 1U;
}

// 0x0042ecf0 FUN_0042ecf0 (CL_Fx_ResetAllocCounters0042ecf0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Fx_ResetAllocCounters0042ecf0(void) {
  menu_slot_ref<uint32_t>(0x00ad6350U) = 0U;
  CL_GLOBAL_VAR(int32_t, g_DeferredCallCount, 0x00678978) = 0;
}

// 0x004804e0 FUN_004804e0 (CL_Sound_CheckActorEmitter004804e0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Sound_CheckActorEmitter004804e0(void* emitter_v) {
  uint8_t* em = reinterpret_cast<uint8_t*>(emitter_v);
  uint32_t h = 0U;
  memcpy(&h, em + 0x48U, 4U);
  uint8_t* act = reinterpret_cast<uint8_t*>(CL_Handle_Resolve(h));
  if (act != nullptr) { // 0x4804f4: test %esi,%esi; je 0x480552
    int16_t hp = 0;
    memcpy(&hp, act + 0x1e0cU, 2U);
    if (hp > 0) {
      const uint8_t* p0 = reinterpret_cast<const uint8_t*>(
          CL_GLOBAL_PTR(uint32_t, g_Player0Buf, 0x00ad9f28));
      const float d2 = CL_Vec3_DistXZSq(
          reinterpret_cast<const float*>(act + 0x750U),
          reinterpret_cast<const float*>(p0 + 0x750U));
      if (d2 <= 65536.0f) {
        uint16_t cid = 0U;
        memcpy(&cid, act + 0x1ceU, 2U);
        if (cid == 0x12U) return;
        float ay = 0.0f, py = 0.0f;
        memcpy(&ay, act + 0x754U, 4U);
        memcpy(&py, p0 + 0x754U, 4U);
        if (CL_Math_Fabs(ay - py) <= 128.0f) return;
      }
    }
  }
  CL_Actor_ResetMotionFields(em);
}

// 0x00482720 FUN_00482720 (CL_Bgm_UpdateBattleState00482720)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Bgm_UpdateBattleState00482720(void) {
  const int32_t cur_track = CL_GLOBAL_VAR(int32_t, g_BgmBattleState, 0x00683bc0);
  if (cur_track >= 0) {
    const int32_t want = (menu_slot_ref<uint8_t>(0x00ad2e91U) != 0U) ? 1 : 0;
    if (cur_track != want) {
      CL_Bgm_SwitchBattleTrack(want);
    }
  }
  int32_t& flag = CL_GLOBAL_VAR(int32_t, g_BgmBattleFlag, 0x00683bc8);
  if (flag == 0) {
    if ((menu_slot_ref<uint8_t>(0x00ad6384U) & 1U) == 0U) return;
    const uint8_t* mc = reinterpret_cast<const uint8_t*>(
        CL_GLOBAL_PTR(uint32_t, g_MissionConfigWork, 0x00ad9b30));
    const uint8_t stg = mc[0x10U];
    if ((((1U << (stg & 31U)) & 0x492212a8U) != 0U) &&
        (menu_slot_ref<uint8_t>(0x00ad6148U) == 0U ||
         menu_slot_ref<uint16_t>(0x00ad6150U) == 0U)) {
      flag = -1;
      CL_Bgm_FadeAllThunk(0xff, (stg == 3U) ? 0x12c : 0x2d0);
      return;
    }
    flag = 1;
    CL_Bgm_FadeAllThunk(0xff, 0x12c);
  } else if (flag > 0) {
    if (menu_slot_ref<uint8_t>(0x00ad6388U) != menu_slot_ref<uint8_t>(0x00ad6389U) ||
        menu_slot_ref<uint8_t>(0x00ad6384U) == 0U) {
      flag = 0;
      CL_Bgm_FadeAllThunk(0x7f, 0x4b0);
    }
  }
}

// 0x00480c10 FUN_00480c10 (CL_Bgm_UpdateBattleStateThunk00480c10)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Bgm_UpdateBattleStateThunk00480c10(void) {
  CL_Bgm_UpdateBattleState00482720();
}

// 0x004ece70 FUN_004ece70 (CL_Reticle_TickAngle004ece70)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Reticle_TickAngle004ece70(void) {
  if (CL_GLOBAL_VAR(uint32_t, g_GameUpdatePhase, 0x00acad58) != 0U) return;
  int16_t& ang = CL_GLOBAL_VAR(int16_t, g_LensFlareAngle_00a68b4c, 0x00a68b4c);
  ang = static_cast<int16_t>(ang - 0xc0);
  if (ang < 0) {
    ang = 0x1680;
  }
}

// 0x004ecbf0 FUN_004ecbf0 (CL_Reticle_AdvanceSlot004ecbf0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Reticle_AdvanceSlot004ecbf0(void) {
  uint8_t* w = CL_GLOBAL_PTR(uint8_t, g_EffectMgrWork, 0x00a68b50);
  int16_t idx = 0;
  memcpy(&idx, w + 0x0aU, 2U);
  ++idx;
  if (idx > 2) {
    idx = static_cast<int16_t>(idx - 3);
  }
  memcpy(w + 0x0aU, &idx, 2U);
}

// 0x004ed500 FUN_004ed500 (CL_Reticle_BuildBoxCorners004ed500)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Reticle_BuildBoxCorners004ed500(
    const float* box_def, const float* base_pos, float* out_corners) {
  float c[4] = {};
  CL_Vec3_Copy(reinterpret_cast<uint32_t*>(c), reinterpret_cast<const uint32_t*>(base_pos));
  const float r = box_def[0];
  const float cx = c[0] + box_def[4];
  const float cy = c[1] + box_def[5];
  const float cz = c[2] + box_def[6];
  const float x0 = cx - r, x1 = cx + r;
  const float y0 = cy + box_def[1], y1 = cy + box_def[2];
  const float z0 = cz - r, z1 = cz + r;

  out_corners[0]  = x0; out_corners[1]  = y0; out_corners[2]  = z0; out_corners[3]  = 1.0f;
  out_corners[4]  = x1; out_corners[5]  = y0; out_corners[6]  = z0; out_corners[7]  = 1.0f;
  out_corners[8]  = x0; out_corners[9]  = y1; out_corners[10] = z0; out_corners[11] = 1.0f;
  out_corners[12] = x1; out_corners[13] = y1; out_corners[14] = z0; out_corners[15] = 1.0f;
  out_corners[16] = x0; out_corners[17] = y0; out_corners[18] = z1; out_corners[19] = 1.0f;
  out_corners[20] = x1; out_corners[21] = y0; out_corners[22] = z1; out_corners[23] = 1.0f;
  out_corners[24] = x0; out_corners[25] = y1; out_corners[26] = z1; out_corners[27] = 1.0f;
  out_corners[28] = x1; out_corners[29] = y1; out_corners[30] = z1; out_corners[31] = 1.0f;
}

// 0x004ed360 FUN_004ed360 (CL_Reticle_HitTestActorBoxes004ed360)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t CL_CDECL CL_Reticle_HitTestActorBoxes004ed360(
    void* actor_v, const float* pt_in, float* out_hit) {
  const float normal[4] = { 0.0f, 0.0f, 1.0f, 1.0f };
  float pt_copy[4] = {};
  CL_Vec4_Copy(pt_copy, pt_in);
  pt_copy[2] = 1.0f;
  pt_copy[3] = 1.0f;

  uint8_t* act = reinterpret_cast<uint8_t*>(actor_v);
  const int32_t box_cnt = static_cast<int32_t>(act[0x1e21U]);
  for (int32_t bi = 0; bi < box_cnt; ++bi) {
    uint32_t arr_h = 0U;
    memcpy(&arr_h, act + 0x1e28U, 4U);
    const uint8_t* box_def = cl_ptr32_decode<const uint8_t>(arr_h) + static_cast<size_t>(bi) * 0x20U;
    float base_pos[4] = {};
    CL_Vec3_Copy(
        reinterpret_cast<uint32_t*>(base_pos),
        reinterpret_cast<const uint32_t*>(act + 0x750U));
    float corners[8][4] = {};
    CL_Reticle_BuildBoxCorners004ed500(
        reinterpret_cast<const float*>(box_def), base_pos, &corners[0][0]);
    for (int32_t ci = 0; ci < 8; ++ci) {
      const uint8_t* cam = cl_ptr32_decode<const uint8_t>(
          CL_GLOBAL_VAR(uint32_t, g_ActiveCameraPtr, 0x00ad6408));
      CL_Vec3_TransformVec4W(
          corners[ci], reinterpret_cast<const float*>(cam + 0xf0U), corners[ci]);
      corners[ci][0] -= 1792.0f;
      corners[ci][1] -= 1824.0f;
    }
    for (int32_t fi = 0; fi < 6; ++fi) {
      float quad[4][4];
      for (int32_t vi = 0; vi < 4; ++vi) {
        const int32_t ci = kCubeFaces_0060312c[fi * 4 + vi];
        quad[vi][0] = corners[ci][0];
        quad[vi][1] = corners[ci][1];
        quad[vi][2] = 1.0f;
        quad[vi][3] = 1.0f;
      }
      if (CL_Stage_PointInConvexPoly(pt_copy, normal, &quad[0][0], 4) == 1) {
        if (out_hit != nullptr) { // 0x4ed4da: test %eax,%eax; je 0x4ed4ec
          out_hit[2] = quad[0][2];
          out_hit[3] = quad[0][3];
        }
        return 1U;
      }
    }
  }
  return 0U;
}

// 0x004eda50 FUN_004eda50 (CL_Reticle_UnprojectScreen004eda50)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Reticle_UnprojectScreen004eda50(float* out4, const float* scr_xyz) {
  float inv_vp[16] = {};
  CL_Scene_InvertMat4(inv_vp, CL_GLOBAL_PTR(float, g_ViewProjMat, 0x01b4e528));
  float ndc[4];
  ndc[0] = scr_xyz[0] * 0.00390625f - 1.0f;
  ndc[1] = -(scr_xyz[1] * 0.00446428591f - 1.0f);
  ndc[2] = scr_xyz[2];
  ndc[3] = 1.0f;
  float world[4] = {};
  CL_Vec3_TransformCoordMatFirst(world, inv_vp, ndc);
  CL_Vec4_Scale(world, world, 1.0f / world[3]);
  CL_Vec4_Copy(out4, world);
}

// 0x004ed820 FUN_004ed820 (CL_Reticle_RayMarchWall004ed820)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_Reticle_RayMarchWall004ed820(
    float* out_hit, const float* p_from, const float* p_to, const float* wall_params) {
  float delta[4] = {};
  CL_Vec4_SubProxy(delta, p_to, p_from);
  int32_t steps = 1 - static_cast<int32_t>(CL_Vec3_Length(delta) * -0.03125f);
  CL_Vec3_NormalizeVec4(delta, delta);
  CL_Vec4_Scale(delta, delta, 32.0f);
  float cur[4] = { p_from[0], p_from[1], p_from[2], p_from[3] };
  int32_t hit = 0;
  do {
    float nxt[4];
    if (steps > 1) {
      CL_Vec4_AddProxy(nxt, cur, delta);
    } else {
      nxt[0] = p_to[0]; nxt[1] = p_to[1]; nxt[2] = p_to[2]; nxt[3] = p_to[3];
    }
    hit = CL_Stage_CheckWall(out_hit, cur, nxt, wall_params);
    if (hit != 0) break;
    CL_Vec4_AddProxy(cur, cur, delta);
    --steps;
  } while (steps != 0);
  return hit;
}

// 0x004ed920 FUN_004ed920 (CL_Reticle_QueryWallDepth004ed920)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_Reticle_QueryWallDepth004ed920(void) {
  const uint8_t* w = CL_GLOBAL_PTR(uint8_t, g_EffectMgrWork, 0x00a68b50);
  int32_t x0 = 0, y0 = 0, x1 = 0, y1 = 0;
  memcpy(&x0, w + 0x4cU, 4U);
  memcpy(&y0, w + 0x50U, 4U);
  memcpy(&x1, w + 0x54U, 4U);
  memcpy(&y1, w + 0x58U, 4U);
  const float cx = static_cast<float>((x0 >> 4) + (x1 >> 4)) * 0.5f;
  const float cy = static_cast<float>((y0 >> 4) + (y1 >> 4)) * 0.5f;

  float p_near[4] = { cx - 1792.0f, cy - 1824.0f, 0.0f, 1.0f };
  CL_Reticle_UnprojectScreen004eda50(p_near, p_near);
  float p_far[4] = { cx - 1792.0f, cy - 1824.0f, 1.0f, 1.0f };
  CL_Reticle_UnprojectScreen004eda50(p_far, p_far);

  float hit_pos[4] = {};
  if (CL_Reticle_RayMarchWall004ed820(
          hit_pos, p_near, p_far,
          reinterpret_cast<const float*>(kReticleWallParams_005d8288)) == 0) {
    return -1;
  }
  hit_pos[3] = 1.0f;
  const uint8_t* cam = cl_ptr32_decode<const uint8_t>(
      CL_GLOBAL_VAR(uint32_t, g_ActiveCameraPtr, 0x00ad6408));
  int32_t proj[4] = {};
  CL_Mat4_TransformVec4W(proj, reinterpret_cast<const float*>(cam + 0xf0U), hit_pos, 1);
  return proj[2];
}

// 0x004ed610 FUN_004ed610 (CL_Reticle_PickBestActor004ed610)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_Reticle_PickBestActor004ed610(
    float* out_world_pos, float* out_proj_pos, int32_t* out_char_id) {
  const uint8_t* w = CL_GLOBAL_PTR(uint8_t, g_EffectMgrWork, 0x00a68b50);
  int32_t minx = 0, miny = 0, maxx = 0, maxy = 0;
  memcpy(&minx, w + 0x4cU, 4U);
  memcpy(&miny, w + 0x50U, 4U);
  memcpy(&maxx, w + 0x54U, 4U);
  memcpy(&maxy, w + 0x58U, 4U);
  minx >>= 4; miny >>= 4; maxx >>= 4; maxy >>= 4;

  float center[4];
  center[0] = static_cast<float>(minx + maxx) * 0.5f - 1792.0f;
  center[1] = static_cast<float>(miny + maxy) * 0.5f - 1824.0f;
  center[2] = 1.0f;
  center[3] = 1.0f;

  int32_t best_z = -1;
  uint32_t act_h = menu_slot_ref<uint32_t>(0x00ad6160U);
  do {
    uint8_t* act = cl_ptr32_decode<uint8_t>(act_h);
    uint16_t cid = 0U;
    memcpy(&cid, act + 0x1ceU, 2U);
    if (cid != 0U && cid != 1U && act[0x188U] != 0U) {
      float pos[4];
      memcpy(pos, act + 0x750U, 16U);
      pos[1] = static_cast<float>(static_cast<double>(pos[1]) - 10.0);
      pos[3] = 1.0f;
      const uint8_t* cam = cl_ptr32_decode<const uint8_t>(
          CL_GLOBAL_VAR(uint32_t, g_ActiveCameraPtr, 0x00ad6408));
      float dir[4] = {};
      CL_Vec4_Sub(dir, reinterpret_cast<const float*>(cam + 0x10U), pos);
      CL_Vec3_NormalizeVec4(dir, dir);
      dir[3] = 0.0f;
      CL_Vec4_Scale(dir, dir, 10.0f);
      CL_Vec4_Add(pos, pos, dir);
      int32_t proj[4] = {};
      CL_Mat4_TransformVec4W(proj, reinterpret_cast<const float*>(cam + 0xf0U), pos, 1);
      if (minx <= proj[0] && miny <= proj[1] && proj[0] <= maxx && proj[1] <= maxy && proj[2] >= 0) {
        if (CL_Reticle_HitTestActorBoxes004ed360(act, center, nullptr) == 1U) {
          if (best_z == -1 || (best_z < proj[2] && proj[2] >= 0)) {
            best_z = proj[2];
            CL_Vec4_Copy(out_world_pos, act + 0x750U);
            const uint8_t* cam2 = cl_ptr32_decode<const uint8_t>(
                CL_GLOBAL_VAR(uint32_t, g_ActiveCameraPtr, 0x00ad6408));
            CL_Vec3_TransformVec4W(
                out_proj_pos, reinterpret_cast<const float*>(cam2 + 0xf0U), out_world_pos);
            if (out_char_id != nullptr) { // 0x4ed7fb: test %eax,%eax; je 0x4ed80a
              *out_char_id = static_cast<int32_t>(cid);
            }
          }
        }
      }
    }
    memcpy(&act_h, act + 0x0cU, 4U);
  } while (act_h != 0U);
  return best_z;
}

// 0x004edaf0 FUN_004edaf0 (CL_Reticle_PickVisibleDepth004edaf0)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_Reticle_PickVisibleDepth004edaf0(void) {
  uint8_t* ext = CL_GLOBAL_PTR(uint8_t, g_EffectMgrWorkExt_00a68bb0, 0x00a68bb0);
  int32_t cid = 0;
  const int32_t act_z = CL_Reticle_PickBestActor004ed610(
      reinterpret_cast<float*>(ext + (0x00a69090U - 0x00a68bb0U)),
      reinterpret_cast<float*>(ext + (0x00a690a0U - 0x00a68bb0U)),
      &cid);
  if (act_z == -1) return -1;
  if (cid == 0x15 || cid == 0x16 || cid == 0x1c || cid == 0x1d) {
    return act_z;
  }
  const int32_t wall_z = CL_Reticle_QueryWallDepth004ed920();
  if (wall_z != -1 && act_z < wall_z) {
    return -1;
  }
  return act_z;
}

// 0x004ecc50 FUN_004ecc50 (CL_Reticle_UpdateLockTargets004ecc50)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Reticle_UpdateLockTargets004ecc50(void) {
  uint8_t* w = CL_GLOBAL_PTR(uint8_t, g_EffectMgrWork, 0x00a68b50);
  uint8_t* p0 = reinterpret_cast<uint8_t*>(
      CL_GLOBAL_PTR(uint32_t, g_Player0Buf, 0x00ad9f28));
  int16_t active_cnt = 0;
  memcpy(&active_cnt, w + 0x0cU, 2U);
  int16_t slot_idx = 0;
  memcpy(&slot_idx, w + 0x0aU, 2U);

  if (active_cnt != 0) {
    const uint16_t one = 1U;
    memcpy(w + 0x0eU + static_cast<size_t>(slot_idx) * 2U, &one, 2U);
    uint8_t* pair = w + 0x14U + static_cast<size_t>(slot_idx) * 16U;
    int32_t minx = 0, miny = 0, maxx = 0, maxy = 0;
    memcpy(&minx, w + 0x4cU, 4U);
    memcpy(&miny, w + 0x50U, 4U);
    memcpy(&maxx, w + 0x54U, 4U);
    memcpy(&maxy, w + 0x58U, 4U);
    for (int32_t k = 0; k < 2; ++k) {
      uint32_t h = 0U;
      memcpy(&h, pair, 4U);
      if (h != 0U) {
        uint8_t* act = reinterpret_cast<uint8_t*>(CL_Handle_Resolve(h));
        if (act != nullptr) { // 0x4ecc9c: test %eax,%eax; je 0x4ecd88
          float pos[4];
          memcpy(pos, act + 0x750U, 16U);
          pos[1] = static_cast<float>(static_cast<double>(pos[1]) - 10.0);
          pos[3] = 1.0f;
          const uint8_t* cam = cl_ptr32_decode<const uint8_t>(
              CL_GLOBAL_VAR(uint32_t, g_ActiveCameraPtr, 0x00ad6408));
          float dir[4] = {};
          CL_Vec4_Sub(dir, reinterpret_cast<const float*>(cam + 0x10U), pos);
          CL_Vec3_NormalizeVec4(dir, dir);
          dir[3] = 0.0f;
          CL_Vec4_Scale(dir, dir, 10.0f);
          CL_Vec4_Add(pos, pos, dir);
          int32_t proj[4] = {};
          CL_Mat4_TransformVec4W(proj, reinterpret_cast<const float*>(cam + 0xf0U), pos, 1);
          if (minx <= proj[0] && miny <= proj[1] && proj[0] <= maxx && proj[1] <= maxy) {
            memcpy(pair + 4U, &proj[2], 4U);
          } else {
            const uint32_t z0 = 0U;
            memcpy(pair, &z0, 4U);
          }
        } else {
          const uint32_t z0 = 0U;
          memcpy(pair, &z0, 4U);
        }
      }
      pair += 8U;
    }
    const int32_t vis_z = CL_Reticle_PickVisibleDepth004edaf0();
    memcpy(&slot_idx, w + 0x0aU, 2U);
    uint8_t* ext = CL_GLOBAL_PTR(uint8_t, g_EffectMgrWorkExt_00a68bb0, 0x00a68bb0);
    memcpy(ext + (0x00a69030U - 0x00a68bb0U) + static_cast<size_t>(slot_idx) * 0x20U, &vis_z, 4U);
    --active_cnt;
    memcpy(w + 0x0cU, &active_cnt, 2U);
    uint16_t p0_cid = 0U;
    memcpy(&p0_cid, p0 + 0x1ceU, 2U);
    if (p0_cid == 0U) {
      p0[0x1e47U] |= 4U;
    }
  } else {
    const uint16_t z0 = 0U, one = 1U;
    memcpy(w + 0x04U + static_cast<size_t>(slot_idx) * 2U, &z0, 2U);
    memcpy(w + 0x0eU + static_cast<size_t>(slot_idx) * 2U, &one, 2U);
    uint16_t p0_cid = 0U;
    memcpy(&p0_cid, p0 + 0x1ceU, 2U);
    if (p0_cid == 0U) {
      uint16_t f = 0U;
      memcpy(&f, p0 + 0x1e46U, 2U);
      f &= 0xfbffU;
      memcpy(p0 + 0x1e46U, &f, 2U);
    }
  }

  if (menu_slot_ref<uint8_t>(0x00ad2e9eU) == 1U) {
    CL_Actor_ResetMotionFields(&menu_slot_ref<uint8_t>(0x00ad2e58U));
  }
  CL_Reticle_AdvanceSlot004ecbf0();
}

extern "C" {
void     CL_CDECL CL_D3D_Setup2DUIStates(void);                                           // 0x00406e10
void     CL_CDECL CL_GsBlend_Apply(uint64_t gs_alpha);                                    // 0x00402e40
void     CL_CDECL CL_GsTest_Apply(uint64_t gs_test);                                      // 0x00402f40
void     CL_CDECL CL_Gs_ApplyFilterState(uint64_t tex1_reg);                              // 0x00403090
void     CL_CDECL CL_Gs_ApplyClampState(uint64_t clamp_reg);                              // 0x00403150
void     CL_CDECL CL_Ui_DrawNineSliceBox(
             int32_t x, int32_t y, int32_t w, int32_t h,
             int32_t pad_x, int32_t pad_y, int32_t corner_w, int32_t corner_h,
             uint32_t color, int32_t flags, int32_t mode);                                // 0x0042bbb0
void     CL_CDECL CL_Font_DrawStringEx(
             int32_t font_id, int32_t x_fp4, int32_t y_fp4, uint32_t z_idx,
             uint32_t color, uint32_t color_hi, const char* text, uint8_t flags);         // 0x0042ce80
bool     CL_CDECL CL_PermTex_BindSlot(uint32_t slot);                                     // 0x004033e0
void     CL_CDECL CL_D3D_ApplyTexBlend(int32_t mode);                                     // 0x00403230
void     CL_CDECL CL_D3D_Apply2DFlags(uint32_t flags);                                    // 0x004031d0
float    CL_CDECL CL_ConvertDepthIndexToZ(int32_t z_idx);                                 // 0x00402e00
uint32_t CL_CDECL CL_2D_EmitVerticesScaled(
             int32_t prim_type, int32_t fvf_mode, const void* verts,
             int32_t vert_count, uint8_t half_px_bias);                                   // 0x004071a0
void     CL_CDECL CL_PermTex_DrawQuad(
             int32_t unused_a, int32_t x_fp4, int32_t y_fp4, int32_t rect_idx,
             uint32_t color, uint32_t flags);                                             // 0x00411830
void     CL_CDECL CL_2DTex_Bind(uintptr_t tex_handle);                                    // 0x00407060
void     CL_CDECL CL_D3D_RestoreDefaultStatesAfterUI(void);                               // 0x00403400
void     CL_CDECL CL_NoOpLog(void);                                                       // 0x00405ba0
uint32_t CL_CDECL CL_Iht_FormatPath(int32_t iht_id);                                      // 0x00403280
void     CL_CDECL CL_2DTex_FreeHandle(uintptr_t tex_handle);                              // 0x00406fe0
uintptr_t CL_CDECL CL_2DTex_LoadFile(const char* path, uint32_t flags);                   // 0x00406ed0
uint32_t CL_CDECL CL_2DTex_GetSize(uintptr_t tex_handle, int32_t* out_wh);                // 0x00407540
int32_t  CL_CDECL CL_Sound_CheckStream2Status(int32_t mode);                              // 0x00481b10
uint32_t CL_CDECL CL_Pad_SetVibration(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e); // 0x00578ec0
void     CL_CDECL CL_Unk004818a0(uint8_t group, uint16_t vol);                            // 0x004818a0
void     CL_CDECL CL_Bgm_SetStreamVolPairThunk(uint32_t vol_raw);                         // 0x004818c0
void     CL_CDECL CL_Hud_SetFlag00673329(uint8_t v);                                      // 0x0040f140
void     CL_CDECL CL_Unk004178b0(const uint8_t* ctx, uint8_t* item);                      // 0x004178b0
void     CL_CDECL CL_Sound_ResetAllVols00480ca0(void);                                    // 0x00480ca0
void     CL_CDECL CL_Hud_Shutdown(void);                                                  // 0x004174e0
uint8_t* CL_CDECL CL_MsgQueue_Pop(void);                                                  // 0x004f8e50
uint32_t CL_CDECL CL_Unk004f8ac0(uint32_t a0, uint32_t a1, int32_t idx);                  // 0x004f8ac0
int32_t  CL_CDECL CL_Msg_DrawBoxBordersAndScissor(
             uintptr_t pkt, float x0, float y0, float x1, float y1, float open_ratio);    // 0x004f8bd0
int32_t  CL_CDECL CL_Msg_DrawWindowBgQuad(
             uintptr_t pkt, float x0, float y0, float x1, float y1, int32_t alpha);       // 0x004f8d70
int32_t  CL_CDECL CL_Msg_SetupDrawGsState(uintptr_t pkt);                                 // 0x004f8b00
uint32_t CL_CDECL CL_Debug_DrawTexturedLine00489e00(
             uint32_t unused, float x0, float y0, float x1, float y1,
             int32_t z_fixed, int32_t u0_fp4, int32_t v0_fp4,
             int32_t u1_fp4, int32_t v1_fp4, const int32_t* rgba);                        // 0x00489e00
void     CL_CDECL CL_D3D_PrepareAdditive855(uintptr_t pkt);                               // 0x004f8ae0
}

static const int32_t kPermAtlasRects_005b2738[136][6] = {
    {0, 512, 768, 1280, 0, 0}, {768, 512, 1536, 1280, 0, 0},
    {0, 0, 1280, 256, 0, 0}, {1536, 512, 1920, 1024, 0, 0},
    {2048, 0, 2560, 640, 0, 0}, {2560, 0, 3072, 640, 0, 0},
    {3072, 0, 3584, 640, 0, 0}, {3584, 0, 4096, 640, 0, 0},
    {2048, 640, 2560, 1152, 0, 0}, {2560, 640, 3072, 1152, 0, 0},
    {3072, 640, 3584, 1152, 0, 0}, {3584, 640, 4096, 1152, 0, 0},
    {2816, 0, 4096, 1280, 1, 0}, {1792, 0, 2816, 1280, 1, 0},
    {1792, 1280, 2688, 1792, 1, 0}, {1280, 384, 1792, 896, 1, 0},
    {2688, 1280, 4096, 2048, 1, 0}, {0, 1536, 896, 1920, 1, 0},
    {0, 1152, 896, 1536, 1, 0}, {1152, 896, 1792, 1664, 1, 0},
    {0, 768, 1024, 1152, 1, 0}, {0, 0, 1408, 384, 1, 0},
    {0, 384, 1280, 768, 1, 0}, {1408, 0, 1792, 384, 1, 0},
    {256, 0, 768, 256, 2, 0}, {0, 0, 256, 384, 2, 0},
    {2816, 0, 4096, 1280, 3, 0}, {0, 0, 1024, 512, 3, 0},
    {1024, 0, 2048, 512, 3, 0}, {0, 512, 1024, 896, 3, 0},
    {1024, 512, 2048, 896, 3, 0}, {2304, 0, 2816, 256, 3, 0},
    {2048, 0, 2304, 384, 3, 0}, {0, 0, 512, 512, 4, 0},
    {0, 0, 512, 512, 5, 0}, {512, 0, 1024, 640, 4, 0},
    {512, 0, 1024, 640, 5, 0}, {2048, 0, 3072, 512, 6, 0},
    {1472, 256, 2048, 512, 6, 0}, {1152, 0, 2048, 256, 6, 0},
    {512, 0, 1152, 384, 6, 0}, {1472, 512, 3072, 832, 6, 0},
    {1472, 832, 3072, 1152, 6, 0}, {256, 1152, 4096, 1536, 6, 0},
    {3072, 128, 4096, 1152, 6, 0}, {448, 384, 1472, 768, 6, 0},
    {192, 768, 1472, 1152, 6, 0}, {0, 1536, 4096, 2048, 6, 0},
    {0, 0, 2048, 128, 7, 0}, {0, 128, 1920, 256, 7, 0},
    {0, 256, 1792, 768, 7, 0}, {0, 5888, 8192, 6144, 8, 0},
    {0, 0, 8192, 5888, 8, 0}, {0, 6144, 4096, 6656, 8, 0},
    {4096, 6144, 6144, 6400, 8, 0}, {6784, 256, 7168, 512, 9, 0},
    {5504, 1536, 8192, 1712, 9, 0}, {0, 384, 3072, 3200, 9, 0},
    {0, 3776, 3072, 4032, 9, 0}, {0, 4032, 3072, 4288, 9, 0},
    {6144, 1408, 6656, 1504, 9, 0}, {5888, 1408, 6144, 1504, 9, 0},
    {5376, 3456, 6144, 3712, 9, 0}, {6784, 0, 7168, 256, 9, 0},
    {0, 0, 6400, 384, 9, 0}, {3072, 3456, 5376, 4224, 9, 0},
    {0, 7808, 4096, 8192, 9, 0}, {4096, 7808, 8192, 8192, 9, 0},
    {6400, 0, 6592, 384, 9, 0}, {6592, 0, 6784, 384, 9, 0},
    {6656, 1024, 6912, 1536, 9, 0}, {6912, 1024, 7168, 1536, 9, 0},
    {3072, 384, 6528, 1408, 9, 0}, {6528, 384, 6656, 480, 9, 0},
    {6656, 384, 6784, 480, 9, 0}, {0, 3200, 3072, 3776, 9, 0},
    {3072, 1408, 5504, 3456, 9, 0}, {2304, 4288, 4608, 4544, 9, 0},
    {6144, 4352, 8192, 4608, 9, 0}, {7168, 0, 7680, 512, 9, 0},
    {7680, 0, 8192, 512, 9, 0}, {7680, 512, 8192, 1024, 9, 0},
    {7168, 512, 7680, 1024, 9, 0}, {7680, 1024, 8192, 1536, 9, 0},
    {7168, 1024, 7680, 1536, 9, 0}, {6656, 512, 7168, 1024, 9, 0},
    {6144, 2560, 8192, 2816, 9, 0}, {6144, 2816, 8192, 3072, 9, 0},
    {6144, 3584, 8192, 3840, 9, 0}, {6144, 3840, 8192, 4096, 9, 0},
    {6144, 3072, 8192, 3328, 9, 0}, {6144, 4096, 8192, 4352, 9, 0},
    {6144, 3328, 8192, 3584, 9, 0}, {5760, 2944, 5952, 3328, 9, 0},
    {5952, 2944, 6144, 3328, 9, 0}, {0, 7552, 4096, 7808, 9, 0},
    {4096, 7552, 8192, 7808, 9, 0}, {0, 7296, 4096, 7552, 9, 0},
    {4096, 7296, 8192, 7552, 9, 0}, {0, 7040, 4096, 7296, 9, 0},
    {4096, 7040, 8192, 7296, 9, 0}, {0, 6784, 4096, 7040, 9, 0},
    {4096, 6784, 8192, 7040, 9, 0}, {0, 6528, 4096, 6784, 9, 0},
    {4096, 6528, 8192, 6784, 9, 0}, {0, 5248, 4096, 5504, 9, 0},
    {4320, 5248, 6368, 5504, 9, 0}, {4320, 4992, 6368, 5248, 9, 0},
    {4320, 4736, 6368, 4992, 9, 0}, {5632, 2560, 6144, 2944, 9, 0},
    {6528, 5664, 8192, 5952, 9, 0}, {6528, 5376, 8192, 5664, 9, 0},
    {6368, 4992, 8192, 5376, 9, 0}, {6368, 4608, 8192, 4992, 9, 0},
    {5632, 1792, 8192, 2560, 9, 0}, {5504, 1408, 5888, 1536, 9, 0},
    {0, 4288, 2304, 4576, 9, 0}, {0, 4576, 3840, 4816, 9, 0},
    {0, 5504, 6400, 6016, 9, 0}, {0, 6016, 6400, 6528, 9, 0},
    {0, 0, 4096, 4096, 10, 0}, {0, 0, 1536, 1536, 11, 0},
    {1536, 0, 3072, 1536, 11, 0}, {3072, 0, 4608, 1536, 11, 0},
    {4608, 0, 6144, 1536, 11, 0}, {6144, 0, 7680, 1536, 11, 0},
    {0, 1536, 1536, 3072, 11, 0}, {1536, 1536, 3072, 3072, 11, 0},
    {3072, 1536, 4608, 3072, 11, 0}, {4608, 1536, 6144, 3072, 11, 0},
    {6144, 1536, 7680, 3072, 11, 0}, {0, 3072, 1536, 4608, 11, 0},
    {1536, 3072, 3072, 4608, 11, 0}, {3072, 3072, 4608, 4608, 11, 0},
    {4608, 3072, 6144, 4608, 11, 0}, {6144, 3072, 7680, 4608, 11, 0},
};

static const int16_t kBossMsgDesc_006021a8[16][12] = {
    { 9304, 96, 0, 0, 512, 32, 20, 9, 8, 128,  5, 0 },
    { 9288, 96, 0, 0, 512, 32, 20, 9, 8, 128,  7, 0 },
    { 9272, 96, 0, 0, 512, 32, 20, 9, 8, 128,  9, 0 },
    { 9256, 96, 0, 0, 512, 32, 20, 9, 8, 128, 12, 0 },
    { 9240, 96, 0, 0, 512, 32, 20, 9, 8, 128, 14, 0 },
    { 9224, 96, 0, 0, 512, 32, 20, 9, 8, 128, 17, 0 },
    { 9208, 96, 0, 0, 512, 32, 20, 9, 8, 128, 21, 0 },
    { 9192, 96, 0, 0, 512, 32, 20, 9, 8, 128, 24, 0 },
    { 9176, 96, 0, 0, 512, 32, 20, 9, 8, 128, 27, 0 },
    { 9160, 96, 0, 0, 512, 32, 20, 9, 8, 128, 30, 0 },
    { 9144, 96, 0, 0, 512, 32, 20, 9, 8, 128, 33, 0 },
    { 9128, 96, 0, 0, 512, 32, 20, 9, 8, 128, 37, 0 },
    { 9112, 96, 0, 0, 512, 32, 20, 9, 8, 128, 38, 0 },
    { 9096, 96, 0, 0, 512, 32, 20, 9, 8, 128, 39, 0 },
    { 9080, 96, 0, 0,   0,  0,  0, 0, 0,  -1,  0, 0 },
    { 9064, 96, 0, 0,   0,  0,  0, 0, 0,  -1,  0, 0 },
};

// 0x0040f200 FUN_0040f200 (CL_Hud_Begin2DPass0040f200)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Hud_Begin2DPass0040f200(void) {
  CL_D3D_Setup2DUIStates();
  CL_GsBlend_Apply(0x44ULL);
  CL_GsTest_Apply(0x30000ULL);
  CL_Gs_ApplyFilterState(0ULL);
}

// 0x0040f230 FUN_0040f230 (CL_Hud_End2DPass0040f230)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Hud_End2DPass0040f230(void) {
  CL_D3D_Setup2DUIStates();
  CL_GsTest_Apply(0x50000ULL);
  CL_Gs_ApplyClampState(5ULL);
}

// 0x0042bb40 FUN_0042bb40 (CL_BannerText_DequeueNext0042bb40)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_BannerText_DequeueNext0042bb40(void* work_v) {
  uint8_t* w = reinterpret_cast<uint8_t*>(work_v);
  int32_t head = 0, cnt = 0;
  memcpy(&head, w + 0x28U, 4U);
  memcpy(&cnt, w + 0x2cU, 4U);
  const int32_t idx = (head - cnt + 8) % 8;
  uint32_t str_h = 0U;
  memcpy(&str_h, w + 8U + static_cast<size_t>(idx) * 4U, 4U);
  memcpy(w + 4U, &str_h, 4U);
  const char* s = cl_ptr32_decode<const char>(str_h);
  const int32_t len = static_cast<int32_t>(strlen(s));
  const int32_t h_fp4 = 0x100;
  const int32_t w_fp4 = len << 7;
  const int32_t y_fp4 = 0x1780;
  const int32_t x_fp4 = 0x1000 - (w_fp4 / 2);
  memcpy(w + 0x40U, &h_fp4, 4U);
  memcpy(w + 0x3cU, &w_fp4, 4U);
  memcpy(w + 0x38U, &y_fp4, 4U);
  memcpy(w + 0x34U, &x_fp4, 4U);
  const uint32_t z0 = 0U;
  memcpy(w + 8U + static_cast<size_t>(idx) * 4U, &z0, 4U);
  --cnt;
  memcpy(w + 0x2cU, &cnt, 4U);
}

// 0x0042b970 FUN_0042b970 (CL_BannerText_Tick0042b970)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_BannerText_Tick0042b970(void* work_v) {
  menu_slot_ref<uint8_t>(0x00ad63efU) = 0U;
  if (menu_slot_ref<uint8_t>(0x00ad6384U) != 0U) return;
  uint8_t* w = reinterpret_cast<uint8_t*>(work_v);
  const uint8_t st = w[0];
  switch (st) {
    case 0U: {
      int32_t cnt = 0;
      memcpy(&cnt, w + 0x2cU, 4U);
      if (cnt == 0) return;
      w[0] = static_cast<uint8_t>(st + 1U);
      const uint32_t col = 0x808080U, z32 = 0U;
      const uint16_t z16 = 0U;
      memcpy(w + 0x48U, &col, 4U);
      memcpy(w + 0x50U, &z32, 4U);
      memcpy(w + 2U, &z16, 2U);
      w[0x30U] = 0U;
      memcpy(w + 0x4cU, &z32, 4U);
      memcpy(w + 0x54U, &z32, 4U);
      CL_BannerText_DequeueNext0042bb40(w);
      break;
    }
    case 1U: {
      const uint8_t a = static_cast<uint8_t>(w[0x30U] + 0x10U);
      w[0x30U] = a;
      if (a >= 0x80U) {
        w[0x30U] = 0x80U;
        w[0] = static_cast<uint8_t>(st + 1U);
      }
      break;
    }
    case 2U: {
      int32_t cnt = 0;
      memcpy(&cnt, w + 0x2cU, 4U);
      uint16_t t = 0U;
      memcpy(&t, w + 2U, 2U);
      ++t;
      memcpy(w + 2U, &t, 2U);
      if (cnt == 0) {
        if (t >= 0xb4U) {
          w[0] = static_cast<uint8_t>(st + 1U);
        }
      } else {
        if (t >= 0x1eU) {
          const uint16_t z16 = 0U;
          memcpy(w + 2U, &z16, 2U);
          CL_BannerText_DequeueNext0042bb40(w);
        }
      }
      break;
    }
    case 3U: {
      const uint8_t a = static_cast<uint8_t>(w[0x30U] - 4U);
      w[0x30U] = a;
      if (a <= 8U) {
        w[0] = 0U;
        const uint32_t z32 = 0U;
        memcpy(w + 4U, &z32, 4U);
        w[0x30U] = 0U;
        return;
      }
      break;
    }
    default:
      break;
  }

  menu_slot_ref<uint8_t>(0x00ad63efU) = 1U;
  const uint32_t a = static_cast<uint32_t>(w[0x30U]);
  uint32_t c_txt_rgb = 0U, c_bg_rgb = 0U;
  memcpy(&c_txt_rgb, w + 0x48U, 4U);
  memcpy(&c_bg_rgb, w + 0x50U, 4U);
  const uint32_t txt_col = (a << 24) | (c_txt_rgb & 0xffffffU);
  const uint32_t bg_a = ((a * 3U) << 5) >> 7;
  const uint32_t bg_col = (bg_a << 24) | (c_bg_rgb & 0xffffffU);

  CL_Hud_Begin2DPass0040f200();
  int32_t x = 0, y = 0, bw = 0, bh = 0;
  memcpy(&x, w + 0x34U, 4U);
  memcpy(&y, w + 0x38U, 4U);
  memcpy(&bw, w + 0x3cU, 4U);
  memcpy(&bh, w + 0x40U, 4U);
  CL_Ui_DrawNineSliceBox(x - 0x80, y - 0x60, bw + 0x100, bh + 0xc0,
                         0x100, 0x100, 0xc0, 0xc0, bg_col, 0, 4);
  uint32_t str_h = 0U;
  memcpy(&str_h, w + 4U, 4U);
  CL_Font_DrawStringEx(0, x, y, 0x100U, txt_col, 0U, cl_ptr32_decode<const char>(str_h), 0U);
  CL_Hud_End2DPass0040f230();
}

// 0x00411e80 FUN_00411e80 (CL_PermTex_DrawTile00411e80)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_PermTex_DrawTile00411e80(
    int32_t pkt, int32_t x_fp4, int32_t y_fp4, int32_t tile_idx, int32_t rect_idx,
    int32_t cols, int32_t rows, uint32_t color, uint32_t color_hi) {
  (void)color_hi;
  const int32_t* r = kPermAtlasRects_005b2738[rect_idx];
  const int32_t x0 = x_fp4 - 8;
  const int32_t y0 = y_fp4 - 8;
  const int32_t cw = (r[2] - r[0]) / cols;
  const int32_t ch = (r[3] - r[1]) / rows;
  const int32_t u0 = r[0] + (tile_idx % cols) * cw;
  const int32_t v0 = r[1] + (tile_idx / cols) * ch;

  CL_PermTex_BindSlot(static_cast<uint32_t>(r[4]));
  CL_D3D_ApplyTexBlend(0);
  CL_D3D_Apply2DFlags(0x156U);

  const float cr = static_cast<float>(color & 0xffU) * 0.0078125f;
  const float cg = static_cast<float>((color >> 8) & 0xffU) * 0.0078125f;
  const float cb = static_cast<float>((color >> 16) & 0xffU) * 0.0078125f;
  const float ca = static_cast<float>((color >> 24) & 0xffU) * 0.0078125f;
  float verts[18];
  verts[0]  = static_cast<float>(x0) * 0.0625f;
  verts[1]  = static_cast<float>(y0) * 0.0625f;
  verts[2]  = CL_ConvertDepthIndexToZ(0x100);
  verts[3]  = cr; verts[4]  = cg; verts[5]  = cb; verts[6]  = ca;
  verts[7]  = static_cast<float>(u0) * 0.0625f;
  verts[8]  = static_cast<float>(v0) * 0.0625f;
  verts[9]  = static_cast<float>(x0 + cw) * 0.0625f;
  verts[10] = static_cast<float>(y0 + ch) * 0.0625f;
  verts[11] = CL_ConvertDepthIndexToZ(0x100);
  verts[12] = cr; verts[13] = cg; verts[14] = cb; verts[15] = ca;
  verts[16] = static_cast<float>(u0 + cw) * 0.0625f;
  verts[17] = static_cast<float>(v0 + ch) * 0.0625f;
  CL_2D_EmitVerticesScaled(4, 4, verts, 2, 1U);
  return pkt;
}

// 0x00417b60 FUN_00417b60 (CL_TutMsg_DrawFrame00417b60)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_TutMsg_DrawFrame00417b60(
    int32_t pkt, int32_t x, int32_t y, uint8_t* item, const uint8_t* ctx) {
  const uint8_t pass = CL_GLOBAL_VAR(uint8_t, g_TutMsgDrawPass_00673bf9, 0x00673bf9);
  switch (item[1]) {
    case 0U:
      if ((item[0] & 1U) == 0U) return pkt;
      item[1] = static_cast<uint8_t>(item[1] + 1U);
      item[2] = 0U;
      // fallthrough to case 1
    case 1U:
      if (pass == 0U) {
        item[2] = static_cast<uint8_t>(item[2] + 8U);
      }
      if (ctx[3] != 0U) {
        item[2] = 0x80U;
      }
      if (item[2] >= 0x80U) {
        item[2] = 0x80U;
        item[1] = static_cast<uint8_t>(item[1] + 1U);
        item[0] |= 2U;
      }
      break;
    case 2U:
      if ((item[0] & 1U) != 0U) break;
      item[1] = static_cast<uint8_t>(item[1] + 1U);
      item[0] &= static_cast<uint8_t>(~2U);
      // fallthrough to case 3
    case 3U:
      if (pass == 0U) {
        item[2] = static_cast<uint8_t>(item[2] - 0x10U);
      }
      if (item[2] < 0x10U) {
        item[1] = 0U;
        return pkt;
      }
      break;
    default:
      break;
  }

  if (CL_GLOBAL_VAR(uint8_t, g_TutMsgDrawPass_00673bf9, 0x00673bf9) == 1U) {
    const int32_t* r = kPermAtlasRects_005b2738[0x34];
    const int32_t full_h = r[3] - r[1];
    const int32_t cur_h = (static_cast<int32_t>(item[2]) * full_h) >> 7;
    const int32_t half_rem = (full_h - cur_h) / 2;
    const int32_t x0 = x - 8;
    const int32_t v0 = r[1] + half_rem;
    const int32_t y0 = y + half_rem - 8;
    CL_PermTex_BindSlot(static_cast<uint32_t>(r[4]));
    CL_D3D_Apply2DFlags(0x156U);
    float verts[18];
    verts[0]  = static_cast<float>(x0) * 0.0625f;
    verts[1]  = static_cast<float>(y0) * 0.0625f;
    verts[2]  = CL_ConvertDepthIndexToZ(0x100);
    verts[3]  = 1.0f; verts[4]  = 1.0f; verts[5]  = 1.0f; verts[6]  = 0.75f;
    verts[7]  = static_cast<float>(r[0]) * 0.0625f;
    verts[8]  = static_cast<float>(v0) * 0.0625f;
    verts[9]  = static_cast<float>(x0 + (r[2] - r[0])) * 0.0625f;
    verts[10] = static_cast<float>(y0 + cur_h) * 0.0625f;
    verts[11] = CL_ConvertDepthIndexToZ(0x100);
    verts[12] = 1.0f; verts[13] = 1.0f; verts[14] = 1.0f; verts[15] = 0.75f;
    verts[16] = static_cast<float>(r[2]) * 0.0625f;
    verts[17] = static_cast<float>(v0 + cur_h) * 0.0625f;
    CL_2D_EmitVerticesScaled(4, 4, verts, 2, 1U);
  }
  return pkt;
}

// 0x00417d90 FUN_00417d90 (CL_TutMsg_DrawHeaderGlow00417d90)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_TutMsg_DrawHeaderGlow00417d90(
    int32_t pkt, int32_t x, int32_t y, uint8_t* item, const uint8_t* ctx) {
  (void)ctx;
  switch (item[1]) {
    case 0U:
      if ((item[0] & 1U) == 0U) return pkt;
      item[0] &= static_cast<uint8_t>(~1U);
      item[1] = static_cast<uint8_t>(item[1] + 1U);
      item[2] = 0x5aU;
      item[3] = 1U;
      // fallthrough to case 1
    case 1U:
      if ((item[0] & 1U) != 0U) {
        item[1] = static_cast<uint8_t>(item[1] + 1U);
      }
      break;
    case 2U:
      if (CL_GLOBAL_VAR(uint8_t, g_TutMsgDrawPass_00673bf9, 0x00673bf9) == 0U) {
        if (item[3] == 0U) {
          item[2] = static_cast<uint8_t>(item[2] + 1U);
          if (item[2] == 0x5aU) {
            item[3] = 1U;
          }
        } else {
          item[2] = static_cast<uint8_t>(item[2] - 1U);
          if (item[2] == 0U) {
            item[3] = static_cast<uint8_t>(item[3] - 1U);
          }
        }
      }
      if ((item[0] & 1U) == 0U) {
        item[1] = static_cast<uint8_t>(item[1] + 1U);
      }
      break;
    case 3U:
      item[1] = 0U;
      return pkt;
    default:
      break;
  }

  if (CL_GLOBAL_VAR(uint8_t, g_TutMsgDrawPass_00673bf9, 0x00673bf9) == 1U) {
    const uint8_t alpha = static_cast<uint8_t>(((static_cast<int32_t>(item[2]) * 52) / 90) + 12);
    item[4] = alpha;
    const uint32_t col2 = (static_cast<uint32_t>(alpha) << 24) | 0x808080U;
    CL_PermTex_DrawQuad(pkt, x - 8, (y - 8) + 0x40, 0x33, 0x80808080U, 0U);
    CL_PermTex_DrawQuad(pkt, x - 8, (y - 8) + 0x15d0, 0x33, col2, 0U);
  }
  return pkt;
}

// 0x00417ec0 FUN_00417ec0 (CL_TutMsg_DrawSpinner00417ec0)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_TutMsg_DrawSpinner00417ec0(
    int32_t pkt, int32_t x, int32_t y, uint8_t* item, const uint8_t* ctx) {
  switch (item[1]) {
    case 0U:
      if ((item[0] & 1U) == 0U) return pkt;
      item[1] = static_cast<uint8_t>(item[1] + 1U);
      item[4] = 0U;
      // fallthrough to case 1
    case 1U:
      if (ctx[3] != 0U) {
        item[4] = 0x80U;
      }
      if (CL_GLOBAL_VAR(uint8_t, g_TutMsgDrawPass_00673bf9, 0x00673bf9) == 0U && item[4] < 0x80U) {
        item[4] = static_cast<uint8_t>(item[4] + 8U);
      }
      if ((item[0] & 1U) == 0U) {
        item[1] = static_cast<uint8_t>(item[1] + 1U);
      }
      break;
    case 2U:
      if (item[4] <= 8U) {
        item[1] = 0U;
        return pkt;
      }
      if (CL_GLOBAL_VAR(uint8_t, g_TutMsgDrawPass_00673bf9, 0x00673bf9) == 0U) {
        item[4] = static_cast<uint8_t>(item[4] - 8U);
      }
      break;
    default:
      break;
  }

  if (CL_GLOBAL_VAR(uint8_t, g_TutMsgDrawPass_00673bf9, 0x00673bf9) == 1U) {
    const uint8_t f = static_cast<uint8_t>((item[2] + 1U) & 0x0fU);
    item[2] = f;
    const uint32_t col = (static_cast<uint32_t>(item[4]) << 24) | 0x808080U;
    return CL_PermTex_DrawTile00411e80(
        pkt, x + 0x598, y + 0x168, static_cast<int32_t>(f >> 1), 0x35, 8, 1, col, 0U);
  }
  return pkt;
}

// 0x00417fa0 FUN_00417fa0 (CL_TutMsg_DrawPromptBtn00417fa0)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_TutMsg_DrawPromptBtn00417fa0(
    int32_t pkt, int32_t x, int32_t y, uint8_t* item, const uint8_t* ctx) {
  (void)ctx;
  const uint8_t st0 = item[1];
  switch (st0) {
    case 0U:
      if ((item[0] & 1U) == 0U) return pkt;
      item[1] = static_cast<uint8_t>(st0 + 1U);
      item[4] = 0U;
      // fallthrough to case 1
    case 1U:
      if (CL_GLOBAL_VAR(uint8_t, g_TutMsgDrawPass_00673bf9, 0x00673bf9) == 0U) {
        item[4] = static_cast<uint8_t>(item[4] + 0x10U);
      }
      if (item[4] >= 0x80U) {
        item[4] = 0x80U;
        item[0] |= 2U;
      }
      // fallthrough to case 2
    case 2U:
      if ((item[0] & 1U) == 0U) {
        item[2] = 0x21U;
        item[4] = 0x80U;
        item[1] = static_cast<uint8_t>(item[1] + 1U);
      }
      break;
    case 3U: {
      uint8_t c = item[2];
      item[4] = static_cast<uint8_t>((((static_cast<int32_t>(c) / 3) & 1) << 7) + 0x40);
      if (CL_GLOBAL_VAR(uint8_t, g_TutMsgDrawPass_00673bf9, 0x00673bf9) == 0U) {
        c = static_cast<uint8_t>(c - 1U);
        item[2] = c;
      }
      if (item[2] == 0U) {
        item[0] &= static_cast<uint8_t>(~2U);
        item[1] = static_cast<uint8_t>(st0 + 1U);
        item[4] = 0x40U;
      }
      break;
    }
    case 4U:
      if (item[4] <= 8U) {
        item[1] = 0U;
        return pkt;
      }
      if (CL_GLOBAL_VAR(uint8_t, g_TutMsgDrawPass_00673bf9, 0x00673bf9) == 0U) {
        item[4] = static_cast<uint8_t>(item[4] - 8U);
      }
      break;
    default:
      break;
  }

  if (CL_GLOBAL_VAR(uint8_t, g_TutMsgDrawPass_00673bf9, 0x00673bf9) == 1U) {
    const uint32_t col = (static_cast<uint32_t>(item[4]) << 24) | 0x808080U;
    CL_PermTex_DrawQuad(pkt, x + 0xbf8, y + 0x15d8, 0x36, col, 0U);
  }
  return pkt;
}

// 0x004180e0 FUN_004180e0 (CL_TutMsg_DrawTitleTex004180e0)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_TutMsg_DrawTitleTex004180e0(
    int32_t pkt, int32_t x, int32_t y, uint8_t* item, const uint8_t* ctx) {
  switch (item[1]) {
    case 0U:
      if ((item[0] & 1U) == 0U) return pkt;
      item[1] = static_cast<uint8_t>(item[1] + 1U);
      item[4] = 0U;
      // fallthrough to case 1
    case 1U:
      if (ctx[3] != 0U) {
        item[4] = 0x80U;
      }
      if (CL_GLOBAL_VAR(uint8_t, g_TutMsgDrawPass_00673bf9, 0x00673bf9) == 0U && item[4] < 0x80U) {
        item[4] = static_cast<uint8_t>(item[4] + 8U);
      }
      if ((item[0] & 1U) == 0U) {
        item[1] = static_cast<uint8_t>(item[1] + 1U);
      }
      break;
    case 2U:
      if (item[4] <= 8U) {
        item[1] = 0U;
        return pkt;
      }
      if (CL_GLOBAL_VAR(uint8_t, g_TutMsgDrawPass_00673bf9, 0x00673bf9) == 0U) {
        item[4] = static_cast<uint8_t>(item[4] - 8U);
      }
      break;
    default:
      break;
  }

  if (CL_GLOBAL_VAR(uint8_t, g_TutMsgDrawPass_00673bf9, 0x00673bf9) == 1U) {
    uint16_t tw = 0U, th = 0U;
    uint32_t tex_h = 0U;
    memcpy(&tw, ctx + 0x60U, 2U);
    memcpy(&th, ctx + 0x62U, 2U);
    memcpy(&tex_h, ctx + 0x50U, 4U);
    const int32_t x0 = x + 0x7f8;
    const int32_t x1 = x0 + static_cast<int32_t>(tw);
    const int32_t y0 = y + 0xf8;
    const int32_t y1 = y0 + static_cast<int32_t>(th);
    CL_2DTex_Bind(reinterpret_cast<uintptr_t>(cl_ptr32_decode<void>(tex_h)));
    CL_D3D_Apply2DFlags(0x156U);
    const float a = static_cast<float>(item[4]) * 0.0078125f;
    float verts[18];
    verts[0]  = static_cast<float>(x0) * 0.0625f;
    verts[1]  = static_cast<float>(y0) * 0.0625f;
    verts[2]  = CL_ConvertDepthIndexToZ(0x100);
    verts[3]  = 1.0f; verts[4]  = 1.0f; verts[5]  = 1.0f; verts[6]  = a;
    verts[7]  = 0.0f; verts[8]  = 0.0f;
    verts[9]  = static_cast<float>(x1) * 0.0625f;
    verts[10] = static_cast<float>(y1) * 0.0625f;
    verts[11] = CL_ConvertDepthIndexToZ(0x100);
    verts[12] = 1.0f; verts[13] = 1.0f; verts[14] = 1.0f; verts[15] = a;
    verts[16] = static_cast<float>(tw) * 0.0625f;
    verts[17] = static_cast<float>(th) * 0.0625f;
    CL_2D_EmitVerticesScaled(4, 4, verts, 2, 1U);
  }
  return pkt;
}

// 0x004182c0 FUN_004182c0 (CL_TutMsg_DrawPicTex004182c0)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_TutMsg_DrawPicTex004182c0(
    int32_t pkt, int32_t x, int32_t y, uint8_t* item, const uint8_t* ctx) {
  switch (item[1]) {
    case 0U:
      if ((item[0] & 1U) == 0U) return pkt;
      item[1] = static_cast<uint8_t>(item[1] + 1U);
      item[4] = 0U;
      // fallthrough to case 1
    case 1U:
      if (ctx[3] != 0U) {
        item[4] = 0x80U;
      }
      if (CL_GLOBAL_VAR(uint8_t, g_TutMsgDrawPass_00673bf9, 0x00673bf9) == 0U && item[4] < 0x80U) {
        item[4] = static_cast<uint8_t>(item[4] + 8U);
      }
      if ((item[0] & 1U) == 0U) {
        item[1] = static_cast<uint8_t>(item[1] + 1U);
      }
      break;
    case 2U:
      if (item[4] <= 8U) {
        item[1] = 0U;
        return pkt;
      }
      if (CL_GLOBAL_VAR(uint8_t, g_TutMsgDrawPass_00673bf9, 0x00673bf9) == 0U) {
        item[4] = static_cast<uint8_t>(item[4] - 8U);
      }
      break;
    default:
      break;
  }

  if (CL_GLOBAL_VAR(uint8_t, g_TutMsgDrawPass_00673bf9, 0x00673bf9) == 1U) {
    uint16_t tw = 0U, th = 0U;
    uint32_t tex_h = 0U;
    memcpy(&tw, ctx + 0x78U, 2U);
    memcpy(&th, ctx + 0x7aU, 2U);
    memcpy(&tex_h, ctx + 0x68U, 4U);
    const int32_t x0 = x - 8;
    const int32_t x1 = x0 + static_cast<int32_t>(tw);
    const int32_t y0 = y + 0x418;
    const int32_t y1 = y0 + static_cast<int32_t>(th);
    CL_2DTex_Bind(reinterpret_cast<uintptr_t>(cl_ptr32_decode<void>(tex_h)));
    CL_D3D_Apply2DFlags(0x156U);
    const float a = static_cast<float>(item[4]) * 0.0078125f;
    float verts[18];
    verts[0]  = static_cast<float>(x0) * 0.0625f;
    verts[1]  = static_cast<float>(y0) * 0.0625f;
    verts[2]  = CL_ConvertDepthIndexToZ(0x100);
    verts[3]  = 1.0f; verts[4]  = 1.0f; verts[5]  = 1.0f; verts[6]  = a;
    verts[7]  = 0.0f; verts[8]  = 0.0f;
    verts[9]  = static_cast<float>(x1) * 0.0625f;
    verts[10] = static_cast<float>(y1) * 0.0625f;
    verts[11] = CL_ConvertDepthIndexToZ(0x100);
    verts[12] = 1.0f; verts[13] = 1.0f; verts[14] = 1.0f; verts[15] = a;
    verts[16] = static_cast<float>(tw) * 0.0625f;
    verts[17] = static_cast<float>(th) * 0.0625f;
    CL_2D_EmitVerticesScaled(4, 4, verts, 2, 1U);
  }
  return pkt;
}

// 0x004184a0 FUN_004184a0 (CL_TutMsg_DrawBodyTex004184a0)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_TutMsg_DrawBodyTex004184a0(
    int32_t pkt, int32_t x, int32_t y, uint8_t* item, const uint8_t* ctx) {
  switch (item[1]) {
    case 0U:
      if ((item[0] & 1U) == 0U) return pkt;
      item[1] = static_cast<uint8_t>(item[1] + 1U);
      item[2] = 0U;
      item[4] = 0U;
      // fallthrough to case 1
    case 1U: {
      if (CL_GLOBAL_VAR(uint8_t, g_TutMsgDrawPass_00673bf9, 0x00673bf9) == 0U) {
        item[2] = static_cast<uint8_t>(item[2] + 3U);
      }
      uint16_t th = 0U;
      memcpy(&th, ctx + 0x92U, 2U);
      const int32_t lim = static_cast<int32_t>(th >> 4) + 0x10;
      if (static_cast<int32_t>(item[2]) >= lim || ctx[3] != 0U) {
        item[4] = 0x80U;
        item[1] = static_cast<uint8_t>(item[1] + 1U);
      }
      // fallthrough to case 2
    }
    case 2U:
      if ((item[0] & 1U) == 0U) {
        item[1] = static_cast<uint8_t>(item[1] + 1U);
      }
      break;
    case 3U:
      if (item[4] <= 8U) {
        item[1] = 0U;
        return pkt;
      }
      if (CL_GLOBAL_VAR(uint8_t, g_TutMsgDrawPass_00673bf9, 0x00673bf9) == 0U) {
        item[4] = static_cast<uint8_t>(item[4] - 8U);
      }
      break;
    default:
      break;
  }

  if (CL_GLOBAL_VAR(uint8_t, g_TutMsgDrawPass_00673bf9, 0x00673bf9) == 1U) {
    uint16_t tw = 0U, th = 0U;
    uint32_t tex_h = 0U;
    memcpy(&tw, ctx + 0x90U, 2U);
    memcpy(&th, ctx + 0x92U, 2U);
    memcpy(&tex_h, ctx + 0x80U, 4U);
    const int32_t x0 = x - 8;
    const int32_t x1 = x0 + static_cast<int32_t>(tw);
    const int32_t y0 = y + 0xcf8;
    const int32_t y1 = y0 + static_cast<int32_t>(th);
    if (item[4] != 0U) {
      CL_2DTex_Bind(reinterpret_cast<uintptr_t>(cl_ptr32_decode<void>(tex_h)));
      CL_D3D_Apply2DFlags(0x156U);
      const float a = static_cast<float>(item[4]) * 0.0078125f;
      float verts[18];
      verts[0]  = static_cast<float>(x0) * 0.0625f;
      verts[1]  = static_cast<float>(y0) * 0.0625f;
      verts[2]  = CL_ConvertDepthIndexToZ(0x100);
      verts[3]  = 1.0f; verts[4]  = 1.0f; verts[5]  = 1.0f; verts[6]  = a;
      verts[7]  = 0.0f; verts[8]  = 0.0f;
      verts[9]  = static_cast<float>(x1) * 0.0625f;
      verts[10] = static_cast<float>(y1) * 0.0625f;
      verts[11] = CL_ConvertDepthIndexToZ(0x100);
      verts[12] = 1.0f; verts[13] = 1.0f; verts[14] = 1.0f; verts[15] = a;
      verts[16] = static_cast<float>(tw) * 0.0625f;
      verts[17] = static_cast<float>(th) * 0.0625f;
      CL_2D_EmitVerticesScaled(4, 4, verts, 2, 1U);
    } else {
      int32_t y_front = y0 + (static_cast<int32_t>(item[2]) << 4);
      int32_t y_back = y_front - 0x100;
      if (y_front < y0) y_front = y0;
      if (y_back < y0) y_back = y0;
      if (y_front > y1) y_front = y1;
      if (y_back > y1) y_back = y1;
      const int32_t v_front = y_front - y0;
      const int32_t v_back = y_back - y0;

      CL_2DTex_Bind(reinterpret_cast<uintptr_t>(cl_ptr32_decode<void>(tex_h)));
      CL_D3D_Apply2DFlags(0x15cU);

      const float x0_f = static_cast<float>(x0) * 0.0625f;
      const float x1_f = static_cast<float>(x1) * 0.0625f;
      const float y0_f = static_cast<float>(y0) * 0.0625f;
      const float y_back_f = static_cast<float>(y_back) * 0.0625f;
      const float y_front_f = static_cast<float>(y_front) * 0.0625f;
      const float y1_f = static_cast<float>(y1) * 0.0625f;
      const float w_f = static_cast<float>(tw);
      const float h_f = static_cast<float>(th);
      const float vb_f = static_cast<float>(v_back);
      const float vf_f = static_cast<float>(v_front);
      const float z0 = CL_ConvertDepthIndexToZ(0x100);
      const float z1 = CL_ConvertDepthIndexToZ(0x100);
      const float z2 = CL_ConvertDepthIndexToZ(0x100);
      const float z3 = CL_ConvertDepthIndexToZ(0x100);

      float s1[44] = {
        x0_f, y0_f,     z0, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1.0f,
        x1_f, y0_f,     z1, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,  w_f, 0.0f, 1.0f,
        x0_f, y_back_f, z2, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f, vb_f, 1.0f,
        x1_f, y_back_f, z3, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,  w_f, vb_f, 1.0f,
      };
      CL_2D_EmitVerticesScaled(2, 3, s1, 4, 1U);

      const float z4 = CL_ConvertDepthIndexToZ(0x100);
      const float z5 = CL_ConvertDepthIndexToZ(0x100);
      const float z6 = CL_ConvertDepthIndexToZ(0x100);
      const float z7 = CL_ConvertDepthIndexToZ(0x100);
      float s2[44] = {
        x0_f, y_front_f, z4, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, vf_f, 1.0f,
        x1_f, y_front_f, z5, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f,  w_f, vf_f, 1.0f,
        x0_f, y1_f,      z6, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,  h_f, 1.0f,
        x1_f, y1_f,      z7, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f,  w_f,  h_f, 1.0f,
      };
      CL_2D_EmitVerticesScaled(2, 3, s2, 4, 1U);
    }
  }
  return pkt;
}

// 0x00417900 FUN_00417900 (CL_TutMsg_RenderOrStepAll00417900)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_TutMsg_RenderOrStepAll00417900(uint8_t* ctx) {
  if (CL_GLOBAL_VAR(uint8_t, g_TutMsgDrawPass_00673bf9, 0x00673bf9) == 1U) {
    CL_NoOpLog();
    typedef int32_t (CL_STDCALL *PFN_SetRS)(void*, uint32_t, uint32_t);
    void* dev = reinterpret_cast<void*>(CL_GLOBAL_VAR(uintptr_t, g_D3DDeviceGlobal, 0x00b4dbd0));
    void** vt = *reinterpret_cast<void***>(dev);
    reinterpret_cast<PFN_SetRS>(vt[0xc8U / 4U])(dev, 0x16U, 1U);
    dev = reinterpret_cast<void*>(CL_GLOBAL_VAR(uintptr_t, g_D3DDeviceGlobal, 0x00b4dbd0));
    vt = *reinterpret_cast<void***>(dev);
    reinterpret_cast<PFN_SetRS>(vt[0xc8U / 4U])(dev, 0x1cU, 0U);

    CL_Hud_Begin2DPass0040f200();
    CL_GsTest_Apply(0x38002ULL);
    CL_D3D_Apply2DFlags(0x146U);
    float verts[18] = {};
    verts[0]  = 0.0f;   verts[1]  = 0.0f;   verts[2]  = CL_ConvertDepthIndexToZ(0x100);
    verts[3]  = 0.0f;   verts[4]  = 0.0f;   verts[5]  = 0.0f;   verts[6]  = 0.75f;
    verts[7]  = 0.0f;   verts[8]  = 0.0f;
    verts[9]  = 512.0f; verts[10] = 448.0f; verts[11] = CL_ConvertDepthIndexToZ(0x100);
    verts[12] = 0.0f;   verts[13] = 0.0f;   verts[14] = 0.0f;   verts[15] = 0.75f;
    verts[16] = 0.0f;   verts[17] = 0.0f;
    CL_2D_EmitVerticesScaled(4, 4, verts, 2, 1U);

    int32_t p = static_cast<int32_t>(cl_ptr32_encode(ctx));
    p = CL_TutMsg_DrawFrame00417b60(p, 0, 0x280, ctx + 0x08U, ctx);
    p = CL_TutMsg_DrawHeaderGlow00417d90(p, 0, 0x280, ctx + 0x0eU, ctx);
    p = CL_TutMsg_DrawPicTex004182c0(p, 0, 0x280, ctx + 0x26U, ctx);
    CL_GsBlend_Apply(0x48ULL);
    p = CL_TutMsg_DrawSpinner00417ec0(p, 0, 0x280, ctx + 0x14U, ctx);
    p = CL_TutMsg_DrawPromptBtn00417fa0(p, 0, 0x280, ctx + 0x1aU, ctx);
    p = CL_TutMsg_DrawTitleTex004180e0(p, 0, 0x280, ctx + 0x20U, ctx);
    CL_TutMsg_DrawBodyTex004184a0(p, 0, 0x280, ctx + 0x2cU, ctx);
    CL_GsBlend_Apply(0x44ULL);
    CL_Hud_End2DPass0040f230();
    CL_D3D_RestoreDefaultStatesAfterUI();
  } else {
    const int32_t p = static_cast<int32_t>(cl_ptr32_encode(ctx));
    CL_TutMsg_DrawFrame00417b60(p, 0, 0x280, ctx + 0x08U, ctx);
    CL_TutMsg_DrawHeaderGlow00417d90(p, 0, 0x280, ctx + 0x0eU, ctx);
    CL_TutMsg_DrawPicTex004182c0(p, 0, 0x280, ctx + 0x26U, ctx);
    CL_TutMsg_DrawSpinner00417ec0(p, 0, 0x280, ctx + 0x14U, ctx);
    CL_TutMsg_DrawPromptBtn00417fa0(p, 0, 0x280, ctx + 0x1aU, ctx);
    CL_TutMsg_DrawTitleTex004180e0(p, 0, 0x280, ctx + 0x20U, ctx);
    CL_TutMsg_DrawBodyTex004184a0(p, 0, 0x280, ctx + 0x2cU, ctx);
  }
}

// 0x00418c90 FUN_00418c90 (CL_TutMsg_LoadTexSlot00418c90)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_TutMsg_LoadTexSlot00418c90(
    void* slot_v, uint32_t param1, uint32_t param2, int32_t iht_id, uint32_t unused) {
  (void)unused;
  if (static_cast<uint8_t>(CL_Iht_FormatPath(iht_id)) == 0U) {
    return 0;
  }
  uint8_t* slot = reinterpret_cast<uint8_t*>(slot_v);
  uint32_t old_h = 0U;
  memcpy(&old_h, slot, 4U);
  if (old_h != 0U) { // 0x418cb1: test %eax,%eax; je 0x418cc4
    CL_2DTex_FreeHandle(reinterpret_cast<uintptr_t>(cl_ptr32_decode<void>(old_h)));
    const uint32_t z0 = 0U;
    memcpy(slot, &z0, 4U);
  }
  const uintptr_t tex = CL_2DTex_LoadFile(CL_GLOBAL_PTR(char, g_IhtPathBuf, 0x00630f00), 0U);
  const uint32_t tex_h = cl_ptr32_encode(reinterpret_cast<void*>(tex));
  memcpy(slot, &tex_h, 4U);
  memcpy(slot + 8U, &param1, 4U);
  memcpy(slot + 0x0cU, &param2, 4U);
  int32_t wh[2] = {};
  CL_2DTex_GetSize(tex, wh);
  const uint16_t w_fp4 = static_cast<uint16_t>(wh[0] << 4);
  const uint16_t h_fp4 = static_cast<uint16_t>(wh[1] << 4);
  memcpy(slot + 0x10U, &w_fp4, 2U);
  memcpy(slot + 0x12U, &h_fp4, 2U);
  return 1;
}

// 0x00418bc0 FUN_00418bc0 (CL_TutMsg_LoadImages00418bc0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_TutMsg_LoadImages00418bc0(void* ctx_v, int32_t msg_id) {
  uint8_t* ctx = reinterpret_cast<uint8_t*>(ctx_v);
  CL_Sound_CheckStream2Status(0x14);
  const uint32_t arena = static_cast<uint32_t>(CL_GLOBAL_VAR(uintptr_t, g_ArenaHeadPtr, 0x006320e8));
  int32_t r = CL_TutMsg_LoadTexSlot00418c90(ctx + 0x38U, 0x65421c00U, 0x2003f806U, 0x5bc, arena);
  if (r == 0) return;
  r = CL_TutMsg_LoadTexSlot00418c90(ctx + 0x50U, 0xa1411e00U, 0x2003fc05U, msg_id + 0x5bd, static_cast<uint32_t>(r));
  if (r == 0) return;
  r = CL_TutMsg_LoadTexSlot00418c90(ctx + 0x68U, 0xe5321e40U, 0x20040005U, msg_id + 0x550, static_cast<uint32_t>(r));
  if (r == 0) return;
  r = CL_TutMsg_LoadTexSlot00418c90(ctx + 0x80U, 0xe5421f40U, 0x20040405U, msg_id + 0x586, static_cast<uint32_t>(r));
  if (r == 0) return;
  CL_Pad_SetVibration(0x15, 0, 0, 0, 0);
}

// 0x00480c50 FUN_00480c50 (CL_Sound_DuckForTut00480c50)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Sound_DuckForTut00480c50(void) {
  for (int32_t i = 1; i <= 3; ++i) {
    CL_Unk004818a0(static_cast<uint8_t>(i), 0U);
  }
  for (int32_t i = 5; i <= 0x0e; ++i) {
    CL_Unk004818a0(static_cast<uint8_t>(i), 0U);
  }
  const int32_t v = static_cast<int32_t>(CL_GLOBAL_VAR(uint32_t, g_BgmSavedVol_005ce8bc, 0x005ce8bc));
  CL_Bgm_SetStreamVolPairThunk(static_cast<uint32_t>(v / 4));
  CL_GLOBAL_VAR(uint32_t, g_Unk0068242c, 0x0068242c) = 1U;
}

// 0x004175f0 FUN_004175f0 (CL_TutMsg_StateIdle004175f0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_TutMsg_StateIdle004175f0(uint8_t* ctx) {
  const uint8_t mid = ctx[0];
  if (mid == 0xffU) return;
  ctx[1] = static_cast<uint8_t>(ctx[1] + 1U);
  ctx[2] = 0U;
  ctx[3] = 0U;
  CL_TutMsg_LoadImages00418bc0(ctx, static_cast<int32_t>(mid));
  ctx[0] = 0xffU;
  CL_Sound_PlaySe(0xa00, -1, -1, -1);
  CL_Sound_DuckForTut00480c50();
}

// 0x00417640 FUN_00417640 (CL_TutMsg_StateActive00417640)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_TutMsg_StateActive00417640(uint8_t* ctx) {
  uint32_t* trig = CL_GLOBAL_PTR(uint32_t, g_PadBtnTrigArr, 0x00ad9cf8);
  const uint8_t st = ctx[2];
  switch (st) {
    case 0U:
      ctx[2] = static_cast<uint8_t>(st + 1U);
      memset(ctx + 0x08U, 0, 42U);
      CL_Hud_SetFlag00673329(1U);
      ctx[0x08U] |= 1U;
      trig[0] &= 0xffffff0fU;
      trig[1] &= 0xffffff0fU;
      break;
    case 1U:
      if (CL_GLOBAL_VAR(uint8_t, g_TutMsgKeyReady_00673bf8, 0x00673bf8) == 1U &&
          (((trig[0] | trig[1]) & 0xf0U) != 0U)) {
        ctx[3] = 1U;
        CL_GLOBAL_VAR(uint8_t, g_TutMsgKeyReady_00673bf8, 0x00673bf8) = 0U;
        trig[0] &= 0xffffff0fU;
        trig[1] &= 0xffffff0fU;
      }
      if ((ctx[0x08U] & 2U) != 0U) {
        ctx[2] = static_cast<uint8_t>(ctx[2] + 1U);
        ctx[0x0eU] |= 1U;
        ctx[0x19U] = 1U;
        ctx[0x25U] = 1U;
        ctx[0x2bU] = 0x14U;
        ctx[0x31U] = 0x28U;
        ctx[0x1fU] = 0x78U;
      }
      break;
    case 2U:
      if (CL_GLOBAL_VAR(uint8_t, g_TutMsgKeyReady_00673bf8, 0x00673bf8) == 1U &&
          (((trig[0] | trig[1]) & 0xf0U) != 0U)) {
        ctx[3] = 1U;
        CL_GLOBAL_VAR(uint8_t, g_TutMsgKeyReady_00673bf8, 0x00673bf8) = 0U;
        trig[0] &= 0xffffff0fU;
        trig[1] &= 0xffffff0fU;
      }
      CL_Unk004178b0(ctx, ctx + 0x14U);
      CL_Unk004178b0(ctx, ctx + 0x1aU);
      CL_Unk004178b0(ctx, ctx + 0x20U);
      CL_Unk004178b0(ctx, ctx + 0x26U);
      CL_Unk004178b0(ctx, ctx + 0x2cU);
      if ((ctx[0x1aU] & 2U) != 0U) {
        ctx[2] = static_cast<uint8_t>(ctx[2] + 1U);
        ctx[0x0eU] |= 1U;
      }
      break;
    case 3U:
      if ((((trig[0] | trig[1]) & 0x0800U) != 0U) &&
          CL_GLOBAL_VAR(uint8_t, g_TutMsgKeyReady_00673bf8, 0x00673bf8) != 0U) {
        CL_GLOBAL_VAR(uint8_t, g_TutMsgKeyReady_00673bf8, 0x00673bf8) = 0U;
        ctx[2] = static_cast<uint8_t>(ctx[2] + 1U);
        ctx[0x1aU] &= static_cast<uint8_t>(~1U);
        CL_Sound_PlaySe(0x400, -1, -1, -1);
      }
      break;
    case 4U:
      if ((ctx[0x1aU] & 2U) == 0U) {
        ctx[2] = static_cast<uint8_t>(st + 1U);
        ctx[0x14U] &= static_cast<uint8_t>(~1U);
        ctx[0x20U] &= static_cast<uint8_t>(~1U);
        ctx[0x26U] &= static_cast<uint8_t>(~1U);
        ctx[0x2cU] &= static_cast<uint8_t>(~1U);
      }
      break;
    case 5U:
      if (ctx[0x15U] == 0U && ctx[0x21U] == 0U && ctx[0x27U] == 0U && ctx[0x2dU] == 0U) {
        ctx[2] = static_cast<uint8_t>(st + 1U);
        ctx[0x0eU] &= static_cast<uint8_t>(~1U);
      }
      break;
    case 6U:
      if (ctx[0x0fU] == 0U) {
        ctx[2] = static_cast<uint8_t>(st + 1U);
        ctx[0x08U] &= static_cast<uint8_t>(~1U);
      }
      break;
    case 7U:
      if (ctx[0x09U] == 0U) {
        ctx[1] = static_cast<uint8_t>(ctx[1] + 1U);
      }
      break;
    default:
      break;
  }
}

// 0x004178e0 FUN_004178e0 (CL_TutMsg_StateFinish004178e0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_TutMsg_StateFinish004178e0(uint8_t* ctx) {
  ctx[1] = 0U;
  CL_Hud_SetFlag00673329(0U);
  CL_Sound_ResetAllVols00480ca0();
  CL_Hud_Shutdown();
}

// 0x004175b0 FUN_004175b0 (CL_TutMsg_Tick004175b0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_TutMsg_Tick004175b0(void) {
  typedef void (CL_CDECL *TutStateFn)(uint8_t*);
  static const TutStateFn kTutStateTbl_005b3f58[3] = {
    &CL_TutMsg_StateIdle004175f0,
    &CL_TutMsg_StateActive00417640,
    &CL_TutMsg_StateFinish004178e0,
  };
  uint8_t* ctx = CL_GLOBAL_PTR(uint8_t, g_HudMsgBannerState_00673b60, 0x00673b60);
  kTutStateTbl_005b3f58[ctx[1]](ctx);
  if (ctx[1] != 0U) {
    CL_GLOBAL_VAR(uint8_t, g_TutMsgDrawPass_00673bf9, 0x00673bf9) = 0U;
    CL_TutMsg_RenderOrStepAll00417900(ctx);
  }
}

// 0x004f83e0 FUN_004f83e0 (CL_MsgBox_StepAndDraw004f83e0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_MsgBox_StepAndDraw004f83e0(void) {
  uint8_t* q = CL_GLOBAL_PTR(uint8_t, g_MsgQueueWork, 0x00acaea8);
  const size_t o_cnt   = 0x00acaeaaU - 0x00acaea8U;
  const size_t o_xf    = 0x00acafecU - 0x00acaea8U;
  const size_t o_yf    = 0x00acaff0U - 0x00acaea8U;
  const size_t o_tmr   = 0x00acaff6U - 0x00acaea8U;
  const size_t o_state = 0x00acaff8U - 0x00acaea8U;
  const size_t o_hold  = 0x00acaffcU - 0x00acaea8U;
  const size_t o_ovr   = 0x00acaffeU - 0x00acaea8U;
  const size_t o_cur   = 0x00acb000U - 0x00acaea8U;
  const size_t o_ovre  = 0x00acb014U - 0x00acaea8U;

  int16_t state = 0;
  memcpy(&state, q + o_state, 2U);
  auto resolve_desc = [&]() -> const int16_t* {
    int16_t type = 0, idx = 0;
    memcpy(&type, q + o_cur + 0x0aU, 2U);
    memcpy(&idx, q + o_cur + 0x08U, 2U);
    const int16_t* desc = nullptr;
    int32_t tex_idx = 0;
    if (type == 1) {
      desc = kBossMsgDesc_006021a8[static_cast<int32_t>(idx)];
      tex_idx = 0;
    } else {
      const uint8_t* tbl = cl_ptr32_decode<const uint8_t>(
          CL_GLOBAL_VAR(uint32_t, g_Unk00acaea4, 0x00acaea4));
      desc = reinterpret_cast<const int16_t*>(tbl + static_cast<ptrdiff_t>(idx) * 24);
      tex_idx = static_cast<int32_t>(idx);
    }
    CL_Unk004f8ac0(0x2300U, 0x2500U, tex_idx);
    return desc;
  };
  auto draw_box = [&](const int16_t* desc, float ratio, int32_t alpha) {
    float xf = 0.0f, yf = 0.0f;
    memcpy(&xf, q + o_xf, 4U);
    memcpy(&yf, q + o_yf, 4U);
    const int32_t w = static_cast<int32_t>(desc[4]);
    const int32_t h = static_cast<int32_t>(desc[5]);
    const uintptr_t cmd = CL_GLOBAL_VAR(uintptr_t, g_RenderCmdPtr, 0x007b4180);
    int32_t n = CL_Msg_DrawBoxBordersAndScissor(
        cmd + 0x10U, xf, yf, xf + static_cast<float>(w), yf + static_cast<float>(h), ratio);
    n += CL_Msg_DrawWindowBgQuad(
        cmd + static_cast<uintptr_t>(n + 1) * 0x10U,
        xf, yf, xf + static_cast<float>(w), yf + static_cast<float>(h), alpha);
    n += CL_Msg_SetupDrawGsState(cmd + static_cast<uintptr_t>(n + 1) * 0x10U);
    const int32_t rgba[4] = { 0x80, 0x80, 0x80, alpha };
    n += static_cast<int32_t>(CL_Debug_DrawTexturedLine00489e00(
        static_cast<uint32_t>(cmd + static_cast<uintptr_t>(n + 1) * 0x10U),
        xf, yf, xf + static_cast<float>(w), yf + static_cast<float>(h),
        0xffff, 8, 8, (w << 4) - 8, (h << 4) - 8, rgba));
    CL_D3D_PrepareAdditive855(cmd + static_cast<uintptr_t>(n + 1) * 0x10U);
  };

  switch (state) {
    case 0: {
      const int16_t s1 = 1;
      memcpy(q + o_state, &s1, 2U);
      // fallthrough to case 1
    }
    case 1: {
      int16_t ovr = 0, hold = 0;
      memcpy(&ovr, q + o_ovr, 2U);
      memcpy(&hold, q + o_hold, 2U);
      if (ovr != 0 && hold == 1) {
        const int16_t s2 = 2;
        memcpy(q + o_state, &s2, 2U);
        memcpy(q + o_cur, q + o_ovre, 20U);
        memcpy(q + o_xf, q + o_ovre, 4U);
        memcpy(q + o_yf, q + o_ovre + 4U, 4U);
        return;
      }
      int16_t qcnt = 0;
      memcpy(&qcnt, q + o_cnt, 2U);
      if (qcnt == 0) return;
      const int16_t s2 = 2;
      memcpy(q + o_state, &s2, 2U);
      uint8_t* ent = CL_MsgQueue_Pop();
      memcpy(q + o_cur, ent, 20U);
      memcpy(q + o_xf, q + o_cur, 4U);
      memcpy(q + o_yf, q + o_cur + 4U, 4U);
      return;
    }
    case 2: {
      const int16_t s3 = 3, z0 = 0;
      memcpy(q + o_state, &s3, 2U);
      memcpy(q + o_tmr, &z0, 2U);
      // fallthrough to case 3
    }
    case 3: {
      const int16_t* desc = resolve_desc();
      int16_t tmr = 0;
      memcpy(&tmr, q + o_tmr, 2U);
      float ratio = 0.0f;
      if (tmr > 8) ratio = 1.0f;
      else if (tmr < 0) ratio = 0.0f;
      else ratio = static_cast<float>(tmr) * 0.125f;
      draw_box(desc, ratio, static_cast<int32_t>(ratio * 128.0f));
      ++tmr;
      memcpy(q + o_tmr, &tmr, 2U);
      if (tmr >= 8) {
        const int16_t s4 = 4;
        memcpy(q + o_state, &s4, 2U);
      }
      return;
    }
    case 4: {
      const int16_t s5 = 5, z0 = 0;
      memcpy(q + o_state, &s5, 2U);
      memcpy(q + o_tmr, &z0, 2U);
      // fallthrough to case 5
    }
    case 5: {
      const int16_t* desc = resolve_desc();
      draw_box(desc, 1.0f, 0x80);
      int16_t tmr = 0, wait_m = 0;
      memcpy(&tmr, q + o_tmr, 2U);
      ++tmr;
      memcpy(q + o_tmr, &tmr, 2U);
      memcpy(&wait_m, q + o_cur + 0x12U, 2U);
      if (wait_m == 0) {
        if (tmr >= desc[9]) {
          const int16_t s6 = 6;
          memcpy(q + o_state, &s6, 2U);
        }
      } else {
        int16_t hold = 0;
        memcpy(&hold, q + o_hold, 2U);
        if (hold == 2) {
          const int16_t s6 = 6, z0 = 0;
          memcpy(q + o_state, &s6, 2U);
          memcpy(q + o_hold, &z0, 2U);
        }
      }
      return;
    }
    case 6: {
      const int16_t s7 = 7, z0 = 0;
      memcpy(q + o_state, &s7, 2U);
      memcpy(q + o_tmr, &z0, 2U);
      // fallthrough to case 7
    }
    case 7: {
      const int16_t* desc = resolve_desc();
      int16_t tmr = 0;
      memcpy(&tmr, q + o_tmr, 2U);
      float base = 0.0f;
      if (tmr > 8) base = 1.0f;
      else if (tmr < 0) base = 0.0f;
      else base = static_cast<float>(tmr) * 0.125f;
      const float ratio = 1.0f - base;
      draw_box(desc, ratio, static_cast<int32_t>(ratio * 128.0f));
      ++tmr;
      memcpy(q + o_tmr, &tmr, 2U);
      if (tmr >= 8) {
        const int16_t z0 = 0;
        memcpy(q + o_state, &z0, 2U);
      }
      return;
    }
    default:
      return;
  }
}

// 0x004f9280 FUN_004f9280 (CL_MsgBox_Tick004f9280)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_MsgBox_Tick004f9280(void) {
  CL_MsgBox_StepAndDraw004f83e0();
  return 0;
}

// 0x00417490 FUN_00417490 (CL_Hud_TickBannersAndMsgs00417490)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Hud_TickBannersAndMsgs00417490(void) {
  CL_BannerText_Tick0042b970(CL_GLOBAL_PTR(uint8_t, g_MenuCursorWork_00673b08, 0x00673b08));
  CL_TutMsg_Tick004175b0();
  if (menu_slot_ref<uint8_t>(0x00ad6384U) == 0U && CL_TutMsg_IsActive00418d40() == 0) {
    CL_MsgBox_Tick004f9280();
  }
}

extern "C" {
uint32_t CL_CDECL CL_Offscreen_BeginScene(void);
uint32_t CL_CDECL CL_Offscreen_ClearZ(void);
uint32_t CL_CDECL CL_Offscreen_EndScene(void);
uint32_t CL_CDECL CL_Offscreen_BlitToRT1(void);
uint32_t CL_CDECL CL_Offscreen_BlitToScreen(void);
void     CL_CDECL CL_ShadowQueue_RenderAndClear(void);
void     CL_CDECL CL_Fx_DrawScreenEffects00488780(void);
void     CL_CDECL CL_LockReticle_Draw004ecf30(void);
void     CL_CDECL CL_ScreenFlash_Flush004404c0(void);
void     CL_CDECL CL_Combat_DrawFadeAndLetterbox0042ed90(void);
void     CL_CDECL CL_EnemyHpBar_DrawAll00425660(void);
void     CL_CDECL CL_EnemyMarker_DrawAll00425e00(void);
void     CL_CDECL CL_Hud_Draw(void);
void     CL_CDECL CL_TutMsg_Draw00417560(void);
void     CL_CDECL CL_StageClearBanner_Draw004168c0(void);
void     CL_CDECL CL_Font_PrintfDebugColored00402a70(uint8_t color_idx, int16_t x, int16_t y, const char* fmt, ...);
}

// 0x00421840 FUN_00421840 (CL_Combat_RunTick)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Combat_RunTick(void) {
  CL_GLOBAL_VAR(uint8_t, g_ScreenFadeActive, 0x0067555e) = 1U;
  CL_GLOBAL_VAR(uint32_t, g_D3DDrawCallCount, 0x00a5d150) = 0U;

  if (CL_GLOBAL_VAR(int32_t, g_CombatQpfInit_00675580, 0x00675580) == 0) {
    int64_t qpf_tmp = 0;
    CL_GLOBAL_VAR(int32_t, g_CombatQpfInit_00675580, 0x00675580) = 1;
    cl_plat_query_perf_freq(&qpf_tmp);
    CL_GLOBAL_VAR(int64_t, g_CombatQpf_00675578, 0x00675578) = qpf_tmp;
  }

  int64_t qpc_tmp = 0;
  cl_plat_query_perf_counter(&qpc_tmp);
  CL_GLOBAL_VAR(uint32_t, g_GameUpdatePhase, 0x00acad58) = 0U;
  int64_t t0 = 0;
  cl_plat_query_perf_counter(&t0);
  CL_GLOBAL_VAR(uint8_t, g_CombatLoopAbortFlag, 0x0067555f) = 0U;

  for (int32_t i = 0; i < CL_GLOBAL_VAR(int32_t, g_FadeStepCount, 0x005b57a8); ++i) {
    CL_Combat_PadFlags();
    if (i > 0) {
      CL_GLOBAL_VAR(uint32_t, g_PadHoldTickCnt, 0x00675574) = 0U;
    }
    CL_Combat_StepAndBuildQueues();
  }
  CL_Combat_CheckExitOrRetry();

  int64_t t_now = 0;
  cl_plat_query_perf_counter(&t_now);
  const int64_t dt_think = t_now - t0;

  CL_Offscreen_BeginScene();
  CL_Offscreen_ClearZ();
  CL_GLOBAL_VAR(uint32_t, g_GameUpdatePhase, 0x00acad58) = 1U;
  int64_t t1 = 0;
  cl_plat_query_perf_counter(&t1);
  CL_Combat_StepAndBuildQueues();
  CL_Combat_RenderFrame();
  CL_ShadowQueue_RenderAndClear();
  cl_plat_query_perf_counter(&t_now);
  const int64_t dt_obj = t_now - t1;

  CL_GLOBAL_VAR(uint32_t, g_GameUpdatePhase, 0x00acad58) = 2U;
  int64_t t2 = 0;
  cl_plat_query_perf_counter(&t2);
  CL_Combat_StepAndBuildQueues();
  CL_Fx_DrawScreenEffects00488780();
  cl_plat_query_perf_counter(&t_now);
  const int64_t dt_fx = t_now - t2;

  int64_t t3 = 0;
  cl_plat_query_perf_counter(&t3);
  CL_Offscreen_EndScene();
  CL_Offscreen_BlitToRT1();
  CL_Offscreen_BeginScene();
  if (menu_slot_ref<uint8_t>(0x00ad6384U) == 0U && CL_TutMsg_IsActive00418d40() == 0) {
    CL_MsgBox_Tick004f9280();
  }
  CL_LockReticle_Draw004ecf30();
  CL_ScreenFlash_Flush004404c0();
  CL_Combat_DrawFadeAndLetterbox0042ed90();
  CL_EnemyHpBar_DrawAll00425660();
  CL_EnemyMarker_DrawAll00425e00();
  CL_Offscreen_EndScene();
  CL_Offscreen_BlitToScreen();
  cl_plat_query_perf_counter(&t_now);
  const int64_t dt_present = t_now - t3;

  int64_t t4 = 0;
  cl_plat_query_perf_counter(&t4);
  CL_Hud_Draw();
  CL_TutMsg_Draw00417560();
  CL_StageClearBanner_Draw004168c0();
  cl_plat_query_perf_counter(&t_now);
  const int64_t dt_2d = t_now - t4;

  cl_plat_query_perf_counter(&qpc_tmp);
  int64_t t_end = 0;
  cl_plat_query_perf_counter(&t_end);
  CL_GLOBAL_VAR(int64_t, g_CombatLastQpc_00675548, 0x00675548) = t_end;

  if (static_cast<int32_t>(CL_GLOBAL_VAR(uint32_t, g_ConfigOutputFps, 0x00a5d14c)) >= 1) {
    const double qpf_d = static_cast<double>(CL_GLOBAL_VAR(int64_t, g_CombatQpf_00675578, 0x00675578));
    const int64_t dt_total = dt_2d + dt_present + dt_fx + dt_obj + dt_think;
    const float fps_think = static_cast<float>(qpf_d / static_cast<double>(dt_think));
    const float fps_obj = static_cast<float>(qpf_d / static_cast<double>(dt_obj));
    const float fps_fx = static_cast<float>(qpf_d / static_cast<double>(dt_fx));
    const float fps_present = static_cast<float>(qpf_d / static_cast<double>(dt_present));
    const float fps_2d = static_cast<float>(qpf_d / static_cast<double>(dt_2d));
    const float fps_total = static_cast<float>(qpf_d / static_cast<double>(dt_total));

    CL_D3D_SetStateFlag(0x1eU, 1);
    CL_D3D_SetStateFlag(0x1fU, 1);

    if (static_cast<int32_t>(CL_GLOBAL_VAR(uint32_t, g_ConfigOutputFps, 0x00a5d14c)) >= 2) {
      uint8_t col_think = 5U;
      uint8_t col_obj = 5U;
      uint8_t col_fx = 5U;
      if (fps_think < fps_obj) {
        if (fps_think < fps_fx) {
          col_think = 2U;
        } else {
          col_fx = 2U;
        }
      } else {
        if (fps_obj < fps_fx) {
          col_obj = 2U;
        } else {
          col_fx = 2U;
        }
      }

      int32_t w = static_cast<int32_t>(fps_think);
      int32_t f = static_cast<int32_t>((fps_think - static_cast<float>(w)) * 100.0f);
      CL_Font_PrintfDebugColored00402a70(col_think, 10, 100, "think      FPS %04d.%02d", w, f);

      w = static_cast<int32_t>(fps_obj);
      f = static_cast<int32_t>((fps_obj - static_cast<float>(w)) * 100.0f);
      CL_Font_PrintfDebugColored00402a70(col_obj, 10, 120, "objectDraw FPS %04d.%02d", w, f);

      w = static_cast<int32_t>(fps_fx);
      f = static_cast<int32_t>((fps_fx - static_cast<float>(w)) * 100.0f);
      CL_Font_PrintfDebugColored00402a70(col_fx, 10, 140, "effectDraw FPS %04d.%02d", w, f);

      w = static_cast<int32_t>(fps_present);
      f = static_cast<int32_t>((fps_present - static_cast<float>(w)) * 100.0f);
      CL_Font_PrintfDebugColored00402a70(5U, 10, 160, "present    FPS %04d.%02d", w, f);

      w = static_cast<int32_t>(fps_2d);
      f = static_cast<int32_t>((fps_2d - static_cast<float>(w)) * 100.0f);
      CL_Font_PrintfDebugColored00402a70(5U, 10, 180, "2DDraw     FPS %04d.%02d", w, f);

      uint8_t col_tot = 2U;
      if (fps_total > 60.0f) {
        col_tot = 5U;
      } else if (fps_total > 30.0f) {
        col_tot = 6U;
      } else if (fps_total > 20.0f) {
        col_tot = 1U;
      }
      w = static_cast<int32_t>(fps_total);
      f = static_cast<int32_t>((fps_total - static_cast<float>(w)) * 100.0f);
      CL_Font_PrintfDebugColored00402a70(col_tot, 10, 210, "total      FPS %04d.%02d", w, f);

      CL_Font_PrintfDebugColored00402a70(
          5U, 10, 300, "drawprim count %04d",
          CL_GLOBAL_VAR(uint32_t, g_D3DDrawCallCount, 0x00a5d150));
    }

    const int32_t sc = CL_GLOBAL_VAR(int32_t, g_FadeStepCount, 0x005b57a8);
    uint8_t col_vsync = 2U;
    if (sc == 1) {
      col_vsync = 5U;
    } else if (sc == 2) {
      col_vsync = 6U;
    } else if (sc == 3) {
      col_vsync = 1U;
    }
    CL_Font_PrintfDebugColored00402a70(
        col_vsync, 10, 10, "Wait VSync FPS %.02f", 60.0 / static_cast<double>(sc));

    const float cpu_fps = CL_GLOBAL_VAR(float, g_GameFpsB, 0x00673c04);
    uint8_t col_cpu = 2U;
    if (cpu_fps > 60.0f) {
      col_cpu = 5U;
    } else if (cpu_fps > 30.0f) {
      col_cpu = 6U;
    } else if (cpu_fps > 20.0f) {
      col_cpu = 1U;
    }
    int32_t wc = static_cast<int32_t>(cpu_fps);
    int32_t fc = static_cast<int32_t>((cpu_fps - static_cast<float>(wc)) * 100.0f);
    CL_Font_PrintfDebugColored00402a70(col_cpu, 200, 10, "CPU FPS %04d.%02d", wc, fc);

    const float gpu_fps = CL_GLOBAL_VAR(float, g_GameFpsA, 0x00673c20);
    uint8_t col_gpu = 2U;
    if (gpu_fps > 60.0f) {
      col_gpu = 5U;
    } else if (gpu_fps > 30.0f) {
      col_gpu = 6U;
    } else if (gpu_fps > 20.0f) {
      col_gpu = 1U;
    }
    int32_t wg = static_cast<int32_t>(gpu_fps);
    int32_t fg = static_cast<int32_t>((gpu_fps - static_cast<float>(wg)) * 100.0f);
    CL_Font_PrintfDebugColored00402a70(col_gpu, 200, 30, "GPU FPS %04d.%02d", wg, fg);
  }

  if (CL_GLOBAL_VAR(uint8_t, g_CombatLoopAbortFlag, 0x0067555f) == 1U) {
    CL_GLOBAL_VAR(uint8_t, g_GameInitPresentFlag, 0x00673c2c) = 1U;
    CL_GLOBAL_VAR(uint8_t, g_CombatLoopAbortFlag, 0x0067555f) = 0U;
  }
  CL_GLOBAL_VAR(uint8_t, g_ScreenFadeActive, 0x0067555e) = 0U;
}

extern "C" {
void     CL_CDECL CL_VfsPool_ReleaseSlot(int32_t list_idx);
void     CL_CDECL CL_Combat_ResetTables0042df70(void);
void     CL_CDECL CL_Player_SquadReset(int32_t slot_idx);
void     CL_CDECL CL_NoOpLog(void);
void     CL_CDECL CL_Scene_SetFadeLevel(uint32_t v);
void     CL_CDECL CL_Fx_InitScreenEffects004897a0(void);
void     CL_CDECL CL_Unk004f68f0(void);
void     CL_CDECL CL_Gs_ResetTexSlotRing(void);
void     CL_CDECL CL_FxTask_ResetAll(void);
void     CL_CDECL CL_WallCol_ResetCount(void);
void     CL_CDECL CL_Hud_LoadStageCockpitAndMinimap0040ee10(void);
void     CL_CDECL CL_Inter_LoadConfirmIcons(void);
void     CL_CDECL CL_Combat_ClearQueueSlots(void);
void     CL_CDECL CL_Hud_InitWork0040ef70(void* actor, uint32_t slot_idx);
void     CL_CDECL CL_Hud_ResetBannerAndMsgTable00417470(void);
void     CL_CDECL CL_Unk004fa980(void);
char*    CL_CDECL CL_Str_FormatTemp(const char* fmt, ...);
void     CL_CDECL CL_Font_DrawStringSimple(int32_t x, int32_t y, uint32_t color, const char* text);
void     CL_CDECL CL_Sound_SetOverrideVal(uint32_t val);
void     CL_CDECL CL_Bgm_FadeOutAndQuery00482ac0(void);
int32_t  CL_CDECL CL_Sound_CheckStream2Status(int32_t mode);
void     CL_CDECL CL_Sound_ResetSeState(void);
uint32_t CL_CDECL CL_Pad_SetVibration(int32_t, int32_t, int32_t, int32_t, int32_t);
void     CL_CDECL CL_Sound_LoadStageBanks(int32_t char_id, int32_t stage_id);
void     CL_CDECL CL_Bgm_StopAndFade00482ae0(void);
int32_t  CL_CDECL CL_Bgm_PrepareStage(int32_t stage_id, int32_t flag);
uint8_t  CL_CDECL CL_Sound_CheckBgmRunning004825c0(void);
int32_t  CL_CDECL CL_Bgm_StartStage(int32_t stage_id, int32_t flag);
void     CL_CDECL CL_Fade_AccelerateEnd(void);
void     CL_CDECL CL_Unk00433000(void);
void     CL_CDECL CL_Unk00434370(void);
void     CL_CDECL CL_Font_PrintfDebugColored00402a70(uint8_t color_idx, int16_t x, int16_t y, const char* fmt, ...);
void     CL_CDECL CL_StageGrid_ReleaseAll(void);
void     CL_CDECL CL_SceneObj_AllocStub(void);
void     CL_CDECL CL_TempMat_Identity_Thunk(void);
void     CL_CDECL CL_Pad_SetSubState(void* pad_ptr, int32_t mode);
void     CL_CDECL CL_ResetRenderQueueIndex(void);
void     CL_CDECL CL_Fog_InitGsPacketTemplates(void);
void     CL_CDECL CL_PermTex_ReloadAll(void);
void     CL_CDECL CL_Unk004f8170(void);
void     CL_CDECL CL_Unk004f7b10(void);
void     CL_CDECL CL_Ui_FreeTex00675568(void);
void     CL_CDECL CL_UiTex_FreeAllGroups(void);
void     CL_CDECL CL_McSys_UnloadSprites(void);
void     CL_CDECL CL_Unk004f83b0(void);
void     CL_CDECL CL_Combat_GameOverTick(void);
void     CL_CDECL CL_Title_Enter(void);
void     CL_CDECL CL_Title_Exit(void);
void     CL_CDECL CL_Title_Tick(void);
void     CL_CDECL CL_Title_UnloadSubSprite(void);
void     CL_CDECL CL_ItemIcon_Unload(void);
void     CL_CDECL CL_Unk00424b50(void);
void     CL_CDECL CL_Bgm_StopThunk(void);
void     CL_CDECL CL_Bgm_FadeOutThunk(int32_t fade_frames);
uint32_t CL_CDECL CL_MainFw_GetWindowed(void);
void     CL_CDECL CL_Win_SetCursorVisible(int32_t show);
}

// 0x00421430 FUN_00421430 (CL_Combat_LoadPhaseStep)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Combat_LoadPhaseStep(void) {
  uint16_t& step = menu_slot_ref<uint16_t>(0x00ad2e1eU);
  const uint8_t* mc = reinterpret_cast<const uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_MissionConfigWork, 0x00ad9b30));
  const uint8_t stage_id = mc[0x10];
  const uint8_t restart = menu_slot_ref<uint8_t>(0x00ad6134U);

  switch (step) {
    case 0: {
      CL_ActorList_Reset();
      CL_VfsPool_ReleaseSlot(1);
      CL_VfsPool_ReleaseSlot(2);
      CL_GLOBAL_VAR(uint32_t, g_LoadNowLoadingDots, 0x00675570) &= 0xffffff00U;
      if (restart == 0U) {
        CL_Alg_LoadP00(0);
      }
      CL_Combat_ResetTables0042df70();
      menu_slot_ref<uint16_t>(0x00ad2e2cU) = 300U;
      CL_Player_SquadReset(0);
      const uint32_t pad_prev = CL_GLOBAL_VAR(uint32_t, g_PadButtonsPrev, 0x00ad6418);
      if ((pad_prev & 0x100U) == 0U && (pad_prev & 0x200U) != 0U) {
        CL_NoOpLog();
      }
      CL_GLOBAL_VAR(uint32_t, g_PrngSeed, 0x00ad6410) = 0U;
      const uint16_t r0 = CL_Rand16();
      // 004214b3 calls original CRT srand0057d184, paired with
      // CL_Alg_Rand16's cl_plat_crt_rand (0057d191), not the host libc RNG.
      cl_plat_crt_srand(r0);
      const uint16_t r1 = CL_Rand16();
      CL_Scene_SetFadeLevel(static_cast<uint32_t>(r1 | 1U));
      CL_Font_Load(0);
      break;
    }
    case 1:
      CL_Stage_InitHudSpritePoolB();
      CL_NoOpLog();
      CL_Stage_ClearRenderLists(2);
      CL_FxTask_ResetAll();
      CL_NoOpLog();
      CL_Fx_InitScreenEffects004897a0();
      CL_Unk004f68f0();
      CL_NoOpLog();
      CL_Gs_ResetTexSlotRing();
      CL_Stage_InitHudSpritePoolA();
      CL_Stage_ClearQueueSortTmp();
      CL_EffectMgr_Reset();
      CL_Stage_ClearBackBufferQuad();
      CL_Stage_SelectFogHwMode(static_cast<int32_t>(stage_id));
      CL_GLOBAL_VAR(uint16_t, g_RenderFogTarget, 0x006754f0) = 0U;
      CL_GLOBAL_VAR(uint16_t, g_RenderFogCur, 0x00675554) = 0U;
      CL_WallCol_ResetCount();
      break;
    case 2:
      if (restart == 0U) {
        if (CL_Cpc_LoadSlot(static_cast<int16_t>(static_cast<uint16_t>(stage_id) + 0x200U)) == 0U) {
#if defined(CL_VITA)
          cl_plat_diag_log("LoadPhase FAIL step=2 Cpc_LoadSlot stg=%u", static_cast<unsigned>(stage_id));
#endif
          menu_slot_ref<uint16_t>(0x00ad2e1cU) = 10U;
          goto loading_ui;
        }
      }
      if (CL_Stage_BindCamCpc(menu_slot_base(0x00ad54c0U), static_cast<int16_t>(static_cast<uint16_t>(stage_id) + 0x200U)) == 0U) {
#if defined(CL_VITA)
        cl_plat_diag_log("LoadPhase FAIL step=2 BindCamCpc stg=%u", static_cast<unsigned>(stage_id));
#endif
        menu_slot_ref<uint16_t>(0x00ad2e1cU) = 10U;
        goto loading_ui;
      }
      CL_GLOBAL_VAR(uint32_t, g_StageLightTemplatePtr_00675540, 0x00675540) =
          cl_ptr32_encode(CL_GLOBAL_PTR(float, g_StageLightTemplate, 0x006037a0));
      CL_LightRig_InitFromTemplate(
          CL_GLOBAL_PTR(uint8_t, g_StageLightRig, 0x00af5f28),
          CL_GLOBAL_PTR(float, g_StageLightTemplate, 0x006037a0));
      CL_LightRig_UpdateDir(CL_GLOBAL_PTR(uint8_t, g_StageLightRig, 0x00af5f28), 3);
      CL_LightRig_SyncSceneLights(CL_GLOBAL_PTR(uint8_t, g_StageLightRig, 0x00af5f28));
      CL_Camera_SetDepthFadeRange(0.0f, 0.0f);
      break;
    case 3:
      CL_Stage_InitCamVisGrid();
      if (restart == 0U && CL_Stage_LoadAndInitBounds(static_cast<int32_t>(stage_id)) == 0U) {
#if defined(CL_VITA)
        cl_plat_diag_log("LoadPhase FAIL step=3 LoadAndInitBounds stg=%u", static_cast<unsigned>(stage_id));
#endif
        menu_slot_ref<uint16_t>(0x00ad2e1cU) = 10U;
        goto loading_ui;
      }
      CL_Stage_SelectSlot(0);
      CL_Stage_ResetTileVisibility();
      break;
    case 4:
      if (restart == 0U) {
        CL_StageItems_LoadBinfAndTbl();
        CL_Stage_LoadEnvTexture(static_cast<int32_t>(stage_id));
        CL_Hud_LoadStageCockpitAndMinimap0040ee10();
        CL_Inter_LoadConfirmIcons();
      }
      break;
    case 5: {
      CL_Enemy_ResetList();
      CL_ActorList_Reset();
      CL_StageSubList_Reset();
      CL_Combat_ClearQueueSlots();
      uint32_t* p0 = CL_GLOBAL_PTR(uint32_t, g_Player0Buf, 0x00ad9f28);
      uint32_t* p1 = CL_GLOBAL_PTR(uint32_t, g_Player1Buf, 0x00adc030);
      memset(p0, 0, 0x842U * 4U);
      memset(p1, 0, 0x842U * 4U);
      const int32_t cid = static_cast<int32_t>(static_cast<int8_t>(mc[0x0e]));
      if (mc[0x0d] == 0U) {
        CL_Player_Setup(p0, 0U, cid);
      } else {
        const uint8_t f = CL_GLOBAL_VAR(uint8_t, g_CoopSlotFlag_00afa7cc, 0x00afa7cc);
        CL_Player_Setup(p0, (f != 0U) ? 1U : 0U, cid);
        CL_Player_Setup(p1, (f == 0U) ? 1U : 0U, cid);
      }
      break;
    }
    case 6: {
      uint32_t* p0 = CL_GLOBAL_PTR(uint32_t, g_Player0Buf, 0x00ad9f28);
      uint32_t* p1 = CL_GLOBAL_PTR(uint32_t, g_Player1Buf, 0x00adc030);
      if (mc[0x0d] == 0U) {
        CL_Hud_InitWork0040ef70(p0, (mc[0x0c] != 0U) ? 1U : 0U);
        CL_Hud_ResetBannerAndMsgTable00417470();
      } else {
        const uint8_t f = CL_GLOBAL_VAR(uint8_t, g_CoopSlotFlag_00afa7cc, 0x00afa7cc);
        CL_Hud_InitWork0040ef70((f != 0U) ? p1 : p0, 1U);
        CL_Hud_ResetBannerAndMsgTable00417470();
      }
      break;
    }
    case 7: {
      CL_StageObj_ResetList();
      CL_WaveSpawner_ResetGlobalState();
      CL_WaveSpawner_InitPool();
      CL_Camera_ResetAll();
      uint8_t* cam_w = reinterpret_cast<uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_CombatCameraWork, 0x00afb918));
      CL_GLOBAL_VAR(uint32_t, g_ActiveCameraPtr, 0x00ad6408) = cl_ptr32_encode(cam_w);
      const uint16_t z16 = 0U;
      memcpy(cam_w + 6U, &z16, 2U);
      CL_CameraSlot_ResetAll();
      CL_Gcs_LoadAndStart();
      CL_NoOpLog();
      CL_Unk004fa980();
      break;
    }
    case 8:
      CL_Camera_Init();
      CL_Stage_SetupCameraFadeObj();
      if (stage_id != 0U) {
        CL_NoOpLog();
      }
      break;
    default:
      CL_GLOBAL_VAR(uint8_t, g_LoadNowLoadingFlag, 0x00675552) = 0U;
      return 1U;
  }
  ++step;

loading_ui:
  if (CL_GLOBAL_VAR(uint8_t, g_LoadNowLoadingFlag, 0x00675552) != 0U) {
    uint32_t& dots = CL_GLOBAL_VAR(uint32_t, g_LoadNowLoadingDots, 0x00675570);
    const char* msg = CL_Str_FormatTemp("now loading ... %d", dots & 0xffU);
    CL_Font_DrawStringSimple(0x10, 0x18, 0x80544640U, msg);
    dots = (dots & 0xffffff00U) | ((dots + 1U) & 0xffU);
  }
  return 0U;
}

// 0x00421200 FUN_00421200 (CL_Combat_StateUpdate)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Combat_StateUpdate(void) {
  uint16_t& state = menu_slot_ref<uint16_t>(0x00ad2e1cU);
  const uint8_t* mc = reinterpret_cast<const uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_MissionConfigWork, 0x00ad9b30));
#if defined(CL_VITA)
  static int s_last_csu_stg = -1;
  static int s_last_csu_st = -1;
  if (static_cast<int>(mc[0x10]) != s_last_csu_stg || static_cast<int>(state) != s_last_csu_st) {
    s_last_csu_stg = static_cast<int>(mc[0x10]);
    s_last_csu_st = static_cast<int>(state);
    cl_plat_diag_log("Combat_StateUpdate stg=%u state=%u step=%u loop=%u nl=%u",
                     static_cast<unsigned>(mc[0x10]), static_cast<unsigned>(state),
                     static_cast<unsigned>(menu_slot_ref<uint16_t>(0x00ad2e1eU)),
                     static_cast<unsigned>(CL_GLOBAL_VAR(uint8_t, g_LoopActiveFlag, 0x005bc818)),
                     static_cast<unsigned>(CL_GLOBAL_VAR(uint8_t, g_NowLoadingActive_00694d88, 0x00694d88)));
  }
#endif
  switch (state) {
    case 0:
      menu_slot_ref<uint8_t>(0x00ad63eeU) |= 1U;
      menu_slot_ref<uint16_t>(0x00ad2e1eU) = 0U;
      state = (mc[0x0d] != 0U) ? 1U : 3U;
      CL_Sound_SetOverrideVal(0U);
      CL_Bgm_FadeOutAndQuery00482ac0();
      CL_Sound_CheckStream2Status(0xa);
      CL_GLOBAL_VAR(uint32_t, g_PadInitZeroA, 0x00630dec) = 0U;
      break;
    case 1:
      state = 3U;
      break;
    case 2:
      break;
    case 3:
      if (CL_Combat_LoadPhaseStep() != 0U) {
        state = 4U;
      }
      break;
    case 4:
      CL_Sound_ResetSeState();
      CL_Pad_SetVibration(0xb, 0, 0, 0, 0);
      CL_Sound_LoadStageBanks(static_cast<int32_t>(mc[0x0e]), static_cast<int32_t>(mc[0x10]));
      CL_Sound_CheckStream2Status(static_cast<int32_t>(0x80000005U));
      CL_Bgm_StopAndFade00482ae0();
      CL_Bgm_PrepareStage(static_cast<int32_t>(mc[0x10]), static_cast<int32_t>(mc[0x11]));
      state = 5U;
      break;
    case 5:
      if (CL_Sound_CheckBgmRunning004825c0() != 0U) {
        CL_Sound_SetOverrideVal(1U);
        state = 6U;
      }
      break;
    case 6:
      state = (mc[0x0d] != 0U) ? 7U : 8U;
      break;
    case 7:
      state = 8U;
      break;
    case 8:
      CL_Bgm_StartStage(static_cast<int32_t>(mc[0x10]), static_cast<int32_t>(mc[0x11]));
      CL_Fade_AccelerateEnd();
      state = 9U;
      break;
    case 9: {
      menu_slot_ref<uint8_t>(0x00ad63eeU) &= 0xfeU;
      menu_slot_ref<uint8_t>(0x00ad6134U) = 1U;
      menu_slot_ref<uint16_t>(0x00ad2e1aU) += 1U;
      menu_slot_ref<uint32_t>(0x00ad6140U) = 0U;
      state = 0U;
      const uint8_t* p0 = reinterpret_cast<const uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_Player0Buf, 0x00ad9f28));
      uint16_t cid = 0U;
      memcpy(&cid, p0 + 0x1ceU, 2U);
      if (cid == 0U) {
        CL_Unk00433000();
      } else {
        CL_Unk00434370();
      }
      break;
    }
    case 10:
      CL_Font_PrintfDebugColored00402a70(
          2U, 0x67, 0xef, "STAGE LOAD ERROR PUSH START!![%02d]", static_cast<int32_t>(mc[0x10]));
      if ((CL_GLOBAL_PTR(uint32_t, g_PadBtnTrigArr, 0x00ad9cf8)[0] & 0x800U) != 0U) {
        CL_Scene_SetClearColorRgb(0U, 0U, 0U);
        CL_Task_YieldSwitch(reinterpret_cast<uintptr_t>(&CL_BootTask), 0U, 0U);
      }
      break;
    default:
      break;
  }
}

// 0x00422090 FUN_00422090 (CL_Combat_InitArenaState)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Combat_InitArenaState(void) {
  uint16_t& sub = menu_slot_ref<uint16_t>(0x00ad2e1aU);
  if (static_cast<int32_t>(sub) >= 0 && static_cast<int32_t>(sub) <= 1) {
    ++sub;
    return;
  }
  CL_StageGrid_ReleaseAll();
  CL_VfsPool_InitAll();
  CL_Cpc_ResetTables();
  CL_Cpc_ResetModelBind();
  CL_SceneObj_AllocStub();
  CL_TempMat_Identity_Thunk();
  memset(CL_GLOBAL_PTR(uint32_t, g_MenuSlotData, 0x00ad2a38), 0, 0x39b8U);
  menu_slot_ref<uint8_t>(0x00ad63eeU) |= 0x80U;
  const uint8_t* mc = reinterpret_cast<const uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_MissionConfigWork, 0x00ad9b30));
  menu_slot_ref<uint8_t>(0x00ad6137U) = static_cast<uint8_t>(1U << (mc[0x09] & 7U));
  CL_Pad_SetSubState(CL_GLOBAL_PTR(uint8_t, g_PadStructs, 0x00ad6428), 1);
  CL_Pad_SetSubState(CL_GLOBAL_PTR(uint8_t, g_PadStructs, 0x00ad6428) + 0x880, 1);
  CL_ResetRenderQueueIndex();
  CL_Fog_InitGsPacketTemplates();
  CL_PermTex_ReloadAll();
  CL_FxTask_ResetAll();
  CL_Fx_InitScreenEffects004897a0();
  CL_Unk004f8170();
  CL_NoOpLog();
  CL_Unk004f7b10();
  menu_slot_ref<uint16_t>(0x00ad2e18U) = 1U;
  sub = 0U;
}

extern "C" {
void CL_CDECL CL_NoOp_00405ba0(void);
void CL_CDECL CL_Combat_CheckPauseTrigger00422270(void);
void CL_CDECL CL_Sound_DuckForTut00480c50(void);
void CL_CDECL CL_PauseBlur_ReserveSlot00489ae0(void);
void CL_CDECL CL_PauseBlur_Reset00489930(void);
void CL_CDECL CL_PauseBlur_DrawFrame00489950(void);
void CL_CDECL CL_Sound_ResetAllVols00480ca0(void);
void CL_CDECL CL_PauseBlur_FlushAndReset00489a50(void);
void CL_CDECL CL_Combat_PauseScreenTick004222e0(void);
}

// 0x00422170 FUN_00422170 (CL_Combat_UpdateActive)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Combat_UpdateActive(void) {
  CLTraceFrameScope trace_frame; // Port audit instrumentation, inert unless enabled.
  if (CL_GLOBAL_VAR(uint8_t, g_FadeReqType, 0x00ad0400) == 0U) {
    CL_NoOp_00405ba0();
    if (CL_MainFw_GetWindowed() == 0U) {
      CL_Win_SetCursorVisible(0);
    }
    CL_GLOBAL_VAR(int32_t, g_InputActivePort, 0x00678a44) = 1;
    CL_GLOBAL_VAR(uint8_t, g_CombatPadFlag555c, 0x0067555c) = 0U;
    CL_GLOBAL_VAR(uint8_t, g_CombatPadFlag555d, 0x0067555d) = 0U;

    typedef void (CL_CDECL *CombatSubFn)(void);
    static const CombatSubFn kCombatSubTable_005ba5c0[3] = {
        &CL_Combat_StateUpdate,
        &CL_Combat_RunTick,
        &CL_Combat_RunTick,
    };
    const uint16_t sub = menu_slot_ref<uint16_t>(0x00ad2e1aU);
    if (sub < 3U) {
      kCombatSubTable_005ba5c0[sub]();
    }

    ++menu_slot_ref<uint32_t>(0x00ad6140U);
    menu_slot_ref<uint8_t>(0x00ad61c3U) =
        static_cast<uint8_t>((menu_slot_ref<uint8_t>(0x00ad61c3U) + 1U) & 3U);
    if (menu_slot_ref<uint8_t>(0x00ad63eeU) == 0U) {
      CL_Combat_CheckPauseTrigger00422270();
    }
    menu_slot_ref<uint8_t>(0x00ad63eeU) &= 0xf7U;
    if (CL_GLOBAL_VAR(uint8_t, g_FadeReqType, 0x00ad0400) != 0U) {
      CL_Sound_DuckForTut00480c50();
      CL_PauseBlur_ReserveSlot00489ae0();
      CL_PauseBlur_Reset00489930();
    }
    CL_NoOp_00405ba0();
    return;
  }

  CL_GLOBAL_VAR(int32_t, g_InputActivePort, 0x00678a44) = 0;
  if (CL_MainFw_GetWindowed() == 0U) {
    CL_Win_SetCursorVisible(1);
  }
  CL_Offscreen_BeginScene();
  CL_Offscreen_ClearZ();
  if (CL_GLOBAL_VAR(uint8_t, g_FadeReqType, 0x00ad0400) != 0U) {
    CL_PauseBlur_DrawFrame00489950();
  } else {
    CL_Sound_ResetAllVols00480ca0();
    CL_PauseBlur_FlushAndReset00489a50();
  }
  CL_Offscreen_EndScene();
  CL_Offscreen_BlitToScreen();
  CL_Combat_PauseScreenTick004222e0();
}

// 0x00422ab0 FUN_00422ab0 (CL_Combat_EndingWait00422ab0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Combat_EndingWait00422ab0(void) {
  uint16_t& sub = menu_slot_ref<uint16_t>(0x00ad2e1aU);
  if (sub == 0U) {
    menu_slot_ref<uint16_t>(0x00ad2e2aU) = 0x78U;
    sub = 1U;
  } else if (sub == 1U) {
    uint16_t& tmr = menu_slot_ref<uint16_t>(0x00ad2e2aU);
    --tmr;
    if (tmr == 0U) {
      CL_Task_YieldSwitch(
          reinterpret_cast<uintptr_t>(&CL_Title_Tick),
          reinterpret_cast<uintptr_t>(&CL_Title_Enter),
          reinterpret_cast<uintptr_t>(&CL_Title_Exit));
    } else {
      CL_NoOpLog();
    }
  }
}

// 0x00422b10 FUN_00422b10 (CL_Combat_Enter)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Combat_Enter(void) {
  CL_GLOBAL_VAR(int32_t, g_InputActivePort, 0x00678a44) = 1U;
}

// 0x00422b20 FUN_00422b20 (CL_Combat_Exit)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Combat_Exit(void) {
  CL_GLOBAL_VAR(int32_t, g_InputActivePort, 0x00678a44) = 0U;
  CL_Ui_FreeTex00675568();
  CL_UiTex_FreeAllGroups();
  CL_GameOver_UnloadSprite();
  CL_McSys_UnloadSprites();
  CL_Unk004f83b0();
  if (CL_MainFw_GetWindowed() == 0U) {
    CL_Win_SetCursorVisible(1);
  }
}

// 0x00422b60 FUN_00422b60 (CL_Combat_Tick)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Combat_Tick(void) {
  uint8_t* t = reinterpret_cast<uint8_t*>(
      CL_GLOBAL_VAR(uintptr_t, g_CurrentTaskPtr, 0x00ad99f4));
  uint16_t ts = 0U;
  memcpy(&ts, t + 0x08U, 2U);
  if (ts == 0U) {
    CL_GLOBAL_VAR(uint8_t, g_LoadNowLoadingFlag, 0x00675552) = 0U;
    menu_slot_ref<uint16_t>(0x00ad2e18U) = 0U;
    ts = 1U;
    memcpy(t + 0x08U, &ts, 2U);
  }
  if (CL_MainFw_GetWindowed() == 0U && menu_slot_ref<uint16_t>(0x00ad2e18U) > 1U) {
    CL_Win_SetCursorVisible(1);
  }
  typedef void (CL_CDECL *CombatModeFn)(void);
  static const CombatModeFn kCombatModeTable[4] = {
    &CL_Combat_InitArenaState,
    &CL_Combat_UpdateActive,
    &CL_Combat_GameOverTick,
    &CL_Combat_EndingWait00422ab0,
  };
  const uint32_t cs = static_cast<uint32_t>(menu_slot_ref<uint16_t>(0x00ad2e18U));
  if (cs < 4U) {
    kCombatModeTable[cs]();
  }
  CL_Task_Yield(1);
}

// ============================================================================
// GameMode Sequencer & Stage Flow (0x00422bf0 .. 0x00424cc0)
// ============================================================================

// 0x00422c50 FUN_00422c50 (CL_GameMode_ResetWork)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_GameMode_ResetWork(void) {
  memset(CL_GLOBAL_PTR(uint32_t, g_GameModeWork, 0x00ad99a0), 0, 8U * 4U);
}

// 0x00427e10 FUN_00427e10 (CL_Mission_ApplyCrestBonuses)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Mission_ApplyCrestBonuses(void) {
  static const int16_t kCrestStatTable[28][4] = {
    {   0,   0,  5, 0 }, {   0,   0, 10, 0 }, {   0,   0, 20, 0 }, {   0,   0, 20, 0 },
    {  50,   0,  0, 0 }, { 100,   0,  0, 0 }, { 150,   0,  0, 0 }, { 150,   0,  0, 0 },
    {   0, 100,  0, 0 }, {   0, 100,  0, 0 }, {   0, 100,  0, 0 }, {   0, 100,  0, 0 },
    {   0,   0,  0, 0 }, {   0,   0,  0, 0 }, {   0,   0,  0, 0 }, {   0,   0,  0, 0 },
    {   0,   0,  0, 1 }, {   0,   0,  0, 2 }, {   0,   0,  0, 4 }, {   0,   0,  0, 4 },
    {   0,   0,  0, 0 }, {   0,   0,  0, 0 }, {   0,   0,  0, 0 }, {   0,   0,  0, 0 },
    {   0, 100,  0, 0 }, {   0, 200,  0, 0 }, {   0, 200,  0, 0 }, {   0, 200,  0, 0 },
  };
  uint8_t* mc = reinterpret_cast<uint8_t*>(
      CL_GLOBAL_PTR(uint32_t, g_MissionConfigWork, 0x00ad9b30));
  const uint8_t ch = mc[0x0e];
  int32_t hp_add = 0, soul_add = 0, def_pct = 0, spd_pct = 0;
  if (ch == 0U) {
    uint32_t lv_bits = 0U;
    memcpy(&lv_bits, mc + 0x28, 4U);
    for (int32_t i = 0; i < 2; ++i) {
      const uint8_t legion_id = mc[0x06 + i];
      if (legion_id != 0xffU) {
        const uint32_t slot = static_cast<uint32_t>(legion_id) * 4U;
        const uint32_t idx = slot + ((lv_bits >> (slot & 0x1fU)) & 0xfU);
        if (idx < 28U) {
          hp_add += kCrestStatTable[idx][0];
          soul_add += kCrestStatTable[idx][1];
          def_pct += kCrestStatTable[idx][2];
          spd_pct += kCrestStatTable[idx][3];
        }
      }
    }
    def_pct = (def_pct << 12) / 100;
    spd_pct = (spd_pct << 12) / 100;
  }
  const size_t ch_off = 0x58U + static_cast<size_t>(ch) * 0x18U;
  int16_t base_hp = 0, base_soul = 0, base_def = 0, base_spd = 0;
  memcpy(&base_soul, mc + 0x18, 2U);
  memcpy(&base_hp, mc + ch_off + 0x00U, 2U);
  memcpy(&base_def, mc + ch_off + 0x04U, 2U);
  memcpy(&base_spd, mc + ch_off + 0x08U, 2U);

  int32_t hp = static_cast<int32_t>(base_hp) + hp_add;
  int32_t soul = static_cast<int32_t>(base_soul) + soul_add;
  int32_t def = static_cast<int32_t>(base_def) + def_pct;
  int32_t spd = static_cast<int32_t>(base_spd) - spd_pct;
  if (hp < 0) hp = 0; else if (hp > 1000) hp = 1000;
  if (soul < 0) soul = 0; else if (soul > 1500) soul = 1500;
  if (def < 0) def = 0; else if (def > 0x5000) def = 0x5000;
  if (spd < 0x333) spd = 0x333; else if (spd > 0x1000) spd = 0x1000;

  const uint16_t hp16 = static_cast<uint16_t>(hp);
  const uint16_t soul16 = static_cast<uint16_t>(soul);
  const uint16_t def16 = static_cast<uint16_t>(def);
  const uint16_t spd16 = static_cast<uint16_t>(spd);
  const uint16_t hundred = 100U;
  memcpy(mc + ch_off + 0x02U, &hp16, 2U);
  memcpy(mc + 0x16, &soul16, 2U);
  memcpy(mc + ch_off + 0x06U, &def16, 2U);
  memcpy(mc + ch_off + 0x0aU, &spd16, 2U);
  memcpy(mc + 0x14, &hundred, 2U);
  memcpy(mc + 0x1a, &hp16, 2U);
}

// 0x00422c90 FUN_00422c90 (CL_GameMode_SetupMissionVars)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_GameMode_SetupMissionVars(void) {
  uint8_t* mc = reinterpret_cast<uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_MissionConfigWork, 0x00ad9b30));
  uint16_t* gm16 = reinterpret_cast<uint16_t*>(CL_GLOBAL_PTR(uint32_t, g_GameModeWork, 0x00ad99a0));
  uint8_t* gm8 = reinterpret_cast<uint8_t*>(gm16);
  uint8_t* unlock = reinterpret_cast<uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_StageUnlockSlot, 0x00afd8c0));

  memset(mc + 0x88, 0, 8U);
  mc[0x02] = 0U;
  memset(mc + 0x90, 0, 16U);
  mc[0x0b] = 0U;
  mc[0x0a] = 0U;
  memset(mc + 0x1c, 0, 4U);
  unlock[0x2c] = 0U;

  const uint32_t ch = mc[0x0e];
  memset(mc + 0x58 + ch * 0x18U + 0x0c, 0, 12U);
  memcpy(mc + 0x58 + ch * 0x18U + 0x06, mc + 0x58 + ch * 0x18U + 0x04, 2U);
  memcpy(mc + 0x58 + ch * 0x18U + 0x0a, mc + 0x58 + ch * 0x18U + 0x08, 2U);
  memcpy(mc + 0x16, mc + 0x18, 2U);
  const uint16_t hundred = 100U;
  memcpy(mc + 0x14, &hundred, 2U);
  mc[0x12] = mc[0x13];
  memcpy(mc + 0x58 + ch * 0x18U + 0x02, mc + 0x58 + ch * 0x18U + 0x00, 2U);
  CL_Mission_ApplyCrestBonuses();

  gm16[2] = 0U; gm16[3] = 0U; gm16[4] = 0U;
  gm16[5] = 0U; gm16[6] = 0U;
  memcpy(mc + 0x1a, mc + 0x58 + ch * 0x18U + 0x02, 2U);

  if (mc[0] != 0U) {
    mc[0] = 0U;
    gm16[1] = unlock[0x31];
    return;
  }
  uint8_t& max_stage = CL_GLOBAL_VAR(uint8_t, g_SaveFilePresent, 0x00ad03e8);
  if (static_cast<int16_t>(max_stage) <= static_cast<int16_t>(gm16[1])) {
    max_stage = gm8[2];
  }
  gm16[1] += 1U;
  unlock[0x31] = gm8[2];
  unlock[0x75] = gm8[2];
}

// 0x00422c70 FUN_00422c70 (CL_GameMode_ResetAndBackup)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_GameMode_ResetAndBackup(void) {
  CL_GameMode_SetupMissionVars();
  memcpy(
      CL_GLOBAL_PTR(uint32_t, g_MissionConfigBackup, 0x00ad9d38),
      CL_GLOBAL_PTR(uint32_t, g_MissionConfigWork, 0x00ad9b30),
      0x70U * 4U);
}

// 0x00424080 FUN_00424080 (CL_Stage_MarkUnlock1)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Stage_MarkUnlock1(void) {
  uint8_t* mc = reinterpret_cast<uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_MissionConfigWork, 0x00ad9b30));
  mc[0x05] = 0U;
  memset(mc + 0x38U, 0, 0x20U);
  memset(mc + 0x28U, 0, 0x10U);
  mc[0x06] = 0U;
  mc[0x07] = 0xffU;
  mc[0x05] |= 1U;
  uint32_t* xp = reinterpret_cast<uint32_t*>(mc + 0x64U + static_cast<size_t>(mc[0x0e]) * 0x18U);
  *xp = 0U;
  mc[0xf4U] = 0U;
}

// 0x004243f0 FUN_004243f0 (CL_Stage_MarkUnlock2)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Stage_MarkUnlock2(void) {
  uint8_t* mc = reinterpret_cast<uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_MissionConfigWork, 0x00ad9b30));
  if (mc[0x00] != 0U) return;
  if (mc[0x04] >= 2U) return;
  mc[0x06U + mc[0x04]] = 2U;
  ++mc[0x04];
  mc[0x05] |= 4U;
}

// 0x00422ec0 FUN_00422ec0 (CL_GameMode_Advance)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_GameMode_Advance(void) {
  uint16_t* gm16 = reinterpret_cast<uint16_t*>(CL_GLOBAL_PTR(uint32_t, g_GameModeWork, 0x00ad99a0));
  gm16[2] += 1U;
  gm16[3] = 0U;
  gm16[4] = 0U;
  gm16[5] = 0U;
  gm16[6] = 0U;
}

// 0x00422ef0 FUN_00422ef0 (CL_GameMode_TryMovieOrAdvance)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_GameMode_TryMovieOrAdvance(uint8_t movie_id, int32_t reinit_gs) {
  extern uint32_t CL_CDECL CL_Title_NoticeFadeStep(int32_t delay_param);
  const uint8_t* mc = reinterpret_cast<const uint8_t*>(
      CL_GLOBAL_PTR(uint32_t, g_MissionConfigWork, 0x00ad9b30));
  if ((mc[0x0f] != 1U || movie_id == 0x12U) && mc[0x00] == 0U &&
      CL_Title_NoticeFadeStep(static_cast<int32_t>(static_cast<int8_t>(movie_id))) != 0U) {
    return;
  }
  CL_GameMode_Advance();
#if defined(CL_VITA)
  cl_plat_diag_log("TryMovieOrAdvance DONE movie=%u reinit_gs=%d -> next_gm2=%d loop=%u nl=%u",
                   static_cast<unsigned>(movie_id), reinit_gs,
                   static_cast<int>(reinterpret_cast<const int16_t*>(
                       CL_GLOBAL_PTR(uint32_t, g_GameModeWork, 0x00ad99a0))[2]),
                   static_cast<unsigned>(CL_GLOBAL_VAR(uint8_t, g_LoopActiveFlag, 0x005bc818)),
                   static_cast<unsigned>(CL_GLOBAL_VAR(uint8_t, g_NowLoadingActive_00694d88, 0x00694d88)));
#endif
  CL_GLOBAL_VAR(uint32_t, g_D3DRenderPrimitiveReady, 0x005d6344) = 1U;
  if (reinit_gs != 0) {
    CL_Gs_ReinitDrawEnv();
  }
}

// 0x004230a0 FUN_004230a0 (CL_StageFlow_DrawNameCard)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_StageFlow_DrawNameCard(void) {
  extern uint32_t CL_CDECL CL_Offscreen_BeginScene(void);
  extern uint32_t CL_CDECL CL_Offscreen_ClearZ(void);
  extern uint32_t CL_CDECL CL_Offscreen_EndScene(void);
  extern uint32_t CL_CDECL CL_Offscreen_CompositeToScreen(void);
  CL_Offscreen_BeginScene();
  CL_Offscreen_ClearZ();
  CL_Title_DrawSubSprite();
  CL_Offscreen_EndScene();
  CL_Offscreen_CompositeToScreen();
}

extern "C" uint32_t CL_CDECL CL_MainFw_GetWindowed(void);                    // 0x004012b0
extern "C" void     CL_CDECL CL_Win_SetCursorVisible(int32_t show);          // 0x00401370
extern "C" void     CL_CDECL CL_Bgm_PlayNameCardTrack(void);                 // 0x00482a70
extern "C" uint32_t CL_CDECL CL_Sound_IsChannelIdleOrLow(void);              // 0x00482a90
extern "C" void     CL_CDECL CL_Bgm_ResumeAllThunk(void);                    // 0x00481950
extern "C" void     CL_CDECL CL_Gs_SetDimAndResetDrawEnv(uint16_t w, uint32_t h); // 0x004839b0

// 0x00422f30 FUN_00422f30 (CL_Stage_NameCardCheck)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Stage_NameCardCheck(int32_t skip_flag) {
  if (CL_MainFw_GetWindowed() == 0U) {
    CL_Win_SetCursorVisible(0);
  }
  const uint8_t* mc = reinterpret_cast<const uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_MissionConfigWork, 0x00ad9b30));
  uint16_t* gm16 = reinterpret_cast<uint16_t*>(CL_GLOBAL_PTR(uint32_t, g_GameModeWork, 0x00ad99a0));
  if (mc[0] != 0U) {
    CL_GameMode_Advance();
    return;
  }
  switch (static_cast<int16_t>(gm16[3])) {
    case 0: {
      CL_GLOBAL_VAR(uint8_t, g_NowLoadingSkip_00694d90, 0x00694d90) = 1U;
      const int32_t idx = static_cast<int32_t>(static_cast<int16_t>(gm16[1])) + 2;
      if (idx >= 0 && idx < 20 && kStageCardPaths[idx]) {
        CL_Title_LoadSubSprite(kStageCardPaths[idx]);
      }
      CL_Bgm_PlayNameCardTrack();
      gm16[3] = 1U;
      break;
    }
    case 1:
      if (CL_Sound_IsChannelIdleOrLow() == 0U) {
        return;
      }
      CL_Bgm_ResumeAllThunk();
      CL_Fade_StartIn(1);
      gm16[3] = 2U;
      [[fallthrough]];
    case 2:
      CL_StageFlow_DrawNameCard();
      if (CL_ScreenFade_InStep4() != 0U) {
        gm16[3] = 3U;
        gm16[6] = 2U;
      }
      break;
    case 3:
      CL_StageFlow_DrawNameCard();
      gm16[6] = static_cast<uint16_t>(static_cast<int16_t>(gm16[6]) - 1);
      if (static_cast<int16_t>(gm16[6]) < 1) {
        if (skip_flag == 0) {
          CL_Fade_StartOut(1);
          gm16[3] = 4U;
        } else {
          CL_Gs_SetDimAndResetDrawEnv(0xb4, 0x880U);
          gm16[3] = 6U;
        }
      }
      break;
    case 4:
      CL_StageFlow_DrawNameCard();
      if (CL_ScreenFade_RunOutFrame() != 0U) {
        gm16[3] = 5U;
      }
      break;
    case 5:
      CL_Bgm_StopThunk();
      CL_GameMode_Advance();
      break;
    case 6:
      CL_StageFlow_DrawNameCard();
      if (CL_GLOBAL_VAR(uint8_t, g_ScreenSaverMode, 0x005d30a4) != 1U) {
        CL_GameMode_Advance();
        return;
      }
      if (CL_GLOBAL_VAR(uint8_t, g_FadeCaptureReq, 0x00694d89) != 1U ||
          CL_GLOBAL_VAR(uint8_t, g_FadeCaptureDone, 0x00694d8a) != 0U) {
        CL_GameMode_Advance();
        return;
      }
      break;
    default:
      break;
  }
}

// 0x004230c0 FUN_004230c0 (CL_StageFlow_EnterCombat)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_StageFlow_EnterCombat(uint8_t stage_id) {
  uint8_t* unlock = reinterpret_cast<uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_StageUnlockSlot, 0x00afd8c0));
  uint16_t* gm16 = reinterpret_cast<uint16_t*>(CL_GLOBAL_PTR(uint32_t, g_GameModeWork, 0x00ad99a0));
  uint8_t* gm8 = reinterpret_cast<uint8_t*>(gm16);
  uint8_t* mc = reinterpret_cast<uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_MissionConfigWork, 0x00ad9b30));
  unlock[0x32] = static_cast<uint8_t>(gm16[2] & 0xffU);
  unlock[0x75] = gm8[2];
  mc[0x10] = stage_id;
  mc[0x11] = 0U;
  mc[0x08] = 1U;
  memcpy(CL_GLOBAL_PTR(uint32_t, g_MissionConfigSaved, 0x00ad0448), mc, 0x70U * 4U);
  CL_Task_YieldSwitch(
      reinterpret_cast<uintptr_t>(&CL_Combat_Tick),
      reinterpret_cast<uintptr_t>(&CL_Combat_Enter),
      reinterpret_cast<uintptr_t>(&CL_Combat_Exit));
}

extern "C" void CL_CDECL CL_Stage_PlotStep(int32_t plot_id);
extern "C" void CL_CDECL CL_Stage_IntermissionStep(void);
extern "C" void CL_CDECL CL_Stage_ResultStep(void);
extern "C" void CL_CDECL CL_Stage_UnlockCardStep(int32_t card_id);
extern "C" void CL_CDECL CL_Stage_BonusUnlockPrompt(void);
extern "C" void CL_CDECL CL_Stage_CreditsStep(void);

// 0x00422e10 FUN_00422e10 (CL_GameMode_StageDispatch)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_GameMode_StageDispatch(void) {
  const int16_t* gm16 = reinterpret_cast<const int16_t*>(
      CL_GLOBAL_PTR(uint32_t, g_GameModeWork, 0x00ad99a0));
  switch (gm16[2]) {
    case 0:  CL_GameMode_TryMovieOrAdvance(0U, 0); break;
    case 1:  CL_Stage_NameCardCheck(1); break;
    case 2:  CL_StageFlow_EnterCombat(1U); break;
    case 3:  CL_GameMode_TryMovieOrAdvance(0x10U, 0); break;
    case 4:  CL_Stage_UnlockCardStep(3); break;
    case 5:  CL_GameMode_TryMovieOrAdvance(0x11U, 0); break;
    case 6:  CL_Stage_ResultStep(); break;
    case 7:  CL_Stage_BonusUnlockPrompt(); break;
    case 8:  CL_Stage_UnlockCardStep(4); break;
    case 9:
      CL_Stage_MarkUnlock1();
      CL_GameMode_Advance();
      break;
    case 10: CL_GameMode_SetupMissionVars(); break;
    default: break;
  }
}

// 0x004240e0 FUN_004240e0 (CL_GameMode_Stage02Dispatch)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_GameMode_Stage02Dispatch(void) {
  const int16_t* gm16 = reinterpret_cast<const int16_t*>(
      CL_GLOBAL_PTR(uint32_t, g_GameModeWork, 0x00ad99a0));
  const uint8_t* mc = reinterpret_cast<const uint8_t*>(
      CL_GLOBAL_PTR(uint32_t, g_MissionConfigWork, 0x00ad9b30));
  switch (gm16[2]) {
    case 0: CL_Stage_IntermissionStep(); break;
    case 1: CL_Stage_PlotStep(0); break;
    case 2: CL_Stage_NameCardCheck(1); break;
    case 3: CL_StageFlow_EnterCombat(4U); break;
    case 4: CL_Stage_ResultStep(); break;
    case 5: CL_Stage_UnlockCardStep(5); break;
    case 6:
      if (mc[0] == 0U) CL_Stage_MarkUnlock2();
      CL_GameMode_SetupMissionVars();
      break;
    default: break;
  }
}

// 0x00424440 FUN_00424440 (CL_GameMode_Stage03Dispatch)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_GameMode_Stage03Dispatch(void) {
  const int16_t* gm16 = reinterpret_cast<const int16_t*>(
      CL_GLOBAL_PTR(uint32_t, g_GameModeWork, 0x00ad99a0));
  switch (gm16[2]) {
    case 0: CL_Stage_IntermissionStep(); break;
    case 1: CL_Stage_NameCardCheck(1); break;
    case 2: CL_StageFlow_EnterCombat(6U); break;
    case 3: CL_GameMode_TryMovieOrAdvance(2U, 0); break;
    case 4: CL_Stage_ResultStep(); break;
    case 5: CL_Stage_UnlockCardStep(6); break;
    case 6: CL_GameMode_SetupMissionVars(); break;
    default: break;
  }
}

// 0x004244b0 FUN_004244b0 (CL_GameMode_Stage04Dispatch)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_GameMode_Stage04Dispatch(void) {
  const int16_t* gm16 = reinterpret_cast<const int16_t*>(
      CL_GLOBAL_PTR(uint32_t, g_GameModeWork, 0x00ad99a0));
  switch (gm16[2]) {
    case 0: CL_Stage_IntermissionStep(); break;
    case 1: CL_Stage_PlotStep(1); break;
    case 2: CL_Stage_NameCardCheck(1); break;
    case 3: CL_StageFlow_EnterCombat(8U); break;
    case 4: CL_Stage_ResultStep(); break;
    case 5: CL_Stage_UnlockCardStep(7); break;
    case 6: CL_GameMode_SetupMissionVars(); break;
    default: break;
  }
}

// 0x00424520 FUN_00424520 (CL_GameMode_Stage05Dispatch)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_GameMode_Stage05Dispatch(void) {
  const int16_t* gm16 = reinterpret_cast<const int16_t*>(
      CL_GLOBAL_PTR(uint32_t, g_GameModeWork, 0x00ad99a0));
  switch (gm16[2]) {
    case 0: CL_Stage_IntermissionStep(); break;
    case 1: CL_Stage_NameCardCheck(1); break;
    case 2: CL_StageFlow_EnterCombat(10U); break;
    case 3: CL_GameMode_TryMovieOrAdvance(3U, 0); break;
    case 4: CL_Stage_ResultStep(); break;
    case 5: CL_Stage_UnlockCardStep(8); break;
    case 6: CL_GameMode_SetupMissionVars(); break;
    default: break;
  }
}

// 0x00424590 FUN_00424590 (CL_GameMode_Stage06Dispatch)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_GameMode_Stage06Dispatch(void) {
  const int16_t* gm16 = reinterpret_cast<const int16_t*>(
      CL_GLOBAL_PTR(uint32_t, g_GameModeWork, 0x00ad99a0));
  switch (gm16[2]) {
    case 0: CL_Stage_IntermissionStep(); break;
    case 1: CL_Stage_PlotStep(2); break;
    case 2: CL_Stage_NameCardCheck(1); break;
    case 3: CL_StageFlow_EnterCombat(13U); break;
    case 4: CL_GameMode_TryMovieOrAdvance(4U, 0); break;
    case 5: CL_Stage_ResultStep(); break;
    case 6: CL_Stage_UnlockCardStep(9); break;
    case 7: CL_GameMode_SetupMissionVars(); break;
    default: break;
  }
}

// 0x00424610 FUN_00424610 (CL_GameMode_Stage07Dispatch)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_GameMode_Stage07Dispatch(void) {
  const int16_t* gm16 = reinterpret_cast<const int16_t*>(
      CL_GLOBAL_PTR(uint32_t, g_GameModeWork, 0x00ad99a0));
  switch (gm16[2]) {
    case 0: CL_Stage_IntermissionStep(); break;
    case 1: CL_Stage_PlotStep(3); break;
    case 2: CL_Stage_NameCardCheck(1); break;
    case 3: CL_StageFlow_EnterCombat(15U); break;
    case 4: CL_Stage_ResultStep(); break;
    case 5: CL_GameMode_SetupMissionVars(); break;
    default: break;
  }
}

// 0x00424670 FUN_00424670 (CL_GameMode_Stage08Dispatch)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_GameMode_Stage08Dispatch(void) {
  const int16_t* gm16 = reinterpret_cast<const int16_t*>(
      CL_GLOBAL_PTR(uint32_t, g_GameModeWork, 0x00ad99a0));
  uint8_t* mc = reinterpret_cast<uint8_t*>(
      CL_GLOBAL_PTR(uint32_t, g_MissionConfigWork, 0x00ad9b30));
  switch (gm16[2]) {
    case 0: CL_Stage_IntermissionStep(); break;
    case 1: CL_Stage_PlotStep(4); break;
    case 2: CL_Stage_NameCardCheck(1); break;
    case 3: CL_StageFlow_EnterCombat(18U); break;
    case 4: CL_GameMode_TryMovieOrAdvance(5U, 0); break;
    case 5: CL_Stage_ResultStep(); break;
    case 6:
      if (mc[0x0f] != 0U) CL_GameMode_Advance();
      else CL_Stage_UnlockCardStep(10);
      break;
    case 7:
      if (mc[0] == 0U) mc[0x0e] = 1U;
      else mc[0x0e] = mc[0x0f];
      CL_GameMode_SetupMissionVars();
      break;
    default: break;
  }
}

// 0x00424720 FUN_00424720 (CL_GameMode_Stage09Dispatch)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_GameMode_Stage09Dispatch(void) {
  const int16_t* gm16 = reinterpret_cast<const int16_t*>(
      CL_GLOBAL_PTR(uint32_t, g_GameModeWork, 0x00ad99a0));
  uint8_t* mc = reinterpret_cast<uint8_t*>(
      CL_GLOBAL_PTR(uint32_t, g_MissionConfigWork, 0x00ad9b30));
  switch (gm16[2]) {
    case 0: CL_Stage_IntermissionStep(); break;
    case 1: CL_Stage_PlotStep(5); break;
    case 2: CL_Stage_NameCardCheck(1); break;
    case 3: CL_StageFlow_EnterCombat(22U); break;
    case 4: CL_GameMode_TryMovieOrAdvance(6U, 0); break;
    case 5: CL_Stage_ResultStep(); break;
    case 6: CL_Stage_UnlockCardStep(11); break;
    case 7:
      if (mc[0] == 0U) mc[0x0e] = mc[0x0f];
      if (mc[0x0f] == 0U) CL_Stage_UnlockCardStep(12);
      else CL_GameMode_Advance();
      break;
    case 8: CL_GameMode_SetupMissionVars(); break;
    default: break;
  }
}

// 0x004247d0 FUN_004247d0 (CL_GameMode_Stage10Dispatch)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_GameMode_Stage10Dispatch(void) {
  const int16_t* gm16 = reinterpret_cast<const int16_t*>(
      CL_GLOBAL_PTR(uint32_t, g_GameModeWork, 0x00ad99a0));
  switch (gm16[2]) {
    case 0: CL_Stage_IntermissionStep(); break;
    case 1: CL_Stage_PlotStep(6); break;
    case 2: CL_Stage_NameCardCheck(1); break;
    case 3: CL_StageFlow_EnterCombat(25U); break;
    case 4: CL_Stage_ResultStep(); break;
    case 5: CL_GameMode_SetupMissionVars(); break;
    default: break;
  }
}

// 0x00424830 FUN_00424830 (CL_GameMode_Stage11Dispatch)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_GameMode_Stage11Dispatch(void) {
  const int16_t* gm16 = reinterpret_cast<const int16_t*>(
      CL_GLOBAL_PTR(uint32_t, g_GameModeWork, 0x00ad99a0));
  switch (gm16[2]) {
    case 0: CL_Stage_IntermissionStep(); break;
    case 1: CL_Stage_NameCardCheck(1); break;
    case 2: CL_StageFlow_EnterCombat(28U); break;
    case 3: CL_GameMode_TryMovieOrAdvance(7U, 1); break;
    case 4: CL_StageFlow_EnterCombat(30U); break;
    case 5: CL_GameMode_TryMovieOrAdvance(8U, 0); break;
    case 6: CL_Stage_ResultStep(); break;
    case 7: CL_GameMode_SetupMissionVars(); break;
    default: break;
  }
}

// 0x004248b0 FUN_004248b0 (CL_GameMode_Stage12Dispatch)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_GameMode_Stage12Dispatch(void) {
  const int16_t* gm16 = reinterpret_cast<const int16_t*>(
      CL_GLOBAL_PTR(uint32_t, g_GameModeWork, 0x00ad99a0));
  switch (gm16[2]) {
    case 0: CL_Stage_IntermissionStep(); break;
    case 1: CL_Stage_PlotStep(7); break;
    case 2: CL_Stage_NameCardCheck(1); break;
    case 3: CL_StageFlow_EnterCombat(31U); break;
    case 4: CL_Stage_ResultStep(); break;
    case 5: CL_Stage_UnlockCardStep(13); break;
    case 6: CL_GameMode_SetupMissionVars(); break;
    default: break;
  }
}

// 0x00424920 FUN_00424920 (CL_GameMode_Stage13Dispatch)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_GameMode_Stage13Dispatch(void) {
  const int16_t* gm16 = reinterpret_cast<const int16_t*>(
      CL_GLOBAL_PTR(uint32_t, g_GameModeWork, 0x00ad99a0));
  switch (gm16[2]) {
    case 0: CL_Stage_IntermissionStep(); break;
    case 1: CL_Stage_NameCardCheck(1); break;
    case 2: CL_StageFlow_EnterCombat(34U); break;
    case 3: CL_Stage_ResultStep(); break;
    case 4: CL_GameMode_SetupMissionVars(); break;
    default: break;
  }
}

// 0x00424970 FUN_00424970 (CL_GameMode_Stage14Dispatch)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_GameMode_Stage14Dispatch(void) {
  const int16_t* gm16 = reinterpret_cast<const int16_t*>(
      CL_GLOBAL_PTR(uint32_t, g_GameModeWork, 0x00ad99a0));
  const uint8_t* mc = reinterpret_cast<const uint8_t*>(
      CL_GLOBAL_PTR(uint32_t, g_MissionConfigWork, 0x00ad9b30));
#if defined(CL_VITA)
  static int s_last_st14_case = -1;
  if (static_cast<int>(gm16[2]) != s_last_st14_case) {
    s_last_st14_case = static_cast<int>(gm16[2]);
    cl_plat_diag_log("Stage14Dispatch case=%d mc0=%u mc0e=%u mc0f=%u stg=%u loop=%u nl=%u",
                     s_last_st14_case, static_cast<unsigned>(mc[0]),
                     static_cast<unsigned>(mc[0x0e]), static_cast<unsigned>(mc[0x0f]),
                     static_cast<unsigned>(mc[0x10]),
                     static_cast<unsigned>(CL_GLOBAL_VAR(uint8_t, g_LoopActiveFlag, 0x005bc818)),
                     static_cast<unsigned>(CL_GLOBAL_VAR(uint8_t, g_NowLoadingActive_00694d88, 0x00694d88)));
  }
#endif
  switch (gm16[2]) {
    case 0:  CL_Stage_IntermissionStep(); break;
    case 1:  CL_GameMode_Advance(); break;
    case 2:  CL_GameMode_TryMovieOrAdvance(9U, 1); break;
    case 3:  CL_StageFlow_EnterCombat(37U); break;
    case 4:  CL_GameMode_TryMovieOrAdvance(13U, 1); break;
    case 5:  CL_StageFlow_EnterCombat(38U); break;
    case 6:  CL_GameMode_TryMovieOrAdvance(14U, 1); break;
    case 7:  CL_StageFlow_EnterCombat(39U); break;
    case 8:  CL_GameMode_TryMovieOrAdvance(18U, 0); break;
    case 9:  CL_Stage_ResultStep(); break;
    case 10: {
      const uint8_t diff = mc[0x09];
      if (diff == 0U) {
        CL_GLOBAL_VAR(uint8_t, g_SaveClearNorm, 0x00ad03ea) = 1U;
      } else if (diff == 1U) {
        CL_GLOBAL_VAR(uint8_t, g_SaveClearNorm, 0x00ad03ea) = 1U;
        CL_GLOBAL_VAR(uint8_t, g_Slot3LoadedFlag, 0x00ad03eb) = 1U;
      } else if (diff == 2U) {
        CL_GLOBAL_VAR(uint8_t, g_SaveClearNorm, 0x00ad03ea) = 1U;
        CL_GLOBAL_VAR(uint8_t, g_Slot3LoadedFlag, 0x00ad03eb) = 1U;
        CL_GLOBAL_VAR(uint8_t, g_ModeUnlockFlag, 0x00ad03ec) = 1U;
      }
      if (mc[0x0f] == 1U) {
        CL_GLOBAL_VAR(uint8_t, g_SaveClearArcia, 0x00ad03e9) = 1U;
      }
      CL_Bgm_FadeOutThunk(600);
      CL_GameMode_Advance();
      break;
    }
    case 11: CL_Stage_CreditsStep(); break;
    case 12:
      CL_GameMode_ResetWork();
      CL_Task_YieldSwitch(
          reinterpret_cast<uintptr_t>(&CL_Title_Tick),
          reinterpret_cast<uintptr_t>(&CL_Title_Enter),
          reinterpret_cast<uintptr_t>(&CL_Title_Exit));
      break;
    default: break;
  }
}

// 0x0044e2c0 FUN_0044e2c0 (CL_GameMode_DummyIdle)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_GameMode_DummyIdle(void) {
}

// 0x00424b80 LAB_00424b80 (CL_GameMode_Exit)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_GameMode_Exit(void) {
  CL_Title_UnloadSubSprite();
  CL_UiTex_FreeAllGroups();
  CL_ItemIcon_Unload();
  CL_Unk00424b50();
  CL_McSys_UnloadSprites();
}

// 0x00424ba0 LAB_00424ba0 (CL_GameMode_Tick)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_GameMode_Tick(void) {
  const uint32_t dir = CL_Title_PollController(0);
  CL_GLOBAL_PTR(uint32_t, g_PadBtnRepeatArr, 0x00ad9cf0)[0] |= dir;
  int16_t* gm16 = reinterpret_cast<int16_t*>(CL_GLOBAL_PTR(uint32_t, g_GameModeWork, 0x00ad99a0));
  if (gm16[0] == 0) {
    gm16[0] = 2;
  }
  if (gm16[0] == 2) {
    typedef void (CL_CDECL *StageDispatchFn)(void);
    static const StageDispatchFn kStageDispatchTable[15] = {
      &CL_GameMode_ResetAndBackup,
      &CL_GameMode_StageDispatch,
      &CL_GameMode_Stage02Dispatch,
      &CL_GameMode_Stage03Dispatch,
      &CL_GameMode_Stage04Dispatch,
      &CL_GameMode_Stage05Dispatch,
      &CL_GameMode_Stage06Dispatch,
      &CL_GameMode_Stage07Dispatch,
      &CL_GameMode_Stage08Dispatch,
      &CL_GameMode_Stage09Dispatch,
      &CL_GameMode_Stage10Dispatch,
      &CL_GameMode_Stage11Dispatch,
      &CL_GameMode_Stage12Dispatch,
      &CL_GameMode_Stage13Dispatch,
      &CL_GameMode_Stage14Dispatch,
    };
    const int32_t idx = static_cast<int32_t>(gm16[1]);
    if (idx >= 0 && idx < 15) {
      kStageDispatchTable[idx]();
    }
  }
  CL_Task_Yield(1);
}

// 0x00424cc0 FUN_00424cc0 (CL_GameMode_EnterScreen)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_GameMode_EnterScreen(void) {
  CL_GameMode_ResetWork();
  CL_Task_YieldSwitch(
      reinterpret_cast<uintptr_t>(&CL_GameMode_Tick),
      reinterpret_cast<uintptr_t>(&CL_GameMode_DummyIdle),
      reinterpret_cast<uintptr_t>(&CL_GameMode_Exit));
}

// 0x00422c10 FUN_00422c10 (CL_GameMode_LaunchSubTask)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_GameMode_LaunchSubTask(int16_t stage_id, int16_t sub_step) {
  CL_GameMode_ResetWork();
  int16_t* gm16 = reinterpret_cast<int16_t*>(CL_GLOBAL_PTR(uint32_t, g_GameModeWork, 0x00ad99a0));
  gm16[1] = stage_id;
  gm16[2] = sub_step;
  CL_Task_YieldSwitch(
      reinterpret_cast<uintptr_t>(&CL_GameMode_Tick),
      reinterpret_cast<uintptr_t>(&CL_GameMode_DummyIdle),
      reinterpret_cast<uintptr_t>(&CL_GameMode_Exit));
}

// 0x00422bf0 FUN_00422bf0 (CL_GameMode_StartOrResume)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_GameMode_StartOrResume(int16_t stage_id) {
  reinterpret_cast<uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_MissionConfigWork, 0x00ad9b30))[0] = 1U;
  CL_Gs_ResetAndInitDrawEnv();
  CL_GameMode_LaunchSubTask(stage_id, 0);
}

// 0x004839b0 FUN_004839b0 (CL_Gs_SetDimAndResetDrawEnv)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Gs_SetDimAndResetDrawEnv(uint16_t w, uint32_t h) {
  uint8_t* fsw = reinterpret_cast<uint8_t*>(CL_GLOBAL_PTR(uint16_t, g_FadeStateWords, 0x00694d64));
  memcpy(fsw + 6U, &w, 2U);
  memcpy(fsw + 8U, &h, 4U);
  CL_Gs_ResetAndInitDrawEnv();
}

// 0x004eb030 FUN_004eb030 (CL_Game_SetTimeSlow)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Game_SetTimeSlow(int32_t dur) {
  extern void CL_CDECL CL_FxBlur_SetTimeSlow(int16_t param);
  uint32_t cur_h = menu_slot_ref<uint32_t>(0x00ad6160U);
  do {
    uint8_t* act = cl_ptr32_decode<uint8_t>(cur_h);
    uint16_t flg = 0U;
    memcpy(&flg, act + 0x1e46U, 2U);
    if ((act[0x1f] & 1U) == 0U) flg |= 1U;
    else flg &= 0xfffeU;
    memcpy(act + 0x1e46U, &flg, 2U);
    memcpy(&cur_h, act + 0x0cU, 4U);
  } while (cur_h != 0U);
  uint8_t* p0 = reinterpret_cast<uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_Player0Buf, 0x00ad9f28));
  p0[0x1e46] |= 1U;
  menu_slot_ref<uint16_t>(0x00ad638cU) = static_cast<uint16_t>(dur);
  CL_FxBlur_SetTimeSlow(static_cast<int16_t>(dur));
}

// 0x004eb080 FUN_004eb080 (CL_Game_ClearTimeSlow)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Game_ClearTimeSlow(void) {
  extern void CL_CDECL CL_FxBlur_ClearTimeSlow(void);
  menu_slot_ref<uint16_t>(0x00ad638cU) = 0U;
  CL_FxBlur_ClearTimeSlow();
}

// ============================================================================
// Batch 134a: Group A callees for combat tick
// ============================================================================

extern "C" {
int32_t  CL_CDECL CL_Gs_WriteReg(uint32_t reg, int32_t ctx, uint32_t lo, uint32_t hi, uintptr_t out_pkt); // 0x00484e30
uint32_t CL_CDECL CL_Fx_DrawFixedVerts004859f0(const uint8_t* pos, const uint8_t* uv,
                                               const uint32_t* col, uint32_t preset,
                                               uintptr_t out_pkt, int32_t count);                         // 0x004859f0
uint32_t CL_CDECL CL_D3D_PrepareAdditiveRenderState(void);                                                // 0x00485760
uint32_t CL_CDECL CL_Debug_DrawScreenLineZ00489c70(uint32_t unused, float x0, float y0,
                                                   float x1, float y1, int32_t z_fixed,
                                                   const int32_t* rgba);                                  // 0x00489c70
void     CL_CDECL CL_2D_BeginBatch(uint32_t prim_type, uint32_t fvf_mode);                                // 0x00407080
void     CL_CDECL CL_2D_FlushBatch(void);                                                                 // 0x00407130
int32_t  CL_CDECL CL_PermTex_DrawQuadWhite004116e0(int32_t passthrough, int32_t x_fp4,
                                                   int32_t y_fp4, int32_t rect_idx);                      // 0x004116e0
char*    CL_CDECL CL_Str_FormatIntWithCommas(int32_t value);                                              // 0x004fc2a0
}

// 0x00417560 FUN_00417560 (CL_TutMsg_Draw00417560)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_TutMsg_Draw00417560(void) {
  uint8_t* state = CL_GLOBAL_PTR(uint8_t, g_HudMsgBannerState_00673b60, 0x00673b60);
  if (state[1] != 0U) {
    CL_GLOBAL_VAR(uint8_t, g_TutMsgDrawPass_00673bf9, 0x00673bf9) = 1U;
    CL_TutMsg_RenderOrStepAll00417900(state);
    CL_GLOBAL_VAR(uint8_t, g_TutMsgKeyReady_00673bf8, 0x00673bf8) = 1U;
  }
}

// 0x00416aa0 FUN_00416aa0 (CL_StageClearBanner_Render00416aa0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_StageClearBanner_Render00416aa0(const uint8_t* s) {
  typedef int32_t (CL_STDCALL *PFN_SetRS)(void*, uint32_t, uint32_t);
  static const int32_t kRect2f_005b2ba0[4] = { 0x0000, 0x0600, 0x1000, 0x0800 };

  int32_t h_in = 0;
  memcpy(&h_in, s + 0x04U, 4U);
  const int32_t half_h = h_in / 2;
  const int32_t top_fp4 = (0xe0 - half_h) << 4;
  const int32_t bot_fp4 = (0xe0 + half_h) << 4;
  const int32_t y_bot_line = bot_fp4 + 0x20;
  const int32_t y_bot_bg = bot_fp4 + 0x40;
  const int32_t banner_y = top_fp4 + (kRect2f_005b2ba0[1] - kRect2f_005b2ba0[3]) - 0x20;
  const int32_t y_top_line = banner_y + 0x170;
  const int32_t y_top_bg = banner_y + 0x60;

  void* dev = reinterpret_cast<void*>(CL_GLOBAL_VAR(uintptr_t, g_D3DDeviceGlobal, 0x00b4dbd0));
  void** vt = *reinterpret_cast<void***>(dev);
  reinterpret_cast<PFN_SetRS>(vt[50])(dev, 0x16U, 1U);

  CL_GsBlend_Apply(0x42ULL);
  CL_D3D_Apply2DFlags(0x14cU);

  float v[8][11] = {};
  for (int i = 0; i < 4; ++i) {
    v[i][8] = 0.0f;
    v[i][9] = 0.0f;
    v[i][10] = 1.0f;
  }
  const float bg_r = 1.21875f;    // 0x3f9c0000
  const float bg_g = 1.484375f;   // 0x3fbe0000
  const float bg_b = 1.7265625f;  // 0x3fdd0000
  const float y0 = static_cast<float>(y_top_bg - 0x100) * 0.0625f;
  v[0][0] = 0.0f; v[0][1] = y0; v[0][2] = CL_ConvertDepthIndexToZ(0x100); v[0][3] = 1.0f;
  v[0][4] = bg_r; v[0][5] = bg_g; v[0][6] = bg_b; v[0][7] = 0.0f;
  v[1][0] = 512.0f; v[1][1] = y0; v[1][2] = CL_ConvertDepthIndexToZ(0x100); v[1][3] = 1.0f;
  v[1][4] = bg_r; v[1][5] = bg_g; v[1][6] = bg_b; v[1][7] = 0.0f;

  const float y1 = static_cast<float>(y_top_bg) * 0.0625f;
  v[2][0] = 0.0f; v[2][1] = y1; v[2][2] = CL_ConvertDepthIndexToZ(0x100); v[2][3] = 1.0f;
  v[2][4] = bg_r; v[2][5] = bg_g; v[2][6] = bg_b; v[2][7] = 0.75f;
  v[3][0] = 512.0f; v[3][1] = y1; v[3][2] = CL_ConvertDepthIndexToZ(0x100); v[3][3] = 1.0f;
  v[3][4] = bg_r; v[3][5] = bg_g; v[3][6] = bg_b; v[3][7] = 0.75f;

  const float y2 = static_cast<float>(y_bot_bg) * 0.0625f;
  v[4][0] = 0.0f; v[4][1] = y2; v[4][2] = CL_ConvertDepthIndexToZ(0x100); v[4][3] = 1.0f;
  v[4][4] = bg_r; v[4][5] = bg_g; v[4][6] = bg_b; v[4][7] = 0.75f;
  v[5][0] = 512.0f; v[5][1] = y2; v[5][2] = CL_ConvertDepthIndexToZ(0x100); v[5][3] = 1.0f;
  v[5][4] = bg_r; v[5][5] = bg_g; v[5][6] = bg_b; v[5][7] = 0.75f;

  const float y3 = static_cast<float>(y_bot_bg + 0x100) * 0.0625f;
  v[6][0] = 0.0f; v[6][1] = y3; v[6][2] = CL_ConvertDepthIndexToZ(0x100); v[6][3] = 1.0f;
  v[6][4] = bg_r; v[6][5] = bg_g; v[6][6] = bg_b; v[6][7] = 0.0f;
  v[7][0] = 512.0f; v[7][1] = y3; v[7][2] = CL_ConvertDepthIndexToZ(0x100); v[7][3] = 1.0f;
  v[7][4] = bg_r; v[7][5] = bg_g; v[7][6] = bg_b; v[7][7] = 0.0f;
  CL_2D_EmitVerticesScaled(2, 3, v, 8, 1U);

  CL_GsBlend_Apply(0x48ULL);
  CL_D3D_Apply2DFlags(0x141U);

  const float ln_r = 0.5546875f; // 0x3f0e0000
  const float ln_g = 0.375f;     // 0x3ec00000
  const float ln_b = 0.34375f;   // 0x3eb00000
  for (int i = 0; i < 4; ++i) {
    v[i][4] = ln_r; v[i][5] = ln_g; v[i][6] = ln_b; v[i][7] = 1.0f;
    v[i][8] = 0.0f; v[i][9] = 0.0f; v[i][10] = 1.0f;
  }

  int32_t lx0 = 0, lx1 = 0;
  memcpy(&lx0, s + 0x0cU, 4U);
  memcpy(&lx1, s + 0x10U, 4U);
  const float top_x0 = static_cast<float>(lx0 << 4) * 0.0625f;
  const float top_x1 = static_cast<float>(lx1 << 4) * 0.0625f;
  const float top_y0 = static_cast<float>(y_top_line) * 0.0625f;
  const float top_y1 = static_cast<float>(y_top_line + 8) * 0.0625f;
  v[0][0] = top_x0; v[0][1] = top_y0; v[0][2] = CL_ConvertDepthIndexToZ(0x100); v[0][3] = 1.0f;
  v[1][0] = top_x1; v[1][1] = top_y0; v[1][2] = CL_ConvertDepthIndexToZ(0x100); v[1][3] = 1.0f;
  v[2][0] = top_x0; v[2][1] = top_y1; v[2][2] = CL_ConvertDepthIndexToZ(0x100); v[2][3] = 1.0f;
  v[3][0] = top_x1; v[3][1] = top_y1; v[3][2] = CL_ConvertDepthIndexToZ(0x100); v[3][3] = 1.0f;
  CL_2D_EmitVerticesScaled(2, 3, v, 4, 1U);

  int32_t bx0 = 0, bx1 = 0;
  memcpy(&bx0, s + 0x14U, 4U);
  memcpy(&bx1, s + 0x18U, 4U);
  const float bot_x0 = static_cast<float>(bx0 << 4) * 0.0625f;
  const float bot_x1 = static_cast<float>(bx1 << 4) * 0.0625f;
  const float bot_y0 = static_cast<float>(y_bot_line) * 0.0625f;
  const float bot_y1 = static_cast<float>(y_bot_line + 8) * 0.0625f;
  v[0][0] = bot_x0; v[0][1] = bot_y0; v[0][2] = CL_ConvertDepthIndexToZ(0x100); v[0][3] = 1.0f;
  v[1][0] = bot_x1; v[1][1] = bot_y0; v[1][2] = CL_ConvertDepthIndexToZ(0x100); v[1][3] = 1.0f;
  v[2][0] = bot_x0; v[2][1] = bot_y1; v[2][2] = CL_ConvertDepthIndexToZ(0x100); v[2][3] = 1.0f;
  v[3][0] = bot_x1; v[3][1] = bot_y1; v[3][2] = CL_ConvertDepthIndexToZ(0x100); v[3][3] = 1.0f;
  CL_2D_EmitVerticesScaled(2, 3, v, 4, 1U);

  const int32_t title_x = 0x1000 - ((kRect2f_005b2ba0[2] - kRect2f_005b2ba0[0]) / 2);
  CL_PermTex_DrawQuadWhite004116e0(y_top_line, title_x, banner_y, 0x2f);

  const int32_t y_row0 = top_fp4 + 0xc0;
  const int32_t y_row1 = top_fp4 + 0x200;
  const int32_t y_row2 = top_fp4 + 0x340;
  const int32_t y_row3 = top_fp4 + 0x480;

  const int32_t alpha_b = static_cast<int32_t>(s[0x0aU]);
  const uint64_t lbl_col =
      (static_cast<uint64_t>(static_cast<uint32_t>(((alpha_b * 5) << 4) >> 7) & 0xffffU) << 24) |
      0x787878ULL;
  const uint64_t val_col =
      (static_cast<uint64_t>(static_cast<uint32_t>(((alpha_b * 7) << 4) >> 7) & 0xffffU) << 24) |
      0x2c3047ULL;
  const uint32_t lbl_lo = static_cast<uint32_t>(lbl_col);
  const uint32_t lbl_hi = static_cast<uint32_t>(lbl_col >> 32);
  const uint32_t val_lo = static_cast<uint32_t>(val_col);
  const uint32_t val_hi = static_cast<uint32_t>(val_col >> 32);

  CL_Font_DrawStringEx(0, 0xa00, y_row0, 0U, lbl_lo, lbl_hi, "STAGE TIME", 0U);
  CL_Font_DrawStringEx(0, 0xa00, y_row1, 0U, lbl_lo, lbl_hi, "SMASH COUNT", 0U);
  CL_Font_DrawStringEx(0, 0xa00, y_row2, 0U, lbl_lo, lbl_hi, "HIT COUNT", 0U);
  CL_Font_DrawStringEx(0, 0xa00, y_row3, 0U, lbl_lo, lbl_hi, "EXP POINTS", 0U);

  uint32_t frames = menu_slot_ref<uint32_t>(0x00ad636cU);
  if (frames >= 0x20f580U) {
    frames = 0x20f57fU;
  }
  const uint32_t secs = (frames / 60U) % 60U;
  const uint32_t mins = (frames / 3600U) % 60U;
  const uint32_t hrs = frames / 216000U;
  char* time_str = CL_Str_FormatTemp("%d'%02d'%02d", hrs, mins, secs);
  CL_Font_DrawStringEx(0, 0x10e0, y_row0, 0U, val_lo, val_hi, time_str, 0U);

  char* smash_str = CL_Str_FormatIntWithCommas(menu_slot_ref<int32_t>(0x00ad6364U));
  CL_Font_DrawStringEx(0, 0x10e0, y_row1, 0U, val_lo, val_hi, smash_str, 0U);

  char* hit_str = CL_Str_FormatIntWithCommas(static_cast<int32_t>(menu_slot_ref<uint16_t>(0x00ad6370U)));
  CL_Font_DrawStringEx(0, 0x10e0, y_row2, 0U, val_lo, val_hi, hit_str, 0U);

  char* exp_str = CL_Str_FormatIntWithCommas(menu_slot_ref<int32_t>(0x00ad6368U));
  CL_Font_DrawStringEx(0, 0x10e0, y_row3, 0U, val_lo, val_hi, exp_str, 0U);

  CL_GsBlend_Apply(0x44ULL);
  dev = reinterpret_cast<void*>(CL_GLOBAL_VAR(uintptr_t, g_D3DDeviceGlobal, 0x00b4dbd0));
  vt = *reinterpret_cast<void***>(dev);
  reinterpret_cast<PFN_SetRS>(vt[50])(dev, 0x16U, 3U);
}

// 0x004168c0 FUN_004168c0 (CL_StageClearBanner_Draw004168c0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_StageClearBanner_Draw004168c0(void) {
  uint8_t* banner = CL_GLOBAL_PTR(uint8_t, g_BannerStageClear_00673ae8, 0x00673ae8);
  if (banner[0x1dU] != 0U) {
    CL_Hud_Begin2DPass0040f200();
    CL_StageClearBanner_Render00416aa0(banner);
    CL_Hud_End2DPass0040f230();
    banner[0x1dU] = 0U;
  }
}

// 0x004ecf80 FUN_004ecf80 (CL_LockReticle_DrawAt004ecf80)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_LockReticle_DrawAt004ecf80(int32_t cx, int32_t cy) {
  uint32_t col[2][4] = {
      { 0xd0U, 0x90U, 0x90U, 0x40U },
      { 0xd0U, 0x90U, 0x90U, 0x40U },
  };
  const uint32_t uv_main[2][4] = {
      { 0x3f631400U, 0x3b800000U, 0x3f800000U, 0U },
      { 0x3f6fe000U, 0x3efe0000U, 0x3f800000U, 0U },
  };
  const uint32_t uv_bar[2][2][4] = {
      {
          { 0x3f602000U, 0x3dc50000U, 0x3f800000U, 0U },
          { 0x3f611c00U, 0x3e410000U, 0x3f800000U, 0U },
      },
      {
          { 0x3f602000U, 0x3b800000U, 0x3f800000U, 0U },
          { 0x3f631400U, 0x3d0e0000U, 0x3f800000U, 0U },
      },
  };
  const int32_t pos_main[2][4] = {
      { cx - 0x200, cy - 0x200, 0xffff, 0 },
      { cx + 0x200, cy + 0x200, 0xffff, 0 },
  };

  uintptr_t& pkt_ptr = CL_GLOBAL_VAR(uintptr_t, g_RenderCmdPtr, 0x007b4180);
  const uintptr_t base = pkt_ptr + 0x10U;
  int32_t q = CL_Gs_WriteReg(0x06U, 0, 0xe9343700U, 0x2006a685U, base);
  q += CL_Gs_WriteReg(0x08U, 0, 0x00eff80aU, 0x000000fcU, base + static_cast<uintptr_t>(q) * 0x10U);
  q += CL_Gs_WriteReg(0x42U, 0, 0x44U, 0x80U, base + static_cast<uintptr_t>(q) * 0x10U);
  q += CL_Gs_WriteReg(0x47U, 0, 0x71001U, 0U, base + static_cast<uintptr_t>(q) * 0x10U);
  q += static_cast<int32_t>(CL_Fx_DrawFixedVerts004859f0(
      reinterpret_cast<const uint8_t*>(pos_main),
      reinterpret_cast<const uint8_t*>(uv_main),
      &col[0][0], 0x5eU, base + static_cast<uintptr_t>(q) * 0x10U, 2));

  const int16_t ang = CL_GLOBAL_VAR(int16_t, g_LensFlareAngle_00a68b4c, 0x00a68b4c);
  if (ang > 0xb40) {
    const int32_t fade = (((0xb40 - static_cast<int32_t>(ang)) << 6) / 0xb40) + 0x40;
    col[0][3] = static_cast<uint32_t>(fade);
    col[1][3] = static_cast<uint32_t>(fade);
  }

  const int32_t a = static_cast<int32_t>(ang);
  const int32_t neg_a = -a;
  const int32_t rem_pos = (0xc00 - a > 0) ? 0 : (0xc00 - a);
  const int32_t rem_neg = (a - 0xc00 < 0) ? 0 : (a - 0xc00);

  int32_t bars[4][2][4] = {
      { { -0x40, neg_a, 0, 0 }, {  0x40, rem_pos, 0, 0 } },
      { {     a, -0x40, 0, 0 }, { rem_neg,  0x40, 0, 0 } },
      { { -0x40,     a, 0, 0 }, {  0x40, rem_neg, 0, 0 } },
      { { neg_a, -0x40, 0, 0 }, { rem_pos,  0x40, 0, 0 } },
  };
  for (int32_t i = 0; i < 4; ++i) {
    bars[i][0][0] += cx;
    bars[i][0][1] += cy;
    bars[i][0][2] = 0xffff;
    bars[i][0][3] = 0;
    bars[i][1][0] += cx;
    bars[i][1][1] += cy;
    bars[i][1][2] = 0xffff;
    bars[i][1][3] = 0;
    q += static_cast<int32_t>(CL_Fx_DrawFixedVerts004859f0(
        reinterpret_cast<const uint8_t*>(bars[i]),
        reinterpret_cast<const uint8_t*>(uv_bar[i & 1]),
        &col[0][0], 0x5eU, base + static_cast<uintptr_t>(q) * 0x10U, 2));
  }

  q += static_cast<int32_t>(CL_D3D_PrepareAdditiveRenderState());
  if (q != 0) {
    CL_NoOpLog();
  }
  pkt_ptr = pkt_ptr + static_cast<uintptr_t>(q + 2) * 0x10U;
}

// 0x004ecf30 FUN_004ecf30 (CL_LockReticle_Draw004ecf30)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_LockReticle_Draw004ecf30(void) {
  uint32_t* flag = reinterpret_cast<uint32_t*>(
      CL_GLOBAL_PTR(uint8_t, g_EffectMgrWorkExt_00a68bb0, 0x00a68bb0) + 0x500U);
  if (*flag != 0U) {
    *flag = 0U;
    if ((CL_GLOBAL_VAR(uint32_t, g_PadButtonsPrev, 0x00ad6418) & 0x00100000U) == 0U) {
      const uint8_t* w = CL_GLOBAL_PTR(uint8_t, g_EffectMgrWork, 0x00a68b50);
      int32_t x0 = 0, y0 = 0, x1 = 0, y1 = 0;
      memcpy(&x0, w + 0x4cU, 4U);
      memcpy(&y0, w + 0x50U, 4U);
      memcpy(&x1, w + 0x54U, 4U);
      memcpy(&y1, w + 0x58U, 4U);
      CL_LockReticle_DrawAt004ecf80((x0 + x1) >> 1, (y0 + y1) >> 1);
    }
  }
}

// 0x00425660 FUN_00425660 (CL_EnemyHpBar_DrawAll00425660)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_EnemyHpBar_DrawAll00425660(void) {
  typedef int32_t (CL_STDCALL *PFN_SetRS)(void*, uint32_t, uint32_t);
  static const uint8_t kHpBarRgb_005bb338[4][3] = {
      { 0xc8U, 0xd2U, 0x00U },
      { 0x00U, 0xbeU, 0x00U },
      { 0x28U, 0x3cU, 0xbeU },
      { 0x82U, 0x82U, 0x82U },
  };
  constexpr float kZScale = 0.0010000000474974513f;    // 0x3a83126f (0x0059159c)
  constexpr float kInv255 = 0.003921568859368563f;     // 0x3b808081 (0x005914a8)
  constexpr float kTopGray = 0.9411764740943909f;      // 0x3f70f0f1
  constexpr float kBotGray = 0.1882352977991104f;      // 0x3e40c0c1
  constexpr float kDarkGray = 0.125490203499794f;      // 0x3e008081

  int32_t& count = CL_GLOBAL_VAR(int32_t, g_Unk00677350, 0x00677350);
  if (count <= 0) {
    return;
  }

  CL_NoOpLog();
  void* dev = reinterpret_cast<void*>(CL_GLOBAL_VAR(uintptr_t, g_D3DDeviceGlobal, 0x00b4dbd0));
  void** vt = *reinterpret_cast<void***>(dev);
  reinterpret_cast<PFN_SetRS>(vt[50])(dev, 0x16U, 1U);
  dev = reinterpret_cast<void*>(CL_GLOBAL_VAR(uintptr_t, g_D3DDeviceGlobal, 0x00b4dbd0));
  vt = *reinterpret_cast<void***>(dev);
  reinterpret_cast<PFN_SetRS>(vt[50])(dev, 0x1cU, 0U);

  CL_2DTex_Bind(0U);
  CL_D3D_Apply2DFlags(0x10cU);
  CL_2D_BeginBatch(1U, 3U);

  const uint32_t* arr = CL_GLOBAL_PTR(uint32_t, g_Unk00676090, 0x00676090);
  const uint16_t* col_idx_arr = CL_GLOBAL_PTR(uint16_t, g_Unk0067602c, 0x0067602c);
  const uint16_t* fill_w_arr = CL_GLOBAL_PTR(uint16_t, g_Unk00675fc8, 0x00675fc8);

  for (int32_t i = 0; i < count; ++i) {
    const int32_t* e = reinterpret_cast<const int32_t*>(arr + i * 24);
    const int16_t cidx = static_cast<int16_t>(col_idx_arr[i]);
    const int16_t fw = static_cast<int16_t>(fill_w_arr[i]);
    const uint8_t* rgb = kHpBarRgb_005bb338[cidx];

    float v[4][11];
    // Quad 1: outer frame
    const float ox0 = static_cast<float>(e[0]);
    const float oy0 = static_cast<float>(e[1]);
    const float oz0 = static_cast<float>(e[2]) * kZScale;
    const float ox1 = static_cast<float>(e[4]);
    const float oy1 = static_cast<float>(e[5]);
    const float oz1 = static_cast<float>(e[6]) * kZScale;
    v[0][0] = ox0; v[0][1] = oy0; v[0][2] = oz0; v[0][3] = 1.0f;
    v[0][4] = kTopGray; v[0][5] = kTopGray; v[0][6] = kTopGray; v[0][7] = 1.0f;
    v[0][8] = 0.0f; v[0][9] = 0.0f; v[0][10] = 1.0f;
    v[1][0] = ox1; v[1][1] = oy0; v[1][2] = oz0; v[1][3] = 1.0f;
    v[1][4] = kTopGray; v[1][5] = kTopGray; v[1][6] = kTopGray; v[1][7] = 1.0f;
    v[1][8] = 0.0f; v[1][9] = 0.0f; v[1][10] = 1.0f;
    v[2][0] = ox0; v[2][1] = oy1; v[2][2] = oz1; v[2][3] = 1.0f;
    v[2][4] = kBotGray; v[2][5] = kBotGray; v[2][6] = kBotGray; v[2][7] = 1.0f;
    v[2][8] = 0.0f; v[2][9] = 0.0f; v[2][10] = 1.0f;
    v[3][0] = ox1; v[3][1] = oy1; v[3][2] = oz1; v[3][3] = 1.0f;
    v[3][4] = kBotGray; v[3][5] = kBotGray; v[3][6] = kBotGray; v[3][7] = 1.0f;
    v[3][8] = 0.0f; v[3][9] = 0.0f; v[3][10] = 1.0f;
    CL_2D_EmitVerticesScaled(2, 3, v, 4, 1U);

    // Quad 2: inner background
    const float ix0 = static_cast<float>(e[8]);
    const float iy0 = static_cast<float>(e[9]);
    const float iz0 = static_cast<float>(e[10]) * kZScale;
    const float ix1 = static_cast<float>(e[12]);
    const float iy1 = static_cast<float>(e[13]);
    const float iz1 = static_cast<float>(e[14]) * kZScale;
    v[0][0] = ix0; v[0][1] = iy0; v[0][2] = iz0; v[0][3] = 1.0f;
    v[0][4] = 0.75f; v[0][5] = 0.0f; v[0][6] = 0.0f; v[0][7] = 1.0f;
    v[0][8] = 0.0f; v[0][9] = 0.0f; v[0][10] = 1.0f;
    v[1][0] = ix1; v[1][1] = iy0; v[1][2] = iz0; v[1][3] = 1.0f;
    v[1][4] = 0.75f; v[1][5] = 0.0f; v[1][6] = 0.0f; v[1][7] = 1.0f;
    v[1][8] = 0.0f; v[1][9] = 0.0f; v[1][10] = 1.0f;
    v[2][0] = ix0; v[2][1] = iy1; v[2][2] = iz1; v[2][3] = 1.0f;
    v[2][4] = kDarkGray; v[2][5] = kDarkGray; v[2][6] = kDarkGray; v[2][7] = 1.0f;
    v[2][8] = 0.0f; v[2][9] = 0.0f; v[2][10] = 1.0f;
    v[3][0] = ix1; v[3][1] = iy1; v[3][2] = iz1; v[3][3] = 1.0f;
    v[3][4] = kDarkGray; v[3][5] = kDarkGray; v[3][6] = kDarkGray; v[3][7] = 1.0f;
    v[3][8] = 0.0f; v[3][9] = 0.0f; v[3][10] = 1.0f;
    CL_2D_EmitVerticesScaled(2, 3, v, 4, 1U);

    // Quad 3: HP fill bar
    const float cr = static_cast<float>(rgb[0]) * kInv255;
    const float cg = static_cast<float>(rgb[1]) * kInv255;
    const float cb = static_cast<float>(rgb[2]) * kInv255;
    const float fx1 = static_cast<float>(e[8] + static_cast<int32_t>(fw));
    v[0][0] = ix0; v[0][1] = iy0; v[0][2] = iz0; v[0][3] = 1.0f;
    v[0][4] = cr; v[0][5] = cg; v[0][6] = cb; v[0][7] = 1.0f;
    v[0][8] = 0.0f; v[0][9] = 0.0f; v[0][10] = 1.0f;
    v[1][0] = fx1; v[1][1] = iy0; v[1][2] = iz0; v[1][3] = 1.0f;
    v[1][4] = cr; v[1][5] = cg; v[1][6] = cb; v[1][7] = 1.0f;
    v[1][8] = 1.0f; v[1][9] = 0.0f; v[1][10] = 1.0f;
    v[2][0] = ix0; v[2][1] = iy1; v[2][2] = iz1; v[2][3] = 1.0f;
    v[2][4] = cr; v[2][5] = cg; v[2][6] = cb; v[2][7] = 1.0f;
    v[2][8] = 0.0f; v[2][9] = 1.0f; v[2][10] = 1.0f;
    v[3][0] = fx1; v[3][1] = iy1; v[3][2] = iz1; v[3][3] = 1.0f;
    v[3][4] = cr; v[3][5] = cg; v[3][6] = cb; v[3][7] = 1.0f;
    v[3][8] = 1.0f; v[3][9] = 1.0f; v[3][10] = 1.0f;
    CL_2D_EmitVerticesScaled(2, 3, v, 4, 1U);
  }

  CL_2D_FlushBatch();
  CL_D3D_RestoreDefaultStatesAfterUI();
  count = 0;
}

// 0x00425e00 FUN_00425e00 (CL_EnemyMarker_DrawAll00425e00)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_EnemyMarker_DrawAll00425e00(void) {
  typedef int32_t (CL_STDCALL *PFN_SetRS)(void*, uint32_t, uint32_t);
  static const uint32_t kMarkerU_005bb85c[4] = {
      0x3f704004U, 0x3f7fc004U, 0x3f704004U, 0x3f7fc004U,
  };
  static const uint32_t kMarkerV_005bb860[4] = {
      0x3e820200U, 0x3e820200U, 0x3efe0100U, 0x3efe0100U,
  };
  constexpr float kZScale = 0.0010000000474974513f; // 0x3a83126f (0x0059159c)

  int32_t& count = CL_GLOBAL_VAR(int32_t, g_Unk00677354, 0x00677354);
  if (count <= 0) {
    return;
  }

  const uintptr_t pkt = CL_GLOBAL_VAR(uintptr_t, g_RenderCmdPtr, 0x007b4180);
  int32_t q = CL_Gs_WriteReg(0x42U, 0, 0x44U, 0U, pkt);
  q += CL_Gs_WriteReg(0x47U, 0, 0x7000dU, 0U, pkt + static_cast<uintptr_t>(q) * 0x10U);
  q += CL_Gs_WriteReg(0x06U, 0, 0x29443a00U, 0x2006b906U, pkt + static_cast<uintptr_t>(q) * 0x10U);
  q += CL_Gs_WriteReg(0x08U, 0, 0x40fffc0aU, 0x000001fcU, pkt + static_cast<uintptr_t>(q) * 0x10U);

  CL_NoOpLog();
  void* dev = reinterpret_cast<void*>(CL_GLOBAL_VAR(uintptr_t, g_D3DDeviceGlobal, 0x00b4dbd0));
  void** vt = *reinterpret_cast<void***>(dev);
  reinterpret_cast<PFN_SetRS>(vt[50])(dev, 0x16U, 1U);
  dev = reinterpret_cast<void*>(CL_GLOBAL_VAR(uintptr_t, g_D3DDeviceGlobal, 0x00b4dbd0));
  vt = *reinterpret_cast<void***>(dev);
  reinterpret_cast<PFN_SetRS>(vt[50])(dev, 0x1cU, 0U);

  const uint32_t* arr = CL_GLOBAL_PTR(uint32_t, g_Unk00675d48, 0x00675d48);
  for (int32_t i = 0; i < count; ++i) {
    const int32_t* e = reinterpret_cast<const int32_t*>(arr + i * 16);
    const float x0 = static_cast<float>(e[0]);
    const float y0 = static_cast<float>(e[1]);
    const float z = static_cast<float>(e[2]) * kZScale;
    const float x1 = static_cast<float>(e[4]);
    const float y1 = static_cast<float>(e[5]);

    float v[4][11];
    v[0][0] = x0; v[0][1] = y0; v[0][2] = z; v[0][3] = 1.0f;
    v[1][0] = x1; v[1][1] = y0; v[1][2] = z; v[1][3] = 1.0f;
    v[2][0] = x0; v[2][1] = y1; v[2][2] = z; v[2][3] = 1.0f;
    v[3][0] = x1; v[3][1] = y1; v[3][2] = z; v[3][3] = 1.0f;
    for (int k = 0; k < 4; ++k) {
      v[k][4] = 1.0f;
      v[k][5] = 1.0f;
      v[k][6] = 1.0f;
      v[k][7] = 1.0f;
      memcpy(&v[k][8], &kMarkerU_005bb85c[k], 4U);
      memcpy(&v[k][9], &kMarkerV_005bb860[k], 4U);
      v[k][10] = 1.0f;
    }
    CL_2D_EmitVerticesScaled(2, 3, v, 4, 1U);
  }

  CL_D3D_RestoreDefaultStatesAfterUI();
  (void)CL_D3D_PrepareAdditiveRenderState();
  count = 0;
}

// 0x0042ed90 FUN_0042ed90 (CL_Combat_DrawFadeAndLetterbox0042ed90)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Combat_DrawFadeAndLetterbox0042ed90(void) {
  typedef int32_t (CL_STDCALL *PFN_SetRS)(void*, uint32_t, uint32_t);
  if (menu_slot_ref<uint8_t>(0x00ad63c6U) == 0U) {
    return;
  }

  const uint32_t fade_col = menu_slot_ref<uint32_t>(0x00ad61a8U);
  if ((fade_col & 0xff000000U) != 0U) {
    CL_NoOpLog();
    void* dev = reinterpret_cast<void*>(CL_GLOBAL_VAR(uintptr_t, g_D3DDeviceGlobal, 0x00b4dbd0));
    void** vt = *reinterpret_cast<void***>(dev);
    reinterpret_cast<PFN_SetRS>(vt[50])(dev, 0x16U, 1U);
    dev = reinterpret_cast<void*>(CL_GLOBAL_VAR(uintptr_t, g_D3DDeviceGlobal, 0x00b4dbd0));
    vt = *reinterpret_cast<void***>(dev);
    reinterpret_cast<PFN_SetRS>(vt[50])(dev, 0x1cU, 0U);

    CL_2DTex_Bind(0U);
    CL_GsBlend_Apply(0x44ULL);
    CL_GsTest_Apply(0x31001ULL);
    CL_D3D_Apply2DFlags(0x146U);

    const float cr = static_cast<float>(fade_col & 0xffU) * 0.0078125f;
    const float cg = static_cast<float>((fade_col >> 8) & 0xffU) * 0.0078125f;
    const float cb = static_cast<float>((fade_col >> 16) & 0xffU) * 0.0078125f;
    const float ca = static_cast<float>(fade_col >> 24) * 0.0078125f;
    float v[2][9];
    v[0][0] = 0.0f; v[0][1] = 0.0f; v[0][2] = CL_ConvertDepthIndexToZ(0xfffe);
    v[0][3] = cr; v[0][4] = cg; v[0][5] = cb; v[0][6] = ca; v[0][7] = 0.0f; v[0][8] = 0.0f;
    v[1][0] = 512.0f; v[1][1] = 448.0f; v[1][2] = CL_ConvertDepthIndexToZ(0xfffe);
    v[1][3] = cr; v[1][4] = cg; v[1][5] = cb; v[1][6] = ca; v[1][7] = 0.0f; v[1][8] = 0.0f;
    CL_2D_EmitVerticesScaled(4, 4, v, 2, 1U);

    CL_GsBlend_Apply(0x44ULL);
    CL_GsTest_Apply(0x50000ULL);
    CL_D3D_RestoreDefaultStatesAfterUI();
  }

  if (menu_slot_ref<uint8_t>(0x00ad63c7U) != 0U) {
    CL_NoOpLog();
    void* dev = reinterpret_cast<void*>(CL_GLOBAL_VAR(uintptr_t, g_D3DDeviceGlobal, 0x00b4dbd0));
    void** vt = *reinterpret_cast<void***>(dev);
    reinterpret_cast<PFN_SetRS>(vt[50])(dev, 0x16U, 1U);
    dev = reinterpret_cast<void*>(CL_GLOBAL_VAR(uintptr_t, g_D3DDeviceGlobal, 0x00b4dbd0));
    vt = *reinterpret_cast<void***>(dev);
    reinterpret_cast<PFN_SetRS>(vt[50])(dev, 0x1cU, 0U);

    CL_2DTex_Bind(0U);
    CL_D3D_Apply2DFlags(0x104U);
    constexpr float kBarC = 0.0078125f;   // 0x3c000000
    constexpr float kBarA = 1.9921875f;   // 0x3fff0000

    float v[2][9];
    v[0][0] = 0.0f; v[0][1] = 0.0f; v[0][2] = CL_ConvertDepthIndexToZ(0xffff);
    v[0][3] = kBarC; v[0][4] = kBarC; v[0][5] = kBarC; v[0][6] = kBarA; v[0][7] = 0.0f; v[0][8] = 0.0f;
    v[1][0] = 513.0f; v[1][1] = 64.0f; v[1][2] = CL_ConvertDepthIndexToZ(0xffff);
    v[1][3] = kBarC; v[1][4] = kBarC; v[1][5] = kBarC; v[1][6] = kBarA; v[1][7] = 0.0f; v[1][8] = 0.0f;
    CL_2D_EmitVerticesScaled(4, 4, v, 2, 1U);

    CL_D3D_Apply2DFlags(0x104U);
    v[0][0] = 0.0f; v[0][1] = 448.0f; v[0][2] = CL_ConvertDepthIndexToZ(0xffff);
    v[0][3] = kBarC; v[0][4] = kBarC; v[0][5] = kBarC; v[0][6] = kBarA; v[0][7] = 0.0f; v[0][8] = 0.0f;
    v[1][0] = 513.0f; v[1][1] = 385.0f; v[1][2] = CL_ConvertDepthIndexToZ(0xffff);
    v[1][3] = kBarC; v[1][4] = kBarC; v[1][5] = kBarC; v[1][6] = kBarA; v[1][7] = 0.0f; v[1][8] = 0.0f;
    CL_2D_EmitVerticesScaled(4, 4, v, 2, 1U);

    menu_slot_ref<uint8_t>(0x00ad63c7U) = 0U;
    CL_D3D_RestoreDefaultStatesAfterUI();
  }
}

// 0x00488590 FUN_00488590 (CL_Gs_EmitScreenColorOverlay00488590)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_Gs_EmitScreenColorOverlay00488590(
    uint32_t gray, uint32_t alpha_fix, int32_t count, uintptr_t out_pkt) {
  int32_t q = CL_Gs_WriteReg(0x47U, 0, 0x31001U, 0U, out_pkt);
  q += CL_Gs_WriteReg(0x40U, 0, 0x01ff0000U, 0x01bf0000U, out_pkt + static_cast<uintptr_t>(q) * 0x10U);
  q += CL_Gs_WriteReg(0x42U, 0, 0x21U, alpha_fix, out_pkt + static_cast<uintptr_t>(q) * 0x10U);

  const uint32_t uvs[8] = {
      0U, 0U, 0x3f800000U, 0U,
      0x3f800000U, 0x3f800000U, 0x3f800000U, 0U,
  };
  const uint32_t pos[8] = {
      0x6ff8U, 0x71f8U, 0U, 0U,
      0xaff8U, 0xb1f8U, 0U, 0U,
  };
  const uint32_t cols[8] = {
      gray, gray, gray, 0x80U,
      gray, gray, gray, 0x80U,
  };
  for (int32_t i = 0; i < count; ++i) {
    q += static_cast<int32_t>(CL_Fx_DrawFixedVerts004859f0(
        reinterpret_cast<const uint8_t*>(pos),
        reinterpret_cast<const uint8_t*>(uvs),
        cols, 0x46U, out_pkt + static_cast<uintptr_t>(q) * 0x10U, 2));
  }
  q += static_cast<int32_t>(CL_D3D_PrepareAdditiveRenderState());
  return q;
}

// 0x004404e0 FUN_004404e0 (CL_ScreenFlash_Draw004404e0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_ScreenFlash_Draw004404e0(float intensity) {
  uintptr_t& pkt_ptr = CL_GLOBAL_VAR(uintptr_t, g_RenderCmdPtr, 0x007b4180);
  const uintptr_t base = pkt_ptr;
  int32_t q = CL_Gs_WriteReg(0x42U, 0, 0x48U, 0x80U, base + 0x10U);
  q += CL_Gs_WriteReg(0x47U, 0, 0x31001U, 0U, base + static_cast<uintptr_t>(q + 1) * 0x10U);

  const int32_t rgba[4] = { 0x80, 0x80, 0x80, static_cast<int32_t>(intensity * 128.0f) };
  q += static_cast<int32_t>(CL_Debug_DrawScreenLineZ00489c70(
      static_cast<uint32_t>(base + static_cast<uintptr_t>(q + 1) * 0x10U),
      0.0f, 0.0f, 512.0f, 448.0f, 0xffff, rgba));
  q += CL_Gs_WriteReg(0x4cU, 0, CL_GLOBAL_VAR(uint32_t, g_Unk00ad9f18, 0x00ad9f18), 0U,
                      base + static_cast<uintptr_t>(q + 1) * 0x10U);
  q += CL_Gs_EmitScreenColorOverlay00488590(
      0U, static_cast<uint32_t>(static_cast<int32_t>(intensity * 127.0f + 128.0f)), 2,
      base + static_cast<uintptr_t>(q + 1) * 0x10U);
  q += CL_Gs_WriteReg(0x4cU, 0, CL_GLOBAL_VAR(uint32_t, g_Unk00ad9f18, 0x00ad9f18), 0U,
                      base + static_cast<uintptr_t>(q + 1) * 0x10U);
  CL_NoOpLog();
  pkt_ptr = pkt_ptr + static_cast<uintptr_t>(q + 2) * 0x10U;
}

// 0x004404c0 FUN_004404c0 (CL_ScreenFlash_Flush004404c0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_ScreenFlash_Flush004404c0(void) {
  uint8_t& flag = CL_GLOBAL_VAR(uint8_t, g_ScreenFlashPending_0067fc74, 0x0067fc74);
  if (flag == 1U) {
    CL_ScreenFlash_Draw004404e0(CL_GLOBAL_VAR(float, g_ScreenFlashIntensity_0067fb68, 0x0067fb68));
    flag = 0U;
  }
}

// ============================================================================
// Batch 134b: Group B1 screen-FX callees
// ============================================================================

extern "C" {
void     CL_CDECL CL_Vec3_Sub(float* out, const float* a, const float* b);                        // 0x00543e20
uint32_t CL_CDECL CL_Fx_SubmitGridRect0048c170(const uint8_t* desc, uint32_t p2, int32_t p3);     // 0x0048c170
void     CL_CDECL CL_2DPrim_BeginSpritePreset(uint32_t preset);                                   // 0x004e0b40
void     CL_CDECL CL_2DPrim_FlushSprites(void);                                                   // 0x004e0b70
uint32_t CL_CDECL CL_2DPrim_PushFixedSprites(const int32_t* pos_arr, const float* uv_arr,
                                             const int32_t* rgba_arr, uint32_t flags,
                                             uintptr_t pkt, int32_t vert_count);                  // 0x004e0ba0
}

// 0x00489620 FUN_00489620 (CL_Fx_TickVibrationEntries00489620)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Fx_TickVibrationEntries00489620(int32_t mode) {
  const int32_t* entries = CL_GLOBAL_PTR(int32_t, g_FxVibEntries_0069d290, 0x0069d290);
  if (mode == 0) {
    for (int32_t i = 0; i < static_cast<int32_t>(CL_GLOBAL_VAR(uint32_t, g_Unk0079e0a0, 0x0079e0a0)); ++i) {
      const int32_t* e = entries + i * 3;
      if (e[2] < CL_GLOBAL_VAR(int32_t, g_Unk00693cf0, 0x00693cf0)) {
        CL_Pad_SetVibration(e[0], e[1], -1, 3, 0);
      }
    }
  } else if (mode == 1) {
    for (int32_t i = 0; i < static_cast<int32_t>(CL_GLOBAL_VAR(uint32_t, g_Unk0079e0a0, 0x0079e0a0)); ++i) {
      const int32_t* e = entries + i * 3;
      if (e[2] >= CL_GLOBAL_VAR(int32_t, g_Unk00693cf0, 0x00693cf0)) {
        CL_Pad_SetVibration(e[0], e[1], -1, 3, 0);
      }
    }
  }
}

// 0x004896b0 FUN_004896b0 (CL_Fx_FlushScreenFade004896b0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Fx_FlushScreenFade004896b0(void) {
  const int32_t mode = static_cast<int32_t>(CL_GLOBAL_VAR(uint32_t, g_Unk0069d89c, 0x0069d89c));
  if (mode < 0) {
    return;
  }
  uintptr_t& pkt_ptr = CL_GLOBAL_VAR(uintptr_t, g_RenderCmdPtr, 0x007b4180);
  const uintptr_t pkt = pkt_ptr + 0x10U;
  const int32_t q = CL_Gs_EmitFadeOverlay004883e0(
      CL_GLOBAL_PTR(uint32_t, g_FxFadeRgba_0069d260, 0x0069d260), mode, pkt);
  CL_NoOpLog();
  pkt_ptr = pkt_ptr + static_cast<uintptr_t>(q + 2) * 0x10U;
  if (CL_GLOBAL_VAR(uint32_t, g_Unk0069d250, 0x0069d250) != 0U) {
    CL_GLOBAL_VAR(uint32_t, g_Unk0069d89c, 0x0069d89c) = 0xffffffffU;
    CL_GLOBAL_VAR(uint32_t, g_Unk0069d250, 0x0069d250) = 0U;
  }
}

// 0x00489720 FUN_00489720 (CL_Fx_FlushColorOverlay00489720)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Fx_FlushColorOverlay00489720(void) {
  if (CL_GLOBAL_VAR(uint16_t, g_Unk0069d258, 0x0069d258) == 0x80U) {
    return;
  }
  const uint32_t buf_idx = CL_GLOBAL_VAR(uint32_t, g_GpuActiveBufIdx, 0x00ad9d30);
  uint8_t* pkt = CL_GLOBAL_PTR(uint8_t, g_FxColorOverlayPkt_0069ce48, 0x0069ce48) +
                 (static_cast<size_t>(buf_idx) << 9) + 0x10U;
  const int32_t q = CL_Gs_EmitScreenColorOverlay00488590(
      static_cast<uint32_t>(CL_GLOBAL_VAR(uint16_t, g_Unk0069d256, 0x0069d256)),
      static_cast<uint32_t>(CL_GLOBAL_VAR(uint16_t, g_Unk0069d258, 0x0069d258)),
      static_cast<int32_t>(CL_GLOBAL_VAR(uint16_t, g_Unk0069d254, 0x0069d254)),
      reinterpret_cast<uintptr_t>(pkt));
  if (q > 0 && q < 0x1c) {
    CL_NoOpLog();
  }
  if (CL_GLOBAL_VAR(uint16_t, g_Unk0079e0a8, 0x0079e0a8) != 0U) {
    CL_GLOBAL_VAR(uint16_t, g_Unk0069d258, 0x0069d258) = 0x80U;
    CL_GLOBAL_VAR(uint16_t, g_Unk0079e0a8, 0x0079e0a8) = 0U;
  }
}

// 0x004836a0 FUN_004836a0 (CL_DepthFog_EmitEnd004836a0)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_DepthFog_EmitEnd004836a0(uintptr_t out_pkt) {
  int32_t q = CL_Gs_WriteReg(0x4cU, 0, CL_GLOBAL_VAR(uint32_t, g_Unk00ad9f18, 0x00ad9f18), 0U, out_pkt);
  q += static_cast<int32_t>(CL_D3D_PrepareAdditiveRenderState());
  return q;
}

// 0x004836e0 FUN_004836e0 (CL_DepthFog_EmitLayers004836e0)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_DepthFog_EmitLayers004836e0(uintptr_t out_pkt) {
  constexpr float kInv512 = 0.001953125f;          // 0x3b000000 (0x00591420)
  constexpr float kInv448 = 0.0022321429569274187f; // 0x3b124925 (0x0059141c)

  int32_t q = CL_Gs_WriteReg(
      0x4cU, 0, CL_GLOBAL_VAR(uint32_t, g_Unk00ad9f18, 0x00ad9f18), 0x00ffffffU, out_pkt);
  q += CL_Gs_WriteReg(0x06U, 0, 0xa8012300U, 0x6U, out_pkt + static_cast<uintptr_t>(q) * 0x10U);
  q += CL_Gs_WriteReg(0x42U, 0, 0x44U, 0x40U, out_pkt + static_cast<uintptr_t>(q) * 0x10U);
  q += CL_Gs_WriteReg(0x47U, 0, 0x00071001U, 0U, out_pkt + static_cast<uintptr_t>(q) * 0x10U);
  q += CL_Gs_WriteReg(0x4aU, 0, 0U, 0U, out_pkt + static_cast<uintptr_t>(q) * 0x10U);

  const float u1 = static_cast<float>(CL_GLOBAL_VAR(int32_t, g_DepthFogW_005d309c, 0x005d309c)) * kInv512;
  const float v1 = static_cast<float>(CL_GLOBAL_VAR(int32_t, g_DepthFogH_005d30a0, 0x005d30a0)) * kInv448;
  const float uv[8] = {
      0.0f, 0.0f, 1.0f, 0.0f,
      u1,   v1,   1.0f, 0.0f,
  };
  uint32_t pos[8] = {
      0x6ff8U, 0x71f8U, 0xffffU, 0U,
      0x8ff8U, 0x91f8U, 0xffffU, 0U,
  };
  uint32_t col[8] = {
      0x80U, 0U, 0U, 0U,
      0x80U, 0U, 0U, 0U,
  };

  q += CL_Gs_WriteReg(0x40U, 0, 0x003f0000U, 0x01bf0000U, out_pkt + static_cast<uintptr_t>(q) * 0x10U);

  const int32_t* tbl = CL_GLOBAL_PTR(int32_t, g_Unk00693be0, 0x00693be0);
  for (int32_t i = 0; i < CL_GLOBAL_VAR(int32_t, g_Unk00683bd4, 0x00683bd4); ++i) {
    const int32_t alpha = tbl[i * 2 + 1];
    if (alpha > 0) {
      const uint32_t z = static_cast<uint32_t>(tbl[i * 2]);
      pos[2] = z;
      pos[6] = z;
      col[0] = 0x80U; col[1] = 0x80U; col[2] = 0x80U; col[3] = static_cast<uint32_t>(alpha);
      col[4] = 0x80U; col[5] = 0x80U; col[6] = 0x80U; col[7] = static_cast<uint32_t>(alpha);
      q += static_cast<int32_t>(CL_Fx_DrawFixedVerts004859f0(
          reinterpret_cast<const uint8_t*>(pos),
          reinterpret_cast<const uint8_t*>(uv),
          col, 0x56U, out_pkt + static_cast<uintptr_t>(q) * 0x10U, 2));
    }
  }
  return q;
}

// 0x00483120 FUN_00483120 (CL_DepthFog_EmitBlurLo00483120)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_DepthFog_EmitBlurLo00483120(uintptr_t out_pkt) {
  int32_t q = CL_Gs_WriteReg(0x4cU, 0, 0x00040118U, 0U, out_pkt);
  const uint32_t tex0_lo =
      ((CL_GLOBAL_VAR(uint32_t, g_Unk00ad9f18, 0x00ad9f18) & 0x1ffU) << 5) | 0xa8020000U;
  q += CL_Gs_WriteReg(0x06U, 0, tex0_lo, 2U, out_pkt + static_cast<uintptr_t>(q) * 0x10U);
  q += CL_Gs_WriteReg(0x47U, 0, 0x00031001U, 0U, out_pkt + static_cast<uintptr_t>(q) * 0x10U);
  q += CL_Gs_WriteReg(0x14U, 0, 0x60U, 0U, out_pkt + static_cast<uintptr_t>(q) * 0x10U);
  q += CL_Gs_WriteReg(0x08U, 0, 0x007fc00aU, 0x6fcU, out_pkt + static_cast<uintptr_t>(q) * 0x10U);
  q += CL_Gs_WriteReg(0x40U, 0, 0x01ff0000U, 0x01bf0000U, out_pkt + static_cast<uintptr_t>(q) * 0x10U);

  const int32_t x1 = 0x7000 - static_cast<int32_t>(
      (static_cast<float>(CL_GLOBAL_VAR(int32_t, g_DepthFogW_005d309c, 0x005d309c)) - 0.5f) * -16.0f);
  const int32_t y1 = 0x7200 - static_cast<int32_t>(
      (static_cast<float>(CL_GLOBAL_VAR(int32_t, g_DepthFogH_005d30a0, 0x005d30a0)) - 0.5f) * -16.0f);
  const uint32_t pos[8] = {
      0x6ff8U, 0x71f8U, 0xffffU, 1U,
      static_cast<uint32_t>(x1), static_cast<uint32_t>(y1), 0xffffU, 1U,
  };

  const float sc = CL_GLOBAL_VAR(float, g_DepthFogCurScale_00683bd0, 0x00683bd0);
  float uv[8] = {
      -sc,       -sc,       1.0f, 0.0f,
      sc + 1.0f, sc + 1.0f, 1.0f, 0.0f,
  };
  uint32_t col[8] = {
      0x40U, 0x40U, 0x40U, 0x80U,
      0x40U, 0x40U, 0x40U, 0x80U,
  };
  q += static_cast<int32_t>(CL_Fx_DrawFixedVerts004859f0(
      reinterpret_cast<const uint8_t*>(pos),
      reinterpret_cast<const uint8_t*>(uv),
      col, 0x1eU, out_pkt + static_cast<uintptr_t>(q) * 0x10U, 2));

  q += CL_Gs_WriteReg(0x42U, 0, 0x48U, 0x40U, out_pkt + static_cast<uintptr_t>(q) * 0x10U);
  const float sc2 = CL_GLOBAL_VAR(float, g_DepthFogCurScale_00683bd0, 0x00683bd0);
  uv[0] = sc2;
  uv[1] = sc2;
  uv[4] = 1.0f - sc2;
  uv[5] = 1.0f - sc2;
  col[0] = 0x80U; col[1] = 0x80U; col[2] = 0x80U; col[3] = 0x40U;
  col[4] = 0x80U; col[5] = 0x80U; col[6] = 0x80U; col[7] = 0x40U;
  q += static_cast<int32_t>(CL_Fx_DrawFixedVerts004859f0(
      reinterpret_cast<const uint8_t*>(pos),
      reinterpret_cast<const uint8_t*>(uv),
      col, 0x56U, out_pkt + static_cast<uintptr_t>(q) * 0x10U, 2));
  return q;
}

// 0x00483390 FUN_00483390 (CL_DepthFog_EmitBlurHi00483390)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_DepthFog_EmitBlurHi00483390(uintptr_t out_pkt) {
  int32_t q = CL_Gs_WriteReg(0x4cU, 0, 0x00040118U, 0U, out_pkt);
  const uint32_t tex0_lo =
      ((CL_GLOBAL_VAR(uint32_t, g_Unk00ad9f18, 0x00ad9f18) & 0x1ffU) << 5) | 0xa8020000U;
  q += CL_Gs_WriteReg(0x06U, 0, tex0_lo, 2U, out_pkt + static_cast<uintptr_t>(q) * 0x10U);
  q += CL_Gs_WriteReg(0x47U, 0, 0x00031001U, 0U, out_pkt + static_cast<uintptr_t>(q) * 0x10U);
  q += CL_Gs_WriteReg(0x14U, 0, 0x60U, 0U, out_pkt + static_cast<uintptr_t>(q) * 0x10U);
  q += CL_Gs_WriteReg(0x08U, 0, 0x007fc00aU, 0x6fcU, out_pkt + static_cast<uintptr_t>(q) * 0x10U);
  q += CL_Gs_WriteReg(0x40U, 0, 0x01ff0000U, 0x01bf0000U, out_pkt + static_cast<uintptr_t>(q) * 0x10U);

  const int32_t x1 = 0x7000 - static_cast<int32_t>(
      (static_cast<float>(CL_GLOBAL_VAR(int32_t, g_DepthFogW_005d309c, 0x005d309c)) - 0.5f) * -16.0f);
  const int32_t y1 = 0x7200 - static_cast<int32_t>(
      (static_cast<float>(CL_GLOBAL_VAR(int32_t, g_DepthFogH_005d30a0, 0x005d30a0)) - 0.5f) * -16.0f);
  const uint32_t pos[8] = {
      0x6ff8U, 0x71f8U, 0xffffU, 1U,
      static_cast<uint32_t>(x1), static_cast<uint32_t>(y1), 0xffffU, 1U,
  };

  const float sc = CL_GLOBAL_VAR(float, g_DepthFogCurScale_00683bd0, 0x00683bd0);
  float uv[8] = {
      -sc,       -sc,       1.0f, 0.0f,
      sc + 1.0f, sc + 1.0f, 1.0f, 0.0f,
  };
  uint32_t col[8] = {
      0x20U, 0x20U, 0x20U, 0x80U,
      0x20U, 0x20U, 0x20U, 0x80U,
  };
  q += static_cast<int32_t>(CL_Fx_DrawFixedVerts004859f0(
      reinterpret_cast<const uint8_t*>(pos),
      reinterpret_cast<const uint8_t*>(uv),
      col, 0x1eU, out_pkt + static_cast<uintptr_t>(q) * 0x10U, 2));

  q += CL_Gs_WriteReg(0x42U, 0, 0x48U, 0x40U, out_pkt + static_cast<uintptr_t>(q) * 0x10U);
  const float sc2 = CL_GLOBAL_VAR(float, g_DepthFogCurScale_00683bd0, 0x00683bd0);
  uv[0] = sc2;
  uv[1] = sc2;
  uv[4] = 1.0f - sc2;
  uv[5] = 1.0f - sc2;
  col[0] = 0x80U; col[1] = 0x80U; col[2] = 0x80U; col[3] = 0x20U;
  col[4] = 0x80U; col[5] = 0x80U; col[6] = 0x80U; col[7] = 0x20U;
  q += static_cast<int32_t>(CL_Fx_DrawFixedVerts004859f0(
      reinterpret_cast<const uint8_t*>(pos),
      reinterpret_cast<const uint8_t*>(uv),
      col, 0x56U, out_pkt + static_cast<uintptr_t>(q) * 0x10U, 2));

  const float hs = CL_GLOBAL_VAR(float, g_DepthFogCurScale_00683bd0, 0x00683bd0) * 0.5f;
  uv[0] = hs;
  uv[1] = hs;
  uv[4] = 1.0f - hs;
  uv[5] = 1.0f - hs;
  q += static_cast<int32_t>(CL_Fx_DrawFixedVerts004859f0(
      reinterpret_cast<const uint8_t*>(pos),
      reinterpret_cast<const uint8_t*>(uv),
      col, 0x56U, out_pkt + static_cast<uintptr_t>(q) * 0x10U, 2));

  const float sc4 = CL_GLOBAL_VAR(float, g_DepthFogCurScale_00683bd0, 0x00683bd0);
  uv[0] = sc4 * -0.5f;
  uv[1] = sc4 * -0.5f;
  uv[4] = sc4 * 0.5f + 1.0f;
  uv[5] = sc4 * 0.5f + 1.0f;
  q += static_cast<int32_t>(CL_Fx_DrawFixedVerts004859f0(
      reinterpret_cast<const uint8_t*>(pos),
      reinterpret_cast<const uint8_t*>(uv),
      col, 0x56U, out_pkt + static_cast<uintptr_t>(q) * 0x10U, 2));
  return q;
}

// 0x00483030 FUN_00483030 (CL_DepthFog_Draw00483030)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_DepthFog_Draw00483030(void) {
  uint8_t* bufs[2] = {
      CL_GLOBAL_PTR(uint8_t, g_DepthFogPkt0_00683be0, 0x00683be0),
      CL_GLOBAL_PTR(uint8_t, g_DepthFogPkt1_0068bbe0, 0x0068bbe0),
  };
  int32_t q;
  if (CL_GLOBAL_VAR(int32_t, g_DepthFogHiRes_00693cf4, 0x00693cf4) == 0) {
    CL_GLOBAL_VAR(int32_t, g_DepthFogW_005d309c, 0x005d309c) = 0x100;
    CL_GLOBAL_VAR(int32_t, g_DepthFogH_005d30a0, 0x005d30a0) = 0xe0;
    CL_GLOBAL_VAR(float, g_DepthFogCurScale_00683bd0, 0x00683bd0) =
        CL_GLOBAL_VAR(float, g_Unk00683bd8, 0x00683bd8);
    q = CL_DepthFog_EmitBlurLo00483120(
        reinterpret_cast<uintptr_t>(bufs[CL_GLOBAL_VAR(uint32_t, g_GpuActiveBufIdx, 0x00ad9d30)] + 0x20U));
  } else {
    CL_GLOBAL_VAR(int32_t, g_DepthFogW_005d309c, 0x005d309c) = 0x200;
    CL_GLOBAL_VAR(int32_t, g_DepthFogH_005d30a0, 0x005d30a0) = 0x1c0;
    CL_GLOBAL_VAR(float, g_DepthFogCurScale_00683bd0, 0x00683bd0) =
        CL_GLOBAL_VAR(float, g_Unk00683bd8, 0x00683bd8) * 3.0f;
    q = CL_DepthFog_EmitBlurHi00483390(
        reinterpret_cast<uintptr_t>(bufs[CL_GLOBAL_VAR(uint32_t, g_GpuActiveBufIdx, 0x00ad9d30)] + 0x20U));
  }
  q += CL_DepthFog_EmitLayers004836e0(
      reinterpret_cast<uintptr_t>(bufs[CL_GLOBAL_VAR(uint32_t, g_GpuActiveBufIdx, 0x00ad9d30)] +
                                  static_cast<size_t>(q + 2) * 0x10U));
  q += CL_DepthFog_EmitEnd004836a0(
      reinterpret_cast<uintptr_t>(bufs[CL_GLOBAL_VAR(uint32_t, g_GpuActiveBufIdx, 0x00ad9d30)] +
                                  static_cast<size_t>(q + 2) * 0x10U));
  if (q > 0 && q < 0x7fe) {
    CL_NoOpLog();
  }
}

// 0x00486b60 FUN_00486b60 (CL_FxBlur_EmitEnd00486b60)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_FxBlur_EmitEnd00486b60(uintptr_t out_pkt) {
  int32_t q = static_cast<int32_t>(CL_D3D_PrepareAdditiveRenderState());
  q += CL_Gs_WriteReg(0x4cU, 0, CL_GLOBAL_VAR(uint32_t, g_Unk00ad9f18, 0x00ad9f18), 0U,
                      out_pkt + static_cast<uintptr_t>(q) * 0x10U);
  return q;
}

// 0x00486b90 FUN_00486b90 (CL_FxBlur_EmitBegin00486b90)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_FxBlur_EmitBegin00486b90(uintptr_t out_pkt) {
  int32_t q = CL_Gs_WriteReg(
      0x4cU, 0, CL_GLOBAL_VAR(uint32_t, g_Unk00ad9f18, 0x00ad9f18), 0xff000000U, out_pkt);
  q += CL_Gs_WriteReg(0x3bU, 0, 0U, 0x80U, out_pkt + static_cast<uintptr_t>(q) * 0x10U);
  q += CL_Gs_WriteReg(0x06U, 0, 0x20212300U, 0x6U, out_pkt + static_cast<uintptr_t>(q) * 0x10U);
  q += CL_Gs_WriteReg(0x47U, 0, 0x00031001U, 0U, out_pkt + static_cast<uintptr_t>(q) * 0x10U);
  return q;
}

// 0x00486860 FUN_00486860 (CL_FxBlur_CaptureInit00486860)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_FxBlur_CaptureInit00486860(void) {
  uintptr_t& pkt_ptr = CL_GLOBAL_VAR(uintptr_t, g_RenderCmdPtr, 0x007b4180);
  const uintptr_t pkt = pkt_ptr + 0x10U;
  int32_t q = CL_Gs_WriteReg(0x4eU, 0, CL_GLOBAL_VAR(uint32_t, g_Unk00ad0408, 0x00ad0408), 1U, pkt);
  const uint32_t tex0_lo =
      ((CL_GLOBAL_VAR(uint32_t, g_Unk00ad9f18, 0x00ad9f18) & 0x1ffU) << 5) | 0x64020000U;
  q += CL_Gs_WriteReg(0x06U, 0, tex0_lo, 6U, pkt + static_cast<uintptr_t>(q) * 0x10U);
  q += CL_Gs_WriteReg(0x4cU, 0, 0x02040118U, 0U, pkt + static_cast<uintptr_t>(q) * 0x10U);
  q += CL_Gs_WriteReg(0x47U, 0, 0x00030000U, 0U, pkt + static_cast<uintptr_t>(q) * 0x10U);

  const uint32_t pos[8] = {
      0x6ff8U, 0x71f8U, 0xffffU, 1U,
      0x7ff8U, 0x81f8U, 0xffffU, 1U,
  };
  const float uv[8] = {
      0.0f, 0.0f, 1.0f, 0.0f,
      1.0f, 1.0f, 1.0f, 0.0f,
  };
  uint32_t col[8] = {
      0U, 0U, 0U, 0x80U,
      0U, 0U, 0U, 0x80U,
  };
  q += static_cast<int32_t>(CL_Fx_DrawFixedVerts004859f0(
      reinterpret_cast<const uint8_t*>(pos),
      reinterpret_cast<const uint8_t*>(uv),
      col, 0x06U, pkt + static_cast<uintptr_t>(q) * 0x10U, 2));

  q += CL_Gs_WriteReg(0x47U, 0, 0x0003080bU, 0U, pkt + static_cast<uintptr_t>(q) * 0x10U);
  for (int i = 0; i < 8; ++i) {
    col[i] = 0x80U;
  }
  q += static_cast<int32_t>(CL_Fx_DrawFixedVerts004859f0(
      reinterpret_cast<const uint8_t*>(pos),
      reinterpret_cast<const uint8_t*>(uv),
      col, 0x16U, pkt + static_cast<uintptr_t>(q) * 0x10U, 2));

  q += CL_Gs_WriteReg(0x4cU, 0, CL_GLOBAL_VAR(uint32_t, g_Unk00ad9f18, 0x00ad9f18), 0U,
                      pkt + static_cast<uintptr_t>(q) * 0x10U);
  q += CL_Gs_WriteReg(0x4eU, 0, CL_GLOBAL_VAR(uint32_t, g_Unk00ad0408, 0x00ad0408), 0U,
                      pkt + static_cast<uintptr_t>(q) * 0x10U);
  CL_NoOpLog();
  pkt_ptr = pkt_ptr + static_cast<uintptr_t>(q + 2) * 0x10U;

  uint8_t desc[16] = {};
  const uint16_t tag = 0x2300U;
  const uint16_t zero16 = 0U;
  const uint16_t w16 = 0x0200U;
  const uint16_t h16 = 0x0040U;
  memcpy(desc + 2, &tag, 2U);
  memcpy(desc + 4, &zero16, 2U);
  memcpy(desc + 6, &zero16, 2U);
  memcpy(desc + 8, &w16, 2U);
  memcpy(desc + 10, &h16, 2U);
  const int32_t qwc = CL_GLOBAL_VAR(int32_t, g_Unk0069d8a8, 0x0069d8a8);
  const uint32_t dst_p32 = cl_ptr32_encode(
      CL_GLOBAL_PTR(uint8_t, g_Unk0069d8c0, 0x0069d8c0) + (static_cast<size_t>(qwc) << 4));
  memcpy(desc + 12, &dst_p32, 4U);
  CL_Fx_SubmitGridRect0048c170(desc, 0U, 0);
}

// 0x00486c10 FUN_00486c10 (CL_FxBlur_EmitPasses00486c10)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_FxBlur_EmitPasses00486c10(uintptr_t out_pkt) {
  constexpr float kInv512 = 0.001953125f; // 0x3b000000 (0x00591420)

  CL_NoOpLog();
  int32_t q = CL_Gs_WriteReg(0x4eU, 0, CL_GLOBAL_VAR(uint32_t, g_Unk00ad0408, 0x00ad0408), 1U, out_pkt);
  q += CL_Gs_WriteReg(0x3fU, 0, 0U, 0U, out_pkt + static_cast<uintptr_t>(q) * 0x10U);
  q += CL_Gs_WriteReg(0x47U, 0, 0x00031001U, 0U, out_pkt + static_cast<uintptr_t>(q) * 0x10U);
  q += CL_Gs_WriteReg(0x06U, 0, 0x20212300U, 2U, out_pkt + static_cast<uintptr_t>(q) * 0x10U);
  q += CL_Gs_WriteReg(0x4cU, 0, 0x02040118U, 0U, out_pkt + static_cast<uintptr_t>(q) * 0x10U);
  q += CL_Gs_WriteReg(0x40U, 0, 0x01000000U, 0x01ff0000U, out_pkt + static_cast<uintptr_t>(q) * 0x10U);

  const uint8_t* bp = CL_GLOBAL_PTR(uint8_t, g_FxBlurParams_0069d270, 0x0069d270);
  float zoom = 0.0f;
  memcpy(&zoom, bp + 8, 4U);
  const float u0 = zoom * kInv512;
  const float u1 = (512.0f - zoom) * kInv512;
  uint32_t pos[8] = {
      0x6ff8U, 0x81f8U, 0xffffU, 1U,
      0x7ff8U, 0x91f8U, 0xffffU, 1U,
  };
  float uv[8] = {
      u0, u0, 1.0f, 0.0f,
      u1, u1, 1.0f, 0.0f,
  };
  const uint32_t tint = CL_GLOBAL_VAR(uint32_t, g_FxBlurTint_005d30e0, 0x005d30e0);
  uint32_t col[8] = {
      tint, tint, tint, 0x80U,
      tint, tint, tint, 0x80U,
  };
  q += static_cast<int32_t>(CL_Fx_DrawFixedVerts004859f0(
      reinterpret_cast<const uint8_t*>(pos),
      reinterpret_cast<const uint8_t*>(uv),
      col, 0x16U, out_pkt + static_cast<uintptr_t>(q) * 0x10U, 2));

  q += CL_Gs_WriteReg(0x47U, 0, 0x0003080bU, 0U, out_pkt + static_cast<uintptr_t>(q) * 0x10U);
  const uint32_t tex0_lo =
      ((CL_GLOBAL_VAR(uint32_t, g_Unk00ad9f18, 0x00ad9f18) & 0x1ffU) << 5) | 0x64020000U;
  q += CL_Gs_WriteReg(0x06U, 0, tex0_lo, 6U, out_pkt + static_cast<uintptr_t>(q) * 0x10U);
  q += CL_Gs_WriteReg(0x42U, 0, 0x68U, 0x40U, out_pkt + static_cast<uintptr_t>(q) * 0x10U);

  uv[0] = 0.0f; uv[1] = 0.0f; uv[2] = 1.0f; uv[3] = 0.0f;
  uv[4] = 1.0f; uv[5] = 1.0f; uv[6] = 1.0f; uv[7] = 0.0f;
  for (int i = 0; i < 8; ++i) {
    col[i] = 0x80U;
  }
  q += static_cast<int32_t>(CL_Fx_DrawFixedVerts004859f0(
      reinterpret_cast<const uint8_t*>(pos),
      reinterpret_cast<const uint8_t*>(uv),
      col, 0x56U, out_pkt + static_cast<uintptr_t>(q) * 0x10U, 2));

  q += CL_Gs_WriteReg(0x40U, 0, 0x01ff0000U, 0x01bf0000U, out_pkt + static_cast<uintptr_t>(q) * 0x10U);
  int16_t dur = 0;
  int16_t base_a = 0;
  int16_t cur = 0;
  memcpy(&cur, bp + 2, 2U);
  memcpy(&dur, bp + 4, 2U);
  memcpy(&base_a, bp + 6, 2U);
  int32_t alpha_hi;
  if (dur > 0) {
    alpha_hi = static_cast<int32_t>(base_a) -
               (static_cast<int32_t>(cur) * static_cast<int32_t>(base_a)) / static_cast<int32_t>(dur);
  } else {
    alpha_hi = static_cast<int32_t>(base_a);
  }
  q += CL_Gs_WriteReg(0x42U, 0, 0x68U, static_cast<uint32_t>(alpha_hi),
                      out_pkt + static_cast<uintptr_t>(q) * 0x10U);
  q += CL_Gs_WriteReg(0x4cU, 0, CL_GLOBAL_VAR(uint32_t, g_Unk00ad9f18, 0x00ad9f18), 0U,
                      out_pkt + static_cast<uintptr_t>(q) * 0x10U);
  q += CL_Gs_WriteReg(0x06U, 0, 0x20212300U, 2U, out_pkt + static_cast<uintptr_t>(q) * 0x10U);
  q += CL_Gs_WriteReg(0x47U, 0, 0x00035001U, 0U, out_pkt + static_cast<uintptr_t>(q) * 0x10U);
  q += CL_Gs_WriteReg(0x14U, 0, 0x60U, 0U, out_pkt + static_cast<uintptr_t>(q) * 0x10U);

  pos[0] = 0x6ff8U; pos[1] = 0x71f8U; pos[2] = 0xffffU; pos[3] = 1U;
  pos[4] = 0x8ff8U; pos[5] = 0x8df8U; pos[6] = 0xffffU; pos[7] = 1U;
  uv[0] = 0.0f; uv[1] = 0.0f; uv[2] = 1.0f; uv[3] = 0.0f;
  uv[4] = 1.0f; uv[5] = 0.875f; uv[6] = 1.0f; uv[7] = 0.0f;
  for (int i = 0; i < 8; ++i) {
    col[i] = 0x80U;
  }
  q += static_cast<int32_t>(CL_Fx_DrawFixedVerts004859f0(
      reinterpret_cast<const uint8_t*>(pos),
      reinterpret_cast<const uint8_t*>(uv),
      col, 0x56U, out_pkt + static_cast<uintptr_t>(q) * 0x10U, 2));

  q += CL_Gs_WriteReg(0x4cU, 0, CL_GLOBAL_VAR(uint32_t, g_Unk00ad9f18, 0x00ad9f18), 0U,
                      out_pkt + static_cast<uintptr_t>(q) * 0x10U);
  q += CL_Gs_WriteReg(0x4eU, 0, CL_GLOBAL_VAR(uint32_t, g_Unk00ad0408, 0x00ad0408), 0U,
                      out_pkt + static_cast<uintptr_t>(q) * 0x10U);

  uint8_t desc[16] = {};
  const uint16_t tag = 0x2500U;
  const uint16_t zero16 = 0U;
  const uint16_t w16 = 0x0200U;
  const uint16_t h16 = 0x0040U;
  memcpy(desc + 2, &tag, 2U);
  memcpy(desc + 4, &zero16, 2U);
  memcpy(desc + 6, &zero16, 2U);
  memcpy(desc + 8, &w16, 2U);
  memcpy(desc + 10, &h16, 2U);
  const int32_t qwc = CL_GLOBAL_VAR(int32_t, g_Unk0069d8a8, 0x0069d8a8);
  const uint32_t dst_p32 = cl_ptr32_encode(
      CL_GLOBAL_PTR(uint8_t, g_Unk0069d8c0, 0x0069d8c0) + (static_cast<size_t>(qwc) << 4));
  memcpy(desc + 12, &dst_p32, 4U);
  CL_Fx_SubmitGridRect0048c170(desc, 0U, 0);
  return q;
}

// 0x00486ad0 FUN_00486ad0 (CL_FxBlur_UpdateAndDraw00486ad0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_FxBlur_UpdateAndDraw00486ad0(void) {
  uint8_t* bp = CL_GLOBAL_PTR(uint8_t, g_FxBlurParams_0069d270, 0x0069d270);
  int16_t dur = 0;
  memcpy(&dur, bp + 4, 2U);
  if (dur > 0) {
    int16_t cur = 0;
    memcpy(&cur, bp + 2, 2U);
    cur = static_cast<int16_t>(cur + 1);
    memcpy(bp + 2, &cur, 2U);
    if (cur >= dur) {
      bp[1] = 0U;
      bp[0] = 0U;
      return;
    }
  }
  uintptr_t& pkt_ptr = CL_GLOBAL_VAR(uintptr_t, g_RenderCmdPtr, 0x007b4180);
  const uintptr_t pkt = pkt_ptr + 0x10U;
  int32_t q = CL_FxBlur_EmitBegin00486b90(pkt);
  q += CL_FxBlur_EmitPasses00486c10(pkt + static_cast<uintptr_t>(q) * 0x10U);
  q += CL_FxBlur_EmitEnd00486b60(pkt + static_cast<uintptr_t>(q) * 0x10U);
  if (q > 0) {
    pkt_ptr = pkt_ptr + static_cast<uintptr_t>(q + 2) * 0x10U;
    CL_NoOpLog();
  }
}

// 0x00486830 FUN_00486830 (CL_FxBlur_Tick00486830)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_FxBlur_Tick00486830(void) {
  uint8_t* bp = CL_GLOBAL_PTR(uint8_t, g_FxBlurParams_0069d270, 0x0069d270);
  const uint8_t state = bp[0];
  if (state == 1U) {
    CL_FxBlur_CaptureInit00486860();
    const int16_t zero16 = 0;
    memcpy(bp + 2, &zero16, 2U);
    bp[0] = 2U;
  } else if (state == 2U) {
    CL_FxBlur_UpdateAndDraw00486ad0();
  }
}

// 0x00487b70 FUN_00487b70 (CL_Corona_CollectVisible00487b70)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_Corona_CollectVisible00487b70(void) {
  const int32_t bank = CL_GLOBAL_VAR(int32_t, g_SlotRotateA, 0x00696e3c);
  uint8_t* slots = CL_GLOBAL_PTR(uint8_t, g_Unk006955f8, 0x006955f8) +
                   (static_cast<size_t>(bank) << 11);
  const uint8_t* occ = CL_GLOBAL_PTR(uint8_t, g_CoronaOccBuf_00696e40, 0x00696e40) +
                       (static_cast<size_t>(bank) << 13);
  int32_t count = 0;
  for (int32_t i = 0; i < 0x40; ++i) {
    int8_t* st = reinterpret_cast<int8_t*>(slots + static_cast<size_t>(i) * 0x20U + 0x10U);
    if (*st >= 0) {
      int32_t occ_v = 0;
      memcpy(&occ_v, occ + static_cast<size_t>(i) * 0x80U, 4U);
      if (occ_v != 0) {
        *st = 2;
      } else {
        *st = 1;
        ++count;
      }
    }
  }
  return count;
}

// 0x00487540 FUN_00487540 (CL_Corona_ProjectAndOcclude00487540)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Corona_ProjectAndOcclude00487540(void) {
  uint8_t* slots_base = CL_GLOBAL_PTR(uint8_t, g_Unk006955f8, 0x006955f8);
  uint8_t* occ_base = CL_GLOBAL_PTR(uint8_t, g_CoronaOccBuf_00696e40, 0x00696e40);

  for (int32_t i = 0; i < 0x40; ++i) {
    int32_t bank = CL_GLOBAL_VAR(int32_t, g_SlotRotateC, 0x0069ce40);
    size_t idx = static_cast<size_t>((bank << 6) + i);
    uint8_t* slot = slots_base + (idx << 5);
    if (static_cast<int8_t>(slot[0x10]) < 0) {
      continue;
    }

    const uint8_t* cam = cl_ptr32_decode<uint8_t>(
        CL_GLOBAL_VAR(uint32_t, g_ActiveCameraPtr, 0x00ad6408));
    int32_t scr[4] = {};
    CL_Mat4_TransformVec4W(scr, reinterpret_cast<const float*>(cam + 0xf0U),
                           reinterpret_cast<const float*>(slot), 0);
    scr[2] /= 16;
    scr[3] /= 16;

    bank = CL_GLOBAL_VAR(int32_t, g_SlotRotateC, 0x0069ce40);
    idx = static_cast<size_t>((bank << 6) + i);
    slot = slots_base + (idx << 5);
    int32_t z_in = 0;
    memcpy(&z_in, slot + 0x0cU, 4U);
    slot[0x1f] = static_cast<uint8_t>(CL_Pad_SetVibration(z_in, 0, 0, 0, 0));

    const int32_t sx = (scr[0] - 0x7000) >> 4;
    const int32_t sy = (scr[1] - 0x7200) >> 4;
    if (sx < 0 || sx >= 0x200 || sy < 0 || sy >= 0x1c0) {
      slot[0x10] = 0xffU;
      continue;
    }

    uint8_t wall_params[32] = {};
    const uint32_t neg_eps = 0xb8d1b717U; // -0.0001f
    const uint16_t mask8 = 8U;
    memcpy(wall_params + 0x0cU, &neg_eps, 4U);
    memcpy(wall_params + 0x10U, &mask8, 2U);

    float clip[4] = {};
    CL_Vec4_Copy(clip, slot);
    clip[3] = 1.0f;
    CL_Vec3_TransformCoordMatFirst(clip, CL_GLOBAL_PTR(float, g_ViewProjMat, 0x01b4e528), clip);
    if (!(clip[2] <= clip[3]) || !(-clip[3] <= clip[2])) {
      bank = CL_GLOBAL_VAR(int32_t, g_SlotRotateC, 0x0069ce40);
      idx = static_cast<size_t>((bank << 6) + i);
      slots_base[(idx << 5) + 0x10U] = 0xffU;
      continue;
    }

    float inv_view[16] = {};
    CL_Mat4_InvRigid(inv_view, CL_GLOBAL_PTR(float, g_ViewMat, 0x01b4e294));
    bank = CL_GLOBAL_VAR(int32_t, g_SlotRotateC, 0x0069ce40);
    idx = static_cast<size_t>((bank << 6) + i);
    slot = slots_base + (idx << 5);

    CL_Vec4_Sub(clip, reinterpret_cast<const float*>(slot), &inv_view[12]);
    CL_Vec3_NormalizeVec4(clip, clip);

    float ray_start[4] = {};
    CL_Vec4_Scale(ray_start, clip, CL_GLOBAL_PTR(float, g_SceneProjCur, 0x00607dd0)[2]);
    CL_Vec4_Add(ray_start, ray_start, &inv_view[12]);
    ray_start[3] = 1.0f;

    float ray_end[4] = {};
    CL_Vec4_Scale(ray_end, clip, 0.0f);
    bank = CL_GLOBAL_VAR(int32_t, g_SlotRotateC, 0x0069ce40);
    idx = static_cast<size_t>((bank << 6) + i);
    slot = slots_base + (idx << 5);
    CL_Vec4_Add(ray_end, ray_end, reinterpret_cast<const float*>(slot));
    ray_end[3] = 1.0f;

    bank = CL_GLOBAL_VAR(int32_t, g_SlotRotateC, 0x0069ce40);
    idx = static_cast<size_t>((bank << 6) + i);
    int32_t* occ_ptr = reinterpret_cast<int32_t*>(occ_base + (idx << 7));
    *occ_ptr = 0;

    if (menu_slot_ref<uint8_t>(0x00ad6384U) == 0U || slots_base[(idx << 5) + 0x12U] < 0x31U) {
      float hit_out[4] = {};
      *occ_ptr = CL_Reticle_RayMarchWall004ed820(
          hit_out, ray_start, ray_end, reinterpret_cast<const float*>(wall_params));
      bank = CL_GLOBAL_VAR(int32_t, g_SlotRotateC, 0x0069ce40);
      idx = static_cast<size_t>((bank << 6) + i);
      occ_ptr = reinterpret_cast<int32_t*>(occ_base + (idx << 7));
    }

    if (*occ_ptr == 0) {
      uint32_t act_h = menu_slot_ref<uint32_t>(0x00ad6160U);
      if (act_h != 0U) {
        float slope = 0.0f;
        if (ray_start[0] != ray_end[0] && ray_start[2] != ray_end[2]) {
          slope = (ray_end[2] - ray_start[2]) / (ray_end[0] - ray_start[0]);
        }

        while (act_h != 0U) {
          uint8_t* act = cl_ptr32_decode<uint8_t>(act_h);
          if (slots_base[(idx << 5) + 0x12U] >= 0x31U) {
            int16_t kind = 0;
            memcpy(&kind, act + 0x1ceU, 2U);
            if (kind != 0 && kind != 1) {
              memcpy(&act_h, act + 0x0cU, 4U);
              continue;
            }
          }

          if (act[0x188U] != 0U) { // 0x487885: test %al,%al; je 0x487ae6
            const int32_t n_cyl = static_cast<int32_t>(act[0x1e21U]);
            for (int32_t j = 0; j < n_cyl; ++j) {
              uint32_t cyl_h = 0U;
              memcpy(&cyl_h, act + 0x1e28U, 4U);
              const uint8_t* cyl = cl_ptr32_decode<uint8_t>(cyl_h) + static_cast<size_t>(j) * 0x20U;
              float cpos[3] = {};
              CL_Vec3_Copy(reinterpret_cast<uint32_t*>(cpos),
                           reinterpret_cast<const uint32_t*>(act + 0x750U));
              float ox = 0.0f, oy = 0.0f, oz = 0.0f;
              memcpy(&ox, cyl + 0x10U, 4U);
              memcpy(&oy, cyl + 0x14U, 4U);
              memcpy(&oz, cyl + 0x18U, 4U);
              cpos[0] += ox;
              cpos[1] += oy;
              cpos[2] += oz;

              float diff[3] = {};
              CL_Vec3_Sub(diff, cpos, ray_end);
              diff[1] = 0.0f;
              float r = 0.0f, bot = 0.0f, top = 0.0f;
              memcpy(&r, cyl + 0x00U, 4U);
              memcpy(&bot, cyl + 0x04U, 4U);
              memcpy(&top, cyl + 0x08U, 4U);
              if (CL_Vec3_Length(diff) <= r) {
                if ((cpos[1] + top > ray_end[1]) && (cpos[1] + bot < ray_end[1])) {
                  continue;
                }
              }

              cpos[0] -= ray_start[0];
              cpos[2] -= ray_start[2];
              float px = 0.0f;
              float pz = 0.0f;
              if (ray_start[0] == ray_end[0]) {
                px = 0.0f;
                pz = cpos[2];
              } else if (ray_start[2] == ray_end[2]) {
                px = cpos[0];
                pz = 0.0f;
              } else {
                px = ((cpos[0] / slope + cpos[2]) * slope) / (slope * slope + 1.0f);
                pz = px * slope;
              }

              const float ex = px - cpos[0];
              const float ez = pz - cpos[2];
              const float half_r = r * 0.5f;
              const float dist_line = std::sqrt(ez * ez + ex * ex);
              if (!(dist_line <= half_r)) {
                continue;
              }

              float ray_y;
              if (ray_start[1] != ray_end[1]) {
                float rd[4] = {};
                CL_Vec4_Sub(rd, ray_end, ray_start);
                const float rdx = ray_end[0] - ray_start[0];
                const float rdz = ray_end[2] - ray_start[2];
                const float ray_xz = std::sqrt(rdz * rdz + rdx * rdx);
                if (ray_xz > 0.0f) {
                  ray_y = (std::sqrt(pz * pz + px * px) / ray_xz) * rd[1] + ray_start[1];
                } else {
                  ray_y = ray_start[1];
                }
              } else {
                ray_y = ray_start[1];
              }

              if ((cpos[1] + top > ray_y) && (cpos[1] + bot < ray_y)) {
                bank = CL_GLOBAL_VAR(int32_t, g_SlotRotateC, 0x0069ce40);
                idx = static_cast<size_t>((bank << 6) + i);
                *reinterpret_cast<int32_t*>(occ_base + (idx << 7)) = 1;
                break;
              }
            }
          }

          bank = CL_GLOBAL_VAR(int32_t, g_SlotRotateC, 0x0069ce40);
          idx = static_cast<size_t>((bank << 6) + i);
          if (*reinterpret_cast<const int32_t*>(occ_base + (idx << 7)) == 1) {
            break;
          }
          memcpy(&act_h, act + 0x0cU, 4U);
        }
      }
    }

    bank = CL_GLOBAL_VAR(int32_t, g_SlotRotateC, 0x0069ce40);
    idx = static_cast<size_t>((bank << 6) + i);
    slot = slots_base + (idx << 5);
    memcpy(slot, scr, 16U);
  }
}

// 0x00487bc0 FUN_00487bc0 (CL_Corona_DrawVisible00487bc0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Corona_DrawVisible00487bc0(void) {
  static const uint32_t kSpriteUvBits[8] = {
      0x3eb04000U, 0x3e820000U, 0x3f800000U, 0x00000000U,
      0x3ebfc000U, 0x3efe0000U, 0x3f800000U, 0x00000000U,
  };
  float uv_sprite[8];
  memcpy(uv_sprite, kSpriteUvBits, sizeof(uv_sprite));

  uintptr_t& pkt_ptr = CL_GLOBAL_VAR(uintptr_t, g_RenderCmdPtr, 0x007b4180);
  const uintptr_t pkt = pkt_ptr + 0x10U;
  int32_t q = CL_Gs_WriteReg(0x4cU, 0, 0x00040118U, 0U, pkt);
  q += CL_Gs_WriteReg(0x47U, 0, 0x00031001U, 0U, pkt + static_cast<uintptr_t>(q) * 0x10U);

  const uint32_t col_blk[8] = {
      0U, 0U, 0U, 0x80U,
      0U, 0U, 0U, 0x80U,
  };
  int32_t pos[8] = {
      0x6ff8, 0x71f8, 0xffff, 1,
      0x77f8, 0x78f8, 0xffff, 1,
  };
  q += static_cast<int32_t>(CL_Fx_DrawFixedVerts004859f0(
      reinterpret_cast<const uint8_t*>(pos), nullptr,
      col_blk, 0x06U, pkt + static_cast<uintptr_t>(q) * 0x10U, 2));

  q += CL_Gs_WriteReg(0x06U, 0, 0xe9343700U, 0x2006a105U, pkt + static_cast<uintptr_t>(q) * 0x10U);
  q += CL_Gs_WriteReg(0x08U, 0, 0x205fd60aU, 0x000000fcU, pkt + static_cast<uintptr_t>(q) * 0x10U);
  q += CL_Gs_WriteReg(0x40U, 0, 0x007f0000U, 0x006f0000U, pkt + static_cast<uintptr_t>(q) * 0x10U);
  q += CL_Gs_WriteReg(0x42U, 0, 0x44U, 0x80U, pkt + static_cast<uintptr_t>(q) * 0x10U);

  pos[2] = 0xffff; pos[3] = 1;
  pos[6] = 0xffff; pos[7] = 1;
  CL_2DPrim_BeginSpritePreset(0x56U);

  uint8_t* slots = CL_GLOBAL_PTR(uint8_t, g_Unk006955f8, 0x006955f8);
  for (int32_t i = 0; i < 0x40; ++i) {
    const int32_t bank_a = CL_GLOBAL_VAR(int32_t, g_SlotRotateA, 0x00696e3c);
    uint8_t* s_a = slots + (static_cast<size_t>((bank_a << 6) + i) << 5);
    const int8_t st = static_cast<int8_t>(s_a[0x10]);
    if (st < 0) {
      continue;
    }
    if (st == 1) {
      uint8_t* s_src;
      if ((s_a[0x13] & 0x80U) != 0U) {
        const int32_t bank_c = CL_GLOBAL_VAR(int32_t, g_SlotRotateC, 0x0069ce40);
        s_src = slots + (static_cast<size_t>((bank_c << 6) + i) << 5);
        if (static_cast<int8_t>(s_src[0x10]) < 0) {
          continue;
        }
      } else {
        s_src = s_a;
      }

      int32_t raw_x = 0, raw_y = 0, z_val = 0;
      memcpy(&raw_x, s_src + 0x00U, 4U);
      memcpy(&raw_y, s_src + 0x04U, 4U);
      memcpy(&z_val, s_src + 0x0cU, 4U);
      const int32_t sx = (raw_x - 0x7000) / 4;
      const int32_t sy = (raw_y - 0x7200) / 4;
      const int32_t rad = (static_cast<int32_t>(s_src[0x11]) << 5) / 2;
      pos[0] = ((0x700 - rad) << 4) + sx;
      pos[1] = ((0x720 - rad) << 4) + sy;
      pos[4] = ((0x700 + rad) << 4) + sx;
      pos[5] = ((0x720 + rad) << 4) + sy;

      int32_t fade_fp16;
      if (z_val < 0x96) {
        fade_fp16 = 0xffff;
      } else {
        const int32_t far_i = static_cast<int32_t>(CL_GLOBAL_VAR(float, g_DepthFadeFar, 0x00ad9d34));
        if (z_val > far_i) {
          fade_fp16 = 0;
        } else {
          fade_fp16 = ((far_i - z_val) << 16) / (far_i - 0x96);
        }
      }
      const int32_t a = (static_cast<int32_t>(s_src[0x12]) * fade_fp16) >> 16;
      const int32_t col_s[8] = {
          0x80, 0x80, 0x80, a,
          0x80, 0x80, 0x80, a,
      };
      q += static_cast<int32_t>(CL_2DPrim_PushFixedSprites(
          pos, uv_sprite, col_s, 0x56U, pkt + static_cast<uintptr_t>(q) * 0x10U, 2));
    }
    const int32_t bank_a2 = CL_GLOBAL_VAR(int32_t, g_SlotRotateA, 0x00696e3c);
    slots[(static_cast<size_t>((bank_a2 << 6) + i) << 5) + 0x10U] = 0xffU;
  }

  CL_2DPrim_FlushSprites();

  q += CL_Gs_WriteReg(0x42U, 0, 0x68U, 0x80U, pkt + static_cast<uintptr_t>(q) * 0x10U);
  q += CL_Gs_WriteReg(0x06U, 0, 0x20012300U, 2U, pkt + static_cast<uintptr_t>(q) * 0x10U);
  q += CL_Gs_WriteReg(0x08U, 0, 0x001fc00aU, 0x1bcU, pkt + static_cast<uintptr_t>(q) * 0x10U);
  q += CL_Gs_WriteReg(0x3fU, 0, 0U, 0U, pkt + static_cast<uintptr_t>(q) * 0x10U);
  q += CL_Gs_WriteReg(0x4cU, 0, CL_GLOBAL_VAR(uint32_t, g_Unk00ad9f18, 0x00ad9f18), 0U,
                      pkt + static_cast<uintptr_t>(q) * 0x10U);
  q += CL_Gs_WriteReg(0x40U, 0, 0x01ff0000U, 0x01bf0000U, pkt + static_cast<uintptr_t>(q) * 0x10U);

  const uint32_t pos_fs[8] = {
      0x6ff8U, 0x71f8U, 0xffffU, 1U,
      0x8ff8U, 0x8df8U, 0xffffU, 1U,
  };
  const float uv_fs[8] = {
      0.0f,  0.0f,    1.0f, 0.0f,
      0.25f, 0.21875f, 1.0f, 0.0f,
  };
  const uint32_t col_fs[8] = {
      0x80U, 0x80U, 0x80U, 0x80U,
      0x80U, 0x80U, 0x80U, 0x80U,
  };
  q += static_cast<int32_t>(CL_Fx_DrawFixedVerts004859f0(
      reinterpret_cast<const uint8_t*>(pos_fs),
      reinterpret_cast<const uint8_t*>(uv_fs),
      col_fs, 0x56U, pkt + static_cast<uintptr_t>(q) * 0x10U, 2));

  q += static_cast<int32_t>(CL_D3D_PrepareAdditiveRenderState());
  if (q > 1) {
    pkt_ptr = pkt_ptr + static_cast<uintptr_t>(q + 2) * 0x10U;
    CL_NoOpLog();
  }
}

// 0x00487520 FUN_00487520 (CL_Corona_UpdateAndDraw00487520)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Corona_UpdateAndDraw00487520(void) {
  CL_Corona_ProjectAndOcclude00487540();
  if (CL_Corona_CollectVisible00487b70() != 0) {
    CL_Corona_DrawVisible00487bc0();
  }
}

// ============================================================================
// Batch 134c: Group B2 screen-FX callees and 0x00488780 dispatcher
// ============================================================================

extern "C" {
void     CL_CDECL CL_Unk004f7390(void* out_v4, const int32_t* in_i3);                             // 0x004f7390
void     CL_CDECL CL_Color_UnpackIntRgba(float* out4, const int32_t* in4);                        // 0x004f7430
void     CL_CDECL CL_Vec3_CopyXYSetZ1(float* out3, const float* in2);                             // 0x004f7600
uint32_t CL_CDECL CL_D3D_SetBlendFogPreset(uint32_t flags);                                       // 0x004f7510
uint32_t CL_CDECL CL_D3D_DrawPrim(uint32_t prim_type, uint32_t fvf_mode,
                                  const void* verts, int32_t count);                              // 0x004e0740
void     CL_CDECL CL_Int4ToFloat4(float* dst, const int32_t* src);                                // 0x004f6e70
void     CL_CDECL CL_Float4ToInt4(int32_t* dst, const float* src);                                // 0x004f6e10
int32_t  CL_CDECL CL_Math_Imin(int32_t a, int32_t b);                                             // 0x004ebfb0
void     CL_CDECL CL_Gs_QueueFadeOverlay00488350(const uint32_t* rgba, int32_t mode,
                                                 uint32_t tag);                                   // 0x00488350
void     CL_CDECL CL_FxBlur_SetTimeSlow(int16_t param);                                           // 0x004882e0
uint32_t CL_CDECL CL_Offscreen_BlitSlot(uint32_t dst_slot, const int32_t* dst_rect,
                                        uint32_t src_slot, const int32_t* src_rect);              // 0x004e2cb0
}

// 0x00485ae0 FUN_00485ae0 (CL_Fx_DrawFixedVertsPerspective00485ae0)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Fx_DrawFixedVertsPerspective00485ae0(
    const uint8_t* pos, const uint8_t* uv, const uint32_t* col,
    uint32_t preset, uintptr_t /*out_pkt*/, int32_t count,
    int32_t /*unused7*/, int32_t /*unused8*/) {
  const int32_t def_col[4] = { 0x80, 0x80, 0x80, 0x80 };
  uint8_t* vbuf = CL_GLOBAL_PTR(uint8_t, g_2DVertBuf3, 0x00ab0d58);
  for (int32_t i = 0; i < count; ++i) {
    uint8_t* v = vbuf + static_cast<size_t>(i) * 0x2cU;
    int32_t pos_i[4];
    memcpy(pos_i, pos + static_cast<size_t>(i) * 0x10U, 16U);
    CL_Unk004f7390(v, pos_i);
    float w_val = 0.0f;
    memcpy(&w_val, v + 0x0cU, 4U);
    w_val = 1.0f / w_val;
    memcpy(v + 0x0cU, &w_val, 4U);
    const int32_t* csrc = (col != nullptr) // 0x485b44: test %ebx,%ebx; je 0x485b51
                              ? reinterpret_cast<const int32_t*>(col + static_cast<size_t>(i) * 4U)
                              : def_col;
    CL_Color_UnpackIntRgba(reinterpret_cast<float*>(v + 0x10U), csrc);
    CL_Vec3_CopyXYSetZ1(reinterpret_cast<float*>(v + 0x20U),
                        reinterpret_cast<const float*>(uv + static_cast<size_t>(i) * 0x10U));
  }
  const uint32_t prim = CL_D3D_SetBlendFogPreset(preset);
  CL_D3D_DrawPrim(prim, 3U, vbuf, count);
  return 0U;
}

// 0x00487100 FUN_00487100 (CL_FxBlur_EmitBlendPasses00487100)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_FxBlur_EmitBlendPasses00487100(uintptr_t out_pkt) {
  CL_NoOpLog();
  int32_t q = CL_Gs_WriteReg(0x4eU, 0, CL_GLOBAL_VAR(uint32_t, g_Unk00ad0408, 0x00ad0408), 1U, out_pkt);
  q += CL_Gs_WriteReg(0x3fU, 0, 0U, 0U, out_pkt + static_cast<uintptr_t>(q) * 0x10U);
  q += CL_Gs_WriteReg(0x47U, 0, 0x00031001U, 0U, out_pkt + static_cast<uintptr_t>(q) * 0x10U);
  const uint32_t tex0_lo =
      ((CL_GLOBAL_VAR(uint32_t, g_Unk00ad9f18, 0x00ad9f18) & 0x1ffU) << 5) | 0x64020000U;
  q += CL_Gs_WriteReg(0x06U, 0, tex0_lo, 6U, out_pkt + static_cast<uintptr_t>(q) * 0x10U);
  q += CL_Gs_WriteReg(0x4cU, 0, 0x02040118U, 0U, out_pkt + static_cast<uintptr_t>(q) * 0x10U);
  q += CL_Gs_WriteReg(0x40U, 0, 0x01000000U, 0x01ff0000U, out_pkt + static_cast<uintptr_t>(q) * 0x10U);

  uint32_t pos[8] = {
      0x6ff8U, 0x81f8U, 0xffffU, 1U,
      0x7ff8U, 0x91f8U, 0xffffU, 1U,
  };
  float uv[8] = {
      0.0f, 0.0f, 1.0f, 0.0f,
      1.0f, 1.0f, 1.0f, 0.0f,
  };
  const uint32_t col[8] = {
      0x80U, 0x80U, 0x80U, 0x80U,
      0x80U, 0x80U, 0x80U, 0x80U,
  };
  q += static_cast<int32_t>(CL_Fx_DrawFixedVerts004859f0(
      reinterpret_cast<const uint8_t*>(pos),
      reinterpret_cast<const uint8_t*>(uv),
      col, 0x16U, out_pkt + static_cast<uintptr_t>(q) * 0x10U, 2));

  q += CL_Gs_WriteReg(0x40U, 0, 0x01ff0000U, 0x01bf0000U, out_pkt + static_cast<uintptr_t>(q) * 0x10U);
  int32_t alpha_hi;
  if (CL_GLOBAL_VAR(uint32_t, g_GpuActiveBufIdx, 0x00ad9d30) != 0U) {
    alpha_hi = 0x80 - CL_GLOBAL_VAR(int32_t, g_FxBlendAlpha_006955f0, 0x006955f0);
  } else {
    alpha_hi = CL_GLOBAL_VAR(int32_t, g_FxBlendAlpha_006955f0, 0x006955f0);
  }
  CL_GLOBAL_VAR(int32_t, g_FxBlendCurAlpha_006955f4, 0x006955f4) = alpha_hi;
  q += CL_Gs_WriteReg(0x42U, 0, 0x64U, static_cast<uint32_t>(alpha_hi),
                      out_pkt + static_cast<uintptr_t>(q) * 0x10U);
  q += CL_Gs_WriteReg(0x4cU, 0, CL_GLOBAL_VAR(uint32_t, g_Unk00ad9f18, 0x00ad9f18), 0U,
                      out_pkt + static_cast<uintptr_t>(q) * 0x10U);
  q += CL_Gs_WriteReg(0x06U, 0, 0x20212300U, 2U, out_pkt + static_cast<uintptr_t>(q) * 0x10U);
  q += CL_Gs_WriteReg(0x47U, 0, 0x00031001U, 0U, out_pkt + static_cast<uintptr_t>(q) * 0x10U);
  q += CL_Gs_WriteReg(0x14U, 0, 0U, 0U, out_pkt + static_cast<uintptr_t>(q) * 0x10U);

  pos[0] = 0x6ff8U; pos[1] = 0x71f8U; pos[2] = 0xffffU; pos[3] = 1U;
  pos[4] = 0x8ff8U; pos[5] = 0x8df8U; pos[6] = 0xffffU; pos[7] = 1U;
  uv[0] = 0.0f; uv[1] = 0.0f; uv[2] = 1.0f; uv[3] = 0.0f;
  uv[4] = 1.0f; uv[5] = 0.875f; uv[6] = 1.0f; uv[7] = 0.0f;
  q += static_cast<int32_t>(CL_Fx_DrawFixedVerts004859f0(
      reinterpret_cast<const uint8_t*>(pos),
      reinterpret_cast<const uint8_t*>(uv),
      col, 0x56U, out_pkt + static_cast<uintptr_t>(q) * 0x10U, 2));

  q += CL_Gs_WriteReg(0x4cU, 0, CL_GLOBAL_VAR(uint32_t, g_Unk00ad9f18, 0x00ad9f18), 0U,
                      out_pkt + static_cast<uintptr_t>(q) * 0x10U);
  q += CL_Gs_WriteReg(0x4eU, 0, CL_GLOBAL_VAR(uint32_t, g_Unk00ad0408, 0x00ad0408), 0U,
                      out_pkt + static_cast<uintptr_t>(q) * 0x10U);

  uint8_t desc[16] = {};
  const uint16_t tag = 0x2500U;
  const uint16_t zero16 = 0U;
  const uint16_t w16 = 0x0200U;
  const uint16_t h16 = 0x0040U;
  memcpy(desc + 2, &tag, 2U);
  memcpy(desc + 4, &zero16, 2U);
  memcpy(desc + 6, &zero16, 2U);
  memcpy(desc + 8, &w16, 2U);
  memcpy(desc + 10, &h16, 2U);
  const int32_t qwc = CL_GLOBAL_VAR(int32_t, g_Unk0069d8a8, 0x0069d8a8);
  const uint32_t dst_p32 = cl_ptr32_encode(
      CL_GLOBAL_PTR(uint8_t, g_Unk0069d8c0, 0x0069d8c0) + (static_cast<size_t>(qwc) << 4));
  memcpy(desc + 12, &dst_p32, 4U);
  CL_Fx_SubmitGridRect0048c170(desc, 3U, 0);
  return q;
}

// 0x00488af0 FUN_00488af0 (CL_FxBlur_EmitPostEnd00488af0)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_FxBlur_EmitPostEnd00488af0(uintptr_t /*out_pkt*/) {
  return static_cast<int32_t>(CL_D3D_PrepareAdditiveRenderState());
}

// 0x00488b00 FUN_00488b00 (CL_FxBlur_EmitOverlayQuad00488b00)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_FxBlur_EmitOverlayQuad00488b00(
    const uint8_t* params, const float* uv_override, const uint32_t* col_override,
    uintptr_t out_pkt, int32_t additive_mode) {
  constexpr float kInv512 = 0.001953125f;          // 0x3b000000 (0x00591420)
  constexpr float kScale8Div7 = 1.1428571939468384f; // 0x3f924925 (0x00595110)

  const uint32_t pos[8] = {
      0x6ff8U, 0x71f8U, 0xffffU, 1U,
      0x8ff8U, 0x8df8U, 0xffffU, 1U,
  };
  int32_t q = CL_Gs_WriteReg(0x3fU, 0, 0U, 0U, out_pkt);
  q += CL_Gs_WriteReg(0x14U, 0, 0x60U, 0U, out_pkt + static_cast<uintptr_t>(q) * 0x10U);

  int16_t cur = 0, dur = 0, base_a = 0;
  memcpy(&cur, params + 2, 2U);
  memcpy(&dur, params + 4, 2U);
  memcpy(&base_a, params + 6, 2U);
  const uint8_t* bp = CL_GLOBAL_PTR(uint8_t, g_FxBlurParams_0069d270, 0x0069d270);
  int32_t alpha;
  if (dur < 0) {
    alpha = static_cast<int32_t>(base_a);
  } else if (bp[1] == 5U) {
    float factor = 1.0f;
    if (cur < 0x11) {
      factor = static_cast<float>(static_cast<int32_t>(cur)) * 0.0625f;
    }
    const int32_t rem = static_cast<int32_t>(dur) - static_cast<int32_t>(cur);
    if (rem < 0x11) {
      factor = static_cast<float>(rem) * 0.0625f;
    }
    alpha = static_cast<int32_t>(static_cast<float>(static_cast<int32_t>(base_a)) * factor);
  } else {
    alpha = static_cast<int32_t>(base_a) -
            (static_cast<int32_t>(cur) * static_cast<int32_t>(base_a)) / static_cast<int32_t>(dur);
  }

  const uint32_t ab_lo = (additive_mode == 0) ? 0x44U : 0x48U;
  q += CL_Gs_WriteReg(0x42U, 0, ab_lo, static_cast<uint32_t>(alpha),
                      out_pkt + static_cast<uintptr_t>(q) * 0x10U);

  float uv[8] = {};
  if (uv_override != nullptr) { // 0x488c47: test %eax,%eax; je 0x488c8f
    memcpy(uv, uv_override, 32U);
  } else {
    float zoom = 0.0f;
    memcpy(&zoom, params + 8, 4U);
    if (zoom == 0.0f) {
      uv[0] = 0.0f; uv[1] = 0.0f; uv[2] = 1.0f; uv[3] = 0.0f;
      uv[4] = 1.0f; uv[5] = 0.875f; uv[6] = 1.0f; uv[7] = 0.0f;
    } else {
      const float z = static_cast<float>(static_cast<int32_t>(cur)) * zoom;
      const float u0 = z * kInv512;
      uv[0] = u0; uv[1] = u0; uv[2] = 1.0f; uv[3] = 0.0f;
      uv[4] = (512.0f - z) * kInv512;
      uv[5] = (448.0f - z) * kInv512;
      uv[6] = 1.0f; uv[7] = 0.0f;
    }
  }
  uv[1] *= kScale8Div7;
  uv[5] *= kScale8Div7;
  if (additive_mode == 0) {
    uv[0] *= 0.5f;
    uv[1] *= 0.5f;
    uv[4] *= 0.5f;
    uv[5] *= 0.5f;
  }

  uint32_t col[8] = {};
  if (col_override != nullptr) { // 0x488da2: test %eax,%eax; je 0x488de3
    memcpy(col, col_override, 32U);
  } else {
    const uint32_t rgb = (bp[1] == 1U) ? 0x84U : 0x80U;
    col[0] = rgb; col[1] = rgb; col[2] = rgb; col[3] = static_cast<uint32_t>(alpha);
    col[4] = rgb; col[5] = rgb; col[6] = rgb; col[7] = static_cast<uint32_t>(alpha);
  }

  q += static_cast<int32_t>(CL_Fx_DrawFixedVertsPerspective00485ae0(
      reinterpret_cast<const uint8_t*>(pos),
      reinterpret_cast<const uint8_t*>(uv),
      col, 0x56U, out_pkt + static_cast<uintptr_t>(q) * 0x10U, 2, 0x200, 0x20));
  q += CL_Gs_WriteReg(0x40U, 0, 0x01ff0000U, 0x01bf0000U, out_pkt + static_cast<uintptr_t>(q) * 0x10U);
  return q;
}

// 0x00488e80 FUN_00488e80 (CL_FxBlur_EmitOverlayBegin00488e80)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_FxBlur_EmitOverlayBegin00488e80(uintptr_t out_pkt, int32_t z_test) {
  int32_t q = CL_Gs_WriteReg(
      0x4cU, 0, CL_GLOBAL_VAR(uint32_t, g_Unk00ad9f18, 0x00ad9f18), 0xff000000U, out_pkt);
  const uint32_t tex0_lo =
      ((CL_GLOBAL_VAR(uint32_t, g_FxDistortTexBase_00af5f18, 0x00af5f18) & 0x1ffU) << 5) | 0x64020000U;
  q += CL_Gs_WriteReg(0x06U, 0, tex0_lo, 2U, out_pkt + static_cast<uintptr_t>(q) * 0x10U);
  q += CL_Gs_WriteReg(0x08U, 0, 0x007fc00aU, 0x6fcU, out_pkt + static_cast<uintptr_t>(q) * 0x10U);
  q += CL_Gs_WriteReg(0x40U, 0, 0x01ff0000U, 0x01bf0000U, out_pkt + static_cast<uintptr_t>(q) * 0x10U);
  uint32_t t_lo;
  uint32_t t_hi;
  if (z_test < 0) {
    t_lo = 0x00031001U;
    t_hi = 0U;
  } else {
    const uint64_t sh = static_cast<uint64_t>(static_cast<int64_t>(z_test)) << 15;
    t_lo = static_cast<uint32_t>(sh) | 0x00035001U;
    t_hi = static_cast<uint32_t>(sh >> 32);
  }
  q += CL_Gs_WriteReg(0x47U, 0, t_lo, t_hi, out_pkt + static_cast<uintptr_t>(q) * 0x10U);
  return q;
}

// 0x00488a70 FUN_00488a70 (CL_FxBlur_SubmitOverlay00488a70)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_FxBlur_SubmitOverlay00488a70(
    const uint8_t* params, int32_t /*log_tag*/, int32_t z_test,
    const float* uv_override, const uint32_t* col_override) {
  uintptr_t& pkt_ptr = CL_GLOBAL_VAR(uintptr_t, g_RenderCmdPtr, 0x007b4180);
  const uintptr_t base = pkt_ptr;
  int32_t q = CL_FxBlur_EmitOverlayBegin00488e80(base + 0x10U, z_test);
  q += CL_FxBlur_EmitOverlayQuad00488b00(
      params, uv_override, col_override, base + static_cast<uintptr_t>(q + 1) * 0x10U, 1);
  q += CL_FxBlur_EmitPostEnd00488af0(base + static_cast<uintptr_t>(q + 1) * 0x10U);
  if (q > 1) {
    pkt_ptr = pkt_ptr + static_cast<uintptr_t>(q + 2) * 0x10U;
    CL_NoOpLog();
  }
}

// 0x004ebb60 FUN_004ebb60 (CL_Vec4_ScaleInt4004ebb60)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Vec4_ScaleInt4004ebb60(int32_t* dst, const int32_t* src, float scale) {
  int32_t tmp_in[4];
  memcpy(tmp_in, src, 16U);
  float fv[4];
  CL_Int4ToFloat4(fv, tmp_in);
  float scaled[4];
  CL_Vec4_Scale(scaled, fv, scale);
  int32_t tmp_out[4];
  CL_Float4ToInt4(tmp_out, scaled);
  memcpy(dst, tmp_out, 16U);
}

// 0x00488880 FUN_00488880 (CL_FxBlur_TickMode700488880)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_FxBlur_TickMode700488880(void) {
  int32_t fade_col[4] = { 0xff, 0xff, 0xff, 0x40 };
  int32_t col[8] = {
      0x80, 0x80, 0x80, 0x40,
      0x80, 0x80, 0x80, 0x40,
  };
  float uv[8] = {
      0.0f, 0.0f,   1.0f, 0.0f,
      1.0f, 0.875f, 1.0f, 0.0f,
  };

  uint8_t* bp = CL_GLOBAL_PTR(uint8_t, g_FxBlurParams_0069d270, 0x0069d270);
  const uint8_t st = bp[0];
  int16_t cur = 0;
  if (st <= 1U) {
    bp[0] = 2U;
    const int16_t dur_init = 0xf2;
    memcpy(bp + 4, &dur_init, 2U);
    cur = dur_init;
  } else if (st == 2U) {
    memcpy(&cur, bp + 2, 2U);
  } else {
    return;
  }

  const int16_t step = static_cast<int16_t>(CL_GLOBAL_VAR(int32_t, g_FadeStepCount, 0x005b57a8));
  cur = static_cast<int16_t>(cur - step);
  memcpy(bp + 2, &cur, 2U);
  if (cur < 0) {
    const int16_t zero16 = 0;
    memcpy(bp + 2, &zero16, 2U);
    bp[1] = 0U;
    CL_GLOBAL_VAR(uint32_t, g_FxBlurActive_0079e0a4, 0x0079e0a4) &= 0xffff0000U;
    return;
  }

  int16_t dur = 0;
  memcpy(&dur, bp + 4, 2U);
  const float t = 1.0f - static_cast<float>(static_cast<int32_t>(cur)) /
                         static_cast<float>(static_cast<int32_t>(dur));
  const float du = t * 0.0078125f;
  uv[0] = du;
  uv[1] = du;
  uv[4] = 1.0f - du;
  uv[5] = 0.875f - du;

  const float cscale = t * t * 0.20000000298023224f + 1.0f; // 0x3e4ccccd (0x00591480)
  CL_Vec4_ScaleInt4004ebb60(&col[0], &col[0], cscale);
  CL_Vec4_ScaleInt4004ebb60(&col[4], &col[4], cscale);

  const int32_t a = CL_Math_Imin(0x80, static_cast<int32_t>(t * 132.0f));
  col[3] = a;
  col[7] = a;

  if (t > 0.5f) {
    const float fscale = (t - 0.5f) + (t - 0.5f);
    CL_Vec4_ScaleInt4004ebb60(fade_col, fade_col, fscale);
    CL_Gs_QueueFadeOverlay00488350(reinterpret_cast<const uint32_t*>(fade_col), 1, 4U);
  }
  CL_FxBlur_SubmitOverlay00488a70(bp, 4, -1, uv, reinterpret_cast<const uint32_t*>(col));
}

// 0x004890f0 FUN_004890f0 (CL_FxBlur_EmitCaptureBegin004890f0)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_FxBlur_EmitCaptureBegin004890f0(uintptr_t out_pkt, int32_t z_test) {
  int32_t q = CL_Gs_WriteReg(
      0x4cU, 0, CL_GLOBAL_VAR(uint32_t, g_Unk00ad9f18, 0x00ad9f18), 0xff000000U, out_pkt);
  q += CL_Gs_WriteReg(0x3bU, 0, 0U, 0x80U, out_pkt + static_cast<uintptr_t>(q) * 0x10U);
  q += CL_Gs_WriteReg(0x06U, 0, 0x20212300U, 2U, out_pkt + static_cast<uintptr_t>(q) * 0x10U);
  uint32_t t_lo;
  uint32_t t_hi;
  if (z_test < 0) {
    t_lo = 0x00031001U;
    t_hi = 0U;
  } else {
    const uint64_t sh = static_cast<uint64_t>(static_cast<int64_t>(z_test)) << 15;
    t_lo = static_cast<uint32_t>(sh) | 0x00035001U;
    t_hi = static_cast<uint32_t>(sh >> 32);
  }
  q += CL_Gs_WriteReg(0x47U, 0, t_lo, t_hi, out_pkt + static_cast<uintptr_t>(q) * 0x10U);
  return q;
}

// 0x0048c210 FUN_0048c210 (CL_Fx_BlitCapturedRect0048c210)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Fx_BlitCapturedRect0048c210(
    uintptr_t /*unused*/, int32_t x, int32_t y, int32_t w, int32_t h) {
  const int32_t rect[4] = { x, y, x + w, y + h };
  CL_Offscreen_BlitSlot(3U, rect, 5U, nullptr);
  return 0U;
}

// 0x00489030 FUN_00489030 (CL_FxBlur_SubmitCapturedOverlay00489030)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_FxBlur_SubmitCapturedOverlay00489030(
    const uint8_t* params, int32_t /*log_tag*/, int32_t z_test,
    const float* uv_override, const uint32_t* col_override) {
  CL_NoOpLog();
  uint8_t* grid_buf = CL_GLOBAL_PTR(uint8_t, g_Unk0069d8c0, 0x0069d8c0);
  int32_t r4[4];
  memcpy(r4, grid_buf, 16U);
  CL_Fx_BlitCapturedRect0048c210(
      reinterpret_cast<uintptr_t>(grid_buf + 0x10U), r4[0], r4[1], r4[2], r4[3]);

  uintptr_t& pkt_ptr = CL_GLOBAL_VAR(uintptr_t, g_RenderCmdPtr, 0x007b4180);
  const uintptr_t base = pkt_ptr;
  int32_t q = CL_FxBlur_EmitCaptureBegin004890f0(base + 0x10U, z_test);
  q += CL_FxBlur_EmitOverlayQuad00488b00(
      params, uv_override, col_override, base + static_cast<uintptr_t>(q + 1) * 0x10U, 0);
  q += CL_FxBlur_EmitPostEnd00488af0(base + static_cast<uintptr_t>(q + 1) * 0x10U);
  if (q > 1) {
    pkt_ptr = pkt_ptr + static_cast<uintptr_t>(q + 2) * 0x10U;
    CL_NoOpLog();
  }
}

// 0x00489190 FUN_00489190 (CL_FxBlur_CaptureSmallRT00489190)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_FxBlur_CaptureSmallRT00489190(uint32_t log_tag) {
  uintptr_t& pkt_ptr = CL_GLOBAL_VAR(uintptr_t, g_RenderCmdPtr, 0x007b4180);
  const uintptr_t pkt = pkt_ptr + 0x10U;
  const uint32_t tex0_lo =
      ((CL_GLOBAL_VAR(uint32_t, g_Unk00ad9f18, 0x00ad9f18) & 0x1ffU) << 5) | 0x64020000U;
  int32_t q = CL_Gs_WriteReg(0x06U, 0, tex0_lo, 6U, pkt);
  q += CL_Gs_WriteReg(0x4cU, 0, 0x02040118U, 0U, pkt + static_cast<uintptr_t>(q) * 0x10U);
  q += CL_Gs_WriteReg(0x47U, 0, 0x00031001U, 0U, pkt + static_cast<uintptr_t>(q) * 0x10U);

  const uint32_t pos[8] = {
      0x6ff8U, 0x71f8U, 0xffffU, 1U,
      0x7ff8U, 0x81f8U, 0xffffU, 1U,
  };
  const float uv[8] = {
      0.0f, 0.0f, 1.0f, 0.0f,
      1.0f, 1.0f, 1.0f, 0.0f,
  };
  const uint32_t col[8] = {
      0x80U, 0x80U, 0x80U, 0x80U,
      0x80U, 0x80U, 0x80U, 0x80U,
  };
  q += static_cast<int32_t>(CL_Fx_DrawFixedVertsPerspective00485ae0(
      reinterpret_cast<const uint8_t*>(pos),
      reinterpret_cast<const uint8_t*>(uv),
      col, 0x16U, pkt + static_cast<uintptr_t>(q) * 0x10U, 2, 0x100, 0x20));

  q += CL_Gs_WriteReg(0x40U, 0, 0x01ff0000U, 0x01bf0000U, pkt + static_cast<uintptr_t>(q) * 0x10U);
  q += CL_Gs_WriteReg(0x4cU, 0, CL_GLOBAL_VAR(uint32_t, g_Unk00ad9f18, 0x00ad9f18), 0U,
                      pkt + static_cast<uintptr_t>(q) * 0x10U);
  CL_NoOpLog();
  pkt_ptr = pkt_ptr + static_cast<uintptr_t>(q + 2) * 0x10U;

  uint8_t desc[16] = {};
  const uint16_t tag = 0x2300U;
  const uint16_t zero16 = 0U;
  const uint16_t dim16 = 0x0100U;
  memcpy(desc + 2, &tag, 2U);
  memcpy(desc + 4, &zero16, 2U);
  memcpy(desc + 6, &zero16, 2U);
  memcpy(desc + 8, &dim16, 2U);
  memcpy(desc + 10, &dim16, 2U);
  const int32_t qwc = CL_GLOBAL_VAR(int32_t, g_Unk0069d8a8, 0x0069d8a8);
  const uint32_t dst_p32 = cl_ptr32_encode(
      CL_GLOBAL_PTR(uint8_t, g_Unk0069d8c0, 0x0069d8c0) + (static_cast<size_t>(qwc) << 4));
  memcpy(desc + 12, &dst_p32, 4U);
  CL_Fx_SubmitGridRect0048c170(desc, log_tag, 0);
}

// 0x00489420 FUN_00489420 (CL_FxBlur_DrawMode4Passes00489420)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_FxBlur_DrawMode4Passes00489420(void) {
  uintptr_t& pkt_ptr = CL_GLOBAL_VAR(uintptr_t, g_RenderCmdPtr, 0x007b4180);
  const uintptr_t base = pkt_ptr;
  int32_t q = CL_FxBlur_EmitCaptureBegin004890f0(base + 0x10U, -1);
  q += CL_FxBlur_EmitBlendPasses00487100(base + static_cast<uintptr_t>(q + 1) * 0x10U);
  q += CL_FxBlur_EmitPostEnd00488af0(base + static_cast<uintptr_t>(q + 1) * 0x10U);
  if (q > 1) {
    pkt_ptr = pkt_ptr + static_cast<uintptr_t>(q + 2) * 0x10U;
    CL_NoOpLog();
  }
}

// 0x00488f50 FUN_00488f50 (CL_FxBlur_TickMode100488f50)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_FxBlur_TickMode100488f50(void) {
  uint8_t* bp = CL_GLOBAL_PTR(uint8_t, g_FxBlurParams_0069d270, 0x0069d270);
  const uint8_t st = bp[0];
  if (st == 0U) {
    CL_FxBlur_CaptureSmallRT00489190(3U);
    const int16_t zero16 = 0;
    memcpy(bp + 2, &zero16, 2U);
    bp[0] = 2U;
  } else if (st == 1U) {
    CL_FxBlur_SubmitCapturedOverlay00489030(bp, 3, -1, nullptr, nullptr);
    CL_FxBlur_CaptureSmallRT00489190(3U);
    const int16_t zero16 = 0;
    memcpy(bp + 2, &zero16, 2U);
    memcpy(bp + 4, bp + 0x14U, 8U);
    bp[0] = 2U;
  } else if (st == 2U) {
    int16_t dur = 0;
    memcpy(&dur, bp + 4, 2U);
    if (dur > 0) {
      int16_t cur = 0;
      memcpy(&cur, bp + 2, 2U);
      cur = static_cast<int16_t>(
          cur + static_cast<int16_t>(CL_GLOBAL_VAR(int32_t, g_FadeStepCount, 0x005b57a8)));
      memcpy(bp + 2, &cur, 2U);
      if (cur >= dur) {
        bp[1] = 0U;
        CL_GLOBAL_VAR(uint32_t, g_FxBlurActive_0079e0a4, 0x0079e0a4) &= 0xffff0000U;
        return;
      }
    }
    CL_FxBlur_SubmitCapturedOverlay00489030(bp, 3, -1, nullptr, nullptr);
  }
}

// 0x004893b0 FUN_004893b0 (CL_FxBlur_TickMode4004893b0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_FxBlur_TickMode4004893b0(void) {
  uint8_t* bp = CL_GLOBAL_PTR(uint8_t, g_FxBlurParams_0069d270, 0x0069d270);
  const uint8_t st = bp[0];
  if (st == 0U) {
    CL_FxBlur_CaptureSmallRT00489190(3U);
    const int16_t zero16 = 0;
    memcpy(bp + 2, &zero16, 2U);
    bp[0] = 2U;
  } else if (st == 1U) {
    CL_FxBlur_DrawMode4Passes00489420();
    CL_FxBlur_CaptureSmallRT00489190(3U);
    const int16_t zero16 = 0;
    memcpy(bp + 2, &zero16, 2U);
    bp[0] = 2U;
  } else if (st == 2U) {
    int16_t dur = 0;
    memcpy(&dur, bp + 4, 2U);
    if (dur > 0) {
      int16_t cur = 0;
      memcpy(&cur, bp + 2, 2U);
      cur = static_cast<int16_t>(
          cur + static_cast<int16_t>(CL_GLOBAL_VAR(int32_t, g_FadeStepCount, 0x005b57a8)));
      memcpy(bp + 2, &cur, 2U);
      if (cur >= dur) {
        bp[1] = 0U;
        CL_GLOBAL_VAR(uint32_t, g_FxBlurActive_0079e0a4, 0x0079e0a4) &= 0xffff0000U;
        return;
      }
    }
    CL_FxBlur_DrawMode4Passes00489420();
  }
}

// 0x00489480 FUN_00489480 (CL_FxBlur_TickMode200489480)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_FxBlur_TickMode200489480(void) {
  uint8_t* bp = CL_GLOBAL_PTR(uint8_t, g_FxBlurParams_0069d270, 0x0069d270);
  const uint8_t st = bp[0];
  if (st == 0U) {
    CL_FxBlur_CaptureSmallRT00489190(3U);
    int16_t dur = 0;
    memcpy(&dur, bp + 4, 2U);
    bp[0] = 2U;
    const int16_t c = (dur <= 0) ? 1 : 0;
    memcpy(bp + 2, &c, 2U);
  } else if (st == 1U) {
    CL_FxBlur_SubmitCapturedOverlay00489030(bp, 3, -1, nullptr, nullptr);
    CL_FxBlur_CaptureSmallRT00489190(3U);
    int16_t dur = 0;
    memcpy(&dur, bp + 4, 2U);
    bp[0] = 2U;
    const int16_t c = (dur <= 0) ? 1 : 0;
    memcpy(bp + 2, &c, 2U);
  } else if (st == 2U) {
    int16_t dur = 0;
    memcpy(&dur, bp + 4, 2U);
    if (dur > 0) {
      int16_t cur = 0;
      memcpy(&cur, bp + 2, 2U);
      cur = static_cast<int16_t>(
          cur + static_cast<int16_t>(CL_GLOBAL_VAR(int32_t, g_FadeStepCount, 0x005b57a8)));
      memcpy(bp + 2, &cur, 2U);
      if (cur >= dur) {
        bp[1] = 0U;
        CL_GLOBAL_VAR(uint32_t, g_FxBlurActive_0079e0a4, 0x0079e0a4) &= 0xffff0000U;
        return;
      }
    }
    CL_FxBlur_SubmitCapturedOverlay00489030(bp, 3, -1, nullptr, nullptr);
    CL_FxBlur_CaptureSmallRT00489190(3U);
  }
}

// 0x00489550 FUN_00489550 (CL_FxBlur_TickMode500489550)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_FxBlur_TickMode500489550(void) {
  uint8_t* bp = CL_GLOBAL_PTR(uint8_t, g_FxBlurParams_0069d270, 0x0069d270);
  const uint8_t st = bp[0];
  if (st == 0U) {
    CL_FxBlur_CaptureSmallRT00489190(1U);
    const int16_t zero16 = 0;
    memcpy(bp + 2, &zero16, 2U);
    bp[0] = 2U;
  } else if (st == 1U) {
    CL_FxBlur_SubmitCapturedOverlay00489030(bp, 1, 0, nullptr, nullptr);
    CL_FxBlur_CaptureSmallRT00489190(1U);
    const int16_t zero16 = 0;
    memcpy(bp + 2, &zero16, 2U);
    bp[0] = 2U;
  } else if (st == 2U) {
    if (menu_slot_ref<uint16_t>(0x00ad638cU) == 0U) {
      bp[1] = 0U;
      CL_GLOBAL_VAR(uint32_t, g_FxBlurActive_0079e0a4, 0x0079e0a4) &= 0xffff0000U;
      return;
    }
    int16_t dur = 0;
    memcpy(&dur, bp + 4, 2U);
    if (dur > 0 && menu_slot_ref<uint8_t>(0x00ad63ecU) == 0U) {
      int16_t cur = 0;
      memcpy(&cur, bp + 2, 2U);
      cur = static_cast<int16_t>(
          cur + static_cast<int16_t>(CL_GLOBAL_VAR(int32_t, g_FadeStepCount, 0x005b57a8)));
      memcpy(bp + 2, &cur, 2U);
      if (cur >= dur) {
        bp[1] = 0U;
        CL_GLOBAL_VAR(uint32_t, g_FxBlurActive_0079e0a4, 0x0079e0a4) &= 0xffff0000U;
        return;
      }
    }
    CL_FxBlur_SubmitCapturedOverlay00489030(bp, 1, 0, nullptr, nullptr);
    CL_FxBlur_CaptureSmallRT00489190(1U);
  }
}

// 0x00488780 FUN_00488780 (CL_Fx_DrawScreenEffects00488780)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Fx_DrawScreenEffects00488780(void) {
  typedef void (CL_CDECL *PFN_BlurMode)(void);
  CL_Fx_TickVibrationEntries00489620(0);
  if (menu_slot_ref<uint16_t>(0x00ad2e18U) == 1U &&
      menu_slot_ref<uint16_t>(0x00ad2e1aU) >= 1U &&
      CL_GLOBAL_VAR(int32_t, g_D3DSoftShadowCap_005d6360, 0x005d6360) == 1) {
    CL_DepthFog_Draw00483030();
  }
  CL_Fx_TickVibrationEntries00489620(1);
  if (CL_GLOBAL_VAR(uint32_t, g_CameraNearClampMode, 0x005d635c) == 1U) {
    CL_Corona_UpdateAndDraw00487520();
  }
  CL_Fx_FlushScreenFade004896b0();
  CL_Fx_FlushColorOverlay00489720();

  const PFN_BlurMode mode_tbl[8] = {
      nullptr,
      CL_FxBlur_TickMode100488f50,
      CL_FxBlur_TickMode200489480,
      CL_FxBlur_Tick00486830,
      CL_FxBlur_TickMode4004893b0,
      CL_FxBlur_TickMode500489550,
      nullptr,
      CL_FxBlur_TickMode700488880,
  };
  uint8_t* bp = CL_GLOBAL_PTR(uint8_t, g_FxBlurParams_0069d270, 0x0069d270);
  if (CL_GLOBAL_VAR(uint8_t, g_FxBlurMode6Flag_0069d891, 0x0069d891) == 6U) {
    if (mode_tbl[6]) mode_tbl[6]();
    if (CL_GLOBAL_VAR(uint8_t, g_FxBlurMode6Flag_0069d891, 0x0069d891) != 6U && bp[1] != 0U && bp[1] < 8U && mode_tbl[bp[1]]) {
      mode_tbl[bp[1]]();
    }
  } else if (bp[1] != 0U && bp[1] < 8U && mode_tbl[bp[1]]) {
    mode_tbl[bp[1]]();
  }

  const uint16_t ts = menu_slot_ref<uint16_t>(0x00ad638cU);
  if (ts != 0U && bp[1] == 0U) {
    CL_FxBlur_SetTimeSlow(static_cast<int16_t>(ts));
  }
  CL_GLOBAL_VAR(uint32_t, g_Unk0079e0a0, 0x0079e0a0) = 0U;
}

// ============================================================================
// Batch 135a: Pause trigger, pause screen tick, pause blur & RT copy callees
// ============================================================================

extern "C" {
void     CL_CDECL CL_NoOp_00405ba0(void);
void     CL_CDECL CL_Inter_InitContext00407dd0(uint8_t flags, uint8_t sub_mode);
int8_t   CL_CDECL CL_Inter_TickMain00407e70(void);
void     CL_CDECL CL_Hud_Update0040efc0(void* player0);
void     CL_CDECL CL_Combat_PauseTick(void);
void     CL_CDECL CL_Stage_RetryWithPenalty00420ff0(int32_t param_1);
void     CL_CDECL CL_Sound_ResetAllVols00480ca0(void);
int32_t  CL_CDECL CL_Gs_EmitTexUpload0048bfd0(
    uint32_t param_1, uint32_t param_2, uint32_t param_3, int32_t param_4, uint32_t param_5,
    uintptr_t param_6);
uint32_t CL_CDECL CL_Debug_DrawScreenLineZ00489c70(
    uint32_t unused, float x0, float y0, float x1, float y1,
    int32_t z_fixed, const int32_t* rgba);
uint32_t CL_CDECL CL_Debug_DrawTexturedLine00489e00(
    uint32_t unused, float x0, float y0, float x1, float y1,
    int32_t z_fixed, int32_t u0_fp4, int32_t v0_fp4,
    int32_t u1_fp4, int32_t v1_fp4, const int32_t* rgba);
}

// 0x0048bf80 FUN_0048bf80 (CL_Gs_SetRenderQueueIndex0048bf80)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Gs_SetRenderQueueIndex0048bf80(uint32_t idx) {
  CL_GLOBAL_VAR(uint32_t, g_RenderQueueSlotIdx, 0x00934188) = idx;
}

// 0x004e2b90 FUN_004e2b90 (CL_Offscreen_CopyRtToSysmem004e2b90)
// @verified: emu_ab
// @vita: yes
extern "C" void* CL_CDECL CL_Offscreen_CopyRtToSysmem004e2b90(int32_t rt_slot, const int32_t* rect4) {
  if (CL_GLOBAL_VAR(uint32_t, g_D3DInitReady, 0x005d6348) == 0U) {
    return nullptr;
  }
  int32_t dst_pt[2] = { 0, 0 };
  uint32_t num_rects = 0U;
  if (rect4 != nullptr) { // 0x4e2ba8: cmpl %ecx,%eax; je 0x4e2bc0
    dst_pt[0] = rect4[0];
    dst_pt[1] = rect4[1];
    num_rects = 1U;
  }
  typedef int32_t (CL_STDCALL *PFN_CopyRects)(void*, void*, const void*, uint32_t, void*, const void*);
  void* dev = reinterpret_cast<void*>(CL_GLOBAL_VAR(uintptr_t, g_D3DDeviceGlobal, 0x00b4dbd0));
  uint32_t rt_h = 0U;
  bool valid = false;
  switch (rt_slot) {
    case 1:
      rt_h = CL_GLOBAL_VAR(uint32_t, g_Unk00a5d3c4, 0x00a5d3c4);
      valid = true;
      break;
    case 2:
      rt_h = CL_GLOBAL_VAR(uint32_t, g_Unk00a5d3c8, 0x00a5d3c8);
      valid = true;
      break;
    case 3:
      rt_h = CL_GLOBAL_VAR(uint32_t, g_Unk00a5d3cc, 0x00a5d3cc);
      valid = true;
      break;
    case 4:
      rt_h = CL_GLOBAL_VAR(uint32_t, g_Unk00a5d3d0, 0x00a5d3d0);
      valid = true;
      break;
    default:
      break;
  }
  if (valid) {
    const uint32_t* rt = cl_ptr32_decode<const uint32_t>(rt_h);
    void* src_surf = rt ? cl_ptr32_decode<void>(rt[0x14U / 4U]) : nullptr;
    void* dst_surf = cl_ptr32_decode<void>(CL_GLOBAL_VAR(uint32_t, g_Unk00a5d3e0, 0x00a5d3e0));
    void** vt = dev ? *reinterpret_cast<void***>(dev) : nullptr;
    if (src_surf && dst_surf && vt && vt[0x70 / 4]) {
      reinterpret_cast<PFN_CopyRects>(vt[0x70 / 4])(dev, src_surf, rect4, num_rects, dst_surf, dst_pt);
    } else {
      return nullptr;
    }
  }
  return cl_ptr32_decode<void>(CL_GLOBAL_VAR(uint32_t, g_Unk00a5d3dc, 0x00a5d3dc));
}

// 0x0048c250 FUN_0048c250 (CL_Fx_CopyCapturedRectToBuf0048c250)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_Fx_CopyCapturedRectToBuf0048c250(
    const void* desc_ptr, int32_t unused_mode, int32_t slot_idx) {
  (void)unused_mode;
  if (!desc_ptr) return -1;
  if (slot_idx < 0) {
    const uint32_t buf_idx = CL_GLOBAL_VAR(uint32_t, g_GpuActiveBufIdx, 0x00ad9d30);
    uint32_t* cnts = CL_GLOBAL_PTR(uint32_t, g_GpuListCounts, 0x00934198);
    const int32_t prev = static_cast<int32_t>(cnts[buf_idx]);
    cnts[buf_idx] = static_cast<uint32_t>(prev + 1);
    if (prev >= 0x80) {
      return -1;
    }
  }
  const uint8_t* d = static_cast<const uint8_t*>(desc_ptr);
  int16_t rx = 0, ry = 0, rw = 0, rh = 0;
  uint32_t dst_h = 0U;
  memcpy(&rx, d + 4U, 2U);
  memcpy(&ry, d + 6U, 2U);
  memcpy(&rw, d + 8U, 2U);
  memcpy(&rh, d + 10U, 2U);
  memcpy(&dst_h, d + 12U, 4U);

  int32_t rect[4] = {
      static_cast<int32_t>(rx),
      static_cast<int32_t>(ry),
      static_cast<int32_t>(rx) + static_cast<int32_t>(rw),
      static_cast<int32_t>(ry) + static_cast<int32_t>(rh),
  };
  void* tex = CL_Offscreen_CopyRtToSysmem004e2b90(3, rect);
  if (!tex) {
    return 0;
  }
  typedef int32_t (CL_STDCALL *PFN_GetLevelDesc)(void*, uint32_t, void*);
  typedef int32_t (CL_STDCALL *PFN_LockRect)(void*, uint32_t, void*, const void*, uint32_t);
  typedef int32_t (CL_STDCALL *PFN_UnlockRect)(void*, uint32_t);
  struct ClLockedRect {
    int32_t pitch;
    void*   pbits;
  };
  uint32_t surf_desc[8] = {};
  void** vt = *reinterpret_cast<void***>(tex);
  if (!vt || !vt[0x38 / 4] || !vt[0x40 / 4]) {
    return 0;
  }
  reinterpret_cast<PFN_GetLevelDesc>(vt[0x38 / 4])(tex, 0U, surf_desc);
  ClLockedRect locked = {};
  const int32_t hr = reinterpret_cast<PFN_LockRect>(vt[0x40 / 4])(tex, 0U, &locked, rect, 0U);
  if (hr < 0) {
    return 0;
  }
  const int32_t bpp = (surf_desc[0] == 0x15U) ? 4 : 2;
  const int32_t pitch_px = locked.pitch / bpp;
  const int32_t w = static_cast<int32_t>(rw);
  const int32_t h = static_cast<int32_t>(rh);
  uint8_t* dst = cl_ptr32_decode<uint8_t>(dst_h);
  const uint8_t* src = static_cast<const uint8_t*>(locked.pbits);
  if (h > 0 && w > 0 && dst && src && locked.pitch > 0) {
    const uint32_t row_bytes = static_cast<uint32_t>(w * bpp);
    const int32_t src_step = pitch_px * bpp;
    for (int32_t row = 0; row < h; ++row) {
      memcpy(dst, src, row_bytes);
      dst += row_bytes;
      src += src_step;
    }
  }
  if (vt[0x44 / 4]) {
    reinterpret_cast<PFN_UnlockRect>(vt[0x44 / 4])(tex, 0U);
  }
  return 0;
}

// 0x004dd780 FUN_004dd780 (CL_FxPause_EmitPostEnd004dd780)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_FxPause_EmitPostEnd004dd780(uintptr_t pkt_ptr) {
  (void)pkt_ptr;
  return CL_D3D_PrepareAdditiveRenderState();
}

// 0x004dd790 FUN_004dd790 (CL_FxPause_DownsampleChain004dd790)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_FxPause_DownsampleChain004dd790(uintptr_t pkt_ptr) {
  int32_t q = CL_Gs_WriteReg(0x14U, 0, 0x60U, 0U, pkt_ptr);
  q += CL_Gs_WriteReg(0x42U, 0, 0x44U, 0x80U, pkt_ptr + static_cast<uintptr_t>(q) * 0x10U);
  q += CL_Gs_WriteReg(0x47U, 0, 0x31001U, 0U, pkt_ptr + static_cast<uintptr_t>(q) * 0x10U);

  const int32_t (*st)[8] = reinterpret_cast<const int32_t (*)[8]>(
      CL_GLOBAL_PTR(int32_t, g_PauseBlurStages_005d6240, 0x005d6240));
  for (int32_t i = 1; i < 5; ++i) {
    const int64_t t0_a = (static_cast<int64_t>(st[0][7]) << 4) | static_cast<int64_t>(st[0][6]);
    const int64_t t0_b = (t0_a << 12) | static_cast<int64_t>(st[0][5] / 64);
    const uint64_t tex0 = static_cast<uint64_t>((t0_b << 14) | static_cast<int64_t>(st[0][0]));
    q += CL_Gs_WriteReg(
        0x06U, 0, static_cast<uint32_t>(tex0), static_cast<uint32_t>(tex0 >> 32),
        pkt_ptr + static_cast<uintptr_t>(q) * 0x10U);

    const uint64_t frame = static_cast<uint64_t>(
        (static_cast<int64_t>(st[i][5] / 64) << 16) | static_cast<int64_t>(st[i][0] >> 5));
    q += CL_Gs_WriteReg(
        0x4cU, 0, static_cast<uint32_t>(frame), static_cast<uint32_t>(frame >> 32),
        pkt_ptr + static_cast<uintptr_t>(q) * 0x10U);

    const int32_t rgba[4] = { 0x80, 0x80, 0x80, 0x80 };
    q += static_cast<int32_t>(CL_Debug_DrawTexturedLine00489e00(
        static_cast<uint32_t>(pkt_ptr + static_cast<uintptr_t>(q) * 0x10U),
        static_cast<float>(st[i][1]) - 0.5f,
        static_cast<float>(st[i][2]) - 0.5f,
        static_cast<float>(st[i][3]) - 0.5f,
        static_cast<float>(st[i][4]) - 0.5f,
        0xffff,
        st[0][1] << 4, st[0][2] << 4, st[0][3] << 4, st[0][4] << 4,
        rgba));
  }
  return q;
}

// 0x004dd480 FUN_004dd480 (CL_FxPause_EmitBlurChain004dd480)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_FxPause_EmitBlurChain004dd480(uintptr_t pkt_ptr, int32_t fade_val) {
  int32_t (*st)[8] = reinterpret_cast<int32_t (*)[8]>(
      CL_GLOBAL_PTR(int32_t, g_PauseBlurStages_005d6240, 0x005d6240));
  const int32_t rt_w = static_cast<int32_t>(CL_GLOBAL_VAR(uint32_t, g_Unk005d6354, 0x005d6354));
  const int32_t rt_h = static_cast<int32_t>(CL_GLOBAL_VAR(uint32_t, g_Unk005d6358, 0x005d6358));
  st[0][3] = rt_w;
  st[0][4] = rt_h;
  st[0][5] = rt_w;

  int32_t q = CL_Gs_WriteReg(0x42U, 0, 0x44U, 0x80U, pkt_ptr);
  q += CL_Gs_WriteReg(0x47U, 0, 0x31001U, 0U, pkt_ptr + static_cast<uintptr_t>(q) * 0x10U);

  if (CL_GLOBAL_VAR(uint32_t, g_CameraNearClampMode, 0x005d635c) == 1U) {
    if (CL_GLOBAL_VAR(int32_t, g_PauseBlurActive_0079e0b0, 0x0079e0b0) != 0) {
      if (CL_GLOBAL_VAR(uint32_t, g_Unk00a5d3b0, 0x00a5d3b0) != 0U) {
        return 0;
      }
    } else {
      q += CL_Gs_WriteReg(0x4cU, 0, 0x40118U, 0U, pkt_ptr + static_cast<uintptr_t>(q) * 0x10U);
      const int32_t col_clear[4] = { 0x80, 0x80, 0x80, 0x80 };
      q += static_cast<int32_t>(CL_Debug_DrawScreenLineZ00489c70(
          static_cast<uint32_t>(pkt_ptr + static_cast<uintptr_t>(q) * 0x10U),
          0.0f, 0.0f, 256.0f, 256.0f, 0xffff, col_clear));
      q += CL_FxPause_DownsampleChain004dd790(pkt_ptr + static_cast<uintptr_t>(q) * 0x10U);

      uint8_t cap[16] = {};
      const int16_t cap_w = 0x100;
      const int16_t cap_h = 0x80;
      const uint32_t cap_dst = cl_ptr32_encode(
          CL_GLOBAL_PTR(uint8_t, g_PauseCaptureBuf_0095d144, 0x0095d144));
      memcpy(cap + 8U, &cap_w, 2U);
      memcpy(cap + 10U, &cap_h, 2U);
      memcpy(cap + 12U, &cap_dst, 4U);
      CL_Fx_CopyCapturedRectToBuf0048c250(cap, 3, 3);
      CL_GLOBAL_VAR(uint32_t, g_Unk00a5d3b0, 0x00a5d3b0) = 0U;
    }
  }

  q += CL_Gs_WriteReg(
      0x4cU, 0, CL_GLOBAL_VAR(uint32_t, g_Unk00ad9f18, 0x00ad9f18), 0U,
      pkt_ptr + static_cast<uintptr_t>(q) * 0x10U);
  q += CL_Gs_WriteReg(0x14U, 0, 0x60U, 0U, pkt_ptr + static_cast<uintptr_t>(q) * 0x10U);
  q += CL_Gs_WriteReg(0x42U, 0, 0x44U, 0x80U, pkt_ptr + static_cast<uintptr_t>(q) * 0x10U);

  const int32_t rgb = static_cast<int32_t>(128.0f - (32.0f - static_cast<float>(fade_val) * 0.25f));
  int32_t alphas[5] = {};
  int32_t cur = fade_val;
  int32_t rem = 0x80;
  for (int32_t k = 0; k < 5; ++k) {
    alphas[k] = (cur >= 0) ? cur : 0;
    if (k + 1 != 4) {
      rem -= cur;
      cur = rem / 2;
    }
  }

  for (int32_t i = 0; i < 5; ++i) {
    const int64_t t0_a = (static_cast<int64_t>(st[i][7]) << 4) | static_cast<int64_t>(st[i][6]);
    const int64_t t0_b = (t0_a << 12) | static_cast<int64_t>(st[i][5] / 64);
    const uint64_t tex0 = static_cast<uint64_t>((t0_b << 14) | static_cast<int64_t>(st[i][0]));
    q += CL_Gs_WriteReg(
        0x06U, 0, static_cast<uint32_t>(tex0), static_cast<uint32_t>(tex0 >> 32),
        pkt_ptr + static_cast<uintptr_t>(q) * 0x10U);
    q += CL_Gs_WriteReg(0x42U, 0, 0x48U, 0x80U, pkt_ptr + static_cast<uintptr_t>(q) * 0x10U);

    const int32_t col[4] = { rgb, rgb, rgb, alphas[i] };
    q += static_cast<int32_t>(CL_Debug_DrawTexturedLine00489e00(
        static_cast<uint32_t>(pkt_ptr + static_cast<uintptr_t>(q) * 0x10U),
        -0.5f, -0.5f, 511.5f, 447.5f, 0xffff,
        st[i][1] << 4, st[i][2] << 4, st[i][3] << 4, st[i][4] << 4,
        col));
  }

  CL_FxPause_EmitPostEnd004dd780(pkt_ptr + static_cast<uintptr_t>(q) * 0x10U);
  return q;
}

// 0x00489930 FUN_00489930 (CL_PauseBlur_Reset00489930)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_PauseBlur_Reset00489930(void) {
  CL_GLOBAL_VAR(int32_t, g_PauseBlurActive_0079e0b0, 0x0079e0b0) = 0;
  CL_GLOBAL_VAR(int32_t, g_PauseBlurFade_0079e0ac, 0x0079e0ac) = 0x80;
}

// 0x00489ae0 FUN_00489ae0 (CL_PauseBlur_ReserveSlot00489ae0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_PauseBlur_ReserveSlot00489ae0(void) {
  CL_NoOp_00405ba0();
  CL_Gs_SetRenderQueueIndex0048bf80(0x4020U);
  const uint32_t idx = CL_GLOBAL_VAR(uint32_t, g_GpuActiveBufIdx, 0x00ad9d30) ^ 1U;
  uint8_t* pool = CL_GLOBAL_PTR(uint8_t, g_RenderCmdPool, 0x007b4188);
  CL_GLOBAL_VAR(uint32_t, g_PauseBlurSlotPtr_0079e0b4, 0x0079e0b4) =
      cl_ptr32_encode(pool + static_cast<size_t>(idx) * 0xc0000U);
}

// 0x00489950 FUN_00489950 (CL_PauseBlur_DrawFrame00489950)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_PauseBlur_DrawFrame00489950(void) {
  if (CL_GLOBAL_VAR(int32_t, g_PauseBlurActive_0079e0b0, 0x0079e0b0) == 0) {
    uint8_t* slot = cl_ptr32_decode<uint8_t>(
        CL_GLOBAL_VAR(uint32_t, g_PauseBlurSlotPtr_0079e0b4, 0x0079e0b4));
    if (slot) {
      const uint32_t fbp = (CL_GLOBAL_VAR(uint32_t, g_Unk00ad0408, 0x00ad0408) & 0x1ffU) << 5;
      const int32_t n = CL_Gs_EmitTexUpload0048bfd0(
          fbp, 0U, 0U, 0x200, 0x80U, reinterpret_cast<uintptr_t>(slot + 0x20U));
      const int32_t n_plus = n + 0x4000;
      memcpy(slot + 0x0cU, &n_plus, 4U);
      memcpy(slot + 0x08U, &n, 4U);
    }
  }
  if (CL_GLOBAL_VAR(uint8_t, g_GameExitRequest, 0x00afc6ba) != 0U &&
      CL_GLOBAL_VAR(int32_t, g_PauseBlurActive_0079e0b0, 0x0079e0b0) == 0) {
    CL_PauseBlur_Reset00489930();
    return;
  }
  CL_NoOp_00405ba0();
  uintptr_t& cmd_ptr = CL_GLOBAL_VAR(uintptr_t, g_RenderCmdPtr, 0x007b4180);
  const uintptr_t base = cmd_ptr + 0x10U;
  int32_t q = CL_Gs_WriteReg(0x3fU, 0, 0U, 0U, base);
  q += CL_FxPause_EmitBlurChain004dd480(
      base + static_cast<uintptr_t>(q) * 0x10U,
      CL_GLOBAL_VAR(int32_t, g_PauseBlurFade_0079e0ac, 0x0079e0ac));
  int32_t fade = CL_GLOBAL_VAR(int32_t, g_PauseBlurFade_0079e0ac, 0x0079e0ac) - 4;
  if (fade < 0) {
    fade = 0;
  }
  CL_GLOBAL_VAR(int32_t, g_PauseBlurFade_0079e0ac, 0x0079e0ac) = fade;
  CL_GLOBAL_VAR(int32_t, g_PauseBlurActive_0079e0b0, 0x0079e0b0) = 1;
  q += static_cast<int32_t>(CL_D3D_PrepareAdditiveRenderState());
  CL_NoOp_00405ba0();
  cmd_ptr = cmd_ptr + static_cast<uintptr_t>(q + 2) * 0x10U;
}

// 0x00489a50 FUN_00489a50 (CL_PauseBlur_FlushAndReset00489a50)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_PauseBlur_FlushAndReset00489a50(void) {
  uint8_t* pool = CL_GLOBAL_PTR(uint8_t, g_RenderCmdPool, 0x007b4188);
  const uint32_t cur_idx = CL_GLOBAL_VAR(uint32_t, g_GpuActiveBufIdx, 0x00ad9d30);
  uint8_t* other_slot = pool + static_cast<size_t>(cur_idx ^ 1U) * 0xc0000U;
  uint8_t* saved_slot = cl_ptr32_decode<uint8_t>(
      CL_GLOBAL_VAR(uint32_t, g_PauseBlurSlotPtr_0079e0b4, 0x0079e0b4));
  if (saved_slot == other_slot) {
    int32_t qw_cnt = 0;
    memcpy(&qw_cnt, saved_slot + 0x0cU, 4U);
    const int32_t total = qw_cnt + 2;
    if (total > 0) {
      uint8_t* dst_slot = pool + static_cast<size_t>(cur_idx) * 0xc0000U;
      memcpy(dst_slot, saved_slot, static_cast<size_t>(total) * 0x10U);
    }
    CL_GLOBAL_VAR(uint32_t, g_PauseBlurSlotPtr_0079e0b4, 0x0079e0b4) =
        cl_ptr32_encode(pool + static_cast<size_t>(cur_idx) * 0xc0000U);
  }
  CL_PauseBlur_DrawFrame00489950();
  CL_ResetRenderQueueIndex();
}

// 0x00422270 FUN_00422270 (CL_Combat_CheckPauseTrigger00422270)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Combat_CheckPauseTrigger00422270(void) {
  const uint8_t* p0 = reinterpret_cast<const uint8_t*>(
      CL_GLOBAL_PTR(uint32_t, g_Player0Buf, 0x00ad9f28));
  int16_t p0_hp = 0;
  memcpy(&p0_hp, p0 + 0x1e0cU, 2U);
  if (p0_hp <= 0) {
    return;
  }
  const uint32_t trig = CL_GLOBAL_PTR(uint32_t, g_PadBtnTrigArr, 0x00ad9cf8)[0];
  if ((trig & 0x0800U) != 0U ||
      CL_GLOBAL_VAR(uint8_t, g_CombatPadFlag555c, 0x0067555c) == 1U) {
    CL_GLOBAL_VAR(uint8_t, g_FadeReqType, 0x00ad0400) = 1U;
    CL_GLOBAL_VAR(uint32_t, g_PauseMenuMode_00675560, 0x00675560) = 0U;
    CL_GLOBAL_VAR(uint32_t, g_PauseMenuDelay_00675564, 0x00675564) = 3U;
    return;
  }
  if ((trig & 0x0100U) != 0U ||
      CL_GLOBAL_VAR(uint8_t, g_CombatPadFlag555d, 0x0067555d) == 1U) {
    CL_GLOBAL_VAR(uint8_t, g_FadeReqType, 0x00ad0400) = 1U;
    CL_GLOBAL_VAR(uint32_t, g_PauseMenuMode_00675560, 0x00675560) = 1U;
    CL_GLOBAL_VAR(uint32_t, g_PauseMenuDelay_00675564, 0x00675564) = 3U;
  }
}

// 0x004222e0 FUN_004222e0 (CL_Combat_PauseScreenTick004222e0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Combat_PauseScreenTick004222e0(void) {
  CL_GLOBAL_VAR(int32_t, g_InputActivePort, 0x00678a44) = 0;
  uint32_t& delay = CL_GLOBAL_VAR(uint32_t, g_PauseMenuDelay_00675564, 0x00675564);
  const uint8_t* mc = reinterpret_cast<const uint8_t*>(
      CL_GLOBAL_PTR(uint32_t, g_MissionConfigWork, 0x00ad9b30));
  uint8_t* p0_base = reinterpret_cast<uint8_t*>(
      CL_GLOBAL_PTR(uint32_t, g_Player0Buf, 0x00ad9f28));

  if (delay != 0U) {
    --delay;
    if (delay == 0U) {
      const uint32_t mode = CL_GLOBAL_VAR(uint32_t, g_PauseMenuMode_00675560, 0x00675560);
      if (mode == 0U) {
        CL_Inter_InitContext00407dd0(2U, 0U);
      } else if (mode == 1U) {
        CL_Inter_InitContext00407dd0(2U, 1U);
      }
    }
    uint8_t* p_hud = p0_base;
    if (mc[0x0dU] != 0U) {
      p_hud += static_cast<size_t>(CL_GLOBAL_VAR(uint8_t, g_CoopSlotFlag_00afa7cc, 0x00afa7cc)) * 0x2108U;
    }
    CL_Hud_Update0040efc0(p_hud);
    CL_Hud_Draw();
    return;
  }

  const uint32_t dir = CL_Title_PollController(0);
  CL_GLOBAL_PTR(uint32_t, g_PadBtnRepeatArr, 0x00ad9cf0)[0] |= dir;
  CL_Combat_PauseTick();
  const int32_t res = static_cast<int32_t>(CL_Inter_TickMain00407e70());
  uint8_t* p_hud = p0_base;
  if (mc[0x0dU] != 0U) {
    p_hud += static_cast<size_t>(CL_GLOBAL_VAR(uint8_t, g_CoopSlotFlag_00afa7cc, 0x00afa7cc)) * 0x2108U;
  }
  CL_Hud_Update0040efc0(p_hud);
  CL_Hud_Draw();

  switch (res) {
    case 1:
      CL_Bgm_StopThunk();
      cl_plat_sleep_ms(2000U);
      CL_Task_YieldSwitch(
          reinterpret_cast<uintptr_t>(&CL_Title_Tick),
          reinterpret_cast<uintptr_t>(&CL_Title_Enter),
          reinterpret_cast<uintptr_t>(&CL_Title_Exit));
      CL_GLOBAL_VAR(uint8_t, g_FadeReqType, 0x00ad0400) = 0U;
      CL_Sound_ResetAllVols00480ca0();
      CL_Ui_FreeTex00675568();
      break;
    case 2:
      CL_NoOp_00405ba0();
      CL_Bgm_StopThunk();
      cl_plat_sleep_ms(2000U);
      CL_Stage_RetryWithPenalty00420ff0(0);
      CL_GLOBAL_VAR(uint8_t, g_FadeReqType, 0x00ad0400) = 0U;
      CL_Sound_ResetAllVols00480ca0();
      CL_Ui_FreeTex00675568();
      break;
    case 3:
    case 4:
      CL_GLOBAL_VAR(uint8_t, g_FadeReqType, 0x00ad0400) = 0U;
      CL_Sound_ResetAllVols00480ca0();
      CL_Ui_FreeTex00675568();
      break;
    default:
      if (CL_GLOBAL_VAR(uint8_t, g_FadeReqType, 0x00ad0400) == 0U) {
        CL_Sound_ResetAllVols00480ca0();
        CL_Ui_FreeTex00675568();
      }
      break;
  }
}

} // namespace cl_decomp
