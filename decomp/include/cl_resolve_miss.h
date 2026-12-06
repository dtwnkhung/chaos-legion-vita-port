#pragma once
#include <cstdint>

namespace cl_decomp {
// Port infrastructure; not an original game function. Deduplicates (va, table).
void* CL_ResolveMiss(uint32_t va, const char* table, uint32_t ctx);
bool CL_IsOriginalNoOpVA(uint32_t va);
uint64_t CL_ResolveMissCount();
}
