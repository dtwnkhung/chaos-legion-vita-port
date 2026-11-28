#include "cl_types.h"
#include "cl_globals.h"
#include "cl_platform.h"
#include "cl_d3d_shader_table.h"
#include <stdio.h>
#include <string.h>

namespace cl_decomp {

extern "C" int32_t CL_CDECL CL_D3D_CompileShaderMem(
    void* dev, const char* src, uint32_t* out_handle, int32_t shader_type, const uint32_t* decl);

namespace {

// helper: shared D3D8 vertex shader single-slot compiler shim
inline void compile_vs_slot(const CLVertexShaderEntry (&entries)[2], uint32_t* host_arr, uint32_t win32_addr, int slot) {
  void* dev = reinterpret_cast<void*>(CL_GLOBAL_VAR(uintptr_t, g_D3DDeviceGlobal, 0x00b4dbd0));
#if defined(CL_WIN32_HOOK)
  (void)host_arr;
  uint32_t* arr = reinterpret_cast<uint32_t*>(static_cast<uintptr_t>(win32_addr));
#else
  (void)win32_addr;
  uint32_t* arr = host_arr;
#endif
  if (arr[slot] == 0U && entries[slot].src && entries[slot].src[0] != '\0') {
    CL_D3D_CompileShaderMem(dev, entries[slot].src, &arr[slot], 0, entries[slot].decl);
  }
}

} // namespace

// 0x00548810 FUN_00548810 (CL_D3D_CompileShaderMem)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_D3D_CompileShaderMem(
    void* dev, const char* src, uint32_t* out_handle, int32_t shader_type, const uint32_t* decl) {
  const uint32_t sw_flag = CL_GLOBAL_VAR(uint32_t, g_SceneStageModeFlag, 0x01b888fc);
  const uint32_t usage = (sw_flag != 0U) ? 0x10U : 0U;
  const int32_t hr = cl_plat_d3d_assemble_shader(dev, src, 0, shader_type, decl, usage, out_handle);
  if (hr >= 0 && shader_type == 0 && (usage & 0x10U) != 0U && *out_handle < 0x10000U) {
    uint8_t* custom = CL_GLOBAL_PTR(uint8_t, g_D3DShaderIsCustom, 0x01b77828);
    custom[*out_handle] = 1U;
  }
  return hr;
}

// 0x005488e0 FUN_005488e0 (CL_D3D_CompileShaderFile)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_D3D_CompileShaderFile(
    void* dev, const char* filename, uint32_t* out_handle, int32_t shader_type, const uint32_t* decl) {
  char full_path[260]{};
  snprintf(full_path, sizeof(full_path), "c:\\lws2mdl\\redboots\\shader_src\\%s", filename);
  const uint32_t sw_flag = CL_GLOBAL_VAR(uint32_t, g_SceneStageModeFlag, 0x01b888fc);
  const uint32_t usage = (sw_flag != 0U) ? 0x10U : 0U;
  const int32_t hr = cl_plat_d3d_assemble_shader(dev, full_path, 1, shader_type, decl, usage, out_handle);
  if (hr >= 0 && shader_type == 0 && (usage & 0x10U) != 0U && *out_handle < 0x10000U) {
    uint8_t* custom = CL_GLOBAL_PTR(uint8_t, g_D3DShaderIsCustom, 0x01b77828);
    custom[*out_handle] = 1U;
  }
  return hr;
}

#if defined(CL_WIN32_HOOK)
#define CL_SH_PTR(var) nullptr
#define CL_SH_ADDR(var) reinterpret_cast<uint32_t*>(0)
#else
#define CL_SH_PTR(var) (cl_globals::var)
#define CL_SH_ADDR(var) (&cl_globals::var)
#endif

// 0x005489e0 FUN_005489e0 (CL_D3D_InitShaders)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3D_InitShaders(void) {
  uint8_t* custom = CL_GLOBAL_PTR(uint8_t, g_D3DShaderIsCustom, 0x01b77828);
  memset(custom, 0, 0x10000U);

  void* dev = reinterpret_cast<void*>(CL_GLOBAL_VAR(uintptr_t, g_D3DDeviceGlobal, 0x00b4dbd0));
  uint32_t shadow_vol_decl[5];
  shadow_vol_decl[0] = 0x20000000U;
  shadow_vol_decl[1] = 0x40020000U;
  shadow_vol_decl[2] = 0x40020001U;
  shadow_vol_decl[3] = 0x40010002U;
  shadow_vol_decl[4] = 0xffffffffU;
  uint32_t* shadow_vol = &CL_GLOBAL_VAR(uint32_t, g_D3DVSShadowVolume, 0x01b87880);
  if (*shadow_vol == 0U) {
    CL_D3D_CompileShaderFile(dev, kShadowVolFile, shadow_vol, 0, shadow_vol_decl);
  }

  for (int slot = 0; slot < 2; ++slot) {
    compile_vs_slot(kVS_g_D3DShadowShaderIds,      CL_SH_PTR(g_D3DShadowShaderIds),      0x01b87828, slot);
    compile_vs_slot(kVS_g_D3DShadowSpecShaderIds,  CL_SH_PTR(g_D3DShadowSpecShaderIds),  0x01b87830, slot);
    compile_vs_slot(kVS_g_D3DBasicShaderIds,       CL_SH_PTR(g_D3DBasicShaderIds),       0x01b87838, slot);
    compile_vs_slot(kVS_g_D3DBasicSpecShaderIds,   CL_SH_PTR(g_D3DBasicSpecShaderIds),   0x01b87840, slot);
    compile_vs_slot(kVS_g_D3DBumpShaderIds,        CL_SH_PTR(g_D3DBumpShaderIds),        0x01b87848, slot);
    compile_vs_slot(kVS_g_D3DBumpSpecShaderIds,    CL_SH_PTR(g_D3DBumpSpecShaderIds),    0x01b87850, slot);
    compile_vs_slot(kVS_g_D3DBumpDiffuseShaderIds, CL_SH_PTR(g_D3DBumpDiffuseShaderIds), 0x01b87858, slot);
    compile_vs_slot(kVS_g_D3DEnvShaderIds,         CL_SH_PTR(g_D3DEnvShaderIds),         0x01b87868, slot);
    compile_vs_slot(kVS_g_D3DEnvSpecShaderIds,     CL_SH_PTR(g_D3DEnvSpecShaderIds),     0x01b87870, slot);
    compile_vs_slot(kVS_g_D3DSpecBumpShaderIds,    CL_SH_PTR(g_D3DSpecBumpShaderIds),    0x01b87878, slot);
    compile_vs_slot(kVS_g_D3DShader8888,           CL_SH_PTR(g_D3DShader8888),           0x01b87888, slot);
    compile_vs_slot(kVS_g_D3DShader8890,           CL_SH_PTR(g_D3DShader8890),           0x01b87890, slot);
    compile_vs_slot(kVS_g_D3DShader8898,           CL_SH_PTR(g_D3DShader8898),           0x01b87898, slot);
    compile_vs_slot(kVS_g_D3DShader88a0,           CL_SH_PTR(g_D3DShader88a0),           0x01b878a0, slot);
    compile_vs_slot(kVS_g_D3DShader88a8,           CL_SH_PTR(g_D3DShader88a8),           0x01b878a8, slot);
    compile_vs_slot(kVS_g_D3DShader88b0,           CL_SH_PTR(g_D3DShader88b0),           0x01b878b0, slot);
    compile_vs_slot(kVS_g_D3DShader88b8,           CL_SH_PTR(g_D3DShader88b8),           0x01b878b8, slot);
    compile_vs_slot(kVS_g_D3DShader88c0,           CL_SH_PTR(g_D3DShader88c0),           0x01b878c0, slot);
  }

  struct PSEntry { uint32_t* host; uint32_t addr; const char* src; };
  const char* dyn_ps = CL_GLOBAL_PTR(char, g_D3DCustomPSAsmBuf, 0x01b888f0);
  const PSEntry ps_entries[] = {
    { CL_SH_ADDR(g_D3DPSBumpPow16),         0x01b878d4U, kPS_g_D3DPSBumpPow16 },
    { CL_SH_ADDR(g_D3DPSBumpSpec),          0x01b878d8U, kPS_g_D3DPSBumpSpec },
    { CL_SH_ADDR(g_D3DPSBumpNoSpec),        0x01b878ccU, kPS_g_D3DPSBumpNoSpec },
    { CL_SH_ADDR(g_D3DPSBump),              0x01b878d0U, kPS_g_D3DPSBump },
    { CL_SH_ADDR(g_D3DPSDiffuse3LightBump), 0x01b878e0U, dyn_ps },
    { CL_SH_ADDR(g_D3DPSDiffuse3Light),     0x01b878dcU, kPS_g_D3DPSDiffuse3Light },
    { CL_SH_ADDR(g_D3DPSEnvBump),           0x01b878e4U, kPS_g_D3DPSEnvBump },
    { CL_SH_ADDR(g_D3DPSShadowMap),         0x01b878e8U, kPS_g_D3DPSShadowMap },
    { CL_SH_ADDR(g_D3DPSShadowClear),       0x01b878ecU, kPS_g_D3DPSShadowClear },
  };
#undef CL_SH_PTR
#undef CL_SH_ADDR
  for (size_t i = 0; i < sizeof(ps_entries) / sizeof(ps_entries[0]); ++i) {
#if defined(CL_WIN32_HOOK)
    uint32_t* slot = reinterpret_cast<uint32_t*>(static_cast<uintptr_t>(ps_entries[i].addr));
#else
    uint32_t* slot = ps_entries[i].host;
#endif
    if (*slot == 0U && ps_entries[i].src && ps_entries[i].src[0] != '\0') {
      CL_D3D_CompileShaderMem(dev, ps_entries[i].src, slot, 1, nullptr);
    }
  }
}

// 0x00549460 FUN_00549460 (CL_D3D_ClearFogVertexShaderConst)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3D_ClearFogVertexShaderConst(void) {
  if (CL_GLOBAL_VAR(uint32_t, g_SceneStageModeFlag, 0x01b888fc) == 0U) {
    return;
  }
  const uintptr_t dev_addr = CL_GLOBAL_VAR(uintptr_t, g_D3DDeviceGlobal, 0x00b4dbd0);
  void* dev = reinterpret_cast<void*>(dev_addr);
  void** vt = *reinterpret_cast<void***>(dev);
  typedef int32_t (CL_STDCALL *PFN)(void*, uint32_t, uint32_t);
  reinterpret_cast<PFN>(vt[0xc8 / 4])(dev, 0x99U, 0U);
}

} // namespace cl_decomp
