#!/usr/bin/env python3
"""Run the unchanged ST01 Bug #21 sweep in fresh processes and compare exact traces."""
import argparse
import os
from pathlib import Path
import subprocess
import sys

from trace_diff import compare, frames


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('executable', type=Path)
    parser.add_argument('--output', required=True, type=Path)
    parser.add_argument('--runs', type=int, default=2)
    args = parser.parse_args()
    if args.runs < 2:
        parser.error('--runs must be at least two')
    executable = args.executable.resolve()
    output = args.output.resolve()
    output.mkdir(parents=True, exist_ok=True)
    env = {k: v for k, v in os.environ.items()
           if not k.startswith(('CL_TRACE_', 'CL_INPUT_', 'CL_SWEEP_', 'CL_AUDIT_'))}
    passed = identical = 0
    reference = None
    for run in range(args.runs):
        directory = output / f'run{run:02d}'
        directory.mkdir(exist_ok=True)
        trace = directory / 'sweep.trace'
        trace.unlink(missing_ok=True)
        with (directory / 'test.log').open('wb') as log:
            try:
                result = subprocess.run([str(executable)], cwd=directory,
                                        env=dict(env, CL_SWEEP_TRACE=str(trace)),
                                        stdout=log, stderr=subprocess.STDOUT, timeout=120)
            except subprocess.TimeoutExpired:
                print(f'run {run}: sweep timed out; see {directory}', flush=True)
                continue
        try:
            captured = list(frames(trace))
            if len(captured) != 2000 or not any(actors for _, actors in captured):
                raise ValueError(f'expected 2000 populated sweep frames, got {len(captured)}')
            if reference is None:
                reference = trace
            if reference.read_bytes() == trace.read_bytes():
                identical += 1
                print(f'run {run}: bit-identical trace', flush=True)
            else:
                print(f'run {run}: {compare(reference, trace) or "trace bytes differ (order/float bits)"}', flush=True)
        except (OSError, ValueError) as error:
            print(f'run {run}: invalid trace: {error}', flush=True)
        log_text = (directory / 'test.log').read_text(errors='replace')
        if result.returncode == 0 and 'Bug #21 ST01 run sweep OK' in log_text:
            passed += 1
        else:
            print(f'run {run}: Bug #21 failed, exit {result.returncode}; see {directory}', flush=True)
    print(f'Bug #21 passes={passed}/{args.runs}; identical traces={identical}/{args.runs}; artifacts={output}')
    return 0 if passed == identical == args.runs else 1


if __name__ == '__main__':
    sys.exit(main())
