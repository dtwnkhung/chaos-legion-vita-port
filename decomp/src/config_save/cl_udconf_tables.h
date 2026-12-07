#pragma once
// Extracted from ChaosLegion.exe: g_UdConfPresets (0x005b5ac8) & g_LabelTable (0x005b8148).
#include <stdint.h>
#include <string.h>

namespace cl_decomp {

struct CLUdConfSlotInit {
  const char* label;
  int32_t x;
  int32_t y;
  uint32_t flags;
  uint32_t slot_type;
  uint32_t code;
  uint32_t action;
};

struct CLLabelEntryInit {
  int32_t id;
  const char* name;
};

static const CLUdConfSlotInit kDefaultUdConfPresets[4][16] = {
  { // Preset 0
    { "CURSOR", 240, 142, 0U, 3U, 0x000U, 0U },
    { "W", 240, 169, 0U, 2U, 0x011U, 23U },
    { "", 0, 0, 0U, 1U, 0x000U, 0U },
    { "", 0, 0, 0U, 1U, 0x000U, 0U },
    { "", 0, 0, 0U, 1U, 0x000U, 0U },
    { "LSHIFT", 240, 279, 0U, 2U, 0x02aU, 13U },
    { "END", 240, 307, 0U, 2U, 0x0cfU, 17U },
    { "SPACE", 498, 142, 0U, 2U, 0x039U, 11U },
    { "F", 498, 169, 0U, 2U, 0x021U, 8U },
    { "S", 498, 197, 0U, 2U, 0x01fU, 9U },
    { "E", 498, 224, 0U, 2U, 0x012U, 10U },
    { "D", 498, 252, 0U, 2U, 0x020U, 12U },
    { "DELETE", 498, 279, 0U, 2U, 0x0d3U, 14U },
    { "PAGEDOWN", 498, 307, 0U, 2U, 0x0d1U, 15U },
    { "ENTER", 355, 358, 0U, 3U, 0x001U, 0U },
    { "", 0, 0, 0U, 1U, 0x000U, 0U },
  },
  { // Preset 1
    { "CURSOR", 240, 142, 0U, 3U, 0x000U, 0U },
    { "I", 240, 169, 0U, 2U, 0x017U, 18U },
    { "K", 240, 197, 0U, 2U, 0x025U, 19U },
    { "J", 240, 224, 0U, 2U, 0x024U, 20U },
    { "L", 240, 252, 0U, 2U, 0x026U, 21U },
    { "LSHIFT", 240, 279, 0U, 2U, 0x02aU, 13U },
    { "END", 240, 307, 0U, 2U, 0x0cfU, 17U },
    { "SPACE", 498, 142, 0U, 2U, 0x039U, 11U },
    { "F", 498, 169, 0U, 2U, 0x021U, 8U },
    { "S", 498, 197, 0U, 2U, 0x01fU, 9U },
    { "E", 498, 224, 0U, 2U, 0x012U, 10U },
    { "D", 498, 252, 0U, 2U, 0x020U, 12U },
    { "DELETE", 498, 279, 0U, 2U, 0x0d3U, 14U },
    { "PAGEDOWN", 498, 307, 0U, 2U, 0x0d1U, 15U },
    { "ENTER", 355, 358, 0U, 3U, 0x001U, 0U },
    { "", 0, 0, 0U, 1U, 0x000U, 0U },
  },
  { // Preset 2
    { "AXIS 1", 240, 142, 0U, 3U, 0x000U, 0U },
    { "W", 240, 169, 0U, 2U, 0x011U, 23U },
    { "", 0, 0, 0U, 1U, 0x000U, 0U },
    { "", 0, 0, 0U, 1U, 0x000U, 0U },
    { "", 0, 0, 0U, 1U, 0x000U, 0U },
    { "BUTTON 8", 240, 279, 0U, 2U, 0x107U, 13U },
    { "END", 240, 307, 0U, 2U, 0x0cfU, 17U },
    { "BUTTON 7", 498, 142, 0U, 2U, 0x106U, 11U },
    { "BUTTON 4", 498, 169, 0U, 2U, 0x103U, 8U },
    { "BUTTON 3", 498, 197, 0U, 2U, 0x102U, 9U },
    { "BUTTON 2", 498, 224, 0U, 2U, 0x101U, 10U },
    { "BUTTON 1", 498, 252, 0U, 2U, 0x100U, 12U },
    { "BUTTON 6", 498, 279, 0U, 2U, 0x105U, 14U },
    { "BUTTON 5", 498, 307, 0U, 2U, 0x104U, 15U },
    { "ENTER,", 328, 358, 0U, 3U, 0x001U, 0U },
    { "BUTTON 9", 393, 358, 0U, 2U, 0x108U, 16U },
  },
  { // Preset 3
    { "AXIS 1", 240, 142, 0U, 3U, 0x000U, 0U },
    { "AXIS 2", 240, 169, 0U, 3U, 0x000U, 0U },
    { "", 0, 0, 0U, 1U, 0x000U, 0U },
    { "", 0, 0, 0U, 1U, 0x000U, 0U },
    { "", 0, 0, 0U, 1U, 0x000U, 0U },
    { "BUTTON 8", 240, 279, 0U, 2U, 0x107U, 13U },
    { "END", 240, 307, 0U, 2U, 0x0cfU, 17U },
    { "BUTTON 7", 498, 142, 0U, 2U, 0x106U, 11U },
    { "BUTTON 4", 498, 169, 0U, 2U, 0x103U, 8U },
    { "BUTTON 3", 498, 197, 0U, 2U, 0x102U, 9U },
    { "BUTTON 2", 498, 224, 0U, 2U, 0x101U, 10U },
    { "BUTTON 1", 498, 252, 0U, 2U, 0x100U, 12U },
    { "BUTTON 6", 498, 279, 0U, 2U, 0x105U, 14U },
    { "BUTTON 5", 498, 307, 0U, 2U, 0x104U, 15U },
    { "ENTER,", 328, 358, 0U, 3U, 0x001U, 0U },
    { "BUTTON 9", 393, 358, 0U, 2U, 0x108U, 16U },
  },
};

static const CLLabelEntryInit kDefaultLabelTable[87] = {
  { 0x002, "1" },
  { 0x003, "2" },
  { 0x004, "3" },
  { 0x005, "4" },
  { 0x006, "5" },
  { 0x007, "6" },
  { 0x008, "7" },
  { 0x009, "8" },
  { 0x00a, "9" },
  { 0x00b, "0" },
  { 0x010, "Q" },
  { 0x011, "W" },
  { 0x012, "E" },
  { 0x013, "R" },
  { 0x014, "T" },
  { 0x015, "Y" },
  { 0x016, "U" },
  { 0x017, "I" },
  { 0x018, "O" },
  { 0x019, "P" },
  { 0x01e, "A" },
  { 0x01f, "S" },
  { 0x020, "D" },
  { 0x021, "F" },
  { 0x022, "G" },
  { 0x023, "H" },
  { 0x024, "J" },
  { 0x025, "K" },
  { 0x026, "L" },
  { 0x02a, "LSHIFT" },
  { 0x02c, "Z" },
  { 0x02d, "X" },
  { 0x02e, "C" },
  { 0x02f, "V" },
  { 0x030, "B" },
  { 0x031, "N" },
  { 0x032, "M" },
  { 0x036, "RSHIFT" },
  { 0x039, "SPACE" },
  { 0x047, "NUMPAD7" },
  { 0x048, "NUMPAD8" },
  { 0x049, "NUMPAD9" },
  { 0x04b, "NUMPAD4" },
  { 0x04c, "NUMPAD5" },
  { 0x04d, "NUMPAD6" },
  { 0x04f, "NUMPAD1" },
  { 0x050, "NUMPAD2" },
  { 0x051, "NUMPAD3" },
  { 0x052, "NUMPAD0" },
  { 0x0c7, "HOME" },
  { 0x0c9, "PRIOR" },
  { 0x0cf, "END" },
  { 0x0d1, "PAGEDOWN" },
  { 0x0d2, "INSERT" },
  { 0x0d3, "DELETE" },
  { 0x100, "BUTTON 1" },
  { 0x101, "BUTTON 2" },
  { 0x102, "BUTTON 3" },
  { 0x103, "BUTTON 4" },
  { 0x104, "BUTTON 5" },
  { 0x105, "BUTTON 6" },
  { 0x106, "BUTTON 7" },
  { 0x107, "BUTTON 8" },
  { 0x108, "BUTTON 9" },
  { 0x109, "BUTTON10" },
  { 0x10a, "BUTTON11" },
  { 0x10b, "BUTTON12" },
  { 0x10c, "BUTTON13" },
  { 0x10d, "BUTTON14" },
  { 0x10e, "BUTTON15" },
  { 0x10f, "BUTTON16" },
  { 0x110, "BUTTON17" },
  { 0x111, "BUTTON18" },
  { 0x112, "BUTTON19" },
  { 0x113, "BUTTON20" },
  { 0x114, "BUTTON21" },
  { 0x115, "BUTTON22" },
  { 0x116, "BUTTON23" },
  { 0x117, "BUTTON24" },
  { 0x118, "BUTTON25" },
  { 0x119, "BUTTON26" },
  { 0x11a, "BUTTON27" },
  { 0x11b, "BUTTON28" },
  { 0x11c, "BUTTON29" },
  { 0x11d, "BUTTON30" },
  { 0x11e, "BUTTON31" },
  { 0x11f, "BUTTON32" },
};

inline void cl_init_udconf_static_tables(
    uint8_t* label_table_87x68,
    char* default_label_64,
    uint8_t* presets_4x1408,
    bool vita_labels) {
  if (default_label_64 != nullptr && default_label_64[0] == '\0') {
    strncpy(default_label_64, "---", 63U);
    default_label_64[63U] = '\0';
  }
  if (label_table_87x68 != nullptr) {
    memset(label_table_87x68, 0, 87U * 0x44U);
    static const char* const kVitaBtnNames[10] = {
        "TRIANGLE", "CIRCLE", "CROSS", "SQUARE", "L2",
        "R2", "L", "R", "START", "SELECT",
    };
    for (int i = 0; i < 87; ++i) {
      uint8_t* ent = label_table_87x68 + static_cast<size_t>(i) * 0x44U;
      const int32_t cid = kDefaultLabelTable[i].id;
      memcpy(ent, &cid, 4U);
      const char* name = kDefaultLabelTable[i].name;
      if (vita_labels && cid >= 0x100 && cid < 0x10a) {
        name = kVitaBtnNames[cid - 0x100];
      }
      strncpy(reinterpret_cast<char*>(ent + 4U), name, 0x3fU);
    }
  }
  if (presets_4x1408 != nullptr) {
    memset(presets_4x1408, 0, 4U * 0x580U);
    for (int p = 0; p < 4; ++p) {
      for (int s = 0; s < 16; ++s) {
        uint8_t* ent = presets_4x1408 + static_cast<size_t>(p) * 0x580U + static_cast<size_t>(s) * 0x58U;
        const CLUdConfSlotInit& src = kDefaultUdConfPresets[p][s];
        const char* lbl = src.label;
        uint32_t code = src.code;
        uint32_t stype = src.slot_type;
        int32_t sx = src.x;
        if (vita_labels && p >= 2) {
          if (s == 0) {
            lbl = (p == 2) ? "L-STICK/D-PAD" : "L-STICK";
          } else if (s == 1) {
            lbl = (p == 2) ? "R-STICK" : "R-STICK/D-PAD";
            code = 0U;
            stype = 3U;
          } else if (s == 6) {
            lbl = "SELECT";
            code = 0x109U;
            stype = 3U;
          } else if (s == 14) {
            lbl = "";
            code = 0U;
            stype = 1U;
          } else if (s == 15) {
            lbl = "START";
            sx = 355;
            code = 0x108U;
            stype = 3U;
          } else if (code >= 0x100U && code < 0x10aU) {
            static const char* const kVitaBtnNames[10] = {
                "TRIANGLE", "CIRCLE", "CROSS", "SQUARE", "L2",
                "R2", "L", "R", "START", "SELECT",
            };
            lbl = kVitaBtnNames[code - 0x100U];
          }
        }
        strncpy(reinterpret_cast<char*>(ent), lbl, 0x3fU);
        memcpy(ent + 0x40U, &sx, 4U);
        memcpy(ent + 0x44U, &src.y, 4U);
        memcpy(ent + 0x48U, &src.flags, 4U);
        memcpy(ent + 0x4cU, &stype, 4U);
        memcpy(ent + 0x50U, &code, 4U);
        memcpy(ent + 0x54U, &src.action, 4U);
      }
    }
  }
}

} // namespace cl_decomp
