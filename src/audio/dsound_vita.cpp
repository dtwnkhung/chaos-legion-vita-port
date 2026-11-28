#include "audio/dsound_vita.h"
#include <math.h>
#include <psp2/audioout.h>
#include <psp2/kernel/cpu.h>
#include <psp2/kernel/threadmgr.h>
#include <string.h>

namespace cl_vita {

struct MixerVoice {
  const AudioClip* clip;
  size_t cursor_frames;
  float gain;
  bool loop;
  bool active;
};

static int g_audio_port = -1;
static SceUID g_audio_thread = -1;
static SceUID g_voice_mtx = -1;
static volatile bool g_audio_running = false;
static MixerVoice g_voices[kAudioMaxVoices];
static int16_t g_mix_buf[kAudioGrainSamples * 2];
static volatile AudioBgmStreamCb g_bgm_cb = nullptr;
static void* volatile g_bgm_user = nullptr;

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
    for (int v = 0; v < kAudioMaxVoices; ++v) {
      MixerVoice& voice = g_voices[v];
      if (!voice.active || !voice.clip || !voice.clip->valid || voice.clip->samples.empty()) {
        continue;
      }
      const AudioClip* clip = voice.clip;
      const uint16_t ch = clip->channels == 2 ? 2 : 1;
      const size_t total_frames = clip->samples.size() / ch;
      if (total_frames == 0) {
        voice.active = false;
        continue;
      }

      int32_t gain_q15 = static_cast<int32_t>(voice.gain * 32768.0f + 0.5f);
      if (gain_q15 < 0) gain_q15 = 0;
      for (int i = 0; i < kAudioGrainSamples; ++i) {
        if (voice.cursor_frames >= total_frames) {
          if (voice.loop) {
            voice.cursor_frames = 0;
          } else {
            voice.active = false;
            break;
          }
        }
        const int32_t l = clip->samples[voice.cursor_frames * ch];
        const int32_t r = (ch == 2) ? clip->samples[voice.cursor_frames * 2 + 1] : l;
        accum[i * 2 + 0] += (l * gain_q15) >> 15;
        accum[i * 2 + 1] += (r * gain_q15) >> 15;
        voice.cursor_frames++;
      }
    }
    voice_unlock();

    const AudioBgmStreamCb bgm_cb = g_bgm_cb;
    if (bgm_cb) {
      int16_t bgm_tmp[kAudioGrainSamples * 2];
      memset(bgm_tmp, 0, sizeof(bgm_tmp));
      bgm_cb(bgm_tmp, kAudioGrainSamples, g_bgm_user);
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

    sceAudioOutOutput(g_audio_port, g_mix_buf);
  }
  return 0;
}

bool audio_init(int sample_rate) {
  memset(g_voices, 0, sizeof(g_voices));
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

int audio_play_clip(const AudioClip* clip, float gain, bool loop) {
  if (!clip || !clip->valid || clip->samples.empty()) return -1;
  voice_lock();
  for (int i = 0; i < kAudioMaxVoices; ++i) {
    if (!g_voices[i].active) {
      g_voices[i].clip = clip;
      g_voices[i].cursor_frames = 0;
      g_voices[i].gain = gain;
      g_voices[i].loop = loop;
      g_voices[i].active = true;
      voice_unlock();
      return i;
    }
  }
  voice_unlock();
  return -1;
}

void audio_stop_voice(int voice_idx) {
  if (voice_idx >= 0 && voice_idx < kAudioMaxVoices) {
    voice_lock();
    g_voices[voice_idx].active = false;
    g_voices[voice_idx].clip = nullptr;
    voice_unlock();
  }
}

void audio_stop_all_voices() {
  voice_lock();
  for (int i = 0; i < kAudioMaxVoices; ++i) {
    g_voices[i].active = false;
    g_voices[i].clip = nullptr;
    g_voices[i].cursor_frames = 0;
  }
  voice_unlock();
}

static inline int16_t rd_i16(const uint8_t* p) {
  return static_cast<int16_t>(rd_u16(p));
}

static const int16_t kImaStepTable[89] = {
    7,     8,     9,     10,    11,    12,    13,    14,    16,    17,    19,    21,    23,
    25,    28,    31,    34,    37,    41,    45,    50,    55,    60,    66,    73,    80,
    88,    97,    107,   118,   130,   143,   157,   173,   190,   209,   230,   253,   279,
    307,   337,   371,   408,   449,   494,   544,   598,   658,   724,   796,   876,   963,
    1060,  1166,  1282,  1411,  1552,  1707,  1878,  2066,  2272,  2499,  2749,  3024,  3327,
    3660,  4026,  4428,  4871,  5358,  5894,  6484,  7132,  7845,  8630,  9493,  10442, 11487,
    12635, 13899, 15289, 16818, 18500, 20350, 22385, 24623, 27086, 29794, 32767,
};

static const int8_t kImaIndexTable[16] = {
    -1, -1, -1, -1, 2, 4, 6, 8,
    -1, -1, -1, -1, 2, 4, 6, 8,
};

static int16_t ima_decode_nibble(uint8_t nibble, int32_t& predictor, int32_t& step_index) {
  const int32_t step = kImaStepTable[step_index];
  int32_t diff = step >> 3;
  if (nibble & 4U) diff += step;
  if (nibble & 2U) diff += step >> 1;
  if (nibble & 1U) diff += step >> 2;
  if (nibble & 8U) {
    predictor -= diff;
  } else {
    predictor += diff;
  }
  if (predictor > 32767) predictor = 32767;
  if (predictor < -32768) predictor = -32768;

  step_index += kImaIndexTable[nibble & 0x0fU];
  if (step_index < 0) step_index = 0;
  if (step_index > 88) step_index = 88;
  return static_cast<int16_t>(predictor);
}

static bool decode_ima_adpcm_stream(const uint8_t* src, size_t src_len,
                                    uint16_t channels, uint16_t block_align,
                                    std::vector<int16_t>& out_pcm) {
  if ((channels != 1 && channels != 2) || block_align < channels * 4U) {
    return false;
  }
  out_pcm.clear();
  const size_t full_blocks = src_len / block_align;
  if (full_blocks == 0) return false;

  for (size_t b = 0; b < full_blocks; ++b) {
    const uint8_t* blk = src + b * block_align;
    int32_t pred[2] = {0, 0};
    int32_t step_idx[2] = {0, 0};
    for (uint16_t ch = 0; ch < channels; ++ch) {
      pred[ch] = rd_i16(blk + ch * 4U);
      step_idx[ch] = blk[ch * 4U + 2U];
      if (step_idx[ch] > 88) step_idx[ch] = 88;
    }

    for (uint16_t ch = 0; ch < channels; ++ch) {
      out_pcm.push_back(static_cast<int16_t>(pred[ch]));
    }

    const size_t payload_off = static_cast<size_t>(channels) * 4U;
    if (channels == 1) {
      for (size_t i = payload_off; i < block_align; ++i) {
        const uint8_t byte_val = blk[i];
        out_pcm.push_back(ima_decode_nibble(byte_val & 0x0fU, pred[0], step_idx[0]));
        out_pcm.push_back(ima_decode_nibble((byte_val >> 4) & 0x0fU, pred[0], step_idx[0]));
      }
    } else {
      // Stereo IMA-ADPCM alternates 4-byte (8-sample) runs between Left and Right channels.
      for (size_t i = payload_off; i + 8 <= block_align; i += 8) {
        int16_t ch_samples[2][8]{};
        for (int w = 0; w < 4; ++w) {
          const uint8_t bl = blk[i + static_cast<size_t>(w)];
          const uint8_t br = blk[i + 4U + static_cast<size_t>(w)];
          ch_samples[0][w * 2 + 0] = ima_decode_nibble(bl & 0x0fU, pred[0], step_idx[0]);
          ch_samples[0][w * 2 + 1] = ima_decode_nibble((bl >> 4) & 0x0fU, pred[0], step_idx[0]);
          ch_samples[1][w * 2 + 0] = ima_decode_nibble(br & 0x0fU, pred[1], step_idx[1]);
          ch_samples[1][w * 2 + 1] = ima_decode_nibble((br >> 4) & 0x0fU, pred[1], step_idx[1]);
        }
        for (int s = 0; s < 8; ++s) {
          out_pcm.push_back(ch_samples[0][s]);
          out_pcm.push_back(ch_samples[1][s]);
        }
      }
    }
  }
  return !out_pcm.empty();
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
    if (!decode_ima_adpcm_stream(data + data_off, data_len, channels, block_align, out_clip.samples)) {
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
  g_bgm_user = user;
  g_bgm_cb = cb;
}

void audio_shutdown() {
  g_bgm_cb = nullptr;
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
