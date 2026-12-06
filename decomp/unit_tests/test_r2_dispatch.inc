#include "cl_cpc_reloc.h"
// Host audit: invoke repaired slots through the same table representation as objects.
namespace cl_decomp {
extern "C" void CL_CDECL CL_Stage_MarkEnemySoundBank(uint32_t);
extern "C" void CL_CDECL CL_Bmp_ParseHeader(const uint8_t*, uint32_t*);
extern "C" uint16_t CL_CDECL CL_Tex_ReadU16(const void*);
extern "C" uint32_t CL_CDECL CL_Tex_ReadU32(const void*);
extern "C" void CL_CDECL CL_D3DX_Font_Ctor_0051154e(void*);
extern "C" void CL_CDECL CL_D3DX_Sprite_Ctor_00512002(void*);
extern "C" void CL_CDECL CL_D3DX_Buf_Ctor_00520dad(void*);
extern "C" void CL_CDECL CL_SndFade_Ctor0_0055b990(void*);
extern "C" void* CL_THISCALL CL_IKSoundMgr_Ctor_00558410(void*);
extern "C" void CL_CDECL CL_SndTask_Ctor_0055d620(void*);
extern "C" void CL_CDECL CL_DShow_ObjCtor_00570240(void*);
extern "C" void CL_CDECL CL_DShow_RendererCtor_00571190(void*);
extern "C" void* CL_THISCALL CL_SndStreamTask_Ctor0055dac0(void*);
}

namespace cl_globals {
extern uint32_t g_D3DXBlitFn0_00604888, g_D3DXBlitFn1_0060488c;
extern uint32_t g_DShowNotifySlot_0059ed98;
extern uint32_t g_DShowVtbl_0059f12c[8];
extern int32_t g_D3DXMmxCache_00604318;
}
static uint32_t r2_notify_count = 0, r2_notify_error = 0, r2_notify_user = 0;
static void CL_CDECL r2_notify(uint32_t error,uint32_t user) {
  ++r2_notify_count; r2_notify_error = error; r2_notify_user = user;
}
static void* r2_closed_source = nullptr;
static void CL_THISCALL r2_close_source(void* source) { r2_closed_source = source; }
static uint32_t r2_release_count = 0, r2_delete_flags = 0;
static uint32_t CL_STDCALL r2_release_sample(void*) { ++r2_release_count; return 0; }
static void* CL_THISCALL r2_delete_samples(void* self,uint32_t flags) { r2_delete_flags = flags; return self; }

static void test_r2_dispatch() {
  using namespace cl_decomp;
  // EXE 005ce9c4 slots5c..7f include live bank IDs among 0xff entries.
  // 00481b3b indexes the map, 00481b80 constructs the bank bit.
  const uint32_t saved_banks[2] = {cl_globals::g_StagePreloadCpcBits[0],
                                   cl_globals::g_StagePreloadCpcBits[1]};
  const uint8_t saved_voice = reinterpret_cast<uint8_t*>(cl_globals::g_GameConfig)[0x17];
  reinterpret_cast<uint8_t*>(cl_globals::g_GameConfig)[0x17] = 0;
  const uint32_t slots[] = {0x5c, 0x5d, 0x5e, 0x5f, 0x6c, 0x6e, 0x72, 0x76, 0x7a};
  const uint8_t banks[] = {0x24, 0x2c, 0x2d, 0x2e, 0x2f, 0x30, 0x31, 0x32, 0x27};
  for (size_t i = 0; i < sizeof(slots)/sizeof(slots[0]); ++i) {
    cl_globals::g_StagePreloadCpcBits[0] = 0;
    cl_globals::g_StagePreloadCpcBits[1] = 0;
    CL_Stage_MarkEnemySoundBank(slots[i]);
    const uint64_t actual = uint64_t(cl_globals::g_StagePreloadCpcBits[0]) |
                            (uint64_t(cl_globals::g_StagePreloadCpcBits[1]) << 32U);
    assert(actual == (uint64_t(1) << banks[i]));
  }
  memcpy(cl_globals::g_StagePreloadCpcBits, saved_banks, sizeof(saved_banks));
  reinterpret_cast<uint8_t*>(cl_globals::g_GameConfig)[0x17] = saved_voice;
  printf("[test] R8 EXE sound-bank slots5c..7f PASS\n");
  // Shared port adapter: null, relative CPC fields, tagged host handles and
  // relocated native addresses must keep their pre-export interpretation.
  uint8_t cpc[32]{};
  assert(CL_Cpc_RelocPtr(cpc, 0U) == nullptr);
  assert(CL_Cpc_RelocPtr(cpc, 7U) == cpc + 7);
  const uint32_t handle = cl_ptr32_encode(cpc + 13);
  assert(CL_Cpc_RelocPtr(cpc, handle) == cpc + 13);
  assert(CL_Cpc_RelocPtr(nullptr, handle) == cpc + 13);
#if INTPTR_MAX == INT32_MAX
  assert(CL_Cpc_RelocPtr(nullptr, 7U) == reinterpret_cast<void*>(uintptr_t(7U)));
  assert(CL_Cpc_RelocPtr(cpc, 0x00100000U) == reinterpret_cast<void*>(uintptr_t(0x00100000U)));
#else
  assert(CL_Cpc_RelocPtr(nullptr, 7U) == nullptr);
#endif
  printf("[test] R8 shared CPC relocation adapter PASS\n");
  // 00541ae0 header offsets and 00541a60/70 byte assembly, at every base
  // alignment. Values use explicit bytes independently of the memcpy readers.
  for (size_t shift=0; shift<4; ++shift) {
    alignas(4) uint8_t storage[128]{};
    uint8_t* bmp=storage+shift;
    bmp[0x0a]=0x36; bmp[0x0e]=0x28;
    bmp[0x12]=0x23; bmp[0x13]=0x01;
    bmp[0x16]=0x56; bmp[0x17]=0x04;
    bmp[0x1c]=0x18;
    uint32_t header[5]{};
    CL_Bmp_ParseHeader(bmp,header);
    assert(header[0]==0x123U && header[1]==0x456U && header[2]==24U);
    assert(cl_ptr32_decode<const uint8_t>(header[3])==bmp+0x36);
    assert(cl_ptr32_decode<const uint8_t>(header[4])==bmp+0x36);
    const uint8_t bytes[]={0x78,0x56,0x34,0x12};
    memcpy(bmp+1,bytes,4);
    assert(CL_Tex_ReadU16(bmp+1)==0x5678U);
    assert(CL_Tex_ReadU32(bmp+1)==0x12345678U);
  }
  printf("[test] R5 BMP byte readers/header offsets at all alignments PASS\n");
  using Query = uint32_t (CL_STDCALL*)(void*, const uint32_t*, uint32_t*);
  const uint32_t unknown[4] = {0, 0, 0xc0U, 0x46000000U}; // EXE 0059e620
  const uint32_t bad[4] = {1, 2, 3, 4};
  void (*ctors[])(void*) = {CL_D3DX_Font_Ctor_0051154e, CL_D3DX_Sprite_Ctor_00512002,
                           CL_D3DX_Buf_Ctor_00520dad};
  for (size_t i = 0; i < 3; ++i) {
    uint32_t obj[0x20] = {};
    ctors[i](obj);
    const uint32_t* vt = cl_ptr32_decode<uint32_t>(obj[0]);
    const auto query = reinterpret_cast<Query>(cl_ptr32_decode<void>(vt[0]));
    uint32_t out = 0xdeadbeefU;
    assert(query(obj, bad, &out) == 0x80004002U);
    assert(out == (i == 2 ? 0U : 0xdeadbeefU)); // buffer alone clears rejected output
    assert(obj[1] == 1U);
    assert(query(obj, unknown, &out) == 0U);
    assert(cl_ptr32_decode<void>(out) == obj && obj[1] == 2U);
  }
  using Delete = void* (CL_THISCALL*)(void*, uint32_t);
  uint32_t fade[0x30] = {};
  CL_SndFade_Ctor0_0055b990(fade);
  auto* fvt = cl_ptr32_decode<uintptr_t>(fade[0]);
  fade[4] = 42U;
  assert(reinterpret_cast<Delete>(fvt[0])(fade, 2U) == fade); // bit1 never frees
  assert(fade[4] == 0U && fade[2] == 0x3f800000U);
  uint32_t manager[0x30] = {};
  CL_IKSoundMgr_Ctor_00558410(manager);
  auto* mvt = cl_ptr32_decode<uintptr_t>(manager[0]);
  uint32_t query_task[0x20] = {};
  CL_SndTask_Ctor_0055d620(query_task);
  const uint32_t* qvt = cl_ptr32_decode<uint32_t>(query_task[0]);
  using TaskQuery = uint8_t (CL_THISCALL*)(void*);
  const auto task_query = reinterpret_cast<TaskQuery>(cl_ptr32_decode<void>(qvt[20]));
  const uint32_t saved_manager = cl_globals::g_IKSoundMgrObj_01c733a0;
  cl_globals::g_IKSoundMgrObj_01c733a0 = cl_ptr32_encode(manager);
  for (uint32_t mode : {0xffffffffU,0xffU,0U,1U,2U,3U}) {
    manager[0x84/4] = mode;
    for (uint32_t flag : {0U,1U}) {
      query_task[0x30/4] = flag;
      const uint8_t expected = mode == 0xffffffffU ? 0 : mode == 0xffU ? 1 :
          (mode & (flag == 0U ? 2U : 1U)) != 0U;
      assert(task_query(query_task) == expected);
    }
  }
  cl_globals::g_IKSoundMgrObj_01c733a0 = saved_manager;
  assert(reinterpret_cast<Delete>(mvt[0])(manager, 0U) == manager);
  assert(manager[0x12] == 0U && manager[0x17] == 0U);
  uint32_t task[0x20] = {};
  CL_SndTask_Ctor_0055d620(task);
  const uint32_t* tvt = cl_ptr32_decode<uint32_t>(task[0]);
  const auto del_task = reinterpret_cast<Delete>(cl_ptr32_decode<void>(tvt[0]));
  task[3] = task[0xc] = 42U;
  assert(del_task(task, 0U) == task);
  assert(task[3] == 0U && task[0xc] == 0U && task[9] == 1U);
  CL_SndStreamTask_Ctor0055dac0(task);
  const uint32_t* svt = cl_ptr32_decode<uint32_t>(task[0]);
  const auto del_stream = reinterpret_cast<Delete>(cl_ptr32_decode<void>(svt[0]));
  task[2] = task[0xe] = 42U;
  assert(del_stream(task, 0U) == task);
  assert(task[2] == 0U && task[0xe] == 0U);
  uint32_t movie[0x50] = {};
  CL_DShow_ObjCtor_00570240(movie);
  const auto* movievt = cl_ptr32_decode<uintptr_t>(movie[0]);
  assert(reinterpret_cast<Delete>(movievt[0])(movie,0U) == movie);
  assert(movie[1] == 0U && movie[0x44] == 0U);
  uint32_t renderer[0x20] = {};
  CL_DShow_RendererCtor_00571190(renderer);
  uint32_t arrayvt[1] = {cl_ptr32_encode(reinterpret_cast<void*>(&r2_delete_samples))};
  uint32_t samplevt[3] = {0,0,cl_ptr32_encode(reinterpret_cast<void*>(&r2_release_sample))};
  uint32_t sample[1] = {cl_ptr32_encode(samplevt)};
  uint32_t items[24] = {}; // two 0x30-byte records
  items[0] = cl_ptr32_encode(arrayvt);
  items[5] = items[17] = cl_ptr32_encode(sample);
  renderer[1] = cl_ptr32_encode(items); renderer[2] = 2;
  const auto* rvt = cl_ptr32_decode<uint32_t>(renderer[0]);
  assert(reinterpret_cast<Delete>(cl_ptr32_decode<void>(rvt[0]))(renderer,0U) == renderer);
  assert(r2_release_count == 2 && r2_delete_flags == 3U);
  assert(renderer[1] == 0U && renderer[3] == 0xffffffffU);
  uint32_t stream[0x60] = {};
  uint32_t sourcevt[8] = {};
  sourcevt[7] = cl_ptr32_encode(reinterpret_cast<void*>(&r2_close_source));
  stream[3] = cl_ptr32_encode(sourcevt); // embedded source at +c
  stream[0x138/4] = 42U;
  reinterpret_cast<uint8_t*>(stream)[0x161] = 1;
  assert(reinterpret_cast<Delete>(cl_ptr32_decode<void>(cl_globals::g_DShowVtbl_0059f12c[1]))(stream,0U) == stream);
  assert(r2_closed_source == stream+3 && stream[0x138/4] == 0U);
  assert(reinterpret_cast<uint8_t*>(stream)[0x161] == 0U);
  uint32_t context[0x40] = {};
  context[0xb8/4] = cl_ptr32_encode(reinterpret_cast<void*>(&r2_notify));
  context[0xbc/4] = 0x12345678U;
  using Notify = uint32_t (CL_THISCALL*)(void*,uint32_t);
  const auto notify = reinterpret_cast<Notify>(cl_ptr32_decode<void>(cl_globals::g_DShowNotifySlot_0059ed98));
  assert(notify(context,0U) == 0U && r2_notify_count == 0U);
  assert(notify(context,0x80004005U) == 0U && r2_notify_count == 1U);
  assert(r2_notify_error == 0x80004005U && r2_notify_user == 0x12345678U);
  context[0xb8/4] = 0;
  assert(notify(context,1U) == 0U && r2_notify_count == 1U);
  // Independent per-byte arithmetic oracle, all channels and both selector branches.
  using Blit = uint32_t (CL_CDECL*)(void*,const void*,int32_t,uint32_t,int32_t,int32_t);
  const uint32_t init0 = cl_globals::g_D3DXBlitFn0_00604888;
  const uint32_t init1 = cl_globals::g_D3DXBlitFn1_0060488c;
  uint32_t rng = 0x1729U;
  for (int enabled : {0,1}) {
    for (int width : {2,4,6}) {
      uint8_t pixels[2*6*4], result[3*4] = {};
      for (auto& byte : pixels) { rng = rng*1664525U+1013904223U; byte = rng>>24; }
      for (int selector = 0; selector < 2; ++selector) {
        cl_globals::g_D3DXMmxCache_00604318 = enabled;
        cl_globals::g_D3DXBlitFn0_00604888 = init0;
        cl_globals::g_D3DXBlitFn1_0060488c = init1;
        const auto blit = reinterpret_cast<Blit>(cl_ptr32_decode<void>(selector ? init1 : init0));
        assert(blit(result,pixels,width,2,24,12) == 0U);
        for (int x=0; x<width/2; ++x) for (int lane=0; lane<4; ++lane) {
          const unsigned sum = pixels[x*8+lane]+pixels[x*8+4+lane]+pixels[24+x*8+lane]+pixels[24+x*8+4+lane];
          const uint8_t expected = selector == 1 && enabled == 0 && lane == 3 ? 0U : (sum+2)/4;
          assert(result[x*4+lane] == expected);
        }
      }
    }
  }
  cl_globals::g_D3DXBlitFn0_00604888 = init0;
  cl_globals::g_D3DXBlitFn1_0060488c = init1;
  cl_globals::g_D3DXMmxCache_00604318 = -1;
  printf("[test] R2 dispatch: COM QueryInterface/AddRef and sound deleting slots PASS\n");
}
