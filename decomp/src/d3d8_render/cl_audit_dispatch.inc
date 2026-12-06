// Additional library dispatch recovered from EXE during R2-C3.
// Included inside cl_decomp, !CL_VITA, after the legacy library definitions.
extern "C" uint32_t CL_CDECL CL_D3DX_BoxFilter2x2_X8R8G8B8_00517642(
    void*, const void*, int32_t, uint32_t, int32_t, int32_t);

// 0x005174eb Scalar ARGB box filter, 00517539..00517600 packed-channel math.
extern "C" uint32_t CL_CDECL CL_D3DX_BoxArgb005174eb(
    void* dst, const void* src, int32_t width, uint32_t height, int32_t src_pitch, int32_t dst_pitch) {
  auto* out = static_cast<uint8_t*>(dst);
  auto* row = static_cast<const uint8_t*>(src);
  const auto* end = row + height * static_cast<uint32_t>(src_pitch);
  for (; row < end; row += src_pitch * 2, out += dst_pitch) {
    for (int32_t x = 0; x < width; x += 2) {
      uint32_t p[4];
      std::memcpy(p, row + x * 4, 8);
      std::memcpy(p + 2, row + src_pitch + x * 4, 8);
      const uint32_t hi = ((p[0] >> 2) & 0xffc03fc0U) + ((p[2] >> 2) & 0xffc03fc0U) +
          ((p[3] >> 2) & 0xffc03fc0U) + 0xff800080U + ((p[1] >> 2) & 0xffc03fc0U);
      const uint32_t lo = ((p[0] & 0xff00ffU) + (p[2] & 0xff00ffU) + (p[3] & 0xff00ffU) +
          0x20002U + (p[1] & 0xff00ffU)) >> 2;
      const uint32_t base = 0x800080U + ((p[1] >> 2) & 0x3fc03fc0U) + ((p[0] >> 2) & 0x3fc03fc0U) +
          ((p[2] >> 2) & 0x3fc03fc0U) + ((p[3] >> 2) & 0x3fc03fc0U);
      const uint32_t pixel = ((hi ^ lo) & 0xff00ffU) ^ base;
      std::memcpy(out + (x / 2) * 4, &pixel, 4);
    }
  }
  return 0;
}

// 0x0051772a MMX path: width&3 falls back005174eb; otherwise four input
// pixels per iteration, paddw(+2), psraw(2), packuswb. Scalar lanes preserve
// the original 16-bit lane range (sum<=1022); no approximation/CPU intrinsics.
extern "C" uint32_t CL_CDECL CL_D3DX_BoxMmx0051772a(
    void* dst, const void* src, int32_t width, uint32_t height, int32_t src_pitch, int32_t dst_pitch) {
  if ((width & 3) != 0) return CL_D3DX_BoxArgb005174eb(dst,src,width,height,src_pitch,dst_pitch);
  auto* out = static_cast<uint8_t*>(dst);
  const auto* row = static_cast<const uint8_t*>(src);
  const auto* end = row + height * static_cast<uint32_t>(src_pitch);
  for (; row < end; row += src_pitch * 2, out += dst_pitch) {
    for (int32_t x = 0; x < width; x += 4) {
      for (int pair = 0; pair < 2; ++pair) {
        for (int lane = 0; lane < 4; ++lane) {
          const auto* p = row + (x + pair*2)*4 + lane;
          const uint16_t sum = uint16_t(p[0]) + p[4] + p[src_pitch] + p[src_pitch+4] + 2U;
          out[(x/2+pair)*4+lane] = static_cast<uint8_t>(sum >> 2);
        }
      }
    }
  }
  return 0;
}

// 0x00514b40 MMX selector. Windows registry branch00514b40..00514b96;
// the non-Windows registry namespace is absent, equivalent to failed RegOpen.
extern "C" int32_t CL_CDECL CL_D3DX_MmxEnabled00514b40(void) {
#if defined(_WIN32)
  HKEY key;
  if (RegOpenKeyA(HKEY_LOCAL_MACHINE,"Software\\Microsoft\\Direct3D",&key) == ERROR_SUCCESS) {
    DWORD type = 0, size = 4, disabled = 0;
    const auto status = RegQueryValueExA(key,"DisableMMX",nullptr,&type,reinterpret_cast<BYTE*>(&disabled),&size);
    if (status == ERROR_SUCCESS && type == REG_DWORD && disabled != 0) {
      RegCloseKey(key);
      CL_GLOBAL_VAR(int32_t,g_D3DXMmxCache_00604318,0x00604318) = 0;
      return 0;
    }
    RegCloseKey(key);
  }
#endif
  int32_t& cached = CL_GLOBAL_VAR(int32_t,g_D3DXMmxCache_00604318,0x00604318);
  if (cached < 0) {
    cached = 0;
    if (CL_D3DX_HasMMX_00514b1b() != 0U) cached = 1;
  }
  return cached;
}

using AuditBlit = uint32_t (CL_CDECL*)(void*,const void*,int32_t,uint32_t,int32_t,int32_t);
// Port binding helper; original data00604888/88c initially contains init thunks.
static void bind_box_filters() {
  const bool mmx = CL_D3DX_MmxEnabled00514b40() != 0;
  CL_GLOBAL_VAR(uint32_t,g_D3DXBlitFn0_00604888,0x00604888) = cl_ptr32_encode(
      reinterpret_cast<void*>(mmx ? &CL_D3DX_BoxMmx0051772a : &CL_D3DX_BoxArgb005174eb));
  CL_GLOBAL_VAR(uint32_t,g_D3DXBlitFn1_0060488c,0x0060488c) = cl_ptr32_encode(
      reinterpret_cast<void*>(mmx ? &CL_D3DX_BoxMmx0051772a : &CL_D3DX_BoxFilter2x2_X8R8G8B8_00517642));
}

// 0x00517840 Selector stores both callbacks00517851..0051786d, tailcalls fn0.
extern "C" uint32_t CL_CDECL CL_D3DX_InitBoxArgb00517840(
    void* dst,const void* src,int32_t w,uint32_t h,int32_t sp,int32_t dp) {
  bind_box_filters();
  return reinterpret_cast<AuditBlit>(cl_ptr32_decode<void>(CL_GLOBAL_VAR(uint32_t,g_D3DXBlitFn0_00604888,0x00604888)))(dst,src,w,h,sp,dp);
}

// 0x00517878 Same selector, tailcalls fn1 at005178a5.
extern "C" uint32_t CL_CDECL CL_D3DX_InitBoxXrgb00517878(
    void* dst,const void* src,int32_t w,uint32_t h,int32_t sp,int32_t dp) {
  bind_box_filters();
  return reinterpret_cast<AuditBlit>(cl_ptr32_decode<void>(CL_GLOBAL_VAR(uint32_t,g_D3DXBlitFn1_0060488c,0x0060488c)))(dst,src,w,h,sp,dp);
}

extern "C" uint8_t CL_THISCALL CL_HetimaMovieObj_Shutdown_00570320(void*);
// 0x00570270 Destructor normal SEH path0057028d..005702a4.
extern "C" void CL_THISCALL CL_DShow_ObjDtor00570270(void* self) {
  auto* p = static_cast<uint32_t*>(self);
  p[0] = cl_ptr32_encode(CL_GLOBAL_PTR(uintptr_t,g_DShowVtbl_0059ed9c,0x0059ed9c));
  CL_HetimaMovieObj_Shutdown_00570320(self);
  p[0] = cl_ptr32_encode(CL_GLOBAL_PTR(uint32_t,g_DShowVtbl_0059edc8,0x0059edc8));
}
// 0x005706b0 Deleting destructor005706b3 call00570270, bit0 test005706b8.
extern "C" void* CL_THISCALL CL_DShow_ObjDelete005706b0(void* self,uint32_t flags) {
  CL_DShow_ObjDtor00570270(self);
  if ((flags & 1U) != 0) std::free(self);
  return self;
}

// Platform storage for original CRITICAL_SECTION fields. On host the mutex is
// keyed by field address, so no native mutex is placed in a 24-byte x86 struct.
#if !defined(_WIN32)
struct AuditCriticalRegistry {
  std::mutex lock;
  std::map<void*,std::unique_ptr<std::recursive_mutex>> fields;
};
static AuditCriticalRegistry& audit_critical_registry() {
  static AuditCriticalRegistry registry;
  return registry;
}
static std::recursive_mutex& audit_critical(void* address) {
  auto& registry = audit_critical_registry();
  std::lock_guard<std::mutex> lock(registry.lock);
  auto& entry = registry.fields[address];
  if (!entry) entry = std::make_unique<std::recursive_mutex>();
  return *entry;
}
#endif
static void audit_critical_init(void* field) {
#if defined(_WIN32)
  InitializeCriticalSection(static_cast<CRITICAL_SECTION*>(field));
#else
  (void)audit_critical(field);
#endif
}
static void audit_critical_enter(void* field) {
#if defined(_WIN32)
  EnterCriticalSection(static_cast<CRITICAL_SECTION*>(field));
#else
  audit_critical(field).lock();
#endif
}
static void audit_critical_leave(void* field) {
#if defined(_WIN32)
  LeaveCriticalSection(static_cast<CRITICAL_SECTION*>(field));
#else
  audit_critical(field).unlock();
#endif
}
static void audit_critical_delete(void* field) {
#if defined(_WIN32)
  DeleteCriticalSection(static_cast<CRITICAL_SECTION*>(field));
#else
  auto& registry = audit_critical_registry();
  std::lock_guard<std::mutex> lock(registry.lock);
  registry.fields.erase(field);
#endif
}

template<class Fn> static Fn audit_method(void* object, size_t slot) {
  const auto* table = cl_ptr32_decode<uint32_t>(*static_cast<uint32_t*>(object));
  return reinterpret_cast<Fn>(cl_ptr32_decode<void>(table[slot]));
}

// 0x0056ffe0 Error notification: enter+0xa0, optional callback(+0xb8)
// with error/user, optional DWORD sleep(+01c734bc), then leave. Return0.
extern "C" uint32_t CL_THISCALL CL_DShow_Notify0056ffe0(void* self, uint32_t error) {
  auto* bytes = static_cast<uint8_t*>(self);
  auto* p = static_cast<uint32_t*>(self);
  audit_critical_enter(bytes+0xa0);
  if (error != 0U && p[0xb8/4] != 0U) {
    using Notify = void (CL_CDECL*)(uint32_t,uint32_t);
    reinterpret_cast<Notify>(cl_ptr32_decode<void>(p[0xb8/4]))(error,p[0xbc/4]);
  }
  const uint32_t delay = CL_GLOBAL_VAR(uint32_t,g_DShowNotifyDelay_01c734bc,0x01c734bc);
  if (delay != 0U) cl_plat_sleep_ms(delay); // 00570039 unsigned jbe (zero only)
  audit_critical_leave(bytes+0xa0);
  return 0;
}

extern "C" uint32_t CL_CDECL CL_D3DFormat_GetField14_00572fb0(const void*);
extern "C" uint32_t CL_CDECL CL_D3DFormat_Reset_00572e30(void*);
// 0x00571450 Release renderer samples. The original re-reads sample pointer
// before Release, reloads count on every iteration, and deletes array(flags3).
extern "C" uint8_t CL_THISCALL CL_DShow_RendererClear00571450(void* self) {
  auto* p = static_cast<uint32_t*>(self);
  if (p[1] != 0U) {
    for (uint32_t i = 0; i != p[2]; ++i) {
      auto* item = cl_ptr32_decode<uint8_t>(p[1]) + i*0x30U;
      if (CL_D3DFormat_GetField14_00572fb0(item) != 0U) {
        void* sample = cl_ptr32_decode<void>(CL_D3DFormat_GetField14_00572fb0(item));
        using Release = uint32_t (CL_STDCALL*)(void*);
        audit_method<Release>(sample,2)(sample);
      }
      item = cl_ptr32_decode<uint8_t>(p[1]) + i*0x30U; // original reload0057148c
      CL_D3DFormat_Reset_00572e30(item);
    }
    if (p[1] != 0U) {
      void* arr = cl_ptr32_decode<void>(p[1]);
      using Delete = void* (CL_THISCALL*)(void*,uint32_t);
      audit_method<Delete>(arr,0)(arr,3);
    }
  }
  p[1] = p[2] = p[4] = p[5] = p[6] = p[7] = p[0xf] = 0;
  p[3] = 0xffffffffU;
  return 1;
}

// 0x005711d0 Destructor: clear00571450 then DeleteCriticalSection(self+24).
extern "C" void CL_THISCALL CL_DShow_RendererDtor005711d0(void* self) {
  *static_cast<uint32_t*>(self) = cl_ptr32_encode(CL_GLOBAL_PTR(uint32_t,g_DShowVtbl_0059f12c,0x0059f12c));
  CL_DShow_RendererClear00571450(self);
  audit_critical_delete(static_cast<uint8_t*>(self)+0x24);
}
// 0x00571740 Deleting destructor; 00571743 call005711d0, flags bit0.
extern "C" void* CL_THISCALL CL_DShow_RendererDelete00571740(void* self,uint32_t flags) {
  CL_DShow_RendererDtor005711d0(self);
  if ((flags & 1U) != 0) std::free(self);
  return self;
}

// 0x0055bd80 Stream base destructor. Byte ownership +118, allocation +11c;
// reset 64 dwords at+10, preserve original untouched holes+114/+119..11b.
extern "C" void CL_THISCALL CL_SndSource_Dtor0055bd80(void* self) {
  auto* p = static_cast<uint32_t*>(self);
  auto* b = static_cast<uint8_t*>(self);
  p[0] = cl_ptr32_encode(CL_GLOBAL_PTR(uint32_t,g_SndVtbl_0059ea00,0x0059ea00));
  p[1] = 0xffffffffU;
  p[0x110/4] = 0;
  if (p[0x11c/4] != 0U && b[0x118] != 0U) std::free(cl_ptr32_decode<void>(p[0x11c/4]));
  p[2] = p[3] = p[0x128/4] = 0xffffffffU;
  p[0x11c/4] = p[0x120/4] = p[0x124/4] = 0;
  b[0x118] = 0;
  std::memset(b+0x10,0,0x100);
  p[0] = cl_ptr32_encode(CL_GLOBAL_PTR(uint32_t,g_SndVtbl_0059ea30,0x0059ea30));
}

// 0x00571830 Stream destructor. self+0xc is an EMBEDDED source object,
// not a pointer; the original ECX is self+0xc at00571882/005718bf.
extern "C" void CL_THISCALL CL_DShow_StreamDtor00571830(void* self) {
  auto* p = static_cast<uint32_t*>(self);
  auto* b = static_cast<uint8_t*>(self);
  p[0] = cl_ptr32_encode(CL_GLOBAL_PTR(uint32_t,g_DShowVtbl_0059f12c,0x0059f12c)+1);
  if (p[2] != 0U) {
    void* device = cl_ptr32_decode<void>(p[2]);
    using Stop = void (CL_THISCALL*)(void*);
    using Wait = void (CL_THISCALL*)(void*,uint32_t);
    audit_method<Stop>(device,9)(device); // 00571864
    device = cl_ptr32_decode<void>(p[2]);
    audit_method<Wait>(device,0x17)(device,4); // 0057186e
    cl_plat_sleep_ms(200);
  }
  void* source = b+0x0c;
  using Close = void (CL_THISCALL*)(void*);
  audit_method<Close>(source,7)(source); // 00571884 call [eax+1c]
  p[2] = p[0x150/4] = p[0x154/4] = p[0x158/4] = p[0x15c/4] = 0;
  b[0x160] = b[0x161] = 0;
  std::memset(b+0x138,0,0x12);
  CL_SndSource_Dtor0055bd80(source);
}
// 0x00571bb0 Deleting destructor; 00571bb3 call00571830, flags bit0.
extern "C" void* CL_THISCALL CL_DShow_StreamDelete00571bb0(void* self,uint32_t flags) {
  CL_DShow_StreamDtor00571830(self);
  if ((flags & 1U) != 0) std::free(self);
  return self;
}
