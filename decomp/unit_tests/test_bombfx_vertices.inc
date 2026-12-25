// Vertex equivalence against the original aba61e4 loops. Test-only references
// deliberately use the original matrix, colour, culling and emission helpers.
extern "C" uint32_t CL_CDECL CL_Unk004ec260(const int16_t*, float, const float*, const int32_t*, uint32_t);
extern "C" void CL_CDECL CL_Vec3_ScaleKeepW(float*, const float*, float);
extern "C" void CL_CDECL CL_Mat4_SetRowsAddPosProxy(float*, const float*, const float*);
extern "C" void CL_CDECL CL_Mat4_MulRevProxy(float*, const float*, const float*);
extern "C" uint32_t CL_CDECL CL_Fx_EmitSprite2Verts(const float*, const float*, const float*, const int32_t*);
extern "C" void CL_CDECL CL_Camera_SetupProjection(void*, float);
extern "C" void CL_CDECL CL_Camera_ApplyAndBuildView(void*);
extern "C" void CL_CDECL CL_Vec3_TransformCoordMatFirst(float*, const float*, const float*);
extern "C" void CL_CDECL CL_Mat4_InvRigid(float*, const float*);
extern "C" void CL_CDECL CL_Fx_ProjectIntToScreen(float*, const int32_t*);
extern "C" void CL_CDECL CL_2DPrim_BeginPreset(uint32_t);
extern "C" void CL_CDECL CL_2DPrim_EndPreset(void);

extern "C" int32_t CL_CDECL CL_Fx_DrawBoneSmokeTrail(uintptr_t, void*, uint8_t*, const uint8_t*, float);
extern "C" int32_t CL_CDECL CL_Gs_WriteReg(uint32_t, int32_t, uint32_t, uint32_t, uintptr_t);
extern "C" uintptr_t CL_CDECL CL_D3D_SetActiveTexture(uintptr_t);
extern "C" void CL_CDECL CL_ScreenVerts_BeginPreset15e(uint32_t);
extern "C" uint32_t CL_CDECL CL_ScreenVerts_FlushIfReady(void);
extern "C" void CL_CDECL CL_Mat4_Copy(void*, const void*);
extern "C" void CL_CDECL CL_Vec4_Copy(void*, const void*);
extern "C" void CL_CDECL CL_Vec3_Sub(float*, const float*, const float*);
extern "C" void CL_CDECL CL_Vec3_Scale(float*, const float*, float);
extern "C" void CL_CDECL CL_Vec3_Add(float*, const float*, const float*);
extern "C" uint32_t CL_CDECL CL_Actor_GetTargetBoneVec(void*, uint32_t*, int32_t);
extern "C" uint32_t CL_CDECL CL_Vec_CopyPair32(uint32_t*, const uint32_t*, int32_t);
extern "C" void CL_CDECL CL_ScreenVerts_AppendTexturedLine2(const float*, const float*, const int32_t*, const int32_t*);
extern "C" void CL_CDECL CL_Fx_ProjectFixedToScreen(float*, const int32_t*);

namespace bombfx_test {
using namespace cl_decomp;

static uint32_t reference_sparks(
    const int16_t* pool, float scale, const float* uv_pts,
    const int32_t* rgba_override, uint32_t /*arg5*/) {
  int32_t col_pair[8] = {0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80};
  const float verts[32] = {
      -1.0f, -1.0f, 0.0f, 1.0f,
      1.0f, 1.0f, 0.0f, 1.0f,
      1.0f, -1.0f, 0.0f, 1.0f,
      -1.0f, 1.0f, 0.0f, 1.0f,
      1.0f, 1.0f, 0.0f, 1.0f,
      -1.0f, -1.0f, 0.0f, 1.0f,
      -1.0f, 1.0f, 0.0f, 1.0f,
      1.0f, -1.0f, 0.0f, 1.0f,
  };
  if (rgba_override != nullptr) { // 0x4ec2a2: test %eax,%eax; je 0x4ec3e6
    col_pair[0] = rgba_override[0];
    col_pair[1] = rgba_override[1];
    col_pair[2] = rgba_override[2];
    col_pair[3] = rgba_override[3];
    col_pair[4] = rgba_override[0];
    col_pair[5] = rgba_override[1];
    col_pair[6] = rgba_override[2];
    col_pair[7] = rgba_override[3];
  }
  CL_2DPrim_BeginPreset(0x56U);
  uint32_t res = 0U;
  const uint8_t* cam = cl_ptr32_decode<const uint8_t>(
      CL_GLOBAL_VAR(uint32_t, g_ActiveCameraPtr, 0x00ad6408));
  const int32_t max_cnt = static_cast<int32_t>(pool[0]);
  if (1 < max_cnt + 1) {
    const int16_t* cur = pool + 0x1e;
    for (int32_t i = 1; i < max_cnt + 1; ++i) {
      if (cur[0] != 0) {
        float scaled[8];
        const size_t vi = static_cast<size_t>(static_cast<uint32_t>(i) & 3U) * 8U;
        CL_Vec3_ScaleKeepW(scaled + 0, verts + vi + 0U, scale);
        CL_Vec3_ScaleKeepW(scaled + 4, verts + vi + 4U, scale);
        if (cur[0] < (cur[1] >> 1)) {
          col_pair[3] = (static_cast<int32_t>(cur[0]) << 7) / static_cast<int32_t>(cur[1]);
        } else {
          col_pair[3] = 0x80;
        }
        col_pair[7] = col_pair[3];
        float mat[16];
        CL_Mat4_SetRowsAddPosProxy(mat, reinterpret_cast<const float*>(cam + 0x1f0U),
                                   reinterpret_cast<const float*>(cur - 0x0e));
        CL_Mat4_MulRevProxy(mat, reinterpret_cast<const float*>(cam + 0xf0U), mat);
        res = CL_Fx_EmitSprite2Verts(mat, scaled, uv_pts, col_pair);
      }
      cur = cur + 0x10;
    }
  }
  CL_2DPrim_EndPreset();
  return res;
}


static int32_t reference_flames(
    uintptr_t pkt_base, void* actor_obj, uint8_t* pool_base,
    const uint8_t* desc_ptr, float alpha_scale) {
  static const uint32_t kSmokeUv005957a8[16][8] = {
      {0x10U, 0x410U, 0U, 0U, 0x1f0U, 0x5f0U, 0U, 0U},
      {0x210U, 0x410U, 0U, 0U, 0x3f0U, 0x5f0U, 0U, 0U},
      {0x410U, 0x410U, 0U, 0U, 0x5f0U, 0x5f0U, 0U, 0U},
      {0x610U, 0x410U, 0U, 0U, 0x7f0U, 0x5f0U, 0U, 0U},
      {0x810U, 0x410U, 0U, 0U, 0x9f0U, 0x5f0U, 0U, 0U},
      {0xa10U, 0x410U, 0U, 0U, 0xbf0U, 0x5f0U, 0U, 0U},
      {0xc10U, 0x410U, 0U, 0U, 0xdf0U, 0x5f0U, 0U, 0U},
      {0xe10U, 0x410U, 0U, 0U, 0xff0U, 0x5f0U, 0U, 0U},
      {0x1010U, 0x410U, 0U, 0U, 0x11f0U, 0x5f0U, 0U, 0U},
      {0x1210U, 0x410U, 0U, 0U, 0x13f0U, 0x5f0U, 0U, 0U},
      {0x1410U, 0x410U, 0U, 0U, 0x15f0U, 0x5f0U, 0U, 0U},
      {0x1610U, 0x410U, 0U, 0U, 0x17f0U, 0x5f0U, 0U, 0U},
      {0x1810U, 0x410U, 0U, 0U, 0x19f0U, 0x5f0U, 0U, 0U},
      {0x1a10U, 0x410U, 0U, 0U, 0x1bf0U, 0x5f0U, 0U, 0U},
      {0x1c10U, 0x410U, 0U, 0U, 0x1df0U, 0x5f0U, 0U, 0U},
      {0x1e10U, 0x410U, 0U, 0U, 0x1ff0U, 0x5f0U, 0U, 0U},
  };
  static const int32_t kModeTbl005959a8[4] = {0, 2, 4, 5};

  int32_t q0 = CL_Gs_WriteReg(0x47U, 0U, 0x71001U, 0U, pkt_base);
  int32_t q1 = CL_Gs_WriteReg(6U, 0U, 0x29443a00U, 0x2006b586U,
                              pkt_base + static_cast<uintptr_t>(q0) * 0x10U);
  int32_t q2 = CL_Gs_WriteReg(8U, 0U, 0x807fc00aU, 0x27cU,
                              pkt_base + static_cast<uintptr_t>(q0 + q1) * 0x10U);
  int32_t qwc = q0 + q1 + q2;
  qwc += CL_Gs_WriteReg(0x14U, 0U, 0x60U, 0U,
                        pkt_base + static_cast<uintptr_t>(qwc) * 0x10U);
  qwc += CL_Gs_WriteReg(0x42U, 0U, 0x48U, 0x80U,
                        pkt_base + static_cast<uintptr_t>(qwc) * 0x10U);
  CL_GLOBAL_VAR(int32_t, g_D3DTexCurH_005d30cc, 0x005d30cc) = 0x80;
  CL_GLOBAL_VAR(int32_t, g_D3DTexCurW_005d30c8, 0x005d30c8) = 0x200;
  const uint32_t tex_h = CL_GLOBAL_PTR(uint32_t, g_Unk00a8ed1c, 0x00a8ed1c)[1];
  CL_D3D_SetActiveTexture(reinterpret_cast<uintptr_t>(cl_ptr32_decode<void>(tex_h)));
  CL_ScreenVerts_BeginPreset15e(
      static_cast<uint32_t>(pkt_base + static_cast<uintptr_t>(qwc) * 0x10U));

  uint8_t* cam = cl_ptr32_decode<uint8_t>(
      CL_GLOBAL_VAR(uint32_t, g_ActiveCameraPtr, 0x00ad6408));
  float inv_cam[16];
  CL_Mat4_InvRigid(inv_cam, reinterpret_cast<const float*>(cam + 0x1b0U));

  int32_t count = 0;
  std::memcpy(&count, desc_ptr + 0x1cU, 4U);
  if (count > 0) {
    int32_t idx = 0;
    uint8_t* slot = pool_base + 0x28U;
    do {
      int16_t frame = 0;
      std::memcpy(&frame, slot + 8U, 2U);
      if (frame > -1) {
        const int32_t base_col[4] = {0x50, 0x50, 0x50, 0x80};
        int32_t col_pair[8];
        CL_Vec4_Copy(reinterpret_cast<float*>(col_pair + 0),
                     reinterpret_cast<const float*>(base_col));
        CL_Vec4_Copy(reinterpret_cast<float*>(col_pair + 4),
                     reinterpret_cast<const float*>(base_col));
        float sz = 0.0f;
        std::memcpy(&sz, slot, 4U);
        const float v_min[4] = {-sz, -sz, 0.0f, 1.0f};
        const float v_max[4] = {sz, sz, 0.0f, 1.0f};
        float quad_pos[8];
        CL_Vec4_Copy(quad_pos + 0, v_min);
        CL_Vec4_Copy(quad_pos + 4, v_max);

        int16_t raw_alpha = 0;
        std::memcpy(&raw_alpha, slot + 0xcU, 2U);
        const int32_t alpha = static_cast<int32_t>(
            static_cast<float>(raw_alpha) * alpha_scale);
        col_pair[3] = alpha;
        col_pair[7] = alpha;

        float local_e0[16];
        CL_Mat4_Identity(local_e0);
        const float z4[4] = {0.0f, 0.0f, 0.0f, 0.0f};
        CL_Vec3_Sub(local_e0 + 4, z4, local_e0 + 4);
        local_e0[7] = z4[3];

        int32_t bone_idx = 0;
        std::memcpy(&bone_idx, slot - 8U, 4U);
        uint32_t bone_pair[2] = {0U, 0U};
        if (CL_Actor_GetTargetBoneVec(actor_obj, bone_pair, bone_idx) != 0U) {
          uint8_t* b0 = cl_ptr32_decode<uint8_t>(bone_pair[0]);
          uint8_t* b1 = cl_ptr32_decode<uint8_t>(bone_pair[1]);
          float tmp_v[4];
          if (b0 == nullptr) { // 0x4b95aa: test %eax,%eax; je 0x4b973e
            CL_Vec4_Copy(local_e0 + 12, reinterpret_cast<const float*>(b1 + 0xe0U));
          } else {
            CL_Vec3_Sub(tmp_v, reinterpret_cast<const float*>(b0 + 0xe0U),
                        reinterpret_cast<const float*>(b1 + 0xe0U));
            std::memcpy(&tmp_v[3], b0 + 0xecU, 4U);
            float t_bone = 0.0f;
            std::memcpy(&t_bone, slot - 4U, 4U);
            CL_Vec3_Scale(tmp_v, tmp_v, t_bone);
            CL_Vec3_Add(local_e0 + 12, tmp_v, reinterpret_cast<const float*>(b1 + 0xe0U));
            local_e0[15] = tmp_v[3];
          }
          CL_Vec3_TransformCoordMatFirst(
              tmp_v, local_e0, reinterpret_cast<const float*>(slot - 0x28U));
          CL_Vec3_TransformCoordMatFirst(
              tmp_v, reinterpret_cast<const float*>(cam + 0x1b0U), tmp_v);
          float z_bias = 0.0f;
          std::memcpy(&z_bias, desc_ptr + 0x10U, 4U);
          tmp_v[2] -= z_bias;
          CL_Vec3_TransformCoordMatFirst(tmp_v, inv_cam, tmp_v);
          CL_Mat4_Copy(local_e0, reinterpret_cast<const float*>(cam + 0x1f0U));
          CL_Vec3_Add(local_e0 + 12, local_e0 + 12, tmp_v);
          CL_Mat4_MulRev(local_e0, reinterpret_cast<const float*>(cam + 0xf0U), local_e0);

          uint32_t uv_idx = static_cast<uint32_t>(static_cast<int32_t>(frame)) & 0x8000000fU;
          if (static_cast<int32_t>(uv_idx) < 0) {
            uv_idx = ((uv_idx - 1U) | 0xfffffff0U) + 1U;
          }
          int16_t mode_idx = 0;
          std::memcpy(&mode_idx, slot + 0x10U, 2U);
          uint32_t uv_dst[8];
          CL_Vec_CopyPair32(uv_dst, kSmokeUv005957a8[uv_idx & 0xfU],
                            kModeTbl005959a8[mode_idx & 3]);
          CL_ScreenVerts_AppendTexturedLine2(
              local_e0, quad_pos, reinterpret_cast<const int32_t*>(uv_dst), col_pair);
        }
      }
      idx += 1;
      slot += 0x3cU;
      std::memcpy(&count, desc_ptr + 0x1cU, 4U);
    } while (idx < count);
  }

  const int32_t flushed = static_cast<int32_t>(CL_ScreenVerts_FlushIfReady());
  return flushed + qwc;
}


template<class T> static void put(void* b, size_t offset, T value) {
  memcpy(static_cast<uint8_t*>(b) + offset, &value, sizeof(value));
}
static uint32_t rng = 0xb1b22026U;
static float random_range(float lo, float hi) {
  rng ^= rng << 13; rng ^= rng >> 17; rng ^= rng << 5;
  return lo + (hi - lo) * static_cast<float>(rng >> 8) / 16777216.0f;
}
static void camera_setup(uint8_t* camera) {
  CL_Camera_SetupProjection(camera, random_range(360.0f, 480.0f));
  float* view = reinterpret_cast<float*>(camera + 0x1b0);
  const float yaw = random_range(-3.14f, 3.14f), pitch = random_range(-0.5f, 0.5f);
  const float cy = cosf(yaw), sy = sinf(yaw), cp = cosf(pitch), sp = sinf(pitch);
  const float m[16] = {cy, sy*sp, -sy*cp, 0, 0, cp, sp, 0,
                      sy, -cy*sp, cy*cp, 0,
                      random_range(-500,500), random_range(-200,200), random_range(-500,500), 1};
  memcpy(view, m, sizeof(m));
  CL_Camera_ApplyAndBuildView(camera);
}
struct Stats {
  uint64_t vertices = 0, emitted = 0, different = 0, zero_calls = 0;
  int32_t max_delta = 0;
  void fixed(const int32_t* expected, const int32_t* actual, int n) {
    for (int i = 0; i < n; ++i) {
      bool changed = false;
      for (int k = 0; k < 4; ++k) {
        const int64_t d = static_cast<int64_t>(expected[i*4+k]) - actual[i*4+k];
        const int64_t delta = d < 0 ? -d : d;
        if (delta > 1) { fprintf(stderr, "fixed mismatch vertex=%llu k=%d old=%d new=%d\n",
            static_cast<unsigned long long>(vertices), k, expected[i*4+k], actual[i*4+k]); abort(); }
        if (delta > max_delta) max_delta = static_cast<int32_t>(delta);
        changed |= delta != 0;
      }
      ++vertices; different += changed;
    }
  }
  void report(const char* name) const {
    printf("[bombfx] %s fixed=%llu emitted=%llu differed=%llu max=%d zero_calls=%llu\n", name,
        static_cast<unsigned long long>(vertices), static_cast<unsigned long long>(emitted),
        static_cast<unsigned long long>(different), max_delta, static_cast<unsigned long long>(zero_calls));
    assert(vertices >= 100000 && emitted >= 100000);
    assert(different * 1000 <= vertices); // <=0.1% of vertices, not components
  }
};
static void compare_buffer(const uint8_t* old, const uint8_t* current, int count) {
  for (int i = 0; i < count; ++i) {
    const float* a = reinterpret_cast<const float*>(old + i*44);
    const float* b = reinterpret_cast<const float*>(current + i*44);
    for (int k = 0; k < 3; ++k) {
      // The viewport maps a single integer unit to <=0.125 pixels (z to
      // <=1/32). Also check each single-sprite result against its fixed input.
      assert(memcmp(a+k, b+k, sizeof(float)) == 0 || fabsf(a[k] - b[k]) <= 0.125f);
    }
    assert(memcmp(old + i*44 + 12, current + i*44 + 12, 4) == 0);
    // Colour (including alpha), UV and the last UV component are bit-identical.
    assert(memcmp(old + i*44 + 16, current + i*44 + 16, 28) == 0);
  }
}
static void test_sparks() {
  alignas(16) uint8_t camera[0x300]{};
  alignas(16) int16_t pool[0x10 + 8*0x10]{};
  const uint32_t saved_camera = cl_globals::g_ActiveCameraPtr;
  const uint32_t saved_override = cl_globals::g_RenderAlphaOverrideFlag;
  const int32_t saved_alpha = cl_globals::g_RenderAlphaOverrideVal;
  const uintptr_t saved_device = cl_globals::g_D3DDeviceGlobal;
  cl_globals::g_ActiveCameraPtr = cl_ptr32_encode(camera);
  cl_globals::g_D3DDeviceGlobal = 0;
  Stats stats;
  const float uv[8] = {0.03125f,0.125f,0,1,0.875f,0.96875f,0,1};
  const int32_t colours[3][4] = {{64,100,128,17},{256,512,200,500},{-20,32,128,-4}};
  for (int trial = 0; trial < 140000; ++trial) {
    if ((trial & 511) == 0) camera_setup(camera);
    memset(pool, 0, sizeof(pool));
    const int n = 1 + trial % 4;
    const bool batch = trial % 97 == 0;
    pool[0] = trial % 211 == 0 ? 0 : (batch ? 8 : n);
    float inv[16]; CL_Mat4_InvRigid(inv, reinterpret_cast<const float*>(camera + 0x1b0));
    for (int i = 1; i <= pool[0]; ++i) {
      if (!batch && i != n) continue;
      float view_pos[4] = {random_range(-100,100),random_range(-100,100),random_range(180,900),1};
      switch (trial % 20) {
        case 0: view_pos[0] = -20000; break;
        case 1: view_pos[0] = 20000; break;
        case 2: view_pos[1] = -20000; break;
        case 3: view_pos[1] = 20000; break;
        case 4: view_pos[2] = -random_range(2,900); break;
      }
      float pos[4]; CL_Vec3_TransformCoordMatFirst(pos, inv, view_pos);
      memcpy(pool + 0x10 + (i-1)*0x10, pos, sizeof(pos));
      pool[0x1e + (i-1)*0x10] = trial % 7 == 0 ? 0 : static_cast<int16_t>(1 + trial % 80);
      pool[0x1f + (i-1)*0x10] = 80;
    }
    cl_globals::g_RenderAlphaOverrideFlag = static_cast<uint32_t>(trial % 3 == 0);
    cl_globals::g_RenderAlphaOverrideVal = trial % 5 == 0 ? 192 : (trial % 128 - 10);
    const int32_t* colour = trial % 4 == 0 ? nullptr : colours[trial % 3];
    const float scale = random_range(0.125f, 24.0f);
    memset(cl_globals::g_TempFixedVerts_00ac6d58, 0x5a, 32);
    const uint32_t old_draw = CL_Fx_GetDrawCount();
    const uint32_t old_ret = reference_sparks(pool, scale, uv, colour, 0);
    const int old_count = cl_globals::g_2DPrimIdxCount;
    const uint32_t expected_draws = CL_Fx_GetDrawCount() - old_draw;
    alignas(16) uint8_t vertices[8*2*44]; memcpy(vertices, cl_globals::g_2DVertBuf3, old_count*44);
    int32_t fixed[8]; memcpy(fixed, cl_globals::g_TempFixedVerts_00ac6d58, 32);
    memset(cl_globals::g_TempFixedVerts_00ac6d58, 0x5a, 32);
    const uint32_t new_draw = CL_Fx_GetDrawCount();
    const uint32_t ret = CL_Unk004ec260(pool, scale, uv, colour, 0);
    assert(ret == old_ret && cl_globals::g_2DPrimIdxCount == old_count);
    assert(CL_Fx_GetDrawCount() - new_draw == expected_draws);
    compare_buffer(vertices, cl_globals::g_2DVertBuf3, old_count);
    // One active slot permits observation of both pre-projection corners.
    if (!batch && pool[0] && pool[0x1e + (n-1)*0x10]) {
      stats.fixed(fixed, cl_globals::g_TempFixedVerts_00ac6d58, 2);
      for (int c = 0; c < old_count; ++c) {
        float projected[4];
        CL_Fx_ProjectIntToScreen(projected, cl_globals::g_TempFixedVerts_00ac6d58 + c*4);
        assert(memcmp(projected, cl_globals::g_2DVertBuf3 + c*44, 12) == 0);
      }
    }
    stats.emitted += old_count;
    stats.zero_calls += old_count == 0;
  }
  // Zero and sub-epsilon w: the fallback inverse must be 1, not 1/w.
  for (float w : {0.0f, 5e-13f, -5e-13f}) {
    CL_Mat4_Identity(reinterpret_cast<float*>(camera + 0x1f0));
    float* vp = reinterpret_cast<float*>(camera + 0xf0);
    CL_Mat4_Identity(vp); vp[15] = w;
    memset(pool, 0, sizeof(pool)); pool[0] = 4;
    pool[0x1e] = 40; pool[0x1f] = 80;
    const float p[4] = {2048,2048,4096,1}; memcpy(pool + 0x10,p,16);
    reference_sparks(pool, 2, uv, nullptr, 0);
    int32_t fixed[8]; memcpy(fixed, cl_globals::g_TempFixedVerts_00ac6d58,32);
    const int count = cl_globals::g_2DPrimIdxCount;
    alignas(16) uint8_t vertices[88]; memcpy(vertices, cl_globals::g_2DVertBuf3,88);
    CL_Unk004ec260(pool, 2, uv, nullptr, 0);
    assert(cl_globals::g_2DPrimIdxCount == count);
    assert(memcmp(fixed,cl_globals::g_TempFixedVerts_00ac6d58,32) == 0);
    compare_buffer(vertices,cl_globals::g_2DVertBuf3,count);
  }
  stats.report("sparks");
  cl_globals::g_ActiveCameraPtr = saved_camera;
  cl_globals::g_RenderAlphaOverrideFlag = saved_override;
  cl_globals::g_RenderAlphaOverrideVal = saved_alpha;
  cl_globals::g_D3DDeviceGlobal = saved_device;
}

static void test_flames() {
  alignas(16) uint8_t camera[0x300]{}, actor[0x800]{}, bone[0x700]{}, parent[0x700]{};
  alignas(16) uint8_t pool[4*0x3c]{}, desc[0x28]{};
  const uint32_t saved_camera = cl_globals::g_ActiveCameraPtr;
  const uint32_t saved_override = cl_globals::g_RenderAlphaOverrideFlag;
  const int32_t saved_alpha = cl_globals::g_RenderAlphaOverrideVal;
  const uintptr_t saved_device = cl_globals::g_D3DDeviceGlobal;
  cl_globals::g_ActiveCameraPtr = cl_ptr32_encode(camera);
  cl_globals::g_D3DDeviceGlobal = 0;
  actor[0x71c] = 1;
  put(actor, 0x2e4, cl_ptr32_encode(bone));
  put(bone, 0x1d8, cl_ptr32_encode(parent));
  put(bone, 0x6e0, 1U); put(parent, 0x6e0, 1U);
  Stats stats;
  rng = 0xb2b12026U;
  for (int trial = 0; trial < 140000; ++trial) {
    if ((trial & 511) == 0) camera_setup(camera);
    memset(pool, 0, sizeof(pool));
    const int n = 1 + trial % 4;
    const bool batch = trial % 97 == 0;
    const int count = trial % 211 == 0 ? 0 : (batch ? 4 : n);
    put(desc, 0x1c, count); put(desc, 0x10, random_range(0,5));
    float inv[16]; CL_Mat4_InvRigid(inv, reinterpret_cast<const float*>(camera + 0x1b0));
    const bool has_parent = trial % 2 != 0;
    bone[0x1d4] = has_parent ? 0x80 : 0;
    const float bone_w = trial % 11 == 0 ? 0.5f : (trial % 13 == 0 ? 2.0f : 1.0f);
    float view_pos[4] = {random_range(-100,100),random_range(-100,100),random_range(180,900),bone_w};
    switch (trial % 20) {
      case 0: view_pos[0] = -20000; break;
      case 1: view_pos[0] = 20000; break;
      case 2: view_pos[1] = -20000; break;
      case 3: view_pos[1] = 20000; break;
      case 4: view_pos[2] = -random_range(2,900); break;
    }
    float pos[4]; CL_Vec3_TransformCoordMatFirst(pos, inv, view_pos);
    memcpy(bone + 0xf0, pos, sizeof(pos));
    pos[0] += 3.0f; pos[1] -= 5.0f; pos[2] += 7.0f;
    memcpy(parent + 0xf0, pos, sizeof(pos));
    if (has_parent) put(bone, 0xfc, 0.75f); // interpolation keeps parent's w, not child's
    for (int i = 0; i < 4; ++i) {
      uint8_t* slot = pool + i*0x3c;
      put(slot, 0x30, static_cast<int16_t>(-1));
      if (!batch && i != n-1) continue;
      const float local_pos[4] = {random_range(-10,10),random_range(-10,10),random_range(-10,10),1};
      memcpy(slot, local_pos, 16);
      put(slot, 0x20, trial % 17 == 0 ? 10 : 0); // failed bone lookup
      put(slot, 0x24, random_range(0,1));
      put(slot, 0x28, random_range(0.125f,24));
      put(slot, 0x30, static_cast<int16_t>(trial % 7 == 0 ? -1 : trial % 48));
      put(slot, 0x34, static_cast<int16_t>(trial % 340 - 30));
      put(slot, 0x38, static_cast<int16_t>((trial / 16) & 3));
    }
    cl_globals::g_RenderAlphaOverrideFlag = static_cast<uint32_t>(trial % 3 == 0);
    cl_globals::g_RenderAlphaOverrideVal = trial % 5 == 0 ? 192 : (trial % 128 - 10);
    const float alpha_scale = random_range(0.25f,2.0f);
    memset(cl_globals::g_TempFixedVerts_00ac6d58, 0x5a, 32);
    const int32_t old_ret = reference_flames(0, actor, pool, desc, alpha_scale);
    const int old_count = cl_globals::g_Unk0079e0bc;
    alignas(16) uint8_t vertices[4*2*44]; memcpy(vertices, cl_globals::g_D3DScreenVertBuf_0079e120, old_count*44);
    int32_t fixed[8]; memcpy(fixed, cl_globals::g_TempFixedVerts_00ac6d58,32);
    memset(cl_globals::g_TempFixedVerts_00ac6d58, 0x5a, 32);
    const int32_t ret = CL_Fx_DrawBoneSmokeTrail(0, actor, pool, desc, alpha_scale);
    assert(ret == old_ret && cl_globals::g_Unk0079e0bc == old_count);
    compare_buffer(vertices, cl_globals::g_D3DScreenVertBuf_0079e120, old_count);
    if (!batch && fixed[0] != 0x5a5a5a5a) {
      const int processed = fixed[4] == 0x5a5a5a5a ? 1 : 2;
      stats.fixed(fixed,cl_globals::g_TempFixedVerts_00ac6d58,processed);
      for (int c = 0; c < old_count; ++c) {
        float projected[4];
        CL_Fx_ProjectFixedToScreen(projected,cl_globals::g_TempFixedVerts_00ac6d58 + c*4);
        const uint8_t* dst = cl_globals::g_D3DScreenVertBuf_0079e120 + c*44;
        assert(memcmp(projected,dst,12) == 0);
        const float rhw = 1.0f / projected[3];
        assert(memcmp(&rhw,dst+12,4) == 0);
      }
    }
    stats.emitted += old_count;
    stats.zero_calls += old_count == 0;
  }
  stats.report("flames");
  cl_globals::g_ActiveCameraPtr = saved_camera;
  cl_globals::g_RenderAlphaOverrideFlag = saved_override;
  cl_globals::g_RenderAlphaOverrideVal = saved_alpha;
  cl_globals::g_D3DDeviceGlobal = saved_device;
}
} // namespace bombfx_test
static void test_bombfx_vertices() { bombfx_test::test_sparks(); bombfx_test::test_flames(); }
