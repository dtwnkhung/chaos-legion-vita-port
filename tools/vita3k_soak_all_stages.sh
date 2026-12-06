#!/usr/bin/env bash
# Background Vita3K automated all-39-stages soak runner for CHLG00002.
# - Builds soak test eboot in isolated build_decomp_vita_test/ (-DCL_VITA3K_SOAK_TEST=ON)
# - Backs up ux0/app/CHLG00002/eboot.bin and restores it on exit
# - Launches ONLY Vita3K CHLG00002 in background (open -g -j -n -> fallback open -g -n)
# - Tracks ONLY the newly spawned CHLG00002 PID and terminates ONLY that PID
# - Polls ux0/data/chaos_legion/soak_report.txt until ALL_39_STAGES_PASSED or FAIL/exit
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
REPO_DIR="$(cd "${SCRIPT_DIR}/.." && pwd)"

VITA_APP_DIR="${HOME}/Library/Application Support/Vita3K/Vita3K/fs/ux0/app/CHLG00002"
VITA_DATA_DIR="${HOME}/Library/Application Support/Vita3K/Vita3K/fs/ux0/data/chaos_legion"
REPORT_FILE="${VITA_DATA_DIR}/soak_report.txt"
BUILD_TEST_DIR="${REPO_DIR}/build_decomp_vita_test"
OUT_DIR="${REPO_DIR}/analysis/vita3k_soak"
VITA_LOG="${OUT_DIR}/vita3k_soak.log"
TIMEOUT_SECS="${1:-300}"
FAIL_PORT_GUARD="${CL_FAIL_PORT_GUARD:-1}"
AUDIT_LOG="${VITA_DATA_DIR}/audit.log"

export VITASDK="${VITASDK:-${HOME}/vitasdk}"

mkdir -p "${VITA_APP_DIR}" "${VITA_DATA_DIR}" "${OUT_DIR}"

# 1. Configure & build isolated Vita3K soak test eboot
if [ ! -f "${BUILD_TEST_DIR}/CMakeCache.txt" ]; then
  cmake -S "${REPO_DIR}/decomp" -B "${BUILD_TEST_DIR}" \
    -DCL_TARGET=vita \
    -DCL_VITA3K_SOAK_TEST=ON \
    -DCMAKE_TOOLCHAIN_FILE="${VITASDK}/share/vita.toolchain.cmake"
fi
cmake --build "${BUILD_TEST_DIR}" -j8

SELF_BIN="${BUILD_TEST_DIR}/chaos_legion_decomp.self"
if [ ! -f "${SELF_BIN}" ]; then
  echo "[soak] ERROR: missing ${SELF_BIN}" >&2
  exit 1
fi

# 2. Backup existing Vita3K eboot.bin and deploy test self
BACKUP_EBOOT=""
if [ -f "${VITA_APP_DIR}/eboot.bin" ]; then
  BACKUP_EBOOT="$(mktemp /tmp/cl_eboot_bak.XXXXXX)"
  cp -f "${VITA_APP_DIR}/eboot.bin" "${BACKUP_EBOOT}"
fi

vita_pid=""
cleanup() {
  if [ -n "${vita_pid}" ] && kill -0 "${vita_pid}" 2>/dev/null; then
    kill -TERM "${vita_pid}" 2>/dev/null || true
    sleep 1
    kill -KILL "${vita_pid}" 2>/dev/null || true
  fi
  if [ -n "${BACKUP_EBOOT}" ] && [ -f "${BACKUP_EBOOT}" ]; then
    cp -f "${BACKUP_EBOOT}" "${VITA_APP_DIR}/eboot.bin"
    rm -f "${BACKUP_EBOOT}"
  fi
}
trap cleanup EXIT

cp -f "${SELF_BIN}" "${VITA_APP_DIR}/eboot.bin"
rm -f "${REPORT_FILE}" "${VITA_LOG}" "${AUDIT_LOG}"

launch_and_track() {
  local mode="$1"
  local before_pids after_pids new_pid
  before_pids=$(pgrep -f "Vita3K.*CHLG00002" 2>/dev/null | sort || true)
  if [ "${mode}" = "hidden" ]; then
    open -g -j -n -o "${VITA_LOG}" --stderr "${VITA_LOG}" \
      -a /Applications/Vita3K.app --args --frontend sdl -r CHLG00002
  else
    open -g -n -o "${VITA_LOG}" --stderr "${VITA_LOG}" \
      -a /Applications/Vita3K.app --args --frontend sdl -r CHLG00002
  fi
  for _ in $(seq 1 30); do
    after_pids=$(pgrep -f "Vita3K.*CHLG00002" 2>/dev/null | sort || true)
    new_pid=$(comm -13 <(printf "%s\n" "${before_pids}" | sed '/^$/d') \
                       <(printf "%s\n" "${after_pids}" | sed '/^$/d') | head -n 1 || true)
    if [ -n "${new_pid}" ]; then
      vita_pid="${new_pid}"
      return 0
    fi
    sleep 0.5
  done
  return 1
}

if ! launch_and_track "hidden"; then
  echo "[soak] Hidden launch didn't register CHLG00002 PID, retrying background launch..."
  launch_and_track "bg" || true
fi

if [ -z "${vita_pid}" ]; then
  echo "[soak] ERROR: Failed to launch Vita3K CHLG00002" >&2
  exit 1
fi
echo "[soak] Vita3K CHLG00002 running (PID=${vita_pid}), polling ${REPORT_FILE}..."

# Wait for soak completion, failure, PID exit, or timeout
elapsed=0
passed=0
while [ "${elapsed}" -lt "${TIMEOUT_SECS}" ]; do
  if [ -f "${REPORT_FILE}" ]; then
    if grep -q "ALL_39_STAGES_PASSED" "${REPORT_FILE}"; then
      passed=1
      break
    fi
    if grep -q "FAIL" "${REPORT_FILE}"; then
      break
    fi
  fi
  if ! kill -0 "${vita_pid}" 2>/dev/null; then
    sleep 1
    if [ -f "${REPORT_FILE}" ] && grep -q "ALL_39_STAGES_PASSED" "${REPORT_FILE}"; then
      passed=1
    fi
    break
  fi
  if [ -f "${VITA_LOG}" ] && grep -qE "\[ExceptionRaised\]|\[run\]: The app exited with code" "${VITA_LOG}"; then
    sleep 1
    if [ -f "${REPORT_FILE}" ] && grep -q "ALL_39_STAGES_PASSED" "${REPORT_FILE}"; then
      passed=1
    fi
    break
  fi
  sleep 2
  elapsed=$((elapsed + 2))
done

cp -f "${REPORT_FILE}" "${OUT_DIR}/soak_report.txt" 2>/dev/null || true

echo "=== VITA3K SOAK REPORT ==="
if [ -f "${REPORT_FILE}" ]; then
  cat "${REPORT_FILE}"
else
  echo "(no soak_report.txt written)"
fi

echo "=== VITA3K LOG TAIL ==="
tail -n 30 "${VITA_LOG}" 2>/dev/null || true

# Validate persisted diagnostics even when the emulator reports success.
for log in "${AUDIT_LOG}" "${VITA_LOG}" "${REPORT_FILE}"; do
  if [ -f "${log}" ]; then
    if grep -qF '[VA-MISS]' "${log}"; then
      echo "[soak] FAILED: VA miss in ${log}" >&2
      passed=0
    fi
    if [ "${FAIL_PORT_GUARD}" != 0 ] && grep -qF '[PORT-GUARD]' "${log}"; then
      echo "[soak] FAILED: port guard in ${log}" >&2
      passed=0
    fi
  fi
done
if [ "${passed}" -eq 1 ]; then
  echo "[soak] SUCCESS: ALL 39 STAGES PASSED on Vita3K!"
  exit 0
else
  echo "[soak] FAILED or TIMED OUT (elapsed=${elapsed}s)" >&2
  exit 1
fi
