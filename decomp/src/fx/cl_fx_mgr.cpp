#include "cl_types.h"
#include "cl_globals.h"
#include "cl_platform.h"

#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <cstring>

namespace cl_decomp {

extern "C" void      CL_CDECL CL_Mat4_Identity(float* out);
extern "C" void      CL_CDECL CL_Vec3_TransformCoordMatFirst(float* out, const float* m, const float* v);
extern "C" void      CL_CDECL CL_Vec3_ScaleKeepW(float* out4, const float* in4, float s);
extern "C" void      CL_CDECL CL_Color_LerpRgba(float* out, const float* c0, const float* c1, float t);
extern "C" uintptr_t CL_CDECL CL_2DTex_LoadFile(const char* path, uint32_t flags);
extern "C" void*     CL_CDECL CL_TexObj_GetD3DTex(void* tex_entry);
extern "C" uint64_t  CL_CDECL CL_Stage_EvalFloor(float* floor_out, const float* pos);
extern "C" void*     CL_CDECL CL_Handle_Resolve(uint32_t handle);
extern "C" void      CL_CDECL CL_Sound_PlayActorCatSe(
    uint32_t cat, int32_t idx, const float* pos, void* actor_obj);
extern "C" void      CL_CDECL CL_Sound_PlayActorBoneSe(
    uint32_t se_id, void* actor_obj, int32_t bone_idx, uint32_t flags_arg);
extern "C" void      CL_CDECL CL_Gcs_QueueBanner(uint32_t banner_id);
extern "C" void      CL_CDECL CL_Camera_AddShake(
    int32_t slot_idx, const float* pos4, float radius, float freq, float amp,
    int16_t dur, float falloff);
extern "C" void      CL_CDECL CL_Fx_HermiteEval(
    float* out4, const float* p0, const float* d0,
    const float* p1, const float* d1, float t);
extern "C" uint32_t  CL_CDECL CL_Rand16(void);
extern "C" void      CL_CDECL CL_FxTask_ResetAll(void);
extern "C" void*     CL_CDECL CL_Fx_SpawnShockwave(const float* pos);
extern "C" int32_t   CL_CDECL CL_Gs_EmitPacketRegs_00494c80(uintptr_t out_pkt); // 0x00494c80
extern "C" uint32_t  CL_CDECL CL_Pad_SetVibration(int32_t, int32_t, int32_t, int32_t, int32_t); // 0x00578ec0
extern "C" void      CL_CDECL CL_GameMode_DummyIdle(void); // 0x0044e2c0
extern "C" void      CL_CDECL CL_Unk004a3c30(int32_t mode, uintptr_t pkt); // 0x004a3c30
extern "C" void      CL_CDECL CL_Unk0049aed0(int16_t* state); // 0x0049aed0
extern "C" void      CL_CDECL CL_Unk0049aef0(void* obj); // 0x0049aef0
extern "C" void      CL_CDECL CL_Fx_Step6BouncingParticles(void* work_ptr); // 0x0049af10
extern "C" int32_t   CL_CDECL CL_Gs_EmitPacketRegs_0049a770(uintptr_t out_pkt); // 0x0049a770
extern "C" int32_t   CL_CDECL CL_Fx_DrawHitSparkRings0049ab20(void* obj, uintptr_t out_pkt); // 0x0049ab20
extern "C" int32_t   CL_CDECL CL_Fx_DrawHitSparkSplash0049aff0(void* obj, uintptr_t out_pkt); // 0x0049aff0
extern "C" uint8_t   CL_CDECL CL_SoulOrb_KindToColorIdx(int32_t kind); // 0x004fab50
extern "C" void      CL_CDECL CL_Vec4_Add(float* out, const float* a, const float* b);
extern "C" void      CL_CDECL CL_Vec4_Copy(void* dst, const void* src);
extern "C" void      CL_CDECL CL_Mat4_Copy(void* dst, const void* src);
extern "C" void*     CL_CDECL CL_Actor_AllocProjectile(uint32_t owner_h, uint8_t grp, int32_t extra_sz, int32_t team, uint16_t slot_id);
extern "C" void      CL_CDECL CL_Actor_ResetCombatFlags(void* actor, uint8_t keep);
extern "C" void      CL_CDECL CL_Hitbox_EnableAtkSlot(void* actor_obj, const uint32_t* entry, int32_t slot, int32_t has_trail);
extern "C" void      CL_CDECL CL_Vec3_ScaleRaw(float* out, const float* v, float scale);
extern "C" void      CL_CDECL CL_Vec3_NormalizeVec4(float* out, const float* in);
extern "C" void      CL_CDECL CL_Vec4_Mul(float* out, const float* a, const float* b);
extern "C" void      CL_CDECL CL_Mat4_TransformVec4W(int32_t* out4, const float* mat16, const float* in4, int32_t no_fix16);
extern "C" int32_t   CL_CDECL CL_DepthFadeAlpha(int32_t w_fix16);
extern "C" void      CL_CDECL CL_Vec3_Add(float* out, const float* a, const float* b);
extern "C" void      CL_CDECL CL_Vec3_Copy(uint32_t* dst, const uint32_t* src);
extern "C" void      CL_CDECL CL_Vec4_Sub(float* out, const float* a, const float* b);
extern "C" void      CL_CDECL CL_Vec4_Scale(float* out, const float* v, float scale);
extern "C" float*    CL_CDECL CL_Mat4_Transpose(float* out, const float* in);
extern "C" void      CL_CDECL CL_Vec3_MulElem(float* out, const float* a, const float* b);
extern "C" void      CL_CDECL CL_Gs_InvalidateRegCache(void);
extern "C" void      CL_CDECL CL_WrapAnglePi(float* ang);
extern "C" void      CL_CDECL CL_Vec3_CrossVec4(float* out, const float* a, const float* b);
extern "C" int32_t   CL_CDECL CL_Gs_WriteReg(uint32_t reg, int32_t ctx, uint32_t lo, uint32_t hi, uintptr_t out_pkt); // 0x00484e30
extern "C" uint32_t  CL_CDECL CL_D3D_PrepareAdditiveRenderState(void); // 0x00485760
extern "C" void      CL_CDECL CL_D3D_PrepareAdditive814(uint32_t);     // 0x00499f20
extern "C" void      CL_CDECL CL_D3D_PrepareAdditive854(uint32_t);     // 0x004b0600
extern "C" void      CL_CDECL CL_NoOpLog(void);                        // 0x00405ba0
extern "C" void      CL_CDECL CL_Vec3_AddProxy(float* out, const float* a, const float* b);
extern "C" void      CL_CDECL CL_Fx_RandVec3Signed(float* out4, float range);
extern "C" int32_t   CL_CDECL CL_Fx_Log2Pow2RoundUp(int32_t v);
extern "C" uint8_t*  CL_CDECL CL_HudSpritePoolA_Alloc(void);
extern "C" void      CL_CDECL CL_HudSpritePoolA_Free(uint8_t* ent);
extern "C" void      CL_CDECL CL_Vec3_NormalizeScaleCopyW(float* out4, const float* in4, float scale);
extern "C" void      CL_CDECL CL_Mat4_InvRigid(float* out, const float* in);
extern "C" void      CL_CDECL CL_LightRig_SyncSceneLights(uint8_t* rig);
extern "C" float     CL_CDECL CL_Vec3_Length(const float* v);
extern "C" void      CL_CDECL CL_Stage_BindActorSlot(uint8_t* actor, const float* pos);
extern "C" uint32_t  CL_CDECL CL_D3D_PrepareAdditiveRenderState(void);
extern "C" uint32_t  CL_CDECL CL_Actor_GetTargetBoneVec(void* actor_obj, uint32_t* out2, int32_t bone_idx);
extern "C" void      CL_CDECL CL_Mat4_BuildCameraInvPose(uint8_t* obj);                                  // 0x004eb110
extern "C" void      CL_CDECL CL_Mat4_SetRowsAddPosProxy(float* out, const float* m_in, const float* pos4); // 0x004eb2c0
extern "C" void      CL_CDECL CL_Mat4_MulRevProxy(float* out, const float* a, const float* b);           // 0x004eb2e0
extern "C" void      CL_CDECL CL_Mat4_MulRotZProxy(float* out, const float* in, float angle);            // 0x004eb260
extern "C" void      CL_CDECL CL_Mat4_Identity(float* out);                                              // 0x00543ce0
extern "C" void      CL_CDECL CL_Input_Noop(void);                                                       // 0x00432d50
extern "C" void      CL_CDECL CL_2DPrim_ResetBatchZProxy(uint32_t flags);                                // 0x004e1400
extern "C" uint32_t  CL_CDECL CL_Fx_DrawRibbonRing(
    const float* mvp, const float* inv_view, float half_w,
    const float* pts_ring, uint8_t ring_bits, uint32_t head_idx,
    int32_t count, const float* uv_rect, const float* col_rect,
    uint8_t blend_mode, uint32_t arg11);                                                                 // 0x004e1130
extern "C" void      CL_CDECL CL_Unk004e0d00(void);                                                      // 0x004e0d00
extern "C" uint32_t  CL_CDECL CL_ScreenVerts_PushTrisStruct48(const float* mat16, const uint8_t* vbuf48, uint32_t flags, int32_t vert_count); // 0x00485810
extern "C" void      CL_CDECL CL_Fx_RandJitterPos(float* out4, const float* base4, float range);         // 0x004eb440
extern "C" void      CL_CDECL CL_Mat4_MulElem4(float* out, const float* a, const float* b);              // 0x004ebca0

namespace {

// helper: unaligned uint32 read
inline uint32_t rd_u32(const void* b, size_t off) {
  uint32_t v = 0U;
  std::memcpy(&v, static_cast<const uint8_t*>(b) + off, 4U);
  return v;
}
// helper: unaligned uint16 read
inline uint16_t rd_u16(const void* b, size_t off) {
  uint16_t v = 0U;
  std::memcpy(&v, static_cast<const uint8_t*>(b) + off, 2U);
  return v;
}
// helper: unaligned float read
inline float rd_f32(const void* b, size_t off) {
  float v = 0.0f;
  std::memcpy(&v, static_cast<const uint8_t*>(b) + off, 4U);
  return v;
}
// helper: unaligned uint16 write
inline void wr_u16(void* b, size_t off, uint16_t v) {
  std::memcpy(static_cast<uint8_t*>(b) + off, &v, 2U);
}
inline void wr_u32(void* b, size_t off, uint32_t v) {
  std::memcpy(static_cast<uint8_t*>(b) + off, &v, 4U);
}
// helper: global byte slot lookup in menu/game work block
inline uint8_t* menu_slot_u8(uint32_t va) {
  return reinterpret_cast<uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_MenuSlotData, 0x00ad2a38)) +
         (va - 0x00ad2a38U);
}
// helper: mission config buffer byte accessor
inline uint8_t* mc_u8() {
  return reinterpret_cast<uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_MissionConfigWork, 0x00ad9b30));
}

// ---------------------------------------------------------------------------
// Authentic sword/weapon trail definition table from 0x005d5248..0x005d534b
// ---------------------------------------------------------------------------
struct CLSlashFxDef {
  uint8_t  bone_idx;
  uint8_t  pad;
  uint16_t trail_len;
  uint16_t flags;
  uint8_t  r;
  uint8_t  g;
  uint8_t  b;
  uint8_t  a;
  uint32_t p0_hex[4];
  uint32_t p1_hex[4];
};

static const CLSlashFxDef kSlashFxDefs[5] = {
  { 0x0fU, 0U, 28U, 0x0823U, 128U, 128U, 128U, 128U,
    { 0xbf4cccccU, 0x3dccccccU, 0xc0000000U, 0x3f800000U },
    { 0xbf4cccccU, 0x3dccccccU, 0xc13cccccU, 0x3f800000U } },
  { 0x06U, 0U, 48U, 0x0231U,  48U,  80U,  80U, 128U,
    { 0x41200000U, 0x00000000U, 0xbf800000U, 0x3f800000U },
    { 0x42580000U, 0x00000000U, 0xbf800000U, 0x3f800000U } },
  { 0x0bU, 0U, 12U, 0x0431U,  48U,  80U,  80U, 128U,
    { 0xbf800000U, 0xbeccccccU, 0x00000000U, 0x3f800000U },
    { 0x40a00000U, 0xbeccccccU, 0x00000000U, 0x3f800000U } },
  { 0x15U, 0U, 24U, 0x0841U,  26U,  20U,  16U,  96U,
    { 0x00000000U, 0x00000000U, 0x00000000U, 0x3f800000U },
    { 0x00000000U, 0x40a00000U, 0x00000000U, 0x3f800000U } },
  { 0x12U, 0U, 24U, 0x0841U,  26U,  20U,  16U,  96U,
    { 0x00000000U, 0x00000000U, 0x00000000U, 0x3f800000U },
    { 0x00000000U, 0x40a00000U, 0x00000000U, 0x3f800000U } },
};

// ---------------------------------------------------------------------------
// 0x004ea010..0x004ea2d0 Unified FX Task & Work Pool (0x00a64200..0x00a6717f)
// Exact 0xf0-byte 32-bit layout matching ChaosLegion.exe!
// ---------------------------------------------------------------------------
struct CLFxRawTask;
typedef void (CL_CDECL *FxRawTaskFn)(CLFxRawTask* task);

template <typename T>
struct CLFxPtr32 {
  uint32_t h;
  T* get() const { return cl_ptr32_decode<T>(h); }
  operator T*() const { return get(); }
  template <typename U>
  explicit operator U*() const { return cl_ptr32_decode<U>(h); }
  T* operator->() const { return get(); }
  CLFxPtr32& operator=(T* p) {
    h = cl_ptr32_encode(reinterpret_cast<const void*>(p));
    return *this;
  }
  CLFxPtr32& operator=(std::nullptr_t) {
    h = 0U;
    return *this;
  }
  bool operator==(std::nullptr_t) const { return h == 0U; }
  bool operator!=(std::nullptr_t) const { return h != 0U; }
  explicit operator bool() const { return h != 0U; }
};

template <typename FnPtr>
struct CLFxFnPtr32 {
  uint32_t h;
  FnPtr get() const { return reinterpret_cast<FnPtr>(cl_ptr32_decode<void>(h)); }
  operator FnPtr() const { return get(); }
  CLFxFnPtr32& operator=(FnPtr p) {
    h = cl_ptr32_encode(reinterpret_cast<const void*>(p));
    return *this;
  }
  CLFxFnPtr32& operator=(std::nullptr_t) {
    h = 0U;
    return *this;
  }
  bool operator==(std::nullptr_t) const { return h == 0U; }
  bool operator!=(std::nullptr_t) const { return h != 0U; }
  explicit operator bool() const { return h != 0U; }
  void operator()(CLFxRawTask* t) const { get()(t); }
};

struct CLFxRawTask {
  CLFxFnPtr32<FxRawTaskFn> tick_fn;     // +0x00
  CLFxFnPtr32<FxRawTaskFn> cleanup_fn;  // +0x04
  uint16_t                 id;          // +0x08
  uint16_t                 type_id;     // +0x0a
  uint8_t                  pad0c;       // +0x0c
  uint8_t                  inited;      // +0x0d
  uint8_t                  pad0e[6];    // +0x0e..+0x13
  uint8_t                  state;       // +0x14 (0=init, 1=active, 2=ending, 3=free)
  uint8_t                  pad15[0x1b]; // +0x15..+0x2f
  float                    pos[4];      // +0x30..+0x3f
  uint8_t                  pad40[0x90]; // +0x40..+0xcf
  uint32_t                 actor_id;    // +0xd0
  uint8_t                  pad_d4[0x0c];// +0xd4..+0xdf
  CLFxPtr32<CLFxRawTask>   prev;        // +0xe0
  CLFxPtr32<CLFxRawTask>   next;        // +0xe4
  int16_t                  group;       // +0xe8
  int16_t                  prio;        // +0xea
  CLFxPtr32<void>          work;        // +0xec
};
static_assert(sizeof(CLFxRawTask) == 0xf0U, "CLFxRawTask must match 0xf0-byte exe layout");

static constexpr int32_t kMaxRawFxTasks = 48; // 0x30 slots in 0x00a64208..0x00a66f07
static uint32_t    g_FxDrawCount = 0U;
static bool        g_FxInited = false;
#define g_SoulCrestWaveSeq_009382f0 CL_GLOBAL_VAR(uint32_t, g_SoulCrestWaveSeq_009382f0, 0x009382f0)

// 0x004ebaa0 particle element (stride 0x20: pos[4], vel[3], age i16, max_age i16)
struct FxParticle32 {
  float   pos[4];
  float   vel[3];
  int16_t age;
  int16_t max_age;
};

static const float kQuad005d534c[4][2] = {
  {  1.0f,  1.0f }, { -1.0f,  1.0f }, {  1.0f, -1.0f }, { -1.0f, -1.0f }
};

// 0x004eb370 FUN_004eb370 (CL_Fx_RandScale)
// @verified: emu_ab
// @vita: yes
extern "C" float CL_CDECL CL_Fx_RandScale(float scale) {
  const uint16_t u = static_cast<uint16_t>(CL_Rand16() & 0xffffU);
  return static_cast<float>(u) * scale * 1.5259022e-05f;
}

// 0x004eb390 FUN_004eb390 (CL_Fx_RandMod)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_Fx_RandMod(int32_t max_val) {
  const uint16_t u = static_cast<uint16_t>(CL_Rand16() & 0xffffU);
  return static_cast<int32_t>(u % static_cast<uint32_t>(max_val + 1));
}

// 0x004eb300 FUN_004eb300 (CL_Fx_Vec3TransformCoordMat)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Fx_Vec3TransformCoordMat(float* out4, const float* m, const float* v4) {
  CL_Vec3_TransformCoordMatFirst(out4, m, v4);
}

extern "C" void* CL_CDECL CL_VfsPool_Alloc(uint32_t size, int32_t list_idx); // 0x004ef540
extern "C" void  CL_CDECL CL_VfsPool_Free(void* ptr, int32_t list_idx);      // 0x004ef5b0

// 0x004938a0 LAB_004938a0 (CL_FxCleanup_FreeWork2)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_FxCleanup_FreeWork2(void* task_ptr) {
  CLFxRawTask* task = static_cast<CLFxRawTask*>(task_ptr);
  void* w = task->work.get();
  if (w != nullptr) { // 0x4938aa: test %eax,%eax; je 0x4938b9
    CL_VfsPool_Free(w, 2);
  }
}

// helper: typed wrapper for CL_FxCleanup_FreeWork2
static void CL_CDECL fx_cleanup_free_work2_004938a0(CLFxRawTask* task) {
  CL_FxCleanup_FreeWork2(task);
}

// 0x004ea2d0 FUN_004ea2d0 (CL_FxTask_UnlinkRaw)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL fx_task_unlink_004ea2d0(CLFxRawTask* task) {
  uint8_t* pool = CL_GLOBAL_PTR(uint8_t, g_ActorRenderPool, 0x00a64200);
  uint32_t* heads = reinterpret_cast<uint32_t*>(pool + (0x00a66f08U - 0x00a64200U));
  uint32_t* tails = reinterpret_cast<uint32_t*>(pool + (0x00a66f20U - 0x00a64200U));
  CLFxRawTask* prev_p = task->prev.get();
  if (prev_p != nullptr) { // 0x4ea2da: test %ecx,%ecx; je 0x4ea2ec
    prev_p->next.h = task->next.h;
  } else {
    const int32_t list_idx = static_cast<int32_t>(task->group) * 3 + static_cast<int32_t>(task->prio);
    heads[list_idx] = task->next.h;
  }
  CLFxRawTask* next_p = task->next.get();
  if (next_p != nullptr) { // 0x4ea312: test %ecx,%ecx; je 0x4ea323
    next_p->prev.h = task->prev.h;
  } else {
    const int32_t list_idx = static_cast<int32_t>(task->group) * 3 + static_cast<int32_t>(task->prio);
    tails[list_idx] = task->prev.h;
  }
}

// 0x004ea220 FUN_004ea220 (CL_FxTask_LinkTailRaw)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL fx_task_link_tail_004ea220(CLFxRawTask* task) {
  uint8_t* pool = CL_GLOBAL_PTR(uint8_t, g_ActorRenderPool, 0x00a64200);
  uint32_t* heads = reinterpret_cast<uint32_t*>(pool + (0x00a66f08U - 0x00a64200U));
  uint32_t* tails = reinterpret_cast<uint32_t*>(pool + (0x00a66f20U - 0x00a64200U));
  const int32_t list_idx = static_cast<int32_t>(task->group) * 3 + static_cast<int32_t>(task->prio);
  const uint32_t task_h = cl_ptr32_encode(task);
  const uint32_t tail_h = tails[list_idx];
  if (tail_h != 0U) {
    task->prev.h = tail_h;
    cl_ptr32_decode<CLFxRawTask>(tail_h)->next.h = task_h;
  } else {
    heads[list_idx] = task_h;
    task->prev.h = 0U;
  }
  task->next.h = 0U;
  tails[list_idx] = task_h;
}

// 0x004ea290 FUN_004ea290 (CL_FxTask_FreeRaw)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_FxTask_FreeRaw(void* task_ptr) {
  CLFxRawTask* task = static_cast<CLFxRawTask*>(task_ptr);
  if (task->inited != 0U && task->cleanup_fn.h != 0U) {
    task->cleanup_fn(task);
  }
  fx_task_unlink_004ea2d0(task);
  uint8_t* pool = CL_GLOBAL_PTR(uint8_t, g_ActorRenderPool, 0x00a64200);
  int32_t& free_cnt = *reinterpret_cast<int32_t*>(pool + (0x00a66f38U - 0x00a64200U));
  uint32_t* free_stack = reinterpret_cast<uint32_t*>(pool + (0x00a670c0U - 0x00a64200U));
  free_stack[free_cnt] = cl_ptr32_encode(task);
  free_cnt = free_cnt + 1;
}

static float s_sin512_006013a8[512]{};
static float s_cos512_006011a8[512]{};

// 0x004ea140 FUN_004ea140 (CL_FxTask_AllocRaw)
// @verified: emu_ab
// @vita: yes
extern "C" void* CL_CDECL CL_FxTask_AllocRaw(int32_t group, int32_t prio, uint16_t type_id) {
  uint8_t* pool = CL_GLOBAL_PTR(uint8_t, g_ActorRenderPool, 0x00a64200);
  int32_t& free_cnt = *reinterpret_cast<int32_t*>(pool + (0x00a66f38U - 0x00a64200U));
  uint32_t* free_stack = reinterpret_cast<uint32_t*>(pool + (0x00a670c0U - 0x00a64200U));
  if (((free_cnt == 0) || (prio != 0)) && ((free_cnt < 0x11) || (prio < 1))) {
    return nullptr;
  }
  free_cnt = free_cnt - 1;
  CLFxRawTask* t = cl_ptr32_decode<CLFxRawTask>(free_stack[free_cnt]);
  std::memset(t, 0, sizeof(CLFxRawTask));
  if (group < 0) {
    const uint32_t p_idx = static_cast<uint32_t>(
        reinterpret_cast<const uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_Player0Buf, 0x00ad9f28))[0x20U]);
    t->group = (*menu_slot_u8(0x00ad2e8cU + p_idx * 0x12a4U) == 2U) ? 1 : 0;
  } else {
    t->group = static_cast<int16_t>(group);
  }
  t->prio = static_cast<int16_t>(prio);
  t->type_id = type_id;
  uint64_t& id_cnt = *reinterpret_cast<uint64_t*>(pool);
  t->id = static_cast<uint16_t>(id_cnt);
  id_cnt = id_cnt + 1ULL;
  fx_task_link_tail_004ea220(t);
  t->state = 0U;
  t->work.h = 0U;
  t->inited = 0U;
  return t;
}

// ---------------------------------------------------------------------------
// Per-task step (phase 0) and draw (phase 2) on unified CLFxRawTask pool
// ---------------------------------------------------------------------------
extern "C" void     CL_CDECL CL_Mat4_TransformPointsFixed(int32_t* out_pts, const float* m, const float* in_pts, int32_t count, int32_t flag); // 0x004f6d70
extern "C" uint64_t CL_CDECL CL_Color_CountOverflows(const uint32_t* arr, int64_t count);                                                      // 0x004fb320
extern "C" void     CL_CDECL CL_Fx_ProjectIntToScreen(float* out4, const int32_t* in4);                                                        // 0x004f71f0
extern "C" void     CL_CDECL CL_Color_UnpackIntRgba(float* out4, const int32_t* in4);                                                          // 0x004f7430
extern "C" void     CL_CDECL CL_Vec3_CopyXYSetZ1(float* out3, const float* in2);                                                               // 0x004f7600

// 0x004e07f0 FUN_004e07f0 (CL_Fx_EmitSprite2Verts)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Fx_EmitSprite2Verts(
    const float* mat, const float* pos_pts, const float* uv_pts, const int32_t* col_pts) {
  int32_t* tmp_fix = CL_GLOBAL_PTR(int32_t, g_TempFixedVerts_00ac6d58, 0x00ac6d58);
  CL_Mat4_TransformPointsFixed(tmp_fix, mat, pos_pts, 2, 1);
  if (CL_Color_CountOverflows(reinterpret_cast<const uint32_t*>(tmp_fix), 2LL) != 0ULL) {
    return 0U;
  }
  uint8_t* vbuf3 = CL_GLOBAL_PTR(uint8_t, g_2DVertBuf3, 0x00ab0d58);
  int32_t& idx_cnt = CL_GLOBAL_VAR(int32_t, g_2DPrimIdxCount, 0x00a5d16c);
  for (int32_t i = 0; i < 2; ++i) {
    float proj[4]{};
    CL_Fx_ProjectIntToScreen(proj, tmp_fix + i * 4);
    uint8_t* dst = vbuf3 + static_cast<size_t>(idx_cnt + i) * 0x2cU;
    std::memcpy(dst + 0x00U, proj, 12U);
    const float one = 1.0f;
    std::memcpy(dst + 0x0cU, &one, 4U);
    CL_Color_UnpackIntRgba(reinterpret_cast<float*>(dst + 0x10U), col_pts + i * 4);
    CL_Vec3_CopyXYSetZ1(reinterpret_cast<float*>(dst + 0x20U), uv_pts + i * 4);
  }
  idx_cnt += 2;
  ++g_FxDrawCount;
  return 0U;
}

// 0x004a3360 FUN_004a3360 (CL_Fx_SubdivideSlashTrail)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL slash_trail_subdivide_004a3360(uint8_t* w, const float* pts_in, int32_t subdivs) {
  int16_t count = 0, head = 0, prev_head = 0;
  std::memcpy(&count, w + 0x0cU, 2U);
  std::memcpy(&head, w + 0x0eU, 2U);
  std::memcpy(&prev_head, w + 0x10U, 2U);
  if (count == 0) {
    for (int32_t k = 0; k < 2; ++k) {
      CL_Vec4_Copy(w + static_cast<size_t>(k + 0x11 + head * 2) * 0x10U, pts_in + k * 4);
      CL_Vec4_Copy(w + static_cast<size_t>(k + 3 + head * 2) * 0x10U, pts_in + k * 4);
    }
    ++count;
    ++head;
    std::memcpy(w + 0x0cU, &count, 2U);
    std::memcpy(w + 0x0eU, &head, 2U);
    return;
  }
  const int32_t steps = subdivs + 1;
  int32_t new_head = static_cast<int32_t>(head);
  for (int32_t k = 0; k < 2; ++k) {
    uint8_t* tan_cur = w + 0x90U + static_cast<size_t>(k) * 0x10U;
    float* p_cur = reinterpret_cast<float*>(tan_cur - 0x60U);
    float* p_prev = reinterpret_cast<float*>(tan_cur - 0x40U);
    float* tan_prev = reinterpret_cast<float*>(tan_cur + 0x20U);
    const float* pt_k = pts_in + k * 4;
    if (count == 1) {
      CL_Vec4_Sub(reinterpret_cast<float*>(tan_cur), pt_k, p_cur);
    } else {
      float tmp30[4]{}, tmp40[4]{};
      CL_Vec4_Sub(tmp30, pt_k, p_cur);
      CL_Vec4_Sub(tmp40, p_cur, p_prev);
      CL_Vec4_Add(reinterpret_cast<float*>(tan_cur), tmp30, tmp40);
      const uint32_t scale_bits = 0x3ecccccdU;
      float sc = 0.0f;
      std::memcpy(&sc, &scale_bits, 4U);
      CL_Vec4_Scale(reinterpret_cast<float*>(tan_cur), reinterpret_cast<const float*>(tan_cur), sc);
    }
    if (count > 1) {
      int32_t idx = static_cast<int32_t>(prev_head);
      for (int32_t s = 1; s <= subdivs; ++s) {
        const int32_t slot = k + idx * 2;
        CL_Fx_HermiteEval(
            reinterpret_cast<float*>(w + static_cast<size_t>(slot + 0x11) * 0x10U),
            p_prev, tan_prev, p_cur, reinterpret_cast<const float*>(tan_cur),
            static_cast<float>(s) / static_cast<float>(steps));
        if ((w[0x12U] & 0x0fU) == 0U) {
          const uint32_t z = 0U;
          std::memcpy(w + 0x11cU + static_cast<size_t>(slot) * 0x10U, &z, 4U);
        }
        if (++idx > 0xff) idx = 0;
      }
    }
    int32_t idx = static_cast<int32_t>(head);
    for (int32_t c = 0; c < steps; ++c) {
      const int32_t slot = k + idx * 2;
      if (c == subdivs) {
        CL_Vec4_Copy(w + static_cast<size_t>(slot + 0x11) * 0x10U, pt_k);
        if ((w[0x12U] & 0x0fU) == 0U) {
          const uint32_t two_bits = 0x40000000U;
          std::memcpy(w + 0x11cU + static_cast<size_t>(slot) * 0x10U, &two_bits, 4U);
        }
      } else {
        float tmp20[4]{}, tmp10[4]{};
        CL_Vec4_Sub(tmp20, reinterpret_cast<const float*>(tan_cur), tan_prev);
        CL_Vec4_Add(tmp10, reinterpret_cast<const float*>(tan_cur), tmp20);
        CL_Fx_HermiteEval(
            reinterpret_cast<float*>(w + static_cast<size_t>(slot + 0x11) * 0x10U),
            p_cur, reinterpret_cast<const float*>(tan_cur), pt_k, tmp10,
            static_cast<float>(c + 1) / static_cast<float>(steps));
        if ((w[0x12U] & 0x0fU) == 0U) {
          const uint32_t z = 0U;
          std::memcpy(w + 0x11cU + static_cast<size_t>(slot) * 0x10U, &z, 4U);
        }
      }
      if (++idx > 0xff) idx = 0;
    }
    new_head = idx;
  }
  prev_head = head;
  head = static_cast<int16_t>(new_head);
  std::memcpy(w + 0x10U, &prev_head, 2U);
  std::memcpy(w + 0x0eU, &head, 2U);
  if (count < 0x100) {
    count = static_cast<int16_t>(count + 1 + subdivs);
    if (count > 0x100) count = 0x100;
    std::memcpy(w + 0x0cU, &count, 2U);
  }
  for (int32_t k = 0; k < 2; ++k) {
    uint8_t* base = w + 0xb0U + static_cast<size_t>(k) * 0x10U;
    uint8_t* p50 = base - 0x60U;
    CL_Vec4_Copy(base - 0x40U, p50);
    CL_Vec4_Copy(p50, base - 0x80U);
    CL_Vec4_Copy(base + 0x20U, base);
    CL_Vec4_Copy(base, base - 0x20U);
    CL_Vec4_Copy(base - 0x80U, pts_in + k * 4);
    CL_Vec4_Sub(reinterpret_cast<float*>(base - 0x20U), pts_in + k * 4,
                reinterpret_cast<const float*>(p50));
  }
}

extern "C" {
void     CL_CDECL CL_Unk004a4330(void* obj);
void     CL_CDECL CL_Buf_Zero320(uint32_t* buf);
void     CL_CDECL CL_TileMask64_MarkRect(void* mask_buf, int32_t x0_in, int32_t y0_in, int32_t x1_in, int32_t y1_in);
int32_t  CL_CDECL CL_Trail_DrawStripPacket(const uint8_t* trail_obj, uintptr_t pkt);
int32_t  CL_CDECL CL_Unk004a4590(uintptr_t pkt);
uint32_t CL_CDECL CL_Fx_DrawTileMaskGrid64(const uint32_t* mask_rows, float jitter, uint32_t* scratch_pkt);
uint32_t CL_CDECL CL_Unk004a4080(const void* trail_obj, uintptr_t pkt, const float* mode_ptr);
int32_t  CL_CDECL CL_Unk004a3320(uintptr_t pkt);
void     CL_CDECL CL_Unk004a4e60(void* obj);
void     CL_CDECL CL_Player_ResetAttackFlags(void);
}

extern "C" uint32_t CL_CDECL CL_D3D_SetBlendFogPreset(uint32_t flags);                                       // 0x004f7510
extern "C" uint32_t CL_CDECL CL_D3D_DrawPrim(uint32_t prim_type, uint32_t fvf_mode, const void* verts, int32_t count); // 0x004e0740
extern "C" void     CL_CDECL CL_Fx_ProjectFixedToScreen(float* out4, const int32_t* in_fix16);               // 0x004f72c0

// 0x004a3cc0 FUN_004a3cc0 (CL_Fx_DrawSlashTrail)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL draw_slash_trail_004a3cc0(const uint8_t* w, uintptr_t pkt, int32_t use_preset5c) {
  CL_Unk004a3c30(static_cast<int32_t>(w[0x12U] >> 4U), pkt);
  const int32_t n1 = CL_Gs_WriteReg(6U, 0, 0xe9343700U, 0x2006a285U, pkt);
  const int32_t n2 = CL_Gs_WriteReg(8U, 0, 0x00c3ed0aU, 0x7cU, pkt + static_cast<uintptr_t>(n1) * 0x10U);
  int32_t tot = n1 + n2;
  const uint32_t z_lo = ((w[0x13U] & 0x80U) == 0U) ? 0x71001U : 0x70000U;
  tot += CL_Gs_WriteReg(0x47U, 0, z_lo, 0U, pkt + static_cast<uintptr_t>(tot) * 0x10U);
  const uintptr_t pkt_end = pkt + static_cast<uintptr_t>(tot) * 0x10U;
  int16_t head = 0, trail_len = 0, count = 0;
  std::memcpy(&head, w + 0x0eU, 2U);
  std::memcpy(&trail_len, w + 0x0aU, 2U);
  std::memcpy(&count, w + 0x0cU, 2U);
  int32_t* tmp_fix = CL_GLOBAL_PTR(int32_t, g_TempFixedVerts_00ac6d58, 0x00ac6d58);
  const uint8_t* cam = cl_ptr32_decode<const uint8_t>(CL_GLOBAL_VAR(uint32_t, g_ActiveCameraPtr, 0x00ad6408));
  CL_Mat4_TransformPointsFixed(tmp_fix, reinterpret_cast<const float*>(cam + 0xf0U),
                               reinterpret_cast<const float*>(w + 0x110U), 0x200, 0);
  int32_t base_col[4]{};
  std::memcpy(base_col, w + 0x20U, 16U);
  int32_t n_pts = static_cast<int32_t>(trail_len);
  if (static_cast<int32_t>(count) < n_pts) {
    n_pts = static_cast<int32_t>(count);
  }
  if (1 < n_pts) {
    const uint32_t prim_type = CL_D3D_SetBlendFogPreset((use_preset5c == 0) ? 2U : 0x5cU);
    const int32_t total_v = n_pts * 2;
    uint8_t* vbuf3 = CL_GLOBAL_PTR(uint8_t, g_2DVertBuf3, 0x00ab0d58);
    int32_t ring_i = static_cast<int32_t>(head);
    const uint32_t c128_bits = 0x43000000U;
    float c128 = 0.0f;
    std::memcpy(&c128, &c128_bits, 4U);
    uint16_t flags16 = 0U;
    std::memcpy(&flags16, w + 0x12U, 2U);
    for (int32_t seg = 0; seg < n_pts; ++seg) {
      ring_i = ring_i - 1;
      if (ring_i < 0) ring_i += 0x100;
      const float alpha_f = ((w[0x13U] & 8U) != 0U)
          ? (c128 - (static_cast<float>(seg) * c128) / static_cast<float>(n_pts))
          : c128;
      const int32_t a_int = static_cast<int32_t>(alpha_f);
      const float u = (static_cast<float>(seg) / static_cast<float>(n_pts - 1)) * 0.061523438f + 0.7036133f;
      for (int32_t j = 0; j < 2; ++j) {
        const int32_t* fptr = tmp_fix + static_cast<size_t>(ring_i) * 8U + static_cast<size_t>(j) * 4U;
        const uint64_t ov = CL_Color_CountOverflows(reinterpret_cast<const uint32_t*>(fptr), 1LL);
        const float uv_in[4] = { u, static_cast<float>(j) * 0.2421875f + 0.00390625f, 1.0f, 0.0f };
        uint8_t* dst = vbuf3 + static_cast<size_t>(seg * 2 + j) * 0x2cU;
        CL_Vec3_CopyXYSetZ1(reinterpret_cast<float*>(dst + 0x20U), uv_in);
        int32_t col4[4] = { base_col[0], base_col[1], base_col[2], a_int };
        if ((flags16 & 0x1000U) != 0U) {
          col4[3] = static_cast<int32_t>(static_cast<float>(j) * alpha_f);
        }
        if ((flags16 & 0x2000U) != 0U) {
          col4[3] = static_cast<int32_t>(static_cast<float>(1 - j) * alpha_f);
        }
        float proj[4]{};
        CL_Fx_ProjectFixedToScreen(proj, fptr);
        const float rhw = 1.0f / proj[3];
        std::memcpy(dst + 0x00U, proj, 12U);
        std::memcpy(dst + 0x0cU, &rhw, 4U);
        CL_Color_UnpackIntRgba(reinterpret_cast<float*>(dst + 0x10U), col4);
        if (ov != 0ULL) {
          const uint32_t one_bits = 0x3f800000U;
          std::memcpy(dst + 0x0cU, &one_bits, 4U);
          std::memset(dst + 0x10U, 0, 16U);
        }
      }
    }
    CL_D3D_DrawPrim(prim_type, 3U, vbuf3, total_v);
    ++g_FxDrawCount;
    const uint32_t tag_lo = 0x512U;
    const uint32_t tag_hi = 0U;
    std::memcpy(reinterpret_cast<uint8_t*>(pkt_end) + 8U, &tag_lo, 4U);
    std::memcpy(reinterpret_cast<uint8_t*>(pkt_end) + 12U, &tag_hi, 4U);
  }
  return 0;
}

// 0x004a3050 FUN_004a3050 (CL_Fx_StepSlashTrail)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL step_slash_trail_004a3050(CLFxRawTask* task) {
  uint8_t* w = static_cast<uint8_t*>(task->work);
  const uint32_t phase = CL_GLOBAL_VAR(uint32_t, g_GameUpdatePhase, 0x00acad58);
  const uint8_t paused = *menu_slot_u8(0x00ad63ecU);
  if (phase == 0U) {
    if (paused == 0U) {
      uint8_t* act_p = static_cast<uint8_t*>(CL_Handle_Resolve(rd_u32(w, 4U)));
      const uint32_t act_h = cl_ptr32_encode(act_p);
      std::memcpy(w + 0U, &act_h, 4U);
      if (!act_p) { // 0x4a3085: test %eax,%eax; je 0x4a330b
        task->state = 2U;
        return;
      }
      int16_t delay = 0;
      std::memcpy(&delay, w + 0x18U, 2U);
      if (delay > 0) {
        delay = static_cast<int16_t>(delay - 1);
        std::memcpy(w + 0x18U, &delay, 2U);
        return;
      }
    }
    const uint8_t* act = cl_ptr32_decode<const uint8_t>(rd_u32(w, 0U));
    int16_t init_clip = 0;
    std::memcpy(&init_clip, w + 0x1aU, 2U);
    if (act[0x1df7U] == 0x11U || static_cast<int32_t>(init_clip) != static_cast<int32_t>(rd_u16(act, 0x6a4U))) {
      task->state = 2U;
      return;
    }
    int16_t dur = 0, trail_len = 0, age = 0;
    std::memcpy(&dur, w + 0x16U, 2U);
    std::memcpy(&trail_len, w + 0x0aU, 2U);
    std::memcpy(&age, w + 0x14U, 2U);
    if (static_cast<int32_t>(dur) - static_cast<int32_t>(trail_len) < static_cast<int32_t>(age) && dur > 0) {
      trail_len = static_cast<int16_t>(dur - age);
      std::memcpy(w + 0x0aU, &trail_len, 2U);
    }
    const int32_t bone_idx = static_cast<int32_t>(static_cast<int8_t>(w[8U]));
    const uint8_t* bn0 = cl_ptr32_decode<const uint8_t>(
        rd_u32(act, 0x2e4U + static_cast<size_t>(bone_idx) * 4U));
    float pts[8]{};
    CL_Fx_Vec3TransformCoordMat(pts + 0, reinterpret_cast<const float*>(bn0 + 0xc0U),
                                reinterpret_cast<const float*>(w + 0xf0U));
    const uint8_t* act2 = cl_ptr32_decode<const uint8_t>(rd_u32(w, 0U));
    const uint8_t* bn1 = cl_ptr32_decode<const uint8_t>(
        rd_u32(act2, 0x2e4U + static_cast<size_t>(static_cast<int8_t>(w[8U])) * 4U));
    CL_Fx_Vec3TransformCoordMat(pts + 4, reinterpret_cast<const float*>(bn1 + 0xc0U),
                                reinterpret_cast<const float*>(w + 0x100U));
    if ((w[0x13U] & 1U) == 0U) {
      slash_trail_subdivide_004a3360(w, pts, 2);
    }
    uint16_t flags16 = 0U;
    std::memcpy(&flags16, w + 0x12U, 2U);
    if ((flags16 & 0x0600U) != 0U && (flags16 & 0x0100U) == 0U) {
      CL_Unk004a4330(w);
    }
  }
  if (phase == 2U) {
    uintptr_t& cmd_ptr = CL_GLOBAL_VAR(uintptr_t, g_RenderCmdPtr, 0x007b4180);
    const uintptr_t base = cmd_ptr;
    uint32_t* tile_mask = reinterpret_cast<uint32_t*>(w + 0x2130U);
    int32_t qwc = 0;
    CL_Buf_Zero320(tile_mask);
    CL_TileMask64_MarkRect(tile_mask, 0x7000, 0x7000, 0x9200, 0x8e00);
    const uintptr_t buf_end =
        reinterpret_cast<uintptr_t>(CL_GLOBAL_PTR(uint8_t, g_RenderCmdPool, 0x007b4188)) + 0xc0000U +
        static_cast<uintptr_t>(CL_GLOBAL_VAR(uint32_t, g_GpuActiveBufIdx, 0x00ad9d30)) * 0xc0000U;
    if (0x4000 < static_cast<int32_t>(static_cast<uint32_t>(buf_end - base) & 0xfffffff0U)) {
      int16_t trail_len = 0;
      std::memcpy(&trail_len, w + 0x0aU, 2U);
      if (trail_len > 0x100) {
        trail_len = 0x100;
        std::memcpy(w + 0x0aU, &trail_len, 2U);
      }
      const uint8_t mode = w[0x12U] & 0x0fU;
      if (mode == 1U) {
        qwc = draw_slash_trail_004a3cc0(w, base + 0x10U, 1);
      } else if (mode == 2U) {
        qwc = CL_Trail_DrawStripPacket(w, base + 0x10U);
      } else if (mode == 3U) {
        const int32_t q0 = draw_slash_trail_004a3cc0(w, base + 0x10U, 1);
        const int32_t q1 = CL_Unk004a4590(base + static_cast<uintptr_t>(q0 + 1) * 0x10U);
        const int32_t q2 = CL_Gs_WriteReg(0x4cU, 0, 0x2100118U, 0U, base + static_cast<uintptr_t>(q0 + q1) * 0x10U);
        qwc = q0 + q1 + q2;
        CL_GLOBAL_VAR(int32_t, g_Unk005d30c4, 0x005d30c4) = 0x1c0;
        const uint32_t jit_bits = 0x42280000U;
        float jit = 0.0f;
        std::memcpy(&jit, &jit_bits, 4U);
        qwc += static_cast<int32_t>(CL_Fx_DrawTileMaskGrid64(
            tile_mask, jit, reinterpret_cast<uint32_t*>(base + static_cast<uintptr_t>(qwc + 1) * 0x10U)));
        qwc += CL_Gs_WriteReg(0x4cU, 0, CL_GLOBAL_VAR(uint32_t, g_Unk00ad9f18, 0x00ad9f18), 0U,
                              base + static_cast<uintptr_t>(qwc) * 0x10U);
        const float one_f = 1.0f;
        qwc += static_cast<int32_t>(CL_Unk004a4080(w, base + static_cast<uintptr_t>(qwc + 1) * 0x10U, &one_f));
      }
      qwc += CL_Unk004a3320(base + static_cast<uintptr_t>(qwc + 1) * 0x10U);
      if (qwc != 0) {
        CL_NoOpLog();
      }
      cmd_ptr = cmd_ptr + static_cast<uintptr_t>(qwc + 2) * 0x10U;
    }
  }
  if (phase == 0U && paused == 0U && (w[0x13U] & 1U) == 0U) {
    int16_t dur = 0, age = 0;
    std::memcpy(&dur, w + 0x16U, 2U);
    if (dur >= 1) {
      std::memcpy(&age, w + 0x14U, 2U);
      age = static_cast<int16_t>(age + 1);
      std::memcpy(w + 0x14U, &age, 2U);
      if (age >= dur) {
        task->state = 2U;
      }
    }
  }
}

// 0x004a2fd0 FUN_004a2fd0 (CL_Fx_TickSlashTrail)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL tick_slash_trail_004a2fd0(CLFxRawTask* task) {
  uint8_t* w = static_cast<uint8_t*>(task->work);
  switch (task->state) {
    case 0U:
      CL_Unk004a4e60(task);
      return;
    case 1U:
      step_slash_trail_004a3050(task);
      return;
    case 2U:
      task->state = 3U;
      return;
    case 3U: {
      void* act = CL_Handle_Resolve(rd_u32(w, 4U));
      const uint32_t act_h = cl_ptr32_encode(act);
      std::memcpy(w + 0U, &act_h, 4U);
      if (act != nullptr && rd_u16(act, 0x1ceU) == 0U) { // 0x4a301a: test %eax,%eax; je 0x4a302d
        CL_Player_ResetAttackFlags();
      }
      CL_FxTask_FreeRaw(task);
      return;
    }
    default:
      return;
  }
}

// 0x004ebaa0 FUN_004ebaa0 (CL_Fx_StepParticles)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Fx_StepParticles(void* pts_void, const float acc4[4], int32_t count) {
  FxParticle32* pts = static_cast<FxParticle32*>(pts_void);
  for (int32_t i = 0; i < count; ++i) {
    if (pts[i].age > 0) {
      pts[i].age = static_cast<int16_t>(pts[i].age - 1);
      CL_Vec3_ScaleRaw(pts[i].vel, pts[i].vel, acc4[3]);
      CL_Vec3_Add(pts[i].vel, pts[i].vel, acc4);
      CL_Vec3_Add(pts[i].pos, pts[i].pos, pts[i].vel);
    }
  }
}

// 0x004a2770 FUN_004a2770 (CL_Fx_SoulCrestInit)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL fx_soul_crest_init_004a2770(CLFxRawTask* task) {
  uint8_t* w = static_cast<uint8_t*>(task->work);
  task->state = 1U;
  const uint16_t zero16 = 0U;
  for (int32_t i = 0; i < 0x80; ++i) {
    std::memcpy(w + 0x5cU + static_cast<size_t>(i) * 0x20U, &zero16, 2U);
  }
  int16_t mode_a = 0;
  std::memcpy(&mode_a, w + 0x12U, 2U);
  if (mode_a == 0) {
    const int32_t cnt = 0x80;
    const int16_t bone = 0x0f;
    const uint32_t pa_u[4] = { 0xbf199999U, 0x3dccccccU, 0xc0000000U, 0x3f800000U };
    const uint32_t pb_u[4] = { 0xbf199999U, 0x3dccccccU, 0xc1200000U, 0x3f800000U };
    std::memcpy(w + 0x0cU, &cnt, 4U);
    std::memcpy(w + 0x18U, &bone, 2U);
    std::memcpy(w + 0x20U, pa_u, 16U);
    std::memcpy(w + 0x30U, pb_u, 16U);
  } else {
    const int32_t cnt = 0x40;
    const int16_t bone = 0x0b;
    const uint32_t pa_u[4] = { 0x3f8ccccdU, 0xbdccccccU, 0x3dccccccU, 0x3f800000U };
    const uint32_t pb_u[4] = { 0xc0200000U, 0xbdccccccU, 0x3dccccccU, 0x3f800000U };
    std::memcpy(w + 0x0cU, &cnt, 4U);
    std::memcpy(w + 0x18U, &bone, 2U);
    std::memcpy(w + 0x20U, pa_u, 16U);
    std::memcpy(w + 0x30U, pb_u, 16U);
  }
  const int16_t mode_b = (mc_u8()[1] == 0U) ? 0 : 1;
  std::memcpy(w + 0x10U, &mode_b, 2U);
  std::memcpy(w + 0x1aU, &zero16, 2U);
  ++g_SoulCrestWaveSeq_009382f0;
  std::memcpy(w + 0x08U, &g_SoulCrestWaveSeq_009382f0, 4U);
  const uint32_t uzero = 0U;
  std::memcpy(w + 0x1cU, &uzero, 4U);
  std::memcpy(w + 0x14U, &uzero, 4U);
  return 0U;
}

// 0x004a1de0 FUN_004a1de0 (CL_Fx_SoulCrestStepEmit)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL fx_soul_crest_emit_004a1de0(uint8_t* w) {
  int16_t mode_a = 0, bone = 0, fade_flag = 0;
  int32_t count = 0;
  float intensity = 0.0f;
  std::memcpy(&mode_a, w + 0x12U, 2U);
  std::memcpy(&count, w + 0x0cU, 4U);
  std::memcpy(&intensity, w + 0x14U, 4U);
  std::memcpy(&bone, w + 0x18U, 2U);
  std::memcpy(&fade_flag, w + 0x1aU, 2U);

  float acc[4] = {};
  float spread = 0.08f; // 0x3da3d70a
  if (mode_a == 0) {
    const float c0[4] = { 0.0f, 0.0f, -0.02f, 0.90f };       // 0xbca3d70a, 0x3f666666
    const float cm[4] = { 0.0f, 0.0f, -0.03f, 0.88f };       // 0xbcf5c290, 0x3f6147ae
    const float c1[4] = { 0.0f, 0.0f, -0.04f, 0.86f };       // 0xbd23d70a, 0x3f5c28f6
    (void)cm;
    CL_Color_LerpRgba(acc, c1, c0, intensity);
  } else {
    spread = 0.18f; // 0x3e3851eb
    const uint8_t* act = cl_ptr32_decode<const uint8_t>(rd_u32(w, 0U));
    const uint8_t* bn = cl_ptr32_decode<const uint8_t>(
        rd_u32(act, 0x2e4U + static_cast<size_t>(bone) * 4U));
    float inv_m[16]{};
    CL_Mat4_InvRigid(inv_m, reinterpret_cast<const float*>(bn + 0xc0U));
    inv_m[12] = 0.0f; inv_m[13] = 0.0f; inv_m[14] = 0.0f; inv_m[15] = 1.0f;
    acc[0] = 0.0f; acc[1] = -0.02f; acc[2] = 0.0f; acc[3] = 1.0f;
    CL_Fx_Vec3TransformCoordMat(acc, inv_m, acc);
    acc[3] = 0.82f; // 0x3f51eb85
  }
  CL_Fx_StepParticles(reinterpret_cast<FxParticle32*>(w + 0x40U), acc, count);

  if (fade_flag != 0) {
    for (int32_t i = 0; i < count; ++i) {
      int16_t life = 0;
      std::memcpy(&life, w + 0x5cU + static_cast<size_t>(i) * 0x20U, 2U);
      if (life != 0) return 1;
    }
    return 0;
  }

  int32_t emitted = 0;
  for (int32_t i = 0; i < count; ++i) {
    int16_t life = 0;
    std::memcpy(&life, w + 0x5cU + static_cast<size_t>(i) * 0x20U, 2U);
    if (life == 0) {
      const float frac = CL_Fx_RandScale(1.0f);
      float pos[4], vel[4], pa[4], pb[4];
      std::memcpy(pa, w + 0x20U, 16U);
      std::memcpy(pb, w + 0x30U, 16U);
      CL_Color_LerpRgba(pos, pa, pb, frac);
      CL_Fx_RandVec3Signed(vel, spread);
      const int16_t new_life = static_cast<int16_t>(CL_Fx_RandMod(5) + 10);
      const uint8_t max_l = static_cast<uint8_t>(new_life);
      std::memcpy(w + 0x40U + static_cast<size_t>(i) * 0x20U, pos, 16U);
      std::memcpy(w + 0x50U + static_cast<size_t>(i) * 0x20U, vel, 12U);
      std::memcpy(w + 0x5cU + static_cast<size_t>(i) * 0x20U, &new_life, 2U);
      w[0x5eU + static_cast<size_t>(i) * 0x20U] = max_l;
      w[0x5fU + static_cast<size_t>(i) * 0x20U] = w[0x10U];
      if (++emitted > 0x0c) return 1;
    }
  }
  return 1;
}

// 0x004a1fe0 / 0x004a2410 / 0x004fa170 Soul Crest & Orb 17-cell strip UV table (0x0060251c)
static const float kCrestUvs_0060251c[17][8] = {
  { 0.0009765625f, 0.011474609375f, 1.0f, 0.0f, 0.0633544921875f, 0.238525390625f, 1.0f, 0.0f },
  { 0.0633544921875f, 0.011474609375f, 1.0f, 0.0f, 0.125732421875f, 0.238525390625f, 1.0f, 0.0f },
  { 0.125732421875f, 0.011474609375f, 1.0f, 0.0f, 0.1881103515625f, 0.238525390625f, 1.0f, 0.0f },
  { 0.1881103515625f, 0.011474609375f, 1.0f, 0.0f, 0.25048828125f, 0.238525390625f, 1.0f, 0.0f },
  { 0.25048828125f, 0.011474609375f, 1.0f, 0.0f, 0.3128662109375f, 0.238525390625f, 1.0f, 0.0f },
  { 0.3128662109375f, 0.011474609375f, 1.0f, 0.0f, 0.375244140625f, 0.238525390625f, 1.0f, 0.0f },
  { 0.375244140625f, 0.011474609375f, 1.0f, 0.0f, 0.4376220703125f, 0.238525390625f, 1.0f, 0.0f },
  { 0.4376220703125f, 0.011474609375f, 1.0f, 0.0f, 0.5f, 0.238525390625f, 1.0f, 0.0f },
  { 0.5f, 0.011474609375f, 1.0f, 0.0f, 0.5623779296875f, 0.238525390625f, 1.0f, 0.0f },
  { 0.5623779296875f, 0.011474609375f, 1.0f, 0.0f, 0.624755859375f, 0.238525390625f, 1.0f, 0.0f },
  { 0.624755859375f, 0.011474609375f, 1.0f, 0.0f, 0.6871337890625f, 0.238525390625f, 1.0f, 0.0f },
  { 0.6871337890625f, 0.011474609375f, 1.0f, 0.0f, 0.74951171875f, 0.238525390625f, 1.0f, 0.0f },
  { 0.74951171875f, 0.011474609375f, 1.0f, 0.0f, 0.8118896484375f, 0.238525390625f, 1.0f, 0.0f },
  { 0.8118896484375f, 0.011474609375f, 1.0f, 0.0f, 0.874267578125f, 0.238525390625f, 1.0f, 0.0f },
  { 0.874267578125f, 0.011474609375f, 1.0f, 0.0f, 0.9366455078125f, 0.238525390625f, 1.0f, 0.0f },
  { 0.9366455078125f, 0.011474609375f, 1.0f, 0.0f, 0.9990234375f, 0.238525390625f, 1.0f, 0.0f },
  { 0.00390625f, 0.015625f, 1.0f, 0.0f, 0.24609375f, 0.984375f, 1.0f, 0.0f },
};

extern "C" void      CL_CDECL CL_Mat4_InvRigid(float* out, const float* m);                                      // 0x00543bf0
extern "C" uintptr_t CL_CDECL CL_D3D_SetActiveTexture(uintptr_t tex_entry_handle);                              // 0x00540a50
extern "C" void      CL_CDECL CL_Vec3_ScaleKeepW(float* out4, const float* in4, float s);                       // 0x004f6c30
extern "C" void      CL_CDECL CL_2DPrim_BeginPreset(uint32_t flags);                                            // 0x004e07a0
extern "C" void      CL_CDECL CL_2DPrim_EndPreset(void);                                                        // 0x004e07c0
extern "C" void      CL_CDECL CL_Mat4_SetRowsAddPosProxy(float* out, const float* m_in, const float* p);        // 0x004eb2c0
extern "C" void      CL_CDECL CL_Mat4_MulRevProxy(float* out, const float* a, const float* b);                  // 0x004eb2e0

// 0x004a1fe0 FUN_004a1fe0 (CL_Fx_SoulCrestDraw0)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL fx_soul_crest_draw0_004a1fe0(const uint8_t* w, uintptr_t pkt) {
  static const float kQuadCorners[4][8] = {
    { -1.0f, -1.1f, 0.0f, 1.0f,  1.0f,  1.1f, 0.0f, 1.0f },
    {  1.0f, -1.1f, 0.0f, 1.0f, -1.0f,  1.1f, 0.0f, 1.0f },
    {  1.0f,  1.1f, 0.0f, 1.0f, -1.0f, -1.1f, 0.0f, 1.0f },
    { -1.0f,  1.1f, 0.0f, 1.0f,  1.0f, -1.1f, 0.0f, 1.0f },
  };
  int32_t cols[8] = { 0x80, 0x80, 0xf0, 0x80, 0x80, 0x80, 0xf0, 0x80 };
  int32_t count = 0;
  float intensity = 0.0f;
  int16_t bone_idx = 0;
  std::memcpy(&count, w + 0x0cU, 4U);
  std::memcpy(&intensity, w + 0x14U, 4U);
  std::memcpy(&bone_idx, w + 0x18U, 2U);
  float m_inv[16]{}, m_view[16]{};
  const uint8_t* actor = cl_ptr32_decode<const uint8_t>(rd_u32(w, 0U));
  const uint8_t* cam = cl_ptr32_decode<const uint8_t>(CL_GLOBAL_VAR(uint32_t, g_ActiveCameraPtr, 0x00ad6408));
  const uint8_t* bone = cl_ptr32_decode<const uint8_t>(rd_u32(actor, 0x2e4U + static_cast<size_t>(bone_idx) * 4U));
  CL_Mat4_InvRigid(m_inv, reinterpret_cast<const float*>(bone + 0xc0U));
  m_inv[12] = 0.0f; m_inv[13] = 0.0f; m_inv[14] = 0.0f; m_inv[15] = 1.0f;
  CL_Mat4_MulRevProxy(m_inv, m_inv, reinterpret_cast<const float*>(cam + 0x1f0U));
  CL_Mat4_MulRevProxy(m_view, reinterpret_cast<const float*>(cam + 0xf0U), reinterpret_cast<const float*>(bone + 0xc0U));
  const int32_t n1 = CL_Gs_WriteReg(0x42U, 0, 0x48U, 0x40U, pkt);
  const int32_t n2 = CL_Gs_WriteReg(8U, 0, 0x207fc00aU, 0xfcU, pkt + static_cast<uintptr_t>(n1) * 0x10U);
  int32_t last_ret = 0;
  const uint32_t f32_bits = 0x42000000U; // DAT_005914dc = 32.0f
  float f32 = 0.0f;
  std::memcpy(&f32, &f32_bits, 4U);
  cols[7] = static_cast<int32_t>(static_cast<int16_t>(intensity * f32)) + 0x30;
  const uint32_t tex_h = CL_GLOBAL_PTR(uint32_t, g_Unk00a8ed1c, 0x00a8ed1c)[1];
  CL_D3D_SetActiveTexture(reinterpret_cast<uintptr_t>(cl_ptr32_decode<void>(tex_h)));
  CL_2DPrim_BeginPreset(0x56U);
  for (int32_t i = 0; i < count; ++i) {
    int16_t life = 0;
    std::memcpy(&life, w + 0x5cU + static_cast<size_t>(i) * 0x20U, 2U);
    if (life != 0) {
      int32_t cell = static_cast<int32_t>(w[0x5eU + static_cast<size_t>(i) * 0x20U]) - static_cast<int32_t>(life);
      if (cell > 0x0f) cell = 0x0f;
      const uint8_t var = w[0x5fU + static_cast<size_t>(i) * 0x20U];
      float vel_y = 0.0f;
      std::memcpy(&vel_y, w + 0x54U + static_cast<size_t>(i) * 0x20U, 4U);
      const float sz = intensity * 0.40000004f + 0.59999996f + vel_y * 0.1f * (intensity * 0.19999999f + 0.5f);
      float pts[8]{};
      CL_Vec3_ScaleKeepW(pts, kQuadCorners[i & 3], sz);
      CL_Vec3_ScaleKeepW(pts + 4, kQuadCorners[i & 3] + 4, sz);
      float m_cur[16]{};
      CL_Mat4_SetRowsAddPosProxy(m_cur, m_inv, reinterpret_cast<const float*>(w + 0x40U + static_cast<size_t>(i) * 0x20U));
      CL_Mat4_MulRevProxy(m_cur, m_view, m_cur);
      float uv_copy[8]{};
      CL_Vec4_Copy(uv_copy, kCrestUvs_0060251c[cell]);
      CL_Vec4_Copy(uv_copy + 4, kCrestUvs_0060251c[cell] + 4);
      if (var != 0U) {
        uv_copy[1] += 0.5f;
        uv_copy[5] += 0.5f;
      }
      last_ret = static_cast<int32_t>(CL_Fx_EmitSprite2Verts(m_cur, pts, uv_copy, cols));
    }
  }
  CL_2DPrim_EndPreset();
  return last_ret + n1 + n2;
}

// 0x004a2410 FUN_004a2410 (CL_Fx_SoulCrestDraw1)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL fx_soul_crest_draw1_004a2410(const uint8_t* w, uintptr_t pkt) {
  const float uvs[8] = { 0.00048828125f, 0.501953125f, 1.0f, 0.0f, 0.06201171875f, 0.748046875f, 1.0f, 0.0f };
  int32_t cols[8] = { 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80 };
  int32_t count = 0;
  int16_t bone_idx = 0;
  std::memcpy(&count, w + 0x0cU, 4U);
  std::memcpy(&bone_idx, w + 0x18U, 2U);
  float m_inv[16]{}, m_view[16]{};
  const uint8_t* actor = cl_ptr32_decode<const uint8_t>(rd_u32(w, 0U));
  const uint8_t* cam = cl_ptr32_decode<const uint8_t>(CL_GLOBAL_VAR(uint32_t, g_ActiveCameraPtr, 0x00ad6408));
  const uint8_t* bone = cl_ptr32_decode<const uint8_t>(rd_u32(actor, 0x2e4U + static_cast<size_t>(bone_idx) * 4U));
  CL_Mat4_InvRigid(m_inv, reinterpret_cast<const float*>(bone + 0xc0U));
  m_inv[12] = 0.0f; m_inv[13] = 0.0f; m_inv[14] = 0.0f; m_inv[15] = 1.0f;
  CL_Mat4_MulRevProxy(m_inv, m_inv, reinterpret_cast<const float*>(cam + 0x1f0U));
  CL_Mat4_MulRevProxy(m_view, reinterpret_cast<const float*>(cam + 0xf0U), reinterpret_cast<const float*>(bone + 0xc0U));
  int32_t last_ret = 0;
  int32_t acc_ret = CL_Gs_WriteReg(0x42U, 0, 0x42U, 0x40U, pkt);
  float scale_base = 0.59999996f;
  CL_2DPrim_BeginPreset(0x56U);
  for (int32_t i = 0; i < count; ++i) {
    int16_t life = 0;
    std::memcpy(&life, w + 0x5cU + static_cast<size_t>(i) * 0x20U, 2U);
    if (life != 0) {
      const uint8_t max_l = w[0x5eU + static_cast<size_t>(i) * 0x20U];
      int32_t a_ps2 = 0x40;
      const int32_t half_l = static_cast<int32_t>(max_l >> 1);
      if (life < static_cast<int16_t>(half_l)) {
        a_ps2 = ((static_cast<int32_t>(life) - half_l) * 0x40) / half_l + 0x40;
      }
      if (i > (count >> 2)) a_ps2 >>= 1;
      cols[3] = a_ps2;
      cols[7] = a_ps2;
      const float sz = ((static_cast<float>(static_cast<int32_t>(max_l) - static_cast<int32_t>(life)) * 1.2f) /
                        static_cast<float>(max_l) + 1.0f) * scale_base;
      const float pts[8] = { sz * -1.0f, sz * -1.3f, 0.0f, 1.0f, sz, sz * 1.3f, 0.0f, 1.0f };
      float m_cur[16]{};
      CL_Mat4_SetRowsAddPosProxy(m_cur, m_inv, reinterpret_cast<const float*>(w + 0x40U + static_cast<size_t>(i) * 0x20U));
      CL_Mat4_MulRevProxy(m_cur, m_view, m_cur);
      last_ret = static_cast<int32_t>(CL_Fx_EmitSprite2Verts(m_cur, pts, uvs, cols));
      if (i == (count >> 2)) {
        CL_2DPrim_EndPreset();
        acc_ret += last_ret;
        last_ret = 0;
        scale_base = 0.39999998f;
        acc_ret += CL_Gs_WriteReg(0x42U, 0, 0x48U, 0x40U, pkt + static_cast<uintptr_t>(acc_ret) * 0x10U);
        cols[0] = 0x80; cols[1] = 0x18; cols[2] = 8; cols[3] = 0x80;
        cols[4] = 0x80; cols[5] = 0x18; cols[6] = 8; cols[7] = 0x80;
        CL_2DPrim_BeginPreset(0x56U);
      }
    }
  }
  CL_2DPrim_EndPreset();
  return last_ret + acc_ret;
}

// 0x004a1d60 FUN_004a1d60 (fx_soul_crest_gs_end_004a1d60)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL fx_soul_crest_gs_end_004a1d60(uintptr_t pkt) {
  (void)pkt;
  return static_cast<int32_t>(CL_D3D_PrepareAdditiveRenderState());
}

// 0x004a1d80 FUN_004a1d80 (fx_soul_crest_gs_setup_004a1d80)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL fx_soul_crest_gs_setup_004a1d80(uintptr_t pkt) {
  const int32_t n1 = CL_Gs_WriteReg(6U, 0, 0x29443a00U, 0x2006b402U, pkt);
  const int32_t n2 = CL_Gs_WriteReg(8U, 0, 0x800fc00aU, 0x2fcU, pkt + static_cast<uintptr_t>(n1 * 0x10));
  const int32_t n3 = CL_Gs_WriteReg(0x47U, 0, 0x71001U, 0U, pkt + static_cast<uintptr_t>((n1 + n2) * 0x10));
  return n3 + n1 + n2;
}

// 0x004a1bf0 FUN_004a1bf0 (CL_Fx_StepSoulCrest)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL step_soul_crest_004a1bf0(CLFxRawTask* task) {
  uint8_t* w = static_cast<uint8_t*>(task->work);
  const uint32_t phase = CL_GLOBAL_VAR(uint32_t, g_GameUpdatePhase, 0x00acad58);
  if (phase == 0U) {
    if (*menu_slot_u8(0x00ad63ecU) != 0U) return;
    uint32_t actor_id = 0U, wave_seq = 0U;
    int16_t mode_b = 0, mode_a = 0, fade_flag = 0;
    float intensity = 0.0f;
    std::memcpy(&actor_id, w + 0x04U, 4U);
    std::memcpy(&wave_seq, w + 0x08U, 4U);
    std::memcpy(&mode_b, w + 0x10U, 2U);
    std::memcpy(&mode_a, w + 0x12U, 2U);
    std::memcpy(&intensity, w + 0x14U, 4U);
    std::memcpy(&fade_flag, w + 0x1aU, 2U);
    uint8_t* act = static_cast<uint8_t*>(CL_Handle_Resolve(actor_id));
    const uint32_t act_h = cl_ptr32_encode(act);
    std::memcpy(w, &act_h, 4U);
    if (!act) { // 0x4a1c2a: test %eax,%eax; jne 0x4a1c35
      task->state = 2U;
      return;
    }
    const float tgt_int = (mode_b == 0)
        ? static_cast<float>(static_cast<int16_t>(rd_u16(act, 0x192U))) * 3.051851e-05f
        : 1.0f;
    intensity = (tgt_int - intensity) * 0.3f + intensity;
    std::memcpy(w + 0x14U, &intensity, 4U);
    const int32_t alive = fx_soul_crest_emit_004a1de0(w);
    if (alive == 0 && fade_flag != 0) {
      task->state = 2U;
    }
    const uint16_t cur_mode = static_cast<uint16_t>(
        *menu_slot_u8(0x00ad2e91U + static_cast<uint32_t>(act[0x20]) * 0x12a4U));
    if (cur_mode != static_cast<uint16_t>(mode_a) || wave_seq != g_SoulCrestWaveSeq_009382f0) {
      fade_flag = 1;
      std::memcpy(w + 0x1aU, &fade_flag, 2U);
    }
  }
  uintptr_t& cmd_ptr = CL_GLOBAL_VAR(uintptr_t, g_RenderCmdPtr, 0x007b4180);
  const uintptr_t base = cmd_ptr;
  if (phase == 2U) {
    const uintptr_t buf_end =
        reinterpret_cast<uintptr_t>(CL_GLOBAL_PTR(uint8_t, g_RenderCmdPool, 0x007b4188)) + 0xc0000U +
        static_cast<uintptr_t>(CL_GLOBAL_VAR(uint32_t, g_GpuActiveBufIdx, 0x00ad9d30)) * 0xc0000U;
    if (0x4000 < static_cast<int32_t>(static_cast<uint32_t>(buf_end - base) & 0xfffffff0U)) {
      const int32_t n1 = fx_soul_crest_gs_setup_004a1d80(base + 0x10U);
      int16_t mode_a = 0;
      std::memcpy(&mode_a, w + 0x12U, 2U);
      int32_t n2 = 0;
      if (mode_a == 0) {
        n2 = fx_soul_crest_draw0_004a1fe0(w, base + static_cast<uintptr_t>(n1 + 1) * 0x10U);
      } else {
        n2 = fx_soul_crest_draw1_004a2410(w, base + static_cast<uintptr_t>(n1 + 1) * 0x10U);
      }
      const int32_t n3 = fx_soul_crest_gs_end_004a1d60(base + static_cast<uintptr_t>(n1 + n2 + 1) * 0x10U);
      const int32_t tot = n1 + n2 + n3;
      if (tot != 0) {
        CL_NoOpLog();
      }
      cmd_ptr = cmd_ptr + static_cast<uintptr_t>(tot + 2) * 0x10U;
    }
  }
}

// 0x004a1ba0 FUN_004a1ba0 (CL_Fx_TickSoulCrest)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL tick_soul_crest_004a1ba0(CLFxRawTask* task) {
  switch (task->state) {
    case 0U:
      if (fx_soul_crest_init_004a2770(task) != 0U) return;
      step_soul_crest_004a1bf0(task);
      return;
    case 1U:
      step_soul_crest_004a1bf0(task);
      return;
    case 2U:
      task->state = 3U;
      return;
    case 3U:
      CL_FxTask_FreeRaw(task);
      return;
    default:
      return;
  }
}

extern "C" void CL_CDECL CL_Mat4_BuildCameraInvPose(uint8_t* obj);                          // 0x004eb110
extern "C" void CL_CDECL CL_Tex_CalcSubRectUV(const void* tbl, int32_t idx, float* out_uv); // 0x004eb5c0
extern "C" void CL_CDECL CL_Mat4_MulRevProxy(float* out, const float* a, const float* b);   // 0x004eb2e0
extern "C" uint32_t CL_CDECL CL_D3D_DrawTwoVertPrim(
    const float* mat16, const float* pos_arr, const float* uv_arr,
    const int32_t* rgba_arr, uint32_t flags);                                               // 0x00485f50

static const int16_t kHitSparkSubRectIdx_00595288[7] = { 0, -1, 1, 2, 3, 4, 5 };
static const int32_t kHitSparkColors_005d40d8[4][4] = {
  { 0x70, 0x90, 0xc0, 0x80 },
  { 0x80, 0x80, 0x80, 0x80 },
  { 0x50, 0x90, 0xe0, 0x80 },
  { 0x60, 0x80, 0x70, 0x80 },
};
static const uint32_t kHitSparkTexSubRect_005d4118[14] = {
  0x00000000U, 0x003f01ffU,
  0x00000000U, 0x00370037U,
  0x00000038U, 0x0037006fU,
  0x00000070U, 0x003700a7U,
  0x000000a8U, 0x003700dfU,
  0x000000e0U, 0x00370117U,
  0x00000118U, 0x0037014fU,
};

// 0x0049a7e0 FUN_0049a7e0 (draw_hit_spark_0049a7e0)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL draw_hit_spark_0049a7e0(CLFxRawTask* task, uintptr_t out_pkt) {
  (void)out_pkt;
  const uint8_t* w = static_cast<const uint8_t*>(task->work);
  const uint32_t pos_hex[8] = {
    0xc0900000U, 0xc0900000U, 0x00000000U, 0x3f800000U,
    0x40900000U, 0x40900000U, 0x00000000U, 0x3f800000U,
  };
  float local_pos[8]{};
  std::memcpy(local_pos, pos_hex, sizeof(local_pos));
  const uint32_t uv_hex[48] = {
    0x3abfc000U, 0x3e82f800U, 0x3f800000U, 0x00000000U,
    0x3d599400U, 0x3eeb5000U, 0x3f800000U, 0x00000000U,
    0x3d658e00U, 0x3e82f800U, 0x3f800000U, 0x00000000U,
    0x3ddc9200U, 0x3eeb5000U, 0x3f800000U, 0x00000000U,
    0x3de28f00U, 0x3e82f800U, 0x3f800000U, 0x00000000U,
    0x3e262d00U, 0x3eeb5000U, 0x3f800000U, 0x00000000U,
    0x3e292b80U, 0x3e82f800U, 0x3f800000U, 0x00000000U,
    0x3e5e1100U, 0x3eeb5000U, 0x3f800000U, 0x00000000U,
    0x3e610f80U, 0x3e82f800U, 0x3f800000U, 0x00000000U,
    0x3e8afa80U, 0x3eeb5000U, 0x3f800000U, 0x00000000U,
    0x3e8c79c0U, 0x3e82f800U, 0x3f800000U, 0x00000000U,
    0x3ea6ec80U, 0x3eeb5000U, 0x3f800000U, 0x00000000U,
  };
  float local_uv[48]{};
  std::memcpy(local_uv, uv_hex, sizeof(local_uv));
  int16_t col_idx = 0, flash_age = 0;
  std::memcpy(&col_idx, w + 0x15aU, 2U);
  std::memcpy(&flash_age, w + 2U, 2U);
  int32_t local_rgba[8]{};
  std::memcpy(&local_rgba[0], kHitSparkColors_005d40d8[col_idx], 16U);
  std::memcpy(&local_rgba[4], kHitSparkColors_005d40d8[col_idx], 16U);
  CL_Mat4_BuildCameraInvPose(reinterpret_cast<uint8_t*>(task));
  uint32_t uVar4 = static_cast<uint32_t>(static_cast<int32_t>(flash_age) >> 1);
  if (6U < uVar4) uVar4 = 6U;
  const int16_t sub_idx = kHitSparkSubRectIdx_00595288[uVar4];
  if (sub_idx < 0) return 0U;
  float local_60[8]{};
  CL_Tex_CalcSubRectUV(kHitSparkTexSubRect_005d4118, static_cast<int32_t>(sub_idx), local_60);
  float local_40[16]{};
  const uint8_t* cam = cl_ptr32_decode<const uint8_t>(CL_GLOBAL_VAR(uint32_t, g_ActiveCameraPtr, 0x00ad6408));
  CL_Mat4_MulRevProxy(local_40, reinterpret_cast<const float*>(reinterpret_cast<const uint8_t*>(task) + 0x50U),
                      reinterpret_cast<const float*>(cam + 0x1f0U));
  const uint32_t r = CL_D3D_DrawTwoVertPrim(
      local_40, local_pos, local_uv + static_cast<size_t>(sub_idx) * 8U, local_rgba, 0x56U);
  ++g_FxDrawCount;
  return r;
}

// 0x0049a610 FUN_0049a610 (step_hit_spark_0049a610)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL step_hit_spark_0049a610(CLFxRawTask* task) {
  int16_t* ps = static_cast<int16_t*>(task->work);
  const uint32_t phase = CL_GLOBAL_VAR(uint32_t, g_GameUpdatePhase, 0x00acad58);
  if (phase == 0U) {
    if (*menu_slot_u8(0x00ad63ecU) != 0U) return;
    CL_Unk0049aed0(ps);
    CL_Unk0049aef0(ps);
    if (*menu_slot_u8(0x00ad638aU) == 0U ||
        (((static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(task->id)))) +
          CL_GLOBAL_VAR(uint32_t, g_LoopFrameCounter, 0x00afc6b8)) & 1U) == 0U) {
      CL_Fx_Step6BouncingParticles(ps);
    }
    if (ps[0] == 2 && ps[2] == 2 && ps[0xac] == 2) {
      task->state = 3U;
      return;
    }
  }
  if (phase == 2U && CL_Pad_SetVibration(0, 0, 0, 0, 0) == 0U) {
    uintptr_t& cmd_ptr = CL_GLOBAL_VAR(uintptr_t, g_RenderCmdPtr, 0x007b4180);
    const uintptr_t base = cmd_ptr;
    const uintptr_t buf_end =
        reinterpret_cast<uintptr_t>(CL_GLOBAL_PTR(uint8_t, g_RenderCmdPool, 0x007b4188)) + 0xc0000U +
        static_cast<uintptr_t>(CL_GLOBAL_VAR(uint32_t, g_GpuActiveBufIdx, 0x00ad9d30)) * 0xc0000U;
    if (0x2000 < static_cast<int32_t>(static_cast<uint32_t>(buf_end - base) & 0xfffffff0U)) {
      CL_Mat4_BuildCameraInvPose(reinterpret_cast<uint8_t*>(task));
      int32_t qwc = CL_Gs_EmitPacketRegs_0049a770(base + 0x10U);
      if (ps[0] == 1) {
        qwc += static_cast<int32_t>(draw_hit_spark_0049a7e0(task, base + static_cast<uintptr_t>(qwc + 1) * 0x10U));
      }
      if (ps[2] == 1) {
        qwc += CL_Fx_DrawHitSparkRings0049ab20(task, base + static_cast<uintptr_t>(qwc + 1) * 0x10U);
      }
      if (ps[0xac] == 1) {
        qwc += CL_Fx_DrawHitSparkSplash0049aff0(task, base + static_cast<uintptr_t>(qwc + 1) * 0x10U);
      }
      CL_D3D_PrepareAdditive854(static_cast<uint32_t>(base + static_cast<uintptr_t>(qwc + 1) * 0x10U));
      if (qwc != 0) {
        CL_NoOpLog();
      }
      cmd_ptr = cmd_ptr + static_cast<uintptr_t>(qwc + 2) * 0x10U;
    }
  }
}

// 0x0049b4c0 FUN_0049b4c0 (fx_hit_spark_init_0049b4c0)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL fx_hit_spark_init_0049b4c0(CLFxRawTask* task) {
  if (CL_Pad_SetVibration(0, 0, 0, 0, 0) != 0U) {
    CL_FxTask_FreeRaw(task);
    return -1;
  }
  ++CL_GLOBAL_VAR(uint32_t, g_HitSparkSeq_00937644, 0x00937644);
  uint8_t* tb = reinterpret_cast<uint8_t*>(task);
  uint8_t* w = static_cast<uint8_t*>(task->work);
  CL_GameMode_DummyIdle();
  const int16_t neg1 = -1;
  const int16_t one16 = 1;
  std::memcpy(w + 2U, &neg1, 2U);
  std::memcpy(w + 6U, &neg1, 2U);
  std::memcpy(w + 0U, &one16, 2U);
  std::memcpy(w + 4U, &one16, 2U);
  const uint32_t z32 = 0U;
  std::memcpy(tb + 0x2cU, &z32, 4U);
  CL_Vec3_NormalizeVec4(reinterpret_cast<float*>(w + 0x160U), reinterpret_cast<const float*>(tb + 0x20U));
  std::memcpy(w + 0x16cU, &z32, 4U);
  auto hex_f = [](uint32_t u) -> float { float f = 0.0f; std::memcpy(&f, &u, 4U); return f; };
  float local_40[4]{};
  CL_Vec4_Scale(local_40, reinterpret_cast<const float*>(w + 0x160U), hex_f(0x40400000U));
  float local_30[12]{};
  for (int32_t i = 0; i < 3; ++i) {
    float* v = local_30 + i * 4;
    v[0] = CL_Fx_RandScale(hex_f(0x40000000U)) - 1.0f;
    v[1] = CL_Fx_RandScale(hex_f(0x40000000U)) - 1.0f;
    v[2] = CL_Fx_RandScale(hex_f(0x40000000U)) - 1.0f;
    v[3] = 0.0f;
    CL_Vec4_Add(v, v, local_40);
    CL_Vec3_NormalizeVec4(v, v);
    v[3] = 0.0f;
    uint8_t* sp0 = w + 0x08U + static_cast<size_t>(i) * 0x20U;
    uint8_t* sp1 = w + 0x18U + static_cast<size_t>(i) * 0x20U;
    CL_Vec4_Scale(reinterpret_cast<float*>(sp0), v, hex_f(0xc1900000U));
    CL_Vec4_Scale(reinterpret_cast<float*>(sp1), v, hex_f(0xc0400000U));
    const uint32_t one_bits = 0x3f800000U;
    std::memcpy(sp0 + 12U, &one_bits, 4U);
    std::memcpy(sp1 + 12U, &one_bits, 4U);
  }
  std::memcpy(w + 0x158U, &one16, 2U);
  const uint32_t one_bits = 0x3f800000U;
  std::memcpy(tb + 0x3cU, &one_bits, 4U);
  for (int32_t i = 0; i < 6; ++i) {
    float* p_pos = reinterpret_cast<float*>(w + 0x68U + static_cast<size_t>(i) * 0x20U);
    float* p_vel = reinterpret_cast<float*>(w + 0x78U + static_cast<size_t>(i) * 0x20U);
    const float sc = CL_Fx_RandScale(hex_f(0x3f000000U));
    CL_Vec4_Scale(p_vel, local_30, sc);
    CL_Vec4_Add(p_pos, p_pos, reinterpret_cast<const float*>(tb + 0x30U));
    CL_Vec4_Copy(p_pos, tb + 0x30U);
    p_pos[3] = 1.0f;
    CL_Vec4_Scale(p_vel, reinterpret_cast<const float*>(w + 0x160U), hex_f(0xbe999999U));
    p_vel[0] = (CL_Fx_RandScale(hex_f(0x3e999999U)) - 0.29999998f) + p_vel[0];
    p_vel[1] = CL_Fx_RandScale(hex_f(0xbf199999U)) + p_vel[1];
    p_vel[2] = (CL_Fx_RandScale(hex_f(0x3e999999U)) - 0.29999998f) + p_vel[2];
    const int16_t life = static_cast<int16_t>(CL_Fx_RandMod(0x14) + 0x14);
    std::memcpy(w + 0x84U + static_cast<size_t>(i) * 0x20U, &life, 2U);
  }
  const int16_t color_id = static_cast<int16_t>(tb[0xd0U] & 3U);
  std::memcpy(w + 0x15aU, &color_id, 2U);
  std::memset(tb + 0x20U, 0, 16U);
  const float s4[4] = { 1.0f, 1.0f, 1.0f, 0.0f };
  std::memcpy(tb + 0x40U, s4, 16U);
  task->state = 1U;
  return 0;
}

// 0x0049a5c0 FUN_0049a5c0 (CL_Fx_TickHitSpark)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL tick_hit_spark_0049a5c0(CLFxRawTask* task) {
  switch (task->state) {
    case 0U:
      if (fx_hit_spark_init_0049b4c0(task) != 0) return;
      step_hit_spark_0049a610(task);
      return;
    case 1U:
      step_hit_spark_0049a610(task);
      return;
    case 2U:
      task->state = 3U;
      return;
    case 3U:
      CL_FxTask_FreeRaw(task);
      return;
    default:
      return;
  }
}

// 0x00494f90 FUN_00494f90 (fx_land_dust_step_work_00494f90)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL fx_land_dust_step_work_00494f90(uint8_t* w) {
  int16_t age = 0, max_age = 0;
  std::memcpy(&age, w + 0x20U, 2U);
  std::memcpy(&max_age, w + 0x22U, 2U);
  if (age < max_age) {
    float spd = rd_f32(w, 0x1cU) - 0.02f;
    if (spd < 0.0f) spd = 0.0f;
    std::memcpy(w + 0x1cU, &spd, 4U);
    const float ang = rd_f32(w, 0x18U);
    const float delta[4] = { std::cos(ang) * spd, -0.19999999f, std::sin(ang) * spd, 1.0f };
    CL_Vec3_AddProxy(reinterpret_cast<float*>(w + 0x08U), reinterpret_cast<const float*>(w + 0x08U), delta);
    age = static_cast<int16_t>(age + 1);
    std::memcpy(w + 0x20U, &age, 2U);
    return 1U;
  }
  return 0U;
}

extern "C" void CL_CDECL CL_Mat4_BuildCameraInvPose(uint8_t* obj);                                  // 0x004eb110
extern "C" void CL_CDECL CL_2DPrim_BeginPreset(uint32_t flags);                                     // 0x004e07a0
extern "C" void CL_CDECL CL_2DPrim_EndPreset(void);                                                 // 0x004e07c0
extern "C" void CL_CDECL CL_Mat4_SetRowsAddPosProxy(float* out, const float* m_in, const float* p); // 0x004eb2c0
extern "C" void CL_CDECL CL_Mat4_MulRevProxy(float* out, const float* a, const float* b);           // 0x004eb2e0

// 0x00494d10 FUN_00494d10 (draw_land_dust_00494d10)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL draw_land_dust_00494d10(CLFxRawTask* task, uintptr_t out_pkt) {
  (void)out_pkt;
  const uint8_t* w = static_cast<const uint8_t*>(task->work);
  const float uvs[8] = { 0.62548828125f, 0.00390625f, 1.0f, 0.0f, 0.67138671875f, 0.37109375f, 1.0f, 0.0f };
  const int32_t col_tbl[3][4] = { { 0x80, 0x80, 0x80, 0x40 }, { 0x20, 0x20, 0x20, 0x70 }, { 0x80, 0x80, 0x80, 0x40 } };
  CL_Mat4_BuildCameraInvPose(reinterpret_cast<uint8_t*>(task));
  const uint32_t grp = static_cast<uint32_t>(task->pad0c);
  int32_t cols[8] = { col_tbl[grp][0], col_tbl[grp][1], col_tbl[grp][2], col_tbl[grp][3],
                      col_tbl[grp][0], col_tbl[grp][1], col_tbl[grp][2], col_tbl[grp][3] };
  uint32_t ret = 0U;
  CL_2DPrim_BeginPreset(0x56U);
  int16_t age = 0, max_age = 0;
  std::memcpy(&age, w + 0x20U, 2U);
  std::memcpy(&max_age, w + 0x22U, 2U);
  if (age < max_age) {
    const int32_t base_a = col_tbl[grp][3];
    int32_t alpha_ps2 = base_a;
    if (age < (max_age >> 2)) {
      alpha_ps2 = (static_cast<int32_t>(age) * base_a) / (static_cast<int32_t>(max_age) / 4);
    }
    if ((max_age >> 1) < age) {
      const int32_t half = static_cast<int32_t>(max_age) / 2;
      alpha_ps2 = base_a - ((static_cast<int32_t>(age) - half) * base_a) / half;
    }
    cols[3] = alpha_ps2;
    cols[7] = alpha_ps2;
    const float sz = ((static_cast<float>(age) * 1.4f) / static_cast<float>(max_age) + 1.0f) * 3.0f;
    const float nsz = sz * -1.0f;
    const float pts[8] = { nsz, nsz, nsz, 1.0f, sz, sz, nsz, 1.0f };
    float mat[16]{};
    const uint8_t* cam = cl_ptr32_decode<const uint8_t>(CL_GLOBAL_VAR(uint32_t, g_ActiveCameraPtr, 0x00ad6408));
    CL_Mat4_SetRowsAddPosProxy(mat, reinterpret_cast<const float*>(cam + 0x1f0U), reinterpret_cast<const float*>(w + 0x08U));
    CL_Mat4_MulRevProxy(mat, reinterpret_cast<const float*>(reinterpret_cast<const uint8_t*>(task) + 0x50U), mat);
    ret = CL_Fx_EmitSprite2Verts(mat, pts, uvs, cols);
  }
  CL_2DPrim_EndPreset();
  return ret;
}

// 0x00494b60 FUN_00494b60 (fx_land_dust_step_00494b60)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL fx_land_dust_step_00494b60(CLFxRawTask* task) {
  const uint32_t phase = CL_GLOBAL_VAR(uint32_t, g_GameUpdatePhase, 0x00acad58);
  if (phase == 0U) {
    if (*menu_slot_u8(0x00ad63ecU) != 0U) return;
    if (*menu_slot_u8(0x00ad638aU) != 0U &&
        (((static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(task->id)))) +
          CL_GLOBAL_VAR(uint32_t, g_LoopFrameCounter, 0x00afc6b8)) & 1U) != 0U) {
      return;
    }
    uint8_t* w = static_cast<uint8_t*>(task->work);
    const uint32_t cur_g = CL_GLOBAL_VAR(uint32_t, g_LandDustGen_00936e98, 0x00936e98) & 0xffffU;
    int32_t diff = static_cast<int32_t>(cur_g) - static_cast<int32_t>(rd_u32(w, 0x28U));
    if (diff < 0) diff += 0xffff;
    if (0x0c < diff) {
      task->state = 3U;
      return;
    }
    if (fx_land_dust_step_work_00494f90(w) == 0U) {
      task->state = 2U;
      return;
    }
  }
  if (phase == 2U) {
    uintptr_t& cmd_ptr = CL_GLOBAL_VAR(uintptr_t, g_RenderCmdPtr, 0x007b4180);
    const uintptr_t base = cmd_ptr;
    const uintptr_t buf_end =
        reinterpret_cast<uintptr_t>(CL_GLOBAL_PTR(uint8_t, g_RenderCmdPool, 0x007b4188)) + 0xc0000U +
        static_cast<uintptr_t>(CL_GLOBAL_VAR(uint32_t, g_GpuActiveBufIdx, 0x00ad9d30)) * 0xc0000U;
    if (0x700 < static_cast<int32_t>(static_cast<uint32_t>(buf_end - base) & 0xfffffff0U) &&
        CL_Pad_SetVibration(0, 0, 0, 0, 0) == 0U) {
      const int32_t n1 = CL_Gs_EmitPacketRegs_00494c80(base + 0x10U);
      const int32_t n2 = static_cast<int32_t>(draw_land_dust_00494d10(task, base + static_cast<uintptr_t>(n1 + 1) * 0x10U));
      CL_D3D_PrepareAdditive814(static_cast<uint32_t>(base + static_cast<uintptr_t>(n1 + n2 + 1) * 0x10U));
      const int32_t tot = n1 + n2;
      if (tot != 0) {
        CL_NoOpLog();
      }
      cmd_ptr = cmd_ptr + static_cast<uintptr_t>(tot + 2) * 0x10U;
    }
  }
}

// 0x004f1f80 FUN_004f1f80 (CL_Fx_SetBlurAnchor)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Fx_SetBlurAnchor(const void* pos4, uint32_t scale_bits) {
  CL_Vec4_Copy(CL_GLOBAL_PTR(float, g_FxBlurAnchor_00a73e34, 0x00a73e34), pos4);
  CL_GLOBAL_VAR(uint32_t, g_FxBlurScale_00a80dc8, 0x00a80dc8) = scale_bits;
}

// 0x00495010 FUN_00495010 (fx_land_dust_init_00495010)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL fx_land_dust_init_00495010(CLFxRawTask* task) {
  if (CL_Pad_SetVibration(0, 0, 0, 0, 0) != 0U) {
    CL_FxTask_FreeRaw(task);
    return -1;
  }
  uint8_t* w = static_cast<uint8_t*>(task->work);
  uint32_t& gen = CL_GLOBAL_VAR(uint32_t, g_LandDustGen_00936e98, 0x00936e98);
  const uint32_t g16 = gen & 0xffffU;
  std::memcpy(w + 0x28U, &g16, 4U);
  const uint16_t next_g = static_cast<uint16_t>((gen & 0xffffU) + 1U);
  gen = (gen & 0xffff0000U) | static_cast<uint32_t>(next_g);
  const float ang = CL_Fx_RandScale(6.28318548f) - 3.14159274f;
  const float dir[4] = { std::cos(ang), 0.0f, std::sin(ang), 1.0f };
  CL_Vec4_Scale(reinterpret_cast<float*>(w + 0x08U), dir, 0.0f);
  std::memcpy(w + 0x18U, &ang, 4U);
  const uint32_t spd_bits = 0x3eccccccU;
  std::memcpy(w + 0x1cU, &spd_bits, 4U);
  const int16_t z16 = 0;
  std::memcpy(w + 0x20U, &z16, 2U);
  const int16_t max_age = static_cast<int16_t>(CL_Fx_RandMod(10) + 0x0f);
  std::memcpy(w + 0x22U, &max_age, 2U);
  if (task->pad0c != 2U) {
    CL_Fx_SetBlurAnchor(task->pos, 0x3eccccccU);
  }
  std::memset(reinterpret_cast<uint8_t*>(task) + 0x20U, 0, 16U);
  task->state = 1U;
  task->pos[1] -= 3.0f;
  return 0;
}

// 0x00494b10 FUN_00494b10 (CL_Fx_TickLandDust)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL tick_land_dust_00494b10(CLFxRawTask* task) {
  switch (task->state) {
    case 0U:
      if (fx_land_dust_init_00495010(task) != 0) return;
      fx_land_dust_step_00494b60(task);
      return;
    case 1U:
      fx_land_dust_step_00494b60(task);
      return;
    case 2U:
      task->state = 3U;
      return;
    case 3U:
      CL_FxTask_FreeRaw(task);
      return;
    default:
      return;
  }
}

// 0x004a6640 FUN_004a6640 (fx_shockwave_step_particles_004a6640)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL fx_shockwave_step_particles_004a6640(CLFxRawTask* task) {
  uint8_t* w = static_cast<uint8_t*>(task->work);
  int16_t status = 0;
  std::memcpy(&status, w + 6U, 2U);
  if (status == 1) {
    const float acc[4] = { 0.0f, 0.0f, 0.0f, 0.94f }; // 0x3f70a3d7
    CL_Fx_StepParticles(reinterpret_cast<FxParticle32*>(w + 0x2020U), acc, 0x80);
    int32_t alive = 0;
    for (int32_t i = 0; i < 0x80; ++i) {
      int16_t age = 0;
      std::memcpy(&age, w + 0x203cU + static_cast<size_t>(i) * 0x20U, 2U);
      if (age != 0) ++alive;
    }
    std::memcpy(&status, w + 6U, 2U);
    if (alive == 0 && status == 1) {
      const int16_t done = 2;
      std::memcpy(w + 6U, &done, 2U);
    }
  }
}

// 0x004a63e0 FUN_004a63e0 (fx_shockwave_gs_setup_004a63e0)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL fx_shockwave_gs_setup_004a63e0(uintptr_t out_pkt) {
  const int32_t n1 = CL_Gs_WriteReg(6U, 0, 0xe9343700U, 0x2006a005U, out_pkt);
  const int32_t n2 = CL_Gs_WriteReg(8U, 0, 0x00abe80aU, 0xbcU, out_pkt + static_cast<uintptr_t>(n1) * 0x10U);
  const int32_t n3 = CL_Gs_WriteReg(0x47U, 0, 0x71201U, 0U, out_pkt + static_cast<uintptr_t>(n1 + n2) * 0x10U);
  int32_t tot = n1 + n2 + n3;
  const int32_t n4 = CL_Gs_WriteReg(0x42U, 0, 0x44U, 0x40U, out_pkt + static_cast<uintptr_t>(tot) * 0x10U);
  tot += n4;
  const int32_t n5 = CL_Gs_WriteReg(0x42U, 0, 0x48U, 0x40U, out_pkt + static_cast<uintptr_t>(tot) * 0x10U);
  return n5 + tot;
}

// 0x004af840 FUN_004af840 (CL_Fx_DrawShockwaveRing_004af840)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Fx_DrawShockwaveRing_004af840(
    const void* pts_void, int32_t count, float base_sz, const int32_t* rgba, uintptr_t out_pkt) {
  (void)out_pkt;
  const FxParticle32* pts = static_cast<const FxParticle32*>(pts_void);
  const float uvs[8] = { 0.62548828125f, 0.00390625f, 1.0f, 0.0f, 0.67138671875f, 0.37109375f, 1.0f, 0.0f };
  uint32_t ret = 0U;
  CL_2DPrim_BeginPreset(0x56U);
  const uint8_t* cam = cl_ptr32_decode<uint8_t>(CL_GLOBAL_VAR(uint32_t, g_ActiveCameraPtr, 0x00ad6408));
  for (int32_t i = 0; i < count; ++i) {
    const int16_t age = pts[i].age;
    if (age == 0) continue;
    const int32_t max_age = static_cast<int32_t>(pts[i].max_age);
    const int32_t elapsed = max_age - static_cast<int32_t>(age);
    int32_t a_ps2 = rgba[3];
    if (elapsed < (max_age >> 2)) {
      a_ps2 = (elapsed * rgba[3]) / (max_age >> 2);
    }
    if (age < (max_age >> 1)) {
      a_ps2 = (static_cast<int32_t>(age) * 2 * rgba[3]) / max_age;
    }
    const int32_t cols[8] = { rgba[0], rgba[1], rgba[2], a_ps2, rgba[0], rgba[1], rgba[2], a_ps2 };
    const float sz = ((static_cast<float>(elapsed) * 1.4f) / static_cast<float>(max_age) + 1.0f) * base_sz;
    const float qpts[8] = { -sz, -sz, 0.0f, 1.0f, sz, sz, 0.0f, 1.0f };
    float m_cur[16]{};
    CL_Mat4_SetRowsAddPosProxy(m_cur, reinterpret_cast<const float*>(cam + 0x1f0U), pts[i].pos);
    CL_Mat4_MulRevProxy(m_cur, reinterpret_cast<const float*>(cam + 0xf0U), m_cur);
    ret = CL_Fx_EmitSprite2Verts(m_cur, qpts, uvs, cols);
  }
  CL_2DPrim_EndPreset();
  return ret;
}

// 0x004a6470 FUN_004a6470 (shockwave dust ring draw)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL draw_shockwave_004a6470(CLFxRawTask* task, uintptr_t out_pkt) {
  const uint8_t* w = static_cast<const uint8_t*>(task->work);
  const int32_t rgba[4] = { 0x70, 0x60, 0x60, 0x38 };
  const int32_t n1 = CL_Gs_WriteReg(0x42U, 0, 0x44U, 0x40U, out_pkt);
  const int32_t n2 = CL_Gs_WriteReg(0x47U, 0, 0x71101U, 0U, out_pkt + static_cast<uintptr_t>(n1) * 0x10U);
  const int32_t n3 = static_cast<int32_t>(CL_Fx_DrawShockwaveRing_004af840(
      w + 0x2020U, 0x80, rd_f32(w, 0x14U) * 0.6f, rgba, out_pkt + static_cast<uintptr_t>(n1 + n2) * 0x10U));
  return n3 + n1 + n2;
}

// 0x004a6510 FUN_004a6510 (fx_shockwave_emit_ring_004a6510)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL fx_shockwave_emit_ring_004a6510(CLFxRawTask* task, const float* origin, int32_t count) {
  uint8_t* w = static_cast<uint8_t*>(task->work);
  if (count < 1) {
    const int16_t st1 = 1;
    std::memcpy(w + 6U, &st1, 2U);
    return;
  }
  const float* quad_tbl = cl_ptr32_decode<const float>(rd_u32(w, 0x0cU));
  const float radius = rd_f32(w, 0x10U);
  const float size_base = rd_f32(w, 0x14U);
  const float out_speed = rd_f32(w, 0x18U);
  for (int32_t i = 0; i < count; ++i) {
    const uint32_t idx = static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(rd_u16(w, 2U))));
    const uint16_t next_idx = static_cast<uint16_t>((static_cast<uint8_t>(idx) + 1U) & 0x7fU);
    std::memcpy(w + 2U, &next_idx, 2U);
    const size_t q = static_cast<size_t>(idx & 3U) * 2U;
    float dir[4] = {
      CL_Fx_RandScale(quad_tbl[q + 0U]),
      0.0f,
      CL_Fx_RandScale(quad_tbl[q + 1U]),
      0.0f
    };
    CL_Vec3_NormalizeVec4(dir, dir);
    dir[3] = 0.0f;
    uint8_t* pt = w + 0x2020U + static_cast<size_t>(idx) * 0x20U;
    CL_Vec4_Scale(reinterpret_cast<float*>(pt), dir, radius);
    CL_Vec4_Add(reinterpret_cast<float*>(pt), reinterpret_cast<const float*>(pt), origin);
    const float py = rd_f32(pt, 4U) + size_base * 0.1f;
    const float one = 1.0f;
    std::memcpy(pt + 4U, &py, 4U);
    std::memcpy(pt + 12U, &one, 4U);
    CL_Vec4_Scale(reinterpret_cast<float*>(pt + 0x10U), dir, out_speed);
    const uint32_t vy_bits = 0xbef5c290U;
    std::memcpy(pt + 0x14U, &vy_bits, 4U);
    const int16_t life = static_cast<int16_t>(CL_Fx_RandMod(5) * 10);
    std::memcpy(pt + 0x1cU, &life, 2U);
    std::memcpy(pt + 0x1eU, &life, 2U);
  }
  const int16_t st1 = 1;
  std::memcpy(w + 6U, &st1, 2U);
}

// 0x004a62d0 FUN_004a62d0 (shockwave dust ring step)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL step_shockwave_004a62d0(CLFxRawTask* task) {
  uint8_t* w = static_cast<uint8_t*>(task->work);
  const uint32_t phase = CL_GLOBAL_VAR(uint32_t, g_GameUpdatePhase, 0x00acad58);
  if (phase == 0U) {
    if (*menu_slot_u8(0x00ad63ecU) != 0U) return;
    if (*menu_slot_u8(0x00ad638aU) != 0U &&
        (((static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(task->id)))) +
          CL_GLOBAL_VAR(uint32_t, g_LoopFrameCounter, 0x00afc6b8)) & 1U) != 0U) {
      return;
    }
    fx_shockwave_step_particles_004a6640(task);
    if (w[5] != 0U) {
      int16_t ring_cnt = 0;
      std::memcpy(&ring_cnt, w + 10U, 2U);
      fx_shockwave_emit_ring_004a6510(task, task->pos, static_cast<int32_t>(ring_cnt));
      w[5] = static_cast<uint8_t>(w[5] - 1U);
    }
    int16_t status = 0;
    std::memcpy(&status, w + 6U, 2U);
    if (status == 2) {
      task->state = 2U;
      return;
    }
  }
  if (phase == 2U) {
    CL_Mat4_BuildCameraInvPose(reinterpret_cast<uint8_t*>(task));
    uintptr_t& cmd_ptr = CL_GLOBAL_VAR(uintptr_t, g_RenderCmdPtr, 0x007b4180);
    const uintptr_t base = cmd_ptr;
    const uintptr_t buf_end =
        reinterpret_cast<uintptr_t>(CL_GLOBAL_PTR(uint8_t, g_RenderCmdPool, 0x007b4188)) + 0xc0000U +
        static_cast<uintptr_t>(CL_GLOBAL_VAR(uint32_t, g_GpuActiveBufIdx, 0x00ad9d30)) * 0xc0000U;
    if (0x8000 < static_cast<int32_t>(static_cast<uint32_t>(buf_end - base) & 0xfffffff0U)) {
      const int32_t n1 = fx_shockwave_gs_setup_004a63e0(base + 0x10U);
      const int32_t n2 = draw_shockwave_004a6470(task, base + static_cast<uintptr_t>(n1 + 1) * 0x10U);
      CL_D3D_PrepareAdditive854(static_cast<uint32_t>(base + static_cast<uintptr_t>(n1 + n2 + 1) * 0x10U));
      const int32_t tot = n1 + n2;
      if (tot != 0) {
        CL_NoOpLog();
      }
      cmd_ptr = cmd_ptr + static_cast<uintptr_t>(tot + 2) * 0x10U;
    }
  }
}

// 0x004a66c0 FUN_004a66c0 (fx_shockwave_init_004a66c0)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL fx_shockwave_init_004a66c0(CLFxRawTask* task) {
  uint8_t* w = static_cast<uint8_t*>(task->work);
  const uint16_t z16 = 0U;
  for (int32_t i = 0; i < 0x100; ++i) {
    std::memcpy(w + 0x3cU + static_cast<size_t>(i) * 0x20U, &z16, 2U);
  }
  for (int32_t i = 0; i < 0x80; ++i) {
    std::memcpy(w + 0x203cU + static_cast<size_t>(i) * 0x20U, &z16, 2U);
  }
  std::memcpy(w + 0U, &z16, 2U);
  std::memcpy(w + 2U, &z16, 2U);
  std::memcpy(w + 8U, &z16, 2U);
  std::memcpy(w + 6U, &z16, 2U);
  float plane[4]{};
  if (CL_Stage_EvalFloor(plane, task->pos) == 0ULL) {
    CL_FxTask_FreeRaw(task);
    return -1;
  }
  task->pos[1] = plane[3];
  std::memcpy(w + 0x1cU, &plane[3], 4U);
  uint8_t* tb = reinterpret_cast<uint8_t*>(task);
  std::memset(tb + 0x20U, 0, 16U);
  const float scale4[4] = { 1.0f, 1.0f, 1.0f, 0.0f };
  std::memcpy(tb + 0x40U, scale4, 16U);
  int16_t ring_cnt = 0;
  std::memcpy(&ring_cnt, w + 10U, 2U);
  fx_shockwave_emit_ring_004a6510(task, task->pos, static_cast<int32_t>(ring_cnt));
  task->pos[3] = 1.0f;
  task->state = 1U;
  return 0;
}

// 0x004a6280 FUN_004a6280 (CL_Fx_TickShockwave)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL tick_shockwave_004a6280(CLFxRawTask* task) {
  switch (task->state) {
    case 0U:
      if (fx_shockwave_init_004a66c0(task) != 0) return;
      step_shockwave_004a62d0(task);
      return;
    case 1U:
      step_shockwave_004a62d0(task);
      return;
    case 2U:
      task->state = 3U;
      return;
    case 3U:
      CL_FxTask_FreeRaw(task);
      return;
    default:
      return;
  }
}

extern "C" float    CL_CDECL CL_Vec4_SubAndLen(float* out, const float* a, const float* b);            // 0x004eb1e0
extern "C" void     CL_CDECL CL_Vec4_Clamp(float* out, const float* v, float lo, float hi);            // 0x005443e0
extern "C" uint32_t CL_CDECL CL_Item_Pickup(int32_t item_id, int32_t mode);                            // 0x00508400
extern "C" void     CL_CDECL CL_Unk004f98e0(void);                                                     // 0x004f98e0
extern "C" void     CL_CDECL CL_Hud_TickLockLight(void);                                               // 0x004f9940
extern "C" void     CL_CDECL CL_Unk004f9a60(void);                                                     // 0x004f9a60
extern "C" void     CL_CDECL CL_Unk004fa8a0(int32_t idx);                                              // 0x004fa8a0

// 0x004fa8d0 FUN_004fa8d0 (soul_orb_debug_label_004fa8d0)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL soul_orb_debug_label_004fa8d0(
    int32_t val, const float* pos4, int32_t dx, int32_t dy, int32_t color_mode) {
  (void)val;
  (void)dx;
  (void)dy;
  (void)color_mode;
  const uint8_t* cam = cl_ptr32_decode<const uint8_t>(
      CL_GLOBAL_VAR(uint32_t, g_ActiveCameraPtr, 0x00ad6408));
  int32_t screen[4]{};
  CL_Mat4_TransformVec4W(screen, reinterpret_cast<const float*>(cam + 0xf0U), pos4, 0);
  if (CL_Color_CountOverflows(reinterpret_cast<const uint32_t*>(screen), 1LL) != 0ULL) {
    return 0;
  }
  CL_NoOpLog();
  return 1;
}

// 0x004f9f30 FUN_004f9f30 (draw_soul_orb_flashes_004f9f30)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL draw_soul_orb_flashes_004f9f30(uintptr_t pkt) {
  auto hex_f = [](uint32_t u) -> float { float f = 0.0f; std::memcpy(&f, &u, 4U); return f; };
  int32_t col_pts[8] = { 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80 };
  const float uv_pts[8] = {
    hex_f(0x3e804000U), hex_f(0x3b800000U), 1.0f, 0.0f,
    hex_f(0x3e8fc000U), hex_f(0x3e7c0000U), 1.0f, 0.0f
  };
  const uint8_t* p0 = reinterpret_cast<const uint8_t*>(
      CL_GLOBAL_PTR(uint32_t, g_Player0Buf, 0x00ad9f28));
  const uint8_t* bone11 = cl_ptr32_decode<const uint8_t>(rd_u32(p0, 0x310U));
  float pos_ref[4]{};
  std::memcpy(pos_ref, bone11 + 0xf0U, 16U);

  int32_t qwc = CL_Gs_WriteReg(6U, 0, 0xe9343700U, 0x2006a785U, pkt);
  qwc += CL_Gs_WriteReg(8U, 0, 0x0047d00aU, 0x7cU, pkt + static_cast<uintptr_t>(qwc) * 0x10U);
  qwc += CL_Gs_WriteReg(0x42U, 0, 0x48U, 0x20U, pkt + static_cast<uintptr_t>(qwc) * 0x10U);
  CL_2DPrim_BeginPreset(0x56U);

  const uint8_t* ring0 = CL_GLOBAL_PTR(uint8_t, g_Unk00acb0b8, 0x00acb0b8);
  int32_t last_ret = 0;
  for (int32_t i = 0; i < 16; ++i) {
    int16_t life = 0;
    std::memcpy(&life, ring0 + static_cast<size_t>(i) * 0x10U + 0x0cU, 2U);
    if (life == 0) continue;
    const float sz = static_cast<float>(11 - static_cast<int32_t>(life)) * hex_f(0x3e4cccccU) + hex_f(0x3fccccccU);
    const int32_t alpha = (life > 9) ? 0xc0 : ((static_cast<int32_t>(life) * 3 * 64) / 11);
    col_pts[3] = alpha;
    col_pts[7] = alpha;
    const float neg_sz = -sz;
    const float box[8] = { neg_sz, neg_sz, 0.0f, 1.0f, sz, sz, 0.0f, 1.0f };
    const uint8_t* cam = cl_ptr32_decode<const uint8_t>(
        CL_GLOBAL_VAR(uint32_t, g_ActiveCameraPtr, 0x00ad6408));
    float m1[16]{}, m2[16]{};
    CL_Mat4_SetRowsAddPosProxy(m1, reinterpret_cast<const float*>(cam + 0x1f0U), pos_ref);
    CL_Mat4_MulRevProxy(m2, reinterpret_cast<const float*>(cam + 0xf0U), m1);
    last_ret = static_cast<int32_t>(CL_Fx_EmitSprite2Verts(m2, box, uv_pts, col_pts));
  }
  CL_2DPrim_EndPreset();
  return qwc + last_ret;
}

// 0x004fa170 FUN_004fa170 (draw_soul_orbs_004fa170)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL draw_soul_orbs_004fa170(uintptr_t pkt) {
  (void)pkt;
  auto hex_f = [](uint32_t u) -> float { float f = 0.0f; std::memcpy(&f, &u, 4U); return f; };
  const float sizes[4] = { hex_f(0x3fccccccU), 3.0f, hex_f(0x3fccccccU), 3.0f };
  static const int32_t kOrbColors[4][8] = {
    { 0x60, 0x70, 0xb0, 0x80,  0x60, 0x70, 0xb0, 0x80 },
    { 0x70, 0x80, 0xd0, 0x80,  0x70, 0x80, 0xd0, 0x80 },
    { 0x80, 0x80, 0x88, 0x80,  0x80, 0x80, 0x88, 0x80 },
    { 0x80, 0x80, 0x88, 0x80,  0x80, 0x80, 0x88, 0x80 },
  };
  static const float kQuads[4][8] = {
    { -1.0f, -1.0f, 0.0f, 1.0f,  1.0f,  1.0f, 0.0f, 1.0f },
    {  1.0f, -1.0f, 0.0f, 1.0f, -1.0f,  1.0f, 0.0f, 1.0f },
    {  1.0f,  1.0f, 0.0f, 1.0f, -1.0f, -1.0f, 0.0f, 1.0f },
    { -1.0f,  1.0f, 0.0f, 1.0f,  1.0f, -1.0f, 0.0f, 1.0f },
  };
  CL_2DPrim_BeginPreset(0x56U);
  const uint8_t* cfg = cl_ptr32_decode<const uint8_t>(
      CL_GLOBAL_VAR(uint32_t, g_Unk00602518, 0x00602518));
  const uint8_t* pool = CL_GLOBAL_PTR(uint8_t, g_Unk00ace1c8, 0x00ace1c8);
  const uint8_t* ring = CL_GLOBAL_PTR(uint8_t, g_Unk00acb1b8, 0x00acb1b8);
  const uint32_t* tex_tbl = CL_GLOBAL_PTR(uint32_t, g_Unk00a8ed1c, 0x00a8ed1c);
  int16_t max_slots = 0;
  std::memcpy(&max_slots, cfg, 2U);
  int32_t cur_tex_kind = -1;
  int32_t last_ret = 0;

  for (int32_t i = 0; i < static_cast<int32_t>(max_slots); ++i) {
    const uint8_t* p = ring + static_cast<size_t>(i) * 0x20U;
    int16_t life = 0;
    std::memcpy(&life, p + 0x1cU, 2U);
    if (life == 0) continue;
    int16_t orb_idx = 0;
    std::memcpy(&orb_idx, p + 0x0cU, 2U);
    const uint8_t* orb = pool + static_cast<size_t>(orb_idx) * 0x40U;
    const int32_t cidx = static_cast<int32_t>(static_cast<int8_t>(orb[2U]));
    float sz = sizes[cidx];
    int32_t col_pts[8];
    std::memcpy(col_pts, kOrbColors[cidx], 32U);
    int32_t uv_idx = 0x10;
    if (orb[0U] == 0x10U) {
      int16_t t6 = 0;
      std::memcpy(&t6, orb + 6U, 2U);
      const float f = static_cast<float>(t6) * hex_f(0x3cba2e8cU) + 1.0f;
      sz = (f * f + 2.0f) * sz;
      const int32_t alpha = ((0x2c - static_cast<int32_t>(t6)) * 64) / 0x2c;
      col_pts[3] = alpha;
      col_pts[7] = alpha;
      uv_idx = static_cast<int32_t>(t6) + 4;
    }
    float box[8]{};
    const float* q = kQuads[i & 3];
    CL_Vec3_ScaleKeepW(box + 0, q + 0, sz);
    CL_Vec3_ScaleKeepW(box + 4, q + 4, sz);
    const uint8_t* cam = cl_ptr32_decode<const uint8_t>(
        CL_GLOBAL_VAR(uint32_t, g_ActiveCameraPtr, 0x00ad6408));
    float m1[16]{}, m2[16]{};
    CL_Mat4_SetRowsAddPosProxy(m1, reinterpret_cast<const float*>(cam + 0x1f0U), reinterpret_cast<const float*>(p));
    CL_Mat4_MulRevProxy(m2, reinterpret_cast<const float*>(cam + 0xf0U), m1);
    const int32_t tex_kind = (uv_idx >= 0x10) ? 1 : 0;
    const int32_t is_green = (cidx >= 2) ? 1 : 0;
    float uv[8]{};
    CL_Vec4_Copy(uv + 0, kCrestUvs_0060251c[uv_idx] + 0);
    CL_Vec4_Copy(uv + 4, kCrestUvs_0060251c[uv_idx] + 4);
    if (is_green == 1) {
      if (uv_idx < 0x10) {
        uv[1] += 0.25f;
        uv[5] += 0.25f;
      } else {
        uv[0] += 0.25f;
        uv[4] += 0.25f;
      }
    }
    if (tex_kind != cur_tex_kind) {
      CL_2DPrim_EndPreset();
      const uint32_t th = (tex_kind == 0) ? tex_tbl[1] : tex_tbl[0];
      CL_D3D_SetActiveTexture(reinterpret_cast<uintptr_t>(cl_ptr32_decode<void>(th)));
      CL_2DPrim_BeginPreset(0x56U);
      cur_tex_kind = tex_kind;
    }
    last_ret = static_cast<int32_t>(CL_Fx_EmitSprite2Verts(m2, box, uv, col_pts));
  }

  for (int32_t i = static_cast<int32_t>(max_slots); i < 0x180; ++i) {
    const uint8_t* p = ring + static_cast<size_t>(i) * 0x20U;
    int16_t life = 0;
    std::memcpy(&life, p + 0x1cU, 2U);
    if (life == 0) continue;
    int16_t orb_idx = 0;
    std::memcpy(&orb_idx, p + 0x0cU, 2U);
    const int32_t max_l = static_cast<int32_t>(static_cast<int8_t>(p[0x1fU]));
    const int32_t cidx = static_cast<int32_t>(static_cast<int8_t>(pool[static_cast<size_t>(orb_idx) * 0x40U + 2U]));
    const float sz = (static_cast<float>(life) * sizes[cidx] / static_cast<float>(max_l)) * 0.5f + sizes[cidx] * 0.5f;
    float box[8]{};
    const float* q = kQuads[i & 3];
    CL_Vec3_ScaleKeepW(box + 0, q + 0, sz);
    CL_Vec3_ScaleKeepW(box + 4, q + 4, sz);
    const int32_t uv_idx = (static_cast<int32_t>(static_cast<int8_t>(p[0x1eU])) - static_cast<int32_t>(life)) >> 2;
    const uint8_t* cam = cl_ptr32_decode<const uint8_t>(
        CL_GLOBAL_VAR(uint32_t, g_ActiveCameraPtr, 0x00ad6408));
    float m1[16]{}, m2[16]{};
    CL_Mat4_SetRowsAddPosProxy(m1, reinterpret_cast<const float*>(cam + 0x1f0U), reinterpret_cast<const float*>(p));
    CL_Mat4_MulRevProxy(m2, reinterpret_cast<const float*>(cam + 0xf0U), m1);
    const int32_t tex_kind = (uv_idx >= 0x10) ? 1 : 0;
    const int32_t is_green = (cidx >= 2) ? 1 : 0;
    float uv[8]{};
    CL_Vec4_Copy(uv + 0, kCrestUvs_0060251c[uv_idx] + 0);
    CL_Vec4_Copy(uv + 4, kCrestUvs_0060251c[uv_idx] + 4);
    if (is_green == 1) {
      if (uv_idx < 0x10) {
        uv[1] += 0.25f;
        uv[5] += 0.25f;
      } else {
        uv[0] += 0.25f;
        uv[4] += 0.25f;
      }
    }
    if (tex_kind != cur_tex_kind) {
      CL_2DPrim_EndPreset();
      const uint32_t th = (tex_kind == 0) ? tex_tbl[1] : tex_tbl[0];
      CL_D3D_SetActiveTexture(reinterpret_cast<uintptr_t>(cl_ptr32_decode<void>(th)));
      CL_2DPrim_BeginPreset(0x56U);
      cur_tex_kind = tex_kind;
    }
    last_ret = static_cast<int32_t>(CL_Fx_EmitSprite2Verts(m2, box, uv, kOrbColors[cidx]));
  }
  CL_2DPrim_EndPreset();
  return last_ret;
}

// 0x004f9e60 FUN_004f9e60 (draw_soul_orbs_pass_004f9e60)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL draw_soul_orbs_pass_004f9e60(void) {
  uintptr_t& cmd_ptr = CL_GLOBAL_VAR(uintptr_t, g_RenderCmdPtr, 0x007b4180);
  const uintptr_t base = cmd_ptr + 0x10U;
  int32_t qwc = CL_Gs_WriteReg(6U, 0, 0x29443a00U, 0x2006b566U, base);
  qwc += CL_Gs_WriteReg(8U, 0, 0x00ffe00aU, 0x7cU, base + static_cast<uintptr_t>(qwc) * 0x10U);
  qwc += CL_Gs_WriteReg(0x47U, 0, 0x00071001U, 0U, base + static_cast<uintptr_t>(qwc) * 0x10U);
  qwc += CL_Gs_WriteReg(0x42U, 0, 0x48U, 0x20U, base + static_cast<uintptr_t>(qwc) * 0x10U);
  qwc += draw_soul_orbs_004fa170(base + static_cast<uintptr_t>(qwc) * 0x10U);
  qwc += draw_soul_orb_flashes_004f9f30(base + static_cast<uintptr_t>(qwc) * 0x10U);
  CL_D3D_PrepareAdditive854(static_cast<uint32_t>(base + static_cast<uintptr_t>(qwc) * 0x10U));
  if (qwc > 0 && qwc < 0x1ffe) {
    CL_NoOpLog();
  }
  cmd_ptr = cmd_ptr + static_cast<uintptr_t>(qwc + 2) * 0x10U;
}

// 0x004f9290 FUN_004f9290 (CL_SoulOrbs_Tick)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_SoulOrbs_Tick(void) {
  auto hex_f = [](uint32_t u) -> float { float f = 0.0f; std::memcpy(&f, &u, 4U); return f; };
  const uint32_t phase = CL_GLOBAL_VAR(uint32_t, g_GameUpdatePhase, 0x00acad58);
  const float zero4[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
  uint8_t* pool = CL_GLOBAL_PTR(uint8_t, g_Unk00ace1c8, 0x00ace1c8);
  uint8_t* ring = CL_GLOBAL_PTR(uint8_t, g_Unk00acb1b8, 0x00acb1b8);
  uint8_t* p0 = reinterpret_cast<uint8_t*>(
      CL_GLOBAL_PTR(uint32_t, g_Player0Buf, 0x00ad9f28));

  if (phase == 0U) {
    if ((CL_GLOBAL_VAR(uint32_t, g_PadButtonsPrev, 0x00ad6418) & 0x100000U) != 0U) return;
    if (*menu_slot_u8(0x00ad63ecU) != 0U) return;
    const uint8_t* cfg = cl_ptr32_decode<const uint8_t>(
        CL_GLOBAL_VAR(uint32_t, g_Unk00602518, 0x00602518));
    int16_t max_slots = 0;
    std::memcpy(&max_slots, cfg, 2U);
    for (int32_t i = 0; i < static_cast<int32_t>(max_slots); ++i) {
      uint8_t* o = pool + static_cast<size_t>(i) * 0x40U;
      uint8_t* r = ring + static_cast<size_t>(i) * 0x20U;
      if (static_cast<int8_t>(o[0U]) < 0) continue;
      int16_t life = 0;
      std::memcpy(&life, o + 0x0aU, 2U);
      if (life == 0) {
        CL_Unk004fa8a0(i);
        continue;
      }
      if (*menu_slot_u8(0x00ad638aU) != 0U) {
        life = static_cast<int16_t>(life - 1);
      } else {
        life = static_cast<int16_t>(life - 4);
        if (life < 0) life = 0;
      }
      std::memcpy(o + 0x0aU, &life, 2U);

      const uint8_t* bone11 = cl_ptr32_decode<const uint8_t>(rd_u32(p0, 0x310U));
      float target_pos[4]{};
      std::memcpy(target_pos, bone11 + 0xf0U, 16U);
      float delta[4]{};
      const float dist = CL_Vec4_SubAndLen(delta, target_pos, reinterpret_cast<const float*>(o + 0x10U));
      const uint8_t slowmo = *menu_slot_u8(0x00ad638aU);
      float max_spd = 0.0f;
      bool collected = false;

      switch (static_cast<int32_t>(static_cast<int8_t>(o[0U]))) {
        case 0x00: {
          const int16_t init_t6 = 0x2c;
          std::memcpy(o + 6U, &init_t6, 2U);
          o[0U] = 0x10U;
        }
        [[fallthrough]];
        case 0x10: {
          int16_t t6 = 0;
          std::memcpy(&t6, o + 6U, 2U);
          if (t6 != 0) {
            if (slowmo != 0U) {
              t6 = static_cast<int16_t>(t6 - 1);
            } else {
              t6 = static_cast<int16_t>(t6 - 4);
              if (t6 < 0) t6 = 0;
            }
            std::memcpy(o + 6U, &t6, 2U);
          }
          o[0U] = 0x20U;
        }
        [[fallthrough]];
        case 0x20: {
          const uint8_t* cfg_cur = cl_ptr32_decode<const uint8_t>(
              CL_GLOBAL_VAR(uint32_t, g_Unk00602518, 0x00602518));
          const int32_t cidx = static_cast<int32_t>(static_cast<int8_t>(o[2U]));
          const float attract_r = rd_f32(cfg_cur, static_cast<size_t>(cidx) * 0x10U + 0x0cU);
          if (dist < attract_r) {
            o[0U] = 0x30U;
          }
          float* vel = reinterpret_cast<float*>(o + 0x30U);
          float* pos = reinterpret_cast<float*>(o + 0x10U);
          CL_Vec4_Scale(vel, vel, slowmo ? hex_f(0x3f7eb5d5U) : hex_f(0x3f7ae148U));
          CL_Vec4_Clamp(pos, pos, hex_f(0xc47fc000U), hex_f(0x447fc000U));
          float plane[4]{};
          CL_Stage_EvalFloor(plane, pos);
          if (plane[3] - 20.0f > pos[1]) {
            vel[1] += hex_f(0x3c23d70aU);
          } else {
            vel[1] -= hex_f(0x3c23d70aU);
          }
          CL_Vec3_NormalizeVec4(plane, plane);
          plane[3] = 0.0f;
          vel[0] += plane[0] * hex_f(0x3d75c290U);
          vel[2] += plane[2] * hex_f(0x3d75c290U);
          if (CL_Fx_RandMod(0x14) < 2) {
            vel[0] += CL_Fx_RandScale(hex_f(0x3e4cccccU)) - hex_f(0x3dccccccU);
            vel[2] += CL_Fx_RandScale(hex_f(0x3e4cccccU)) - hex_f(0x3dccccccU);
            vel[1] += CL_Fx_RandScale(hex_f(0x3d23d70aU)) - hex_f(0x3ca3d70aU);
          }
          if (CL_Fx_RandMod(0xc8) < 2) {
            vel[0] += CL_Fx_RandScale(hex_f(0x3eccccccU)) - hex_f(0x3e4cccccU);
            vel[2] += CL_Fx_RandScale(hex_f(0x3eccccccU)) - hex_f(0x3e4cccccU);
          }
          max_spd = hex_f(0x3fb33333U);
          delta[0] = delta[1] = delta[2] = delta[3] = 0.0f;
          break;
        }
        case 0x30: {
          if (dist < 8.0f) {
            o[0U] = 0x40U;
            const int16_t c40 = 0x40;
            std::memcpy(o + 6U, &c40, 2U);
          }
          float* vel = reinterpret_cast<float*>(o + 0x30U);
          CL_Vec4_Scale(vel, vel, (*menu_slot_u8(0x00ad638aU) != 0U) ? hex_f(0x3f7eb5d5U) : hex_f(0x3f7ae148U));
          CL_Vec4_Scale(delta, delta, hex_f(0x3dccccccU) / dist);
          max_spd = hex_f(0x3fb33333U);
          break;
        }
        case 0x40: {
          int16_t t6 = 0;
          std::memcpy(&t6, o + 6U, 2U);
          if (t6 == 0 || dist <= hex_f(0x3f4cccccU)) {
            CL_Sound_PlayActorCatSe(0x0cU, 0, reinterpret_cast<const float*>(o + 0x10U), nullptr);
            CL_Item_Pickup(static_cast<int32_t>(o[3U]), 0);
            const uint8_t* mc = mc_u8();
            if (rd_u16(mc, 0x14U) == rd_u16(mc, 0x16U)) {
              CL_Sound_PlayActorCatSe(0x0cU, 1, reinterpret_cast<const float*>(p0 + 0x750U), p0);
            }
            CL_Unk004f98e0();
            CL_Unk004fa8a0(i);
            collected = true;
          } else {
            if (*menu_slot_u8(0x00ad638aU) != 0U) {
              t6 = static_cast<int16_t>(t6 - 1);
            } else {
              t6 = static_cast<int16_t>(t6 - 4);
              if (t6 < 0) t6 = 0;
            }
            std::memcpy(o + 6U, &t6, 2U);
            float* vel = reinterpret_cast<float*>(o + 0x30U);
            CL_Vec4_Scale(vel, vel, hex_f(0x3f7ae148U));
            CL_Color_LerpRgba(vel, vel, delta, static_cast<float>(t6) * 0.015625f);
            CL_Vec4_Scale(delta, delta, hex_f(0x3dccccccU) / dist);
            max_spd = hex_f(0x40333333U);
          }
          break;
        }
        default:
          break;
      }
      if (collected) continue;

      if (static_cast<int8_t>(o[0U]) > 0x10) {
        if (*menu_slot_u8(0x00ad638aU) != 0U) {
          max_spd *= 0.25f;
        }
        float* vel = reinterpret_cast<float*>(o + 0x30U);
        float* pos = reinterpret_cast<float*>(o + 0x10U);
        CL_Vec4_Clamp(vel, vel, -max_spd, max_spd);
        float step_d[4];
        std::memcpy(step_d, delta, 16U);
        if (*menu_slot_u8(0x00ad638aU) != 0U) {
          CL_Vec4_Scale(step_d, step_d, 0.25f);
        }
        CL_Vec4_Add(vel, vel, step_d);
        std::memcpy(o + 0x20U, pos, 16U);
        float vel_copy[4];
        std::memcpy(vel_copy, vel, 16U);
        CL_Vec4_Add(pos, pos, vel_copy);
      }
      std::memcpy(r + 0x00U, o + 0x10U, 16U);
      std::memcpy(r + 0x10U, zero4, 16U);
      r[0x1fU] = 8U;
      const uint16_t life8 = 8U;
      std::memcpy(r + 0x1cU, &life8, 2U);
      r[0x1eU] = 0x44U;
      const uint16_t idx16 = static_cast<uint16_t>(i);
      std::memcpy(r + 0x0cU, &idx16, 2U);
    }
    CL_Unk004f9a60();
    CL_Hud_TickLockLight();
  } else if (phase == 2U) {
    draw_soul_orbs_pass_004f9e60();
    const uint8_t* cfg = cl_ptr32_decode<const uint8_t>(
        CL_GLOBAL_VAR(uint32_t, g_Unk00602518, 0x00602518));
    int16_t max_slots = 0;
    std::memcpy(&max_slots, cfg, 2U);
    for (int32_t i = 0; i < static_cast<int32_t>(max_slots); ++i) {
      const uint8_t* o = pool + static_cast<size_t>(i) * 0x40U;
      if (static_cast<int8_t>(o[0U]) >= 0 &&
          (CL_GLOBAL_VAR(uint32_t, g_PadButtonsPrev, 0x00ad6418) & 0x80000U) != 0U) {
        int16_t life = 0;
        std::memcpy(&life, o + 0x0aU, 2U);
        soul_orb_debug_label_004fa8d0(
            static_cast<int32_t>(life) / 60 + 1,
            reinterpret_cast<const float*>(o + 0x10U), 0, 0,
            (o[0U] == 0x30U) ? 4 : 0);
      }
    }
  }
}

} // namespace

// ---------------------------------------------------------------------------
// 0x004eb970 FUN_004eb970 (CL_Fx_HermiteEval)
// Pure cubic Hermite spline evaluator: (out4, p0, d0, p1, d1, t).
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Fx_HermiteEval(
    float* out4, const float* p0, const float* d0,
    const float* p1, const float* d1, float t) {
  const float s  = 1.0f - t;
  const float s2 = s * s;
  const float t2 = t * t;
  const float h00 = (t + t + 1.0f) * s2;
  const float h01 = (3.0f - (t + t)) * t2;
  const float h10 = t * s2;
  const float h11 = (t - 1.0f) * t2;
  float tmp0[4], tmp1[4], tmp2[4], tmp3[4];
  CL_Vec4_Scale(tmp0, p0, h00);
  CL_Vec4_Scale(tmp1, d0, h10);
  CL_Vec4_Scale(tmp2, p1, h01);
  CL_Vec4_Scale(tmp3, d1, h11);
  CL_Vec4_Add(out4, tmp0, tmp1);
  CL_Vec4_Add(out4, out4, tmp2);
  CL_Vec4_Add(out4, out4, tmp3);
  out4[3] = 1.0f;
}

// 0x004ebfd0 FUN_004ebfd0 (CL_Fx_ParticleListInit)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Fx_ParticleListInit(void* plist, int32_t max_count) {
  uint8_t* p = static_cast<uint8_t*>(plist);
  const int16_t mc = static_cast<int16_t>(max_count);
  const int16_t zero = 0;
  std::memcpy(p + 0, &mc, 2U);
  std::memcpy(p + 2, &zero, 2U);
  for (int32_t i = 0; i < max_count; ++i) {
    uint8_t* e = p + (i + 1) * 0x20;
    std::memcpy(e + 0x1c, &zero, 2U);
    std::memcpy(e + 0x1e, &zero, 2U);
  }
}

// 0x004ec000 FUN_004ec000 (CL_Fx_ParticleListEmit)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Fx_ParticleListEmit(
    void* plist, const float* pos4, const float* vel4, int16_t life) {
  uint8_t* p = static_cast<uint8_t*>(plist);
  int16_t max_c = 0, cur = 0;
  std::memcpy(&max_c, p + 0, 2U);
  std::memcpy(&cur, p + 2, 2U);
  if (max_c <= 0) return;
  int16_t nxt = static_cast<int16_t>(cur + 1);
  if (max_c <= nxt) nxt = 0;
  std::memcpy(p + 2, &nxt, 2U);
  uint8_t* e = p + (cur + 1) * 0x20;
  std::memcpy(e + 0x00, pos4, 16U);
  std::memcpy(e + 0x10, vel4, 12U);
  std::memcpy(e + 0x1c, &life, 2U);
  std::memcpy(e + 0x1e, &life, 2U);
}

// 0x004ec130 FUN_004ec130 (CL_Fx_ParticleListStep)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_Fx_ParticleListStep(
    void* plist, const float* acc4, const float* damp4) {
  uint8_t* p = static_cast<uint8_t*>(plist);
  int16_t max_c = 0;
  std::memcpy(&max_c, p + 0, 2U);
  int32_t alive = 0;
  for (int32_t i = 0; i < max_c; ++i) {
    uint8_t* e = p + (i + 1) * 0x20;
    int16_t life = 0;
    std::memcpy(&life, e + 0x1c, 2U);
    if (life > 0) {
      life = static_cast<int16_t>(life - 1);
      std::memcpy(e + 0x1c, &life, 2U);
      ++alive;
      float pos[3], vel[3];
      std::memcpy(pos, e + 0x00, 12U);
      std::memcpy(vel, e + 0x10, 12U);
      CL_Vec3_MulElem(vel, vel, damp4);
      CL_Vec3_Add(vel, vel, acc4);
      CL_Vec3_Add(pos, pos, vel);
      std::memcpy(e + 0x00, pos, 12U);
      std::memcpy(e + 0x10, vel, 12U);
    }
  }
  return alive;
}

// 0x00498140 FUN_00498140 (CL_FxPool_Reset936eac)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_FxPool_Reset936eac(void) {
  CL_GLOBAL_VAR(uint32_t, g_MuzzleLightPtr_00936eac, 0x00936eac) = 0U;
}

// 0x00499380 FUN_00499380 (CL_FxPool_InitRing936eb8)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_FxPool_InitRing936eb8(void) {
  uint32_t* ring = CL_GLOBAL_PTR(uint32_t, g_FxRing_00936eb8, 0x00936eb8);
  const float u0 = 0.06298828f;  // 0x3d810000
  const float v0 = 0.59375f;     // 0x3f180000
  const float f1 = 1.0f;         // 0x3f800000
  const float z0 = 0.2f;         // 0x3e4ccccd
  const float uv_pairs[2][4] = {
    { 0.09326172f, 0.564453125f, 1.0f, 0.0f }, // 0x3dbf0000, 0x3f108000
    { 0.09326172f, 0.623046875f, 1.0f, 0.0f }, // 0x3dbf0000, 0x3f1f8000
  };
  std::memcpy(&ring[0], &u0, 4U);
  std::memcpy(&ring[1], &v0, 4U);
  std::memcpy(&ring[2], &f1, 4U);
  ring[3] = 0U;
  ring[4] = 0x80U;
  ring[5] = 0x80U;
  ring[6] = 0x80U;
  ring[7] = 0x80U;
  ring[8] = 0U;
  ring[9] = 0U;
  std::memcpy(&ring[10], &z0, 4U);
  std::memcpy(&ring[11], &f1, 4U);
  float ang = 0.0f;
  for (int32_t i = 0; i < 17; ++i) {
    const float sn = std::sin(ang);
    const float cs = std::cos(ang);
    const size_t base = static_cast<size_t>(12 + i * 12);
    std::memcpy(&ring[base], uv_pairs[i & 1], 16U);
    ring[base + 4U] = 0x80U;
    ring[base + 5U] = 0x80U;
    ring[base + 6U] = 0x80U;
    ring[base + 7U] = 0x80U;
    std::memcpy(&ring[base + 8U], &sn, 4U);
    std::memcpy(&ring[base + 9U], &cs, 4U);
    ring[base + 10U] = 0U;
    std::memcpy(&ring[base + 11U], &f1, 4U);
    ang += 0.3926991f;
  }
}

// 0x004fb480 FUN_004fb480 (CL_LightRig_InitDefault)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_LightRig_InitDefault(uint8_t* rig) {
  uint32_t* w = reinterpret_cast<uint32_t*>(rig);
  w[0] = 0U; w[1] = 0U; w[2] = 0U; w[3] = 0x3f800000U; w[4] = 0x3f800000U;
  rig[6] |= 1U;
  const float f03 = 0.3f;
  w[0x65] = 0U; w[0x66] = 0x3f800000U; std::memcpy(&w[0x67], &f03, 4U);
  for (uint32_t i = 0x68U; i <= 0x70U; ++i) w[i] = 0U;
  w[0x75] = 0x3f800000U; w[0x76] = 0x3f800000U; w[0x77] = 0x3f800000U; w[0x78] = 0x3f800000U;
  w[0x79] = 0U; w[0x7a] = 0U; w[0x7b] = 0U; w[0x7c] = 0x3f800000U;
  w[0x7d] = 0U; w[0x7e] = 0U; w[0x7f] = 0U; w[0x80] = 0x3f800000U;
  std::memcpy(&w[0x81], &f03, 4U); std::memcpy(&w[0x82], &f03, 4U); std::memcpy(&w[0x83], &f03, 4U); w[0x84] = 0U;
  CL_LightRig_SyncSceneLights(rig);
}

// 0x004a0790 FUN_004a0790 (CL_FxPool_Init937ca8)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_FxPool_Init937ca8(void) {
  uint8_t* rig = CL_GLOBAL_PTR(uint8_t, g_FxRig_00937ca8, 0x00937ca8);
  CL_LightRig_InitDefault(rig);
  uint32_t* w = reinterpret_cast<uint32_t*>(rig);
  w[0x75] = 0U; w[0x76] = 0U; w[0x77] = 0U; w[0x78] = 0U;
  w[0x81] = 0x3f800000U; w[0x82] = 0x3f800000U; w[0x83] = 0x3f800000U; w[0x84] = 0U;
  CL_LightRig_SyncSceneLights(rig);
}

// 0x004aa2b0 FUN_004aa2b0 (CL_FxPool_Reset959d10)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_FxPool_Reset959d10(void) {
  CL_GLOBAL_VAR(uint8_t, g_SpawnedUnitIdx_00959d10, 0x00959d10) = 0U;
}

// helper: lazily populate 512-entry FX sin/cos lookup tables once
static void init_fx_trig_tables(void) {
  if (!g_FxInited) {
    for (int i = 0; i < 512; ++i) {
      const float a = static_cast<float>(i) * (6.28318548f / 512.0f);
      s_sin512_006013a8[i] = std::sin(a);
      s_cos512_006011a8[i] = std::cos(a);
    }
  }
}

// ---------------------------------------------------------------------------
// 0x004ea010 FUN_004ea010 (CL_FxTask_ResetAll)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_FxTask_ResetAll(void) {
  uint8_t* pool = CL_GLOBAL_PTR(uint8_t, g_ActorRenderPool, 0x00a64200);
  uint32_t* free_stack = reinterpret_cast<uint32_t*>(pool + (0x00a670c0U - 0x00a64200U));
  for (uint32_t i = 0U; i < static_cast<uint32_t>(kMaxRawFxTasks); ++i) {
    free_stack[i] = cl_ptr32_encode(pool + 8U + i * 0xf0U);
  }
  *reinterpret_cast<int32_t*>(pool + (0x00a66f38U - 0x00a64200U)) = kMaxRawFxTasks;
  std::memset(pool + (0x00a66f08U - 0x00a64200U), 0, 0x30U);
  std::memset(pool, 0, 8U);
  CL_FxPool_InitRing936eb8();
  CL_FxPool_Reset959d10();
  CL_FxPool_Init937ca8();
  CL_FxPool_Reset936eac();
  init_fx_trig_tables();
  g_FxDrawCount = 0U;
  g_FxInited = true;
}

// ---------------------------------------------------------------------------
// 0x004ea080 FUN_004ea080 (CL_FxTask_ClearGroup)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_FxTask_ClearGroup(int32_t group) {
  if (group == 2) {
    CL_FxTask_ClearGroup(0);
    group = 1;
  }
  uint8_t* pool = CL_GLOBAL_PTR(uint8_t, g_ActorRenderPool, 0x00a64200);
  uint32_t* heads = reinterpret_cast<uint32_t*>(pool + (0x00a66f08U - 0x00a64200U));
  for (int32_t sub = 0; sub < 3; ++sub) {
    uint32_t cur_h = heads[group * 3 + sub];
    while (cur_h != 0U) {
      CLFxRawTask* cur = cl_ptr32_decode<CLFxRawTask>(cur_h);
      const uint32_t nxt_h = cur->next.h;
      CL_FxTask_FreeRaw(cur);
      cur_h = nxt_h;
    }
  }
}

// ---------------------------------------------------------------------------
// 0x004ea0d0 FUN_004ea0d0 (CL_FxTask_TickAll)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_FxTask_TickAll(void) {
  CL_Gs_InvalidateRegCache();
  const uint32_t p_idx = static_cast<uint32_t>(
      reinterpret_cast<const uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_Player0Buf, 0x00ad9f28))[0x20U]);
  const int32_t group = (*menu_slot_u8(0x00ad2e8cU + p_idx * 0x12a4U) == 2U) ? 1 : 0;
  uint8_t* pool = CL_GLOBAL_PTR(uint8_t, g_ActorRenderPool, 0x00a64200);
  uint32_t* heads = reinterpret_cast<uint32_t*>(pool + (0x00a66f08U - 0x00a64200U));
  for (int32_t sub = 0; sub < 3; ++sub) {
    uint32_t cur_h = heads[group * 3 + sub];
    while (cur_h != 0U) {
      CLFxRawTask* t = cl_ptr32_decode<CLFxRawTask>(cur_h);
      t->inited = 1U;
      if (t->tick_fn.h != 0U) {
        t->tick_fn(t);
      }
      cur_h = t->next.h;
    }
  }
}

// ---------------------------------------------------------------------------
// 0x004a2ec0 FUN_004a2ec0 (CL_Fx_CreateSlashTrail)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" uint32_t CL_CDECL CL_Fx_CreateSlashTrail(
    void* actor_obj, uint32_t dur, uint32_t fx_type) {
  CLFxRawTask* t = static_cast<CLFxRawTask*>(CL_FxTask_AllocRaw(-1, 1, 0x20U));
  if (!t) return 0U; // 0x4a2ed1: test %esi,%esi; je 0x4a2f06
  t->tick_fn = tick_slash_trail_004a2fd0;
  t->cleanup_fn = fx_cleanup_free_work2_004938a0;
  uint8_t* w = static_cast<uint8_t*>(CL_VfsPool_Alloc(0x2330U, 2));
  t->work = w;
  if (!w) { /* 0x4a2ef3: test %edx,%edx; jne 0x4a2f0a */
    CL_FxTask_FreeRaw(t);
    return 0U;
  }
  std::memset(w, 0, 0x2330U);
  const uint16_t dur16 = static_cast<uint16_t>(dur);
  std::memcpy(w + 0x16U, &dur16, 2U);
  const uint32_t actor_id = rd_u32(actor_obj, 0U);
  std::memcpy(w + 0x04U, &actor_id, 4U);
  const CLSlashFxDef& def = kSlashFxDefs[fx_type];
  w[8U] = def.bone_idx;
  std::memcpy(w + 0x12U, &def.flags, 2U);
  std::memcpy(w + 0x0aU, &def.trail_len, 2U);
  std::memcpy(w + 0xf0U, def.p0_hex, 16U);
  std::memcpy(w + 0x100U, def.p1_hex, 16U);
  const uint32_t rgba32[4] = { def.r, def.g, def.b, def.a };
  std::memcpy(w + 0x20U, rgba32, 16U);
  return cl_ptr32_encode(t);
}

// ---------------------------------------------------------------------------
// 0x004a4f10 FUN_004a4f10 (CL_Fx_EndSlashTrail)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Fx_EndSlashTrail(uint32_t handle) {
  if (handle == 0U) return;
  CLFxRawTask* t = cl_ptr32_decode<CLFxRawTask>(handle);
  if (t != nullptr) { // 0x4a4f14: test %eax,%eax; je 0x4a4f1c
    t->state = 2U;
  }
}

// ---------------------------------------------------------------------------
// 0x004a1b00 FUN_004a1b00 (CL_Fx_CreateSoulCrest)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Fx_CreateSoulCrest(void* actor_obj) {
  const uint8_t* mc = mc_u8();
  const uint8_t* act = static_cast<const uint8_t*>(actor_obj);
  if (rd_u16(act, 0x1ceU) != 0U) return;
  if (mc[0x06] == 0xffU && mc[0x07] == 0xffU) return;
  CLFxRawTask* t = static_cast<CLFxRawTask*>(CL_FxTask_AllocRaw(-1, 0, 0x21U));
  if (!t) return; // 0x4a1b38: test %esi,%esi; je 0x4a1b99
  t->tick_fn = tick_soul_crest_004a1ba0;
  t->cleanup_fn = fx_cleanup_free_work2_004938a0;
  uint8_t* w = static_cast<uint8_t*>(CL_VfsPool_Alloc(0x1040U, 2));
  t->work = w;
  if (!w) { // 0x4a1b5e: test %eax,%eax; jne 0x4a1b6e
    CL_FxTask_FreeRaw(t);
    return;
  }
  const uint32_t act_h = cl_ptr32_encode(actor_obj);
  const uint32_t actor_id = rd_u32(actor_obj, 0U);
  const uint16_t mode_a = static_cast<uint16_t>(
      *menu_slot_u8(0x00ad2e91U + static_cast<uint32_t>(act[0x20]) * 0x12a4U) & 1U);
  std::memcpy(w + 0x00U, &act_h, 4U);
  std::memcpy(w + 0x04U, &actor_id, 4U);
  std::memcpy(w + 0x12U, &mode_a, 2U);
}

// ---------------------------------------------------------------------------
// 0x0049a520 FUN_0049a520 (CL_Fx_SpawnHitSpark)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" void* CL_CDECL CL_Fx_SpawnHitSpark(
    const float* pos4, const float* dir4, void* actor_obj) {
  CLFxRawTask* t = static_cast<CLFxRawTask*>(CL_FxTask_AllocRaw(-1, 1, 0U));
  if (!t) return nullptr; /* 0x49a531: test %esi,%esi; je 0x49a564 */
  t->tick_fn = tick_hit_spark_0049a5c0;
  t->cleanup_fn = fx_cleanup_free_work2_004938a0;
  void* w = CL_VfsPool_Alloc(0x174U, 2);
  t->work = w;
  if (!w) { /* 0x49a557: test %eax,%eax; jne 0x49a568 */
    CL_FxTask_FreeRaw(t);
    return nullptr;
  }
  uint8_t* tb = reinterpret_cast<uint8_t*>(t);
  std::memcpy(tb + 0x30U, pos4, 16U);
  std::memcpy(tb + 0x20U, dir4, 16U);
  const uint32_t act_h = cl_ptr32_encode(actor_obj);
  const uint32_t team = static_cast<uint32_t>(static_cast<const uint8_t*>(actor_obj)[0x1d0U]);
  std::memcpy(tb + 0xd4U, &act_h, 4U);
  std::memcpy(tb + 0xd0U, &team, 4U);
  return t;
}

// 0x004867e0 FUN_004867e0 (CL_Actor_ClearHitFlashFlags)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL actor_clear_hit_flash_004867e0(uint8_t* act) {
  uint16_t v904 = static_cast<uint16_t>(rd_u16(act, 0x904U) & 0xe3ffU);
  uint16_t v12d4 = static_cast<uint16_t>(rd_u16(act, 0x12d4U) & 0xe3ffU);
  std::memcpy(act + 0x904U, &v904, 2U);
  std::memcpy(act + 0x12d4U, &v12d4, 2U);
  act[0x90f] = 0U;
  const uint32_t nb = act[0x71c];
  for (uint32_t i = 0U; i < nb; ++i) {
    uint8_t* bn = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x2e4U + i * 4U));
    if (bn) {
      uint16_t bf = static_cast<uint16_t>(rd_u16(bn, 0x1d4U) & 0xe3ffU);
      std::memcpy(bn + 0x1d4U, &bf, 2U);
    }
  }
}

// 0x00486730 FUN_00486730 (CL_Actor_SetHitFlashFlag400)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Actor_SetHitFlashFlag400(void* act_p) {
  uint8_t* act = static_cast<uint8_t*>(act_p);
  uint16_t v904 = static_cast<uint16_t>(rd_u16(act, 0x904U) | 0x400U);
  uint16_t v12d4 = static_cast<uint16_t>(rd_u16(act, 0x12d4U) | 0x400U);
  std::memcpy(act + 0x904U, &v904, 2U);
  std::memcpy(act + 0x12d4U, &v12d4, 2U);
  act[0x90f] = 2U;
  const uint32_t nb = act[0x71c];
  for (uint32_t i = 0U; i < nb; ++i) {
    uint8_t* bn = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x2e4U + i * 4U));
    if (bn) {
      uint16_t bf = static_cast<uint16_t>(rd_u16(bn, 0x1d4U) | 0x400U);
      std::memcpy(bn + 0x1d4U, &bf, 2U);
    }
  }
}

// 0x00486780 FUN_00486780 (CL_Actor_SetHitFlashFlag800)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Actor_SetHitFlashFlag800(void* act_p) {
  uint8_t* act = static_cast<uint8_t*>(act_p);
  act[0x1e47] |= 2U;
  uint16_t v904 = static_cast<uint16_t>(rd_u16(act, 0x904U) | 0x800U);
  uint16_t v12d4 = static_cast<uint16_t>(rd_u16(act, 0x12d4U) | 0x800U);
  std::memcpy(act + 0x904U, &v904, 2U);
  std::memcpy(act + 0x12d4U, &v12d4, 2U);
  act[0x90f] = 3U;
  const uint32_t nb = act[0x71c];
  for (uint32_t i = 0U; i < nb; ++i) {
    uint8_t* bn = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x2e4U + i * 4U));
    if (bn) {
      uint16_t bf = static_cast<uint16_t>(rd_u16(bn, 0x1d4U) | 0x800U);
      std::memcpy(bn + 0x1d4U, &bf, 2U);
    }
  }
}

extern "C" void*     CL_CDECL CL_Handle_Resolve(uint32_t handle); // 0x004eb000
extern "C" void      CL_CDECL CL_Sound_PlayActorCatSe(
    uint32_t cat, int32_t idx, const float* pos, void* actor_obj);
extern "C" void CL_CDECL CL_Sound_PlayActorBoneSe(
    uint32_t se_id, void* actor_obj, int32_t bone_idx, uint32_t flags_arg);
extern "C" void CL_CDECL CL_Gcs_QueueBanner(uint32_t banner_id);
extern "C" void CL_CDECL CL_Camera_AddShake(
    int32_t slot_idx, const float* pos4, float radius, float freq, float amp,
    int16_t dur, float falloff);
extern "C" void* CL_CDECL CL_Fx_SpawnShockwave(const float* pos);

// ---------------------------------------------------------------------------
// Guard Spark FX family (spawner 0x00499c10)
// ---------------------------------------------------------------------------

// 0x00499bf0 FUN_00499bf0 (fx_guard_spark_init_00499bf0)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL fx_guard_spark_init_00499bf0(CLFxRawTask* task) {
  uint8_t* w = static_cast<uint8_t*>(task->work);
  task->state = 1U;
  const uint32_t zero = 0U;
  const int16_t life = 0x16;
  std::memcpy(w + 0x08U, &zero, 4U);
  std::memcpy(w + 0x00U, &life, 2U);
  return 0;
}

extern "C" void CL_CDECL CL_Mat4_MulRotYProxy(float* out, const float* in, float angle); // 0x004eb240
extern "C" void CL_CDECL CL_Mat4_TransformVec4W(int32_t* out, const float* m, const float* v, int32_t flag); // 0x004f6d00
extern "C" uint64_t CL_CDECL CL_Color_ClassifyOverflowBits(const uint32_t* vals); // 0x004fb2e0

// 0x004999b0 FUN_004999b0 (fx_guard_spark_emit_fan_004999b0)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL fx_guard_spark_emit_fan_004999b0(
    const float* mat, const uint8_t* verts48, const uint32_t rgba[4], uint32_t flags, int32_t count) {
  const int32_t n_tris = count - 2;
  int32_t out_n = 0;
  int32_t* tmp_fix = CL_GLOBAL_PTR(int32_t, g_TempFixedVerts_00ac6d58, 0x00ac6d58);
  uint8_t* vbuf3 = CL_GLOBAL_PTR(uint8_t, g_2DVertBuf3, 0x00ab0d58);
  uint8_t first_vert[0x2c]{};
  for (int32_t t = 0; t < n_tris; ++t) {
    int32_t vis = 3;
    for (int32_t c = 0; c < 3; ++c) {
      uint8_t* dst = vbuf3 + static_cast<size_t>(out_n) * 0x2cU;
      if (t == 0 || c != 0) {
        const uint8_t* vsrc = verts48 + static_cast<size_t>(c + t) * 0x30U;
        CL_Mat4_TransformVec4W(tmp_fix, mat, reinterpret_cast<const float*>(vsrc + 0x20U), 0);
        if (CL_Color_ClassifyOverflowBits(reinterpret_cast<const uint32_t*>(tmp_fix)) != 0ULL) {
          --vis;
        }
        float proj[4]{};
        CL_Fx_ProjectFixedToScreen(proj, tmp_fix);
        std::memcpy(dst + 0x00U, proj, 12U);
        const float rhw = 1.0f / proj[3];
        std::memcpy(dst + 0x0cU, &rhw, 4U);
        CL_Color_UnpackIntRgba(reinterpret_cast<float*>(dst + 0x10U), reinterpret_cast<const int32_t*>(rgba));
        CL_Vec3_CopyXYSetZ1(reinterpret_cast<float*>(dst + 0x20U), reinterpret_cast<const float*>(vsrc));
        if (t == 0 && c == 0) std::memcpy(first_vert, dst, 0x2cU);
      } else {
        std::memcpy(dst, first_vert, 0x2cU);
      }
      ++out_n;
    }
    if (vis != 3) out_n -= 3;
  }
  if (out_n > 2) {
    CL_D3D_SetBlendFogPreset(flags);
    CL_D3D_DrawPrim(1U, 3U, vbuf3, out_n);
  }
  return 0U;
}

// 0x00499760 FUN_00499760 (fx_guard_spark_draw_00499760)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL fx_guard_spark_draw_00499760(uint8_t* w, uintptr_t out_pkt) {
  static const uint32_t kColors[4][4] = {
    { 0x78U, 0x58U, 0x10U, 0x80U },
    { 0x80U, 0x54U, 0x18U, 0x80U },
    { 0x88U, 0x50U, 0x20U, 0x80U },
    { 0x90U, 0x48U, 0x28U, 0x80U },
  };
  float* ring_f = reinterpret_cast<float*>(CL_GLOBAL_PTR(uint32_t, g_FxRing_00936eb8, 0x00936eb8));
  int16_t s = 0, col_idx = 0;
  float uv_off = 0.0f, yaw = 0.0f;
  float pos[4] = {};
  std::memcpy(&s, w + 0x00U, 2U);
  std::memcpy(&col_idx, w + 0x02U, 2U);
  std::memcpy(&uv_off, w + 0x08U, 4U);
  std::memcpy(&yaw, w + 0x0cU, 4U);
  std::memcpy(pos, w + 0x10U, 16U);

  float scale_xy = 12.0f;
  float scale_z = 1.0f;
  int32_t alpha_v = 0;
  if (s < 0x14) {
    scale_xy = 17.0f - static_cast<float>(s) * 5.0f * 0.05f;
    scale_z = static_cast<float>(0x16 - s) * 12.0f * 0.05f;
    uv_off += 0.001513672f;
    ring_f[0] = uv_off;
    std::memcpy(w + 0x08U, &uv_off, 4U);
    alpha_v = (static_cast<int32_t>(s) * 0x70) / 0x14;
  } else {
    ring_f[0] = 0.06298828f;
    ring_f[1] = 0.59375f;
    ring_f[2] = 1.0f;
    ring_f[3] = 0.0f;
    uv_off = 0.06298828f;
    std::memcpy(w + 0x08U, &uv_off, 4U);
    alpha_v = (static_cast<int32_t>(s) - 0x13) * 0x40;
  }
  const int32_t n1 = CL_Gs_WriteReg(0x42U, 0, 0x68U, static_cast<uint32_t>(alpha_v), out_pkt);
  const float scale4[4] = { scale_xy, scale_xy, scale_z, 1.0f };
  float mat[16]{};
  CL_Mat4_Identity(mat);
  CL_Mat4_MulElem4(mat, mat, scale4);
  CL_Mat4_MulRotYProxy(mat, mat, yaw);
  CL_Mat4_SetRowsAddPosProxy(mat, mat, pos);
  const uint8_t* cam = cl_ptr32_decode<uint8_t>(CL_GLOBAL_VAR(uint32_t, g_ActiveCameraPtr, 0x00ad6408));
  CL_Mat4_MulRevProxy(mat, reinterpret_cast<const float*>(cam + 0xf0U), mat);
  const int32_t n2 = static_cast<int32_t>(fx_guard_spark_emit_fan_004999b0(
      mat, reinterpret_cast<const uint8_t*>(ring_f), kColors[col_idx], 0x5dU, 0x12));
  return n2 + n1;
}

// 0x00499700 FUN_00499700 (fx_guard_spark_gs_setup_00499700)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL fx_guard_spark_gs_setup_00499700(uintptr_t pkt) {
  const int32_t n1 = CL_Gs_WriteReg(6U, 0, 0x29443a00U, 0x2006b426U, pkt);
  const int32_t n2 = CL_Gs_WriteReg(8U, 0, 0x9017c40aU, 0x27cU, pkt + static_cast<uintptr_t>(n1 * 0x10));
  const int32_t n3 = CL_Gs_WriteReg(0x47U, 0, 0x71001U, 0U, pkt + static_cast<uintptr_t>((n1 + n2) * 0x10));
  return n3 + n1 + n2;
}

// 0x00499630 FUN_00499630 (fx_guard_spark_step_00499630)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL fx_guard_spark_step_00499630(CLFxRawTask* task) {
  uint8_t* w = static_cast<uint8_t*>(task->work);
  const uint32_t phase = CL_GLOBAL_VAR(uint32_t, g_GameUpdatePhase, 0x00acad58);
  if (phase == 0U) {
    if (*menu_slot_u8(0x00ad63ecU) != 0U) return;
    if (*menu_slot_u8(0x00ad638aU) != 0U &&
        ((static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(task->id))) +
          CL_GLOBAL_VAR(uint32_t, g_LoopFrameCounter, 0x00afc6b8)) & 1U) != 0U) {
      return;
    }
    int16_t s = 0;
    std::memcpy(&s, w + 0x00U, 2U);
    s = static_cast<int16_t>(s - 1);
    std::memcpy(w + 0x00U, &s, 2U);
    if (s == 0) {
      task->state = 3U;
      return;
    }
  }
  uintptr_t& cmd_ptr = CL_GLOBAL_VAR(uintptr_t, g_RenderCmdPtr, 0x007b4180);
  const uintptr_t base = cmd_ptr;
  if (phase == 2U) {
    const uintptr_t buf_end =
        reinterpret_cast<uintptr_t>(CL_GLOBAL_PTR(uint8_t, g_RenderCmdPool, 0x007b4188)) + 0xc0000U +
        static_cast<uintptr_t>(CL_GLOBAL_VAR(uint32_t, g_GpuActiveBufIdx, 0x00ad9d30)) * 0xc0000U;
    if (0x4000 < static_cast<int32_t>(static_cast<uint32_t>(buf_end - base) & 0xfffffff0U)) {
      const int32_t n1 = fx_guard_spark_gs_setup_00499700(base + 0x10U);
      const int32_t n2 = fx_guard_spark_draw_00499760(w, base + static_cast<uintptr_t>(n1 + 1) * 0x10U);
      CL_D3D_PrepareAdditive854(static_cast<uint32_t>(base + static_cast<uintptr_t>(n1 + n2 + 1) * 0x10U));
      const int32_t tot = n1 + n2;
      if (tot != 0) {
        CL_NoOpLog();
      }
      cmd_ptr = cmd_ptr + static_cast<uintptr_t>(tot + 2) * 0x10U;
    }
  }
}

// 0x004995e0 FUN_004995e0 (fx_guard_spark_tick_004995e0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL fx_guard_spark_tick_004995e0(CLFxRawTask* task) {
  switch (task->state) {
    case 0U:
      if (fx_guard_spark_init_00499bf0(task) != 0) return;
      fx_guard_spark_step_00499630(task);
      return;
    case 1U:
      fx_guard_spark_step_00499630(task);
      return;
    case 2U:
      task->state = 3U;
      return;
    case 3U:
      CL_FxTask_FreeRaw(task);
      return;
    default:
      return;
  }
}

// 0x004994e0 FUN_004994e0 (CL_Fx_SpawnFlawedGuardSpark004994e0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Fx_SpawnFlawedGuardSpark004994e0(void* actor_obj, uint16_t tier) {
  CLFxRawTask* t = static_cast<CLFxRawTask*>(CL_FxTask_AllocRaw(-1, 1, 3U));
  if (!t) return;
  t->tick_fn = fx_guard_spark_tick_004995e0;
  t->cleanup_fn = fx_cleanup_free_work2_004938a0;
  uint8_t* w = static_cast<uint8_t*>(CL_VfsPool_Alloc(0x20U, 2));
  t->work = w;
  if (!w) {
    CL_FxTask_FreeRaw(t);
    return;
  }
  const uint8_t* act = static_cast<const uint8_t*>(actor_obj);
  std::memcpy(w + 0x02U, &tier, 2U);
  float yaw = 0.0f;
  std::memcpy(&yaw, act + 0x744U, 4U);
  std::memcpy(w + 0x0cU, &yaw, 4U);
  std::memcpy(w + 0x10U, act + 0x750U, 16U);
  float wy = 0.0f;
  std::memcpy(&wy, w + 0x14U, 4U);
  wy -= 12.0f;
  std::memcpy(w + 0x14U, &wy, 4U);
  float ofs[4] = { std::sin(yaw) * 10.0f, 0.0f, std::cos(yaw) * 10.0f, 0.0f };
  CL_Vec4_Sub(reinterpret_cast<float*>(w + 0x10U), reinterpret_cast<const float*>(w + 0x10U), ofs);
  const uint32_t one_f = 0x3f800000U;
  std::memcpy(w + 0x1cU, &one_f, 4U);
  CL_Sound_PlayActorCatSe(0x15U, 0, reinterpret_cast<const float*>(act + 0x750U), actor_obj);
}

// 0x00499c10 FUN_00499c10 (CL_Fx_SpawnGuardSpark)
// @verified: emu_ab
// @vita: yes
extern "C" CLFxRawTask* CL_CDECL fx_spawn_guard_spark_00499c10(
    const float* pos4, const float* dir4, void* actor_obj) {
  CLFxRawTask* t = static_cast<CLFxRawTask*>(CL_FxTask_AllocRaw(-1, 1, 2U));
  if (!t) return nullptr; // 0x499c21: test %esi,%esi; je 0x499c51
  t->tick_fn = fx_guard_spark_tick_004995e0;
  t->cleanup_fn = fx_cleanup_free_work2_004938a0;
  uint8_t* w = static_cast<uint8_t*>(CL_VfsPool_Alloc(0x20U, 2));
  t->work = w;
  if (!w) { // 0x499c44: test %eax,%eax; jne 0x499c55
    CL_FxTask_FreeRaw(t);
    return nullptr;
  }
  const uint16_t type2 = 2U;
  std::memcpy(w + 0x02U, &type2, 2U);
  const float yaw = std::atan2(dir4[0], dir4[2]);
  std::memcpy(w + 0x0cU, &yaw, 4U);
  std::memcpy(w + 0x10U, pos4, 16U);
  const float one = 1.0f;
  std::memcpy(w + 0x1cU, &one, 4U);
  const uint8_t* act = static_cast<const uint8_t*>(actor_obj);
  CL_Sound_PlayActorCatSe(0x15U, 0, reinterpret_cast<const float*>(act + 0x750U), actor_obj);
  return t;
}

// ---------------------------------------------------------------------------
// E014 Hit Feather/Shard Burst FX family (spawner 0x004b7b30)
// ---------------------------------------------------------------------------
struct FxE014Feather {
  float    pos[4];      // +0x00
  float    render_p[4]; // +0x10
  float    vel[4];      // +0x20
  float    acc[4];      // +0x30
  float    amp_x;       // +0x40
  float    amp_y;       // +0x44
  float    amp_z;       // +0x48
  uint32_t pad4c;       // +0x4c
  int16_t  max_life;    // +0x50
  int16_t  age;         // +0x52
  uint16_t phase;       // +0x54
  int16_t  freq;        // +0x56
  int16_t  uv_idx;      // +0x58
  int16_t  bright;      // +0x5a
  float    size;        // +0x5c
};
static_assert(sizeof(FxE014Feather) == 0x60U, "FxE014Feather stride must be 0x60");

struct FxE014HitWork {
  int32_t       count;     // +0x00
  uint32_t      gen;       // +0x04
  uint32_t      pad[2];    // +0x08
  float         pos[4];    // +0x10
  float         dir[4];    // +0x20
  FxE014Feather items[16]; // +0x30
};
static_assert(sizeof(FxE014HitWork) == 0x630U, "FxE014HitWork size must be 0x630");

// 0x004b7c10 FUN_004b7c10 (fx_e014_hit_init_004b7c10)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL fx_e014_hit_init_004b7c10(CLFxRawTask* task) {
  FxE014HitWork* w = static_cast<FxE014HitWork*>(task->work);
  w->count = 0x10 - CL_Fx_RandMod(4);
  uint32_t& gen_ctr = CL_GLOBAL_VAR(uint32_t, g_FxE014HitGen_0095c12c, 0x0095c12c);
  w->gen = gen_ctr++;
  if (w->count < 1) {
    task->state = 1U;
    return;
  }
  const float* cos_tbl = CL_GLOBAL_PTR(float, g_SinCosLut_006011a8, 0x006011a8);
  const float* sin_tbl = cos_tbl + 128; // 0x006013a8
  for (int32_t i = 0; i < w->count; ++i) {
    FxE014Feather& f = w->items[i];
    CL_Vec4_Copy(f.pos, w->pos);
    CL_Vec4_Copy(f.render_p, w->pos);
    const int32_t idx = CL_Fx_RandMod(0x1ff);
    const float v0[4] = {
      sin_tbl[idx] * 10.0f * 8.0f,
      (-CL_Fx_RandScale(8.0f) - 4.0f) * 10.0f,
      cos_tbl[idx] * 10.0f * 8.0f,
      0.0f,
    };
    CL_Vec4_Copy(f.vel, v0);
    const float z4[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
    CL_Vec4_Copy(f.acc, z4);
    f.max_life = static_cast<int16_t>(CL_Fx_RandMod(0x30) + 0x30);
    f.age = 0;
    f.amp_x = 10.0f * 0.15f + CL_Fx_RandScale(0.05f) * 10.0f;
    f.amp_y = 10.0f * 0.1f + CL_Fx_RandScale(0.01f) * 10.0f;
    f.amp_z = 10.0f * 0.15f + CL_Fx_RandScale(0.05f) * 10.0f;
    f.size  = 10.0f * 0.03f + CL_Fx_RandScale(0.03f) * 10.0f;
    f.bright = static_cast<int16_t>(CL_Fx_RandMod(0x40) + 0x40);
    f.uv_idx = static_cast<int16_t>(CL_Fx_RandMod(3));
    f.freq   = static_cast<int16_t>(CL_Fx_RandMod(2) * 2 + 2);
    f.phase  = static_cast<uint16_t>(CL_Fx_RandMod(0x1ff));
  }
  task->state = 1U;
}

extern "C" void     CL_CDECL CL_Vec3_ScaleRaw(float* out, const float* v, float scale);              // 0x00543fb0
extern "C" void     CL_CDECL CL_Vec3_Add(float* out, const float* a, const float* b);                // 0x00543dd0
extern "C" void     CL_CDECL CL_Vec3_TransformCoordMatFirst(float* out, const float* m, const float* v); // 0x005441a0
extern "C" float    CL_CDECL CL_Vec3_Atan2XZ(const float* v);                                        // 0x004fcb90
extern "C" void     CL_CDECL CL_Mat4_Identity(float* out);                                           // 0x00543ce0
extern "C" void     CL_CDECL CL_Mat4_MulRev(float* out, const float* a, const float* b);             // 0x00543bd0
extern "C" float    CL_CDECL CL_Fx_CalcCamDepthFade(const float* pos3);                              // 0x004f80e0
extern "C" void     CL_CDECL CL_Vec4_Fix16ToFloat(float* out4, const int32_t* in_fix16);             // 0x004f6e90
extern "C" void     CL_CDECL CL_ScreenVerts_PushTris(
    const float* mat16, const float* pos_arr, const int32_t* uv_fix16_arr,
    const int32_t* rgba_arr, int32_t vert_count);                                                    // 0x0048a9a0
extern "C" uint32_t CL_CDECL CL_ScreenVerts_Flush(void);                                             // 0x0048ab20
extern "C" void     CL_CDECL CL_D3D_PrepareAdditiveA54(uint32_t arg);                                // 0x004ba6d0

static const int32_t kE014FeatherUv_004b7e30[64] = {
  0x2b00, 0,     0, 0,  0x2d00, 0,     0, 0,  0x2b00, 0x100, 0, 0,  0x2d00, 0x100, 0, 0,
  0x2d00, 0,     0, 0,  0x2b00, 0,     0, 0,  0x2d00, 0x100, 0, 0,  0x2b00, 0x100, 0, 0,
  0x2d00, 0x100, 0, 0,  0x2b00, 0x100, 0, 0,  0x2d00, 0,     0, 0,  0x2b00, 0,     0, 0,
  0x2b00, 0x100, 0, 0,  0x2d00, 0x100, 0, 0,  0x2b00, 0,     0, 0,  0x2d00, 0,     0, 0,
};

// 0x0048a970 FUN_0048a970 (CL_ScreenVerts_Begin)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_ScreenVerts_Begin(uint32_t dst_addr) {
  CL_GLOBAL_VAR(uint32_t, g_ScreenVertsMode_007b4170, 0x007b4170) = 0U;
  CL_GLOBAL_VAR(int32_t, g_D3DScreenVertCnt_007b4174, 0x007b4174) = 0;
  CL_GLOBAL_VAR(uint32_t, g_ScreenVertsDst_0079e0cc, 0x0079e0cc) = dst_addr;
  CL_GLOBAL_VAR(uint32_t, g_ScreenVertsPreset_007b4168, 0x007b4168) = CL_D3D_SetBlendFogPreset(0x15cU);
}

// 0x004b7e30 FUN_004b7e30 (fx_e014_hit_step_004b7e30)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL fx_e014_hit_step_004b7e30(CLFxRawTask* task) {
  uintptr_t& cmd_ptr = CL_GLOBAL_VAR(uintptr_t, g_RenderCmdPtr, 0x007b4180);
  const uintptr_t base = cmd_ptr;
  FxE014HitWork* w = static_cast<FxE014HitWork*>(task->work);
  const uint32_t phase = CL_GLOBAL_VAR(uint32_t, g_GameUpdatePhase, 0x00acad58);
  if (CL_GLOBAL_VAR(uint32_t, g_FxE014HitGen_0095c12c, 0x0095c12c) - w->gen > 5U) {
    task->state = 2U;
    return;
  }
  int32_t qwords = 0;
  float depth_fade = 1.0f;
  if (phase == 2U) {
    const int32_t q1 = CL_Gs_WriteReg(0x42U, 0, 0x44U, 0x80U, base + 0x10U);
    const int32_t q2 = CL_Gs_WriteReg(6U, 0, 0xe9343700U, 0x2006a185U, base + static_cast<uintptr_t>(q1 + 1) * 0x10U);
    const int32_t q3 = CL_Gs_WriteReg(0x47U, 0, 0x7000dU, 0U, base + static_cast<uintptr_t>(q1 + q2 + 1) * 0x10U);
    qwords = q1 + q2 + q3;
    qwords += CL_Gs_WriteReg(8U, 0, 0x00b3eb0aU, 0x3cU, base + static_cast<uintptr_t>(qwords + 1) * 0x10U);
    depth_fade = CL_Fx_CalcCamDepthFade(w->pos);
    CL_ScreenVerts_Begin(static_cast<uint32_t>(base + static_cast<uintptr_t>(qwords + 1) * 0x10U));
  }
  const uint8_t* cam = cl_ptr32_decode<uint8_t>(CL_GLOBAL_VAR(uint32_t, g_ActiveCameraPtr, 0x00ad6408));
  const float* cam_f0 = cam ? reinterpret_cast<const float*>(cam + 0xf0U) : CL_GLOBAL_PTR(float, g_ViewMat, 0x01b4e294);
  const float* cam_1f0 = cam ? reinterpret_cast<const float*>(cam + 0x1f0U) : CL_GLOBAL_PTR(float, g_ViewMat, 0x01b4e294);
  const float* cos_tbl = CL_GLOBAL_PTR(float, g_SinCosLut_006011a8, 0x006011a8);
  const float* sin_tbl = cos_tbl + 128; // 0x006013a8
  int32_t alive = 0;
  for (int32_t i = 0; i < w->count; ++i) {
    FxE014Feather& f = w->items[i];
    if (f.age >= f.max_life) continue;
    if (phase == 0U) {
      float dv[4]{};
      CL_Vec3_ScaleRaw(dv, f.acc, 0.01666666f);
      dv[3] = f.acc[3];
      CL_Vec3_Add(f.vel, f.vel, dv);
      CL_Vec3_ScaleRaw(f.vel, f.vel, 0.88f);
      f.acc[0] = 0.0f;
      f.acc[1] = 98.0f;
      f.acc[2] = 0.0f;
      float dp[4]{};
      CL_Vec3_ScaleRaw(dp, f.vel, 0.01666666f);
      dp[3] = f.vel[3];
      CL_Vec3_Add(f.pos, f.pos, dp);
      const uint32_t idx = (static_cast<uint32_t>(static_cast<uint16_t>(f.freq)) *
                            static_cast<uint32_t>(static_cast<uint16_t>(f.age)) +
                            static_cast<uint32_t>(static_cast<uint16_t>(f.phase))) & 0x1ffU;
      float flutter[4] = {
        sin_tbl[idx] * f.amp_x,
        std::fabs(cos_tbl[idx]) * f.amp_y,
        0.0f,
        1.0f
      };
      CL_Vec3_TransformCoordMatFirst(flutter, cam_1f0, flutter);
      const int32_t half_f = static_cast<int32_t>(f.freq) / 2;
      if (((-half_f + 0x80 < static_cast<int32_t>(idx)) && (static_cast<int32_t>(idx) < half_f + 0x80)) ||
          ((-half_f + 0x180 < static_cast<int32_t>(idx)) && (static_cast<int32_t>(idx) < half_f + 0x180))) {
        const float rnd = CL_Fx_RandScale(0.01f);
        f.amp_x = 10.0f * 0.01f + f.amp_x + rnd * 10.0f;
      }
      CL_Vec3_Add(f.render_p, f.pos, flutter);
      f.render_p[3] = f.pos[3];
      f.age = static_cast<int16_t>(f.age + 1);
    }
    if (phase == 2U) {
      int32_t p0_fix[4]{};
      int32_t p1_fix[4]{};
      CL_Mat4_TransformVec4W(p0_fix, cam_f0, f.pos, 0);
      CL_Mat4_TransformVec4W(p1_fix, cam_f0, f.render_p, 0);
      float p0_scr[4]{};
      float p1_scr[4]{};
      CL_Vec4_Fix16ToFloat(p0_scr, p0_fix);
      CL_Vec4_Fix16ToFloat(p1_scr, p1_fix);
      const float dir_v[4] = {
        p1_scr[0] - p0_scr[0],
        0.0f,
        -(p1_scr[1] - p0_scr[1]),
        1.0f
      };
      const float rot_a = CL_Vec3_Atan2XZ(dir_v);
      const float sn = std::sin(rot_a);
      const float cs = std::cos(rot_a);
      float m[16]{};
      CL_Mat4_Identity(m);
      m[0] = cs;
      m[1] = sn;
      m[4] = -sn;
      m[5] = cs;
      CL_Mat4_MulRev(m, cam_1f0, m);
      CL_Vec3_Add(&m[12], &m[12], f.render_p);
      CL_Mat4_MulRev(m, cam_f0, m);
      const float w2 = f.size + f.size;
      const float v_src[4][4] = {
        { -w2, -f.size, 0.0f, 1.0f },
        {  w2, -f.size, 0.0f, 1.0f },
        { -w2,  f.size, 0.0f, 1.0f },
        {  w2,  f.size, 0.0f, 1.0f },
      };
      float v_dst[16]{};
      CL_Vec4_Copy(&v_dst[0], v_src[0]);
      CL_Vec4_Copy(&v_dst[4], v_src[1]);
      CL_Vec4_Copy(&v_dst[8], v_src[2]);
      CL_Vec4_Copy(&v_dst[12], v_src[3]);
      int32_t col0[4] = { static_cast<int32_t>(f.bright), static_cast<int32_t>(f.bright),
                          static_cast<int32_t>(f.bright), static_cast<int32_t>(depth_fade * static_cast<float>(0x80)) };
      int32_t cols[16]{};
      CL_Vec4_Copy(&cols[0], col0);
      CL_Vec4_Copy(&cols[4], &cols[0]);
      CL_Vec4_Copy(&cols[8], &cols[0]);
      CL_Vec4_Copy(&cols[12], &cols[0]);
      const int16_t q = static_cast<int16_t>(f.max_life >> 2);
      if (f.age > q) {
        const int32_t ml = static_cast<int32_t>(f.max_life);
        const int32_t qi = ml >> 2;
        const int32_t a = (((qi - static_cast<int32_t>(f.age)) << 7) / (ml - qi)) + 0x80;
        const int32_t fa = static_cast<int32_t>(static_cast<float>(a) * depth_fade);
        cols[3] = fa;
        cols[7] = fa;
        cols[11] = fa;
        cols[15] = fa;
      }
      const int32_t uv_idx = static_cast<int32_t>(f.uv_idx) * 16;
      CL_ScreenVerts_PushTris(m, v_dst, kE014FeatherUv_004b7e30 + uv_idx, cols, 4);
    }
    ++alive;
  }
  if (alive != 0) {
    if (phase != 2U) {
      return;
    }
    qwords += static_cast<int32_t>(CL_ScreenVerts_Flush());
  } else {
    task->state = 2U;
  }
  if (phase == 2U) {
    CL_D3D_PrepareAdditiveA54(static_cast<uint32_t>(base + static_cast<uintptr_t>(qwords + 1) * 0x10U));
    CL_NoOpLog();
    cmd_ptr = cmd_ptr + static_cast<uintptr_t>(qwords + 2) * 0x10U;
  }
}

// 0x004b7bc0 LAB_004b7bc0 (fx_e014_hit_tick_004b7bc0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL fx_e014_hit_tick_004b7bc0(CLFxRawTask* task) {
  switch (task->state) {
    case 0U:
      if (CL_GLOBAL_VAR(uint32_t, g_GameUpdatePhase, 0x00acad58) == 2U) {
        fx_e014_hit_init_004b7c10(task);
      }
      return;
    case 1U:
      fx_e014_hit_step_004b7e30(task);
      return;
    case 2U:
      task->state = 3U;
      return;
    case 3U:
      CL_FxTask_FreeRaw(task);
      return;
    default:
      return;
  }
}

// 0x004b7b30 FUN_004b7b30 (CL_Fx_SpawnE014Hit)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL fx_spawn_e014_hit_004b7b30(
    const float* pos4, const float* dir4, void* actor_obj) {
  CLFxRawTask* t = static_cast<CLFxRawTask*>(CL_FxTask_AllocRaw(-1, 1, 5U));
  if (!t) return 0; // 0x4b7b42: test %esi,%esi; jne 0x4b7b49
  FxE014HitWork* w = static_cast<FxE014HitWork*>(
      CL_VfsPool_Alloc(sizeof(FxE014HitWork), 2));
  t->work = w;
  if (!w) { // 0x4b7b5a: test %edi,%edi; jne 0x4b7b72
    CL_FxTask_FreeRaw(t);
    return 0;
  }
  t->tick_fn = fx_e014_hit_tick_004b7bc0;
  t->cleanup_fn = fx_cleanup_free_work2_004938a0;
  t->actor_id = rd_u32(actor_obj, 0U);
  CL_Vec4_Copy(w->pos, pos4);
  CL_Vec4_Copy(w->dir, dir4);
  return 1;
}

// ---------------------------------------------------------------------------
// Crit Flash FX family (spawner 0x00495db0)
// ---------------------------------------------------------------------------

// 0x00496510 FUN_00496510 (fx_crit_flash_cleanup_00496510)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL fx_crit_flash_cleanup_00496510(CLFxRawTask* task) {
  uint8_t* w = static_cast<uint8_t*>(task->work);
  uint8_t* spr = cl_ptr32_decode<uint8_t>(rd_u32(w, 0x2b0U));
  CL_HudSpritePoolA_Free(spr);
  if (task->work) {
    CL_VfsPool_Free(task->work, 2);
  }
}

// 0x00496350 FUN_00496350 (fx_crit_flash_init_00496350)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL fx_crit_flash_init_00496350(CLFxRawTask* task) {
  uint8_t* w = static_cast<uint8_t*>(task->work);
  const int16_t neg1 = -1;
  std::memcpy(w + 0x2aeU, &neg1, 2U);
  float basis[16];
  CL_Mat4_Identity(basis);
  float dir[4] = {};
  std::memcpy(dir, w + 0x50U, 16U);
  CL_Vec3_NormalizeVec4(&basis[8], dir);
  basis[11] = 0.0f;
  if (std::fabs(basis[8]) + std::fabs(basis[10]) <= 0.1f) {
    basis[0] = 1.0f; basis[1] = 0.0f; basis[2] = 0.0f; basis[3] = 0.0f;
    CL_Vec3_CrossVec4(&basis[4], &basis[8], &basis[0]);
    CL_Vec3_CrossVec4(&basis[0], &basis[8], &basis[4]);
  } else {
    basis[4] = 0.0f; basis[5] = 1.0f; basis[6] = 0.0f; basis[7] = 0.0f;
    CL_Vec3_CrossVec4(&basis[0], &basis[8], &basis[4]);
    CL_Vec3_CrossVec4(&basis[4], &basis[8], &basis[0]);
  }
  std::memcpy(&basis[12], w + 0x40U, 16U);
  std::memcpy(w + 0x00U, basis, 64U);

  const float base_ang = CL_Fx_RandScale(1.57079637f);
  int16_t cnt = 0;
  float rad = 0.0f;
  std::memcpy(&cnt, w + 0x2acU, 2U);
  std::memcpy(&rad, w + 0x2a8U, 4U);
  for (int32_t i = 0; i < cnt; ++i) {
    float ang = static_cast<float>(i) * 1.57079637f + CL_Fx_RandScale(0.34906587f) + base_ang;
    CL_WrapAnglePi(&ang);
    float p0[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    float p1[4] = { (rad + 2.2f) * std::cos(ang), (rad + 2.2f) * std::sin(ang), -15.0f, 1.0f };
    std::memcpy(w + 0x60U + i * 0x20U, p0, 16U);
    std::memcpy(w + 0x70U + i * 0x20U, p1, 16U);
    const float width = CL_Fx_RandScale(0.399999976f) + 1.08f; // 0x3ecccccc
    std::memcpy(w + 0x260U + i * 4U, &width, 4U);
  }
  const float zero = 0.0f;
  const float avel = CL_Fx_RandScale(0.10471976f) - 0.05235988f;
  std::memcpy(w + 0x2a0U, &zero, 4U);
  std::memcpy(w + 0x2a4U, &avel, 4U);
  task->state = 1U;
  return 0;
}

// 0x004960f0 FUN_004960f0 (fx_crit_flash_draw_004960f0)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL fx_crit_flash_draw_004960f0(uint8_t* w, uintptr_t pkt) {
  const float uv[16] = {
    0.25143433f, 0.26074219f, 1.0f, 0.0f,
    0.25143433f, 0.30175781f, 1.0f, 0.0f,
    0.27981567f, 0.26074219f, 1.0f, 0.0f,
    0.27981567f, 0.30175781f, 1.0f, 0.0f,
  };
  const float col[16] = {
    138.0f, 128.0f, 188.0f, 128.0f,
    138.0f, 128.0f, 188.0f, 128.0f,
    138.0f, 128.0f, 188.0f, 128.0f,
    138.0f, 128.0f, 188.0f, 128.0f,
  };
  int32_t total = 0;
  float mat[16];
  CL_Mat4_Identity(mat);
  CL_Mat4_MulRotZProxy(mat, mat, rd_f32(w, 0x2a0U));
  CL_Mat4_MulRevProxy(mat, reinterpret_cast<const float*>(w), mat);
  const uint8_t* cam = cl_ptr32_decode<const uint8_t>(CL_GLOBAL_VAR(uint32_t, g_ActiveCameraPtr, 0x00ad6408));
  CL_Mat4_MulRevProxy(mat, reinterpret_cast<const float*>(cam + 0xf0U), mat);
  if (CL_GLOBAL_VAR(uintptr_t, g_SoundManager, 0x00630bcc) != 0) {
    CL_Input_Noop();
  }
  CL_2DPrim_ResetBatchZProxy(0x5cU);
  int16_t cnt = 0;
  std::memcpy(&cnt, w + 0x2acU, 2U);
  if (cnt > 0) {
    for (int32_t i = 0; i < cnt; ++i) {
      const float half_w = rd_f32(w, 0x260U + static_cast<size_t>(i) * 4U);
      const int32_t n = static_cast<int32_t>(CL_Fx_DrawRibbonRing(
          mat, reinterpret_cast<const float*>(cam + 0x1f0U), half_w,
          reinterpret_cast<const float*>(w + 0x60U + static_cast<size_t>(i) * 0x20U),
          1U, 0U, 2, uv, col, 0x5cU,
          static_cast<uint32_t>(pkt + static_cast<uintptr_t>(total * 0x10))));
      total += n;
    }
  }
  CL_Unk004e0d00();
  return total;
}

// 0x00496080 FUN_00496080 (fx_crit_flash_gs_setup_00496080)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL fx_crit_flash_gs_setup_00496080(uintptr_t pkt) {
  const int32_t n1 = CL_Gs_WriteReg(0x47U, 0, 0x51001U, 0U, pkt);
  const int32_t n2 = CL_Gs_WriteReg(6U, 0, 0xe9343700U, 0x2006a701U, pkt + static_cast<uintptr_t>(n1 * 0x10));
  const int32_t n3 = CL_Gs_WriteReg(8U, 0, 0x2047d00aU, 0x9cU, pkt + static_cast<uintptr_t>((n1 + n2) * 0x10));
  const int32_t n4 = CL_Gs_WriteReg(0x42U, 0, 0x48U, 0x40U, pkt + static_cast<uintptr_t>((n1 + n2 + n3) * 0x10));
  return n4 + n1 + n2 + n3;
}

// 0x00495ff0 FUN_00495ff0 (fx_crit_flash_dispatch_00495ff0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL fx_crit_flash_dispatch_00495ff0(CLFxRawTask* task) {
  uintptr_t& cmd_ptr = CL_GLOBAL_VAR(uintptr_t, g_RenderCmdPtr, 0x007b4180);
  const uintptr_t base = cmd_ptr;
  uint8_t* w = static_cast<uint8_t*>(task->work);
  const uintptr_t buf_end =
      reinterpret_cast<uintptr_t>(CL_GLOBAL_PTR(uint8_t, g_RenderCmdPool, 0x007b4188)) + 0xc0000U +
      static_cast<uintptr_t>(CL_GLOBAL_VAR(uint32_t, g_GpuActiveBufIdx, 0x00ad9d30)) * 0xc0000U;
  if (0x4000 < static_cast<int32_t>(static_cast<uint32_t>(buf_end - base) & 0xfffffff0U)) {
    const int32_t n1 = fx_crit_flash_gs_setup_00496080(base + 0x10U);
    const int32_t n2 = fx_crit_flash_draw_004960f0(w, base + static_cast<uintptr_t>(n1 + 1) * 0x10U);
    CL_D3D_PrepareAdditive814(static_cast<uint32_t>(base + static_cast<uintptr_t>(n1 + n2 + 1) * 0x10U));
    const int32_t tot = n1 + n2;
    if (tot != 0) {
      CL_NoOpLog();
    }
    cmd_ptr = cmd_ptr + static_cast<uintptr_t>(tot + 2) * 0x10U;
  }
}

// 0x00495f50 FUN_00495f50 (fx_crit_flash_step_00495f50)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL fx_crit_flash_step_00495f50(CLFxRawTask* task) {
  uint8_t* w = static_cast<uint8_t*>(task->work);
  const uint32_t phase = CL_GLOBAL_VAR(uint32_t, g_GameUpdatePhase, 0x00acad58);
  if (phase == 0U) {
    float rot = 0.0f, avel = 0.0f;
    int16_t age = 0, cnt = 0;
    std::memcpy(&rot, w + 0x2a0U, 4U);
    std::memcpy(&avel, w + 0x2a4U, 4U);
    std::memcpy(&age, w + 0x2aeU, 2U);
    std::memcpy(&cnt, w + 0x2acU, 2U);
    rot += avel;
    std::memcpy(w + 0x2a0U, &rot, 4U);
    CL_WrapAnglePi(reinterpret_cast<float*>(w + 0x2a0U));
    age = static_cast<int16_t>(age + 1);
    std::memcpy(w + 0x2aeU, &age, 2U);
    if (age > 7) {
      task->state = 3U;
      return;
    }
    if (age > 2 && cnt > 0) {
      for (int32_t i = 0; i < cnt; ++i) {
        float width = 0.0f;
        std::memcpy(&width, w + 0x260U + i * 4U, 4U);
        width *= 0.7f;
        std::memcpy(w + 0x260U + i * 4U, &width, 4U);
      }
    }
  }
  if (phase == 2U) {
    fx_crit_flash_dispatch_00495ff0(task);
  }
}

// 0x00495f00 FUN_00495f00 (fx_crit_flash_tick_00495f00)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL fx_crit_flash_tick_00495f00(CLFxRawTask* task) {
  switch (task->state) {
    case 0U:
      if (fx_crit_flash_init_00496350(task) != 0) return;
      fx_crit_flash_step_00495f50(task);
      return;
    case 1U:
      fx_crit_flash_step_00495f50(task);
      return;
    case 2U:
      task->state = 3U;
      return;
    case 3U:
      CL_FxTask_FreeRaw(task);
      return;
    default:
      return;
  }
}

// 0x00495db0 FUN_00495db0 (CL_Fx_SpawnCritFlash)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL fx_spawn_crit_flash_00495db0(const float* pos4, const float* dir4) {
  CLFxRawTask* t = static_cast<CLFxRawTask*>(CL_FxTask_AllocRaw(-1, 1, 0xf0U));
  if (!t) return; // 0x495dc5: test %edi,%edi; je 0x495efb
  t->tick_fn = fx_crit_flash_tick_00495f00;
  t->cleanup_fn = fx_crit_flash_cleanup_00496510;
  uint8_t* w = static_cast<uint8_t*>(CL_VfsPool_Alloc(0x2b4U, 2));
  t->work = w;
  if (!w) { // 0x495deb: test %esi,%esi; jne 0x495e01
    CL_FxTask_FreeRaw(t);
    return;
  }
  std::memcpy(w + 0x40U, pos4, 16U);
  const float one = 1.0f;
  std::memcpy(w + 0x4cU, &one, 4U);
  std::memcpy(w + 0x50U, dir4, 16U);
  uint8_t* spr = CL_HudSpritePoolA_Alloc();
  const uint32_t spr_h = cl_ptr32_encode(spr);
  std::memcpy(w + 0x2b0U, &spr_h, 4U);
  if (spr) {
    spr[2] = 0U;
    spr[0] = 0U;
    const float r35 = 35.0f;
    std::memcpy(spr + 0x08U, &r35, 4U);
    std::memcpy(spr + 0x20U, w + 0x40U, 16U);
    std::memcpy(spr + 0x10U, w + 0x50U, 16U);
    const float s_col[4] = { 1.0f, 1.0f, 2.0f, 0.0f };
    std::memcpy(spr + 0x30U, s_col, 16U);
  }
  const int16_t cnt = 4;
  const float rad = 12.0f; // 0x41400000
  std::memcpy(w + 0x2acU, &cnt, 2U);
  std::memcpy(w + 0x2a8U, &rad, 4U);
}

// ---------------------------------------------------------------------------
// Blood A FX family
// ---------------------------------------------------------------------------

// 0x0049a460 FUN_0049a460 (fx_blood_a_init_0049a460)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL fx_blood_a_init_0049a460(CLFxRawTask* task) {
  uint8_t* w = static_cast<uint8_t*>(task->work);
  task->state = 1U;
  CL_Fx_ParticleListInit(w + 0x44U, 4);
  float dir[4], pos[4], v[4], p[4];
  std::memcpy(dir, w + 0x10U, 16U);
  std::memcpy(pos, w + 0x20U, 16U);
  CL_Fx_RandVec3Signed(v, 2.0f);
  CL_Vec4_Add(v, v, dir);
  CL_Vec3_NormalizeScaleCopyW(v, v, 0.79999995f); // 0x3f4ccccc
  CL_Vec4_Add(p, pos, v);
  CL_Fx_ParticleListEmit(w + 0x44U, p, v, 0x14);
  return 0;
}

extern "C" void     CL_CDECL CL_2DPrim_BeginTrisPreset(uint32_t preset);                                       // 0x004e08e0
extern "C" void     CL_CDECL CL_2DPrim_FlushTriangles(void);                                                   // 0x004e0910
extern "C" uint32_t CL_CDECL CL_2DPrim_PushTransformedPoly(const float* mat16, const float* pos_arr, const float* uv_arr, const int32_t* rgba_arr, uint32_t flags, int32_t vert_count); // 0x004e0940
extern "C" void     CL_CDECL CL_WrapAnglePi(float* ang);                                                       // 0x004eb580
extern "C" void     CL_CDECL CL_Mat4_MulRotZProxy(float* out, const float* in, float angle);                   // 0x004eb260
extern "C" void     CL_CDECL CL_Input_Noop(void);                                                              // 0x00432d50
static const float kBloodAUvTbl_005d3dc8[10][16] = {
  { 0.78173828125f, 0.501953125f, 1.0f, 0.0f, 0.812792956829071f, 0.501953125f, 1.0f, 0.0f, 0.78173828125f, 0.625f, 1.0f, 0.0f, 0.812792956829071f, 0.625f, 1.0f, 0.0f },
  { 0.812792956829071f, 0.501953125f, 1.0f, 0.0f, 0.8438476324081421f, 0.501953125f, 1.0f, 0.0f, 0.812792956829071f, 0.625f, 1.0f, 0.0f, 0.8438476324081421f, 0.625f, 1.0f, 0.0f },
  { 0.8438476324081421f, 0.501953125f, 1.0f, 0.0f, 0.8749023675918579f, 0.501953125f, 1.0f, 0.0f, 0.8438476324081421f, 0.625f, 1.0f, 0.0f, 0.8749023675918579f, 0.625f, 1.0f, 0.0f },
  { 0.8749023675918579f, 0.501953125f, 1.0f, 0.0f, 0.905957043170929f, 0.501953125f, 1.0f, 0.0f, 0.8749023675918579f, 0.625f, 1.0f, 0.0f, 0.905957043170929f, 0.625f, 1.0f, 0.0f },
  { 0.905957043170929f, 0.501953125f, 1.0f, 0.0f, 0.93701171875f, 0.501953125f, 1.0f, 0.0f, 0.905957043170929f, 0.625f, 1.0f, 0.0f, 0.93701171875f, 0.625f, 1.0f, 0.0f },
  { 0.78173828125f, 0.625f, 1.0f, 0.0f, 0.812792956829071f, 0.625f, 1.0f, 0.0f, 0.78173828125f, 0.748046875f, 1.0f, 0.0f, 0.812792956829071f, 0.748046875f, 1.0f, 0.0f },
  { 0.812792956829071f, 0.625f, 1.0f, 0.0f, 0.8438476324081421f, 0.625f, 1.0f, 0.0f, 0.812792956829071f, 0.748046875f, 1.0f, 0.0f, 0.8438476324081421f, 0.748046875f, 1.0f, 0.0f },
  { 0.8438476324081421f, 0.625f, 1.0f, 0.0f, 0.8749023675918579f, 0.625f, 1.0f, 0.0f, 0.8438476324081421f, 0.748046875f, 1.0f, 0.0f, 0.8749023675918579f, 0.748046875f, 1.0f, 0.0f },
  { 0.8749023675918579f, 0.625f, 1.0f, 0.0f, 0.905957043170929f, 0.625f, 1.0f, 0.0f, 0.8749023675918579f, 0.748046875f, 1.0f, 0.0f, 0.905957043170929f, 0.748046875f, 1.0f, 0.0f },
  { 0.905957043170929f, 0.625f, 1.0f, 0.0f, 0.93701171875f, 0.625f, 1.0f, 0.0f, 0.905957043170929f, 0.748046875f, 1.0f, 0.0f, 0.93701171875f, 0.748046875f, 1.0f, 0.0f },
};

// 0x0049a0a0 FUN_0049a0a0 (fx_blood_a_draw_0049a0a0)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL fx_blood_a_draw_0049a0a0(
    uint8_t* plist, float base_sz, const float* uv_tbl, const int32_t* rgba4,
    const int16_t* frames, uintptr_t out_pkt) {
  (void)out_pkt;
  static const float kCorners[4][4] = {
    { -1.0f, -1.0f, 0.0f, 1.0f }, { 1.0f, -1.0f, 0.0f, 1.0f },
    { -1.0f,  1.0f, 0.0f, 1.0f }, { 1.0f,  1.0f, 0.0f, 1.0f },
  };
  int32_t cols[16] = {
    0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80,
    0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80,
  };
  if (rgba4 != nullptr) { /* 0x49a102: test %eax,%eax; 0x49a189: je 0x49a1fd */
    for (int32_t k = 0; k < 4; ++k) {
      cols[k * 4 + 0] = rgba4[0];
      cols[k * 4 + 1] = rgba4[1];
      cols[k * 4 + 2] = rgba4[2];
      cols[k * 4 + 3] = rgba4[3];
    }
  }
  int16_t max_c = 0;
  std::memcpy(&max_c, plist + 0, 2U);
  CL_2DPrim_BeginTrisPreset(0x5cU);
  int32_t total = 0;
  const uint8_t* cam = cl_ptr32_decode<uint8_t>(CL_GLOBAL_VAR(uint32_t, g_ActiveCameraPtr, 0x00ad6408));
  for (int32_t i = 0; i < max_c; ++i) {
    uint8_t* e = plist + (i + 1) * 0x20;
    if (e[0x1f] == 0U) {
      e[0x1f] = static_cast<uint8_t>(CL_Fx_RandMod(0xfe) + 1);
    }
    int16_t life = 0;
    std::memcpy(&life, e + 0x1c, 2U);
    if (life != 0) {
      const int32_t elapsed = static_cast<int32_t>(static_cast<int8_t>(e[0x1e])) - static_cast<int32_t>(life);
      const float sz = static_cast<float>(elapsed) * 0.049999997f + base_sz;
      float pts[16]{};
      for (int k = 0; k < 4; ++k) {
        CL_Vec3_ScaleKeepW(pts + k * 4, kCorners[k], sz);
        pts[k * 4 + 3] = 1.0f;
      }
      float rot = static_cast<float>(static_cast<int8_t>(e[0x1f])) * 0.024639944f;
      CL_WrapAnglePi(&rot);
      float m_cur[16]{};
      CL_Mat4_Identity(m_cur);
      CL_Mat4_MulRotZProxy(m_cur, m_cur, rot);
      CL_Mat4_MulRevProxy(m_cur, reinterpret_cast<const float*>(cam + 0x1f0U), m_cur);
      CL_Mat4_SetRowsAddPosProxy(m_cur, m_cur, reinterpret_cast<const float*>(e));
      if (CL_GLOBAL_VAR(uintptr_t, g_SoundManager, 0x00630bcc) != 0U) {
        CL_Input_Noop();
      }
      CL_Mat4_MulRevProxy(m_cur, reinterpret_cast<const float*>(cam + 0xf0U), m_cur);
      const int32_t fidx = static_cast<int32_t>(frames[elapsed]);
      total += static_cast<int32_t>(CL_2DPrim_PushTransformedPoly(
          m_cur, pts, uv_tbl + static_cast<size_t>(fidx) * 16U, cols, 0x5cU, 4));
    }
  }
  CL_2DPrim_FlushTriangles();
  return total;
}

// 0x00499f40 FUN_00499f40 (fx_blood_a_gs_setup_00499f40)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL fx_blood_a_gs_setup_00499f40(uintptr_t out_pkt) {
  const int32_t n1 = CL_Gs_WriteReg(0x47U, 0, 0x71001U, 0U, out_pkt);
  const int32_t n2 = CL_Gs_WriteReg(6U, 0, 0x29443a00U, 0x2006b826U, out_pkt + static_cast<uintptr_t>(n1) * 0x10U);
  const int32_t n3 = CL_Gs_WriteReg(8U, 0, 0x80eff20aU, 0x2fcU, out_pkt + static_cast<uintptr_t>(n1 + n2) * 0x10U);
  const int32_t tot = n1 + n2 + n3;
  const int32_t n4 = CL_Gs_WriteReg(0x42U, 0, 0x44U, 0x40U, out_pkt + static_cast<uintptr_t>(tot) * 0x10U);
  return n4 + tot;
}

// 0x00499fb0 FUN_00499fb0 (fx_blood_a_draw_wrap_00499fb0)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL fx_blood_a_draw_wrap_00499fb0(uint8_t* work, uintptr_t out_pkt) {
  const int32_t rgba[4] = { 0x70, 0x70, 0x70, 0xf0 };
  const int16_t frames[22] = {
    0, 0, 1, 1, 2, 2, 3, 3, 4, 4, 5,
    5, 6, 6, 7, 7, 8, 8, 9, 9, 9, 9
  };
  return fx_blood_a_draw_0049a0a0(work + 0x44U, 6.0f, &kBloodAUvTbl_005d3dc8[0][0], rgba, frames, out_pkt);
}

// 0x00499e10 FUN_00499e10 (fx_blood_a_step_00499e10)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL fx_blood_a_step_00499e10(CLFxRawTask* task) {
  uint8_t* w = static_cast<uint8_t*>(task->work);
  const uint32_t phase = CL_GLOBAL_VAR(uint32_t, g_GameUpdatePhase, 0x00acad58);
  if (phase == 0U) {
    if (*menu_slot_u8(0x00ad63ecU) != 0U) return;
    const float acc[4] = { 0.0f, 0.01f, 0.0f, 0.0f };        // 0x3c23d70a
    const float damp[4] = { 0.82f, 0.88f, 0.82f, 0.0f };     // 0x3f51eb85, 0x3f6147ae
    if (CL_Fx_ParticleListStep(w + 0x44U, acc, damp) == 0) {
      task->state = 3U;
      return;
    }
  }
  uintptr_t& cmd_ptr = CL_GLOBAL_VAR(uintptr_t, g_RenderCmdPtr, 0x007b4180);
  const uintptr_t base = cmd_ptr;
  if (phase == 2U) {
    const uintptr_t buf_end =
        reinterpret_cast<uintptr_t>(CL_GLOBAL_PTR(uint8_t, g_RenderCmdPool, 0x007b4188)) + 0xc0000U +
        static_cast<uintptr_t>(CL_GLOBAL_VAR(uint32_t, g_GpuActiveBufIdx, 0x00ad9d30)) * 0xc0000U;
    if (0x4000 < static_cast<int32_t>(static_cast<uint32_t>(buf_end - base) & 0xfffffff0U)) {
      const int32_t n1 = fx_blood_a_gs_setup_00499f40(base + 0x10U);
      const int32_t n2 = fx_blood_a_draw_wrap_00499fb0(w, base + static_cast<uintptr_t>(n1 + 1) * 0x10U);
      CL_D3D_PrepareAdditive814(static_cast<uint32_t>(base + static_cast<uintptr_t>(n1 + n2 + 1) * 0x10U));
      const int32_t tot = n1 + n2;
      if (tot != 0) {
        CL_NoOpLog();
      }
      cmd_ptr = cmd_ptr + static_cast<uintptr_t>(tot + 2) * 0x10U;
    }
  }
}

// 0x00499dc0 FUN_00499dc0 (fx_blood_a_tick_00499dc0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL fx_blood_a_tick_00499dc0(CLFxRawTask* task) {
  switch (task->state) {
    case 0U:
      if (fx_blood_a_init_0049a460(task) != 0) return;
      fx_blood_a_step_00499e10(task);
      return;
    case 1U:
      fx_blood_a_step_00499e10(task);
      return;
    case 2U:
      task->state = 3U;
      return;
    case 3U:
      CL_FxTask_FreeRaw(task);
      return;
    default:
      return;
  }
}

// 0x00499d30 FUN_00499d30 (CL_Fx_SpawnBloodA)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL fx_spawn_blood_a_00499d30(const float* pos4, const float* dir4) {
  CLFxRawTask* t = static_cast<CLFxRawTask*>(CL_FxTask_AllocRaw(-1, 1, 0xf0U));
  if (!t) return; // 0x499d45: test %edi,%edi; je 0x499db2
  t->tick_fn = fx_blood_a_tick_00499dc0;
  t->cleanup_fn = fx_cleanup_free_work2_004938a0;
  uint8_t* w = static_cast<uint8_t*>(CL_VfsPool_Alloc(0xe4U, 2));
  t->work = w;
  if (!w) { // 0x499d67: test %esi,%esi; jne 0x499d7d
    CL_FxTask_FreeRaw(t);
    return;
  }
  std::memcpy(w + 0x20U, pos4, 16U);
  float d[4] = {};
  CL_Vec3_NormalizeVec4(d, dir4);
  d[3] = 0.0f;
  std::memcpy(w + 0x10U, d, 16U);
}

// ---------------------------------------------------------------------------
// Blood B FX family
// ---------------------------------------------------------------------------

// 0x004a2e90 FUN_004a2e90 (fx_blood_b_init_004a2e90)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL fx_blood_b_init_004a2e90(CLFxRawTask* task) {
  uint8_t* w = static_cast<uint8_t*>(task->work);
  task->state = 1U;
  CL_Fx_ParticleListInit(w + 0x30U, 0x30);
  const int16_t dur = 0x12;
  std::memcpy(w + 0x00U, &dur, 2U);
  std::memcpy(w + 0x02U, &dur, 2U);
  return 0;
}

static const float kBloodBUvTbl_005d5148[6][8] = {
  { 0.71923828125f, 0.126953125f, 1.0f, 0.0f, 0.7347005009651184f, 0.185546875f, 1.0f, 0.0f },
  { 0.7347005009651184f, 0.126953125f, 1.0f, 0.0f, 0.7501627802848816f, 0.185546875f, 1.0f, 0.0f },
  { 0.7501627802848816f, 0.126953125f, 1.0f, 0.0f, 0.765625f, 0.185546875f, 1.0f, 0.0f },
  { 0.765625f, 0.126953125f, 1.0f, 0.0f, 0.7810872197151184f, 0.185546875f, 1.0f, 0.0f },
  { 0.7810872197151184f, 0.126953125f, 1.0f, 0.0f, 0.7965494990348816f, 0.185546875f, 1.0f, 0.0f },
  { 0.7965494990348816f, 0.126953125f, 1.0f, 0.0f, 0.81201171875f, 0.185546875f, 1.0f, 0.0f },
};

// 0x004a2bb0 FUN_004a2bb0 (fx_blood_b_draw_004a2bb0)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL fx_blood_b_draw_004a2bb0(
    uint8_t* plist, float sz, const float* uv_tbl, const int32_t* rgba4, uintptr_t out_pkt) {
  (void)out_pkt;
  static const float kQuadCorners[4][8] = {
    { -1.0f, -1.0f, 0.0f, 1.0f,  1.0f,  1.0f, 0.0f, 1.0f },
    {  1.0f, -1.0f, 0.0f, 1.0f, -1.0f,  1.0f, 0.0f, 1.0f },
    {  1.0f,  1.0f, 0.0f, 1.0f, -1.0f, -1.0f, 0.0f, 1.0f },
    { -1.0f,  1.0f, 0.0f, 1.0f,  1.0f, -1.0f, 0.0f, 1.0f },
  };
  int32_t cols[8] = { 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80 };
  if (rgba4 != nullptr) { /* 0x4a2bf2: test %eax,%eax; 0x4a2cfc: je 0x4a2d36 */
    cols[0] = rgba4[0]; cols[1] = rgba4[1]; cols[2] = rgba4[2]; cols[3] = rgba4[3];
    cols[4] = rgba4[0]; cols[5] = rgba4[1]; cols[6] = rgba4[2]; cols[7] = rgba4[3];
  }
  uint32_t last_ret = 0U;
  int16_t max_c = 0;
  std::memcpy(&max_c, plist + 0, 2U);
  CL_2DPrim_BeginPreset(0x56U);
  const uint8_t* cam = cl_ptr32_decode<uint8_t>(CL_GLOBAL_VAR(uint32_t, g_ActiveCameraPtr, 0x00ad6408));
  for (int32_t i = 0; i < max_c; ++i) {
    uint8_t* e = plist + (i + 1) * 0x20;
    int16_t life = 0, max_life = 0;
    std::memcpy(&life, e + 0x1c, 2U);
    std::memcpy(&max_life, e + 0x1e, 2U);
    if (life != 0) {
      float pts[8]{};
      CL_Vec3_ScaleKeepW(pts, kQuadCorners[(i + 1) & 3], sz);
      CL_Vec3_ScaleKeepW(pts + 4, kQuadCorners[(i + 1) & 3] + 4, sz);
      const int32_t a_ps2 = (life < (max_life >> 1))
          ? ((static_cast<int32_t>(life) << 7) / static_cast<int32_t>(max_life))
          : 0x80;
      cols[3] = a_ps2;
      cols[7] = a_ps2;
      float m_cur[16]{};
      CL_Mat4_SetRowsAddPosProxy(m_cur, reinterpret_cast<const float*>(cam + 0x1f0U), reinterpret_cast<const float*>(e));
      CL_Mat4_MulRevProxy(m_cur, reinterpret_cast<const float*>(cam + 0xf0U), m_cur);
      const int32_t r = CL_Fx_RandMod(5);
      last_ret = CL_Fx_EmitSprite2Verts(m_cur, pts, uv_tbl + static_cast<size_t>(r) * 8U, cols);
    }
  }
  CL_2DPrim_EndPreset();
  return last_ret;
}

// 0x004a2b00 FUN_004a2b00 (fx_blood_b_gs_setup_004a2b00)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL fx_blood_b_gs_setup_004a2b00(uintptr_t out_pkt) {
  const int32_t n1 = CL_Gs_WriteReg(0x47U, 0, 0x71001U, 0U, out_pkt);
  const int32_t n2 = CL_Gs_WriteReg(6U, 0, 0x29443a00U, 0x2006b8a6U, out_pkt + static_cast<uintptr_t>(n1) * 0x10U);
  const int32_t n3 = CL_Gs_WriteReg(8U, 0, 0x20cfee0aU, 0xbcU, out_pkt + static_cast<uintptr_t>(n1 + n2) * 0x10U);
  const int32_t tot = n1 + n2 + n3;
  const int32_t n4 = CL_Gs_WriteReg(0x42U, 0, 0x48U, 0x40U, out_pkt + static_cast<uintptr_t>(tot) * 0x10U);
  return n4 + tot;
}

// 0x004a2b70 FUN_004a2b70 (fx_blood_b_draw_wrap_004a2b70)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL fx_blood_b_draw_wrap_004a2b70(uint8_t* work, uintptr_t out_pkt) {
  const int32_t rgba[4] = { 0x80, 0x80, 0x80, 0x80 };
  return fx_blood_b_draw_004a2bb0(work + 0x30U, 1.19999993f, &kBloodBUvTbl_005d5148[0][0], rgba, out_pkt); // 0x3f999999
}

// 0x004a2930 FUN_004a2930 (fx_blood_b_step_004a2930)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL fx_blood_b_step_004a2930(CLFxRawTask* task) {
  uint8_t* w = static_cast<uint8_t*>(task->work);
  const uint32_t phase = CL_GLOBAL_VAR(uint32_t, g_GameUpdatePhase, 0x00acad58);
  if (phase == 0U) {
    if (*menu_slot_u8(0x00ad63ecU) != 0U) return;
    const float acc[4] = { 0.0f, 0.19999999f, 0.0f, 0.0f };     // 0x3e4ccccc
    const float damp[4] = { 0.8f, 0.88f, 0.8f, 0.0f };          // 0x3f4ccccd, 0x3f6147ae
    int16_t rem = 0;
    std::memcpy(&rem, w + 0x02U, 2U);
    if (rem != 0) {
      rem = static_cast<int16_t>(rem - 1);
      std::memcpy(w + 0x02U, &rem, 2U);
      if ((rem & 1) == 0) {
        float dir[4], org[4], local_20[4], local_50[4], local_10[4];
        std::memcpy(dir, w + 0x10U, 16U);
        std::memcpy(org, w + 0x20U, 16U);
        CL_Fx_RandJitterPos(local_20, org, 3.5999999f); // 0x40666666
        for (int32_t i = 0; i < 0xc; ++i) {
          CL_Fx_RandVec3Signed(local_50, 2.0f);   // 0x40000000
          CL_Vec4_Add(local_50, local_50, dir);
          CL_Vec3_NormalizeScaleCopyW(local_50, local_50, 1.79999995f); // 0x3fe66666
          CL_Vec4_Add(local_10, local_20, local_50);
          const int32_t r = CL_Fx_RandMod(4);
          CL_Fx_ParticleListEmit(w + 0x30U, local_10, local_50, static_cast<int16_t>(r + 6));
        }
      }
    }
    if (CL_Fx_ParticleListStep(w + 0x30U, acc, damp) == 0 && rem == 0) {
      task->state = 3U;
      return;
    }
  }
  uintptr_t& cmd_ptr = CL_GLOBAL_VAR(uintptr_t, g_RenderCmdPtr, 0x007b4180);
  const uintptr_t base = cmd_ptr;
  if (phase == 2U) {
    const uintptr_t buf_end =
        reinterpret_cast<uintptr_t>(CL_GLOBAL_PTR(uint8_t, g_RenderCmdPool, 0x007b4188)) + 0xc0000U +
        static_cast<uintptr_t>(CL_GLOBAL_VAR(uint32_t, g_GpuActiveBufIdx, 0x00ad9d30)) * 0xc0000U;
    if (0x4000 < static_cast<int32_t>(static_cast<uint32_t>(buf_end - base) & 0xfffffff0U)) {
      const int32_t n1 = fx_blood_b_gs_setup_004a2b00(base + 0x10U);
      const int32_t n2 = static_cast<int32_t>(fx_blood_b_draw_wrap_004a2b70(w, base + static_cast<uintptr_t>(n1 + 1) * 0x10U));
      CL_D3D_PrepareAdditive814(static_cast<uint32_t>(base + static_cast<uintptr_t>(n1 + n2 + 1) * 0x10U));
      const int32_t tot = n1 + n2;
      if (tot != 0) {
        CL_NoOpLog();
      }
      cmd_ptr = cmd_ptr + static_cast<uintptr_t>(tot + 2) * 0x10U;
    }
  }
}

// 0x004a28e0 FUN_004a28e0 (fx_blood_b_tick_004a28e0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL fx_blood_b_tick_004a28e0(CLFxRawTask* task) {
  switch (task->state) {
    case 0U:
      if (fx_blood_b_init_004a2e90(task) != 0) return;
      fx_blood_b_step_004a2930(task);
      return;
    case 1U:
      fx_blood_b_step_004a2930(task);
      return;
    case 2U:
      task->state = 3U;
      return;
    case 3U:
      CL_FxTask_FreeRaw(task);
      return;
    default:
      return;
  }
}

// 0x004a2850 FUN_004a2850 (CL_Fx_SpawnBloodB)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL fx_spawn_blood_b_004a2850(const float* pos4, const float* dir4) {
  CLFxRawTask* t = static_cast<CLFxRawTask*>(CL_FxTask_AllocRaw(-1, 1, 0xf0U));
  if (!t) return; // 0x4a2865: test %edi,%edi; je 0x4a28d2
  t->tick_fn = fx_blood_b_tick_004a28e0;
  t->cleanup_fn = fx_cleanup_free_work2_004938a0;
  uint8_t* w = static_cast<uint8_t*>(CL_VfsPool_Alloc(0x650U, 2));
  t->work = w;
  if (!w) { // 0x4a2887: test %esi,%esi; jne 0x4a289d
    CL_FxTask_FreeRaw(t);
    return;
  }
  std::memcpy(w + 0x20U, pos4, 16U);
  float d[4] = {};
  CL_Vec3_NormalizeVec4(d, dir4);
  d[3] = 0.0f;
  std::memcpy(w + 0x10U, d, 16U);
}

// 0x0049b850 FUN_0049b850 (CL_Fx_SpawnBloodSub)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL fx_hit_sub_0049b850(const float* pos4, const float* dir4) {
  const float p[4] = { pos4[0], pos4[1] - 5.0f, pos4[2], pos4[3] };
  const int32_t idx = static_cast<int32_t>(static_cast<int16_t>(
      CL_GLOBAL_VAR(uint16_t, g_Unk00937640, 0x00937640)));
  const uint8_t* tbl = cl_ptr32_decode<uint8_t>(
      *reinterpret_cast<const uint32_t*>(menu_slot_u8(0x00ad62b8U)));
  if (tbl[idx + 0x670] == 2U) fx_spawn_blood_a_00499d30(p, dir4);
  if (tbl[idx + 0x670] == 4U) fx_spawn_blood_b_004a2850(p, dir4);
  return 0U;
}

// ---------------------------------------------------------------------------
// Hit Aura FX family (spawner 0x004b8b20)
// ---------------------------------------------------------------------------
extern "C" void     CL_CDECL CL_SlotArray_InitN(void* base, const void* cfg);
extern "C" uint32_t CL_CDECL CL_Cpc_CollectBoneChain(
    void* actor, int32_t mode, int32_t start_bone, int32_t max_steps, int32_t* out_ids);
extern "C" void     CL_CDECL CL_Unk004b90a0(
    void* slots, const float* cfg, uint32_t arg2, uint32_t arg3);
extern "C" uint32_t CL_CDECL CL_Particle60_StepN(void* pts, const void* cfg);
extern "C" int32_t  CL_CDECL CL_Fx_DrawBoneSmokeTrail(
    uintptr_t pkt_base, void* actor_obj, uint8_t* pool_base,
    const uint8_t* desc_ptr, float alpha_scale);
extern "C" void     CL_CDECL CL_D3D_PrepareAdditiveA54(uint32_t);
extern "C" void     CL_CDECL CL_NoOpLog(void);

struct alignas(4) FxHitAuraDesc {
  float   params[7];  // +0x00..+0x1b
  int32_t slot_count; // +0x1c
  int32_t mode_flag;  // +0x20
  int32_t max_steps;  // +0x24
  int32_t emit_rate;  // +0x28
  int32_t pad2c;      // +0x2c
};
static_assert(sizeof(FxHitAuraDesc) == 0x30U, "FxHitAuraDesc must be 0x30 bytes");

// Exact post-CRT-init Hit Aura descriptors from 0x004b8690..0x004b8a00 (0x005d5ce8..0x005d5e64 & 0x0095c130)
static const FxHitAuraDesc kAuraDescs_005d5ce8[8] = {
  // 0: 0x005d5ce8 (0x4b8690)
  { { 1.0f, 1.3f, 1.0f, 0.0f, 1.0f, 3.0f, 2.0f }, 0x60, 0, 0, 6, 0 },
  // 1: 0x005d5d18 (0x4b8700, default)
  { { 1.0f, 1.3f, 1.0f, 0.0f, 1.0f, 4.0f, 2.0f }, 0x30, 0, 0, 3, 0 },
  // 2: 0x005d5d48 (0x4b8770, mode 1)
  { { 1.0f, 1.3f, 1.0f, 0.0f, 1.0f, 4.0f, 2.0f }, 0x10, 1, 1, 1, 0 },
  // 3: 0x005d5d78 (0x4b87e0)
  { { 1.0f, 1.3f, 1.0f, 0.0f, 2.0f, 6.0f, 3.0f }, 0x40, 0, 0, 4, 0 },
  // 4: 0x005d5da8 (0x4b8850)
  { { 1.0f, 1.3f, 1.0f, 0.0f, 1.0f, 4.0f, 2.0f }, 0x20, 1, 1, 2, 0 },
  // 5: 0x005d5dd8 (0x4b88c0)
  { { 1.0f, 2.0f, 1.0f, 0.0f, 3.0f, 8.0f, 4.0f }, 0x40, 1, 2, 4, 0 },
  // 6: 0x005d5e08 (0x4b8930)
  { { 1.0f, 2.5f, 1.0f, 0.0f, 5.0f, 10.0f, 4.0f }, 0x80, 0, 0, 8, 0 },
  // 7: 0x005d5e38 (0x4b8990)
  { { 1.0f, 2.8f, 1.0f, 0.0f, 5.0f, 7.0f, 2.0f }, 0x60, 0, 0, 6, 0 },
};
static const FxHitAuraDesc kAuraDescDisabled_0095c130 = {
  { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f }, 0, 0, 0, 0, 0
};
// 0x005d5e64: exact128 original descriptor pointer tokens; rebound below for native host/Vita addresses.
static const uint32_t kAuraSlotMap_005d5e64[128] = {
  0x005d5ce8U, 0x005d5ce8U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x005d5dd8U,
  0x0095c130U, 0x00000000U, 0x0095c130U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x0095c130U,
  0x005d5da8U, 0x005d5da8U, 0x0095c130U, 0x0095c130U, 0x005d5dd8U, 0x005d5e08U, 0x00000000U, 0x0095c130U,
  0x005d5dd8U, 0x005d5dd8U, 0x00000000U, 0x0095c130U, 0x005d5e08U, 0x00000000U, 0x0095c130U, 0x00000000U,
  0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
  0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
  0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x005d5da8U, 0x00000000U, 0x00000000U, 0x00000000U,
  0x00000000U, 0x005d5da8U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x005d5da8U,
  0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x005d5da8U, 0x00000000U, 0x005d5d78U, 0x005d5d78U,
  0x005d5d78U, 0x005d5d78U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
  0x005d5d78U, 0x005d5d78U, 0x005d5d78U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
  0x00000000U, 0x005d5da8U, 0x00000000U, 0x00000000U, 0x00000000U, 0x005d5da8U, 0x005d5da8U, 0x005d5da8U,
  0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
  0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x005d5da8U, 0x005d5da8U, 0x005d5da8U, 0x005d5da8U,
  0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
  0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

struct FxHitAuraWork {
  int32_t  frame;     // +0x00
  int32_t  dur;       // +0x04
  int32_t  pad08;     // +0x08
  int32_t  ext_dur;   // +0x0c
  int32_t  mode;      // +0x10
  int32_t  sub_state; // +0x14
  uint32_t gen;       // +0x18
  int32_t  bone_cnt;  // +0x1c
  int32_t  emit_rate; // +0x20
  float    pos[4];    // +0x24
  uint32_t desc_h;    // +0x34 (piVar1[0xd], ptr32 to FxHitAuraDesc)
  uint32_t pts_h;     // +0x38 (piVar1[0xe], ptr32 to slot_count * 0x3c bytes)
};
static_assert(sizeof(FxHitAuraWork) == 0x3cU, "FxHitAuraWork must match 0x3c-byte exe layout");

// 0x004b8c80 FUN_004b8c80 (fx_hit_aura_cleanup_004b8c80)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL fx_hit_aura_cleanup_004b8c80(CLFxRawTask* task) {
  if (!task->work) return; /* 0x4b8c8b: test %eax,%eax; je 0x4b8cb2 */
  FxHitAuraWork* w = static_cast<FxHitAuraWork*>(task->work);
  uint8_t* pts = cl_ptr32_decode<uint8_t>(w->pts_h);
  if (pts) {
    CL_VfsPool_Free(pts, 2);
  }
  CL_VfsPool_Free(w, 2);
}

// 0x004b65f0 FUN_004b65f0 (CL_Fx_InitHitAura_004b65f0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Fx_InitHitAura_004b65f0(void* task_void) {
  CLFxRawTask* task = static_cast<CLFxRawTask*>(task_void);
  FxHitAuraWork* w = static_cast<FxHitAuraWork*>(task->work);
  (void)CL_Handle_Resolve(task->actor_id);
  w->frame = 0;
  task->state = 1U;
}

// 0x004b8d10 FUN_004b8d10 (fx_hit_aura_step_004b8d10)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL fx_hit_aura_step_004b8d10(CLFxRawTask* task) {
  uintptr_t& cmd_ptr = CL_GLOBAL_VAR(uintptr_t, g_RenderCmdPtr, 0x007b4180);
  const uintptr_t pkt = cmd_ptr;
  FxHitAuraWork* w = static_cast<FxHitAuraWork*>(task->work);
  int32_t iVar5 = 0;
  uint8_t* act = static_cast<uint8_t*>(CL_Handle_Resolve(task->actor_id));
  if (6U < CL_GLOBAL_VAR(uint32_t, g_FxHitAuraGen_0095c15c, 0x0095c15c) - w->gen) {
    task->state = 2U;
    return;
  }
  const uint32_t phase = CL_GLOBAL_VAR(uint32_t, g_GameUpdatePhase, 0x00acad58);
  if (!act) { // 0x4b8d62: test %ebx,%ebx; je 0x4b8fe5
    task->state = 2U;
    if (phase == 2U) {
      CL_NoOpLog();
      cmd_ptr = cmd_ptr + static_cast<uintptr_t>(iVar5 + 2) * 0x10U;
    }
    return;
  }
  int32_t local_100[64]{};
  const FxHitAuraDesc* desc = cl_ptr32_decode<const FxHitAuraDesc>(w->desc_h);
  const uint8_t* desc_u8 = reinterpret_cast<const uint8_t*>(desc);
  uint8_t* pts = cl_ptr32_decode<uint8_t>(w->pts_h);
  switch (w->sub_state) {
    case 0:
      w->sub_state = 1;
      // fall through
    case 1:
      w->sub_state = 2;
      break;
    case 2:
      if (phase != 2U) {
        CL_SlotArray_InitN(pts, desc);
        w->sub_state = 3;
        w->frame = 0;
        // fall through to case 3
      } else {
        break;
      }
      // fall through
    case 3:
      if (phase == 0U) {
        if ((desc->mode_flag == 0) && ((act[0x1e47] & 0x40U) != 0U)) {
          if (0 < w->dur) {
            w->dur = w->ext_dur + w->dur;
          }
          const uint16_t f = static_cast<uint16_t>(rd_u16(act, 0x1e46U) & 0xbfffU);
          std::memcpy(act + 0x1e46U, &f, 2U);
        }
        const int32_t n_bones = static_cast<int32_t>(CL_Cpc_CollectBoneChain(
            act, desc->mode_flag, w->bone_cnt, desc->max_steps, local_100));
        if ((0 < n_bones) && (0 < w->emit_rate)) {
          for (int32_t iVar6 = 0; iVar6 < w->emit_rate; ++iVar6) {
            const float r_f = CL_Fx_RandScale(1.0f);
            uint32_t r_u = 0U;
            std::memcpy(&r_u, &r_f, 4U);
            const int32_t iVar4 = CL_Fx_RandMod(n_bones - 1);
            CL_Unk004b90a0(pts, desc->params, static_cast<uint32_t>(local_100[iVar4]), r_u);
          }
        }
        (void)CL_Particle60_StepN(pts, desc);
        const int32_t cur_frame = w->frame;
        w->frame = cur_frame + 1;
        if ((0 < w->dur) && (w->dur <= cur_frame + 1)) {
          w->sub_state = 4;
        }
      }
      if (phase != 2U) {
        return;
      }
      {
        const float fVar7 = CL_Fx_CalcCamDepthFade(reinterpret_cast<const float*>(act + 0x750U));
        iVar5 = CL_Fx_DrawBoneSmokeTrail(pkt + 0x10U, act, pts, desc_u8, fVar7);
      }
      break;
    case 4:
      if (phase == 2U) break;
      w->frame = 0;
      w->sub_state = 5;
      if (desc->mode_flag == 0) {
        const uint16_t f = static_cast<uint16_t>(rd_u16(act, 0x1e46U) & 0x3fffU);
        std::memcpy(act + 0x1e46U, &f, 2U);
      }
      // fall through
    case 5:
      if (phase == 0U) {
        const int32_t n_bones = static_cast<int32_t>(CL_Cpc_CollectBoneChain(
            act, desc->mode_flag, w->bone_cnt, desc->max_steps, local_100));
        if ((0 < n_bones) && (0 < w->emit_rate)) {
          for (int32_t iVar6 = 0; iVar6 < w->emit_rate; ++iVar6) {
            const float r_f = CL_Fx_RandScale(1.0f);
            uint32_t r_u = 0U;
            std::memcpy(&r_u, &r_f, 4U);
            const int32_t iVar4 = CL_Fx_RandMod(n_bones - 1);
            CL_Unk004b90a0(pts, desc->params, static_cast<uint32_t>(local_100[iVar4]), r_u);
          }
        }
        (void)CL_Particle60_StepN(pts, desc);
      }
      if (phase != 2U) {
        return;
      }
      {
        const float fVar7 = CL_Fx_CalcCamDepthFade(reinterpret_cast<const float*>(act + 0x750U));
        const float fade = (1.0f - static_cast<float>(w->frame) * 0.03125f) * fVar7;
        iVar5 = CL_Fx_DrawBoneSmokeTrail(pkt + 0x10U, act, pts, desc_u8, fade);
      }
      w->frame = w->frame + 1;
      if (0x1f < w->frame) {
        task->state = 2U;
      }
      break;
    default:
      break;
  }
  if (phase == 2U) {
    CL_D3D_PrepareAdditiveA54(static_cast<uint32_t>(pkt + static_cast<uintptr_t>(iVar5 + 1) * 0x10U));
    CL_NoOpLog();
    cmd_ptr = cmd_ptr + static_cast<uintptr_t>(iVar5 + 2) * 0x10U;
  }
}

// 0x004b8cc0 LAB_004b8cc0 (fx_hit_aura_tick_004b8cc0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL fx_hit_aura_tick_004b8cc0(CLFxRawTask* task) {
  switch (task->state) {
    case 0U:
      CL_Fx_InitHitAura_004b65f0(task);
      return;
    case 1U:
      fx_hit_aura_step_004b8d10(task);
      return;
    case 2U:
      task->state = 3U;
      return;
    case 3U:
      CL_FxTask_FreeRaw(task);
      return;
    default:
      return;
  }
}

// 0x004f7bf0 FUN_004f7bf0 (CL_Actor_FindNearestBone)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_Actor_FindNearestBone(void* actor_obj, const float* pos4) {
  uint8_t* act = static_cast<uint8_t*>(actor_obj);
  const int32_t nb = static_cast<int32_t>(act[0x71c]);
  if (nb < 3) return -1;
  int32_t best = -1;
  float best_d2 = 1e8f;
  for (int32_t i = 2; i < nb; ++i) {
    uint32_t bvec[2]{};
    if (CL_Actor_GetTargetBoneVec(act, bvec, i) != 0U && bvec[1] != 0U) {
      const uint8_t* bn = cl_ptr32_decode<uint8_t>(bvec[1]);
      if (bn) {
        float diff[4]{};
        CL_Vec4_Sub(diff, pos4, reinterpret_cast<const float*>(bn + 0xe0U));
        const float d = CL_Vec3_Length(diff);
        const float d2 = d * d;
        if (d2 < best_d2) {
          best_d2 = d2;
          best = i;
        }
      }
    }
  }
  return best;
}

// 0x004b8b20 FUN_004b8b20 (CL_Fx_SpawnHitAura)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL fx_spawn_hit_aura_004b8b20(
    uint8_t* act, const float* pos4, int32_t p3, int32_t p4, int32_t p5) {
  const uint16_t slot = rd_u16(act, 0x1ceU);
  const FxHitAuraDesc* desc = nullptr;
  if (slot < 128U) {
    // 0x004b8b31: original selects descriptor by slot from the pointer table.
    const uint32_t desc_va = kAuraSlotMap_005d5e64[slot];
    if (desc_va >= 0x005d5ce8U && desc_va <= 0x005d5e38U) {
      desc = &kAuraDescs_005d5ce8[(desc_va - 0x005d5ce8U) / 0x30U];
    } else if (desc_va == 0x0095c130U) {
      desc = &kAuraDescDisabled_0095c130;
    }
  }
  if (desc != nullptr) { /* 0x4b8b38: test %ebp,%ebp; je 0x4b8b4e */
    if (desc->slot_count == 0) return 0;
  } else {
    desc = (p5 == 1) ? &kAuraDescs_005d5ce8[2] : &kAuraDescs_005d5ce8[1];
  }
  const uint16_t f = rd_u16(act, 0x1e46U);
  if (desc->mode_flag == 0 && (f & 0x8000U) != 0U) {
    const uint16_t nf = static_cast<uint16_t>(f | 0x4000U);
    std::memcpy(act + 0x1e46U, &nf, 2U);
    return 0;
  }
  CLFxRawTask* t = static_cast<CLFxRawTask*>(CL_FxTask_AllocRaw(-1, 1, 6U));
  if (!t) return 0; // 0x4b8b95: test %edi,%edi; jne 0x4b8b9e
  FxHitAuraWork* w = static_cast<FxHitAuraWork*>(
      CL_VfsPool_Alloc(sizeof(FxHitAuraWork), 2));
  t->work = w;
  if (!w) { // 0x4b8bac: test %esi,%esi; jne 0x4b8bc6
    CL_FxTask_FreeRaw(t);
    return 0;
  }
  t->tick_fn = fx_hit_aura_tick_004b8cc0;
  t->cleanup_fn = fx_hit_aura_cleanup_004b8c80;
  t->actor_id = rd_u32(act, 0U);
  w->desc_h = cl_ptr32_encode(desc);
  uint8_t* pts = static_cast<uint8_t*>(
      CL_VfsPool_Alloc(static_cast<uint32_t>(desc->slot_count) * 0x3cU, 2));
  w->pts_h = cl_ptr32_encode(pts);
  if (!pts) { /* 0x4b8bf8: test %eax,%eax; jne 0x4b8c0c */
    CL_FxTask_FreeRaw(t);
    return 0;
  }
  CL_Vec4_Copy(w->pos, pos4);
  w->bone_cnt = CL_Actor_FindNearestBone(act, w->pos);
  w->ext_dur = p4;
  w->frame = 0;
  w->dur = p3;
  w->mode = p5;
  w->sub_state = 0;
  w->emit_rate = desc->emit_rate;
  uint32_t& gen_ctr = CL_GLOBAL_VAR(uint32_t, g_FxHitAuraGen_0095c15c, 0x0095c15c);
  w->gen = gen_ctr++;
  act[0x1e47] |= 0x80U;
  return 1;
}

// ---------------------------------------------------------------------------
// Hit Burst 27 (Electric Shock Arcs) FX family (spawner 0x0049d910)
// ---------------------------------------------------------------------------
struct FxHitBurst27Work {
  uint32_t actor_id;         // +0x00
  uint32_t actor_ptr32;      // +0x04
  int16_t  num_bolts;        // +0x08
  int16_t  init_cnt;         // +0x0a
  uint8_t  ending;           // +0x0c
  uint8_t  fade_cnt;         // +0x0d
  uint8_t  tint_owner;       // +0x0e
  uint8_t  se_cnt;           // +0x0f
  uint8_t  pad10[0x10];      // +0x10..+0x1f
  int32_t  dur;              // +0x20
  float    fade_scale;       // +0x24
  uint8_t  pad28[0x10];      // +0x28..+0x37
  float    hit_pos[4];       // +0x38..+0x47
  uint8_t  bolts_raw[16 * 0x14];  // +0x48..+0x187 (16 ribbon rings, 0x14 bytes each)
  uint8_t  ring_data[16 * 0x80];  // +0x188..+0x987 (16 * 8 vec4 points)
};

// 0x0049dfe0 LAB_0049dfe0 (fx_hit_burst27_cleanup_0049dfe0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL fx_hit_burst27_cleanup_0049dfe0(CLFxRawTask* task) {
  if (!task->work) return; /* 0x49dfec: test %esi,%esi; je 0x49e02f */
  FxHitBurst27Work* w = static_cast<FxHitBurst27Work*>(task->work);
  uint8_t* act = static_cast<uint8_t*>(CL_Handle_Resolve(w->actor_id));
  w->actor_ptr32 = cl_ptr32_encode(act);
  if (act) {
    uint16_t f = rd_u16(act, 0x1e46U);
    if (w->tint_owner != 0U) {
      f = static_cast<uint16_t>(f & 0xffdfU);
    }
    f = static_cast<uint16_t>(f & 0xdfffU);
    std::memcpy(act + 0x1e46U, &f, 2U);
  }
  CL_VfsPool_Free(w, 2);
}

// 0x0049df60 FUN_0049df60 (fx_hit_burst27_init_0049df60)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL fx_hit_burst27_init_0049df60(CLFxRawTask* task) {
  uint8_t* iVar1 = static_cast<uint8_t*>(task->work);
  iVar1[0x0f] = 0x83U;
  iVar1[0x0c] = 0U;
  iVar1[0x0d] = 0U;
  *reinterpret_cast<int16_t*>(iVar1 + 0x0a) = 6;
  *reinterpret_cast<int32_t*>(iVar1 + 0x20) = 0x32;
  uint8_t* iVar5 = iVar1 + 0x188;
  uint8_t* puVar4 = iVar1 + 0x48;
  for (int32_t iVar3 = 0x10; iVar3 != 0; --iVar3) {
    *reinterpret_cast<int16_t*>(puVar4 + 2) = 0;
    *reinterpret_cast<int16_t*>(puVar4 + 0) = 0;
    *reinterpret_cast<int16_t*>(puVar4 + 6) = 0;
    *reinterpret_cast<int16_t*>(puVar4 + 4) = 0;
    puVar4[0x0e] = 8U;
    puVar4[0x0f] = static_cast<uint8_t>(CL_Fx_Log2Pow2RoundUp(8));
    *reinterpret_cast<float*>(puVar4 + 8) = 2.8f;  // 0x40333333
    *reinterpret_cast<uint32_t*>(puVar4 + 0x10) = cl_ptr32_encode(iVar5);
    iVar5 += 0x80;
    puVar4 += 0x14;
  }
  task->state = 1U;
  return 0;
}

extern "C" void    CL_CDECL CL_Fx_BuildLightningArcPoints(void* ring_buf, const float* p0, const float* p1);  // 0x0049cf50
extern "C" float   CL_CDECL CL_Vec3_Dist3D(const float* a, const float* b);                                   // 0x004eb1b0
extern "C" void    CL_CDECL CL_Camera_GetLockOnAimPos(float* out4, void* actor_ptr);                          // 0x004eb850
extern "C" void    CL_CDECL CL_RingVec4_DragDecay(uint8_t* ring, const float* target4, float factor);         // 0x004ec5c0
extern "C" void    CL_CDECL CL_RingVec4_JitterAll(uint8_t* ring, float range);                                // 0x004ec580
extern "C" void    CL_CDECL CL_Fx_RandVec3Signed(float* out4, float range);                                   // 0x004eb3f0
extern "C" int32_t CL_CDECL CL_Math_Imax(int32_t a, int32_t b);                                               // 0x004ebfc0
extern "C" int32_t CL_CDECL CL_Math_Imin(int32_t a, int32_t b);                                               // 0x004ebfb0
extern "C" int32_t CL_CDECL CL_Gs_EmitPacketRegs_0049def0(uintptr_t out_pkt);                                 // 0x0049def0
extern "C" int32_t CL_CDECL CL_Fx_DrawRibbonList0049cd70(void* list_obj, void* out_buf);                      // 0x0049cd70

// 0x0049da80 FUN_0049da80 (fx_hit_burst27_step_0049da80)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL fx_hit_burst27_step_0049da80(CLFxRawTask* task) {
  uint8_t* puVar1 = static_cast<uint8_t*>(task->work);
  uint8_t* act = static_cast<uint8_t*>(CL_Handle_Resolve(*reinterpret_cast<const uint32_t*>(puVar1)));
  *reinterpret_cast<uint32_t*>(puVar1 + 4) = cl_ptr32_encode(act);
  const uint32_t phase = CL_GLOBAL_VAR(uint32_t, g_GameUpdatePhase, 0x00acad58);
  if (phase == 0U) {
    if (*menu_slot_u8(0x00ad63ecU) != 0U) {
      return;
    }
    if (*menu_slot_u8(0x00ad638aU) != 0U &&
        (((static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(task->id)))) +
          CL_GLOBAL_VAR(uint32_t, g_LoopFrameCounter, 0x00afc6b8)) & 1U) != 0U) {
      return;
    }
    if (act == nullptr) { // 0x49dadc: cmp %ebp,%eax; jne 0x49dae9
      puVar1[0x0c] = 1U;
      puVar1[0x0d] = 0U;
    } else if ((act[0x1e47] & 0x10U) != 0U) {
      *reinterpret_cast<int32_t*>(puVar1 + 0x20) = 0x32;
      *reinterpret_cast<uint16_t*>(act + 0x1e46) =
          static_cast<uint16_t>(*reinterpret_cast<uint16_t*>(act + 0x1e46) & 0xefffU);
    }
    int32_t dur = *reinterpret_cast<int32_t*>(puVar1 + 0x20);
    if (dur != 0) {
      dur -= 1;
      *reinterpret_cast<int32_t*>(puVar1 + 0x20) = dur;
      if (dur == 0) {
        puVar1[0x0c] = 1U;
        if (*reinterpret_cast<int16_t*>(puVar1 + 0x0a) == 0) {
          puVar1[0x0d] = 0x10U;
          *reinterpret_cast<float*>(puVar1 + 0x24) = 0.4f;  // 0x3ecccccd
        } else {
          puVar1[0x0d] = 0U;
        }
      }
    }
    if (puVar1[0x0d] != 0U) {
      puVar1[0x0d] = static_cast<uint8_t>(puVar1[0x0d] - 1U);
      *reinterpret_cast<float*>(puVar1 + 0x24) *= 0.4f;
    }
    if (*reinterpret_cast<int16_t*>(puVar1 + 0x0a) != 0) {
      *reinterpret_cast<int16_t*>(puVar1 + 0x0a) =
          static_cast<int16_t>(*reinterpret_cast<int16_t*>(puVar1 + 0x0a) - 1);
    }
    float local_10[4]{};
    const int16_t num_bolts = *reinterpret_cast<const int16_t*>(puVar1 + 8);
    if (puVar1[0x0c] == 0U && num_bolts > 0) {
      int32_t local_1c = 0;
      uint8_t* psVar9 = puVar1 + 0x48;
      for (int32_t local_18 = 0; local_18 < num_bolts; ++local_18, psVar9 += 0x14) {
        if (*reinterpret_cast<int16_t*>(psVar9 + 2) == 0) {
          const int32_t bone_cnt = static_cast<int32_t>(act[0x71c]);
          const int32_t uVar5a = CL_Math_Imax(0, bone_cnt - 4);
          const int32_t iVar4 = CL_Fx_RandMod(uVar5a);
          const int32_t uVar5b = CL_Math_Imax(0, bone_cnt - 4);
          const int32_t iVar6r = CL_Fx_RandMod(uVar5b);
          const int32_t iVar7 = CL_Math_Imin(iVar4 + 3, bone_cnt - 1);
          const int32_t iVar6 = CL_Math_Imin(iVar6r + 3, bone_cnt - 1);
          uint8_t* b0 = cl_ptr32_decode<uint8_t>(*reinterpret_cast<const uint32_t*>(act + 0x2e4 + iVar6 * 4));
          uint8_t* b1 = cl_ptr32_decode<uint8_t>(*reinterpret_cast<const uint32_t*>(act + 0x2e4 + iVar7 * 4));
          if (*reinterpret_cast<const int32_t*>(b0 + 0x6e0) != 0 &&
              *reinterpret_cast<const int32_t*>(b1 + 0x6e0) != 0) {
            if (*reinterpret_cast<int16_t*>(puVar1 + 0x0a) == 0) {
              CL_Fx_BuildLightningArcPoints(
                  psVar9,
                  reinterpret_cast<const float*>(b0 + 0xf0),
                  reinterpret_cast<const float*>(b1 + 0xf0));
              float d = CL_Vec3_Dist3D(
                  reinterpret_cast<const float*>(b0 + 0xf0),
                  reinterpret_cast<const float*>(b1 + 0xf0));
              if (d < 3.0f) {
                d = 3.0f;
              } else if (d > 12.0f) {
                d = 12.0f;
              }
              *reinterpret_cast<float*>(psVar9 + 8) = d * 0.16666666f;
              if (act != nullptr && puVar1[0x0c] != 0U) { // 0x49dcb6: test %eax,%eax; je 0x49dce9
                CL_Camera_GetLockOnAimPos(local_10, act);
                CL_RingVec4_DragDecay(psVar9, local_10, *reinterpret_cast<float*>(puVar1 + 0x24) + 1.0f);
              }
            } else {
              CL_Fx_BuildLightningArcPoints(
                  psVar9,
                  reinterpret_cast<const float*>(b0 + 0xf0),
                  reinterpret_cast<const float*>(puVar1 + 0x38));
              *reinterpret_cast<float*>(psVar9 + 8) = 2.0f;  // 0x40000000
            }
            const int16_t sVar3 = static_cast<int16_t>(CL_Fx_RandMod(2) + 4);
            *reinterpret_cast<int16_t*>(psVar9 + 2) = sVar3;
            *reinterpret_cast<int16_t*>(psVar9 + 0) = sVar3;
          }
          const bool bVar2 = (2 < local_1c);
          local_1c += 1;
          if (bVar2) break;
        }
      }
    }
    if (num_bolts > 0) {
      uint8_t* puVar10 = puVar1 + 0x48;
      for (int32_t iVar4 = 0; iVar4 < num_bolts; ++iVar4, puVar10 += 0x14) {
        if (*reinterpret_cast<int16_t*>(puVar10 + 2) != 0) {
          CL_RingVec4_JitterAll(puVar10, 0.59999996f);  // 0x3f199999
          *reinterpret_cast<float*>(puVar10 + 8) *= 0.82f;
          if (act == nullptr || puVar1[0x0c] == 0U) { // 0x49dd54: test %eax,%eax; je 0x49dd89
            *reinterpret_cast<int16_t*>(puVar10 + 2) =
                static_cast<int16_t>(*reinterpret_cast<int16_t*>(puVar10 + 2) - 1);
          } else {
            CL_Camera_GetLockOnAimPos(local_10, act);
            CL_RingVec4_DragDecay(puVar10, local_10, *reinterpret_cast<float*>(puVar1 + 0x24) + 1.0f);
          }
        }
      }
    }
    if (puVar1[0x0c] != 0U && puVar1[0x0d] == 0U) {
      task->state = 3U;
      return;
    }
    if (act != nullptr && puVar1[0x0e] != 0U) { // 0x49ddba: test %eax,%eax; je 0x49de6f
      float* tint = reinterpret_cast<float*>(act + 0x1cd4);
      tint[0] = 0.3f;  // 0x3e99999a
      tint[1] = 0.4f;  // 0x3ecccccd
      tint[2] = 1.2f;  // 0x3f99999a
      tint[3] = 0.0f;
      if (puVar1[0x0c] != 0U) {
        CL_Vec4_Scale(tint, tint, static_cast<float>(static_cast<int8_t>(puVar1[0x0d])) * 0.0625f);
      }
      CL_Fx_RandVec3Signed(local_10, 1.0f);
      CL_Vec3_NormalizeVec4(local_10, local_10);
      local_10[3] = 0.0f;
      CL_Color_LerpRgba(
          reinterpret_cast<float*>(act + 0x1c94),
          reinterpret_cast<const float*>(act + 0x1c94),
          local_10,
          0.5f);
    }
  }
  uintptr_t& cmd_ptr = CL_GLOBAL_VAR(uintptr_t, g_RenderCmdPtr, 0x007b4180);
  const uintptr_t pkt = cmd_ptr;
  if (phase == 2U) {
    const uintptr_t buf_end =
        reinterpret_cast<uintptr_t>(CL_GLOBAL_PTR(uint8_t, g_RenderCmdPool, 0x007b4188)) + 0xc0000U +
        static_cast<uintptr_t>(CL_GLOBAL_VAR(uint32_t, g_GpuActiveBufIdx, 0x00ad9d30)) * 0xc0000U;
    if (0x4000 < static_cast<int32_t>(static_cast<uint32_t>(buf_end - pkt) & 0xfffffff0U)) {
      const int32_t iVar6 = CL_Gs_EmitPacketRegs_0049def0(pkt + 0x10U);
      const int32_t iVar7 = CL_Fx_DrawRibbonList0049cd70(
          puVar1,
          reinterpret_cast<void*>(pkt + static_cast<uintptr_t>(iVar6 + 1) * 0x10U));
      CL_D3D_PrepareAdditive814(static_cast<uint32_t>(pkt + static_cast<uintptr_t>(iVar6 + iVar7 + 1) * 0x10U));
      const int32_t iVar8 = iVar6 + iVar7;
      if (iVar8 != 0) {
        CL_NoOpLog();
      }
      cmd_ptr = cmd_ptr + static_cast<uintptr_t>(iVar8 + 2) * 0x10U;
    }
  }
}

// 0x0049da30 FUN_0049da30 (fx_hit_burst27_tick_0049da30)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL fx_hit_burst27_tick_0049da30(CLFxRawTask* task) {
  switch (task->state) {
    case 0U:
      if (fx_hit_burst27_init_0049df60(task) != 0) return;
      fx_hit_burst27_step_0049da80(task);
      return;
    case 1U:
      fx_hit_burst27_step_0049da80(task);
      return;
    case 2U:
      task->state = 3U;
      return;
    case 3U:
      CL_FxTask_FreeRaw(task);
      return;
    default:
      return;
  }
}

// 0x0049d910 FUN_0049d910 (CL_Fx_SpawnHitBurst27)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL fx_spawn_hit_burst27_0049d910(const float* pos4, uint8_t* act) {
  const uint16_t f = rd_u16(act, 0x1e46U);
  if ((f & 0x2000U) != 0U) {
    const uint16_t nf = static_cast<uint16_t>(f | 0x1000U);
    std::memcpy(act + 0x1e46U, &nf, 2U);
    return;
  }
  CLFxRawTask* t = static_cast<CLFxRawTask*>(CL_FxTask_AllocRaw(-1, 1, 0x27U));
  if (!t) return; // 0x49d941: test %ebx,%ebx; je 0x49da24
  t->tick_fn = fx_hit_burst27_tick_0049da30;
  t->cleanup_fn = fx_hit_burst27_cleanup_0049dfe0;
  FxHitBurst27Work* w = static_cast<FxHitBurst27Work*>(
      CL_VfsPool_Alloc(sizeof(FxHitBurst27Work), 2));
  t->work = w;
  if (!w) { // 0x49d967: test %esi,%esi; jne 0x49d97e
    CL_FxTask_FreeRaw(t);
    return;
  }
  std::memcpy(w->hit_pos, pos4, 16U);
  w->hit_pos[3] = 1.0f;
  w->actor_id = rd_u32(act, 0U);
  const float* bbox = cl_ptr32_decode<const float>(rd_u32(act, 0x1e28U));
  const float* desc = cl_ptr32_decode<const float>(rd_u32(act, 0x1dc8U));
  // 0x49d9b2..0x49d9d2: fabs(bbox[1] - bbox[2]) * desc_9c * desc_9c * DAT_0059144c * DAT_00592014
  const float rad = desc[0x9cU / 4U];
  const uint32_t pi_bits = 0x40490fdbU;
  const uint32_t k_bits = 0x3a83126fU;
  float pi_f = 0.0f, k_f = 0.0f;
  std::memcpy(&pi_f, &pi_bits, 4U);
  std::memcpy(&k_f, &k_bits, 4U);
  int16_t nb = static_cast<int16_t>(std::fabs(bbox[1] - bbox[2]) * rad * rad * pi_f * k_f);
  if (nb > 0x10) nb = 0x10;
  if (nb < 6) nb = 6;
  w->num_bolts = nb;
  if ((f & 0x20U) == 0U) {
    const uint16_t nf = static_cast<uint16_t>(f | 0x20U);
    std::memcpy(act + 0x1e46U, &nf, 2U);
    w->tint_owner = 1U;
  } else {
    w->tint_owner = 0U;
  }
  act[0x1e47] |= 0x20U;
}

extern "C" uint32_t CL_CDECL CL_ClothDebris_SpawnOrEmit(
    const float* pos4, const float* dir4, int32_t count);  // 0x004ba9c0

// 0x0049b8e0 FUN_0049b8e0 (CL_Fx_SpawnHeavyShake)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL fx_spawn_heavy_shake_0049b8e0(const float* pos4) {
  CL_Camera_AddShake(1, pos4, 30.0f, 0.14f, 0.6f, 0x28, 200.0f);
  float local_10[4];
  local_10[0] = pos4[0];
  local_10[1] = pos4[1] - 20.0f;
  local_10[2] = pos4[2];
  local_10[3] = 1.0f;
  float local_20[4];
  local_20[0] = CL_Fx_RandScale(2.0f) - 1.0f;
  local_20[1] = -2.0f;
  local_20[2] = CL_Fx_RandScale(2.0f) - 1.0f;
  local_20[3] = 1.0f;
  const uint8_t stage_id = mc_u8()[0x10];
  if (0x15U < stage_id && stage_id < 0x18U) {
    CL_ClothDebris_SpawnOrEmit(local_10, local_20, 8);
  }
}

// 0x00488290 FUN_00488290 (CL_Fx_StartBlur)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL fx_start_blur_00488290(int16_t param_1, int16_t param_2, float param_3) {
  CL_GLOBAL_VAR(uint32_t, g_FxBlurActive_0079e0a4, 0x0079e0a4) = 1U;
  uint8_t* bp = CL_GLOBAL_PTR(uint8_t, g_FxBlurParams_0069d270, 0x0069d270);
  bp[0] = (bp[1] != 0U) ? 1U : 0U;
  bp[1] = 2U;
  std::memcpy(bp + 4U, &param_1, 2U);
  std::memcpy(bp + 6U, &param_2, 2U);
  std::memcpy(bp + 8U, &param_3, 4U);
}

// 0x004883c0 FUN_004883c0 (CL_Fx_TriggerBlur)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL fx_trigger_blur_004883c0(void) {
  if (CL_GLOBAL_VAR(uint32_t, g_FxBlurActive_0079e0a4, 0x0079e0a4) == 0U) {
    fx_start_blur_00488290(0x1e, 0x70, 0.4f);
  }
}

// ---------------------------------------------------------------------------
// Case 2 Hit Wave FX family (spawner 0x004a1750)
// ---------------------------------------------------------------------------

// 0x004a15f0 FUN_004a15f0 (fx_hit_case2_init_ring_004a15f0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL fx_hit_case2_init_ring_004a15f0(void) {
  uint32_t* ring = CL_GLOBAL_PTR(uint32_t, g_FxCase2Ring_00937f90, 0x00937f90);
  const float u0 = 0.06298828f;  // 0x3d810000
  const float v0 = 0.53125f;     // 0x3f080000
  const float f1 = 1.0f;         // 0x3f800000
  const float z0 = 0.2f;         // 0x3e4ccccd
  const float uv_pairs[2][4] = {
    { 0.09326172f, 0.501953125f, 1.0f, 0.0f }, // 0x3dbf0000, 0x3f008000
    { 0.09326172f, 0.560546875f, 1.0f, 0.0f }, // 0x3dbf0000, 0x3f0f8000
  };
  std::memcpy(&ring[0], &u0, 4U);
  std::memcpy(&ring[1], &v0, 4U);
  std::memcpy(&ring[2], &f1, 4U);
  ring[3] = 0U;
  ring[4] = 0x80U;
  ring[5] = 0x80U;
  ring[6] = 0x80U;
  ring[7] = 0x80U;
  ring[8] = 0U;
  ring[9] = 0U;
  std::memcpy(&ring[10], &z0, 4U);
  std::memcpy(&ring[11], &f1, 4U);
  float ang = 0.0f;
  for (int32_t i = 0; i < 17; ++i) {
    const float sn = std::sin(ang);
    const float cs = std::cos(ang);
    const size_t base = static_cast<size_t>(12 + i * 12);
    std::memcpy(&ring[base], uv_pairs[i & 1], 16U);
    ring[base + 4U] = 0x80U;
    ring[base + 5U] = 0x80U;
    ring[base + 6U] = 0x80U;
    ring[base + 7U] = 0x80U;
    std::memcpy(&ring[base + 8U], &sn, 4U);
    std::memcpy(&ring[base + 9U], &cs, 4U);
    ring[base + 10U] = 0U;
    std::memcpy(&ring[base + 11U], &f1, 4U);
    ang += 0.3926991f;
  }
}

// 0x004a1ad0 FUN_004a1ad0 (fx_hit_case2_init_004a1ad0)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL fx_hit_case2_init_004a1ad0(CLFxRawTask* task) {
  uint8_t* w = static_cast<uint8_t*>(task->work);
  task->state = 1U;
  fx_hit_case2_init_ring_004a15f0();
  const float uv0 = 0.06298828f; // 0x3d810000
  const int16_t life = 0xc;
  std::memcpy(w + 0x08U, &uv0, 4U);
  std::memcpy(w + 0x00U, &life, 2U);
  return 0;
}

// 0x004a1950 FUN_004a1950 (fx_hit_case2_gs_setup_004a1950)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL fx_hit_case2_gs_setup_004a1950(uintptr_t out_pkt) {
  const int32_t n1 = CL_Gs_WriteReg(0x47U, 0, 0x71001U, 0U, out_pkt);
  const int32_t n2 = CL_Gs_WriteReg(6U, 0, 0x29443a00U, 0x2006b466U, out_pkt + static_cast<uintptr_t>(n1) * 0x10U);
  const int32_t n3 = CL_Gs_WriteReg(8U, 0, 0x8017c40aU, 0x23cU, out_pkt + static_cast<uintptr_t>(n1 + n2) * 0x10U);
  return n3 + n1 + n2;
}

// 0x004a19b0 FUN_004a19b0 (fx_hit_case2_draw_004a19b0)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL fx_hit_case2_draw_004a19b0(uint8_t* w, uintptr_t out_pkt) {
  uint32_t* ring = CL_GLOBAL_PTR(uint32_t, g_FxCase2Ring_00937f90, 0x00937f90);
  int16_t life = 0;
  std::memcpy(&life, w + 0x00U, 2U);
  float scale4[4] = {
    10.0f - static_cast<float>(life) * 5.0f * 0.083333336f,
    0.0f,
    -14.0f, // 0xc1600000
    1.0f    // 0x3f800000
  };
  scale4[1] = scale4[0];
  if (*menu_slot_u8(0x00ad63ecU) == 0U) {
    float uv0 = rd_f32(w, 0x08U) - static_cast<float>(life) * 0.00050455733f;
    std::memcpy(w + 0x08U, &uv0, 4U);
  }
  std::memcpy(&ring[0], w + 0x08U, 4U);
  const int32_t n1 = CL_Gs_WriteReg(
      0x42U, 0, 0x68U,
      static_cast<uint32_t>((static_cast<int32_t>(life) * 0xa0) / 0xc),
      out_pkt);
  float mat[16]{};
  CL_Mat4_Identity(mat);
  CL_Mat4_MulElem4(mat, mat, scale4);
  CL_Mat4_MulRevProxy(mat, reinterpret_cast<const float*>(w + 0x30U), mat);
  CL_Mat4_SetRowsAddPosProxy(mat, mat, reinterpret_cast<const float*>(w + 0x10U));
  const uint8_t* cam = cl_ptr32_decode<uint8_t>(
      CL_GLOBAL_VAR(uint32_t, g_ActiveCameraPtr, 0x00ad6408));
  CL_Mat4_MulRevProxy(mat, reinterpret_cast<const float*>(cam + 0xf0U), mat);
  const int32_t n2 = static_cast<int32_t>(CL_ScreenVerts_PushTrisStruct48(
      mat, reinterpret_cast<const uint8_t*>(ring), 0x5dU, 0x12));
  return n2 + n1;
}

// 0x004a1880 FUN_004a1880 (fx_hit_case2_step_004a1880)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL fx_hit_case2_step_004a1880(CLFxRawTask* task) {
  uint8_t* w = static_cast<uint8_t*>(task->work);
  const uint32_t phase = CL_GLOBAL_VAR(uint32_t, g_GameUpdatePhase, 0x00acad58);
  if (phase == 0U) {
    if (*menu_slot_u8(0x00ad63ecU) != 0U) return;
    if (*menu_slot_u8(0x00ad638aU) != 0U &&
        (((static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(task->id)))) +
          CL_GLOBAL_VAR(uint32_t, g_LoopFrameCounter, 0x00afc6b8)) & 1U) != 0U) {
      return;
    }
    int16_t life = 0;
    std::memcpy(&life, w + 0x00U, 2U);
    life = static_cast<int16_t>(life - 1);
    std::memcpy(w + 0x00U, &life, 2U);
    if (life == 0) {
      task->state = 3U;
      return;
    }
  }
  uintptr_t& cmd_ptr = CL_GLOBAL_VAR(uintptr_t, g_RenderCmdPtr, 0x007b4180);
  const uintptr_t base = cmd_ptr;
  if (phase == 2U) {
    const uintptr_t buf_end =
        reinterpret_cast<uintptr_t>(CL_GLOBAL_PTR(uint8_t, g_RenderCmdPool, 0x007b4188)) + 0xc0000U +
        static_cast<uintptr_t>(CL_GLOBAL_VAR(uint32_t, g_GpuActiveBufIdx, 0x00ad9d30)) * 0xc0000U;
    if (0x4000 < static_cast<int32_t>(static_cast<uint32_t>(buf_end - base) & 0xfffffff0U)) {
      const int32_t n1 = fx_hit_case2_gs_setup_004a1950(base + 0x10U);
      const int32_t n2 = fx_hit_case2_draw_004a19b0(w, base + static_cast<uintptr_t>(n1 + 1) * 0x10U);
      CL_D3D_PrepareAdditive854(static_cast<uint32_t>(base + static_cast<uintptr_t>(n1 + n2 + 1) * 0x10U));
      const int32_t tot = n1 + n2;
      if (tot != 0) {
        CL_NoOpLog();
      }
      cmd_ptr = cmd_ptr + static_cast<uintptr_t>(tot + 2) * 0x10U;
    }
  }
}

// 0x004a1830 FUN_004a1830 (fx_hit_case2_tick_004a1830)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL fx_hit_case2_tick_004a1830(CLFxRawTask* task) {
  switch (task->state) {
    case 0U:
      if (fx_hit_case2_init_004a1ad0(task) != 0) return;
      fx_hit_case2_step_004a1880(task);
      return;
    case 1U:
      fx_hit_case2_step_004a1880(task);
      return;
    case 2U:
      task->state = 3U;
      return;
    case 3U:
      CL_FxTask_FreeRaw(task);
      return;
    default:
      return;
  }
}

// 0x004a1750 LAB_004a1750 (fx_spawn_hit_spark_case2_004a1750)
// @verified: emu_ab
// @vita: yes
extern "C" CLFxRawTask* CL_CDECL fx_spawn_hit_spark_case2_004a1750(
    const float* pos4, const float* dir4, void* actor_obj) {
  (void)actor_obj;
  CLFxRawTask* t = static_cast<CLFxRawTask*>(CL_FxTask_AllocRaw(-1, 1, 1U));
  if (!t) return nullptr; /* 0x4a1763: test %edi,%edi; je 0x4a1799 */
  t->tick_fn = fx_hit_case2_tick_004a1830;
  t->cleanup_fn = fx_cleanup_free_work2_004938a0;
  uint8_t* w = static_cast<uint8_t*>(CL_VfsPool_Alloc(0x70U, 2));
  t->work = w;
  if (!w) { // 0x4a1786: test %esi,%esi; jne 0x4a179f
    CL_FxTask_FreeRaw(t);
    return nullptr;
  }
  std::memcpy(w + 0x10U, pos4, 16U);
  const float one = 1.0f;
  std::memcpy(w + 0x1cU, &one, 4U);
  float* basis = reinterpret_cast<float*>(w + 0x30U);
  CL_Mat4_Identity(basis);
  CL_Vec3_NormalizeVec4(&basis[8], dir4);
  basis[11] = 0.0f;
  basis[4] = 0.0f; basis[5] = 1.0f; basis[6] = 0.0f; basis[7] = 0.0f;
  CL_Vec3_CrossVec4(&basis[0], &basis[8], &basis[4]);
  CL_Vec3_CrossVec4(&basis[4], &basis[8], &basis[0]);
  CL_Vec3_NormalizeVec4(&basis[0], &basis[0]);
  basis[3] = 0.0f;
  CL_Vec3_NormalizeVec4(&basis[4], &basis[4]);
  basis[7] = 0.0f;
  return t;
}

// ---------------------------------------------------------------------------
// Case 3/4 Lightning Hit FX family (spawner 0x0049e040)
// ---------------------------------------------------------------------------
extern "C" float CL_CDECL CL_Vec3_Dist3D(const float* a, const float* b);                           // 0x004eb1b0
extern "C" void  CL_CDECL CL_Color_LerpRgba(float* out, const float* c0, const float* c1, float t); // 0x004f6c60
extern "C" void  CL_CDECL CL_RingVec4_Push(uint8_t* ring, const uint32_t* vec4);                    // 0x004ec530
extern "C" void  CL_CDECL CL_Fx_BuildHaloRingVerts(void);                                           // 0x0049e160

// 0x0049ec80 FUN_0049ec80 (fx_hit_case34_init_0049ec80)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL fx_hit_case34_init_0049ec80(CLFxRawTask* task) {
  uint8_t* w = static_cast<uint8_t*>(task->work);
  const float local_20[4] = { 0.79999995f, 0.19999999f, 0.0f, 1.0f }; // 0x3f4ccccc, 0x3e4ccccc
  const uint32_t p0_handle = rd_u32(menu_slot_u8(0x00ad2ea0U), 0U);
  const int16_t is_player = (p0_handle == rd_u32(w, 0U)) ? 1 : 0;
  std::memcpy(w + 0x7eU, &is_player, 2U);
  w[0x8e] = 0x83U;
  const int16_t v7 = 7;
  const int16_t v12 = 0xc;
  const float f8 = 8.0f;
  const float f4 = 4.0f;
  std::memcpy(w + 0x7aU, &v7, 2U);
  std::memcpy(w + 0x7cU, &v12, 2U);
  std::memcpy(w + 0x80U, &f8, 4U);
  std::memcpy(w + 0x84U, &f8, 4U);
  std::memcpy(w + 0x88U, &f4, 4U);
  uint8_t* ring_pts = w + 0xe0U;
  uint8_t* ring_hdr = w + 0x90U;
  for (int32_t i = 0; i < 4; ++i) {
    const uint16_t z16 = 0U;
    std::memcpy(ring_hdr + 0x04U, &z16, 2U);
    std::memcpy(ring_hdr + 0x06U, &z16, 2U);
    ring_hdr[0x0e] = 0x10U;
    ring_hdr[0x0f] = static_cast<uint8_t>(CL_Fx_Log2Pow2RoundUp(0x10));
    const float bw = 2.8f; // 0x40333333
    std::memcpy(ring_hdr + 0x08U, &bw, 4U);
    const uint32_t buf_h = cl_ptr32_encode(ring_pts);
    std::memcpy(ring_hdr + 0x10U, &buf_h, 4U);
    ring_hdr += 0x14U;
    ring_pts += 0x100U;
  }
  const uint8_t* p0_bone = cl_ptr32_decode<uint8_t>(rd_u32(CL_GLOBAL_PTR(uint32_t, g_Player0Buf, 0x00ad9f28), 0x310U));
  CL_Fx_Vec3TransformCoordMat(reinterpret_cast<float*>(w + 0x68U), reinterpret_cast<const float*>(p0_bone + 0xc0U), local_20);
  const float* origin = reinterpret_cast<const float*>(w + 0x68U);
  const float* hit_pos = reinterpret_cast<const float*>(w + 0x08U);
  for (int32_t i = 0; i < 4; ++i) {
    uint8_t* cur_ring = w + 0x90U + static_cast<size_t>(i) * 0x14U;
    float mid[4]{};
    CL_Color_LerpRgba(mid, origin, hit_pos, 0.5f);
    const float dist = CL_Vec3_Dist3D(origin, hit_pos);
    CL_Fx_RandJitterPos(mid, mid, dist * 0.4f);
    const uint32_t third_bits = 0x3eaaaaabU; // DAT_00595130
    float third_f = 0.0f;
    std::memcpy(&third_f, &third_bits, 4U);
    int32_t segs = static_cast<int32_t>(dist * third_f);
    if (segs < 3) segs = 3;
    else if (segs > 0xf) segs = 0x10;
    const int32_t half = segs >> 1;
    for (int32_t j = 0; j < half; ++j) {
      float pt[4]{};
      CL_Color_LerpRgba(pt, mid, origin, static_cast<float>(j) / static_cast<float>(half));
      CL_Fx_RandJitterPos(pt, pt, 1.79999995f); // 0x3fe66666
      CL_RingVec4_Push(cur_ring, reinterpret_cast<const uint32_t*>(pt));
    }
    const int32_t rem = segs - half;
    for (int32_t j = 1; j <= rem; ++j) {
      float pt[4]{};
      CL_Color_LerpRgba(pt, hit_pos, mid, static_cast<float>(j) / static_cast<float>(rem));
      CL_Fx_RandJitterPos(pt, pt, 1.79999995f); // 0x3fe66666
      CL_RingVec4_Push(cur_ring, reinterpret_cast<const uint32_t*>(pt));
    }
  }
  task->state = 1U;
  int16_t kind = 0;
  std::memcpy(&kind, w + 0x8cU, 2U);
  if (kind == 3) {
    CL_Camera_AddShake(1, hit_pos, 30.0f, 0.16f, 0.4f, 0x1e, 200.0f);
  }
  return 0;
}

extern "C" void    CL_CDECL CL_Fx_SpawnLightningArc0049d0a0(const float* pos4, void* actor_ptr);
extern "C" int32_t CL_CDECL CL_Gs_EmitPacketRegs_0049e590(uintptr_t out_pkt);
extern "C" int32_t CL_CDECL CL_Fx_DrawHaloRingMesh(const void* fx_work, uintptr_t out_pkt);
extern "C" int32_t CL_CDECL CL_Fx_DrawBeamBillboard0049e720(const void* work_ptr, uintptr_t out_pkt);
extern "C" int32_t CL_CDECL CL_Fx_DrawFourRibbons0049ea80(const uint8_t* param_1, uintptr_t param_2);

// 0x0049e350 FUN_0049e350 (fx_hit_case34_step_0049e350)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL fx_hit_case34_step_0049e350(CLFxRawTask* task) {
  uint8_t* w = static_cast<uint8_t*>(task->work);
  uint32_t act_id = 0U;
  std::memcpy(&act_id, w, 4U);
  void* act_p = CL_Handle_Resolve(act_id);
  const uint32_t act_h = cl_ptr32_encode(act_p);
  std::memcpy(w + 4U, &act_h, 4U);
  const uint32_t phase = CL_GLOBAL_VAR(uint32_t, g_GameUpdatePhase, 0x00acad58);
  if (phase == 0U) {
    const uint8_t slow = *menu_slot_u8(0x00ad638aU);
    const uint32_t fcnt = CL_GLOBAL_VAR(uint32_t, g_LoopFrameCounter, 0x00afc6b8);
    int16_t ring_life = 0, arc_life = 0, is_player = 0, kind = 0;
    std::memcpy(&ring_life, w + 0x7aU, 2U);
    std::memcpy(&arc_life, w + 0x7cU, 2U);
    std::memcpy(&is_player, w + 0x7eU, 2U);
    std::memcpy(&kind, w + 0x8cU, 2U);
    if ((slow == 0U || (((static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(task->id))) + fcnt) & 1U) == 0U)) && ring_life != 0) {
      ring_life = static_cast<int16_t>(ring_life - 1);
      std::memcpy(w + 0x7aU, &ring_life, 2U);
      float ring_r = 0.0f, ring_dr = 0.0f;
      std::memcpy(&ring_r, w + 0x84U, 4U);
      std::memcpy(&ring_dr, w + 0x88U, 4U);
      ring_r += ring_dr;
      ring_dr *= 0.8f;
      std::memcpy(w + 0x84U, &ring_r, 4U);
      std::memcpy(w + 0x88U, &ring_dr, 4U);
    }
    if (arc_life != 0) {
      if (is_player == 0) {
        arc_life = static_cast<int16_t>(arc_life - 2);
        if (arc_life < 0) arc_life = 0;
      } else {
        if (arc_life < 6) {
          float arc_scale = 0.0f;
          std::memcpy(&arc_scale, w + 0x80U, 4U);
          arc_scale *= 0.6f;
          std::memcpy(w + 0x80U, &arc_scale, 4U);
        }
        arc_life = static_cast<int16_t>(arc_life - 1);
      }
      std::memcpy(w + 0x7cU, &arc_life, 2U);
      if (act_p != nullptr && is_player != 0 && arc_life == 2 && kind == 3) { // 0x49e409: test %eax,%eax; je 0x49e430
        CL_Fx_SpawnLightningArc0049d0a0(reinterpret_cast<const float*>(w + 0x08U), act_p);
      }
    }
    if (arc_life != 0) {
      for (int32_t i = 0; i < 4; ++i) {
        uint8_t* ring = w + 0x90U + static_cast<size_t>(i) * 0x14U;
        CL_RingVec4_JitterAll(ring, 0.59999996f); // 0x3f199999
        float bw = 0.0f;
        std::memcpy(&bw, ring + 0x08U, 4U);
        bw *= 0.88f;
        std::memcpy(ring + 0x08U, &bw, 4U);
      }
    }
    if (arc_life == 0 && ring_life == 0) {
      task->state = 3U;
      return;
    }
  }
  if (phase == 2U) {
    if (act_p != nullptr) { // 0x49e48b: test %ecx,%ecx; je 0x49e4c7
      uint8_t se_cnt = static_cast<uint8_t>(w[0x8e] - 1U);
      w[0x8e] = se_cnt;
      if ((se_cnt & 0x7fU) == 0U) {
        CL_Sound_PlayActorCatSe(8U, 0x28 - ((se_cnt & 0x80U) ? 1 : 0),
                                reinterpret_cast<const float*>(static_cast<uint8_t*>(act_p) + 0x750U), nullptr);
        w[0x8e] = 0x48U;
      }
    }
    uintptr_t& cmd_ptr = CL_GLOBAL_VAR(uintptr_t, g_RenderCmdPtr, 0x007b4180);
    const uintptr_t cmd = cmd_ptr;
    const uintptr_t buf_end =
        reinterpret_cast<uintptr_t>(CL_GLOBAL_PTR(uint8_t, g_RenderCmdPool, 0x007b4188)) + 0xc0000U +
        static_cast<uintptr_t>(CL_GLOBAL_VAR(uint32_t, g_GpuActiveBufIdx, 0x00ad9d30)) * 0xc0000U;
    if (0x4000 < static_cast<int32_t>(static_cast<uint32_t>(buf_end - cmd) & 0xfffffff0U)) {
      int32_t qwc = CL_Gs_EmitPacketRegs_0049e590(cmd + 0x10U);
      int16_t ring_life = 0, arc_life = 0, is_player = 0;
      std::memcpy(&ring_life, w + 0x7aU, 2U);
      std::memcpy(&arc_life, w + 0x7cU, 2U);
      std::memcpy(&is_player, w + 0x7eU, 2U);
      if (ring_life != 0) {
        qwc += CL_Fx_DrawHaloRingMesh(w, cmd + static_cast<uintptr_t>(qwc + 1) * 0x10U);
      }
      if (arc_life != 0) {
        qwc += CL_Fx_DrawBeamBillboard0049e720(w, cmd + static_cast<uintptr_t>(qwc + 1) * 0x10U);
        if (is_player != 0) {
          qwc += CL_Fx_DrawFourRibbons0049ea80(w, cmd + static_cast<uintptr_t>(qwc + 1) * 0x10U);
        }
      }
      CL_D3D_PrepareAdditive814(static_cast<uint32_t>(cmd + static_cast<uintptr_t>(qwc + 1) * 0x10U));
      if (qwc != 0) {
        CL_NoOpLog();
      }
      cmd_ptr = cmd_ptr + static_cast<uintptr_t>(qwc + 2) * 0x10U;
    }
  }
}

// 0x0049e300 FUN_0049e300 (fx_hit_case34_tick_0049e300)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL fx_hit_case34_tick_0049e300(CLFxRawTask* task) {
  switch (task->state) {
    case 0U:
      if (fx_hit_case34_init_0049ec80(task) != 0) return;
      fx_hit_case34_step_0049e350(task);
      return;
    case 1U:
      fx_hit_case34_step_0049e350(task);
      return;
    case 2U:
      task->state = 3U;
      return;
    case 3U:
      CL_FxTask_FreeRaw(task);
      return;
    default:
      return;
  }
}

// 0x0049e040 LAB_0049e040 (fx_spawn_hit_spark_case34_0049e040)
// @verified: emu_ab
// @vita: yes
extern "C" CLFxRawTask* CL_CDECL fx_spawn_hit_spark_case34_0049e040(
    const float* pos4, const float* dir4, void* actor_obj, uint32_t kind) {
  CLFxRawTask* t = static_cast<CLFxRawTask*>(CL_FxTask_AllocRaw(-1, 0, 4U));
  if (!t) return nullptr; /* 0x49e052: test %esi,%esi; je 0x49e089 */
  t->tick_fn = fx_hit_case34_tick_0049e300;
  t->cleanup_fn = fx_cleanup_free_work2_004938a0;
  uint8_t* w = static_cast<uint8_t*>(CL_VfsPool_Alloc(0x4e0U, 2));
  t->work = w;
  if (!w) { // 0x49e07c: test %eax,%eax; jne 0x49e08e
    CL_FxTask_FreeRaw(t);
    return nullptr;
  }
  CL_Fx_BuildHaloRingVerts();
  std::memcpy(w + 0x08U, pos4, 16U);
  const float one = 1.0f;
  std::memcpy(w + 0x14U, &one, 4U);
  std::memcpy(w + 0x18U, dir4, 16U);
  const int16_t k16 = static_cast<int16_t>(kind);
  std::memcpy(w + 0x8cU, &k16, 2U);
  const uint32_t aid = rd_u32(actor_obj, 0U);
  std::memcpy(w + 0x00U, &aid, 4U);
  float* basis = reinterpret_cast<float*>(w + 0x28U);
  CL_Mat4_Identity(basis);
  CL_Vec3_NormalizeVec4(&basis[8], dir4);
  basis[11] = 0.0f;
  basis[4] = 0.0f; basis[5] = 1.0f; basis[6] = 0.0f; basis[7] = 0.0f;
  CL_Vec3_CrossVec4(&basis[0], &basis[8], &basis[4]);
  CL_Vec3_CrossVec4(&basis[4], &basis[8], &basis[0]);
  CL_Vec3_NormalizeVec4(&basis[0], &basis[0]);
  basis[3] = 0.0f;
  CL_Vec3_NormalizeVec4(&basis[4], &basis[4]);
  basis[7] = 0.0f;
  return t;
}

extern "C" void     CL_CDECL CL_Unk004a9290(void* obj);       // 0x004a9290
extern "C" void     CL_CDECL CL_Unk004a9470(void* obj);       // 0x004a9470
extern "C" float    CL_CDECL CL_Proj_GetGrowOrbHitYaw(void* obj); // 0x004a8020
extern "C" uint32_t CL_CDECL CL_Proj_MainOrbitRibbon(void* obj);  // 0x004dc120
extern "C" void     CL_CDECL CL_Proj_StepOrbitRibbon(void* obj);  // 0x004dd3e0
extern "C" void     CL_CDECL CL_Fx_TickBossSmokeState00490a60(void* task_ptr);       // 0x00490a60
extern "C" void     CL_CDECL CL_Unk004a5ef0(void* task_obj);                         // 0x004a5ef0
extern "C" void     CL_CDECL CL_Fx_TickAuraTask004a09a0(void* task_v);               // 0x004a09a0
extern "C" void     CL_CDECL CL_Unk004a4fa0(void* task_obj);                         // 0x004a4fa0
extern "C" void     CL_CDECL CL_Fx_TaskTick004919b0(void* obj);                      // 0x004919b0
extern "C" void     CL_CDECL CL_Fx_TaskUpdateLightningNova0049c110(void* obj);       // 0x0049c110
extern "C" void     CL_CDECL CL_Fx_TaskUpdateLightningBurst00496b70(void* obj);      // 0x00496b70

// 0x004a90f0 FUN_004a90f0 (CL_Fx_SpawnHitProjectile)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Fx_SpawnHitProjectile(void* owner_ptr, void* target_ptr, int32_t kind) {
  static const uint32_t kHitProjBox_005d5440[8] = {
    0U, 0U, 0U, 0x300U, 0U, 0U, 0U, 0x40a00000U
  };
  uint8_t* owner = static_cast<uint8_t*>(owner_ptr);
  uint8_t* target = static_cast<uint8_t*>(target_ptr);
  static const uint16_t kIds[2] = { 0x24U, 0x41U };
  const uint16_t slot_id = kIds[kind];
  uint8_t* proj = static_cast<uint8_t*>(
      CL_Actor_AllocProjectile(rd_u32(owner, 0U), owner[0x20], 0x88, 0, slot_id));
  if (!proj) return; // 0x4a9130: test %ebp,%ebp; je 0x4a9283
  const uint32_t cb_1c4 = cl_ptr32_encode(reinterpret_cast<const void*>(CL_Unk004a9290));
  const uint32_t cb_1c8 = cl_ptr32_encode(reinterpret_cast<const void*>(CL_Unk004a9470));
  const uint32_t cb_1e4 = cl_ptr32_encode(reinterpret_cast<const void*>(CL_Proj_GetGrowOrbHitYaw));
  std::memcpy(proj + 0x1c4U, &cb_1c4, 4U);
  std::memcpy(proj + 0x1c8U, &cb_1c8, 4U);
  std::memcpy(proj + 0x1e4U, &cb_1e4, 4U);
  std::memcpy(proj + 0x234U, kHitProjBox_005d5440, 32U);
  uint32_t hb[2] = { cl_ptr32_encode(proj + 0x234U), (kind == 0) ? 0x010000a4U : 0x010000c1U };
  std::memcpy(proj + 0x254U, hb, 8U);
  CL_Actor_ResetCombatFlags(proj, owner[0x20]);
  CL_Hitbox_EnableAtkSlot(proj, reinterpret_cast<const uint32_t*>(proj + 0x254U), 0, 0);
  uint8_t* p00 = cl_ptr32_decode<uint8_t>(rd_u32(menu_slot_u8(0x00ad62b8U), 0U));
  if (p00) {
    uint8_t* tbl = cl_ptr32_decode<uint8_t>(rd_u32(p00, 0x20U));
    if (tbl) {
      const uint16_t dmg = rd_u16(tbl, static_cast<size_t>(slot_id) * 8U);
      std::memcpy(proj + 0x25eU, &dmg, 2U);
      std::memcpy(proj + 0x260U, &dmg, 2U);
    }
  }
  CL_Mat4_Identity(reinterpret_cast<float*>(proj + 500));
  const uint32_t* desc_tbl = CL_GLOBAL_PTR(uint32_t, g_Unk005cc7f8, 0x005cc7f8);
  const uint16_t t_slot = rd_u16(target, 0x1ceU);
  const uint8_t* t_desc = cl_ptr32_decode<const uint8_t>(desc_tbl[t_slot]);
  float off4[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
  if (t_desc) {
    std::memcpy(off4, t_desc + 0x90U, 16U);
  }
  CL_Vec4_Add(reinterpret_cast<float*>(proj + 0x26cU), off4, reinterpret_cast<const float*>(target + 0x750U));
  std::memcpy(proj + 0x224U, proj + 0x26cU, 16U);
  const float rad = (t_desc ? rd_f32(t_desc, 0x9cU) : 0.0f) + 0.19999999f;
  std::memcpy(proj + 0x250U, &rad, 4U);
  const uint16_t one = 1U;
  std::memcpy(proj + 0x262U, &one, 2U);
  const uint32_t th = rd_u32(target, 0U);
  std::memcpy(proj + 0x264U, &th, 4U);
  CL_Stage_BindActorSlot(proj, reinterpret_cast<const float*>(proj + 0x224U));
}

// 0x0049b710 FUN_0049b710: cases 5..12, 14 in table 0x005d4180
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL fx_hit_cases_0049b710(
    const float* pos4, const float* dir4, void* actor_obj, uint32_t kind) {
  void* p0 = CL_GLOBAL_PTR(uint32_t, g_Player0Buf, 0x00ad9f28);
  switch (kind) {
    case 5U:
      fx_spawn_heavy_shake_0049b8e0(pos4);
      CL_Fx_SpawnHitSpark(pos4, dir4, actor_obj);
      return;
    case 6U:
      fx_spawn_heavy_shake_0049b8e0(pos4);
      fx_trigger_blur_004883c0();
      CL_Fx_SpawnHitSpark(pos4, dir4, actor_obj);
      return;
    case 7U:
      CL_Fx_SpawnHitProjectile(p0, actor_obj, 0);
      CL_Fx_SpawnHitSpark(pos4, dir4, actor_obj);
      return;
    case 8U:
      fx_hit_sub_0049b850(pos4, dir4);
      CL_Fx_SpawnHitSpark(pos4, dir4, actor_obj);
      return;
    case 9U:
      CL_Fx_SpawnHitProjectile(p0, actor_obj, 0);
      fx_trigger_blur_004883c0();
      CL_Fx_SpawnHitSpark(pos4, dir4, actor_obj);
      return;
    case 10U:
      CL_Fx_SpawnHitProjectile(p0, actor_obj, 1);
      CL_Fx_SpawnHitSpark(pos4, dir4, actor_obj);
      return;
    case 11U:
      CL_Fx_SpawnHitProjectile(p0, actor_obj, 1);
      fx_trigger_blur_004883c0();
      CL_Fx_SpawnHitSpark(pos4, dir4, actor_obj);
      return;
    case 12U:
      fx_trigger_blur_004883c0();
      CL_Fx_SpawnHitSpark(pos4, dir4, actor_obj);
      return;
    case 14U:
      fx_trigger_blur_004883c0();
      CL_Gcs_QueueBanner(0x0eU);
      CL_Fx_SpawnHitSpark(pos4, dir4, actor_obj);
      return;
    default:
      CL_Fx_SpawnHitSpark(pos4, dir4, actor_obj);
      return;
  }
}

// ---------------------------------------------------------------------------
// 0x0049b990 FUN_0049b990 (CL_Fx_DispatchHitSpark)
// Complete control flow & callee chain from analysis/decompiled_mid/functions/0x49b990.c.
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Fx_DispatchHitSpark(
    const float* pos4, const float* dir4, void* actor_obj, uint32_t flags) {
  uint8_t* act = static_cast<uint8_t*>(actor_obj);
  const uint32_t flags_ad6414 = CL_GLOBAL_VAR(uint32_t, g_PadButtonsHeld, 0x00ad6414);
  if ((flags_ad6414 & 0x2000U) != 0U) {
    const uint16_t a904 = rd_u16(act, 0x904U);
    if ((a904 & 0x400U) != 0U) {
      actor_clear_hit_flash_004867e0(act);
    } else if ((a904 & 0x800U) != 0U) {
      CL_Actor_SetHitFlashFlag400(act);
    } else {
      CL_Actor_SetHitFlashFlag800(act);
    }
  }
  const int16_t slot_id = act ? static_cast<int16_t>(rd_u16(act, 0x1ceU)) : -1;
  uint32_t d681364 = 0U;
  std::memcpy(&d681364, CL_GLOBAL_PTR(uint8_t, g_PlayerWorkVars, 0x00681320) + (0x00681364U - 0x00681320U), 4U);
  if (d681364 != 0U && slot_id == 0) {
    fx_spawn_guard_spark_00499c10(pos4, dir4, act);
    return;
  }
  if (slot_id == 0x3b) {
    const float zero4[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
    fx_spawn_e014_hit_004b7b30(pos4, zero4, act);
  }
  if ((flags & 0x80U) != 0U) {
    CL_Sound_PlayActorBoneSe(0x11800U, CL_GLOBAL_PTR(uint32_t, g_Player0Buf, 0x00ad9f28), 0, 0U);
    fx_spawn_crit_flash_00495db0(pos4, dir4);
    *menu_slot_u8(0x00ad63cdU) = 8U;
    CL_Gcs_QueueBanner(0x0fU);
  }
  if ((flags & 0x40U) != 0U) {
    fx_hit_sub_0049b850(pos4, dir4);
  }
  const uint32_t hi = (flags >> 4) & 3U;
  if (hi == 1U) {
    fx_spawn_hit_aura_004b8b20(act, pos4, 0x32, 0x32, 0);
  } else if (hi == 2U) {
    fx_spawn_hit_burst27_0049d910(pos4, act);
  }
  const uint32_t kind = flags & 0x0fU;
  switch (kind) {
    case 1U:
      CL_Fx_SpawnHitSpark(pos4, dir4, actor_obj); // 0x0049a520
      break;
    case 2U:
      fx_spawn_hit_spark_case2_004a1750(pos4, dir4, actor_obj); // 0x004a1750
      break;
    case 3U:
    case 4U:
      fx_spawn_hit_spark_case34_0049e040(pos4, dir4, actor_obj, kind); // 0x0049e040
      break;
    case 5U: case 6U: case 7U: case 8U:
    case 9U: case 10U: case 11U: case 12U: case 14U:
      fx_hit_cases_0049b710(pos4, dir4, actor_obj, kind); // 0x0049b710
      break;
    default:
      break;
  }
}

// ---------------------------------------------------------------------------
// 0x00494a90 FUN_00494a90 (CL_Fx_SpawnLandDust)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" void* CL_CDECL CL_Fx_SpawnLandDust(const float* pos4) {
  CLFxRawTask* t = static_cast<CLFxRawTask*>(CL_FxTask_AllocRaw(-1, 1, 0x42U));
  if (!t) return nullptr; /* 0x494aa1: test %esi,%esi; je 0x494ad1 */
  t->tick_fn = tick_land_dust_00494b10;
  t->cleanup_fn = fx_cleanup_free_work2_004938a0;
  void* w = CL_VfsPool_Alloc(0x2cU, 2);
  t->work = w;
  if (!w) { /* 0x494ac4: test %eax,%eax; jne 0x494ad5 */
    CL_FxTask_FreeRaw(t);
    return nullptr;
  }
  t->pad0c = 2U;
  std::memcpy(t->pos, pos4, 16U);
  t->pos[3] = 1.0f;
  return t;
}

// ---------------------------------------------------------------------------
// 0x004a61e0 FUN_004a61e0 (CL_Fx_SpawnShockwave)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" void* CL_CDECL CL_Fx_SpawnShockwave(const float* pos4) {
  CLFxRawTask* t = static_cast<CLFxRawTask*>(CL_FxTask_AllocRaw(-1, 1, 0x44U));
  if (!t) return nullptr; /* 0x4a61f1: test %esi,%esi; je 0x4a6217 */
  uint8_t* w = static_cast<uint8_t*>(CL_VfsPool_Alloc(0x3020U, 2));
  t->work = w;
  if (!w) { /* 0x4a620a: test %eax,%eax; jne 0x4a621b */
    CL_FxTask_FreeRaw(t);
    return nullptr;
  }
  t->tick_fn = tick_shockwave_004a6280;
  t->cleanup_fn = fx_cleanup_free_work2_004938a0;
  std::memcpy(t->pos, pos4, 16U);
  t->pos[3] = 1.0f;
  const float rad = 20.0f;       // 0x41a00000
  const int16_t rcnt = 0x80;
  const float sz = 14.0f;        // 0x41600000
  const float spd = 2.2f;        // 0x400ccccd
  const uint32_t qh = cl_ptr32_encode(kQuad005d534c);
  std::memcpy(w + 0x10U, &rad, 4U);
  std::memcpy(w + 0x0aU, &rcnt, 2U);
  std::memcpy(w + 0x14U, &sz, 4U);
  std::memcpy(w + 0x18U, &spd, 4U);
  w[5] = 0U;
  w[4] = 0U;
  std::memcpy(w + 0x0cU, &qh, 4U);
  return t;
}

// ---------------------------------------------------------------------------
// 0x004a6840 FUN_004a6840 (CL_Fx_SpawnSlamShockwave)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Fx_SpawnSlamShockwave(const float* pos4) {
  CLFxRawTask* t = static_cast<CLFxRawTask*>(CL_FxTask_AllocRaw(-1, 1, 0x43U));
  if (!t) return; // 0x4a6851: test %esi,%esi; je 0x4a68ff
  uint8_t* w = static_cast<uint8_t*>(CL_VfsPool_Alloc(0x3020U, 2));
  t->work = w;
  if (!w) { /* 0x4a686e: test %eax,%eax; jne 0x4a687d */
    CL_FxTask_FreeRaw(t);
    return;
  }
  t->tick_fn = tick_shockwave_004a6280;
  t->cleanup_fn = fx_cleanup_free_work2_004938a0;
  std::memcpy(t->pos, pos4, 16U);
  t->pos[3] = 1.0f;
  const float rad = 7.0f;        // 0x40e00000
  const int16_t rcnt = 0x20;
  const float sz = 9.0f;         // 0x41100000
  const float spd = 0.79999995f; // 0x3f4ccccc
  const uint32_t qh = cl_ptr32_encode(kQuad005d534c);
  std::memcpy(w + 0x10U, &rad, 4U);
  std::memcpy(w + 0x0aU, &rcnt, 2U);
  std::memcpy(w + 0x14U, &sz, 4U);
  std::memcpy(w + 0x18U, &spd, 4U);
  w[5] = 0U;
  w[4] = 0U;
  std::memcpy(w + 0x0cU, &qh, 4U);
  CL_Camera_AddShake(1, pos4, 30.0f, 0.16666667f, 0.79999995f, 0x1e, 180.0f);
}

// ---------------------------------------------------------------------------
// 0x004909d0 FUN_004909d0 (CL_Fx_SpawnDeathAura)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Fx_SpawnDeathAura(const void* actor_obj, uint16_t dur) {
  const uint8_t* act = static_cast<const uint8_t*>(actor_obj);
  CLFxRawTask* t = static_cast<CLFxRawTask*>(CL_FxTask_AllocRaw(-1, 1, 0xf0U));
  if (!t) return; // 0x4909e4: test %esi,%esi; je 0x490a57
  t->tick_fn.h = cl_ptr32_encode(reinterpret_cast<const void*>(CL_Fx_TickBossSmokeState00490a60));
  t->cleanup_fn = fx_cleanup_free_work2_004938a0;
  uint8_t* w = static_cast<uint8_t*>(CL_VfsPool_Alloc(0x4520U, 2));
  t->work = w;
  if (!w) { // 0x490a0a: test %eax,%eax; jne 0x490a19
    CL_FxTask_FreeRaw(t);
    return;
  }
  const float rad = (rd_u16(act, 0x1ceU) == 0x3aU) ? 9.0f : 6.0f;
  std::memcpy(w + 0x08U, &rad, 4U);
  std::memcpy(w + 0x00U, &dur, 2U);
  std::memcpy(w + 0x02U, &dur, 2U);
  const uint32_t handle = rd_u32(act, 0U);
  std::memcpy(w + 0x18U, &handle, 4U);
}

// 0x004fab50 FUN_004fab50 (CL_SoulOrb_KindToColorIdx)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t CL_CDECL CL_SoulOrb_KindToColorIdx(int32_t kind) {
  if (kind == 1) return 0U;
  if (kind == 2) return 1U;
  if (kind == 3) return 2U;
  return 3U;
}

// ---------------------------------------------------------------------------
// 0x004faa10 FUN_004faa10 (CL_SoulOrb_Spawn)
// Spawns Soul (kind=1,2) or Life (kind=3,4) orb into 64-slot pool 0x00ace1c8.
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_SoulOrb_Spawn(const float* pos4, const float* dir4, int32_t kind) {
  const int32_t roll = CL_Fx_RandMod(99);
  uint32_t& cursor = CL_GLOBAL_VAR(uint32_t, g_Unk00acb0b0, 0x00acb0b0);
  const uint32_t cur_slot = cursor;
  const uint8_t* cfg = cl_ptr32_decode<const uint8_t>(
      CL_GLOBAL_VAR(uint32_t, g_Unk00602518, 0x00602518));
  if (roll + 1 <= static_cast<int32_t>(cfg[static_cast<size_t>(kind) * 4U + 0x42U])) {
    ++cursor;
    int16_t max_slots = 0;
    std::memcpy(&max_slots, cfg, 2U);
    if (static_cast<int32_t>(max_slots) <= static_cast<int32_t>(cursor)) {
      cursor = 0U;
    }
    uint8_t* o = CL_GLOBAL_PTR(uint8_t, g_Unk00ace1c8, 0x00ace1c8) + static_cast<size_t>(cur_slot) * 0x40U;
    o[0U] = 0U;
    const uint16_t z16 = 0U;
    std::memcpy(o + 4U, &z16, 2U);
    std::memcpy(o + 0x10U, pos4, 16U);
    const uint32_t one_bits = 0x3f800000U;
    std::memcpy(o + 0x1cU, &one_bits, 4U);
    float py = 0.0f;
    std::memcpy(&py, o + 0x14U, 4U);
    py -= 10.0f;
    std::memcpy(o + 0x14U, &py, 4U);
    o[1U] = static_cast<uint8_t>(kind);
    const int32_t life_cfg = static_cast<int32_t>(cfg[static_cast<size_t>(kind) * 4U + 0x40U]);
    const int16_t r_life = static_cast<int16_t>(CL_Fx_RandMod(life_cfg));
    const uint8_t* cfg2 = cl_ptr32_decode<const uint8_t>(
        CL_GLOBAL_VAR(uint32_t, g_Unk00602518, 0x00602518));
    const int16_t base_l = static_cast<int16_t>(r_life + static_cast<int16_t>(cfg2[static_cast<size_t>(kind) * 4U + 0x40U]) * 8);
    const int16_t life4 = static_cast<int16_t>(base_l * 4);
    std::memcpy(o + 0x0aU, &life4, 2U);
    std::memcpy(o + 0x08U, &life4, 2U);
    const uint8_t orb_type = cfg2[static_cast<size_t>(kind) * 4U + 0x43U];
    o[3U] = orb_type;
    o[2U] = CL_SoulOrb_KindToColorIdx(static_cast<int32_t>(static_cast<int8_t>(orb_type)));
    float local_d[4] = { 0.0f, -1.0f, 0.0f, 0.0f };
    float* d = dir4 ? const_cast<float*>(dir4) : local_d;
    CL_Vec3_NormalizeVec4(d, d);
    d[3] = 0.0f;
    const uint32_t sc_bits = (kind == 0) ? 0x40a00000U : 0x3f800000U;
    float sc = 0.0f;
    std::memcpy(&sc, &sc_bits, 4U);
    CL_Vec4_Scale(reinterpret_cast<float*>(o + 0x30U), d, sc);
  }
}

// 0x004eb3f0 FUN_004eb3f0 (CL_Fx_RandVec3Signed)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Fx_RandVec3Signed(float* out4, float range) {
  const float half = range * 0.5f;
  out4[0] = CL_Fx_RandScale(range) - half;
  out4[1] = CL_Fx_RandScale(range) - half;
  out4[2] = CL_Fx_RandScale(range) - half;
  out4[3] = 0.0f;
}

// 0x004eb440 FUN_004eb440 (CL_Fx_RandJitterPos)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Fx_RandJitterPos(float* out4, const float* base4, float range) {
  const float half = range * 0.5f;
  float tmp[4] = {};
  tmp[0] = CL_Fx_RandScale(range) - half;
  tmp[1] = CL_Fx_RandScale(range) - half;
  tmp[2] = CL_Fx_RandScale(range) - half;
  tmp[3] = 0.0f;
  CL_Vec4_Add(out4, tmp, base4);
}

// 0x004eb4b0 FUN_004eb4b0 (CL_Fx_Log2Pow2RoundUp)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_Fx_Log2Pow2RoundUp(int32_t v) {
  if (v != 0) {
    int32_t u = v - 1;
    int32_t i = 0;
    do {
      if ((u & 1) == 0) return i;
      u >>= 1;
      ++i;
    } while (i < 0x1f);
  }
  return 0x1f;
}

// 0x004eae60 FUN_004eae60 (CL_HudSpritePoolA_Alloc)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t* CL_CDECL CL_HudSpritePoolA_Alloc(void) {
  uint8_t* pool = CL_GLOBAL_PTR(uint8_t, g_HudSpritePoolA, 0x00a67180);
  uint32_t cnt = 0U;
  std::memcpy(&cnt, pool + 0x820U, 4U);
  if (cnt == 0U) return nullptr;
  cnt -= 1U;
  std::memcpy(pool + 0x820U, &cnt, 4U);
  const uint8_t idx = pool[0x800U + cnt];
  uint8_t* ent = pool + static_cast<size_t>(idx) * 0x40U;
  ent[1] = idx;
  ent[0] = 0U;
  return ent;
}

// 0x004eae90 FUN_004eae90 (CL_HudSpritePoolA_Free)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_HudSpritePoolA_Free(uint8_t* ent) {
  if (!ent) return; // 0x4eae94: test %eax,%eax; je 0x4eaeb1
  uint8_t* pool = CL_GLOBAL_PTR(uint8_t, g_HudSpritePoolA, 0x00a67180);
  uint32_t cnt = 0U;
  std::memcpy(&cnt, pool + 0x820U, 4U);
  pool[0x800U + cnt] = ent[1];
  cnt += 1U;
  std::memcpy(pool + 0x820U, &cnt, 4U);
  ent[0] = 0xffU;
}

// 0x004ebe10 FUN_004ebe10 (CL_Vec3_NormalizeScaleCopyW)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Vec3_NormalizeScaleCopyW(float* out4, const float* in4, float scale) {
  float tmp[4] = {};
  CL_Vec3_NormalizeVec4(tmp, in4);
  CL_Vec3_ScaleRaw(tmp, tmp, scale);
  tmp[3] = in4[3];
  CL_Vec4_Copy(out4, tmp);
}

// 0x004ebfc0 FUN_004ebfc0 (CL_Math_Imax)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_Math_Imax(int32_t a, int32_t b) {
  if (b < a) b = a;
  return b;
}

// 0x004f7600 FUN_004f7600 (CL_Vec3_CopyXYSetZ1)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Vec3_CopyXYSetZ1(float* out3, const float* in2) {
  out3[0] = in2[0];
  out3[1] = in2[1];
  out3[2] = 1.0f;
}

// 0x004fb2e0 FUN_004fb2e0 (CL_Color_ClassifyOverflowBits)
// @verified: emu_ab
// @vita: yes
extern "C" uint64_t CL_CDECL CL_Color_ClassifyOverflowBits(const uint32_t* vals) {
  if (vals[2] > 0xffff0U) return 3ULL;
  if (vals[0] > 0xffffU)  return 1ULL;
  if (vals[1] < 0x10000U) return 0ULL;
  return 2ULL;
}

// 0x004fb320 FUN_004fb320 (CL_Color_CountOverflows)
// @verified: emu_ab
// @vita: yes
extern "C" uint64_t CL_CDECL CL_Color_CountOverflows(const uint32_t* arr, int64_t count) {
  uint64_t total = 0ULL;
  for (int64_t i = 0; i < count; ++i) {
    const uint32_t* e = arr + static_cast<size_t>(i) * 4U;
    if (e[2] > 0xffff0U || e[0] > 0xffffU || e[1] > 0xffffU) {
      total += 1ULL;
    }
  }
  return total;
}

// 0x004ebca0 FUN_004ebca0 (CL_Mat4_MulElem4)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Mat4_MulElem4(float* out, const float* a, const float* b) {
  CL_Vec4_Mul(out + 0,  a + 0,  b);
  CL_Vec4_Mul(out + 4,  a + 4,  b);
  CL_Vec4_Mul(out + 8,  a + 8,  b);
  CL_Vec4_Mul(out + 12, a + 12, b);
}

// 0x004ec580 FUN_004ec580 (CL_RingVec4_JitterAll)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_RingVec4_JitterAll(uint8_t* ring, float range) {
  const int16_t cnt = static_cast<int16_t>(rd_u16(ring, 6U));
  const int16_t head = static_cast<int16_t>(rd_u16(ring, 4U));
  const int32_t mask = static_cast<int32_t>(static_cast<int8_t>(ring[0xe])) - 1;
  uint8_t* buf = cl_ptr32_decode<uint8_t>(rd_u32(ring, 0x10U));
  for (int32_t i = 0; i < cnt; ++i) {
    const uint32_t slot = static_cast<uint32_t>(head - i) & static_cast<uint32_t>(mask);
    float* elem = reinterpret_cast<float*>(buf + static_cast<size_t>(slot) * 0x10U);
    CL_Fx_RandJitterPos(elem, elem, range);
  }
}

// 0x004ec530 FUN_004ec530 (CL_RingVec4_Push)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_RingVec4_Push(uint8_t* ring, const uint32_t* vec4) {
  const int16_t cap = static_cast<int16_t>(static_cast<int8_t>(ring[0xe]));
  const uint16_t idx = static_cast<uint16_t>(
      static_cast<uint32_t>(cap - 1) & (static_cast<uint32_t>(rd_u16(ring, 4U)) + 1U));
  std::memcpy(ring + 4U, &idx, 2U);
  int16_t cnt = static_cast<int16_t>(rd_u16(ring, 6U));
  if (cnt < cap) {
    cnt = static_cast<int16_t>(cnt + 1);
    std::memcpy(ring + 6U, &cnt, 2U);
  }
  uint8_t* buf = cl_ptr32_decode<uint8_t>(rd_u32(ring, 0x10U));
  if (buf) {
    std::memcpy(buf + static_cast<size_t>(static_cast<int16_t>(idx)) * 0x10U, vec4, 16U);
  }
}

// 0x004f80e0 FUN_004f80e0 (CL_Fx_CalcCamDepthFade)
// @verified: emu_ab
// @vita: yes
extern "C" float CL_CDECL CL_Fx_CalcCamDepthFade(const float* pos3) {
  float local_pos[4] = {};
  CL_Vec4_Copy(local_pos, pos3);
  local_pos[3] = 1.0f;
  int32_t xf[4] = {};
  const uint8_t* cam = cl_ptr32_decode<uint8_t>(CL_GLOBAL_VAR(uint32_t, g_ActiveCameraPtr, 0x00ad6408));
  if (cam) {
    CL_Mat4_TransformVec4W(xf, reinterpret_cast<const float*>(cam + 0xf0U), local_pos, 0);
  }
  int32_t w = (xf[3] < 0) ? 0 : xf[3];
  int32_t a = CL_DepthFadeAlpha(w);
  if (a < 0) a = 0;
  else if (a > 0xff) a = 0xff;
  return static_cast<float>(a) * 0.003921568859368563f;
}

// 0x004f72c0 FUN_004f72c0 (CL_Fx_ProjectFixedToScreen)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Fx_ProjectFixedToScreen(float* out4, const int32_t* in_fix16) {
  float w = static_cast<float>(in_fix16[3]) * 0.0625f;
  float v[4] = {
    w * static_cast<float>(in_fix16[0]) * 0.0625f,
    w * static_cast<float>(in_fix16[1]) * 0.0625f,
    w * static_cast<float>(in_fix16[2]) * 0.0625f,
    w
  };
  CL_Vec3_TransformCoordMatFirst(v, CL_GLOBAL_PTR(float, g_ViewProjCombined, 0x00a5eb90), v);
  CL_Vec3_ScaleRaw(v, v, 1.0f / w);
  v[0] = (v[0] + 1.0f) * static_cast<float>(CL_GLOBAL_VAR(uint32_t, g_CustomScreenW, 0x00a5d180)) * 0.5f;
  v[1] = (1.0f - v[1]) * static_cast<float>(CL_GLOBAL_VAR(uint32_t, g_CustomScreenH, 0x00a5d3b4)) * 0.5f;
  CL_Vec4_Copy(out4, v);
}

// 0x004eb180 FUN_004eb180 (CL_Vec3_AddSetW1)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Vec3_AddSetW1(float* out4, const float* a, const float* b) {
  CL_Vec3_Add(out4, a, b);
  out4[3] = 1.0f;
}

// 0x004ebcf0 FUN_004ebcf0 (CL_Vec2_ScaleKeepZW)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Vec2_ScaleKeepZW(float* out4, const float* in4, float s) {
  CL_Vec4_Copy(out4, in4);
  out4[0] = s * in4[0];
  out4[1] = s * in4[1];
}

// 0x004f6e90 FUN_004f6e90 (CL_Vec4_Fix16ToFloat)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Vec4_Fix16ToFloat(float* out4, const int32_t* in_fix16) {
  for (int32_t i = 0; i < 4; ++i) {
    out4[i] = static_cast<float>(in_fix16[i]) * 0.0625f;
  }
}

// 0x004f6ec0 FUN_004f6ec0 (CL_Mat4_LoadBasisCols)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Mat4_LoadBasisCols(
    float* out16, const uint32_t* c0, const uint32_t* c1, const uint32_t* c2) {
  CL_Mat4_Identity(out16);
  CL_Vec3_Copy(reinterpret_cast<uint32_t*>(out16 + 0), c0);
  CL_Vec3_Copy(reinterpret_cast<uint32_t*>(out16 + 4), c1);
  CL_Vec3_Copy(reinterpret_cast<uint32_t*>(out16 + 8), c2);
}

// 0x004f71f0 FUN_004f71f0 (CL_Fx_ProjectIntToScreen)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Fx_ProjectIntToScreen(float* out4, const int32_t* in4) {
  const int32_t iw = in4[3];
  const float fw = static_cast<float>(iw);
  float v[4] = {
    static_cast<float>(iw * in4[0]),
    static_cast<float>(in4[1] * iw),
    static_cast<float>(in4[2] * iw),
    fw
  };
  CL_Vec3_TransformCoordMatFirst(v, CL_GLOBAL_PTR(float, g_ViewProjCombined, 0x00a5eb90), v);
  CL_Vec3_ScaleRaw(v, v, 1.0f / fw);
  v[0] = (v[0] + 1.0f) * static_cast<float>(CL_GLOBAL_VAR(uint32_t, g_CustomScreenW, 0x00a5d180)) * 0.5f;
  v[1] = (1.0f - v[1]) * static_cast<float>(CL_GLOBAL_VAR(uint32_t, g_CustomScreenH, 0x00a5d3b4)) * 0.5f;
  CL_Vec4_Copy(out4, v);
}

// 0x004ec5c0 FUN_004ec5c0 (CL_RingVec4_DragDecay)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_RingVec4_DragDecay(uint8_t* ring, const float* target4, float factor) {
  const int16_t count = static_cast<int16_t>(rd_u16(ring, 6U));
  const int16_t head = static_cast<int16_t>(rd_u16(ring, 4U));
  const int32_t cap = static_cast<int32_t>(static_cast<int8_t>(ring[0x0eU]));
  uint8_t* base = cl_ptr32_decode<uint8_t>(rd_u32(ring, 0x10U));
  for (int32_t i = 0; i < static_cast<int32_t>(count); ++i) {
    const int32_t idx = (static_cast<int32_t>(head) - i) & (cap - 1);
    float* slot = reinterpret_cast<float*>(base + static_cast<size_t>(idx) * 0x10U);
    float delta[4]{};
    CL_Vec4_Sub(delta, slot, target4);
    CL_Vec4_Scale(delta, delta, factor);
    CL_Vec4_Add(slot, delta, target4);
  }
}

// 0x004ebfb0 FUN_004ebfb0 (CL_Math_Imin)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_Math_Imin(int32_t a, int32_t b) {
  return (a < b) ? a : b;
}

// 0x004f6f00 FUN_004f6f00 (CL_Mat4_InitFromVec3RowsScaled)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Mat4_InitFromVec3RowsScaled(
    float* out16, const float* r0, const float* r1, const float* r2, const float* r3) {
  CL_Mat4_Identity(out16);
  CL_Vec3_ScaleRaw(out16 + 0, r0, 255.0f);
  CL_Vec3_ScaleRaw(out16 + 4, r1, 255.0f);
  CL_Vec3_ScaleRaw(out16 + 8, r2, 255.0f);
  CL_Vec3_ScaleRaw(out16 + 12, r3, 255.0f);
}

// 0x004eb160 FUN_004eb160 (CL_Vec3_AddProxy)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Vec3_AddProxy(float* out, const float* a, const float* b) {
  CL_Vec3_Add(out, a, b);
}

// 0x004fcd70 FUN_004fcd70 (CL_Mat4_TransposeProxy)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Mat4_TransposeProxy(float* out, const float* m) {
  CL_Mat4_Transpose(out, m);
}

// 0x004edfa0 FUN_004edfa0 (CL_FxActor_ClearTrailWork)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_FxActor_ClearTrailWork(uint8_t* actor) {
  uint32_t* p = reinterpret_cast<uint32_t*>(actor + 0x2008U);
  for (int32_t i = 0; i < 0x20; ++i) {
    p[i + 0x20] = 0U;
    p[i] = 0U;
    p[i - 0x20] = 0U;
  }
}

// 0x00488220 FUN_00488220 (CL_FxBlur_EnqueueParams)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_FxBlur_EnqueueParams(int16_t p0, int16_t p1, float intensity) {
  uint8_t* bp = CL_GLOBAL_PTR(uint8_t, g_FxBlurParams_0069d270, 0x0069d270);
  if (bp[1] == 0U) {
    bp[0] = 0U;
    std::memcpy(bp + 4U, &p0, 2U);
    std::memcpy(bp + 6U, &p1, 2U);
    std::memcpy(bp + 8U, &intensity, 4U);
    bp[1] = 1U;
    return;
  }
  std::memcpy(bp + 0x14U, &p0, 2U);
  std::memcpy(bp + 0x16U, &p1, 2U);
  bp[0] = 1U;
  std::memcpy(bp + 0x18U, &intensity, 4U);
  bp[1] = 1U;
}

// helper: unit-test FX active slot telemetry
extern "C" uint32_t CL_CDECL CL_Fx_GetActiveCount(void) {
  if (!g_FxInited) return 0U;
  uint8_t* pool = CL_GLOBAL_PTR(uint8_t, g_ActorRenderPool, 0x00a64200);
  const int32_t free_cnt = *reinterpret_cast<const int32_t*>(pool + (0x00a66f38U - 0x00a64200U));
  return (free_cnt >= 0 && free_cnt <= kMaxRawFxTasks)
             ? static_cast<uint32_t>(kMaxRawFxTasks - free_cnt)
             : 0U;
}

// Account for a batch emitted by a specialised sprite loop.
extern "C" void CL_CDECL CL_Fx_AddDrawCount(uint32_t count) {
  g_FxDrawCount += count;
}

// helper: unit-test FX draw call telemetry
extern "C" uint32_t CL_CDECL CL_Fx_GetDrawCount(void) {
  return g_FxDrawCount;
}

// 0x0048e1c0 FUN_0048e1c0 (AssistCrest init helper for 0x0048dc70)
// Disassembly: 0x0048e1c0..0x0048e2c0
static int32_t cl_fx_assist_crest_init_0048e1c0(CLFxRawTask* task) {
  uint8_t* w = static_cast<uint8_t*>(task->work.get());
  if (!w) return -1;
  wr_u16(w, 0x20U, 0U);
  uint8_t* act = static_cast<uint8_t*>(CL_Handle_Resolve(rd_u32(w, 0U)));
  wr_u32(w, 0x04U, cl_ptr32_encode(act));
  if (!act) return -1; // 0x48e1e6: je 0x48e2b7
  const uint32_t grp = static_cast<uint32_t>(act[0x20U]);
  const float kYOff[4] = { 10.0f, 7.0f, 10.0f, 10.0f };
  // 0x48e21e: [4*(grp + 8*(grp + 4*(grp + 4*(grp + 8*grp)))) + 0xad2e88] = [grp * 0x4e4 + 0xad2e88]
  wr_u32(w, 0x08U, rd_u32(menu_slot_u8(0x00ad2e88U + grp * 0x4e4U), 0U));
  const uint8_t* bone = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x2f8U));
  if (bone) {
    std::memcpy(w + 0x30U, bone + 0xf0U, 16U);
  }
  const int16_t mode = static_cast<int16_t>(rd_u16(w, 0x24U));
  const float one = 1.0f;
  std::memcpy(w + 0x3cU, &one, 4U);
  const float yval = rd_f32(act, 0x754U) - kYOff[mode & 3];
  std::memcpy(w + 0x34U, &yval, 4U);
  wr_u32(w, 0x10U, 0U);
  wr_u32(w, 0x14U, 0U);
  wr_u32(w, 0x18U, 0U);
  wr_u16(w, 0x22U, 0U);
  w[0x1dU] = static_cast<uint8_t>(w[0x1eU] - 1U);
  std::memcpy(w + 0x28U, &one, 4U);
  const float k001 = 0.01f; // 0x3c23d70a
  std::memcpy(w + 0x2cU, &k001, 4U);
  std::memcpy(w + 0x40U, &one, 4U);
  std::memcpy(w + 0x44U, &one, 4U);
  std::memcpy(w + 0x48U, &one, 4U);
  std::memcpy(w + 0x4cU, &one, 4U);
  wr_u16(w, 0x26U, 0x80U);
  if (mode == 3) {
    wr_u16(w, 0x20U, 0x0cU); // 0x48e2a1
  }
  wr_u32(w, 0x0cU, 0U);
  task->state = 1U; // 0x48e2ab
  return 0;
}

// 0x0048dcc0 FUN_0048dcc0 (AssistCrest step helper for 0x0048dc70)
// Disassembly: 0x0048dcc0..0x0048df36
static void cl_fx_assist_crest_step_0048dcc0(CLFxRawTask* task) {
  uint8_t* w = static_cast<uint8_t*>(task->work.get());
  if (!w) {
    task->state = 2U;
    return;
  }
  if (CL_GLOBAL_VAR(uint32_t, g_GameUpdatePhase, 0x00acad58) != 0U) return; // 0x48dcd7
  if (menu_slot_u8(0x00ad63ecU)[0] != 0U) return; // 0x48dcdf
  uint8_t* act = static_cast<uint8_t*>(CL_Handle_Resolve(rd_u32(w, 0U)));
  wr_u32(w, 0x04U, cl_ptr32_encode(act));
  if (act != nullptr) {
    const uint8_t* bone = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x2f8U));
    if (bone) {
      std::memcpy(w + 0x30U, bone + 0xf0U, 16U);
    }
    const int16_t mode = static_cast<int16_t>(rd_u16(w, 0x24U));
    const float kYOff[4] = { 10.0f, 7.0f, 10.0f, 10.0f };
    const float one = 1.0f;
    std::memcpy(w + 0x3cU, &one, 4U);
    const float yval = rd_f32(act, 0x754U) - kYOff[mode & 3];
    std::memcpy(w + 0x34U, &yval, 4U);
    if (mode == 2 || mode == 3) {
      wr_u32(w, 0U, 0U); // 0x48dd6b
    }
  }
  int16_t timer = static_cast<int16_t>(rd_u16(w, 0x20U));
  if (timer != 0) { // 0x48dd71
    --timer;
    wr_u16(w, 0x20U, static_cast<uint16_t>(timer));
    if (timer <= 0) { // 0x48dd7e: jg 0x48dd8b
      task->state = 2U; // 0x48dd80
      return;
    }
  } else {
    float vel = rd_f32(w, 0x18U) + 0.00174532935f; // 0x5918a8
    if (vel > 0.052359879f) vel = 0.052359879f;   // 0x591520
    std::memcpy(w + 0x18U, &vel, 4U);
    float ang = rd_f32(w, 0x0cU) + vel;
    std::memcpy(w + 0x0cU, &ang, 4U);
    if (ang >= 0.52359879f) { // 0x594484
      float a10 = rd_f32(w, 0x10U) + 0.52359879f;
      CL_WrapAnglePi(&a10);
      std::memcpy(w + 0x10U, &a10, 4U);
      const float neg_v = -0.00872664619f; // 0xbc0efa35
      std::memcpy(w + 0x18U, &neg_v, 4U);
      if (w[0x1dU] == 0U) {
        float a14 = rd_f32(w, 0x14U) + 0.52359879f;
        CL_WrapAnglePi(&a14);
        std::memcpy(w + 0x14U, &a14, 4U);
      }
      wr_u32(w, 0x0cU, 0U);
      if (w[0x1cU] != 0U) {
        w[0x1cU] = static_cast<uint8_t>(w[0x1cU] - 1U);
        w[0x1dU] = (w[0x1dU] != 0U) ? static_cast<uint8_t>(w[0x1dU] - 1U)
                                    : static_cast<uint8_t>(w[0x1eU] - 1U);
      } else {
        wr_u16(w, 0x20U, 0x0cU); // 0x48de66
        wr_u32(w, 0U, 0U);
      }
    }
    wr_u16(w, 0x22U, static_cast<uint16_t>(rd_u16(w, 0x22U) + 1U));
  }
}

// 0x0048dc70 FUN_0048dc70 (AssistCrest task tick)
// Disassembly: 0x0048dc70..0x0048dcae
static void CL_CDECL tick_assist_crest_0048dc70(CLFxRawTask* task) {
  switch (task->state) {
    case 0U:
      if (cl_fx_assist_crest_init_0048e1c0(task) == 0) {
        cl_fx_assist_crest_step_0048dcc0(task);
      }
      break;
    case 1U:
      cl_fx_assist_crest_step_0048dcc0(task);
      break;
    case 2U:
      task->state = 3U; // 0x48dc9e
      break;
    case 3U:
      CL_FxTask_FreeRaw(task); // 0x48dca5
      break;
    default:
      break;
  }
}

// 0x0048dbb0 FUN_0048dbb0 (CL_Fx_SpawnAssistCrest)
// @verified: emu_ab
// @vita: yes
extern "C" void* CL_CDECL CL_Fx_SpawnAssistCrest(uint32_t* actor_ptr, uint32_t mode) {
  CLFxRawTask* t = static_cast<CLFxRawTask*>(CL_FxTask_AllocRaw(-1, 0, 0x23U));
  if (!t) return nullptr; // 0x48dbc2: test %edi,%edi; je 0x48dbf4
  t->tick_fn = tick_assist_crest_0048dc70;       // 0x48dbca: mov dword ptr [edi], 0x48dc70
  t->cleanup_fn = fx_cleanup_free_work2_004938a0; // 0x48dbd0: mov dword ptr [edi+4], 0x4938a0
  uint8_t* w = static_cast<uint8_t*>(CL_VfsPool_Alloc(0x50U, 2));
  t->work = w;
  if (!w) { // 0x48dbe1: test %esi,%esi; jne 0x48dbf9
    CL_FxTask_FreeRaw(t);
    return nullptr;
  }
  const uint32_t actor_id = *actor_ptr;
  std::memcpy(w, &actor_id, 4U);
  uint32_t se_idx = 0x26U;
  bool play_se = true;
  switch (mode) {
    case 0:
      w[0x1c] = 0U;
      se_idx = 0x20U;
      break;
    case 1: {
      const int16_t m16 = static_cast<int16_t>(mode);
      std::memcpy(w + 0x24U, &m16, 2U);
      w[0x1c] = 1U;
      w[0x1e] = 2U;
      return t;
    }
    case 2:
      w[0x1c] = 3U;
      break;
    case 3:
      w[0x1c] = 0U;
      break;
    default:
      play_se = false;
      break;
  }
  if (play_se) {
    CL_Sound_PlayActorCatSe(
        8U, static_cast<int32_t>(se_idx),
        reinterpret_cast<const float*>(reinterpret_cast<uint8_t*>(actor_ptr) + 0x750U),
        actor_ptr);
  }
  const int16_t m16 = static_cast<int16_t>(mode);
  std::memcpy(w + 0x24U, &m16, 2U);
  w[0x1e] = 2U;
  return t;
}

extern "C" void CL_CDECL CL_Unk004b6990(void* obj);
extern "C" void CL_CDECL CL_FxTask_StepRefractBeam(void* task_ptr);

// 0x004b6940 FUN_004b6940 (SlashShockwave task tick)
// Disassembly: 0x004b6940..0x004b697e
static void CL_CDECL tick_slash_shockwave_004b6940(CLFxRawTask* task) {
  switch (task->state) {
    case 0U:
      if (CL_GLOBAL_VAR(uint32_t, g_GameUpdatePhase, 0x00acad58) == 2U) { // 0x4b6955
        CL_Unk004b6990(task); // 0x4b695f
      }
      break;
    case 1U:
      CL_FxTask_StepRefractBeam(task); // 0x4b6969
      break;
    case 2U:
      task->state = 3U; // 0x4b6972
      break;
    case 3U:
      CL_FxTask_FreeRaw(task); // 0x4b6978
      break;
    default:
      break;
  }
}

// 0x004b68d0 FUN_004b68d0 (CL_Fx_SpawnSlashShockwave)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Fx_SpawnSlashShockwave(uint32_t* actor_ptr, uint32_t dur) {
  CLFxRawTask* t = static_cast<CLFxRawTask*>(CL_FxTask_AllocRaw(-1, 1, 0x29U));
  if (!t) return 0U; // 0x4b68e1: test %esi,%esi; jne 0x4b68e7
  uint8_t* w = static_cast<uint8_t*>(CL_VfsPool_Alloc(0x2cU, 2));
  t->work = w;
  if (!w) { // 0x4b68f9: test %eax,%eax; jne 0x4b690a
    CL_FxTask_FreeRaw(t);
    return 0U;
  }
  t->tick_fn = tick_slash_shockwave_004b6940;    // 0x4b690e: mov dword ptr [esi], 0x4b6940
  t->cleanup_fn = fx_cleanup_free_work2_004938a0; // 0x4b6914: mov dword ptr [esi+4], 0x4938a0
  std::memcpy(&t->actor_id, actor_ptr, 4U);
  std::memcpy(w + 0x24U, &dur, 4U);
  return 1U;
}

// 0x004a5dd0 FUN_004a5dd0 (CL_Fx_SpawnFinisherWave)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Fx_SpawnFinisherWave(uint32_t actor_id) {
  uint8_t* act = static_cast<uint8_t*>(CL_Handle_Resolve(actor_id));
  if (!act) return; // 0x4a5de2: test %ebp,%ebp; je 0x4a5ede
  CLFxRawTask* t = static_cast<CLFxRawTask*>(CL_FxTask_AllocRaw(-1, 1, 0x41U));
  if (!t) return; // 0x4a5dfa: test %esi,%esi; je 0x4a5ede
  t->tick_fn.h = cl_ptr32_encode(reinterpret_cast<const void*>(CL_Unk004a5ef0));
  t->cleanup_fn = fx_cleanup_free_work2_004938a0;
  uint8_t* w = static_cast<uint8_t*>(CL_VfsPool_Alloc(0xefcU, 2));
  t->work = w;
  if (!w) { // 0x4a5e22: test %eax,%eax; jne 0x4a5e39
    CL_FxTask_FreeRaw(t);
    return;
  }
  std::memcpy(w, &actor_id, 4U);
  std::memcpy(w + 0xc18U, act + 0x1ae0U, 0xb9U * 4U);
  const uint8_t sub_cnt = act[0x71c];
  for (int32_t i = 0; i < static_cast<int32_t>(sub_cnt); ++i) {
    uint32_t sub_ptr32 = 0U;
    std::memcpy(&sub_ptr32, act + 0x2e4U + static_cast<size_t>(i) * 4U, 4U);
    uint8_t* sub_act = cl_ptr32_decode<uint8_t>(sub_ptr32);
    if (sub_act) {
      sub_act[0x1d6] = static_cast<uint8_t>(i + 2);
      CL_Mat4_Copy(w + 0x98U + static_cast<size_t>(i) * 0x40U, sub_act + 0xc0U);
    }
  }
  CL_Mat4_Copy(w + 0x18U, act + 0x7f0U);
  CL_Mat4_Copy(w + 0x58U, act + 0x11c0U);
  act[0x906] = 0U;
  act[0x12d6] = 1U;
  const uint16_t u18 = 0x18U;
  const uint16_t u10 = 0x10U;
  std::memcpy(w + 0x10U, &u18, 2U);
  std::memcpy(w + 0x12U, &u10, 2U);
}

// 0x004882e0 FUN_004882e0 (CL_FxBlur_SetTimeSlow)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_FxBlur_SetTimeSlow(int16_t param) {
  uint8_t* bp = CL_GLOBAL_PTR(uint8_t, g_FxBlurParams_0069d270, 0x0069d270);
  if (bp[1] == 5U) {
    std::memcpy(bp + 4U, &param, 2U);
    return;
  }
  CL_GLOBAL_VAR(uint32_t, g_FxBlurActive_0079e0a4, 0x0079e0a4) = 1U;
  bp[0] = (bp[1] != 0U) ? 1U : 0U;
  bp[1] = 5U;
  std::memcpy(bp + 4U, &param, 2U);
  const uint16_t v48 = 0x48U;
  const uint16_t v0 = 0U;
  std::memcpy(bp + 6U, &v48, 2U);
  std::memcpy(bp + 8U, &v0, 2U);
}

// 0x00488770 FUN_00488770 (CL_FxBlur_ClearTimeSlow)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_FxBlur_ClearTimeSlow(void) {
  CL_GLOBAL_VAR(uint32_t, g_FxBlurActive_0079e0a4, 0x0079e0a4) = 0U;
  uint8_t* bp = CL_GLOBAL_PTR(uint8_t, g_FxBlurParams_0069d270, 0x0069d270);
  bp[1] = 0U;
}

// 0x004a0800 FUN_004a0800 (CL_Fx_SpawnLegionAura)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Fx_SpawnLegionAura(uint32_t* actor_ptr) {
  static const uint32_t kAuraTbl_005d4708[11][48] = {
    {0x0000000fU, 0x00000018U, 0x3e99999aU, 0x00000000U, 0x00000000U, 0x00000000U, 0x3f000000U, 0x3f99999aU, 0x00000000U, 0x40800000U, 0x3e99999aU, 0x3ecccccdU, 0x00000011U, 0x00000018U, 0x3e99999aU, 0x00000000U, 0x00000000U, 0x00000000U, 0x3f000000U, 0x3f99999aU, 0x00000000U, 0x40800000U, 0x3e99999aU, 0x3ecccccdU, 0xffffffffU, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x3f800000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x3f800000U, 0xffffffffU, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x3f800000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x3f800000U},
    {0x0000000cU, 0x00000018U, 0x3e99999aU, 0x00000000U, 0x00000000U, 0x3f800000U, 0x3e99999aU, 0x3fa66666U, 0x00000000U, 0x40b00000U, 0x3e4ccccdU, 0x3ecccccdU, 0x0000000eU, 0x00000018U, 0x3e99999aU, 0x00000000U, 0x00000000U, 0x3f800000U, 0x3e99999aU, 0x3fa66666U, 0x00000000U, 0x40b00000U, 0x3e4ccccdU, 0x3ecccccdU, 0xffffffffU, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x3f800000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x3f800000U, 0xffffffffU, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x3f800000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x3f800000U},
    {0x0000000bU, 0x00000012U, 0x3e4ccccdU, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x3f19999aU, 0x00000000U, 0x40000000U, 0x00000000U, 0x3f000000U, 0x0000000aU, 0x00000012U, 0x3e4ccccdU, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x3f4ccccdU, 0x00000000U, 0x40200000U, 0x00000000U, 0x3f333333U, 0x00000009U, 0x00000010U, 0x3e4ccccdU, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x3f4ccccdU, 0x00000000U, 0x40200000U, 0x00000000U, 0x3f4ccccdU, 0x00000008U, 0x00000010U, 0x3e99999aU, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x3f19999aU, 0x00000000U, 0x40200000U, 0x00000000U, 0x3e99999aU},
    {0x0000000fU, 0x00000010U, 0x3ecccccdU, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x3f800000U, 0x00000000U, 0x40a00000U, 0x40a00000U, 0x3f800000U, 0x00000011U, 0x00000010U, 0x3ecccccdU, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x3f800000U, 0x00000000U, 0x40a00000U, 0x00000000U, 0x3f800000U, 0xffffffffU, 0x00000010U, 0x3f800000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x3f800000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x3f800000U, 0xffffffffU, 0x00000010U, 0x3f800000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x3f800000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x3f800000U},
    {0x00000009U, 0x00000020U, 0x3ecccccdU, 0x00000000U, 0x00000000U, 0x40800000U, 0xc0b00000U, 0x3f800000U, 0x00000000U, 0x41000000U, 0xc11ccccdU, 0x3ecccccdU, 0xffffffffU, 0x00000000U, 0x3ecccccdU, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x3f800000U, 0x00000000U, 0x40a00000U, 0x00000000U, 0x3ecccccdU, 0xffffffffU, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x3f800000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x3f800000U, 0xffffffffU, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x3f800000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x3f800000U},
    {0x0000000fU, 0x00000010U, 0x3ecccccdU, 0x00000000U, 0x00000000U, 0x3fa66666U, 0x3f000000U, 0x3f666666U, 0x00000000U, 0x40733333U, 0x3ecccccdU, 0x3e99999aU, 0x0000000dU, 0x00000010U, 0x3ecccccdU, 0x00000000U, 0x00000000U, 0x3fa66666U, 0x3f000000U, 0x3f666666U, 0x00000000U, 0x40733333U, 0x3ecccccdU, 0x3e99999aU, 0xffffffffU, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x3f800000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x3f800000U, 0xffffffffU, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x3f800000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x3f800000U},
    {0x0000000aU, 0x00000010U, 0x3ecccccdU, 0x00000000U, 0x00000000U, 0x00000000U, 0x3f000000U, 0x3f666666U, 0x00000000U, 0x40000000U, 0x3f000000U, 0x3e99999aU, 0x0000000cU, 0x00000010U, 0x3ecccccdU, 0x00000000U, 0x00000000U, 0x00000000U, 0x3f000000U, 0x3f666666U, 0x00000000U, 0x40000000U, 0x3f000000U, 0x3e99999aU, 0xffffffffU, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x3f800000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x3f800000U, 0xffffffffU, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x3f800000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x3f800000U},
    {0x00000006U, 0x00000010U, 0x3ecccccdU, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x3f000000U, 0x00000000U, 0x40000000U, 0x00000000U, 0x3ecccccdU, 0x00000007U, 0x0000000eU, 0x3e99999aU, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x3ecccccdU, 0x00000000U, 0x40000000U, 0x00000000U, 0x3e4ccccdU, 0x00000008U, 0x0000000cU, 0x3e4ccccdU, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x3dcccccdU, 0x00000000U, 0x40000000U, 0x00000000U, 0x3dcccccdU, 0xffffffffU, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x3f800000U},
    {0x0000000dU, 0x0000000eU, 0x3e4ccccdU, 0x00000000U, 0x00000000U, 0x3f800000U, 0x00000000U, 0x3f4ccccdU, 0x00000000U, 0x40266666U, 0x00000000U, 0x3f333333U, 0x0000000eU, 0x00000010U, 0x3e4ccccdU, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x3f333333U, 0x00000000U, 0x40266666U, 0x00000000U, 0x3f333333U, 0x0000000fU, 0x00000012U, 0x3dcccccdU, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x3f333333U, 0x00000000U, 0x40400000U, 0x00000000U, 0x3f333333U, 0x00000010U, 0x00000010U, 0x3e4ccccdU, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x3f19999aU, 0x00000000U, 0x400ccccdU, 0x00000000U, 0x3ecccccdU},
    {0x0000000cU, 0x00000018U, 0x3ecccccdU, 0x00000000U, 0x00000000U, 0x3f800000U, 0xbf4ccccdU, 0x3fe66666U, 0x00000000U, 0x40900000U, 0xbfd9999aU, 0x3fd9999aU, 0x0000000dU, 0x00000014U, 0x3e99999aU, 0x00000000U, 0x00000000U, 0x00000000U, 0xbf000000U, 0x3fd9999aU, 0x00000000U, 0x40a00000U, 0x40000000U, 0x3ecccccdU, 0xffffffffU, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x3f800000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x3f800000U, 0xffffffffU, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x3f800000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x3f800000U},
    {0x0000000fU, 0x0000001cU, 0x3e99999aU, 0x00000000U, 0x3f000000U, 0x3fc00000U, 0x3fb33333U, 0x3ff33333U, 0x00000000U, 0x41080000U, 0x3f000000U, 0x3f333333U, 0x00000011U, 0x0000001cU, 0x3e99999aU, 0x00000000U, 0xbf000000U, 0x3fc00000U, 0x3fb33333U, 0x3ff33333U, 0x00000000U, 0x41080000U, 0x3f000000U, 0x3f333333U, 0xffffffffU, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x3f800000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x3f800000U, 0xffffffffU, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x3f800000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x3f800000U},
  };
  static const uint32_t kAuraTbl_005d4f48[48] = {
    0x00000001U, 0x00000014U, 0x3e99999aU, 0x00000000U, 0x00000000U, 0x40200000U, 0xbe4ccccdU, 0x3f99999aU, 0x00000000U, 0x40e00000U, 0xbe4ccccdU, 0x3ecccccdU, 0xffffffffU, 0x0000001cU, 0x3e99999aU, 0x00000000U, 0xbf000000U, 0x3fc00000U, 0x3fb33333U, 0x3ff33333U, 0x00000000U, 0x41080000U, 0x3f000000U, 0x3f333333U, 0xffffffffU, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x3f800000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x3f800000U, 0xffffffffU, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x3f800000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x3f800000U
  };
  CLFxRawTask* t = static_cast<CLFxRawTask*>(CL_FxTask_AllocRaw(-1, 0, 0x26U));
  if (!t) return; // 0x4a0812: test %esi,%esi; je 0x4a099a
  t->tick_fn.h = cl_ptr32_encode(reinterpret_cast<const void*>(CL_Fx_TickAuraTask004a09a0));
  t->cleanup_fn = fx_cleanup_free_work2_004938a0;
  uint8_t* w = static_cast<uint8_t*>(CL_VfsPool_Alloc(0x2640U, 2));
  t->work = w;
  if (!w) { // 0x4a083c: test %eax,%eax; je 0x4a0991
    CL_FxTask_FreeRaw(t);
    return;
  }
  const uint32_t act_h = cl_ptr32_encode(actor_ptr);
  std::memcpy(w, &act_h, 4U);
  std::memcpy(w + 4U, actor_ptr, 4U);
  uint8_t* act = reinterpret_cast<uint8_t*>(actor_ptr);
  act[0x1e46] |= 0x10U;
  const uint16_t slot = rd_u16(act, 0x1ceU);
  if (slot >= 0x20U && slot <= 0x2aU) {
    const size_t idx = static_cast<size_t>(slot - 0x20U);
    std::memcpy(w + 0x0060U, &kAuraTbl_005d4708[idx][0],  48U);
    std::memcpy(w + 0x08d0U, &kAuraTbl_005d4708[idx][12], 48U);
    std::memcpy(w + 0x1140U, &kAuraTbl_005d4708[idx][24], 48U);
    std::memcpy(w + 0x19b0U, &kAuraTbl_005d4708[idx][36], 48U);
    const uint16_t k2 = 2U;
    std::memcpy(w + 0x12U, &k2, 2U);
    const uint8_t b = (*menu_slot_u8(0x00ad2e91U) == 0U) ? 0U : (*menu_slot_u8(0x00ad2e9bU) & 1U);
    w[10] = b;
    w[11] = b;
    return;
  }
  if (slot > 0x5fU) {
    std::memcpy(w + 0x0060U, &kAuraTbl_005d4f48[0],  48U);
    std::memcpy(w + 0x08d0U, &kAuraTbl_005d4f48[12], 48U);
    std::memcpy(w + 0x1140U, &kAuraTbl_005d4f48[24], 48U);
    std::memcpy(w + 0x19b0U, &kAuraTbl_005d4f48[36], 48U);
    w[10] = 1U;
    w[11] = 1U;
    return;
  }
  CL_FxTask_FreeRaw(t);
}

// 0x004a4f30 FUN_004a4f30 (CL_Fx_SpawnAssistFx)
// @verified: emu_ab
// @vita: yes
extern "C" void* CL_CDECL CL_Fx_SpawnAssistFx(uint32_t* actor_ptr) {
  CLFxRawTask* t = static_cast<CLFxRawTask*>(CL_FxTask_AllocRaw(-1, 1, 0xf1U));
  if (!t) return nullptr; // 0x4a4f44: test %esi,%esi; je 0x4a4f77
  t->tick_fn.h = cl_ptr32_encode(reinterpret_cast<const void*>(CL_Unk004a4fa0));
  t->cleanup_fn = fx_cleanup_free_work2_004938a0;
  uint8_t* w = static_cast<uint8_t*>(CL_VfsPool_Alloc(0x1310U, 2));
  t->work = w;
  if (!w) { // 0x4a4f6a: test %eax,%eax; jne 0x4a4f7b
    CL_FxTask_FreeRaw(t);
    return nullptr;
  }
  t->actor_id = *actor_ptr;
  const uint32_t act_h = cl_ptr32_encode(actor_ptr);
  std::memcpy(reinterpret_cast<uint8_t*>(t) + 0xd4U, &act_h, 4U);
  return t;
}

// 0x004f7fe0 FUN_004f7fe0 (CL_Actor_ResetOrbBuf)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Actor_ResetOrbBuf(uint32_t* buf) {
  const float neg1024 = -1024.0f;
  std::memcpy(&buf[0], &neg1024, 4U);
  std::memcpy(&buf[1], &neg1024, 4U);
  std::memcpy(&buf[2], &neg1024, 4U);
  buf[4] = 0U;
  buf[5] = 0U;
  buf[6] = 0U;
  buf[7] = 0U;
  uint8_t* b = reinterpret_cast<uint8_t*>(buf);
  b[0x0d] = 4U;
  b[0x0c] = 0U;
  b[0x0e] = 0U;
  b[0x0f] = 0U;
}

// 0x004f8060 FUN_004f8060 (CL_Actor_SetOrbVec)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Actor_SetOrbVec(uint32_t* buf, const uint32_t* v3, float val, int32_t idx) {
  buf[0] = v3[0];
  buf[1] = v3[1];
  buf[2] = v3[2];
  std::memcpy(&buf[7], &val, 4U);
  uint8_t* b = reinterpret_cast<uint8_t*>(buf);
  b[0x0d] = 3U;
  buf[4] = 0U;
  buf[5] = 0U;
  buf[6] = 0U;
  if (idx >= 0) b[0x0c] = static_cast<uint8_t>(idx);
  b[0x0e] = 0U;
  b[0x0f] = 0U;
}

// 0x004f7b70 FUN_004f7b70 (CL_Actor_GetTargetBoneVec)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Actor_GetTargetBoneVec(void* actor_obj, uint32_t* out2, int32_t bone_idx) {
  uint8_t* act = static_cast<uint8_t*>(actor_obj);
  if (!act || !out2 || bone_idx < 0 || bone_idx >= static_cast<int32_t>(act[0x71c])) { // 0x4f7b88: test %ecx,%ecx; je 0x4f7bb8
    return 0U;
  }
  uint8_t* bone = cl_ptr32_decode<uint8_t>(rd_u32(act, 0x2e4U + static_cast<size_t>(bone_idx) * 4U));
  out2[0] = 0U;
  out2[1] = bone ? cl_ptr32_encode(bone + 0x10U) : 0U;
  if (bone && rd_u32(bone, 0x6e0U) != 0U) {
    if ((bone[0x1d4] & 0x80U) != 0U) {
      uint8_t* parent = cl_ptr32_decode<uint8_t>(rd_u32(bone, 0x1d8U));
      if (parent && rd_u32(parent, 0x6e0U) != 0U) {
        out2[0] = cl_ptr32_encode(parent + 0x10U);
      }
    }
    return 1U;
  }
  out2[1] = 0U;
  return 0U;
}

// 0x004dc100 FUN_004dc100 (CL_Proj_GetOrbitRibbonHitYaw004dc100)
// @verified: emu_ab
// @vita: yes
extern "C" float CL_CDECL CL_Proj_GetOrbitRibbonHitYaw004dc100(const void* proj_v) {
  const uint8_t* p = static_cast<const uint8_t*>(proj_v);
  float vx = 0.0f, vz = 0.0f;
  std::memcpy(&vx, p + 0x528U, 4U);
  std::memcpy(&vz, p + 0x530U, 4U);
  return std::atan2f(vx * -1.0f, vz * -1.0f);
}

// 0x004dbf10 FUN_004dbf10 (CL_Fx_SpawnThanatosLaser)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Fx_SpawnThanatosLaser(
    uint32_t* owner_ptr, uint32_t p2, float p3, float p4, float p5, float p6, int32_t p7, int32_t p8) {
  static const uint32_t kLaserHit_005974c8[4][2] = {
    {0U, 0x010000acU}, {0U, 0x010000adU}, {0U, 0x010000aeU}, {0U, 0x010000afU}
  };
  static const int32_t kLaserAlgIdx_005976f8[4] = {44, 45, 46, 47};
  uint8_t* owner = reinterpret_cast<uint8_t*>(owner_ptr);
  uint8_t* proj = static_cast<uint8_t*>(
      CL_Actor_AllocProjectile(*owner_ptr, owner[0x20], 0x3b0, 0, 0U));
  if (!proj) return 0U; // 0x4dbf35: test %esi,%esi; jne 0x4dbf3f
  const uint32_t cb_1c4 = cl_ptr32_encode(reinterpret_cast<const void*>(CL_Proj_MainOrbitRibbon));
  const uint32_t cb_1e8 = cl_ptr32_encode(reinterpret_cast<const void*>(CL_Proj_StepOrbitRibbon));
  const uint32_t cb_1e4 = cl_ptr32_encode(reinterpret_cast<const void*>(CL_Proj_GetOrbitRibbonHitYaw004dc100));
  std::memcpy(proj + 0x1c4U, &cb_1c4, 4U);
  std::memcpy(proj + 0x1e8U, &cb_1e8, 4U);
  proj[0x1d8] = 0U;
  std::memcpy(proj + 0x1e4U, &cb_1e4, 4U);
  const size_t li = static_cast<size_t>(p8 & 3);
  uint32_t hb[2] = { kLaserHit_005974c8[li][0], kLaserHit_005974c8[li][1] };
  CL_Actor_ResetOrbBuf(reinterpret_cast<uint32_t*>(proj + 0x57cU));
  const uint32_t zpos[4] = {0U, 0U, 0U, 0x3f800000U};
  CL_Actor_SetOrbVec(reinterpret_cast<uint32_t*>(proj + 0x57cU), zpos, 3.0f, 0);
  hb[0] = cl_ptr32_encode(proj + 0x57cU);
  std::memcpy(proj + 0x59cU, hb, 8U);
  CL_Actor_ResetCombatFlags(proj, owner[0x20]);
  CL_Hitbox_EnableAtkSlot(proj, reinterpret_cast<const uint32_t*>(proj + 0x59cU), 1, 0);
  std::memcpy(proj + 0x192U, owner + 0x192U, 2U);
  std::memcpy(proj + 0x198U, owner + 0x198U, 4U);
  std::memcpy(proj + 0x568U, owner_ptr, 4U);
  std::memcpy(proj + 0x50cU, &p2, 4U);
  std::memcpy(proj + 0x510U, &p7, 4U);
  uint32_t p00_h = 0U;
  std::memcpy(&p00_h, menu_slot_u8(0x00ad62b8U), 4U);
  uint8_t* p00 = cl_ptr32_decode<uint8_t>(p00_h);
  uint32_t atk_stat = 0U;
  if (p00) {
    uint8_t* tbl = cl_ptr32_decode<uint8_t>(rd_u32(p00, 0x20U));
    if (tbl) atk_stat = static_cast<uint32_t>(rd_u16(tbl, static_cast<size_t>(kLaserAlgIdx_005976f8[li]) * 8U));
  }
  std::memcpy(proj + 0x514U, &atk_stat, 4U);
  std::memcpy(proj + 0x558U, &p3, 4U);
  std::memcpy(proj + 0x55cU, &p4, 4U);
  std::memcpy(proj + 0x560U, &p5, 4U);
  std::memcpy(proj + 0x564U, &p6, 4U);
  const float f01 = 0.1f;
  const float f300 = 300.0f;
  std::memcpy(proj + 0x54cU, &f01, 4U);
  std::memcpy(proj + 0x550U, &p8, 4U);
  std::memcpy(proj + 0x548U, &f300, 4U);
  const int32_t n_b = static_cast<int32_t>(owner[0x71c]) - 3;
  int32_t b_idx = CL_Fx_RandMod(n_b) + 2;
  std::memcpy(proj + 0x574U, &b_idx, 4U);
  for (int32_t tries = 0; tries < 1; ++tries) {
    uint32_t bone_out[2] = {};
    if (CL_Actor_GetTargetBoneVec(owner, bone_out, b_idx) != 0U) break;
    b_idx = CL_Fx_RandMod(n_b) + 2;
    std::memcpy(proj + 0x574U, &b_idx, 4U);
  }
  const uint32_t z32 = 0U;
  const uint16_t z16 = 0U;
  std::memcpy(proj + 0x56cU, &z32, 4U);
  std::memcpy(proj + 0x578U, &z16, 2U);
  return 1U;
}

// 0x00491910 FUN_00491910 (CL_Fx_SpawnForceCommandWave)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Fx_SpawnForceCommandWave(void* actor_obj) {
  CLFxRawTask* task = static_cast<CLFxRawTask*>(CL_FxTask_AllocRaw(-1, 0, 0x24U));
  if (!task) return; // 0x491922: test %edi,%edi; je 0x4919ad
  task->tick_fn.h = cl_ptr32_encode(reinterpret_cast<const void*>(CL_Fx_TaskTick004919b0));
  task->cleanup_fn = fx_cleanup_free_work2_004938a0;
  uint8_t* work = static_cast<uint8_t*>(CL_VfsPool_Alloc(0x20U, 2));
  task->work = work;
  if (!work) { // 0x491945: test %esi,%esi; jne 0x49195b
    CL_FxTask_FreeRaw(task);
    return;
  }
  extern void CL_CDECL CL_Camera_GetLockOnAimPos(float* out4, void* actor);
  CL_Camera_GetLockOnAimPos(reinterpret_cast<float*>(work + 0x10U), actor_obj);
  work[1] = 0x12U;
  work[0] = 0x12U;
  const float scale_f = 0.7f;
  std::memcpy(work + 4U, &scale_f, 4U);
  work[2] = static_cast<uint8_t>(*menu_slot_u8(0x00ad2e9bU) & 1U);
  uint64_t& clk = CL_GLOBAL_VAR(uint64_t, g_FxFrameClock64_00935448, 0x00935448);
  ++clk;
  const uint32_t lo = static_cast<uint32_t>(clk & 0xffffffffULL);
  const uint32_t hi = static_cast<uint32_t>(clk >> 32U);
  std::memcpy(work + 8U, &lo, 4U);
  std::memcpy(work + 0x0cU, &hi, 4U);
}

// 0x0049c080 FUN_0049c080 (CL_Fx_SpawnSummonRing)
// @verified: emu_ab
// @vita: yes
extern "C" void* CL_CDECL CL_Fx_SpawnSummonRing(void* actor_obj) {
  CLFxRawTask* task = static_cast<CLFxRawTask*>(CL_FxTask_AllocRaw(-1, 0, 0x25U));
  if (!task) return nullptr; // 0x49c091: test %esi,%esi; je 0x49c0c4
  task->tick_fn.h = cl_ptr32_encode(reinterpret_cast<const void*>(CL_Fx_TaskUpdateLightningNova0049c110));
  task->cleanup_fn = fx_cleanup_free_work2_004938a0;
  void* work = CL_VfsPool_Alloc(0x4bcU, 2);
  task->work = work;
  if (!work) { // 0x49c0b7: test %eax,%eax; jne 0x49c0c8
    CL_FxTask_FreeRaw(task);
    return nullptr;
  }
  const uint8_t* act = static_cast<const uint8_t*>(actor_obj);
  const float yaw = rd_f32(act, 0x1dd4U);
  task->pos[0] = std::sin(yaw) * -10.0f + rd_f32(act, 0x750U);
  task->pos[1] = rd_f32(act, 0x754U);
  task->pos[2] = std::cos(yaw) * -10.0f + rd_f32(act, 0x758U);
  task->pos[3] = 1.0f;
  return task;
}

// 0x00496ab0 FUN_00496ab0 (CL_Fx_SpawnE047Portal)
// @verified: emu_ab
// @vita: yes
extern "C" void* CL_CDECL CL_Fx_SpawnE047Portal(const float* pos4, void* owner_actor) {
  CLFxRawTask* task = static_cast<CLFxRawTask*>(CL_FxTask_AllocRaw(-1, 1, 0x31U));
  if (task != nullptr) { // 0x496ac4: cmp %edi,%esi; je 0x496af7
    task->tick_fn.h = cl_ptr32_encode(reinterpret_cast<const void*>(CL_Fx_TaskUpdateLightningBurst00496b70));
    task->cleanup_fn = fx_cleanup_free_work2_004938a0;
    uint32_t* work = reinterpret_cast<uint32_t*>(CL_VfsPool_Alloc(0x4c8U, 2));
    task->work = work;
    if (work != nullptr) { // 0x496ae4: cmp %edi,%eax; jne 0x496afc
      wr_u16(work, 0x49cU, 0xffffU);  // 0x00496b01: mov word ptr [eax + 0x49c], 0xffff
      work[0x131] = 0U;
      task->pos[0] = pos4[0];
      task->pos[1] = pos4[1];
      task->pos[2] = pos4[2];
      task->pos[3] = 1.0f;
      if (owner_actor == nullptr) { // 0x496b2f: cmp %edi,%edx; je 0x496b60
        task->actor_id = 0U;
      } else {
        uint8_t* act = static_cast<uint8_t*>(owner_actor);
        work[0] = rd_u32(act, 0U);
        uint16_t flags = rd_u16(act, 0x1e46U);
        if ((flags & 0x10U) == 0U) {
          flags = static_cast<uint16_t>(flags | 0x10U);
          std::memcpy(act + 0x1e46U, &flags, 2U);
          work[2] = 1U;
          return task;
        }
      }
      work[2] = 0U;
      return task;
    }
    CL_FxTask_FreeRaw(task);
  }
  return nullptr;
}

} // namespace cl_decomp
