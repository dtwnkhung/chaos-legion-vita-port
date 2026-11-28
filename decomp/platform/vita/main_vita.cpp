#include "cl_types.h"
#include "cl_globals.h"
#include "cl_platform.h"
#include "d3d8_shim.h"
#include "cl_trainer.h"
#include "audio/dsound_vita.h"
#include <psp2/ctrl.h>
#include <psp2/kernel/clib.h>
#include <psp2/kernel/processmgr.h>
#include <psp2/power.h>
#include <psp2/touch.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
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

} // namespace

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

  if (cl_decomp::cl_vita_verify_3d_enabled()) {
    run_verify_3d_stage_and_sieg(fw);
  } else {
    sceClibPrintf("[CL-DECOMP] Booting Chaos Legion Decomp via CL_WinMain (M1.4c)...\n");
    char empty_cmd[] = "";
    cl_decomp::CL_WinMain(nullptr, nullptr, empty_cmd, 1);
  }

  cl_decomp::CL_Title_StopMovie();
  cl_vita::audio_shutdown();
  cl_decomp::cl_vita_d3d_shutdown();
  sceKernelExitProcess(0);
  return 0;
}
