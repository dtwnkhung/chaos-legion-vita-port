#include "cl_trace.h"
#include "cl_globals.h"
#include "cl_platform.h"
#include <cerrno>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <set>

namespace cl_globals {
extern uint32_t g_PrngStateA_00a686f4;
extern uint32_t g_PrngStateB_00a686f8;
}
namespace cl_decomp {
namespace {
// All fields fixed-width, little endian. No native pointer or ABI padding on disk.
#pragma pack(push, 1)
struct Input {
  uint32_t frame, seed, seed_a, seed_b;
  uint32_t held[2], trig[2], repeat[2];
  uint16_t axes[8];
  int16_t angles[4];
  uint32_t history[3][2];
};
struct Actor {
  uint32_t identity, state_va;
  float pos[3];
  uint8_t state, previous, substate, flags1f;
  int16_t timers[3], hp;
  uint32_t flags198, flags19c, flags1e10;
};
struct Frame { Input input; uint32_t actors; };
#pragma pack(pop)
static_assert(sizeof(Input) == 88, "input format");
static_assert(sizeof(Actor) == 44, "actor format");
FILE *trace = nullptr, *input_in = nullptr, *input_out = nullptr;
bool initialized = false, enabled = false;
uint32_t frame = 0, frame_limit = 0;
Input current{};
const char kTraceMagic[8] = {'C','L','T','R','C','0','0','2'};
const char kInputMagic[8] = {'C','L','I','N','P','0','0','2'};
void fail(const char* reason) { cl_plat_log("[TRACE-ERROR] %s\n", reason); std::abort(); }
void write(FILE* f, const void* p, size_t n) {
  if (f && fwrite(p, 1, n, f) != n) fail("write failed");
}
FILE* open_env(const char* key, const char* mode, const char* magic) {
  const char* path = std::getenv(key);
  if (!path || !*path) return nullptr;
  FILE* f = fopen(path, mode);
  if (!f) fail(key);
  if (mode[0] == 'r') {
    char found[8];
    if (fread(found, 1, 8, f) != 8 || memcmp(found, magic, 8)) fail("input magic/version mismatch");
  } else write(f, magic, 8);
  return f;
}
template<class T> T read(const uint8_t* a, size_t off) {
  T value; memcpy(&value, a+off, sizeof(value)); return value;
}
struct Dispatch { uint16_t slot; uint8_t state; uint32_t va; };
#if !defined(CL_WIN32_HOOK)
const Dispatch dispatch[] = {
#include "cl_trace_dispatch.inc"
};
#endif
uint32_t state_va(const uint8_t* a, uint16_t slot) {
#if defined(CL_WIN32_HOOK)
  (void)slot;
  const auto* desc = cl_ptr32_decode<uint8_t>(read<uint32_t>(a,0x1dc8));
  if (!desc) return 0;
  const auto* ticks = cl_ptr32_decode<uint32_t>(read<uint32_t>(desc,0x5c));
  return ticks ? ticks[a[0x1df7]] : 0;
#else
  for (const auto& d : dispatch) if (d.slot == slot && d.state == a[0x1df7]) return d.va;
  return 0; // Unknown dispatch is explicit; never print a native pointer as a VA.
#endif
}
Actor capture(const uint8_t* a, uint32_t identity, uint16_t slot) {
  Actor out{};
  out.identity = identity;
  out.state_va = state_va(a,slot);
  memcpy(out.pos, a+0x750, 12);
  out.state=a[0x1df7]; out.previous=a[0x1df8]; out.substate=a[0x1df9]; out.flags1f=a[0x1f];
  memcpy(out.timers,a+0x1de,6);
  out.hp=read<int16_t>(a,0x1e0c);
  out.flags198=read<uint32_t>(a,0x198);
  out.flags19c=read<uint32_t>(a,0x19c);
  out.flags1e10=read<uint32_t>(a,0x1e10);
  return out;
}
}
void CL_TraceBeginFrame() {
  if (!initialized) {
    initialized=true;
    trace=open_env("CL_TRACE_OUT","wb",kTraceMagic);
    input_in=open_env("CL_INPUT_IN","rb",kInputMagic);
    input_out=open_env("CL_INPUT_OUT","wb",kInputMagic);
    enabled=trace || input_in || input_out;
    if (enabled) {
      if (const char* limit = std::getenv("CL_TRACE_FRAME_LIMIT")) {
        char* end = nullptr;
        errno = 0;
        const unsigned long parsed = std::strtoul(limit, &end, 10);
        if (!*limit || *end || std::strspn(limit,"0123456789") != std::strlen(limit) ||
            errno == ERANGE || parsed == 0 || parsed > UINT32_MAX) fail("invalid frame limit");
        frame_limit = static_cast<uint32_t>(parsed);
      }
    }
  }
  if (!enabled) return;
  if (input_in) {
    if (fread(&current,1,sizeof(current),input_in) != sizeof(current)) fail("input exhausted/truncated");
    if (current.frame != frame) fail("input frame sequence mismatch");
    // Seed exactly once; resetting every tick would hide RNG divergence.
    if (frame == 0) {
      CL_GLOBAL_VAR(uint32_t,g_PrngSeed,0x00ad6410)=current.seed;
      CL_GLOBAL_VAR(uint32_t,g_PrngStateA_00a686f4,0x00a686f4)=current.seed_a;
      CL_GLOBAL_VAR(uint32_t,g_PrngStateB_00a686f8,0x00a686f8)=current.seed_b;
    }
    memcpy(CL_GLOBAL_PTR(uint32_t,g_PadBtnCur,0x00ad9d0c),current.held,8);
    memcpy(CL_GLOBAL_PTR(uint32_t,g_PadBtnTrigArr,0x00ad9cf8),current.trig,8);
    memcpy(CL_GLOBAL_PTR(uint32_t,g_PadBtnRepeatArr,0x00ad9cf0),current.repeat,8);
    memcpy(CL_GLOBAL_PTR(uint16_t,g_PadAxisRaw,0x00ad9a00),current.axes,16);
    memcpy(CL_GLOBAL_PTR(int16_t,g_PadStickAngle,0x00ad99f8),current.angles,8);
    memcpy(CL_GLOBAL_PTR(uint32_t,g_PadBtnHist1,0x00ad9d14),current.history[0],8);
    memcpy(CL_GLOBAL_PTR(uint32_t,g_PadBtnHist2,0x00ad9d1c),current.history[1],8);
    memcpy(CL_GLOBAL_PTR(uint32_t,g_PadBtnHist3,0x00ad9d24),current.history[2],8);
  }
  current.frame=frame;
  current.seed=CL_GLOBAL_VAR(uint32_t,g_PrngSeed,0x00ad6410);
  current.seed_a=CL_GLOBAL_VAR(uint32_t,g_PrngStateA_00a686f4,0x00a686f4);
  current.seed_b=CL_GLOBAL_VAR(uint32_t,g_PrngStateB_00a686f8,0x00a686f8);
  memcpy(current.held,CL_GLOBAL_PTR(uint32_t,g_PadBtnCur,0x00ad9d0c),8);
  memcpy(current.trig,CL_GLOBAL_PTR(uint32_t,g_PadBtnTrigArr,0x00ad9cf8),8);
  memcpy(current.repeat,CL_GLOBAL_PTR(uint32_t,g_PadBtnRepeatArr,0x00ad9cf0),8);
  memcpy(current.axes,CL_GLOBAL_PTR(uint16_t,g_PadAxisRaw,0x00ad9a00),16);
  memcpy(current.angles,CL_GLOBAL_PTR(int16_t,g_PadStickAngle,0x00ad99f8),8);
  memcpy(current.history[0],CL_GLOBAL_PTR(uint32_t,g_PadBtnHist1,0x00ad9d14),8);
  memcpy(current.history[1],CL_GLOBAL_PTR(uint32_t,g_PadBtnHist2,0x00ad9d1c),8);
  memcpy(current.history[2],CL_GLOBAL_PTR(uint32_t,g_PadBtnHist3,0x00ad9d24),8);
  write(input_out,&current,sizeof(current));
}
void CL_TraceEndFrame() {
  if (!enabled) return;
  if (trace) {
    const uint8_t* msd=reinterpret_cast<const uint8_t*>(CL_GLOBAL_PTR(uint32_t,g_MenuSlotData,0x00ad2a38));
    uint32_t head=read<uint32_t>(msd,0x00ad6160-0x00ad2a38);
    std::vector<Actor> actors;
    std::set<uint32_t> visited;
    uint32_t ordinal[128]{};
    while (head) {
      if (!visited.insert(head).second || actors.size() >= 4096) fail("actor list cycle/overflow");
      const auto* a=cl_ptr32_decode<uint8_t>(head);
      if (!a) fail("invalid actor handle");
      const uint16_t slot=read<uint16_t>(a,0x1ce);
      if (slot >= 128) fail("actor slot out of range");
      // Identity is kind:slot:list ordinal within species; never allocation address.
      const uint32_t id=(static_cast<uint32_t>(a[0x1d0])<<24) | (static_cast<uint32_t>(slot)<<16) | ordinal[slot]++;
      actors.push_back(capture(a,id,slot));
      head=read<uint32_t>(a,0x0c);
    }
    Frame out{current,static_cast<uint32_t>(actors.size())};
    // Trace seed snapshots are post-frame; input stream seeds are pre-frame.
    out.input.seed=CL_GLOBAL_VAR(uint32_t,g_PrngSeed,0x00ad6410);
    out.input.seed_a=CL_GLOBAL_VAR(uint32_t,g_PrngStateA_00a686f4,0x00a686f4);
    out.input.seed_b=CL_GLOBAL_VAR(uint32_t,g_PrngStateB_00a686f8,0x00a686f8);
    write(trace,&out,sizeof(out));
    write(trace,actors.data(),actors.size()*sizeof(Actor));
    if (fflush(trace)) fail("trace flush failed");
  }
  if (input_out && fflush(input_out)) fail("input flush failed");
  ++frame;
  // Audit-only bounded capture: close both streams before ending the process.
  // Runs in the combat caller thread, never inside DllMain/loader lock.
  if (frame_limit != 0U && frame == frame_limit) {
    CL_TraceClose();
    std::exit(0);
  }
}
void CL_TraceClose() {
  for (FILE* f : {trace,input_in,input_out}) if (f) fclose(f);
  trace=input_in=input_out=nullptr;
  initialized=false; enabled=false; frame=0; frame_limit=0;
}
} // namespace cl_decomp
