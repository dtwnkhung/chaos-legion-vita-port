#pragma once
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>

namespace cl_vita {

/** The fog-free fragment shader is valid only for this blended effects path.
 *  Cached render states use -1 for unknown; require explicit blend-on/write-off. */
inline bool d3d8_use_blended_no_fog_shader(bool is_skinned, bool use_vertex_color,
                                          int fs_kind, float fog_enable,
                                          int blend, int zwrite) {
  return !is_skinned && use_vertex_color && fs_kind == 0 && fog_enable == 0.0f &&
         blend == 1 && zwrite == 0;
}

/** D3D8-compatible vertex layout matching Chaos Legion FVF streams (44 bytes: UV0 + UV1). */
struct CLVertex {
  float x, y, z;
  float nx, ny, nz;
  uint32_t diffuse_abgr;
  float u, v;
  float u1, v1;
};

/** GPU hardware-skinned vertex layout (76 bytes: 4-bone weights + F32 bone*3 indices + UV1). */
struct CLSkinnedVertex {
  float x, y, z;
  float nx, ny, nz;
  uint32_t diffuse_abgr;
  float u, v;
  float w0, w1, w2, w3;
  float bi0, bi1, bi2, bi3;
  float u1, v1;
};

static_assert(sizeof(CLVertex) == 44U, "CLVertex must be 44 bytes");
static_assert(offsetof(CLVertex, u1) == 36U, "CLVertex::u1 offset");
static_assert(sizeof(CLSkinnedVertex) == 76U, "CLSkinnedVertex must be 76 bytes");
static_assert(offsetof(CLSkinnedVertex, x) == 0U, "CLSkinnedVertex::x offset");
static_assert(offsetof(CLSkinnedVertex, nx) == 12U, "CLSkinnedVertex::nx offset");
static_assert(offsetof(CLSkinnedVertex, diffuse_abgr) == 24U, "CLSkinnedVertex::diffuse_abgr offset");
static_assert(offsetof(CLSkinnedVertex, u) == 28U, "CLSkinnedVertex::u offset");
static_assert(offsetof(CLSkinnedVertex, w0) == 36U, "CLSkinnedVertex::w0 offset");
static_assert(offsetof(CLSkinnedVertex, bi0) == 52U, "CLSkinnedVertex::bi0 offset");
static_assert(offsetof(CLSkinnedVertex, u1) == 68U, "CLSkinnedVertex::u1 offset");

/** D3D8-compatible texture wrapper backed by a vitaGL GLuint texture. */
struct CLTexture {
  uint32_t gl_id;
  uint32_t width;
  uint32_t height;
  bool valid;
  bool is_opaque;
  uint8_t fmt_bpp; // 2 = RGB565/RGBA5551, 4 = RGBA8888
  uint8_t wrap_u;  // cached D3DTADDRESS_* (1=WRAP,2=MIRROR,3=CLAMP,4=BORDER)
  uint8_t wrap_v;  // cached D3DTADDRESS_*
  uint8_t min_f;   // cached D3DTEXF_* (1=POINT,2=LINEAR)
  uint8_t mag_f;   // cached D3DTEXF_*
};

/** Pure host-testable 2-unit GL texture binding + sampler tracker shared by d3d8_vita.cpp and unit tests.
 *  Keeps bound_id[stage], bound_ptr[stage], and GL unit bindings in strict lockstep, actively unbinds
 *  deleted textures before glDeleteTextures, and always restores active texture unit to 0. */
struct CLGLTexBindingState {
  uint32_t bound_id[2] = { 0xffffffffU, 0xffffffffU };
  CLTexture* bound_ptr[2] = { nullptr, nullptr };

  void reset() {
    bound_id[0] = 0xffffffffU;
    bound_id[1] = 0xffffffffU;
    bound_ptr[0] = nullptr;
    bound_ptr[1] = nullptr;
  }

  template <typename GlOps>
  bool bind_stage(uint32_t stage, const CLTexture* tex, CLTexture* fallback, GlOps&& gl) {
    if (stage >= 2U) return false;
    const bool has = (tex && tex->valid && tex->gl_id != 0U);
    CLTexture* chosen = has ? const_cast<CLTexture*>(tex)
                            : ((fallback && fallback->valid && fallback->gl_id != 0U) ? fallback : nullptr);
    const uint32_t target = chosen ? chosen->gl_id : 0U;
    bool did_bind = false;
    if (bound_id[stage] != target) {
      gl.active_texture(stage);
      gl.bind_texture(target);
      if (stage != 0U) gl.active_texture(0U);
      bound_id[stage] = target;
      did_bind = true;
    }
    bound_ptr[stage] = chosen;
    return did_bind;
  }

  template <typename GlOps>
  void on_create_unit0(uint32_t new_gl_id, GlOps&& gl) {
    gl.active_texture(0U);
    gl.bind_texture(new_gl_id);
    bound_id[0] = new_gl_id;
    bound_ptr[0] = nullptr;
  }

  template <typename GlOps>
  void on_destroy(CLTexture* tex, CLTexture* fallback, GlOps&& gl, bool& cleared_s0, bool& cleared_s1) {
    cleared_s0 = false;
    cleared_s1 = false;
    const uint32_t id = tex ? tex->gl_id : 0U;
    CLTexture* fb = (fallback && fallback != tex && fallback->valid && fallback->gl_id != 0U) ? fallback : nullptr;
    const uint32_t fb_id = fb ? fb->gl_id : 0U;
    for (uint32_t stage = 0U; stage < 2U; ++stage) {
      if ((id != 0U && bound_id[stage] == id) || (tex && bound_ptr[stage] == tex)) {
        gl.active_texture(stage);
        gl.bind_texture(fb_id);
        if (stage != 0U) gl.active_texture(0U);
        bound_id[stage] = fb_id;
        bound_ptr[stage] = fb;
        if (stage == 0U) cleared_s0 = true;
        else cleared_s1 = true;
      }
    }
  }

  template <typename GlOps>
  void apply_sampler(uint32_t stage, uint8_t addr_u, uint8_t addr_v, uint8_t min_f, uint8_t mag_f, GlOps&& gl) {
    if (stage >= 2U) return;
    CLTexture* t = bound_ptr[stage];
    if (!t || !t->valid || t->gl_id == 0U || bound_id[stage] != t->gl_id) return;
    if (t->wrap_u == addr_u && t->wrap_v == addr_v && t->min_f == min_f && t->mag_f == mag_f) {
      return;
    }
    gl.active_texture(stage);
    if (t->wrap_u != addr_u) {
      gl.set_wrap_s(addr_u);
      t->wrap_u = addr_u;
    }
    if (t->wrap_v != addr_v) {
      gl.set_wrap_t(addr_v);
      t->wrap_v = addr_v;
    }
    if (t->min_f != min_f) {
      gl.set_min_filter(min_f);
      t->min_f = min_f;
    }
    if (t->mag_f != mag_f) {
      gl.set_mag_filter(mag_f);
      t->mag_f = mag_f;
    }
    if (stage != 0U) gl.active_texture(0U);
  }
};

/** Subset of D3DRENDERSTATETYPE mapped from ChaosLegion.exe (*DAT_00b4dbd0). */
enum D3DRenderState {
  CL_RS_ZENABLE = 7,
  CL_RS_FILLMODE = 8,
  CL_RS_SHADEMODE = 9,
  CL_RS_ZWRITEENABLE = 14,
  CL_RS_ALPHATESTENABLE = 15,
  CL_RS_LASTPIXEL = 16,
  CL_RS_SRCBLEND = 19,
  CL_RS_DESTBLEND = 20,
  CL_RS_CULLMODE = 22,
  CL_RS_ZFUNC = 23,
  CL_RS_ALPHAREF = 24,
  CL_RS_ALPHAFUNC = 25,
  CL_RS_DITHERENABLE = 26,
  CL_RS_ALPHABLENDENABLE = 27,
  CL_RS_FOGENABLE = 28,
  CL_RS_SPECULARENABLE = 29,
  CL_RS_FOGCOLOR = 34,
  CL_RS_FOGSTART = 36,
  CL_RS_FOGEND = 37,
  CL_RS_ZBIAS = 47,
  CL_RS_TEXTUREFACTOR = 60,
  CL_RS_LIGHTING = 137,
  CL_RS_AMBIENT = 139,
  CL_RS_COLORVERTEX = 141,
  CL_RS_NORMALIZENORMALS = 143,
  CL_RS_DIFFUSEMATERIALSOURCE = 145,
  CL_RS_SPECULARMATERIALSOURCE = 146,
  CL_RS_AMBIENTMATERIALSOURCE = 147,
  CL_RS_EMISSIVEMATERIALSOURCE = 148,
  CL_RS_VERTEXBLEND = 151,
};

/** Set D3D8 Stage 0 ColorOp multiplier (1.0f for MODULATE, 2.0f for MODULATE2X). */
void d3d8_set_color_scale(float scale);

/** Set extra lighting terms (ambient RGB + emissive scalar, color_vertex_mat, 2D unlit flag). */
void d3d8_set_lighting_env(const float* ambient_rgb, float emissive_avg, bool lighting, bool color_vertex_mat);

/** Set per-channel D3D8 material source routing (D3DRS_DIFFUSE/AMBIENT/EMISSIVE MATERIALSOURCE). */
void d3d8_set_material_sources(bool use_vtx_diff, bool use_vtx_amb, bool use_vtx_emis);

/** Set D3D8 sampler state (ADDRESSU/V, MIN/MAG/MIPFILTER) for stage 0 or 1. */
void d3d8_set_sampler_state(uint32_t stage, uint32_t addr_u, uint32_t addr_v,
                            uint32_t min_f, uint32_t mag_f, uint32_t mip_f);

/** Set D3D8 Stage 0 alpha mode & Stage 1 combiner (alpha_use_tex: 1=tex*vtx or tex, 0=vtx only;
 *  s1_color_op: 0=off, 4=MODULATE, 5=MODULATE2X, 7=ADD, 8=ADDSIGNED, 24=DOTPRODUCT3). */
void d3d8_set_tss_combiner(bool s0_alpha_use_tex, uint32_t s1_color_op,
                           bool s1_arg1_comp, uint32_t s1_alpha_op);

/** Set D3D8 Stage 0/1 VS mode flags (bit 0 = SELECTARG1(TEXTURE) rgb=1, bit 1 = ALPHAOP=SELECTARG1(TEXTURE) a=1,
 *  bit 2 = Stage 0 TEXCOORDINDEX!=0 -> UV1, bit 3 = Stage 1 TEXCOORDINDEX!=0 -> UV1). */
void d3d8_set_s0_mode(uint32_t s0_mode);

/** Subset of D3DTRANSFORMSTATETYPE. */
enum D3DTransformState {
  CL_TS_VIEW = 2,
  CL_TS_PROJECTION = 3,
  CL_TS_WORLD = 256,
};

/** Initialize vitaGL renderer and compile Chaos Legion Cg shaders. */
bool renderer_init(int width, int height);

/** Begin frame with color/depth clear. */
void renderer_begin_frame(float r, float g, float b, float a);

/** Selective D3D8 clear (D3DCLEAR_TARGET=1, D3DCLEAR_ZBUFFER=2). */
void d3d8_clear(uint32_t flags, float r, float g, float b, float a, float z);

/** Swap buffers via vitaGL. */
void renderer_end_frame();

/** Shutdown vitaGL renderer and shader programs. */
void renderer_shutdown();

/** Mirror IDirect3DDevice8::SetVertexShaderConstant(reg, data, count). Supports c0..c95 (c24..c95 = bones). */
void d3d8_set_vs_constant(uint32_t start_reg, const float* data, uint32_t vec4_count);

/** Mirror IDirect3DDevice8::SetRenderState(state, value). */
void d3d8_set_render_state(uint32_t state, uint32_t value);

/** Mirror IDirect3DDevice8::SetTexture(stage, tex). */
void d3d8_set_texture(uint32_t stage, const CLTexture* tex);

/** Upload RGBA8888 pixel buffer into a vitaGL texture (auto-selects RGB565/RGBA5551 when allow_16bit=true). */
CLTexture d3d8_create_texture_rgba(uint32_t width, uint32_t height, const uint8_t* rgba, bool allow_16bit = true);

/** Update an existing RGBA8888 vitaGL texture in-place while keeping GL texture-unit tracking synchronized. */
void d3d8_update_texture_rgba(CLTexture* tex, const uint8_t* rgba);

/** Release a vitaGL texture. */
void d3d8_destroy_texture(CLTexture* tex);

/** Cached static GPU mesh (VBO + IBO in vitaGL VRAM) to avoid re-streaming stage/character meshes. */
struct CLStaticMeshGPU {
  uint32_t vbo_id;
  uint32_t ibo_id;
  uint32_t index_count;
  uint8_t max_bone_vec4; // max referenced bone vec4 end (multiple of 3 in [3..72]; 0 if unskinned)
  bool valid;
  bool is_skinned;
  bool verts_opaque;
};

/** Upload unskinned vertex and uint16 index buffers into static vitaGL VBO/IBO objects. */
CLStaticMeshGPU d3d8_upload_static_mesh(const CLVertex* vertices, uint32_t vertex_count,
                                        const uint16_t* indices, uint32_t index_count);

/** Upload GPU-skinned vertex and uint16 index buffers into static vitaGL VBO/IBO objects. */
CLStaticMeshGPU d3d8_upload_static_skinned_mesh(const CLSkinnedVertex* vertices, uint32_t vertex_count,
                                                const uint16_t* indices, uint32_t index_count,
                                                uint32_t max_bone_vec4 = 0U);

/** Draw a cached static GPU mesh (unskinned or GPU-skinned) bound via VBO/IBO. */
void d3d8_draw_static_mesh(const CLStaticMeshGPU& mesh, bool use_vertex_color);

/** Destroy GPU VBO/IBO buffers associated with a CLStaticMeshGPU. */
void d3d8_destroy_static_mesh(CLStaticMeshGPU* mesh);

/** Mirror IDirect3DDevice8::DrawIndexedPrimitive(D3DPT_TRIANGLELIST, ...). */
void d3d8_draw_indexed_triangles(const CLVertex* vertices, uint32_t vertex_count,
                                 const uint16_t* indices, uint32_t index_count,
                                 bool use_vertex_color);

/** Draw dynamic GPU-skinned indexed triangles (fallback if static VBO cache is full or morphing). */
void d3d8_draw_skinned_triangles(const CLSkinnedVertex* vertices, uint32_t vertex_count,
                                 const uint16_t* indices, uint32_t index_count,
                                 bool use_vertex_color, uint32_t max_bone_vec4 = 72U);

/** Mirror IDirect3DDevice8::DrawPrimitiveUP without index buffer overhead. */
void d3d8_draw_primitives_up(uint32_t d3d_prim_type, const CLVertex* vertices,
                             uint32_t vertex_count, bool use_vertex_color);

// vitaGL glDrawArrays reads through a fixed 0xC000-entry (49,152) built-in index buffer.
// Exceeding it in NO_DEBUG builds silently reads past the buffer. Split larger draws safely.
static constexpr uint32_t kVitaGLMaxDrawArraysVerts = 0xC000U;

struct CLDrawArraysChunk {
  uint32_t start;
  uint32_t count;
  uint32_t next_start;
};

static inline CLDrawArraysChunk d3d8_next_draw_arrays_chunk(uint32_t d3d_prim_type,
                                                            uint32_t start,
                                                            uint32_t total_verts) {
  if (start >= total_verts) return CLDrawArraysChunk{ start, 0U, total_verts };
  const uint32_t rem = total_verts - start;
  if (rem <= kVitaGLMaxDrawArraysVerts) {
    return CLDrawArraysChunk{ start, rem, total_verts };
  }
  switch (d3d_prim_type) {
    case 2U: { // D3DPT_LINELIST (multiple of 2)
      constexpr uint32_t kStep = kVitaGLMaxDrawArraysVerts & ~1U;
      return CLDrawArraysChunk{ start, kStep, start + kStep };
    }
    case 3U: { // D3DPT_LINESTRIP (overlap last vertex)
      constexpr uint32_t kCnt = kVitaGLMaxDrawArraysVerts;
      return CLDrawArraysChunk{ start, kCnt, start + (kCnt - 1U) };
    }
    case 4U: { // D3DPT_TRIANGLELIST (0xC000 = 49152 is divisible by 3)
      constexpr uint32_t kStep = (kVitaGLMaxDrawArraysVerts / 3U) * 3U;
      return CLDrawArraysChunk{ start, kStep, start + kStep };
    }
    case 5U: { // D3DPT_TRIANGLESTRIP (even advance preserves winding with 2-vertex overlap)
      constexpr uint32_t kCnt = kVitaGLMaxDrawArraysVerts;
      return CLDrawArraysChunk{ start, kCnt, start + (kCnt - 2U) };
    }
    case 6U: // D3DPT_TRIANGLEFAN (cannot advance origin cleanly; clamp safely to 0xC000)
    default:
      return CLDrawArraysChunk{ start, kVitaGLMaxDrawArraysVerts, total_verts };
  }
}

/** Per-frame GL driver telemetry counters for [PERF] logging. */
struct CLPerfGLStats {
  uint32_t prog_switches;
  uint32_t tex_binds;
  uint32_t uniform_uploads;
  uint32_t hw_skin_draws;
  uint32_t hsr_opaque_draws;
  uint32_t tex_cnt_565;
  uint32_t tex_cnt_5551;
  uint32_t tex_cnt_8888;
};
void d3d8_get_and_reset_gl_stats(CLPerfGLStats* out);

/** Read back backbuffer RGBA8 pixels before swap (for automated Vita3K test verification). */
bool d3d8_readback_rgba(uint8_t* dst_rgba, int width, int height);

/** Log structured RAM/VRAM/PHYCONT/Newlib heap memory telemetry. */
void renderer_log_memory_stats(const char* tag);

/** Release transient texture-conversion scratch memory (called on stage transitions). */
void renderer_trim_scratch(void);

} // namespace cl_vita
