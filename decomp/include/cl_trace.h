#pragma once
// Optional audit instrumentation, enabled by CL_TRACE_OUT / CL_INPUT_IN /
// CL_INPUT_OUT environment variables. Combat-frame boundary, logical pad input.
namespace cl_decomp {
void CL_TraceBeginFrame();
void CL_TraceEndFrame();
void CL_TraceClose();
struct CLTraceFrameScope {
  CLTraceFrameScope() { CL_TraceBeginFrame(); }
  ~CLTraceFrameScope() { CL_TraceEndFrame(); }
};
}
