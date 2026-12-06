#include "cl_types.h"
#include "cl_globals.h"
#include "cl_platform.h"

#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>

namespace cl_decomp {

extern "C" float     CL_CDECL CL_ConvertDepthIndexToZ(int32_t z_idx);
extern "C" void      CL_CDECL CL_D3D_SetStateFlag(uint32_t op, int32_t val);
extern "C" void      CL_CDECL CL_D3D_Setup2DUIStates(void);
extern "C" void      CL_CDECL CL_D3D_Apply2DFlags(uint32_t flags);
extern "C" void      CL_CDECL CL_D3D_ApplyTexBlend(int32_t mode);
extern "C" void      CL_CDECL CL_GsBlend_Apply(uint64_t gs_alpha);
extern "C" void      CL_CDECL CL_GsTest_Apply(uint64_t gs_test);
extern "C" void      CL_CDECL CL_Gs_ApplyFilterState(uint64_t tex1_reg);
extern "C" void      CL_CDECL CL_Gs_ApplyClampState(uint64_t clamp_reg);
extern "C" uintptr_t CL_CDECL CL_PermTex_Lookup(int32_t key);
extern "C" void      CL_CDECL CL_GameMode_DummyIdle(void);
extern "C" void      CL_CDECL CL_Hud_Begin2DPass0040f200(void);
extern "C" void      CL_CDECL CL_Hud_End2DPass0040f230(void);
extern "C" bool      CL_CDECL CL_PermTex_BindSlot(uint32_t slot);
extern "C" uintptr_t CL_CDECL CL_PermTex_ResolveHandle(uint32_t slot);
extern "C" uint32_t  CL_CDECL CL_2DTex_GetSize(uintptr_t tex_handle, int32_t* out_wh);
extern "C" int32_t   CL_CDECL CL_PermTex_DrawQuadWhite004116e0(
    int32_t passthrough, int32_t x_fp4, int32_t y_fp4, int32_t rect_idx);
extern "C" void      CL_CDECL CL_PermTex_DrawQuad(
    int32_t unused_a, int32_t x_fp4, int32_t y_fp4, int32_t rect_idx,
    uint32_t color, uint32_t flags);
extern "C" void      CL_CDECL CL_Font_DrawStringEx(
    int32_t font_id, int32_t x_fp4, int32_t y_fp4, uint32_t z_idx,
    uint32_t color, uint32_t color_hi, const char* text, uint8_t flags);
extern "C" char*     CL_CDECL CL_Str_FormatTemp(const char* fmt, ...);
extern "C" void      CL_CDECL CL_TempMat_MulRotZ(float angle);
extern "C" void      CL_CDECL CL_Minimap_DrawDoorMarker00415c00(
    const uint8_t* param_1, uint32_t param_2, const float* param_3, float param_4, int32_t param_5);
extern "C" void      CL_CDECL CL_Minimap_DrawArrowMarker004160d0(
    const uint8_t* param_1, uint32_t param_2, const float* param_3, float param_4, int32_t param_5);
extern "C" void      CL_CDECL CL_2D_BeginBatch(uint32_t prim_type, int32_t fvf_mode);
extern "C" void      CL_CDECL CL_2D_FlushBatch(void);
extern "C" uint32_t  CL_CDECL CL_2D_EmitVerticesScaled(
    int32_t prim_type, int32_t fvf_mode, const void* verts, int32_t vert_count, uint8_t half_px_bias);
extern "C" uintptr_t CL_CDECL CL_2DTex_LoadFile(const char* path, uint32_t flags);
extern "C" void      CL_CDECL CL_2DTex_FreeHandle(uintptr_t tex_handle);
extern "C" void      CL_CDECL CL_2DTex_Bind(uintptr_t tex_handle);
extern "C" void      CL_CDECL CL_TempMat_Identity(void);
extern "C" void      CL_CDECL CL_TempMat_Load(const void* mat);
extern "C" void      CL_CDECL CL_TempMat_Store(void* mat);
extern "C" void      CL_CDECL CL_TempMat_AddTranslation(const float* v3);
extern "C" void      CL_CDECL CL_TempMat_LeftMul(const void* mat);
extern "C" void      CL_CDECL CL_TempMat_MulRotY(float angle);
extern "C" void      CL_CDECL CL_TempMat_Scale(const float* scale3);
extern "C" void      CL_CDECL CL_TempMat_TransformVec4W(float* out4, const float* v4);
extern "C" void      CL_CDECL CL_TempMat_TransformVec4Array(float* dst, const float* src, int32_t count);
extern "C" int32_t   CL_CDECL CL_Hud_ApproachI32(int32_t cur, int32_t target, int32_t step);
extern "C" bool      CL_CDECL CL_Anim_EvalLinearTrackList(const uint32_t* track_hdr, int32_t frame, void* out_vals);
extern "C" void      CL_CDECL CL_Unk004167d0(int32_t* rect);

namespace {

// helper: portable global work-buffer slot accessor
inline uint8_t* menu_slot_u8(uint32_t va) {
  return reinterpret_cast<uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_MenuSlotData, 0x00ad2a38)) +
         (va - 0x00ad2a38U);
}
// helper: mission config buffer accessor
inline uint8_t* mc_u8() {
  return reinterpret_cast<uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_MissionConfigWork, 0x00ad9b30));
}
// helper: unaligned read uint32_t
inline uint32_t rd_u32(const void* b, size_t off) {
  uint32_t v = 0U;
  std::memcpy(&v, static_cast<const uint8_t*>(b) + off, 4U);
  return v;
}
// helper: unaligned read int32_t
inline int32_t rd_i32(const void* b, size_t off) {
  int32_t v = 0;
  std::memcpy(&v, static_cast<const uint8_t*>(b) + off, 4U);
  return v;
}
// helper: unaligned read uint16_t
inline uint16_t rd_u16(const void* b, size_t off) {
  uint16_t v = 0U;
  std::memcpy(&v, static_cast<const uint8_t*>(b) + off, 2U);
  return v;
}
// helper: unaligned read int16_t
inline int16_t rd_i16(const void* b, size_t off) {
  int16_t v = 0;
  std::memcpy(&v, static_cast<const uint8_t*>(b) + off, 2U);
  return v;
}
// helper: unaligned read float
inline float rd_f32(const void* b, size_t off) {
  float v = 0.0f;
  std::memcpy(&v, static_cast<const uint8_t*>(b) + off, 4U);
  return v;
}
// helper: unaligned write uint32_t
inline void wr_u32(void* b, size_t off, uint32_t v) {
  std::memcpy(static_cast<uint8_t*>(b) + off, &v, 4U);
}
// helper: unaligned write int32_t
inline void wr_i32(void* b, size_t off, int32_t v) {
  std::memcpy(static_cast<uint8_t*>(b) + off, &v, 4U);
}
// helper: unaligned write uint16_t
inline void wr_u16(void* b, size_t off, uint16_t v) {
  std::memcpy(static_cast<uint8_t*>(b) + off, &v, 2U);
}
// helper: unaligned write int16_t
inline void wr_i16(void* b, size_t off, int16_t v) {
  std::memcpy(static_cast<uint8_t*>(b) + off, &v, 2U);
}
// helper: unaligned write float
inline void wr_f32(void* b, size_t off, float v) {
  std::memcpy(static_cast<uint8_t*>(b) + off, &v, 4U);
}

// helper: D3D8 SetRenderState shim for HUD drawing
inline void hud_set_rs(uint32_t state, uint32_t val) {
  const uintptr_t dev_addr = CL_GLOBAL_VAR(uintptr_t, g_D3DDeviceGlobal, 0x00b4dbd0);
  if (!dev_addr) return;
  void* dev = reinterpret_cast<void*>(dev_addr);
  void** vt = *reinterpret_cast<void***>(dev);
  typedef int32_t (CL_STDCALL *PFN_RS)(void*, uint32_t, uint32_t);
  reinterpret_cast<PFN_RS>(vt[200 / 4])(dev, state, val);
}

// 0x005b2464..0x005b246f animation timing table (4 entries x 3 bytes)
static const uint8_t kHudAnimPresetTbl[4][3] = {
  { 6U,  16U, 1U },
  { 12U, 48U, 1U },
  { 16U, 64U, 3U },
  { 20U, 128U, 6U },
};

// 0x005b2698..0x005b271c HUD slide targets & step speeds (16x subpixel coords)
static const int32_t kHudHpPos_005b2698[2][2] = {
  { 256, -1792 },
  { 256,   256 },
};
static const int32_t kHudExpPos_005b26b0[2][2] = {
  { -2048, 2320 },
  {     0, 2320 },
};
static const int32_t kHudSubPos_005b26f0[2][2] = {
  { -1504, 6304 },
  {   544,  384 },
};
static const int32_t kHudBossPos_005b2708[2][2] = {
  { 704, 7520 },
  { 704, 6400 },
};

// 0x005b3658 / 0x005b3798 / 0x005b37e0 / 0x005b3828 HUD linear keyframe track data
struct CLHudTrackKey {
  int32_t t;
  float   v;
  float   s;
};
static const CLHudTrackKey kHudTrack005b3658_0[4] = {
  {  0,   0.0f, -15.0f },
  {  5, -75.0f,  20.0f },
  { 10,  25.0f, -12.5f },
  { 12,   0.0f,   0.0f },
};
static const CLHudTrackKey kHudTrack005b3658_1[3] = {
  { 0, 0.0f, 0.0f },
  { 5, 1.0f, 0.0f },
  { 6, 0.0f, 0.0f },
};
static const CLHudTrackKey kHudTrack005b3798_0[5] = {
  {  0,    0.0f, -8.428571701049805f },
  { 14, -118.0f,  0.5f },
  { 24, -113.0f, 25.16666603088379f },
  { 30,   38.0f, -4.75f },
  { 38,    0.0f,  0.0f },
};
static const CLHudTrackKey kHudTrack005b3798_1[5] = {
  {  0,   0.0f, 11.5f },
  {  4,  46.0f, -0.10000000149011612f },
  { 24,  44.0f, -9.666666984558105f },
  { 30, -14.0f,  7.0f },
  { 32,   0.0f,  0.0f },
};
static const CLHudTrackKey kHudTrack005b3798_2[4] = {
  {  0,   0.0f,  0.0f },
  {  1,  17.0f,  0.0f },
  {  4,  17.0f, -6.5f },
  { 14, -48.0f,  0.0f },
};
static const CLHudTrackKey kHudTrack005b3798_3[2] = {
  {  0, 0.0f, 0.0f },
  { 14, 1.0f, 0.0f },
};
static const CLHudTrackKey kHudTrack005b3798_4[3] = {
  { 0, 0.0f, 0.1666666716337204f },
  { 6, 1.0f, 0.5f },
  { 8, 2.0f, 0.0f },
};
static const CLHudTrackKey kHudTrack005b37e0_0[3] = {
  {   0, 0.5f,  0.008333333767950535f },
  {  60, 1.0f, -0.008333333767950535f },
  { 120, 0.5f,  0.0f },
};
static const CLHudTrackKey kHudTrack005b3828_0[3] = {
  {  0, 1.0f, -0.03333333507180214f },
  { 30, 0.0f,  0.03333333507180214f },
  { 60, 1.0f,  0.0f },
};

// 0x005b3428: actor slot -> minimap marker type (0=player arrow, 1=legion, 2=enemy, 3=boss arrow, 4=target, 5=item, 0xff=none)
static const uint8_t kMinimapSlotTypes_005b3428[128] = {
  0x00U, 0x00U, 0xffU, 0xffU, 0xffU, 0xffU, 0xffU, 0x03U, 0x02U, 0x02U, 0xffU, 0xffU, 0x02U, 0x02U, 0x02U, 0x02U,
  0x03U, 0x03U, 0x03U, 0x03U, 0x03U, 0x03U, 0x02U, 0x03U, 0x03U, 0x03U, 0x02U, 0x02U, 0x03U, 0x02U, 0x03U, 0x02U,
  0x01U, 0x01U, 0x01U, 0xffU, 0x01U, 0x01U, 0x01U, 0x01U, 0x01U, 0x01U, 0x01U, 0x01U, 0x01U, 0x01U, 0x01U, 0xffU,
  0xffU, 0x02U, 0x02U, 0x02U, 0x02U, 0x02U, 0x02U, 0x02U, 0x02U, 0x02U, 0x03U, 0x02U, 0x02U, 0x02U, 0x02U, 0x02U,
  0x02U, 0x02U, 0x02U, 0x02U, 0x02U, 0xffU, 0x04U, 0x04U, 0x04U, 0x04U, 0x02U, 0x02U, 0x02U, 0x02U, 0x02U, 0x02U,
  0x02U, 0x02U, 0x02U, 0x02U, 0x02U, 0x02U, 0x02U, 0x02U, 0x02U, 0x02U, 0xffU, 0xffU, 0x02U, 0x02U, 0x02U, 0x02U,
  0x05U, 0x05U, 0x05U, 0x05U, 0x05U, 0x05U, 0x05U, 0x05U, 0x02U, 0x02U, 0x02U, 0x02U, 0x02U, 0x02U, 0x02U, 0x02U,
  0x02U, 0x02U, 0x02U, 0x02U, 0x02U, 0x02U, 0x02U, 0x02U, 0x02U, 0x02U, 0x02U, 0x02U, 0xffU, 0xffU, 0xffU, 0xffU,
};

// 0x005b24e8: minimap marker ABGR colors, low DWORD of 8-byte EXE records.
// 0x004156cd / 0x00415a1e load [005b24e8 + kind*8].
static const uint32_t kMinimapColors_005b24e8[6] = {
  0x80ffffffU, // 0: Player (white)
  0x80d98814U, // 1: Legion (blue-cyan)
  0x803438d1U, // 2: Enemy (crimson red)
  0x803438d1U, // 3: Boss/Special enemy arrow (crimson red)
  0x803b88ecU, // 4: Target/Generator (orange-gold, act[0x22] & 0x80)
  0x8000ffffU, // 5: Item (yellow, act[0x1e] == 2)
};

// 0x005b2520 & 0x005b2550: 3-vertex arrow geometry in radar space
static const float kMinimapArrow_005b2520[12] = {
  0.0f, 0.0f,  8.0f, 1.0f,
  4.0f, 0.0f, -4.0f, 1.0f,
 -4.0f, 0.0f, -4.0f, 1.0f,
};
static const float kMinimapArrow_005b2550[12] = {
  0.0f, 0.0f,  4.0f, 1.0f,
  2.0f, 0.0f, -2.0f, 1.0f,
 -2.0f, 0.0f, -2.0f, 1.0f,
};

// 0x005b2720: minimap screen target (16x subpixel coordinates) + step rates (0x005b2730..0x005b2734)
static const int32_t kMinimapPosTarget_005b2720[2][2] = {
  { 6880, -832 }, // mode 0 (hidden)
  { 6880, 1216 }, // mode 1 (visible: 430.0f, 76.0f on 512x448 canvas)
};

// 0x005984a2: 3x3 spatial cell walk deltas (stride 0xa0)
static const int16_t kMinimapCellWalk_005984a2[9] = { 16, 1, -16, -16, -1, -1, 16, 16, 0 };

// 0x00673410: original minimap work struct (size >= 0x17c)
struct CLMinimapWork_00673410 {
  uint8_t  mode;          // +0x00 (0x00673410)
  uint8_t  fullmap_flag;  // +0x01 (0x00673411)
  uint8_t  fade_dir;      // +0x02 (0x00673412)
  uint8_t  pad03;
  int32_t  cx16;          // +0x04 (0x00673414)
  int32_t  cy16;          // +0x08 (0x00673418)
  int32_t  clip_rect[4];  // +0x0c..+0x1b
  int32_t  scr_cx16;      // +0x1c
  int32_t  scr_cy16;      // +0x20
  int32_t  scr_w16;       // +0x24
  int32_t  scr_h16;       // +0x28
  int32_t  scr_x0;        // +0x2c
  int32_t  scr_y0;        // +0x30
  int32_t  scr_x1;        // +0x34
  int32_t  scr_y1;        // +0x38
  float    px;            // +0x3c (0x0067344c)
  float    py;            // +0x40 (0x00673450)
  int32_t  tile_x0;       // +0x44
  int32_t  tile_x1;       // +0x48
  int32_t  tile_y0;       // +0x4c
  int32_t  tile_y1;       // +0x50
  int32_t  tile_nx;       // +0x54
  int32_t  tile_ny;       // +0x58
  int32_t  tile_n;        // +0x5c
  int32_t  vtx_nx;        // +0x60
  int32_t  vtx_ny;        // +0x64
  int32_t  vtx_n;         // +0x68
  float    yaw;           // +0x6c (0x0067347c)
  float    scale;         // +0x70 (0x00673480)
  float    radius;        // +0x74 (0x00673484)
  float    fullmap_t;     // +0x78 (0x00673488)
  float    mat_radar[16]; // +0x7c (0x0067348c)
  float    mat_scr[16];   // +0xbc (0x006734cc)
  float    mat_full[16];  // +0xfc (0x0067350c)
  uint16_t door_t0[16];   // +0x13c
  uint16_t door_t1[16];   // +0x15c
};
// helper: minimap work struct global accessor
inline CLMinimapWork_00673410* minimap_work() {
  return reinterpret_cast<CLMinimapWork_00673410*>(
      CL_GLOBAL_PTR(uint32_t, g_MinimapWorkBuf_00673410, 0x00673410));
}

// 0x00415690 / 0x00415940 Type-3 2D vertex (stride 0x2c = 11 floats)
struct CL2DVertType3 {
  float x, y, z, rhw;
  float r, g, b, a;
  float u, v, w;
};

} // namespace

// 0x004167b0 FUN_004167b0 (CL_Minimap_GetSlotMarkerType)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t CL_CDECL CL_Minimap_GetSlotMarkerType(int32_t slot_id) {
  if (slot_id < 0 || slot_id > 0x7f) return 0xffU;
  return kMinimapSlotTypes_005b3428[slot_id];
}

// 0x00415410 FUN_00415410 (CL_Minimap_TickDoors)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Minimap_TickDoors(void* mm_v) {
  CLMinimapWork_00673410* mm = static_cast<CLMinimapWork_00673410*>(mm_v);
  const uint32_t* door_ptrs = reinterpret_cast<const uint32_t*>(menu_slot_u8(0x00ad6310U));
  for (int32_t i = 0; i < 16; ++i) {
    const uint8_t* door = cl_ptr32_decode<uint8_t>(door_ptrs[i]);
    if (door != nullptr && rd_i16(door, 0x1deU) != 0 && (door[0x32] & 0x40U) == 0U) { /* 0x415421: test %eax,%eax; je 0x41545b */
      if (mm->door_t0[i] < 0x100U && mm->door_t0[i] != 0U) {
        ++mm->door_t0[i];
      }
      if (mm->door_t1[i] < 0x100U && mm->door_t1[i] != 0U) {
        ++mm->door_t1[i];
      }
    }
  }
}

// 0x00416600 FUN_00416600 (CL_Minimap_BuildMatrices)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Minimap_BuildMatrices(void* mm_v) {
  CLMinimapWork_00673410* mm = static_cast<CLMinimapWork_00673410*>(mm_v);
  const float local_50[4] = { 0.25f, 0.0f, -0.25f, 1.0f };
  const float local_40[4] = { 256.0f - mm->px, 0.0f, 256.0f - mm->py, 1.0f };
  const float local_30[4] = { mm->scale, 0.0f, mm->scale, 1.0f };
  const float local_20[4] = { 16.0f, 0.0f, 18.666656f, 1.0f };
  const float local_10[4] = { static_cast<float>(mm->cx16), 0.0f, static_cast<float>(mm->cy16), 1.0f };

  CL_TempMat_Identity();
  CL_TempMat_Scale(local_20);
  CL_TempMat_AddTranslation(local_10);
  CL_TempMat_Store(mm->mat_scr);

  CL_TempMat_Identity();
  CL_TempMat_Scale(local_50);
  CL_TempMat_AddTranslation(local_40);
  CL_TempMat_MulRotY(mm->yaw);
  CL_TempMat_Scale(local_30);
  CL_TempMat_Store(mm->mat_radar);

  CL_TempMat_LeftMul(mm->mat_scr);
  CL_TempMat_Store(mm->mat_full);
}

// 0x00415690 FUN_00415690 (CL_Minimap_DrawDotMarker)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Minimap_DrawDotMarker(
    const void* mm_v, int32_t kind, const float* pos4, uint32_t depth_idx) {
  const CLMinimapWork_00673410* mm = static_cast<const CLMinimapWork_00673410*>(mm_v);
  float local_c0[4]{};
  CL_TempMat_Load(mm->mat_full);
  CL_TempMat_TransformVec4W(local_c0, pos4);

  const uint32_t u = kMinimapColors_005b24e8[(kind >= 0 && kind < 6) ? kind : 2];
  const float r = static_cast<float>(u & 0xffU) * 0.003921569f;
  const float g = static_cast<float>((u >> 8) & 0xffU) * 0.003921569f;
  const float b = static_cast<float>((u >> 16) & 0xffU) * 0.003921569f;
  const float a = static_cast<float>(u >> 24) * 0.0078125f;
  const float z = CL_ConvertDepthIndexToZ(depth_idx);

  CL2DVertType3 v[4]{};
  v[0] = { (local_c0[0] - 32.0f) * 0.0625f, (local_c0[2] - 32.0f) * 0.0625f, z, 1.0f, r, g, b, a, 0.0f, 0.0f, 1.0f };
  v[1] = { (local_c0[0] + 32.0f) * 0.0625f, (local_c0[2] - 32.0f) * 0.0625f, z, 1.0f, r, g, b, a, 0.0f, 0.0f, 1.0f };
  v[2] = { (local_c0[0] - 32.0f) * 0.0625f, (local_c0[2] + 32.0f) * 0.0625f, z, 1.0f, r, g, b, a, 0.0f, 0.0f, 1.0f };
  v[3] = { (local_c0[0] + 32.0f) * 0.0625f, (local_c0[2] + 32.0f) * 0.0625f, z, 1.0f, r, g, b, a, 0.0f, 0.0f, 1.0f };
  CL_2D_EmitVerticesScaled(2, 3, v, 4, 0U);
}

// 0x00415940 FUN_00415940 (CL_Minimap_DrawArrowMarker)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Minimap_DrawArrowMarker(
    const void* mm_v, int32_t kind, const float* pos4, float yaw, uint32_t depth_idx) {
  const CLMinimapWork_00673410* mm = static_cast<const CLMinimapWork_00673410*>(mm_v);
  float local_10[4]{};
  CL_TempMat_Load(mm->mat_radar);
  CL_TempMat_TransformVec4W(local_10, pos4);
  CL_TempMat_Identity();
  float rel = mm->yaw - yaw;
  if (rel > 3.1415927f) rel -= 6.2831855f;
  else if (rel < -3.1415927f) rel += 6.2831855f;
  CL_TempMat_MulRotY(rel);
  CL_TempMat_AddTranslation(local_10);
  CL_TempMat_LeftMul(mm->mat_scr);

  const float* arrow_src = (mm->fullmap_flag == 0U || mm->fullmap_t != 1.0f)
      ? kMinimapArrow_005b2520 : kMinimapArrow_005b2550;
  float local_40[12]{};
  CL_TempMat_TransformVec4Array(local_40, arrow_src, 3);

  const uint32_t u = kMinimapColors_005b24e8[(kind >= 0 && kind < 6) ? kind : 0];
  const float r = static_cast<float>(u & 0xffU) * 0.0078125f;
  const float g = static_cast<float>((u >> 8) & 0xffU) * 0.0078125f;
  const float b = static_cast<float>((u >> 16) & 0xffU) * 0.0078125f;
  const float a = static_cast<float>(u >> 24) * 0.0078125f;
  const float z = CL_ConvertDepthIndexToZ(depth_idx);

  CL2DVertType3 v[3]{};
  v[0] = { local_40[0] * 0.0625f, local_40[2]  * 0.0625f, z, 1.0f, r, g, b, a, 0.0f, 0.0f, 1.0f };
  v[1] = { local_40[4] * 0.0625f, local_40[6]  * 0.0625f, z, 1.0f, r, g, b, a, 0.0f, 0.0f, 1.0f };
  v[2] = { local_40[8] * 0.0625f, local_40[10] * 0.0625f, z, 1.0f, r, g, b, a, 0.0f, 0.0f, 1.0f };
  CL_2D_EmitVerticesScaled(2, 3, v, 3, 0U);
}

// 0x00415510 FUN_00415510 (CL_Minimap_DrawCellActors)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Minimap_DrawCellActors(
    const void* mm_v, const uint8_t* tile_hdr, int32_t list_idx) {
  const CLMinimapWork_00673410* mm = static_cast<const CLMinimapWork_00673410*>(mm_v);
  uint32_t cur_h = rd_u32(tile_hdr, 0x58U + static_cast<size_t>(list_idx) * 0x0cU);
  int32_t safety = 0;
  while (cur_h != 0U && safety++ < 128) {
    const uint8_t* act = cl_ptr32_decode<uint8_t>(cur_h);
    float local_10[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    if (act[0x1e] == 2U) {
      local_10[0] = rd_f32(act, 0x40U);
      local_10[2] = rd_f32(act, 0x48U);
      CL_Minimap_DrawDotMarker(mm, 5, local_10, 0x65U);
    } else if ((act[0x22] & 0x40U) == 0U) {
      const uint8_t mtype = CL_Minimap_GetSlotMarkerType(
          static_cast<int32_t>(static_cast<uint16_t>(rd_i16(act, 0x1ceU))));
      local_10[0] = rd_f32(act, 0x750U);
      local_10[2] = rd_f32(act, 0x758U);
      float yaw = rd_f32(act, 0x744U);
      if (yaw > 3.1415927f) yaw -= 6.2831855f;
      else if (yaw < -3.1415927f) yaw += 6.2831855f;
      switch (mtype) {
        case 0U:
          CL_Minimap_DrawArrowMarker(mm, 0, local_10, yaw, 0x65U);
          break;
        case 1U:
          if (rd_i16(act, 0x1e0cU) != 0) {
            CL_Minimap_DrawDotMarker(mm, 1, local_10, 0x65U);
          }
          break;
        case 2U:
        case 4U:
          if (rd_i16(act, 0x1e0cU) != 0) {
            const int32_t kind = ((act[0x22] & 0x80U) == 0U) ? 2 : 4;
            CL_Minimap_DrawDotMarker(mm, kind, local_10, 0x65U);
          }
          break;
        case 3U:
          if (rd_i16(act, 0x1e0cU) != 0) {
            CL_Minimap_DrawArrowMarker(mm, 3, local_10, yaw, 0x65U);
          }
          break;
        default:
          break;
      }
    }
    cur_h = rd_u32(act, 0x14U);
  }
}

// 0x00413d70 FUN_00413d70 (CL_Minimap_SetZTest)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Minimap_SetZTest(uint32_t zfunc) {
  hud_set_rs(7U /* ZENABLE */, 1U);
  hud_set_rs(0x17U /* ZFUNC */, zfunc);
}

// 0x00413da0 FUN_00413da0 (CL_Minimap_SetZTestAlways)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Minimap_SetZTestAlways(void) {
  hud_set_rs(7U /* ZENABLE */, 1U);
  hud_set_rs(0x17U /* ZFUNC */, 8U /* ALWAYS */);
}

// 0x00415470 FUN_00415470 (CL_Minimap_DrawAllActors)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Minimap_DrawAllActors(void* mm_v, const void* player0) {
  CLMinimapWork_00673410* mm = static_cast<CLMinimapWork_00673410*>(mm_v);
  CL_Minimap_SetZTest(3U);
  hud_set_rs(0x16U, 1U);
  CL_D3D_Apply2DFlags(0x106U);
  CL_2D_BeginBatch(1U, 3);
  CL_Minimap_BuildMatrices(mm);
  const uint8_t* tile_hdr = cl_ptr32_decode<const uint8_t>(rd_u32(player0, 0x18U));
  if (tile_hdr != nullptr) { // 0x4154bd: test %esi,%esi; je 0x4154e5
    for (int32_t i = 0; i < 9; ++i) {
      CL_Minimap_DrawCellActors(mm, tile_hdr, 0);
      tile_hdr += static_cast<ptrdiff_t>(kMinimapCellWalk_005984a2[i]) * 0xa0;
    }
  }
  CL_2D_FlushBatch();
  hud_set_rs(0x16U, 3U);
  CL_Minimap_SetZTestAlways();
}

// 0x00414090 FUN_00414090 (CL_Minimap_Update)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL minimap_update_00414090(void* unused_mm, const uint8_t* player0) {
  (void)unused_mm;
  CLMinimapWork_00673410* mm = minimap_work();
  mm->px = (rd_f32(player0, 0x750U) + 1024.0f) * 0.25f;
  mm->py = (1024.0f - rd_f32(player0, 0x758U)) * 0.25f;
  if (reinterpret_cast<const uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_GameConfig, 0x00ad0410))[0x11] != 0U) {
    mm->yaw = 0.0f;
  } else {
    float cam_yaw = 0.0f;
    std::memcpy(&cam_yaw, menu_slot_u8(0x00ad2e88U), 4U);
    float y = cam_yaw + 3.1415927f;
    if (y > 3.1415927f) y -= 6.2831855f;
    else if (y < -3.1415927f) y += 6.2831855f;
    mm->yaw = y;
  }
  mm->scale = 2.0f;
  if (mm->fullmap_flag != 0U) {
    if (mm->fade_dir == 0U) {
      mm->fullmap_t += 0.125f;
      if (mm->fullmap_t > 1.0f) mm->fullmap_t = 1.0f;
    } else {
      mm->fullmap_t -= 0.125f;
      if (mm->fullmap_t < 0.0f) mm->fullmap_t = 0.0f;
    }
    mm->yaw = 0.0f;
    mm->px = (1.0f - mm->fullmap_t) * mm->px + mm->fullmap_t * 256.0f;
    mm->py = (1.0f - mm->fullmap_t) * mm->py + mm->fullmap_t * 256.0f;
    mm->scale = (1.0f - mm->fullmap_t) + mm->fullmap_t * 0.5f;
  } else {
    const uint32_t m = mm->mode & 1U;
    mm->cx16 = CL_Hud_ApproachI32(mm->cx16, kMinimapPosTarget_005b2720[m][0], 0);
    mm->cy16 = CL_Hud_ApproachI32(mm->cy16, kMinimapPosTarget_005b2720[m][1], 128);
  }
  CL_Minimap_TickDoors(mm);
}

// 0x00414440 FUN_00414440 (CL_Minimap_ComputeBounds00414440)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Minimap_ComputeBounds00414440(void* mm_v) {
  CLMinimapWork_00673410* mm = static_cast<CLMinimapWork_00673410*>(mm_v);
  const float rad = mm->radius;
  const float half = rad / mm->scale;
  const int32_t rx = static_cast<int32_t>(rad);
  const int32_t ry = static_cast<int32_t>(rad * 1.166666030883789f);
  const int32_t cx = mm->cx16 >> 4;
  const int32_t cy = mm->cy16 >> 4;
  mm->clip_rect[0] = cx - rx;
  mm->clip_rect[1] = cy - ry;
  mm->clip_rect[2] = cx + rx - 1;
  mm->clip_rect[3] = cy + ry - 1;
  CL_Unk004167d0(mm->clip_rect);

  const int32_t rx16 = static_cast<int32_t>(rad) << 4;
  const int32_t ry16 = static_cast<int32_t>(rad * 1.166666030883789f) << 4;
  const int32_t x16 = mm->cx16;
  const int32_t y16 = mm->cy16;
  mm->scr_cx16 = x16;
  mm->scr_cy16 = y16;
  const int32_t x0 = x16 - rx16;
  const int32_t x1 = x16 + rx16;
  const int32_t y0 = y16 - ry16;
  const int32_t y1 = y16 + ry16;
  mm->scr_x0 = x0;
  mm->scr_y0 = y0;
  mm->scr_x1 = x1;
  mm->scr_y1 = y1;
  mm->scr_w16 = x1 - x0;
  mm->scr_h16 = y1 - y0;

  const float tx0_f = (mm->px - half) * 0.0625f;
  const float tx1_f = (mm->px + half) * 0.0625f;
  const float ty0_f = (mm->py - half) * 0.0625f;
  const float ty1_f = (mm->py + half) * 0.0625f;

  int32_t tx0 = static_cast<int32_t>(tx0_f);
  if (tx0_f < 0.0f) --tx0;
  int32_t tx1 = static_cast<int32_t>(tx1_f);
  if (tx1_f < 0.0f) --tx1;
  int32_t ty0 = static_cast<int32_t>(ty0_f);
  if (ty0_f < 0.0f) --ty0;
  int32_t ty1 = static_cast<int32_t>(ty1_f);
  if (ty1_f < 0.0f) --ty1;

  mm->tile_x0 = tx0;
  mm->tile_x1 = tx1;
  mm->tile_y0 = ty0;
  mm->tile_y1 = ty1;

  const int32_t nx = tx1 - tx0 + 1;
  const int32_t ny = ty1 - ty0 + 1;
  mm->tile_nx = nx;
  mm->tile_ny = ny;
  mm->tile_n  = nx * ny;
  mm->vtx_nx  = nx + 1;
  mm->vtx_ny  = ny + 1;
  mm->vtx_n   = (nx + 1) * (ny + 1);
}

// ---------------------------------------------------------------------------
// 0x00412370 FUN_00412370 (CL_Hud_ApproachI32)
// Pure step interpolator moving cur toward target by at most step.
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" int32_t CL_CDECL CL_Hud_ApproachI32(int32_t cur, int32_t target, int32_t step) {
  if (cur < target) {
    cur += step;
    if (cur > target) cur = target;
  } else if (cur > target) {
    cur -= step;
    if (cur < target) cur = target;
  }
  return cur;
}

// ---------------------------------------------------------------------------
// 0x00412470 FUN_00412470 (CL_Hud_ClearAnimSlot)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Hud_ClearAnimSlot(uint8_t* slot3) {
  slot3[0] = 0U;
  slot3[1] = 0U;
  slot3[2] = 0U;
}

// ---------------------------------------------------------------------------
// 0x004124c0 FUN_004124c0 (CL_Hud_SetAnimPreset)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Hud_SetAnimPreset(uint8_t* slot3, int32_t idx) {
  if (idx < 0 || idx >= 4) return;
  slot3[0] = static_cast<uint8_t>(idx);
  slot3[1] = kHudAnimPresetTbl[idx][0];
  slot3[2] = kHudAnimPresetTbl[idx][1];
}

// ---------------------------------------------------------------------------
// 0x00412480 FUN_00412480 (CL_Hud_TickAnimSlot)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Hud_TickAnimSlot(uint8_t* slot3) {
  if ((CL_GLOBAL_VAR(uint32_t, g_LoopFrameCounter, 0x00afc6b8) & 1U) != 0U) return;
  if (slot3[1] == 0U) return;
  if (slot3[2] > 2U) {
    const uint8_t dec = kHudAnimPresetTbl[slot3[0] & 3U][2];
    slot3[2] = static_cast<uint8_t>(slot3[2] - dec);
  }
  --slot3[1];
}

// 0x0040ef70 FUN_0040ef70 (CL_Hud_InitWork0040ef70)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Hud_InitWork0040ef70(void* actor, uint32_t slot_idx) {
  extern void CL_CDECL CL_Hud_InitHpGauge0040f260(void* gauge, void* actor, uint32_t slot_idx);
  extern void CL_CDECL CL_Result_InitStatPanel(void* panel, const void* unused, int32_t slot);
  extern void CL_CDECL CL_Hud_InitCounterSlot(void* hud_obj, int32_t idx);
  extern void CL_CDECL CL_Hud_InitStageBannerState(uint32_t unused, uint8_t mode);
  uint32_t* work = CL_GLOBAL_PTR(uint32_t, g_HudWork00673328, 0x00673328);
  std::memset(work, 0, 0x34U * 4U);
  CL_Hud_InitHpGauge0040f260(work, actor, slot_idx);
  CL_Result_InitStatPanel(work, actor, static_cast<int32_t>(slot_idx));
  CL_Hud_InitCounterSlot(work, static_cast<int32_t>(slot_idx));
  CL_Hud_InitStageBannerState(0U, static_cast<uint8_t>(slot_idx));
}

// 0x004174e0 FUN_004174e0 (CL_Hud_Shutdown)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Hud_Shutdown(void) {
  uint8_t* st = CL_GLOBAL_PTR(uint8_t, g_HudMsgBannerState_00673b60, 0x00673b60);
  const size_t offs[4] = { 0x38U, 0x50U, 0x68U, 0x80U };
  for (int i = 0; i < 4; ++i) {
    const uint32_t h = rd_u32(st, offs[i]);
    if (h != 0U) { // 0x4174ea / 0x417502 / 0x41751a / 0x417532
      CL_2DTex_FreeHandle(reinterpret_cast<uintptr_t>(cl_ptr32_decode<void>(h)));
      wr_u32(st, offs[i], 0U);
    }
  }
}

// 0x0040f150 FUN_0040f150 (CL_Hud_TickAutoHide0040f150)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Hud_TickAutoHide0040f150(void* work_v, const void* player0) {
  uint8_t* w = static_cast<uint8_t*>(work_v);
  const uint8_t flags = static_cast<uint8_t>(w[2] & 0xfdU);
  w[2] = flags;
  const uint8_t* cfg = reinterpret_cast<const uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_GameConfig, 0x00ad0410));
  if (cfg[0x10] == 0U) { // 0x00ad0420
    wr_i32(w, 4U, 0);
    return;
  }
  const uint8_t* tile = cl_ptr32_decode<const uint8_t>(rd_u32(player0, 0x18U));
  if (tile != nullptr) { // 0x40f181: cmp %ebx,%edx; je 0x40f1bd
    for (int i = 0; i < 9; ++i) {
      const uint8_t* act = cl_ptr32_decode<const uint8_t>(rd_u32(tile, 0x64U));
      while (act != nullptr) { /* 0x40f18e: cmp %ebx,%eax; je 0x40f1ab; 0x40f1a7: cmp %ebx,%eax; jne 0x40f192 */
        if ((act[0x22] & 0x40U) == 0U && rd_i16(act, 0x1e0cU) != 0) {
          wr_i32(w, 4U, 0);
        }
        act = cl_ptr32_decode<const uint8_t>(rd_u32(act, 0x14U));
      }
      tile += static_cast<ptrdiff_t>(kMinimapCellWalk_005984a2[i]) * 0xa0;
    }
  }
  const uint32_t* trig = CL_GLOBAL_PTR(uint32_t, g_PadBtnTrigArr, 0x00ad9cf8);
  const uint8_t fade = CL_GLOBAL_VAR(uint8_t, g_FadeReqType, 0x00ad0400);
  if ((((trig[0] | trig[1]) & 0xffU) != 0U) || fade != 0U) {
    wr_i32(w, 4U, 0);
  }
  if (fade == 0U) {
    wr_i32(w, 4U, rd_i32(w, 4U) + 1);
  }
  if (rd_i32(w, 4U) >= 0xb4) {
    wr_i32(w, 4U, 0xb4);
    w[2] = static_cast<uint8_t>(flags | 2U);
  }
}

// 0x0040f5d0 FUN_0040f5d0 (CL_Hud_UpdateSiegLegionIcon0040f5d0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Hud_UpdateSiegLegionIcon0040f5d0(void* work_v) {
  uint8_t* o = static_cast<uint8_t*>(work_v);
  const uint8_t* mc = mc_u8();
  if (o[0x54] > 1U) {
    if (o[0x1f] == 0U) {
      if (o[0x57] != mc[0x02]) {
        o[0x1f] = 1U;
      }
    } else {
      const uint32_t tracks0[2 * 3] = {
        0U, cl_ptr32_encode(kHudTrack005b3658_0), 4U,
        1U, cl_ptr32_encode(kHudTrack005b3658_1), 3U,
      };
      const uint32_t hdr0[3] = { cl_ptr32_encode(tracks0), 13U, 2U };
      if (CL_Anim_EvalLinearTrackList(hdr0, static_cast<int32_t>(o[0x1f]), o + 0x24U)) {
        ++o[0x1f];
      } else {
        o[0x1f] = 0U;
      }
    }
  }
  const uint32_t tracks1[5 * 3] = {
    2U, cl_ptr32_encode(kHudTrack005b3798_0), 5U,
    3U, cl_ptr32_encode(kHudTrack005b3798_1), 5U,
    4U, cl_ptr32_encode(kHudTrack005b3798_2), 4U,
    5U, cl_ptr32_encode(kHudTrack005b3798_3), 2U,
    6U, cl_ptr32_encode(kHudTrack005b3798_4), 3U,
  };
  const uint32_t hdr1[3] = { cl_ptr32_encode(tracks1), 40U, 5U };
  if (o[0x48] == 0U) {
    if (o[0x20] > 0U) --o[0x20];
    CL_Anim_EvalLinearTrackList(hdr1, static_cast<int32_t>(o[0x20]), o + 0x24U);
  } else {
    if (CL_Anim_EvalLinearTrackList(hdr1, static_cast<int32_t>(o[0x20]), o + 0x24U)) {
      ++o[0x20];
    }
  }
  const uint32_t leg_id = mc[0x06U + o[0x57]];
  if (o[0x54] == 0U) {
    wr_i16(o, 0x50U, 100);
    wr_i16(o, 0x52U, 100);
    return;
  }
  const uint8_t* tbl = cl_ptr32_decode<const uint8_t>(rd_u32(menu_slot_u8(0x00ad62b8U), 0U));
  const int16_t v = rd_i16(tbl, 0x3692U + static_cast<size_t>(leg_id) * 0x10U);
  wr_i16(o, 0x50U, v);
  wr_i16(o, 0x52U, v);
}

// 0x0040f6c0 FUN_0040f6c0 (CL_Hud_UpdateHpGauge0040f6c0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Hud_UpdateHpGauge0040f6c0(void* work_v, const void* player0) {
  uint8_t* o = static_cast<uint8_t*>(work_v);
  const uint8_t* mc = mc_u8();
  int16_t hp = rd_i16(player0, 0x1e0cU);
  const uint32_t cid = mc[0x0eU];
  int16_t max_hp = rd_i16(mc, 0x5aU + static_cast<size_t>(cid) * 0x18U);
  if (max_hp < 0) max_hp = 0;
  else if (max_hp > 1000) max_hp = 1000;
  if (hp < 0) hp = 0;
  else if (hp > max_hp) hp = max_hp;

  if (hp < rd_i16(o, 0x18U)) {
    CL_Hud_SetAnimPreset(o + 0x14U, 2);
  }
  if (hp > rd_i16(o, 0x18U)) {
    wr_i16(o, 0x1aU, hp);
  }
  const int16_t trail = rd_i16(o, 0x1aU);
  wr_i16(o, 0x18U, hp);
  wr_i16(o, 0x1cU, max_hp);
  if (hp == trail) {
    o[0x1e] = 0x3cU;
    return;
  }
  if (o[0x1e] != 0U) {
    --o[0x1e];
    return;
  }
  int16_t nt = static_cast<int16_t>(trail - 1);
  if (nt < hp) nt = hp;
  wr_i16(o, 0x1aU, nt);
}

// 0x0040f770 FUN_0040f770 (CL_Hud_UpdateSpGauge0040f770)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Hud_UpdateSpGauge0040f770(void* work_v) {
  uint8_t* o = static_cast<uint8_t*>(work_v);
  const uint8_t* mc = mc_u8();
  int16_t sp = rd_i16(mc, 0x14U);
  int16_t max_sp = rd_i16(mc, 0x16U);
  if (max_sp < 0) max_sp = 0;
  else if (max_sp > 1500) max_sp = 1500;
  if (sp < 0) sp = 0;
  else if (sp > max_sp) sp = max_sp;

  o[0x48] = (*menu_slot_u8(0x00ad2e91U) != 0U) ? 1U : 0U;
  const int16_t prev = rd_i16(o, 0x4aU);
  if (sp != prev && *menu_slot_u8(0x00ad2ecaU) != 0U) {
    o[0x71] = 0xffU;
  }
  if (sp > prev || rd_f32(o, 0x3cU) == 0.0f) {
    wr_i16(o, 0x4cU, sp);
  }
  const int16_t trail = rd_i16(o, 0x4cU);
  wr_i16(o, 0x4aU, sp);
  wr_i16(o, 0x4eU, max_sp);
  if (sp == trail) {
    o[0x49] = 0x3cU;
  } else if (o[0x49] != 0U) {
    --o[0x49];
  } else {
    int16_t nt = static_cast<int16_t>(trail - 1);
    if (nt < sp) nt = sp;
    wr_i16(o, 0x4cU, nt);
  }

  if (sp >= max_sp) {
    const uint32_t tracks3[1 * 3] = {
      8U, cl_ptr32_encode(kHudTrack005b3828_0), 3U,
    };
    const uint32_t hdr3[3] = { cl_ptr32_encode(tracks3), 60U, 1U };
    if (CL_Anim_EvalLinearTrackList(hdr3, static_cast<int32_t>(o[0x22]), o + 0x24U)) {
      ++o[0x22];
    } else {
      o[0x22] = 0U;
    }
  } else {
    o[0x22] = 0U;
    wr_u32(o, 0x44U, 0x3e4ccccdU);
  }
}

// 0x0040f870 FUN_0040f870 (CL_Hud_UpdateLegionAura0040f870)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Hud_UpdateLegionAura0040f870(void* work_v) {
  uint8_t* o = static_cast<uint8_t*>(work_v);
  const uint8_t* mc = mc_u8();
  if (rd_f32(o, 0x28U) > 0.0f) {
    o[0x57] = mc[0x02U];
  }
  o[0x58] = 0x80U;
  if (o[0x48] == 0U) {
    if (o[0x59] < 0x10U) {
      o[0x59] = 0U;
    } else {
      o[0x59] = static_cast<uint8_t>(o[0x59] - 4U);
    }
    if (rd_f32(o, 0x64U) > 0.0f) {
      wr_f32(o, 0x64U, rd_f32(o, 0x64U) - 0.010471976362168789f);
    }
    if (rd_f32(o, 0x64U) < 0.0f || o[0x59] == 0U) {
      wr_u32(o, 0x64U, 0U);
    }
  } else {
    if (o[0x59] < 0x80U) {
      o[0x59] = static_cast<uint8_t>(o[0x59] + 8U);
    }
    const float f64 = rd_f32(o, 0x64U) + 0.0069813174195587635f;
    wr_f32(o, 0x64U, f64);
    if (f64 > 0.15707963705062866f) {
      wr_u32(o, 0x64U, 0x3e20d97cU);
    }
  }

  if (*menu_slot_u8(0x00ad2e9bU) == 0U) {
    if (o[0x5a] != 0U) o[0x5a] = static_cast<uint8_t>(o[0x5a] - 8U);
    if (o[0x5b] < 0x80U) o[0x5b] = static_cast<uint8_t>(o[0x5b] + 8U);
  } else {
    if (o[0x5a] < 0x80U) o[0x5a] = static_cast<uint8_t>(o[0x5a] + 8U);
    if (o[0x5b] != 0U) o[0x5b] = static_cast<uint8_t>(o[0x5b] - 8U);
  }

  const uint16_t b5b = static_cast<uint16_t>(o[0x5b]);
  uint32_t r = static_cast<uint16_t>(static_cast<uint16_t>(124U * b5b + 0x100U) >> 7U);
  uint32_t g = static_cast<uint16_t>(static_cast<uint16_t>(0x2c00U - 30U * b5b) >> 7U);
  uint32_t b = static_cast<uint16_t>(static_cast<uint16_t>(0x3f00U - 123U * b5b) >> 7U);
  if (rd_i16(menu_slot_u8(0x00ad2e94U), 0U) != 0) {
    r = static_cast<uint32_t>((static_cast<int32_t>(r) << 5) >> 7);
    g = static_cast<uint32_t>((static_cast<int32_t>(g) << 5) >> 7);
    b = static_cast<uint32_t>((static_cast<int32_t>(b) << 5) >> 7);
  }
  const uint32_t b_hi = (b & 0xffffU) | 0x8000U;
  const uint64_t col64 = (static_cast<uint64_t>(b_hi) << 16U) |
                         (static_cast<uint64_t>(g & 0xffffU) << 8U) |
                         static_cast<uint64_t>(r & 0xffffU);
  wr_u32(o, 0x68U, static_cast<uint32_t>(col64 & 0xffffffffULL));
  wr_u32(o, 0x6cU, static_cast<uint32_t>(col64 >> 32U));

  const uint32_t tracks2[1 * 3] = {
    7U, cl_ptr32_encode(kHudTrack005b37e0_0), 3U,
  };
  const uint32_t hdr2[3] = { cl_ptr32_encode(tracks2), 120U, 1U };
  if (CL_Anim_EvalLinearTrackList(hdr2, static_cast<int32_t>(o[0x21]), o + 0x24U)) {
    ++o[0x21];
  } else {
    o[0x21] = 0U;
  }

  if (*menu_slot_u8(0x00ad2ecaU) == 0U) {
    o[0x70] = 0U;
    o[0x71] = 0xffU;
    return;
  }
  int32_t lvl = 3 - (static_cast<int32_t>(rd_i16(o, 0x4aU)) / 25);
  if (lvl < 0) lvl = 0;
  o[0x70] = static_cast<uint8_t>(lvl);
  const uint8_t a71 = static_cast<uint8_t>(o[0x71] + 0xf8U);
  o[0x71] = (a71 < 0x60U) ? 0x60U : a71;
}

// 0x0040f5a0 FUN_0040f5a0 (CL_Hud_UpdateSiegGauges0040f5a0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Hud_UpdateSiegGauges0040f5a0(void* work_v, const void* player0) {
  CL_Hud_UpdateSiegLegionIcon0040f5d0(work_v);
  CL_Hud_UpdateHpGauge0040f6c0(work_v, player0);
  CL_Hud_UpdateSpGauge0040f770(work_v);
  CL_Hud_UpdateLegionAura0040f870(work_v);
}

// 0x00412590 FUN_00412590 (CL_Hud_UpdateArciaGauges00412590)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Hud_UpdateArciaGauges00412590(void* work_v, const void* player0) {
  uint8_t* o = static_cast<uint8_t*>(work_v);
  const uint8_t* mc = mc_u8();
  CL_Hud_UpdateHpGauge0040f6c0(o, player0);

  int16_t max_b = static_cast<int16_t>(mc[0x13U]);
  int16_t cur_b = static_cast<int16_t>(mc[0x12U]);
  if (max_b < 0) max_b = 0;
  else if (max_b > 10) max_b = 10;
  if (cur_b < 0) cur_b = 0;
  else if (cur_b > max_b) cur_b = max_b;

  if (*menu_slot_u8(0x00ad2e91U) == 0U) {
    o[0x48] = 0U;
    o[0x49] = 0U;
  } else if (o[0x48] != 1U) {
    o[0x48] = 1U;
    o[0x49] = 0x80U;
  } else if (o[0x49] > 0U) {
    o[0x49] = static_cast<uint8_t>(o[0x49] - 4U);
  }

  wr_i16(o, 0x4eU, max_b);
  switch (o[0x4a]) {
    case 0U: {
      const int16_t c4c = rd_i16(o, 0x4cU);
      if (cur_b < c4c) {
        wr_i16(o, 0x4cU, static_cast<int16_t>(c4c - 1));
        o[0x4a] = 1U;
        o[0x4b] = 0x80U;
      } else if (cur_b > c4c) {
        o[0x4a] = 2U;
        o[0x4b] = 0x80U;
      }
      break;
    }
    case 1U:
      o[0x4b] = static_cast<uint8_t>(o[0x4b] - 0x10U);
      if (o[0x4b] == 0U) o[0x4a] = 0U;
      break;
    case 2U:
      o[0x4b] = static_cast<uint8_t>(o[0x4b] - 0x10U);
      if (o[0x4b] == 0U) {
        wr_i16(o, 0x4cU, static_cast<int16_t>(rd_i16(o, 0x4cU) + 1));
        o[0x4a] = 0U;
      }
      break;
    default:
      break;
  }
}

// 0x0040f350 FUN_0040f350 (CL_Hud_UpdatePlayerGauges0040f350)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Hud_UpdatePlayerGauges0040f350(void* work_v, const void* player0) {
  uint8_t* o = static_cast<uint8_t*>(work_v);
  CL_Hud_TickAnimSlot(o + 0x14U);
  const uint32_t m = o[0x09U];
  wr_i32(o, 0x0cU, CL_Hud_ApproachI32(rd_i32(o, 0x0cU), kHudHpPos_005b2698[m][0], 0));
  wr_i32(o, 0x10U, CL_Hud_ApproachI32(rd_i32(o, 0x10U), kHudHpPos_005b2698[m][1], 128));
  if (mc_u8()[0x0eU] == 0U) {
    CL_Hud_UpdateSiegGauges0040f5a0(o, player0);
  } else {
    CL_Hud_UpdateArciaGauges00412590(o, player0);
  }
}

// 0x00412990 FUN_00412990 (CL_Hud_UpdateScorePos00412990)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Hud_UpdateScorePos00412990(void* work_v) {
  uint8_t* o = static_cast<uint8_t*>(work_v);
  const uint32_t m0 = o[0x78U];
  wr_i32(o, 0x7cU, CL_Hud_ApproachI32(rd_i32(o, 0x7cU), kHudExpPos_005b26b0[m0][0], 128));
  wr_i32(o, 0x80U, CL_Hud_ApproachI32(rd_i32(o, 0x80U), kHudExpPos_005b26b0[m0][1], 0));
  const uint32_t m1 = o[0x79U];
  wr_i32(o, 0x94U, CL_Hud_ApproachI32(rd_i32(o, 0x94U), kHudSubPos_005b26f0[m1][0], 128));
  wr_i32(o, 0x98U, CL_Hud_ApproachI32(rd_i32(o, 0x98U), kHudSubPos_005b26f0[m1][1], 0));
}

// 0x00412a30 FUN_00412a30 (CL_Hud_UpdateExpPopups00412a30)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Hud_UpdateExpPopups00412a30(void* work_v) {
  uint8_t* o = static_cast<uint8_t*>(work_v);
  const uint8_t* mc = mc_u8();
  const uint32_t cid0 = mc[0x0eU];
  const uint32_t exp0 = rd_u32(mc, 0x64U + static_cast<size_t>(cid0) * 0x18U);
  if (exp0 != rd_u32(o, 0xb0U)) {
    wr_u32(o, 0xb0U, exp0);
    wr_u32(o, 0xa8U, 0x3f99999aU);
  }
  const float s0 = rd_f32(o, 0xa8U) - 0.03999999910593033f;
  wr_f32(o, 0xa8U, s0);
  if (s0 < 1.0f) wr_f32(o, 0xa8U, 1.0f);

  const uint32_t cid1 = mc[0x0eU];
  const uint32_t exp1 = rd_u32(mc, 0x68U + static_cast<size_t>(cid1) * 0x18U);
  if (exp1 != rd_u32(o, 0xb4U)) {
    wr_u32(o, 0xb4U, exp1);
    wr_u32(o, 0xacU, 0x3f99999aU);
  }
  const float s1 = rd_f32(o, 0xacU) - 0.03999999910593033f;
  wr_f32(o, 0xacU, s1);
  if (s1 < 1.0f) wr_f32(o, 0xacU, 1.0f);
}

// 0x00412cb0 FUN_00412cb0 (CL_Hud_SetComboDirty00412cb0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Hud_SetComboDirty00412cb0(void* work_v) {
  static_cast<uint8_t*>(work_v)[0xa3U] = 1U;
}

// 0x00412ae0 FUN_00412ae0 (CL_Hud_UpdateComboCounter00412ae0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Hud_UpdateComboCounter00412ae0(void* work_v) {
  uint8_t* o = static_cast<uint8_t*>(work_v);
  if (o[0xa0U] == 0U) {
    wr_i32(o, 0x84U, -2048);
    wr_i32(o, 0x88U, 3600);
    o[0xa1U] = 0U;
    wr_f32(o, 0xa4U, 1.0f);
    const uint16_t hits = rd_u16(menu_slot_u8(0x00ad63c0U), 0U);
    if (hits != rd_u16(o, 0x9cU) && hits > 1U) {
      wr_u16(o, 0x9eU, hits);
      o[0xa0U] = 0x3cU;
      wr_f32(o, 0xa4U, 1.0f);
      CL_Hud_SetComboDirty00412cb0(o);
    }
    wr_u16(o, 0x9cU, rd_u16(menu_slot_u8(0x00ad63c0U), 0U));
    return;
  }
  const uint16_t prev = rd_u16(o, 0x9cU);
  const uint16_t hits = rd_u16(menu_slot_u8(0x00ad63c0U), 0U);
  if (hits != prev && hits > 1U) {
    wr_u16(o, 0x9eU, hits);
    o[0xa0U] = 0x3cU;
    if (prev < 2U) {
      wr_i32(o, 0x84U, -2048);
      wr_i32(o, 0x88U, 3600);
    }
    CL_Hud_SetComboDirty00412cb0(o);
    if (rd_i32(o, 0x84U) == 0) {
      wr_u32(o, 0xa4U, 0x3fb33333U);
    }
  }
  --o[0xa0U];
  wr_i32(o, 0x84U, CL_Hud_ApproachI32(rd_i32(o, 0x84U), 0, 256));
  wr_i32(o, 0x88U, CL_Hud_ApproachI32(rd_i32(o, 0x88U), 3600, 0));
  o[0xa1U] = (o[0xa0U] < 0x10U)
      ? static_cast<uint8_t>(static_cast<uint32_t>(o[0xa0U]) * 7U)
      : 0x80U;
  const float sc = rd_f32(o, 0xa4U) - 0.03999999910593033f;
  wr_f32(o, 0xa4U, sc);
  if (sc < 1.0f) {
    wr_f32(o, 0xa4U, 1.0f);
  }
  wr_u16(o, 0x9cU, rd_u16(menu_slot_u8(0x00ad63c0U), 0U));
}

// 0x00412960 FUN_00412960 (CL_Hud_UpdateScoreAndCombo00412960)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Hud_UpdateScoreAndCombo00412960(void* work_v) {
  CL_Hud_UpdateScorePos00412990(work_v);
  if (CL_GLOBAL_VAR(uint8_t, g_FadeReqType, 0x00ad0400) == 0U) {
    CL_Hud_UpdateExpPopups00412a30(work_v);
    CL_Hud_UpdateComboCounter00412ae0(work_v);
  }
}

// 0x004135d0 FUN_004135d0 (CL_Hud_UpdateBossPos004135d0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Hud_UpdateBossPos004135d0(void* work_v) {
  uint8_t* o = static_cast<uint8_t*>(work_v);
  const uint32_t m = o[0xb8U];
  wr_i32(o, 0xbcU, CL_Hud_ApproachI32(rd_i32(o, 0xbcU), kHudBossPos_005b2708[m][0], 0));
  wr_i32(o, 0xc0U, CL_Hud_ApproachI32(rd_i32(o, 0xc0U), kHudBossPos_005b2708[m][1], 48));
}

// 0x00413630 FUN_00413630 (CL_Hud_UpdateBossHp00413630)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Hud_UpdateBossHp00413630(void* work_v) {
  uint8_t* o = static_cast<uint8_t*>(work_v);
  const int16_t hp_in = rd_i16(menu_slot_u8(0x00ad6150U), 0U);
  if (hp_in < rd_i16(o, 0xc8U)) {
    CL_Hud_SetAnimPreset(o + 0xc4U, 2);
  }
  if (*menu_slot_u8(0x00ad6148U) == 2U) {
    wr_i16(o, 0xceU, rd_i16(menu_slot_u8(0x00ad6152U), 0U));
  }
  int16_t cur = rd_i16(o, 0xc8U);
  const int16_t tgt = rd_i16(menu_slot_u8(0x00ad6150U), 0U);
  if (tgt > cur) {
    cur = static_cast<int16_t>(cur + 0x1e);
    if (cur > tgt) cur = tgt;
    wr_i16(o, 0xc8U, cur);
    wr_i16(o, 0xcaU, cur);
  } else {
    wr_i16(o, 0xc8U, tgt);
  }
  cur = rd_i16(o, 0xc8U);
  const int16_t tr = rd_i16(o, 0xcaU);
  if (cur == tr) {
    o[0xccU] = 0x2dU;
    return;
  }
  if (o[0xccU] != 0U) {
    --o[0xccU];
    return;
  }
  int16_t nt = static_cast<int16_t>(tr - 10);
  if (nt < cur) nt = cur;
  wr_i16(o, 0xcaU, nt);
}

// 0x004135a0 FUN_004135a0 (CL_Hud_UpdateBossGauge004135a0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Hud_UpdateBossGauge004135a0(void* work_v) {
  if (*menu_slot_u8(0x00ad6148U) == 0U) return;
  uint8_t* o = static_cast<uint8_t*>(work_v);
  CL_Hud_TickAnimSlot(o + 0xc4U);
  CL_Hud_UpdateBossPos004135d0(o);
  CL_Hud_UpdateBossHp00413630(o);
}

// 0x00413700 FUN_00413700 (CL_Hud_IsBossGaugeVisible00413700)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_Hud_IsBossGaugeVisible00413700(const void* work_v) {
  if (*menu_slot_u8(0x00ad6148U) == 0U) return 0;
  const uint8_t* o = static_cast<const uint8_t*>(work_v);
  if (rd_i16(o, 0xcaU) > 0 || rd_i16(o, 0xc8U) > 0) return 1;
  return 0;
}

// 0x0040efc0 FUN_0040efc0 (CL_Hud_Update0040efc0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Hud_Update0040efc0(void* player0) {
  uint8_t* w = reinterpret_cast<uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_HudWork00673328, 0x00673328));
  if (*menu_slot_u8(0x00ad6384U) != 0U || w[1] != 0U) return;

  CL_Hud_TickAutoHide0040f150(w, player0);

  CLMinimapWork_00673410* mm = minimap_work();
  const uint8_t* cfg = reinterpret_cast<const uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_GameConfig, 0x00ad0410));
  if (CL_GLOBAL_VAR(uint8_t, g_FadeReqType, 0x00ad0400) != 0U &&
      CL_GLOBAL_VAR(uint32_t, g_PauseMenuDelay_00675564, 0x00675564) == 0U) {
    w[0x78U] = 0U;
    w[0xb8U] = 0U;
    w[0x09U] = static_cast<uint8_t>((~w[2] >> 2U) & 1U);
    mm->mode = 0U;
    w[0x08U] = 0U;
    w[0x79U] = 0U;
  } else {
    w[0x09U] = 1U;
    w[0x78U] = 1U;
    w[0xb8U] = 1U;
    mm->mode = 1U;
    w[0x08U] = 1U;
    w[0x79U] = 1U;
    if (w[2] != 0U) {
      w[0x09U] = 0U;
      w[0x78U] = 0U;
      w[0xb8U] = 0U;
      mm->mode = 0U;
      w[0x08U] = 0U;
      w[0x79U] = 0U;
    }
    if (cfg[0x11U] == 2U) mm->mode = 0U;
    if (cfg[0x13U] == 1U) w[0x78U] = 0U;
    if (CL_Hud_IsBossGaugeVisible00413700(w) == 0) w[0xb8U] = 0U;
    if (cfg[0x12U] == 1U) w[0x08U] = 0U;
    if (cfg[0x14U] == 1U) w[0x79U] = 0U;
  }

  CL_Hud_UpdatePlayerGauges0040f350(w, player0);
  CL_Hud_UpdateScoreAndCombo00412960(w);
  CL_Hud_UpdateBossGauge004135a0(w);
  minimap_update_00414090(w, static_cast<const uint8_t*>(player0));

  CL_GLOBAL_VAR(uint32_t, g_HudDrawPlayerPtr_006733f8, 0x006733f8) = cl_ptr32_encode(player0);
  CL_GLOBAL_VAR(uint8_t,  g_HudDrawActive_00673400, 0x00673400) = 1U;
  CL_GLOBAL_VAR(uint32_t, g_HudDrawWorkPtr_006733fc, 0x006733fc) = cl_ptr32_encode(w);
}

// 0x0041bcb0 FUN_0041bcb0 (CL_Hud_ClearPosPair)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Hud_ClearPosPair(uint8_t* obj) {
  uint32_t z = 0U;
  std::memcpy(obj + 0x0cU, &z, 4U);
  std::memcpy(obj + 0x08U, &z, 4U);
}

// 0x00484a00 FUN_00484a00 (CL_NowLoading_FreeTex)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_NowLoading_FreeTex(void) {
  uintptr_t& h = CL_GLOBAL_VAR(uintptr_t, g_NowLoadingTexHandle_00694d8c, 0x00694d8c);
  if (h != 0) {
    CL_2DTex_FreeHandle(h);
    h = 0;
  }
}

// 0x00417590 FUN_00417590 (CL_HudMsgBanner_Reset)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_HudMsgBanner_Reset(void) {
  uint8_t* st = CL_GLOBAL_PTR(uint8_t, g_HudMsgBannerState_00673b60, 0x00673b60);
  std::memset(st, 0, 0x26U * 4U);
  st[0] = 0xffU;
}

// ============================================================================
// Batch 131a: HUD Cockpit & Minimap Leaf Draw Helpers (18 functions)
// ============================================================================

namespace {

// 0x005b2698: 20 pairs of (x_fp4, y_fp4) HUD slide targets & step speeds
static const int32_t kHudPosTable_005b2698[20][2] = {
  {   256, -1792 }, {   256,   256 }, {     0,   128 },
  { -2048,  2320 }, {     0,  2320 }, {   128,     0 },
  { -2048,  3600 }, {     0,  3600 }, {   256,     0 },
  {  2208,  3600 }, {   136,     0 },
  { -1504,  6304 }, {   544,   384 }, {   128,     0 },
  {   704,  7520 }, {   704,  6400 }, {     0,    48 },
  {  6880,  -832 }, {  6880,  1216 }, {     0,   128 },
};

// 0x005b24b0..0x005b24e7: Boss HP multi-layer bar RGB colors & trail flash colors.
// Low DWORD projections: 0x00413b48/0x00413b56 index HP colors at stride8;
// 0x00413b87 indexes the two flash colors at stride8.
static const uint32_t kBossHpColors_005b24b0[5] = {
  0x00000000U, 0x0040c0c0U, 0x0080e080U, 0x00e08080U, 0x00c040c0U,
};
static const uint32_t kBossTrailColors_005b24d8[2] = {
  0x00ffffffU, 0x000000c0U,
};

// 0x005b2738: Permanent UI texture atlas rects (136 entries x 6 i32: u0, v0, u1, v1, slot, pad)
static const int32_t kPermAtlasRects_005b2738[136][6] = {
  {0, 512, 768, 1280, 0, 0}, {768, 512, 1536, 1280, 0, 0},
  {0, 0, 1280, 256, 0, 0}, {1536, 512, 1920, 1024, 0, 0},
  {2048, 0, 2560, 640, 0, 0}, {2560, 0, 3072, 640, 0, 0},
  {3072, 0, 3584, 640, 0, 0}, {3584, 0, 4096, 640, 0, 0},
  {2048, 640, 2560, 1152, 0, 0}, {2560, 640, 3072, 1152, 0, 0},
  {3072, 640, 3584, 1152, 0, 0}, {3584, 640, 4096, 1152, 0, 0},
  {2816, 0, 4096, 1280, 1, 0}, {1792, 0, 2816, 1280, 1, 0},
  {1792, 1280, 2688, 1792, 1, 0}, {1280, 384, 1792, 896, 1, 0},
  {2688, 1280, 4096, 2048, 1, 0}, {0, 1536, 896, 1920, 1, 0},
  {0, 1152, 896, 1536, 1, 0}, {1152, 896, 1792, 1664, 1, 0},
  {0, 768, 1024, 1152, 1, 0}, {0, 0, 1408, 384, 1, 0},
  {0, 384, 1280, 768, 1, 0}, {1408, 0, 1792, 384, 1, 0},
  {256, 0, 768, 256, 2, 0}, {0, 0, 256, 384, 2, 0},
  {2816, 0, 4096, 1280, 3, 0}, {0, 0, 1024, 512, 3, 0},
  {1024, 0, 2048, 512, 3, 0}, {0, 512, 1024, 896, 3, 0},
  {1024, 512, 2048, 896, 3, 0}, {2304, 0, 2816, 256, 3, 0},
  {2048, 0, 2304, 384, 3, 0}, {0, 0, 512, 512, 4, 0},
  {0, 0, 512, 512, 5, 0}, {512, 0, 1024, 640, 4, 0},
  {512, 0, 1024, 640, 5, 0}, {2048, 0, 3072, 512, 6, 0},
  {1472, 256, 2048, 512, 6, 0}, {1152, 0, 2048, 256, 6, 0},
  {512, 0, 1152, 384, 6, 0}, {1472, 512, 3072, 832, 6, 0},
  {1472, 832, 3072, 1152, 6, 0}, {256, 1152, 4096, 1536, 6, 0},
  {3072, 128, 4096, 1152, 6, 0}, {448, 384, 1472, 768, 6, 0},
  {192, 768, 1472, 1152, 6, 0}, {0, 1536, 4096, 2048, 6, 0},
  {0, 0, 2048, 128, 7, 0}, {0, 128, 1920, 256, 7, 0},
  {0, 256, 1792, 768, 7, 0}, {0, 5888, 8192, 6144, 8, 0},
  {0, 0, 8192, 5888, 8, 0}, {0, 6144, 4096, 6656, 8, 0},
  {4096, 6144, 6144, 6400, 8, 0}, {6784, 256, 7168, 512, 9, 0},
  {5504, 1536, 8192, 1712, 9, 0}, {0, 384, 3072, 3200, 9, 0},
  {0, 3776, 3072, 4032, 9, 0}, {0, 4032, 3072, 4288, 9, 0},
  {6144, 1408, 6656, 1504, 9, 0}, {5888, 1408, 6144, 1504, 9, 0},
  {5376, 3456, 6144, 3712, 9, 0}, {6784, 0, 7168, 256, 9, 0},
  {0, 0, 6400, 384, 9, 0}, {3072, 3456, 5376, 4224, 9, 0},
  {0, 7808, 4096, 8192, 9, 0}, {4096, 7808, 8192, 8192, 9, 0},
  {6400, 0, 6592, 384, 9, 0}, {6592, 0, 6784, 384, 9, 0},
  {6656, 1024, 6912, 1536, 9, 0}, {6912, 1024, 7168, 1536, 9, 0},
  {3072, 384, 6528, 1408, 9, 0}, {6528, 384, 6656, 480, 9, 0},
  {6656, 384, 6784, 480, 9, 0}, {0, 3200, 3072, 3776, 9, 0},
  {3072, 1408, 5504, 3456, 9, 0}, {2304, 4288, 4608, 4544, 9, 0},
  {6144, 4352, 8192, 4608, 9, 0}, {7168, 0, 7680, 512, 9, 0},
  {7680, 0, 8192, 512, 9, 0}, {7680, 512, 8192, 1024, 9, 0},
  {7168, 512, 7680, 1024, 9, 0}, {7680, 1024, 8192, 1536, 9, 0},
  {7168, 1024, 7680, 1536, 9, 0}, {6656, 512, 7168, 1024, 9, 0},
  {6144, 2560, 8192, 2816, 9, 0}, {6144, 2816, 8192, 3072, 9, 0},
  {6144, 3584, 8192, 3840, 9, 0}, {6144, 3840, 8192, 4096, 9, 0},
  {6144, 3072, 8192, 3328, 9, 0}, {6144, 4096, 8192, 4352, 9, 0},
  {6144, 3328, 8192, 3584, 9, 0}, {5760, 2944, 5952, 3328, 9, 0},
  {5952, 2944, 6144, 3328, 9, 0}, {0, 7552, 4096, 7808, 9, 0},
  {4096, 7552, 8192, 7808, 9, 0}, {0, 7296, 4096, 7552, 9, 0},
  {4096, 7296, 8192, 7552, 9, 0}, {0, 7040, 4096, 7296, 9, 0},
  {4096, 7040, 8192, 7296, 9, 0}, {0, 6784, 4096, 7040, 9, 0},
  {4096, 6784, 8192, 7040, 9, 0}, {0, 6528, 4096, 6784, 9, 0},
  {4096, 6528, 8192, 6784, 9, 0}, {0, 5248, 4096, 5504, 9, 0},
  {4320, 5248, 6368, 5504, 9, 0}, {4320, 4992, 6368, 5248, 9, 0},
  {4320, 4736, 6368, 4992, 9, 0}, {5632, 2560, 6144, 2944, 9, 0},
  {6528, 5664, 8192, 5952, 9, 0}, {6528, 5376, 8192, 5664, 9, 0},
  {6368, 4992, 8192, 5376, 9, 0}, {6368, 4608, 8192, 4992, 9, 0},
  {5632, 1792, 8192, 2560, 9, 0}, {5504, 1408, 5888, 1536, 9, 0},
  {0, 4288, 2304, 4576, 9, 0}, {0, 4576, 3840, 4816, 9, 0},
  {0, 5504, 6400, 6016, 9, 0}, {0, 6016, 6400, 6528, 9, 0},
  {0, 0, 4096, 4096, 10, 0}, {0, 0, 1536, 1536, 11, 0},
  {1536, 0, 3072, 1536, 11, 0}, {3072, 0, 4608, 1536, 11, 0},
  {4608, 0, 6144, 1536, 11, 0}, {6144, 0, 7680, 1536, 11, 0},
  {0, 1536, 1536, 3072, 11, 0}, {1536, 1536, 3072, 3072, 11, 0},
  {3072, 1536, 4608, 3072, 11, 0}, {4608, 1536, 6144, 3072, 11, 0},
  {6144, 1536, 7680, 3072, 11, 0}, {0, 3072, 1536, 4608, 11, 0},
  {1536, 3072, 3072, 4608, 11, 0}, {3072, 3072, 4608, 4608, 11, 0},
  {4608, 3072, 6144, 4608, 11, 0}, {6144, 3072, 7680, 4608, 11, 0},
};

} // namespace

// 0x004123a0 FUN_004123a0 (CL_Hud_IsPosAtPreset004123a0)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_Hud_IsPosAtPreset004123a0(const int32_t* pos, int32_t preset_idx) {
  if (pos[0] != kHudPosTable_005b2698[preset_idx][0]) return 0;
  if (pos[1] != kHudPosTable_005b2698[preset_idx][1]) return 0;
  return 1;
}

// 0x004124f0 FUN_004124f0 (CL_Hud_ZeroPair004124f0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Hud_ZeroPair004124f0(const void* unused_slot, int32_t* out_a, int32_t* out_b) {
  (void)unused_slot;
  *out_a = 0;
  *out_b = 0;
}

// 0x00412330 FUN_00412330 (CL_Hud_LerpRectX00412330)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_Hud_LerpRectX00412330(const int32_t* rect, float t) {
  const int32_t x0 = rect[0] >> 4;
  const int32_t x1 = (rect[2] >> 4) - 1;
  int32_t v = static_cast<int32_t>(static_cast<float>(x1 - x0) * t) + x0;
  if (v < x0) v = x0;
  if (v > x1) v = x1;
  return v << 4;
}

// 0x00412f40 FUN_00412f40 (CL_Hud_DrawClearTime00412f40)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Hud_DrawClearTime00412f40(const void* work_v) {
  const uint8_t* w = static_cast<const uint8_t*>(work_v);
  const int32_t* pos = reinterpret_cast<const int32_t*>(w + 0x94U);
  if (CL_Hud_IsPosAtPreset004123a0(pos, 0xb) != 0) return;
  const uint32_t frames = rd_u32(mc_u8(), 0x88U);
  const uint32_t secs = (frames / 60U) % 60U;
  const uint32_t mins = (frames / 3600U) % 60U;
  const uint32_t hrs  = frames / 216000U;
  char* txt = CL_Str_FormatTemp("TIME %3d'%02d'%02d", hrs, mins, secs);
  CL_Font_DrawStringEx(0, pos[0], pos[1], 0U, 0x80544640U, 0U, txt, 0U);
}

// 0x00412fd0 FUN_00412fd0 (CL_Hud_DrawScaledDigits00412fd0)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_Hud_DrawScaledDigits00412fd0(
    int32_t pkt, int32_t x_fp4, int32_t y_fp4, int32_t value,
    uint32_t color_lo, uint32_t color_hi, int32_t unused6,
    int32_t rect_idx, float scale, uint8_t flags) {
  (void)color_hi;
  (void)unused6;
  char* buf = CL_GLOBAL_PTR(char, g_HudNumFmtBuf_00631000, 0x00631000);
  std::snprintf(buf, 0x100U, "%d", value);
  const int32_t len = static_cast<int32_t>(std::strlen(buf));
  const int32_t* r = kPermAtlasRects_005b2738[rect_idx];
  const int32_t glyph_w = (r[2] - r[0]) / 10;
  const float f_gw = static_cast<float>(glyph_w);
  if ((flags & 1U) != 0U) {
    x_fp4 -= glyph_w * len;
  }
  const int32_t h_fp4 = r[3] - r[1];
  float in_pts[8] = {
    static_cast<float>(x_fp4), static_cast<float>(y_fp4), 0.0f, 1.0f,
    0.0f, static_cast<float>(y_fp4) + static_cast<float>(h_fp4), 0.0f, 1.0f,
  };
  float tr[4] = {
    -(static_cast<float>(len) * f_gw * 0.5f + static_cast<float>(x_fp4)),
    static_cast<float>(-y_fp4 - (h_fp4 / 2)),
    0.0f,
    1.0f,
  };
  const float sc[4] = { scale, scale, 0.0f, 1.0f };
  CL_TempMat_Identity();
  CL_TempMat_AddTranslation(tr);
  CL_TempMat_Scale(sc);
  tr[0] = -tr[0];
  tr[1] = -tr[1];
  CL_TempMat_AddTranslation(tr);
  if (scale != 1.0f) {
    CL_Gs_ApplyFilterState(0x60ULL);
  }
  CL_D3D_Apply2DFlags(0x156U);
  (void)CL_PermTex_BindSlot(static_cast<uint32_t>(r[4]));
  CL_D3D_ApplyTexBlend(0);
  CL_Gs_ApplyClampState(0xaULL);
  CL_2D_BeginBatch(4U, 4);

  const char* p = buf;
  if (*p != '\0') {
    const float cr = static_cast<float>(color_lo & 0xffU) * 0.0078125f;
    const float cg = static_cast<float>((color_lo >> 8) & 0xffU) * 0.0078125f;
    const float cb = static_cast<float>((color_lo >> 16) & 0xffU) * 0.0078125f;
    const float ca = static_cast<float>((color_lo >> 24) & 0xffU) * 0.0078125f;
    do {
      in_pts[4] = in_pts[0] + f_gw;
      float out_pts[8]{};
      CL_TempMat_TransformVec4Array(out_pts, in_pts, 2);
      const int32_t digit = static_cast<int32_t>(static_cast<signed char>(*p)) - 0x30;
      const int32_t u0_base = r[0] + digit * glyph_w;
      const int32_t u1_base = u0_base + glyph_w;
      float v[18]{};
      v[3] = cr; v[4] = cg; v[5] = cb; v[6] = ca;
      v[12] = cr; v[13] = cg; v[14] = cb; v[15] = ca;
      v[0] = (out_pts[0] - 8.0f) * 0.0625f;
      v[1] = (out_pts[1] - 8.0f) * 0.0625f;
      v[2] = CL_ConvertDepthIndexToZ(0x100);
      v[9] = (out_pts[4] - 8.0f) * 0.0625f;
      v[10] = (out_pts[5] - 8.0f) * 0.0625f;
      v[11] = CL_ConvertDepthIndexToZ(0x100);
      v[8] = static_cast<float>(r[1]) * 0.0625f;
      v[17] = static_cast<float>(r[3]) * 0.0625f;
      if (rect_idx == 2) {
        if (digit == 6) {
          v[7] = static_cast<float>(u0_base + 8) * 0.0625f;
          v[16] = static_cast<float>(u1_base + 8) * 0.0625f;
        } else {
          v[7] = static_cast<float>(u0_base + 4) * 0.0625f;
          v[16] = static_cast<float>(u1_base - 4) * 0.0625f;
        }
        (void)CL_2D_EmitVerticesScaled(4, 4, v, 2, 0U);
      } else {
        v[7] = static_cast<float>(u0_base) * 0.0625f;
        v[16] = static_cast<float>(u1_base) * 0.0625f;
        (void)CL_2D_EmitVerticesScaled(4, 4, v, 2, 1U);
      }
      in_pts[0] = in_pts[4];
      ++p;
    } while (*p != '\0');
  }
  CL_2D_FlushBatch();
  CL_Gs_ApplyFilterState(0ULL);
  CL_Gs_ApplyClampState(5ULL);
  return pkt;
}

// 0x00413be0 FUN_00413be0 (CL_Hud_DrawBossBarSeg00413be0)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_Hud_DrawBossBarSeg00413be0(
    int32_t pkt, int32_t x0, int32_t x1, int32_t y_base, uint32_t color_lo, uint32_t color_hi) {
  (void)color_hi;
  if (x0 == x1) return pkt;
  CL_D3D_Apply2DFlags(0x146U);
  const float cr = static_cast<float>(color_lo & 0xffU) * 0.003921568859368563f;
  const float cg = static_cast<float>((color_lo >> 8) & 0xffU) * 0.003921568859368563f;
  const float cb = static_cast<float>((color_lo >> 16) & 0xffU) * 0.003921568859368563f;
  const float ca = static_cast<float>((color_lo >> 24) & 0xffU) * 0.0078125f;
  float v[18]{};
  v[0] = static_cast<float>(x0 - 8) * 0.0625f;
  v[1] = static_cast<float>(y_base + 0xf0) * 0.0625f;
  v[2] = CL_ConvertDepthIndexToZ(0x100);
  v[3] = cr; v[4] = cg; v[5] = cb; v[6] = ca;
  v[7] = 0.0f; v[8] = 0.0f;
  v[9] = static_cast<float>(x1 - 8) * 0.0625f;
  v[10] = static_cast<float>(y_base + 0x150) * 0.0625f;
  v[11] = CL_ConvertDepthIndexToZ(0x100);
  v[12] = cr; v[13] = cg; v[14] = cb; v[15] = ca;
  v[16] = 0.0f; v[17] = 0.0f;
  (void)CL_2D_EmitVerticesScaled(4, 4, v, 2, 1U);
  return pkt;
}

// 0x00413dd0 FUN_00413dd0 (CL_Hud_WriteZMaskRect00413dd0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Hud_WriteZMaskRect00413dd0(uint32_t rect_lo, uint32_t rect_hi, int32_t z_idx) {
  CL_D3D_Apply2DFlags(0x146U);
  hud_set_rs(0x13U, 1U);
  hud_set_rs(0x14U, 2U);
  hud_set_rs(0x0eU, 1U);
  hud_set_rs(0x1bU, 1U);
  hud_set_rs(0x0fU, 1U);
  hud_set_rs(0x19U, 3U);
  hud_set_rs(0x18U, 0U);
  float v[18]{};
  v[0] = static_cast<float>((rect_lo & 0xffffU) << 4) * 0.0625f;
  v[1] = static_cast<float>((rect_hi & 0xffffU) << 4) * 0.0625f;
  v[2] = CL_ConvertDepthIndexToZ(z_idx);
  v[9] = static_cast<float>(((rect_lo >> 16) & 0xffffU) << 4) * 0.0625f;
  v[10] = static_cast<float>(((rect_hi >> 16) & 0xffffU) << 4) * 0.0625f;
  v[11] = CL_ConvertDepthIndexToZ(z_idx);
  CL_2DTex_Bind(0U);
  (void)CL_2D_EmitVerticesScaled(4, 4, v, 2, 0U);
  hud_set_rs(0x13U, 5U);
  hud_set_rs(0x14U, 6U);
  hud_set_rs(0x0eU, 0U);
  hud_set_rs(0x1bU, 1U);
  hud_set_rs(0x0fU, 0U);
  hud_set_rs(0x19U, 8U);
  hud_set_rs(0x18U, 0U);
}

// 0x00414fd0 FUN_00414fd0 (CL_Minimap_BuildTileBasis00414fd0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Minimap_BuildTileBasis00414fd0(const void* mm_v, float* out_basis12) {
  const CLMinimapWork_00673410* mm = static_cast<const CLMinimapWork_00673410*>(mm_v);
  const float scale0[4] = { mm->scale, 0.0f, mm->scale, 1.0f };
  const float scale1[4] = { 1.0f, 0.0f, 1.166666030883789f, 1.0f };
  CL_TempMat_Identity();
  CL_TempMat_Scale(scale0);
  float yaw = mm->yaw;
  if (yaw > 3.1415927410125732f) {
    yaw -= 6.2831854820251465f;
  } else if (yaw < -3.1415927410125732f) {
    yaw += 6.2831854820251465f;
  }
  CL_TempMat_MulRotY(yaw);
  CL_TempMat_Scale(scale1);
  const float in_pts[12] = {
    (static_cast<float>(mm->tile_x0 << 4) - mm->px) * 16.0f, 0.0f,
    (static_cast<float>(mm->tile_y0 << 4) - mm->py) * 16.0f, 1.0f,
    256.0f, 0.0f,   0.0f, 1.0f,
      0.0f, 0.0f, 256.0f, 1.0f,
  };
  CL_TempMat_TransformVec4Array(out_basis12, in_pts, 3);
  out_basis12[0] += static_cast<float>(mm->cx16) - 8.0f;
  out_basis12[2] += static_cast<float>(mm->cy16) - 8.0f;
}

// 0x00415130 FUN_00415130 (CL_Minimap_DrawAllMarkers00415130)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Minimap_DrawAllMarkers00415130(void* mm_v, const void* player0) {
  CL_Minimap_SetZTest(3);
  hud_set_rs(0x16U, 1U);
  CL_D3D_Apply2DFlags(0x106U);
  CL_2D_BeginBatch(1U, 3);
  CL_Minimap_BuildMatrices(mm_v);

  uint8_t* mm_u8 = static_cast<uint8_t*>(mm_v);
  const uint8_t* p0 = static_cast<const uint8_t*>(player0);
  const uint32_t cell_h = rd_u32(p0, 0x18U);
  if (cell_h != 0U) { /* 0x415181: test %esi,%esi; je 0x4151b9 */
    uint8_t* cell = cl_ptr32_decode<uint8_t>(cell_h);
    for (int32_t k = 0; k < 9; ++k) {
      CL_Minimap_DrawCellActors(mm_v, cell, 0);
      CL_Minimap_DrawCellActors(mm_v, cell, 1);
      CL_Minimap_DrawCellActors(mm_v, cell, 5);
      cell += static_cast<int32_t>(kMinimapCellWalk_005984a2[k]) * 0xa0;
    }
  }

  const int32_t extra_cnt = rd_i32(mm_u8, 0x19cU);
  float pos[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
  for (int32_t i = 0; i < extra_cnt; ++i) {
    pos[0] = rd_f32(mm_u8, 0x1a0U + static_cast<size_t>(i) * 8U);
    pos[2] = rd_f32(mm_u8, 0x1a4U + static_cast<size_t>(i) * 8U);
    CL_Minimap_DrawDotMarker(mm_v, 2, pos, 0x65);
  }
  wr_i32(mm_u8, 0x19cU, 0);

  const uint32_t* door_ptrs = reinterpret_cast<const uint32_t*>(menu_slot_u8(0x00ad6310U));
  for (int32_t i = 0; i < 16; ++i) {
    const uint8_t* door = cl_ptr32_decode<uint8_t>(door_ptrs[i]);
    if (door == nullptr || rd_i16(door, 0x1deU) == 0 || (door[0x32] & 0x40U) != 0U) { /* 0x41522f: test %esi,%esi; je 0x4153d3 */
      continue;
    }
    const uint16_t t0 = rd_u16(mm_u8, 0x13cU + static_cast<size_t>(i) * 2U);
    if (t0 < 0x100U) {
      const float dx = rd_f32(door, 0x760U) - rd_f32(p0, 0x750U);
      const float dz = rd_f32(door, 0x768U) - rd_f32(p0, 0x758U);
      if (dx * dx + dz * dz < 65536.0f) {
        pos[0] = rd_f32(door, 0x760U);
        pos[2] = rd_f32(door, 0x768U);
        float yaw = rd_f32(door, 0x754U);
        if (yaw > 3.1415927410125732f) {
          yaw -= 6.2831854820251465f;
        } else if (yaw < -3.1415927410125732f) {
          yaw += 6.2831854820251465f;
        }
        CL_Minimap_DrawDoorMarker00415c00(mm_u8, static_cast<uint32_t>(t0), pos, yaw, 0x65);
      }
    }
    const uint16_t t1 = rd_u16(mm_u8, 0x15cU + static_cast<size_t>(i) * 2U);
    if (t1 < 0x100U && t1 != 0U) {
      float yaw = rd_f32(door, 0x754U);
      if (yaw > 3.1415927410125732f) {
        yaw -= 6.2831854820251465f;
      } else if (yaw < -3.1415927410125732f) {
        yaw += 6.2831854820251465f;
      }
      pos[0] = rd_f32(door, 0x760U);
      pos[2] = rd_f32(door, 0x768U);
      if (mc_u8()[0x10U] == 0x1cU && rd_u16(mm_u8, 0x17cU + static_cast<size_t>(i) * 2U) == 0U) {
        double d = static_cast<double>(yaw) + 3.1415927410125732;
        if (d > 3.1415927410125732) {
          d -= 6.2831854820251465;
        } else if (d < -3.1415927410125732) {
          d += 6.2831854820251465;
        }
        yaw = static_cast<float>(d);
      }
      CL_Minimap_DrawArrowMarker004160d0(mm_u8, static_cast<uint32_t>(t1), pos, yaw, 0x65);
    }
  }
  CL_2D_FlushBatch();
  hud_set_rs(0x16U, 3U);
  CL_Minimap_SetZTestAlways();
}

// 0x00411a70 FUN_00411a70 (CL_PermTex_DrawQuadRot00411a70)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_PermTex_DrawQuadRot00411a70(
    int32_t pkt, int32_t x_fp4, int32_t y_fp4, int32_t rect_idx,
    int32_t cx_fp4, int32_t cy_fp4, float angle,
    uint32_t color_lo, uint32_t color_hi, uint32_t flags) {
  (void)color_hi;
  const int32_t* r = kPermAtlasRects_005b2738[rect_idx];
  const int32_t x_base = x_fp4 - 8;
  const int32_t y_base = y_fp4 - 8;
  const float lx = -static_cast<float>(cx_fp4 >> 4);
  const float ty = -static_cast<float>(cy_fp4 >> 4);
  const float rx = static_cast<float>(((r[2] - r[0]) - cx_fp4) >> 4);
  const float by = static_cast<float>(((r[3] - r[1]) - cy_fp4) >> 4);
  const float in_pts[16] = {
    lx, ty, 0.0f, 1.0f,
    lx, by, 0.0f, 1.0f,
    rx, ty, 0.0f, 1.0f,
    rx, by, 0.0f, 1.0f,
  };
  CL_TempMat_Identity();
  const bool aspect = (flags & 0x20U) != 0U;
  if (aspect) {
    float m[16]{};
    CL_TempMat_Store(m);
    for (int i = 0; i < 4; ++i) m[i * 4 + 1] *= 0.8571433424949646f;
    CL_TempMat_Load(m);
  }
  CL_TempMat_MulRotZ(angle);
  if (aspect) {
    float m[16]{};
    CL_TempMat_Store(m);
    for (int i = 0; i < 4; ++i) m[i * 4 + 1] *= 1.166666030883789f;
    CL_TempMat_Load(m);
  }
  float out_pts[16]{};
  CL_TempMat_TransformVec4Array(out_pts, in_pts, 4);

  const int32_t u0 = r[0] + 8;
  const int32_t v0 = r[1] + 8;
  const int32_t u1 = r[2] - 8;
  const int32_t v1 = r[3] - 8;
  const int32_t uvs[4][2] = { { u0, v0 }, { u0, v1 }, { u1, v0 }, { u1, v1 } };

  (void)CL_PermTex_BindSlot(static_cast<uint32_t>(r[4]));
  CL_D3D_ApplyTexBlend(static_cast<int32_t>(flags & 0xfU));
  int32_t wh[2] = {};
  if (static_cast<uint8_t>(CL_2DTex_GetSize(CL_PermTex_ResolveHandle(static_cast<uint32_t>(r[4])), wh)) != 0U) {
    CL_Gs_ApplyClampState(0xaULL);
    CL_D3D_Apply2DFlags(0x154U);
    const float cr = static_cast<float>(color_lo & 0xffU) * 0.0078125f;
    const float cg = static_cast<float>((color_lo >> 8) & 0xffU) * 0.0078125f;
    const float cb = static_cast<float>((color_lo >> 16) & 0xffU) * 0.0078125f;
    const float ca = static_cast<float>((color_lo >> 24) & 0xffU) * 0.0078125f;
    CL2DVertType3 verts[4]{};
    for (int i = 0; i < 4; ++i) {
      verts[i].x = static_cast<float>(x_base - static_cast<int32_t>(out_pts[i * 4 + 0] * -16.0f)) * 0.0625f;
      verts[i].y = static_cast<float>(y_base - static_cast<int32_t>(out_pts[i * 4 + 1] * -16.0f)) * 0.0625f;
      verts[i].z = CL_ConvertDepthIndexToZ(0x100);
      verts[i].rhw = 1.0f;
      verts[i].r = cr; verts[i].g = cg; verts[i].b = cb; verts[i].a = ca;
      verts[i].u = (static_cast<float>(uvs[i][0]) * 0.0625f) / static_cast<float>(wh[0]);
      verts[i].v = (static_cast<float>(uvs[i][1]) * 0.0625f) / static_cast<float>(wh[1]);
      verts[i].w = 1.0f;
    }
    CL_Gs_ApplyClampState(5ULL);
    hud_set_rs(0x16U, 1U);
    (void)CL_2D_EmitVerticesScaled(2, 3, verts, 4, 1U);
    hud_set_rs(0x16U, 3U);
    CL_D3D_ApplyTexBlend(0);
  }
  return pkt;
}

// 0x004120d0 FUN_004120d0 (CL_Hud_DrawTiledBar004120d0)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_Hud_DrawTiledBar004120d0(
    int32_t pkt, int32_t x_fp4, int32_t y_fp4,
    float cur_val, float scale, float offset,
    int32_t cap_rect_idx, int32_t fill_rect_idx) {
  float t = cur_val * scale - offset;
  if (t < 0.0f) t = 0.0f;
  const int32_t len_fp4 = static_cast<int32_t>(t * 16.0f);
  pkt = CL_PermTex_DrawQuadWhite004116e0(pkt, x_fp4 + len_fp4, y_fp4, cap_rect_idx);
  if (len_fp4 <= 0) return pkt;

  const int32_t* r = kPermAtlasRects_005b2738[fill_rect_idx];
  const int32_t y0_fp4 = y_fp4 - 8;
  const int32_t y1_fp4 = (y_fp4 + (r[3] - r[1])) - 8;
  const int32_t tile_w = r[2] - r[0];
  (void)CL_PermTex_BindSlot(static_cast<uint32_t>(r[4]));
  CL_D3D_ApplyTexBlend(0);
  const uint64_t u_min = static_cast<uint64_t>(static_cast<int64_t>(r[0] >> 4));
  const uint64_t u_mask = static_cast<uint64_t>(static_cast<int64_t>((tile_w >> 4) - 1));
  CL_Gs_ApplyClampState((((u_min << 10) | u_mask) << 4) | 7ULL);

  const float fy0 = static_cast<float>(y0_fp4) * 0.0625f;
  const float fy1 = static_cast<float>(y1_fp4) * 0.0625f;
  const float fv0 = static_cast<float>(r[1]) * 0.0625f;
  const float fv1 = static_cast<float>(r[3]) * 0.0625f;
  int32_t rem = len_fp4;
  int32_t cur_x = x_fp4;
  while (rem > 0) {
    const int32_t seg = (rem > tile_w) ? tile_w : rem;
    const int32_t u0 = tile_w - seg;
    const int32_t u1 = u0 + seg;
    float v[18]{};
    v[0] = static_cast<float>(cur_x - 8) * 0.0625f;
    v[1] = fy0;
    v[2] = CL_ConvertDepthIndexToZ(0x100);
    v[3] = 1.0f; v[4] = 1.0f; v[5] = 1.0f; v[6] = 1.9921875f;
    v[7] = static_cast<float>(u0) * 0.0625f;
    v[8] = fv0;
    v[9] = static_cast<float>(cur_x + seg - 8) * 0.0625f;
    v[10] = fy1;
    v[11] = CL_ConvertDepthIndexToZ(0x100);
    v[12] = 1.0f; v[13] = 1.0f; v[14] = 1.0f; v[15] = 1.9921875f;
    v[16] = static_cast<float>(u1) * 0.0625f;
    v[17] = fv1;
    (void)CL_2D_EmitVerticesScaled(4, 4, v, 2, 1U);
    rem -= seg;
    cur_x += seg;
  }
  CL_Gs_ApplyClampState(5ULL);
  return pkt;
}

// 0x00411150 FUN_00411150 (CL_Hud_DrawSpBarFrame00411150)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_Hud_DrawSpBarFrame00411150(
    int32_t pkt, int32_t x0_fp4, int32_t x1_fp4, int32_t y_fp4, const void* unused_w) {
  (void)unused_w;
  const int32_t* r = kPermAtlasRects_005b2738[22];
  const int32_t y0 = y_fp4 - 8;
  const int32_t y1 = y0 + (r[3] - r[1]);
  int32_t rem = x1_fp4 - x0_fp4;
  int32_t cur_x = x0_fp4;
  (void)CL_PermTex_BindSlot(static_cast<uint32_t>(r[4]));
  CL_D3D_ApplyTexBlend(0);
  CL_D3D_Apply2DFlags(0x156U);
  CL_2D_BeginBatch(4U, 4);
  if (rem != 0) {
    const float fy0 = static_cast<float>(y0) * 0.0625f;
    const float fy1 = static_cast<float>(y1) * 0.0625f;
    const float fv0 = static_cast<float>(r[1]) * 0.0625f;
    const float fv1 = static_cast<float>(r[3]) * 0.0625f;
    int32_t phase = 0;
    do {
      int32_t seg;
      if (rem > 0x140) {
        seg = 0x140;
      } else {
        seg = rem;
        phase = 3;
      }
      const int32_t u0 = r[0] + phase * 0x140;
      const int32_t u1 = u0 + seg;
      float v[18]{};
      v[0] = static_cast<float>(cur_x) * 0.0625f;
      v[1] = fy0;
      v[2] = CL_ConvertDepthIndexToZ(0x100);
      v[3] = 1.0f; v[4] = 1.0f; v[5] = 1.0f; v[6] = 1.0f;
      v[7] = static_cast<float>(u0) * 0.0625f;
      v[8] = fv0;
      v[9] = static_cast<float>(cur_x + seg) * 0.0625f;
      v[10] = fy1;
      v[11] = CL_ConvertDepthIndexToZ(0x100);
      v[12] = 1.0f; v[13] = 1.0f; v[14] = 1.0f; v[15] = 1.0f;
      v[16] = static_cast<float>(u1) * 0.0625f;
      v[17] = fv1;
      (void)CL_2D_EmitVerticesScaled(4, 4, v, 2, 1U);
      rem -= seg;
      cur_x += seg;
      ++phase;
      if (phase == 3) phase = 0;
    } while (rem != 0);
  }
  CL_2D_FlushBatch();
  return CL_PermTex_DrawQuadWhite004116e0(pkt, cur_x, y0, 0x17);
}

// 0x00411320 FUN_00411320 (CL_Hud_DrawSpBarGlow00411320)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_Hud_DrawSpBarGlow00411320(
    int32_t pkt, int32_t x0_fp4, int32_t x1_fp4, int32_t y_fp4, const void* work_v) {
  const uint8_t* w = static_cast<const uint8_t*>(work_v);
  const int32_t alpha_i = static_cast<int32_t>(rd_f32(w, 0x44U) * 127.0f);
  const int32_t* r = kPermAtlasRects_005b2738[46];
  const int32_t y0 = y_fp4 - 8;
  const int32_t y1 = y0 + (r[3] - r[1]);
  const int32_t tile_w = r[2] - r[0];
  int32_t rem = x1_fp4 - x0_fp4;
  int32_t cur_x = x0_fp4;
  (void)CL_PermTex_BindSlot(static_cast<uint32_t>(r[4]));
  CL_D3D_ApplyTexBlend(0);
  CL_GsBlend_Apply(0x48ULL);
  if (rem != 0) {
    const float fa = static_cast<float>(alpha_i & 0xff) * 0.0078125f;
    const float fy0 = static_cast<float>(y0) * 0.0625f;
    const float fy1 = static_cast<float>(y1) * 0.0625f;
    const float fu0 = static_cast<float>(r[0]) * 0.0625f;
    const float fv0 = static_cast<float>(r[1]) * 0.0625f;
    const float fv1 = static_cast<float>(r[3]) * 0.0625f;
    do {
      const int32_t seg = (rem > tile_w) ? tile_w : rem;
      CL_D3D_Apply2DFlags(0x156U);
      float v[18]{};
      v[0] = static_cast<float>(cur_x) * 0.0625f;
      v[1] = fy0;
      v[2] = CL_ConvertDepthIndexToZ(0x100);
      v[3] = 1.0f; v[4] = 1.0f; v[5] = 1.0f; v[6] = fa;
      v[7] = fu0; v[8] = fv0;
      v[9] = static_cast<float>(cur_x + seg) * 0.0625f;
      v[10] = fy1;
      v[11] = CL_ConvertDepthIndexToZ(0x100);
      v[12] = 1.0f; v[13] = 1.0f; v[14] = 1.0f; v[15] = fa;
      v[16] = static_cast<float>(r[0] + seg) * 0.0625f;
      v[17] = fv1;
      (void)CL_2D_EmitVerticesScaled(4, 4, v, 2, 1U);
      cur_x += seg;
      rem -= seg;
    } while (rem != 0);
  }
  CL_GsBlend_Apply(0x44ULL);
  return pkt;
}

// 0x00410d80 FUN_00410d80 (CL_Hud_DrawSpBarFill00410d80)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_Hud_DrawSpBarFill00410d80(
    int32_t pkt, int32_t x0_fp4, int32_t x_cur_fp4, int32_t x_max_fp4,
    int32_t y_fp4, void* work_v) {
  const int32_t y0 = y_fp4 + 0x48;
  const int32_t y1 = y0 + 0xa0;
  uint8_t* w = static_cast<uint8_t*>(work_v);
  if (x0_fp4 != x_cur_fp4) {
    uint32_t solid_col = 0U;
    bool use_solid = false;
    if (w[0x72U] != 0U) {
      --w[0x72U];
      solid_col = 0xb25064acU;
      use_solid = true;
    } else if (rd_i16(w, 0x4aU) < 0x64 &&
               (CL_GLOBAL_VAR(uint32_t, g_LoopFrameCounter, 0x00afc6b8) & 4U) != 0U) {
      solid_col = 0xb2ff6080U;
      use_solid = true;
    }
    if (use_solid) {
      CL_D3D_Apply2DFlags(0x146U);
      const float cr = static_cast<float>(solid_col & 0xffU) * 0.0078125f;
      const float cg = static_cast<float>((solid_col >> 8) & 0xffU) * 0.0078125f;
      const float cb = static_cast<float>((solid_col >> 16) & 0xffU) * 0.0078125f;
      const float ca = static_cast<float>((solid_col >> 24) & 0xffU) * 0.0078125f;
      float v[18]{};
      v[0] = static_cast<float>(x0_fp4) * 0.0625f;
      v[1] = static_cast<float>(y0) * 0.0625f;
      v[2] = CL_ConvertDepthIndexToZ(0x100);
      v[3] = cr; v[4] = cg; v[5] = cb; v[6] = ca;
      v[9] = static_cast<float>(x_cur_fp4) * 0.0625f;
      v[10] = static_cast<float>(y1) * 0.0625f;
      v[11] = CL_ConvertDepthIndexToZ(0x100);
      v[12] = cr; v[13] = cg; v[14] = cb; v[15] = ca;
      (void)CL_2D_EmitVerticesScaled(4, 4, v, 2, 1U);
    } else {
      const int32_t* r = kPermAtlasRects_005b2738[49];
      const int32_t u_x = CL_Hud_LerpRectX00412330(
          r, static_cast<float>(rd_i16(w, 0x4aU)) * 0.0006666666595265269f);
      (void)CL_PermTex_BindSlot(static_cast<uint32_t>(r[4]));
      CL_D3D_ApplyTexBlend(0);
      CL_D3D_Apply2DFlags(0x156U);
      const float fu = static_cast<float>(u_x) * 0.0625f;
      float v[18]{};
      v[0] = static_cast<float>(x0_fp4) * 0.0625f;
      v[1] = static_cast<float>(y0) * 0.0625f;
      v[2] = CL_ConvertDepthIndexToZ(0x100);
      v[3] = 1.0f; v[4] = 1.0f; v[5] = 1.0f; v[6] = 0.6953125f;
      v[7] = fu; v[8] = static_cast<float>(r[1]) * 0.0625f;
      v[9] = static_cast<float>(x_cur_fp4) * 0.0625f;
      v[10] = static_cast<float>(y1) * 0.0625f;
      v[11] = CL_ConvertDepthIndexToZ(0x100);
      v[12] = 1.0f; v[13] = 1.0f; v[14] = 1.0f; v[15] = 0.6953125f;
      v[16] = fu; v[17] = static_cast<float>(r[3]) * 0.0625f;
      (void)CL_2D_EmitVerticesScaled(4, 4, v, 2, 1U);
    }
  }
  if (x_cur_fp4 != x_max_fp4) {
    CL_D3D_Apply2DFlags(0x10eU);
    float v[18]{};
    v[0] = static_cast<float>(x_cur_fp4) * 0.0625f;
    v[1] = static_cast<float>(y0) * 0.0625f;
    v[2] = CL_ConvertDepthIndexToZ(0x100);
    v[3] = 1.9921875f; v[4] = 1.9921875f; v[5] = 1.9921875f; v[6] = 1.0f;
    v[9] = static_cast<float>(x_max_fp4) * 0.0625f;
    v[10] = static_cast<float>(y1) * 0.0625f;
    v[11] = CL_ConvertDepthIndexToZ(0x100);
    v[12] = 1.9921875f; v[13] = 1.9921875f; v[14] = 1.9921875f; v[15] = 1.0f;
    (void)CL_2D_EmitVerticesScaled(4, 4, v, 2, 1U);
  }
  return pkt;
}

// 0x004126c0 FUN_004126c0 (CL_Hud_DrawArciaIcon004126c0)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_Hud_DrawArciaIcon004126c0(
    int32_t pkt, int32_t x_fp4, int32_t y_fp4, const void* work_v) {
  pkt = CL_PermTex_DrawQuadWhite004116e0(pkt, x_fp4, y_fp4, 0x1a);
  const uint8_t* w = static_cast<const uint8_t*>(work_v);
  if (w[0x48U] == 1U) {
    pkt = CL_PermTex_DrawQuadWhite004116e0(pkt, x_fp4 + 0x1c0, y_fp4 + 0x220, 0x1f);
  }
  if (w[0x49U] != 0U) {
    CL_GsBlend_Apply(0x48ULL);
    const uint32_t col = (static_cast<uint32_t>(w[0x49U]) << 24) | 0x00808080U;
    CL_PermTex_DrawQuad(pkt, x_fp4 + 0x1c0, y_fp4 + 0x220, 0x18, col, 0U);
    CL_GsBlend_Apply(0x44ULL);
  }
  return pkt;
}

// 0x00412760 FUN_00412760 (CL_Hud_DrawArciaBullets00412760)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_Hud_DrawArciaBullets00412760(
    int32_t pkt, int32_t x_fp4, int32_t y_fp4, const void* work_v) {
  const uint8_t* w = static_cast<const uint8_t*>(work_v);
  pkt = CL_Hud_DrawTiledBar004120d0(
      pkt, x_fp4, y_fp4, static_cast<float>(rd_i16(w, 0x4eU)), 16.0f, 48.0f, 0x1e, 0x1d);
  const int32_t step_x = kPermAtlasRects_005b2738[32][2] - kPermAtlasRects_005b2738[32][0];
  int32_t cur_x = x_fp4 + 0x20;
  int32_t n = static_cast<int32_t>(rd_i16(w, 0x4cU)) + (w[0x4bU] != 0U ? 1 : 0);
  for (int32_t i = 0; i < n; ++i) {
    pkt = CL_PermTex_DrawQuadWhite004116e0(pkt, cur_x, y_fp4, 0x20);
    cur_x += step_x;
  }
  cur_x = x_fp4 + 0x20;
  CL_GsBlend_Apply(0x48ULL);
  const int32_t n2 = static_cast<int32_t>(rd_i16(w, 0x4cU));
  for (int32_t i = 0; i < n2; ++i) {
    CL_PermTex_DrawQuad(pkt, cur_x, y_fp4, 0x19, 0x20808080U, 0U);
    cur_x += step_x;
  }
  if (w[0x4bU] != 0U) {
    const uint32_t col = ((static_cast<uint32_t>(w[0x4bU]) + 0x20U) << 24) | 0x00808080U;
    CL_PermTex_DrawQuad(pkt, cur_x, y_fp4, 0x19, col, 0U);
  }
  CL_GsBlend_Apply(0x44ULL);
  return pkt;
}

// 0x004137a0 FUN_004137a0 (CL_Hud_DrawBossFrame004137a0)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_Hud_DrawBossFrame004137a0(
    int32_t pkt, int32_t x_fp4, int32_t y_fp4, const void* unused_w) {
  (void)unused_w;
  const int32_t* r = kPermAtlasRects_005b2738[50];
  const int32_t x0 = x_fp4 - 8;
  const int32_t x_mid = x0 + 0x200;
  const int32_t x_right = x0 + 0x1900;
  const int32_t x_end = x0 + 0x1c00;
  const int32_t y0 = y_fp4 - 8;
  const int32_t y1 = y0 + (r[3] - r[1]);
  (void)CL_PermTex_BindSlot(static_cast<uint32_t>(r[4]));
  CL_D3D_ApplyTexBlend(0);
  CL_D3D_Apply2DFlags(0x156U);

  const float fy0 = static_cast<float>(y0) * 0.0625f;
  const float fy1 = static_cast<float>(y1) * 0.0625f;
  const float fv0 = static_cast<float>(r[1]) * 0.0625f;
  const float fv1 = static_cast<float>(r[3]) * 0.0625f;
  const float fx_mid = static_cast<float>(x_mid) * 0.0625f;
  const float fx_right = static_cast<float>(x_right) * 0.0625f;

  float v[18]{};
  v[3] = 1.0f; v[4] = 1.0f; v[5] = 1.0f; v[6] = 1.0f;
  v[12] = 1.0f; v[13] = 1.0f; v[14] = 1.0f; v[15] = 1.0f;

  v[0] = static_cast<float>(x0) * 0.0625f; v[1] = fy0; v[2] = CL_ConvertDepthIndexToZ(0x100);
  v[7] = static_cast<float>(r[0]) * 0.0625f; v[8] = fv0;
  v[9] = fx_mid; v[10] = fy1; v[11] = CL_ConvertDepthIndexToZ(0x100);
  v[16] = static_cast<float>(r[0] + 0x200) * 0.0625f; v[17] = fv1;
  (void)CL_2D_EmitVerticesScaled(4, 4, v, 2, 1U);

  CL_Gs_ApplyClampState(0x801f7ULL);
  v[0] = fx_mid; v[1] = fy0; v[2] = CL_ConvertDepthIndexToZ(0x100);
  v[7] = 31.0f; v[8] = fv0;
  v[9] = fx_right; v[10] = fy1; v[11] = CL_ConvertDepthIndexToZ(0x100);
  v[16] = 32.0f; v[17] = fv1;
  (void)CL_2D_EmitVerticesScaled(4, 4, v, 2, 1U);

  CL_Gs_ApplyClampState(5ULL);
  v[0] = fx_right; v[1] = fy0; v[2] = CL_ConvertDepthIndexToZ(0x100);
  v[7] = static_cast<float>(r[0] + 0x400) * 0.0625f; v[8] = fv0;
  v[9] = static_cast<float>(x_end) * 0.0625f; v[10] = fy1; v[11] = CL_ConvertDepthIndexToZ(0x100);
  v[16] = static_cast<float>(r[0] + 0x700) * 0.0625f; v[17] = fv1;
  (void)CL_2D_EmitVerticesScaled(4, 4, v, 2, 1U);
  return pkt;
}

// 0x00413aa0 FUN_00413aa0 (CL_Hud_DrawBossBarFill00413aa0)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_Hud_DrawBossBarFill00413aa0(
    int32_t pkt, int32_t x_fp4, int32_t y_fp4, const void* work_v) {
  const uint8_t* w = static_cast<const uint8_t*>(work_v);
  const int32_t cur_hp = rd_i16(w, 0xc8U);
  const int32_t trail_hp = rd_i16(w, 0xcaU);
  const int32_t bar_unit = rd_i16(w, 0xceU);
  int32_t layer_cur = cur_hp / bar_unit;
  int32_t layer_trail = trail_hp / bar_unit;
  const int32_t x_right = x_fp4 + 0x1a90;
  const int32_t x_left = x_right - 0x19a0;
  const int32_t x_cur = x_right - ((cur_hp % bar_unit) * 0x19a0) / bar_unit;
  const int32_t x_trail = (layer_cur == layer_trail)
      ? (x_right - ((trail_hp % bar_unit) * 0x19a0) / bar_unit)
      : x_left;
  ++layer_cur;
  if (static_cast<uint32_t>(layer_cur) >= 5U) layer_cur = 4;
  if (static_cast<uint32_t>(layer_trail) >= 5U) layer_trail = 4;
  const uint32_t col_bg = kBossHpColors_005b24b0[layer_trail] | 0x4c000000U;
  const uint32_t col_fg = kBossHpColors_005b24b0[layer_cur] | 0x59000000U;
  const uint32_t flash_idx = (CL_GLOBAL_VAR(uint32_t, g_LoopFrameCounter, 0x00afc6b8) >> 2U) & 1U;
  const uint32_t col_tr = kBossTrailColors_005b24d8[flash_idx] | 0x80000000U;
  pkt = CL_Hud_DrawBossBarSeg00413be0(pkt, x_left, x_trail, y_fp4, col_bg, 0U);
  pkt = CL_Hud_DrawBossBarSeg00413be0(pkt, x_trail, x_cur, y_fp4, col_tr, 0xffffffffU);
  pkt = CL_Hud_DrawBossBarSeg00413be0(pkt, x_cur, x_right, y_fp4, col_fg, 0U);
  return pkt;
}

// ============================================================================
// Batch 131b: Upper HUD Cockpit, Circular Minimap & CL_Hud_Draw (16 functions)
// ============================================================================

namespace {

// 0x005b2470 (Sieg) / 0x005b2488 (Arcia) HP bar layout descriptors
struct CLHpBarLayout_005b2470 {
  int32_t cap_rect;
  int32_t fill_rect;
  float   offset_px;
  int32_t y_off_fp4;
  int32_t h_fp4;
};
static const CLHpBarLayout_005b2470 kHpBarLayout_005b2470[2] = {
  { 21, 20, 80.0f,  80, 224 },
  { 28, 27, 55.0f, 160, 128 },
};

} // namespace

// 0x00412cf0 FUN_00412cf0 (CL_Hud_DrawExpAndSoul00412cf0)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_Hud_DrawExpAndSoul00412cf0(int32_t pkt, const void* work_v) {
  const uint8_t* w = static_cast<const uint8_t*>(work_v);
  const int32_t* pos = reinterpret_cast<const int32_t*>(w + 0x7cU);
  if (CL_Hud_IsPosAtPreset004123a0(pos, 3) != 0) return pkt;
  const int32_t x = pos[0];
  const int32_t y = rd_i32(w, 0x80U);
  CL_PermTex_DrawQuad(pkt, x + 0x240, y, 0x26, 0x80808080U, 0U);
  CL_PermTex_DrawQuad(pkt, x + 0x4c0, y + 0x210, 0x27, 0x80808080U, 0U);
  const uint32_t ch = mc_u8()[0x0eU];
  const int32_t exp_val = rd_i32(mc_u8(), 0x64U + static_cast<size_t>(ch) * 0x18U);
  pkt = CL_Hud_DrawScaledDigits00412fd0(
      pkt, x + 0x4c0, y, exp_val, 0x80808080U, 0U, 0, 0x29, rd_f32(w, 0xa8U), 0U);
  const int32_t soul_val = rd_i32(mc_u8(), 0x68U + static_cast<size_t>(mc_u8()[0x0eU]) * 0x18U);
  pkt = CL_Hud_DrawScaledDigits00412fd0(
      pkt, x + 0x420, y + 0x210, soul_val, 0x80808080U, 0U, 1, 0x2a, rd_f32(w, 0xacU), 1U);
  return pkt;
}

// 0x00412dd0 FUN_00412dd0 (CL_Hud_DrawComboCounter00412dd0)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_Hud_DrawComboCounter00412dd0(int32_t pkt, const void* work_v) {
  const uint8_t* w = static_cast<const uint8_t*>(work_v);
  const int32_t* pos = reinterpret_cast<const int32_t*>(w + 0x7cU);
  if (CL_Hud_IsPosAtPreset004123a0(pos, 3) != 0) return pkt;
  const uint8_t alpha_b = w[0xa1U];
  if (alpha_b == 0U) return pkt;
  const int32_t x_base = pos[0] + rd_i32(w, 0x84U);
  const int32_t y_base = rd_i32(w, 0x88U);
  const uint32_t col_hit = ((static_cast<uint32_t>(alpha_b) * 0x01000000U) & 0xff808080U) | 0x00808080U;
  const int32_t fade_f = static_cast<int32_t>(128.0f - (rd_f32(w, 0xa4U) - 1.0f) * 256.0f);
  const int64_t prod = static_cast<int64_t>(fade_f) * static_cast<int64_t>(alpha_b);
  const uint32_t col_num = static_cast<uint32_t>(static_cast<uint64_t>(prod & ~0x3fLL) << 17) | 0x00808080U;
  const uint32_t combo = rd_u16(w, 0x9eU);
  char* buf = CL_GLOBAL_PTR(char, g_HudNumFmtBuf_00631000, 0x00631000);
  std::snprintf(buf, 0x100U, "%d", static_cast<int32_t>(combo));
  const int32_t len = static_cast<int32_t>(std::strlen(buf));
  const int32_t glyph_w = (kPermAtlasRects_005b2738[43][2] - kPermAtlasRects_005b2738[43][0]) / 10;
  const int32_t x_num = x_base + 0x140;
  CL_PermTex_DrawQuad(pkt, x_num + len * glyph_w + 0x40, y_base, 0x28, col_hit, 0U);
  pkt = CL_Hud_DrawScaledDigits00412fd0(
      pkt, x_num, y_base, static_cast<int32_t>(combo), col_num, 0U, 0, 0x2b, rd_f32(w, 0xa4U), 0U);
  return pkt;
}

// 0x00412cc0 FUN_00412cc0 (CL_Hud_DrawScoreAndCombo00412cc0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Hud_DrawScoreAndCombo00412cc0(const void* work_v, const void* unused_p0) {
  (void)unused_p0;
  CL_Hud_DrawClearTime00412f40(work_v);
  int32_t pkt = CL_Hud_DrawExpAndSoul00412cf0(0, work_v);
  (void)CL_Hud_DrawComboCounter00412dd0(pkt, work_v);
}

// 0x00413730 FUN_00413730 (CL_Hud_DrawBossGauge00413730)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Hud_DrawBossGauge00413730(const void* work_v) {
  if (*menu_slot_u8(0x00ad6148U) == 0U) return;
  const uint8_t* w = static_cast<const uint8_t*>(work_v);
  const int32_t* pos = reinterpret_cast<const int32_t*>(w + 0xbcU);
  if (CL_Hud_IsPosAtPreset004123a0(pos, 0xe) != 0) return;
  int32_t x = pos[0];
  int32_t y = rd_i32(w, 0xc0U);
  int32_t ox = 0, oy = 0;
  CL_Hud_ZeroPair004124f0(w + 0xc4U, &ox, &oy);
  x += ox;
  y += oy;
  int32_t pkt = CL_Hud_DrawBossBarFill00413aa0(0, x, y, work_v);
  (void)CL_Hud_DrawBossFrame004137a0(pkt, x, y, work_v);
}

// 0x004145f0 FUN_004145f0 (CL_Minimap_DrawCircleMask004145f0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Minimap_DrawCircleMask004145f0(const void* mm_v) {
  const CLMinimapWork_00673410* mm = static_cast<const CLMinimapWork_00673410*>(mm_v);
  const int32_t x0 = mm->scr_x0 - 8;
  const int32_t xc = mm->scr_cx16 - 8;
  const int32_t x1 = mm->scr_x1 - 8;
  const int32_t y0 = mm->scr_y0 - 8;
  const int32_t yc = mm->scr_cy16 - 8;
  const int32_t y1 = mm->scr_y1 - 8;
  const int32_t* r = kPermAtlasRects_005b2738[44];
  (void)CL_PermTex_BindSlot(static_cast<uint32_t>(r[4]));
  CL_D3D_ApplyTexBlend(0);
  CL_D3D_Apply2DFlags(0x116U);
  hud_set_rs(0x13U, 1U);
  hud_set_rs(0x14U, 2U);
  hud_set_rs(0x0eU, 1U);
  hud_set_rs(0x1bU, 1U);
  hud_set_rs(0x0fU, 1U);
  hud_set_rs(0x19U, 5U);
  hud_set_rs(0x18U, 0U);

  const uint64_t u0 = static_cast<uint64_t>(static_cast<int64_t>(r[0] >> 4));
  const uint64_t v0 = static_cast<uint64_t>(static_cast<int64_t>(r[1] >> 4));
  const uint64_t u1 = static_cast<uint64_t>(static_cast<int64_t>((r[2] >> 4) - 1));
  const uint64_t v1 = static_cast<uint64_t>(static_cast<int64_t>((r[3] >> 4) - 1));
  const uint64_t clamp = ((((((v1 << 10) | v0) << 10) | u1) << 10) | u0) << 4 | 0xaULL;
  CL_Gs_ApplyClampState(clamp);
  CL_2D_BeginBatch(4U, 4);

  const float fx0 = static_cast<float>(x0) * 0.0625f;
  const float fxc = static_cast<float>(xc) * 0.0625f;
  const float fx1 = static_cast<float>(x1) * 0.0625f;
  const float fy0 = static_cast<float>(y0) * 0.0625f;
  const float fyc = static_cast<float>(yc) * 0.0625f;
  const float fy1 = static_cast<float>(y1) * 0.0625f;
  const float ftu0 = static_cast<float>(r[0] + 8) * 0.0625f;
  const float ftv0 = static_cast<float>(r[1] + 8) * 0.0625f;
  const float ftu1 = static_cast<float>(r[2] - 8) * 0.0625f;
  const float ftv1 = static_cast<float>(r[3] - 8) * 0.0625f;

  float v[18]{};
  v[3] = 1.0f; v[4] = 1.0f; v[5] = 1.0f; v[6] = 1.0f;
  v[12] = 1.0f; v[13] = 1.0f; v[14] = 1.0f; v[15] = 1.0f;

  // Quad 1: Top-Left
  v[0] = fx0; v[1] = fy0; v[2] = CL_ConvertDepthIndexToZ(1); v[7] = ftu0; v[8] = ftv0;
  v[9] = fxc; v[10] = fyc; v[11] = CL_ConvertDepthIndexToZ(1); v[16] = ftu1; v[17] = ftv1;
  (void)CL_2D_EmitVerticesScaled(4, 4, v, 2, 0U);
  // Quad 2: Bottom-Left
  v[0] = fx0; v[1] = fyc; v[2] = CL_ConvertDepthIndexToZ(1); v[7] = ftu0; v[8] = ftv1;
  v[9] = fxc; v[10] = fy1; v[11] = CL_ConvertDepthIndexToZ(1); v[16] = ftu1; v[17] = ftv0;
  (void)CL_2D_EmitVerticesScaled(4, 4, v, 2, 0U);
  // Quad 3: Top-Right
  v[0] = fxc; v[1] = fy0; v[2] = CL_ConvertDepthIndexToZ(1); v[7] = ftu1; v[8] = ftv0;
  v[9] = fx1; v[10] = fyc; v[11] = CL_ConvertDepthIndexToZ(1); v[16] = ftu0; v[17] = ftv1;
  (void)CL_2D_EmitVerticesScaled(4, 4, v, 2, 0U);
  // Quad 4: Bottom-Right
  v[0] = fxc; v[1] = fyc; v[2] = CL_ConvertDepthIndexToZ(1); v[7] = ftu1; v[8] = ftv1;
  v[9] = fx1; v[10] = fy1; v[11] = CL_ConvertDepthIndexToZ(1); v[16] = ftu0; v[17] = ftv0;
  (void)CL_2D_EmitVerticesScaled(4, 4, v, 2, 0U);

  CL_2D_FlushBatch();
  hud_set_rs(0x13U, 5U);
  hud_set_rs(0x14U, 6U);
  hud_set_rs(0x0eU, 1U);
  hud_set_rs(0x1bU, 0U);
  hud_set_rs(0x0fU, 0U);
  hud_set_rs(0x19U, 8U);
  hud_set_rs(0x18U, 0U);
}

// 0x00414aa0 FUN_00414aa0 (CL_Minimap_DrawTiles00414aa0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Minimap_DrawTiles00414aa0(const void* mm_v) {
  const CLMinimapWork_00673410* mm = static_cast<const CLMinimapWork_00673410*>(mm_v);
  float* basis = CL_GLOBAL_PTR(float, g_MinimapTileBasis_00673ab0, 0x00673ab0);
  CL_Minimap_BuildTileBasis00414fd0(mm_v, basis);
  hud_set_rs(0x16U, 1U);
  CL_Minimap_SetZTest(3);
  const uintptr_t tex = CL_PermTex_Lookup(0x3c80);
  CL_2DTex_Bind(tex);
  int32_t wh[2] = {};
  if (static_cast<uint8_t>(CL_2DTex_GetSize(tex, wh)) == 0U) return;

  CL_Gs_ApplyFilterState(0x60ULL);
  CL_Gs_ApplyClampState(0xaULL);
  CL_D3D_Apply2DFlags(0x154U);
  if (mm->fullmap_flag == 0U) {
    CL_2D_BeginBatch(1U, 3);
  }
  const uint8_t* rmap = CL_GLOBAL_PTR(uint8_t, g_MinimapRmapBin_006736b0, 0x006736b0);
  const float fw = static_cast<float>(wh[0]);
  const float fh = static_cast<float>(wh[1]);
  float row_x = basis[0];
  float row_z = basis[2];
  for (int32_t ty = mm->tile_y0; ty <= mm->tile_y1; ++ty) {
    float cur_x = row_x;
    float cur_z = row_z;
    const int32_t row_off = ty << 5;
    for (int32_t tx = mm->tile_x0; tx <= mm->tile_x1; ++tx) {
      int32_t u_fp4 = 0;
      int32_t v_fp4 = 0;
      if (tx >= 0 && tx < 0x20 && row_off >= 0 && row_off < 0x400) {
        const uint8_t b = rmap[row_off + tx];
        u_fp4 = static_cast<int32_t>(b & 0xfU) << 8;
        v_fp4 = static_cast<int32_t>(b >> 4U) << 8;
      }
      const float u0 = (static_cast<float>(u_fp4) * 0.0625f + 0.5f) / fw;
      const float v0 = (static_cast<float>(v_fp4) * 0.0625f + 0.5f) / fh;
      const float u1 = (static_cast<float>(u_fp4 + 0x100) * 0.0625f - 0.5f) / fw;
      const float v1 = (static_cast<float>(v_fp4 + 0x100) * 0.0625f - 0.5f) / fh;
      CL2DVertType3 verts[4]{};
      for (int i = 0; i < 4; ++i) {
        verts[i].rhw = 1.0f;
        verts[i].r = 1.0f; verts[i].g = 1.0f; verts[i].b = 1.0f; verts[i].a = 0.875f;
        verts[i].w = 1.0f;
      }
      verts[0].x = static_cast<float>(static_cast<int32_t>(cur_x)) * 0.0625f;
      verts[0].y = static_cast<float>(static_cast<int32_t>(cur_z)) * 0.0625f;
      verts[0].z = CL_ConvertDepthIndexToZ(0x65);
      verts[0].u = u0; verts[0].v = v0;

      verts[1].x = static_cast<float>(static_cast<int32_t>(basis[8] + cur_x)) * 0.0625f;
      verts[1].y = static_cast<float>(static_cast<int32_t>(basis[10] + cur_z)) * 0.0625f;
      verts[1].z = CL_ConvertDepthIndexToZ(0x65);
      verts[1].u = u0; verts[1].v = v1;

      verts[2].x = static_cast<float>(static_cast<int32_t>(basis[4] + cur_x)) * 0.0625f;
      verts[2].y = static_cast<float>(static_cast<int32_t>(basis[6] + cur_z)) * 0.0625f;
      verts[2].z = CL_ConvertDepthIndexToZ(0x65);
      verts[2].u = u1; verts[2].v = v0;

      verts[3].x = static_cast<float>(static_cast<int32_t>(basis[4] + basis[8] + cur_x)) * 0.0625f;
      verts[3].y = static_cast<float>(static_cast<int32_t>(basis[6] + basis[10] + cur_z)) * 0.0625f;
      verts[3].z = CL_ConvertDepthIndexToZ(0x65);
      verts[3].u = u1; verts[3].v = v1;

      (void)CL_2D_EmitVerticesScaled(2, 3, verts, 4, 0U);
      cur_x += basis[4];
      cur_z += basis[6];
    }
    row_x += basis[8];
    row_z += basis[10];
  }
  if (mm->fullmap_flag == 0U) {
    CL_2D_FlushBatch();
  }
  CL_Gs_ApplyClampState(5ULL);
  hud_set_rs(0x16U, 3U);
  CL_Minimap_SetZTestAlways();
}

// 0x004142f0 FUN_004142f0 (CL_Minimap_Draw004142f0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Minimap_Draw004142f0(const void* unused_w, const void* player0) {
  (void)unused_w;
  CLMinimapWork_00673410* mm = minimap_work();
  if (mm->fullmap_flag == 0U && CL_Hud_IsPosAtPreset004123a0(&mm->cx16, 0x11) != 0) return;
  CL_Minimap_ComputeBounds00414440(mm);
  if (mm->fullmap_flag == 0U) {
    CL_GameMode_DummyIdle();
  }
  uint64_t r = static_cast<uint64_t>(static_cast<int64_t>(mm->clip_rect[3]));
  r = (r << 16) | static_cast<uint64_t>(static_cast<int64_t>(mm->clip_rect[1]));
  r = (r << 16) | static_cast<uint64_t>(static_cast<int64_t>(mm->clip_rect[2]));
  r = (r << 16) | static_cast<uint64_t>(static_cast<int64_t>(mm->clip_rect[0]));
  CL_Hud_WriteZMaskRect00413dd0(static_cast<uint32_t>(r), static_cast<uint32_t>(r >> 32), 0x65);
  if (mm->fullmap_flag == 0U) {
    CL_GsTest_Apply(0x38002ULL);
    CL_Minimap_DrawCircleMask004145f0(mm);
  }
  CL_GsTest_Apply(0x38002ULL);
  CL_Minimap_DrawTiles00414aa0(mm);
  CL_GsTest_Apply(0x58002ULL);
  if (mm->fullmap_flag == 0U) {
    CL_Minimap_DrawAllMarkers00415130(mm, player0);
  } else {
    CL_Minimap_DrawAllActors(mm, player0);
  }
  if (mm->fullmap_flag == 0U) {
    CL_GameMode_DummyIdle();
    if (mm->fullmap_flag == 0U) {
      CL_GsBlend_Apply(0x44ULL);
      CL_Hud_End2DPass0040f230();
    }
  }
}

// 0x00410b40 FUN_00410b40 (CL_Hud_DrawSpBar00410b40)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_Hud_DrawSpBar00410b40(
    int32_t pkt, int32_t x_fp4, int32_t y_fp4, void* work_v) {
  uint8_t* w = static_cast<uint8_t*>(work_v);
  const float anim = rd_f32(w, 0x3cU);
  if (anim == 0.0f) return pkt;
  const float max_len = static_cast<float>(rd_i16(w, 0x4eU)) * 3.200000047683716f;
  const float base_len = max_len + 160.0f;
  float cur_len;
  if (anim <= 1.0f) {
    cur_len = base_len * anim;
  } else if (anim < 2.0f) {
    cur_len = (max_len - base_len) * (anim - 1.0f) + base_len;
  } else {
    cur_len = max_len;
  }
  int32_t x0 = x_fp4 - 8;
  const int32_t max_x = x0 + static_cast<int32_t>(cur_len);
  int32_t x_cur = x0 - static_cast<int32_t>(static_cast<float>(rd_i16(w, 0x4aU)) * 0.20000000298023224f * -16.0f);
  int32_t x_trail = x0 - static_cast<int32_t>(static_cast<float>(rd_i16(w, 0x4cU)) * 0.20000000298023224f * -16.0f);
  if (x0 > max_x) x0 = max_x;
  if (x_cur > max_x) x_cur = max_x;
  if (x_trail > max_x) {
    x_trail = max_x;
  } else if (x_trail != max_x) {
    CL_D3D_Apply2DFlags(0x146U);
    const int32_t y0 = y_fp4 + 0x48;
    const int32_t y1 = y0 + 0xa0;
    float v[18]{};
    v[0] = static_cast<float>(x_trail) * 0.0625f;
    v[1] = static_cast<float>(y0) * 0.0625f;
    v[2] = CL_ConvertDepthIndexToZ(0x100);
    v[6] = 0.59375f;
    v[9] = static_cast<float>(max_x) * 0.0625f;
    v[10] = static_cast<float>(y1) * 0.0625f;
    v[11] = CL_ConvertDepthIndexToZ(0x100);
    v[15] = 0.59375f;
    (void)CL_2D_EmitVerticesScaled(4, 4, v, 2, 1U);
  }
  pkt = CL_Hud_DrawSpBarFill00410d80(pkt, x0, x_cur, x_trail, y_fp4, work_v);
  pkt = CL_Hud_DrawSpBarFrame00411150(pkt, x0, max_x, y_fp4, work_v);
  if (x0 != x_cur) {
    pkt = CL_Hud_DrawSpBarGlow00411320(pkt, x0, x_cur, y_fp4, work_v);
  }
  return pkt;
}

// 0x00410430 FUN_00410430 (CL_Hud_DrawStockBar00410430)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_Hud_DrawStockBar00410430(
    int32_t pkt, int32_t x_fp4, int32_t y_fp4, const void* work_v) {
  const uint8_t* w = static_cast<const uint8_t*>(work_v);
  if (rd_f32(w, 0x38U) > 0.0f) return pkt;
  int32_t clip[4] = { x_fp4 >> 4, y_fp4 >> 4, 0x1ff, 0x1bf };
  CL_Unk004167d0(clip);
  const uint64_t zr =
      (static_cast<uint64_t>(static_cast<uint32_t>(y_fp4 >> 4)) << 32) |
      static_cast<uint64_t>(static_cast<int64_t>(x_fp4 >> 4)) |
      0x0064000001000000ULL;
  CL_Hud_WriteZMaskRect00413dd0(static_cast<uint32_t>(zr), static_cast<uint32_t>(zr >> 32), 0x100);
  CL_Minimap_SetZTest(3);

  const int32_t y_draw = y_fp4 + static_cast<int32_t>(rd_f32(w, 0x34U) * 16.0f);
  const int16_t sp_cur = rd_i16(w, 0x4aU);
  const int32_t sp_unit = rd_i16(w, 0x50U);
  const int32_t sp_rem = static_cast<int32_t>(sp_cur) % sp_unit;
  float fill_px = (50.0f / static_cast<float>(sp_unit)) * static_cast<float>(sp_rem);
  if (sp_cur >= rd_i16(w, 0x4eU) && sp_rem == 0) {
    fill_px = 50.0f;
  }
  const int32_t x0 = x_fp4 - 8;
  const int32_t x_fill = x0 - static_cast<int32_t>(fill_px * -16.0f);
  const int32_t x_end = x0 + 0x320;
  const int32_t bar_y0 = y_draw + 0x48;
  const int32_t bar_y1 = bar_y0 + 0x80;

  if (x_fill != x_end) {
    if (sp_cur >= sp_unit) {
      const int32_t* r = kPermAtlasRects_005b2738[18];
      const int32_t y_bot = y_draw + (r[3] - r[1]);
      const int32_t u0_i = (r[0] - x0) + x_end;
      const int32_t u1_i = (r[0] - x_fill) + x_end;
      (void)CL_PermTex_BindSlot(static_cast<uint32_t>(r[4]));
      CL_D3D_ApplyTexBlend(0);
      CL_D3D_Apply2DFlags(0x156U);
      float v[18]{};
      v[0] = static_cast<float>(x_fill) * 0.0625f;
      v[1] = static_cast<float>(y_draw) * 0.0625f;
      v[2] = CL_ConvertDepthIndexToZ(0x100);
      v[3] = 1.0f; v[4] = 1.0f; v[5] = 1.0f; v[6] = 1.0f;
      v[7] = static_cast<float>(u0_i) * 0.0625f;
      v[8] = static_cast<float>(r[1]) * 0.0625f;
      v[9] = static_cast<float>(x_end) * 0.0625f;
      v[10] = static_cast<float>(y_bot) * 0.0625f;
      v[11] = CL_ConvertDepthIndexToZ(0x100);
      v[12] = 1.0f; v[13] = 1.0f; v[14] = 1.0f; v[15] = 1.0f;
      v[16] = static_cast<float>(u1_i) * 0.0625f;
      v[17] = static_cast<float>(r[3]) * 0.0625f;
      (void)CL_2D_EmitVerticesScaled(4, 4, v, 2, 1U);
    } else {
      CL_D3D_Apply2DFlags(0x146U);
      float v[18]{};
      v[0] = static_cast<float>(x_fill) * 0.0625f;
      v[1] = static_cast<float>(bar_y0) * 0.0625f;
      v[2] = CL_ConvertDepthIndexToZ(0x100);
      v[6] = 0.59375f;
      v[9] = static_cast<float>(x_end) * 0.0625f;
      v[10] = static_cast<float>(bar_y1) * 0.0625f;
      v[11] = CL_ConvertDepthIndexToZ(0x100);
      v[15] = 0.59375f;
      (void)CL_2D_EmitVerticesScaled(4, 4, v, 2, 1U);
    }
  }
  if (x0 != x_fill) {
    const int32_t* r = kPermAtlasRects_005b2738[49];
    const int32_t u_x = CL_Hud_LerpRectX00412330(
        r, static_cast<float>(sp_cur) * 0.0006666666595265269f);
    (void)CL_PermTex_BindSlot(static_cast<uint32_t>(r[4]));
    CL_D3D_ApplyTexBlend(0);
    CL_D3D_Apply2DFlags(0x156U);
    float v[18]{};
    v[0] = static_cast<float>(x0) * 0.0625f;
    v[1] = static_cast<float>(bar_y0) * 0.0625f;
    v[2] = CL_ConvertDepthIndexToZ(0x100);
    v[3] = 1.0f; v[4] = 1.0f; v[5] = 1.0f; v[6] = 0.6953125f;
    v[7] = static_cast<float>(u_x) * 0.0625f;
    v[8] = static_cast<float>(r[1]) * 0.0625f;
    v[9] = static_cast<float>(x_fill) * 0.0625f;
    v[10] = static_cast<float>(bar_y1) * 0.0625f;
    v[11] = CL_ConvertDepthIndexToZ(0x100);
    v[12] = 1.0f; v[13] = 1.0f; v[14] = 1.0f; v[15] = 0.6953125f;
    v[16] = static_cast<float>(u_x + 0x10) * 0.0625f;
    v[17] = static_cast<float>(r[3]) * 0.0625f;
    (void)CL_2D_EmitVerticesScaled(4, 4, v, 2, 1U);
  }
  pkt = CL_PermTex_DrawQuadWhite004116e0(pkt, x_fp4, y_draw, 0x10);
  if (sp_cur >= rd_i16(w, 0x4eU) && x0 != x_fill) {
    const int32_t alpha_i = static_cast<int32_t>(rd_f32(w, 0x44U) * 127.0f);
    const int32_t* r = kPermAtlasRects_005b2738[46];
    const int32_t y_bot = y_draw + (r[3] - r[1]);
    CL_GsBlend_Apply(0x48ULL);
    (void)CL_PermTex_BindSlot(static_cast<uint32_t>(r[4]));
    CL_D3D_ApplyTexBlend(0);
    CL_D3D_Apply2DFlags(0x156U);
    const float fa = static_cast<float>(alpha_i & 0xff) * 0.0078125f;
    float v[18]{};
    v[0] = static_cast<float>(x0) * 0.0625f;
    v[1] = static_cast<float>(y_draw) * 0.0625f;
    v[2] = CL_ConvertDepthIndexToZ(0x100);
    v[3] = 1.0f; v[4] = 1.0f; v[5] = 1.0f; v[6] = fa;
    v[7] = static_cast<float>(r[0]) * 0.0625f;
    v[8] = static_cast<float>(r[1]) * 0.0625f;
    v[9] = static_cast<float>(x_fill) * 0.0625f;
    v[10] = static_cast<float>(y_bot) * 0.0625f;
    v[11] = CL_ConvertDepthIndexToZ(0x100);
    v[12] = 1.0f; v[13] = 1.0f; v[14] = 1.0f; v[15] = fa;
    v[16] = static_cast<float>(r[0] + 0x10) * 0.0625f;
    v[17] = static_cast<float>(r[3]) * 0.0625f;
    (void)CL_2D_EmitVerticesScaled(4, 4, v, 2, 1U);
    CL_GsBlend_Apply(0x44ULL);
  }
  int32_t stocks = static_cast<int32_t>(sp_cur) / static_cast<int32_t>(rd_i16(w, 0x52U));
  if (stocks < 0) stocks = 0;
  else if (stocks > 0x63) stocks = 0x63;
  const int32_t num_x = x_fp4 + 0x3a0 + (stocks < 10 ? 0x40 : 0);
  pkt = CL_Hud_DrawScaledDigits00412fd0(pkt, num_x, y_draw + 0x80, stocks, 0x80808080U, 0U, 0, 2, 1.0f, 0U);
  CL_GsBlend_Apply(0x48ULL);
  pkt = CL_PermTex_DrawQuadWhite004116e0(pkt, x_fp4, y_draw, 0x11);
  CL_GsBlend_Apply(0x44ULL);
  CL_Minimap_SetZTestAlways();
  return pkt;
}

// 0x0040fee0 FUN_0040fee0 (CL_Hud_DrawHpBar0040fee0)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_Hud_DrawHpBar0040fee0(
    int32_t pkt, int32_t x_fp4, int32_t y_fp4, const void* work_v) {
  const CLHpBarLayout_005b2470& cfg = kHpBarLayout_005b2470[mc_u8()[0x0eU] != 0U ? 1 : 0];
  const uint8_t* w = static_cast<const uint8_t*>(work_v);
  const int32_t hp_cur = rd_i16(w, 0x18U);
  const int32_t hp_tr  = rd_i16(w, 0x1aU);
  const int32_t hp_max = rd_i16(w, 0x1cU);
  const int32_t x0 = x_fp4 - 8;
  const int32_t x_cur = x0 - static_cast<int32_t>(static_cast<float>(hp_cur) * 0.4000000059604645f * -16.0f);
  const int32_t x_tr  = x0 - static_cast<int32_t>(static_cast<float>(hp_tr)  * 0.4000000059604645f * -16.0f);
  const int32_t x_max = x0 - static_cast<int32_t>(static_cast<float>(hp_max) * 0.4000000059604645f * -16.0f);
  const int32_t bar_y0 = y_fp4 + cfg.y_off_fp4 - 8;
  const int32_t bar_y1 = bar_y0 + cfg.h_fp4;

  if (x0 != x_cur) {
    const float ratio = static_cast<float>(hp_cur) / static_cast<float>(hp_max);
    const uint32_t fr = CL_GLOBAL_VAR(uint32_t, g_LoopFrameCounter, 0x00afc6b8);
    const bool blink = (ratio < 0.10000000149011612f)
        ? ((fr & 4U) != 0U)
        : ((ratio < 0.25f) && ((fr & 0xfU) < 4U));
    if (blink) {
      CL_D3D_Apply2DFlags(0x146U);
      float v[18]{};
      v[0] = static_cast<float>(x0) * 0.0625f;
      v[1] = static_cast<float>(bar_y0) * 0.0625f;
      v[2] = CL_ConvertDepthIndexToZ(0x100);
      v[3] = 1.9921875f; v[4] = 1.03125f; v[5] = 0.6875f; v[6] = 1.390625f;
      v[9] = static_cast<float>(x_cur) * 0.0625f;
      v[10] = static_cast<float>(bar_y1) * 0.0625f;
      v[11] = CL_ConvertDepthIndexToZ(0x100);
      v[12] = 1.9921875f; v[13] = 1.03125f; v[14] = 0.6875f; v[15] = 1.390625f;
      (void)CL_2D_EmitVerticesScaled(4, 4, v, 2, 1U);
    } else {
      const int32_t* r = kPermAtlasRects_005b2738[48];
      const int32_t u_x = CL_Hud_LerpRectX00412330(r, ratio);
      (void)CL_PermTex_BindSlot(static_cast<uint32_t>(r[4]));
      CL_D3D_ApplyTexBlend(0);
      CL_D3D_Apply2DFlags(0x156U);
      const float fu = static_cast<float>(u_x) * 0.0625f;
      float v[18]{};
      v[0] = static_cast<float>(x0) * 0.0625f;
      v[1] = static_cast<float>(bar_y0) * 0.0625f;
      v[2] = CL_ConvertDepthIndexToZ(0x100);
      v[3] = 1.0f; v[4] = 1.0f; v[5] = 1.0f; v[6] = 0.6953125f;
      v[7] = fu; v[8] = static_cast<float>(r[1]) * 0.0625f;
      v[9] = static_cast<float>(x_cur) * 0.0625f;
      v[10] = static_cast<float>(bar_y1) * 0.0625f;
      v[11] = CL_ConvertDepthIndexToZ(0x100);
      v[12] = 1.0f; v[13] = 1.0f; v[14] = 1.0f; v[15] = 0.6953125f;
      v[16] = fu; v[17] = static_cast<float>(r[3]) * 0.0625f;
      (void)CL_2D_EmitVerticesScaled(4, 4, v, 2, 1U);
    }
  }
  if (x_cur != x_tr) {
    CL_D3D_Apply2DFlags(0x10eU);
    float v[18]{};
    v[0] = static_cast<float>(x_cur) * 0.0625f;
    v[1] = static_cast<float>(bar_y0) * 0.0625f;
    v[2] = CL_ConvertDepthIndexToZ(0x100);
    v[3] = 1.9921875f; v[4] = 1.9921875f; v[5] = 1.9921875f; v[6] = 1.0f;
    v[9] = static_cast<float>(x_tr) * 0.0625f;
    v[10] = static_cast<float>(bar_y1) * 0.0625f;
    v[11] = CL_ConvertDepthIndexToZ(0x100);
    v[12] = 1.9921875f; v[13] = 1.9921875f; v[14] = 1.9921875f; v[15] = 1.0f;
    (void)CL_2D_EmitVerticesScaled(4, 4, v, 2, 1U);
    CL_D3D_SetStateFlag(0x1eU, 1);
  }
  if (x_tr != x_max) {
    CL_D3D_Apply2DFlags(0x146U);
    float v[18]{};
    v[0] = static_cast<float>(x_tr) * 0.0625f;
    v[1] = static_cast<float>(bar_y0) * 0.0625f;
    v[2] = CL_ConvertDepthIndexToZ(0x100);
    v[6] = 0.59375f;
    v[9] = static_cast<float>(x_max) * 0.0625f;
    v[10] = static_cast<float>(bar_y1) * 0.0625f;
    v[11] = CL_ConvertDepthIndexToZ(0x100);
    v[15] = 0.59375f;
    (void)CL_2D_EmitVerticesScaled(4, 4, v, 2, 1U);
  }
  return CL_Hud_DrawTiledBar004120d0(
      pkt, x_fp4, y_fp4, static_cast<float>(hp_max), 0.4000000059604645f,
      cfg.offset_px, cfg.cap_rect, cfg.fill_rect);
}

// 0x0040fc70 FUN_0040fc70 (CL_Hud_DrawSiegMedallion0040fc70)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_Hud_DrawSiegMedallion0040fc70(
    int32_t pkt, int32_t x_fp4, int32_t y_fp4, const void* work_v) {
  const uint8_t* w = static_cast<const uint8_t*>(work_v);
  const uint32_t slot_idx = w[0x57U];
  const uint32_t leg_id = mc_u8()[0x06U + slot_idx];
  if (w[0x54U] != 0U) {
    CL_PermTex_DrawQuad(pkt, x_fp4 + 0x120, y_fp4 + 0x160,
                        static_cast<int32_t>(slot_idx + 0x23U), rd_u32(w, 0x68U), 0U);
  }
  pkt = CL_PermTex_DrawQuadWhite004116e0(pkt, x_fp4, y_fp4, 0xc);
  CL_GsBlend_Apply(0x48ULL);
  if (w[0x58U] != 0U) {
    CL_PermTex_DrawQuad(pkt, x_fp4 + 0x120, y_fp4 + 0x160, 0x13,
                        (static_cast<uint32_t>(w[0x58U]) << 24) | 0x00808080U, 0U);
  }
  CL_GsBlend_Apply(0x44ULL);
  if (w[0x54U] != 0U && ((*menu_slot_u8(0x00ad2ecaU) & (1U << leg_id)) != 0U)) {
    int32_t a = static_cast<int32_t>(w[0x71U]);
    if (a > 0x80) a = 0x80;
    CL_PermTex_DrawQuad(pkt, x_fp4 + 0x120, y_fp4 + 0x160,
                        static_cast<int32_t>(w[0x70U]) + 4,
                        (static_cast<uint32_t>(a) << 24) | 0x00808080U, 0U);
  }
  CL_GsBlend_Apply(0x48ULL);
  if (w[0x59U] != 0U) {
    const int32_t pulse = static_cast<int32_t>(rd_f32(w, 0x40U) * 127.0f);
    const int32_t rx = x_fp4 + 0x210;
    const int32_t ry = y_fp4 + 0x290;
    if (w[0x5aU] != 0U) {
      const uint32_t a = static_cast<uint32_t>(
          (static_cast<int32_t>(w[0x5aU]) * static_cast<int32_t>(w[0x59U]) * pulse) >> 14);
      const uint32_t col = (a << 24) | 0x00808080U;
      pkt = CL_PermTex_DrawQuadRot00411a70(pkt, rx, ry, 0, 0x160, 0x150, rd_f32(w, 0x5cU), col, 0U, 0x20U);
      pkt = CL_PermTex_DrawQuadRot00411a70(pkt, rx, ry, 0, 0x160, 0x150, rd_f32(w, 0x60U), col, 0U, 0x20U);
    }
    if (w[0x5bU] != 0U) {
      const uint32_t a = static_cast<uint32_t>(
          (static_cast<int32_t>(w[0x5bU]) * static_cast<int32_t>(w[0x59U]) * pulse) >> 14);
      const uint32_t col = (a << 24) | 0x00808080U;
      pkt = CL_PermTex_DrawQuadRot00411a70(pkt, rx, ry, 1, 0x160, 0x150, rd_f32(w, 0x5cU), col, 0U, 0x20U);
      pkt = CL_PermTex_DrawQuadRot00411a70(pkt, rx, ry, 1, 0x160, 0x150, rd_f32(w, 0x60U), col, 0U, 0x20U);
    }
  }
  CL_GsBlend_Apply(0x44ULL);
  return pkt;
}

// 0x0040fad0 FUN_0040fad0 (CL_Hud_DrawSiegSubMedallion0040fad0)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_Hud_DrawSiegSubMedallion0040fad0(
    int32_t pkt, int32_t x_fp4, int32_t y_fp4, const void* work_v) {
  const uint8_t* w = static_cast<const uint8_t*>(work_v);
  const int32_t px = x_fp4 + 0x220;
  const int32_t py = y_fp4 + 0x2b0;
  pkt = CL_PermTex_DrawQuadRot00411a70(
      pkt, px, py, 0xd, 0x140, 0x1e0,
      rd_f32(w, 0x30U) * 0.01745329238474369f, 0x80808080U, 0U, 0x30U);
  if (w[0x54U] > 1U) {
    const int32_t other_slot = 1 - static_cast<int32_t>(w[0x57U]);
    const uint32_t other_leg = mc_u8()[0x06U + other_slot];
    const float ang = rd_f32(w, 0x24U) * 0.01745329238474369f;
    const int32_t ox = x_fp4 + 0x210;
    const int32_t oy = y_fp4 + 0x290;
    pkt = CL_PermTex_DrawQuadRot00411a70(pkt, ox, oy, 0xf, -0x20, -0x190, ang, 0x80808080U, 0U, 0x30U);
    pkt = CL_PermTex_DrawQuadRot00411a70(
        pkt, ox, oy, other_slot + 0x21, -0x20, -0x190, ang, rd_u32(w, 0x68U), rd_u32(w, 0x6cU), 0x30U);
    if ((*menu_slot_u8(0x00ad2ecaU) & (1U << other_leg)) != 0U) {
      int32_t a = static_cast<int32_t>(w[0x71U]);
      if (a > 0x80) a = 0x80;
      pkt = CL_PermTex_DrawQuadRot00411a70(
          pkt, ox, oy, static_cast<int32_t>(w[0x70U]) + 8, -0x20, -0x190, ang,
          (static_cast<uint32_t>(a) << 24) | 0x00808080U, 0U, 0x30U);
    }
  }
  pkt = CL_PermTex_DrawQuadRot00411a70(
      pkt, px, py, 0xe, 0x170, -0x80,
      rd_f32(w, 0x2cU) * 0.01745329238474369f, 0x80808080U, 0U, 0x30U);
  return pkt;
}

// 0x0040fa70 FUN_0040fa70 (CL_Hud_DrawSiegGauges0040fa70)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Hud_DrawSiegGauges0040fa70(
    void* work_v, const void* unused_p0, int32_t x_fp4, int32_t y_fp4) {
  (void)unused_p0;
  int32_t pkt = CL_Hud_DrawSiegSubMedallion0040fad0(0, x_fp4, y_fp4, work_v);
  pkt = CL_Hud_DrawSiegMedallion0040fc70(pkt, x_fp4, y_fp4, work_v);
  pkt = CL_Hud_DrawStockBar00410430(pkt, x_fp4 + 0x500, y_fp4 + 0x210, work_v);
  pkt = CL_Hud_DrawSpBar00410b40(pkt, x_fp4 + 0x500, y_fp4 + 0x210, work_v);
  (void)CL_Hud_DrawHpBar0040fee0(pkt, x_fp4 + 0x500, y_fp4 + 0xb0, work_v);
}

// 0x00412670 FUN_00412670 (CL_Hud_DrawArciaGauges00412670)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Hud_DrawArciaGauges00412670(
    const void* work_v, const void* unused_p0, int32_t x_fp4, int32_t y_fp4) {
  (void)unused_p0;
  int32_t pkt = CL_Hud_DrawArciaIcon004126c0(0, x_fp4, y_fp4, work_v);
  pkt = CL_Hud_DrawHpBar0040fee0(pkt, x_fp4 + 0x500, y_fp4 + 0xb0, work_v);
  (void)CL_Hud_DrawArciaBullets00412760(pkt, x_fp4 + 0x500, y_fp4 + 0x270, work_v);
}

// 0x0040f3d0 FUN_0040f3d0 (CL_Hud_DrawPlayerGauges0040f3d0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Hud_DrawPlayerGauges0040f3d0(void* work_v, const void* player0) {
  const uint8_t* w = static_cast<const uint8_t*>(work_v);
  const int32_t* pos = reinterpret_cast<const int32_t*>(w + 0x0cU);
  if (CL_Hud_IsPosAtPreset004123a0(pos, 0) != 0) return;
  int32_t x = pos[0];
  int32_t y = rd_i32(w, 0x10U);
  int32_t ox = 0, oy = 0;
  CL_Hud_ZeroPair004124f0(w + 0x14U, &ox, &oy);
  x += ox;
  y += oy;
  if (mc_u8()[0x0eU] == 0U) {
    CL_Hud_DrawSiegGauges0040fa70(work_v, player0, x, y);
  } else {
    CL_Hud_DrawArciaGauges00412670(work_v, player0, x, y);
  }
}

// 0x0040edb0 FUN_0040edb0 (CL_Hud_Draw)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Hud_Draw(void) {
  uint8_t& active = CL_GLOBAL_VAR(uint8_t, g_HudDrawActive_00673400, 0x00673400);
  if (active == 0U) return;
  CL_Hud_Begin2DPass0040f200();
  void* work = cl_ptr32_decode<void>(CL_GLOBAL_VAR(uint32_t, g_HudDrawWorkPtr_006733fc, 0x006733fc));
  const void* player0 = cl_ptr32_decode<const void>(
      CL_GLOBAL_VAR(uint32_t, g_HudDrawPlayerPtr_006733f8, 0x006733f8));
  CL_Hud_DrawPlayerGauges0040f3d0(work, player0);
  CL_Hud_DrawScoreAndCombo00412cc0(work, player0);
  CL_Hud_DrawBossGauge00413730(work);
  CL_Minimap_Draw004142f0(work, player0);
  CL_Hud_End2DPass0040f230();
  active = 0U;
}

} // namespace cl_decomp
