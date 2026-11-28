#pragma once
#include <stddef.h>
#include <stdint.h>
#include <vector>

namespace cl_vita {

static constexpr int kAudioMaxVoices = 16;
static constexpr int kAudioGrainSamples = 1024;

/** Decoded PCM buffer (16-bit signed interleaved stereo at 44100 Hz). */
struct AudioClip {
  std::vector<int16_t> samples;
  uint32_t sample_rate;
  uint16_t channels;
  bool valid;
};

/** Initialize sceAudioOut port and start background mixer thread. */
bool audio_init(int sample_rate = 44100);

/** Play a PCM clip on a free voice; returns voice index [0..15] or -1. */
int audio_play_clip(const AudioClip* clip, float gain = 1.0f, bool loop = false);

/** Stop an active voice. */
void audio_stop_voice(int voice_idx);

/** Stop all active mixer voices cleanly (synchronized with mixer thread). */
void audio_stop_all_voices();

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
