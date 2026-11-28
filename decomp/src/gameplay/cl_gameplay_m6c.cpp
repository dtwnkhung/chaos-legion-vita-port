// M6 (Claude): gameplay_unclassified functions in 0x004b0000..0x004dffff, decompiled
// verbatim from analysis/decompiled_*/functions/0x<addr>.c (Ghidra 12.2) of ChaosLegion.exe.
// Ownership: Claude (see DECOMP_PLAN.md "Phân công M6 song song").
#include "cl_types.h"
#include "cl_globals.h"
#include <stdint.h>
#include <string.h>

#if !defined(CL_WIN32_HOOK)
namespace cl_globals {
// New globals first referenced by functions in this file (not declared elsewhere).
uint32_t g_Unk0095c0e8 = 0U;  // 0x0095c0e8 (cleared by 0x004b3930)
uint32_t g_Unk0095c164 = 0U;  // 0x0095c164 (cleared by 0x004ba6f0)
}  // namespace cl_globals
#endif

extern "C" void CL_CDECL CL_Actor_ResetOrbBuf(uint32_t* buf);                  // 0x004f7fe0
extern "C" void CL_CDECL CL_Stage_BindActorSlot(uint8_t* actor, const float* pos);  // 0x004e3bd0
extern "C" void CL_CDECL CL_Vec4_Copy(void* dst, const void* src);             // 0x005440c0
extern "C" void CL_CDECL CL_Mat4_Identity(float* out);                          // 0x00543ce0

namespace cl_decomp {

// 0x004b3930 FUN_004b3930 (CL_Unk0095c0e8_Clear)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Unk0095c0e8_Clear(void) {
  CL_GLOBAL_VAR(uint32_t, g_Unk0095c0e8, 0x0095c0e8) = 0U;
}

// 0x004ba6f0 FUN_004ba6f0 (CL_Unk0095c164_Clear)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Unk0095c164_Clear(void) {
  CL_GLOBAL_VAR(uint32_t, g_Unk0095c164, 0x0095c164) = 0U;
}

// 0x004d2c50 FUN_004d2c50 (CL_Actor_ResetOrbBufThunk)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Actor_ResetOrbBufThunk(uint32_t* buf) {
  CL_Actor_ResetOrbBuf(buf);
}

// 0x004b4730 FUN_004b4730 (CL_Obj_SetField4To4)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Obj_SetField4To4(void* obj) {
  if (obj != nullptr) { /* 0x4b4734: test %eax,%eax; je 0x4b473f */
    *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(obj) + 4) = 4U;
  }
}

// 0x004c2fa0 FUN_004c2fa0 (CL_Actor_ResetOrbBuf1314)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Actor_ResetOrbBuf1314(void* actor) {
  CL_Actor_ResetOrbBuf(reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(actor) + 0x1314));
}

// 0x004c7960 FUN_004c7960 (CL_Actor_ResetOrbBuf211c)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Actor_ResetOrbBuf211c(void* actor) {
  CL_Actor_ResetOrbBuf(reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(actor) + 0x211c));
}

// 0x004d3df0 FUN_004d3df0 (CL_Actor_BindSlotAndFlag)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Actor_BindSlotAndFlag(void* actor) {
  uint8_t* a = static_cast<uint8_t*>(actor);
  CL_Stage_BindActorSlot(a, reinterpret_cast<const float*>(a + 0x224));
  a[0x1d8] = 1U;
}

// 0x004c72a0 FUN_004c72a0 (CL_Array80_ClearPairs)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Array80_ClearPairs(void* base, int32_t count) {
  if (0 < count) {
    uint32_t* p = reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(base) + 0x54);
    do {
      p[-1] = 0U;
      *p = 0U;
      p = p + 0x20;
      count = count - 1;
    } while (count != 0);
  }
}

// 0x004d9a60 FUN_004d9a60 (CL_Vec3Array_SumZ)
// @verified: emu_ab
// @vita: yes
extern "C" float CL_CDECL CL_Vec3Array_SumZ(const void* base, int32_t last_index) {
  float sum = 0.0f;
  if (-1 < last_index) {
    const float* p = reinterpret_cast<const float*>(static_cast<const uint8_t*>(base) + 8);
    int32_t n = last_index + 1;
    do {
      sum = sum + *p;
      p = p + 3;
      n = n - 1;
    } while (n != 0);
  }
  return sum;
}

// 0x004d6760 FUN_004d6760 (CL_Actor_Dec9a6Clamp0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Actor_Dec9a6Clamp0(void* actor) {
  int16_t* v = reinterpret_cast<int16_t*>(static_cast<uint8_t*>(actor) + 0x9a6);
  *v = static_cast<int16_t>(*v - 1);
  if (*v < 0) {
    *v = 0;
  }
}

// 0x004db8b0 FUN_004db8b0 (CL_Slot5x4_Reset)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Slot5x4_Reset(void* base) {
  uint32_t* p = reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(base) + 4);
  int32_t n = 4;
  do {
    p[3] = 0xffffffffU;
    *p = 0U;
    p[-1] = 0U;
    p = p + 5;
    n = n - 1;
  } while (n != 0);
}

// 0x004cc7f0 FUN_004cc7f0 (CL_Vec4Array32_Fill)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Vec4Array32_Fill(void* dst, const void* src) {
  uint8_t* d = static_cast<uint8_t*>(dst);
  int32_t n = 0x20;
  do {
    CL_Vec4_Copy(d, src);
    d = d + 0x10;
    n = n - 1;
  } while (n != 0);
}

// 0x004b2940 FUN_004b2940 (CL_Obj_SetParamsAndCopyVec)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Obj_SetParamsAndCopyVec(void* obj, uint32_t p2, uint32_t p3, uint32_t p4,
                                                     const void* vec) {
  uint8_t* o = static_cast<uint8_t*>(obj);
  *reinterpret_cast<uint32_t*>(o + 0x10) = p3;
  *reinterpret_cast<uint32_t*>(o + 0x18) = p2;
  *reinterpret_cast<uint32_t*>(o + 0x14) = p4;
  CL_Vec4_Copy(o, vec);
}

// 0x004d5dd0 FUN_004d5dd0 (CL_Actor_BindSlotClearBe8)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Actor_BindSlotClearBe8(void* actor) {
  uint8_t* a = static_cast<uint8_t*>(actor);
  CL_Stage_BindActorSlot(a, reinterpret_cast<const float*>(a + 0x224));
  *reinterpret_cast<uint32_t*>(a + 0xbe8) = 0U;
  a[0x1d8] = 1U;
}

// 0x004d9df0 FUN_004d9df0 (CL_Actor_ResetMatBindSlot)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Actor_ResetMatBindSlot(void* actor) {
  uint8_t* a = static_cast<uint8_t*>(actor);
  CL_Mat4_Identity(reinterpret_cast<float*>(a + 0x1f4));
  CL_Stage_BindActorSlot(a, reinterpret_cast<const float*>(a + 0x224));
  a[0x1d8] = 1U;
}

// 0x004cac30 FUN_004cac30 (CL_Actor_ResetMat3f4BindSlot424)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Actor_ResetMat3f4BindSlot424(void* actor) {
  uint8_t* a = static_cast<uint8_t*>(actor);
  CL_Mat4_Identity(reinterpret_cast<float*>(a + 0x3f4));
  CL_Stage_BindActorSlot(a, reinterpret_cast<const float*>(a + 0x424));
  a[0x1d8] = 1U;
}

// 0x004cdc60 FUN_004cdc60 (CL_Actor_ResetMat5f4BindSlot624)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Actor_ResetMat5f4BindSlot624(void* actor) {
  uint8_t* a = static_cast<uint8_t*>(actor);
  CL_Mat4_Identity(reinterpret_cast<float*>(a + 0x5f4));
  CL_Stage_BindActorSlot(a, reinterpret_cast<const float*>(a + 0x624));
  a[0x1d8] = 1U;
}

// 0x004d0410 FUN_004d0410 (CL_Actor_ResetMatBindSlotY)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Actor_ResetMatBindSlotY(void* actor) {
  uint8_t* a = static_cast<uint8_t*>(actor);
  CL_Mat4_Identity(reinterpret_cast<float*>(a + 0x1f4));
  *reinterpret_cast<float*>(a + 0x228) = -1024.0f;  // 0xc4800000
  CL_Stage_BindActorSlot(a, reinterpret_cast<const float*>(a + 0x224));
  a[0x1d8] = 1U;
}

// 0x004c1ff0 FUN_004c1ff0 (CL_Timer4x1c_Tick)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Timer4x1c_Tick(void* base) {
  int16_t* p = reinterpret_cast<int16_t*>(static_cast<uint8_t*>(base) + 0x16);
  int32_t n = 4;
  do {
    if (-1 < *p) {
      const int16_t v = static_cast<int16_t>(*p + 1);
      *p = v;
      if (p[1] <= v) {
        *p = -1;
      }
    }
    p = p + 0xe;
    n = n - 1;
  } while (n != 0);
}

// 0x004c28e0 FUN_004c28e0 (CL_Slot4x1c_Reset)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Slot4x1c_Reset(void* base) {
  uint32_t* p = reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(base) + 4);
  int32_t n = 4;
  do {
    p[1] = 0U;
    *p = 0U;
    p[-1] = 0U;
    p[2] = 0x3f800000U;
    p[3] = 0U;
    *reinterpret_cast<uint16_t*>(p + 4) = 0U;
    *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(p) + 0x12) = 0xffffU;
    *reinterpret_cast<uint16_t*>(p + 5) = 0xffffU;
    p = p + 7;
    n = n - 1;
  } while (n != 0);
}

// 0x004dd1c0 FUN_004dd1c0 (CL_Vec4Array16_FillFrom30)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Vec4Array16_FillFrom30(void* base, const void* src_obj) {
  uint8_t* b = static_cast<uint8_t*>(base);
  uint8_t* d = b;
  int32_t n = 0x10;
  do {
    d = d + 0x10;
    CL_Vec4_Copy(d, static_cast<const uint8_t*>(src_obj) + 0x30);
    n = n - 1;
  } while (n != 0);
  *reinterpret_cast<uint32_t*>(b + 0x110) = 0U;
  return 0U;
}

// 0x004c2920 FUN_004c2920 (CL_Slot4x28_Reset)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Slot4x28_Reset(void* base) {
  uint32_t* p = reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(base) + 0x14);
  int32_t n = 4;
  do {
    p[-3] = 0U;
    p[-4] = 0U;
    p[-5] = 0U;
    p[-2] = 0x3f800000U;
    p[1] = 0U;
    *p = 0U;
    p[-1] = 0U;
    p[2] = 0x3f800000U;
    p[3] = 0U;
    p[4] = 0U;
    p = p + 10;
    n = n - 1;
  } while (n != 0);
}

// 0x004dc710 FUN_004dc710 (CL_Vec4Hist16_Push)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Vec4Hist16_Push(void* base, const void* v) {
  uint8_t* b = static_cast<uint8_t*>(base);
  uint8_t* p = b + 0x100;
  int32_t n = 0xf;
  do {
    CL_Vec4_Copy(p, p - 0x10);
    n = n - 1;
    p = p - 0x10;
  } while (n != 0);
  CL_Vec4_Copy(b + 0x10, v);
}

// 0x004c3080 FUN_004c3080 (CL_Actor_ResetMats2BindSlot)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Actor_ResetMats2BindSlot(void* actor) {
  uint8_t* a = static_cast<uint8_t*>(actor);
  CL_Mat4_Identity(reinterpret_cast<float*>(a + 0x1f4));
  CL_Mat4_Identity(reinterpret_cast<float*>(a + 0x234));
  CL_Stage_BindActorSlot(a, reinterpret_cast<const float*>(a + 0x224));
  *reinterpret_cast<uint32_t*>(a + 0x2ec) = 0U;
  a[0x1d8] = 1U;
}

// 0x004d23c0 FUN_004d23c0 (CL_Actor_ResetMat5f4BindSlot624B)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Actor_ResetMat5f4BindSlot624B(void* actor) {
  uint8_t* a = static_cast<uint8_t*>(actor);
  CL_Mat4_Identity(reinterpret_cast<float*>(a + 0x5f4));
  CL_Stage_BindActorSlot(a, reinterpret_cast<const float*>(a + 0x624));
  *reinterpret_cast<uint32_t*>(a + 0x1b44) = 0U;
  *reinterpret_cast<uint32_t*>(a + 0x1b54) = 0U;
  *reinterpret_cast<uint32_t*>(a + 7000) = 0U;
  a[0x1d8] = 1U;
}

// 0x004bbcd0 FUN_004bbcd0 (CL_Slot32x28_ResetA)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Slot32x28_ResetA(void* base) {
  uint32_t* p = reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(base) + 0x14);
  int32_t n = 0x20;
  do {
    p[-3] = 0U;
    p[-4] = 0U;
    p[-5] = 0U;
    p[-2] = 0x3f800000U;
    p[1] = 0U;
    *p = 0U;
    p[-1] = 0U;
    p[2] = 0x3f800000U;
    *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(p) + 0xc) = 0U;
    *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(p) + 0xe) = 0xffffU;
    p[4] = 0U;
    p = p + 10;
    n = n - 1;
  } while (n != 0);
}

// 0x004bc300 FUN_004bc300 (CL_Slot32x28_ResetB)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Slot32x28_ResetB(void* base) {
  uint32_t* p = reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(base) + 0x14);
  int32_t n = 0x20;
  do {
    p[-3] = 0U;
    p[-4] = 0U;
    p[-5] = 0U;
    p[-2] = 0x3f800000U;
    p[1] = 0U;
    *p = 0U;
    p[-1] = 0U;
    p[2] = 0x3f800000U;
    p[3] = 0U;
    *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(p) + 0x12) = 0xffffU;
    *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(p) + 0x10) = 0U;
    p = p + 10;
    n = n - 1;
  } while (n != 0);
}

// 0x004bcba0 FUN_004bcba0 (CL_Slot64x28_ResetA)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Slot64x28_ResetA(void* base) {
  uint32_t* p = reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(base) + 0x14);
  int32_t n = 0x40;
  do {
    p[-3] = 0U;
    p[-4] = 0U;
    p[-5] = 0U;
    p[-2] = 0x3f800000U;
    p[1] = 0U;
    *p = 0U;
    p[-1] = 0U;
    p[2] = 0x3f800000U;
    *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(p) + 0xc) = 0U;
    *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(p) + 0xe) = 0xffffU;
    p[4] = 0U;
    p = p + 10;
    n = n - 1;
  } while (n != 0);
}

// 0x004c87a0 FUN_004c87a0 (CL_Slot85x34_Reset)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Slot85x34_Reset(void* base) {
  uint32_t* p = reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(base) + 0x14);
  int32_t n = 0x55;
  do {
    p[-3] = 0U;
    p[-4] = 0U;
    p[-5] = 0U;
    p[-2] = 0x3f800000U;
    p[1] = 0U;
    *p = 0U;
    p[-1] = 0U;
    p[2] = 0x3f800000U;
    p[5] = 0U;
    p[4] = 0U;
    p[3] = 0U;
    p[6] = 0x3f800000U;
    p[7] = 0U;
    p = p + 0xd;
    n = n - 1;
  } while (n != 0);
}

// 0x004bd250 FUN_004bd250 (CL_Slot192x2c_Reset)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Slot192x2c_Reset(void* base) {
  uint32_t* p = reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(base) + 0x14);
  int32_t n = 0xc0;
  do {
    p[-3] = 0U;
    p[-4] = 0U;
    p[-5] = 0U;
    p[-2] = 0x3f800000U;
    p[1] = 0U;
    *p = 0U;
    p[-1] = 0U;
    p[2] = 0x3f800000U;
    p[3] = 0U;
    *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(p) + 0x16) = 0xffffU;
    *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(p) + 0x14) = 0U;
    p[4] = 0U;
    p = p + 0xb;
    n = n - 1;
  } while (n != 0);
}

// 0x004b9770 FUN_004b9770 (CL_SlotNx24_Reset)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_SlotNx24_Reset(void* base, int32_t count) {
  if (count < 1) {
    return 0U;
  }
  uint32_t* p = reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(base) + 0x14);
  do {
    p[-3] = 0U;
    p[-4] = 0U;
    p[-5] = 0U;
    p[-2] = 0x3f800000U;
    p[1] = 0U;
    *p = 0U;
    p[-1] = 0U;
    p[2] = 0x3f800000U;
    p[3] = 0xffffffffU;
    p = p + 9;
    count = count - 1;
  } while (count != 0);
  return 0U;
}

// 0x004c8fc0 FUN_004c8fc0 (CL_Slot16x80_Reset)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Slot16x80_Reset(void* base) {
  int32_t outer = 0x10;
  uint32_t* q = reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(base) + 0x70);
  do {
    uint32_t* p = q - 0x1a;
    int32_t inner = 6;
    do {
      p[-2] = 0U;
      p[-1] = 0U;
      *p = 0U;
      p = p + 4;
      inner = inner - 1;
    } while (inner != 0);
    *q = 0xffffffffU;
    q[1] = 0xffffffffU;
    q[2] = 0U;
    q = q + 0x20;
    outer = outer - 1;
  } while (outer != 0);
}

// 0x004d8410 FUN_004d8410 (CL_Actor_ResetPos4f4BindSlot)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Actor_ResetPos4f4BindSlot(void* actor) {
  uint8_t* a = static_cast<uint8_t*>(actor);
  *reinterpret_cast<uint32_t*>(a + 0x4fc) = 0U;
  *reinterpret_cast<uint32_t*>(a + 0x4f8) = 0U;
  *reinterpret_cast<uint32_t*>(a + 0x4f4) = 0U;
  *reinterpret_cast<uint32_t*>(a + 0x500) = 0x3f800000U;
  CL_Stage_BindActorSlot(a, reinterpret_cast<const float*>(a + 0x4f4));
  *reinterpret_cast<uint16_t*>(a + 0x5406) = 0U;
  a[0x1d8] = 1U;
}

// 0x004d3250 FUN_004d3250 (CL_Slot16x30_Reset)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Slot16x30_Reset(void* base) {
  uint32_t* p = reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(base) + 0x14);
  int32_t n = 0x10;
  do {
    p[-3] = 0U;
    p[-4] = 0U;
    p[-5] = 0U;
    p[-2] = 0x3f800000U;
    p[1] = 0U;
    *p = 0U;
    p[-1] = 0U;
    p[2] = 0x3f800000U;
    p[3] = 0U;
    *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(p) + 0x10) = 0xffffU;
    *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(p) + 0x12) = 0U;
    *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(p) + 0x14) = 0U;
    p = p + 0xc;
    n = n - 1;
  } while (n != 0);
}

// 0x004dcce0 FUN_004dcce0 (CL_Slot8x30_Reset)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Slot8x30_Reset(void* base) {
  uint32_t* p = reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(base) + 0x14);
  int32_t n = 8;
  do {
    p[-3] = 0U;
    p[-4] = 0U;
    p[-5] = 0U;
    p[-2] = 0x3f800000U;
    p[1] = 0U;
    *p = 0U;
    p[-1] = 0U;
    p[2] = 0x3f800000U;
    p[3] = 0U;
    p[4] = 0U;
    *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(p) + 0x14) = 0xffffU;
    *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(p) + 0x16) = 0U;
    *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(p) + 0x18) = 0U;
    p = p + 0xc;
    n = n - 1;
  } while (n != 0);
}

// 0x004bdfe0 FUN_004bdfe0 (CL_Slot96x2c_Reset)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Slot96x2c_Reset(void* base) {
  uint32_t* p = reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(base) + 0x14);
  int32_t n = 0x60;
  do {
    p[-3] = 0U;
    p[-4] = 0U;
    p[-5] = 0U;
    p[-2] = 0x3f800000U;
    p[1] = 0U;
    *p = 0U;
    p[-1] = 0U;
    p[2] = 0x3f800000U;
    *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(p) + 0xc) = 0U;
    *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(p) + 0xe) = 0U;
    *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(p) + 0x10) = 0xffffU;
    *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(p) + 0x12) = 0U;
    p[5] = 0U;
    p = p + 0xb;
    n = n - 1;
  } while (n != 0);
}

// 0x004c4660 FUN_004c4660 (CL_Slot32x40_Reset)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Slot32x40_Reset(void* base) {
  uint32_t* p = reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(base) + 0x14);
  int32_t n = 0x20;
  do {
    p[-3] = 0U;
    p[-4] = 0U;
    p[-5] = 0U;
    p[-2] = 0x3f800000U;
    p[1] = 0U;
    *p = 0U;
    p[-1] = 0U;
    p[2] = 0x3f800000U;
    p[5] = 0U;
    p[4] = 0U;
    p[3] = 0U;
    p[6] = 0x3f800000U;
    p[8] = 0xffffffffU;
    p[7] = 0U;
    p = p + 0x10;
    n = n - 1;
  } while (n != 0);
}

// 0x004c4200 FUN_004c4200 (CL_Slot16xA0_Reset)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Slot16xA0_Reset(void* base) {
  int32_t outer = 0x10;
  uint32_t* q = reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(base) + 0x90);
  do {
    uint32_t* p = q - 0x22;
    int32_t inner = 8;
    do {
      p[-2] = 0U;
      p[-1] = 0U;
      *p = 0U;
      p = p + 4;
      inner = inner - 1;
    } while (inner != 0);
    *q = 0xffffffffU;
    q[1] = 0xffffffffU;
    q[2] = 0U;
    q = q + 0x28;
    outer = outer - 1;
  } while (outer != 0);
}

}  // namespace cl_decomp
