#include "cl_types.h"
#include "cl_globals.h"
#include "cl_platform.h"

namespace cl_decomp {

extern "C" void CL_CDECL CL_ReportFileError(const char* title, const char* path);

// 0x004028a0 FUN_004028a0
// @verified: emu_ab, wine_ab
// @vita: yes
// Opens `path` for reading, queries its size, closes handle, returns size (0 on failure).
extern "C" uint32_t CL_CDECL CL_GetFileSize(const char* path) {
  void* h = cl_plat_file_open_read(path);
  if (h == nullptr) { /* 0x4028c1: cmp $0xffffffff,%esi; jne 0x4028cb */
    return 0;
  }
  const uint32_t sz = cl_plat_file_size(h);
  if (sz == 0xFFFFFFFFU) {
    cl_plat_file_close(h);
    return 0;
  }
  const bool closed = cl_plat_file_close(h);
  return closed ? sz : 0;
}

// 0x004028f0 FUN_004028f0
// @verified: emu_ab
// @vita: yes
// Opens `path` for writing (CREATE_ALWAYS); returns handle or nullptr.
extern "C" void* CL_CDECL CL_CreateWriteFile(const char* path) {
  return cl_plat_file_open_write(path);
}

// 0x00402920 FUN_00402920
// @verified: emu_ab
// @vita: yes
// Writes exact `bytes` to file handle; returns 1 on full write, 0 on error.
extern "C" uint8_t CL_CDECL CL_WriteFileExact(void* handle, const void* buf, uint32_t bytes) {
  uint32_t written = 0;
  if (!cl_plat_file_write(handle, buf, bytes, &written)) { /* 0x40293d: test %eax,%eax; jne 0x402943 */
    return 0;
  }
  return (written == bytes) ? 1 : 0;
}

// 0x00402950 FUN_00402950
// @verified: emu_ab
// @vita: yes
// Closes a file handle.
extern "C" void CL_CDECL CL_CloseFileHandle(void* handle) {
  cl_plat_file_close(handle);
}

// 0x004027e0 FUN_004027e0
// @verified: emu_ab
// @vita: yes
// Reads entire file `path` into `dst_buf`; reports file error on read/close failure.
extern "C" uint32_t CL_CDECL CL_ReadEntireFile(const char* path, void* dst_buf) {
  void* h = cl_plat_file_open_read(path);
  if (h == nullptr) { /* 0x402802: cmp $0xffffffff,%esi; jne 0x40280d */
    return 0;
  }
  const uint32_t sz = cl_plat_file_size(h);
  if (sz == 0xFFFFFFFFU) {
    cl_plat_file_close(h);
    CL_ReportFileError(nullptr, path);
    return 0;
  }
  uint32_t bytes_read = 0;
  if (!cl_plat_file_read(h, dst_buf, sz, &bytes_read) || bytes_read != sz) { /* 0x402842: test %eax,%eax; jne 0x402856 */
    cl_plat_file_close(h);
    CL_ReportFileError(nullptr, path);
    return 0;
  }
  if (!cl_plat_file_close(h)) { /* 0x402874: test %eax,%eax; jne 0x402888 */
    CL_ReportFileError(nullptr, path);
    return 0;
  }
  return 1;
}

// 0x00402dd0 FUN_00402dd0
// @verified: emu_ab
// @vita: yes
// Checks whether [dst_addr, dst_addr + size) fits inside or lies outside the 0x10a000-byte static arena.
extern "C" uint8_t CL_CDECL CL_ValidateStaticBufferFit(uintptr_t dst_addr, uint32_t size) {
  const uintptr_t base = CL_GLOBAL_VAR(uintptr_t, g_StaticArenaBase, 0x006320ec);
  if (dst_addr < base || dst_addr >= base + 0x10a000U || size <= 0x10a000U) {
    return 1;
  }
  return 0;
}

// 0x00403e70 FUN_00403e70
// @verified: emu_ab
// @vita: yes
// Checks whether MOVIE/PROLOGUE.MPG exists and is non-empty.
extern "C" uint8_t CL_CDECL CL_HasPrologueMovie(void) {
  return (CL_GetFileSize("MOVIE\\PROLOGUE.MPG") != 0) ? 1 : 0;
}

// 0x004ef6f0 FUN_004ef6f0
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_VfsGetFileSize(const char* path) {
  return CL_GetFileSize(path);
}

// 0x004ef700 FUN_004ef700
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_VfsReadFile(const char* path, void* dst_buf) {
  const uint32_t sz = CL_GetFileSize(path);
  if (!CL_ValidateStaticBufferFit(reinterpret_cast<uintptr_t>(dst_buf), sz)) { /* 0x4ef71a: test %al,%al; jne 0x4ef724 */
    return -1;
  }
  if (CL_ReadEntireFile(path, dst_buf) == 0) {
    return -1;
  }
  return static_cast<int32_t>(CL_GetFileSize(path));
}

} // namespace cl_decomp
