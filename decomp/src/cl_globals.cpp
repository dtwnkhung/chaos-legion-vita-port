#include "cl_globals.h"

#if !defined(CL_WIN32_HOOK)
namespace cl_globals {

void* g_SingleInstanceMutex = nullptr;

uint8_t g_HasStartupError = 0;
uintptr_t g_StartupErrorHwnd = 0;
char g_StartupErrorTitle[256] = {};
char g_StartupErrorMessage[256] = {};

uint32_t g_MediaCheckOk = 0;
uintptr_t g_StaticArenaBase = 0;
int32_t g_CursorShownFlag = 1;
uintptr_t g_AppHInstance = 0;

uintptr_t g_InputManager = 0;
uintptr_t g_SoundManager = 0;
uintptr_t g_SubFrameworkMgr = 0;
uint32_t g_ScreenSaverDisabledFlag = 0;
uint8_t g_InputReinitPending = 0;

uint8_t g_LabelTable[87 * 0x44] = {};
char g_DefaultLabel[64] = {};

int32_t g_TimerQpfChecked = 0;
int32_t g_TimerUsingQpf = 0;
int64_t g_TimerQpfFreq = 0;
int64_t g_TimerStopTime = 0;
int64_t g_TimerLastElapsed = 0;
int64_t g_TimerBaseTime = 0;
double g_TimerDwordLastElapsed = 0.0;
double g_TimerDwordBaseTime = 0.0;
double g_TimerDwordStopTime = 0.0;

float g_D3DLastFpsTime = 0.0f;
uint32_t g_D3DFpsFrames = 0;

uint8_t g_MainFrameworkBuf[0x2a600] = {};

uintptr_t g_SaveFileObj[2] = {};

uint8_t g_UdConfPresets[4 * 0x580] = {};
uint8_t g_UdConfActive[0x580] = {};
uint8_t g_UdConfLabelsBlock[0x2680] = {};
int32_t g_KeyBindingTableA[26] = {};
int32_t g_KeyBindingTableB[26] = {};
uint8_t g_UdConfGamepadFlag = 0;

uint32_t g_ConfigDrawMode = 0;
uint32_t g_ConfigOutputFps = 0;

uint8_t  g_LoopPaused = 0;
uint8_t  g_LoopActiveFlag = 1;
uint32_t g_LoopLastTimeMs = 0;
uint32_t g_LoopDeltaMs = 0;
uint32_t g_LoopFrameCounter = 0;
uint32_t g_LoopFrameMod4 = 0;
uint32_t g_SceneTransitionFlag = 0;
uint32_t g_SceneStateFlag = 0;
uint32_t g_ScenePrevStateFlag = 0;
uint32_t g_GameExitRequest = 0;
uint32_t g_GameQuitFlag = 0;
uint32_t g_PadInputFlagA = 0;
uint32_t g_PadInputFlagB = 0;
uint32_t g_TitleInitFlag = 0;
uint32_t g_RenderReadyFlag = 0;
uint32_t g_StageReadyFlag = 0;
uint32_t g_SubLoopReadyFlag = 0;
uint32_t g_MoviePlaybackFlag = 0;
uint32_t g_PadButtonsHeld = 0;
uint32_t g_PadButtonsPrev = 0;
uint32_t g_PadButtonsTrig = 0;
uint32_t g_DebugFlag = 0;
uint8_t  g_PadStructs[2 * 0x880] = {};
uint8_t  g_GameWorkClearBuf[0x480 * 4] = {};
uint8_t  g_GameStateClearBuf[0x30] = {};
uint8_t  g_GamePadClearA[0x90c * 4] = {};
uint8_t  g_GamePadClearB[0x90c * 4] = {};
uint8_t  g_GameSysClearBuf[0x20] = {};

uintptr_t g_InputEnumStorage = 0;
int32_t   g_InputHResult = 0;
uint8_t   g_InputEnabledA = 1;
uint8_t   g_InputEnabledB = 1;
int32_t   g_InputActivePort = 0;
int32_t   g_InputPrevActivePort = 0;
uint32_t  g_PadWorkBuf[0x1a] = {};
uint32_t  g_PadInitZeroA = 0;
uint32_t  g_PadWorkZero = 0;
// Initialized to neutral (-1 / 0x80) by CL_Pad_InitPort (0x00432210: DAT_00ad99f8..fa = 0xffff, DAT_00ad9a00..06 = 0x80).
int16_t   g_PadStickAngle[4] = { -1, -1, -1, -1 };
uint16_t  g_PadAxisRaw[8] = { 0x80U, 0x80U, 0x80U, 0x80U, 0x80U, 0x80U, 0x80U, 0x80U };
uint32_t  g_PadBtnCur[2] = {};
uint32_t  g_PadBtnHist1[2] = {};
uint32_t  g_PadBtnHist2[2] = {};
uint32_t  g_PadBtnHist3[2] = {};
uint32_t  g_PadBtnTrigArr[2] = {};
uint32_t  g_PadBtnRepeatArr[2] = {};
uint32_t  g_PadReplayMask[2] = {};
uint16_t  g_PadRepeatCntA[4] = {};
uint16_t  g_PadRepeatCntB[4] = {};
uint32_t  g_PadPortReady[2] = {};
uint8_t   g_PadPollEnabled = 1;
uint8_t   g_PadPollBusy = 0;
uint16_t& g_PadPollSeq = *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(g_StageUnlockSlot) + 0x24U);
uint32_t  g_PadPollTicks = 0;
uint32_t  g_PadLatchMask[2] = { 0xffffffffU, 0xffffffffU };
uint32_t  g_PadHoldTickCnt = 0;

uint8_t   g_TaskSlots[3 * 0x3c] = {};
uintptr_t g_CurrentTaskPtr = 0;
uintptr_t g_TaskSlotFns[12] = {};
uint32_t  g_TaskAuxA = 0;
uint32_t  g_TaskAuxB = 0;

uint32_t  g_LanguageId = 1;
uintptr_t g_ArenaCurPtr = 0;
uintptr_t g_ArenaTopPtr = 0;
uintptr_t g_ArenaHeadPtr = 0;

uintptr_t g_D3DDeviceGlobal = 0;
uint32_t  g_GpuActiveBufIdx = 0;
uint32_t  g_RenderQueueSlotIdx = 0;
uintptr_t g_RenderCmdPtr = 0;
uint8_t   g_RenderCmdPool[2 * 0xc000 * 16] = {};
int32_t   g_GpuSlotFlag = 0;
uint32_t  g_GpuListCounts[2] = {};
uint8_t   g_GpuListFlags[16] = {};
uint8_t   g_GpuListIndices[0x202] = {};
uint32_t  g_DrawQueue0[10 * 4] = {};
uint32_t  g_DrawQueue1[4 * 4] = {};
uint32_t  g_DrawQueue2[4 * 4] = {};
uintptr_t g_DrawQueuePtrs[10] = {};
int32_t   g_DrawSlotTagA = -3;
int32_t   g_DrawSlotTagB = -1;
uint32_t  g_DrawDefaultCmd[4] = {};
uint32_t  g_SlotRotateA = 0;
uint32_t  g_SlotRotateB = 0;
uint32_t  g_SlotRotateC = 0;
uint8_t   g_FadeCaptureReq = 0;
uint8_t   g_FadeCaptureDone = 0;
uint8_t   g_ScreenSaverMode = 1;
uint32_t  g_D3DInitReady = 1;
uint32_t  g_FadeTexHandle = 0;
uint16_t  g_FadeStateWords[12] = {};
uint32_t  g_PerfCounterBuf[16] = {};
uint8_t   g_TransientFlag0 = 0;
uint8_t   g_TransientFlag1 = 0;
uint8_t   g_TransientFlag2 = 0;
uint32_t  g_TransientCopyDst[2] = {};
uint32_t  g_ScreenW = 960;
uint32_t  g_ScreenH = 544;
uint32_t  g_ExitFlag3c24 = 0;
uint32_t  g_FpsOverlayPtr = 0;
uint8_t   g_GameInitPresentFlag = 0;
uint32_t  g_GameSubValA = 0;
float     g_GameFpsA = 0.0f;
float     g_GameFpsB = 0.0f;
int64_t   g_PerfLastQpc = 0;
int64_t   g_PerfFreq = 0;
int32_t   g_PerfChecked = 0;
uint8_t   g_SubSlot1Active = 0;

uintptr_t     g_VfsListHeads[4] = {};
CLVfsPoolNode g_VfsNodePool[5000] = {};

uint32_t  g_D3DRenderPrimitiveReady = 1;
uint32_t  g_D3DDrawCallCount = 0;
uint32_t  g_D3DPrimMode = 4;
uintptr_t g_D3DBoundTexHandle = 0;
uint32_t  g_D3DCurTexDesc[8] = { 0, 0, 0, 0, 0, 0, 1, 1 };
uint32_t  g_2DTexQueueBusy = 0;
uint32_t  g_2DBatchActive = 0;
uint32_t  g_2DBatchTexHandle = 0;
uint32_t  g_2DBatchCount = 0;
uint32_t  g_2DBatchFvfMode = 0;
uintptr_t g_2DBatchBasePtr = 0;
uint32_t  g_2DBatchStride = 0;
uintptr_t g_2DVertPtrs[4] = {};
uint8_t   g_2DVertBuf1[0x38 * 1024] = {};
uint8_t   g_2DVertBuf2[0x2c * 1024] = {};
uint8_t   g_2DVertBuf3[0x2c * 2048] = {};
uint8_t   g_2DVertBuf4[0x24 * 1024] = {};
uint8_t   (&g_D3DTLScratch)[0x28000] = g_D3DFvf2Scratch;
uint32_t  g_TexCacheUseDirectPath = 1;
uint32_t  g_TexCacheCount = 0;
uint32_t  g_TexCacheRoot_01b4e068[2] = {};
uintptr_t g_TexCacheHead = 0;
char      g_TexBaseDir[260] = {};
uint32_t  g_D3DTexPixelMode = 0;
uint32_t  g_D3DTexFmtFlag0 = 0;
uint32_t  g_D3DTexFmtFlag1 = 0;
uint32_t  g_D3DTexFmtFlag2 = 0;
uint32_t  g_UseCustomResolution = 0;
uint32_t  g_CustomScreenW = 960;
uint32_t  g_CustomScreenH = 544;

uintptr_t  g_FontTexHandles[2] = {};
CL2DSprite g_TitleSprites[6] = {};
CL2DSprite g_TitleSubSprite = {};
uint8_t    g_TitleSubLoaded = 0;
char       g_TitleSubPath[0x100] = {};
CL2DSprite g_GameOverSprite = {};
CL2DSprite g_McSysSprites[3] = {};
uint32_t   g_TitleArrowUpFlag = 0;
uint32_t   g_TitleArrowDownFlag = 0;
uint32_t   g_TitleAnimTimerA = 0;
uint32_t   g_TitleAnimTimerB = 0;
uint32_t   g_TitleMenuDrawFlag = 0;
uint8_t    g_TitlePicLoadedFlag = 0;
uint32_t   g_FadeQuadType = 0;
uint32_t   g_FadeColors[4] = {};
uint32_t   g_FadeWorkZero[8] = {};
uint8_t&   g_FadeR = reinterpret_cast<uint8_t*>(g_FadeWorkZero)[0x1c];
uint8_t&   g_FadeG = reinterpret_cast<uint8_t*>(g_FadeWorkZero)[0x1d];
uint8_t&   g_FadeB = reinterpret_cast<uint8_t*>(g_FadeWorkZero)[0x1e];
int32_t&   g_FadePhase = *reinterpret_cast<int32_t*>(reinterpret_cast<uint8_t*>(g_FadeWorkZero) + 0x04U);
int32_t&   g_FadeTimer = *reinterpret_cast<int32_t*>(reinterpret_cast<uint8_t*>(g_FadeWorkZero) + 0x10U);
int32_t    g_FadeStepCount = 1;
uint8_t    g_ScreenFadeActive = 0;
uint8_t    g_FadeReqType = 0;
uint8_t    g_TitleInitDoneFlag = 0;
int32_t    g_TitleSubTimer = 0;
uint8_t    g_TitleEnterPressed = 0;
uint8_t    g_Title3DLogoEnabled = 0;
uint32_t   g_TitleExtraUnk678a44 = 0;
int32_t    g_TitleCursorIdx = 0;
int32_t    g_TitleLastSelected = -1;
int32_t    g_TitleMenuCount = 0;
int32_t    g_TitleScrollOffset = 0;
uint8_t    g_TitleItemDisabled[8] = {};
uintptr_t  g_TitleCursorPtr = 0;
uint32_t   g_TitleCheckNoticeFlag = 1;
CL2DSprite g_TitleNoticeSpriteObj = {};
uint32_t   g_AnalogRepeatState = 0;
int32_t    g_AnalogRepeatTimer = 0;
uint32_t   g_AnalogLastDirBit = 0;
uint32_t   g_PadUiTrigCur = 0;
uint32_t   g_PadUiAxisPrev = 0;
uint32_t   g_PadUiAxisCur = 0;
uint32_t   g_PadUiButtonCur = 0;
uint32_t   g_PrngSeed = 1;
uint32_t   g_SoundPrngSeed = 1;
uint16_t   g_McSaveCheckState = 0;
uint8_t    g_SaveFilePresent = 0;
uint8_t    g_SaveClearArcia = 0;
uint8_t    g_SaveClearNorm = 0;
uint8_t    g_MoviePlayedFlag = 0;
uint16_t   g_McFlowSub = 0;
int32_t    g_McRetryWait = 0;
int32_t    g_McPromptDone = 0;
int32_t    g_McErrCount = 0;
int32_t    g_McModalResult = 0;
int32_t    g_McMode = 0;
uint16_t   g_McYesNoState = 0;
int16_t    g_McYesNoTimer = 0;
uint32_t   g_McSelectedSlot = 0;
int32_t    g_McCheckData[8] = {};
uintptr_t  g_CurrentMcCheckPtr = 0;
uintptr_t  g_MsgSlotTex[8] = {};
CLMsgSlot  g_MsgSlots[8] = {
  { -1, 0 }, { -1, 0 }, { -1, 0 }, { -1, 0 },
  { -1, 0 }, { -1, 0 }, { -1, 0 }, { -1, 0 },
};
int32_t    g_MsgCurId = -1;
int32_t    g_MsgPrevId = -1;
int32_t    g_MsgCurSlot = -1;
int32_t    g_MsgLruSeq = 1;
int32_t    g_MsgX = 0;
int32_t    g_MsgY = 0x144;
uint32_t   g_MsgColor = 0x70606060U;
uint8_t    g_MsgDrawActive = 0;
char       g_IhtPathBuf[0x100] = {};
uintptr_t  g_PermTexHandles[12] = {};
alignas(4) uint8_t g_SaveSysBuf[0x1650] = {};
uint8_t    g_SaveSysWork[0x1650] = {};
uint8_t    g_SaveSlotsBuf[6 * 0x250] = {};
uint8_t    g_SaveSlotsWork[6 * 0x250] = {};
uint32_t   (&g_MenuConfigBak)[12] = *reinterpret_cast<uint32_t (*)[12]>(g_SaveSysBuf + 0x410U);
uint32_t   g_GameConfig[12] = {};
uint8_t&   g_UdConfPresetIndex = reinterpret_cast<uint8_t*>(g_GameConfig)[0x19];
uint32_t   (&g_OptionBak)[0x480] = *reinterpret_cast<uint32_t (*)[0x480]>(g_SaveSysBuf + 0x450U);
uint32_t   g_OptionData[0x480] = {};
uint32_t   g_MsgWinWork[0x360] = {};
uint8_t&   g_MsgBoxOpen = reinterpret_cast<uint8_t*>(g_MsgWinWork)[0x6e];
uint8_t&   g_MsgBoxType = reinterpret_cast<uint8_t*>(g_MsgWinWork)[0x68];
uint8_t&   g_MsgBoxAlpha = reinterpret_cast<uint8_t*>(g_MsgWinWork)[0x70];
uint8_t&   g_MsgBoxConfirmLock = reinterpret_cast<uint8_t*>(g_MsgWinWork)[0x55];
uint8_t&   g_OptScreenDone = reinterpret_cast<uint8_t*>(g_OptPageState_00674328)[0x0e];
uint32_t&  g_OptCursor = g_OptPageState_00674328[4];
uint32_t   g_MenuSlotData[0xe6e] = {};
uint32_t   g_CombatFlags_00ad6414 = 0;
int32_t    g_ConfirmYesNoCursor = 0;
uint8_t    g_Slot3LoadedFlag = 0;

uint32_t   g_StageDataArray[0x5c78] = {};
int32_t    g_StageSlotIdx = 0;
uintptr_t  g_StageSlotPtr = 0;
uintptr_t  g_StagePacPtr = 0;
uintptr_t  g_StagePacHeader = 0;
uintptr_t  g_StageGcsHeader = 0;
int32_t    g_StageTileCursor = 0;
uintptr_t  g_StageTileWork[11] = {};
uint32_t   g_StageTileClear[0x100] = {};
uint32_t   g_StageTileBaseTag = 0;
uint8_t    g_StageGcsBuf[0x40] = {
  0x63, 0x6c, 0x6d, 0x1a, 0x01, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x20, 0x00, 0x00, 0x00, 0x30, 0x00, 0x00, 0x00,
  0x32, 0x00, 0x00, 0x00, 0x34, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x40, 0x00, 0x00, 0x00, 0x00,
};
uint8_t    g_StageGcsFileBuf[0x4000] = {};
float      g_IdentityMat4[16] = {
  1.0f, 0.0f, 0.0f, 0.0f,
  0.0f, 1.0f, 0.0f, 0.0f,
  0.0f, 0.0f, 1.0f, 0.0f,
  0.0f, 0.0f, 0.0f, 1.0f,
};

uint32_t   g_SceneLightRoot = 0;
uint32_t   g_SceneCamRoot = 0;
uint32_t   g_SceneModelRoot = 0;
uint32_t   g_SceneNodeRoot = 0;
uintptr_t  g_SceneMatRoot = 0;
uint32_t   g_SceneObjAllocBytes = 0;
uint32_t   g_SceneAnimAllocBytes = 0;
uint32_t   g_SceneNodeAllocBytes = 0;
uint32_t   g_ViewWidth32 = 0;
float      g_SceneViewAspect = 1.0f;
float      g_ViewHalfW = 320.0f;
float      g_ViewHalfH = 240.0f;
uint32_t   g_ViewMode32 = 0;
uint32_t   g_BumpOrDualTexMode = 0;

int32_t    g_SkinMeshFlagA = 0;
int32_t    g_SkinGroupCount = 0;
uint32_t   g_SkinMeshSrc = 0;
uint32_t   g_SkinBoneWeightTbl = 0;
uint32_t   g_SkinIdxMapPtr = 0;
uint32_t   g_SkinGroupKeysPtr = 0;
uint32_t   g_SkinGroupMatIdxPtr = 0;
int32_t    g_SkinIdxMapCount = 0;
uint32_t   g_SkinVtxStride = 0;
uint32_t   g_SkinUvSetCount = 0;
uint32_t   g_SkinFvfFlags = 0;
uint32_t   g_SkinMatSlotCount = 0;
uint32_t   g_SceneStageModeFlag = 0;
uint32_t   g_SceneStageAltFlag = 0;
uint32_t   g_ScenePacStageSlot = 0;
uint32_t   g_ScenePacTexCount = 0;
uint32_t   g_SceneStagePrimFlags = 0;
uint32_t   g_SceneD3DVertexFmt = 0;
uint32_t   g_D3DRenderMode = 1;
uint32_t   g_D3DMaxTexStages = 4;
uint32_t   g_D3DHasMultitex = 1;
uint32_t   g_D3DShaderCapMode = 2;
uint32_t   g_D3DVertexBlendEnable = 0;
uint32_t   g_D3DSpecularCap = 0;
int32_t    g_DebugDrawBbox = 0;
uint32_t   g_SkinCurFvf = 0;
uint32_t   g_BumpTangentSrcMode = 0;
uint32_t   g_BumpFallbackStorage[90000] = {};
uint32_t* const g_BumpFallbackVecs = g_BumpFallbackStorage + 3;
float* const    g_SkinTangentBase = reinterpret_cast<float*>(g_BumpFallbackStorage);
uint8_t    g_SceneStageBboxIdxX[8] = {0, 1, 0, 1, 0, 1, 0, 1};
uint8_t    g_SceneStageBboxIdxY[8] = {0, 0, 1, 1, 0, 0, 1, 1};
uint8_t    g_SceneStageBboxIdxZ[8] = {0, 0, 0, 0, 1, 1, 1, 1};

uint8_t    g_D3DFvf1Scratch[0x4000] = {};
uint8_t    g_D3DFvf2Scratch[0x28000] = {};
uint32_t   g_D3DTexStageClampTable[12] = {
  4U, 1U, 2U, 3U, 0x40000000U, 0xc0000000U, 0x3f800000U, 0U,
  0xc0400000U, 0x40400000U, 0xc0000000U, 0U
};
uint8_t    g_D3DShaderIsCustom[0x10000] = {};
uint32_t   g_D3DShadowShaderIds[2] = {};
uint32_t   g_D3DShadowSpecShaderIds[2] = {};
uint32_t   g_D3DBasicShaderIds[2] = {};
uint32_t   g_D3DBasicSpecShaderIds[2] = {};
uint32_t   g_D3DBumpShaderIds[2] = {};
uint32_t   g_D3DBumpSpecShaderIds[2] = {};
uint32_t   g_D3DBumpDiffuseShaderIds[2] = {};
uint32_t   g_D3DEnvShaderIds[2] = {};
uint32_t   g_D3DEnvSpecShaderIds[2] = {};
uint32_t   g_D3DSpecBumpShaderIds[2] = {};
uint32_t   g_D3DVSShadowVolume = 0;
uint32_t   g_D3DShader8888[2] = {};
uint32_t   g_D3DShader8890[2] = {};
uint32_t   g_D3DShader8898[2] = {};
uint32_t   g_D3DShader88a0[2] = {};
uint32_t   g_D3DShader88a8[2] = {};
uint32_t   g_D3DShader88b0[2] = {};
uint32_t   g_D3DShader88b8[2] = {};
uint32_t   g_D3DShader88c0[2] = {};
uint32_t   g_D3DPSBumpNoSpec = 0;
uint32_t   g_D3DPSBump = 0;
uint32_t   g_D3DPSBumpPow16 = 0;
uint32_t   g_D3DPSBumpSpec = 0;
uint32_t   g_D3DPSDiffuse3Light = 0;
uint32_t   g_D3DPSDiffuse3LightBump = 0;
uint32_t   g_D3DPSEnvBump = 0;
uint32_t   g_D3DPSShadowMap = 0;
uint32_t   g_D3DPSShadowClear = 0;
char       g_D3DCustomPSAsmBuf[4] = {};
uint32_t   g_BumpBinormalFallback[30000] = {};
float      g_SkinTransformedPos[30000] = {};
uint32_t   g_SkinSoftwareXformed = 0;
float      g_ViewProjMat[16] = {1,0,0,0, 0,1,0,0, 0,0,1,0, 0,0,0,1};
float      g_ViewMat[16] = {1,0,0,0, 0,1,0,0, 0,0,1,0, 0,0,0,1};
float      g_FogStart = 0.0f;
float      g_FogEnd = 50.0f;
int32_t    g_FogColorR = 0;
int32_t    g_FogColorG = 0;
int32_t    g_FogColorB = 0;
uint32_t   g_FogColorARGB = 0;
int32_t    g_SceneAmbientIsWhite = 0;
float      g_SceneAmbientColor[3] = {0.2f, 0.2f, 0.2f};
int32_t    g_SceneLightEnabled[8] = {};
uint32_t   g_SceneLights[8 * 26] = {};

float      g_ViewProjOnlyMat[16] = {
  1.0f, 0.0f, 0.0f, 0.0f,
  0.0f, 1.0f, 0.0f, 0.0f,
  0.0f, 0.0f, 1.0f, 0.0f,
  0.0f, 0.0f, 0.0f, 1.0f,
};
float      g_SceneAmbientBase[3] = { 0.4f, 0.4f, 0.4f };
int32_t    g_SceneFogEnable = 1;
uint8_t    g_SceneBboxIdxX2[8] = {0, 1, 0, 1, 0, 1, 0, 1};
uint8_t    g_SceneBboxIdxY2[8] = {0, 0, 1, 1, 0, 0, 1, 1};
uint8_t    g_SceneBboxIdxZ2[8] = {0, 0, 0, 0, 1, 1, 1, 1};
uint8_t    g_SceneBboxIdxX[8]  = {0, 1, 0, 1, 0, 1, 0, 1};
uint8_t    g_SceneBboxIdxY[8]  = {0, 0, 1, 1, 0, 0, 1, 1};
uint8_t    g_SceneBboxIdxZ[8]  = {0, 0, 0, 0, 1, 1, 1, 1};
float      g_TempMatrix[16] = {
  1.0f, 0.0f, 0.0f, 0.0f,
  0.0f, 1.0f, 0.0f, 0.0f,
  0.0f, 0.0f, 1.0f, 0.0f,
  0.0f, 0.0f, 0.0f, 1.0f,
};
float      g_TempMatrix1[16] = {
  1.0f, 0.0f, 0.0f, 0.0f,
  0.0f, 1.0f, 0.0f, 0.0f,
  0.0f, 0.0f, 1.0f, 0.0f,
  0.0f, 0.0f, 0.0f, 1.0f,
};
float      g_ActorFlipVec[4] = {};
uint32_t   g_GameUpdatePhase = 0;
uint8_t    g_ActorMirrorByte = 0;
float      g_StageLightTemplate[48] = {
  3752.0f, 3336.0f, 0.0f, 0.0f,
  1816.0f, 3304.0f, 0.0f, 0.0f,
  0.0f, 0.0f, 0.0f, 0.0f,
  0.0f, 0.0f, 0.0f, 0.0f,
  0.0f, 0.0f, 0.0f, 0.0f,
  0.0f, 0.0f, 0.0f, 0.0f,
  0.0f, 0.0f, 0.0f, 0.0f,
  0.0f, 0.0f, 0.0f, 0.0f,
  1.0f, 0.99f, 0.86f, 1.0f,
  0.0f, 0.0f, 0.0f, 1.0f,
  0.0f, 0.0f, 0.0f, 1.0f,
  0.26f, 0.28f, 0.29f, 0.0f,
};
uint8_t    g_StageLightRig[0x2e4] = {};

uint32_t   g_CameraNearClampMode = 1U;
uint32_t   g_StageEnvAlphaMode = 2U;
uint32_t   g_CameraCtrlPtr = 0U;
uint32_t   g_FogHwMode = 1U;
float      g_CamOriginVec[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
uint32_t   g_AlgCurPtr = 0U;
uint32_t   g_LoadDebugDummy = 0U;
uint16_t   g_RenderFogTarget = 0U;
uint8_t    g_LoadNowLoadingFlag = 0U;
uint16_t   g_RenderFogCur = 0U;
uint8_t    g_CombatPadFlag555c = 0U;
uint8_t    g_CombatPadFlag555d = 0U;
uint8_t    g_CombatLoopAbortFlag = 0U;
uint32_t   g_LoadNowLoadingDots = 0U;
uint32_t   g_GsBlendParam = 0U;
uint32_t   g_GsRegCache[8] = {};
uint8_t    g_GsMiscClearBuf[24] = {};
uint32_t   g_CombatCamVisPtrs[16] = {};
uint8_t    g_CombatCamVisGrid[0x800] = {};
uint16_t   g_CamTargetOverrideFlag = 0U;
uint32_t   g_CameraWorkBuf[0xe6] = {};
float      g_ViewProjCombined[16] = {};
uint8_t    g_ParticleWorkBuf[0x45c0] = {};
float      g_CameraViewMatTmp[16] = {};
uint32_t   g_ClearColorQuad[4] = {};
int32_t    g_StageSortReverseFlag = 0;
uintptr_t& g_EnvTexHandle = *reinterpret_cast<uintptr_t*>(g_Unk00a637d8 + 0x300U);
uint32_t&  g_FogSavedParam = *reinterpret_cast<uint32_t*>(g_Unk00a637d8 + 0x344U);
uint16_t   g_OverlayFadeWords[2] = {};
uint8_t    g_ActorRenderPool[0x2f80] = {};
uint8_t    g_HudSpritePoolA[0x828] = {};
uint8_t    g_HudSpritePoolB[0xa10] = {};
uint8_t    g_EffectMgrWork[0x60] = {};
uint32_t   g_FogColorCur = 0U;
uint32_t   g_FogColorAlt = 0U;
uint8_t    g_ModeUnlockFlag = 0U;
uint8_t    g_Unk00ad03ed = 0U;
uint8_t    g_Unk00ad03ee = 0U;
uint8_t    g_Unk00ad03ef = 0U;
uint32_t   g_MissionConfigSaved[0x70] = {};
uint32_t   g_ActiveCameraPtr = 0U;
uint32_t   g_GameModeWork[8] = {};
uint32_t   g_MissionConfigWork[0x70] = {};
uint32_t   g_MissionConfigBackup[0x70] = {};
uint32_t   g_Player0Buf[0x842] = {};
uint32_t   g_Player1Buf[0x842] = {};
uint32_t   g_CombatCameraWork[0x230] = {};
uint32_t   g_StageUnlockSlot[0x20] = {};
uint32_t   g_AlgSlotPtrs[0x80] = {};
uint8_t    g_AlgArenaBuf[0x20000] = {};
float      g_DepthFadeBias = 0.0f;
float      g_DepthFadeScale = 0.0f;
float      g_DepthFadeNear = 0.0f;
float      g_DepthFadeFar = 0.0f;
float      g_DepthFadeAlt = 0.0f;

uint32_t   g_DeferredCallPool[250 * 4] = {};
int32_t    g_DeferredCallCount = 0;
uint8_t    g_PlayerWorkVars[0x270] = {};
uint8_t    g_WallColScratch[0x70] = {};
uint8_t    g_EnemyTargetSlotWork[0x110] = {};
uint32_t   g_AlgAttackHitFlag = 1U;
uint8_t    (&g_StageDoorFlags)[3 * 16 * 2] = *reinterpret_cast<uint8_t (*)[3 * 16 * 2]>(reinterpret_cast<uint8_t*>(g_MinimapWorkBuf_00673410) + 0x13cU);
uint8_t&   g_DoorHudHideFlag = reinterpret_cast<uint8_t*>(g_HudWork00673328)[0x02];
uint32_t   g_SoundCurBankMask_00683458[2] = {};
uint32_t   g_StagePreloadCpcBits[2] = {};
uint32_t   g_ClothPrevClip_00678a6c = 0U;
int32_t    g_BgmBattleState = -1;
int32_t    g_BgmBattleFlag = 0;
uint8_t    g_MsgQueueWork[0x184] = {};
uint32_t   g_CombatAssistFlags = 0U;
uint32_t   g_AlgHitTmp[2] = {};
uint32_t   g_CutsceneDoorTmp[6] = {};
uint8_t    g_WaveSpawnerPool[15 * 0xc0] = {};
uint8_t    g_StageItemCpcWork[0x10c] = {};
uint32_t   g_GcsInitPassFlag = 0U;

uint8_t    g_SoundEnabled = 1U;
int32_t    g_SoundActiveCh = 0;
int32_t    g_SoundInitStage = 3;
uint32_t   g_SoundGroupVol[0x41] = {};
int32_t    g_SoundGroupBank[0x41] = {};
int32_t    g_SoundGroupCueMax[0x41] = {};
int32_t    g_SoundGroupLoaded[0x41] = {};
uint32_t   g_SoundActorOverrideBank = 1U;
int32_t    g_BgmStageId = -1;
uint32_t   g_BgmMasterVol = 0xffU;
int32_t    g_BgmStreamVol[2] = { 0xff, 0xff };
uint32_t   g_BgmPausedFlag[4] = {};
uint32_t   g_BgmCurrentTrack[4] = {};
uint8_t    g_BgmSwapMaintitle = 0U;

uint32_t   g_RenderAlphaOverrideFlag = 0U;
int32_t    g_RenderAlphaOverrideVal = 0;
uint32_t   g_SceneFadeLevel_00ad039c = 0U;
uint32_t   g_2DPrimBatchMode = 0U;
uint32_t   g_2DPrimSpriteMode = 0U;
uint32_t   g_2DPrimFlushA = 0U;
int32_t    g_2DPrimIdxCount = 0;
uint32_t   g_2DPrimFlushB = 0U;
uint32_t   g_2DPrimPresetRet = 0U;
int32_t    g_2DPrimTriVertCount = 0;
int32_t    g_2DPrimSpriteVertCount = 0;
int32_t    g_TempFixedVerts_00ac6d58[4 * 512] = {};
uint8_t    g_GsTexSlotRing_00696df8[0x44] = {};
uint8_t    g_D3DScreenVertBuf_0079e120[0x2c * 1024] = {};
int32_t    g_D3DScreenVertCnt_007b4174 = 0;
uint32_t   g_ScreenVertsPreset_007b4168 = 0;
uint32_t   g_ScreenVertsMode_007b4170 = 0;
uint32_t   g_ScreenVertsDst_0079e0cc = 0;
int32_t    g_D3DTexCurW_005d30c8 = 256;
int32_t    g_D3DTexCurH_005d30cc = 256;
uint8_t    g_SoundFadeCmdQueue_00682c30[128 * 8] = {};
int32_t    g_SoundFadeCmdWriteIdx_0068344c = 0;
uint8_t    g_FxBlurParams_0069d270[0x20] = {};
uint32_t   g_FxBlurActive_0079e0a4 = 0U;
uint8_t    g_SavedLoopActive_00693d38 = 0U;
uint8_t    g_FadeOverlayBusy_00694d82 = 0U;
int16_t    g_FadeOverlayCd_00694d84 = 0;
uint8_t    g_NowLoadingActive_00694d88 = 0U;
uintptr_t  g_NowLoadingTexHandle_00694d8c = 0;
uint8_t    g_NowLoadingSkip_00694d90 = 0U;
uintptr_t  g_InterConfirmTex0_0067322c = 0;
uintptr_t  g_InterConfirmTex1_00673230 = 0;
uint8_t    g_MenuCursorWork_00673b08[0x58] = {};
uint8_t    g_HudMsgBannerState_00673b60[0x26 * 4] = {};
uint8_t    g_TutMsgKeyReady_00673bf8 = 0U;
uint8_t    g_TutMsgDrawPass_00673bf9 = 0U;
uint8_t&   g_MenuCursorActive_00ad63ef = reinterpret_cast<uint8_t*>(g_MenuSlotData)[0x39b7];
CL2DSprite g_ItemIconSprite_00675c78 = {};
int32_t    g_ItemIconCurId_005ba9b4 = -1;
float      g_LockCursorVec_005c7778[4] = { 256.0f, 224.0f, 0.0f, 0.0f };
uint32_t   g_EffectMgrTargetState_00a68b48 = 0U;
uint8_t    g_EffectMgrWorkExt_00a68bb0[0x508] = {};
uint8_t    g_SpawnedUnitIdx_00959d10 = 0U;


// M6.2 (W2): Gameplay unclassified globals (0x00400000..0x0049ffff)
uint32_t       g_Unk006324ec = 0U;
uint32_t       g_Unk00632690 = 0U;
int32_t        g_Unk00672568[0x50] = {};
int32_t        g_Unk006726a8 = 0;
int32_t        g_Unk006726d8[5 * 4] = {};
int32_t        g_Unk00672728 = 0;
uint32_t       g_Unk006731f8[13] = {};
uint32_t       g_Unk006732bc = 0U;
uint8_t        (&g_Unk0067333c)[0x60] = *reinterpret_cast<uint8_t (*)[0x60]>(reinterpret_cast<uint8_t*>(g_HudWork00673328) + 0x14U);
uint32_t       g_MinimapWorkBuf_00673410[0xa8] = {};
uint8_t        g_Unk00675ce0[0x68] = {};
uint32_t       g_Unk00675d48[10 * 16] = {};
uint16_t       g_Unk00675fc8[0x32] = {};
uint16_t       g_Unk0067602c[0x32] = {};
uint32_t       g_Unk00676090[0x32 * 24] = {};
int32_t        g_Unk00677350 = 0;
int32_t        g_Unk00677354 = 0;
uint32_t       g_Unk006775e8 = 0U;
uint16_t       g_Unk00677616 = 0U;
uint16_t       g_Unk0067761a = 0U;
uint16_t       g_Unk0067761e = 0U;
int16_t        g_Unk00678a68 = 0;
int16_t        g_Unk00678a70 = 0;
int16_t        g_Unk00678a72 = 0;
uint32_t       g_Unk00678b6c = 0U;
uint32_t       g_Unk00678e10 = 0U;
float          g_Unk00679f98 = 0.0f;
uint32_t       g_Unk00679f9c = 0U;
uint32_t       g_Unk0067d880 = 0U;
uint32_t       g_Unk0067d9b4 = 0U;
uint32_t       g_Unk0067da14 = 0U;
int32_t        g_Unk0067da18 = 0;
alignas(4) uint8_t g_Unk0067da20[64 * 0x50] = {};
int32_t&       g_Unk0067e748 = *reinterpret_cast<int32_t*>(g_Unk0067da20 + 0xd28U);
uint32_t&      g_Unk0067e790 = *reinterpret_cast<uint32_t*>(g_Unk0067da20 + 0xd70U);
uint8_t        g_Unk0067f268[64 * 0x24] = {};
uint16_t       g_Unk0067fc7c = 0U;
uint16_t       g_Unk0067fc7e = 0U;
int16_t        g_Unk0067fc80 = 0;
uint32_t       g_Unk0067fd68[16] = {};
const int16_t* g_Unk0067fe38 = nullptr;
int32_t        g_Unk0067fe3c = 0;
uint32_t       g_Unk00680b68 = 0U;
uint8_t        g_Unk00681080[16 * 0x1c] = {};
uint32_t       g_Unk0068242c = 0U;
uint32_t       g_Unk00683030 = 0U;
uint32_t       g_Unk00683444 = 0U;
uint32_t       g_Unk00683af8 = 0U;
uint8_t        g_Unk00683afc = 0U;
uint8_t        g_Unk00683afd = 0U;
uint8_t        g_Unk00683afe = 0U;
uint8_t        g_Unk00683aff = 0U;
int32_t        g_Unk00683bd4 = 0;
float          g_Unk00683bd8 = 0.0f;
int32_t        g_Unk00693be0[0x40] = {};
int32_t        g_Unk00693ce4 = 0;
int32_t        g_Unk00693cec = 0;
int32_t        g_Unk00693cf0 = 0;
uint8_t        g_Unk006955f8[0x1800] = {};
uint16_t       g_Unk0069d254 = 0U;
uint16_t       g_Unk0069d256 = 0U;
uint16_t       g_Unk0069d258 = 0U;
uint16_t       g_Unk0079e0a8 = 0U;
int32_t        g_Unk0079e0c4 = 0;
uint32_t       g_Unk00935450[17 * 24] = {};
uint16_t       g_Unk00937640 = 0U;
uint16_t       g_Unk00937642 = 0U;
uint32_t       g_Unk00937648[17 * 24] = {};
uint8_t&       g_Unk00673329 = reinterpret_cast<uint8_t*>(g_HudWork00673328)[0x01];
uint32_t       g_Unk00675484 = 0U;
CL2DSprite     g_KeyConfigBtnSprite_00673f18 = {};
int32_t        g_Unk00675460 = 0;
int32_t        g_Unk0079e0bc = 0;
uint32_t       g_Unk0079e0c0 = 0U;
uintptr_t      g_Unk00675568 = 0U;
CL2DSprite     g_ContinueBgSprite_00677518 = {};
CL2DSprite     g_ContinueLightSprite_00677580 = {};
uint32_t       g_Unk006775fc = 0U;
uint32_t       g_Unk00683454 = 0U;
uintptr_t      g_Unk00673234 = 0U;
uint32_t       g_Unk0079e118 = 0U;
uint32_t       g_Unk0079e0c8 = 0U;
uint32_t       g_Unk0079e0b8 = 0U;
uint32_t       g_Unk0079e0d0 = 0U;
uint32_t       g_Unk007b4160 = 0U;
uintptr_t      g_Unk00673238[0x19] = {};
uint32_t       g_Unk00672730[0x280] = {};
uint32_t       g_Unk006731f0 = 0U;
uint32_t       g_Unk0063211c[100] = {};
uint32_t       g_Unk005a5f50 = 0xffffffffU;
uint32_t       g_Unk006324f4 = 0U;
// Address 0x006717f8 lives inside g_MsgWinWork[4] (+0x10)
uint32_t       g_Unk006324e8 = 0U;
int32_t        g_Unk005a5b00 = -1;
uint32_t       g_GpuSlotInitFlag_00934194 = 0U;
uint8_t        g_Unk009351b0[0x210] = {};
int32_t        g_Unk00673e78[0x28] = {};
int32_t        g_Unk006754cc = 0;
int32_t        g_Unk006754a0 = 0;
CL2DSprite     g_OptionBgSprites_00674458[24] = {};
CL2DSprite     g_OptionFgSprites_00674e18[15] = {};
int32_t        g_Unk00675490 = 0;
int32_t        g_Unk00675494 = 0;
int32_t        g_Unk00673130[0x30] = {};
int32_t        g_Unk006731f4 = 0;
uint8_t        g_Unk00678988 = 0U;
uint32_t       g_Unk0067898c = 0U;
uint32_t       g_Unk00678990 = 0U;
uint32_t       g_Unk00678994 = 0U;
uint32_t       g_Unk0066ff78[4] = {};
uint32_t       g_Unk006700a8 = 0U;
uint32_t&      g_StageRunKills_00afd8e0 = g_StageUnlockSlot[8];
uint32_t&      g_StageAssistDropCnt_00afd8e8 = g_StageUnlockSlot[10];
uint32_t       g_SoulCrestWaveSeq_009382f0 = 0U;
int32_t        g_ResultBlinkPhase_00675c70 = 0;
uint32_t       g_ResultRowHiFlags_00675588[9] = {};
char           g_ResultRowRankStr_006755ac[6 * 0x40] = {};
char           g_ResultRowTargetStr_006757ec[6 * 0x40] = {};
char           g_ResultRowActualStr_00675a2c[6 * 0x40] = {};
char           g_ResultTotalRankStr_00675bac[0x40] = {};
char           g_ResultBonusMultStr_00675bec[0x40] = {};
char           g_ResultTotalExpStr_00675c2c[0x40] = {};
uint32_t       g_BgmSavedVol_005ce8bc = 0x4000U;
uint8_t&       g_HitboxSeqCounter_00b1db4c = g_WallColScratch[0x04];
int32_t        g_Unk00674140[0x28] = {};
int32_t        g_Unk006754d8 = 0;
uint8_t        g_Unk006754d0 = 0U;
int32_t        g_Unk006325f0[0x28] = {};
int32_t        g_Unk00632694 = 0;
uint8_t        g_Unk00632698 = 0U;
uint32_t       g_Unk00675464[8] = {};
uint32_t       g_Unk00675488 = 0U;
uint32_t       g_Unk0067548c = 0U;
uint32_t       g_Unk00a89ec8 = 0U;
uint32_t       g_Unk00a8ed1c[15] = {};
CL2DSprite     g_McStageIconSprite_006774b0 = {};
int32_t        (&g_Unk00ac7d58)[4 * 256] = *reinterpret_cast<int32_t (*)[4 * 256]>(g_TempFixedVerts_00ac6d58 + 4 * 256);
int32_t        g_Unk00674058[0x28] = {};
int32_t        g_Unk006754e0 = 0;
uint32_t       g_Unk0079e0a0 = 0U;
uint32_t       g_Unk0069d250 = 0U;
uint32_t       g_Unk0069d89c = 0U;
int32_t        g_Unk0069d8a8 = 0;
int32_t        g_Unk0069d8ac = 0;
uint8_t        g_Unk0069d8c0[0x100] = {};
uint32_t       g_MinimapDoorColor_005b2518 = 0x80f6ffacU;
float          g_MinimapDoorVerts_005b2580[32] = {
  -5.0f, 0.0f, -1.0f, 1.0f,
  -5.0f, 0.0f,  1.0f, 1.0f,
   0.0f, 0.0f, -1.0f, 1.0f,
   0.0f, 0.0f,  1.0f, 1.0f,
   0.0f, 0.0f, -1.0f, 1.0f,
   0.0f, 0.0f,  1.0f, 1.0f,
   5.0f, 0.0f, -1.0f, 1.0f,
   5.0f, 0.0f,  1.0f, 1.0f,
};
float          g_MinimapArrowVerts_005b2600[24] = {
   -4.0f, 0.0f,  0.0f, 1.0f,
  -20.0f, 0.0f, -5.0f, 1.0f,
  -20.0f, 0.0f,  5.0f, 1.0f,
    0.0f, 0.0f,  0.0f, 1.0f,
    0.0f, 0.0f, -5.0f, 1.0f,
    0.0f, 0.0f,  5.0f, 1.0f,
};
int32_t        g_Unk006754f8[12] = {};
int32_t        g_Unk00675584 = 0;
int32_t        g_Unk00693cf8[8] = {};
int32_t        g_Unk00693d3c[8] = {};
int16_t        g_Unk00694d7c = 0;
int16_t        g_Unk00694d7e = 0;
int16_t        g_Unk00694d80 = 0;
uint8_t        g_UiMenuEntryState_00632500[20 * 12] = {};
char           g_DebugPrintfBuf_00630df0[0x100] = {};
uint64_t       g_UiPulseColor_005b16d0 = 0ULL;
uint64_t       g_FxFrameClock64_00935448 = 0ULL;
int32_t        g_UiResArrowPulse_0067549c = 0;
uint32_t       g_FxDistortTexBase_00af5f18 = 0U;
uint32_t       g_MuzzleLightPtr_00936eac = 0U;
uint32_t       g_MuzzleTaskId_005d3db4 = 0xffffffffU;
int32_t        g_TempDistortFix_00ac8d58[0x800] = {};
uint32_t       g_UiFadeCtxPtr_00677600 = 0U;
uint32_t       g_UiFadeInState_006776cc = 0U;
uint32_t       g_UiFadeOutState_006776d0 = 0U;
uint32_t       g_InterSlotTable_005b1d94[25 * 5] = {};
int32_t        g_OptRowHitRects_006741e8[20 * 4] = {};
int32_t        g_OptRowHitCnt_006754dc = 0;
int32_t        g_OptArrowPulseDir_00675498 = 1;
char           g_DebugTitleStr_00ad99d0[32] = {};
float          g_DebugVersionNum_00ad99f0 = 0.0f;
uint8_t        g_MinimapRmapBin_006736b0[0x400] = {};
int32_t        g_SoundTestHitRects_00674368[15 * 4] = {};
int32_t        g_SoundTestHitCnt_006754e8 = 0;
uint32_t       g_FxSceneLightsPtr_006955a4 = 0U;
float          g_FxSceneWorldMat_006955a8[16] = {};
uint32_t       g_FxSceneRenderFlags_006955ec = 0U;
int32_t        g_ResultBonusItem_00675c6c = 0;
int32_t        g_D3DSoftShadowCap_005d6360 = 0;
int32_t        g_D3DShadowMapCap_005d6364 = 0;
// 0x00681364 aliases g_PlayerWorkVars + 0x44

uint32_t       g_HudWork00673328[0x34] = {};
uint32_t       g_D3DXCpuOptMode_0060431c = 0xffffU;
uint32_t       g_D3DXMathTbl_006039a0[0x39] = {};
uint32_t       g_OptPageState_00674328[8] = {};
uint32_t       g_CfgSnap_00673f80[0x0c] = {};
#if defined(CL_VITA)
uint8_t        g_OptSaveDirty_005b9e70 = 1U; // Matches ChaosLegion.exe .data 0x005b9e70=1 so boot applies CL_UDSYS graphics opts
#else
uint8_t        g_OptSaveDirty_005b9e70 = 0U;
#endif
uint8_t&       g_SpecialEndingShown_00afd8f0 = reinterpret_cast<uint8_t*>(g_StageUnlockSlot)[0x30];
uint8_t        g_BossArmorDebris_0067fe40[26 * 0x74] = {};
int16_t        g_BgmTestTrackIdx_00683bcc = 0;
int16_t        g_BgmTestFadeTimer_00683bce = 0;
uint8_t        g_TexBmpTmpBuf_00b4dd38[0x10000] = {};
uint32_t       g_TexBmpHdr_01b4de40[8] = {};
float          g_D3DMatRest_00b4db78[13] = {};
float          g_D3DMatParams_00b4dbb0[7] = {};
uint32_t       g_D3DCapsMaxStages_00b4dbf8 = 0U;
uint32_t       g_D3DCapsStruct_00b4dc28[0x35] = {};
uint32_t       g_D3DBumpRes_01b76efc[3] = {};
uint32_t       g_D3DVsCapOk_01b888f4 = 0U;
uint32_t       g_SceneWrapCam_0067897c = 0U;
uint32_t       g_SceneWrapNode0_00678980 = 0U;
uint32_t       g_SceneWrapNode1_00678984 = 0U;
uint32_t       g_D3DAppInst_00b4db64 = 0U;
uint32_t       g_D3DAppVtbl_0059e488[16] = {};
int32_t        g_OptListHitRects_00673fb8[0x28] = {};
int32_t        g_OptListHitCnt_006754e4 = 0;
uint32_t       g_KeyConfigSelSlot_005b596c = 0U;
int32_t        g_InterSlotHitRects_006726b0[2 * 4] = {};
int32_t        g_InterSlotHitCnt_006726d0 = 0;
uint32_t       g_SeSavedVol_005ce8b8 = 0x100U;
int32_t&       g_SoundMaxChCap_0066ff90 = *reinterpret_cast<int32_t*>(&g_SoundInitCfg_0066ff88[2]);
int16_t        g_InputKeyBindA_00ad9998 = 0;
int16_t        g_InputKeyBindB_00ad999a = 0;
int32_t        g_DesktopH_00630bb8 = 480;
int32_t        g_DesktopW_00630bbc = 640;
uint16_t       g_McMenuCursor_00677618 = 0U;
uint32_t       g_McSlotUiCtx_00677648 = 0U;
uint16_t       g_McSlotCursor_00677658 = 0U;
int32_t        g_McSaveDelayTimer_00677660 = 0;
int32_t        g_MovieSkipDelay_005a5b04 = 10;
uint32_t       g_MovieLoopMode_005a5b08 = 0U;
uint32_t       g_MovieCurClip_005a5f4c = 0xffffffffU;
uint8_t        g_MoviePauseFlag_005a7be9 = 0U;
int32_t        g_MovieSeqClipIdx_00632118 = 0;
uint32_t       g_MovieTexEntry_006322b0[0x8a] = {};
uint32_t       g_MovieSeqRemMask_006324dc = 0U;
uint32_t       g_MovieFlagE0_006324e0 = 0U;
uint32_t       g_MovieFlagE4_006324e4 = 0U;
uint8_t        g_MovieOffscreenMode_006324f0 = 0U;
uint32_t       g_MovieCaptionPtr_006324f8 = 0U;
uint8_t        g_SoundEaxCaps_00670970 = 0U;
uint8_t        g_Sound3DMode_00670972 = 0U;
uint32_t       g_SoundInitCfg_0066ff88[6] = {};
uint32_t       g_IKSoundCfg_01c73318[6] = {};
uint32_t       g_IKSoundPool_01c73388[5] = {};
uint32_t       g_IKSoundMgrObj_01c733a0 = 0U;
uint32_t       g_IKSoundEvt0_01c733a4 = 0U;
uint32_t       g_IKSoundEvt1_01c733a8 = 0U;
int32_t        g_IKSoundThread_00627c6c = -1;
uintptr_t      g_IKSoundMgrVtbl_0059e664[29] = {};
uintptr_t      g_TotalResArTex_006754bc = 0U;
uint8_t        g_KeyCfgSideFlag_006754ac = 0U;
uint8_t        g_KeyCfgEditing_006754ad = 0U;
uint8_t        g_KeyCfgPrevCustom_006754af = 0U;
uint8_t        g_KeyCfgConfirmPend_006754b0 = 0U;
float          g_KeyCfgCooldown_006754b4 = 0.0f;
float          g_KeyCfgPulseAngle_006754b8 = 0.0f;
uint8_t        g_UdConfBackup_005b7bc8[0x580] = {};
uint32_t       g_FontDrawMode_005b9ef8 = 0U;
uint8_t        g_BgmTrackSlot1_0066f7c8[41 * 0x30] = {};
uint8_t        g_BgmTrackSlot0_006701b0[41 * 0x30] = {};
uint32_t       g_SoundLastPackedSe_00683b78 = 0U;
uint32_t       g_Unk00acb02c[0x20] = {};
char           g_SoundBaseDir_01c733ac[264] = {};
uint32_t       g_MmTimerId_00630bdc = 0U;
uint8_t        g_MmTimerActive_00630be0 = 0U;
uint32_t       g_SceneClearRgb_01b4e568[3] = {};
float          g_FxBlurAnchor_00a73e34[4] = {};
uint32_t       g_FxBlurScale_00a80dc8 = 0U;
uint32_t       g_FxRing_00936eb8[0xdc] = {};
uint8_t        g_FxRig_00937ca8[0x2e4] = {};
uint32_t       g_OffscreenPending_00a5d3bc = 0U;
uint32_t       g_OffscreenTexDesc_00a5d188[0x8a] = {};
uint32_t       g_D3DRtStackSurf_01b77170[16] = {};
uint32_t       g_D3DRtStackObj_01b771b0[16] = {};
uint32_t       g_D3DRtStackDepth_01b77490[8] = {};
int32_t        g_D3DRtStackCount_01b774b0 = 0;
uint32_t       g_FxE014HitGen_0095c12c = 0U;
uint32_t       g_FxHitAuraGen_0095c15c = 0U;
uint32_t       g_FxCase2Ring_00937f90[0xd8] = {};
uint32_t       g_LandDustGen_00936e98 = 0U;
uint32_t       g_HitSparkSeq_00937644 = 0U;
uint32_t       g_UdConfDevType_005b5970 = 0U;
uint32_t       g_KeyCfgPrevPreset_006741e0 = 0U;
uint8_t        g_GameOverInitFlag_00675556 = 0U;
uint32_t       g_PauseMenuMode_00675560 = 0U;
uint32_t       g_PauseMenuDelay_00675564 = 0U;
uint32_t       g_OptPageTable_005b9efc[6] = {};
uint32_t       g_OptMenuHdrNormal_005b9ed8[4] = {0U, 7U, 0x80U, 1U};
uint32_t       g_OptMenuHdrAlt_005b9ee8[4] = {0U, 5U, 0x80U, 1U};
uint32_t       g_HudDrawPlayerPtr_006733f8 = 0U;
uint32_t       g_HudDrawWorkPtr_006733fc = 0U;
uint8_t        g_HudDrawActive_00673400 = 0U;
uint32_t       g_StageLightTemplatePtr_00675540 = 0U;
uint8_t        g_CoopSlotFlag_00afa7cc = 0U;
uint8_t        g_GsPktBuf_00694d98[0x100] = {};
uint8_t        g_GsPktBuf_00694e98[0x100] = {};
uint8_t        g_GsPktBuf_00694fa0[0x100] = {};
uint8_t        g_GsPktBuf_006950a0[0x100] = {};
uint8_t        g_GsPktBuf_006953a0[0x100] = {};
uint8_t        g_BannerStageClear_00673ae8[0x20] = {};
int16_t        g_LensFlareAngle_00a68b4c = 0;
char           g_HudNumFmtBuf_00631000[0x100] = {};
float          g_MinimapTileBasis_00673ab0[12] = {};
float          g_ScreenFlashIntensity_0067fb68 = 0.0f;
uint8_t        g_ScreenFlashPending_0067fc74 = 0U;
int32_t        g_DepthFogW_005d309c = 256;
int32_t        g_DepthFogH_005d30a0 = 224;
uint32_t       g_FxBlurTint_005d30e0 = 0x79U;
float          g_DepthFogCurScale_00683bd0 = 0.0f;
uint8_t        g_DepthFogPkt0_00683be0[0x8000] = {};
uint8_t        g_DepthFogPkt1_0068bbe0[0x8000] = {};
int32_t        g_DepthFogHiRes_00693cf4 = 0;
uint8_t        g_CoronaOccBuf_00696e40[0x6000] = {};
uint8_t        g_FxColorOverlayPkt_0069ce48[0x400] = {};
uint32_t       g_FxFadeRgba_0069d260[4] = {};
int32_t        g_FxVibEntries_0069d290[0x180] = {};
int32_t        g_FxBlendAlpha_006955f0 = 0;
int32_t        g_FxBlendCurAlpha_006955f4 = 0;
uint8_t        g_FxBlurMode6Flag_0069d891 = 0U;
int64_t        g_CombatLastQpc_00675548 = 0;
int64_t        g_CombatQpf_00675578 = 0;
int32_t        g_CombatQpfInit_00675580 = 0;
int32_t        g_PauseBlurFade_0079e0ac = 0;
int32_t        g_PauseBlurActive_0079e0b0 = 0;
uint32_t       g_PauseBlurSlotPtr_0079e0b4 = 0U;
int32_t        g_PauseBlurStages_005d6240[5][8] = {
    { 3584, 0, 0, 512, 512, 512, 9, 9 },
    { 8960, 0, 0, 128, 128, 256, 8, 8 },
    { 8960, 128, 0, 192, 64, 256, 8, 8 },
    { 8960, 128, 64, 160, 96, 256, 8, 8 },
    { 8960, 128, 96, 144, 112, 256, 8, 8 },
};
uint8_t        g_PauseCaptureBuf_0095d144[256 * 128 * 4] = {};
uint8_t        g_TrainerOneHitKill = 0U;

} // namespace cl_globals
#endif

#if INTPTR_MAX != INT32_MAX
#include <cassert>
#include <limits>
#include <unordered_map>
#include <vector>

namespace cl_decomp {
namespace {
// helper: 64-bit pointer-to-32-bit token table storage
std::vector<const void*>& ptr32_vec() {
  static std::vector<const void*> v = { nullptr };
  return v;
}
// helper: 64-bit pointer-to-32-bit reverse map storage
std::unordered_map<uintptr_t, uint32_t>& ptr32_map() {
  static std::unordered_map<uintptr_t, uint32_t> m;
  return m;
}
} // namespace

// helper: encode host 64-bit pointer into portable 32-bit token
uint32_t cl_ptr32_encode(const void* p) {
  if (!p) return 0U;
  const uintptr_t key = reinterpret_cast<uintptr_t>(p);
  auto& m = ptr32_map();
  auto it = m.find(key);
  if (it != m.end()) {
    return it->second;
  }
  auto& v = ptr32_vec();
#ifdef CL_PTR32_CONSISTENCY
  // Host-only infrastructure check: 31-bit token index must never truncate.
  assert(v.size() <= 0x7fffffffU);
#endif
  const uint32_t handle = 0x80000000U | static_cast<uint32_t>(v.size());
  v.push_back(p);
  m[key] = handle;
#ifdef CL_PTR32_CONSISTENCY
  assert(reinterpret_cast<uintptr_t>(cl_ptr32_decode_raw(handle)) == key);
#endif
  return handle;
}

// helper: decode portable 32-bit token back to host 64-bit pointer
void* cl_ptr32_decode_raw(uint32_t h) {
  if (h == 0U) return nullptr;
  if ((h & 0x80000000U) == 0U) {
    return reinterpret_cast<void*>(static_cast<uintptr_t>(h));
  }
  const size_t idx = static_cast<size_t>(h & 0x7fffffffU);
  auto& v = ptr32_vec();
  if (idx < v.size()) {
    return const_cast<void*>(v[idx]);
  }
#ifdef CL_PTR32_CONSISTENCY
  assert(false && "invalid ptr32 token");
#endif
  return nullptr;
}
} // namespace cl_decomp
#endif
