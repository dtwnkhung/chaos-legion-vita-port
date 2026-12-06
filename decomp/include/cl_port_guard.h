#pragma once
#include "cl_platform.h"

// Port-only guard: evaluates condition once and logs each firing site once.
#define CL_PORT_GUARD(cond, reason) \
  ([&]() -> bool { \
    if (!(cond)) return false; \
    static bool reported = false; \
    if (!reported) { \
      reported = true; \
      ::cl_decomp::cl_plat_log("[PORT-GUARD] %s:%d %s\n", __FILE__, __LINE__, reason); \
    } \
    return true; \
  }())
