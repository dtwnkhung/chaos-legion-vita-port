#!/usr/bin/env bash
# Build a project-private optimized libvitaGL.a for Chaos Legion Vita without
# overwriting the shared $VITASDK/arm-vita-eabi/lib/libvitaGL.a.
#
# Flags enabled by default (safe, zero visual regressions):
#   NO_DEBUG=1                - strips GL error checks from hot draw/bind/uniform paths
#   NO_SPLASHSCREEN=1         - removes vitaGL boot splashscreen
#   SINGLE_THREADED_GC=1      - removes background GC thread & per-frame semaphore waits
#   HAVE_SHADER_CACHE=1       - caches compiled Cg .gxp binaries in ux0:data/chaos_legion/shader_cache
#   HAVE_VERTEX_LAYOUT_CACHE=1 - caches patched SceGxmVertexProgram layouts across draws
#
# Extra flags (e.g. CIRCULAR_POOL_SPEEDHACK=1) can be passed as arguments for hardware A/B tests.
set -euo pipefail

REPO_DIR="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)"
OUT_DIR="${CL_VITAGL_OUT:-${REPO_DIR}/build_vitagl_opt}"
SRC_DIR="${OUT_DIR}/src"

if [[ -z "${VITASDK:-}" ]]; then
  echo "ERROR: VITASDK environment variable is not set." >&2
  exit 1
fi
export PATH="${VITASDK}/bin:${PATH}"

mkdir -p "${OUT_DIR}/include"

if [[ ! -d "${SRC_DIR}/source" ]]; then
  LOCAL_SRC="${CL_VITAGL_SRC:-}"
  if [[ -z "${LOCAL_SRC}" && -d "${REPO_DIR}/../implosion_vita/third_party/vitaGL/source" ]]; then
    LOCAL_SRC="${REPO_DIR}/../implosion_vita/third_party/vitaGL"
  fi
  if [[ -n "${LOCAL_SRC}" && -d "${LOCAL_SRC}/source" ]]; then
    echo "[build_vitagl_opt] Copying vitaGL source from ${LOCAL_SRC} -> ${SRC_DIR}"
    rm -rf "${SRC_DIR}"
    cp -R "${LOCAL_SRC}" "${SRC_DIR}"
  else
    echo "[build_vitagl_opt] Cloning Rinnegatamante/vitaGL -> ${SRC_DIR}"
    git clone --depth 1 https://github.com/Rinnegatamante/vitaGL.git "${SRC_DIR}"
  fi
fi

VGL_FLAGS=(
  NO_DEBUG=1
  NO_SPLASHSCREEN=1
  SINGLE_THREADED_GC=1
  HAVE_SHADER_CACHE=1
  HAVE_VERTEX_LAYOUT_CACHE=1
)
if (($# > 0)); then
  VGL_FLAGS+=("$@")
fi

echo "[build_vitagl_opt] Building libvitaGL.a with: ${VGL_FLAGS[*]}"
make -C "${SRC_DIR}" clean
make -C "${SRC_DIR}" -j"$(sysctl -n hw.ncpu 2>/dev/null || nproc 2>/dev/null || echo 4)" "${VGL_FLAGS[@]}"

cp "${SRC_DIR}/libvitaGL.a" "${OUT_DIR}/libvitaGL.a"
cp "${SRC_DIR}/source/vitaGL.h" "${OUT_DIR}/include/vitaGL.h"

echo "[build_vitagl_opt] Verifying compiled flags in ${OUT_DIR}/libvitaGL.a ..."
NM_OUT="$(arm-vita-eabi-nm "${OUT_DIR}/libvitaGL.a" 2>/dev/null || true)"
if grep -q "invoke_splashscreen" <<<"${NM_OUT}"; then
  echo "ERROR: invoke_splashscreen found (NO_SPLASHSCREEN=1 missing!)" >&2
  exit 1
fi
if arm-vita-eabi-nm "${SRC_DIR}/source/gxm.o" 2>/dev/null | grep -q "sceKernelCreateThread"; then
  echo "ERROR: gxm.o still spawns GC thread (SINGLE_THREADED_GC=1 missing!)" >&2
  exit 1
fi
if ! grep -q "vgl_shader_cache_path" <<<"${NM_OUT}"; then
  echo "ERROR: vgl_shader_cache_path missing (HAVE_SHADER_CACHE=1 missing!)" >&2
  exit 1
fi
if ! grep -q "vertex_layout_cache" <<<"${NM_OUT}"; then
  echo "ERROR: vertex_layout_cache missing (HAVE_VERTEX_LAYOUT_CACHE=1 missing!)" >&2
  exit 1
fi
if strings "${SRC_DIR}/source/draw.o" | grep -q "Attempting to draw a model"; then
  echo "ERROR: debug checks still present in draw.o (NO_DEBUG=1 missing!)" >&2
  exit 1
fi

echo "[build_vitagl_opt] OK: ${OUT_DIR}/libvitaGL.a ($(wc -c < "${OUT_DIR}/libvitaGL.a") bytes)"
