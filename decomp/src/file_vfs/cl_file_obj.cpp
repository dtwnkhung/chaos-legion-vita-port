#include "cl_types.h"
#include "cl_platform.h"

#include <cstdio>
#include <cstring>
#include <ctime>

namespace cl_decomp {

extern "C" uint32_t CL_CDECL CL_SaveCheckStub(void);

struct CLFileObj {
  uint32_t pad0;
  void* handle;
};

// helper: INVALID_HANDLE_VALUE sentinel helper
static inline void* invalid_file_handle() {
  return reinterpret_cast<void*>(static_cast<uintptr_t>(-1));
}

// 0x004312b0 FUN_004312b0 (CLFile::OpenExisting)
// @verified: emu_ab, wine_hook, host_test
// @vita: yes
extern "C" uint8_t CL_THISCALL CLFile_Open(void* self, const char* path, uint32_t access) {
  CLFileObj* f = reinterpret_cast<CLFileObj*>(self);
  void* h = cl_plat_file_open_mode(path, access, 3 /* OPEN_EXISTING */);
  f->handle = h;
  return (h != invalid_file_handle()) ? 1 : 0;
}

// 0x004312e0 FUN_004312e0 (CLFile::CreateNew)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t CL_THISCALL CLFile_CreateNew(void* self, const char* path) {
  CLFileObj* f = reinterpret_cast<CLFileObj*>(self);
  void* h = cl_plat_file_open_mode(path, 0xc0000000U /* GENERIC_READ|GENERIC_WRITE */, 1 /* CREATE_NEW */);
  f->handle = h;
  return (h != invalid_file_handle()) ? 1 : 0;
}

// 0x00431280 FUN_00431280 (CLFile::OpenReadWriteOrCreate)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t CL_THISCALL CLFile_OpenReadWriteOrCreate(void* self, const char* path) {
  if (CLFile_Open(self, path, 0xc0000000U) == 0) {
    return CLFile_CreateNew(self, path);
  }
  return 1;
}

// 0x00431310 FUN_00431310 (CLFile::Close)
// @verified: emu_ab, wine_hook, host_test
// @vita: yes
extern "C" void CL_THISCALL CLFile_Close(void* self) {
  CLFileObj* f = reinterpret_cast<CLFileObj*>(self);
  cl_plat_file_close(f->handle);
}

extern "C" uint8_t CL_THISCALL CLFile_Write(void* self, const void* buf, uint32_t size, uint8_t log_type);

// 0x00431370 FUN_00431370 (CLFile::WriteLogHeader)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_THISCALL CLFile_WriteLogHeader(void* self, uint32_t log_type) {
  char buf[1024]{};
  switch (log_type) {
    case 0: {
      static const char* const kDays[7] = {
        "SUN", "MON", "TUES", "WEDNES", "THURS", "FRI", "SATUR"
      };
      std::time_t now = std::time(nullptr);
      std::tm tmv{};
#if defined(_WIN32)
      localtime_s(&tmv, &now);
#else
      localtime_r(&now, &tmv);
#endif
      const char* day = (tmv.tm_wday >= 0 && tmv.tm_wday < 7) ? kDays[tmv.tm_wday] : "";
      std::snprintf(buf, sizeof(buf),
          "[DATE] %d/%02d/%02d(%s) [TIME] %02d:%02d:%02d\r\n",
          tmv.tm_year + 1900, tmv.tm_mon + 1, tmv.tm_mday, day,
          tmv.tm_hour, tmv.tm_min, tmv.tm_sec);
      break;
    }
    case 1:
      std::snprintf(buf, sizeof(buf),
          "[MEMORY] Totaru : %16d byte Use : %16d byte Free : %16d byte\r\n", 0, 0, 0);
      break;
    case 2:
      std::snprintf(buf, sizeof(buf),
          "[SYSTEM_INFO] OemId : %d wProcessorArchitecture : %d wReserved : %d\r\n", 0, 0, 0);
      break;
    case 3:
      std::strcpy(buf, "\r\n");
      break;
    default:
      std::strcpy(buf, "No_Write_Type\r\n");
      break;
  }
  CLFile_Write(self, buf, static_cast<uint32_t>(std::strlen(buf)), 0U);
}

// 0x00431320 FUN_00431320 (CLFile::Write)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t CL_THISCALL CLFile_Write(void* self, const void* buf, uint32_t size, uint8_t log_type) {
  CLFileObj* f = reinterpret_cast<CLFileObj*>(self);
  uint32_t written = 0;
  if (!cl_plat_file_write(f->handle, buf, size, &written)) { /* 0x43133f: test %eax,%eax; jne 0x43134a */
    return 0;
  }
  if (written != size) {
    return 0;
  }
  if (log_type != 0) {
    CLFile_WriteLogHeader(self, 3U);
  }
  return 1;
}

// 0x004315c0 FUN_004315c0 (CLFile::Read)
// @verified: emu_ab, wine_hook, host_test
// @vita: yes
extern "C" uint8_t CL_THISCALL CLFile_Read(void* self, void* buf, uint32_t size) {
  CLFileObj* f = reinterpret_cast<CLFileObj*>(self);
  uint32_t rd = 0;
  if (!cl_plat_file_read(f->handle, buf, size, &rd)) { /* 0x4315dc: test %eax,%eax; jne 0x4315e6 */
    return 0;
  }
  return (rd == size) ? 1 : 0;
}

} // namespace cl_decomp
