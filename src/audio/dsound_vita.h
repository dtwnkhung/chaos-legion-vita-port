#pragma once
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <vector>

namespace cl_vita {

static constexpr int kAudioMaxVoices = 32;
static constexpr int kAudioGrainSamples = 1024;

static constexpr int16_t kImaStepTable[89] = {
    7,     8,     9,     10,    11,    12,    13,    14,    16,    17,    19,    21,    23,
    25,    28,    31,    34,    37,    41,    45,    50,    55,    60,    66,    73,    80,
    88,    97,    107,   118,   130,   143,   157,   173,   190,   209,   230,   253,   279,
    307,   337,   371,   408,   449,   494,   544,   598,   658,   724,   796,   876,   963,
    1060,  1166,  1282,  1411,  1552,  1707,  1878,  2066,  2272,  2499,  2749,  3024,  3327,
    3660,  4026,  4428,  4871,  5358,  5894,  6484,  7132,  7845,  8630,  9493,  10442, 11487,
    12635, 13899, 15289, 16818, 18500, 20350, 22385, 24623, 27086, 29794, 32767,
};

static constexpr int8_t kImaIndexTable[16] = {
    -1, -1, -1, -1, 2, 4, 6, 8,
    -1, -1, -1, -1, 2, 4, 6, 8,
};

static inline int16_t ima_decode_nibble_inline(uint8_t nibble, int32_t& predictor, int32_t& step_index) {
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

static inline int16_t ima_rd_i16_le(const uint8_t* p) {
  return static_cast<int16_t>(static_cast<uint16_t>(p[0]) | (static_cast<uint16_t>(p[1]) << 8));
}

/** Audio buffer: either uncompressed 16-bit PCM or compressed 4-bit MS IMA-ADPCM (decoded on-the-fly in mixer). */
struct AudioClip {
  std::vector<int16_t> samples;
  std::vector<uint8_t> adpcm_data;
  size_t adpcm_total_frames = 0U;
  uint32_t sample_rate = 0U;
  uint16_t channels = 0U;
  uint16_t adpcm_block_align = 0U;
  uint16_t adpcm_frames_per_block = 0U;
  bool valid = false;

  inline bool is_adpcm() const {
    return adpcm_block_align > 0U && adpcm_frames_per_block > 0U && !adpcm_data.empty() && adpcm_total_frames > 0U;
  }
  inline bool has_audio() const {
    return valid && (!samples.empty() || is_adpcm());
  }
  inline size_t total_frames() const {
    if (is_adpcm()) return adpcm_total_frames;
    const uint16_t ch = (channels == 2U) ? 2U : 1U;
    return samples.size() / ch;
  }
};

struct MixerVoice {
  const AudioClip* clip = nullptr;
  size_t cursor_frames = 0U;
  size_t adpcm_block_idx = 0U;
  uint16_t adpcm_frame_in_block = 0U;
  uint16_t adpcm_byte_off = 0U;
  int32_t adpcm_pred[2] = {0, 0};
  int32_t adpcm_step_idx[2] = {0, 0};
  int16_t adpcm_stereo_buf[2][8]{};
  uint8_t adpcm_stereo_pos = 8U;
  float gain = 0.0f;
  int32_t priority = 0;
  int32_t group_id = -1;
  uint64_t play_seq = 0ULL;
  bool loop = false;
  bool active = false;

  inline void reset_adpcm() {
    adpcm_block_idx = 0U;
    adpcm_frame_in_block = 0U;
    adpcm_byte_off = 0U;
    adpcm_pred[0] = 0;
    adpcm_pred[1] = 0;
    adpcm_step_idx[0] = 0;
    adpcm_step_idx[1] = 0;
    adpcm_stereo_pos = 8U;
  }
};

/** Pure host-testable polyphonic voice pool + mixer core shared by dsound_vita.cpp and host stress tests.
 *  Implements priority + oldest-voice stealing, per-group voice eviction on GSD bank reload,
 *  and guaranteed reclamation of finished or invalid voices. */
struct AudioMixerCore {
  MixerVoice voices[kAudioMaxVoices]{};
  int max_voices = kAudioMaxVoices;
  float se_master_gain = 1.0f;
  uint64_t next_seq = 1ULL;
  uint64_t total_played = 0ULL;
  uint64_t total_stolen = 0ULL;
  uint64_t total_reclaimed = 0ULL;

  void reset() {
    for (int i = 0; i < kAudioMaxVoices; ++i) {
      voices[i] = MixerVoice{};
    }
    max_voices = kAudioMaxVoices;
    se_master_gain = 1.0f;
    next_seq = 1ULL;
    total_played = 0ULL;
    total_stolen = 0ULL;
    total_reclaimed = 0ULL;
  }

  void set_max_voices(int n) {
    if (n < 1) n = 1;
    if (n > kAudioMaxVoices) n = kAudioMaxVoices;
    max_voices = n;
    for (int i = max_voices; i < kAudioMaxVoices; ++i) {
      if (voices[i].active) {
        voices[i].active = false;
        voices[i].clip = nullptr;
        voices[i].cursor_frames = 0U;
        voices[i].group_id = -1;
        ++total_reclaimed;
      }
    }
  }

  void set_se_master_gain(float g) {
    if (g < 0.0f) g = 0.0f;
    if (g > 1.0f) g = 1.0f;
    se_master_gain = g;
  }

  int active_count() const {
    int n = 0;
    const int cap = (max_voices > 0 && max_voices <= kAudioMaxVoices) ? max_voices : kAudioMaxVoices;
    for (int i = 0; i < cap; ++i) {
      if (voices[i].active) ++n;
    }
    return n;
  }

  int play_clip(const AudioClip* clip, float gain = 1.0f, bool loop = false,
                int32_t priority = 0, int32_t group_id = -1) {
    if (!clip || !clip->has_audio()) return -1;
    if (gain <= 0.0f) return -1;

    const int cap = (max_voices > 0 && max_voices <= kAudioMaxVoices) ? max_voices : kAudioMaxVoices;
    int slot = -1;
    for (int i = 0; i < cap; ++i) {
      if (!voices[i].active) {
        slot = i;
        break;
      }
    }

    // Voice pool full: steal lowest-priority non-looping voice (tie-break by oldest play_seq).
    // Fallback if all voices are looping: steal oldest looping voice.
    if (slot < 0) {
      int best_nonloop = -1;
      int best_any = -1;
      for (int i = 0; i < cap; ++i) {
        const MixerVoice& v = voices[i];
        if (!v.loop) {
          if (best_nonloop < 0 ||
              v.priority < voices[best_nonloop].priority ||
              (v.priority == voices[best_nonloop].priority && v.play_seq < voices[best_nonloop].play_seq)) {
            best_nonloop = i;
          }
        }
        if (best_any < 0 ||
            v.priority < voices[best_any].priority ||
            (v.priority == voices[best_any].priority && v.play_seq < voices[best_any].play_seq)) {
          best_any = i;
        }
      }
      slot = (best_nonloop >= 0) ? best_nonloop : best_any;
      if (slot < 0) return -1;
      ++total_stolen;
    }

    MixerVoice& dst = voices[slot];
    dst.clip = clip;
    dst.cursor_frames = 0U;
    dst.reset_adpcm();
    dst.gain = gain;
    dst.priority = priority;
    dst.group_id = group_id;
    dst.play_seq = next_seq++;
    dst.loop = loop;
    dst.active = true;
    ++total_played;
    return slot;
  }

  void stop_voice(int voice_idx) {
    if (voice_idx >= 0 && voice_idx < kAudioMaxVoices) {
      if (voices[voice_idx].active) ++total_reclaimed;
      voices[voice_idx].active = false;
      voices[voice_idx].clip = nullptr;
      voices[voice_idx].cursor_frames = 0U;
      voices[voice_idx].group_id = -1;
    }
  }

  void stop_group_voices(int32_t group_id) {
    for (int i = 0; i < kAudioMaxVoices; ++i) {
      if (voices[i].active && voices[i].group_id == group_id) {
        voices[i].active = false;
        voices[i].clip = nullptr;
        voices[i].cursor_frames = 0U;
        voices[i].group_id = -1;
        ++total_reclaimed;
      }
    }
  }

  void stop_all_voices() {
    for (int i = 0; i < kAudioMaxVoices; ++i) {
      if (voices[i].active) ++total_reclaimed;
      voices[i].active = false;
      voices[i].clip = nullptr;
      voices[i].cursor_frames = 0U;
      voices[i].group_id = -1;
    }
  }

  // Decode one frame (left, right) from a compressed IMA-ADPCM AudioClip at voice's current position.
  static inline void decode_adpcm_frame(MixerVoice& voice, const AudioClip* clip, int32_t& out_l, int32_t& out_r) {
    const uint16_t ch = (clip->channels == 2U) ? 2U : 1U;
    const uint16_t ba = clip->adpcm_block_align;
    const uint8_t* blk = clip->adpcm_data.data() + voice.adpcm_block_idx * ba;

    if (voice.adpcm_frame_in_block == 0U) {
      for (uint16_t c = 0U; c < ch; ++c) {
        voice.adpcm_pred[c] = ima_rd_i16_le(blk + c * 4U);
        int32_t si = blk[c * 4U + 2U];
        if (si > 88) si = 88;
        voice.adpcm_step_idx[c] = si;
      }
      voice.adpcm_byte_off = static_cast<uint16_t>(ch * 4U);
      voice.adpcm_stereo_pos = 8U;
      out_l = voice.adpcm_pred[0];
      out_r = (ch == 2U) ? voice.adpcm_pred[1] : out_l;
    } else if (ch == 1U) {
      const uint8_t byte_val = blk[voice.adpcm_byte_off];
      int16_t s;
      if ((voice.adpcm_frame_in_block & 1U) != 0U) {
        s = ima_decode_nibble_inline(byte_val & 0x0fU, voice.adpcm_pred[0], voice.adpcm_step_idx[0]);
      } else {
        s = ima_decode_nibble_inline((byte_val >> 4U) & 0x0fU, voice.adpcm_pred[0], voice.adpcm_step_idx[0]);
        voice.adpcm_byte_off++;
      }
      out_l = s;
      out_r = s;
    } else {
      if (voice.adpcm_stereo_pos >= 8U) {
        const size_t i = voice.adpcm_byte_off;
        for (int w = 0; w < 4; ++w) {
          const uint8_t bl = blk[i + static_cast<size_t>(w)];
          const uint8_t br = blk[i + 4U + static_cast<size_t>(w)];
          voice.adpcm_stereo_buf[0][w * 2 + 0] = ima_decode_nibble_inline(bl & 0x0fU, voice.adpcm_pred[0], voice.adpcm_step_idx[0]);
          voice.adpcm_stereo_buf[0][w * 2 + 1] = ima_decode_nibble_inline((bl >> 4U) & 0x0fU, voice.adpcm_pred[0], voice.adpcm_step_idx[0]);
          voice.adpcm_stereo_buf[1][w * 2 + 0] = ima_decode_nibble_inline(br & 0x0fU, voice.adpcm_pred[1], voice.adpcm_step_idx[1]);
          voice.adpcm_stereo_buf[1][w * 2 + 1] = ima_decode_nibble_inline((br >> 4U) & 0x0fU, voice.adpcm_pred[1], voice.adpcm_step_idx[1]);
        }
        voice.adpcm_byte_off = static_cast<uint16_t>(voice.adpcm_byte_off + 8U);
        voice.adpcm_stereo_pos = 0U;
      }
      out_l = voice.adpcm_stereo_buf[0][voice.adpcm_stereo_pos];
      out_r = voice.adpcm_stereo_buf[1][voice.adpcm_stereo_pos];
      voice.adpcm_stereo_pos++;
    }

    voice.adpcm_frame_in_block++;
    if (voice.adpcm_frame_in_block >= clip->adpcm_frames_per_block) {
      voice.adpcm_frame_in_block = 0U;
      voice.adpcm_block_idx++;
    }
  }

  // Mix active voices into accum[frames*2] (caller zeroes accum beforehand).
  void mix_into(int32_t* accum, int frames) {
    if (!accum || frames <= 0) return;
    const int cap = (max_voices > 0 && max_voices <= kAudioMaxVoices) ? max_voices : kAudioMaxVoices;
    for (int v = 0; v < cap; ++v) {
      MixerVoice& voice = voices[v];
      if (!voice.active) continue;
      if (!voice.clip || !voice.clip->has_audio()) {
        voice.active = false;
        voice.clip = nullptr;
        ++total_reclaimed;
        continue;
      }
      const AudioClip* clip = voice.clip;
      const bool adpcm = clip->is_adpcm();
      const uint16_t ch = (clip->channels == 2U) ? 2U : 1U;
      const size_t total_frames = clip->total_frames();
      if (total_frames == 0U) {
        voice.active = false;
        voice.clip = nullptr;
        ++total_reclaimed;
        continue;
      }

      const float eff_gain = voice.gain * se_master_gain;
      int32_t gain_q15 = static_cast<int32_t>(eff_gain * 32768.0f + 0.5f);
      if (gain_q15 < 0) gain_q15 = 0;
      for (int i = 0; i < frames; ++i) {
        if (voice.cursor_frames >= total_frames) {
          if (voice.loop) {
            voice.cursor_frames = 0U;
            if (adpcm) voice.reset_adpcm();
          } else {
            voice.active = false;
            voice.clip = nullptr;
            ++total_reclaimed;
            break;
          }
        }
        int32_t l = 0;
        int32_t r = 0;
        if (adpcm) {
          decode_adpcm_frame(voice, clip, l, r);
        } else {
          l = clip->samples[voice.cursor_frames * ch];
          r = (ch == 2U) ? clip->samples[voice.cursor_frames * 2U + 1U] : l;
        }
        if (gain_q15 > 0) {
          accum[i * 2 + 0] += (l * gain_q15) >> 15;
          accum[i * 2 + 1] += (r * gain_q15) >> 15;
        }
        voice.cursor_frames++;
      }
      if (voice.active && !voice.loop && voice.cursor_frames >= total_frames) {
        voice.active = false;
        voice.clip = nullptr;
        ++total_reclaimed;
      }
    }
  }
};

/** Initialize sceAudioOut port and start background mixer thread. */
bool audio_init(int sample_rate = 44100);

/** Play a PCM clip on a free (or stolen) voice; returns voice index [0..31] or -1. */
int audio_play_clip(const AudioClip* clip, float gain = 1.0f, bool loop = false,
                    int32_t priority = 0, int32_t group_id = -1);

/** Stop an active voice. */
void audio_stop_voice(int voice_idx);

/** Stop all active mixer voices belonging to a specific GSD sound group (synchronized with mixer thread). */
void audio_stop_group_voices(int32_t group_id);

/** Stop all active mixer voices cleanly (synchronized with mixer thread). */
void audio_stop_all_voices();

/** Set maximum concurrent SE voice cap [1..kAudioMaxVoices] (OPTIONS -> SOUND -> SE PLAY MAX). */
void audio_set_max_voices(int max_ch);

/** Get active maximum concurrent SE voice cap [1..kAudioMaxVoices]. */
int audio_get_max_voices();

/** Set master SE output gain [0.0f..1.0f] (OPTIONS -> SOUND -> SE VOLUME). */
void audio_set_se_master_gain(float gain);

/** Get master SE output gain [0.0f..1.0f]. */
float audio_get_se_master_gain();

/** Decode a standard RIFF/WAVE PCM16 or MS IMA-ADPCM (0x11) buffer into AudioClip. */
bool audio_decode_wav(const uint8_t* data, size_t size, AudioClip& out_clip);

/** Scan a Chaos Legion .GSD sound bank for embedded RIFF/WAVE entries. */
size_t audio_scan_gsd_bank(const std::vector<uint8_t>& gsd_bytes, std::vector<AudioClip>& out_clips);

/** Inspect a Chaos Legion .IKM BGM container ("IKM\0" header + "OggS" stream + non-zero payload). */
bool audio_probe_ikm_ogg(const uint8_t* data, size_t size, size_t& out_ogg_offset, bool& out_has_audio_payload);

/** Generate a short stereo UI chime PCM clip (for bring-up feedback before .gsd assets). */
AudioClip audio_make_ui_tone(float freq_hz, float duration_sec, float gain = 0.25f);

/** Optional background music PCM callback invoked each audio grain (1024 stereo frames). */
typedef void (*AudioBgmStreamCb)(int16_t* dst_interleaved_stereo, int frames, void* user);
void audio_set_bgm_callback(AudioBgmStreamCb cb, void* user);

/** Stop mixer thread and release sceAudioOut port. */
void audio_shutdown();

} // namespace cl_vita
