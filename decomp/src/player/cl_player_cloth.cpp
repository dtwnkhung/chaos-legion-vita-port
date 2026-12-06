#include "cl_types.h"
#include "cl_globals.h"
#include "cl_platform.h"

#include <math.h>
#include <stdint.h>
#include <string.h>

namespace cl_decomp {

extern "C" void   CL_CDECL CL_Mat4_Identity(float* out);
extern "C" void   CL_CDECL CL_Mat4_Copy(void* dst, const void* src); // 0x00543ba0
extern "C" void   CL_CDECL CL_Vec3_Copy(uint32_t* dst, const uint32_t* src);
extern "C" void   CL_CDECL CL_Vec3_Add(float* out, const float* a, const float* b);
extern "C" void   CL_CDECL CL_Vec3_Sub(float* out, const float* a, const float* b);
extern "C" void   CL_CDECL CL_Vec3_ScaleRaw(float* out, const float* v, float scale);
extern "C" float* CL_CDECL CL_Vec3_Normalize(float* out, const float* in);
extern "C" float  CL_CDECL CL_Vec3_DotRaw(const float* a, const float* b);
extern "C" void   CL_CDECL CL_Vec3_Cross(float* out, const float* a, const float* b);
extern "C" void   CL_CDECL CL_Vec3_TransformCoordMatFirst(float* out, const float* m, const float* v);
extern "C" void   CL_CDECL CL_Mat4_InvRigid(float* out, const float* m);
extern "C" void   CL_CDECL CL_Mat4_MulRevProxy(float* out, const float* a, const float* b); // 0x004eb2e0
extern "C" void   CL_CDECL CL_Color_LerpRgba(float* out, const float* c0, const float* c1, float t); // 0x004f6c60
extern "C" int32_t CL_CDECL CL_Math_Imin(int32_t a, int32_t b); // 0x004ebfb0
extern "C" void   CL_CDECL CL_Vec4_Add(float* out, const float* a, const float* b); // 0x005440e0
extern "C" void   CL_CDECL CL_Vec4_Sub(float* out, const float* a, const float* b); // 0x00544140
extern "C" void   CL_CDECL CL_Vec4_Scale(float* out, const float* v, float scale); // 0x00544380
extern "C" void   CL_CDECL CL_Vec3_CrossVec4(float* out, const float* a, const float* b); // 0x00544280
extern "C" void   CL_CDECL CL_Vec3_NormalizeVec4(float* out, const float* in); // 0x005442f0
extern "C" void   CL_CDECL CL_Fx_Vec3TransformCoordMat(float* out4, const float* m, const float* v4); // 0x004eb300
extern "C" float  CL_CDECL CL_Vec3_Dist3D(const float* a, const float* b); // 0x004eb1b0
extern "C" void   CL_CDECL CL_Vec3_AddSetW1(float* out4, const float* a, const float* b); // 0x004eb180
extern "C" void   CL_CDECL CL_Vec2_ScaleKeepZW(float* out4, const float* in4, float s); // 0x004ebcf0
extern "C" float  CL_CDECL CL_ClampFloatRange(float lo, float hi, float val); // 0x004ebf20
extern "C" float  CL_CDECL CL_Vec3_LengthProxy(const float* v); // 0x004ebd20
extern "C" void   CL_CDECL CL_Vec3_NormalizeScaleCopyW(float* out4, const float* in4, float scale); // 0x004ebe10
extern "C" void   CL_CDECL CL_Cloth_StepRings(void* plist, void* ring_entries, const int8_t* cfg, const float* ctrl_pts, const void* actor, float blend_rate, int32_t max_ring); // 0x004f3470
extern "C" int32_t CL_CDECL CL_Cloth_DrawShadowDepthStrips(const void* mesh_v, const uint32_t* desc_ptr_box, const void* normals_v, uint32_t unused4, uint32_t unused5, uint32_t unused6, const void* shadow_ctx_v); // 0x004f4840
extern "C" int32_t CL_CDECL CL_Cloth_DrawLitStripsDispatch(const void* mesh_v, const uint32_t* desc_ptr_box, const void* normals_v, uint32_t blend_flags); // 0x004f4800
extern "C" void CL_CDECL CL_Unk004f4190(const void* ctx); // 0x004f4190
extern "C" void CL_CDECL CL_D3D_SetStateFlag(uint32_t op, int32_t val); // 0x00540550
extern "C" uintptr_t CL_CDECL CL_D3D_SetActiveTexture(uintptr_t tex_entry_handle); // 0x00540a50
extern "C" uint32_t CL_CDECL CL_Scene_SetTransformMode(int32_t mode, const float* mat); // 0x005454a0
extern "C" int32_t CL_CDECL CL_Gs_WriteReg(uint32_t reg_id, int32_t ctxt, uint32_t val_lo, uint32_t val_hi, uintptr_t pkt_addr); // 0x00484e30
extern "C" void CL_CDECL CL_Gs_CacheReg(uint32_t val, int32_t idx); // 0x00483950
extern "C" void CL_CDECL CL_Gs_InvalidateRegCache(void); // 0x00483930
extern "C" void CL_CDECL CL_Actor_LogIds(void* actor, uint32_t arg); // 0x004e7e80
extern "C" void CL_CDECL CL_NoOp_00405ba0(void); // 0x00405ba0
extern "C" uint32_t CL_CDECL CL_Fx_SetupSceneTransformAndLights004866a0(const float* world_mat, uint32_t unused_p2, const void* lights_ctx, uint32_t flags); // 0x004866a0
extern "C" uint32_t CL_CDECL CL_Gs_BuildVifPrimHeader(uint32_t* out_pkt, uint32_t mode); // 0x00486630
extern "C" uint32_t CL_CDECL CL_D3D_PrepareAdditiveRenderState(void); // 0x00485760
extern "C" uint32_t CL_CDECL CL_Unk00484dc0(uint32_t* p); // 0x00484dc0
extern "C" uint32_t CL_CDECL CL_Cpc_LoadSlotGetEntry400(int16_t slot_id, int32_t idx); // 0x004eecc0
extern "C" void CL_CDECL CL_Scene_RenderLitPass004863a0(void* mesh_obj_v); // 0x004863a0
extern "C" uint32_t CL_CDECL CL_Pad_SetVibration(int32_t, int32_t, int32_t, int32_t, int32_t); // 0x00578ec0

namespace {

// helper: 3D Euclidean distance
inline float vec3_dist(const float* a, const float* b) {
  const float dx = a[0] - b[0];
  const float dy = a[1] - b[1];
  const float dz = a[2] - b[2];
  return sqrtf(dx * dx + dy * dy + dz * dz);
}

// helper: 4-float vector copy
inline void vec4_copy(float* dst, const float* src) {
  dst[0] = src[0];
  dst[1] = src[1];
  dst[2] = src[2];
  dst[3] = src[3];
}

// helper: cyclic index wrap into [0, n)
inline int32_t wrap_idx(int32_t idx, int32_t n) {
  if (n <= 0) return 0;
  if (idx < 0) idx += n;
  if (idx >= n) idx -= n;
  return idx;
}

} // namespace

// 0x004eb520 FUN_004eb520 (CL_Cloth_TriNormal)
// @verified: emu_ab, host_test
// @vita: yes
extern "C" void CL_CDECL CL_Cloth_TriNormal(
    float* out, const float* center, const float* a, const float* b) {
  float da[4]{}, db[4]{}, cr[4]{};
  CL_Vec4_Sub(da, a, center);
  CL_Vec4_Sub(db, b, center);
  CL_Vec3_CrossVec4(cr, da, db);
  CL_Vec3_NormalizeVec4(out, cr);
  out[3] = 0.0f;
}

namespace {

// Static descriptors verbatim from ChaosLegion.exe .rdata (0x5c0e30..0x5c1228)

struct CLClothGridCfg {
  int8_t  count0;     // 13 anchors around shoulder/back
  uint8_t wrap_flag;  // 0
  int8_t  segs;       // 8 segments along coat length -> 9 rows (13 * 9 = 117 nodes)
  uint8_t pad;
  float   total_len;  // 10.0f
  float   total_w;    // 2.4f
  float   u_end;      // 0.0f
  float   v_end;      // 0.99609375f (0x3f7f0000)
};

struct CLClothAnchorDef {
  float    pos[4];
  float    nrm[4];
  float    u;
  float    v;
  uint16_t u16_0;
  uint16_t u16_1;
  uint32_t bone_idx;
};

struct CLClothCapsuleDef {
  uint8_t flag;
  int8_t  bone_idx;
  uint8_t pad;
  uint8_t is_last;
  float   radius;
  float   length;
  float   v0[4];
  float   v1[4];
};

static const CLClothGridCfg kClothCfg = {
  13, 0U, 8, 0U, 10.0f, 2.4f, 0.0f, 0.99609375f
};

// 13 x 0x30 entries from 0x005c0fa0..0x005c120f
static const CLClothAnchorDef kClothAnchorDefs[13] = {
  { {  0.8622f, -0.0338f, -0.9942f, 1.0f }, {  0.4797f, -0.0316f, -0.8768f, 0.0f }, 0.0227f, 0.6784f, 0U, 0x3f80U, 5U },
  { {  1.0939f, -0.0232f, -0.8679f, 1.0f }, {  0.6470f, -0.0543f, -0.7605f, 0.0f }, 0.0540f, 0.6819f, 0U, 0x3f80U, 5U },
  { {  1.2765f,  0.1036f, -0.5379f, 1.0f }, {  0.9471f, -0.0267f, -0.3199f, 0.0f }, 0.1070f, 0.6857f, 0U, 0x3f80U, 5U },
  { {  1.3625f,  0.1809f,  0.2642f, 1.0f }, {  0.9832f, -0.0318f,  0.1797f, 0.0f }, 0.1697f, 0.6850f, 0U, 0x3f80U, 5U },
  { {  1.0696f,  0.0394f,  0.8307f, 1.0f }, {  0.7891f,  0.0672f,  0.6106f, 0.0f }, 0.2193f, 0.6644f, 0U, 0x3f80U, 5U },
  { {  0.5224f, -0.0266f,  1.1200f, 1.0f }, {  0.3777f,  0.0997f,  0.9205f, 0.0f }, 0.2767f, 0.6611f, 0U, 0x3f80U, 5U },
  { {  0.0000f, -0.0285f,  1.2429f, 1.0f }, {  0.0000f,  0.1019f,  0.9948f, 0.0f }, 0.3290f, 0.6611f, 0U, 0x3f80U, 5U },
  { { -0.5224f, -0.0266f,  1.1200f, 1.0f }, { -0.3777f,  0.0997f,  0.9205f, 0.0f }, 0.3804f, 0.6611f, 0U, 0x3f80U, 5U },
  { { -1.0696f,  0.0394f,  0.8307f, 1.0f }, { -0.7891f,  0.0672f,  0.6106f, 0.0f }, 0.4366f, 0.6644f, 0U, 0x3f80U, 5U },
  { { -1.3625f,  0.1809f,  0.2642f, 1.0f }, { -0.9832f, -0.0318f,  0.1797f, 0.0f }, 0.4853f, 0.6850f, 0U, 0x3f80U, 5U },
  { { -1.2765f,  0.1036f, -0.5379f, 1.0f }, { -0.9471f, -0.0267f, -0.3199f, 0.0f }, 0.5468f, 0.6857f, 0U, 0x3f80U, 5U },
  { { -1.0939f, -0.0232f, -0.8679f, 1.0f }, { -0.6470f, -0.0543f, -0.7605f, 0.0f }, 0.5988f, 0.6819f, 0U, 0x3f80U, 5U },
  { { -0.8622f, -0.0338f, -0.9942f, 1.0f }, { -0.4797f, -0.0316f, -0.8768f, 0.0f }, 0.6295f, 0.6784f, 0U, 0x3f80U, 5U },
};

// 0x005c0e30: torso + thighs collision capsules (active default)
static CLClothCapsuleDef kClothCapsules0[3] = {
  { 0U, 4,  0U, 0U,   1.80f, 0.0f, { 0.0f, -5.0f, 0.0f, 1.0f }, { 0.0f, 2.8f, 0.0f, 1.0f } },
  { 0U, 20, 0U, 0U,   1.25f, 0.0f, { 0.0f,  0.0f, 0.0f, 1.0f }, { 0.0f, 6.0f, 0.0f, 1.0f } },
  { 0U, 17, 0U, 0xffU, 1.25f, 0.0f, { 0.0f,  0.4f, 0.0f, 1.0f }, { 0.0f, 6.4f, 0.0f, 1.0f } },
};

// 0x005c0eb8: secondary crouch/pelvis capsule set
static CLClothCapsuleDef kClothCapsules1[2] = {
  { 0U, 4,  0U, 0U,   1.80f, 0.0f, { 0.0f, -5.0f, 0.0f, 1.0f }, { 0.0f, 0.0f,  0.0f, 1.0f } },
  { 0U, 16, 0U, 0xffU, 2.05f, 0.0f, { 0.0f,  0.0f, 0.5f, 1.0f }, { 0.0f, 6.0f, -1.0f, 1.0f } },
};

struct CLClothNode {
  float   pos[4];       // +0x00
  float   prev[4];      // +0x10
  float   vel[4];       // +0x20
  uint8_t pinned;       // +0x30
  uint8_t pad31[7];     // +0x31
  int16_t nbr[8];       // +0x38
  float   rest_len[8];  // +0x48
};

struct CLClothUVNode {
  float    u;
  float    v;
  float    w1;
  uint32_t pad0;
  int32_t  nbr0_a;
  int32_t  nbr0_b;
  int32_t  nbr1_a;
  int32_t  nbr1_b;
};

struct CLClothGrid {
  uint16_t      n_nodes;     // 117
  uint8_t       n_iters;     // 4
  uint8_t       pad3;
  float         width_scale; // 2.8f
  CLClothNode*  nodes;
  CLClothUVNode* uvs;
  void*         aux;
};

struct CLClothAnchorRuntime {
  const float* bone_world_mat;
  uint16_t     node_idx;
  uint16_t     pad;
};

struct CLClothAnchors {
  const CLClothGridCfg*    cfg;
  const CLClothAnchorDef*  defs;
  CLClothAnchorRuntime     rt[13];
};

struct CLClothCapsuleRt {
  const float* bone_world_mat;
  float        inv_mat[16];
  int32_t      bone_idx;
};

struct CLClothCapsuleRig {
  const float*      actor_bones; // unused placeholder
  int32_t           count;
  CLClothCapsuleDef* defs;
  CLClothCapsuleRt  rt[3];
};

static CLClothNode       g_ClothNodes[140]{};
static CLClothUVNode     g_ClothUVs[140]{};
static CLClothGrid       g_ClothGrid{};
static CLClothAnchors    g_ClothAnchors{};
static CLClothCapsuleRig g_ClothCapRig0{};
static CLClothCapsuleRig g_ClothCapRig1{};
static CLClothCapsuleRig g_ClothCapRig2{};

// Arcia cloth descriptors from ChaosLegion.exe .rdata (0x5c1238..0x5c1543)
static const CLClothGridCfg kArciaClothCfg = {
  3, 1U, 16, 0U, 10.0f, 3.2f, 0.99609375f, 0.0f
};
static const CLClothAnchorDef kArciaAnchorDefs[3] = {
  { {  0.4089f, -2.2267f, 1.5087f, 1.0f }, {  0.2364f,  0.1138f, 0.9650f, 0.0f }, 0.3867f, 0.7344f, 0U, 0x3f80U, 5U },
  { {  0.0000f, -2.3784f, 1.7733f, 1.0f }, {  0.0000f, -0.0456f, 0.9990f, 0.0f }, 0.3867f, 0.8672f, 0U, 0x3f80U, 5U },
  { { -0.4089f, -2.2267f, 1.5087f, 1.0f }, { -0.2364f,  0.1138f, 0.9650f, 0.0f }, 0.3867f, 0.9961f, 0U, 0x3f80U, 5U },
};
static CLClothCapsuleDef kArciaCapsules[3] = {
  { 0U, 5,  0U, 0U,    1.80f, 0.0f, { 0.0f, -2.0f, 0.0f, 1.0f }, {  0.0f, 2.8f, 0.0f, 1.0f } },
  { 0U, 13, 0U, 0U,    0.85f, 0.0f, { 0.0f,  0.0f, 0.0f, 1.0f }, { -2.0f, 0.0f, 0.0f, 1.0f } },
  { 0U, 9,  0U, 0xffU, 0.85f, 0.0f, { 0.0f,  0.0f, 0.0f, 1.0f }, {  2.0f, 0.0f, 0.0f, 1.0f } },
};

// helper: 3D linear vector interpolation preserving w
inline void vec3_lerp(float* out, const float* a, const float* b, float t) {
  out[0] = b[0] + (a[0] - b[0]) * t;
  out[1] = b[1] + (a[1] - b[1]) * t;
  out[2] = b[2] + (a[2] - b[2]) * t;
  out[3] = b[3];
}

// 0x004f2afb..0x004f2c3a: select the first two complete normal-neighbor pairs.
// Indices represent the original node pointers in the host-port UV structure.
extern "C" void CL_CDECL CL_Cloth_SelectNormalPairs_004f2620(
    int32_t count, int32_t segs, int32_t i, int32_t j, int32_t out[4]) {
  static const int32_t pairs[4][4] = {
    {0, -1, -1, 0}, {0, 1, 1, 0}, {1, 0, 0, -1}, {-1, 0, 0, 1},
  };
  int32_t found = 0;
  for (int32_t t = 0; t < 4 && found < 2; ++t) {
    const int32_t x0 = i + pairs[t][0], y0 = j + pairs[t][1];
    const int32_t x1 = i + pairs[t][2], y1 = j + pairs[t][3];
    if (x0 >= 0 && y0 >= 0 && x0 < count && y0 <= segs &&
        x1 >= 0 && y1 >= 0 && x1 < count && y1 <= segs) {
      out[2 * found] = x0 * (segs + 1) + y0;
      out[2 * found + 1] = x1 * (segs + 1) + y1;
      ++found;
    }
  }
  if (found < 2) { out[2] = out[0]; out[3] = out[1]; }
}

// 0x004f2620: build the cloth grid and its anchor bindings.
extern "C" void CL_CDECL CL_Cloth_BuildGrid_004f2620(
    void* grid_v, void* anchors_v, const void* cfg_v, const void* defs_v, const void* actor_v) {
  auto* grid = static_cast<CLClothGrid*>(grid_v);
  auto* anchors = static_cast<CLClothAnchors*>(anchors_v);
  const auto* cfg = static_cast<const CLClothGridCfg*>(cfg_v);
  const auto* defs = static_cast<const CLClothAnchorDef*>(defs_v);
  const auto* actor = static_cast<const uint8_t*>(actor_v);
  anchors->cfg = cfg;
  anchors->defs = defs;
  float arc = 0.0f;
  for (int32_t i = 1; i < cfg->count0; ++i)
    arc += CL_Vec3_Dist3D(defs[i - 1].pos, defs[i].pos);
  const float lateral = (cfg->total_w - 1.0f) * arc / (cfg->segs - 1) / cfg->count0;
  const float segment = cfg->total_len / cfg->segs;
  // 0x004f26b9: only one texture coordinate advances, chosen by a strict comparison.
  const float du = cfg->u_end > cfg->v_end ? (cfg->u_end - defs[0].u) / cfg->segs : 0.0f;
  const float dv = cfg->u_end > cfg->v_end ? 0.0f : (cfg->v_end - defs[0].v) / cfg->segs;
  int32_t max_index = -1;
  for (int32_t i = 0; i < cfg->count0; ++i) {
    const int32_t prev = wrap_idx(i - 1, cfg->count0);
    const int32_t next = wrap_idx(i + 1, cfg->count0);
    anchors->rt[i].node_idx = static_cast<uint16_t>(i * (cfg->segs + 1));
    uint32_t bone_ptr;
    memcpy(&bone_ptr, actor + 0x2e4U + defs[i].bone_idx * 4U, sizeof(bone_ptr));
    const uint8_t* bone = cl_ptr32_decode<uint8_t>(bone_ptr);
    const float* matrix = reinterpret_cast<const float*>(bone + 0xc0U);
    anchors->rt[i].bone_world_mat = matrix;
    float pos[4];
    CL_Fx_Vec3TransformCoordMat(pos, matrix, defs[i].pos);
    const float left = (i > 0 || cfg->wrap_flag == 1U) ? CL_Vec3_Dist3D(defs[prev].pos, defs[i].pos) : 0.0f;
    const float right = (i < cfg->count0 - 1 || cfg->wrap_flag == 1U) ? CL_Vec3_Dist3D(defs[next].pos, defs[i].pos) : 0.0f;
    for (int32_t j = 0; j <= cfg->segs; ++j) {
      const int32_t index = i * (cfg->segs + 1) + j;
      if (index > max_index) max_index = index;
      CLClothNode& node = grid->nodes[index];
      vec4_copy(node.pos, pos);
      vec4_copy(node.prev, pos);
      vec4_copy(node.vel, pos);
      int32_t n = 0;
      if (j > 0) { node.nbr[n] = static_cast<int16_t>(index - 1); node.rest_len[n++] = segment; }
      // 0x004f2982..0x004f298c excludes the final segment from the forward link.
      if (j < cfg->segs - 1) { node.nbr[n] = static_cast<int16_t>(index + 1); node.rest_len[n++] = segment; }
      if (j != 0 && (i > 0 || cfg->wrap_flag == 1U)) {
        node.nbr[n] = static_cast<int16_t>(prev * (cfg->segs + 1) + j);
        node.rest_len[n++] = left + j * lateral;
      }
      if (j != 0 && (i < cfg->count0 - 1 || cfg->wrap_flag == 1U)) {
        node.nbr[n] = static_cast<int16_t>(next * (cfg->segs + 1) + j);
        node.rest_len[n++] = right + j * lateral;
      }
      node.nbr[n] = -1;
      CLClothUVNode& uv = grid->uvs[index];
      uv.u = defs[i].u + j * du;
      uv.v = defs[i].v + j * dv;
      uv.w1 = 1.0f;
      uv.pad0 = 0U;
      int32_t pairs[4] = {uv.nbr0_a, uv.nbr0_b, uv.nbr1_a, uv.nbr1_b};
      CL_Cloth_SelectNormalPairs_004f2620(cfg->count0, cfg->segs, i, j, pairs);
      uv.nbr0_a = pairs[0]; uv.nbr0_b = pairs[1]; uv.nbr1_a = pairs[2]; uv.nbr1_b = pairs[3];
      pos[1] += segment;
    }
  }
  grid->n_nodes = static_cast<uint16_t>(max_index + 1);
}

// 0x004f38a0 FUN_004f38a0 (CL_Cloth_VerletStep)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Cloth_VerletStep(void* grid_ptr, const float* accel_and_damp) {
  CLClothGrid* g = static_cast<CLClothGrid*>(grid_ptr);
  const float damp = accel_and_damp[3];
  for (uint16_t i = 0U; i < g->n_nodes; ++i) {
    CLClothNode& nd = g->nodes[i];
    if (nd.nbr[0] < 0) continue;
    float vel[4] = {};
    CL_Vec4_Sub(vel, nd.pos, nd.prev);
    vec4_copy(nd.vel, nd.prev);
    vec4_copy(nd.prev, nd.pos);
    if (nd.pinned == 0U) {
      CL_Vec4_Scale(vel, vel, damp);
      CL_Vec4_Add(vel, vel, accel_and_damp);
      CL_Vec3_AddSetW1(nd.pos, nd.pos, vel);
    }
  }
}

// 0x004f3820 FUN_004f3820 (CL_Cloth_SolveOneSpring)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Cloth_SolveOneSpring(CLClothNode* a, CLClothNode* b, const float* params) {
  float d[4] = {};
  CL_Vec4_Sub(d, a->pos, b->pos);
  const float len = CL_Vec3_LengthProxy(d);
  CL_Vec3_NormalizeScaleCopyW(d, d, (len - params[0]) * params[1]);
  if (a->pinned == 0U) {
    CL_Vec3_Sub(a->pos, a->pos, d);
  }
  if (b->pinned == 0U) {
    CL_Vec3_Add(b->pos, b->pos, d);
  }
}

// 0x004f3730 FUN_004f3730 (CL_Cloth_SolveConstraints)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Cloth_SolveConstraints(void* grid_ptr) {
  CLClothGrid* g = static_cast<CLClothGrid*>(grid_ptr);
  if (g->n_iters == 0U) return; // 0x4f3757: test %eax,%eax; jle 0x4f380d
  const float stiffness = g->width_scale / static_cast<float>(g->n_iters);
  for (uint8_t it = 0U; it < g->n_iters; ++it) {
    for (uint16_t i = 0U; i < g->n_nodes; ++i) {
      CLClothNode& a = g->nodes[i];
      if (a.nbr[0] < 0) continue;
      for (int k = 0; k < 8 && a.nbr[k] >= 0; ++k) {
        const float params[2] = { a.rest_len[k], stiffness };
        CL_Cloth_SolveOneSpring(&a, &g->nodes[a.nbr[k]], params);
      }
    }
  }
}

// 0x004f3c00 FUN_004f3c00 (CL_Cloth_SmoothVel)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Cloth_SmoothVel(void* grid_ptr, float factor) {
  CLClothGrid* g = static_cast<CLClothGrid*>(grid_ptr);
  for (uint16_t i = 0U; i < g->n_nodes; ++i) {
    CLClothNode& nd = g->nodes[i];
    if (nd.nbr[0] < 0 || nd.pinned != 0U) continue;
    float v1[4]{}, v2[4]{}, acc[4]{};
    CL_Vec4_Sub(v1, nd.pos, nd.prev);
    CL_Vec4_Sub(v2, nd.prev, nd.vel);
    CL_Vec4_Sub(acc, v2, v1);
    CL_Vec4_Scale(acc, acc, factor);
    CL_Vec4_Add(nd.pos, nd.pos, acc);
  }
}

// 0x004f3ab0 FUN_004f3ab0 (CL_Cloth_ShiftNode3)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Cloth_ShiftNode3(CLClothNode* nd, const float* delta) {
  CL_Vec3_Add(nd->pos,  nd->pos,  delta);
  CL_Vec3_Add(nd->prev, nd->prev, delta);
  CL_Vec3_Add(nd->vel,  nd->vel,  delta);
}

// 0x004f3a60 FUN_004f3a60 (CL_Cloth_ShiftUnpinned)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Cloth_ShiftUnpinned(void* grid_ptr, const float* delta) {
  CLClothGrid* g = static_cast<CLClothGrid*>(grid_ptr);
  for (uint16_t i = 0U; i < g->n_nodes; ++i) {
    CLClothNode& nd = g->nodes[i];
    if (nd.nbr[0] >= 0 && nd.pinned == 0U) {
      CL_Cloth_ShiftNode3(&nd, delta);
    }
  }
}

// 0x004f3b30 FUN_004f3b30 (CL_Cloth_DampPrevXZ)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Cloth_DampPrevXZ(void* grid_ptr) {
  CLClothGrid* g = static_cast<CLClothGrid*>(grid_ptr);
  for (uint16_t i = 0U; i < g->n_nodes; ++i) {
    CLClothNode& nd = g->nodes[i];
    if (nd.nbr[0] >= 0 && nd.pinned == 0U) {
      nd.prev[0] = (nd.prev[0] + nd.pos[0]) * 0.5f;
      nd.prev[2] = (nd.prev[2] + nd.pos[2]) * 0.5f;
    }
  }
}

// 0x004f3ba0 FUN_004f3ba0 (CL_Cloth_FloorClamp)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Cloth_FloorClamp(void* grid_ptr, float floor_y) {
  CLClothGrid* g = static_cast<CLClothGrid*>(grid_ptr);
  for (uint16_t i = 0U; i < g->n_nodes; ++i) {
    CLClothNode& nd = g->nodes[i];
    if (nd.nbr[0] >= 0 && nd.pinned == 0U && nd.pos[1] > floor_y) {
      nd.pos[1] = floor_y;
      nd.prev[1] = floor_y;
    }
  }
}

} // namespace

// 0x004f2dc0 FUN_004f2dc0 (CL_Cloth_SnapToPose)
// Snaps or blends cloth grid nodes onto actor's current bone pose (param_6 = 1 on reset).
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Cloth_SnapToPose(
    void* g_v, void* anc_v, const void* cfg_v,
    const void* defs_v, const void* actor_obj, int32_t mode) {
  CLClothGrid* g = static_cast<CLClothGrid*>(g_v);
  CLClothAnchors* anc = static_cast<CLClothAnchors*>(anc_v);
  const CLClothGridCfg* cfg = static_cast<const CLClothGridCfg*>(cfg_v);
  const CLClothAnchorDef* defs = static_cast<const CLClothAnchorDef*>(defs_v);
  static const float kModeWeights[15] = {
    0.0f, 1.0f, 0.8f, 0.25f, 0.12f,
    1.0f, 0.5f, 0.25f, 0.12f,
    1.0f, 0.5f, 0.25f,
    1.0f, 0.5f, 0.25f,
  };
  const uint8_t* act = static_cast<const uint8_t*>(actor_obj);
  const int32_t n_anc = static_cast<int32_t>(cfg->count0);
  const int32_t n_segs = static_cast<int32_t>(cfg->segs);
  const int32_t n_rows = n_segs + 1;
  const float seg_step = (n_segs != 0) ? (cfg->total_len / static_cast<float>(n_segs)) : 0.0f;
  const int32_t w_idx = CL_Math_Imin(0xf, mode);
  const float base_w = (w_idx >= 0 && w_idx < 15) ? kModeWeights[w_idx] : 0.0f;

  for (int32_t i = 0; i < n_anc; ++i) {
    const int32_t wi = wrap_idx(i, n_anc);
    anc->rt[i].node_idx = static_cast<uint16_t>(n_rows * wi);
    uint32_t b_ptr32 = 0U;
    memcpy(&b_ptr32, act + 0x2e4U + static_cast<size_t>(defs[i].bone_idx) * 4U, 4U);
    const uint8_t* bn = cl_ptr32_decode<uint8_t>(b_ptr32);
    const float* bm = reinterpret_cast<const float*>(bn + 0xc0U);
    anc->rt[i].bone_world_mat = bm;

    if (i + 1 < n_anc) {
      (void)CL_Vec3_Dist3D(defs[i].pos, defs[i + 1].pos);
    }
    float base[4] = { defs[i].pos[0], defs[i].pos[1], defs[i].pos[2], defs[i].pos[3] };
    for (int32_t j = 0; j < n_rows; ++j) {
      const float s = (static_cast<float>(j) * 1.5f) / static_cast<float>(n_rows);
      float target[4] = {};
      CL_Vec2_ScaleKeepZW(target, base, s + 1.0f);
      CL_Fx_Vec3TransformCoordMat(target, bm, target);

      float w = base_w;
      if (mode > 8) {
        float decay = 1.0f - s;
        if (mode >= 12) {
          decay = CL_ClampFloatRange(0.0f, 1.0f, 1.5f - (s + s));
        }
        w *= decay;
      }

      if (w > 0.0f) {
        const int32_t idx = wi * n_rows + j;
        { // 0x004f2f95..0x004f30a4 address the full descriptor grid, including the final node.
          CLClothNode& nd = g->nodes[idx];
          CL_Color_LerpRgba(target, target, nd.pos, w);
          if (mode >= 5 && mode <= 8) {
            nd.pos[0] = target[0];  nd.prev[0] = target[0]; nd.vel[0] = target[0];
            nd.pos[2] = target[2];  nd.prev[2] = target[2]; nd.vel[2] = target[2];
          } else {
            CL_Color_LerpRgba(nd.pos,  target, nd.pos,  w);
            CL_Color_LerpRgba(nd.prev, target, nd.prev, w);
            CL_Color_LerpRgba(nd.vel,  target, nd.vel,  w);
          }
        }
      }
      base[1] += seg_step;
    }
  }
}

// 0x004f31b0 FUN_004f31b0 (CL_Cloth_PosePull)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Cloth_PosePull(
    void* g_v, void* anc_v, const void* cfg_v, const void* defs_v,
    const void* actor_obj, float weight, int32_t cutoff) {
  CLClothGrid* g = static_cast<CLClothGrid*>(g_v);
  CLClothAnchors* anc = static_cast<CLClothAnchors*>(anc_v);
  const CLClothGridCfg* cfg = static_cast<const CLClothGridCfg*>(cfg_v);
  const CLClothAnchorDef* defs = static_cast<const CLClothAnchorDef*>(defs_v);
  const uint8_t* act = static_cast<const uint8_t*>(actor_obj);
  const int32_t n_anc = static_cast<int32_t>(cfg->count0);
  const int32_t n_segs = static_cast<int32_t>(cfg->segs);
  const int32_t n_rows = n_segs + 1;
  const float seg_step = (n_segs != 0) ? (cfg->total_len / static_cast<float>(n_segs)) : 0.0f;
  for (int32_t i = 0; i < n_anc; ++i) {
    if (i + 1 < n_anc) {
      (void)CL_Vec3_Dist3D(defs[i].pos, defs[i + 1].pos);
    }
    const int32_t wi = wrap_idx(i, n_anc);
    anc->rt[i].node_idx = static_cast<uint16_t>(n_rows * wi);
    uint32_t b_ptr32 = 0U;
    memcpy(&b_ptr32, act + 0x2e4U + static_cast<size_t>(defs[i].bone_idx) * 4U, 4U);
    const uint8_t* bn = cl_ptr32_decode<uint8_t>(b_ptr32);
    const float* bm = reinterpret_cast<const float*>(bn + 0xc0U);
    anc->rt[i].bone_world_mat = bm;
    const int32_t max_row = CL_Math_Imin(n_rows, cutoff + 2);
    float w = weight;
    float base[4] = { defs[i].pos[0], defs[i].pos[1], defs[i].pos[2], defs[i].pos[3] };
    for (int32_t j = 0; j < max_row; ++j) {
      if (j > cutoff) w *= 0.6f;
      const float s = (static_cast<float>(j) * 1.5f) / static_cast<float>(n_rows) + 1.0f;
      float target[4]{};
      CL_Vec2_ScaleKeepZW(target, base, s);
      CL_Fx_Vec3TransformCoordMat(target, bm, target);
      const int32_t idx = wi * n_rows + j;
      CLClothNode& nd = g->nodes[idx];
      CL_Color_LerpRgba(target, target, nd.pos, w);
      CL_Color_LerpRgba(nd.pos, target, nd.pos, w);
      CL_Color_LerpRgba(nd.prev, target, nd.prev, w);
      CL_Color_LerpRgba(nd.vel, target, nd.vel, w);
      base[1] += seg_step;
    }
  }
}

// 0x004f23d0 FUN_004f23d0 (CL_Cloth_ApplyPinnedAnchors)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Cloth_ApplyPinnedAnchors(void* g_v, const void* anc_v) {
  CLClothGrid* g = static_cast<CLClothGrid*>(g_v);
  const CLClothAnchors* anc = static_cast<const CLClothAnchors*>(anc_v);
  const int32_t n = anc->cfg->count0;
  for (int32_t i = 0; i < n; ++i) {
    const float* bm = anc->rt[i].bone_world_mat;
    const uint16_t nidx = anc->rt[i].node_idx;
    CL_Fx_Vec3TransformCoordMat(g->nodes[nidx].pos, bm, anc->defs[i].pos);
    g->nodes[nidx].pinned = 1U;
  }
}

// 0x004f2440 FUN_004f2440 (CL_Cloth_AddConstraint)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Cloth_AddConstraint(void* g_v, int32_t a, int32_t b, float len_override) {
  CLClothGrid* g = static_cast<CLClothGrid*>(g_v);
  const float d = (len_override < 0.0f) ? CL_Vec3_Dist3D(g->nodes[a].pos, g->nodes[b].pos) : len_override;
  int32_t slot_a = 8;
  for (int32_t k = 0; k < 8; ++k) {
    if (g->nodes[a].nbr[k] < 0) {
      slot_a = k;
      g->nodes[a].nbr[k] = static_cast<int16_t>(b);
      g->nodes[a].rest_len[k] = d;
      if (k < 7) g->nodes[a].nbr[k + 1] = -1;
      break;
    }
  }
  int32_t slot_b = 8;
  for (int32_t k = 0; k < 8; ++k) {
    if (g->nodes[b].nbr[k] < 0) {
      slot_b = k;
      g->nodes[b].nbr[k] = static_cast<int16_t>(a);
      g->nodes[b].rest_len[k] = d;
      if (k < 7) g->nodes[b].nbr[k + 1] = -1;
      break;
    }
  }
  return (static_cast<uint32_t>(slot_b) << 16U) | (static_cast<uint32_t>(slot_a) & 0xffffU);
}

// 0x004f2550: update the rest length of existing links in both directions.
extern "C" uint32_t CL_CDECL CL_Cloth_SetConstraintLength_004f2550(
    void* g_v, int32_t a, int32_t b, float len_override) {
  CLClothGrid* g = static_cast<CLClothGrid*>(g_v);
  const float length = !(len_override >= 0.0f)
      ? CL_Vec3_Dist3D(g->nodes[a].pos, g->nodes[b].pos) : len_override;
  // 0x004f25b5/0x004f25e9 retain the low word of the input float when a link is absent.
  uint32_t input_bits;
  memcpy(&input_bits, &len_override, sizeof(input_bits));
  uint32_t slot_a = input_bits & 0xffffU;
  uint32_t slot_b = input_bits & 0xffffU;
  for (uint32_t i = 0; i < 8U; ++i) {
    if (g->nodes[a].nbr[i] == b) {
      g->nodes[a].rest_len[i] = length;
      slot_a = i;
      break;
    }
  }
  for (uint32_t i = 0; i < 8U; ++i) {
    if (g->nodes[b].nbr[i] == a) {
      g->nodes[b].rest_len[i] = length;
      slot_b = i;
      break;
    }
  }
  return (slot_b << 16U) | slot_a;
}

// 0x004f3cb0 FUN_004f3cb0 (CL_Cloth_InitCapsuleRig)
// Disassembly: 0x004f3cb0..0x004f3d33
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Cloth_InitCapsuleRig(
    void* rig_v, void* defs_v, const void* actor_obj) {
  CLClothCapsuleRig* rig = static_cast<CLClothCapsuleRig*>(rig_v);
  CLClothCapsuleDef* defs = static_cast<CLClothCapsuleDef*>(defs_v);
  rig->actor_bones = static_cast<const float*>(actor_obj);
  rig->defs = defs;
  const uint8_t* act = static_cast<const uint8_t*>(actor_obj);
  int32_t cnt = 0;
  for (;;) {
    CLClothCapsuleDef* d = &defs[cnt];
    const float* bmat = nullptr;
    if (act != nullptr) { // 0x4f3ccd: test %ebx,%ebx; je 0x4f3ce6
      uint32_t b_ptr32 = 0U;
      memcpy(&b_ptr32, act + 0x2e4U + static_cast<size_t>(static_cast<int32_t>(d->bone_idx)) * 4U, 4U);
      const uint8_t* bn = cl_ptr32_decode<uint8_t>(b_ptr32);
      bmat = reinterpret_cast<const float*>(bn + 0xc0U);
    } else {
      const uint8_t* cam = reinterpret_cast<const uint8_t*>(
          CL_GLOBAL_VAR(uintptr_t, g_ActiveCameraPtr, 0x00ad6408));
      bmat = reinterpret_cast<const float*>(cam + 0x1b0U);
    }
    rig->rt[cnt].bone_world_mat = bmat;
    CL_Mat4_Copy(rig->rt[cnt].inv_mat, bmat);
    if (d->flag == 0U) {
      d->length = CL_Vec3_Dist3D(d->v0, d->v1);
    }
    ++cnt;
    if (d->is_last != 0U) break;
  }
  rig->count = cnt;
}

// helper: D3D8 device global accessor
static inline void* get_d3d_dev() {
  return reinterpret_cast<void*>(CL_GLOBAL_VAR(uintptr_t, g_D3DDeviceGlobal, 0x00b4dbd0));
}

// 0x004f3f70 FUN_004f3f70 (CL_Cloth_CapsulePushPoint)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Cloth_CapsulePushPoint(
    float* out_pos, const float* point_pos, const float* p_a, const float* p_b,
    float radius, float cap_len) {
  float local_80[4]{};
  float local_70[4]{};
  float local_60[4]{};
  CL_Vec4_Sub(local_70, p_b, p_a);
  CL_Vec4_Scale(local_70, local_70, 1.0f / cap_len);
  CL_Vec4_Sub(local_60, point_pos, p_a);
  const float t = CL_Vec3_DotRaw(local_70, local_60);
  if (t < 0.0f) {
    memcpy(local_80, p_a, 16U);
  } else if (t <= cap_len) {
    float local_50[4]{};
    float local_40[4]{};
    CL_Vec4_Scale(local_50, local_70, t);
    CL_Vec4_Add(local_50, local_50, p_a);
    CL_Vec4_Sub(local_40, point_pos, local_50);
    const float d2 = CL_Vec3_DotRaw(local_40, local_40);
    if (radius * radius < d2) {
      return 0U;
    }
    CL_Vec3_NormalizeVec4(local_40, local_40);
    local_40[3] = 0.0f;
    CL_Vec4_Scale(local_40, local_40, radius);
    CL_Vec4_Add(out_pos, local_50, local_40);
    return 1U;
  } else {
    memcpy(local_80, p_b, 16U);
  }
  CL_Vec4_Sub(local_70, point_pos, local_80);
  const float d2 = CL_Vec3_DotRaw(local_70, local_70);
  if (radius * radius < d2) {
    return 0U;
  }
  CL_Vec3_NormalizeVec4(local_70, local_70);
  local_70[3] = 0.0f;
  CL_Vec4_Scale(local_70, local_70, radius);
  CL_Vec4_Add(out_pos, local_80, local_70);
  return 1U;
}

// 0x004f3ec0: test the midpoint for long motions before testing the current point.
extern "C" uint32_t CL_CDECL CL_Cloth_CapsuleSweep_004f3ec0(
    const float* a, const float* b, float radius, float length,
    const float* previous, const float* current, float* out) {
  // 0x004f3ed1..0x004f3ee8 compares distance with radius squared.
  if (!(radius * radius > CL_Vec3_Dist3D(previous, current))) {
    float midpoint[4];
    CL_Color_LerpRgba(midpoint, previous, current, 0.5f);
    if (CL_Cloth_CapsulePushPoint(out, midpoint, a, b, radius, length) != 0U) return 1U;
  }
  return CL_Cloth_CapsulePushPoint(out, current, a, b, radius, length);
}

// 0x004f3d40: collide unpinned grid nodes against each moving capsule.
extern "C" void CL_CDECL CL_Cloth_CollideCapsules_004f3d40(void* grid_v, void* rig_v, float blend) {
  auto* grid = static_cast<CLClothGrid*>(grid_v);
  auto* rig = static_cast<CLClothCapsuleRig*>(rig_v);
  for (int32_t c = 0; c < rig->count; ++c) {
    const CLClothCapsuleDef& def = rig->defs[c];
    CLClothCapsuleRt& rt = rig->rt[c];
    float a[4], b[4], relative[16];
    CL_Fx_Vec3TransformCoordMat(a, rt.bone_world_mat, def.v0);
    CL_Fx_Vec3TransformCoordMat(b, rt.bone_world_mat, def.v1);
    CL_Mat4_InvRigid(relative, rt.inv_mat);
    CL_Mat4_MulRevProxy(relative, rt.bone_world_mat, relative);
    for (uint16_t i = 0; i < grid->n_nodes; ++i) {
      CLClothNode& node = grid->nodes[i];
      if (node.nbr[0] < 0 || node.pinned != 0U) continue;
      float previous[4], pushed[4];
      CL_Fx_Vec3TransformCoordMat(previous, relative, node.prev);
      if (CL_Cloth_CapsuleSweep_004f3ec0(a, b, def.radius, def.length, previous, node.pos, pushed) != 0U) {
        previous[3] = pushed[3];
        CL_Color_LerpRgba(node.pos, previous, pushed, blend);
      }
    }
    CL_Mat4_Copy(rt.inv_mat, rt.bone_world_mat);
  }
}

// 0x00433ec0 FUN_00433ec0 (CL_Cloth_Init)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Cloth_Init(void* actor_obj) {
  // 0x00433ede -> 0x004f2300 (grid init), 0x00433efd -> 0x004f2620 (anchor/node builder)
  memset(g_ClothNodes, 0, sizeof(g_ClothNodes));
  memset(g_ClothUVs, 0, sizeof(g_ClothUVs));
  g_ClothGrid.n_nodes = 0U;
  g_ClothGrid.n_iters = 4U;
  g_ClothGrid.width_scale = 2.8f;
  g_ClothGrid.nodes = g_ClothNodes;
  g_ClothGrid.uvs = g_ClothUVs;
  g_ClothGrid.aux = nullptr;
  for (int i = 0; i < 140; ++i) {
    for (int k = 0; k < 8; ++k) g_ClothNodes[i].nbr[k] = -1;
  }

  g_ClothAnchors.cfg = &kClothCfg;
  g_ClothAnchors.defs = kClothAnchorDefs;

  const uint8_t* act = static_cast<const uint8_t*>(actor_obj);
  float arc_len = 0.0f;
  float anchor_world[13][4]{};
  for (int32_t i = 0; i < kClothCfg.count0; ++i) {
    if (i > 0) arc_len += CL_Vec3_Dist3D(kClothAnchorDefs[i - 1].pos, kClothAnchorDefs[i].pos);
    const float* bm = nullptr;
    if (act) {
      uint32_t b_ptr32 = 0U;
      memcpy(&b_ptr32, act + 0x2e4U + static_cast<size_t>(kClothAnchorDefs[i].bone_idx) * 4U, 4U);
      const uint8_t* bn = cl_ptr32_decode<uint8_t>(b_ptr32);
      if (bn) bm = reinterpret_cast<const float*>(bn + 0xc0U);
    }
    g_ClothAnchors.rt[i].bone_world_mat = bm;
    g_ClothAnchors.rt[i].node_idx = static_cast<uint16_t>((kClothCfg.segs + 1) * i);
    if (bm) {
      CL_Fx_Vec3TransformCoordMat(anchor_world[i], bm, kClothAnchorDefs[i].pos);
    } else {
      vec4_copy(anchor_world[i], kClothAnchorDefs[i].pos);
    }
  }

  const float seg_len = kClothCfg.total_len / static_cast<float>(kClothCfg.segs);
  const float horiz_step = (kClothCfg.total_w - 1.0f) * arc_len / static_cast<float>(kClothCfg.segs - 1) / static_cast<float>(kClothCfg.count0);
  const float v_step = (kClothCfg.v_end - kClothAnchorDefs[0].v) / static_cast<float>(kClothCfg.segs);
  const float u_step = (kClothCfg.u_end >= kClothCfg.v_end)
      ? ((kClothCfg.u_end - kClothAnchorDefs[0].u) / static_cast<float>(kClothCfg.segs))
      : 0.0f;

  int32_t max_idx = -1;
  for (int32_t i = 0; i < kClothCfg.count0; ++i) {
    const int32_t im1 = wrap_idx(i - 1, kClothCfg.count0);
    const int32_t ip1 = wrap_idx(i + 1, kClothCfg.count0);
    const float w_l = (i > 0 || kClothCfg.wrap_flag == 1U) ? CL_Vec3_Dist3D(kClothAnchorDefs[im1].pos, kClothAnchorDefs[i].pos) : 0.0f;
    const float w_r = (i < kClothCfg.count0 - 1 || kClothCfg.wrap_flag == 1U) ? CL_Vec3_Dist3D(kClothAnchorDefs[ip1].pos, kClothAnchorDefs[i].pos) : 0.0f;

    float cur_pos[4] = { anchor_world[i][0], anchor_world[i][1], anchor_world[i][2], anchor_world[i][3] };
    for (int32_t j = 0; j <= kClothCfg.segs; ++j) {
      const int32_t idx = i * (kClothCfg.segs + 1) + j;
      if (idx > max_idx) max_idx = idx;
      CLClothNode& nd = g_ClothNodes[idx];
      vec4_copy(nd.pos, cur_pos);
      vec4_copy(nd.prev, cur_pos);
      vec4_copy(nd.vel, cur_pos);
      cur_pos[1] += seg_len;

      int32_t nb = 0;
      if (j > 0) {
        nd.nbr[nb] = static_cast<int16_t>(i * (kClothCfg.segs + 1) + (j - 1));
        nd.rest_len[nb++] = seg_len;
      }
      if (j < kClothCfg.segs - 1) {
        nd.nbr[nb] = static_cast<int16_t>(i * (kClothCfg.segs + 1) + (j + 1));
        nd.rest_len[nb++] = seg_len;
      }
      if (j != 0) {
        if (i > 0 || kClothCfg.wrap_flag == 1U) {
          nd.nbr[nb] = static_cast<int16_t>(im1 * (kClothCfg.segs + 1) + j);
          nd.rest_len[nb++] = w_l + static_cast<float>(j) * horiz_step;
        }
        if (i < kClothCfg.count0 - 1 || kClothCfg.wrap_flag == 1U) {
          nd.nbr[nb] = static_cast<int16_t>(ip1 * (kClothCfg.segs + 1) + j);
          nd.rest_len[nb++] = w_r + static_cast<float>(j) * horiz_step;
        }
      }
      nd.nbr[nb] = -1;

      CLClothUVNode& uv = g_ClothUVs[idx];
      uv.u = kClothAnchorDefs[i].u + static_cast<float>(j) * u_step;
      uv.v = kClothAnchorDefs[i].v + static_cast<float>(j) * v_step;
      uv.w1 = 1.0f;
      uv.pad0 = 0U;

      int32_t pairs[4] = {uv.nbr0_a, uv.nbr0_b, uv.nbr1_a, uv.nbr1_b};
      CL_Cloth_SelectNormalPairs_004f2620(kClothCfg.count0, kClothCfg.segs, i, j, pairs);
      uv.nbr0_a = pairs[0]; uv.nbr0_b = pairs[1];
      uv.nbr1_a = pairs[2]; uv.nbr1_b = pairs[3];
    }
  }
  g_ClothGrid.n_nodes = static_cast<uint16_t>(max_idx + 1);

  (void)CL_Cloth_AddConstraint(&g_ClothGrid, 0x2d, 0x40, 1.67f); // 0x004f2550
  (void)CL_Cloth_AddConstraint(&g_ClothGrid, 0x3f, 0x2e, 1.67f); // 0x004f2550

  CL_Cloth_InitCapsuleRig(&g_ClothCapRig0, kClothCapsules0, actor_obj);
  CL_Cloth_InitCapsuleRig(&g_ClothCapRig1, kClothCapsules1, actor_obj);
  CL_Cloth_InitCapsuleRig(&g_ClothCapRig2, kClothCapsules0, actor_obj);
  CL_GLOBAL_VAR(uint32_t, g_Unk0067d880, 0x0067d880) =
      (CL_GLOBAL_VAR(uint32_t, g_Unk0067d880, 0x0067d880) & 0xffff0000U) | 1U;
}

// 0x00434270 FUN_00434270 (CL_Cloth_InitArcia_00434270)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Cloth_InitArcia_00434270(void* actor_obj) {
  memset(g_ClothNodes, 0, sizeof(g_ClothNodes));
  memset(g_ClothUVs, 0, sizeof(g_ClothUVs));
  g_ClothGrid.n_nodes = 0U;
  g_ClothGrid.n_iters = 4U;
  g_ClothGrid.width_scale = 2.0f;
  g_ClothGrid.nodes = g_ClothNodes;
  g_ClothGrid.uvs = g_ClothUVs;
  g_ClothGrid.aux = nullptr;
  for (int i = 0; i < 140; ++i) {
    for (int k = 0; k < 8; ++k) g_ClothNodes[i].nbr[k] = -1;
  }
  CL_Cloth_BuildGrid_004f2620(&g_ClothGrid, &g_ClothAnchors, &kArciaClothCfg, kArciaAnchorDefs, actor_obj);
  --g_ClothGrid.n_nodes; // 0x004342b2
  // 0x004342b9..0x0043432c: update existing links with the exact immediate float bits.
  (void)CL_Cloth_SetConstraintLength_004f2550(&g_ClothGrid, 0x0c, 0x1d, 0x1.333332p-1f);
  (void)CL_Cloth_SetConstraintLength_004f2550(&g_ClothGrid, 0x1d, 0x0c, 0x1.333332p-1f);
  (void)CL_Cloth_SetConstraintLength_004f2550(&g_ClothGrid, 0x2e, 0x1d, 0x1.333332p-1f);
  (void)CL_Cloth_SetConstraintLength_004f2550(&g_ClothGrid, 0x1d, 0x2e, 0x1.333332p-1f);
  (void)CL_Cloth_SetConstraintLength_004f2550(&g_ClothGrid, 0x0c, 0x2e, 0x1.ccccccp-1f);
  (void)CL_Cloth_SetConstraintLength_004f2550(&g_ClothGrid, 0x2e, 0x0c, 0x1.ccccccp-1f);
  CL_Cloth_InitCapsuleRig(&g_ClothCapRig0, kArciaCapsules, actor_obj);
  CL_GLOBAL_VAR(uint32_t, g_Unk0067d9b4, 0x0067d9b4) =
      (CL_GLOBAL_VAR(uint32_t, g_Unk0067d9b4, 0x0067d9b4) & 0xffff0000U) | 1U;
}

// 0x00434380: Arcia cloth simulation, including its reset countdown.
extern "C" void CL_CDECL CL_Cloth_StepArcia_00434380(void* actor_obj) {
  uint32_t& reset_word = CL_GLOBAL_VAR(uint32_t, g_Unk0067d9b4, 0x0067d9b4);
  uint16_t reset = static_cast<uint16_t>(reset_word);
  if (reset != 0U) {
    --reset;
    reset_word = (reset_word & 0xffff0000U) | reset;
    if (reset == 0U)
      CL_Cloth_SnapToPose(&g_ClothGrid, &g_ClothAnchors, &kArciaClothCfg, kArciaAnchorDefs, actor_obj, 1);
  }
  CL_Cloth_ApplyPinnedAnchors(&g_ClothGrid, &g_ClothAnchors);
  const uint8_t* actor = static_cast<const uint8_t*>(actor_obj);
  const uint8_t state = actor[0x1df7U];
  // 0x004343cc..0x00434428 selects the exact immediate damping bits.
  const float accel[4] = {0.0f, 0x1.0624dep-6f, 0.0f,
      (state == 0U || state == 5U) ? 0x1.c28f5cp-1f : 0x1.f0a3d8p-1f};
  CL_Cloth_VerletStep(&g_ClothGrid, accel);
  CL_Cloth_SolveConstraints(&g_ClothGrid);
  CL_Cloth_SmoothVel(&g_ClothGrid, 0.4f);
  float floor_y;
  memcpy(&floor_y, actor + 0x240U, sizeof(floor_y));
  CL_Cloth_FloorClamp(&g_ClothGrid, floor_y - 0x1.999998p-1f); // 0x0043444f..0x00434466
  CL_Cloth_CollideCapsules_004f3d40(&g_ClothGrid, &g_ClothCapRig0, 0.0f);
}

// 0x00433190 FUN_00433190 (CL_Cloth_Step)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Cloth_Step(void* actor_obj) {
  if (CL_GLOBAL_VAR(uint32_t, g_GameUpdatePhase, 0x00acad58) != 0U) return;
  if (reinterpret_cast<const uint8_t*>(
          CL_GLOBAL_PTR(uint32_t, g_MenuSlotData, 0x00ad2a38))[0x39b4U] != 0U) return;

  if (actor_obj) {
    const uint8_t* act = static_cast<const uint8_t*>(actor_obj);
    for (int32_t i = 0; i < kClothCfg.count0; ++i) {
      uint32_t b_ptr32 = 0U;
      memcpy(&b_ptr32, act + 0x2e4U + static_cast<size_t>(kClothAnchorDefs[i].bone_idx) * 4U, 4U);
      const uint8_t* bn = cl_ptr32_decode<uint8_t>(b_ptr32);
      g_ClothAnchors.rt[i].bone_world_mat = bn ? reinterpret_cast<const float*>(bn + 0xc0U) : nullptr;
    }
    for (int32_t ci = 0; ci < g_ClothCapRig0.count; ++ci) {
      uint32_t b_ptr32 = 0U;
      memcpy(&b_ptr32, act + 0x2e4U + static_cast<size_t>(g_ClothCapRig0.defs[ci].bone_idx) * 4U, 4U);
      const uint8_t* bn = cl_ptr32_decode<uint8_t>(b_ptr32);
      g_ClothCapRig0.rt[ci].bone_world_mat = bn ? reinterpret_cast<const float*>(bn + 0xc0U) : nullptr;
    }
  }

  CL_Cloth_ApplyPinnedAnchors(&g_ClothGrid, &g_ClothAnchors);

  static const float kVerletAccelDamp[4] = { 0.0f, 0.076f, 0.0f, 0.8f };
  CL_Cloth_VerletStep(&g_ClothGrid, kVerletAccelDamp);
  CL_Cloth_SolveConstraints(&g_ClothGrid);
  CL_Cloth_SmoothVel(&g_ClothGrid, 0.4f);

  uint32_t& rst_u32 = CL_GLOBAL_VAR(uint32_t, g_Unk0067d880, 0x0067d880);
  uint16_t rst = static_cast<uint16_t>(rst_u32 & 0xffffU);
  if (rst != 0U) {
    --rst;
    rst_u32 = (rst_u32 & 0xffff0000U) | rst;
    if (rst == 0U) {
      CL_Cloth_SnapToPose(&g_ClothGrid, &g_ClothAnchors, &kClothCfg, kClothAnchorDefs, actor_obj, 1);
    }
  }
  CL_GLOBAL_VAR(uint16_t, g_Unk00678b6c, 0x00678b6c) += 1U;
  int16_t& slide_tmr = CL_GLOBAL_VAR(int16_t, g_Unk00678a70, 0x00678a70);
  float& slide_fric = CL_GLOBAL_VAR(float, g_Unk00679f98, 0x00679f98);
  uint32_t& prev_clip = CL_GLOBAL_VAR(uint32_t, g_ClothPrevClip_00678a6c, 0x00678a6c);
  if (slide_tmr == 0) {
    slide_fric = 0.0f;
  } else {
    --slide_tmr;
  }

  if (actor_obj) {
    const uint8_t* act = static_cast<const uint8_t*>(actor_obj);
    uint16_t clip_id = 0U, clip_frm = 0U;
    memcpy(&clip_id, act + 0x6a4U, 2U);
    memcpy(&clip_frm, act + 0x6a8U, 2U);

    if (prev_clip != clip_id) {
      slide_tmr = 0;
      slide_fric = 0.0f;
    }

    if ((clip_id == 0x0000U && prev_clip != 0x021aU) ||
        clip_id == 0x0114U || clip_id == 0x002aU || clip_id == 0x021cU) {
      CL_Cloth_PosePull(&g_ClothGrid, &g_ClothAnchors, &kClothCfg, kClothAnchorDefs, actor_obj, 0.4f, 4);
    }
    if ((clip_id == 0x011aU || clip_id == 0x0110U) && clip_frm > 0x19U) {
      CL_Cloth_PosePull(&g_ClothGrid, &g_ClothAnchors, &kClothCfg, kClothAnchorDefs, actor_obj, 0.5f, 3);
    }
    if ((clip_id == 0x0100U || clip_id == 0x0102U || clip_id == 0x010cU) && clip_frm < 9U) {
      const float w = static_cast<float>(9U - clip_frm) * 0.11111111f;
      CL_Cloth_PosePull(&g_ClothGrid, &g_ClothAnchors, &kClothCfg, kClothAnchorDefs, actor_obj, w, 5);
      slide_tmr = 0x0c;
      slide_fric = 1.0f;
    }
    if (clip_id == 0x001eU || clip_id == 0x0020U || clip_id == 0x001aU) {
      CL_Cloth_PosePull(&g_ClothGrid, &g_ClothAnchors, &kClothCfg, kClothAnchorDefs, actor_obj, 1.0f, 2);
    }
    if (clip_id == 0x001cU) {
      if (clip_frm > 1U && clip_frm < 0x1aU) {
        CL_Cloth_PosePull(&g_ClothGrid, &g_ClothAnchors, &kClothCfg, kClothAnchorDefs, actor_obj, 0.7f, 1);
        slide_tmr = 2;
        slide_fric = 0.95f;
      } else if (clip_frm > 0x26U) {
        CL_Cloth_PosePull(&g_ClothGrid, &g_ClothAnchors, &kClothCfg, kClothAnchorDefs, actor_obj, 0.5f, 4);
      }
    }
    if (clip_id == 0x023eU) {
      slide_tmr = 2;
      slide_fric = 0.9f;
      CL_Cloth_PosePull(&g_ClothGrid, &g_ClothAnchors, &kClothCfg, kClothAnchorDefs, actor_obj, 0.7f, (clip_frm < 0x22U) ? 3 : 6);
    }
    if (clip_id == 0x0018U && clip_frm > 0x1cU) {
      CL_Cloth_PosePull(&g_ClothGrid, &g_ClothAnchors, &kClothCfg, kClothAnchorDefs, actor_obj, 0.6f, 4);
    }

    const float* cur_p  = reinterpret_cast<const float*>(act + 0x750U);
    const float* prev_p = reinterpret_cast<const float*>(act + 0x224U);
    float dlt[4] = { cur_p[0] - prev_p[0], cur_p[1] - prev_p[1], cur_p[2] - prev_p[2], 0.0f };
    const float step_d = sqrtf(dlt[0] * dlt[0] + dlt[1] * dlt[1] + dlt[2] * dlt[2]);
    if (step_d > 2.0f) {
      const float ex = step_d - 2.0f;
      const float sh[4] = { dlt[0] / step_d * ex, dlt[1] / step_d * ex, dlt[2] / step_d * ex, 0.0f };
      CL_Cloth_ShiftUnpinned(&g_ClothGrid, sh);
    }
    if (step_d >= 0.05f && clip_id == 0x0014U) {
      float yaw = 0.0f;
      memcpy(&yaw, act + 0x744U, 4U);
      float da = atan2f(-dlt[0], -dlt[2]) - yaw;
      if (da > 3.1415927f) da -= 6.2831855f;
      if (da < -3.1415927f) da += 6.2831855f;
      if (fabsf(da) > 0.6981317f) {
        dlt[1] = 0.0f;
        CL_Cloth_ShiftUnpinned(&g_ClothGrid, dlt);
      }
    }
    if (clip_id == 0x0018U && clip_frm == 0U && prev_clip != 0x0238U) {
      CL_Cloth_DampPrevXZ(&g_ClothGrid);
    }
    auto call_step_rings = [&](float blend, int32_t max_ring) {
      uint8_t plist32[0x10]{};
      const uint32_t nodes_h = cl_ptr32_encode(g_ClothGrid.nodes);
      memcpy(plist32 + 0x08U, &nodes_h, 4U);
      uint8_t ring_buf[0x10 + 13 * 0x14]{};
      CL_Cloth_StepRings(plist32, ring_buf, reinterpret_cast<const int8_t*>(&kClothCfg),
                         reinterpret_cast<const float*>(kClothAnchorDefs), actor_obj, blend, max_ring);
    };
    if (clip_id == 0x020eU && clip_frm == 0x15U) {
      call_step_rings(1.0f, 0x20);
    }
    if (clip_id == 0x020aU && clip_frm < 0x12U) {
      CL_Cloth_PosePull(&g_ClothGrid, &g_ClothAnchors, &kClothCfg, kClothAnchorDefs, actor_obj, 0.5f, 4);
      slide_tmr = 0;
      slide_fric = 1.0f;
    }
    if (clip_id == 0x0218U) {
      if (clip_frm < 0x2cU) {
        slide_tmr = 0;
        slide_fric = 0.8f;
      } else {
        call_step_rings(0.2f, 4);
      }
    }
    if (clip_id == 0x0248U && clip_frm > 1U) {
      if (clip_frm < 0x1aU) {
        call_step_rings(0.7f, 1);
      } else {
        slide_tmr = 0;
        slide_fric = 0.95f;
        if (clip_frm > 0x26U) {
          CL_Cloth_PosePull(&g_ClothGrid, &g_ClothAnchors, &kClothCfg, kClothAnchorDefs, actor_obj, 0.5f, 4);
        }
      }
    }
    if (clip_id == 0x023aU) {
      slide_tmr = 0;
      slide_fric = 0.5f;
    }
    if ((clip_id == 0x0236U || clip_id == 0x0206U) && clip_frm > 0x1eU) {
      CL_Cloth_PosePull(&g_ClothGrid, &g_ClothAnchors, &kClothCfg, kClothAnchorDefs, actor_obj, 0.6f, 0);
      slide_tmr = 0;
      slide_fric = 0.5f;
    }

    prev_clip = clip_id;

    const float floor_y = *reinterpret_cast<const float*>(act + 0x240U) - 0.8f;
    CL_Cloth_FloorClamp(&g_ClothGrid, floor_y);
  }

  for (int32_t ci = 0; ci < g_ClothCapRig0.count; ++ci) {
    const float* bm = g_ClothCapRig0.rt[ci].bone_world_mat;
    const CLClothCapsuleDef& def = g_ClothCapRig0.defs[ci];
    float w0[4]{}, w1[4]{};
    CL_Vec3_TransformCoordMatFirst(w0, bm, def.v0);
    CL_Vec3_TransformCoordMatFirst(w1, bm, def.v1);
    float inv_m[16]{};
    CL_Mat4_InvRigid(inv_m, g_ClothCapRig0.rt[ci].inv_mat);

    for (uint16_t i = 0; i < g_ClothGrid.n_nodes; ++i) {
      CLClothNode& nd = g_ClothGrid.nodes[i];
      if (nd.nbr[0] < 0 || nd.pinned != 0U) continue;
      float lp[4]{}, wp[4]{}, push[4]{};
      CL_Vec3_TransformCoordMatFirst(lp, inv_m, nd.prev);
      CL_Vec3_TransformCoordMatFirst(wp, bm, lp);
      bool pushed = false;
      if (vec3_dist(wp, nd.pos) >= def.radius) {
        float mid[4] = {
          (wp[0] + nd.pos[0]) * 0.5f, (wp[1] + nd.pos[1]) * 0.5f, (wp[2] + nd.pos[2]) * 0.5f, 1.0f
        };
        if (CL_Cloth_CapsulePushPoint(push, mid, w0, w1, def.radius, def.length) != 0U) {
          push[3] = 1.0f;
          vec3_lerp(nd.pos, wp, push, slide_fric);
          pushed = true;
        }
      }
      if (!pushed && CL_Cloth_CapsulePushPoint(push, nd.pos, w0, w1, def.radius, def.length) != 0U) { // 0x4f3e38: test %eax,%eax; je 0x4f3e64
        push[3] = 1.0f;
        vec3_lerp(nd.pos, wp, push, slide_fric);
      }
    }
    memcpy(g_ClothCapRig0.rt[ci].inv_mat, bm, 64U);
  }
}

// 0x004f4cb0 FUN_004f4cb0 (CL_Cloth_ComputeNormals)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Cloth_ComputeNormals(const void* g_v, const void* anc_v, float* out_normals) {
  const CLClothGrid* g = static_cast<const CLClothGrid*>(g_v);
  const CLClothAnchors* anc = static_cast<const CLClothAnchors*>(anc_v);
  const int32_t n_anc = anc->cfg->count0;
  for (int32_t i = 0; i < n_anc; ++i) {
    const float* bm = anc->rt[i].bone_world_mat;
    const uint16_t nidx = anc->rt[i].node_idx;
    if (bm) CL_Fx_Vec3TransformCoordMat(&out_normals[nidx * 4], bm, anc->defs[i].nrm);
    else    vec4_copy(&out_normals[nidx * 4], anc->defs[i].nrm);
  }
  for (uint16_t i = 0U; i < g->n_nodes; ++i) {
    const CLClothNode& nd = g->nodes[i];
    if (nd.nbr[0] < 0 || nd.pinned != 0U) continue;
    const CLClothUVNode& uv = g->uvs[i];
    float n0[4]{}, n1[4]{}, avg[4]{};
    CL_Cloth_TriNormal(n0, nd.pos, g->nodes[uv.nbr0_a].pos, g->nodes[uv.nbr0_b].pos);
    CL_Cloth_TriNormal(n1, nd.pos, g->nodes[uv.nbr1_a].pos, g->nodes[uv.nbr1_b].pos);
    CL_Vec4_Add(avg, n0, n1);
    CL_Vec4_Scale(&out_normals[i * 4], avg, 0.5f);
  }
}

// 0x00433f70 FUN_00433f70 (CL_Cloth_RenderShadow_00433f70)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Cloth_RenderShadow_00433f70(void* unused, const void* shadow_ctx) {
  (void)unused;
  float normals[140 * 4]{};
  CL_Cloth_ComputeNormals(&g_ClothGrid, &g_ClothAnchors, normals);
  uint8_t mesh32[0x10]{};
  const uint32_t nodes_h = cl_ptr32_encode(g_ClothGrid.nodes);
  const uint32_t uvs_h = cl_ptr32_encode(g_ClothGrid.uvs);
  memcpy(mesh32 + 0x08U, &nodes_h, 4U);
  memcpy(mesh32 + 0x0cU, &uvs_h, 4U);
  const uint32_t desc_box = cl_ptr32_encode(const_cast<CLClothGridCfg*>(g_ClothAnchors.cfg));
  (void)CL_Cloth_DrawShadowDepthStrips(mesh32, &desc_box, normals, 0x27cU, 0x16U, 0U, shadow_ctx);
}

// 0x00434490 FUN_00434490 (CL_Cloth_RenderShadowArcia_00434490)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Cloth_RenderShadowArcia_00434490(void* unused, const void* shadow_ctx) {
  (void)unused;
  float normals[140 * 4]{};
  CL_Cloth_ComputeNormals(&g_ClothGrid, &g_ClothAnchors, normals);
  uint8_t mesh32[0x10]{};
  const uint32_t nodes_h = cl_ptr32_encode(g_ClothGrid.nodes);
  const uint32_t uvs_h = cl_ptr32_encode(g_ClothGrid.uvs);
  memcpy(mesh32 + 0x08U, &nodes_h, 4U);
  memcpy(mesh32 + 0x0cU, &uvs_h, 4U);
  const uint32_t desc_box = cl_ptr32_encode(const_cast<CLClothGridCfg*>(g_ClothAnchors.cfg));
  (void)CL_Cloth_DrawShadowDepthStrips(mesh32, &desc_box, normals, 0x27cU, 0x16U, 0U, shadow_ctx);
}

// 0x00434640: draw Arcia's cloth with a temporary interpolated seam vertex.
extern "C" void CL_CDECL CL_Cloth_RenderArcia_00434640(void* actor_v, int32_t pass_mode) {
  auto* actor = static_cast<uint8_t*>(actor_v);
  float saved[4];
  vec4_copy(saved, g_ClothNodes[50].pos);
  CL_Color_LerpRgba(g_ClothNodes[50].pos, g_ClothNodes[49].pos, g_ClothNodes[48].pos, 2.0f);
  float normals[140 * 4]{};
  CL_Cloth_ComputeNormals(&g_ClothGrid, &g_ClothAnchors, normals);
  float world[16];
  CL_Mat4_Identity(world);
  uintptr_t& cmd = CL_GLOBAL_VAR(uintptr_t, g_RenderCmdPtr, 0x007b4180);
  int32_t n = CL_Gs_WriteReg(0x48U, 0, 0x5004dU, 0U, cmd + 0x10U);
  n += CL_Gs_WriteReg(0x1aU, 0, 1U, 0U, cmd + static_cast<uintptr_t>(n + 1) * 0x10U);
  CL_NoOp_00405ba0();
  cmd += static_cast<uintptr_t>(n + 2) * 0x10U;
  int32_t s = static_cast<int32_t>(CL_Fx_SetupSceneTransformAndLights004866a0(
      world, CL_GLOBAL_VAR(uint32_t, g_ActiveCameraPtr, 0x00ad6408), actor + 0x1ae0U, 0x80U));
  s += static_cast<int32_t>(CL_Gs_BuildVifPrimHeader(reinterpret_cast<uint32_t*>(cmd + static_cast<uintptr_t>(s) * 0x10U), 0U));
  uint8_t mesh32[0x10]{};
  const uint32_t nodes_h = cl_ptr32_encode(g_ClothGrid.nodes);
  const uint32_t uvs_h = cl_ptr32_encode(g_ClothGrid.uvs);
  memcpy(mesh32 + 8, &nodes_h, 4U);
  memcpy(mesh32 + 12, &uvs_h, 4U);
  const uint32_t desc_box = cl_ptr32_encode(const_cast<CLClothGridCfg*>(g_ClothAnchors.cfg));
  s += CL_Cloth_DrawLitStripsDispatch(mesh32, &desc_box, normals, 0x23cU);
  (void)CL_Pad_SetVibration(static_cast<int32_t>(cmd), s, -1, pass_mode, 0);
  cmd += static_cast<uintptr_t>(s) * 0x10U;
  const int32_t end = CL_Gs_WriteReg(0x1aU, 0, 0U, 0U, cmd + 0x10U);
  CL_NoOp_00405ba0();
  cmd += static_cast<uintptr_t>(end + 2) * 0x10U;
  vec4_copy(g_ClothNodes[50].pos, saved);
}

// 0x00432e40 FUN_00432e40 (CL_Player_DrawWeaponAura_00432e40)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Player_DrawWeaponAura_00432e40(
    void* actor_v, int32_t bone_idx, int32_t slot_idx, int32_t mat_idx, int32_t pass_mode) {
  if (CL_GLOBAL_VAR(uint32_t, g_StageEnvAlphaMode, 0x005d636c) == 0U) return;
  uint8_t* act = reinterpret_cast<uint8_t*>(actor_v);
  if ((act[0x903U] & 0xfeU) == 0U) return;

  CL_Gs_CacheReg(2U, pass_mode);
  const uintptr_t cmd = CL_GLOBAL_VAR(uintptr_t, g_RenderCmdPtr, 0x007b4180);
  uint32_t bn_h = 0U;
  memcpy(&bn_h, act + 0x2e4U + static_cast<size_t>(bone_idx) * 4U, 4U);
  const uint8_t* bn = cl_ptr32_decode<const uint8_t>(bn_h);
  int32_t s = static_cast<int32_t>(CL_Fx_SetupSceneTransformAndLights004866a0(
      reinterpret_cast<const float*>(bn + 0xc0U),
      CL_GLOBAL_VAR(uint32_t, g_ActiveCameraPtr, 0x00ad6408),
      CL_GLOBAL_PTR(uint8_t, g_FxRig_00937ca8, 0x00937ca8),
      0x80U));
  s += static_cast<int32_t>(CL_Gs_BuildVifPrimHeader(
      reinterpret_cast<uint32_t*>(cmd + static_cast<uintptr_t>(s) * 0x10U), 0U));
  const int32_t hdr_idx = s;
  s += 1;
  s += CL_Gs_WriteReg(0x1aU, 0, 0U, 0U, cmd + static_cast<uintptr_t>(s) * 0x10U);
  s += CL_Gs_WriteReg(0x1bU, 0, 0x7cU, 0U, cmd + static_cast<uintptr_t>(s) * 0x10U);
  s += CL_Gs_WriteReg(0x47U, 0, 0x51000U, 0U, cmd + static_cast<uintptr_t>(s) * 0x10U);
  s += CL_Gs_WriteReg(0x42U, 0, 0x64U, static_cast<uint32_t>(act[0x903U] >> 1), cmd + static_cast<uintptr_t>(s) * 0x10U);
  s += CL_Gs_WriteReg(0x06U, 0, 0xdd30b900U, 0x20072801U, cmd + static_cast<uintptr_t>(s) * 0x10U);
  s += static_cast<int32_t>(CL_Unk00484dc0(
      reinterpret_cast<uint32_t*>(cmd + static_cast<uintptr_t>(s) * 0x10U)));
  uint32_t* hdr = reinterpret_cast<uint32_t*>(cmd + static_cast<uintptr_t>(hdr_idx) * 0x10U);
  hdr[0] = 0U;
  hdr[1] = 0x06000001U;
  hdr[2] = 0x13000000U;
  hdr[3] = static_cast<uint32_t>((s - hdr_idx) - 1) | 0x51000000U;
  if (s != 0) {
    (void)CL_Pad_SetVibration(0, s, -1, pass_mode, 0);
  }
  CL_GLOBAL_VAR(uintptr_t, g_RenderCmdPtr, 0x007b4180) += static_cast<uintptr_t>(s + 2) * 0x10U;

  int16_t char_id = 0;
  memcpy(&char_id, act + 0x1ceU, 2U);
  const uint32_t entry_h = CL_Cpc_LoadSlotGetEntry400(char_id, slot_idx);
  if (entry_h == 0U) return; // 0x432fc3: test %eax,%eax; je 0x432fe5
  const uint8_t* entry = cl_ptr32_decode<const uint8_t>(entry_h);
  uint32_t mat_arr_h = 0U;
  memcpy(&mat_arr_h, entry + 0x108U, 4U);
  const uint32_t* mat_arr = cl_ptr32_decode<const uint32_t>(mat_arr_h);
  CL_Scene_RenderLitPass004863a0(cl_ptr32_decode<void>(mat_arr[mat_idx]));
}

// 0x00434040 FUN_00434040 (CL_Cloth_EmitEndPkt_00434040)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_Cloth_EmitEndPkt_00434040(uintptr_t pkt_addr) {
  int32_t n = static_cast<int32_t>(CL_D3D_PrepareAdditiveRenderState());
  n += CL_Gs_WriteReg(0x1aU, 0, 1U, 0U, pkt_addr + static_cast<uintptr_t>(n) * 0x10U);
  return n;
}

// 0x004344f0: Arcia's stage/pass-dependent cloth hook.
extern "C" void CL_CDECL CL_Cloth_HookArcia_004344f0(void* actor_v, int32_t pass_mode, int32_t stage) {
  auto* actor = static_cast<uint8_t*>(actor_v);
  const uint32_t lod = actor[0x90dU];
  uint32_t handle;
  memcpy(&handle, actor + 0x1f88U + lod * 4U, 4U);
  const uint8_t* templ = cl_ptr32_decode<const uint8_t>(handle);
  memcpy(&handle, templ + 0x38U, 4U);
  const uint32_t* textures = cl_ptr32_decode<const uint32_t>(handle);
  CL_D3D_SetActiveTexture(reinterpret_cast<uintptr_t>(cl_ptr32_decode<void>(textures[0])));
  typedef int32_t (CL_STDCALL *SetState)(void*, uint32_t, uint32_t);
  typedef int32_t (CL_STDCALL *SetMaterial)(void*, const void*);
  void* dev = get_d3d_dev();
  void** vt = *reinterpret_cast<void***>(dev);
  reinterpret_cast<SetState>(vt[50])(dev, 0x89U, 1U);
  reinterpret_cast<SetState>(vt[50])(dev, 0x8dU, 0U);
  reinterpret_cast<SetState>(vt[50])(dev, 0x16U, 1U);
  memcpy(&handle, actor + 0x2008U + lod * 4U, 4U);
  uint8_t* model = cl_ptr32_decode<uint8_t>(handle);
  memcpy(&handle, model + 0x130U, 4U);
  reinterpret_cast<SetMaterial>(vt[42])(dev, cl_ptr32_decode<const void>(handle));
  CL_Unk004f4190(model);
  uint16_t flags;
  memcpy(&flags, actor + 0x1e46U, 2U);
  if (stage == 0) {
    if (pass_mode != 2) {
      flags &= 0xf7ffU;
      memcpy(actor + 0x1e46U, &flags, 2U);
      return;
    }
    flags |= 0x0800U;
    memcpy(actor + 0x1e46U, &flags, 2U);
    CL_Actor_LogIds(actor, 1U);
    CL_Gs_InvalidateRegCache();
    CL_Gs_CacheReg(0U, 1);
    pass_mode = 1;
  } else if ((flags & 0x0800U) != 0U) {
    flags &= 0xf7ffU;
    memcpy(actor + 0x1e46U, &flags, 2U);
    return;
  }
  const uint8_t* menu = reinterpret_cast<const uint8_t*>(CL_GLOBAL_PTR(uint32_t, g_MenuSlotData, 0x00ad2a38));
  if (menu[0x00ad63ecU - 0x00ad2a38U] == 0U) CL_Cloth_StepArcia_00434380(actor);
  CL_Cloth_RenderArcia_00434640(actor, pass_mode);
  uintptr_t& cmd = CL_GLOBAL_VAR(uintptr_t, g_RenderCmdPtr, 0x007b4180);
  const int32_t n = CL_Cloth_EmitEndPkt_00434040(cmd + 0x10U);
  if (n != 0) CL_NoOp_00405ba0();
  cmd += static_cast<uintptr_t>(n + 2) * 0x10U;
}

// 0x00434070 FUN_00434070 (CL_Cloth_RenderSiegCoat_00434070)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Cloth_RenderSiegCoat_00434070(void* actor_v, int32_t pass_mode) {
  uint8_t* act = reinterpret_cast<uint8_t*>(actor_v);
  const uint32_t lod = static_cast<uint32_t>(act[0x90dU]);
  if (CL_GLOBAL_VAR(uint32_t, g_GameUpdatePhase, 0x00acad58) != 1U) return;

  CL_D3D_SetStateFlag(0x1fU, 0);
  uint32_t tmpl_h = 0U;
  memcpy(&tmpl_h, act + 0x1f88U + lod * 4U, 4U);
  const uint8_t* tmpl = cl_ptr32_decode<const uint8_t>(tmpl_h);
  uint32_t tp_h = 0U;
  memcpy(&tp_h, tmpl + 0x38U, 4U);
  const uint32_t* tp = cl_ptr32_decode<const uint32_t>(tp_h);
  CL_D3D_SetActiveTexture(reinterpret_cast<uintptr_t>(cl_ptr32_decode<void>(tp[0])));

  typedef int32_t (CL_STDCALL *PFN_SetRS)(void*, uint32_t, uint32_t);
  typedef int32_t (CL_STDCALL *PFN_SetMat)(void*, const void*);
  void* dev = reinterpret_cast<void*>(CL_GLOBAL_VAR(uintptr_t, g_D3DDeviceGlobal, 0x00b4dbd0));
  void** vt = *reinterpret_cast<void***>(dev);
  reinterpret_cast<PFN_SetRS>(vt[50])(dev, 0x89U, 1U);
  reinterpret_cast<PFN_SetRS>(vt[50])(dev, 0x8dU, 0U);
  reinterpret_cast<PFN_SetRS>(vt[50])(dev, 0x16U, 1U);

  uint32_t mdl_h = 0U;
  memcpy(&mdl_h, act + 0x2008U + lod * 4U, 4U);
  uint8_t* mdl = cl_ptr32_decode<uint8_t>(mdl_h);
  uint32_t d3d_mat_h = 0U;
  memcpy(&d3d_mat_h, mdl + 0x130U, 4U);
  reinterpret_cast<PFN_SetMat>(vt[42])(dev, cl_ptr32_decode<const void>(d3d_mat_h));

  CL_Unk004f4190(mdl);
  float id_m[16]{};
  CL_Mat4_Identity(id_m);
  CL_Scene_SetTransformMode(1, id_m);
  float normals[140 * 4]{};
  CL_Cloth_ComputeNormals(&g_ClothGrid, &g_ClothAnchors, normals);
  float world_m[16]{};
  CL_Mat4_Identity(world_m);

  uintptr_t& cmd = CL_GLOBAL_VAR(uintptr_t, g_RenderCmdPtr, 0x007b4180);
  int32_t n = CL_Gs_WriteReg(0x48U, 0, 0x5004dU, 0U, cmd + 0x10U);
  n += CL_Gs_WriteReg(0x1aU, 0, 1U, 0U, cmd + static_cast<uintptr_t>(n + 1) * 0x10U);
  CL_NoOp_00405ba0();
  cmd += static_cast<uintptr_t>(n + 2) * 0x10U;

  const uint8_t* p0 = reinterpret_cast<const uint8_t*>(
      CL_GLOBAL_PTR(uint32_t, g_Player0Buf, 0x00ad9f28));
  int32_t s = static_cast<int32_t>(CL_Fx_SetupSceneTransformAndLights004866a0(
      world_m,
      CL_GLOBAL_VAR(uint32_t, g_ActiveCameraPtr, 0x00ad6408),
      p0 + 0x1ae0U,
      0x80U));
  s += static_cast<int32_t>(CL_Gs_BuildVifPrimHeader(
      reinterpret_cast<uint32_t*>(cmd + static_cast<uintptr_t>(s) * 0x10U), 0U));
  uint8_t mesh32[0x10]{};
  const uint32_t nodes_h = cl_ptr32_encode(g_ClothGrid.nodes);
  const uint32_t uvs_h = cl_ptr32_encode(g_ClothGrid.uvs);
  memcpy(mesh32 + 0x08U, &nodes_h, 4U);
  memcpy(mesh32 + 0x0cU, &uvs_h, 4U);
  const uint32_t desc_box = cl_ptr32_encode(const_cast<CLClothGridCfg*>(g_ClothAnchors.cfg));
  s += CL_Cloth_DrawLitStripsDispatch(mesh32, &desc_box, normals, 0x27cU);
  (void)CL_Pad_SetVibration(0, s, -1, pass_mode, 0);
  cmd += static_cast<uintptr_t>(s) * 0x10U;
  const int32_t n2 = CL_Gs_WriteReg(0x1aU, 0, 0U, 0U, cmd + 0x10U);
  CL_NoOp_00405ba0();
  cmd += static_cast<uintptr_t>(n2 + 2) * 0x10U;
}

// 0x00433fd0 FUN_00433fd0 (CL_Cloth_Hook_00433fd0)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Cloth_Hook_00433fd0(void* actor_v, int32_t pass_mode, int32_t stage) {
  if (stage != 3) return;
  CL_Cloth_RenderSiegCoat_00434070(actor_v, pass_mode);
  if (pass_mode >= 0) {
    CL_Player_DrawWeaponAura_00432e40(actor_v, 0x0f, 4, 0x10, pass_mode);
  }
  uintptr_t& cmd = CL_GLOBAL_VAR(uintptr_t, g_RenderCmdPtr, 0x007b4180);
  const int32_t n = CL_Cloth_EmitEndPkt_00434040(cmd + 0x10U);
  if (n != 0) {
    CL_NoOp_00405ba0();
  }
  cmd += static_cast<uintptr_t>(n + 2) * 0x10U;
}

// helper: draw cloth strips with optional texture bind for host/Vita scene passes
extern "C" uint32_t CL_CDECL CL_Cloth_RenderWrap(void* actor_tex_obj) {
  void* dev = get_d3d_dev();
  if (!dev || !g_ClothAnchors.cfg) return 0U;
  if (actor_tex_obj) {
    void** vt = *reinterpret_cast<void***>(dev);
    typedef int32_t (CL_STDCALL *PFN_TEX)(void*, uint32_t, void*);
    reinterpret_cast<PFN_TEX>(vt[0xf4 / 4])(dev, 0U, actor_tex_obj);
  }
  static const uint8_t kZeroShadowCtx[0x80] = {};
  CL_Cloth_RenderShadow_00433f70(nullptr, kZeroShadowCtx);
  return static_cast<uint32_t>(g_ClothAnchors.cfg->count0 - 1);
}

// helper: export internal cloth state pointers for host A/B verification
extern "C" void CL_CDECL CL_Cloth_GetDebugState(void** out_grid, void** out_nodes, void** out_uvs) {
  if (out_grid) *out_grid = &g_ClothGrid;
  if (out_nodes) *out_nodes = g_ClothNodes;
  if (out_uvs) *out_uvs = g_ClothUVs;
}

// helper: unit-test cloth bounding-box telemetry accessor
extern "C" void CL_CDECL CL_Cloth_GetDebugBounds(float out_bounds[6]) {
  if (!out_bounds) return;
  float xmin = 1e9f, xmax = -1e9f, ymin = 1e9f, ymax = -1e9f, zmin = 1e9f, zmax = -1e9f;
  for (uint16_t i = 0U; i < g_ClothGrid.n_nodes; ++i) {
    const float* p = g_ClothGrid.nodes[i].pos;
    if (p[0] < xmin) xmin = p[0];
    if (p[0] > xmax) xmax = p[0];
    if (p[1] < ymin) ymin = p[1];
    if (p[1] > ymax) ymax = p[1];
    if (p[2] < zmin) zmin = p[2];
    if (p[2] > zmax) zmax = p[2];
  }
  out_bounds[0] = xmin; out_bounds[1] = xmax;
  out_bounds[2] = ymin; out_bounds[3] = ymax;
  out_bounds[4] = zmin; out_bounds[5] = zmax;
}

} // namespace cl_decomp
