#pragma once

#include "cl_globals.h"
#include "vita_pad_map.h"
#include <stdint.h>
#include <stdio.h>
#include <string.h>

namespace cl_decomp {

static constexpr int kTrainerTabCount = 6;

enum CLTrainerTab {
  kTrainerTabMain  = 0,
  kTrainerTabExp   = 1,
  kTrainerTabSieg1 = 2,
  kTrainerTabSieg2 = 3,
  kTrainerTabArcia = 4,
  kTrainerTabQa    = 5,
};

struct CLTrainerByteItem {
  const char* name;
  uint32_t va;
};

struct CLTrainerExpItem {
  const char* name;
  uint32_t va;
};

struct CLTrainerState {
  bool enabled = false;          // Strictly OFF by default when booting the game
  bool menu_open = false;
  bool freeze_health = false;
  bool freeze_soul = false;
  bool one_hit_kill = false;
  bool suppress_game_pad = false;
  int tab = 0;
  int cursor = 0;
  uint32_t prev_btns = 0U;
  uint32_t repeat_btn = 0U;
  uint32_t repeat_frames = 0U;
  uint32_t last_input_frame = 0xffffffffU;
  uint32_t frame_counter = 0U;
  char toast_msg[64] = {};
  uint32_t toast_frames = 0U;
};

inline CLTrainerState& cl_trainer_state() {
  static CLTrainerState s{};
  return s;
}

inline void cl_trainer_reset_default() {
  CLTrainerState& s = cl_trainer_state();
  s = CLTrainerState{};
  cl_globals::g_TrainerOneHitKill = 0U;
}

inline void cl_trainer_open_from_menu() {
  CLTrainerState& s = cl_trainer_state();
  s.menu_open = true;
  s.suppress_game_pad = true;
  s.repeat_btn = 0U;
  s.repeat_frames = 0U;
  // Mark Cross as already held so the Cross press that selected TRAINER in
  // Pause/Option menu cannot immediately toggle TRAINER MODE on the next frame.
  s.prev_btns |= kVitaBtnCross;
}

// Verified ChaosLegion.exe (Dark_XIII trainer) targets relative to g_MissionConfigWork (0x00ad9b30)
// and g_Player0Buf (0x00ad9f28).
static constexpr uint32_t kTrainerMcBaseVa        = 0x00ad9b30U;
static constexpr uint32_t kTrainerPlayer0BaseVa   = 0x00ad9f28U;
static constexpr uint32_t kTrainerCurHpVa         = 0x00adbd34U; // g_Player0Buf + 0x1e0c (int16)
static constexpr uint32_t kTrainerSpCurVa         = 0x00ad9b44U; // mc + 0x14 (int16)
static constexpr uint32_t kTrainerSpMaxVa         = 0x00ad9b46U; // mc + 0x16 (int16)
static constexpr uint32_t kTrainerOwnedLegionsVa  = 0x00ad9b35U; // mc + 0x05 (uint8 bitmask)
static constexpr uint32_t kTrainerCrest1Va        = 0x00ad9b36U; // mc + 0x06 (uint8)
static constexpr uint32_t kTrainerCrest2Va        = 0x00ad9b37U; // mc + 0x07 (uint8)
static constexpr uint32_t kTrainerMaxHpBaseVa     = 0x00ad9b8aU; // mc + 0x5a + char_idx * 0x18 (int16)

static constexpr uint32_t kTrainerMaxExpVal       = 9999999U;
static constexpr uint8_t  kTrainerMaxItemCount    = 99U;
static constexpr uint32_t kTrainerThanatosChipVa  = 0x00ad9c23U;
static constexpr uint8_t  kTrainerMaxThanatosChip = 9U;
static constexpr uint8_t  kTrainerOwnedLegionsMask = 0xf7U; // bits 0,1,2,4,5,6,7 (no bit 3)
static constexpr uint32_t kTrainerStageReplayVa    = 0x00ad9c3fU; // mc + 0x10f (cleared campaign flag)
static constexpr uint8_t  kTrainerMaxStageUnlock   = 0x0eU;       // Stage 14 (Final Stage)

static constexpr uint8_t kTrainerLegionIds[7] = {
  0U, 1U, 2U, 4U, 5U, 6U, 7U
};

static constexpr const char* kTrainerLegionNames[7] = {
  "GUILT", "HATRED", "MALICE", "ARROGANCE", "FLAWED", "BLASPHEMY", "THANATOS"
};

static constexpr CLTrainerExpItem kTrainerExpItems[7] = {
  { "GUILT / SWORD",       0x00ad9b68U },
  { "HATRED / POWER",      0x00ad9b6cU },
  { "MALICE / ARROW",      0x00ad9b70U },
  { "ARROGANCE / SHIELD",  0x00ad9b78U },
  { "FLAWED / CLAW",       0x00ad9b7cU },
  { "BLASPHEMY / BOMB",    0x00ad9b80U },
  { "THANATOS / ULTIMATE", 0x00ad9b84U },
};

static constexpr CLTrainerByteItem kTrainerSieg1Items[9] = {
  { "LIFE REC <S>", 0x00ad9c13U },
  { "LIFE REC <L>", 0x00ad9c19U },
  { "SOUL REC <S>", 0x00ad9c14U },
  { "SOUL REC <L>", 0x00ad9c1aU },
  { "LIFE MAX <S>", 0x00ad9c15U },
  { "LIFE MAX <L>", 0x00ad9c25U },
  { "SOUL MAX <S>", 0x00ad9c16U },
  { "SOUL MAX <L>", 0x00ad9c26U },
  { "ATTACK <S>",   0x00ad9c17U },
};

static constexpr CLTrainerByteItem kTrainerSieg2Items[9] = {
  { "ATTACK <L>",    0x00ad9c27U },
  { "DEFENSE <S>",   0x00ad9c28U },
  { "DEFENSE <L>",   0x00ad9c29U },
  { "EXP GEM <S>",   0x00ad9c11U },
  { "EXP GEM <M>",   0x00ad9c12U },
  { "EXP GEM <L>",   0x00ad9c18U },
  { "EXP GEM <XL>",  0x00ad9c1bU },
  { "THANATOS CHIP", 0x00ad9c23U },
  { "SPIRITUAL GEM", 0x00ad9c2bU },
};

static constexpr CLTrainerByteItem kTrainerArciaItems[2] = {
  { "LIFE REC <L> ARCIA",  0x00ad9c39U },
  { "ENERGY BULLET <L>",   0x00ad9c3aU },
};

inline uint8_t* cl_trainer_mc_ptr() {
  return reinterpret_cast<uint8_t*>(cl_globals::g_MissionConfigWork);
}

inline uint8_t* cl_trainer_p0_ptr() {
  return reinterpret_cast<uint8_t*>(cl_globals::g_Player0Buf);
}

inline uint8_t* cl_trainer_mc_byte(uint32_t va) {
  if (va < kTrainerMcBaseVa || va >= kTrainerMcBaseVa + sizeof(cl_globals::g_MissionConfigWork)) {
    return nullptr;
  }
  return cl_trainer_mc_ptr() + (va - kTrainerMcBaseVa);
}

inline uint32_t cl_trainer_read_mc_u32(uint32_t va) {
  const uint8_t* p = cl_trainer_mc_byte(va);
  if (!p) return 0U;
  uint32_t v = 0U;
  memcpy(&v, p, sizeof(v));
  return v;
}

inline void cl_trainer_write_mc_u32(uint32_t va, uint32_t v) {
  uint8_t* p = cl_trainer_mc_byte(va);
  if (!p) return;
  memcpy(p, &v, sizeof(v));
}

inline int16_t cl_trainer_read_i16(const uint8_t* p) {
  int16_t v = 0;
  memcpy(&v, p, sizeof(v));
  return v;
}

inline void cl_trainer_write_i16(uint8_t* p, int16_t v) {
  memcpy(p, &v, sizeof(v));
}

inline void cl_trainer_set_toast(const char* msg, uint32_t frames = 90U) {
  CLTrainerState& s = cl_trainer_state();
  snprintf(s.toast_msg, sizeof(s.toast_msg), "%s", msg ? msg : "");
  s.toast_frames = frames;
}

inline const char* cl_trainer_legion_name(uint8_t leg_id) {
  for (int i = 0; i < 7; ++i) {
    if (kTrainerLegionIds[i] == leg_id) {
      return kTrainerLegionNames[i];
    }
  }
  return (leg_id == 0xffU) ? "NONE" : "UNKNOWN";
}

inline int cl_trainer_tab_row_count(int tab) {
  switch (tab) {
    case kTrainerTabMain:  return 7;  // row 0 + 6 main actions
    case kTrainerTabExp:   return 8;  // row 0 + 7 legion EXP entries
    case kTrainerTabSieg1: return 10; // row 0 + 9 items
    case kTrainerTabSieg2: return 10; // row 0 + 9 items
    case kTrainerTabArcia: return 3;  // row 0 + 2 items
    case kTrainerTabQa:    return 5;  // row 0 + 4 QA actions
    default:               return 1;
  }
}

inline uint8_t* cl_trainer_unlock_ptr() {
  return reinterpret_cast<uint8_t*>(cl_globals::g_StageUnlockSlot);
}

inline bool cl_trainer_are_all_stages_unlocked() {
  const uint8_t* unlock = cl_trainer_unlock_ptr();
  const uint8_t* replay = cl_trainer_mc_byte(kTrainerStageReplayVa);
  return unlock[0x31U] >= kTrainerMaxStageUnlock && replay != nullptr && *replay != 0U;
}

inline bool cl_trainer_are_extra_modes_unlocked() {
  return cl_globals::g_SaveClearNorm != 0U &&
         cl_globals::g_Slot3LoadedFlag != 0U &&
         cl_globals::g_ModeUnlockFlag != 0U &&
         cl_globals::g_SaveClearArcia != 0U;
}

inline bool cl_trainer_refill_health() {
  uint8_t* mc = cl_trainer_mc_ptr();
  uint8_t* p0 = cl_trainer_p0_ptr();
  const uint8_t char_idx = mc[0x00ad9b3eU - kTrainerMcBaseVa];
  if (char_idx >= 2U) return false;
  const int16_t max_hp = cl_trainer_read_i16(
      mc + (kTrainerMaxHpBaseVa - kTrainerMcBaseVa) + static_cast<size_t>(char_idx) * 0x18U);
  uint8_t* cur_ptr = p0 + (kTrainerCurHpVa - kTrainerPlayer0BaseVa);
  const int16_t cur_hp = cl_trainer_read_i16(cur_ptr);
  if (max_hp > 0 && cur_hp > 0 && cur_hp < max_hp) {
    cl_trainer_write_i16(cur_ptr, max_hp);
    return true;
  }
  return false;
}

inline bool cl_trainer_refill_soul() {
  uint8_t* mc = cl_trainer_mc_ptr();
  const int16_t sp_max = cl_trainer_read_i16(mc + (kTrainerSpMaxVa - kTrainerMcBaseVa));
  uint8_t* sp_ptr = mc + (kTrainerSpCurVa - kTrainerMcBaseVa);
  const int16_t sp_cur = cl_trainer_read_i16(sp_ptr);
  if (sp_max > 0 && sp_cur < sp_max) {
    cl_trainer_write_i16(sp_ptr, sp_max);
    return true;
  }
  return false;
}

inline void cl_trainer_unlock_all_legions() {
  if (!cl_trainer_state().enabled) return;
  uint8_t* owned = cl_trainer_mc_byte(kTrainerOwnedLegionsVa);
  if (owned) *owned = kTrainerOwnedLegionsMask;
}

inline void cl_trainer_grant_sieg_item(uint32_t va, uint8_t min_qty) {
  uint8_t* p = cl_trainer_mc_byte(va);
  if (!p) return;
  const uint8_t cap = (va == kTrainerThanatosChipVa) ? kTrainerMaxThanatosChip : kTrainerMaxItemCount;
  uint8_t target = (min_qty > cap) ? cap : min_qty;
  if (va >= 0x00ad9c0cU && va < 0x00ad9c4cU) {
    const uint8_t* used_p = cl_trainer_mc_byte(va + 0x40U);
    if (used_p && *used_p > target) {
      target = (*used_p > cap) ? cap : *used_p;
    }
  }
  if (*p < target) *p = target;
}

inline void cl_trainer_give_all_sieg_items(uint8_t min_qty) {
  if (!cl_trainer_state().enabled) return;
  for (size_t i = 0; i < sizeof(kTrainerSieg1Items) / sizeof(kTrainerSieg1Items[0]); ++i) {
    cl_trainer_grant_sieg_item(kTrainerSieg1Items[i].va, min_qty);
  }
  for (size_t i = 0; i < sizeof(kTrainerSieg2Items) / sizeof(kTrainerSieg2Items[0]); ++i) {
    cl_trainer_grant_sieg_item(kTrainerSieg2Items[i].va, min_qty);
  }
}

inline void cl_trainer_cycle_crest(int crest_slot, int dir) {
  if (!cl_trainer_state().enabled) return;
  uint8_t* menu_u8 = reinterpret_cast<uint8_t*>(cl_globals::g_MenuSlotData);
  const uint8_t summoned = menu_u8[0x00ad2e91U - 0x00ad2a38U];
  const uint8_t active_slot = menu_u8[0x00ad2e92U - 0x00ad2a38U];
  if (summoned != 0U && active_slot == static_cast<uint8_t>(crest_slot)) {
    cl_trainer_set_toast("RECALL LEGION FIRST", 75U);
    return;
  }
  const uint32_t va = (crest_slot == 0) ? kTrainerCrest1Va : kTrainerCrest2Va;
  uint8_t* p = cl_trainer_mc_byte(va);
  if (!p) return;
  const uint8_t* other_p = cl_trainer_mc_byte((crest_slot == 0) ? kTrainerCrest2Va : kTrainerCrest1Va);
  const uint8_t other_id = other_p ? *other_p : 0xffU;
  int found = -1;
  for (int i = 0; i < 7; ++i) {
    if (kTrainerLegionIds[i] == *p) {
      found = i;
      break;
    }
  }
  int next_idx = (found < 0) ? 0 : ((found + dir + 7) % 7);
  if (kTrainerLegionIds[next_idx] == other_id) {
    next_idx = (next_idx + ((dir < 0) ? -1 : 1) + 7) % 7;
  }
  *p = kTrainerLegionIds[next_idx];
  menu_u8[0x00ad2e9fU - 0x00ad2a38U] = 0U;
  uint8_t* owned = cl_trainer_mc_byte(kTrainerOwnedLegionsVa);
  if (owned) {
    *owned = static_cast<uint8_t>(
        (*owned | static_cast<uint8_t>(1U << (*p & 7U))) & kTrainerOwnedLegionsMask);
  }
  uint8_t* mc = cl_trainer_mc_ptr();
  const uint8_t min_slots = (crest_slot == 1) ? 2U : 1U;
  if (mc[0x0eU] == 0U && mc[0x04U] < min_slots) {
    mc[0x04U] = min_slots;
  }
}

inline void cl_trainer_adjust_exp(int idx, int64_t delta, bool set_max) {
  if (!cl_trainer_state().enabled || idx < 0 || idx >= 7) return;
  const uint32_t va = kTrainerExpItems[idx].va;
  if (set_max) {
    cl_trainer_write_mc_u32(va, kTrainerMaxExpVal);
    return;
  }
  int64_t val = static_cast<int64_t>(cl_trainer_read_mc_u32(va)) + delta;
  if (val < 0) val = 0;
  if (val > static_cast<int64_t>(kTrainerMaxExpVal)) val = static_cast<int64_t>(kTrainerMaxExpVal);
  cl_trainer_write_mc_u32(va, static_cast<uint32_t>(val));
}

inline void cl_trainer_adjust_byte_item(uint32_t va, int delta, bool set_max) {
  if (!cl_trainer_state().enabled) return;
  uint8_t* p = cl_trainer_mc_byte(va);
  if (!p) return;
  const uint8_t cap = (va == kTrainerThanatosChipVa) ? kTrainerMaxThanatosChip : kTrainerMaxItemCount;
  if (set_max) {
    *p = cap;
    return;
  }
  int floor_val = 0;
  if (va >= 0x00ad9c0cU && va < 0x00ad9c4cU) {
    const uint8_t* used_p = cl_trainer_mc_byte(va + 0x40U);
    if (used_p) {
      floor_val = (*used_p > cap) ? static_cast<int>(cap) : static_cast<int>(*used_p);
    }
  }
  int val = static_cast<int>(*p) + delta;
  if (val < floor_val) val = floor_val;
  if (val > static_cast<int>(cap)) val = static_cast<int>(cap);
  *p = static_cast<uint8_t>(val);
}

inline void cl_trainer_apply_frame() {
  const CLTrainerState& s = cl_trainer_state();
  cl_globals::g_TrainerOneHitKill = (s.enabled && s.one_hit_kill) ? 1U : 0U;
  if (!s.enabled) return;
  if (s.freeze_health) cl_trainer_refill_health();
  if (s.freeze_soul)   cl_trainer_refill_soul();
}

inline void cl_trainer_unlock_all_stages() {
  if (!cl_trainer_state().enabled) return;
  uint8_t* unlock = cl_trainer_unlock_ptr();
  unlock[0x31U] = kTrainerMaxStageUnlock;
  unlock[0x75U] = kTrainerMaxStageUnlock;
  uint8_t* replay = cl_trainer_mc_byte(kTrainerStageReplayVa);
  if (replay) *replay = 1U;
  if (cl_globals::g_SaveFilePresent < kTrainerMaxStageUnlock) {
    cl_globals::g_SaveFilePresent = kTrainerMaxStageUnlock;
  }
}

inline void cl_trainer_unlock_extra_modes() {
  if (!cl_trainer_state().enabled) return;
  cl_globals::g_SaveClearNorm = 1U;
  cl_globals::g_Slot3LoadedFlag = 1U;
  cl_globals::g_ModeUnlockFlag = 1U;
  cl_globals::g_SaveClearArcia = 1U;
}

inline void cl_trainer_apply_qa_preset() {
  CLTrainerState& s = cl_trainer_state();
  if (!s.enabled) return;
  s.freeze_health = true;
  s.freeze_soul = true;
  s.one_hit_kill = true;
  cl_trainer_unlock_all_legions();
  for (int i = 0; i < 7; ++i) {
    cl_trainer_adjust_exp(i, 0, true);
  }
  cl_trainer_unlock_all_stages();
  cl_trainer_unlock_extra_modes();
  cl_trainer_apply_frame();
}

inline uint32_t cl_trainer_norm_buttons(uint32_t raw_buttons, bool is_ext2) {
  uint32_t n = raw_buttons & (
      kVitaBtnSelect | kVitaBtnStart |
      kVitaBtnUp | kVitaBtnRight | kVitaBtnDown | kVitaBtnLeft |
      kVitaBtnTriangle | kVitaBtnCircle | kVitaBtnCross | kVitaBtnSquare);
  if (is_ext2) {
    if (raw_buttons & (kVitaBtnL1 | kVitaBtnLTrigger)) n |= kVitaBtnL1;
    if (raw_buttons & (kVitaBtnR1 | kVitaBtnRTrigger)) n |= kVitaBtnR1;
  } else {
    if (raw_buttons & kVitaBtnLTrigger) n |= kVitaBtnL1;
    if (raw_buttons & kVitaBtnRTrigger) n |= kVitaBtnR1;
  }
  return n;
}

inline bool cl_trainer_step_input(uint32_t raw_buttons, bool is_ext2, uint32_t frame_id) {
  CLTrainerState& s = cl_trainer_state();
  const uint32_t norm = cl_trainer_norm_buttons(raw_buttons, is_ext2);
  if (s.last_input_frame == frame_id) {
    return s.menu_open || s.suppress_game_pad;
  }
  s.last_input_frame = frame_id;
  if (s.toast_frames > 0U) {
    --s.toast_frames;
  }

  const uint32_t prev = s.prev_btns;
  const uint32_t trig = norm & ~prev;
  s.prev_btns = norm;

  const uint32_t kOpenCombo = kVitaBtnL1 | kVitaBtnR1 | kVitaBtnSelect;
  if ((norm & kOpenCombo) == kOpenCombo && (prev & kOpenCombo) != kOpenCombo) {
    s.menu_open = !s.menu_open;
    s.suppress_game_pad = true;
    s.repeat_btn = 0U;
    s.repeat_frames = 0U;
    return true;
  }

  if (!s.menu_open) {
    if (s.suppress_game_pad) {
      if ((norm & (kOpenCombo | kVitaBtnCircle | kVitaBtnCross)) == 0U) {
        s.suppress_game_pad = false;
        return false;
      }
      return true;
    }
    return false;
  }

  // Menu is open: capture all pad input away from the game.
  if (trig & kVitaBtnCircle) {
    s.menu_open = false;
    s.suppress_game_pad = true;
    s.repeat_btn = 0U;
    s.repeat_frames = 0U;
    return true;
  }

  if ((norm & kVitaBtnSelect) == 0U) {
    if (trig & kVitaBtnL1) {
      s.tab = (s.tab + kTrainerTabCount - 1) % kTrainerTabCount;
      s.cursor = 0;
    } else if (trig & kVitaBtnR1) {
      s.tab = (s.tab + 1) % kTrainerTabCount;
      s.cursor = 0;
    }
  }

  const uint32_t kNavMask = kVitaBtnUp | kVitaBtnDown | kVitaBtnLeft | kVitaBtnRight;
  const uint32_t dir_held = norm & kNavMask;
  uint32_t dir_act = trig & kNavMask;
  if (dir_held != 0U && (dir_held & (dir_held - 1U)) == 0U) {
    if (s.repeat_btn == dir_held) {
      ++s.repeat_frames;
      if (s.repeat_frames >= 18U && ((s.repeat_frames - 18U) % 5U) == 0U) {
        dir_act |= dir_held;
      }
    } else {
      s.repeat_btn = dir_held;
      s.repeat_frames = 0U;
    }
  } else {
    s.repeat_btn = 0U;
    s.repeat_frames = 0U;
  }

  const int rows = cl_trainer_tab_row_count(s.tab);
  if (dir_act & kVitaBtnUp) {
    s.cursor = (s.cursor + rows - 1) % rows;
  } else if (dir_act & kVitaBtnDown) {
    s.cursor = (s.cursor + 1) % rows;
  }

  const bool act_left  = (dir_act & kVitaBtnLeft) != 0U;
  const bool act_right = (dir_act & kVitaBtnRight) != 0U;
  const bool act_cross = (trig & kVitaBtnCross) != 0U;
  const bool act_tri   = (trig & kVitaBtnTriangle) != 0U;
  const bool held_sq   = (norm & kVitaBtnSquare) != 0U;

  if (s.cursor == 0) {
    if (act_cross || act_left || act_right) {
      s.enabled = !s.enabled;
      cl_trainer_apply_frame();
      if (s.enabled) {
        cl_trainer_set_toast("TRAINER MODE ENABLED", 90U);
      } else {
        cl_trainer_set_toast("TRAINER DISABLED", 90U);
      }
    }
    return true;
  }

  if (!s.enabled) {
    if (act_cross || act_left || act_right || act_tri) {
      cl_trainer_set_toast("ENABLE TRAINER MODE FIRST", 90U);
    }
    return true;
  }

  switch (s.tab) {
    case kTrainerTabMain: {
      if (s.cursor == 1 && (act_cross || act_left || act_right)) {
        s.freeze_health = !s.freeze_health;
        if (s.freeze_health) {
          cl_trainer_refill_health();
          cl_trainer_set_toast("FREEZE HEALTH: ON", 75U);
        } else {
          cl_trainer_set_toast("FREEZE HEALTH: OFF", 75U);
        }
      } else if (s.cursor == 2 && (act_cross || act_left || act_right)) {
        s.freeze_soul = !s.freeze_soul;
        if (s.freeze_soul) {
          cl_trainer_refill_soul();
          cl_trainer_set_toast("FREEZE SOUL: ON", 75U);
        } else {
          cl_trainer_set_toast("FREEZE SOUL: OFF", 75U);
        }
      } else if (s.cursor == 3 && act_cross) {
        cl_trainer_unlock_all_legions();
        cl_trainer_set_toast("ALL LEGIONS UNLOCKED", 90U);
      } else if (s.cursor == 4 && (act_cross || act_tri)) {
        const uint8_t qty = act_tri ? 9U : 1U;
        cl_trainer_give_all_sieg_items(qty);
        cl_trainer_set_toast(act_tri ? "ALL SIEG ITEMS >= 9" : "ALL SIEG ITEMS >= 1", 90U);
      } else if (s.cursor == 5 && (act_left || act_right || act_cross)) {
        const int dir = act_left ? -1 : 1;
        cl_trainer_cycle_crest(0, dir);
      } else if (s.cursor == 6 && (act_left || act_right || act_cross)) {
        const int dir = act_left ? -1 : 1;
        cl_trainer_cycle_crest(1, dir);
      }
      break;
    }
    case kTrainerTabExp: {
      const int idx = s.cursor - 1;
      if (act_tri) {
        cl_trainer_adjust_exp(idx, 0, true);
      } else if (act_cross) {
        cl_trainer_adjust_exp(idx, 100000, false);
      } else if (act_left || act_right) {
        const int64_t step = held_sq ? 100000 : 10000;
        cl_trainer_adjust_exp(idx, act_left ? -step : step, false);
      }
      break;
    }
    case kTrainerTabSieg1:
    case kTrainerTabSieg2: {
      const CLTrainerByteItem* tbl = (s.tab == kTrainerTabSieg1) ? kTrainerSieg1Items : kTrainerSieg2Items;
      const uint32_t va = tbl[s.cursor - 1].va;
      if (act_tri) {
        cl_trainer_adjust_byte_item(va, 0, true);
      } else if (act_cross) {
        cl_trainer_adjust_byte_item(va, 10, false);
      } else if (act_left || act_right) {
        const int step = held_sq ? 10 : 1;
        cl_trainer_adjust_byte_item(va, act_left ? -step : step, false);
      }
      break;
    }
    case kTrainerTabArcia: {
      const uint32_t va = kTrainerArciaItems[s.cursor - 1].va;
      if (act_tri) {
        cl_trainer_adjust_byte_item(va, 0, true);
      } else if (act_cross) {
        cl_trainer_adjust_byte_item(va, 10, false);
      } else if (act_left || act_right) {
        const int step = held_sq ? 10 : 1;
        cl_trainer_adjust_byte_item(va, act_left ? -step : step, false);
      }
      break;
    }
    case kTrainerTabQa: {
      if (s.cursor == 1 && (act_cross || act_left || act_right)) {
        s.one_hit_kill = !s.one_hit_kill;
        cl_trainer_apply_frame();
        cl_trainer_set_toast(s.one_hit_kill ? "ONE-HIT KILL: ON" : "ONE-HIT KILL: OFF", 75U);
      } else if (s.cursor == 2 && act_cross) {
        cl_trainer_unlock_all_stages();
        cl_trainer_set_toast("ALL STAGES UNLOCKED (2..14)", 90U);
      } else if (s.cursor == 3 && act_cross) {
        cl_trainer_unlock_extra_modes();
        cl_trainer_set_toast("ARCIA + HARD/SUPER UNLOCKED", 90U);
      } else if (s.cursor == 4 && act_cross) {
        cl_trainer_apply_qa_preset();
        cl_trainer_set_toast("QA PRESET APPLIED!", 90U);
      }
      break;
    }
    default:
      break;
  }

  return true;
}

} // namespace cl_decomp
