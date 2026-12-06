#pragma once
#include <stdint.h>

namespace cl_decomp {
// Resolve a CPC field: zero, relative offset, tagged host ptr32, or native
// relocated absolute pointer. With no base, untagged values resolve only on
// 32-bit targets. Port representation helper, not an original game function.
void* CL_Cpc_RelocPtr(const uint8_t* cpc_base, uint32_t val32);
}
