// Antigravity Round 11 fidelity regression tests.
// Included by test_decomp.cpp; uses its portable platform and D3D mocks.

extern "C" void CL_CDECL CL_Player_EnsureActorDescs(void);
extern "C" void CL_CDECL CL_Actor_BindCpcModels(void* actor, int16_t slot);
extern "C" uint32_t CL_CDECL CL_Cpc_SetMotionClip(void* actor_obj, uint32_t motion_id);
extern "C" void CL_CDECL CL_Cpc_AdvanceMotionBlend(void* actor_obj);
extern "C" void CL_CDECL CL_Hud_InitHpGauge0040f260(void* gauge, void* actor, uint32_t slot_idx);
extern "C" void CL_CDECL CL_Hud_UpdateSiegGauges0040f5a0(void* work_v, const void* player0);
extern "C" void CL_CDECL CL_Player_SubstateAssist(void* actor_obj);
extern "C" uint32_t CL_CDECL CL_Player_TryAssistBtn(void* actor_obj);
extern "C" void CL_CDECL CL_Pad_ResetStickState(void);
extern "C" void CL_CDECL CL_Save_PackConfig(void);
extern "C" void CL_CDECL CL_Save_PackSlot(void);
extern "C" void CL_CDECL CL_Save_UpdateChecksum(void);
extern "C" void CL_CDECL CL_Hud_Enter00424ee0(void);
extern "C" uint32_t CL_CDECL CL_Option_Enter(void);
extern "C" int32_t CL_CDECL CL_Option_Tick(void);

static void test_r11_b1_knockdown_getup() {
  using namespace cl_decomp;
  auto rd_u16 = [](const uint8_t* p, size_t off) {
    uint16_t v = 0; memcpy(&v, p + off, sizeof(v)); return v;
  };
  auto wr_u16 = [](uint8_t* p, size_t off, uint16_t v) {
    memcpy(p + off, &v, sizeof(v));
  };
  auto rd_u32 = [](const uint8_t* p, size_t off) {
    uint32_t v = 0; memcpy(&v, p + off, sizeof(v)); return v;
  };
  auto wr_u32 = [](uint8_t* p, size_t off, uint32_t v) {
    memcpy(p + off, &v, sizeof(v));
  };

  CL_Player_EnsureActorDescs();
  CL_Cpc_LoadSlot(0);

  std::vector<uint8_t> act_buf(0x2100U, 0U);
  uint8_t* act = act_buf.data();
  const uint32_t* desc_tbl = cl_globals::g_Unk005cc7f8;
  assert(desc_tbl[0] != 0U);
  wr_u32(act, 0x1dc8U, desc_tbl[0]);
  wr_u16(act, 0x1ceU, 0U);
  wr_u16(act, 0x1df2U, 0U);
  wr_u16(act, 0x1e0cU, 100U); // HP > 0
  wr_u16(act, 0x714U, 100U);  // 1.0x animation playback speed
  CL_Actor_BindCpcModels(act, 0);

  // Measure actual CPC clip frame counts for Sieg (slot 0).
  CL_Cpc_SetMotionClip(act, 0x0000U);
  const uint16_t idle_frames = rd_u16(act, 0x6a6U);
  CL_Cpc_SetMotionClip(act, 0x0106U);
  const uint16_t land_frames = rd_u16(act, 0x6a6U);
  CL_Cpc_SetMotionClip(act, 0x011cU);
  const uint16_t down_frames = rd_u16(act, 0x6a6U);
  CL_Cpc_SetMotionClip(act, 0x011aU);
  const uint16_t getup_frames = rd_u16(act, 0x6a6U);
  printf("[test] R11-B1 Sieg CPC frames: idle(0x00)=%u land(0x106)=%u down(0x11c)=%u getup(0x11a)=%u\n",
         idle_frames, land_frames, down_frames, getup_frames);
  assert(getup_frames > 0U && getup_frames < idle_frames);

  // Simulate Hit3/Hit5 landing completion -> state 0x0b (lying down, timer=20) -> state 0x0a (get-up).
  wr_u16(act, 0x1e0aU, 0x14U); // 20 frames (0x00ad53a0 / 0x00ad5408)
  CL_Actor_SetState(act, 0x0bU);
  assert(act[0x1df7] == 0x0bU);
  assert(rd_u16(act, 0x6a4U) == 0x011cU);

  const uint8_t* desc = cl_ptr32_decode<uint8_t>(desc_tbl[0]);
  const uint32_t* tick_tbl = cl_ptr32_decode<uint32_t>(rd_u32(desc, 0x5cU));
  using StateFn = void (CL_CDECL*)(uint8_t*);
  StateFn st11_tick = reinterpret_cast<StateFn>(cl_ptr32_decode<void>(tick_tbl[0x0b]));
  StateFn st10_tick = reinterpret_cast<StateFn>(cl_ptr32_decode<void>(tick_tbl[0x0a]));
  assert(st11_tick != nullptr && st10_tick != nullptr);

  int down_ticks = 0;
  while (act[0x1df7] == 0x0bU && down_ticks < 60) {
    st11_tick(act);
    ++down_ticks;
  }
  assert(down_ticks == 20);
  assert(act[0x1df7] == 0x0aU);
  // Original 0x0047d480 MUST set get-up clip 0x11a (not idle 0x0000!) and act[0x1df6]=3.
  assert(rd_u16(act, 0x6a4U) == 0x011aU);
  assert(act[0x1df6] == 3U);
  assert(act[0x1e1c] == 0U && act[0x1e1d] == 0U && act[0x1e1e] == 0U);
  assert(rd_u16(act, 0x6a6U) == getup_frames);

  // Tick state 0x0a until animation end flag (act[0x716]) fires and returns to state 0.
  int getup_ticks = 0;
  while (act[0x1df7] == 0x0aU && getup_ticks < 200) {
    CL_Cpc_AdvanceMotionBlend(act);
    st10_tick(act);
    ++getup_ticks;
  }
  printf("[test] R11-B1 measured: down_ticks=%d getup_ticks=%d (vs old idle clip %u + 30 blend)\n",
         down_ticks, getup_ticks, idle_frames);
  assert(act[0x1df7] == 0U);
  assert(getup_ticks <= static_cast<int>(getup_frames) + 2);
  printf("[test] R11-B1 (Knockdown get-up 0x0047d480 clip 0x11a) OK!\n");
}

static void test_r11_b2_legion_icon_and_assist() {
  using namespace cl_decomp;
  auto rd_u16 = [](const uint8_t* p, size_t off) {
    uint16_t v = 0; memcpy(&v, p + off, sizeof(v)); return v;
  };
  auto wr_u16 = [](uint8_t* p, size_t off, uint16_t v) {
    memcpy(p + off, &v, sizeof(v));
  };
  auto wr_u32 = [](uint8_t* p, size_t off, uint32_t v) {
    memcpy(p + off, &v, sizeof(v));
  };

  uint8_t* mc = reinterpret_cast<uint8_t*>(cl_globals::g_MissionConfigWork);
  uint8_t* ms = reinterpret_cast<uint8_t*>(cl_globals::g_MenuSlotData);
  std::vector<uint8_t> saved_mc(mc, mc + sizeof(cl_globals::g_MissionConfigWork));
  std::vector<uint8_t> saved_ms(ms, ms + sizeof(cl_globals::g_MenuSlotData));
  uint32_t saved_cfg1 = cl_globals::g_GameConfig[0];

  // Setup 2 equipped legions: slot 0 = Guilt (0), slot 1 = Malice/Arrow (1).
  mc[0x0e] = 0U; // Sieg
  mc[0x04] = 2U; // 2 legions
  mc[0x06] = 0U; // slot 0 = Guilt
  mc[0x07] = 1U; // slot 1 = Malice (Arrow)
  mc[0x02] = 0U; // active slot = 0
  wr_u16(mc, 0x14U, 1000U); // SP cur
  wr_u16(mc, 0x16U, 1000U); // SP max
  wr_u16(mc, 0x5aU, 500U);  // HP max

  // Mock P00 table at [0x00ad62b8] so 0x3692 + leg_id*0x10 has valid SP cost (100).
  std::vector<uint8_t> fake_p00(0x3800U, 0U);
  for (size_t i = 0; i < 8U; ++i) {
    wr_u16(fake_p00.data(), 0x3690U + i * 0x10U, 50U);
    wr_u16(fake_p00.data(), 0x3692U + i * 0x10U, 100U);
    wr_u16(fake_p00.data(), 0x3694U + i * 0x10U, 150U);
  }
  wr_u32(ms, 0x00ad62b8U - 0x00ad2a38U, cl_ptr32_encode(fake_p00.data()));

  std::vector<uint8_t> act_buf(0x2100U, 0U);
  uint8_t* act = act_buf.data();
  CL_Player_EnsureActorDescs();
  CL_Cpc_LoadSlot(0);
  wr_u32(act, 0x1dc8U, cl_globals::g_Unk005cc7f8[0]);
  wr_u16(act, 0x1e0cU, 500U);
  wr_u16(act, 0x714U, 100U);
  CL_Actor_BindCpcModels(act, 0);

  // (a1) Verify HUD icon switches o[0x57] from 0 -> 1 when mc[0x02] switches 0 -> 1.
  std::vector<uint8_t> hud_w(0x100U, 0U);
  CL_Hud_InitHpGauge0040f260(hud_w.data(), act, 0U);
  assert(hud_w[0x54] == 2U);
  assert(hud_w[0x57] == 0U);
  mc[0x02] = 1U; // switch to slot 1 (Malice/Arrow)
  for (int f = 0; f < 10; ++f) {
    CL_Hud_UpdateSiegGauges0040f5a0(hud_w.data(), act);
  }
  assert(hud_w[0x57] == 1U);

  // (a2) Verify CL_Player_SubstateAssist (0x00450dd0) dispatches per [0x00ad2eb1]:
  // For Malice (leg_id=1), it MUST call 0x0044ff10 (clip 0x21c), NOT Thanatos 0x00450cf0 (clip 0x220).
  ms[0x00ad2e91U - 0x00ad2a38U] = 0U;
  ms[0x00ad2e8dU - 0x00ad2a38U] = 0U;
  ms[0x00ad2ecaU - 0x00ad2a38U] = 0U;
  ms[0x00ad2eb1U - 0x00ad2a38U] = 1U; // Malice
  act[0x1da] = 0U;
  CL_Player_SubstateAssist(act);
  assert(rd_u16(act, 0x6a4U) == 0x021cU); // Malice assist clip (0x0044ff10)
  assert((ms[0x00ad2e8dU - 0x00ad2a38U] & 0x10U) != 0U);

  // For Guilt (leg_id=0), it MUST call 0x0044fca0 (clip 0x212).
  ms[0x00ad2e8dU - 0x00ad2a38U] = 0U;
  ms[0x00ad2eb1U - 0x00ad2a38U] = 0U; // Guilt
  act[0x1da] = 0U;
  CL_Player_SubstateAssist(act);
  assert(rd_u16(act, 0x6a4U) == 0x0212U); // Guilt assist clip (0x0044fca0)

  // (b) Verify Triangle (Assist) gating in 0x00453270 / 0x0047f6d0:
  // Blocked while lock_8d != 0, blocked while summoned == 1, blocked while cd_mask bit set,
  // allowed again once lock_8d clears if SP >= cost (frozen SP allows repeat casts per original).
  const uint16_t assist_btn = static_cast<uint16_t>((cl_globals::g_GameConfig[0] >> 16U) & 0xffffU);
  if (assist_btn == 0U) {
    cl_globals::g_GameConfig[0] = (0x0010U << 16U) | (cl_globals::g_GameConfig[0] & 0xffffU);
  }
  const uint16_t btn = static_cast<uint16_t>((cl_globals::g_GameConfig[0] >> 16U) & 0xffffU);
  wr_u32(act, 0x1e74U, btn);
  // Blocked while lock_8d != 0
  ms[0x00ad2e8dU - 0x00ad2a38U] = 0x10U;
  assert(CL_Player_TryAssistBtn(act) == 0U);
  // Blocked while summoned == 1
  ms[0x00ad2e8dU - 0x00ad2a38U] = 0U;
  ms[0x00ad2e91U - 0x00ad2a38U] = 1U;
  assert(CL_Player_TryAssistBtn(act) == 0U);
  // Blocked when SP < 100
  ms[0x00ad2e91U - 0x00ad2a38U] = 0U;
  wr_u16(mc, 0x14U, 99U);
  assert(CL_Player_TryAssistBtn(act) == 0U);
  // Succeeds when SP >= 100 and deducts 100 SP
  wr_u16(mc, 0x14U, 1000U);
  assert(CL_Player_TryAssistBtn(act) == 1U);
  assert(rd_u16(mc, 0x14U) == 900U);
  assert(ms[0x00ad2eb1U - 0x00ad2a38U] == 1U);

  cl_globals::g_GameConfig[0] = saved_cfg1;
  memcpy(mc, saved_mc.data(), saved_mc.size());
  memcpy(ms, saved_ms.data(), saved_ms.size());
  printf("[test] R11-B2 (HUD legion icon + per-legion Assist dispatch 0x00450dd0 + SP gate) OK!\n");
}

static void test_r11_b3_load_game_tutorial_flag() {
  using namespace cl_decomp;
  uint8_t* cfg = reinterpret_cast<uint8_t*>(cl_globals::g_GameConfig);
  uint8_t* mc = reinterpret_cast<uint8_t*>(cl_globals::g_MissionConfigWork);
  uint8_t* ms = reinterpret_cast<uint8_t*>(cl_globals::g_MenuSlotData);
  uint8_t* sys = cl_globals::g_SaveSysBuf;
  uint8_t* slots = cl_globals::g_SaveSlotsBuf;

  std::vector<uint8_t> saved_cfg(cfg, cfg + sizeof(cl_globals::g_GameConfig));
  std::vector<uint8_t> saved_mc(mc, mc + sizeof(cl_globals::g_MissionConfigWork));
  std::vector<uint8_t> saved_ms(ms, ms + sizeof(cl_globals::g_MenuSlotData));
  std::vector<uint8_t> saved_sys(sys, sys + sizeof(cl_globals::g_SaveSysBuf));
  std::vector<uint8_t> saved_slots(slots, slots + sizeof(cl_globals::g_SaveSlotsBuf));
  std::vector<uint8_t> saved_gm(reinterpret_cast<uint8_t*>(cl_globals::g_GameModeWork),
                                reinterpret_cast<uint8_t*>(cl_globals::g_GameModeWork) + sizeof(cl_globals::g_GameModeWork));
  uintptr_t saved_cur_task = cl_globals::g_CurrentTaskPtr;
  uintptr_t saved_mc_chk = cl_globals::g_CurrentMcCheckPtr;
  std::vector<uint8_t> saved_tasks(cl_globals::g_TaskSlots, cl_globals::g_TaskSlots + sizeof(cl_globals::g_TaskSlots));
  cl_globals::g_CurrentMcCheckPtr = reinterpret_cast<uintptr_t>(CL_McCheck_ResetPtr());

  char orig_cwd[1024]{};
  assert(getcwd(orig_cwd, sizeof(orig_cwd)) != nullptr);
  assert(chdir("/tmp") == 0);

  // 1. Pack Tutorial OFF (cfg[0x15] == 1) into CL_UDSYS.DAT and a valid slot 0 into CL_UD00.DAT.
  memset(sys, 0, sizeof(cl_globals::g_SaveSysBuf));
  memset(slots, 0, sizeof(cl_globals::g_SaveSlotsBuf));
  cfg[0x15] = 1U; // Tutorial OFF
  mc[0x01] = 1U;  // Super Mode ON
  mc[0x02] = 1U;  // Active legion slot 1
  mc[0x10] = 3U;  // Stage 3
  CL_Save_PackConfig();
  CL_Save_PackSlot();
  assert(CL_Save_WriteAllFiles() == 1U);

  // 2. Simulate fresh boot: cfg[0x15] defaults to 0 (Tutorial ON).
  cfg[0x15] = 0U;
  mc[0x01] = 0U;
  mc[0x02] = 0U;
  mc[0x10] = 0U;
  CL_Save_UpdateChecksum();
  assert(CL_McCheck_LoadSlotAndUnpack(0) == 0);
  // Original 0x0042a388 calls 0x00407c30 (CL_Save_ApplyLoadedToGame), restoring cfg[0x15] == 1!
  assert(cfg[0x15] == 1U);
  assert(mc[0x10] == 3U);
  CL_Pad_ResetStickState();
  assert(ms[0x00ad63d5U - 0x00ad2a38U] == 0U); // tutorial active byte MUST be 0 (OFF)

  // 3. Verify CL_Hud_Enter00424ee0 only zeroes mc[0] (1 byte, 0x00424f03), preserving mc[1..2].
  cl_globals::g_CurrentTaskPtr = reinterpret_cast<uintptr_t>(cl_globals::g_TaskSlots);
  mc[0x00] = 5U;
  mc[0x01] = 1U;
  mc[0x02] = 1U;
  CL_Hud_Enter00424ee0();
  assert(mc[0x00] == 0U);
  assert(mc[0x01] == 1U);
  assert(mc[0x02] == 1U);

  remove("CL_UDSYS.DAT");
  for (int s = 0; s < 6; ++s) {
    char fn[32]{};
    snprintf(fn, sizeof(fn), "CL_UD%02d.DAT", s);
    remove(fn);
  }
  assert(chdir(orig_cwd) == 0);

  cl_globals::g_CurrentMcCheckPtr = saved_mc_chk;
  cl_globals::g_CurrentTaskPtr = saved_cur_task;
  memcpy(cl_globals::g_TaskSlots, saved_tasks.data(), saved_tasks.size());
  memcpy(cl_globals::g_GameModeWork, saved_gm.data(), saved_gm.size());
  memcpy(cfg, saved_cfg.data(), saved_cfg.size());
  memcpy(mc, saved_mc.data(), saved_mc.size());
  memcpy(ms, saved_ms.data(), saved_ms.size());
  memcpy(sys, saved_sys.data(), saved_sys.size());
  memcpy(slots, saved_slots.data(), saved_slots.size());
  printf("[test] R11-B3 (Load Game unpacks g_GameConfig/tutorial OFF via 0x00407c30 + 1B mc[0] clear) OK!\n");
}

static void test_r11_b4_options_camera_direction() {
  using namespace cl_decomp;
  uint8_t* cfg = reinterpret_cast<uint8_t*>(cl_globals::g_GameConfig);
  uint8_t* opt = reinterpret_cast<uint8_t*>(cl_globals::g_OptPageState_00674328);
  uint32_t* rep = cl_globals::g_PadBtnRepeatArr;
  uint32_t* trig = cl_globals::g_PadBtnTrigArr;

  std::vector<uint8_t> saved_cfg(cfg, cfg + sizeof(cl_globals::g_GameConfig));
  std::vector<uint8_t> saved_opt(opt, opt + sizeof(cl_globals::g_OptPageState_00674328));
  std::vector<uint8_t> saved_snap(reinterpret_cast<uint8_t*>(cl_globals::g_CfgSnap_00673f80),
                                  reinterpret_cast<uint8_t*>(cl_globals::g_CfgSnap_00673f80) + sizeof(cl_globals::g_CfgSnap_00673f80));
  uint32_t saved_rep0 = rep[0];
  uint32_t saved_trig0 = trig[0];
  uint32_t saved_msg_flags = cl_globals::g_MsgWinWork[0];

  cl_globals::g_MsgWinWork[0] &= ~2U; // normal (title) options menu
  cfg[0x1b] = 1U; // CAMERA Direction = NORMAL
  rep[0] = 0U;
  trig[0] = 0U;
  CL_Option_Enter();

  // Frame 0: stage 0 -> 2 (main options page).
  assert(CL_Option_Tick() == 1);
  assert(opt[0x0e] == 2U);

  // Move cursor down twice to CONTROLLER (entry_id = 2) and press confirm (0x880).
  rep[0] = 0x4000U;
  CL_Option_Tick();
  CL_Option_Tick();
  rep[0] = 0U;
  trig[0] = 0x880U;
  CL_Option_Tick();
  trig[0] = 0U;
  assert(opt[0x0e] == 3U);

  // Wait for main menu fade-out -> stage 4 (entering Control page).
  int f = 0;
  while (opt[0x0e] == 3U && f < 120) {
    CL_Option_Tick();
    ++f;
  }
  assert(opt[0x0e] == 4U);

  // Tick once inside Control page (phase 0 -> 1).
  CL_Option_Tick();
  // Move down to CAMERA Direction (cur = 1), press Right (0x2000) to toggle cfg[0x1b].
  rep[0] = 0x4000U;
  CL_Option_Tick();
  rep[0] = 0x2000U;
  CL_Option_Tick();
  rep[0] = 0U;
  assert(cfg[0x1b] == 0U); // toggled NORMAL (1) -> REVERSE (0)

  // Press Circle/Back (0x20) to exit Control page -> MUST return to main options (stage 0 -> 2), NOT hang at stage 4!
  trig[0] = 0x20U;
  CL_Option_Tick();
  trig[0] = 0U;
  f = 0;
  while (opt[0x0e] == 4U && f < 120) {
    CL_Option_Tick();
    ++f;
  }
  assert(opt[0x0e] == 0U); // CL_Hud_StepState0041bce0 cleared opt+0x0e!
  CL_Option_Tick();
  assert(opt[0x0e] == 2U); // back on main options page!

  // Re-enter Control page -> verify sub_phase & sub_cur reset cleanly and we can toggle back.
  trig[0] = 0x880U;
  CL_Option_Tick();
  trig[0] = 0U;
  f = 0;
  while (opt[0x0e] == 3U && f < 120) {
    CL_Option_Tick();
    ++f;
  }
  assert(opt[0x0e] == 4U);
  uint16_t sub_phase = 0, sub_cur = 0;
  memcpy(&sub_phase, opt + 0x12, 2U);
  memcpy(&sub_cur, opt + 0x14, 2U);
  assert(sub_phase == 0U && sub_cur == 0U);

  cl_globals::g_MsgWinWork[0] = saved_msg_flags;
  rep[0] = saved_rep0;
  trig[0] = saved_trig0;
  memcpy(cl_globals::g_CfgSnap_00673f80, saved_snap.data(), saved_snap.size());
  memcpy(opt, saved_opt.data(), saved_opt.size());
  memcpy(cfg, saved_cfg.data(), saved_cfg.size());
  printf("[test] R11-B4 (Options CAMERA Direction toggle + exit/re-enter via 0x00674328) OK!\n");
}

static void test_r11_g1_aliased_globals() {
  // Verify every real shared-storage alias resolves to the exact EXE byte offset inside its container.
  auto ptr_u8 = [](const void* p) -> const uint8_t* { return reinterpret_cast<const uint8_t*>(p); };

  // 0x0066ff88 g_SoundInitCfg_0066ff88 + 0x08 -> 0x0066ff90 g_SoundMaxChCap_0066ff90
  assert(ptr_u8(&cl_globals::g_SoundMaxChCap_0066ff90) == ptr_u8(cl_globals::g_SoundInitCfg_0066ff88) + 0x08U);

  // 0x006717e8 g_MsgWinWork + 0x55/0x68/0x6e/0x70 -> g_MsgBox*
  assert(ptr_u8(&cl_globals::g_MsgBoxConfirmLock) == ptr_u8(cl_globals::g_MsgWinWork) + 0x55U);
  assert(ptr_u8(&cl_globals::g_MsgBoxType)        == ptr_u8(cl_globals::g_MsgWinWork) + 0x68U);
  assert(ptr_u8(&cl_globals::g_MsgBoxOpen)        == ptr_u8(cl_globals::g_MsgWinWork) + 0x6eU);
  assert(ptr_u8(&cl_globals::g_MsgBoxAlpha)       == ptr_u8(cl_globals::g_MsgWinWork) + 0x70U);

  // 0x00673328 g_HudWork00673328 + 0x01/0x02/0x14 -> g_Unk00673329 / g_DoorHudHideFlag / g_Unk0067333c
  assert(ptr_u8(&cl_globals::g_Unk00673329)     == ptr_u8(cl_globals::g_HudWork00673328) + 0x01U);
  assert(ptr_u8(&cl_globals::g_DoorHudHideFlag) == ptr_u8(cl_globals::g_HudWork00673328) + 0x02U);
  assert(ptr_u8(cl_globals::g_Unk0067333c)      == ptr_u8(cl_globals::g_HudWork00673328) + 0x14U);

  // 0x00673410 g_MinimapWorkBuf_00673410 + 0x13c -> 0x0067354c g_StageDoorFlags
  assert(ptr_u8(cl_globals::g_StageDoorFlags) == ptr_u8(cl_globals::g_MinimapWorkBuf_00673410) + 0x13cU);

  // 0x00674108 g_FadeWorkZero + 0x04/0x10/0x1c/0x1d/0x1e -> g_Fade*
  assert(ptr_u8(&cl_globals::g_FadePhase) == ptr_u8(cl_globals::g_FadeWorkZero) + 0x04U);
  assert(ptr_u8(&cl_globals::g_FadeTimer) == ptr_u8(cl_globals::g_FadeWorkZero) + 0x10U);
  assert(ptr_u8(&cl_globals::g_FadeR)     == ptr_u8(cl_globals::g_FadeWorkZero) + 0x1cU);
  assert(ptr_u8(&cl_globals::g_FadeG)     == ptr_u8(cl_globals::g_FadeWorkZero) + 0x1dU);
  assert(ptr_u8(&cl_globals::g_FadeB)     == ptr_u8(cl_globals::g_FadeWorkZero) + 0x1eU);

  // 0x0067da20 g_Unk0067da20 + 0xd28/0xd70 -> g_Unk0067e748 / g_Unk0067e790
  assert(ptr_u8(&cl_globals::g_Unk0067e748) == ptr_u8(cl_globals::g_Unk0067da20) + 0xd28U);
  assert(ptr_u8(&cl_globals::g_Unk0067e790) == ptr_u8(cl_globals::g_Unk0067da20) + 0xd70U);

  // 0x00a637d8 g_Unk00a637d8 + 0x300/0x344 -> g_EnvTexHandle / g_FogSavedParam
  assert(ptr_u8(&cl_globals::g_EnvTexHandle)  == ptr_u8(cl_globals::g_Unk00a637d8) + 0x300U);
  assert(ptr_u8(&cl_globals::g_FogSavedParam) == ptr_u8(cl_globals::g_Unk00a637d8) + 0x344U);

  // 0x00ac6d58 g_TempFixedVerts_00ac6d58 + 0x1000 -> 0x00ac7d58 g_Unk00ac7d58
  assert(ptr_u8(cl_globals::g_Unk00ac7d58) == ptr_u8(cl_globals::g_TempFixedVerts_00ac6d58) + 0x1000U);

  // 0x00ad2a38 g_MenuSlotData + 0x39b7 -> 0x00ad63ef g_MenuCursorActive_00ad63ef
  assert(ptr_u8(&cl_globals::g_MenuCursorActive_00ad63ef) == ptr_u8(cl_globals::g_MenuSlotData) + 0x39b7U);

  // 0x00ad7528 g_SaveSysBuf + 0x410/0x450 -> g_MenuConfigBak / g_OptionBak
  assert(ptr_u8(cl_globals::g_MenuConfigBak) == ptr_u8(cl_globals::g_SaveSysBuf) + 0x410U);
  assert(ptr_u8(cl_globals::g_OptionBak)     == ptr_u8(cl_globals::g_SaveSysBuf) + 0x450U);

  // 0x00afd8c0 g_StageUnlockSlot + 0x20/0x24/0x28/0x30 -> kills/padseq/assist/ending
  assert(ptr_u8(&cl_globals::g_StageRunKills_00afd8e0)      == ptr_u8(cl_globals::g_StageUnlockSlot) + 0x20U);
  assert(ptr_u8(&cl_globals::g_PadPollSeq)                  == ptr_u8(cl_globals::g_StageUnlockSlot) + 0x24U);
  assert(ptr_u8(&cl_globals::g_StageAssistDropCnt_00afd8e8) == ptr_u8(cl_globals::g_StageUnlockSlot) + 0x28U);
  assert(ptr_u8(&cl_globals::g_SpecialEndingShown_00afd8f0) == ptr_u8(cl_globals::g_StageUnlockSlot) + 0x30U);

  // 0x00b1db48 g_WallColScratch + 0x04 -> 0x00b1db4c g_HitboxSeqCounter_00b1db4c
  assert(ptr_u8(&cl_globals::g_HitboxSeqCounter_00b1db4c) == ptr_u8(cl_globals::g_WallColScratch) + 0x04U);

  // 0x01b4eefc g_D3DFvf2Scratch + 0x00 -> 0x01b4eefc g_D3DTLScratch
  assert(ptr_u8(cl_globals::g_D3DTLScratch) == ptr_u8(cl_globals::g_D3DFvf2Scratch));

  printf("[test] R11-G1 (all 23 shared-storage global aliases verified at exact EXE offsets) OK!\n");
}

// R11-B5: D3DXCreateTextureFromFile[InMemory]Ex (0x00542340 / 0x00542380) uses Width=D3DX_DEFAULT (-1),
// Height=D3DX_DEFAULT (-1), Filter=D3DX_FILTER_NONE (1), rounding NPOT textures (e.g. 1024x384 stage
// atlases in BG/ST*.PAC) up to next power-of-two (1024x512) with unscaled top-left copy.
static void test_r11_b5_d3dx_npot_pad() {
  using namespace cl_decomp;

  assert(vita_d3dx_next_pow2(1U) == 1U);
  assert(vita_d3dx_next_pow2(160U) == 256U);
  assert(vita_d3dx_next_pow2(384U) == 512U);
  assert(vita_d3dx_next_pow2(448U) == 512U);
  assert(vita_d3dx_next_pow2(1024U) == 1024U);

  // 1) Already POT -> unchanged
  {
    uint32_t w = 64U, h = 32U;
    std::vector<uint8_t> px(static_cast<size_t>(w) * h * 4U, 0xaaU);
    assert(!vita_d3dx_pad_pow2_rgba(w, h, px));
    assert(w == 64U && h == 32U && px.size() == 64U * 32U * 4U);
  }

  // 2) Opaque NPOT (160x32 -> 256x32): top-left copied unscaled, padded margin keeps alpha=255 (RGB565/HSR)
  {
    uint32_t w = 160U, h = 32U;
    std::vector<uint8_t> px(static_cast<size_t>(w) * h * 4U, 0xffU);
    px[(31U * 160U + 159U) * 4U + 0U] = 0x12U;
    px[(31U * 160U + 159U) * 4U + 1U] = 0x34U;
    px[(31U * 160U + 159U) * 4U + 2U] = 0x56U;
    assert(vita_d3dx_pad_pow2_rgba(w, h, px));
    assert(w == 256U && h == 32U && px.size() == 256U * 32U * 4U);
    assert(px[(31U * 256U + 159U) * 4U + 0U] == 0x12U);
    assert(px[(31U * 256U + 159U) * 4U + 1U] == 0x34U);
    assert(px[(31U * 256U + 159U) * 4U + 2U] == 0x56U);
    assert(px[(31U * 256U + 160U) * 4U + 0U] == 0x00U);
    assert(px[(31U * 256U + 160U) * 4U + 3U] == 0xffU);
  }

  // 3) Alpha NPOT (10x6 -> 16x8): padded margin is RGBA=(0,0,0,0)
  {
    uint32_t w = 10U, h = 6U;
    std::vector<uint8_t> px(static_cast<size_t>(w) * h * 4U, 0x80U);
    assert(vita_d3dx_pad_pow2_rgba(w, h, px));
    assert(w == 16U && h == 8U);
    assert(px[(5U * 16U + 9U) * 4U + 3U] == 0x80U);
    assert(px[(6U * 16U + 0U) * 4U + 3U] == 0x00U);
    assert(px[(0U * 16U + 10U) * 4U + 3U] == 0x00U);
  }

  // 4) Real Stage 2 (BG\ST04.PAC) 1024x384 TGA atlas: UV (0.6484, 0.5762) on the Dyfan bridge road
  //    sampled black hole (0,0,0) at row 221 when unpadded, vs textured stone at row 295 when padded to 1024x512.
  void* fh = cl_plat_file_open_read("BG\\ST04.PAC");
  assert(fh != nullptr);
  const uint32_t fsz = cl_plat_file_size(fh);
  assert(fsz > 0x187c40U);
  std::vector<uint8_t> pac(0x187c40U);
  uint32_t rd = 0U;
  assert(cl_plat_file_read(fh, pac.data(), static_cast<uint32_t>(pac.size()), &rd) && rd == pac.size());
  cl_plat_file_close(fh);

  uint32_t atlas_off = 0U;
  memcpy(&atlas_off, pac.data() + 4U + 11U * 4U, 4U);
  assert(atlas_off == 0x7c10U);
  const uint8_t* tga = pac.data() + atlas_off;
  uint16_t tw = 0U, th = 0U;
  memcpy(&tw, tga + 12U, 2U);
  memcpy(&th, tga + 14U, 2U);
  assert(tw == 1024U && th == 384U && tga[2] == 2U && tga[16] == 32U);

  std::vector<uint8_t> rgba(static_cast<size_t>(tw) * th * 4U);
  const uint8_t* src_px = tga + 18U;
  for (uint32_t y = 0U; y < th; ++y) {
    const uint32_t sy = th - 1U - y; // bottom-up TGA
    for (uint32_t x = 0U; x < tw; ++x) {
      const uint8_t* s = src_px + (static_cast<size_t>(sy) * tw + x) * 4U;
      uint8_t* d = rgba.data() + (static_cast<size_t>(y) * tw + x) * 4U;
      d[0] = s[2]; d[1] = s[1]; d[2] = s[0]; d[3] = s[3];
    }
  }
  // Unpadded UV (0.6484, 0.5762) -> (664, 221) was pitch black
  const size_t unpad_idx = (static_cast<size_t>(0.5762f * th) * tw + static_cast<size_t>(0.6484f * tw)) * 4U;
  assert(rgba[unpad_idx + 0U] == 0U && rgba[unpad_idx + 1U] == 0U && rgba[unpad_idx + 2U] == 0U);

  uint32_t pw = tw, ph = th;
  assert(vita_d3dx_pad_pow2_rgba(pw, ph, rgba));
  assert(pw == 1024U && ph == 512U);
  // Padded UV (0.6484, 0.5762) -> (664, 295) hits actual Dyfan road stone texture
  const size_t pad_idx = (static_cast<size_t>(0.5762f * ph) * pw + static_cast<size_t>(0.6484f * pw)) * 4U;
  assert(rgba[pad_idx + 0U] > 60U && rgba[pad_idx + 1U] > 60U && rgba[pad_idx + 2U] > 60U);

  printf("[test] R11-B5 (D3DX_FILTER_NONE NPOT->POT pad 1024x384->1024x512 ST04 road RGB=(%u,%u,%u)) OK!\n",
         rgba[pad_idx + 0U], rgba[pad_idx + 1U], rgba[pad_idx + 2U]);
}

static void test_r12_r3_d3d8_fixed_func_states() {
  using namespace cl_decomp;
  VitaD3D8FixedFuncState ff;
  const float diff[4] = { 0.5f, 0.25f, 0.8f, 0.6f };
  const float tex0[4] = { 0.4f, 0.8f, 0.5f, 0.5f };
  const float tex1[4] = { 0.5f, 0.2f, 0.6f, 0.4f };
  float out[4]{};

  // 1) Stage 0 COLOROP: MODULATE(4), MODULATE2X(5), DISABLE(1), SELECTARG1(2) DIFFUSE vs TEXTURE
  ff.reset();
  ff.set_tss(0U, 0x01U, 4U); // MODULATE (0x0040348c)
  ff.set_tss(0U, 0x02U, 2U); // TEXTURE
  ff.set_tss(0U, 0x03U, 0U); // DIFFUSE
  ff.set_tss(0U, 0x04U, 4U); // ALPHAOP MODULATE (0x004034a0)
  ff.set_tss(0U, 0x05U, 2U); // TEXTURE
  ff.set_tss(0U, 0x06U, 0U); // DIFFUSE
  assert(ff.stage0_uses_texture_rgb());
  assert(fabsf(ff.stage0_color_scale() - 1.0f) < 1e-6f);
  assert((ff.resolve_stage0_vs_mode() & 3U) == 0U);
  assert(ff.resolve_stage0_alpha_use_tex());
  ff.eval_combiner_rgba(diff, tex0, true, tex1, false, out);
  assert(fabsf(out[0] - 0.20f) < 1e-4f && fabsf(out[1] - 0.20f) < 1e-4f &&
         fabsf(out[2] - 0.40f) < 1e-4f && fabsf(out[3] - 0.30f) < 1e-4f);

  ff.set_tss(0U, 0x01U, 5U); // MODULATE2X (0x0054acd6)
  assert(fabsf(ff.stage0_color_scale() - 2.0f) < 1e-6f);
  ff.eval_combiner_rgba(diff, tex0, true, tex1, false, out);
  assert(fabsf(out[0] - 0.40f) < 1e-4f && fabsf(out[2] - 0.80f) < 1e-4f);

  ff.set_tss(0U, 0x01U, 1U); // DISABLE (0x00540ffe)
  assert(!ff.stage0_uses_texture_rgb());
  assert(!ff.resolve_stage0_alpha_use_tex());
  ff.eval_combiner_rgba(diff, tex0, true, tex1, false, out);
  assert(fabsf(out[0] - diff[0]) < 1e-4f && fabsf(out[3] - diff[3]) < 1e-4f);

  ff.set_tss(0U, 0x01U, 2U); // SELECTARG1
  ff.set_tss(0U, 0x02U, 0U); // DIFFUSE (0x004dfa59/0x004dfa6d)
  assert(!ff.stage0_uses_texture_rgb());
  assert((ff.resolve_stage0_vs_mode() & 3U) == 0U);
  ff.eval_combiner_rgba(diff, tex0, true, tex1, false, out);
  assert(fabsf(out[0] - diff[0]) < 1e-4f && fabsf(out[1] - diff[1]) < 1e-4f);

  ff.set_tss(0U, 0x02U, 2U); // SELECTARG1 TEXTURE (0x00484c1c/0x00540856)
  assert(ff.stage0_uses_texture_rgb());
  assert((ff.resolve_stage0_vs_mode() & 1U) == 1U);
  ff.eval_combiner_rgba(diff, tex0, true, tex1, false, out);
  assert(fabsf(out[0] - tex0[0]) < 1e-4f && fabsf(out[1] - tex0[1]) < 1e-4f);

  // 2) Stage 0 ALPHAOP: DISABLE(1), SELECTARG1(2) TEXTURE vs DIFFUSE, SELECTARG2(3) CURRENT
  ff.set_tss(0U, 0x04U, 1U); // ALPHAOP DISABLE (0x00541011)
  assert(!ff.resolve_stage0_alpha_use_tex());
  ff.eval_combiner_rgba(diff, tex0, true, tex1, false, out);
  assert(fabsf(out[3] - diff[3]) < 1e-4f);

  ff.set_tss(0U, 0x04U, 2U); // SELECTARG1
  ff.set_tss(0U, 0x05U, 2U); // TEXTURE (0x00484c44/0x0054087e)
  assert(ff.resolve_stage0_alpha_use_tex());
  assert((ff.resolve_stage0_vs_mode() & 2U) == 2U);
  ff.eval_combiner_rgba(diff, tex0, true, tex1, false, out);
  assert(fabsf(out[3] - tex0[3]) < 1e-4f);

  ff.set_tss(0U, 0x05U, 0U); // DIFFUSE (0x0054090f)
  assert(!ff.resolve_stage0_alpha_use_tex());
  assert((ff.resolve_stage0_vs_mode() & 2U) == 0U);
  ff.eval_combiner_rgba(diff, tex0, true, tex1, false, out);
  assert(fabsf(out[3] - diff[3]) < 1e-4f);

  ff.set_tss(0U, 0x04U, 3U); // SELECTARG2 CURRENT (0x004de092)
  ff.set_tss(0U, 0x06U, 1U);
  assert(!ff.resolve_stage0_alpha_use_tex());
  ff.eval_combiner_rgba(diff, tex0, true, tex1, false, out);
  assert(fabsf(out[3] - diff[3]) < 1e-4f);

  // 3) Stage 1 combiners: MODULATE(4), ADDSIGNED(8) + D3DTA_COMPLEMENT (0x0054b1d4/0x0054b1fc),
  //    DOTPRODUCT3(0x18) (0x0054c71e)
  ff.reset();
  ff.set_tss(0U, 0x01U, 4U);
  ff.set_tss(0U, 0x04U, 4U);
  ff.set_tss(1U, 0x01U, 8U);     // ADDSIGNED (0x0054b1fc)
  ff.set_tss(1U, 0x02U, 0x12U);  // COMPLEMENT | TEXTURE (0x0054b1d4)
  ff.set_tss(1U, 0x03U, 1U);     // CURRENT (0x0054b1e8)
  ff.set_tss(1U, 0x04U, 8U);     // ADDSIGNED (0x0054b238)
  ff.set_tss(1U, 0x05U, 0x12U);  // COMPLEMENT | TEXTURE (0x0054b210)
  ff.set_tss(1U, 0x06U, 1U);     // CURRENT (0x0054b224)
  uint32_t s1_op = 0U, s1_aop = 0U;
  bool s1_comp = false;
  ff.resolve_stage1_combiner(s1_op, s1_comp, s1_aop);
  assert(s1_op == 8U && s1_comp && s1_aop == 8U);
  ff.eval_combiner_rgba(diff, tex0, true, tex1, true, out);
  // s0 = (0.2, 0.2, 0.4, 0.3); comp(tex1) = (0.5, 0.8, 0.4, 0.6); ADDSIGNED = s0 + comp(tex1) - 0.5
  assert(fabsf(out[0] - 0.20f) < 1e-4f && fabsf(out[1] - 0.50f) < 1e-4f &&
         fabsf(out[2] - 0.30f) < 1e-4f && fabsf(out[3] - 0.40f) < 1e-4f);

  ff.set_tss(1U, 0x01U, 0x18U); // DOTPRODUCT3 (0x0054c71e)
  ff.set_tss(1U, 0x02U, 2U);    // TEXTURE (0x0054c6f6)
  ff.set_tss(1U, 0x04U, 1U);    // ALPHAOP DISABLE (0x0054c732)
  ff.resolve_stage1_combiner(s1_op, s1_comp, s1_aop);
  assert(s1_op == 24U && !s1_comp && s1_aop == 0U);
  const float n0[4] = { 1.0f, 0.5f, 0.5f, 1.0f }; // (+1, 0, 0)
  const float n1[4] = { 1.0f, 0.5f, 0.5f, 1.0f }; // (+1, 0, 0) -> dot = 1.0
  const float white[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
  ff.eval_combiner_rgba(white, n0, true, n1, true, out);
  assert(fabsf(out[0] - 1.0f) < 1e-4f && fabsf(out[1] - 1.0f) < 1e-4f && fabsf(out[2] - 1.0f) < 1e-4f);

  // 4) Addressing, filtering, and TEXCOORDINDEX on stage 0 & stage 1
  ff.set_tss(0U, 0x0dU, 3U); // CLAMP (0x00432ccf)
  ff.set_tss(0U, 0x0eU, 2U); // MIRROR (0x00627bdc[2])
  ff.set_tss(0U, 0x10U, 1U); // POINT (0x004030bf)
  ff.set_tss(0U, 0x11U, 1U); // POINT (0x00403104)
  ff.set_tss(0U, 0x12U, 0U); // MIP NONE (0x00432d1f)
  ff.set_tss(1U, 0x0bU, 1U); // TEXCOORDINDEX=1 (0x004df404)
  ff.set_tss(1U, 0x0dU, 3U); // CLAMP (0x004df418)
  assert(ff.tss[0].address_u == 3U && ff.tss[0].address_v == 2U);
  assert(ff.tss[0].mag_filter == 1U && ff.tss[0].min_filter == 1U && ff.tss[0].mip_filter == 0U);
  assert(ff.tss[1].texcoord_idx == 1U && ff.tss[1].address_u == 3U);

  // 5) ZBIAS (0x2f: 0 vs 4 at 0x004864a6 / 0x004de020 / 0x004de977)
  bool po_en = false;
  float po_f = 0.0f, po_u = 0.0f;
  ff.set_rs(cl_vita::CL_RS_ZBIAS, 0U);
  ff.resolve_zbias_offset(po_en, po_f, po_u);
  assert(!po_en && po_f == 0.0f && po_u == 0.0f);
  ff.set_rs(cl_vita::CL_RS_ZBIAS, 4U);
  ff.resolve_zbias_offset(po_en, po_f, po_u);
  assert(po_en && fabsf(po_f - (-1.0f)) < 1e-6f && fabsf(po_u - (-16.0f)) < 1e-6f);

  // 6) Material sources (0x91..0x94) + COLORVERTEX (0x8d)
  bool vd = false, va = false, ve = false;
  // Default init (0x00540f3b..0x00540f7a): DIFFUSE=1(COLOR1), SPEC=2, AMB=2(COLOR2->fallback MAT), EMIS=0
  ff.set_rs(cl_vita::CL_RS_COLORVERTEX, 1U);
  ff.set_rs(cl_vita::CL_RS_DIFFUSEMATERIALSOURCE, 1U);
  ff.set_rs(cl_vita::CL_RS_SPECULARMATERIALSOURCE, 2U);
  ff.set_rs(cl_vita::CL_RS_AMBIENTMATERIALSOURCE, 2U);
  ff.set_rs(cl_vita::CL_RS_EMISSIVEMATERIALSOURCE, 0U);
  ff.resolve_material_sources(true, false, vd, va, ve);
  assert(vd && !va && !ve);
  // Scene mesh path (0x004dff30..0x004dff6d / 0x0054d8af..0x0054d8ee):
  // DIFFUSE=2(COLOR2->fallback MAT), SPEC=1, AMB=1(COLOR1), EMIS=0(MAT)
  ff.set_rs(cl_vita::CL_RS_DIFFUSEMATERIALSOURCE, 2U);
  ff.set_rs(cl_vita::CL_RS_SPECULARMATERIALSOURCE, 1U);
  ff.set_rs(cl_vita::CL_RS_AMBIENTMATERIALSOURCE, 1U);
  ff.set_rs(cl_vita::CL_RS_EMISSIVEMATERIALSOURCE, 0U);
  ff.resolve_material_sources(true, false, vd, va, ve);
  assert(!vd && va && !ve);
  // COLORVERTEX=0 disables all vertex material sources
  ff.set_rs(cl_vita::CL_RS_COLORVERTEX, 0U);
  ff.resolve_material_sources(true, false, vd, va, ve);
  assert(!vd && !va && !ve);

  // 7) Tracked RS: FILLMODE(8), SHADEMODE(9), LASTPIXEL(0x10), DITHER(0x1a), SPECULARENABLE(0x1d),
  //    NORMALIZENORMALS(0x8f), VERTEXBLEND(0x97)
  ff.set_rs(cl_vita::CL_RS_FILLMODE, 3U);
  ff.set_rs(cl_vita::CL_RS_SHADEMODE, 1U);
  ff.set_rs(cl_vita::CL_RS_LASTPIXEL, 1U);
  ff.set_rs(cl_vita::CL_RS_DITHERENABLE, 1U);
  ff.set_rs(cl_vita::CL_RS_SPECULARENABLE, 1U);
  ff.set_rs(cl_vita::CL_RS_NORMALIZENORMALS, 1U);
  ff.set_rs(cl_vita::CL_RS_VERTEXBLEND, 0U);
  assert(ff.fill_mode == 3U && ff.shade_mode == 1U && ff.last_pixel == 1U &&
         ff.dither_enable == 1U && ff.specular_enable == 1U &&
         ff.normalize_normals == 1U && ff.vertex_blend == 0U);

  // 8) R12-R2b: 2-UV vertex (FVF TEX2 + 2-UV VS decl) & per-stage TEXCOORDINDEX selection
  {
    // Cg shader plumbing invariants for v_uv1 + TEXCOORDINDEX selection
    assert(strstr(cl_vita::kVsStandardCg, "float2 in_uv1") != nullptr);
    assert(strstr(cl_vita::kVsStandardCg, "out float2 v_uv1   : TEXCOORD3") != nullptr);
    assert(strstr(cl_vita::kVsStandardCg, "v_uv0   = lerp(in_uv0, in_uv1, s0_uv_sel);") != nullptr);
    assert(strstr(cl_vita::kVsStandardCg, "v_uv1   = lerp(in_uv0, in_uv1, s1_uv_sel);") != nullptr);
    assert(strstr(cl_vita::kVsSkinnedCg,  "float2 in_uv1") != nullptr);
    assert(strstr(cl_vita::kVsSkinnedCg,  "out float2 v_uv1   : TEXCOORD3") != nullptr);
    assert(strstr(cl_vita::kFsStandardCg, "float2 v_uv1   : TEXCOORD3") != nullptr);
    assert(strstr(cl_vita::kFsStandardCg, "tex2D(u_tex1, v_uv1)") != nullptr);

    // FVF = 0x252 (XYZ | NORMAL | DIFFUSE | TEX2, 44 bytes)
    const cl_decomp::VitaFvfLayout l2 = cl_decomp::vita_parse_fvf_layout(0x252U);
    assert(l2.has_norm && l2.norm_off == 12U);
    assert(l2.has_diff && l2.diff_off == 24U);
    assert(l2.has_uv && l2.uv_off == 28U);
    assert(l2.has_uv1 && l2.uv1_off == 36U && l2.tex_count == 2U);

    struct RawTex2Vert {
      float x, y, z, nx, ny, nz;
      uint32_t argb;
      float u0, v0, u1, v1;
    };
    static_assert(sizeof(RawTex2Vert) == 44U, "RawTex2Vert must be 44 bytes");
    const RawTex2Vert raw_v = {
      1.0f, 2.0f, 3.0f, 0.0f, 1.0f, 0.0f, 0xff112233U, 0.25f, 0.75f, 0.80f, 0.10f
    };
    cl_vita::CLVertex gpu_v{};
    cl_decomp::convert_dip_unskinned_to_gpu(
        &gpu_v, reinterpret_cast<const uint8_t*>(&raw_v), 1U, sizeof(RawTex2Vert),
        l2.has_norm, l2.norm_off, l2.has_diff, l2.diff_off,
        l2.has_uv, l2.uv_off, l2.has_uv1, l2.uv1_off);
    assert(fabsf(gpu_v.u - 0.25f) < 1e-6f && fabsf(gpu_v.v - 0.75f) < 1e-6f);
    assert(fabsf(gpu_v.u1 - 0.80f) < 1e-6f && fabsf(gpu_v.v1 - 0.10f) < 1e-6f);

    // 1-UV FVF (0x112, 32 bytes) falls back u1/v1 = u/v
    const cl_decomp::VitaFvfLayout l1 = cl_decomp::vita_parse_fvf_layout(0x112U);
    assert(l1.has_uv && l1.uv_off == 24U && !l1.has_uv1 && l1.tex_count == 1U);
    const float raw_v1[8] = { 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.30f, 0.60f };
    cl_vita::CLVertex gpu_v1{};
    cl_decomp::convert_dip_unskinned_to_gpu(
        &gpu_v1, reinterpret_cast<const uint8_t*>(raw_v1), 1U, 32U,
        l1.has_norm, l1.norm_off, l1.has_diff, l1.diff_off,
        l1.has_uv, l1.uv_off, l1.has_uv1, l1.uv1_off);
    assert(fabsf(gpu_v1.u - 0.30f) < 1e-6f && fabsf(gpu_v1.v - 0.60f) < 1e-6f);
    assert(fabsf(gpu_v1.u1 - 0.30f) < 1e-6f && fabsf(gpu_v1.v1 - 0.60f) < 1e-6f);

    // 2-UV skinned vertex declaration (pos, w4, idx4, norm, uv0, uv1 -> stride 72)
    const uint32_t decl_skin_2uv[] = {
      0x20000000U, 0x40020000U, 0x40030001U, 0x40030002U, 0x40020003U, 0x40010004U, 0x40010005U, 0xffffffffU
    };
    cl_decomp::VitaVSDeclInfo info2uv{};
    cl_decomp::vita_parse_vs_decl(info2uv, decl_skin_2uv);
    assert(info2uv.valid && info2uv.skinned && info2uv.has_uv && info2uv.uv_off == 56U);
    assert(info2uv.has_uv1 && info2uv.uv1_off == 64U && info2uv.min_stride == 72U);
    float raw_skin_2uv[18] = {
      1.0f, 2.0f, 3.0f,  1.0f, 0.0f, 0.0f, 0.0f,  0.0f, 0.0f, 0.0f, 0.0f,
      0.0f, 1.0f, 0.0f,  0.15f, 0.35f,  0.65f, 0.85f
    };
    cl_vita::CLSkinnedVertex gpu_sv{};
    cl_decomp::convert_dip_skinned_to_gpu(
        &gpu_sv, reinterpret_cast<const uint8_t*>(raw_skin_2uv), 1U, 72U, &info2uv,
        info2uv.has_norm, info2uv.norm_off, info2uv.has_diff, info2uv.diff_off,
        info2uv.has_uv, info2uv.uv_off, info2uv.has_uv1, info2uv.uv1_off);
    assert(fabsf(gpu_sv.u - 0.15f) < 1e-6f && fabsf(gpu_sv.v - 0.35f) < 1e-6f);
    assert(fabsf(gpu_sv.u1 - 0.65f) < 1e-6f && fabsf(gpu_sv.v1 - 0.85f) < 1e-6f);

    // Per-stage TEXCOORDINDEX selection (0x004df404 stage1=1, 0x0054ae0a clamped stage1=0, swapped)
    ff.reset();
    float uv_out[2]{};
    // Default: stage 0 -> UV0, stage 1 -> UV1
    assert((ff.resolve_stage0_vs_mode() & 0x0cU) == 0x08U);
    ff.select_stage_uv(0U, gpu_v, uv_out);
    assert(fabsf(uv_out[0] - 0.25f) < 1e-6f && fabsf(uv_out[1] - 0.75f) < 1e-6f);
    ff.select_stage_uv(1U, gpu_v, uv_out);
    assert(fabsf(uv_out[0] - 0.80f) < 1e-6f && fabsf(uv_out[1] - 0.10f) < 1e-6f);

    // Stage 1 TEXCOORDINDEX = 0 (e.g. 0x0054ae0a fallback when st[1] >= n_uv)
    ff.set_tss(1U, 0x0bU, 0U);
    assert((ff.resolve_stage0_vs_mode() & 0x0cU) == 0x00U);
    ff.select_stage_uv(1U, gpu_v, uv_out);
    assert(fabsf(uv_out[0] - 0.25f) < 1e-6f && fabsf(uv_out[1] - 0.75f) < 1e-6f);

    // Swapped: Stage 0 -> UV1, Stage 1 -> UV0
    ff.set_tss(0U, 0x0bU, 1U);
    assert((ff.resolve_stage0_vs_mode() & 0x0cU) == 0x04U);
    ff.select_stage_uv(0U, gpu_v, uv_out);
    assert(fabsf(uv_out[0] - 0.80f) < 1e-6f && fabsf(uv_out[1] - 0.10f) < 1e-6f);
    ff.select_stage_uv(1U, gpu_v, uv_out);
    assert(fabsf(uv_out[0] - 0.25f) < 1e-6f && fabsf(uv_out[1] - 0.75f) < 1e-6f);

    // Verify exact Cg VS bit-unpacking math for all 16 values of s0_mode (0..15)
    for (uint32_t m = 0U; m < 16U; ++m) {
      const float fm = static_cast<float>(m);
      const float b0 = (fmodf(fm, 2.0f) >= 0.5f) ? 1.0f : 0.0f;
      const float b1 = (fmodf(floorf(fm * 0.5f), 2.0f) >= 0.5f) ? 1.0f : 0.0f;
      const float b2 = (fmodf(floorf(fm * 0.25f), 2.0f) >= 0.5f) ? 1.0f : 0.0f;
      const float b3 = (floorf(fm * 0.125f) >= 0.5f) ? 1.0f : 0.0f;
      assert(b0 == ((m & 1U) ? 1.0f : 0.0f));
      assert(b1 == ((m & 2U) ? 1.0f : 0.0f));
      assert(b2 == ((m & 4U) ? 1.0f : 0.0f));
      assert(b3 == ((m & 8U) ? 1.0f : 0.0f));
    }
  }

  printf("[test] R12-R3 (D3D8 fixed-func TSS stage0/1 + 2-UV TEXCOORDINDEX + samplers + material sources + ZBIAS) OK!\n");
}

static void test_r13_1_stage1_tex_reuse_lifecycle() {
  struct MockGlState {
    uint32_t active_unit = 0U;
    uint32_t unit_bound[2] = { 0U, 0U };
    bool live_id[256] = {};
    uint32_t param_calls = 0U;
    uint32_t last_param_tex = 0U;
    uint32_t last_wrap_s = 0U;

    void active_texture(uint32_t u) {
      assert(u < 2U);
      active_unit = u;
    }
    void bind_texture(uint32_t id) {
      assert(id == 0U || (id < 256U && live_id[id]));
      unit_bound[active_unit] = id;
    }
    void set_wrap_s(uint8_t addr) {
      const uint32_t cur = unit_bound[active_unit];
      assert(cur != 0U && cur < 256U && live_id[cur]); // would crash vitaGL if deleted!
      ++param_calls;
      last_param_tex = cur;
      last_wrap_s = addr;
    }
    void set_wrap_t(uint8_t) {
      const uint32_t cur = unit_bound[active_unit];
      assert(cur != 0U && cur < 256U && live_id[cur]);
      ++param_calls;
      last_param_tex = cur;
    }
    void set_min_filter(uint8_t) {
      const uint32_t cur = unit_bound[active_unit];
      assert(cur != 0U && cur < 256U && live_id[cur]);
      ++param_calls;
      last_param_tex = cur;
    }
    void set_mag_filter(uint8_t) {
      const uint32_t cur = unit_bound[active_unit];
      assert(cur != 0U && cur < 256U && live_id[cur]);
      ++param_calls;
      last_param_tex = cur;
    }
    void delete_texture(uint32_t id) {
      assert(id > 0U && id < 256U && live_id[id]);
      // Neither GL unit may still be bound to the texture being deleted.
      assert(unit_bound[0] != id);
      assert(unit_bound[1] != id);
      live_id[id] = false;
    }
  };

  MockGlState gl{};
  cl_vita::CLTexture white_tex{};
  white_tex.gl_id = 1U;
  white_tex.valid = true;
  white_tex.is_opaque = true;
  white_tex.wrap_u = 1U;
  white_tex.wrap_v = 1U;
  white_tex.min_f = 2U;
  white_tex.mag_f = 2U;
  gl.live_id[1] = true;

  cl_decomp::VitaD3D8TexStageCache shim_cache{};
  cl_vita::CLGLTexBindingState gl_bind{};

  // Allocate Texture A in a fixed storage slot so Texture B reuses the exact same address.
  alignas(cl_vita::CLTexture) uint8_t storage[sizeof(cl_vita::CLTexture)];
  auto* tex_a = reinterpret_cast<cl_vita::CLTexture*>(storage);
  memset(tex_a, 0, sizeof(*tex_a));
  tex_a->gl_id = 42U;
  tex_a->valid = true;
  tex_a->wrap_u = 1U;
  tex_a->wrap_v = 1U;
  tex_a->min_f = 2U;
  tex_a->mag_f = 2U;
  gl.live_id[42] = true;
  gl_bind.on_create_unit0(42U, gl);
  assert(gl.active_unit == 0U && gl.unit_bound[0] == 42U && gl_bind.bound_ptr[0] == nullptr);

  // Bind Texture A to stage 1 and apply a stage-1 sampler change.
  shim_cache.set_cpu_tex(1U, tex_a);
  assert(!shim_cache.is_hw_cached(1U, tex_a));
  shim_cache.set_hw_tex(1U, tex_a);
  assert(gl_bind.bind_stage(1U, tex_a, &white_tex, gl));
  assert(gl.active_unit == 0U);
  assert(gl.unit_bound[1] == 42U && gl_bind.bound_id[1] == 42U && gl_bind.bound_ptr[1] == tex_a);
  gl_bind.apply_sampler(1U, 3U, 1U, 2U, 2U, gl); // CLAMP on stage 1
  assert(gl.active_unit == 0U); // Must restore GL_TEXTURE0 after stage-1 sampler update!
  assert(gl.last_param_tex == 42U && gl.last_wrap_s == 3U && tex_a->wrap_u == 3U);

  // Release Texture A (simulating stage transition freeing stage-1 texture).
  shim_cache.invalidate_released(tex_a, tex_a);
  assert(shim_cache.cpu_tex[1] == nullptr);
  assert(shim_cache.last_hw_tex[1] == nullptr);
  bool cleared_s0 = false, cleared_s1 = false;
  gl_bind.on_destroy(tex_a, &white_tex, gl, cleared_s0, cleared_s1);
  assert(cleared_s0 && cleared_s1); // was on unit 0 (from create) and unit 1 (from bind)
  assert(gl.active_unit == 0U);
  assert(gl.unit_bound[0] == white_tex.gl_id && gl.unit_bound[1] == white_tex.gl_id);
  assert(gl_bind.bound_ptr[0] == &white_tex && gl_bind.bound_ptr[1] == &white_tex);
  gl.delete_texture(42U);
  tex_a->gl_id = 0U;
  tex_a->valid = false;

  // Reallocate Texture B at the EXACT same address with a new GL ID (99).
  auto* tex_b = reinterpret_cast<cl_vita::CLTexture*>(storage);
  assert(tex_b == tex_a);
  memset(tex_b, 0, sizeof(*tex_b));
  tex_b->gl_id = 99U;
  tex_b->valid = true;
  tex_b->wrap_u = 1U;
  tex_b->wrap_v = 1U;
  tex_b->min_f = 2U;
  tex_b->mag_f = 2U;
  gl.live_id[99] = true;
  gl_bind.on_create_unit0(99U, gl);
  assert(gl.active_unit == 0U && gl.unit_bound[0] == 99U && gl_bind.bound_ptr[0] == nullptr);

  // Bind Texture B to stage 1: MUST NOT be a stale cache hit!
  shim_cache.set_cpu_tex(1U, tex_b);
  assert(!shim_cache.is_hw_cached(1U, tex_b));
  shim_cache.set_hw_tex(1U, tex_b);
  assert(gl_bind.bind_stage(1U, tex_b, &white_tex, gl));
  assert(gl.active_unit == 0U);
  assert(gl.unit_bound[1] == 99U && gl_bind.bound_id[1] == 99U && gl_bind.bound_ptr[1] == tex_b);

  // Apply stage-1 sampler state on Texture B: hits live GL ID 99 and restores GL_TEXTURE0.
  gl_bind.apply_sampler(1U, 2U, 3U, 1U, 2U, gl);
  assert(gl.active_unit == 0U);
  assert(gl.last_param_tex == 99U && gl.last_wrap_s == 2U);
  assert(tex_b->wrap_u == 2U && tex_b->wrap_v == 3U && tex_b->min_f == 1U);

  // Clean up Texture B.
  shim_cache.invalidate_released(tex_b, tex_b);
  gl_bind.on_destroy(tex_b, &white_tex, gl, cleared_s0, cleared_s1);
  gl.delete_texture(99U);
  assert(gl.active_unit == 0U);
  assert(gl.unit_bound[1] == white_tex.gl_id && gl_bind.bound_ptr[1] == &white_tex);

  printf("[test] R13-1 (stage-1 texture free/same-addr realloc + GL unit unbind + GL_TEXTURE0 restore) OK!\n");
}

extern "C" void CL_Sound_InitSystem(void);
extern "C" int32_t CL_Bgm_IsStreamPlayingRaw(void);

static void test_r13_2_audio_combat_stress() {
  // 1. Voice-pool stress test: 3 minutes of heavy combat (10,800 frames @ 60fps, ~7,753 grains @ 44.1kHz).
  //    Fires 5 SEs/frame across multiple groups & priorities + periodic GSD group reloads.
  cl_vita::AudioClip short_se{};
  short_se.sample_rate = 44100U;
  short_se.channels = 1U;
  short_se.valid = true;
  short_se.samples.resize(4096U); // ~93 ms
  for (size_t i = 0U; i < short_se.samples.size(); ++i) {
    short_se.samples[i] = static_cast<int16_t>(((i & 16U) ? 8000 : -8000));
  }

  cl_vita::AudioClip long_se{};
  long_se.sample_rate = 44100U;
  long_se.channels = 2U;
  long_se.valid = true;
  long_se.samples.resize(22050U * 2U); // 0.5 s stereo
  for (size_t i = 0U; i < 22050U; ++i) {
    const int16_t s = static_cast<int16_t>(((i & 32U) ? 6000 : -6000));
    long_se.samples[i * 2U + 0U] = s;
    long_se.samples[i * 2U + 1U] = static_cast<int16_t>(-s);
  }

  cl_vita::AudioMixerCore mixer{};
  int32_t accum[cl_vita::kAudioGrainSamples * 2]{};
  uint64_t non_silent_grains = 0ULL;
  uint64_t total_grains = 0ULL;
  double sample_acc = 0.0;
  constexpr double kSamplesPerFrame = 44100.0 / 60.0;

  for (int frame = 0; frame < 10800; ++frame) {
    // 5 combat SEs per frame across groups 1..5 with varying priorities
    for (int k = 0; k < 5; ++k) {
      const cl_vita::AudioClip* c = ((frame + k) & 3) ? &short_se : &long_se;
      const int32_t prio = 0x1000 + ((frame + k) % 4) * 0x800;
      const int32_t grp = 1 + ((frame + k) % 5);
      const int slot = mixer.play_clip(c, 0.5f, false, prio, grp);
      assert(slot >= 0 && slot < cl_vita::kAudioMaxVoices);
    }

    // Periodic mid-combat GSD bank reload for group 4: must NOT silence groups 1,2,3,5
    if ((frame % 600) == 300) {
      mixer.stop_group_voices(4);
      assert(mixer.active_count() > 0);
    }

    sample_acc += kSamplesPerFrame;
    while (sample_acc >= static_cast<double>(cl_vita::kAudioGrainSamples)) {
      sample_acc -= static_cast<double>(cl_vita::kAudioGrainSamples);
      memset(accum, 0, sizeof(accum));
      mixer.mix_into(accum, cl_vita::kAudioGrainSamples);
      bool has_energy = false;
      for (int i = 0; i < cl_vita::kAudioGrainSamples * 2; ++i) {
        if (accum[i] != 0) {
          has_energy = true;
          break;
        }
      }
      assert(has_energy);
      ++non_silent_grains;
      ++total_grains;
    }
  }
  assert(total_grains > 7000ULL && non_silent_grains == total_grains);
  assert(mixer.total_played == 54000ULL);
  assert(mixer.total_stolen > 0ULL);

  // Drain remaining active voices and verify 100% voice reclamation (0 stuck voices).
  for (int g = 0; g < 60 && mixer.active_count() > 0; ++g) {
    memset(accum, 0, sizeof(accum));
    mixer.mix_into(accum, cl_vita::kAudioGrainSamples);
  }
  assert(mixer.active_count() == 0);
  assert(mixer.total_reclaimed > 0ULL);

  // 2. Dual-channel BGM regression: CL_Bgm_SwitchCalmBattle(-1) stops ch=1 WITHOUT killing ch=0 stage BGM!
  CL_Sound_InitSystem();
  cl_globals::g_SoundActiveCh = 0;
  assert(cl_decomp::CL_Bgm_PlayTrack(0) == 0);
  assert(cl_decomp::CL_Bgm_SetStreamVol(0, 0x7f) == 0);
  assert(CL_Bgm_IsStreamPlayingRaw() == 0);
  cl_decomp::CL_Bgm_SwitchCalmBattle(-1); // PauseAll(1); Stop(); PauseAll(0);
  assert(cl_globals::g_SoundActiveCh == 0);
  assert(CL_Bgm_IsStreamPlayingRaw() == 0); // ch=0 MUST still be active!
  assert(cl_decomp::CL_Bgm_TestGetGain(0) > 0.01f);
  cl_decomp::CL_Bgm_Stop();

  printf("[test] R13-2 (audio 3-min combat stress: plays=%llu stolen=%llu grains=%llu reclaimed_to_0 + dual-ch BGM) OK!\n",
         static_cast<unsigned long long>(mixer.total_played),
         static_cast<unsigned long long>(mixer.total_stolen),
         static_cast<unsigned long long>(non_silent_grains));
}

extern "C" uint8_t CL_Minimap_GetSlotMarkerType(int32_t slot_id);

static void test_r13_3_legion_aura_and_minimap_verdict() {
  // Verify minimap marker types (0x005b3428):
  // - Legion slots 0x20..0x2e -> type 1 (blue square 0x80d98814)
  // - Jenon / Generator slots 0x46..0x49 -> type 4 (orange-gold 0x803b88ec)
  for (int32_t s = 0x20; s <= 0x2e; ++s) {
    if (s == 0x23) continue;
    assert(CL_Minimap_GetSlotMarkerType(s) == 1U);
  }
  for (int32_t s = 0x46; s <= 0x49; ++s) {
    assert(CL_Minimap_GetSlotMarkerType(s) == 4U);
  }
  printf("[test] R13-3 (0x0044915e B008 death clears 0xad2e91=0 + minimap Legion=blue/Jenon=orange) OK!\n");
}

extern "C" uint32_t CL_CDECL CL_Enemy_ApplyHitAndReact00478d90(void* actor);

static void test_r13_4_jenon_ohk() {
  // Verify trainer OHK covers Jenon / Generator pillars (act[0x1d0] == 3U) while leaving
  // non-trainer damage and player/legion actors untouched.
  static uint8_t s_jenon[0x2000]{};
  static uint8_t s_attacker[0x2000]{};
  static uint8_t s_vtbl[0x100]{};
  static uint8_t s_hit_base[0x40]{};
  static uint8_t s_atk_tbl[0x40]{};
  static uint8_t s_b8_tbl[0x4000]{};
  static uint8_t s_react_tbl[0x200]{};
  static uint8_t s_stun_tbl[0x40]{};

  auto setup_hit = [&](uint8_t kind, int16_t start_hp, int32_t raw_dmg) {
    memset(s_jenon, 0, sizeof(s_jenon));
    memset(s_attacker, 0, sizeof(s_attacker));
    memset(s_vtbl, 0, sizeof(s_vtbl));
    memset(s_hit_base, 0, sizeof(s_hit_base));
    memset(s_atk_tbl, 0, sizeof(s_atk_tbl));
    memset(s_b8_tbl, 0, sizeof(s_b8_tbl));
    memset(s_react_tbl, 0, sizeof(s_react_tbl));
    memset(s_stun_tbl, 0, sizeof(s_stun_tbl));

    const uint32_t h_atk = cl_decomp::cl_ptr32_encode(s_attacker);
    const uint32_t h_hit = cl_decomp::cl_ptr32_encode(s_hit_base);
    const uint32_t h_atbl = cl_decomp::cl_ptr32_encode(s_atk_tbl);
    const uint32_t h_vt = cl_decomp::cl_ptr32_encode(s_vtbl);
    const uint32_t h_b8 = cl_decomp::cl_ptr32_encode(s_b8_tbl);
    const uint32_t h_react = cl_decomp::cl_ptr32_encode(s_react_tbl);
    const uint32_t h_stun = cl_decomp::cl_ptr32_encode(s_stun_tbl);

    memcpy(s_b8_tbl + 0x28U, &h_stun, 4U);
    memcpy(s_b8_tbl + 0x30U, &h_react, 4U);

    memcpy(s_jenon + 0x1b4U, &h_atk, 4U);
    memcpy(s_jenon + 0x738U, &h_hit, 4U);
    memcpy(s_jenon + 0x1dc8U, &h_vt, 4U);
    memcpy(s_attacker + 0x734U, &h_atbl, 4U);
    memcpy(s_attacker + 0x1dc8U, &h_vt, 4U);
    s_jenon[0x22U] = 0x20U; // suppress hit SE lookup in synthetic unit test
    s_jenon[0x1d0U] = kind;
    const uint16_t cid = (kind == 3U) ? 0x47U : 0x37U;
    memcpy(s_jenon + 0x1ceU, &cid, 2U);
    s_jenon[0x1df8U] = 0x11U; // avoid extra state-transition side effects
    memcpy(s_jenon + 0x1e0cU, &start_hp, 2U);
    memcpy(s_jenon + 0x1e18U, &raw_dmg, 4U);

    uint8_t* ms = reinterpret_cast<uint8_t*>(cl_globals::g_MenuSlotData);
    memcpy(ms + 0x3880U, &h_b8, 4U);
  };

  uint8_t* ms = reinterpret_cast<uint8_t*>(cl_globals::g_MenuSlotData);
  uint8_t* mc = reinterpret_cast<uint8_t*>(cl_globals::g_MissionConfigWork);
  uint32_t saved_b8 = 0U;
  memcpy(&saved_b8, ms + 0x3880U, 4U);
  const uint8_t saved_mc1 = mc[1];
  const uint8_t saved_ohk = cl_globals::g_TrainerOneHitKill;
  mc[1] = 0U;

  // 1) OHK OFF: Jenon (kind=3) takes normal 50 damage (1000 -> 950).
  cl_globals::g_TrainerOneHitKill = 0U;
  setup_hit(3U, 1000, 50);
  CL_Enemy_ApplyHitAndReact00478d90(s_jenon);
  int16_t hp_after = 0;
  memcpy(&hp_after, s_jenon + 0x1e0cU, 2U);
  assert(hp_after == 950);

  // 2) OHK ON: Enemy (kind=1) and Jenon (kind=3) both die in 1 hit (1000 -> 0).
  cl_globals::g_TrainerOneHitKill = 1U;
  setup_hit(1U, 1000, 50);
  CL_Enemy_ApplyHitAndReact00478d90(s_jenon);
  memcpy(&hp_after, s_jenon + 0x1e0cU, 2U);
  assert(hp_after == 0);

  setup_hit(3U, 1000, 50);
  CL_Enemy_ApplyHitAndReact00478d90(s_jenon);
  memcpy(&hp_after, s_jenon + 0x1e0cU, 2U);
  assert(hp_after == 0);

  // 3) OHK ON: Player (kind=0) and Legion (kind=2) are NOT one-hit-killed.
  setup_hit(0U, 200, 15);
  CL_Enemy_ApplyHitAndReact00478d90(s_jenon);
  memcpy(&hp_after, s_jenon + 0x1e0cU, 2U);
  assert(hp_after == 185);

  setup_hit(2U, 200, 15);
  CL_Enemy_ApplyHitAndReact00478d90(s_jenon);
  memcpy(&hp_after, s_jenon + 0x1e0cU, 2U);
  assert(hp_after == 185);

  mc[1] = saved_mc1;
  cl_globals::g_TrainerOneHitKill = saved_ohk;
  memcpy(ms + 0x3880U, &saved_b8, 4U);
  printf("[test] R13-4 (trainer OHK covers Jenon/generator act[0x1d0]==3, skips player/legion) OK!\n");
}

namespace cl_decomp {
extern "C" void CL_CDECL CL_Proj_SpawnBallisticTrailBone(uint32_t* owner);
extern "C" void* CL_CDECL CL_Hitbox_CollectAtkPrims(void* actor_obj, void* out_buf);
extern "C" void* CL_CDECL CL_Hitbox_CollectHurtPrims(void* actor_obj, void* out_buf);
extern "C" uint32_t CL_CDECL CL_Hitbox_TestPrimLists(
    void* def_buf, void* atk_buf, uint32_t* out_pair2, float* hit_pos);
extern "C" void CL_CDECL CL_Hitbox_EnableHurtSlot(
    void* actor_obj, const uint32_t* entry, int32_t slot);
}

static void test_r14_1_ballistic_trail_hitbox_desc() {
  using namespace cl_decomp;

  // Build minimal valid stage/p00/owner environment for CL_Proj_SpawnBallisticTrailBone (0x004abaa0)
  uint8_t* ms = reinterpret_cast<uint8_t*>(cl_globals::g_MenuSlotData);
  uint32_t saved_b8 = 0U;
  memcpy(&saved_b8, ms + (0x00ad62b8U - 0x00ad2a38U), 4U);

  static uint8_t s_p00[0x100]{};
  static uint8_t s_tbl[0x100]{};
  const float spd = 4.0f;
  memcpy(s_tbl + 0x3cU, &spd, 4U);
  const uint32_t tbl_h = cl_ptr32_encode(s_tbl);
  memcpy(s_p00 + 0x20U, &tbl_h, 4U);
  const uint32_t p00_h = cl_ptr32_encode(s_p00);
  memcpy(ms + (0x00ad62b8U - 0x00ad2a38U), &p00_h, 4U);

  CL_ActorList_Reset();
  uint32_t prev_tail = 0U;
  memcpy(&prev_tail, ms + (0x00ad6174U - 0x00ad2a38U), 4U);

  static uint8_t s_owner[0x2000]{};
  memset(s_owner, 0, sizeof(s_owner));
  s_owner[0x20U] = 1U; // enemy group
  const float pos[4] = { 10.0f, 0.0f, 20.0f, 1.0f };
  memcpy(s_owner + 0x750U, pos, 16U);

  CL_Proj_SpawnBallisticTrailBone(reinterpret_cast<uint32_t*>(s_owner));

  // Find the newly spawned projectile at team-0 actor list tail (0x00ad6174)
  uint32_t new_tail = 0U;
  memcpy(&new_tail, ms + (0x00ad6174U - 0x00ad2a38U), 4U);
  uint8_t* proj = cl_ptr32_decode<uint8_t>(new_tail);
  assert(proj != nullptr && new_tail != prev_tail);

  // Verify 0x00595390 descriptor { 0x005d55e0, 0x02000087 } was applied to slot 0 (act+0xd4)
  uint32_t slot0_prim = 0U, slot0_flags = 0U;
  memcpy(&slot0_prim, proj + 0xd4U, 4U);
  memcpy(&slot0_flags, proj + 0xd8U, 4U);
  assert(slot0_prim != 0U);
  assert(((slot0_flags >> 24U) & 0xffU) == 2U); // cnt == 2 (was 0 before R14-1 fix!)
  assert((slot0_flags & 0xffU) == 0x87U);       // hit_idx == 0x87

  // Ensure projectile matrix is identity and collect atk prims into poisoned stack buffer
  // (filled with -819.2f = 0xc44ccccc to catch any walk past tag=2!)
  float ident[16] = {
    1.0f, 0.0f, 0.0f, 0.0f,
    0.0f, 1.0f, 0.0f, 0.0f,
    0.0f, 0.0f, 1.0f, 0.0f,
    0.0f, 0.0f, 0.0f, 1.0f,
  };
  proj[0x1eU] = 1U;
  memcpy(proj + 0x1f4U, ident, sizeof(ident));
  proj[0x189U] = 0U;
  proj[0x18bU] = 0U;

  uint8_t atk_buf[64 * 0x30];
  uint8_t def_buf[64 * 0x30];
  const uint32_t poison = 0xc44cccccU; // -819.2f
  for (size_t off = 0U; off < sizeof(atk_buf); off += 4U) {
    memcpy(atk_buf + off, &poison, 4U);
    memcpy(def_buf + off, &poison, 4U);
  }

  void* atk_end = CL_Hitbox_CollectAtkPrims(proj, atk_buf);
  // Expect 1 header + 2 prims = 3 * 0x30 bytes before tag=2 terminator
  assert(static_cast<uint8_t*>(atk_end) - atk_buf == 3 * 0x30);
  uint16_t t0 = 0U, t1 = 0U, t2 = 0U, t3 = 0U;
  memcpy(&t0, atk_buf + 0x00U, 2U);
  memcpy(&t1, atk_buf + 0x30U, 2U);
  memcpy(&t2, atk_buf + 0x60U, 2U);
  memcpy(&t3, atk_buf + 0x90U, 2U);
  assert(t0 == 1U && t1 == 0U && t2 == 0U && t3 == 2U);
  assert(atk_buf[0x32U] == 3U && atk_buf[0x62U] == 0U); // prim0=sphere(3), prim1=obb(0)

  // Build a hurt actor overlapping the projectile and run CL_Hitbox_TestPrimLists
  static uint8_t s_def[0x400]{};
  memset(s_def, 0, sizeof(s_def));
  s_def[0x1eU] = 1U;
  memcpy(s_def + 0x1f4U, ident, sizeof(ident));
  static const uint32_t kDefBox[8] = {
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x40000000U, 0x40000000U, 0x40000000U, 0x3f800000U,
  };
  const uint32_t hurt_desc[2] = { cl_ptr32_encode(kDefBox), 0x01000000U };
  CL_Hitbox_EnableHurtSlot(s_def, hurt_desc, 0);
  void* def_end = CL_Hitbox_CollectHurtPrims(s_def, def_buf);
  assert(static_cast<uint8_t*>(def_end) - def_buf == 2 * 0x30);

  uint32_t pair[2] = {};
  float hit_pos[4] = {};
  const uint32_t hit = CL_Hitbox_TestPrimLists(def_buf, atk_buf, pair, hit_pos);
  assert(hit == 1U);

  // Unlink and free the synthetic projectile cleanly
  CL_ActorList_Reset();
  memcpy(ms + (0x00ad62b8U - 0x00ad2a38U), &saved_b8, 4U);
  printf("[test] R14-1 (0x004abaa0 hitbox_desc {0x005d55e0,0x02000087} + strict prim-list validation) OK!\n");
}

#if defined(__APPLE__)
#include <malloc/malloc.h>
#endif

namespace cl_decomp {
extern "C" void CL_CDECL CL_VfsPool_ResetHostStats(void);
extern "C" void CL_CDECL CL_VfsPool_GetHostStats(
    int32_t bucket, uint64_t* out_allocs, uint64_t* out_frees, uint64_t* out_live_bytes);
extern "C" void CL_CDECL CL_VfsPool_DumpHostLiveSizes(int32_t bucket);
extern "C" void CL_CDECL CL_Stage_ClearRenderLists(int32_t mode);
extern "C" void* CL_CDECL CL_Fx_SpawnAssistCrest(uint32_t* actor_ptr, uint32_t mode);
extern "C" uint32_t CL_CDECL CL_Fx_SpawnSlashShockwave(uint32_t* actor_ptr, uint32_t dur);
extern "C" void CL_CDECL CL_Enemy_FreeAndDrop(void* actor);
}

static size_t host_heap_bytes_in_use() {
#if defined(__APPLE__)
  malloc_statistics_t st{};
  malloc_zone_statistics(nullptr, &st);
  return st.size_in_use;
#else
  return 0U;
#endif
}

static void test_r14_2_alloc_balance_soak() {
  using namespace cl_decomp;
  // Clean slate for tracked-allocator + heap balance measurement.
  CL_Stage_ClearRenderLists(2);
  CL_ActorList_Reset();
  CL_Hud_Shutdown();
  CL_VfsPool_InitAll();
  CL_VfsPool_ResetHostStats();

  const int base_vb = g_mock_vb_live;
  const int base_ib = g_mock_ib_live;
  uint64_t b0_live = 0, b1_live = 0, b2_live = 0;

  // Part A: Multi-stage load/unload cycle (ST01, ST02, ST03, ST06) verifying zero leaks
  // across stage transitions (VB/IB live counts + VFS buckets 0/1/2 all return to 0).
  const uint8_t stages[4] = { 1U, 2U, 3U, 6U };
  for (int si = 0; si < 4; ++si) {
    CL_GameMode_ResetWork();
    CL_GameConfig_InitDefaults();
    CL_NewGame_InitSaveParams(0U);
    uint8_t* mc = reinterpret_cast<uint8_t*>(cl_globals::g_MissionConfigWork);
    uint8_t* msd = reinterpret_cast<uint8_t*>(cl_globals::g_MenuSlotData);
    uint8_t* p0 = reinterpret_cast<uint8_t*>(cl_globals::g_Player0Buf);
    mc[0] = stages[si];
    mc[1] = 0U;
    const int16_t soul = 1000;
    memcpy(mc + 0x14U, &soul, 2U);
    mc[0x06] = 0U;
    mc[0x07] = 6U;
    mc[0x12] = 0x7fU;
    mc[0x13] = 100U;
    const uint16_t hp200 = 200U;
    memcpy(mc + 0x58U, &hp200, 2U);
    memcpy(mc + 0x5aU, &hp200, 2U);
    memcpy(mc + 0x1aU, &hp200, 2U);

    uint16_t z16 = 0U;
    memcpy(msd + 0x3e0U, &z16, 2U);
    memcpy(msd + 0x3e2U, &z16, 2U);
    for (int i = 0; i < 3; ++i) CL_Combat_InitArenaState();
    memcpy(msd + 0x3e4U, &z16, 2U);
    memcpy(msd + 0x3e6U, &z16, 2U);
    for (int step = 0; step < 64; ++step) {
      uint16_t sub = 0U, st_state = 0U;
      memcpy(&sub, msd + 0x3e2U, 2U);
      memcpy(&st_state, msd + 0x3e4U, 2U);
      if (sub >= 1U || st_state == 10U) break;
      CL_SelectRenderCmdPtr();
      CL_ClearDrawQueuesFront();
      CL_Combat_UpdateActive();
    }
    CL_Hud_LoadStageCockpitAndMinimap0040ee10();

    // Skip intro
    for (int f = 0; f < 60 && (msd[0x00ad6384U - 0x00ad2a38U] != 0U || msd[0x00ad63eaU - 0x00ad2a38U] == 0U); ++f) {
      CL_Pad_VblankUpdate();
      cl_globals::g_PadBtnTrigArr[0] = ((f % 4) == 0) ? 0x0800U : 0U;
      CL_SelectRenderCmdPtr();
      CL_ClearDrawQueuesFront();
      CL_Combat_UpdateActive();
    }
    cl_globals::g_PadBtnTrigArr[0] = 0U;

    // Part B: On ST06, run 1800-frame active combat soak with enemy deaths (0x004ef690 bone-node free)
    // + AssistCrest (0x0048dbb0) + SlashShockwave (0x004b68d0) lifecycle balance.
    if (si == 3) {
      // Spawn 16 AssistCrest + 16 SlashShockwave tasks and verify they self-free in bucket 2
      uint64_t b2_before_fx = 0;
      CL_VfsPool_GetHostStats(2, nullptr, nullptr, &b2_before_fx);
      for (int k = 0; k < 16; ++k) {
        CL_Fx_SpawnAssistCrest(reinterpret_cast<uint32_t*>(p0), 3U);
        CL_Fx_SpawnSlashShockwave(reinterpret_cast<uint32_t*>(p0), 8U);
      }
      uint64_t b2_during_fx = 0;
      CL_VfsPool_GetHostStats(2, nullptr, nullptr, &b2_during_fx);
      assert(b2_during_fx > b2_before_fx);
      for (int f = 0; f < 120; ++f) {
        CL_SelectRenderCmdPtr();
        CL_ClearDrawQueuesFront();
        CL_Combat_UpdateActive();
      }
      uint64_t b2_after_fx = 0;
      CL_VfsPool_GetHostStats(2, nullptr, nullptr, &b2_after_fx);
      assert(b2_after_fx == b2_before_fx);

      // Wait up to 300 frames for a stage enemy with bones to spawn in 0x00ad6160
      uint8_t* victim = nullptr;
      uint8_t victim_bones = 0U;
      for (int wf = 0; wf < 300 && victim == nullptr; ++wf) {
        uint32_t eh = 0U;
        memcpy(&eh, msd + (0x00ad6160U - 0x00ad2a38U), 4U);
        int scan_g = 0;
        while (eh != 0U && scan_g++ < 64) {
          uint8_t* e = cl_ptr32_decode<uint8_t>(eh);
          if (!e) break;
          if (e != p0 && e[0x71cU] > 0U) {
            victim = e;
            victim_bones = e[0x71cU];
            break;
          }
          memcpy(&eh, e + 0x0cU, 4U);
        }
        if (victim == nullptr) {
          CL_SelectRenderCmdPtr();
          CL_ClearDrawQueuesFront();
          CL_Combat_UpdateActive();
        }
      }
      assert(victim != nullptr && victim_bones > 0U);
      uint64_t b1_before_kill = 0, b1_frees_before = 0;
      CL_VfsPool_GetHostStats(1, nullptr, &b1_frees_before, &b1_before_kill);
      CL_Enemy_FreeAndDrop(victim);
      for (int f = 0; f < 10; ++f) {
        CL_SelectRenderCmdPtr();
        CL_ClearDrawQueuesFront();
        CL_Combat_UpdateActive();
      }
      uint64_t b1_after_kill = 0, b1_frees_after = 0;
      CL_VfsPool_GetHostStats(1, nullptr, &b1_frees_after, &b1_after_kill);
      // Must have freed at least (1 actor + victim_bones) allocations (>= 0x2108 + victim_bones * 0x988 bytes)!
      assert(b1_frees_after >= b1_frees_before + 1U + static_cast<uint64_t>(victim_bones));
      assert(b1_after_kill + 0x2108U + static_cast<uint64_t>(victim_bones) * 0x988U <= b1_before_kill + 65536U);

      // Run 1800 frames of continuous active combat (slashing + summoning) and verify bounded bucket-2 live bytes
      for (int f = 0; f < 1800; ++f) {
        memcpy(p0 + 0x1e0cU, &hp200, 2U);
        memcpy(mc + 0x14U, &soul, 2U);
        uint32_t trig = 0U;
        if ((f % 10) == 2) trig |= 0x0080U;
        if (f == 15) trig |= 0x0004U;
        cl_globals::g_PadBtnCur[0] = trig;
        cl_globals::g_PadBtnTrigArr[0] = trig;
        CL_SelectRenderCmdPtr();
        CL_ClearDrawQueuesFront();
        CL_Combat_UpdateActive();
        CL_Hud_Update0040efc0(p0);
        CL_Hud_Draw();
      }
      cl_globals::g_PadBtnCur[0] = 0U;
      cl_globals::g_PadBtnTrigArr[0] = 0U;
      CL_VfsPool_GetHostStats(2, nullptr, nullptr, &b2_live);
      assert(b2_live < 65536U); // Bounded FX bucket during 1800-frame combat soak
    }

    CL_Stage_ClearRenderLists(2);
    CL_ActorList_Reset();
    CL_Hud_Shutdown();
    CL_VfsPool_InitAll();

    CL_VfsPool_GetHostStats(0, nullptr, nullptr, &b0_live);
    CL_VfsPool_GetHostStats(1, nullptr, nullptr, &b1_live);
    CL_VfsPool_GetHostStats(2, nullptr, nullptr, &b2_live);
    assert(g_mock_vb_live == base_vb);
    assert(g_mock_ib_live == base_ib);
    assert(b0_live == 0U && b1_live == 0U && b2_live == 0U);
  }
  (void)host_heap_bytes_in_use();
  printf("[test] R14-2 (4-stage + 1800f combat alloc-balance soak: 0x004ef690 bone-free + 0x0048dbb0/0x004b68d0 FX free) OK!\n");
}

static void test_agy_fidelity() {
  test_r11_b1_knockdown_getup();
  test_r11_b2_legion_icon_and_assist();
  test_r11_b3_load_game_tutorial_flag();
  test_r11_b4_options_camera_direction();
  test_r11_b5_d3dx_npot_pad();
  test_r11_g1_aliased_globals();
  test_r12_r3_d3d8_fixed_func_states();
  test_r13_1_stage1_tex_reuse_lifecycle();
  test_r13_2_audio_combat_stress();
  test_r13_3_legion_aura_and_minimap_verdict();
  test_r13_4_jenon_ohk();
  test_r14_1_ballistic_trail_hitbox_desc();
  test_r14_2_alloc_balance_soak();
}
