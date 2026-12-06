#!/usr/bin/env bash
# Bounded original-vs-host capture for five stages; all mutations stay in OUTPUT.
set -euo pipefail
repo=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)
game="${CL_GAME_DIR:-$(dirname -- "$repo")/Chaos_Legion_(ran setup)}"
wine=/opt/homebrew/bin/wine
cc=/opt/homebrew/bin/i686-w64-mingw32-gcc
cxx=/opt/homebrew/bin/i686-w64-mingw32-g++
mode=replay
inputs=
output=
frames=198
usage() {
  cat <<'HELP'
Usage: tools/run_lockstep_wine.sh --inputs DIR [--game DIR] [--output NEW_DIR]
       tools/run_lockstep_wine.sh --record [--frames N] [--game DIR] [--output NEW_DIR]

Replay reads ST01.input ... ST05.input (CLINP002). Record captures these files
from original gameplay first. At EACH original launch select the printed stage
through the original UI with matching save/config. Logical input replay begins
at the first combat call; boot/menu input is manual. Capture exits automatically
after the recorded frame count. Keep fixture/save state aligned with cl_trace_host;
an initial mismatch is reported, never hidden. Outputs include both traces,
per-stage diff/build/Wine logs and summary.tsv. Any divergence/failure exits 1.
Optional environment: CL_WINE, CL_MINGW_CC, CL_MINGW_CXX override tool paths.
HELP
}
while (($#)); do
  case "$1" in
    --inputs|--game|--output|--frames)
      (($# >= 2)) || { usage >&2; exit 2; }
      case "$1" in
        --inputs) inputs=$2;; --game) game=$2;; --output) output=$2;; --frames) frames=$2;;
      esac
      shift 2;;
    --record) mode=record; shift;;
    -h|--help) usage; exit 0;;
    *) usage >&2; exit 2;;
  esac
done
wine=${CL_WINE:-$wine}; cc=${CL_MINGW_CC:-$cc}; cxx=${CL_MINGW_CXX:-$cxx}
[[ $frames =~ ^[1-9][0-9]*$ ]] && ((frames <= 2147483647)) || { echo 'Invalid --frames' >&2; exit 2; }
[[ -f "$game/ChaosLegion.exe" ]] || { echo "Missing EXE: $game/ChaosLegion.exe" >&2; exit 2; }
game=$(cd -- "$game" && pwd)
for tool in "$wine" "$cc" "$cxx"; do
  [[ -x "$tool" ]] || { echo "Missing executable: $tool" >&2; exit 2; }
done
for tool in cmake python3; do command -v "$tool" >/dev/null || { echo "Missing $tool" >&2; exit 2; }; done
input_count() {
  python3 - "$1" <<'PY'
import pathlib, struct, sys
p=pathlib.Path(sys.argv[1]); data=p.read_bytes()
if data[:8] != b'CLINP002' or len(data) <= 8 or (len(data)-8)%88:
    sys.exit(f'{p}: expected nonempty complete CLINP002 stream')
n=(len(data)-8)//88
if n > 2147483647: sys.exit('input too long for host runner')
for i in range(n):
    if struct.unpack_from('<I',data,8+88*i)[0] != i: sys.exit(f'{p}: invalid frame sequence at {i}')
print(n)
PY
}
if [[ $mode == replay ]]; then
  [[ -n $inputs && -d $inputs ]] || { echo '--inputs DIR is required for replay' >&2; exit 2; }
  inputs=$(cd -- "$inputs" && pwd)
  for stage in 01 02 03 04 05; do input_count "$inputs/ST$stage.input" >/dev/null; done
elif [[ -n $inputs ]]; then
  echo '--inputs applies to replay; record writes input files into OUTPUT' >&2; exit 2
fi
if [[ -n $output ]]; then
  [[ ! -e $output ]] || { echo "Output must be new: $output" >&2; exit 2; }
  mkdir -p -- "$output"
else
  output=$(mktemp -d "${TMPDIR:-/tmp}/cl-lockstep.XXXXXX")
fi
output=$(cd -- "$output" && pwd)
echo "Lockstep artifacts: $output"
cmake -S "$repo" -B "$output/host" -DCL_TARGET=host_test >"$output/build-host.log" 2>&1
cmake --build "$output/host" --target cl_trace_host -j6 >>"$output/build-host.log" 2>&1
cmake -S "$repo/decomp" -B "$output/hook" -DCL_TARGET=win32_hook \
  -DCL_REFERENCE_TRACE_ONLY=ON -DCMAKE_SYSTEM_NAME=Windows \
  "-DCMAKE_C_COMPILER=$cc" "-DCMAKE_CXX_COMPILER=$cxx" >"$output/build-hook.log" 2>&1
cmake --build "$output/hook" -j6 >>"$output/build-hook.log" 2>&1
# Preserve the installation and any existing proxy. Only the private copy is replaced.
mkdir "$output/game"
cp -R "$game/." "$output/game/"
cp "$output/hook/dinput8.dll" "$output/game/dinput8.dll"
cat > "$output/game/hooks.ini" <<'INI'
[settings]
default_mode=0
log_path=trace_hook.log
[hooks]
0x00422170=1
INI
# Wine's default Z: drive maps absolute POSIX paths. All prefix writes are isolated.
winpath() { python3 - "$1" <<'PY'
import sys
print('Z:' + sys.argv[1].replace('/', '\\'))
PY
}
printf 'stage\twine\thost\tdiff\tframes\n' > "$output/summary.tsv"
failed=0
for stage in 01 02 03 04 05; do
  stage_dir="$output/ST$stage"
  mkdir "$stage_dir"
  if [[ $mode == replay ]]; then
    cp "$inputs/ST$stage.input" "$stage_dir/input.bin"
    count=$(input_count "$stage_dir/input.bin")
    input_env="CL_INPUT_IN=$(winpath "$stage_dir/input.bin")"
  else
    count=$frames
    input_env="CL_INPUT_OUT=$(winpath "$stage_dir/input.bin")"
  fi
  echo "ST$stage: select ST$stage in the original UI; capture will stop after $count combat calls."
  wine_rc=0; host_rc=0; diff_rc=0
  (
    cd "$output/game"
    env -u CL_INPUT_IN -u CL_INPUT_OUT -u CL_TRACE_OUT \
      "WINEPREFIX=$output/wineprefix" WINEDLLOVERRIDES='dinput8=n,b' \
      "$input_env" "CL_TRACE_OUT=$(winpath "$stage_dir/original.trace")" \
      "CL_TRACE_FRAME_LIMIT=$count" "$wine" ChaosLegion.exe
  ) >"$stage_dir/wine.log" 2>&1 || wine_rc=$?
  if [[ $mode == record && $wine_rc == 0 ]]; then
    input_count "$stage_dir/input.bin" >"$stage_dir/record-count.txt" || wine_rc=2
    cp "$stage_dir/input.bin" "$output/ST$stage.input"
  fi
  if ((wine_rc == 0)); then
    (
      cd "$stage_dir"
      env -u CL_INPUT_OUT "CL_DATA_ROOT=$game" "CL_INPUT_IN=$stage_dir/input.bin" \
        "CL_TRACE_OUT=$stage_dir/host.trace" "CL_TRACE_FRAME_LIMIT=$count" \
        "$output/host/decomp/cl_trace_host" "$((10#$stage))" "$count"
    ) >"$stage_dir/host.log" 2>&1 || host_rc=$?
    python3 "$repo/tools/trace_diff.py" "$stage_dir/original.trace" "$stage_dir/host.trace" \
      >"$stage_dir/diff.log" 2>&1 || diff_rc=$?
  else
    host_rc=125; diff_rc=125
  fi
  printf 'ST%s\t%s\t%s\t%s\t%s\n' "$stage" "$wine_rc" "$host_rc" "$diff_rc" "$count" >> "$output/summary.tsv"
  if ((wine_rc || host_rc || diff_rc)); then failed=1; fi
  echo "ST$stage: Wine=$wine_rc host=$host_rc diff=$diff_rc"
done
cat "$output/summary.tsv"
exit "$failed"
