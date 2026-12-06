#include "cl_types.h"
#include "cl_globals.h"
#include "cl_platform.h"
#include "d3d8_shim.h"
#include "cl_trainer.h"
#include "cl_vita_gfx_defaults.h"
#include "vita_cpu_placement.h"
#include "audio/dsound_vita.h"
#include <psp2/ctrl.h>
#include <psp2/io/fcntl.h>
#include <psp2/kernel/clib.h>
#include <psp2/kernel/processmgr.h>
#include <psp2/kernel/sysmem.h>
#include <psp2/power.h>
#include <psp2/touch.h>
#ifdef CL_VITA3K_SOAK_TEST
#include <vitaGL.h>
#endif
#include <malloc.h>
#include <math.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <vector>

extern "C" void* __wrap_memcpy(void* dest, const void* src, size_t n) {
  return sceClibMemcpy(dest, src, n);
}
extern "C" void* __wrap_memmove(void* dest, const void* src, size_t n) {
  return sceClibMemmove(dest, src, n);
}
extern "C" void* __wrap_memset(void* s, int c, size_t n) {
  return sceClibMemset(s, c, n);
}

namespace cl_decomp {
extern "C" void     CL_THISCALL MT_MAIN_FRAMEWORK_ResetFlags(void* self);
extern "C" int32_t  CL_STDCALL  CL_WinMain(void* hInstance, void* hPrevInstance, char* lpCmdLine, int32_t nCmdShow);
extern "C" void     CL_CDECL    CL_D3D_InitShaders(void);
extern "C" uint32_t CL_CDECL    CL_Stage_LoadPacMeshes(void* stage_ptr, int32_t stage_idx);
extern "C" uint8_t  CL_CDECL    CL_Stage_LoadGcsAndInit(int32_t stage_idx);
extern "C" void     CL_CDECL    CL_Stage_ApplyGcsLightingFromBuf(const uint8_t* gcs_buf, uint32_t gcs_size);
extern "C" uint32_t CL_CDECL    CL_VfsGetFileSize(const char* path);
extern "C" int32_t  CL_CDECL    CL_VfsReadFile(const char* path, void* dst_buf);
extern "C" void     CL_CDECL    CL_Sound_InitSystem(void);
extern "C" void     CL_CDECL    CL_Movie_InitSystem(void);
extern "C" void     CL_CDECL    CL_Title_StopMovie(void);
extern "C" void     CL_CDECL    CL_ToggleFrameBufferIdx(void);
extern "C" void     CL_CDECL    CL_RotateRenderSlotIndices(void);
extern "C" uint32_t CL_CDECL    CL_ResetDrawQueuesBack(void);
extern "C" int32_t  CL_CDECL    CL_BeginFrameD3D(void);
extern "C" int32_t  CL_CDECL    CL_EndFrameD3D(void);
extern "C" uint32_t CL_THISCALL CL_SceneWrapper_Init(void* self);
extern "C" void     CL_CDECL    CL_D3D_ResetAllStates(void);
extern "C" void     CL_CDECL    CL_D3D_ClearBackBuffer(void);
extern "C" void     CL_CDECL    CL_ResetDrawLists(void);
extern "C" void     CL_CDECL    CL_Player_EnsureActorDescs(void);
extern "C" void     CL_CDECL    CL_Enemy_EnsureActorDescs(void);
extern "C" int32_t  CL_CDECL    CL_Cpc_BuildSkeletonNodes(uint32_t* bone_ptr32_arr, const void* skel_hdr);
extern "C" void     CL_CDECL    CL_Skeleton_ResetAll(uint32_t* skel_block);
extern "C" uint32_t CL_CDECL    CL_Cpc_SetMotionAndEval(void* actor_obj, uint32_t motion_id);
extern "C" void     CL_CDECL    CL_Cpc_AdvanceMotionBlend(void* actor_obj);
extern "C" void     CL_CDECL    CL_Actor_UpdateBoneMatrices(void* actor_obj);
extern "C" void     CL_CDECL    CL_Cloth_Init(void* actor_obj);
extern "C" void     CL_CDECL    CL_Cloth_Step(void* actor_obj);
extern "C" uint32_t CL_CDECL    CL_Cloth_RenderWrap(void* actor_tex_obj);
extern "C" uint32_t CL_CDECL    CL_SceneModel_AllocTemplate(void** out_obj, void* cpc_buf);
extern "C" uint32_t CL_CDECL    CL_SceneObj_AllocTyped(void** out_obj, void* arg, uint32_t kind, uint32_t elem_size, uint32_t elem_count);
extern "C" void*    CL_CDECL    CL_TexCache_FindOrCreateMem(const void* mem_ptr, uint32_t mem_size, uint32_t tag0, uint32_t tag1, uint32_t flags, uint32_t mip_param);
extern "C" void*    CL_CDECL    CL_TexObj_GetD3DTex(void* tex_entry);
extern "C" void     CL_CDECL    CL_Scene_ClearRenderFlags(void* scene_model);
extern "C" void     CL_CDECL    CL_Scene_RenderModel(void* scene_model);
extern "C" void     CL_CDECL    CL_Mat4_Identity(float* out);
extern "C" float*   CL_STDCALL  CL_Mat4_Mul(float* out, const float* a, const float* b);
extern "C" void     CL_CDECL    CL_Mat4_ApplyEulerYXZ(float* out, const float* in, const float* euler_xyz);
extern "C" uint32_t CL_CDECL    CL_MainGameInit(void);
extern "C" void     CL_CDECL    CL_MainGameShutdown(void);
extern "C" void     CL_CDECL    CL_NewGame_InitSaveParams(uint8_t char_id);
extern "C" void     CL_CDECL    CL_Combat_InitArenaState(void);
extern "C" uint32_t CL_CDECL    CL_Combat_LoadPhaseStep(void);
extern "C" void     CL_CDECL    CL_Combat_UpdateActive(void);
extern "C" void     CL_CDECL    CL_SelectRenderCmdPtr(void);
extern "C" void     CL_CDECL    CL_ClearDrawQueuesFront(void);
extern "C" void     CL_CDECL    CL_Stage_ClearRenderLists(int32_t mode);
extern "C" void     CL_CDECL    CL_ActorList_Reset(void);
extern "C" void     CL_CDECL    CL_Actors_SyncDesc6C(void);
extern "C" void     CL_CDECL    CL_Hud_LoadStageCockpitAndMinimap0040ee10(void);
extern "C" void     CL_CDECL    CL_Hud_Update0040efc0(void* player0);
extern "C" void     CL_CDECL    CL_Hud_Draw(void);
extern "C" void     CL_CDECL    CL_Hud_Shutdown(void);
extern "C" void     CL_CDECL    CL_GameMode_ResetWork(void);
extern "C" void     CL_CDECL    CL_Stage_ResultStep(void);
extern "C" void     CL_CDECL    CL_ItemIcon_Draw(int32_t item_id);
extern "C" void     CL_CDECL    CL_ItemIcon_Unload(void);
extern "C" void     CL_CDECL    CL_Stage_IntermissionStep(void);
extern "C" void     CL_CDECL    CL_Stage_BonusUnlockPrompt(void);
extern "C" void     CL_CDECL    CL_Stage_CreditsStep(void);
#ifdef CL_VITA3K_SOAK_TEST
extern "C" int32_t  CL_THISCALL CD3DApplication_Create(void* self, void* hInstance);
extern "C" int32_t  CL_THISCALL MT_MAIN_FRAMEWORK_PostDeviceFrameworkInit(void* self, void* hInstance);
extern "C" int32_t  CL_THISCALL CD3DApplication_Render3DEnvironment(void* self);
extern "C" void     CL_CDECL    CL_Task_StartSlot(int32_t slot, uintptr_t tick_fn, uintptr_t enter_fn, uintptr_t exit_fn);
extern "C" void     CL_CDECL    CL_GameMode_Tick(void);
extern "C" void     CL_CDECL    CL_GameMode_DummyIdle(void);
extern "C" void     CL_CDECL    CL_GameMode_Exit(void);
extern "C" uint8_t  CL_CDECL    CL_Movie_IsPlaying(void);
extern "C" void     CL_CDECL    CL_Combat_Tick(void);
void cl_soak_request_fb_capture(const char* tga_path_or_null);
bool cl_soak_take_fb_stats(float* out_nb_pct, float* out_luma,
                           uint8_t* out_mr, uint8_t* out_mg, uint8_t* out_mb,
                           uint32_t* out_dip, uint32_t* out_up, uint32_t* out_tris);
extern uint8_t g_soak_pad_pkt2_and;
extern uint8_t g_soak_pad_pkt3_and;
#endif
}

namespace {

void build_lookat_lh(float* out, const float eye[3], const float at[3], const float up[3]) {
  auto norm3 = [](float v[3]) {
    const float l = sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
    if (l > 1e-6f) { v[0] /= l; v[1] /= l; v[2] /= l; }
  };
  float zax[3] = { at[0] - eye[0], at[1] - eye[1], at[2] - eye[2] };
  norm3(zax);
  float xax[3] = {
    up[1] * zax[2] - up[2] * zax[1],
    up[2] * zax[0] - up[0] * zax[2],
    up[0] * zax[1] - up[1] * zax[0]
  };
  norm3(xax);
  float yax[3] = {
    zax[1] * xax[2] - zax[2] * xax[1],
    zax[2] * xax[0] - zax[0] * xax[2],
    zax[0] * xax[1] - zax[1] * xax[0]
  };
  memset(out, 0, 64U);
  out[0] = xax[0]; out[1] = yax[0]; out[2]  = zax[0];
  out[4] = xax[1]; out[5] = yax[1]; out[6]  = zax[1];
  out[8] = xax[2]; out[9] = yax[2]; out[10] = zax[2];
  out[12] = -(xax[0] * eye[0] + xax[1] * eye[1] + xax[2] * eye[2]);
  out[13] = -(yax[0] * eye[0] + yax[1] * eye[1] + yax[2] * eye[2]);
  out[14] = -(zax[0] * eye[0] + zax[1] * eye[1] + zax[2] * eye[2]);
  out[15] = 1.0f;
}

void build_persp_fov_lh(float* out, float fovy_rad, float aspect, float zn, float zf) {
  const float ys = 1.0f / tanf(fovy_rad * 0.5f);
  const float xs = ys / aspect;
  memset(out, 0, 64U);
  out[0]  = xs;
  out[5]  = ys;
  out[10] = zf / (zf - zn);
  out[11] = 1.0f;
  out[14] = (-zn * zf) / (zf - zn);
}

#ifndef CL_VITA3K_SOAK_TEST
void run_verify_3d_stage_and_sieg(void* fw) {
  using namespace cl_decomp;
  sceClibPrintf("[CL-3D-VERIFY] Entering 3D stage + Sieg + cloak verification (ST01.PAC + p000.cpc)...\n");

  if (cl_plat_d3d_create(fw, nullptr) < 0) {
    sceClibPrintf("[CL-3D-VERIFY] cl_plat_d3d_create failed!\n");
    return;
  }

  cl_globals::g_D3DVertexBlendEnable = 1U;
  cl_globals::g_D3DTexPixelMode = 1U;
  cl_globals::g_D3DMaxTexStages = 2U;
  cl_globals::g_D3DHasMultitex = 1U;
  cl_globals::g_D3DShaderCapMode = 0U;
  cl_globals::g_SceneStageAltFlag = 96U;
  cl_globals::g_SceneStageModeFlag = 0U;
  cl_globals::g_SceneAmbientBase[0] = 0.55f;
  cl_globals::g_SceneAmbientBase[1] = 0.55f;
  cl_globals::g_SceneAmbientBase[2] = 0.55f;

  CL_D3D_InitShaders();

  cl_globals::g_SceneLightRoot = 0U;
  const uint8_t ok_gcs = CL_Stage_LoadGcsAndInit(1);
  if (ok_gcs) {
    CL_Stage_ApplyGcsLightingFromBuf(cl_globals::g_StageGcsFileBuf, sizeof(cl_globals::g_StageGcsFileBuf));
  }
  sceClibPrintf("[CL-3D-VERIFY] CL_Stage_LoadGcsAndInit(1) -> %u amb=(%.2f,%.2f,%.2f)\n",
                static_cast<unsigned>(ok_gcs), cl_globals::g_SceneAmbientBase[0],
                cl_globals::g_SceneAmbientBase[1], cl_globals::g_SceneAmbientBase[2]);

  const float kSiegX = -245.0f;
  const float kSiegY = -156.0f;
  const float kSiegZ = -560.0f;
  const float eye[3] = { kSiegX - 28.0f, kSiegY - 18.0f, kSiegZ + 32.0f };
  const float at[3]  = { kSiegX,         kSiegY -  9.0f, kSiegZ         };
  const float up[3]  = {  0.0f,          -1.0f,           0.0f          };
  build_lookat_lh(cl_globals::g_ViewMat, eye, at, up);
  build_persp_fov_lh(cl_globals::g_ViewProjOnlyMat, 0.785398f, 960.0f / 544.0f, 1.0f, 15000.0f);
  CL_Mat4_Mul(cl_globals::g_ViewProjMat, cl_globals::g_ViewMat, cl_globals::g_ViewProjOnlyMat);

  std::vector<uint8_t> stage_obj(0xc000U, 0U);
  const uint32_t ok_st = CL_Stage_LoadPacMeshes(stage_obj.data(), 1);
  sceClibPrintf("[CL-3D-VERIFY] CL_Stage_LoadPacMeshes(1) -> %u\n", static_cast<unsigned>(ok_st));

  const char* p000_path = "model\\cpc\\p000.cpc";
  const uint32_t p000_sz = CL_VfsGetFileSize(p000_path);
  std::vector<uint8_t> p000_buf;
  std::vector<uint8_t> act_buf(0x2200U, 0U);
  void* sieg_mdl = nullptr;
  void* sieg_tex_d3d = nullptr;
  uint8_t* sieg_root_node = nullptr;
  uint32_t bone_nodes32[32]{};
  int32_t n_skel = 0;

  if (p000_sz > 64U && p000_sz != 0xffffffffU) {
    p000_buf.resize(p000_sz);
    if (CL_VfsReadFile(p000_path, p000_buf.data()) >= 0) {
      uint32_t hdr[16]{};
      memcpy(hdr, p000_buf.data(), 64U);
      const uint8_t* skel_hdr = p000_buf.data() + 0x10U + hdr[4];
      n_skel = CL_Cpc_BuildSkeletonNodes(bone_nodes32, skel_hdr);

      uint8_t* act = act_buf.data();
      memcpy(act + 0x2e4U, bone_nodes32, static_cast<size_t>(n_skel < 32 ? n_skel : 32) * 4U);
      act[0x71c] = static_cast<uint8_t>(n_skel);
      uint8_t max_layer = 0U;
      for (int32_t bi = 0; bi < n_skel; ++bi) {
        uint8_t* bn = cl_ptr32_decode<uint8_t>(bone_nodes32[bi]);
        if (bn) {
          bn[0x1d4] |= 0x78U;
          const float one = 1.0f;
          memcpy(bn + 0x8d8U, &one, 4U);
          memcpy(bn + 0x8dcU, &one, 4U);
          memcpy(bn + 0x8e0U, &one, 4U);
          memcpy(bn + 0x8e4U, &one, 4U);
          if (bn[0x980] != 0xffU && bn[0x980] > max_layer) {
            max_layer = bn[0x980];
          }
        }
      }
      act[0x717] = static_cast<uint8_t>(max_layer + 1U);
      CL_Skeleton_ResetAll(reinterpret_cast<uint32_t*>(act + 0x2e4U));
      for (int bk = 0; bk < 3; ++bk) {
        const uint32_t bh = cl_ptr32_encode(p000_buf.data() + 0x10U + hdr[6 + bk]);
        memcpy(act + 0x704U + static_cast<size_t>(bk) * 4U, &bh, 4U);
      }
      const float root_pos[3] = { kSiegX, kSiegY, kSiegZ };
      memcpy(act + 0x750U, root_pos, 12U);
      act[0x740U + 0x1c4U] |= 0x08U;
      act[0x1110U + 0x1c4U] |= 0x08U;
      const float one = 1.0f;
      for (int si = 0; si < 8; ++si) {
        memcpy(act + 0x760U + static_cast<size_t>(si) * 4U, &one, 4U);
        memcpy(act + 0x1130U + static_cast<size_t>(si) * 4U, &one, 4U);
      }

      cl_globals::g_GameUpdatePhase = 0U;
      const uint32_t ok_mot = CL_Cpc_SetMotionAndEval(act, 0x000U);
      CL_Actor_UpdateBoneMatrices(act);
      CL_Cloth_Init(act);
      sceClibPrintf("[CL-3D-VERIFY] Idle(0x000) set=%u n_skel=%d cloth initialized\n",
                    static_cast<unsigned>(ok_mot), n_skel);

      void* sieg_tex = nullptr;
      if (0x10U + hdr[14] < p000_sz) {
        sieg_tex = CL_TexCache_FindOrCreateMem(
            p000_buf.data() + 0x10U + hdr[14], p000_sz - (0x10U + hdr[14]), 0U, 0U, 1U, 1U);
        if (sieg_tex) {
          sieg_tex_d3d = CL_TexObj_GetD3DTex(sieg_tex);
        }
      }

      // Main Sieg body model (hdr[9]); coat is rendered via CL_Cloth_RenderWrap (hdr[13] is ghost afterimage)
      void* mchunk = p000_buf.data() + 0x10U + hdr[9U];
      void* tmpl_obj = nullptr;
      if (CL_SceneModel_AllocTemplate(&tmpl_obj, mchunk) != 0U && tmpl_obj) {
        uint8_t* tb = reinterpret_cast<uint8_t*>(tmpl_obj);
        const uint8_t* chdr = cl_ptr32_decode<uint8_t>(*reinterpret_cast<uint32_t*>(tb + 4U));
        uint32_t* tarr = cl_ptr32_decode<uint32_t>(*reinterpret_cast<uint32_t*>(tb + 0x38U));
        const int32_t tcnt = chdr ? *reinterpret_cast<const int32_t*>(chdr + 0x3cU) : 0;
        if (sieg_tex && tarr) {
          const uint32_t th = cl_ptr32_encode(sieg_tex);
          for (int32_t ti = 0; ti < tcnt; ++ti) {
            void* existing = (tarr[ti] != 0U) ? cl_ptr32_decode<void>(tarr[ti]) : nullptr;
            if (!existing || CL_TexObj_GetD3DTex(existing) == nullptr) {
              tarr[ti] = th;
            }
          }
        }
        if (CL_SceneObj_AllocTyped(&sieg_mdl, tmpl_obj, 1U, 0x148U, 1U) != 0U && sieg_mdl) {
          uint8_t* sm_b = reinterpret_cast<uint8_t*>(sieg_mdl);
          sieg_root_node = reinterpret_cast<uint8_t*>(calloc(1U, 0xe0U));
          float* rm = reinterpret_cast<float*>(sieg_root_node + 0x58U);
          CL_Mat4_Identity(rm);
          rm[12] = kSiegX;
          rm[13] = kSiegY;
          rm[14] = kSiegZ;
          sieg_root_node[0xdcU] = 1U;
          *reinterpret_cast<uint32_t*>(sm_b + 0x04U) = cl_ptr32_encode(sieg_root_node);

          const int32_t mc = *reinterpret_cast<int32_t*>(sm_b + 0x10cU);
          uint32_t* ma = cl_ptr32_decode<uint32_t>(*reinterpret_cast<uint32_t*>(sm_b + 0x108U));
          for (int32_t mi = 0; mi < mc && ma; ++mi) {
            uint8_t* mo = cl_ptr32_decode<uint8_t>(ma[mi]);
            if (mo) {
              const float za = 0.0f;
              memcpy(mo + 0x18U, &za, 4U);
            }
          }
        }
      }
      sceClibPrintf("[CL-3D-VERIFY] p000.cpc loaded (n_skel=%d, body=%p, tex_d3d=%p)\n",
                    n_skel, sieg_mdl, sieg_tex_d3d);
    }
  }

  void* dev = reinterpret_cast<void*>(cl_globals::g_D3DDeviceGlobal);
  int dump_idx = 0;
  for (int f = 0; f <= 45; ++f) {
    uint8_t* act = act_buf.data();
    if (f > 0) {
      CL_Cpc_AdvanceMotionBlend(act);
    }
    CL_Actor_UpdateBoneMatrices(act);
    CL_Cloth_Step(act);

    if (sieg_mdl) {
      uint8_t* sm_b = reinterpret_cast<uint8_t*>(sieg_mdl);
      uint32_t* node_ptrs = cl_ptr32_decode<uint32_t>(*reinterpret_cast<uint32_t*>(sm_b + 0x100U));
      const int32_t node_cnt = *reinterpret_cast<int32_t*>(sm_b + 0x104U);
      for (int32_t ni = 0; ni < node_cnt && ni < n_skel && node_ptrs; ++ni) {
        uint8_t* nd = cl_ptr32_decode<uint8_t>(node_ptrs[ni]);
        const uint8_t* bn = cl_ptr32_decode<uint8_t>(bone_nodes32[ni]);
        if (nd && bn) {
          memcpy(nd + 0x58U, bn + 0xc0U, 64U);
          nd[0xdcU] = 1U;
        }
      }
      const uint8_t* bn0 = cl_ptr32_decode<uint8_t>(bone_nodes32[0]);
      if (sieg_root_node && bn0) {
        memcpy(sieg_root_node + 0x58U, bn0 + 0xc0U, 64U);
        sieg_root_node[0xdcU] = 1U;
      }
    }

    if (f != 0 && f != 15 && f != 30 && f != 45) {
      continue;
    }

    void** dev_vt = *reinterpret_cast<void***>(dev);
    typedef int32_t (CL_STDCALL *PFN_Clear)(void*, uint32_t, const void*, uint32_t, uint32_t, float, uint32_t);
    reinterpret_cast<PFN_Clear>(dev_vt[36])(dev, 0U, nullptr, 3U, 0xff202840U, 1.0f, 0U);
    cl_plat_d3d_begin_scene(dev);

    // Render ST01 skybox & 16x16 stage tiles
    if (ok_st != 0U) {
      uint8_t* sky = stage_obj.data() + 0x290a * 4;
      void* sky_mdl = cl_ptr32_decode<void>(*reinterpret_cast<uint32_t*>(sky + 0x6f4));
      uint8_t* sky_node = cl_ptr32_decode<uint8_t>(*reinterpret_cast<uint32_t*>(sky + 0x704));
      if (sky_mdl && sky_node) {
        CL_Mat4_Identity(reinterpret_cast<float*>(sky_node + 0x58));
        CL_Scene_ClearRenderFlags(sky_mdl);
        CL_Scene_RenderModel(sky_mdl);
      }
      uint8_t* grid_row = stage_obj.data() + 0x2581 * 4;
      for (int32_t row = 0xf; row >= 0; --row) {
        uint8_t* tile = grid_row;
        for (int32_t col = 0; col < 0x10; ++col) {
          const uint8_t sub_cnt = tile[0x14 * 4];
          for (int s = 0; s <= static_cast<int>(sub_cnt) && s < 4; ++s) {
            uint8_t* tobj = cl_ptr32_decode<uint8_t>(*reinterpret_cast<uint32_t*>(tile + s * 4));
            if (!tobj) continue;
            const float tx = *reinterpret_cast<const float*>(tobj + 0x10);
            const float tz = *reinterpret_cast<const float*>(tobj + 0x18);
            void* tmdl = cl_ptr32_decode<void>(*reinterpret_cast<uint32_t*>(tobj + 0x6f4));
            uint8_t* tnode = cl_ptr32_decode<uint8_t>(*reinterpret_cast<uint32_t*>(tobj + 0x704));
            if (tmdl && tnode) {
              float* m = reinterpret_cast<float*>(tnode + 0x58);
              CL_Mat4_Identity(m);
              m[12] = tx; m[13] = 0.0f; m[14] = tz;
              uint8_t* tsm = reinterpret_cast<uint8_t*>(tmdl);
              uint32_t* tnodes = cl_ptr32_decode<uint32_t>(*reinterpret_cast<uint32_t*>(tsm + 0x100));
              const int32_t tncnt = *reinterpret_cast<int32_t*>(tsm + 0x104);
              for (int32_t ni = 0; ni < tncnt && tnodes; ++ni) {
                uint8_t* cnd = cl_ptr32_decode<uint8_t>(tnodes[ni]);
                if (cnd) {
                  float* cm = reinterpret_cast<float*>(cnd + 0x58);
                  CL_Mat4_Identity(cm);
                  cm[12] = tx; cm[13] = 0.0f; cm[14] = tz;
                }
              }
              CL_Scene_ClearRenderFlags(tmdl);
              CL_Scene_RenderModel(tmdl);
            }
          }
          tile += 0xa0;
        }
        grid_row -= 0xa00;
      }
    }

    // Render Sieg main body + simulated coat strips
    if (sieg_mdl) {
      CL_Scene_ClearRenderFlags(sieg_mdl);
      CL_Scene_RenderModel(sieg_mdl);
    }
    const uint32_t cloth_strips = CL_Cloth_RenderWrap(sieg_tex_d3d);
    sceClibPrintf("[CL-3D-VERIFY] frame=%d (t%d) cloth_strips=%u\n",
                  f, dump_idx, static_cast<unsigned>(cloth_strips));

    char dump_path[128];
    snprintf(dump_path, sizeof(dump_path), "ux0:data/chaos_legion/decomp_5_sieg_idle_t%d.tga", dump_idx);
    cl_vita_verify_3d_dump(dump_path);
    if (dump_idx == 0) {
      cl_vita_verify_3d_dump("ux0:data/chaos_legion/decomp_4_stage_sieg_3d.tga");
    }
    ++dump_idx;
    cl_plat_d3d_end_scene(dev);
    cl_plat_d3d_present(dev);
  }
  sceClibPrintf("[CL-3D-VERIFY] Completed animated Idle + Cloth + GCS lighting dump!\n");
}
#endif

#ifdef CL_VITA3K_SOAK_TEST
void soak_log_line(bool truncate, const char* fmt, ...) {
  char buf[512]{};
  va_list ap;
  va_start(ap, fmt);
  vsnprintf(buf, sizeof(buf), fmt, ap);
  va_end(ap);
  sceClibPrintf("%s", buf);
  const int flags = truncate
      ? (SCE_O_WRONLY | SCE_O_CREAT | SCE_O_TRUNC)
      : (SCE_O_WRONLY | SCE_O_CREAT | SCE_O_APPEND);
  SceUID fd = sceIoOpen("ux0:data/chaos_legion/soak_report.txt", flags, 0777);
  if (fd >= 0) {
    sceIoWrite(fd, buf, strlen(buf));
    sceIoClose(fd);
  }
}

void log_soak_mem(const char* tag, int extra = -1) {
  const struct mallinfo mi = mallinfo();
  SceKernelFreeMemorySizeInfo fmem{};
  fmem.size = sizeof(fmem);
  sceKernelGetFreeMemorySize(&fmem);
  void* brk = sbrk(0);
  SceKernelMemBlockInfo mbi{};
  mbi.size = sizeof(mbi);
  if (brk && brk != reinterpret_cast<void*>(-1)) {
    sceKernelGetMemBlockInfoByAddr(static_cast<uint8_t*>(brk) - 16, &mbi);
  }
  if (extra >= 0) {
    sceClibPrintf("[SOAK-MEM] %s step=%d heap(used=%u free=%u arena=%u) brk=%p mb(base=%p size=%u) sysfree(user=%d)\n",
                  tag, extra, static_cast<unsigned>(mi.uordblks),
                  static_cast<unsigned>(mi.fordblks), static_cast<unsigned>(mi.arena),
                  brk, mbi.mappedBase, static_cast<unsigned>(mbi.mappedSize),
                  fmem.size_user);
  } else {
    sceClibPrintf("[SOAK-MEM] %s heap(used=%u free=%u arena=%u) brk=%p mb(base=%p size=%u) sysfree(user=%d)\n",
                  tag, static_cast<unsigned>(mi.uordblks),
                  static_cast<unsigned>(mi.fordblks), static_cast<unsigned>(mi.arena),
                  brk, mbi.mappedBase, static_cast<unsigned>(mbi.mappedSize),
                  fmem.size_user);
  }
}

void run_soak_all_stages(void* fw) {
  using namespace cl_decomp;
  soak_log_line(true, "[SOAK] Vita3K All-39-Stages Soak Test Starting...\n");

  if (cl_plat_d3d_create(fw, nullptr) < 0) {
    soak_log_line(false, "[SOAK] FAIL: cl_plat_d3d_create failed\n");
    return;
  }
  CL_SceneWrapper_Init(reinterpret_cast<uint8_t*>(fw) + 0x2a5b8U);
  CL_D3D_ResetAllStates();
  cl_globals::g_D3DShaderCapMode = 1U;
  cl_globals::g_D3DMaxTexStages = 2U;
  cl_globals::g_D3DHasMultitex = 1U;
  cl_globals::g_D3DVertexBlendEnable = 1U;
  cl_plat_init_vita_low_gfx_state();
  if (CL_MainGameInit() != 1U) {
    soak_log_line(false, "[SOAK] FAIL: CL_MainGameInit failed\n");
    return;
  }
  CL_D3D_InitShaders();
  CL_Player_EnsureActorDescs();
  CL_Enemy_EnsureActorDescs();
  CL_NewGame_InitSaveParams(0U);
  log_soak_mem("after_init");
  for (int i = 0; i < 4; ++i) cl_globals::g_PadStickAngle[i] = -1;
  for (int i = 0; i < 8; ++i) cl_globals::g_PadAxisRaw[i] = 0x80U;
  cl_globals::g_InputEnabledA = 1U;
  cl_globals::g_InputEnabledB = 1U;
  cl_globals::g_InputActivePort = 0;

  uint8_t* mc = reinterpret_cast<uint8_t*>(cl_globals::g_MissionConfigWork);
  uint8_t* msd = reinterpret_cast<uint8_t*>(cl_globals::g_MenuSlotData);
  uint8_t* p0 = reinterpret_cast<uint8_t*>(cl_globals::g_Player0Buf);
  void* dev = reinterpret_cast<void*>(cl_globals::g_D3DDeviceGlobal);

  // Optional single-stage visual verification mode via ux0:data/chaos_legion/soak_stage.txt
  uint8_t st_first = 1U;
  uint8_t st_last = 39U;
  bool single_stage_visual = false;
  {
    SceUID sfd = sceIoOpen("ux0:data/chaos_legion/soak_stage.txt", SCE_O_RDONLY, 0);
    if (sfd >= 0) {
      char sbuf[32]{};
      const int rd = sceIoRead(sfd, sbuf, sizeof(sbuf) - 1U);
      sceIoClose(sfd);
      if (rd > 0) {
        const int parsed = atoi(sbuf);
        if (parsed >= 1 && parsed <= 39) {
          st_first = static_cast<uint8_t>(parsed);
          st_last = static_cast<uint8_t>(parsed);
          single_stage_visual = true;
          cl_trainer_state().enabled = true;
          cl_trainer_apply_qa_preset();
          soak_log_line(false, "[SOAK] Single-stage QA visual verify: ST%02u (QA preset ON)\n", parsed);
        }
      }
    }
  }

  for (uint8_t st = st_first; st <= st_last; ++st) {
    const uint8_t char_id = (st >= 22U && st <= 24U) ? 1U : 0U;
    cl_globals::g_FadeReqType = 0U;
    soak_log_line(false, "[SOAK] ST%02u START char=%u\n",
                  static_cast<unsigned>(st), static_cast<unsigned>(char_id));
    log_soak_mem("stage_pre", static_cast<int>(st));

    memset(mc, 0, 0x1c0U);
    mc[0x0e] = char_id;
    mc[0x0f] = char_id;
    mc[0x10] = st;
    mc[0x06] = 0U;
    mc[0x07] = 6U;
    mc[0x12] = 0x7fU;
    mc[0x13] = 100U;
    const uint16_t hp200 = 200U;
    memcpy(mc + 0x58U, &hp200, 2U);
    memcpy(mc + 0x5aU, &hp200, 2U);
    memcpy(mc + 0x1aU, &hp200, 2U);

    *reinterpret_cast<uint16_t*>(msd + 0x3e0U) = 0U;
    *reinterpret_cast<uint16_t*>(msd + 0x3e2U) = 0U;
    for (int init_i = 0; init_i < 3; ++init_i) {
      CL_Combat_InitArenaState();
    }
    *reinterpret_cast<uint16_t*>(msd + 0x3e4U) = 0U;
    *reinterpret_cast<uint16_t*>(msd + 0x3e6U) = 0U;

    int load_steps = 0;
    for (; load_steps < 64; ++load_steps) {
      const uint16_t sub = *reinterpret_cast<uint16_t*>(msd + 0x3e2U);
      const uint16_t st_state = *reinterpret_cast<uint16_t*>(msd + 0x3e4U);
      if (sub >= 1U) break;
      if (st_state == 10U) break;
      const uint16_t phase_step = *reinterpret_cast<uint16_t*>(msd + 0x3e6U);
      CL_SelectRenderCmdPtr();
      CL_ClearDrawQueuesFront();
      CL_Combat_UpdateActive();
      if (st == 1U) {
        log_soak_mem("st01_load_step", static_cast<int>(phase_step));
      }
    }
    const uint16_t final_sub = *reinterpret_cast<uint16_t*>(msd + 0x3e2U);
    const uint16_t final_state = *reinterpret_cast<uint16_t*>(msd + 0x3e4U);
    if (final_sub < 1U || final_state == 10U) {
      soak_log_line(false, "[SOAK] ST%02u FAIL: load did not complete (sub=%u state=%u steps=%d)\n",
                    static_cast<unsigned>(st), static_cast<unsigned>(final_sub),
                    static_cast<unsigned>(final_state), load_steps);
      CL_MainGameShutdown();
      return;
    }

    // Skip intro cutscene
    for (int f = 0; f < 2; ++f) {
      cl_globals::g_PadBtnTrigArr[0] = 0x0800U;
      CL_SelectRenderCmdPtr();
      CL_ClearDrawQueuesFront();
      CL_Combat_UpdateActive();
    }
    cl_globals::g_PadBtnTrigArr[0] = 0U;

    // Run real render + combat ticks on Vita3K (flushing the full D3D8 draw queue)
    const int n_frames = single_stage_visual ? 360 : 20;
    for (int f = 0; f < n_frames; ++f) {
      if (single_stage_visual) {
        cl_trainer_apply_frame();
        const uint8_t cut_flag = msd[0x00ad6384U - 0x00ad2a38U];
        cl_globals::g_PadBtnTrigArr[0] = (cut_flag != 0U && (f % 4 == 0)) ? 0x0800U : 0U;
      }
      memcpy(p0 + 0x1e0cU, &hp200, 2U);
      CL_ToggleFrameBufferIdx();
      CL_RotateRenderSlotIndices();
      CL_ResetDrawQueuesBack();
      CL_SelectRenderCmdPtr();
      CL_ClearDrawQueuesFront();
      CL_ResetDrawLists();
      CL_D3D_ClearBackBuffer();
      CL_BeginFrameD3D();
      CL_Combat_UpdateActive();
      CL_EndFrameD3D();
      if (single_stage_visual && (f == 40 || f == 120 || f == 240)) {
        if (cl_vita_verify_3d_enabled()) {
          char tga_path[128]{};
          snprintf(tga_path, sizeof(tga_path), "ux0:data/chaos_legion/vita3k_st%02u_f%03d_cpu.tga",
                   static_cast<unsigned>(st), f);
          cl_vita_verify_3d_dump(tga_path);
        }
        const uint8_t cut_flag = msd[0x00ad6384U - 0x00ad2a38U];
        const uint8_t fade_c6 = msd[0x00ad63c6U - 0x00ad2a38U];
        uint32_t fade_col = 0U;
        memcpy(&fade_col, msd + (0x00ad61a8U - 0x00ad2a38U), 4U);
        const uint8_t* cam = cl_ptr32_decode<const uint8_t>(cl_globals::g_ActiveCameraPtr);
        if (cam) {
          float ce[3]{}, ca[3]{};
          memcpy(ce, cam + 0x10U, 12U);
          memcpy(ca, cam + 0x20U, 12U);
          soak_log_line(false, "[SOAK-VIS] ST%02u f=%d cut=%u fade_c6=%u fade=0x%08x draws=%u cam_eye=(%.1f,%.1f,%.1f) cam_at=(%.1f,%.1f,%.1f)\n",
                        static_cast<unsigned>(st), f, static_cast<unsigned>(cut_flag),
                        static_cast<unsigned>(fade_c6), static_cast<unsigned>(fade_col),
                        static_cast<unsigned>(cl_globals::g_D3DDrawCallCount),
                        ce[0], ce[1], ce[2], ca[0], ca[1], ca[2]);
        }
        uint32_t ah = 0U;
        memcpy(&ah, msd + (0x00ad6160U - 0x00ad2a38U), 4U);
        while (ah != 0U) {
          const uint8_t* a = cl_ptr32_decode<const uint8_t>(ah);
          if (!a) break;
          int16_t slot = 0;
          memcpy(&slot, a + 0x1ceU, 2U);
          float ap[3]{};
          memcpy(ap, a + 0x750U, 12U);
          float b2y = 0.0f, b3y = 0.0f;
          if (a[0x71cU] >= 4U) {
            const uint8_t* b2 = cl_ptr32_decode<const uint8_t>(*reinterpret_cast<const uint32_t*>(a + 0x2e4U + 8U));
            const uint8_t* b3 = cl_ptr32_decode<const uint8_t>(*reinterpret_cast<const uint32_t*>(a + 0x2e4U + 12U));
            if (b2) memcpy(&b2y, b2 + 0xf4U, 4U);
            if (b3) memcpy(&b3y, b3 + 0xf4U, 4U);
          }
          soak_log_line(false, "[SOAK-ACT] slot=0x%02x pos=(%.1f,%.1f,%.1f) st=%u bn2y=%.1f bn3y=%.1f\n",
                        static_cast<unsigned>(slot & 0xff), ap[0], ap[1], ap[2],
                        static_cast<unsigned>(a[0x1df7U]), b2y, b3y);
          memcpy(&ah, a + 0x0cU, 4U);
        }
      }
      if (f == 19 && st <= 5U && cl_vita_verify_3d_enabled()) {
        char tga_path[128]{};
        snprintf(tga_path, sizeof(tga_path), "ux0:data/chaos_legion/r12_st%02u.tga", static_cast<unsigned>(st));
        cl_vita_verify_3d_dump(tga_path);
      }
      if (f == 19) {
        const bool save_tga = (st == 1U || st == 10U || st == 22U || st == 30U || st == 37U || st == 38U || st == 39U);
        char fb_tga[128]{};
        if (save_tga) {
          snprintf(fb_tga, sizeof(fb_tga), "ux0:data/chaos_legion/vita_soak_st%02u.tga", static_cast<unsigned>(st));
        }
        cl_soak_request_fb_capture(save_tga ? fb_tga : nullptr);
      }
      cl_plat_d3d_present(dev);
    }
    cl_globals::g_PadBtnTrigArr[0] = 0U;

    float fb_nb = -1.0f, fb_luma = -1.0f;
    uint8_t fb_mr = 0U, fb_mg = 0U, fb_mb = 0U;
    uint32_t fb_dip = 0U, fb_up = 0U, fb_tris = 0U;
    cl_soak_take_fb_stats(&fb_nb, &fb_luma, &fb_mr, &fb_mg, &fb_mb, &fb_dip, &fb_up, &fb_tris);

    CL_Actors_SyncDesc6C();
    int actor_cnt = 0;
    uint32_t cur_h = 0U;
    memcpy(&cur_h, msd + (0x00ad6160U - 0x00ad2a38U), 4U);
    while (cur_h != 0U && actor_cnt < 256) {
      uint8_t* act = cl_ptr32_decode<uint8_t>(cur_h);
      if (!act) break;
      CL_Actor_UpdateBoneMatrices(act);
      ++actor_cnt;
      memcpy(&cur_h, act + 0x0cU, 4U);
    }

    CL_Stage_ClearRenderLists(2);
    CL_ActorList_Reset();
    CL_Hud_Shutdown();

    const struct mallinfo mi_st = mallinfo();
    soak_log_line(false,
                  "[SOAK] ST%02u OK load_steps=%d actors=%d fb(nb=%.1f%% luma=%.1f max=%u,%u,%u dip=%u up=%u tris=%u) "
                  "mem(vram=%u ram=%u heap=%u)\n",
                  static_cast<unsigned>(st), load_steps, actor_cnt,
                  fb_nb, fb_luma, static_cast<unsigned>(fb_mr), static_cast<unsigned>(fb_mg),
                  static_cast<unsigned>(fb_mb), static_cast<unsigned>(fb_dip),
                  static_cast<unsigned>(fb_up), static_cast<unsigned>(fb_tris),
                  static_cast<unsigned>(vglMemFree(VGL_MEM_VRAM)),
                  static_cast<unsigned>(vglMemFree(VGL_MEM_RAM)),
                  static_cast<unsigned>(mi_st.uordblks));
    log_soak_mem("stage_done", static_cast<int>(st));
  }

  // Post-stage Result / Intermission / Bonus / Credits smoke
  {
    int16_t* gm16 = reinterpret_cast<int16_t*>(cl_globals::g_GameModeWork);
    uint32_t* trig = reinterpret_cast<uint32_t*>(cl_globals::g_PadBtnTrigArr);
    CL_GameMode_ResetWork();
    gm16[1] = 2; gm16[2] = 6; gm16[3] = 5; gm16[4] = 0;
    trig[0] = 0x880U;
    CL_Stage_ResultStep();
    mc[0] = 1U;
    CL_Stage_IntermissionStep();
    mc[0] = 0U;
    CL_Stage_BonusUnlockPrompt();
    for (int f = 0; f < 5; ++f) {
      trig[0] = (f == 2) ? 0x0800U : 0U;
      CL_Stage_CreditsStep();
    }
    trig[0] = 0U;
  }

  // Exercise all 64 stage-result item icons (TIM\item\ITM_00..ITM_63 + Rlt_000..063) + OOB guard
  for (int32_t item_id = 0; item_id < 64; ++item_id) {
    CL_ItemIcon_Draw(item_id);
  }
  CL_ItemIcon_Draw(64);
  CL_ItemIcon_Draw(-1);
  CL_ItemIcon_Unload();
  soak_log_line(false, "[SOAK] ITEM_ICONS_64_OK\n");

  soak_log_line(false, "[SOAK] ALL_39_STAGES_PASSED\n");
  CL_MainGameShutdown();
}

void run_stage14_skip_repro(void* fw) {
  using namespace cl_decomp;
  soak_log_line(true, "[ST14-REPRO] Starting FULL Stage 14 (SCENE09->ST37->SCENE10->ST38->SIELA->ST39->EPILOGUE skip->Result->Credits) on real HW...\n");
  if (CD3DApplication_Create(fw, nullptr) < 0) {
    soak_log_line(false, "[ST14-REPRO] FAIL: CD3DApplication_Create failed\n");
    return;
  }
  if (MT_MAIN_FRAMEWORK_PostDeviceFrameworkInit(fw, nullptr) != 0) {
    soak_log_line(false, "[ST14-REPRO] FAIL: PostDeviceFrameworkInit failed\n");
    return;
  }
  for (int i = 0; i < 6; ++i) {
    CD3DApplication_Render3DEnvironment(fw);
  }
  CL_Title_StopMovie();
  CL_NewGame_InitSaveParams(0U);

  uint8_t* mc = reinterpret_cast<uint8_t*>(cl_globals::g_MissionConfigWork);
  uint8_t* msd = reinterpret_cast<uint8_t*>(cl_globals::g_MenuSlotData);
  uint8_t* p0 = reinterpret_cast<uint8_t*>(cl_globals::g_Player0Buf);
  int16_t* gm16 = reinterpret_cast<int16_t*>(cl_globals::g_GameModeWork);
  mc[0x00] = 0U; // ensure movies are NOT auto-skipped
  mc[0x0e] = 0U; // Sieg
  mc[0x0f] = 0U; // Sieg
  CL_GameMode_ResetWork();
  gm16[0] = 2;
  gm16[1] = 14; // Stage 14 (Final Stage)
  gm16[2] = 2;  // Full Stage 14: case 2 SCENE09 -> ST37 -> SCENE10 -> ST38 -> SIELA -> ST39 -> EPILOGUE -> Result
  gm16[3] = 0;
  CL_Task_StartSlot(0, reinterpret_cast<uintptr_t>(&CL_GameMode_Tick),
                    reinterpret_cast<uintptr_t>(&CL_GameMode_DummyIdle),
                    reinterpret_cast<uintptr_t>(&CL_GameMode_Exit));

  auto kill_all_enemies = [&](const char* stage_tag, int frame_idx) {
    uint32_t ah = 0U;
    memcpy(&ah, msd + (0x00ad6160U - 0x00ad2a38U), 4U);
    int kcnt = 0;
    while (ah != 0U) {
      uint8_t* a = cl_ptr32_decode<uint8_t>(ah);
      if (!a) break;
      if (a[0x1d0U] == 1U || a[0x1d0U] == 3U) {
        int16_t zero_hp = 0;
        memcpy(a + 0x1e0cU, &zero_hp, 2U);
        ++kcnt;
      }
      memcpy(&ah, a + 0x0cU, 4U);
    }
    soak_log_line(false, "[ST14-REPRO] f=%d Zeroed HP on %d %s enemies/bosses\n", frame_idx, kcnt, stage_tag);
  };

  auto capture_and_log_fb = [&](const char* tag, const char* tga_path) {
    cl_soak_request_fb_capture(tga_path);
    CD3DApplication_Render3DEnvironment(fw);
    float nb = -1.0f, luma = -1.0f;
    uint8_t mr = 0U, mg = 0U, mb = 0U;
    uint32_t dip = 0U, up = 0U, tris = 0U;
    const bool ok = cl_soak_take_fb_stats(&nb, &luma, &mr, &mg, &mb, &dip, &up, &tris);
    const struct mallinfo mi = mallinfo();
    SceKernelFreeMemorySizeInfo fmem{};
    fmem.size = sizeof(fmem);
    sceKernelGetFreeMemorySize(&fmem);
    void* sub_d3d = cl_globals::g_TitleSubSprite.tex_handle
        ? CL_TexObj_GetD3DTex(reinterpret_cast<void*>(cl_globals::g_TitleSubSprite.tex_handle))
        : nullptr;
    soak_log_line(false,
        "[ST14-FB:%s] ok=%d nb=%.2f%% luma=%.2f max=(%u,%u,%u) draw(dip=%u up=%u tris=%u) "
        "gm=(%d,%d,%d,%d) sub(ld=%u tex=0x%x d3d=%p path='%s') font=(0x%x,0x%x) "
        "fade(ph=%d rgb=(%u,%u,%u) c0=0x%08x qt=%u act=%u) loop=%u paused=%u nl=%u "
        "err=('%s':'%s') mem(vram=%u ram=%u phy=%u ufree=%d heap=%u)\n",
        tag, ok ? 1 : 0, nb, luma,
        static_cast<unsigned>(mr), static_cast<unsigned>(mg), static_cast<unsigned>(mb),
        static_cast<unsigned>(dip), static_cast<unsigned>(up), static_cast<unsigned>(tris),
        static_cast<int>(gm16[0]), static_cast<int>(gm16[1]), static_cast<int>(gm16[2]), static_cast<int>(gm16[3]),
        static_cast<unsigned>(cl_globals::g_TitleSubLoaded),
        static_cast<unsigned>(cl_globals::g_TitleSubSprite.tex_handle), sub_d3d,
        cl_globals::g_TitleSubPath,
        static_cast<unsigned>(cl_globals::g_FontTexHandles[0]),
        static_cast<unsigned>(cl_globals::g_FontTexHandles[1]),
        static_cast<int>(cl_globals::g_FadePhase),
        static_cast<unsigned>(cl_globals::g_FadeR),
        static_cast<unsigned>(cl_globals::g_FadeG),
        static_cast<unsigned>(cl_globals::g_FadeB),
        static_cast<unsigned>(cl_globals::g_FadeColors[0]),
        static_cast<unsigned>(cl_globals::g_FadeQuadType),
        static_cast<unsigned>(cl_globals::g_ScreenFadeActive),
        static_cast<unsigned>(cl_globals::g_LoopActiveFlag),
        static_cast<unsigned>(cl_globals::g_LoopPaused),
        static_cast<unsigned>(cl_globals::g_NowLoadingActive_00694d88),
        cl_globals::g_StartupErrorTitle, cl_globals::g_StartupErrorMessage,
        static_cast<unsigned>(vglMemFree(VGL_MEM_VRAM)),
        static_cast<unsigned>(vglMemFree(VGL_MEM_RAM)),
        static_cast<unsigned>(vglMemFree(VGL_MEM_PHYCONT)),
        fmem.size_user, static_cast<unsigned>(mi.uordblks));
  };

  int prev_gm2 = -1;
  int prev_gm3 = -1;
  int prev_csub = -1;
  int prev_cst = -1;
  int scene09_f = 0, st37_f = 0, scene10_f = 0, st38_f = 0, siela_f = 0, st39_f = 0, epi_f = 0;
  int res_gm2_f = 0, res_gm3_f = 0, credits_f = 0;
  bool skipped_scene09 = false, killed_st37 = false, cap_st37 = false;
  bool skipped_scene10 = false, killed_st38 = false, cap_st38 = false;
  bool skipped_siela = false, killed_st39 = false, cap_st39 = false;
  bool cap_epilogue = false, skipped_epilogue = false;
  bool cap_res_fade = false, cap_res_ready = false, confirmed_result = false;
  bool cap_credits = false;
  const uint16_t hp200 = 200U;

  for (int f = 0; f < 3600; ++f) {
    const int gm2 = static_cast<int>(gm16[2]);
    const int gm3 = static_cast<int>(gm16[3]);
    const uint16_t cmode = *reinterpret_cast<const uint16_t*>(msd + 0x3e0U);
    const uint16_t csub = *reinterpret_cast<const uint16_t*>(msd + 0x3e2U);
    const uint8_t cut_flag = msd[0x00ad6384U - 0x00ad2a38U];
    const uint16_t* fsw = cl_globals::g_FadeStateWords;
    const uint8_t mov_play = CL_Movie_IsPlaying();

    // Keep Sieg alive during automated combat steps
    if (gm2 == 3 || gm2 == 5 || gm2 == 7) {
      memcpy(p0 + 0x1e0cU, &hp200, 2U);
    }

    bool inject_start = false;
    if (gm2 == 2) {
      ++scene09_f;
      if (!skipped_scene09 && scene09_f == 50) {
        inject_start = true;
        skipped_scene09 = true;
        soak_log_line(false, "[ST14-REPRO] f=%d INJECT START to skip SCENE09.mp4 (mov=%u)\n", f, mov_play);
      }
    }
    if (gm2 == 3 && cmode == 1U && csub >= 1U) {
      if (cut_flag != 0U && (f % 8 == 0)) inject_start = true;
      if (cut_flag == 0U) {
        ++st37_f;
        if (!cap_st37 && st37_f == 35) {
          cap_st37 = true;
          capture_and_log_fb("ST37", "ux0:data/chaos_legion/vita_st14_st37.tga");
        }
        if (!killed_st37 && st37_f == 45) {
          killed_st37 = true;
          kill_all_enemies("ST37", f);
        }
      }
    }
    if (gm2 == 4) {
      ++scene10_f;
      if (!skipped_scene10 && scene10_f == 50) {
        inject_start = true;
        skipped_scene10 = true;
        soak_log_line(false, "[ST14-REPRO] f=%d INJECT START to skip SCENE10.mp4 (mov=%u)\n", f, mov_play);
      }
    }
    if (gm2 == 5 && cmode == 1U && csub >= 1U) {
      if (cut_flag != 0U && (f % 8 == 0)) inject_start = true;
      if (cut_flag == 0U) {
        ++st38_f;
        if (!cap_st38 && st38_f == 35) {
          cap_st38 = true;
          capture_and_log_fb("ST38", "ux0:data/chaos_legion/vita_st14_st38.tga");
        }
        if (!killed_st38 && st38_f == 45) {
          killed_st38 = true;
          kill_all_enemies("ST38", f);
        }
      }
    }
    if (gm2 == 6) {
      ++siela_f;
      if (!skipped_siela && siela_f == 55) {
        inject_start = true;
        skipped_siela = true;
        soak_log_line(false, "[ST14-REPRO] f=%d INJECT START to skip SIELA.mp4 (mov=%u)\n", f, mov_play);
      }
    }
    if (gm2 == 7 && cmode == 1U && csub >= 1U) {
      if (cut_flag != 0U && (f % 8 == 0)) inject_start = true;
      if (cut_flag == 0U) {
        ++st39_f;
        if (!cap_st39 && st39_f == 45) {
          cap_st39 = true;
          capture_and_log_fb("ST39_SIELA", "ux0:data/chaos_legion/vita_st14_st39.tga");
        }
        if (!killed_st39 && st39_f == 60) {
          killed_st39 = true;
          kill_all_enemies("ST39", f);
        }
      }
    }
    if (gm2 == 8) {
      ++epi_f;
      if (!cap_epilogue && epi_f == 65) {
        cap_epilogue = true;
        capture_and_log_fb("EPILOGUE_MID", "ux0:data/chaos_legion/vita_st14_epilogue.tga");
      }
      // Mirror real user timing (~90 frames = ~1.5s into EPILOGUE.mp4)
      if (!skipped_epilogue && epi_f == 90) {
        inject_start = true;
        skipped_epilogue = true;
        soak_log_line(false, "[ST14-REPRO] f=%d INJECT START to skip EPILOGUE.mp4 (mov=%u)\n", f, mov_play);
      }
    }
    if (gm2 == 9) {
      if (gm3 == 2) {
        ++res_gm2_f;
        if (!cap_res_fade && res_gm2_f == 25) {
          cap_res_fade = true;
          capture_and_log_fb("RESULT_FADE_GM3_2", "ux0:data/chaos_legion/vita_st14_res_fade.tga");
        }
      } else if (gm3 == 3) {
        ++res_gm3_f;
        if (!cap_res_ready && res_gm3_f == 15) {
          cap_res_ready = true;
          capture_and_log_fb("RESULT_READY_GM3_3", "ux0:data/chaos_legion/vita_st14_result.tga");
        }
        if (!confirmed_result && res_gm3_f == 35) {
          inject_start = true;
          confirmed_result = true;
          soak_log_line(false, "[ST14-REPRO] f=%d INJECT START at Stage_ResultStep gm3=3\n", f);
        }
      }
    }
    if (gm2 == 11) {
      ++credits_f;
      if (!cap_credits && credits_f == 30) {
        cap_credits = true;
        capture_and_log_fb("CREDITS_CASE11", "ux0:data/chaos_legion/vita_st14_credits.tga");
        soak_log_line(false, "[ST14-REPRO] REACHED_CREDITS_CLEANLY (stopping before save prompt to preserve user saves)\n");
        break;
      }
    }

    if (inject_start) {
      cl_globals::g_PadBtnTrigArr[0] |= 0x0800U;
    }

    CD3DApplication_Render3DEnvironment(fw);

    const int ngm2 = static_cast<int>(gm16[2]);
    const int ngm3 = static_cast<int>(gm16[3]);
    const int ncsub = static_cast<int>(*reinterpret_cast<const uint16_t*>(msd + 0x3e2U));
    const int ncst = static_cast<int>(*reinterpret_cast<const uint16_t*>(msd + 0x3e4U));

    if (ngm2 != prev_gm2 || (ngm2 >= 9 && ngm3 != prev_gm3) || ncsub != prev_csub || ncst != prev_cst || (f % 60 == 0)) {
      soak_log_line(false,
          "[ST14] f=%d gm2=%d gm3=%d stg=%u cm=%u csub=%d cst=%d cut=%u fc6=%u fcol=0x%08x loop=%u nl=%u fcr=%u fsw=(%u,%u) mov=%u drw=%u paused=%u\n",
          f, ngm2, ngm3, static_cast<unsigned>(mc[0x10]),
          static_cast<unsigned>(*reinterpret_cast<const uint16_t*>(msd + 0x3e0U)),
          ncsub, ncst,
          static_cast<unsigned>(msd[0x00ad6384U - 0x00ad2a38U]),
          static_cast<unsigned>(msd[0x00ad63c6U - 0x00ad2a38U]),
          static_cast<unsigned>(*reinterpret_cast<const uint32_t*>(msd + (0x00ad61a8U - 0x00ad2a38U))),
          static_cast<unsigned>(cl_globals::g_LoopActiveFlag),
          static_cast<unsigned>(cl_globals::g_NowLoadingActive_00694d88),
          static_cast<unsigned>(cl_globals::g_FadeCaptureReq),
          static_cast<unsigned>(fsw[0]), static_cast<unsigned>(fsw[6]),
          static_cast<unsigned>(CL_Movie_IsPlaying()),
          static_cast<unsigned>(cl_globals::g_D3DDrawCallCount),
          static_cast<unsigned>(cl_globals::g_LoopPaused));
      prev_gm2 = ngm2;
      prev_gm3 = ngm3;
      prev_csub = ncsub;
      prev_cst = ncst;
    }
  }
  soak_log_line(false, "[ST14-REPRO] DONE gm2=%d gm3=%d stg=%u st37=%d st38=%d st39=%d epi=%d res2=%d res3=%d cred=%d\n",
                static_cast<int>(gm16[2]), static_cast<int>(gm16[3]), static_cast<unsigned>(mc[0x10]),
                st37_f, st38_f, st39_f, epi_f, res_gm2_f, res_gm3_f, credits_f);
  CL_MainGameShutdown();
}

void run_real_save_stage14_repro(void* fw, bool trainer_arrow_ohk) {
  using namespace cl_decomp;
  soak_log_line(true, "[REAL-ST14] Starting REAL BOOT -> LOAD SAVE (Slot 0, read-only) -> Intermission -> Full Stage 14 (trainer_arrow_ohk=%d)...\n",
                trainer_arrow_ohk ? 1 : 0);
  if (CD3DApplication_Create(fw, nullptr) < 0) {
    soak_log_line(false, "[REAL-ST14] FAIL: CD3DApplication_Create failed\n");
    return;
  }
  if (MT_MAIN_FRAMEWORK_PostDeviceFrameworkInit(fw, nullptr) != 0) {
    soak_log_line(false, "[REAL-ST14] FAIL: PostDeviceFrameworkInit failed\n");
    return;
  }

  uint8_t* mc = reinterpret_cast<uint8_t*>(cl_globals::g_MissionConfigWork);
  uint8_t* msd = reinterpret_cast<uint8_t*>(cl_globals::g_MenuSlotData);
  uint8_t* p0 = reinterpret_cast<uint8_t*>(cl_globals::g_Player0Buf);
  uint8_t* work = reinterpret_cast<uint8_t*>(cl_globals::g_MsgWinWork);
  int16_t* gm16 = reinterpret_cast<int16_t*>(cl_globals::g_GameModeWork);
  const uint8_t* cfg8 = reinterpret_cast<const uint8_t*>(cl_globals::g_GameConfig);

  auto log_boss_status = [&](const char* tag, int frame_idx) {
    uint32_t ah = 0U;
    memcpy(&ah, msd + (0x00ad6160U - 0x00ad2a38U), 4U);
    int alive = 0;
    int32_t sum_hp = 0;
    int16_t max_hp = 0;
    while (ah != 0U) {
      const uint8_t* a = cl_ptr32_decode<const uint8_t>(ah);
      if (!a) break;
      if (a[0x1d0U] == 1U || a[0x1d0U] == 3U) {
        int16_t hp = 0;
        memcpy(&hp, a + 0x1e0cU, 2U);
        if (hp > 0) { ++alive; sum_hp += hp; if (hp > max_hp) max_hp = hp; }
      }
      memcpy(&ah, a + 0x0cU, 4U);
    }
    soak_log_line(false,
        "[OHK-%s] f=%d alive=%d sum_hp=%d max_hp=%d summoned=%u leg_slot=%u crest=(%u,%u) ohk=%u\n",
        tag, frame_idx, alive, sum_hp, static_cast<int>(max_hp),
        static_cast<unsigned>(msd[0x00ad2e91U - 0x00ad2a38U]),
        static_cast<unsigned>(msd[0x00ad2e92U - 0x00ad2a38U]),
        static_cast<unsigned>(mc[0x06]), static_cast<unsigned>(mc[0x07]),
        static_cast<unsigned>(cl_globals::g_TrainerOneHitKill));
  };

  auto kill_all_enemies = [&](const char* stage_tag, int frame_idx) {
    uint32_t ah = 0U;
    memcpy(&ah, msd + (0x00ad6160U - 0x00ad2a38U), 4U);
    int kcnt = 0;
    while (ah != 0U) {
      uint8_t* a = cl_ptr32_decode<uint8_t>(ah);
      if (!a) break;
      if (a[0x1d0U] == 1U || a[0x1d0U] == 3U) {
        int16_t zero_hp = 0;
        memcpy(a + 0x1e0cU, &zero_hp, 2U);
        ++kcnt;
      }
      memcpy(&ah, a + 0x0cU, 4U);
    }
    soak_log_line(false, "[REAL-ST14] f=%d Zeroed HP on %d %s enemies/bosses\n", frame_idx, kcnt, stage_tag);
  };

  auto capture_and_log_fb = [&](const char* tag, const char* tga_path) {
    cl_soak_request_fb_capture(tga_path);
    CD3DApplication_Render3DEnvironment(fw);
    float nb = -1.0f, luma = -1.0f;
    uint8_t mr = 0U, mg = 0U, mb = 0U;
    uint32_t dip = 0U, up = 0U, tris = 0U;
    const bool ok = cl_soak_take_fb_stats(&nb, &luma, &mr, &mg, &mb, &dip, &up, &tris);
    const struct mallinfo mi = mallinfo();
    SceKernelFreeMemorySizeInfo fmem{};
    fmem.size = sizeof(fmem);
    sceKernelGetFreeMemorySize(&fmem);
    void* sub_d3d = cl_globals::g_TitleSubSprite.tex_handle
        ? CL_TexObj_GetD3DTex(reinterpret_cast<void*>(cl_globals::g_TitleSubSprite.tex_handle))
        : nullptr;
    soak_log_line(false,
        "[REAL-FB:%s] ok=%d nb=%.2f%% luma=%.2f max=(%u,%u,%u) draw(dip=%u up=%u tris=%u) "
        "prdy=%u initr=%u bat=(%u,%u) cust=%u "
        "gm=(%d,%d,%d,%d) mc=(0:%u e:%u f:%u stg:%u) cfg22=(%u,%u,%u,%u,%u,%u,%u) "
        "rt(near=%u alpha=%u bump=%u saver=%u) sub(ld=%u tex=0x%x d3d=%p path='%s') font=(0x%x,0x%x) "
        "fade(ph=%d rgb=(%u,%u,%u) c0=0x%08x qt=%u act=%u) loop=%u paused=%u nl=%u "
        "err=('%s':'%s') mem(vram=%u ram=%u ufree=%d heap=%u)\n",
        tag, ok ? 1 : 0, nb, luma,
        static_cast<unsigned>(mr), static_cast<unsigned>(mg), static_cast<unsigned>(mb),
        static_cast<unsigned>(dip), static_cast<unsigned>(up), static_cast<unsigned>(tris),
        static_cast<unsigned>(cl_globals::g_D3DRenderPrimitiveReady),
        static_cast<unsigned>(cl_globals::g_D3DInitReady),
        static_cast<unsigned>(cl_globals::g_2DBatchActive),
        static_cast<unsigned>(cl_globals::g_2DBatchFvfMode),
        static_cast<unsigned>(cl_globals::g_UseCustomResolution),
        static_cast<int>(gm16[0]), static_cast<int>(gm16[1]), static_cast<int>(gm16[2]), static_cast<int>(gm16[3]),
        static_cast<unsigned>(mc[0]), static_cast<unsigned>(mc[0x0e]), static_cast<unsigned>(mc[0x0f]),
        static_cast<unsigned>(mc[0x10]),
        static_cast<unsigned>(cfg8[0x22]), static_cast<unsigned>(cfg8[0x23]), static_cast<unsigned>(cfg8[0x24]),
        static_cast<unsigned>(cfg8[0x25]), static_cast<unsigned>(cfg8[0x26]), static_cast<unsigned>(cfg8[0x27]),
        static_cast<unsigned>(cfg8[0x28]),
        static_cast<unsigned>(cl_globals::g_CameraNearClampMode),
        static_cast<unsigned>(cl_globals::g_StageEnvAlphaMode),
        static_cast<unsigned>(cl_globals::g_BumpOrDualTexMode),
        static_cast<unsigned>(cl_globals::g_ScreenSaverMode),
        static_cast<unsigned>(cl_globals::g_TitleSubLoaded),
        static_cast<unsigned>(cl_globals::g_TitleSubSprite.tex_handle), sub_d3d,
        cl_globals::g_TitleSubPath,
        static_cast<unsigned>(cl_globals::g_FontTexHandles[0]),
        static_cast<unsigned>(cl_globals::g_FontTexHandles[1]),
        static_cast<int>(cl_globals::g_FadePhase),
        static_cast<unsigned>(cl_globals::g_FadeR),
        static_cast<unsigned>(cl_globals::g_FadeG),
        static_cast<unsigned>(cl_globals::g_FadeB),
        static_cast<unsigned>(cl_globals::g_FadeColors[0]),
        static_cast<unsigned>(cl_globals::g_FadeQuadType),
        static_cast<unsigned>(cl_globals::g_ScreenFadeActive),
        static_cast<unsigned>(cl_globals::g_LoopActiveFlag),
        static_cast<unsigned>(cl_globals::g_LoopPaused),
        static_cast<unsigned>(cl_globals::g_NowLoadingActive_00694d88),
        cl_globals::g_StartupErrorTitle, cl_globals::g_StartupErrorMessage,
        static_cast<unsigned>(vglMemFree(VGL_MEM_VRAM)),
        static_cast<unsigned>(vglMemFree(VGL_MEM_RAM)),
        fmem.size_user, static_cast<unsigned>(mi.uordblks));
  };

  int prev_gm0 = -1, prev_gm1 = -1, prev_gm2 = -1, prev_gm3 = -1;
  int inter_f = 0, scene09_f = 0, st37_f = 0, scene10_f = 0, st38_f = 0, siela_f = 0, st39_f = 0, epi_f = 0;
  int res_gm2_f = 0, res_gm3_f = 0, credits_f = 0;
  bool cap_inter = false;
  bool skipped_scene09 = false, killed_st37 = false, cap_st37 = false;
  bool skipped_scene10 = false, killed_st38 = false, cap_st38 = false;
  bool skipped_siela = false, killed_st39 = false, cap_st39 = false;
  bool cap_epilogue = false, skipped_epilogue = false;
  bool cap_res_fade = false, cap_res_early = false, cap_res_late = false, confirmed_result = false;
  bool cap_credits = false;
  bool trainer_configured = false;
  const uint16_t hp200 = 200U;

  for (int f = 0; f < 6500; ++f) {
    g_soak_pad_pkt2_and = 0xffU;
    g_soak_pad_pkt3_and = 0xffU;
    const int gm0 = static_cast<int>(gm16[0]);
    const int gm1 = static_cast<int>(gm16[1]);
    const int gm2 = static_cast<int>(gm16[2]);
    const int gm3 = static_cast<int>(gm16[3]);
    const uint16_t cmode = *reinterpret_cast<const uint16_t*>(msd + 0x3e0U);
    const uint16_t csub = *reinterpret_cast<const uint16_t*>(msd + 0x3e2U);
    const uint8_t cut_flag = msd[0x00ad6384U - 0x00ad2a38U];
    const uint32_t fcol = *reinterpret_cast<const uint32_t*>(msd + (0x00ad61a8U - 0x00ad2a38U));
    const uint8_t mov_play = CL_Movie_IsPlaying();

    uint32_t inject_trig = 0U;

    // In trainer_arrow_ohk mode, enable Trainer (One-Hit Kill + Freeze HP/SP) + Malice (Arrow) in Intermission
    if (trainer_arrow_ohk && !trainer_configured && gm0 == 2 && gm1 == 14 && gm2 == 0 && gm3 >= 3) {
      trainer_configured = true;
      CLTrainerState& ts = cl_trainer_state();
      ts.enabled = true;
      ts.one_hit_kill = true;
      ts.freeze_health = true;
      ts.freeze_soul = true;
      cl_trainer_apply_frame();
      const uint8_t orig_c1 = mc[0x06];
      const uint8_t orig_c2 = mc[0x07];
      // Ensure Malice (Legion Arrow = id 2) is in Crest 1 (in RAM only, never saved!)
      mc[0x05] |= (1U << 2U);
      if (mc[0x06] != 2U) {
        if (mc[0x07] == 2U) mc[0x07] = orig_c1;
        mc[0x06] = 2U;
      }
      if (mc[0x04] < 1U) mc[0x04] = 1U;
      soak_log_line(false,
          "[OHK-INIT] Enabled Trainer(OHK+HP+SP) orig_crest=(%u,%u) -> now=(%u,%u) owned=0x%02x ohk=%u\n",
          orig_c1, orig_c2, mc[0x06], mc[0x07], mc[0x05], static_cast<unsigned>(cl_globals::g_TrainerOneHitKill));
    }

    // Phase A: Boot -> CAPROGO -> Title -> Load Game (Slot 0)
    if (gm0 != 2) {
      // Wait for CAPROGO/Title settle, then pulse START/Confirm gently to enter LOAD GAME -> Slot 0 -> YES
      if (f >= 90 && (f % 45 == 0)) {
        // Never select New Game (0) if cursor is 1 (LOAD GAME); if Load Yes/No has cursor on NO (1), move LEFT first
        if (work[0x55] == 1U) {
          inject_trig |= 0x8000U; // LEFT -> YES
          soak_log_line(false, "[REAL-ST14] f=%d Title/Load LEFT (work55=1 -> YES)\n", f);
        } else {
          inject_trig |= 0x0800U; // START/CONFIRM
          soak_log_line(false, "[REAL-ST14] f=%d Title/Load START cur=%d mov=%u\n",
                        f, static_cast<int>(cl_globals::g_TitleCursorIdx), mov_play);
        }
      }
    } else if (gm1 == 14 && gm2 == 0) {
      // Phase B: Intermission (Stage 14 case 0)
      if (gm3 >= 3) ++inter_f;
      if (!cap_inter && inter_f == 50) {
        cap_inter = true;
        capture_and_log_fb("INTERMISSION", "ux0:data/chaos_legion/vita_real_inter.tga");
      }
      if (inter_f >= 60 && (inter_f % 35 == 0)) {
        const uint8_t ist = work[0x18];
        const uint8_t isub = work[0x19];
        const uint8_t icur = work[0x4c];
        soak_log_line(false, "[REAL-ST14] f=%d Inter tick ist=%u isub=%u icur=%u yn=%u\n",
                      f, ist, isub, icur, static_cast<unsigned>(work[0x55]));
        if (ist == 1U && isub == 1U) {
          if (icur != 8U) {
            inject_trig |= 0x1000U; // UP once wraps 0 -> 8 (Stage Panel / Next Stage)
          } else {
            inject_trig |= 0x0800U; // Confirm item 8 -> Stage Panel (ist=12)
          }
        } else if (ist == 12U && isub == 1U) {
          if (work[0x55] == 1U) {
            inject_trig |= 0x8000U; // LEFT -> YES
          } else {
            inject_trig |= 0x0800U; // Confirm Stage 14!
          }
        }
      }
    } else if (gm1 == 14) {
      // Keep Sieg alive in combat
      if (gm2 == 3 || gm2 == 5 || gm2 == 7) {
        memcpy(p0 + 0x1e0cU, &hp200, 2U);
      }
      if (gm2 == 2) {
        ++scene09_f;
        if (!skipped_scene09 && scene09_f == 60) {
          inject_trig |= 0x0800U;
          skipped_scene09 = true;
          soak_log_line(false, "[REAL-ST14] f=%d INJECT START skip SCENE09\n", f);
        }
      } else if (gm2 == 3 && cmode == 1U && csub >= 1U) {
        if (cut_flag != 0U && (f % 8 == 0)) inject_trig |= 0x0800U;
        if (cut_flag == 0U) {
          ++st37_f;
          if (!cap_st37 && (fcol == 0U || st37_f == 90)) {
            cap_st37 = true;
            capture_and_log_fb("ST37", "ux0:data/chaos_legion/vita_real_st37.tga");
          }
          if (!killed_st37 && st37_f == 95) {
            killed_st37 = true;
            kill_all_enemies("ST37", f);
          }
        }
      } else if (gm2 == 4) {
        ++scene10_f;
        if (!skipped_scene10 && scene10_f == 60) {
          inject_trig |= 0x0800U;
          skipped_scene10 = true;
          soak_log_line(false, "[REAL-ST14] f=%d INJECT START skip SCENE10\n", f);
        }
      } else if (gm2 == 5 && cmode == 1U && csub >= 1U) {
        if (cut_flag != 0U && (f % 8 == 0)) inject_trig |= 0x0800U;
        if (cut_flag == 0U) {
          ++st38_f;
          if (!cap_st38 && (fcol == 0U || st38_f == 90)) {
            cap_st38 = true;
            capture_and_log_fb("ST38", "ux0:data/chaos_legion/vita_real_st38.tga");
          }
          if (!killed_st38 && st38_f == 95) {
            killed_st38 = true;
            kill_all_enemies("ST38", f);
          }
        }
      } else if (gm2 == 6) {
        ++siela_f;
        if (!skipped_siela && siela_f == 60) {
          inject_trig |= 0x0800U;
          skipped_siela = true;
          soak_log_line(false, "[REAL-ST14] f=%d INJECT START skip SIELA\n", f);
        }
      } else if (gm2 == 7 && cmode == 1U && csub >= 1U) {
        if (cut_flag != 0U && (f % 8 == 0)) inject_trig |= 0x0800U;
        if (cut_flag == 0U) {
          ++st39_f;
          if (trainer_arrow_ohk) {
            const uint8_t summoned = msd[0x00ad2e91U - 0x00ad2a38U];
            if ((st39_f % 30) == 1) {
              log_boss_status("ST39", f);
            }
            // Hold R1 (Lock-on)
            g_soak_pad_pkt3_and &= 0xf7U;
            // Summon Malice (Legion Arrow) via real L1 press if not yet summoned
            if (summoned == 0U && st39_f >= 15 && (st39_f % 20) >= 0 && (st39_f % 20) < 4) {
              g_soak_pad_pkt3_and &= 0xfbU; // L1
            } else if (summoned != 0U) {
              // Command Malice (Legion Arrow) to shoot Siela! Pulse TRIANGLE (Force) & CIRCLE (Assist)
              if ((st39_f % 16) < 4) {
                g_soak_pad_pkt3_and &= 0xefU; // TRIANGLE (Force Attack)
              } else if ((st39_f % 16) >= 8 && (st39_f % 16) < 12) {
                g_soak_pad_pkt3_and &= 0xdfU; // CIRCLE (Legion Attack)
              }
            }
            if (!cap_st39 && st39_f == 65) {
              cap_st39 = true;
              capture_and_log_fb("ST39_ARROW_OHK", "ux0:data/chaos_legion/vita_real_st39.tga");
            }
            // Safety fallback ONLY if Malice couldn't hit Siela within 700 frames (12s)
            if (!killed_st39 && st39_f == 700) {
              killed_st39 = true;
              soak_log_line(false, "[OHK-ST39] Malice did not kill Siela in 700f -> fallback zero HP\n");
              kill_all_enemies("ST39", f);
            }
          } else {
            if (!cap_st39 && st39_f == 45) {
              cap_st39 = true;
              capture_and_log_fb("ST39_SIELA", "ux0:data/chaos_legion/vita_real_st39.tga");
            }
            if (!killed_st39 && st39_f == 60) {
              killed_st39 = true;
              kill_all_enemies("ST39", f);
            }
          }
        }
      } else if (gm2 == 8) {
        ++epi_f;
        if (!cap_epilogue && epi_f == 90) {
          cap_epilogue = true;
          capture_and_log_fb("EPILOGUE_MID", "ux0:data/chaos_legion/vita_real_epilogue.tga");
        }
        // Match exact user skip frame (f=122 in user's cl_diag.log!)
        if (!skipped_epilogue && epi_f == 122) {
          inject_trig |= 0x0800U;
          skipped_epilogue = true;
          soak_log_line(false, "[REAL-ST14] f=%d INJECT START skip EPILOGUE (epi_f=%d mov=%u)\n", f, epi_f, mov_play);
        }
      } else if (gm2 == 9) {
        if (gm3 == 2) {
          ++res_gm2_f;
          if (!cap_res_fade && res_gm2_f == 30) {
            cap_res_fade = true;
            capture_and_log_fb("RESULT_GM3_2", "ux0:data/chaos_legion/vita_real_res_gm3_2.tga");
          }
        } else if (gm3 == 3) {
          ++res_gm3_f;
          if (!cap_res_early && res_gm3_f == 10) {
            cap_res_early = true;
            capture_and_log_fb("RESULT_GM3_3_EARLY", "ux0:data/chaos_legion/vita_real_res_gm3_3_early.tga");
          }
          if (!cap_res_late && res_gm3_f == 120) {
            cap_res_late = true;
            capture_and_log_fb("RESULT_GM3_3_LATE", "ux0:data/chaos_legion/vita_real_res_gm3_3_late.tga");
          }
          if (!confirmed_result && res_gm3_f == 135) {
            inject_trig |= 0x0800U;
            confirmed_result = true;
            soak_log_line(false, "[REAL-ST14] f=%d INJECT START at Result gm3=3\n", f);
          }
        }
      } else if (gm2 == 11) {
        ++credits_f;
        if (!cap_credits && credits_f == 30) {
          cap_credits = true;
          capture_and_log_fb("CREDITS_CASE11", "ux0:data/chaos_legion/vita_real_credits.tga");
          soak_log_line(false, "[REAL-ST14] REACHED_CREDITS_CLEANLY (stopping before save prompt)\n");
          break;
        }
      }
    }

    if (inject_trig != 0U) {
      cl_globals::g_PadBtnTrigArr[0] |= inject_trig;
      cl_globals::g_PadBtnRepeatArr[0] |= inject_trig;
    }

    CD3DApplication_Render3DEnvironment(fw);

    const int ngm0 = static_cast<int>(gm16[0]);
    const int ngm1 = static_cast<int>(gm16[1]);
    const int ngm2 = static_cast<int>(gm16[2]);
    const int ngm3 = static_cast<int>(gm16[3]);
    if (ngm0 != prev_gm0 || ngm1 != prev_gm1 || ngm2 != prev_gm2 ||
        (ngm2 >= 9 && ngm3 != prev_gm3) || (f % 120 == 0)) {
      soak_log_line(false, "[REAL-ST14] f=%d gm=(%d,%d,%d,%d) stg=%u cm=%u csub=%u cut=%u prdy=%u bat=%u loop=%u nl=%u mov=%u drw=%u\n",
                    f, ngm0, ngm1, ngm2, ngm3, static_cast<unsigned>(mc[0x10]),
                    static_cast<unsigned>(*reinterpret_cast<const uint16_t*>(msd + 0x3e0U)),
                    static_cast<unsigned>(*reinterpret_cast<const uint16_t*>(msd + 0x3e2U)),
                    static_cast<unsigned>(msd[0x00ad6384U - 0x00ad2a38U]),
                    static_cast<unsigned>(cl_globals::g_D3DRenderPrimitiveReady),
                    static_cast<unsigned>(cl_globals::g_2DBatchActive),
                    static_cast<unsigned>(cl_globals::g_LoopActiveFlag),
                    static_cast<unsigned>(cl_globals::g_NowLoadingActive_00694d88),
                    static_cast<unsigned>(CL_Movie_IsPlaying()),
                    static_cast<unsigned>(cl_globals::g_D3DDrawCallCount));
      prev_gm0 = ngm0; prev_gm1 = ngm1; prev_gm2 = ngm2; prev_gm3 = ngm3;
    }
  }
  soak_log_line(false, "[REAL-ST14] DONE gm=(%d,%d,%d,%d) inter=%d st37=%d st38=%d st39=%d epi=%d res2=%d res3=%d cred=%d\n",
                static_cast<int>(gm16[0]), static_cast<int>(gm16[1]),
                static_cast<int>(gm16[2]), static_cast<int>(gm16[3]),
                inter_f, st37_f, st38_f, st39_f, epi_f, res_gm2_f, res_gm3_f, credits_f);
  CL_MainGameShutdown();
}
#endif // CL_VITA3K_SOAK_TEST

} // namespace

namespace cl_decomp {
extern void cl_plat_close_logs(void);
extern void cl_vita_vfs_bigalloc_init(void);
extern void cl_vita_vfs_bigalloc_log_stats(void);
}

extern "C" {
// Memory budget under ATTRIBUTE2=12 (365 MiB MAIN):
//   144 MiB newlib heap + 48 MiB VFS bigalloc USER_RW arena (192 MiB total) + 4 MiB sceLibc + 4 MiB main stack.
__attribute__((used)) unsigned int sceUserMainThreadStackSize = 4U * 1024U * 1024U; // 4 MiB main thread stack
__attribute__((used)) unsigned int _newlib_heap_size_user     = 144U * 1024U * 1024U; // 144 MiB Newlib heap
__attribute__((used)) unsigned int sceLibcHeapSize            = 4U * 1024U * 1024U; // 4 MiB Sony libc heap
}

int main(int argc, char* argv[]) {
  (void)argc;
  (void)argv;

  scePowerSetArmClockFrequency(444);
  scePowerSetBusClockFrequency(222);
  scePowerSetGpuClockFrequency(222);
  scePowerSetGpuXbarClockFrequency(166);

  cl_vita::cpu_placement_init();
  cl_vita::cpu_register_current_thread("cl_main", cl_vita::ThreadRole::Main, cl_vita::CpuCore::User0);
  // Pre-allocate the 48 MiB VFS bigalloc USER_RW arena BEFORE vglInitWithCustomThreshold
  // claims remaining user RAM (144 MiB newlib + 48 MiB bigalloc = 192 MiB total budget).
  cl_decomp::cl_vita_vfs_bigalloc_init();

  sceCtrlSetSamplingMode(SCE_CTRL_MODE_ANALOG_WIDE);
  sceTouchSetSamplingState(SCE_TOUCH_PORT_BACK, SCE_TOUCH_SAMPLING_STATE_START);

  cl_vita::audio_init(44100);
  cl_vita::cpu_apply_pinning(cl_vita::cpu_pinning_requested());
  cl_vita::cpu_placement_log_census();
  cl_decomp::cl_plat_diag_log("boot ok clocks=(%d,%d,%d,%d)",
                              scePowerGetArmClockFrequency(),
                              scePowerGetBusClockFrequency(),
                              scePowerGetGpuClockFrequency(),
                              scePowerGetGpuXbarClockFrequency());
  cl_decomp::CL_Sound_InitSystem();
  cl_decomp::CL_Movie_InitSystem();
  cl_decomp::cl_trainer_reset_default();
  cl_decomp::CL_Player_EnsureActorDescs();
  cl_decomp::CL_Enemy_EnsureActorDescs();

  void* fw = cl_globals::g_MainFrameworkBuf;
  cl_decomp::MT_MAIN_FRAMEWORK_ResetFlags(fw);
  cl_globals::g_MainFrameworkBuf[0x2a5a5] = 1; // initial window active focus
  cl_globals::g_SubFrameworkMgr = reinterpret_cast<uintptr_t>(fw);

#ifdef CL_VITA3K_SOAK_TEST
  {
    SceUID ohk_fd  = sceIoOpen("ux0:data/chaos_legion/soak_trainer_arrow_st14.flag", SCE_O_RDONLY, 0);
    SceUID real_fd = (ohk_fd < 0) ? sceIoOpen("ux0:data/chaos_legion/soak_real_save_st14.flag", SCE_O_RDONLY, 0) : -1;
    SceUID st14_fd = (ohk_fd < 0 && real_fd < 0) ? sceIoOpen("ux0:data/chaos_legion/soak_stage14_skip.flag", SCE_O_RDONLY, 0) : -1;
    if (ohk_fd >= 0) {
      sceIoClose(ohk_fd);
      run_real_save_stage14_repro(fw, true);
    } else if (real_fd >= 0) {
      sceIoClose(real_fd);
      run_real_save_stage14_repro(fw, false);
    } else if (st14_fd >= 0) {
      sceIoClose(st14_fd);
      run_stage14_skip_repro(fw);
    } else {
      run_soak_all_stages(fw);
    }
  }
#else
  if (cl_decomp::cl_vita_verify_3d_enabled()) {
    run_verify_3d_stage_and_sieg(fw);
  } else {
    sceClibPrintf("[CL-DECOMP] Booting Chaos Legion Decomp via CL_WinMain (M1.4c)...\n");
    char empty_cmd[] = "";
    cl_decomp::CL_WinMain(nullptr, nullptr, empty_cmd, 1);
  }
#endif

  cl_decomp::CL_Title_StopMovie();
  cl_vita::audio_shutdown();
  cl_decomp::cl_vita_d3d_shutdown();
  cl_decomp::cl_vita_vfs_bigalloc_log_stats();
  cl_decomp::cl_plat_close_logs();
  sceKernelExitProcess(0);
  return 0;
}
