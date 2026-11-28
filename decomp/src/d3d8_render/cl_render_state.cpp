#include "cl_types.h"
#include "cl_globals.h"
#include <math.h>
#include <string.h>

namespace cl_decomp {

extern "C" void*    CL_CDECL CL_TexObj_GetD3DTex(void* tex_entry);
extern "C" void     CL_CDECL CL_Vec3_Copy(uint32_t* dst, const uint32_t* src);
extern "C" void     CL_CDECL CL_Vec3_TransformVec4W(float* out, const float* m, const float* v4);
extern "C" void     CL_CDECL CL_Vec3_CopyXYSetZ1(float* out3, const float* in2);
extern "C" uint64_t CL_CDECL CL_Color_ClassifyOverflowBits(const uint32_t* vals);
extern "C" uint64_t CL_CDECL CL_Color_CountOverflows(const uint32_t* arr, int64_t count);
extern "C" void     CL_CDECL CL_Fx_ProjectIntToScreen(float* out4, const int32_t* in4);
extern "C" void     CL_CDECL CL_Fx_ProjectFixedToScreen(float* out4, const int32_t* in_fix16);
extern "C" void     CL_CDECL CL_Mat4_TransformVec4W(int32_t* out4, const float* mat16, const float* in4, int32_t no_fix16);
extern "C" void     CL_CDECL CL_D3D_SetDefaultStates(void);

namespace {

// helper: D3D8 FVF1 scratch buffer accessor
inline uint8_t* get_fvf1_scratch() {
#if defined(CL_WIN32_HOOK)
  return *reinterpret_cast<uint8_t**>(0x00607dec);
#else
  return cl_globals::g_D3DFvf1Scratch;
#endif
}

// helper: D3D8 FVF2 scratch buffer accessor
inline uint8_t* get_fvf2_scratch() {
#if defined(CL_WIN32_HOOK)
  return *reinterpret_cast<uint8_t**>(0x00607df0);
#else
  return cl_globals::g_D3DFvf2Scratch;
#endif
}

// helper: D3D8 TL vertex scratch buffer accessor
inline uint8_t* get_tl_scratch() {
#if defined(CL_WIN32_HOOK)
  return *reinterpret_cast<uint8_t**>(0x00607df4);
#else
  return cl_globals::g_D3DTLScratch;
#endif
}

// helper: 2D vertex ring buffer slot pointer accessor
inline uintptr_t get_vbuf_slot(int idx) {
  static const uintptr_t kOrigPtrs[4] = { 0x005b0f4c, 0x005b0f50, 0x005b0f54, 0x005b0f58 };
  static const uintptr_t kOrigBufs[4] = { 0x00a99d58, 0x00a8ed58, 0x00ab0d58, 0x00aa7d58 };
  (void)kOrigPtrs;
  (void)kOrigBufs;
#if defined(CL_WIN32_HOOK)
  return *reinterpret_cast<uintptr_t*>(kOrigPtrs[idx]);
#else
  return cl_globals::g_2DVertPtrs[idx];
#endif
}

// helper: 2D vertex ring buffer slot pointer setter
inline void set_vbuf_slot(int idx, uintptr_t v) {
#if defined(CL_WIN32_HOOK)
  static const uintptr_t kOrigPtrs[4] = { 0x005b0f4c, 0x005b0f50, 0x005b0f54, 0x005b0f58 };
  *reinterpret_cast<uintptr_t*>(kOrigPtrs[idx]) = v;
#else
  cl_globals::g_2DVertPtrs[idx] = v;
#endif
}

// helper: 2D vertex ring buffer base accessor
inline uintptr_t get_vbuf_base(int idx) {
#if defined(CL_WIN32_HOOK)
  static const uintptr_t kOrigBufs[4] = { 0x00a99d58, 0x00a8ed58, 0x00ab0d58, 0x00aa7d58 };
  return kOrigBufs[idx];
#else
  switch (idx) {
    case 0: return reinterpret_cast<uintptr_t>(cl_globals::g_2DVertBuf1);
    case 1: return reinterpret_cast<uintptr_t>(cl_globals::g_2DVertBuf2);
    case 2: return reinterpret_cast<uintptr_t>(cl_globals::g_2DVertBuf3);
    default: return reinterpret_cast<uintptr_t>(cl_globals::g_2DVertBuf4);
  }
#endif
}

// helper: pack float [0..1] color component to low 8 bits
inline uint32_t clamp_u8_color_f01(float f) {
  int32_t v = static_cast<int32_t>(f * 255.0f);
  return static_cast<uint32_t>(v) & 0xffU;
}

// helper: convert float coordinate to 12.4 fixed-point
inline int32_t float_to_fp4(float f) {
  return static_cast<int32_t>(f * 16.0f);
}

// helper: D3D8 SetRenderState wrapper
inline void d3d_set_rs(uint32_t state, uint32_t val) {
  uintptr_t dev_addr = CL_GLOBAL_VAR(uintptr_t, g_D3DDeviceGlobal, 0x00b4dbd0);
  if (!dev_addr) return;
  void* dev = reinterpret_cast<void*>(dev_addr);
  void** vt = *reinterpret_cast<void***>(dev);
  typedef int32_t (CL_STDCALL *PFN)(void*, uint32_t, uint32_t);
  reinterpret_cast<PFN>(vt[200 / 4])(dev, state, val);
}

// helper: D3D8 SetTextureStageState wrapper
inline void d3d_set_tss(uint32_t stage, uint32_t type, uint32_t val) {
  uintptr_t dev_addr = CL_GLOBAL_VAR(uintptr_t, g_D3DDeviceGlobal, 0x00b4dbd0);
  if (!dev_addr) return;
  void* dev = reinterpret_cast<void*>(dev_addr);
  void** vt = *reinterpret_cast<void***>(dev);
  typedef int32_t (CL_STDCALL *PFN)(void*, uint32_t, uint32_t, uint32_t);
  reinterpret_cast<PFN>(vt[0xfc / 4])(dev, stage, type, val);
}

// helper: D3D8 SetTexture wrapper
inline void d3d_set_tex(uint32_t stage, void* tex) {
  uintptr_t dev_addr = CL_GLOBAL_VAR(uintptr_t, g_D3DDeviceGlobal, 0x00b4dbd0);
  if (!dev_addr) return;
  void* dev = reinterpret_cast<void*>(dev_addr);
  void** vt = *reinterpret_cast<void***>(dev);
  typedef int32_t (CL_STDCALL *PFN)(void*, uint32_t, void*);
  reinterpret_cast<PFN>(vt[0xf4 / 4])(dev, stage, tex);
}

} // namespace

// 0x00402e00 FUN_00402e00
// @verified: emu_ab
// @vita: yes
extern "C" float CL_CDECL CL_ConvertDepthIndexToZ(int32_t z_idx) {
  if (z_idx > 0xfffe) {
    return 0.0f;
  }
  if (z_idx < 2) {
    return 1.0f;
  }
  return (1.0f - static_cast<float>(z_idx - 1) * 1.5259255e-05f) * 0.98f + 0.01f;
}

// 0x00540550 FUN_00540550 (CL_D3D_SetStateFlag)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3D_SetStateFlag(uint32_t op, int32_t val) {
  if (CL_GLOBAL_VAR(uintptr_t, g_D3DDeviceGlobal, 0x00b4dbd0) == 0) {
    return;
  }
  switch (op) {
    case 10:
      d3d_set_rs(7, val != 0 ? 1U : 0U);
      break;
    case 0xb:
      d3d_set_rs(0xe, val != 0 ? 1U : 0U);
      break;
    case 0x14:
      d3d_set_rs(0xf, val != 0 ? 1U : 0U);
      break;
    case 0x15:
      if (val >= 1 && val <= 8) {
        d3d_set_rs(0x19, static_cast<uint32_t>(val));
      }
      break;
    case 0x16:
      d3d_set_rs(0x18, static_cast<uint32_t>(val));
      break;
    case 0x1e:
      d3d_set_rs(0x1b, val != 0 ? 1U : 0U);
      break;
    case 0x1f:
      if (val == 0) {
        d3d_set_rs(0x13, 5);
        d3d_set_rs(0x14, 6);
      } else if (val == 1) {
        d3d_set_rs(0x13, 2);
        d3d_set_rs(0x14, 2);
      } else if (val == 2) {
        d3d_set_rs(0x13, 1);
        d3d_set_rs(0x14, 4);
      }
      break;
    case 0x28:
      if (val == 0) {
        d3d_set_rs(9, 1);
      } else if (val == 1) {
        d3d_set_rs(9, 2);
      }
      break;
    case 100: {
      const uint32_t flt = (val != 0) ? 2U : 1U;
      d3d_set_tss(0, 0x11, flt);
      d3d_set_tss(0, 0x10, flt);
      break;
    }
    case 0x6e:
      if (val == 0) d3d_set_tss(0, 0xd, 1);
      else if (val == 1) d3d_set_tss(0, 0xd, 3);
      break;
    case 0x6f:
      if (val == 0) d3d_set_tss(0, 0xe, 1);
      else if (val == 1) d3d_set_tss(0, 0xe, 3);
      break;
    case 0x78:
      switch (val) {
        case 0:
          d3d_set_tss(0, 1, 4);
          d3d_set_tss(0, 2, 2);
          d3d_set_tss(0, 3, 0);
          d3d_set_tss(0, 4, 4);
          d3d_set_tss(0, 5, 2);
          d3d_set_tss(0, 6, 0);
          break;
        case 1:
          d3d_set_tss(0, 1, 2);
          d3d_set_tss(0, 2, 2);
          d3d_set_tss(0, 4, 2);
          d3d_set_tss(0, 5, 2);
          break;
        case 10:
          d3d_set_tss(0, 1, 4);
          d3d_set_tss(0, 2, 2);
          d3d_set_tss(0, 3, 0);
          d3d_set_tss(0, 4, 2);
          d3d_set_tss(0, 5, 0);
          break;
        case 0xb:
          d3d_set_tss(0, 1, 2);
          d3d_set_tss(0, 2, 2);
          d3d_set_tss(0, 3, 2);
          d3d_set_tss(0, 4, 2);
          d3d_set_tss(0, 5, 0);
          break;
        default:
          break;
      }
      d3d_set_tss(0, 0xb, 0);
      d3d_set_tss(0, 0x18, 0);
      d3d_set_tss(1, 1, 1);
      d3d_set_tss(1, 4, 1);
      break;
    default:
      break;
  }
}

// 0x00540a50 FUN_00540a50 (CL_D3D_SetActiveTexture)
// @verified: emu_ab
// @vita: yes
extern "C" uintptr_t CL_CDECL CL_D3D_SetActiveTexture(uintptr_t tex_entry_handle) {
  uintptr_t dev_addr = CL_GLOBAL_VAR(uintptr_t, g_D3DDeviceGlobal, 0x00b4dbd0);
  if (dev_addr == 0) {
    return 0;
  }
  if (tex_entry_handle == 0) {
    d3d_set_tex(0, nullptr);
  } else {
    void* tex = CL_TexObj_GetD3DTex(reinterpret_cast<void*>(tex_entry_handle));
    d3d_set_tex(0, tex);
#if defined(CL_WIN32_HOOK)
    if (*reinterpret_cast<int32_t*>(tex_entry_handle + 0x208) == 9999) {
      void* dev = reinterpret_cast<void*>(dev_addr);
      void** vt = *reinterpret_cast<void***>(dev);
      typedef int32_t (CL_STDCALL *PFN_SetPal)(void*, uint32_t, void*);
      typedef int32_t (CL_STDCALL *PFN_SetCurPal)(void*, uint32_t);
      reinterpret_cast<PFN_SetPal>(vt[0x108 / 4])(dev, 0, *reinterpret_cast<void**>(tex_entry_handle + 0x224));
      reinterpret_cast<PFN_SetCurPal>(vt[0x110 / 4])(dev, 0);
    }
#endif
  }
  d3d_set_tex(1, nullptr);
  CL_GLOBAL_VAR(uintptr_t, g_D3DBoundTexHandle, 0x00b4dbcc) = tex_entry_handle;
  return 1;
}

// 0x00540bf0 FUN_00540bf0 (CL_D3D_SetDefaultStates)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3D_SetDefaultStates(void) {
  uintptr_t dev_addr = CL_GLOBAL_VAR(uintptr_t, g_D3DDeviceGlobal, 0x00b4dbd0);
  if (dev_addr == 0) {
    return;
  }
  d3d_set_rs(7, 1);
  d3d_set_rs(8, 3);
  d3d_set_rs(9, 2);
  d3d_set_rs(10, 0);
  d3d_set_rs(0xe, 1);
  d3d_set_rs(0xf, 0);
  d3d_set_rs(0x10, 1);
  d3d_set_rs(0x13, 2);
  d3d_set_rs(0x14, 1);
  d3d_set_rs(0x16, 3);
  d3d_set_rs(0x17, 4);
  d3d_set_rs(0x19, 8);
  d3d_set_rs(0x1a, 1);
  d3d_set_rs(0x1b, 0);
  d3d_set_rs(0x1d, 0);
  d3d_set_rs(0x1c, 0);
  d3d_set_rs(0x22, 0);
  d3d_set_rs(0x28, 0);
  d3d_set_rs(0x2f, 0);
  d3d_set_rs(0x30, 0);
  d3d_set_rs(0x34, 0);
  d3d_set_rs(0x35, 1);
  d3d_set_rs(0x36, 1);
  d3d_set_rs(0x37, 1);
  d3d_set_rs(0x38, 8);
  d3d_set_rs(0x39, 0);
  d3d_set_rs(0x3a, 0xffffffffU);
  d3d_set_rs(0x3b, 0xffffffffU);
  for (uint32_t rs = 0x80; rs <= 0x87; ++rs) {
    d3d_set_rs(rs, 0);
  }
  d3d_set_rs(0x88, 1);
  d3d_set_rs(0x89, 1);
  d3d_set_rs(0x8b, 0);
  d3d_set_rs(0x8c, 0);
  d3d_set_rs(0x8d, 1);
  d3d_set_rs(0x8e, 1);
  d3d_set_rs(0x8f, 0);
  d3d_set_rs(0x91, 1);
  d3d_set_rs(0x92, 2);
  d3d_set_rs(0x93, 2);
  d3d_set_rs(0x94, 0);
  d3d_set_rs(0x97, 0);
  d3d_set_rs(0x98, 0);
  d3d_set_rs(0xab, 1);

  void* dev = reinterpret_cast<void*>(dev_addr);
  void** vt = *reinterpret_cast<void***>(dev);
  typedef int32_t (CL_STDCALL *PFN_SetPS)(void*, uint32_t);
  reinterpret_cast<PFN_SetPS>(vt[0x160 / 4])(dev, 0U);

  for (uint32_t s = 0U; s < 4U; ++s) {
    d3d_set_tss(s, 1U, (s == 0U) ? 4U : 1U);
    d3d_set_tss(s, 4U, (s == 0U) ? 2U : 1U);
    d3d_set_tss(s, 2U, 2U);
    d3d_set_tss(s, 3U, 1U);
    d3d_set_tss(s, 5U, 2U);
    d3d_set_tss(s, 6U, 0U);
    d3d_set_tss(s, 0x0bU, s);
    d3d_set_tss(s, 0x0dU, 1U);
    d3d_set_tss(s, 0x0eU, 1U);
    d3d_set_tss(s, 0x0fU, 0U);
    d3d_set_tss(s, 0x10U, 1U);
    d3d_set_tss(s, 0x11U, 1U);
    d3d_set_tss(s, 0x12U, 0U);
    d3d_set_tss(s, 0x13U, 0U);
    d3d_set_tss(s, 0x14U, 0U);
    d3d_set_tss(s, 0x15U, 1U);
    d3d_set_tss(s, 0x18U, 0U);
    d3d_set_tss(s, 0x19U, 1U);
    d3d_set_tex(s, nullptr);
  }
  d3d_set_rs(0x99U, 0U);
}

// 0x00402e40 FUN_00402e40 (CL_GsBlend_Apply)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_GsBlend_Apply(uint64_t gs_alpha) {
  const uint32_t a = static_cast<uint32_t>(gs_alpha & 3U);
  const uint32_t b = static_cast<uint32_t>((gs_alpha >> 2) & 3U);
  const uint32_t c = static_cast<uint32_t>((gs_alpha >> 4) & 3U);
  const uint32_t d = static_cast<uint32_t>((gs_alpha >> 6) & 3U);

  if (a == 0 && b == 1 && c == 0 && d == 1) {
    CL_D3D_SetStateFlag(0x1f, 0);
    CL_D3D_SetStateFlag(0x1e, 1);
    return;
  }
  if (a == 0 && b == 2 && c == 0 && d == 1) {
    d3d_set_rs(0x13, 5);
    d3d_set_rs(0x14, 2);
    CL_D3D_SetStateFlag(0x1e, 1);
    return;
  }
  if (a == 2 && b == 0 && c == 0 && d == 1) {
    CL_D3D_SetStateFlag(0x1f, 2);
    CL_D3D_SetStateFlag(0x1e, 1);
    return;
  }
  if (a == 0 && b == 1 && c == 2 && d == 1) {
    CL_D3D_SetStateFlag(0x1f, 0);
    CL_D3D_SetStateFlag(0x1e, 1);
    return;
  }
  if (a == 2 && b == 0 && c == 2 && d == 1) {
    CL_D3D_SetStateFlag(0x1f, 2);
    CL_D3D_SetStateFlag(0x1e, 1);
    return;
  }
  CL_D3D_SetStateFlag(0x1f, 1);
  CL_D3D_SetStateFlag(0x1e, 1);
}

// 0x00402f40 FUN_00402f40 (CL_GsTest_Apply)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_GsTest_Apply(uint64_t gs_test) {
  CL_D3D_SetStateFlag(0x14, ((gs_test & 1ULL) != 0) ? 1 : 0);
  CL_D3D_SetStateFlag(0xb, 1);
  uint32_t atst = static_cast<uint32_t>((gs_test >> 1) & 7U);
  int32_t cmp = 8;
  switch (atst) {
    case 0: cmp = 8; CL_D3D_SetStateFlag(0xb, 0); break;
    case 2: cmp = 2; break;
    case 3: cmp = 4; break;
    case 4: cmp = 3; break;
    case 5: cmp = 7; break;
    case 6: cmp = 5; break;
    case 7: cmp = 6; break;
    default: cmp = 8; break;
  }
  CL_D3D_SetStateFlag(0x15, cmp);
  CL_D3D_SetStateFlag(0x16, static_cast<int32_t>((gs_test >> 4) & 0xffU));
  CL_D3D_SetStateFlag(10, ((gs_test & 0x10000ULL) != 0) ? 1 : 0);
  d3d_set_rs(0x17, ((gs_test & 0x60000ULL) == 0x20000ULL) ? 8U : 4U);
}

// 0x004031d0 FUN_004031d0
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3D_Apply2DFlags(uint32_t flags) {
  CL_D3D_SetStateFlag(0x28, (flags & 8U) != 0 ? 1 : 0);
  if ((flags & 0x10U) == 0) {
    void CL_CDECL CL_2DTex_Bind(uintptr_t);
    CL_2DTex_Bind(0);
  }
  CL_D3D_SetStateFlag(0x1e, (flags & 0x40U) != 0 ? 1 : 0);
}

// 0x00403230 FUN_00403230
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3D_ApplyTexBlend(int32_t mode) {
  if (mode >= 1 && mode <= 3) {
    CL_D3D_SetStateFlag(0x78, mode);
  } else {
    CL_D3D_SetStateFlag(0x78, 0);
  }
}

// 0x00403400 FUN_00403400 (CL_D3D_RestoreDefaultStatesAfterUI)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3D_RestoreDefaultStatesAfterUI(void) {
  d3d_set_rs(0x16, 3);
  d3d_set_rs(0x1c, 0);
  d3d_set_rs(0x1b, 0);
  d3d_set_rs(9, 2);
  d3d_set_rs(0x17, 4);
  d3d_set_rs(0xe, 1);
  d3d_set_rs(7, 1);
  d3d_set_tss(0, 1, 4);
  d3d_set_tss(0, 4, 4);
  d3d_set_tss(0, 2, 2);
  d3d_set_tss(0, 3, 0);
  d3d_set_tss(0, 5, 2);
  d3d_set_tss(0, 6, 0);
}

// 0x00406e10 FUN_00406e10 (CL_D3D_Setup2DUIStates)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3D_Setup2DUIStates(void) {
  CL_GLOBAL_VAR(uint32_t, g_2DTexQueueBusy, 0x00670990) = 1;
  CL_D3D_SetDefaultStates();
  CL_D3D_SetStateFlag(0x1e, 1);
  CL_D3D_SetStateFlag(0x1f, 0);
  CL_D3D_SetStateFlag(0x1c, 0);
  d3d_set_tss(0, 0x10, 2);
  d3d_set_tss(0, 0x11, 2);
  CL_D3D_SetStateFlag(0x78, 0);
  CL_D3D_SetStateFlag(0x6e, 1);
  CL_D3D_SetStateFlag(0x6f, 1);
  CL_GLOBAL_VAR(uint32_t, g_2DTexQueueBusy, 0x00670990) = 0;
}

// 0x005449e0 FUN_005449e0
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_D3D_CalcPrimCount(uint32_t prim_type, int32_t vert_count) {
  switch (prim_type) {
    case 1: return vert_count;
    case 2: return vert_count / 2;
    case 3: return vert_count - 1;
    case 4: return vert_count / 3;
    case 5:
    case 6: return vert_count - 2;
    default: return 0;
  }
}

// 0x00544a40 FUN_00544a40 (CL_D3D_DrawType1Verts)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_D3D_DrawType1Verts(int32_t count, const void* verts) {
  uint8_t* dst = get_fvf1_scratch();
  const uint8_t* src = reinterpret_cast<const uint8_t*>(verts);
  for (int32_t i = 0; i < count; ++i) {
    const uint8_t* sv = src + static_cast<size_t>(i) * 0x38U;
    uint8_t* dv = dst + static_cast<size_t>(i) * 0x28U;
    CL_Vec3_Copy(reinterpret_cast<uint32_t*>(dv), reinterpret_cast<const uint32_t*>(sv));
    CL_Vec3_Copy(reinterpret_cast<uint32_t*>(dv + 0x0c), reinterpret_cast<const uint32_t*>(sv + 0x10));
    const float* f = reinterpret_cast<const float*>(sv);
    const uint32_t a = clamp_u8_color_f01(f[10] );
    const uint32_t r = clamp_u8_color_f01(f[7] );
    const uint32_t g = clamp_u8_color_f01(f[8] );
    const uint32_t b = clamp_u8_color_f01(f[9] );
    *reinterpret_cast<uint32_t*>(dv + 0x18) = (a << 24) | (r << 16) | (g << 8) | b;
    *reinterpret_cast<uint32_t*>(dv + 0x1c) = 0U;
    *reinterpret_cast<uint32_t*>(dv + 0x20) = *reinterpret_cast<const uint32_t*>(sv + 0x2c);
    *reinterpret_cast<uint32_t*>(dv + 0x24) = *reinterpret_cast<const uint32_t*>(sv + 0x30);
  }
  uintptr_t dev_addr = CL_GLOBAL_VAR(uintptr_t, g_D3DDeviceGlobal, 0x00b4dbd0);
  void* dev = reinterpret_cast<void*>(dev_addr);
  void** vt = *reinterpret_cast<void***>(dev);
  typedef int32_t (CL_STDCALL *PFN_SetFVF)(void*, uint32_t);
  typedef int32_t (CL_STDCALL *PFN_DrawUP)(void*, uint32_t, uint32_t, const void*, uint32_t);
  const uint32_t d3d_prim = CL_GLOBAL_VAR(uint32_t, g_D3DPrimMode, 0x01b4eec8);
  reinterpret_cast<PFN_SetFVF>(vt[0x130 / 4])(dev, 0x1d2U);
  const int32_t prim_cnt = CL_D3D_CalcPrimCount(d3d_prim, count);
  reinterpret_cast<PFN_DrawUP>(vt[0x120 / 4])(dev, d3d_prim, static_cast<uint32_t>(prim_cnt), dst, 0x28U);
  return 1;
}

// 0x00544b70 FUN_00544b70 (CL_D3D_DrawType2Verts)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_D3D_DrawType2Verts(int32_t count, const void* verts) {
  uint8_t* dst = get_fvf2_scratch();
  const uint8_t* src = reinterpret_cast<const uint8_t*>(verts);
  for (int32_t i = 0; i < count; ++i) {
    const uint8_t* sv = src + static_cast<size_t>(i) * 0x2cU;
    uint8_t* dv = dst + static_cast<size_t>(i) * 0x1cU;
    CL_Vec3_Copy(reinterpret_cast<uint32_t*>(dv), reinterpret_cast<const uint32_t*>(sv));
    const float* f = reinterpret_cast<const float*>(sv);
    const uint32_t r = clamp_u8_color_f01(f[4] );
    const uint32_t g = clamp_u8_color_f01(f[5] );
    const uint32_t b = clamp_u8_color_f01(f[6] );
    const uint32_t a = clamp_u8_color_f01(f[7] );
    *reinterpret_cast<uint32_t*>(dv + 0x0c) = (a << 24) | (r << 16) | (g << 8) | b;
    *reinterpret_cast<uint32_t*>(dv + 0x10) = 0U;
    *reinterpret_cast<uint32_t*>(dv + 0x14) = *reinterpret_cast<const uint32_t*>(sv + 0x20);
    *reinterpret_cast<uint32_t*>(dv + 0x18) = *reinterpret_cast<const uint32_t*>(sv + 0x24);
  }
  uintptr_t dev_addr = CL_GLOBAL_VAR(uintptr_t, g_D3DDeviceGlobal, 0x00b4dbd0);
  void* dev = reinterpret_cast<void*>(dev_addr);
  void** vt = *reinterpret_cast<void***>(dev);
  typedef int32_t (CL_STDCALL *PFN_SetFVF)(void*, uint32_t);
  typedef int32_t (CL_STDCALL *PFN_DrawUP)(void*, uint32_t, uint32_t, const void*, uint32_t);
  const uint32_t d3d_prim = CL_GLOBAL_VAR(uint32_t, g_D3DPrimMode, 0x01b4eec8);
  reinterpret_cast<PFN_SetFVF>(vt[0x130 / 4])(dev, 0x1c2U);
  const int32_t prim_cnt = CL_D3D_CalcPrimCount(d3d_prim, count);
  reinterpret_cast<PFN_DrawUP>(vt[0x120 / 4])(dev, d3d_prim, static_cast<uint32_t>(prim_cnt), dst, 0x1cU);
  return 1;
}

// 0x00544c90 FUN_00544c90 (CL_D3D_DrawType3Verts)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_D3D_DrawType3Verts(int32_t count, const void* verts) {
  uint8_t* dst = get_tl_scratch();
  const uint8_t* src = reinterpret_cast<const uint8_t*>(verts);
  const uint32_t prim_mode = CL_GLOBAL_VAR(uint32_t, g_D3DPrimMode, 0x01b4eec8);

  if (prim_mode != 0x7fffffffU) {
    for (int32_t i = 0; i < count; ++i) {
      const float* fp = reinterpret_cast<const float*>(src + i * 0x2c);
      uint8_t* o = dst + i * 0x20;
      *reinterpret_cast<float*>(o + 0x00) = fp[0];
      *reinterpret_cast<float*>(o + 0x04) = fp[1];
      *reinterpret_cast<float*>(o + 0x08) = fp[2];
      *reinterpret_cast<float*>(o + 0x0c) = fp[3];
      const uint32_t a = clamp_u8_color_f01(fp[7] );
      const uint32_t r = clamp_u8_color_f01(fp[4] );
      const uint32_t g = clamp_u8_color_f01(fp[5] );
      const uint32_t b = clamp_u8_color_f01(fp[6] );
      *reinterpret_cast<uint32_t*>(o + 0x10) = (a << 24) | (r << 16) | (g << 8) | b;
      *reinterpret_cast<uint32_t*>(o + 0x14) = 0;
      *reinterpret_cast<float*>(o + 0x18) = fp[8];
      *reinterpret_cast<float*>(o + 0x1c) = fp[9];
    }
    const int32_t prim_count = CL_D3D_CalcPrimCount(prim_mode, count);
    uintptr_t dev_addr = CL_GLOBAL_VAR(uintptr_t, g_D3DDeviceGlobal, 0x00b4dbd0);
    void* dev = reinterpret_cast<void*>(dev_addr);
    void** vt = *reinterpret_cast<void***>(dev);
    typedef int32_t (CL_STDCALL *PFN_SetFVF)(void*, uint32_t);
    typedef int32_t (CL_STDCALL *PFN_DrawUP)(void*, uint32_t, uint32_t, const void*, uint32_t);
    reinterpret_cast<PFN_SetFVF>(vt[0x130 / 4])(dev, 0x1c4U);
    reinterpret_cast<PFN_DrawUP>(vt[0x120 / 4])(dev, prim_mode, static_cast<uint32_t>(prim_count), dst, 0x20U);
    return 1;
  }

  // Quad list conversion (2 corners -> 6 triangle vertices)
  uint32_t quads = (count > 0) ? static_cast<uint32_t>(count + 1) >> 1 : 0U;
  for (uint32_t q = 0; q < quads; ++q) {
    const float* v0 = reinterpret_cast<const float*>(src + (q * 2 + 0) * 0x2c);
    const float* v1 = reinterpret_cast<const float*>(src + (q * 2 + 1) * 0x2c);
    for (int k = 0; k < 4; ++k) {
      const float* vx = ((k & 1) == 0) ? v0 : v1;
      const float* vy = (k < 2) ? v0 : v1;
      uint8_t* o = dst + (q * 6 + k) * 0x20;
      *reinterpret_cast<float*>(o + 0x00) = vx[0];
      *reinterpret_cast<float*>(o + 0x04) = vy[1];
      *reinterpret_cast<float*>(o + 0x08) = vy[2];
      *reinterpret_cast<float*>(o + 0x0c) = 1.0f;
      const uint32_t a = clamp_u8_color_f01(vy[7] );
      const uint32_t r = clamp_u8_color_f01(vy[4] );
      const uint32_t g = clamp_u8_color_f01(vy[5] );
      const uint32_t b = clamp_u8_color_f01(vy[6] );
      *reinterpret_cast<uint32_t*>(o + 0x10) = (a << 24) | (r << 16) | (g << 8) | b;
      *reinterpret_cast<uint32_t*>(o + 0x14) = 0;
      *reinterpret_cast<float*>(o + 0x18) = vx[8];
      *reinterpret_cast<float*>(o + 0x1c) = vy[9];
    }
    memcpy(dst + (q * 6 + 5) * 0x20, dst + (q * 6 + 2) * 0x20, 0x20);
    memcpy(dst + (q * 6 + 4) * 0x20, dst + (q * 6 + 3) * 0x20, 0x20);
    memcpy(dst + (q * 6 + 3) * 0x20, dst + (q * 6 + 1) * 0x20, 0x20);
  }
  if (count > 0) {
    uintptr_t dev_addr = CL_GLOBAL_VAR(uintptr_t, g_D3DDeviceGlobal, 0x00b4dbd0);
    void* dev = reinterpret_cast<void*>(dev_addr);
    void** vt = *reinterpret_cast<void***>(dev);
    typedef int32_t (CL_STDCALL *PFN_SetFVF)(void*, uint32_t);
    typedef int32_t (CL_STDCALL *PFN_DrawUP)(void*, uint32_t, uint32_t, const void*, uint32_t);
    reinterpret_cast<PFN_SetFVF>(vt[0x130 / 4])(dev, 0x1c4U);
    reinterpret_cast<PFN_DrawUP>(vt[0x120 / 4])(dev, 4U, static_cast<uint32_t>(count), dst, 0x20U);
  }
  return 1;
}

// 0x00544fb0 FUN_00544fb0 (CL_D3D_DrawTLVertices)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_D3D_DrawTLVertices(int32_t count, const void* verts) {
  uintptr_t tex_handle = CL_GLOBAL_VAR(uintptr_t, g_D3DBoundTexHandle, 0x00b4dbcc);
  uint32_t* tex_desc = CL_GLOBAL_PTR(uint32_t, g_D3DCurTexDesc, 0x01b4eed0);
  if (tex_handle != 0) {
    void* tex = CL_TexObj_GetD3DTex(reinterpret_cast<void*>(tex_handle));
    if (tex != nullptr) { /* 0x544fc5: test %eax,%eax; je 0x544fd6 */
      void** tvt = *reinterpret_cast<void***>(tex);
      typedef int32_t (CL_STDCALL *PFN_GetLevelDesc)(void*, uint32_t, void*);
      reinterpret_cast<PFN_GetLevelDesc>(tvt[0x38 / 4])(tex, 0, tex_desc);
    }
  }
  const float tex_w = (tex_desc[6] != 0) ? static_cast<float>(tex_desc[6]) : 1.0f;
  const float tex_h = (tex_desc[7] != 0) ? static_cast<float>(tex_desc[7]) : 1.0f;

  uint8_t* dst = get_tl_scratch();
  const uint8_t* src = reinterpret_cast<const uint8_t*>(verts);
  const uint32_t prim_mode = CL_GLOBAL_VAR(uint32_t, g_D3DPrimMode, 0x01b4eec8);

  if (prim_mode != 0x7fffffffU) {
    for (int32_t i = 0; i < count; ++i) {
      const float* fp = reinterpret_cast<const float*>(src + i * 0x24);
      uint8_t* o = dst + i * 0x20;
      *reinterpret_cast<float*>(o + 0x00) = fp[0];
      *reinterpret_cast<float*>(o + 0x04) = fp[1];
      *reinterpret_cast<float*>(o + 0x08) = fp[2];
      *reinterpret_cast<float*>(o + 0x0c) = 1.0f;
      const uint32_t a = clamp_u8_color_f01(fp[6] );
      const uint32_t r = clamp_u8_color_f01(fp[3] );
      const uint32_t g = clamp_u8_color_f01(fp[4] );
      const uint32_t b = clamp_u8_color_f01(fp[5] );
      *reinterpret_cast<uint32_t*>(o + 0x10) = (a << 24) | (r << 16) | (g << 8) | b;
      *reinterpret_cast<uint32_t*>(o + 0x14) = 0;
      *reinterpret_cast<float*>(o + 0x18) = fp[7] / tex_w;
      *reinterpret_cast<float*>(o + 0x1c) = fp[8] / tex_h;
    }
    const int32_t prim_count = CL_D3D_CalcPrimCount(prim_mode, count);
    uintptr_t dev_addr = CL_GLOBAL_VAR(uintptr_t, g_D3DDeviceGlobal, 0x00b4dbd0);
    void* dev = reinterpret_cast<void*>(dev_addr);
    void** vt = *reinterpret_cast<void***>(dev);
    typedef int32_t (CL_STDCALL *PFN_SetFVF)(void*, uint32_t);
    typedef int32_t (CL_STDCALL *PFN_DrawUP)(void*, uint32_t, uint32_t, const void*, uint32_t);
    reinterpret_cast<PFN_SetFVF>(vt[0x130 / 4])(dev, 0x1c4U);
    reinterpret_cast<PFN_DrawUP>(vt[0x120 / 4])(dev, prim_mode, static_cast<uint32_t>(prim_count), dst, 0x20U);
    return 1;
  }

  // Quad list (2 corners -> 6 vertices = 2 triangles)
  if (count > 0) {
    const uint32_t quads = static_cast<uint32_t>(count + 1) >> 1;
    for (uint32_t q = 0; q < quads; ++q) {
      const float* v0 = reinterpret_cast<const float*>(src + (q * 2 + 0) * 0x24);
      const float* v1 = reinterpret_cast<const float*>(src + (q * 2 + 1) * 0x24);
      for (int k = 0; k < 4; ++k) {
        const float* vx = ((k & 1) == 0) ? v0 : v1;
        const float* vy = (k < 2) ? v0 : v1;
        uint8_t* o = dst + (q * 6 + k) * 0x20;
        *reinterpret_cast<float*>(o + 0x00) = vx[0];
        *reinterpret_cast<float*>(o + 0x04) = vy[1];
        *reinterpret_cast<float*>(o + 0x08) = vy[2];
        *reinterpret_cast<float*>(o + 0x0c) = 1.0f;
        const uint32_t a = clamp_u8_color_f01(vy[6] );
        const uint32_t r = clamp_u8_color_f01(vy[3] );
        const uint32_t g = clamp_u8_color_f01(vy[4] );
        const uint32_t b = clamp_u8_color_f01(vy[5] );
        *reinterpret_cast<uint32_t*>(o + 0x10) = (a << 24) | (r << 16) | (g << 8) | b;
        *reinterpret_cast<uint32_t*>(o + 0x14) = 0;
        *reinterpret_cast<float*>(o + 0x18) = vx[7] / tex_w;
        *reinterpret_cast<float*>(o + 0x1c) = vy[8] / tex_h;
      }
      memcpy(dst + (q * 6 + 5) * 0x20, dst + (q * 6 + 2) * 0x20, 0x20);
      memcpy(dst + (q * 6 + 4) * 0x20, dst + (q * 6 + 3) * 0x20, 0x20);
      memcpy(dst + (q * 6 + 3) * 0x20, dst + (q * 6 + 1) * 0x20, 0x20);
    }
  }
  uintptr_t dev_addr = CL_GLOBAL_VAR(uintptr_t, g_D3DDeviceGlobal, 0x00b4dbd0);
  void* dev = reinterpret_cast<void*>(dev_addr);
  void** vt = *reinterpret_cast<void***>(dev);
  typedef int32_t (CL_STDCALL *PFN_SetFVF)(void*, uint32_t);
  typedef int32_t (CL_STDCALL *PFN_DrawUP)(void*, uint32_t, uint32_t, const void*, uint32_t);
  reinterpret_cast<PFN_SetFVF>(vt[0x130 / 4])(dev, 0x1c4U);
  reinterpret_cast<PFN_DrawUP>(vt[0x120 / 4])(dev, 4U, static_cast<uint32_t>(count), dst, 0x20U);
  return 1;
}

// 0x00545370 FUN_00545370 (CL_D3D_SubmitVertices)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_D3D_SubmitVertices(uint32_t prim_type, uint32_t fvf_mode, const void* verts, int32_t count) {
  if (CL_GLOBAL_VAR(uintptr_t, g_D3DDeviceGlobal, 0x00b4dbd0) == 0) {
    return 0;
  }
  uint32_t& d3d_prim = CL_GLOBAL_VAR(uint32_t, g_D3DPrimMode, 0x01b4eec8);
  switch (prim_type) {
    case 1: d3d_prim = 4; break;
    case 2: d3d_prim = 5; break;
    case 3: d3d_prim = 6; break;
    case 4: d3d_prim = 0x7fffffffU; break;
    case 10: d3d_prim = 1; break;
    case 0xb: d3d_prim = 2; break;
    case 0xc: d3d_prim = 3; break;
    default: break;
  }
  switch (fvf_mode) {
    case 1:
      return CL_D3D_DrawType1Verts(count, verts);
    case 2:
      return CL_D3D_DrawType2Verts(count, verts);
    case 3:
      return CL_D3D_DrawType3Verts(count, verts);
    case 4:
      return CL_D3D_DrawTLVertices(count, verts);
    default:
      return 1;
  }
}

// 0x004e0740 FUN_004e0740 (CL_D3D_DrawPrim)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_D3D_DrawPrim(uint32_t prim_type, uint32_t fvf_mode, const void* verts, int32_t count) {
  if (CL_GLOBAL_VAR(uint32_t, g_D3DRenderPrimitiveReady, 0x005d6344) == 0) {
    return 1;
  }
  if (count < 1) {
    return 0;
  }
  CL_GLOBAL_VAR(uint32_t, g_D3DDrawCallCount, 0x00a5d150) += 1U;
  uintptr_t dev_addr = CL_GLOBAL_VAR(uintptr_t, g_D3DDeviceGlobal, 0x00b4dbd0);
  if (dev_addr != 0) {
    void* dev = reinterpret_cast<void*>(dev_addr);
    void** vt = *reinterpret_cast<void***>(dev);
    typedef int32_t (CL_STDCALL *PFN_SetPS)(void*, uint32_t);
    reinterpret_cast<PFN_SetPS>(vt[0x160 / 4])(dev, 0U);
  }
  return CL_D3D_SubmitVertices(prim_type, fvf_mode, verts, count);
}

// 0x004e1e30 FUN_004e1e30
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_BatchExpandStrip2(void* buf, int32_t vert_count, uint32_t stride) {
  int32_t pairs = vert_count - 3;
  if (pairs > 0) {
    uint8_t* p = reinterpret_cast<uint8_t*>(buf);
    for (int32_t c = pairs; c > 0; --c) {
      const uint8_t* s_cur = p + static_cast<size_t>(c) * stride;
      const uint8_t* s_nxt = s_cur + stride;
      const uint8_t* s_last = p + static_cast<size_t>(c + 2) * stride;
      uint8_t* d0 = p + static_cast<size_t>(c * 3) * stride;
      uint8_t* d1 = p + static_cast<size_t>(c * 3 + 1) * stride;
      uint8_t* d2 = p + static_cast<size_t>(c * 3 + 2) * stride;
      if ((c & 1) == 0) {
        memmove(d2, s_nxt, stride);
        memmove(d1, s_last, stride);
        memmove(d0, s_cur, stride);
      } else {
        memmove(d2, s_cur, stride);
        memmove(d1, s_nxt, stride);
        memmove(d0, s_last, stride);
      }
    }
  }
  return (vert_count - 2) * 3;
}

// 0x004e1f60 FUN_004e1f60
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_BatchExpandFan3(void* buf, int32_t vert_count, uint32_t stride) {
  int32_t tris = vert_count - 3;
  if (tris > 0) {
    uint8_t* p = reinterpret_cast<uint8_t*>(buf);
    for (int32_t c = tris; c > 0; --c) {
      const uint8_t* v_c = p + static_cast<size_t>(c) * stride;
      uint8_t* d0 = p + static_cast<size_t>(c * 3) * stride;
      uint8_t* d1 = p + static_cast<size_t>(c * 3 + 1) * stride;
      uint8_t* d2 = p + static_cast<size_t>(c * 3 + 2) * stride;
      memcpy(d2, v_c + stride, stride);
      memcpy(d1, v_c, stride);
      memcpy(d0, p, stride);
    }
  }
  return vert_count * 3 - 6;
}

// 0x00407080 FUN_00407080 (CL_2D_BeginBatch)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_2D_BeginBatch(uint32_t prim_type, int32_t fvf_mode) {
  CL_GLOBAL_VAR(uint32_t, g_2DBatchCount, 0x00670988) = 0;
  CL_GLOBAL_VAR(uint32_t, g_2DBatchTexHandle, 0x00670984) = prim_type;
  CL_GLOBAL_VAR(uint32_t, g_2DBatchFvfMode, 0x0067098c) = static_cast<uint32_t>(fvf_mode);
  if (fvf_mode == 1) {
    CL_GLOBAL_VAR(uintptr_t, g_2DBatchBasePtr, 0x0067097c) = get_vbuf_base(0);
    CL_GLOBAL_VAR(uint32_t, g_2DBatchStride, 0x00670980) = 0x38U;
  } else if (fvf_mode == 2) {
    CL_GLOBAL_VAR(uintptr_t, g_2DBatchBasePtr, 0x0067097c) = get_vbuf_base(1);
    CL_GLOBAL_VAR(uint32_t, g_2DBatchStride, 0x00670980) = 0x2cU;
  } else if (fvf_mode == 3) {
    CL_GLOBAL_VAR(uintptr_t, g_2DBatchBasePtr, 0x0067097c) = get_vbuf_base(2);
    CL_GLOBAL_VAR(uint32_t, g_2DBatchStride, 0x00670980) = 0x2cU;
  } else {
    CL_GLOBAL_VAR(uintptr_t, g_2DBatchBasePtr, 0x0067097c) = get_vbuf_base(3);
    CL_GLOBAL_VAR(uint32_t, g_2DBatchStride, 0x00670980) = 0x24U;
  }
  set_vbuf_slot(0, get_vbuf_base(0));
  set_vbuf_slot(1, get_vbuf_base(1));
  set_vbuf_slot(2, get_vbuf_base(2));
  set_vbuf_slot(3, get_vbuf_base(3));
  CL_GLOBAL_VAR(uint32_t, g_2DBatchActive, 0x00670994) = 1;
}

// 0x00407130 FUN_00407130 (CL_2D_FlushBatch)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_2D_FlushBatch(void) {
  const uint32_t cnt = CL_GLOBAL_VAR(uint32_t, g_2DBatchCount, 0x00670988);
  if (cnt > 1) {
    CL_GLOBAL_VAR(uint32_t, g_2DTexQueueBusy, 0x00670990) = 1;
    d3d_set_tss(0, 0x10, 2);
    d3d_set_tss(0, 0x11, 2);
    CL_D3D_DrawPrim(
        CL_GLOBAL_VAR(uint32_t, g_2DBatchTexHandle, 0x00670984),
        CL_GLOBAL_VAR(uint32_t, g_2DBatchFvfMode, 0x0067098c),
        reinterpret_cast<const void*>(CL_GLOBAL_VAR(uintptr_t, g_2DBatchBasePtr, 0x0067097c)),
        static_cast<int32_t>(cnt));
    CL_GLOBAL_VAR(uint32_t, g_2DTexQueueBusy, 0x00670990) = 0;
  }
  CL_GLOBAL_VAR(uint32_t, g_2DBatchActive, 0x00670994) = 0;
}

// 0x004071a0 FUN_004071a0 (CL_2D_EmitVerticesScaled)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_2D_EmitVerticesScaled(
    int32_t prim_type, int32_t fvf_mode, const void* verts, int32_t vert_count, uint8_t half_px_bias) {
  if (CL_GLOBAL_VAR(uint32_t, g_2DBatchActive, 0x00670994) != 0 &&
      static_cast<uint32_t>(fvf_mode) != CL_GLOBAL_VAR(uint32_t, g_2DBatchFvfMode, 0x0067098c)) {
    return 0;
  }
  if (vert_count > 0x1f) {
    return 0;
  }

  float dst_w, dst_h;
  if (CL_GLOBAL_VAR(uint32_t, g_UseCustomResolution, 0x00a5d3b8) == 0) {
    dst_w = static_cast<float>(CL_GLOBAL_VAR(uint32_t, g_ScreenW, 0x00630ba0));
    dst_h = static_cast<float>(CL_GLOBAL_VAR(uint32_t, g_ScreenH, 0x00630ba4));
  } else {
    dst_w = static_cast<float>(CL_GLOBAL_VAR(uint32_t, g_CustomScreenW, 0x00a5d180));
    dst_h = static_cast<float>(CL_GLOBAL_VAR(uint32_t, g_CustomScreenH, 0x00a5d3b4));
  }
  const float sx = dst_w / 512.0f;
  const float sy = dst_h / 448.0f;

  // Ensure vbuf pointers are seeded when unbatched
  if (CL_GLOBAL_VAR(uint32_t, g_2DBatchActive, 0x00670994) == 0) {
    set_vbuf_slot(0, get_vbuf_base(0));
    set_vbuf_slot(1, get_vbuf_base(1));
    set_vbuf_slot(2, get_vbuf_base(2));
    set_vbuf_slot(3, get_vbuf_base(3));
  }

  uint32_t strides[4] = { 0x38U, 0x2cU, 0x2cU, 0x24U };
  if (fvf_mode < 1 || fvf_mode > 4) {
    return 0;
  }
  const int slot = fvf_mode - 1;
  uint8_t* out_base = reinterpret_cast<uint8_t*>(get_vbuf_slot(slot));
  const uint32_t stride = strides[slot];
  const uint8_t* src = reinterpret_cast<const uint8_t*>(verts);
  for (int32_t i = 0; i < vert_count; ++i) {
    memcpy(out_base + i * stride, src + i * stride, stride);
    float* xy = reinterpret_cast<float*>(out_base + i * stride);
    xy[0] *= sx;
    xy[1] *= sy;
  }

  if (half_px_bias == 1 && fvf_mode == 4 && vert_count == 2) {
    float* p0 = reinterpret_cast<float*>(out_base);
    p0[7] += 0.5f;   // +0x1c (v0.u)
    p0[16] -= 0.5f;  // +0x40 (v1.u)
    p0[8] += 0.5f;   // +0x20 (v0.v)
    p0[17] -= 0.5f;  // +0x44 (v1.v)
  }

  if (CL_GLOBAL_VAR(uint32_t, g_2DBatchActive, 0x00670994) == 0) {
    CL_GLOBAL_VAR(uint32_t, g_2DTexQueueBusy, 0x00670990) = 1;
    d3d_set_tss(0, 0x10, 2);
    d3d_set_tss(0, 0x11, 2);
    const uint32_t r = CL_D3D_DrawPrim(static_cast<uint32_t>(prim_type), static_cast<uint32_t>(fvf_mode),
                                       out_base, vert_count);
    CL_GLOBAL_VAR(uint32_t, g_2DTexQueueBusy, 0x00670990) = 0;
    return r;
  }

  const uint32_t batch_stride = CL_GLOBAL_VAR(uint32_t, g_2DBatchStride, 0x00670980);
  if (prim_type == 2) {
    vert_count = CL_BatchExpandStrip2(out_base, vert_count, batch_stride);
  } else if (prim_type == 3) {
    vert_count = CL_BatchExpandFan3(out_base, vert_count, batch_stride);
  }
  CL_GLOBAL_VAR(uint32_t, g_2DBatchCount, 0x00670988) += static_cast<uint32_t>(vert_count);
  for (int i = 0; i < 4; ++i) {
    set_vbuf_slot(i, get_vbuf_slot(i) + static_cast<uintptr_t>(vert_count) * strides[i]);
  }
  return 1;
}

// 0x004f7510 FUN_004f7510 (CL_D3D_SetBlendFogPreset)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_D3D_SetBlendFogPreset(uint32_t flags) {
  uint32_t res = 3U;
  switch (flags & 7U) {
    case 0U: res = 10U; break;
    case 1U: res = 11U; break;
    case 2U: res = 12U; break;
    case 3U: res = 1U;  break;
    case 4U: res = 2U;  break;
    case 5U: res = 3U;  break;
    case 6U: res = 4U;  break;
    default: break;
  }
  if (((static_cast<int32_t>(flags) >> 4) & 1) == 0) {
    d3d_set_tex(0U, nullptr);
  } else {
    const uintptr_t tex_obj = CL_GLOBAL_VAR(uintptr_t, g_D3DBoundTexHandle, 0x00b4dbcc);
    if (tex_obj != 0U) {
      const uintptr_t d3d_tex = *reinterpret_cast<const uintptr_t*>(tex_obj + 0x220U);
      d3d_set_tex(0U, reinterpret_cast<void*>(d3d_tex));
    }
  }
  if (((static_cast<int32_t>(flags) >> 5) & 1) == 0) {
    d3d_set_rs(0x1cU, 0U);
  } else {
    d3d_set_rs(0x1cU, 1U);
  }
  if (((static_cast<int32_t>(flags) >> 5) & 2) == 0) {
    CL_D3D_SetStateFlag(0x1eU, 0);
  } else {
    CL_D3D_SetStateFlag(0x1eU, 1);
  }
  return res;
}

// 0x004e9cc0 FUN_004e9cc0 (CL_Overlay_SetFadeWords)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Overlay_SetFadeWords(uint32_t frames) {
  const uint16_t v = static_cast<uint16_t>(frames & 0xffffU);
  CL_GLOBAL_PTR(uint16_t, g_OverlayFadeWords, 0x00a641fa)[1] = v;
  CL_GLOBAL_PTR(uint16_t, g_OverlayFadeWords, 0x00a641fa)[0] = v;
}

// 0x004e9ce0 FUN_004e9ce0 (CL_Overlay_ResetFadeWords)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Overlay_ResetFadeWords(void) {
  CL_GLOBAL_PTR(uint16_t, g_OverlayFadeWords, 0x00a641fa)[1] = 0U;
  CL_GLOBAL_PTR(uint16_t, g_OverlayFadeWords, 0x00a641fa)[0] = 0U;
}

// 0x004f6d70 FUN_004f6d70 (CL_Mat4_TransformPointsFixed)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Mat4_TransformPointsFixed(
    int32_t* dst, const float* mat16, const float* src, int32_t count, int32_t no_fix16) {
  for (int32_t i = 0; i < count; ++i) {
    float tmp[4] = {};
    CL_Vec3_TransformVec4W(tmp, mat16, src + static_cast<size_t>(i) * 4U);
    int32_t* out = dst + static_cast<size_t>(i) * 4U;
    for (int32_t k = 0; k < 4; ++k) {
      out[k] = (no_fix16 == 0) ? float_to_fp4(tmp[k]) : static_cast<int32_t>(tmp[k]);
    }
  }
}

// 0x00484de0 FUN_00484de0 (CL_Gs_ClutBankToSubIdx)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_Gs_ClutBankToSubIdx(int32_t v) {
  if (v > 7 && v < 0xb) return v - 8;
  if (v > 0x17 && v < 0x1a) return v - 0x18;
  if (v > 0x20 && v < 0x23) return v - 0x21;
  if (v > 0x25 && v < 0x28) return v - 0x26;
  if (v < 0x2d || v > 0x2e) return 0;
  return v - 0x2d;
}

extern "C" void     CL_CDECL CL_D3D_PopRenderTarget(void);       // 0x005457e0
extern "C" void*    CL_CDECL CL_Offscreen_GetTexDesc(uint32_t slot); // 0x004e2ad0
extern "C" uint32_t CL_CDECL CL_Offscreen_BeginSlot(uint32_t slot);  // 0x004e2580

// 0x004e2a90 FUN_004e2a90 (CL_Offscreen_SwitchSlot)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Offscreen_SwitchSlot(uint32_t slot) {
  if (CL_GLOBAL_VAR(uint32_t, g_UseCustomResolution, 0x00a5d3b8) == 0U) {
    CL_Offscreen_BeginSlot(slot);
    return 1U;
  }
  CL_D3D_PopRenderTarget();
  CL_Offscreen_BeginSlot(slot);
  return 1U;
}

// 0x00484e30 FUN_00484e30 (CL_Gs_WriteReg)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_Gs_WriteReg(
    uint32_t reg, int32_t ctx, uint32_t lo, uint32_t hi, uintptr_t out_pkt) {
  (void)out_pkt;
  if (ctx != 0) return 0;
  const uint64_t val = static_cast<uint64_t>(lo) | (static_cast<uint64_t>(hi) << 32);
  switch (reg) {
    case 6U:
    case 7U: {
      bool is_rt = false;
      void* tex = nullptr;
      const uint32_t tbp = lo & 0x3fffU;
      if (tbp > 0x3a00U) return 0;
      if (tbp < 0x2381U) {
        if (tbp == 0x2380U) {
          tex = CL_Offscreen_GetTexDesc(4U);
          CL_GLOBAL_VAR(int32_t, g_D3DTexCurW_005d30c8, 0x005d30c8) = 0x200;
          CL_GLOBAL_VAR(int32_t, g_D3DTexCurH_005d30cc, 0x005d30cc) = 0x200;
          is_rt = true;
        } else if (tbp < 0x0e01U) {
          if (tbp == 0x0e00U || tbp == 0U) {
            tex = CL_Offscreen_GetTexDesc(1U);
            CL_GLOBAL_VAR(int32_t, g_D3DTexCurW_005d30c8, 0x005d30c8) =
                static_cast<int32_t>(CL_GLOBAL_VAR(uint32_t, g_Unk005d6354, 0x005d6354));
            CL_GLOBAL_VAR(int32_t, g_D3DTexCurH_005d30cc, 0x005d30cc) =
                static_cast<int32_t>(CL_GLOBAL_VAR(uint32_t, g_Unk005d6358, 0x005d6358));
            is_rt = true;
          } else if (tbp == 0x20U) {
            tex = CL_Offscreen_GetTexDesc(2U);
            CL_GLOBAL_VAR(int32_t, g_D3DTexCurW_005d30c8, 0x005d30c8) =
                static_cast<int32_t>(CL_GLOBAL_VAR(uint32_t, g_Unk005d6354, 0x005d6354));
            CL_GLOBAL_VAR(int32_t, g_D3DTexCurH_005d30cc, 0x005d30cc) =
                static_cast<int32_t>(CL_GLOBAL_VAR(uint32_t, g_Unk005d6358, 0x005d6358));
            is_rt = true;
          } else {
            return 0;
          }
        } else if (tbp == 0x1c00U) {
          tex = CL_Offscreen_GetTexDesc(2U);
          CL_GLOBAL_VAR(int32_t, g_D3DTexCurW_005d30c8, 0x005d30c8) =
              static_cast<int32_t>(CL_GLOBAL_VAR(uint32_t, g_Unk005d6354, 0x005d6354));
          CL_GLOBAL_VAR(int32_t, g_D3DTexCurH_005d30cc, 0x005d30cc) =
              static_cast<int32_t>(CL_GLOBAL_VAR(uint32_t, g_Unk005d6358, 0x005d6358));
          is_rt = true;
        } else if (tbp == 0x2300U) {
          tex = CL_Offscreen_GetTexDesc(3U);
          CL_GLOBAL_VAR(int32_t, g_D3DTexCurW_005d30c8, 0x005d30c8) = 0x200;
          CL_GLOBAL_VAR(int32_t, g_D3DTexCurH_005d30cc, 0x005d30cc) = 0x200;
          is_rt = true;
        } else {
          return 0;
        }
      } else if (tbp < 0x3981U) {
        if (tbp == 0x3980U) {
          CL_GLOBAL_VAR(int32_t, g_D3DTexCurW_005d30c8, 0x005d30c8) = 0x80;
          CL_GLOBAL_VAR(int32_t, g_D3DTexCurH_005d30cc, 0x005d30cc) = 0x80;
          tex = cl_ptr32_decode<void>(CL_GLOBAL_VAR(uint32_t, g_Unk00a85eb4, 0x00a85eb4));
        } else if (tbp == 0x3700U) {
          CL_GLOBAL_VAR(int32_t, g_D3DTexCurW_005d30c8, 0x005d30c8) = 0x400;
          CL_GLOBAL_VAR(int32_t, g_D3DTexCurH_005d30cc, 0x005d30cc) = 0x80;
          tex = cl_ptr32_decode<void>(CL_GLOBAL_VAR(uint32_t, g_Unk00a8ed14, 0x00a8ed14));
        } else if (tbp == 0x3900U) {
          CL_GLOBAL_VAR(int32_t, g_D3DTexCurW_005d30c8, 0x005d30c8) = 0x80;
          CL_GLOBAL_VAR(int32_t, g_D3DTexCurH_005d30cc, 0x005d30cc) = 0x80;
          tex = reinterpret_cast<void*>(CL_GLOBAL_VAR(uintptr_t, g_EnvTexHandle, 0x00a63ad8));
        } else {
          return 0;
        }
      } else if (tbp == 0x3a00U) {
        CL_GLOBAL_VAR(int32_t, g_D3DTexCurW_005d30c8, 0x005d30c8) = 0x400;
        CL_GLOBAL_VAR(int32_t, g_D3DTexCurH_005d30cc, 0x005d30cc) = 0x100;
        tex = cl_ptr32_decode<void>(CL_GLOBAL_VAR(uint32_t, g_Unk00a85eb8, 0x00a85eb8));
      } else {
        return 0;
      }
      const uint32_t tfx = (hi >> 3) & 3U;
      if (tfx == 0U) {
        CL_D3D_SetStateFlag(0x78U, is_rt ? 10 : 0);
      } else if (tfx == 1U) {
        CL_D3D_SetStateFlag(0x78U, is_rt ? 0xb : 1);
      } else {
        d3d_set_tss(0U, 1U, 4U);
        d3d_set_tss(0U, 2U, 2U);
        d3d_set_tss(0U, 3U, 0U);
        d3d_set_tss(0U, 4U, 4U);
        d3d_set_tss(0U, 5U, 2U);
        d3d_set_tss(0U, 6U, 0U);
      }
      const uint32_t cbp = static_cast<uint32_t>((val >> 37) & 0x3fffULL);
      if (CL_Gs_ClutBankToSubIdx(static_cast<int32_t>(cbp) - 0x35a0) != 0) {
        tex = cl_ptr32_decode<void>(CL_GLOBAL_VAR(uint32_t, g_Unk00a89ec8, 0x00a89ec8));
      }
      if (tex != nullptr) { /* 0x485489: test %ebp,%ebp; je 0x4854e8 */
        uintptr_t pal_addr = 0U;
        memcpy(&pal_addr, static_cast<const uint8_t*>(tex) + 0x220U + sizeof(void*), sizeof(uintptr_t));
        if (pal_addr != 0U) {
          if (cbp >= 0x35a0U && cbp <= 0x35ceU) {
            const uint8_t* src = CL_GLOBAL_PTR(uint8_t, g_Unk00a89ef4, 0x00a89ef4) +
                                 static_cast<size_t>(cbp - 0x35a0U) * 0x40U;
            memcpy(reinterpret_cast<void*>(pal_addr), src, 0x40U);
          } else if (cbp >= 0x3500U && cbp <= 0x3547U) {
            const uint8_t* src = CL_GLOBAL_PTR(uint8_t, g_Unk00a81084, 0x00a81084) +
                                 static_cast<size_t>((cbp - 0x3500U) >> 2U) * 0x400U;
            memcpy(reinterpret_cast<void*>(pal_addr), src, 0x400U);
          }
        }
      }
      CL_D3D_SetActiveTexture(reinterpret_cast<uintptr_t>(tex));
      CL_GLOBAL_VAR(uint32_t, g_D3DRenderPrimitiveReady, 0x005d6344) &= (tex != nullptr) ? ~0U : 0U; /* 0x4854f6: neg %ebp; 0x485489: test %ebp,%ebp; je 0x4854e8 */
      return 0;
    }
    case 8U:
    case 9U: {
      const uint32_t wms = lo & 3U;
      CL_D3D_SetStateFlag(0x6eU, (wms == 1U || wms == 2U) ? 1 : 0);
      const uint32_t wmt = static_cast<uint32_t>((val >> 2) & 3ULL);
      CL_D3D_SetStateFlag(0x6fU, (wmt == 1U || wmt == 2U) ? 1 : 0);
      return 0;
    }
    case 0x14U:
    case 0x15U:
      CL_D3D_SetStateFlag(100U, static_cast<int32_t>((val >> 5) & 1ULL));
      return 0;
    case 0x42U:
    case 0x43U: {
      const uint32_t a = lo & 3U;
      const uint32_t b = static_cast<uint32_t>((val >> 2) & 3ULL);
      const uint32_t c = static_cast<uint32_t>((val >> 4) & 3ULL);
      const uint32_t d = static_cast<uint32_t>((val >> 6) & 3ULL);
      const uint32_t fix = static_cast<uint32_t>((val >> 32) & 0xffULL);
      CL_GLOBAL_VAR(uint32_t, g_RenderAlphaOverrideFlag, 0x00acad5c) = 0U;
      CL_GLOBAL_VAR(int32_t, g_RenderAlphaOverrideVal, 0x00acad60) = 0;
      if (c == 0U) {
        if (a == 0U && b == 2U && d == 1U) {
          d3d_set_rs(0x13U, 5U);
          d3d_set_rs(0x14U, 2U);
          CL_D3D_SetStateFlag(0x1eU, 1);
          return 0;
        }
        if (a == 2U && b == 0U && d == 1U) {
          CL_D3D_SetStateFlag(0x1fU, 2);
          CL_D3D_SetStateFlag(0x1eU, 1);
          return 0;
        }
      } else if (c == 2U) {
        CL_GLOBAL_VAR(uint32_t, g_RenderAlphaOverrideFlag, 0x00acad5c) = 1U;
        CL_GLOBAL_VAR(int32_t, g_RenderAlphaOverrideVal, 0x00acad60) = static_cast<int32_t>(fix);
        if (a == 0U && b == 1U && d == 2U) {
          d3d_set_rs(0x13U, 10U);
          d3d_set_rs(0x14U, 1U);
          CL_D3D_SetStateFlag(0x1eU, 1);
          return 0;
        }
        if (a == 0U && b == 2U && d == 1U) {
          d3d_set_rs(0x13U, 5U);
          d3d_set_rs(0x14U, 2U);
          CL_D3D_SetStateFlag(0x1eU, 1);
          return 0;
        }
        if (a == 2U && b == 0U && d == 1U) {
          d3d_set_rs(0x13U, 1U);
          d3d_set_rs(0x14U, 4U);
          CL_D3D_SetStateFlag(0x1eU, 1);
          return 0;
        }
        if (a == 1U && b == 0U && d == 0U) {
          d3d_set_rs(0x13U, 9U);
          d3d_set_rs(0x14U, 2U);
          CL_D3D_SetStateFlag(0x1eU, 1);
          return 0;
        }
      }
      if (c == 0U || c == 1U || c == 2U) {
        CL_D3D_SetStateFlag(0x1fU, 0);
      }
      CL_D3D_SetStateFlag(0x1eU, 1);
      return 0;
    }
    case 0x47U:
    case 0x48U: {
      CL_D3D_SetStateFlag(0x14U, (lo & 1U) != 0U ? 1 : 0);
      const uint32_t atst = static_cast<uint32_t>((val >> 1) & 7ULL);
      CL_D3D_SetStateFlag(0xbU, 1);
      static const int32_t kCmpMap[8] = { 8, 8, 2, 4, 3, 7, 5, 6 };
      CL_D3D_SetStateFlag(0x15U, kCmpMap[atst]);
      if (atst == 0U) CL_D3D_SetStateFlag(0xbU, 0);
      CL_D3D_SetStateFlag(0x16U, static_cast<int32_t>((val >> 4) & 0xffULL));
      const uint32_t ztst = static_cast<uint32_t>((val >> 17) & 3ULL);
      CL_D3D_SetStateFlag(10U, (ztst >= 2U) ? 1 : 0);
      return 0;
    }
    case 0x4cU:
    case 0x4dU: {
      const uint32_t fbp = lo & 0x1ffU;
      if (fbp > 0x11cU) return 0;
      if (fbp > 0xe0U) {
        if (fbp == 0x118U) {
          CL_Offscreen_SwitchSlot(3U);
          CL_GLOBAL_VAR(int32_t, g_Unk005d30c0, 0x005d30c0) = 0x200;
          CL_GLOBAL_VAR(int32_t, g_Unk005d30c4, 0x005d30c4) = 0x200;
        } else if (fbp == 0x11cU) {
          CL_Offscreen_SwitchSlot(4U);
          CL_GLOBAL_VAR(int32_t, g_Unk005d30c0, 0x005d30c0) = 0x200;
          CL_GLOBAL_VAR(int32_t, g_Unk005d30c4, 0x005d30c4) = 0x200;
        }
        return 0;
      }
      if (fbp == 0xe0U || fbp == 1U) {
        CL_Offscreen_SwitchSlot(2U);
        CL_GLOBAL_VAR(int32_t, g_Unk005d30c0, 0x005d30c0) = 0x200;
        CL_GLOBAL_VAR(int32_t, g_Unk005d30c4, 0x005d30c4) = 0x1c0;
      } else if (fbp == 0U || fbp == 0x70U) {
        CL_Offscreen_SwitchSlot(1U);
        CL_GLOBAL_VAR(int32_t, g_Unk005d30c0, 0x005d30c0) = 0x200;
        CL_GLOBAL_VAR(int32_t, g_Unk005d30c4, 0x005d30c4) = 0x1c0;
      }
      return 0;
    }
    case 0x4eU:
    case 0x4fU:
      if ((hi & 1U) == 0U) CL_D3D_SetStateFlag(0xbU, 1);
      else CL_D3D_SetStateFlag(0xbU, 0);
      return 0;
    default:
      return 0;
  }
}

// 0x00485760 FUN_00485760 (CL_D3D_PrepareAdditiveRenderState)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_D3D_PrepareAdditiveRenderState(void) {
  CL_D3D_SetDefaultStates();
  if (CL_GLOBAL_VAR(uintptr_t, g_D3DDeviceGlobal, 0x00b4dbd0) != 0U) {
    d3d_set_rs(0x13U, 2U);
    d3d_set_rs(0x14U, 1U);
  }
  CL_D3D_SetStateFlag(0x14U, 0);
  CL_D3D_SetStateFlag(10U, 1);
  CL_D3D_SetStateFlag(0x0bU, 1);
  CL_D3D_SetStateFlag(0x1eU, 0);
  CL_D3D_SetStateFlag(100U, 1);
  CL_D3D_SetStateFlag(0x6eU, 1);
  CL_D3D_SetStateFlag(0x6fU, 1);
  d3d_set_rs(0x16U, 1U);
  CL_GLOBAL_VAR(uint32_t, g_RenderAlphaOverrideFlag, 0x00acad5c) = 0U;
  CL_GLOBAL_VAR(int32_t, g_RenderAlphaOverrideVal, 0x00acad60) = 0;
  CL_GLOBAL_VAR(uint32_t, g_D3DRenderPrimitiveReady, 0x005d6344) = 1U;
  return 0U;
}

// 0x004ba6d0 FUN_004ba6d0 (CL_D3D_PrepareAdditiveA54)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3D_PrepareAdditiveA54(uint32_t) {
  CL_D3D_PrepareAdditiveRenderState();
}

// 0x00499f20 FUN_00499f20 (CL_D3D_PrepareAdditive814)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3D_PrepareAdditive814(uint32_t) {
  CL_D3D_PrepareAdditiveRenderState();
}

// 0x004b0600 FUN_004b0600 (CL_D3D_PrepareAdditive854)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3D_PrepareAdditive854(uint32_t) {
  CL_D3D_PrepareAdditiveRenderState();
}

// 0x004fd340 FUN_004fd340 (CL_Scene_SetFadeLevel)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Scene_SetFadeLevel(uint32_t v) {
  CL_GLOBAL_VAR(uint32_t, g_SceneFadeLevel_00ad039c, 0x00ad039c) = v;
}

// 0x00488150 FUN_00488150 (CL_Gs_ResetTexSlotRing)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Gs_ResetTexSlotRing(void) {
  uint8_t* r = CL_GLOBAL_PTR(uint8_t, g_GsTexSlotRing_00696df8, 0x00696df8);
  for (int32_t i = 0; i < 0x40; ++i) {
    r[i] = static_cast<uint8_t>(i);
  }
  const uint32_t cap = 0x40U;
  memcpy(r + 0x40U, &cap, 4U);
}

// 0x004f7430 FUN_004f7430 (CL_Color_UnpackIntRgba)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Color_UnpackIntRgba(float* out4, const int32_t* in4) {
  out4[0] = static_cast<float>(in4[0]) * 0.0078125f;
  out4[1] = static_cast<float>(in4[1]) * 0.0078125f;
  out4[2] = static_cast<float>(in4[2]) * 0.0078125f;
  if (out4[0] > 1.0f || out4[1] > 1.0f || out4[2] > 1.0f) {
    float mx = 0.0f;
    for (int32_t i = 0; i < 3; ++i) {
      if (mx < out4[i]) mx = out4[i];
    }
    const float inv = 1.0f / mx;
    for (int32_t i = 0; i < 3; ++i) {
      out4[i] *= inv;
    }
  }
  if (CL_GLOBAL_VAR(uint32_t, g_RenderAlphaOverrideFlag, 0x00acad5c) != 0U) {
    out4[3] = static_cast<float>(CL_GLOBAL_VAR(int32_t, g_RenderAlphaOverrideVal, 0x00acad60)) * 0.0078125f;
    return;
  }
  if (in4[3] < 0x81) {
    out4[3] = static_cast<float>(in4[3]) * 0.0078125f;
    return;
  }
  out4[3] = 1.0f;
}

// 0x004e07a0 FUN_004e07a0 (CL_2DPrim_BeginPreset)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_2DPrim_BeginPreset(uint32_t flags) {
  CL_GLOBAL_VAR(uint32_t, g_2DPrimPresetRet, 0x00a5d174) = CL_D3D_SetBlendFogPreset(flags);
  CL_GLOBAL_VAR(int32_t, g_2DPrimIdxCount, 0x00a5d16c) = 0;
}

// 0x004e07c0 FUN_004e07c0 (CL_2DPrim_EndPreset)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_2DPrim_EndPreset(void) {
  const int32_t cnt = CL_GLOBAL_VAR(int32_t, g_2DPrimIdxCount, 0x00a5d16c);
  if (cnt > 1) {
    CL_D3D_DrawPrim(CL_GLOBAL_VAR(uint32_t, g_2DPrimPresetRet, 0x00a5d174), 3U,
                    CL_GLOBAL_PTR(uint8_t, g_2DVertBuf3, 0x00ab0d58), cnt);
  }
}

// 0x004e0cd0 FUN_004e0cd0 (CL_2DPrim_ResetBatchZ)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_2DPrim_ResetBatchZ(uint32_t flags) {
  CL_D3D_SetBlendFogPreset(flags);
  CL_GLOBAL_VAR(uint32_t, g_2DPrimFlushA, 0x00a5d164) = 1U;
  CL_GLOBAL_VAR(uint32_t, g_2DPrimFlushB, 0x00a5d170) = 0U;
}

// 0x004e1400 FUN_004e1400 (CL_2DPrim_ResetBatchZProxy)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_2DPrim_ResetBatchZProxy(uint32_t flags) {
  CL_2DPrim_ResetBatchZ(flags);
}

// 0x004e0910 FUN_004e0910 (CL_2DPrim_FlushTriangles)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_2DPrim_FlushTriangles(void) {
  const int32_t cnt = CL_GLOBAL_VAR(int32_t, g_2DPrimTriVertCount, 0x00a5d178);
  if (cnt > 2) {
    CL_D3D_DrawPrim(CL_GLOBAL_VAR(uint32_t, g_2DPrimBatchMode, 0x00a5d158), 3U,
                    CL_GLOBAL_PTR(uint8_t, g_2DVertBuf3, 0x00ab0d58), cnt);
  }
}

// 0x00485f50 FUN_00485f50 (CL_D3D_DrawTwoVertPrim)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_D3D_DrawTwoVertPrim(
    const float* mat16, const float* pos_arr, const float* uv_arr,
    const int32_t* rgba_arr, uint32_t flags) {
  int32_t* tmp_fix = CL_GLOBAL_PTR(int32_t, g_TempFixedVerts_00ac6d58, 0x00ac6d58);
  CL_Mat4_TransformPointsFixed(tmp_fix, mat16, pos_arr, 2, 1);
  if (CL_Color_CountOverflows(reinterpret_cast<const uint32_t*>(tmp_fix), 2) != 0ULL) {
    return 0U;
  }
  uint8_t verts[2 * 0x2c]{};
  for (int32_t i = 0; i < 2; ++i) {
    uint8_t* v = verts + static_cast<size_t>(i) * 0x2cU;
    float proj[4] = {};
    CL_Fx_ProjectIntToScreen(proj, tmp_fix + static_cast<size_t>(i) * 4U);
    memcpy(v + 0x00U, proj, 12U);
    const float w_one = 1.0f;
    memcpy(v + 0x0cU, &w_one, 4U);
    CL_Color_UnpackIntRgba(reinterpret_cast<float*>(v + 0x10U), rgba_arr + static_cast<size_t>(i) * 4U);
    CL_Vec3_CopyXYSetZ1(reinterpret_cast<float*>(v + 0x20U), uv_arr + static_cast<size_t>(i) * 4U);
  }
  const uint32_t p = CL_D3D_SetBlendFogPreset(flags);
  CL_D3D_DrawPrim(p, 3U, verts, 2);
  return 0U;
}

// 0x0048ab20 FUN_0048ab20 (CL_ScreenVerts_Flush)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_ScreenVerts_Flush(void) {
  const int32_t cnt = CL_GLOBAL_VAR(int32_t, g_D3DScreenVertCnt_007b4174, 0x007b4174);
  if (cnt > 2) {
    CL_D3D_DrawPrim(1U, 3U, CL_GLOBAL_PTR(uint8_t, g_D3DScreenVertBuf_0079e120, 0x0079e120), cnt);
  }
  return 0U;
}

// 0x0048a9a0 FUN_0048a9a0 (CL_ScreenVerts_PushTris)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_ScreenVerts_PushTris(
    const float* mat16, const float* pos_arr, const int32_t* uv_fix16_arr,
    const int32_t* rgba_arr, int32_t vert_count) {
  const int32_t n_tris = vert_count - 2;
  int32_t pushed = 0;
  if (n_tris <= 0) return;
  int32_t* tmp_fix = CL_GLOBAL_PTR(int32_t, g_TempFixedVerts_00ac6d58, 0x00ac6d58);
  uint8_t* vbuf = CL_GLOBAL_PTR(uint8_t, g_D3DScreenVertBuf_0079e120, 0x0079e120);
  const int32_t base_cnt = CL_GLOBAL_VAR(int32_t, g_D3DScreenVertCnt_007b4174, 0x007b4174);
  const float tex_w = static_cast<float>(CL_GLOBAL_VAR(int32_t, g_D3DTexCurW_005d30c8, 0x005d30c8));
  const float tex_h = static_cast<float>(CL_GLOBAL_VAR(int32_t, g_D3DTexCurH_005d30cc, 0x005d30cc));
  for (int32_t tri = 0; tri < n_tris; ++tri) {
    int32_t overflow = 0;
    int32_t cur = pushed;
    for (int32_t k = 0; k < 3; ++k) {
      const int32_t idx = tri + k;
      CL_Mat4_TransformVec4W(tmp_fix, mat16, pos_arr + static_cast<size_t>(idx) * 4U, 0);
      if (CL_Color_ClassifyOverflowBits(reinterpret_cast<const uint32_t*>(tmp_fix)) != 0ULL) {
        ++overflow;
      }
      float proj[4] = {};
      CL_Fx_ProjectFixedToScreen(proj, tmp_fix);
      uint8_t* dst = vbuf + static_cast<size_t>(base_cnt + cur) * 0x2cU;
      memcpy(dst + 0x00U, proj, 12U);
      const float rhw = 1.0f / proj[3];
      memcpy(dst + 0x0cU, &rhw, 4U);
      CL_Color_UnpackIntRgba(reinterpret_cast<float*>(dst + 0x10U), rgba_arr + static_cast<size_t>(idx) * 4U);
      float uv[3] = {
        static_cast<float>(uv_fix16_arr[idx * 4 + 0] >> 4) / tex_w,
        static_cast<float>(uv_fix16_arr[idx * 4 + 1] >> 4) / tex_h,
        1.0f
      };
      CL_Vec3_CopyXYSetZ1(reinterpret_cast<float*>(dst + 0x20U), uv);
      ++cur;
    }
    pushed = (overflow > 0) ? (cur - 3) : cur;
  }
  if (pushed > 2) {
    CL_GLOBAL_VAR(int32_t, g_D3DScreenVertCnt_007b4174, 0x007b4174) = base_cnt + pushed;
  }
}

// 0x004e08e0 FUN_004e08e0 (CL_2DPrim_BeginTrisPreset)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_2DPrim_BeginTrisPreset(uint32_t preset) {
  CL_D3D_SetBlendFogPreset(preset);
  CL_GLOBAL_VAR(uint32_t, g_2DPrimBatchMode, 0x00a5d158) = 1U;
  CL_GLOBAL_VAR(int32_t, g_2DPrimTriVertCount, 0x00a5d178) = 0;
}

// 0x004e0940 FUN_004e0940 (CL_2DPrim_PushTransformedPoly)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_2DPrim_PushTransformedPoly(
    const float* mat16, const float* pos_arr, const float* uv_arr,
    const int32_t* rgba_arr, uint32_t flags, int32_t vert_count) {
  int32_t* tmp_fix = CL_GLOBAL_PTR(int32_t, g_TempFixedVerts_00ac6d58, 0x00ac6d58);
  CL_Mat4_TransformPointsFixed(tmp_fix, mat16, pos_arr, vert_count, 0);
  const uint32_t prim = flags & 7U;
  const bool use_fan_first = (prim == 5U);
  const bool quad_step = (prim == 3U);
  const int32_t limit = quad_step ? vert_count : (vert_count - 2);
  int32_t out_v = 0;
  if (limit > 0) {
    const int32_t def_rgba[4] = { 0x80, 0x80, 0x80, 0x80 };
    uint8_t local_2c[0x2c]{};
    uint8_t* vbuf3 = CL_GLOBAL_PTR(uint8_t, g_2DVertBuf3, 0x00ab0d58);
    int32_t outer_v = 0;
    while (outer_v < limit) {
      int32_t overflow = 3;
      for (int32_t k = 0; k < 3; ++k) {
        const int32_t cur_out = out_v;
        const int32_t base_cnt = CL_GLOBAL_VAR(int32_t, g_2DPrimTriVertCount, 0x00a5d178);
        uint8_t* dst = vbuf3 + static_cast<size_t>(base_cnt + cur_out) * 0x2cU;
        if (!(outer_v > 0 && k == 0 && use_fan_first)) {
          const int32_t src_idx = outer_v + k;
          const int32_t* v_fix = tmp_fix + static_cast<size_t>(src_idx) * 4U;
          if (CL_Color_ClassifyOverflowBits(reinterpret_cast<const uint32_t*>(v_fix)) != 0ULL) {
            --overflow;
          }
          CL_Fx_ProjectFixedToScreen(reinterpret_cast<float*>(dst), v_fix);
          const float rhw = 1.0f / *reinterpret_cast<const float*>(dst + 0x0cU);
          memcpy(dst + 0x0cU, &rhw, 4U);
          const int32_t* c_src = rgba_arr ? (rgba_arr + static_cast<size_t>(src_idx) * 4U) : def_rgba;
          CL_Color_UnpackIntRgba(reinterpret_cast<float*>(dst + 0x10U), c_src);
          CL_Vec3_CopyXYSetZ1(reinterpret_cast<float*>(dst + 0x20U), uv_arr + static_cast<size_t>(src_idx) * 4U);
        } else {
          memcpy(dst, local_2c, 0x2cU);
        }
        out_v = cur_out + 1;
      }
      if (overflow != 3) {
        out_v -= 3;
      }
      if (quad_step) {
        outer_v += 2;
      }
      ++outer_v;
    }
    if (out_v >= 3) {
      CL_GLOBAL_VAR(int32_t, g_2DPrimTriVertCount, 0x00a5d178) += out_v;
    }
  }
  return 0U;
}

// 0x004e0b40 FUN_004e0b40 (CL_2DPrim_BeginSpritePreset)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_2DPrim_BeginSpritePreset(uint32_t preset) {
  CL_D3D_SetBlendFogPreset(preset);
  CL_GLOBAL_VAR(uint32_t, g_2DPrimSpriteMode, 0x00a5d15c) = 4U;
  CL_GLOBAL_VAR(int32_t, g_2DPrimSpriteVertCount, 0x00a5d17c) = 0;
}

// 0x004e0b70 FUN_004e0b70 (CL_2DPrim_FlushSprites)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_2DPrim_FlushSprites(void) {
  const int32_t cnt = CL_GLOBAL_VAR(int32_t, g_2DPrimSpriteVertCount, 0x00a5d17c);
  if (cnt >= 2) {
    CL_D3D_DrawPrim(CL_GLOBAL_VAR(uint32_t, g_2DPrimSpriteMode, 0x00a5d15c), 3U,
                    CL_GLOBAL_PTR(uint8_t, g_2DVertBuf3, 0x00ab0d58), cnt);
  }
}

// 0x004e0ba0 FUN_004e0ba0 (CL_2DPrim_PushFixedSprites)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_2DPrim_PushFixedSprites(
    const int32_t* pos_arr, const float* uv_arr, const int32_t* rgba_arr,
    uint32_t /*flags*/, uintptr_t /*pkt*/, int32_t vert_count) {
  extern void CL_CDECL CL_Unk004f7390(void* out_v4, const int32_t* in_i3);
  const int32_t def_rgba[4] = { 0x80, 0x80, 0x80, 0x80 };
  uint8_t* vbuf3 = CL_GLOBAL_PTR(uint8_t, g_2DVertBuf3, 0x00ab0d58);
  for (int32_t i = 0; i < vert_count; ++i) {
    int32_t tmp_pos[4];
    memcpy(tmp_pos, pos_arr + static_cast<size_t>(i) * 4U, 16U);
    const int32_t base_cnt = CL_GLOBAL_VAR(int32_t, g_2DPrimSpriteVertCount, 0x00a5d17c);
    uint8_t* dst = vbuf3 + static_cast<size_t>(base_cnt + i) * 0x2cU;
    CL_Unk004f7390(dst, tmp_pos);
    const float one = 1.0f;
    memcpy(dst + 0x0cU, &one, 4U);
    const int32_t* col_src = (rgba_arr != nullptr) /* 0x4e0c35: test %ebx,%ebx; je 0x4e0c46 */
                                 ? (rgba_arr + static_cast<size_t>(i) * 4U)
                                 : def_rgba;
    CL_Color_UnpackIntRgba(reinterpret_cast<float*>(dst + 0x10U), col_src);
    if (uv_arr != nullptr) { /* 0x4e0c5e: test %eax,%eax; je 0x4e0c88 */
      CL_Vec3_CopyXYSetZ1(reinterpret_cast<float*>(dst + 0x20U), uv_arr + static_cast<size_t>(i) * 4U);
    }
  }
  CL_GLOBAL_VAR(int32_t, g_2DPrimSpriteVertCount, 0x00a5d17c) += vert_count;
  return 0U;
}

// 0x00485810 FUN_00485810 (CL_ScreenVerts_PushTrisStruct48)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_ScreenVerts_PushTrisStruct48(
    const float* mat16, const uint8_t* vbuf48, uint32_t flags, int32_t vert_count) {
  const int32_t n_tris = vert_count - 2;
  if (n_tris <= 0) return 0U;
  const bool use_fan_first = ((flags & 7U) == 5U);
  uint8_t* vbuf3 = CL_GLOBAL_PTR(uint8_t, g_2DVertBuf3, 0x00ab0d58);
  uint8_t local_2c[0x2c]{};
  int32_t out_v = 0;
  for (int32_t outer_i = 0; outer_i < n_tris; ++outer_i) {
    int32_t overflow = 3;
    for (int32_t k = 0; k < 3; ++k) {
      const int32_t cur_out = out_v;
      uint8_t* dst = vbuf3 + static_cast<size_t>(cur_out) * 0x2cU;
      if (outer_i == 0 || k >= 1 || !use_fan_first) { /* 0x48589b: test %al,%al; je 0x4858d7 */
        const uint8_t* src48 = vbuf48 + static_cast<size_t>(outer_i + k) * 0x30U;
        int32_t tmp_fix[4]{};
        CL_Mat4_TransformVec4W(tmp_fix, mat16, reinterpret_cast<const float*>(src48 + 0x20U), 0);
        if (CL_Color_ClassifyOverflowBits(reinterpret_cast<const uint32_t*>(tmp_fix)) != 0ULL) {
          --overflow;
        }
        CL_Fx_ProjectFixedToScreen(reinterpret_cast<float*>(dst), tmp_fix);
        const float rhw = 1.0f / *reinterpret_cast<const float*>(dst + 0x0cU);
        memcpy(dst + 0x0cU, &rhw, 4U);
        CL_Color_UnpackIntRgba(reinterpret_cast<float*>(dst + 0x10U),
                               reinterpret_cast<const int32_t*>(src48 + 0x10U));
        CL_Vec3_CopyXYSetZ1(reinterpret_cast<float*>(dst + 0x20U),
                            reinterpret_cast<const float*>(src48 + 0x00U));
        if (outer_i == 0 && k == 0) {
          memcpy(local_2c, vbuf3, 0x2cU);
        }
      } else {
        memcpy(dst, local_2c, 0x2cU);
      }
      out_v = cur_out + 1;
    }
    if (overflow != 3) {
      out_v -= 3;
    }
  }
  if (out_v >= 3) {
    CL_D3D_SetBlendFogPreset(flags);
    CL_D3D_DrawPrim(1U, 3U, vbuf3, out_v);
  }
  return 0U;
}

// 0x00545720 FUN_00545720 (CL_D3D_PushRenderTarget)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3D_PushRenderTarget(void* rt_obj, uint32_t a1, uint32_t a2) {
  (void)a1;
  (void)a2;
  void* dev = reinterpret_cast<void*>(CL_GLOBAL_VAR(uintptr_t, g_D3DDeviceGlobal, 0x00b4dbd0));
  void** vt = *reinterpret_cast<void***>(dev);
  typedef int32_t (CL_STDCALL *PFN_GetSurf)(void*, void**);
  typedef int32_t (CL_STDCALL *PFN_SetRT)(void*, void*, void*);
  typedef int32_t (CL_STDCALL *PFN_SetVP)(void*, const void*);
  int32_t& cnt = CL_GLOBAL_VAR(int32_t, g_D3DRtStackCount_01b774b0, 0x01b774b0);
  void* saved_rt = nullptr;
  if (reinterpret_cast<PFN_GetSurf>(vt[32])(dev, &saved_rt) < 0) return;
  CL_GLOBAL_PTR(uint32_t, g_D3DRtStackSurf_01b77170, 0x01b77170)[cnt] = cl_ptr32_encode(saved_rt);
  void* saved_ds = nullptr;
  if (reinterpret_cast<PFN_GetSurf>(vt[33])(dev, &saved_ds) < 0) return;
  CL_GLOBAL_PTR(uint32_t, g_D3DRtStackDepth_01b77490, 0x01b77490)[cnt] = cl_ptr32_encode(saved_ds);
  const uint8_t* rt = static_cast<const uint8_t*>(rt_obj);
  uint32_t new_rt_h = 0U, new_ds_h = 0U;
  memcpy(&new_rt_h, rt + 0x14U, 4U);
  memcpy(&new_ds_h, rt + 0x1cU, 4U);
  if (reinterpret_cast<PFN_SetRT>(vt[31])(
          dev, cl_ptr32_decode<void>(new_rt_h), cl_ptr32_decode<void>(new_ds_h)) < 0) {
    return;
  }
  int16_t rw = 0, rh = 0;
  memcpy(&rw, rt + 8U, 2U);
  memcpy(&rh, rt + 10U, 2U);
  struct { uint32_t x, y, w, h; float min_z, max_z; } vp = {
    0U, 0U, static_cast<uint32_t>(static_cast<int32_t>(rw)),
    static_cast<uint32_t>(static_cast<int32_t>(rh)), 0.0f, 1.0f
  };
  reinterpret_cast<PFN_SetVP>(vt[40])(dev, &vp);
  CL_GLOBAL_PTR(uint32_t, g_D3DRtStackObj_01b771b0, 0x01b771b0)[cnt] = cl_ptr32_encode(rt_obj);
  cnt = cnt + 1;
}

// 0x005457e0 FUN_005457e0 (CL_D3D_PopRenderTarget)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3D_PopRenderTarget(void) {
  int32_t& cnt = CL_GLOBAL_VAR(int32_t, g_D3DRtStackCount_01b774b0, 0x01b774b0);
  if (cnt == 0) return;
  void* dev = reinterpret_cast<void*>(CL_GLOBAL_VAR(uintptr_t, g_D3DDeviceGlobal, 0x00b4dbd0));
  void** vt = *reinterpret_cast<void***>(dev);
  typedef int32_t (CL_STDCALL *PFN_SetRT)(void*, void*, void*);
  typedef uint32_t (CL_STDCALL *PFN_Release)(void*);
  typedef int32_t (CL_STDCALL *PFN_SetVP)(void*, const void*);
  uint32_t* surf_stk = CL_GLOBAL_PTR(uint32_t, g_D3DRtStackSurf_01b77170, 0x01b77170);
  uint32_t* obj_stk = CL_GLOBAL_PTR(uint32_t, g_D3DRtStackObj_01b771b0, 0x01b771b0);
  uint32_t* depth_stk = CL_GLOBAL_PTR(uint32_t, g_D3DRtStackDepth_01b77490, 0x01b77490);
  cnt = cnt - 1;
  void* prev_rt = cl_ptr32_decode<void>(surf_stk[cnt]);
  if (prev_rt != nullptr) { /* 0x5457fc: cmp %esi,%eax; je 0x545823 */
    reinterpret_cast<PFN_SetRT>(vt[31])(dev, prev_rt, cl_ptr32_decode<void>(depth_stk[cnt]));
  }
  void* rel_rt = cl_ptr32_decode<void>(surf_stk[cnt]);
  if (rel_rt != nullptr) { /* 0x545830: cmp %esi,%edx; je 0x54584d */
    void** svt = *reinterpret_cast<void***>(rel_rt);
    reinterpret_cast<PFN_Release>(svt[2])(rel_rt);
    surf_stk[cnt] = 0U;
  }
  void* rel_ds = cl_ptr32_decode<void>(depth_stk[cnt]);
  if (rel_ds != nullptr) { /* 0x545852: test %edx,%edx; je 0x545875 */
    void** dvt = *reinterpret_cast<void***>(rel_ds);
    reinterpret_cast<PFN_Release>(dvt[2])(rel_ds);
    depth_stk[cnt] = 0U;
  }
  struct { uint32_t x, y, w, h; float min_z, max_z; } vp = { 0U, 0U, 0U, 0U, 0.0f, 1.0f };
  if (0 < cnt) {
    const uint8_t* top_obj = cl_ptr32_decode<const uint8_t>(obj_stk[cnt - 1]);
    int16_t rw = 0, rh = 0;
    memcpy(&rw, top_obj + 8U, 2U);
    memcpy(&rh, top_obj + 10U, 2U);
    vp.w = static_cast<uint32_t>(static_cast<int32_t>(rw));
    vp.h = static_cast<uint32_t>(static_cast<int32_t>(rh));
  } else {
    const uint8_t* app = cl_ptr32_decode<const uint8_t>(
        CL_GLOBAL_VAR(uint32_t, g_D3DAppInst_00b4db64, 0x00b4db64));
    memcpy(&vp.w, app + 0x2a4c8U, 4U);
    memcpy(&vp.h, app + 0x2a4ccU, 4U);
  }
  reinterpret_cast<PFN_SetVP>(vt[40])(dev, &vp);
}

// 0x00545910 FUN_00545910 (CL_D3D_CopyRenderTargetTex)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3D_CopyRenderTargetTex(void* rt_obj, uint32_t* out_desc) {
  memset(out_desc, 0, 0x8aU * 4U);
  if (rt_obj) {
    out_desc[0x88] = *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(rt_obj) + 0x18);
  }
}

// 0x00545930 FUN_00545930 (CL_D3D_ClearRenderTargetZ)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3D_ClearRenderTargetZ(void* rt_obj, float z_val) {
  (void)rt_obj;
  (void)z_val;
  void* dev = reinterpret_cast<void*>(CL_GLOBAL_VAR(uintptr_t, g_D3DDeviceGlobal, 0x00b4dbd0));
  if (dev) {
    typedef int32_t (CL_STDCALL *PFN_Clear)(void*, uint32_t, const void*, uint32_t, uint32_t, float, uint32_t);
    void** vt = *reinterpret_cast<void***>(dev);
    reinterpret_cast<PFN_Clear>(vt[36])(dev, 0U, nullptr, 3U, 0U, 1.0f, 0U);
  }
}

// helper: resolve offscreen RT slot handle without cross-global pointer arithmetic
static void* resolve_offscreen_rt_slot(uint32_t slot) {
  switch (slot) {
    case 1U: return cl_ptr32_decode<void>(CL_GLOBAL_VAR(uint32_t, g_Unk00a5d3c4, 0x00a5d3c4));
    case 2U: return cl_ptr32_decode<void>(CL_GLOBAL_VAR(uint32_t, g_Unk00a5d3c8, 0x00a5d3c8));
    case 3U: return cl_ptr32_decode<void>(CL_GLOBAL_VAR(uint32_t, g_Unk00a5d3cc, 0x00a5d3cc));
    case 4U: return cl_ptr32_decode<void>(CL_GLOBAL_VAR(uint32_t, g_Unk00a5d3d0, 0x00a5d3d0));
    case 5U: return cl_ptr32_decode<void>(CL_GLOBAL_VAR(uint32_t, g_Unk00a5d3d4, 0x00a5d3d4));
    default: return nullptr;
  }
}

// 0x004e2ad0 FUN_004e2ad0 (CL_Offscreen_GetTexDesc)
// @verified: emu_ab
// @vita: yes
extern "C" void* CL_CDECL CL_Offscreen_GetTexDesc(uint32_t slot) {
  if (CL_GLOBAL_VAR(uint32_t, g_D3DInitReady, 0x005d6348) == 0U) {
    return nullptr;
  }
  uint32_t* desc = CL_GLOBAL_PTR(uint32_t, g_OffscreenTexDesc_00a5d188, 0x00a5d188);
  if (slot >= 1U && slot <= 5U) {
    CL_D3D_CopyRenderTargetTex(resolve_offscreen_rt_slot(slot), desc);
  }
  return desc;
}

// 0x004e2580 FUN_004e2580 (CL_Offscreen_BeginSlot)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Offscreen_BeginSlot(uint32_t slot) {
  if (CL_GLOBAL_VAR(uint32_t, g_D3DInitReady, 0x005d6348) == 0U) {
    if (slot == 2U) {
      CL_GLOBAL_VAR(uint32_t, g_D3DRenderPrimitiveReady, 0x005d6344) = 1U;
    } else if (slot == 1U || (slot >= 3U && slot <= 5U)) {
      CL_GLOBAL_VAR(uint32_t, g_D3DRenderPrimitiveReady, 0x005d6344) = 0U;
    }
    return 1U;
  }
  void* rt = resolve_offscreen_rt_slot(slot);
  if (slot == 1U || slot == 2U) {
    CL_D3D_PushRenderTarget(rt, 0U, 0U);
    CL_GLOBAL_VAR(uint32_t, g_CustomScreenW, 0x00a5d180) =
        CL_GLOBAL_VAR(uint32_t, g_Unk005d6354, 0x005d6354);
    CL_GLOBAL_VAR(uint32_t, g_CustomScreenH, 0x00a5d3b4) =
        CL_GLOBAL_VAR(uint32_t, g_Unk005d6358, 0x005d6358);
  } else if (slot == 3U || slot == 4U) {
    CL_D3D_PushRenderTarget(rt, 0U, 0U);
    CL_GLOBAL_VAR(uint32_t, g_CustomScreenW, 0x00a5d180) = 0x200U;
    CL_GLOBAL_VAR(uint32_t, g_CustomScreenH, 0x00a5d3b4) = 0x200U;
  } else if (slot == 5U) {
    CL_D3D_PushRenderTarget(rt, 0U, 0U);
    CL_GLOBAL_VAR(uint32_t, g_CustomScreenW, 0x00a5d180) = 0x100U;
    CL_GLOBAL_VAR(uint32_t, g_CustomScreenH, 0x00a5d3b4) = 0x100U;
  }
  return 1U;
}

// 0x004e2740 FUN_004e2740 (CL_Offscreen_DrawQuad)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Offscreen_DrawQuad(int32_t x0, int32_t y0, int32_t x1, int32_t y1) {
  float v[22] = {
    static_cast<float>(x0), static_cast<float>(y0), 0.1f, 1.0f,
    1.0f, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1.0f,
    static_cast<float>(x1), static_cast<float>(y1), 0.1f, 1.0f,
    1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f
  };
  CL_D3D_DrawPrim(4U, 3U, v, 2);
}

// 0x004e26b0 FUN_004e26b0 (CL_Offscreen_BeginScene)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Offscreen_BeginScene(void) {
  if (CL_GLOBAL_VAR(uint32_t, g_D3DInitReady, 0x005d6348) != 0U) {
    CL_GLOBAL_VAR(uint32_t, g_UseCustomResolution, 0x00a5d3b8) = 1U;
  }
  CL_Offscreen_BeginSlot(2U);
  return 1U;
}

// 0x004e26e0 FUN_004e26e0 (CL_Offscreen_ClearZ)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Offscreen_ClearZ(void) {
  void* rt = cl_ptr32_decode<void>(CL_GLOBAL_VAR(uint32_t, g_Unk00a5d3c8, 0x00a5d3c8));
  CL_D3D_ClearRenderTargetZ(rt, 1.0f);
  return 1U;
}

// 0x004e2700 FUN_004e2700 (CL_Offscreen_EndScene)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Offscreen_EndScene(void) {
  uint32_t& active = CL_GLOBAL_VAR(uint32_t, g_UseCustomResolution, 0x00a5d3b8);
  if (active != 0U) {
    active = 0U;
    CL_GLOBAL_VAR(uint32_t, g_OffscreenPending_00a5d3bc, 0x00a5d3bc) = 1U;
    CL_D3D_PopRenderTarget();
    CL_GLOBAL_VAR(uint32_t, g_CustomScreenW, 0x00a5d180) =
        CL_GLOBAL_VAR(uint32_t, g_Unk005d634c, 0x005d634c);
    CL_GLOBAL_VAR(uint32_t, g_CustomScreenH, 0x00a5d3b4) =
        CL_GLOBAL_VAR(uint32_t, g_Unk005d6350, 0x005d6350);
  }
  return 1U;
}

// 0x004e28c0 FUN_004e28c0 (CL_Offscreen_CompositeToScreen)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Offscreen_CompositeToScreen(void) {
  uint32_t& pend = CL_GLOBAL_VAR(uint32_t, g_OffscreenPending_00a5d3bc, 0x00a5d3bc);
  if (pend != 0U) {
    pend = 0U;
    CL_D3D_SetStateFlag(10U, 0);
    CL_D3D_SetStateFlag(11U, 0);
    CL_D3D_SetStateFlag(100U, 1);
    CL_D3D_SetStateFlag(0x78U, 1);
    void* td = CL_Offscreen_GetTexDesc(2U);
    CL_D3D_SetActiveTexture(reinterpret_cast<uintptr_t>(td));
    CL_D3D_PushRenderTarget(
        cl_ptr32_decode<void>(CL_GLOBAL_VAR(uint32_t, g_Unk00a5d3c4, 0x00a5d3c4)), 0U, 0U);
    CL_Offscreen_DrawQuad(
        0, 0,
        static_cast<int32_t>(CL_GLOBAL_VAR(uint32_t, g_Unk005d6354, 0x005d6354)),
        static_cast<int32_t>(CL_GLOBAL_VAR(uint32_t, g_Unk005d6358, 0x005d6358)));
    CL_D3D_PopRenderTarget();
    td = CL_Offscreen_GetTexDesc(2U);
    CL_D3D_SetActiveTexture(reinterpret_cast<uintptr_t>(td));
    CL_Offscreen_DrawQuad(
        0, 0,
        static_cast<int32_t>(CL_GLOBAL_VAR(uint32_t, g_Unk005d634c, 0x005d634c)),
        static_cast<int32_t>(CL_GLOBAL_VAR(uint32_t, g_Unk005d6350, 0x005d6350)));
    CL_D3D_SetStateFlag(10U, 1);
    CL_D3D_SetStateFlag(11U, 1);
  }
  return 1U;
}

// 0x004e2980 FUN_004e2980 (CL_Offscreen_BlitToScreen)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Offscreen_BlitToScreen(void) {
  uint32_t& pend = CL_GLOBAL_VAR(uint32_t, g_OffscreenPending_00a5d3bc, 0x00a5d3bc);
  if (pend != 0U) {
    pend = 0U;
    CL_D3D_SetStateFlag(10U, 0);
    CL_D3D_SetStateFlag(11U, 0);
    CL_D3D_SetStateFlag(100U, 1);
    CL_D3D_SetStateFlag(0x78U, 1);
    void* td = CL_Offscreen_GetTexDesc(2U);
    CL_D3D_SetActiveTexture(reinterpret_cast<uintptr_t>(td));
    CL_Offscreen_DrawQuad(
        0, 0,
        static_cast<int32_t>(CL_GLOBAL_VAR(uint32_t, g_Unk005d634c, 0x005d634c)),
        static_cast<int32_t>(CL_GLOBAL_VAR(uint32_t, g_Unk005d6350, 0x005d6350)));
    CL_D3D_SetStateFlag(10U, 1);
    CL_D3D_SetStateFlag(11U, 1);
  }
  return 1U;
}

// 0x004e2a00 FUN_004e2a00 (CL_Offscreen_BlitToRT1)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Offscreen_BlitToRT1(void) {
  if (CL_GLOBAL_VAR(uint32_t, g_OffscreenPending_00a5d3bc, 0x00a5d3bc) != 0U) {
    CL_D3D_SetStateFlag(10U, 0);
    CL_D3D_SetStateFlag(11U, 0);
    CL_D3D_SetStateFlag(100U, 1);
    CL_D3D_SetStateFlag(0x78U, 1);
    void* td = CL_Offscreen_GetTexDesc(2U);
    CL_D3D_SetActiveTexture(reinterpret_cast<uintptr_t>(td));
    CL_D3D_PushRenderTarget(
        cl_ptr32_decode<void>(CL_GLOBAL_VAR(uint32_t, g_Unk00a5d3c4, 0x00a5d3c4)), 0U, 0U);
    CL_Offscreen_DrawQuad(
        0, 0,
        static_cast<int32_t>(CL_GLOBAL_VAR(uint32_t, g_Unk005d6354, 0x005d6354)),
        static_cast<int32_t>(CL_GLOBAL_VAR(uint32_t, g_Unk005d6358, 0x005d6358)));
    CL_D3D_PopRenderTarget();
    CL_D3D_SetStateFlag(10U, 1);
    CL_D3D_SetStateFlag(11U, 1);
  }
  return 1U;
}

// 0x00484b70 FUN_00484b70 (CL_Transition_CaptureBackBuffer)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_Transition_CaptureBackBuffer(uint32_t src_slot, uint32_t dst_slot) {
  if (CL_GLOBAL_VAR(uint32_t, g_D3DInitReady, 0x005d6348) == 0U) {
    return 0;
  }
  if (CL_GLOBAL_VAR(uint32_t, g_UseCustomResolution, 0x00a5d3b8) == 1U) {
    CL_D3D_PopRenderTarget();
  }
  void* td = CL_Offscreen_GetTexDesc(dst_slot);
  CL_D3D_SetActiveTexture(reinterpret_cast<uintptr_t>(td));
  CL_Offscreen_BeginSlot(src_slot);
  CL_Offscreen_DrawQuad(
      0, 0,
      static_cast<int32_t>(CL_GLOBAL_VAR(uint32_t, g_CustomScreenW, 0x00a5d180)),
      static_cast<int32_t>(CL_GLOBAL_VAR(uint32_t, g_CustomScreenH, 0x00a5d3b4)));
  CL_D3D_PopRenderTarget();
  return 1;
}

} // namespace cl_decomp
