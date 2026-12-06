#include "cl_resolve_miss.h"
#include "cl_port_guard.h"
#include <cassert>
#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <sys/wait.h>
#include <unistd.h>
#include <csignal>
namespace cl_decomp {
static int guard_logs = 0;
void cl_plat_log(const char* fmt, ...) {
  if (strstr(fmt, "[PORT-GUARD]")) ++guard_logs;
  va_list ap; va_start(ap, fmt); vfprintf(stderr, fmt, ap); va_end(ap);
}
extern "C" void CL_CDECL CL_NoOp_00405ba0() {}
}
int main() {
  using namespace cl_decomp;
  assert(CL_IsOriginalNoOpVA(0x00405ba0));
  assert(!CL_IsOriginalNoOpVA(0x00405ba1));
  assert(CL_ResolveMiss(0x00405ba0, "test", 0) != nullptr);
  assert(CL_ResolveMissCount() == 0);
  int evals = 0;
  for (int i=0; i<3; ++i) assert(CL_PORT_GUARD(++evals > 0, "test guard"));
  assert(evals == 3 && guard_logs == 1);
  assert(!CL_PORT_GUARD(false, "must not log"));
  const pid_t pid = fork();
  assert(pid >= 0);
  if (pid == 0) { CL_ResolveMiss(0xdeadbeef, "test_missing", 0x20); _exit(0); }
  int status = 0;
  assert(waitpid(pid, &status, 0) == pid);
  assert(WIFSIGNALED(status) && WTERMSIG(status) == SIGABRT);
  puts("audit infra: no-op, guard evaluation/dedup, strict abort PASS");
}
