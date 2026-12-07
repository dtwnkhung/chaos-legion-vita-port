#pragma once

#include "cl_types.h"

struct CL2DSprite {
  uintptr_t tex_handle;     // +0x00
  float     verts[18];      // +0x04..+0x4b
  uint32_t  blend_enable;   // +0x4c
  uint32_t  blend_mode;     // +0x50
  uint32_t  blend_sub;      // +0x54
  uint8_t   alpha;          // +0x58
  uint8_t   alt_alpha;      // +0x59
  uint8_t   use_alt_alpha;  // +0x5a
  uint8_t   pad5b;          // +0x5b
  uint32_t  rs_flag_a;      // +0x5c
  uint32_t  rs_flag_b;      // +0x60
  uint32_t  pad64;          // +0x64
};

// 0x006732c4..0x00673303: 8 interleaved {id, lru} message-slot entries (stride 8, 0x0040e597..0x0040e5a9)
struct CLMsgSlot {
  int32_t id;
  int32_t lru;
};

namespace cl_globals {
struct CLVfsPoolNode {
  uintptr_t buf;
  uintptr_t next;
};
}

#if !defined(CL_WIN32_HOOK)
namespace cl_globals {

// 0x00b4ceec: HANDLE g_SingleInstanceMutex
extern void* g_SingleInstanceMutex;

// 0x00630de8, 0x00630de4, 0x00630be4, 0x00630ce4: Startup error dialog state
extern uint8_t g_HasStartupError;
extern uintptr_t g_StartupErrorHwnd;
extern char g_StartupErrorTitle[256];
extern char g_StartupErrorMessage[256];

// 0x00630ef0: Media check flag
extern uint32_t g_MediaCheckOk;

// 0x006320ec: Static stage/data arena base address
extern uintptr_t g_StaticArenaBase;

// 0x005a52d0: Cursor shown flag (1 = cursor shown)
extern int32_t g_CursorShownFlag;

// 0x00630bb4: HINSTANCE saved by PostDeviceFrameworkInit
extern uintptr_t g_AppHInstance;

// 0x00630bc8, 0x00630bcc, 0x00630bd0, 0x00630bd4, 0x00630bd8
extern uintptr_t g_InputManager;
extern uintptr_t g_SoundManager;
extern uintptr_t g_SubFrameworkMgr;
extern uint32_t g_ScreenSaverDisabledFlag;
extern uint8_t g_InputReinitPending;

// 0x005b8148..0x005b9864: 87 entries of 0x44 bytes (id + 64-byte string), plus 0x00673e68 default
extern uint8_t g_LabelTable[87 * 0x44];
extern char g_DefaultLabel[64];

// 0x01c1b208..0x01c1b248: DXUtil_Timer state
extern int32_t g_TimerQpfChecked;
extern int32_t g_TimerUsingQpf;
extern int64_t g_TimerQpfFreq;
extern int64_t g_TimerStopTime;
extern int64_t g_TimerLastElapsed;
extern int64_t g_TimerBaseTime;
extern double g_TimerDwordLastElapsed;
extern double g_TimerDwordBaseTime;
extern double g_TimerDwordStopTime;

// 0x00b4db58, 0x00b4db5c: CD3DApplication FPS tracking
extern float g_D3DLastFpsTime;
extern uint32_t g_D3DFpsFrames;

// 0x00b22930: Global MT_MAIN_FRAMEWORK instance (size ~0x2a5b8)
extern uint8_t g_MainFrameworkBuf[0x2a600];

// 0x00674130: Global CLFile instance (4B vptr + HANDLE on x86; padded on 64-bit host)
extern uintptr_t g_SaveFileObj[2];

// 0x005b5ac8..0x005b8198, 0x005b70c8, 0x005bd2bc, 0x005bd324, 0x006754ae, 0x00ad0429: UDCONF2 & bindings
extern uint8_t g_UdConfPresets[4 * 0x580];
extern uint8_t g_UdConfActive[0x580];
extern uint8_t g_UdConfLabelsBlock[0x2680];
extern int32_t g_KeyBindingTableA[26];
extern int32_t g_KeyBindingTableB[26];
extern uint8_t g_UdConfGamepadFlag;
extern uint8_t& g_UdConfPresetIndex; // 0x00ad0429 ALIAS of g_GameConfig+0x19

// 0x00a5d148, 0x00a5d14c: config.txt settings (drawmode, outputfps)
extern uint32_t g_ConfigDrawMode;
extern uint32_t g_ConfigOutputFps;

// Game loop & main tick state (0x00418e60 / 0x00419120)
extern uint8_t  g_LoopPaused;
extern uint8_t  g_LoopActiveFlag;
extern uint32_t g_LoopLastTimeMs;
extern uint32_t g_LoopDeltaMs;
extern uint32_t g_LoopFrameCounter;
extern uint32_t g_LoopFrameMod4;
extern uint32_t g_SceneTransitionFlag;
extern uint32_t g_SceneStateFlag;
extern uint32_t g_ScenePrevStateFlag;
extern uint32_t g_GameExitRequest;
extern uint32_t g_GameQuitFlag;
extern uint32_t g_PadInputFlagA;
extern uint32_t g_PadInputFlagB;
extern uint32_t g_TitleInitFlag;
extern uint32_t g_RenderReadyFlag;
extern uint32_t g_StageReadyFlag;
extern uint32_t g_SubLoopReadyFlag;
extern uint32_t g_MoviePlaybackFlag;
extern uint32_t g_PadButtonsHeld;
extern uint32_t g_PadButtonsPrev;
extern uint32_t g_PadButtonsTrig;
extern uint32_t g_DebugFlag;
extern uint8_t  g_PadStructs[2 * 0x880];
extern uint8_t  g_GameWorkClearBuf[0x480 * 4];
extern uint8_t  g_GameStateClearBuf[0x30];
extern uint8_t  g_GamePadClearA[0x90c * 4];
extern uint8_t  g_GamePadClearB[0x90c * 4];
extern uint8_t  g_GameSysClearBuf[0x20];

// Input Manager & Pad System globals (M1.4a)
extern uintptr_t g_InputEnumStorage;
extern int32_t   g_InputHResult;
extern uint8_t   g_InputEnabledA;
extern uint8_t   g_InputEnabledB;
extern int32_t   g_InputActivePort;
extern int32_t   g_InputPrevActivePort;
extern uint32_t  g_PadWorkBuf[0x1a];
extern uint32_t  g_PadInitZeroA;
extern uint32_t  g_PadWorkZero;
extern int16_t   g_PadStickAngle[4];
extern uint16_t  g_PadAxisRaw[8];
extern uint32_t  g_PadBtnCur[2];
extern uint32_t  g_PadBtnHist1[2];
extern uint32_t  g_PadBtnHist2[2];
extern uint32_t  g_PadBtnHist3[2];
extern uint32_t  g_PadBtnTrigArr[2];
extern uint32_t  g_PadBtnRepeatArr[2];
extern uint32_t  g_PadReplayMask[2];
extern uint16_t  g_PadRepeatCntA[4];
extern uint16_t  g_PadRepeatCntB[4];
extern uint32_t  g_PadPortReady[2];
extern uint8_t   g_PadPollEnabled;
extern uint8_t   g_PadPollBusy;              // 0x00677358
extern uint16_t& g_PadPollSeq;               // 0x00afd8e4 ALIAS of g_StageUnlockSlot+0x24 (0x00407b99/0x00428675)
extern uint32_t  g_PadPollTicks;             // 0x00af6abc
extern uint32_t  g_PadLatchMask[2];          // 0x005bc26c
extern uint32_t  g_PadHoldTickCnt;           // 0x00675574

// Task system (M1.4b)
extern uint8_t   g_TaskSlots[3 * 0x3c];
extern uintptr_t g_CurrentTaskPtr;
extern uintptr_t g_TaskSlotFns[12];
extern uint32_t  g_TaskAuxA;
extern uint32_t  g_TaskAuxB;

// App start / arena / language (M1.4b)
extern uint32_t  g_LanguageId;
extern uintptr_t g_ArenaCurPtr;
extern uintptr_t g_ArenaTopPtr;
extern uintptr_t g_ArenaHeadPtr;

// Main game init / tick / render queue globals (M1.4b)
extern uintptr_t g_D3DDeviceGlobal;
extern uint32_t  g_GpuActiveBufIdx;
extern uint32_t  g_RenderQueueSlotIdx;
extern uintptr_t g_RenderCmdPtr;
extern uint8_t   g_RenderCmdPool[2 * 0xc000 * 16];
extern int32_t   g_GpuSlotFlag;
extern uint32_t  g_GpuListCounts[2];
extern uint8_t   g_GpuListFlags[16];
extern uint8_t   g_GpuListIndices[0x202];
extern uint32_t  g_DrawQueue0[10 * 4];
extern uint32_t  g_DrawQueue1[4 * 4];
extern uint32_t  g_DrawQueue2[4 * 4];
extern uintptr_t g_DrawQueuePtrs[10];
extern int32_t   g_DrawSlotTagA;
extern int32_t   g_DrawSlotTagB;
extern uint32_t  g_DrawDefaultCmd[4];
extern uint32_t  g_SlotRotateA;
extern uint32_t  g_SlotRotateB;
extern uint32_t  g_SlotRotateC;
extern uint8_t   g_FadeCaptureReq;
extern uint8_t   g_FadeCaptureDone;
extern uint8_t   g_ScreenSaverMode;
extern uint32_t  g_D3DInitReady;
extern uint32_t  g_FadeTexHandle;
extern uint16_t  g_FadeStateWords[12];
extern uint32_t  g_PerfCounterBuf[16];
extern uint8_t   g_TransientFlag0;
extern uint8_t   g_TransientFlag1;
extern uint8_t   g_TransientFlag2;
extern uint32_t  g_TransientCopyDst[2];
extern uint32_t  g_ScreenW;
extern uint32_t  g_ScreenH;
extern uint32_t  g_ExitFlag3c24;
extern uint32_t  g_FpsOverlayPtr;
extern uint8_t   g_GameInitPresentFlag;
extern uint32_t  g_GameSubValA;
extern float     g_GameFpsA;
extern float     g_GameFpsB;
extern int64_t   g_PerfLastQpc;
extern int64_t   g_PerfFreq;
extern int32_t   g_PerfChecked;
extern uint8_t   g_SubSlot1Active;

// VFS heap pool & linked lists (M2.1: 0x004ef3a0..0x004ef5b0)

extern uintptr_t     g_VfsListHeads[4];
extern CLVfsPoolNode g_VfsNodePool[5000];

// D3D8 2D / render state / texture cache globals (M2.1)
extern uint32_t  g_D3DRenderPrimitiveReady; // 0x005d6344
extern uint32_t  g_D3DDrawCallCount;        // 0x00a5d150
extern uint32_t  g_D3DPrimMode;             // 0x01b4eec8
extern uintptr_t g_D3DBoundTexHandle;       // 0x00b4dbcc
extern uint32_t  g_D3DCurTexDesc[8];       // 0x01b4eed0 (0x18=w, 0x1c=h)
extern uint32_t  g_2DTexQueueBusy;          // 0x00670990
extern uint32_t  g_2DBatchActive;           // 0x00670994
extern uint32_t  g_2DBatchTexHandle;        // 0x00670984
extern uint32_t  g_2DBatchCount;            // 0x00670988
extern uint32_t  g_2DBatchFvfMode;          // 0x0067098c
extern uintptr_t g_2DBatchBasePtr;          // 0x0067097c
extern uint32_t  g_2DBatchStride;           // 0x00670980
extern uintptr_t g_2DVertPtrs[4];           // 0x005b0f4c..0x005b0f58
extern uint8_t   g_2DVertBuf1[0x38 * 1024]; // 0x00a99d58..0x00aa7d57
extern uint8_t   g_2DVertBuf2[0x2c * 1024]; // 0x00a8ed58..0x00a99d57
extern uint8_t   g_2DVertBuf3[0x2c * 2048]; // 0x00ab0d58..0x00ac6d57 (0x16000 bytes before 0x00ac6d58)
extern uint8_t   g_2DVertBuf4[0x24 * 1024]; // 0x00aa7d58..0x00ab0d57
extern uint8_t   (&g_D3DTLScratch)[0x28000]; // 0x01b4eefc..0x01b76efb ALIAS of g_D3DFvf2Scratch+0x0 (.data 0x00607df0 == 0x00607df4 == 0x01b4eefc)
extern uint32_t  g_TexCacheUseDirectPath;   // 0x01b4e184
extern uint32_t  g_TexCacheCount;           // 0x01b4e17c
extern uint32_t  g_TexCacheRoot_01b4e068[2]; // 0x01b4e068
extern uintptr_t g_TexCacheHead;            // 0x01b4e06c
extern char      g_TexBaseDir[260];         // 0x01b4e078
extern uint32_t  g_D3DTexPixelMode;         // 0x00b4dd20
extern uint32_t  g_D3DTexFmtFlag0;          // 0x00b4dc08
extern uint32_t  g_D3DTexFmtFlag1;          // 0x00b4dc0c
extern uint32_t  g_D3DTexFmtFlag2;          // 0x00b4dc10
extern uint32_t  g_UseCustomResolution;     // 0x00a5d3b8
extern uint32_t  g_CustomScreenW;           // 0x00a5d180
extern uint32_t  g_CustomScreenH;           // 0x00a5d3b4

// Title & Font & Screen Fade globals (M2.1 / M2.2)
extern uintptr_t  g_FontTexHandles[2];       // 0x006776d4
extern CL2DSprite g_TitleSprites[6];         // 0x006776e0..0x0067794f
extern CL2DSprite g_TitleSubSprite;          // 0x00673d88
extern uint8_t    g_TitleSubLoaded;          // 0x00673df1
extern char       g_TitleSubPath[0x100];     // 0x00673c80..0x00673d7f (256 B before g_TitleCursorPtr 0x00673d80)
extern CL2DSprite g_GameOverSprite;          // 0x00677970
extern CL2DSprite g_McSysSprites[3];         // 0x00677378..0x006774af
// 0x006774b0 is g_McStageIconSprite_006774b0 (0x00677518/0x00677580 are g_ContinueBgSprite/g_ContinueLightSprite)
extern uint32_t   g_TitleArrowUpFlag;        // 0x00677954
extern uint32_t   g_TitleArrowDownFlag;      // 0x00677958
extern uint32_t   g_TitleAnimTimerA;         // 0x0067795c
extern uint32_t   g_TitleAnimTimerB;         // 0x00677960
extern uint32_t   g_TitleMenuDrawFlag;       // 0x00677950
extern uint8_t    g_TitlePicLoadedFlag;      // 0x00677968
extern uint32_t   g_FadeQuadType;            // 0x006754c8
extern uint32_t   g_FadeColors[4];           // 0x006740f8..0x00674104
extern uint32_t   g_FadeWorkZero[8];         // 0x00674108..0x00674127 (0x0041ad41/0x0041b2c1 rep stosd 8 dwords)
extern uint8_t&   g_FadeR;                   // 0x00674124 ALIAS of g_FadeWorkZero+0x1c (0x0041b2e1)
extern uint8_t&   g_FadeG;                   // 0x00674125 ALIAS of g_FadeWorkZero+0x1d (0x0041b2e1)
extern uint8_t&   g_FadeB;                   // 0x00674126 ALIAS of g_FadeWorkZero+0x1e (0x0041b2e1)
extern int32_t&   g_FadePhase;               // 0x0067410c ALIAS of g_FadeWorkZero+0x04 (0x0041b18b)
extern int32_t&   g_FadeTimer;               // 0x00674118 ALIAS of g_FadeWorkZero+0x10 (0x0041b172)
extern int32_t    g_FadeStepCount;           // 0x005b57a8
extern uint8_t    g_ScreenFadeActive;        // 0x0067555e
extern uint8_t    g_FadeReqType;             // 0x00ad0400
extern uint8_t    g_TitleInitDoneFlag;       // 0x00673df0
extern int32_t    g_TitleSubTimer;           // 0x00673df4
extern uint8_t    g_TitleEnterPressed;       // 0x00673df8
extern uint8_t    g_Title3DLogoEnabled;      // 0x006324d8
extern uint32_t   g_TitleExtraUnk678a44;     // 0x00678a44
// 0x00ad03e8 is g_SaveFilePresent (removed unused duplicate g_TitleUnlockExtra)
extern int32_t    g_TitleCursorIdx;          // 0x00673c68
extern int32_t    g_TitleLastSelected;       // 0x005b57cc
extern int32_t    g_TitleMenuCount;          // 0x00673c70
extern int32_t    g_TitleScrollOffset;       // 0x00673c74
extern uint8_t    g_TitleItemDisabled[8];    // 0x00673c78..0x00673c7f
extern uintptr_t  g_TitleCursorPtr;          // 0x00673d80
extern uint32_t   g_TitleCheckNoticeFlag;    // 0x005b5890
extern CL2DSprite g_TitleNoticeSpriteObj;    // 0x00673e00
extern uint32_t   g_AnalogRepeatState;       // 0x006754c4
extern int32_t    g_AnalogRepeatTimer;       // 0x006754c0
extern uint32_t   g_AnalogLastDirBit;        // 0x00674128
extern uint32_t   g_PadUiTrigCur;            // 0x00632104
extern uint32_t   g_PadUiAxisPrev;           // 0x00632108
extern uint32_t   g_PadUiAxisCur;            // 0x006320f8
extern uint32_t   g_PadUiButtonCur;          // 0x006320fc
extern uint32_t   g_PrngSeed;                // 0x00ad6410
extern uint32_t   g_SoundPrngSeed;           // 0x00ad9f24
extern uint16_t   g_McSaveCheckState;        // 0x00677656 (16-bit word in 0x00429d52; 0x004289b2 dword clear covers 0x677656..0x677659)
extern uint16_t   g_McSaveCheckB;            // 0x0067765a (defined in cl_save_m6.cpp; 16-bit word)
extern uint16_t   g_McSaveCheckC;            // 0x0067765e (defined in cl_save_m6.cpp, 16-bit store in 0x00429520)
extern uint8_t    g_SaveFilePresent;         // 0x00ad03e8
extern uint8_t    g_SaveClearArcia;          // 0x00ad03e9
extern uint8_t    g_SaveClearNorm;           // 0x00ad03ea
extern uint8_t    g_MoviePlayedFlag;         // 0x006324f1
extern uint16_t   g_McFlowSub;               // 0x00677696
extern int32_t    g_McRetryWait;             // 0x006776c8
extern int32_t    g_McPromptDone;            // 0x006776a0
extern int32_t    g_McErrCount;              // 0x006776a8
extern int32_t    g_McModalResult;           // 0x006775f0
extern int32_t    g_McMode;                  // 0x006775f8
extern uint16_t   g_McYesNoState;            // 0x00677360
extern int16_t    g_McYesNoTimer;            // 0x0067736c
extern uint32_t   g_McSelectedSlot;          // 0x006775ec
extern int32_t    g_McCheckData[8];          // 0x00671798
extern uintptr_t  g_CurrentMcCheckPtr;       // 0x006776c4
extern uintptr_t  g_MsgSlotTex[8];           // 0x00673308
extern CLMsgSlot  g_MsgSlots[8];             // 0x006732c4..0x00673303 (8 interleaved {id,lru} entries, 0x0040e597..0x0040e5a9)
extern int32_t    g_MsgCurId;                // 0x006732a0
extern int32_t    g_MsgPrevId;               // 0x006732a4
extern int32_t    g_MsgCurSlot;              // 0x006732a8
extern int32_t    g_MsgLruSeq;               // 0x006732ac
extern int32_t    g_MsgX;                    // 0x006732b0
extern int32_t    g_MsgY;                    // 0x006732b4
extern uint32_t   g_MsgColor;                // 0x006732b8
extern uint8_t    g_MsgDrawActive;           // 0x006732c0
extern char       g_IhtPathBuf[0x100];       // 0x00630f00..0x00630fff (256 B before g_HudNumFmtBuf_00631000, 0x00403312)
extern uintptr_t  g_PermTexHandles[12];      // 0x005b2270
extern uint8_t    g_SaveSysBuf[0x1650];      // 0x00ad7528..0x00ad8b77 (CL_UDSYS.DAT image, 0x00407c1b)
extern uint8_t    g_SaveSysWork[0x1650];     // 0x00ad0608
extern uint8_t    g_SaveSlotsBuf[6 * 0x250]; // 0x00ad8b78
extern uint8_t    g_SaveSlotsWork[6 * 0x250];// 0x00ad1c58
extern uint32_t   (&g_MenuConfigBak)[12];    // 0x00ad7938 ALIAS of g_SaveSysBuf+0x410 (0x00407c3c)
extern uint32_t   g_GameConfig[12];          // 0x00ad0410
extern uint32_t   (&g_OptionBak)[0x480];     // 0x00ad7978 ALIAS of g_SaveSysBuf+0x450 (0x00407c6d)
extern uint32_t   g_OptionData[0x480];       // 0x00afc6c0
extern uint32_t   g_MsgWinWork[0x360];       // 0x006717e8..0x00672567 (0x00407dd7 rep stosd 0x360 dwords)
extern uint8_t&   g_MsgBoxOpen;              // 0x00671856 ALIAS of g_MsgWinWork+0x6e (0x0040e4f4)
extern uint8_t&   g_MsgBoxType;              // 0x00671850 ALIAS of g_MsgWinWork+0x68 (0x0040e4cc)
extern uint8_t&   g_MsgBoxAlpha;             // 0x00671858 ALIAS of g_MsgWinWork+0x70 (0x00407eb0)
extern uint8_t&   g_MsgBoxConfirmLock;       // 0x0067183d ALIAS of g_MsgWinWork+0x55 (0x0042923d)
// 0x00674336/38/3c/3e/42 live inside g_OptPageState_00674328 (+0x0e..+0x1a, unified in R11-B4/R11-G1)
extern uint8_t&   g_OptScreenDone;           // 0x00674336 ALIAS of g_OptPageState_00674328+0x0e (0x0041bd1e/0x0041f4c3)
extern uint32_t&  g_OptCursor;               // 0x00674338 ALIAS of g_OptPageState_00674328+0x10 (0x0041f550)
extern uint32_t   g_MenuSlotData[0xe6e];     // 0x00ad2a38..0x00ad63ef (0x00419577 rep stosd 0xe6e dwords)
extern uint32_t   g_CombatFlags_00ad6414;    // 0x00ad6414
extern int32_t    g_ConfirmYesNoCursor;      // 0x006754d4
extern uint8_t    g_Slot3LoadedFlag;         // 0x00ad03eb

// Stage loader work buffers (M2.3)
extern uint32_t   g_StageDataArray[0x5c78];  // 0x00aded38
extern int32_t    g_StageSlotIdx;            // 0x00afa7c0
extern uintptr_t  g_StageSlotPtr;            // 0x00ad0404
extern uintptr_t  g_StagePacPtr;             // 0x00a694c0
extern uintptr_t  g_StagePacHeader;          // 0x00a69504
extern uintptr_t  g_StageGcsHeader;          // 0x00a69500
extern int32_t    g_StageTileCursor;         // 0x00a694bc
extern uintptr_t  g_StageTileWork[11];       // 0x00a694d0..0x00a694f8
extern uint32_t   g_StageTileClear[0x100];   // 0x00a690b8
extern uint32_t   g_StageTileBaseTag;        // 0x00a694b8
extern uint8_t    g_StageGcsBuf[0x40];       // 0x005ff808..0x005ff847 (64 B embedded fallback clm header, 0x004ef330; 0x005ff848 is CAM CPC string table)
extern uint8_t    g_StageGcsFileBuf[0x4000]; // 0x00b1e92c..0x00b2292b (16 KiB BG\Gxx.GCS read buffer before g_GcsInitPassFlag 0x00b2292c, 0x004ef307/0x00509e11)
extern float      g_IdentityMat4[16];        // 0x00607ea4

// Scene tree, material, allocator & skinning state (M2.5b / M2.5c)
extern uint32_t   g_SceneLightRoot;          // 0x01b4e4e4
extern uint32_t   g_SceneCamRoot;            // 0x01b4e57c
extern uint32_t   g_SceneModelRoot;          // 0x01b4e610
extern uint32_t   g_SceneNodeRoot;           // 0x01b4ee18
extern uintptr_t  g_SceneMatRoot;            // 0x01c73100 (0x01c73104 head on Win32)
extern uint32_t   g_SceneObjAllocBytes;      // 0x01b4eeac
extern uint32_t   g_SceneAnimAllocBytes;     // 0x01b4eeb0
extern uint32_t   g_SceneNodeAllocBytes;     // 0x01b4eeb4
extern uint32_t   g_ViewWidth32;             // 0x01b4ee5c
extern float      g_SceneViewAspect;         // 0x01b4ee60
extern float      g_ViewHalfW;               // 0x01b4e4d4
extern float      g_ViewHalfH;               // 0x01b4e4d8
extern uint32_t   g_ViewMode32;              // 0x01b4e4dc
extern uint32_t   g_BumpOrDualTexMode;       // 0x005d6368

// CPC/Skinning VB builder scratch globals (M2.5c)
extern int32_t    g_SkinMeshFlagA;           // 0x01c1b0fc
extern int32_t    g_SkinGroupCount;          // 0x01c1b0cc
extern uint32_t   g_SkinMeshSrc;             // 0x01c1b0d8
extern uint32_t   g_SkinBoneWeightTbl;       // 0x01c1b0e0
extern uint32_t   g_SkinIdxMapPtr;           // 0x01c1b0f8
extern uint32_t   g_SkinGroupKeysPtr;        // 0x01c1b0f4
extern uint32_t   g_SkinGroupMatIdxPtr;      // 0x01c1b0d4
extern int32_t    g_SkinIdxMapCount;         // 0x01c1b0e4
extern uint32_t   g_SkinVtxStride;           // 0x01c1b0ec
extern uint32_t   g_SkinUvSetCount;          // 0x01c1b0e8
extern uint32_t   g_SkinFvfFlags;            // 0x01c1b0f0
extern uint32_t   g_SkinMatSlotCount;        // 0x01c1b0dc
extern uint32_t   g_SceneStageModeFlag;      // 0x01b888fc
extern uint32_t   g_SceneStageAltFlag;       // 0x01b888f8
extern uint32_t   g_ScenePacStageSlot;       // 0x00a69514
extern uint32_t   g_ScenePacTexCount;        // 0x00a69518
extern uint32_t   g_SceneStagePrimFlags;     // 0x00a5d148
extern uint32_t   g_SceneD3DVertexFmt;       // 0x01b4e180
extern uint32_t   g_D3DRenderMode;           // 0x005d75ec
// 0x005d75f0 is g_SceneStageBboxIdxX (removed unused duplicate g_D3DFogPixelMode)
extern uint32_t   g_D3DMaxTexStages;         // 0x00b4dd10
extern uint32_t   g_D3DHasMultitex;          // 0x00b4dd14
extern uint32_t   g_D3DShaderCapMode;        // 0x00b4dd18
extern uint32_t   g_D3DVertexBlendEnable;    // 0x00b4dd1c
extern uint32_t   g_D3DSpecularCap;          // 0x00b4dd28
extern int32_t    g_DebugDrawBbox;           // 0x00b4dd2c
extern uint32_t   g_SkinCurFvf;              // 0x01c1b0d0
extern uint32_t   g_BumpTangentSrcMode;      // 0x01bfdc04
extern uint32_t   g_BumpFallbackStorage[90000]; // 0x01b88900..0x01be073f (0x57e40 B before g_BumpBinormalFallback 0x01be0740)
extern uint32_t* const g_BumpFallbackVecs;        // 0x01b8890c (storage + 3)
extern float* const    g_SkinTangentBase;         // 0x01b88900 (storage + 0)
extern uint8_t    g_SceneStageBboxIdxX[8];   // 0x005d75f0
extern uint8_t    g_SceneStageBboxIdxY[8];   // 0x005d75f8
extern uint8_t    g_SceneStageBboxIdxZ[8];   // 0x005d7600

// 3D D3D8 mesh render & shader pipeline globals (M2.5d / M2.6a)
extern uint8_t    g_D3DFvf1Scratch[0x4000];  // PTR_DAT_00607dec
extern uint8_t    g_D3DFvf2Scratch[0x28000]; // 0x01b4eefc..0x01b76efb (PTR_DAT_00607df0)
extern uint32_t   g_D3DTexStageClampTable[12]; // 0x00627bdc
extern uint8_t    g_D3DShaderIsCustom[0x10000]; // 0x01b77828
extern uint32_t   g_D3DShadowShaderIds[2];   // 0x01b87828
extern uint32_t   g_D3DShadowSpecShaderIds[2]; // 0x01b87830
extern uint32_t   g_D3DBasicShaderIds[2];    // 0x01b87838
extern uint32_t   g_D3DBasicSpecShaderIds[2]; // 0x01b87840
extern uint32_t   g_D3DBumpShaderIds[2];     // 0x01b87848
extern uint32_t   g_D3DBumpSpecShaderIds[2]; // 0x01b87850
extern uint32_t   g_D3DBumpDiffuseShaderIds[2]; // 0x01b87858
extern uint32_t   g_D3DEnvShaderIds[2];      // 0x01b87868
extern uint32_t   g_D3DEnvSpecShaderIds[2];  // 0x01b87870
extern uint32_t   g_D3DSpecBumpShaderIds[2]; // 0x01b87878
extern uint32_t   g_D3DVSShadowVolume;       // 0x01b87880
extern uint32_t   g_D3DShader8888[2];        // 0x01b87888
extern uint32_t   g_D3DShader8890[2];        // 0x01b87890
extern uint32_t   g_D3DShader8898[2];        // 0x01b87898
extern uint32_t   g_D3DShader88a0[2];        // 0x01b878a0
extern uint32_t   g_D3DShader88a8[2];        // 0x01b878a8
extern uint32_t   g_D3DShader88b0[2];        // 0x01b878b0
extern uint32_t   g_D3DShader88b8[2];        // 0x01b878b8
extern uint32_t   g_D3DShader88c0[2];        // 0x01b878c0
extern uint32_t   g_D3DPSBumpNoSpec;         // 0x01b878cc
extern uint32_t   g_D3DPSBump;               // 0x01b878d0
extern uint32_t   g_D3DPSBumpPow16;          // 0x01b878d4
extern uint32_t   g_D3DPSBumpSpec;           // 0x01b878d8
extern uint32_t   g_D3DPSDiffuse3Light;      // 0x01b878dc
extern uint32_t   g_D3DPSDiffuse3LightBump;  // 0x01b878e0
extern uint32_t   g_D3DPSEnvBump;            // 0x01b878e4
extern uint32_t   g_D3DPSShadowMap;          // 0x01b878e8
extern uint32_t   g_D3DPSShadowClear;        // 0x01b878ec
extern char       g_D3DCustomPSAsmBuf[4];    // 0x01b888f0..0x01b888f3 (4 B empty PS asm string before g_D3DVsCapOk_01b888f4 0x01b888f4, 0x00548e82)
extern uint32_t   g_BumpBinormalFallback[30000]; // 0x01be0740
extern float      g_SkinTransformedPos[30000];   // 0x01bfdc08
extern uint32_t   g_SkinSoftwareXformed;     // 0x01c1b0c8
extern float      g_ViewProjMat[16];         // 0x01b4e528
extern float      g_ViewMat[16];             // 0x01b4e294
extern float      g_FogStart;                // 0x01b4eea8
extern float      g_FogEnd;                  // 0x00607de8
extern int32_t    g_FogColorR;               // 0x01b4e288
extern int32_t    g_FogColorG;               // 0x01b4e28c
extern int32_t    g_FogColorB;               // 0x01b4e290
extern uint32_t   g_FogColorARGB;            // 0x01b4e58c
extern int32_t    g_SceneAmbientIsWhite;     // 0x01b774b8
extern float      g_SceneAmbientColor[3];    // 0x01b774bc..0x01b774c4
extern int32_t    g_SceneLightEnabled[8];    // 0x01b774c8..0x01b774e4
extern uint32_t   g_SceneLights[8 * 26];     // 0x01b774e8..0x01b77827 (8 x D3DLIGHT8)

// M2.6b Animation, Lighting & Scene Culling globals
extern float      g_ViewProjOnlyMat[16];     // 0x01b4e590
extern float      g_SceneAmbientBase[3];     // 0x01b4e580
extern int32_t    g_SceneFogEnable;          // 0x00607de0
extern uint8_t    g_SceneBboxIdxX2[8];       // 0x00607e10
extern uint8_t    g_SceneBboxIdxY2[8];       // 0x00607e18
extern uint8_t    g_SceneBboxIdxZ2[8];       // 0x00607e20
extern uint8_t    g_SceneBboxIdxX[8];        // 0x00607e28
extern uint8_t    g_SceneBboxIdxY[8];        // 0x00607e30
extern uint8_t    g_SceneBboxIdxZ[8];        // 0x00607e38
extern float      g_TempMatrix[16];          // 0x00ad02dc
extern float      g_TempMatrix1[16];         // 0x00ad031c
extern float      g_ActorFlipVec[4];         // 0x00ad01cc
extern uint32_t   g_GameUpdatePhase;         // 0x00acad58
extern uint8_t    g_ActorMirrorByte;         // 0x00afc1d8
extern float      g_StageLightTemplate[48];  // 0x006037a0..0x0060385f
extern uint8_t    g_StageLightRig[0x2e4];    // 0x00af5f28..0x00af620b (0xb9 dwords)

// M3 Step 1 GameMode, Combat Task, Stage Flow, ALG & Camera globals
extern uint32_t   g_CameraNearClampMode;     // 0x005d635c
extern uint32_t   g_StageEnvAlphaMode;       // 0x005d636c
extern uint32_t   g_CameraCtrlPtr;           // 0x005d63a8
extern uint32_t   g_FogHwMode;               // 0x005d71a8 (0=4e96a0, 1=4e96e0, 2=4e9720)
extern float      g_CamOriginVec[4];         // 0x00602994
extern uint32_t   g_AlgCurPtr;               // 0x006029d4
extern uint32_t   g_LoadDebugDummy;          // 0x00630dec
extern uint16_t   g_RenderFogTarget;         // 0x006754f0
extern uint8_t    g_LoadNowLoadingFlag;      // 0x00675552
extern uint16_t   g_RenderFogCur;            // 0x00675554
extern uint8_t    g_CombatPadFlag555c;       // 0x0067555c
extern uint8_t    g_CombatPadFlag555d;       // 0x0067555d
extern uint8_t    g_CombatLoopAbortFlag;     // 0x0067555f
extern uint32_t   g_LoadNowLoadingDots;      // 0x00675570
extern uint32_t   g_GsBlendParam;            // 0x00693ce0
extern uint32_t   g_GsRegCache[8];           // 0x00693d18
extern uint8_t    g_GsMiscClearBuf[24];      // 0x00694d64..0x00694d7b
// 0x00694d89..0x00694d8b: removed unused g_TitleCardAudioState[16] (overlapped 0x00694d8c/90/98)
extern uint32_t   g_CombatCamVisPtrs[16];    // 0x00a5d6f0..0x00a5d72f
extern uint8_t    g_CombatCamVisGrid[0x800]; // 0x00a5dff0..0x00a5e7ef
extern uint16_t   g_CamTargetOverrideFlag;   // 0x00a5e7f0
extern uint32_t   g_CameraWorkBuf[0xe6];     // 0x00a5e7f8..0x00a5eb8f
extern float      g_ViewProjCombined[16];    // 0x00a5eb90..0x00a5ebcf
extern uint8_t    g_ParticleWorkBuf[0x45c0]; // 0x00a5ebd0..0x00a6318f
extern float      g_CameraViewMatTmp[16];    // 0x00a63190..0x00a631cf
extern uint32_t   g_ClearColorQuad[4];       // 0x00a63770..0x00a6377f
extern int32_t    g_StageSortReverseFlag;    // 0x00a637d0
extern uintptr_t& g_EnvTexHandle;            // 0x00a63ad8 ALIAS of g_Unk00a637d8+0x300 (0x004e98f0)
extern uint32_t&  g_FogSavedParam;           // 0x00a63b1c ALIAS of g_Unk00a637d8+0x344 (0x004e94e5)
extern uint16_t   g_OverlayFadeWords[2];     // 0x00a641fa..0x00a641fd
extern uint8_t    g_ActorRenderPool[0x2f80]; // 0x00a64200..0x00a6717f (FX task pool + heads/tails/free_count/free_stack)
extern uint8_t    g_HudSpritePoolA[0x828];   // 0x00a67180..0x00a679a7
extern uint8_t    g_HudSpritePoolB[0xa10];   // 0x00a679a8..0x00a683b7
extern uint8_t    g_EffectMgrWork[0x60];     // 0x00a68b50..0x00a68baf
extern uint32_t   g_FogColorCur;             // 0x00ad03e0
extern uint32_t   g_FogColorAlt;             // 0x00ad03e4
extern uint8_t    g_ModeUnlockFlag;          // 0x00ad03ec
extern uint8_t    g_Unk00ad03ed;             // 0x00ad03ed
extern uint8_t    g_Unk00ad03ee;             // 0x00ad03ee
extern uint8_t    g_Unk00ad03ef;             // 0x00ad03ef
extern uint32_t   g_MissionConfigSaved[0x70];// 0x00ad0448..0x00ad0607
extern uint32_t   g_ActiveCameraPtr;         // 0x00ad6408
extern uint32_t   g_GameModeWork[8];         // 0x00ad99a0..0x00ad99bf
extern uint32_t   g_MissionConfigWork[0x70]; // 0x00ad9b30..0x00ad9cef
extern uint32_t   g_MissionConfigBackup[0x70]; // 0x00ad9d38..0x00ad9ef7
extern uint32_t   g_Player0Buf[0x842];       // 0x00ad9f28..0x00adc02f
extern uint32_t   g_Player1Buf[0x842];       // 0x00adc030..0x00ade137
extern uint32_t   g_CombatCameraWork[0x230]; // 0x00afb918..0x00afc1d7 (4 * 0x230 bytes)
extern uint32_t   g_StageUnlockSlot[0x20];   // 0x00afd8c0..0x00afd93f
extern uint32_t   g_AlgSlotPtrs[0x80];       // 0x00afd940..0x00afdb3f
extern uint8_t    g_AlgArenaBuf[0x20000];    // 0x00afdb40..0x00b1db3f (128 KiB ALG arena before g_AlgHitTmp 0x00b1db40, 0x004fd5c7)
extern float      g_DepthFadeBias;           // 0x00ad03a0
extern float      g_DepthFadeScale;          // 0x00ad03a4
extern float      g_DepthFadeNear;           // 0x00ad0440
extern float      g_DepthFadeFar;            // 0x00ad9d34
extern float      g_DepthFadeAlt;            // 0x00694f98

// M3 Step 2b: Player state, combat queue & wall collision globals
extern uint32_t   g_DeferredCallPool[250 * 4]; // 0x006779d8..0x00678977
extern int32_t    g_DeferredCallCount;         // 0x00678978
extern uint8_t    g_PlayerWorkVars[0x270];     // 0x00681320..0x0068158f
// Note: 0x00ada66c (+0x744 yaw), 0x00ada678 (+0x750 pos), 0x00adbd39 (+0x1e11 stance)
// live inside g_Player0Buf (0x00ad9f28..0x00adc02f) — do NOT split into shadow globals.
extern uint8_t    g_WallColScratch[0x70];      // 0x00b1db48..0x00b1dbb7
extern uint8_t    g_EnemyTargetSlotWork[0x110];// 0x00b1e710..0x00b1e81f

// M3 Step 4: GCS scripting, wave spawners, items & enemy AI globals
extern uint32_t   g_AlgAttackHitFlag;          // 0x006029d8
extern uint8_t    (&g_StageDoorFlags)[3 * 16 * 2]; // 0x0067354c..0x006735ab ALIAS of g_MinimapWorkBuf_00673410+0x13c (0x00414010/0x00415130)
extern uint8_t&   g_DoorHudHideFlag;         // 0x0067332a ALIAS of g_HudWork00673328+0x02 (0x0040ef76/0x0040f001)
extern uint32_t   g_SoundCurBankMask_00683458[2]; // 0x00683458..0x0068345f
extern uint32_t   g_StagePreloadCpcBits[2];    // 0x00683460..0x00683467
extern uint32_t   g_Unk005d2e18[100];          // 0x005d2e18 (SE category table pairs)
extern uint32_t   g_Unk005d1d68[0x100];        // 0x005d1d68 (cat5 SE ptr table)
extern uint32_t   g_Unk005d1754[0x180];        // 0x005d1754 (cat7 SE ptr table)
extern uint32_t   g_ClothPrevClip_00678a6c;    // 0x00678a6c (cloth previous clip id)
extern int32_t    g_BgmBattleState;            // 0x00683bc0
extern int32_t    g_BgmBattleFlag;             // 0x00683bc8
extern uint8_t    g_MsgQueueWork[0x184];     // 0x00acaea8..0x00acb02b (HUD/script msg queue before g_Unk00acb02c 0x00acb02c, 0x004f8e5f/0x004f8398)
extern uint32_t   g_CombatAssistFlags;         // 0x00ad641c
extern uint32_t   g_AlgHitTmp[2];              // 0x00b1db40..0x00b1db47
extern uint32_t   g_CutsceneDoorTmp[6];        // 0x00b1dbb8..0x00b1dbcf
extern uint8_t    g_WaveSpawnerPool[15 * 0xc0];// 0x00b1dbd0..0x00b1e70f
extern uint8_t    g_StageItemCpcWork[0x10c];   // 0x00b1e820..0x00b1e92b
extern uint32_t   g_GcsInitPassFlag;           // 0x00b2292c

// M4: Sound, BGM & Movie globals
extern uint8_t    g_SoundEnabled;              // 0x00670971
extern int32_t    g_SoundActiveCh;             // 0x00670978
extern int32_t    g_SoundInitStage;            // 0x005b0f1c
extern uint32_t   g_SoundGroupVol[0x41];       // 0x006700ac..0x006701af
extern int32_t    g_SoundGroupBank[0x41];      // 0x0066f6c0..0x0066f7c3
extern int32_t    g_SoundGroupCueMax[0x41];    // 0x0066ffa4..0x006700a7
extern int32_t    g_SoundGroupLoaded[0x41];    // 0x006326a0..0x006327a3
extern uint32_t   g_SoundActorOverrideBank;    // 0x005ce9b4
extern int32_t    g_BgmStageId;                // 0x00683bc4
extern uint32_t   g_BgmMasterVol;              // 0x0066ffa0
extern int32_t    g_BgmStreamVol[2];           // 0x006327b4..0x006327bb
extern uint32_t   g_BgmPausedFlag[4];          // 0x006327a4..0x006327b3
extern uint32_t   g_BgmCurrentTrack[4];        // 0x00670960..0x0067096f
extern uint8_t    g_BgmSwapMaintitle;          // 0x005a7be8

// M6.2: Render state, 2D primitive scratch & screen vertex buffer globals
extern uint32_t   g_RenderAlphaOverrideFlag;   // 0x00acad5c
extern int32_t    g_RenderAlphaOverrideVal;    // 0x00acad60
extern uint32_t   g_SceneFadeLevel_00ad039c;   // 0x00ad039c
extern uint32_t   g_2DPrimBatchMode;           // 0x00a5d158
extern uint32_t   g_2DPrimSpriteMode;          // 0x00a5d15c
extern uint32_t   g_2DPrimFlushA;              // 0x00a5d164
extern int32_t    g_2DPrimIdxCount;            // 0x00a5d16c
extern uint32_t   g_2DPrimFlushB;              // 0x00a5d170
extern uint32_t   g_2DPrimPresetRet;           // 0x00a5d174
extern int32_t    g_2DPrimTriVertCount;        // 0x00a5d178
extern int32_t    g_2DPrimSpriteVertCount;     // 0x00a5d17c
extern int32_t    g_TempFixedVerts_00ac6d58[4 * 512]; // 0x00ac6d58..0x00ac8d57 (512 verts for 0x004a4080)
extern uint8_t    g_GsTexSlotRing_00696df8[0x44];     // 0x00696df8..0x00696e3b
extern uint8_t    g_D3DScreenVertBuf_0079e120[0x2c * 1024]; // 0x0079e120..0x007aa11f
extern int32_t    g_D3DScreenVertCnt_007b4174; // 0x007b4174
extern uint32_t   g_ScreenVertsPreset_007b4168; // 0x007b4168
extern uint32_t   g_ScreenVertsMode_007b4170;   // 0x007b4170
extern uint32_t   g_ScreenVertsDst_0079e0cc;    // 0x0079e0cc
extern int32_t    g_D3DTexCurW_005d30c8;       // 0x005d30c8
extern int32_t    g_D3DTexCurH_005d30cc;       // 0x005d30cc
extern uint8_t    g_SoundFadeCmdQueue_00682c30[128 * 8]; // 0x00682c30..0x0068302f
extern int32_t    g_SoundFadeCmdWriteIdx_0068344c;       // 0x0068344c
extern uint8_t    g_FxBlurParams_0069d270[0x20];         // 0x0069d270..0x0069d28f
extern uint32_t   g_FxBlurActive_0079e0a4;               // 0x0079e0a4
extern uint8_t    g_SavedLoopActive_00693d38;            // 0x00693d38
extern uint8_t    g_FadeOverlayBusy_00694d82;            // 0x00694d82
extern int16_t    g_FadeOverlayCd_00694d84;              // 0x00694d84
extern uint8_t    g_NowLoadingActive_00694d88;           // 0x00694d88
extern uintptr_t  g_NowLoadingTexHandle_00694d8c;        // 0x00694d8c
extern uint8_t    g_NowLoadingSkip_00694d90;             // 0x00694d90
extern uintptr_t  g_InterConfirmTex0_0067322c;           // 0x0067322c
extern uintptr_t  g_InterConfirmTex1_00673230;           // 0x00673230
extern uint8_t    g_MenuCursorWork_00673b08[0x58];       // 0x00673b08..0x00673b5f
extern uint8_t    g_HudMsgBannerState_00673b60[0x26 * 4]; // 0x00673b60..0x00673bf7
extern uint8_t    g_TutMsgKeyReady_00673bf8;             // 0x00673bf8
extern uint8_t    g_TutMsgDrawPass_00673bf9;             // 0x00673bf9
extern uint8_t&   g_MenuCursorActive_00ad63ef;           // 0x00ad63ef ALIAS of g_MenuSlotData+0x39b7 (0x00419577/0x0042b938)
extern CL2DSprite g_ItemIconSprite_00675c78;             // 0x00675c78
extern int32_t    g_ItemIconCurId_005ba9b4;              // 0x005ba9b4
extern float      g_LockCursorVec_005c7778[4];           // 0x005c7778..0x005c7787
extern uint32_t   g_EffectMgrTargetState_00a68b48;       // 0x00a68b48
extern uint8_t    g_EffectMgrWorkExt_00a68bb0[0x508];    // 0x00a68bb0..0x00a690b7
extern uint8_t    g_SpawnedUnitIdx_00959d10;             // 0x00959d10


// M6.2 (W2): Gameplay unclassified globals (0x00400000..0x0049ffff)
extern uint32_t       g_Unk006324ec; // 0x006324ec (read by 0x004041a0)
extern uint32_t       g_Unk00632690; // 0x00632690 (set by 0x00405740)
extern int32_t        g_Unk00672568[0x50]; // 0x00672568..0x006726a7 (hit rects in 0x00408e20)
extern int32_t        g_Unk006726a8; // 0x006726a8 (hit rect count in 0x00408e20)
extern int32_t        g_Unk006726d8[5 * 4]; // 0x006726d8..0x00672727 (rects built by 0x0040a8f0)
extern int32_t        g_Unk00672728; // 0x00672728 (rect count for 0x0040a8f0)
extern uint32_t       g_Unk006731f8[13]; // 0x006731f8..0x00673228 (set by 0x0040d400)
extern uint32_t       g_Unk006732bc; // 0x006732bc (set by 0x0040ea70)
extern uint8_t        (&g_Unk0067333c)[0x60]; // 0x0067333c..0x0067339b ALIAS of g_HudWork00673328+0x14 (0x0040ef76/0x00412512)
extern uint32_t       g_MinimapWorkBuf_00673410[0xa8]; // 0x00673410..0x006736af (minimap work struct)
extern uint8_t        g_Unk00675ce0[0x68]; // 0x00675ce0 (unloaded by 0x00424b50)
extern uint32_t       g_Unk00675d48[10 * 16]; // 0x00675d48..0x00675fc7 (used by 0x00425db0)
extern uint16_t       g_Unk00675fc8[0x32]; // 0x00675fc8..0x0067602b (set by 0x004255f0)
extern uint16_t       g_Unk0067602c[0x32]; // 0x0067602c..0x0067608f (set by 0x004255f0)
extern uint32_t       g_Unk00676090[0x32 * 24]; // 0x00676090 (set by 0x004255f0)
extern int32_t        g_Unk00677350; // 0x00677350 (count for 0x004255f0)
extern int32_t        g_Unk00677354; // 0x00677354 (count for 0x00425db0)
extern uint32_t       g_Unk006775e8; // 0x006775e8 (set by 0x0042aef0)
extern uint16_t       g_Unk00677616; // 0x00677616 (16-bit word cleared by 0x0042aef0)
extern uint16_t       g_Unk0067761a; // 0x0067761a (16-bit word cleared by 0x0042aef0)
extern uint16_t       g_Unk0067761e; // 0x0067761e (cleared by 0x0042aef0)
extern int16_t        g_Unk00678a68; // 0x00678a68 (set by 0x00433010)
extern int16_t        g_Unk00678a70; // 0x00678a70 (set by 0x00433010)
extern int16_t        g_Unk00678a72; // 0x00678a72 (set by 0x00433010)
extern uint32_t       g_Unk00678b6c; // 0x00678b6c (low u16 cleared by 0x00433010)
extern uint32_t       g_Unk00678e10; // 0x00678e10 (low u16 set by 0x00433010)
extern float          g_Unk00679f98; // 0x00679f98 (set by 0x00433010)
extern uint32_t       g_Unk00679f9c; // 0x00679f9c (low u16 set by 0x00433010)
extern uint32_t       g_Unk0067d880; // 0x0067d880 (set by 0x00432ff0)
extern uint32_t       g_Unk0067d9b4; // 0x0067d9b4 (set by 0x00434360)
extern uint32_t       g_Unk0067da14; // 0x0067da14 (set by 0x00434850)
extern int32_t        g_Unk0067da18; // 0x0067da18 (count for 0x00435170)
extern uint8_t        g_Unk0067da20[64 * 0x50]; // 0x0067da20..0x0067ee1f (entries for 0x00435170 + boss work)
extern int32_t&       g_Unk0067e748; // 0x0067e748 ALIAS of g_Unk0067da20+0xd28 (dec by 0x00436e40)
extern uint32_t&      g_Unk0067e790; // 0x0067e790 ALIAS of g_Unk0067da20+0xd70 (set by 0x00437f90)
extern uint8_t        g_Unk0067f268[64 * 0x24]; // 0x0067f268..0x0067fb67 (init by 0x0043d840)
extern uint16_t       g_Unk0067fc7c; // 0x0067fc7c (16-bit word in 0x00441fec, cleared by 0x00442070)
extern uint16_t       g_Unk0067fc7e; // 0x0067fc7e (cleared by 0x00442070)
extern int16_t        g_Unk0067fc80; // 0x0067fc80 (set by 0x00442070)
extern uint32_t       g_Unk0067fd68[16]; // 0x0067fd68..0x0067fda7 (read by 0x00442a30)
extern const int16_t* g_Unk0067fe38; // 0x0067fe38 (vibrate script table ptr in 0x00444aa0/0x004461c0)
extern int32_t        g_Unk0067fe3c; // 0x0067fe3c (vibrate script index in 0x00444aa0/0x004461c0)
extern uint32_t       g_Unk00680b68; // 0x00680b68 (read by 0x004478b0)
extern uint8_t        g_Unk00681080[16 * 0x1c]; // 0x00681080..0x0068123f (init by 0x0044d930)
extern uint32_t       g_Unk0068242c; // 0x0068242c (BGM duck flags in 0x00480cf0)
extern uint32_t       g_Unk00683030; // 0x00683030 (cleared by 0x00481820)
extern uint32_t       g_Unk00683444; // 0x00683444 (cleared by 0x00481820)
extern uint32_t       g_Unk00683af8; // 0x00683af8 (SE state in 0x00480be0)
extern uint8_t        g_Unk00683afc; // 0x00683afc (SE state in 0x00480be0)
extern uint8_t        g_Unk00683afd; // 0x00683afd (step SE cycle in 0x00480be0/0x004815b0)
extern uint8_t        g_Unk00683afe; // 0x00683afe (SE state in 0x00480be0)
extern uint8_t        g_Unk00683aff; // 0x00683aff (SE state in 0x00480be0)
extern int32_t        g_Unk00683bd4; // 0x00683bd4 (depth fog steps in 0x00482cf0)
extern float          g_Unk00683bd8; // 0x00683bd8 (depth fog scale in 0x00482cf0)
extern int32_t        g_Unk00693be0[0x40]; // 0x00693be0..0x00693cdf (depth fog table in 0x00482cf0)
extern int32_t        g_Unk00693ce4; // 0x00693ce4 (depth fog mode in 0x00482cf0)
extern int32_t        g_Unk00693cec; // 0x00693cec (depth fog max alpha in 0x00482cf0)
extern int32_t        g_Unk00693cf0; // 0x00693cf0 (depth fog base z in 0x00482cf0)
extern uint8_t        g_Unk006955f8[0x1800]; // 0x006955f8..0x00696df7 (FX trail buffer in 0x004880f0/0x00488170)
extern uint16_t       g_Unk0069d254; // 0x0069d254 (set by 0x00488700/0x00488750)
extern uint16_t       g_Unk0069d256; // 0x0069d256 (set by 0x00488700/0x00488750)
extern uint16_t       g_Unk0069d258; // 0x0069d258 (set by 0x00488700/0x00488750)
extern uint16_t       g_Unk0079e0a8; // 0x0079e0a8 (set by 0x00488700)
extern int32_t        g_Unk0079e0c4; // 0x0079e0c4 (vertex count for 0x0048acd0)
extern uint32_t       g_Unk00935450[17 * 24]; // 0x00935450..0x00935aff (ripple ring verts in 0x00491b10)
extern uint16_t       g_Unk00937640; // 0x00937640 (set by 0x0049b6f0)
extern uint16_t       g_Unk00937642; // 0x00937642 (set by 0x0049b6f0)
extern uint32_t       g_Unk00937648[17 * 24]; // 0x00937648..0x00937cf7 (halo ring verts in 0x0049e160)
extern uint8_t&       g_Unk00673329; // 0x00673329 ALIAS of g_HudWork00673328+0x01 (0x0040ef76/0x0040f145)
extern uint32_t       g_Unk00675484; // 0x00675484 (set by 0x0041bbc0)
extern CL2DSprite     g_KeyConfigBtnSprite_00673f18; // 0x00673f18 (loaded by 0x00420c90)
extern int32_t        g_Unk00675460; // 0x00675460 (set by 0x0041bba0)
// 0x00674342 lives inside g_OptPageState_00674328 (+0x1a, unified in R11-G1)
extern int32_t        g_Unk0079e0bc; // 0x0079e0bc (screen vert count in 0x0048a940)
extern uint32_t       g_Unk0079e0c0; // 0x0079e0c0 (screen prim type in 0x0048a940)
extern uintptr_t      g_Unk00675568; // 0x00675568 (tex handle freed by 0x00422460)
extern CL2DSprite     g_ContinueBgSprite_00677518; // 0x00677518 (loaded by 0x0042b230)
extern CL2DSprite     g_ContinueLightSprite_00677580; // 0x00677580 (loaded by 0x0042b230)
extern uint32_t       g_Unk006775fc; // 0x006775fc (cleared by 0x0042b230)
extern uint32_t       g_Unk00683454; // 0x00683454 (sound init guard in 0x00481800)
extern uintptr_t      g_Unk00673234; // 0x00673234 (intermission map tex handle in 0x0040dcf0)
extern uint32_t       g_Unk0079e118; // 0x0079e118 (screen vert state in 0x0048a7d0)
extern uint32_t       g_Unk0079e0c8; // 0x0079e0c8 (screen vert param in 0x0048a7d0)
extern uint32_t       g_Unk0079e0b8; // 0x0079e0b8 (screen vert state in 0x0048ab40)
extern uint32_t       g_Unk0079e0d0; // 0x0079e0d0 (screen vert param in 0x0048ab40)
extern uint32_t       g_Unk007b4160; // 0x007b4160 (screen vert preset in 0x0048ab40)
extern uintptr_t      g_Unk00673238[0x19]; // 0x00673238..0x0067329b (intermission tex handles in 0x0040dda0/0x0040ddc0)
extern uint32_t       g_Unk00672730[0x280]; // 0x00672730..0x0067312f (cleared by 0x0040af80)
extern uint32_t       g_Unk006731f0; // 0x006731f0 (cleared by 0x0040af80)
extern uint32_t       g_Unk0063211c[100]; // 0x0063211c..0x006322ab (cleared by 0x004044e0)
extern uint32_t       g_Unk005a5f50; // 0x005a5f50 (set to -1 by 0x004044e0)
extern uint32_t       g_Unk006324f4; // 0x006324f4 (cleared by 0x004044e0)
// 0x006717f8: lives inside g_MsgWinWork[4] (+0x10), written by CL_Unk004081c0 (0x004081c0)
extern uint32_t       g_Unk006324e8; // 0x006324e8 (attract mode enabled in 0x00403e30)
extern int32_t        g_Unk005a5b00; // 0x005a5b00 (attract idle timer in 0x00403e30)
extern uint32_t       g_GpuSlotInitFlag_00934194; // 0x00934194 (FX grid init flag in 0x0048c0b0)
extern uint8_t        g_Unk009351b0[0x210]; // 0x009351b0..0x009353bf (FX grid slots in 0x0048c0b0)
extern int32_t        g_Unk00673e78[0x28]; // 0x00673e78..0x00673f17 (keyconfig hit rects in 0x0041dd90)
extern int32_t        g_Unk006754cc; // 0x006754cc (keyconfig hit rect count in 0x0041dd90)
extern int32_t        g_Unk006754a0; // 0x006754a0 (fade delay timer in 0x0041bd30)
extern CL2DSprite     g_OptionBgSprites_00674458[24]; // 0x00674458..0x00674e17 (option bg sprites; [8]=0x00674798)
extern CL2DSprite     g_OptionFgSprites_00674e18[15]; // 0x00674e18..0x0067542f (option fg sprites)
extern int32_t        g_Unk00675490; // 0x00675490 (option anim phase 0 in 0x0041bbd0)
extern int32_t        g_Unk00675494; // 0x00675494 (option anim phase 1 in 0x0041bbd0)
extern int32_t        g_Unk00673130[0x30]; // 0x00673130..0x006731ef (scroll list hit rects in 0x0040ae40)
extern int32_t        g_Unk006731f4; // 0x006731f4 (scroll list hit rect count in 0x0040ae40)
extern uint8_t        g_Unk00678988; // 0x00678988 (set by 0x0042f6b0)
extern uint32_t       g_Unk0067898c; // 0x0067898c (cleared by 0x0042f6b0)
extern uint32_t       g_Unk00678990; // 0x00678990 (cleared by 0x0042f6b0)
extern uint32_t       g_Unk00678994; // 0x00678994 (cleared by 0x0042f6b0)
extern uint32_t       g_Unk0066ff78[4]; // 0x0066ff78..0x0066ff87 (sound ch state cleared by 0x00405e80)
extern uint32_t       g_Unk006700a8; // 0x006700a8 (sound state cleared by 0x00405e80)
extern uint32_t&      g_StageRunKills_00afd8e0; // 0x00afd8e0 ALIAS of g_StageUnlockSlot+0x20 (0x00407b99/0x00478baa)
extern uint32_t&      g_StageAssistDropCnt_00afd8e8; // 0x00afd8e8 ALIAS of g_StageUnlockSlot+0x28 (0x00407b99/0x00478c23)
extern uint32_t       g_SoulCrestWaveSeq_009382f0; // 0x009382f0
extern int32_t        g_ResultBlinkPhase_00675c70; // 0x00675c70
extern uint32_t       g_ResultRowHiFlags_00675588[9]; // 0x00675588..0x006755ab
extern char           g_ResultRowRankStr_006755ac[6 * 0x40]; // 0x006755ac
extern char           g_ResultRowTargetStr_006757ec[6 * 0x40]; // 0x006757ec
extern char           g_ResultRowActualStr_00675a2c[6 * 0x40]; // 0x00675a2c
extern char           g_ResultTotalRankStr_00675bac[0x40]; // 0x00675bac
extern char           g_ResultBonusMultStr_00675bec[0x40]; // 0x00675bec
extern char           g_ResultTotalExpStr_00675c2c[0x40]; // 0x00675c2c
extern uint32_t       g_BgmSavedVol_005ce8bc; // 0x005ce8bc
extern uint8_t&       g_HitboxSeqCounter_00b1db4c; // 0x00b1db4c ALIAS of g_WallColScratch+0x04 (0x00503174/0x00503690)
extern int32_t        g_Unk00674140[0x28]; // 0x00674140..0x006741df (volume bar hit rects in 0x0041ec50)
extern int32_t        g_Unk006754d8; // 0x006754d8 (volume bar hit rect count in 0x0041ec50)
extern uint8_t        g_Unk006754d0; // 0x006754d0 (choice row hit rect capture flag in 0x0041b5c0)
extern int32_t        g_Unk006325f0[0x28]; // 0x006325f0..0x0063268f (gated option hit rects in 0x00404f70/0x004052b0)
extern int32_t        g_Unk00632694; // 0x00632694 (gated option hit rect count in 0x00404f70/0x004052b0)
extern uint8_t        g_Unk00632698; // 0x00632698 (gated option hit rect capture flag in 0x004052b0)
extern uint32_t       g_Unk00675464[8]; // 0x00675464..0x00675483 (extra menu state cleared by 0x0041b9c0)
extern uint32_t       g_Unk00675488; // 0x00675488 (extra menu count set by 0x0041b9c0)
extern uint32_t       g_Unk0067548c; // 0x0067548c (extra menu state cleared by 0x0041b9c0)
// 0x0067433c/0x0067433e live inside g_OptPageState_00674328 (+0x14/+0x16, unified in R11-B4/R11-G1)
extern uint32_t       g_Unk00a89ec8; // 0x00a89ec8 (FX mesh fallback tex handle in 0x0048a550)
extern uint32_t       g_Unk00a8ed14; // 0x00a8ed14 (PERM_CL8 tex handle in 0x00484e30/0x004f6ba0)
extern uint32_t       g_Unk00a85eb8; // 0x00a85eb8 (PERM_CL4 tex handle in 0x00484e30/0x004f6ba0)
extern uint32_t       g_Unk00a85eb4; // 0x00a85eb4 (LEG tex handle in 0x00484e30/0x004f6ba0)
extern uint8_t        g_Unk00a81084[0x4800]; // 0x00a81084 (CL8 CLUT RGBA buf in 0x00484e30/0x004f6930)
extern uint8_t        g_Unk00a89ef4[0xbc0];  // 0x00a89ef4 (CL4 CLUT RGBA buf in 0x00484e30/0x004f6930)
extern uint32_t       g_Unk00a8ed1c[15]; // 0x00a8ed1c..0x00a8ed57 (FX mesh tex handles in 0x0048a550)
extern CL2DSprite     g_McStageIconSprite_006774b0; // 0x006774b0 (MC stage icon sprite in 0x00429cd0)
extern int32_t        (&g_Unk00ac7d58)[4 * 256]; // 0x00ac7d58..0x00ac8d57 ALIAS of g_TempFixedVerts_00ac6d58+0x1000 (0x004968cf)
extern int32_t        g_Unk00674058[0x28]; // 0x00674058..0x006740f7 (option menu item hit rects in 0x0041f2d0)
extern int32_t        g_Unk006754e0; // 0x006754e0 (option menu item hit rect count in 0x0041f2d0)
extern uint32_t       g_Unk0079e0a0; // 0x0079e0a0 (FX screen init state in 0x004897a0)
extern uint32_t       g_Unk0069d250; // 0x0069d250 (FX screen state in 0x004897a0)
extern uint32_t       g_Unk0069d89c; // 0x0069d89c (FX screen slot in 0x004897a0)
extern int32_t        g_Unk0069d8a8; // 0x0069d8a8 (GS upload qwc in 0x004897a0)
extern int32_t        g_Unk0069d8ac; // 0x0069d8ac (GS upload total qwc in 0x004897a0)
extern uint8_t        g_Unk0069d8c0[0x100]; // 0x0069d8c0 (GS upload pkt buf in 0x004897a0)
extern uint32_t       g_MinimapDoorColor_005b2518; // 0x005b2518 (minimap door marker default RGBA in 0x00415c00)
extern float          g_MinimapDoorVerts_005b2580[32]; // 0x005b2580..0x005b25ff (minimap door marker 8x Vec4 in 0x00415c00)
extern float          g_MinimapArrowVerts_005b2600[24]; // 0x005b2600..0x005b265f (minimap arrow marker 6x Vec4 in 0x004160d0)
extern int32_t        g_Unk006754f8[12]; // 0x006754f8..0x00675527 (gameover menu hit rects in 0x00422960)
extern int32_t        g_Unk00675584; // 0x00675584 (gameover menu hit rect count in 0x00422960)
extern int32_t        g_Unk00693cf8[8]; // 0x00693cf8..0x00693d17 (lens flare rect verts in 0x004845c0)
extern int32_t        g_Unk00693d3c[8]; // 0x00693d3c..0x00693d5b (lens flare rgba pair in 0x004845c0)
extern int16_t        g_Unk00694d7c; // 0x00694d7c (lens flare active flag in 0x004845c0)
extern int16_t        g_Unk00694d7e; // 0x00694d7e (lens flare timer in 0x004845c0)
extern int16_t        g_Unk00694d80; // 0x00694d80 (lens flare seed counter in 0x004845c0)
extern uint8_t        g_UiMenuEntryState_00632500[20 * 12]; // 0x00632500..0x006325ef (menu entry enabled table in 0x00405750)
extern char           g_DebugPrintfBuf_00630df0[0x100]; // 0x00630df0..0x00630eef (debug font printf scratch buf in 0x00402a70)
extern uint64_t       g_UiPulseColor_005b16d0; // 0x005b16d0..0x005b16d7 (menu highlight pulse RGB64 in 0x00408450)
extern uint64_t       g_FxFrameClock64_00935448; // 0x00935448..0x0093544f (FX frame clock in 0x00491a00)
extern int32_t        g_UiResArrowPulse_0067549c; // 0x0067549c (PC resolution selector arrow pulse in 0x004058f0)
extern uint32_t       g_FxDistortTexBase_00af5f18; // 0x00af5f18 (FX distort disc GS tex0 base in 0x00498530)
extern uint32_t       g_MuzzleLightPtr_00936eac; // 0x00936eac (muzzle blast dynamic light ptr in 0x00498ed0)
extern uint32_t       g_MuzzleTaskId_005d3db4; // 0x005d3db4 (muzzle blast task id in 0x00498ed0)
extern int32_t        g_TempDistortFix_00ac8d58[0x800]; // 0x00ac8d58..0x00acad57 (0x2000 B = 512x16 B before g_GameUpdatePhase 0x00acad58, 0x004968b0)
extern uint32_t       g_UiFadeCtxPtr_00677600; // 0x00677600 (UI fade ctx ptr in 0x0042a710/0x0042a760)
extern uint32_t       g_UiFadeInState_006776cc; // 0x006776cc (UI fade-in wait state in 0x0042a710)
extern uint32_t       g_UiFadeOutState_006776d0; // 0x006776d0 (UI fade-out wait state in 0x0042a760)
extern uint32_t       g_InterSlotTable_005b1d94[25 * 5]; // 0x005b1d94..0x005b1f87 (intermission slot table in 0x0040ddf0)
extern int32_t        g_OptRowHitRects_006741e8[20 * 4]; // 0x006741e8..0x00674327 (20 rects before g_OptPageState_00674328 0x00674328)
extern int32_t        g_OptRowHitCnt_006754dc; // 0x006754dc (option row hit rect count in 0x0041b7a0)
extern int32_t        g_OptArrowPulseDir_00675498; // 0x00675498 (option arrow pulse direction in 0x0041b7a0)
extern char           g_DebugTitleStr_00ad99d0[32]; // 0x00ad99d0..0x00ad99ef (debug system title string in 0x004285c0)
extern float          g_DebugVersionNum_00ad99f0; // 0x00ad99f0 (debug version float in 0x004285c0)
extern uint8_t        g_MinimapRmapBin_006736b0[0x400]; // 0x006736b0..0x00673aaf (RMAP minimap bin buffer in 0x0040ee10)
extern int32_t        g_SoundTestHitRects_00674368[15 * 4]; // 0x00674368..0x00674457 (sound test hit rects in 0x0041c470)
extern int32_t        g_SoundTestHitCnt_006754e8; // 0x006754e8 (sound test hit rect count in 0x0041c470)
extern uint32_t       g_FxSceneLightsPtr_006955a4; // 0x006955a4 (scene lights ctx ptr in 0x004866a0)
extern float          g_FxSceneWorldMat_006955a8[16]; // 0x006955a8..0x006955e7 (scene world mat in 0x004866a0)
extern uint32_t       g_FxSceneRenderFlags_006955ec; // 0x006955ec (scene render flags in 0x004866a0)
extern int32_t        g_ResultBonusItem_00675c6c; // 0x00675c6c (stage result bonus item id in 0x004235c0)
extern int32_t        g_D3DSoftShadowCap_005d6360; // 0x005d6360 (D3D soft shadow cap in 0x004050d0)
extern int32_t        g_D3DShadowMapCap_005d6364; // 0x005d6364 (D3D shadow map cap in 0x004050d0)
// 0x00681364 aliases g_PlayerWorkVars + 0x44 (0x00681320..0x0068158f)

extern uint32_t       g_HudWork00673328[0x34];   // 0x00673328..0x006733f7 (HUD work block in 0x0040ef70)
extern uint32_t       g_HudDrawPlayerPtr_006733f8; // 0x006733f8 (HUD draw player ptr32 in 0x0040efc0)
extern uint32_t       g_HudDrawWorkPtr_006733fc; // 0x006733fc (HUD draw work ptr32 in 0x0040efc0)
extern uint8_t        g_HudDrawActive_00673400;  // 0x00673400 (HUD draw active flag in 0x0040efc0)
extern uint32_t       g_D3DXCpuOptMode_0060431c; // 0x0060431c (D3DX math CPU opt flag in 0x00514d6a)
extern uint32_t       g_D3DXMathTbl_006039a0[0x39]; // 0x006039a0 (D3DX math dispatch table in 0x00514d6a)
extern uint32_t       g_OptPageState_00674328[8];   // 0x00674328 (option menu state block in 0x0041f550)
extern uint32_t       g_CfgSnap_00673f80[0x0c];     // 0x00673f80 (config snapshot in 0x0041f550)
extern uint8_t        g_OptSaveDirty_005b9e70;      // 0x005b9e70 (option save dirty flag in 0x0041f550)
extern uint8_t&       g_SpecialEndingShown_00afd8f0; // 0x00afd8f0 ALIAS of g_StageUnlockSlot+0x30 (0x00407b99/0x004234a8)
extern int32_t        g_Unk005d30c0;                 // 0x005d30c0 (ref screen W in 0x00484e30 / 0x004f7390)
extern int32_t        g_Unk005d30c4;                 // 0x005d30c4 (ref screen H in 0x00484e30 / 0x004a3050 / 0x004f7390)
extern uint32_t       g_Unk00ad9f18;                 // 0x00ad9f18 (GS reg val in 0x004a3050 / 0x004a3320)
extern uint8_t        g_BossArmorDebris_0067fe40[26 * 0x74]; // 0x0067fe40..0x00680a07 (boss armor debris pool in 0x004462f0)
extern int16_t        g_BgmTestTrackIdx_00683bcc; // 0x00683bcc (BGM test track index in 0x00482b00)
extern int16_t        g_BgmTestFadeTimer_00683bce; // 0x00683bce (BGM test fade timer in 0x00482b00)
extern uint8_t        g_TexBmpTmpBuf_00b4dd38[0x10000]; // 0x00b4dd38 (BMP temp load buf in 0x00541e90)
extern uint32_t       g_TexBmpHdr_01b4de40[8]; // 0x01b4de40..0x01b4de5f (BMP header + size at +0x14 in 0x00541e90)
extern float          g_Unk00b4db68[4];        // 0x00b4db68..0x00b4db77 (D3D material diffuse in 0x00540af0 / 0x004deb30)
extern float          g_D3DMatRest_00b4db78[13]; // 0x00b4db78..0x00b4dbab (D3D material ambient/spec/emissive/power in 0x00540af0)
extern float          g_D3DMatParams_00b4dbb0[7]; // 0x00b4dbb0..0x00b4dbcb (saved material params in 0x00540af0)
extern uint32_t       g_D3DCapsMaxStages_00b4dbf8; // 0x00b4dbf8 (D3D max tex stages cap in 0x005411f0 / 0x00541280)
extern uint32_t       g_Unk00b4dbfc;               // 0x00b4dbfc (D3D shader cap mode in 0x005411f0 / 0x00541280 / 0x004e2f40)
extern uint32_t       g_D3DCapsStruct_00b4dc28[0x35]; // 0x00b4dc28..0x00b4dcfb (D3DCAPS8 copy in 0x005411f0)
extern uint32_t       g_Unk01b4e060;               // 0x01b4e060 (shadow depth tex in 0x00542e00 / 0x004deb30)
extern uint32_t       g_D3DBumpRes_01b76efc[3];    // 0x01b76efc..0x01b76f07 (bump resources in 0x005454f0)
extern uint32_t       g_D3DVsCapOk_01b888f4;       // 0x01b888f4 (VS cap supported flag in 0x00549340)
extern uint32_t       g_SceneWrapCam_0067897c; // 0x0067897c (scene wrapper cam ptr32 in 0x0042f360)
extern uint32_t       g_SceneWrapNode0_00678980; // 0x00678980 (scene wrapper node0 ptr32 in 0x0042f360)
extern uint32_t       g_SceneWrapNode1_00678984; // 0x00678984 (scene wrapper node1 ptr32 in 0x0042f360)
extern uint32_t       g_D3DAppInst_00b4db64;       // 0x00b4db64 (CMyD3DApplication* singleton in 0x00540260)
extern uint32_t       g_D3DAppVtbl_0059e488[16];   // 0x0059e488 (CMyD3DApplication vtable in 0x00540260)
extern int32_t        g_OptListHitRects_00673fb8[0x28]; // 0x00673fb8..0x00674057 (option list hit rects in 0x0041bfa0)
extern int32_t        g_OptListHitCnt_006754e4; // 0x006754e4 (option list hit rect count in 0x0041bfa0)
extern uint32_t       g_KeyConfigSelSlot_005b596c; // 0x005b596c (keyconfig selected slot in 0x00420780)
extern int32_t        g_InterSlotHitRects_006726b0[2 * 4]; // 0x006726b0..0x006726cf (intermission equip slot hit rects in 0x004268b0)
extern int32_t        g_InterSlotHitCnt_006726d0; // 0x006726d0 (intermission equip slot hit rect count in 0x004268b0)
extern uint32_t       g_SeSavedVol_005ce8b8;       // 0x005ce8b8 (saved SE master volume in 0x00480b30)
extern int32_t&       g_SoundMaxChCap_0066ff90;    // 0x0066ff90 ALIAS of g_SoundInitCfg_0066ff88+0x08 (0x00405bd5/0x00405c15)
extern int16_t        g_InputKeyBindA_00ad9998;    // 0x00ad9998 (key bind A in 0x0041f400)
extern int16_t        g_InputKeyBindB_00ad999a;    // 0x00ad999a (key bind B in 0x0041f400)
extern int32_t        g_DesktopH_00630bb8;         // 0x00630bb8 (desktop height in 0x00402110 / 0x00405640)
extern int32_t        g_DesktopW_00630bbc;         // 0x00630bbc (desktop width in 0x00402110 / 0x00405640)
extern uint32_t       g_Unk00630ba8;               // 0x00630ba8 (backbuffer fmt in 0x004022d0 / 0x004e2050)
extern uint32_t       g_Unk00630bb0;               // 0x00630bb0 (depth fmt in 0x004022d0 / 0x004e2050)
extern uint16_t       g_McMenuCursor_00677618; // 0x00677618 (16-bit word MC root menu cursor in 0x0042af10)
extern uint32_t       g_McSlotUiCtx_00677648; // 0x00677648 (MC slot summary ctx in 0x00429d10/0x0042a820)
extern uint16_t       g_McSlotCursor_00677658; // 0x00677658 (16-bit word MC slot cursor in 0x00429d5b/0x0042a820)
extern int32_t        g_McSaveDelayTimer_00677660; // 0x00677660 (MC save delay timer in 0x0042a820)
extern int32_t        g_MovieSkipDelay_005a5b04;   // 0x005a5b04 (movie skip delay in 0x00403ac0 / 0x00403d20 / 0x004041c0)
extern uint32_t       g_MovieLoopMode_005a5b08;    // 0x005a5b08 (movie loop mode in 0x00403ac0 / 0x00403d20)
extern uint32_t       g_MovieCurClip_005a5f4c;     // 0x005a5f4c (current opened movie clip id in 0x00403e90)
extern uint8_t        g_MoviePauseFlag_005a7be9;   // 0x005a7be9 (cleared in 0x00403e90)
extern int32_t        g_MovieSeqClipIdx_00632118;  // 0x00632118 (current clip idx in sequence 0x00403ac0)
extern uint32_t       g_MovieTexEntry_006322b0[0x8a]; // 0x006322b0..0x006324d7 (0x8a dwords = 0x228 B before g_Title3DLogoEnabled 0x006324d8, 0x00540a91)
extern uint32_t       g_MovieSeqRemMask_006324dc;  // 0x006324dc (remaining sequence clip bitmask in 0x00403ac0)
extern uint32_t       g_MovieFlagE0_006324e0;      // 0x006324e0 (movie flag in 0x00403ac0 / 0x00403d20)
extern uint32_t       g_MovieFlagE4_006324e4;      // 0x006324e4 (movie mute/loop flag in 0x00403e90)
extern uint8_t        g_MovieOffscreenMode_006324f0; // 0x006324f0 (offscreen composite flag in 0x004041c0)
extern uint32_t       g_MovieCaptionPtr_006324f8;  // 0x006324f8 (caption timing table ptr32 in 0x00404600 / 0x00404640)
extern uint8_t        g_SoundEaxCaps_00670970;     // 0x00670970 (DirectSound EAX caps flag in 0x00405bb0)
extern uint8_t        g_Sound3DMode_00670972;      // 0x00670972 (3D audio enabled flag in 0x00405bb0 / 0x00405d00)
extern uint32_t       g_SoundInitCfg_0066ff88[6];  // 0x0066ff88..0x0066ff9f (IKSound init params in 0x00405bb0)
extern uint32_t       g_IKSoundCfg_01c73318[6];    // 0x01c73318..0x01c7332f (IKSound config copy in 0x005561a0 / 0x00555e70)
extern uint32_t       g_SoundObj_01c73330[22];     // 0x01c73330..0x01c73387 (0x58 B IKSound 3D listener singleton, ctor 0x005580e0)
extern uint32_t       g_IKSoundPool_01c73388[5];   // 0x01c73388..0x01c7339b (IKSound stream pool singleton in 0x00555e70 / 0x005561a0 / 0x00556490)
extern uint32_t       g_Unk01c7339c;               // 0x01c7339c (IKSound device ptr32 in 0x00555e70 / 0x005561a0 / 0x00556490)
extern uint32_t       g_IKSoundMgrObj_01c733a0;    // 0x01c733a0 (IKSound manager ptr32 in 0x00555e70 / 0x00556490)
extern uint32_t       g_IKSoundEvt0_01c733a4;      // 0x01c733a4 (IKSound thread stop event in 0x005561a0 / 0x00556490)
extern uint32_t       g_IKSoundEvt1_01c733a8;      // 0x01c733a8 (IKSound thread ready event in 0x005561a0)
extern int32_t        g_IKSoundThread_00627c6c;    // 0x00627c6c (IKSound thread handle in 0x005561a0 / 0x00556490)
extern uint32_t       g_VorbisFlag_01c734b8;       // 0x01c734b8 (HetimaMovie singleton ptr32 in 0x0056fc70)
extern uintptr_t      g_SndVtbl_0059e9b8[8];       // 0x0059e9b8 (CL_SndFade vtable)
extern uintptr_t      g_DShowVtbl_0059ed9c[8];     // 0x0059ed9c (HetimaMovieObj vtable)
extern uintptr_t      g_IKSoundMgrVtbl_0059e664[29]; // 0x0059e664 (IKSoundMgr vtable)
extern uintptr_t      g_TotalResArTex_006754bc;    // 0x006754bc (TotalResAr.tm2 handle in 0x0041cb80 / 0x0041cfd0)
extern uint8_t        g_KeyCfgSideFlag_006754ac;   // 0x006754ac (keyconfig column memory in 0x0041fcf0)
extern uint8_t        g_KeyCfgEditing_006754ad;    // 0x006754ad (keyconfig edit active flag in 0x0041fcf0)
extern uint8_t        g_KeyCfgPrevCustom_006754af; // 0x006754af (keyconfig saved custom flag in 0x0041fcf0)
extern uint8_t        g_KeyCfgConfirmPend_006754b0;// 0x006754b0 (keyconfig confirm pending flag in 0x0041fcf0)
extern float          g_KeyCfgCooldown_006754b4;   // 0x006754b4 (keyconfig input cooldown in 0x0041fcf0)
extern float          g_KeyCfgPulseAngle_006754b8; // 0x006754b8 (keyconfig highlight pulse angle in 0x0041fcf0)
extern uint8_t        g_UdConfBackup_005b7bc8[0x580]; // 0x005b7bc8..0x005b8147 (keyconfig edit backup in 0x0041fcf0)
extern uint32_t       g_FontDrawMode_005b9ef8;     // 0x005b9ef8 (font draw mode flag in 0x0041fcf0)
extern int32_t        g_Unk00a5d3e8;               // 0x00a5d3e8 (entry count in 0x004e3190 / 0x004e31b0)
extern uint32_t       g_Unk00a5d3ec[0x20];         // 0x00a5d3ec..0x00a5d46b (actor ptr table in 0x004e31b0)
extern uint8_t        g_Unk00a5d46c[0x20 * 0x14];  // 0x00a5d46c..0x00a5d6eb (pos+arg table in 0x004e31b0)
extern uint8_t        g_BgmTrackSlot1_0066f7c8[41 * 0x30]; // 0x0066f7c8..0x0066ff77 (BGM group 1 track slots in 0x00405fe0)
extern uint8_t        g_BgmTrackSlot0_006701b0[41 * 0x30]; // 0x006701b0..0x0067095f (BGM group 0 track slots in 0x00405fe0)
extern uint32_t       g_SoundLastPackedSe_00683b78;        // 0x00683b78 (last packed SE id in 0x00480aa0)
extern uint32_t       g_Unk00acb02c[0x20];                 // 0x00acb02c..0x00acb0ab (stage tex slots in 0x004f8390 / 0x004f83b0)
extern char           g_SoundBaseDir_01c733ac[264];        // 0x01c733ac..0x01c734b3 (sound base dir in 0x00556700)
extern uint32_t       g_MmTimerId_00630bdc;                // 0x00630bdc (MM timer id in 0x004024d0 / 0x00402550)
extern uint8_t        g_MmTimerActive_00630be0;            // 0x00630be0 (MM timer active flag in 0x004024d0 / 0x00402550)
extern uint32_t       g_SceneClearRgb_01b4e568[3];         // 0x01b4e568..0x01b4e573 (scene clear RGB in 0x00543b80)
extern float          g_FxBlurAnchor_00a73e34[4];          // 0x00a73e34..0x00a73e43 (FX blur anchor in 0x004f1f80)
extern uint32_t       g_FxBlurScale_00a80dc8;              // 0x00a80dc8 (FX blur scale bits in 0x004f1f80)
extern uint32_t       g_FxRing_00936eb8[0xdc];             // 0x00936eb8..0x00937227 (FX ring init in 0x00499380)
extern uint8_t        g_FxRig_00937ca8[0x2e4];             // 0x00937ca8..0x00937f8b (FX light rig in 0x004a0790)
extern uint32_t       g_Unk005d634c;                       // 0x005d634c (screen W in 0x004e2050 / 0x004e2700)
extern uint32_t       g_Unk005d6350;                       // 0x005d6350 (screen H in 0x004e2050 / 0x004e2700)
extern uint32_t       g_Unk005d6354;                       // 0x005d6354 (offscreen RT W in 0x004e2050 / 0x004e2580)
extern uint32_t       g_Unk005d6358;                       // 0x005d6358 (offscreen RT H in 0x004e2050 / 0x004e2580)
extern uint32_t       g_Unk00a5d3c0;                       // 0x00a5d3c0 (RT0 backbuf ptr)
extern uint32_t       g_Unk00a5d3c4;                       // 0x00a5d3c4 (RT1 ptr)
extern uint32_t       g_Unk00a5d3c8;                       // 0x00a5d3c8 (RT2 ptr)
extern uint32_t       g_Unk00a5d3cc;                       // 0x00a5d3cc (RT3 ptr)
extern uint32_t       g_Unk00a5d3d0;                       // 0x00a5d3d0 (RT4 ptr)
extern uint32_t       g_Unk00a5d3d4;                       // 0x00a5d3d4 (RT5 ptr)
extern uint32_t       g_OffscreenPending_00a5d3bc;         // 0x00a5d3bc (offscreen composite pending flag)
extern uint32_t       g_OffscreenTexDesc_00a5d188[0x8a];   // 0x00a5d188..0x00a5d3af (0x8a dwords = 0x228 B, 0x00545915 rep stosd)
extern uint32_t       g_D3DRtStackSurf_01b77170[16];       // 0x01b77170 (saved render target surface stack)
extern uint32_t       g_D3DRtStackObj_01b771b0[16];        // 0x01b771b0 (saved RT descriptor obj stack)
extern uint32_t       g_D3DRtStackDepth_01b77490[8];       // 0x01b77490 (saved depth-stencil surface stack)
extern int32_t        g_D3DRtStackCount_01b774b0;          // 0x01b774b0 (RT stack depth)
extern uint32_t       g_FxE014HitGen_0095c12c;             // 0x0095c12c (E014 feather hit generation counter)
extern uint32_t       g_FxHitAuraGen_0095c15c;             // 0x0095c15c (hit aura generation counter)
extern uint32_t       g_FxCase2Ring_00937f90[0xd8];        // 0x00937f90..0x009382ef (hit wave ring verts in 0x004a15f0)
extern float          g_SinCosLut_006011a8[640];           // 0x006011a8..0x00601ba7 (512-entry cos/sin LUT)
extern uint32_t       g_Unk005cc7f8[0x80];                 // 0x005cc7f8 (actor descriptor ptr table)
extern uint32_t       g_LandDustGen_00936e98;              // 0x00936e98 (land dust generation counter in 0x00495010 / 0x00494b60)
extern uint32_t       g_HitSparkSeq_00937644;              // 0x00937644 (hit spark sequence counter in 0x0049b4c0)
extern uint8_t        g_Unk00ace1c8[0x1000];               // 0x00ace1c8 (64x0x40 soul/life orb pool)
extern uint8_t        g_Unk00acb0b8[0x100];                // 0x00acb0b8 (16x0x10 soul orb collect flash ring)
extern uint8_t        g_Unk00acb1b8[0x3000];               // 0x00acb1b8 (0x180x0x20 soul orb particle/trail ring)
extern uint32_t       g_Unk00acb0b0;                       // 0x00acb0b0 (soul orb ring cursor)
extern uint32_t       g_Unk00602518;                       // 0x00602518 (ptr32 -> g_Unk00602498 orb config)
extern uint32_t       g_D3DCapsFlag00b4dc00;               // 0x00b4dc00 (D3D pixel cap mode in 0x005411f0/0x00541280)
extern uint32_t       g_D3DCapsFlag00b4dc04;               // 0x00b4dc04 (D3D D24S8 cap flag in 0x005402b0/0x00541280)
extern uint32_t       g_D3DCapsFlag00b4dd24;               // 0x00b4dd24 (D3D caps flag in 0x0042f360)
extern uint32_t       g_UdConfDevType_005b5970;           // 0x005b5970 (gamepad device type in 0x00420c10)
extern uint32_t       g_KeyCfgPrevPreset_006741e0;        // 0x006741e0 (saved control preset in 0x0041e210)
extern uint8_t        g_GameOverInitFlag_00675556;        // 0x00675556 (gameover init flag in 0x00422690)
extern uint32_t       g_PauseMenuMode_00675560;           // 0x00675560 (pause menu submode in 0x00422270/0x004222e0)
extern uint32_t       g_PauseMenuDelay_00675564;          // 0x00675564 (pause menu init delay in 0x00422270/0x004222e0)
extern uint32_t       g_OptPageTable_005b9efc[6];         // 0x005b9efc..0x005b9f13 (option page handler VA table in 0x0041f550)
extern uint32_t       g_OptMenuHdrNormal_005b9ed8[4];     // 0x005b9ed8..0x005b9ee7 (option main menu header normal in 0x0041f550)
extern uint32_t       g_OptMenuHdrAlt_005b9ee8[4];        // 0x005b9ee8..0x005b9ef7 (option main menu header alt in 0x0041f550)
extern uint32_t       g_Unk00a5d3b0;                      // 0x00a5d3b0 (RT init flag in 0x004e2050 / 0x00422480)
extern uint32_t       g_StageLightTemplatePtr_00675540;   // 0x00675540 (light template ptr set in 0x00421430 case 2)
extern uint8_t        g_CoopSlotFlag_00afa7cc;            // 0x00afa7cc (2P slot index flag in 0x00421430 case 5/6)
extern uint8_t        g_Unk00a637d8[0xa10];               // 0x00a637d8..0x00a641e7 (fog GS packet templates in 0x004e98f0)
extern uint32_t       g_Unk00a5d3d8;                      // 0x00a5d3d8 (RT6 shadow ptr in 0x004e2050 / 0x004de3c0)
extern uint32_t       g_Unk00a5d3e4;                      // 0x00a5d3e4 (ps shadow flag in 0x004e2ef0 / 0x004de3c0)
extern uint32_t       g_Unk00ad0408;                      // 0x00ad0408 (frame tick / GS ZBUF reg val in 0x00486160 / 0x004861c0)
extern uint8_t        g_GsPktBuf_00694d98[0x100];         // 0x00694d98..0x00694e97 (GS packet buf in 0x00486100)
extern uint8_t        g_GsPktBuf_00694e98[0x100];         // 0x00694e98..0x00694f97 (GS packet buf in 0x00486040)
extern uint8_t        g_GsPktBuf_00694fa0[0x100];         // 0x00694fa0..0x0069509f (GS packet buf in 0x00486090)
extern uint8_t        g_GsPktBuf_006950a0[0x100];         // 0x006950a0..0x0069519f (GS packet buf in 0x00486160)
extern uint8_t        g_GsPktBuf_006953a0[0x100];         // 0x006953a0..0x0069549f (GS packet buf in 0x004861c0)
extern float          g_SceneProjCur[4];                  // 0x00607dd0 (current scene projection params in 0x00543060)
extern int32_t        g_SceneMatStackDepth;               // 0x01b4eeb8 (view matrix stack depth in 0x00543000)
extern int32_t        g_SceneProjStackDepth;              // 0x01b4eebc (projection stack depth in 0x00543060)
extern uint8_t        g_BannerStageClear_00673ae8[0x20];  // 0x00673ae8..0x00673b07 (stage clear banner state in 0x00416890/0x004168f0)
extern int16_t        g_LensFlareAngle_00a68b4c;          // 0x00a68b4c (reticle/effect angle counter in 0x004ece70)
extern uint32_t       g_Unk00acaea4;                      // 0x00acaea4 (char msg tex desc ptr32 in 0x004f90e0/0x004f83e0)
extern char           g_HudNumFmtBuf_00631000[0x100];     // 0x00631000..0x006310ff (HUD digit sprintf buffer in 0x00412fd0)
extern float          g_MinimapTileBasis_00673ab0[12];    // 0x00673ab0..0x00673adf (minimap tile basis in 0x00414aa0/0x00414fd0)
extern float          g_ScreenFlashIntensity_0067fb68;    // 0x0067fb68 (screen flash intensity in 0x004404c0)
extern uint8_t        g_ScreenFlashPending_0067fc74;      // 0x0067fc74 (screen flash pending flag in 0x004404c0)
extern int32_t        g_DepthFogW_005d309c;               // 0x005d309c (depth fog blur width in 0x00483030)
extern int32_t        g_DepthFogH_005d30a0;               // 0x005d30a0 (depth fog blur height in 0x00483030)
extern uint32_t       g_FxBlurTint_005d30e0;              // 0x005d30e0 (fx blur tint RGB in 0x00486c10)
extern float          g_DepthFogCurScale_00683bd0;        // 0x00683bd0 (depth fog active UV scale in 0x00483030)
extern uint8_t        g_DepthFogPkt0_00683be0[0x8000];    // 0x00683be0..0x0068bbdf (depth fog packet buf 0)
extern uint8_t        g_DepthFogPkt1_0068bbe0[0x8000];    // 0x0068bbe0..0x00693bdf (depth fog packet buf 1)
extern int32_t        g_DepthFogHiRes_00693cf4;           // 0x00693cf4 (depth fog high-res mode flag)
extern uint8_t        g_CoronaOccBuf_00696e40[0x6000];    // 0x00696e40..0x0069ce3f (corona occlusion buffer 3*64*0x80)
extern uint8_t        g_FxColorOverlayPkt_0069ce48[0x400];// 0x0069ce48..0x0069d247 (color overlay packet buf)
extern uint32_t       g_FxFadeRgba_0069d260[4];           // 0x0069d260..0x0069d26f (screen fade RGBA in 0x004896b0)
extern int32_t        g_FxVibEntries_0069d290[0x180];     // 0x0069d290..0x0069d88f (FX vibration entries 128*3)
extern int32_t        g_FxBlendAlpha_006955f0;            // 0x006955f0 (FX blend alpha target in 0x00487100)
extern int32_t        g_FxBlendCurAlpha_006955f4;         // 0x006955f4 (FX blend current alpha in 0x00487100)
extern uint8_t        g_FxBlurMode6Flag_0069d891;         // 0x0069d891 (FX blur mode-6 selector in 0x00488780)
extern int64_t        g_CombatLastQpc_00675548;           // 0x00675548..0x0067554f (last combat tick QPC in 0x00421840)
extern int64_t        g_CombatQpf_00675578;               // 0x00675578..0x0067557f (combat perf freq in 0x00421840)
extern int32_t        g_CombatQpfInit_00675580;           // 0x00675580 (combat perf freq init flag in 0x00421840)
extern uint32_t       g_Unk00a5d3dc;                      // 0x00a5d3dc (sysmem copy texture ptr32 in 0x004e2050/0x004e2b90)
extern uint32_t       g_Unk00a5d3e0;                      // 0x00a5d3e0 (sysmem copy surface ptr32 in 0x004e2050/0x004e2b90)
extern int32_t        g_PauseBlurFade_0079e0ac;           // 0x0079e0ac (pause blur fade alpha in 0x00489930/0x00489950)
extern int32_t        g_PauseBlurActive_0079e0b0;         // 0x0079e0b0 (pause blur active flag in 0x00489930/0x00489950)
extern uint32_t       g_PauseBlurSlotPtr_0079e0b4;        // 0x0079e0b4 (pause blur DMA slot ptr32 in 0x00489ae0/0x00489a50)
extern int32_t        g_PauseBlurStages_005d6240[5][8];   // 0x005d6240..0x005d62df (pause blur downsample/blend stages in 0x004dd480/0x004dd790)
extern uint8_t        g_PauseCaptureBuf_0095d144[256 * 128 * 4]; // 0x0095d144..0x0097d143 (pause blur capture buffer in 0x004dd480)
extern uint8_t        g_TrainerOneHitKill; // QA Trainer enemy-only one-hit-kill flag (strictly 0 by default)

} // namespace cl_globals
#endif
