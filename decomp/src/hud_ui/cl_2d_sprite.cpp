#include "cl_types.h"
#include "cl_globals.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

namespace cl_decomp {

extern "C" float     CL_CDECL CL_ConvertDepthIndexToZ(int32_t z_idx);
extern "C" void      CL_CDECL CL_D3D_SetStateFlag(uint32_t op, int32_t val);
extern "C" void      CL_CDECL CL_GsBlend_Apply(uint64_t gs_alpha);
extern "C" void      CL_CDECL CL_GsTest_Apply(uint64_t gs_test);
extern "C" void      CL_CDECL CL_D3D_Apply2DFlags(uint32_t flags);
extern "C" void      CL_CDECL CL_D3D_ApplyTexBlend(int32_t mode);
extern "C" void      CL_CDECL CL_D3D_RestoreDefaultStatesAfterUI(void);
extern "C" void      CL_CDECL CL_NoOpLog(void);
extern "C" uint32_t  CL_CDECL CL_Movie_HasPlayableMask(uint32_t seq_id);
extern "C" uint8_t   CL_CDECL CL_Movie_TryPlaySequenceStep(uint8_t seq_id, uint32_t trig_buttons);
extern "C" void      CL_CDECL CL_2D_BeginBatch(uint32_t prim_type, int32_t fvf_mode);
extern "C" void      CL_CDECL CL_2D_FlushBatch(void);
extern "C" uint32_t  CL_CDECL CL_2D_EmitVerticesScaled(
    int32_t prim_type, int32_t fvf_mode, const void* verts, int32_t vert_count, uint8_t half_px_bias);
extern "C" uintptr_t CL_CDECL CL_2DTex_LoadFile(const char* path, uint32_t flags);
extern "C" void      CL_CDECL CL_2DTex_FreeHandle(uintptr_t tex_handle);
extern "C" void      CL_CDECL CL_2DTex_ReleaseByPath(const char* path);
extern "C" void      CL_CDECL CL_2DTex_Bind(uintptr_t tex_handle);
extern "C" uint32_t  CL_CDECL CL_2DTex_GetSize(uintptr_t tex_handle, int32_t* out_wh);
extern "C" void      CL_CDECL CL_SetStartupError(const char* title, const char* msg);
extern "C" int32_t   CL_CDECL CL_Title_Movie_Tick(int32_t state);
extern "C" uint32_t  CL_CDECL CL_ScreenFade_RunOutFrame(void);
extern "C" uint32_t  CL_CDECL CL_ScreenFade_RunInFrame(uint8_t step);

namespace {

struct CLFontDescEntry {
  const char* path;
  int32_t     reserved[5];
  int32_t     char_w;
  int32_t     char_h;
  int32_t     cols;
  int32_t     pad24;
};

static const CLFontDescEntry kFontDescs[2] = {
  { "TIM\\COCK\\CCFNT00.TM2",  {0, 0, 0, 0, 0}, 128, 256, 16, 0 },
  { "TIM\\INTER\\IFT00_04.TM2", {0, 0, 0, 0, 0}, 128, 256, 16, 0 },
};

static const char* const kTitlePicPaths[5] = {
  "TIM\\TITLE\\TitleBG.tm2",
  "TIM\\TITLE\\TitShadow.tm2",
  "TIM\\TITLE\\PStButton.tm2",
  "TIM\\TITLE\\TitLights.tm2",
  "TIM\\TITLE\\TitCursor.tm2",
};

static const int16_t kFadeStripCoords[4][6] = {
  {   0,   0,   0, 224, 256,   0 },
  {   0, 448,   0, 224, 256, 448 },
  { 512,   0, 512, 224, 256,   0 },
  { 512, 448, 512, 224, 256, 448 },
};

// helper: compute title sprite pulsing alpha from sin(rad) * amp + bias
inline uint8_t title_pulse_alpha(float rad, float amp, float bias) {
  return static_cast<uint8_t>(static_cast<int32_t>(sinf(rad) * amp) + static_cast<int32_t>(bias));
}

// helper: compute title arrow pulsing alpha from 0x80 - trunc(sin(rad) * -32)
inline uint8_t title_arrow_alpha(float rad) {
  const int32_t d = static_cast<int32_t>(sinf(rad) * -32.0f);
  return static_cast<uint8_t>(0x80 - d);
}

// helper: pack 4 vertices for a fullscreen fade strip quad
inline void pack_fade_strip_verts(float* v, const int16_t* sc, const uint32_t* cols, float z) {
  const float xs[4] = { static_cast<float>(sc[0]), static_cast<float>(sc[2]), static_cast<float>(sc[4]), 256.0f };
  const float ys[4] = { static_cast<float>(sc[1]), static_cast<float>(sc[3]), static_cast<float>(sc[5]), 224.0f };
  for (int k = 0; k < 4; ++k) {
    float* fp = v + k * 11;
    const uint32_t c = cols[k];
    fp[0] = xs[k]; fp[1] = ys[k]; fp[2] = z; fp[3] = 1.0f;
    fp[4] = static_cast<float>(c & 0xffU) * 0.00390625f;
    fp[5] = static_cast<float>((c >> 8) & 0xffU) * 0.00390625f;
    fp[6] = static_cast<float>((c >> 16) & 0xffU) * 0.00390625f;
    fp[7] = static_cast<float>((c >> 24) & 0xffU) * 0.0078125f;
    fp[8] = 0.0f; fp[9] = 0.0f; fp[10] = 1.0f;
  }
}

// helper: D3D8 SetRenderState shim for 2D sprite rendering
inline void d3d_set_rs_2d(uint32_t state, uint32_t val) {
  uintptr_t dev_addr = CL_GLOBAL_VAR(uintptr_t, g_D3DDeviceGlobal, 0x00b4dbd0);
  if (!dev_addr) return;
  void* dev = reinterpret_cast<void*>(dev_addr);
  void** vt = *reinterpret_cast<void***>(dev);
  typedef int32_t (CL_STDCALL *PFN)(void*, uint32_t, uint32_t);
  reinterpret_cast<PFN>(vt[200 / 4])(dev, state, val);
}

// helper: title sprite slot global accessor
inline CL2DSprite* title_sprite_slot(int idx) {
#if defined(CL_WIN32_HOOK)
  return reinterpret_cast<CL2DSprite*>(0x006776e0 + static_cast<size_t>(idx) * 0x68U);
#else
  return &cl_globals::g_TitleSprites[idx];
#endif
}

// helper: bitmap font texture handle array accessor
inline uintptr_t* font_tex_slots() {
#if defined(CL_WIN32_HOOK)
  return reinterpret_cast<uintptr_t*>(0x006776d4);
#else
  return cl_globals::g_FontTexHandles;
#endif
}

} // namespace

// 0x0042b890 FUN_0042b890 (CL_Font_ReleaseAll)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Font_ReleaseAll(void) {
  uintptr_t* slots = font_tex_slots();
  for (int i = 0; i < 2; ++i) {
    slots[i] = 0;
    CL_2DTex_ReleaseByPath(kFontDescs[i].path);
  }
}

// 0x0042b8c0 FUN_0042b8c0 (CL_Font_Load)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Font_Load(int32_t font_id) {
  if (font_id < 0 || font_id > 1) {
    char msg[256]{};
    snprintf(msg, sizeof(msg), "id_err[%d]", font_id);
    CL_SetStartupError("load_string_sys()", msg);
    return;
  }
  uintptr_t* slots = font_tex_slots();
  if (slots[font_id] == 0) {
    slots[font_id] = CL_2DTex_LoadFile(kFontDescs[font_id].path, 0U);
  }
}

// 0x0042ce80 FUN_0042ce80 (CL_Font_DrawStringEx)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Font_DrawStringEx(
    int32_t font_id, int32_t x_fp4, int32_t y_fp4, uint32_t z_idx,
    uint32_t color, uint32_t color_hi, const char* text, uint8_t flags) {
  (void)color_hi;
  if (font_id < 0 || font_id > 1) {
    char msg[256]{};
    snprintf(msg, sizeof(msg), "id err(%d)", font_id);
    CL_SetStartupError("disp_msg()", msg);
    return;
  }
  uintptr_t* slots = font_tex_slots();
  if (slots[font_id] == 0 || text == nullptr) { /* 0x42cec4: test %esi,%esi; je 0x42d1de */
    return;
  }
  const int32_t cw = kFontDescs[font_id].char_w;
  const int32_t ch = kFontDescs[font_id].char_h;
  const int32_t cols = kFontDescs[font_id].cols;
  if ((flags & 1U) != 0U) {
    x_fp4 -= static_cast<int32_t>(strlen(text)) * cw;
  }

  CL_D3D_Apply2DFlags(0x156U);
  CL_2DTex_Bind(slots[font_id]);
  CL_D3D_ApplyTexBlend(0);

  float v[18]{};
  v[3] = static_cast<float>(color & 0xffU) * 0.0078125f;
  v[4] = static_cast<float>((color >> 8) & 0xffU) * 0.0078125f;
  v[5] = static_cast<float>((color >> 16) & 0xffU) * 0.0078125f;
  v[6] = static_cast<float>((color >> 24) & 0xffU) * 0.0078125f;
  v[12] = v[3];
  v[13] = v[4];
  v[14] = v[5];
  v[15] = v[6];

  CL_2D_BeginBatch(4U, 4);
  int32_t cur_x = x_fp4 - 8;
  const char* p = text;
  while (*p != '\0') {
    const int32_t c = static_cast<unsigned char>(*p);
    if (c != 0x20) {
      const int32_t glyph_w = cw + 0x20;
      const int32_t u0_px = (c % cols) * glyph_w + 0x10;
      const int32_t v0_px = (c / cols) * ch + 8;
      const float z = CL_ConvertDepthIndexToZ(static_cast<int32_t>(z_idx));
      v[0] = static_cast<float>(cur_x) * 0.0625f;
      v[1] = static_cast<float>(y_fp4 - 8) * 0.0625f;
      v[2] = z;
      v[9]  = static_cast<float>(cur_x + glyph_w) * 0.0625f;
      v[10] = static_cast<float>(y_fp4 + ch - 0x10 - 8) * 0.0625f;
      v[11] = z;
      const int32_t u_left  = ((flags & 2U) == 0U) ? u0_px : (u0_px + glyph_w);
      const int32_t u_right = ((flags & 2U) == 0U) ? (u0_px + glyph_w) : u0_px;
      v[7]  = static_cast<float>(u_left) * 0.0625f;
      v[8]  = static_cast<float>(v0_px) * 0.0625f;
      v[16] = static_cast<float>(u_right) * 0.0625f;
      v[17] = static_cast<float>(v0_px + ch - 0x10) * 0.0625f;
      CL_2D_EmitVerticesScaled(4, 4, v, 2, 0U);
    }
    cur_x += cw;
    ++p;
  }
  CL_2D_FlushBatch();
}

// 0x0042d1f0 FUN_0042d1f0 (CL_Font_DrawStringAligned)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Font_DrawStringAligned(
    uint32_t color, int32_t x, int32_t y, uint32_t align_flags, const char* text) {
  const int32_t len = static_cast<int32_t>(strlen(text));
  if ((align_flags & 0x10U) != 0U) {
    x += (0x200 - len * 8) >> 1;
  }
  if ((align_flags & 0x100U) != 0U) {
    x -= len * 8;
  }
  const uint32_t color_hi = (static_cast<int32_t>(color) < 0) ? 0xffffffffU : 0U;
  CL_Font_DrawStringEx(1, x << 4, y << 4, 0xfffdU, color, color_hi, text, 0U);
}

// 0x0042d330 FUN_0042d330 (CL_GsBlend_ApplySimple)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_GsBlend_ApplySimple(uint32_t lo, uint32_t hi) {
  const uint64_t v = static_cast<uint64_t>(lo) | (static_cast<uint64_t>(hi) << 32);
  CL_GsBlend_Apply(v);
}

// 0x0042d320 FUN_0042d320
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_GsBlend_Set0x48(void) {
  CL_GsBlend_ApplySimple(0x48U, 0U);
}

// 0x0042d350 FUN_0042d350
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_GsBlend_Set0x44(void) {
  CL_GsBlend_ApplySimple(0x44U, 0U);
}

// 0x0042d3d0 FUN_0042d3d0 (CL_2DSprite_SetRGB)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_2DSprite_SetRGB(void* spr_ptr, uint8_t r, uint8_t g, uint8_t b) {
  if (!spr_ptr) return; /* 0x42d3d4: test %eax,%eax; je 0x42d442 */
  auto* spr = reinterpret_cast<CL2DSprite*>(spr_ptr);
  spr->verts[3]  = static_cast<float>(r) * 0.0078125f;
  spr->verts[4]  = static_cast<float>(g) * 0.0078125f;
  spr->verts[5]  = static_cast<float>(b) * 0.0078125f;
  spr->verts[12] = spr->verts[3];
  spr->verts[13] = spr->verts[4];
  spr->verts[14] = spr->verts[5];
}

// 0x0042d450 FUN_0042d450 (CL_2DSprite_SetAlpha)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_2DSprite_SetAlpha(void* spr_ptr, uint8_t alpha) {
  if (!spr_ptr) return; /* 0x42d454: test %ecx,%ecx; je 0x42d48c */
  auto* spr = reinterpret_cast<CL2DSprite*>(spr_ptr);
  float a = static_cast<float>(alpha) * 0.0078125f;
  if (a > 1.0f) a = 1.0f;
  spr->verts[6]  = a;
  spr->verts[15] = a;
}

// 0x0042d390 FUN_0042d390 (CL_2DSprite_SetColor)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_2DSprite_SetColor(
    void* spr_ptr, uint8_t r, uint8_t g, uint8_t b, uint8_t a) {
  if (!spr_ptr) return; /* 0x42d395: test %esi,%esi; je 0x42d3c1 */
  auto* spr = reinterpret_cast<CL2DSprite*>(spr_ptr);
  CL_2DSprite_SetRGB(spr, r, g, b);
  CL_2DSprite_SetAlpha(spr, a);
  spr->alpha = a;
}

// 0x0042d7a0 FUN_0042d7a0 (CL_2DSprite_SetColor2)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_2DSprite_SetColor2(
    void* spr_ptr, uint8_t r, uint8_t g, uint8_t b, uint8_t a) {
  if (!spr_ptr) return; /* 0x42d7a5: test %esi,%esi; je 0x42d7d1 */
  auto* spr = reinterpret_cast<CL2DSprite*>(spr_ptr);
  CL_2DSprite_SetRGB(spr, r, g, b);
  CL_2DSprite_SetAlpha(spr, a);
  spr->alpha = a;
}

// 0x0042d490 FUN_0042d490 (CL_2DSprite_SetPackedRGBA)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_2DSprite_SetPackedRGBA(void* spr_ptr, uint32_t rgba) {
  CL_2DSprite_SetColor(
      spr_ptr,
      static_cast<uint8_t>(rgba & 0xffU),
      static_cast<uint8_t>((rgba >> 8) & 0xffU),
      static_cast<uint8_t>((rgba >> 16) & 0xffU),
      static_cast<uint8_t>((rgba >> 24) & 0xffU));
}

// 0x0042d4e0 FUN_0042d4e0 (CL_2DSprite_SetBlendPreset)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_2DSprite_SetBlendPreset(void* spr_ptr, int32_t preset) {
  if (!spr_ptr) return; /* 0x42d4e6: cmp %ecx,%eax; je 0x42d58a */
  auto* spr = reinterpret_cast<CL2DSprite*>(spr_ptr);
  spr->blend_enable = 1U;
  spr->use_alt_alpha = 0U;
  switch (preset) {
    case 0:
      spr->blend_mode = 1U;
      spr->blend_sub = 0U;
      spr->rs_flag_b = 0xbU;
      spr->alt_alpha = 0x80U;
      spr->use_alt_alpha = 1U;
      break;
    case 1:
      spr->blend_mode = 1U;
      spr->blend_sub = 0U;
      spr->rs_flag_b = 0xbU;
      spr->alt_alpha = 0x50U;
      spr->use_alt_alpha = 1U;
      break;
    case 2:
      spr->blend_mode = 2U;
      spr->blend_sub = 0U;
      spr->rs_flag_b = 0U;
      break;
    case 3:
      spr->blend_mode = 1U;
      spr->blend_sub = 0U;
      spr->rs_flag_b = 0U;
      break;
    case 4:
      spr->blend_mode = 2U;
      spr->blend_sub = 0U;
      spr->rs_flag_b = 0xbU;
      spr->alt_alpha = 0x40U;
      spr->use_alt_alpha = 1U;
      break;
    case 5:
      spr->blend_mode = 2U;
      spr->blend_sub = 0U;
      spr->rs_flag_b = 0xbU;
      spr->alt_alpha = 0x80U;
      spr->use_alt_alpha = 1U;
      break;
    case 6:
      spr->blend_mode = 0U;
      spr->blend_sub = 0U;
      spr->rs_flag_b = 0U;
      break;
    case 7:
      spr->blend_mode = 0U;
      spr->blend_sub = 0U;
      spr->rs_flag_b = 0xbU;
      spr->alt_alpha = 0x80U;
      spr->use_alt_alpha = 1U;
      break;
    default:
      spr->blend_enable = 0U;
      break;
  }
}

// 0x0042d5b0 FUN_0042d5b0 (CL_2DSprite_SetPosAutoSize)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_2DSprite_SetPosAutoSize(void* spr_ptr, int32_t x, int32_t y) {
  auto* spr = reinterpret_cast<CL2DSprite*>(spr_ptr);
  if (!spr || spr->tex_handle == 0) return; /* 0x42d5b8: test %esi,%esi; je 0x42d642 */
  int32_t wh[2] = { 1, 1 };
  CL_2DTex_GetSize(spr->tex_handle, wh);
  const float z = CL_ConvertDepthIndexToZ(0xff9b);
  spr->verts[0]  = static_cast<float>(x);
  spr->verts[1]  = static_cast<float>(y);
  spr->verts[2]  = z;
  spr->verts[9]  = static_cast<float>(x + wh[0]);
  spr->verts[10] = static_cast<float>(y + wh[1]);
  spr->verts[11] = z;
  spr->verts[7]  = 0.0f;
  spr->verts[8]  = 0.0f;
  spr->verts[16] = static_cast<float>(wh[0]);
  spr->verts[17] = static_cast<float>(wh[1]);
}

// 0x0042d650 FUN_0042d650 (CL_2DSprite_SetRect)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_2DSprite_SetRect(void* spr_ptr, int32_t x, int32_t y, int32_t w, int32_t h) {
  auto* spr = reinterpret_cast<CL2DSprite*>(spr_ptr);
  if (!spr || spr->tex_handle == 0) return; /* 0x42d655: test %esi,%esi; je 0x42d6cf */
  const float z = CL_ConvertDepthIndexToZ(0xff9b);
  spr->verts[0]  = static_cast<float>(x);
  spr->verts[1]  = static_cast<float>(y);
  spr->verts[2]  = z;
  spr->verts[9]  = static_cast<float>(x + w);
  spr->verts[10] = static_cast<float>(y + h);
  spr->verts[11] = z;
  spr->verts[7]  = 0.0f;
  spr->verts[8]  = 0.0f;
  spr->verts[16] = static_cast<float>(w);
  spr->verts[17] = static_cast<float>(h);
}

// 0x0042d7e0 FUN_0042d7e0 (CL_2DSprite_Unload)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_2DSprite_Unload(void* spr_ptr) {
  if (!spr_ptr) return 0U; /* 0x42d7e5: test %esi,%esi; jne 0x42d7ed */
  auto* spr = reinterpret_cast<CL2DSprite*>(spr_ptr);
  if (spr->tex_handle != 0) {
    CL_2DTex_FreeHandle(spr->tex_handle);
    spr->tex_handle = 0;
  }
  return 1U;
}

// 0x0042d6e0 FUN_0042d6e0 (CL_2DSprite_LoadFile)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_2DSprite_LoadFile(void* spr_ptr, const char* path) {
  if (!spr_ptr || !path || !path[0]) return 0U; /* 0x42d6ee: test %esi,%esi; jne 0x42d6fe */
  auto* spr = reinterpret_cast<CL2DSprite*>(spr_ptr);
  const uintptr_t h = CL_2DTex_LoadFile(path, 0U);
  spr->tex_handle = h;
  if (h == 0) {
    char msg[256]{};
    snprintf(msg, sizeof(msg), "%s%s", "\x83\x8d\x81[\x83h\x83G\x83\x89\x81[", path ? path : "");
    CL_SetStartupError("pic_load_pc()", msg);
    return 0U;
  }
  CL_2DSprite_SetBlendPreset(spr, 7);
  spr->blend_enable = 0U;
  spr->rs_flag_a = 0U;
  CL_2DSprite_SetColor2(spr, 0x80U, 0x80U, 0x80U, 0x80U);
  CL_2DSprite_SetPosAutoSize(spr, 0, 0);
  return 1U;
}

// 0x0042d810 FUN_0042d810 (CL_2DSprite_Reload)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_2DSprite_Reload(void* spr_ptr, const char* path) {
  if (!spr_ptr) return 0U; /* 0x42d815: test %esi,%esi; je 0x42d836 */
  if (static_cast<uint8_t>(CL_2DSprite_Unload(spr_ptr)) == 1U) {
    return CL_2DSprite_LoadFile(spr_ptr, path);
  }
  return 0U;
}

// 0x0042d840 FUN_0042d840 (CL_2DSprite_Draw)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_2DSprite_Draw(void* spr_ptr) {
  if (!spr_ptr) return; /* 0x42d845: test %esi,%esi; je 0x42d933 */
  CL_NoOpLog();
  auto* spr = reinterpret_cast<CL2DSprite*>(spr_ptr);
  d3d_set_rs_2d(0x16U, 1U);
  CL_D3D_SetStateFlag(0x1eU, static_cast<int32_t>(spr->blend_enable));
  if (spr->blend_enable == 1U) {
    if (spr->blend_mode == 1U && spr->blend_sub == 0U) {
      d3d_set_rs_2d(0x13U, 5U);
      d3d_set_rs_2d(0x14U, 2U);
    } else {
      CL_D3D_SetStateFlag(0x1fU, static_cast<int32_t>(spr->blend_mode));
    }
    const uint8_t a = (spr->use_alt_alpha == 1U) ? spr->alt_alpha : spr->alpha;
    CL_2DSprite_SetAlpha(spr, a);
  }
  CL_D3D_SetStateFlag(0x28U, static_cast<int32_t>(spr->rs_flag_a));
  CL_D3D_SetStateFlag(0x78U, static_cast<int32_t>(spr->rs_flag_b));
  CL_2DTex_Bind(spr->tex_handle);
  CL_2D_EmitVerticesScaled(4, 4, spr->verts, 2, 1U);
  if (spr->blend_enable == 1U && spr->use_alt_alpha == 1U) {
    CL_2DSprite_SetAlpha(spr, spr->alpha);
  }
  CL_D3D_RestoreDefaultStatesAfterUI();
}

// 0x0042da30 FUN_0042da30
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_2DSprite_MoveAndDraw(void* spr_ptr, int32_t x, int32_t y) {
  CL_2DSprite_SetPosAutoSize(spr_ptr, x, y);
  CL_2DSprite_Draw(spr_ptr);
}

// 0x0042da50 FUN_0042da50
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_2DSprite_GetWidth(void* spr_ptr) {
  if (!spr_ptr) return 1; /* 0x42da57: test %eax,%eax; jne 0x42da64 */
  auto* spr = reinterpret_cast<CL2DSprite*>(spr_ptr);
  if (spr->tex_handle == 0) return 1;
  int32_t wh[2] = { 1, 1 };
  CL_2DTex_GetSize(spr->tex_handle, wh);
  return wh[0];
}

// 0x0042dc40 FUN_0042dc40 (CL_2DSprite_FlipY)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_2DSprite_FlipY(void* spr_ptr) {
  if (!spr_ptr) return; /* 0x42dc44: test %eax,%eax; je 0x42dc54 */
  auto* spr = reinterpret_cast<CL2DSprite*>(spr_ptr);
  const float tmp = spr->verts[1];
  spr->verts[1]  = spr->verts[10];
  spr->verts[10] = tmp;
}

// 0x0042dc60 FUN_0042dc60 (CL_TitlePic_FreeAll)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_TitlePic_FreeAll(void) {
  if (CL_GLOBAL_VAR(uint8_t, g_TitlePicLoadedFlag, 0x00677968) != 0U) {
    for (int i = 0; i < 5; ++i) {
      if (i > 5) {
        CL_SetStartupError("demo_pic_Delete()", "index out of range");
        return;
      }
      CL_2DTex_ReleaseByPath(kTitlePicPaths[i]);
    }
    for (int i = 0; i < 6; ++i) {
      title_sprite_slot(i)->tex_handle = 0;
    }
    CL_GLOBAL_VAR(uint8_t, g_TitlePicLoadedFlag, 0x00677968) = 0U;
  }
}

// 0x0042da90 FUN_0042da90 (CL_TitlePic_EnsureUnloaded)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_TitlePic_EnsureUnloaded(void) {
  if (CL_GLOBAL_VAR(uint8_t, g_TitlePicLoadedFlag, 0x00677968) == 1U) {
    CL_TitlePic_FreeAll();
  }
  CL_GLOBAL_VAR(uint8_t, g_TitlePicLoadedFlag, 0x00677968) = 0U;
}

// 0x0042dab0 thunk_FUN_0042dc60
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_TitlePic_FreeThunk(void) {
  CL_TitlePic_FreeAll();
}

// 0x0042dac0 FUN_0042dac0 (CL_TitlePic_LoadAll)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_TitlePic_LoadAll(void) {
  CL_TitlePic_FreeAll();
  for (int i = 0; i < 6; ++i) {
    title_sprite_slot(i)->tex_handle = 0;
  }
  for (int i = 0; i < 5; ++i) {
    if (i > 5) {
      CL_SetStartupError("demo_pic_load()", "index out of range");
      return;
    }
    CL_2DSprite_LoadFile(title_sprite_slot(i), kTitlePicPaths[i]);
  }
  *title_sprite_slot(5) = *title_sprite_slot(4);

  CL_2DSprite_SetPosAutoSize(title_sprite_slot(1), 0xa0, 0x118);
  CL_2DSprite_SetBlendPreset(title_sprite_slot(1), 2);
  CL_2DSprite_SetPosAutoSize(title_sprite_slot(4), 0xf8, 0x11e);
  CL_2DSprite_FlipY(title_sprite_slot(4));
  CL_2DSprite_SetBlendPreset(title_sprite_slot(4), 3);
  CL_2DSprite_SetPosAutoSize(title_sprite_slot(5), 0xf8, 0x164);
  CL_2DSprite_SetBlendPreset(title_sprite_slot(5), 3);
  CL_2DSprite_SetPosAutoSize(title_sprite_slot(2), 0xb5, 0x138);
  CL_2DSprite_SetBlendPreset(title_sprite_slot(2), 6);
  CL_2DSprite_SetPosAutoSize(title_sprite_slot(3), 0xb0, 0x122);
  CL_2DSprite_SetBlendPreset(title_sprite_slot(3), 3);

  CL_GLOBAL_VAR(uint32_t, g_TitleMenuDrawFlag, 0x00677950) = 0U;
  CL_GLOBAL_VAR(uint32_t, g_TitleArrowUpFlag, 0x00677954) = 0U;
  CL_GLOBAL_VAR(uint32_t, g_TitleArrowDownFlag, 0x00677958) = 0U;
  CL_GLOBAL_VAR(uint32_t, g_TitleAnimTimerA, 0x0067795c) = 0U;
  CL_GLOBAL_VAR(uint32_t, g_TitleAnimTimerB, 0x00677960) = 0U;
  CL_GLOBAL_VAR(uint8_t, g_TitlePicLoadedFlag, 0x00677968) = 1U;
}

// 0x0042dcf0 FUN_0042dcf0
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Title_IsMenuVisible(void) {
  return CL_GLOBAL_VAR(uint32_t, g_TitleMenuDrawFlag, 0x00677950);
}

// 0x0042dd00 FUN_0042dd00
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Title_ShowMenu(void) {
  CL_GLOBAL_VAR(uint32_t, g_TitleMenuDrawFlag, 0x00677950) = 1U;
}

// 0x0042dd10 FUN_0042dd10
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Title_HideMenu(void) {
  CL_GLOBAL_VAR(uint32_t, g_TitleMenuDrawFlag, 0x00677950) = 0U;
}

// 0x0042dd20 FUN_0042dd20
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Title_SetArrows(uint32_t up_flag, uint32_t down_flag) {
  CL_GLOBAL_VAR(uint32_t, g_TitleArrowUpFlag, 0x00677954) = up_flag;
  CL_GLOBAL_VAR(uint32_t, g_TitleArrowDownFlag, 0x00677958) = down_flag;
}

// 0x0042dd40 FUN_0042dd40
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Title_MoveLightBar(int32_t y_pos) {
  CL_2DSprite_SetPosAutoSize(title_sprite_slot(3), 0xb0, y_pos - 3);
}

// 0x0042df00 FUN_0042df00
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Title_BumpAnimTimer(void) {
  CL_GLOBAL_VAR(uint32_t, g_TitleAnimTimerA, 0x0067795c) += 0x17U;
}

// 0x0042df10 FUN_0042df10
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_GameOver_UnloadSprite(void) {
  auto* spr = &CL_GLOBAL_VAR(CL2DSprite, g_GameOverSprite, 0x00677970);
  if (spr->tex_handle != 0) {
    CL_2DTex_FreeHandle(spr->tex_handle);
    spr->tex_handle = 0;
  }
}

// 0x0042df30 FUN_0042df30
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_GameOver_LoadSprite(void) {
  CL_GameOver_UnloadSprite();
  auto* spr = &CL_GLOBAL_VAR(CL2DSprite, g_GameOverSprite, 0x00677970);
  CL_2DSprite_LoadFile(spr, "TIM\\GAMEOVER\\GmOverA.tm2");
  CL_2DSprite_SetPosAutoSize(spr, 0x80, 0x50);
}

#if defined(CL_VITA)
// helper: Vita title screen background sprite draw shim
extern "C" void CL_CDECL CL_Title_DrawFallbackBg(void) {
  CL2DSprite* bg = title_sprite_slot(0);
  if (bg && bg->tex_handle != 0) {
    CL_2DSprite_SetPosAutoSize(bg, 0, 0);
    // Disable depth test/write while drawing the fullscreen TitleBG so subsequent
    // Title UI sprites at the same Z index (0xff9b) can never be depth-occluded.
    CL_D3D_SetStateFlag(10, 0);
    CL_D3D_SetStateFlag(0xb, 0);
    CL_2DSprite_Draw(bg);
  }
}
#endif

// 0x0042dd60 FUN_0042dd60 (CL_Title_DrawSprites)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Title_DrawSprites(void) {
  if (CL_Title_IsMenuVisible() != 0U) {
    const int32_t ta = static_cast<int32_t>(CL_GLOBAL_VAR(uint32_t, g_TitleAnimTimerA, 0x0067795c));
    const int32_t tb = static_cast<int32_t>(CL_GLOBAL_VAR(uint32_t, g_TitleAnimTimerB, 0x00677960));
    const uint8_t light_a = title_pulse_alpha(static_cast<float>(ta) * 0.052359879f, 32, 96);
    CL_2DSprite_SetColor(title_sprite_slot(3), 0x80U, 0x80U, 0x80U, light_a);

    const uint8_t arrow_a = title_arrow_alpha(static_cast<float>(tb) * 0.034906585f);
    CL_2DSprite_SetColor(title_sprite_slot(4), 0x80U, 0x80U, 0x80U, arrow_a);
    CL_2DSprite_SetColor(title_sprite_slot(5), 0x80U, 0x80U, 0x80U, arrow_a);

    int32_t& sub_timer = CL_GLOBAL_VAR(int32_t, g_TitleSubTimer, 0x00673df4);
    if (sub_timer >= 0 && sub_timer < 10) {
      sub_timer = CL_Title_Movie_Tick(sub_timer);
    }
    CL_2DSprite_Draw(title_sprite_slot(1));
    if (CL_GLOBAL_VAR(uint32_t, g_TitleArrowUpFlag, 0x00677954) != 0U) {
      CL_2DSprite_Draw(title_sprite_slot(4));
    }
    if (CL_GLOBAL_VAR(uint32_t, g_TitleArrowDownFlag, 0x00677958) != 0U) {
      CL_2DSprite_Draw(title_sprite_slot(5));
    }
    CL_2DSprite_Draw(title_sprite_slot(3));
  } else {
    const int32_t ta = static_cast<int32_t>(CL_GLOBAL_VAR(uint32_t, g_TitleAnimTimerA, 0x0067795c));
    const uint8_t btn_a = title_pulse_alpha(static_cast<float>(ta) * 0.02617994f, 64, 80);
    CL_2DSprite_SetColor(title_sprite_slot(2), 0x7dU, 0x7dU, 0x7dU, btn_a);
    int32_t& sub_timer = CL_GLOBAL_VAR(int32_t, g_TitleSubTimer, 0x00673df4);
    sub_timer = CL_Title_Movie_Tick(sub_timer);
    if (CL_GLOBAL_VAR(uint8_t, g_MoviePlayedFlag, 0x006324f1) == 1U) {
      CL_2DSprite_Draw(title_sprite_slot(2));
    }
  }
  CL_GLOBAL_VAR(uint32_t, g_TitleAnimTimerA, 0x0067795c) =
      (CL_GLOBAL_VAR(uint32_t, g_TitleAnimTimerA, 0x0067795c) + 1U) % 0x78U;
  CL_GLOBAL_VAR(uint32_t, g_TitleAnimTimerB, 0x00677960) =
      (CL_GLOBAL_VAR(uint32_t, g_TitleAnimTimerB, 0x00677960) + 1U) % 0xb4U;
}

// 0x0042d940 FUN_0042d940
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_HudAtlas_DrawSprite(
    int32_t atlas_id, int32_t x, int32_t y, uint32_t rgb_packed, uint32_t alpha_hi,
    uint32_t gs_lo, uint32_t gs_hi) {
  (void)alpha_hi;
  const uint64_t gs_alpha = (static_cast<uint64_t>(gs_hi) << 32) | static_cast<uint64_t>(gs_lo);
  const uint32_t a_field = gs_lo & 3U;
  const uint32_t c_field = static_cast<uint32_t>((gs_alpha >> 4) & 3ULL);
  const uint32_t fix_alpha = static_cast<uint32_t>((gs_alpha >> 32) & 0xffULL);
  uint32_t color_lo = rgb_packed;
  if (c_field == 2U) {
    color_lo = (rgb_packed & 0x00ffffffU) | (fix_alpha << 24);
    if (static_cast<int32_t>(fix_alpha) < 0x80 && a_field == 0U) {
      d3d_set_rs_2d(0x13U, 5U);
      d3d_set_rs_2d(0x14U, 2U);
    } else {
      CL_GsBlend_Apply(gs_alpha);
    }
  } else {
    CL_GsBlend_Apply(gs_alpha);
  }
  extern void CL_CDECL CL_PermTex_DrawQuad(int32_t, int32_t, int32_t, int32_t, uint32_t, uint32_t);
  CL_PermTex_DrawQuad(atlas_id, x << 4, y << 4, atlas_id, color_lo, 0U);
  CL_GsBlend_Apply(0x44ULL);
}

// 0x0041ad70 FUN_0041ad70 (CL_Fade_InitTimers)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Fade_InitTimers(void) {
  uint32_t* cols = CL_GLOBAL_PTR(uint32_t, g_FadeColors, 0x006740f8);
  for (int i = 0; i < 4; ++i) {
    cols[i] = 0x80000000U;
  }
}

// 0x0041ad90 FUN_0041ad90 (CL_Fade_DrawQuad)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Fade_DrawQuad(int32_t fade_mode) {
  CL_GLOBAL_VAR(uint32_t, g_FadeQuadType, 0x006754c8) = static_cast<uint32_t>(fade_mode);
  CL_NoOpLog();
  uintptr_t dev_addr = CL_GLOBAL_VAR(uintptr_t, g_D3DDeviceGlobal, 0x00b4dbd0);
  if (dev_addr != 0) {
    d3d_set_rs_2d(0x16U, 1U);
  }
  CL_D3D_SetStateFlag(0x78U, 0);
  CL_D3D_Apply2DFlags(0x14cU);
  CL_GsTest_Apply(0x30000ULL);
  CL_D3D_SetStateFlag(0x1fU, (fade_mode == 0) ? 0 : 2);

  uint32_t* cols = CL_GLOBAL_PTR(uint32_t, g_FadeColors, 0x006740f8);
  const float z = CL_ConvertDepthIndexToZ(0xfffe);
  for (int i = 0; i < 4; ++i) {
    float v[4 * 11]{};
    pack_fade_strip_verts(v, kFadeStripCoords[i], cols, z);
    CL_2D_EmitVerticesScaled(2, 3, v, 4, 1U);
  }
  CL_GsBlend_Apply(0x44ULL);
  CL_GsTest_Apply(0x50000ULL);
  CL_D3D_RestoreDefaultStatesAfterUI();
}

// 0x0041ad40 FUN_0041ad40 (CL_Fade_StartOut)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Fade_StartOut(int32_t fade_mode) {
  memset(CL_GLOBAL_PTR(uint32_t, g_FadeWorkZero, 0x00674108), 0, 0x20U);
  CL_GLOBAL_VAR(int32_t, g_FadePhase, 0x0067410c) = 0;
  CL_GLOBAL_VAR(int32_t, g_FadeTimer, 0x00674118) = 0;
  CL_GLOBAL_VAR(uint8_t, g_FadeR, 0x00674124) = 0U;
  CL_GLOBAL_VAR(uint8_t, g_FadeG, 0x00674125) = 0U;
  CL_GLOBAL_VAR(uint8_t, g_FadeB, 0x00674126) = 0U;
  CL_Fade_InitTimers();
  CL_Fade_DrawQuad(fade_mode);
}

// 0x0041b2c0 FUN_0041b2c0 (CL_Fade_StartIn)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Fade_StartIn(int32_t fade_mode) {
  memset(CL_GLOBAL_PTR(uint32_t, g_FadeWorkZero, 0x00674108), 0, 0x20U);
  CL_GLOBAL_VAR(int32_t, g_FadePhase, 0x0067410c) = 0;
  CL_GLOBAL_VAR(int32_t, g_FadeTimer, 0x00674118) = 0;
  CL_Fade_InitTimers();
  CL_Fade_DrawQuad(fade_mode);
  CL_GLOBAL_VAR(uint8_t, g_FadeR, 0x00674124) = 0xffU;
  CL_GLOBAL_VAR(uint8_t, g_FadeG, 0x00674125) = 0xffU;
  CL_GLOBAL_VAR(uint8_t, g_FadeB, 0x00674126) = 0xffU;
}

// 0x0041b2b0 FUN_0041b2b0
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Fade_RedrawCurrent(void) {
  CL_Fade_DrawQuad(static_cast<int32_t>(CL_GLOBAL_VAR(uint32_t, g_FadeQuadType, 0x006754c8)));
}

// 0x0041b140 FUN_0041b140 (CL_ScreenFade_RunOutFrame)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_ScreenFade_RunOutFrame(void) {
  int32_t steps = 1;
  if (CL_GLOBAL_VAR(uint8_t, g_ScreenFadeActive, 0x0067555e) != 1U) {
    steps = CL_GLOBAL_VAR(int32_t, g_FadeStepCount, 0x005b57a8);
  }
  uint32_t done = 0U;
  int32_t& phase = CL_GLOBAL_VAR(int32_t, g_FadePhase, 0x0067410c);
  int32_t& timer = CL_GLOBAL_VAR(int32_t, g_FadeTimer, 0x00674118);
  uint8_t& r = CL_GLOBAL_VAR(uint8_t, g_FadeR, 0x00674124);
  uint8_t& g = CL_GLOBAL_VAR(uint8_t, g_FadeG, 0x00674125);
  uint8_t& b = CL_GLOBAL_VAR(uint8_t, g_FadeB, 0x00674126);

  for (int32_t s = 0; s < steps; ++s) {
    switch (phase) {
      case 2:
        if (b < 0xfcU) b = static_cast<uint8_t>(b + 4U);
        else { b = 0xffU; ++phase; }
        /* fallthrough */
      case 1:
        if (g < 0xfcU) g = static_cast<uint8_t>(g + 4U);
        else g = 0xffU;
        /* fallthrough */
      case 0:
        if (r < 0xfcU) r = static_cast<uint8_t>(r + 4U);
        else r = 0xffU;
        ++timer;
        if (timer == 10 || timer == 0xf) {
          ++phase;
        }
        break;
      case 3:
        done = 1U;
        break;
      default:
        break;
    }
    if (phase >= 3) break;
  }

  uint32_t* cols = CL_GLOBAL_PTR(uint32_t, g_FadeColors, 0x006740f8);
  cols[0] = (0x80U << 24) | (static_cast<uint32_t>(r) << 16) | (static_cast<uint32_t>(r) << 8) | r;
  cols[1] = (0x80U << 24) | (static_cast<uint32_t>(g) << 16) | (static_cast<uint32_t>(g) << 8) | g;
  cols[2] = (0x80U << 24) | (static_cast<uint32_t>(g) << 16) | (static_cast<uint32_t>(g) << 8) | g;
  cols[3] = (0x80U << 24) | (static_cast<uint32_t>(b) << 16) | (static_cast<uint32_t>(b) << 8) | b;
  CL_Fade_RedrawCurrent();
  return done;
}

// 0x0041b2f0 FUN_0041b2f0 (CL_ScreenFade_RunInFrame)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_ScreenFade_RunInFrame(uint8_t step) {
  int32_t steps = 1;
  if (CL_GLOBAL_VAR(uint8_t, g_ScreenFadeActive, 0x0067555e) != 1U) {
    steps = CL_GLOBAL_VAR(int32_t, g_FadeStepCount, 0x005b57a8);
  }
  uint32_t done = 0U;
  int32_t& phase = CL_GLOBAL_VAR(int32_t, g_FadePhase, 0x0067410c);
  int32_t& timer = CL_GLOBAL_VAR(int32_t, g_FadeTimer, 0x00674118);
  uint8_t& r = CL_GLOBAL_VAR(uint8_t, g_FadeR, 0x00674124);
  uint8_t& g = CL_GLOBAL_VAR(uint8_t, g_FadeG, 0x00674125);
  uint8_t& b = CL_GLOBAL_VAR(uint8_t, g_FadeB, 0x00674126);

  for (int32_t s = 0; s < steps; ++s) {
    switch (phase) {
      case 2:
        if (b < 5U) { b = 0U; ++phase; }
        else b = static_cast<uint8_t>(b - step);
        /* fallthrough */
      case 1:
        if (g < 5U) g = 0U;
        else g = static_cast<uint8_t>(g - step);
        /* fallthrough */
      case 0:
        if (r < 5U) r = 0U;
        else r = static_cast<uint8_t>(r - step);
        ++timer;
        if (timer == 10 || timer == 0xf) {
          ++phase;
        }
        break;
      case 3:
        done = 1U;
        break;
      default:
        break;
    }
    if (phase >= 3) break;
  }

  uint32_t* cols = CL_GLOBAL_PTR(uint32_t, g_FadeColors, 0x006740f8);
  cols[0] = (0x80U << 24) | (static_cast<uint32_t>(b) << 16) | (static_cast<uint32_t>(b) << 8) | b;
  cols[1] = (0x80U << 24) | (static_cast<uint32_t>(g) << 16) | (static_cast<uint32_t>(g) << 8) | g;
  cols[2] = (0x80U << 24) | (static_cast<uint32_t>(g) << 16) | (static_cast<uint32_t>(g) << 8) | g;
  cols[3] = (0x80U << 24) | (static_cast<uint32_t>(r) << 16) | (static_cast<uint32_t>(r) << 8) | r;
  CL_Fade_RedrawCurrent();
  return done;
}

// 0x0041b460 FUN_0041b460
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_ScreenFade_InStep4(void) {
  return CL_ScreenFade_RunInFrame(4U);
}

// 0x0041b4c0 FUN_0041b4c0
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Fade_TickOption(uint32_t arg, uint8_t cond, int32_t opt_idx) {
  extern int32_t CL_CDECL CL_Movie_StepState(int32_t seq_id, uint32_t param_2, uint32_t param_3, int32_t state);
  static const uint32_t kOptMode[3] = { 1U, 2U, 0U };
  if (CL_Movie_HasPlayableMask(arg) == 0U) {
    return 0U;
  }
  int32_t& step = CL_GLOBAL_VAR(int32_t, g_ConfirmYesNoCursor, 0x006754d4);
  step = CL_Movie_StepState(
      static_cast<int32_t>(arg), static_cast<uint32_t>(cond), kOptMode[opt_idx], step);
  const uint32_t active = (step < 10) ? 1U : 0U;
  if (active == 0U) {
    step = 0;
  }
  return active;
}

// 0x0041b490 FUN_0041b490
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Title_NoticeFadeStep(int32_t delay_param) {
  const uint8_t* cfg = reinterpret_cast<const uint8_t*>(
      CL_GLOBAL_PTR(uint32_t, g_GameConfig, 0x00ad0410));
  return CL_Fade_TickOption(static_cast<uint32_t>(delay_param), cfg[0x17], static_cast<int32_t>(cfg[0x18]));
}

} // namespace cl_decomp
