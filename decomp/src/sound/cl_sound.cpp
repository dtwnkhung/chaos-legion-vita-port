// Decompiled Chaos Legion Sound / SE / GSD Subsystem (M4 Step 1)
// Disassembled from ChaosLegion.exe:
//   0x00405d30 CL_Sound_InitTables
//   0x004063e0 CL_Sound_VolToFloat
//   0x004064f0 CL_Sound_Vol240ToFloat
//   0x004069f0 CL_Sound_ResetGroupState
//   0x00406a30 CL_Sound_LoadBank
//   0x00406af0 CL_Sound_PlaySeImpl
//   0x00406c40 CL_Sound_PanToFloat
//   0x00406ca0 CL_Sound_GroupVolToFloat
//   0x00406ce0 CL_Sound_PlaySeThunk
//   0x00406d90 CL_Sound_SetGroupVol
//   0x00406dd0 CL_Sound_ResetStreams
//   0x00480aa0 CL_Sound_PackSeIdAndPlay
//   0x00480d90 CL_Sound_PlayActorCatSe
//   0x00480dc0 CL_Sound_Cat0Handler
//   0x00480f30 CL_Sound_Cat2Handler
//   0x00480ff0 CL_Sound_Cat3Handler
//   0x00481110 CL_Sound_Cat5Handler
//   0x004812a0 CL_Sound_Cat6Handler
//   0x00481630 CL_Actor_PlayMotionSe
//   0x00481660 CL_Sound_GetCatEntry
//   0x00481690 CL_Sound_CatEntryIs3D
//   0x004816a0 CL_Sound_GetEntryRawSeId
//   0x004816b0 CL_Sound_GetFloorSurfaceOffset
//   0x00481850 CL_Sound_SetOverrideVal
//   0x00481860 CL_Sound_PlaySe
//   0x00481960 CL_Bgm_FadeOut
//   0x00481b30 CL_Stage_MarkEnemySoundBank
//   0x00481b80 CL_Sound_BankMaskBit
//   0x00481bf0 CL_Sound_LoadStageBanks
//   0x00481d00 CL_Sound_StageAmMask
//   0x00482460 CL_Sound_ActorSlotToTableIdx
//   0x00482490 CL_Sound_NormalizeSlotId
//   0x00482590 CL_Bgm_StageHasAltTrack

#include "cl_types.h"
#include "cl_globals.h"
#include "cl_platform.h"
#include "cl_sound_rom_tables.h"
#include "cl_sound_anim_rom_tables.h"

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>

#define STB_VORBIS_HEADER_ONLY
#include "stb_vorbis.c"

#if defined(CL_VITA)
#include <psp2/kernel/clib.h>
#include <psp2/kernel/threadmgr.h>
#include "audio/dsound_vita.h"
#endif

namespace cl_decomp {

extern "C" uint32_t CL_CDECL CL_VfsGetFileSize(const char* path);
extern "C" int32_t  CL_CDECL CL_VfsReadFile(const char* path, void* dst_buf);
#if defined(CL_VITA)
extern FILE* cl_plat_file_open_read_stdio(const char* path);
#endif

namespace {

constexpr uint32_t kNumSoundGroups = 0x41U; // 65 groups (0..64)
constexpr uint32_t kNumGsdBanks    = 52U;   // 0..51

struct GsdBankSpec {
  int32_t     bank_id;
  int32_t     group;
  const char* rel_path;
};

// Exact table from ChaosLegion.exe 0x005b0ca0 + 0x005ad870
static const GsdBankSpec kGsdBankSpecs[kNumGsdBanks] = {
  {  0,  0, "sound\\se\\sy_com.gsd"  },
  {  1,  1, "sound\\se\\ga_com.gsd"  },
  {  2,  2, "sound\\se\\st_base.gsd" },
  {  3,  3, "sound\\se\\st01_am.gsd" },
  {  4,  4, "sound\\se\\pl_00_e.gsd" },
  {  5,  4, "sound\\se\\pl_00_e.gsd" },
  {  6,  4, "sound\\se\\pl_01_e.gsd" },
  {  7,  4, "sound\\se\\pl_01_e.gsd" },
  {  8,  7, "sound\\se\\bo_10_e.gsd" },
  {  9,  7, "sound\\se\\bo_10_e.gsd" },
  { 10,  7, "sound\\se\\bo_12.gsd"   },
  { 11,  7, "sound\\se\\bo_13_e.gsd" },
  { 12,  7, "sound\\se\\bo_13_e.gsd" },
  { 13,  7, "sound\\se\\bo_14.gsd"   },
  { 14,  7, "sound\\se\\bo_15.gsd"   },
  { 15, 42, "sound\\se\\en_16.gsd"   },
  { 16,  7, "sound\\se\\bo_17.gsd"   },
  { 17,  7, "sound\\se\\bo_18.gsd"   },
  { 18,  7, "sound\\se\\bo_19.gsd"   },
  { 19, 32, "sound\\se\\co_20.gsd"   },
  { 20, 33, "sound\\se\\co_21.gsd"   },
  { 21, 34, "sound\\se\\co_22.gsd"   },
  { 22, 36, "sound\\se\\co_24.gsd"   },
  { 23, 37, "sound\\se\\co_25.gsd"   },
  { 24, 38, "sound\\se\\co_26.gsd"   },
  { 25, 39, "sound\\se\\co_27.gsd"   },
  { 26, 39, "sound\\se\\co_28.gsd"   },
  { 27, 39, "sound\\se\\co_29.gsd"   },
  { 28, 39, "sound\\se\\co_2a.gsd"   },
  { 29, 43, "sound\\se\\en_31.gsd"   },
  { 30, 44, "sound\\se\\en_32.gsd"   },
  { 31, 45, "sound\\se\\en_33.gsd"   },
  { 32, 46, "sound\\se\\en_34.gsd"   },
  { 33, 47, "sound\\se\\en_35.gsd"   },
  { 34, 48, "sound\\se\\en_36.gsd"   },
  { 35, 49, "sound\\se\\en_37.gsd"   },
  { 36, 50, "sound\\se\\en_38.gsd"   },
  { 37, 51, "sound\\se\\en_39.gsd"   },
  { 38, 52, "sound\\se\\bo_3a.gsd"   },
  { 39, 53, "sound\\se\\en_3b.gsd"   },
  { 40, 54, "sound\\se\\en_44.gsd"   },
  { 41, 55, "sound\\se\\en_4a.gsd"   },
  { 42, 56, "sound\\se\\en_4b.gsd"   },
  { 43, 57, "sound\\se\\en_50.gsd"   },
  { 44, 58, "sound\\se\\en_5d.gsd"   },
  { 45, 59, "sound\\se\\en_5e.gsd"   },
  { 46, 60, "sound\\se\\en_5f.gsd"   },
  { 47, 61, "sound\\se\\en_6c.gsd"   },
  { 48, 62, "sound\\se\\en_6e.gsd"   },
  { 49, 63, "sound\\se\\en_72.gsd"   },
  { 50, 64, "sound\\se\\en_76.gsd"   },
  { 51,  3, "sound\\se\\st16_am.gsd" },
};

// 0x005ce9c4: actor slot (0..0x7f) -> SE bank id (0xff = none)
// Original 00481b3b / 00481c25 index 005ce9c4 directly; retain slots
// 0x5c..0x7f as well (previous port filled these live entries with 0xff).
static const uint8_t kActorSoundBankMap[128] = {
  0x04,0x06,0xff,0xff,0xff,0xff,0xff,0x12,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,
  0x08,0x08,0x0a,0x0b,0x0d,0x0e,0x2a,0x10,0x11,0x12,0xff,0xff,0x0e,0x0f,0x10,0xff,
  0x13,0x14,0x15,0xff,0x16,0x17,0x18,0x19,0x1a,0x1b,0x1c,0xff,0xff,0xff,0xff,0xff,
  0xff,0x1d,0x1e,0x1f,0x20,0x21,0x22,0x23,0x24,0x25,0x26,0x27,0x1d,0x1e,0x1f,0x20,
  0x21,0x22,0x23,0x24,0x28,0xff,0xff,0xff,0xff,0xff,0x29,0x2a,0x2a,0xff,0xff,0xff,
  0x2b,0x2b,0x2b,0x1d,0xff,0x1e,0xff,0x1f,0xff,0x20,0xff,0xff,0x24,0x2c,0x2d,0x2e,
  0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0x2f,0x2f,0x30,0x30,
  0xff,0xff,0x31,0x31,0x31,0xff,0x32,0x32,0x32,0xff,0x27,0x27,0xff,0xff,0xff,0xff,
};

// 0x005cea44: stage_id (0..39) -> ambient GSD bank id (0xff = none)
static const uint8_t kStageAmBankMap[40] = {
  0xff, 0x03, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
  0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x33, 0xff, 0x03, 0xff,
  0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
  0xff, 0x03, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff
};

// 0x005d3074: stage_id (0..38) -> stage BGM alternate flag (0..2)
static const uint8_t kStageBgmTrackTbl[39] = {
  1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 0, 2, 1, 0, 1, 0, 1, 1, 0, 0,
  1, 1, 0, 1, 1, 0, 1, 1, 0, 1, 1, 0, 1, 1, 0, 0, 1, 1, 1
};

// 0x005ce9a4: floor surface attr (0..3) -> SE offset (+0, +64, +80, +96)
static const uint8_t kFloorSurfaceSeOff[4] = { 0U, 64U, 80U, 96U };

// 0x005d15f8: actor normalized slot (0..0x9a) -> sound group table idx (0x00..0x31)
static const uint8_t kSlotToSoundTblIdx[155] = {
   0, 1,49,49,49,49,49,30,49,49,49,49,49,49,49,49,
  49,49,49,49,27,28, 9,49,29,30,49,27,28, 9,49,49,
   2, 3, 4,49, 5, 6, 7, 8,46,47,48, 8, 8, 8, 8,49,
  49,10,11,12,13,14,15,16,17,13,27,18,10,11,12,13,
  14,15,16,17,18,49,23,23,23,23,20, 9, 9,21,21,21,
  22,22,22,10,10,11,11,12,12,13,13,49,17, 9,17,16,
  49,49,49,49,49,49,49,49,49,49,49,49,24,24,49,49,
  49,49,25,25,25,25,26,26,26,26,18,18,49,49,49,49,
  49,49,49,49,49,49,49,49,49,49,49,49,49,49,49,49,
  49,49,49,49,49,49,49,49,49,49,49
};

// ---------------------------------------------------------------------------
// Decoded GSD runtime representation
// ---------------------------------------------------------------------------
struct GsdCueLayer {
  uint32_t wave_idx;
  uint32_t vol; // 0..127
};

struct GsdCue {
  std::vector<GsdCueLayer> layers;
  uint32_t prio;
};

struct DecodedWave {
#if defined(CL_VITA)
  cl_vita::AudioClip clip;
#else
  std::vector<int16_t> samples;
  uint32_t sample_rate = 44100U;
  uint16_t channels    = 1U;
#endif
};

struct LoadedGsdBank {
  bool                     loaded = false;
  int32_t                  bank_id = -1;
  uint32_t                 n_cues = 0U;
  std::vector<GsdCue>      cues;
  std::vector<DecodedWave> waves;
};

LoadedGsdBank g_LoadedBanks[kNumSoundGroups];

uint32_t g_TestPlayCount       = 0U;
int32_t  g_TestLastSeId        = -1;
int32_t  g_TestLastWaveSamples = 0;

// helper: unaligned little-endian uint32 read
inline uint32_t rd_u32_le(const uint8_t* p) {
  uint32_t v = 0U;
  std::memcpy(&v, p, 4U);
  return v;
}
// helper: unaligned little-endian uint16 read
inline uint16_t rd_u16_le(const uint8_t* p) {
  uint16_t v = 0U;
  std::memcpy(&v, p, 2U);
  return v;
}

#if !defined(CL_VITA)
// helper: host PCM RIFF WAVE decoder
bool decode_pcm_wav_host(const uint8_t* data, size_t size, DecodedWave& out) {
  if (!data || size < 44U) return false;
  if (std::memcmp(data, "RIFF", 4U) != 0 || std::memcmp(data + 8U, "WAVE", 4U) != 0) {
    return false;
  }
  uint16_t fmt_tag = 0U;
  uint16_t ch      = 0U;
  uint32_t rate    = 0U;
  uint16_t bits    = 0U;
  const uint8_t* pcm_ptr = nullptr;
  uint32_t pcm_bytes = 0U;

  size_t off = 12U;
  while (off + 8U <= size) {
    const uint8_t* ck = data + off;
    const uint32_t cksz = rd_u32_le(ck + 4U);
    if (off + 8U + cksz > size) break;
    if (std::memcmp(ck, "fmt ", 4U) == 0 && cksz >= 16U) {
      fmt_tag = rd_u16_le(ck + 8U);
      ch      = rd_u16_le(ck + 10U);
      rate    = rd_u32_le(ck + 12U);
      bits    = rd_u16_le(ck + 22U);
    } else if (std::memcmp(ck, "data", 4U) == 0) {
      pcm_ptr   = ck + 8U;
      pcm_bytes = cksz;
    }
    off += 8U + ((cksz + 1U) & ~size_t(1U));
  }
  if (fmt_tag != 1U || bits != 16U || ch == 0U || !pcm_ptr || pcm_bytes < 2U) {
    return false;
  }
  out.sample_rate = rate;
  out.channels    = ch;
  const size_t n_s = pcm_bytes / 2U;
  out.samples.resize(n_s);
  std::memcpy(out.samples.data(), pcm_ptr, n_s * sizeof(int16_t));
  return true;
}
#endif

// helper: unaligned little-endian uint32 write
inline void wr_u32_le(uint8_t* p, uint32_t v) {
  std::memcpy(p, &v, 4U);
}

// 0x00556550 FUN_00556550 (CL_IKSound_GetInstance)
// Ghidra: analysis/decompiled_io_dx/functions/0x556550.c
// @verified: emu_ab
// @vita: yes
extern "C" void* CL_CDECL CL_IKSound_GetInstance(void) {
  return cl_ptr32_decode<void>(CL_GLOBAL_VAR(uint32_t, g_IKSoundMgrObj_01c733a0, 0x01c733a0));
}

// 0x00556820 FUN_00556820 (CL_IKSound_PostLoadNoop)
// Ghidra: analysis/decompiled_io_dx/functions/0x556820.c
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_IKSound_PostLoadNoop(void) {
}

// 0x0055d520 FUN_0055d520 (CL_Gsd_RelocateBuffer)
// Ghidra: analysis/decompiled_io_dx/functions/0x55d520.c
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t CL_CDECL CL_Gsd_RelocateBuffer(uint8_t* buf, uint32_t size) {
  const uint32_t n_cues = rd_u32_le(buf + 0x14U);
  uint32_t off = 0x30U;
  if (n_cues != 0U) {
    wr_u32_le(buf + 0x10U, cl_ptr32_encode(buf + 0x30U));
    off = (n_cues + 3U) * 0x10U;
  }
  const uint32_t n_waves = rd_u32_le(buf + 0x1cU);
  if (n_waves != 0U) {
    if ((off & 0xfU) != 0U) off += 0x10U - (off & 0xfU);
    wr_u32_le(buf + 0x18U, cl_ptr32_encode(buf + off));
    off += n_waves * 0x10U;
  }
  uint8_t* c_tbl = cl_ptr32_decode<uint8_t>(rd_u32_le(buf + 0x10U));
  if (n_cues != 0U) {
    for (uint32_t i = 0U; i < n_cues; ++i) {
      if ((off & 0xfU) != 0U) off += 0x10U - (off & 0xfU);
      uint8_t* ce = c_tbl + static_cast<size_t>(i) * 0x10U;
      const uint32_t cnt = rd_u32_le(ce + 8U);
      if (cnt == 0U) {
        wr_u32_le(ce + 4U, 0U);
      } else {
        wr_u32_le(ce + 4U, cl_ptr32_encode(buf + off));
        for (uint32_t k = 0U; k < cnt; ++k) {
          wr_u32_le(buf + static_cast<size_t>(off) + static_cast<size_t>(k) * 0x14U + 4U, 0U);
        }
        off += cnt * 0x14U;
      }
    }
  }
  uint8_t* w_tbl = cl_ptr32_decode<uint8_t>(rd_u32_le(buf + 0x18U));
  if (n_waves != 0U) {
    for (uint32_t j = 0U; j < n_waves; ++j) {
      if ((off & 0xfU) != 0U) off += 0x10U - (off & 0xfU);
      uint8_t* we = w_tbl + static_cast<size_t>(j) * 0x10U;
      if (off < size) {
        wr_u32_le(we + 4U, cl_ptr32_encode(buf + off));
      } else {
        wr_u32_le(we + 4U, 0U);
      }
      off += rd_u32_le(we + 8U);
    }
  }
  return 1U;
}

// helper: default GSD bank ID lookup for SE group
int32_t find_default_bank_for_group(int32_t grp) {
  for (uint32_t i = 0U; i < kNumGsdBanks; ++i) {
    if (kGsdBankSpecs[i].group == grp) return kGsdBankSpecs[i].bank_id;
  }
  return -1;
}

} // namespace

// ---------------------------------------------------------------------------
// 0x004063e0 FUN_004063e0 (CL_Sound_VolToFloat)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" float CL_CDECL CL_Sound_VolToFloat(int32_t vol) {
  if (vol < 0 || vol > 255) return 1.0f;
  float f = static_cast<float>(vol) * 0.00390625f;
  if (f < 0.0f) return 0.0f;
  if (f > 1.0f) return 1.0f;
  return f;
}

// ---------------------------------------------------------------------------
// 0x004064f0 FUN_004064f0 (CL_Sound_Vol240ToFloat)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" float CL_CDECL CL_Sound_Vol240ToFloat(int32_t vol) {
  const int32_t v16 = vol & 0xffff;
  return static_cast<float>(v16) * 0.00416666688f;
}

// ---------------------------------------------------------------------------
// 0x00406c40 FUN_00406c40 (CL_Sound_PanToFloat)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" float CL_CDECL CL_Sound_PanToFloat(int32_t pan) {
  if (pan < 0 || pan == 64 || pan > 127) return 0.0f;
  float f = static_cast<float>(pan) * 0.00787401572f * 2.0f - 1.0f;
  if (f < -1.0f) return -1.0f;
  if (f >  1.0f) return  1.0f;
  return f;
}

// ---------------------------------------------------------------------------
// 0x00406ca0 FUN_00406ca0 (CL_Sound_GroupVolToFloat)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" float CL_CDECL CL_Sound_GroupVolToFloat(int32_t group) {
  if (CL_GLOBAL_VAR(uint8_t, g_SoundEnabled, 0x00670971) == 0U) return 0.0f;
  if (group < 0 || group >= static_cast<int32_t>(kNumSoundGroups)) return 1.0f;
  const int32_t iv = static_cast<int32_t>(CL_GLOBAL_PTR(uint32_t, g_SoundGroupVol, 0x006700ac)[group]);
  return static_cast<float>(iv) * 0.00390625f;
}

// ---------------------------------------------------------------------------
// 0x004069f0 FUN_004069f0 (CL_Sound_ResetGroupState)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Sound_ResetGroupState(void) {
  if (CL_GLOBAL_VAR(uint8_t, g_SoundEnabled, 0x00670971) == 0U) return;
  uint32_t* vols  = CL_GLOBAL_PTR(uint32_t, g_SoundGroupVol, 0x006700ac);
  int32_t*  banks = CL_GLOBAL_PTR(int32_t, g_SoundGroupBank, 0x0066f6c0);
  int32_t*  lmap  = CL_GLOBAL_PTR(int32_t, g_SoundGroupLoaded, 0x006326a0);
  for (uint32_t i = 0U; i < kNumSoundGroups; ++i) {
    vols[i]  = 0x100U;
    banks[i] = -1;
    lmap[i]  = -1;
  }
}

// ---------------------------------------------------------------------------
// 0x00406d90 FUN_00406d90 (CL_Sound_SetGroupVol)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" int32_t CL_CDECL CL_Sound_SetGroupVol(uint8_t group, uint16_t vol) {
  if (CL_GLOBAL_VAR(uint8_t, g_SoundEnabled, 0x00670971) == 0U) return 0;
  if (group >= kNumSoundGroups) return -1;
  CL_GLOBAL_PTR(uint32_t, g_SoundGroupVol, 0x006700ac)[group] = static_cast<uint32_t>(vol);
  return 0;
}

// ---------------------------------------------------------------------------
// 0x00481850 FUN_00481850 (CL_Sound_SetOverrideVal)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" uint32_t CL_CDECL CL_Sound_SetOverrideVal(uint32_t val) {
  uint32_t prev = CL_GLOBAL_VAR(uint32_t, g_SoundActorOverrideBank, 0x005ce9b4);
  CL_GLOBAL_VAR(uint32_t, g_SoundActorOverrideBank, 0x005ce9b4) = val;
  return prev;
}

// ---------------------------------------------------------------------------
// 0x00481b80 FUN_00481b80 (CL_Sound_BankMaskBit)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" uint64_t CL_CDECL CL_Sound_BankMaskBit(uint8_t bank_id) {
  uint64_t mask = 1ULL << (bank_id & 63U);
  const uint32_t lo = static_cast<uint32_t>(mask & 0xffffffffULL);
  if ((lo & 0x950U) != 0U) {
    const uint8_t* cfg = reinterpret_cast<const uint8_t*>(
        CL_GLOBAL_PTR(uint32_t, g_GameConfig, 0x00ad0410));
    if (cfg[0x17] != 0U) {
      mask <<= 1U;
    }
  }
  return mask;
}

// ---------------------------------------------------------------------------
// 0x00481b30 FUN_00481b30 (CL_Stage_MarkEnemySoundBank)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Stage_MarkEnemySoundBank(uint32_t slot_id) {
  if (slot_id >= 0x80U) return;
  const uint8_t bank = kActorSoundBankMap[slot_id];
  if (bank == 0xffU) return;
  const uint64_t m = CL_Sound_BankMaskBit(bank);
  uint32_t* bits = CL_GLOBAL_PTR(uint32_t, g_StagePreloadCpcBits, 0x00683460);
  bits[0] |= static_cast<uint32_t>(m & 0xffffffffULL);
  bits[1] |= static_cast<uint32_t>(m >> 32U);
}

// ---------------------------------------------------------------------------
// 0x00481d00 FUN_00481d00 (CL_Sound_StageAmMask)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" uint64_t CL_CDECL CL_Sound_StageAmMask(uint32_t stage_id) {
  const uint32_t idx = (stage_id < 40U) ? stage_id : 0U;
  const uint8_t bank = kStageAmBankMap[idx];
  if (bank == 0xffU) return 0ULL;
  return 1ULL << (bank & 63U);
}

// ---------------------------------------------------------------------------
// 0x00482490 FUN_00482490 (CL_Sound_NormalizeSlotId)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" int32_t CL_CDECL CL_Sound_NormalizeSlotId(int32_t slot_id) {
  if (slot_id >= 0 && slot_id <= 0x7f) return slot_id;
  if (slot_id >= 0x101 && slot_id <= 0x11b) return slot_id - 0x81;
  return -1;
}

// ---------------------------------------------------------------------------
// 0x00482460 FUN_00482460 (CL_Sound_ActorSlotToTableIdx)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" int32_t CL_CDECL CL_Sound_ActorSlotToTableIdx(int32_t slot_id) {
  const int32_t norm = CL_Sound_NormalizeSlotId(slot_id);
  if (norm < 0 || norm >= 155) return 0x31;
  return static_cast<int32_t>(kSlotToSoundTblIdx[norm]);
}

// ---------------------------------------------------------------------------
// 0x00482590 FUN_00482590 (CL_Bgm_StageHasAltTrack)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" uint32_t CL_CDECL CL_Bgm_StageHasAltTrack(uint32_t stage_id, int32_t flag) {
  if (flag == 0) {
    stage_id -= 1U;
  }
  if (stage_id >= 0x27U) return 1U;
  return static_cast<uint32_t>(kStageBgmTrackTbl[stage_id]);
}

// ---------------------------------------------------------------------------
// 0x00481690 FUN_00481690 (CL_Sound_CatEntryIs3D)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" uint32_t CL_CDECL CL_Sound_CatEntryIs3D(const uint8_t* entry) {
  return (entry[3] != 0U) ? 1U : 0U;
}

// ---------------------------------------------------------------------------
// 0x004816a0 FUN_004816a0 (CL_Sound_GetEntryRawSeId)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" uint16_t CL_CDECL CL_Sound_GetEntryRawSeId(const uint16_t* entry) {
  return entry ? entry[0] : 0U;
}

// ---------------------------------------------------------------------------
// 0x004816b0 FUN_004816b0 (CL_Sound_GetFloorSurfaceOffset)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" uint8_t CL_CDECL CL_Sound_GetFloorSurfaceOffset(const void* actor_obj) {
  uint32_t fl_h = 0U;
  std::memcpy(&fl_h, static_cast<const uint8_t*>(actor_obj) + 0x1de0U, 4U);
  const uint8_t* fl = cl_ptr32_decode<uint8_t>(fl_h);
  if (!fl) return 0U; // 0x4816ba: test %eax,%eax; jne 0x4816c1
  const uint8_t surf = fl[1];
  if (surf >= 4U) return 0U;
  return kFloorSurfaceSeOff[surf];
}

extern "C" uint32_t CL_CDECL CL_Sound_ResetStreams(void);

// ---------------------------------------------------------------------------
// 0x00406a30 / 0x00481890 (CL_Sound_LoadBank)
// @verified: emu_ab, host_test
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" int32_t CL_CDECL CL_Sound_LoadBank(int32_t bank_id) {
  if (CL_GLOBAL_VAR(uint8_t, g_SoundEnabled, 0x00670971) == 0U) return 0;
  CL_Sound_ResetStreams();
  if (bank_id < 0 || bank_id >= static_cast<int32_t>(kNumGsdBanks)) return -1;

  const GsdBankSpec& spec = kGsdBankSpecs[bank_id];
  const int32_t grp = spec.group;
  if (grp < 0 || grp >= static_cast<int32_t>(kNumSoundGroups)) return -1;

  int32_t* lmap   = CL_GLOBAL_PTR(int32_t, g_SoundGroupLoaded, 0x006326a0);
  int32_t* gbanks = CL_GLOBAL_PTR(int32_t, g_SoundGroupBank, 0x0066f6c0);
  int32_t* cmax   = CL_GLOBAL_PTR(int32_t, g_SoundGroupCueMax, 0x0066ffa4);
  if (lmap[grp] == bank_id && g_LoadedBanks[grp].loaded) {
    return 0;
  }

  (void)CL_IKSound_GetInstance();
  const uint32_t sz = CL_VfsGetFileSize(spec.rel_path);
  if (sz == 0xffffffffU || sz < 0x40U || sz > 32U * 1024U * 1024U) {
#if defined(CL_VITA)
    sceClibPrintf("[CL-AUDIO] GSD missing/invalid: %s (bank=%d grp=%d sz=0x%x)\n",
                  spec.rel_path, bank_id, grp, static_cast<unsigned>(sz));
#endif
    return -1;
  }
  struct RawGuard {
    uint8_t* p;
    ~RawGuard() { std::free(p); }
  } raw_guard{ static_cast<uint8_t*>(std::malloc(sz)) };
  uint8_t* raw_buf = raw_guard.p;
  if (!raw_buf) {
#if defined(CL_VITA)
    sceClibPrintf("[CL-AUDIO] OOM reading %s (%u bytes)\n",
                  spec.rel_path, static_cast<unsigned>(sz));
#endif
    return -1;
  }
  if (CL_VfsReadFile(spec.rel_path, raw_buf) <= 0) {
    return -1;
  }

  if (std::memcmp(raw_buf, "GSD\0", 4U) != 0 ||
      CL_Gsd_RelocateBuffer(raw_buf, sz) == 0U) {
#if defined(CL_VITA)
    sceClibPrintf("[CL-AUDIO] GSD relocate failed: %s\n", spec.rel_path);
#endif
    return -1;
  }

  if (g_LoadedBanks[grp].loaded) {
#if defined(CL_VITA)
    cl_vita::audio_stop_group_voices(grp);
#endif
    g_LoadedBanks[grp] = LoadedGsdBank{};
    lmap[grp]   = -1;
    gbanks[grp] = 0;
    cmax[grp]   = 0;
  }

  const uint32_t n_cues  = rd_u32_le(raw_buf + 0x14U);
  const uint32_t n_waves = rd_u32_le(raw_buf + 0x1cU);
  const uint8_t* c_tbl   = cl_ptr32_decode<uint8_t>(rd_u32_le(raw_buf + 0x10U));
  const uint8_t* w_tbl   = cl_ptr32_decode<uint8_t>(rd_u32_le(raw_buf + 0x18U));

  LoadedGsdBank parsed;
  parsed.waves.resize(n_waves);
  for (uint32_t wi = 0U; wi < n_waves; ++wi) {
    const uint8_t* we = w_tbl + static_cast<size_t>(wi) * 0x10U;
    const uint32_t w_h   = rd_u32_le(we + 4U);
    const uint32_t w_sz  = rd_u32_le(we + 8U);
    if (w_h != 0U) {
      const uint8_t* w_ptr = cl_ptr32_decode<uint8_t>(w_h);
      if (w_ptr >= raw_buf &&
          static_cast<size_t>(w_ptr - raw_buf) + w_sz <= sz) {
#if defined(CL_VITA)
        if (cl_vita::audio_decode_wav(w_ptr, w_sz, parsed.waves[wi].clip) == false) {
          parsed.waves[wi].clip = cl_vita::AudioClip{};
        }
#else
        decode_pcm_wav_host(w_ptr, w_sz, parsed.waves[wi]);
#endif
      }
    }
  }
  parsed.cues.assign(n_cues, GsdCue{});
  for (uint32_t ci = 0U; ci < n_cues; ++ci) {
    const uint8_t* ce = c_tbl + static_cast<size_t>(ci) * 0x10U;
    const uint32_t s_h   = rd_u32_le(ce + 4U);
    const uint32_t s_cnt = rd_u32_le(ce + 8U);
    if (s_h == 0U) continue;
    const uint8_t* s_ptr = cl_ptr32_decode<uint8_t>(s_h);
    for (uint32_t si = 0U; si < s_cnt; ++si) {
      const uint8_t* step = s_ptr + static_cast<size_t>(si) * 0x14U;
      if (step + 0x14U > raw_buf + sz) break;
      const uint32_t kind = rd_u32_le(step);
      if (kind == 2U) {
        const uint32_t w_id = rd_u32_le(step + 8U);
        const uint32_t vol  = rd_u32_le(step + 12U);
        for (uint32_t wi = 0U; wi < n_waves; ++wi) {
          if (rd_u32_le(w_tbl + static_cast<size_t>(wi) * 0x10U + 12U) == w_id) {
            parsed.cues[ci].layers.push_back({ wi, vol });
            break;
          }
        }
      }
    }
  }
  parsed.loaded  = true;
  parsed.bank_id = bank_id;
  parsed.n_cues  = n_cues;

  g_LoadedBanks[grp] = std::move(parsed);
  lmap[grp]   = bank_id;
  gbanks[grp] = bank_id + 2;
  cmax[grp]   = static_cast<int32_t>(g_LoadedBanks[grp].n_cues);
  CL_GLOBAL_VAR(int32_t, g_SoundInitStage, 0x005b0f1c) = 3;
  CL_IKSound_PostLoadNoop();

#if defined(CL_VITA)
  sceClibPrintf("[CL-AUDIO] Loaded GSD bank=%d grp=%d cues=%u waves=%u (%s)\n",
                bank_id, grp, static_cast<unsigned>(g_LoadedBanks[grp].n_cues),
                static_cast<unsigned>(g_LoadedBanks[grp].waves.size()), spec.rel_path);
#endif
  return 0;
}

// ---------------------------------------------------------------------------
// 0x00406dd0 / 0x00481880 (CL_Sound_ResetStreams)
// @verified: emu_ab, host_test
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" uint32_t CL_CDECL CL_Sound_ResetStreams(void) {
  if (CL_GLOBAL_VAR(uint8_t, g_SoundEnabled, 0x00670971) == 0U) return 0U;
  (void)CL_IKSound_GetInstance();
  return 0U;
}

// Forward declarations for BGM system initialization
static void bgm_init_lock_and_callback(void);

// helper: platform audio & bank startup initializer (called by Vita main & host tests)
extern "C" void CL_CDECL CL_Sound_InitSystem(void) {
  CL_GLOBAL_VAR(uint8_t, g_SoundEnabled, 0x00670971) = 1U;
  CL_GLOBAL_VAR(int32_t, g_SoundInitStage, 0x005b0f1c) = 3;
  CL_Sound_ResetGroupState();
  bgm_init_lock_and_callback();
  CL_Sound_LoadBank(0); // sy_com.gsd
  CL_Sound_LoadBank(1); // ga_com.gsd
}

// 0x00481a60 FUN_00481a60 (CL_Sound_LoadBankWrap)
// Ghidra: analysis/decompiled_mid/functions/0x481a60.c
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_Sound_LoadBankWrap(uint32_t bank_id) {
  if (bank_id < 0x1000U) {
    return CL_Sound_LoadBank(static_cast<int32_t>(bank_id));
  }
  return -2;
}

// 0x00481b80 FUN_00481b80 (CL_Sound_GetCharBankMask)
// Ghidra: analysis/decompiled_mid/functions/0x481b80.c
// @verified: emu_ab
// @vita: yes
extern "C" uint64_t CL_CDECL CL_Sound_GetCharBankMask(int32_t bank_idx) {
  if (bank_idx < 0 || bank_idx >= 64) return 0ULL;
  uint64_t m = 1ULL << static_cast<uint32_t>(bank_idx);
  if ((m & 0x950ULL) != 0ULL &&
      reinterpret_cast<const uint8_t*>(
          CL_GLOBAL_PTR(uint32_t, g_GameConfig, 0x00ad0410))[0x17] != 0U) {
    m = 1ULL << static_cast<uint32_t>(bank_idx + 1);
  }
  return m;
}

// 0x00481d00 FUN_00481d00 (CL_Sound_GetStageBankMask)
// Ghidra: analysis/decompiled_mid/functions/0x481d00.c
// @verified: emu_ab
// @vita: yes
extern "C" uint64_t CL_CDECL CL_Sound_GetStageBankMask(uint32_t stage_id) {
  if (stage_id > 0x27U) stage_id = 0U;
  const uint8_t am_bank = kStageAmBankMap[stage_id];
  if (am_bank == 0xffU) return 0ULL;
  return 1ULL << static_cast<uint32_t>(am_bank);
}

extern "C" uint32_t CL_CDECL CL_Pad_SetVibration(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e); // 0x00578ec0

// helper: unload non-system GSD PCM banks no longer needed by the next stage
static void unload_unused_stage_banks(uint64_t new_mask) {
  const uint64_t keep_banks = new_mask | 0x7ULL | (1ULL << 0x18U);
  for (uint32_t grp = 3U; grp < kNumSoundGroups; ++grp) {
    if (!g_LoadedBanks[grp].loaded) continue;
    const int32_t b = g_LoadedBanks[grp].bank_id;
    if (b >= 0 && b < 64 && ((keep_banks >> static_cast<uint32_t>(b)) & 1ULL) != 0ULL) {
      continue;
    }
#if defined(CL_VITA)
    cl_vita::audio_stop_group_voices(static_cast<int32_t>(grp));
#endif
    g_LoadedBanks[grp] = LoadedGsdBank{};
  }
}

// helper: eagerly unload per-stage GSD PCM banks during stage reset before next stage loads
extern "C" void CL_CDECL CL_Sound_ReleaseStageBanks(void) {
  unload_unused_stage_banks(0ULL);
  int32_t* lmap   = CL_GLOBAL_PTR(int32_t, g_SoundGroupLoaded, 0x006326a0);
  int32_t* gbanks = CL_GLOBAL_PTR(int32_t, g_SoundGroupBank, 0x0066f6c0);
  int32_t* cmax   = CL_GLOBAL_PTR(int32_t, g_SoundGroupCueMax, 0x0066ffa4);
  for (uint32_t grp = 3U; grp < kNumSoundGroups; ++grp) {
    if (!g_LoadedBanks[grp].loaded) {
      lmap[grp]   = -1;
      gbanks[grp] = 0;
      cmax[grp]   = 0;
    }
  }
}

// ---------------------------------------------------------------------------
// 0x00481bf0 FUN_00481bf0 (CL_Sound_LoadStageBanks)
// @verified: host_test, emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Sound_LoadStageBanks(int32_t char_id, int32_t stage_id) {
  CL_Sound_ResetStreams();
  CL_Pad_SetVibration(0, 0, 0, 0, 0);
  CL_Pad_SetVibration(1, 0, 0, 0, 0);
  uint32_t* cur_bits = CL_GLOBAL_PTR(uint32_t, g_SoundCurBankMask_00683458, 0x00683458);
  uint32_t* pre_bits = CL_GLOBAL_PTR(uint32_t, g_StagePreloadCpcBits, 0x00683460);
  const uint64_t prev_mask = static_cast<uint64_t>(cur_bits[0]) | (static_cast<uint64_t>(cur_bits[1]) << 32U);
  const uint64_t pre_mask  = static_cast<uint64_t>(pre_bits[0]) | (static_cast<uint64_t>(pre_bits[1]) << 32U);
  const uint8_t  actor_bank = (static_cast<uint32_t>(char_id) < 128U) ? kActorSoundBankMap[char_id] : 0xffU;
  const uint64_t ch_mask   = CL_Sound_GetCharBankMask(static_cast<int32_t>(actor_bank));
  const uint64_t st_mask   = CL_Sound_GetStageBankMask(static_cast<uint32_t>(stage_id));
  const uint64_t new_mask  = pre_mask | ch_mask | st_mask;
  unload_unused_stage_banks(new_mask);
  cur_bits[0] = static_cast<uint32_t>(new_mask & 0xffffffffULL);
  cur_bits[1] = static_cast<uint32_t>(new_mask >> 32U);
  const uint64_t keep_mask = prev_mask & new_mask;
  const uint64_t add_mask  = new_mask ^ keep_mask;
  for (uint64_t m = keep_mask, b = 0U; m != 0ULL; m >>= 1U, ++b) {
    if ((m & 1ULL) != 0ULL) {
      CL_Sound_LoadBankWrap(static_cast<uint32_t>(b));
    }
  }
  for (uint64_t m = add_mask, b = 0U; m != 0ULL; m >>= 1U, ++b) {
    if ((m & 1ULL) != 0ULL) {
      CL_Sound_LoadBankWrap(static_cast<uint32_t>(b));
    }
  }
  CL_Sound_LoadBankWrap(0x18U);
  pre_bits[0] = 0U;
  pre_bits[1] = 0U;
}

// helper: ensure sound group bank is loaded and stream state initialized
static void ensure_se_group_ready(int32_t grp) {
  if (CL_GLOBAL_VAR(uint8_t, g_SoundEnabled, 0x00670971) == 0U) {
    CL_Sound_ResetStreams();
  }
  if (grp >= 0 && grp < static_cast<int32_t>(kNumSoundGroups) &&
      !g_LoadedBanks[grp].loaded) {
    const int32_t def_bank = find_default_bank_for_group(grp);
    if (def_bank >= 0) {
      CL_Sound_LoadBank(def_bank);
    }
  }
}

// ---------------------------------------------------------------------------
// 0x00406af0 FUN_00406af0 (CL_Sound_PlaySeCore)
// @verified: emu_ab, host_test
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" int32_t CL_CDECL CL_Sound_PlaySeCore(int32_t se_id, int32_t vol, int32_t pan, int32_t prio) {
  const uint32_t u_id = static_cast<uint32_t>(se_id);
  const int32_t grp   = static_cast<int32_t>((u_id >> 16U) & 0x7fU);
  const int32_t cue   = static_cast<int32_t>((u_id >> 8U) & 0x7fU);
  if (CL_GLOBAL_VAR(uint8_t, g_SoundEnabled, 0x00670971) == 0U) return 0;
  ensure_se_group_ready(grp);
  if (grp < 0 || grp >= static_cast<int32_t>(kNumSoundGroups)) return -1;

  const LoadedGsdBank& bank = g_LoadedBanks[grp];
  if (!bank.loaded || cue < 0 || cue >= static_cast<int32_t>(bank.n_cues)) return -1; // 0x406bdb: test %esi,%esi; je 0x406c38

  const GsdCue& c = bank.cues[static_cast<size_t>(cue)];
  if (c.layers.empty()) return -1;

  const float v_arg  = CL_Sound_VolToFloat(vol);
  const float v_grp  = CL_Sound_GroupVolToFloat(grp);
  const float base_g = v_arg * v_grp;
  if (base_g <= 0.0f) return 0;
  (void)CL_IKSound_GetInstance();
  (void)CL_Sound_PanToFloat(pan);

  for (const GsdCueLayer& lay : c.layers) {
    if (lay.wave_idx >= bank.waves.size()) continue;
    const DecodedWave& w = bank.waves[lay.wave_idx];
    const float layer_scale = static_cast<float>(lay.vol & 0x7fU) / static_cast<float>(0x7f);
    const float gain = base_g * ((layer_scale > 0.0f) ? layer_scale : 1.0f);
#if defined(CL_VITA)
    if (w.clip.has_audio()) {
      cl_vita::audio_play_clip(&w.clip, gain, false, prio, grp);
    }
    g_TestLastWaveSamples = static_cast<int32_t>(w.clip.total_frames());
#else
    (void)prio;
    (void)gain;
    g_TestLastWaveSamples = static_cast<int32_t>(w.samples.size());
#endif
    ++g_TestPlayCount;
    g_TestLastSeId = se_id;
  }

#if defined(CL_VITA)
  static uint32_t s_log_cap = 0U;
  if (s_log_cap < 20U) {
    ++s_log_cap;
    sceClibPrintf("[CL-AUDIO] PlaySe id=0x%x (grp=%d cue=%d waves=%u smp=%d)\n",
                  static_cast<unsigned>(se_id), grp, cue,
                  static_cast<unsigned>(c.layers.size()), g_TestLastWaveSamples);
  }
#endif
  return 0;
}

// ---------------------------------------------------------------------------
// 0x00406ce0 FUN_00406ce0 (CL_Sound_PlaySeWrap)
// @verified: emu_ab, host_test
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Sound_PlaySeWrap(int32_t se_id, int32_t vol, int32_t pan, int32_t prio) {
  (void)CL_Sound_PlaySeCore(se_id, vol, pan, prio);
}

// ---------------------------------------------------------------------------
// 0x00481860 FUN_00481860 (CL_Sound_PlaySe)
// @verified: emu_ab, host_test
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Sound_PlaySe(int32_t se_id, int32_t vol, int32_t pan, int32_t prio) {
  CL_Sound_PlaySeWrap(se_id, vol, pan, prio);
}

// ---------------------------------------------------------------------------
// 0x00480aa0 FUN_00480aa0 (CL_Sound_PackSeIdAndPlay)
// @verified: emu_ab, host_test
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" uint32_t CL_CDECL CL_Sound_PackSeIdAndPlay(
    uint16_t raw_id, int32_t vol, uint32_t pan_u32, int32_t actor_id) {
  const uint32_t sub = static_cast<uint32_t>(actor_id) & 0x7fU;
  int32_t prio = 0;
  if ((sub & 1U) == 0U) {
    prio = static_cast<int32_t>(((sub & 2U) | 0x40U) * 0x80U + sub);
  } else if ((sub & 2U) == 0U) {
    prio = static_cast<int32_t>(0x3000U - sub);
  } else {
    prio = static_cast<int32_t>(sub + 0x1000U);
  }
  const uint32_t grp = (static_cast<uint32_t>(raw_id) >> 8U) & 0x7fU;
  const uint32_t cue = static_cast<uint32_t>(raw_id) & 0x7fU;
  const uint32_t packed = (grp << 16U) | (cue << 8U) | sub;
  CL_Sound_PlaySe(static_cast<int32_t>(packed), vol, static_cast<int32_t>(pan_u32), prio);
  CL_GLOBAL_VAR(uint32_t, g_SoundLastPackedSe_00683b78, 0x00683b78) = packed;
  return 1U;
}

extern "C" void CL_CDECL CL_TempMat_Load(const void* mat);
extern "C" void CL_CDECL CL_TempMat_TransformVec4W(float* dst, const float* src);
extern "C" float CL_CDECL CL_Vec3_Atan2XZ(const float* v);
extern "C" float CL_CDECL CL_Vec3_LenXZ(const float* v);

// ---------------------------------------------------------------------------
// 0x00482120 FUN_00482120 (CL_Sound_Calc3DVolPan)
// Transforms world position into camera space (g_ActiveCameraPtr + 0x1b0),
// computes stereo pan (0..127) and distance-attenuated volume (0..127).
// Returns 1 if *out_vol != 0, else 0.
// @verified: emu_ab, host_test
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" int32_t CL_CDECL CL_Sound_Calc3DVolPan(
    const float* pos, int32_t* out_vol, int32_t* out_pan, uint32_t flags_arg) {
  const uint8_t* cam = static_cast<const uint8_t*>(
      cl_ptr32_decode(CL_GLOBAL_VAR(uint32_t, g_ActiveCameraPtr, 0x00ad6408)));
  float v[4] = { pos[0], pos[1], pos[2], 1.0f };
  CL_TempMat_Load(cam + 0x1b0);
  CL_TempMat_TransformVec4W(v, v);
  const float ang = CL_Vec3_Atan2XZ(v);
  v[2] -= 15.0f;
  float pan_f = static_cast<float>(64);
  if (ang < -1.57079637f) {
    pan_f = (-ang - 1.57079637f) * 40.7436638f;
    v[2] *= (pan_f * pan_f * 0.5f * 0.000732421875f + 1.0f);
  } else if (ang > 1.57079637f) {
    const float t = (ang - 1.57079637f) * 40.7436638f;
    v[2] *= (t * t * 0.5f * 0.000732421875f + 1.0f);
    pan_f = static_cast<float>(128) - t;
  } else {
    pan_f = ang * 40.7436638f + static_cast<float>(64);
  }
  if (pan_f < 0.0f) {
    pan_f = 0.0f;
  } else if (pan_f > static_cast<float>(127)) {
    pan_f = static_cast<float>(127);
  }
  const float dist = CL_Vec3_LenXZ(v);
  const float scale = (flags_arg != 0U)
      ? (static_cast<float>(127) / static_cast<float>(360000))
      : (static_cast<float>(127) / static_cast<float>(122500));
  float vol_f = static_cast<float>(128) - dist * scale;
  if (vol_f < 0.0f) {
    vol_f = 0.0f;
  } else if (vol_f > static_cast<float>(127)) {
    vol_f = static_cast<float>(127);
  }
  *out_vol = static_cast<int32_t>(vol_f);
  *out_pan = static_cast<int32_t>(pan_f);
  return (*out_vol != 0) ? 1 : 0;
}

// ---------------------------------------------------------------------------
// 0x004822d0 FUN_004822d0 (CL_Sound_PlayActorBoneSe)
// Plays a 3D SE positioned at actor_obj's bone_idx world matrix (+0xf0).
// @verified: emu_ab, host_test
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Sound_PlayActorBoneSe(
    uint32_t se_id, void* actor_obj, int32_t bone_idx, uint32_t flags_arg) {
  int32_t vol = -1;
  int32_t pan = -1;
  uint32_t uVar2 = 0U;
  if (actor_obj != nullptr) { // 0x4822d5: test %esi,%esi; je 0x482311
    const uint8_t* act = static_cast<const uint8_t*>(actor_obj);
    uint32_t bn_raw = 0U;
    std::memcpy(&bn_raw, act + 0x2e4 + bone_idx * 4, 4);
    const uint8_t* bn = static_cast<const uint8_t*>(cl_ptr32_decode(bn_raw));
    const float* bone_pos = reinterpret_cast<const float*>(bn + 0xf0);
    if (CL_Sound_Calc3DVolPan(bone_pos, &vol, &pan, flags_arg) == 0) {
      return;
    }
    uint16_t slot1cc = 0U;
    std::memcpy(&slot1cc, act + 0x1cc, 2);
    uVar2 = static_cast<uint32_t>(slot1cc);
  }
  int32_t prio = 0;
  if ((uVar2 & 1U) == 0U) {
    prio = static_cast<int32_t>(((uVar2 & 2U) | 0x40U) * 0x80U + uVar2);
  } else if ((uVar2 & 2U) == 0U) {
    prio = static_cast<int32_t>(0x3000U - uVar2);
  } else {
    prio = static_cast<int32_t>(uVar2 + 0x1000U);
  }
  CL_Sound_PlaySe(static_cast<int32_t>((uVar2 & 0x7fU) | se_id), vol, pan, prio);
}

extern "C" {
uint8_t* CL_CDECL CL_Sound_GetCatTableEntry00481660(int32_t cat_idx, int32_t sub_idx);
uint32_t CL_CDECL CL_Sound_PlayCatTable5Sub2_00480ff0(uint32_t p1, uint32_t p2, const float* pos, const void* actor_v);
uint32_t CL_CDECL CL_Sound_PlayCatTable5_00481080(uint32_t p1, uint32_t p2, const float* pos, const void* actor_v);
uint32_t CL_CDECL CL_Sound_PlayCatTable7Step_00481110(uint32_t p1, int32_t sub_idx, const float* pos, const void* actor_v);
void     CL_CDECL CL_Sound_PlayCatTableWithSurf004812a0(int32_t cat_idx, int32_t sub_idx, const float* pos, const void* actor_v);
uint32_t CL_CDECL CL_Sound_PlayCatTable7_00481340(uint32_t p1, int32_t sub_idx, const float* pos, const void* actor_v);
uint32_t CL_CDECL CL_Sound_PlayActorTable00481520(uint32_t p1, int32_t sub_idx, const float* pos, const void* actor_v);
uint32_t CL_CDECL CL_Sound_PlayStepSe(uint32_t p1, int32_t sub_idx, const float* pos, const void* actor_v);
int32_t  CL_CDECL CL_Actor_IsHpRatioLeq(const void* actor_v, int32_t ratio_q12);
}

// helper: lazily populate host SE ROM pointer tables from extracted exe ROM bytes
static void ensure_sound_rom_tables_init() {
  uint32_t* t2e18 = CL_GLOBAL_PTR(uint32_t, g_Unk005d2e18, 0x005d2e18);
  if (t2e18[0] != 0U) return;
  for (int i = 0; i < 50; ++i) {
    t2e18[i * 2] = (kSoundTbl2e18Off[i] != 0xffffU) ? cl_ptr32_encode(kSoundSeRomData + kSoundTbl2e18Off[i]) : 0U;
    t2e18[i * 2 + 1] = kSoundTbl2e18Stride[i];
  }
  uint32_t* t1754 = CL_GLOBAL_PTR(uint32_t, g_Unk005d1754, 0x005d1754);
  for (int i = 0; i < 384; ++i)
    if (kSoundTbl1754Off[i] != 0xffffU) t1754[i] = cl_ptr32_encode(kSoundSeRomData + kSoundTbl1754Off[i]);
  uint32_t* t1d68 = CL_GLOBAL_PTR(uint32_t, g_Unk005d1d68, 0x005d1d68);
  for (int i = 0; i < 248; ++i)
    if (kSoundTbl1d68Off[i] != 0xffffU) t1d68[i] = cl_ptr32_encode(kSoundSeRomData + kSoundTbl1d68Off[i]);
}

// ---------------------------------------------------------------------------
// 0x00480dc0 FUN_00480dc0 (CL_Sound_CatDefaultHandler_00480dc0)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" uint32_t CL_CDECL CL_Sound_CatDefaultHandler_00480dc0(
    uint32_t cat, int32_t idx, const float* pos, void* actor_obj) {
  const uint8_t* entry = CL_Sound_GetCatTableEntry00481660(static_cast<int32_t>(cat), idx);
  if (entry == nullptr) return 0U; /* 0x480dd5: test %esi,%esi; jne 0x480ddb */
  if (CL_Sound_CatEntryIs3D(entry) == 0U) return 0U;
  int32_t vol = 0, pan = 0;
  uint16_t flg = 0U;
  std::memcpy(&flg, entry + 4U, 2U);
  if (CL_Sound_Calc3DVolPan(pos, &vol, &pan, static_cast<uint32_t>(flg)) == 0) return 0U;
  int32_t actor_id = 0;
  if (actor_obj != nullptr) { /* 0x480e12: test %ecx,%ecx; je 0x480e21 */
    uint16_t s = 0U;
    std::memcpy(&s, reinterpret_cast<const uint8_t*>(actor_obj) + 0x1ccU, 2U);
    actor_id = static_cast<int32_t>(s);
  }
  const uint16_t raw_id = CL_Sound_GetEntryRawSeId(reinterpret_cast<const uint16_t*>(entry));
  return CL_Sound_PackSeIdAndPlay(raw_id, vol, static_cast<uint32_t>(pan), actor_id);
}

// ---------------------------------------------------------------------------
// 0x00480e50 FUN_00480e50 (CL_Sound_CatBoneHandler_00480e50)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" uint32_t CL_CDECL CL_Sound_CatBoneHandler_00480e50(
    uint32_t cat, int32_t idx, const float* pos, void* actor_obj) {
  const uint8_t* entry = CL_Sound_GetCatTableEntry00481660(static_cast<int32_t>(cat), idx);
  if (entry == nullptr) return 0U; /* 0x480e69: test %esi,%esi; jne 0x480e73 */
  int32_t bone_idx = -1;
  std::memcpy(&bone_idx, entry + 8U, 4U);
  float local_pos[4]{};
  if (bone_idx == -1 || actor_obj == nullptr || bone_idx < 0 || bone_idx >= 64) {
    if (pos) std::memcpy(local_pos, pos, 16U);
  } else {
    uint32_t bn_h = 0U;
    std::memcpy(&bn_h, reinterpret_cast<const uint8_t*>(actor_obj) + 0x2e4U + static_cast<size_t>(bone_idx) * 4U, 4U);
    const uint8_t* bn = cl_ptr32_decode<uint8_t>(bn_h);
    if (bn != nullptr) {
      std::memcpy(local_pos, bn + 0xf0U, 16U);
    } else if (pos) {
      std::memcpy(local_pos, pos, 16U);
    }
  }
  int32_t vol = 0, pan = 0;
  uint16_t flg = 0U;
  std::memcpy(&flg, entry + 4U, 2U);
  if (CL_Sound_Calc3DVolPan(local_pos, &vol, &pan, static_cast<uint32_t>(flg)) == 0) return 0U;
  int32_t actor_id = 0;
  if (actor_obj != nullptr) { /* 0x480eec: test %edi,%edi; je 0x480efb */
    uint16_t s = 0U;
    std::memcpy(&s, reinterpret_cast<const uint8_t*>(actor_obj) + 0x1ccU, 2U);
    actor_id = static_cast<int32_t>(s);
  }
  const uint16_t raw_id = CL_Sound_GetEntryRawSeId(reinterpret_cast<const uint16_t*>(entry));
  return CL_Sound_PackSeIdAndPlay(raw_id, vol, static_cast<uint32_t>(pan), actor_id);
}

// ---------------------------------------------------------------------------
// 0x00480f30 FUN_00480f30 (CL_Sound_Cat2Handler_00480f30)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" uint32_t CL_CDECL CL_Sound_Cat2Handler_00480f30(
    uint32_t cat, int32_t idx, const float* pos, void* actor_obj) {
  (void)cat;
  int32_t actor_id = 0;
  uint16_t slot_id = 0U;
  if (actor_obj != nullptr) { /* 0x480f38: test %ebx,%ebx; je 0x480f47 */
    uint16_t s = 0U;
    std::memcpy(&s, reinterpret_cast<const uint8_t*>(actor_obj) + 0x1ccU, 2U);
    actor_id = static_cast<int32_t>(s);
    std::memcpy(&slot_id, reinterpret_cast<const uint8_t*>(actor_obj) + 0x1ceU, 2U);
  }
  const int32_t row = CL_Sound_ActorSlotToTableIdx(static_cast<int32_t>(slot_id));
  const int32_t off = 4 + row * 7 + idx;
  if (row < 0 || off < 0 || off >= 384) return 0U;
  const uint32_t* tbl = CL_GLOBAL_PTR(uint32_t, g_Unk005d1754, 0x005d1754);
  const uint8_t* entry = cl_ptr32_decode<uint8_t>(tbl[off]);
  if (entry == nullptr) return 0U; /* 0x480f71: test %esi,%esi; jne 0x480f7c */
  int32_t vol = 0, pan = 0;
  uint16_t flg = 0U;
  std::memcpy(&flg, entry + 4U, 2U);
  if (CL_Sound_Calc3DVolPan(pos, &vol, &pan, static_cast<uint32_t>(flg)) == 0) return 0U;
  uint16_t raw_id = CL_Sound_GetEntryRawSeId(reinterpret_cast<const uint16_t*>(entry));
  if (entry[3] != 0U) {
    raw_id = static_cast<uint16_t>(raw_id + CL_Sound_GetFloorSurfaceOffset(actor_obj));
  }
  return CL_Sound_PackSeIdAndPlay(raw_id, vol, static_cast<uint32_t>(pan), actor_id);
}

// ---------------------------------------------------------------------------
// 0x004813f0 FUN_004813f0 (CL_Sound_Cat9Handler_004813f0)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" uint32_t CL_CDECL CL_Sound_Cat9Handler_004813f0(
    uint32_t cat, int32_t idx, const float* pos, void* actor_obj) {
  (void)cat;
  int32_t actor_id = 0;
  if (actor_obj != nullptr) { /* 0x4813f6: test %esi,%esi; je 0x481406 */
    uint16_t s = 0U;
    std::memcpy(&s, reinterpret_cast<const uint8_t*>(actor_obj) + 0x1ccU, 2U);
    actor_id = static_cast<int32_t>(s);
  }
  if (CL_Actor_IsHpRatioLeq(actor_obj, 0x555) == 0) return 0U;
  int32_t vol = 0, pan = 0;
  if (CL_Sound_Calc3DVolPan(pos, &vol, &pan, 0U) == 0) return 0U;
  int32_t sel = idx;
  if (idx == 2) {
    uint8_t* act = reinterpret_cast<uint8_t*>(actor_obj);
    uint16_t cur = 0U;
    std::memcpy(&cur, act + 0x1e3aU, 2U);
    sel = static_cast<int32_t>(cur);
    const uint16_t next = static_cast<uint16_t>(1U - cur);
    std::memcpy(act + 0x1e3aU, &next, 2U);
  }
  const uint16_t raw_id = static_cast<uint16_t>(0x40cU + ((sel != 0) ? 7U : 0U));
  return CL_Sound_PackSeIdAndPlay(raw_id, vol, static_cast<uint32_t>(pan), actor_id);
}

// ---------------------------------------------------------------------------
// 0x00481490 FUN_00481490 (CL_Sound_CatAHandler_00481490)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" uint32_t CL_CDECL CL_Sound_CatAHandler_00481490(
    uint32_t cat, int32_t idx, const float* pos, void* actor_obj) {
  (void)actor_obj;
  const uint8_t* entry = CL_Sound_GetCatTableEntry00481660(static_cast<int32_t>(cat), idx * 2);
  if (entry == nullptr) return 0U; /* 0x4814a8: test %esi,%esi; jne 0x4814ae */
  const uint8_t* menu = reinterpret_cast<const uint8_t*>(
      CL_GLOBAL_PTR(uint32_t, g_MenuSlotData, 0x00ad2a38));
  if (menu[0x459U] == 0U) {
    entry += 6U;
  }
  if (CL_Sound_CatEntryIs3D(entry) == 0U) return 0U;
  int32_t vol = 0, pan = 0;
  uint16_t flg = 0U;
  std::memcpy(&flg, entry + 4U, 2U);
  if (CL_Sound_Calc3DVolPan(pos, &vol, &pan, static_cast<uint32_t>(flg)) == 0) return 0U;
  const uint16_t raw_id = CL_Sound_GetEntryRawSeId(reinterpret_cast<const uint16_t*>(entry));
  return CL_Sound_PackSeIdAndPlay(raw_id, vol, static_cast<uint32_t>(pan), 0);
}

// ---------------------------------------------------------------------------
// 0x00480d90 FUN_00480d90 (CL_Sound_PlayActorCatSe)
// Dispatches actor sound categories through 0x005ce8c0 table.
// @verified: host_test, emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" uint32_t CL_CDECL CL_Sound_PlayActorCatSe(
    uint32_t cat, int32_t idx, const float* pos, void* actor_obj) {
  ensure_sound_rom_tables_init();
  switch (cat) {
    case 2U:  return CL_Sound_Cat2Handler_00480f30(cat, idx, pos, actor_obj);
    case 3U:  return CL_Sound_PlayCatTable5Sub2_00480ff0(cat, static_cast<uint32_t>(idx), pos, actor_obj);
    case 4U:  return CL_Sound_PlayCatTable5_00481080(cat, static_cast<uint32_t>(idx), pos, actor_obj);
    case 5U:  return CL_Sound_PlayCatTable7Step_00481110(cat, idx, pos, actor_obj);
    case 6U:  CL_Sound_PlayCatTableWithSurf004812a0(static_cast<int32_t>(cat), idx, pos, actor_obj); return 1U;
    case 7U:  return CL_Sound_PlayCatTable7_00481340(cat, idx, pos, actor_obj);
    case 9U:  return CL_Sound_Cat9Handler_004813f0(cat, idx, pos, actor_obj);
    case 10U: return CL_Sound_CatAHandler_00481490(cat, idx, pos, actor_obj);
    case 11U: return CL_Sound_PlayActorTable00481520(cat, idx, pos, actor_obj);
    case 12U: return CL_Sound_PlayStepSe(cat, idx, pos, actor_obj);
    case 16U:
    case 17U:
    case 37U:
      return CL_Sound_CatBoneHandler_00480e50(cat, idx, pos, actor_obj);
    case 8U:
    case 18U: case 19U: case 20U: case 21U: case 22U: case 23U: case 24U: case 25U:
    case 26U: case 27U: case 28U: case 29U: case 30U: case 31U: case 32U: case 33U:
    case 34U: case 35U: case 38U: case 39U: case 40U: case 41U: case 42U: case 43U:
    case 44U: case 45U: case 46U: case 47U: case 48U: case 49U:
      return CL_Sound_CatDefaultHandler_00480dc0(cat, idx, pos, actor_obj);
    default:
      return 1U;
  }
}

// ---------------------------------------------------------------------------
// 0x00481630 FUN_00481630 (CL_Sound_PlayActorPosSe)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Sound_PlayActorPosSe(void* actor_obj, uint8_t cat, uint8_t idx) {
  uint8_t* act = reinterpret_cast<uint8_t*>(actor_obj);
  CL_Sound_PlayActorCatSe(static_cast<uint32_t>(cat), static_cast<int32_t>(idx),
                          reinterpret_cast<const float*>(act + 0x750U), actor_obj);
}

// ---------------------------------------------------------------------------
// 0x00481e10 FUN_00481e10 (CL_Sound_FindAnimCueTable)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" const void* CL_CDECL CL_Sound_FindAnimCueTable(uint32_t actor_id, uint32_t motion_id) {
#if defined(CL_WIN32_HOOK)
  uint32_t tbl_addr = 0U;
  uint32_t bank_idx = 0U;
  uint32_t sub_idx = 0U;
  if (actor_id < 0x80U) {
    tbl_addr = *reinterpret_cast<const uint32_t*>(0x005cea94U + actor_id * 4U);
    if (tbl_addr == 0U) return nullptr;
    sub_idx = (motion_id >> 8U) & 3U;
    if (sub_idx > 2U) return nullptr;
    bank_idx = 3U;
  } else {
    if (actor_id < 0x101U || actor_id > 0x11bU) return nullptr;
    tbl_addr = *reinterpret_cast<const uint32_t*>(0x005ce890U + actor_id * 4U);
    if (tbl_addr == 0U) return nullptr;
    sub_idx = actor_id - 0x100U;
    bank_idx = 0U;
  }
  const uint32_t meta = *reinterpret_cast<const uint32_t*>(tbl_addr + 4U + sub_idx * 8U);
  uint32_t m = motion_id & 0xffU;
  if ((meta & 0xffffU) == 0U) {
    m >>= 1U;
  }
  if (m < (meta >> 16U)) {
    const uint8_t* map = *reinterpret_cast<const uint8_t* const*>(tbl_addr + sub_idx * 8U);
    const uint32_t cue_idx = map ? static_cast<uint32_t>(map[m]) : 0U;
    if (cue_idx != 0U) {
      const uint32_t* bank = *reinterpret_cast<const uint32_t* const*>(tbl_addr + bank_idx * 8U);
      return bank ? reinterpret_cast<const void*>(bank[cue_idx]) : nullptr;
    }
  }
  return nullptr;
#else
  const SoundAnimCueDesc* desc = nullptr;
  if (actor_id < 0x80U) {
    const uint32_t sub_idx = (motion_id >> 8U) & 3U;
    if (sub_idx > 2U) return nullptr;
    desc = &kSoundActorCueDescs[actor_id][sub_idx];
  } else {
    if (actor_id < 0x101U || actor_id > 0x11bU) return nullptr;
    desc = &kSoundDoorCueDescs[actor_id - 0x101U];
  }
  if (desc->map_off < 0) return nullptr;
  uint32_t m = motion_id & 0xffU;
  if (desc->flag == 0U) {
    m >>= 1U;
  }
  if (m < static_cast<uint32_t>(desc->cnt)) {
    const int32_t cue_off = kSoundAnimCueMapSlots[static_cast<uint32_t>(desc->map_off) + m];
    if (cue_off >= 0) {
      return &kSoundAnimCueEntries[cue_off];
    }
  }
  return nullptr;
#endif
}

// ---------------------------------------------------------------------------
// 0x00481ec0 FUN_00481ec0 (CL_Sound_FindAnimCueFrame)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" uint64_t CL_CDECL CL_Sound_FindAnimCueFrame(
    const void* table_ptr, int32_t frame, uint8_t cur_idx, uint8_t* out_idx) {
  if (frame < 1) {
    if (out_idx) *out_idx = 0U;
    return 0ULL;
  }
  const uint32_t* tbl = reinterpret_cast<const uint32_t*>(table_ptr);
  uint8_t idx = cur_idx;
  uint32_t lo = tbl[static_cast<size_t>(idx) * 2U];
  uint32_t hi = tbl[static_cast<size_t>(idx) * 2U + 1U];
  int32_t f = static_cast<int32_t>(static_cast<int16_t>(hi >> 16U));
  if (f < 1) {
    idx = static_cast<uint8_t>(idx - 1U);
    lo = tbl[static_cast<size_t>(idx) * 2U];
    hi = tbl[static_cast<size_t>(idx) * 2U + 1U];
    f = static_cast<int32_t>(static_cast<int16_t>(hi >> 16U));
  }
  if (f != frame) {
    if (frame <= f) {
      for (;;) {
        const uint8_t prev = idx;
        if (prev == 0U) {
          if (out_idx) *out_idx = 0U;
          return 0ULL;
        }
        idx = static_cast<uint8_t>(prev - 1U);
        lo = tbl[static_cast<size_t>(idx) * 2U];
        hi = tbl[static_cast<size_t>(idx) * 2U + 1U];
        f = static_cast<int32_t>(static_cast<int16_t>(hi >> 16U));
        if (f == frame) break;
        if (frame >= f) {
          if (out_idx) *out_idx = prev;
          return 0ULL;
        }
      }
    } else {
      for (;;) {
        idx = static_cast<uint8_t>(idx + 1U);
        lo = tbl[static_cast<size_t>(idx) * 2U];
        hi = tbl[static_cast<size_t>(idx) * 2U + 1U];
        f = static_cast<int32_t>(static_cast<int16_t>(hi >> 16U));
        if (f == frame) break;
        if (f < 1 || frame <= f) {
          if (out_idx) *out_idx = idx;
          return 0ULL;
        }
      }
    }
  }
  if (out_idx) {
    *out_idx = static_cast<uint8_t>(idx + 1U);
  }
  return (static_cast<uint64_t>(hi) << 32U) | static_cast<uint64_t>(lo);
}

// ---------------------------------------------------------------------------
// 0x00481d30 FUN_00481d30 (CL_Sound_TickAnimBoneCue)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" int32_t CL_CDECL CL_Sound_TickAnimBoneCue(void* actor_obj) {
  uint8_t* act = reinterpret_cast<uint8_t*>(actor_obj);
  if (act[0x1d3] != 0U) {
    return -1;
  }
  uint16_t actor_id = 0U, mot_id = 0U;
  int16_t mot_frame = 0;
  memcpy(&actor_id, act + 0x1ceU, 2U);
  memcpy(&mot_id, act + 0x6a4U, 2U);
  memcpy(&mot_frame, act + 0x6a8U, 2U);
  const void* tbl = CL_Sound_FindAnimCueTable(actor_id, mot_id);
  if (!tbl) { // 0x481d66: test %edi,%edi; jne 0x481d80
    act[0x1e38] = 0U;
    act[0x1e37] = 0U;
    act[0x1e36] = 0U;
    return 0;
  }
  const uint8_t lo = static_cast<uint8_t>(mot_id & 0xffU);
  const uint8_t hi = static_cast<uint8_t>((mot_id >> 8U) & 0xffU);
  if (act[0x1e36] != lo || act[0x1e37] != hi) {
    act[0x1e36] = lo;
    act[0x1e38] = 0U;
    act[0x1e37] = hi;
  }
  const uint64_t cue = CL_Sound_FindAnimCueFrame(tbl, static_cast<int32_t>(mot_frame),
                                                 act[0x1e38], act + 0x1e38U);
  if (cue == 0ULL) {
    return 0;
  }
  const int32_t bone_idx = static_cast<int32_t>(static_cast<int8_t>((cue >> 40U) & 0xffU));
  CL_Sound_PlayActorBoneSe(static_cast<uint32_t>(cue & 0xffffffffU), actor_obj, 0, bone_idx);
  return 1;
}

// ---------------------------------------------------------------------------
// 0x00482000 FUN_00482000 (CL_Sound_GetAnimSeTable)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" const uint16_t* CL_CDECL CL_Sound_GetAnimSeTable(uint32_t actor_id) {
  const int32_t idx = CL_Sound_NormalizeSlotId(actor_id);
  if (idx == -1) return nullptr;
#if defined(CL_WIN32_HOOK)
  return reinterpret_cast<const uint16_t* const*>(0x005d1220U)[idx];
#else
  if (idx < 0 || idx >= 128) return nullptr;
  const int32_t off = kSoundAnimSeTableOffsets[idx];
  return (off >= 0) ? &kSoundAnimSeRows[off] : nullptr;
#endif
}

// ---------------------------------------------------------------------------
// 0x00482020 FUN_00482020 (CL_Sound_TickActorAnimSe)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Sound_TickActorAnimSe(void* actor_obj) {
  uint8_t* act = reinterpret_cast<uint8_t*>(actor_obj);
  if (CL_Sound_TickAnimBoneCue(actor_obj) != 0) return;
  uint16_t actor_id = 0U, mot_id = 0U, mot_id2 = 0U;
  int16_t mot_frame = 0, mot_frame2 = 0;
  memcpy(&actor_id, act + 0x1ceU, 2U);
  memcpy(&mot_id, act + 0x6a4U, 2U);
  memcpy(&mot_frame, act + 0x6a8U, 2U);
  memcpy(&mot_id2, act + 0x6d4U, 2U);
  memcpy(&mot_frame2, act + 0x6d8U, 2U);
  const uint16_t* tbl = CL_Sound_GetAnimSeTable(actor_id);
  if (!tbl || act[0x1d3] != 0U) return; // 0x482049: test %esi,%esi; je 0x482110

  for (const uint16_t* p = tbl; p[0] != 0xffffU; p += 3) {
    if (p[0] == mot_id && static_cast<int32_t>(p[1]) == static_cast<int32_t>(mot_frame)) {
      CL_Sound_PlayActorPosSe(actor_obj, static_cast<uint8_t>(p[2] & 0xffU),
                              static_cast<uint8_t>((p[2] >> 8U) & 0xffU));
      break;
    }
  }
  if (actor_id == 1U && mot_id != mot_id2) {
    for (const uint16_t* p = tbl; p[0] != 0xffffU; p += 3) {
      if (static_cast<uint32_t>(p[0]) + 1U == static_cast<uint32_t>(mot_id2) &&
          static_cast<int32_t>(p[1]) == static_cast<int32_t>(mot_frame2)) {
        CL_Sound_PlayActorPosSe(actor_obj, static_cast<uint8_t>(p[2] & 0xffU),
                                static_cast<uint8_t>((p[2] >> 8U) & 0xffU));
        return;
      }
    }
  }
}

// ---------------------------------------------------------------------------
// M4 Step 2: BGM (.ikm OggS + .ogg) Dual-Stream Vorbis Engine
// Disassembled from ChaosLegion.exe:
//   0x00406030 / 0x004819f0 CL_Bgm_PauseAll
//   0x00406060 / 0x004818d0 CL_Bgm_PlayTrack
//   0x00406250 CL_Bgm_TrackHasAlt
//   0x004062b0 / 0x00481970 CL_Bgm_Stop
//   0x00406320 / 0x004819a0 CL_Bgm_SetMasterVol
//   0x00406430 / 0x00481960 CL_Bgm_FadeOut
//   0x00406510 / 0x00481980 CL_Bgm_FadeAll
//   0x00406610 / 0x00481950 CL_Bgm_ResumeAll
//   0x00406780 / 0x004819b0 CL_Bgm_SetStreamVol
//   0x00406870 CL_Bgm_CalcScaledVol
//   0x00406890 / 0x004819d0 CL_Bgm_FadeStreamVol
//   0x00481910 CL_Bgm_PlayWithFade
//   0x004824c0 CL_Bgm_PrepareStage
//   0x004825e0 CL_Bgm_StartStage
//   0x004826a0 CL_Bgm_SwitchCalmBattle
// ---------------------------------------------------------------------------
namespace {

constexpr int32_t kNumBgmTracks = 41;

// Exact BGM track paths from 0x005a8670 (main) and 0x005aaf70 (alt -2 battle loop)
static const char* const kBgmMainPaths[kNumBgmTracks] = {
  "sound\\bgm\\st01-1.ikm",    //  0
  "sound\\bgm\\st02-1.ikm",    //  1
  "sound\\bgm\\st03-1.ikm",    //  2
  "sound\\bgm\\st04-1.ikm",    //  3
  "sound\\bgm\\st05-1.ikm",    //  4
  "sound\\bgm\\st06-1.ikm",    //  5
  "sound\\bgm\\st07-1.ikm",    //  6
  "sound\\bgm\\st08-1.ikm",    //  7
  "sound\\bgm\\st09-1.ikm",    //  8
  "sound\\bgm\\st10-1.ikm",    //  9
  "sound\\bgm\\bo01-1.ikm",    // 10
  "sound\\bgm\\bo02-1.ikm",    // 11
  "sound\\bgm\\bo03-1.ikm",    // 12
  "sound\\bgm\\bo04-1.ikm",    // 13
  "sound\\bgm\\bo05-1.ikm",    // 14
  "sound\\bgm\\bo06.ikm",      // 15
  "sound\\bgm\\INTER1-1.ikm",  // 16
  "sound\\bgm\\INTER2-1.ikm",  // 17
  "sound\\bgm\\INTER3-1.ikm",  // 18
  "sound\\bgm\\maintitle.ikm", // 19 (0x13)
  "sound\\bgm\\na_00_e.ogg",   // 20
  "sound\\bgm\\na_01_e.ogg",   // 21
  "sound\\bgm\\na_02_e.ogg",   // 22
  "sound\\bgm\\na_03_e.ogg",   // 23
  "sound\\bgm\\na_04_e.ogg",   // 24
  "sound\\bgm\\na_05_e.ogg",   // 25
  "sound\\bgm\\na_06_e.ogg",   // 26
  "sound\\bgm\\na_07_e.ogg",   // 27
  "sound\\bgm\\na_00_e.ogg",   // 28
  "sound\\bgm\\na_01_e.ogg",   // 29
  "sound\\bgm\\na_02_e.ogg",   // 30
  "sound\\bgm\\na_03_e.ogg",   // 31
  "sound\\bgm\\na_04_e.ogg",   // 32
  "sound\\bgm\\na_05_e.ogg",   // 33
  "sound\\bgm\\na_06_e.ogg",   // 34
  "sound\\bgm\\na_07_e.ogg",   // 35
  "",                          // 36
  "",                          // 37
  "sound\\bgm\\st_title.ikm",  // 38 (0x26)
  "sound\\bgm\\bo15demo.ogg",  // 39 (0x27)
  "",                          // 40
};

static const char* const kBgmAltPaths[kNumBgmTracks] = {
  "sound\\bgm\\st01-2.ikm",    //  0
  "sound\\bgm\\st02-2.ikm",    //  1
  "sound\\bgm\\st03-2.ikm",    //  2
  "sound\\bgm\\st04-2.ikm",    //  3
  "sound\\bgm\\st05-2.ikm",    //  4
  "sound\\bgm\\st06-2.ikm",    //  5
  "sound\\bgm\\st07-2.ikm",    //  6
  "sound\\bgm\\st08-2.ikm",    //  7
  "sound\\bgm\\st09-2.ikm",    //  8
  "sound\\bgm\\st10-2.ikm",    //  9
  "sound\\bgm\\bo01-2.ikm",    // 10
  "sound\\bgm\\bo02-2.ikm",    // 11
  "sound\\bgm\\bo03-2.ikm",    // 12
  "sound\\bgm\\bo04-2.ikm",    // 13
  "sound\\bgm\\bo05-2.ikm",    // 14
  "",                          // 15
  "sound\\bgm\\INTER1-2.ikm",  // 16
  "sound\\bgm\\INTER2-2.ikm",  // 17
  "sound\\bgm\\INTER3-2.ikm",  // 18
  "", "", "", "", "", "", "", "", "", "", "",
  "", "", "", "", "", "", "", "", "", "", "",
};

struct StageBgmDesc {
  int16_t track_id;
  uint8_t vol1;
  uint8_t vol2;
};

// Exact table at 0x005d2fa8 (40 entries x 4 bytes)
static const StageBgmDesc kStageBgmDescs[40] = {
  { -1,  0,  0 }, {  0, 55, 78 }, {  0, 55, 78 }, { 10, 76,  0 },
  {  1, 60, 78 }, { 11, 70,  0 }, {  1, 60, 78 }, { 10, 76,  0 },
  {  2, 56, 81 }, { 10, 76,  0 }, {  2, 56, 81 }, {  2, 56, 81 },
  { 11, 70,  0 }, {  3, 65, 81 }, {  3, 65, 81 }, {  4, 70, 81 },
  {  4, 70, 81 }, { 10, 76,  0 }, {  5, 65, 81 }, {  5, 65, 81 },
  {  5, 65, 81 }, { 11, 70,  0 }, {  6, 63, 84 }, {  6, 63, 84 },
  { 10, 76,  0 }, {  7, 60, 88 }, {  7, 60, 88 }, { 11, 70,  0 },
  {  7, 60, 88 }, {  7, 60, 88 }, { 13, 70,  0 }, {  8, 65, 82 },
  {  8, 65, 82 }, { 11, 70,  0 }, {  9, 54, 74 }, {  9, 54, 74 },
  {  9, 54, 74 }, { 14, 70,  0 }, { 12, 95,  0 }, { 15, 90,  0 },
};

struct BgmStreamSlot {
  std::vector<uint8_t> raw;
#if defined(CL_VITA)
  std::vector<char>    io_buf; // 64 KiB stdio read buffer for streamed Vorbis (freed AFTER stb_vorbis_close)
#endif
  stb_vorbis*          vorbis = nullptr;
  int32_t              sample_rate = 44100;
  int32_t              channels = 2;
  uint32_t             loop_start = 0U;
  uint32_t             loop_end = 0U;
  uint64_t             sample_pos = 0ULL;
  float                cur_gain = 1.0f;
  float                target_gain = 1.0f;
  float                gain_step_per_frame = 0.0f;
  bool                 paused = false;
  bool                 loop = true;
  bool                 active = false;
};

// Two independent BGM channels (ch=0 main stage, ch=1 secondary/demo; selected by g_SoundActiveCh 0x00670978),
// each with 2 streams (slot 0 = main/-1, slot 1 = alt/-2), matching 0x004062bc [8*ch + 0x66ff78].
BgmStreamSlot g_BgmStreams[2][2];

static inline int32_t active_bgm_ch() {
  const int32_t ch = CL_GLOBAL_VAR(int32_t, g_SoundActiveCh, 0x00670978);
  return (ch >= 0 && ch < 2) ? ch : 0;
}
#if defined(CL_VITA)
SceUID g_BgmMutex = -1;
#endif

// helper: Vita BGM mutex lock
void bgm_lock() {
#if defined(CL_VITA)
  if (g_BgmMutex >= 0) sceKernelLockMutex(g_BgmMutex, 1, nullptr);
#endif
}
// helper: Vita BGM mutex unlock
void bgm_unlock() {
#if defined(CL_VITA)
  if (g_BgmMutex >= 0) sceKernelUnlockMutex(g_BgmMutex, 1);
#endif
}

// helper: open OGG/IKM Vorbis stream into BGM mixer slot
bool open_bgm_vorbis_slot(int32_t ch, int32_t slot, const char* rel_path) {
  if (ch < 0 || ch >= 2 || slot < 0 || slot >= 2 || !rel_path || rel_path[0] == '\0') return false;
  const uint32_t sz = CL_VfsGetFileSize(rel_path);
  if (sz < 0x38U) return false;

#if defined(CL_VITA)
  // Stream directly from ux0: via buffered FILE* + stb_vorbis_open_file_section (saves ~9-19 MiB RAM)
  if (FILE* f = cl_plat_file_open_read_stdio(rel_path)) {
    uint8_t hdr[512]{};
    const size_t hdr_read = fread(hdr, 1U, (sz < sizeof(hdr)) ? sz : sizeof(hdr), f);
    if (hdr_read < 0x38U) {
      fclose(f);
      return false;
    }

    size_t ogg_off = 0U;
    uint32_t loop_s = 0U;
    uint32_t loop_e = 0U;
    bool is_ikm = false;
    if (std::memcmp(hdr, "IKM\0", 4U) == 0) {
      is_ikm = true;
      loop_s = rd_u32_le(hdr + 0x14U);
      loop_e = rd_u32_le(hdr + 0x18U);
      bool found = false;
      for (size_t i = 0x10U; i + 4U <= hdr_read && i < 0x100U; ++i) {
        if (std::memcmp(hdr + i, "OggS", 4U) == 0) {
          ogg_off = i;
          found = true;
          break;
        }
      }
      if (!found) {
        fclose(f);
        return false;
      }
    } else if (std::memcmp(hdr, "OggS", 4U) != 0) {
      fclose(f);
      return false;
    }

    int32_t hdr_ch = 2;
    int32_t hdr_sr = 44100;
    if (ogg_off + 28U + 16U <= hdr_read) {
      const uint8_t nsegs = hdr[ogg_off + 26U];
      const size_t pay_off = ogg_off + 27U + nsegs;
      if (pay_off + 16U <= hdr_read &&
          hdr[pay_off] == 1U && std::memcmp(hdr + pay_off + 1U, "vorbis", 6U) == 0) {
        hdr_ch = static_cast<int32_t>(hdr[pay_off + 11U]);
        hdr_sr = static_cast<int32_t>(rd_u32_le(hdr + pay_off + 12U));
      }
    }

    std::vector<char> io_buf(64U * 1024U);
    setvbuf(f, io_buf.data(), _IOFBF, io_buf.size());
    if (fseek(f, static_cast<long>(ogg_off), SEEK_SET) != 0) {
      fclose(f);
      return false;
    }

    int err = 0;
    const unsigned int sec_len = static_cast<unsigned int>(sz - static_cast<uint32_t>(ogg_off));
    stb_vorbis* v = stb_vorbis_open_file_section(f, 1, &err, nullptr, sec_len);
    if (!v && is_ikm) {
      // Check if stripped/zeroed rip using a small 16 KiB probe instead of loading whole file
      const size_t chk_s = (sz > 0x1000U) ? 0x1000U : (ogg_off + 0x80U);
      const size_t chk_len = (chk_s + 0x4000U < sz) ? 0x4000U : (sz > chk_s ? (sz - chk_s) : 0U);
      bool has_payload = false;
      if (chk_len > 0U && fseek(f, static_cast<long>(chk_s), SEEK_SET) == 0) {
        uint8_t probe[512];
        size_t rem = chk_len;
        while (rem > 0U && !has_payload) {
          const size_t n = fread(probe, 1U, (rem < sizeof(probe)) ? rem : sizeof(probe), f);
          if (n == 0U) break;
          for (size_t i = 0; i < n; ++i) {
            if (probe[i] != 0U) {
              has_payload = true;
              break;
            }
          }
          rem -= n;
        }
      }
      fclose(f);
      if (has_payload) return false;
      BgmStreamSlot& s = g_BgmStreams[ch][slot];
      if (s.vorbis) {
        stb_vorbis_close(s.vorbis);
        s.vorbis = nullptr;
      }
      std::vector<char>().swap(s.io_buf);
      std::vector<uint8_t>().swap(s.raw);
      s.sample_rate = hdr_sr;
      s.channels    = hdr_ch;
      s.loop_start  = loop_s;
      s.loop_end    = loop_e;
      s.sample_pos  = 0ULL;
      s.paused      = false;
      s.loop        = true;
      s.active      = true;
      return true;
    }
    if (!v) {
      fclose(f);
      return false;
    }

    const stb_vorbis_info info = stb_vorbis_get_info(v);
    BgmStreamSlot& s = g_BgmStreams[ch][slot];
    if (s.vorbis) {
      stb_vorbis_close(s.vorbis);
      s.vorbis = nullptr;
    }
    std::vector<uint8_t>().swap(s.raw);
    s.io_buf      = std::move(io_buf);
    s.vorbis      = v;
    s.sample_rate = info.sample_rate;
    s.channels    = info.channels;
    s.loop_start  = loop_s;
    s.loop_end    = loop_e;
    s.sample_pos  = 0ULL;
    s.paused      = false;
    s.loop        = true;
    s.active      = true;
    return true;
  }
#endif

  std::vector<uint8_t> buf(sz);
  if (CL_VfsReadFile(rel_path, buf.data()) <= 0) return false;

  size_t ogg_off = 0U;
  uint32_t loop_s = 0U;
  uint32_t loop_e = 0U;
  bool is_ikm = false;
  if (std::memcmp(buf.data(), "IKM\0", 4U) == 0) {
    is_ikm = true;
    loop_s = rd_u32_le(buf.data() + 0x14U);
    loop_e = rd_u32_le(buf.data() + 0x18U);
    bool found = false;
    for (size_t i = 0x10U; i + 4U <= buf.size() && i < 0x100U; ++i) {
      if (std::memcmp(buf.data() + i, "OggS", 4U) == 0) {
        ogg_off = i;
        found = true;
        break;
      }
    }
    if (!found) return false;
  } else if (std::memcmp(buf.data(), "OggS", 4U) != 0) {
    return false;
  }

  // Extract Vorbis Identification Header (Page 0) rate/channels if present
  int32_t hdr_ch = 2;
  int32_t hdr_sr = 44100;
  if (ogg_off + 28U + 16U <= buf.size()) {
    const uint8_t nsegs = buf[ogg_off + 26U];
    const size_t pay_off = ogg_off + 27U + nsegs;
    if (pay_off + 16U <= buf.size() &&
        buf[pay_off] == 1U && std::memcmp(buf.data() + pay_off + 1U, "vorbis", 6U) == 0) {
      hdr_ch = static_cast<int32_t>(buf[pay_off + 11U]);
      hdr_sr = static_cast<int32_t>(rd_u32_le(buf.data() + pay_off + 12U));
    }
  }

  int err = 0;
  stb_vorbis* v = stb_vorbis_open_memory(
      buf.data() + ogg_off, static_cast<int>(buf.size() - ogg_off), &err, nullptr);
  if (!v && is_ikm) {
    // Check if this .ikm is a stripped/zeroed rip (valid IKM + OggS ID header, zeroed audio pages >4KB)
    bool has_payload = false;
    const size_t chk_s = (buf.size() > 0x1000U) ? 0x1000U : ogg_off + 0x80U;
    const size_t chk_e = (chk_s + 0x4000U < buf.size()) ? (chk_s + 0x4000U) : buf.size();
    for (size_t i = chk_s; i < chk_e; ++i) {
      if (buf[i] != 0U) {
        has_payload = true;
        break;
      }
    }
    if (has_payload) return false;
    BgmStreamSlot& s = g_BgmStreams[ch][slot];
    if (s.vorbis) {
      stb_vorbis_close(s.vorbis);
      s.vorbis = nullptr;
    }
    s.raw.clear(); // No need to keep zero-padded ripped data in RAM
    s.sample_rate = hdr_sr;
    s.channels    = hdr_ch;
    s.loop_start  = loop_s;
    s.loop_end    = loop_e;
    s.sample_pos  = 0ULL;
    s.paused      = false;
    s.loop        = true;
    s.active      = true;
    return true;
  }
  if (!v) return false;

  const stb_vorbis_info info = stb_vorbis_get_info(v);
  BgmStreamSlot& s = g_BgmStreams[ch][slot];
  if (s.vorbis) {
    stb_vorbis_close(s.vorbis);
    s.vorbis = nullptr;
  }
  s.raw         = std::move(buf);
  s.vorbis      = v;
  s.sample_rate = info.sample_rate;
  s.channels    = info.channels;
  s.loop_start  = loop_s;
  s.loop_end    = loop_e;
  s.sample_pos  = 0ULL;
  s.paused      = false;
  s.loop        = true;
  s.active      = true;
  return true;
}

// helper: close BGM stream slot
void close_bgm_slot(int32_t ch, int32_t slot) {
  if (ch < 0 || ch >= 2 || slot < 0 || slot >= 2) return;
  BgmStreamSlot& s = g_BgmStreams[ch][slot];
  s.active = false;
  s.paused = false;
  s.gain_step_per_frame = 0.0f;
  if (s.vorbis) {
    stb_vorbis_close(s.vorbis);
    s.vorbis = nullptr;
  }
#if defined(CL_VITA)
  std::vector<char>().swap(s.io_buf);
#endif
  std::vector<uint8_t>().swap(s.raw);
  s.sample_pos = 0ULL;
}

// Independent master option gains (0.0f..1.0f), matching IKSound outer submix volumes
// so calm/battle stream fades, track changes, and bank loads never clobber OPTIONS -> SOUND sliders.
static float g_BgmOptGain = 1.0f;
static float g_SeOptGain  = 1.0f;

// helper: mix active Vorbis/IKM BGM streams to stereo PCM
void mix_bgm_streams(int16_t* dst_interleaved, int32_t frames) {
  if (!dst_interleaved || frames <= 0) return;
  std::memset(dst_interleaved, 0, static_cast<size_t>(frames) * 2U * sizeof(int16_t));

  int32_t accum[1024 * 2];
  if (frames > 1024) frames = 1024;
  std::memset(accum, 0, static_cast<size_t>(frames) * 2U * sizeof(int32_t));

  bgm_lock();
  for (int32_t ch = 0; ch < 2; ++ch) {
  for (int32_t si = 0; si < 2; ++si) {
    BgmStreamSlot& s = g_BgmStreams[ch][si];
    if (!s.active || s.paused || !s.vorbis) continue;

    // Advance smooth volume fade (1024 samples at 44.1kHz ~= 1.39 game frames at 60fps)
    if (s.gain_step_per_frame != 0.0f) {
      const float step = s.gain_step_per_frame * (static_cast<float>(frames) / 735.0f);
      s.cur_gain += step;
      if ((step > 0.0f && s.cur_gain >= s.target_gain) ||
          (step < 0.0f && s.cur_gain <= s.target_gain)) {
        s.cur_gain = s.target_gain;
        s.gain_step_per_frame = 0.0f;
      }
    }

    const int32_t src_rate = (s.sample_rate > 0) ? s.sample_rate : 44100;
    const int32_t in_frames = (src_rate == 44100)
        ? frames
        : static_cast<int32_t>((static_cast<int64_t>(frames) * src_rate + 44099) / 44100);
    int16_t raw_tmp[1280 * 2]{};
    const int32_t req = (in_frames <= 1280) ? in_frames : 1280;
    int32_t filled = 0;
    int32_t safety = 0;
    while (filled < req && safety < 4) {
      ++safety;
      int32_t want = req - filled;
      if (s.loop && s.loop_end > s.loop_start && s.sample_pos < s.loop_end) {
        const uint64_t rem = s.loop_end - s.sample_pos;
        if (rem < static_cast<uint64_t>(want)) want = static_cast<int32_t>(rem);
      }
      const int got = stb_vorbis_get_samples_short_interleaved(
          s.vorbis, 2, raw_tmp + filled * 2, want * 2);
      if (got > 0) {
        filled += got;
        s.sample_pos += static_cast<uint64_t>(got);
      }
      if (got < want || (s.loop && s.loop_end > s.loop_start && s.sample_pos >= s.loop_end)) {
        if (s.loop) {
          const unsigned int target = (s.loop_end > s.loop_start) ? s.loop_start : 0U;
          if (stb_vorbis_seek(s.vorbis, target) != 0) {
            s.sample_pos = target;
          } else {
            stb_vorbis_seek_start(s.vorbis);
            s.sample_pos = 0ULL;
          }
        } else {
          break;
        }
      }
    }

    const float g = s.cur_gain * g_BgmOptGain;
    if (g > 0.0005f && filled > 0) {
      if (src_rate == 44100 || filled < 2) {
        const int32_t cnt = (filled < frames) ? filled : frames;
        for (int32_t i = 0; i < cnt * 2; ++i) {
          accum[i] += static_cast<int32_t>(static_cast<float>(raw_tmp[i]) * g);
        }
      } else {
        const float ratio = static_cast<float>(filled - 1) / static_cast<float>(frames > 1 ? frames - 1 : 1);
        for (int32_t i = 0; i < frames; ++i) {
          const float fidx = static_cast<float>(i) * ratio;
          const int32_t idx0 = static_cast<int32_t>(fidx);
          const int32_t idx1 = (idx0 + 1 < filled) ? (idx0 + 1) : idx0;
          const float frac = fidx - static_cast<float>(idx0);
          const float l = static_cast<float>(raw_tmp[idx0 * 2 + 0]) * (1.0f - frac) +
                          static_cast<float>(raw_tmp[idx1 * 2 + 0]) * frac;
          const float r = static_cast<float>(raw_tmp[idx0 * 2 + 1]) * (1.0f - frac) +
                          static_cast<float>(raw_tmp[idx1 * 2 + 1]) * frac;
          accum[i * 2 + 0] += static_cast<int32_t>(l * g);
          accum[i * 2 + 1] += static_cast<int32_t>(r * g);
        }
      }
    }
  }
  }
  bgm_unlock();

  for (int32_t i = 0; i < frames * 2; ++i) {
    int32_t v = accum[i];
    if (v > 32767) v = 32767;
    if (v < -32768) v = -32768;
    dst_interleaved[i] = static_cast<int16_t>(v);
  }
}

#if defined(CL_VITA)
// helper: Vita audio output thread BGM mixer callback
void vita_bgm_audio_cb(int16_t* dst_interleaved, int frames, void* user) {
  (void)user;
  mix_bgm_streams(dst_interleaved, static_cast<int32_t>(frames));
}
#endif

} // namespace

// helper: Vita BGM mutex & callback setup
static void bgm_init_lock_and_callback(void) {
#if defined(CL_VITA)
  if (g_BgmMutex < 0) {
    g_BgmMutex = sceKernelCreateMutex("cl_bgm_mtx", 0, 0, nullptr);
  }
  cl_vita::audio_set_bgm_callback(&vita_bgm_audio_cb, nullptr);
#endif
}

// ---------------------------------------------------------------------------
// 0x00406250 FUN_00406250 (CL_Bgm_TrackHasAlt)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" uint8_t CL_CDECL CL_Bgm_TrackHasAlt(int32_t track_id) {
  if (CL_GLOBAL_VAR(uint8_t, g_SoundEnabled, 0x00670971) == 0U) return 0U;
  if (track_id < 0 || track_id >= kNumBgmTracks) return 0U;
  return (kBgmAltPaths[track_id][0] != '\0') ? 1U : 0U;
}

// ---------------------------------------------------------------------------
// 0x00406870 FUN_00406870 (CL_Bgm_CalcScaledVol)
// @verified: emu_ab
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" int32_t CL_CDECL CL_Bgm_CalcScaledVol(int32_t vol) {
  return (vol << 8) / 128;
}

// 0x00405fe0 FUN_00405fe0 (CL_Bgm_TrackToBankId)
// Ghidra: analysis/decompiled_core/functions/0x405fe0.c
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_Bgm_TrackToBankId(uint32_t packed_id) {
  const uint32_t grp = (packed_id >> 8U) & 0xffU;
  const uint32_t idx = packed_id & 0xffU;
  if (packed_id == 0U || grp > 1U || idx > 41U) return -1;
  int16_t bank_id = 0;
  if (grp == 0U) {
    if (idx == 41U) {
      std::memcpy(&bank_id, CL_GLOBAL_PTR(uint32_t, g_BgmCurrentTrack, 0x00670960), 2U);
    } else {
      std::memcpy(&bank_id, CL_GLOBAL_PTR(uint8_t, g_BgmTrackSlot0_006701b0, 0x006701b0) + idx * 0x30U, 2U);
    }
  } else {
    if (idx == 41U) {
      std::memcpy(&bank_id, CL_GLOBAL_PTR(uint32_t, g_Unk0066ff78, 0x0066ff78), 2U);
    } else {
      std::memcpy(&bank_id, CL_GLOBAL_PTR(uint8_t, g_BgmTrackSlot1_0066f7c8, 0x0066f7c8) + idx * 0x30U, 2U);
    }
  }
  return static_cast<int32_t>(bank_id);
}

// 0x00405f20 FUN_00405f20 (CL_Bgm_CloseSlotRaw)
// Ghidra: analysis/decompiled_core/functions/0x405f20.c
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Bgm_CloseSlotRaw(int32_t ch, int32_t sub) {
  if (CL_GLOBAL_VAR(uint8_t, g_SoundEnabled, 0x00670971) == 0U) return;
  if (ch < 0 || ch >= 2 || sub < 0 || sub >= 2) return;
  (void)CL_Bgm_TrackToBankId(static_cast<uint32_t>(ch));
  (void)CL_IKSound_GetInstance();
  close_bgm_slot(ch, sub);
}

// 0x00406180 FUN_00406180 (CL_Bgm_OpenSlotRaw)
// Ghidra: analysis/decompiled_core/functions/0x406180.c
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_Bgm_OpenSlotRaw(int32_t ch, int32_t sub, int32_t track_id) {
  if (CL_GLOBAL_VAR(uint8_t, g_SoundEnabled, 0x00670971) == 0U) return 1;
  if (ch < 0 || ch >= 2 || sub < 0 || sub >= 2) return 0;
  CL_Bgm_CloseSlotRaw(ch, sub);
  (void)CL_Bgm_TrackToBankId(static_cast<uint32_t>(track_id));
  (void)CL_IKSound_GetInstance();
  const char* path = (sub == 0) ? kBgmMainPaths[track_id] : kBgmAltPaths[track_id];
  return open_bgm_vorbis_slot(ch, sub, path) ? 1 : 0;
}

// ---------------------------------------------------------------------------
// 0x004062b0 FUN_004062b0 (CL_Bgm_Stop)
// @verified: emu_ab, host_test
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" int32_t CL_CDECL CL_Bgm_Stop(void) {
  if (CL_GLOBAL_VAR(uint8_t, g_SoundEnabled, 0x00670971) == 0U) return 0;
  const int32_t ch = active_bgm_ch(); // 0x4062bc: mov eax, [0x670978]
  if (!g_BgmStreams[ch][0].active) return -1; // 0x4062c8: test %ecx,%ecx; jne 0x4062d0
  bgm_lock();
  CL_Bgm_CloseSlotRaw(ch, 0); // 0x4062e8: CL_Bgm_CloseSlotRaw(ch, 0)
  CL_Bgm_CloseSlotRaw(ch, 1); // 0x406312: CL_Bgm_CloseSlotRaw(ch, 1)
  CL_GLOBAL_PTR(uint32_t, g_BgmPausedFlag, 0x006327a4)[ch] = 0U;
  bgm_unlock();
  return 0;
}

// ---------------------------------------------------------------------------
// 0x00406030 FUN_00406030 (CL_Bgm_PauseAll)
// @verified: emu_ab, host_test
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" int32_t CL_CDECL CL_Bgm_PauseAll(int32_t ch) {
  if (CL_GLOBAL_VAR(uint8_t, g_SoundEnabled, 0x00670971) != 0U) {
    CL_GLOBAL_VAR(int32_t, g_SoundActiveCh, 0x00670978) = (ch >= 0 && ch < 2) ? ch : 0;
  }
  return 0;
}

// ---------------------------------------------------------------------------
// 0x00406610 FUN_00406610 (CL_Bgm_ResumeAll)
// @verified: emu_ab, host_test
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" int32_t CL_CDECL CL_Bgm_ResumeAll(void) {
  if (CL_GLOBAL_VAR(uint8_t, g_SoundEnabled, 0x00670971) == 0U) return 0;
  const int32_t ch = CL_GLOBAL_VAR(int32_t, g_SoundActiveCh, 0x00670978);
  if (ch < 0 || ch >= 2 || !g_BgmStreams[ch][0].active) return -1; // 0x40664d: test %esi,%esi; je 0x4066c6
  const int32_t cur = static_cast<int32_t>(CL_GLOBAL_PTR(uint32_t, g_BgmCurrentTrack, 0x00670960)[ch]);
  (void)CL_Bgm_TrackHasAlt(cur);
  bgm_lock();
  g_BgmStreams[ch][0].paused = false;
  g_BgmStreams[ch][1].paused = false;
  CL_GLOBAL_PTR(uint32_t, g_BgmPausedFlag, 0x006327a4)[ch] = 0U;
  bgm_unlock();
  return 0;
}

// ---------------------------------------------------------------------------
// 0x00406780 FUN_00406780 (CL_Bgm_SetStreamVol)
// @verified: emu_ab, host_test
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" int32_t CL_CDECL CL_Bgm_SetStreamVol(int32_t stream_idx, int32_t vol) {
  if (CL_GLOBAL_VAR(uint8_t, g_SoundEnabled, 0x00670971) == 0U) return 0;
  const int32_t ch = active_bgm_ch();
  const uint8_t sidx = static_cast<uint8_t>(stream_idx & 0xff);
  int32_t slot = -1;
  if (sidx == 0U) slot = 0;
  else if (sidx == 2U) slot = 1;
  else return 0;
  if (!g_BgmStreams[ch][slot].active) return -1; // 0x4067a5: test %edi,%edi; jne 0x4067b1
  const int32_t scaled = CL_Bgm_CalcScaledVol(vol & 0xff);
  CL_GLOBAL_PTR(int32_t, g_BgmStreamVol, 0x006327b4)[slot] = scaled;
  bgm_lock();
  const uint32_t master = CL_GLOBAL_VAR(uint32_t, g_BgmMasterVol, 0x0066ffa0);
  const uint32_t eff = (static_cast<uint32_t>(scaled) * master) >> 8U;
  const float g = CL_Sound_VolToFloat(static_cast<int32_t>(eff));
  g_BgmStreams[ch][slot].cur_gain = g;
  g_BgmStreams[ch][slot].target_gain = g;
  g_BgmStreams[ch][slot].gain_step_per_frame = 0.0f;
  bgm_unlock();
  return 0;
}

// ---------------------------------------------------------------------------
// 0x00406890 FUN_00406890 (CL_Bgm_FadeStreamVol)
// @verified: emu_ab, host_test
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" int32_t CL_CDECL CL_Bgm_FadeStreamVol(int32_t stream_idx, int32_t vol, int32_t fade_frames) {
  if (CL_GLOBAL_VAR(uint8_t, g_SoundEnabled, 0x00670971) == 0U) return 0;
  const uint16_t f16 = static_cast<uint16_t>(fade_frames);
  if (f16 == 0U) {
    return CL_Bgm_SetStreamVol(stream_idx, vol);
  }
  const int32_t ch = active_bgm_ch();
  const uint8_t sidx = static_cast<uint8_t>(stream_idx & 0xff);
  int32_t slot = -1;
  if (sidx == 0U) slot = 0;
  else if (sidx == 2U) slot = 1;
  else return 0;
  if (!g_BgmStreams[ch][slot].active) return -1; // 0x4068d6: test %edi,%edi; jne 0x4068e2
  const int32_t scaled = CL_Bgm_CalcScaledVol(vol & 0xff);
  CL_GLOBAL_PTR(int32_t, g_BgmStreamVol, 0x006327b4)[slot] = scaled;
  (void)CL_Sound_Vol240ToFloat(static_cast<int32_t>(f16));
  bgm_lock();
  const uint32_t master = CL_GLOBAL_VAR(uint32_t, g_BgmMasterVol, 0x0066ffa0);
  const uint32_t eff = (static_cast<uint32_t>(scaled) * master) >> 8U;
  const float tgt = CL_Sound_VolToFloat(static_cast<int32_t>(eff));
  BgmStreamSlot& s = g_BgmStreams[ch][slot];
  s.target_gain = tgt;
  s.gain_step_per_frame = (tgt - s.cur_gain) / static_cast<float>(f16);
  bgm_unlock();
  return 0;
}

// ---------------------------------------------------------------------------
// 0x00406320 FUN_00406320 (CL_Bgm_SetMasterVol)
// @verified: emu_ab, host_test
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" int32_t CL_CDECL CL_Bgm_SetMasterVol(int32_t vol) {
  if (CL_GLOBAL_VAR(uint8_t, g_SoundEnabled, 0x00670971) == 0U) return 0;
  const int32_t ch = active_bgm_ch();
  const uint32_t m = static_cast<uint32_t>(vol & 0xff);
  CL_GLOBAL_VAR(uint32_t, g_BgmMasterVol, 0x0066ffa0) = m;
  if (!g_BgmStreams[ch][0].active) return -1; // 0x40634d: test %ebx,%ebx; jne 0x406359
  bgm_lock();
  const int32_t* sv = CL_GLOBAL_PTR(int32_t, g_BgmStreamVol, 0x006327b4);
  for (int32_t i = 0; i < 2; ++i) {
    const uint32_t eff = (static_cast<uint32_t>(sv[i]) * m) >> 8U;
    const float g = CL_Sound_VolToFloat(static_cast<int32_t>(eff));
    g_BgmStreams[ch][i].cur_gain = g;
    g_BgmStreams[ch][i].target_gain = g;
    g_BgmStreams[ch][i].gain_step_per_frame = 0.0f;
  }
  bgm_unlock();
  return 0;
}

// ---------------------------------------------------------------------------
// 0x00406430 FUN_00406430 (CL_Bgm_FadeOut)
// @verified: emu_ab, host_test
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" int32_t CL_CDECL CL_Bgm_FadeOut(int32_t fade_frames) {
  if (CL_GLOBAL_VAR(uint8_t, g_SoundEnabled, 0x00670971) == 0U) return 0;
  const uint16_t f16 = static_cast<uint16_t>(fade_frames);
  if (f16 == 0U) {
    return CL_Bgm_Stop();
  }
  const int32_t ch = active_bgm_ch();
  if (!g_BgmStreams[ch][0].active) return -1; // 0x406460: test %esi,%esi; jne 0x40646c
  (void)CL_Sound_Vol240ToFloat(static_cast<int32_t>(f16));
  const float zero_g = CL_Sound_VolToFloat(0);
  bgm_lock();
  for (int32_t i = 0; i < 2; ++i) {
    g_BgmStreams[ch][i].target_gain = zero_g;
    g_BgmStreams[ch][i].gain_step_per_frame = (zero_g - g_BgmStreams[ch][i].cur_gain) / static_cast<float>(f16);
  }
  bgm_unlock();
  return 0;
}

// ---------------------------------------------------------------------------
// 0x00406510 FUN_00406510 (CL_Bgm_FadeAll)
// @verified: emu_ab, host_test
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" int32_t CL_CDECL CL_Bgm_FadeAll(int32_t master_vol, int32_t fade_frames) {
  if (CL_GLOBAL_VAR(uint8_t, g_SoundEnabled, 0x00670971) == 0U) return 0;
  const uint16_t f16 = static_cast<uint16_t>(fade_frames);
  if (f16 == 0U) {
    return CL_Bgm_SetMasterVol(master_vol);
  }
  const int32_t ch = active_bgm_ch();
  const uint32_t m = static_cast<uint32_t>(master_vol & 0xff);
  CL_GLOBAL_VAR(uint32_t, g_BgmMasterVol, 0x0066ffa0) = m;
  if (!g_BgmStreams[ch][0].active) return -1; // 0x40655b: test %ebx,%ebx; jne 0x406568
  (void)CL_Sound_Vol240ToFloat(static_cast<int32_t>(f16));
  bgm_lock();
  const int32_t* sv = CL_GLOBAL_PTR(int32_t, g_BgmStreamVol, 0x006327b4);
  for (int32_t i = 0; i < 2; ++i) {
    const uint32_t eff = (static_cast<uint32_t>(sv[i]) * m) >> 8U;
    const float tgt = CL_Sound_VolToFloat(static_cast<int32_t>(eff));
    g_BgmStreams[ch][i].target_gain = tgt;
    g_BgmStreams[ch][i].gain_step_per_frame = (tgt - g_BgmStreams[ch][i].cur_gain) / static_cast<float>(f16);
  }
  bgm_unlock();
  return 0;
}

// ---------------------------------------------------------------------------
// 0x00406060 FUN_00406060 (CL_Bgm_PlayTrack)
// @verified: emu_ab, host_test
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" int32_t CL_CDECL CL_Bgm_PlayTrack(int32_t track_id) {
  if (CL_GLOBAL_VAR(uint8_t, g_SoundEnabled, 0x00670971) == 0U) return 0;
  if (track_id < 0 || track_id >= kNumBgmTracks || kBgmMainPaths[track_id][0] == '\0') {
    return -1;
  }
  bgm_init_lock_and_callback();
  const int32_t ch = active_bgm_ch();

  bgm_lock();
  const bool ok0 = (CL_Bgm_OpenSlotRaw(ch, 0, track_id) != 0);
  bool ok1 = false;
  if (ok0 && CL_Bgm_TrackHasAlt(track_id) != 0U) {
    ok1 = (CL_Bgm_OpenSlotRaw(ch, 1, track_id) != 0);
  } else {
    close_bgm_slot(ch, 1);
  }
  if (ok0) {
    CL_GLOBAL_PTR(uint32_t, g_BgmCurrentTrack, 0x00670960)[ch] = static_cast<uint32_t>(track_id);
    int32_t* sv = CL_GLOBAL_PTR(int32_t, g_BgmStreamVol, 0x006327b4);
    sv[0] = 0x100;
    sv[1] = 0;
    const uint32_t m = CL_GLOBAL_VAR(uint32_t, g_BgmMasterVol, 0x0066ffa0);
    for (int32_t i = 0; i < 2; ++i) {
      const uint32_t eff = (static_cast<uint32_t>(sv[i]) * m) >> 8U;
      const float g = CL_Sound_VolToFloat(static_cast<int32_t>(eff));
      g_BgmStreams[ch][i].cur_gain = g;
      g_BgmStreams[ch][i].target_gain = g;
      g_BgmStreams[ch][i].gain_step_per_frame = 0.0f;
    }
  }
  bgm_unlock();

#if defined(CL_VITA)
  sceClibPrintf("[CL-BGM] PlayTrack ch=%d id=%d (%s) ok0=%d ok1=%d ls=%u le=%u\n",
                ch, track_id, kBgmMainPaths[track_id], ok0 ? 1 : 0, ok1 ? 1 : 0,
                static_cast<unsigned>(g_BgmStreams[ch][0].loop_start),
                static_cast<unsigned>(g_BgmStreams[ch][0].loop_end));
#else
  (void)ok1;
#endif
  return ok0 ? 0 : -1;
}

extern "C" void CL_CDECL CL_Bgm_FadeAllThunk(int32_t master_vol, int32_t fade_frames);

// 0x00406280 FUN_00406280 (CL_Bgm_PlayTrackWithVol)
// Ghidra: analysis/decompiled_core/functions/0x406280.c
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_Bgm_PlayTrackWithVol(int32_t track_id, int32_t vol) {
  if (CL_GLOBAL_VAR(uint8_t, g_SoundEnabled, 0x00670971) != 0U) {
    const int32_t r = CL_Bgm_PlayTrack(track_id);
    if (r != 0) return r;
    CL_Bgm_SetMasterVol(vol);
  }
  return 0;
}

// 0x004069c0 FUN_004069c0 (CL_Bgm_IsStreamPlayingRaw)
// Ghidra: analysis/decompiled_core/functions/0x4069c0.c
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_Bgm_IsStreamPlayingRaw(void) {
  if (CL_GLOBAL_VAR(uint8_t, g_SoundEnabled, 0x00670971) != 0U) {
    const int32_t ch = active_bgm_ch();
    if (!g_BgmStreams[ch][0].active) return -1; // 0x4069d5: test %ecx,%ecx; jne 0x4069dd
  }
  return 0;
}

// 0x004818d0 FUN_004818d0 (CL_Bgm_PlayTrackWrap)
// Ghidra: analysis/decompiled_mid/functions/0x4818d0.c
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_Bgm_PlayTrackWrap(uint32_t track_id) {
  if (track_id < 0x10000U) {
    CL_Bgm_PlayTrack(static_cast<int32_t>(track_id));
    return 0;
  }
  return -2;
}

// 0x004818f0 FUN_004818f0 (CL_Bgm_PlayTrackWithVolWrap)
// Ghidra: analysis/decompiled_mid/functions/0x4818f0.c
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Bgm_PlayTrackWithVolWrap(int32_t track_id, int32_t vol) {
  CL_Bgm_PlayTrackWithVol(track_id, vol);
}

// 0x00481950 FUN_00481950 (CL_Bgm_ResumeAllWrap)
// Ghidra: analysis/decompiled_mid/functions/0x481950.c
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Bgm_ResumeAllWrap(void) {
  CL_Bgm_ResumeAll();
}

// 0x004819a0 FUN_004819a0 (CL_Bgm_SetMasterVolWrap)
// Ghidra: analysis/decompiled_mid/functions/0x4819a0.c
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Bgm_SetMasterVolWrap(int32_t vol) {
  CL_Bgm_SetMasterVol(vol);
}

// 0x004819b0 FUN_004819b0 (CL_Bgm_SetStreamVolWrap)
// Ghidra: analysis/decompiled_mid/functions/0x4819b0.c
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Bgm_SetStreamVolWrap(int32_t idx, int32_t vol) {
  CL_Bgm_SetStreamVol(idx, vol);
}

// 0x004819f0 FUN_004819f0 (CL_Bgm_PauseAllWrap)
// Ghidra: analysis/decompiled_mid/functions/0x4819f0.c
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_Bgm_PauseAllWrap(int32_t pause) {
  CL_Bgm_PauseAll(pause);
  return 0;
}

// 0x00481a00 FUN_00481a00 (CL_Bgm_EnqueueFadeCmd)
// Ghidra: analysis/decompiled_mid/functions/0x481a00.c
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_Bgm_EnqueueFadeCmd(int32_t flag, int32_t frames) {
  int32_t* q = reinterpret_cast<int32_t*>(CL_GLOBAL_PTR(uint8_t, g_SoundFadeCmdQueue_00682c30, 0x00682c30));
  int32_t& wr = CL_GLOBAL_VAR(int32_t, g_SoundFadeCmdWriteIdx_0068344c, 0x0068344c);
  if (q[wr * 2] >= 0) return -1;
  q[wr * 2] = static_cast<int32_t>(
      ((static_cast<uint32_t>(frames + 0x3f) >> 6U) & 0xffffU) |
      0x74000000U | (static_cast<uint32_t>(flag != 0) << 16U));
  wr = (wr + 1) & 0x7f;
  return 0;
}

// 0x00481b10 FUN_00481b10 (CL_Bgm_QueryStatus)
// Ghidra: analysis/decompiled_mid/functions/0x481b10.c
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_Bgm_QueryStatus(int32_t kind) {
  if (kind == 2) {
    return CL_Bgm_IsStreamPlayingRaw();
  }
  return 1;
}

// 0x00481bc0 FUN_00481bc0 (CL_Bgm_PlayStageAmbientSe)
// Ghidra: analysis/decompiled_mid/functions/0x481bc0.c
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Bgm_PlayStageAmbientSe(uint32_t stage_id) {
  static const uint8_t kStageAmbTable[40] = {
    '0','1','1','1','1','1','1','1','1','1','1','1','1','2','2','3','3','3','4','4',
    '4','4','1','1','1','1','1','1','1','1','5','1','1','1','5','5','5','6','6','6'
  };
  if (stage_id > 0x27U) stage_id = 0U;
  CL_Sound_PlaySe(static_cast<int32_t>((kStageAmbTable[stage_id] & 0x7fU) << 8U), -1, -1, -1);
}

// ---------------------------------------------------------------------------
// 0x00481910 FUN_00481910 (CL_Bgm_PlayWithFade)
// @verified: emu_ab, host_test
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" int32_t CL_CDECL CL_Bgm_PlayWithFade(int32_t track_id, int32_t fade_frames) {
  if (static_cast<int16_t>(fade_frames) == 0) {
    return CL_Bgm_PlayTrackWrap(static_cast<uint32_t>(track_id));
  }
  CL_Bgm_PlayTrackWithVolWrap(track_id, 0);
  CL_Bgm_FadeAllThunk(0x7f, fade_frames);
  return 0;
}

// ---------------------------------------------------------------------------
// 0x004824c0 FUN_004824c0 (CL_Bgm_PrepareStage)
// @verified: emu_ab, host_test
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" int32_t CL_CDECL CL_Bgm_PrepareStage(int32_t stage_id, int32_t flag) {
  CL_GLOBAL_VAR(int32_t, g_BgmStageId, 0x00683bc4) = stage_id;
  if (stage_id < 0 || stage_id >= 40) return 0;
  const int32_t track_id = static_cast<int32_t>(kStageBgmDescs[stage_id].track_id);
  const uint32_t mode = CL_Bgm_StageHasAltTrack(static_cast<uint32_t>(stage_id), flag);
  if (mode == 1U) {
    if (CL_Bgm_QueryStatus(2) >= 0) {
      CL_Bgm_Stop();
    }
    CL_Bgm_PlayTrackWrap(static_cast<uint32_t>(track_id));
    return 1;
  }
  if (mode != 2U) {
    if (CL_Bgm_QueryStatus(2) < 0) {
      CL_Bgm_PlayTrackWrap(static_cast<uint32_t>(track_id));
      return 1;
    }
    return 0;
  }
  if (CL_Bgm_QueryStatus(2) >= 0) {
    CL_Bgm_Stop();
  }
  const int32_t q = CL_Bgm_QueryStatus(0x0e);
  CL_Bgm_EnqueueFadeCmd(1, q / 2);
  CL_Bgm_PauseAllWrap(1);
  CL_Bgm_PlayTrackWrap(0x27U);
  CL_Bgm_ResumeAllWrap();
  CL_Bgm_PauseAllWrap(0);
  CL_Bgm_PlayTrackWrap(static_cast<uint32_t>(track_id));
  return 1;
}

// ---------------------------------------------------------------------------
// 0x004825e0 FUN_004825e0 (CL_Bgm_StartStage)
// @verified: emu_ab, host_test
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" int32_t CL_CDECL CL_Bgm_StartStage(int32_t stage_id, int32_t flag) {
  if (stage_id < 0 || stage_id >= 40) return 0;
  const int32_t vol1 = static_cast<int32_t>(kStageBgmDescs[stage_id].vol1);
  int32_t ret = 0;
  if (CL_Bgm_StageHasAltTrack(static_cast<uint32_t>(stage_id), flag) == 0U &&
      CL_Bgm_QueryStatus(2) != 0) {
    CL_GLOBAL_VAR(int32_t, g_BgmBattleFlag, 0x00683bc8) = 0;
    if (CL_GLOBAL_VAR(int32_t, g_BgmBattleState, 0x00683bc0) < 0) {
      CL_GLOBAL_VAR(int32_t, g_BgmBattleState, 0x00683bc0) = 0;
      CL_Bgm_PlayStageAmbientSe(static_cast<uint32_t>(stage_id));
      return 0;
    }
  } else {
    CL_GLOBAL_VAR(int32_t, g_BgmBattleState, 0x00683bc0) = 0;
    CL_Bgm_SetStreamVolWrap(0, vol1);
    ret = 1;
    CL_Bgm_SetStreamVolWrap(1, vol1);
    CL_Bgm_SetStreamVolWrap(2, 0);
    CL_Bgm_SetStreamVolWrap(3, 0);
    CL_Bgm_SetMasterVolWrap(0xff);
    CL_Bgm_ResumeAllWrap();
    CL_GLOBAL_VAR(int32_t, g_BgmBattleFlag, 0x00683bc8) = 1;
  }
  CL_Bgm_PlayStageAmbientSe(static_cast<uint32_t>(stage_id));
  return ret;
}

// ---------------------------------------------------------------------------
// 0x004826a0 FUN_004826a0 (CL_Bgm_SwitchCalmBattle)
// Ghidra: analysis/decompiled_mid/functions/0x4826a0.c
// @verified: emu_ab, host_test
// @vita: yes
// ---------------------------------------------------------------------------
extern "C" void CL_CDECL CL_Bgm_SwitchCalmBattle(int32_t dir) {
  if (dir > 0) {
    CL_Bgm_PauseAllWrap(0);
    CL_Bgm_ResumeAllWrap();
    CL_Bgm_PauseAllWrap(1);
    return;
  }
  if (dir <= 0) {
    CL_Bgm_PauseAllWrap(1);
    CL_Bgm_Stop();
    CL_Bgm_PauseAllWrap(0);
  }
}

// 0x00481980 FUN_00481980 (CL_Bgm_FadeAllThunk)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Bgm_FadeAllThunk(int32_t master_vol, int32_t fade_frames) {
  CL_Bgm_FadeAll(master_vol, fade_frames);
}

// 0x00481950 FUN_00481950 (CL_Bgm_ResumeAllThunk)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Bgm_ResumeAllThunk(void) {
  CL_Bgm_ResumeAll();
}

// 0x00481960 FUN_00481960 (CL_Bgm_FadeOutThunk)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Bgm_FadeOutThunk(int32_t fade_frames) {
  CL_Bgm_FadeOut(fade_frames);
}

// 0x004819b0 FUN_004819b0 (CL_Bgm_SetStreamVolThunk)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Bgm_SetStreamVolThunk(int32_t stream_idx, int32_t vol) {
  CL_Bgm_SetStreamVol(stream_idx, vol);
}

// 0x004829b0 FUN_004829b0 (CL_Bgm_FadeOut60)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Bgm_FadeOut60(void) {
  CL_Bgm_FadeOutThunk(0x3c);
}

// 0x004069c0 FUN_004069c0 (CL_Sound_CheckStreamPlaying)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_Sound_CheckStreamPlaying(void) {
  if (CL_GLOBAL_VAR(uint8_t, g_SoundEnabled, 0x00670971) != 0U) {
    const int32_t ch = CL_GLOBAL_VAR(int32_t, g_SoundActiveCh, 0x00670978);
    if (ch < 0 || ch >= 2 || !g_BgmStreams[ch][0].active) { // 0x4069d5: test %ecx,%ecx; jne 0x4069dd
      return -1;
    }
  }
  return 0;
}

// 0x00481b10 FUN_00481b10 (CL_Sound_CheckStream2Status)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_Sound_CheckStream2Status(int32_t mode) {
  if (mode == 2) {
    return CL_Sound_CheckStreamPlaying();
  }
  return 1;
}

// 0x004829c0 FUN_004829c0 (CL_Sound_CheckChannelNeg1)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_Sound_CheckChannelNeg1(void) {
  int32_t r = CL_Sound_CheckStream2Status(static_cast<int32_t>(0x80000001U));
  if (r < 0) r = 1;
  return r;
}

// 0x004829e0 FUN_004829e0 (CL_Sound_CheckChannel2)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_Sound_CheckChannel2(void) {
  int32_t r = CL_Sound_CheckStream2Status(2);
  if (r < 0) r = 1;
  return r;
}

// 0x00481bc0 FUN_00481bc0 (CL_Sound_PlayStageSe)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Sound_PlayStageSe(uint32_t stage_id) {
  static const char kStageSeIdx_005cea6c[] = "0111111111111223334444111111115111555666";
  if (stage_id > 0x27U) stage_id = 0U;
  const uint32_t se_id = (static_cast<uint32_t>(static_cast<uint8_t>(kStageSeIdx_005cea6c[stage_id])) & 0x7fU) << 8U;
  CL_Sound_PlaySe(se_id, -1, -1, -1);
}

// 0x004818d0 FUN_004818d0 (CL_Bgm_PlayTrackThunk)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_Bgm_PlayTrackThunk(uint32_t track_id) {
  if (track_id < 0x10000U) {
    CL_Bgm_PlayTrack(static_cast<int32_t>(track_id));
    return 0;
  }
  return -2;
}

// 0x00481970 FUN_00481970 (CL_Bgm_StopThunk)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Bgm_StopThunk(void) {
  CL_Bgm_Stop();
}

// 0x00482a90 FUN_00482a90 (CL_Sound_IsChannelIdleOrLow)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t CL_CDECL CL_Sound_IsChannelIdleOrLow(void) {
  const int32_t r = CL_Sound_CheckStream2Status(static_cast<int32_t>(0x80000001U));
  if (r < 0) return 1U;
  return (r < 2) ? 1U : 0U;
}

// 0x004828c0 FUN_004828c0 (CL_Bgm_PlayStageTrack)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Bgm_PlayStageTrack(int32_t stage_idx) {
  static const uint8_t kStageTrackTbl_005d3054[32] = {
    0xff, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10,
    0x10, 0x11, 0x11, 0x11, 0x12, 0x12, 0x12, 0x25,
    0x14, 0x1c, 0x15, 0x1d, 0x16, 0x1e, 0x17, 0x1f,
    0x18, 0x20, 0x19, 0x21, 0x1a, 0x22, 0x1b, 0x23
  };
  CL_Bgm_StopThunk();
  if (stage_idx < 0 || stage_idx >= 32) return;
  const uint8_t trk = kStageTrackTbl_005d3054[stage_idx];
  if (trk != 0xffU) {
    CL_Bgm_PlayTrackThunk(static_cast<uint32_t>(trk));
  }
}

// 0x004828e0 FUN_004828e0 (CL_Bgm_SelectCalmOrBattleStreams)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Bgm_SelectCalmOrBattleStreams(int32_t mode) {
  int32_t v3 = 0;
  if (mode == 0) {
    CL_Bgm_SetStreamVolThunk(0, 0x7f);
    CL_Bgm_SetStreamVolThunk(1, 0x7f);
    CL_Bgm_SetStreamVolThunk(2, 0);
    v3 = 0;
  } else {
    CL_Bgm_SetStreamVolThunk(0, 0);
    CL_Bgm_SetStreamVolThunk(1, 0);
    CL_Bgm_SetStreamVolThunk(2, 0x7f);
    v3 = 0x7f;
  }
  CL_Bgm_SetStreamVolThunk(3, v3);
  CL_Bgm_ResumeAllThunk();
}

// 0x004817b0 FUN_004817b0 (CL_Sound_EnterPauseAudio)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Sound_EnterPauseAudio(int32_t paused) {
  if (paused == 1) {
    CL_Bgm_FadeAllThunk(0, 0x78);
    CL_Sound_PlaySe(0x3800U, -1, -1, -1);
    return;
  }
  if (paused == 0) {
    CL_Bgm_FadeAllThunk(0x7f, 0x1e);
    const uint32_t stage_id = CL_GLOBAL_PTR(uint32_t, g_MissionConfigWork, 0x00ad9b30)[4];
    CL_Sound_PlayStageSe(stage_id & 0xffU);
  }
}

// 0x004819a0 FUN_004819a0 (CL_Bgm_SetMasterVolThunk)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Bgm_SetMasterVolThunk(int32_t vol) {
  CL_Bgm_SetMasterVol(vol);
}

// 0x004819f0 FUN_004819f0 (CL_Bgm_PauseAllThunk)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_Bgm_PauseAllThunk(int32_t pause) {
  CL_Bgm_PauseAll(pause);
  return 0;
}

// 0x004819d0 FUN_004819d0 (CL_Bgm_FadeStreamVolThunk)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Bgm_FadeStreamVolThunk(int32_t stream_idx, int32_t vol, int32_t fade_frames) {
  CL_Bgm_FadeStreamVol(stream_idx, vol, fade_frames);
}

// 0x00481a80 FUN_00481a80 (CL_Sound_EnqueueFadePresetCmd)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_Sound_EnqueueFadePresetCmd(uint8_t preset) {
  int32_t idx = CL_GLOBAL_VAR(int32_t, g_SoundFadeCmdWriteIdx_0068344c, 0x0068344c);
  uint8_t* q = CL_GLOBAL_PTR(uint8_t, g_SoundFadeCmdQueue_00682c30, 0x00682c30);
  int32_t cur = 0;
  std::memcpy(&cur, q + static_cast<size_t>(idx) * 8U, 4U);
  if (cur >= 0) {
    return -1;
  }
  const uint32_t cmd = ((0x4aU << 8U) | static_cast<uint32_t>(preset)) << 16U;
  std::memcpy(q + static_cast<size_t>(idx) * 8U, &cmd, 4U);
  idx = (idx + 1) & static_cast<int32_t>(0x8000007fU);
  if (idx < 0) {
    idx = ((idx - 1) | static_cast<int32_t>(0xffffff80U)) + 1;
  }
  CL_GLOBAL_VAR(int32_t, g_SoundFadeCmdWriteIdx_0068344c, 0x0068344c) = idx;
  return 0;
}

// 0x00480d60 FUN_00480d60 (CL_Sound_ResetAllChannelFadePresets)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Sound_ResetAllChannelFadePresets(void) {
  for (uint8_t ch = 1U; ch < 4U; ++ch) {
    CL_Sound_EnqueueFadePresetCmd(ch);
  }
  for (uint8_t ch = 5U; ch < 0x0fU; ++ch) {
    CL_Sound_EnqueueFadePresetCmd(ch);
  }
}

// 0x00482940 FUN_00482940 (CL_Bgm_SetupFourStreamMode)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Bgm_SetupFourStreamMode(int32_t track_id) {
  CL_Sound_ResetAllChannelFadePresets();
  if (CL_Sound_CheckStream2Status(2) < 0) {
    CL_Bgm_PlayStageTrack(track_id);
    CL_Bgm_SelectCalmOrBattleStreams(1);
    return;
  }
  CL_Bgm_FadeStreamVolThunk(0, 0, 0x1e0);
  CL_Bgm_FadeStreamVolThunk(1, 0, 0x1e0);
  CL_Bgm_FadeStreamVolThunk(2, 0x7f, 0x1e0);
  CL_Bgm_FadeStreamVolThunk(3, 0x7f, 0x1e0);
}

// 0x00481960 FUN_00481960 (CL_Bgm_FadeOutWrap)
// Ghidra: analysis/decompiled_mid/functions/0x481960.c
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Bgm_FadeOutWrap(int32_t fade_frames) {
  CL_Bgm_FadeOut(fade_frames);
}

// 0x004066d0 FUN_004066d0 (CL_Bgm_SetStreamVolPair)
// @verified: emu_ab
// @vita: yes
extern "C" int32_t CL_CDECL CL_Bgm_SetStreamVolPair(uint32_t vol_raw) {
  if (CL_GLOBAL_VAR(uint8_t, g_SoundEnabled, 0x00670971) != 0U) {
    (void)CL_IKSound_GetInstance();
    const uint32_t scaled = (vol_raw & 0xffffU) >> 6U;
    // cfg[0x1f] == 0 (MIN) passes vol_raw = 0x80 -> scaled = 2; treat <= 2 as true mute (0.0f).
    const float g = (scaled <= 2U) ? 0.0f : CL_Sound_VolToFloat(static_cast<int32_t>(scaled));
    bgm_lock();
    g_BgmOptGain = g;
    bgm_unlock();
  }
  return 0;
}

extern "C" float CL_CDECL CL_Sound_GetBgmOptGainForTest(void) {
  return g_BgmOptGain;
}

extern "C" float CL_CDECL CL_Sound_GetSeOptGainForTest(void) {
  return g_SeOptGain;
}

// 0x004818c0 FUN_004818c0 (CL_Bgm_SetStreamVolPairThunk)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Bgm_SetStreamVolPairThunk(uint32_t vol_raw) {
  CL_Bgm_SetStreamVolPair(vol_raw);
}

// 0x00480d50 FUN_00480d50 (CL_Bgm_RestoreMasterVol)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Bgm_RestoreMasterVol(void) {
  const uint32_t v = CL_GLOBAL_VAR(uint32_t, g_BgmSavedVol_005ce8bc, 0x005ce8bc);
  CL_Bgm_SetStreamVolPairThunk(v);
}

// 0x00482a00 FUN_00482a00 (CL_Bgm_PlayPlotTrack)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Bgm_PlayPlotTrack(int32_t plot_id, int32_t lang) {
  static const uint8_t kPlotBgmTracks[16] = {
    20U, 28U, 21U, 29U, 22U, 30U, 23U, 31U,
    24U, 32U, 25U, 33U, 26U, 34U, 27U, 35U
  };
  CL_Bgm_Stop();
  const uint8_t trk = kPlotBgmTracks[plot_id * 2 + lang];
  if (trk != 0xffU) {
    CL_Bgm_PlayTrackWrap(static_cast<int32_t>(trk));
  }
}

// 0x00482a30 FUN_00482a30 (CL_Bgm_StartPlotTrack)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Bgm_StartPlotTrack(void) {
  CL_Bgm_SetStreamVolPairThunk(0x4000U);
  CL_Bgm_ResumeAll();
}

// 0x00482a70 FUN_00482a70 (CL_Bgm_PlayNameCardTrack)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Bgm_PlayNameCardTrack(void) {
  CL_Bgm_Stop();
  CL_Bgm_PlayTrackWrap(0x26);
}

// 0x00482a50 FUN_00482a50 (CL_Sound_MuteSlot120)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Sound_MuteSlot120(void) {
  CL_Bgm_FadeOutWrap(0x78);
}

// 0x00482a60 FUN_00482a60 (CL_Sound_IsBgmReady)
// @verified: emu_ab
// @vita: yes
extern "C" uint8_t CL_CDECL CL_Sound_IsBgmReady(void) {
  return (CL_Sound_CheckStreamPlaying() >= 0) ? 1U : 0U;
}

// helper: unit-test soundbank/SE telemetry accessor
extern "C" void CL_CDECL CL_Sound_TestGetStats(
    uint32_t* out_loaded_banks, uint32_t* out_play_count,
    int32_t* out_last_se_id, int32_t* out_last_wave_samples) {
  uint32_t cnt = 0U;
  for (uint32_t i = 0U; i < kNumSoundGroups; ++i) {
    if (g_LoadedBanks[i].loaded) ++cnt;
  }
  if (out_loaded_banks) *out_loaded_banks = cnt;
  if (out_play_count)   *out_play_count   = g_TestPlayCount;
  if (out_last_se_id)   *out_last_se_id   = g_TestLastSeId;
  if (out_last_wave_samples) *out_last_wave_samples = g_TestLastWaveSamples;
}

// helper: unit-test BGM PCM mixer helper
extern "C" void CL_CDECL CL_Bgm_TestMixSamples(
    int32_t* out_active0, int32_t* out_active1,
    int32_t* out_sample_rate, uint32_t* out_loop_start,
    uint32_t* out_loop_end, uint32_t* out_sample_pos) {
  int16_t tmp[1024 * 2]{};
  mix_bgm_streams(tmp, 1024);
  if (out_active0) *out_active0 = g_BgmStreams[0][0].active ? 1 : 0;
  if (out_active1) *out_active1 = g_BgmStreams[0][1].active ? 1 : 0;
  if (out_sample_rate) *out_sample_rate = g_BgmStreams[0][0].sample_rate;
  if (out_loop_start)  *out_loop_start  = g_BgmStreams[0][0].loop_start;
  if (out_loop_end)    *out_loop_end    = g_BgmStreams[0][0].loop_end;
  if (out_sample_pos)  *out_sample_pos  = static_cast<uint32_t>(g_BgmStreams[0][0].sample_pos);
}

// helper: unit-test stream gain getter
extern "C" float CL_CDECL CL_Bgm_TestGetGain(int32_t slot) {
  return (slot >= 0 && slot < 2) ? g_BgmStreams[0][slot].cur_gain : 0.0f;
}

// 0x00406d00 FUN_00406d00 (CL_Sound_SetAllSeVol00406d00)
// @verified: emu_ab
// @vita: yes
extern "C" uint32_t CL_CDECL CL_Sound_SetAllSeVol00406d00(uint32_t vol_raw) {
  if (CL_GLOBAL_VAR(uint8_t, g_SoundEnabled, 0x00670971) != 0U) {
    const int32_t clamped = static_cast<int32_t>(vol_raw & 0xffffU);
    CL_GLOBAL_VAR(int32_t, g_SoundInitStage, 0x005b0f1c) = clamped;
    const int32_t scaled = clamped * 0x100;
    // cfg[0x1e] == 0 (MIN) passes vol_raw = 2; treat <= 2 as true mute (0.0f).
    const float master_vf = (clamped <= 2) ? 0.0f : CL_Sound_VolToFloat(scaled >> 8);
    g_SeOptGain = master_vf;
#if defined(CL_VITA)
    cl_vita::audio_set_se_master_gain(master_vf);
#endif
    for (int32_t i = 0; i < 0x34; ++i) {
      void* iks = CL_IKSound_GetInstance();
      const float vf = CL_Sound_VolToFloat(scaled >> 8);
      (void)vf;
      (void)iks;
#if defined(CL_WIN32_HOOK)
      using PFN_GetCh = void*(CL_THISCALL*)(void*, int32_t);
      using PFN_GetVol = void*(CL_THISCALL*)(void*);
      using PFN_SetVol = void(CL_THISCALL*)(void*, float);
      using PFN_Rel = void(CL_THISCALL*)(void*);
      void** vt = *reinterpret_cast<void***>(iks);
      void* ch = reinterpret_cast<PFN_GetCh>(vt[0x50 / 4])(iks, i + 2);
      if (ch == nullptr) { // 0x406d4b: test %esi,%esi; je 0x406d85
        return 0xffffffffU;
      }
      void** ch_vt = *reinterpret_cast<void***>(ch);
      void* vobj = reinterpret_cast<PFN_GetVol>(ch_vt[0x28 / 4])(ch);
      void** v_vt = *reinterpret_cast<void***>(vobj);
      reinterpret_cast<PFN_SetVol>(v_vt[0x18 / 4])(vobj, vf);
      reinterpret_cast<PFN_Rel>(ch_vt[0x2c / 4])(ch);
#endif
    }
  }
  return 0U;
}

// 0x00481890 FUN_00481890 (CL_Sound_SetMasterSeVol00481890)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Sound_SetMasterSeVol00481890(uint32_t vol_raw) {
  CL_Sound_SetAllSeVol00406d00(vol_raw);
}

// 0x00480b30 FUN_00480b30 (CL_Sound_ApplyOptVolumes00480b30)
// @verified: emu_ab
// @vita: yes
extern "C" void CL_CDECL CL_Sound_ApplyOptVolumes00480b30(int32_t se_opt, int32_t bgm_opt) {
  extern void CL_CDECL CL_Unk004818a0(uint8_t group, uint16_t vol);
  int32_t se_vol = se_opt * 2 + 2;
  if (se_vol < 0x101) {
    if (se_vol < 1) {
      se_vol = 1;
    }
  } else {
    se_vol = 0x100;
  }
  CL_Sound_SetMasterSeVol00481890(static_cast<uint32_t>(se_vol));
  const uint32_t duck = CL_GLOBAL_VAR(uint32_t, g_Unk0068242c, 0x0068242c);
  if ((duck & 1U) != 0U) {
    for (int32_t i = 1; i < 4; ++i) {
      CL_Unk004818a0(static_cast<uint8_t>(i), 0U);
    }
    for (int32_t i = 5; i < 0xf; ++i) {
      CL_Unk004818a0(static_cast<uint8_t>(i), 0U);
    }
  }
  int32_t bgm_vol = (bgm_opt + 1) * 0x80;
  if (bgm_vol < 0x4001) {
    if (bgm_vol < 1) {
      bgm_vol = 1;
    }
  } else {
    bgm_vol = 0x4000;
  }
  if (duck == 0U || (duck & 2U) != 0U) {
    CL_Bgm_SetStreamVolPairThunk(static_cast<uint32_t>(bgm_vol));
  }
  CL_GLOBAL_VAR(uint32_t, g_SeSavedVol_005ce8b8, 0x005ce8b8) = static_cast<uint32_t>(se_vol);
  CL_GLOBAL_VAR(uint32_t, g_BgmSavedVol_005ce8bc, 0x005ce8bc) = static_cast<uint32_t>(bgm_vol);
}

} // namespace cl_decomp
