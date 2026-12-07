// Decompiled Chaos Legion Movie / Cutscene Subsystem (M4 Step 3)
// Disassembled from ChaosLegion.exe:
//   0x00403a70 CL_Movie_HasPlayableMask
//   0x00403ac0 CL_Movie_StepState
//   0x00403d20 CL_Title_Movie_Tick
//   0x00403e90 CL_Movie_ResolveClipPath
//   0x00404130 CL_Title_StopMovie
//   0x0041b490 CL_Movie_PollSeq
//   0x0041b4c0 CL_Movie_RunSeq
//   0x00422ef0 CL_GameMode_TryMovieOrAdvance

#include "cl_types.h"
#include "cl_globals.h"
#include "cl_platform.h"
#include "cl_movie_captions.h"

#include <cstdio>
#include <cstring>
#include <vector>

#if defined(CL_VITA)
#if defined(__ARM_NEON)
#include <arm_neon.h>
#endif
#include <malloc.h>
#include <psp2/audioout.h>
#include <psp2/avplayer.h>
#include <psp2/gxm.h>
#include <psp2/io/stat.h>
#include <psp2/kernel/clib.h>
#include <psp2/kernel/cpu.h>
#include <psp2/kernel/sysmem.h>
#include <psp2/kernel/threadmgr.h>
#include <psp2/sysmodule.h>
#endif

namespace cl_decomp {

extern "C" uint32_t CL_CDECL CL_VfsGetFileSize(const char* path);
extern "C" int32_t  CL_CDECL CL_Bgm_Stop(void);
extern "C" void     CL_CDECL CL_Title_DrawFallbackBg(void);
extern "C" uint32_t CL_CDECL CL_Title_IsMenuVisible(void);

#if defined(CL_VITA)
extern void cl_plat_draw_movie_rgba(uint32_t w, uint32_t h, const uint8_t* rgba,
                                    int32_t movie_clip_id, uint32_t frame_num,
                                    bool new_frame);
extern void cl_plat_release_movie_texture(void);
#endif

namespace {

constexpr uint32_t kNumMovieSlots = 17U;
constexpr uint32_t kNumMovieSeqs  = 21U;

// 0x005a5a68: active flag for each individual movie clip [0..16]
static const int32_t kMovieSlotActive[kNumMovieSlots] = {
  1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1
};

// 0x005a5aac: sequence id -> clip bitmask (0..20)
static const uint32_t kMovieSeqMasks[kNumMovieSeqs] = {
  0x00001U, 0x00006U, 0x00008U, 0x00010U, 0x00020U,
  0x00040U, 0x00080U, 0x00100U, 0x00200U, 0x00400U,
  0x01800U, 0x02000U, 0x04000U, 0x00800U, 0x01000U,
  0x03fffU, 0x00002U, 0x00004U, 0x02000U, 0x08000U,
  0x10000U
};

// 0x005a5b0c (stride 0x40): clip index [0..16] -> movie relative path
static const char* const kMoviePaths[kNumMovieSlots] = {
  "MOVIE\\PROLOGUE.MPG", // 0x00
  "MOVIE\\GEI.MPG",      // 0x01
  "MOVIE\\SCENE01.MPG",  // 0x02
  "MOVIE\\SCENE02.MPG",  // 0x03
  "MOVIE\\SCENE03.MPG",  // 0x04
  "MOVIE\\SCENE04.MPG",  // 0x05
  "MOVIE\\SCENE05.MPG",  // 0x06
  "MOVIE\\SCENE06.MPG",  // 0x07
  "MOVIE\\SCENE07.MPG",  // 0x08
  "MOVIE\\SCENE08.MPG",  // 0x09
  "MOVIE\\SCENE09.MPG",  // 0x0a
  "MOVIE\\SCENE10.MPG",  // 0x0b
  "MOVIE\\SIELA.MPG",    // 0x0c
  "MOVIE\\EPILOGUE.MPG", // 0x0d
  "MOVIE\\CAPROGO.MPG",  // 0x0e
  "MOVIE\\TITLE.M1V",    // 0x0f
  "MOVIE\\CAPROGO.MPG",  // 0x10
};

#if defined(CL_VITA)
SceAvPlayerHandle    g_av_handle = 0;
bool                 g_av_mod_loaded = false;
int                  g_av_audio_port = -1;
uint32_t             g_av_audio_rate = 0U;
uint16_t             g_av_audio_ch = 0U;
SceUID               g_av_audio_thr = -1;
int                  g_av_audio_run = 0;
int                  g_av_audio_exited = 1;
int32_t              g_av_clip_id = -1;
uint32_t             g_av_frame_cnt = 0U;
bool                 g_av_has_video_frame = false;
uint32_t             g_av_vid_w = 0U;
uint32_t             g_av_vid_h = 0U;
std::vector<uint8_t> g_av_rgba;
uint32_t             g_av_missing_clip_mask = 0U;
uint32_t             g_av_title_fail_streak = 0U;
bool                 g_av_want_loop = false;
volatile bool        g_av_need_loop_apply = false;
int32_t              g_av_alloc_live = 0;
int32_t              g_av_tex_live = 0;

struct AvTexBlock {
  void*    ptr;
  SceUID   uid;
  uint32_t size;
  bool     gxm_mapped;
};
constexpr uint32_t kMaxAvTexBlocks = 32U;
AvTexBlock           g_av_tex_blocks[kMaxAvTexBlocks]{};
SceKernelLwMutexWork g_av_tex_mtx{};
bool                 g_av_tex_mtx_ready = false;

// helper: ensure SceAvPlayer texture allocator lwmutex is initialized
void ensure_av_tex_mtx() {
  if (!g_av_tex_mtx_ready) {
    if (sceKernelCreateLwMutex(&g_av_tex_mtx, "cl_av_tex_mtx", 0, 0, nullptr) >= 0) {
      g_av_tex_mtx_ready = true;
    }
  }
}

// helper: validate Vita SceAvPlayer handle
bool is_valid_av_handle(SceAvPlayerHandle h) {
  const uint32_t u = static_cast<uint32_t>(h);
  return u != 0U && u != 0xffffffffU &&
         (u & 0xffff0000U) != 0x806a0000U && (u & 0xff000000U) != 0x80000000U;
}

// helper: SceAvPlayer aligned allocator
void* av_alloc(void*, uint32_t align, uint32_t sz) {
  if (align < 16U) align = 16U;
  void* p = memalign(align, sz);
  if (p) __sync_fetch_and_add(&g_av_alloc_live, 1);
  return p;
}
// helper: SceAvPlayer allocator free
void av_free(void*, void* ptr) {
  if (!ptr) return;
  __sync_fetch_and_sub(&g_av_alloc_live, 1);
  free(ptr);
}
// helper: SceAvPlayer aligned texture allocator (PHYCONT NC RW preferred for hardware AVCDEC)
void* av_alloc_tex(void*, uint32_t align, uint32_t sz) {
  if (sz == 0U) return nullptr;
  ensure_av_tex_mtx();
  // Vita PHYCONT memblocks must be multiples of 1 MiB (0x100000).
  const uint32_t phy_sz = (sz + 0xfffffU) & ~0xfffffU;
  SceUID uid = sceKernelAllocMemBlock(
      "cl_av_tex", SCE_KERNEL_MEMBLOCK_TYPE_USER_MAIN_PHYCONT_NC_RW, phy_sz, nullptr);
  if (uid >= 0) {
    void* base = nullptr;
    if (sceKernelGetMemBlockBase(uid, &base) >= 0 && base != nullptr) {
      const int map_rc = sceGxmMapMemory(
          base, phy_sz, static_cast<SceGxmMemoryAttribFlags>(SCE_GXM_MEMORY_ATTRIB_READ | SCE_GXM_MEMORY_ATTRIB_WRITE));
      bool stored = false;
      if (g_av_tex_mtx_ready) sceKernelLockLwMutex(&g_av_tex_mtx, 1, nullptr);
      for (uint32_t i = 0U; i < kMaxAvTexBlocks; ++i) {
        if (g_av_tex_blocks[i].ptr == nullptr) {
          g_av_tex_blocks[i] = { base, uid, phy_sz, (map_rc >= 0) };
          stored = true;
          break;
        }
      }
      if (g_av_tex_mtx_ready) sceKernelUnlockLwMutex(&g_av_tex_mtx, 1);
      if (stored) {
        __sync_fetch_and_add(&g_av_tex_live, 1);
        return base;
      }
      if (map_rc >= 0) sceGxmUnmapMemory(base);
    }
    sceKernelFreeMemBlock(uid);
  }
  if (sz >= 0x100000U) {
    sceClibPrintf("[CL-MOVIE] ERROR: PHYCONT alloc failed for large tex (sz=0x%x phy=0x%x align=0x%x uid=0x%x) — refusing Newlib heap fallback\n",
                  static_cast<unsigned>(sz), static_cast<unsigned>(phy_sz),
                  static_cast<unsigned>(align), static_cast<unsigned>(uid));
    return nullptr;
  }
  if (align < 256U) align = 256U;
  sceClibPrintf("[CL-MOVIE] WARN: PHYCONT alloc failed for small tex (sz=0x%x align=0x%x uid=0x%x) — falling back to memalign\n",
                static_cast<unsigned>(sz), static_cast<unsigned>(align),
                static_cast<unsigned>(uid));
  void* fallback = memalign(align, sz);
  if (fallback) __sync_fetch_and_add(&g_av_tex_live, 1);
  return fallback;
}
// helper: SceAvPlayer texture allocator free
void av_free_tex(void*, void* ptr) {
  if (!ptr) return;
  __sync_fetch_and_sub(&g_av_tex_live, 1);
  if (g_av_tex_mtx_ready) sceKernelLockLwMutex(&g_av_tex_mtx, 1, nullptr);
  for (uint32_t i = 0U; i < kMaxAvTexBlocks; ++i) {
    if (g_av_tex_blocks[i].ptr == ptr) {
      const AvTexBlock blk = g_av_tex_blocks[i];
      g_av_tex_blocks[i] = { nullptr, -1, 0U, false };
      if (g_av_tex_mtx_ready) sceKernelUnlockLwMutex(&g_av_tex_mtx, 1);
      if (blk.gxm_mapped) sceGxmUnmapMemory(blk.ptr);
      sceKernelFreeMemBlock(blk.uid);
      return;
    }
  }
  if (g_av_tex_mtx_ready) sceKernelUnlockLwMutex(&g_av_tex_mtx, 1);
  free(ptr);
}

// helper: SceAvPlayer lifecycle event logger
void av_event_cb(void*, int32_t event_id, int32_t source_id, void* event_data) {
  if (event_id == 0x3 && g_av_want_loop) {
    // Re-apply looping from the main thread once the source reaches READY state
    // (avoids re-entering SceAvPlayer APIs from inside its internal event thread).
    g_av_need_loop_apply = true;
  }
  sceClibPrintf("[CL-MOVIE] Event id=0x%x src=%d data=%p clip=%d\n",
                static_cast<unsigned>(event_id), static_cast<int>(source_id),
                event_data, g_av_clip_id);
  cl_plat_diag_log("movie ev id=0x%x src=%d clip=%d",
                   static_cast<unsigned>(event_id), static_cast<int>(source_id), g_av_clip_id);
}

// helper: clamp integer to uint8 range
inline uint8_t clamp_u8_m(int v) {
  return static_cast<uint8_t>(v < 0 ? 0 : (v > 255 ? 255 : v));
}

// helper: NV12 YUV to RGBA software conversion for Vita texture upload
void nv12_to_rgba(uint32_t w, uint32_t h, const uint8_t* yuv, std::vector<uint8_t>& out) {
  out.resize(static_cast<size_t>(w) * h * 4U);
  const uint8_t* yp  = yuv;
  const uint8_t* uvp = yuv + static_cast<size_t>(w) * h;
  const uint32_t uv_stride = (w >> 1U) * 2U;
  for (uint32_t r = 0U; r < h; ++r) {
    const uint8_t* y_row = yp + static_cast<size_t>(r) * w;
    const uint8_t* uv_row = uvp + static_cast<size_t>(r >> 1U) * uv_stride;
    uint8_t* dst_row = out.data() + static_cast<size_t>(r) * w * 4U;
    uint32_t c = 0U;
#if defined(CL_VITA) && defined(__ARM_NEON)
    const uint8x8_t v_y16 = vdup_n_u8(16U);
    const int16x8_t v_128 = vdupq_n_s16(128);
    const int32x4_t v_bias = vdupq_n_s32(128);
    const uint8x8_t v_alpha = vdup_n_u8(255U);
    for (; c + 8U <= w; c += 8U) {
      const uint8x8_t vy_u8 = vqsub_u8(vld1_u8(y_row + c), v_y16);
      const uint8x8_t vuv_raw = vld1_u8(uv_row + (c & ~1U));
      const uint8x8x2_t vuv_deint = vuzp_u8(vuv_raw, vuv_raw);
      const uint8x8_t vu_u8 = vzip_u8(vuv_deint.val[0], vuv_deint.val[0]).val[0];
      const uint8x8_t vv_u8 = vzip_u8(vuv_deint.val[1], vuv_deint.val[1]).val[0];

      const int16x8_t vy = vreinterpretq_s16_u16(vmovl_u8(vy_u8));
      const int16x8_t vu = vsubq_s16(vreinterpretq_s16_u16(vmovl_u8(vu_u8)), v_128);
      const int16x8_t vv = vsubq_s16(vreinterpretq_s16_u16(vmovl_u8(vv_u8)), v_128);

      const int16x4_t vy_lo = vget_low_s16(vy), vy_hi = vget_high_s16(vy);
      const int16x4_t vu_lo = vget_low_s16(vu), vu_hi = vget_high_s16(vu);
      const int16x4_t vv_lo = vget_low_s16(vv), vv_hi = vget_high_s16(vv);

      const int32x4_t y298_lo = vmlal_n_s16(v_bias, vy_lo, 298);
      const int32x4_t y298_hi = vmlal_n_s16(v_bias, vy_hi, 298);

      const int32x4_t vr_lo = vshrq_n_s32(vmlal_n_s16(y298_lo, vv_lo, 409), 8);
      const int32x4_t vr_hi = vshrq_n_s32(vmlal_n_s16(y298_hi, vv_hi, 409), 8);
      const int32x4_t vg_lo = vshrq_n_s32(vmlsl_n_s16(vmlsl_n_s16(y298_lo, vu_lo, 100), vv_lo, 208), 8);
      const int32x4_t vg_hi = vshrq_n_s32(vmlsl_n_s16(vmlsl_n_s16(y298_hi, vu_hi, 100), vv_hi, 208), 8);
      const int32x4_t vb_lo = vshrq_n_s32(vmlal_n_s16(y298_lo, vu_lo, 516), 8);
      const int32x4_t vb_hi = vshrq_n_s32(vmlal_n_s16(y298_hi, vu_hi, 516), 8);

      uint8x8x4_t rgba;
      rgba.val[0] = vqmovun_s16(vcombine_s16(vqmovn_s32(vr_lo), vqmovn_s32(vr_hi)));
      rgba.val[1] = vqmovun_s16(vcombine_s16(vqmovn_s32(vg_lo), vqmovn_s32(vg_hi)));
      rgba.val[2] = vqmovun_s16(vcombine_s16(vqmovn_s32(vb_lo), vqmovn_s32(vb_hi)));
      rgba.val[3] = v_alpha;
      vst4_u8(dst_row + static_cast<size_t>(c) * 4U, rgba);
    }
#endif
    for (; c < w; ++c) {
      const uint32_t uv_i = (c >> 1U) * 2U;
      const int y = static_cast<int>(y_row[c]) - 16;
      const int u = static_cast<int>(uv_row[uv_i + 0]) - 128;
      const int v = static_cast<int>(uv_row[uv_i + 1]) - 128;
      const int y298 = 298 * (y < 0 ? 0 : y);
      const size_t dst = static_cast<size_t>(c) * 4U;
      dst_row[dst + 0] = clamp_u8_m((y298 + 409 * v + 128) >> 8);
      dst_row[dst + 1] = clamp_u8_m((y298 - 100 * u - 208 * v + 128) >> 8);
      dst_row[dst + 2] = clamp_u8_m((y298 + 516 * u + 128) >> 8);
      dst_row[dst + 3] = 255U;
    }
  }
}

// helper: map PC movie filename to Vita MP4 path
void build_vita_mp4_path(int32_t clip_idx, char* out, size_t out_sz) {
  if (!out || out_sz == 0U || clip_idx < 0 ||
      clip_idx >= static_cast<int32_t>(kNumMovieSlots)) {
    if (out && out_sz > 0U) out[0] = '\0';
    return;
  }
  const char* rel = kMoviePaths[clip_idx];
  const char* slash = std::strchr(rel, '\\');
  const char* base = slash ? (slash + 1) : rel;
  char stem[64]{};
  snprintf(stem, sizeof(stem), "%s", base);
  char* dot = std::strrchr(stem, '.');
  if (dot) *dot = '\0';
  snprintf(out, out_sz, "ux0:data/chaos_legion/MOVIE/%s.mp4", stem);
}

// Sequence tracking state across frames (used by CL_GameMode_TryMovieOrAdvance)
bool     g_SeqActive        = false;
uint8_t  g_SeqId            = 0xffU;
uint32_t g_SeqRemMask       = 0U;
int32_t  g_SeqCurClip       = -1;
int32_t  g_SeqCaptionEnable = 0;

// Helper: clips 1, 12, 14, 15, 16 never display captions (matches 0x00403ac0 lines 1306..1311).
bool movie_clip_allows_captions(int32_t clip_idx) {
  return clip_idx >= 0 && clip_idx < 16 &&
         clip_idx != 1 && clip_idx != 12 && clip_idx != 14 && clip_idx != 15;
}

// helper: pop lowest pending movie clip index from bitmask
int32_t pop_next_clip_bit(uint32_t& mask) {
  for (int32_t i = 0; i < static_cast<int32_t>(kNumMovieSlots); ++i) {
    const uint32_t bit = 1U << static_cast<uint32_t>(i);
    if ((mask & bit) != 0U) {
      mask &= ~bit;
      return i;
    }
  }
  return -1;
}

// helper: open or reconfigure SceAudioOut MAIN port at 48000 Hz for movie audio
bool ensure_av_audio_port(uint32_t in_rate, uint16_t ch, bool& logged_open_err) {
  if (g_av_audio_port >= 0 && g_av_audio_ch == ch) {
    return true;
  }
  if (g_av_audio_port >= 0) {
    sceAudioOutReleasePort(g_av_audio_port);
    g_av_audio_port = -1;
  }
  const SceAudioOutMode mode = (ch == 1U) ? SCE_AUDIO_OUT_MODE_MONO : SCE_AUDIO_OUT_MODE_STEREO;
  g_av_audio_port = sceAudioOutOpenPort(SCE_AUDIO_OUT_PORT_TYPE_MAIN, 1024, 48000, mode);
  if (g_av_audio_port >= 0) {
    int vols[2] = { SCE_AUDIO_VOLUME_0DB, SCE_AUDIO_VOLUME_0DB };
    sceAudioOutSetVolume(
        g_av_audio_port,
        static_cast<SceAudioOutChannelFlag>(SCE_AUDIO_VOLUME_FLAG_L_CH | SCE_AUDIO_VOLUME_FLAG_R_CH),
        vols);
    g_av_audio_rate = in_rate;
    g_av_audio_ch = ch;
    sceClibPrintf("[CL-MOVIE] Audio port=%d opened (MAIN out=48000 in=%u ch=%u)\n",
                  g_av_audio_port, static_cast<unsigned>(in_rate), static_cast<unsigned>(ch));
    return true;
  }
  if (!logged_open_err) {
    logged_open_err = true;
    sceClibPrintf("[CL-MOVIE] ERROR: sceAudioOutOpenPort(MAIN,48000,ch=%u) failed: 0x%08x\n",
                  static_cast<unsigned>(ch), static_cast<unsigned>(g_av_audio_port));
  }
  return false;
}

// helper: dedicated SceAvPlayer audio thread pushing decoded PCM to MAIN port
int av_audio_thread(SceSize, void*) {
  constexpr uint32_t kGrain = 1024U;
  int16_t out_buf[kGrain * 2U]{};
  uint32_t out_pos = 0U;
  int16_t prev_l = 0;
  int16_t prev_r = 0;
  int64_t pos_q16 = 0;
  uint32_t last_in_rate = 0U;
  bool logged_open_err = false;
  bool logged_first_aud = false;

  while (__atomic_load_n(&g_av_audio_run, __ATOMIC_ACQUIRE) != 0) {
    const SceAvPlayerHandle h = __atomic_load_n(&g_av_handle, __ATOMIC_ACQUIRE);
    if (!is_valid_av_handle(h)) {
      sceKernelDelayThread(4000);
      continue;
    }
    SceAvPlayerFrameInfo ainfo{};
    if (!sceAvPlayerGetAudioData(h, &ainfo) || !ainfo.pData ||
        ainfo.details.audio.sampleRate == 0U) {
      sceKernelDelayThread(4000);
      continue;
    }
    if (__atomic_load_n(&g_av_audio_run, __ATOMIC_ACQUIRE) == 0) {
      break;
    }
    const uint32_t in_rate = ainfo.details.audio.sampleRate;
    const uint16_t ch = (ainfo.details.audio.channelCount == 1U) ? 1U : 2U;
    const uint32_t bytes = ainfo.details.audio.size;
    if (!logged_first_aud) {
      logged_first_aud = true;
      sceClibPrintf("[CL-MOVIE] First audio pkt clip=%d rate=%u ch=%u bytes=%u\n",
                   g_av_clip_id, static_cast<unsigned>(in_rate),
                   static_cast<unsigned>(ch), static_cast<unsigned>(bytes));
      cl_plat_diag_log("movie first_aud clip=%d rate=%u ch=%u bytes=%u",
                       g_av_clip_id, static_cast<unsigned>(in_rate),
                       static_cast<unsigned>(ch), static_cast<unsigned>(bytes));
    }
    const uint32_t frame_bytes = static_cast<uint32_t>(ch) * 2U;
    const uint32_t in_frames = (bytes >= frame_bytes) ? (bytes / frame_bytes) : kGrain;
    if (in_frames == 0U) continue;
    if (!ensure_av_audio_port(in_rate, ch, logged_open_err)) {
      sceKernelDelayThread(4000);
      continue;
    }
    if (__atomic_load_n(&g_av_audio_run, __ATOMIC_ACQUIRE) == 0) {
      break;
    }
    if (in_rate == 48000U && in_frames == kGrain && out_pos == 0U) {
      sceAudioOutOutput(g_av_audio_port, ainfo.pData);
      continue;
    }
    if (last_in_rate != in_rate) {
      last_in_rate = in_rate;
      pos_q16 = 0;
      prev_l = 0;
      prev_r = 0;
    }
    const int16_t* pcm = reinterpret_cast<const int16_t*>(ainfo.pData);
    const int64_t step_q16 = static_cast<int64_t>((static_cast<uint64_t>(in_rate) << 16U) / 48000ULL);
    const int64_t limit_q16 = (static_cast<int64_t>(in_frames) - 1) << 16U;
    while (pos_q16 < limit_q16) {
      if (__atomic_load_n(&g_av_audio_run, __ATOMIC_ACQUIRE) == 0) {
        break;
      }
      const int64_t idx0 = (pos_q16 >= 0) ? (pos_q16 >> 16) : -(((-pos_q16) + 0xffffLL) >> 16);
      const uint32_t frac = static_cast<uint32_t>(pos_q16 - (idx0 << 16));
      const int64_t idx1 = idx0 + 1;
      const int16_t l0 = (idx0 < 0) ? prev_l : pcm[static_cast<size_t>(idx0) * ch];
      const int16_t l1 = pcm[static_cast<size_t>(idx1) * ch];
      const int16_t l_out = static_cast<int16_t>(l0 + (((static_cast<int32_t>(l1) - l0) * static_cast<int32_t>(frac)) >> 16));
      if (ch == 1U) {
        out_buf[out_pos++] = l_out;
      } else {
        const int16_t r0 = (idx0 < 0) ? prev_r : pcm[static_cast<size_t>(idx0) * 2U + 1U];
        const int16_t r1 = pcm[static_cast<size_t>(idx1) * 2U + 1U];
        const int16_t r_out = static_cast<int16_t>(r0 + (((static_cast<int32_t>(r1) - r0) * static_cast<int32_t>(frac)) >> 16));
        out_buf[out_pos * 2U + 0U] = l_out;
        out_buf[out_pos * 2U + 1U] = r_out;
        ++out_pos;
      }
      if (out_pos == kGrain) {
        sceAudioOutOutput(g_av_audio_port, out_buf);
        out_pos = 0U;
      }
      pos_q16 += step_q16;
    }
    prev_l = pcm[static_cast<size_t>(in_frames - 1U) * ch];
    prev_r = (ch == 2U) ? pcm[static_cast<size_t>(in_frames - 1U) * 2U + 1U] : prev_l;
    pos_q16 -= static_cast<int64_t>(in_frames) << 16U;
  }
  if (g_av_audio_port >= 0) {
    sceAudioOutReleasePort(g_av_audio_port);
    g_av_audio_port = -1;
    g_av_audio_rate = 0U;
    g_av_audio_ch = 0U;
  }
  __atomic_store_n(&g_av_audio_exited, 1, __ATOMIC_RELEASE);
  return sceKernelExitDeleteThread(0);
}

// helper: stop Vita SceAvPlayer and audio output port (bounded waits to prevent real-Vita deadlock)
void stop_avplayer_only() {
  const SceAvPlayerHandle h = __atomic_load_n(&g_av_handle, __ATOMIC_ACQUIRE);
  const bool had_handle = is_valid_av_handle(h);
  if (had_handle || g_av_audio_thr >= 0) {
    cl_plat_diag_log("stop_av enter clip=%d f=%u has_vid=%d thr=0x%x h=0x%x",
                     g_av_clip_id, static_cast<unsigned>(g_av_frame_cnt),
                     g_av_has_video_frame ? 1 : 0,
                     static_cast<unsigned>(g_av_audio_thr),
                     static_cast<unsigned>(h));
  }
  __atomic_store_n(&g_av_audio_run, 0, __ATOMIC_RELEASE);
  bool av_stopped = false;
  bool thr_exited = (__atomic_load_n(&g_av_audio_exited, __ATOMIC_ACQUIRE) != 0);
  if (g_av_audio_thr >= 0) {
    SceUInt wait_us = 300000U; // 300ms bounded wait
    int wrc = sceKernelWaitThreadEnd(g_av_audio_thr, nullptr, &wait_us);
    thr_exited = (wrc >= 0) || (__atomic_load_n(&g_av_audio_exited, __ATOMIC_ACQUIRE) != 0);
    cl_plat_diag_log("stop_av wait1 rc=0x%x exited=%d", static_cast<unsigned>(wrc), thr_exited ? 1 : 0);
    if (!thr_exited && had_handle) {
      // Unblock sceAvPlayerGetAudioData() if SceAvPlayer internal queue stalled on real hardware.
      cl_plat_diag_log("stop_av calling sceAvPlayerStop to unblock audio thr");
      sceAvPlayerStop(h);
      av_stopped = true;
      SceUInt wait2_us = 500000U;
      int wrc2 = sceKernelWaitThreadEnd(g_av_audio_thr, nullptr, &wait2_us);
      thr_exited = (wrc2 >= 0) || (__atomic_load_n(&g_av_audio_exited, __ATOMIC_ACQUIRE) != 0);
      cl_plat_diag_log("stop_av wait2 rc=0x%x exited=%d", static_cast<unsigned>(wrc2), thr_exited ? 1 : 0);
    }
    if (!thr_exited) {
      sceClibPrintf("[CL-MOVIE] WARN: cl_av_audio did not exit within timeout; forcing delete (thr=0x%x)\n",
                    static_cast<unsigned>(g_av_audio_thr));
      cl_plat_diag_log("stop_av WARN forcing DeleteThread thr=0x%x", static_cast<unsigned>(g_av_audio_thr));
      sceKernelDeleteThread(g_av_audio_thr);
      thr_exited = true;
      __atomic_store_n(&g_av_audio_exited, 1, __ATOMIC_RELEASE);
    }
    g_av_audio_thr = -1;
  }
  if (had_handle) {
    __atomic_store_n(&g_av_handle, 0, __ATOMIC_RELEASE);
    if (!av_stopped) {
      cl_plat_diag_log("stop_av before sceAvPlayerStop");
      sceAvPlayerStop(h);
      cl_plat_diag_log("stop_av after sceAvPlayerStop");
    }
    cl_plat_diag_log("stop_av before sceAvPlayerClose");
    sceAvPlayerClose(h);
    cl_plat_diag_log("stop_av after sceAvPlayerClose");
  }
  if (thr_exited && g_av_audio_port >= 0) {
    sceAudioOutReleasePort(g_av_audio_port);
    g_av_audio_port = -1;
    g_av_audio_rate = 0U;
    g_av_audio_ch = 0U;
  }
  std::vector<uint8_t>().swap(g_av_rgba);
  cl_plat_release_movie_texture();
  if (had_handle) {
    SceKernelFreeMemorySizeInfo fmem{};
    fmem.size = sizeof(fmem);
    sceKernelGetFreeMemorySize(&fmem);
    const struct mallinfo mi = mallinfo();
    sceClibPrintf("[CL-MOVIE] Stopped clip=%d live(alloc=%d tex=%d) free(user=%d phycont=%d) heap(used=%d free=%d)\n",
                  g_av_clip_id, g_av_alloc_live, g_av_tex_live,
                  fmem.size_user, fmem.size_phycont, mi.uordblks, mi.fordblks);
    cl_plat_diag_log("stop_av done clip=%d live=(%d,%d) free=(u=%d p=%d) heap=(u=%d f=%d)",
                     g_av_clip_id, g_av_alloc_live, g_av_tex_live,
                     fmem.size_user, fmem.size_phycont, mi.uordblks, mi.fordblks);
  }
  g_av_clip_id = -1;
  g_av_frame_cnt = 0U;
  g_av_has_video_frame = false;
  g_av_want_loop = false;
  g_av_need_loop_apply = false;
  g_av_vid_w = 0U;
  g_av_vid_h = 0U;
}
#endif

} // namespace

// ---------------------------------------------------------------------------
// 0x00403a70 FUN_00403a70 (CL_Movie_HasPlayableMask)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" uint32_t CL_CDECL CL_Movie_HasPlayableMask(uint32_t seq_id) {
  if (CL_GLOBAL_VAR(uint8_t, g_Title3DLogoEnabled, 0x006324d8) == 0U) return 0U;
  if (seq_id >= kNumMovieSeqs) return 0U;
  uint32_t mask = kMovieSeqMasks[seq_id] & 0x1ffffU;
  if (mask == 0U) return 0U;
  for (uint32_t i = 0U; i < kNumMovieSlots && mask != 0U; ++i) {
    if ((mask & 1U) != 0U && kMovieSlotActive[i] >= 0) {
      return 1U;
    }
    mask >>= 1U;
  }
  return 0U;
}

// helper: movie sequence bitmask table accessor
extern "C" uint32_t CL_CDECL CL_Movie_GetSeqMask(uint32_t seq_id) {
  return (seq_id < kNumMovieSeqs) ? kMovieSeqMasks[seq_id] : 0U;
}

// helper: movie clip path table accessor
extern "C" const char* CL_CDECL CL_Movie_GetClipPath(int32_t clip_idx) {
  if (clip_idx < 0 || clip_idx >= static_cast<int32_t>(kNumMovieSlots)) return "";
  return kMoviePaths[clip_idx];
}

// helper: Vita SceAvPlayer system initialization
extern "C" void CL_CDECL CL_Movie_InitSystem(void) {
#if defined(CL_VITA)
  ensure_av_tex_mtx();
  CL_GLOBAL_VAR(uint8_t, g_Title3DLogoEnabled, 0x006324d8) = 1U;
  if (!g_av_mod_loaded) {
    sceSysmoduleLoadModule(SCE_SYSMODULE_MP4);
    sceSysmoduleLoadModule(SCE_SYSMODULE_AVCDEC);
    if (sceSysmoduleLoadModule(SCE_SYSMODULE_AVPLAYER) >= 0) {
      g_av_mod_loaded = true;
    }
  }
  sceClibPrintf("[CL-MOVIE] SceAvPlayer movie system ready (slots=%u mod=%d)\n",
                static_cast<unsigned>(kNumMovieSlots), g_av_mod_loaded ? 1 : 0);
#endif
}

// 0x00401370 FUN_00401370 (CL_Win_SetCursorVisible)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Win_SetCursorVisible(int32_t visible) {
  int32_t& cur = CL_GLOBAL_VAR(int32_t, g_CursorShownFlag, 0x005a52d0);
  if (visible != cur) {
#if defined(CL_WIN32_HOOK)
    extern int32_t CL_STDCALL ShowCursor(int32_t bShow);
    ShowCursor(visible);
#endif
    cur = visible;
  }
}

// 0x00404500 FUN_00404500 (CL_Movie_FreeAllTexSlots)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Movie_FreeAllTexSlots(void) {
  extern void CL_CDECL CL_2DTex_FreeHandle(uintptr_t tex_handle);
  uint32_t* slots = CL_GLOBAL_PTR(uint32_t, g_Unk0063211c, 0x0063211c);
  for (int32_t i = 0; i < 100; ++i) {
    if (slots[i] != 0U) {
      CL_2DTex_FreeHandle(reinterpret_cast<uintptr_t>(cl_ptr32_decode<void>(slots[i])));
      slots[i] = 0U;
    }
  }
}

// 0x00483a40 FUN_00483a40 (CL_Fade_AccelerateEnd)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Fade_AccelerateEnd(void) {
  uint16_t* w = CL_GLOBAL_PTR(uint16_t, g_FadeStateWords, 0x00694d64);
  if (w[0] != 0U && w[6] != 0U) {
    w[6] = 2U;
  }
}

// ---------------------------------------------------------------------------
// 0x00404130 FUN_00404130 (CL_Title_StopMovie)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Title_StopMovie(void) {
  extern uint32_t CL_CDECL CL_MainFw_GetWindowed(void);
  extern void CL_CDECL CL_ResumeGameLoop(void);
  if (CL_MainFw_GetWindowed() == 0U) {
    CL_Win_SetCursorVisible(1);
  }
  CL_ResumeGameLoop();
  if (CL_GLOBAL_VAR(uint8_t, g_Title3DLogoEnabled, 0x006324d8) != 0U) {
    CL_Movie_FreeAllTexSlots();
    CL_GLOBAL_VAR(uint8_t, g_MoviePlayedFlag, 0x006324f1) = 0U;
  } else {
    CL_GLOBAL_VAR(uint8_t, g_MoviePlayedFlag, 0x006324f1) = 0U;
  }
#if defined(CL_VITA)
  stop_avplayer_only();
  g_av_title_fail_streak = 0U;
  g_SeqActive = false;
  g_SeqRemMask = 0U;
  g_SeqCurClip = -1;
  g_SeqCaptionEnable = 0;
  CL_GLOBAL_VAR(uint32_t, g_MovieCaptionPtr_006324f8, 0x006324f8) = 0U;
  CL_GLOBAL_VAR(uint32_t, g_Unk006324f4, 0x006324f4) = 0U;
  CL_GLOBAL_VAR(uint32_t, g_Unk005a5f50, 0x005a5f50) = 0U;
#endif
}

// helper: Vita SceAvPlayer clip playback starter
extern "C" int32_t CL_CDECL CL_Movie_StartClip(int32_t clip_idx, uint8_t loop) {
#if defined(CL_VITA)
  stop_avplayer_only();
  if (CL_GLOBAL_VAR(uint8_t, g_Title3DLogoEnabled, 0x006324d8) == 0U) return 0;
  if (clip_idx >= 0 && clip_idx < 32 &&
      (g_av_missing_clip_mask & (1U << static_cast<uint32_t>(clip_idx))) != 0U) {
    return 0;
  }
  char full_path[256]{};
  build_vita_mp4_path(clip_idx, full_path, sizeof(full_path));
  if (full_path[0] == '\0') return 0;

  SceIoStat st{};
  if (sceIoGetstat(full_path, &st) < 0 || st.st_size <= 0) {
    sceClibPrintf("[CL-MOVIE] MP4 missing: %s\n", full_path);
    if (clip_idx >= 0 && clip_idx < 32) {
      g_av_missing_clip_mask |= (1U << static_cast<uint32_t>(clip_idx));
    }
    return 0;
  }
  CL_Movie_InitSystem();

  SceAvPlayerInitData init{};
  init.memoryReplacement.allocate = av_alloc;
  init.memoryReplacement.deallocate = av_free;
  init.memoryReplacement.allocateTexture = av_alloc_tex;
  init.memoryReplacement.deallocateTexture = av_free_tex;
  init.eventReplacement.eventCallback = av_event_cb;
  init.debugLevel = 0;
  init.basePriority = 0x70U;
  init.numOutputVideoFrameBuffers = 2;
  init.autoStart = SCE_TRUE;

  g_av_handle = sceAvPlayerInit(&init);
  if (!is_valid_av_handle(g_av_handle)) {
    sceClibPrintf("[CL-MOVIE] sceAvPlayerInit failed: 0x%08x\n",
                  static_cast<unsigned>(g_av_handle));
    g_av_handle = 0;
    return 0;
  }
  // SetLooping MUST be called AFTER AddSource (calling before AddSource returns 0x806a0002).
  g_av_want_loop = (loop != 0U);
  g_av_need_loop_apply = g_av_want_loop;
  const int add_rc = sceAvPlayerAddSource(g_av_handle, full_path);
  if (add_rc < 0) {
    sceClibPrintf("[CL-MOVIE] sceAvPlayerAddSource(%s) failed: 0x%08x\n",
                  full_path, static_cast<unsigned>(add_rc));
    sceAvPlayerClose(g_av_handle);
    g_av_handle = 0;
    g_av_want_loop = false;
    g_av_need_loop_apply = false;
    return 0;
  }
  const int lp_rc = sceAvPlayerSetLooping(g_av_handle, g_av_want_loop ? SCE_TRUE : SCE_FALSE);
  if (lp_rc >= 0) {
    g_av_need_loop_apply = false;
  }
  g_av_clip_id = clip_idx;
  g_av_frame_cnt = 0U;
  g_av_has_video_frame = false;
  CL_GLOBAL_VAR(uint8_t, g_MoviePlayedFlag, 0x006324f1) = 1U;
  __atomic_store_n(&g_av_audio_exited, 0, __ATOMIC_RELEASE);
  __atomic_store_n(&g_av_audio_run, 1, __ATOMIC_RELEASE);
  g_av_audio_thr = sceKernelCreateThread("cl_av_audio", av_audio_thread,
                                         0x68, 0x10000, 0,
                                         SCE_KERNEL_CPU_MASK_USER_1, nullptr);
  if (g_av_audio_thr >= 0) {
    sceKernelStartThread(g_av_audio_thr, 0, nullptr);
  } else {
    __atomic_store_n(&g_av_audio_run, 0, __ATOMIC_RELEASE);
    __atomic_store_n(&g_av_audio_exited, 1, __ATOMIC_RELEASE);
    sceClibPrintf("[CL-MOVIE] WARN: cl_av_audio create failed: 0x%08x\n",
                  static_cast<unsigned>(g_av_audio_thr));
  }
  sceClibPrintf("[CL-MOVIE] Playing clip=%d (%s) loop=%u handle=0x%08x lp=0x%x active=%d\n",
                clip_idx, full_path, static_cast<unsigned>(loop),
                static_cast<unsigned>(g_av_handle),
                static_cast<unsigned>(lp_rc),
                sceAvPlayerIsActive(g_av_handle));
  cl_plat_diag_log("movie start clip=%d (%s) loop=%u h=0x%x active=%d thr=0x%x",
                   clip_idx, full_path, static_cast<unsigned>(loop),
                   static_cast<unsigned>(g_av_handle),
                   sceAvPlayerIsActive(g_av_handle),
                   static_cast<unsigned>(g_av_audio_thr));
  return 1;
#else
  (void)clip_idx;
  (void)loop;
  return 0;
#endif
}

// helper: Vita SceAvPlayer active playback poll
extern "C" uint8_t CL_CDECL CL_Movie_IsPlaying(void) {
#if defined(CL_VITA)
  if (!is_valid_av_handle(g_av_handle) || g_av_clip_id < 0) return 0U;
  if (!g_av_has_video_frame && g_av_frame_cnt >= 180U) return 0U;
  if (!g_av_has_video_frame && g_av_frame_cnt < 120U) return 1U;
  return sceAvPlayerIsActive(g_av_handle) ? 1U : 0U;
#else
  return 0U;
#endif
}

// helper: Vita SceAvPlayer video/audio frame step and renderer
extern "C" uint8_t CL_CDECL CL_Movie_StepAndDraw(void) {
#if defined(CL_VITA)
  if (!is_valid_av_handle(g_av_handle)) return 0U;
  if (g_av_need_loop_apply && g_av_want_loop) {
    g_av_need_loop_apply = false;
    const int lp_rc = sceAvPlayerSetLooping(g_av_handle, SCE_TRUE);
    sceClibPrintf("[CL-MOVIE] READY setLoop(1) clip=%d rc=0x%x\n",
                 g_av_clip_id, static_cast<unsigned>(lp_rc));
  }
  const int act = sceAvPlayerIsActive(g_av_handle);
  if (g_av_frame_cnt == 0U || g_av_frame_cnt == 15U || g_av_frame_cnt == 45U ||
      g_av_frame_cnt == 90U || g_av_frame_cnt == 120U || g_av_frame_cnt == 180U) {
    sceClibPrintf("[CL-MOVIE] Poll f=%u clip=%d active=%d has_vid=%d\n",
                  static_cast<unsigned>(g_av_frame_cnt), g_av_clip_id,
                  act, g_av_has_video_frame ? 1 : 0);
  }
  const bool no_video_timeout = (!g_av_has_video_frame && g_av_frame_cnt >= 180U);
  if ((g_av_has_video_frame && !act) || (!act && g_av_frame_cnt >= 120U) || no_video_timeout) {
    if (!g_av_has_video_frame && g_av_clip_id >= 0) {
      sceClibPrintf("[CL-MOVIE] Clip=%d timed out without video (f=%u active=%d)\n",
                    g_av_clip_id, static_cast<unsigned>(g_av_frame_cnt), act);
      if (g_av_clip_id == 0x0f) {
        ++g_av_title_fail_streak;
      }
    }
    stop_avplayer_only();
    return 0U;
  }

  SceAvPlayerFrameInfo vinfo{};
  bool new_video_frame = false;
  if (sceAvPlayerGetVideoData(g_av_handle, &vinfo) && vinfo.pData) {
    const uint32_t vw = vinfo.details.video.width;
    const uint32_t vh = vinfo.details.video.height;
    if (vw > 0U && vh > 0U) {
      if (!g_av_has_video_frame) {
        sceClibPrintf("[CL-MOVIE] First video frame clip=%d (%ux%u)\n",
                      g_av_clip_id, static_cast<unsigned>(vw), static_cast<unsigned>(vh));
        cl_plat_diag_log("movie first_vid clip=%d (%ux%u) f=%u",
                         g_av_clip_id, static_cast<unsigned>(vw), static_cast<unsigned>(vh),
                         static_cast<unsigned>(g_av_frame_cnt));
      }
      if (g_av_clip_id == 0x0f) {
        g_av_title_fail_streak = 0U;
      }
      g_av_vid_w = vw;
      g_av_vid_h = vh;
      nv12_to_rgba(vw, vh, vinfo.pData, g_av_rgba);
      g_av_has_video_frame = true;
      new_video_frame = true;
    }
  }
  ++g_av_frame_cnt;
  if (g_av_has_video_frame && !g_av_rgba.empty()) {
    cl_plat_draw_movie_rgba(g_av_vid_w, g_av_vid_h, g_av_rgba.data(),
                            g_av_clip_id, g_av_frame_cnt, new_video_frame);
    // Render synchronized cutscene captions when OPTIONS -> MOVIE -> CAPTION is ON.
    if (g_SeqCaptionEnable != 0 &&
        CL_GLOBAL_VAR(uint32_t, g_MovieCaptionPtr_006324f8, 0x006324f8) != 0U &&
        CL_GLOBAL_VAR(uint32_t, g_Unk006324f4, 0x006324f4) != 0U) {
      extern void CL_CDECL CL_Movie_TickCaptionAtTicks(int64_t ticks);
      const uint64_t cur_ms = sceAvPlayerCurrentTime(g_av_handle);
      const int64_t cap_ticks = (cur_ms > 0ULL)
          ? static_cast<int64_t>((cur_ms * 30ULL) / 1000ULL)
          : static_cast<int64_t>(g_av_frame_cnt / 2U);
      CL_Movie_TickCaptionAtTicks(cap_ticks);
    }
    return 1U;
  }
  return 2U; // Active, waiting for first decoded frame
#else
  return 0U;
#endif
}

// 0x00402cf0 FUN_00402cf0 (CL_Movie_PromptMediaDisk00402cf0)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Movie_PromptMediaDisk00402cf0(void) {
  extern uint8_t  CL_CDECL CL_MediaCheck_Inner(void);
  extern void     CL_CDECL CL_Display_ApplyConfigMode00404c90(void);
  extern uint32_t CL_CDECL CL_MainFw_GetWindowed(void);
  extern uint32_t CL_CDECL CL_Display_SwitchFirstWindowed00404d10(void);
  bool switched = false;
  uint32_t found = static_cast<uint32_t>(CL_MediaCheck_Inner());
  for (;;) {
    if (found != 0U) {
      CL_GLOBAL_VAR(uint32_t, g_MediaCheckOk, 0x00630ef0) = found;
      if (switched) {
        CL_Display_ApplyConfigMode00404c90();
      }
      return 1U;
    }
    if (CL_MainFw_GetWindowed() == 0U) {
      if (CL_Display_SwitchFirstWindowed00404d10() == 0U) {
        return 0U;
      }
      switched = true;
    }
#if defined(CL_WIN32_HOOK)
    if (MessageBoxA(nullptr, "Insert Disk contained MOVIE DATA", "Chaos Legion", 1) == 2) {
      break;
    }
    found = static_cast<uint32_t>(CL_MediaCheck_Inner());
#else
    break;
#endif
  }
  return 0U;
}

// 0x00404600 FUN_00404600 (CL_Movie_SelectCaptionTable00404600)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Movie_SelectCaptionTable00404600(int32_t clip_idx, uint32_t param_2, int32_t enable) {
  extern uint32_t CL_CDECL CL_Movie_GetFlag006320f0(void);
  (void)param_2;
  CL_GLOBAL_VAR(uint32_t, g_Unk005a5f50, 0x005a5f50) = 0U;
  uint32_t tbl_ptr = 0U;
  if (enable != 0 && clip_idx >= 0 && clip_idx < 17) {
    const uint32_t lang = CL_Movie_GetFlag006320f0();
    const uint16_t* tbl = (lang == 0U) ? kMovieCaptionTablesJp[clip_idx] : kMovieCaptionTablesEn[clip_idx];
    if (tbl != nullptr) {
      tbl_ptr = cl_ptr32_encode(tbl);
    }
  }
  CL_GLOBAL_VAR(uint32_t, g_MovieCaptionPtr_006324f8, 0x006324f8) = tbl_ptr;
}

// 0x00404740 FUN_00404740 (CL_Movie_DrawCaption00404740)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Movie_DrawCaption00404740(void) {
  extern uint32_t CL_CDECL CL_2DTex_GetSize(uintptr_t tex_handle, int32_t* out_wh);
  extern void     CL_CDECL CL_2DTex_Bind(uintptr_t tex_handle);
  extern float    CL_CDECL CL_ConvertDepthIndexToZ(int32_t z_idx);
  extern void     CL_CDECL CL_D3D_Setup2DUIStates(void);
  extern void     CL_CDECL CL_GsBlend_Apply(uint64_t gs_alpha);
  extern void     CL_CDECL CL_GsTest_Apply(uint64_t gs_test);
  extern void     CL_CDECL CL_Gs_ApplyFilterState(uint64_t mode);
  extern void     CL_CDECL CL_Gs_ApplyClampState(uint64_t mode);
  extern void     CL_CDECL CL_D3D_Apply2DFlags(uint32_t flags);
  extern uint32_t CL_CDECL CL_2D_EmitVerticesScaled(
      int32_t prim_type, int32_t fvf_mode, const void* verts, int32_t vert_count, uint8_t half_px_bias);
  const int32_t idx = static_cast<int32_t>(CL_GLOBAL_VAR(uint32_t, g_Unk005a5f50, 0x005a5f50));
  const int32_t cnt = static_cast<int32_t>(CL_GLOBAL_VAR(uint32_t, g_Unk006324f4, 0x006324f4));
#if defined(CL_VITA)
  const bool player_ok = is_valid_av_handle(g_av_handle) ||
                         (CL_GLOBAL_VAR(uint32_t, g_Unk006324ec, 0x006324ec) != 0U);
#else
  const bool player_ok = (CL_GLOBAL_VAR(uint32_t, g_Unk006324ec, 0x006324ec) != 0U);
#endif
  if (idx < 0 || idx >= cnt || !player_ok) {
    return;
  }
  const uint32_t tex_h = CL_GLOBAL_PTR(uint32_t, g_Unk0063211c, 0x0063211c)[idx];
  if (tex_h == 0U) {
    return;
  }
  const uintptr_t tex_ptr = reinterpret_cast<uintptr_t>(cl_ptr32_decode<void>(tex_h));
  int32_t wh[2] = { 0, 0 };
  if (CL_2DTex_GetSize(tex_ptr, wh) == 0U || wh[0] <= 0 || wh[1] <= 0) {
    return;
  }
  const int32_t x0 = (0x100 - wh[0] / 2) * 0x10;
  const int32_t y0 = (0x198 - wh[1]) * 0x10;
  const int32_t x1 = x0 + wh[0] * 0x10;
  const int32_t y1 = y0 + wh[1] * 0x10;
  CL_D3D_Setup2DUIStates();
  CL_GsBlend_Apply(0x44ULL);
  CL_GsTest_Apply(0x38002ULL);
  CL_Gs_ApplyFilterState(0ULL);
  CL_Gs_ApplyClampState(5ULL);
  CL_D3D_Apply2DFlags(0x156U);
  CL_2DTex_Bind(tex_ptr);
  struct CL_CapVert {
    float x, y, z;
    float r, g, b, a;
    float u, v;
  };
  CL_CapVert quad[2] = {};
  const float u_max = static_cast<float>(wh[0]);
  const float v_max = static_cast<float>(wh[1]);
  quad[0].u = 0.0f;
  quad[0].v = 0.0f;
  quad[1].u = u_max;
  quad[1].v = v_max;
  const int32_t dx[5] = { -0x10, -0x10, 0x10, 0x10, 0x20 };
  const int32_t dy[5] = { -0x10,  0x10, -0x10, 0x10, 0x20 };
  for (int32_t p = 0; p < 5; ++p) {
    quad[0].r = 0.0f; quad[0].g = 0.0f; quad[0].b = 0.0f; quad[0].a = 0.5f;
    quad[1].r = 0.0f; quad[1].g = 0.0f; quad[1].b = 0.0f; quad[1].a = 0.5f;
    quad[0].x = static_cast<float>(x0 + dx[p]) * 0.0625f;
    quad[0].y = static_cast<float>(y0 + dy[p]) * 0.0625f;
    quad[0].z = CL_ConvertDepthIndexToZ(0x100);
    quad[1].x = static_cast<float>(x1 + dx[p]) * 0.0625f;
    quad[1].y = static_cast<float>(y1 + dy[p]) * 0.0625f;
    quad[1].z = CL_ConvertDepthIndexToZ(0x100);
    CL_2D_EmitVerticesScaled(4, 4, quad, 2, 1U);
  }
  quad[0].r = 1.0f; quad[0].g = 1.0f; quad[0].b = 1.0f; quad[0].a = 1.0f;
  quad[1].r = 1.0f; quad[1].g = 1.0f; quad[1].b = 1.0f; quad[1].a = 1.0f;
  quad[0].x = static_cast<float>(x0) * 0.0625f;
  quad[0].y = static_cast<float>(y0) * 0.0625f;
  quad[0].z = CL_ConvertDepthIndexToZ(0x100);
  quad[1].x = static_cast<float>(x1) * 0.0625f;
  quad[1].y = static_cast<float>(y1) * 0.0625f;
  quad[1].z = CL_ConvertDepthIndexToZ(0x100);
  CL_2D_EmitVerticesScaled(4, 4, quad, 2, 1U);
}

// Helper: advance & draw caption at explicit 30fps tick position (shared by Vita SceAvPlayer & host tests).
extern "C" void CL_CDECL CL_Movie_TickCaptionAtTicks(int64_t ticks) {
  int32_t idx = static_cast<int32_t>(CL_GLOBAL_VAR(uint32_t, g_Unk005a5f50, 0x005a5f50));
  const int32_t cnt = static_cast<int32_t>(CL_GLOBAL_VAR(uint32_t, g_Unk006324f4, 0x006324f4));
  const uint32_t cap_tok = CL_GLOBAL_VAR(uint32_t, g_MovieCaptionPtr_006324f8, 0x006324f8);
  if (idx < 0 || idx >= cnt || cap_tok == 0U) {
    return;
  }
  const uint16_t* tbl = reinterpret_cast<const uint16_t*>(cl_ptr32_decode(cap_tok));
  if (tbl[1] == 0U) {
    return;
  }
  const uint32_t u = static_cast<uint32_t>(ticks);
  if (ticks >= 0 && (ticks > 0xffffffffLL || tbl[1] < u)) {
    do {
      tbl += 2;
      idx += 1;
      CL_GLOBAL_VAR(uint32_t, g_MovieCaptionPtr_006324f8, 0x006324f8) = cl_ptr32_encode(tbl);
      CL_GLOBAL_VAR(uint32_t, g_Unk005a5f50, 0x005a5f50) = static_cast<uint32_t>(idx);
      if (idx < 0 || idx >= cnt) {
        return;
      }
    } while (tbl[1] != 0U && (ticks > 0xffffffffLL || tbl[1] < u));
  }
  if (tbl[1] != 0U && ticks >= 0 && (ticks > 0xffffffffLL || tbl[0] <= u)) {
    CL_Movie_DrawCaption00404740();
    if (ticks >= 0 && (ticks > 0xffffffffLL || tbl[1] <= u)) {
      CL_GLOBAL_VAR(uint32_t, g_Unk005a5f50, 0x005a5f50) = static_cast<uint32_t>(idx + 1);
      CL_GLOBAL_VAR(uint32_t, g_MovieCaptionPtr_006324f8, 0x006324f8) = cl_ptr32_encode(tbl + 2);
    }
  }
}

// 0x00404640 FUN_00404640 (CL_Movie_TickCaption00404640)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Movie_TickCaption00404640(void) {
  extern int64_t CL_CDECL CL_Time_MsToTicks(int64_t val);
  const uint32_t player = CL_GLOBAL_VAR(uint32_t, g_Unk006324ec, 0x006324ec);
  if (player == 0U) {
    return;
  }
  const int64_t ticks = CL_Time_MsToTicks(0LL);
  CL_Movie_TickCaptionAtTicks(ticks);
}

// 0x00403e90 FUN_00403e90 (CL_Movie_ResolveClipPath)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Movie_ResolveClipPath(uint32_t clip_idx, uint32_t param_2, uint32_t param_3, uint32_t param_4) {
  extern uint32_t  CL_CDECL CL_GetFileSize(const char* path);
  extern uintptr_t CL_CDECL CL_GetMainHwnd(void);
  extern void      CL_CDECL CL_PauseGameLoop(void);
  extern uint32_t  CL_CDECL CL_MainFw_GetWindowed(void);
  extern void      CL_CDECL CL_Movie_LoadCaptionFrames00404530(int32_t movie_idx);
  (void)param_2;
  (void)param_4;
  if (CL_GLOBAL_VAR(uint8_t, g_Title3DLogoEnabled, 0x006324d8) == 0U ||
      static_cast<int32_t>(clip_idx) < 0 || clip_idx >= 0x11U) {
    return;
  }
  if (CL_GLOBAL_VAR(uint32_t, g_MovieCurClip_005a5f4c, 0x005a5f4c) != clip_idx) {
    CL_GLOBAL_VAR(uint8_t, g_MovieOffscreenMode_006324f0, 0x006324f0) = 0U;
    CL_GLOBAL_VAR(uint8_t, g_MoviePlayedFlag, 0x006324f1) = 0U;
    CL_GLOBAL_VAR(uint32_t, g_Unk006324ec, 0x006324ec) = 0U;
    char path_buf[276] = {};
    const char* rel = kMoviePaths[clip_idx];
    if (CL_GetFileSize(rel) == 0U) {
      if (CL_GLOBAL_VAR(uint32_t, g_MediaCheckOk, 0x00630ef0) == 0U) {
        return;
      }
      if (CL_Movie_PromptMediaDisk00402cf0() == 0U) {
        const uintptr_t hwnd = CL_GetMainHwnd();
        (void)hwnd;
        return;
      }
    } else {
      strncpy(path_buf, rel, sizeof(path_buf) - 1U);
    }
    uint32_t fmt_pref = 5U;
    if (CL_GLOBAL_VAR(uint32_t, g_D3DTexFmtFlag0, 0x00b4dc08) == 0U) {
      if (CL_GLOBAL_VAR(uint32_t, g_D3DTexFmtFlag2, 0x00b4dc10) != 0U) {
        fmt_pref = 3U;
      } else if (CL_GLOBAL_VAR(uint32_t, g_D3DTexFmtFlag1, 0x00b4dc0c) != 0U) {
        fmt_pref = 7U;
      }
    }
    (void)fmt_pref;
    if (CL_GLOBAL_VAR(uint32_t, g_Unk006324ec, 0x006324ec) == 0U) {
      return;
    }
    CL_GLOBAL_VAR(uint32_t, g_MovieCurClip_005a5f4c, 0x005a5f4c) = clip_idx;
    CL_PauseGameLoop();
    CL_GLOBAL_VAR(uint8_t, g_MoviePauseFlag_005a7be9, 0x005a7be9) = 0U;
    if (CL_MainFw_GetWindowed() == 0U && clip_idx != 0xfU) {
      CL_Win_SetCursorVisible(0);
    }
  }
  if (CL_GLOBAL_VAR(uint8_t, g_MoviePlayedFlag, 0x006324f1) == 0U &&
      CL_GLOBAL_VAR(uint32_t, g_Unk006324ec, 0x006324ec) != 0U) {
    CL_Movie_LoadCaptionFrames00404530(static_cast<int32_t>(clip_idx));
    CL_Movie_SelectCaptionTable00404600(static_cast<int32_t>(clip_idx), clip_idx, static_cast<int32_t>(param_3));
    if (clip_idx == 10U || clip_idx == 11U || clip_idx == 12U) {
      CL_GLOBAL_VAR(uint8_t, g_MovieOffscreenMode_006324f0, 0x006324f0) = 1U;
    }
    CL_GLOBAL_VAR(uint8_t, g_MoviePlayedFlag, 0x006324f1) = 1U;
  }
}

// 0x004041c0 FUN_004041c0 (CL_Movie_RenderFrame004041c0)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Movie_RenderFrame004041c0(
    uint32_t p0, uint32_t p1, uint32_t p2, uint32_t p3, uint32_t skip_mask) {
  extern void      CL_CDECL CL_Offscreen_BeginScene(void);
  extern void      CL_CDECL CL_Offscreen_ClearZ(void);
  extern void      CL_CDECL CL_Offscreen_EndScene(void);
  extern void      CL_CDECL CL_Offscreen_CompositeToScreen(void);
  extern void      CL_CDECL CL_D3D_SetDefaultStates(void);
  extern uintptr_t CL_CDECL CL_D3D_SetActiveTexture(uintptr_t tex_entry_handle);
  extern uint32_t  CL_CDECL CL_D3D_DrawPrim(uint32_t prim_type, uint32_t fvf_mode, const void* verts, int32_t count);
  extern int32_t   CL_CDECL CL_Attract_TickIdleTimer(void);
  extern int64_t   CL_CDECL CL_Time_MsToTicks(int64_t val);
  extern uint32_t  CL_CDECL CL_Mouse_GetLeftClick(void);
  extern void      CL_CDECL CL_Mouse_ClearClicks(void);
  (void)p0; (void)p1; (void)p2; (void)p3;
  const uint32_t use_custom = CL_GLOBAL_VAR(uint32_t, g_UseCustomResolution, 0x00a5d3b8);
  if (CL_GLOBAL_VAR(uint8_t, g_Title3DLogoEnabled, 0x006324d8) == 0U ||
      CL_GLOBAL_VAR(uint32_t, g_Unk006324ec, 0x006324ec) == 0U) {
    return 1U;
  }
  if (CL_GLOBAL_VAR(uint8_t, g_MoviePlayedFlag, 0x006324f1) != 0U) {
    if (CL_GLOBAL_VAR(uint8_t, g_MovieOffscreenMode_006324f0, 0x006324f0) == 1U && use_custom == 0U) {
      CL_Offscreen_BeginScene();
      CL_Offscreen_ClearZ();
    }
    uint32_t* tex_ent = CL_GLOBAL_PTR(uint32_t, g_MovieTexEntry_006322b0, 0x006322b0);
    if (tex_ent[0x88] != 0U) {
      CL_D3D_SetDefaultStates();
      CL_D3D_SetActiveTexture(reinterpret_cast<uintptr_t>(tex_ent));
      const float scr_w = (use_custom == 0U)
          ? static_cast<float>(CL_GLOBAL_VAR(uint32_t, g_ScreenW, 0x00630ba0))
          : static_cast<float>(CL_GLOBAL_VAR(uint32_t, g_CustomScreenW, 0x00a5d180));
      const int32_t vid_h = 256;
      const float quad_h = static_cast<float>(vid_h) * 0.001953125f * scr_w;
      const float y0 = (scr_w - quad_h) * 0.5f - 1.0f;
      const float y1 = y0 + quad_h;
      struct CL_MovieQuad {
        uint32_t z_bits;
        float r, g, b, a;
        float u, v;
        float x1, y1_v;
      };
      CL_MovieQuad mq = { 0x3f7d70a4U, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f, scr_w, y1 };
      CL_D3D_DrawPrim(4U, 4U, &mq, 2);
    }
    CL_Movie_TickCaption00404640();
    if (CL_GLOBAL_VAR(uint8_t, g_MovieOffscreenMode_006324f0, 0x006324f0) == 1U && use_custom == 0U) {
      CL_Offscreen_EndScene();
      CL_Offscreen_CompositeToScreen();
    }
    if (CL_GLOBAL_VAR(uint32_t, g_Unk006324e8, 0x006324e8) != 0U) {
      CL_Attract_TickIdleTimer();
    }
    const int64_t ticks = CL_Time_MsToTicks(0LL);
    if (static_cast<int64_t>(CL_GLOBAL_VAR(int32_t, g_MovieSkipDelay_005a5b04, 0x005a5b04)) < ticks &&
        CL_GLOBAL_VAR(uint32_t, g_Unk006324e8, 0x006324e8) == 0U) {
      uint32_t& trig0 = CL_GLOBAL_PTR(uint32_t, g_PadBtnTrigArr, 0x00ad9cf8)[0];
      if (CL_Mouse_GetLeftClick() != 0U) {
        CL_Mouse_ClearClicks();
        trig0 |= skip_mask;
      }
      if ((trig0 & skip_mask) != 0U) {
        CL_GLOBAL_VAR(int32_t, g_Unk005a5b00, 0x005a5b00) = -1;
        CL_GLOBAL_VAR(uint32_t, g_MovieSeqRemMask_006324dc, 0x006324dc) = 0U;
        return 1U;
      }
    }
  }
  return 0U;
}

// ---------------------------------------------------------------------------
// 0x00403d20 FUN_00403d20 (CL_Title_Movie_Tick)
// Plays Title attract movie (0x0f = MOVIE\TITLE.M1V -> TITLE.mp4) behind
// "PRESS START BUTTON" when enabled, falling back cleanly to TitleBG.tga.
// @verified: emu_ab, host_test
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" int32_t CL_CDECL CL_Title_Movie_Tick(int32_t state) {
  extern uint32_t CL_CDECL CL_Sound_ResetStreams(void);
#if defined(CL_VITA)
  (void)state;
  CL_Fade_AccelerateEnd();
  if (CL_GLOBAL_VAR(uint8_t, g_Title3DLogoEnabled, 0x006324d8) != 0U) {
    if (CL_Movie_IsPlaying() == 0U || g_av_clip_id != 0x0f) {
      if ((g_av_missing_clip_mask & (1U << 0x0fU)) == 0U && g_av_title_fail_streak < 2U) {
        if (CL_Movie_StartClip(0x0f, 1U) == 0) {
          ++g_av_title_fail_streak;
        }
      }
    }
    const uint8_t st = CL_Movie_StepAndDraw();
    CL_GLOBAL_VAR(uint8_t, g_MoviePlayedFlag, 0x006324f1) = 1U;
    if (st != 1U) {
      CL_Title_DrawFallbackBg();
    }
  } else {
    // Never deadlock CL_Title_MenuState case 2 (which waits for g_MoviePlayedFlag != 0).
    CL_GLOBAL_VAR(uint8_t, g_MoviePlayedFlag, 0x006324f1) = 1U;
    CL_Title_DrawFallbackBg();
  }
  return 8;
#else
  if (CL_GLOBAL_VAR(uint8_t, g_Title3DLogoEnabled, 0x006324d8) == 0U) {
    return 10;
  }
  switch (state) {
    case 0:
      break;
    case 1:
      return 2;
    case 2:
      CL_Sound_ResetStreams();
      return 8;
    default:
      return state + 1;
    case 8: {
      CL_GLOBAL_VAR(uint32_t, g_MovieLoopMode_005a5b08, 0x005a5b08) = 0U;
      CL_GLOBAL_VAR(uint32_t, g_MovieFlagE0_006324e0, 0x006324e0) = 1U;
      CL_GLOBAL_VAR(uint32_t, g_MovieFlagE4_006324e4, 0x006324e4) = 1U;
      CL_GLOBAL_VAR(uint32_t, g_Unk006324e8, 0x006324e8) = 1U;
      CL_Movie_ResolveClipPath(0xfU, 0U, 0xfU, 0U);
      if (CL_Movie_RenderFrame004041c0(0xfU, 0U, 0xfU, 0U, 0U) == 0U) {
        return 8;
      }
      CL_Title_StopMovie();
    }
    // fallthrough
    case 9:
      CL_Bgm_Stop();
      return (CL_GLOBAL_VAR(int32_t, g_Unk005a5b00, 0x005a5b00) != 0) ? 10 : 99;
  }
  if (kMovieSlotActive[0xf] < 0) {
    return 10;
  }
  CL_Title_StopMovie();
  CL_Fade_AccelerateEnd();
  CL_GLOBAL_VAR(int32_t, g_MovieSkipDelay_005a5b04, 0x005a5b04) = 10;
  CL_GLOBAL_VAR(int32_t, g_Unk005a5b00, 0x005a5b00) = -1;
  return 1;
#endif
}

// ---------------------------------------------------------------------------
// 0x00403ac0 FUN_00403ac0 (CL_Movie_StepState)
// @verified: emu_ab, host_test
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" int32_t CL_CDECL CL_Movie_StepState(
    int32_t seq_id, uint32_t param_2, uint32_t param_3, int32_t state) {
  extern uint32_t CL_CDECL CL_Pad_SetVibration(int32_t, int32_t, int32_t, int32_t, int32_t);
  extern uint32_t CL_CDECL CL_Sound_ResetStreams(void);
  extern int32_t  CL_CDECL CL_Bgm_PlayWithFade(int32_t track_id, int32_t fade_frames);
  if (CL_GLOBAL_VAR(uint8_t, g_Title3DLogoEnabled, 0x006324d8) == 0U) {
    return 10;
  }
#if defined(CL_VITA)
  extern void CL_CDECL CL_Movie_LoadCaptionFrames00404530(int32_t movie_idx);
  (void)param_2;
  (void)state;
  const uint8_t s8 = static_cast<uint8_t>(seq_id);
  const uint32_t trig = CL_GLOBAL_PTR(uint32_t, g_PadBtnTrigArr, 0x00ad9cf8)[0];
  auto prepare_clip_captions = [&](int32_t clip_idx) {
    const int32_t cap_en = (g_SeqCaptionEnable != 0 && movie_clip_allows_captions(clip_idx)) ? 1 : 0;
    if (cap_en != 0) {
      CL_Movie_LoadCaptionFrames00404530(clip_idx);
      CL_Movie_SelectCaptionTable00404600(clip_idx, static_cast<uint32_t>(clip_idx), 1);
    } else {
      CL_Movie_FreeAllTexSlots();
      CL_GLOBAL_VAR(uint32_t, g_Unk006324f4, 0x006324f4) = 0U;
      CL_Movie_SelectCaptionTable00404600(clip_idx, static_cast<uint32_t>(clip_idx), 0);
    }
  };
  if (g_SeqActive == false || g_SeqId != s8) {
    CL_Bgm_Stop();
    CL_Pad_SetVibration(2, 0, 0, 0, 0);
    CL_Fade_AccelerateEnd();
    g_SeqActive        = true;
    g_SeqId            = s8;
    g_SeqCaptionEnable = (param_3 != 0U) ? 1 : 0;
    g_SeqRemMask       = (seq_id >= 0 && seq_id < static_cast<int32_t>(kNumMovieSeqs))
                             ? (kMovieSeqMasks[seq_id] & 0x1ffffU) : 0U;
    g_SeqCurClip       = pop_next_clip_bit(g_SeqRemMask);
    if (g_SeqCurClip < 0 || CL_Movie_StartClip(g_SeqCurClip, 0U) == 0) {
      CL_Title_StopMovie();
      return 10;
    }
    prepare_clip_captions(g_SeqCurClip);
    return 8;
  }
  // Require either first decoded video frame (>=8 frames shown) or 45 frames fallback
  // so START never tears down SceAvPlayer mid-open before READY on real PS Vita hardware.
  const bool skip_ready = (g_av_has_video_frame && g_av_frame_cnt >= 8U) || (g_av_frame_cnt >= 45U);
  const bool user_skip = ((trig & 0x08a0U) != 0U) && skip_ready;
  if (user_skip) {
    cl_plat_diag_log("movie user_skip seq=%d clip=%d f=%u has_vid=%d trig=0x%x",
                     seq_id, g_av_clip_id, static_cast<unsigned>(g_av_frame_cnt),
                     g_av_has_video_frame ? 1 : 0, static_cast<unsigned>(trig));
    CL_Title_StopMovie();
    return 10;
  }
  const uint8_t st = CL_Movie_StepAndDraw();
  if (st == 0U) {
    cl_plat_diag_log("movie eof seq=%d clip=%d f=%u", seq_id, g_av_clip_id,
                     static_cast<unsigned>(g_av_frame_cnt));
    const int32_t next_clip = pop_next_clip_bit(g_SeqRemMask);
    if (next_clip >= 0 && CL_Movie_StartClip(next_clip, 0U) != 0) {
      g_SeqCurClip = next_clip;
      prepare_clip_captions(g_SeqCurClip);
      return 8;
    }
    CL_Title_StopMovie();
    return 10;
  }
  return 8;
#else
  uint32_t& rem_mask = CL_GLOBAL_VAR(uint32_t, g_MovieSeqRemMask_006324dc, 0x006324dc);
  int32_t& clip_idx = CL_GLOBAL_VAR(int32_t, g_MovieSeqClipIdx_00632118, 0x00632118);
  switch (state) {
    case 0:
      if (seq_id < 0 || seq_id >= static_cast<int32_t>(kNumMovieSeqs)) {
        return 10;
      }
      rem_mask = kMovieSeqMasks[seq_id];
      if (rem_mask == 0U) {
        return 10;
      }
      clip_idx = 0;
      do {
        if ((rem_mask & 1U) != 0U) {
          if (clip_idx < 0x11) {
            CL_Bgm_Stop();
            CL_Pad_SetVibration(2, 0, 0, 0, 0);
            CL_Fade_AccelerateEnd();
            CL_GLOBAL_VAR(int32_t, g_Unk005a5b00, 0x005a5b00) = -1;
            CL_GLOBAL_VAR(int32_t, g_MovieSkipDelay_005a5b04, 0x005a5b04) = 10;
            return 1;
          }
          return 10;
        }
        clip_idx += 1;
        rem_mask = static_cast<uint32_t>(static_cast<int32_t>(rem_mask) >> 1);
      } while (clip_idx < 0x11);
      return 10;
    case 1:
      if (clip_idx == 0xf) {
        CL_GLOBAL_VAR(uint32_t, g_MovieLoopMode_005a5b08, 0x005a5b08) = 0U;
        CL_GLOBAL_VAR(uint32_t, g_MovieFlagE0_006324e0, 0x006324e0) = 1U;
        CL_GLOBAL_VAR(uint32_t, g_MovieFlagE4_006324e4, 0x006324e4) = 1U;
        CL_GLOBAL_VAR(uint32_t, g_Unk006324e8, 0x006324e8) = 1U;
        return 2;
      }
      CL_GLOBAL_VAR(uint32_t, g_MovieLoopMode_005a5b08, 0x005a5b08) = 1U;
      CL_GLOBAL_VAR(uint32_t, g_MovieFlagE0_006324e0, 0x006324e0) = 0U;
      CL_GLOBAL_VAR(uint32_t, g_MovieFlagE4_006324e4, 0x006324e4) = 0U;
      CL_GLOBAL_VAR(uint32_t, g_Unk006324e8, 0x006324e8) = 0U;
      CL_Sound_ResetStreams();
      return 8;
    case 2:
      CL_Bgm_PlayWithFade(0x13, 0xf0);
      return 4;
    case 3:
      CL_Bgm_Stop();
      return 10;
    default:
      return state + 1;
    case 8:
      break;
    case 9:
      return 10;
  }
  if (clip_idx == 1) {
    param_3 = 0U;
  } else if (clip_idx == 0xc || clip_idx == 0xe || clip_idx == 0xf || clip_idx == 0x10) {
    param_2 = 0U;
    param_3 = 0U;
  }
  if (clip_idx >= 0 && clip_idx < static_cast<int32_t>(kNumMovieSlots) && kMovieSlotActive[clip_idx] >= 0) {
    CL_Movie_ResolveClipPath(static_cast<uint32_t>(clip_idx), param_2, static_cast<uint32_t>(seq_id), param_3);
    if (seq_id == 0x14) {
      CL_GLOBAL_VAR(int32_t, g_MovieSkipDelay_005a5b04, 0x005a5b04) = 0x9b;
    }
    const uint32_t skip_mask = (seq_id != 0x12) ? 0x800U : 0U;
    if (CL_Movie_RenderFrame004041c0(
            static_cast<uint32_t>(clip_idx), param_2, static_cast<uint32_t>(clip_idx), param_3, skip_mask) == 0U) {
      return 8;
    }
    CL_Title_StopMovie();
  }
  if (clip_idx == 0xf) {
    return 3;
  }
  rem_mask = static_cast<uint32_t>(static_cast<int32_t>(rem_mask) >> 1);
  clip_idx += 1;
  while (rem_mask != 0U && clip_idx <= 0x10) {
    if ((rem_mask & 1U) != 0U) {
      return 1;
    }
    clip_idx += 1;
    rem_mask = static_cast<uint32_t>(static_cast<int32_t>(rem_mask) >> 1);
  }
  return 9;
#endif
}

// helper: host unit-test wrapper for CL_Movie_StepState
extern "C" uint8_t CL_CDECL CL_Movie_TryPlaySequenceStep(uint8_t seq_id, uint32_t trig_buttons) {
  (void)trig_buttons;
  if (CL_Movie_HasPlayableMask(static_cast<uint32_t>(seq_id)) == 0U) {
    return 0U;
  }
  return (CL_Movie_StepState(static_cast<int32_t>(seq_id), 0U, 0U, 8) < 9) ? 1U : 0U;
}

} // namespace cl_decomp
