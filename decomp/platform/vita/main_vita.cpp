#include "cl_types.h"
#include "cl_globals.h"
#include "cl_platform.h"
#include "d3d8_shim.h"
#include "cl_trainer.h"
#include "cl_vita_gfx_defaults.h"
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
      cl_plat_d3d_present(dev);
    }
    cl_globals::g_PadBtnTrigArr[0] = 0U;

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

    soak_log_line(false, "[SOAK] ST%02u OK load_steps=%d actors=%d\n",
                  static_cast<unsigned>(st), load_steps, actor_cnt);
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
#endif // CL_VITA3K_SOAK_TEST

} // namespace

extern "C" {
__attribute__((used)) unsigned int sceUserMainThreadStackSize = 2U * 1024U * 1024U; // 2 MiB main thread stack on PS Vita
__attribute__((used)) unsigned int _newlib_heap_size_user = 192U * 1024U * 1024U;   // 192 MiB Newlib heap (Extended Memory Mode ATTRIBUTE2=12)
}

int main(int argc, char* argv[]) {
  (void)argc;
  (void)argv;

  scePowerSetArmClockFrequency(444);
  scePowerSetBusClockFrequency(222);
  scePowerSetGpuClockFrequency(222);
  scePowerSetGpuXbarClockFrequency(166);
  sceClibPrintf("[CL-DECOMP] Clocks: ARM=%dMHz BUS=%dMHz GPU=%dMHz XBAR=%dMHz\n",
                scePowerGetArmClockFrequency(), scePowerGetBusClockFrequency(),
                scePowerGetGpuClockFrequency(), scePowerGetGpuXbarClockFrequency());
  sceCtrlSetSamplingMode(SCE_CTRL_MODE_ANALOG_WIDE);
  sceTouchSetSamplingState(SCE_TOUCH_PORT_BACK, SCE_TOUCH_SAMPLING_STATE_START);

  cl_vita::audio_init(44100);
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
  run_soak_all_stages(fw);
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
  sceKernelExitProcess(0);
  return 0;
}
