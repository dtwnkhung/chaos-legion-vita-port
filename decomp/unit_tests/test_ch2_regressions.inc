// Included by test_decomp.cpp; uses its portable platform and D3D mocks.
extern "C" int32_t CL_CDECL CL_Mesh_GetMaxBoneIndexCount(const void*, int32_t, int32_t, uint32_t);
extern "C" void CL_CDECL CL_D3D_WriteShadowMeshVerts(void*, uint32_t, uint32_t, const void*, uint32_t, uint32_t, int32_t);
extern "C" int32_t CL_CDECL CL_Actors_CheckAttackOverlap(void*, void*);
extern "C" uint32_t CL_CDECL CL_Alg_PickNextState(void*);
extern "C" void CL_CDECL CL_Alg_ClearTarget(void*);
extern "C" void CL_CDECL CL_Legion_MaliceSpDisp0045fe40(void*);
extern "C" uint32_t CL_CDECL CL_MeshPrim_CreateBuffers(void*, int32_t);
extern "C" void CL_CDECL CL_Enemy_VA_0044c020(void* actor);

static void test_ch2_regressions() {
  using namespace cl_decomp;
  auto put32 = [](void* p, size_t off, uint32_t v) {
    memcpy(static_cast<uint8_t*>(p) + off, &v, sizeof(v));
  };
  auto get32 = [](const void* p, size_t off) {
    uint32_t v;
    memcpy(&v, static_cast<const uint8_t*>(p) + off, sizeof(v));
    return v;
  };

  // 1. Every active packed index matters; inactive UBYTE4 lanes do not.
  for (int influences = 1; influences <= 4; ++influences) {
    const uint32_t fvf = 0x1000U | static_cast<uint32_t>(4 + influences * 2);
    uint8_t vertex[32] = {};
    uint8_t indices[4] = { 255U, 255U, 255U, 255U };
    for (int lane = 0; lane < influences; ++lane) indices[lane] = static_cast<uint8_t>(lane + 1);
    indices[influences - 1] = 31U;
    memcpy(vertex + 8 + influences * 4, indices, sizeof(indices));
    assert(CL_Mesh_GetMaxBoneIndexCount(vertex, 1, sizeof(vertex), fvf) == 32);
  }
  uint8_t empty_vertex[32] = {};
  assert(CL_Mesh_GetMaxBoneIndexCount(empty_vertex, 0, sizeof(empty_vertex), 0x1008U) == 0);
  assert(CL_Mesh_GetMaxBoneIndexCount(nullptr, 1, sizeof(empty_vertex), 0x1008U) == 0);
  assert(CL_Mesh_GetMaxBoneIndexCount(empty_vertex, 1, 0, 0x1008U) == 0);
  assert(CL_Mesh_GetMaxBoneIndexCount(empty_vertex, 1, sizeof(empty_vertex), 2U) == 0);

  // 2. Indexed software fallback: second influence uses bone 31, and a new
  // pose must update both visible geometry and normals on the next frame.
  float bones[32 * 16] = {};
  for (int b = 0; b < 32; ++b) {
    bones[b * 16] = bones[b * 16 + 5] = bones[b * 16 + 10] = bones[b * 16 + 15] = 1.0f;
  }
  struct IndexedVertex { float pos[3]; float weight; uint32_t indices; float normal[3]; };
  IndexedVertex src = {{1.0f, 2.0f, 3.0f}, 0.25f, 0x00001f00U, {0.0f, 1.0f, 0.0f}};
  {
    const uintptr_t saved_dev = cl_globals::g_D3DDeviceGlobal;
    const uint32_t saved_blend = cl_globals::g_D3DVertexBlendEnable;
    const uint32_t saved_cap = cl_globals::g_SceneStageAltFlag;
    const uint32_t saved_pixel_mode = cl_globals::g_D3DTexPixelMode;
    void* device_table[100] = {};
    device_table[23] = reinterpret_cast<void*>(mock_dev_create_vb);
    device_table[24] = reinterpret_cast<void*>(mock_dev_create_ib);
    MockD3DDevice8 device = {device_table};
    cl_globals::g_D3DDeviceGlobal = reinterpret_cast<uintptr_t>(&device);
    cl_globals::g_D3DVertexBlendEnable = 1U;
    cl_globals::g_SceneStageAltFlag = 96U; // (96 - 24) / 3 = 24 matrices.
    cl_globals::g_D3DTexPixelMode = 0U;
    const uint16_t indices[3] = {};
    for (uint32_t last_bone : {23U, 24U, 31U}) {
      src.indices = last_bone << 8U;
      uint32_t sm[8] = {cl_ptr32_encode(&src), 1U, cl_ptr32_encode(indices), 3U,
                        0U, 0x1018U, 2U, sizeof(src)};
      uint32_t prim[17] = {};
      prim[15] = cl_ptr32_encode(sm);
      assert(CL_MeshPrim_CreateBuffers(prim, 0) == 1U);
      assert((prim[4] & 0x0eU) == (last_bone < 24U ? 0x0eU : 2U));
      auto* vb = cl_ptr32_decode<MockBufferObj>(prim[0]);
      auto* ib = cl_ptr32_decode<MockBufferObj>(prim[1]);
      assert(vb->data.size() == prim[6]);
      if (last_bone >= 24U) {
        const auto* vertices = reinterpret_cast<const float*>(vb->data.data());
        assert(vertices[0] == 1.0f && vertices[1] == 2.0f && vertices[2] == 3.0f);
        assert(vertices[4] == 1.0f); // Fallback must preserve the normal.
      }
      delete vb;
      delete ib;
    }
    cl_globals::g_D3DDeviceGlobal = saved_dev;
    cl_globals::g_D3DVertexBlendEnable = saved_blend;
    cl_globals::g_SceneStageAltFlag = saved_cap;
    cl_globals::g_D3DTexPixelMode = saved_pixel_mode;
    src.indices = 0x00001f00U;
  }
  float dst[6] = {};
  for (int frame = 1; frame <= 2; ++frame) {
    bones[31 * 16 + 12] = static_cast<float>(frame * 40);
    CL_D3D_SoftwareSkinAndXform(dst, 0x12U, sizeof(dst), &src, 0x1018U, sizeof(src),
                              1, bones, nullptr, nullptr, nullptr, 0, 0U);
    CL_D3D_WriteShadowMeshVerts(dst, 0x12U, sizeof(dst), &src, 0x1018U, sizeof(src), 1);
    assert(fabsf(dst[0] - (1.0f + frame * 30.0f)) < 1e-5f);
    assert(dst[1] == 2.0f && dst[2] == 3.0f && dst[4] == 1.0f);
  }

  // 3. Non-indexed software skinning must also refresh the shadow scratch.
  const float unindexed[7] = {2.0f, 3.0f, 4.0f, 0.5f, 0.0f, 1.0f, 0.0f};
  bones[12] = 10.0f;
  bones[16 + 12] = 30.0f;
  CL_D3D_SoftwareSkinAndXform(dst, 0x12U, sizeof(dst), unindexed, 0x16U, sizeof(unindexed),
                            1, bones, nullptr, nullptr, nullptr, 0, 0U);
  assert(dst[0] == 22.0f && dst[1] == 3.0f && dst[4] == 1.0f);
  memset(dst, 0, sizeof(dst));
  CL_D3D_WriteShadowMeshVerts(dst, 0x12U, sizeof(dst), nullptr, 0U, 0U, 1);
  assert(dst[0] == 22.0f && dst[1] == 3.0f && dst[4] == 1.0f);

  // 4. Coincident centers, different heights, touching and zero weights.
  uint8_t a[0x2000] = {}, b[0x2000] = {};
  float shape[8] = {5.0f, -10.0f, 10.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f};
  a[0x1e21] = b[0x1e21] = 1U;
  put32(a, 0x1e28U, cl_ptr32_encode(shape));
  put32(b, 0x1e28U, cl_ptr32_encode(shape));
  auto* pa = reinterpret_cast<float*>(a + 0x750U);
  auto* pb = reinterpret_cast<float*>(b + 0x750U);
  pa[1] = 3.0f;
  assert(CL_Actors_CheckAttackOverlap(a, b) == 1);
  // 0x005035a4 normalizes XYZ then clears Y: vertical-only difference
  // produces no horizontal push, rather than an invented +X direction.
  assert(pa[0] == 0.0f && pb[0] == 0.0f && pa[1] == 3.0f && pb[1] == 0.0f);
  assert(CL_Actors_CheckAttackOverlap(a, b) == 1);
  pa[0] = 10.0f;
  // Equality passes the original radius comparison, returns hit with zero push.
  assert(CL_Actors_CheckAttackOverlap(a, b) == 1);
  assert(pa[0] == 10.0f && pb[0] == 0.0f);
  pa[0] = 1.0f; pb[0] = 0.0f;
  assert(CL_Actors_CheckAttackOverlap(a, b) == 1);
  const float expected_sep = 1.0f + 9.0f * (1.0f / sqrtf(10.0f));
  assert(fabsf((pa[0] - pb[0]) - expected_sep) < 1e-5f && pa[1] == 3.0f && pb[1] == 0.0f);
  shape[3] = 0.0f; pa[0] = pb[0] = 0.0f;
  // Port-only logged zero denominator guard; no radius-as-weight fallback.
  assert(CL_Actors_CheckAttackOverlap(a, b) == 0);
  assert(isfinite(pa[0]) && isfinite(pb[0]));
  shape[0] = 0.0f; pa[0] = pb[0] = 0.0f;
  assert(CL_Actors_CheckAttackOverlap(a, b) == 0);
  shape[0] = 5.0f; pa[1] = 100.0f;
  assert(CL_Actors_CheckAttackOverlap(a, b) == 0);

  // 5. Original dec byte [eax+0x2bb] at 0x004fd719 (PickNextState)
  // and 0x004fd8ac (ClearTarget) wraps 0 -> 0xff, releasing one reservation.
  uint8_t desc[0xa4] = {};
  desc[3] = 1U;
  put32(a, 0x1dc8U, cl_ptr32_encode(desc));
  const uint32_t saved_allow = cl_globals::g_AlgAttackHitFlag;
  cl_globals::g_AlgAttackHitFlag = 1U;
  std::vector<uint8_t> saved_handles(sizeof(cl_globals::g_HudSpritePoolB));
  memcpy(saved_handles.data(), cl_globals::g_HudSpritePoolB, saved_handles.size());
  auto* handles = reinterpret_cast<uint8_t*>(cl_globals::g_HudSpritePoolB);
  const uint32_t handle = 0x101U;
  put32(handles, 4U + 8U, handle);
  put32(handles, 4U + 8U + 4U, cl_ptr32_encode(b));
  for (uint8_t count : {0U, 1U, 2U}) {
    b[0x2bb] = count;
    put32(a, 0x284U, handle);
    CL_Alg_PickNextState(a);
    assert(b[0x2bb] == static_cast<uint8_t>(count - 1U));
    assert(get32(a, 0x284U) == 0U);
    b[0x2bb] = count;
    put32(a, 0x284U, handle);
    CL_Alg_ClearTarget(a);
    assert(b[0x2bb] == static_cast<uint8_t>(count - 1U));
  }
  CL_Handle_Free(handle);
  put32(a, 0x284U, handle);
  CL_Alg_PickNextState(a);
  assert(get32(a, 0x284U) == 0U);
  memcpy(cl_globals::g_HudSpritePoolB, saved_handles.data(), saved_handles.size());
  cl_globals::g_AlgAttackHitFlag = saved_allow;

  // 6. All seven species / four Thanatos forms have usable descriptors.
  for (uint16_t slot = 0x20U; slot <= 0x2aU; ++slot) {
    const auto* d = static_cast<const uint32_t*>(CL_Legion_GetActorDesc(slot));
    assert(d != nullptr && d[20] != 0U && d[26] != 0U);
    const auto* init = cl_ptr32_decode<const uint32_t>(d[22]);
    const auto* tick = cl_ptr32_decode<const uint32_t>(d[23]);
    assert(init != nullptr && tick != nullptr && init[0] != 0U && tick[0] != 0U);
    if (slot == 0x22U) {
      assert(cl_ptr32_decode<void>(d[26]) == reinterpret_cast<void*>(CL_Legion_MaliceSpDisp0045fe40));
    }
  }
  assert(CL_Legion_GetActorDesc(0x1fU) == nullptr && CL_Legion_GetActorDesc(0x2bU) == nullptr);

  // 7. Chapter 2's E014 state, hit and special handlers all resolve.
  CL_Enemy_EnsureActorDescs();
  assert(CL_Enemy_CountUnresolvedHandlers(0x3bU) == 0U);

  // 8. Chapter 2 boss B009 (0x19 / 0x07) death handler uses %ebx == 1 (fade step = 1),
  // fades 0x80 -> 1 cleanly in 127 ticks, and advances to state 5 (CL_Enemy_FreeAndDrop).
  {
    std::vector<uint8_t> boss(0x2000U, 0U);
    boss[0x1daU] = 3U;
    boss[0x716U] = 1U;
    auto* p0_u8 = reinterpret_cast<uint8_t*>(cl_globals::g_Player0Buf);
    const uint8_t saved_p0_1e11 = p0_u8[0x1e11U];
    p0_u8[0x1e11U] = 0U;

    CL_Enemy_VA_0044c020(boss.data());
    int16_t fade = 0;
    int16_t fade_step = 0;
    memcpy(&fade, boss.data() + 0x1dcU, sizeof(fade));
    memcpy(&fade_step, boss.data() + 0x1deU, sizeof(fade_step));
    assert(boss[0x1daU] == 4U);
    assert(boss[0x1e48U] == 1U);
    assert(fade_step == 1);
    assert(fade == 0x7f);
    assert(boss[0x900U] == 0x7fU);
    assert(p0_u8[0x1e11U] == 1U);

    for (int tick = 0; tick < 126; ++tick) {
      CL_Enemy_VA_0044c020(boss.data());
    }
    memcpy(&fade, boss.data() + 0x1dcU, sizeof(fade));
    assert(fade == 1);
    assert(boss[0x900U] == 1U);
    assert(boss[0x1e10U] == 2U);
    assert(boss[0x1daU] == 5U);
    p0_u8[0x1e11U] = saved_p0_1e11;
  }

  printf("[test] Regression 7 (packed bones >24, animated SW skin/shadows, anti-stuck, aggro, 7 Legions, E014, B009 death) OK!\n");
}
