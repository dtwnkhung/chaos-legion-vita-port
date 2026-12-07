#pragma once

#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

namespace cl_decomp {

// Matches <psp2common/ctrl.h> SceCtrlButtons bit values so this pure mapper
// can be compiled and unit-tested identically on both PS Vita and host builds.
static constexpr uint32_t kVitaBtnSelect   = 0x00000001U;
static constexpr uint32_t kVitaBtnL3       = 0x00000002U;
static constexpr uint32_t kVitaBtnR3       = 0x00000004U;
static constexpr uint32_t kVitaBtnStart    = 0x00000008U;
static constexpr uint32_t kVitaBtnUp       = 0x00000010U;
static constexpr uint32_t kVitaBtnRight    = 0x00000020U;
static constexpr uint32_t kVitaBtnDown     = 0x00000040U;
static constexpr uint32_t kVitaBtnLeft     = 0x00000080U;
static constexpr uint32_t kVitaBtnLTrigger = 0x00000100U; // L2 in Ext2; physical L in standard Peek
static constexpr uint32_t kVitaBtnRTrigger = 0x00000200U; // R2 in Ext2; physical R in standard Peek
static constexpr uint32_t kVitaBtnL1       = 0x00000400U; // physical L in Ext2
static constexpr uint32_t kVitaBtnR1       = 0x00000800U; // physical R in Ext2
static constexpr uint32_t kVitaBtnTriangle = 0x00001000U;
static constexpr uint32_t kVitaBtnCircle   = 0x00002000U;
static constexpr uint32_t kVitaBtnCross    = 0x00004000U;
static constexpr uint32_t kVitaBtnSquare   = 0x00008000U;

// PS Vita rear touchpad active area is X: [0..1919], Y: [108..889].
// Restrict rear-touch L2/R2 to upper-left & upper-right safe trigger zones so
// fingers resting on the lower grip half (y > 460), outer bevels, or center gap
// never accidentally trigger Switch Crests (L2) or Force Styles (R2).
static constexpr int16_t kVitaRearYMin   = 120;
static constexpr int16_t kVitaRearYMax   = 460;
static constexpr int16_t kVitaRearL2XMin = 160;
static constexpr int16_t kVitaRearL2XMax = 780;
static constexpr int16_t kVitaRearR2XMin = 1140;
static constexpr int16_t kVitaRearR2XMax = 1760;

// PS Vita thumbstick calibration:
// - 22/127 (~17%) deadzone eliminates PCH-1000/2000 idle stick drift.
// - 120/127 full-deflection cap accommodates slightly worn sticks.
static constexpr int32_t kVitaStickDeadzone = 22;
static constexpr int32_t kVitaStickMaxInput = 120;

struct VitaRearTouchPoint {
  int16_t x;
  int16_t y;
};

struct VitaPadInput {
  uint32_t buttons;
  bool is_ext2; // true when polled via sceCtrlPeekBufferPositiveExt2
  uint8_t lx;
  uint8_t ly;
  uint8_t rx;
  uint8_t ry;
  const VitaRearTouchPoint* rear_touches;
  uint32_t rear_touch_count;
  bool menu_mode; // true when g_InputActivePort == 0 (menus/options/pause/intermission)
  uint8_t button_preset = 0U;          // g_UdConfPresetIndex: 2=GAMEPAD 1 (D-Pad move), 3=GAMEPAD 2 (D-Pad camera)
  const int32_t* pad_bindings = nullptr; // optional g_KeyBindingTableB[26] for gameplay button remapping
  bool key_config_editing = false;     // true inside OPTIONS -> CONTROL -> BUTTON TYPE custom remap mode
};

// Maps Vita left stick with radial deadzone and angle-preserving rescale into
// CL_Pad_CalcStickAngle's (0x00432590) active band (outside square ±72, so
// radius >= 106 guarantees even 45-degree diagonals clear ±72: 106*0.7071 = 74.95).
inline void vita_map_left_stick(uint8_t raw_x, uint8_t raw_y, uint8_t* out_x, uint8_t* out_y) {
  const float dx = static_cast<float>(static_cast<int32_t>(raw_x) - 128);
  const float dy = static_cast<float>(static_cast<int32_t>(raw_y) - 128);
  const float r = sqrtf(dx * dx + dy * dy);
  const float dz = static_cast<float>(kVitaStickDeadzone);
  if (r <= dz) {
    *out_x = 0x80U;
    *out_y = 0x80U;
    return;
  }
  const float span = static_cast<float>(kVitaStickMaxInput - kVitaStickDeadzone);
  float t = (r - dz) / span;
  if (t > 1.0f) t = 1.0f;
  const float out_r = 106.0f + t * (127.0f - 106.0f);
  int32_t ox = 128 + static_cast<int32_t>(lroundf((dx / r) * out_r));
  int32_t oy = 128 + static_cast<int32_t>(lroundf((dy / r) * out_r));
  if (ox < 0) ox = 0;
  else if (ox > 255) ox = 255;
  if (oy < 0) oy = 0;
  else if (oy > 255) oy = 255;
  *out_x = static_cast<uint8_t>(ox);
  *out_y = static_cast<uint8_t>(oy);
}

// Maps Vita right stick axis with per-axis deadzone and linear rescale into
// CL_Camera_UpdateFollow's (0x004e43f0) active camera range (< 0x40 or > 0xc0),
// preserving exact DualShock 2 / ChaosLegion.exe axis orientation (0=Left/Up, 255=Right/Down).
inline uint8_t vita_map_right_axis(uint8_t raw_axis) {
  const int32_t delta = static_cast<int32_t>(raw_axis) - 128;
  const int32_t abs_d = (delta < 0) ? -delta : delta;
  if (abs_d <= kVitaStickDeadzone) {
    return 0x80U;
  }
  const float span = static_cast<float>(kVitaStickMaxInput - kVitaStickDeadzone);
  float t = static_cast<float>(abs_d - kVitaStickDeadzone) / span;
  if (t > 1.0f) t = 1.0f;
  if (delta > 0) {
    const int32_t mag = 65 + static_cast<int32_t>(lroundf(t * (127.0f - 65.0f)));
    const int32_t out = 128 + mag; // 0xc1..0xff
    return static_cast<uint8_t>(out > 255 ? 255 : out);
  }
  const int32_t mag = 65 + static_cast<int32_t>(lroundf(t * (128.0f - 65.0f)));
  const int32_t out = 128 - mag; // 0x3f..0x00
  return static_cast<uint8_t>(out < 0 ? 0 : out);
}

// Evaluates rear touchpad safe zones for virtual L2 (upper-left) and R2 (upper-right).
inline void vita_eval_rear_triggers(
    const VitaRearTouchPoint* pts, uint32_t count, bool* out_l2, bool* out_r2) {
  bool l2 = false;
  bool r2 = false;
  if (pts != nullptr) {
    const uint32_t n = (count > 4U) ? 4U : count;
    for (uint32_t i = 0U; i < n; ++i) {
      const int16_t x = pts[i].x;
      const int16_t y = pts[i].y;
      if (y < kVitaRearYMin || y > kVitaRearYMax) {
        continue;
      }
      if (x >= kVitaRearL2XMin && x <= kVitaRearL2XMax) {
        l2 = true;
      } else if (x >= kVitaRearR2XMin && x <= kVitaRearR2XMax) {
        r2 = true;
      }
    }
  }
  *out_l2 = l2;
  *out_r2 = r2;
}

// Translates PS Vita controller + rear touchpad state into the exact 32-byte
// DualShock 2 packet consumed by ChaosLegion.exe (CL_Pad_VblankUpdate 0x00428660).
//
// Packet layout:
//   [0] = 0x00, [1] = 0x74 (dev_type 7 = DualShock 2 analog)
//   [2] (active-low -> high byte of btn):
//       bit0(0xfe)=SELECT, bit1(0xfd)=L3, bit2(0xfb)=R3, bit3(0xf7)=START,
//       bit4(0xef)=UP, bit5(0xdf)=RIGHT, bit6(0xbf)=DOWN, bit7(0x7f)=LEFT
//   [3] (active-low -> low byte of btn):
//       bit0(0xfe)=L2, bit1(0xfd)=R2, bit2(0xfb)=L1, bit3(0xf7)=R1,
//       bit4(0xef)=TRIANGLE, bit5(0xdf)=CIRCLE, bit6(0xbf)=CROSS, bit7(0x7f)=SQUARE
//   [4] = Right Stick X, [5] = Right Stick Y, [6] = Left Stick X, [7] = Left Stick Y
//   [8..31] = 0xff
inline void vita_build_cl_pad_packet(const VitaPadInput& in, uint8_t* out_pkt32) {
  if (!out_pkt32) {
    return;
  }

  uint8_t lx_u = 0x80U;
  uint8_t ly_u = 0x80U;
  vita_map_left_stick(in.lx, in.ly, &lx_u, &ly_u);
  const uint8_t rx_u = vita_map_right_axis(in.rx);
  const uint8_t ry_u = vita_map_right_axis(in.ry);

  memset(out_pkt32, 0xff, 32U);
  out_pkt32[0] = 0x00U;
  out_pkt32[1] = 0x74U;
  out_pkt32[2] = 0xffU;
  out_pkt32[3] = 0xffU;
  out_pkt32[4] = rx_u;
  out_pkt32[5] = ry_u;
  out_pkt32[6] = lx_u;
  out_pkt32[7] = ly_u;

  const uint32_t b = in.buttons;
  if (b & kVitaBtnSelect) out_pkt32[2] &= 0xfeU;
  if (in.is_ext2) {
    if (b & kVitaBtnL3)   out_pkt32[2] &= 0xfdU;
    if (b & kVitaBtnR3)   out_pkt32[2] &= 0xfbU;
  }
  if (b & kVitaBtnStart)  out_pkt32[2] &= 0xf7U;
  if (b & kVitaBtnUp)     out_pkt32[2] &= 0xefU;
  if (b & kVitaBtnRight)  out_pkt32[2] &= 0xdfU;
  if (b & kVitaBtnDown)   out_pkt32[2] &= 0xbfU;
  if (b & kVitaBtnLeft)   out_pkt32[2] &= 0x7fU;

  // Apply BUTTON TYPE preset D-Pad behavior during gameplay (!menu_mode):
  // - Preset 2 (GAMEPAD 1): D-Pad aliases Left Stick movement (matches 0x004319c0 preset==2).
  // - Preset 3 (GAMEPAD 2): D-Pad aliases Right Stick camera orbit (matches 0x004319c0 preset==3).
  if (!in.menu_mode) {
    if (in.button_preset == 2U) {
      if (b & kVitaBtnRight) out_pkt32[6] = 0xffU;
      if (b & kVitaBtnLeft)  out_pkt32[6] = 0x00U;
      if (b & kVitaBtnDown)  out_pkt32[7] = 0xffU;
      if (b & kVitaBtnUp)    out_pkt32[7] = 0x00U;
    } else if (in.button_preset == 3U) {
      if (b & kVitaBtnRight) out_pkt32[4] = 0xffU;
      if (b & kVitaBtnLeft)  out_pkt32[4] = 0x00U;
      if (b & kVitaBtnDown)  out_pkt32[5] = 0xffU;
      if (b & kVitaBtnUp)    out_pkt32[5] = 0x00U;
    }
  }

  bool rear_l2 = false;
  bool rear_r2 = false;
  vita_eval_rear_triggers(in.rear_touches, in.rear_touch_count, &rear_l2, &rear_r2);

  bool l1 = false;
  bool r1 = false;
  bool l2 = rear_l2;
  bool r2 = rear_r2;
  if (in.is_ext2) {
    l1 = (b & kVitaBtnL1) != 0U;
    r1 = (b & kVitaBtnR1) != 0U;
    if (b & kVitaBtnLTrigger) l2 = true;
    if (b & kVitaBtnRTrigger) r2 = true;
  } else {
    l1 = (b & kVitaBtnLTrigger) != 0U;
    r1 = (b & kVitaBtnRTrigger) != 0U;
  }

  // Physical Vita button state indexed identically to ChaosLegion.exe gamepad codes (code - 0x100):
  // 0=TRIANGLE, 1=CIRCLE, 2=CROSS, 3=SQUARE, 4=L2, 5=R2, 6=L1, 7=R1, 8=START, 9=SELECT.
  const bool phys[10] = {
    (b & kVitaBtnTriangle) != 0U,
    (b & kVitaBtnCircle) != 0U,
    (b & kVitaBtnCross) != 0U,
    (b & kVitaBtnSquare) != 0U,
    l2,
    r2,
    l1,
    r1,
    (b & kVitaBtnStart) != 0U,
    (b & kVitaBtnSelect) != 0U,
  };

  auto check_action = [&](int action_id, int default_phys_idx) -> bool {
    if (!in.menu_mode && in.pad_bindings != nullptr && action_id >= 0 && action_id < 26) {
      const int32_t bound = in.pad_bindings[action_id];
      if (bound >= 0 && bound < 10) {
        return phys[bound];
      }
    }
    return phys[default_phys_idx];
  };

  if (check_action(15, 4)) out_pkt32[3] &= 0xfeU; // L2 (Switch Crest)
  if (check_action(14, 5)) out_pkt32[3] &= 0xfdU; // R2 (Force/Assist)
  if (check_action(11, 6)) out_pkt32[3] &= 0xfbU; // L1 (Lock-On)
  if (check_action(13, 7)) out_pkt32[3] &= 0xf7U; // R1 (Assist/Rush)
  if (check_action(12, 0)) out_pkt32[3] &= 0xefU; // TRIANGLE (Summon/Recall)
  if (check_action(10, 1)) out_pkt32[3] &= 0xdfU; // CIRCLE (Legion Force)
  if (check_action(9,  2)) {
    out_pkt32[3] &= 0xbfU; // CROSS (Jump)
    // In menu mode (g_InputActivePort == 0), ChaosLegion.exe only checks 0x0880
    // (START | SQUARE) for Confirm and 0x0020 (CIRCLE) for Cancel, ignoring 0x0040.
    // Alias Cross -> Confirm (0x0080) while keeping 0x0040 asserted so releasing Cross
    // across a Menu -> Combat transition never fires a spurious Jump rising edge.
    // Disabled during BUTTON TYPE custom remapping so Cross & Square stay distinct.
    if (in.menu_mode && !in.key_config_editing) {
      out_pkt32[3] &= 0x7fU;
    }
  }
  if (check_action(8,  3)) out_pkt32[3] &= 0x7fU; // SQUARE (Attack)
}

} // namespace cl_decomp
