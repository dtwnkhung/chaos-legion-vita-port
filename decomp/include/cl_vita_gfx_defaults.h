#pragma once

#include "cl_globals.h"
#include "cl_types.h"

namespace cl_decomp {

#if defined(CL_VITA) || defined(CL_HOST_TEST)

// Syncs derived D3D8 render-mode globals from the 5 in-game OPTIONS -> GRAPHIC
// runtime globals on PS Vita, matching CL_Unk004e2df0 (0x004e2df0) and
// CL_D3D_InitOffscreenTargets004e2050 (0x004e2050) without triggering Win32
// IDirect3DDevice8::Reset / GetBackBuffer COM calls.
inline void cl_plat_d3d_sync_render_opts(void) {
  if (cl_globals::g_BumpOrDualTexMode == 2U) {
    cl_globals::g_D3DTexPixelMode = 2U;
    cl_globals::g_D3DShaderCapMode = 3U;
  } else {
    cl_globals::g_D3DTexPixelMode = 0U;
    cl_globals::g_D3DShaderCapMode = 1U;
  }
  cl_globals::g_D3DInitReady = (cl_globals::g_CameraNearClampMode == 1U) ? 1U : 0U;
  cl_globals::g_Unk00ad9f18 = 1U;
}

// Initializes all PS Vita runtime graphics globals to Low / Off before
// CL_MainGameInit / CL_Title_ApplyBootConfig run.
inline void cl_plat_init_vita_low_gfx_state(void) {
  cl_globals::g_D3DShadowMapCap_005d6364 = 0;   // Shadow = LOW (0x005d6364)
  cl_globals::g_CameraNearClampMode = 0U;       // Effect = OFF (0x005d635c)
  cl_globals::g_D3DSoftShadowCap_005d6360 = 0;  // Focus Blur = OFF (0x005d6360)
  cl_globals::g_StageEnvAlphaMode = 0U;         // CharacterQuality = LOW (0x005d636c)
  cl_globals::g_BumpOrDualTexMode = 0U;         // Lighting Model = LOW (0x005d6368)
  cl_plat_d3d_sync_render_opts();
}

// Applies PS Vita default Low graphics quality settings to g_GameConfig[0x23..0x28]
// (and syncs runtime globals). Called under #ifdef CL_VITA from
// CL_DisplayConfig_SetDefaults (0x00405060) so both fresh boot (no CL_UDSYS.DAT)
// and OPTIONS -> GRAPHIC -> DEFAULT select Low / Off across all 5 graphics options.
inline void cl_plat_apply_vita_low_gfx_defaults(uint8_t* cfg48) {
  if (cfg48 != nullptr) {
    cfg48[0x23] = 0U;  // Shadow           (0x00ad0433): 0=LOW, 1=MID, 2=HIGH
    cfg48[0x24] = 0U;  // Effect           (0x00ad0434): 0=OFF, 1=ON
    cfg48[0x25] = 0U;  // Focus Blur       (0x00ad0435): 0=OFF, 1=ON
    cfg48[0x26] = 0U;  // CharacterQuality (0x00ad0436): 0=LOW, 2=HIGH
    cfg48[0x28] = 0U;  // Lighting Model   (0x00ad0438): 0=LOW, 2=HIGH
  }
  cl_plat_init_vita_low_gfx_state();
}

#endif

}  // namespace cl_decomp
