#include "cl_types.h"
#include "cl_globals.h"
#include "cl_udconf_tables.h"
#include <string.h>

namespace cl_decomp {

extern "C" uint32_t CL_CDECL CL_SaveCheckStub(void);
extern "C" uint32_t CL_CDECL CL_VfsGetFileSize(const char* path);
extern "C" int32_t  CL_CDECL CL_VfsReadFile(const char* path, void* dst_buf);
extern "C" void*    CL_CDECL CL_VfsPool_Alloc(uint32_t size, int32_t list_idx); // 0x004ef540
extern "C" void     CL_CDECL CL_VfsPool_Free(void* ptr, int32_t list_idx);      // 0x004ef5b0

extern "C" uint8_t CL_THISCALL CLFile_Open(void* self, const char* path, uint32_t access);
extern "C" uint8_t CL_THISCALL CLFile_OpenReadWriteOrCreate(void* self, const char* path);
extern "C" void    CL_THISCALL CLFile_Close(void* self);
extern "C" uint8_t CL_THISCALL CLFile_Write(void* self, const void* buf, uint32_t size, uint8_t log_type);
extern "C" uint8_t CL_THISCALL CLFile_Read(void* self, void* buf, uint32_t size);

extern "C" void CL_CDECL CL_EnsureUdConfTablesInit(void) {
  static bool s_seeded = false;
  uint8_t* presets = CL_GLOBAL_PTR(uint8_t, g_UdConfPresets, 0x005b5ac8);
  uint8_t* labels  = CL_GLOBAL_PTR(uint8_t, g_LabelTable, 0x005b8148);
  char*    def_lbl = CL_GLOBAL_PTR(char, g_DefaultLabel, 0x00673e68);
  if (s_seeded && presets[0] != 0U) {
    return;
  }
  s_seeded = true;
#if defined(CL_VITA)
  const bool vita_labels = true;
#else
  const bool vita_labels = false;
#endif
  cl_init_udconf_static_tables(labels, def_lbl, presets, vita_labels);
}

// 0x00420700 FUN_00420700
// @verified: emu_ab, host_test
// @vita: yes
// Looks up `id` in the 87-entry (0x44-byte stride) label table at 0x005b8148..0x005b9864
// and copies the associated string (or default string at 0x00673e68) into `dst`.
extern "C" void CL_CDECL CL_CopyLabelById(char* dst, int32_t id) {
  if (dst == nullptr) { /* 0x420707: test %ebx,%ebx; je 0x420747 */
    return;
  }

  const uint8_t* table = CL_GLOBAL_PTR(uint8_t, g_LabelTable, 0x005b8148);
  const char* src = CL_GLOBAL_PTR(char, g_DefaultLabel, 0x00673e68);

  for (int32_t idx = 0; idx < 87; ++idx) {
    const int32_t entry_id = *reinterpret_cast<const int32_t*>(table + idx * 0x44);
    if (entry_id == id) {
      src = reinterpret_cast<const char*>(table + idx * 0x44 + 4);
      break;
    }
  }

  const size_t len = strlen(src) + 1;
  memcpy(dst, src, len);
}

// 0x00420980 FUN_00420980
// @verified: emu_ab, wine_hook, host_test
// @vita: yes
// Populates key/pad binding lookup tables (0x005bd2bc, 0x005bd324) from a 0x580-byte UDCONF2 struct.
extern "C" void CL_CDECL CL_ApplyInputBindings(const void* conf_buf) {
#if defined(CL_VITA)
  if (conf_buf == nullptr) {
    return;
  }
#else
  if (CL_GLOBAL_VAR(uintptr_t, g_InputManager, 0x00630bc8) == 0 || conf_buf == nullptr) { /* 0x42098d: test %edx,%edx; je 0x4209e8 */
    return;
  }
#endif
  int32_t* tbl_kb = CL_GLOBAL_PTR(int32_t, g_KeyBindingTableA, 0x005bd2bc);
  int32_t* tbl_pad = CL_GLOBAL_PTR(int32_t, g_KeyBindingTableB, 0x005bd324);
  for (int i = 0; i < 26; ++i) {
    tbl_pad[i] = -1;
    tbl_kb[i] = -1;
  }

  const uint8_t* base = reinterpret_cast<const uint8_t*>(conf_buf);
  for (int slot = 0; slot < 16; ++slot) {
    const uint32_t code = *reinterpret_cast<const uint32_t*>(base + 0x50 + slot * 0x58);
    const int32_t action = *reinterpret_cast<const int32_t*>(base + 0x54 + slot * 0x58);
    if (action > 0 && action < 26) {
      if (code < 0x100U) {
        tbl_kb[action] = static_cast<int32_t>(code);
      } else {
        tbl_pad[action] = static_cast<int32_t>(code - 0x100U);
      }
    }
  }
}

// 0x004209f0 FUN_004209f0
// @verified: emu_ab, host_test
// @vita: yes
extern "C" uint8_t CL_CDECL CL_WriteUDConf2File(
    const char* path, const void* conf_buf, uint8_t is_gamepad, uint32_t dev_type) {
  void* fobj = CL_GLOBAL_PTR(uint8_t, g_SaveFileObj, 0x00674130);
  if (CLFile_OpenReadWriteOrCreate(fobj, path) == 0) {
    return 0;
  }
  CLFile_Write(fobj, conf_buf, 0x580, 0);
  CL_SaveCheckStub();
  uint32_t gp = (is_gamepad == 1) ? 1U : 0U;
  CLFile_Write(fobj, &gp, 4, 0);
  uint32_t dt = dev_type & 0xffU;
  CLFile_Write(fobj, &dt, 4, 0);
  CLFile_Close(fobj);
  return 1;
}

// 0x00420a80 FUN_00420a80
// @verified: emu_ab, wine_hook, host_test
// @vita: yes
extern "C" uint8_t CL_CDECL CL_ReadUDConf2File(
    const char* path, void* conf_buf, uint8_t* out_gamepad, int32_t* out_dev_type) {
  void* fobj = CL_GLOBAL_PTR(uint8_t, g_SaveFileObj, 0x00674130);
  if (CLFile_Open(fobj, path, 0x80000000U /* GENERIC_READ */) == 0) {
    return 0;
  }
  CL_SaveCheckStub();
  CLFile_Read(fobj, conf_buf, 0x580);
  uint32_t gp_val = 0;
  CLFile_Read(fobj, &gp_val, 4);
  if (out_gamepad != nullptr) { /* 0x420ad2: test %eax,%eax; je 0x420ae1 */
    *out_gamepad = (gp_val != 0) ? 1 : 0;
  }
  int32_t dev_val = 0;
  CLFile_Read(fobj, &dev_val, 4);
  if (out_dev_type != nullptr) { /* 0x420af6: test %eax,%eax; je 0x420b00 */
    *out_dev_type = dev_val;
  }
  CLFile_Close(fobj);
  return 1;
}

// 0x00420b10 FUN_00420b10
// @verified: emu_ab, wine_hook
// @vita: yes
extern "C" void CL_CDECL CL_PopulateKeyLabels(void) {
  CL_EnsureUdConfTablesInit();
  uint8_t* base = CL_GLOBAL_PTR(uint8_t, g_UdConfPresets, 0x005b5ac8);
  // Loop covers 0x5b5b18..0x5b8198 in 0x580-byte preset chunks (4 * 16 slots).
  for (int preset = 0; preset < 4; ++preset) {
    for (int slot = 0; slot < 16; ++slot) {
      uint8_t* entry = base + preset * 0x580 + slot * 0x58;
      const int32_t code = *reinterpret_cast<const int32_t*>(entry + 0x50);
      if (code != 0 && code != 1) {
        CL_CopyLabelById(reinterpret_cast<char*>(entry), code);
      }
    }
  }
}

#if defined(CL_VITA)
static bool udconf_has_valid_gamepad_bindings(const uint8_t* buf) {
  if (buf == nullptr) return false;
  int pad_actions = 0;
  for (int slot = 0; slot < 16; ++slot) {
    const uint32_t code = *reinterpret_cast<const uint32_t*>(buf + 0x50 + slot * 0x58);
    const int32_t action = *reinterpret_cast<const int32_t*>(buf + 0x54 + slot * 0x58);
    if (action >= 8 && action <= 17 && code >= 0x100U && code < 0x120U) {
      ++pad_actions;
    }
  }
  return pad_actions >= 6;
}
#endif

// 0x00420b50 FUN_00420b50
// @verified: wine_hook
// @vita: yes
extern "C" void CL_CDECL CL_LoadOrInitUDConf2(void) {
  CL_EnsureUdConfTablesInit();
#if !defined(CL_VITA)
  int32_t detected_dev = 0;
  uintptr_t inp = CL_GLOBAL_VAR(uintptr_t, g_InputManager, 0x00630bc8);
  if (inp != 0) {
    const int32_t has_dev = *reinterpret_cast<const int32_t*>(inp + 0x18);
    if (has_dev != 0) {
      detected_dev = 1;
      if (*reinterpret_cast<const int32_t*>(inp + 0x20) > 0) {
        detected_dev = 2;
      }
    }
  }
#endif

  uint8_t* active = CL_GLOBAL_PTR(uint8_t, g_UdConfActive, 0x005b70c8);
  uint8_t* gp_flag = &CL_GLOBAL_VAR(uint8_t, g_UdConfGamepadFlag, 0x006754ae);
  uint8_t* preset_idx = &CL_GLOBAL_VAR(uint8_t, g_UdConfPresetIndex, 0x00ad0429);

  int32_t file_dev_type = 0;
  const uint8_t ok = CL_ReadUDConf2File("CL_UDCONF2.DAT", active, gp_flag, &file_dev_type);
  if (ok == 0) {
    file_dev_type = 0;
  }
#if defined(CL_VITA)
  if (ok != 0 && file_dev_type >= 2 && file_dev_type <= 3 && udconf_has_valid_gamepad_bindings(active)) {
    *preset_idx = static_cast<uint8_t>(file_dev_type);
    CL_ApplyInputBindings(active);
    CL_PopulateKeyLabels();
    return;
  }
  // Fresh boot or migrating an uninitialized/keyboard-only CL_UDCONF2.DAT -> Vita default GAMEPAD 2 (preset 3).
  if (*preset_idx < 2U || *preset_idx > 3U) {
    *preset_idx = 3U;
  }
  *gp_flag = 0U;
  const uint8_t* presets = CL_GLOBAL_PTR(uint8_t, g_UdConfPresets, 0x005b5ac8);
  memcpy(active, presets + static_cast<size_t>(*preset_idx) * 0x580, 0x580);
  if (ok == 0) {
    CL_WriteUDConf2File("CL_UDCONF2.DAT", active, 0U, static_cast<uint32_t>(*preset_idx));
  }
  CL_ApplyInputBindings(active);
  CL_PopulateKeyLabels();
#else
  if (detected_dev == 0 && file_dev_type > 1) {
    *preset_idx = 0;
    *gp_flag = 0;
  } else if (ok != 0) {
    CL_ApplyInputBindings(active);
    CL_PopulateKeyLabels();
    return;
  }

  const uint8_t* presets = CL_GLOBAL_PTR(uint8_t, g_UdConfPresets, 0x005b5ac8);
  memcpy(active, presets + static_cast<size_t>(*preset_idx) * 0x580, 0x580);
  CL_WriteUDConf2File("CL_UDCONF2.DAT", active, 0, static_cast<uint32_t>(file_dev_type));
  CL_ApplyInputBindings(active);
  CL_PopulateKeyLabels();
#endif
}

// 0x004ddbb0 FUN_004ddbb0
// @verified: wine_ab
// @vita: yes
// Reads and parses config.txt (drawmode, outputfps).
extern "C" uint32_t CL_CDECL CL_LoadConfigTxt(void) {
  const uint32_t sz = CL_VfsGetFileSize("config.txt");
  char* buf = reinterpret_cast<char*>(CL_VfsPool_Alloc(sz + 1U, 0));
  if (buf == nullptr) { /* 0x4ddbca: test %esi,%esi; jne 0x4ddbd5 */
    return 0;
  }
  CL_VfsReadFile("config.txt", buf);
  buf[sz] = '\0';

  static const char kDelims[] = "\n\t\r =[], ";
  uint32_t& drawmode = CL_GLOBAL_VAR(uint32_t, g_ConfigDrawMode, 0x00a5d148);
  uint32_t& outputfps = CL_GLOBAL_VAR(uint32_t, g_ConfigOutputFps, 0x00a5d14c);

  for (char* tok = strtok(buf, kDelims); tok != nullptr; tok = strtok(nullptr, kDelims)) { /* 0x4ddbf5: test %edi,%edi; je 0x4dde33 */
    if (strcmp(tok, "drawmode") == 0) {
      char* val = strtok(nullptr, kDelims);
      if (val != nullptr) { /* 0x4ddc48: test %edi,%edi; je 0x4dde33 */
        if (strcmp(val, "figure") == 0) {
          drawmode = 1;
        } else if (strcmp(val, "refract") == 0) {
          drawmode = 2;
        } else {
          drawmode = 0;
        }
      }
    } else if (strcmp(tok, "outputfps") == 0) {
      char* val = strtok(nullptr, kDelims);
      if (val != nullptr) { /* 0x4ddd31: test %edi,%edi; je 0x4dde33 */
        if (strcmp(val, "2") == 0 || strcmp(val, "level2") == 0) {
          outputfps = 2;
        } else if (strcmp(val, "1") == 0 || strcmp(val, "level1") == 0) {
          outputfps = 1;
        } else {
          outputfps = 0;
        }
      }
    }
  }

  CL_VfsPool_Free(buf, 0);
  return 1;
}

} // namespace cl_decomp
