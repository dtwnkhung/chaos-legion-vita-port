#pragma once

#include <stddef.h>
#include <stdint.h>

// Calling convention macros matching ChaosLegion.exe (MSVC x86 PE32)
#if defined(CL_WIN32_HOOK)
  #if defined(__GNUC__) || defined(__clang__)
    #define CL_CDECL    __attribute__((cdecl))
    #define CL_STDCALL  __attribute__((stdcall))
    #define CL_THISCALL __attribute__((thiscall))
  #elif defined(_MSC_VER)
    #define CL_CDECL    __cdecl
    #define CL_STDCALL  __stdcall
    #define CL_THISCALL __thiscall
  #else
    #define CL_CDECL
    #define CL_STDCALL
    #define CL_THISCALL
  #endif
#else
  // On PS Vita (ARM32) and host tests, calling conventions collapse to standard ABI.
  #define CL_CDECL
  #define CL_STDCALL
  #define CL_THISCALL
#endif

// Macro for declaring/accessing globals at fixed ChaosLegion.exe addresses on Win32
// while using real C++ storage on PS Vita and host tests.
#if defined(CL_WIN32_HOOK)
  #define CL_GLOBAL_REF(type, name, addr) (*reinterpret_cast<volatile type*>(static_cast<uintptr_t>(addr)))
  #define CL_GLOBAL_VAR(type, name, addr) (*reinterpret_cast<type*>(static_cast<uintptr_t>(addr)))
  #define CL_GLOBAL_PTR(type, name, addr) (reinterpret_cast<type*>(static_cast<uintptr_t>(addr)))
  #define CL_EXTERN_VAR(type, name)
#else
  namespace cl_globals {
    // Declarations live in cl_globals.h
  }
  #define CL_GLOBAL_REF(type, name, addr) (cl_globals::name)
  #define CL_GLOBAL_VAR(type, name, addr) (cl_globals::name)
  #define CL_GLOBAL_PTR(type, name, addr) (cl_globals::name)
  #define CL_EXTERN_VAR(type, name) extern type name;
#endif

// Helper to bind an un-decompiled ChaosLegion.exe function on Win32-hook,
// or resolve to a declared function on Vita/host.
#if defined(CL_WIN32_HOOK)
  #define CL_ORIG_CALL(ret, cc, name, addr, ...) \
    (reinterpret_cast<ret (cc *)(__VA_ARGS__)>(static_cast<uintptr_t>(addr)))
#endif

#define CL_STATIC_ASSERT_SIZE(type, expected_size) \
  static_assert(sizeof(type) == (expected_size), #type " size mismatch with original binary")

// Portable 32-bit pointer storage for decompiled structs that embed 4-byte pointers
// at exact ChaosLegion.exe offsets (e.g. 0x40-byte CLSceneModel, 0x160-byte CLSceneNode,
// .PAC relocated offsets). Zero overhead on 32-bit Win32 / PS Vita; handle-mapped on 64-bit host.
namespace cl_decomp {
#if INTPTR_MAX == INT32_MAX
inline void* cl_ptr32_decode_raw(uint32_t h) {
  return reinterpret_cast<void*>(static_cast<uintptr_t>(h));
}
inline uint32_t cl_ptr32_encode(const void* p) {
  return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p));
}
template <typename T = void>
inline T* cl_ptr32_decode(uint32_t h) {
  return reinterpret_cast<T*>(static_cast<uintptr_t>(h));
}
#else
uint32_t cl_ptr32_encode(const void* p);
void*    cl_ptr32_decode_raw(uint32_t h);
template <typename T = void>
inline T* cl_ptr32_decode(uint32_t h) {
  return reinterpret_cast<T*>(cl_ptr32_decode_raw(h));
}
#endif
} // namespace cl_decomp
