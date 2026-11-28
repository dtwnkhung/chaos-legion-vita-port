#include "cl_types.h"
#include "cl_globals.h"
#include "cl_platform.h"
#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

namespace cl_decomp {

extern "C" uint32_t CL_CDECL CL_GetFileSize(const char* path);
extern "C" void     CL_CDECL CL_SetStartupError(const char* title, const char* msg);
extern "C" uintptr_t CL_CDECL CL_D3D_SetActiveTexture(uintptr_t tex_entry_handle);
extern "C" void     CL_CDECL CL_Vec3_Normalize(float* out, const float* in);
extern "C" float    CL_CDECL CL_Math_IdentityF32(float v);                              // 0x00541450
extern "C" uint32_t CL_CDECL CL_Color_MaxRgbChannel(uint32_t rgb);                      // 0x00541460
extern "C" uint16_t CL_CDECL CL_Color_MaxRgb444Channel(uint16_t rgb444);                // 0x005414a0
extern "C" uint16_t CL_CDECL CL_Tex_ReadU16(const uint16_t* p);                         // 0x00541a60
extern "C" uint32_t CL_CDECL CL_Tex_ReadU32(const uint32_t* p);                         // 0x00541a70
extern "C" void     CL_CDECL CL_Tex_ReadPaletteRgb(const void* info, uint8_t* out, uint8_t idx); // 0x00541aa0

namespace {

// helper: portable ASCII case-insensitive string compare
int ascii_stricmp(const char* a, const char* b) {
  while (*a && *b) {
    int ca = tolower(static_cast<unsigned char>(*a));
    int cb = tolower(static_cast<unsigned char>(*b));
    if (ca != cb) return ca - cb;
    ++a;
    ++b;
  }
  return tolower(static_cast<unsigned char>(*a)) - tolower(static_cast<unsigned char>(*b));
}

// helper: portable ASCII case-insensitive substring check
bool contains_substr_icase(const char* haystack, const char* needle) {
  if (!haystack || !needle) return false;
  size_t nlen = strlen(needle);
  if (nlen == 0) return true;
  for (const char* p = haystack; *p; ++p) {
    size_t i = 0;
    while (i < nlen && p[i] &&
           tolower(static_cast<unsigned char>(p[i])) == tolower(static_cast<unsigned char>(needle[i]))) {
      ++i;
    }
    if (i == nlen) return true;
  }
  return false;
}

struct CLLockedRect {
  int32_t pitch;
  void*   bits;
};

#if defined(CL_WIN32_HOOK)
using CLTexData = uint8_t;
#else
struct CLTexListNode {
  uint32_t prev;
  uint32_t next;
  uint32_t data;
  int32_t  ref_count;
};
static_assert(sizeof(CLTexListNode) == 16U, "CLTexListNode must match 16-byte x86 layout");

struct CLTexData {
  uint8_t  pad0[8];
  char     path[256];      // +0x08
  char     aux_path[256];  // +0x108
  uint32_t flags;          // +0x208
  uint32_t mem_ptr;        // +0x20c (ptr32 encoded)
  uint32_t mem_size;       // +0x210
  uint32_t pad214[2];      // +0x214..+0x21b
  uint32_t mip_param;      // +0x21c
  void*    d3d_tex;        // +0x220
  void*    pal_ptr;        // +0x224
};
static_assert(offsetof(CLTexData, d3d_tex) == 0x220U, "CLTexData::d3d_tex must stay at +0x220");

// helper: sync sentinel head with g_TexCacheHead
inline CLTexListNode* tex_cache_head_node() {
  uint32_t* root = cl_globals::g_TexCacheRoot_01b4e068;
  if (cl_globals::g_TexCacheHead == 0U) {
    root[1] = 0U;
  } else if (root[1] == 0U) {
    root[1] = cl_ptr32_encode(reinterpret_cast<void*>(cl_globals::g_TexCacheHead));
  }
  return cl_ptr32_decode<CLTexListNode>(root[1]);
}

// helper: mirror sentinel head back into g_TexCacheHead
inline void tex_cache_sync_head() {
  cl_globals::g_TexCacheHead = reinterpret_cast<uintptr_t>(
      cl_ptr32_decode<void>(cl_globals::g_TexCacheRoot_01b4e068[1]));
}
#endif

} // namespace

// 0x005459d0 FUN_005459d0 (CL_List_Prepend)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_List_Prepend(void* list_head_pair, void* node_ptr) {
  uint32_t* pair = reinterpret_cast<uint32_t*>(list_head_pair);
  uint32_t* node = reinterpret_cast<uint32_t*>(node_ptr);
  const uint32_t cur_head = pair[1];
  const uint32_t node_h = cl_ptr32_encode(node);
  node[0] = cl_ptr32_encode(pair);
  node[1] = cur_head;
  if (cur_head != 0U) {
    *cl_ptr32_decode<uint32_t>(cur_head) = node_h;
  }
  pair[1] = node_h;
}

// 0x005459f0 FUN_005459f0 (CL_List_Unlink)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_List_Unlink(void* node_ptr) {
  uint32_t* node = reinterpret_cast<uint32_t*>(node_ptr);
  if (node[0] != 0U) {
    cl_ptr32_decode<uint32_t>(node[0])[1] = node[1];
  }
  if (node[1] != 0U) {
    cl_ptr32_decode<uint32_t>(node[1])[0] = node[0];
  }
}

// 0x005413b0 FUN_005413b0
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t CL_CDECL CL_TexSlot_FilterMismatch(int32_t a, int32_t b) {
  if (CL_GLOBAL_VAR(uint32_t, g_D3DTexPixelMode, 0x00b4dd20) != 2U) {
    return 0;
  }
  if (a == 6 || b == 6) {
    return (a != b) ? 1 : 0;
  }
  return 0;
}

// 0x00542300 FUN_00542300 (CL_Path_BasenameInPlace)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Path_BasenameInPlace(char* path) {
  char* slash = strrchr(path, '\\');
  if (slash != nullptr) { // 0x542310: test %eax,%eax; je 0x542338
    memmove(path, slash + 1, strlen(slash + 1) + 1);
  }
}

// 0x005424e0 FUN_005424e0 (CL_TexObj_GetD3DTex)
// @verified: emu_ab
// @vita: yes
extern "C" void* CL_CDECL CL_TexObj_GetD3DTex(void* tex_entry) {
  if (!tex_entry) return nullptr; // 0x5424e4: test %eax,%eax; je 0x5424ef
#if defined(CL_WIN32_HOOK)
  return *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(tex_entry) + 0x220);
#else
  return reinterpret_cast<CLTexData*>(tex_entry)->d3d_tex;
#endif
}

// 0x005428b0 FUN_005428b0 (CL_TexMgr_SetUseDirectPath)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_TexMgr_SetUseDirectPath(uint32_t enable) {
  CL_GLOBAL_VAR(uint32_t, g_TexCacheUseDirectPath, 0x01b4e184) = enable;
}

// 0x005423c0 FUN_005423c0 (CL_TexData_Release)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_TexData_Release(void* tex_data) {
#if defined(CL_WIN32_HOOK)
  uint8_t* td = reinterpret_cast<uint8_t*>(tex_data);
  void** p_tex = reinterpret_cast<void**>(td + 0x220);
  if (*p_tex != nullptr) { // 0x5423cb: test %eax,%eax; je 0x5423df
    void** vt = *reinterpret_cast<void***>(*p_tex);
    typedef uint32_t (CL_STDCALL *PFN_Release)(void*);
    reinterpret_cast<PFN_Release>(vt[2])(*p_tex);
    *p_tex = nullptr;
  }
  void** p_pal = reinterpret_cast<void**>(td + 0x224);
  if (*p_pal != nullptr) { // 0x5423e5: test %eax,%eax; je 0x5423fc
    CL_ORIG_CALL(void, CL_CDECL, cl_free, 0x0057d6c2, void*)(*p_pal);
    *p_pal = nullptr;
  }
#else
  CLTexData* td = reinterpret_cast<CLTexData*>(tex_data);
  if (td->d3d_tex != nullptr) { // 0x5423cb: test %eax,%eax; je 0x5423df
    void** vt = *reinterpret_cast<void***>(td->d3d_tex);
    typedef uint32_t (CL_STDCALL *PFN_Release)(void*);
    reinterpret_cast<PFN_Release>(vt[2])(td->d3d_tex);
    td->d3d_tex = nullptr;
  }
  if (td->pal_ptr != nullptr) { // 0x5423e5: test %eax,%eax; je 0x5423fc
    free(td->pal_ptr);
    td->pal_ptr = nullptr;
  }
#endif
}

// 0x005424d0 FUN_005424d0
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_TexEntry_FreeData(void* tex_data) {
  CL_TexData_Release(tex_data);
}

// 0x005413e0 FUN_005413e0 (CL_Tex_PackNormalHeightARGB)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Tex_PackNormalHeightARGB(const float* n, float h) {
  const float s254 = static_cast<float>(254);
  const float one = static_cast<float>(1);
  const float s127 = static_cast<float>(127);
  const float b128 = static_cast<float>(128);
  const int32_t ia = static_cast<int32_t>(h * s254 + one);
  const int32_t ir = static_cast<int32_t>(n[0] * s127 + b128);
  const int32_t ig = static_cast<int32_t>(n[1] * s127 + b128);
  const int32_t ib = static_cast<int32_t>(n[2] * s127 + b128);
  return static_cast<uint32_t>(ib + ((ia * 0x100 + ir) * 0x100 + ig) * 0x100);
}

// 0x005414e0 FUN_005414e0 (CL_Tex_GenerateNormalMap)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Tex_GenerateNormalMap(void* d3d_tex) {
  void** vt = *reinterpret_cast<void***>(d3d_tex);
  typedef uint32_t (CL_STDCALL *PFN_GetLevelCount)(void*);
  typedef int32_t (CL_STDCALL *PFN_GetLevelDesc)(void*, uint32_t, void*);
  typedef int32_t (CL_STDCALL *PFN_LockRect)(void*, uint32_t, void*, const void*, uint32_t);
  typedef int32_t (CL_STDCALL *PFN_UnlockRect)(void*, uint32_t);
  const uint32_t levels = reinterpret_cast<PFN_GetLevelCount>(vt[13])(d3d_tex);
  for (uint32_t lv = 0U; lv < levels; ++lv) {
    uint32_t desc[8]{};
    CLLockedRect lrect{};
    reinterpret_cast<PFN_GetLevelDesc>(vt[14])(d3d_tex, lv, desc);
    reinterpret_cast<PFN_LockRect>(vt[16])(d3d_tex, lv, &lrect, nullptr, 0U);
    const uint32_t w = desc[6];
    const uint32_t h = desc[7];
    const uint32_t pitch = static_cast<uint32_t>(lrect.pitch) & 0xfffffffcU;
    uint32_t* px = reinterpret_cast<uint32_t*>(lrect.bits);
    for (uint32_t y = 0U; y < h; ++y) {
      const float fy = static_cast<float>(y);
      const float step = static_cast<float>(lv + 1U) * 0.5f;
      const float dy = (step + fy) - fy;
      for (uint32_t x = 0U; x < w; ++x) {
        const uint32_t c0 = *px;
        const uint32_t cx = (x + 1U < w) ? px[1] : c0;
        const uint32_t cy = (y + 1U < h) ? *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(px) + pitch) : c0;
        const float h0 = CL_Math_IdentityF32(static_cast<float>(CL_Color_MaxRgbChannel(c0)) * 0.003921569f);
        const float hx = CL_Math_IdentityF32(static_cast<float>(CL_Color_MaxRgbChannel(cx)) * 0.003921569f);
        const float hy = CL_Math_IdentityF32(static_cast<float>(CL_Color_MaxRgbChannel(cy)) * 0.003921569f);
        const float fx = static_cast<float>(x);
        const float dx = (step + fx) - fx;
        float n[3] = { -(hx - h0) * dy, -(hy - h0) * dx, dy * dx };
        CL_Vec3_Normalize(n, n);
        *px = CL_Tex_PackNormalHeightARGB(n, h0);
        ++px;
      }
    }
    reinterpret_cast<PFN_UnlockRect>(vt[17])(d3d_tex, lv);
  }
}

// 0x005417d0 FUN_005417d0 (CL_Tex_CopyAlpha_A8R8G8B8)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Tex_CopyAlpha_A8R8G8B8(void* dst_tex, void* src_tex) {
  void** dvt = *reinterpret_cast<void***>(dst_tex);
  void** svt = *reinterpret_cast<void***>(src_tex);
  typedef int32_t (CL_STDCALL *PFN_GetLevelDesc)(void*, uint32_t, void*);
  typedef int32_t (CL_STDCALL *PFN_LockRect)(void*, uint32_t, void*, const void*, uint32_t);
  typedef int32_t (CL_STDCALL *PFN_UnlockRect)(void*, uint32_t);
  uint32_t ddesc[8]{}, sdesc[8]{};
  CLLockedRect dlr{}, slr{};
  reinterpret_cast<PFN_GetLevelDesc>(dvt[14])(dst_tex, 0U, ddesc);
  reinterpret_cast<PFN_LockRect>(dvt[16])(dst_tex, 0U, &dlr, nullptr, 0U);
  reinterpret_cast<PFN_GetLevelDesc>(svt[14])(src_tex, 0U, sdesc);
  reinterpret_cast<PFN_LockRect>(svt[16])(src_tex, 0U, &slr, nullptr, 0U);
  if (ddesc[6] == sdesc[6] && ddesc[7] == sdesc[7]) {
    uint32_t* dp = reinterpret_cast<uint32_t*>(dlr.bits);
    const uint32_t* sp = reinterpret_cast<const uint32_t*>(slr.bits);
    const uint32_t cnt = ddesc[6] * ddesc[7];
    for (uint32_t i = 0U; i < cnt; ++i) {
      dp[i] = ((sp[i] & 0xffff0000U) << 8) | (dp[i] & 0xffffffU);
    }
  }
  reinterpret_cast<PFN_UnlockRect>(dvt[17])(dst_tex, 0U);
  reinterpret_cast<PFN_UnlockRect>(svt[17])(src_tex, 0U);
}

// 0x005418a0 FUN_005418a0 (CL_Tex_CopyAlpha_A4R4G4B4)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Tex_CopyAlpha_A4R4G4B4(void* dst_tex, void* src_tex) {
  void** dvt = *reinterpret_cast<void***>(dst_tex);
  void** svt = *reinterpret_cast<void***>(src_tex);
  typedef int32_t (CL_STDCALL *PFN_GetLevelDesc)(void*, uint32_t, void*);
  typedef int32_t (CL_STDCALL *PFN_LockRect)(void*, uint32_t, void*, const void*, uint32_t);
  typedef int32_t (CL_STDCALL *PFN_UnlockRect)(void*, uint32_t);
  uint32_t ddesc[8]{}, sdesc[8]{};
  CLLockedRect dlr{}, slr{};
  reinterpret_cast<PFN_GetLevelDesc>(dvt[14])(dst_tex, 0U, ddesc);
  reinterpret_cast<PFN_LockRect>(dvt[16])(dst_tex, 0U, &dlr, nullptr, 0U);
  reinterpret_cast<PFN_GetLevelDesc>(svt[14])(src_tex, 0U, sdesc);
  reinterpret_cast<PFN_LockRect>(svt[16])(src_tex, 0U, &slr, nullptr, 0U);
  if (ddesc[6] == sdesc[6] && ddesc[7] == sdesc[7]) {
    uint16_t* dp = reinterpret_cast<uint16_t*>(dlr.bits);
    const uint16_t* sp = reinterpret_cast<const uint16_t*>(slr.bits);
    const uint32_t cnt = ddesc[6] * ddesc[7];
    for (uint32_t i = 0U; i < cnt; ++i) {
      dp[i] = static_cast<uint16_t>(((sp[i] & 0xff00U) << 4) | (dp[i] & 0xfffU));
    }
  }
  reinterpret_cast<PFN_UnlockRect>(dvt[17])(dst_tex, 0U);
  reinterpret_cast<PFN_UnlockRect>(svt[17])(src_tex, 0U);
}

// 0x00541980 FUN_00541980 (CL_Tex_CopyAlpha_A1R5G5B5)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Tex_CopyAlpha_A1R5G5B5(void* dst_tex, void* src_tex) {
  void** dvt = *reinterpret_cast<void***>(dst_tex);
  void** svt = *reinterpret_cast<void***>(src_tex);
  typedef int32_t (CL_STDCALL *PFN_GetLevelDesc)(void*, uint32_t, void*);
  typedef int32_t (CL_STDCALL *PFN_LockRect)(void*, uint32_t, void*, const void*, uint32_t);
  typedef int32_t (CL_STDCALL *PFN_UnlockRect)(void*, uint32_t);
  uint32_t ddesc[8]{}, sdesc[8]{};
  CLLockedRect dlr{}, slr{};
  reinterpret_cast<PFN_GetLevelDesc>(dvt[14])(dst_tex, 0U, ddesc);
  reinterpret_cast<PFN_LockRect>(dvt[16])(dst_tex, 0U, &dlr, nullptr, 0U);
  reinterpret_cast<PFN_GetLevelDesc>(svt[14])(src_tex, 0U, sdesc);
  reinterpret_cast<PFN_LockRect>(svt[16])(src_tex, 0U, &slr, nullptr, 0U);
  if (ddesc[6] == sdesc[6] && ddesc[7] == sdesc[7]) {
    uint16_t* dp = reinterpret_cast<uint16_t*>(dlr.bits);
    const uint16_t* sp = reinterpret_cast<const uint16_t*>(slr.bits);
    const uint32_t cnt = ddesc[6] * ddesc[7];
    for (uint32_t i = 0U; i < cnt; ++i) {
      const uint16_t a = ((sp[i] & 0x7c00U) != 0U) ? 0x8000U : 0U;
      dp[i] = static_cast<uint16_t>(a | (dp[i] & 0x7fffU));
    }
  }
  reinterpret_cast<PFN_UnlockRect>(dvt[17])(dst_tex, 0U);
  reinterpret_cast<PFN_UnlockRect>(svt[17])(src_tex, 0U);
}

// 0x00541ae0 FUN_00541ae0 (CL_Bmp_ParseHeader)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Bmp_ParseHeader(const uint8_t* buf, uint32_t* out_hdr) {
  (void)CL_Tex_ReadU32(reinterpret_cast<const uint32_t*>(buf + 2));
  out_hdr[0] = CL_Tex_ReadU32(reinterpret_cast<const uint32_t*>(buf + 0x12));
  out_hdr[1] = CL_Tex_ReadU32(reinterpret_cast<const uint32_t*>(buf + 0x16));
  out_hdr[2] = static_cast<uint32_t>(CL_Tex_ReadU16(reinterpret_cast<const uint16_t*>(buf + 0x1c)));
  const uint32_t pix_off = CL_Tex_ReadU32(reinterpret_cast<const uint32_t*>(buf + 10));
  out_hdr[3] = cl_ptr32_encode(buf + pix_off);
  const uint32_t dib_sz = CL_Tex_ReadU32(reinterpret_cast<const uint32_t*>(buf + 0x0e));
  out_hdr[4] = cl_ptr32_encode(buf + 0x0e + dib_sz);
}

// 0x00541b80 FUN_00541b80 (CL_Bmp_LoadFileToBuf)
// @verified: emu_ab
// @vita: yes
extern "C" int16_t CL_CDECL CL_Bmp_LoadFileToBuf(const char* path, void* dst, int32_t max_bytes, int32_t* out_size) {
  FILE* fp = fopen(path, "rb");
  if (!fp) return -1; // 0x541b97: test %esi,%esi; jne 0x541bb0
  fseek(fp, 0, SEEK_SET);
  const long p0 = ftell(fp);
  fseek(fp, 0, SEEK_END);
  const long p1 = ftell(fp);
  *out_size = static_cast<int32_t>(p1 - p0);
  fseek(fp, 0, SEEK_SET);
  if (max_bytes < *out_size) {
    fclose(fp);
    return -1;
  }
  const size_t n = fread(dst, static_cast<size_t>(*out_size), 1U, fp);
  fclose(fp);
  return (n == 0U) ? -1 : 0;
}

// 0x00541c70 FUN_00541c70 (CL_Tex_ApplyColorKey)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Tex_ApplyColorKey(void* d3d_tex, uint32_t key_argb) {
  void** vt = *reinterpret_cast<void***>(d3d_tex);
  typedef int32_t (CL_STDCALL *PFN_GetLevelDesc)(void*, uint32_t, void*);
  typedef int32_t (CL_STDCALL *PFN_LockRect)(void*, uint32_t, void*, const void*, uint32_t);
  typedef int32_t (CL_STDCALL *PFN_UnlockRect)(void*, uint32_t);
  uint32_t desc[8]{};
  CLLockedRect lr{};
  reinterpret_cast<PFN_GetLevelDesc>(vt[14])(d3d_tex, 0U, desc);
  const uint32_t fmt = desc[0];
  if (fmt == 0x1aU) {
    key_argb = (((key_argb >> 16) & 0xf0U) + 0xf00U) * 0x10U + ((key_argb & 0xffU) >> 4) + ((key_argb >> 8) & 0xf0U);
  } else if (fmt == 0x19U) {
    key_argb = ((key_argb & 0xffU) >> 3) + ((((key_argb >> 16) & 0xf8U) + 0x100U) * 0x20U + ((key_argb >> 8) & 0xf8U)) * 4U;
  } else if (fmt != 0x15U) {
    return 0x80004005U;
  }
  if (reinterpret_cast<PFN_LockRect>(vt[16])(d3d_tex, 0U, &lr, nullptr, 0U) < 0) return 0x80004005U;
  const uint32_t cnt = desc[6] * desc[7];
  if (fmt == 0x15U) {
    uint32_t* p = reinterpret_cast<uint32_t*>(lr.bits);
    for (uint32_t i = 0U; i < cnt; ++i) {
      if (p[i] == key_argb) p[i] = key_argb & 0xffffffU;
    }
  } else {
    uint16_t* p = reinterpret_cast<uint16_t*>(lr.bits);
    for (uint32_t i = 0U; i < cnt; ++i) {
      if (p[i] == static_cast<uint16_t>(key_argb)) p[i] = 0U;
    }
  }
  reinterpret_cast<PFN_UnlockRect>(vt[17])(d3d_tex, 0U);
  return 0U;
}

// 0x00541da0 FUN_00541da0 (CL_Tex_ApplyMaxRgbAlpha)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Tex_ApplyMaxRgbAlpha(void* d3d_tex) {
  void** vt = *reinterpret_cast<void***>(d3d_tex);
  typedef int32_t (CL_STDCALL *PFN_GetLevelDesc)(void*, uint32_t, void*);
  typedef int32_t (CL_STDCALL *PFN_LockRect)(void*, uint32_t, void*, const void*, uint32_t);
  typedef int32_t (CL_STDCALL *PFN_UnlockRect)(void*, uint32_t);
  uint32_t desc[8]{};
  CLLockedRect lr{};
  reinterpret_cast<PFN_GetLevelDesc>(vt[14])(d3d_tex, 0U, desc);
  if (reinterpret_cast<PFN_LockRect>(vt[16])(d3d_tex, 0U, &lr, nullptr, 0U) < 0) return 0x80004005U;
  const uint32_t cnt = desc[6] * desc[7];
  if (desc[0] == 0x15U) {
    uint32_t* p = reinterpret_cast<uint32_t*>(lr.bits);
    for (uint32_t i = 0U; i < cnt; ++i) {
      p[i] = (CL_Color_MaxRgbChannel(p[i]) << 24) | (p[i] & 0xffffffU);
    }
  } else {
    uint16_t* p = reinterpret_cast<uint16_t*>(lr.bits);
    for (uint32_t i = 0U; i < cnt; ++i) {
      p[i] = static_cast<uint16_t>((CL_Color_MaxRgb444Channel(p[i]) << 12) | (p[i] & 0xfffU));
    }
  }
  reinterpret_cast<PFN_UnlockRect>(vt[17])(d3d_tex, 0U);
  return 0U;
}

// 0x00542380 FUN_00542380 (CL_D3DX_CreateTextureFromMemory)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3DX_CreateTextureFromMemory(
    void* d3d_dev, const void* mem_ptr, uint32_t mem_size, void** out_tex,
    uint32_t fmt, uint32_t mip_param, void* pal_out) {
#if defined(CL_WIN32_HOOK)
  CL_ORIG_CALL(void, CL_CDECL, d3dx_mem, 0x005112e5,
               void*, const void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t,
               uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, void*, void**)(
      d3d_dev, mem_ptr, mem_size, 0xffffffffU, 0xffffffffU, mip_param, 0U, fmt,
      1U, 1U, 0x70004U, 0U, 0U, pal_out, out_tex);
#else
  (void)d3d_dev;
  (void)fmt;
  (void)mip_param;
  (void)pal_out;
  if (out_tex) {
    (void)cl_plat_d3d_create_texture_from_memory(mem_ptr, mem_size, out_tex);
  }
#endif
}

// 0x00542340 FUN_00542340 (CL_D3DX_CreateTextureFromFile)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3DX_CreateTextureFromFile(
    void* d3d_dev, const char* path, void** out_tex, uint32_t fmt, uint32_t mip_param, void* pal_out) {
#if defined(CL_WIN32_HOOK)
  CL_ORIG_CALL(void, CL_CDECL, d3dx_load, 0x00511325,
               void*, const char*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t,
               uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, void*, void**)(
      d3d_dev, path, 0xffffffffU, 0xffffffffU, mip_param, 0U, fmt,
      1U, 1U, 0x70004U, 0U, 0U, pal_out, out_tex);
#else
  (void)d3d_dev;
  (void)fmt;
  (void)mip_param;
  (void)pal_out;
  if (out_tex) {
    *out_tex = nullptr;
    cl_plat_d3d_create_texture_from_file(path, out_tex);
  }
#endif
}

// 0x00541e90 FUN_00541e90 (CL_TexData_Upload)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_TexData_Upload(void* tex_data) {
  uintptr_t dev_addr = CL_GLOBAL_VAR(uintptr_t, g_D3DDeviceGlobal, 0x00b4dbd0);
  if (dev_addr == 0) { // 0x541e9c: test %eax,%eax; jne 0x541eb7
    return 0;
  }

#if defined(CL_WIN32_HOOK)
  uint8_t* td = reinterpret_cast<uint8_t*>(tex_data);
  void** p_tex = reinterpret_cast<void**>(td + 0x220);
  const char* tex_path = reinterpret_cast<const char*>(td + 8);
  const char* aux_path = reinterpret_cast<const char*>(td + 0x108);
  const uint32_t flags = *reinterpret_cast<const uint32_t*>(td + 0x208);
  const void* mem_ptr = *reinterpret_cast<const void**>(td + 0x20c);
  const uint32_t mem_size = *reinterpret_cast<const uint32_t*>(td + 0x210);
  const uint32_t mip_param = *reinterpret_cast<const uint32_t*>(td + 0x21c);
  void** p_pal = reinterpret_cast<void**>(td + 0x224);
#else
  CLTexData* td = reinterpret_cast<CLTexData*>(tex_data);
  void** p_tex = &td->d3d_tex;
  const char* tex_path = td->path;
  const char* aux_path = td->aux_path;
  const uint32_t flags = td->flags;
  const void* mem_ptr = cl_ptr32_decode<const void>(td->mem_ptr);
  const uint32_t mem_size = td->mem_size;
  const uint32_t mip_param = td->mip_param;
  void** p_pal = &td->pal_ptr;
#endif

  const bool was_null = (*p_tex == nullptr); // 0x541ecd: test %eax,%eax; jne 0x541edd
  uint32_t fmt = 0x15U;
  if (CL_GLOBAL_VAR(uint32_t, g_D3DTexFmtFlag0, 0x00b4dc08) == 0) {
    if (CL_GLOBAL_VAR(uint32_t, g_D3DTexFmtFlag1, 0x00b4dc0c) == 0 &&
        CL_GLOBAL_VAR(uint32_t, g_D3DTexFmtFlag2, 0x00b4dc10) != 0) {
      fmt = 0x19U;
    } else {
      fmt = 0x1aU;
      if (aux_path[0] == '\0' &&
          !contains_substr_icase(tex_path, "_alpha_") &&
          contains_substr_icase(tex_path, ".bmp")) {
        fmt = 0x19U;
      }
    }
  }
  if (flags == 9999U) {
    fmt = 0x29U;
#if defined(CL_WIN32_HOOK)
      *p_pal = CL_ORIG_CALL(void*, CL_CDECL, cl_malloc, 0x0057d6c8, uint32_t)(0x400U);
#else
      *p_pal = malloc(0x400U);
#endif
  }

  if (*p_tex == nullptr) { // 0x541f68: cmpl $0x0,(%esi); jne 0x542027
    if (mem_ptr == nullptr) { // 0x541f77: test %eax,%eax; je 0x541fa7
      char base_name[256]{};
      snprintf(base_name, sizeof(base_name), "%s", tex_path);
      CL_Path_BasenameInPlace(base_name);
      char full_path[520]{};
      const char* base_dir = CL_GLOBAL_PTR(char, g_TexBaseDir, 0x01b4e078);
      if (base_dir[0] != '\0') {
        snprintf(full_path, sizeof(full_path), "%s%s", base_dir, base_name);
        CL_D3DX_CreateTextureFromFile(
            reinterpret_cast<void*>(dev_addr), full_path, p_tex, fmt, mip_param, *p_pal);
      }
    } else {
      CL_D3DX_CreateTextureFromMemory(
          reinterpret_cast<void*>(dev_addr), mem_ptr, mem_size, p_tex, fmt, mip_param, *p_pal);
    }
  }

  if (CL_GLOBAL_VAR(uint32_t, g_TexCacheUseDirectPath, 0x01b4e184) != 0 && *p_tex == nullptr) { // 0x542030: cmpl $0x0,(%esi); jne 0x542057
    CL_D3DX_CreateTextureFromFile(
        reinterpret_cast<void*>(dev_addr), tex_path, p_tex, fmt, mip_param, *p_pal);
  }
  if (*p_tex == nullptr || !was_null) { // 0x542059: test %eax,%eax; je 0x5422e9
    return 0U;
  }

  if (strstr(tex_path, "_col_p") != nullptr) { // 0x542093: test %eax,%eax; je 0x54212c
    uint8_t* bmp_buf = CL_GLOBAL_PTR(uint8_t, g_TexBmpTmpBuf_00b4dd38, 0x00b4dd38);
    uint32_t* bmp_hdr = CL_GLOBAL_PTR(uint32_t, g_TexBmpHdr_01b4de40, 0x01b4de40);
    int32_t fsize = 0;
#if defined(CL_WIN32_HOOK)
    const int32_t max_sz = 0x01000080;
#else
    const int32_t max_sz = 0x10000;
#endif
    if (CL_Bmp_LoadFileToBuf(tex_path, bmp_buf, max_sz, &fsize) == 0) {
      bmp_hdr[5] = static_cast<uint32_t>(fsize);
      CL_Bmp_ParseHeader(bmp_buf, bmp_hdr);
      if (bmp_hdr[2] < 9U) {
        uint8_t rgb[4]{};
        CL_Tex_ReadPaletteRgb(bmp_hdr, rgb, 0U);
        const uint32_t key = 0xff000000U | (static_cast<uint32_t>(rgb[2]) << 16) |
                             (static_cast<uint32_t>(rgb[1]) << 8) | static_cast<uint32_t>(rgb[0]);
        CL_Tex_ApplyColorKey(*p_tex, key);
      }
    }
  } else if (strstr(tex_path, "_col_b") != nullptr) { // 0x54213a: test %eax,%eax; je 0x542154
    CL_Tex_ApplyColorKey(*p_tex, 0xff000000U);
  } else if (strstr(tex_path, "_alpha_s") != nullptr) { // 0x542162: test %eax,%eax; je 0x542175
    CL_Tex_ApplyMaxRgbAlpha(*p_tex);
  }

  if (fmt == 0x15U && flags == 6U) {
    CL_Tex_GenerateNormalMap(*p_tex);
  }

  if (aux_path[0] != '\0' && strcmp(tex_path, aux_path) != 0) {
    char aux_base[256]{};
    snprintf(aux_base, sizeof(aux_base), "%s", aux_path);
    CL_Path_BasenameInPlace(aux_base);
    char aux_full[520]{};
    const char* base_dir = CL_GLOBAL_PTR(char, g_TexBaseDir, 0x01b4e078);
    snprintf(aux_full, sizeof(aux_full), "%s%s", base_dir, aux_base);
    void* aux_tex = nullptr;
    CL_D3DX_CreateTextureFromFile(
        reinterpret_cast<void*>(dev_addr), aux_full, &aux_tex, fmt, mip_param, *p_pal);
    if (CL_GLOBAL_VAR(uint32_t, g_TexCacheUseDirectPath, 0x01b4e184) != 0 && aux_tex == nullptr) { // 0x542273: test %eax,%eax; jne 0x5422a2
      CL_D3DX_CreateTextureFromFile(
          reinterpret_cast<void*>(dev_addr), aux_path, &aux_tex, fmt, mip_param, *p_pal);
    }
    if (aux_tex != nullptr) { // 0x54229e: test %eax,%eax; je 0x5422e9
      if (fmt == 0x15U) {
        CL_Tex_CopyAlpha_A8R8G8B8(*p_tex, aux_tex);
      } else if (fmt == 0x1aU) {
        CL_Tex_CopyAlpha_A4R4G4B4(*p_tex, aux_tex);
      } else if (fmt == 0x19U) {
        CL_Tex_CopyAlpha_A1R5G5B5(*p_tex, aux_tex);
      }
      void** avt = *reinterpret_cast<void***>(aux_tex);
      typedef uint32_t (CL_STDCALL *PFN_Release)(void*);
      reinterpret_cast<PFN_Release>(avt[2])(aux_tex);
    }
  }
  return 0U;
}

// 0x00542400 FUN_00542400 (CL_TexData_InitAndLoad)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_TexData_InitAndLoad(
    void* tex_data, const char* path, const char* aux_path, uint32_t flags, uint32_t mip_param) {
#if defined(CL_WIN32_HOOK)
  uint8_t* td = reinterpret_cast<uint8_t*>(tex_data);
  *reinterpret_cast<uint32_t*>(td + 0x208) = flags;
  snprintf(reinterpret_cast<char*>(td + 8), 256, "%s", path ? path : "");
  if (aux_path != nullptr) { // 0x542439: test %edi,%edi; je 0x542460
    snprintf(reinterpret_cast<char*>(td + 0x108), 256, "%s", aux_path);
  }
  *reinterpret_cast<uint32_t*>(td + 0x21c) = mip_param;
#else
  CLTexData* td = reinterpret_cast<CLTexData*>(tex_data);
  td->flags = flags;
  snprintf(td->path, sizeof(td->path), "%s", path ? path : "");
  if (aux_path != nullptr) { // 0x542439: test %edi,%edi; je 0x542460
    snprintf(td->aux_path, sizeof(td->aux_path), "%s", aux_path);
  }
  td->mip_param = mip_param;
#endif
  CL_TexData_Upload(tex_data);
  return 1;
}

// 0x005428c0 FUN_005428c0 (CL_TexEntry_Alloc)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_TexEntry_Alloc(
    void* node_ptr, const char* path, const char* aux_path, uint32_t flags, uint32_t mip_param) {
#if defined(CL_WIN32_HOOK)
  uint32_t* node = reinterpret_cast<uint32_t*>(node_ptr);
  if (node[2] != 0) return 0;
  void* td = CL_ORIG_CALL(void*, CL_CDECL, cl_malloc, 0x0057d6c8, uint32_t)(0x228U);
  if (!td) return 0; // 0x5428e1: test %edi,%edi; jne 0x5428eb
  memset(td, 0, 0x228U);
  node[2] = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(td));
  CL_TexData_InitAndLoad(td, path, aux_path, flags, mip_param);
  node[3] = 1;
  return 1;
#else
  CLTexListNode* node = reinterpret_cast<CLTexListNode*>(node_ptr);
  if (node->data != 0U) return 0;
  void* td = calloc(1, sizeof(CLTexData));
  if (!td) return 0; // 0x5428e1: test %edi,%edi; jne 0x5428eb
  node->data = cl_ptr32_encode(td);
  CL_TexData_InitAndLoad(td, path, aux_path, flags, mip_param);
  node->ref_count = 1;
  return 1;
#endif
}

// 0x00542990 FUN_00542990 (CL_TexEntry_Destroy)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_TexEntry_Destroy(void* node_ptr) {
#if defined(CL_WIN32_HOOK)
  uint32_t* node = reinterpret_cast<uint32_t*>(node_ptr);
  if (node[2] != 0) {
    CL_TexEntry_FreeData(reinterpret_cast<void*>(node[2]));
    if (node[2] != 0) {
      CL_ORIG_CALL(void, CL_CDECL, cl_free, 0x0057d6c2, void*)(reinterpret_cast<void*>(node[2]));
      node[2] = 0;
    }
  }
#else
  CLTexListNode* node = reinterpret_cast<CLTexListNode*>(node_ptr);
  if (node->data != 0U) {
    void* td = cl_ptr32_decode<void>(node->data);
    CL_TexEntry_FreeData(td);
    free(td);
    node->data = 0U;
  }
#endif
}

// 0x005429d0 FUN_005429d0 (CL_TexCache_FindOrCreate)
// @verified: emu_ab
// @vita: yes
extern "C" void* CL_CDECL CL_TexCache_FindOrCreate(
    const char* path, const char* aux_path, uint32_t flags, uint32_t mip_param) {
#if defined(CL_WIN32_HOOK)
  uint32_t* node = *reinterpret_cast<uint32_t**>(0x01b4e06c);
  while (node != nullptr) { // 0x5429de: test %ebp,%ebp; je 0x542a82
    uint8_t* td = reinterpret_cast<uint8_t*>(node[2]);
    if (CL_TexSlot_FilterMismatch(static_cast<int32_t>(flags),
                                  *reinterpret_cast<int32_t*>(td + 0x208)) == 0 &&
        strcmp(path, reinterpret_cast<const char*>(td + 8)) == 0 &&
        (aux_path == nullptr || strcmp(aux_path, reinterpret_cast<const char*>(td + 0x108)) == 0)) { // 0x542a38: test %ebx,%ebx; je 0x542a7e
      node[3] += 1;
      return td;
    }
    node = reinterpret_cast<uint32_t*>(node[1]);
  }
  uint32_t* fresh = reinterpret_cast<uint32_t*>(
      CL_ORIG_CALL(void*, CL_CDECL, cl_malloc, 0x0057d6c8, uint32_t)(0x10U));
  if (!fresh) return nullptr; // 0x542a8e: test %esi,%esi; jne 0x542a97
  memset(fresh, 0, 0x10U);
  CL_TexEntry_Alloc(fresh, path, aux_path, flags, mip_param);
  CL_List_Prepend(reinterpret_cast<void*>(0x01b4e068), fresh);
  *reinterpret_cast<uint32_t*>(0x01b4e17c) += 1U;
  return reinterpret_cast<void*>(fresh[2]);
#else
  CLTexListNode* node = tex_cache_head_node();
  while (node != nullptr) { // 0x5429de: test %ebp,%ebp; je 0x542a82
    CLTexData* td = cl_ptr32_decode<CLTexData>(node->data);
    if (td &&
        CL_TexSlot_FilterMismatch(static_cast<int32_t>(flags), static_cast<int32_t>(td->flags)) == 0 &&
        strcmp(path, td->path) == 0 &&
        (aux_path == nullptr || strcmp(aux_path, td->aux_path) == 0)) { // 0x542a38: test %ebx,%ebx; je 0x542a7e
      node->ref_count += 1;
      return td;
    }
    node = cl_ptr32_decode<CLTexListNode>(node->next);
  }
  CLTexListNode* fresh = reinterpret_cast<CLTexListNode*>(calloc(1, sizeof(CLTexListNode)));
  if (!fresh) return nullptr; // 0x542a8e: test %esi,%esi; jne 0x542a97
  CL_TexEntry_Alloc(fresh, path, aux_path, flags, mip_param);
  CL_List_Prepend(cl_globals::g_TexCacheRoot_01b4e068, fresh);
  tex_cache_sync_head();
  cl_globals::g_TexCacheCount += 1U;
  return cl_ptr32_decode<void>(fresh->data);
#endif
}

// 0x00542af0 FUN_00542af0 (CL_TexCache_Load)
// @verified: emu_ab
// @vita: yes
extern "C" void* CL_CDECL CL_TexCache_Load(const char* path, const char* aux_path, uint32_t flags) {
  return CL_TexCache_FindOrCreate(path, aux_path, flags, 1U);
}

// 0x00542480 FUN_00542480 (CL_TexData_InitAndLoadMem)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_TexData_InitAndLoadMem(
    void* tex_data, const void* mem_ptr, uint32_t mem_size,
    uint32_t tag0, uint32_t tag1, uint32_t flags, uint32_t mip_param) {
#if defined(CL_WIN32_HOOK)
  uint8_t* td = reinterpret_cast<uint8_t*>(tex_data);
  *reinterpret_cast<uint32_t*>(td + 0x208) = flags;
  *reinterpret_cast<uintptr_t*>(td + 0x20c) = reinterpret_cast<uintptr_t>(mem_ptr);
  *reinterpret_cast<uint32_t*>(td + 0x210) = mem_size;
  *reinterpret_cast<uint32_t*>(td + 0x214) = tag0;
  *reinterpret_cast<uint32_t*>(td + 0x218) = tag1;
  *reinterpret_cast<uint32_t*>(td + 0x21c) = mip_param;
#else
  CLTexData* td = reinterpret_cast<CLTexData*>(tex_data);
  td->flags = flags;
  td->mem_ptr = cl_ptr32_encode(mem_ptr);
  td->mem_size = mem_size;
  td->pad214[0] = tag0;
  td->pad214[1] = tag1;
  td->mip_param = mip_param;
#endif
  CL_TexData_Upload(tex_data);
  return 1U;
}

// 0x00542920 FUN_00542920 (CL_TexEntry_AllocMem)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_TexEntry_AllocMem(
    void* node_ptr, const void* mem_ptr, uint32_t mem_size,
    uint32_t tag0, uint32_t tag1, uint32_t flags, uint32_t mip_param) {
#if defined(CL_WIN32_HOOK)
  uint32_t* node = reinterpret_cast<uint32_t*>(node_ptr);
  if (node[2] != 0) return 0U;
  void* td = CL_ORIG_CALL(void*, CL_CDECL, cl_malloc, 0x0057d6c8, uint32_t)(0x228U);
  if (!td) return 0U; // 0x542941: test %edi,%edi; jne 0x54294b
  memset(td, 0, 0x228U);
  node[2] = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(td));
  CL_TexData_InitAndLoadMem(td, mem_ptr, mem_size, tag0, tag1, flags, mip_param);
  node[3] = 1U;
  return 1U;
#else
  CLTexListNode* node = reinterpret_cast<CLTexListNode*>(node_ptr);
  if (node->data != 0U) return 0U;
  CLTexData* td = reinterpret_cast<CLTexData*>(calloc(1, sizeof(CLTexData)));
  if (!td) return 0U; // 0x542941: test %edi,%edi; jne 0x54294b
  node->data = cl_ptr32_encode(td);
  CL_TexData_InitAndLoadMem(td, mem_ptr, mem_size, tag0, tag1, flags, mip_param);
  node->ref_count = 1;
  return 1U;
#endif
}

// 0x00542b10 FUN_00542b10 (CL_TexCache_FindOrCreateMem)
// @verified: emu_ab
// @vita: yes
extern "C" void* CL_CDECL CL_TexCache_FindOrCreateMem(
    const void* mem_ptr, uint32_t mem_size,
    uint32_t tag0, uint32_t tag1, uint32_t flags, uint32_t mip_param) {
#if defined(CL_WIN32_HOOK)
  uint32_t* node = *reinterpret_cast<uint32_t**>(0x01b4e06c);
  while (node != nullptr) { // 0x542b26: test %esi,%esi; je 0x542b61
    uint8_t* td = reinterpret_cast<uint8_t*>(node[2]);
    if (CL_TexSlot_FilterMismatch(static_cast<int32_t>(flags),
                                  *reinterpret_cast<int32_t*>(td + 0x208)) == 0 &&
        *reinterpret_cast<uintptr_t*>(td + 0x20c) == reinterpret_cast<uintptr_t>(mem_ptr) &&
        *reinterpret_cast<uint32_t*>(td + 0x214) == tag0) {
      node[3] += 1;
      return td;
    }
    node = reinterpret_cast<uint32_t*>(node[1]);
  }
  uint32_t* fresh = reinterpret_cast<uint32_t*>(
      CL_ORIG_CALL(void*, CL_CDECL, cl_malloc, 0x0057d6c8, uint32_t)(0x10U));
  if (!fresh) return nullptr; // 0x542b6d: test %esi,%esi; jne 0x542b76
  memset(fresh, 0, 0x10U);
  CL_TexEntry_AllocMem(fresh, mem_ptr, mem_size, tag0, tag1, flags, mip_param);
  CL_List_Prepend(reinterpret_cast<void*>(0x01b4e068), fresh);
  *reinterpret_cast<uint32_t*>(0x01b4e17c) += 1U;
  return reinterpret_cast<void*>(fresh[2]);
#else
  CLTexListNode* node = tex_cache_head_node();
  while (node != nullptr) { // 0x542b26: test %esi,%esi; je 0x542b61
    CLTexData* td = cl_ptr32_decode<CLTexData>(node->data);
    if (td &&
        CL_TexSlot_FilterMismatch(static_cast<int32_t>(flags), static_cast<int32_t>(td->flags)) == 0 &&
        td->mem_ptr == cl_ptr32_encode(mem_ptr) &&
        td->pad214[0] == tag0) {
      node->ref_count += 1;
      return td;
    }
    node = cl_ptr32_decode<CLTexListNode>(node->next);
  }
  CLTexListNode* fresh = reinterpret_cast<CLTexListNode*>(calloc(1, sizeof(CLTexListNode)));
  if (!fresh) return nullptr; // 0x542b6d: test %esi,%esi; jne 0x542b76
  CL_TexEntry_AllocMem(fresh, mem_ptr, mem_size, tag0, tag1, flags, mip_param);
  CL_List_Prepend(cl_globals::g_TexCacheRoot_01b4e068, fresh);
  tex_cache_sync_head();
  cl_globals::g_TexCacheCount += 1U;
  return cl_ptr32_decode<void>(fresh->data);
#endif
}

// 0x00542c00 FUN_00542c00 (CL_TexCache_ReleaseByName)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_TexCache_ReleaseByName(const char* path, uint32_t flags) {
#if defined(CL_WIN32_HOOK)
  uint32_t* node = *reinterpret_cast<uint32_t**>(0x01b4e06c);
  while (node != nullptr) { // 0x542c0a: test %edi,%edi; je 0x542ca3
    uint8_t* td = reinterpret_cast<uint8_t*>(node[2]);
    if (CL_TexSlot_FilterMismatch(static_cast<int32_t>(flags),
                                  *reinterpret_cast<int32_t*>(td + 0x208)) == 0 &&
        strcmp(path, reinterpret_cast<const char*>(td + 8)) == 0) {
      node[3] -= 1;
      if (static_cast<int32_t>(node[3]) < 1) {
        CL_List_Unlink(node);
        CL_TexEntry_Destroy(node);
        CL_ORIG_CALL(void, CL_CDECL, cl_free, 0x0057d6c2, void*)(node);
        *reinterpret_cast<uint32_t*>(0x01b4e17c) -= 1U;
      }
      return;
    }
    node = reinterpret_cast<uint32_t*>(node[1]);
  }
#else
  CLTexListNode* node = tex_cache_head_node();
  while (node != nullptr) { // 0x542c0a: test %edi,%edi; je 0x542ca3
    CLTexData* td = cl_ptr32_decode<CLTexData>(node->data);
    if (td &&
        CL_TexSlot_FilterMismatch(static_cast<int32_t>(flags), static_cast<int32_t>(td->flags)) == 0 &&
        strcmp(path, td->path) == 0) {
      node->ref_count -= 1;
      if (node->ref_count < 1) {
        CL_List_Unlink(node);
        tex_cache_sync_head();
        CL_TexEntry_Destroy(node);
        free(node);
        cl_globals::g_TexCacheCount -= 1U;
      }
      return;
    }
    node = cl_ptr32_decode<CLTexListNode>(node->next);
  }
#endif
}

// 0x00542cb0 FUN_00542cb0 (CL_TexCache_ReleaseByHandle)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_TexCache_ReleaseByHandle(void* tex_handle, int32_t dec_count) {
#if defined(CL_WIN32_HOOK)
  uint32_t* node = *reinterpret_cast<uint32_t**>(0x01b4e06c);
  while (node != nullptr && reinterpret_cast<void*>(node[2]) != tex_handle) { // 0x542cb7: test %esi,%esi; je 0x542ccb
    node = reinterpret_cast<uint32_t*>(node[1]);
  }
  while (dec_count > 0 && node != nullptr) { // 0x542cd7: test %esi,%esi; je 0x542d0c
    uint32_t* next = reinterpret_cast<uint32_t*>(node[0]);
    node[3] -= 1;
    if (static_cast<int32_t>(node[3]) < 1) {
      CL_List_Unlink(node);
      CL_TexEntry_Destroy(node);
      CL_ORIG_CALL(void, CL_CDECL, cl_free, 0x0057d6c2, void*)(node);
      *reinterpret_cast<uint32_t*>(0x01b4e17c) -= 1U;
    }
    node = next;
    --dec_count;
  }
#else
  CLTexListNode* node = tex_cache_head_node();
  while (node != nullptr && cl_ptr32_decode<void>(node->data) != tex_handle) { // 0x542cb7: test %esi,%esi; je 0x542ccb
    node = cl_ptr32_decode<CLTexListNode>(node->next);
  }
  while (dec_count > 0 && node != nullptr) { // 0x542cd7: test %esi,%esi; je 0x542d0c
    CLTexListNode* prev = cl_ptr32_decode<CLTexListNode>(node->prev);
    node->ref_count -= 1;
    if (node->ref_count < 1) {
      CL_List_Unlink(node);
      tex_cache_sync_head();
      CL_TexEntry_Destroy(node);
      free(node);
      cl_globals::g_TexCacheCount -= 1U;
    }
    if (reinterpret_cast<uint32_t*>(prev) == cl_globals::g_TexCacheRoot_01b4e068) {
      break;
    }
    node = prev;
    --dec_count;
  }
#endif
}

// 0x00406e90 FUN_00406e90 (CL_Path_ReplaceTm2WithTga)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Path_ReplaceTm2WithTga(char* path) {
  char* dot = strrchr(path, '.');
  if (dot != nullptr && ascii_stricmp(dot, ".tm2") == 0) { // 0x406ea2: test %esi,%esi; je 0x406ec4
    dot[1] = 't';
    dot[2] = 'g';
    dot[3] = 'a';
  }
}

// 0x00406ed0 FUN_00406ed0 (CL_2DTex_LoadFile)
// @verified: emu_ab
// @vita: yes
extern "C" uintptr_t CL_CDECL CL_2DTex_LoadFile(const char* path, uint32_t flags) {
  if (strlen(path) > 0xffU) {
    return 0;
  }
  char check_path[256]{};
  snprintf(check_path, sizeof(check_path), "%s", path);
  CL_Path_ReplaceTm2WithTga(check_path);
  if (static_cast<int32_t>(CL_GetFileSize(check_path)) < 1) {
    char err[512]{};
    snprintf(err, sizeof(err), "File Not Found[%s]", check_path);
    CL_SetStartupError("g_mt2DTex_LoadTex()", err);
    return 0;
  }
  char load_path[256]{};
  snprintf(load_path, sizeof(load_path), "%s", path);
  CL_TexMgr_SetUseDirectPath(1U);
  CL_Path_ReplaceTm2WithTga(load_path);
  return reinterpret_cast<uintptr_t>(CL_TexCache_Load(load_path, nullptr, flags));
}

// 0x00406fe0 FUN_00406fe0 (CL_2DTex_FreeHandle)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_2DTex_FreeHandle(uintptr_t tex_handle) {
  CL_TexCache_ReleaseByHandle(reinterpret_cast<void*>(tex_handle), 1);
}

// 0x00406ff0 FUN_00406ff0 (CL_2DTex_ReleaseByPath)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_2DTex_ReleaseByPath(const char* path) {
  if (strlen(path) > 0xffU) return;
  char buf[256]{};
  snprintf(buf, sizeof(buf), "%s", path);
  CL_Path_ReplaceTm2WithTga(buf);
  CL_TexCache_ReleaseByName(buf, 0);
}

// 0x00407060 FUN_00407060 (CL_2DTex_Bind)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_2DTex_Bind(uintptr_t tex_handle) {
  CL_GLOBAL_VAR(uint32_t, g_2DTexQueueBusy, 0x00670990) = 1;
  CL_D3D_SetActiveTexture(tex_handle);
  CL_GLOBAL_VAR(uint32_t, g_2DTexQueueBusy, 0x00670990) = 0;
}

// 0x00407540 FUN_00407540 (CL_2DTex_GetSize)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_2DTex_GetSize(uintptr_t tex_handle, int32_t* out_wh) {
  if (out_wh != nullptr) { // 0x407548: test %esi,%esi; je 0x407559
    out_wh[0] = 1;
    out_wh[1] = 1;
  }
  if (tex_handle == 0) {
    return 0;
  }
  void* tex = CL_TexObj_GetD3DTex(reinterpret_cast<void*>(tex_handle));
  if (tex == nullptr) { // 0x407571: test %eax,%eax; jne 0x40757c
    return 0;
  }
  uint32_t desc[8]{};
  void** vt = *reinterpret_cast<void***>(tex);
  typedef int32_t (CL_STDCALL *PFN_GetLevelDesc)(void*, uint32_t, void*);
  reinterpret_cast<PFN_GetLevelDesc>(vt[0x38 / 4])(tex, 0, desc);
  if (out_wh != nullptr) { // 0x407589: test %esi,%esi; je 0x4075af
    int32_t w = static_cast<int32_t>(desc[6]);
    int32_t h = static_cast<int32_t>(desc[7]);
    out_wh[0] = (w < 0) ? 1 : w;
    out_wh[1] = (h < 0) ? 1 : h;
  }
  return 1;
}

// 0x00542bd0 FUN_00542bd0 (CL_TexCache_FindOrCreateMemMip1)
// @verified: emu_ab
// @vita: yes
extern "C" void* CL_CDECL CL_TexCache_FindOrCreateMemMip1(
    const void* mem_ptr, uint32_t mem_size, uint32_t tag0, uint32_t tag1, uint32_t flags) {
  return CL_TexCache_FindOrCreateMem(mem_ptr, mem_size, tag0, tag1, flags, 1U);
}

} // namespace cl_decomp
