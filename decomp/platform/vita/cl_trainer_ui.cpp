#include "cl_trainer_ui.h"
#include "cl_trainer.h"
#include "cl_globals.h"
#include "../../../src/renderer/d3d8_vita.h"
#include <stdio.h>
#include <string.h>

namespace cl_decomp {

namespace {

// 5x7 monochrome bitmap glyphs (7 rows, bit 4 = left column .. bit 0 = right column).
struct Glyph5x7 {
  char ch;
  uint8_t rows[7];
};

static const Glyph5x7 kFont5x7[] = {
  { ' ', { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } },
  { '!', { 0x04, 0x04, 0x04, 0x04, 0x04, 0x00, 0x04 } },
  { '(', { 0x02, 0x04, 0x08, 0x08, 0x08, 0x04, 0x02 } },
  { ')', { 0x08, 0x04, 0x02, 0x02, 0x02, 0x04, 0x08 } },
  { '+', { 0x00, 0x04, 0x04, 0x1f, 0x04, 0x04, 0x00 } },
  { ',', { 0x00, 0x00, 0x00, 0x00, 0x04, 0x04, 0x08 } },
  { '-', { 0x00, 0x00, 0x00, 0x1f, 0x00, 0x00, 0x00 } },
  { '.', { 0x00, 0x00, 0x00, 0x00, 0x00, 0x06, 0x06 } },
  { '/', { 0x01, 0x01, 0x02, 0x04, 0x08, 0x10, 0x10 } },
  { '0', { 0x0e, 0x11, 0x13, 0x15, 0x19, 0x11, 0x0e } },
  { '1', { 0x04, 0x0c, 0x04, 0x04, 0x04, 0x04, 0x0e } },
  { '2', { 0x0e, 0x11, 0x01, 0x06, 0x08, 0x10, 0x1f } },
  { '3', { 0x1e, 0x01, 0x01, 0x0e, 0x01, 0x01, 0x1e } },
  { '4', { 0x02, 0x06, 0x0a, 0x12, 0x1f, 0x02, 0x02 } },
  { '5', { 0x1f, 0x10, 0x1e, 0x01, 0x01, 0x11, 0x0e } },
  { '6', { 0x06, 0x08, 0x10, 0x1e, 0x11, 0x11, 0x0e } },
  { '7', { 0x1f, 0x01, 0x02, 0x04, 0x08, 0x08, 0x08 } },
  { '8', { 0x0e, 0x11, 0x11, 0x0e, 0x11, 0x11, 0x0e } },
  { '9', { 0x0e, 0x11, 0x11, 0x0f, 0x01, 0x02, 0x0c } },
  { ':', { 0x00, 0x06, 0x06, 0x00, 0x06, 0x06, 0x00 } },
  { '<', { 0x02, 0x04, 0x08, 0x10, 0x08, 0x04, 0x02 } },
  { '=', { 0x00, 0x00, 0x1f, 0x00, 0x1f, 0x00, 0x00 } },
  { '>', { 0x08, 0x04, 0x02, 0x01, 0x02, 0x04, 0x08 } },
  { '?', { 0x0e, 0x11, 0x01, 0x02, 0x04, 0x00, 0x04 } },
  { 'A', { 0x0e, 0x11, 0x11, 0x1f, 0x11, 0x11, 0x11 } },
  { 'B', { 0x1e, 0x11, 0x11, 0x1e, 0x11, 0x11, 0x1e } },
  { 'C', { 0x0e, 0x11, 0x10, 0x10, 0x10, 0x11, 0x0e } },
  { 'D', { 0x1e, 0x11, 0x11, 0x11, 0x11, 0x11, 0x1e } },
  { 'E', { 0x1f, 0x10, 0x10, 0x1e, 0x10, 0x10, 0x1f } },
  { 'F', { 0x1f, 0x10, 0x10, 0x1e, 0x10, 0x10, 0x10 } },
  { 'G', { 0x0e, 0x11, 0x10, 0x13, 0x11, 0x11, 0x0f } },
  { 'H', { 0x11, 0x11, 0x11, 0x1f, 0x11, 0x11, 0x11 } },
  { 'I', { 0x0e, 0x04, 0x04, 0x04, 0x04, 0x04, 0x0e } },
  { 'J', { 0x07, 0x02, 0x02, 0x02, 0x12, 0x12, 0x0c } },
  { 'K', { 0x11, 0x12, 0x14, 0x18, 0x14, 0x12, 0x11 } },
  { 'L', { 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x1f } },
  { 'M', { 0x11, 0x1b, 0x15, 0x15, 0x11, 0x11, 0x11 } },
  { 'N', { 0x11, 0x19, 0x15, 0x13, 0x11, 0x11, 0x11 } },
  { 'O', { 0x0e, 0x11, 0x11, 0x11, 0x11, 0x11, 0x0e } },
  { 'P', { 0x1e, 0x11, 0x11, 0x1e, 0x10, 0x10, 0x10 } },
  { 'Q', { 0x0e, 0x11, 0x11, 0x11, 0x15, 0x12, 0x0d } },
  { 'R', { 0x1e, 0x11, 0x11, 0x1e, 0x14, 0x12, 0x11 } },
  { 'S', { 0x0f, 0x10, 0x10, 0x0e, 0x01, 0x01, 0x1e } },
  { 'T', { 0x1f, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04 } },
  { 'U', { 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x0e } },
  { 'V', { 0x11, 0x11, 0x11, 0x11, 0x11, 0x0a, 0x04 } },
  { 'W', { 0x11, 0x11, 0x11, 0x15, 0x15, 0x1b, 0x11 } },
  { 'X', { 0x11, 0x11, 0x0a, 0x04, 0x0a, 0x11, 0x11 } },
  { 'Y', { 0x11, 0x11, 0x0a, 0x04, 0x04, 0x04, 0x04 } },
  { 'Z', { 0x1f, 0x01, 0x02, 0x04, 0x08, 0x10, 0x1f } },
  { '[', { 0x0e, 0x08, 0x08, 0x08, 0x08, 0x08, 0x0e } },
  { ']', { 0x0e, 0x02, 0x02, 0x02, 0x02, 0x02, 0x0e } },
  { '_', { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1f } },
};

const uint8_t* lookup_glyph(char c) {
  if (c >= 'a' && c <= 'z') {
    c = static_cast<char>(c - 'a' + 'A');
  }
  const size_t n = sizeof(kFont5x7) / sizeof(kFont5x7[0]);
  for (size_t i = 0; i < n; ++i) {
    if (kFont5x7[i].ch == c) {
      return kFont5x7[i].rows;
    }
  }
  return kFont5x7[0].rows;
}

constexpr uint32_t kMaxBatchVerts = 4092U;
cl_vita::CLVertex s_verts[kMaxBatchVerts];
uint32_t s_vc = 0U;

void flush_overlay_verts() {
  if (s_vc > 0U) {
    cl_vita::d3d8_draw_primitives_up(4U, s_verts, s_vc, true);
    s_vc = 0U;
  }
}

void push_rect(float x0, float y0, float x1, float y1, uint32_t abgr) {
  if (s_vc + 6U > kMaxBatchVerts) {
    flush_overlay_verts();
  }
  s_verts[s_vc + 0] = { x0, y0, 0.0f, 0.0f, 1.0f, 0.0f, abgr, 0.0f, 0.0f, 0.0f, 0.0f };
  s_verts[s_vc + 1] = { x1, y0, 0.0f, 0.0f, 1.0f, 0.0f, abgr, 0.0f, 0.0f, 0.0f, 0.0f };
  s_verts[s_vc + 2] = { x0, y1, 0.0f, 0.0f, 1.0f, 0.0f, abgr, 0.0f, 0.0f, 0.0f, 0.0f };
  s_verts[s_vc + 3] = { x1, y0, 0.0f, 0.0f, 1.0f, 0.0f, abgr, 0.0f, 0.0f, 0.0f, 0.0f };
  s_verts[s_vc + 4] = { x1, y1, 0.0f, 0.0f, 1.0f, 0.0f, abgr, 0.0f, 0.0f, 0.0f, 0.0f };
  s_verts[s_vc + 5] = { x0, y1, 0.0f, 0.0f, 1.0f, 0.0f, abgr, 0.0f, 0.0f, 0.0f, 0.0f };
  s_vc += 6U;
}

void push_border(float x0, float y0, float x1, float y1, float t, uint32_t abgr) {
  push_rect(x0, y0, x1, y0 + t, abgr);
  push_rect(x0, y1 - t, x1, y1, abgr);
  push_rect(x0, y0 + t, x0 + t, y1 - t, abgr);
  push_rect(x1 - t, y0 + t, x1, y1 - t, abgr);
}

void draw_text(float x, float y, float scale, uint32_t abgr, const char* txt) {
  if (!txt) return;
  float cx = x;
  const float adv = 6.0f * scale;
  for (const char* p = txt; *p; ++p) {
    const uint8_t* rows = lookup_glyph(*p);
    for (int r = 0; r < 7; ++r) {
      const uint8_t bits = rows[r];
      if (!bits) continue;
      const float py = y + static_cast<float>(r) * scale;
      for (int c = 0; c < 5; ++c) {
        if ((bits & (0x10U >> c)) != 0U) {
          const float px = cx + static_cast<float>(c) * scale;
          push_rect(px, py, px + scale, py + scale, abgr);
        }
      }
    }
    cx += adv;
  }
}

void setup_2d_overlay_state(float sw, float sh) {
  const float ortho[16] = {
      2.0f / sw, 0.0f,       0.0f, 0.0f,
      0.0f,     -2.0f / sh,  0.0f, 0.0f,
      0.0f,      0.0f,       1.0f, 0.0f,
     -1.0f,      1.0f,       0.0f, 1.0f,
  };
  const float c04[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
  const float c08[4] = { 0.0f, 1.0f, 0.0f, 0.0f };
  const float c09[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
  cl_vita::d3d8_set_vs_constant(4, c04, 1);
  cl_vita::d3d8_set_vs_constant(8, c08, 1);
  cl_vita::d3d8_set_vs_constant(9, c09, 1);
  cl_vita::d3d8_set_vs_constant(16, ortho, 4);
  cl_vita::d3d8_set_color_scale(1.0f);
  cl_vita::d3d8_set_lighting_env(nullptr, 0.0f, false, false);
  cl_vita::d3d8_set_material_sources(false, false, false);
  cl_vita::d3d8_set_s0_mode(0U);
  cl_vita::d3d8_set_tss_combiner(true, 0U, false, 0U);
  cl_vita::d3d8_set_texture(0U, nullptr);
  cl_vita::d3d8_set_texture(1U, nullptr);
  cl_vita::d3d8_set_render_state(cl_vita::CL_RS_ZENABLE, 0U);
  cl_vita::d3d8_set_render_state(cl_vita::CL_RS_ZWRITEENABLE, 0U);
  cl_vita::d3d8_set_render_state(cl_vita::CL_RS_ALPHATESTENABLE, 0U);
  cl_vita::d3d8_set_render_state(cl_vita::CL_RS_ALPHABLENDENABLE, 1U);
  cl_vita::d3d8_set_render_state(cl_vita::CL_RS_SRCBLEND, 5U);
  cl_vita::d3d8_set_render_state(cl_vita::CL_RS_DESTBLEND, 6U);
  cl_vita::d3d8_set_render_state(cl_vita::CL_RS_FOGENABLE, 0U);
  cl_vita::d3d8_set_render_state(cl_vita::CL_RS_CULLMODE, 1U);
}

void draw_menu_panel(float sw, float sh, const CLTrainerState& s) {
  // ABGR colors (little-endian RGBA)
  constexpr uint32_t kBgPanel    = 0xe61c1412U;
  constexpr uint32_t kHeaderBg   = 0xff36221cU;
  constexpr uint32_t kBorderGold = 0xff58b4e8U;
  constexpr uint32_t kTabIdle    = 0xff382c26U;
  constexpr uint32_t kTabActive  = 0xff426ec8U;
  constexpr uint32_t kRowSel     = 0x904870b8U;
  constexpr uint32_t kTextWhite  = 0xfff4f4f8U;
  constexpr uint32_t kTextDim    = 0xff8c8c98U;
  constexpr uint32_t kTextGold   = 0xff78d8ffU;
  constexpr uint32_t kTextGreen  = 0xff60f070U;
  constexpr uint32_t kTextRed    = 0xff6068f0U;

  const float pw = 720.0f;
  const float ph = 436.0f;
  const float x0 = (sw - pw) * 0.5f;
  const float y0 = (sh - ph) * 0.5f;
  const float x1 = x0 + pw;
  const float y1 = y0 + ph;

  // Dim backdrop + panel + frame
  push_rect(0.0f, 0.0f, sw, sh, 0x70000000U);
  push_rect(x0, y0, x1, y1, kBgPanel);
  push_rect(x0, y0, x1, y0 + 36.0f, kHeaderBg);
  push_border(x0, y0, x1, y1, 2.0f, kBorderGold);

  draw_text(x0 + 16.0f, y0 + 11.0f, 2.0f, kTextGold, "CHAOS LEGION TRAINER (DARK_XIII)");
  draw_text(x1 - 152.0f, y0 + 11.0f, 2.0f, s.enabled ? kTextGreen : kTextRed,
            s.enabled ? "[MODE: ON]" : "[MODE: OFF]");

  // Tab bar
  static const char* kTabNames[kTrainerTabCount] = {
    "MAIN", "EXP", "SIEG 1", "SIEG 2", "ARCIA", "QA"
  };
  const float tab_y = y0 + 44.0f;
  const float tab_w = 110.0f;
  const float tab_gap = 6.0f;
  float tx = x0 + 15.0f;
  for (int t = 0; t < kTrainerTabCount; ++t) {
    const bool act = (t == s.tab);
    push_rect(tx, tab_y, tx + tab_w, tab_y + 26.0f, act ? kTabActive : kTabIdle);
    push_border(tx, tab_y, tx + tab_w, tab_y + 26.0f, 1.0f, act ? kTextGold : 0xff5a504aU);
    const float lw = static_cast<float>(strlen(kTabNames[t])) * 12.0f;
    draw_text(tx + (tab_w - lw) * 0.5f, tab_y + 6.0f, 2.0f, act ? kTextWhite : kTextDim, kTabNames[t]);
    tx += tab_w + tab_gap;
  }

  // Live status line (HP / SP / stage)
  const uint8_t* mc = cl_trainer_mc_ptr();
  const uint8_t* p0 = cl_trainer_p0_ptr();
  const uint8_t char_idx = mc[0x00ad9b3eU - kTrainerMcBaseVa];
  const int16_t max_hp = (char_idx < 2U)
      ? cl_trainer_read_i16(mc + (kTrainerMaxHpBaseVa - kTrainerMcBaseVa) + static_cast<size_t>(char_idx) * 0x18U)
      : 0;
  const int16_t cur_hp = cl_trainer_read_i16(p0 + (kTrainerCurHpVa - kTrainerPlayer0BaseVa));
  const int16_t sp_cur = cl_trainer_read_i16(mc + (kTrainerSpCurVa - kTrainerMcBaseVa));
  const int16_t sp_max = cl_trainer_read_i16(mc + (kTrainerSpMaxVa - kTrainerMcBaseVa));
  char status_buf[80]{};
  snprintf(status_buf, sizeof(status_buf), "%s  HP:%d/%d  SP:%d/%d",
           (char_idx == 1U) ? "ARCIA" : "SIEG ",
           static_cast<int>(cur_hp), static_cast<int>(max_hp),
           static_cast<int>(sp_cur), static_cast<int>(sp_max));
  draw_text(x0 + 18.0f, y0 + 78.0f, 1.5f, kTextGold, status_buf);
  draw_text(x1 - 180.0f, y0 + 78.0f, 1.5f, kTextDim, "HOTKEY: L+R+SELECT");

  const int row_cnt = cl_trainer_tab_row_count(s.tab);
  const float list_y0 = y0 + 98.0f;
  const float row_h = 28.0f;
  for (int r = 0; r < row_cnt; ++r) {
    const float ry = list_y0 + static_cast<float>(r) * row_h;
    const bool sel = (r == s.cursor);
    if (sel) {
      push_rect(x0 + 12.0f, ry, x1 - 12.0f, ry + row_h - 2.0f, kRowSel);
      push_border(x0 + 12.0f, ry, x1 - 12.0f, ry + row_h - 2.0f, 1.0f, kTextGold);
    }

    char label[48]{};
    char val[48]{};
    uint32_t lcol = (r == 0 || s.enabled) ? kTextWhite : kTextDim;
    uint32_t vcol = s.enabled ? kTextGold : kTextDim;

    if (r == 0) {
      snprintf(label, sizeof(label), "TRAINER MODE (DEFAULT OFF)");
      snprintf(val, sizeof(val), "%s", s.enabled ? "[ON]" : "[OFF]");
      vcol = s.enabled ? kTextGreen : kTextRed;
    } else if (s.tab == kTrainerTabMain) {
      if (r == 1) {
        snprintf(label, sizeof(label), "FREEZE HEALTH");
        snprintf(val, sizeof(val), "%s", s.freeze_health ? "[ON]" : "[OFF]");
        if (s.enabled) vcol = s.freeze_health ? kTextGreen : kTextRed;
      } else if (r == 2) {
        snprintf(label, sizeof(label), "FREEZE SOUL");
        snprintf(val, sizeof(val), "%s", s.freeze_soul ? "[ON]" : "[OFF]");
        if (s.enabled) vcol = s.freeze_soul ? kTextGreen : kTextRed;
      } else if (r == 3) {
        const uint8_t mask = mc[kTrainerOwnedLegionsVa - kTrainerMcBaseVa];
        snprintf(label, sizeof(label), "ALL LEGION UNLOCK");
        snprintf(val, sizeof(val),
                 ((mask & kTrainerOwnedLegionsMask) == kTrainerOwnedLegionsMask)
                     ? "[ALL UNLOCKED]" : "[PRESS X]");
      } else if (r == 4) {
        snprintf(label, sizeof(label), "ALL SIEG ITEMS (X:+1 / TRI:9)");
        snprintf(val, sizeof(val), "[GRANT ALL]");
      } else if (r == 5) {
        const uint8_t* c1 = cl_trainer_mc_byte(kTrainerCrest1Va);
        snprintf(label, sizeof(label), "CREST 1 EQUIP (L/R OR X)");
        snprintf(val, sizeof(val), "< %s >", cl_trainer_legion_name(c1 ? *c1 : 0xffU));
      } else if (r == 6) {
        const uint8_t* c2 = cl_trainer_mc_byte(kTrainerCrest2Va);
        snprintf(label, sizeof(label), "CREST 2 EQUIP (L/R OR X)");
        snprintf(val, sizeof(val), "< %s >", cl_trainer_legion_name(c2 ? *c2 : 0xffU));
      }
    } else if (s.tab == kTrainerTabExp) {
      const int idx = r - 1;
      const uint32_t exp_val = cl_trainer_read_mc_u32(kTrainerExpItems[idx].va);
      snprintf(label, sizeof(label), "%s", kTrainerExpItems[idx].name);
      snprintf(val, sizeof(val), "%u", static_cast<unsigned>(exp_val));
    } else if (s.tab == kTrainerTabSieg1 || s.tab == kTrainerTabSieg2) {
      const CLTrainerByteItem* tbl = (s.tab == kTrainerTabSieg1) ? kTrainerSieg1Items : kTrainerSieg2Items;
      const uint8_t* p = cl_trainer_mc_byte(tbl[r - 1].va);
      snprintf(label, sizeof(label), "%s", tbl[r - 1].name);
      snprintf(val, sizeof(val), "%u", static_cast<unsigned>(p ? *p : 0U));
    } else if (s.tab == kTrainerTabArcia) {
      const uint8_t* p = cl_trainer_mc_byte(kTrainerArciaItems[r - 1].va);
      snprintf(label, sizeof(label), "%s", kTrainerArciaItems[r - 1].name);
      snprintf(val, sizeof(val), "%u", static_cast<unsigned>(p ? *p : 0U));
    } else if (s.tab == kTrainerTabQa) {
      if (r == 1) {
        snprintf(label, sizeof(label), "ONE-HIT KILL (ENEMIES)");
        snprintf(val, sizeof(val), "%s", s.one_hit_kill ? "[ON]" : "[OFF]");
        if (s.enabled) vcol = s.one_hit_kill ? kTextGreen : kTextRed;
      } else if (r == 2) {
        snprintf(label, sizeof(label), "UNLOCK ALL STAGES (MAP)");
        snprintf(val, sizeof(val), "%s", cl_trainer_are_all_stages_unlocked() ? "[UNLOCKED]" : "[PRESS X]");
      } else if (r == 3) {
        snprintf(label, sizeof(label), "UNLOCK ARCIA + HARD/SUPER");
        snprintf(val, sizeof(val), "%s", cl_trainer_are_extra_modes_unlocked() ? "[UNLOCKED]" : "[PRESS X]");
      } else if (r == 4) {
        snprintf(label, sizeof(label), "QA FULL PRESET (1-CLICK)");
        snprintf(val, sizeof(val), "[APPLY ALL]");
      }
    }

    draw_text(x0 + 22.0f, ry + 6.0f, 2.0f, lcol, label);
    draw_text(x1 - 245.0f, ry + 6.0f, 2.0f, vcol, val);
  }

  // Toast notification bar & footer controls
  if (s.toast_frames > 0U && s.toast_msg[0] != '\0') {
    push_rect(x0 + 14.0f, y1 - 54.0f, x1 - 14.0f, y1 - 30.0f, 0xd0264c28U);
    draw_text(x0 + 22.0f, y1 - 48.0f, 1.5f, kTextGreen, s.toast_msg);
  }
  push_rect(x0 + 2.0f, y1 - 26.0f, x1 - 2.0f, y1 - 2.0f, kHeaderBg);
  draw_text(x0 + 14.0f, y1 - 19.0f, 1.5f, kTextWhite,
            "L/R:TAB  UP/DN:MOVE  L/R-X:EDIT  SQ+L/R:FAST  TRI:MAX  O:CLOSE");
}

void draw_small_pill(float x, float y, uint32_t bg, uint32_t fg, const char* txt) {
  const size_t len = strlen(txt);
  const float w = static_cast<float>(len) * 9.0f + 12.0f;
  const float h = 20.0f;
  push_rect(x, y, x + w, y + h, bg);
  push_border(x, y, x + w, y + h, 1.0f, fg);
  draw_text(x + 6.0f, y + 5.0f, 1.5f, fg, txt);
}

} // namespace

void cl_trainer_render_overlay(void) {
  if (cl_globals::g_D3DDeviceGlobal == 0U) {
    return;
  }
  const CLTrainerState& s = cl_trainer_state();
  const bool in_pause_or_opt =
      (cl_globals::g_FadeReqType != 0U && cl_globals::g_PauseMenuMode_00675560 == 0U) ||
      (cl_globals::g_OptScreenDone == 2U);
  const bool pause_hint = (!s.menu_open && in_pause_or_opt);
  const bool active_pill = (!s.menu_open && s.enabled && (s.freeze_health || s.freeze_soul || s.one_hit_kill));
  const bool toast_only = (!s.menu_open && s.toast_frames > 0U && s.toast_msg[0] != '\0');
  if (!s.menu_open && !pause_hint && !active_pill && !toast_only) {
    return;
  }

  const float sw = static_cast<float>(cl_globals::g_ScreenW ? cl_globals::g_ScreenW : 960U);
  const float sh = static_cast<float>(cl_globals::g_ScreenH ? cl_globals::g_ScreenH : 544U);
  s_vc = 0U;
  setup_2d_overlay_state(sw, sh);

  if (s.menu_open) {
    draw_menu_panel(sw, sh, s);
  } else {
    if (pause_hint) {
      draw_small_pill(10.0f, sh - 28.0f, 0xb8141420U,
                      s.enabled ? 0xff60f070U : 0xff78d8ffU,
                      s.enabled ? "L+R+SELECT: TRAINER [ON]" : "L+R+SELECT: TRAINER [OFF]");
    }
    if (active_pill) {
      char tag[32] = "TRN: ";
      bool first = true;
      if (s.freeze_health) { strcat(tag, "HP"); first = false; }
      if (s.freeze_soul)   { strcat(tag, first ? "SP" : "+SP"); first = false; }
      if (s.one_hit_kill)  { strcat(tag, first ? "OHK" : "+OHK"); }
      draw_small_pill(10.0f, 8.0f, 0xb8102014U, 0xff60f070U, tag);
    }
    if (toast_only) {
      draw_small_pill(10.0f, 34.0f, 0xd0264c28U, 0xfff4f4f8U, s.toast_msg);
    }
  }

  flush_overlay_verts();
}

} // namespace cl_decomp
