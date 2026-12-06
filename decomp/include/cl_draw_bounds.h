#pragma once
#include <cstddef>
#include <cstdint>
#include <limits>

namespace cl_decomp {
// Port render validation shared by the Vita shim and host bounds tests.
inline bool CL_DrawVertexCount(uint32_t type, uint32_t primitives, uint32_t* out) {
  uint64_t n = 0;
  switch (type) {
    case 1: n=primitives; break;
    case 2: n=uint64_t(primitives)*2; break;
    case 3: n=uint64_t(primitives)+1; break;
    case 4: n=uint64_t(primitives)*3; break;
    case 5: case 6: n=uint64_t(primitives)+2; break;
    default: return false;
  }
  if (n > std::numeric_limits<uint32_t>::max()) return false;
  *out=static_cast<uint32_t>(n);
  return true;
}
inline bool CL_DrawIndexBounds(const uint16_t* indices, size_t index_bytes,
                              size_t vertex_bytes, uint32_t stride,
                              uint32_t type, uint32_t primitives,
                              uint32_t start, uint32_t base) {
  uint32_t count = 0;
  if (!stride || !indices || !CL_DrawVertexCount(type,primitives,&count)) return false;
  const size_t available=index_bytes/2;
  if (start > available || count > available-start) return false;
  const size_t vertices=vertex_bytes/stride;
  for (uint32_t i=0; i<count; ++i) {
    const uint64_t ref=uint64_t(indices[start+i])+base;
    // Shim's remapped output indices are uint16_t, even when the VB is larger.
    if (ref >= vertices || ref > UINT16_MAX) return false;
  }
  return true;
}
inline bool CL_Append2DBatchFits(uint32_t current, uint32_t add, uint32_t capacity) {
  return current <= capacity && add <= capacity-current;
}
} // namespace cl_decomp
