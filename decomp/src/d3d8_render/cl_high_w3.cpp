// ============================================================================
// Chaos Legion Decompilation — High-Address Engine Functions (0x00510000+)
// Owned by W3 (0x00510000..0x0053ffff + 0x00550000..0x0057ffff)
// ============================================================================

#include "cl_globals.h"
#include "cl_platform.h"
#include "cl_types.h"

#if defined(_WIN32)
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif
#include <map>
#include <memory>
#include <mutex>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>

// ============================================================================
// File-scope globals owned by W3 high-range (0x00510000..0x0057ffff)
// ============================================================================
namespace cl_decomp {
extern "C" uint32_t CL_CDECL CL_D3DX_InitBoxArgb00517840(void*,const void*,int32_t,uint32_t,int32_t,int32_t);
extern "C" uint32_t CL_CDECL CL_D3DX_InitBoxXrgb00517878(void*,const void*,int32_t,uint32_t,int32_t,int32_t);
extern "C" void* CL_THISCALL CL_DShow_ObjDelete005706b0(void*,uint32_t);
extern "C" void* CL_THISCALL CL_DShow_RendererDelete00571740(void*,uint32_t);
extern "C" void* CL_THISCALL CL_DShow_StreamDelete00571bb0(void*,uint32_t);
extern "C" uint32_t CL_THISCALL CL_DShow_Notify0056ffe0(void*,uint32_t);
#if !defined(CL_VITA)
static void audit_critical_init(void*);
#endif
}
namespace cl_globals {
int32_t g_D3DXMmxCache_00604318 = -1;
uint32_t g_DShowNotifyDelay_01c734bc = 0;
// Last slot of the preceding class table; preserve the slot address separately
// from the unrelated adjacent HetimaMovie vtable starting0059ed9c.
#if !defined(CL_VITA)
uint32_t g_DShowNotifySlot_0059ed98 = cl_decomp::cl_ptr32_encode(reinterpret_cast<void*>(&cl_decomp::CL_DShow_Notify0056ffe0));
#else
uint32_t g_DShowNotifySlot_0059ed98 = 0;
#endif
uint32_t g_SndVtbl_0059ea00[12] = {};
extern uint32_t g_Unk01c7339c;               // 0x01c7339c (defined in cl_high_w1.cpp)
uint32_t g_D3DXAsmCur_00b4dac8 = 0U;         // 0x00b4dac8
uint32_t g_D3DXDebugMuteD_00b4dacc = 0U;     // 0x00b4dacc
uint32_t g_D3DXDebugMute_00b4dad0 = 0U;      // 0x00b4dad0
uint32_t g_D3DXSavedFpuCw_00b4dad8 = 0U;     // 0x00b4dad8
#if !defined(CL_VITA)
uint32_t g_D3DXBlitFn0_00604888 = cl_decomp::cl_ptr32_encode(reinterpret_cast<void*>(&cl_decomp::CL_D3DX_InitBoxArgb00517840));        // 0x00604888
uint32_t g_D3DXBlitFn1_0060488c = cl_decomp::cl_ptr32_encode(reinterpret_cast<void*>(&cl_decomp::CL_D3DX_InitBoxXrgb00517878));
#else
uint32_t g_D3DXBlitFn0_00604888 = 0U;
uint32_t g_D3DXBlitFn1_0060488c = 0U;
#endif        // 0x0060488c
uint32_t g_D3DXGuidFont_0059b5ec[4] = {0x89fad6a5U, 0x49af024dU, 0x11f5e78fU, 0x255eb823U}; // 0x0059b5ec
uint32_t g_D3DXGuidSprite_0059b5dc[4] = {0x13d69d15U, 0x4e0ff9b0U, 0x1ec99eb3U, 0xe76c3fb3U}; // 0x0059b5dc
uint32_t g_D3DXGuidUnk_0059e620[4] = {0x00000000U, 0x00000000U, 0x000000c0U, 0x46000000U}; // 0x0059e620
uint32_t g_D3DXVtblFont_0059abbc[12] = {};   // 0x0059abbc
uint32_t g_D3DXVtblSprite_0059abe8[12] = {}; // 0x0059abe8
uint32_t g_D3DAppSelf_00b4db54 = 0U;         // 0x00b4db54
uint32_t g_D3DAppVtbl_0059e450[16] = {};     // 0x0059e450
char     g_D3DAppTitle_0060757c[32] = "D3D8 Application"; // 0x0060757c
float    g_VorbisTbl_0062ea34[256] = {};     // 0x0062ea34
uint32_t g_VorbisFlag_01c734b8 = 0U;         // 0x01c734b8
uint32_t g_D3DXFpuCw2_00b4dae0 = 0U;         // 0x00b4dae0
uint32_t g_D3DXVtblBuf_0059b63c[8] = {};     // 0x0059b63c
uint32_t g_SndVtbl_0059e6d8[8] = {};         // 0x0059e6d8
uint32_t g_SoundObj_01c73330[22] = {};       // 0x01c73330..0x01c73387 (0x58 B, ctor 0x005580e0)
uint32_t g_SndVtbl_0059e7b0[8] = {};         // 0x0059e7b0
uint32_t g_SndVtbl_0059e890[8] = {};         // 0x0059e890
uint32_t g_SndVtbl_0059e8e0[8] = {};         // 0x0059e8e0
uint32_t g_SndVtbl_0059e964[8] = {};         // 0x0059e964
uint32_t g_SndVtbl_0059ea30[8] = {};         // 0x0059ea30
uint32_t g_D3DXPngCfg0_00606430 = 0U;        // 0x00606430
uint32_t g_D3DXPngCfg1_00606434 = 0U;        // 0x00606434
uint8_t  g_D3DXPngTbl0_00606438[0x1000] = {}; // 0x00606438
uint8_t  g_D3DXPngTbl1_00607438[0x200] = {};  // 0x00607438
float    g_VorbisSinTbl_0062e72c[258] = {};  // 0x0062e72c..0x0062eb30
float    g_VorbisExpTbl_0062e930[128] = {};  // 0x0062e930
float    g_VorbisFlrTbl0_0062dd30[256] = { // 0x0062dd30
  0.0f, 8816830.0f, 8278820.0f, 7773650.0f, 7299300.0f, 6853890.0f, 6435670.0f, 6042960.0f,
  5674220.0f, 5327980.0f, 5002860.0f, 4697590.0f, 4410940.0f, 4141780.0f, 3889050.0f, 3651740.0f,
  3428910.0f, 3219680.0f, 3023210.0f, 2838730.0f, 2665510.0f, 2502860.0f, 2350140.0f, 2206730.0f,
  2072080.0f, 1945640.0f, 1826920.0f, 1715440.0f, 1610760.0f, 1512470.0f, 1420180.0f, 1333520.0f,
  1252150.0f, 1175740.0f, 1104000.0f, 1036630.0f, 973377.0f, 913981.0f, 858210.0f, 805842.0f,
  756669.0f, 710497.0f, 667142.0f, 626433.0f, 588208.0f, 552316.0f, 518613.0f, 486967.0f,
  457252.0f, 429351.0f, 403152.0f, 378551.0f, 355452.0f, 333762.0f, 313396.0f, 294273.0f,
  276316.0f, 259455.0f, 243623.0f, 228757.0f, 214798.0f, 201691.0f, 189384.0f, 177828.0f,
  166977.0f, 156788.0f, 147221.0f, 138237.0f, 129802.0f, 121881.0f, 114444.0f, 107461.0f,
  100903.0f, 94746.296875f, 88964.8984375f, 83536.203125f, 78438.796875f, 73652.5f, 69158.203125f, 64938.1015625f,
  60975.6015625f, 57254.8984375f, 53761.19921875f, 50480.6015625f, 47400.30078125f, 44507.8984375f, 41792.0f, 39241.8984375f,
  36847.30078125f, 34598.8984375f, 32487.69921875f, 30505.30078125f, 28643.80078125f, 26896.0f, 25254.80078125f, 23713.69921875f,
  22266.69921875f, 20908.0f, 19632.19921875f, 18434.19921875f, 17309.400390625f, 16253.099609375f, 15261.400390625f, 14330.099609375f,
  13455.7001953125f, 12634.599609375f, 11863.7001953125f, 11139.7001953125f, 10460.0f, 9821.7197265625f, 9222.3896484375f, 8659.6396484375f,
  8131.22998046875f, 7635.06005859375f, 7169.169921875f, 6731.7001953125f, 6320.93017578125f, 5935.22998046875f, 5573.06005859375f, 5232.990234375f,
  4913.669921875f, 4613.83984375f, 4332.2998046875f, 4067.93994140625f, 3819.719970703125f, 3586.639892578125f, 3367.780029296875f, 3162.280029296875f,
  2969.31005859375f, 2788.1298828125f, 2617.989990234375f, 2458.239990234375f, 2308.239990234375f, 2167.389892578125f, 2035.1400146484375f, 1910.949951171875f,
  1794.3499755859375f, 1684.8499755859375f, 1582.0400390625f, 1485.510009765625f, 1394.8599853515625f, 1309.75f, 1229.8299560546875f, 1154.780029296875f,
  1084.3199462890625f, 1018.1500244140625f, 956.0239868164062f, 897.68701171875f, 842.9099731445312f, 791.4749755859375f, 743.1790161132812f, 697.8300170898438f,
  655.2490234375f, 615.2650146484375f, 577.7219848632812f, 542.468994140625f, 509.36700439453125f, 478.2860107421875f, 449.10101318359375f, 421.6960144042969f,
  395.9639892578125f, 371.8030090332031f, 349.114990234375f, 327.81201171875f, 307.8089904785156f, 289.0260009765625f, 271.3900146484375f, 254.8300018310547f,
  239.27999877929688f, 224.6790008544922f, 210.968994140625f, 198.0959930419922f, 186.00799560546875f, 174.6580047607422f, 164.0f, 153.9929962158203f,
  144.5959930419922f, 135.7729949951172f, 127.48799896240234f, 119.70800018310547f, 112.40399932861328f, 105.54499816894531f, 99.10459899902344f, 93.05719757080078f,
  87.37879943847656f, 82.0468978881836f, 77.04039764404297f, 72.33940124511719f, 67.92520141601562f, 63.780399322509766f, 59.88850021362305f, 56.234100341796875f,
  52.80270004272461f, 49.5806999206543f, 46.555301666259766f, 43.71440124511719f, 41.047000885009766f, 38.542301177978516f, 36.190399169921875f, 33.98210144042969f,
  31.90850067138672f, 29.96139907836914f, 28.13319969177246f, 26.416500091552734f, 24.804500579833984f, 23.291000366210938f, 21.869699478149414f, 20.535200119018555f,
  19.28219985961914f, 18.105600357055664f, 17.00079917907715f, 15.963399887084961f, 14.989299774169922f, 14.074600219726562f, 13.215800285339355f, 12.40939998626709f,
  11.652199745178223f, 10.941100120544434f, 10.273500442504883f, 9.64661979675293f, 9.057979583740234f, 8.505260467529297f, 7.986259937286377f, 7.4989399909973145f,
  7.0413498878479f, 6.611690044403076f, 6.208240032196045f, 5.829410076141357f, 5.473700046539307f, 5.139699935913086f, 4.8260698318481445f, 4.531579971313477f,
  4.255070209503174f, 3.995419979095459f, 3.751620054244995f, 3.5226900577545166f, 3.3077399730682373f, 3.1059000492095947f, 2.916379928588867f, 2.738420009613037f,
  2.571320056915283f, 2.4144198894500732f, 2.267090082168579f, 2.1287500858306885f, 1.9988499879837036f, 1.8768800497055054f, 1.7623599767684937f, 1.6548199653625488f,
  1.5538400411605835f, 1.4590200185775757f, 1.3699899911880493f, 1.2863999605178833f, 1.207900047302246f, 1.1341899633407593f, 1.0649900436401367f, 1.0f,
};
float    g_VorbisFlrTbl1_0062e130[64] = { // 0x0062e130
  -0.009934999980032444f, -0.011245000176131725f, -0.01272599957883358f, -0.014396999962627888f, -0.01628199964761734f, -0.018407000228762627f, -0.020800000056624413f, -0.023493999615311623f,
  -0.026521999388933182f, -0.029922999441623688f, -0.033737000077962875f, -0.03801000118255615f, -0.04278700053691864f, -0.048121001571416855f, -0.05406399816274643f, -0.06067100167274475f,
  -0.06800000369548798f, -0.07610899955034256f, -0.08505400270223618f, -0.0948920026421547f, -0.10567499697208405f, -0.11745099723339081f, -0.13026000559329987f, -0.14413399994373322f,
  -0.1590930074453354f, -0.17514599859714508f, -0.19228599965572357f, -0.21049000322818756f, -0.22971799969673157f, -0.24991300702095032f, -0.27100101113319397f, -0.2928929924964905f,
  9.08276823024488e-39f, 9.082723388694022e-39f, 9.081153934413978e-39f, 9.081198775964837e-39f, 9.081243617515695e-39f, 9.081120303250834e-39f, 0.0f, 1.401298464324817e-45f,
  4.203895392974451e-45f, 9.80908925027372e-45f, 2.1019476964872256e-44f, 4.344025239406933e-44f, 8.828180325246348e-44f, 1.7796490496925177e-43f, 3.5733110840282835e-43f, 7.160635152699815e-43f,
  1.4335283290042879e-42f, 2.8684579564729005e-42f, 5.738317211410126e-42f, 1.1478035721284577e-41f, 2.2957472741033478e-41f, 4.591634678053128e-41f, 9.183409485952689e-41f, 1.836695910175181e-40f,
  3.6734058333350052e-40f, 7.346825679654654e-40f, 1.469366537229395e-39f, 2.9387344757572544e-39f, 5.877470352812973e-39f, 1.1754942106924411e-38f, 2.3509885615147286e-38f, 9.403954246058914e-38f,
};
int32_t  g_DShowObjCount_01c734f4 = 0;       // 0x01c734f4
uint32_t g_OleAut32Mod_01c734f0 = 0U;        // 0x01c734f0
uint32_t g_DShowVtbl_0059edc8[8] = {};       // 0x0059edc8
uint32_t g_DShowVtbl_0059ee40[8] = {};       // 0x0059ee40
uint32_t g_DShowVtbl_0059f2dc[8] = {};       // 0x0059f2dc
uint32_t g_DShowVtbl_0059f5f4[8] = {};       // 0x0059f5f4
uint32_t g_DShowGuid_0059ef0c[4] = {0x56a8689dU, 0x11ce0ad4U, 0x20003ab0U, 0x70a70bafU}; // 0x0059ef0c
float    g_VorbisPowLo_0062eb44[32] = {};    // 0x0062eb44
float    g_VorbisPowHi_0062eab8[35] = {};    // 0x0062eab8
int16_t  g_DShowPinName_0062ec28[8] = { 'I', 'n', 0 }; // 0x0062ec28
uint32_t g_SndVtbl_0059eb64[8] = {};         // 0x0059eb64
uintptr_t g_SndVtbl_0059e9b8[8] = {};        // 0x0059e9b8
uint32_t g_SndVtbl_0059e9dc[8] = {};         // 0x0059e9dc
uint32_t g_SndVtbl_0059eb10[21] = {};         // 0x0059eb10
uintptr_t g_DShowVtbl_0059ed9c[8] = {};      // 0x0059ed9c
uint32_t g_DShowVtbl_0059f12c[8] = {};       // 0x0059f12c
uint32_t g_DShowVtbl_0059f158[8] = {};       // 0x0059f158
}  // namespace cl_globals

namespace cl_decomp {

// ============================================================================
// Forward declarations for cross-TU callees
// ============================================================================
extern "C" void CL_CDECL CL_D3DX_Rect_Clear_00520a34(void* self);  // 0x00520a34
extern "C" void CL_CDECL CL_D3DX_Stack_Init_00520ac8(void* self);  // 0x00520ac8
extern "C" uint32_t CL_CDECL CL_SoundObj_ZeroSlots_00558220(void* self); // 0x00558220
extern "C" uint32_t CL_CDECL CL_SoundObj_GetField00_00559000(const void* self); // 0x00559000
extern "C" uint32_t CL_CDECL CL_StreamObj_SetField04_0055bce0(void* self, uint32_t val); // 0x0055bce0
extern "C" uint32_t CL_CDECL CL_StreamObj_GetField11C_0055c160(const void* self); // 0x0055c160
extern "C" uint32_t CL_CDECL CL_StreamObj_GetField120_0055c180(const void* self); // 0x0055c180
extern "C" uint8_t CL_CDECL CL_RingBuf_Clear_00561e40(void* self); // 0x00561e40
extern "C" int32_t CL_CDECL CL_OggSync_Reset_00562ae0(void* oy);   // 0x00562ae0
extern "C" uint32_t CL_CDECL CL_OggPack_Read_00567840(int32_t* b, int32_t bits); // 0x00567840
extern "C" uint32_t CL_CDECL CL_RetZero_00578ef0(void);            // 0x00578ef0
extern "C" void CL_CDECL CL_DShowObj_ClearField68_00578ff0(void* self); // 0x00578ff0
extern "C" int16_t* CL_CDECL CL_Wcs_Copy_0057aba0(int16_t* dst, const int16_t* src); // 0x0057aba0
extern "C" uint32_t CL_CDECL CL_MediaType_Equals_0057b540(const uint32_t* self, const uint32_t* other); // 0x0057b540

// ============================================================================
// Batch 104 (high batch 1): 25 D3DX8 functions in 0x0051xxxx / 0x00520axxx
// ============================================================================
#if !defined(CL_VITA)

// 0x0051011b FUN_0051011b (CL_D3DX_MapFourCCFormat_0051011b)
// D3DX original in exe
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_D3DX_MapFourCCFormat_0051011b(int32_t fmt) {
  const float f0 = 2.641936589498073e-06f;   // 0x36314c20
  const float f1 = 2.6419440928293625e-06f;  // 0x36314c41
  const float f2 = 2.6422858354635537e-06f;  // 0x36315220
  const float f3 = 2.6422933387948433e-06f;  // 0x36315241
  int32_t c0 = 0, c1 = 0, c2 = 0, c3 = 0;
  std::memcpy(&c0, &f0, 4U);
  std::memcpy(&c1, &f1, 4U);
  std::memcpy(&c2, &f2, 4U);
  std::memcpy(&c3, &f3, 4U);
  if (fmt == c0) {
    return 0x32;
  }
  if (fmt == c1) {
    return 0x33;
  }
  if (fmt == c2) {
    return 0x14;
  }
  if (fmt == c3) {
    return 0x15;
  }
  return fmt;
}

// 0x005115a9 Shared D3DX IUnknown::AddRef (inc dword [self+4]).
extern "C" uint32_t CL_STDCALL CL_D3DX_AddRef005115a9(void* self) {
  return ++static_cast<uint32_t*>(self)[1];
}

// Portable four-byte COM slot access; EXE objects and these tables store handles.
static uint32_t d3dx_query_addref(void* self) {
  const uint32_t* table = cl_ptr32_decode<uint32_t>(*static_cast<uint32_t*>(self));
  using Fn = uint32_t (CL_STDCALL*)(void*);
  return reinterpret_cast<Fn>(cl_ptr32_decode<void>(table[1]))(self);
}

// 0x005114f2 FUN_005114f2 (CL_D3DX_Font_QueryInterface_005114f2)
// D3DX original in exe
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_STDCALL CL_D3DX_Font_QueryInterface_005114f2(
    void* self_v, const uint32_t* riid, uint32_t* ppv_out) {
  const uint32_t* g0 = CL_GLOBAL_PTR(uint32_t, g_D3DXGuidFont_0059b5ec, 0x0059b5ec);
  const uint32_t* g1 = CL_GLOBAL_PTR(uint32_t, g_D3DXGuidUnk_0059e620, 0x0059e620);
  if (std::memcmp(riid, g0, 16U) != 0 && std::memcmp(riid, g1, 16U) != 0) {
    return 0x80004002U;
  }
  *ppv_out = cl_ptr32_encode(self_v);
  d3dx_query_addref(self_v); // original call [vtable+4], no null guard
  return 0U;
}

// 0x0051154e FUN_0051154e (CL_D3DX_Font_Ctor_0051154e)
// D3DX original in exe
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3DX_Font_Ctor_0051154e(void* self_v) {
#if !defined(CL_WIN32_HOOK)
  cl_globals::g_D3DXVtblFont_0059abbc[0] = cl_ptr32_encode(reinterpret_cast<void*>(&CL_D3DX_Font_QueryInterface_005114f2));
  cl_globals::g_D3DXVtblFont_0059abbc[1] = cl_ptr32_encode(reinterpret_cast<void*>(&CL_D3DX_AddRef005115a9));
#endif
  uint32_t* self = static_cast<uint32_t*>(self_v);
  self[0] = cl_ptr32_encode(CL_GLOBAL_PTR(uint32_t, g_D3DXVtblFont_0059abbc, 0x0059abbc));
  self[1] = 1U;
  self[2] = 0U;
  self[0x12] = 0U;
  self[0x13] = 0U;
}

// 0x00511569 FUN_00511569 (CL_D3DX_Sprite_Dtor_00511569)
// D3DX original in exe
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3DX_Sprite_Dtor_00511569(void* self_v) {
  uint32_t* self = static_cast<uint32_t*>(self_v);
  void* dev = cl_ptr32_decode<void>(self[2]);
  self[0] = cl_ptr32_encode(CL_GLOBAL_PTR(uint32_t, g_D3DXVtblSprite_0059abe8, 0x0059abe8));
  if (dev != nullptr) { // 0x51156f: test %eax,%eax; je 0x5115a7
    uintptr_t vt = 0U;
    std::memcpy(&vt, dev, sizeof(uintptr_t));
    if (vt != 0U) {
      using DelBlockFn = uint32_t (CL_STDCALL*)(void*, uint32_t);
      using ReleaseFn = uint32_t (CL_STDCALL*)(void*);
      if (self[5] != 0U) {
        uintptr_t fn_addr = 0U;
        std::memcpy(&fn_addr, reinterpret_cast<const uintptr_t*>(vt) + 0x38U, sizeof(uintptr_t));
        reinterpret_cast<DelBlockFn>(fn_addr)(dev, self[5]);
      }
      if (self[4] != 0U) {
        void* dev2 = cl_ptr32_decode<void>(self[2]);
        uintptr_t vt2 = 0U;
        std::memcpy(&vt2, dev2, sizeof(uintptr_t));
        uintptr_t fn_addr = 0U;
        std::memcpy(&fn_addr, reinterpret_cast<const uintptr_t*>(vt2) + 0x38U, sizeof(uintptr_t));
        reinterpret_cast<DelBlockFn>(fn_addr)(dev2, self[4]);
      }
      void* dev3 = cl_ptr32_decode<void>(self[2]);
      uintptr_t vt3 = 0U;
      std::memcpy(&vt3, dev3, sizeof(uintptr_t));
      uintptr_t rel_addr = 0U;
      std::memcpy(&rel_addr, reinterpret_cast<const uintptr_t*>(vt3) + 2U, sizeof(uintptr_t));
      reinterpret_cast<ReleaseFn>(rel_addr)(dev3);
    }
  }
}

// 0x005115b6 FUN_005115b6 (CL_D3DX_Sprite_Init_005115b6)
// D3DX original in exe
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_D3DX_Sprite_Init_005115b6(void* self_v, void* dev) {
  if (dev == nullptr) { // 0x5115c4: test %eax,%eax; jne 0x5115d2
    return 0x8876086cU;
  }
  uint8_t* self = static_cast<uint8_t*>(self_v);
  const uint32_t dev_h = cl_ptr32_encode(dev);
  std::memcpy(self + 8U, &dev_h, 4U);

  uint8_t caps[0xe8] = {};
  uint8_t cp[0x14] = {};
  uintptr_t vt = 0U;
  std::memcpy(&vt, dev, sizeof(uintptr_t));
  if (vt != 0U) {
    using AddRefFn = uint32_t (CL_STDCALL*)(void*);
    using GetCapsFn = uint32_t (CL_STDCALL*)(void*, void*);
    uintptr_t f_add = 0U;
    uintptr_t f_caps = 0U;
    uintptr_t f_cp = 0U;
    std::memcpy(&f_add, reinterpret_cast<const uintptr_t*>(vt) + 1U, sizeof(uintptr_t));
    std::memcpy(&f_caps, reinterpret_cast<const uintptr_t*>(vt) + 7U, sizeof(uintptr_t));
    std::memcpy(&f_cp, reinterpret_cast<const uintptr_t*>(vt) + 9U, sizeof(uintptr_t));
    if (f_add != 0U) {
      reinterpret_cast<AddRefFn>(f_add)(dev);
    }
    if (f_caps != 0U) {
      reinterpret_cast<GetCapsFn>(f_caps)(dev, caps);
    }
    if (f_cp != 0U) {
      reinterpret_cast<GetCapsFn>(f_cp)(dev, cp);
    }
  }
  const uint32_t flag1c = (((caps[0x21] & 2U) == 0U) && ((cp[0x0c] & 0x10U) == 0U)) ? 0U : 1U;
  std::memcpy(self + 0x1cU, &flag1c, 4U);
  const uint32_t flag18 = (((caps[0x2c] & 0x10U) == 0U) || ((caps[0x30] & 0x20U) == 0U)) ? 0U : 1U;
  std::memcpy(self + 0x18U, &flag18, 4U);
  return 0U;
}

// 0x00511651 FUN_00511651 (CL_D3DX_Sprite_End_00511651)
// D3DX original in exe
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_STDCALL CL_D3DX_Sprite_End_00511651(void* self_v) {
  uint32_t* self = static_cast<uint32_t*>(self_v);
  if (self[3] == 0U) {
    return 0x80004005U;
  }
  void* dev = cl_ptr32_decode<void>(self[2]);
  uintptr_t vt = 0U;
  std::memcpy(&vt, dev, sizeof(uintptr_t));
  uintptr_t fn_addr = 0U;
  std::memcpy(&fn_addr, reinterpret_cast<const uintptr_t*>(vt) + 0x36U, sizeof(uintptr_t));
  using ApplyFn = uint32_t (CL_STDCALL*)(void*, uint32_t);
  reinterpret_cast<ApplyFn>(fn_addr)(dev, self[4]);
  self[3] = 0U;
  return 0U;
}

// 0x0051167c FUN_0051167c (CL_D3DX_Sprite_OnLostDevice_0051167c)
// D3DX original in exe
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_STDCALL CL_D3DX_Sprite_OnLostDevice_0051167c(void* self_v) {
  uint32_t* self = static_cast<uint32_t*>(self_v);
  void* dev = cl_ptr32_decode<void>(self[2]);
  if (dev != nullptr) { // 0x511684: test %eax,%eax; je 0x5116b5
    using DelBlockFn = uint32_t (CL_STDCALL*)(void*, uint32_t);
    if (self[5] != 0U) {
      uintptr_t vt = 0U;
      std::memcpy(&vt, dev, sizeof(uintptr_t));
      if (vt != 0U) {
        uintptr_t fn_addr = 0U;
        std::memcpy(&fn_addr, reinterpret_cast<const uintptr_t*>(vt) + 0x38U, sizeof(uintptr_t));
        reinterpret_cast<DelBlockFn>(fn_addr)(dev, self[5]);
      }
      self[5] = 0U;
    }
    if (self[4] != 0U) {
      void* dev2 = cl_ptr32_decode<void>(self[2]);
      uintptr_t vt2 = 0U;
      std::memcpy(&vt2, dev2, sizeof(uintptr_t));
      if (vt2 != 0U) {
        uintptr_t fn_addr = 0U;
        std::memcpy(&fn_addr, reinterpret_cast<const uintptr_t*>(vt2) + 0x38U, sizeof(uintptr_t));
        reinterpret_cast<DelBlockFn>(fn_addr)(dev2, self[4]);
      }
      self[4] = 0U;
    }
  }
  return 0U;
}

// 0x005116c0 FUN_005116c0 (CL_D3DX_Sprite_QueryInterface_005116c0)
// D3DX original in exe
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_STDCALL CL_D3DX_Sprite_QueryInterface_005116c0(
    void* self_v, const uint32_t* riid, uint32_t* ppv_out) {
  const uint32_t* g0 = CL_GLOBAL_PTR(uint32_t, g_D3DXGuidSprite_0059b5dc, 0x0059b5dc);
  const uint32_t* g1 = CL_GLOBAL_PTR(uint32_t, g_D3DXGuidUnk_0059e620, 0x0059e620);
  if (std::memcmp(riid, g0, 16U) != 0 && std::memcmp(riid, g1, 16U) != 0) {
    return 0x80004002U;
  }
  *ppv_out = cl_ptr32_encode(self_v);
  d3dx_query_addref(self_v); // original call [vtable+4], no null guard
  return 0U;
}

// 0x00512002 FUN_00512002 (CL_D3DX_Sprite_Ctor_00512002)
// D3DX original in exe
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3DX_Sprite_Ctor_00512002(void* self_v) {
#if !defined(CL_WIN32_HOOK)
  cl_globals::g_D3DXVtblSprite_0059abe8[0] = cl_ptr32_encode(reinterpret_cast<void*>(&CL_D3DX_Sprite_QueryInterface_005116c0));
  cl_globals::g_D3DXVtblSprite_0059abe8[1] = cl_ptr32_encode(reinterpret_cast<void*>(&CL_D3DX_AddRef005115a9));
#endif
  uint32_t* self = static_cast<uint32_t*>(self_v);
  self[0] = cl_ptr32_encode(CL_GLOBAL_PTR(uint32_t, g_D3DXVtblSprite_0059abe8, 0x0059abe8));
  self[1] = 1U;
  self[2] = 0U;
  self[3] = 0U;
  self[4] = 0U;
  self[5] = 0U;
}

// 0x00512032 FUN_00512032 (CL_D3DX_FileMap_Open_00512032)
// D3DX original in exe
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_D3DX_FileMap_Open_00512032(
    void* self_v, const char* path, int32_t is_wide) {
  if (path == nullptr) { // 0x512041: cmp %esi,0x78(%ebp); jne 0x512053
    return 0x8876086cU;
  }
  char narrow_buf[512] = {};
  const char* open_path = path;
  if (is_wide != 0) {
    const uint16_t* wp = reinterpret_cast<const uint16_t*>(path);
    size_t n = 0U;
    while ((n + 1U < sizeof(narrow_buf)) && (wp[n] != 0U)) {
      narrow_buf[n] = static_cast<char>(wp[n] & 0xffU);
      ++n;
    }
    narrow_buf[n] = '\0';
    open_path = narrow_buf;
  }
  uint32_t* self = static_cast<uint32_t*>(self_v);
  std::FILE* fp = std::fopen(open_path, "rb");
  if (fp == nullptr) { // 0x5120e6: cmp $0xffffffff,%eax; je 0x512126
    self[0] = 0xffffffffU;
    return 0x88760b59U;
  }
  self[0] = cl_ptr32_encode(fp);
  self[1] = 0U;
  if (std::fseek(fp, 0, SEEK_END) == 0) {
    const long sz = std::ftell(fp);
    if (sz >= 0) {
      std::fseek(fp, 0, SEEK_SET);
      void* buf = std::malloc(static_cast<size_t>(sz > 0 ? sz : 1));
      if (buf != nullptr) { // 0x51210e: cmp %esi,%eax; je 0x512126
        if ((sz == 0) || (std::fread(buf, 1U, static_cast<size_t>(sz), fp) == static_cast<size_t>(sz))) {
          self[2] = cl_ptr32_encode(buf);
          self[3] = static_cast<uint32_t>(sz);
          return 0U;
        }
        std::free(buf);
      }
    }
  }
  return 0x88760b59U;
}

// 0x00512142 FUN_00512142 (CL_D3DX_FileMap_Close_00512142)
// D3DX original in exe
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_D3DX_FileMap_Close_00512142(void* self_v) {
  uint32_t* self = static_cast<uint32_t*>(self_v);
  if (self[2] != 0U) {
    std::free(cl_ptr32_decode<void>(self[2]));
    self[2] = 0U;
    self[3] = 0U;
  }
  if (self[1] != 0xffffffffU) {
    self[1] = 0xffffffffU;
  }
  if (self[0] != 0xffffffffU) {
    std::FILE* fp = cl_ptr32_decode<std::FILE>(self[0]);
    std::fclose(fp);
    self[0] = 0xffffffffU;
  }
  return 0U;
}

// 0x00512183 FUN_00512183 (CL_D3DX_FileMap_Dtor_00512183)
// D3DX original in exe
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3DX_FileMap_Dtor_00512183(void* self_v) {
  const int32_t* self = static_cast<const int32_t*>(self_v);
  if (*self == -1) {
    return;
  }
  CL_D3DX_FileMap_Close_00512142(self_v);
}

// 0x00520a44 FUN_00520a44 (CL_D3DX_Buf_Free_00520a44)
// D3DX original in exe
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3DX_Buf_Free_00520a44(void* self_v) {
  const uint32_t* self = static_cast<const uint32_t*>(self_v);
  if (*self != 0U) {
    std::free(cl_ptr32_decode<void>(*self));
  }
}

// 0x00520adb FUN_00520adb (CL_D3DX_Stack_Free_00520adb)
// D3DX original in exe
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3DX_Stack_Free_00520adb(void* self_v) {
  const uint32_t* self = static_cast<const uint32_t*>(self_v);
  if (self[0] != 0U) {
    uint32_t* arr = cl_ptr32_decode<uint32_t>(self[0]);
    for (uint32_t i = 0U; i < self[1]; ++i) {
      if (arr[i] != 0U) {
        std::free(cl_ptr32_decode<void>(arr[i]));
      }
    }
    std::free(arr);
  }
}

// 0x0051218e FUN_0051218e (CL_D3DX_ShaderAsm_Ctor_0051218e)
// D3DX original in exe
// @verified: emu_ab
// @vita: yes
extern "C" void* CL_CDECL CL_D3DX_ShaderAsm_Ctor_0051218e(void* self_v) {
  uint8_t* self = static_cast<uint8_t*>(self_v);
  CL_D3DX_Stack_Init_00520ac8(self + 0x00U);
  CL_D3DX_Rect_Clear_00520a34(self + 0x14U);
  CL_D3DX_Rect_Clear_00520a34(self + 0x24U);
  CL_D3DX_Rect_Clear_00520a34(self + 0x34U);
  CL_D3DX_Rect_Clear_00520a34(self + 0x44U);
  CL_D3DX_Rect_Clear_00520a34(self + 0x54U);
  CL_D3DX_Rect_Clear_00520a34(self + 0x64U);
  CL_D3DX_Rect_Clear_00520a34(self + 0x74U);
  CL_D3DX_Stack_Init_00520ac8(self + 0x84U);
  CL_GLOBAL_VAR(uint32_t, g_D3DXAsmCur_00b4dac8, 0x00b4dac8) = cl_ptr32_encode(self);
  const uint32_t zero = 0U;
  std::memcpy(self + 0x98U, &zero, 4U);
  std::memcpy(self + 0x9cU, &zero, 4U);
  std::memcpy(self + 0xa0U, &zero, 4U);
  std::memcpy(self + 0xa4U, &zero, 4U);
  return self_v;
}

// 0x00512237 FUN_00512237 (CL_D3DX_ShaderAsm_Dtor_00512237)
// D3DX original in exe
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3DX_ShaderAsm_Dtor_00512237(void* self_v) {
  uint8_t* self = static_cast<uint8_t*>(self_v);
  CL_D3DX_Stack_Free_00520adb(self + 0x84U);
  CL_D3DX_Buf_Free_00520a44(self + 0x74U);
  CL_D3DX_Buf_Free_00520a44(self + 0x64U);
  CL_D3DX_Buf_Free_00520a44(self + 0x54U);
  CL_D3DX_Buf_Free_00520a44(self + 0x44U);
  CL_D3DX_Buf_Free_00520a44(self + 0x34U);
  CL_D3DX_Buf_Free_00520a44(self + 0x24U);
  CL_D3DX_Buf_Free_00520a44(self + 0x14U);
  CL_D3DX_Stack_Free_00520adb(self + 0x00U);
}

// 0x00514b1b FUN_00514b1b (CL_D3DX_HasMMX_00514b1b)
// D3DX original in exe
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_D3DX_HasMMX_00514b1b(void) {
  return 1U;
}

// 0x00514e47 FUN_00514e47 (CL_D3DX_DebugSetMute_00514e47)
// D3DX original in exe
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3DX_DebugSetMute_00514e47(uint32_t mute) {
  using MuteFn = void (CL_STDCALL*)(uint32_t);
  const uint32_t fn0_h = CL_GLOBAL_VAR(uint32_t, g_D3DXDebugMute_00b4dad0, 0x00b4dad0);
  const uint32_t fn1_h = CL_GLOBAL_VAR(uint32_t, g_D3DXDebugMuteD_00b4dacc, 0x00b4dacc);
  if (fn0_h != 0U) {
    MuteFn fn0 = reinterpret_cast<MuteFn>(cl_ptr32_decode<void>(fn0_h));
    fn0(mute);
  }
  if (fn1_h != 0U) {
    MuteFn fn1 = reinterpret_cast<MuteFn>(cl_ptr32_decode<void>(fn1_h));
    fn1(mute);
  }
}

// 0x00514ef0 FUN_00514ef0 (CL_D3DX_TreeNode_Free_00514ef0)
// D3DX original in exe
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3DX_TreeNode_Free_00514ef0(void* self_v) {
  const uint8_t* self = static_cast<const uint8_t*>(self_v);
  uint32_t p04 = 0U, f38 = 0U, p08 = 0U, f3c = 0U, p4c = 0U, p50 = 0U;
  std::memcpy(&p04, self + 0x04U, 4U);
  std::memcpy(&f38, self + 0x38U, 4U);
  std::memcpy(&p08, self + 0x08U, 4U);
  std::memcpy(&f3c, self + 0x3cU, 4U);
  std::memcpy(&p4c, self + 0x4cU, 4U);
  std::memcpy(&p50, self + 0x50U, 4U);
  if ((p04 != 0U) && (f38 != 0U)) {
    std::free(cl_ptr32_decode<void>(p04));
  }
  if ((p08 != 0U) && (f3c != 0U)) {
    std::free(cl_ptr32_decode<void>(p08));
  }
  if (p4c != 0U) {
    void* c0 = cl_ptr32_decode<void>(p4c);
    CL_D3DX_TreeNode_Free_00514ef0(c0);
    std::free(c0);
  }
  if (p50 != 0U) {
    void* c1 = cl_ptr32_decode<void>(p50);
    CL_D3DX_TreeNode_Free_00514ef0(c1);
    std::free(c1);
  }
}

// 0x00516bac FUN_00516bac (CL_D3DX_CodecPair_Dtor_00516bac)
// D3DX original in exe
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3DX_CodecPair_Dtor_00516bac(void* self_v) {
  const uint32_t* self = static_cast<const uint32_t*>(self_v);
  using DtorFn = void (CL_CDECL*)(void*, int32_t);
  if (self[1] != 0U) {
    void* o1 = cl_ptr32_decode<void>(self[1]);
    uintptr_t vt = 0U;
    std::memcpy(&vt, o1, sizeof(uintptr_t));
    if (vt != 0U) {
      uintptr_t fn_addr = 0U;
      std::memcpy(&fn_addr, reinterpret_cast<const uintptr_t*>(vt), sizeof(uintptr_t));
      reinterpret_cast<DtorFn>(fn_addr)(o1, 1);
    }
  }
  if (self[0] != 0U) {
    void* o0 = cl_ptr32_decode<void>(self[0]);
    uintptr_t vt = 0U;
    std::memcpy(&vt, o0, sizeof(uintptr_t));
    if (vt != 0U) {
      uintptr_t fn_addr = 0U;
      std::memcpy(&fn_addr, reinterpret_cast<const uintptr_t*>(vt), sizeof(uintptr_t));
      reinterpret_cast<DtorFn>(fn_addr)(o0, 1);
    }
  }
}

// 0x0051a477 FUN_0051a477 (CL_D3DX_SurfLock_Unlock_0051a477)
// D3DX original in exe
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_D3DX_SurfLock_Unlock_0051a477(void* self_v) {
  uint8_t* self = static_cast<uint8_t*>(self_v);
  uint32_t h04 = 0U, h08 = 0U, h0c = 0U;
  std::memcpy(&h04, self + 4U, 4U);
  std::memcpy(&h08, self + 8U, 4U);
  std::memcpy(&h0c, self + 0x0cU, 4U);
  void* s_unlock = cl_ptr32_decode<void>(h08);
  if (s_unlock == nullptr) { // 0x51a480: cmp %edi,%eax; jne 0x51a48b
    s_unlock = cl_ptr32_decode<void>(h04);
  }
  if (s_unlock != nullptr) { // 0x51a487: cmp %edi,%eax; je 0x51a491
    uintptr_t vt = 0U;
    std::memcpy(&vt, s_unlock, sizeof(uintptr_t));
    if (vt != 0U) {
      uintptr_t fn_addr = 0U;
      std::memcpy(&fn_addr, reinterpret_cast<const uintptr_t*>(vt) + 10U, sizeof(uintptr_t));
      using UnlockFn = uint32_t (CL_STDCALL*)(void*);
      if (fn_addr != 0U) {
        reinterpret_cast<UnlockFn>(fn_addr)(s_unlock);
      }
    }
  }
  if ((h04 != 0U) && (h08 != 0U) && (h0c != 0U) && ((self[0] & 1U) == 0U)) {
    void* dev = cl_ptr32_decode<void>(h0c);
    uintptr_t vt = 0U;
    std::memcpy(&vt, dev, sizeof(uintptr_t));
    if (vt != 0U) {
      uintptr_t fn_addr = 0U;
      std::memcpy(&fn_addr, reinterpret_cast<const uintptr_t*>(vt) + 28U, sizeof(uintptr_t));
      using CopyRectsFn = uint32_t (CL_STDCALL*)(void*, void*, uint32_t, uint32_t, void*, uint32_t);
      if (fn_addr != 0U) {
        reinterpret_cast<CopyRectsFn>(fn_addr)(
            dev, cl_ptr32_decode<void>(h08), 0U, 0U, cl_ptr32_decode<void>(h04), 0U);
      }
    }
  }
  const uint32_t zero = 0U;
  if (h08 != 0U) {
    void* p08 = cl_ptr32_decode<void>(h08);
    uintptr_t vt = 0U;
    std::memcpy(&vt, p08, sizeof(uintptr_t));
    if (vt != 0U) {
      uintptr_t fn_addr = 0U;
      std::memcpy(&fn_addr, reinterpret_cast<const uintptr_t*>(vt) + 2U, sizeof(uintptr_t));
      using RelFn = uint32_t (CL_STDCALL*)(void*);
      if (fn_addr != 0U) {
        reinterpret_cast<RelFn>(fn_addr)(p08);
      }
    }
    std::memcpy(self + 8U, &zero, 4U);
  }
  if (h0c != 0U) {
    void* p0c = cl_ptr32_decode<void>(h0c);
    uintptr_t vt = 0U;
    std::memcpy(&vt, p0c, sizeof(uintptr_t));
    if (vt != 0U) {
      uintptr_t fn_addr = 0U;
      std::memcpy(&fn_addr, reinterpret_cast<const uintptr_t*>(vt) + 2U, sizeof(uintptr_t));
      using RelFn = uint32_t (CL_STDCALL*)(void*);
      if (fn_addr != 0U) {
        reinterpret_cast<RelFn>(fn_addr)(p0c);
      }
    }
    std::memcpy(self + 0x0cU, &zero, 4U);
  }
  std::memcpy(self + 4U, &zero, 4U);
  return 0U;
}

// 0x0051a4e6 FUN_0051a4e6 (CL_D3DX_VolLock_Unlock_0051a4e6)
// D3DX original in exe
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_D3DX_VolLock_Unlock_0051a4e6(void* self_v) {
  uint32_t* self = static_cast<uint32_t*>(self_v);
  void* vol = cl_ptr32_decode<void>(*self);
  if (vol != nullptr) { // 0x51a4eb: test %eax,%eax; je 0x51a4f5
    uintptr_t vt = 0U;
    std::memcpy(&vt, vol, sizeof(uintptr_t));
    if (vt != 0U) {
      uintptr_t fn_addr = 0U;
      std::memcpy(&fn_addr, reinterpret_cast<const uintptr_t*>(vt) + 10U, sizeof(uintptr_t));
      using UnlockFn = uint32_t (CL_STDCALL*)(void*);
      if (fn_addr != 0U) {
        reinterpret_cast<UnlockFn>(fn_addr)(vol);
      }
    }
  }
  *self = 0U;
  return 0U;
}

// 0x0051a4fc thunk_FUN_0051a477 (CL_D3DX_SurfLock_Dtor_0051a4fc)
// D3DX original in exe
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_D3DX_SurfLock_Dtor_0051a4fc(void* self_v) {
  return CL_D3DX_SurfLock_Unlock_0051a477(self_v);
}

// 0x0051a914 thunk_FUN_0051a4e6 (CL_D3DX_VolLock_Dtor_0051a914)
// D3DX original in exe
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_D3DX_VolLock_Dtor_0051a914(void* self_v) {
  return CL_D3DX_VolLock_Unlock_0051a4e6(self_v);
}

// 0x0051b41b FUN_0051b41b (CL_D3DX_SaveFpuCw_0051b41b)
// D3DX original in exe
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3DX_SaveFpuCw_0051b41b(void) {
  CL_GLOBAL_VAR(uint32_t, g_D3DXSavedFpuCw_00b4dad8, 0x00b4dad8) = 0x027fU;
}
#endif  // !defined(CL_VITA)

// ============================================================================
// Batch 106 (high batch 2): 28 functions in 0x0052xxxx/0x0053xxxx/0x0055xxxx/0x0056xxxx
// (includes 0x0053d9e0 unblocking W1's 0x0054xxxx!)
// ============================================================================

// 0x0053d9e0 FUN_0053d9e0 (CL_CD3DApplication_Ctor_0053d9e0)
// Vita exception: called by 0x00540260 (CL_MyD3DApplication_Ctor_00540260)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_CD3DApplication_Ctor_0053d9e0(void* self_v) {
  uint32_t* self = static_cast<uint32_t*>(self_v);
  uint8_t* self_b = static_cast<uint8_t*>(self_v);
  self[0] = cl_ptr32_encode(CL_GLOBAL_PTR(uint32_t, g_D3DAppVtbl_0059e450, 0x0059e450));
  CL_GLOBAL_VAR(uint32_t, g_D3DAppSelf_00b4db54, 0x00b4db54) = cl_ptr32_encode(self_v);
  self[0xa8df] = 0U;
  self[0xa8e0] = 0U;
  self[0xa8f5] = 0U;
  self[0xa8f6] = 0U;
  self[0xa8f3] = 0U;
  self[0xa8f4] = 0U;
  self[0xa8e2] = 0U;
  self[0xa8e3] = 0U;
  self[0xa934] = 0U;
  self[0xa8e4] = 1U;
  self[0xa8e5] = 0U;
  self[0xa940] = 0U;
  self_b[0xa941U * 4U] = 0U;
  self_b[0x2a55eU] = 0U;
  self[0xa962] = cl_ptr32_encode(CL_GLOBAL_PTR(char, g_D3DAppTitle_0060757c, 0x0060757c));
  self[0xa966] = 400U;
  self[0xa967] = 300U;
  self[0xa963] = 0U;
  self[0xa964] = 0x10U;
  self[0xa965] = 0U;
  self[0xa968] = 0U;
}

#if !defined(CL_VITA)
// 0x0056fc00 FUN_0056fc00 (CL_Vorbis_GetTblFloat_0056fc00)
// @verified: emu_ab
// @vita: yes
extern "C" float CL_CDECL CL_Vorbis_GetTblFloat_0056fc00(int32_t idx) {
  const float* tbl = CL_GLOBAL_PTR(float, g_VorbisTbl_0062ea34, 0x0062ea34);
  return tbl[idx];
}

// 0x0056fda0 FUN_0056fda0 (CL_Vorbis_GetFlag_0056fda0)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Vorbis_GetFlag_0056fda0(void) {
  return CL_GLOBAL_VAR(uint32_t, g_VorbisFlag_01c734b8, 0x01c734b8);
}

// 0x005342b8 FUN_005342b8 (CL_Jpeg_GetSmall_005342b8)
// D3DX original in exe
// @verified: emu_ab
// @vita: yes
extern "C" void* CL_CDECL CL_Jpeg_GetSmall_005342b8(void* cinfo, size_t size) {
  (void)cinfo;
  return std::malloc(size);
}

// 0x0053b47b FUN_0053b47b (CL_Png_DefaultFree_0053b47b)
// D3DX original in exe
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Png_DefaultFree_0053b47b(void* ptr, void* state_v) {
  const uint8_t* st = static_cast<const uint8_t*>(state_v);
  uint32_t fn_h = 0U, opaque_h = 0U;
  std::memcpy(&fn_h, st + 0x24U, 4U);
  std::memcpy(&opaque_h, st + 0x28U, 4U);
  using FreeFn = void (CL_CDECL*)(void*, void*);
  FreeFn fn = reinterpret_cast<FreeFn>(cl_ptr32_decode<void>(fn_h));
  fn(cl_ptr32_decode<void>(opaque_h), ptr);
}

// 0x00556570 FUN_00556570 (CL_SoundObj_ResetWrap_00556570)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_SoundObj_ResetWrap_00556570(void) {
  CL_SoundObj_ZeroSlots_00558220(
      CL_GLOBAL_PTR(uint32_t, g_SoundObj_01c73330, 0x01c73330));
}

// 0x0053114a FUN_0053114a (CL_Jpeg_Abort_0053114a)
// D3DX original in exe
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Jpeg_Abort_0053114a(void* cinfo_v) {
  uint8_t* cinfo = static_cast<uint8_t*>(cinfo_v);
  uint32_t mem_h = 0U;
  std::memcpy(&mem_h, cinfo + 4U, 4U);
  const uint8_t* mem = cl_ptr32_decode<const uint8_t>(mem_h);
  uint32_t fn_h = 0U;
  std::memcpy(&fn_h, mem + 0x24U, 4U);
  using FreePoolFn = void (CL_CDECL*)(void*, int32_t);
  FreePoolFn fn = reinterpret_cast<FreePoolFn>(cl_ptr32_decode<void>(fn_h));
  fn(cinfo_v, 1);
  const uint32_t st = (cinfo[0x0c] != 0U) ? 200U : 100U;
  std::memcpy(cinfo + 0x10U, &st, 4U);
}

// 0x005342d3 FUN_005342d3 (CL_Jpeg_OpenBackingStore_005342d3)
// D3DX original in exe
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Jpeg_OpenBackingStore_005342d3(void* cinfo_v) {
  const uint32_t* cinfo = static_cast<const uint32_t*>(cinfo_v);
  uint8_t* err = cl_ptr32_decode<uint8_t>(*cinfo);
  const uint32_t code = 0x30U;
  std::memcpy(err + 0x14U, &code, 4U);
  uint32_t fn_h = 0U;
  std::memcpy(&fn_h, err, 4U);
  using ErrFn = void (CL_CDECL*)(void*);
  ErrFn fn = reinterpret_cast<ErrFn>(cl_ptr32_decode<void>(fn_h));
  fn(cinfo_v);
}

// 0x00558fd0 FUN_00558fd0 (CL_Snd_SetVtbl_00558fd0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Snd_SetVtbl_00558fd0(void* self_v) {
  uint32_t* self = static_cast<uint32_t*>(self_v);
  *self = cl_ptr32_encode(CL_GLOBAL_PTR(uint32_t, g_SndVtbl_0059e6d8, 0x0059e6d8));
}

// 0x0055a340 FUN_0055a340 (CL_Snd_SetVtbl_0055a340)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Snd_SetVtbl_0055a340(void* self_v) {
  uint32_t* self = static_cast<uint32_t*>(self_v);
  *self = cl_ptr32_encode(CL_GLOBAL_PTR(uint32_t, g_SndVtbl_0059e7b0, 0x0059e7b0));
}

// 0x0055a610 FUN_0055a610 (CL_Snd_SetVtbl_0055a610)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Snd_SetVtbl_0055a610(void* self_v) {
  uint32_t* self = static_cast<uint32_t*>(self_v);
  *self = cl_ptr32_encode(CL_GLOBAL_PTR(uint32_t, g_SndVtbl_0059e890, 0x0059e890));
}

// 0x0055a9a0 FUN_0055a9a0 (CL_Snd_SetVtbl_0055a9a0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Snd_SetVtbl_0055a9a0(void* self_v) {
  uint32_t* self = static_cast<uint32_t*>(self_v);
  *self = cl_ptr32_encode(CL_GLOBAL_PTR(uint32_t, g_SndVtbl_0059e8e0, 0x0059e8e0));
}

// 0x0055b960 FUN_0055b960 (CL_Snd_SetVtbl_0055b960)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Snd_SetVtbl_0055b960(void* self_v) {
  uint32_t* self = static_cast<uint32_t*>(self_v);
  *self = cl_ptr32_encode(CL_GLOBAL_PTR(uint32_t, g_SndVtbl_0059e964, 0x0059e964));
}

// 0x0055c300 FUN_0055c300 (CL_Snd_SetVtbl_0055c300)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Snd_SetVtbl_0055c300(void* self_v) {
  uint32_t* self = static_cast<uint32_t*>(self_v);
  *self = cl_ptr32_encode(CL_GLOBAL_PTR(uint32_t, g_SndVtbl_0059ea30, 0x0059ea30));
}

// 0x00523633 FUN_00523633 (CL_Png_Warning_00523633)
// D3DX original in exe
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Png_Warning_00523633(void* png_ptr_v, const char* msg) {
  const uint8_t* png_ptr = static_cast<const uint8_t*>(png_ptr_v);
  uint32_t fn_h = 0U;
  std::memcpy(&fn_h, png_ptr + 0x44U, 4U);
  if (fn_h != 0U) {
    using WarnFn = void (CL_CDECL*)(void*, const char*);
    WarnFn fn = reinterpret_cast<WarnFn>(cl_ptr32_decode<void>(fn_h));
    if (fn != nullptr) { // 0x52363a: test %eax,%eax; je 0x523647
      fn(png_ptr_v, msg);
    }
  }
}

// 0x00531187 FUN_00531187 (CL_Jpeg_AllocQuantTable_00531187)
// D3DX original in exe
// @verified: emu_ab
// @vita: yes
extern "C" void* CL_CDECL CL_Jpeg_AllocQuantTable_00531187(void* cinfo_v) {
  const uint8_t* cinfo = static_cast<const uint8_t*>(cinfo_v);
  uint32_t mem_h = 0U;
  std::memcpy(&mem_h, cinfo + 4U, 4U);
  const uint32_t* mem = cl_ptr32_decode<const uint32_t>(mem_h);
  using AllocFn = uint8_t* (CL_CDECL*)(void*, int32_t, size_t);
  AllocFn fn = reinterpret_cast<AllocFn>(cl_ptr32_decode<void>(*mem));
  uint8_t* tbl = fn(cinfo_v, 0, 0x82U);
  tbl[0x80] = 0U;
  return tbl;
}

// 0x005311a3 FUN_005311a3 (CL_Jpeg_AllocHuffTable_005311a3)
// D3DX original in exe
// @verified: emu_ab
// @vita: yes
extern "C" void* CL_CDECL CL_Jpeg_AllocHuffTable_005311a3(void* cinfo_v) {
  const uint8_t* cinfo = static_cast<const uint8_t*>(cinfo_v);
  uint32_t mem_h = 0U;
  std::memcpy(&mem_h, cinfo + 4U, 4U);
  const uint32_t* mem = cl_ptr32_decode<const uint32_t>(mem_h);
  using AllocFn = uint8_t* (CL_CDECL*)(void*, int32_t, size_t);
  AllocFn fn = reinterpret_cast<AllocFn>(cl_ptr32_decode<void>(*mem));
  uint8_t* tbl = fn(cinfo_v, 0, 0x112U);
  tbl[0x111] = 0U;
  return tbl;
}

// 0x005566c0 FUN_005566c0 (CL_Snd_DestroyObj_005566c0)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Snd_DestroyObj_005566c0(void* obj_v) {
  if (obj_v != nullptr) { // 0x5566c4: test %ecx,%ecx; je 0x5566ce
    uintptr_t vt = 0U;
    std::memcpy(&vt, obj_v, sizeof(uintptr_t));
    if (vt != 0U) {
      uintptr_t fn_addr = 0U;
      std::memcpy(&fn_addr, reinterpret_cast<const uintptr_t*>(vt), sizeof(uintptr_t));
      using DtorFn = void (CL_CDECL*)(void*, uint32_t);
      if (fn_addr != 0U) {
        reinterpret_cast<DtorFn>(fn_addr)(obj_v, 3U);
      }
    }
  }
  return 1U;
}

// 0x00537d6e FUN_00537d6e (CL_Jpeg_ReadScanlineStep_00537d6e)
// D3DX original in exe
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Jpeg_ReadScanlineStep_00537d6e(
    void* cinfo_v, uint32_t buf, int32_t* in_row, uint32_t max_rows,
    uintptr_t out_buf, int32_t* out_row) {
  (void)max_rows;
  const uint8_t* cinfo = static_cast<const uint8_t*>(cinfo_v);
  uint32_t ups_h = 0U;
  std::memcpy(&ups_h, cinfo + 0x19cU, 4U);
  const uint8_t* ups = cl_ptr32_decode<const uint8_t>(ups_h);
  uint32_t fn_h = 0U;
  std::memcpy(&fn_h, ups + 0x0cU, 4U);
  using StepFn = void (CL_CDECL*)(void*, uint32_t, int32_t, uintptr_t);
  StepFn fn = reinterpret_cast<StepFn>(cl_ptr32_decode<void>(fn_h));
  fn(cinfo_v, buf, *in_row, out_buf + static_cast<uintptr_t>(*out_row) * 4U);
  *out_row = *out_row + 1;
  *in_row = *in_row + 1;
}

// 0x005565f0 FUN_005565f0 (CL_Snd_StopAndFree_005565f0)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Snd_StopAndFree_005565f0(void* obj_v) {
  uintptr_t vt = 0U;
  std::memcpy(&vt, obj_v, sizeof(uintptr_t));
  if (vt != 0U) {
    uintptr_t f_stop = 0U, f_dtor = 0U;
    std::memcpy(&f_stop, reinterpret_cast<const uintptr_t*>(vt) + 4U, sizeof(uintptr_t));
    std::memcpy(&f_dtor, reinterpret_cast<const uintptr_t*>(vt), sizeof(uintptr_t));
    using StopFn = void (CL_CDECL*)(void*);
    using DtorFn = void (CL_CDECL*)(void*, uint32_t);
    if (f_stop != 0U) {
      reinterpret_cast<StopFn>(f_stop)(obj_v);
    }
    if ((obj_v != nullptr) && (f_dtor != 0U)) { // 0x5565fc: test %esi,%esi; je 0x556608
      reinterpret_cast<DtorFn>(f_dtor)(obj_v, 1U);
    }
  }
  return 1U;
}

// 0x0055bfe0 FUN_0055bfe0 (CL_SndStream_Open_0055bfe0)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_SndStream_Open_0055bfe0(
    void* self_v, uint32_t p1, uint32_t p2, uint32_t p3) {
  uint32_t* self = static_cast<uint32_t*>(self_v);
  uintptr_t vt = 0U;
  std::memcpy(&vt, self_v, sizeof(uintptr_t));
  if (vt != 0U) {
    uintptr_t fn_addr = 0U;
    std::memcpy(&fn_addr, reinterpret_cast<const uintptr_t*>(vt) + 6U, sizeof(uintptr_t));
    using OpenFn = void (CL_CDECL*)(void*, uint32_t, uint32_t);
    if (fn_addr != 0U) {
      reinterpret_cast<OpenFn>(fn_addr)(self_v, p1, p3);
    }
  }
  self[0x49] = p2;
  return 1U;
}

// 0x0055c010 FUN_0055c010 (CL_SndStream_SetMode_0055c010)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_SndStream_SetMode_0055c010(
    void* self_v, uint32_t p1, uint32_t p2, uint32_t p3) {
  (void)p1;
  (void)p2;
  uint32_t* self = static_cast<uint32_t*>(self_v);
  uint32_t rv = 0U;
  uintptr_t vt = 0U;
  std::memcpy(&vt, self_v, sizeof(uintptr_t));
  if (vt != 0U) {
    uintptr_t fn_addr = 0U;
    std::memcpy(&fn_addr, reinterpret_cast<const uintptr_t*>(vt) + 7U, sizeof(uintptr_t));
    using CloseFn = uint32_t (CL_CDECL*)(void*);
    if (fn_addr != 0U) {
      rv = reinterpret_cast<CloseFn>(fn_addr)(self_v);
    }
  }
  self[2] = p3;
  return rv & 0xffffff00U;
}

// 0x0055c060 FUN_0055c060 (CL_SndStream_SetSource_0055c060)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_SndStream_SetSource_0055c060(void* self_v, uint32_t src) {
  uint32_t* self = static_cast<uint32_t*>(self_v);
  uintptr_t vt = 0U;
  std::memcpy(&vt, self_v, sizeof(uintptr_t));
  if (vt != 0U) {
    uintptr_t fn_addr = 0U;
    std::memcpy(&fn_addr, reinterpret_cast<const uintptr_t*>(vt) + 7U, sizeof(uintptr_t));
    using CloseFn = void (CL_CDECL*)(void*);
    if (fn_addr != 0U) {
      reinterpret_cast<CloseFn>(fn_addr)(self_v);
    }
  }
  self[1] = 3U;
  self[0x45] = src;
  return 1U;
}

// 0x00520d66 ID3DXBuffer::QueryInterface; clears output before IID tests.
extern "C" uint32_t CL_STDCALL CL_D3DX_Buffer_QueryInterface00520d66(
    void* self, const uint32_t* iid, uint32_t* out) {
  // Original IID at 0059b5fc, and IUnknown at 0059e620.
  static const uint32_t buffer_iid[4] = {0x932e6a7eU, 0x45ddc68eU, 0xd153bfa7U, 0x1fdb869cU};
  *out = 0U;
  if (std::memcmp(iid, CL_GLOBAL_PTR(uint32_t, g_D3DXGuidUnk_0059e620, 0x0059e620), 16U) != 0 &&
      std::memcmp(iid, buffer_iid, 16U) != 0) return 0x80004002U;
  *out = cl_ptr32_encode(self);
  d3dx_query_addref(self); // 00520d9b call [eax+4]
  return 0U;
}

// 0x00520dad FUN_00520dad (CL_D3DX_Buf_Ctor_00520dad)
// D3DX original in exe
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3DX_Buf_Ctor_00520dad(void* self_v) {
#if !defined(CL_WIN32_HOOK)
  cl_globals::g_D3DXVtblBuf_0059b63c[0] = cl_ptr32_encode(reinterpret_cast<void*>(&CL_D3DX_Buffer_QueryInterface00520d66));
  cl_globals::g_D3DXVtblBuf_0059b63c[1] = cl_ptr32_encode(reinterpret_cast<void*>(&CL_D3DX_AddRef005115a9));
#endif
  uint32_t* self = static_cast<uint32_t*>(self_v);
  self[3] = 0U;
  self[2] = 0U;
  self[0] = cl_ptr32_encode(CL_GLOBAL_PTR(uint32_t, g_D3DXVtblBuf_0059b63c, 0x0059b63c));
  self[1] = 1U;
}

// 0x0053116c FUN_0053116c (CL_Jpeg_Destroy_0053116c)
// D3DX original in exe
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Jpeg_Destroy_0053116c(void* cinfo_v) {
  uint8_t* cinfo = static_cast<uint8_t*>(cinfo_v);
  uint32_t mem_h = 0U;
  std::memcpy(&mem_h, cinfo + 4U, 4U);
  if (mem_h != 0U) {
    const uint8_t* mem = cl_ptr32_decode<const uint8_t>(mem_h);
    if (mem != nullptr) { // 0x531174: test %eax,%eax; je 0x53117d
      uint32_t fn_h = 0U;
      std::memcpy(&fn_h, mem + 0x28U, 4U);
      using SelfDestructFn = void (CL_CDECL*)(void*);
      SelfDestructFn fn = reinterpret_cast<SelfDestructFn>(cl_ptr32_decode<void>(fn_h));
      fn(cinfo_v);
    }
  }
  const uint32_t zero = 0U;
  std::memcpy(cinfo + 4U, &zero, 4U);
  std::memcpy(cinfo + 0x10U, &zero, 4U);
}

// 0x00521843 thunk_FUN_0053116c (CL_Jpeg_DestroyThunk_00521843)
// D3DX original in exe
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Jpeg_DestroyThunk_00521843(void* cinfo_v) {
  CL_Jpeg_Destroy_0053116c(cinfo_v);
}

// 0x00525c09 FUN_00525c09 (CL_D3DX_SaveFpuCw2_00525c09)
// D3DX original in exe
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3DX_SaveFpuCw2_00525c09(void) {
  CL_GLOBAL_VAR(uint32_t, g_D3DXFpuCw2_00b4dae0, 0x00b4dae0) = 0x027fU;
}

// 0x00530721 FUN_00530721 (CL_Jpeg_ErrMsgInt_00530721)
// D3DX original in exe
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Jpeg_ErrMsgInt_00530721(void* cinfo_v, uint32_t val) {
  const uint32_t* cinfo = static_cast<const uint32_t*>(cinfo_v);
  uint8_t* err = cl_ptr32_decode<uint8_t>(*cinfo);
  const uint32_t code = 0x35U;
  std::memcpy(err + 0x14U, &code, 4U);
  std::memcpy(err + 0x18U, &val, 4U);
  uint32_t fn_h = 0U;
  std::memcpy(&fn_h, err, 4U);
  using ErrFn = void (CL_CDECL*)(void*);
  ErrFn fn = reinterpret_cast<ErrFn>(cl_ptr32_decode<void>(fn_h));
  fn(cinfo_v);
}

// ============================================================================
// Batch 107 (high batch 3): 28 functions in 0x0052xxxx..0x0056xxxx
// ============================================================================

// 0x0053b993 FUN_0053b993 (CL_Png_GetDefaultTables_0053b993)
// D3DX original in exe
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Png_GetDefaultTables_0053b993(
    uint32_t* p1, uint32_t* p2, uint32_t* p3, uint32_t* p4) {
  *p1 = CL_GLOBAL_VAR(uint32_t, g_D3DXPngCfg0_00606430, 0x00606430);
  *p2 = CL_GLOBAL_VAR(uint32_t, g_D3DXPngCfg1_00606434, 0x00606434);
  *p3 = cl_ptr32_encode(CL_GLOBAL_PTR(uint8_t, g_D3DXPngTbl0_00606438, 0x00606438));
  *p4 = cl_ptr32_encode(CL_GLOBAL_PTR(uint8_t, g_D3DXPngTbl1_00607438, 0x00607438));
  return 0U;
}

// 0x00556080 FUN_00556080 (CL_SndMgr_GetField00_00556080)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_SndMgr_GetField00_00556080(void) {
  const uint32_t mgr_h = CL_GLOBAL_VAR(uint32_t, g_Unk01c7339c, 0x01c7339c);
  if (mgr_h == 0U) {
    return 0U;
  }
  return CL_SoundObj_GetField00_00559000(cl_ptr32_decode<const void>(mgr_h));
}

// 0x0055ec60 FUN_0055ec60 (CL_SndFile_Tell_0055ec60)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_SndFile_Tell_0055ec60(const uint8_t* f) {
  if (f[0] == 0U) {
    uint32_t fp_h = 0U;
    int32_t base_off = 0;
    std::memcpy(&fp_h, f + 4U, 4U);
    std::memcpy(&base_off, f + 8U, 4U);
    std::FILE* fp = cl_ptr32_decode<std::FILE>(fp_h);
    const int32_t pos = static_cast<int32_t>(std::ftell(fp));
    return pos - base_off;
  }
  int32_t mem_pos = 0;
  std::memcpy(&mem_pos, f + 0x10U, 4U);
  return mem_pos;
}

// 0x0056e440 FUN_0056e440 (CL_Vorbis_ClampIdx1023_0056e440)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Vorbis_ClampIdx1023_0056e440(const float* px) {
  // Exact .rdata constants at 0x0059ecc0 (fmuls) and 0x0059ecbc (fadds) per x86 disassembly
  const uint32_t scale_bits = 0x40ea0ea1U;
  const uint32_t bias_bits = 0x447fe000U;
  float scale = 0.0f;
  float bias = 0.0f;
  std::memcpy(&scale, &scale_bits, 4U);
  std::memcpy(&bias, &bias_bits, 4U);
  const int32_t v = static_cast<int32_t>(*px * scale + bias);
  if (v < 0x400) {
    return (v < 0) ? 0U : static_cast<uint32_t>(v);
  }
  return 0x3ffU;
}

// 0x0056fb60 FUN_0056fb60 (CL_Vorbis_InterpSin_0056fb60)
// @verified: emu_ab
// @vita: yes
extern "C" float CL_CDECL CL_Vorbis_InterpSin_0056fb60(float x) {
  const float scaled = x * 40.743668f;
  const int32_t idx = static_cast<int32_t>(std::floor(scaled - 0.5f + 0.5f));
  const float* tbl = CL_GLOBAL_PTR(float, g_VorbisSinTbl_0062e72c, 0x0062e72c);
  return (scaled - static_cast<float>(idx)) * (tbl[idx + 1] - tbl[idx]) + tbl[idx];
}

// 0x0056fdf0 FUN_0056fdf0 (CL_VorbisMgr_Call14_0056fdf0)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_VorbisMgr_Call14_0056fdf0(uint32_t arg) {
  const uint32_t mgr_h = CL_GLOBAL_VAR(uint32_t, g_VorbisFlag_01c734b8, 0x01c734b8);
  if ((arg == 0U) || (mgr_h == 0U)) {
    return 0U;
  }
  void* mgr = cl_ptr32_decode<void>(mgr_h);
  uintptr_t vt = 0U;
  std::memcpy(&vt, mgr, sizeof(uintptr_t));
  if (vt != 0U) {
    uintptr_t fn_addr = 0U;
    std::memcpy(&fn_addr, reinterpret_cast<const uintptr_t*>(vt) + 5U, sizeof(uintptr_t));
    using Fn = uint32_t (CL_CDECL*)(void*, uint32_t);
    if (fn_addr != 0U) {
      return reinterpret_cast<Fn>(fn_addr)(mgr, arg);
    }
  }
  return 0U;
}

// 0x0056fe10 FUN_0056fe10 (CL_VorbisMgr_Call18_0056fe10)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_VorbisMgr_Call18_0056fe10(uint32_t arg) {
  const uint32_t mgr_h = CL_GLOBAL_VAR(uint32_t, g_VorbisFlag_01c734b8, 0x01c734b8);
  if ((arg == 0U) || (mgr_h == 0U)) {
    return arg & 0xffffff00U;
  }
  void* mgr = cl_ptr32_decode<void>(mgr_h);
  uintptr_t vt = 0U;
  std::memcpy(&vt, mgr, sizeof(uintptr_t));
  if (vt != 0U) {
    uintptr_t fn_addr = 0U;
    std::memcpy(&fn_addr, reinterpret_cast<const uintptr_t*>(vt) + 6U, sizeof(uintptr_t));
    using Fn = uint32_t (CL_CDECL*)(void*, uint32_t);
    if (fn_addr != 0U) {
      return reinterpret_cast<Fn>(fn_addr)(mgr, arg);
    }
  }
  return 0U;
}

// 0x0055b9f0 FUN_0055b9f0 (CL_SndFade_Start_0055b9f0)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_SndFade_Start_0055b9f0(void* self_v, int32_t param) {
  uint32_t* self = static_cast<uint32_t*>(self_v);
  uint32_t vt32 = 0U;
  std::memcpy(&vt32, self_v, 4U);
  uintptr_t vt = 0U;
  if ((vt32 & 0x80000000U) != 0U) {
    vt = reinterpret_cast<uintptr_t>(cl_ptr32_decode_raw(vt32));
  } else {
    std::memcpy(&vt, self_v, sizeof(uintptr_t));
  }
  if (vt != 0U) {
    uintptr_t fn_addr = 0U;
    std::memcpy(&fn_addr, reinterpret_cast<const uintptr_t*>(vt) + 2U, sizeof(uintptr_t));
    using Fn = void (CL_CDECL*)(void*);
    if (fn_addr != 0U) {
      reinterpret_cast<Fn>(fn_addr)(self_v);
    }
  }
  self[1] = static_cast<uint32_t>(param);
  const uint32_t tick = cl_plat_get_ticks_ms();
  self[10] = tick - self[4];
  return ((self[10] & 0xffffff00U) | 1U);
}

// 0x0055bcb0 FUN_0055bcb0 (CL_SndFade_UpdateTick_0055bcb0)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_SndFade_UpdateTick_0055bcb0(void* self_v) {
  uint32_t* self = static_cast<uint32_t*>(self_v);
  const uint32_t tick = cl_plat_get_ticks_ms();
  const uint32_t diff = tick - self[4];
  self[10] = diff;
  return ((diff & 0xffffff00U) | 1U);
}

// 0x0055c030 FUN_0055c030 (CL_SndStream_SetMemRange_0055c030)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_SndStream_SetMemRange_0055c030(
    void* self_v, int32_t p1, int32_t p2, int32_t p3) {
  uint32_t* self = static_cast<uint32_t*>(self_v);
  uintptr_t vt = 0U;
  std::memcpy(&vt, self_v, sizeof(uintptr_t));
  if (vt != 0U) {
    uintptr_t fn_addr = 0U;
    std::memcpy(&fn_addr, reinterpret_cast<const uintptr_t*>(vt) + 7U, sizeof(uintptr_t));
    using Fn = void (CL_CDECL*)(void*);
    if (fn_addr != 0U) {
      reinterpret_cast<Fn>(fn_addr)(self_v);
    }
  }
  self[1] = 2U;
  self[0x47] = static_cast<uint32_t>(p1);
  self[0x48] = static_cast<uint32_t>(p2);
  self[2] = static_cast<uint32_t>(p3);
  return 1U;
}

// 0x0055c080 FUN_0055c080 (CL_SndStream_SetBufRange_0055c080)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_SndStream_SetBufRange_0055c080(
    void* self_v, int32_t p1, int32_t p2) {
  uint32_t* self = static_cast<uint32_t*>(self_v);
  uintptr_t vt = 0U;
  std::memcpy(&vt, self_v, sizeof(uintptr_t));
  if (vt != 0U) {
    uintptr_t fn_addr = 0U;
    std::memcpy(&fn_addr, reinterpret_cast<const uintptr_t*>(vt) + 7U, sizeof(uintptr_t));
    using Fn = void (CL_CDECL*)(void*);
    if (fn_addr != 0U) {
      reinterpret_cast<Fn>(fn_addr)(self_v);
    }
  }
  self[0x47] = static_cast<uint32_t>(p1);
  self[0x48] = static_cast<uint32_t>(p2);
  self[1] = 4U;
  self[2] = 4U;
  return 1U;
}

// 0x0055c9f0 FUN_0055c9f0 (CL_SndStream_Release_0055c9f0)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_SndStream_Release_0055c9f0(void* obj_v) {
  if (obj_v != nullptr) { // 0x55c9f5: test %esi,%esi; je 0x55ca1b
    uintptr_t vt = 0U;
    std::memcpy(&vt, obj_v, sizeof(uintptr_t));
    if (vt != 0U) {
      uintptr_t f44 = 0U, f08 = 0U, f00 = 0U;
      std::memcpy(&f44, reinterpret_cast<const uintptr_t*>(vt) + 17U, sizeof(uintptr_t));
      std::memcpy(&f08, reinterpret_cast<const uintptr_t*>(vt) + 2U, sizeof(uintptr_t));
      std::memcpy(&f00, reinterpret_cast<const uintptr_t*>(vt), sizeof(uintptr_t));
      using VoidFn = void (CL_CDECL*)(void*);
      using DtorFn = void (CL_CDECL*)(void*, uint32_t);
      if (f44 != 0U) {
        reinterpret_cast<VoidFn>(f44)(obj_v);
      }
      if (f08 != 0U) {
        reinterpret_cast<VoidFn>(f08)(obj_v);
      }
      if (f00 != 0U) {
        reinterpret_cast<DtorFn>(f00)(obj_v, 1U);
      }
    }
  }
  return 1U;
}

// 0x0055f460 FUN_0055f460 (CL_WavStream_Rewind_0055f460)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_WavStream_Rewind_0055f460(void* self_v) {
  uint32_t* self = static_cast<uint32_t*>(self_v);
  uint8_t* self_b = static_cast<uint8_t*>(self_v);
  self[0x65] = 0U;
  self_b[0x68U * 4U] = 1U;
  CL_RingBuf_Clear_00561e40(self_v);
  self[0x6a] = (self[0x66] - self[0x65]) * self[0x67];
  return ((self[0x65] & 0xffffff00U) | 1U);
}

// 0x0055f4b0 FUN_0055f4b0 (CL_WavStream_Seek_0055f4b0)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_WavStream_Seek_0055f4b0(void* self_v, int32_t pos) {
  uint32_t* self = static_cast<uint32_t*>(self_v);
  uint8_t* self_b = static_cast<uint8_t*>(self_v);
  self[0x65] = static_cast<uint32_t>(pos);
  self_b[0x68U * 4U] = 1U;
  CL_RingBuf_Clear_00561e40(self_v);
  self[0x6a] = (self[0x66] - self[0x65]) * self[0x67];
  return ((self[0x65] & 0xffffff00U) | 1U);
}

// 0x00560310 FUN_00560310 (CL_OggFile_SeekRaw_00560310)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_OggFile_SeekRaw_00560310(void* vf_v, int32_t off_lo, int32_t off_hi) {
  uint32_t* vf = static_cast<uint32_t*>(vf_v);
  if (vf[0] != 0U) {
    using SeekFn = int32_t (CL_CDECL*)(uint32_t, int32_t, int32_t, int32_t);
    SeekFn fn = reinterpret_cast<SeekFn>(cl_ptr32_decode<void>(vf[0xb1]));
    fn(vf[0], off_lo, off_hi, 0);
    vf[2] = static_cast<uint32_t>(off_lo);
    vf[3] = static_cast<uint32_t>(off_hi);
    CL_OggSync_Reset_00562ae0(vf + 6);
  }
}

// 0x0056fdb0 FUN_0056fdb0 (CL_VorbisMgr_Call0C_0056fdb0)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_VorbisMgr_Call0C_0056fdb0(uint32_t arg) {
  const uint32_t mgr_h = CL_GLOBAL_VAR(uint32_t, g_VorbisFlag_01c734b8, 0x01c734b8);
  if (mgr_h == 0U) { /* 0x56fdb6: test %ecx,%ecx; je 0x56fdc5 */
    return 0U;
  }
  void* mgr = cl_ptr32_decode<void>(mgr_h);
  uint32_t vt32 = 0U;
  std::memcpy(&vt32, mgr, 4U);
  const uintptr_t* vt_arr = nullptr;
  if ((vt32 & 0x80000000U) != 0U) {
    vt_arr = cl_ptr32_decode<uintptr_t>(vt32);
  } else {
    uintptr_t vt = 0U;
    std::memcpy(&vt, mgr, sizeof(uintptr_t));
    vt_arr = reinterpret_cast<const uintptr_t*>(vt);
  }
  uintptr_t fn_addr = 0U;
  std::memcpy(&fn_addr, vt_arr + 3U, sizeof(uintptr_t));
  using Fn = uint32_t (CL_CDECL*)(void*, uint32_t);
  return reinterpret_cast<Fn>(fn_addr)(mgr, arg);
}

// 0x0055ec90 FUN_0055ec90 (CL_SndFile_Close_0055ec90)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_SndFile_Close_0055ec90(uint8_t* f) {
  if (f[0] == 0U) {
    uint32_t fp_h = 0U;
    std::memcpy(&fp_h, f + 4U, 4U);
    std::FILE* fp = cl_ptr32_decode<std::FILE>(fp_h);
    std::fclose(fp);
    const uint32_t zero = 0U;
    std::memcpy(f + 4U, &zero, 4U);
  }
  return 0U;
}

// 0x0056fbb0 FUN_0056fbb0 (CL_Vorbis_InterpExp_0056fbb0)
// @verified: emu_ab
// @vita: yes
extern "C" float CL_CDECL CL_Vorbis_InterpExp_0056fbb0(float x) {
  const float scaled = x * 64.0f - 32.0f;
  const int32_t idx = static_cast<int32_t>(std::floor(scaled - 0.5f + 0.5f));
  const float* tbl = CL_GLOBAL_PTR(float, g_VorbisExpTbl_0062e930, 0x0062e930);
  return (scaled - static_cast<float>(idx)) * (tbl[idx + 1] - tbl[idx]) + tbl[idx];
}

// 0x0056fd70 FUN_0056fd70 (CL_VorbisMgr_Shutdown_0056fd70)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_VorbisMgr_Shutdown_0056fd70(void) {
  const uint32_t mgr_h = CL_GLOBAL_VAR(uint32_t, g_VorbisFlag_01c734b8, 0x01c734b8);
  if (mgr_h != 0U) { /* 0x56fd76: test %ecx,%ecx; je 0x56fd8f */
    void* mgr = cl_ptr32_decode<void>(mgr_h);
    uint32_t vt32 = 0U;
    std::memcpy(&vt32, mgr, 4U);
    const uintptr_t* vt_arr = nullptr;
    if ((vt32 & 0x80000000U) != 0U) {
      vt_arr = cl_ptr32_decode<uintptr_t>(vt32);
    } else {
      uintptr_t vt = 0U;
      std::memcpy(&vt, mgr, sizeof(uintptr_t));
      vt_arr = reinterpret_cast<const uintptr_t*>(vt);
    }
    uintptr_t f08 = 0U, f00 = 0U;
    std::memcpy(&f08, vt_arr + 2U, sizeof(uintptr_t));
    std::memcpy(&f00, vt_arr, sizeof(uintptr_t));
    using StopFn = void (CL_CDECL*)(void*);
    using DtorFn = void (CL_CDECL*)(void*, uint32_t);
    reinterpret_cast<StopFn>(f08)(mgr);
    if (CL_GLOBAL_VAR(uint32_t, g_VorbisFlag_01c734b8, 0x01c734b8) != 0U) { /* 0x56fd85: test %ecx,%ecx; je 0x56fd8f */
      reinterpret_cast<DtorFn>(f00)(mgr, 1U);
    }
  }
  CL_GLOBAL_VAR(uint32_t, g_VorbisFlag_01c734b8, 0x01c734b8) = 0U;
  return 1U;
}

// 0x0056fdd0 FUN_0056fdd0 (CL_VorbisMgr_Call10_0056fdd0)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_VorbisMgr_Call10_0056fdd0(void) {
  const uint32_t mgr_h = CL_GLOBAL_VAR(uint32_t, g_VorbisFlag_01c734b8, 0x01c734b8);
  if (mgr_h == 0U) {
    return 0U;
  }
  void* mgr = cl_ptr32_decode<void>(mgr_h);
  uintptr_t vt = 0U;
  std::memcpy(&vt, mgr, sizeof(uintptr_t));
  if (vt != 0U) {
    uintptr_t fn_addr = 0U;
    std::memcpy(&fn_addr, reinterpret_cast<const uintptr_t*>(vt) + 4U, sizeof(uintptr_t));
    using Fn = uint32_t (CL_CDECL*)(void*);
    if (fn_addr != 0U) {
      return reinterpret_cast<Fn>(fn_addr)(mgr);
    }
  }
  return 0U;
}

// 0x005259a5 FUN_005259a5 (CL_Png_SetReadFn_005259a5)
// D3DX original in exe
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Png_SetReadFn_005259a5(
    void* png_ptr_v, uint32_t io_ptr, uint32_t read_fn) {
  uint8_t* png_ptr = static_cast<uint8_t*>(png_ptr_v);
  std::memcpy(png_ptr + 0x54U, &io_ptr, 4U);
  std::memcpy(png_ptr + 0x50U, &read_fn, 4U);
  uint32_t write_fn = 0U;
  std::memcpy(&write_fn, png_ptr + 0x4cU, 4U);
  if (write_fn != 0U) {
    const uint32_t zero = 0U;
    std::memcpy(png_ptr + 0x4cU, &zero, 4U);
    CL_Png_Warning_00523633(png_ptr_v, "It's an error to set both read_data_fn and write_data_fn in the ");
    CL_Png_Warning_00523633(png_ptr_v, "same structure.  Resetting write_data_fn to NULL.");
  }
  const uint32_t zero = 0U;
  std::memcpy(png_ptr + 0x120U, &zero, 4U);
}

// 0x005570e0 FUN_005570e0 (CL_DSBuf_Stop_005570e0)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_DSBuf_Stop_005570e0(void* self_v) {
  uint32_t* self = static_cast<uint32_t*>(self_v);
  void* buf = cl_ptr32_decode<void>(self[3]);
  if (buf == nullptr) { // 0x5570e6: test %eax,%eax; jne 0x5570ee
    return 0U;
  }
  uintptr_t vt = 0U;
  std::memcpy(&vt, buf, sizeof(uintptr_t));
  if (vt != 0U) {
    uintptr_t fn_addr = 0U;
    std::memcpy(&fn_addr, reinterpret_cast<const uintptr_t*>(vt) + 18U, sizeof(uintptr_t));
    using StopFn = uint32_t (CL_STDCALL*)(void*);
    if (fn_addr != 0U) {
      reinterpret_cast<StopFn>(fn_addr)(buf);
    }
  }
  self[6] = 4U;
  return 1U;
}

// 0x00566af0 FUN_00566af0 (CL_Vorbis_FloorScale_00566af0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Vorbis_FloorScale_00566af0(
    float val, uint32_t a, uint32_t b, float* out_f, uint32_t* out_zero) {
  const uint32_t mask = static_cast<uint32_t>((static_cast<int32_t>(b) < static_cast<int32_t>(a)) ? 0U : ~0U);
  const int32_t diff = static_cast<int32_t>(a - b);
  const int32_t abs_diff = (diff < 0) ? -diff : diff;
  const int32_t d = 0x1f - abs_diff;
  const uint32_t d_clamped = (d < 0) ? 0U : static_cast<uint32_t>(d);
  const float* t0 = CL_GLOBAL_PTR(float, g_VorbisFlrTbl0_0062dd30, 0x0062dd30);
  const float* t1 = CL_GLOBAL_PTR(float, g_VorbisFlrTbl1_0062e130, 0x0062e130);
  const uint32_t idx0 = (~mask & a) | (mask & b);
  *out_f = static_cast<float>((static_cast<double>(t1[d_clamped]) + 1.0) *
                              static_cast<double>(t0[idx0]) * static_cast<double>(val));
  *out_zero = 0U;
}

// 0x0052033c FUN_0052033c (CL_D3DX_Font_EndGdi_0052033c)
// D3DX original in exe
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_D3DX_Font_EndGdi_0052033c(void* self_v) {
  uint8_t* self = static_cast<uint8_t*>(self_v);
  uint32_t hdc_h = 0U, hobj_h = 0U;
  std::memcpy(&hdc_h, self + 0x6cU, 4U);
  std::memcpy(&hobj_h, self + 0xa8U, 4U);
  if ((hdc_h != 0U) && (hobj_h != 0U)) {
    const uint32_t zero = 0U;
    std::memcpy(self + 0xa8U, &zero, 4U);
  }
  return 0U;
}

// 0x0052b5f2 FUN_0052b5f2 (CL_D3DX_Mat4_IdentityMMX_0052b5f2)
// D3DX original in exe
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_D3DX_Mat4_IdentityMMX_0052b5f2(float* out) {
  std::memset(out, 0, 16U * sizeof(float));
  out[0] = 1.0f;
  out[5] = 1.0f;
  out[10] = 1.0f;
  out[15] = 1.0f;
}

// 0x00557a40 FUN_00557a40 (CL_DS3D_SetOrientation_00557a40)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_DS3D_SetOrientation_00557a40(void* self_v, const uint32_t* vecs) {
  const uint32_t* self = static_cast<const uint32_t*>(self_v);
  void* lsn = cl_ptr32_decode<void>(self[4]);
  if (lsn == nullptr) { // 0x557a46: test %eax,%eax; jne 0x557a50
    return 0U;
  }
  uintptr_t vt = 0U;
  std::memcpy(&vt, lsn, sizeof(uintptr_t));
  if (vt != 0U) {
    using SetVecFn = uint32_t (CL_STDCALL*)(void*, uint32_t, uint32_t, uint32_t, uint32_t);
    uintptr_t f50 = 0U, f4c = 0U;
    std::memcpy(&f50, reinterpret_cast<const uintptr_t*>(vt) + 20U, sizeof(uintptr_t));
    std::memcpy(&f4c, reinterpret_cast<const uintptr_t*>(vt) + 19U, sizeof(uintptr_t));
    if (f50 != 0U) {
      reinterpret_cast<SetVecFn>(f50)(lsn, vecs[4], vecs[5], vecs[6], 1U);
    }
    if (f4c != 0U) {
      reinterpret_cast<SetVecFn>(f4c)(lsn, vecs[0], vecs[1], vecs[2], 0U);
    }
  }
  return 1U;
}

// 0x00557a90 FUN_00557a90 (CL_DS3D_SetDistances_00557a90)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_DS3D_SetDistances_00557a90(
    void* self_v, uint32_t max_dist, uint32_t min_dist) {
  const uint32_t* self = static_cast<const uint32_t*>(self_v);
  void* lsn = cl_ptr32_decode<void>(self[4]);
  if (lsn == nullptr) { // 0x557a96: test %eax,%eax; jne 0x557aa0
    return 0U;
  }
  uintptr_t vt = 0U;
  std::memcpy(&vt, lsn, sizeof(uintptr_t));
  if (vt != 0U) {
    using SetDistFn = uint32_t (CL_STDCALL*)(void*, uint32_t, uint32_t);
    uintptr_t f44 = 0U, f40 = 0U;
    std::memcpy(&f44, reinterpret_cast<const uintptr_t*>(vt) + 17U, sizeof(uintptr_t));
    std::memcpy(&f40, reinterpret_cast<const uintptr_t*>(vt) + 16U, sizeof(uintptr_t));
    if (f44 != 0U) {
      reinterpret_cast<SetDistFn>(f44)(lsn, max_dist, 1U);
    }
    if (f40 != 0U) {
      reinterpret_cast<SetDistFn>(f40)(lsn, min_dist, 0U);
    }
  }
  return 1U;
}

// 0x00563030 FUN_00563030 (CL_OggPack_ReadBytes_00563030)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_OggPack_ReadBytes_00563030(
    int32_t* b, uint8_t* dst, int32_t count) {
  while (count != 0) {
    *dst = static_cast<uint8_t>(CL_OggPack_Read_00567840(b, 8));
    ++dst;
    --count;
  }
}

// ============================================================================
// Batch 108 (high batch 4): 28 DirectShow/BaseClasses functions in 0x0057xxxx
// ============================================================================

// 0x005741a0 FUN_005741a0 (CL_DShow_UnknownAddRef_005741a0)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_STDCALL CL_DShow_UnknownAddRef_005741a0(void* self_v) {
  const uint8_t* p = static_cast<const uint8_t*>(self_v) - 8;
  uint32_t unk_h = 0U;
  std::memcpy(&unk_h, p, 4U);
  void* unk = cl_ptr32_decode<void>(unk_h);
  uintptr_t vt = 0U;
  std::memcpy(&vt, unk, sizeof(uintptr_t));
  uintptr_t fn_addr = 0U;
  std::memcpy(&fn_addr, reinterpret_cast<const uintptr_t*>(vt) + 1U, sizeof(uintptr_t));
  using AddRefFn = uint32_t (CL_STDCALL*)(void*);
  return reinterpret_cast<AddRefFn>(fn_addr)(unk);
}

// 0x005741b0 FUN_005741b0 (CL_DShow_UnknownRelease_005741b0)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_STDCALL CL_DShow_UnknownRelease_005741b0(void* self_v) {
  const uint8_t* p = static_cast<const uint8_t*>(self_v) - 8;
  uint32_t unk_h = 0U;
  std::memcpy(&unk_h, p, 4U);
  void* unk = cl_ptr32_decode<void>(unk_h);
  uintptr_t vt = 0U;
  std::memcpy(&vt, unk, sizeof(uintptr_t));
  uintptr_t fn_addr = 0U;
  std::memcpy(&fn_addr, reinterpret_cast<const uintptr_t*>(vt) + 2U, sizeof(uintptr_t));
  using RelFn = uint32_t (CL_STDCALL*)(void*);
  return reinterpret_cast<RelFn>(fn_addr)(unk);
}

// 0x005741c0 FUN_005741c0 (CL_DShow_CreateFilterGraph_005741c0)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_DShow_CreateFilterGraph_005741c0(uint32_t* ppv_out) {
  *ppv_out = 0U;
  return 0x80004005U;
}

// 0x00578280 FUN_00578280 (CL_DShow_IncObjCount_00578280)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_DShow_IncObjCount_00578280(void) {
  int32_t& cnt = CL_GLOBAL_VAR(int32_t, g_DShowObjCount_01c734f4, 0x01c734f4);
  cnt = cnt + 1;
  return cnt;
}

// 0x0057b2c0 FUN_0057b2c0 (CL_DShow_TimeSetEvent_0057b2c0)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_DShow_TimeSetEvent_0057b2c0(
    uint32_t delay, uint32_t res, uint32_t cb, uint32_t user, uint32_t event) {
  (void)delay;
  (void)res;
  (void)cb;
  (void)user;
  (void)event;
  return 0U;
}

// 0x00570210 FUN_00570210 (CL_DShow_AutoLockDtor_00570210)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_DShow_AutoLockDtor_00570210(void* self_v) {
  (void)self_v;
}

// 0x005706d0 FUN_005706d0 (CL_DShow_SetVtbl_005706d0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_DShow_SetVtbl_005706d0(void* self_v) {
  uint32_t* self = static_cast<uint32_t*>(self_v);
  *self = cl_ptr32_encode(CL_GLOBAL_PTR(uint32_t, g_DShowVtbl_0059edc8, 0x0059edc8));
}

// 0x00571160 FUN_00571160 (CL_DShow_SetVtbl_00571160)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_DShow_SetVtbl_00571160(void* self_v) {
  uint32_t* self = static_cast<uint32_t*>(self_v);
  *self = cl_ptr32_encode(CL_GLOBAL_PTR(uint32_t, g_DShowVtbl_0059ee40, 0x0059ee40));
}

// 0x005717c0 FUN_005717c0 (CL_DShow_CritSecDtor_005717c0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_DShow_CritSecDtor_005717c0(void* self_v) {
  (void)self_v;
}

// 0x00575fa0 FUN_00575fa0 (CL_DShow_PinFlush_00575fa0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_DShow_PinFlush_00575fa0(void* self_v) {
  uint32_t* self = static_cast<uint32_t*>(self_v);
  uintptr_t vt = 0U;
  std::memcpy(&vt, self_v, sizeof(uintptr_t));
  if (vt != 0U) {
    uintptr_t fn_addr = 0U;
    std::memcpy(&fn_addr, reinterpret_cast<const uintptr_t*>(vt) + 14U, sizeof(uintptr_t));
    using FlushFn = void (CL_CDECL*)(void*, uint32_t, uint32_t*);
    if (fn_addr != 0U) {
      reinterpret_cast<FlushFn>(fn_addr)(self_v, self[0x27], self + 0x26);
    }
  }
}

// 0x0057b5b0 FUN_0057b5b0 (CL_MediaType_NotEquals_0057b5b0)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t CL_CDECL CL_MediaType_NotEquals_0057b5b0(
    const uint32_t* self, const uint32_t* other) {
  return (CL_MediaType_Equals_0057b540(self, other) == 0U) ? 1U : 0U;
}

// 0x00575070 FUN_00575070 (CL_DShow_EnumPinsDtor_00575070)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_DShow_EnumPinsDtor_00575070(void* self_v) {
  uint32_t* self = static_cast<uint32_t*>(self_v);
  self[0] = cl_ptr32_encode(CL_GLOBAL_PTR(uint32_t, g_DShowVtbl_0059f2dc, 0x0059f2dc));
  uint8_t* flt = cl_ptr32_decode<uint8_t>(self[2]);
  void* unk = flt + 0x0cU;
  uintptr_t vt = 0U;
  std::memcpy(&vt, unk, sizeof(uintptr_t));
  uintptr_t fn_addr = 0U;
  std::memcpy(&fn_addr, reinterpret_cast<const uintptr_t*>(vt) + 2U, sizeof(uintptr_t));
  using RelFn = uint32_t (CL_STDCALL*)(void*);
  reinterpret_cast<RelFn>(fn_addr)(unk);
}

// 0x00575a40 FUN_00575a40 (CL_DShow_CheckDirection_00575a40)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_DShow_CheckDirection_00575a40(void* self_v, void* pin_v) {
  const uint8_t* self = static_cast<const uint8_t*>(self_v);
  int32_t dir = 0;
  uintptr_t vt = 0U;
  std::memcpy(&vt, pin_v, sizeof(uintptr_t));
  uintptr_t fn_addr = 0U;
  std::memcpy(&fn_addr, reinterpret_cast<const uintptr_t*>(vt) + 9U, sizeof(uintptr_t));
  using QueryDirFn = uint32_t (CL_STDCALL*)(void*, int32_t*);
  reinterpret_cast<QueryDirFn>(fn_addr)(pin_v, &dir);
  int32_t my_dir = 0;
  std::memcpy(&my_dir, self + 0x1cU, 4U);
  return (dir == my_dir) ? 0x80040208U : 0U;
}

// 0x005782d0 FUN_005782d0 (CL_DShow_EnsureOleAut32_005782d0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_DShow_EnsureOleAut32_005782d0(void) {
  uint32_t& mod = CL_GLOBAL_VAR(uint32_t, g_OleAut32Mod_01c734f0, 0x01c734f0);
  if (mod == 0U) {
    mod = 0U;
  }
}

// 0x00575440 FUN_00575440 (CL_DShow_EnumReset_00575440)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_STDCALL CL_DShow_EnumReset_00575440(void* self_v) {
  uint32_t* self = static_cast<uint32_t*>(self_v);
  self[1] = 0U;
  void* owner = cl_ptr32_decode<void>(self[2]);
  uint32_t ver = 0U;
  uintptr_t vt = 0U;
  std::memcpy(&vt, owner, sizeof(uintptr_t));
  uintptr_t fn_addr = 0U;
  std::memcpy(&fn_addr, reinterpret_cast<const uintptr_t*>(vt) + 4U, sizeof(uintptr_t));
  using VerFn = uint32_t (CL_CDECL*)(void*);
  ver = reinterpret_cast<VerFn>(fn_addr)(owner);
  self[3] = ver;
  return 0U;
}

// 0x00579860 FUN_00579860 (CL_DShow_SetRefTime_00579860)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_DShow_SetRefTime_00579860(void* self_v, uint32_t val) {
  uint8_t* self = static_cast<uint8_t*>(self_v);
  std::memcpy(self + 0xb0U, &val, 4U);
}

// 0x00579e90 FUN_00579e90 (CL_DShow_UpdateElapsed_00579e90)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_DShow_UpdateElapsed_00579e90(void* self_v) {
  uint8_t* self = static_cast<uint8_t*>(self_v);
  uint32_t prev = 0U;
  std::memcpy(&prev, self + 0x158U, 4U);
  const uint32_t elapsed = cl_plat_get_ticks_ms() - prev;
  std::memcpy(self + 0x158U, &elapsed, 4U);
  return 0U;
}

// 0x0057ab70 FUN_0057ab70 (CL_DShow_EventCtor_0057ab70)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_DShow_EventCtor_0057ab70(void* self_v, int32_t manual_reset) {
  (void)manual_reset;
  uint32_t* self = static_cast<uint32_t*>(self_v);
  *self = 0U;
}

// 0x0057ab90 FUN_0057ab90 (CL_DShow_EventDtor_0057ab90)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_DShow_EventDtor_0057ab90(void* self_v) {
  uint32_t* self = static_cast<uint32_t*>(self_v);
  if (*self != 0U) {
    cl_plat_close_handle(cl_ptr32_decode<void>(*self));
  }
}

// 0x00571ab0 FUN_00571ab0 (CL_MovieObj_Stop_00571ab0)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_MovieObj_Stop_00571ab0(void* self_v) {
  uint8_t* self = static_cast<uint8_t*>(self_v);
  self[0x160] = 0U;
  uint32_t p08_h = 0U;
  std::memcpy(&p08_h, self + 8U, 4U);
  void* p08 = cl_ptr32_decode<void>(p08_h);
  if (p08 != nullptr) { // 0x571aba: test %ecx,%ecx; je 0x571ac3
    uintptr_t vt = 0U;
    std::memcpy(&vt, p08, sizeof(uintptr_t));
    if (vt != 0U) {
      uintptr_t fn_addr = 0U;
      std::memcpy(&fn_addr, reinterpret_cast<const uintptr_t*>(vt) + 9U, sizeof(uintptr_t));
      using Fn = void (CL_STDCALL*)(void*);
      if (fn_addr != 0U) {
        reinterpret_cast<Fn>(fn_addr)(p08);
      }
    }
  }
  return 1U;
}

// 0x00571ad0 FUN_00571ad0 (CL_MovieObj_Pause_00571ad0)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_MovieObj_Pause_00571ad0(void* self_v) {
  uint8_t* self = static_cast<uint8_t*>(self_v);
  self[0x160] = 0U;
  uint32_t p08_h = 0U;
  std::memcpy(&p08_h, self + 8U, 4U);
  void* p08 = cl_ptr32_decode<void>(p08_h);
  if (p08 != nullptr) { // 0x571ada: test %ecx,%ecx; je 0x571ae3
    uintptr_t vt = 0U;
    std::memcpy(&vt, p08, sizeof(uintptr_t));
    if (vt != 0U) {
      uintptr_t fn_addr = 0U;
      std::memcpy(&fn_addr, reinterpret_cast<const uintptr_t*>(vt) + 8U, sizeof(uintptr_t));
      using Fn = void (CL_STDCALL*)(void*);
      if (fn_addr != 0U) {
        reinterpret_cast<Fn>(fn_addr)(p08);
      }
    }
  }
  return 1U;
}

// 0x00574d60 FUN_00574d60 (CL_DShow_EnumMediaTypesRelease_00574d60)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_STDCALL CL_DShow_EnumMediaTypesRelease_00574d60(void* self_v) {
  int32_t* self = static_cast<int32_t*>(self_v);
  self[5] = self[5] - 1;
  const int32_t ref = self[5];
  if ((ref == 0) && (self_v != nullptr)) { // 0x574d76: test %esi,%esi; je 0x574d83
    uintptr_t vt = 0U;
    std::memcpy(&vt, self_v, sizeof(uintptr_t));
    if (vt != 0U) {
      uintptr_t fn_addr = 0U;
      std::memcpy(&fn_addr, reinterpret_cast<const uintptr_t*>(vt) + 7U, sizeof(uintptr_t));
      using DtorFn = void (CL_CDECL*)(void*, uint32_t);
      if (fn_addr != 0U) {
        reinterpret_cast<DtorFn>(fn_addr)(self_v, 1U);
      }
    }
  }
  return ref;
}

// 0x00575110 FUN_00575110 (CL_DShow_EnumPinsRelease_00575110)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_STDCALL CL_DShow_EnumPinsRelease_00575110(void* self_v) {
  int32_t* self = static_cast<int32_t*>(self_v);
  self[4] = self[4] - 1;
  const int32_t ref = self[4];
  if ((ref == 0) && (self_v != nullptr)) { // 0x575126: test %esi,%esi; je 0x575133
    uintptr_t vt = 0U;
    std::memcpy(&vt, self_v, sizeof(uintptr_t));
    if (vt != 0U) {
      uintptr_t fn_addr = 0U;
      std::memcpy(&fn_addr, reinterpret_cast<const uintptr_t*>(vt) + 7U, sizeof(uintptr_t));
      using DtorFn = void (CL_CDECL*)(void*, uint32_t);
      if (fn_addr != 0U) {
        reinterpret_cast<DtorFn>(fn_addr)(self_v, 1U);
      }
    }
  }
  return ref;
}

// 0x00576780 FUN_00576780 (CL_DShow_InputPinBeginFlush_00576780)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_STDCALL CL_DShow_InputPinBeginFlush_00576780(void* self_v) {
  uint8_t* self = static_cast<uint8_t*>(self_v);
  self[0x95] = 1U;
  return 0U;
}

// 0x005783e0 FUN_005783e0 (CL_DShow_GetInterface_005783e0)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_DShow_GetInterface_005783e0(void* unk_v, uint32_t* ppv_out) {
  if (ppv_out == nullptr) { // 0x5783e4: test %ecx,%ecx; jne 0x5783f0
    return 0x80004003U;
  }
  *ppv_out = cl_ptr32_encode(unk_v);
  uintptr_t vt = 0U;
  std::memcpy(&vt, unk_v, sizeof(uintptr_t));
  if (vt != 0U) {
    uintptr_t fn_addr = 0U;
    std::memcpy(&fn_addr, reinterpret_cast<const uintptr_t*>(vt) + 1U, sizeof(uintptr_t));
    using AddRefFn = uint32_t (CL_STDCALL*)(void*);
    if (fn_addr != 0U) {
      reinterpret_cast<AddRefFn>(fn_addr)(unk_v);
    }
  }
  return 0U;
}

// 0x00579110 FUN_00579110 (CL_DShow_HasSample_00579110)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t CL_CDECL CL_DShow_HasSample_00579110(const void* self_v) {
  const uint8_t* self = static_cast<const uint8_t*>(self_v);
  int32_t v = 0;
  std::memcpy(&v, self + 0x6cU, 4U);
  return (v != 0) ? 1U : 0U;
}

// 0x00579720 FUN_00579720 (CL_DShow_CancelTimer_00579720)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_DShow_CancelTimer_00579720(void* self_v) {
  uint8_t* self = static_cast<uint8_t*>(self_v);
  uint32_t tid = 0U;
  std::memcpy(&tid, self + 0xc0U, 4U);
  if (tid != 0U) {
    const uint32_t zero = 0U;
    std::memcpy(self + 0xc0U, &zero, 4U);
  }
}

// 0x0057a060 FUN_0057a060 (CL_DShow_OnRenderStart_0057a060)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_DShow_OnRenderStart_0057a060(void* self_v) {
  uint32_t* self = static_cast<uint32_t*>(self_v);
  uintptr_t vt = 0U;
  std::memcpy(&vt, self_v, sizeof(uintptr_t));
  if (vt != 0U) {
    uintptr_t fn_addr = 0U;
    std::memcpy(&fn_addr, reinterpret_cast<const uintptr_t*>(vt) + 45U, sizeof(uintptr_t));
    using Fn = void (CL_CDECL*)(void*, uint32_t, uint32_t);
    if (fn_addr != 0U) {
      reinterpret_cast<Fn>(fn_addr)(self_v, self[0x54], self[0x55]);
    }
  }
  self[0x3f] = cl_plat_get_ticks_ms();
}

// ============================================================================
// Batch 109 (high batch 5): 28 functions in 0x0052xxxx..0x0057xxxx
// ============================================================================

// 0x00572c80 FUN_00572c80 (CL_DShow_ComPtrRelease_00572c80)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_DShow_ComPtrRelease_00572c80(void* self_v) {
  const uint32_t* self = static_cast<const uint32_t*>(self_v);
  void* obj = cl_ptr32_decode<void>(*self);
  if (obj != nullptr) { // 0x572c82: test %eax,%eax; je 0x572c8c
    uintptr_t vt = 0U;
    std::memcpy(&vt, obj, sizeof(uintptr_t));
    if (vt != 0U) {
      uintptr_t fn_addr = 0U;
      std::memcpy(&fn_addr, reinterpret_cast<const uintptr_t*>(vt) + 2U, sizeof(uintptr_t));
      using RelFn = uint32_t (CL_STDCALL*)(void*);
      if (fn_addr != 0U) {
        reinterpret_cast<RelFn>(fn_addr)(obj);
      }
    }
  }
}

// 0x00574fc0 FUN_00574fc0 (CL_DShow_EnumPinsReset_00574fc0)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_STDCALL CL_DShow_EnumPinsReset_00574fc0(void* self_v) {
  uint32_t* self = static_cast<uint32_t*>(self_v);
  void* flt = cl_ptr32_decode<void>(self[3]);
  uintptr_t vt = 0U;
  std::memcpy(&vt, flt, sizeof(uintptr_t));
  uintptr_t f14 = 0U, f18 = 0U;
  std::memcpy(&f14, reinterpret_cast<const uintptr_t*>(vt) + 5U, sizeof(uintptr_t));
  std::memcpy(&f18, reinterpret_cast<const uintptr_t*>(vt) + 6U, sizeof(uintptr_t));
  using GetU32Fn = uint32_t (CL_CDECL*)(void*);
  self[4] = reinterpret_cast<GetU32Fn>(f14)(flt);
  self[2] = reinterpret_cast<GetU32Fn>(f18)(flt);
  self[1] = 0U;
  return 0U;
}

// 0x005767b0 FUN_005767b0 (CL_DShow_InputPinEndFlush_005767b0)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_STDCALL CL_DShow_InputPinEndFlush_005767b0(void* self_v) {
  uint8_t* self = static_cast<uint8_t*>(self_v);
  self[0x95] = 0U;
  self[0x18] = 0U;
  return 0U;
}

// 0x00576f90 FUN_00576f90 (CL_DShow_FilterCheckConnect_00576f90)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_DShow_FilterCheckConnect_00576f90(void* self_v, void* pin_v) {
  const uint8_t* self = static_cast<const uint8_t*>(self_v);
  uint32_t flt_h = 0U;
  std::memcpy(&flt_h, self + 0xd8U, 4U);
  void* flt = cl_ptr32_decode<void>(flt_h);
  uintptr_t vt = 0U;
  std::memcpy(&vt, flt, sizeof(uintptr_t));
  uintptr_t fn_addr = 0U;
  std::memcpy(&fn_addr, reinterpret_cast<const uintptr_t*>(vt) + 18U, sizeof(uintptr_t));
  using Fn = int32_t (CL_CDECL*)(void*, int32_t, void*);
  int32_t hr = reinterpret_cast<Fn>(fn_addr)(flt, 0, pin_v);
  if (hr >= 0) {
    CL_DShow_CheckDirection_00575a40(self_v, pin_v);
  }
}

// 0x00576fe0 FUN_00576fe0 (CL_DShow_FilterCompleteConnect_00576fe0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_DShow_FilterCompleteConnect_00576fe0(void* self_v, void* pin_v) {
  const uint8_t* self = static_cast<const uint8_t*>(self_v);
  uint32_t flt_h = 0U;
  std::memcpy(&flt_h, self + 0xd8U, 4U);
  void* flt = cl_ptr32_decode<void>(flt_h);
  uintptr_t vt = 0U;
  std::memcpy(&vt, flt, sizeof(uintptr_t));
  uintptr_t fn_addr = 0U;
  std::memcpy(&fn_addr, reinterpret_cast<const uintptr_t*>(vt) + 20U, sizeof(uintptr_t));
  using Fn = int32_t (CL_CDECL*)(void*, int32_t, void*);
  int32_t hr = reinterpret_cast<Fn>(fn_addr)(flt, 0, pin_v);
  if (hr >= 0) {
    CL_RetZero_00578ef0();
  }
}

// 0x00577550 FUN_00577550 (CL_DShow_OutPinCompleteConnect_00577550)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_DShow_OutPinCompleteConnect_00577550(void* self_v, void* pin_v) {
  const uint8_t* self = static_cast<const uint8_t*>(self_v);
  uint32_t flt_h = 0U;
  std::memcpy(&flt_h, self + 0xa0U, 4U);
  void* flt = cl_ptr32_decode<void>(flt_h);
  uintptr_t vt = 0U;
  std::memcpy(&vt, flt, sizeof(uintptr_t));
  uintptr_t fn_addr = 0U;
  std::memcpy(&fn_addr, reinterpret_cast<const uintptr_t*>(vt) + 20U, sizeof(uintptr_t));
  using Fn = int32_t (CL_CDECL*)(void*, int32_t, void*);
  int32_t hr = reinterpret_cast<Fn>(fn_addr)(flt, 1, pin_v);
  if (hr >= 0) {
    CL_DShow_PinFlush_00575fa0(self_v);
  }
}

// 0x005782a0 FUN_005782a0 (CL_DShow_DecObjCount_005782a0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_DShow_DecObjCount_005782a0(void) {
  int32_t& cnt = CL_GLOBAL_VAR(int32_t, g_DShowObjCount_01c734f4, 0x01c734f4);
  cnt = cnt - 1;
  if ((cnt == 0) && (CL_GLOBAL_VAR(uint32_t, g_OleAut32Mod_01c734f0, 0x01c734f0) != 0U)) {
    CL_GLOBAL_VAR(uint32_t, g_OleAut32Mod_01c734f0, 0x01c734f0) = 0U;
  }
}

// 0x00579bf0 FUN_00579bf0 (CL_DShow_RendPinCompleteConnect_00579bf0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_DShow_RendPinCompleteConnect_00579bf0(void* self_v, void* pin_v) {
  const uint8_t* self = static_cast<const uint8_t*>(self_v);
  uint32_t flt_h = 0U;
  std::memcpy(&flt_h, self + 0xd8U, 4U);
  void* flt = cl_ptr32_decode<void>(flt_h);
  uintptr_t vt = 0U;
  std::memcpy(&vt, flt, sizeof(uintptr_t));
  uintptr_t fn_addr = 0U;
  std::memcpy(&fn_addr, reinterpret_cast<const uintptr_t*>(vt) + 37U, sizeof(uintptr_t));
  using Fn = int32_t (CL_CDECL*)(void*, void*);
  int32_t hr = reinterpret_cast<Fn>(fn_addr)(flt, pin_v);
  if (hr >= 0) {
    CL_RetZero_00578ef0();
  }
}

// 0x00579ff0 FUN_00579ff0 (CL_DShow_ThrottleSleep_00579ff0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_DShow_ThrottleSleep_00579ff0(const void* self_v) {
  const uint8_t* self = static_cast<const uint8_t*>(self_v);
  int32_t wait_100ns = 0;
  std::memcpy(&wait_100ns, self + 0xf0U, 4U);
  (void)wait_100ns;
}

// 0x0057a770 FUN_0057a770 (CL_DShow_GetFramesDropped_0057a770)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_STDCALL CL_DShow_GetFramesDropped_0057a770(void* self_v, uint32_t* out_v) {
  if (out_v == nullptr) { // 0x57a775: test %ebx,%ebx; jne 0x57a782
    return 0x80004003U;
  }
  const uint8_t* self = static_cast<const uint8_t*>(self_v);
  std::memcpy(out_v, self + 0x40U, 4U);
  return 0U;
}

// 0x0057a7b0 FUN_0057a7b0 (CL_DShow_GetFramesDrawn_0057a7b0)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_STDCALL CL_DShow_GetFramesDrawn_0057a7b0(void* self_v, uint32_t* out_v) {
  if (out_v == nullptr) { // 0x57a7b5: test %ebx,%ebx; jne 0x57a7c2
    return 0x80004003U;
  }
  const uint8_t* self = static_cast<const uint8_t*>(self_v);
  std::memcpy(out_v, self + 0x44U, 4U);
  return 0U;
}

// 0x0057b810 FUN_0057b810 (CL_DShow_ComPtrRelease2_0057b810)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_DShow_ComPtrRelease2_0057b810(void* self_v) {
  const uint32_t* self = static_cast<const uint32_t*>(self_v);
  void* obj = cl_ptr32_decode<void>(*self);
  if (obj != nullptr) { // 0x57b812: test %eax,%eax; je 0x57b81c
    uintptr_t vt = 0U;
    std::memcpy(&vt, obj, sizeof(uintptr_t));
    if (vt != 0U) {
      uintptr_t fn_addr = 0U;
      std::memcpy(&fn_addr, reinterpret_cast<const uintptr_t*>(vt) + 2U, sizeof(uintptr_t));
      using RelFn = uint32_t (CL_STDCALL*)(void*);
      if (fn_addr != 0U) {
        reinterpret_cast<RelFn>(fn_addr)(obj);
      }
    }
  }
}

// 0x005201d7 FUN_005201d7 (CL_D3DX_Font_End_005201d7)
// D3DX original in exe
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_D3DX_Font_End_005201d7(void* self_v) {
  uint8_t* self = static_cast<uint8_t*>(self_v);
  uint32_t active = 0U;
  std::memcpy(&active, self + 0x60U, 4U);
  if (active == 0U) {
    return 0x8876086cU;
  }
  uint32_t dev_h = 0U, sb = 0U, spr_h = 0U;
  std::memcpy(&dev_h, self + 4U, 4U);
  std::memcpy(&sb, self + 100U, 4U);
  std::memcpy(&spr_h, self + 0x0cU, 4U);
  void* dev = cl_ptr32_decode<void>(dev_h);
  uintptr_t vt_dev = 0U;
  std::memcpy(&vt_dev, dev, sizeof(uintptr_t));
  uintptr_t fn_apply = 0U;
  std::memcpy(&fn_apply, reinterpret_cast<const uintptr_t*>(vt_dev) + 54U, sizeof(uintptr_t));
  using ApplyFn = uint32_t (CL_STDCALL*)(void*, uint32_t);
  reinterpret_cast<ApplyFn>(fn_apply)(dev, sb);
  void* spr = cl_ptr32_decode<void>(spr_h);
  uintptr_t vt_spr = 0U;
  std::memcpy(&vt_spr, spr, sizeof(uintptr_t));
  uintptr_t fn_end = 0U;
  std::memcpy(&fn_end, reinterpret_cast<const uintptr_t*>(vt_spr) + 7U, sizeof(uintptr_t));
  using EndFn = uint32_t (CL_STDCALL*)(void*);
  reinterpret_cast<EndFn>(fn_end)(spr);
  const uint32_t zero = 0U;
  std::memcpy(self + 0x60U, &zero, 4U);
  return 0U;
}

// 0x00575fc0 FUN_00575fc0 (CL_DShow_OutPinCheckConnect_00575fc0)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_DShow_OutPinCheckConnect_00575fc0(void* self_v, void* pin_v) {
  uint8_t* self = static_cast<uint8_t*>(self_v);
  uint32_t hr = CL_DShow_CheckDirection_00575a40(self_v, pin_v);
  if (static_cast<int32_t>(hr) >= 0) {
    uintptr_t vt = 0U;
    std::memcpy(&vt, pin_v, sizeof(uintptr_t));
    if (vt != 0U) {
      uintptr_t fn_addr = 0U;
      std::memcpy(&fn_addr, reinterpret_cast<const uintptr_t*>(vt), sizeof(uintptr_t));
      using QiFn = uint32_t (CL_STDCALL*)(void*, const uint32_t*, void*);
      if (fn_addr != 0U) {
        hr = reinterpret_cast<QiFn>(fn_addr)(
            pin_v, CL_GLOBAL_PTR(uint32_t, g_DShowGuid_0059ef0c, 0x0059ef0c), self + 0x9cU);
      }
    }
    if (static_cast<int32_t>(hr) >= 0) {
      hr = 0U;
    }
  }
  return hr;
}

// 0x00578de0 FUN_00578de0 (CL_DShow_RendEndOfStream_00578de0)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_DShow_RendEndOfStream_00578de0(void* self_v) {
  uint32_t* self = static_cast<uint32_t*>(self_v);
  if (self[5] != 0U) {
    self[0x1c] = 1U;
    if ((self[0x1b] == 0U) && (self[0x19] != 0U)) {
      uintptr_t vt = 0U;
      std::memcpy(&vt, self_v, sizeof(uintptr_t));
      if (vt != 0U) {
        uintptr_t fn_addr = 0U;
        std::memcpy(&fn_addr, reinterpret_cast<const uintptr_t*>(vt) + 24U, sizeof(uintptr_t));
        using Fn = void (CL_CDECL*)(void*);
        if (fn_addr != 0U) {
          reinterpret_cast<Fn>(fn_addr)(self_v);
        }
      }
    }
  }
  return 0U;
}

// 0x00572af0 FUN_00572af0 (CL_MovieCtrl_Run_00572af0)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t CL_CDECL CL_MovieCtrl_Run_00572af0(void* self_v) {
  const uint8_t* self = static_cast<const uint8_t*>(self_v);
  uint32_t mc_h = 0U;
  std::memcpy(&mc_h, self + 0x128U, 4U);
  void* mc = cl_ptr32_decode<void>(mc_h);
  if (mc == nullptr) { // 0x572af6: test %eax,%eax; jne 0x572afd
    return 0U;
  }
  uintptr_t vt = 0U;
  std::memcpy(&vt, mc, sizeof(uintptr_t));
  if (vt != 0U) {
    uintptr_t fn_addr = 0U;
    std::memcpy(&fn_addr, reinterpret_cast<const uintptr_t*>(vt) + 7U, sizeof(uintptr_t));
    using Fn = int32_t (CL_STDCALL*)(void*);
    if (fn_addr != 0U) {
      return (reinterpret_cast<Fn>(fn_addr)(mc) >= 0) ? 1U : 0U;
    }
  }
  return 0U;
}

// 0x00572b10 FUN_00572b10 (CL_MovieCtrl_Pause_00572b10)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t CL_CDECL CL_MovieCtrl_Pause_00572b10(void* self_v) {
  const uint8_t* self = static_cast<const uint8_t*>(self_v);
  uint32_t mc_h = 0U;
  std::memcpy(&mc_h, self + 0x128U, 4U);
  void* mc = cl_ptr32_decode<void>(mc_h);
  if (mc == nullptr) { // 0x572b16: test %eax,%eax; jne 0x572b1d
    return 0U;
  }
  uintptr_t vt = 0U;
  std::memcpy(&vt, mc, sizeof(uintptr_t));
  if (vt != 0U) {
    uintptr_t fn_addr = 0U;
    std::memcpy(&fn_addr, reinterpret_cast<const uintptr_t*>(vt) + 8U, sizeof(uintptr_t));
    using Fn = int32_t (CL_STDCALL*)(void*);
    if (fn_addr != 0U) {
      return (reinterpret_cast<Fn>(fn_addr)(mc) >= 0) ? 1U : 0U;
    }
  }
  return 0U;
}

// 0x00572b30 FUN_00572b30 (CL_MovieCtrl_Stop_00572b30)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t CL_CDECL CL_MovieCtrl_Stop_00572b30(void* self_v) {
  const uint8_t* self = static_cast<const uint8_t*>(self_v);
  uint32_t mc_h = 0U;
  std::memcpy(&mc_h, self + 0x128U, 4U);
  void* mc = cl_ptr32_decode<void>(mc_h);
  if (mc == nullptr) { // 0x572b36: test %eax,%eax; jne 0x572b3d
    return 0U;
  }
  uintptr_t vt = 0U;
  std::memcpy(&vt, mc, sizeof(uintptr_t));
  if (vt != 0U) {
    uintptr_t fn_addr = 0U;
    std::memcpy(&fn_addr, reinterpret_cast<const uintptr_t*>(vt) + 9U, sizeof(uintptr_t));
    using Fn = int32_t (CL_STDCALL*)(void*);
    if (fn_addr != 0U) {
      return (reinterpret_cast<Fn>(fn_addr)(mc) >= 0) ? 1U : 0U;
    }
  }
  return 0U;
}

// 0x00578220 FUN_00578220 (CL_DShow_SetAllocator_00578220)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_DShow_SetAllocator_00578220(void* self_v, void* alloc_v) {
  uint8_t* self = static_cast<uint8_t*>(self_v);
  uintptr_t vt = 0U;
  std::memcpy(&vt, alloc_v, sizeof(uintptr_t));
  uintptr_t fn_addr = 0U;
  std::memcpy(&fn_addr, reinterpret_cast<const uintptr_t*>(vt) + 1U, sizeof(uintptr_t));
  using AddRefFn = uint32_t (CL_STDCALL*)(void*);
  reinterpret_cast<AddRefFn>(fn_addr)(alloc_v);
  uint32_t old_h = 0U;
  std::memcpy(&old_h, self + 0x98U, 4U);
  void* old_p = cl_ptr32_decode<void>(old_h);
  if (old_p != nullptr) { // 0x578234: test %eax,%eax; je 0x57823e
    uintptr_t vt = 0U;
    std::memcpy(&vt, old_p, sizeof(uintptr_t));
    if (vt != 0U) {
      uintptr_t fn_addr = 0U;
      std::memcpy(&fn_addr, reinterpret_cast<const uintptr_t*>(vt) + 2U, sizeof(uintptr_t));
      using RelFn = uint32_t (CL_STDCALL*)(void*);
      if (fn_addr != 0U) {
        reinterpret_cast<RelFn>(fn_addr)(old_p);
      }
    }
  }
  const uint32_t new_h = cl_ptr32_encode(alloc_v);
  std::memcpy(self + 0x98U, &new_h, 4U);
}

// 0x005782f0 FUN_005782f0 (CL_DShow_CUnknownCtor_005782f0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_DShow_CUnknownCtor_005782f0(
    void* self_v, const char* name, void* outer_v) {
  (void)name;
  uint32_t* self = static_cast<uint32_t*>(self_v);
  self[0] = cl_ptr32_encode(CL_GLOBAL_PTR(uint32_t, g_DShowVtbl_0059f5f4, 0x0059f5f4));
  CL_DShow_IncObjCount_00578280();
  self[1] = cl_ptr32_encode((outer_v != nullptr) ? outer_v : self_v); // 0x57830d: test %eax,%eax; jne 0x578313
  self[2] = 0U;
}

// 0x00579000 FUN_00579000 (CL_DShow_CancelNotification_00579000)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t CL_CDECL CL_DShow_CancelNotification_00579000(void* self_v) {
  uint8_t* self = static_cast<uint8_t*>(self_v);
  uint32_t cookie = 0U;
  std::memcpy(&cookie, self + 0x68U, 4U);
  if (cookie != 0U) {
    uint32_t clk_h = 0U;
    std::memcpy(&clk_h, self + 0x18U, 4U);
    void* clk = cl_ptr32_decode<void>(clk_h);
    if (clk != nullptr) { // 0x579007: test %edi,%edi; je 0x57901c
      uintptr_t vt = 0U;
      std::memcpy(&vt, clk, sizeof(uintptr_t));
      if (vt != 0U) {
        uintptr_t fn_addr = 0U;
        std::memcpy(&fn_addr, reinterpret_cast<const uintptr_t*>(vt) + 6U, sizeof(uintptr_t));
        using UnadvFn = uint32_t (CL_STDCALL*)(void*, uint32_t);
        if (fn_addr != 0U) {
          reinterpret_cast<UnadvFn>(fn_addr)(clk, cookie);
        }
      }
    }
    CL_DShowObj_ClearField68_00578ff0(self_v);
  }
  return (cookie == 0U) ? 1U : 0U;
}

// 0x005796e0 FUN_005796e0 (CL_DShow_ResetTiming_005796e0)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_DShow_ResetTiming_005796e0(void* self_v) {
  uint8_t* self = static_cast<uint8_t*>(self_v);
  CL_DShow_CancelTimer_00579720(self_v);
  const uint32_t zero = 0U;
  std::memcpy(self + 0xb8U, &zero, 4U);
  std::memcpy(self + 0x70U, &zero, 4U);
  std::memcpy(self + 0x74U, &zero, 4U);
  std::memcpy(self + 0xbcU, &zero, 4U);
  return 0U;
}

// 0x0057c760 FUN_0057c760 (CL_DShow_ResetStats_0057c760)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_DShow_ResetStats_0057c760(void* self_v) {
  uint8_t* self = static_cast<uint8_t*>(self_v);
  const uint32_t zero = 0U;
  const uint32_t one = 1U;
  std::memcpy(self + 0x38U, &zero, 4U);
  std::memcpy(self + 0x40U, &zero, 4U);
  std::memcpy(self + 0x3cU, &zero, 4U);
  std::memcpy(self + 0x44U, &zero, 4U);
  std::memcpy(self + 0x48U, &one, 4U);
  return 0U;
}

// 0x0056fc10 FUN_0056fc10 (CL_Vorbis_Pow2Neg_0056fc10)
// @verified: emu_ab
// @vita: yes
extern "C" float CL_CDECL CL_Vorbis_Pow2Neg_0056fc10(float x) {
  const int32_t idx = static_cast<int32_t>(std::floor(x * -8.0f - 0.5f + 0.5f));
  if (idx < 0) {
    return 1.0f;
  }
  if (idx < 0x460) {
    const float* lo = CL_GLOBAL_PTR(float, g_VorbisPowLo_0062eb44, 0x0062eb44);
    const float* hi = CL_GLOBAL_PTR(float, g_VorbisPowHi_0062eab8, 0x0062eab8);
    return lo[idx & 0x1f] * hi[idx >> 5];
  }
  return 0.0f;
}

// 0x00574f50 FUN_00574f50 (CL_DShow_EnumPinsSkip_00574f50)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_STDCALL CL_DShow_EnumPinsSkip_00574f50(void* self_v, uint32_t count) {
  uint32_t* self = static_cast<uint32_t*>(self_v);
  void* flt = cl_ptr32_decode<void>(self[3]);
  uintptr_t vt = 0U;
  std::memcpy(&vt, flt, sizeof(uintptr_t));
  uintptr_t f14 = 0U;
  std::memcpy(&f14, reinterpret_cast<const uintptr_t*>(vt) + 5U, sizeof(uintptr_t));
  using GetVerFn = uint32_t (CL_CDECL*)(void*);
  uint32_t ver = reinterpret_cast<GetVerFn>(f14)(flt);
  if (ver != self[4]) {
    return 0x80040203U;
  }
  if ((self[2] - self[1]) < count) {
    return 1U;
  }
  self[1] = self[1] + count;
  return 0U;
}

// 0x0053aee3 FUN_0053aee3 (CL_Zlib_InflateCodesNew_0053aee3)
// D3DX original in exe
// @verified: emu_ab
// @vita: yes
extern "C" void* CL_CDECL CL_Zlib_InflateCodesNew_0053aee3(
    uint8_t bl, uint8_t bd, uint32_t tl, uint32_t td, void* z_v) {
  const uint8_t* z = static_cast<const uint8_t*>(z_v);
  uint32_t alloc_h = 0U, opaque_h = 0U;
  std::memcpy(&alloc_h, z + 0x20U, 4U);
  std::memcpy(&opaque_h, z + 0x28U, 4U);
  using AllocFn = uint8_t* (CL_CDECL*)(void*, uint32_t, uint32_t);
  AllocFn fn = reinterpret_cast<AllocFn>(cl_ptr32_decode<void>(alloc_h));
  uint8_t* c = fn(cl_ptr32_decode<void>(opaque_h), 1U, 0x1cU);
  if (c != nullptr) { // 0x53aef6: test %eax,%eax; je 0x53af15
    const uint32_t zero = 0U;
    std::memcpy(c + 0U, &zero, 4U);
    c[0x10] = bl;
    c[0x11] = bd;
    std::memcpy(c + 0x14U, &tl, 4U);
    std::memcpy(c + 0x18U, &td, 4U);
  }
  return c;
}

// 0x0055a1f0 FUN_0055a1f0 (CL_SndFade_SetTarget_0055a1f0)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_SndFade_SetTarget_0055a1f0(void* self_v, int32_t target) {
  uint32_t* self = static_cast<uint32_t*>(self_v);
  uintptr_t vt = 0U;
  std::memcpy(&vt, self_v, sizeof(uintptr_t));
  using GetStFn = int32_t (CL_CDECL*)(void*);
  GetStFn fn = nullptr;
  if (vt != 0U) {
    uintptr_t fn_addr = 0U;
    std::memcpy(&fn_addr, reinterpret_cast<const uintptr_t*>(vt) + 19U, sizeof(uintptr_t));
    fn = reinterpret_cast<GetStFn>(fn_addr);
  }
  if ((fn(self_v) != 4)) {
    self[0x2e] = static_cast<uint32_t>(target);
  }
  if ((fn(self_v) == 4)) {
    CL_StreamObj_SetField04_0055bce0(static_cast<uint8_t*>(self_v) + 0x80U, 0U);
  }
  return 1U;
}

// 0x0055f5d0 FUN_0055f5d0 (CL_WavStream_GetRemaining_0055f5d0)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_WavStream_GetRemaining_0055f5d0(const void* self_v) {
  const uint32_t* self = static_cast<const uint32_t*>(self_v);
  if (*self == 0U) {
    return 0;
  }
  return 0;
}

// ============================================================================
// Batch 110 (high batch 6): 28 functions in 0x0053xxxx..0x0057xxxx
// ============================================================================

// 0x0055cf40 FUN_0055cf40 (CL_WavStream_GetRemainingWrap_0055cf40)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_WavStream_GetRemainingWrap_0055cf40(const void* self_v) {
  return CL_WavStream_GetRemaining_0055f5d0(self_v);
}

// 0x00574560 FUN_00574560 (CL_DShow_DecObjCountWrap_00574560)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_DShow_DecObjCountWrap_00574560(void) {
  CL_DShow_DecObjCount_005782a0();
}

// 0x0057b9a0 FUN_0057b9a0 (CL_DShow_CPosPassThruCtor_0057b9a0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_DShow_CPosPassThruCtor_0057b9a0(
    void* self_v, const char* name, void* outer_v) {
  uint8_t* self = static_cast<uint8_t*>(self_v);
  CL_DShow_CUnknownCtor_005782f0(self_v, name, outer_v);
  const uint32_t zero = 0U;
  std::memcpy(self + 0x10U, &zero, 4U);
}

// 0x00578e60 FUN_00578e60 (CL_DShow_RendBeginFlush_00578e60)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_DShow_RendBeginFlush_00578e60(void* self_v) {
  uint32_t* self = static_cast<uint32_t*>(self_v);
  if (self[0x14] != 0U) {
    CL_DShow_ResetStats_0057c760(cl_ptr32_decode<void>(self[0x14]));
  }
  uintptr_t vt = 0U;
  std::memcpy(&vt, self_v, sizeof(uintptr_t));
  if (vt != 0U) {
    uintptr_t fn_addr = 0U;
    std::memcpy(&fn_addr, reinterpret_cast<const uintptr_t*>(vt) + 10U, sizeof(uintptr_t));
    using Fn = void (CL_CDECL*)(void*, int32_t);
    if (fn_addr != 0U) {
      reinterpret_cast<Fn>(fn_addr)(self_v, 1);
    }
  }
  return 0U;
}

// 0x00578ed0 FUN_00578ed0 (CL_DShow_RendEndFlush_00578ed0)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_DShow_RendEndFlush_00578ed0(void* self_v) {
  uint32_t* self = static_cast<uint32_t*>(self_v);
  if (self[0x14] != 0U) {
    CL_DShow_ResetStats_0057c760(cl_ptr32_decode<void>(self[0x14]));
  }
  uintptr_t vt = 0U;
  std::memcpy(&vt, self_v, sizeof(uintptr_t));
  if (vt != 0U) {
    uintptr_t fn_addr = 0U;
    std::memcpy(&fn_addr, reinterpret_cast<const uintptr_t*>(vt) + 28U, sizeof(uintptr_t));
    using Fn = void (CL_CDECL*)(void*);
    if (fn_addr != 0U) {
      reinterpret_cast<Fn>(fn_addr)(self_v);
    }
  }
  return 0U;
}

// 0x0057a020 FUN_0057a020 (CL_DShow_OnWaitStart_0057a020)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_DShow_OnWaitStart_0057a020(void* self_v) {
  uint32_t* self = static_cast<uint32_t*>(self_v);
  self[0x3d] = 0U;
  self[0x3e] = 5000000U;
  uintptr_t vt = 0U;
  std::memcpy(&vt, self_v, sizeof(uintptr_t));
  if (vt != 0U) {
    uintptr_t fn_addr = 0U;
    std::memcpy(&fn_addr, reinterpret_cast<const uintptr_t*>(vt) + 45U, sizeof(uintptr_t));
    using Fn = void (CL_CDECL*)(void*, uint32_t, uint32_t);
    if (fn_addr != 0U) {
      reinterpret_cast<Fn>(fn_addr)(self_v, self[0x54], self[0x55]);
    }
  }
  CL_DShow_ThrottleSleep_00579ff0(self_v);
}

// 0x005774f0 FUN_005774f0 (CL_DShow_OutPinCheckConnect2_005774f0)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_DShow_OutPinCheckConnect2_005774f0(void* self_v, void* pin_v) {
  const uint8_t* self = static_cast<const uint8_t*>(self_v);
  uint32_t flt_h = 0U;
  std::memcpy(&flt_h, self + 0xa0U, 4U);
  const uint32_t* flt = cl_ptr32_decode<const uint32_t>(flt_h);
  const uint8_t* in_pin = cl_ptr32_decode<const uint8_t>(flt[0x23]);
  uint32_t conn = 0U;
  std::memcpy(&conn, in_pin + 0x18U, 4U);
  if (conn == 0U) {
    return -0x7fff0001;
  }
  int32_t hr = -1;
  uintptr_t vt = 0U;
  std::memcpy(&vt, flt, sizeof(uintptr_t));
  if (vt != 0U) {
    uintptr_t fn_addr = 0U;
    std::memcpy(&fn_addr, reinterpret_cast<const uintptr_t*>(vt) + 18U, sizeof(uintptr_t));
    using Fn = int32_t (CL_CDECL*)(const void*, int32_t, void*);
    if (fn_addr != 0U) {
      hr = reinterpret_cast<Fn>(fn_addr)(flt, 1, pin_v);
    }
  }
  if (hr >= 0) {
    hr = static_cast<int32_t>(CL_DShow_OutPinCheckConnect_00575fc0(self_v, pin_v));
  }
  return hr;
}

// 0x00571a90 FUN_00571a90 (CL_MovieObj_Resume_00571a90)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_MovieObj_Resume_00571a90(void* self_v) {
  uint8_t* self = static_cast<uint8_t*>(self_v);
  self[0x160] = 1U;
  if (self[0x161] != 0U) {
    uint32_t p08_h = 0U;
    std::memcpy(&p08_h, self + 8U, 4U);
    void* p08 = cl_ptr32_decode<void>(p08_h);
    uintptr_t vt = 0U;
    std::memcpy(&vt, p08, sizeof(uintptr_t));
    uintptr_t fn_addr = 0U;
    std::memcpy(&fn_addr, reinterpret_cast<const uintptr_t*>(vt) + 7U, sizeof(uintptr_t));
    using Fn = void (CL_STDCALL*)(void*);
    reinterpret_cast<Fn>(fn_addr)(p08);
  }
  return 0;
}

// 0x00579c20 FUN_00579c20 (CL_DShow_QueryPinId_00579c20)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_STDCALL CL_DShow_QueryPinId_00579c20(void* self_v, uint32_t* out_id) {
  (void)self_v;
  if (out_id == nullptr) { // 0x579c25: test %esi,%esi; jne 0x579c32
    return 0x80004003U;
  }
  int16_t* mem = static_cast<int16_t*>(std::malloc(8U));
  *out_id = cl_ptr32_encode(mem);
  if (mem == nullptr) { // 0x579c3a: test %eax,%eax; jne 0x579c49
    return 0x8007000eU;
  }
  CL_Wcs_Copy_0057aba0(mem, CL_GLOBAL_PTR(int16_t, g_DShowPinName_0062ec28, 0x0062ec28));
  return 0U;
}

// 0x00558b70 FUN_00558b70 (CL_SndMgr_CreateAndInit_00558b70)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_SndMgr_CreateAndInit_00558b70(void* self_v, uint32_t param) {
  uintptr_t vt = 0U;
  std::memcpy(&vt, self_v, sizeof(uintptr_t));
  if (vt == 0U) {
    return 0U;
  }
  uintptr_t f20 = 0U, f34 = 0U, f28 = 0U;
  std::memcpy(&f20, reinterpret_cast<const uintptr_t*>(vt) + 8U, sizeof(uintptr_t));
  std::memcpy(&f34, reinterpret_cast<const uintptr_t*>(vt) + 13U, sizeof(uintptr_t));
  std::memcpy(&f28, reinterpret_cast<const uintptr_t*>(vt) + 10U, sizeof(uintptr_t));
  using CreateFn = uint32_t (CL_CDECL*)(void*, uint32_t);
  using InitFn = uint8_t (CL_CDECL*)(void*, uint32_t);
  using FreeFn = void (CL_CDECL*)(void*, uint32_t);
  const uint32_t obj = (f20 != 0U) ? reinterpret_cast<CreateFn>(f20)(self_v, param) : 0U;
  if (obj != 0U) {
    const uint8_t ok = (f34 != 0U) ? reinterpret_cast<InitFn>(f34)(self_v, obj) : 0U;
    if (ok == 0U) {
      if (f28 != 0U) {
        reinterpret_cast<FreeFn>(f28)(self_v, obj);
      }
      return 0U;
    }
  }
  return obj;
}

// 0x0055dac0 FUN_0055dac0 (CL_SndBuf_Ctor_0055dac0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_SndBuf_Ctor_0055dac0(void* self_v) {
  uint32_t* self = static_cast<uint32_t*>(self_v);
  self[1] = 0U;
  self[0x0e] = 0U;
  self[0] = cl_ptr32_encode(CL_GLOBAL_PTR(uint32_t, g_SndVtbl_0059eb64, 0x0059eb64));
  std::memset(self + 2, 0, 0x0cU * 4U);
}

// 0x0055e3f0 FUN_0055e3f0 (CL_SndStream_InitMeta_0055e3f0)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_SndStream_InitMeta_0055e3f0(void* self_v, const void* src_v) {
  uint32_t* self = static_cast<uint32_t*>(self_v);
  uint8_t* self_b = static_cast<uint8_t*>(self_v);
  uintptr_t vt = 0U;
  std::memcpy(&vt, self_v, sizeof(uintptr_t));
  if (vt != 0U) {
    uintptr_t fn_addr = 0U;
    std::memcpy(&fn_addr, reinterpret_cast<const uintptr_t*>(vt) + 7U, sizeof(uintptr_t));
    using CloseFn = void (CL_CDECL*)(void*);
    if (fn_addr != 0U) {
      reinterpret_cast<CloseFn>(fn_addr)(self_v);
    }
  }
  self_b[4] = 1U;
  self[5] = 0U;
  self[4] = CL_StreamObj_GetField11C_0055c160(src_v);
  self[6] = CL_StreamObj_GetField120_0055c180(src_v);
  self[3] = 0U;
  self[2] = 0U;
  return 1U;
}

// 0x005675a0 FUN_005675a0 (CL_OggPack_WriteInit_005675a0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_OggPack_WriteInit_005675a0(void* b_v) {
  uint32_t* b = static_cast<uint32_t*>(b_v);
  b[0] = 0U;
  b[1] = 0U;
  b[2] = 0U;
  b[3] = 0U;
  b[4] = 0U;
  uint8_t* mem = static_cast<uint8_t*>(std::malloc(0x100U));
  const uint32_t mem_h = cl_ptr32_encode(mem);
  b[2] = mem_h;
  b[3] = mem_h;
  mem[0] = 0U;
  b[4] = 0x100U;
}

// 0x005729e0 FUN_005729e0 (CL_MovieCtrl_GetDuration_005729e0)
// @verified: emu_ab
// @vita: yes
extern "C" int64_t CL_CDECL CL_MovieCtrl_GetDuration_005729e0(void* self_v) {
  uint8_t* self = static_cast<uint8_t*>(self_v);
  uint32_t ms_h = 0U;
  std::memcpy(&ms_h, self + 300U, 4U);
  void* ms = cl_ptr32_decode<void>(ms_h);
  if (ms == nullptr) { // 0x5729ec: test %eax,%eax; jne 0x5729fb
    return -1LL;
  }
  int64_t dur = 0;
  uintptr_t vt = 0U;
  std::memcpy(&vt, ms, sizeof(uintptr_t));
  if (vt != 0U) {
    uintptr_t fn_addr = 0U;
    std::memcpy(&fn_addr, reinterpret_cast<const uintptr_t*>(vt) + 12U, sizeof(uintptr_t));
    using GetDurFn = uint32_t (CL_STDCALL*)(void*, int64_t*);
    if (fn_addr != 0U) {
      reinterpret_cast<GetDurFn>(fn_addr)(ms, &dur);
    }
  }
  std::memcpy(self + 0x110U, &dur, 8U);
  return dur;
}

// 0x00577010 FUN_00577010 (CL_DShow_InPinCheckMediaType_00577010)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_DShow_InPinCheckMediaType_00577010(void* self_v, void* mt_v) {
  const uint8_t* self = static_cast<const uint8_t*>(self_v);
  uint32_t flt_h = 0U;
  std::memcpy(&flt_h, self + 0xd8U, 4U);
  const uint32_t* flt = cl_ptr32_decode<const uint32_t>(flt_h);
  uintptr_t vt = 0U;
  std::memcpy(&vt, flt, sizeof(uintptr_t));
  int32_t hr = 0;
  if (vt != 0U) {
    uintptr_t f28 = 0U;
    std::memcpy(&f28, reinterpret_cast<const uintptr_t*>(vt) + 10U, sizeof(uintptr_t));
    using CheckFn = int32_t (CL_CDECL*)(const void*, void*);
    if (f28 != 0U) {
      hr = reinterpret_cast<CheckFn>(f28)(flt, mt_v);
    }
  }
  if (hr == 0) {
    uint8_t* out_pin = cl_ptr32_decode<uint8_t>(flt[0x24]);
    if (out_pin != nullptr) { // 0x577034: test %eax,%eax; je 0x57704e
      uint32_t conn = 0U;
      std::memcpy(&conn, out_pin + 0x18U, 4U);
      if (conn != 0U) {
        uintptr_t f2c = 0U;
        std::memcpy(&f2c, reinterpret_cast<const uintptr_t*>(vt) + 11U, sizeof(uintptr_t));
        using CheckTxFn = int32_t (CL_CDECL*)(const void*, void*, void*);
        if (f2c != 0U) {
          return reinterpret_cast<CheckTxFn>(f2c)(flt, mt_v, out_pin + 0x34U);
        }
      }
    }
    return 0;
  }
  return hr;
}

// 0x0057b7d0 FUN_0057b7d0 (CL_MediaType_Free_0057b7d0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_MediaType_Free_0057b7d0(void* mt_v) {
  uint8_t* mt = static_cast<uint8_t*>(mt_v);
  uint32_t cb_fmt = 0U, pb_fmt_h = 0U, unk_h = 0U;
  std::memcpy(&cb_fmt, mt + 0x40U, 4U);
  std::memcpy(&pb_fmt_h, mt + 0x44U, 4U);
  std::memcpy(&unk_h, mt + 0x3cU, 4U);
  const uint32_t zero = 0U;
  if (cb_fmt != 0U) {
    std::free(cl_ptr32_decode<void>(pb_fmt_h));
    std::memcpy(mt + 0x40U, &zero, 4U);
    std::memcpy(mt + 0x44U, &zero, 4U);
  }
  void* unk = cl_ptr32_decode<void>(unk_h);
  if (unk != nullptr) { // 0x57b7f7: test %eax,%eax; je 0x57b808
    uintptr_t vt = 0U;
    std::memcpy(&vt, unk, sizeof(uintptr_t));
    if (vt != 0U) {
      uintptr_t f08 = 0U;
      std::memcpy(&f08, reinterpret_cast<const uintptr_t*>(vt) + 2U, sizeof(uintptr_t));
      using RelFn = uint32_t (CL_STDCALL*)(void*);
      if (f08 != 0U) {
        reinterpret_cast<RelFn>(f08)(unk);
      }
    }
    std::memcpy(mt + 0x3cU, &zero, 4U);
  }
}

// 0x0057bba0 FUN_0057bba0 (CL_DShow_CPosPassThruDtor_0057bba0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_DShow_CPosPassThruDtor_0057bba0(void* self_v) {
  uint8_t* self = static_cast<uint8_t*>(self_v);
  CL_DShow_ComPtrRelease2_0057b810(self + 0x0cU);
  CL_DShow_DecObjCount_005782a0();
}

// 0x0053ffe0 FUN_0053ffe0 (CL_CD3DApplication_Cleanup3D_0053ffe0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_CD3DApplication_Cleanup3D_0053ffe0(void* self_v) {
  uint32_t* self = static_cast<uint32_t*>(self_v);
  self[0xa8e2] = 0U;
  self[0xa8e3] = 0U;
  const uintptr_t* vt_arr = nullptr;
  if ((self[0] & 0x80000000U) != 0U) {
    vt_arr = cl_ptr32_decode<uintptr_t>(self[0]);
  } else {
    uintptr_t vt = 0U;
    std::memcpy(&vt, self_v, sizeof(uintptr_t));
    vt_arr = reinterpret_cast<const uintptr_t*>(vt);
  }
  using VoidFn = void (CL_CDECL*)(void*);
  using RelFn = uint32_t (CL_STDCALL*)(void*);
  if (self[0xa8f6] != 0U) { /* 0x53fff2: cmp %edi,%eax; je 0x54002c */
    uintptr_t f1c = 0U, f20 = 0U;
    std::memcpy(&f1c, vt_arr + 7U, sizeof(uintptr_t));
    std::memcpy(&f20, vt_arr + 8U, sizeof(uintptr_t));
    reinterpret_cast<VoidFn>(f1c)(self_v);
    reinterpret_cast<VoidFn>(f20)(self_v);
    void* dev = cl_ptr32_decode<void>(self[0xa8f6]);
    uintptr_t dvt = 0U;
    std::memcpy(&dvt, dev, sizeof(uintptr_t));
    uintptr_t f08 = 0U;
    std::memcpy(&f08, reinterpret_cast<const uintptr_t*>(dvt) + 2U, sizeof(uintptr_t));
    reinterpret_cast<RelFn>(f08)(dev);
    void* d3d = cl_ptr32_decode<void>(self[0xa8f5]);
    std::memcpy(&dvt, d3d, sizeof(uintptr_t));
    std::memcpy(&f08, reinterpret_cast<const uintptr_t*>(dvt) + 2U, sizeof(uintptr_t));
    reinterpret_cast<RelFn>(f08)(d3d);
    self[0xa8f6] = 0U;
    self[0xa8f5] = 0U;
  }
  uintptr_t f24 = 0U;
  std::memcpy(&f24, vt_arr + 9U, sizeof(uintptr_t));
  reinterpret_cast<VoidFn>(f24)(self_v);
}

extern "C" void CL_CDECL CL_SndFade_Ctor1_0055b9c0(void*);

// 0x0055bcf0 Scalar deleting destructor: 0055bcf3 calls 0055b9c0;
// 0055bcf8 tests only bit 0, and 0055bd08 returns the original this pointer.
extern "C" void* CL_THISCALL CL_SndFade_Delete0055bcf0(void* self, uint32_t flags) {
  CL_SndFade_Ctor1_0055b9c0(self);
  if ((flags & 1U) != 0U) std::free(self);
  return self;
}

// 0x0055b990 FUN_0055b990 (CL_SndFade_Ctor0_0055b990)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_SndFade_Ctor0_0055b990(void* self_v) {
#if !defined(CL_WIN32_HOOK)
  cl_globals::g_SndVtbl_0059e9b8[0] = reinterpret_cast<uintptr_t>(&CL_SndFade_Delete0055bcf0);
#endif
  uint32_t* self = static_cast<uint32_t*>(self_v);
  uint8_t* self_b = static_cast<uint8_t*>(self_v);
  self[1] = 0U;
  self[2] = 0x3f800000U;
  self[3] = 0x3f800000U;
  self[4] = 0U;
  self[5] = 0U;
  self[6] = 0U;
  self[7] = 0U;
  self[8] = 0U;
  self_b[9U * 4U] = 0U;
  self[10] = 0U;
  self[0] = cl_ptr32_encode(CL_GLOBAL_PTR(uintptr_t, g_SndVtbl_0059e9b8, 0x0059e9b8));
}

// 0x0055b9c0 FUN_0055b9c0 (CL_SndFade_Ctor1_0055b9c0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_SndFade_Ctor1_0055b9c0(void* self_v) {
  uint32_t* self = static_cast<uint32_t*>(self_v);
  uint8_t* self_b = static_cast<uint8_t*>(self_v);
  self[1] = 0U;
  self[2] = 0x3f800000U;
  self[3] = 0x3f800000U;
  self[5] = 0U;
  self[6] = 0U;
  self[7] = 0U;
  self[8] = 0U;
  self_b[9U * 4U] = 0U;
  self[10] = 0U;
  self[4] = 0U;
  self[0] = cl_ptr32_encode(CL_GLOBAL_PTR(uint32_t, g_SndVtbl_0059e9dc, 0x0059e9dc));
}

extern "C" void* CL_CDECL CL_IKSound_GetInstance(void);

// 0x0055da60 Last slot of the 0059eb10 table, not an adjacency exemption.
extern "C" uint8_t CL_THISCALL CL_SndTask_Query0055da60(void* self) {
  void* mgr = CL_IKSound_GetInstance(); // 0055da63
  const uintptr_t* vt = cl_ptr32_decode<uintptr_t>(*static_cast<uint32_t*>(mgr));
  using Query = int32_t (CL_THISCALL*)(void*);
  const int32_t status = reinterpret_cast<Query>(vt[0x18])(mgr); // 0055da6c +0x60
  if (status == -1) return 0U;
  if (status == 0xff) return 1U;
  return (static_cast<uint32_t>(status) & (static_cast<uint32_t*>(self)[0x0c] == 0U ? 2U : 1U)) != 0U;
}

// 0x0055d650 Destructor, byte ownership flag at +4; final base vtable 0059e964.
extern "C" void CL_THISCALL CL_SndTask_Dtor0055d650(void* self) {
  uint32_t* p = static_cast<uint32_t*>(self);
  p[0] = cl_ptr32_encode(CL_GLOBAL_PTR(uint32_t, g_SndVtbl_0059eb10, 0x0059eb10));
  if (static_cast<uint8_t*>(self)[4] != 0U) std::free(cl_ptr32_decode<void>(p[2]));
  static_cast<uint8_t*>(self)[4] = 0U;
  p[2] = p[3] = p[4] = p[5] = p[7] = p[8] = p[0xb] = p[0xc] = 0U;
  p[9] = 1U;
  p[0] = cl_ptr32_encode(CL_GLOBAL_PTR(uint32_t, g_SndVtbl_0059e964, 0x0059e964));
}

// 0x0055daa0 Scalar deleting destructor, call0055d650 + flags bit0.
extern "C" void* CL_THISCALL CL_SndTask_Delete0055daa0(void* self, uint32_t flags) {
  CL_SndTask_Dtor0055d650(self);
  if ((flags & 1U) != 0U) std::free(self);
  return self;
}

// 0x0055dae0 Destructor: optional stream release, twelve dwords zeroed.
extern "C" void CL_THISCALL CL_SndStreamTask_Dtor0055dae0(void* self) {
  uint32_t* p = static_cast<uint32_t*>(self);
  p[0] = cl_ptr32_encode(CL_GLOBAL_PTR(uint32_t, g_SndVtbl_0059eb64, 0x0059eb64));
  if (p[1] != 0U) CL_SndStream_Release_0055c9f0(cl_ptr32_decode<void>(p[1]));
  p[1] = p[0xe] = 0U;
  std::memset(p + 2, 0, 12U * 4U);
  p[0] = cl_ptr32_encode(CL_GLOBAL_PTR(uint32_t, g_SndVtbl_0059e964, 0x0059e964));
}

// 0x0055df30 Scalar deleting destructor, call0055dae0 + flags bit0.
extern "C" void* CL_THISCALL CL_SndStreamTask_Delete0055df30(void* self, uint32_t flags) {
  CL_SndStreamTask_Dtor0055dae0(self);
  if ((flags & 1U) != 0U) std::free(self);
  return self;
}

// 0x0055dac0 Constructor (0055dacd..0055dad9); bind original slot0.
extern "C" void* CL_THISCALL CL_SndStreamTask_Ctor0055dac0(void* self) {
#if !defined(CL_WIN32_HOOK)
  cl_globals::g_SndVtbl_0059eb64[0] = cl_ptr32_encode(reinterpret_cast<void*>(&CL_SndStreamTask_Delete0055df30));
#endif
  uint32_t* p = static_cast<uint32_t*>(self);
  p[1] = p[0xe] = 0U;
  std::memset(p + 2, 0, 12U * 4U);
  p[0] = cl_ptr32_encode(CL_GLOBAL_PTR(uint32_t, g_SndVtbl_0059eb64, 0x0059eb64));
  return self;
}

// 0x0055d620 FUN_0055d620 (CL_SndTask_Ctor_0055d620)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_SndTask_Ctor_0055d620(void* self_v) {
#if !defined(CL_WIN32_HOOK)
  cl_globals::g_SndVtbl_0059eb10[0] = cl_ptr32_encode(reinterpret_cast<void*>(&CL_SndTask_Delete0055daa0));
  cl_globals::g_SndVtbl_0059eb10[20] = cl_ptr32_encode(reinterpret_cast<void*>(&CL_SndTask_Query0055da60));
#endif
  uint32_t* self = static_cast<uint32_t*>(self_v);
  uint8_t* self_b = static_cast<uint8_t*>(self_v);
  self_b[4] = 0U;
  self[2] = 0U;
  self[3] = 0U;
  self[4] = 0U;
  self[5] = 0U;
  self[7] = 0U;
  self[8] = 0U;
  self[9] = 1U;
  self[0x0b] = 0U;
  self[0x0c] = 0U;
  self[0] = cl_ptr32_encode(CL_GLOBAL_PTR(uint32_t, g_SndVtbl_0059eb10, 0x0059eb10));
}

// 0x00570240 FUN_00570240 (CL_DShow_ObjCtor_00570240)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_DShow_ObjCtor_00570240(void* self_v) {
#if !defined(CL_WIN32_HOOK)
  cl_globals::g_DShowVtbl_0059ed9c[0] = reinterpret_cast<uintptr_t>(&CL_DShow_ObjDelete005706b0);
#endif
  uint32_t* self = static_cast<uint32_t*>(self_v);
  self[1] = 0U;
  self[2] = 0U;
  self[0x44] = 0U;
  self[0] = cl_ptr32_encode(CL_GLOBAL_PTR(uintptr_t, g_DShowVtbl_0059ed9c, 0x0059ed9c));
  std::memset(self + 3, 0, 0x41U * 4U);
}

// 0x00571190 FUN_00571190 (CL_DShow_RendererCtor_00571190)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_DShow_RendererCtor_00571190(void* self_v) {
#if !defined(CL_WIN32_HOOK)
  cl_globals::g_DShowVtbl_0059f12c[0] = cl_ptr32_encode(reinterpret_cast<void*>(&CL_DShow_RendererDelete00571740));
  cl_globals::g_DShowVtbl_0059f12c[1] = cl_ptr32_encode(reinterpret_cast<void*>(&CL_DShow_StreamDelete00571bb0));
#endif
  audit_critical_init(static_cast<uint8_t*>(self_v)+0x24); // original005711b2
  uint32_t* self = static_cast<uint32_t*>(self_v);
  self[1] = 0U;
  self[2] = 0U;
  self[3] = 0U;
  self[4] = 0U;
  self[5] = 0U;
  self[6] = 0U;
  self[7] = 0U;
  self[8] = 0U;
  self[0x0f] = 0U;
  self[0] = cl_ptr32_encode(CL_GLOBAL_PTR(uint32_t, g_DShowVtbl_0059f12c, 0x0059f12c));
}

// 0x00572b50 FUN_00572b50 (CL_MovieCtrl_SetPositions_00572b50)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t CL_CDECL CL_MovieCtrl_SetPositions_00572b50(
    void* self_v, uint32_t pos_lo, uint32_t pos_hi) {
  const uint8_t* self = static_cast<const uint8_t*>(self_v);
  uint32_t ms_h = 0U;
  std::memcpy(&ms_h, self + 300U, 4U);
  void* ms = cl_ptr32_decode<void>(ms_h);
  if (ms == nullptr) { // 0x572b59: test %eax,%eax; jne 0x572b65
    return 0U;
  }
  uint32_t pos[2] = {pos_lo, pos_hi};
  uintptr_t vt = 0U;
  std::memcpy(&vt, ms, sizeof(uintptr_t));
  if (vt != 0U) {
    uintptr_t fn_addr = 0U;
    std::memcpy(&fn_addr, reinterpret_cast<const uintptr_t*>(vt) + 14U, sizeof(uintptr_t));
    using SetPosFn = int32_t (CL_STDCALL*)(void*, uint32_t*, uint32_t, uint32_t, uint32_t);
    if (fn_addr != 0U) {
      return (reinterpret_cast<SetPosFn>(fn_addr)(ms, pos, 0x25U, 0U, 0x24U) >= 0) ? 1U : 0U;
    }
  }
  return 0U;
}

// 0x00572d50 FUN_00572d50 (CL_DShow_TexRendCtor_00572d50)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_DShow_TexRendCtor_00572d50(void* self_v) {
  uint32_t* self = static_cast<uint32_t*>(self_v);
  self[0] = cl_ptr32_encode(CL_GLOBAL_PTR(uint32_t, g_DShowVtbl_0059f158, 0x0059f158));
  for (int32_t i = 1; i <= 10; ++i) {
    self[i] = 0U;
  }
}

// 0x00575c60 FUN_00575c60 (CL_DShow_PinDisconnect_00575c60)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_STDCALL CL_DShow_PinDisconnect_00575c60(void* self_v) {
  uint32_t* self = static_cast<uint32_t*>(self_v);
  if (self[6] == 0U) {
    return 1;
  }
  int32_t hr = -1;
  uintptr_t vt = 0U;
  std::memcpy(&vt, self_v, sizeof(uintptr_t));
  if (vt != 0U) {
    uintptr_t f2c = 0U;
    std::memcpy(&f2c, reinterpret_cast<const uintptr_t*>(vt) + 11U, sizeof(uintptr_t));
    using BreakFn = int32_t (CL_CDECL*)(void*);
    if (f2c != 0U) {
      hr = reinterpret_cast<BreakFn>(f2c)(self_v);
    }
  }
  if (hr >= 0) {
    void* peer = cl_ptr32_decode<void>(self[6]);
    if (peer != nullptr) { // 0x575c68: test %eax,%eax; je 0x575c8d
      uintptr_t pvt = 0U;
      std::memcpy(&pvt, peer, sizeof(uintptr_t));
      if (pvt != 0U) {
        uintptr_t f08 = 0U;
        std::memcpy(&f08, reinterpret_cast<const uintptr_t*>(pvt) + 2U, sizeof(uintptr_t));
        using RelFn = uint32_t (CL_STDCALL*)(void*);
        if (f08 != 0U) {
          reinterpret_cast<RelFn>(f08)(peer);
        }
      }
    }
    self[6] = 0U;
    return 0;
  }
  return hr;
}

// 0x005764d0 FUN_005764d0 (CL_DShow_OutPinBreakConnect_005764d0)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_DShow_OutPinBreakConnect_005764d0(void* self_v) {
  uint8_t* self = static_cast<uint8_t*>(self_v);
  uint32_t alloc_h = 0U;
  std::memcpy(&alloc_h, self + 0x9cU, 4U);
  void* alloc = cl_ptr32_decode<void>(alloc_h);
  if (alloc != nullptr) { // 0x5764d9: test %eax,%eax; je 0x5764fd
    uintptr_t vt = 0U;
    std::memcpy(&vt, alloc, sizeof(uintptr_t));
    if (vt != 0U) {
      uintptr_t f18 = 0U, f08 = 0U;
      std::memcpy(&f18, reinterpret_cast<const uintptr_t*>(vt) + 6U, sizeof(uintptr_t));
      std::memcpy(&f08, reinterpret_cast<const uintptr_t*>(vt) + 2U, sizeof(uintptr_t));
      using DecommitFn = int32_t (CL_STDCALL*)(void*);
      using RelFn = uint32_t (CL_STDCALL*)(void*);
      if (f18 != 0U) {
        const int32_t hr = reinterpret_cast<DecommitFn>(f18)(alloc);
        if (hr < 0) {
          return hr;
        }
      }
      if (f08 != 0U) {
        reinterpret_cast<RelFn>(f08)(alloc);
      }
    }
    const uint32_t zero = 0U;
    std::memcpy(self + 0x9cU, &zero, 4U);
  }
  return 0;
}

// 0x00578050 FUN_00578050 (CL_DShow_TransInCheckMediaType_00578050)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_DShow_TransInCheckMediaType_00578050(void* self_v, void* mt_v) {
  const uint8_t* self = static_cast<const uint8_t*>(self_v);
  uint32_t flt_h = 0U;
  std::memcpy(&flt_h, self + 0xe0U, 4U);
  const uint8_t* flt = cl_ptr32_decode<const uint8_t>(flt_h);
  uintptr_t vt = 0U;
  std::memcpy(&vt, flt, sizeof(uintptr_t));
  int32_t hr = 0;
  if (vt != 0U) {
    uintptr_t f28 = 0U;
    std::memcpy(&f28, reinterpret_cast<const uintptr_t*>(vt) + 10U, sizeof(uintptr_t));
    using CheckFn = int32_t (CL_CDECL*)(const void*, void*);
    if (f28 != 0U) {
      hr = reinterpret_cast<CheckFn>(f28)(flt, mt_v);
    }
  }
  if (hr == 0) {
    uint32_t out_pin_h = 0U;
    std::memcpy(&out_pin_h, flt + 0x90U, 4U);
    const uint8_t* out_pin = cl_ptr32_decode<const uint8_t>(out_pin_h);
    uint32_t peer_h = 0U;
    std::memcpy(&peer_h, out_pin + 0x18U, 4U);
    void* peer = cl_ptr32_decode<void>(peer_h);
    if (peer != nullptr) { // 0x578077: test %eax,%eax; je 0x578087
      uintptr_t pvt = 0U;
      std::memcpy(&pvt, peer, sizeof(uintptr_t));
      if (pvt != 0U) {
        uintptr_t f2c = 0U;
        std::memcpy(&f2c, reinterpret_cast<const uintptr_t*>(pvt) + 11U, sizeof(uintptr_t));
        using QueryAccFn = int32_t (CL_STDCALL*)(void*, void*);
        if (f2c != 0U) {
          return reinterpret_cast<QueryAccFn>(f2c)(peer, mt_v);
        }
      }
    }
    return 0;
  }
  return hr;
}
#include "cl_audit_dispatch.inc"
#endif  // !defined(CL_VITA)

}  // namespace cl_decomp
