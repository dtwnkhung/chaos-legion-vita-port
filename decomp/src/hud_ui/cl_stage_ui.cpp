#include "cl_types.h"
#include "cl_globals.h"
#include "cl_platform.h"

#include <cmath>
#include <cstdio>
#include <cstring>

namespace cl_decomp {

extern "C" void      CL_CDECL CL_GameMode_Advance(void);
extern "C" void      CL_CDECL CL_GameMode_EnterScreen(void);
extern "C" void      CL_CDECL CL_GameMode_ResetWork(void);
extern "C" void      CL_CDECL CL_GameMode_SetupMissionVars(void);
extern "C" void      CL_CDECL CL_Mission_ApplyCrestBonuses(void);
extern "C" void      CL_CDECL CL_Combat_InitArenaState(void);
extern "C" void      CL_CDECL CL_Task_YieldSwitch(uintptr_t tick_fn, uintptr_t enter_fn, uintptr_t exit_fn);
extern "C" void      CL_CDECL CL_BootTask(void);
extern "C" void      CL_CDECL CL_Title_Tick(void);
extern "C" void      CL_CDECL CL_Title_Enter(void);
extern "C" void      CL_CDECL CL_Title_Exit(void);
extern "C" uint32_t  CL_CDECL CL_GetFileSize(const char* path);
extern "C" uint32_t  CL_CDECL CL_ReadEntireFile(const char* path, void* dst_buf);
extern "C" void      CL_CDECL CL_Sound_PlaySe(int32_t se_id, int32_t p1, int32_t p2, int32_t p3);
extern "C" int32_t   CL_CDECL CL_Bgm_PlayTrack(int32_t track_id);
extern "C" void      CL_CDECL CL_Bgm_SwitchCalmBattle(int32_t dir);
extern "C" void      CL_CDECL CL_Font_Load(int32_t font_id);
extern "C" void      CL_CDECL CL_Font_DrawStringAligned(
    uint32_t color, int32_t x, int32_t y, uint32_t align_flags, const char* text);
extern "C" float     CL_CDECL CL_ConvertDepthIndexToZ(int32_t z_idx);
extern "C" void      CL_CDECL CL_D3D_SetStateFlag(uint32_t op, int32_t val);
extern "C" void      CL_CDECL CL_D3D_Apply2DFlags(uint32_t flags);
extern "C" void      CL_CDECL CL_D3D_Setup2DUIStates(void);
extern "C" void      CL_CDECL CL_D3D_RestoreDefaultStatesAfterUI(void);
extern "C" uint32_t  CL_CDECL CL_2D_EmitVerticesScaled(
    int32_t prim_type, int32_t fvf_mode, const void* verts, int32_t vert_count, uint8_t half_px_bias);
extern "C" uintptr_t CL_CDECL CL_2DTex_LoadFile(const char* path, uint32_t flags);
extern "C" void      CL_CDECL CL_2DTex_FreeHandle(uintptr_t tex_handle);
extern "C" void      CL_CDECL CL_2DTex_Bind(uintptr_t tex_handle);
extern "C" uint32_t  CL_CDECL CL_2DTex_GetSize(uintptr_t tex_handle, int32_t* out_wh);
extern "C" void      CL_CDECL CL_GameOver_LoadSprite(void);
extern "C" void      CL_CDECL CL_GameOver_UnloadSprite(void);
extern "C" void      CL_CDECL CL_Save_UpdateChecksum(void);
extern "C" void      CL_CDECL CL_Save_PackConfig(void);
extern "C" uint32_t  CL_CDECL CL_Save_WriteAllFiles(void);
extern "C" uint32_t  CL_CDECL CL_Save_ReadKind(int32_t kind);
extern "C" void      CL_CDECL CL_Save_CommitWorkToLive(void);
extern "C" void      CL_CDECL CL_Save_ApplyLoadedToGame(void);
extern "C" int32_t   CL_CDECL CL_Sound_SetGroupVol(uint8_t group, uint16_t vol);
extern "C" int32_t   CL_CDECL CL_Bgm_SetMasterVol(int32_t vol);

extern "C" void CL_CDECL CL_Save_PackQuickContinue(void);
extern "C" void CL_CDECL CL_Save_PackSlot(void);
extern "C" void CL_CDECL CL_Save_UnpackSlot(void);
extern "C" uint8_t CL_CDECL CL_Save_VerifySlotChecksum(int32_t slot);
extern "C" void     CL_CDECL CL_Title_LoadSubSprite(const char* path);     // 0x00419470
extern "C" void     CL_CDECL CL_Title_DrawSubSprite(void);                 // 0x00419430
extern "C" void     CL_CDECL CL_GsBlend_Set0x48(void);                     // 0x0042d320
extern "C" void     CL_CDECL CL_Fade_StartOut(int32_t fade_mode);          // 0x0041ad40
extern "C" uint32_t CL_CDECL CL_ScreenFade_RunOutFrame(void);              // 0x0041b140
extern "C" void     CL_CDECL CL_Fade_StartIn(int32_t fade_mode);           // 0x0041b2c0
extern "C" uint32_t CL_CDECL CL_ScreenFade_InStep4(void);                  // 0x0041b460
extern "C" uint32_t CL_CDECL CL_Mouse_GetLeftClick(void);                  // 0x00403910
extern "C" void     CL_CDECL CL_Mouse_ClearClicks(void);                   // 0x00403930
extern "C" void     CL_CDECL CL_Msg_InitCache(void);                       // 0x0040e560
extern "C" void     CL_CDECL CL_Stage_DrawResultHintMsg(int32_t id);       // 0x004232c0
extern "C" void     CL_CDECL CL_Title_OpenMcSavePrompt(void);              // 0x0042b1e0
extern "C" int32_t  CL_CDECL CL_McYesNo_Tick(void);                        // 0x00429260
extern "C" void     CL_CDECL CL_Bgm_PlayPlotTrack(int32_t plot_id, int32_t lang); // 0x00482a00
extern "C" void     CL_CDECL CL_Bgm_StartPlotTrack(void);                  // 0x00482a30
extern "C" int32_t  CL_CDECL CL_Sound_CheckChannelNeg1(void);              // 0x004829c0
extern "C" uint8_t  CL_CDECL CL_Sound_IsBgmReady(void);                    // 0x00482a60
extern "C" void     CL_CDECL CL_Sound_MuteSlot120(void);                   // 0x00482a50
extern "C" int32_t  CL_CDECL CL_Bgm_Stop(void);                            // 0x004062b0
extern "C" void     CL_CDECL CL_Bgm_RestoreMasterVol(void);                // 0x00480d50
extern "C" void     CL_CDECL CL_Bgm_PlayStageTrack(int32_t stage_id);      // 0x004828c0
extern "C" void     CL_CDECL CL_Bgm_SelectCalmOrBattleStreams(int32_t m);  // 0x004828e0
extern "C" void     CL_CDECL CL_Bgm_FadeOutThunk(int32_t fade_frames);     // 0x00481960

namespace {

// helper: mission config buffer accessor
inline uint8_t* mc_u8(void) {
  return reinterpret_cast<uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_MissionConfigWork, 0x00ad9b30));
}
// helper: game mode work buffer int16 accessor
inline int16_t* gm_i16(void) {
  return reinterpret_cast<int16_t*>(CL_GLOBAL_PTR(uint32_t, g_GameModeWork, 0x00ad99a0));
}
// helper: portable global work-buffer slot accessor
inline uint8_t* menu_slot_u8(uint32_t va) {
  return reinterpret_cast<uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_MenuSlotData, 0x00ad2a38)) +
         (va - 0x00ad2a38U);
}
// helper: typed global work-buffer reference accessor
template <typename T>
inline T& menu_slot_ref(uint32_t va) {
  return *reinterpret_cast<T*>(menu_slot_u8(va));
}
// helper: unaligned read uint32_t
inline uint32_t rd_u32(const void* b, size_t off) {
  uint32_t v = 0U;
  std::memcpy(&v, static_cast<const uint8_t*>(b) + off, 4U);
  return v;
}
// helper: unaligned write uint32_t
inline void wr_u32(void* b, size_t off, uint32_t v) {
  std::memcpy(static_cast<uint8_t*>(b) + off, &v, 4U);
}
// helper: unaligned write uint16_t
inline void wr_u16(void* b, size_t off, uint16_t v) {
  std::memcpy(static_cast<uint8_t*>(b) + off, &v, 2U);
}

}  // namespace

// ============================================================================
// Save/Load 0x250-Byte Slot Checksum, Pack & Unpack (0x00407b70..0x00407d97)
// ============================================================================

// 0x00407cf0 FUN_00407cf0 (CL_Save_UpdateSlotChecksum)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Save_UpdateSlotChecksum(int32_t slot) {
  if (slot < 0 || slot >= 6) return;
  uint8_t* slot_ptr = CL_GLOBAL_PTR(uint8_t, g_SaveSlotsBuf, 0x00ad8b78) + slot * 0x250;
  uint32_t sum = 0x11803U;
  for (int i = 4; i < 0x250; ++i) {
    sum += slot_ptr[i];
  }
  wr_u32(slot_ptr, 0U, sum);
}

// 0x00407d60 FUN_00407d60 (CL_Save_VerifySlotChecksum)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t CL_CDECL CL_Save_VerifySlotChecksum(int32_t slot) {
  if (slot < 0 || slot >= 6) return 0U;
  const uint8_t* slot_ptr = CL_GLOBAL_PTR(uint8_t, g_SaveSlotsBuf, 0x00ad8b78) + slot * 0x250;
  uint32_t sum = 0x11803U;
  for (int i = 4; i < 0x250; ++i) {
    sum += slot_ptr[i];
  }
  return (sum == rd_u32(slot_ptr, 0U)) ? 1U : 0U;
}

// 0x00407b70 FUN_00407b70 (CL_Save_PackQuickContinue)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Save_PackQuickContinue(void) {
  uint8_t* sys = CL_GLOBAL_PTR(uint8_t, g_SaveSysBuf, 0x00ad7528);
  std::memcpy(sys + 0x10, CL_GLOBAL_PTR(uint8_t, g_MissionConfigWork, 0x00ad9b30), 0x1c0U);
  std::memcpy(sys + 0x1d0, CL_GLOBAL_PTR(uint8_t, g_MissionConfigBackup, 0x00ad9d38), 0x1c0U);
  std::memcpy(sys + 0x390, CL_GLOBAL_PTR(uint8_t, g_StageUnlockSlot, 0x00afd8c0), 0x80U);
  wr_u16(sys, 0x0cU, 1U);
  wr_u16(sys, 0x0eU, 1U);
  CL_Save_UpdateChecksum();
}

// 0x00407bc0 FUN_00407bc0 (CL_Save_PackSlot)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Save_PackSlot(void) {
  const uint8_t* sys = CL_GLOBAL_PTR(uint8_t, g_SaveSysBuf, 0x00ad7528);
  uint32_t slot = rd_u32(sys, 0x08U);
  if (slot >= 6U) slot = 0U;
  uint8_t* slot_ptr = CL_GLOBAL_PTR(uint8_t, g_SaveSlotsBuf, 0x00ad8b78) + slot * 0x250U;
  wr_u32(slot_ptr, 0x0cU, 1U);
  std::memcpy(slot_ptr + 0x10U, CL_GLOBAL_PTR(uint8_t, g_MissionConfigWork, 0x00ad9b30), 0x1c0U);
  std::memcpy(slot_ptr + 0x1d0U, CL_GLOBAL_PTR(uint8_t, g_StageUnlockSlot, 0x00afd8c0), 0x80U);
  CL_Save_UpdateSlotChecksum(static_cast<int32_t>(slot));
}

// 0x00407c30 (tail: slot unpack) (CL_Save_UnpackSlot)
// @verified: emu_ab, host_test
// @vita: yes
extern "C" void CL_CDECL CL_Save_UnpackSlot(void) {
  const uint8_t* sys = CL_GLOBAL_PTR(uint8_t, g_SaveSysBuf, 0x00ad7528);
  uint32_t slot = rd_u32(sys, 0x08U);
  if (slot >= 6U) slot = 0U;
  const uint8_t* slot_ptr = CL_GLOBAL_PTR(uint8_t, g_SaveSlotsBuf, 0x00ad8b78) + slot * 0x250U;
  std::memcpy(CL_GLOBAL_PTR(uint8_t, g_MissionConfigWork, 0x00ad9b30), slot_ptr + 0x10U, 0x1c0U);
  std::memcpy(CL_GLOBAL_PTR(uint8_t, g_StageUnlockSlot, 0x00afd8c0), slot_ptr + 0x1d0U, 0x80U);
}

// 0x00407b00 FUN_00407b00 (CL_Save_PackProgressSys)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Save_PackProgressSys(void) {
  uint8_t* sys = CL_GLOBAL_PTR(uint8_t, g_SaveSysBuf, 0x00ad7528);
#if defined(CL_WIN32_HOOK)
  std::memcpy(sys + 0x440U, reinterpret_cast<const void*>(0x00ad03e8), 16U);
#else
  std::memset(sys + 0x440U, 0, 16U);
  sys[0x440U] = CL_GLOBAL_VAR(uint8_t, g_SaveFilePresent, 0x00ad03e8);
  sys[0x441U] = CL_GLOBAL_VAR(uint8_t, g_SaveClearArcia, 0x00ad03e9);
  sys[0x442U] = CL_GLOBAL_VAR(uint8_t, g_SaveClearNorm, 0x00ad03ea);
  sys[0x443U] = CL_GLOBAL_VAR(uint8_t, g_Slot3LoadedFlag, 0x00ad03eb);
  sys[0x444U] = CL_GLOBAL_VAR(uint8_t, g_ModeUnlockFlag, 0x00ad03ec);
#endif
  std::memcpy(sys + 0x450U, CL_GLOBAL_PTR(uint32_t, g_OptionData, 0x00afc6c0), 0x480U * 4U);
  CL_Save_UpdateChecksum();
}

// ============================================================================
// Stage Result Text Renderer (0x00423d10)
// ============================================================================

// 0x00423d10 FUN_00423d10 (CL_Result_DrawText)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Result_DrawText(void) {
  int32_t& phase = CL_GLOBAL_VAR(int32_t, g_ResultBlinkPhase_00675c70, 0x00675c70);
  phase = (phase + 1) % 0x1e;
  const int32_t blink_a = static_cast<int32_t>(std::sin(static_cast<float>(phase) * 0.20943952f) * 32 + 128);
  const uint32_t blink_col = (static_cast<uint32_t>(blink_a) << 24) | 0x00406880U;
  CL_Title_DrawSubSprite();
  CL_GsBlend_Set0x48();

  const uint32_t* hi_flags = CL_GLOBAL_PTR(uint32_t, g_ResultRowHiFlags_00675588, 0x00675588);
  const char* actual_base = CL_GLOBAL_PTR(char, g_ResultRowActualStr_00675a2c, 0x00675a2c);
  const char* target_base = CL_GLOBAL_PTR(char, g_ResultRowTargetStr_006757ec, 0x006757ec);
  const char* rank_base   = CL_GLOBAL_PTR(char, g_ResultRowRankStr_006755ac, 0x006755ac);
  const char* total_rank  = CL_GLOBAL_PTR(char, g_ResultTotalRankStr_00675bac, 0x00675bac);
  const char* bonus_mult  = CL_GLOBAL_PTR(char, g_ResultBonusMultStr_00675bec, 0x00675bec);
  const char* total_exp   = CL_GLOBAL_PTR(char, g_ResultTotalExpStr_00675c2c, 0x00675c2c);
  const uint32_t total_hi = hi_flags[6];

  int32_t row_y_step = 0x10;
  for (int32_t idx = 0; row_y_step < 0x61; row_y_step += 0x10, ++idx) {
    // 0x00423d6f: fildl row_y_step; fmull 0x5914f8 (1.5); faddl 0x591588 (112.0); __ftol()
    const int32_t y_pos = (row_y_step * 3) / 2 + 0x70;
    CL_GsBlend_Set0x48();
    const char* s_act = actual_base + idx * 0x40;
    CL_Font_DrawStringAligned(0x80808080U, static_cast<int32_t>(std::strlen(s_act)) * -8 + 0x11d, y_pos, 0U, s_act);
    const char* s_tgt = target_base + idx * 0x40;
    CL_Font_DrawStringAligned(0x80804040U, static_cast<int32_t>(std::strlen(s_tgt)) * -8 + 0x16d, y_pos, 0U, s_tgt);
    const uint32_t rcol = (hi_flags[idx] != 0U) ? blink_col : 0x80406880U;
    CL_Font_DrawStringAligned(rcol, 0x185, y_pos, 0U, rank_base + idx * 0x40);
  }
  CL_GsBlend_Set0x48();
  const uint32_t tcol = (total_hi != 0U) ? blink_col : 0x80406880U;
  CL_Font_DrawStringAligned(tcol, static_cast<int32_t>(std::strlen(total_rank)) * -8 + 0x1b5, 0x130, 0U, total_rank);
  CL_Font_DrawStringAligned(0x80808080U, static_cast<int32_t>(std::strlen(bonus_mult)) * -8 + 0x1b5, 0x14a, 0U, bonus_mult);
  CL_Font_DrawStringAligned(0x80808080U, static_cast<int32_t>(std::strlen(total_exp)) * -8 + 0x1b5, 0x16d, 0U, total_exp);
}

// ============================================================================
// Option Menu (0x0041f550 CL_Option_Tick / CL_Title_OptionsState)
// ============================================================================

extern "C" {
void     CL_CDECL CL_Option_OpenMsgIfModeChanged(int32_t mode);
void     CL_CDECL CL_FillUnk675464(uint32_t value);
void     CL_CDECL CL_Msg_PreloadIdList00405a40(const int32_t* id_list);
void     CL_CDECL CL_Msg_PreloadIdRange0041b470(int32_t first_id, int32_t last_id);
void     CL_CDECL CL_Msg_SetId(int32_t iht_id);
void     CL_CDECL CL_Hud_ClearPosPair(uint8_t* obj);
void     CL_CDECL CL_Hud_StepState0041bce0(uint8_t* param_1, void* param_2);
void     CL_CDECL CL_KeyConfig_LoadButtonTex(void);
void     CL_CDECL CL_Option_DrawRowFramesAndCursor0041b7a0(const void* menu_ptr);
void     CL_CDECL CL_Option_DrawRightAlignedRows0041b530(void* menu, int32_t sel, int32_t x, int32_t y, uint32_t flags);
void     CL_CDECL CL_Option_DrawChoiceRow0041b5c0(const uint32_t* labels, int32_t count, int32_t sel, uint32_t x, int32_t y, int32_t alpha);
int32_t  CL_CDECL CL_Option_DrawMainPage0041fb90(const void* ui_state, void* menu_ptr, int32_t sel, int32_t show_msg);
int32_t  CL_CDECL CL_Option_DrawVibrationPage0041faf0(const void* ui_state, void* menu_ptr, int32_t sel, int32_t show_msg);
int32_t  CL_CDECL CL_Option_DrawControllerPage0041e4f0(const void* ui_state, void* menu_ptr, int32_t sel, int32_t show_msg);
int32_t  CL_CDECL CL_Option_DrawGraphicsPage004051c0(uint32_t ui_state, const int32_t* menu_ptr, int32_t sel, int32_t show_msg);
void     CL_CDECL CL_Option_TickLanguageConfig0041df20(uint8_t* state);
void     CL_CDECL CL_Option_TickSoundPage0041e670(uint8_t* state);
void     CL_CDECL CL_Option_TickDisplayPage00405420(uint8_t* state);
void     CL_CDECL CL_GsBlend_Set0x44(void);
int32_t  CL_CDECL CL_Menu_MouseSelect(int32_t cur, int8_t confirm_mode);
int32_t  CL_CDECL CL_KeyConfig_StepCursorSelection(int32_t cur, int32_t mod_cnt);
void     CL_CDECL CL_Input_SetFlag00674342(void);
void     CL_CDECL CL_Obj_SetState2(void* obj);
uint8_t  CL_CDECL CL_Obj_IsState4(const void* obj);
void     CL_CDECL CL_Sprite00673f18_Unload(void);
uint8_t  CL_CDECL CL_ReadUDConf2File(const char* path, void* conf_buf, uint8_t* out_gamepad, int32_t* out_dev_type);
void     CL_CDECL CL_McSaveCheck_ClearAll(void);
uint32_t CL_CDECL CL_McFlow_SaveConfig00429540(void);
uint8_t  CL_CDECL CL_Config_IsChangedFromSnapshot(void);
void     CL_CDECL CL_Title_ApplyBootConfig(void);
void     CL_CDECL CL_ApplyInputBindings(const void* conf_buf);
void     CL_THISCALL CL_InputMgr_PollDevices(void* self);
uint32_t CL_THISCALL CL_InputMgr_InitJoystick(void* self);
void     CL_CDECL CL_KeyConfig_TickAndDraw0041fcf0(uint8_t* state, uint8_t prev_preset);
void     CL_CDECL CL_NoOp_00405ba0(void);
void     CL_CDECL CL_D3D_LoadOptionsAndClampCaps00405080(void);
void     CL_CDECL CL_DisplayConfig_SetDefaults(void);
void     CL_CDECL CL_EnsureUdConfTablesInit(void);
int32_t  CL_CDECL CL_Unk00404f30(const void* obj);
uint32_t CL_CDECL CL_D3D_QueryCapByIndex00405170(uint32_t idx);
int32_t  CL_CDECL CL_Hud_StepOptionCursor00404f70(int32_t cur, int32_t cnt, const uint8_t* row, int32_t cap);
}

// 0x0041de40 FUN_0041de40 (CL_Option_DrawGamePage0041de40)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_Option_DrawGamePage0041de40(
    const void* /*ui_state*/, void* menu_ptr, int32_t sel, int32_t show_msg) {
  const int32_t* m = static_cast<const int32_t*>(menu_ptr);
  CL_GLOBAL_VAR(uint32_t, g_Unk0067548c, 0x0067548c) = static_cast<uint32_t>(sel);
  CL_GLOBAL_VAR(uint32_t, g_Unk00675488, 0x00675488) = static_cast<uint32_t>(m[1]);
  CL_Option_DrawRowFramesAndCursor0041b7a0(menu_ptr);
  CL_Option_DrawRightAlignedRows0041b530(menu_ptr, sel, 0xcc, 0x81, 0U);
  const uint32_t on_off[2] = {cl_ptr32_encode("ON"), cl_ptr32_encode("OFF")};
  const uint32_t map_modes[3] = {cl_ptr32_encode("TURN"), cl_ptr32_encode("FIX"), cl_ptr32_encode("OFF")};
  const uint8_t* cfg = reinterpret_cast<const uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_GameConfig, 0x00ad0410));
  int32_t y = 0x81;
  for (int32_t i = 0; i < 6; ++i) {
    CL_GLOBAL_VAR(uint8_t, g_Unk006754d0, 0x006754d0) = (i == sel) ? 1U : 0U;
    if (i == 1) {
      CL_Option_DrawChoiceRow0041b5c0(map_modes, 3, static_cast<int32_t>(cfg[0x11]), 0x100U, y, m[2]);
    } else {
      CL_Option_DrawChoiceRow0041b5c0(on_off, 2, static_cast<int32_t>(cfg[0x10 + i]), 0x100U, y, m[2]);
    }
    y += 24;
  }
  if (show_msg != 0) {
    const uint8_t* items = cl_ptr32_decode<const uint8_t>(static_cast<uint32_t>(m[0]));
    const int32_t key = *reinterpret_cast<const int32_t*>(items + sel * 8);
    CL_Msg_SetId(key + 0x3ed);
  } else {
    CL_Msg_SetId(-1);
  }
  return static_cast<int32_t>(CL_GLOBAL_VAR(uint32_t, g_Unk00675488, 0x00675488));
}

// 0x0041db80 FUN_0041db80 (CL_Option_TickGamePage0041db80)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Option_TickGamePage0041db80(uint8_t* state) {
  static uint32_t s_GameEntries[16] = {};
  static uint32_t s_GameHdr[4] = {0U, 8U, 0x80U, 1U};
  if (s_GameHdr[0] == 0U) {
    static const char* const kNames[8] = {
        "STATUS", "MAP", "ENEMY LIFE", "COUNTER", "STAGE TIME", "TUTORIAL", "DEFAULT", "EXIT"};
    for (int i = 0; i < 8; ++i) {
      s_GameEntries[i * 2] = static_cast<uint32_t>(i);
      s_GameEntries[i * 2 + 1] = cl_ptr32_encode(kNames[i]);
    }
    s_GameHdr[0] = cl_ptr32_encode(s_GameEntries);
  }
  uint16_t& phase = *reinterpret_cast<uint16_t*>(state + 0x12);
  uint16_t& cur = *reinterpret_cast<uint16_t*>(state + 0x14);
  uint8_t* cfg = reinterpret_cast<uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_GameConfig, 0x00ad0410));
  const uint32_t rep = CL_GLOBAL_PTR(uint32_t, g_PadBtnRepeatArr, 0x00ad9cf0)[0];
  const uint32_t trig = CL_GLOBAL_PTR(uint32_t, g_PadBtnTrigArr, 0x00ad9cf8)[0];
  if (phase == 0U) {
    CL_FillUnk675464(1U);
    CL_Msg_PreloadIdRange0041b470(0x3ed, 0x3f4);
    uint32_t* f64 = CL_GLOBAL_PTR(uint32_t, g_Unk00675464, 0x00675464);
    f64[6] = 0U; // 0x0067547c
    f64[7] = 0U; // 0x00675480
    CL_Hud_ClearPosPair(reinterpret_cast<uint8_t*>(s_GameHdr));
    phase = 2U;
  } else if (phase == 3U) {
    CL_Option_DrawGamePage0041de40(state, s_GameHdr, static_cast<int32_t>(cur), 0);
    CL_Hud_StepState0041bce0(state, s_GameHdr);
    return;
  } else if (phase != 2U) {
    return;
  }
  CL_GLOBAL_VAR(uint8_t, g_MsgBoxAlpha, 0x00671858) = 6U;
  reinterpret_cast<uint8_t*>(
      CL_GLOBAL_PTR(uint32_t, g_MsgWinWork, 0x006717e8))[0x70] = 6U;
  const int32_t cnt = CL_Option_DrawGamePage0041de40(state, s_GameHdr, static_cast<int32_t>(cur), 1);
  cur = static_cast<uint16_t>(CL_Menu_MouseSelect(static_cast<int32_t>(cur), 0));
  if ((rep & 0x1000U) != 0U) {
    int32_t nxt = static_cast<int32_t>(cur) - 1;
    if (nxt < 0) nxt = cnt - 1;
    cur = static_cast<uint16_t>(nxt);
    CL_Sound_PlaySe(0x300, -1, -1, -1);
  }
  if ((rep & 0x4000U) != 0U) {
    ++cur;
    if (static_cast<int32_t>(cur) >= cnt) cur = 0U;
    CL_Sound_PlaySe(0x300, -1, -1, -1);
  }
  if (cur < 6U) {
    if (cur == 1U) {
      cfg[0x10 + cur] = static_cast<uint8_t>(CL_KeyConfig_StepCursorSelection(static_cast<int32_t>(cfg[0x11]), 3));
    } else {
      cfg[0x10 + cur] = static_cast<uint8_t>(CL_KeyConfig_StepCursorSelection(static_cast<int32_t>(cfg[0x10 + cur]), 2));
    }
  }
  if ((trig & 0x880U) != 0U) {
    if (cur == 6U) {
      CL_Sound_PlaySe(0x400, -1, -1, -1);
      cfg[0x10] = 0U; cfg[0x11] = 0U; cfg[0x12] = 1U; cfg[0x13] = 0U; cfg[0x14] = 1U; cfg[0x15] = 0U;
      CL_Input_SetFlag00674342();
    } else if (cur == 7U) {
      CL_Sound_PlaySe(0x400, -1, -1, -1);
      phase = 3U;
    }
  } else if ((trig & 0x20U) != 0U) {
    phase = 3U;
    CL_Sound_PlaySe(0x500, -1, -1, -1);
  }
}

// 0x00420c10 FUN_00420c10 (CL_Input_ReinitGamepad00420c10)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Input_ReinitGamepad00420c10(void) {
#if defined(CL_VITA)
  CL_GLOBAL_VAR(uint32_t, g_UdConfDevType_005b5970, 0x005b5970) = 3U;
  return;
#else
  uint8_t* mgr = reinterpret_cast<uint8_t*>(CL_GLOBAL_VAR(uintptr_t, g_InputManager, 0x00630bc8));
  if (mgr == nullptr) {
    CL_GLOBAL_VAR(uint32_t, g_UdConfDevType_005b5970, 0x005b5970) = 1U;
    return;
  }
  uint8_t* joy_slot = mgr + 0x18;
  if (joy_slot != nullptr) { /* 0x420c19: test %esi,%esi; je 0x420c3b */
    uint32_t dev_tok = 0U;
    std::memcpy(&dev_tok, joy_slot, 4U);
    // 0x420c1f: test %eax, %eax; je 0x420c3b
    if (dev_tok != 0U) {
      void* dev = cl_ptr32_decode<void>(dev_tok);
      void** vt = *reinterpret_cast<void***>(dev);
      typedef uint32_t (CL_STDCALL *PFN_Com0)(void*);
      reinterpret_cast<PFN_Com0>(vt[0x20 / 4])(dev);
      std::memcpy(&dev_tok, joy_slot, 4U);
      // 0x420c2b: test %eax, %eax; je 0x420c3b
      if (dev_tok != 0U) {
        void* dev2 = cl_ptr32_decode<void>(dev_tok);
        void** vt2 = *reinterpret_cast<void***>(dev2);
        reinterpret_cast<PFN_Com0>(vt2[0x08 / 4])(dev2);
        uint32_t z = 0U;
        std::memcpy(joy_slot, &z, 4U);
      }
    }
  }
  uint8_t* mgr2 = reinterpret_cast<uint8_t*>(CL_GLOBAL_VAR(uintptr_t, g_InputManager, 0x00630bc8));
  const uint8_t ok = static_cast<uint8_t>(CL_InputMgr_InitJoystick(mgr2));
  if (ok == 1U) {
    uint8_t* mgr3 = reinterpret_cast<uint8_t*>(CL_GLOBAL_VAR(uintptr_t, g_InputManager, 0x00630bc8));
    uint8_t* js = mgr3 + 0x18;
    if (js != nullptr) { /* 0x420c58: test %eax,%eax; je 0x420c83 */
      uint32_t dev_tok = 0U;
      std::memcpy(&dev_tok, js, 4U);
      // 0x420c5c: cmpl $0, (%eax); je 0x420c83
      if (dev_tok != 0U) {
        CL_GLOBAL_VAR(uint32_t, g_UdConfDevType_005b5970, 0x005b5970) = 2U;
        int32_t pov_cnt = 0;
        std::memcpy(&pov_cnt, js + 8, 4U);
        if (pov_cnt >= 1) {
          CL_GLOBAL_VAR(uint32_t, g_UdConfDevType_005b5970, 0x005b5970) = 3U;
        }
      }
    }
  } else {
    CL_GLOBAL_VAR(uint32_t, g_UdConfDevType_005b5970, 0x005b5970) = 1U;
  }
#endif
}

// 0x0041e210 FUN_0041e210 (CL_Option_TickControlPage0041e210)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Option_TickControlPage0041e210(uint8_t* state) {
  static const int32_t kCtrlMsgs_005b9d18[6] = {1069, 1071, 1072, 1073, 1074, -1};
  static uint32_t s_CtrlEntries[10] = {};
  static uint32_t s_CtrlHdr[4] = {0U, 5U, 0x80U, 1U};
  if (s_CtrlHdr[0] == 0U) {
    static const char* const kNames[5] = {
        "BUTTON TYPE", "CAMERA Direction", "CAMERA Release", "DEFAULT", "EXIT"};
    for (int i = 0; i < 5; ++i) {
      s_CtrlEntries[i * 2] = static_cast<uint32_t>(i);
      s_CtrlEntries[i * 2 + 1] = cl_ptr32_encode(kNames[i]);
    }
    s_CtrlHdr[0] = cl_ptr32_encode(s_CtrlEntries);
  }
  uint16_t& phase = *reinterpret_cast<uint16_t*>(state + 0x12);
  uint16_t& cur = *reinterpret_cast<uint16_t*>(state + 0x14);
  uint8_t* cfg = reinterpret_cast<uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_GameConfig, 0x00ad0410));
  const uint32_t rep = CL_GLOBAL_PTR(uint32_t, g_PadBtnRepeatArr, 0x00ad9cf0)[0];
  const uint32_t trig = CL_GLOBAL_PTR(uint32_t, g_PadBtnTrigArr, 0x00ad9cf8)[0];

  switch (phase) {
    case 0U: {
      CL_EnsureUdConfTablesInit();
#if defined(CL_VITA)
      if (cfg[0x19] < 2U || cfg[0x19] > 3U) {
        cfg[0x19] = 3U;
      }
#endif
      CL_FillUnk675464(1U);
      CL_Msg_PreloadIdList00405a40(kCtrlMsgs_005b9d18);
      uint32_t* f64 = CL_GLOBAL_PTR(uint32_t, g_Unk00675464, 0x00675464);
      f64[3] = 0U; // 0x00675470
      f64[4] = 0U; // 0x00675474
      CL_Option_OpenMsgIfModeChanged(0);
      CL_Hud_ClearPosPair(reinterpret_cast<uint8_t*>(s_CtrlHdr));
      phase = 1U;
      /* fallthrough */
    }
    case 1U: {
      CL_GLOBAL_VAR(uint8_t, g_MsgBoxAlpha, 0x00671858) = 6U;
      reinterpret_cast<uint8_t*>(
          CL_GLOBAL_PTR(uint32_t, g_MsgWinWork, 0x006717e8))[0x70] = 6U;
      const int32_t cnt = CL_Option_DrawControllerPage0041e4f0(state, s_CtrlHdr, static_cast<int32_t>(cur), 1);
      cur = static_cast<uint16_t>(CL_Menu_MouseSelect(static_cast<int32_t>(cur), 0));
      if ((rep & 0x1000U) != 0U) {
        int32_t nxt = static_cast<int32_t>(cur) - 1;
        if (nxt < 0) nxt = cnt - 1;
        cur = static_cast<uint16_t>(nxt);
        CL_Sound_PlaySe(0x300, -1, -1, -1);
      }
      if ((rep & 0x4000U) != 0U) {
        ++cur;
        if (static_cast<int32_t>(cur) >= cnt) cur = 0U;
        CL_Sound_PlaySe(0x300, -1, -1, -1);
      }
      const int32_t idx = (cur == 1U) ? 2 : ((cur == 2U) ? 3 : 0);
      if (cur < 4U && cur != 0U) {
        cfg[0x19 + idx] = static_cast<uint8_t>(
            CL_KeyConfig_StepCursorSelection(static_cast<int32_t>(cfg[0x19 + idx]), 2));
      }
      if ((trig & 0x880U) != 0U) {
        if (cur == 0U) {
          CL_Sound_PlaySe(0x400, -1, -1, -1);
          CL_Msg_SetId(-1);
          CL_Option_OpenMsgIfModeChanged(static_cast<int32_t>(cfg[0x19]) + 1);
          CL_Obj_SetState2(s_CtrlHdr);
          phase = 2U;
        } else if (cur == 3U) {
          CL_EnsureUdConfTablesInit();
#if defined(CL_VITA)
          const uint8_t def_preset = 3U; // GAMEPAD 2 (dual-stick Vita default)
#else
          const uint8_t def_preset = 0U; // KEYBOARD 1 (PC default)
#endif
          std::memcpy(CL_GLOBAL_PTR(uint8_t, g_UdConfActive, 0x005b70c8),
                      CL_GLOBAL_PTR(uint8_t, g_UdConfPresets, 0x005b5ac8) + static_cast<size_t>(def_preset) * 0x580U,
                      0x160U * 4U);
          cfg[0x19] = def_preset;
          CL_GLOBAL_VAR(uint8_t, g_UdConfGamepadFlag, 0x006754ae) = 0U;
          CL_ApplyInputBindings(CL_GLOBAL_PTR(uint8_t, g_UdConfActive, 0x005b70c8));
          CL_InputMgr_PollDevices(reinterpret_cast<void*>(CL_GLOBAL_VAR(uintptr_t, g_InputManager, 0x00630bc8)));
          CL_Sound_PlaySe(0x400, -1, -1, -1);
          cfg[0x19] = def_preset; cfg[0x1a] = 0U; cfg[0x1b] = 1U; cfg[0x1c] = 1U;
          CL_Input_SetFlag00674342();
        } else if (cur == 4U) {
          CL_Sound_PlaySe(0x400, -1, -1, -1);
          phase = 4U;
        }
      } else if ((trig & 0x20U) != 0U) {
        phase = 4U;
        CL_Sound_PlaySe(0x500, -1, -1, -1);
      }
      break;
    }
    case 2U: {
      CL_GLOBAL_VAR(uint32_t, g_KeyCfgPrevPreset_006741e0, 0x006741e0) = static_cast<uint32_t>(cfg[0x19]);
      CL_Option_DrawControllerPage0041e4f0(state, s_CtrlHdr, static_cast<int32_t>(cur), 0);
      if (CL_Obj_IsState4(s_CtrlHdr) != 0U) {
        phase = 3U;
      }
      CL_GLOBAL_VAR(uint8_t, g_KeyCfgPrevCustom_006754af, 0x006754af) =
          CL_GLOBAL_VAR(uint8_t, g_UdConfGamepadFlag, 0x006754ae);
      CL_Input_ReinitGamepad00420c10();
      break;
    }
    case 3U:
      CL_KeyConfig_TickAndDraw0041fcf0(
          state, static_cast<uint8_t>(CL_GLOBAL_VAR(uint32_t, g_KeyCfgPrevPreset_006741e0, 0x006741e0)));
      break;
    case 4U:
      CL_GLOBAL_VAR(uint32_t, g_PadInitZeroA, 0x00630dec) = 0U;
      CL_NoOp_00405ba0();
      CL_Option_DrawControllerPage0041e4f0(state, s_CtrlHdr, static_cast<int32_t>(cur), 0);
      CL_Hud_StepState0041bce0(state, s_CtrlHdr);
      break;
    default:
      break;
  }
}

// 0x00404d50 FUN_00404d50 (CL_Option_TickGraphicsPage00404d50)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Option_TickGraphicsPage00404d50(uint8_t* state) {
  static const int32_t kGfxMsgs_005a7a60[8] = {1531, 1532, 1529, 1528, 1530, 1011, 1012, -1};
  static uint32_t s_GfxEntries[14] = {};
  static int32_t s_GfxHdr[4] = {0, 7, 0x80, 1};
  if (s_GfxHdr[0] == 0) {
    static const char* const kNames[7] = {
        "CharacterQuality", "Lighting Model", "Effect", "Shadow", "Focus Blur", "DEFAULT", "EXIT"};
    for (int i = 0; i < 7; ++i) {
      s_GfxEntries[i * 2] = static_cast<uint32_t>(i);
      s_GfxEntries[i * 2 + 1] = cl_ptr32_encode(kNames[i]);
    }
    s_GfxHdr[0] = static_cast<int32_t>(cl_ptr32_encode(s_GfxEntries));
  }
  // 0x00404e61..0x00404ea0: five 32-byte rows; this input path reads only +4/+8/+c.
  // Keep original +0 label VAs as inert data; drawing uses separately relocated rows.
  static const uint32_t kGfxRows_005a79c0[5][8] = {
      {0x005a61ccU, 2U, 4U, 2U, 0U, 0U, 0U, 0U},
      {0x005a61ccU, 2U, 6U, 2U, 0U, 0U, 0U, 0U},
      {0x005a61b8U, 2U, 2U, 1U, 0U, 0U, 0U, 0U},
      {0x005a61c0U, 3U, 1U, 2U, 1U, 0U, 0U, 0U},
      {0x005a61b8U, 2U, 3U, 1U, 0U, 0U, 0U, 0U},
  };
  uint16_t& phase = *reinterpret_cast<uint16_t*>(state + 0x12);
  uint16_t& cur = *reinterpret_cast<uint16_t*>(state + 0x14);
  uint8_t* cfg = reinterpret_cast<uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_GameConfig, 0x00ad0410));
  const uint32_t rep = CL_GLOBAL_PTR(uint32_t, g_PadBtnRepeatArr, 0x00ad9cf0)[0];
  const uint32_t trig = CL_GLOBAL_PTR(uint32_t, g_PadBtnTrigArr, 0x00ad9cf8)[0];
  if (phase == 0U) {
    CL_FillUnk675464(1U);
    CL_Msg_PreloadIdList00405a40(kGfxMsgs_005a7a60);
    uint32_t* f64 = CL_GLOBAL_PTR(uint32_t, g_Unk00675464, 0x00675464);
    f64[5] = 0U; // 0x00675478
    f64[6] = 0U; // 0x0067547c
    CL_Hud_ClearPosPair(reinterpret_cast<uint8_t*>(s_GfxHdr));
    phase = 1U;
  } else if (phase == 2U) {
    CL_D3D_LoadOptionsAndClampCaps00405080();
    CL_Option_DrawGraphicsPage004051c0(0U, s_GfxHdr, static_cast<int32_t>(cur), 0);
    CL_Hud_StepState0041bce0(state, s_GfxHdr);
    return;
  } else if (phase != 1U) {
    return;
  }
  CL_D3D_LoadOptionsAndClampCaps00405080();
  CL_GLOBAL_VAR(uint8_t, g_MsgBoxAlpha, 0x00671858) = 6U;
  reinterpret_cast<uint8_t*>(
      CL_GLOBAL_PTR(uint32_t, g_MsgWinWork, 0x006717e8))[0x70] = 6U;
  const int32_t cnt = CL_Option_DrawGraphicsPage004051c0(0U, s_GfxHdr, static_cast<int32_t>(cur), 1);
  cur = static_cast<uint16_t>(CL_Menu_MouseSelect(static_cast<int32_t>(cur), 0));
  if ((rep & 0x1000U) != 0U) {
    int32_t nxt = static_cast<int32_t>(cur) - 1;
    if (nxt < 0) nxt = cnt - 1;
    cur = static_cast<uint16_t>(nxt);
    CL_Sound_PlaySe(0x300, -1, -1, -1);
  }
  if ((rep & 0x4000U) != 0U) {
    ++cur;
    if (static_cast<int32_t>(cur) >= cnt) cur = 0U;
    CL_Sound_PlaySe(0x300, -1, -1, -1);
  }
  if (cur < 5U) {
    const uint32_t* row = kGfxRows_005a79c0[cur];
    const int32_t idx = CL_Unk00404f30(row);
    const uint32_t cap = CL_D3D_QueryCapByIndex00405170(static_cast<uint32_t>(cur));
    const int32_t next_i = CL_Hud_StepOptionCursor00404f70(
        idx, static_cast<int32_t>(row[1]), reinterpret_cast<const uint8_t*>(row), static_cast<int32_t>(cap));
    cfg[0x22 + row[2]] = static_cast<uint8_t>(row[3 + next_i]);
  }
  if ((trig & 0x880U) != 0U) {
    if (cur == 5U) {
      CL_Sound_PlaySe(0x400, -1, -1, -1);
      CL_DisplayConfig_SetDefaults();
      CL_D3D_LoadOptionsAndClampCaps00405080();
    } else if (cur == 6U) {
      CL_Sound_PlaySe(0x400, -1, -1, -1);
      phase = 2U;
    }
  } else if ((trig & 0x20U) != 0U) {
    phase = 2U;
    CL_Sound_PlaySe(0x500, -1, -1, -1);
  }
}

// 0x0041f910 FUN_0041f910 (CL_Option_TickCaptionPage0041f910)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Option_TickCaptionPage0041f910(uint8_t* state) {
  static uint32_t s_CapEntries[6] = {};
  static uint32_t s_CapHdr[4] = {0U, 3U, 0x80U, 1U};
  if (s_CapHdr[0] == 0U) {
    static const char* const kNames[3] = {"CAPTION", "DEFAULT", "EXIT"};
    for (int i = 0; i < 3; ++i) {
      s_CapEntries[i * 2] = static_cast<uint32_t>(i);
      s_CapEntries[i * 2 + 1] = cl_ptr32_encode(kNames[i]);
    }
    s_CapHdr[0] = cl_ptr32_encode(s_CapEntries);
  }
  uint16_t& phase = *reinterpret_cast<uint16_t*>(state + 0x12);
  uint16_t& cur = *reinterpret_cast<uint16_t*>(state + 0x14);
  uint8_t* cfg = reinterpret_cast<uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_GameConfig, 0x00ad0410));
  const uint32_t rep = CL_GLOBAL_PTR(uint32_t, g_PadBtnRepeatArr, 0x00ad9cf0)[0];
  const uint32_t trig = CL_GLOBAL_PTR(uint32_t, g_PadBtnTrigArr, 0x00ad9cf8)[0];
  if (phase == 0U) {
    if (cfg[0x18] != 0U) cfg[0x18] = 1U;
    CL_FillUnk675464(1U);
    CL_Msg_PreloadIdRange0041b470(0x40d, 0x411);
    uint32_t* f64 = CL_GLOBAL_PTR(uint32_t, g_Unk00675464, 0x00675464);
    f64[1] = 0U; // 0x00675468
    f64[2] = 0U; // 0x0067546c
    CL_Hud_ClearPosPair(reinterpret_cast<uint8_t*>(s_CapHdr));
    phase = 2U;
  } else if (phase == 3U) {
    CL_Option_DrawVibrationPage0041faf0(state, s_CapHdr, static_cast<int32_t>(cur), 0);
    CL_Hud_StepState0041bce0(state, s_CapHdr);
    if (cfg[0x18] != 0U) cfg[0x18] = 2U;
    return;
  } else if (phase != 2U) {
    return;
  }
  CL_GLOBAL_VAR(uint8_t, g_MsgBoxAlpha, 0x00671858) = 6U;
  reinterpret_cast<uint8_t*>(
      CL_GLOBAL_PTR(uint32_t, g_MsgWinWork, 0x006717e8))[0x70] = 6U;
  const int32_t cnt = CL_Option_DrawVibrationPage0041faf0(state, s_CapHdr, static_cast<int32_t>(cur), 1);
  cur = static_cast<uint16_t>(CL_Menu_MouseSelect(static_cast<int32_t>(cur), 0));
  if ((rep & 0x1000U) != 0U) {
    int32_t nxt = static_cast<int32_t>(cur) - 1;
    if (nxt < 0) nxt = cnt - 1;
    cur = static_cast<uint16_t>(nxt);
    CL_Sound_PlaySe(0x300, -1, -1, -1);
  }
  if ((rep & 0x4000U) != 0U) {
    ++cur;
    if (static_cast<int32_t>(cur) >= cnt) cur = 0U;
    CL_Sound_PlaySe(0x300, -1, -1, -1);
  }
  if (cur < 1U) {
    cfg[0x18 + cur] = static_cast<uint8_t>(CL_KeyConfig_StepCursorSelection(static_cast<int32_t>(cfg[0x18 + cur]), 2));
  }
  if ((trig & 0x880U) != 0U) {
    if (cur == 1U) {
      CL_Sound_PlaySe(0x400, -1, -1, -1);
      cfg[0x18] = 0U;
    } else if (cur == 2U) {
      CL_Sound_PlaySe(0x400, -1, -1, -1);
      phase = 3U;
    }
  } else if ((trig & 0x20U) != 0U) {
    phase = 3U;
    CL_Sound_PlaySe(0x500, -1, -1, -1);
  }
}

// 0x0041f550 FUN_0041f550 (CL_Option_Tick)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_Option_Tick(void) {
  static const int32_t kMainMsgs_005a6198[8] = { 989, 990, 991, 992, 993, 1527, 994, -1 };
#if defined(CL_VITA)
  static uint32_t s_MenuEntryNormal[16] = {};
  static uint32_t s_MenuEntryAlt[12] = {};
  if (s_MenuEntryNormal[1] == 0U) {
    static const struct { uint32_t id; const char* lbl; } kNorm[8] = {
        {0U, "GAME"}, {1U, "MOVIE"}, {2U, "CONTROL"}, {3U, "SOUND"},
        {4U, "SCREEN"}, {5U, "GRAPHIC"}, {7U, "TRAINER"}, {6U, "EXIT"}};
    static const struct { uint32_t id; const char* lbl; } kAlt[6] = {
        {0U, "GAME"}, {2U, "CONTROL"}, {3U, "SOUND"}, {4U, "SCREEN"},
        {7U, "TRAINER"}, {6U, "EXIT"}};
    for (int i = 0; i < 8; ++i) {
      s_MenuEntryNormal[i * 2] = kNorm[i].id;
      s_MenuEntryNormal[i * 2 + 1] = cl_ptr32_encode(kNorm[i].lbl);
    }
    for (int i = 0; i < 6; ++i) {
      s_MenuEntryAlt[i * 2] = kAlt[i].id;
      s_MenuEntryAlt[i * 2 + 1] = cl_ptr32_encode(kAlt[i].lbl);
    }
  }
#else
  static uint32_t s_MenuEntryNormal[14] = {};
  static uint32_t s_MenuEntryAlt[10] = {};
  if (s_MenuEntryNormal[1] == 0U) {
    static const struct { uint32_t id; const char* lbl; } kNorm[7] = {
        {0U, "GAME"}, {1U, "MOVIE"}, {2U, "CONTROL"}, {3U, "SOUND"}, {4U, "SCREEN"}, {5U, "GRAPHIC"}, {6U, "EXIT"}};
    static const struct { uint32_t id; const char* lbl; } kAlt[5] = {
        {0U, "GAME"}, {2U, "CONTROL"}, {3U, "SOUND"}, {4U, "SCREEN"}, {6U, "EXIT"}};
    for (int i = 0; i < 7; ++i) {
      s_MenuEntryNormal[i * 2] = kNorm[i].id;
      s_MenuEntryNormal[i * 2 + 1] = cl_ptr32_encode(kNorm[i].lbl);
    }
    for (int i = 0; i < 5; ++i) {
      s_MenuEntryAlt[i * 2] = kAlt[i].id;
      s_MenuEntryAlt[i * 2 + 1] = cl_ptr32_encode(kAlt[i].lbl);
    }
  }
#endif
  uint32_t* hdr_norm = CL_GLOBAL_PTR(uint32_t, g_OptMenuHdrNormal_005b9ed8, 0x005b9ed8);
  uint32_t* hdr_alt  = CL_GLOBAL_PTR(uint32_t, g_OptMenuHdrAlt_005b9ee8, 0x005b9ee8);
  hdr_norm[0] = cl_ptr32_encode(s_MenuEntryNormal);
  hdr_alt[0]  = cl_ptr32_encode(s_MenuEntryAlt);
#if defined(CL_VITA)
  hdr_norm[1] = 8U;
  hdr_alt[1]  = 6U;
#endif

  const uint32_t msg_flags = CL_GLOBAL_PTR(uint32_t, g_MsgWinWork, 0x006717e8)[0];
  uint32_t* menu_hdr = ((msg_flags & 2U) != 0U) ? hdr_alt : hdr_norm;
  uint32_t* page_tbl = CL_GLOBAL_PTR(uint32_t, g_OptPageTable_005b9efc, 0x005b9efc);
  if (page_tbl[0] == 0U) {
    page_tbl[0] = cl_ptr32_encode(reinterpret_cast<const void*>(&CL_Option_TickGamePage0041db80));
    page_tbl[1] = cl_ptr32_encode(reinterpret_cast<const void*>(&CL_Option_TickLanguageConfig0041df20));
    page_tbl[2] = cl_ptr32_encode(reinterpret_cast<const void*>(&CL_Option_TickControlPage0041e210));
    page_tbl[3] = cl_ptr32_encode(reinterpret_cast<const void*>(&CL_Option_TickSoundPage0041e670));
    page_tbl[4] = cl_ptr32_encode(reinterpret_cast<const void*>(&CL_Option_TickDisplayPage00405420));
    page_tbl[5] = cl_ptr32_encode(reinterpret_cast<const void*>(&CL_Option_TickGraphicsPage00404d50));
  }
  page_tbl[1] = cl_ptr32_encode(reinterpret_cast<const void*>(&CL_Option_TickCaptionPage0041f910)); // 0x41f56e: movl $0x41f910, 0x5b9f00

  uint32_t* opt_state = CL_GLOBAL_PTR(uint32_t, g_OptPageState_00674328, 0x00674328);
  uint8_t* opt_bytes = reinterpret_cast<uint8_t*>(opt_state);
  // 0x00674328 is a contiguous struct in the original EXE:
  // +0x0e (0x00674336) stage, +0x10 (0x00674338) cursor (lo16) / sub_phase (hi16),
  // +0x14 (0x0067433c) sub_cur, +0x16 (0x0067433e) sub_16, +0x18 (0x00674340) step_state.
  uint8_t& stage = opt_bytes[0x0e];
  uint32_t& cursor = *reinterpret_cast<uint32_t*>(opt_bytes + 0x10);
  const uint32_t rep = CL_GLOBAL_PTR(uint32_t, g_PadBtnRepeatArr, 0x00ad9cf0)[0];
  const uint32_t trig = CL_GLOBAL_PTR(uint32_t, g_PadBtnTrigArr, 0x00ad9cf8)[0];

  switch (stage) {
    case 0U:
      CL_Option_OpenMsgIfModeChanged(0);
      CL_FillUnk675464(0U);
      CL_Msg_PreloadIdList00405a40(kMainMsgs_005a6198);
      CL_Hud_ClearPosPair(reinterpret_cast<uint8_t*>(menu_hdr));
#if defined(CL_VITA)
      if ((cursor & 0xffffU) >= menu_hdr[1]) {
        cursor &= 0xffff0000U;
      }
#endif
      stage = 2U;
      CL_KeyConfig_LoadButtonTex();
      /* fallthrough */
    case 1U:
      CL_Option_DrawMainPage0041fb90(opt_state, menu_hdr, static_cast<int32_t>(cursor & 0xffffU), 0);
      CL_GsBlend_Set0x44();
      return 1;
    case 2U: {
      CL_GLOBAL_VAR(uint8_t, g_MsgBoxAlpha, 0x00671858) = 1U;
      reinterpret_cast<uint8_t*>(
          CL_GLOBAL_PTR(uint32_t, g_MsgWinWork, 0x006717e8))[0x70] = 1U;
      const int32_t cnt = CL_Option_DrawMainPage0041fb90(opt_state, menu_hdr, static_cast<int32_t>(cursor & 0xffffU), 1);
      uint16_t sel = static_cast<uint16_t>(CL_Menu_MouseSelect(static_cast<int32_t>(cursor & 0xffffU), 1));
      cursor = (cursor & 0xffff0000U) | sel;
      if ((rep & 0xa000U) != 0U) {
        int32_t& m = CL_GLOBAL_VAR(int32_t, g_Unk00675460, 0x00675460);
        m = (m + 1) % 5;
      }
      if ((rep & 0x1000U) != 0U) {
        int32_t next = static_cast<int32_t>(sel) - 1;
        if (next < 0) next = cnt - 1;
        sel = static_cast<uint16_t>(next);
        cursor = (cursor & 0xffff0000U) | sel;
        CL_Sound_PlaySe(0x300, -1, -1, -1);
      }
      if ((rep & 0x4000U) != 0U) {
        sel = static_cast<uint16_t>(sel + 1U);
        if (cnt <= static_cast<int32_t>(sel)) sel = 0U;
        cursor = (cursor & 0xffff0000U) | sel;
        CL_Sound_PlaySe(0x300, -1, -1, -1);
      }
      if ((trig & 0x880U) != 0U) {
#if defined(CL_VITA)
        {
          const uint32_t* vita_items = cl_ptr32_decode<const uint32_t>(menu_hdr[0]);
          if (vita_items[(cursor & 0xffffU) * 2U] == 7U) {
            CL_Sound_PlaySe(0x400, -1, -1, -1);
            cl_plat_trainer_open();
            CL_GsBlend_Set0x44();
            return 1;
          }
        }
#endif
        CL_Obj_SetState2(menu_hdr);
        cursor &= 0xffffU; // clears opt_bytes+0x12 (subpage phase)
        *reinterpret_cast<uint16_t*>(opt_bytes + 0x16) = 0U; // 0x0067433e
        *reinterpret_cast<uint16_t*>(opt_bytes + 0x14) = 0U; // 0x0067433c (subpage cursor)
        const uint32_t* items = cl_ptr32_decode<const uint32_t>(menu_hdr[0]);
        if (items[(cursor & 0xffffU) * 2U] != 6U) {
          CL_Sound_PlaySe(0x400, -1, -1, -1);
          stage = 3U;
          CL_GsBlend_Set0x44();
          return 1;
        }
        CL_Sound_PlaySe(0x400, -1, -1, -1);
        stage = 5U;
      } else if ((trig & 0x20U) != 0U) {
        CL_Sound_PlaySe(0x500, -1, -1, -1);
        CL_Obj_SetState2(menu_hdr);
        stage = 5U;
      }
      break;
    }
    case 3U:
      CL_Option_DrawMainPage0041fb90(opt_state, menu_hdr, static_cast<int32_t>(cursor & 0xffffU), 0);
      if (CL_Obj_IsState4(menu_hdr) != 0U) {
        stage = 4U;
        CL_GsBlend_Set0x44();
        return 1;
      }
      break;
    case 4U: {
      const uint32_t* items = cl_ptr32_decode<const uint32_t>(menu_hdr[0]);
      const uint32_t entry_id = items[(cursor & 0xffffU) * 2U];
      typedef void (CL_CDECL *PFN_OptPage)(uint8_t*);
      PFN_OptPage fn = reinterpret_cast<PFN_OptPage>(cl_ptr32_decode<void>(page_tbl[entry_id]));
      if (fn) fn(reinterpret_cast<uint8_t*>(opt_state));
      CL_GsBlend_Set0x44();
      return 1;
    }
    case 5U:
      stage = 7U;
      /* fallthrough */
    case 7U:
      CL_Option_DrawMainPage0041fb90(opt_state, menu_hdr, static_cast<int32_t>(cursor & 0xffffU), 1);
      if (CL_Obj_IsState4(menu_hdr) != 0U) {
        CL_Sprite00673f18_Unload();
        bool conf_changed = false;
        int32_t tmp_conf[352]{};
        uint8_t tmp_gp = 0U;
        if (CL_ReadUDConf2File("CL_UDCONF2.DAT", tmp_conf, &tmp_gp, nullptr) == 1U) {
          if (std::memcmp(tmp_conf, CL_GLOBAL_PTR(uint8_t, g_UdConfActive, 0x005b70c8), 0x160U * 4U) != 0 ||
              tmp_gp != CL_GLOBAL_VAR(uint8_t, g_UdConfGamepadFlag, 0x006754ae)) {
            conf_changed = true;
          }
        } else if (CL_GLOBAL_VAR(uint8_t, g_UdConfGamepadFlag, 0x006754ae) != 0U) {
          conf_changed = true;
        }
        const bool cfg_same = (std::memcmp(CL_GLOBAL_PTR(uint32_t, g_CfgSnap_00673f80, 0x00673f80),
                                           CL_GLOBAL_PTR(uint32_t, g_GameConfig, 0x00ad0410), 0x0cU * 4U) == 0);
        if (cfg_same && !conf_changed) { /* 0x41f872: cmp $0x1,%bl; je 0x41f888 */
          CL_GsBlend_Set0x44();
          return 0;
        }
        CL_McSaveCheck_ClearAll();
        stage = 6U;
        CL_GsBlend_Set0x44();
        return 1;
      }
      break;
    case 6U: {
      const int32_t r = static_cast<int32_t>(CL_McFlow_SaveConfig00429540());
      if (r == 0) {
        CL_GLOBAL_VAR(uint8_t, g_OptSaveDirty_005b9e70, 0x005b9e70) = 1U;
        if (CL_Config_IsChangedFromSnapshot() == 0U) {
          CL_GLOBAL_VAR(uint8_t, g_OptSaveDirty_005b9e70, 0x005b9e70) = 0U;
        }
        CL_Title_ApplyBootConfig();
        CL_GLOBAL_VAR(uint8_t, g_GameInitPresentFlag, 0x00673c2c) = 1U;
      }
      return r;
    }
    default:
      break;
  }
  CL_GsBlend_Set0x44();
  return 1;
}

// ============================================================================
// Plot / Stage Result / Unlock Card / Intermission (0x00423120..0x004243e0)
// ============================================================================

// 0x00424160 FUN_00424160 (CL_Stage_PlotStep)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Stage_PlotStep(int32_t plot_id) {
  static const char* const kPlotPaths[8] = {
    "TIM\\INTER\\OLD\\PLOT_02.TM2", "TIM\\INTER\\OLD\\PLOT_03.TM2",
    "TIM\\INTER\\OLD\\PLOT_04.TM2", "TIM\\INTER\\OLD\\PLOT_05.TM2",
    "TIM\\INTER\\OLD\\PLOT_06.TM2", "TIM\\INTER\\OLD\\PLOT_07.TM2",
    "TIM\\INTER\\OLD\\PLOT_08.TM2", "TIM\\INTER\\OLD\\PLOT_09.TM2"
  };
  uint8_t* mc = mc_u8();
  if (mc[0x0f] == 1U || mc[0] != 0U) {
    CL_GameMode_Advance();
    return;
  }
  int16_t* gm16 = gm_i16();
  uint32_t* trig = CL_GLOBAL_PTR(uint32_t, g_PadBtnTrigArr, 0x00ad9cf8);
  const uint8_t* cfg = reinterpret_cast<const uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_GameConfig, 0x00ad0410));
  switch (gm16[3]) {
    case 0:
      if (plot_id < 0 || plot_id >= 8) {
        CL_GameMode_Advance();
        return;
      }
      CL_Title_LoadSubSprite(kPlotPaths[plot_id]);
      CL_Bgm_PlayPlotTrack(plot_id, static_cast<int32_t>(cfg[0x17]));
      gm16[3] = 1;
      return;
    case 1:
      if (CL_Sound_CheckChannelNeg1() != 0) {
        CL_Bgm_StartPlotTrack();
        CL_Fade_StartIn(1);
        gm16[3] = 2;
        return;
      }
      break;
    case 2:
      CL_Title_DrawSubSprite();
      if (CL_ScreenFade_InStep4() != 0U) {
        gm16[3] = 3;
        gm16[6] = 0x708;
        return;
      }
      break;
    case 3: {
      CL_Title_DrawSubSprite();
      int32_t ready = 1;
      if (gm16[6] == 0) {
        ready = static_cast<int32_t>(CL_Sound_IsBgmReady());
      } else {
        gm16[6] = static_cast<int16_t>(gm16[6] - 1);
      }
      if (CL_Mouse_GetLeftClick() != 0U) {
        CL_Mouse_ClearClicks();
        trig[0] |= 0x880U;
      }
      if ((trig[0] & 0x880U) != 0U || ready == 0) {
        CL_Sound_MuteSlot120();
        CL_Fade_StartOut(1);
        gm16[3] = 4;
        return;
      }
      break;
    }
    case 4:
      CL_Title_DrawSubSprite();
      if (CL_ScreenFade_RunOutFrame() != 0U) {
        gm16[3] = 5;
        return;
      }
      break;
    case 5:
      CL_Bgm_Stop();
      CL_Bgm_RestoreMasterVol();
      CL_GameMode_Advance();
      return;
  }
}

// 0x00423120 FUN_00423120 (CL_Stage_UnlockCardStep)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Stage_UnlockCardStep(int32_t card_id) {
  static const char* const kSpecialPaths[15] = {
    "TIM\\special\\SP_M00.tm2", "TIM\\special\\SP_M01.tm2", "TIM\\special\\SP_M02.tm2",
    "TIM\\special\\SP_M03.tm2", "TIM\\special\\SP_M04.tm2", "TIM\\special\\SP_M05.tm2",
    "TIM\\special\\SP_M06.tm2", "TIM\\special\\SP_M07.tm2", "TIM\\special\\SP_M08.tm2",
    "TIM\\special\\SP_M09.tm2", "TIM\\special\\SP_M10.tm2", "TIM\\special\\SP_M11.tm2",
    "TIM\\special\\SP_M12.tm2", "TIM\\special\\SP_M13.tm2", "TIM\\special\\SP_M14.tm2"
  };
  uint8_t* mc = mc_u8();
  if (mc[0] == 0U && (card_id == 0xb || card_id == 0xd || mc[0x0f] != 1U)) {
    int16_t* gm16 = gm_i16();
    uint32_t* trig = CL_GLOBAL_PTR(uint32_t, g_PadBtnTrigArr, 0x00ad9cf8);
    switch (gm16[4]) {
      case 0:
        if (card_id < 0 || card_id >= 15) {
          CL_GameMode_Advance();
          return;
        }
        gm16[7] = static_cast<int16_t>(card_id);
        CL_Title_LoadSubSprite(kSpecialPaths[gm16[7]]);
        CL_Msg_InitCache();
        if (card_id == 3) {
          CL_Bgm_PlayStageTrack(static_cast<int32_t>(gm16[1]));
          gm16[4] = 1;
          return;
        }
        CL_Fade_StartIn(1);
        gm16[4] = 2;
        [[fallthrough]];
      case 2:
        CL_Stage_DrawResultHintMsg(static_cast<int32_t>(gm16[7]));
        if (CL_ScreenFade_InStep4() != 0U) {
          gm16[4] = 3;
          return;
        }
        break;
      case 1:
        if (CL_Sound_CheckChannelNeg1() != 0) {
          CL_Bgm_SelectCalmOrBattleStreams(0);
          CL_Fade_StartIn(1);
          gm16[4] = 2;
          CL_Stage_DrawResultHintMsg(static_cast<int32_t>(gm16[7]));
          CL_ScreenFade_InStep4();
          return;
        }
        break;
      case 3:
        CL_Stage_DrawResultHintMsg(static_cast<int32_t>(gm16[7]));
        if (CL_Mouse_GetLeftClick() != 0U) {
          CL_Mouse_ClearClicks();
          trig[0] |= 0x880U;
        }
        if ((trig[0] & 0x880U) != 0U) {
          CL_Fade_StartOut(1);
          gm16[4] = 4;
          if (card_id == 3) {
            CL_Bgm_FadeOutThunk(300);
            return;
          }
        }
        break;
      case 4:
        CL_Stage_DrawResultHintMsg(static_cast<int32_t>(gm16[7]));
        if (CL_ScreenFade_RunOutFrame() != 0U) {
          gm16[4] = 5;
          return;
        }
        break;
      case 5:
        CL_GameMode_Advance();
        return;
    }
  } else {
    CL_GameMode_Advance();
  }
}

// 0x00423f80 FUN_00423f80 (CL_Stage_BonusUnlockPrompt)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Stage_BonusUnlockPrompt(void) {
  uint8_t* mc = mc_u8();
  if (mc[0x0f] == 1U) {
    CL_GameMode_Advance();
    return;
  }
  uint8_t* unlock = reinterpret_cast<uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_StageUnlockSlot, 0x00afd8c0));
  if (mc[0x09] == 0U || rd_u32(unlock, 0x2cU) == 0U) {
    CL_GameMode_Advance();
    return;
  }
  int16_t* gm16 = gm_i16();
  switch (gm16[4]) {
    case 0:
      CL_Title_LoadSubSprite("TIM\\special\\SP_M02.tm2");
      CL_Fade_StartIn(1);
      CL_Msg_InitCache();
      CL_Title_OpenMcSavePrompt();
      gm16[4] = 1;
      [[fallthrough]];
    case 1:
      CL_Stage_DrawResultHintMsg(2);
      if (CL_ScreenFade_InStep4() != 0U) {
        gm16[4] = 2;
      }
      break;
    case 2: {
      CL_Stage_DrawResultHintMsg(2);
      const int32_t yn = CL_McYesNo_Tick();
      if (yn != 0) {
        if (yn == 1) {
          mc[0x09] = 0U;
          unlock[0x33] = 4U;
        } else if (yn != 2) {
          return;
        }
        CL_Fade_StartOut(1);
        gm16[4] = 3;
        return;
      }
      break;
    }
    case 3:
      CL_Stage_DrawResultHintMsg(2);
      if (CL_ScreenFade_RunOutFrame() != 0U) {
        gm16[4] = 4;
        return;
      }
      break;
    case 4:
      CL_GameMode_Advance();
      return;
  }
}

extern "C" {
void CL_CDECL CL_StageResult_LoadBgSprite(void);
void CL_CDECL CL_ItemIcon_Unload(void);
void CL_CDECL CL_ItemIcon_Draw(int32_t item_id);
void CL_CDECL CL_Stage_BuildResultSummary004235c0(void);
}

// 0x004232e0 FUN_004232e0 (CL_Stage_ResultStep)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Stage_ResultStep(void) {
  static const char* const kSpecialPaths_005ba838[2] = {
    "TIM\\special\\SP_M00.tm2",
    "TIM\\special\\SP_M01.tm2",
  };
  int16_t* gm16 = gm_i16();
#if defined(CL_VITA)
  static int s_last_res_step = -1;
  if (static_cast<int>(gm16[3]) != s_last_res_step) {
    s_last_res_step = static_cast<int>(gm16[3]);
    cl_plat_diag_log("Stage_ResultStep gm1=%d gm2=%d gm3=%d",
                     static_cast<int>(gm16[1]), static_cast<int>(gm16[2]), s_last_res_step);
  }
#endif
  uint32_t& trig = CL_GLOBAL_PTR(uint32_t, g_PadBtnTrigArr, 0x00ad9cf8)[0];
  switch (gm16[3]) {
    case 0:
      CL_Msg_InitCache();
      CL_StageResult_LoadBgSprite();
      CL_Bgm_PlayStageTrack(static_cast<int32_t>(gm16[1]) + 1);
      gm16[3] = 1;
      break;
    case 1:
      if (CL_Sound_CheckChannelNeg1() != 0) {
        CL_Bgm_SelectCalmOrBattleStreams(0);
        CL_Stage_BuildResultSummary004235c0();
        CL_Fade_StartIn(1);
        gm16[3] = 2;
        return;
      }
      break;
    case 2:
      CL_Result_DrawText();
      if (CL_ScreenFade_InStep4() != 0U) {
        gm16[3] = 3;
        return;
      }
      break;
    case 3:
      CL_Result_DrawText();
      if (CL_Mouse_GetLeftClick() != 0U) {
        CL_Mouse_ClearClicks();
        trig |= 0x880U;
      }
      if ((trig & 0x880U) != 0U) {
        gm16[7] = static_cast<int16_t>(CL_GLOBAL_VAR(int32_t, g_ResultBonusItem_00675c6c, 0x00675c6c));
        if (gm16[1] == 0x0e) {
          gm16[7] = 0;
        } else if (gm16[7] != 0) {
          CL_Sound_PlaySe(0xd00, -1, -1, -1);
          gm16[3] = 4;
          CL_Title_LoadSubSprite("TIM\\STAGE\\StageResultBG2.tm2");
          return;
        }
        CL_Fade_StartOut(1);
        gm16[3] = 5;
        return;
      }
      break;
    case 4:
      CL_ItemIcon_Draw(static_cast<int32_t>(gm16[7]));
      if (CL_Mouse_GetLeftClick() != 0U) {
        CL_Mouse_ClearClicks();
        trig |= 0x880U;
      }
      if ((trig & 0x880U) != 0U) {
        CL_Fade_StartOut(1);
        gm16[3] = 5;
        return;
      }
      break;
    case 5:
      if (gm16[7] == 0) {
        CL_Result_DrawText();
      } else {
        CL_ItemIcon_Draw(static_cast<int32_t>(gm16[7]));
      }
      if (CL_ScreenFade_RunOutFrame() != 0U) {
        CL_ItemIcon_Draw(-1);
        gm16[3] = 6;
        return;
      }
      break;
    case 6:
      CL_ItemIcon_Unload();
      switch (gm16[4]) {
        case 0:
          if (CL_GLOBAL_VAR(uint8_t, g_SpecialEndingShown_00afd8f0, 0x00afd8f0) != 0U ||
              mc_u8()[0x00ad9c23U - 0x00ad9b30U] < 9U) {
            CL_GameMode_Advance();
            return;
          }
          gm16[7] = 0;
          gm16[4] = 1;
          /* fallthrough */
        case 1:
          CL_Title_LoadSubSprite(kSpecialPaths_005ba838[gm16[7] & 1]);
          CL_Fade_StartIn(1);
          CL_Msg_InitCache();
          gm16[4] = 2;
          /* fallthrough */
        case 2:
          CL_Stage_DrawResultHintMsg(static_cast<int32_t>(gm16[7]));
          if (CL_ScreenFade_InStep4() != 0U) {
            gm16[4] = 3;
            return;
          }
          break;
        case 3:
          CL_Stage_DrawResultHintMsg(static_cast<int32_t>(gm16[7]));
          if ((trig & 0x880U) != 0U) {
            CL_Fade_StartOut(1);
            gm16[4] = 4;
            return;
          }
          break;
        case 4:
          CL_Stage_DrawResultHintMsg(static_cast<int32_t>(gm16[7]));
          if (CL_ScreenFade_RunOutFrame() != 0U) {
            gm16[4] = 5;
            return;
          }
          break;
        case 5:
          if (gm16[7] == 0) {
            gm16[7] = 1;
            gm16[4] = 1;
          } else if (gm16[7] == 1) {
            CL_GLOBAL_VAR(uint8_t, g_SpecialEndingShown_00afd8f0, 0x00afd8f0) = 1U;
            CL_GameMode_Advance();
            return;
          }
          break;
        default:
          break;
      }
      return;
    default:
      break;
  }
}

// 0x004242d0 FUN_004242d0 (CL_Stage_IntermissionStep)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Stage_IntermissionStep(void) {
  extern void    CL_CDECL CL_Inter_InitContext00407dd0(uint8_t flags, uint8_t sub_mode);
  extern void    CL_CDECL CL_Bgm_SetupFourStreamMode(int32_t track_id);
  extern int32_t CL_CDECL CL_Sound_CheckChannel2(void);
  extern void    CL_CDECL CL_Title_ApplyBootConfig(void);
  extern int8_t  CL_CDECL CL_Inter_TickMain00407e70(void);
  extern void    CL_CDECL CL_Bgm_FadeOut60(void);
  extern void    CL_CDECL CL_Title_Tick(void);
  extern void    CL_CDECL CL_Title_Enter(void);
  extern void    CL_CDECL CL_Title_Exit(void);
  extern void    CL_CDECL CL_Mission_ApplyCrestBonuses(void);
  extern void    CL_CDECL CL_GameMode_StartOrResume(int16_t stage_id);

  uint8_t* mc = mc_u8();
  if (mc[0] != 0U) {
    CL_GameMode_Advance();
    return;
  }
  int16_t* gm16 = gm_i16();
  switch (gm16[3]) {
    case 0:
      CL_Inter_InitContext00407dd0(0U, 0U);
      CL_Bgm_SetupFourStreamMode(static_cast<int32_t>(gm16[1]));
      gm16[3] = static_cast<int16_t>(gm16[3] + 1);
      gm16[6] = 0x3c;
      return;
    case 1:
      if (CL_Sound_CheckChannel2() != 0) {
        gm16[3] = static_cast<int16_t>(gm16[3] + 1);
        return;
      }
      gm16[6] = static_cast<int16_t>(gm16[6] - 1);
      if (gm16[6] < 1) {
        gm16[3] = static_cast<int16_t>(gm16[3] + 1);
        return;
      }
      break;
    case 2:
      CL_Title_ApplyBootConfig();
      gm16[3] = static_cast<int16_t>(gm16[3] + 1);
      // fallthrough
    case 3: {
      const int32_t res = static_cast<int32_t>(CL_Inter_TickMain00407e70());
      if (res != 0) {
        CL_Bgm_FadeOut60();
        if (res == 1) {
          CL_Task_YieldSwitch(
              reinterpret_cast<uintptr_t>(&CL_Title_Tick),
              reinterpret_cast<uintptr_t>(&CL_Title_Enter),
              reinterpret_cast<uintptr_t>(&CL_Title_Exit));
        } else if (res > 1 && res < 5) {
          CL_Mission_ApplyCrestBonuses();
          const uint32_t next_stage = CL_GLOBAL_PTR(uint32_t, g_MsgWinWork, 0x006717e8)[0x7cU / 4U];
          std::memcpy(CL_GLOBAL_PTR(uint32_t, g_MissionConfigBackup, 0x00ad9d38), mc, 0x70U * sizeof(uint32_t));
          const uint8_t* unlock = reinterpret_cast<const uint8_t*>(
              CL_GLOBAL_PTR(uint32_t, g_StageUnlockSlot, 0x00afd8c0));
          if (static_cast<uint8_t>(next_stage & 0xffU) == unlock[0x00afd8f1U - 0x00afd8c0U]) {
            CL_GameMode_Advance();
            return;
          }
          CL_GameMode_StartOrResume(static_cast<int16_t>(next_stage & 0xffU));
          return;
        }
      }
      break;
    }
  }
}

// 0x00424aa0 FUN_00424aa0 (CL_Stage_CreditsStep)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Stage_CreditsStep(void) {
  extern uint32_t CL_CDECL CL_2DSprite_Reload(void* spr_ptr, const char* path);
  extern void     CL_CDECL CL_McCheck_ResetAndInitMsgCacheB(void);
  extern void     CL_CDECL CL_Unk00424b60(void* spr);
  extern uint32_t CL_CDECL CL_McFlow_SaveProgress00429a80(void);
  extern void     CL_CDECL CL_Unk00424b50(void);

  int16_t* gm16 = gm_i16();
  uint8_t* spr = CL_GLOBAL_PTR(uint8_t, g_Unk00675ce0, 0x00675ce0);
  switch (gm16[3]) {
    case 0:
      CL_2DSprite_Reload(spr, "TIM\\MC\\MWindow.tm2");
      CL_McCheck_ResetAndInitMsgCacheB();
      CL_Fade_StartIn(1);
      gm16[3] = 2;
      /* fallthrough */
    case 2:
      CL_Unk00424b60(spr);
      if (CL_McFlow_SaveProgress00429a80() == 0U) {
        CL_Fade_StartOut(1);
        gm16[3] = 3;
      }
      break;
    case 3:
      CL_Unk00424b60(spr);
      CL_McFlow_SaveProgress00429a80();
      if (CL_ScreenFade_RunOutFrame() != 0U) {
        gm16[3] = 4;
      }
      break;
    case 4:
      CL_Unk00424b50();
      CL_GameMode_Advance();
      break;
    default:
      break;
  }
}

// ============================================================================
// Combat Pause BG (0x00422480 / 0x00422670) & Game Over (0x00422690)
// ============================================================================

// 0x00422670 FUN_00422670 (CL_Combat_LoadPauseBg00422670)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Combat_LoadPauseBg00422670(void) {
  uintptr_t& tex = CL_GLOBAL_VAR(uintptr_t, g_Unk00675568, 0x00675568);
  if (tex == 0U) {
    tex = CL_2DTex_LoadFile(".\\TIM\\pc\\PAUSE_BG.tm2", 0U);
  }
}

// 0x00422480 FUN_00422480 (CL_Combat_PauseTick)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Combat_PauseTick(void) {
  if (CL_GLOBAL_VAR(uint32_t, g_CameraNearClampMode, 0x005d635c) == 1U &&
      CL_GLOBAL_VAR(uint32_t, g_Unk00a5d3b0, 0x00a5d3b0) == 0U) {
    return;
  }
  uintptr_t tex = CL_GLOBAL_VAR(uintptr_t, g_Unk00675568, 0x00675568);
  if (tex == 0U) {
    CL_Combat_LoadPauseBg00422670();
    tex = CL_GLOBAL_VAR(uintptr_t, g_Unk00675568, 0x00675568);
    if (tex == 0U) {
      return;
    }
  }
  int32_t wh[2] = {};
  CL_2DTex_GetSize(tex, wh);
  const int32_t w_fp4 = wh[0] << 4;
  const int32_t h_fp4 = wh[1] << 4;

  typedef int32_t (CL_STDCALL *PFN_SetRS)(void*, uint32_t, uint32_t);
  typedef int32_t (CL_STDCALL *PFN_SetTSS)(void*, uint32_t, uint32_t, uint32_t);
  void* dev = reinterpret_cast<void*>(CL_GLOBAL_VAR(uintptr_t, g_D3DDeviceGlobal, 0x00b4dbd0));
  void** vt = *reinterpret_cast<void***>(dev);
  auto set_rs = reinterpret_cast<PFN_SetRS>(vt[0xc8 / 4]);
  auto set_tss = reinterpret_cast<PFN_SetTSS>(vt[0xfc / 4]);
  set_rs(dev, 0x1bU, 1U);
  set_rs(dev, 0x0fU, 0U);
  set_rs(dev, 0x13U, 5U);
  set_rs(dev, 0x14U, 6U);
  set_tss(dev, 0U, 1U, 4U);
  set_tss(dev, 0U, 2U, 2U);
  set_tss(dev, 0U, 3U, 0U);
  set_tss(dev, 0U, 4U, 4U);
  set_tss(dev, 0U, 5U, 2U);
  set_tss(dev, 0U, 6U, 0U);

  CL_2DTex_Bind(CL_GLOBAL_VAR(uintptr_t, g_Unk00675568, 0x00675568));
  float v[18]{};
  v[0] = 0.0f;
  v[1] = 0.0f;
  v[2] = CL_ConvertDepthIndexToZ(0x100);
  v[3] = 1.0f; v[4] = 1.0f; v[5] = 1.0f; v[6] = 1.0f;
  v[7] = 0.0f;
  v[8] = 0.0f;
  v[9] = 512.0f;
  v[10] = 448.0f;
  v[11] = CL_ConvertDepthIndexToZ(0x100);
  v[12] = 1.0f; v[13] = 1.0f; v[14] = 1.0f; v[15] = 1.0f;
  v[16] = static_cast<float>(w_fp4) * 0.0625f;
  v[17] = static_cast<float>(h_fp4) * 0.0625f;
  CL_2D_EmitVerticesScaled(4, 4, v, 2, 1U);
}

// 0x00420f30 FUN_00420f30 (CL_Stage_RetryContinue00420f30)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Stage_RetryContinue00420f30(void) {
  extern void CL_CDECL CL_Mission_OnRetryUpdateCounters(void);
  extern void CL_CDECL CL_ActorList_DestroyGroup(int32_t group);
  extern void CL_CDECL CL_Stage_ClearRenderLists(int32_t mode);
  extern void CL_CDECL CL_Sound_RestoreMasterVols00480c20(void);
  CL_Mission_OnRetryUpdateCounters();
  CL_ActorList_DestroyGroup(0);
  CL_Stage_ClearRenderLists(2);
  menu_slot_ref<uint16_t>(0x00ad2e18U) = 1U;
  menu_slot_ref<uint16_t>(0x00ad2e1aU) = 0U;
  CL_Sound_RestoreMasterVols00480c20();
}

// 0x00422950 FUN_00422950 (CL_GameOver_OnIntermissionYes00422950)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_GameOver_OnIntermissionYes00422950(void) {
  extern void CL_CDECL CL_Stage_RetryWithPenalty00420ff0(int32_t param_1);
  CL_Stage_RetryWithPenalty00420ff0(1);
}

// 0x00422690 FUN_00422690 (CL_Combat_GameOverTick)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Combat_GameOverTick(void) {
  extern uint32_t CL_CDECL CL_Title_PollController(int32_t port);
  extern void     CL_CDECL CL_FxBlur_ClearTimeSlow(void);
  extern void     CL_CDECL CL_Msg_PreloadId0040ea10(int32_t iht_id);
  extern uint8_t  CL_CDECL CL_Mouse_HasMoved(void);
  extern int32_t  CL_CDECL CL_Mouse_HitTestRects(const int32_t* rects, int32_t count);
  extern void     CL_CDECL CL_Sfx_PlayStub(uint32_t id, uint32_t a, uint32_t b, uint32_t c);
  extern void     CL_CDECL CL_GameOver_DrawMenu00422960(const uint32_t* strs, int32_t cur, int32_t max_idx, int32_t msg_idx);
  extern uint32_t CL_CDECL CL_McCheck_ConfirmYesNoCallback(void (CL_CDECL *on_yes)(void));
  extern void     CL_CDECL CL_Unk004297a0(void);
  extern void     CL_CDECL CL_Mission_OnRetryUpdateCounters(void);
  extern void     CL_CDECL CL_McCheck_ResetAndInitMsgCacheA(void);
  extern uint32_t CL_CDECL CL_McFlow_SaveContinue00429840(void);

  CL_GLOBAL_VAR(int32_t, g_InputActivePort, 0x00678a44) = 0;
  uint32_t& rep = CL_GLOBAL_PTR(uint32_t, g_PadBtnRepeatArr, 0x00ad9cf0)[0];
  uint32_t& trig = CL_GLOBAL_PTR(uint32_t, g_PadBtnTrigArr, 0x00ad9cf8)[0];
  rep |= CL_Title_PollController(0);

  const uint32_t kGoStrs3[3] = {
      cl_ptr32_encode("RETRY"), cl_ptr32_encode("INTERMISSION"), cl_ptr32_encode("TITLE")};
  const uint32_t kGoStrs2[2] = {
      cl_ptr32_encode("RETRY"), cl_ptr32_encode("TITLE")};

  uint16_t& sub = menu_slot_ref<uint16_t>(0x00ad2e1aU);
  uint16_t& cur16 = menu_slot_ref<uint16_t>(0x00ad2e1cU);
  uint16_t& sub2 = menu_slot_ref<uint16_t>(0x00ad2e20U);

  switch (sub) {
    case 0U:
      CL_NoOp_00405ba0();
      CL_FxBlur_ClearTimeSlow();
      CL_GameOver_LoadSprite();
      menu_slot_ref<uint16_t>(0x00ad2e2aU) = 0x80U;
      sub = 1U;
      cur16 = 0U;
      CL_GLOBAL_VAR(uint8_t, g_GameOverInitFlag_00675556, 0x00675556) = 0U;
      CL_Msg_InitCache();
      CL_Msg_PreloadId0040ea10(0x45d);
      CL_Msg_PreloadId0040ea10(0x45e);
      CL_Msg_PreloadId0040ea10(0x45f);
      trig = 0U;
      /* fallthrough */
    case 1U: {
      const uint8_t* unlock = reinterpret_cast<const uint8_t*>(
          CL_GLOBAL_PTR(uint32_t, g_StageUnlockSlot, 0x00afd8c0));
      const bool two_opt = (unlock[0x00afd8f1U - 0x00afd8c0U] == 1U);
      const uint32_t* strs = two_opt ? kGoStrs2 : kGoStrs3;
      const int32_t max_idx = two_opt ? 1 : 2;
      if (CL_Mouse_HasMoved() == 1U) {
        const uint32_t prev = cur16;
        const int32_t hit = CL_Mouse_HitTestRects(
            CL_GLOBAL_PTR(int32_t, g_Unk006754f8, 0x006754f8),
            CL_GLOBAL_VAR(int32_t, g_Unk00675584, 0x00675584));
        if (hit >= 0 && hit <= max_idx) {
          cur16 = static_cast<uint16_t>(hit);
        }
        if (prev != static_cast<uint32_t>(cur16)) {
          CL_Sfx_PlayStub(0x300U, 0xffffffffU, 0xffffffffU, 0xffffffffU);
        }
      }
      if (CL_Mouse_GetLeftClick() != 0U) {
        CL_Mouse_ClearClicks();
        trig |= 0x880U;
      }
      int32_t cur = static_cast<int32_t>(cur16);
      if ((rep & 0x1000U) != 0U && cur - 1 >= 0) {
        --cur;
        CL_Sound_PlaySe(0x300, -1, -1, -1);
      }
      if ((rep & 0x4000U) != 0U && cur + 1 <= max_idx) {
        ++cur;
        CL_Sound_PlaySe(0x300, -1, -1, -1);
      }
      cur16 = static_cast<uint16_t>(cur);
      if ((trig & 0x880U) != 0U) {
        sub = (cur == max_idx) ? 4U : static_cast<uint16_t>(cur + 2);
        CL_Sound_PlaySe(0x400, -1, -1, -1);
        sub2 = 0U;
      }
      const int32_t msg_idx = (cur == max_idx) ? 2 : cur;
      CL_GameOver_DrawMenu00422960(strs, cur, max_idx, msg_idx);
      break;
    }
    case 2U:
      CL_Stage_RetryContinue00420f30();
      CL_Sound_PlaySe(0x400, -1, -1, -1);
      break;
    case 3U:
      CL_GameOver_DrawMenu00422960(kGoStrs3, 1, 2, static_cast<int32_t>(mc_u8()[0x09]) + 4);
      if (sub2 == 0U) {
        CL_Unk004297a0();
        ++sub2;
      } else if (sub2 == 1U) {
        if (CL_McCheck_ConfirmYesNoCallback(&CL_GameOver_OnIntermissionYes00422950) == 0U) {
          sub = 1U;
        }
      }
      break;
    case 4U:
      if (sub2 == 0U) {
        CL_Mission_OnRetryUpdateCounters();
        CL_McCheck_ResetAndInitMsgCacheA();
        ++sub2;
        if (CL_McFlow_SaveContinue00429840() == 0U) {
          CL_Task_YieldSwitch(
              reinterpret_cast<uintptr_t>(&CL_Title_Tick),
              reinterpret_cast<uintptr_t>(&CL_Title_Enter),
              reinterpret_cast<uintptr_t>(&CL_Title_Exit));
        }
      } else if (sub2 == 1U) {
        if (CL_McFlow_SaveContinue00429840() == 0U) {
          CL_Task_YieldSwitch(
              reinterpret_cast<uintptr_t>(&CL_Title_Tick),
              reinterpret_cast<uintptr_t>(&CL_Title_Enter),
              reinterpret_cast<uintptr_t>(&CL_Title_Exit));
        }
      }
      break;
    default:
      break;
  }
}

}  // namespace cl_decomp
