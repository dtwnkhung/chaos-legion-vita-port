#pragma once

namespace cl_vita {

// ============================================================================
// Native PS Vita SceShaccCg Shaders (GL_CG_VERTEX_SHADER_EXT / GL_CG_FRAGMENT_SHADER_EXT)
// ============================================================================
// Design invariants for real SGX543MP4+ / SceGxm hardware:
// 1. Native Cg compiles immediately in glCompileShader(), bypassing vitaGL's
//    VGL_MODE_POSTPONED deferral. VS compiles with strict FP32/INT32
//    (fastprecision=OFF, fastint=OFF); FS compiles with fastprecision=OFF
//    (so float4 uniforms stay 16-byte F32) while using explicit half/half3/half4
//    ALU + fastmath=ON for full SGX543MP4+ FP16 pixel throughput.
// 2. Every uniform in every VS and FS is float4 or float4x4 with ALL 4 components
//    live (ZERO scalar uniforms, ZERO dead trailing lanes) so SceShaccCg never
//    shrinks a uniform below 16 B, u_bones[72] starts on a 16-byte boundary (byte 64),
//    and every shader's default uniform buffer size is strictly a multiple of 16 bytes
//    for vitaGL's shared vglReserveUniformCircularPoolBuffer().
// 3. u_wvp is uploaded row-major via glUniformMatrix4fv(..., GL_FALSE); native Cg
//    uses mul(float4(pos, 1.0f), u_wvp) matching D3D8 row-vector convention.
// 4. Varyings bind to TEXCOORD0/1/2 (NOT COLOR0) so v_color.rgb pre-multiplied by
//    MODULATE2X (range [0..2]) is never clamped to [0..1] by SGX543 interpolators.
// 5. Skinned bone indices arrive as F32 (GL_FLOAT, never U8) and are clamped to
//    [0, 69] via int(clamp(floor(in_bone_idx.* + 0.5f), 0.0f, 69.0f)) so i+2 <= 71.
// ============================================================================

// Unskinned native Cg vertex shader (160 B uniform buffer = 10 x 16 B, FP32/INT32):
inline constexpr const char* kVsStandardCg = R"(
void main(
    float3 in_pos    : POSITION,
    float3 in_normal : NORMAL,
    float4 in_color  : COLOR0,
    float2 in_uv0    : TEXCOORD0,
    float2 in_uv1    : TEXCOORD1,
    uniform float4x4 u_wvp,
    uniform float4   u_c04_diffuse,
    uniform float4   u_c06_ambient,
    uniform float4   u_c08_light_dir,
    uniform float4   u_c09_light_color,
    uniform float4   u_emissive_flags,
    uniform float4   u_vtx_flags,
    out float4 o_pos   : POSITION,
    out float4 v_color : TEXCOORD0,
    out float2 v_uv0   : TEXCOORD1,
    out float  v_fog   : TEXCOORD2,
    out float2 v_uv1   : TEXCOORD3)
{
    float4 pos_clip = mul(float4(in_pos, 1.0f), u_wvp);
    o_pos = pos_clip;

    float lighting_en = u_emissive_flags.x;
    float s0_mode     = u_emissive_flags.y;
    float has_diff    = u_vtx_flags.x;
    float use_v_diff  = u_vtx_flags.y;
    float use_v_amb   = u_vtx_flags.z;
    float use_v_emis  = u_vtx_flags.w;
    float3 mat_diff   = lerp(u_c04_diffuse.rgb, in_color.rgb, use_v_diff);
    float3 mat_amb    = lerp(float3(1.0f, 1.0f, 1.0f), in_color.rgb, use_v_amb);
    float3 mat_emis   = lerp(u_c06_ambient.www, in_color.rgb, use_v_emis);
    float  lit_a      = lerp(u_c04_diffuse.a, in_color.a, use_v_diff);
    float  unlit_a    = lerp(u_c04_diffuse.a, in_color.a, has_diff);
    float  out_a      = lerp(unlit_a, lit_a, lighting_en);

    float  n2    = dot(in_normal, in_normal);
    float3 n     = (n2 > 1e-8f) ? (in_normal * rsqrt(n2)) : float3(0.0f, 1.0f, 0.0f);
    float  ndotl = max(dot(n, u_c08_light_dir.xyz), 0.0f);

    float3 lit_rgb   = saturate(mat_emis + u_c06_ambient.rgb * mat_amb
                                + mat_diff * u_c09_light_color.rgb * ndotl);
    float3 unlit_rgb = lerp(u_c04_diffuse.rgb, in_color.rgb, has_diff);
    float3 base_rgb  = lerp(unlit_rgb, lit_rgb, lighting_en);
    float  b0_tmp     = s0_mode * 0.5f;
    float  force_rgb1 = step(0.25f, frac(b0_tmp));
    float  b1_tmp     = floor(b0_tmp) * 0.5f;
    float  force_a1   = step(0.25f, frac(b1_tmp));
    float  b2_tmp     = floor(b1_tmp) * 0.5f;
    float  s0_uv_sel  = step(0.25f, frac(b2_tmp));
    float  s1_uv_sel  = step(0.5f, floor(b2_tmp));
    base_rgb = lerp(base_rgb, float3(1.0f, 1.0f, 1.0f), force_rgb1);
    out_a    = lerp(out_a, 1.0f, force_a1);
    v_color = float4(base_rgb * u_c09_light_color.w, saturate(out_a));
    v_uv0   = lerp(in_uv0, in_uv1, s0_uv_sel);
    v_uv1   = lerp(in_uv0, in_uv1, s1_uv_sel);

    float fog_raw = saturate((u_emissive_flags.w - pos_clip.w) * u_emissive_flags.z);
    v_fog = lerp(1.0f, fog_raw, u_c08_light_dir.w);
}
)";

// Hardware GPU matrix-palette skinned native Cg vertex shader (24 bones x 3 float4 rows = u_bones[72]):
// Uniform buffer: u_wvp (64 B) + u_bones[72] (1152 B at offset 64 = 0 mod 16) + 6 x float4 (96 B)
//               = 1312 B (82 x 16 B, strictly 0 mod 16).
// Mirrors ChaosLegion.exe D3DX8 vs.1.1 shaders (c24..c95 = transposed 3x4 bone matrices).
// Blends 3x4 matrix rows first (6 dots instead of 24) and early-outs when weights.y/z/w == 0.
inline constexpr const char* kVsSkinnedCg = R"(
void main(
    float3 in_pos      : POSITION,
    float3 in_normal   : NORMAL,
    float4 in_color    : COLOR0,
    float2 in_uv0      : TEXCOORD0,
    float2 in_uv1      : TEXCOORD3,
    float4 in_weights  : TEXCOORD1,
    float4 in_bone_idx : TEXCOORD2,
    uniform float4x4 u_wvp,
    uniform float4   u_bones[72],
    uniform float4   u_c04_diffuse,
    uniform float4   u_c06_ambient,
    uniform float4   u_c08_light_dir,
    uniform float4   u_c09_light_color,
    uniform float4   u_emissive_flags,
    uniform float4   u_vtx_flags,
    out float4 o_pos   : POSITION,
    out float4 v_color : TEXCOORD0,
    out float2 v_uv0   : TEXCOORD1,
    out float  v_fog   : TEXCOORD2,
    out float2 v_uv1   : TEXCOORD3)
{
    int i0 = int(clamp(floor(in_bone_idx.x + 0.5f), 0.0f, 69.0f));
    float4 b0 = u_bones[i0 + 0] * in_weights.x;
    float4 b1 = u_bones[i0 + 1] * in_weights.x;
    float4 b2 = u_bones[i0 + 2] * in_weights.x;
    if (in_weights.y > 0.0f) {
        int i1 = int(clamp(floor(in_bone_idx.y + 0.5f), 0.0f, 69.0f));
        b0 += u_bones[i1 + 0] * in_weights.y;
        b1 += u_bones[i1 + 1] * in_weights.y;
        b2 += u_bones[i1 + 2] * in_weights.y;
        if (in_weights.z > 0.0f) {
            int i2 = int(clamp(floor(in_bone_idx.z + 0.5f), 0.0f, 69.0f));
            b0 += u_bones[i2 + 0] * in_weights.z;
            b1 += u_bones[i2 + 1] * in_weights.z;
            b2 += u_bones[i2 + 2] * in_weights.z;
            if (in_weights.w > 0.0f) {
                int i3 = int(clamp(floor(in_bone_idx.w + 0.5f), 0.0f, 69.0f));
                b0 += u_bones[i3 + 0] * in_weights.w;
                b1 += u_bones[i3 + 1] * in_weights.w;
                b2 += u_bones[i3 + 2] * in_weights.w;
            }
        }
    }

    float4 p4 = float4(in_pos, 1.0f);
    float3 spos = float3(dot(p4, b0), dot(p4, b1), dot(p4, b2));
    float3 snrm = float3(dot(in_normal, b0.xyz), dot(in_normal, b1.xyz), dot(in_normal, b2.xyz));

    float4 pos_clip = mul(float4(spos, 1.0f), u_wvp);
    o_pos = pos_clip;

    float lighting_en = u_emissive_flags.x;
    float s0_mode     = u_emissive_flags.y;
    float has_diff    = u_vtx_flags.x;
    float use_v_diff  = u_vtx_flags.y;
    float use_v_amb   = u_vtx_flags.z;
    float use_v_emis  = u_vtx_flags.w;
    float3 mat_diff   = lerp(u_c04_diffuse.rgb, in_color.rgb, use_v_diff);
    float3 mat_amb    = lerp(float3(1.0f, 1.0f, 1.0f), in_color.rgb, use_v_amb);
    float3 mat_emis   = lerp(u_c06_ambient.www, in_color.rgb, use_v_emis);
    float  lit_a      = lerp(u_c04_diffuse.a, in_color.a, use_v_diff);
    float  unlit_a    = lerp(u_c04_diffuse.a, in_color.a, has_diff);
    float  out_a      = lerp(unlit_a, lit_a, lighting_en);

    float  n2    = dot(snrm, snrm);
    float3 n     = (n2 > 1e-8f) ? (snrm * rsqrt(n2)) : float3(0.0f, 1.0f, 0.0f);
    float  ndotl = max(dot(n, u_c08_light_dir.xyz), 0.0f);

    float3 lit_rgb   = saturate(mat_emis + u_c06_ambient.rgb * mat_amb
                                + mat_diff * u_c09_light_color.rgb * ndotl);
    float3 unlit_rgb = lerp(u_c04_diffuse.rgb, in_color.rgb, has_diff);
    float3 base_rgb  = lerp(unlit_rgb, lit_rgb, lighting_en);
    float  b0_tmp     = s0_mode * 0.5f;
    float  force_rgb1 = step(0.25f, frac(b0_tmp));
    float  b1_tmp     = floor(b0_tmp) * 0.5f;
    float  force_a1   = step(0.25f, frac(b1_tmp));
    float  b2_tmp     = floor(b1_tmp) * 0.5f;
    float  s0_uv_sel  = step(0.25f, frac(b2_tmp));
    float  s1_uv_sel  = step(0.5f, floor(b2_tmp));
    base_rgb = lerp(base_rgb, float3(1.0f, 1.0f, 1.0f), force_rgb1);
    out_a    = lerp(out_a, 1.0f, force_a1);
    v_color = float4(base_rgb * u_c09_light_color.w, saturate(out_a));
    v_uv0   = lerp(in_uv0, in_uv1, s0_uv_sel);
    v_uv1   = lerp(in_uv0, in_uv1, s1_uv_sel);

    float fog_raw = saturate((u_emissive_flags.w - pos_clip.w) * u_emissive_flags.z);
    v_fog = lerp(1.0f, fog_raw, u_c08_light_dir.w);
}
)";

// Blended, unskinned vertex-color effects with fog and depth writes disabled.
// Explicit half4 input preserves the measured SGX543 FP16 pixel throughput.
inline constexpr const char* kFsBlendedNoFogCg = R"(
float4 main(
    half4  v_color : TEXCOORD0,
    float2 v_uv0   : TEXCOORD1,
    uniform sampler2D u_tex0 : TEXUNIT0) : COLOR
{
    half4 texel = (half4)tex2D(u_tex0, v_uv0);
    return float4(saturate(texel.rgb * v_color.rgb), texel.a * v_color.a);
}
)";

// Ultra-fast opaque/blended native Cg fragment shader with NO discard so SGX543MP4+ TBDR Early-Z / HSR stays active.
// Always samples u_tex0 (1x1 white texture bound when untextured); color_scale & fog_enable pre-folded in VS.
// Uniform buffer: 16 B (1 x float4 F32, all 4 lanes live: rgb=fog, w=1.0 alpha scale, strictly 0 mod 16).
// Pixel ALU uses explicit half/half3/half4 for 2x SGX543 FP16 USSE throughput.
inline constexpr const char* kFsOpaqueCg = R"(
float4 main(
    float4 v_color : TEXCOORD0,
    float2 v_uv0   : TEXCOORD1,
    float  v_fog   : TEXCOORD2,
    uniform sampler2D u_tex0 : TEXUNIT0,
    uniform float4 u_fog_color) : COLOR
{
    half4 texel = (half4)tex2D(u_tex0, v_uv0);
    half3 rgb = saturate(texel.rgb * (half3)v_color.rgb);
    rgb = lerp((half3)u_fog_color.rgb, rgb, (half)v_fog);
    return float4(rgb, texel.a * (half)v_color.a * (half)u_fog_color.w);
}
)";

// Fast cutout native Cg fragment shader for D3DCMP_GREATER alpha-test (99% of alpha-tested meshes).
// Discards before fog ALU; packs alpha threshold into u_fog_color.w so uniform buffer is only 16 B (0 mod 16).
inline constexpr const char* kFsAlphaGreaterCg = R"(
float4 main(
    float4 v_color : TEXCOORD0,
    float2 v_uv0   : TEXCOORD1,
    float  v_fog   : TEXCOORD2,
    uniform sampler2D u_tex0 : TEXUNIT0,
    uniform float4 u_fog_color) : COLOR
{
    half4 texel = (half4)tex2D(u_tex0, v_uv0);
    float a = (float)texel.a * v_color.a;
    if (a <= u_fog_color.w) {
        discard;
    }
    half3 rgb = saturate(texel.rgb * (half3)v_color.rgb);
    rgb = lerp((half3)u_fog_color.rgb, rgb, (half)v_fog);
    return float4(rgb, (half)a);
}
)";

// Multi-stage TSS opaque/blended native Cg fragment shader with NO discard so SGX543MP4+ TBDR
// Hardware HSR / Early-Z remains active on opaque Stage-1 meshes (lightmaps, env maps, shadows).
// Uniform buffer: 32 B (2 x float4 F32: u_fog_color, u_tss_mode, all 8 lanes live, strictly 0 mod 16).
inline constexpr const char* kFsTssOpaqueCg = R"(
float4 main(
    float4 v_color : TEXCOORD0,
    float2 v_uv0   : TEXCOORD1,
    float  v_fog   : TEXCOORD2,
    float2 v_uv1   : TEXCOORD3,
    uniform sampler2D u_tex0 : TEXUNIT0,
    uniform sampler2D u_tex1 : TEXUNIT1,
    uniform float4 u_fog_color,
    uniform float4 u_tss_mode) : COLOR
{
    half4 texel = (half4)tex2D(u_tex0, v_uv0);
    half s0_a = lerp(1.0h, texel.a, (half)u_tss_mode.x);
    half a = s0_a * (half)v_color.a * (half)u_fog_color.w;
    half3 rgb = saturate(texel.rgb * (half3)v_color.rgb);
    if (u_tss_mode.y > 0.5f) {
        half4 t1 = (half4)tex2D(u_tex1, v_uv1);
        half4 a1 = lerp(t1, half4(1.0h, 1.0h, 1.0h, 1.0h) - t1, (half)u_tss_mode.z);
        float op1 = u_tss_mode.y;
        if (op1 < 4.5f) {
            rgb = saturate(rgb * a1.rgb);
        } else if (op1 < 5.5f) {
            rgb = saturate(rgb * a1.rgb * 2.0h);
        } else if (op1 < 7.5f) {
            rgb = saturate(rgb + a1.rgb);
        } else if (op1 < 8.5f) {
            rgb = saturate(rgb + a1.rgb - half3(0.5h, 0.5h, 0.5h));
        } else {
            half3 v0 = a1.rgb * 2.0h - half3(1.0h, 1.0h, 1.0h);
            half3 v1 = rgb * 2.0h - half3(1.0h, 1.0h, 1.0h);
            half dp = saturate(dot(v0, v1));
            rgb = half3(dp, dp, dp);
        }
        float aop1 = u_tss_mode.w;
        if (aop1 > 3.5f && aop1 < 4.5f) {
            a = saturate(a * a1.a);
        } else if (aop1 > 6.5f && aop1 < 7.5f) {
            a = saturate(a + a1.a);
        } else if (aop1 > 7.5f && aop1 < 8.5f) {
            a = saturate(a + a1.a - 0.5h);
        }
    }
    rgb = lerp((half3)u_fog_color.rgb, rgb, (half)v_fog);
    return float4(rgb, a);
}
)";

// Full D3D8 comparison + Stage 0 ALPHAOP + Stage 1 combiner native Cg fragment shader.
// Uniform buffer: 48 B (3 x float4 F32, all 12 lanes live: u_fog_color, u_alpha_test, u_tss_mode, 0 mod 16).
// u_tss_mode: x=s0_alpha_use_tex (1 or 0), y=s1_color_op (0=off,4=MOD,5=MOD2X,7=ADD,8=ADDSIGNED,24=DOT3),
//             z=s1_arg1_comp (0 or 1 for D3DTA_COMPLEMENT), w=s1_alpha_op (0=off,4=MOD,7=ADD,8=ADDSIGNED).
inline constexpr const char* kFsStandardCg = R"(
float4 main(
    float4 v_color : TEXCOORD0,
    float2 v_uv0   : TEXCOORD1,
    float  v_fog   : TEXCOORD2,
    float2 v_uv1   : TEXCOORD3,
    uniform sampler2D u_tex0 : TEXUNIT0,
    uniform sampler2D u_tex1 : TEXUNIT1,
    uniform float4 u_fog_color,
    uniform float4 u_alpha_test,
    uniform float4 u_tss_mode) : COLOR
{
    half4 texel = (half4)tex2D(u_tex0, v_uv0);
    float s0_a = lerp(1.0f, (float)texel.a, u_tss_mode.x);
    float a = s0_a * v_color.a * u_fog_color.w;
    half3 rgb = saturate(texel.rgb * (half3)v_color.rgb);
    if (u_tss_mode.y > 0.5f) {
        half4 t1 = (half4)tex2D(u_tex1, v_uv1);
        half4 a1 = lerp(t1, half4(1.0h, 1.0h, 1.0h, 1.0h) - t1, (half)u_tss_mode.z);
        float op1 = u_tss_mode.y;
        if (op1 < 4.5f) {
            rgb = saturate(rgb * a1.rgb);
        } else if (op1 < 5.5f) {
            rgb = saturate(rgb * a1.rgb * 2.0h);
        } else if (op1 < 7.5f) {
            rgb = saturate(rgb + a1.rgb);
        } else if (op1 < 8.5f) {
            rgb = saturate(rgb + a1.rgb - half3(0.5h, 0.5h, 0.5h));
        } else {
            half3 v0 = a1.rgb * 2.0h - half3(1.0h, 1.0h, 1.0h);
            half3 v1 = rgb * 2.0h - half3(1.0h, 1.0h, 1.0h);
            half dp = saturate(dot(v0, v1));
            rgb = half3(dp, dp, dp);
        }
        float aop1 = u_tss_mode.w;
        if (aop1 > 3.5f && aop1 < 4.5f) {
            a = saturate(a * (float)a1.a);
        } else if (aop1 > 6.5f && aop1 < 7.5f) {
            a = saturate(a + (float)a1.a);
        } else if (aop1 > 7.5f && aop1 < 8.5f) {
            a = saturate(a + (float)a1.a - 0.5f);
        }
    }
    if (u_alpha_test.x > 0.5f) {
        float r = u_alpha_test.z;
        float op = u_alpha_test.y;
        float eps = u_alpha_test.w;
        float keep = 1.0f;
        if (op < 1.5f) keep = 0.0f;
        else if (op < 2.5f) keep = step(a, r - eps);
        else if (op < 3.5f) keep = step(abs(a - r), 2.0f * eps);
        else if (op < 4.5f) keep = step(a, r + eps);
        else if (op < 5.5f) keep = step(r + eps, a);
        else if (op < 6.5f) keep = step(2.0f * eps, abs(a - r));
        else if (op < 7.5f) keep = step(r - eps, a);
        if (keep < 0.5f) {
            discard;
        }
    }
    rgb = lerp((half3)u_fog_color.rgb, rgb, (half)v_fog);
    return float4(rgb, (half)a);
}
)";

} // namespace cl_vita
