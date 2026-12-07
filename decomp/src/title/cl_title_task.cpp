#include "cl_types.h"
#include "cl_globals.h"
#include "cl_platform.h"
#if defined(CL_VITA)
#include "audio/dsound_vita.h"
#endif
#include <stdio.h>
#include <string.h>

namespace cl_decomp {

extern "C" uint32_t  CL_CDECL CL_GetFileSize(const char* path);
extern "C" uint32_t  CL_CDECL CL_ReadEntireFile(const char* path, void* dst_buf);
extern "C" void*     CL_CDECL CL_CreateWriteFile(const char* path);
extern "C" uint8_t   CL_CDECL CL_WriteFileExact(void* handle, const void* buf, uint32_t bytes);
extern "C" void      CL_CDECL CL_CloseFileHandle(void* handle);
extern "C" void      CL_CDECL CL_SetStartupError(const char* title, const char* msg);
extern "C" void      CL_CDECL CL_VfsPool_InitAll(void);
extern "C" void      CL_CDECL CL_Task_Yield(int16_t delay_frames);
extern "C" void      CL_CDECL CL_Task_YieldSwitch(uintptr_t tick_fn, uintptr_t enter_fn, uintptr_t exit_fn);
extern "C" float     CL_CDECL CL_ConvertDepthIndexToZ(int32_t z_idx);
extern "C" void      CL_CDECL CL_GsBlend_Apply(uint64_t gs_alpha);
extern "C" void      CL_CDECL CL_GsTest_Apply(uint64_t gs_test);
extern "C" void      CL_CDECL CL_D3D_Apply2DFlags(uint32_t flags);
extern "C" void      CL_CDECL CL_D3D_ApplyTexBlend(int32_t mode);
extern "C" void      CL_CDECL CL_D3D_RestoreDefaultStatesAfterUI(void);
extern "C" void      CL_CDECL CL_D3D_Setup2DUIStates(void);
extern "C" void      CL_CDECL CL_2DSprite_SetPackedRGBA(void* spr_ptr, uint32_t rgba);
extern "C" uint32_t  CL_CDECL CL_Title_GetConst243(void);
extern "C" void      CL_CDECL CL_Sound_PlaySe(int32_t se_id, int32_t p1, int32_t p2, int32_t p3);
extern "C" int32_t   CL_CDECL CL_Bgm_Stop(void);
extern "C" void      CL_CDECL CL_Bgm_FadeOutWrap(int32_t fade_frames);
extern "C" uint32_t  CL_CDECL CL_2D_EmitVerticesScaled(
    int32_t prim_type, int32_t fvf_mode, const void* verts, int32_t vert_count, uint8_t half_px_bias);
extern "C" uintptr_t CL_CDECL CL_2DTex_LoadFile(const char* path, uint32_t flags);
extern "C" void      CL_CDECL CL_2DTex_FreeHandle(uintptr_t tex_handle);
extern "C" void      CL_CDECL CL_2DTex_ReleaseByPath(const char* path);
extern "C" void      CL_CDECL CL_2DTex_Bind(uintptr_t tex_handle);
extern "C" uint32_t  CL_CDECL CL_2DTex_GetSize(uintptr_t tex_handle, int32_t* out_wh);
extern "C" void      CL_CDECL CL_Path_ReplaceTm2WithTga(char* path);

extern "C" void      CL_CDECL CL_Font_Load(int32_t font_id);
extern "C" void      CL_CDECL CL_Font_DrawStringAligned(
    uint32_t color, int32_t x, int32_t y, uint32_t align_flags, const char* text);
extern "C" uint32_t  CL_CDECL CL_2DSprite_LoadFile(void* spr_ptr, const char* path);
extern "C" uint32_t  CL_CDECL CL_2DSprite_Unload(void* spr_ptr);
extern "C" uint32_t  CL_CDECL CL_2DSprite_Reload(void* spr_ptr, const char* path);
extern "C" void      CL_CDECL CL_2DSprite_SetRect(void* spr_ptr, int32_t x, int32_t y, int32_t w, int32_t h);
extern "C" void      CL_CDECL CL_2DSprite_Draw(void* spr_ptr);
extern "C" void      CL_CDECL CL_2DSprite_MoveAndDraw(void* spr_ptr, int32_t x, int32_t y); // 0x0042da30
extern "C" void      CL_CDECL CL_2DSprite_SetColor(
    void* spr_ptr, uint8_t r, uint8_t g, uint8_t b, uint8_t a);
extern "C" void      CL_CDECL CL_2DSprite_SetBlendPreset(void* spr_ptr, int32_t preset);
extern "C" void      CL_CDECL CL_TitlePic_EnsureUnloaded(void);
extern "C" void      CL_CDECL CL_TitlePic_FreeThunk(void);
extern "C" void      CL_CDECL CL_TitlePic_LoadAll(void);
extern "C" uint32_t  CL_CDECL CL_Title_IsMenuVisible(void);
extern "C" void      CL_CDECL CL_Title_ShowMenu(void);
extern "C" void      CL_CDECL CL_Title_HideMenu(void);
extern "C" void      CL_CDECL CL_Title_SetArrows(uint32_t up_flag, uint32_t down_flag);
extern "C" void      CL_CDECL CL_Title_MoveLightBar(int32_t y_pos);
extern "C" void      CL_CDECL CL_Title_BumpAnimTimer(void);
extern "C" void      CL_CDECL CL_Title_DrawSprites(void);
extern "C" void      CL_CDECL CL_Fade_StartOut(int32_t fade_mode);
extern "C" void      CL_CDECL CL_Fade_StartIn(int32_t fade_mode);
extern "C" uint32_t  CL_CDECL CL_ScreenFade_RunOutFrame(void);
extern "C" uint32_t  CL_CDECL CL_ScreenFade_InStep4(void);
extern "C" uint32_t  CL_CDECL CL_Title_NoticeFadeStep(int32_t delay_param);
extern "C" void      CL_CDECL CL_GameMode_EnterScreen(void);

namespace {

struct CLIhtTableEntry {
  const char* prefix;
  int32_t     max_idx;
  int32_t     digits;
};

static const CLIhtTableEntry kIhtTbl0[] = {
  { "AC_AC", 9, 2 }, { "AC_ARL", 12, 2 }, { "AC_BML", 12, 2 }, { "AC_GIL", 12, 2 },
  { "AC_NJL", 13, 2 }, { "AC_PWL", 12, 2 }, { "AC_SG", 27, 2 }, { "AC_SHL", 12, 2 },
  { "AC_SWL", 12, 2 }, { "Etc_", 31, 3 }, { "Ims_", 719, 3 }, { "ITM_", 64, 2 },
  { "Mc_", 41, 3 }, { "Opt_", 127, 3 }, { "Over_", 15, 3 }, { "Paus_", 127, 3 },
  { "Rlt_", 63, 3 }, { "Tit_", 34, 3 }, { "ttrl_i", 53, 2 }, { "ttrl_m", 53, 2 },
  { "ttrl_sys", 0, 0 }, { "ttrl_t", 53, 2 }, { nullptr, 0, 0 }
};

static const CLIhtTableEntry kIhtTbl1[] = {
  { "pc_IMS_", 1, 3 }, { "pcOptResolution", 0, 0 }, { "pcOptSePlayMax", 0, 0 },
  { "pcOptGra_", 0, 3 }, { "pcOptGraShadow", 0, 0 }, { "pcOptGraOffScrn", 0, 0 },
  { "pcOptGraFocBlur", 0, 0 }, { "pcOptGraChr", 0, 0 }, { "pcOptGraLight", 0, 0 },
  { nullptr, 0, 0 }
};

struct CLPermAtlasRect {
  int32_t x0, y0, x1, y1;
  uint32_t tex_slot;
  uint32_t u5;
};

static const CLPermAtlasRect kPermAtlasRects[136] = {
  { 0, 512, 768, 1280, 0U, 0U }, { 768, 512, 1536, 1280, 0U, 0U },
  { 0, 0, 1280, 256, 0U, 0U }, { 1536, 512, 1920, 1024, 0U, 0U },
  { 2048, 0, 2560, 640, 0U, 0U }, { 2560, 0, 3072, 640, 0U, 0U },
  { 3072, 0, 3584, 640, 0U, 0U }, { 3584, 0, 4096, 640, 0U, 0U },
  { 2048, 640, 2560, 1152, 0U, 0U }, { 2560, 640, 3072, 1152, 0U, 0U },
  { 3072, 640, 3584, 1152, 0U, 0U }, { 3584, 640, 4096, 1152, 0U, 0U },
  { 2816, 0, 4096, 1280, 1U, 0U }, { 1792, 0, 2816, 1280, 1U, 0U },
  { 1792, 1280, 2688, 1792, 1U, 0U }, { 1280, 384, 1792, 896, 1U, 0U },
  { 2688, 1280, 4096, 2048, 1U, 0U }, { 0, 1536, 896, 1920, 1U, 0U },
  { 0, 1152, 896, 1536, 1U, 0U }, { 1152, 896, 1792, 1664, 1U, 0U },
  { 0, 768, 1024, 1152, 1U, 0U }, { 0, 0, 1408, 384, 1U, 0U },
  { 0, 384, 1280, 768, 1U, 0U }, { 1408, 0, 1792, 384, 1U, 0U },
  { 256, 0, 768, 256, 2U, 0U }, { 0, 0, 256, 384, 2U, 0U },
  { 2816, 0, 4096, 1280, 3U, 0U }, { 0, 0, 1024, 512, 3U, 0U },
  { 1024, 0, 2048, 512, 3U, 0U }, { 0, 512, 1024, 896, 3U, 0U },
  { 1024, 512, 2048, 896, 3U, 0U }, { 2304, 0, 2816, 256, 3U, 0U },
  { 2048, 0, 2304, 384, 3U, 0U }, { 0, 0, 512, 512, 4U, 0U },
  { 0, 0, 512, 512, 5U, 0U }, { 512, 0, 1024, 640, 4U, 0U },
  { 512, 0, 1024, 640, 5U, 0U }, { 2048, 0, 3072, 512, 6U, 0U },
  { 1472, 256, 2048, 512, 6U, 0U }, { 1152, 0, 2048, 256, 6U, 0U },
  { 512, 0, 1152, 384, 6U, 0U }, { 1472, 512, 3072, 832, 6U, 0U },
  { 1472, 832, 3072, 1152, 6U, 0U }, { 256, 1152, 4096, 1536, 6U, 0U },
  { 3072, 128, 4096, 1152, 6U, 0U }, { 448, 384, 1472, 768, 6U, 0U },
  { 192, 768, 1472, 1152, 6U, 0U }, { 0, 1536, 4096, 2048, 6U, 0U },
  { 0, 0, 2048, 128, 7U, 0U }, { 0, 128, 1920, 256, 7U, 0U },
  { 0, 256, 1792, 768, 7U, 0U }, { 0, 5888, 8192, 6144, 8U, 0U },
  { 0, 0, 8192, 5888, 8U, 0U }, { 0, 6144, 4096, 6656, 8U, 0U },
  { 4096, 6144, 6144, 6400, 8U, 0U }, { 6784, 256, 7168, 512, 9U, 0U },
  { 5504, 1536, 8192, 1712, 9U, 0U }, { 0, 384, 3072, 3200, 9U, 0U },
  { 0, 3776, 3072, 4032, 9U, 0U }, { 0, 4032, 3072, 4288, 9U, 0U },
  { 6144, 1408, 6656, 1504, 9U, 0U }, { 5888, 1408, 6144, 1504, 9U, 0U },
  { 5376, 3456, 6144, 3712, 9U, 0U }, { 6784, 0, 7168, 256, 9U, 0U },
  { 0, 0, 6400, 384, 9U, 0U }, { 3072, 3456, 5376, 4224, 9U, 0U },
  { 0, 7808, 4096, 8192, 9U, 0U }, { 4096, 7808, 8192, 8192, 9U, 0U },
  { 6400, 0, 6592, 384, 9U, 0U }, { 6592, 0, 6784, 384, 9U, 0U },
  { 6656, 1024, 6912, 1536, 9U, 0U }, { 6912, 1024, 7168, 1536, 9U, 0U },
  { 3072, 384, 6528, 1408, 9U, 0U }, { 6528, 384, 6656, 480, 9U, 0U },
  { 6656, 384, 6784, 480, 9U, 0U }, { 0, 3200, 3072, 3776, 9U, 0U },
  { 3072, 1408, 5504, 3456, 9U, 0U }, { 2304, 4288, 4608, 4544, 9U, 0U },
  { 6144, 4352, 8192, 4608, 9U, 0U }, { 7168, 0, 7680, 512, 9U, 0U },
  { 7680, 0, 8192, 512, 9U, 0U }, { 7680, 512, 8192, 1024, 9U, 0U },
  { 7168, 512, 7680, 1024, 9U, 0U }, { 7680, 1024, 8192, 1536, 9U, 0U },
  { 7168, 1024, 7680, 1536, 9U, 0U }, { 6656, 512, 7168, 1024, 9U, 0U },
  { 6144, 2560, 8192, 2816, 9U, 0U }, { 6144, 2816, 8192, 3072, 9U, 0U },
  { 6144, 3584, 8192, 3840, 9U, 0U }, { 6144, 3840, 8192, 4096, 9U, 0U },
  { 6144, 3072, 8192, 3328, 9U, 0U }, { 6144, 4096, 8192, 4352, 9U, 0U },
  { 6144, 3328, 8192, 3584, 9U, 0U }, { 5760, 2944, 5952, 3328, 9U, 0U },
  { 5952, 2944, 6144, 3328, 9U, 0U }, { 0, 7552, 4096, 7808, 9U, 0U },
  { 4096, 7552, 8192, 7808, 9U, 0U }, { 0, 7296, 4096, 7552, 9U, 0U },
  { 4096, 7296, 8192, 7552, 9U, 0U }, { 0, 7040, 4096, 7296, 9U, 0U },
  { 4096, 7040, 8192, 7296, 9U, 0U }, { 0, 6784, 4096, 7040, 9U, 0U },
  { 4096, 6784, 8192, 7040, 9U, 0U }, { 0, 6528, 4096, 6784, 9U, 0U },
  { 4096, 6528, 8192, 6784, 9U, 0U }, { 0, 5248, 4096, 5504, 9U, 0U },
  { 4320, 5248, 6368, 5504, 9U, 0U }, { 4320, 4992, 6368, 5248, 9U, 0U },
  { 4320, 4736, 6368, 4992, 9U, 0U }, { 5632, 2560, 6144, 2944, 9U, 0U },
  { 6528, 5664, 8192, 5952, 9U, 0U }, { 6528, 5376, 8192, 5664, 9U, 0U },
  { 6368, 4992, 8192, 5376, 9U, 0U }, { 6368, 4608, 8192, 4992, 9U, 0U },
  { 5632, 1792, 8192, 2560, 9U, 0U }, { 5504, 1408, 5888, 1536, 9U, 0U },
  { 0, 4288, 2304, 4576, 9U, 0U }, { 0, 4576, 3840, 4816, 9U, 0U },
  { 0, 5504, 6400, 6016, 9U, 0U }, { 0, 6016, 6400, 6528, 9U, 0U },
  { 0, 0, 4096, 4096, 10U, 0U }, { 0, 0, 1536, 1536, 11U, 0U },
  { 1536, 0, 3072, 1536, 11U, 0U }, { 3072, 0, 4608, 1536, 11U, 0U },
  { 4608, 0, 6144, 1536, 11U, 0U }, { 6144, 0, 7680, 1536, 11U, 0U },
  { 0, 1536, 1536, 3072, 11U, 0U }, { 1536, 1536, 3072, 3072, 11U, 0U },
  { 3072, 1536, 4608, 3072, 11U, 0U }, { 4608, 1536, 6144, 3072, 11U, 0U },
  { 6144, 1536, 7680, 3072, 11U, 0U }, { 0, 3072, 1536, 4608, 11U, 0U },
  { 1536, 3072, 3072, 4608, 11U, 0U }, { 3072, 3072, 4608, 4608, 11U, 0U },
  { 4608, 3072, 6144, 4608, 11U, 0U }, { 6144, 3072, 7680, 4608, 11U, 0U },
};

static const int32_t kYesNoRects[8] = { 208, 400, 253, 412, 253, 400, 308, 412 };

static const char* const kTitleMenuLabels[7] = {
  "NEW GAME", "LOAD GAME", "CONTINUE", "OPTIONS", "EXTRA", "MAP SELECT", "QUIT GAME"
};

// helper: active task pointer global accessor
inline uint8_t* cur_task_ptr() {
  return reinterpret_cast<uint8_t*>(CL_GLOBAL_VAR(uintptr_t, g_CurrentTaskPtr, 0x00ad99f4));
}

// helper: MC system notice sprite slot accessor
inline CL2DSprite* mc_sys_sprite(int idx) {
#if defined(CL_WIN32_HOOK)
  return reinterpret_cast<CL2DSprite*>(0x00677378 + static_cast<size_t>(idx) * 0x68U);
#else
  return &cl_globals::g_McSysSprites[idx];
#endif
}

// helper: title submenu sprite slot accessor
inline CL2DSprite* title_sub_sprite() {
#if defined(CL_WIN32_HOOK)
  return reinterpret_cast<CL2DSprite*>(0x00673d88);
#else
  return &cl_globals::g_TitleSubSprite;
#endif
}

// helper: title notice sprite slot accessor
inline CL2DSprite* title_notice_sprite() {
#if defined(CL_WIN32_HOOK)
  return reinterpret_cast<CL2DSprite*>(0x00673e00);
#else
  return &cl_globals::g_TitleNoticeSpriteObj;
#endif
}

} // namespace

// 0x00405ba0 FUN_00405ba0 (CL_NoOp_00405ba0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_NoOp_00405ba0(void) {}

// 0x004facd0 FUN_004facd0 (CL_Rand16)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Rand16(void) {
  uint32_t& seed = CL_GLOBAL_VAR(uint32_t, g_PrngSeed, 0x00ad6410);
  seed = seed * 0x10dcdU + 1U;
  return seed >> 16;
}

// 0x00403840 FUN_00403840 (CL_Mouse_GetVirtualXY)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Mouse_GetVirtualXY(int32_t* out_x, int32_t* out_y) {
  const uint32_t w = CL_GLOBAL_VAR(uint32_t, g_ScreenW, 0x00630ba0);
  const uint32_t h = CL_GLOBAL_VAR(uint32_t, g_ScreenH, 0x00630ba4);
  const int32_t mx = static_cast<int32_t>(CL_GLOBAL_VAR(uint32_t, g_PadUiAxisCur, 0x006320f8));
  const int32_t my = static_cast<int32_t>(CL_GLOBAL_VAR(uint32_t, g_PadUiButtonCur, 0x006320fc));
  if (out_x) {
    *out_x = static_cast<int32_t>((static_cast<double>(mx) * static_cast<double>(0x200)) / static_cast<double>(w));
  }
  if (out_y) {
    *out_y = static_cast<int32_t>((static_cast<double>(my) * static_cast<double>(0x1c0)) / static_cast<double>(h));
  }
}

// 0x00403810 FUN_00403810 (CL_Mouse_HasMoved)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t CL_CDECL CL_Mouse_HasMoved(void) {
  if (CL_GLOBAL_PTR(uint32_t, g_TransientCopyDst, 0x00632108)[0] ==
          CL_GLOBAL_VAR(uint32_t, g_PadUiAxisCur, 0x006320f8) &&
      0U == CL_GLOBAL_VAR(uint32_t, g_PadUiButtonCur, 0x006320fc)) {
    return 0U;
  }
  return 1U;
}

// 0x00403910 FUN_00403910
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Mouse_GetLeftClick(void) {
  return CL_GLOBAL_VAR(uint32_t, g_PadUiTrigCur, 0x00632104) & 0xffU;
}

// 0x00403920 FUN_00403920
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t CL_CDECL CL_Mouse_GetRightClick(void) {
  return static_cast<uint8_t>((CL_GLOBAL_VAR(uint32_t, g_PadUiTrigCur, 0x00632104) >> 8) & 0xffU);
}

// 0x00403930 FUN_00403930
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Mouse_ClearClicks(void) {
  CL_GLOBAL_VAR(uint32_t, g_PadUiTrigCur, 0x00632104) &= 0xff000000U;
}

// 0x00403950 FUN_00403950
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_Mouse_HitTestRects(const int32_t* rects, int32_t count) {
  int32_t mx = 0, my = 0;
  CL_Mouse_GetVirtualXY(&mx, &my);
  for (int32_t i = 0; i < count; ++i) {
    const int32_t* r = rects + i * 4;
    if (r[0] <= mx && mx <= r[2] && r[1] <= my && my <= r[3]) {
      return i;
    }
  }
  return -1;
}

// 0x00403740 FUN_00403740 (CL_Sfx_PlayStub)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Sfx_PlayStub(uint32_t id, uint32_t a, uint32_t b, uint32_t c) {
  CL_Sound_PlaySe(static_cast<int32_t>(id), static_cast<int32_t>(a),
                  static_cast<int32_t>(b), static_cast<int32_t>(c));
}

// 0x0041ac60 FUN_0041ac60 (CL_Title_PollController)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Title_PollController(int32_t port) {
  const int16_t* ang_arr = CL_GLOBAL_PTR(int16_t, g_PadStickAngle, 0x00ad99f8);
  const int16_t ang = ang_arr[1 + port * 2];
  uint32_t dir = 0U;
  if (ang == -1) {
    dir = 0U;
    CL_GLOBAL_VAR(int32_t, g_AnalogRepeatTimer, 0x006754c0) = 0;
  } else if (ang < 0x20) {
    if (ang <= 0x5f) dir = (ang < 0xe0) ? 0x1000U : 0x1000U;
    if (ang > 0x9f) dir = (ang < 0xe0) ? 0x8000U : 0x1000U;
  } else if (ang < 0x60) {
    dir = 0x2000U;
  } else if (ang < 0xa0) {
    dir = 0x4000U;
  } else if (ang < 0xe0) {
    dir = 0x8000U;
  } else {
    dir = 0x1000U;
  }

  uint32_t trig = 0U;
  uint32_t& rep_state = CL_GLOBAL_VAR(uint32_t, g_AnalogRepeatState, 0x006754c4);
  int32_t& rep_timer = CL_GLOBAL_VAR(int32_t, g_AnalogRepeatTimer, 0x006754c0);
  uint32_t& last_dir = CL_GLOBAL_VAR(uint32_t, g_AnalogLastDirBit, 0x00674128);
  if (rep_state == 0U && dir != 0U) {
    rep_state = 1U;
    rep_timer = 0x10;
    trig = dir;
  } else if (dir == last_dir) {
    --rep_timer;
    if (rep_timer < 0) {
      rep_timer = 4;
      trig = dir;
    }
  } else {
    rep_state = 0U;
  }
  last_dir = dir;
  uint32_t* btn_cur = CL_GLOBAL_PTR(uint32_t, g_PadBtnCur, 0x00ad9d0c);
  if ((btn_cur[port] & 0xf000U) == 0U) {
    btn_cur[port] |= dir;
    return trig;
  }
  return 0U;
}

// 0x00403280 FUN_00403280 (CL_Iht_FormatPath)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Iht_FormatPath(int32_t iht_id) {
  if (iht_id < 0) return 0U;
  char* dst = CL_GLOBAL_PTR(char, g_IhtPathBuf, 0x00630f00);
  int32_t idx = iht_id;
  for (int pass = 0; pass < 2; ++pass) {
    const char* base = (pass == 0) ? ".\\IHT\\" : ".\\IHT\\PC\\";
    const CLIhtTableEntry* tbl = (pass == 0) ? kIhtTbl0 : kIhtTbl1;
    for (int i = 0; tbl[i].prefix != nullptr; ++i) { /* 0x4032c9: cmpb $0x0,(%eax); je 0x4032e5 */
      if (idx <= tbl[i].max_idx) {
        if (tbl[i].digits == 0) {
          snprintf(dst, 260, "%s%s.tm2", base, tbl[i].prefix);
        } else if (tbl[i].digits == 2) {
          snprintf(dst, 260, "%s%s%02d.tm2", base, tbl[i].prefix, idx);
        } else {
          snprintf(dst, 260, "%s%s%03d.tm2", base, tbl[i].prefix, idx);
        }
        return 1U;
      }
      idx += -1 - tbl[i].max_idx;
    }
  }
  return 0U;
}

// 0x0040ecf0 FUN_0040ecf0 (CL_PermTex_Lookup)
// @verified: emu_ab
// @vita: yes
extern "C" uintptr_t CL_CDECL CL_PermTex_Lookup(int32_t key) {
  static const int32_t kKeys[9] = { 15936, 15744, 15872, 15616, 15808, 15824, 15872, 15616, 15488 };
  if (key < 0) return 0;
  uintptr_t* handles = CL_GLOBAL_PTR(uintptr_t, g_PermTexHandles, 0x005b2270);
  for (int i = 0; i < 9; ++i) {
    if (kKeys[i] == key) return handles[i];
  }
  return 0;
}

// 0x0040ed20 FUN_0040ed20
// @verified: emu_ab
// @vita: yes
extern "C" uintptr_t CL_CDECL CL_PermTex_BySlot(uint32_t slot) {
  switch (slot) {
    case 0: case 2: return CL_PermTex_Lookup(0x3e00);
    case 1: case 3: return CL_PermTex_Lookup(0x3d00);
    case 4: return CL_PermTex_Lookup(0x3dc0);
    case 5: return CL_PermTex_Lookup(0x3dd0);
    case 6: return CL_PermTex_Lookup(0x3e40);
    case 7: return CL_PermTex_Lookup(0x3d80);
    default: return 0;
  }
}

// 0x00417550 FUN_00417550 (CL_PermTex_GetSlot8Handle)
// @verified: emu_ab
// @vita: yes
extern "C" uintptr_t CL_CDECL CL_PermTex_GetSlot8Handle(void) {
  const uint8_t* base = CL_GLOBAL_PTR(uint8_t, g_HudMsgBannerState_00673b60, 0x00673b60);
  uint32_t v = 0U;
  memcpy(&v, base + 0x38U, sizeof(v));
  return reinterpret_cast<uintptr_t>(cl_ptr32_decode<void>(v));
}

// 0x00403380 FUN_00403380
// @verified: emu_ab
// @vita: yes
extern "C" uintptr_t CL_CDECL CL_PermTex_ResolveHandle(uint32_t slot) {
  if (slot <= 7U) return CL_PermTex_BySlot(slot);
  if (slot == 8U) return CL_PermTex_GetSlot8Handle();
  if (slot == 9U) return CL_GLOBAL_VAR(uintptr_t, g_InterConfirmTex0_0067322c, 0x0067322c);
  if (slot == 10U) return CL_GLOBAL_VAR(uintptr_t, g_InterConfirmTex1_00673230, 0x00673230);
  if (slot == 11U) return CL_GLOBAL_VAR(uintptr_t, g_Unk00673234, 0x00673234);
  return 0;
}

// 0x004033e0 FUN_004033e0
// @verified: emu_ab
// @vita: yes
extern "C" bool CL_CDECL CL_PermTex_BindSlot(uint32_t slot) {
  CL_2DTex_Bind(CL_PermTex_ResolveHandle(slot));
  return true;
}

// 0x00411830 FUN_00411830 (CL_PermTex_DrawQuad)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_PermTex_DrawQuad(
    int32_t unused_a, int32_t x_fp4, int32_t y_fp4, int32_t rect_idx,
    uint32_t color, uint32_t flags) {
  (void)unused_a;
  const CLPermAtlasRect& r = kPermAtlasRects[rect_idx];
  int32_t x0 = x_fp4 - 8;
  int32_t x1 = (x0 - r.x0) + r.x1;
  int32_t y0 = y_fp4 - 8;
  int32_t y1 = (r.y1 - r.y0) + y0;
  typedef int32_t (CL_STDCALL *PFN_SetRS)(void*, uint32_t, uint32_t);
  if ((flags & 0x10U) != 0U) {
    const int32_t t = x0; x0 = x1; x1 = t;
    const uintptr_t dev_addr = CL_GLOBAL_VAR(uintptr_t, g_D3DDeviceGlobal, 0x00b4dbd0);
    if (dev_addr != 0U) {
      void* dev = reinterpret_cast<void*>(dev_addr);
      void** vt = *reinterpret_cast<void***>(dev);
      reinterpret_cast<PFN_SetRS>(vt[0xc8U / 4U])(dev, 0x16U, 1U);
    }
  }
  if ((flags & 0x20U) != 0U) {
    const int32_t t = y0; y0 = y1; y1 = t;
    const uintptr_t dev_addr = CL_GLOBAL_VAR(uintptr_t, g_D3DDeviceGlobal, 0x00b4dbd0);
    if (dev_addr != 0U) {
      void* dev = reinterpret_cast<void*>(dev_addr);
      void** vt = *reinterpret_cast<void***>(dev);
      reinterpret_cast<PFN_SetRS>(vt[0xc8U / 4U])(dev, 0x16U, 1U);
    }
  }
  CL_PermTex_BindSlot(r.tex_slot);
  CL_D3D_ApplyTexBlend(static_cast<int32_t>(flags & 0xfU));
  CL_D3D_Apply2DFlags(0x156U);
  float v[18]{};
  v[3] = static_cast<float>(color & 0xffU) * 0.0078125f;
  v[4] = static_cast<float>((color >> 8) & 0xffU) * 0.0078125f;
  v[5] = static_cast<float>((color >> 16) & 0xffU) * 0.0078125f;
  v[6] = static_cast<float>((color >> 24) & 0xffU) * 0.0078125f;
  v[12] = v[3]; v[13] = v[4]; v[14] = v[5]; v[15] = v[6];
  const float z = CL_ConvertDepthIndexToZ(0x100);
  v[0] = static_cast<float>(x0) * 0.0625f;
  v[1] = static_cast<float>(y0) * 0.0625f;
  v[2] = z;
  v[7] = static_cast<float>(r.x0) * 0.0625f;
  v[8] = static_cast<float>(r.y0) * 0.0625f;
  v[9] = static_cast<float>(x1) * 0.0625f;
  v[10] = static_cast<float>(y1) * 0.0625f;
  v[11] = z;
  v[16] = static_cast<float>(r.x1) * 0.0625f;
  v[17] = static_cast<float>(r.y1) * 0.0625f;
  CL_2D_EmitVerticesScaled(4, 4, v, 2, 1U);
  CL_D3D_ApplyTexBlend(0);
}

// 0x0040e530 FUN_0040e530
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Msg_FreeAllTextures(void) {
  uintptr_t* tex = CL_GLOBAL_PTR(uintptr_t, g_MsgSlotTex, 0x00673308);
  for (int i = 0; i < 8; ++i) {
    if (tex[i] != 0) {
      CL_2DTex_FreeHandle(tex[i]);
      tex[i] = 0;
    }
  }
}

// 0x0040ea30 FUN_0040ea30
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Msg_ResetPos(void) {
  CL_GLOBAL_VAR(int32_t, g_MsgX, 0x006732b0) = 0;
  CL_GLOBAL_VAR(int32_t, g_MsgY, 0x006732b4) = 0x144;
}

// 0x0040ea50 FUN_0040ea50
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Msg_SetPos(int32_t x, int32_t y) {
  CL_GLOBAL_VAR(int32_t, g_MsgX, 0x006732b0) = x;
  CL_GLOBAL_VAR(int32_t, g_MsgY, 0x006732b4) = y;
}

// 0x0040e560 FUN_0040e560
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Msg_InitCache(void) {
  CL_GLOBAL_VAR(int32_t, g_MsgCurId, 0x006732a0) = -1;
  CL_GLOBAL_VAR(int32_t, g_MsgPrevId, 0x006732a4) = -1;
  CL_GLOBAL_VAR(int32_t, g_MsgCurSlot, 0x006732a8) = -1;
  CL_GLOBAL_VAR(int32_t, g_MsgLruSeq, 0x006732ac) = 1;
  CL_GLOBAL_VAR(uint32_t, g_MsgColor, 0x006732b8) = 0x70606060U;
  CL_GLOBAL_VAR(uint8_t, g_MsgDrawActive, 0x006732c0) = 0U;
  CLMsgSlot* slots = CL_GLOBAL_PTR(CLMsgSlot, g_MsgSlots, 0x006732c4);
  for (int i = 0; i < 8; ++i) {
    slots[i].id = -1;
    slots[i].lru = 0;
  }
  CL_Msg_ResetPos();
  CL_Msg_FreeAllTextures();
}

// 0x0040e910 FUN_0040e910
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Iht_LoadToSlot(int32_t iht_id, int32_t slot) {
  if (slot < 0 || slot >= 8) return 0U;
  if (CL_Iht_FormatPath(iht_id) != 1U) return 1U;
  uintptr_t* tex = CL_GLOBAL_PTR(uintptr_t, g_MsgSlotTex, 0x00673308);
  if (tex[slot] != 0) {
    CL_2DTex_FreeHandle(tex[slot]);
    tex[slot] = 0;
  }
  const char* src = CL_GLOBAL_PTR(char, g_IhtPathBuf, 0x00630f00);
  if (strlen(src) < 0x104U) {
    char check_path[260]{};
    snprintf(check_path, sizeof(check_path), "%s", src);
    CL_Path_ReplaceTm2WithTga(check_path);
    if (static_cast<int32_t>(CL_GetFileSize(check_path)) > 0) {
      tex[slot] = CL_2DTex_LoadFile(src, 0U);
      return 1U;
    }
  }
  return 0U;
}

// 0x0040e890 FUN_0040e890
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_Msg_GetOrLoadSlot(int32_t iht_id) {
  if (iht_id == -1) return -1;
  CLMsgSlot* slots = CL_GLOBAL_PTR(CLMsgSlot, g_MsgSlots, 0x006732c4);
  int32_t& seq = CL_GLOBAL_VAR(int32_t, g_MsgLruSeq, 0x006732ac);
  int32_t oldest_idx = 0;
  int32_t oldest_val = slots[0].lru;
  for (int i = 0; i < 8; ++i) {
    if (slots[i].id == iht_id) {
      slots[i].lru = seq++;
      return i;
    }
    if (slots[i].lru < oldest_val) {
      oldest_val = slots[i].lru;
      oldest_idx = i;
    }
  }
  slots[oldest_idx].id = iht_id;
  slots[oldest_idx].lru = seq++;
  if (CL_Iht_LoadToSlot(iht_id, oldest_idx) != 0U) {
    return oldest_idx;
  }
  return -1;
}

// 0x0040e9f0 FUN_0040e9f0
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Msg_SetId(int32_t iht_id) {
  CL_GLOBAL_VAR(uint32_t, g_MsgColor, 0x006732b8) = 0x70606060U;
  CL_GLOBAL_VAR(int32_t, g_MsgCurId, 0x006732a0) = iht_id;
}

// 0x00403090 FUN_00403090 (CL_Gs_ApplyFilterState)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Gs_ApplyFilterState(uint64_t tex1_reg) {
  const uintptr_t dev_addr = CL_GLOBAL_VAR(uintptr_t, g_D3DDeviceGlobal, 0x00b4dbd0);
  void* dev = reinterpret_cast<void*>(dev_addr);
  void** vt = *reinterpret_cast<void***>(dev);
  typedef int32_t (CL_STDCALL *PFN_SetTSS)(void*, uint32_t, uint32_t, uint32_t);
  auto set_tss = reinterpret_cast<PFN_SetTSS>(vt[0xfc / 4]);
  set_tss(dev, 0U, 0x10U, ((tex1_reg & 0x20ULL) != 0ULL) ? 2U : 1U);
  const uint32_t mmin = static_cast<uint32_t>((tex1_reg >> 6U) & 7ULL);
  const uint32_t min_f = (mmin == 1U || mmin == 3U || mmin == 5U) ? 2U : 1U;
  set_tss(dev, 0U, 0x11U, min_f);
  set_tss(dev, 0U, 0x10U, 2U);
  set_tss(dev, 0U, 0x11U, 2U);
}

// 0x00403150 FUN_00403150 (CL_Gs_ApplyClampState)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Gs_ApplyClampState(uint64_t clamp_reg) {
  extern void CL_CDECL CL_D3D_SetStateFlag(uint32_t state_id, int32_t value);
  const uint32_t wm = static_cast<uint32_t>(clamp_reg & 3ULL);
  CL_D3D_SetStateFlag(0x6eU, (wm == 0U || wm > 2U) ? 0 : 1);
  const uint32_t wt = static_cast<uint32_t>((clamp_reg >> 2U) & 3ULL);
  CL_D3D_SetStateFlag(0x6fU, (wt == 0U || wt > 2U) ? 0 : 1);
}

// 0x0040e600 FUN_0040e600
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Msg_DrawWindow(void) {
  int32_t& cur = CL_GLOBAL_VAR(int32_t, g_MsgCurId, 0x006732a0);
  int32_t& prev = CL_GLOBAL_VAR(int32_t, g_MsgPrevId, 0x006732a4);
  int32_t& slot = CL_GLOBAL_VAR(int32_t, g_MsgCurSlot, 0x006732a8);
  if (cur != prev) {
    prev = cur;
    slot = CL_Msg_GetOrLoadSlot(cur);
  }
  if (slot == -1) return;
  uintptr_t* tex = CL_GLOBAL_PTR(uintptr_t, g_MsgSlotTex, 0x00673308);
  if (tex[slot] != 0) {
    CL_2DTex_Bind(tex[slot]);
  }
  int32_t wh[2] = { 0, 0 };
  if (CL_2DTex_GetSize(tex[slot], wh) == 1U) {
    const int32_t x_fp4 = CL_GLOBAL_VAR(int32_t, g_MsgX, 0x006732b0) * 16 - 8;
    const int32_t y_fp4 = CL_GLOBAL_VAR(int32_t, g_MsgY, 0x006732b4) * 16 - 8;
    CL_GsBlend_Apply(0x48ULL);
    CL_GsTest_Apply(0x38002ULL);
    CL_Gs_ApplyFilterState(0ULL);
    CL_Gs_ApplyClampState(5ULL);
    CL_D3D_Apply2DFlags(0x156U);
    const uint32_t c = CL_GLOBAL_VAR(uint32_t, g_MsgColor, 0x006732b8);
    const float z = CL_ConvertDepthIndexToZ(0x100);
    float v[18]{};
    v[0] = static_cast<float>(x_fp4) * 0.0625f;
    v[1] = static_cast<float>(y_fp4) * 0.0625f;
    v[2] = z;
    v[3] = static_cast<float>(c & 0xffU) * 0.0078125f;
    v[4] = static_cast<float>((c >> 8) & 0xffU) * 0.0078125f;
    v[5] = static_cast<float>((c >> 16) & 0xffU) * 0.0078125f;
    v[6] = static_cast<float>((c >> 24) & 0xffU) * 0.0078125f;
    v[7] = 0.0f;
    v[8] = 0.0f;
    v[9]  = static_cast<float>(x_fp4 + wh[0] * 16) * 0.0625f;
    v[10] = static_cast<float>(y_fp4 + wh[1] * 16) * 0.0625f;
    v[11] = z;
    v[12] = v[3]; v[13] = v[4]; v[14] = v[5]; v[15] = v[6];
    v[16] = static_cast<float>(wh[0] * 16) * 0.0625f;
    v[17] = static_cast<float>(wh[1] * 16) * 0.0625f;
    CL_2D_EmitVerticesScaled(4, 4, v, 2, 1U);
    CL_GsBlend_Apply(0x44ULL);
    CL_GsTest_Apply(0x50000ULL);
    CL_Gs_ApplyClampState(5ULL);
  }
}

// 0x0040e4b0 FUN_0040e4b0
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_MsgBox_SetMode(int32_t mode) {
  uint8_t* work = reinterpret_cast<uint8_t*>(
      CL_GLOBAL_PTR(uint32_t, g_MsgWinWork, 0x006717e8));
  uint8_t val = static_cast<uint8_t>(mode);
  if (mode == 1) {
    if ((work[0] & 1U) != 0U) {
      val = 2U;
    }
  } else if (mode == 9) {
    val = static_cast<uint8_t>(
        (CL_GLOBAL_PTR(uint32_t, g_MissionConfigWork, 0x00ad9b30)[0x30U / 4U] >> 0x1cU) + 9U);
  }
  CL_GLOBAL_VAR(uint8_t, g_MsgBoxType, 0x00671850) = val;
  work[0x68] = val;
}

// 0x0040e4f0 FUN_0040e4f0
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_MsgBox_Open(int32_t mode) {
  CL_GLOBAL_VAR(uint8_t, g_MsgBoxOpen, 0x00671856) = 1U;
  reinterpret_cast<uint8_t*>(
      CL_GLOBAL_PTR(uint32_t, g_MsgWinWork, 0x006717e8))[0x6e] = 1U;
  CL_MsgBox_SetMode(mode);
}

extern "C" void  CL_CDECL CL_D3D_SetStateFlag(uint32_t op, int32_t val);  // 0x00540550
extern "C" float CL_CDECL CL_ConvertDepthIndexToZ(int32_t z_idx);         // 0x00402e00

// 0x0042bbb0 FUN_0042bbb0 (CL_Ui_DrawNineSliceBox)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Ui_DrawNineSliceBox(
    int32_t x, int32_t y, int32_t w, int32_t h,
    int32_t pad_x, int32_t pad_y, int32_t corner_w, int32_t corner_h,
    uint32_t color, int32_t flags, int32_t mode) {
  (void)flags;
  (void)mode;
  CL_D3D_SetStateFlag(0x28U, 1);
  CL_D3D_SetStateFlag(0x1eU, 1);
  CL_2DTex_Bind(0U);
  void* dev = reinterpret_cast<void*>(CL_GLOBAL_VAR(uintptr_t, g_D3DDeviceGlobal, 0x00b4dbd0));
  typedef int32_t (CL_STDCALL *PFN_SetRS)(void*, uint32_t, uint32_t);
  if (dev) {
    void** vt = *reinterpret_cast<void***>(dev);
    reinterpret_cast<PFN_SetRS>(vt[50])(dev, 0x16U, 1U);
  }

  const float z = CL_ConvertDepthIndexToZ(0x100);
  const float x0 = static_cast<float>(x - pad_y) * 0.0625f;
  const float x1 = static_cast<float>(x) * 0.0625f;
  const float x2 = static_cast<float>(x + w) * 0.0625f;
  const float x3 = static_cast<float>(x + w + pad_y) * 0.0625f;
  const float y0 = static_cast<float>(y - pad_y) * 0.0625f;
  const float y1 = static_cast<float>(y) * 0.0625f;
  const float y2 = static_cast<float>(y + h) * 0.0625f;
  const float y3 = static_cast<float>(y + h + pad_y) * 0.0625f;

  const float r = static_cast<float>(color & 0xffU) * 0.0078125f;
  const float g = static_cast<float>((color >> 8U) & 0xffU) * 0.0078125f;
  const float b = static_cast<float>((color >> 16U) & 0xffU) * 0.0078125f;
  const float a = static_cast<float>((color >> 24U) & 0xffU) * 0.0078125f;

  struct NineSliceVert {
    float x, y, z, rhw;
    float cr, cg, cb, ca;
    float u, v, q;
  };
  auto set_v = [&](NineSliceVert& v, float vx, float vy, float va) {
    v.x = vx; v.y = vy; v.z = z; v.rhw = 1.0f;
    v.cr = r; v.cg = g; v.cb = b; v.ca = va;
    v.u = 0.0f; v.v = 0.0f; v.q = 1.0f;
  };

  NineSliceVert strip[8]{};
  set_v(strip[0], x0, y1, 0.0f); set_v(strip[1], x0, y2, 0.0f);
  set_v(strip[2], x1, y1, a);    set_v(strip[3], x1, y2, a);
  set_v(strip[4], x2, y1, a);    set_v(strip[5], x2, y2, a);
  set_v(strip[6], x3, y1, 0.0f); set_v(strip[7], x3, y2, 0.0f);
  (void)CL_2D_EmitVerticesScaled(2U, 3U, strip, 8U, 1U);

  set_v(strip[0], x1, y0, 0.0f); set_v(strip[1], x2, y0, 0.0f);
  set_v(strip[2], x1, y1, a);    set_v(strip[3], x2, y1, a);
  (void)CL_2D_EmitVerticesScaled(2U, 3U, strip, 4U, 1U);

  set_v(strip[0], x1, y2, a);    set_v(strip[1], x2, y2, a);
  set_v(strip[2], x1, y3, 0.0f); set_v(strip[3], x2, y3, 0.0f);
  (void)CL_2D_EmitVerticesScaled(2U, 3U, strip, 4U, 1U);

  const float px0 = static_cast<float>(x - pad_x) * 0.0625f;
  const float px1 = static_cast<float>(x + w + pad_x) * 0.0625f;
  const float cx0 = static_cast<float>(x - corner_w) * 0.0625f;
  const float cy0 = static_cast<float>(y - corner_h) * 0.0625f;
  const float cx1 = static_cast<float>(x + w + corner_w) * 0.0625f;
  const float cy1 = static_cast<float>(y + h + corner_h) * 0.0625f;

  set_v(strip[0], x1, y1, a);    set_v(strip[1], px0, y1, 0.0f);
  set_v(strip[2], cx0, cy0, 0.0f); set_v(strip[3], x1, y0, 0.0f);
  (void)CL_2D_EmitVerticesScaled(3U, 3U, strip, 4U, 1U);

  set_v(strip[0], x2, y1, a);    set_v(strip[1], px1, y1, 0.0f);
  set_v(strip[2], cx1, cy0, 0.0f); set_v(strip[3], x2, y0, 0.0f);
  (void)CL_2D_EmitVerticesScaled(3U, 3U, strip, 4U, 1U);

  set_v(strip[0], x1, y2, a);    set_v(strip[1], px0, y2, 0.0f);
  set_v(strip[2], cx0, cy1, 0.0f); set_v(strip[3], x1, y3, 0.0f);
  (void)CL_2D_EmitVerticesScaled(3U, 3U, strip, 4U, 1U);

  set_v(strip[0], x2, y2, a);    set_v(strip[1], px1, y2, 0.0f);
  set_v(strip[2], cx1, cy1, 0.0f); set_v(strip[3], x2, y3, 0.0f);
  (void)CL_2D_EmitVerticesScaled(3U, 3U, strip, 4U, 1U);

  if (dev) {
    void** vt = *reinterpret_cast<void***>(dev);
    reinterpret_cast<PFN_SetRS>(vt[50])(dev, 0x16U, 3U);
  }
}

// 0x0040e5c0 FUN_0040e5c0
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Msg_DrawBackdrop(void) {
  if (CL_GLOBAL_VAR(uint8_t, g_MsgDrawActive, 0x006732c0) != 0U) {
    CL_Ui_DrawNineSliceBox(0x2f0, 0x1450, 0x1a20, 0x5d0, 0x60, 0x60, 0x40, 0x40, 0x60000000U, 0, 1);
  }
}

// 0x004278b0 FUN_004278b0
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_McBox_SetFlags(void* box_ptr, uint8_t flags) {
  uint8_t* p = reinterpret_cast<uint8_t*>(box_ptr);
  p[0x54] = flags & 0x80U;
  p[0x53] = 0U;
  p[0x55] = flags & 1U;
  p[0x56] = 0U;
}

// 0x00407cc0 FUN_00407cc0 (CL_Save_UpdateChecksum)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Save_UpdateChecksum(void) {
  uint8_t* sys = CL_GLOBAL_PTR(uint8_t, g_SaveSysBuf, 0x00ad7528);
  uint32_t sum = 0x11803U;
  for (int i = 4; i < 0x1650; ++i) {
    sum += sys[i];
  }
  *reinterpret_cast<uint32_t*>(sys) = sum;
}

// 0x00407b50 FUN_00407b50 (CL_Save_PackConfig)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Save_PackConfig(void) {
  const uint32_t* cfg = CL_GLOBAL_PTR(uint32_t, g_GameConfig, 0x00ad0410);
  uint8_t* sys = CL_GLOBAL_PTR(uint8_t, g_SaveSysBuf, 0x00ad7528);
  memcpy(sys + 0x410, cfg, 0x30U);
#if !defined(CL_WIN32_HOOK)
  memcpy(CL_GLOBAL_PTR(uint32_t, g_MenuConfigBak, 0x00ad7938), cfg, 0x30U);
#endif
  CL_Save_UpdateChecksum();
}

// 0x00407d30 FUN_00407d30 (CL_Save_VerifyChecksum)
// @verified: emu_ab
// @vita: yes
extern "C" bool CL_CDECL CL_Save_VerifyChecksum(void) {
  const uint8_t* sys = CL_GLOBAL_PTR(uint8_t, g_SaveSysBuf, 0x00ad7528);
  uint32_t sum = 0x11803U;
  for (int i = 4; i < 0x1650; ++i) {
    sum += sys[i];
  }
  return sum == *reinterpret_cast<const uint32_t*>(sys);
}

// 0x00407760 FUN_00407760
// @verified: emu_ab
// @vita: yes
extern "C" void* CL_CDECL CL_McCheck_ResetPtr(void) {
  int32_t* d = CL_GLOBAL_PTR(int32_t, g_McCheckData, 0x00671798);
  d[6] = 0;
  d[5] = 0;
  d[0] = 0;
  d[1] = 0;
  d[3] = 0x100000;
  d[4] = 1;
  d[7] = 1;
  d[2] = 2;
  return d;
}

// 0x004076a0 FUN_004076a0 (CL_Save_CheckSysFileExists)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_Save_CheckSysFileExists(void) {
  const uint32_t sz = CL_GetFileSize(".\\CL_UDSYS.DAT");
  return (sz == 0x1650U) ? 1 : -1;
}

// 0x004076e0 FUN_004076e0
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_McCheck_PrepWait(void) {
  return 1000;
}

// 0x004077e0 FUN_004077e0 (CL_Save_WriteAllFiles)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Save_WriteAllFiles(void) {
  extern void CL_CDECL CL_SetStartupError(const char* func, const char* msg);
  void* h = CL_CreateWriteFile(".\\CL_UDSYS.DAT");
  if (!h) { /* 0x407811: test %esi,%esi; jne 0x40784d */
    CL_SetStartupError("CL_Save_WriteAllFiles()", "Failed to open CL_UDSYS.DAT");
    return 0U;
  }
  const uint8_t ok_sys = CL_WriteFileExact(h, CL_GLOBAL_PTR(uint8_t, g_SaveSysBuf, 0x00ad7528), 0x1650U);
  CL_CloseFileHandle(h);
  if (ok_sys == 0U) return 0U;

  uint8_t* slots = CL_GLOBAL_PTR(uint8_t, g_SaveSlotsBuf, 0x00ad8b78);
  for (int i = 0; i < 6; ++i) {
    char p[128]{};
    snprintf(p, sizeof(p), ".\\CL_UD%02d.DAT", i);
    void* hs = CL_CreateWriteFile(p);
    if (!hs) return 0U; /* 0x4078d9: test %esi,%esi; je 0x407911 */
    const uint8_t ok = CL_WriteFileExact(hs, slots + i * 0x250, 0x250U);
    CL_CloseFileHandle(hs);
    if (ok == 0U) return 0U;
  }
  return 1U;
}

// 0x004077d0 FUN_004077d0
// @verified: emu_ab
// @vita: yes
extern "C" bool CL_CDECL CL_Save_WriteAllErrorCheck(void) {
  return static_cast<uint8_t>(CL_Save_WriteAllFiles()) == 0U;
}

// 0x004077b0 FUN_004077b0 (CL_Mc_CheckSysFile)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_Mc_CheckSysFile(void) {
  extern uint32_t CL_CDECL CL_Pad_SetVibration(int32_t, int32_t, int32_t, int32_t, int32_t);
  int32_t* d = CL_GLOBAL_PTR(int32_t, g_McCheckData, 0x00671798);
  const int32_t res = static_cast<int32_t>(CL_Pad_SetVibration(d[0], d[1], 0, 0, 0));
  d[6] = res; // 0x006717b0
  return res;
}

// 0x004079a0 FUN_004079a0 (CL_Save_ReadKind)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Save_ReadKind(int32_t kind) {
  extern void CL_CDECL CL_LoadOrInitUDConf2(void);
  if (kind == 0) {
    if (CL_GetFileSize(".\\CL_UDSYS.DAT") != 0x1650U) return 0U;
    if (CL_ReadEntireFile(".\\CL_UDSYS.DAT", CL_GLOBAL_PTR(uint8_t, g_SaveSysWork, 0x00ad0608)) == 0U) {
      return 0U;
    }
    CL_LoadOrInitUDConf2();
    return 1U;
  }
  if (kind == 1) {
    uint8_t* slots = CL_GLOBAL_PTR(uint8_t, g_SaveSlotsWork, 0x00ad1c58);
    for (int i = 0; i < 6; ++i) {
      char p[128]{};
      snprintf(p, sizeof(p), ".\\CL_UD%02d.DAT", i);
      if (CL_GetFileSize(p) == 0x250U) {
        if (CL_ReadEntireFile(p, slots + i * 0x250) == 0U) return 0U;
      } else {
        memset(slots + i * 0x250, 0, 0x250U);
      }
    }
  }
  return 1U;
}

// 0x00407980 FUN_00407980
// @verified: emu_ab
// @vita: yes
extern "C" bool CL_CDECL CL_Save_ReadKindError(int32_t kind) {
  return static_cast<uint8_t>(CL_Save_ReadKind(kind)) == 0U;
}

// 0x00407aa0 FUN_00407aa0
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Save_ClearBuffers(void) {
  memset(CL_GLOBAL_PTR(uint8_t, g_SaveSysBuf, 0x00ad7528), 0, 0x1650U);
  memset(CL_GLOBAL_PTR(uint8_t, g_SaveSlotsBuf, 0x00ad8b78), 0, 6U * 0x250U);
  memset(CL_GLOBAL_PTR(uint8_t, g_SaveSysWork, 0x00ad0608), 0, 0x1650U);
  memset(CL_GLOBAL_PTR(uint8_t, g_SaveSlotsWork, 0x00ad1c58), 0, 6U * 0x250U);
#if !defined(CL_WIN32_HOOK)
  memset(CL_GLOBAL_PTR(uint32_t, g_MenuConfigBak, 0x00ad7938), 0, 0x30U);
  memset(CL_GLOBAL_PTR(uint32_t, g_OptionBak, 0x00ad7978), 0, 0x1200U);
#endif
  CL_Save_PackConfig();
  CL_GLOBAL_PTR(int32_t, g_McCheckData, 0x00671798)[7] = 0;
}

// 0x00407c10 FUN_00407c10
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Save_CommitWorkToLive(void) {
  uint8_t* live = CL_GLOBAL_PTR(uint8_t, g_SaveSysBuf, 0x00ad7528);
  memcpy(live, CL_GLOBAL_PTR(uint8_t, g_SaveSysWork, 0x00ad0608), 0x1650U);
  memcpy(CL_GLOBAL_PTR(uint8_t, g_SaveSlotsBuf, 0x00ad8b78),
         CL_GLOBAL_PTR(uint8_t, g_SaveSlotsWork, 0x00ad1c58), 6U * 0x250U);
#if !defined(CL_WIN32_HOOK)
  memcpy(CL_GLOBAL_PTR(uint32_t, g_MenuConfigBak, 0x00ad7938), live + 0x410, 0x30U);
  memcpy(CL_GLOBAL_PTR(uint32_t, g_OptionBak, 0x00ad7978), live + 0x450, 0x1200U);
#endif
}

// 0x00407c30 FUN_00407c30
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Save_ApplyLoadedToGame(void) {
  extern void CL_CDECL CL_Save_UnpackSlot(void);
  const uint8_t* sys = CL_GLOBAL_PTR(uint8_t, g_SaveSysBuf, 0x00ad7528);
  memcpy(CL_GLOBAL_PTR(uint32_t, g_GameConfig, 0x00ad0410), sys + 0x410, 0x30U);
#if defined(CL_WIN32_HOOK)
  memcpy(reinterpret_cast<void*>(0x00ad03e8), sys + 0x440, 16U);
#else
  CL_GLOBAL_VAR(uint8_t, g_SaveFilePresent, 0x00ad03e8) = sys[0x440];
  CL_GLOBAL_VAR(uint8_t, g_SaveClearArcia, 0x00ad03e9)  = sys[0x441];
  CL_GLOBAL_VAR(uint8_t, g_SaveClearNorm, 0x00ad03ea)   = sys[0x442];
  CL_GLOBAL_VAR(uint8_t, g_Slot3LoadedFlag, 0x00ad03eb) = sys[0x443];
  CL_GLOBAL_VAR(uint8_t, g_ModeUnlockFlag, 0x00ad03ec)  = sys[0x444];
#endif
  memcpy(CL_GLOBAL_PTR(uint32_t, g_OptionData, 0x00afc6c0), sys + 0x450, 0x1200U);
  CL_Save_UnpackSlot();
}

// 0x00407da0 FUN_00407da0
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Save_HasAnySlotData(void) {
  const uint8_t* sys = CL_GLOBAL_PTR(uint8_t, g_SaveSysBuf, 0x00ad7528);
  if (*reinterpret_cast<const uint16_t*>(sys + 0x0e) != 0U) {
    return 2U;
  }
  const uint8_t* slots = CL_GLOBAL_PTR(uint8_t, g_SaveSlotsBuf, 0x00ad8b78);
  for (int i = 0; i < 6; ++i) {
    if (*reinterpret_cast<const uint32_t*>(slots + 0x0c + i * 0x250) != 0U) {
      return 1U;
    }
  }
  return 0U;
}

// 0x00428930 FUN_00428930
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_McSys_UnloadSprites(void) {
  for (int i = 0; i < 3; ++i) {
    auto* spr = mc_sys_sprite(i);
    if (spr->tex_handle != 0) {
      CL_2DTex_FreeHandle(spr->tex_handle);
      spr->tex_handle = 0;
    }
  }
}

// 0x004289b0 FUN_004289b0
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_McCheck_ResetState(void) {
  CL_GLOBAL_VAR(uint32_t, g_McSaveCheckState, 0x00677656) = 0U;
#if !defined(CL_WIN32_HOOK)
  CL_GLOBAL_VAR(uint32_t, g_McSlotCursor_00677658, 0x00677658) = 0U;
#endif
}

// 0x00428a60 FUN_00428a60
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_McSys_InitSprites(int32_t mode) {
  const uint32_t ret = CL_Title_GetConst243();
  CL_GLOBAL_VAR(int32_t, g_McMode, 0x006775f8) = mode;
  CL_GLOBAL_VAR(uint16_t, g_McFlowSub, 0x00677696) = 0U;
  CL_GLOBAL_VAR(int32_t, g_McPromptDone, 0x006776a0) = 0;
  CL_GLOBAL_VAR(int32_t, g_McErrCount, 0x006776a8) = 0;
  if (mode == 0 || (mode > 2 && mode < 7)) {
    static const char* const kSysPaths[3] = {
      "TIM\\MC\\SYS_000.TM2", "TIM\\MC\\SYS_001.TM2", "TIM\\MC\\SYS_002.TM2"
    };
    for (int i = 0; i < 3; ++i) {
      auto* spr = mc_sys_sprite(i);
      CL_2DSprite_Reload(spr, kSysPaths[i]);
      CL_2DSprite_SetBlendPreset(spr, 0);
      CL_2DSprite_SetPackedRGBA(spr, 0x70606060U);
    }
  }
  return ret;
}

// 0x00429200 FUN_00429200
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_McCheck_SyncCursor(void) {
  void* mc = reinterpret_cast<void*>(CL_GLOBAL_VAR(uintptr_t, g_CurrentMcCheckPtr, 0x006776c4));
  if (mc) {
    CL_GLOBAL_VAR(uint32_t, g_McSelectedSlot, 0x006775ec) =
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(mc) + 0x0c);
  }
}

// 0x004291c0 FUN_004291c0
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_McSave_CreateInitial(void) {
  CL_McCheck_ResetPtr();
  CL_McCheck_SyncCursor();
  int32_t* mc = reinterpret_cast<int32_t*>(CL_GLOBAL_VAR(uintptr_t, g_CurrentMcCheckPtr, 0x006776c4));
  int32_t res = mc[5]; // offset 0x14
  if (res == 0) {
    CL_Save_ClearBuffers();
    mc[5] = CL_Save_WriteAllErrorCheck() ? 1 : 0;
    res = mc[5];
  }
  return res;
}

// 0x00429220 FUN_00429220
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_McYesNo_Reset(int32_t default_yes) {
  uint8_t* work = reinterpret_cast<uint8_t*>(
      CL_GLOBAL_PTR(uint32_t, g_MsgWinWork, 0x006717e8));
  CL_McBox_SetFlags(work, 1U);
  const uint8_t lock = (default_yes == 0) ? 1U : 0U;
  CL_GLOBAL_VAR(uint8_t, g_MsgBoxConfirmLock, 0x0067183d) = lock;
  work[0x55] = lock;
  CL_GLOBAL_VAR(int32_t, g_McModalResult, 0x006775f0) = (default_yes != 0) ? 1 : 0;
  CL_GLOBAL_VAR(uint16_t, g_McYesNoState, 0x00677360) = 0U;
  CL_GLOBAL_VAR(int16_t, g_McYesNoTimer, 0x0067736c) = 0;
}

// 0x00429510 FUN_00429510
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_McConfirm_AutoReady(void) {
  CL_GLOBAL_VAR(int32_t, g_McPromptDone, 0x006776a0) = 0;
  return 1U;
}

// 0x00429260 FUN_00429260
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_McYesNo_Tick(void) {
  uint16_t& st = CL_GLOBAL_VAR(uint16_t, g_McYesNoState, 0x00677360);
  int16_t& timer = CL_GLOBAL_VAR(int16_t, g_McYesNoTimer, 0x0067736c);
  int32_t& res = CL_GLOBAL_VAR(int32_t, g_McModalResult, 0x006775f0);
  const int32_t mode = CL_GLOBAL_VAR(int32_t, g_McMode, 0x006775f8);
  uint32_t* btn_rep = CL_GLOBAL_PTR(uint32_t, g_PadBtnRepeatArr, 0x00ad9cf0);
  uint32_t* btn_trig = CL_GLOBAL_PTR(uint32_t, g_PadBtnTrigArr, 0x00ad9cf8);

  if (st == 0U) {
    st = 1U;
    CL_Mouse_ClearClicks();
  }
  if (st == 1U) {
    if (CL_Mouse_GetRightClick() != 0U) btn_trig[0] |= 0x20U;
    if (CL_Mouse_GetLeftClick() != 0U || CL_Mouse_HasMoved() == 1U) {
      const int32_t prev_res = res;
      const int32_t hit = CL_Mouse_HitTestRects(kYesNoRects, 2);
      if (hit != -1) {
        res = (hit == 0) ? 1 : 0;
        if (CL_Mouse_GetLeftClick() == 0U) {
          if (prev_res != res) CL_Sfx_PlayStub(0x300U, 0xffffffffU, 0xffffffffU, 0xffffffffU);
        } else {
          btn_trig[0] |= 0x880U;
        }
      }
    }
    CL_Mouse_ClearClicks();
    if ((btn_rep[0] & 0x8000U) != 0U && res == 0) {
      CL_Sound_PlaySe(0x300, -1, -1, -1);
      res = 1;
    }
    if ((btn_rep[0] & 0x2000U) != 0U && res != 0) {
      CL_Sound_PlaySe(0x300, -1, -1, -1);
      res = 0;
    }
    if ((btn_trig[0] & 0x880U) != 0U) {
      CL_Sound_PlaySe(0x400, -1, -1, -1);
      timer = 0x1e;
      st = 2U;
    } else if ((btn_trig[0] & 0x20U) != 0U) {
      res = 0;
      CL_Sound_PlaySe(0x500, -1, -1, -1);
      timer = 0x1e;
      st = 2U;
    }
  } else if (st == 2U) {
    --timer;
    if (timer < 1) st = 3U;
  } else if (st == 3U) {
    st = 0U;
    return 2 - ((res != 0) ? 1 : 0);
  }

  int32_t spr_idx = 0;
  int32_t draw_y = 0x108;
  switch (mode) {
    case 0:
    case 6:
      spr_idx = ((timer & 2) == 0) ? ((res == 0) ? 1 : 0) : 2;
      draw_y = 0x108;
      break;
    case 3:
    case 4:
    case 5:
      spr_idx = ((timer & 2) == 0) ? ((res == 0) ? 1 : 0) : 2;
      draw_y = 400;
      break;
    default: {
      CL_GsBlend_Apply(0x48ULL);
      const int32_t rect_idx = ((timer & 2) == 0) ? (0x6c - ((res != 0) ? 1 : 0)) : 0x6a;
      CL_PermTex_DrawQuad(0, 0xd00, 0x1900, rect_idx, 0x70606060U, 0U);
      CL_GsBlend_Apply(0x44ULL);
      return 0;
    }
  }
  CL_2DSprite_MoveAndDraw(mc_sys_sprite(spr_idx), 0, draw_y);
  return 0;
}

// 0x00428b40 FUN_00428b40 (CL_McState_Tick)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_McState_Tick(void) {
  uint16_t& flow = CL_GLOBAL_VAR(uint16_t, g_McFlowSub, 0x00677696);
  int32_t& wait = CL_GLOBAL_VAR(int32_t, g_McRetryWait, 0x006776c8);
  const int32_t mode = CL_GLOBAL_VAR(int32_t, g_McMode, 0x006775f8);
  int32_t* mc = reinterpret_cast<int32_t*>(CL_GLOBAL_VAR(uintptr_t, g_CurrentMcCheckPtr, 0x006776c4));

  switch (flow) {
    case 0:
      wait = 0;
      CL_NoOp_00405ba0();
      flow = 1U;
      /* fallthrough */
    case 1:
      CL_NoOp_00405ba0();
      if (CL_McConfirm_AutoReady() != 0U) {
        flow = 2U;
        return 0U;
      }
      break;
    case 2:
      CL_NoOp_00405ba0();
      CL_GLOBAL_VAR(uintptr_t, g_CurrentMcCheckPtr, 0x006776c4) =
          reinterpret_cast<uintptr_t>(CL_McCheck_ResetPtr());
      flow = static_cast<uint16_t>((mode != 0 ? 0xd : 0) + 8);
      return 0U;
    case 3: {
      ++CL_GLOBAL_VAR(int32_t, g_McErrCount, 0x006776a8);
      mc[7] = 0;
      if (mode == 0) {
        CL_Msg_SetId(0x3d4);
        const int32_t r = CL_McYesNo_Tick();
        if (r != 1) {
          if (r == 2) {
            flow = 0U;
            return 0U;
          }
          return 0U;
        }
      } else if (mode != 2 && mode != 3) {
        CL_Msg_SetId(0x3cd);
        const int32_t r = CL_McYesNo_Tick();
        if (r == 1) {
          flow = 0U;
          return 0U;
        }
        if (r != 2) {
          return 0U;
        }
      }
      flow = 0x16U;
      break;
    }
    case 4: {
      mc[7] = 0;
      if (mode < 2 || mode > 3) {
        CL_Msg_SetId(0x3c9);
        const int32_t r = CL_McYesNo_Tick();
        if (r == 1) {
          const int32_t chk = CL_Mc_CheckSysFile();
          flow = static_cast<uint16_t>((chk != 0 ? 2 : 0) + 5);
          return 0U;
        }
        if (r != 2) {
          return 0U;
        }
        flow = 0x16U;
        CL_McYesNo_Reset(0);
        flow = 0xeU;
        return 0U;
      }
      CL_Msg_SetId(0x3b3);
      const int32_t r = CL_McYesNo_Tick();
      if (r == 1) {
        flow = 0U;
        return 0U;
      }
      if (r == 2) {
        flow = 0x16U;
      }
      return 0U;
    }
    case 5: {
      CL_Msg_SetId(0x3ca);
      mc[5] = 0;
      if (mc[5] == 0) {
        flow = 6U;
        return 0U;
      }
      CL_McYesNo_Reset(1);
      flow = 7U;
      return 0U;
    }
    case 6: {
      CL_Msg_SetId(0x3cb);
      if (CL_McConfirm_AutoReady() != 0U) {
        CL_McYesNo_Reset(1);
        flow = 0xfU;
        return 0U;
      }
      break;
    }
    case 7: {
      CL_Msg_SetId(0x3cc);
      const int32_t r = CL_McYesNo_Tick();
      if (r == 1) {
        flow = 0U;
        return 0U;
      }
      if (r == 2) {
        flow = 0x16U;
      }
      return 0U;
    }
    case 8: {
      CL_NoOp_00405ba0();
      CL_Save_ClearBuffers();
      CL_McCheck_PrepWait();
      if (CL_Save_CheckSysFileExists() > 0) {
        wait = 0;
        CL_NoOp_00405ba0();
        flow = 9U;
        return 0U;
      }
      if (wait < 10) {
        ++wait;
        return 0U;
      }
      wait = 0;
      CL_McCheck_ResetPtr();
      if (mc[2] == 2) {
        if (mode == 2 || mode == 3 || mc[4] == 0 || mc[3] >= 0x115) {
          CL_McYesNo_Reset(0);
          flow = 0xdU;
          return 0U;
        }
        CL_McYesNo_Reset(1);
        flow = 0x13U;
        return 0U;
      }
      CL_McYesNo_Reset((mode == 0) ? 0 : 1);
      flow = 3U;
      return 0U;
    }
    case 9:
      CL_NoOp_00405ba0();
      if (CL_McConfirm_AutoReady() != 0U) {
        flow = 10U;
        return 0U;
      }
      break;
    case 10:
      CL_McYesNo_Reset(1);
      if (CL_Save_ReadKindError(0) || CL_Save_ReadKindError(1)) {
        flow = 0xcU;
        return 0U;
      }
      CL_Save_CommitWorkToLive();
      if (!CL_Save_VerifyChecksum()) { /* 0x428ea5: test %eax,%eax; jne 0x428eb4 */
        flow = 0xcU;
        return 0U;
      }
      memcpy(CL_GLOBAL_PTR(uint32_t, g_OptionData, 0x00afc6c0),
             CL_GLOBAL_PTR(uint32_t, g_OptionBak, 0x00ad7978), 0x480U * 4U);
      flow = 0xbU;
      return 0U;
    case 0xb:
      if (mode == 0) {
        CL_NoOp_00405ba0();
        if (CL_McConfirm_AutoReady() == 0U) {
          return 0U;
        }
      }
      flow = 0x15U;
      return 0U;
    case 0xc: {
      mc[7] = 0;
      CL_Msg_SetId(CL_Save_VerifyChecksum() ? 0x3b8 : 0x3bc);
      const int32_t r = CL_McYesNo_Tick();
      if (r == 1) {
        flow = 0U;
        return 0U;
      }
      if (r == 2) {
        flow = 0x16U;
      }
      return 0U;
    }
    case 0xd: {
      mc[7] = 0;
      if (mode < 2 || mode > 3) {
        CL_NoOp_00405ba0();
        CL_McCheck_PrepWait();
        if (CL_Save_CheckSysFileExists() > 0) {
          flow = 0x14U;
          return 0U;
        }
        CL_McCheck_ResetPtr();
        if (mc[2] == 2) {
          if (mc[4] == 0) {
            CL_McYesNo_Reset(0);
            flow = 4U;
            return 0U;
          }
          flow = 0xfU;
          return 0U;
        }
        CL_McYesNo_Reset((mode == 0) ? 0 : 1);
        flow = 3U;
        return 0U;
      }
      flow = 0x16U;
      break;
    }
    case 0xe: {
      CL_Msg_SetId(0x351);
      const int32_t r = CL_McYesNo_Tick();
      if (r == 1) {
        flow = 0x16U;
        break;
      }
      if (r == 2) {
        flow = 0U;
        return 0U;
      }
      return 0U;
    }
    case 0xf:
      CL_NoOp_00405ba0();
      if (CL_McConfirm_AutoReady() != 0U) {
        flow = 0x10U;
        return 0U;
      }
      break;
    case 0x10: {
      CL_NoOp_00405ba0();
      const int32_t r = CL_McSave_CreateInitial();
      if (r == -3) {
        CL_McYesNo_Reset(1);
        flow = 0x13U;
        return 0U;
      }
      flow = static_cast<uint16_t>((r != 0 ? 3 : 0) + 0x11);
      return 0U;
    }
    case 0x11:
      CL_NoOp_00405ba0();
      if (CL_McConfirm_AutoReady() != 0U) {
        flow = 0U;
        return 0U;
      }
      break;
    case 0x12: {
      CL_Msg_SetId(0x3d0);
      const int32_t r = CL_McYesNo_Tick();
      if (r == 1) {
        flow = 0U;
        return 0U;
      }
      if (r == 2) {
        flow = 0x16U;
      }
      return 0U;
    }
    case 0x13: {
      CL_Msg_SetId(0x3b4);
      const int32_t r = CL_McYesNo_Tick();
      if (r == 1) {
        flow = 0U;
        return 0U;
      }
      if (r == 2) {
        CL_McYesNo_Reset(0);
        flow = 0xeU;
      }
      return 0U;
    }
    case 0x14:
      CL_Msg_SetId(0x3d1);
      if (CL_McConfirm_AutoReady() != 0U) {
        flow = 0U;
        return 0U;
      }
      break;
    case 0x15:
      CL_GLOBAL_VAR(uint32_t, g_McSelectedSlot, 0x006775ec) = static_cast<uint32_t>(mc[3]);
      mc[7] = 1;
      return 1U;
    case 0x16:
      if (mode != 1 && (mode < 5 || mode > 6)) {
        return 2U;
      }
      CL_McYesNo_Reset(0);
      flow = 0x17U;
      /* fallthrough */
    case 0x17: {
      CL_Msg_SetId(0x355);
      const int32_t r = CL_McYesNo_Tick();
      if (r == 1) return 2U;
      if (r == 2) {
        flow = 0U;
        return 0U;
      }
      break;
    }
    default:
      break;
  }
  return 0U;
}

// 0x004289d0 FUN_004289d0 (CL_McCheck_Tick)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_McCheck_Tick(void) {
  uint16_t& st = CL_GLOBAL_VAR(uint16_t, g_McSaveCheckState, 0x00677656);
  switch (st) {
    case 0:
      CL_Msg_SetPos(0, 0xb0);
      CL_McSys_InitSprites(0);
      st = 1U;
      /* fallthrough */
    case 1: {
      const uint32_t r = CL_McState_Tick();
      if (r == 1U) { st = 2U; return 1U; }
      if (r == 2U) { st = 4U; return 1U; }
      return 1U;
    }
    case 2:
      CL_Save_ApplyLoadedToGame();
      st = 4U;
      return 0U;
    case 4:
      return 0U;
    default:
      return 1U;
  }
}

extern "C" int32_t CL_CDECL CL_Title_Movie_Tick(int32_t state);
extern "C" void CL_CDECL CL_Title_StopMovie(void);

// 0x004062b0 FUN_004062b0
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Sound_ResetStreams(void);

// 0x004194e0 FUN_004194e0 (CL_Title_ResetBgState)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Title_ResetBgState(void) {
  CL_Title_StopMovie(); // 0x004194e0 calls 0x00403e20 (jmp 0x00404130)
#if defined(CL_VITA)
  CL_GLOBAL_VAR(int32_t, g_TitleSubTimer, 0x00673df4) = 8;
#else
  CL_GLOBAL_VAR(int32_t, g_TitleSubTimer, 0x00673df4) = 10;
#endif
}

// 0x00419450 FUN_00419450
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Title_UnloadSubSprite(void) {
  uint8_t& loaded = CL_GLOBAL_VAR(uint8_t, g_TitleSubLoaded, 0x00673df1);
  if (loaded != 0U) {
    CL_2DTex_ReleaseByPath(CL_GLOBAL_PTR(char, g_TitleSubPath, 0x00673c80));
    loaded = 0U;
  }
}

// 0x00419470 FUN_00419470
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Title_LoadSubSprite(const char* path) {
  CL_Title_UnloadSubSprite();
  if (!path) return;
  if (strlen(path) < 0x100U) {
    if (CL_2DSprite_LoadFile(title_sub_sprite(), path) != 0U) {
      snprintf(CL_GLOBAL_PTR(char, g_TitleSubPath, 0x00673c80), 0x100U, "%s", path);
      CL_GLOBAL_VAR(uint8_t, g_TitleSubLoaded, 0x00673df1) = 1U;
    }
  }
}

// 0x00419430 FUN_00419430
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Title_DrawSubSprite(void) {
  if (CL_GLOBAL_VAR(uint8_t, g_TitleSubLoaded, 0x00673df1) != 0U) {
    CL_2DSprite_Draw(title_sub_sprite());
  }
}

// 0x00419b30 FUN_00419b30 (CL_Title_ClearSubStates)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Title_ClearSubStates(void) {
  uint8_t* t = cur_task_ptr();
  for (int off = 0x18; off <= 0x26; off += 2) {
    *reinterpret_cast<uint16_t*>(t + off) = 0U;
  }
  *reinterpret_cast<uint16_t*>(t + 0x0c) = 0U;
}

// 0x00419b90 FUN_00419b90
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_Title_MouseHitMenu(int32_t top_y) {
  int32_t mx = 0, my = 0;
  CL_Mouse_GetVirtualXY(&mx, &my);
  if (mx > 0xaf && mx < 0x151 && top_y <= my && my <= top_y + 0x3c) {
    return (my - top_y) / 0x0f;
  }
  if (mx > 0xf7 && mx < 0x109) {
    if (my > 0x11d && my < 0x127) return 100;
    if (my > 0x163 && my < 0x16d) return 200;
  }
  return -1;
}

// 0x00419c30 FUN_00419c30 (CL_Title_DrawMenu)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Title_DrawMenu(void) {
  CL_D3D_Setup2DUIStates();
  int32_t& scroll = CL_GLOBAL_VAR(int32_t, g_TitleScrollOffset, 0x00673c74);
  const int32_t cursor = CL_GLOBAL_VAR(int32_t, g_TitleCursorIdx, 0x00673c68);
  const int32_t count = CL_GLOBAL_VAR(int32_t, g_TitleMenuCount, 0x00673c70);
  if (scroll + 4 <= cursor) {
    scroll = cursor - 3;
  }
  if (cursor < scroll) {
    scroll = cursor;
  }
  const int32_t row = cursor - scroll;
  CL_Title_MoveLightBar(row * 15 + 0x128);
  CL_Title_SetArrows((scroll > 0) ? 1U : 0U, (scroll + 4 < count) ? 1U : 0U);
  CL_Title_DrawSprites();

  if (CL_Title_IsMenuVisible() != 0U) {
    int32_t y = 0x128;
    const uint8_t* disabled = CL_GLOBAL_PTR(uint8_t, g_TitleItemDisabled, 0x00673c78);
    for (int32_t i = 0; y < 0x164; ++i, y += 0x0f) {
      const int32_t item_idx = scroll + i;
      if (item_idx >= count) break;
      uint32_t col = (item_idx != cursor) ? 0x80696969U : 0x803d6380U;
      const char* label = kTitleMenuLabels[item_idx];
      if (item_idx == count - 1) {
        label = kTitleMenuLabels[6];
      } else if (disabled[item_idx] != 0U) {
        col = 0x802b2b2bU;
      }
      CL_Font_DrawStringAligned(col, 0, y, 0x10U, label);
    }
  }
}

// 0x004192e0 FUN_004192e0
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Title_ResumeToMenu(void) {
  CL_Bgm_Stop();
  CL_GLOBAL_VAR(uint8_t, g_FadeReqType, 0x00ad0400) = 0U;
  CL_Font_Load(1);
  uint8_t* t = cur_task_ptr();
  if (t) {
    *reinterpret_cast<uint16_t*>(t + 0x0a) = 2U;
    *reinterpret_cast<uint16_t*>(t + 0x0c) = 0U;
  }
}

// 0x004193d0 FUN_004193d0 (CL_Title_SetupInitialState)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Title_SetupInitialState(void) {
  CL_Bgm_Stop();
  CL_GLOBAL_VAR(uint8_t, g_TitleInitDoneFlag, 0x00673df0) = 1U;
  uint8_t* t = cur_task_ptr();
  if (t) {
    *reinterpret_cast<uint16_t*>(t + 0x0c) = 0U;
    *reinterpret_cast<uint16_t*>(t + 0x0a) = 0U;
  }
  CL_Font_Load(1);
}

// 0x0041a400 FUN_0041a400
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Title_UnloadNoticeSprite(void) {
  auto* spr = title_notice_sprite();
  if (spr->tex_handle != 0) {
    CL_2DTex_FreeHandle(spr->tex_handle);
    spr->tex_handle = 0;
  }
}

// Display mode preset table at 0x005a61d8 (20 entries, stride 0x130 in exe)
struct CL_DisplayModePreset {
  int32_t w;
  int32_t h;
  int32_t fmts[5];
  int32_t ds[2];
  int8_t  windowed;
};

static const CL_DisplayModePreset kDisplayModePresets_005a61d8[20] = {
  {  640,  480, { 26, 23, 24, 25, 30 }, { 75, 80 }, 0 },
  {  640,  480, { 26, 23, 24, 25, 30 }, { 75, 80 }, 1 },
  {  640,  480, { 21, 22, 20,  0,  0 }, { 75, 80 }, 0 },
  {  640,  480, { 21, 22, 20,  0,  0 }, { 75, 80 }, 1 },
  {  800,  600, { 26, 23, 24, 25, 30 }, { 75, 80 }, 0 },
  {  800,  600, { 26, 23, 24, 25, 30 }, { 75, 80 }, 1 },
  {  800,  600, { 21, 22, 20,  0,  0 }, { 75, 80 }, 0 },
  {  800,  600, { 21, 22, 20,  0,  0 }, { 75, 80 }, 1 },
  { 1024,  768, { 26, 23, 24, 25, 30 }, { 75, 80 }, 0 },
  { 1024,  768, { 26, 23, 24, 25, 30 }, { 75, 80 }, 1 },
  { 1024,  768, { 21, 22, 20,  0,  0 }, { 75, 80 }, 0 },
  { 1024,  768, { 21, 22, 20,  0,  0 }, { 75, 80 }, 1 },
  { 1280, 1024, { 26, 23, 24, 25, 30 }, { 75, 80 }, 0 },
  { 1280, 1024, { 26, 23, 24, 25, 30 }, { 75, 80 }, 1 },
  { 1280, 1024, { 21, 22, 20,  0,  0 }, { 75, 80 }, 0 },
  { 1280, 1024, { 21, 22, 20,  0,  0 }, { 75, 80 }, 1 },
  { 1600, 1200, { 26, 23, 24, 25, 30 }, { 75, 80 }, 0 },
  { 1600, 1200, { 26, 23, 24, 25, 30 }, { 75, 80 }, 1 },
  { 1600, 1200, { 21, 22, 20,  0,  0 }, { 75, 80 }, 0 },
  { 1600, 1200, { 21, 22, 20,  0,  0 }, { 75, 80 }, 1 },
};

// 0x00404ca0 FUN_00404ca0 (CL_Display_ApplyModeIdx00404ca0)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Display_ApplyModeIdx00404ca0(uint32_t mode_idx) {
  extern void     CL_CDECL CL_Win_SetCursorVisible(int32_t visible);
  extern uint32_t CL_CDECL CL_MainFw_SwitchDisplayMode00401260(
      int32_t w, int32_t h, int32_t fmt, int32_t ds_fmt, int8_t windowed, int32_t* out_mode);
  extern void     CL_CDECL CL_Input_LoadCursor00418e50(void);
  if (static_cast<int32_t>(mode_idx) >= 0 && mode_idx < 0x14U) {
    uint8_t* entries = CL_GLOBAL_PTR(uint8_t, g_UiMenuEntryState_00632500, 0x00632500);
    if (entries[mode_idx * 0xcU] == 1U) {
      CL_Win_SetCursorVisible(0);
      int32_t fmt = 0;
      int32_t ds_fmt = 0;
      memcpy(&fmt, entries + mode_idx * 0xcU + 4U, 4U);
      memcpy(&ds_fmt, entries + mode_idx * 0xcU + 8U, 4U);
      const CL_DisplayModePreset& pr = kDisplayModePresets_005a61d8[mode_idx];
      int32_t out_mode[5] = {};
      CL_MainFw_SwitchDisplayMode00401260(pr.w, pr.h, fmt, ds_fmt, pr.windowed, out_mode);
      CL_Input_LoadCursor00418e50();
      CL_Win_SetCursorVisible(1);
      return 1U;
    }
  }
  return 0U;
}

// 0x00404c90 FUN_00404c90 (CL_Display_ApplyConfigMode00404c90)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Display_ApplyConfigMode00404c90(void) {
  const uint8_t* cfg = reinterpret_cast<const uint8_t*>(
      CL_GLOBAL_PTR(uint32_t, g_GameConfig, 0x00ad0410));
  CL_Display_ApplyModeIdx00404ca0(static_cast<uint32_t>(cfg[0x22]));
}

// 0x00404d10 FUN_00404d10 (CL_Display_SwitchFirstWindowed00404d10)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Display_SwitchFirstWindowed00404d10(void) {
  const uint8_t* entries = CL_GLOBAL_PTR(uint8_t, g_UiMenuEntryState_00632500, 0x00632500);
  for (uint32_t i = 0U; i < 20U; ++i) {
    if (entries[i * 0xcU] == 1U && kDisplayModePresets_005a61d8[i].windowed == 1) {
      return CL_Display_ApplyModeIdx00404ca0(i);
    }
  }
  return 0U;
}

// 0x00405640 FUN_00405640 (CL_Display_ProbeAllModes00405640)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Display_ProbeAllModes00405640(void) {
  extern int32_t  CL_CDECL CL_MainFw_GetBackBufferBitDepth(void);
  extern int32_t  CL_CDECL CL_GetD3DFormatBitDepth(int32_t d3d_format);
  extern uint32_t CL_CDECL CL_MainFw_FindDisplayMode00401230(
      int32_t w, int32_t h, int32_t fmt, int32_t ds_fmt, int32_t* out_mode);
  uint8_t* entries = CL_GLOBAL_PTR(uint8_t, g_UiMenuEntryState_00632500, 0x00632500);
  const int32_t desk_w = CL_GLOBAL_VAR(int32_t, g_DesktopW_00630bbc, 0x00630bbc);
  const int32_t desk_h = CL_GLOBAL_VAR(int32_t, g_DesktopH_00630bb8, 0x00630bb8);
  for (uint32_t idx = 0U; idx < 20U; ++idx) {
    uint8_t* ent = entries + idx * 0xcU;
    ent[0] = 0U;
    const CL_DisplayModePreset& pr = kDisplayModePresets_005a61d8[idx];
    bool ok = true;
    if (pr.windowed == 1) {
      if (pr.w <= desk_w && pr.h <= desk_h) {
        const int32_t bb_depth = CL_MainFw_GetBackBufferBitDepth();
        const int32_t fmt_depth = CL_GetD3DFormatBitDepth(pr.fmts[0]);
        ok = (fmt_depth <= bb_depth);
      } else {
        ok = false;
      }
    }
    if (ok) {
      for (int32_t d = 0; d < 2; ++d) {
        if (pr.ds[d] == 0) break;
        for (int32_t f = 0; f < 5; ++f) {
          if (pr.fmts[f] == 0) break;
          int32_t mode_out[5] = {};
          const uint32_t found = CL_MainFw_FindDisplayMode00401230(
              pr.w, pr.h, pr.fmts[f], pr.ds[d], mode_out);
          if (found != 0xffffffffU) {
            ent[0] = 1U;
            memcpy(ent + 4U, &mode_out[2], 4U);
            memcpy(ent + 8U, &mode_out[4], 4U);
            break;
          }
        }
        if (ent[0] == 1U) break;
      }
    }
  }
}

// 0x00405b10 FUN_00405b10 (CL_Display_ApplyRenderOpts00405b10)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Display_ApplyRenderOpts00405b10(void) {
  extern void    CL_CDECL CL_D3D_ClampCapsToOptions004050d0(void);
  extern int32_t CL_CDECL CL_MainFw_Resize3DEnv00401190(void);
  const uint8_t* cfg = reinterpret_cast<const uint8_t*>(
      CL_GLOBAL_PTR(uint32_t, g_GameConfig, 0x00ad0410));
  uint32_t opt34 = 0U;
  uint32_t opt38 = 0U;
  memcpy(&opt34, cfg + 0x24U, 4U);
  memcpy(&opt38, cfg + 0x28U, 4U);
  CL_GLOBAL_VAR(int32_t, g_D3DShadowMapCap_005d6364, 0x005d6364) = static_cast<int32_t>(cfg[0x23]);
  CL_GLOBAL_VAR(int32_t, g_D3DSoftShadowCap_005d6360, 0x005d6360) = static_cast<int32_t>((opt34 >> 8U) & 0xffU);
  CL_GLOBAL_VAR(uint32_t, g_CameraNearClampMode, 0x005d635c) = opt34 & 0xffU;
  CL_GLOBAL_VAR(uint32_t, g_StageEnvAlphaMode, 0x005d636c) = (opt34 >> 16U) & 0xffU;
  CL_GLOBAL_VAR(uint32_t, g_BumpOrDualTexMode, 0x005d6368) = opt38 & 0xffU;
  CL_D3D_ClampCapsToOptions004050d0();
  CL_MainFw_Resize3DEnv00401190();
  CL_D3D_ClampCapsToOptions004050d0();
}

// 0x00405e40 FUN_00405e40 (CL_Sound_SetMaxChannels00405e40)
// @verified: emu_ab
// @vita: yes
static int32_t g_ActiveSeMaxChannels = 32;

extern "C" int32_t CL_CDECL CL_Sound_GetMaxChannelsForTest(void) {
  return g_ActiveSeMaxChannels;
}

extern "C" uint32_t CL_CDECL CL_Sound_SetMaxChannels00405e40(int32_t max_ch) {
  extern void* CL_CDECL CL_IKSound_GetInstance(void);
  if (CL_GLOBAL_VAR(uint8_t, g_SoundEnabled, 0x00670971) == 0U) {
    return 1U;
  }
  int32_t cap = CL_GLOBAL_VAR(int32_t, g_SoundMaxChCap_0066ff90, 0x0066ff90);
  if (cap <= 0) {
    cap = 0x20;
    CL_GLOBAL_VAR(int32_t, g_SoundMaxChCap_0066ff90, 0x0066ff90) = cap;
  }
  if (max_ch >= 0 && max_ch <= cap) {
    const int32_t eff = (max_ch < 1) ? 1 : max_ch;
#if defined(CL_WIN32_HOOK)
    void* iks = CL_IKSound_GetInstance();
    if (iks != nullptr) { /* 0x405e63: test %eax,%eax; je 0x405e76 */
      void* iks2 = CL_IKSound_GetInstance();
      g_ActiveSeMaxChannels = eff;
      using PFN_SetMaxCh = uint32_t(CL_THISCALL*)(void*, int32_t);
      void** vt = *reinterpret_cast<void***>(iks2);
      return reinterpret_cast<PFN_SetMaxCh>(vt[0x6c / 4])(iks2, max_ch);
    }
#elif defined(CL_VITA)
    (void)CL_IKSound_GetInstance();
    g_ActiveSeMaxChannels = eff;
    cl_vita::audio_set_max_voices(eff);
    return 1U;
#else
    (void)CL_IKSound_GetInstance();
    g_ActiveSeMaxChannels = eff;
    return 1U;
#endif
  }
  return 0U;
}

// 0x00405a90 FUN_00405a90 (CL_Config_ApplyDisplayAndAudio00405a90)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Config_ApplyDisplayAndAudio00405a90(int8_t apply_render_opts) {
  static const int32_t kSoundChTable_005a7ae0[5] = { 1, 4, 8, 16, 32 };
  CL_Display_ProbeAllModes00405640();
  uint8_t* cfg = reinterpret_cast<uint8_t*>(
      CL_GLOBAL_PTR(uint32_t, g_GameConfig, 0x00ad0410));
  const uint8_t* entries = CL_GLOBAL_PTR(uint8_t, g_UiMenuEntryState_00632500, 0x00632500);
  if (cfg[0x22] > 0x13U || entries[static_cast<uint32_t>(cfg[0x22]) * 0xcU] != 1U) {
    for (uint8_t i = 0U; i < 20U; ++i) {
      if (entries[static_cast<uint32_t>(i) * 0xcU] == 1U) {
        cfg[0x22] = i;
        break;
      }
    }
  }
  CL_Display_ApplyConfigMode00404c90();
  CL_Display_ProbeAllModes00405640();
  if (apply_render_opts == 1) {
    CL_Display_ApplyRenderOpts00405b10();
  }
  const uint8_t ch_idx = cfg[0x27];
  if (ch_idx < 5U) {
    CL_Sound_SetMaxChannels00405e40(kSoundChTable_005a7ae0[ch_idx]);
  }
}

// 0x0041f400 FUN_0041f400 (CL_Title_ApplyBootConfig)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Title_ApplyBootConfig(void) {
  extern int32_t  CL_CDECL CL_Sound_EnqueueCmd42(int32_t flag);
  extern void     CL_CDECL CL_Sound_ApplyOptVolumes00480b30(int32_t se_opt, int32_t bgm_opt);
  extern uint32_t CL_CDECL CL_Pad_SetVibration(int32_t, int32_t, int32_t, int32_t, int32_t);
  uint32_t* cfg32 = CL_GLOBAL_PTR(uint32_t, g_GameConfig, 0x00ad0410);
  uint8_t* cfg = reinterpret_cast<uint8_t*>(cfg32);
  cfg32[0] = 0x00100080U; // 0x005b5a78
  cfg32[3] = 0x00020008U; // 0x005b5a84
  cfg32[1] = 0x00200040U; // 0x005b5a7c
  cfg32[2] = 0x00010004U; // 0x005b5a80
  CL_Sound_EnqueueCmd42(cfg[0x1d] == 0U ? 1 : 0);
  CL_Sound_ApplyOptVolumes00480b30(static_cast<int8_t>(cfg[0x1e]), static_cast<int8_t>(cfg[0x1f]));
  CL_Pad_SetVibration(0, 0, 0, 0, 0);
  CL_GLOBAL_VAR(int16_t, g_InputKeyBindA_00ad9998, 0x00ad9998) = static_cast<int16_t>(static_cast<int8_t>(cfg[0x20]));
  CL_GLOBAL_VAR(int16_t, g_InputKeyBindB_00ad999a, 0x00ad999a) = static_cast<int16_t>(static_cast<int8_t>(cfg[0x21]));
  CL_NoOp_00405ba0();
  if (CL_GLOBAL_VAR(uint8_t, g_SaveClearNorm, 0x00ad03ea) == 0U) {
    if (cfg[0x17] == 1U) {
      cfg[0x17] = 0U;
    }
    if (cfg[0x18] == 1U) {
      cfg[0x18] = 0U;
    }
  }
  CL_Config_ApplyDisplayAndAudio00405a90(
      static_cast<int8_t>(CL_GLOBAL_VAR(uint8_t, g_OptSaveDirty_005b9e70, 0x005b9e70)));
  CL_GLOBAL_VAR(uint8_t, g_OptSaveDirty_005b9e70, 0x005b9e70) = 1U;
}

// 0x0041f4c0 FUN_0041f4c0
// Disassembly: 0x0041f4c0..0x0041f544
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Option_Enter(void) {
  uint8_t* opt = reinterpret_cast<uint8_t*>(
      CL_GLOBAL_PTR(uint32_t, g_OptPageState_00674328, 0x00674328));
  memset(opt + 0x0e, 0, 10U); // 0x0041f4c3..0x0041f4d2: zero 0x00674336..0x0067433f
  memset(opt + 0x1a, 0, 2U);  // 0x0041f4d8: zero 0x00674342
  CL_MsgBox_Open(0x0f);
  memcpy(CL_GLOBAL_PTR(uint32_t, g_CfgSnap_00673f80, 0x00673f80),
         CL_GLOBAL_PTR(uint32_t, g_GameConfig, 0x00ad0410), 0x0cU * 4U); // 0x0041f4f5..0x0041f504
  return 0U;
}

extern "C" void     CL_CDECL CL_Save_UnpackSlot(void);

extern "C" void CL_CDECL CL_Sound_PlaySe(int32_t se_id, int32_t p1, int32_t p2, int32_t p3);
extern "C" int32_t CL_CDECL CL_Bgm_FadeOut(int32_t fade_frames);
extern "C" int32_t CL_CDECL CL_Bgm_PlayWithFade(int32_t track_id, int32_t fade_frames);
extern "C" int32_t CL_CDECL CL_Bgm_ResumeAll(void);

// 0x00424c00 FUN_00424c00 (CL_NewGame_Enter)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_NewGame_Enter(void) {
  uint8_t* gm = reinterpret_cast<uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_GameModeWork, 0x00ad99a0));
  memset(gm, 0, 8U * sizeof(uint32_t));
  gm[0x18] = 0U;
  gm[0x19] = 1U;
  gm[0x1a] = 1U;
  const uint8_t* cfg = reinterpret_cast<const uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_GameConfig, 0x00ad0410));
  gm[0x1b] = cfg[0x15];
}

// 0x00424ce0 FUN_00424ce0 (CL_NewGame_InitSaveParams)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_NewGame_InitSaveParams(uint8_t char_id) {
  uint8_t* unlock = reinterpret_cast<uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_StageUnlockSlot, 0x00afd8c0));
  uint8_t* mc = reinterpret_cast<uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_MissionConfigWork, 0x00ad9b30));
  memset(unlock, 0, 0x20U * sizeof(uint32_t));
  memset(mc, 0, 0x70U * sizeof(uint32_t));

  mc[0x0d] = 0U;
  mc[0x02] = 0U;
  mc[0x04] = 1U;
  mc[0x05] = 0x80U;
  mc[0x06] = 7U;
  mc[0x07] = 0xffU;
  mc[0x10] = 1U;
  memset(mc + 0x38, 0, 8U * sizeof(uint32_t));

  const uint32_t max_u32 = 0x20000000U;
  memcpy(mc + 0x2c, &max_u32, 4U);
  memcpy(mc + 0x30, &max_u32, 4U);
  const uint16_t u16_4096 = 0x1000U;
  memcpy(mc + 0x5c, &u16_4096, 2U);
  memcpy(mc + 0x5e, &u16_4096, 2U);
  memcpy(mc + 0x60, &u16_4096, 2U);
  memcpy(mc + 0x62, &u16_4096, 2U);
  memcpy(mc + 0x74, &u16_4096, 2U);
  memcpy(mc + 0x76, &u16_4096, 2U);
  memcpy(mc + 0x78, &u16_4096, 2U);
  memcpy(mc + 0x7a, &u16_4096, 2U);
  mc[0x13] = 3U;
  mc[0x12] = 3U;
  mc[0x0e] = char_id;
  mc[0x0f] = char_id;

  const uint16_t u16_200 = 200U;
  memcpy(mc + 0x58, &u16_200, 2U);
  memcpy(mc + 0x5a, &u16_200, 2U);
  const uint32_t zero32 = 0U;
  memcpy(mc + 0x34, &zero32, 4U);
  memcpy(mc + 0x28, &zero32, 4U);
  mc[0x09] = 1U;
  mc[0xf4] = 1U;
  const uint16_t u16_300 = 300U;
  memcpy(mc + 0x18, &u16_300, 2U);
  memcpy(mc + 0x16, &u16_300, 2U);
  memcpy(mc + 0x70, &u16_300, 2U);
  memcpy(mc + 0x72, &u16_300, 2U);
  unlock[0x33] = 8U;
  memcpy(mc + 0x1a, mc + 0x5a + static_cast<size_t>(char_id) * 0x18U, 2U);
}

// 0x00424c30 FUN_00424c30 (CL_NewGame_Launch)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_NewGame_Launch(void) {
  CL_GLOBAL_VAR(int32_t, g_TitleLastSelected, 0x005b57cc) = -1;
  const uint8_t* gm = reinterpret_cast<const uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_GameModeWork, 0x00ad99a0));
  uint8_t* mc = reinterpret_cast<uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_MissionConfigWork, 0x00ad9b30));
  uint8_t* unlock = reinterpret_cast<uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_StageUnlockSlot, 0x00afd8c0));
  uint8_t* cfg = reinterpret_cast<uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_GameConfig, 0x00ad0410));

  CL_NewGame_InitSaveParams(gm[0x18]);
  mc[0x09] = gm[0x19];
  unlock[0x33] = static_cast<uint8_t>((mc[0x09] + 1U) * 4U);
  mc[0x01] = (gm[0x1a] == 0U) ? 1U : 0U;
  mc[0x10] = 0U;
  cfg[0x15] = gm[0x1b];
  if (mc[0x0f] == 1U) {
    memset(unlock + 0x34, 1, 0x41U);
  }
  CL_GameMode_EnterScreen();
  CL_Bgm_FadeOutWrap(0xf0);
}

// 0x004194d0 / 0x004194f0 FUN_004194f0 (CL_Title_MenuState)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Title_MenuState(void) {
  extern uint32_t CL_CDECL CL_StageGrid_ReleaseAll(void);
  extern void     CL_CDECL CL_Cpc_ResetTables(void);
  extern void     CL_CDECL CL_Bgm_ResumeAllThunk(void);
  extern void     CL_CDECL CL_Bgm_FadeOutThunk(int32_t fade_frames);
  extern void     CL_CDECL CL_Bgm_StopThunk(void);

  uint8_t* t = cur_task_ptr();
  const uint16_t sub = *reinterpret_cast<uint16_t*>(t + 0x0c);
  uint32_t* btn_rep = CL_GLOBAL_PTR(uint32_t, g_PadBtnRepeatArr, 0x00ad9cf0);
  uint32_t* btn_trig = CL_GLOBAL_PTR(uint32_t, g_PadBtnTrigArr, 0x00ad9cf8);

  switch (sub) {
    case 0: {
      CL_Mouse_ClearClicks();
      CL_GLOBAL_VAR(uint8_t, g_TitleEnterPressed, 0x00673df8) = 0U;
      CL_GLOBAL_VAR(int32_t, g_TitleCursorIdx, 0x00673c68) = 0;
      CL_GLOBAL_VAR(int32_t, g_TitleMenuCount, 0x00673c70) = 0;
      CL_GLOBAL_VAR(int32_t, g_TitleScrollOffset, 0x00673c74) = 0;
      memset(CL_GLOBAL_PTR(uint8_t, g_TitleItemDisabled, 0x00673c78), 0, 8U);
      CL_GLOBAL_VAR(int32_t, g_TitleSubTimer, 0x00673df4) = 0;
      CL_GLOBAL_VAR(uintptr_t, g_TitleCursorPtr, 0x00673d80) =
          reinterpret_cast<uintptr_t>(&CL_GLOBAL_VAR(int32_t, g_TitleCursorIdx, 0x00673c68));
      CL_StageGrid_ReleaseAll();
      CL_VfsPool_InitAll();
      CL_Cpc_ResetTables();
      CL_Font_Load(1);
      CL_NoOp_00405ba0();
      CL_TitlePic_LoadAll();
      memset(CL_GLOBAL_PTR(uint32_t, g_MenuSlotData, 0x00ad2a38), 0, 0x39b8U);
      int32_t sel = CL_GLOBAL_VAR(int32_t, g_TitleLastSelected, 0x005b57cc);
      if (sel < 0) {
        sel = static_cast<int32_t>(CL_Save_HasAnySlotData());
      }
      CL_GLOBAL_VAR(int32_t, g_TitleCursorIdx, 0x00673c68) = sel;
      uint8_t* dis = CL_GLOBAL_PTR(uint8_t, g_TitleItemDisabled, 0x00673c78);
      dis[0] = 0U; dis[1] = 0U; dis[2] = 0U; dis[3] = 0U;
      dis[4] = 1U; dis[5] = 1U; dis[6] = 0U; dis[7] = 0U;
      int32_t cnt = 4;
      if (CL_GLOBAL_VAR(uint8_t, g_SaveFilePresent, 0x00ad03e8) >= 1U) {
        cnt = 5;
        dis[4] = 0U;
      }
      CL_GLOBAL_VAR(int32_t, g_TitleMenuCount, 0x00673c70) = cnt + 1;
      CL_Fade_StartIn(1);
      uint8_t* t2 = cur_task_ptr();
      *reinterpret_cast<uint16_t*>(t2 + 0x0c) = 2U;
      *reinterpret_cast<int16_t*>(cur_task_ptr() + 0x18) = 0x708;
      CL_Bgm_PlayWithFade(0x13, 0x2d0);
      break;
    }
    case 1: {
      CL_Mouse_ClearClicks();
      int32_t& st = CL_GLOBAL_VAR(int32_t, g_TitleSubTimer, 0x00673df4);
      if (st >= 10) st = 0;
      if (CL_GLOBAL_VAR(uint8_t, g_TitleEnterPressed, 0x00673df8) == 1U) {
        CL_Title_HideMenu();
        CL_GLOBAL_VAR(uint8_t, g_TitleEnterPressed, 0x00673df8) = 0U;
      }
      CL_Title_DrawMenu();
      *reinterpret_cast<uint16_t*>(cur_task_ptr() + 0x0c) = 3U;
      *reinterpret_cast<int16_t*>(cur_task_ptr() + 0x18) = 0x708;
      break;
    }
    case 2: {
      CL_Title_DrawMenu();
      if (CL_GLOBAL_VAR(uint8_t, g_MoviePlayedFlag, 0x006324f1) == 0U) {
        return;
      }
      CL_Bgm_ResumeAllThunk();
      if (CL_ScreenFade_InStep4() != 0U || (btn_trig[0] & 0x880U) != 0U) {
        *reinterpret_cast<uint16_t*>(cur_task_ptr() + 0x0c) = 3U;
      }
      break;
    }
    case 3: {
      CL_Title_DrawMenu();
      if (CL_Mouse_GetRightClick() != 0U) {
        CL_Mouse_ClearClicks();
        btn_trig[0] |= 0x20U;
      }
      if (((btn_rep[0] | btn_trig[0]) & 0xf9ffU) != 0U || CL_Mouse_HasMoved() == 1U) {
        *reinterpret_cast<int16_t*>(cur_task_ptr() + 0x18) = 0x708;
      } else {
        int16_t& tmr = *reinterpret_cast<int16_t*>(cur_task_ptr() + 0x18);
        --tmr;
        if (tmr <= 0) {
          CL_Fade_StartOut(1);
          *reinterpret_cast<uint16_t*>(cur_task_ptr() + 0x0c) = 6U;
          CL_Bgm_FadeOutThunk(0xf0);
          return;
        }
      }
      if (CL_Title_IsMenuVisible() == 0U) {
        if (CL_Mouse_GetLeftClick() != 0U) {
          CL_Mouse_ClearClicks();
          btn_trig[0] |= 0x880U;
        }
        if ((btn_trig[0] & 0x880U) != 0U) {
          CL_Sound_PlaySe(0x100, -1, -1, -1);
          CL_Title_ShowMenu();
        }
        if ((btn_trig[0] & 0x20U) != 0U) {
          CL_Sound_PlaySe(0x500, -1, -1, -1);
          CL_GLOBAL_VAR(uint8_t, g_TitleEnterPressed, 0x00673df8) = 1U;
          CL_Title_ShowMenu();
          CL_Title_ClearSubStates();
          *reinterpret_cast<uint16_t*>(cur_task_ptr() + 0x0a) = 0x0cU;
        }
        return;
      }
      if (CL_Mouse_HasMoved() == 1U) {
        const int32_t hit = CL_Title_MouseHitMenu(0x128);
        if (hit >= 0 && hit < 4) {
          const int32_t old_cur = CL_GLOBAL_VAR(int32_t, g_TitleCursorIdx, 0x00673c68);
          int32_t next_cur = CL_GLOBAL_VAR(int32_t, g_TitleScrollOffset, 0x00673c74) + hit;
          const int32_t cnt = CL_GLOBAL_VAR(int32_t, g_TitleMenuCount, 0x00673c70);
          if (next_cur >= cnt) next_cur = cnt - 1;
          CL_GLOBAL_VAR(int32_t, g_TitleCursorIdx, 0x00673c68) = next_cur;
          if (old_cur != next_cur) {
            CL_Sfx_PlayStub(0U, 0xffffffffU, 0xffffffffU, 0xffffffffU);
          }
        }
      }
      if (CL_Mouse_GetLeftClick() != 0U) {
        const int32_t hit = CL_Title_MouseHitMenu(0x128);
        if (hit >= 0 && hit < 4) {
          btn_trig[0] |= 0x880U;
        } else if (hit == 100) {
          int32_t& s = CL_GLOBAL_VAR(int32_t, g_TitleScrollOffset, 0x00673c74);
          --s;
          if (s < 0) {
            s = 0;
          } else {
            CL_Sound_PlaySe(0, -1, -1, -1);
          }
          CL_GLOBAL_VAR(int32_t, g_TitleCursorIdx, 0x00673c68) = s;
        } else if (hit == 200) {
          int32_t& s = CL_GLOBAL_VAR(int32_t, g_TitleScrollOffset, 0x00673c74);
          const int32_t max_s = CL_GLOBAL_VAR(int32_t, g_TitleMenuCount, 0x00673c70) - 4;
          ++s;
          if (s > max_s) {
            s = max_s;
          } else {
            CL_Sound_PlaySe(0, -1, -1, -1);
          }
          CL_GLOBAL_VAR(int32_t, g_TitleCursorIdx, 0x00673c68) = s + 3;
        }
        CL_Mouse_ClearClicks();
      }
      if ((btn_trig[0] & 0x20U) != 0U) {
        CL_Sound_PlaySe(0x500, -1, -1, -1);
        CL_Title_HideMenu();
        return;
      }
      if ((btn_rep[0] & 0x1000U) != 0U) {
        int32_t& cur = CL_GLOBAL_VAR(int32_t, g_TitleCursorIdx, 0x00673c68);
        --cur;
        if (cur < 0) {
          cur = 0;
        } else {
          CL_Sound_PlaySe(0, -1, -1, -1);
        }
      }
      if ((btn_rep[0] & 0x4000U) != 0U) {
        int32_t& cur = CL_GLOBAL_VAR(int32_t, g_TitleCursorIdx, 0x00673c68);
        const int32_t cnt = CL_GLOBAL_VAR(int32_t, g_TitleMenuCount, 0x00673c70);
        ++cur;
        if (cur >= cnt) {
          cur = cnt - 1;
        } else {
          CL_Sound_PlaySe(0, -1, -1, -1);
        }
      }
      if ((btn_trig[0] & 0x880U) != 0U) {
        const int32_t orig_cur = CL_GLOBAL_VAR(int32_t, g_TitleCursorIdx, 0x00673c68);
        if (orig_cur == CL_GLOBAL_VAR(int32_t, g_TitleMenuCount, 0x00673c70) - 1) {
          CL_GLOBAL_VAR(int32_t, g_TitleCursorIdx, 0x00673c68) = 6;
        }
        const int32_t* cur_ptr = reinterpret_cast<const int32_t*>(
            CL_GLOBAL_VAR(uintptr_t, g_TitleCursorPtr, 0x00673d80));
        const uint8_t* dis = CL_GLOBAL_PTR(uint8_t, g_TitleItemDisabled, 0x00673c78);
        if (dis[*cur_ptr] != 0U) {
          return;
        }
        CL_GLOBAL_VAR(int32_t, g_TitleLastSelected, 0x005b57cc) = orig_cur;
        switch (static_cast<uint32_t>(*cur_ptr)) {
          case 0U:
            CL_Title_ClearSubStates();
            *reinterpret_cast<uint16_t*>(cur_task_ptr() + 0x0a) = 9U;
            break;
          case 1U:
          case 2U:
          case 3U:
          case 4U:
            CL_Fade_StartOut(1);
            *reinterpret_cast<uint16_t*>(cur_task_ptr() + 0x0c) = 4U;
            CL_Bgm_FadeOutThunk(0x1e0);
            break;
          case 6U:
            CL_GLOBAL_VAR(int32_t, g_TitleCursorIdx, 0x00673c68) = orig_cur;
            CL_Title_ClearSubStates();
            *reinterpret_cast<uint16_t*>(cur_task_ptr() + 0x0a) = 0x0cU;
            break;
          default:
            break;
        }
        CL_Sound_PlaySe(0x100, -1, -1, -1);
      }
      break;
    }
    case 4:
      CL_Title_DrawMenu();
      if (CL_ScreenFade_RunOutFrame() == 0U) {
        return;
      }
      CL_Title_ResetBgState();
      CL_Bgm_StopThunk();
      *reinterpret_cast<uint16_t*>(cur_task_ptr() + 0x0a) = 5U;
      /* fallthrough */
    case 5: {
      const uint32_t* cur_ptr = reinterpret_cast<const uint32_t*>(
          CL_GLOBAL_VAR(uintptr_t, g_TitleCursorPtr, 0x00673d80));
      switch (*cur_ptr) {
        case 0U:
          CL_NewGame_Launch();
          break;
        case 1U:
          CL_Title_ClearSubStates();
          *reinterpret_cast<uint16_t*>(cur_task_ptr() + 0x0a) = 0x0aU;
          break;
        case 2U:
          CL_Title_ClearSubStates();
          *reinterpret_cast<uint16_t*>(cur_task_ptr() + 0x0a) = 0x0bU;
          break;
        case 3U:
          CL_Title_ClearSubStates();
          *reinterpret_cast<uint16_t*>(cur_task_ptr() + 0x0a) = 5U;
          break;
        case 4U:
          CL_Title_ClearSubStates();
          *reinterpret_cast<uint16_t*>(cur_task_ptr() + 0x0a) = 8U;
          break;
        case 7U:
          CL_Title_ClearSubStates();
          ++(*reinterpret_cast<uint16_t*>(cur_task_ptr() + 0x0a));
          break;
        default:
          break;
      }
      break;
    }
    case 6:
      CL_Title_DrawMenu();
      if (CL_ScreenFade_RunOutFrame() != 0U) {
        CL_Title_ResetBgState();
        CL_Title_ClearSubStates();
        ++(*reinterpret_cast<uint16_t*>(cur_task_ptr() + 0x0a));
      }
      break;
    default:
      break;
  }
}

// 0x0041a420 FUN_0041a420 (CL_Title_NoticeInit)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Title_NoticeInit(void) {
  uint8_t* t = cur_task_ptr();
  uint16_t& state_a = *reinterpret_cast<uint16_t*>(t + 0x0a);
  uint16_t& sub = *reinterpret_cast<uint16_t*>(t + 0x0c);
  if (sub == 0U) {
    uint32_t& chk = CL_GLOBAL_VAR(uint32_t, g_TitleCheckNoticeFlag, 0x005b5890);
    if (chk == 0U) {
      ++state_a;
      return;
    }
    chk = 0U;
    CL_2DSprite_Reload(title_notice_sprite(), "TIM\\MC\\MWindow.tm2");
    CL_McCheck_ResetState();
    CL_Msg_InitCache();
    sub = 1U;
    CL_Msg_DrawWindow();
    if (CL_McCheck_Tick() == 0U) {
      sub = 2U;
      CL_Fade_StartOut(1);
    }
  } else if (sub == 1U) {
    CL_Msg_DrawWindow();
    if (CL_McCheck_Tick() == 0U) {
      sub = 2U;
      CL_Fade_StartOut(1);
    }
  } else if (sub == 2U) {
    if (CL_ScreenFade_RunOutFrame() != 0U) {
      CL_Title_ApplyBootConfig();
      CL_Title_ClearSubStates();
      ++state_a;
      CL_Title_UnloadNoticeSprite();
    }
  }
}

// 0x00419d20 FUN_00419d20
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Title_NoticeFadeIn(void) {
  if (CL_Title_NoticeFadeStep(0x14) == 0U) {
    CL_Title_ClearSubStates();
    uint8_t* t = cur_task_ptr();
    if (t) ++(*reinterpret_cast<uint16_t*>(t + 0x0a));
  }
}

// 0x00419d40 FUN_00419d40
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Title_NoticeFadeHold(void) {
  if (CL_Title_NoticeFadeStep(0) == 0U) {
    CL_Title_ClearSubStates();
    uint8_t* t = cur_task_ptr();
    if (t) ++(*reinterpret_cast<uint16_t*>(t + 0x0a));
  }
}

// 0x00419d60 FUN_00419d60
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Title_NoticeEnd(void) {
  CL_Title_ClearSubStates();
  uint8_t* t = cur_task_ptr();
  if (t) *reinterpret_cast<uint16_t*>(t + 0x0a) = 2U;
}

// 0x0041a4d0 FUN_0041a4d0
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Title_OptionsState(void) {
  extern void   CL_CDECL CL_Inter_InitContextWithCb00407f10(void (CL_CDECL *cb)(void));
  extern int8_t CL_CDECL CL_Inter_TickCustomCallback00407f90(int32_t (CL_CDECL *cb)(void));
  extern void   CL_CDECL CL_Inter_InitContext00407dd0(uint8_t flags, uint8_t sub_mode);
  extern int8_t CL_CDECL CL_Inter_TickMain00407e70(void);
  extern int32_t CL_CDECL CL_Option_Tick(void);

  uint8_t* t = cur_task_ptr();
  const uint16_t sub = *reinterpret_cast<uint16_t*>(t + 0x0c);
  switch (sub) {
    case 0U:
      *reinterpret_cast<uint16_t*>(t + 0x0c) = 1U;
      break;
    case 1U:
      CL_Inter_InitContextWithCb00407f10(reinterpret_cast<void (CL_CDECL *)(void)>(&CL_Option_Enter));
      *reinterpret_cast<uint16_t*>(cur_task_ptr() + 0x0c) = 2U;
      /* fallthrough */
    case 2U:
      if (CL_Inter_TickCustomCallback00407f90(&CL_Option_Tick) == 0) {
        return;
      }
      *reinterpret_cast<uint16_t*>(cur_task_ptr() + 0x0c) = 3U;
      /* fallthrough */
    case 3U:
      CL_Title_ClearSubStates();
      *reinterpret_cast<uint16_t*>(cur_task_ptr() + 0x0a) = 2U;
      break;
    case 7U:
      CL_Inter_InitContext00407dd0(0U, 0U);
      *reinterpret_cast<uint16_t*>(cur_task_ptr() + 0x0c) = 8U;
      /* fallthrough */
    case 8U:
      if (CL_Inter_TickMain00407e70() != 0) {
        *reinterpret_cast<uint16_t*>(cur_task_ptr() + 0x0c) = 3U;
      }
      break;
    default:
      break;
  }
}

// 0x0041a590 FUN_0041a590
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Title_SaveLoadState(void) {
  extern uint32_t CL_CDECL CL_Option_ResetExtraAndLoad0041ef50(void);
  extern uint32_t CL_CDECL CL_Option_TickExtraRoot0041ef70(void);

  uint8_t* t = cur_task_ptr();
  const uint16_t sub = *reinterpret_cast<uint16_t*>(t + 0x0c);
  if (sub == 0U) {
    CL_Option_ResetExtraAndLoad0041ef50();
    CL_Msg_InitCache();
    *reinterpret_cast<uint16_t*>(cur_task_ptr() + 0x0c) = 1U;
  } else if (sub != 1U) {
    CL_Title_ClearSubStates();
    *reinterpret_cast<uint16_t*>(cur_task_ptr() + 0x0a) = 2U;
    return;
  }
  if (CL_Option_TickExtraRoot0041ef70() != 0U) {
    CL_Msg_DrawWindow();
    return;
  }
  *reinterpret_cast<uint16_t*>(cur_task_ptr() + 0x0c) = 2U;
  CL_Title_ClearSubStates();
  *reinterpret_cast<uint16_t*>(cur_task_ptr() + 0x0a) = 2U;
}

// 0x0041a9d0 FUN_0041a9d0
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Title_ReturnToMenu(void) {
  CL_Title_NoticeEnd();
}

// 0x0041a600 FUN_0041a600
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Title_ExtraThunk(void) {
  CL_Title_ReturnToMenu();
}

// 0x0041a260 FUN_0041a260 (CL_Title_DrawNewGameSubMenu)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_Title_DrawNewGameSubMenu(void) {
  static const char* const kTitles[6] = {
    "CHARACTER", "DIFFICULTY", "DIFFICULTY", "SUPER MODE", "TUTORIAL", ""
  };
  static const char* const kOpt0[] = { "SIEG", "ARCIA", nullptr };
  static const char* const kOpt1[] = { "EASY", "NORMAL", nullptr };
  static const char* const kOpt2[] = { "EASY", "NORMAL", "HARD", nullptr };
  static const char* const kOpt3[] = { "ON", "OFF", nullptr };
  static const char* const kOpt4[] = { "ON", "OFF", nullptr };
  static const char* const kOpt5[] = { "GAME START", "EXIT", nullptr };
  static const char* const* const kOpts[6] = { kOpt0, kOpt1, kOpt2, kOpt3, kOpt4, kOpt5 };

  uint8_t* t = cur_task_ptr();
  int16_t sub = *reinterpret_cast<int16_t*>(t + 0x18);
  sub = static_cast<int16_t>(static_cast<int32_t>(sub) % 6);
  if (sub < 0) sub = static_cast<int16_t>(sub + 6);
  *reinterpret_cast<int16_t*>(t + 0x18) = sub;
  const int16_t cur = *reinterpret_cast<int16_t*>(t + 0x1a);

  CL_Title_MoveLightBar(static_cast<int32_t>(cur) * 0xf + 0x137);
  CL_Title_SetArrows(0U, 0U);
  CL_Title_DrawSprites();
  CL_Font_DrawStringAligned(0x803d6380U, 0, 0x128, 0x10U, kTitles[sub]);

  const char* const* list = kOpts[sub];
  int32_t i = 0;
  int32_t y = 0x137;
  while (list[i] != nullptr) { /* 0x41a2d6: test %eax,%eax; je 0x41a320; 0x41a316: test %eax,%eax; jne 0x41a2e0 */
    const uint32_t col = (i != static_cast<int32_t>(cur)) ? 0x80696969U : 0x803d6380U;
    CL_Font_DrawStringAligned(col, 0, y, 0x10U, list[i]);
    ++i;
    y += 0xf;
  }
  return i;
}

// 0x00419d80 FUN_00419d80 (CL_Title_NewGameMenuState)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Title_NewGameMenuState(void) {
  uint8_t* t = cur_task_ptr();
  uint16_t& step = *reinterpret_cast<uint16_t*>(t + 0x0c);
  int16_t& sub = *reinterpret_cast<int16_t*>(t + 0x18);
  int16_t& cur = *reinterpret_cast<int16_t*>(t + 0x1a);
  int16_t& wait = *reinterpret_cast<int16_t*>(t + 0x1c);
  uint8_t* gm = reinterpret_cast<uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_GameModeWork, 0x00ad99a0));
  uint32_t* trig = CL_GLOBAL_PTR(uint32_t, g_PadBtnTrigArr, 0x00ad9cf8);
  const uint32_t* rep = CL_GLOBAL_PTR(uint32_t, g_PadBtnRepeatArr, 0x00ad9cf0);
  const uint8_t slot3 = CL_GLOBAL_VAR(uint8_t, g_Slot3LoadedFlag, 0x00ad03eb);
  const uint8_t mode_unlock = CL_GLOBAL_VAR(uint8_t, g_ModeUnlockFlag, 0x00ad03ec);

  if (step == 0U) {
    CL_NewGame_Enter();
    step = 1U;
    if (slot3 != 0U) {
      sub = 0;
      cur = static_cast<int16_t>(gm[0x18]);
    } else {
      sub = 1;
      cur = static_cast<int16_t>(gm[0x19]);
    }
    wait = 4;
    step = 2U;
    CL_Mouse_ClearClicks();
  } else if (step == 1U) {
    wait = 4;
    step = 2U;
    CL_Mouse_ClearClicks();
  } else if (step == 3U) {
    CL_Title_DrawMenu();
    CL_Title_ClearSubStates();
    *reinterpret_cast<uint16_t*>(t + 0x0a) = 2U;
    step = 1U;
    return;
  } else if (step == 4U) {
    CL_Title_DrawNewGameSubMenu();
    CL_Fade_StartOut(1);
    step = 6U;
    return;
  } else if (step == 5U) {
    CL_Title_ResetBgState();
    CL_NewGame_Launch();
    return;
  } else if (step == 6U) {
    CL_Title_DrawNewGameSubMenu();
    if (CL_ScreenFade_RunOutFrame() != 0U) {
      CL_Title_BumpAnimTimer();
      --wait;
      if (wait <= 0) {
        step = 5U;
      }
    }
    return;
  } else if (step != 2U) {
    return;
  }

  const int32_t cnt = CL_Title_DrawNewGameSubMenu();
  if (CL_Mouse_GetRightClick() != 0U) {
    CL_Mouse_ClearClicks();
    trig[0] |= 0x20U;
  }
  if (CL_Mouse_HasMoved() == 1U) {
    const int32_t prev_cur = cur;
    const int32_t hit = CL_Title_MouseHitMenu(0x137);
    if (hit >= 0 && hit < cnt) {
      cur = static_cast<int16_t>(hit);
    }
    if (static_cast<int32_t>(cur) != prev_cur) {
      CL_Sfx_PlayStub(0U, 0xffffffffU, 0xffffffffU, 0xffffffffU);
    }
  }
  if (CL_Mouse_GetLeftClick() != 0U) {
    const int32_t hit = CL_Title_MouseHitMenu(0x137);
    if (hit >= 0 && hit < cnt) {
      trig[0] |= 0x880U;
    }
    CL_Mouse_ClearClicks();
  }
  if (wait > 0) {
    --wait;
    return;
  }
  if ((rep[0] & 0x1000U) != 0U) {
    --cur;
    if (cur < 0) {
      cur = 0;
    } else {
      CL_Sound_PlaySe(0, -1, -1, -1);
    }
  }
  if ((rep[0] & 0x4000U) != 0U) {
    ++cur;
    if (static_cast<int32_t>(cur) >= cnt) {
      cur = static_cast<int16_t>(cnt - 1);
    } else {
      CL_Sound_PlaySe(0, -1, -1, -1);
    }
  }
  if ((trig[0] & 0x880U) != 0U) {
    CL_Sound_PlaySe(0x100, -1, -1, -1);
    step = 1U;
    switch (sub) {
      case 0:
        gm[0x18] = static_cast<uint8_t>(cur);
        sub = 2;
        cur = static_cast<int16_t>(gm[0x19]);
        break;
      case 1:
        gm[0x19] = static_cast<uint8_t>(cur);
        sub = 4;
        cur = static_cast<int16_t>(gm[0x1b]);
        break;
      case 2:
        gm[0x19] = static_cast<uint8_t>(cur);
        if (mode_unlock != 0U) {
          sub = 3;
          cur = static_cast<int16_t>(gm[0x1a]);
        } else if (gm[0x18] == 1U) {
          sub = 5;
          cur = 0;
        } else {
          sub = 4;
          cur = static_cast<int16_t>(gm[0x1b]);
        }
        break;
      case 3:
        gm[0x1a] = static_cast<uint8_t>(cur);
        if (gm[0x18] == 1U) {
          sub = 5;
          cur = 0;
        } else {
          sub = 4;
          cur = static_cast<int16_t>(gm[0x1b]);
        }
        break;
      case 4:
        gm[0x1b] = static_cast<uint8_t>(cur);
        sub = 5;
        cur = 0;
        break;
      case 5:
        step = (cur != 0) ? 3U : 4U;
        wait = 0x3c;
        break;
      default:
        break;
    }
    return;
  }
  if ((trig[0] & 0x20U) != 0U) {
    CL_Sound_PlaySe(0x500, -1, -1, -1);
    step = 1U;
    switch (sub) {
      case 0:
      case 1:
        step = 3U;
        break;
      case 2:
        sub = 0;
        cur = static_cast<int16_t>(gm[0x18]);
        break;
      case 3:
        sub = 2;
        cur = static_cast<int16_t>(gm[0x19]);
        break;
      case 4:
        if (mode_unlock != 0U) {
          sub = 3;
          cur = static_cast<int16_t>(gm[0x1a]);
        } else {
          sub = (slot3 != 0U) ? 2 : 1;
          cur = static_cast<int16_t>(gm[0x19]);
        }
        break;
      case 5:
        if (gm[0x18] == 1U) {
          if (mode_unlock != 0U) {
            sub = 3;
            cur = static_cast<int16_t>(gm[0x1a]);
          } else {
            sub = (slot3 != 0U) ? 2 : 1;
            cur = static_cast<int16_t>(gm[0x19]);
          }
        } else {
          sub = 4;
          cur = static_cast<int16_t>(gm[0x1b]);
        }
        break;
      default:
        break;
    }
  }
}

// 0x0041a330 FUN_0041a330 (CL_Title_SubActionReturn)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Title_SubActionReturn(void) {
  extern void     CL_CDECL CL_Inter_InitContextWithCb00407f10(void (CL_CDECL* cb)(void));
  extern int8_t   CL_CDECL CL_Inter_TickCustomCallback00407f90(int32_t (CL_CDECL* cb)(void));
  extern void     CL_CDECL CL_Mc_ResetState00429cb0(void);
  extern uint32_t CL_CDECL CL_Mc_TickLoadMenu00429d10(void);

  uint8_t* t = cur_task_ptr();
  const uint16_t sub = *reinterpret_cast<uint16_t*>(t + 0x0c);
  switch (sub) {
    case 0U:
      CL_Inter_InitContextWithCb00407f10(&CL_Mc_ResetState00429cb0);
      *reinterpret_cast<uint16_t*>(cur_task_ptr() + 0x0c) = 1U;
      /* fallthrough */
    case 1U:
      if (CL_Inter_TickCustomCallback00407f90(
              reinterpret_cast<int32_t(CL_CDECL*)(void)>(&CL_Mc_TickLoadMenu00429d10)) != 0) {
        *reinterpret_cast<uint16_t*>(cur_task_ptr() + 0x0c) = 2U;
        CL_Title_ClearSubStates();
        *reinterpret_cast<uint16_t*>(cur_task_ptr() + 0x0a) = 2U;
      }
      break;
    default:
      CL_Title_ClearSubStates();
      *reinterpret_cast<uint16_t*>(cur_task_ptr() + 0x0a) = 2U;
      break;
  }
}

// 0x0041a3a0 FUN_0041a3a0 (CL_Title_ContinueState)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Title_ContinueState(void) {
  extern void     CL_CDECL CL_Continue_ResetAndLoadSprites(void);
  extern uint32_t CL_CDECL CL_Mc_TickSaveContinue0042b270(void);

  uint8_t* t = cur_task_ptr();
  const uint16_t sub = *reinterpret_cast<uint16_t*>(t + 0x0c);
  switch (sub) {
    case 0U:
      CL_Continue_ResetAndLoadSprites();
      *reinterpret_cast<uint16_t*>(cur_task_ptr() + 0x0c) = 1U;
      /* fallthrough */
    case 1U:
      if (CL_Mc_TickSaveContinue0042b270() == 0U) {
        *reinterpret_cast<uint16_t*>(cur_task_ptr() + 0x0c) = 2U;
        CL_Title_ClearSubStates();
        *reinterpret_cast<uint16_t*>(cur_task_ptr() + 0x0a) = 2U;
      }
      break;
    default:
      CL_Title_ClearSubStates();
      *reinterpret_cast<uint16_t*>(cur_task_ptr() + 0x0a) = 2U;
      break;
  }
}

// 0x0041a640 / case 12 of 0x00419410 (CL_Title_QuitConfirmState)
// Handles YES/NO confirmation entered via Circle on Title or selecting QUIT GAME,
// returning cleanly to CL_Title_MenuState case 1 without resetting Title state or movie.
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Title_QuitConfirmState(void) {
  extern int32_t   CL_CDECL CL_Title_DrawQuitConfirm0041a910(void);
  extern uintptr_t CL_CDECL CL_GetMainHwnd(void);
  extern void      CL_CDECL CL_Bgm_FadeOutThunk(int32_t fade_frames);
  extern void      CL_CDECL CL_Bgm_StopThunk(void);

  uint8_t* t = cur_task_ptr();
  uint16_t& step = *reinterpret_cast<uint16_t*>(t + 0x0c);
  int16_t& cur = *reinterpret_cast<int16_t*>(t + 0x1a);
  int16_t& wait = *reinterpret_cast<int16_t*>(t + 0x1c);
  uint32_t* trig = CL_GLOBAL_PTR(uint32_t, g_PadBtnTrigArr, 0x00ad9cf8);
  const uint32_t* rep = CL_GLOBAL_PTR(uint32_t, g_PadBtnRepeatArr, 0x00ad9cf0);

  if (step == 0U) {
    cur = 1; // Default to "NO"
    wait = 4;
    step = 2U;
    CL_Mouse_ClearClicks();
  } else if (step == 3U) {
    CL_Title_DrawMenu();
    CL_Title_ClearSubStates();
    *reinterpret_cast<uint16_t*>(t + 0x0a) = 2U;
    *reinterpret_cast<uint16_t*>(t + 0x0c) = 1U;
    return;
  } else if (step == 4U) {
    CL_Title_DrawQuitConfirm0041a910();
    CL_Fade_StartOut(1);
    CL_Bgm_FadeOutThunk(0x1e0);
    step = 5U;
    return;
  } else if (step == 5U) {
    CL_Title_DrawQuitConfirm0041a910();
    if (CL_ScreenFade_RunOutFrame() != 0U) {
      CL_Title_ResetBgState();
      CL_Bgm_StopThunk();
      cl_plat_post_quit_message(reinterpret_cast<void*>(CL_GetMainHwnd()), 0);
      step = 6U;
    }
    return;
  } else if (step != 2U) {
    return;
  }

  const int32_t cnt = CL_Title_DrawQuitConfirm0041a910();
  if (CL_Mouse_GetRightClick() != 0U) {
    CL_Mouse_ClearClicks();
    trig[0] |= 0x20U;
  }
  if (CL_Mouse_HasMoved() == 1U) {
    const int32_t prev_cur = cur;
    const int32_t hit = CL_Title_MouseHitMenu(0x137);
    if (hit >= 0 && hit < cnt) {
      cur = static_cast<int16_t>(hit);
    }
    if (static_cast<int32_t>(cur) != prev_cur) {
      CL_Sfx_PlayStub(0U, 0xffffffffU, 0xffffffffU, 0xffffffffU);
    }
  }
  if (CL_Mouse_GetLeftClick() != 0U) {
    const int32_t hit = CL_Title_MouseHitMenu(0x137);
    if (hit >= 0 && hit < cnt) {
      trig[0] |= 0x880U;
    }
    CL_Mouse_ClearClicks();
  }
  if (wait > 0) {
    --wait;
    return;
  }
  if ((rep[0] & 0x1000U) != 0U) {
    --cur;
    if (cur < 0) {
      cur = 0;
    } else {
      CL_Sound_PlaySe(0, -1, -1, -1);
    }
  }
  if ((rep[0] & 0x4000U) != 0U) {
    ++cur;
    if (static_cast<int32_t>(cur) >= cnt) {
      cur = static_cast<int16_t>(cnt - 1);
    } else {
      CL_Sound_PlaySe(0, -1, -1, -1);
    }
  }
  if ((trig[0] & 0x880U) != 0U) {
    CL_Sound_PlaySe(0x100, -1, -1, -1);
    step = (cur == 0) ? 4U : 3U;
    return;
  }
  if ((trig[0] & 0x20U) != 0U) {
    CL_Sound_PlaySe(0x500, -1, -1, -1);
    step = 3U;
  }
}

// 0x00419410 FUN_00419410 (CL_Title_UpdateFrame)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Title_UpdateFrame(void) {
  CL_Rand16();
  uint8_t* t = cur_task_ptr();
  const uint16_t st = *reinterpret_cast<uint16_t*>(t + 0x0a);
  switch (st) {
    case 0: CL_Title_NoticeInit(); break;
    case 1: CL_Title_NoticeFadeIn(); break;
    case 2: CL_Title_MenuState(); break;
    case 3: CL_Title_NoticeFadeHold(); break;
    case 4: CL_Title_NoticeEnd(); break;
    case 5: CL_Title_OptionsState(); break;
    case 6: CL_Title_ExtraThunk(); break;
    case 7: CL_Title_ReturnToMenu(); break;
    case 8: CL_Title_SaveLoadState(); break;
    case 9: CL_Title_NewGameMenuState(); break;
    case 10: CL_Title_SubActionReturn(); break;
    case 11: CL_Title_ContinueState(); break;
    case 12: CL_Title_QuitConfirmState(); break;
    default:
      CL_Title_ClearSubStates();
      *reinterpret_cast<uint16_t*>(t + 0x0a) = 2U;
      break;
  }
}

// 0x00419320 FUN_00419320 (CL_Title_Enter)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Title_Enter(void) {
  CL_TitlePic_EnsureUnloaded();
  CL_Title_ResetBgState();
  CL_GLOBAL_VAR(int32_t, g_InputActivePort, 0x00678a44) = 0;
}

// 0x00419340 FUN_00419340 (CL_Title_Exit)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Title_Exit(void) {
  extern void CL_CDECL CL_TitleUiSprites_FreeAll(void);
  CL_Title_ResetBgState();
  CL_TitlePic_FreeThunk();
  CL_McSys_UnloadSprites();
  CL_TitleUiSprites_FreeAll();
  CL_Title_UnloadNoticeSprite();
  CL_Msg_FreeAllTextures();
}

// 0x00419360 FUN_00419360 (CL_Title_Tick)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Title_Tick(void) {
  const uint32_t dir = CL_Title_PollController(0);
  CL_GLOBAL_PTR(uint32_t, g_PadBtnRepeatArr, 0x00ad9cf0)[0] |= dir;
  CL_D3D_Setup2DUIStates();
  uint8_t* t = cur_task_ptr();
  if (t) {
    uint16_t& s = *reinterpret_cast<uint16_t*>(t + 0x08);
    if (s == 0U) {
      s = 1U;
      if (CL_GLOBAL_VAR(uint8_t, g_TitleInitDoneFlag, 0x00673df0) != 0U) {
        CL_Title_ResumeToMenu();
      } else {
        CL_Title_SetupInitialState();
      }
      CL_Task_Yield(1);
      return;
    }
    if (s == 1U) {
      CL_Title_UpdateFrame();
      CL_Task_Yield(1);
      return;
    }
  }
  CL_Task_Yield(1);
}

// 0x004284a0 FUN_004284a0 (CL_BootTask)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_BootTask(void) {
  uint8_t* t = cur_task_ptr();
  uint16_t& state = *reinterpret_cast<uint16_t*>(t + 0x08);
  int16_t& wait = *reinterpret_cast<int16_t*>(t + 0x18);
  if (state == 0U) {
    state = 1U;
    wait = 0xb4;
    CL_GLOBAL_VAR(uint8_t, g_FadeReqType, 0x00ad0400) = 0U;
    CL_Task_YieldSwitch(
        reinterpret_cast<uintptr_t>(&CL_Title_Tick),
        reinterpret_cast<uintptr_t>(&CL_Title_Enter),
        reinterpret_cast<uintptr_t>(&CL_Title_Exit));
    CL_Task_Yield(1);
    return;
  }
  if (state == 1U) {
    --wait;
    if (wait <= 0) {
      ++state;
      wait = 0xb4;
    }
    CL_Task_Yield(1);
    return;
  }
  if (state == 2U) {
    --wait;
    if (wait <= 0) ++state;
    ++state;
    CL_Task_Yield(1);
    return;
  }
  if (state == 3U) {
    CL_Task_YieldSwitch(
        reinterpret_cast<uintptr_t>(&CL_Title_Tick),
        reinterpret_cast<uintptr_t>(&CL_Title_Enter),
        reinterpret_cast<uintptr_t>(&CL_Title_Exit));
  }
  CL_Task_Yield(1);
}

// 0x00428b30 FUN_00428b30 (CL_Title_GetConst243)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Title_GetConst243(void) {
  return 0xf3U;
}

// 0x0042b1e0 FUN_0042b1e0 (CL_Title_OpenMcSavePrompt)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Title_OpenMcSavePrompt(void) {
  CL_McSys_InitSprites(5);
  CL_McYesNo_Reset(1);
}

// 0x004232c0 FUN_004232c0 (CL_Stage_DrawResultHintMsg)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Stage_DrawResultHintMsg(int32_t stage_idx) {
  static const int32_t kStageHintMsg_005ba7c0[15] = {
    145, 144, 137, 132, 138, 140, 143, 141, 139, 142, 134, 133, 135, 136, 130
  };
  CL_Title_DrawSubSprite();
  if (stage_idx < 0 || stage_idx >= 15) return;
  CL_Msg_SetId(kStageHintMsg_005ba7c0[stage_idx]);
  CL_Msg_DrawWindow();
}

// 0x00423ce0 FUN_00423ce0 (CL_StageResult_LoadBgSprite)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_StageResult_LoadBgSprite(void) {
  const uint8_t char_id = reinterpret_cast<const uint8_t*>(
      CL_GLOBAL_PTR(uint32_t, g_MissionConfigWork, 0x00ad9b30))[0x0eU];
  if (char_id == 0U) {
    CL_Title_LoadSubSprite("TIM\\STAGE\\StageResultBG_B.tm2");
    return;
  }
  CL_Title_LoadSubSprite("TIM\\STAGE\\StageResultBG_Arcia.tm2");
}

// 0x0040dc70 FUN_0040dc70 (CL_Inter_LoadConfirmIcons)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Inter_LoadConfirmIcons(void) {
  CL_Font_Load(1);
  uintptr_t& t0 = CL_GLOBAL_VAR(uintptr_t, g_InterConfirmTex0_0067322c, 0x0067322c);
  if (t0 != 0) {
    CL_2DTex_FreeHandle(t0);
    t0 = 0;
  }
  t0 = CL_2DTex_LoadFile("TIM\\INTER\\ICM_04.TM2", 0U);
  uintptr_t& t1 = CL_GLOBAL_VAR(uintptr_t, g_InterConfirmTex1_00673230, 0x00673230);
  if (t1 != 0) {
    CL_2DTex_FreeHandle(t1);
    t1 = 0;
  }
  t1 = CL_2DTex_LoadFile("TIM\\INTER\\ICM_08.TM2", 0U);
}

// 0x0042b930 FUN_0042b930 (CL_MenuCursor_Reset)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_MenuCursor_Reset(uint8_t* cursor) {
  CL_GLOBAL_VAR(uint8_t, g_MenuCursorActive_00ad63ef, 0x00ad63ef) = 0U;
  cursor[0] = 0U;
  memset(cursor + 2U, 0, 2U);
  cursor[0x30U] = 0U;
  memset(cursor + 0x34U, 0, 16U);
  memset(cursor + 4U, 0, 44U);
}

// 0x00423ee0 FUN_00423ee0 (CL_ItemIcon_Unload)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_ItemIcon_Unload(void) {
  CL_2DSprite_Unload(&CL_GLOBAL_VAR(CL2DSprite, g_ItemIconSprite_00675c78, 0x00675c78));
}

// 0x00423ef0 FUN_00423ef0 (CL_ItemIcon_Draw)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_ItemIcon_Draw(int32_t item_id) {
  static const char* const kItemTexPaths_005ba8b4[64] = {
    "TIM\\item\\ITM_00.tm2", "TIM\\item\\ITM_01.tm2", "TIM\\item\\ITM_02.tm2", "TIM\\item\\ITM_03.tm2",
    "TIM\\item\\ITM_04.tm2", "TIM\\item\\ITM_05.tm2", "TIM\\item\\ITM_06.tm2", "TIM\\item\\ITM_07.tm2",
    "TIM\\item\\ITM_08.tm2", "TIM\\item\\ITM_09.tm2", "TIM\\item\\ITM_10.tm2", "TIM\\item\\ITM_11.tm2",
    "TIM\\item\\ITM_12.tm2", "TIM\\item\\ITM_13.tm2", "TIM\\item\\ITM_14.tm2", "TIM\\item\\ITM_15.tm2",
    "TIM\\item\\ITM_16.tm2", "TIM\\item\\ITM_17.tm2", "TIM\\item\\ITM_18.tm2", "TIM\\item\\ITM_19.tm2",
    "TIM\\item\\ITM_20.tm2", "TIM\\item\\ITM_21.tm2", "TIM\\item\\ITM_22.tm2", "TIM\\item\\ITM_23.tm2",
    "TIM\\item\\ITM_24.tm2", "TIM\\item\\ITM_25.tm2", "TIM\\item\\ITM_26.tm2", "TIM\\item\\ITM_27.tm2",
    "TIM\\item\\ITM_28.tm2", "TIM\\item\\ITM_29.tm2", "TIM\\item\\ITM_30.tm2", "TIM\\item\\ITM_31.tm2",
    "TIM\\item\\ITM_32.tm2", "TIM\\item\\ITM_33.tm2", "TIM\\item\\ITM_34.tm2", "TIM\\item\\ITM_35.tm2",
    "TIM\\item\\ITM_36.tm2", "TIM\\item\\ITM_37.tm2", "TIM\\item\\ITM_38.tm2", "TIM\\item\\ITM_39.tm2",
    "TIM\\item\\ITM_40.tm2", "TIM\\item\\ITM_41.tm2", "TIM\\item\\ITM_42.tm2", "TIM\\item\\ITM_43.tm2",
    "TIM\\item\\ITM_44.tm2", "TIM\\item\\ITM_45.tm2", "TIM\\item\\ITM_46.tm2", "TIM\\item\\ITM_47.tm2",
    "TIM\\item\\ITM_48.tm2", "TIM\\item\\ITM_49.tm2", "TIM\\item\\ITM_50.tm2", "TIM\\item\\ITM_51.tm2",
    "TIM\\item\\ITM_52.tm2", "TIM\\item\\ITM_53.tm2", "TIM\\item\\ITM_54.tm2", "TIM\\item\\ITM_55.tm2",
    "TIM\\item\\ITM_56.tm2", "TIM\\item\\ITM_57.tm2", "TIM\\item\\ITM_58.tm2", "TIM\\item\\ITM_59.tm2",
    "TIM\\item\\ITM_60.tm2", "TIM\\item\\ITM_61.tm2", "TIM\\item\\ITM_62.tm2", "TIM\\item\\ITM_63.tm2",
  };
  int32_t& cur_id = CL_GLOBAL_VAR(int32_t, g_ItemIconCurId_005ba9b4, 0x005ba9b4);
  if (item_id < 0) {
    cur_id = -1;
    return;
  }
  if (item_id >= 64) {
    return;
  }
  CL2DSprite* spr = &CL_GLOBAL_VAR(CL2DSprite, g_ItemIconSprite_00675c78, 0x00675c78);
  if (cur_id != item_id) {
    CL_2DSprite_Reload(spr, kItemTexPaths_005ba8b4[item_id]);
    cur_id = item_id;
  }
  if (cur_id >= 0) {
    CL_Title_DrawSubSprite();
    CL_2DSprite_SetRect(spr, 0xa0, 0x80, 0xc0, 0xc0);
    CL_2DSprite_Draw(spr);
    CL_Msg_SetId(item_id + 0x4ed);
    CL_Msg_DrawWindow();
  }
}

} // namespace cl_decomp
