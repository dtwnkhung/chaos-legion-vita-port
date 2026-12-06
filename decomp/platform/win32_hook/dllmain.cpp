#if defined(CL_REFERENCE_TRACE_ONLY)
#include "cl_trace.h"
#include "cl_types.h"
#include "hook_engine.h"
#include <windows.h>
#include <cstdio>
#include <cstdarg>
#include <cstdlib>
namespace cl_decomp {
void cl_plat_log(const char* fmt, ...) {
  char text[1024]; va_list ap; va_start(ap,fmt);
  vsnprintf(text,sizeof(text),fmt,ap); va_end(ap);
  cl_hook::hook_log("%s",text);
}
}
namespace {
HMODULE reference_dinput = nullptr;
// 0x00422170 reference wrapper; only instrumentation surrounds original code.
void CL_CDECL reference_combat() {
  cl_decomp::CL_TraceBeginFrame();
  cl_hook::hook_begin_orig_call(0x00422170U);
  reinterpret_cast<void (CL_CDECL*)()>(0x00422170U)();
  cl_hook::hook_end_orig_call(0x00422170U);
  cl_decomp::CL_TraceEndFrame();
}
}
extern "C" HRESULT WINAPI CL_DirectInput8Create(HINSTANCE h, DWORD version, const void* iid, void** out, void* outer) {
  if (!reference_dinput) {
    char dir[MAX_PATH], path[MAX_PATH+32];
    GetSystemDirectoryA(dir,MAX_PATH);
    snprintf(path,sizeof(path),"%s\\dinput8.dll",dir);
    reference_dinput=LoadLibraryA(path);
  }
  if (!reference_dinput) return E_FAIL;
  using Create = HRESULT (WINAPI*)(HINSTANCE,DWORD,const void*,void**,void*);
  const auto fn=reinterpret_cast<Create>(GetProcAddress(reference_dinput,"DirectInput8Create"));
  return fn ? fn(h,version,iid,out,outer) : E_FAIL;
}
BOOL WINAPI DllMain(HINSTANCE module,DWORD reason,LPVOID) {
  if (reason == DLL_PROCESS_ATTACH) {
    DisableThreadLibraryCalls(module);
    cl_hook::hook_init(module);
    cl_hook::hook_register(0x00422170U,"reference_combat",reinterpret_cast<void*>(&reference_combat),nullptr);
    cl_hook::hook_apply_all();
  } else if (reason == DLL_PROCESS_DETACH) {
    cl_decomp::CL_TraceClose(); cl_hook::hook_shutdown();
    if (reference_dinput) FreeLibrary(reference_dinput);
  }
  return TRUE;
}
#else
#include "cl_types.h"
#include "hook_engine.h"
#include "cl_trace.h"
#include <cstdlib>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <windows.h>

// Forward-declare decompiled functions
namespace cl_decomp {
extern "C" int32_t  CL_CDECL CL_GetD3DFormatBitDepth(int32_t d3d_format);
extern "C" void     CL_CDECL CL_ResetStartupError(uintptr_t hwnd);
extern "C" void     CL_CDECL CL_ShowStartupError(void);
extern "C" uint8_t  CL_CDECL CL_AcquireSingleInstanceMutex(const char* name);
extern "C" void     CL_CDECL CL_ReleaseSingleInstanceMutex(void);
extern "C" uint32_t CL_CDECL CL_TimerStub(void);
extern "C" uint32_t CL_CDECL CL_SaveCheckStub(void);
extern "C" void     CL_CDECL CL_CopyLabelById(char* dst, int32_t id);

extern "C" uint32_t CL_CDECL CL_GetFileSize(const char* path);
extern "C" void*    CL_CDECL CL_CreateWriteFile(const char* path);
extern "C" uint8_t  CL_CDECL CL_WriteFileExact(void* handle, const void* buf, uint32_t bytes);
extern "C" void     CL_CDECL CL_CloseFileHandle(void* handle);
extern "C" uint32_t CL_CDECL CL_ReadEntireFile(const char* path, void* dst_buf);
extern "C" uint8_t  CL_CDECL CL_ValidateStaticBufferFit(uintptr_t dst_addr, uint32_t size);
extern "C" uint8_t  CL_CDECL CL_HasPrologueMovie(void);
extern "C" uint32_t CL_CDECL CL_VfsGetFileSize(const char* path);
extern "C" int32_t  CL_CDECL CL_VfsReadFile(const char* path, void* dst_buf);

extern "C" void     CL_CDECL CL_PostQuitIfNoError(void);
extern "C" void     CL_CDECL CL_RecordStartupError(const char* title, const char* msg);
extern "C" void     CL_CDECL CL_SetStartupError(const char* title, const char* msg);
extern "C" void     CL_CDECL CL_ReportFileError(const char* title, const char* path);
extern "C" int32_t  CL_CDECL CL_QueryCleanBoot(void);
extern "C" void     CL_CDECL CL_ShowCursorOnce(void);
extern "C" uint32_t CL_THISCALL CL_MainFw_MemberGetWindowed(void* self);
extern "C" uint8_t  CL_THISCALL CL_MainFw_MemberGetActiveFlag(void* self);
extern "C" uint32_t CL_THISCALL CL_MainFw_MemberGetWidth(void* self);
extern "C" uint32_t CL_THISCALL CL_MainFw_MemberGetHeight(void* self);
extern "C" uintptr_t CL_THISCALL CL_MainFw_MemberGetAdapterInfo(void* self);
extern "C" uint32_t CL_CDECL CL_MainFw_GetWindowed(void);
extern "C" uint8_t  CL_CDECL CL_MainFw_GetActiveFlag(void);
extern "C" uint32_t CL_CDECL CL_MainFw_GetWidth(void);
extern "C" uint32_t CL_CDECL CL_MainFw_GetHeight(void);
extern "C" uintptr_t CL_CDECL CL_MainFw_GetAdapterInfo(void);
extern "C" int32_t  CL_CDECL CL_MainFw_GetBackBufferBitDepth(void);
extern "C" void     CL_CDECL CL_DestroySubFrameworkSlot1(void);
extern "C" void     CL_CDECL CL_DestroySubFrameworkSlot(int32_t slot);
extern "C" uint8_t  CL_CDECL CL_CreateSubFrameworkSlot(int32_t slot);
extern "C" uint8_t  CL_CDECL Init_CL_MainFrameWork(void);
extern "C" uint8_t  CL_CDECL CL_MediaCheck(void);
extern "C" int32_t  CL_STDCALL CL_WinMain(void* hInstance, void* hPrevInstance, char* lpCmdLine, int32_t nCmdShow);

extern "C" float    CL_STDCALL DXUtil_Timer(int32_t command);
extern "C" void     CL_THISCALL MT_MAIN_FRAMEWORK_ResetFlags(void* self);
extern "C" int32_t  CL_THISCALL CL_SceneWrapper_End(void* self);
extern "C" uint32_t CL_CDECL CL_SubFramework0_Tick(void);
extern "C" int32_t  CL_THISCALL MT_MAIN_FRAMEWORK_FrameMove(void* self);
extern "C" int32_t  CL_THISCALL MT_MAIN_FRAMEWORK_Render(void* self);
extern "C" int32_t  CL_THISCALL MT_MAIN_FRAMEWORK_PostDeviceFrameworkInit(void* self, void* hInstance);
extern "C" void     CL_THISCALL MT_MAIN_FRAMEWORK_FinalCleanup(void* self);
extern "C" int32_t  CL_THISCALL CD3DApplication_Render3DEnvironment(void* self);
extern "C" uint32_t CL_THISCALL CD3DApplication_Run(void* self);

extern "C" uint8_t  CL_THISCALL CLFile_Open(void* self, const char* path, uint32_t access);
extern "C" uint8_t  CL_THISCALL CLFile_CreateNew(void* self, const char* path);
extern "C" uint8_t  CL_THISCALL CLFile_OpenReadWriteOrCreate(void* self, const char* path);
extern "C" void     CL_THISCALL CLFile_Close(void* self);
extern "C" uint8_t  CL_THISCALL CLFile_Write(void* self, const void* buf, uint32_t size, uint8_t log_type);
extern "C" uint8_t  CL_THISCALL CLFile_Read(void* self, void* buf, uint32_t size);
extern "C" void     CL_CDECL CL_ApplyInputBindings(const void* conf_buf);
extern "C" uint8_t  CL_CDECL CL_WriteUDConf2File(const char* path, const void* conf_buf, uint8_t is_gamepad, uint32_t dev_type);
extern "C" uint8_t  CL_CDECL CL_ReadUDConf2File(const char* path, void* conf_buf, uint8_t* out_gamepad, int32_t* out_dev_type);
extern "C" void     CL_CDECL CL_PopulateKeyLabels(void);
extern "C" void     CL_CDECL CL_LoadOrInitUDConf2(void);
extern "C" uint32_t CL_CDECL CL_LoadConfigTxt(void);
extern "C" void     CL_CDECL CL_PauseGameLoop(void);
extern "C" void     CL_CDECL CL_ResumeGameLoop(void);
extern "C" void     CL_CDECL CL_MainGameTick(void);

extern "C" void     CL_THISCALL CL_InputMgr_ResetDevices(void* self);
extern "C" void     CL_THISCALL CL_PadEnumStorage_Zero(void* self);
extern "C" void     CL_THISCALL CL_InputMgr_EnsureDeviceStorage(void* self);
extern "C" void     CL_THISCALL CL_InputMgr_ReleaseAll(void* self);
extern "C" void*    CL_THISCALL CL_InputMgr_Ctor(void* self);
extern "C" void     CL_THISCALL CL_InputMgr_Dtor(void* self);
extern "C" void     CL_THISCALL CL_InputMgr_PollDevices(void* self);
extern "C" uint8_t  CL_THISCALL CL_InputMgr_Init(void* self, uint32_t hwnd, uint32_t flags, const char* map_name);
extern "C" void     CL_CDECL CL_Pad_ClearWork(void);
extern "C" void     CL_CDECL CL_Pad_SetSubState(void* pad_ptr, int32_t mode);
extern "C" int32_t  CL_CDECL CL_Pad_CalcStickAngle(int32_t port, int32_t stick_idx);
extern "C" void     CL_CDECL CL_Pad_BuildPacket(uint32_t port, uint32_t slot, uint8_t* out_pkt);
extern "C" void     CL_CDECL CL_Pad_InitPort(int32_t port, int32_t slot);
extern "C" void     CL_CDECL CL_PadSys_Init(void);
extern "C" int32_t  CL_CDECL CL_Pad_StateMachine(void* pad_ptr);

extern "C" void     CL_THISCALL CL_SceneWrapper_ClearRenderTargets(void* self);
extern "C" uint32_t CL_THISCALL CL_SceneWrapper_Init(void* self);
extern "C" int32_t  CL_THISCALL CL_SceneWrapper_Begin(void* self);
extern "C" int32_t  CL_THISCALL CL_SceneWrapper_BeginScene(void* self);
extern "C" int32_t  CL_THISCALL CL_SceneWrapper_EndScene(void* self);
extern "C" int32_t  CL_CDECL CL_BeginFrameD3D(void);

// M2.6b Scene Render, Anim Curve & Skeletal Keyframe Engine
extern "C" float    CL_CDECL CL_AnimCurve_EvalFloat(void* curve_ptr, float time);
extern "C" float    CL_CDECL CL_AnimCurve_EvalIntTime(void* curve_ptr, int32_t time_i);
extern "C" float    CL_CDECL CL_AnimCurve_Eval(void* curve_ptr, uint32_t time_f32_bits);
extern "C" void     CL_CDECL CL_AnimCurve_HermiteBasis(float t, float* h00, float* h01, float* h10, float* h11);
extern "C" void     CL_CDECL CL_MatAnim_InitColor(void* out_state, uint32_t r_bits, uint32_t g_bits, uint32_t b_bits, uint32_t a_bits);
extern "C" void     CL_CDECL CL_Material_StepTexAnimFrame(void* tex_entry, int32_t frame_offset);
extern "C" void     CL_CDECL CL_Anim_EvalScalar(void* chan_ptr, void* curves_base, uint32_t time_bits);
extern "C" void     CL_CDECL CL_Anim_EvalVec3(void* chan_ptr, void* curves_base, uint32_t time_bits);
extern "C" void     CL_CDECL CL_Scene_UpdateMaterialAnim(void* dst_mat_anim, void* mats_base, int32_t n_mats, void* curves_base, const uint32_t* mat_times);
extern "C" uint32_t CL_CDECL CL_SceneMeshObj_IsVisible(const void* mesh_obj);
extern "C" void     CL_CDECL CL_SceneMeshObj_ClearDraws(void* mesh_obj);
extern "C" void     CL_CDECL CL_Scene_ClearRenderFlags(void* scene_model);
extern "C" uint32_t CL_CDECL CL_SceneMeshObj_CullAABB(void* mesh_obj, const void* tmpl_ptr, uint32_t* out_fog_mode);
extern "C" int32_t  CL_CDECL CL_SceneMeshObj_GatherBlendTracks(const void* mesh_obj, uint32_t* out_track_ptrs32, float* out_weights);
extern "C" int32_t  CL_CDECL CL_SceneMeshObj_BuildBonePalette(const void* mesh_obj, uint32_t* out_palette_ptr32);
extern "C" void     CL_CDECL CL_SceneMeshObj_Render(void* mesh_obj);
extern "C" void     CL_CDECL CL_Scene_RenderModel(void* scene_model);
extern "C" int32_t  CL_CDECL CL_Cpc_BuildSkeletonNodes(uint32_t* bone_ptr32_arr, const void* skel_hdr);
extern "C" void*    CL_CDECL CL_BoneNode_Alloc(void);
extern "C" void*    CL_CDECL CL_Cpc_FindKeyframe(void* cur_kf, float time_f, const uint32_t* kf_hdr32, int32_t ch);
extern "C" void     CL_CDECL CL_Skeleton_ResetAll(uint32_t* skel_block);
extern "C" uint32_t CL_CDECL CL_Cpc_SetMotionClip(void* actor_obj, uint32_t motion_id);
extern "C" uint32_t CL_CDECL CL_Cpc_StepMotionTime(void* actor_obj, uint8_t layer, float delta, int8_t mode);
extern "C" uint32_t CL_CDECL CL_Cpc_EvalTrackPose(void* actor_obj);
extern "C" void     CL_CDECL CL_Cpc_EvalAllKeyframes(uint32_t* skel_block);
extern "C" uint8_t  CL_CDECL CL_Cpc_EvalTrackQuaternion(void* actor_obj, uint32_t layer);
extern "C" uint8_t  CL_CDECL CL_Cpc_EvalTrackEuler(void* actor_obj, uint32_t layer);
extern "C" void     CL_CDECL CL_Cpc_AdvanceMotionBlend(void* actor_obj);
extern "C" uint32_t CL_CDECL CL_Cpc_ApplyRootPose(void* actor_obj);
extern "C" void     CL_CDECL CL_Cpc_ComputeRootWorldMatrix(void* actor_obj);
extern "C" void     CL_CDECL CL_Mat4_Copy(void* dst, const void* src);
extern "C" void     CL_CDECL CL_Mat4_MulRev(float* out, const float* a, const float* b);
extern "C" void     CL_CDECL CL_Vec3_Sub(float* out, const float* a, const float* b);
extern "C" void     CL_CDECL CL_Vec3_TransformPoint4x3(float* out, const float* m, const float* v);
extern "C" void     CL_CDECL CL_Vec3_Clamp(float* out, const float* v, float lo, float hi);
extern "C" void     CL_CDECL CL_Vec4_Copy(void* dst, const void* src);
extern "C" void     CL_CDECL CL_Vec4_Add(float* out, const float* a, const float* b);
extern "C" void     CL_CDECL CL_Vec4_Sub(float* out, const float* a, const float* b);
extern "C" void     CL_CDECL CL_Vec4_Mul(float* out, const float* a, const float* b);
extern "C" void     CL_CDECL CL_Vec4_Scale(float* out, const float* v, float scale);
extern "C" void     CL_CDECL CL_D3D_LightEnable(int32_t idx, uint32_t enabled);
extern "C" int32_t  CL_CDECL CL_EndFrameD3D(void);
extern "C" int32_t  CL_THISCALL CD3DApplication_Create(void* self, void* hInstance);
extern "C" void     CL_CDECL CL_TaskSys_ResetAll(void);
extern "C" void     CL_CDECL CL_TaskSys_DestroyAll(void);
extern "C" void     CL_CDECL CL_TaskSys_DispatchReady(void);
extern "C" void     CL_CDECL CL_Task_StartSlot(int32_t slot_idx, uintptr_t tick_fn, uintptr_t enter_fn, uintptr_t exit_fn);
extern "C" void     CL_CDECL CL_Task_Yield(int16_t delay_frames);
extern "C" void     CL_CDECL CL_Task_YieldSwitch(uintptr_t tick_fn, uintptr_t enter_fn, uintptr_t exit_fn);
extern "C" void     CL_CDECL CL_TaskSys_TickTimers(void);
extern "C" void     CL_CDECL CL_NoOpLog(void);
extern "C" void     CL_CDECL CL_ClearTransientFlags(void);
extern "C" void     CL_CDECL CL_PostTickCopyAndClear(void);
extern "C" void     CL_CDECL CL_ToggleFrameBufferIdx(void);
extern "C" void     CL_CDECL CL_RotateRenderSlotIndices(void);
extern "C" uint32_t* CL_CDECL CL_GetDrawQueue0(int32_t buf_idx, int32_t q_idx);
extern "C" uint32_t* CL_CDECL CL_GetDrawQueue1(int32_t buf_idx, int32_t flag);
extern "C" uint32_t* CL_CDECL CL_GetDrawQueue2(int32_t buf_idx, int32_t flag);
extern "C" void     CL_CDECL CL_ResetGpuSlotFlag(void);
extern "C" uint32_t CL_CDECL CL_ResetDrawQueuesBack(void);
extern "C" void     CL_CDECL CL_SelectRenderCmdPtr(void);
extern "C" void     CL_CDECL CL_ClearDrawQueuesFront(void);
extern "C" void     CL_CDECL CL_ResetDrawLists(void);
extern "C" void     CL_CDECL CL_CaptureOrDrawTransitionQuad(void);
extern "C" uint32_t CL_CDECL CL_EndFrameSyncStub(void);
extern "C" void     CL_CDECL CL_ClearFadeState(void);
extern "C" void     CL_CDECL CL_ResetRenderQueueIndex(void);
extern "C" void     CL_CDECL CL_ClearPerfCounters(void);
extern "C" void     CL_CDECL CL_ClearVfsEntries(void);
extern "C" void     CL_CDECL CL_FreeStaticArena(void);
extern "C" uint32_t CL_CDECL CL_AllocStaticArena(void);
extern "C" void     CL_CDECL CL_DetectLanguage(void);
extern "C" uint8_t  CL_CDECL CL_AppStartInit(void);
extern "C" void     CL_CDECL CL_AppStartShutdown(void);
extern "C" uint32_t CL_CDECL CL_MainGameInit(void);
extern "C" void     CL_CDECL CL_MainGameShutdown(void);
extern "C" void     CL_CDECL CL_GameLoop_WaitAndPresent(void);
extern "C" uint32_t CL_CDECL CL_Rand16(void);
extern "C" void     CL_CDECL CL_Save_UpdateChecksum(void);
extern "C" bool     CL_CDECL CL_Save_VerifyChecksum(void);
extern "C" uint32_t CL_CDECL CL_Iht_FormatPath(int32_t iht_id);
extern "C" void     CL_CDECL CL_List_Append(uint32_t* head32, void* node);
extern "C" void     CL_CDECL CL_List_Unlink(void* node);
extern "C" void     CL_CDECL CL_Vec3_Copy(uint32_t* dst, const uint32_t* src);
extern "C" int32_t  CL_CDECL CL_Cpc_FindBoneById(const void* model_ptr, int32_t bone_id, int32_t start_idx);
extern "C" void     CL_CDECL CL_Cpc_RelocatePointers(void* cpc_buf);
extern "C" void*    CL_CDECL CL_Cpc_RelocatePointersAlt(void* cpc_buf);
extern "C" uint32_t CL_CDECL CL_Cpc_InitFromMem(void** out_ptr, void* cpc_buf);
extern "C" uint32_t CL_CDECL CL_Cpc_InitAltFromMem(void** out_ptr, void* cpc_buf);
extern "C" void     CL_CDECL CL_Stage_SelectSlot(int32_t slot_idx);
extern "C" void     CL_CDECL CL_Stage_ResetWork(void);
extern "C" uintptr_t* CL_CDECL CL_Stage_UnpackTileHeader(int32_t tile_id);
extern "C" uint32_t CL_CDECL CL_Stage_SetupTileSlot(void* tile_ptr, int32_t tile_id);
extern "C" float* CL_STDCALL CL_Mat4_Mul(float* out, const float* a, const float* b);
extern "C" float* CL_STDCALL CL_Mat4_RotX(float* out, float angle);
extern "C" float* CL_STDCALL CL_Mat4_RotY(float* out, float angle);
extern "C" float* CL_STDCALL CL_Mat4_RotZ(float* out, float angle);
extern "C" void CL_CDECL CL_Mat4_MulRotZ(float* out, const float* in, float angle);
extern "C" void CL_CDECL CL_Mat4_MulRotX(float* out, const float* in, float angle);
extern "C" void CL_CDECL CL_Mat4_MulRotY(float* out, const float* in, float angle);
extern "C" void CL_CDECL CL_Mat4_FromEulerYXZ(float* out, const float* euler_xyz);
extern "C" uint8_t CL_CDECL CL_Stage_LoadGcsAndInit(int32_t stage_idx);
extern "C" uint32_t CL_CDECL CL_Stage_LoadAndInitBounds(int32_t stage_idx);
extern "C" uint32_t CL_CDECL CL_TexData_InitAndLoadMem(void* tex_data, const void* mem_ptr, uint32_t mem_size, uint32_t tag0, uint32_t tag1, uint32_t flags, uint32_t mip_param);
extern "C" uint32_t CL_CDECL CL_TexEntry_AllocMem(void* node_ptr, const void* mem_ptr, uint32_t mem_size, uint32_t tag0, uint32_t tag1, uint32_t flags, uint32_t mip_param);
extern "C" void* CL_CDECL CL_TexCache_FindOrCreateMem(const void* mem_ptr, uint32_t mem_size, uint32_t tag0, uint32_t tag1, uint32_t flags, uint32_t mip_param);
extern "C" void CL_CDECL CL_Pac_Relocate(void* pac_buf);
extern "C" uint32_t CL_CDECL CL_StageTex_CreatePair(void* scene_node, const void* mem_ptr, uint32_t mem_size, int32_t use_bump, uint32_t mip_param);
extern "C" uint32_t CL_CDECL CL_StageTex_CreateBumpOnly(void* scene_node, const void* mem_ptr, uint32_t mem_size, int32_t use_bump, uint32_t mip_param);
extern "C" void CL_CDECL CL_StageTex_ReleasePair(void* scene_node);
extern "C" void* CL_CDECL CL_Scene_Malloc(uint32_t size);
extern "C" void CL_CDECL CL_List_Remove(uint32_t* head32, void* node);
extern "C" void CL_CDECL CL_Mat4_Identity(float* out);
extern "C" float* CL_CDECL CL_Mat4_Transpose(float* out, const float* in);
extern "C" void CL_CDECL CL_Vec3_Add(float* out, const float* a, const float* b);
extern "C" void CL_CDECL CL_Vec3_Cross(float* out, const float* a, const float* b);
extern "C" float CL_CDECL CL_Vec3_Dot(const float* a, const float* b);
extern "C" float* CL_CDECL CL_Vec3_Normalize(float* out, const float* in);
extern "C" void CL_CDECL CL_Vec3_Scale(float* out, const float* in, float scale);
extern "C" void CL_CDECL CL_Mat4_LookAtDir(float* out, const float* dir, const float* up);
extern "C" void CL_CDECL CL_Scene_SetViewport(uint32_t mode, float aspect);
extern "C" void CL_CDECL CL_SceneNode_Link(void* node_ptr);
extern "C" void CL_CDECL CL_SceneNode_Unlink(void* node_ptr);
extern "C" void CL_CDECL CL_SceneCam_SetActive(void* cam_ptr);
extern "C" void CL_CDECL CL_SceneNode_Init(void* node_ptr, void* parent_ptr);
extern "C" void CL_CDECL CL_SceneNode_Attach(void* node_ptr, void* parent_ptr);
extern "C" uint32_t CL_CDECL CL_SceneModel_AddRefLink(void* model_ptr, void* target_ptr, uint32_t kind);
extern "C" uint32_t CL_CDECL CL_SceneAnimObj_Init(void* anim_ptr, void* model_ptr);
extern "C" void CL_CDECL CL_Material_FormatTexAnimName(void* mat_ptr, int32_t frame_offset);
extern "C" uint32_t CL_CDECL CL_SceneLight_Init(void* light_ptr, uint32_t light_arg);
extern "C" uint32_t CL_CDECL CL_Material_Init(void* mat_ptr, void* owner_ptr);
extern "C" uint32_t CL_CDECL CL_Material_Alloc(void** out_mat, void* owner_ptr);
extern "C" uint32_t CL_CDECL CL_MeshGroup_AllocPrims(void* dst_group, const void* src_group);
extern "C" uint32_t CL_CDECL CL_MeshGroup_BuildFromTemplate(void* dst_obj, const void* tmpl_obj);
extern "C" uint32_t CL_CDECL CL_Shader_UsingFixedFunc(void);
extern "C" int32_t  CL_CDECL CL_Shader_MaxFixedMatrices(void);
extern "C" uint32_t CL_CDECL CL_Fvf_GetTexCoordFormat(uint32_t fvf, uint32_t slot);
extern "C" int32_t  CL_CDECL CL_Fvf_GetVertexSize(uint32_t fvf);
extern "C" void*    CL_CDECL CL_Fvf_GetFieldPtr(const void* vert, uint32_t fvf, uint32_t query_flag);
extern "C" void*    CL_CDECL CL_Fvf_GetNormalPtr(const void* vert, uint32_t fvf);
extern "C" void*    CL_CDECL CL_Fvf_GetTexCoordPtr(const void* vert, uint32_t fvf, int32_t slot);
extern "C" void     CL_CDECL CL_Vert_PackPosAndWeights(void* dst_vert, uint32_t dst_fvf, const void* src_vert, uint32_t src_fvf);
extern "C" uint32_t CL_CDECL CL_MeshPrim_CreateBuffers(void* prim_ptr, int32_t force_static);
extern "C" uint32_t CL_CDECL CL_SceneMeshObj_CreateAllBuffers(void* mesh_obj_ptr);
extern "C" uint32_t CL_CDECL CL_Cpc_BuildAllMeshGroups(void* model_ptr);
extern "C" uint32_t CL_CDECL CL_Cpc_UploadAllMeshBuffers(void* model_ptr);
extern "C" uint32_t CL_CDECL CL_Cpc_BuildSceneModel(void* model_ptr, void* tmpl_ptr);
extern "C" uint32_t CL_CDECL CL_MeshTemplate_Init(void* tmpl_obj, void* cpc_buf, int32_t mode);
extern "C" uint32_t CL_CDECL CL_SceneModel_AllocTemplate(void** out_obj, void* cpc_buf);
extern "C" uint32_t CL_CDECL CL_SceneObj_AllocTyped(void** out_obj, void* arg, uint32_t kind, uint32_t elem_size, uint32_t elem_count);
extern "C" uint32_t CL_CDECL CL_SceneModel_CreateAndAttach(void* obj_ptr, void* cpc0, void* cpc1, void* cpc2, void* cpc3, int32_t anim_idx, uint16_t slot_tag);
extern "C" void     CL_CDECL CL_StageTile_InitTileMesh(void* obj_ptr, void* mesh_ptr, int32_t col, int32_t row);
extern "C" uint32_t CL_CDECL CL_Stage_LoadPacMeshes(void* stage_ptr, int32_t stage_idx);
extern "C" uint32_t CL_CDECL CL_D3D_DrawType1Verts(int32_t count, const void* verts);
extern "C" uint32_t CL_CDECL CL_D3D_DrawType2Verts(int32_t count, const void* verts);
extern "C" uint32_t CL_CDECL CL_D3D_SetVertexShader(uint32_t shader_handle);
extern "C" void     CL_CDECL CL_D3D_UpdateTexCoordStream(void* dst_base, uint32_t dst_fvf, uint32_t dst_stride, const void* src_base, uint32_t src_fvf, uint32_t src_stride, int32_t vert_count, uint32_t dst_coord_idx, uint32_t src_coord_idx);
extern "C" void     CL_CDECL CL_D3D_UpdateBumpTangentStream(void* dst_base, uint32_t dst_fvf, uint32_t dst_stride, const void* src_base, uint32_t src_fvf, uint32_t src_stride, int32_t vert_count, uint32_t dst_coord_idx);
extern "C" void     CL_CDECL CL_D3D_ApplyStageClampModes(const void* mat_ent, uint32_t stage);
extern "C" uint32_t CL_CDECL CL_D3D_DrawMeshEnvPass(void* mesh_prim, const void* src_mesh, const void* mat_ent, const float* light_mat_colors, void* tex2, const float* light_dir, const float* cam_dir, const float* c9_color, uint32_t has_spec, int32_t shader_idx);
extern "C" uint32_t CL_CDECL CL_D3D_DrawMeshBumpPass(void* mesh_prim, const void* src_mesh, const void* mat_arr, int32_t mat_idx, const float* light_mat_colors, void* tex0, void* tex2, const float* light_dir, const float* cam_dir, const float* c9_color, uint32_t has_spec, int32_t shader_idx);
extern "C" uint32_t CL_CDECL CL_D3D_DrawMeshBasicPass(void* mesh_prim, const void* mat_ent, const float* light_dir, const float* light_col, const void* unused_4, uint32_t has_spec, int32_t shader_idx);
extern "C" int32_t  CL_CDECL CL_D3D_CompileShaderMem(void* dev, const char* src, uint32_t* out_handle, int32_t shader_type, const uint32_t* decl);
extern "C" int32_t  CL_CDECL CL_D3D_CompileShaderFile(void* dev, const char* filename, uint32_t* out_handle, int32_t shader_type, const uint32_t* decl);
extern "C" void     CL_CDECL CL_D3D_InitShaders(void);
extern "C" void     CL_CDECL CL_D3D_ClearFogVertexShaderConst(void);
extern "C" void     CL_CDECL CL_Mat4_InvRigid(float* out, const float* m);
extern "C" float    CL_CDECL CL_Vec3_Length(const float* v);
extern "C" void     CL_CDECL CL_D3D_SoftwareSkinAndXform(void* dst_vb, uint32_t dst_fvf, uint32_t dst_stride, const void* src_vb, uint32_t src_fvf, uint32_t src_stride, int32_t n_verts, const float* bone_mats, const uint16_t* idx_map, const uint32_t* blend_tracks, const float* blend_weights, int32_t n_blends, uint32_t tangent_flag);
extern "C" void     CL_CDECL CL_D3D_WriteShadowMeshVerts(void* dst_vb, uint32_t dst_fvf, uint32_t dst_stride, const void* src_vb, uint32_t src_fvf, uint32_t src_stride, int32_t n_verts);
extern "C" void     CL_CDECL CL_D3D_UpdateSkinTangentStream(void* dst_vb, uint32_t dst_fvf, uint32_t dst_stride, const void* src_vb, uint32_t src_fvf, uint32_t src_stride, const void* sm4, int32_t n_verts, const void* mat, float lx, float ly, float lz, const uint32_t* surf_desc, uint32_t dc, uint32_t sc);
extern "C" void     CL_CDECL CL_D3D_CopyMorphTargetsToVB(void* prim_mesh, const void* sub_mesh, const uint32_t* blend_tracks, const float* blend_weights, int32_t n_blends);
extern "C" uint32_t CL_CDECL CL_D3D_SetupMaterialTextures(void* prim_mesh, const void* sub_mesh, void* mat_entry, const void* tex_entries, const void* tex_cache_ptrs, int32_t specular_flag);
extern "C" uint32_t CL_CDECL CL_D3D_DrawMeshAlphaBumpPass(void* prim_mesh, const void* sub_mesh, const void* mat_entry, int32_t bump_slot, void* tex0, const float* light_dir, uint32_t bump_coord_idx);
extern "C" uint32_t CL_CDECL CL_D3D_DrawMeshSpecular3LightPass(void* prim_mesh, const void* sub_mesh, const void* mat_entry, const float* mat_anim, void* dummy_tex, const float* light_colors, const float* light_dirs, int32_t n_lights, int32_t is_skinned);
extern "C" uint32_t CL_CDECL CL_D3D_DrawMeshDiffuse3LightPass(void* prim_mesh, const void* sub_mesh, const void* mat_entry, int32_t bump_slot, const float* mat_anim, void* tex0, const float* light_colors, const float* eye_vec, const float* light_dirs, int32_t n_lights, int32_t is_skinned);
extern "C" uint32_t CL_CDECL CL_D3D_DrawMeshDualTexPass(void* prim_mesh, const void* sub_mesh, const void* mat_entry, int32_t slot0, void* tex0, int32_t slot1, void* tex1);
extern "C" uint32_t CL_CDECL CL_D3D_DrawMeshGlossPass(void* prim_mesh, const void* sub_mesh, const void* mat_entry, int32_t slot_idx, void* tex0, int32_t u0, int32_t u1);
extern "C" uint32_t CL_CDECL CL_D3D_DrawMeshShadowPass(void* prim_mesh, const void* sub_mesh, const float* c4_color, void* tex0, int32_t is_skinned, int32_t shader_idx);
extern "C" void     CL_CDECL CL_D3D_TransformLightsToObjectSpace(float* out_cam_fwd_world, float* out_cam_fwd_local, float* out_eye_pos_world, float* out_eye_pos_local, float* out_light_dirs_world, float* out_light_dirs_local, float* out_light_colors, int32_t* out_n_lights, const float* world_mat, const float* unused_m, int32_t lighting_enable);
extern "C" void     CL_CDECL CL_D3D_SetupFogParams(float* out_fog_dist, float* out_fog_color, int32_t fog_enable);
extern "C" void     CL_CDECL CL_D3D_SetWorldMatrixStates(const float* bone_mats, int32_t n_mats);
extern "C" void     CL_CDECL CL_D3D_PrepareMeshAndMorphs(void* prim_mesh, const void* sub_mesh, const uint32_t* blend_tracks, const float* blend_weights, int32_t n_blends, const float* bone_mats, const void* ctrl_blk, int32_t bump_slot);
extern "C" void     CL_CDECL CL_Scene_DrawPrimGroup(void* dev, void* prim_group, const void* ctrl_blk, const void* mat_arr, const float* mat_anim_out, const void* tex_entries, const void* tex_cache_ptrs, const float* bone_mats, int32_t n_bones, const uint32_t* blend_tracks, const float* blend_weights, int32_t n_blends, float shader_alpha, uint32_t bump_mode, uint32_t vis_flags, uint32_t env_cull_override);
}

namespace {

typedef HRESULT (WINAPI *PFN_DirectInput8Create)(
    HINSTANCE hinst, DWORD dwVersion, const void* riidltf, void** ppvOut, void* punkOuter);

HMODULE g_real_dinput8 = nullptr;
PFN_DirectInput8Create g_real_DirectInput8Create = nullptr;

bool load_real_dinput8() {
  if (g_real_DirectInput8Create) return true;
  char sys_dir[MAX_PATH]{};
  GetSystemDirectoryA(sys_dir, sizeof(sys_dir));
  char dll_path[MAX_PATH + 32]{};
  snprintf(dll_path, sizeof(dll_path), "%s\\dinput8.dll", sys_dir);
  g_real_dinput8 = LoadLibraryA(dll_path);
  if (!g_real_dinput8) {
    cl_hook::hook_log("[dinput8] Failed to load real %s (err=%lu)\n",
                      dll_path, static_cast<unsigned long>(GetLastError()));
    return false;
  }
  void* sym = reinterpret_cast<void*>(GetProcAddress(g_real_dinput8, "DirectInput8Create"));
  g_real_DirectInput8Create = reinterpret_cast<PFN_DirectInput8Create>(sym);
  cl_hook::hook_log("[dinput8] Loaded real %s -> DirectInput8Create=%p\n", dll_path, sym);
  return g_real_DirectInput8Create != nullptr;
}

// --- A/B Verification Wrappers ---
int32_t g_verify_calls = 0;
int32_t g_verify_matches = 0;
int32_t g_verify_mismatches = 0;

void record_verify(bool match) {
  ++g_verify_calls;
  if (match) ++g_verify_matches;
  else ++g_verify_mismatches;
}

int32_t CL_CDECL verify_CL_GetD3DFormatBitDepth(int32_t d3d_format) {
  auto orig = reinterpret_cast<int32_t (CL_CDECL*)(int32_t)>(0x00401000);
  cl_hook::hook_begin_orig_call(0x00401000);
  const int32_t orig_ret = orig(d3d_format);
  cl_hook::hook_end_orig_call(0x00401000);

  const int32_t dec_ret = cl_decomp::CL_GetD3DFormatBitDepth(d3d_format);
  const bool ok = (orig_ret == dec_ret);
  record_verify(ok);
  if (g_verify_calls <= 64 || !ok) {
    cl_hook::hook_log("[verify] 0x00401000 CL_GetD3DFormatBitDepth(0x%x): orig=%d decomp=%d -> %s\n",
                      d3d_format, orig_ret, dec_ret, ok ? "MATCH" : "MISMATCH");
  }
  return dec_ret;
}

uint32_t CL_CDECL verify_CL_TimerStub(void) {
  auto orig = reinterpret_cast<uint32_t (CL_CDECL*)(void)>(0x00578c50);
  cl_hook::hook_begin_orig_call(0x00578c50);
  const uint32_t orig_ret = orig();
  cl_hook::hook_end_orig_call(0x00578c50);

  const uint32_t dec_ret = cl_decomp::CL_TimerStub();
  const bool ok = (orig_ret == dec_ret);
  record_verify(ok);
  if (g_verify_calls <= 64 || !ok) {
    cl_hook::hook_log("[verify] 0x00578c50 CL_TimerStub(): orig=%u decomp=%u -> %s\n",
                      orig_ret, dec_ret, ok ? "MATCH" : "MISMATCH");
  }
  return dec_ret;
}

uint32_t CL_CDECL verify_CL_SaveCheckStub(void) {
  auto orig = reinterpret_cast<uint32_t (CL_CDECL*)(void)>(0x00576c90);
  cl_hook::hook_begin_orig_call(0x00576c90);
  const uint32_t orig_ret = orig();
  cl_hook::hook_end_orig_call(0x00576c90);

  const uint32_t dec_ret = cl_decomp::CL_SaveCheckStub();
  const bool ok = (orig_ret == dec_ret);
  record_verify(ok);
  cl_hook::hook_log("[verify] 0x00576c90 CL_SaveCheckStub(): orig=%u decomp=%u -> %s\n",
                    orig_ret, dec_ret, ok ? "MATCH" : "MISMATCH");
  return dec_ret;
}

uint32_t CL_CDECL verify_CL_GetFileSize(const char* path) {
  auto orig = reinterpret_cast<uint32_t (CL_CDECL*)(const char*)>(0x004028a0);
  cl_hook::hook_begin_orig_call(0x004028a0);
  const uint32_t orig_ret = orig(path);
  cl_hook::hook_end_orig_call(0x004028a0);

  const uint32_t dec_ret = cl_decomp::CL_GetFileSize(path);
  const bool ok = (orig_ret == dec_ret);
  record_verify(ok);
  if (g_verify_calls <= 64 || !ok) {
    cl_hook::hook_log("[verify] 0x004028a0 CL_GetFileSize(\"%s\"): orig=%u decomp=%u -> %s\n",
                      path ? path : "(null)", orig_ret, dec_ret, ok ? "MATCH" : "MISMATCH");
  }
  return dec_ret;
}

int32_t CL_CDECL verify_CL_MainFw_GetBackBufferBitDepth(void) {
  auto orig = reinterpret_cast<int32_t (CL_CDECL*)(void)>(0x00401350);
  cl_hook::hook_begin_orig_call(0x00401350);
  const int32_t orig_ret = orig();
  cl_hook::hook_end_orig_call(0x00401350);

  const int32_t dec_ret = cl_decomp::CL_MainFw_GetBackBufferBitDepth();
  const bool ok = (orig_ret == dec_ret);
  record_verify(ok);
  if (g_verify_calls <= 64 || !ok) {
    cl_hook::hook_log("[verify] 0x00401350 CL_MainFw_GetBackBufferBitDepth(): orig=%d decomp=%d -> %s\n",
                      orig_ret, dec_ret, ok ? "MATCH" : "MISMATCH");
  }
  return dec_ret;
}

int32_t CL_CDECL verify_CL_QueryCleanBoot(void) {
  auto orig = reinterpret_cast<int32_t (CL_CDECL*)(void)>(0x004012a0);
  cl_hook::hook_begin_orig_call(0x004012a0);
  const int32_t orig_ret = orig();
  cl_hook::hook_end_orig_call(0x004012a0);

  const int32_t dec_ret = cl_decomp::CL_QueryCleanBoot();
  const bool ok = (orig_ret == dec_ret);
  record_verify(ok);
  cl_hook::hook_log("[verify] 0x004012a0 CL_QueryCleanBoot(): orig=%d decomp=%d -> %s\n",
                    orig_ret, dec_ret, ok ? "MATCH" : "MISMATCH");
  return dec_ret;
}

uint8_t CL_CDECL verify_CL_ValidateStaticBufferFit(uintptr_t dst_addr, uint32_t size) {
  auto orig = reinterpret_cast<uint8_t (CL_CDECL*)(uintptr_t, uint32_t)>(0x00402dd0);
  cl_hook::hook_begin_orig_call(0x00402dd0);
  const uint8_t orig_ret = orig(dst_addr, size);
  cl_hook::hook_end_orig_call(0x00402dd0);

  const uint8_t dec_ret = cl_decomp::CL_ValidateStaticBufferFit(dst_addr, size);
  const bool ok = (orig_ret == dec_ret);
  record_verify(ok);
  if (g_verify_calls <= 64 || !ok) {
    cl_hook::hook_log("[verify] 0x00402dd0 CL_ValidateStaticBufferFit(0x%08x, %u): orig=%u decomp=%u -> %s\n",
                      static_cast<unsigned>(dst_addr), size, orig_ret, dec_ret, ok ? "MATCH" : "MISMATCH");
  }
  return dec_ret;
}

uint32_t CL_CDECL verify_CL_LoadConfigTxt(void) {
  auto orig = reinterpret_cast<uint32_t (CL_CDECL*)(void)>(0x004ddbb0);
  cl_hook::hook_begin_orig_call(0x004ddbb0);
  const uint32_t orig_ret = orig();
  cl_hook::hook_end_orig_call(0x004ddbb0);
  const uint32_t orig_dm = *reinterpret_cast<uint32_t*>(0x00a5d148);
  const uint32_t orig_fps = *reinterpret_cast<uint32_t*>(0x00a5d14c);

  const uint32_t dec_ret = cl_decomp::CL_LoadConfigTxt();
  const uint32_t dec_dm = *reinterpret_cast<uint32_t*>(0x00a5d148);
  const uint32_t dec_fps = *reinterpret_cast<uint32_t*>(0x00a5d14c);
  const bool ok = (orig_ret == dec_ret) && (orig_dm == dec_dm) && (orig_fps == dec_fps);
  record_verify(ok);
  cl_hook::hook_log("[verify] 0x004ddbb0 CL_LoadConfigTxt(): orig=(%u,dm=%u,fps=%u) decomp=(%u,dm=%u,fps=%u) -> %s\n",
                    orig_ret, orig_dm, orig_fps, dec_ret, dec_dm, dec_fps, ok ? "MATCH" : "MISMATCH");
  return dec_ret;
}

int32_t CL_CDECL verify_CL_Pad_CalcStickAngle(int32_t port, int32_t stick_idx) {
  auto orig = reinterpret_cast<int32_t (CL_CDECL*)(int32_t, int32_t)>(0x00432590);
  cl_hook::hook_begin_orig_call(0x00432590);
  const int32_t orig_ret = orig(port, stick_idx);
  cl_hook::hook_end_orig_call(0x00432590);

  const int32_t dec_ret = cl_decomp::CL_Pad_CalcStickAngle(port, stick_idx);
  const bool ok = (orig_ret == dec_ret);
  record_verify(ok);
  if (g_verify_calls <= 64 || !ok) {
    cl_hook::hook_log("[verify] 0x00432590 CL_Pad_CalcStickAngle(%d,%d): orig=%d decomp=%d -> %s\n",
                      port, stick_idx, orig_ret, dec_ret, ok ? "MATCH" : "MISMATCH");
  }
  return dec_ret;
}

float* CL_STDCALL verify_CL_Mat4_Mul(float* out, const float* a, const float* b) {
  float a_cp[16]{}, b_cp[16]{}, orig_out[16]{};
  if (a) memcpy(a_cp, a, sizeof(a_cp));
  if (b) memcpy(b_cp, b, sizeof(b_cp));
  auto orig = reinterpret_cast<float* (CL_STDCALL*)(float*, const float*, const float*)>(0x0050d419);
  cl_hook::hook_begin_orig_call(0x0050d419);
  orig(orig_out, a ? a_cp : nullptr, b ? b_cp : nullptr);
  cl_hook::hook_end_orig_call(0x0050d419);

  float* dec_ret = cl_decomp::CL_Mat4_Mul(out, a ? a_cp : nullptr, b ? b_cp : nullptr);
  bool ok = (dec_ret == out);
  if (ok && out) {
    for (int i = 0; i < 16; ++i) {
      if (fabsf(orig_out[i] - out[i]) > 1e-3f) { ok = false; break; }
    }
  }
  record_verify(ok);
  static int s_log_mat_mul = 0;
  if (s_log_mat_mul < 4 || !ok) {
    ++s_log_mat_mul;
    cl_hook::hook_log("[verify] 0x0050d419 CL_Mat4_Mul(): -> %s\n", ok ? "MATCH" : "MISMATCH");
  }
  return dec_ret;
}

float* CL_STDCALL verify_CL_Mat4_RotY(float* out, float angle) {
  float orig_out[16]{};
  auto orig = reinterpret_cast<float* (CL_STDCALL*)(float*, float)>(0x0050de75);
  cl_hook::hook_begin_orig_call(0x0050de75);
  orig(orig_out, angle);
  cl_hook::hook_end_orig_call(0x0050de75);

  float* dec_ret = cl_decomp::CL_Mat4_RotY(out, angle);
  bool ok = (dec_ret == out);
  if (ok && out) {
    for (int i = 0; i < 16; ++i) {
      if (fabsf(orig_out[i] - out[i]) > 1e-3f) { ok = false; break; }
    }
  }
  record_verify(ok);
  static int s_log_roty = 0;
  if (s_log_roty < 4 || !ok) {
    ++s_log_roty;
    cl_hook::hook_log("[verify] 0x0050de75 CL_Mat4_RotY(%.4f): -> %s\n", angle, ok ? "MATCH" : "MISMATCH");
  }
  return dec_ret;
}

float* CL_CDECL verify_CL_Vec3_Normalize(float* out, const float* in) {
  float in_cp[3]{}, orig_out[3]{};
  if (in) memcpy(in_cp, in, sizeof(in_cp));
  auto orig = reinterpret_cast<float* (CL_CDECL*)(float*, const float*)>(0x00543f70);
  cl_hook::hook_begin_orig_call(0x00543f70);
  orig(orig_out, in ? in_cp : nullptr);
  cl_hook::hook_end_orig_call(0x00543f70);

  float* dec_ret = cl_decomp::CL_Vec3_Normalize(out, in ? in_cp : nullptr);
  bool ok = (dec_ret == out);
  if (ok && out) {
    for (int i = 0; i < 3; ++i) {
      if (fabsf(orig_out[i] - out[i]) > 1e-3f) { ok = false; break; }
    }
  }
  record_verify(ok);
  static int s_log_norm = 0;
  if (s_log_norm < 4 || !ok) {
    ++s_log_norm;
    cl_hook::hook_log("[verify] 0x00543f70 CL_Vec3_Normalize(): -> %s\n", ok ? "MATCH" : "MISMATCH");
  }
  return dec_ret;
}

uint32_t CL_CDECL verify_CL_Shader_UsingFixedFunc(void) {
  auto orig = reinterpret_cast<uint32_t (CL_CDECL*)(void)>(0x005492f0);
  cl_hook::hook_begin_orig_call(0x005492f0);
  const uint32_t orig_ret = orig();
  cl_hook::hook_end_orig_call(0x005492f0);
  const uint32_t dec_ret = cl_decomp::CL_Shader_UsingFixedFunc();
  const bool ok = (orig_ret == dec_ret);
  record_verify(ok);
  static int s_log_ff = 0;
  if (s_log_ff < 2 || !ok) {
    ++s_log_ff;
    cl_hook::hook_log("[verify] 0x005492f0 CL_Shader_UsingFixedFunc(): orig=%u decomp=%u -> %s\n",
                      orig_ret, dec_ret, ok ? "MATCH" : "MISMATCH");
  }
  return dec_ret;
}

int32_t CL_CDECL verify_CL_Shader_MaxFixedMatrices(void) {
  auto orig = reinterpret_cast<int32_t (CL_CDECL*)(void)>(0x00549300);
  cl_hook::hook_begin_orig_call(0x00549300);
  const int32_t orig_ret = orig();
  cl_hook::hook_end_orig_call(0x00549300);
  const int32_t dec_ret = cl_decomp::CL_Shader_MaxFixedMatrices();
  const bool ok = (orig_ret == dec_ret);
  record_verify(ok);
  static int s_log_mm = 0;
  if (s_log_mm < 2 || !ok) {
    ++s_log_mm;
    cl_hook::hook_log("[verify] 0x00549300 CL_Shader_MaxFixedMatrices(): orig=%d decomp=%d -> %s\n",
                      orig_ret, dec_ret, ok ? "MATCH" : "MISMATCH");
  }
  return dec_ret;
}

void CL_CDECL verify_CL_D3D_InitShaders(void) {
  cl_decomp::CL_D3D_InitShaders();
  static int s_log_sh = 0;
  if (s_log_sh == 0) {
    ++s_log_sh;
    cl_hook::hook_log("[verify-exec] 0x005489e0 CL_D3D_InitShaders(): executed in Wine D3D8\n");
  }
}

// 0x00422170 original combat entry. Audit wrapper always calls original;
// it does not substitute port logic into the reference run.
void CL_CDECL trace_original_combat() {
  cl_decomp::CL_TraceBeginFrame();
  cl_hook::hook_begin_orig_call(0x00422170U);
  reinterpret_cast<void (CL_CDECL*)()>(0x00422170U)();
  cl_hook::hook_end_orig_call(0x00422170U);
  cl_decomp::CL_TraceEndFrame();
}

void register_all_hooks() {
  if (std::getenv("CL_TRACE_OUT") || std::getenv("CL_INPUT_IN") || std::getenv("CL_INPUT_OUT")) {
    cl_hook::hook_register(0x00422170U, "trace_original_combat",
                         reinterpret_cast<void*>(&trace_original_combat), nullptr);
  }

  // M0
  cl_hook::hook_register(0x00401000, "CL_GetD3DFormatBitDepth",
                         reinterpret_cast<void*>(&cl_decomp::CL_GetD3DFormatBitDepth),
                         reinterpret_cast<void*>(&verify_CL_GetD3DFormatBitDepth));
  cl_hook::hook_register(0x004026a0, "CL_ResetStartupError",
                         reinterpret_cast<void*>(&cl_decomp::CL_ResetStartupError), nullptr);
  cl_hook::hook_register(0x004026c0, "CL_ShowStartupError",
                         reinterpret_cast<void*>(&cl_decomp::CL_ShowStartupError), nullptr);
  cl_hook::hook_register(0x0050b260, "CL_AcquireSingleInstanceMutex",
                         reinterpret_cast<void*>(&cl_decomp::CL_AcquireSingleInstanceMutex), nullptr);
  cl_hook::hook_register(0x0050b290, "CL_ReleaseSingleInstanceMutex",
                         reinterpret_cast<void*>(&cl_decomp::CL_ReleaseSingleInstanceMutex), nullptr);
  cl_hook::hook_register(0x00578c50, "CL_TimerStub",
                         reinterpret_cast<void*>(&cl_decomp::CL_TimerStub),
                         reinterpret_cast<void*>(&verify_CL_TimerStub));
  cl_hook::hook_register(0x00576c90, "CL_SaveCheckStub",
                         reinterpret_cast<void*>(&cl_decomp::CL_SaveCheckStub),
                         reinterpret_cast<void*>(&verify_CL_SaveCheckStub));
  cl_hook::hook_register(0x00420700, "CL_CopyLabelById",
                         reinterpret_cast<void*>(&cl_decomp::CL_CopyLabelById), nullptr);

  // M1.1 File I/O
  cl_hook::hook_register(0x004028a0, "CL_GetFileSize",
                         reinterpret_cast<void*>(&cl_decomp::CL_GetFileSize),
                         reinterpret_cast<void*>(&verify_CL_GetFileSize));
  cl_hook::hook_register(0x004028f0, "CL_CreateWriteFile",
                         reinterpret_cast<void*>(&cl_decomp::CL_CreateWriteFile), nullptr);
  cl_hook::hook_register(0x00402920, "CL_WriteFileExact",
                         reinterpret_cast<void*>(&cl_decomp::CL_WriteFileExact), nullptr);
  cl_hook::hook_register(0x00402950, "CL_CloseFileHandle",
                         reinterpret_cast<void*>(&cl_decomp::CL_CloseFileHandle), nullptr);
  cl_hook::hook_register(0x004027e0, "CL_ReadEntireFile",
                         reinterpret_cast<void*>(&cl_decomp::CL_ReadEntireFile), nullptr);
  cl_hook::hook_register(0x00402dd0, "CL_ValidateStaticBufferFit",
                         reinterpret_cast<void*>(&cl_decomp::CL_ValidateStaticBufferFit),
                         reinterpret_cast<void*>(&verify_CL_ValidateStaticBufferFit));
  cl_hook::hook_register(0x00403e70, "CL_HasPrologueMovie",
                         reinterpret_cast<void*>(&cl_decomp::CL_HasPrologueMovie), nullptr);
  cl_hook::hook_register(0x004ef6f0, "CL_VfsGetFileSize",
                         reinterpret_cast<void*>(&cl_decomp::CL_VfsGetFileSize), nullptr);
  cl_hook::hook_register(0x004ef700, "CL_VfsReadFile",
                         reinterpret_cast<void*>(&cl_decomp::CL_VfsReadFile), nullptr);

  // M1.1 WinMain & Framework entry
  cl_hook::hook_register(0x00402580, "CL_PostQuitIfNoError",
                         reinterpret_cast<void*>(&cl_decomp::CL_PostQuitIfNoError), nullptr);
  cl_hook::hook_register(0x004025a0, "CL_RecordStartupError",
                         reinterpret_cast<void*>(&cl_decomp::CL_RecordStartupError), nullptr);
  cl_hook::hook_register(0x004026e0, "CL_SetStartupError",
                         reinterpret_cast<void*>(&cl_decomp::CL_SetStartupError), nullptr);
  cl_hook::hook_register(0x00402760, "CL_ReportFileError",
                         reinterpret_cast<void*>(&cl_decomp::CL_ReportFileError), nullptr);
  cl_hook::hook_register(0x004012a0, "CL_QueryCleanBoot",
                         reinterpret_cast<void*>(&cl_decomp::CL_QueryCleanBoot),
                         reinterpret_cast<void*>(&verify_CL_QueryCleanBoot));
  cl_hook::hook_register(0x00401390, "CL_ShowCursorOnce",
                         reinterpret_cast<void*>(&cl_decomp::CL_ShowCursorOnce), nullptr);
  cl_hook::hook_register(0x00402440, "CL_MainFw_MemberGetWindowed",
                         reinterpret_cast<void*>(&cl_decomp::CL_MainFw_MemberGetWindowed), nullptr);
  cl_hook::hook_register(0x00402450, "CL_MainFw_MemberGetActiveFlag",
                         reinterpret_cast<void*>(&cl_decomp::CL_MainFw_MemberGetActiveFlag), nullptr);
  cl_hook::hook_register(0x00402460, "CL_MainFw_MemberGetWidth",
                         reinterpret_cast<void*>(&cl_decomp::CL_MainFw_MemberGetWidth), nullptr);
  cl_hook::hook_register(0x00402470, "CL_MainFw_MemberGetHeight",
                         reinterpret_cast<void*>(&cl_decomp::CL_MainFw_MemberGetHeight), nullptr);
  cl_hook::hook_register(0x00402480, "CL_MainFw_MemberGetAdapterInfo",
                         reinterpret_cast<void*>(&cl_decomp::CL_MainFw_MemberGetAdapterInfo), nullptr);
  cl_hook::hook_register(0x004012b0, "CL_MainFw_GetWindowed",
                         reinterpret_cast<void*>(&cl_decomp::CL_MainFw_GetWindowed), nullptr);
  cl_hook::hook_register(0x004012d0, "CL_MainFw_GetActiveFlag",
                         reinterpret_cast<void*>(&cl_decomp::CL_MainFw_GetActiveFlag), nullptr);
  cl_hook::hook_register(0x004012f0, "CL_MainFw_GetWidth",
                         reinterpret_cast<void*>(&cl_decomp::CL_MainFw_GetWidth), nullptr);
  cl_hook::hook_register(0x00401310, "CL_MainFw_GetHeight",
                         reinterpret_cast<void*>(&cl_decomp::CL_MainFw_GetHeight), nullptr);
  cl_hook::hook_register(0x00401330, "CL_MainFw_GetAdapterInfo",
                         reinterpret_cast<void*>(&cl_decomp::CL_MainFw_GetAdapterInfo), nullptr);
  cl_hook::hook_register(0x00401350, "CL_MainFw_GetBackBufferBitDepth",
                         reinterpret_cast<void*>(&cl_decomp::CL_MainFw_GetBackBufferBitDepth),
                         reinterpret_cast<void*>(&verify_CL_MainFw_GetBackBufferBitDepth));
  cl_hook::hook_register(0x00402ae0, "CL_DestroySubFrameworkSlot1",
                         reinterpret_cast<void*>(&cl_decomp::CL_DestroySubFrameworkSlot1), nullptr);
  cl_hook::hook_register(0x00401210, "CL_DestroySubFrameworkSlot",
                         reinterpret_cast<void*>(&cl_decomp::CL_DestroySubFrameworkSlot), nullptr);
  cl_hook::hook_register(0x004011f0, "CL_CreateSubFrameworkSlot",
                         reinterpret_cast<void*>(&cl_decomp::CL_CreateSubFrameworkSlot), nullptr);
  cl_hook::hook_register(0x00402ab0, "Init_CL_MainFrameWork",
                         reinterpret_cast<void*>(&cl_decomp::Init_CL_MainFrameWork), nullptr);
  cl_hook::hook_register(0x00402c60, "CL_MediaCheck",
                         reinterpret_cast<void*>(&cl_decomp::CL_MediaCheck), nullptr);
  cl_hook::hook_register(0x0050b2b0, "CL_WinMain",
                         reinterpret_cast<void*>(&cl_decomp::CL_WinMain), nullptr);

  // M1.2 Timer, CD3DApplication loop & MT_MAIN_FRAMEWORK lifecycle
  cl_hook::hook_register(0x005533a0, "DXUtil_Timer",
                         reinterpret_cast<void*>(&cl_decomp::DXUtil_Timer), nullptr);
  cl_hook::hook_register(0x004014b0, "MT_MAIN_FRAMEWORK_ResetFlags",
                         reinterpret_cast<void*>(&cl_decomp::MT_MAIN_FRAMEWORK_ResetFlags), nullptr);
  cl_hook::hook_register(0x0042f600, "CL_SceneWrapper_End",
                         reinterpret_cast<void*>(&cl_decomp::CL_SceneWrapper_End), nullptr);
  cl_hook::hook_register(0x00402c50, "CL_SubFramework0_Tick",
                         reinterpret_cast<void*>(&cl_decomp::CL_SubFramework0_Tick), nullptr);
  cl_hook::hook_register(0x00401750, "MT_MAIN_FRAMEWORK_FrameMove",
                         reinterpret_cast<void*>(&cl_decomp::MT_MAIN_FRAMEWORK_FrameMove), nullptr);
  cl_hook::hook_register(0x004017e0, "MT_MAIN_FRAMEWORK_Render",
                         reinterpret_cast<void*>(&cl_decomp::MT_MAIN_FRAMEWORK_Render), nullptr);
  cl_hook::hook_register(0x00401b00, "MT_MAIN_FRAMEWORK_PostDeviceFrameworkInit",
                         reinterpret_cast<void*>(&cl_decomp::MT_MAIN_FRAMEWORK_PostDeviceFrameworkInit), nullptr);
  cl_hook::hook_register(0x00401a40, "MT_MAIN_FRAMEWORK_FinalCleanup",
                         reinterpret_cast<void*>(&cl_decomp::MT_MAIN_FRAMEWORK_FinalCleanup), nullptr);
  cl_hook::hook_register(0x0053fcb0, "CD3DApplication_Render3DEnvironment",
                         reinterpret_cast<void*>(&cl_decomp::CD3DApplication_Render3DEnvironment), nullptr);
  cl_hook::hook_register(0x0053fbc0, "CD3DApplication_Run",
                         reinterpret_cast<void*>(&cl_decomp::CD3DApplication_Run), nullptr);

  // M1.3 CLFile, Config/Save (UDCONF2, config.txt), GameLoop Tick
  cl_hook::hook_register(0x004312b0, "CLFile_Open",
                         reinterpret_cast<void*>(&cl_decomp::CLFile_Open), nullptr);
  cl_hook::hook_register(0x004312e0, "CLFile_CreateNew",
                         reinterpret_cast<void*>(&cl_decomp::CLFile_CreateNew), nullptr);
  cl_hook::hook_register(0x00431280, "CLFile_OpenReadWriteOrCreate",
                         reinterpret_cast<void*>(&cl_decomp::CLFile_OpenReadWriteOrCreate), nullptr);
  cl_hook::hook_register(0x00431310, "CLFile_Close",
                         reinterpret_cast<void*>(&cl_decomp::CLFile_Close), nullptr);
  cl_hook::hook_register(0x00431320, "CLFile_Write",
                         reinterpret_cast<void*>(&cl_decomp::CLFile_Write), nullptr);
  cl_hook::hook_register(0x004315c0, "CLFile_Read",
                         reinterpret_cast<void*>(&cl_decomp::CLFile_Read), nullptr);
  cl_hook::hook_register(0x00420980, "CL_ApplyInputBindings",
                         reinterpret_cast<void*>(&cl_decomp::CL_ApplyInputBindings), nullptr);
  cl_hook::hook_register(0x004209f0, "CL_WriteUDConf2File",
                         reinterpret_cast<void*>(&cl_decomp::CL_WriteUDConf2File), nullptr);
  cl_hook::hook_register(0x00420a80, "CL_ReadUDConf2File",
                         reinterpret_cast<void*>(&cl_decomp::CL_ReadUDConf2File), nullptr);
  cl_hook::hook_register(0x00420b10, "CL_PopulateKeyLabels",
                         reinterpret_cast<void*>(&cl_decomp::CL_PopulateKeyLabels), nullptr);
  cl_hook::hook_register(0x00420b50, "CL_LoadOrInitUDConf2",
                         reinterpret_cast<void*>(&cl_decomp::CL_LoadOrInitUDConf2), nullptr);
  cl_hook::hook_register(0x004ddbb0, "CL_LoadConfigTxt",
                         reinterpret_cast<void*>(&cl_decomp::CL_LoadConfigTxt),
                         reinterpret_cast<void*>(&verify_CL_LoadConfigTxt));
  cl_hook::hook_register(0x00418df0, "CL_PauseGameLoop",
                         reinterpret_cast<void*>(&cl_decomp::CL_PauseGameLoop), nullptr);
  cl_hook::hook_register(0x00418e00, "CL_ResumeGameLoop",
                         reinterpret_cast<void*>(&cl_decomp::CL_ResumeGameLoop), nullptr);
  cl_hook::hook_register(0x00419120, "CL_MainGameTick",
                         reinterpret_cast<void*>(&cl_decomp::CL_MainGameTick), nullptr);

  // M1.4a Input Manager & Pad State Machine
  cl_hook::hook_register(0x0042f7d0, "CL_InputMgr_ResetDevices",
                         reinterpret_cast<void*>(&cl_decomp::CL_InputMgr_ResetDevices), nullptr);
  cl_hook::hook_register(0x00430c60, "CL_PadEnumStorage_Zero",
                         reinterpret_cast<void*>(&cl_decomp::CL_PadEnumStorage_Zero), nullptr);
  cl_hook::hook_register(0x0042f810, "CL_InputMgr_EnsureDeviceStorage",
                         reinterpret_cast<void*>(&cl_decomp::CL_InputMgr_EnsureDeviceStorage), nullptr);
  cl_hook::hook_register(0x0042f890, "CL_InputMgr_ReleaseAll",
                         reinterpret_cast<void*>(&cl_decomp::CL_InputMgr_ReleaseAll), nullptr);
  cl_hook::hook_register(0x0042f710, "CL_InputMgr_Ctor",
                         reinterpret_cast<void*>(&cl_decomp::CL_InputMgr_Ctor), nullptr);
  cl_hook::hook_register(0x0042f770, "CL_InputMgr_Dtor",
                         reinterpret_cast<void*>(&cl_decomp::CL_InputMgr_Dtor), nullptr);
  cl_hook::hook_register(0x004309a0, "CL_InputMgr_PollDevices",
                         reinterpret_cast<void*>(&cl_decomp::CL_InputMgr_PollDevices), nullptr);
  cl_hook::hook_register(0x0042fd40, "CL_InputMgr_Init",
                         reinterpret_cast<void*>(&cl_decomp::CL_InputMgr_Init), nullptr);
  cl_hook::hook_register(0x00432620, "CL_Pad_ClearWork",
                         reinterpret_cast<void*>(&cl_decomp::CL_Pad_ClearWork), nullptr);
  cl_hook::hook_register(0x00432550, "CL_Pad_SetSubState",
                         reinterpret_cast<void*>(&cl_decomp::CL_Pad_SetSubState), nullptr);
  cl_hook::hook_register(0x00432590, "CL_Pad_CalcStickAngle",
                         reinterpret_cast<void*>(&cl_decomp::CL_Pad_CalcStickAngle),
                         reinterpret_cast<void*>(&verify_CL_Pad_CalcStickAngle));
  cl_hook::hook_register(0x004316b0, "CL_Pad_BuildPacket",
                         reinterpret_cast<void*>(&cl_decomp::CL_Pad_BuildPacket), nullptr);
  cl_hook::hook_register(0x00432210, "CL_Pad_InitPort",
                         reinterpret_cast<void*>(&cl_decomp::CL_Pad_InitPort), nullptr);
  cl_hook::hook_register(0x004321e0, "CL_PadSys_Init",
                         reinterpret_cast<void*>(&cl_decomp::CL_PadSys_Init), nullptr);
  cl_hook::hook_register(0x00432370, "CL_Pad_StateMachine",
                         reinterpret_cast<void*>(&cl_decomp::CL_Pad_StateMachine), nullptr);

  // M1.4b CD3DApplication::Create, CL_MainGameInit, CL_AppStartInit, TaskSys & Tick callees
  cl_hook::hook_register(0x0042f510, "CL_SceneWrapper_ClearRenderTargets",
                         reinterpret_cast<void*>(&cl_decomp::CL_SceneWrapper_ClearRenderTargets), nullptr);
  cl_hook::hook_register(0x0042f500, "CL_SceneWrapper_Init",
                         reinterpret_cast<void*>(&cl_decomp::CL_SceneWrapper_Init), nullptr);
  cl_hook::hook_register(0x0042f570, "CL_SceneWrapper_Begin",
                         reinterpret_cast<void*>(&cl_decomp::CL_SceneWrapper_Begin), nullptr);
  cl_hook::hook_register(0x0042f5a0, "CL_SceneWrapper_BeginScene",
                         reinterpret_cast<void*>(&cl_decomp::CL_SceneWrapper_BeginScene), nullptr);
  cl_hook::hook_register(0x0042f5d0, "CL_SceneWrapper_EndScene",
                         reinterpret_cast<void*>(&cl_decomp::CL_SceneWrapper_EndScene), nullptr);
  cl_hook::hook_register(0x004013b0, "CL_BeginFrameD3D",
                         reinterpret_cast<void*>(&cl_decomp::CL_BeginFrameD3D), nullptr);
  cl_hook::hook_register(0x004013d0, "CL_EndFrameD3D",
                         reinterpret_cast<void*>(&cl_decomp::CL_EndFrameD3D), nullptr);
  cl_hook::hook_register(0x0053dad0, "CD3DApplication_Create",
                         reinterpret_cast<void*>(&cl_decomp::CD3DApplication_Create), nullptr);

  cl_hook::hook_register(0x0042b680, "CL_TaskSys_ResetAll",
                         reinterpret_cast<void*>(&cl_decomp::CL_TaskSys_ResetAll), nullptr);
  cl_hook::hook_register(0x0042b6c0, "CL_TaskSys_DestroyAll",
                         reinterpret_cast<void*>(&cl_decomp::CL_TaskSys_DestroyAll), nullptr);
  cl_hook::hook_register(0x0042b700, "CL_TaskSys_DispatchReady",
                         reinterpret_cast<void*>(&cl_decomp::CL_TaskSys_DispatchReady), nullptr);
  cl_hook::hook_register(0x0042b7a0, "CL_Task_StartSlot",
                         reinterpret_cast<void*>(&cl_decomp::CL_Task_StartSlot), nullptr);
  cl_hook::hook_register(0x0042b810, "CL_Task_Yield",
                         reinterpret_cast<void*>(&cl_decomp::CL_Task_Yield), nullptr);
  cl_hook::hook_register(0x0042b830, "CL_Task_YieldSwitch",
                         reinterpret_cast<void*>(&cl_decomp::CL_Task_YieldSwitch), nullptr);
  cl_hook::hook_register(0x004288e0, "CL_TaskSys_TickTimers",
                         reinterpret_cast<void*>(&cl_decomp::CL_TaskSys_TickTimers), nullptr);

  cl_hook::hook_register(0x00405ba0, "CL_NoOpLog",
                         reinterpret_cast<void*>(&cl_decomp::CL_NoOpLog), nullptr);
  cl_hook::hook_register(0x00403930, "CL_ClearTransientFlags",
                         reinterpret_cast<void*>(&cl_decomp::CL_ClearTransientFlags), nullptr);
  cl_hook::hook_register(0x00403760, "CL_PostTickCopyAndClear",
                         reinterpret_cast<void*>(&cl_decomp::CL_PostTickCopyAndClear), nullptr);
  cl_hook::hook_register(0x00419110, "CL_ToggleFrameBufferIdx",
                         reinterpret_cast<void*>(&cl_decomp::CL_ToggleFrameBufferIdx), nullptr);
  cl_hook::hook_register(0x004874f0, "CL_RotateRenderSlotIndices",
                         reinterpret_cast<void*>(&cl_decomp::CL_RotateRenderSlotIndices), nullptr);
  cl_hook::hook_register(0x004e8f00, "CL_GetDrawQueue0",
                         reinterpret_cast<void*>(&cl_decomp::CL_GetDrawQueue0), nullptr);
  cl_hook::hook_register(0x004e8f20, "CL_GetDrawQueue1",
                         reinterpret_cast<void*>(&cl_decomp::CL_GetDrawQueue1), nullptr);
  cl_hook::hook_register(0x004e8f40, "CL_GetDrawQueue2",
                         reinterpret_cast<void*>(&cl_decomp::CL_GetDrawQueue2), nullptr);
  cl_hook::hook_register(0x0048c110, "CL_ResetGpuSlotFlag",
                         reinterpret_cast<void*>(&cl_decomp::CL_ResetGpuSlotFlag), nullptr);
  cl_hook::hook_register(0x004e8e80, "CL_ResetDrawQueuesBack",
                         reinterpret_cast<void*>(&cl_decomp::CL_ResetDrawQueuesBack), nullptr);
  cl_hook::hook_register(0x0048bfa0, "CL_SelectRenderCmdPtr",
                         reinterpret_cast<void*>(&cl_decomp::CL_SelectRenderCmdPtr), nullptr);
  cl_hook::hook_register(0x004e7c70, "CL_ClearDrawQueuesFront",
                         reinterpret_cast<void*>(&cl_decomp::CL_ClearDrawQueuesFront), nullptr);
  cl_hook::hook_register(0x0048c120, "CL_ResetDrawLists",
                         reinterpret_cast<void*>(&cl_decomp::CL_ResetDrawLists), nullptr);
  cl_hook::hook_register(0x00484840, "CL_CaptureOrDrawTransitionQuad",
                         reinterpret_cast<void*>(&cl_decomp::CL_CaptureOrDrawTransitionQuad), nullptr);
  cl_hook::hook_register(0x00480a90, "CL_EndFrameSyncStub",
                         reinterpret_cast<void*>(&cl_decomp::CL_EndFrameSyncStub), nullptr);
  cl_hook::hook_register(0x00483970, "CL_ClearFadeState",
                         reinterpret_cast<void*>(&cl_decomp::CL_ClearFadeState), nullptr);
  cl_hook::hook_register(0x0048bf90, "CL_ResetRenderQueueIndex",
                         reinterpret_cast<void*>(&cl_decomp::CL_ResetRenderQueueIndex), nullptr);
  cl_hook::hook_register(0x004e9220, "CL_ClearPerfCounters",
                         reinterpret_cast<void*>(&cl_decomp::CL_ClearPerfCounters), nullptr);
  cl_hook::hook_register(0x004ef3d0, "CL_ClearVfsEntries",
                         reinterpret_cast<void*>(&cl_decomp::CL_ClearVfsEntries), nullptr);
  cl_hook::hook_register(0x00402d70, "CL_FreeStaticArena",
                         reinterpret_cast<void*>(&cl_decomp::CL_FreeStaticArena), nullptr);
  cl_hook::hook_register(0x00402da0, "CL_AllocStaticArena",
                         reinterpret_cast<void*>(&cl_decomp::CL_AllocStaticArena), nullptr);
  cl_hook::hook_register(0x00403500, "CL_DetectLanguage",
                         reinterpret_cast<void*>(&cl_decomp::CL_DetectLanguage), nullptr);
  cl_hook::hook_register(0x00403610, "CL_AppStartInit",
                         reinterpret_cast<void*>(&cl_decomp::CL_AppStartInit), nullptr);
  cl_hook::hook_register(0x00403670, "CL_AppStartShutdown",
                         reinterpret_cast<void*>(&cl_decomp::CL_AppStartShutdown), nullptr);
  cl_hook::hook_register(0x00418e60, "CL_MainGameInit",
                         reinterpret_cast<void*>(&cl_decomp::CL_MainGameInit), nullptr);
  cl_hook::hook_register(0x00418f70, "CL_MainGameShutdown",
                         reinterpret_cast<void*>(&cl_decomp::CL_MainGameShutdown), nullptr);
  cl_hook::hook_register(0x00418f90, "CL_GameLoop_WaitAndPresent",
                         reinterpret_cast<void*>(&cl_decomp::CL_GameLoop_WaitAndPresent), nullptr);

  // M2.2 / M2.3 verified pure helpers, CPC relocator & stage slot helpers
  cl_hook::hook_register(0x004facd0, "CL_Rand16",
                         reinterpret_cast<void*>(&cl_decomp::CL_Rand16), nullptr);
  cl_hook::hook_register(0x00407cc0, "CL_Save_UpdateChecksum",
                         reinterpret_cast<void*>(&cl_decomp::CL_Save_UpdateChecksum), nullptr);
  cl_hook::hook_register(0x00407d30, "CL_Save_VerifyChecksum",
                         reinterpret_cast<void*>(&cl_decomp::CL_Save_VerifyChecksum), nullptr);
  cl_hook::hook_register(0x00403280, "CL_Iht_FormatPath",
                         reinterpret_cast<void*>(&cl_decomp::CL_Iht_FormatPath), nullptr);
  cl_hook::hook_register(0x00545950, "CL_List_Append",
                         reinterpret_cast<void*>(&cl_decomp::CL_List_Append), nullptr);
  cl_hook::hook_register(0x005459f0, "CL_List_Unlink",
                         reinterpret_cast<void*>(&cl_decomp::CL_List_Unlink), nullptr);
  cl_hook::hook_register(0x00543db0, "CL_Vec3_Copy",
                         reinterpret_cast<void*>(&cl_decomp::CL_Vec3_Copy), nullptr);
  cl_hook::hook_register(0x005485a0, "CL_Cpc_FindBoneById",
                         reinterpret_cast<void*>(&cl_decomp::CL_Cpc_FindBoneById), nullptr);
  cl_hook::hook_register(0x00555560, "CL_Cpc_RelocatePointers",
                         reinterpret_cast<void*>(&cl_decomp::CL_Cpc_RelocatePointers), nullptr);
  cl_hook::hook_register(0x00555a20, "CL_Cpc_RelocatePointersAlt",
                         reinterpret_cast<void*>(&cl_decomp::CL_Cpc_RelocatePointersAlt), nullptr);
  cl_hook::hook_register(0x00551bd0, "CL_Cpc_InitFromMem",
                         reinterpret_cast<void*>(&cl_decomp::CL_Cpc_InitFromMem), nullptr);
  cl_hook::hook_register(0x00551bf0, "CL_Cpc_InitAltFromMem",
                         reinterpret_cast<void*>(&cl_decomp::CL_Cpc_InitAltFromMem), nullptr);
  cl_hook::hook_register(0x004e3d80, "CL_Stage_SelectSlot",
                         reinterpret_cast<void*>(&cl_decomp::CL_Stage_SelectSlot), nullptr);
  cl_hook::hook_register(0x004e3d60, "CL_Stage_ResetWork",
                         reinterpret_cast<void*>(&cl_decomp::CL_Stage_ResetWork), nullptr);
  cl_hook::hook_register(0x004eed90, "CL_Stage_UnpackTileHeader",
                         reinterpret_cast<void*>(&cl_decomp::CL_Stage_UnpackTileHeader), nullptr);
  cl_hook::hook_register(0x004eeec0, "CL_Stage_SetupTileSlot",
                         reinterpret_cast<void*>(&cl_decomp::CL_Stage_SetupTileSlot), nullptr);
  cl_hook::hook_register(0x0050d419, "CL_Mat4_Mul",
                         reinterpret_cast<void*>(&cl_decomp::CL_Mat4_Mul),
                         reinterpret_cast<void*>(&verify_CL_Mat4_Mul));
  cl_hook::hook_register(0x0050ddd9, "CL_Mat4_RotX",
                         reinterpret_cast<void*>(&cl_decomp::CL_Mat4_RotX), nullptr);
  cl_hook::hook_register(0x0050de75, "CL_Mat4_RotY",
                         reinterpret_cast<void*>(&cl_decomp::CL_Mat4_RotY),
                         reinterpret_cast<void*>(&verify_CL_Mat4_RotY));
  cl_hook::hook_register(0x0050df12, "CL_Mat4_RotZ",
                         reinterpret_cast<void*>(&cl_decomp::CL_Mat4_RotZ), nullptr);
  cl_hook::hook_register(0x00543d20, "CL_Mat4_MulRotZ",
                         reinterpret_cast<void*>(&cl_decomp::CL_Mat4_MulRotZ), nullptr);
  cl_hook::hook_register(0x00543d50, "CL_Mat4_MulRotX",
                         reinterpret_cast<void*>(&cl_decomp::CL_Mat4_MulRotX), nullptr);
  cl_hook::hook_register(0x00543d80, "CL_Mat4_MulRotY",
                         reinterpret_cast<void*>(&cl_decomp::CL_Mat4_MulRotY), nullptr);
  cl_hook::hook_register(0x00548540, "CL_Mat4_FromEulerYXZ",
                         reinterpret_cast<void*>(&cl_decomp::CL_Mat4_FromEulerYXZ), nullptr);
  cl_hook::hook_register(0x004ef300, "CL_Stage_LoadGcsAndInit",
                         reinterpret_cast<void*>(&cl_decomp::CL_Stage_LoadGcsAndInit), nullptr);
  cl_hook::hook_register(0x004e3a70, "CL_Stage_LoadAndInitBounds",
                         reinterpret_cast<void*>(&cl_decomp::CL_Stage_LoadAndInitBounds), nullptr);
  cl_hook::hook_register(0x00542480, "CL_TexData_InitAndLoadMem",
                         reinterpret_cast<void*>(&cl_decomp::CL_TexData_InitAndLoadMem), nullptr);
  cl_hook::hook_register(0x00542920, "CL_TexEntry_AllocMem",
                         reinterpret_cast<void*>(&cl_decomp::CL_TexEntry_AllocMem), nullptr);
  cl_hook::hook_register(0x00542b10, "CL_TexCache_FindOrCreateMem",
                         reinterpret_cast<void*>(&cl_decomp::CL_TexCache_FindOrCreateMem), nullptr);
  cl_hook::hook_register(0x005053d0, "CL_Pac_Relocate",
                         reinterpret_cast<void*>(&cl_decomp::CL_Pac_Relocate), nullptr);
  cl_hook::hook_register(0x004dea20, "CL_StageTex_CreatePair",
                         reinterpret_cast<void*>(&cl_decomp::CL_StageTex_CreatePair), nullptr);
  cl_hook::hook_register(0x004deab0, "CL_StageTex_CreateBumpOnly",
                         reinterpret_cast<void*>(&cl_decomp::CL_StageTex_CreateBumpOnly), nullptr);
  cl_hook::hook_register(0x005532a0, "CL_StageTex_ReleasePair",
                         reinterpret_cast<void*>(&cl_decomp::CL_StageTex_ReleasePair), nullptr);
  cl_hook::hook_register(0x00541180, "CL_Scene_Malloc",
                         reinterpret_cast<void*>(&cl_decomp::CL_Scene_Malloc), nullptr);
  cl_hook::hook_register(0x00545980, "CL_List_Remove",
                         reinterpret_cast<void*>(&cl_decomp::CL_List_Remove), nullptr);
  cl_hook::hook_register(0x00543ce0, "CL_Mat4_Identity",
                         reinterpret_cast<void*>(&cl_decomp::CL_Mat4_Identity), nullptr);
  cl_hook::hook_register(0x00543bc0, "CL_Mat4_Transpose",
                         reinterpret_cast<void*>(&cl_decomp::CL_Mat4_Transpose), nullptr);
  cl_hook::hook_register(0x00543dd0, "CL_Vec3_Add",
                         reinterpret_cast<void*>(&cl_decomp::CL_Vec3_Add), nullptr);
  cl_hook::hook_register(0x00543ef0, "CL_Vec3_Cross",
                         reinterpret_cast<void*>(&cl_decomp::CL_Vec3_Cross), nullptr);
  cl_hook::hook_register(0x00543f50, "CL_Vec3_Dot",
                         reinterpret_cast<void*>(&cl_decomp::CL_Vec3_Dot), nullptr);
  cl_hook::hook_register(0x00543f70, "CL_Vec3_Normalize",
                         reinterpret_cast<void*>(&cl_decomp::CL_Vec3_Normalize),
                         reinterpret_cast<void*>(&verify_CL_Vec3_Normalize));
  cl_hook::hook_register(0x00543fb0, "CL_Vec3_Scale",
                         reinterpret_cast<void*>(&cl_decomp::CL_Vec3_Scale), nullptr);
  cl_hook::hook_register(0x005484a0, "CL_Mat4_LookAtDir",
                         reinterpret_cast<void*>(&cl_decomp::CL_Mat4_LookAtDir), nullptr);
  cl_hook::hook_register(0x00542e70, "CL_Scene_SetViewport",
                         reinterpret_cast<void*>(&cl_decomp::CL_Scene_SetViewport), nullptr);
  cl_hook::hook_register(0x005436f0, "CL_SceneNode_Link",
                         reinterpret_cast<void*>(&cl_decomp::CL_SceneNode_Link), nullptr);
  cl_hook::hook_register(0x00543770, "CL_SceneNode_Unlink",
                         reinterpret_cast<void*>(&cl_decomp::CL_SceneNode_Unlink), nullptr);
  cl_hook::hook_register(0x00544660, "CL_SceneCam_SetActive",
                         reinterpret_cast<void*>(&cl_decomp::CL_SceneCam_SetActive), nullptr);
  cl_hook::hook_register(0x00544690, "CL_SceneNode_Init",
                         reinterpret_cast<void*>(&cl_decomp::CL_SceneNode_Init), nullptr);
  cl_hook::hook_register(0x005449b0, "CL_SceneNode_Attach",
                         reinterpret_cast<void*>(&cl_decomp::CL_SceneNode_Attach), nullptr);
  cl_hook::hook_register(0x00544790, "CL_SceneModel_AddRefLink",
                         reinterpret_cast<void*>(&cl_decomp::CL_SceneModel_AddRefLink), nullptr);
  cl_hook::hook_register(0x00547170, "CL_SceneAnimObj_Init",
                         reinterpret_cast<void*>(&cl_decomp::CL_SceneAnimObj_Init), nullptr);
  cl_hook::hook_register(0x005485e0, "CL_Material_FormatTexAnimName",
                         reinterpret_cast<void*>(&cl_decomp::CL_Material_FormatTexAnimName), nullptr);
  cl_hook::hook_register(0x00554300, "CL_SceneLight_Init",
                         reinterpret_cast<void*>(&cl_decomp::CL_SceneLight_Init), nullptr);
  cl_hook::hook_register(0x005543f0, "CL_Material_Init",
                         reinterpret_cast<void*>(&cl_decomp::CL_Material_Init), nullptr);
  cl_hook::hook_register(0x00554580, "CL_Material_Alloc",
                         reinterpret_cast<void*>(&cl_decomp::CL_Material_Alloc), nullptr);
  cl_hook::hook_register(0x00545d20, "CL_MeshGroup_AllocPrims",
                         reinterpret_cast<void*>(&cl_decomp::CL_MeshGroup_AllocPrims), nullptr);
  cl_hook::hook_register(0x00545db0, "CL_MeshGroup_BuildFromTemplate",
                         reinterpret_cast<void*>(&cl_decomp::CL_MeshGroup_BuildFromTemplate), nullptr);
  cl_hook::hook_register(0x005492f0, "CL_Shader_UsingFixedFunc",
                         reinterpret_cast<void*>(&cl_decomp::CL_Shader_UsingFixedFunc),
                         reinterpret_cast<void*>(&verify_CL_Shader_UsingFixedFunc));
  cl_hook::hook_register(0x00549300, "CL_Shader_MaxFixedMatrices",
                         reinterpret_cast<void*>(&cl_decomp::CL_Shader_MaxFixedMatrices),
                         reinterpret_cast<void*>(&verify_CL_Shader_MaxFixedMatrices));
  cl_hook::hook_register(0x00551bb0, "CL_Fvf_GetTexCoordFormat",
                         reinterpret_cast<void*>(&cl_decomp::CL_Fvf_GetTexCoordFormat), nullptr);
  cl_hook::hook_register(0x00551950, "CL_Fvf_GetVertexSize",
                         reinterpret_cast<void*>(&cl_decomp::CL_Fvf_GetVertexSize), nullptr);
  cl_hook::hook_register(0x00551a00, "CL_Fvf_GetFieldPtr",
                         reinterpret_cast<void*>(&cl_decomp::CL_Fvf_GetFieldPtr), nullptr);
  cl_hook::hook_register(0x00551b70, "CL_Fvf_GetNormalPtr",
                         reinterpret_cast<void*>(&cl_decomp::CL_Fvf_GetNormalPtr), nullptr);
  cl_hook::hook_register(0x00551b90, "CL_Fvf_GetTexCoordPtr",
                         reinterpret_cast<void*>(&cl_decomp::CL_Fvf_GetTexCoordPtr), nullptr);
  cl_hook::hook_register(0x005517d0, "CL_Vert_PackPosAndWeights",
                         reinterpret_cast<void*>(&cl_decomp::CL_Vert_PackPosAndWeights), nullptr);
  cl_hook::hook_register(0x00551340, "CL_MeshPrim_CreateBuffers",
                         reinterpret_cast<void*>(&cl_decomp::CL_MeshPrim_CreateBuffers), nullptr);
  cl_hook::hook_register(0x00545a40, "CL_SceneMeshObj_CreateAllBuffers",
                         reinterpret_cast<void*>(&cl_decomp::CL_SceneMeshObj_CreateAllBuffers), nullptr);
  cl_hook::hook_register(0x00545f60, "CL_Cpc_BuildAllMeshGroups",
                         reinterpret_cast<void*>(&cl_decomp::CL_Cpc_BuildAllMeshGroups), nullptr);
  cl_hook::hook_register(0x00545ff0, "CL_Cpc_UploadAllMeshBuffers",
                         reinterpret_cast<void*>(&cl_decomp::CL_Cpc_UploadAllMeshBuffers), nullptr);
  cl_hook::hook_register(0x00546180, "CL_Cpc_BuildSceneModel",
                         reinterpret_cast<void*>(&cl_decomp::CL_Cpc_BuildSceneModel), nullptr);
  cl_hook::hook_register(0x00551c60, "CL_MeshTemplate_Init",
                         reinterpret_cast<void*>(&cl_decomp::CL_MeshTemplate_Init), nullptr);
  cl_hook::hook_register(0x00543360, "CL_SceneModel_AllocTemplate",
                         reinterpret_cast<void*>(&cl_decomp::CL_SceneModel_AllocTemplate), nullptr);
  cl_hook::hook_register(0x005433b0, "CL_SceneObj_AllocTyped",
                         reinterpret_cast<void*>(&cl_decomp::CL_SceneObj_AllocTyped), nullptr);
  cl_hook::hook_register(0x004ec650, "CL_SceneModel_CreateAndAttach",
                         reinterpret_cast<void*>(&cl_decomp::CL_SceneModel_CreateAndAttach), nullptr);
  cl_hook::hook_register(0x004eef40, "CL_StageTile_InitTileMesh",
                         reinterpret_cast<void*>(&cl_decomp::CL_StageTile_InitTileMesh), nullptr);
  cl_hook::hook_register(0x004eefc0, "CL_Stage_LoadPacMeshes",
                         reinterpret_cast<void*>(&cl_decomp::CL_Stage_LoadPacMeshes), nullptr);

  // M2.5d verified 3D vertex/shader/mesh draw helpers
  cl_hook::hook_register(0x00544a40, "CL_D3D_DrawType1Verts",
                         reinterpret_cast<void*>(&cl_decomp::CL_D3D_DrawType1Verts), nullptr);
  cl_hook::hook_register(0x00544b70, "CL_D3D_DrawType2Verts",
                         reinterpret_cast<void*>(&cl_decomp::CL_D3D_DrawType2Verts), nullptr);
  cl_hook::hook_register(0x005493f0, "CL_D3D_SetVertexShader",
                         reinterpret_cast<void*>(&cl_decomp::CL_D3D_SetVertexShader), nullptr);
  cl_hook::hook_register(0x0054a4f0, "CL_D3D_UpdateTexCoordStream",
                         reinterpret_cast<void*>(&cl_decomp::CL_D3D_UpdateTexCoordStream), nullptr);
  cl_hook::hook_register(0x0054a690, "CL_D3D_UpdateBumpTangentStream",
                         reinterpret_cast<void*>(&cl_decomp::CL_D3D_UpdateBumpTangentStream), nullptr);
  cl_hook::hook_register(0x0054a990, "CL_D3D_ApplyStageClampModes",
                         reinterpret_cast<void*>(&cl_decomp::CL_D3D_ApplyStageClampModes), nullptr);
  cl_hook::hook_register(0x0054b2a0, "CL_D3D_DrawMeshEnvPass",
                         reinterpret_cast<void*>(&cl_decomp::CL_D3D_DrawMeshEnvPass), nullptr);
  cl_hook::hook_register(0x0054bb80, "CL_D3D_DrawMeshBumpPass",
                         reinterpret_cast<void*>(&cl_decomp::CL_D3D_DrawMeshBumpPass), nullptr);
  cl_hook::hook_register(0x0054c950, "CL_D3D_DrawMeshBasicPass",
                         reinterpret_cast<void*>(&cl_decomp::CL_D3D_DrawMeshBasicPass), nullptr);

  // M2.6a Shader init & 3D Scene PrimGroup draw dispatcher
  cl_hook::hook_register(0x00548810, "CL_D3D_CompileShaderMem",
                         reinterpret_cast<void*>(&cl_decomp::CL_D3D_CompileShaderMem), nullptr);
  cl_hook::hook_register(0x005488e0, "CL_D3D_CompileShaderFile",
                         reinterpret_cast<void*>(&cl_decomp::CL_D3D_CompileShaderFile), nullptr);
  cl_hook::hook_register(0x005489e0, "CL_D3D_InitShaders",
                         reinterpret_cast<void*>(&cl_decomp::CL_D3D_InitShaders),
                         reinterpret_cast<void*>(&verify_CL_D3D_InitShaders));
  cl_hook::hook_register(0x00549460, "CL_D3D_ClearFogVertexShaderConst",
                         reinterpret_cast<void*>(&cl_decomp::CL_D3D_ClearFogVertexShaderConst), nullptr);
  cl_hook::hook_register(0x00543bf0, "CL_Mat4_InvRigid",
                         reinterpret_cast<void*>(&cl_decomp::CL_Mat4_InvRigid), nullptr);
  cl_hook::hook_register(0x00544310, "CL_Vec3_Length",
                         reinterpret_cast<void*>(&cl_decomp::CL_Vec3_Length), nullptr);
  cl_hook::hook_register(0x005494e0, "CL_D3D_SoftwareSkinAndXform",
                         reinterpret_cast<void*>(&cl_decomp::CL_D3D_SoftwareSkinAndXform), nullptr);
  cl_hook::hook_register(0x0054a5c0, "CL_D3D_WriteShadowMeshVerts",
                         reinterpret_cast<void*>(&cl_decomp::CL_D3D_WriteShadowMeshVerts), nullptr);
  cl_hook::hook_register(0x0054a7c0, "CL_D3D_UpdateSkinTangentStream",
                         reinterpret_cast<void*>(&cl_decomp::CL_D3D_UpdateSkinTangentStream), nullptr);
  cl_hook::hook_register(0x0054aa60, "CL_D3D_CopyMorphTargetsToVB",
                         reinterpret_cast<void*>(&cl_decomp::CL_D3D_CopyMorphTargetsToVB), nullptr);
  cl_hook::hook_register(0x0054ac70, "CL_D3D_SetupMaterialTextures",
                         reinterpret_cast<void*>(&cl_decomp::CL_D3D_SetupMaterialTextures), nullptr);
  cl_hook::hook_register(0x0054afe0, "CL_D3D_DrawMeshAlphaBumpPass",
                         reinterpret_cast<void*>(&cl_decomp::CL_D3D_DrawMeshAlphaBumpPass), nullptr);
  cl_hook::hook_register(0x0054b640, "CL_D3D_DrawMeshSpecular3LightPass",
                         reinterpret_cast<void*>(&cl_decomp::CL_D3D_DrawMeshSpecular3LightPass), nullptr);
  cl_hook::hook_register(0x0054bfb0, "CL_D3D_DrawMeshDiffuse3LightPass",
                         reinterpret_cast<void*>(&cl_decomp::CL_D3D_DrawMeshDiffuse3LightPass), nullptr);
  cl_hook::hook_register(0x0054c580, "CL_D3D_DrawMeshDualTexPass",
                         reinterpret_cast<void*>(&cl_decomp::CL_D3D_DrawMeshDualTexPass), nullptr);
  cl_hook::hook_register(0x0054c7d0, "CL_D3D_DrawMeshGlossPass",
                         reinterpret_cast<void*>(&cl_decomp::CL_D3D_DrawMeshGlossPass), nullptr);
  cl_hook::hook_register(0x0054ca50, "CL_D3D_DrawMeshShadowPass",
                         reinterpret_cast<void*>(&cl_decomp::CL_D3D_DrawMeshShadowPass), nullptr);
  cl_hook::hook_register(0x0054cbb0, "CL_D3D_TransformLightsToObjectSpace",
                         reinterpret_cast<void*>(&cl_decomp::CL_D3D_TransformLightsToObjectSpace), nullptr);
  cl_hook::hook_register(0x0054ceb0, "CL_D3D_SetupFogParams",
                         reinterpret_cast<void*>(&cl_decomp::CL_D3D_SetupFogParams), nullptr);
  cl_hook::hook_register(0x0054cff0, "CL_D3D_SetWorldMatrixStates",
                         reinterpret_cast<void*>(&cl_decomp::CL_D3D_SetWorldMatrixStates), nullptr);
  cl_hook::hook_register(0x0054d050, "CL_D3D_PrepareMeshAndMorphs",
                         reinterpret_cast<void*>(&cl_decomp::CL_D3D_PrepareMeshAndMorphs), nullptr);
  cl_hook::hook_register(0x0054d260, "CL_Scene_DrawPrimGroup",
                         reinterpret_cast<void*>(&cl_decomp::CL_Scene_DrawPrimGroup), nullptr);

  // M2.6b Animation Curve Evaluators, Scene Model Renderer & Skeletal Keyframe Engine
  cl_hook::hook_register(0x00553fc0, "CL_AnimCurve_HermiteBasis",
                         reinterpret_cast<void*>(&cl_decomp::CL_AnimCurve_HermiteBasis), nullptr);
  cl_hook::hook_register(0x00553ac0, "CL_AnimCurve_EvalFloat",
                         reinterpret_cast<void*>(&cl_decomp::CL_AnimCurve_EvalFloat), nullptr);
  cl_hook::hook_register(0x00554010, "CL_AnimCurve_EvalIntTime",
                         reinterpret_cast<void*>(&cl_decomp::CL_AnimCurve_EvalIntTime), nullptr);
  cl_hook::hook_register(0x005542c0, "CL_AnimCurve_Eval",
                         reinterpret_cast<void*>(&cl_decomp::CL_AnimCurve_Eval), nullptr);
  cl_hook::hook_register(0x005536c0, "CL_MatAnim_InitColor",
                         reinterpret_cast<void*>(&cl_decomp::CL_MatAnim_InitColor), nullptr);
  cl_hook::hook_register(0x005486e0, "CL_Material_StepTexAnimFrame",
                         reinterpret_cast<void*>(&cl_decomp::CL_Material_StepTexAnimFrame), nullptr);
  cl_hook::hook_register(0x00548730, "CL_Anim_EvalScalar",
                         reinterpret_cast<void*>(&cl_decomp::CL_Anim_EvalScalar), nullptr);
  cl_hook::hook_register(0x00548760, "CL_Anim_EvalVec3",
                         reinterpret_cast<void*>(&cl_decomp::CL_Anim_EvalVec3), nullptr);
  cl_hook::hook_register(0x0054fc50, "CL_Scene_UpdateMaterialAnim",
                         reinterpret_cast<void*>(&cl_decomp::CL_Scene_UpdateMaterialAnim), nullptr);
  cl_hook::hook_register(0x00545a10, "CL_SceneMeshObj_IsVisible",
                         reinterpret_cast<void*>(&cl_decomp::CL_SceneMeshObj_IsVisible), nullptr);
  cl_hook::hook_register(0x00546070, "CL_SceneMeshObj_ClearDraws",
                         reinterpret_cast<void*>(&cl_decomp::CL_SceneMeshObj_ClearDraws), nullptr);
  cl_hook::hook_register(0x00546130, "CL_Scene_ClearRenderFlags",
                         reinterpret_cast<void*>(&cl_decomp::CL_Scene_ClearRenderFlags), nullptr);
  cl_hook::hook_register(0x005471a0, "CL_SceneMeshObj_CullAABB",
                         reinterpret_cast<void*>(&cl_decomp::CL_SceneMeshObj_CullAABB), nullptr);
  cl_hook::hook_register(0x005479e0, "CL_SceneMeshObj_GatherBlendTracks",
                         reinterpret_cast<void*>(&cl_decomp::CL_SceneMeshObj_GatherBlendTracks), nullptr);
  cl_hook::hook_register(0x00547b60, "CL_SceneMeshObj_BuildBonePalette",
                         reinterpret_cast<void*>(&cl_decomp::CL_SceneMeshObj_BuildBonePalette), nullptr);
  cl_hook::hook_register(0x00547540, "CL_SceneMeshObj_Render",
                         reinterpret_cast<void*>(&cl_decomp::CL_SceneMeshObj_Render), nullptr);
  cl_hook::hook_register(0x00546ba0, "CL_Scene_RenderModel",
                         reinterpret_cast<void*>(&cl_decomp::CL_Scene_RenderModel), nullptr);
  cl_hook::hook_register(0x00548470, "CL_D3D_LightEnable",
                         reinterpret_cast<void*>(&cl_decomp::CL_D3D_LightEnable), nullptr);
  cl_hook::hook_register(0x00543ba0, "CL_Mat4_Copy",
                         reinterpret_cast<void*>(&cl_decomp::CL_Mat4_Copy), nullptr);
  cl_hook::hook_register(0x00543bd0, "CL_Mat4_MulRev",
                         reinterpret_cast<void*>(&cl_decomp::CL_Mat4_MulRev), nullptr);
  cl_hook::hook_register(0x00543e20, "CL_Vec3_Sub",
                         reinterpret_cast<void*>(&cl_decomp::CL_Vec3_Sub), nullptr);
  cl_hook::hook_register(0x00543e70, "CL_Vec3_TransformPoint4x3",
                         reinterpret_cast<void*>(&cl_decomp::CL_Vec3_TransformPoint4x3), nullptr);
  cl_hook::hook_register(0x00544000, "CL_Vec3_Clamp",
                         reinterpret_cast<void*>(&cl_decomp::CL_Vec3_Clamp), nullptr);
  cl_hook::hook_register(0x005440c0, "CL_Vec4_Copy",
                         reinterpret_cast<void*>(&cl_decomp::CL_Vec4_Copy), nullptr);
  cl_hook::hook_register(0x005440e0, "CL_Vec4_Add",
                         reinterpret_cast<void*>(&cl_decomp::CL_Vec4_Add), nullptr);
  cl_hook::hook_register(0x00544140, "CL_Vec4_Sub",
                         reinterpret_cast<void*>(&cl_decomp::CL_Vec4_Sub), nullptr);
  cl_hook::hook_register(0x00544350, "CL_Vec4_Mul",
                         reinterpret_cast<void*>(&cl_decomp::CL_Vec4_Mul), nullptr);
  cl_hook::hook_register(0x00544380, "CL_Vec4_Scale",
                         reinterpret_cast<void*>(&cl_decomp::CL_Vec4_Scale), nullptr);
  cl_hook::hook_register(0x004ee210, "CL_Cpc_BuildSkeletonNodes",
                         reinterpret_cast<void*>(&cl_decomp::CL_Cpc_BuildSkeletonNodes), nullptr);
  cl_hook::hook_register(0x004ef630, "CL_BoneNode_Alloc",
                         reinterpret_cast<void*>(&cl_decomp::CL_BoneNode_Alloc), nullptr);
  cl_hook::hook_register(0x004ef750, "CL_Cpc_FindKeyframe",
                         reinterpret_cast<void*>(&cl_decomp::CL_Cpc_FindKeyframe), nullptr);
  cl_hook::hook_register(0x004ef990, "CL_Skeleton_ResetAll",
                         reinterpret_cast<void*>(&cl_decomp::CL_Skeleton_ResetAll), nullptr);
  cl_hook::hook_register(0x004efb60, "CL_Cpc_SetMotionClip",
                         reinterpret_cast<void*>(&cl_decomp::CL_Cpc_SetMotionClip), nullptr);
  cl_hook::hook_register(0x004f08d0, "CL_Cpc_StepMotionTime",
                         reinterpret_cast<void*>(&cl_decomp::CL_Cpc_StepMotionTime), nullptr);
  cl_hook::hook_register(0x004f0c70, "CL_Cpc_EvalTrackPose",
                         reinterpret_cast<void*>(&cl_decomp::CL_Cpc_EvalTrackPose), nullptr);
  cl_hook::hook_register(0x004f1730, "CL_Cpc_EvalAllKeyframes",
                         reinterpret_cast<void*>(&cl_decomp::CL_Cpc_EvalAllKeyframes), nullptr);
  cl_hook::hook_register(0x004f0d00, "CL_Cpc_EvalTrackQuaternion",
                         reinterpret_cast<void*>(&cl_decomp::CL_Cpc_EvalTrackQuaternion), nullptr);
  cl_hook::hook_register(0x004f0eb0, "CL_Cpc_EvalTrackEuler",
                         reinterpret_cast<void*>(&cl_decomp::CL_Cpc_EvalTrackEuler), nullptr);
  cl_hook::hook_register(0x004f11a0, "CL_Cpc_AdvanceMotionBlend",
                         reinterpret_cast<void*>(&cl_decomp::CL_Cpc_AdvanceMotionBlend), nullptr);
  cl_hook::hook_register(0x004f1d10, "CL_Cpc_ApplyRootPose",
                         reinterpret_cast<void*>(&cl_decomp::CL_Cpc_ApplyRootPose), nullptr);
  cl_hook::hook_register(0x004f1e60, "CL_Cpc_ComputeRootWorldMatrix",
                         reinterpret_cast<void*>(&cl_decomp::CL_Cpc_ComputeRootWorldMatrix), nullptr);
}

} // namespace

extern "C" HRESULT WINAPI CL_DirectInput8Create(
    HINSTANCE hinst, DWORD dwVersion, const void* riidltf, void** ppvOut, void* punkOuter) {
  cl_hook::hook_log("[dinput8] DirectInput8Create(hinst=%p, ver=0x%04lx, ppvOut=%p)\n",
                    static_cast<void*>(hinst), static_cast<unsigned long>(dwVersion),
                    static_cast<void*>(ppvOut));
  if (!load_real_dinput8()) {
    return E_FAIL;
  }
  HRESULT hr = g_real_DirectInput8Create(hinst, dwVersion, riidltf, ppvOut, punkOuter);
  cl_hook::hook_log("[dinput8] -> hr=0x%08lx\n", static_cast<unsigned long>(hr));
  return hr;
}

BOOL WINAPI DllMain(HINSTANCE hinstDLL, DWORD fdwReason, LPVOID lpvReserved) {
  (void)lpvReserved;
  if (fdwReason == DLL_PROCESS_ATTACH) {
    DisableThreadLibraryCalls(hinstDLL);
    cl_hook::hook_init(hinstDLL);
    cl_hook::hook_log("[boot] ChaosLegion decomp dinput8 proxy attached (exe_base=%p)\n",
                      static_cast<void*>(GetModuleHandleA(nullptr)));
    register_all_hooks();
    cl_hook::hook_apply_all();
  } else if (fdwReason == DLL_PROCESS_DETACH) {
    cl_hook::hook_log("[verify] Summary: calls=%d matches=%d mismatches=%d\n",
                      g_verify_calls, g_verify_matches, g_verify_mismatches);
    cl_decomp::CL_TraceClose();
    cl_hook::hook_shutdown();
    if (g_real_dinput8) {
      FreeLibrary(g_real_dinput8);
      g_real_dinput8 = nullptr;
    }
  }
  return TRUE;
}

#endif // CL_REFERENCE_TRACE_ONLY
