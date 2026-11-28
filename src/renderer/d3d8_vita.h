#pragma once
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>

namespace cl_vita {

/** D3D8-compatible vertex layout matching Chaos Legion FVF streams (36 bytes). */
struct CLVertex {
  float x, y, z;
  float nx, ny, nz;
  uint32_t diffuse_abgr;
  float u, v;
};

/** GPU hardware-skinned vertex layout (68 bytes: 4-bone weights + F32 bone*3 indices). */
struct CLSkinnedVertex {
  float x, y, z;
  float nx, ny, nz;
  uint32_t diffuse_abgr;
  float u, v;
  float w0, w1, w2, w3;
  float bi0, bi1, bi2, bi3;
};

static_assert(sizeof(CLVertex) == 36U, "CLVertex must be 36 bytes");
static_assert(sizeof(CLSkinnedVertex) == 68U, "CLSkinnedVertex must be 68 bytes");
static_assert(offsetof(CLSkinnedVertex, x) == 0U, "CLSkinnedVertex::x offset");
static_assert(offsetof(CLSkinnedVertex, nx) == 12U, "CLSkinnedVertex::nx offset");
static_assert(offsetof(CLSkinnedVertex, diffuse_abgr) == 24U, "CLSkinnedVertex::diffuse_abgr offset");
static_assert(offsetof(CLSkinnedVertex, u) == 28U, "CLSkinnedVertex::u offset");
static_assert(offsetof(CLSkinnedVertex, w0) == 36U, "CLSkinnedVertex::w0 offset");
static_assert(offsetof(CLSkinnedVertex, bi0) == 52U, "CLSkinnedVertex::bi0 offset");

/** D3D8-compatible texture wrapper backed by a vitaGL GLuint texture. */
struct CLTexture {
  uint32_t gl_id;
  uint32_t width;
  uint32_t height;
  bool valid;
  bool is_opaque;
  uint8_t fmt_bpp; // 2 = RGB565/RGBA5551, 4 = RGBA8888
};

/** Subset of D3DRENDERSTATETYPE mapped from ChaosLegion.exe (*DAT_00b4dbd0). */
enum D3DRenderState {
  CL_RS_ZENABLE = 7,
  CL_RS_ZWRITEENABLE = 14,
  CL_RS_ALPHATESTENABLE = 15,
  CL_RS_SRCBLEND = 19,
  CL_RS_DESTBLEND = 20,
  CL_RS_CULLMODE = 22,
  CL_RS_ZFUNC = 23,
  CL_RS_ALPHAREF = 24,
  CL_RS_ALPHAFUNC = 25,
  CL_RS_ALPHABLENDENABLE = 27,
  CL_RS_FOGENABLE = 28,
  CL_RS_FOGCOLOR = 34,
  CL_RS_FOGSTART = 36,
  CL_RS_FOGEND = 37,
  CL_RS_LIGHTING = 137,
  CL_RS_AMBIENT = 139,
  CL_RS_COLORVERTEX = 141,
};

/** Set D3D8 Stage 0 ColorOp multiplier (1.0f for MODULATE, 2.0f for MODULATE2X). */
void d3d8_set_color_scale(float scale);

/** Set extra lighting terms (ambient RGB + emissive scalar, color_vertex_mat, 2D unlit flag). */
void d3d8_set_lighting_env(const float* ambient_rgb, float emissive_avg, bool lighting, bool color_vertex_mat);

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

} // namespace cl_vita
