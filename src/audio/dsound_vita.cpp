#include "audio/dsound_vita.h"
#include <math.h>
#include <psp2/audioout.h>
#include <psp2/kernel/cpu.h>
#include <psp2/kernel/threadmgr.h>
#include <string.h>

namespace cl_vita {

static int g_audio_port = -1;
static SceUID g_audio_thread = -1;
static SceUID g_voice_mtx = -1;
static volatile bool g_audio_running = false;
static AudioMixerCore g_mixer{};
static int16_t g_mix_buf[kAudioGrainSamples * 2];
static AudioBgmStreamCb g_bgm_cb = nullptr;
static void* g_bgm_user = nullptr;

static inline void voice_lock() {
  if (g_voice_mtx >= 0) sceKernelLockMutex(g_voice_mtx, 1, nullptr);
}
static inline void voice_unlock() {
  if (g_voice_mtx >= 0) sceKernelUnlockMutex(g_voice_mtx, 1);
}

static inline uint16_t rd_u16(const uint8_t* p) {
  return static_cast<uint16_t>(p[0]) | (static_cast<uint16_t>(p[1]) << 8);
}

static inline uint32_t rd_u32(const uint8_t* p) {
  return static_cast<uint32_t>(p[0]) |
         (static_cast<uint32_t>(p[1]) << 8) |
         (static_cast<uint32_t>(p[2]) << 16) |
         (static_cast<uint32_t>(p[3]) << 24);
}

static int audio_mixer_thread(SceSize args, void* argp) {
  (void)args;
  (void)argp;

  int32_t accum[kAudioGrainSamples * 2];
  while (g_audio_running) {
    memset(accum, 0, sizeof(accum));

    voice_lock();
    g_mixer.mix_into(accum, kAudioGrainSamples);
    const AudioBgmStreamCb bgm_cb = g_bgm_cb;
    void* const bgm_user = g_bgm_user;
    voice_unlock();

    if (bgm_cb) {
      int16_t bgm_tmp[kAudioGrainSamples * 2];
      memset(bgm_tmp, 0, sizeof(bgm_tmp));
      bgm_cb(bgm_tmp, kAudioGrainSamples, bgm_user);
      for (int i = 0; i < kAudioGrainSamples * 2; ++i) {
        accum[i] += static_cast<int32_t>(bgm_tmp[i]);
      }
    }

    for (int i = 0; i < kAudioGrainSamples * 2; ++i) {
      int32_t s = accum[i];
      if (s > 32767) s = 32767;
      if (s < -32768) s = -32768;
      g_mix_buf[i] = static_cast<int16_t>(s);
    }

    (void)sceAudioOutOutput(g_audio_port, g_mix_buf);
  }
  return 0;
}

bool audio_init(int sample_rate) {
  g_mixer.reset();
  if (g_voice_mtx < 0) {
    g_voice_mtx = sceKernelCreateMutex("cl_voice_mtx", 0, 0, nullptr);
  }
  g_audio_port = sceAudioOutOpenPort(SCE_AUDIO_OUT_PORT_TYPE_BGM, kAudioGrainSamples,
                                     sample_rate, SCE_AUDIO_OUT_MODE_STEREO);
  if (g_audio_port < 0) {
    return false;
  }

  g_audio_running = true;
  // Pin SFX mixer + Ogg Vorbis BGM decoding to Vita Core 1 so Core 0 stays dedicated to game + vitaGL.
  g_audio_thread = sceKernelCreateThread("cl_audio_mixer", audio_mixer_thread,
                                         0x10000100, 0x10000, 0,
                                         SCE_KERNEL_CPU_MASK_USER_1, nullptr);
  if (g_audio_thread >= 0) {
    sceKernelStartThread(g_audio_thread, 0, nullptr);
  }
  return true;
}

int audio_play_clip(const AudioClip* clip, float gain, bool loop, int32_t priority, int32_t group_id) {
  if (!clip || !clip->has_audio()) return -1;
  voice_lock();
  const int idx = g_mixer.play_clip(clip, gain, loop, priority, group_id);
  voice_unlock();
  return idx;
}

void audio_stop_voice(int voice_idx) {
  if (voice_idx >= 0 && voice_idx < kAudioMaxVoices) {
    voice_lock();
    g_mixer.stop_voice(voice_idx);
    voice_unlock();
  }
}

void audio_stop_group_voices(int32_t group_id) {
  voice_lock();
  g_mixer.stop_group_voices(group_id);
  voice_unlock();
}

void audio_stop_all_voices() {
  voice_lock();
  g_mixer.stop_all_voices();
  voice_unlock();
}

static inline int16_t rd_i16(const uint8_t* p) {
  return static_cast<int16_t>(rd_u16(p));
}

static bool store_ima_adpcm_compressed(const uint8_t* src, size_t src_len,
                                       uint16_t channels, uint16_t block_align,
                                       AudioClip& out_clip) {
  if ((channels != 1 && channels != 2) || block_align < channels * 4U) {
    return false;
  }
  const size_t full_blocks = src_len / block_align;
  if (full_blocks == 0U) return false;
  const size_t payload_off = static_cast<size_t>(channels) * 4U;
  const uint16_t frames_per_block = (channels == 1U)
      ? static_cast<uint16_t>(1U + (block_align - payload_off) * 2U)
      : static_cast<uint16_t>(1U + ((block_align - payload_off) / 8U) * 8U);
  if (frames_per_block == 0U) return false;

  const size_t keep_bytes = full_blocks * block_align;
  out_clip.adpcm_data.assign(src, src + keep_bytes);
  out_clip.adpcm_block_align = block_align;
  out_clip.adpcm_frames_per_block = frames_per_block;
  out_clip.adpcm_total_frames = full_blocks * frames_per_block;
  return true;
}

bool audio_decode_wav(const uint8_t* data, size_t size, AudioClip& out_clip) {
  out_clip = AudioClip{};
  if (!data || size < 44) return false;
  if (memcmp(data, "RIFF", 4) != 0 || memcmp(data + 8, "WAVE", 4) != 0) return false;

  uint16_t fmt_tag = 0;
  uint16_t channels = 0;
  uint32_t sample_rate = 0;
  uint16_t block_align = 0;
  uint16_t bits_per_sample = 0;
  size_t data_off = 0;
  uint32_t data_len = 0;

  size_t pos = 12;
  while (pos + 8 <= size) {
    const uint32_t chunk_len = rd_u32(data + pos + 4);
    if (pos + 8 + chunk_len > size) break;
    if (memcmp(data + pos, "fmt ", 4) == 0 && chunk_len >= 16) {
      fmt_tag = rd_u16(data + pos + 8);
      channels = rd_u16(data + pos + 10);
      sample_rate = rd_u32(data + pos + 12);
      block_align = rd_u16(data + pos + 20);
      bits_per_sample = rd_u16(data + pos + 22);
    } else if (memcmp(data + pos, "data", 4) == 0) {
      data_off = pos + 8;
      data_len = chunk_len;
      break;
    }
    pos += 8 + ((chunk_len + 1U) & ~1U);
  }

  if ((channels != 1 && channels != 2) || data_off == 0 || data_len < 2 ||
      data_off + data_len > size) {
    return false;
  }

  if (fmt_tag == 1 && bits_per_sample == 16) {
    const size_t sample_count = data_len / 2;
    out_clip.samples.resize(sample_count);
    for (size_t i = 0; i < sample_count; ++i) {
      out_clip.samples[i] = rd_i16(data + data_off + i * 2);
    }
    out_clip.sample_rate = sample_rate;
    out_clip.channels = channels;
    out_clip.valid = true;
    return true;
  }

  if (fmt_tag == 0x0011 && bits_per_sample == 4) {
    // Store compressed 4-bit IMA-ADPCM directly (4x RAM reduction; decoded on-the-fly in AudioMixerCore).
    if (!store_ima_adpcm_compressed(data + data_off, data_len, channels, block_align, out_clip)) {
      return false;
    }
    out_clip.sample_rate = sample_rate;
    out_clip.channels = channels;
    out_clip.valid = true;
    return true;
  }

  return false;
}

size_t audio_scan_gsd_bank(const std::vector<uint8_t>& gsd_bytes, std::vector<AudioClip>& out_clips) {
  out_clips.clear();
  if (gsd_bytes.size() < 44) return 0;

  for (size_t i = 0; i + 44 <= gsd_bytes.size(); i += 4) {
    if (memcmp(gsd_bytes.data() + i, "RIFF", 4) == 0 &&
        memcmp(gsd_bytes.data() + i + 8, "WAVE", 4) == 0) {
      const uint32_t riff_len = rd_u32(gsd_bytes.data() + i + 4) + 8;
      if (i + riff_len <= gsd_bytes.size()) {
        AudioClip clip{};
        if (audio_decode_wav(gsd_bytes.data() + i, riff_len, clip)) {
          out_clips.push_back(static_cast<AudioClip&&>(clip));
        }
      }
    }
  }
  return out_clips.size();
}

bool audio_probe_ikm_ogg(const uint8_t* data, size_t size, size_t& out_ogg_offset, bool& out_has_audio_payload) {
  out_ogg_offset = 0;
  out_has_audio_payload = false;
  if (!data || size < 0x38) return false;
  if (memcmp(data, "IKM", 3) != 0) return false;

  for (size_t i = 0x10; i + 4 <= size && i < 0x100; ++i) {
    if (memcmp(data + i, "OggS", 4) == 0) {
      out_ogg_offset = i;
      break;
    }
  }
  if (out_ogg_offset == 0) return false;

  const size_t check_start = (size > 0x4000) ? 0x4000 : out_ogg_offset + 0x100;
  const size_t check_end = (check_start + 0x2000 < size) ? (check_start + 0x2000) : size;
  for (size_t i = check_start; i < check_end; ++i) {
    if (data[i] != 0) {
      out_has_audio_payload = true;
      break;
    }
  }
  return true;
}

AudioClip audio_make_ui_tone(float freq_hz, float duration_sec, float gain) {
  AudioClip clip{};
  const uint32_t sr = 44100;
  const size_t frames = static_cast<size_t>(static_cast<float>(sr) * duration_sec);
  clip.samples.resize(frames * 2);
  clip.sample_rate = sr;
  clip.channels = 2;
  for (size_t i = 0; i < frames; ++i) {
    const float t = static_cast<float>(i) / static_cast<float>(sr);
    const float env = 1.0f - (static_cast<float>(i) / static_cast<float>(frames));
    const float s = sinf(2.0f * 3.14159265f * freq_hz * t) * env * gain * 32767.0f;
    const int16_t v = static_cast<int16_t>(s);
    clip.samples[i * 2 + 0] = v;
    clip.samples[i * 2 + 1] = v;
  }
  clip.valid = true;
  return clip;
}

void audio_set_bgm_callback(AudioBgmStreamCb cb, void* user) {
  voice_lock();
  g_bgm_user = user;
  g_bgm_cb = cb;
  voice_unlock();
}

void audio_shutdown() {
  voice_lock();
  g_bgm_cb = nullptr;
  g_bgm_user = nullptr;
  voice_unlock();
  g_audio_running = false;
  if (g_audio_thread >= 0) {
    sceKernelWaitThreadEnd(g_audio_thread, nullptr, nullptr);
    sceKernelDeleteThread(g_audio_thread);
    g_audio_thread = -1;
  }
  if (g_audio_port >= 0) {
    sceAudioOutReleasePort(g_audio_port);
    g_audio_port = -1;
  }
}

} // namespace cl_vita
