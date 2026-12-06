// M6 (Claude): config_save subsystem functions decompiled verbatim from
// analysis/decompiled_*/functions/0x<addr>.c (Ghidra 12.2) of ChaosLegion.exe.
// Ownership: Claude (see DECOMP_PLAN.md "Phân công M6 song song").
#include "cl_types.h"
#include "cl_globals.h"
#include <stdint.h>
#include <string.h>

#if !defined(CL_WIN32_HOOK)
namespace cl_globals {
// New globals first referenced by functions in this file (not declared elsewhere).
uint16_t g_McSaveCheckB = 0U;   // 0x0067765a (16-bit word)
uint16_t g_McSaveCheckC = 0U;   // 0x0067765e (16-bit store in 0x00429520)
uint32_t g_VersionStr_00ad99c0[0xd] = {}; // 0x00ad99c0..0x00ad99f3 (filled by 0x004fad30)
}  // namespace cl_globals
#endif

extern "C" int32_t CL_CDECL CL_Sound_LoadBank(int32_t bank_id);   // 0x00406a30
extern "C" void    CL_CDECL CL_Msg_SetId(int32_t iht_id);         // 0x0040e9f0
extern "C" void    CL_CDECL CL_NoOpLog(void);                     // 0x00405ba0
extern "C" void*   CL_CDECL CL_Mem_AllocZeroTracked(uint32_t size, int32_t bucket);  // 0x004ef540
extern "C" void    CL_CDECL CL_Gs_SetBlendParam(uint32_t param);  // 0x00483920
extern "C" int32_t CL_CDECL CL_VfsReadFile(const char* path, void* dst_buf);  // 0x004ef700
extern "C" int32_t  CL_CDECL CL_Mouse_HitTestRects(const int32_t* rects, int32_t count);  // 0x00403950
extern "C" uint8_t  CL_CDECL CL_Mouse_GetRightClick(void);   // 0x00403920
extern "C" void     CL_CDECL CL_ClearTransientFlags(void);   // 0x00403930
extern "C" uint32_t CL_CDECL CL_Mouse_GetLeftClick(void);    // 0x00403910
extern "C" uint8_t  CL_CDECL CL_Mouse_HasMoved(void);        // 0x00403810
extern "C" void     CL_CDECL CL_Sfx_PlayStub(uint32_t id, uint32_t a, uint32_t b, uint32_t c);  // 0x00403740
extern "C" uint32_t CL_CDECL CL_2DSprite_Unload(void* spr_ptr);  // 0x0042d7e0

namespace cl_decomp {

// 0x00429790 FUN_00429790 (CL_Mc_GetErrCount)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_Mc_GetErrCount(void) {
  return CL_GLOBAL_VAR(int32_t, g_McErrCount, 0x006776a8);
}

// 0x0041bcc0 FUN_0041bcc0 (CL_Obj_SetState2)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Obj_SetState2(void* obj) {
  *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(obj) + 0xc) = 2U;
}

// 0x0041bcd0 FUN_0041bcd0 (CL_Obj_IsState4)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t CL_CDECL CL_Obj_IsState4(const void* obj) {
  return *reinterpret_cast<const int32_t*>(static_cast<const uint8_t*>(obj) + 0xc) == 4 ? 1U : 0U;
}

// 0x0041bc90 FUN_0041bc90 (CL_FillUnk675464)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_FillUnk675464(uint32_t value) {
  uint32_t* dst = CL_GLOBAL_PTR(uint32_t, g_Unk00675464, 0x00675464);
  for (int32_t i = 8; i != 0; --i) {
    *dst = value;
    ++dst;
  }
}

// 0x00429520 FUN_00429520 (CL_McSaveCheck_ClearAll)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_McSaveCheck_ClearAll(void) {
  CL_GLOBAL_VAR(uint16_t, g_McSaveCheckState, 0x00677656) = 0U;
  CL_GLOBAL_VAR(uint16_t, g_McSlotCursor_00677658, 0x00677658) = 0U;
  CL_GLOBAL_VAR(uint16_t, g_McSaveCheckB, 0x0067765a) = 0U;
  CL_GLOBAL_VAR(uint16_t, g_McSaveCheckC, 0x0067765e) = 0U;
}

// 0x00408530 FUN_00408530 (CL_Obj_MarkFlag3)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Obj_MarkFlag3(uint32_t /*unused*/, void* obj) {
  uint8_t* o = static_cast<uint8_t*>(obj);
  o[3] = 1U;
  o[0x7a] = 0U;
  CL_NoOpLog();  // 0x00405ba0(param_2): empty log stub in the shipping exe
}

// 0x00481a60 FUN_00481a60 (CL_Sound_LoadBankChecked)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_Sound_LoadBankChecked(uint32_t bank_id) {
  if (bank_id < 0x1000U) {
    return CL_Sound_LoadBank(static_cast<int32_t>(bank_id));
  }
  return static_cast<int32_t>(0xfffffffeU);
}

// 0x00405a70 FUN_00405a70 (CL_Msg_SetIdFromTable)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Msg_SetIdFromTable(const int32_t* table, int32_t index) {
  if (table != nullptr) { /* 0x405a74: test %eax,%eax; je 0x405a8b */
    const int32_t id = table[index];
    if (id != -1) {
      CL_Msg_SetId(id);
    }
  }
}

// 0x004ef530 FUN_004ef530 (CL_Mem_AllocZeroBucket3)
// @verified: emu_ab
// @vita: yes
extern "C" void* CL_CDECL CL_Mem_AllocZeroBucket3(uint32_t size) {
  return CL_Mem_AllocZeroTracked(size, 3);
}

// 0x004838f0 FUN_004838f0 (CL_Gs_ResetBlend)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Gs_ResetBlend(void) {
  CL_NoOpLog();  // 0x00405ba0(0x4000,0x1c,0,0x40000000,0x80,7): empty log stub in the shipping exe
  CL_Gs_SetBlendParam(0U);
}

// 0x004e7e80 FUN_004e7e80 (CL_Actor_LogIds)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Actor_LogIds(void* /*actor*/, uint32_t /*arg*/) {
  CL_NoOpLog();  // 0x00405ba0(act+0x1ce, act+0x904, act+0x1e46, arg): empty log stub
}

// 0x0043c400 FUN_0043c400 (CL_Actor_SetSequenceNo)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Actor_SetSequenceNo(void* actor, int8_t seq) {
  uint8_t* a = static_cast<uint8_t*>(actor);
  a[0x1f0c] = static_cast<uint8_t>(seq);
  a[0x1f0f] = 0U;
  a[0x1f10] = 0U;
  CL_NoOpLog();  // 0x00405ba0("now sequence No : %d\n", seq): empty log stub
}

// 0x00429750 FUN_00429750 (CL_McPrompt_TickTimeout)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_McPrompt_TickTimeout(void) {
  int32_t& t = CL_GLOBAL_VAR(int32_t, g_McPromptDone, 0x006776a0);
  if (t == 0) {
    t = 0x3c;
  }
  t = t - 1;
  if (t < 1 || (CL_GLOBAL_PTR(uint32_t, g_PadBtnTrigArr, 0x00ad9cf8)[0] & 63999U) != 0U) {
    t = 0;
    return 1U;
  }
  return 0U;
}

// 0x00481ac0 FUN_00481ac0 (CL_Sound_EnqueueCmd42)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_Sound_EnqueueCmd42(int32_t flag) {
  int32_t& idx = CL_GLOBAL_VAR(int32_t, g_SoundFadeCmdWriteIdx_0068344c, 0x0068344c);
  uint8_t* q = CL_GLOBAL_PTR(uint8_t, g_SoundFadeCmdQueue_00682c30, 0x00682c30);
  int32_t* slot = reinterpret_cast<int32_t*>(q + static_cast<size_t>(idx) * 8U);
  if (-1 < *slot) {
    return -1;
  }
  *reinterpret_cast<uint32_t*>(slot) = ((0x42U << 8) | (flag != 0 ? 1U : 0U)) << 16;
  idx = static_cast<int32_t>(static_cast<uint32_t>(idx + 1) & 0x8000007fU);
  if (idx < 0) {
    idx = static_cast<int32_t>((static_cast<uint32_t>(idx - 1) | 0xffffff80U) + 1U);
  }
  return 0;
}

// 0x0041fc00 FUN_0041fc00 (CL_Config_IsChangedFromSnapshot)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t CL_CDECL CL_Config_IsChangedFromSnapshot(void) {
  const uint8_t* cfg = reinterpret_cast<const uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_GameConfig, 0x00ad0410));
  const uint8_t* snap = reinterpret_cast<const uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_CfgSnap_00673f80, 0x00673f80)) + 0x20U;
  if (cfg[0x23] != snap[0x3]) return 1U;  // 0x00ad0433 vs 0x00673fa3
  if (cfg[0x24] != snap[0x4]) return 1U;  // 0x00ad0434 vs 0x00673fa4
  if (cfg[0x25] != snap[0x5]) return 1U;  // 0x00ad0435 vs 0x00673fa5
  if (cfg[0x26] == snap[0x6]) {           // 0x00ad0436 vs 0x00673fa6
    return cfg[0x28] != snap[0x8] ? 1U : 0U;  // 0x00ad0438 vs 0x00673fa8
  }
  return 1U;
}

// 0x0042a640 FUN_0042a640 (CL_McCheck_SetResultMsg)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_McCheck_SetResultMsg(int32_t kind, int32_t mode) {
  const uint8_t* chk = reinterpret_cast<const uint8_t*>(CL_GLOBAL_VAR(uintptr_t, g_CurrentMcCheckPtr, 0x006776c4));
  if (mode == 0) {
    if (*reinterpret_cast<const int32_t*>(chk + 8) != 2) {
      CL_Msg_SetId(0x3d6);
      return;
    }
    if (*reinterpret_cast<const int32_t*>(chk + 0x10) == 0) {
      CL_Msg_SetId(0x346);
      return;
    }
    if (*reinterpret_cast<const int32_t*>(chk + 0x1c) == 0) {
      CL_Msg_SetId(0x347);
      return;
    }
    if (kind == 0) {
      CL_Msg_SetId(0x34b);
    } else {
      if (kind == 1) {
        CL_Msg_SetId(0x34a);
        return;
      }
      if (kind == 2) {
        const uint16_t qc_flag = *reinterpret_cast<const uint16_t*>(
            CL_GLOBAL_PTR(uint8_t, g_SaveSysBuf, 0x00ad7528) + 0x0cU);
        CL_Msg_SetId(0x53b - (qc_flag != 0U ? 1 : 0));
        return;
      }
    }
  } else {
    if (kind == 0) {
      CL_Msg_SetId(0x348);
      return;
    }
    if (kind == 1) {
      CL_Msg_SetId(0x349);
      return;
    }
    if (kind == 2) {
      CL_Msg_SetId(0x540);
      return;
    }
  }
}

// 0x004fad30 FUN_004fad30 (CL_Version_Load)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Version_Load(void) {
  uint32_t* ver = CL_GLOBAL_PTR(uint32_t, g_VersionStr_00ad99c0, 0x00ad99c0);
  for (int32_t i = 0xd; i != 0; --i) ver[0xd - i] = 0U;
  const char* kNoVersion = "No Version DAT";  // s_No_Version_DAT_00602984 (0x00602984)
  memcpy(ver, kNoVersion, strlen(kNoVersion) + 1);
  CL_GLOBAL_VAR(float, g_DebugVersionNum_00ad99f0, 0x00ad99f0) = 0.0f;
  uint32_t* buf = reinterpret_cast<uint32_t*>(CL_GLOBAL_VAR(uintptr_t, g_ArenaTopPtr, 0x00630ef8));
  if (CL_VfsReadFile("VERSION.DAT", buf) != -1) {  // s_VERSION_DAT_00602978 (0x00602978)
    for (int32_t i = 0; i < 0xd; ++i) ver[i] = buf[i];
  }
}

// 0x0041b700 FUN_0041b700 (CL_Menu_MouseSelect)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_Menu_MouseSelect(int32_t cur, int8_t confirm_mode) {
  const int32_t count = CL_GLOBAL_VAR(int32_t, g_OptRowHitCnt_006754dc, 0x006754dc);
  uint32_t& trig = CL_GLOBAL_PTR(uint32_t, g_PadBtnTrigArr, 0x00ad9cf8)[0];
  const int32_t hit = CL_Mouse_HitTestRects(CL_GLOBAL_PTR(int32_t, g_OptRowHitRects_006741e8, 0x006741e8), count);
  if (CL_Mouse_GetRightClick() != 0U) {
    trig |= 0x20U;
    CL_ClearTransientFlags();
  }
  if (CL_Mouse_GetLeftClick() != 0U && -1 < hit && hit < count) {
    trig |= 0x880U;
    if (confirm_mode == 1) {
      CL_ClearTransientFlags();
    }
  }
  if (CL_Mouse_HasMoved() == 1U && -1 < hit && hit < count) {
    if (cur != hit) {
      CL_Sfx_PlayStub(0x300U, 0xffffffffU, 0xffffffffU, 0xffffffffU);
    }
    cur = hit;
  }
  return cur;
}

// 0x00420dc0 FUN_00420dc0 (CL_Sprite00673f18_Unload)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Sprite00673f18_Unload(void) {
  CL_2DSprite_Unload(&CL_GLOBAL_VAR(CL2DSprite, g_KeyConfigBtnSprite_00673f18, 0x00673f18));
}

}  // namespace cl_decomp
